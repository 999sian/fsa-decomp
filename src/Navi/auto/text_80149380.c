#include "types.h"
// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x80149380-0x80149580 (1 functions). split_file divides it into the game's real files.

#pragma scheduling 603
extern u8 lbl_802D5CA8[];
extern "C" void fn_80158D4C();
extern "C" void fn_80158D14();
extern "C" u32 fn_8014E8DC(u8);
#pragma dont_inline on
extern "C" s32 fn_80149380(u32 id)
{
    u8* base = lbl_802D5CA8;
    u32 index;
    s32 result = 0;
    fn_80158D4C();
    u32 i;
    for (i = 0; i < 64; ++i) {
        if (base[i * 100 + 8] && *(u32*)(base + i * 100) == id) {
            index = i;
            goto found;
        }
    }
    index = -1;
found:
    i = index;
    if (i != -1) {
        u8* state = &base[i * 100 + 8];
        if (*state == 3) {
            u8* obj = base + i * 100;
            u32 handle = fn_8014E8DC(obj[0x54]);
            *(u32*)(obj + 0x48) = handle;
            if (handle == -1) {
                fn_80158D14();
                return 0;
            }
            *(u32*)(obj + 0x1c) = 0;
            *state = 1;
        }
        if (*(u32*)(base + i * 100 + 0x60) != -1)
            result = fn_80149380(*(u32*)(base + i * 100 + 0x60));
        else
            result = 1;
    }
    fn_80158D14();
    return result;
}
#pragma dont_inline reset
