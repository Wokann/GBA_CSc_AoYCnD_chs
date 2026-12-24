;HackInOriginAddress
UnlockCharmapLimit          equ 0x08009F9A
ExpandChineseFontJump       equ 0x08009FC6
ExpandChineseFontBack       equ 0x08009FD8
FontGlyphAddress            equ 0x0848E92C

;HackFunctionAddress
ExpandChineseFontAddress    equ 0x08FD0000
;JPFontNewAddress            equ 0x09000000
CHSFontAddress              equ 0x09000000


gEEPROMConfig               equ 0x0202FD60
EEPROM_SaveAddress          equ 0x0DFFFF00

EEPROM_Type                 equ 0x084804A4
EEPROM_Config512            equ EEPROM_Type + 0xC
EEPROM_Config8k             equ EEPROM_Config512 + 0xC

//EEPROMConfigure             equ 0x0804DCD0 //nothing to hack
//DMA3Transfer                equ 0x0804DD18 //nothing to hack
EEPROMRead                  equ 0x080970BC //need to hack
//V120-V126: 70 B5 A2 B0 0D 1C 00 04 03 0C
EEPROMWrite                 equ 0x08097180 //need to hack
/*
V120-V122: 30 B5 A9 B0 0D 1C 00 04 04 0C
V124: F0 B5 AC B0 0D 1C 00 04 01 0C
V126: F0 B5 47 46 80 B4 AC B0 0E 1C
*/
//EEPROMCompare               equ 0x0804DFBC //nothing to hack
//EEPROMWrite1_check          equ 0x0804E014 //nothing to hack

HardwareSaveFlag            equ 0x06017FFC
Hack_Address                equ 0x09D00000