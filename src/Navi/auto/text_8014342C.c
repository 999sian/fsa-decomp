#include "dolphin/types.h"
// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x8014342c-0x801436a0 (1 functions). split_file divides it into the game's real files.

extern "C" void fn_801419D4(u8);
extern "C" void fn_80142ACC(u8*, u8*);
extern "C" u8* fn_80142B40(u8*, u8, u32*);
extern "C" void fn_80143368(u8);
extern "C" f32 fn_801E17C8(f32);
extern "C" f32 fn_801E1714(f32);
extern "C" f32 fn_801EA204(f32);
extern "C" u8* lbl_802FF390;
extern "C" f32 lbl_803018C8, lbl_803018CC, lbl_803018D0;
#pragma fp_contract off
extern "C" int fn_8014342C(u8 id, u32 rate) {
    u32 offset = id * 0x38;
    u8* p;
    p = lbl_802FF390 + (offset + 0x14e8);
    const f32 scale = lbl_803018C8, factor = lbl_803018CC, unit = lbl_803018D0;
    u32 pending = 0;
    u8* node;
    while (((node = *(u8**)(p + 0x1c)) ? *(u32*)(node + 8) : 0) <= *(u32*)(p + (0x24 + p[0x30] * 8))) {
        if (node) {
            *(u8**)(p + 0x1c) = *(u8**)node;
            if (*(u8**)(p + 0x1c))
                *(u32*)(*(u8**)(p + 0x1c) + 4) = 0;
        }
        if (!node) {
            if (!pending)
                return 0;
            pending = 0;
            p[0x30] ^= 1;
            *(u32*)(p + (0x24 + p[0x30] * 8)) = ((u32*)(*(u8**)(lbl_802FF390 + 0x118) + 0x14))[id];
            *(u32*)(p + (0x20 + p[0x30] * 8)) = *(u32*)(p + (0x20 + (p[0x30] ^ 1) * 8));
            u8* base = lbl_802FF390 + id * 0x38;
            if (*(u32*)(base + 0x14e8)) {
                *(u32*)(base + 0x14ec) = *(u32*)(base + 0x14e8);
                fn_801419D4(id);
                u8* q = lbl_802FF390 + (offset + 0x14e8);
                f32 value = scale * ((f32)*(u32*)(q + 8) * rate) * (factor * *(u16*)(q + 0x32));
                f32 x = unit * value;
                if (!(__fabs(unit) > __fabs(x)))
                    x -= unit * fn_801E1714(fn_801E17C8(x / unit));
                *(u32*)(q + (0xc + q[0x30] * 8)) = (u32)x;
                *(int*)(q + (0x10 + q[0x30] * 8)) = (int)fn_801EA204(value);
            }
            ++*(u16*)(p + 0x34);
            fn_80143368(id);
        } else {
            u8* next = fn_80142B40(node, id, &pending);
            if (next)
                fn_80142ACC(p, next);
        }
    }
    return 1;
}
