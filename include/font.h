#ifndef FONT_H
#define FONT_H

#include "gba_types.h"

#define NAKED __attribute__((naked))

struct TextWindow {
    u16 capacity;
    u16 count;
    u16 *text;
    u16 *tiles;
    u16 *map;
    u16 lastTile;
    u8 flags;
    u8 unk13;
    s8 xOffset;
    s8 yOffset;
};

extern struct TextWindow gTextWindow;
extern const u16 *const gFontTiles[];
extern const u16 *const *const gFontIndices[];
extern const u16 gFontLarge[];
extern const u16 gChineseFont[];

void DrawTextLineToMap(struct TextWindow *window, const u16 *source, s16 x, s16 y, s8 width);
u16 *GetTextMap(void);
void RenderText(struct TextWindow *window);
void SetTextMapEntry(u16 *entry, u16 value, u8 skip);

#endif
