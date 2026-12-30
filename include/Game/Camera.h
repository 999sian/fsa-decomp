#ifndef GAME_CAMERA_H
#define GAME_CAMERA_H

#include "types.h"
#include "JSystem/JGeometry/Vec.h"

enum { CAMERA_MAX_FOCUS_POINTS = 0x80 };

// Camera::mTargetKind: what the camera frames instead of the players and focus points.
enum CameraTargetKind {
    CAMERA_TARGET_POINT = 4, // mTargetPos
    CAMERA_TARGET_BOX = 5    // the box at +0x808
};

// The camera (GraphicsMgr::camera, tu_8030C058.cpp). It keeps the players and every focus point in view.
// Requests last one frame: fn_8030E154 clears them once it has placed the view.
struct Camera {
    /* 0x000 */ u8 unk_0x0[0x74];
    /* 0x074 */ Mtx mView;
    /* 0x0A4 */ Mtx44 mProjection;
    /* 0x0E4 */ Mtx mLightView;
    /* 0x114 */ Mtx mLightProjection;
    /* 0x144 */ u32 mViewportLeft;
    /* 0x148 */ u32 mViewportTop;
    /* 0x14C */ u32 mViewportRight;
    /* 0x150 */ u32 mViewportBottom;
    /* 0x154 */ f32 mAreaBounds[4];                 // minX, minY, maxX, maxY; the view stays inside
    /* 0x164 */ f32 mViewBounds[4]; // left, top, right, bottom
    /* 0x174 */ u8 unk_0x174[0x179 - 0x174];
    /* 0x179 */ u8 mUseDemoPreset;                  // request: use camera preset 3 (cutscene)
    /* 0x17A */ u8 unk_0x17A[0x17D - 0x17A];
    /* 0x17D */ u8 mHoldView;                       // request: leave the view as it is
    /* 0x17E */ u8 unk_0x17E[0x1D4 - 0x17E];
    /* 0x1D4 */ f32 mPadding;                       // view margin around bounds; < 0 snaps to preset
    /* 0x1D8 */ f32 mMinHalfWidth;                  // minimum view half-width; < 0 snaps to preset
    /* 0x1DC */ u8 unk_0x1DC[0x1F0 - 0x1DC];
    /* 0x1F0 */ f32 mFocusPoints[CAMERA_MAX_FOCUS_POINTS][3];
    /* 0x7F0 */ s32 mFocusPointCount;
    /* 0x7F4 */ u8 mTargetRequested;                // request: frame the target below
    /* 0x7F5 */ u8 mShowWholeArea;                  // request: goes before the target
    /* 0x7F6 */ u8 mTargetBlend;                    // ease over to the target in 40 frames
    /* 0x7F8 */ s32 mTargetKind;                    // CameraTargetKind
    /* 0x7FC */ f32 mTargetX;
    /* 0x800 */ f32 mTargetY;
    /* 0x804 */ f32 mTargetZ;
    /* 0x808 */ f32 mTargetBox[4];                  // minX, minY, maxX, maxY for CAMERA_TARGET_BOX
    /* 0x818 */ u8 unk_0x818[0x840 - 0x818];
    /* 0x840 */ u8 mBlendRequested;                 // request: blend view toward mBlendBox by mBlendWeight
    /* 0x844 */ f32 mBlendBox[4];                   // minX, minY, maxX, maxY
    /* 0x854 */ f32 mBlendWeight;                   // 1.0f overrides the computed view completely
    /* 0x858 */ f32 mViewScale;                     // frame buffer width / width of the view: the zoom
};

#endif
