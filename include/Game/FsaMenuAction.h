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

// Fields of the menu that picks one to four players, waits for them to join, and then offers to start,
// set handicaps or change the rules.
struct FsaPlayerJoinMenu {
    /* 0x000 */ u8 unk_000[0x04];
    /* 0x004 */ J2DPane* mCountScreen;         // how many players
    /* 0x008 */ J2DPane* mScreen;
    /* 0x00C */ J2DPane* mOptionScreen;        // start, handicap and rules
    /* 0x010 */ u8 unk_010[0x68];
    /* 0x078 */ void* mHeaderPane;             // PaneState
    /* 0x07C */ FsaMenuAction* mPlayerActions[4];
    /* 0x08C */ f32 mJoinEffectPos[3];
    /* 0x098 */ u8 unk_098[0x58];
    // Where the parts of the player count screen rest, and how far each still is from there.
    /* 0x0F0 */ f32 mCountTitleX;
    /* 0x0F4 */ f32 mCountTitleY;
    /* 0x0F8 */ f32 mCountTitleOffsetY;
    /* 0x0FC */ f32 mCountHeaderOffsetY;
    /* 0x100 */ f32 mCountX[4];
    /* 0x110 */ f32 mCountY[4];
    /* 0x120 */ f32 mCountOffsetX[4];
    /* 0x130 */ f32 mCountData2X;              // pane Ndata02
    /* 0x134 */ f32 mCountData2Y;
    /* 0x138 */ f32 mCountData2OffsetX;
    /* 0x13C */ f32 mCountData5X;              // pane Ndata05
    /* 0x140 */ f32 mCountData5Y;
    /* 0x144 */ f32 mCountData7X;              // pane Ndata07
    /* 0x148 */ f32 mCountData7Y;
    /* 0x14C */ f32 mCountData57OffsetX;       // shared by Ndata05 and Ndata07
    /* 0x150 */ u8 unk_150[0x0C];
    // The same for the option screen.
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
    /* 0x19C */ u8 unk_19C[0x1C];
    /* 0x1B8 */ s32 mSelectedOption;
    /* 0x1BC */ s32 mRequestedPlayersMinusOne;
    /* 0x1C0 */ u8 unk_1C0[0x10];
    /* 0x1D0 */ s32 mJoinedPlayers;
    /* 0x1D4 */ s32 mState;                    // FsaPlayerJoinMenuState
    /* 0x1D8 */ s32 mPreviousState;
    /* 0x1DC */ s32 mNextState;                // entered once the screen has faded out
    /* 0x1E0 */ s32 mBlinkFrames[4];
    /* 0x1F0 */ u8 unk_1F0[0x30];
    /* 0x220 */ s32 mPlayerEntryFrames[4];
    /* 0x230 */ u8 unk_230[0x24];
    /* 0x254 */ s16 mMoveFrames[4];
    /* 0x25C */ s16 mCycleFrame25C;
    /* 0x25E */ s16 mCycleFrame25E;
    /* 0x260 */ u8 unk_260[0x0C];
    /* 0x26C */ u8 mJoinPromptPhase;
    /* 0x26D */ u8 mFadeAlpha;
    /* 0x26E */ u8 mFadePhase;                 // 0 none, 1 fading out, 2 fading in
    /* 0x26F */ u8 unk_26F[0xF1];
    /* 0x360 */ s32 mResult;
};

enum FsaPlayerJoinMenuState {
    FSA_JOIN_MENU_STATE_COUNT_ENTERING = 2,
    FSA_JOIN_MENU_STATE_OPTIONS_ENTERING = 9,
    FSA_JOIN_MENU_STATE_WAIT_FOR_PLAYERS = 5,
    FSA_JOIN_MENU_STATE_OPTIONS = 10,
    FSA_JOIN_MENU_STATE_OPTIONS_EXITING = 11,
    FSA_JOIN_MENU_STATE_DONE = 15
};

enum {
    FSA_JOIN_OPTION_COUNT = 3,
    FSA_JOIN_EXIT_BLINK_FRAMES = 5,
    FSA_JOIN_CONTEXT_PLAYER_FLAGS = 0x82,
    FSA_JOIN_CONTEXT_CONTROLLERS = 0x83,
    FSA_JOIN_CONTROLLER_BITS = 2,
    FSA_JOIN_CONTROLLER_MASK = 3,
    FSA_JOIN_CONTROLLER_GBA = 1,
    FSA_JOIN_CONTROLLER_PAD = 2,
    FSA_JOIN_MOVE_FRAMES = 10,
    FSA_JOIN_ENTRY_FRAMES = 30,
    FSA_JOIN_BLINK_FRAMES = 60,
    FSA_JOIN_SOUND_MOVE = 0x26,
    FSA_JOIN_PAD_INDEX_OFFSET = 0x23c
};

// Where fn_803EDBF0 opens the join menu; any other value starts at the player count.
enum FsaPlayerJoinMenuEntry {
    FSA_JOIN_MENU_ENTRY_COUNT = 0,
    FSA_JOIN_MENU_ENTRY_OPTIONS = 1,
    FSA_JOIN_MENU_ENTRY_OPTIONS_ENTERING = 2
};

enum {
    FSA_JOIN_MENU_RESULT_NONE = 4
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
