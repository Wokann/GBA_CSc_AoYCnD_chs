    .text
    .thumb
    .global _start
_start:
    .incbin "baserom_jp.gba", 0x0, 0x3108 - 0x0
    .word gPackage_02_BG00_PaletteFrames
    .word gPackage_03_BG00_PaletteAnimations
    .incbin "baserom_jp.gba", 0x3110, 0x8FE8 - 0x3110
    .word gPackage_27_UI_Menu
    .incbin "baserom_jp.gba", 0x8FEC, 0x9078 - 0x8FEC
    .word gPackage_27_UI_Menu + 35 * 20
    .incbin "baserom_jp.gba", 0x907C, 0x90A4 - 0x907C
    .word gPackage_27_UI_Menu
    .incbin "baserom_jp.gba", 0x90A8, 0x9934 - 0x90A8
