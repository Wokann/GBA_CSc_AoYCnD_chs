#ifndef GRAPHICS_SAVE_CARD_H
#define GRAPHICS_SAVE_CARD_H

#include "libgba/gba_types.h"

extern const u32 gSaveCardHudTiles[];
extern const u16 gSaveCardModeMaps[3][10];
extern const u16 gSaveCardStampMaps[11][2][4];
extern const u16 gSaveCardDigitMap[10];
extern const u16 gSaveCardBarMap[2];
extern const u16 *const gSaveCardModePointers[3];
extern const u16 *const gSaveCardStampPointers[11][2];
extern const u16 *const gSaveCardDigitPointers[10];
extern const u16 *const gSaveCardBarPointers[2];

#endif
