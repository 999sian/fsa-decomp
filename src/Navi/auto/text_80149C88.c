#include "types.h"
// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x80149c88-0x80149f90 (1 functions). split_file divides it into the game's real files.

extern "C" void fn_8014D134(void*);
extern "C" void fn_8014D3BC(void*, int);
extern "C" u16 fn_801572A8();
extern "C" void fn_801573CC(u32*);
extern "C" void fn_801573DC(u32*, void*);
extern "C" u32 fn_8015766C(u8);
extern u64 lbl_802FF458;
#pragma opt_dead_assignments off
extern "C" int fn_80149C88(void* ptr, u32* cmd) {
    u8* p = (u8*)ptr;
    u32 delay = cmd[1] >> 16;
    if (delay) {
        if ((cmd[0] >> 8) & 1) {
            if (*(u64*)(p+0x114) & 8ULL) {
                if (!(*(u64*)(p+0x114) & (1ULL<<40))) return 0;
                *(u64*)(p+0x114) |= 1ULL<<42;
            }
            *(u64*)(p+0x114) |= 4;
        } else {
            *(u64*)(p+0x114) &= ~4ULL;
        }
        if ((cmd[0] >> 24) & 1) {
            if (!(*(u64*)(p+0x114) & 32ULL) && !fn_8015766C((u8)*(u32*)(p+0xf4))) return 0;
            *(u64*)(p+0x114) |= 0x40000;
        } else {
            *(u64*)(p+0x114) &= ~0x40000ULL;
        }
        if ((cmd[0] >> 16) & 1) delay = fn_801572A8() % delay;
        if (delay != 0xffff) {
            u32 absolute = (u8)((cmd[1] >> 8) & 1) != 0;
            if (absolute) fn_801573CC(&delay);
            else fn_801573DC(&delay, p);
            if (absolute) {
                if (cmd[1]&1) *(u64*)(p+0x98) = *(u64*)(p+0x90) + (s64)(u32)delay;
                else *(u64*)(p+0x98) = lbl_802FF458 + (s64)(u32)delay;
            } else if (cmd[1]&1) {
                *(u64*)(p+0x98) = delay;
            } else {
                *(u64*)(p+0x98) = *(u64*)(p+0xa0) + (s64)(u32)delay;
            }
            if (*(u64*)(p+0x98) <= lbl_802FF458) {
                *(u64*)(p+0xa0) = *(u64*)(p+0x98);
                *(u64*)(p+0x98) = 0;
            }
        } else {
            *(u64*)(p+0x98) = -1;
        }
        if (*(u64*)(p+0x98)) {
            if (*(u64*)(p+0x98) != -1ULL) fn_8014D134(p);
            fn_8014D3BC(p, 1);
            return 1;
        }
    }
    return 0;
}
#pragma opt_dead_assignments reset
