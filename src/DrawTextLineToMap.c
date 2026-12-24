#include "font.h"

/* 原址 0x08009934。r3 传入 y，借 ip 跳转前先恢复 r3 和栈上的第五个参数位置。
 * 新函数沿用调用方的 lr，剩余空间填到原函数末尾。 */
NAKED void DrawTextLineToMap(struct TextWindow *window, const u16 *source, s16 x, s16 y, s8 width)
{
    asm(
        "jump:\n"
        "    push {r3}\n"
        "    ldr r3, .LDrawTextLineToMapChs\n"
        "    mov ip, r3\n"
        "    pop {r3}\n"
        "    bx ip\n"
        "    .balign 4\n"
        ".LDrawTextLineToMapChs: .word DrawTextLineToMapChs\n"
        "    .org jump + 0x240, 0xFF\n"
    );
}

#if 0 /* 日版原函数，保留 C 和 Thumb 汇编作对照。 */
#ifdef NONMATCHING
/* 原版 C 对照。普通窄字占一列，地图逐列前进，text 只保存需要上传的字码。 */
void DrawTextLineToMap(struct TextWindow *window, const u16 *source, s16 x, s16 y, s8 width)
{
    u16 *map;
    int column;

    x += window->xOffset;
    y += window->yOffset;
    if (y < -1 || y > 31)
        return;
    if (x < 0)
    {
        width += x;
        if (source)
            source -= x;
        x = 0;
    }
    if (x + width > 31)
        width = 32 - x;
    if (width <= 0)
        return;

    /* 上一批已上传才重置。一次上传前的多行共用同一个 count。 */
    if (window->flags & 1)
    {
        window->flags &= ~1;
        window->count = 0;
    }

    map = GetTextMap() + x;
    for (column = 0; column < width; column++, map++)
    {
        u16 upper = 0x201;
        u16 lower = 0x201;

        if (source)
        {
            u16 code;

            if (window->count >= window->capacity)
                return;
            /* 行末只看 bit15。遇到结束字后，剩余列填空白。跳列控制码保留原地图。 */
            code = *source++;
            if (code & 0x8000)
                source = 0;
            else if ((code & 0xE00) == 0x200)
                continue;
            else if (code & 0x1FF)
            {
                u16 palette = (code & 0x3000) ? code & 0xF000 : 0;
                u16 tile = window->lastTile - window->count * 2;

                /* 从 lastTile 倒排，每列上、下两块。旧 RenderText 按相反顺序取码。 */
                window->text[window->count++] = code;
                upper = (tile - 1) | palette;
                lower = tile | palette;
            }
        }

        if (y >= 0)
            SetTextMapEntry(map + y * 32, upper, 0);
        if (y < 31)
            SetTextMapEntry(map + (y + 1) * 32, lower, 0);
    }
}
#else
/* 原版 Thumb 汇编留作核对，入口参数和上面的 C 一致。 */
NAKED void DrawTextLineToMap(struct TextWindow *window, const u16 *source, s16 x, s16 y, s8 width)
{
    asm(
        "    push {r4-r7, lr}\n"
        "    mov r7, r10\n"
        "    mov r6, r9\n"
        "    mov r5, r8\n"
        "    push {r5-r7}\n"
        "    sub sp, #16\n"
        "    add r6, r0, #0\n"
        "    str r1, [sp]\n"
        "    ldr r0, [sp, #48]\n"
        "    lsl r0, r0, #24\n"
        "    lsr r4, r0, #24\n"
        "    mov r8, r1\n"
        "    mov r0, #0\n"
        "    str r0, [sp, #4]\n"
        /* Apply the signed window offsets before clipping the two tile rows. */
        "    mov r0, #20\n"
        "    ldsb r0, [r6, r0]\n"
        "    lsl r2, r2, #16\n"
        "    asr r2, r2, #16\n"
        "    add r2, r2, r0\n"
        "    lsl r2, r2, #16\n"
        "    lsr r2, r2, #16\n"
        "    mov r0, #21\n"
        "    ldsb r0, [r6, r0]\n"
        "    lsl r3, r3, #16\n"
        "    asr r3, r3, #16\n"
        "    add r3, r3, r0\n"
        "    lsl r3, r3, #16\n"
        "    lsr r1, r3, #16\n"
        "    mov r9, r1\n"
        "    asr r3, r3, #16\n"
        "    cmp r3, #0\n"
        "    bge .LCheckBottom\n"
        "    mov r0, #1\n"
        "    neg r0, r0\n"
        "    cmp r3, r0\n"
        "    bge .LSkipTop\n"
        "    b .LReturn\n"
        ".LSkipTop:\n"
        "    mov r3, #1\n"
        "    str r3, [sp, #4]\n"
        "    b .LClipLeft\n"
        ".LCheckBottom:\n"
        "    cmp r3, #30\n"
        "    ble .LClipLeft\n"
        "    cmp r3, #31\n"
        "    ble .LSkipBottom\n"
        "    b .LReturn\n"
        ".LSkipBottom:\n"
        "    mov r0, #2\n"
        "    str r0, [sp, #4]\n"
        ".LClipLeft:\n"
        "    lsl r0, r2, #16\n"
        "    asr r1, r0, #16\n"
        "    cmp r1, #0\n"
        "    bge .LClipRight\n"
        "    lsl r0, r4, #24\n"
        "    asr r0, r0, #24\n"
        "    add r0, r0, r2\n"
        "    lsl r0, r0, #24\n"
        "    lsr r4, r0, #24\n"
        "    lsl r0, r1, #1\n"
        "    mov r1, r8\n"
        "    sub r1, r1, r0\n"
        "    mov r8, r1\n"
        "    mov r2, #0\n"
        ".LClipRight:\n"
        "    lsl r0, r2, #16\n"
        "    asr r7, r0, #16\n"
        "    lsl r0, r4, #24\n"
        "    asr r1, r0, #24\n"
        "    add r0, r7, r1\n"
        "    cmp r0, #31\n"
        "    ble .LCheckWidth\n"
        "    mov r0, #32\n"
        "    sub r0, r0, r2\n"
        "    lsl r0, r0, #24\n"
        "    lsr r4, r0, #24\n"
        ".LCheckWidth:\n"
        "    lsl r0, r4, #24\n"
        "    asr r4, r0, #24\n"
        "    str r0, [sp, #12]\n"
        "    cmp r4, #0\n"
        "    bgt .LBeginLine\n"
        "    b .LReturn\n"
        ".LBeginLine:\n"
        /* Start a new queue after the previous upload. */
        "    ldrb r1, [r6, #18]\n"
        "    mov r3, #1\n"
        "    mov r10, r3\n"
        "    mov r0, r10\n"
        "    and r0, r1\n"
        "    cmp r0, #0\n"
        "    beq .LGetMap\n"
        "    mov r0, #2\n"
        "    neg r0, r0\n"
        "    and r0, r1\n"
        "    strb r0, [r6, #18]\n"
        "    mov r0, #0\n"
        "    strh r0, [r6, #2]\n"
        ".LGetMap:\n"
        "    add r0, r6, #0\n"
        "    bl GetTextMap\n"
        "    add r5, r0, #0\n"
        "    mov r1, r9\n"
        "    lsl r0, r1, #16\n"
        "    asr r0, r0, #16\n"
        "    lsl r0, r0, #5\n"
        "    lsl r0, r0, #1\n"
        "    add r5, r5, r0\n"
        "    lsl r0, r7, #1\n"
        "    add r5, r5, r0\n"
        "    mov r3, #0\n"
        "    mov r9, r3\n"
        "    ldr r0, [sp]\n"
        "    cmp r0, #0\n"
        "    bne .LCheckColumn\n"
        "    b .LFill\n"
        ".LCheckColumn:\n"
        "    cmp r9, r4\n"
        "    blt .LCheckCapacity\n"
        "    b .LReturn\n"
        ".LCheckCapacity:\n"
        "    ldrh r1, [r6, #2]\n"
        "    ldrh r3, [r6]\n"
        "    cmp r1, r3\n"
        "    bcc .LReadCode\n"
        "    b .LReturn\n"
        ".LReadCode:\n"
        "    mov r0, r8\n"
        /* Bit 15 ends the line. Fill any columns left in the field. */
        "    ldrh r2, [r0]\n"
        "    mov r1, #2\n"
        "    add r8, r1\n"
        "    mov r0, #128\n"
        "    lsl r0, r0, #8\n"
        "    and r0, r2\n"
        "    cmp r0, #0\n"
        "    bne .LFill\n"
        "    ldr r0, [sp, #4]\n"
        "    mov r3, r10\n"
        "    and r0, r3\n"
        "    lsl r0, r0, #24\n"
        "    str r0, [sp, #8]\n"
        "    mov r0, #2\n"
        "    ldr r1, [sp, #4]\n"
        "    and r0, r1\n"
        "    lsl r0, r0, #24\n"
        "    mov r10, r0\n"
        ".LDrawGlyph:\n"
        "    mov r3, #224\n"
        "    lsl r3, r3, #4\n"
        "    add r0, r3, #0\n"
        "    add r1, r2, #0\n"
        "    and r1, r0\n"
        "    mov r0, #128\n"
        "    lsl r0, r0, #2\n"
        "    add r7, r5, #0\n"
        "    add r7, #64\n"
        "    cmp r1, r0\n"
        /* Font 1 skips the column. Glyph zero uses the blank map entry. */
        "    beq .LAdvance\n"
        "    sub r0, #1\n"
        "    add r1, r0, #0\n"
        "    add r0, r2, #0\n"
        "    and r0, r1\n"
        "    cmp r0, #0\n"
        "    beq .LBlank\n"
        "    ldr r0, [r6, #4]\n"
        "    ldrh r3, [r6, #2]\n"
        "    lsl r1, r3, #1\n"
        "    add r1, r1, r0\n"
        "    strh r2, [r1]\n"
        "    mov r1, #192\n"
        "    lsl r1, r1, #6\n"
        "    add r0, r1, #0\n"
        "    add r4, r2, #0\n"
        "    and r4, r0\n"
        "    cmp r4, #0\n"
        "    bne .LPalette\n"
        "    mov r4, #0\n"
        "    b .LWritePair\n"
        ".LPalette:\n"
        "    lsr r4, r2, #12\n"
        "    lsl r4, r4, #12\n"
        ".LWritePair:\n"
        /* Allocate the upper and lower tiles backwards from lastTile. */
        "    ldrh r3, [r6, #2]\n"
        "    lsl r1, r3, #1\n"
        "    add r1, #1\n"
        "    ldrh r0, [r6, #16]\n"
        "    sub r1, r0, r1\n"
        "    orr r1, r4\n"
        "    lsl r1, r1, #16\n"
        "    lsr r1, r1, #16\n"
        "    add r0, r5, #0\n"
        "    ldr r3, [sp, #8]\n"
        "    lsr r2, r3, #24\n"
        "    bl SetTextMapEntry\n"
        "    ldrh r1, [r6, #2]\n"
        "    lsl r0, r1, #1\n"
        "    ldrh r3, [r6, #16]\n"
        "    sub r0, r3, r0\n"
        "    orr r4, r0\n"
        "    lsl r1, r4, #16\n"
        "    lsr r1, r1, #16\n"
        "    add r0, r7, #0\n"
        "    mov r3, r10\n"
        "    lsr r2, r3, #24\n"
        "    bl SetTextMapEntry\n"
        "    ldrh r0, [r6, #2]\n"
        "    add r0, #1\n"
        "    strh r0, [r6, #2]\n"
        "    b .LAdvance\n"
        ".LBlank:\n"
        "    mov r4, #0\n"
        "    ldr r0, .LblankEntry\n"
        "    orr r4, r0\n"
        "    add r0, r5, #0\n"
        "    add r1, r4, #0\n"
        "    ldr r3, [sp, #8]\n"
        "    lsr r2, r3, #24\n"
        "    bl SetTextMapEntry\n"
        "    add r0, r7, #0\n"
        "    add r1, r4, #0\n"
        "    mov r3, r10\n"
        "    lsr r2, r3, #24\n"
        "    bl SetTextMapEntry\n"
        ".LAdvance:\n"
        "    add r5, #2\n"
        "    mov r1, r9\n"
        "    lsl r0, r1, #24\n"
        "    mov r3, #128\n"
        "    lsl r3, r3, #17\n"
        "    add r0, r0, r3\n"
        "    lsr r1, r0, #24\n"
        "    mov r9, r1\n"
        "    ldr r3, [sp, #12]\n"
        "    cmp r0, r3\n"
        "    bge .LReturn\n"
        "    ldrh r0, [r6, #2]\n"
        "    ldrh r1, [r6]\n"
        "    cmp r0, r1\n"
        "    bcs .LReturn\n"
        "    mov r3, r8\n"
        "    ldrh r2, [r3]\n"
        "    mov r0, #2\n"
        "    add r8, r0\n"
        "    mov r3, #128\n"
        "    lsl r3, r3, #8\n"
        "    add r1, r3, #0\n"
        "    add r0, r2, #0\n"
        "    and r0, r1\n"
        "    cmp r0, #0\n"
        "    beq .LDrawGlyph\n"
        ".LFill:\n"
        "    mov r1, r9\n"
        "    lsl r0, r1, #24\n"
        "    ldr r3, [sp, #12]\n"
        "    cmp r0, r3\n"
        "    bge .LReturn\n"
        "    mov r4, #0\n"
        "    ldr r0, .LblankEntry\n"
        "    orr r4, r0\n"
        "    mov r0, #1\n"
        "    ldr r1, [sp, #4]\n"
        "    and r0, r1\n"
        "    lsl r6, r0, #24\n"
        ".LFillLoop:\n"
        "    add r0, r5, #0\n"
        "    add r1, r4, #0\n"
        "    lsr r2, r6, #24\n"
        "    bl SetTextMapEntry\n"
        "    add r0, r5, #0\n"
        "    add r0, #64\n"
        "    mov r2, #2\n"
        "    ldr r3, [sp, #4]\n"
        "    and r2, r3\n"
        "    lsl r2, r2, #24\n"
        "    add r1, r4, #0\n"
        "    lsr r2, r2, #24\n"
        "    bl SetTextMapEntry\n"
        "    add r5, #2\n"
        "    mov r1, r9\n"
        "    lsl r0, r1, #24\n"
        "    mov r3, #128\n"
        "    lsl r3, r3, #17\n"
        "    add r0, r0, r3\n"
        "    lsr r1, r0, #24\n"
        "    mov r9, r1\n"
        "    ldr r3, [sp, #12]\n"
        "    cmp r0, r3\n"
        "    blt .LFillLoop\n"
        ".LReturn:\n"
        "    add sp, #16\n"
        "    pop {r3, r4, r5}\n"
        "    mov r8, r3\n"
        "    mov r9, r4\n"
        "    mov r10, r5\n"
        "    pop {r4-r7}\n"
        "    pop {r0}\n"
        "    bx r0\n"

        "    .balign 4, 0\n"
        ".LblankEntry:\n"
        "    .word 0x201\n"
    );
}
#endif
#endif
