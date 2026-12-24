#ifndef OBJ_H
#define OBJ_H

#include "gba_types.h"

/* OBJgg_iii: animation steps index Frames, then graphic selects OBJgg_iii_nnn.bmp. */
struct ObjFrame {
    u16 offset;
    u8 count;
    u8 graphic;
};

enum { OBJ_SQUARE, OBJ_WIDE, OBJ_TALL };

struct ObjPart {
    u16 : 14;
    u16 shape : 2;
    u16 : 12;
    u16 hFlip : 1;
    u16 vFlip : 1;
    u16 size : 2;
    u16 tile;
    s8 x, y;
};

typedef u8 ObjStep[2]; /* frame, duration */
enum { OBJ_JUMP = 0xFE, OBJ_STOP = 0xFF };

#endif
