#include "font.h"

static inline int IsChinese(u16 code)
{
    u8 hi = code >> 8;
    return (code & 0xFF) && (hi == 1 || (hi >= 4 && hi <= 15)
        || hi == 0x40 || hi == 0x41 || (hi >= 0x44 && hi <= 0x4F));
}

/* 沿用窄字版的连续字库索引。每页跳过低字节 00，整页跳过 02、03、42、43。 */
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

/* 一次把 4 个 2bpp 像素展开为显存中的 4 个 4bpp 像素。 */
#define FOUR(n) (n), (n)+1, (n)+2, (n)+3
#define ROW(n) FOUR(n), FOUR((n)+0x10), FOUR((n)+0x20), FOUR((n)+0x30)
#define BLOCK(n) ROW(n), ROW((n)+0x100), ROW((n)+0x200), ROW((n)+0x300)
static const u16 sExpand2bpp[256] = {
    BLOCK(0), BLOCK(0x1000), BLOCK(0x2000), BLOCK(0x3000)
};
#undef BLOCK
#undef ROW
#undef FOUR

/* DMA3 立即按半字传输栈上拼好的一列。 */
static inline void CopyFontTiles(const u16 *src, u16 *dst, u32 halfwords)
{
    vu32 *dma = (vu32 *)0x040000D4;

    dma[0] = (u32)src;
    dma[1] = (u32)dst;
    dma[2] = 0x80000000 | halfwords;
    (void)dma[2];
}

/* 地图分配与显存上传共用此宽度，单位为像素。查字时去掉颜色位。 */
int TextGlyphWidth(u16 code)
{
    code &= ~0x3000;
    if (!(code & 0x1FF) || SKIP_COLUMN(code))
        return 8;
    if (IsChinese(code))
    {
        if (code <= 0x4F86)
            return 12;
        /* 末尾的半角数字、字母和符号占 8 像素。冴和全角标点占 12 像素。 */
        if (code <= 0x4FC4 || code == 0x4FC6 || code == 0x4FC7
            || code == 0x4FC9 || code == 0x4FCA
            || (code >= 0x4FCC && code <= 0x4FD0)
            || code == 0x4FD2 || code == 0x4FD3
            || code == 0x4FD6 || code == 0x4FD7 || code == 0x4FDB)
            return 8;
        return 12;
    }
    return gFontLarge[(code >> 9) & 7] ? 16 : 8;
}

/* 每个半字是 4 像素。展开图块的八行，避免每条竖条都在消隐期间循环寻址。 */
static inline void CopyHalfTile(const u16 *src, u16 *dst)
{
    dst[0] = src[0];
    dst[2] = src[2];
    dst[4] = src[4];
    dst[6] = src[6];
    dst[8] = src[8];
    dst[10] = src[10];
    dst[12] = src[12];
    dst[14] = src[14];
}

/* dst 指向临时列的左半或右半，另一半保持不动。 */
static void CopyStrip(u16 code, int strip, u16 *dst)
{
    const u16 *upper, *lower;
    int y;

    code &= ~0x3000;
    if (!(code & 0x1FF) || SKIP_COLUMN(code))
    {
        /* 索引 1 是文字底色。空格也可能与相邻汉字共用一列。 */
        for (y = 0; y < 16; y++)
            dst[y * 2] = 0x1111;
        return;
    }
    if (IsChinese(code))
    {
        unsigned index = ChineseGlyph(code);
        const u8 *src = gChineseFont + index * 36 + strip;

        /* 通常上下各留两行。g、j、p、q、y、；在 BMP 中向上收了一行，
         * 绘制时下移一行，恢复原字格中的位置。 */
        dst[0] = dst[2] = dst[30] = 0x1111;
        if (code == 0x4FB1 || code == 0x4FB4 || code == 0x4FBA
            || code == 0x4FBB || code == 0x4FC3 || code == 0x4FE2)
        {
            dst[4] = 0x1111;
            dst += 2;
        }
        else
            dst[28] = 0x1111;
        dst += 4;
        for (y = 0; y < 12; y += 4)
        {
            dst[y * 2] = sExpand2bpp[src[y * 3]];
            dst[y * 2 + 2] = sExpand2bpp[src[y * 3 + 3]];
            dst[y * 2 + 4] = sExpand2bpp[src[y * 3 + 6]];
            dst[y * 2 + 6] = sExpand2bpp[src[y * 3 + 9]];
        }
        return;
    }
    else
    {
        /* 原日文字库仍按原索引取图块，和汉字一起拼接。 */
        int font = (code >> 9) & 7;
        const u16 *tiles = gFontTiles[font];
        const u16 *indices = gFontIndices[font][code & 0x1FF];

        if (!gFontLarge[font])
        {
            upper = tiles + indices[0] * 32 + strip;
            lower = upper + 16;
        }
        else
        {
            upper = tiles + indices[strip >> 1] * 16 + (strip & 1);
            lower = tiles + indices[2 + (strip >> 1)] * 16 + (strip & 1);
        }
    }
    CopyHalfTile(upper, dst);
    CopyHalfTile(lower, dst + 16);
}

void RenderTextChs(struct TextWindow *window)
{
    const u16 *text = window->text;
    const u16 *p;
    u16 *dst;
    /* 栈上只暂存一列 8×16（64 字节），上、下图块各占 16 个 u16。 */
    u16 column[32];

    if (!window->count || (window->flags & 1) || !text
        || text[0] != TEXT_QUEUE_MAGIC || text[1] > window->capacity)
        return;
    window->flags |= 1;
    /* 旧版倒读字码、正向写显存。这里按行正读，逐列向低地址写，地图编号不变。 */
    dst = window->tiles + (window->lastTile - 1) * 16;
    for (p = text + 2; p < text + text[1]; )
    {
        const struct TextLine *line = (const struct TextLine *)p;
        int strip = line->skip >> 2;
        int half = 0;
        int i;

        for (i = 0; i < line->length; i++)
        {
            u16 code = line->codes[i];
            int strips = TextGlyphWidth(code) >> 2;

            /* 跳列前若已有左半列，先多补一条底色，与地图的向上对齐一致。 */
            if (half && SKIP_COLUMN(code))
                strips++;
            for (; strip < strips; strip++)
            {
                CopyStrip(code, strip, column + half);
                /* 甲乙两字依次拼成 [甲0 甲1] [甲2 乙0] [乙1 乙2]。 */
                half ^= 1;
                if (!half)
                {
                    CopyFontTiles(column, dst, 32);
                    dst -= 32;
                }
            }
            strip = 0;
        }
        /* 行末只写了左半时，补齐右半再上传，下一行从新列开始。 */
        if (half)
        {
            CopyStrip(0, 0, column + 1);
            CopyFontTiles(column, dst, 32);
            dst -= 32;
        }
        p = line->codes + line->length;
    }
}
