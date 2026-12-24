#include "font.h"

extern void RenderTextChs(struct TextWindow *window);

/* 原址 0x08009F3C。只有 r0 传参，可以直接借 r3 跳到 ROM 末尾的汉化函数。 */
NAKED void RenderText(struct TextWindow *window)
{
    asm(
        "jump:\n"
        "    ldr r3, .LRenderTextChs\n"
        "    bx r3\n"
        "    .balign 4\n"
        ".LRenderTextChs: .word RenderTextChs\n"
        "    .org jump + 0x12C, 0xFF\n"
    );
}

#if 0 /* 日版原函数，保留 C 和 Thumb 汇编作对照。 */
#ifdef NONMATCHING
static inline void CopyFontTiles(const u16 *src, u16 *dst, u32 halfwords)
{
    vu32 *dma = (vu32 *)0x040000D4;

    dma[0] = (u32)src;
    dma[1] = (u32)dst;
    dma[2] = 0x80000000 | halfwords;
    (void)dma[2];
}

void RenderText(struct TextWindow *window)
{
    const u16 *text;
    u16 *dst;
    s16 i;

    if (!window->count || (window->flags & 1))
        return;
    /* bit0 标记本批已处理。旧队列只有字码，从末尾倒读，显存从低向高写。 */
    window->flags |= 1;
    text = window->text + window->count;
    dst = window->tiles + (window->lastTile - window->count * 2 + 1) * 16;

    for (i = 0; i < window->count; i++)
    {
        u16 code = *--text;
        int font;
        const u16 *tiles;
        const u16 *indices;

        if (!code)
            continue;
        font = (code >> 9) & 7;
        tiles = gFontTiles[font];
        indices = gFontIndices[font][code & 0x1FF];
        /* 窄字索引指向连续的上下两块。旧版 8×12 汉化也按每字 32 个 u16 传输。 */
        if (!gFontLarge[font])
        {
            CopyFontTiles(tiles + indices[0] * 32, dst, 32);
            dst += 32;
        }
        else
        {
            /* 日版大字有四个独立索引。显存低地址对应右列，先右后左。 */
            CopyFontTiles(tiles + indices[1] * 16, dst, 16);
            CopyFontTiles(tiles + indices[3] * 16, dst + 16, 16);
            CopyFontTiles(tiles + indices[0] * 16, dst + 32, 16);
            CopyFontTiles(tiles + indices[2] * 16, dst + 48, 16);
            dst += 64;
        }
    }
}
#else
NAKED void RenderText(struct TextWindow *window)
{
    asm(
        "    push {r4-r7, lr}\n"
        "    mov r7, r10\n"
        "    mov r6, r9\n"
        "    mov r5, r8\n"
        "    push {r5-r7}\n"
        "    mov r12, r0\n"
        "    ldrh r0, [r0, #2]\n"
        "    cmp r0, #0\n"
        "    bne .Lcheck\n"
        "    b .Ldone\n"
        ".Lcheck:\n"
        "    mov r0, r12\n"
        "    ldrb r1, [r0, #18]\n"
        "    mov r0, #1\n"
        "    and r0, r1\n"
        "    cmp r0, #0\n"
        "    bne .Ldone\n"
        "    mov r0, #1\n"
        "    orr r0, r1\n"
        "    mov r1, r12\n"
        "    strb r0, [r1, #18]\n"

        /* r7 points to the last code. r4 is the first destination tile. */
        "    ldrh r2, [r1, #2]\n"
        "    lsl r1, r2, #1\n"
        "    mov r3, r12\n"
        "    ldr r0, [r3, #4]\n"
        "    add r7, r0, r1\n"
        "    sub r7, #2\n"
        "    ldr r4, [r3, #8]\n"
        "    sub r0, r2, #1\n"
        "    lsl r0, r0, #1\n"
        "    add r0, #1\n"
        "    ldrh r6, [r3, #16]\n"
        "    sub r0, r6, r0\n"
        "    lsl r0, r0, #5\n"
        "    add r4, r4, r0\n"
        "    mov r0, #0\n"
        "    mov r9, r0\n"
        "    cmp r9, r2\n"
        "    bge .Ldone\n"
        "    ldr r5, .Ldma3\n"
        "    ldr r1, .Ltile\n"
        "    mov r8, r1\n"
        "    ldr r2, .Lmask\n"
        "    mov r10, r2\n"
        ".Lloop:\n"
        "    ldrh r3, [r7]\n"
        "    cmp r3, #0\n"
        "    beq .Lnext\n"
        /* Bits 9..11 select the font. Bits 0..8 index its glyph table. */
        "    add r1, r3, #0\n"
        "    mov r6, #224\n"
        "    lsl r6, r6, #4\n"
        "    and r1, r6\n"
        "    lsr r1, r1, #9\n"
        "    lsl r2, r1, #2\n"
        "    ldr r6, .Ltiles\n"
        "    add r0, r2, r6\n"
        "    ldr r6, [r0]\n"
        "    ldr r0, .Lindices\n"
        "    add r2, r2, r0\n"
        "    mov r0, r10\n"
        "    and r3, r0\n"
        "    ldr r2, [r2]\n"
        "    lsl r0, r3, #2\n"
        "    add r0, r0, r2\n"
        "    ldr r2, [r0]\n"
        "    lsl r1, r1, #1\n"
        "    ldr r3, .Llarge\n"
        "    add r1, r1, r3\n"
        "    ldrh r0, [r1]\n"
        "    cmp r0, #0\n"
        "    bne .Lwide\n"

        "    ldrh r2, [r2]\n"
        "    lsl r0, r2, #6\n"
        "    add r0, r6, r0\n"
        "    str r0, [r5]\n"
        "    str r4, [r5, #4]\n"
        "    ldr r0, .Lpair\n"
        "    str r0, [r5, #8]\n"
        "    ldr r0, [r5, #8]\n"
        "    add r4, #64\n"
        "    b .Lnext\n"
        "    .balign 4, 0\n"
        ".Ldma3:    .word 0x040000D4\n"
        ".Ltile:    .word 0x80000010\n"
        ".Lmask:    .word 0x1FF\n"
        ".Ltiles:   .word gFontTiles\n"
        ".Lindices: .word gFontIndices\n"
        ".Llarge:   .word gFontLarge\n"
        ".Lpair:    .word 0x80000020\n"

        ".Lwide:\n"
        /* Four separate tiles in index order 1, 3, 0, 2. */
        "    ldrh r1, [r2, #2]\n"
        "    lsl r0, r1, #5\n"
        "    add r0, r6, r0\n"
        "    str r0, [r5]\n"
        "    str r4, [r5, #4]\n"
        "    mov r3, r8\n"
        "    str r3, [r5, #8]\n"
        "    ldr r0, [r5, #8]\n"
        "    add r4, #32\n"
        "    ldrh r1, [r2, #6]\n"
        "    lsl r0, r1, #5\n"
        "    add r0, r6, r0\n"
        "    str r0, [r5]\n"
        "    str r4, [r5, #4]\n"
        "    str r3, [r5, #8]\n"
        "    ldr r0, [r5, #8]\n"
        "    add r4, #32\n"
        "    ldrh r3, [r2]\n"
        "    lsl r0, r3, #5\n"
        "    add r0, r6, r0\n"
        "    str r0, [r5]\n"
        "    str r4, [r5, #4]\n"
        "    mov r0, r8\n"
        "    str r0, [r5, #8]\n"
        "    ldr r0, [r5, #8]\n"
        "    add r4, #32\n"
        "    ldrh r2, [r2, #4]\n"
        "    lsl r0, r2, #5\n"
        "    add r0, r6, r0\n"
        "    str r0, [r5]\n"
        "    str r4, [r5, #4]\n"
        "    mov r1, r8\n"
        "    str r1, [r5, #8]\n"
        "    ldr r0, [r5, #8]\n"
        "    add r4, #32\n"
        ".Lnext:\n"
        "    sub r7, #2\n"
        "    mov r2, r9\n"
        "    lsl r0, r2, #16\n"
        "    mov r3, #128\n"
        "    lsl r3, r3, #9\n"
        "    add r0, r0, r3\n"
        "    lsr r6, r0, #16\n"
        "    mov r9, r6\n"
        "    asr r0, r0, #16\n"
        "    mov r1, r12\n"
        "    ldrh r1, [r1, #2]\n"
        "    cmp r0, r1\n"
        "    blt .Lloop\n"
        ".Ldone:\n"
        "    pop {r3-r5}\n"
        "    mov r8, r3\n"
        "    mov r9, r4\n"
        "    mov r10, r5\n"
        "    pop {r4-r7}\n"
        "    pop {r0}\n"
        "    bx r0\n"

        "    .balign 4, 0\n"
    );
}
#endif
#endif
