    .section .rodata
    .incbin "baserom_jp.gba", 0x4804E4, 0x48E92C - 0x4804E4
    .global gFontTiles
gFontTiles:
    .word gFontGraphics
    .global gFontIndices
gFontIndices:
    .incbin "baserom_jp.gba", 0x48E930, 0x48E934 - 0x48E930
    .global gFontLarge
gFontLarge:
    .incbin "baserom_jp.gba", 0x48E934, 0x48ECD4 - 0x48E934
