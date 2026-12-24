#ifndef PACKAGE_H
#define PACKAGE_H

#include "gba_types.h"

/* gbapack encodes pointers relative to their own field unless noted. */
struct Graphic {
    const u32 *tiles;
    u32 sizeAndDestination;
    u16 width;
    u16 flags;
    const void *palette;
    u16 paletteSize;
    u8 paletteCompression;
    u8 paletteRow;
};

struct BGMap {
    u16 unknown0, unknown2;
    u16 width, height;
};

struct PaletteFrames {
    u8 count;
    u8 firstColor, lastColor;
    u8 reserved;
} __attribute__((packed));

/* All three offsets start at the beginning of this record. */
struct StageMap {
    const u16 *metatiles;
    const u16 *attributes;
    const u16 *screens;
};

#endif

