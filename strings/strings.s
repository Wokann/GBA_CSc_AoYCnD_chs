.org CHSFontAddress + 0x70000   ;0x09070000
.align 16
CHSText:
.importobj "./build/strings/chs/Menu.o"
.importobj "./build/strings/chs/NameList.o"
.importobj "./build/strings/chs/Tips.o"
.importobj "./build/strings/chs/GetItemNote.o"
.importobj "./build/strings/chs/MoviePlot.o"

/*
;日文原文（测试）
.org 0x080B1B88
.incbin "./build/strings/jpn/NameList.bin"
.org 0x080B1D64
.incbin "./build/strings/jpn/Tips.bin"
.org 0x080BC678
.incbin "./build/strings/jpn/GetItemNote.bin"
.org 0x080BDEA0
.incbin "./build/strings/jpn/MoviePlot.bin"
*/