#ifndef FONT_H
#define FONT_H

#include "gba_types.h"

#define NAKED __attribute__((naked))

/* 原游戏按固定偏移访问这些字段。0x08008E78 把 text 指向窗口基址 + 0x18。
 * capacity 以 u16 为单位，菜单 44，剧情 66。新版还用同一个值限制显存列数。
 * count 在旧版统计入队的字码数，在新版统计所有行实际分配的 8×16 列数。 */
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

/* 新版复用 window->text，整个队列按 u16 排列：
 * [标记][已用半字数，含这两项][行头][字码...][行头][字码...]...
 * 行头占 6 字节。codes[1] 标出变长数据的起点，下一行从 codes + length 开始。
 * 这里没有 ROM 文本的行末字，也不能用 sizeof(struct TextLine) 跨行。 */
struct TextLine {
    s8 x, y;             /* 起点，单位为地图格 */
    u8 length, columns;  /* 本次保留的字码数、占用的图块列数 */
    u8 skip;             /* 首字左侧已裁去的像素数 */
    u8 logicalEnd;       /* 调用方按旧字宽计算的清空起点 */
    u16 codes[1];
};

#define TEXT_QUEUE_MAGIC 0xF017
#define LINE_HEADER_WORDS 3
#define BLANK_TILE 0x201
#define SKIP_COLUMN(code) (((code) & 0xE00) == 0x200)

int TextGlyphWidth(u16 code);
void DrawTextLineToMapChs(struct TextWindow *window, const u16 *source, s16 x, s16 y, s8 width);

void DrawTextLineToMap(struct TextWindow *window, const u16 *source, s16 x, s16 y, s8 width);
u16 *GetTextMap(void);
void RenderText(struct TextWindow *window);
void SetTextMapEntry(u16 *entry, u16 value, u8 skip);

#endif
