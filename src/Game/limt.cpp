// TU 0x80438540-0x80438c68 — Actor 'LIMT' (Countdown Digit / Timer Overlay Indicator).
#include "types.h"
#include "JSystem/JGeometry/Vec.h"

extern "C" void __dt__5ActorFv(void* this_, int flag);
extern "C" void __dl__FPv(void* this_);
extern void* lbl_804B174C[];

struct LimtDrawParam {
    LimtDrawParam() : m40(-1), m44(-1) {
        for (u8 i = 0; i < 16; i++) {
            mIdx[i] = i;
        }
    }
    void reset() {
        m40 = -1;
        m44 = 0;
        mMtx = NULL;
        m4C = 0;
        m4D = 0;
        m4E = 0;
        m4F = 1;
        m50 = 1;
        m51 = 0;
        m52 = 0;
        m53 = 0;
        m54 = 0;
        m55 = 0;
        m56 = 1;
        m58 = 3;
        m5C = 1;
        m5D = 0;
        m5E = 0;
        m60 = -1;
        m64 = 0;
        m68 = 2;
    }
    u8 mIdx[16];
    s32 m40;
    s32 m44;
    f32 (*mMtx)[4];
    u8 m4C, m4D, m4E, m4F, m50, m51, m52, m53, m54, m55, m56;
    s32 m58;
    u8 m5C, m5D, m5E;
    s32 m60;
    s32 m64;
    s32 m68;
};

struct LimtActor {
    /* 0x000 */ void* mVtable;
    /* 0x004 */ s32 mRoomId;
    /* 0x008 */ u32 mField08;
    /* 0x00C */ JGeometry::TVec3<f32> mPos;
    /* 0x018 */ u8 _pad18[0x3C - 0x18];
    /* 0x03C */ JGeometry::TVec3<f32> mVel;
    /* 0x048 */ u8 _pad48[0x90 - 0x48];
    /* 0x090 */ u32 mSpawnParam;
    /* 0x094 */ u8 _pad94[0x11C - 0x94];
    /* 0x11C */ u8 mActiveFlag;
    /* 0x11D */ u8 mField11D;
    /* 0x11E */ u8 mDrawFlag11E;
    /* 0x11F */ u8 _pad11F[0x198 - 0x11F];
    /* 0x198 */ s32 mOwnerId;
    /* 0x19C */ u8 _pad19C[0x230 - 0x19C];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 mTimers[3];    // [0] = pulse timer (+0x234)
    /* 0x240 */ s32 mField240;
    /* 0x244 */ s32 mField244;
    /* 0x248 */ s32 mField248;
    /* 0x24C */ s32 mCountStep;    // 0..4 digit index into lbl_804B1738 ('TIMG' textures)
    /* 0x250 */ s32 mTargetId;     // Actor slot or player index (0..3)
    /* 0x254 */ f32 mOffsetY;
    /* 0x258 */ f32 mField258;
    /* 0x25C */ f32 mScaleX;
    /* 0x260 */ f32 mScaleY;
    /* 0x264 */ f32 mScaleZ;
    /* 0x268 */ f32 mBaseScaleX;
    /* 0x26C */ f32 mBaseScaleY;
    /* 0x270 */ f32 mBaseScaleZ;
};

extern "C" void* fn_80438540(LimtActor* this_, s16 freeFlag) {
    if (this_ != 0) {
        this_->mVtable = lbl_804B174C;
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

extern "C" void* GetSharedArchiveResource(u32 type, const char* name);
extern "C" void Sprite_DrawTexture(void* mgr, void* pos, void* tex, LimtDrawParam* prm);
extern "C" char* gGraphicsMgr;
extern const char* lbl_804B1738[];

// LIMT draw (vtable slot 6)
extern "C" void fn_804385A0(LimtActor* this_) {
    LimtDrawParam prm;
    f32 mtx[3][4];
    prm.reset();
    s32 kind = this_->mCountStep;
    if (kind > 4 || kind < 0) return;
    mtx[0][3] = 0.0f;
    mtx[1][3] = 0.0f;
    mtx[2][3] = 0.0f;
    prm.m4C = 1;
    prm.m4D = 7;
    f32 sy = this_->mScaleY;
    f32 sx = this_->mScaleX;
    mtx[0][0] = sx;
    mtx[0][1] = 0.0f;
    mtx[0][2] = 0.0f;
    mtx[1][0] = 0.0f;
    mtx[1][1] = sy;
    mtx[1][2] = 0.0f;
    mtx[2][0] = 0.0f;
    mtx[2][1] = 0.0f;
    mtx[2][2] = sy;
    prm.mMtx = mtx;
    void* tex = GetSharedArchiveResource('TIMG', lbl_804B1738[this_->mCountStep]);
    if (this_->mRoomId < 8) {
        Sprite_DrawTexture(*(void**)(gGraphicsMgr + 0x20), &this_->mPos, tex, &prm);
    }
}

extern "C" void* GetActorPool(void);
extern "C" LimtActor* ActorPool_GetByHandle(void* mgr, s32 id);
extern "C" u8 Player_IsEnabled(s32 id);
extern "C" JGeometry::TVec3<f32>* GetPlayerPosition(s32 id);
extern "C" void ApproachClamped(f32* p, f32 a, f32 b, f32 c);

static inline void limtKill(LimtActor* p) { p->mActiveFlag = 0; }

// Updates a LIMT countdown overlay: follows its target actor or player, pulses its scale faster as
// mCountStep drops from 4 to 0, and deactivates once the target disappears or the countdown finishes.
extern "C" void Limt_Update(LimtActor* limt) {
    enum {
        LIMT_STATE_INIT = 0,
        LIMT_STATE_FOLLOW = 1,
        LIMT_TIMER_COUNT = 3,
        LIMT_PLAYER_COUNT = 4,
        LIMT_STEP_COUNT = 5,
        LIMT_MAX_STEP = LIMT_STEP_COUNT - 1,
        LIMT_PULSE_FRAMES_PER_STEP = 10,
        LIMT_PARAM_MODE_MASK = 0xF
    };
    for (int i = 0; i < LIMT_TIMER_COUNT; i++) {
        if (limt->mTimers[i] > 0) {
            limt->mTimers[i]--;
        }
    }
    limt->mPos.add(limt->mVel);
    LimtActor* targetActor;
    f32 posX, posY, posZ;
    switch (limt->mState) {
    case LIMT_STATE_INIT:
        limt->mState = LIMT_STATE_FOLLOW;
    case LIMT_STATE_FOLLOW:
        if ((limt->mSpawnParam & LIMT_PARAM_MODE_MASK) == 0) {
            LimtActor* found = ActorPool_GetByHandle(GetActorPool(), limt->mTargetId);
            targetActor = found;
            if (found == NULL || limt->mCountStep < 0) {
                limtKill(limt);
                break;
            }
        } else {
            s32 playerIdx = limt->mTargetId;
            if (playerIdx < 0 || playerIdx > LIMT_PLAYER_COUNT - 1 || !Player_IsEnabled(playerIdx) || limt->mCountStep < 0) {
                limtKill(limt);
                break;
            }
        }
        if ((limt->mSpawnParam & LIMT_PARAM_MODE_MASK) == 0) {
            posX = targetActor->mPos.x;
            posY = targetActor->mPos.y;
            posZ = targetActor->mPos.z;
        } else {
            JGeometry::TVec3<f32>* playerPos = GetPlayerPosition(limt->mTargetId);
            posX = playerPos->x;
            posY = playerPos->y;
            posZ = playerPos->z;
        }
        posY += limt->mOffsetY;
        s32 step = limt->mCountStep;
        if (step >= 0 && step < LIMT_STEP_COUNT) {
            posY -= (f32)(LIMT_MAX_STEP - step);
            if (limt->mTimers[0] == 0) {
                f32 pulseScale = limt->mBaseScaleX;
                pulseScale *= 0.3f * (f32)(LIMT_STEP_COUNT - step) + 1.0f;
                if (step != 0) {
                    limt->mTimers[0] = step * LIMT_PULSE_FRAMES_PER_STEP;
                }
                limt->mScaleX = pulseScale;
                limt->mScaleY = pulseScale;
                limt->mScaleZ = pulseScale;
            }
            if (limt->mCountStep == 0) {
                limt->mScaleX = 0.5f;
                limt->mScaleY = 0.5f;
                limt->mScaleZ = 0.5f;
                limt->mBaseScaleX = 0.5f;
                limt->mBaseScaleY = 0.5f;
                limt->mBaseScaleZ = 0.5f;
            }
            ApproachClamped(&limt->mScaleX, limt->mBaseScaleX, 0.2f, 0.4f);
            limt->mScaleY = limt->mScaleX;
        }
        limt->mPos.x = posX;
        limt->mPos.y = posY;
        limt->mPos.z = posZ;
        break;
    }
}

// LIMT init (vtable slot 1)
extern "C" void fn_804389C8(LimtActor* this_) {
    this_->mTimers[0] = 0;
    this_->mTimers[1] = 0;
    this_->mTimers[2] = 0;
    this_->mField240 = 0;
    this_->mField244 = 0;
    this_->mField248 = 0;
    this_->mTargetId = this_->mOwnerId;
    if (this_->mSpawnParam & 0xF) {
        this_->mTargetId = this_->mSpawnParam - 1;
    }
    this_->mCountStep = 4;
    this_->mField258 = 0.0f;
    this_->mOffsetY = 0.0f;
    this_->mScaleX = 0.5f;
    this_->mScaleY = 0.5f;
    this_->mScaleZ = 0.5f;
    this_->mBaseScaleX = 0.5f;
    this_->mBaseScaleY = 0.5f;
    this_->mBaseScaleZ = 0.5f;
    this_->mDrawFlag11E = 1;
    this_->mState = 0;
}

#include "JSystem/JAudio/JASFakeMatchFSA.h"
