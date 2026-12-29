#ifndef GAME_TTAT_H
#define GAME_TTAT_H

#include "Game/Actor.h"

enum TtatState {
    TTAT_INIT, TTAT_PICK_DIRECTION, TTAT_MOVE, TTAT_BEGIN_REMOVAL, TTAT_REMOVE_CHILDREN
};

enum {
    TTAT_CHILD_COUNT = 4,
    TTAT_PAUSE_FRAMES = 50,
    TTAT_REMOVE_INTERVAL = 10,
    TTAT_QUARTER_TURN = 0x4000,
    TTAT_FIXED_TEXTURE = 32  // last entry of sTtatTextureNames, drawn in states 0 and 5
};

struct Ttat : Actor {
    s32 state;
    s32 removalTimer;
    s32 pauseTimer;
    s32 unk_23C;
    s32 previousCount;
    union {
        s32 clockwise;
        s32 removalIndex;
    };
    s32 orbitStep;
    s32 textureIndex;
    s32 remaining;
    s32 soundTimer;
    s32 part;
    u8 unk_25C[0x10];
    u8 pauseRequested;
    u8 unk_26D[3];
    s32 childHandles[TTAT_CHILD_COUNT];
    Vec childPositions[TTAT_CHILD_COUNT];
    u8 unk_2B0[2];
    u16 heading;
    f32 orbitAngle;
    void* emitter;
};

#endif
