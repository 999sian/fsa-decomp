#ifndef NAVI_D_TETRA56PON_H
#define NAVI_D_TETRA56PON_H

#include "types.h"

#define NAVI_TETRA56PON_PLAYER_NUM 4

// "Tetra 56 Pon" (the name is in the game's debug messages): the players press a button on cue, and
// pressing it too early counts as a "flying". Its owner keeps this state at 0x244.
struct NaviTetra56Pon {
    /* 0x00 */ s32 nextTime; // when the current step is over, on the clock of the play info
    /* 0x04 */ u8 unk_0x04[4];
    /* 0x08 */ u32 flags;
    /* 0x0C */ u8 unk_0x0C;
    /* 0x0D */ u8 unk_0x0D;
    /* 0x0E */ u8 unk_0x0E; // 1 when there is only one player
    /* 0x0F */ u8 unk_0x0F[0x19];
    /* 0x28 */ s32 answerTimes[NAVI_TETRA56PON_PLAYER_NUM]; // taken for the last correct answer, at most 9999
    /* 0x38 */ u32 unk_0x38[NAVI_TETRA56PON_PLAYER_NUM];
    /* 0x48 */ s32 correctNums[NAVI_TETRA56PON_PLAYER_NUM];
    /* 0x58 */ s32 flyingNums[NAVI_TETRA56PON_PLAYER_NUM];
    /* 0x68 */ u8 unk_0x68[0x10];
    /* 0x78 */ u32 unk_0x78[NAVI_TETRA56PON_PLAYER_NUM];
    /* 0x88 */ s32 answerRanks[NAVI_TETRA56PON_PLAYER_NUM]; // who was first to answer correctly
    /* 0x98 */ s32 nextAnswerRank;
    /* 0x9C */ u8 unk_0x9C[0x10];
    /* 0xAC */ s32 cpuNextTime; // when the CPU player may press again
    /* 0xB0 */ s32 unk_0xB0;
    /* 0xB4 */ u16 cpuDelay; // by the CPU player's level
    /* 0xB6 */ u16 cpuFlags; // what the CPU player is about to do
    /* 0xB8 */ u8 inputWaits[NAVI_TETRA56PON_PLAYER_NUM]; // frames in which a player's buttons are ignored
    /* 0xBC */ u8 unk_0xBC[2];
    /* 0xBE */ u8 phase; // 1: pressing is a flying, 2: pressing is an answer
    /* 0xBF */ u8 unk_0xBF; // which of the two buttons is the right one
    /* 0xC0 */ u8 pressedMask; // a bit for each player who has pressed
    /* 0xC1 */ u8 pressResults[NAVI_TETRA56PON_PLAYER_NUM]; // 1: correct, 2: wrong, 3: flying
};

// Indexed by the CPU player's level: 600 down to 60, probably milliseconds.
extern u16 lbl_802272D4[];

#endif
