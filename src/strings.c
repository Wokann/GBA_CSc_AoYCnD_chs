#include "gba_types.h"

extern const u8 *const MessageOfNameList[];
extern const u8 *const *const MessageOfTips[];
extern const u8 *const *const MessageOfGetItemNote[];
extern const u8 *const *const MessageOfMoviePlot[];

const u8 *GetName(u8 id)
{
    return MessageOfNameList[id];
}

const u8 *const *GetTips(u16 id)
{
    return MessageOfTips[id];
}

const u8 *const *GetItemNote(u16 id)
{
    return MessageOfGetItemNote[id];
}

const u8 *const *GetMoviePlot(u16 id)
{
    return MessageOfMoviePlot[id];
}

const u8 *const *GetMoviePlotFrom27(u16 id)
{
    const u8 *const *const *messages = &MessageOfMoviePlot[27];
    return messages[id];
}
