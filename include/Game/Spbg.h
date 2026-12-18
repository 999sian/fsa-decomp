#ifndef GAME_SPBG_H
#define GAME_SPBG_H

#include "Game/Actor.h"

// 'SPBG': a part of the castle in the background that opens when its switch is turned on.
enum SpbgKind {
    SPBG_GATE = 0,  // osiro_mon.bmd
    SPBG_DOOR = 1,  // osiro_tobira.bmd
    SPBG_WINDOW = 2 // osiro_mado.bmd, closes again when its switch is turned off
};

enum SpbgState {
    SPBG_CLOSED = 0,
    SPBG_OPENING = 1 // and open
};

enum SpbgMotion {
    SPBG_MOTION_CLOSING = -1,
    SPBG_MOTION_NONE = 0,
    SPBG_MOTION_OPENING = 1
};

enum {
    SPBG_GATE_FRAMES = 120,
    SPBG_DOOR_FRAMES = 30,
    SPBG_WINDOW_FRAMES = 120,
    SPBG_WINDOW_CHIME_FRAME = 60,
    SPBG_WINDOW_CLOSE_SPEED = 4,

    SPBG_SOUND_GATE_OPEN = 0x30043,
    SPBG_SOUND_DOOR_OPEN = 0x30044,
    SPBG_SOUND_WINDOW_OPEN = 0x30045,
    SPBG_SOUND_WINDOW_CLOSE = 0x30046,
    SPBG_SOUND_CHIME = 3
};

struct Spbg : Actor {
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 mKind;
    /* 0x238 */ s32 mOpenedFlag; // room flag set once it is open
    /* 0x23C */ s32 mHiddenFlag; // the door isn't drawn while this room flag is set
    /* 0x240 */ s32 mOpenFrames;
    /* 0x244 */ s32 mMotion;
    /* 0x248 */ u8 mChimePlayed;
};

// A model the scene draws for an actor; it is asked for again every frame.
struct SceneActorModel {
    /* 0x00 */ Vec mPos;
    /* 0x0C */ void* mModel;
    /* 0x10 */ void* mAnimation;
    /* 0x14 */ f32 mProgress; // 0 to 1
    /* 0x18 */ s32 mLoopFrame;
    /* 0x1C */ u8 mVisible;
};

// The background scene returned by fn_801902C0.
struct SceneCastleModels {
    /* 0x000 */ u8 unk_0x000[0x2E0];
    /* 0x2E0 */ SceneActorModel mGate;
    /* 0x300 */ SceneActorModel mDoor;
    /* 0x320 */ SceneActorModel mWindow;
};

#endif
