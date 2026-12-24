    .section .rodata
    .incbin "baserom_jp.gba", 0x48ED04, 0x48EF28 - 0x48ED04
    .global gMenuMapLists
gMenuMapLists:
    .incbin "baserom_jp.gba", 0x48EF28, 0x48F1A0 - 0x48EF28
