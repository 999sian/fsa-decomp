#ifndef GAME_DMNR_H
#define GAME_DMNR_H

#include "types.h"
#include "Game/Camera.h"

enum DmnrState {
    DMNR_START,
    DMNR_SCROLL_IN,
    DMNR_SCROLL,
    DMNR_SCROLL_OUT,
    DMNR_WAIT,
    DMNR_FIRST_MESSAGE,
    DMNR_EVENT,
    DMNR_SECOND_MESSAGE,
    DMNR_FADE_OUT,
    DMNR_REMOVE_EVENT,
    DMNR_END
};

struct DmnrActor {
    u8 _pad00[4];
    s32 mRoom;
    u8 _pad08[4];
    JGeometry::TVec3<f32> mPos;
    u8 _pad18[0x198 - 0x18];
    s32 mHandle;
    u8 _pad19C[0x230 - 0x19C];
    s32 mState;
    f32 mLayerValue;
    f32 mTextScroll;
};

#endif
