#ifndef GAME_FSAMENUACTION_H
#define GAME_FSAMENUACTION_H
#include "types.h"
struct FsaMenuActionBase { u32 unk_0[2]; };
struct FsaMenuAction : FsaMenuActionBase {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void setAction(u32*);
};
struct J2DPane;

// Fields accessed by the player join prompt.
struct FsaPlayerJoinMenu {
    u8 unk_000[0x08];
    J2DPane* mScreen;
    u8 unk_00C[0x70];
    FsaMenuAction* mPlayerActions[4];
    f32 mJoinEffectPos[3];
    u8 unk_098[0x124];
    s32 mRequestedPlayersMinusOne;
    u8 unk_1C0[0x10];
    s32 mJoinedPlayers;
    s32 mState;
    s32 mPreviousState;
    u8 unk_1DC[0x44];
    s32 mPlayerEntryFrames[4];
    u8 unk_230[0x2C];
    s16 mCycleFrame25C;
    s16 mCycleFrame25E;
    u8 unk_260[0x0C];
    u8 mJoinPromptPhase;
};

enum FsaPlayerJoinPromptPhase {
    FSA_JOIN_PROMPT_ENTERING = 0,
    FSA_JOIN_PROMPT_WAITING = 1,
    FSA_JOIN_PROMPT_LEAVING = 2
};

#endif
