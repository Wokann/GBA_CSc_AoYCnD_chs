#include "package.h"

struct MenuResource {
    const u16 *const *maps;
    const u16 *palette;
    const struct Graphic *graphics;
    u16 graphicId;
    u16 tileBase;
    u32 flags;
};

extern const struct Graphic gPackage_27_UI_Menu[];
extern const u16 *const gMenuMapLists[];
extern const u16 gMenuPaletteData[];

const struct MenuResource gMenuResources[] = {
    { &gMenuMapLists[0], &gMenuPaletteData[0x0], gPackage_27_UI_Menu, 1, 0x1, 0 },
    { &gMenuMapLists[3], &gMenuPaletteData[0x6C], gPackage_27_UI_Menu, 2, 0x5, 0 },
    { &gMenuMapLists[6], &gMenuPaletteData[0xD8], gPackage_27_UI_Menu, 3, 0x9, 1 },
    { &gMenuMapLists[9], &gMenuPaletteData[0x144], gPackage_27_UI_Menu, 4, 0xD, 1 },
    { &gMenuMapLists[12], &gMenuPaletteData[0x1B0], gPackage_27_UI_Menu, 5, 0x11, 1 },
    { &gMenuMapLists[15], &gMenuPaletteData[0x258], gPackage_27_UI_Menu, 6, 0x15, 1 },
};

const u32 gMenuResourceIds[] = { 2, 6, 10, 14, 18, 22 };

const struct MenuResource gMenuOptions[] = {
    { &gMenuMapLists[42], &gMenuPaletteData[0x55E], gPackage_27_UI_Menu, 11, 0x101, 0 },
    { &gMenuMapLists[44], &gMenuPaletteData[0x5AC], gPackage_27_UI_Menu, 12, 0x108, 0 },
    { &gMenuMapLists[46], &gMenuPaletteData[0x5FA], gPackage_27_UI_Menu, 13, 0x10F, 0 },
    { &gMenuMapLists[48], &gMenuPaletteData[0x648], gPackage_27_UI_Menu, 14, 0x116, 1 },
};

const struct MenuResource gMenuVariants[] = {
    { &gMenuMapLists[38], &gMenuPaletteData[0x500], gPackage_27_UI_Menu, 10, 0x101, 0 },
    { &gMenuMapLists[39], &gMenuPaletteData[0x500], gPackage_27_UI_Menu, 10, 0x101, 0 },
    { &gMenuMapLists[40], &gMenuPaletteData[0x500], gPackage_27_UI_Menu, 10, 0x101, 0 },
    { &gMenuMapLists[41], &gMenuPaletteData[0x500], gPackage_27_UI_Menu, 10, 0x101, 1 },
};

const struct MenuResource gMenuPages[] = {
    { &gMenuMapLists[50], &gMenuPaletteData[0x778], gPackage_27_UI_Menu, 20, 0x107, 1 },
    { &gMenuMapLists[66], &gMenuPaletteData[0x8B8], gPackage_27_UI_Menu, 21, 0x107, 1 },
    { &gMenuMapLists[82], &gMenuPaletteData[0x9A8], gPackage_27_UI_Menu, 22, 0x107, 1 },
    { &gMenuMapLists[94], &gMenuPaletteData[0xAA8], gPackage_27_UI_Menu, 23, 0x107, 1 },
};

const struct MenuResource gMenuAltPages[] = {
    { &gMenuMapLists[58], &gMenuPaletteData[0x778], gPackage_27_UI_Menu, 20, 0x107, 1 },
    { &gMenuMapLists[74], &gMenuPaletteData[0x8B8], gPackage_27_UI_Menu, 21, 0x107, 1 },
    { &gMenuMapLists[88], &gMenuPaletteData[0x9A8], gPackage_27_UI_Menu, 22, 0x107, 1 },
    { &gMenuMapLists[100], &gMenuPaletteData[0xAA8], gPackage_27_UI_Menu, 23, 0x107, 1 },
};
