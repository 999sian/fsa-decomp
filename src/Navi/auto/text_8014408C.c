#include "types.h"
// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x8014408c-0x80144308 (1 functions). split_file divides it into the game's real files.

#pragma scheduling 603
extern u8 lbl_802D4A80[];
extern u8* lbl_802FF3E0;
extern "C" void fn_8014D95C(u8*);
extern "C" u32 fn_8014DCC4(u8*, u32);
extern "C" void fn_8014EC70(u8*);
extern "C" void fn_80156434(u8, u8, u8);
extern "C" u32 fn_8015766C(u32);
#pragma scheduling 603
extern "C" u32 fn_8014408C(u8 key, u8 channel, u8 set, u32 arg, u32* status)
{
    u32 busy = 0;
    u8* last;
    u8* p = lbl_802FF3E0;
    s32 prev;
    u32 result = -1;
    for (u32 i = 0; i < lbl_802D4A80[0x210]; ++i, p += 0x404) {
        if (*(u32*)(p + 0xf4) != -1 && p[0x121] == channel && p[0x122] == set) {
            u64& flags = *(u64*)(p + 0x114);
            if (flags & 2) busy = 1;
            if ((flags & 16) && (flags & 0x10000000008ULL) != 8 && fn_8015766C(i)) {
                if (result == -1 && (0x20002 & flags) == 0x20002) {
                    *status = 1;
                    return -1;
                }
                last = p;
                u16& pitch = *(u16*)(p + 0x12c);
                *(s32*)(p + 0x138) = (pitch << 16) + (((s8)p[0x12e] << 16) / 100);
                p[0x130] = pitch;
                pitch = key + ((u8)pitch - p[0x12f]);
                p[0x12f] = key;
                p[0x12e] = 0;
                *(u32*)(p + 0x13c) = 0;
                flags |= 0x20000;
                fn_8014D95C(lbl_802FF3E0 + i * 0x404);
                if (result == -1) {
                    *(u32*)(p + 0xec) = -1;
                    *(u32*)(p + 0xf0) = -1;
                    result = fn_8014DCC4(lbl_802FF3E0 + i * 0x404, arg);
                    prev = *(u32*)(p + 0xf4);
                } else {
                    *(u32*)(lbl_802FF3E0 + (u8)prev * 0x404 + 0xec) = *(u32*)(p + 0xf4);
                    *(u32*)(p + 0xf0) = prev;
                    prev = *(u32*)(p + 0xf4);
                    fn_8014DCC4(lbl_802FF3E0 + i * 0x404, 0);
                }
            }
        }
    }
    if (result != -1) {
        fn_8014EC70(last);
        fn_80156434(last[0x121], last[0x122], *(u16*)(last + 0x12c));
        *status = 0;
    } else {
        *status = busy;
    }
    return result;
}
