#include "gba_types.h"

typedef struct EEPROMConfig
{
    u32 byte_size;
    u16 size;
    u16 waitcnt;
    u8 address_width;
} EEPROMConfig;

#define EEPROM_OUT_OF_RANGE 0x80FF
extern const EEPROMConfig *gEEPROMConfig;
#define REG_VCOUNT (*(vu16 *)0x04000006)
#define REG_EEPROM (*(vu16 *)0x0D000000)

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

u16 EEPROMWrite(u16 address, const u16 *data, u8 wait);

u16 EEPROMWriteBlock(u16 address, const u16 *data)
{
    return EEPROMWrite(address, data, 1);
}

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
