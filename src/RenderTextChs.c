#include "font.h"

static inline int IsChinese(u16 code)
{
    u8 hi = code >> 8;
    return (code & 0xFF) && (hi == 1 || (hi >= 4 && hi <= 15)
        || hi == 0x40 || hi == 0x41 || (hi >= 0x44 && hi <= 0x4F));
}

/* The charmap omits low byte zero and the control pages 02, 03, 42 and 43. */
static inline unsigned ChineseGlyph(u16 code)
{
    unsigned row = code >> 8;

    if (row == 1)
        row = 0;
    else if (row < 0x40)
        row -= 3;
    else if (row < 0x44)
        row -= 0x33;
    else
        row -= 0x35;
    return row * 255 + (code & 0xFF) - 1;
}

static inline void CopyFontTiles(const u16 *src, u16 *dst, u32 halfwords)
{
    vu32 *dma = (vu32 *)0x040000D4;

    dma[0] = (u32)src;
    dma[1] = (u32)dst;
    dma[2] = 0x80000000 | halfwords;
    (void)dma[2];
}

void RenderTextChs(struct TextWindow *window)
{
    const u16 *text;
    u16 *dst;
    s16 i;

    if (!window->count || (window->flags & 1))
        return;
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
        if (IsChinese(code))
        {
            CopyFontTiles(gChineseFont + ChineseGlyph(code) * 32, dst, 32);
            dst += 32;
            continue;
        }
        font = (code >> 9) & 7;
        tiles = gFontTiles[font];
        indices = gFontIndices[font][code & 0x1FF];
        if (!gFontLarge[font])
        {
            CopyFontTiles(tiles + indices[0] * 32, dst, 32);
            dst += 32;
        }
        else
        {
            CopyFontTiles(tiles + indices[1] * 16, dst, 16);
            CopyFontTiles(tiles + indices[3] * 16, dst + 16, 16);
            CopyFontTiles(tiles + indices[0] * 16, dst + 32, 16);
            CopyFontTiles(tiles + indices[2] * 16, dst + 48, 16);
            dst += 64;
        }
    }
}
