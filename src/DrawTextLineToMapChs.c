#include "font.h"

/* 一批文字可含多行。上传前继续追加，上传后首次绘制才回收旧行。 */
static void BeginDraw(struct TextWindow *window)
{
    u16 *text = window->text;
    int tile = window->lastTile - 1;
    u16 *p;

    if (text[0] == TEXT_QUEUE_MAGIC && text[1] >= 2 && text[1] <= window->capacity)
    {
        if (!(window->flags & 1) && window->count)
            return;

        /* 长句换短句时，旧的清空范围可能少算几列。只清仍指向旧字块的地图格，
         * 避免覆盖已经由界面重新绘制的格子。上下半块分别检查。 */
        for (p = text + 2; text + text[1] - p > LINE_HEADER_WORDS; )
        {
            struct TextLine *line = (struct TextLine *)p;
            int x, y;

            if (line->x < 0 || line->x + line->columns > 32
                || line->length > text + text[1] - line->codes)
                break;
            for (x = line->x; x < line->x + line->columns; x++, tile -= 2)
                for (y = line->y; y <= line->y + 1; y++)
                    if (y >= 0 && y < 32)
                    {
                        u16 *entry = window->map + y * 32 + x;
                        if ((*entry & 0xFFF) == tile + y - line->y)
                            *entry = BLANK_TILE;
                    }
            p = line->codes + line->length;
        }
    }
    window->flags &= ~1;
    window->count = 0;
    text[0] = TEXT_QUEUE_MAGIC;
    text[1] = 2;
}

/* 地图每行 32 格，y 为 -1 或 31 时只有半列落在地图内。 */
static void WriteColumn(u16 *map, int x, int y, u16 upper, u16 lower)
{
    if (y >= 0)
        map[y * 32 + x] = upper;
    if (y < 31)
        map[(y + 1) * 32 + x] = lower;
}

void DrawTextLineToMapChs(struct TextWindow *window, const u16 *source, s16 x, s16 y, s8 width)
{
    u16 *text = window->text;
    /* 栈上临时快照，占 256 字节。先读完本次输入，再改写窗口队列。 */
    u16 codes[128];
    int length = 0;
    int clearEnd, i, pixels;
    struct TextLine *line;

    x += window->xOffset;
    y += window->yOffset;
    if (width <= 0 || x >= 32 || y < -1 || y > 31 || !window->map || !text || window->capacity < 2)
        return;
    /* width 是原调用方本次要求的字符数，逐字显示时可能小于整行长度。
     * 0x80xx / 0xC0xx 都在此停止。低字节的原行长不参与拼字。 */
    clearEnd = x + width;
    if (source)
        while (length < width && !(source[length] & 0x8000))
        {
            codes[length] = source[length];
            length++;
        }
    BeginDraw(window);
    if (!source)
    {
        u16 *p;
        int start = x;

        /* 原程序在逐字绘制后用空指针清尾。将同一行的旧起点移到实际列末，
         * 否则会把 12 像素字形多占的列清掉。 */
        for (p = text + 2; p < text + text[1]; p = line->codes + line->length)
        {
            line = (struct TextLine *)p;
            if (line->y == y && line->logicalEnd == start)
                x = line->x + line->columns;
        }
    }
    else if (length && text[1] + LINE_HEADER_WORDS < window->capacity)
    {
        pixels = 0;
        if (x < 0)
        {
            pixels = x * 8;
            x = 0;
        }
        /* 左边完全出界的字不入队。首个部分可见的字由上传函数跳过左侧竖条。 */
        for (i = 0; i < length && pixels + TextGlyphWidth(codes[i]) <= 0; i++)
            pixels += TextGlyphWidth(codes[i]);
        line = (struct TextLine *)(text + text[1]);
        line->x = x;
        line->y = y;
        line->logicalEnd = clearEnd;
        line->skip = -pixels;
        line->length = line->columns = 0;
        for (; i < length; i++)
        {
            u16 code = codes[i];
            u16 palette = (code & 0x3000) ? code & 0xF000 : 0;
            int columns;

            /* 跳列控制码要保留完整地图格，先补齐前一字留下的半列。 */
            if (SKIP_COLUMN(code) && pixels > 0)
                pixels = (pixels + 7) & ~7;
            pixels += TextGlyphWidth(code);
            columns = (pixels + 7) >> 3;
            /* 分别检查地图边界、显存列预算、队列半字预算。新字写不下就停在整字边界。 */
            if (x + columns > 32 || window->count + columns > window->capacity
                || text[1] + LINE_HEADER_WORDS + line->length >= window->capacity)
                break;
            line->codes[line->length++] = code;
            /* 两个汉字合占三列。共享列已有地图项，只分配新增加的列。 */
            while (line->columns < columns)
            {
                int col = line->columns++;
                int tile = window->lastTile - (window->count + col) * 2;

                if (SKIP_COLUMN(code) && col == columns - 1)
                    continue;
                /* 对齐的空格可用固定空白块。跨列空格由 CopyStrip 分两半填底色。 */
                if (!(code & 0x1FF) && !(pixels & 7))
                    WriteColumn(window->map, x + col, y, BLANK_TILE, BLANK_TILE);
                else
                    WriteColumn(window->map, x + col, y, (tile - 1) | palette, tile | palette);
            }
        }
        if (line->columns)
        {
            text[1] += LINE_HEADER_WORDS + line->length;
            window->count += line->columns;
            x += line->columns;
        }
    }
    if (x < 0)
        x = 0;
    for (; x < clearEnd && x < 32; x++)
        WriteColumn(window->map, x, y, BLANK_TILE, BLANK_TILE);
}
