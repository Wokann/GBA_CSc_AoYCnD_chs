#include "package.h"

const struct Graphic *const gPackage_04_BG02_Graphics[] = {
    gBG02_00Graphics,
    gBG02_01Graphics,
    gBG02_02Graphics,
    gBG02_03Graphics,
    gBG02_04Graphics,
    gBG02_05Graphics,
    gBG02_06Graphics,
    gBG02_07Graphics,
    gBG02_08Graphics,
    gBG02_09Graphics,
    gBG02_10Graphics,
    gBG02_11Graphics,
    gBG02_12Graphics,
    gBG02_13Graphics,
    gBG02_14Graphics,
};

const struct Graphic gBG02_00Graphics[] = {
    { gBG02_00_00Tiles, sizeof(gBG02_00_00Tiles), 256, 0x20, gBG02_00_00Palette, sizeof(gBG02_00_00Palette), 0, 2 },
    { gBG02_00_01Tiles, sizeof(gBG02_00_01Tiles) | 0x80000000, 256, 0x20, gBG02_00_01Palette, sizeof(gBG02_00_01Palette), 0, 9 },
};

const u32 gBG02_00_00Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_00_00.4bpp");
const u16 gBG02_00_00Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_00_00.gbapal");
const u32 gBG02_00_01Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_00_01.4bpp");
const u16 gBG02_00_01Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_00_01.gbapal");

const struct Graphic gBG02_01Graphics[] = {
    { gBG02_01_00Tiles, sizeof(gBG02_01_00Tiles), 256, 0x20, gBG02_01_00Palette, sizeof(gBG02_01_00Palette), 0, 2 },
    { gBG02_01_01Tiles, sizeof(gBG02_01_01Tiles) | 0x80000000, 256, 0x20, gBG02_01_01Palette, sizeof(gBG02_01_01Palette), 0, 9 },
    { gBG02_01_02Tiles, sizeof(gBG02_01_02Tiles) | 0x80000000, 256, 0x20, gBG02_01_02Palette, sizeof(gBG02_01_02Palette), 0, 9 },
    { gBG02_01_03Tiles, sizeof(gBG02_01_03Tiles) | 0x80000000, 256, 0x20, gBG02_01_03Palette, sizeof(gBG02_01_03Palette), 0, 9 },
    { gBG02_01_04Tiles, sizeof(gBG02_01_04Tiles) | 0x80000000, 256, 0x20, gBG02_01_04Palette, sizeof(gBG02_01_04Palette), 0, 9 },
    { gBG02_01_05Tiles, sizeof(gBG02_01_05Tiles), 256, 0x20, gBG02_01_05Palette, sizeof(gBG02_01_05Palette), 0, 2 },
    { gBG02_01_06Tiles, sizeof(gBG02_01_06Tiles) | 0x80000000, 256, 0x20, gBG02_01_06Palette, sizeof(gBG02_01_06Palette), 0, 9 },
};

const u32 gBG02_01_00Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_01_00.4bpp");
const u16 gBG02_01_00Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_01_00.gbapal");
const u32 gBG02_01_01Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_01_01.4bpp");
const u16 gBG02_01_01Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_01_01.gbapal");
const u32 gBG02_01_02Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_01_02.4bpp");
const u16 gBG02_01_02Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_01_02.gbapal");
const u32 gBG02_01_03Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_01_03.4bpp");
const u16 gBG02_01_03Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_01_03.gbapal");
const u32 gBG02_01_04Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_01_04.4bpp");
const u16 gBG02_01_04Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_01_04.gbapal");
const u32 gBG02_01_05Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_01_05.4bpp");
const u16 gBG02_01_05Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_01_05.gbapal");
const u32 gBG02_01_06Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_01_06.4bpp");
const u16 gBG02_01_06Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_01_06.gbapal");

const struct Graphic gBG02_02Graphics[] = {
    { gBG02_02_00Tiles, sizeof(gBG02_02_00Tiles), 256, 0x20, gBG02_02_00Palette, sizeof(gBG02_02_00Palette), 0, 2 },
    { gBG02_02_01Tiles, sizeof(gBG02_02_01Tiles) | 0x80000000, 256, 0x20, gBG02_02_01Palette, sizeof(gBG02_02_01Palette), 0, 9 },
    { gBG02_02_02Tiles, sizeof(gBG02_02_02Tiles) | 0x80000000, 256, 0x20, gBG02_02_02Palette, sizeof(gBG02_02_02Palette), 0, 9 },
    { gBG02_02_03Tiles, sizeof(gBG02_02_03Tiles) | 0x80000000, 256, 0x20, gBG02_02_03Palette, sizeof(gBG02_02_03Palette), 0, 9 },
    { gBG02_02_04Tiles, sizeof(gBG02_02_04Tiles), 256, 0x20, gBG02_02_04Palette, sizeof(gBG02_02_04Palette), 0, 2 },
    { gBG02_02_05Tiles, sizeof(gBG02_02_05Tiles) | 0x80000000, 256, 0x20, gBG02_02_05Palette, sizeof(gBG02_02_05Palette), 0, 9 },
    { gBG02_02_06Tiles, sizeof(gBG02_02_06Tiles) | 0x80000000, 256, 0x20, gBG02_02_06Palette, sizeof(gBG02_02_06Palette), 0, 9 },
    { gBG02_02_07Tiles, sizeof(gBG02_02_07Tiles) | 0x80000000, 256, 0x20, gBG02_02_07Palette, sizeof(gBG02_02_07Palette), 0, 9 },
};

const u32 gBG02_02_00Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_02_00.4bpp");
const u16 gBG02_02_00Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_02_00.gbapal");
const u32 gBG02_02_01Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_02_01.4bpp");
const u16 gBG02_02_01Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_02_01.gbapal");
const u32 gBG02_02_02Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_02_02.4bpp");
const u16 gBG02_02_02Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_02_02.gbapal");
const u32 gBG02_02_03Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_02_03.4bpp");
const u16 gBG02_02_03Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_02_03.gbapal");
const u32 gBG02_02_04Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_02_04.4bpp");
const u16 gBG02_02_04Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_02_04.gbapal");
const u32 gBG02_02_05Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_02_05.4bpp");
const u16 gBG02_02_05Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_02_05.gbapal");
const u32 gBG02_02_06Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_02_06.4bpp");
const u16 gBG02_02_06Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_02_06.gbapal");
const u32 gBG02_02_07Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_02_07.4bpp");
const u16 gBG02_02_07Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_02_07.gbapal");

const struct Graphic gBG02_03Graphics[] = {
    { gBG02_03_00Tiles, sizeof(gBG02_03_00Tiles), 256, 0x20, gBG02_03_00Palette, sizeof(gBG02_03_00Palette), 0, 2 },
    { gBG02_03_01Tiles, sizeof(gBG02_03_01Tiles) | 0x80000000, 256, 0x20, gBG02_03_01Palette, sizeof(gBG02_03_01Palette), 0, 9 },
    { gBG02_03_02Tiles, sizeof(gBG02_03_02Tiles) | 0x80000000, 256, 0x20, gBG02_03_02Palette, sizeof(gBG02_03_02Palette), 0, 9 },
    { gBG02_03_03Tiles, sizeof(gBG02_03_03Tiles) | 0x80000000, 256, 0x20, gBG02_03_03Palette, sizeof(gBG02_03_03Palette), 0, 9 },
    { gBG02_03_04Tiles, sizeof(gBG02_03_04Tiles), 256, 0x20, gBG02_03_04Palette, sizeof(gBG02_03_04Palette), 0, 2 },
    { gBG02_03_05Tiles, sizeof(gBG02_03_05Tiles), 256, 0x20, gBG02_03_05Palette, sizeof(gBG02_03_05Palette), 0, 2 },
    { gBG02_03_06Tiles, sizeof(gBG02_03_06Tiles) | 0x80000000, 256, 0x20, gBG02_03_06Palette, sizeof(gBG02_03_06Palette), 0, 9 },
    { gBG02_03_07Tiles, sizeof(gBG02_03_07Tiles), 256, 0x20, gBG02_03_07Palette, sizeof(gBG02_03_07Palette), 0, 2 },
    { gBG02_03_08Tiles, sizeof(gBG02_03_08Tiles) | 0x80000000, 256, 0x20, gBG02_03_08Palette, sizeof(gBG02_03_08Palette), 0, 9 },
    { gBG02_03_09Tiles, sizeof(gBG02_03_09Tiles), 256, 0x20, gBG02_03_09Palette, sizeof(gBG02_03_09Palette), 0, 2 },
};

const u32 gBG02_03_00Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_03_00.4bpp");
const u16 gBG02_03_00Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_03_00.gbapal");
const u32 gBG02_03_01Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_03_01.4bpp");
const u16 gBG02_03_01Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_03_01.gbapal");
const u32 gBG02_03_02Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_03_02.4bpp");
const u16 gBG02_03_02Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_03_02.gbapal");
const u32 gBG02_03_03Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_03_03.4bpp");
const u16 gBG02_03_03Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_03_03.gbapal");
const u32 gBG02_03_04Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_03_04.4bpp");
const u16 gBG02_03_04Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_03_04.gbapal");
const u32 gBG02_03_05Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_03_05.4bpp");
const u16 gBG02_03_05Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_03_05.gbapal");
const u32 gBG02_03_06Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_03_06.4bpp");
const u16 gBG02_03_06Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_03_06.gbapal");
const u32 gBG02_03_07Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_03_07.4bpp");
const u16 gBG02_03_07Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_03_07.gbapal");
const u32 gBG02_03_08Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_03_08.4bpp");
const u16 gBG02_03_08Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_03_08.gbapal");
const u32 gBG02_03_09Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_03_09.4bpp");
const u16 gBG02_03_09Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_03_09.gbapal");

const struct Graphic gBG02_04Graphics[] = {
    { gBG02_04_00Tiles, sizeof(gBG02_04_00Tiles), 256, 0x20, gBG02_04_00Palette, sizeof(gBG02_04_00Palette), 0, 2 },
    { gBG02_04_01Tiles, sizeof(gBG02_04_01Tiles) | 0x80000000, 256, 0x20, gBG02_04_01Palette, sizeof(gBG02_04_01Palette), 0, 9 },
    { gBG02_04_02Tiles, sizeof(gBG02_04_02Tiles) | 0x80000000, 256, 0x20, gBG02_04_02Palette, sizeof(gBG02_04_02Palette), 0, 9 },
};

const u32 gBG02_04_00Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_04_00.4bpp");
const u16 gBG02_04_00Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_04_00.gbapal");
const u32 gBG02_04_01Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_04_01.4bpp");
const u16 gBG02_04_01Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_04_01.gbapal");
const u32 gBG02_04_02Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_04_02.4bpp");
const u16 gBG02_04_02Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_04_02.gbapal");

const struct Graphic gBG02_05Graphics[] = {
    { gBG02_05_00Tiles, sizeof(gBG02_05_00Tiles), 256, 0x20, gBG02_05_00Palette, sizeof(gBG02_05_00Palette), 0, 2 },
    { gBG02_05_01Tiles, sizeof(gBG02_05_01Tiles) | 0x80000000, 256, 0x20, gBG02_05_01Palette, sizeof(gBG02_05_01Palette), 0, 9 },
    { gBG02_05_02Tiles, sizeof(gBG02_05_02Tiles) | 0x80000000, 256, 0x20, gBG02_05_02Palette, sizeof(gBG02_05_02Palette), 0, 9 },
    { gBG02_05_03Tiles, sizeof(gBG02_05_03Tiles), 256, 0x20, gBG02_05_03Palette, sizeof(gBG02_05_03Palette), 0, 2 },
    { gBG02_05_04Tiles, sizeof(gBG02_05_04Tiles) | 0x80000000, 256, 0x20, gBG02_05_04Palette, sizeof(gBG02_05_04Palette), 0, 9 },
};

const u32 gBG02_05_00Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_05_00.4bpp");
const u16 gBG02_05_00Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_05_00.gbapal");
const u32 gBG02_05_01Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_05_01.4bpp");
const u16 gBG02_05_01Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_05_01.gbapal");
const u32 gBG02_05_02Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_05_02.4bpp");
const u16 gBG02_05_02Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_05_02.gbapal");
const u32 gBG02_05_03Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_05_03.4bpp");
const u16 gBG02_05_03Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_05_03.gbapal");
const u32 gBG02_05_04Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_05_04.4bpp");
const u16 gBG02_05_04Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_05_04.gbapal");

const struct Graphic gBG02_06Graphics[] = {
    { gBG02_06_00Tiles, sizeof(gBG02_06_00Tiles), 256, 0x20, gBG02_06_00Palette, sizeof(gBG02_06_00Palette), 0, 2 },
    { gBG02_06_01Tiles, sizeof(gBG02_06_01Tiles) | 0x80000000, 256, 0x20, gBG02_06_01Palette, sizeof(gBG02_06_01Palette), 0, 9 },
    { gBG02_06_02Tiles, sizeof(gBG02_06_02Tiles) | 0x80000000, 256, 0x20, gBG02_06_02Palette, sizeof(gBG02_06_02Palette), 0, 9 },
};

const u32 gBG02_06_00Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_06_00.4bpp");
const u16 gBG02_06_00Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_06_00.gbapal");
const u32 gBG02_06_01Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_06_01.4bpp");
const u16 gBG02_06_01Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_06_01.gbapal");
const u32 gBG02_06_02Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_06_02.4bpp");
const u16 gBG02_06_02Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_06_02.gbapal");

const struct Graphic gBG02_07Graphics[] = {
    { gBG02_07_00Tiles, sizeof(gBG02_07_00Tiles), 256, 0x20, gBG02_07_00Palette, sizeof(gBG02_07_00Palette), 0, 2 },
    { gBG02_07_01Tiles, sizeof(gBG02_07_01Tiles) | 0x80000000, 256, 0x20, gBG02_07_01Palette, sizeof(gBG02_07_01Palette), 0, 9 },
    { gBG02_07_02Tiles, sizeof(gBG02_07_02Tiles) | 0x80000000, 256, 0x20, gBG02_07_02Palette, sizeof(gBG02_07_02Palette), 0, 9 },
    { gBG02_07_03Tiles, sizeof(gBG02_07_03Tiles), 256, 0x20, gBG02_07_03Palette, sizeof(gBG02_07_03Palette), 0, 2 },
};

const u32 gBG02_07_00Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_07_00.4bpp");
const u16 gBG02_07_00Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_07_00.gbapal");
const u32 gBG02_07_01Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_07_01.4bpp");
const u16 gBG02_07_01Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_07_01.gbapal");
const u32 gBG02_07_02Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_07_02.4bpp");
const u16 gBG02_07_02Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_07_02.gbapal");
const u32 gBG02_07_03Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_07_03.4bpp");
const u16 gBG02_07_03Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_07_03.gbapal");

const struct Graphic gBG02_08Graphics[] = {
    { gBG02_08_00Tiles, sizeof(gBG02_08_00Tiles), 256, 0x20, gBG02_08_00Palette, sizeof(gBG02_08_00Palette), 0, 2 },
    { gBG02_08_01Tiles, sizeof(gBG02_08_01Tiles) | 0x80000000, 256, 0x20, gBG02_08_01Palette, sizeof(gBG02_08_01Palette), 0, 9 },
    { gBG02_08_02Tiles, sizeof(gBG02_08_02Tiles), 256, 0x20, gBG02_08_02Palette, sizeof(gBG02_08_02Palette), 0, 2 },
    { gBG02_08_03Tiles, sizeof(gBG02_08_03Tiles) | 0x80000000, 256, 0x20, gBG02_08_03Palette, sizeof(gBG02_08_03Palette), 0, 9 },
    { gBG02_08_04Tiles, sizeof(gBG02_08_04Tiles), 256, 0x20, gBG02_08_04Palette, sizeof(gBG02_08_04Palette), 0, 2 },
    { gBG02_08_05Tiles, sizeof(gBG02_08_05Tiles) | 0x80000000, 256, 0x20, gBG02_08_05Palette, sizeof(gBG02_08_05Palette), 0, 9 },
};

const u32 gBG02_08_00Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_08_00.4bpp");
const u16 gBG02_08_00Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_08_00.gbapal");
const u32 gBG02_08_01Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_08_01.4bpp");
const u16 gBG02_08_01Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_08_01.gbapal");
const u32 gBG02_08_02Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_08_02.4bpp");
const u16 gBG02_08_02Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_08_02.gbapal");
const u32 gBG02_08_03Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_08_03.4bpp");
const u16 gBG02_08_03Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_08_03.gbapal");
const u32 gBG02_08_04Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_08_04.4bpp");
const u16 gBG02_08_04Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_08_04.gbapal");
const u32 gBG02_08_05Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_08_05.4bpp");
const u16 gBG02_08_05Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_08_05.gbapal");

const struct Graphic gBG02_09Graphics[] = {
    { gBG02_09_00Tiles, sizeof(gBG02_09_00Tiles), 256, 0x20, gBG02_09_00Palette, sizeof(gBG02_09_00Palette), 0, 2 },
    { gBG02_09_01Tiles, sizeof(gBG02_09_01Tiles) | 0x80000000, 256, 0x20, gBG02_09_01Palette, sizeof(gBG02_09_01Palette), 0, 9 },
    { gBG02_09_02Tiles, sizeof(gBG02_09_02Tiles) | 0x80000000, 256, 0x20, gBG02_09_02Palette, sizeof(gBG02_09_02Palette), 0, 9 },
    { gBG02_09_03Tiles, sizeof(gBG02_09_03Tiles), 256, 0x20, gBG02_09_03Palette, sizeof(gBG02_09_03Palette), 0, 2 },
    { gBG02_09_04Tiles, sizeof(gBG02_09_04Tiles) | 0x80000000, 256, 0x20, gBG02_09_04Palette, sizeof(gBG02_09_04Palette), 0, 9 },
    { gBG02_09_05Tiles, sizeof(gBG02_09_05Tiles), 256, 0x20, gBG02_09_05Palette, sizeof(gBG02_09_05Palette), 0, 2 },
    { gBG02_09_06Tiles, sizeof(gBG02_09_06Tiles) | 0x80000000, 256, 0x20, gBG02_09_06Palette, sizeof(gBG02_09_06Palette), 0, 9 },
    { gBG02_09_07Tiles, sizeof(gBG02_09_07Tiles) | 0x80000000, 256, 0x20, gBG02_09_07Palette, sizeof(gBG02_09_07Palette), 0, 9 },
};

const u32 gBG02_09_00Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_09_00.4bpp");
const u16 gBG02_09_00Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_09_00.gbapal");
const u32 gBG02_09_01Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_09_01.4bpp");
const u16 gBG02_09_01Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_09_01.gbapal");
const u32 gBG02_09_02Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_09_02.4bpp");
const u16 gBG02_09_02Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_09_02.gbapal");
const u32 gBG02_09_03Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_09_03.4bpp");
const u16 gBG02_09_03Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_09_03.gbapal");
const u32 gBG02_09_04Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_09_04.4bpp");
const u16 gBG02_09_04Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_09_04.gbapal");
const u32 gBG02_09_05Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_09_05.4bpp");
const u16 gBG02_09_05Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_09_05.gbapal");
const u32 gBG02_09_06Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_09_06.4bpp");
const u16 gBG02_09_06Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_09_06.gbapal");
const u32 gBG02_09_07Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_09_07.4bpp");
const u16 gBG02_09_07Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_09_07.gbapal");

const struct Graphic gBG02_10Graphics[] = {
    { gBG02_10_00Tiles, sizeof(gBG02_10_00Tiles), 256, 0x20, gBG02_10_00Palette, sizeof(gBG02_10_00Palette), 0, 2 },
    { gBG02_10_01Tiles, sizeof(gBG02_10_01Tiles) | 0x80000000, 256, 0x20, gBG02_10_01Palette, sizeof(gBG02_10_01Palette), 0, 9 },
    { gBG02_10_02Tiles, sizeof(gBG02_10_02Tiles) | 0x80000000, 256, 0x20, gBG02_10_02Palette, sizeof(gBG02_10_02Palette), 0, 9 },
    { gBG02_10_03Tiles, sizeof(gBG02_10_03Tiles) | 0x80000000, 256, 0x20, gBG02_10_03Palette, sizeof(gBG02_10_03Palette), 0, 9 },
    { gBG02_10_04Tiles, sizeof(gBG02_10_04Tiles), 256, 0x20, gBG02_10_04Palette, sizeof(gBG02_10_04Palette), 0, 2 },
    { gBG02_10_05Tiles, sizeof(gBG02_10_05Tiles) | 0x80000000, 256, 0x20, gBG02_10_05Palette, sizeof(gBG02_10_05Palette), 0, 9 },
    { gBG02_10_06Tiles, sizeof(gBG02_10_06Tiles), 256, 0x20, gBG02_10_06Palette, sizeof(gBG02_10_06Palette), 0, 2 },
};

const u32 gBG02_10_00Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_10_00.4bpp");
const u16 gBG02_10_00Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_10_00.gbapal");
const u32 gBG02_10_01Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_10_01.4bpp");
const u16 gBG02_10_01Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_10_01.gbapal");
const u32 gBG02_10_02Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_10_02.4bpp");
const u16 gBG02_10_02Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_10_02.gbapal");
const u32 gBG02_10_03Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_10_03.4bpp");
const u16 gBG02_10_03Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_10_03.gbapal");
const u32 gBG02_10_04Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_10_04.4bpp");
const u16 gBG02_10_04Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_10_04.gbapal");
const u32 gBG02_10_05Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_10_05.4bpp");
const u16 gBG02_10_05Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_10_05.gbapal");
const u32 gBG02_10_06Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_10_06.4bpp");
const u16 gBG02_10_06Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_10_06.gbapal");

const struct Graphic gBG02_11Graphics[] = {
    { gBG02_11_00Tiles, sizeof(gBG02_11_00Tiles), 256, 0x20, gBG02_11_00Palette, sizeof(gBG02_11_00Palette), 0, 2 },
    { gBG02_11_01Tiles, sizeof(gBG02_11_01Tiles) | 0x80000000, 256, 0x20, gBG02_11_01Palette, sizeof(gBG02_11_01Palette), 0, 9 },
    { gBG02_11_02Tiles, sizeof(gBG02_11_02Tiles) | 0x80000000, 256, 0x20, gBG02_11_02Palette, sizeof(gBG02_11_02Palette), 0, 9 },
    { gBG02_11_03Tiles, sizeof(gBG02_11_03Tiles), 256, 0x20, gBG02_11_03Palette, sizeof(gBG02_11_03Palette), 0, 2 },
    { gBG02_11_04Tiles, sizeof(gBG02_11_04Tiles) | 0x80000000, 256, 0x20, gBG02_11_04Palette, sizeof(gBG02_11_04Palette), 0, 9 },
    { gBG02_11_05Tiles, sizeof(gBG02_11_05Tiles) | 0x80000000, 256, 0x20, gBG02_11_05Palette, sizeof(gBG02_11_05Palette), 0, 9 },
    { gBG02_11_06Tiles, sizeof(gBG02_11_06Tiles), 256, 0x20, gBG02_11_06Palette, sizeof(gBG02_11_06Palette), 0, 2 },
    { gBG02_11_07Tiles, sizeof(gBG02_11_07Tiles) | 0x80000000, 256, 0x20, gBG02_11_07Tiles + sizeof(gBG02_11_07Tiles) / sizeof(u32), 0, 0, 9 },
};

const u32 gBG02_11_00Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_11_00.4bpp");
const u16 gBG02_11_00Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_11_00.gbapal");
const u32 gBG02_11_01Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_11_01.4bpp");
const u16 gBG02_11_01Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_11_01.gbapal");
const u32 gBG02_11_02Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_11_02.4bpp");
const u16 gBG02_11_02Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_11_02.gbapal");
const u32 gBG02_11_03Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_11_03.4bpp");
const u16 gBG02_11_03Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_11_03.gbapal");
const u32 gBG02_11_04Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_11_04.4bpp");
const u16 gBG02_11_04Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_11_04.gbapal");
const u32 gBG02_11_05Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_11_05.4bpp");
const u16 gBG02_11_05Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_11_05.gbapal");
const u32 gBG02_11_06Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_11_06.4bpp");
const u16 gBG02_11_06Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_11_06.gbapal");
const u32 gBG02_11_07Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_11_07.4bpp");

const struct Graphic gBG02_12Graphics[] = {
    { gBG02_12_00Tiles, sizeof(gBG02_12_00Tiles), 256, 0x20, gBG02_12_00Palette, sizeof(gBG02_12_00Palette), 0, 2 },
    { gBG02_12_01Tiles, sizeof(gBG02_12_01Tiles) | 0x80000000, 256, 0x20, gBG02_12_01Palette, sizeof(gBG02_12_01Palette), 0, 9 },
    { gBG02_12_02Tiles, sizeof(gBG02_12_02Tiles), 256, 0x20, gBG02_12_02Palette, sizeof(gBG02_12_02Palette), 0, 2 },
    { gBG02_12_03Tiles, sizeof(gBG02_12_03Tiles) | 0x80000000, 256, 0x20, gBG02_12_03Tiles + sizeof(gBG02_12_03Tiles) / sizeof(u32), 0, 0, 9 },
    { gBG02_12_04Tiles, sizeof(gBG02_12_04Tiles), 256, 0x20, gBG02_12_04Palette, sizeof(gBG02_12_04Palette), 0, 2 },
    { gBG02_12_05Tiles, sizeof(gBG02_12_05Tiles) | 0x80000000, 256, 0x20, gBG02_12_05Tiles + sizeof(gBG02_12_05Tiles) / sizeof(u32), 0, 0, 9 },
};

const u32 gBG02_12_00Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_12_00.4bpp");
const u16 gBG02_12_00Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_12_00.gbapal");
const u32 gBG02_12_01Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_12_01.4bpp");
const u16 gBG02_12_01Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_12_01.gbapal");
const u32 gBG02_12_02Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_12_02.4bpp");
const u16 gBG02_12_02Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_12_02.gbapal");
const u32 gBG02_12_03Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_12_03.4bpp");
const u32 gBG02_12_04Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_12_04.4bpp");
const u16 gBG02_12_04Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_12_04.gbapal");
const u32 gBG02_12_05Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_12_05.4bpp");

const struct Graphic gBG02_13Graphics[] = {
    { gBG02_13_00Tiles, sizeof(gBG02_13_00Tiles), 256, 0x20, gBG02_13_00Palette, sizeof(gBG02_13_00Palette), 0, 2 },
    { gBG02_13_01Tiles, sizeof(gBG02_13_01Tiles) | 0x80000000, 256, 0x20, gBG02_13_01Palette, sizeof(gBG02_13_01Palette), 0, 9 },
    { gBG02_13_02Tiles, sizeof(gBG02_13_02Tiles), 256, 0x20, gBG02_13_02Palette, sizeof(gBG02_13_02Palette), 0, 2 },
    { gBG02_13_03Tiles, sizeof(gBG02_13_03Tiles) | 0x80000000, 256, 0x20, gBG02_13_03Palette, sizeof(gBG02_13_03Palette), 0, 9 },
};

const u32 gBG02_13_00Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_13_00.4bpp");
const u16 gBG02_13_00Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_13_00.gbapal");
const u32 gBG02_13_01Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_13_01.4bpp");
const u16 gBG02_13_01Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_13_01.gbapal");
const u32 gBG02_13_02Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_13_02.4bpp");
const u16 gBG02_13_02Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_13_02.gbapal");
const u32 gBG02_13_03Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_13_03.4bpp");
const u16 gBG02_13_03Palette[] = INCBIN_U16("graphics/Package_04_BG02_Graphics/BG02_13_03.gbapal");

const struct Graphic gBG02_14Graphics[] = {
    { gBG02_14_00Tiles, sizeof(gBG02_14_00Tiles) | 0x80000000, 104, 0x24, gBG02_14_00Tiles + sizeof(gBG02_14_00Tiles) / sizeof(u32), 0, 0, 0 },
    { gBG02_14_01Tiles, sizeof(gBG02_14_01Tiles) | 0x80000000, 104, 0x24, gBG02_14_01Tiles + sizeof(gBG02_14_01Tiles) / sizeof(u32), 0, 0, 0 },
    { gBG02_14_02Tiles, sizeof(gBG02_14_02Tiles) | 0x80000000, 104, 0x24, gBG02_14_02Tiles + sizeof(gBG02_14_02Tiles) / sizeof(u32), 0, 0, 0 },
    { gBG02_14_03Tiles, sizeof(gBG02_14_03Tiles) | 0x68000000, 128, 0x24, gBG02_14_03Tiles + sizeof(gBG02_14_03Tiles) / sizeof(u32), 0, 0, 0 },
    { gBG02_14_04Tiles, sizeof(gBG02_14_04Tiles) | 0x68000000, 128, 0x24, gBG02_14_04Tiles + sizeof(gBG02_14_04Tiles) / sizeof(u32), 0, 0, 0 },
    { gBG02_14_05Tiles, sizeof(gBG02_14_05Tiles) | 0x68000000, 128, 0x24, gBG02_14_05Tiles + sizeof(gBG02_14_05Tiles) / sizeof(u32), 0, 0, 0 },
    { gBG02_14_06Tiles, sizeof(gBG02_14_06Tiles) | 0xc9800000, 96, 0x24, gBG02_14_06Tiles + sizeof(gBG02_14_06Tiles) / sizeof(u32), 0, 0, 0 },
    { gBG02_14_07Tiles, sizeof(gBG02_14_07Tiles) | 0xc9800000, 96, 0x24, gBG02_14_07Tiles + sizeof(gBG02_14_07Tiles) / sizeof(u32), 0, 0, 0 },
    { gBG02_14_08Tiles, sizeof(gBG02_14_08Tiles) | 0xc9800000, 96, 0x24, gBG02_14_08Tiles + sizeof(gBG02_14_08Tiles) / sizeof(u32), 0, 0, 0 },
    { gBG02_14_09Tiles, sizeof(gBG02_14_09Tiles) | 0x80000000, 128, 0x24, gBG02_14_09Tiles + sizeof(gBG02_14_09Tiles) / sizeof(u32), 0, 0, 0 },
    { gBG02_14_10Tiles, sizeof(gBG02_14_10Tiles) | 0x80000000, 128, 0x24, gBG02_14_10Tiles + sizeof(gBG02_14_10Tiles) / sizeof(u32), 0, 0, 0 },
    { gBG02_14_11Tiles, sizeof(gBG02_14_11Tiles) | 0x80000000, 128, 0x24, gBG02_14_11Tiles + sizeof(gBG02_14_11Tiles) / sizeof(u32), 0, 0, 0 },
    { gBG02_14_12Tiles, sizeof(gBG02_14_12Tiles) | 0x80000000, 128, 0x24, gBG02_14_12Tiles + sizeof(gBG02_14_12Tiles) / sizeof(u32), 0, 0, 0 },
    { gBG02_14_13Tiles, sizeof(gBG02_14_13Tiles) | 0x80000000, 256, 0x24, gBG02_14_13Tiles + sizeof(gBG02_14_13Tiles) / sizeof(u32), 0, 0, 0 },
    { gBG02_14_14Tiles, sizeof(gBG02_14_14Tiles) | 0x80000000, 256, 0x24, gBG02_14_14Tiles + sizeof(gBG02_14_14Tiles) / sizeof(u32), 0, 0, 0 },
    { gBG02_14_15Tiles, sizeof(gBG02_14_15Tiles) | 0x80000000, 256, 0x24, gBG02_14_15Tiles + sizeof(gBG02_14_15Tiles) / sizeof(u32), 0, 0, 0 },
    { gBG02_14_16Tiles, sizeof(gBG02_14_16Tiles) | 0x80000000, 256, 0x24, gBG02_14_16Tiles + sizeof(gBG02_14_16Tiles) / sizeof(u32), 0, 0, 0 },
    { gBG02_14_17Tiles, sizeof(gBG02_14_17Tiles) | 0x80000000, 256, 0x24, gBG02_14_17Tiles + sizeof(gBG02_14_17Tiles) / sizeof(u32), 0, 0, 0 },
    { gBG02_14_18Tiles, sizeof(gBG02_14_18Tiles) | 0x80000000, 256, 0x24, gBG02_14_18Tiles + sizeof(gBG02_14_18Tiles) / sizeof(u32), 0, 0, 0 },
    { gBG02_14_19Tiles, sizeof(gBG02_14_19Tiles) | 0x80000000, 256, 0x24, gBG02_14_19Tiles + sizeof(gBG02_14_19Tiles) / sizeof(u32), 0, 0, 0 },
    { gBG02_14_20Tiles, sizeof(gBG02_14_20Tiles) | 0x80000000, 256, 0x24, gBG02_14_20Tiles + sizeof(gBG02_14_20Tiles) / sizeof(u32), 0, 0, 0 },
    { gBG02_14_21Tiles, sizeof(gBG02_14_21Tiles) | 0x78000000, 256, 0x24, gBG02_14_21Tiles + sizeof(gBG02_14_21Tiles) / sizeof(u32), 0, 0, 0 },
    { gBG02_14_22Tiles, sizeof(gBG02_14_22Tiles) | 0x78000000, 256, 0x24, gBG02_14_22Tiles + sizeof(gBG02_14_22Tiles) / sizeof(u32), 0, 0, 0 },
    { gBG02_14_23Tiles, sizeof(gBG02_14_23Tiles) | 0x78000000, 256, 0x24, gBG02_14_23Tiles + sizeof(gBG02_14_23Tiles) / sizeof(u32), 0, 0, 0 },
    { gBG02_14_24Tiles, sizeof(gBG02_14_24Tiles) | 0x78000000, 256, 0x24, gBG02_14_24Tiles + sizeof(gBG02_14_24Tiles) / sizeof(u32), 0, 0, 0 },
    { gBG02_14_25Tiles, sizeof(gBG02_14_25Tiles) | 0x0a800000, 32, 0x24, gBG02_14_25Tiles + sizeof(gBG02_14_25Tiles) / sizeof(u32), 0, 0, 0 },
    { gBG02_14_26Tiles, sizeof(gBG02_14_26Tiles) | 0x0a800000, 32, 0x24, gBG02_14_26Tiles + sizeof(gBG02_14_26Tiles) / sizeof(u32), 0, 0, 0 },
    { gBG02_14_27Tiles, sizeof(gBG02_14_27Tiles) | 0x0a800000, 32, 0x24, gBG02_14_27Tiles + sizeof(gBG02_14_27Tiles) / sizeof(u32), 0, 0, 0 },
    { gBG02_14_28Tiles, sizeof(gBG02_14_28Tiles) | 0x0a800000, 32, 0x24, gBG02_14_28Tiles + sizeof(gBG02_14_28Tiles) / sizeof(u32), 0, 0, 0 },
    { gBG02_14_29Tiles, sizeof(gBG02_14_29Tiles) | 0x00400000, 256, 0x24, gBG02_14_29Tiles + sizeof(gBG02_14_29Tiles) / sizeof(u32), 0, 0, 0 },
    { gBG02_14_30Tiles, sizeof(gBG02_14_30Tiles) | 0x00400000, 256, 0x24, gBG02_14_30Tiles + sizeof(gBG02_14_30Tiles) / sizeof(u32), 0, 0, 0 },
    { gBG02_14_31Tiles, sizeof(gBG02_14_31Tiles) | 0x00400000, 256, 0x24, gBG02_14_31Tiles + sizeof(gBG02_14_31Tiles) / sizeof(u32), 0, 0, 0 },
    { gBG02_14_32Tiles, sizeof(gBG02_14_32Tiles) | 0x00400000, 256, 0x24, gBG02_14_32Tiles + sizeof(gBG02_14_32Tiles) / sizeof(u32), 0, 0, 0 },
    { gBG02_14_33Tiles, sizeof(gBG02_14_33Tiles) | 0x38000000, 128, 0x24, gBG02_14_33Tiles + sizeof(gBG02_14_33Tiles) / sizeof(u32), 0, 0, 0 },
    { gBG02_14_34Tiles, sizeof(gBG02_14_34Tiles) | 0x38000000, 128, 0x24, gBG02_14_34Tiles + sizeof(gBG02_14_34Tiles) / sizeof(u32), 0, 0, 0 },
    { gBG02_14_35Tiles, sizeof(gBG02_14_35Tiles) | 0x38000000, 128, 0x24, gBG02_14_35Tiles + sizeof(gBG02_14_35Tiles) / sizeof(u32), 0, 0, 0 },
    { gBG02_14_36Tiles, sizeof(gBG02_14_36Tiles) | 0x40000000, 128, 0x24, gBG02_14_36Tiles + sizeof(gBG02_14_36Tiles) / sizeof(u32), 0, 0, 0 },
    { gBG02_14_37Tiles, sizeof(gBG02_14_37Tiles) | 0x40000000, 128, 0x24, gBG02_14_37Tiles + sizeof(gBG02_14_37Tiles) / sizeof(u32), 0, 0, 0 },
    { gBG02_14_38Tiles, sizeof(gBG02_14_38Tiles) | 0x40000000, 128, 0x24, gBG02_14_38Tiles + sizeof(gBG02_14_38Tiles) / sizeof(u32), 0, 0, 0 },
    { gBG02_14_39Tiles, sizeof(gBG02_14_39Tiles) | 0x48000000, 48, 0x24, gBG02_14_39Tiles + sizeof(gBG02_14_39Tiles) / sizeof(u32), 0, 0, 0 },
    { gBG02_14_40Tiles, sizeof(gBG02_14_40Tiles) | 0x48000000, 48, 0x24, gBG02_14_40Tiles + sizeof(gBG02_14_40Tiles) / sizeof(u32), 0, 0, 0 },
    { gBG02_14_41Tiles, sizeof(gBG02_14_41Tiles) | 0x48000000, 48, 0x24, gBG02_14_41Tiles + sizeof(gBG02_14_41Tiles) / sizeof(u32), 0, 0, 0 },
    { gBG02_14_42Tiles, sizeof(gBG02_14_42Tiles) | 0x7ac00000, 96, 0x24, gBG02_14_42Tiles + sizeof(gBG02_14_42Tiles) / sizeof(u32), 0, 0, 0 },
    { gBG02_14_43Tiles, sizeof(gBG02_14_43Tiles) | 0x7ac00000, 96, 0x24, gBG02_14_43Tiles + sizeof(gBG02_14_43Tiles) / sizeof(u32), 0, 0, 0 },
    { gBG02_14_44Tiles, sizeof(gBG02_14_44Tiles) | 0x7ac00000, 96, 0x24, gBG02_14_44Tiles + sizeof(gBG02_14_44Tiles) / sizeof(u32), 0, 0, 0 },
    { gBG02_14_45Tiles, sizeof(gBG02_14_45Tiles) | 0x7ac00000, 96, 0x24, gBG02_14_45Tiles + sizeof(gBG02_14_45Tiles) / sizeof(u32), 0, 0, 0 },
    { gBG02_14_46Tiles, sizeof(gBG02_14_46Tiles) | 0x80000000, 960, 0x25, gBG02_14_46Tiles + sizeof(gBG02_14_46Tiles) / sizeof(u32), 0, 0, 0 },
    { gBG02_14_47Tiles, sizeof(gBG02_14_47Tiles) | 0x80000000, 960, 0x25, gBG02_14_47Tiles + sizeof(gBG02_14_47Tiles) / sizeof(u32), 0, 0, 0 },
    { gBG02_14_48Tiles, sizeof(gBG02_14_48Tiles) | 0x80000000, 960, 0x25, gBG02_14_48Tiles + sizeof(gBG02_14_48Tiles) / sizeof(u32), 0, 0, 0 },
    { gBG02_14_49Tiles, sizeof(gBG02_14_49Tiles) | 0x80000000, 960, 0x25, gBG02_14_49Tiles + sizeof(gBG02_14_49Tiles) / sizeof(u32), 0, 0, 0 },
    { gBG02_14_50Tiles, sizeof(gBG02_14_50Tiles), 32, 0x24, gBG02_14_50Tiles + sizeof(gBG02_14_50Tiles) / sizeof(u32), 0, 0, 0 },
};

const u32 gBG02_14_00Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_14_00.4bpp");
const u32 gBG02_14_01Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_14_01.4bpp");
const u32 gBG02_14_02Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_14_02.4bpp");
const u32 gBG02_14_03Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_14_03.4bpp");
const u32 gBG02_14_04Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_14_04.4bpp");
const u32 gBG02_14_05Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_14_05.4bpp");
const u32 gBG02_14_06Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_14_06.4bpp");
const u32 gBG02_14_07Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_14_07.4bpp");
const u32 gBG02_14_08Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_14_08.4bpp");
const u32 gBG02_14_09Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_14_09.4bpp");
const u32 gBG02_14_10Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_14_10.4bpp");
const u32 gBG02_14_11Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_14_11.4bpp");
const u32 gBG02_14_12Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_14_12.4bpp");
const u32 gBG02_14_13Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_14_13.4bpp");
const u32 gBG02_14_14Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_14_14.4bpp");
const u32 gBG02_14_15Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_14_15.4bpp");
const u32 gBG02_14_16Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_14_16.4bpp");
const u32 gBG02_14_17Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_14_17.4bpp");
const u32 gBG02_14_18Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_14_18.4bpp");
const u32 gBG02_14_19Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_14_19.4bpp");
const u32 gBG02_14_20Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_14_20.4bpp");
const u32 gBG02_14_21Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_14_21.4bpp");
const u32 gBG02_14_22Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_14_22.4bpp");
const u32 gBG02_14_23Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_14_23.4bpp");
const u32 gBG02_14_24Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_14_24.4bpp");
const u32 gBG02_14_25Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_14_25.4bpp");
const u32 gBG02_14_26Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_14_26.4bpp");
const u32 gBG02_14_27Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_14_27.4bpp");
const u32 gBG02_14_28Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_14_28.4bpp");
const u32 gBG02_14_29Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_14_29.4bpp");
const u32 gBG02_14_30Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_14_30.4bpp");
const u32 gBG02_14_31Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_14_31.4bpp");
const u32 gBG02_14_32Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_14_32.4bpp");
const u32 gBG02_14_33Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_14_33.4bpp");
const u32 gBG02_14_34Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_14_34.4bpp");
const u32 gBG02_14_35Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_14_35.4bpp");
const u32 gBG02_14_36Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_14_36.4bpp");
const u32 gBG02_14_37Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_14_37.4bpp");
const u32 gBG02_14_38Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_14_38.4bpp");
const u32 gBG02_14_39Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_14_39.4bpp");
const u32 gBG02_14_40Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_14_40.4bpp");
const u32 gBG02_14_41Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_14_41.4bpp");
const u32 gBG02_14_42Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_14_42.4bpp");
const u32 gBG02_14_43Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_14_43.4bpp");
const u32 gBG02_14_44Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_14_44.4bpp");
const u32 gBG02_14_45Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_14_45.4bpp");
const u32 gBG02_14_46Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_14_46.4bpp");
const u32 gBG02_14_47Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_14_47.4bpp");
const u32 gBG02_14_48Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_14_48.4bpp");
const u32 gBG02_14_49Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_14_49.4bpp");
const u32 gBG02_14_50Tiles[] = INCBIN_U32("graphics/Package_04_BG02_Graphics/BG02_14_50.4bpp");
