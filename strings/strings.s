.org 0x08015BB0
    .word MessageOfNameList
.org 0x08015BC0
    .word MessageOfTips
.org 0x08015BD0
    .word MessageOfGetItemNote
.org 0x08015BE0
    .word MessageOfMoviePlot
.org 0x08015BF0
    .word MessageOfMoviePlot + 27 * 4

.org 0x080ABF38
.area 0x080AC0A8 - ., 0
    .importobj BUILD_DIR + "/strings/Intro.o"
.endarea

.org 0x080AE064
.area 0x080AE718 - ., 0
    .importobj BUILD_DIR + "/strings/Menu.o"
.endarea

.org 0x080B1B88
.area 0x080B1D64 - ., 0
    .importobj BUILD_DIR + "/strings/NameList.o"
.endarea

.org 0x080B1D64
.area 0x080BC678 - ., 0
    .importobj BUILD_DIR + "/strings/Tips.o"
.endarea

.org 0x080BC678
.area 0x080BDEA0 - ., 0
    .importobj BUILD_DIR + "/strings/GetItemNote.o"
.endarea

.org 0x080BDEA0
.area 0x080CC7D8 - ., 0
    .importobj BUILD_DIR + "/strings/MoviePlot.o"
.endarea

.org 0x0848ECD4
.area 0x0848ED04 - ., 0
    .importobj BUILD_DIR + "/strings/SubPtrOf_Intro.o"
.endarea

.org 0x0848F1A0
.area 0x0848F2E0 - ., 0
    .importobj BUILD_DIR + "/strings/SubPtrOf_Menu.o"
.endarea

.org 0x084990C8
.area 0x08499158 - ., 0
    .importobj BUILD_DIR + "/strings/PtrOf_NameList.o"
.endarea

.org 0x08499158
.area 0x0849C674 - ., 0
    .importobj BUILD_DIR + "/strings/SubPtrOf_Tips.o"
    .importobj BUILD_DIR + "/strings/PtrOf_Tips.o"
.endarea

.org 0x0849C674
.area 0x0849CDE4 - ., 0
    .importobj BUILD_DIR + "/strings/SubPtrOf_GetItemNote.o"
    .importobj BUILD_DIR + "/strings/PtrOf_GetItemNote.o"
.endarea

.org 0x0849CDE4
.area 0x084A0348 - ., 0
    .importobj BUILD_DIR + "/strings/SubPtrOf_MoviePlot.o"
    .importobj BUILD_DIR + "/strings/PtrOf_MoviePlot.o"
.endarea
