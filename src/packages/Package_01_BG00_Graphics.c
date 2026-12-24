#include "package.h"

const struct Graphic gPackage_01_BG00_Graphics[] = {
    { gBG00_000Tiles, sizeof(gBG00_000Tiles), 256, 0x40, gBG00_000Palette, sizeof(gBG00_000Palette), 0, 8 },
    { gBG00_001Tiles, sizeof(gBG00_001Tiles), 256, 0x20, gBG00_001Palette, sizeof(gBG00_001Palette), 0, 0 },
    { gBG00_002Tiles, sizeof(gBG00_002Tiles), 256, 0x20, gBG00_002Palette, sizeof(gBG00_002Palette), 0, 0 },
    { gBG00_003Tiles, sizeof(gBG00_003Tiles), 256, 0x20, gBG00_003Palette, sizeof(gBG00_003Palette), 0, 0 },
    { gBG00_004Tiles, sizeof(gBG00_004Tiles), 256, 0x20, gBG00_004Palette, sizeof(gBG00_004Palette), 0, 0 },
    { gBG00_005Tiles, sizeof(gBG00_005Tiles), 256, 0x20, gBG00_005Palette, sizeof(gBG00_005Palette), 0, 0 },
    { gBG00_006Tiles, sizeof(gBG00_006Tiles), 256, 0x40, gBG00_006Palette, sizeof(gBG00_006Palette), 0, 9 },
    { gBG00_007Tiles, sizeof(gBG00_007Tiles), 256, 0x40, gBG00_007Palette, sizeof(gBG00_007Palette), 0, 8 },
    { gBG00_008Tiles, sizeof(gBG00_008Tiles), 256, 0x20, gBG00_008Palette, sizeof(gBG00_008Palette), 0, 0 },
    { gBG00_009Tiles, sizeof(gBG00_009Tiles), 256, 0x20, gBG00_009Palette, sizeof(gBG00_009Palette), 0, 0 },
    { gBG00_010Tiles, sizeof(gBG00_010Tiles), 256, 0x20, gBG00_010Palette, sizeof(gBG00_010Palette), 0, 0 },
    { gBG00_011Tiles, sizeof(gBG00_011Tiles), 256, 0x20, gBG00_011Palette, sizeof(gBG00_011Palette), 0, 0 },
    { gBG00_012Tiles, sizeof(gBG00_012Tiles), 256, 0x20, gBG00_012Palette, sizeof(gBG00_012Palette), 0, 0 },
    { gBG00_013Tiles, sizeof(gBG00_013Tiles), 256, 0x40, gBG00_013Palette, sizeof(gBG00_013Palette), 0, 8 },
    { gBG00_014Tiles, sizeof(gBG00_014Tiles), 256, 0x40, gBG00_014Palette, sizeof(gBG00_014Palette), 0, 8 },
    { gBG00_015Tiles, sizeof(gBG00_015Tiles), 256, 0x20, gBG00_015Palette, sizeof(gBG00_015Palette), 0, 2 },
    { gBG00_016Tiles, sizeof(gBG00_016Tiles), 256, 0x20, gBG00_016Palette, sizeof(gBG00_016Palette), 0, 9 },
    { gBG00_017Tiles, sizeof(gBG00_017Tiles), 256, 0x20, gBG00_017Palette, sizeof(gBG00_017Palette), 0, 0 },
    { gBG00_018Tiles, sizeof(gBG00_018Tiles), 256, 0x20, gBG00_018Palette, sizeof(gBG00_018Palette), 0, 0 },
    { gBG00_019Tiles, sizeof(gBG00_019Tiles) | 0x80000000, 256, 0x20, gBG00_019Palette, sizeof(gBG00_019Palette), 0, 9 },
    { gBG00_020Tiles, sizeof(gBG00_020Tiles) | 0x80000000, 256, 0x20, gBG00_020Palette, sizeof(gBG00_020Palette), 0, 9 },
};

const u32 gBG00_000Tiles[] = INCBIN_U32("graphics/Package_01_BG00_Graphics/BG00_000.8bpp");
const u16 gBG00_000Palette[] = INCBIN_U16("graphics/Package_01_BG00_Graphics/BG00_000.gbapal");
const u32 gBG00_001Tiles[] = INCBIN_U32("graphics/Package_01_BG00_Graphics/BG00_001.4bpp");
const u16 gBG00_001Palette[] = INCBIN_U16("graphics/Package_01_BG00_Graphics/BG00_001.gbapal");
const u32 gBG00_002Tiles[] = INCBIN_U32("graphics/Package_01_BG00_Graphics/BG00_002.4bpp");
const u16 gBG00_002Palette[] = INCBIN_U16("graphics/Package_01_BG00_Graphics/BG00_002.gbapal");
const u32 gBG00_003Tiles[] = INCBIN_U32("graphics/Package_01_BG00_Graphics/BG00_003.4bpp");
const u16 gBG00_003Palette[] = INCBIN_U16("graphics/Package_01_BG00_Graphics/BG00_003.gbapal");
const u32 gBG00_004Tiles[] = INCBIN_U32("graphics/Package_01_BG00_Graphics/BG00_004.4bpp");
const u16 gBG00_004Palette[] = INCBIN_U16("graphics/Package_01_BG00_Graphics/BG00_004.gbapal");
const u32 gBG00_005Tiles[] = INCBIN_U32("graphics/Package_01_BG00_Graphics/BG00_005.4bpp");
const u16 gBG00_005Palette[] = INCBIN_U16("graphics/Package_01_BG00_Graphics/BG00_005.gbapal");
const u32 gBG00_006Tiles[] = INCBIN_U32("graphics/Package_01_BG00_Graphics/BG00_006.8bpp");
const u16 gBG00_006Palette[] = INCBIN_U16("graphics/Package_01_BG00_Graphics/BG00_006.gbapal");
const u32 gBG00_007Tiles[] = INCBIN_U32("graphics/Package_01_BG00_Graphics/BG00_007.8bpp");
const u16 gBG00_007Palette[] = INCBIN_U16("graphics/Package_01_BG00_Graphics/BG00_007.gbapal");
const u32 gBG00_008Tiles[] = INCBIN_U32("graphics/Package_01_BG00_Graphics/BG00_008.4bpp");
const u16 gBG00_008Palette[] = INCBIN_U16("graphics/Package_01_BG00_Graphics/BG00_008.gbapal");
const u32 gBG00_009Tiles[] = INCBIN_U32("graphics/Package_01_BG00_Graphics/BG00_009.4bpp");
const u16 gBG00_009Palette[] = INCBIN_U16("graphics/Package_01_BG00_Graphics/BG00_009.gbapal");
const u32 gBG00_010Tiles[] = INCBIN_U32("graphics/Package_01_BG00_Graphics/BG00_010.4bpp");
const u16 gBG00_010Palette[] = INCBIN_U16("graphics/Package_01_BG00_Graphics/BG00_010.gbapal");
const u32 gBG00_011Tiles[] = INCBIN_U32("graphics/Package_01_BG00_Graphics/BG00_011.4bpp");
const u16 gBG00_011Palette[] = INCBIN_U16("graphics/Package_01_BG00_Graphics/BG00_011.gbapal");
const u32 gBG00_012Tiles[] = INCBIN_U32("graphics/Package_01_BG00_Graphics/BG00_012.4bpp");
const u16 gBG00_012Palette[] = INCBIN_U16("graphics/Package_01_BG00_Graphics/BG00_012.gbapal");
const u32 gBG00_013Tiles[] = INCBIN_U32("graphics/Package_01_BG00_Graphics/BG00_013.8bpp");
const u16 gBG00_013Palette[] = INCBIN_U16("graphics/Package_01_BG00_Graphics/BG00_013.gbapal");
const u32 gBG00_014Tiles[] = INCBIN_U32("graphics/Package_01_BG00_Graphics/BG00_014.8bpp");
const u16 gBG00_014Palette[] = INCBIN_U16("graphics/Package_01_BG00_Graphics/BG00_014.gbapal");
const u32 gBG00_015Tiles[] = INCBIN_U32("graphics/Package_01_BG00_Graphics/BG00_015.4bpp");
const u16 gBG00_015Palette[] = INCBIN_U16("graphics/Package_01_BG00_Graphics/BG00_015.gbapal");
const u32 gBG00_016Tiles[] = INCBIN_U32("graphics/Package_01_BG00_Graphics/BG00_015.4bpp");
const u16 gBG00_016Palette[] = INCBIN_U16("graphics/Package_01_BG00_Graphics/BG00_016.gbapal");
const u32 gBG00_017Tiles[] = INCBIN_U32("graphics/Package_01_BG00_Graphics/BG00_017.4bpp");
const u16 gBG00_017Palette[] = INCBIN_U16("graphics/Package_01_BG00_Graphics/BG00_017.gbapal");
const u32 gBG00_018Tiles[] = INCBIN_U32("graphics/Package_01_BG00_Graphics/BG00_018.4bpp");
const u16 gBG00_018Palette[] = INCBIN_U16("graphics/Package_01_BG00_Graphics/BG00_018.gbapal");
const u32 gBG00_019Tiles[] = INCBIN_U32("graphics/Package_01_BG00_Graphics/BG00_019.4bpp");
const u16 gBG00_019Palette[] = INCBIN_U16("graphics/Package_01_BG00_Graphics/BG00_019.gbapal");
const u32 gBG00_020Tiles[] = INCBIN_U32("graphics/Package_01_BG00_Graphics/BG00_020.4bpp");
const u16 gBG00_020Palette[] = INCBIN_U16("graphics/Package_01_BG00_Graphics/BG00_020.gbapal");
