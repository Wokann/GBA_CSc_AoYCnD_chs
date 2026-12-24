#include "package.h"

const struct Graphic *const gPackage_09_OBJ06_Graphics[] = {
    gOBJ06_000,
};

const struct Graphic gOBJ06_000[] = {
    { gOBJ06_000_000Tiles, sizeof(gOBJ06_000_000Tiles), 8 * 32, 0x21, gOBJ06_000_000Palette, sizeof(gOBJ06_000_000Palette), 0, 0 },
};

const u32 gOBJ06_000_000Tiles[] = INCBIN_U32("graphics/Package_09_OBJ06_Graphics/OBJ06_000_000.4bpp");
const u16 gOBJ06_000_000Palette[] = INCBIN_U16("graphics/Package_09_OBJ06_Graphics/OBJ06_000_000.gbapal");
