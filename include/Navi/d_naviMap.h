#ifndef NAVI_D_NAVIMAP_H
#define NAVI_D_NAVIMAP_H

#include "types.h"
#include "Navi/d_pon.h" // J2DPane

// What the symbols that still have placeholder names are:
//   fn_8009E640    runs the map's side of the current rule for one frame
//   fn_8009E6F0    runs the state function of rules 0 and 1
//   fn_8009EBA0    the same for rules 2 and 3, which only show the area the next target is in
//   fn_8009F01C    the same for rule 4
//   fn_8009F440    the same for rule 5
//   g_naviRuleFlags   flags of the map's current rule (NAVI_RULE_FLAG_...)
//   lbl_802FEDE4   which rule it is: 0-5, 6 for none

// Set in g_naviRuleFlags to have the map put away what the rule shows.
#define NAVI_RULE_FLAG_END 2

// NaviMap::state, the values all rules share.
#define NAVI_MAP_STATE_BEGIN 0
#define NAVI_MAP_STATE_END 2 // puts everything back, then returns to NAVI_MAP_STATE_BEGIN

// The next targets to collect are kept in a ring: target n is in slot n % NAVI_TARGET_NUM.
#define NAVI_TARGET_NUM 10
// How many of them the map shows at once when the order is given.
#define NAVI_TARGET_SHOWN_NUM 5

// NaviTarget::flags
#define NAVI_TARGET_FLAG_VISIBLE 1 // shown on the map
#define NAVI_TARGET_FLAG_MOVED 2   // nextX and nextY are to be taken over

struct NaviTarget {
    /* 0x0 */ s16 x; // on the map
    /* 0x2 */ s16 y;
    /* 0x4 */ s16 nextX; // in the world
    /* 0x6 */ s16 nextY;
    /* 0x8 */ u16 flags;
    /* 0xA */ u8 number; // in the order of the whole game
    /* 0xB */ u8 unk_0xB;
}; // size 0xC

#define NAVI_NAVIGATOR_NUM 4

// NaviNavigatorAnim::flags
#define NAVI_NAVIGATOR_ANIM_FLAG_LOCKED 2 // anim can't be changed
#define NAVI_NAVIGATOR_ANIM_FLAG_8 8 // cleared when a voice line picks a new anim

// Rows of lbl_8022797C (4 columns, one for each navigator), which has the bit in NaviNavigatorAnim::flags for each navigator: the same
// flag isn't the same bit for all of them.
enum NaviNavigatorAnimFlagKind {
    NAVI_NAVIGATOR_ANIM_FLAG_KIND_LOCKED = 0, // NAVI_NAVIGATOR_ANIM_FLAG_LOCKED
    NAVI_NAVIGATOR_ANIM_FLAG_KIND_8 = 1,      // NAVI_NAVIGATOR_ANIM_FLAG_8
    NAVI_NAVIGATOR_ANIM_FLAG_KIND_2 = 2,      // 0x40 for navigators 0 and 2, 0x80 for 1 and 3
    NAVI_NAVIGATOR_ANIM_FLAG_KIND_3 = 3,      // 0x10
};

// What one of the navigators is doing, chosen to go with the voice line. Probably an animation or expression.
struct NaviNavigatorAnim {
    /* 0x0 */ s32 anim;
    /* 0x4 */ s32 unk_0x4;
    /* 0x8 */ u32 flags;
}; // size 0xC

// The state of the round being played, as far as it is known.
struct NaviPlayInfo {
    /* 0x000 */ u8 unk_0x000[0x40];
    /* 0x040 */ u32 unk_0x040; // flags
    /* 0x044 */ s32 unk_0x044; // a mode; the map's effects only run in mode 0xC
    /* 0x048 */ u8 unk_0x048[0x10];
    /* 0x058 */ s32 time; // the clock the minigames' steps are timed with, probably in milliseconds
    /* 0x05C */ u8 unk_0x05C[0x14];
    /* 0x070 */ u32 cpuLevel; // of the CPU player
    /* 0x074 */ u8 unk_0x074[0x70];
    /* 0x0E4 */ u16 gbaCodes[4]; // the last code each player's GBA has sent
    /* 0x0EC */ u8 connectedPlayerMask; // a bit for each player whose GBA is connected
    /* 0x0ED */ u8 unk_0x0ED;
    /* 0x0EE */ u8 cpuPlayerMask; // a bit for each player the game plays itself, 0 for none
    /* 0x0EF */ u8 unk_0x0EF[9];
    /* 0x0F8 */ u32 unk_0x0F8; // flags
    /* 0x0FC */ u8 unk_0x0FC[4];
    /* 0x100 */ u32 unk_0x100;
    /* 0x104 */ u8 unk_0x104[0x28];
    /* 0x12C */ s32 unk_0x12C; // set by Tetra 56 Pon
    /* 0x130 */ u8 unk_0x130[0x1A4];
    /* 0x2D4 */ NaviTarget targets[NAVI_TARGET_NUM];
    /* 0x34C */ u8 unk_0x34C[0xA4];
    /* 0x3F0 */ s32 collectedNum; // targets collected so far, by all players
    /* 0x3F4 */ u8 unk_0x3F4[0x2C];
    /* 0x420 */ u32 navigator; // 0-3: who speaks; picks the column of the voice tables
    /* 0x424 */ u8 unk_0x424[0x18];
    /* 0x43C */ NaviNavigatorAnim navigatorAnims[NAVI_NAVIGATOR_NUM];
};

// The map screen, as far as it is known.
struct NaviMap {
    /* 0x000 */ u8 unk_0x000[0x2D0];
    /* 0x2D0 */ J2DPane* pulsePane; // grows and shrinks while the timer is stopped
    /* 0x2D4 */ u8 unk_0x2D4[0x378];
    /* 0x64C */ J2DPane* targetPanes[NAVI_TARGET_NUM]; // one for each slot of the ring
    /* 0x674 */ u8 unk_0x674[0x128];
    /* 0x79C */ u8 firstTarget; // slot of the next target
    /* 0x79D */ u8 unk_0x79D[0x11];
    /* 0x7AE */ u16 timer; // frames left
    /* 0x7B0 */ u8 unk_0x7B0[2];
    /* 0x7B2 */ u8 timerRunning;
    /* 0x7B3 */ u8 unk_0x7B3;
    /* 0x7B4 */ u8 pulseFrames; // left until pulsePane turns around
    /* 0x7B5 */ u8 pulseReversed; // which way pulsePane's scale is going
    /* 0x7B6 */ u8 unk_0x7B6[4];
    /* 0x7BA */ u8 targetPulseFrames; // the same two for the next target's pane
    /* 0x7BB */ u8 targetPulseReversed;
    /* 0x7BC */ u8 targetPulsing; // the next target's pane grows and shrinks
    /* 0x7BD */ u8 unk_0x7BD[0x43];
    /* 0x800 */ u8 state; // index of the rule's state function to run
    /* 0x801 */ u8 unk_0x801[7];
    /* 0x808 */ f32 targetAngles[NAVI_TARGET_NUM]; // by place in the order, not by slot
    /* 0x830 */ f32 targetAngleSteps[NAVI_TARGET_NUM]; // added each frame
};

#endif
