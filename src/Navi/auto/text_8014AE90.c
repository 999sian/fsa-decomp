#include "types.h"
// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x8014ae90-0x8014b030 (1 functions). split_file divides it into the game's real files.
#include "types.h"

// Keeps a key in the MIDI range.
static inline s32 clampKey(s32 key)
{
    if (key < 0) {
        return 0;
    } else if (key > 0x7f) {
        return 0x7f;
    } else {
        return key;
    }
}

extern "C" u16 fn_801572A8(void);
extern "C" u32 fn_8014EBF4(u8* p);
extern "C" void fn_80156434(u32 param_1, u32 param_2, u8 param_3);
extern "C" void fn_80149C88(u8* svoice, u32* cstep);
#pragma scheduling 603
extern "C" void fn_8014AE90(u8* svoice, u32* cstep)
{
    u8 lo;
    u8 hi;
    s32 detune;
    s32 low;
    s32 high;
    s32 cents;

    if ((u8)(cstep[1] >> 8) == 0) {
        lo = cstep[0] >> 8;
        hi = cstep[0] >> 24;
        if (lo > (cstep[0] >> 24)) {
            hi ^= lo;
            lo ^= hi;
            hi ^= lo;
        }
    } else {
        low = *(u16*)(svoice + 0x12c) - (u8)(cstep[0] >> 8);
        high = *(u16*)(svoice + 0x12c) + (u8)(cstep[0] >> 24);
        lo = clampKey(low);
        hi = clampKey(high);
    }

    if ((u8)cstep[1] != 0) {
        detune = fn_801572A8() % 201 - 100;
    } else {
        detune = (u8)(cstep[0] >> 16);
    }

    cstep[0] = ((u8)detune << 16) | 0x19 | ((lo + fn_801572A8() % (hi - lo + 1)) << 8);
    cstep[1] = 0;

    *(u16*)(svoice + 0x12c) = (cstep[0] >> 8) & 0x7f;
    cents = (s8)(cstep[0] >> 16);
    *(s8*)(svoice + 0x12e) = cents;
    if (fn_8014EBF4(svoice) != 0) {
        fn_80156434(svoice[0x121], svoice[0x122], *(u16*)(svoice + 0x12c));
    }

    cstep[0] = 4;
    fn_80149C88(svoice, cstep);
}
#pragma scheduling reset
