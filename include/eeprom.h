#ifndef EEPROM_H
#define EEPROM_H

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
void DMA3Transfer(const void *src, void *dest, u16 count);

#endif
