    .text
    @ BG02 group 14 uses a 4-byte relative offset and 20-byte Graphic records.
    .incbin "baserom_jp.gba", 0x15BF4, 0x15FD0 - 0x15BF4
    .word gPackage_01_BG00_Graphics + 7 * 20
    .incbin "baserom_jp.gba", 0x15FD4, 0x15FD8 - 0x15FD4
    .word gPackage_00_BG00_Maps + 7 * 4
    .incbin "baserom_jp.gba", 0x15FDC, 0x16258 - 0x15FDC
    .word gPackage_01_BG00_Graphics + 2 * 20
    .incbin "baserom_jp.gba", 0x1625C, 0x16260 - 0x1625C
    .word gPackage_00_BG00_Maps + 2 * 4
    .incbin "baserom_jp.gba", 0x16264, 0x16314 - 0x16264
    .word gPackage_01_BG00_Graphics + 1 * 20
    .incbin "baserom_jp.gba", 0x16318, 0x1631C - 0x16318
    .word gPackage_00_BG00_Maps + 1 * 4
    .incbin "baserom_jp.gba", 0x16320, 0x1674C - 0x16320
    .word gPackage_01_BG00_Graphics
    .incbin "baserom_jp.gba", 0x16750, 0x16754 - 0x16750
    .word gPackage_00_BG00_Maps
    .incbin "baserom_jp.gba", 0x16758, 0x1688C - 0x16758
    .word gPackage_01_BG00_Graphics + 8 * 20
    .incbin "baserom_jp.gba", 0x16890, 0x16894 - 0x16890
    .word gPackage_00_BG00_Maps + 8 * 4
    .incbin "baserom_jp.gba", 0x16898, 0x16AB0 - 0x16898
    .word gPackage_01_BG00_Graphics + 9 * 20
    .incbin "baserom_jp.gba", 0x16AB4, 0x16AB8 - 0x16AB4
    .word gPackage_00_BG00_Maps + 9 * 4
    .word gPackage_01_BG00_Graphics + 10 * 20
    .word gPackage_00_BG00_Maps + 10 * 4
    .incbin "baserom_jp.gba", 0x16AC4, 0x170B8 - 0x16AC4
    .word gPackage_01_BG00_Graphics + 12  @ Graphic.palette
    .incbin "baserom_jp.gba", 0x170BC, 0x1766C - 0x170BC
    .word gPackage_04_BG02_Graphics
    .incbin "baserom_jp.gba", 0x17670, 0x17FCC - 0x17670
    .word gPackage_04_BG02_Graphics
    .incbin "baserom_jp.gba", 0x17FD0, 0x1802C - 0x17FD0
    .word gPackage_04_BG02_Graphics
    .incbin "baserom_jp.gba", 0x18030, 0x1A67C - 0x18030
    .word gPackage_04_BG02_Graphics + 14 * 4
    .incbin "baserom_jp.gba", 0x1A680, 0x1A8F0 - 0x1A680
    .word gPackage_01_BG00_Graphics + 15 * 20
    .word gPackage_00_BG00_Maps + 15 * 4
    .incbin "baserom_jp.gba", 0x1A8F8, 0x1ABE8 - 0x1A8F8
    .word gPackage_04_BG02_Graphics + 14 * 4
    .incbin "baserom_jp.gba", 0x1ABEC, 0x1ABF4 - 0x1ABEC
    .word gPackage_04_BG02_Graphics + 14 * 4 + 3 * 20
    .incbin "baserom_jp.gba", 0x1ABF8, 0x1ABFC - 0x1ABF8
    .word gPackage_04_BG02_Graphics + 14 * 4 + 6 * 20
    .incbin "baserom_jp.gba", 0x1AC00, 0x1AD2C - 0x1AC00
    .word gPackage_04_BG02_Graphics + 14 * 4
    .incbin "baserom_jp.gba", 0x1AD30, 0x1AD38 - 0x1AD30
    .word gPackage_04_BG02_Graphics + 14 * 4 + 3 * 20
    .incbin "baserom_jp.gba", 0x1AD3C, 0x1AD40 - 0x1AD3C
    .word gPackage_04_BG02_Graphics + 14 * 4 + 6 * 20
    .incbin "baserom_jp.gba", 0x1AD44, 0x1AF48 - 0x1AD44
    .word gPackage_04_BG02_Graphics + 14 * 4
    .incbin "baserom_jp.gba", 0x1AF4C, 0x1AF54 - 0x1AF4C
    .word gPackage_04_BG02_Graphics + 14 * 4 + 9 * 20
    .incbin "baserom_jp.gba", 0x1AF58, 0x1B604 - 0x1AF58
    .word gPackage_04_BG02_Graphics + 14 * 4
    .word gPackage_04_BG02_Graphics + 14 * 4 + 21 * 20
    .incbin "baserom_jp.gba", 0x1B60C, 0x1BFFC - 0x1B60C
    .word gPackage_04_BG02_Graphics + 14 * 4
    .incbin "baserom_jp.gba", 0x1C000, 0x1C2D8 - 0x1C000
    .word gPackage_00_BG00_Maps + 6 * 4
    .word gPackage_00_BG00_Maps + 6 * 4 + 4  @ BGMap.width
    .word gPackage_00_BG00_Maps + 6 * 4 + 6  @ BGMap.height
    .word gPackage_01_BG00_Graphics + 6 * 20
    .incbin "baserom_jp.gba", 0x1C2E8, 0x1C510 - 0x1C2E8
    .word gPackage_04_BG02_Graphics + 14 * 4
    .incbin "baserom_jp.gba", 0x1C514, 0x1C518 - 0x1C514
    .word gPackage_04_BG02_Graphics + 14 * 4 + 29 * 20
    .incbin "baserom_jp.gba", 0x1C51C, 0x1CDA4 - 0x1C51C
    .word gPackage_04_BG02_Graphics + 14 * 4
    .incbin "baserom_jp.gba", 0x1CDA8, 0x1CDAC - 0x1CDA8
    .word gPackage_04_BG02_Graphics + 14 * 4 + 13 * 20
    .incbin "baserom_jp.gba", 0x1CDB0, 0x1D968 - 0x1CDB0
    .word gPackage_04_BG02_Graphics + 14 * 4
    .incbin "baserom_jp.gba", 0x1D96C, 0x1DA48 - 0x1D96C
    .word gPackage_01_BG00_Graphics + 16 * 20
    .word gPackage_00_BG00_Maps + 16 * 4
    .incbin "baserom_jp.gba", 0x1DA50, 0x1E294 - 0x1DA50
    .word gPackage_04_BG02_Graphics + 14 * 4
    .word gPackage_04_BG02_Graphics + 14 * 4 + 50 * 20
    .incbin "baserom_jp.gba", 0x1E29C, 0x1E548 - 0x1E29C
    .word gPackage_28_UI_Overlays
    .word gPackage_28_UI_Overlays + 12  @ Graphic.palette
    .word gPackage_29_UI_OverlayMaps
    .incbin "baserom_jp.gba", 0x1E554, 0x1F40C - 0x1E554
    .word gObjResources
    .incbin "baserom_jp.gba", 0x1F410, 0x1F8AC - 0x1F410
    .word gObjResources
    .incbin "baserom_jp.gba", 0x1F8B0, 0x1F95C - 0x1F8B0
    .word gObjResources
    .incbin "baserom_jp.gba", 0x1F960, 0x34A5C - 0x1F960
    .word gPackage_01_BG00_Graphics + 3 * 20
    .incbin "baserom_jp.gba", 0x34A60, 0x34A68 - 0x34A60
    .word gPackage_00_BG00_Maps + 3 * 4
    .incbin "baserom_jp.gba", 0x34A6C, 0x8E3FC - 0x34A6C
    .word gHudModeTiles
    .incbin "baserom_jp.gba", 0x8E400, 0x8E458 - 0x8E400
    .word gHudModeTiles
    .incbin "baserom_jp.gba", 0x8E45C, 0x910EC - 0x8E45C
    .word gObjResources
    .incbin "baserom_jp.gba", 0x910F0, 0x9134C - 0x910F0
    .word gPackage_27_UI_Menu
    .incbin "baserom_jp.gba", 0x91350, 0x91B98 - 0x91350
    .word gPackage_27_UI_Menu
    .incbin "baserom_jp.gba", 0x91B9C, 0x9245C - 0x91B9C
    .word gPackage_27_UI_Menu
    .incbin "baserom_jp.gba", 0x92460, 0x9277C - 0x92460
    .word gObjResources
    .incbin "baserom_jp.gba", 0x92780, 0x93590 - 0x92780
    .word gObjResources
    .incbin "baserom_jp.gba", 0x93594, 0x96FF4 - 0x93594
