#ifndef NAVI_GAME_SCENE_H
#define NAVI_GAME_SCENE_H

#include "types.h"

struct NaviGameScene;
typedef void (NaviGameScene::*NaviGameSceneFunc)(void);

// The scene that runs the game itself. It is a state machine: each state has a function
// called once when it is entered and one called every frame.
struct NaviGameScene {
    /* 0x000 */ u8 unk_0x0[0x1cc];
    /* 0x1CC */ u8 unk_0x1cc[0xc70]; // object updated around the state functions
    /* 0xE3C */ u8 unk_0xe3c[0x120]; // object updated before the state functions
    /* 0xF5C */ NaviGameSceneFunc stateExecute;
    /* 0xF68 */ s32 state;
    /* 0xF6C */ s32 unk_0xf6c[4]; // cleared when the state changes
    /* 0xF7C */ u8 unk_0xf7c[0xc];
    /* 0xF88 */ s32 stateChanged; // the state's enter function hasn't been called yet
    /* 0xF8C */ s32 countdown;    // in frames; 0 when not running
    /* 0xF90 */ u8 unk_0xf90[0x30];
    /* 0xFC0 */ u32 playerNum;
    /* 0xFC4 */ u32 activePlayerNum;
    /* 0xFC8 */ u8 unk_0xfc8[0x24];
    /* 0xFEC */ u32 eventFlags; // NAVI_EVENT_FLAG_*
    /* 0xFF0 */ u8 unk_0xff0[0xa];
    /* 0xFFA */ u8 readyPlayerMask; // bit for each player whose GBA has sent NAVI_GBA_CODE_READY
    /* 0xFFB */ u8 unk_0xffb;
    /* 0xFFC */ u8 answeredPlayerMask; // the same for the code being waited for at the moment
};

// NaviGameScene::state, as far as the states are known.
#define NAVI_GAME_SCENE_STATE_READY_WAIT 6  // the players' GBAs get ready
#define NAVI_GAME_SCENE_STATE_ROUND_SETUP 7 // the GBAs and the game exchange what the players start with

// NaviGameScene::eventFlags
#define NAVI_EVENT_FLAG_READY_WAIT_OVER 0x100       // the game may go on once every player is ready
#define NAVI_EVENT_FLAG_READY_WAIT_SKIP 0x20000000 // end the wait without looking at the clock

// Codes the players' GBAs send (NaviPlayInfo::gbaCodes).
#define NAVI_GBA_CODE_READY 0x30

#endif
