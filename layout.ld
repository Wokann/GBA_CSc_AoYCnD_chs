OUTPUT_ARCH(arm)
ENTRY(_start)

MEMORY
{
    EWRAM (rw) : ORIGIN = 0x02000000, LENGTH = 256K
    IWRAM (rw) : ORIGIN = 0x03000000, LENGTH = 32K
    ROM   (rx) : ORIGIN = 0x08000000, LENGTH = 16M
}

gTextWindow = 0x020018A0;
gEEPROMConfig = 0x0202FD60;

SECTIONS
{
    .text :
    {
        asm/text_0.o(.text)
            src/DrawTextLineToMap.o(.text)
        . = ABSOLUTE(0x08009B74);
        asm/text_1.o(.text)
            src/GetTextMap.o(.text)
        . = ABSOLUTE(0x08009F3C);
            src/RenderText.o(.text)
        . = ABSOLUTE(0x0800A068);
            src/SetTextMapEntry.o(.text)
        . = ABSOLUTE(0x0800A078);
        asm/text_2.o(.text)
            src/strings.o(.text)
        . = ABSOLUTE(0x08015BF4);
        asm/text_3.o(.text)
            src/eeprom.o(.text)
        . = ABSOLUTE(0x08097378);
        asm/text_4.o(.text)
    } > ROM = 0xFF

    .rodata :
    {
        asm/rodata_0.o(.rodata)
            src/font.o(.rodata)
        asm/rodata_1.o(.rodata)
            strings/Intro.o(.rodata)
        . = ABSOLUTE(0x080AC0A8);
        asm/rodata_2.o(.rodata)
            strings/Menu.o(.rodata)
        . = ABSOLUTE(0x080AE718);
        asm/rodata_3.o(.rodata)
            strings/NameList.o(.rodata)
            strings/Tips.o(.rodata)
            strings/GetItemNote.o(.rodata)
            strings/MoviePlot.o(.rodata)
        . = ABSOLUTE(0x080CC7D8);
        asm/rodata_4.o(.rodata)
            src/hud.o(.rodata)
        asm/rodata_5.o(.rodata)
            src/eeprom.o(.rodata)
        . = ABSOLUTE(0x084804E4);
        asm/rodata_6.o(.rodata)
            strings/Intro.o(.ptr)
        . = ABSOLUTE(0x0848ED04);
        asm/rodata_7.o(.rodata)
            strings/Menu.o(.ptr)
        . = ABSOLUTE(0x0848F2E0);
            src/MenuResources.o(.rodata)
        asm/rodata_8.o(.rodata)
            strings/NameList.o(.ptr)
            strings/Tips.o(.ptr)
            strings/GetItemNote.o(.ptr)
            strings/MoviePlot.o(.ptr)
        . = ABSOLUTE(0x084A0348);
        asm/rodata_9.o(.rodata)
            src/StageResources.o(.rodata)
        asm/rodata_10.o(.rodata)
            src/ObjResources.o(.rodata)
        asm/rodata_11.o(.rodata)
    } > ROM = 0xFF

    .Package_00_BG00_Maps 0x084E0000 :
    {
        src/packages/Package_00_BG00_Maps.o(.rodata)
        . = ALIGN(., 0x1000);
    } > ROM = 0xFF

    .Package_01_BG00_Graphics :
    {
        src/packages/Package_01_BG00_Graphics.o(.rodata)
        . = ALIGN(., 0x10000);
    } > ROM = 0xFF

    .Package_02_BG00_PaletteFrames :
    {
        src/packages/Package_02_BG00_PaletteFrames.o(.rodata)
        . = ALIGN(., 0x800);
    } > ROM = 0xFF

    .Package_03_BG00_PaletteAnimations :
    {
        src/packages/Package_03_BG00_PaletteAnimations.o(.rodata)
        . = MAX(ALIGN(., 0x100), 0x500);
    } > ROM = 0xFF

    .Package_04_BG02_Graphics :
    {
        src/packages/Package_04_BG02_Graphics.o(.rodata)
        . = ALIGN(., 0x80000);
    } > ROM = 0xFF

    .Package_05_BG02_MetatileMaps :
    {
        src/packages/Package_05_BG02_MetatileMaps.o(.rodata)
        gBG02_MapsEnd = .;
        . = ALIGN(., 0x80000);
    } > ROM = 0xFF

    .Package_06_OBJ00_Graphics :
    {
        src/packages/Package_06_OBJ00_Graphics.o(.rodata)
        . = ALIGN(., 0x8000);
    } > ROM = 0xFF

    .Package_07_OBJ00_OAM :
    {
        src/packages/Package_07_OBJ00_OAM.o(.rodata)
        . = ALIGN(., 0x8000);
    } > ROM = 0xFF

    .Package_08_OBJ00_Animations :
    {
        src/packages/Package_08_OBJ00_Animations.o(.rodata)
        . = ALIGN(., 0x4000);
    } > ROM = 0xFF

    .Package_09_OBJ06_Graphics :
    {
        src/packages/Package_09_OBJ06_Graphics.o(.rodata)
        . = ALIGN(., 0x1000);
    } > ROM = 0xFF

    .Package_10_OBJ06_OAM :
    {
        src/packages/Package_10_OBJ06_OAM.o(.rodata)
        . = ALIGN(., 0x800);
    } > ROM = 0xFF

    .Package_11_OBJ06_Animations :
    {
        src/packages/Package_11_OBJ06_Animations.o(.rodata)
        . = ALIGN(., 0x400);
    } > ROM = 0xFF

    .Package_12_OBJ01_Graphics :
    {
        src/packages/Package_12_OBJ01_Graphics.o(.rodata)
        . = ALIGN(., 0x8000);
    } > ROM = 0xFF

    .Package_13_OBJ01_OAM :
    {
        src/packages/Package_13_OBJ01_OAM.o(.rodata)
        . = ALIGN(., 0x8000);
    } > ROM = 0xFF

    .Package_14_OBJ01_Animations :
    {
        src/packages/Package_14_OBJ01_Animations.o(.rodata)
        . = ALIGN(., 0x4000);
    } > ROM = 0xFF

    .Package_15_OBJ02_Graphics :
    {
        src/packages/Package_15_OBJ02_Graphics.o(.rodata)
    } > ROM = 0xFF

    .chs_font ALIGN(0x1000) :
    {
        src/font_chs.o(.rodata)
    } > ROM = 0xFF

    .Package_16_OBJ02_OAM ADDR(.Package_15_OBJ02_Graphics) + ALIGN(. - ADDR(.Package_15_OBJ02_Graphics), 0x80000) :
    {
        src/packages/Package_16_OBJ02_OAM.o(.rodata)
        . = ALIGN(., 0x10000);
    } > ROM = 0xFF

    .Package_17_OBJ02_Animations :
    {
        src/packages/Package_17_OBJ02_Animations.o(.rodata)
        . = ALIGN(., 0x10000);
    } > ROM = 0xFF

    .Package_18_OBJ03_Graphics :
    {
        src/packages/Package_18_OBJ03_Graphics.o(.rodata)
        . = ALIGN(., 0x10000);
    } > ROM = 0xFF

    .Package_19_OBJ03_OAM :
    {
        src/packages/Package_19_OBJ03_OAM.o(.rodata)
        . = ALIGN(., 0x10000);
    } > ROM = 0xFF

    .Package_20_OBJ03_Animations :
    {
        src/packages/Package_20_OBJ03_Animations.o(.rodata)
        . = ALIGN(., 0x10000);
    } > ROM = 0xFF

    .Package_21_OBJ04_Graphics :
    {
        src/packages/Package_21_OBJ04_Graphics.o(.rodata)
        . = MAX(ALIGN(., 0x100), 0xE0000);
    } > ROM = 0xFF

    .Package_22_OBJ04_OAM :
    {
        src/packages/Package_22_OBJ04_OAM.o(.rodata)
        . = ALIGN(., 0x10000);
    } > ROM = 0xFF

    .Package_23_OBJ04_Animations :
    {
        src/packages/Package_23_OBJ04_Animations.o(.rodata)
        . = ALIGN(., 0x10000);
    } > ROM = 0xFF

    .Package_24_OBJ05_Graphics :
    {
        src/packages/Package_24_OBJ05_Graphics.o(.rodata)
        . = ALIGN(., 0x100);
    } > ROM = 0xFF

    .Package_25_OBJ05_OAM :
    {
        src/packages/Package_25_OBJ05_OAM.o(.rodata)
        . = ALIGN(., 0x100);
    } > ROM = 0xFF

    .Package_26_OBJ05_Animations :
    {
        src/packages/Package_26_OBJ05_Animations.o(.rodata)
        . = ALIGN(., 0x100);
    } > ROM = 0xFF

    .Package_27_UI_Menu :
    {
        src/packages/Package_27_UI_Menu.o(.rodata)
        . = ALIGN(., 0x10000);
    } > ROM = 0xFF

    .Package_28_UI_Overlays :
    {
        src/packages/Package_28_UI_Overlays.o(.rodata)
        . = ALIGN(., 0x10000);
    } > ROM = 0xFF

    .Package_29_UI_OverlayMaps :
    {
        src/packages/Package_29_UI_OverlayMaps.o(.rodata)
        . = ALIGN(., 0x4000);
    } > ROM = 0xFF

    .Package_30_BG01_Graphics :
    {
        src/packages/Package_30_BG01_Graphics.o(.rodata)
        . = ALIGN(., 0x1000);
    } > ROM = 0xFF

    .Package_31_BG01_Maps :
    {
        src/packages/Package_31_BG01_Maps.o(.rodata)
        . = ALIGN(., 0x100);
    } > ROM = 0xFF

    .tail 0x08F0DD00 :
    {
        asm/rodata_12.o(.rodata)
    } > ROM = 0xFF

    .chs ALIGN(0x1000) :
    {
        src/RenderTextChs.o(.text)
        src/DrawTextLineToMapChs.o(.text)
        src/save.o(.text)
        src/RenderTextChs.o(.rodata)
        src/DrawTextLineToMapChs.o(.rodata)
    } > ROM = 0xFF
}
