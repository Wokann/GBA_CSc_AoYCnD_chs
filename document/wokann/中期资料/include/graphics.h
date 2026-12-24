#ifndef GRAPHICS_H
#define GRAPHICS_H

#include "libgba/gba_types.h"

#if defined(LANG_JP) && defined(LANG_CHS)
#error Select only one graphics language
#elif defined(LANG_JP)
#define GRAPHIC_REGION jp
#elif defined(LANG_CHS)
#define GRAPHIC_REGION chs
#else
#error Define LANG_JP or LANG_CHS
#endif

#define GRAPHIC_STRINGIFY_RAW(path) #path
#define GRAPHIC_STRINGIFY(path) GRAPHIC_STRINGIFY_RAW(path)
#define GRAPHIC_PATH(path) GRAPHIC_STRINGIFY(path)


#define ARRAY_COUNT(array) (sizeof(array) / sizeof((array)[0]))

struct GraphicBlock {
    u32 tileOffset, tileSize, format, paletteOffset;
    u16 paletteSize;
    u8 paletteCompressed, paletteRow;
};

struct GraphicTilemap {
    u16 header0, header1, width, height;
};

/* Header.c 中的资源记录；打包时将引用编码为游戏使用的相对偏移。 */
struct GraphicResource {
    const u32 *tiles;
    u32 tileSize, format;
    const u16 *palette;
    u16 paletteSize;
    u8 paletteCompressed, paletteRow;
};

struct MapResource {
    struct GraphicTilemap header;
    const u16 *entries;
    u32 size;
};

struct MetatileMapResource {
    const u16 *metatiles;
    const u16 *attributes;
    const u16 *screens;
};

struct SpritePart {
    u16 attr0, attr1, attr2;
    s8 x, y;
};

struct SpriteFrameResource {
    const struct SpritePart *parts;
    u16 count;
    u8 graphicIndex;
};

enum { ANIMATION_STOP = -1, ANIMATION_JUMP = -2 };

struct AnimationStep {
    u8 frame;
    s8 duration;
} __attribute__((packed));

struct PaletteAnimationResource {
    const u16 *frames;
    u16 frameCount, colorsPerFrame;
    u8 firstColor, reserved;
};

extern const u32 gPackage00_MapOffsets[];
extern const struct GraphicBlock gPackage01_GraphicBlocks[];

#endif
