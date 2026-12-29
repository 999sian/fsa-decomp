#include "dolphin/types.h"
// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x8014f4ac-0x8014f64c (1 functions). split_file divides it into the game's real files.

extern u16 lbl_802944E8[];
extern "C" int fn_8014F078(u8*);
extern "C" int fn_8014F4AC(u8* env, s16* volume, s16* delta)
{
    int result = 0;
    s32& value = *(s32*)(env + 8);
    s32& step = *(s32*)(env + 16);
    switch (env[0]) {
    case 0:
        if (env[1] != 3) {
            s32 old = value;
            value += step;
            *volume = old >> 16;
            s32 diff = step;
            if (diff >= 0) *delta = diff >> 21;
            else *delta = -((-diff) >> 21);
            if (--*(u32*)(env + 4) == 0) result = fn_8014F078(env);
        } else {
            *volume = value >> 16;
            *delta = 0;
        }
        break;
    case 1:
        if (env[1] != 3) {
            s32 old = value;
            if (!env[0x26] && env[1] == 1) {
                value += step;
            } else {
                s32& pos = *(s32*)(env + 12);
                pos += step;
                int index = 193 - ((pos + 0x8000) >> 16);
                if (index < 0) index = 0;
                value = lbl_802944E8[(u32)index] << 16;
            }
            *volume = old >> 16;
            s32 diff = value - old;
            if (diff >= 0) *delta = diff >> 21;
            else *delta = -((-diff) >> 21);
            if (--*(u32*)(env + 4) == 0) result = fn_8014F078(env);
        } else {
            *volume = value >> 16;
            *delta = 0;
        }
        break;
    }
    return result;
}
