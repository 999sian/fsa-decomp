#ifndef NAVI_F_AP_GAME_H
#define NAVI_F_AP_GAME_H

#include "types.h"
#include "dolphin/gx/GXStruct.h"

// The game's top-level framework (The Wind Waker's f_ap/f_ap_game.cpp).

// "Game System" in the host IO (HIO) tool: display settings the developers could change
// while the game runs.
struct fapGm_HIO_c {
    /* 0x00 */ void* vtable;
    /* 0x04 */ s8 childNo; // slot in mDoHIO_root
    /* 0x05 */ u8 unk_0x05;
    /* 0x06 */ u8 unk_0x06;
    /* 0x07 */ u8 unk_0x07; // on in development mode only
    /* 0x08 */ u8 unk_0x08;
    /* 0x09 */ u8 unk_0x09;
    /* 0x0A */ u8 unk_0x0A;
    /* 0x0B */ u8 unk_0x0B;
    /* 0x0C */ f32 unk_0x0C;
    /* 0x10 */ u8 unk_0x10;
    /* 0x11 */ u8 unk_0x11;
    /* 0x12 */ u8 vFilter[7]; // vertical filter weights, 64 in total as GXSetCopyFilter expects
    /* 0x19 */ s8 unk_0x19;
    /* 0x1A */ u8 unk_0x1A;
    /* 0x1B */ u8 unk_0x1B;
    /* 0x1C */ u8 unk_0x1C;
    /* 0x1D */ u8 unk_0x1D[3];
    /* 0x20 */ GXColor unk_0x20;
    /* 0x24 */ f32 unk_0x24;
    /* 0x28 */ f32 unk_0x28;
    /* 0x2C */ u16 width;
    /* 0x2E */ u16 height;
    /* 0x30 */ u8 unk_0x30;
    /* 0x31 */ u8 unk_0x31[0xB];
    /* 0x3C */ GXColor unk_0x3C;
    /* 0x40 */ GXColor unk_0x40;
    /* 0x44 */ GXColor unk_0x44;
    /* 0x48 */ GXColor unk_0x48;
    /* 0x4C */ u16 unk_0x4C;
    /* 0x4E */ u16 unk_0x4E;
    /* 0x50 */ u16 unk_0x50;
    /* 0x52 */ u16 unk_0x52;
    /* 0x54 */ u16 unk_0x54;
    /* 0x56 */ u8 unk_0x56;
};

#endif
