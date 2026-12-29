#ifndef NAVI_D_NAVIEVENT_H
#define NAVI_D_NAVIEVENT_H

#include "types.h"

// The object that runs the game's events, as far as it is known.
struct NaviEvent {
    /* 0x0000 */ u8 unk_0x0000[0x1CC];
    /* 0x01CC */ u8 scriptPlayer[0xDA0]; // plays the timed event scripts (naviEvent_setScript); size unknown
    /* 0x0F6C */ u32 unk_0x0F6C; // cleared by most states when they start
    /* 0x0F70 */ u8 unk_0x0F70[0x14];
    /* 0x0F84 */ u32 lastActivePlayer; // the highest-numbered one, -1: none
    /* 0x0F88 */ u8 unk_0x0F88[0x38];
    /* 0x0FC0 */ u32 playerNum;
    /* 0x0FC4 */ u32 activePlayerNum;
    /* 0x0FC8 */ u8 unk_0x0FC8[0x3E];
    /* 0x1006 */ u8 unk_0x1006;
};

#endif
