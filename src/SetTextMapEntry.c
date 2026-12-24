#include "font.h"

void SetTextMapEntry(u16 *entry, u16 value, u8 skip)
{
    if (!skip)
        *entry = value;
}
