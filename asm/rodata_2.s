    .section .rodata
    .incbin "baserom_jp.gba", 0xAC0A8, 0xAC428 - 0xAC0A8
    .global gMenuPaletteData
gMenuPaletteData:
    .incbin "baserom_jp.gba", 0xAC428, 0xAE064 - 0xAC428
