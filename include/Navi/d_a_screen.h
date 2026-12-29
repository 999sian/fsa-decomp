#ifndef NAVI_D_A_SCREEN_H
#define NAVI_D_A_SCREEN_H

#include "types.h"
#include "Navi/f_op_actor.h"

// What the symbols that still have placeholder names are:
//   fn_8008CBE4    state: turns the screen by half a turn, and back once the rule is over
//   fn_8008CE70    state: lowers a value of the actor's HIO every frame, then calls fn_80017FCC
//   lbl_80284BCC   NaviScreenStateFunc of fn_8008CE70
//   lbl_80284BD8   NaviScreenStateFunc of fn_8008CBE4
//   g_naviRuleFlags   flags of the map's current rule (NAVI_RULE_FLAG_ACTIVE)
//   lbl_802FEDE4   which rule it is: 0-5, 6 for none
//   lbl_802FF1E0   the angles the screen is turned by (s16[3])

// Values of NaviScreen::step: how far the current state function is. Any other value means it is running.
enum NaviScreenStep {
    NAVI_SCREEN_STEP_LEAVE = -1, // last call, before another state function takes over
    NAVI_SCREEN_STEP_ENTER       // first call
};

// Set in g_naviRuleFlags while a rule is in effect.
#define NAVI_RULE_FLAG_ACTIVE 1

// Value of lbl_802FEDE4 for the rule that turns the screen.
#define NAVI_RULE_TURN_SCREEN 1

// From this mode of the round on (NaviPlayInfo::unk_0x044), the screen isn't needed any more.
#define NAVI_SCREEN_END_MODE 0xe

// A pointer to a state function, as the compiler lays out pointers to member functions.
struct NaviScreenStateFunc {
    /* 0x0 */ u32 thisDelta;
    /* 0x4 */ u32 vtableOffset; // -1: not virtual
    /* 0x8 */ u32 func;
};

// The screen of d_a_screen.cpp (resource "studio"). It is a state machine run by a single state function.
struct NaviScreen : NaviActor {
    /* 0x244 */ u8 unk_0x244[8];
    /* 0x24C */ void* model;
    /* 0x250 */ Vec jointPos[9];
    /* 0x2BC */ s32 jointNo[9];
    /* 0x2E0 */ s8 step; // NaviScreenStep
    /* 0x2E1 */ u8 unk_0x2E1[3];
    /* 0x2E4 */ NaviScreenStateFunc stateFunc;
    /* 0x2F0 */ NaviScreenStateFunc unk_0x2F0;
    /* 0x2FC */ s32 stateWork[4]; // for the state functions; cleared when the state changes
    /* 0x30C */ f32 stateWorkF[2];
};

#endif
