#ifndef GAME_ACTORDRAWREC_H
#define GAME_ACTORDRAWREC_H
#include "types.h"
enum { ACTOR_HIT_FLASH_FRAMES = 25, ACTOR_TV_ROOM_COUNT = 8 };
enum { BAKUDAN_TEXTURE_BASE = 0, ATARI_TEXTURE_BASE = 4 }; // right, left, down, up in each set

struct UnkDrawRec {
    /* 0x00 */ u8  field_00[0x10];
    /* 0x10 */ u8  field_10;
    /* 0x11 */ u8  field_11;
    /* 0x12 */ u8  field_12;
    /* 0x13 */ u8  field_13;
    /* 0x14 */ u8  field_14;
    /* 0x15 */ u8  field_15;
    /* 0x16 */ u8  field_16;
    /* 0x17 */ u8  field_17;
    /* 0x18 */ u32 field_18;
    /* 0x1C */ u8  field_1C;
    /* 0x1D */ u8  field_1D;
    /* 0x1E */ u8  field_1E;
    /* 0x1F */ u8  field_1F;
    /* 0x20 */ u8  field_20;
    /* 0x21 */ u8  field_21;
    /* 0x22 */ u8  field_22;
    /* 0x23 */ u8  field_23;
    /* 0x24 */ u8  field_24;
    /* 0x25 */ u8  field_25;
    /* 0x26 */ u8  field_26;
    /* 0x28 */ u32 field_28;
    /* 0x2C */ u8  field_2C;
    /* 0x2D */ u8  field_2D;
    /* 0x2E */ u8  field_2E;
    /* 0x30 */ s32 field_30;
    /* 0x34 */ u32 field_34;
    /* 0x38 */ u32 field_38;
};
#endif
