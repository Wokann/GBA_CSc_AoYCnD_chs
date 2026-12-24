    .section .rodata
    .incbin "baserom_jp.gba", 0xD5FA8, 0x4804B0 - 0xD5FA8
    .global gEEPROM512
gEEPROM512:
    .incbin "baserom_jp.gba", 0x4804B0, 0x4804BC - 0x4804B0
    .global gEEPROM8K
gEEPROM8K:
    .incbin "baserom_jp.gba", 0x4804BC, 0x4804C8 - 0x4804BC
