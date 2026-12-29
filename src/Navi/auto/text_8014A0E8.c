#include "types.h"
// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x8014a0e8-0x8014a280 (1 functions). split_file divides it into the game's real files.

extern u8* lbl_802FF3E0;
extern "C" u32 fn_8014D4B8(u16, u8, u8, u16, u8, u8, u8, u8, u8, u8, u16, u8, u32, u8, u8, int);
extern "C" void fn_8014654C(u8*, u8*);
extern "C" void fn_8014A0E8(u8* self, u32* cmd) {
    int key = self[0x12f] + (s8)(u8)(cmd[0] >> 8);
    int note;
    if (key < 0) {
        note = 0;
    } else if (key > 127) {
        note = 127;
    } else {
        note = key;
    }
    if (self[0x11d]) {
        note |= 0x80;
    }
    self[0x11c] = 1;
    u32 data = cmd[1];
    u32 id = fn_8014D4B8(cmd[0] >> 16, data >> 16, data >> 24, *(u16*)(self + 0x100),
                         note, *(u32*)(self + 0x154) >> 16, *(u32*)(self + 0x170) >> 16,
                         self[0x121], self[0x122], self[0x123], data, self[0x120], 0,
                         self[0x11e], self[0x11f], !self[0x193]);
    self[0x11c] = 0;
    if (id != 0xffffffff) {
        u8 index = id;
        *(u32*)(self + 0x108) = (*(u32**)((((u8 (*)[0x404])lbl_802FF3E0)[index]) + 0xf8))[2];
        *(u32*)((((u8 (*)[0x404])lbl_802FF3E0)[index]) + 0xf0) = *(u32*)(self + 0xf4);
        if (*(u32*)(self + 0xec) != 0xffffffff) {
            *(u32*)((((u8 (*)[0x404])lbl_802FF3E0)[index]) + 0xec) = *(u32*)(self + 0xec);
            *(u32*)(((u8 (*)[0x404])lbl_802FF3E0)[(u8)*(u32*)(self + 0xec)] + 0xf0) = id;
        }
        *(u32*)(self + 0xec) = id;
        if (self[0x11d]) {
            fn_8014654C(((u8 (*)[0x404])lbl_802FF3E0)[index], self);
        }
    } else {
        *(u32*)(self + 0x108) = -1;
    }
}
