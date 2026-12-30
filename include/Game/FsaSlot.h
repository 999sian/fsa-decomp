#pragma once

#include "types.h"
#include <dolphin/gx.h>

enum { FSA_SLOT_TEXTURED_PASS = 2 };

struct FsaSlotEntry { void* actor; u8 kind; s32 id; };
struct FsaSlot {
    FsaSlot();
    void clear() {
        for (int i = 0; i < 8; i++) {
            entries[i].actor = NULL;
            entries[i].kind = 0;
            entries[i].id = -1;
        }
        count = 0;
        for (int i = 0; i < 4; i++) {
            ipotHandles[i] = -1;
        }
        ipotCount = 0;
    }

    FsaSlotEntry entries[8];
    s32 count;
    s32 ipotHandles[4];
    s32 ipotCount;
};
struct FsaSlotManager {
    /* 0x000 */ FsaSlot slots[2];
    /* 0x0F0 */ u8 current;
    /* 0x0F4 */ GXTexObj texObjs[3];
    /* 0x154 */ GXTlutObj tlutObjs[3];
    /* 0x178 */ f32 widths[3];
};
