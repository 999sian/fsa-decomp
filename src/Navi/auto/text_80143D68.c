#include "dolphin/types.h"
// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x80143d68-0x8014408c (4 functions). split_file divides it into the game's real files.

extern "C" u32 lbl_802D46C0[][16];
extern "C" u8 lbl_802C6E80[];
extern "C" u8* lbl_802FF394;
extern "C" u8* lbl_802FF3A4;
extern "C" u32 lbl_802FF3AC, lbl_802FF3A8, lbl_802FF3A0;
extern "C" void fn_80143D68() {
    lbl_802FF3AC = 0;
    lbl_802FF3A8 = 0;
    u8* base = lbl_802C6E80;
    u32 i;
    u16* table = (u16*)(lbl_802C6E80 + 0xd740);
    u8* p = base + 0x1400;
    for (i = 0; i < 8; ++i, p += 0x1868) {
        if (i == 0) {
            lbl_802FF3A4 = p;
            *(u8**)(p + 4) = 0;
        } else {
            *(u8**)(p - 0x1868) = p;
            *(u8**)(p + 4) = base + (i - 1) * 0x1868 + 0x1400;
        }
        p[9] = i;
        p[8] = 0;
        for (int j = 0; j < 16; ++j)
            table[j] = 0xffff;
        table += 16;
    }
    *(u8**)(base + (i - 1) * 0x1868 + 0x1400) = 0;
    u8* prev = 0;
    lbl_802FF394 = lbl_802C6E80;
    u8* item = base;
    for (i = 0; i != 256; ++i, item += 0x14) {
        *(u8**)(item + 4) = prev;
        if (prev)
            *(u8**)prev = item;
        prev = item;
    }
    *(u8**)prev = 0;
    lbl_802FF3A0 = 0;
}

extern "C" void fn_80143F98(u32 t, u8 a, u8 b) {
    if (a == 0xff) {
        a = 8;
    }
    lbl_802D46C0[a][b] = (t * 8 * 0x600) / 240;
}

extern "C" u32 fn_80143FE0(u8* p) {
    u32 a = p[0x122];
    if (a == 0xff) {
        a = 8;
    }
    return *(u32*)((u32)lbl_802D46C0 + a * 0x40 + p[0x123] * 4);
}

extern "C" void fn_80144014(u8* p) {
    u64 flags = *(u64*)(p + 0x114);
    if (flags & 0x20000) {
        return;
    }
    if (p[0x131] == 1) {
        if (!(flags & 0x1000)) {
            *(u32*)(p + 0x13c) = 0;
        } else {
            *(u32*)(p + 0x13c) = *(u32*)(p + 0x134);
        }
    } else {
        *(u32*)(p + 0x13c) = *(u32*)(p + 0x134);
    }
    *(u32*)(p + 0x138) = p[0x130] << 16;
}
#include "dolphin/types.h"

extern "C" u32 lbl_802D46C0[][16];
