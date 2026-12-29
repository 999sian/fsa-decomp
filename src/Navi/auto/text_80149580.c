#include "types.h"
// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x80149580-0x801497b0 (1 functions). split_file divides it into the game's real files.

#pragma scheduling 603
extern u8 lbl_802D5CA8[];
extern "C" void fn_80158D4C();
extern "C" void fn_80158D14();
extern "C" u32 fn_8014810C(u32);
extern "C" void fn_8014E9C4(u32);
#pragma scheduling 603
#pragma dont_inline on
extern "C" void fn_80149580(u32 id)
{
    u8* base = lbl_802D5CA8;
    u32 index;
    u8* states = base + 8;
    u8* links = base + 0x60;
    fn_80158D4C();
    u32 i;
    u8* p = base;
    for (i = 0; i < 64; ++i, p += 100) {
        if (p[8] && id == *(u32*)p) {
            index = i;
            goto found;
        }
    }
    index = -1;
found:
    i = index;
    if (i != -1) {
        u8* state = states + i * 100;
        if (*state == 1 || *state == 2) {
            fn_8014E9C4(*(u32*)(base + i * 100 + 0x48));
            *state = 3;
        }
        u32 next = *(u32*)(links + i * 100);
        if (next != -1) {
            fn_80158D4C();
            u32 j = fn_8014810C(next);
            if (j != -1) {
                u8* child = states + j * 100;
                if (*child == 1 || *child == 2) {
                    fn_8014E9C4(*(u32*)(base + j * 100 + 0x48));
                    *child = 3;
                }
                u32 link = *(u32*)(links + j * 100);
                if (link != -1) {
                    fn_80149580(link);
                }
            }
            fn_80158D14();
        }
    }
    fn_80158D14();
}
