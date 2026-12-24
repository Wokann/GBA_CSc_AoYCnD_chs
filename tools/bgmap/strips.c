/* Scan horizontal strips cut from indexed BMPs. Coordinates are in 8x8 tiles.
 * A strip can span several pictures; scan across the entire row before moving down. */
#include "gfx.h"
#include "convert_bmp.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Tile { unsigned char bytes[32]; };
struct Source {
    const char *name;
    struct Image image;
    unsigned *slots;
    unsigned char *mirror;
};
struct Rect { struct Source *source; unsigned x, y, w, h; };

static struct Tile bank[1024];
static unsigned used, line, base, limit;
static unsigned char reserved[1024];
static int flips;
static struct Source *sources;
static unsigned count;

static void fail(const char *message)
{
    fprintf(stderr, "bgmap strips (line %u): %s\n", line, message);
    exit(1);
}

static unsigned number(const char *s)
{
    char *end;
    unsigned long n;
    if (!s || *s < '0' || *s > '9') fail("expected a nonnegative integer");
    n = strtoul(s, &end, 10);
    if (*end || n > 1024) fail("integer outside 0..1024");
    return (unsigned)n;
}

static char *next(void) { return strtok(NULL, " \t\r\n"); }

static struct Source *source(char *name)
{
    if (!name) fail("expected a BMP name");
    unsigned i;
    for (i = 0; i < count; i++)
        if (!strcmp(sources[i].name, name)) break;
    if (i == count) fail("unknown BMP name");
    return sources + i;
}

static struct Rect rectangle(char *name)
{
    struct Rect r;
    r.source = source(name);
    r.x = number(next());
    r.y = number(next());
    r.w = number(next());
    r.h = number(next());
    if (!r.w || !r.h || (r.x + r.w)*8 > r.source->image.width ||
        (r.y + r.h)*8 > r.source->image.height)
        fail("rectangle outside BMP");
    return r;
}

static unsigned entry(struct Rect r, unsigned x, unsigned y, int unique, int compact, unsigned preferred)
{
    struct Image *image = &r.source->image;
    unsigned col = r.x + x, row = r.y + y;
    unsigned pos = row * (image->width / 8) + col;
    unsigned *slot = r.source->slots + pos;
    const unsigned char *src = image->pixels + row * 8 * image->width + col * 8;
    unsigned flip = r.source->mirror[pos];
    unsigned flags = ((src[0] >> 4) << 12) | (flip << 10), i;
    struct Tile tile = {{0}};
    if (*slot) return *slot - 1;
    struct Tile original;
    for (unsigned orientation = 0; orientation < 4; orientation++) {
        unsigned transform = flip ^ orientation;
        memset(&tile, 0, sizeof(tile));
        for (i = 0; i < 64; i++) {
            unsigned x = (i % 8) ^ ((transform & 1) ? 7 : 0);
            unsigned y = (i / 8) ^ ((transform & 2) ? 7 : 0);
            unsigned color = src[y * image->width + x];
            if ((color >> 4) != (flags >> 12)) fail("multiple palette rows in a 4bpp tile");
            tile.bytes[i/2] |= (color & 15) << (4 * (i % 2));
        }
        if (orientation == 0) original = tile;
        i = used;
        if (preferred && !memcmp(bank + preferred - 1, &tile, sizeof(tile)))
            i = preferred - 1;
        else if (unique == 1 || compact)
            for (i = 0; i < used; i++)
                if (!reserved[i] && !memcmp(bank + i, &tile, sizeof(tile))) break;
        if (i < used) {
            flags ^= orientation << 10;
            break;
        }
        /* Store new art in the requested orientation. */
        if (!flips || (unique != 1 && !compact)) break;
    }
    if (i == used) {
        if (used == 1024) fail("too many distinct tiles");
        reserved[used] = unique == 2 && !compact;
        bank[used++] = original;
    }
    *slot = (flags | (base + i)) + 1;
    return *slot - 1;
}

/* Several historic slots can contain identical pixels. Reuse an earlier
 * complete 16x16 cell if all four tiles agree and no explicit slot conflicts. */
static void share_cells(unsigned *maps, size_t start, struct Rect r)
{
    unsigned x, y, i, j;
    size_t k;
    for (y = 0; y < r.h; y += 2) for (x = 0; x < r.w; x += 2) {
        unsigned at = y * r.w + x;
        unsigned delta[4] = {0, 1, r.w, r.w + 1};
        for (k = 0; k < start; k += r.w * r.h) {
            for (i = 0; i < 4; i++) {
                j = at + delta[i];
                unsigned a = maps[k + j], b = maps[start + j];
                if (a == b) continue;
                if ((a >> 10) != (b >> 10) ||
                    r.source->slots[(r.y + j/r.w)*(r.source->image.width/8) + r.x + j%r.w] != 0 ||
                    memcmp(&bank[(a & 1023)-base], &bank[(b & 1023)-base], sizeof(struct Tile))) break;
            }
            if (i == 4) {
                for (i = 0; i < 4; i++) maps[start + at + delta[i]] = maps[k + at + delta[i]];
                break;
            }
        }
    }
}

static size_t compile(FILE *file, unsigned **output, int compact)
{
    char buf[4096], *op, *name;
    struct Rect parts[128];
    unsigned i, n, x, y, height, width = 0, rows = 0;
    size_t size = 0, batch = 0;
    int mapping = 0;
    used = line = flips = 0;
    memset(reserved, 0, sizeof(reserved));
    rewind(file);
    for (i = 0; i < count; i++)
        memset(sources[i].slots, 0, (size_t)sources[i].image.width * sources[i].image.height / 64 * sizeof(unsigned));
    while (fgets(buf, sizeof(buf), file)) {
        line++;
        if (!strchr(buf, '\n') && !feof(file)) fail("line too long");
        buf[strcspn(buf, "#")] = 0;
        op = strtok(buf, " \t\r\n");
        if (!op) continue;
        if (!strcmp(op, "flips")) {
            if (used || mapping || next()) fail("declare flips before packing");
            flips = 1;
            continue;
        }
        if (!strcmp(op, "blank")) {
            if (mapping || next()) fail("blank must be a single reserved slot before maps");
            if (used == limit) return 0;
            memset(&bank[used++], 0, sizeof(*bank));
            continue;
        }
        /* Keep a duplicate slot only while its pixels still match. */
        if (!strcmp(op, "prefer")) {
            if (mapping) fail("prefer must precede maps");
            while ((name = next())) {
                struct Rect dst = {0}, ref = {0};
                unsigned slot;
                dst.source = source(name);
                dst.x = number(next());
                dst.y = number(next());
                ref.source = source(next());
                ref.x = number(next());
                ref.y = number(next());
                if (dst.x >= dst.source->image.width / 8 || dst.y >= dst.source->image.height / 8 ||
                    ref.x >= ref.source->image.width / 8 || ref.y >= ref.source->image.height / 8)
                    fail("preferred tile outside BMP");
                slot = ref.source->slots[ref.y * (ref.source->image.width / 8) + ref.x];
                if (!slot) fail("preferred source not packed");
                entry(dst, 0, 0, 1, compact, ((slot - 1) & 1023) - base + 1);
            }
            continue;
        }
        n = height = 0;
        while ((name = next())) {
            if (n == 128) fail("too many rectangles in a row");
            parts[n] = rectangle(name);
            if (parts[n].h > height) height = parts[n].h;
            n++;
        }
        if (!n) fail("missing rectangle");
        if (!strcmp(op, "mirror")) {
            if (used || mapping) fail("declare mirrored regions before packing");
            for (i = 0; i < n; i++) {
                struct Rect r = parts[i];
                for (y = 0; y < r.h; y++)
                    memset(r.source->mirror + (r.y + y)*(r.source->image.width/8) + r.x, 1, r.w);
            }
        } else if (!strcmp(op, "map") || !strcmp(op, "direct")) {
            struct Rect r = parts[0];
            unsigned length = r.w * r.h;
            if (n != 1 || r.w % 2 || r.h % 2) fail("expected one even map");
            if (width != r.w || rows != r.h) batch = size;
            mapping = 1;
            width = r.w;
            rows = r.h;
            if (size + length > 1048576) fail("map output too large");
            *output = realloc(*output, (size + length) * sizeof(unsigned));
            if (!*output) fail("out of memory");
            for (y = 0; y < rows; y++) for (x = 0; x < width; x++) {
                unsigned *slot = &r.source->slots[(r.y+y)*(r.source->image.width/8)+r.x+x];
                unsigned before = *slot;
                (*output)[size+y*width+x] = entry(r, x, y, 1, compact, 0);
                *slot = before;
            }
            if (used > limit) return 0;
            if (!strcmp(op, "map")) share_cells(*output + batch, size - batch, r);
            size += length;
        } else {
            int fixed = !strcmp(op, "fixed");
            int unique = !strcmp(op, "spare") ? 2 : !strcmp(op, "pack");
            if (mapping || (!fixed && !unique && strcmp(op, "copy"))) fail("expected pack/copy/fixed/spare before maps");
            for (y = 0; y < height; y++) for (i = 0; i < n; i++)
                if (y < parts[i].h) for (x = 0; x < parts[i].w; x++)
                    entry(parts[i], x, y, unique, compact && !fixed, 0);
            if (used > limit) return 0;
        }
    }
    if (ferror(file) || !size) fail("invalid layout or no maps");
    return size;
}

int buildStrips(int argc, char **argv)
{
    FILE *layout, *file;
    unsigned *maps = NULL, i, j, first, start = 7;
    size_t size;
    if (argc < 9)
        fail("build-strips layout tiles.4bpp maps.bin base capacity [--split count second.4bpp] name image.bmp ...");
    base = number(argv[5]);
    limit = number(argv[6]);
    if (!limit || base + limit > 1024) fail("invalid tile bank");
    first = limit;
    if (!strcmp(argv[start], "--split")) {
        first = number(argv[start+1]);
        if (!first || first >= limit) fail("split outside bank");
        start += 3;
    }
    if ((unsigned)argc < start + 2 || (argc-start)%2) fail("expected name and BMP pairs");
    count = (argc - start) / 2;
    sources = calloc(count, sizeof(*sources));
    if (!sources) fail("out of memory");
    for (i = 0; i < count; i++) {
        struct Source *s = &sources[i];
        s->name = argv[start + i*2];
        for (j = 0; j < i; j++)
            if (!strcmp(s->name, sources[j].name)) fail("duplicate BMP name");
        s->image.bitDepth = 8;
        ReadBmp(argv[start + 1 + i*2], &s->image);
        if (s->image.width % 8 || s->image.height % 8) fail("expected multiples of eight pixels");
        s->slots = calloc((size_t)s->image.width * s->image.height / 64, sizeof(unsigned));
        s->mirror = calloc((size_t)s->image.width * s->image.height / 64, 1);
        if (!s->slots || !s->mirror) fail("out of memory");
    }
    layout = fopen(argv[2], "r");
    if (!layout) fail("cannot open layout");
    size = compile(layout, &maps, 0);
    if (!size) size = compile(layout, &maps, 1);
    if (!size) fail("edited pictures exceed bank capacity even after deduplication");
    fclose(layout);
    memset(bank + used, 0, (limit - used) * sizeof(*bank));
    file = fopen(argv[3], "wb");
    if (!file || fwrite(bank, sizeof(struct Tile), first, file) != first || fclose(file))
        fail("cannot write graphics");
    if (first < limit) {
        file = fopen(argv[start-1], "wb");
        if (!file || fwrite(bank + first, sizeof(struct Tile), limit-first, file) != limit-first || fclose(file))
            fail("cannot write second bank");
    }
    file = fopen(argv[4], "wb");
    if (!file) fail("cannot write maps");
    for (i = 0; i < size; i++)
        if (fputc(maps[i] & 255, file) == EOF || fputc(maps[i] >> 8, file) == EOF) fail("map write failed");
    if (fclose(file)) fail("map close failed");
    for (i = 0; i < count; i++) {
        free(sources[i].image.pixels);
        free(sources[i].slots);
        free(sources[i].mirror);
    }
    free(sources);
    free(maps);
    printf("tiles=%u entries=%lu\n", used, (unsigned long)size);
    return 0;
}
