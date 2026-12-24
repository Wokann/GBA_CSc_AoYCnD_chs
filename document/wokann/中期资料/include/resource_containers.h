#ifndef RESOURCE_CONTAINERS_H
#define RESOURCE_CONTAINERS_H

#include "libgba\gba_types.h"

#define ROM_GRAPHIC_BLOCK_TILE_SIZE_MASK 0x003FFFFF

enum RomResourceTableKind {
    ROM_RESOURCE_RELATIVE_OFFSETS = 0,
    ROM_RESOURCE_ABSOLUTE_POINTERS = 1,
    ROM_RESOURCE_GRAPHIC_BLOCKS = 2,
};

struct RomGraphicBlock {
    u32 tileOffset;
    u32 tileSize;
    u32 type;
    u32 paletteOffset;
    u16 paletteSize;
    u8 paletteCompressed;
    u8 paletteStartRow;
};

struct RomResourceBlobInfo {
    u32 gbaAddress;
    u32 byteSize;
};

struct RomResourceTableInfo {
    u32 gbaAddress;
    u16 entryCount;
    u8 kind;
    u8 blobIndex;
};

extern const struct RomResourceBlobInfo gResourceBlobs[];
extern const u32 gResourceBlobCount;
extern const struct RomResourceTableInfo gResourceTables[];
extern const u32 gResourceTableCount;

extern const u32 gIntroMapOffsets[21];
extern const struct RomGraphicBlock gIntroGraphicBlocks[21];
extern const u32 gStripOffsets[20];
extern const u32 gUiTileOffsets[15];
extern const u32 gImageOffsets698d[43];
extern const u32 gImageOffsets798d[10];
extern const u32 gImageOffsets84a9[72];
extern const u32 gImagePointersB4a9[72];
extern const u32 gImagePointersB6a9[72];
extern const u32 gImageOffsetsB7a9[12];
extern const u32 gImagePointersBca9[12];
extern const u32 gImagePointersBda9[12];
extern const u32 gImageOffsetsBea9[79];
extern const u32 gImagePointersCca9[79];
extern const u32 gImagePointersCda9[79];
extern const u32 gImageOffsetsCea9[15];
extern const struct RomGraphicBlock gSceneGraphicBlocks[145];
extern const u32 gSceneMapOffsets[145];

#endif
