#ifndef NAVI_D_A_NPC_YW_H
#define NAVI_D_A_NPC_YW_H

#include "types.h"
#include "Navi/d_npc.h" // NaviMcaMorf

// Value of NaviNpcYwMotionStep::repeatCount: keep playing this animation, the motion ends here.
#define NAVI_NPC_YW_REPEAT_FOREVER -1

// One animation of a motion. A motion is an array of these.
struct NaviNpcYwMotionStep {
    /* 0x0 */ s32 anmNo;
    /* 0x4 */ s32 repeatCount; // how many more times to play it before the next step
}; // size 0x8

// The NPC whose files are in the archive "yw".
struct NaviNpcYw : NaviActor {
    /* 0x244 */ u8 unk_0x244[0x114];
    /* 0x358 */ NaviMcaMorf* anm;
    /* 0x35C */ u8 unk_0x35C[0x7c];
    /* 0x3D8 */ s32 anmNo;
    /* 0x3DC */ s32 motionNo;         // index in the table of motions
    /* 0x3E0 */ s32 motionStep;       // index in the motion's steps
    /* 0x3E4 */ s32 motionRepeatCount; // times left to play the step's animation
    /* 0x3E8 */ u8 unk_0x3E8[0x5d];
    /* 0x445 */ s8 anmEnd;            // the animation ended or looped; cleared when one starts
    /* 0x446 */ u8 unk_0x446[2];
};

#endif
