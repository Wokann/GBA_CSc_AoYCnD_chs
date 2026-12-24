/* Build a 4bpp or 8bpp tile bank and a cropped text-mode BG map from an indexed BMP. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "convert_bmp.h"

struct Tile { unsigned char pixels[64]; };
static struct Tile tiles[1024];
static unsigned count, firstTile;

static void fail(const char *msg)
{
    fprintf(stderr, "bgmap: %s\n", msg);
    exit(1);
}

static unsigned number(const char *s)
{
    char *end;
    unsigned long n = strtoul(s, &end, 0);
    if (!*s || *end || n > 1048576) fail("invalid argument");
    return n;
}

static unsigned intern(const struct Tile *tile)
{
    for (unsigned i = firstTile; i < count; i++)
        if (!memcmp(tile, tiles + i, sizeof(*tile))) return i;
    if (count == 1024) fail("more than 1023 distinct tiles");
    tiles[count] = *tile;
    return count++;
}

static void save(const char *path, const void *data, size_t size)
{
    FILE *f = fopen(path, "wb");
    if (!f || fwrite(data, 1, size, f) != size || fclose(f)) fail("cannot write output");
}

int buildStrips(int argc, char **argv);
int buildMetatiles(int argc, char **argv);
int buildBanks(int argc, char **argv);

int main(int argc, char **argv)
{
    if (argc > 1 && !strcmp(argv[1], "strips")) return buildStrips(argc, argv);
    if (argc > 1 && !strcmp(argv[1], "compose")) return buildMetatiles(argc, argv);
    if (argc > 1 && (!strcmp(argv[1], "maps") || !strcmp(argv[1], "frames")))
        return buildBanks(argc, argv);
    if (argc < 8)
        fail("input.bmp out.bpp out.map width height firstColor colors [-4bpp] [-even] [-skip-padding] [-start n] [-defer n | -last] [-row x y bank]");
    struct Image image = {0};
    image.bitDepth = 8;
    ReadBmp(argv[1], &image);
    unsigned w = number(argv[4]), h = number(argv[5]), base = number(argv[6]), colors = number(argv[7]);
    unsigned stride = image.width / 8, size = stride * (image.height / 8);
    if (!w || !h || w > stride || h > (unsigned)image.height / 8 || !colors || base + colors > 256 || (base & 15))
        fail("invalid map or palette dimensions");
    unsigned char *map = calloc(w * h, 2);
    unsigned start = 0, defer = 0;
    int fourBit = 0, even = 0, skipPadding = 0;
    if (!map) fail("out of memory");
    for (int i = 8; i < argc; ) {
        const char *option = argv[i++];
        if (!strcmp(option, "-4bpp")) {
            fourBit = 1;
            continue;
        }
        if (!strcmp(option, "-even")) {
            even = 1;
            continue;
        }
        if (!strcmp(option, "-skip-padding")) {
            skipPadding = 1;
            continue;
        }
        if (!strcmp(option, "-last")) {
            defer = size;
            continue;
        }
        if (i >= argc) fail("missing argument");
        if (!strcmp(option, "-start")) start = number(argv[i++]);
        else if (!strcmp(option, "-defer")) defer = number(argv[i++]);
        else if (!strcmp(option, "-row") && i + 2 < argc) {
            unsigned x = number(argv[i++]);
            unsigned y = number(argv[i++]);
            unsigned row = number(argv[i++]);
            if (x >= w || y >= h || row > 15) fail("invalid map palette row");
            map[2 * (y * w + x) + 1] = row + 1;
        } else fail("unknown or incomplete option");
    }
    if (start >= size || defer > size || (start && defer)) fail("invalid scan order");
    if (fourBit && (base || colors > 16)) fail("4bpp input must use indices 0..15");
    count = firstTile = fourBit ? 0 : 1;
    struct Tile first = {{0}};
    for (unsigned pass = 0; pass <= (defer != 0); pass++) {
        for (unsigned j = 0; j < (pass ? defer : size); j++) {
            unsigned pos = (start + j) % size, x = pos % stride, y = pos / stride;
            struct Tile t;
            for (unsigned k = 0; k < 8; k++)
                memcpy(t.pixels + 8*k, image.pixels + (8*y+k)*image.width + 8*x, 8);
            if (!pos) first = t;
            /* Some backgrounds allocate their corner pattern after the artwork. */
            if (pos < defer && (!memcmp(&t, &first, sizeof(t))) != pass) continue;
            for (unsigned k = 0; k < 64; k++) {
                unsigned c = t.pixels[k];
                if (c && (c < base || c >= base + colors)) fail("pixel outside the loaded palette");
            }
            if (skipPadding && (x >= w || y >= h) && !memcmp(&t, &(struct Tile){0}, sizeof(t)))
                continue;
            unsigned index = intern(&t);
            if (x >= w || y >= h) continue;
            unsigned char *entry = map + 2*(y*w+x);
            unsigned row = entry[1] ? entry[1] - 1 : t.pixels[0] ? (t.pixels[0] - base) >> 4 : 0;
            entry[0] = index;
            entry[1] = (index >> 8) | (row << 4);
        }
    }
    if (even && count % 2) count++;
    if (fourBit) {
        unsigned char packed[1024 * 32];
        for (unsigned i = 0; i < count; i++)
            for (unsigned j = 0; j < 32; j++)
                packed[i*32+j] = tiles[i].pixels[2*j] | (tiles[i].pixels[2*j+1] << 4);
        save(argv[2], packed, count * 32);
    } else {
        save(argv[2], tiles, count * sizeof(*tiles));
    }
    save(argv[3], map, 2*w*h);
    free(map);
    free(image.pixels);
    return 0;
}
