#ifndef GAME_DMLK_ACTOR_H
#define GAME_DMLK_ACTOR_H

/* DmlkActor::mState. DmlkActor_UpdateTimeline starts most of them at the cutscene frame DmlkStateStartFrames[state]. */
enum DmlkState {
    DMLK_STATE_HIDDEN = 0,

    /* mScene 0 */
    DMLK_STATE_START = 1,         /* sets the actor's switch */
    DMLK_STATE_UNK_2 = 2,
    DMLK_STATE_UNK_3 = 3,
    DMLK_STATE_HOP = 4,
    DMLK_STATE_HOP_LANDED = 5,
    DMLK_STATE_VOICE = 6,
    DMLK_STATE_ZOOM_OUT = 7,
    DMLK_STATE_FOCUS = 8,         /* the camera looks at him */
    DMLK_STATE_SPLIT = 9,         /* the four players take his place */
    DMLK_STATE_SPLIT_LANDED = 10,
    DMLK_STATE_SPREAD = 11,       /* the players move by mPlayerStep each frame */
    DMLK_STATE_BURST = 12,

    /* mScene 1, cutscene 0x11 */
    DMLK_STATE_SHOWN = 13,
    DMLK_STATE_WALK_DOWN = 14,
    DMLK_STATE_LOOK_UP = 15,
    DMLK_STATE_PUSHED_BACK = 16,
    DMLK_STATE_WALK_DOWN_2 = 17,
    DMLK_STATE_STAND = 18,
    DMLK_STATE_HOP_IN_PLACE = 19,
    DMLK_STATE_LEAVE = 20,
    DMLK_STATE_STAND_UP = 21,

    /* mScene 2 */
    DMLK_STATE_ENTER = 22,        /* comes down to mHomePos */
    DMLK_STATE_HOP_ASIDE = 23,
    DMLK_STATE_HOP_ASIDE_LANDED = 24,
    DMLK_STATE_HOP_UNTIL_HIT = 25, /* hops in place until Actor_HitOverlappingPlayers */
    DMLK_STATE_HOP_BACK = 26,

    /* mScene 1, cutscene 2 */
    DMLK_STATE_STAND_DOWN = 27,
    DMLK_STATE_HOP_THRICE = 28,
    DMLK_STATE_HOP_AWAY = 29,
    DMLK_STATE_UNK_31 = 31,
    DMLK_STATE_UNK_32 = 32,
    DMLK_STATE_UNK_33 = 33,
    DMLK_STATE_WALK_UP = 34
};

/* Animations of fn_800FEB78 */
enum DmlkAnimId {
    DMLK_ANM_STAND = 0,
    DMLK_ANM_WALK = 1,
    DMLK_ANM_HOP = 4
};

enum DmlkFacing {
    DMLK_FACING_UP = 2,
    DMLK_FACING_DOWN = 3
};

/* Sprite animation, same layout as AnimSeq in tu_800FE8C0.cpp */
struct DmlkAnim {
    /* 0x00 */ s32 mId;     /* DmlkAnimId */
    /* 0x04 */ s32 mPrevId;
    /* 0x08 */ s32 mFrame;
    /* 0x0C */ u8 mFacing;  /* DmlkFacing */
    /* 0x0D */ u8 mIndex;
    /* 0x10 */ s32 mTimer;
    /* 0x14 */ u32 mFlags;
};

/* Actor 'DMLK': Link in cutscenes. */
struct DmlkActor {
    /* 0x000 */ void* mVtable;
    /* 0x004 */ u32 mRoomId;
    /* 0x008 */ u32 field_08;
    /* 0x00C */ JGeometry::TVec3f mPos;
    /* 0x018 */ u8 _pad18[0x24 - 0x18];
    /* 0x024 */ JGeometry::TVec3f mHomePos;
    /* 0x030 */ u8 _pad30[0x3C - 0x30];
    /* 0x03C */ JGeometry::TVec3f mVel;
    /* 0x048 */ u8 _pad48[0x98 - 0x48];
    /* 0x098 */ s32 mFacing;                /* DmlkFacing, copied to mAnim each frame */
    /* 0x09C */ u8 _pad9C[0x11D - 0x9C];
    /* 0x11D */ u8 mVisible;
    /* 0x11E */ u8 _pad11E[0x230 - 0x11E];
    /* 0x230 */ u8 mSkipAnim;               /* DMLK_STATE_PUSHED_BACK animates every other frame */
    /* 0x231 */ bool mHopAside;             /* which side he hops to */
    /* 0x234 */ s32 mScene;
    /* 0x238 */ s32 mState;                 /* DmlkState */
    /* 0x23C */ s32 mHopTimer;
    /* 0x240 */ s32 mHopCount;
    /* 0x244 */ f32 mZoomSpeed;
    /* 0x248 */ f32 mViewOffsetY;
    /* 0x24C */ u8 _pad24C[0x250 - 0x24C];
    /* 0x250 */ f32 mViewBounds[4];
    /* 0x260 */ JGeometry::TVec3f mPlayerTarget;
    /* 0x26C */ JGeometry::TVec3f mPlayerStep;
    /* 0x278 */ DmlkAnim mAnim;
};

struct DmlkCameraView {
    u8 _pad00[0x179];
    u8 field_179;
    u8 field_17A;
    u8 _pad17B[0x1D4 - 0x17B];
    f32 field_1D4;
    f32 field_1D8;
    u8 _pad1DC[0x7F4 - 0x1DC];
    u8 mRequestPending;
    u8 mRequestBusy;
    u8 field_7F6;
    s32 mRequestKind;
    f32 mFocusX;
    f32 mFocusY;
    f32 mFocusZ;
    f32 mBounds[4];
    u8 _pad818[0x840 - 0x818];
    u8 mSplitViewActive;
    f32 mSplitX;
    f32 mSplitY;
    f32 mSplitTargetX;
    f32 mSplitTargetY;
    f32 field_854;
};

enum DmlkCameraRequest {
    DMLK_CAMERA_FOCUS = 4,
    DMLK_CAMERA_BOUNDS = 5
};

#endif
