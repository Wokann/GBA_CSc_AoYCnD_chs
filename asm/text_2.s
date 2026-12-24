    .text
    .incbin "baserom_jp.gba", 0xA078, 0xB34C - 0xA078
    .word gPackage_02_BG00_PaletteFrames
    .word gPackage_03_BG00_PaletteAnimations
    .incbin "baserom_jp.gba", 0xB354, 0xB5B8 - 0xB354
    .word gPackage_28_UI_Overlays
    .incbin "baserom_jp.gba", 0xB5BC, 0xB5C0 - 0xB5BC
    .word gPackage_29_UI_OverlayMaps
    .incbin "baserom_jp.gba", 0xB5C4, 0xE3F4 - 0xB5C4
    .word gPackage_01_BG00_Graphics
    .incbin "baserom_jp.gba", 0xE3F8, 0xE3FC - 0xE3F8
    .word gPackage_00_BG00_Maps
    .incbin "baserom_jp.gba", 0xE400, 0xEDAC - 0xE400
    .word gPackage_01_BG00_Graphics + 11 * 20
    .incbin "baserom_jp.gba", 0xEDB0, 0xEDB4 - 0xEDB0
    .word gPackage_00_BG00_Maps + 11 * 4
    .incbin "baserom_jp.gba", 0xEDB8, 0xEF9C - 0xEDB8
    .word gPackage_30_BG01_Graphics
    .word gPackage_31_BG01_Maps
    .incbin "baserom_jp.gba", 0xEFA4, 0xF6C0 - 0xEFA4
    .word gPackage_27_UI_Menu + 45 * 20
    .incbin "baserom_jp.gba", 0xF6C4, 0xFB68 - 0xF6C4
    .word Menu_START_022
    .incbin "baserom_jp.gba", 0xFB6C, 0xFF2C - 0xFB6C
    .word gPackage_27_UI_Menu
    .incbin "baserom_jp.gba", 0xFF30, 0x102D0 - 0xFF30
    .word gMenuResources
    .incbin "baserom_jp.gba", 0x102D4, 0x102D8 - 0x102D4
    .word Menu_L_000
    .incbin "baserom_jp.gba", 0x102DC, 0x105F8 - 0x102DC
    .word gPackage_27_UI_Menu + 10 * 20
    .incbin "baserom_jp.gba", 0x105FC, 0x10870 - 0x105FC
    .word Menu_R_001
    .incbin "baserom_jp.gba", 0x10874, 0x108C4 - 0x10874
    .word Menu_Unknown_002
    .incbin "baserom_jp.gba", 0x108C8, 0x10A40 - 0x108C8
    .word gMenuOptions
    .incbin "baserom_jp.gba", 0x10A44, 0x10D08 - 0x10A44
    .word gMenuPages
    .incbin "baserom_jp.gba", 0x10D0C, 0x10D1C - 0x10D0C
    .word gMenuVariants
    .incbin "baserom_jp.gba", 0x10D20, 0x10F60 - 0x10D20
    .word gMenuAltPages
    .incbin "baserom_jp.gba", 0x10F64, 0x11838 - 0x10F64
    .word gPackage_01_BG00_Graphics + 17 * 20
    .incbin "baserom_jp.gba", 0x1183C, 0x11844 - 0x1183C
    .word gPackage_00_BG00_Maps + 17 * 4
    .incbin "baserom_jp.gba", 0x11848, 0x11D98 - 0x11848
    .word gPackage_01_BG00_Graphics + 12 * 20
    .incbin "baserom_jp.gba", 0x11D9C, 0x11DA4 - 0x11D9C
    .word gPackage_00_BG00_Maps + 12 * 4
    .incbin "baserom_jp.gba", 0x11DA8, 0x11DDC - 0x11DA8
    .word gPackage_27_UI_Menu + 43 * 20
    .incbin "baserom_jp.gba", 0x11DE0, 0x121C4 - 0x11DE0
    .word gMenuPages
    .incbin "baserom_jp.gba", 0x121C8, 0x122C0 - 0x121C8
    .word gMenuResourceIds
    .incbin "baserom_jp.gba", 0x122C4, 0x13E50 - 0x122C4
    .word gPackage_01_BG00_Graphics + 4 * 20
    .incbin "baserom_jp.gba", 0x13E54, 0x13E58 - 0x13E54
    .word gPackage_00_BG00_Maps + 4 * 4
    .incbin "baserom_jp.gba", 0x13E5C, 0x13E60 - 0x13E5C
    .word gPackage_01_BG00_Graphics + 5 * 20
    .word gPackage_00_BG00_Maps + 5 * 4
    .incbin "baserom_jp.gba", 0x13E68, 0x141CC - 0x13E68
    .word gPackage_30_BG01_Graphics + 12  @ Graphic.palette
    .incbin "baserom_jp.gba", 0x141D0, 0x14254 - 0x141D0
    .word gPackage_01_BG00_Graphics + 4 * 20 + 12  @ Graphic.palette
    .incbin "baserom_jp.gba", 0x14258, 0x142C0 - 0x14258
    .word gPackage_30_BG01_Graphics
    .incbin "baserom_jp.gba", 0x142C4, 0x142C8 - 0x142C4
    .word gPackage_30_BG01_Graphics + 12  @ Graphic.palette
    .word gPackage_31_BG01_Maps
    .incbin "baserom_jp.gba", 0x142D0, 0x15BA4 - 0x142D0
