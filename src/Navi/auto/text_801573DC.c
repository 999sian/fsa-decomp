#include "types.h"

extern u32 fn_80143FE0(u8* voice);

void fn_801573DC(u32* ticks, u8* voice)
{
    u32 rate = fn_80143FE0(voice);
    *ticks = ((*ticks << 16) / rate * 1000) >> 5;
}
