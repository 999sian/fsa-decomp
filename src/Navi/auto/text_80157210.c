#include "types.h"
// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x80157210-0x801572a8 (1 functions). split_file divides it into the game's real files.

extern "C" u8 fn_80157100(u8 controller);
extern "C" void fn_80155D54(u8 controller, u8 channel, u8 set, s16 value);
extern "C" void fn_80157210(u8* param_1, u8 param_2, s16 param_3) {
    s16 clamped = param_3 < 0 ? 0 : param_3 > 0x3fff ? 0x3fff : param_3;
    s32 type = (u8)fn_80157100(param_2);
    if (type >= 0xa2 || type < 0xa0) {
        if (param_1[0x121] != 0xff) {
            fn_80155D54(param_2, param_1[0x121], param_1[0x122], clamped);
        }
    }
}
