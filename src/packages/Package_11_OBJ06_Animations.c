#include "obj.h"

extern const ObjStep *const gOBJ06_000Animations[];

const ObjStep *const *const gPackage_11_OBJ06_Animations[] = {
    gOBJ06_000Animations,
};

extern const ObjStep gOBJ06_000Steps[];
const ObjStep *const gOBJ06_000Animations[] = {
    gOBJ06_000Steps + 0,
    gOBJ06_000Steps + 5,
    gOBJ06_000Steps + 7,
    gOBJ06_000Steps + 9,
    gOBJ06_000Steps + 14,
    gOBJ06_000Steps + 19,
    gOBJ06_000Steps + 23,
    gOBJ06_000Steps + 27,
    gOBJ06_000Steps + 31,
    gOBJ06_000Steps + 33,
    gOBJ06_000Steps + 35,
};

const ObjStep gOBJ06_000Steps[] = {
    /* 000 */
    { 0, 6 }, { 1, 4 }, { 2, 3 }, { 3, 2 }, { 0, OBJ_STOP },
    /* 001 */
    { 4, 1 }, { 0, OBJ_STOP },
    /* 002 */
    { 5, 1 }, { 0, OBJ_STOP },
    /* 003 */
    { 7, 8 }, { 8, 6 }, { 9, 8 }, { 10, 6 }, { 0, OBJ_JUMP },
    /* 004 */
    { 11, 8 }, { 12, 6 }, { 13, 8 }, { 14, 6 }, { 0, OBJ_JUMP },
    /* 005 */
    { 15, 4 }, { 16, 4 }, { 17, 4 }, { 0, OBJ_JUMP },
    /* 006 */
    { 18, 4 }, { 19, 4 }, { 20, 4 }, { 0, OBJ_JUMP },
    /* 007 */
    { 21, 4 }, { 22, 4 }, { 23, 4 }, { 0, OBJ_JUMP },
    /* 008 */
    { 6, 1 }, { 0, OBJ_STOP },
    /* 009 */
    { 24, 1 }, { 0, OBJ_STOP },
    /* 010 */
    { 25, 1 }, { 0, OBJ_STOP },
};
