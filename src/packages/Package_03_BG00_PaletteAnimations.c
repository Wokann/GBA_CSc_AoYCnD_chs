#include "gba_types.h"

typedef u8 PaletteStep[2]; /* frame, duration */

extern const PaletteStep *const gBG00_PaletteTrack_00[];
extern const PaletteStep *const gBG00_PaletteTrack_01[];
extern const PaletteStep *const gBG00_PaletteTrack_02[];
extern const PaletteStep *const gBG00_PaletteTrack_03[];
extern const PaletteStep *const gBG00_PaletteTrack_04[];
extern const PaletteStep *const gBG00_PaletteTrack_05[];
extern const PaletteStep *const gBG00_PaletteTrack_06[];
extern const PaletteStep *const gBG00_PaletteTrack_07[];
extern const PaletteStep *const gBG00_PaletteTrack_08[];
extern const PaletteStep *const gBG00_PaletteTrack_09[];
extern const PaletteStep *const gBG00_PaletteTrack_10[];
extern const PaletteStep *const gBG00_PaletteTrack_11[];
extern const PaletteStep *const gBG00_PaletteTrack_12[];
extern const PaletteStep *const gBG00_PaletteTrack_13[];
extern const PaletteStep *const gBG00_PaletteTrack_14[];
extern const PaletteStep *const gBG00_PaletteTrack_15[];
extern const PaletteStep *const gBG00_PaletteTrack_16[];
extern const PaletteStep *const gBG00_PaletteTrack_17[];
extern const PaletteStep *const gBG00_PaletteTrack_18[];
extern const PaletteStep *const gBG00_PaletteTrack_19[];

const PaletteStep *const *const gPackage_03_BG00_PaletteAnimations[] = {
    gBG00_PaletteTrack_00,
    gBG00_PaletteTrack_01,
    gBG00_PaletteTrack_02,
    gBG00_PaletteTrack_03,
    gBG00_PaletteTrack_04,
    gBG00_PaletteTrack_05,
    gBG00_PaletteTrack_06,
    gBG00_PaletteTrack_07,
    gBG00_PaletteTrack_08,
    gBG00_PaletteTrack_09,
    gBG00_PaletteTrack_10,
    gBG00_PaletteTrack_11,
    gBG00_PaletteTrack_12,
    gBG00_PaletteTrack_13,
    gBG00_PaletteTrack_14,
    gBG00_PaletteTrack_15,
    gBG00_PaletteTrack_16,
    gBG00_PaletteTrack_17,
    gBG00_PaletteTrack_18,
    gBG00_PaletteTrack_19,
};

extern const PaletteStep gBG00_PaletteSteps_00[];
const PaletteStep *const gBG00_PaletteTrack_00[] = { gBG00_PaletteSteps_00 };
const PaletteStep gBG00_PaletteSteps_00[] = {
    { 0, 1 }, { 1, 1 }, { 2, 1 }, { 3, 1 }, { 4, 1 }, { 5, 1 },
    { 6, 1 }, { 7, 1 }, { 6, 1 }, { 5, 1 }, { 4, 1 }, { 3, 1 },
    { 2, 1 }, { 1, 1 }, { 0, 0xFE },
};

extern const PaletteStep gBG00_PaletteSteps_01[];
const PaletteStep *const gBG00_PaletteTrack_01[] = { gBG00_PaletteSteps_01 };
const PaletteStep gBG00_PaletteSteps_01[] = {
    { 0, 16 }, { 1, 4 }, { 2, 4 }, { 3, 4 }, { 4, 4 }, { 5, 4 },
    { 6, 4 }, { 7, 16 }, { 6, 4 }, { 5, 4 }, { 4, 4 }, { 3, 4 },
    { 2, 4 }, { 1, 4 }, { 0, 0xFE },
};

extern const PaletteStep gBG00_PaletteSteps_02[];
const PaletteStep *const gBG00_PaletteTrack_02[] = { gBG00_PaletteSteps_02 };
const PaletteStep gBG00_PaletteSteps_02[] = {
    { 0, 12 }, { 1, 2 }, { 2, 2 }, { 3, 12 }, { 2, 2 }, { 1, 2 },
    { 0, 0xFE },
};

extern const PaletteStep gBG00_PaletteSteps_03[];
const PaletteStep *const gBG00_PaletteTrack_03[] = { gBG00_PaletteSteps_03 };
const PaletteStep gBG00_PaletteSteps_03[] = {
    { 0, 64 }, { 1, 64 }, { 0, 0xFE },
};

extern const PaletteStep gBG00_PaletteSteps_04[];
const PaletteStep *const gBG00_PaletteTrack_04[] = { gBG00_PaletteSteps_04 };
const PaletteStep gBG00_PaletteSteps_04[] = {
    { 0, 32 }, { 1, 4 }, { 2, 4 }, { 3, 12 }, { 0, 6 }, { 3, 6 },
    { 0, 6 }, { 3, 6 }, { 0, 6 }, { 3, 6 }, { 0, 6 }, { 3, 6 },
    { 0, 6 }, { 3, 127 }, { 0, 0xFF },
};

extern const PaletteStep gBG00_PaletteSteps_05[];
const PaletteStep *const gBG00_PaletteTrack_05[] = { gBG00_PaletteSteps_05 };
const PaletteStep gBG00_PaletteSteps_05[] = {
    { 0, 32 }, { 1, 8 }, { 2, 8 }, { 3, 8 }, { 4, 8 }, { 5, 8 },
    { 6, 8 }, { 7, 8 }, { 6, 8 }, { 5, 8 }, { 4, 8 }, { 3, 8 },
    { 2, 8 }, { 1, 8 }, { 0, 0xFE },
};

extern const PaletteStep gBG00_PaletteSteps_06[];
const PaletteStep *const gBG00_PaletteTrack_06[] = { gBG00_PaletteSteps_06 };
const PaletteStep gBG00_PaletteSteps_06[] = {
    { 0, 16 }, { 1, 2 }, { 0, 32 }, { 1, 2 }, { 0, 8 }, { 1, 2 },
    { 0, 48 }, { 1, 2 }, { 0, 0xFE },
};

extern const PaletteStep gBG00_PaletteSteps_07[];
const PaletteStep *const gBG00_PaletteTrack_07[] = { gBG00_PaletteSteps_07 };
const PaletteStep gBG00_PaletteSteps_07[] = {
    { 0, 8 }, { 1, 8 }, { 2, 8 }, { 3, 8 }, { 4, 8 }, { 5, 8 },
    { 6, 8 }, { 7, 8 }, { 6, 8 }, { 5, 8 }, { 4, 8 }, { 3, 8 },
    { 2, 8 }, { 1, 8 }, { 0, 0xFE },
};

extern const PaletteStep gBG00_PaletteSteps_08[];
const PaletteStep *const gBG00_PaletteTrack_08[] = { gBG00_PaletteSteps_08 };
const PaletteStep gBG00_PaletteSteps_08[] = {
    { 7, 127 }, { 7, 32 }, { 6, 24 }, { 5, 16 }, { 4, 16 }, { 3, 16 },
    { 2, 16 }, { 1, 16 }, { 0, 16 }, { 0, 0xFF },
};

extern const PaletteStep gBG00_PaletteSteps_09[];
const PaletteStep *const gBG00_PaletteTrack_09[] = { gBG00_PaletteSteps_09 };
const PaletteStep gBG00_PaletteSteps_09[] = {
    { 0, 16 }, { 1, 16 }, { 2, 16 }, { 0, 0xFE },
};

extern const PaletteStep gBG00_PaletteSteps_10[];
const PaletteStep *const gBG00_PaletteTrack_10[] = { gBG00_PaletteSteps_10 };
const PaletteStep gBG00_PaletteSteps_10[] = {
    { 0, 5 }, { 1, 5 }, { 2, 5 }, { 3, 5 }, { 2, 5 }, { 1, 5 },
    { 0, 0xFE },
};

extern const PaletteStep gBG00_PaletteSteps_11[];
const PaletteStep *const gBG00_PaletteTrack_11[] = { gBG00_PaletteSteps_11 };
const PaletteStep gBG00_PaletteSteps_11[] = {
    { 0, 127 }, { 0, 32 }, { 1, 24 }, { 2, 16 }, { 3, 16 }, { 4, 16 },
    { 5, 16 }, { 6, 16 }, { 7, 16 }, { 0, 0xFF },
};

extern const PaletteStep gBG00_PaletteSteps_12[];
const PaletteStep *const gBG00_PaletteTrack_12[] = { gBG00_PaletteSteps_12 };
const PaletteStep gBG00_PaletteSteps_12[] = {
    { 0, 127 }, { 0, 127 }, { 0, 127 }, { 0, 127 }, { 0, 127 }, { 0, 127 },
    { 0, 127 }, { 0, 127 }, { 0, 127 }, { 0, 127 }, { 0, 127 }, { 0, 127 },
    { 0, 127 }, { 0, 127 }, { 0, 127 }, { 0, 127 }, { 0, 127 }, { 0, 127 },
    { 0, 127 }, { 0, 127 }, { 1, 127 }, { 2, 127 }, { 3, 127 }, { 4, 127 },
    { 5, 127 }, { 6, 127 }, { 0, 0xFF },
};

extern const PaletteStep gBG00_PaletteSteps_13[];
const PaletteStep *const gBG00_PaletteTrack_13[] = { gBG00_PaletteSteps_13 };
const PaletteStep gBG00_PaletteSteps_13[] = {
    { 0, 127 }, { 1, 127 }, { 2, 127 }, { 3, 127 }, { 4, 127 }, { 5, 127 },
    { 6, 127 }, { 0, 0xFF },
};

extern const PaletteStep gBG00_PaletteSteps_14[];
const PaletteStep *const gBG00_PaletteTrack_14[] = { gBG00_PaletteSteps_14 };
const PaletteStep gBG00_PaletteSteps_14[] = {
    { 0, 32 }, { 1, 4 }, { 2, 2 }, { 3, 127 }, { 0, 0xFF },
};

extern const PaletteStep gBG00_PaletteSteps_15[];
const PaletteStep *const gBG00_PaletteTrack_15[] = { gBG00_PaletteSteps_15 };
const PaletteStep gBG00_PaletteSteps_15[] = {
    { 0, 32 }, { 0, 0xFF },
};

extern const PaletteStep gBG00_PaletteSteps_16[];
const PaletteStep *const gBG00_PaletteTrack_16[] = { gBG00_PaletteSteps_16 };
const PaletteStep gBG00_PaletteSteps_16[] = {
    { 0, 8 }, { 0, 0xFF },
};

extern const PaletteStep gBG00_PaletteSteps_17[];
const PaletteStep *const gBG00_PaletteTrack_17[] = { gBG00_PaletteSteps_17 };
const PaletteStep gBG00_PaletteSteps_17[] = {
    { 0, 127 }, { 0, 0xFF },
};

extern const PaletteStep gBG00_PaletteSteps_18[];
const PaletteStep *const gBG00_PaletteTrack_18[] = { gBG00_PaletteSteps_18 };
const PaletteStep gBG00_PaletteSteps_18[] = {
    { 0, 48 }, { 1, 2 }, { 0, 4 }, { 1, 16 }, { 0, 2 }, { 1, 12 },
    { 0, 0xFE },
};

extern const PaletteStep gBG00_PaletteSteps_19[];
const PaletteStep *const gBG00_PaletteTrack_19[] = { gBG00_PaletteSteps_19 };
const PaletteStep gBG00_PaletteSteps_19[] = {
    { 0, 4 }, { 1, 4 }, { 2, 4 }, { 3, 4 }, { 4, 4 }, { 5, 4 },
    { 6, 4 }, { 7, 4 }, { 6, 4 }, { 5, 4 }, { 4, 4 }, { 3, 4 },
    { 2, 4 }, { 1, 4 }, { 0, 0xFE },
};
