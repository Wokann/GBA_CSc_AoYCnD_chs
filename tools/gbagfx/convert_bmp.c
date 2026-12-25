/* Windows indexed BMP support for the existing gbagfx conversion path. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "global.h"
#include "convert_bmp.h"

static unsigned Read16(const unsigned char *p) { return p[0] | (unsigned)p[1] << 8; }
static unsigned Read32(const unsigned char *p) { return Read16(p) | Read16(p + 2) << 16; }
static void Put16(unsigned char *p, unsigned v) { p[0] = v; p[1] = v >> 8; }
static void Put32(unsigned char *p, unsigned v) { Put16(p, v); Put16(p + 2, v >> 16); }

void ReadBmp(char *path, struct Image *image)
{
    ReadBmpGrid(path, image, 8);
}

void ReadBmpGrid(char *path, struct Image *image, int grid)
{
    FILE *file = fopen(path, "rb");
    unsigned char header[54], *row;
    unsigned dib, offset, colors, depth, stride, x, y;
    int width, height, targetDepth = image->bitDepth;
    if (!file || fread(header, 1, sizeof(header), file) != sizeof(header))
        FATAL_ERROR("Failed to read BMP header: %s\n", path);
    dib = Read32(header + 14);
    offset = Read32(header + 10);
    width = (int)Read32(header + 18);
    height = (int)Read32(header + 22);
    depth = Read16(header + 28);
    colors = Read32(header + 46);
    if (header[0] != 'B' || header[1] != 'M' || dib < 40 || dib > 124
        || Read16(header + 26) != 1 || Read32(header + 30) || (depth != 4 && depth != 8))
        FATAL_ERROR("BMP must use uncompressed 4-bit or 8-bit indexed pixels: %s\n", path);
    if (width <= 0 || width > 8192 || !height || height < -8192 || height > 8192
        || grid <= 0 || width % grid || height % grid || (targetDepth != 4 && targetDepth != 8))
        FATAL_ERROR("Invalid BMP dimensions or output bit depth: %s\n", path);
    if (!colors) colors = 1U << depth;
    if (colors > (1U << depth) || offset < 14 + dib + colors * 4)
        FATAL_ERROR("Invalid BMP palette: %s\n", path);
    image->width = width;
    image->height = height < 0 ? -height : height;
    image->hasPalette = true;
    image->hasTransparency = false;
    image->palette.numColors = colors;
    memset(image->palette.colors, 0, sizeof(image->palette.colors));
    if (fseek(file, 14 + dib, SEEK_SET)) FATAL_ERROR("Cannot seek BMP palette.\n");
    for (x = 0; x < colors; x++) {
        unsigned char color[4];
        if (fread(color, 1, 4, file) != 4) FATAL_ERROR("Truncated BMP palette.\n");
        image->palette.colors[x] = (struct Color){color[2], color[1], color[0]};
    }
    stride = (width * depth + 31) / 32 * 4;
    row = malloc(stride);
    image->pixels = calloc(((size_t)width * image->height * targetDepth + 7) / 8, 1);
    if (!row || !image->pixels) FATAL_ERROR("Out of memory reading BMP.\n");
    if (fseek(file, offset, SEEK_SET)) FATAL_ERROR("Cannot seek BMP pixels.\n");
    for (y = 0; y < (unsigned)image->height; y++) {
        unsigned target = height < 0 ? y : image->height - y - 1;
        if (fread(row, 1, stride, file) != stride) FATAL_ERROR("Truncated BMP pixels.\n");
        for (x = 0; x < (unsigned)width; x++) {
            unsigned value = depth == 8 ? row[x] : (row[x / 2] >> (4 * (1 - x % 2))) & 15;
            size_t pixel = (size_t)target * width + x;
            if (value >= colors || (targetDepth == 4 && value > 15))
                FATAL_ERROR("BMP palette index %u at (%u,%u) cannot fit %dbpp: %s\n",
                    value, x, target, targetDepth, path);
            if (targetDepth == 8) image->pixels[pixel] = value;
            else image->pixels[pixel / 2] |= value << (4 * (1 - pixel % 2));
        }
    }
    free(row);
    fclose(file);
}

void ReadBmpPalette(char *path, struct Palette *palette)
{
    struct Image image = {0};
    image.bitDepth = 8;
    ReadBmp(path, &image);
    *palette = image.palette;
    free(image.pixels);
}

void WriteBmp(char *path, struct Image *image)
{
    FILE *file = fopen(path, "wb");
    unsigned char header[54] = {0}, *row;
    unsigned colors = image->hasPalette ? image->palette.numColors : 1U << image->bitDepth;
    unsigned stride = (image->width + 3) & ~3U, x, y, offset = 54 + colors * 4;
    if (!file) FATAL_ERROR("Cannot write BMP: %s\n", path);
    header[0] = 'B'; header[1] = 'M';
    Put32(header + 2, offset + stride * image->height);
    Put32(header + 10, offset); Put32(header + 14, 40);
    Put32(header + 18, image->width); Put32(header + 22, image->height);
    Put16(header + 26, 1); Put16(header + 28, 8);
    Put32(header + 34, stride * image->height); Put32(header + 46, colors);
    if (fwrite(header, 1, sizeof(header), file) != sizeof(header)) FATAL_ERROR("Cannot write BMP header.\n");
    for (x = 0; x < colors; x++) {
        unsigned char gray = colors > 1 ? x * 255 / (colors - 1) : 0;
        struct Color color = image->hasPalette ? image->palette.colors[x] : (struct Color){gray, gray, gray};
        unsigned char entry[4] = {color.blue, color.green, color.red, 0};
        if (fwrite(entry, 1, 4, file) != 4) FATAL_ERROR("Cannot write BMP palette.\n");
    }
    row = calloc(stride, 1);
    if (!row) FATAL_ERROR("Out of memory writing BMP.\n");
    for (y = image->height; y > 0; y--) {
        for (x = 0; x < (unsigned)image->width; x++) {
            size_t pixel = (size_t)(y - 1) * image->width + x;
            row[x] = image->bitDepth == 8 ? image->pixels[pixel]
                : (image->pixels[pixel / 2] >> (4 * (1 - pixel % 2))) & 15;
        }
        if (fwrite(row, 1, stride, file) != stride) FATAL_ERROR("Cannot write BMP pixels.\n");
    }
    free(row);
    if (fclose(file)) FATAL_ERROR("Cannot close BMP.\n");
}
