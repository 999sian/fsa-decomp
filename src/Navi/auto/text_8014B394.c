#include "types.h"
// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x8014b394-0x8014b3f8 (1 functions). split_file divides it into the game's real files.

extern "C" void fn_80157210(u8* voice, u8 controller, s16 value);
extern u32 lbl_802D5364[];
extern "C" void fn_8014B394(u8* param_1, u32 param_2, u8 param_3, u32 param_4)
{
    if (param_2 != 0) {
        fn_80157210(param_1, param_3, (s16)param_4);
        return;
    }
    param_3 &= 0x1f;
    if (param_3 < 0x10) {
        ((u32*)(param_1 + 0xac))[param_3] = param_4;
    } else {
        lbl_802D5364[param_3 - 16] = param_4;
    }
}
