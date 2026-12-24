/* Shared 4bpp tile banks and animation frames, built from indexed artwork. */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include "convert_bmp.h"

typedef struct { unsigned char px[64]; } Tile;
typedef struct {
    struct Image image;
    const char *output;
    Tile tiles[1024];
    unsigned char *map;
} Frame;

static void fail(const char *reason)
{
    fprintf(stderr, "bgmap: %s\n", reason);
    exit(1);
}

static Tile flip(Tile t, unsigned mode)
{
    Tile result;
    unsigned mask = (mode & 1 ? 7 : 0) | (mode & 2 ? 56 : 0);
    for (unsigned i = 0; i < 64; i++) result.px[i] = t.px[i ^ mask];
    return result;
}

static int compare(const Tile *a, const Tile *b)
{
    unsigned ac = 0, bc = 0;
    for (unsigned i = 0; i < 64; i++) {
        ac |= 1u << a->px[i];
        bc |= 1u << b->px[i];
    }
    if (ac != bc) return ac < bc ? -1 : 1;
    for (int i = 0; i < 64; i++) {
        int k = i / 8 + i % 8 * 8;
        if (a->px[k] != b->px[k]) return ((a->px[k]-1)&15) - ((b->px[k]-1)&15);
    }
    return 0;
}

static void writeData(const char *path, const void *data, size_t n)
{
    FILE *out = fopen(path, "wb");
    if (!out || fwrite(data, 1, n, out) != n || fclose(out)) fail("cannot write output");
}

static Tile readTile(const struct Image *bmp, int x, int y)
{
    Tile t = {{0}};
    if (x * 8 >= bmp->width || y * 8 >= bmp->height) return t;
    for (int i = 0; i < 64; i++) {
        unsigned c = bmp->pixels[(8*y + i/8)*bmp->width + x*8 + i%8];
        if (c > 15) fail("4bpp artwork must use palette indices 0..15");
        t.px[i] = c;
    }
    return t;
}

static void put(unsigned char *p, unsigned v)
{
    p[0] = v;
    p[1] = v >> 8;
}

static unsigned get(const unsigned char *p)
{
    return p[0] | (p[1] << 8);
}

/* Remap the palette-sorted bank and its screen entries together. */
static void sortBank(Frame *f, unsigned count, int cells)
{
    unsigned index[1024];
    for (unsigned i = 0; i < count; i++) {
        unsigned j = i;
        Tile t = f->tiles[i];
        while (j && compare(&t, &f->tiles[j - 1]) < 0) {
            f->tiles[j] = f->tiles[j - 1];
            index[j] = index[j - 1];
            j--;
        }
        index[j] = i;
        f->tiles[j] = t;
    }
    unsigned ids[1024];
    for (unsigned i = 0; i < count; i++) ids[index[i]] = i;
    for (int i = 0; i < cells; i++) {
        unsigned v = get(f->map + 2*i);
        put(f->map + 2*i, (v & ~1023u) | ids[v & 1023]);
    }
}

/* The original title retained earlier tile slots and invisible flip flags.
 * Apply these changes only to its exact pixel layout, never to edited artwork. */
static unsigned preserveTitle(Frame *f, unsigned n)
{
    if (n!=396 || f->image.width!=256 || f->image.height!=184) return n;
    uint32_t hash=2166136261u;
    for (int y=183;y>=0;y--)
        for (int x=0;x<256;x++) hash=(hash^f->image.pixels[y*256+x])*16777619u;
    if (hash!=0x2676B319) return n;
    static const unsigned short runs[][3] = {
        {0,1,0},{3,1,0},{49,1,0},{6,5,0},{15,12,0},{1,2,0},{31,15,0},
        {11,2,0},{50,9,0},{11,1,1},{59,36,0},{394,1,0},{96,86,0},
        {182,1,3},{183,74,0},{108,1,3},{257,13,0},{111,1,2},{270,62,0},
        {333,60,0},{332,1,0},{393,1,0},{46,1,2},{46,1,1},{27,1,0},
        {48,1,0},{47,1,0},{395,1,0},{95,1,0},{4,2,0},{13,2,0},{29,2,0},{28,1,0}
    };
    static const unsigned short variants[][2] = {
        {7,1025},{29,1025},{37,1025},{55,1025},{63,1025},
        {94,1411},{123,48},{435,247},{457,261},
        {577,2049},{606,3073},{607,3073},{614,2049},{615,2049},{629,1025},
        {630,1025},{634,3073},{640,2049},{648,2049},{661,1025},{662,1025},
        {663,3073},{674,2049},{679,2049},{680,2049},{693,1025},{694,1025},
        {695,1025},{696,3073}
    };
    Tile original[400];
    unsigned remap[396], id=0;
    for (unsigned i=0;i<n;i++) remap[i]=~0u;
    for (unsigned i=0;i<sizeof(runs)/sizeof(*runs);i++)
        for (unsigned j=0;j<runs[i][1];j++,id++) {
            unsigned src=runs[i][0]+j, mode=runs[i][2];
            original[id]=flip(f->tiles[src],mode);
            if (remap[src]==~0u) remap[src]=id|(mode<<10);
        }
    for (int i=0;i<32*22;i++) {
        unsigned v=get(f->map+i*2);
        put(f->map+i*2,remap[v&1023]^(v&3072));
    }
    for (unsigned i=0;i<sizeof(variants)/sizeof(*variants);i++)
        put(f->map+variants[i][0]*2,variants[i][1]);
    memcpy(f->tiles,original,sizeof(original));
    return id;
}

/* frames: one map, multiple banks. maps: one bank, multiple maps. */
int buildBanks(int argc, char **argv)
{
    if (argc < 8) fail("maps|frames width height [options] shared-output input.bmp output ...");
    int frames = !strcmp(argv[1], "frames"), w = atoi(argv[2]), h = atoi(argv[3]);
    int prime = -1, start = 0, border = 0, order = 0, preferH = 0, flips = 0, legacy = 0;
    unsigned count = 0, seeds[16];
    int i = 4;
    while (i < argc && argv[i][0] == '-') {
        const char *flag = argv[i++];
        if (!strcmp(flag, "-mirror")) border = 1;
        else if (!strcmp(flag, "-columns")) order = 1;
        else if (!strcmp(flag, "-horizontal")) preferH = 1;
        else if (!strcmp(flag, "-flips")) flips = 1;
        else if (!strcmp(flag, "-jp003")) legacy = 1;
        else if (!strcmp(flag, "-prime") && i < argc) prime = atoi(argv[i++]);
        else if (!strcmp(flag, "-start") && i < argc) start = atoi(argv[i++]);
        else if (!strcmp(flag, "-solid") && i < argc && count < 16) {
            unsigned c = atoi(argv[i++]);
            if (c > 15) fail("invalid solid index");
            seeds[count++] = c;
        } else fail("unknown or incomplete bank option");
    }
    int n = (argc-i-1)/2;
    if (n < 1 || argc-i != n*2+1 || w <= 2*border || h <= 0 || w>128 || h>128 ||
        (n > 1 && (order || flips || border || legacy)) || (legacy && (w!=32 || h!=22)))
        fail("invalid group dimensions or arguments");
    const char *shared = argv[i++];
    Frame *f = calloc(n, sizeof(*f));
    Tile *line = calloc(n, sizeof(*line));
    if (!f || !line) fail("out of memory");
    int width=0, height=0;
    for (int j=0; j<n; j++) {
        struct Image *b = &f[j].image;
        b->bitDepth = 8;
        ReadBmp(argv[i++], b);
        f[j].output = argv[i++];
        f[j].map = calloc(w*h, 2);
        if (!f[j].map || b->width%8 || b->height%8 || b->width < w*8 || b->height < h*8 ||
            b->width>1024 || b->height>1024) fail("invalid BMP dimensions");
        if (b->width/8 > width) width = b->width/8;
        if (b->height/8 > height) height = b->height/8;
        for (unsigned k=0;k<count;k++) memset(&f[j].tiles[k], seeds[k], sizeof(Tile));
    }
    if (start < 0 || start >= width*height) fail("invalid scan start");
    int banks = frames ? n : 1;
    for (int j=0; j<(frames?1:n); j++) {
        int stride = frames ? width : f[j].image.width/8;
        int cells = frames ? width*height : stride*(f[j].image.height/8);
        if (prime >= cells) fail("prime cell out of range");
        for (int k=0; k<cells; k++) {
            int pos = (k+start)%cells, x=pos%stride, y=pos/stride;
            if (border && pos==stride && prime>=0) {
                x=prime%stride;
                y=prime/stride;
                pos=prime;
            }
            if (border && (x==0 || x==w-1)) {
                if (y || !x || prime<0) continue;
                pos = 1;
                x = pos%stride;
                y = pos/stride;
            }
            for (int b=0; b<banks; b++) line[b] = readTile(&f[j+b].image,x,y);
            unsigned flipBits = 0;
            if (order) {
                Tile best = line[0];
                if (preferH && memcmp(&best, &f[0].tiles[0], sizeof(Tile)) &&
                    memcmp(&best, &f[0].tiles[1], sizeof(Tile))) {
                    best = flip(line[0],1);
                    flipBits = 1;
                }
                for (unsigned q=0; q<4; q++) {
                    static const unsigned priority[] = {1,3,0,2};
                    unsigned v = preferH ? priority[q] : q;
                    Tile candidate = flip(line[0],v);
                    if (compare(&candidate,&best)<0) { best=candidate; flipBits=v; }
                }
                line[0] = best;
            }
            unsigned id;
            for (id=0; id<count; id++) {
                int b=0;
                while (b<banks && !memcmp(&line[b],&f[b].tiles[id],sizeof(Tile))) b++;
                if (b==banks) break;
                if (flips) {
                    unsigned v;
                    for (v=1;v<4;v++) {
                        Tile t = flip(line[0],v);
                        if (!memcmp(&t,&f[0].tiles[id],sizeof(Tile))) break;
                    }
                    if (v<4) { flipBits=v; break; }
                }
            }
            if (id==count) {
                if (count==1024) fail("tile bank overflow");
                for (int b=0; b<banks; b++) f[b].tiles[id]=line[b];
                count++;
            }
            if (x<w && y<h) put(f[j].map + 2*(y*w+x),id|(flipBits<<10));
        }
    }
    if (border) for (int y=0;y<h;y++) for (int x=0;x<w;x+=w-1) {
        unsigned char *p=f->map+2*(y*w+x);
        unsigned entry=get(x?p-2:p+2)^1024;
        Tile t=flip(f->tiles[entry&1023],entry>>10), actual=readTile(&f->image,x,y);
        if (memcmp(&actual,&t,sizeof(Tile))) fail("outer columns must mirror their neighbors");
        put(p,entry);
    }
    if (order) sortBank(f,count,w*h);
    if (legacy) count = preserveTitle(f,count);
    if (count%2) count++;
    for (int b=0;b<banks;b++) {
        unsigned char packed[32768];
        for (unsigned k=0;k<count;k++)
            for (int j=0;j<32;j++) packed[32*k+j]=f[b].tiles[k].px[2*j]|(f[b].tiles[k].px[2*j+1]<<4);
        writeData(frames?f[b].output:shared,packed,32*count);
    }
    for (int j=0;j<n;j++) {
        if (!frames || !j) writeData(frames?shared:f[j].output,f[j].map,2*w*h);
        free(f[j].image.pixels);
        free(f[j].map);
    }
    free(f);
    free(line);
    return 0;
}

