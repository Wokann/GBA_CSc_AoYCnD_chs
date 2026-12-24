#ifndef CONVERT_BMP_H
#define CONVERT_BMP_H

#include "gfx.h"

void ReadBmp(char *path, struct Image *image);
void WriteBmp(char *path, struct Image *image);
void ReadBmpPalette(char *path, struct Palette *palette);

#endif
