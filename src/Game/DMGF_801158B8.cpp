#include "types.h"
#include "Game/SinitPoolChain.h"
#include "JSystem/JGeometry.h"
#include "std/math.h"
#include "JSystem/JMath/JMath.h"
#include "JSystem/JUtility/JUTVideo.h"
#include "Game/DMGF.h"

union EffWord {
    u32 w;
    u8 b[4];
};

struct EffArgs {
    u8 order[0x10];
    EffWord f10;
    EffWord f14;
    void* ptr;
    u8 b1c, b1d, b1e, b1f, b20, b21, b22, b23, b24, b25, b26;
    u8 pad0;
    u32 w28;
    u8 b2c, b2d, b2e;
    u8 pad1;
    u32 x30, x34, x38;
};

extern "C" void fn_801158B8(u8* this_ = 0);
extern "C" void fn_8010DF58(void*);
extern "C" void Sprite_DrawTexture(void* mgr, f32* pos, void* tgt, EffArgs* args);
extern void* gGraphicsMgr;
extern f32 lbl_8053C730;
extern "C" void PSMTXTrans(f32 m[3][4], f32 x, f32 y, f32 z);
extern f32 lbl_8053C6D4;
extern f32 lbl_8053C6D8;

extern "C" char lbl_8049D940[];
extern f32 lbl_8053C6D0;
extern const f32 lbl_8053C6DC;
extern f32 lbl_8053C6E0;
extern "C" JGeometry::TVec3<f32>* GetPlayerPosition(s32 i);
extern "C" void fn_80115BC4(const char* p, const JGeometry::TVec3<f32>* a, JGeometry::TVec3<f32>* b);
extern "C" void Player_AddDisplacement(s32 i, JGeometry::TVec3<f32>* pos);
extern "C" void SetPlayerPoseAtPosition(s32 i, JGeometry::TVec3<f32>* pos, s32 a, s32 b, s32 c, s32 d, s32 e);
extern "C" void fn_801D1C18(void* p);
extern "C" void fn_8010E074(void*);
extern "C" void fn_801D267C(void*);
extern "C" void fn_801EB950(void*);
extern "C" char lbl_8049CC34[];
extern "C" void ReleaseEmitter(void*);
extern "C" void dtor_801EB8CC(void*, s32);
extern "C" void __dt__13Base_8010E074Fv(void*, s32);
extern "C" void __dl__FPv(void*);
extern "C" void fn_8010DF78(void);
extern "C" void* GetDemoState(void);
extern "C" void DemoState_ResumeClock(void);
extern "C" void Camera_AddFocusPoint(void* a, void* b);
extern "C" void Actor_PlaySound(void* p, s32 a, s32 b);
extern "C" void PlayerMgr_OfferInteraction(s32 a, s32 b, s32 c, s32 d, s32 e);
extern "C" u8 Talk_PollMessageDone(s32 a);
extern "C" void Talk_TryFinish(s32 a);
extern "C" void UpdateEmitterPosition(void* p, void* a, s32 b, s32 c, s32 d);
extern "C" void UpdateEffectRing(void* a, void* b);
extern "C" u8 fn_801EB648(void* a);
extern "C" void ApproachByStep(void* p, f32 a, f32 b);
extern s16 lbl_8053AA88;
extern s8 lbl_8053AA8A;
extern f32 lbl_8053C704;
extern f32 lbl_8053C710;
extern f32 lbl_8053C714;
extern f32 lbl_8053C718;
extern f32 lbl_8053C71C;
extern f32 lbl_8053C720;
extern f32 lbl_8053C724;
extern f32 lbl_8053C734;
extern "C" void fn_801158B8(u8* this_) {
    EffArgs args;
    f32 mtx[3][4];
    JGeometry::TVec3<f32> pos;
    args.f10.w = -1;
    args.f14.w = -1;
    for (u8 i = 0; i < 0x10; i++) {
        args.order[i] = i;
    }
    args.f10.w = -1;
    args.f14.w = 0;
    args.ptr = 0;
    args.b1c = 0;
    args.b1d = 0;
    args.b1e = 0;
    args.b1f = 1;
    args.b20 = 1;
    args.b21 = 0;
    args.b22 = 0;
    args.b23 = 0;
    args.b24 = 0;
    args.b25 = 0;
    args.b26 = 1;
    args.w28 = 3;
    args.b2c = 1;
    args.b2d = 0;
    args.b2e = 0;
    args.x30 = -1;
    args.x34 = 0;
    args.x38 = 2;
    PSMTXTrans(mtx, 0.0f, 0.0f, 0.0f);
    mtx[0][0] = 64.0f;
    mtx[0][1] = 0.0f;
    mtx[0][2] = 0.0f;
    mtx[1][0] = 0.0f;
    mtx[1][1] = 1.0f;
    mtx[1][2] = 0.0f;
    mtx[2][0] = 0.0f;
    mtx[2][1] = 0.0f;
    mtx[2][2] = 64.0f;
    args.f14.b[0] = 0;
    args.f14.b[1] = 0;
    args.f14.b[2] = 0;
    args.f14.b[3] = 0xff;
    args.ptr = mtx;
    args.b1c = 1;
    args.b1d = 3;
    args.b2d = 1;
    pos = *(JGeometry::TVec3<f32>*)(this_ + 0xc);
    pos.z = 0.0f;
    void* tgt = *(void**)(this_ + 0x32c);
    if (*(s32*)(this_ + 4) < 8) {
        Sprite_DrawTexture(*(void**)((u8*)gGraphicsMgr + 0x20), &pos.x, tgt, &args);
    }
}

extern "C" s32 fn_80115A7C(char* p) {
    JGeometry::TVec3<f32> b;
    JGeometry::TVec3<f32> a;
    for (s32 i = 0; i < 4; i++) {
        a = *GetPlayerPosition(i);
        fn_80115BC4(p, &a, &b);
        a += b;
        f32 dx = a.x - *(f32*)(p + 0xc);
        f32 dy = a.y - *(f32*)(p + 0x10);
        f32 dx2 = dx * dx;
        f32 dy2 = dy * dy;
        if (JMAFastSqrt(dx2 + dy2) <= lbl_8053C6DC) {
            SetPlayerPoseAtPosition(i, &a, *(s32*)(p + 0x280) + 0x3b5, (s32)lbl_8053C6E0, -0x80, -0x80, 1);
        } else {
            Player_AddDisplacement(i, &a);
        }
    }
    fn_801D1C18(p + 0x270);
    return 1;
}

extern "C" void fn_80115D8C(char* p, JGeometry::TVec3<f32>* a, JGeometry::TVec3<f32>* b);
extern f32 lbl_8053C6E4;
extern f32 lbl_8053C6E8;
extern f32 lbl_8053C6D8;
extern f32 lbl_8053C6EC;
extern f32 lbl_8053C6F0;
extern "C" f32 __fsels(f32, f32, f32);

static inline f32 DMGF_DistSq(f32 x1, f32 x2, f32 y1, f32 y2) {
    f32 dx = x1 - x2;
    f32 dy = y1 - y2;
    f32 dxx = dx * dx;
    f32 dyy = dy * dy;
    return dxx + dyy;
}

static inline f32 DMGF_Dist(const char* p, const JGeometry::TVec3<f32>* v) {
    return JMAFastSqrt(DMGF_DistSq(v->x, *(const f32*)(p + 0xc), v->y, *(const f32*)(p + 0x10)));
}

// Where v lies between lo and hi, limited to 0..1.
static inline f32 DMGF_Ratio(f32 v, f32 lo, f32 hi) {
    f32 t = 0.0f;
    if (lo != hi) {
        t = (v - lo) * (1.0f / (hi - lo));
    }
    if (t > 1.0f) {
        t = 1.0f;
    } else if (t < 0.0f) {
        t = 0.0f;
    }
    return t;
}

static inline f32 DMGF_Lerp(f32 t, f32 lo, f32 hi) {
    return t * (hi - lo) + lo;
}

#pragma optimization_level 3
#pragma gen_fsel on
extern "C" void fn_80115BC4(const char* p, const JGeometry::TVec3<f32>* a, JGeometry::TVec3<f32>* out) {
    JGeometry::TVec3<f32> dir;
    JGeometry::TVec3<f32> b;

    dir.set(0.0f, 0.0f, 0.0f);
    if (a->z <= 100.0f) {
        f32 d = DMGF_Dist(p, a);
        if (d <= 90.0f) {
            f32 t = DMGF_Ratio(d, 90.0f, 20.0f);
            t = DMGF_Lerp(t, 0.2f, 0.7f);
            dir.sub(*(const JGeometry::TVec3<f32>*)(p + 0xc), *a);
            dir.z = 0.0f;
            dir.normalize();
            f32 s = d - t;
            if (s >= 0.0f) {
                s = t;
            } else {
                s = d;
            }
            dir.scale(s);
        }
    }
    fn_80115D8C((char*)p, (JGeometry::TVec3<f32>*)a, &b);
    out->set(dir);
    *out += b;
}
#pragma gen_fsel off
#pragma optimization_level reset
extern "C" void fn_80115D8C(char* p, JGeometry::TVec3<f32>* __restrict a, JGeometry::TVec3<f32>* out) {
    out->set(0.0f, 0.0f, 0.0f);
    if (a->z <= 100.0f) {
        if (DMGF_DistSq(a->x, *(f32*)(p + 0xc), a->y, *(f32*)(p + 0x10)) <= 400.0f) {
            f32 dy = a->y;
            f32 dx = a->x;
            dy -= *(f32*)(p + 0x10);
            dx -= *(f32*)(p + 0xc);
            f32 c = JMath::sincosTable_.mTable[2000].second;
            f32 s = JMath::sincosTable_.mTable[2000].first;
            JGeometry::TVec2<f32> dir(dx * c - dy * s, dx * s + dy * c);
            if (dir.squared() <= JGeometry::TUtilf::epsilon()) {
                dir.set(0.0f, 0.1f);
            } else {
                f32 len = dir.length();
                ApproachByStep(&len, 20.0f, 0.9f);
                dir.normalize();
                dir.scale(len);
            }
            f32 x = dir.x;
            f32 y = dir.y;
            x += *(f32*)(p + 0xc);
            y += *(f32*)(p + 0x10);
            JGeometry::TVec3<f32> pos(x, y, a->z);
            out->sub(pos, *a);
            out->z = 0.7f;
        }
    }
}

extern u8 gGameSharedState[];
extern u8 gSaveSlots[];


// The part of a save slot this file uses; 0x10 in the save data is the slot being played.
struct SaveSlot {
    /* 0x00 */ u8 pad_00[0x85];
    /* 0x85 */ u8 mFlags;
    /* 0x86 */ u8 pad_86[0xc8 - 0x86];

    void setFlag(u8 bit) { mFlags |= bit; }
};
static inline SaveSlot* currentSlot() { return (SaveSlot*)gSaveSlots + *(s32*)(gSaveSlots + 0x10); }
static inline void startStage(s32 stage, s32 area) {
    gGameSharedState[0x237] = 6;
    *(s32*)(gGameSharedState + 0x118) = stage;
    *(s32*)(gGameSharedState + 0x11c) = area;
}

// Enters DMGFState `state`: does what that step of the cutscene starts with (effects, sounds,
// fades, the next stage) and records it in mState.
extern "C" void DMGF_SetState(DMGFActor* self, s32 state) {
    extern void EffectRing_Start(void*, s32, void*);
    extern void fn_80134DE4(void*, s32, s32);
    extern void* gGameContext;
    extern void* GetDemoState(void);
    extern void DemoState_PauseClock(void);
    extern void PlayPlayerSoundByIndex(s32, s32);
    extern s32 SpawnParticleEffect(s32, void*, f32, s32, s32, s32, s32, s32, s32);
    extern void Actor_PlaySound(void*, s32, s32);
    extern void ReleaseEmitter(void*);
    extern s32 getInstance__10ScreenFadeFv(void);
    extern void fn_80119998(s32, s32, s32, s32, s32, s32, s32, s32);
    extern void* GetActorPool(void);
    extern u32 ActorPool_FindFirstOfType(void*, u32);
    extern u32 ActorPool_GetByHandle(void*, u32);
    extern void fn_802B3A3C(void);
    extern u8 fn_8038BD08(s32, s32, s32, void*, s32);
    extern void GameContext_RequestStateChange(void*, s32, s32);

    u32 handle;
    switch (state) {
    case DMGF_STATE_0:
        EffectRing_Start(self->mEffectRing, self->mRoom, &self->mEffectRingPos);
        break;
    case DMGF_STATE_1:
        self->mEffectRingTargetAlpha = lbl_8053C6E0;
        fn_80134DE4(gGameContext, 5, 0);
        break;
    case DMGF_STATE_2:
        GetDemoState();
        DemoState_PauseClock();
        break;
    case DMGF_SINK:
        self->mVel.y = 0.0f;
        for (s32 player = 0; player < 4; player++) {
            PlayPlayerSoundByIndex(player, 0x10003);
        }
        break;
    case DMGF_PULL:
        self->field_11D = 1;
        *(s32*)&self->mEmitter1 = SpawnParticleEffect(self->mRoom, &self->mPos, 1.0f, 0x228, 1, 1, 0, 0, 1);
        *(s32*)&self->mEmitter2 = SpawnParticleEffect(self->mRoom, &self->mPos, 1.0f, 0x229, 1, 1, 0, 0, 1);
        Actor_PlaySound(self, 0x40089, 0);
        break;
    case DMGF_STATE_5:
        Actor_PlaySound(self, 0x40041, 0);
        break;
    case DMGF_FADE_IN:
        self->field_11D = 0;
        ReleaseEmitter(self->mEmitter1);
        *(s32*)&self->mEmitter1 = 0;
        ReleaseEmitter(self->mEmitter2);
        *(s32*)&self->mEmitter2 = 0;
        self->mEffectRingStopping = 1;
        self->mEffectRingTargetAlpha = 0.0f;
        Actor_PlaySound(self, 0x400ba, 0);
        break;
    case DMGF_FLOAT:
        fn_80119998(getInstance__10ScreenFadeFv(), 0x78, 0, 1, 0, 0, 0x46, 0);
        handle = ActorPool_FindFirstOfType(GetActorPool(), 'SWEV');
        if (ActorPool_GetByHandle(GetActorPool(), handle)) {
            fn_802B3A3C();
        }
        break;
    case DMGF_FADE_OUT: {
        self->field_11D = 1;
        JGeometry::TVec3<f32> screenCentre(
            (f32)(s32)JUTVideo::getManager()->getFbWidth() / 2.0f,
            (f32)(s32)JUTVideo::getManager()->getEfbHeight() / 2.0f - lbl_8053C6E4,
            0.0f);
        PlayerMgr_OfferInteraction(0, self->mRoom, self->mHandle, 1, 0);
        s32 room = self->mRoom;
        JGeometry::TVec3<f32> pos;
        pos = screenCentre;
        if (fn_8038BD08(0, 0x4b4, room, &pos, 0x62)) {
            GetDemoState();
            DemoState_PauseClock();
            Actor_PlaySound(self, 0x4006c, 0);
        }
        break;
    }
    case DMGF_NEXT_STAGE:
        currentSlot()->setFlag(1);
        startStage(0, 0);
        GameContext_RequestStateChange(gGameContext, 6, 0);
        break;
    case DMGF_TALK:
    case DMGF_STATE_11:
        break;
    }
    self->mState = state;
}
extern "C" s32 fn_801162B8(char* p) {
    switch (*(s32*)(p + 0x230)) {
    case 11:
        return 1;
    }
    return 0;
}

extern "C" s32 fn_801162D8(char* p) {
    return *(s32*)(p + 0x230);
}

extern "C" void fn_801162E0(void* this_) {
    extern s32 lbl_804649A4[];
    extern void* GetDemoState(void);
    extern void DMGF_SetState(void*, s32);

    if (*(s32*)((char*)GetDemoState() + 4) == 2) {
        s32 v = *(s32*)((char*)GetDemoState() + 8);
        if (v == lbl_804649A4[1]) {
            DMGF_SetState(this_, 1);
        } else if (v == lbl_804649A4[2]) {
            DMGF_SetState(this_, 2);
        } else if (v == lbl_804649A4[3]) {
            DMGF_SetState(this_, 3);
        } else if (v == lbl_804649A4[4]) {
            DMGF_SetState(this_, 4);
        } else if (v == lbl_804649A4[5]) {
            DMGF_SetState(this_, 5);
        } else if (v == lbl_804649A4[6]) {
            DMGF_SetState(this_, 6);
        } else if (v == lbl_804649A4[7]) {
            DMGF_SetState(this_, 7);
        } else if (v == lbl_804649A4[8]) {
            DMGF_SetState(this_, 8);
        } else if (v == lbl_804649A4[9]) {
            DMGF_SetState(this_, 9);
        } else if (v == lbl_804649A4[10]) {
            DMGF_SetState(this_, 10);
        } else if (v == lbl_804649A4[11]) {
            DMGF_SetState(this_, 11);
        }
    }
}

extern "C" void fn_80116458(u8* this_) {
    EffArgs args;
    f32 m[3][4];
    if (*(s32*)(this_ + 0x230) >= 10) {
        fn_801158B8(this_);
    }
    fn_8010DF58(this_);
    args.f10.w = -1;
    args.f14.w = -1;
    for (u8 i = 0; i < 0x10; i++) {
        args.order[i] = i;
    }
    args.x30 = -1;
    args.f10.w = -1;
    args.f14.w = 0;
    args.ptr = 0;
    args.b1c = 0;
    args.b1d = 0;
    args.b1e = 0;
    args.b1f = 1;
    args.b20 = 1;
    args.b21 = 0;
    args.b22 = 0;
    args.b23 = 0;
    args.b24 = 0;
    args.b25 = 0;
    args.b26 = 1;
    args.w28 = 3;
    args.b2c = 1;
    args.b2d = 0;
    args.b2e = 0;
    args.x34 = 0;
    args.x38 = 2;
    args.x30 = 8;
    args.f10.b[3] = *(u8*)(this_ + 0x234);
    args.b1c = 1;
    args.b1d = 1;
    m[0][3] = 0.0f;
    m[1][3] = 0.0f;
    m[2][3] = 0.0f;
    m[0][0] = 0.8f;
    m[0][1] = 0.0f;
    m[0][2] = 0.0f;
    m[1][0] = 0.0f;
    m[1][1] = 0.8f;
    m[1][2] = 0.0f;
    m[2][0] = 0.0f;
    m[2][1] = 0.0f;
    m[2][2] = 0.8f;
    args.ptr = m;
    s32 idx = *(s32*)(this_ + 0x254);
    if (idx < 4) {
        void* tgt = ((void**)(this_ + 0x31c))[idx];
        if (tgt != 0) {
            f32* pos = (f32*)(this_ + 0xc);
            if (*(s32*)(this_ + 4) < 8) {
                Sprite_DrawTexture(*(void**)((u8*)gGraphicsMgr + 0x20), pos, tgt, &args);
            }
        }
    }
}

// Updates the cutscene actor 'DMGF' every frame: keeps the camera on it, does what its state asks for
// (see DMGFState), then moves it and the ring of particles around it.
extern "C" void fn_8011661C(u8* this_) {
    DMGFActor* actor = (DMGFActor*)this_;
    fn_8010DF78(); // Actor's own update; takes this_, still in r3
    if (actor->mState >= DMGF_STATE_2 && actor->mState <= DMGF_TALK) {
        u8* screen = *(u8**)((u8*)gGraphicsMgr + 0x30);
        if (screen[0x284] == 0) {
            f32 value = 0.05f;
            screen[0x284] = 1;
            *(f32*)(screen + 0x28c) = value;
        }
        // keep it in view, and look at it
        Camera_AddFocusPoint(*(void**)((u8*)gGraphicsMgr + 0x24), &actor->mPos);
        JGeometry::TVec3<f32> focus = actor->mPos;
        DMGFCameraFocus* camera = *(DMGFCameraFocus**)((u8*)gGraphicsMgr + 0x24);
        if (camera->mLocked == 0) {
            camera->mRequested = 1;
            camera->mKind = DMGF_CAMERA_FOCUS_KIND;
            camera->mX = focus.x;
            camera->mY = focus.y;
            camera->mZ = focus.z;
            camera->unk_0x7F6 = 0;
        }
    }
    switch ((u32)actor->mState) {
    case DMGF_STATE_0:
    case DMGF_STATE_1:
    case DMGF_STATE_2:
    case DMGF_STATE_5:
    case DMGF_NEXT_STAGE:
    case DMGF_STATE_11:
    default:
        break;
    case DMGF_SINK:
        // speed up slowly (to 0.4); slow down if it's more than 24 above where it started
        if (actor->mStartPos.y - actor->mPos.y <= lbl_8053C710) {
            ApproachByStep(&actor->mVel.y, lbl_8053C714, lbl_8053C718);
        } else {
            ApproachByStep(&actor->mVel.y, lbl_8053C6D0, lbl_8053C71C);
        }
        // 48 below where it started, the cutscene goes on
        if (actor->mPos.y - actor->mStartPos.y >= lbl_8053C720) {
            GetDemoState();
            DemoState_ResumeClock();
        }
        fn_80115A7C((char*)this_);
        break;
    case DMGF_PULL:
        fn_80115A7C((char*)this_);
        break;
    case DMGF_FADE_IN:
        if (actor->mAlpha < DMGF_MAX_ALPHA) {
            actor->mAlpha += DMGF_ALPHA_STEP;
            if (actor->mAlpha >= DMGF_MAX_ALPHA) {
                actor->mAlpha = DMGF_MAX_ALPHA;
            }
        }
        // float up and down; lbl_8053AA88 is a static angle, lbl_8053AA8A says it has been initialized
        if (lbl_8053AA8A == 0) {
            lbl_8053AA88 = 0;
            lbl_8053AA8A = 1;
        }
        actor->mPos.z = lbl_8053C724 * JMath::sincosTable_.mTable[(u16)lbl_8053AA88 >> 5].first + lbl_8053C704;
        lbl_8053AA88 += DMGF_FLOAT_ANGLE_STEP;
        if (actor->mEmitter1 != 0) {
            UpdateEmitterPosition(actor->mEmitter1, &actor->mPos, 1, 1, 1);
        }
        if (actor->mEmitter2 != 0) {
            UpdateEmitterPosition(actor->mEmitter2, &actor->mPos, 1, 1, 1);
        }
        break;
    case DMGF_FLOAT:
        if (lbl_8053AA8A == 0) {
            lbl_8053AA88 = 0;
            lbl_8053AA8A = 1;
        }
        actor->mPos.z = lbl_8053C724 * JMath::sincosTable_.mTable[(u16)lbl_8053AA88 >> 5].first + lbl_8053C704;
        lbl_8053AA88 += DMGF_FLOAT_ANGLE_STEP;
        if (actor->mEmitter1 != 0) {
            UpdateEmitterPosition(actor->mEmitter1, &actor->mPos, 1, 1, 1);
        }
        if (actor->mEmitter2 != 0) {
            UpdateEmitterPosition(actor->mEmitter2, &actor->mPos, 1, 1, 1);
        }
        break;
    case DMGF_FADE_OUT:
        if (actor->mAlpha != 0) {
            actor->mAlpha -= DMGF_ALPHA_STEP;
            if (actor->mAlpha == 0) {
                actor->mAlpha = 0;
            }
        }
        break;
    case DMGF_TALK:
        // frame of the cutscene
        switch (*(s32*)((u8*)GetDemoState() + 8)) {
        case 0x889:
        case 0x8ac:
        case 0x8ca:
            Actor_PlaySound(this_, DMGF_SOUND_TALK, 0);
            break;
        }
        PlayerMgr_OfferInteraction(0, actor->mRoom, actor->mHandle, 1, 0);
        // once the message has been read, close it and let the cutscene go on
        if (Talk_PollMessageDone(0)) {
            Talk_TryFinish(0);
            GetDemoState();
            DemoState_ResumeClock();
        }
        break;
    }
    actor->mPos += actor->mVel;
    if (actor->mState <= DMGF_FADE_IN) {
        actor->mEffectRingPos.x = actor->mPos.x;
        actor->mEffectRingPos.y = actor->mPos.y;
        actor->mEffectRingPos.z = actor->mPos.z;
    }
    UpdateEffectRing(actor->mEffectRing, &actor->mEffectRingPos);
    if (fn_801EB648(actor->mEffectRing)) {
        Actor_PlaySound(this_, DMGF_SOUND_EFFECT_RING, 0);
    }
    fn_801D1C18(actor->mAnim);
}

extern "C" char lbl_8049D930[];
extern "C" void fn_8010DF98(void*);
extern "C" s32 Archive10_GetResource(u32 tag, u32 id);
extern "C" void AnmSeqCtrl_SetSequenceTable(void*, void*, s32);
extern "C" void AnmSeqCtrl_SetSeq(void*, s32, s32, s32);
extern "C" void AnmSeqCtrl_SetFrame(void*, f32);
extern "C" s32 lbl_80539F08;
class DMGF_ResMgr {
public:
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual s32 vf18(u32 type, const char* name);
};
extern "C" char lbl_80464A14[];
extern void* gGameContext;
extern f32 lbl_8053C704;
extern f32 lbl_8053C6D0;
extern "C" void fn_801169E8(char* p) {
    fn_8010DF98(p);
    u32* ids = (u32*)lbl_8049D930;
    for (s32 i = 0; i < 4; i++) {
        *(s32*)(p + 0x31c + i * 4) = Archive10_GetResource(0x54494D47, ids[i]);
    }
    *(s32*)(p + 0x32c) = (*(DMGF_ResMgr**)((char*)gGameContext + 0xa4))->vf18(0x3f3f3f3f, lbl_80464A14);
    *(f32*)(p + 0x14) = 20.0f;
    *(f32*)(p + 0x3c) = *(f32*)(p + 0x40) = *(f32*)(p + 0x44) = 0.0f;
    *(u8*)(p + 0x11d) = 0;
    AnmSeqCtrl_SetSequenceTable(p + 0x238, &lbl_80539F08, 1);
    AnmSeqCtrl_SetSeq(p + 0x238, 0, 2, 0);
    AnmSeqCtrl_SetFrame(p + 0x238, 0.0f);
    AnmSeqCtrl_SetSequenceTable(p + 0x270, &lbl_80539F08, 1);
    AnmSeqCtrl_SetSeq(p + 0x270, 0, 2, 0);
    AnmSeqCtrl_SetFrame(p + 0x270, 0.0f);
    *(JGeometry::TVec3<f32>*)(p + 0x308) = *(JGeometry::TVec3<f32>*)(p + 0xc);
}

extern "C" void* fn_80116B08(char* p, s16 freeFlag) {
    if (p != 0) {
        *(void**)p = lbl_8049D940;
        *(s32*)(p + 0x31c) = 0;
        *(s32*)(p + 0x320) = 0;
        *(s32*)(p + 0x324) = 0;
        *(s32*)(p + 0x328) = 0;
        *(s32*)(p + 0x32c) = 0;
        ReleaseEmitter(*(void**)(p + 0x314));
        *(s32*)(p + 0x314) = 0;
        ReleaseEmitter(*(void**)(p + 0x318));
        *(s32*)(p + 0x318) = 0;
        dtor_801EB8CC(p + 0x2a8, -1);
        if (p + 0x270 != 0) {
            if (p + 0x294 != 0) {
                *(void**)(p + 0x294) = lbl_8049CC34;
            }
        }
        if (p + 0x238 != 0) {
            if (p + 0x25c != 0) {
                *(void**)(p + 0x25c) = lbl_8049CC34;
            }
        }
        __dt__13Base_8010E074Fv(p, 0);
        if (freeFlag > 0) {
            __dl__FPv(p);
        }
    }
    return p;
}

extern "C" void* fn_80116BE8(char* p) {
    fn_8010E074(p);
    *(void**)p = lbl_8049D940;
    *(s32*)(p + 0x230) = 0;
    *(u8*)(p + 0x234) = 0;
    fn_801D267C(p + 0x238);
    fn_801D267C(p + 0x270);
    fn_801EB950(p + 0x2a8);
    *(s32*)(p + 0x314) = 0;
    *(s32*)(p + 0x318) = 0;
    *(s32*)(p + 0x32c) = 0;
    *(s32*)(p + 0x31c) = 0;
    *(s32*)(p + 0x320) = 0;
    *(s32*)(p + 0x324) = 0;
    *(s32*)(p + 0x328) = 0;
    return p;
}

// The compiler initializes the nine shared JAS memory pools and registers their destructors.
void __sinit_DMGF_801158B8_cpp(void) {}

