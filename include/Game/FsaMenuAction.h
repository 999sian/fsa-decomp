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

// Fields of the menu that picks the number of players, waits for their Game Boy Advances, and then offers
// to start, set handicaps or change the rules.
struct FsaPlayerLinkMenu {
    /* 0x000 */ u8 unk_000[0x08];
    /* 0x008 */ J2DPane* mScreen;
    /* 0x00C */ J2DPane* mOptionScreen;   // start, handicap and rules
    /* 0x010 */ u8 unk_010[0x64];
    /* 0x074 */ void* mHeaderPane;        // PaneState
    /* 0x078 */ FsaMenuAction* mPlayerActions[4];
    /* 0x088 */ f32 mLinkEffectPos[3];
    /* 0x094 */ u8 unk_094[0xC8];
    // Where the parts of the option screen rest, and how far each still is from there.
    /* 0x15C */ f32 mTitleX;
    /* 0x160 */ f32 mTitleY;
    /* 0x164 */ f32 mTitleOffsetY;
    /* 0x168 */ f32 mHeaderOffsetY;
    /* 0x16C */ f32 mOptionX[3];
    /* 0x178 */ f32 mOptionY[3];
    /* 0x184 */ f32 mOptionOffsetX[3];
    /* 0x190 */ f32 mPlayerCountX;
    /* 0x194 */ f32 mPlayerCountY;
    /* 0x198 */ f32 mPlayerCountOffsetX;
    /* 0x19C */ u8 unk_19C[0x10];
    /* 0x1AC */ s32 mPlayerCountChoice;   // players wanted, minus two
    /* 0x1B0 */ u8 unk_1B0[0x10];
    /* 0x1C0 */ s32 mLinkedPlayers;
    /* 0x1C4 */ s32 mState;
    /* 0x1C8 */ s32 mPreviousState;
    /* 0x1CC */ u8 unk_1CC[0x4];
    /* 0x1D0 */ s32 mBlinkFrames[4];
    /* 0x1E0 */ u8 unk_1E0[0x30];
    /* 0x210 */ s32 mPlayerLinkFrames[4]; // since the player's GBA was connected
    /* 0x220 */ u8 unk_220[0x20];
    /* 0x240 */ s16 mMoveFrames[4];
    /* 0x248 */ s16 mCycleFrame248;
    /* 0x24A */ s16 mCycleFrame24A;
    /* 0x24C */ u8 unk_24C[0x10];
    /* 0x25C */ u8 mMessagePhase;         // FsaPlayerLinkMessagePhase
    /* 0x25D */ u8 unk_25D[0xF3];
    /* 0x350 */ s32 mResult;
};

enum FsaPlayerLinkMessagePhase {
    FSA_LINK_MESSAGE_ENTERING = 0,
    FSA_LINK_MESSAGE_WAITING = 1,
    FSA_LINK_MESSAGE_LEAVING = 2,
    FSA_LINK_MESSAGE_LEAVING_MENU = 3
};

enum {
    FSA_LINK_MENU_STATE_WAIT_FOR_PLAYERS = 5,
    FSA_LINK_MENU_STATE_OPTIONS_ENTERING = 7,
    FSA_MESSAGE_HANDICAP = 0xac,
    FSA_MESSAGE_RULES = 0xf7,
    FSA_MESSAGE_START = 0x11b,
    FSA_PLAYER_COUNT_IMAGE_2 = 0xf30, // offsets of the image names in lbl_80478A60
    FSA_PLAYER_COUNT_IMAGE_3 = 0xf44,
    FSA_PLAYER_COUNT_IMAGE_4 = 0xf58,
    FSA_LINK_CYCLE_FRAMES = 100,
    FSA_LINK_INTRO_FRAME = 11,
    FSA_LINK_EFFECT_FRAME = 36,
    FSA_LINK_LOOP_START_FRAME = 100,
    FSA_LINK_LOOP_END_FRAME = 130,
    FSA_LINK_INTRO_ACTION = 0x10001,
    FSA_LINK_EFFECT_ACTION = 0x2000E,
    FSA_LINK_EFFECT_A = 0xcb,
    FSA_LINK_EFFECT_B = 0xcc,
    FSA_LINK_SOUND_CONFIRM = 0xb,
    FSA_LINK_SOUND_CANCEL = 0xc
};

enum FsaPlayerJoinPromptPhase {
    FSA_JOIN_PROMPT_ENTERING = 0,
    FSA_JOIN_PROMPT_WAITING = 1,
    FSA_JOIN_PROMPT_LEAVING = 2
};

#endif
