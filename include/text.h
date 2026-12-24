#ifndef TEXT_H
#define TEXT_H

#include <stddef.h>
#include "gba_types.h"

#define TEXT_BYTES(s) (sizeof(s) - 1)
#define TEXT_LENGTH(s) (TEXT_BYTES(s) / 2)

/* Each line owns its bytes, even when two lines have identical text. */
#define TEXT_LINE(s, flag) \
    ((const u8 *)&(const struct __attribute__((packed)) { \
        u8 data[TEXT_BYTES(s) % 2 || TEXT_LENGTH(s) > 255 ? -1 : TEXT_BYTES(s)]; \
        u8 length; \
        u8 end; \
    }){ s, TEXT_LENGTH(s), flag })

#define LINE(s) TEXT_LINE(s, 0x80)
#define NEXT_PAGE(s) TEXT_LINE(s, 0xC0)

#define TEXT_PTR __attribute__((section(".ptr")))

#endif

