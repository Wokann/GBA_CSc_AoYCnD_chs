#include "eeprom.h"

#define NAKED __attribute__((naked))

extern const EEPROMConfig gEEPROM512;
extern const EEPROMConfig gEEPROM8K;

u16 EEPROMConfigure(u16 kbits)
{
    u16 error = 0;
    if (kbits == 4)
        gEEPROMConfig = &gEEPROM512;
    else if (kbits == 64)
        gEEPROMConfig = &gEEPROM8K;
    else
    {
        gEEPROMConfig = &gEEPROM512;
        error = 1;
    }
    return error;
}

#define REG_IME (*(vu16 *)0x04000208)
#define REG_WAITCNT (*(vu16 *)0x04000204)
#define REG_DMA3SAD (*(const void *volatile *)0x040000D4)
#define REG_DMA3DAD (*(void *volatile *)0x040000D8)
#define REG_DMA3CNT (*(vu32 *)0x040000DC)
#define REG_DMA3CNT_H (*(vu16 *)0x040000DE)

void DMA3Transfer(const void *src, void *dest, u16 count)
{
    u16 ime = REG_IME;
    REG_IME = 0;
    REG_WAITCNT = (REG_WAITCNT & 0xF8FF) | gEEPROMConfig->waitcnt;
    REG_DMA3SAD = src;
    REG_DMA3DAD = dest;
    REG_DMA3CNT = count | 0x80000000;
    while (REG_DMA3CNT_H & 0x8000)
        ;
    REG_IME = ime;
}

/* EEPROM读写函数需避开前0x10字节，是因为gbarunner2通过识别eeprom函数前0x10字节并替换sram补丁 */
/* 为兼容gbarunner2运行，留出这部分数据不做改动，否则会白屏无法运行 */
/* 同时GBA Tool advance 的是否打过sram补丁也以同样方式进行识别。 */
/* ezode的auto模式为通过文件头0xA0的game code识别clean rom的存档格式 */
/* 故必须强制切换eeprom8k或sram才可运行（也可将game code改为铸剑3、蜡笔食都等32MB eeprom） */
NAKED u16 EEPROMRead(u16 address, u16 *data)
{
    asm(
        ".LReadStart:\n"
        "    push {r4-r6, lr}\n"
        "    sub sp, #0x88\n"
        "    add r5, r1, #0\n"
        "    lsl r0, r0, #16\n"
        "    lsr r3, r0, #16\n"
        "    ldr r0, .LReadConfig\n"
        "    ldr r0, [r0]\n"
        "    ldrh r0, [r0, #4]\n"
        "    add sp, #0x88\n"
        "    add r1, r5, #0\n"
        "    add r0, r3, #0\n"
        "    pop {r4-r6}\n" /* 到此处为止的代码为将数据还原回初始输入的r0、r1和堆栈（除lr） */
        ".LReadConfig:\n"
        "    push {r0-r2}\n" /* r0用作跳转地址，r1用作读写标记 */
        "    mov r1, #0\n" /* 读取存档 */
        "    ldr r0, .LReadFix\n"
        "    mov pc, r0\n" /* 跳至修复代码 */
        ".LReadFix: .word Save_Fix\n"
        "    .org .LReadStart + 0xB0, 0xFF\n"
    );
}

#if 0
u16 EEPROMRead(u16 address, u16 *data)
{
    u16 buffer[0x44];
    u16 *ptr;
    u8 t1, t2;
    u16 value;

    if (address >= gEEPROMConfig->size)
        return EEPROM_OUT_OF_RANGE;

    ptr = buffer;
    (u8 *)ptr += (gEEPROMConfig->address_width << 1) + 1;
    ((u8 *)ptr)++;
    for (t1 = 0; t1 < gEEPROMConfig->address_width; t1++)
    {
        *(ptr--) = address;
        address >>= 1;
    }
    *(ptr--) = 1;
    *ptr = 1;

    DMA3Transfer(buffer, (u16 *)0x0D000000, gEEPROMConfig->address_width + 3);
    DMA3Transfer((u16 *)0x0D000000, buffer, 0x44);

    ptr = buffer + 4;
    data += 3;
    for (t1 = 0; t1 < 4; t1++)
    {
        value = 0;
        for (t2 = 0; t2 < 0x10; t2++)
        {
            value <<= 1;
            value |= (*ptr++) & 1;
        }
        *(data--) = value;
    }
    return 0;
}
#endif

u16 EEPROMWrite(u16 address, const u16 *data, u8 wait);

u16 EEPROMWriteBlock(u16 address, const u16 *data)
{
    return EEPROMWrite(address, data, 1);
}

NAKED u16 EEPROMWrite(u16 address, const u16 *data, u8 wait)
{
    asm(
        ".LWriteStart:\n"
        "    push {r4-r7, lr}\n"
        "    sub sp, #0xB0\n"
        "    add r5, r1, #0\n"
        "    lsl r0, r0, #16\n"
        "    lsr r1, r0, #16\n"
        "    lsl r2, r2, #24\n"
        "    lsr r7, r2, #24\n"
        "    ldr r0, .LWriteConfig\n"
        "    add sp, #0xB0\n"
        "    add r0, r1, #0\n"
        "    add r1, r5, #0\n"
        "    add r2, r7, #0\n"
        "    pop {r4-r7}\n" /* 到此处为止的代码为将数据还原回初始输入的r0、r1和堆栈（除lr） */
        "    push {r0-r2}\n" /* r0用作跳转地址，r1记录读写类别 */
        ".LWriteConfig:\n"
        "    mov r1, #1\n" /* 写入存档 */
        "    ldr r0, .LWriteFix\n"
        "    mov pc, r0\n" /* 跳至修复代码 */
        "    .balign 4, 0\n"
        ".LWriteFix: .word Save_Fix\n"
        "    .org .LWriteStart + 0x160, 0xFF\n"
    );
}

#if 0
#define REG_VCOUNT (*(vu16 *)0x04000006)
#define REG_EEPROM (*(vu16 *)0x0D000000)

u16 EEPROMWrite(u16 address, const u16 *data, u8 wait)
{
    u16 buffer[0x52];
    vu16 timeout_flag;
    vu16 prev_vcount;
    vu16 current_vcount;
    vu32 passed_scanlines;
    u16 ret;
    u32 r2;
    u8 i;
    u8 j;
    u16 *ptr;

    if (address >= gEEPROMConfig->size)
        return EEPROM_OUT_OF_RANGE;

    ptr = (u16 *)(0x42 + (u32)buffer + (u32)(gEEPROMConfig->address_width * 2) + 0x42);
    *ptr-- = 0;
    for (i = 0; i < 4; i++)
    {
        r2 = *data++;
        for (j = 0; j < 16; j++)
        {
            *ptr = r2;
            ptr--;
            r2 >>= 1;
        }
    }

    for (i = 0; i < gEEPROMConfig->address_width; i++)
    {
        *ptr = address;
        ptr--;
        address >>= 1;
    }
    *ptr-- = 0;
    *ptr-- = 1;

    DMA3Transfer(buffer, (u16 *)0x0D000000, gEEPROMConfig->address_width + 0x43);
    ret = 0;
    timeout_flag = 0;
    prev_vcount = REG_VCOUNT;
    passed_scanlines = 0;

    while (1)
    {
        if (!timeout_flag)
        {
            if (REG_EEPROM & 1)
            {
                timeout_flag++;
                if (!wait)
                    break;
            }
        }

        current_vcount = REG_VCOUNT;
        if (current_vcount != prev_vcount)
        {
            if (current_vcount > prev_vcount)
                passed_scanlines += current_vcount - prev_vcount;
            else
                passed_scanlines += current_vcount - (prev_vcount - 0xE4);

            if (passed_scanlines > 0x88)
            {
                if (timeout_flag)
                    break;
                if (REG_EEPROM & 1)
                    break;
                ret = 0xC001;
                break;
            }
            prev_vcount = current_vcount;
        }
    }

    return ret;
}
#endif

u16 EEPROMCompare(u16 address, const u16 *data)
{
    u16 buffer[4];
    u16 *ptr;
    u16 result = 0;
    u8 i;

    if (address >= gEEPROMConfig->size)
        return EEPROM_OUT_OF_RANGE;
    EEPROMRead(address, buffer);
    ptr = buffer;
    for (i = 0; i < 4; i++)
    {
        if (*data++ != *ptr++)
        {
            result = 0x8000;
            break;
        }
    }
    return result;
}

u16 EEPROMWriteVerify(u16 address, const u16 *data)
{
    u16 result;
    u8 i;
    for (i = 0; i < 3; i++)
    {
        result = EEPROMWriteBlock(address, data);
        if (!result)
        {
            result = EEPROMCompare(address, data);
            if (!result)
                break;
        }
    }
    return result;
}
