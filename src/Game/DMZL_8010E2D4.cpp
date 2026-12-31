#include "types.h"
#include "JSystem/JMath/JMath.h"
extern const f32 lbl_8053C580;
static inline f32 DMZLAngle(f32 x, f32 y) {
    f32 angle = JMath::atanTable_.atan2_(x,y);
    angle *= lbl_8053C580;
    return angle;
}
static inline s32 DMZLElapsed(void* manager,const char* table) {
    return *(s32*)((u8*)manager+8)-*(const s32*)(table+0x84);
}
#include "Game/SinitPoolChain.h"
#define GAME_ACTOR_USE_SDK_VEC
#include "Game/Actor.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JGeometry/Box.h"
#include "JSystem/JMath/JMath.h"
#include "Game/Camera.h"
extern "C" void* gHud;
extern "C" void* gSoundMgr;
extern "C" void fn_8043A450(void*, s32, s32);
extern "C" void Sound_StartBgm(void*, s32, s32, s32);
extern "C" void* getInstance__10ScreenFadeFv(void);
extern "C" void fn_80119998(void*,s32,s32,s32,s32,s32,s32,s32);
extern "C" void AreaManager_SetDestination(void*,s32,s32);
extern "C" void fn_802DA8DC(void*);
extern "C" Vec* fn_8023E604(s32);
extern "C" s32 fn_8023CBC0(s32);
extern "C" void SetPlayerPoseAtPosition(s32,void*,u16,s32,s32,s32,s32);
extern const s32 lbl_8053C548[2];
extern const f32 lbl_8053C588;
extern const f32 lbl_8053C5A4;
extern const f32 lbl_8053C5A8;
extern const f32 lbl_8053C5AC;
extern const f32 lbl_8053C5B0;
extern const f32 lbl_8053C5B4;
extern const f32 lbl_8053C5B8;
extern const f32 lbl_8053C5BC;
extern const f32 lbl_8053C5C0;
extern const f32 lbl_8053C5C4;

extern "C" void AnmSeqCtrl_SetSeq(void*, s32, s32, s32);
extern "C" void AnmSeqCtrl_SetFrame(void*, f32);
extern "C" void DMZL_UpdateLateCutsceneCamera(u8*);
extern "C" void Players_RegisterArea(void*, s32, s32);
extern "C" void fn_8022FF8C(s32, void*, s32, s32, s32, s32);
extern "C" u8 Talk_IsFinished(s32, s32);
extern "C" u8 Talk_PollMessageDone(s32);
extern "C" void Talk_TryFinish(s32);
extern "C" u8 fn_801D208C(void*);
extern "C" void Actor_FindNearestPlayer(void*, s32, u16*, s32*, f32*, s32*, s32, s32);
extern "C" void Players_OfferInteractionInArea(void*, s32, s32, s32, s32);
extern "C" u8 fn_802300EC(s32);
extern "C" u8 Player_IsEnabled(s32);
extern "C" u8 Msg_OpenMessage(s32, s32, s32, s32, void*, s32);
extern "C" s32 Player_GetFacingByIndex(s32);
extern "C" s32 GetOppositeDir(s32);
extern "C" void fn_80230C6C(s32);
extern const f32 lbl_8053C5E8;
extern const f32 lbl_8053C5EC;
extern const f32 lbl_8053C564;
extern const f32 lbl_8053C5F0;
extern const f32 lbl_8053C5F4;
extern const f32 lbl_8053C5F8;


typedef f32 Mtx[3][4];
typedef struct MtxBox {
    Mtx m;
} MtxBox;
extern "C" void PSMTXTrans(Mtx m, f32 xT, f32 yT, f32 zT);
extern "C" void PSMTXConcat(const Mtx a, const Mtx b, Mtx ab);
extern "C" void PSMTXCopy(const Mtx src, Mtx dst);
extern const f32 lbl_8053C550;
extern const f32 lbl_8053C55C;
extern const f32 lbl_8053C5C8;
extern const f32 lbl_8053C5CC;
extern const f32 lbl_8053C5D0;
extern "C" void* fn_801902C0(void);
extern const f32 lbl_8053C554;
extern const f32 lbl_8053C570;
extern const f32 lbl_8053C58C;
extern const f32 lbl_8053C590;
extern const f32 lbl_8053C59C;
extern "C" void Actor_PlaySound(void*, s32, s32);
extern "C" void* SpawnParticleEffect(u32, void*, f32, s32, s32, s32, s32, s32, s32);
extern "C" void* fn_801C0D70(void);
extern "C" void fn_801C11A4(void);
extern "C" void fn_801C115C(void);
extern "C" void DemoState_PauseClock(void);
extern "C" void fn_80118384(void);
extern "C" void DemoState_ResumeClock(void);
extern "C" void PlayerMgr_OfferInteraction(s32, s32, s32, s32, s32);
extern "C" s32 Talk_GetRequestingPlayer(void*);
extern "C" u8 fn_8038BD08(s32, s32, s32, void*, s32);
extern "C" void setRoomSwitch(void*, s32, s32, s32);

extern "C" void fn_8010DF58(void* this_);
extern "C" void fn_8010DF78(void* this_);
extern "C" void fn_8010F7EC(u8*, s32);
extern "C" void fn_80110E9C(u8*);
extern "C" void fn_8011093C(void*);
extern "C" void fn_801D1C18(void*);
extern "C" void fn_8010F4DC(u8* this_);
extern "C" void fn_8010E7E8(void*, s32);
extern "C" void fn_8010E2D4(void*, s32);
extern "C" void fn_8010F668(f32 m[3][4], f32 axis[3], f32 angle);
extern "C" void* GetDemoState(void);
extern "C" void* DemoState_FindActor(void* list, void* it, u32 tag);
static inline void* DMZLFind(void* first, u32 tag) {
    return DemoState_FindActor(GetDemoState(), first, tag);
}
static inline void* DMZLFindTag(u32 tag) {
    void* first = *(void**)((u8*)GetDemoState() + 0x10);
    return DemoState_FindActor(GetDemoState(), first, tag);
}
extern "C" void ReleaseEmitter(void*);
extern "C" void __dt__13Base_8010E074Fv(void*, s32);
extern "C" void __dl__FPv(void*);
extern "C" char lbl_8049D208[];
extern "C" char lbl_8049CC34[];
extern char lbl_8046464C[];
extern char lbl_80464660[];
extern const f32 lbl_8053C560;
struct JMathSinCos { f32 sin; f32 cos; };
extern "C" const JMathSinCos sincosTable___5JMath[];

struct SwbmDrawParam {
    SwbmDrawParam() : m40(-1), m44(-1) {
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
extern "C" void Actor_DrawSobSprite(void* this_, const char* name, s32 idx, SwbmDrawParam* prm, s32 a, s32 b, s32 c, f32 s0, f32 s1);

/* Sprite animation player (AnmSeqCtrl in tu_801D1C18.cpp). */
struct DmzlAnim {
    /* 0x00 */ void* mSeqs;
    /* 0x04 */ s32 mSeqNum;
    /* 0x08 */ s32 mCurSeq;
    /* 0x0C */ u8 _pad0C[0x30 - 0x0C];
    /* 0x30 */ f32 mRate;
    /* 0x34 */ f32 mFrame;
};

/* Sequences 6 + direction show Zelda standing and facing that way. */
enum { DMZL_ANM_STAND = 6 };

/* DmzlActor::mState. Most states are steps of a cutscene and are only numbered. */
enum DmzlState {
    DMZL_STATE_WAIT_TALK = 1,   /* faces the first player when close, until someone talks to her */
    DMZL_STATE_TALKING = 2,
    DMZL_STATE_STEP_ASIDE = 41,
    DMZL_STATE_ASIDE = 61,      /* stands beside her starting position */
    DMZL_STATE_IDLE = 62
};

// PAL adds a word before the demo state and 0x100 bytes before the position vectors.
#if defined(VERSION_G4SP01)
#define DMZL_OFFSET(offset) ((offset) + ((offset) < 0x27c ? 4 : 0x104))
#else
#define DMZL_OFFSET(offset) (offset)
#endif

/* Actor 'DMZL': Zelda in the cutscenes. */
struct DmzlActor {
    /* 0x000 */ void* mVtable;
    /* 0x004 */ s32 mRoomId;
    /* 0x008 */ u32 field_08;
    /* 0x00C */ JGeometry::TVec3<f32> mPos;
    /* 0x018 */ u8 _pad18[0x24 - 0x18];
    /* 0x024 */ JGeometry::TVec3<f32> mHomePos;
    /* 0x030 */ u8 _pad30[0x60 - 0x30];
    /* 0x060 */ JGeometry::TBox2<f32> mBounds;  /* relative to mPos */
    /* 0x070 */ u8 _pad70[0x98 - 0x70];
    /* 0x098 */ s32 mFacing;
    /* 0x09C */ u8 _pad9C[0x198 - 0x9C];
    /* 0x198 */ s32 mHandle;                    /* this actor's handle in the actor pool */
    /* 0x19C */ u8 _pad19C[DMZL_OFFSET(0x230) - 0x19C];
    /* 0x230 */ u8 field_230;
    /* 0x231 */ u8 mCheckPlayers;               /* pass the bounds to Players_RegisterArea every frame */
    /* 0x234 */ s32 mType;                      /* which cutscenes she plays in, 0-3 */
    /* 0x238 */ s32 mState;                     /* DmzlState */
    /* 0x23C */ s32 mTalkingPlayer;             /* -1 = none */
    /* 0x240 */ u8 _pad240[0x24C - 0x240];
    /* 0x24C */ s32 field_24C;
    /* 0x250 */ s32 mAsideFlag;                 /* stage flag set once she has stepped aside */
    /* 0x254 */ s32 mSceneFlag;                 /* stage flag set by states 21 and 22 */
    /* 0x258 */ u8 _pad258[0x264 - 0x258];
    /* 0x264 */ s32 field_264;
    /* 0x268 */ u8 _pad268[0x274 - 0x268];
    /* 0x274 */ f32 mViewHalfHeight;            /* of the area the camera shows */
    /* 0x278 */ f32 mViewOffsetY;
    /* 0x27C */ u8 _pad27C[DMZL_OFFSET(0x2F4) - DMZL_OFFSET(0x278) - sizeof(f32)];
    /* 0x2F4 */ DmzlAnim mAnim;
};

extern "C" void* fn_8010FA84(u8* this_) {
    return *(void**)(this_ + DMZL_OFFSET(0x238));
}

extern char lbl_80464550[];
extern "C" void fn_8010F478(u8* this_, s32 param_2);
extern "C" void fn_8010FA8C(u8* this_) {
    void* a = GetDemoState();
    s32 state = *(s32*)(this_ + DMZL_OFFSET(0x234));
    s32 v = *(s32*)((u8*)a + 8);
    switch (state) {
    case 0:
        a = GetDemoState();
        if (*(s32*)((u8*)a + 4) == 0) {
            if (v == *(s32*)(lbl_80464550 + 0xc)) {
                fn_8010F478(this_, 3);
            } else if (v == *(s32*)(lbl_80464550 + 0x10)) {
                fn_8010F478(this_, 4);
            } else if (v == *(s32*)(lbl_80464550 + 0x14)) {
                fn_8010F478(this_, 5);
            } else if (v == *(s32*)(lbl_80464550 + 0x18)) {
                fn_8010F478(this_, 6);
            } else if (v == *(s32*)(lbl_80464550 + 0x1c)) {
                fn_8010F478(this_, 7);
            } else if (v == *(s32*)(lbl_80464550 + 0x20)) {
                fn_8010F478(this_, 8);
            } else if (v == *(s32*)(lbl_80464550 + 0x24)) {
                fn_8010F478(this_, 9);
            } else if (v == *(s32*)(lbl_80464550 + 0x28)) {
                fn_8010F478(this_, 0xa);
            } else if (v == *(s32*)(lbl_80464550 + 0x2c)) {
                fn_8010F478(this_, 0xb);
            } else if (v == *(s32*)(lbl_80464550 + 0x30)) {
                fn_8010F478(this_, 0xc);
            } else if (v == *(s32*)(lbl_80464550 + 0x34)) {
                fn_8010F478(this_, 0xd);
                fn_8010F478(this_, 0x25);
            }
        }
        break;
    case 1:
        a = GetDemoState();
        if (*(s32*)((u8*)a + 4) == 1) {
            if (v == *(s32*)(lbl_80464550 + 0x38)) {
                fn_8010F478(this_, 0xe);
            } else if (v == *(s32*)(lbl_80464550 + 0x3c)) {
                fn_8010F478(this_, 0xf);
            } else if (v == *(s32*)(lbl_80464550 + 0x40)) {
                fn_8010F478(this_, 0x10);
            } else if (v == *(s32*)(lbl_80464550 + 0x44)) {
                fn_8010F478(this_, 0x11);
            } else if (v == *(s32*)(lbl_80464550 + 0x48)) {
                fn_8010F478(this_, 0x12);
            } else if (v == *(s32*)(lbl_80464550 + 0x4c)) {
                fn_8010F478(this_, 0x13);
            } else if (v == *(s32*)(lbl_80464550 + 0x50)) {
                fn_8010F478(this_, 0x14);
            } else if (v == *(s32*)(lbl_80464550 + 0x54)) {
                fn_8010F478(this_, 0x15);
            } else if (v == *(s32*)(lbl_80464550 + 0x58)) {
                fn_8010F478(this_, 0x16);
            } else if (v == *(s32*)(lbl_80464550 + 0x5c)) {
                fn_8010F478(this_, 0x17);
            } else if (v == *(s32*)(lbl_80464550 + 0x60)) {
                fn_8010F478(this_, 0x18);
            } else if (v == *(s32*)(lbl_80464550 + 0x64)) {
                fn_8010F478(this_, 0x19);
            } else if (v == *(s32*)(lbl_80464550 + 0x68)) {
                fn_8010F478(this_, 0x1a);
            } else if (v == *(s32*)(lbl_80464550 + 0x6c)) {
                fn_8010F478(this_, 0x1b);
            } else if (v == *(s32*)(lbl_80464550 + 0x70)) {
                fn_8010F478(this_, 0x1c);
            } else if (v == *(s32*)(lbl_80464550 + 0x74)) {
                fn_8010F478(this_, 0x1d);
            } else if (v == *(s32*)(lbl_80464550 + 0x78)) {
                fn_8010F478(this_, 0x1e);
            } else if (v == *(s32*)(lbl_80464550 + 0x7c)) {
                fn_8010F478(this_, 0x1f);
            } else if (v == *(s32*)(lbl_80464550 + 0x80)) {
                fn_8010F478(this_, 0x20);
            } else if (v == *(s32*)(lbl_80464550 + 0x84)) {
                fn_8010F478(this_, 0x21);
            } else if (v == *(s32*)(lbl_80464550 + 0x88)) {
                fn_8010F478(this_, 0x22);
            } else if (v == *(s32*)(lbl_80464550 + 0x8c)) {
                fn_8010F478(this_, 0x23);
            } else if (v == *(s32*)(lbl_80464550 + 0x94)) {
                fn_8010F478(this_, 0x3e);
            }
        }
        break;
    case 2:
        a = GetDemoState();
        switch (*(s32*)((u8*)a + 4)) {
        case 0xf:
            if (v == *(s32*)(lbl_80464550 + 0x98)) {
                fn_8010F478(this_, 0x26);
            } else if (v == *(s32*)(lbl_80464550 + 0x9c)) {
                fn_8010F478(this_, 0x27);
            } else if (v == *(s32*)(lbl_80464550 + 0xa0)) {
                fn_8010F478(this_, 0x28);
            } else if (v == *(s32*)(lbl_80464550 + 0xa4)) {
                fn_8010F478(this_, 0x29);
            } else if (v == *(s32*)(lbl_80464550 + 0xa8)) {
                fn_8010F478(this_, 0x2a);
            } else if (v == *(s32*)(lbl_80464550 + 0xac)) {
                fn_8010F478(this_, 0x2b);
            } else if (v == *(s32*)(lbl_80464550 + 0xb0)) {
                fn_8010F478(this_, 0x2c);
            } else if (v == *(s32*)(lbl_80464550 + 0xb4)) {
                fn_8010F478(this_, 0x2d);
            } else if (v == *(s32*)(lbl_80464550 + 0xb8)) {
                fn_8010F478(this_, 0x2e);
            } else if (v == *(s32*)(lbl_80464550 + 0xbc)) {
                fn_8010F478(this_, 0x2f);
            }
            break;
        case 0xe:
            break;
        case 0xd:
            if (v == *(s32*)(lbl_80464550 + 0xc0)) {
                fn_8010F478(this_, 0x30);
            } else if (v == *(s32*)(lbl_80464550 + 0xc8)) {
                fn_8010F478(this_, 0x32);
            } else if (v == *(s32*)(lbl_80464550 + 0xcc)) {
                fn_8010F478(this_, 0x33);
            } else if (v == *(s32*)(lbl_80464550 + 0xd0)) {
                fn_8010F478(this_, 0x34);
            } else if (v == *(s32*)(lbl_80464550 + 0xd4)) {
                fn_8010F478(this_, 0x35);
            } else if (v == *(s32*)(lbl_80464550 + 0xd8)) {
                fn_8010F478(this_, 0x36);
            } else if (v == *(s32*)(lbl_80464550 + 0xdc)) {
                fn_8010F478(this_, 0x37);
            } else if (v == *(s32*)(lbl_80464550 + 0xe0)) {
                fn_8010F478(this_, 0x38);
            } else if (v == *(s32*)(lbl_80464550 + 0xe4)) {
                fn_8010F478(this_, 0x39);
            } else if (v == *(s32*)(lbl_80464550 + 0xe8)) {
                fn_8010F478(this_, 0x3a);
            } else if (v == *(s32*)(lbl_80464550 + 0xec)) {
                fn_8010F478(this_, 0x3b);
            } else if (v == *(s32*)(lbl_80464550 + 0xf0)) {
                fn_8010F478(this_, 0x3c);
            } else if (v == *(s32*)(lbl_80464550 + 0xf4)) {
                fn_8010F478(this_, 0x3d);
            }
            break;
        }
        break;
    }
}

extern "C" void fn_80110198(u8* this_) {
    fn_8010DF58(this_);
    if (this_[DMZL_OFFSET(0x230)] == 0) {
        if (*(s32*)(this_ + DMZL_OFFSET(0x2fc)) >= 0x13) {
            fn_8010F7EC(this_, 0x21b);
        } else if (*(s32*)(this_ + DMZL_OFFSET(0x2fc)) >= 0xf) {
            fn_8010F7EC(this_, 0x274);
        } else {
            fn_8010F7EC(this_, 0x9b);
        }
    }
}

extern "C" void Camera_AddFocusPoint(void* p, void* q);
extern "C" u8* gGraphicsMgr;
extern "C" Vec* GetPlayerPosition(s32);
extern "C" s32 ApproachByStep(f32*, f32, f32);
extern const f32 lbl_8053C598;
extern const f32 lbl_8053C5D8;
extern const f32 lbl_8053C5DC;
extern const f32 lbl_8053C5E0;
extern const f32 lbl_8053C5E4;
extern const f32 lbl_8053C594;
extern const f32 lbl_8053C5A0;

static inline f32 DMZLShiftY(f32 y, const f32 offset) { y += offset; return y; }
static inline void DMZLSetBox(const f32 x0, const f32 y0, const f32 x1, const f32 y1, const f32 offset = lbl_8053C550, const f32 speed = lbl_8053C5D0) {
    u8* obj = *(u8**)(gGraphicsMgr + 0x24);
    if (obj[0x840] == 0) {
        obj[0x840] = 1;
        *(f32*)(obj + 0x844) = x0;
        *(f32*)(obj + 0x848) = y0;
        *(f32*)(obj + 0x84c) = x1;
        *(f32*)(obj + 0x850) = y1;
        *(f32*)(obj + 0x854) = offset;
        *(f32*)(obj + 0x1d4) = speed;
        *(f32*)(obj + 0x1d8) = speed;
    }
}
static inline void DMZLSetBoxAlt(const f32 x0, const f32 y0, const f32 x1, const f32 y1, const f32 offset = lbl_8053C550, const f32 speed = lbl_8053C5D0) {
    u8* obj = *(u8**)(gGraphicsMgr + 0x24);
    if (obj[0x7f5] == 0) {
        obj[0x7f4] = 1;
        *(s32*)(obj + 0x7f8) = 5;
        *(f32*)(obj + 0x808) = x0;
        *(f32*)(obj + 0x80c) = y0;
        *(f32*)(obj + 0x810) = x1;
        *(f32*)(obj + 0x814) = y1;
        obj[0x7f6] = 0;
    }
}

// Frame Zelda, the whole area, or her starting position according to the cutscene step.
extern "C" void DMZL_UpdateLateCutsceneCamera(u8* actor) {
    DmzlActor* zelda = (DmzlActor*)actor;
    switch (zelda->mState) {
    case 38:
        Camera_AddFocusPoint(*(void**)(gGraphicsMgr + 0x24), (u8*)&zelda->mPos);
        break;
    case 39: case 40: case DMZL_STATE_STEP_ASIDE: {
        (*(Camera**)(gGraphicsMgr + 0x24))->mUseDemoPreset = 1;
        DMZLSetBoxAlt(zelda->mPos.x, zelda->mPos.y + zelda->mViewOffsetY - zelda->mViewHalfHeight,
                       zelda->mPos.x, zelda->mViewHalfHeight + (zelda->mPos.y + zelda->mViewOffsetY));
        break;
    }
    case 42: case 43: case 44: {
        (*(Camera**)(gGraphicsMgr + 0x24))->mUseDemoPreset = 1;
        DMZLSetBoxAlt(zelda->mPos.x, zelda->mPos.y + zelda->mViewOffsetY - zelda->mViewHalfHeight,
                       zelda->mPos.x, zelda->mViewHalfHeight + (zelda->mPos.y + zelda->mViewOffsetY));
        break;
    }
    case 45: case 46: case 47: {
        Camera* camera = *(Camera**)(gGraphicsMgr + 0x24);
        if (camera->mTargetRequested == 0) {
            camera->mShowWholeArea = 1;
        }
        break;
    }
    case 48: case 49: case 50: case 51: case 52: {
        (*(Camera**)(gGraphicsMgr + 0x24))->mUseDemoPreset = 1;
        DMZLSetBox(zelda->mPos.x, zelda->mPos.y - zelda->mViewHalfHeight,
                       zelda->mPos.x, zelda->mPos.y + zelda->mViewHalfHeight);
        break;
    }
    case 53: case 54: case 55: case 56: case 57: case 58: {
        *(u8*)(*(u8**)(gGraphicsMgr + 0x24) + 0x17c) = 1;
        (*(Camera**)(gGraphicsMgr + 0x24))->mUseDemoPreset = 1;
        JGeometry::TVec3<f32> focus;
        JGeometry::setTVec3f(&zelda->mHomePos.x, &focus.x);
        focus.y += zelda->mViewOffsetY;
        DMZLSetBoxAlt(focus.x, focus.y - zelda->mViewHalfHeight, focus.x, focus.y + zelda->mViewHalfHeight);
        break;
    }
    case 59: case 60:
        Camera_AddFocusPoint(*(void**)(gGraphicsMgr + 0x24), (u8*)&zelda->mPos);
        break;
    }
}

extern "C" void fn_80110454(u8* cutsceneActor) {
    // Set the camera framing for each cutscene phase, then initialize its tracking target.
    Actor* actor = (Actor*)cutsceneActor;
    switch (*(s32*)(cutsceneActor + DMZL_OFFSET(0x238))) {
    case 3: case 4: case 5: {
        *(u8*)(*(u8**)(gGraphicsMgr + 0x24) + 0x179) = 1;

        JGeometry::TVec3<f32> focusPosition = *GetPlayerPosition(0);
        focusPosition.y = DMZLShiftY(focusPosition.y, lbl_8053C5D8);
        DMZLSetBox(focusPosition.x, focusPosition.y - 96.0f, focusPosition.x, 96.0f + focusPosition.y);
        break;
    }
    case 6: case 7: {
        *(u8*)(*(u8**)(gGraphicsMgr + 0x24) + 0x179) = 1;

        JGeometry::TVec3<f32> focusPosition = *GetPlayerPosition(0);
        focusPosition.y = DMZLShiftY(focusPosition.y, *(f32*)(cutsceneActor + DMZL_OFFSET(0x278)));
        DMZLSetBoxAlt(focusPosition.x, focusPosition.y - 96.0f, focusPosition.x, 96.0f + focusPosition.y);
        break;
    }
    case 8: case 9: case 10: {
        *(u8*)(*(u8**)(gGraphicsMgr + 0x24) + 0x179) = 1;

        JGeometry::TVec3<f32> focusPosition = *GetPlayerPosition(0);
        ApproachByStep((f32*)(cutsceneActor + DMZL_OFFSET(0x278)), lbl_8053C5D8, lbl_8053C550);
        focusPosition.y = DMZLShiftY(focusPosition.y, *(f32*)(cutsceneActor + DMZL_OFFSET(0x278)));
        DMZLSetBoxAlt(focusPosition.x, focusPosition.y - 96.0f, focusPosition.x, 96.0f + focusPosition.y);
        break;
    }
    case 11: case 12: case 13:
        *(u8*)(*(u8**)(gGraphicsMgr + 0x24) + 0x179) = 1;

        *(u8*)(*(u8**)(gGraphicsMgr + 0x24) + 0x17d) = 1;

        break;
    case 14: case 15: {
        *(u8*)(*(u8**)(gGraphicsMgr + 0x24) + 0x17c) = 1;

        *(u8*)(*(u8**)(gGraphicsMgr + 0x24) + 0x179) = 1;

        JGeometry::TVec3<f32> focusPosition = actor->field_24;
        focusPosition.y += lbl_8053C5A0;
        DMZLSetBox(focusPosition.x, focusPosition.y - 180.0f, focusPosition.x, 180.0f + focusPosition.y);
        break;
    }
    case 16: case 17: case 18: {
        *(u8*)(*(u8**)(gGraphicsMgr + 0x24) + 0x179) = 1;

        DMZLSetBox(actor->field_24.x, actor->field_24.y - 80.0f, actor->field_24.x, 80.0f + actor->field_24.y);
        break;
    }
    case 19: {
        *(u8*)(*(u8**)(gGraphicsMgr + 0x24) + 0x179) = 1;

        DMZLSetBox(*(f32*)(cutsceneActor + DMZL_OFFSET(0x2d0)), *(f32*)(cutsceneActor + DMZL_OFFSET(0x2d4)) - 80.0f, *(f32*)(cutsceneActor + DMZL_OFFSET(0x2d0)), 80.0f + *(f32*)(cutsceneActor + DMZL_OFFSET(0x2d4)));
        break;
    }
    case 20: {
        *(u8*)(*(u8**)(gGraphicsMgr + 0x24) + 0x179) = 1;

        JGeometry::TVec3<f32> focusPosition = actor->mPos;
        focusPosition.y += lbl_8053C5E4;
        DMZLSetBox(focusPosition.x, focusPosition.y - 130.0f, focusPosition.x, 130.0f + focusPosition.y);
        break;
    }
    case 21: case 22: case 23: {
        *(u8*)(*(u8**)(gGraphicsMgr + 0x24) + 0x179) = 1;

        JGeometry::TVec3<f32> focusPosition = actor->mPos;
        focusPosition.y += lbl_8053C5E4;
        DMZLSetBoxAlt(focusPosition.x, focusPosition.y - 130.0f, focusPosition.x, 130.0f + focusPosition.y);
        break;
    }
    case 24: case 25: case 26: case 27: case 28: {
        u8* camera = *(u8**)(gGraphicsMgr + 0x24);
        if (camera[0x179] == 0) {
            camera[0x17a] = 1;
            camera[0x179] = 0;
        }
        Camera_AddFocusPoint(*(void**)(gGraphicsMgr + 0x24), &actor->mPos);
        camera = *(u8**)(gGraphicsMgr + 0x24);
        if (camera[0x840] == 0) {
            camera[0x840] = 1;
            f32 x = actor->mPos.x;
            *(f32*)(camera + 0x84c) = x;
            *(f32*)(camera + 0x844) = x;
            f32 y = actor->mPos.y;
            *(f32*)(camera + 0x850) = y;
            *(f32*)(camera + 0x848) = y;
            *(f32*)(camera + 0x854) = lbl_8053C550;
            *(f32*)(camera + 0x1d4) = lbl_8053C5D0;
            *(f32*)(camera + 0x1d8) = lbl_8053C5D0;
        }
        break;
    }
    }
}

// Per-frame update of a type 2 DMZL (Zelda): moves the camera, then runs the current state. In the
// cutscene states she waits for the message to be closed, moves or changes animation; otherwise she
// faces the first player when they are close and talks to whoever speaks to her.
extern "C" void fn_8011093C(void* this_) {
    JGeometry::TBox2<f32> bounds;
    JGeometry::TVec3<f32> messagePosArg;
    JGeometry::TVec3<f32> messagePos;
    JGeometry::TBox2<f32> talkBounds;
    f32 distance;
    s32 nearestPlayer;
    s32 direction;
    u16 angle;
    s32 i;
    s32 talker;
    DmzlActor* self = (DmzlActor*)this_;
    bounds.set(self->mBounds);
    bounds.addPos(*(JGeometry::TVec2<f32>*)&self->mPos);
    if (self->mCheckPlayers) Players_RegisterArea(&bounds, self->mRoomId, self->mHandle);
    DMZL_UpdateLateCutsceneCamera((u8*)self);
    switch ((u32)self->mState) {
    case DMZL_STATE_TALKING:
        fn_8022FF8C(self->mTalkingPlayer, &bounds, self->mRoomId, self->mHandle, 1, 0);
        if (Talk_IsFinished(self->mTalkingPlayer, self->mHandle)) {
            self->mTalkingPlayer = -1;
            switch (self->mType) {
            case 0: case 1: fn_8010E7E8(self, DMZL_STATE_ASIDE); break;
            case 2: fn_8010E2D4(self, DMZL_STATE_ASIDE); break;
            case 3: break;
            }
            self->mState = DMZL_STATE_ASIDE;
        }
        break;
    case 13:
        PlayerMgr_OfferInteraction(0, self->mRoomId, self->mHandle, 1, 0);
        if (Talk_PollMessageDone(0)) {
            Talk_TryFinish(0);
            GetDemoState();
            DemoState_ResumeClock();
        }
        break;
    case 14:
        ApproachByStep(&self->mPos.z, lbl_8053C554, lbl_8053C5E8);
        ApproachByStep(&self->mViewHalfHeight, lbl_8053C5EC, lbl_8053C564);
        if (fn_801D208C(&self->mAnim)) {
            AnmSeqCtrl_SetSeq(&self->mAnim, 19, 2, 0);
            AnmSeqCtrl_SetFrame(&self->mAnim, lbl_8053C55C);
        }
        break;
    case 19:
        PlayerMgr_OfferInteraction(0, self->mRoomId, self->mHandle, 1, 0);
        if (Talk_PollMessageDone(0)) {
            Talk_TryFinish(0);
            GetDemoState();
            DemoState_ResumeClock();
        }
        break;
    case 25:
        PlayerMgr_OfferInteraction(0, self->mRoomId, self->mHandle, 1, 0);
        if (Talk_PollMessageDone(0)) {
            Talk_TryFinish(0);
            GetDemoState();
            DemoState_ResumeClock();
        }
        break;
    case 26:
        if (ApproachByStep(&self->mPos.z, self->mHomePos.z, lbl_8053C5F0) == 0 && self->mAnim.mCurSeq == 19) {
            AnmSeqCtrl_SetSeq(&self->mAnim, 23, 0, 0);
            AnmSeqCtrl_SetFrame(&self->mAnim, lbl_8053C55C);
        }
        if (fn_801D208C(&self->mAnim) && self->mAnim.mCurSeq == 23) {
            AnmSeqCtrl_SetSeq(&self->mAnim, 25, 0, 0);
            AnmSeqCtrl_SetFrame(&self->mAnim, lbl_8053C55C);
        }
        break;
    case 28:
        PlayerMgr_OfferInteraction(0, self->mRoomId, self->mHandle, 1, 0);
        if (Talk_PollMessageDone(0)) {
            Talk_TryFinish(0);
            GetDemoState();
            DemoState_ResumeClock();
        }
        break;
    case 29:
        ApproachByStep(&self->mViewOffsetY, lbl_8053C5F4, lbl_8053C5F8);
        ApproachByStep(&self->mViewHalfHeight, lbl_8053C594, lbl_8053C560);
        break;
    case DMZL_STATE_STEP_ASIDE:
        ApproachByStep(&self->mPos.x, lbl_8053C59C + self->mHomePos.x, lbl_8053C58C);
        break;
    case DMZL_STATE_WAIT_TALK:
        Actor_FindNearestPlayer(self, self->mHandle, &angle, &direction, &distance, &nearestPlayer, 0, 2);
        s32 facing = direction;
        if (facing >= 0 && !(distance > lbl_8053C5E0) && facing >= 0) {
            self->mFacing = facing;
            s32 standSeq = facing + DMZL_ANM_STAND;
            if (standSeq != self->mAnim.mCurSeq) {
                AnmSeqCtrl_SetSeq(&self->mAnim, standSeq, 2, 0);
                AnmSeqCtrl_SetFrame(&self->mAnim, lbl_8053C55C);
            }
        }
        talkBounds.set(self->mBounds);
        talkBounds.addPos(*(JGeometry::TVec2<f32>*)&self->mPos);
        Players_OfferInteractionInArea(&talkBounds, self->mRoomId, self->mHandle, 1, 0);
        talker = Talk_GetRequestingPlayer((void*)self->mHandle);
        if (talker < 0 || talker >= 4) { talker = -1; goto checked; }
        if (!fn_802300EC(talker)) { talker = -1; goto checked; }
        if (!Player_IsEnabled(talker)) { talker = -1; goto checked; }
        messagePos = self->mPos;
        messagePos.y += lbl_8053C570;
        s32 handle = self->mHandle;
        s32 room = self->mRoomId;
        messagePosArg = messagePos;
        if (!Msg_OpenMessage(talker, 0x2d2, handle, room, &messagePosArg, 0x20)) { talker = -1; goto checked; }
        self->mTalkingPlayer = talker;
        s32 talkSeq = GetOppositeDir(Player_GetFacingByIndex(self->mTalkingPlayer)) + DMZL_ANM_STAND;
        AnmSeqCtrl_SetSeq(&self->mAnim, talkSeq, 2, 0);
        AnmSeqCtrl_SetFrame(&self->mAnim, lbl_8053C55C);
        for (i = 0; i < 4; i++) fn_80230C6C(i);
    checked:
        if (talker >= 0) {
            switch (self->mType) {
            case 0: case 1: fn_8010E7E8(self, DMZL_STATE_TALKING); break;
            case 2: fn_8010E2D4(self, DMZL_STATE_TALKING); break;
            case 3: break;
            }
            self->mState = DMZL_STATE_TALKING;
        }
        break;
    case DMZL_STATE_IDLE:
        break;
    }
}

extern "C" void DemoState_TryStart(void*,s32);
extern const f32 lbl_8053C558;
extern const f32 lbl_8053C574;
extern const f32 lbl_8053C578;
extern const f32 lbl_8053C57C;
extern const f32 lbl_8053C580;
extern const f32 lbl_8053C584;
extern "C" void fn_80110E9C(u8* this_) {
JGeometry::TVec3<f32>* v;
s32 j;
s32 i;
JGeometry::TBox2<f32> box;
JGeometry::TVec3<f32> argPos,pos;
JGeometry::TBox2<f32> box2;
JGeometry::TVec3<f32> a,b,c,d,e,f,g;
f32 dist;
s32 out,quad;
u16 angle;
f32 zero,dz;
f32 sine,speed;
s32 result,kind;
register u8* p=this_;
box.set(*(const JGeometry::TBox2<f32>*)(p+0x60));box.addPos(*(JGeometry::TVec2<f32>*)(p+0xc));
if(*(s32*)(p+DMZL_OFFSET(0x238))==1 || *(s32*)(p+DMZL_OFFSET(0x238))==2)Players_RegisterArea(&box,*(s32*)(p+4),*(s32*)(p+0x198));
fn_80110454(p);
switch(*(u32*)(p+DMZL_OFFSET(0x238))){
case 1:
Sound_StartBgm(gSoundMgr,0x100000e,0,0);
if(*(s32*)(p+DMZL_OFFSET(0x234))==1){DemoState_TryStart(GetDemoState(),1);break;}
if(*(s32*)(p+DMZL_OFFSET(0x234))==0){DemoState_TryStart(GetDemoState(),0);break;}
kind=0;
if(*(s32*)(p+DMZL_OFFSET(0x234))!=1){
Actor_FindNearestPlayer(p,*(s32*)(p+0x198),&angle,&quad,&dist,&out,0,2);
s32 value=quad;
if(value>=0 && !(dist>lbl_8053C5E0) && value>=0){*(s32*)(p+0x98)=value;s32 n=value+6;if(n!=*(s32*)(p+DMZL_OFFSET(0x2fc))){AnmSeqCtrl_SetSeq(p+DMZL_OFFSET(0x2f4),n,2,0);AnmSeqCtrl_SetFrame(p+DMZL_OFFSET(0x2f4),lbl_8053C55C);}}
}else{kind=1;}
s32 effect=lbl_8053C548[*(s32*)(p+DMZL_OFFSET(0x234))];
box2.set(*(JGeometry::TBox2<f32>*)(p+0x60));box2.addPos(*(JGeometry::TVec2<f32>*)(p+0xc));
Players_OfferInteractionInArea(&box2,*(s32*)(p+4),*(s32*)(p+0x198),1,kind);
result=Talk_GetRequestingPlayer(*(void**)(p+0x198));
if(result<0 || result>=4){result=-1;goto checked;}
if(!fn_802300EC(result)){result=-1;goto checked;}
if(!Player_IsEnabled(result)){result=-1;goto checked;}
pos=*(JGeometry::TVec3<f32>*)(p+0xc);pos.y+=lbl_8053C570;
s32 handle=*(s32*)(p+0x198),room=*(s32*)(p+4);argPos=pos;
if(!Msg_OpenMessage(result,effect,handle,room,&argPos,0x20)){result=-1;goto checked;}
*(s32*)(p+DMZL_OFFSET(0x23c))=result;
s32 anim2=GetOppositeDir(Player_GetFacingByIndex(*(s32*)(p+DMZL_OFFSET(0x23c))))+6;
AnmSeqCtrl_SetSeq(p+DMZL_OFFSET(0x2f4),anim2,2,0);AnmSeqCtrl_SetFrame(p+DMZL_OFFSET(0x2f4),lbl_8053C55C);
for(i=0;i<4;i++)fn_80230C6C(i);
checked:if(result>=0){switch (*(s32*)(p+DMZL_OFFSET(0x234))) {case 0: case 1: fn_8010E7E8(p,2);break;case 2:fn_8010E2D4(p,2);break;case 3:break;} *(s32*)(p+DMZL_OFFSET(0x238))=2;}break;
case 2:
fn_8022FF8C(*(s32*)(p+DMZL_OFFSET(0x23c)),&box,*(s32*)(p+4),*(s32*)(p+0x198),1,0);
if(Talk_IsFinished(*(s32*)(p+DMZL_OFFSET(0x23c)),*(s32*)(p+0x198))){
*(s32*)(p+DMZL_OFFSET(0x23c))=-1;
switch(*(s32*)(p+DMZL_OFFSET(0x234))){
case 0:switch (*(s32*)(p+DMZL_OFFSET(0x234))) {case 0: case 1: fn_8010E7E8(p,13);break;case 2:fn_8010E2D4(p,13);break;case 3:break;} *(s32*)(p+DMZL_OFFSET(0x238))=13; switch (*(s32*)(p+DMZL_OFFSET(0x234))) {case 0: case 1: fn_8010E7E8(p,62);break;case 2:fn_8010E2D4(p,62);break;case 3:break;} *(s32*)(p+DMZL_OFFSET(0x238))=62; break;
case 1:break;
default:switch (*(s32*)(p+DMZL_OFFSET(0x234))) {case 0: case 1: fn_8010E7E8(p,1);break;case 2:fn_8010E2D4(p,1);break;case 3:break;} *(s32*)(p+DMZL_OFFSET(0x238))=1;break;
}}break;
case 4:*(f32*)(p+DMZL_OFFSET(0x324))=lbl_8053C550;
if(ApproachByStep((f32*)(p+0x10),GetPlayerPosition(0)->y-lbl_8053C554,lbl_8053C558)==0){AnmSeqCtrl_SetSeq(p+DMZL_OFFSET(0x2f4),2,2,0);AnmSeqCtrl_SetFrame(p+DMZL_OFFSET(0x2f4),lbl_8053C55C);*(f32*)(p+DMZL_OFFSET(0x324))=lbl_8053C550;}break;
case 5:PlayerMgr_OfferInteraction(0,*(s32*)(p+4),*(s32*)(p+0x198),1,0);if(Talk_PollMessageDone(0)){Talk_TryFinish(0);GetDemoState();DemoState_ResumeClock();}break;
case 7:PlayerMgr_OfferInteraction(0,*(s32*)(p+4),*(s32*)(p+0x198),1,0);if(Talk_PollMessageDone(0)){Talk_TryFinish(0);GetDemoState();DemoState_ResumeClock();}break;
case 9:PlayerMgr_OfferInteraction(0,*(s32*)(p+4),*(s32*)(p+0x198),1,0);if(Talk_PollMessageDone(0)){Talk_TryFinish(0);GetDemoState();DemoState_ResumeClock();}break;
case 11:ApproachByStep((f32*)(p+0x10),GetPlayerPosition(0)->y-lbl_8053C5B0,lbl_8053C558);j=0;v=&a;for(;j<4;j++){*v=*(JGeometry::TVec3<f32>*)GetPlayerPosition(j);if(v->y <= *(f32*)(p+DMZL_OFFSET(0x2e0))){v->y=*(f32*)(p+DMZL_OFFSET(0x2e0));((void(*)(s32,void*,s32,s32,s32,s32,s32))SetPlayerPoseAtPosition)(j,v,0x3f,255,-128,-128,1);}else{*v+=*(JGeometry::TVec3<f32>*)(p+DMZL_OFFSET(0x2e8));((void(*)(s32,void*,s32,s32,s32,s32,s32))SetPlayerPoseAtPosition)(j,v,*(s32*)(p+DMZL_OFFSET(0x33c)),255,-128,-128,1);}}break;
case 12:ApproachByStep((f32*)(p+0x10),GetPlayerPosition(0)->y-lbl_8053C5B0,lbl_8053C558);j=0;v=&b;for(;j<4;j++){*v=*(JGeometry::TVec3<f32>*)GetPlayerPosition(j);if(v->y <= *(f32*)(p+DMZL_OFFSET(0x2e0))){v->y=*(f32*)(p+DMZL_OFFSET(0x2e0));((void(*)(s32,void*,s32,s32,s32,s32,s32))SetPlayerPoseAtPosition)(j,v,0x3f,255,-128,-128,1);}else{*v+=*(JGeometry::TVec3<f32>*)(p+DMZL_OFFSET(0x2e8));((void(*)(s32,void*,s32,s32,s32,s32,s32))SetPlayerPoseAtPosition)(j,v,*(s32*)(p+DMZL_OFFSET(0x33c)),255,-128,-128,1);}}break;
case 14:if(*(s32*)((u8*)GetDemoState()+8)>=30){j=0;v=&c;for(;j<4;j++){*v=*(JGeometry::TVec3<f32>*)GetPlayerPosition(j);if(v->y <= *(f32*)(p+DMZL_OFFSET(0x2e0))){v->y=*(f32*)(p+DMZL_OFFSET(0x2e0));((void(*)(s32,void*,s32,s32,s32,s32,s32))SetPlayerPoseAtPosition)(j,v,0x3f,255,-128,-128,1);}else{*v+=*(JGeometry::TVec3<f32>*)(p+DMZL_OFFSET(0x2e8));((void(*)(s32,void*,s32,s32,s32,s32,s32))SetPlayerPoseAtPosition)(j,v,*(s32*)(p+DMZL_OFFSET(0x33c)),255,-128,-128,1);}}*(JGeometry::TVec3<f32>*)(p+0xc)+=*(JGeometry::TVec3<f32>*)(p+DMZL_OFFSET(0x2e8));}break;
case 15:j=0;v=&d;for(;j<4;j++){*v=*(JGeometry::TVec3<f32>*)GetPlayerPosition(j);if(v->y <= *(f32*)(p+DMZL_OFFSET(0x2e0))){v->y=*(f32*)(p+DMZL_OFFSET(0x2e0));((void(*)(s32,void*,s32,s32,s32,s32,s32))SetPlayerPoseAtPosition)(j,v,0x3f,255,-128,-128,1);}else{*v+=*(JGeometry::TVec3<f32>*)(p+DMZL_OFFSET(0x2e8));((void(*)(s32,void*,s32,s32,s32,s32,s32))SetPlayerPoseAtPosition)(j,v,*(s32*)(p+DMZL_OFFSET(0x33c)),255,-128,-128,1);}}*(JGeometry::TVec3<f32>*)(p+0xc)+=*(JGeometry::TVec3<f32>*)(p+DMZL_OFFSET(0x2e8));break;
case 16:j=0;v=&e;for(;j<4;j++){*v=*(JGeometry::TVec3<f32>*)GetPlayerPosition(j);if(v->y <= *(f32*)(p+DMZL_OFFSET(0x2e0))){v->y=*(f32*)(p+DMZL_OFFSET(0x2e0));((void(*)(s32,void*,s32,s32,s32,s32,s32))SetPlayerPoseAtPosition)(j,v,0x3f,255,-128,-128,1);}else{*v+=*(JGeometry::TVec3<f32>*)(p+DMZL_OFFSET(0x2e8));((void(*)(s32,void*,s32,s32,s32,s32,s32))SetPlayerPoseAtPosition)(j,v,*(s32*)(p+DMZL_OFFSET(0x33c)),255,-128,-128,1);}}*(JGeometry::TVec3<f32>*)(p+0xc)+=*(JGeometry::TVec3<f32>*)(p+DMZL_OFFSET(0x2e8));if(*(f32*)(p+0x10)<=*(f32*)(p+0x28)){*(f32*)(p+0x10)=*(f32*)(p+0x28);AnmSeqCtrl_SetSeq(p+DMZL_OFFSET(0x2f4),2,2,0);AnmSeqCtrl_SetFrame(p+DMZL_OFFSET(0x2f4),lbl_8053C55C);}break;
case 17:PlayerMgr_OfferInteraction(0,*(s32*)(p+4),*(s32*)(p+0x198),1,0);if(Talk_PollMessageDone(0)){Talk_TryFinish(0);GetDemoState();DemoState_ResumeClock();}break;
case 18:j=0;v=&f;for(;j<4;j++){*v=*(JGeometry::TVec3<f32>*)GetPlayerPosition(j);if(v->y >= *(f32*)(p+DMZL_OFFSET(0x2e0))){v->y=*(f32*)(p+DMZL_OFFSET(0x2e0));((void(*)(s32,void*,s32,s32,s32,s32,s32))SetPlayerPoseAtPosition)(j,v,0x3f,255,-128,-128,1);}else{*v+=*(JGeometry::TVec3<f32>*)(p+DMZL_OFFSET(0x2e8));((void(*)(s32,void*,s32,s32,s32,s32,s32))SetPlayerPoseAtPosition)(j,v,*(s32*)(p+DMZL_OFFSET(0x33c)),255,-128,-128,1);}}break;
case 21:if(fn_801D208C(p+DMZL_OFFSET(0x2f4))){AnmSeqCtrl_SetSeq(p+DMZL_OFFSET(0x2f4),19,2,0);AnmSeqCtrl_SetFrame(p+DMZL_OFFSET(0x2f4),lbl_8053C55C);}break;
case 26:PlayerMgr_OfferInteraction(0,*(s32*)(p+4),*(s32*)(p+0x198),1,0);if(Talk_PollMessageDone(0)){Talk_TryFinish(0);GetDemoState();DemoState_ResumeClock();Sound_StartBgm(gSoundMgr,0x100001f,1,0);}break;
case 31:PlayerMgr_OfferInteraction(0,*(s32*)(p+4),*(s32*)(p+0x198),1,0);if(Talk_PollMessageDone(0)){Talk_TryFinish(0);GetDemoState();DemoState_ResumeClock();}break;
case 32:switch(*(s32*)(p+DMZL_OFFSET(0x260))){case 0:case 90:case 110:case 130:
switch(*(s32*)(p+DMZL_OFFSET(0x2fc))){case 9:case 11:case 13:AnmSeqCtrl_SetSeq(p+DMZL_OFFSET(0x2f4),10,0,0);break;default:AnmSeqCtrl_SetSeq(p+DMZL_OFFSET(0x2f4),11,0,0);break;}
AnmSeqCtrl_SetFrame(p+DMZL_OFFSET(0x2f4),lbl_8053C55C);break;}
++*(s32*)(p+DMZL_OFFSET(0x260));break;
case 33:s32 elapsed=DMZLElapsed(GetDemoState(),lbl_80464550);f32 t=elapsed;dz=lbl_8053C560-lbl_8053C564*t;zero=lbl_8053C55C;
for(s32 j=0;j<4;j++){g=*(JGeometry::TVec3<f32>*)GetPlayerPosition(j);g.z+=dz;if(g.z<=zero)g.z=zero;else g.y+=lbl_8053C560;((void(*)(s32,void*,s32,s32,s32,s32,s32))SetPlayerPoseAtPosition)(j,&g,0x3f,255,-128,-128,1);}break;
case 35:
*(f32*)(p+DMZL_OFFSET(0x268))+=lbl_8053C578;
ApproachByStep((f32*)(p+DMZL_OFFSET(0x26c)),lbl_8053C560,lbl_8053C57C);
s16 ang=DMZLAngle(*(f32*)(p+DMZL_OFFSET(0x27c))-*(f32*)(p+0xc),*(f32*)(p+DMZL_OFFSET(0x280))-*(f32*)(p+0x10));
sine=JMASSin(ang);speed=*(f32*)(p+DMZL_OFFSET(0x26c));*(f32*)(p+0x3c)=speed*sine;
*(f32*)(p+0x40)=*(f32*)(p+DMZL_OFFSET(0x26c))*JMASCos(ang);
s32 x=ApproachByStep((f32*)(p+0xc),*(f32*)(p+DMZL_OFFSET(0x27c)),*(f32*)(p+0x3c));
s32 y=ApproachByStep((f32*)(p+0x10),*(f32*)(p+DMZL_OFFSET(0x280)),*(f32*)(p+0x40));
ApproachByStep((f32*)(p+DMZL_OFFSET(0x270)),lbl_8053C57C,lbl_8053C584);
bool done;
if(x==0 && y==0)done=true;else done=false;
if(done){switch (*(s32*)(p+DMZL_OFFSET(0x234))) {case 0: case 1: fn_8010E7E8(p,36);break;case 2:fn_8010E2D4(p,36);break;case 3:break;} *(s32*)(p+DMZL_OFFSET(0x238))=36;}break;
case 36:ApproachByStep((f32*)(p+DMZL_OFFSET(0x270)),lbl_8053C55C,lbl_8053C574);break;
case 62:p[0x11d]=0;break;
}}

extern "C" void fn_80111CC0(u8* this_) {
    fn_8010DF78(this_);
    switch (*(s32*)(this_ + DMZL_OFFSET(0x234))) {
    case 0:
    case 1:
        fn_80110E9C(this_);
        break;
    case 2:
        fn_8011093C(this_);
        break;
    case 3:
        break;
    }
    fn_801D1C18(this_ + DMZL_OFFSET(0x2f4));
    fn_801D1C18(this_ + DMZL_OFFSET(0x32c));
    if (this_[DMZL_OFFSET(0x230)] != 0) {
        fn_8010F4DC(this_);
    }
}

#pragma optimization_level 2
#pragma opt_propagation off
extern "C" void fn_80111D44(u8* this_) {
    u32 tag;
    u8** it;
    u8** cursor;
    u8* elem;
    u8* list;
    s32 idx;
    list = (u8*)GetDemoState();
    it = (u8**)DemoState_FindActor(list, *(void**)(list + 0x10), 0x444d474c);
    if (it != *(u8***)((u8*)GetDemoState() + 0x14)) {
        *(JGeometry::TVec3<f32>*)(this_ + DMZL_OFFSET(0x27c)) = *(JGeometry::TVec3<f32>*)(*it + 0xc);
    }
    cursor = *(u8***)((u8*)GetDemoState() + 0x10);
    tag = 0x444d0000;
    do {
        cursor = (u8**)DemoState_FindActor(GetDemoState(), cursor, tag + 0x4d44);
        if (cursor == *(u8***)((u8*)GetDemoState() + 0x14)) {
            break;
        }
        elem = *cursor;
        idx = *(s32*)(elem + 0x234);
        if (idx < 6) {
            *(JGeometry::TVec3<f32>*)(this_ + DMZL_OFFSET(0x288) + idx * 12) = *(JGeometry::TVec3<f32>*)(elem + 0xc);
            cursor++;
        }
    } while (cursor != *(u8***)((u8*)GetDemoState() + 0x14));
    *(JGeometry::TVec3<f32>*)(this_ + DMZL_OFFSET(0x2d0)) = *(JGeometry::TVec3<f32>*)(this_ + 0xc);
}
#pragma opt_propagation reset
#pragma optimization_level reset
extern "C" void fn_8010DF98(void*);
extern "C" void AnmSeqCtrl_SetSequenceTable(void*, void*, s32);
extern "C" void AnmSeqCtrl_SetSeq(void*, s32, s32, s32);
extern "C" void AnmSeqCtrl_SetFrame(void*, f32);
extern "C" void* GetAreaManager(void);
extern "C" u8 isRoomSwitchSet(void*, s32);
extern "C" char lbl_8049D1A0[];
extern "C" void* lbl_80539EF8;
extern "C" const f32 lbl_8053C55C;
extern "C" void fn_80111E38(u8* this_) {
    fn_8010DF98(this_);
    *(u32*)(this_ + DMZL_OFFSET(0x234)) = *(u32*)(this_ + 0x90) & 0xff;
    *(u32*)(this_ + DMZL_OFFSET(0x244)) = (*(u32*)(this_ + 0x90) >> 8) & 0xf;
    *(u32*)(this_ + DMZL_OFFSET(0x248)) = (*(u32*)(this_ + 0x90) >> 12) & 0xf;
    *(u32*)(this_ + DMZL_OFFSET(0x254)) = (*(u32*)(this_ + 0x90) >> 17) & 0x1f;
    *(u32*)(this_ + DMZL_OFFSET(0x250)) = (*(u32*)(this_ + 0x90) >> 22) & 0x1f;
    AnmSeqCtrl_SetSequenceTable(this_ + DMZL_OFFSET(0x2f4), lbl_8049D1A0, 0x1a);
    AnmSeqCtrl_SetSeq(this_ + DMZL_OFFSET(0x2f4), 8, 2, 0);
    AnmSeqCtrl_SetFrame(this_ + DMZL_OFFSET(0x2f4), lbl_8053C55C);
    AnmSeqCtrl_SetSequenceTable(this_ + DMZL_OFFSET(0x32c), (void*)&lbl_80539EF8, 2);
    AnmSeqCtrl_SetSeq(this_ + DMZL_OFFSET(0x32c), 0, 2, 0);
    AnmSeqCtrl_SetFrame(this_ + DMZL_OFFSET(0x32c), lbl_8053C55C);
    if (*(s32*)(this_ + DMZL_OFFSET(0x234)) == 2) {
        if (isRoomSwitchSet(GetAreaManager(), *(s32*)(this_ + DMZL_OFFSET(0x250)))) {
            switch (*(s32*)(this_ + DMZL_OFFSET(0x234))) {
            case 0:
            case 1:
                fn_8010E7E8(this_, 0x3d);
                break;
            case 2:
                fn_8010E2D4(this_, 0x3d);
                break;
            case 3:
            default:
                break;
            }
            *(s32*)(this_ + DMZL_OFFSET(0x238)) = 0x3d;
        } else {
            this_[0x11d] = 0;
        }
    }
}

extern "C" void* fn_80111F74(char* p, s16 freeFlag) {
    if (p != 0) {
        *(void**)p = lbl_8049D208;
        ReleaseEmitter(*(void**)(p + DMZL_OFFSET(0x364)));
        *(s32*)(p + DMZL_OFFSET(0x364)) = 0;
        ReleaseEmitter(*(void**)(p + DMZL_OFFSET(0x368)));
        *(s32*)(p + DMZL_OFFSET(0x368)) = 0;
        ReleaseEmitter(*(void**)(p + DMZL_OFFSET(0x36c)));
        *(s32*)(p + DMZL_OFFSET(0x36c)) = 0;
        for (s32 i = 0; i < 4; i++) {
            ReleaseEmitter(*(void**)(p + DMZL_OFFSET(0x370) + i * 4));
            *(s32*)(p + DMZL_OFFSET(0x370) + i * 4) = 0;
            if (i < 2) {
                ReleaseEmitter(*(void**)(p + DMZL_OFFSET(0x380) + i * 4));
                *(s32*)(p + DMZL_OFFSET(0x380) + i * 4) = 0;
            }
        }
        if (p + DMZL_OFFSET(0x32c) != 0) {
            if (p + DMZL_OFFSET(0x350) != 0) {
                *(void**)(p + DMZL_OFFSET(0x350)) = lbl_8049CC34;
            }
        }
        if (p + DMZL_OFFSET(0x2f4) != 0) {
            if (p + DMZL_OFFSET(0x318) != 0) {
                *(void**)(p + DMZL_OFFSET(0x318)) = lbl_8049CC34;
            }
        }
        __dt__13Base_8010E074Fv(p, 0);
        if (freeFlag > 0) {
            __dl__FPv(p);
        }
    }
    return p;
}

extern "C" void* fn_8010E074(void* this_);
extern "C" void fn_801D267C(void* this_);
extern const f32 lbl_8053C55C;
extern const f32 lbl_8053C5FC;
extern const f32 lbl_8053C598;
extern "C" void __ct__Q29JGeometry8TVec3_f_Fv();
extern "C" void __construct_array(void*, void*, void*, long, long);
extern "C" void* fn_80112070(u8* this_) {
    fn_8010E074(this_);
    *(void**)this_ = lbl_8049D208;
    this_[DMZL_OFFSET(0x230)] = 0;
    this_[DMZL_OFFSET(0x231)] = 0;
    *(s32*)(this_ + DMZL_OFFSET(0x234)) = 4;
    *(s32*)(this_ + DMZL_OFFSET(0x238)) = 1;
    *(s32*)(this_ + DMZL_OFFSET(0x23c)) = -1;
    *(s32*)(this_ + DMZL_OFFSET(0x240)) = 0;
    *(s32*)(this_ + DMZL_OFFSET(0x244)) = 0;
    *(s32*)(this_ + DMZL_OFFSET(0x248)) = 0;
    *(s32*)(this_ + DMZL_OFFSET(0x24c)) = 0;
    *(s32*)(this_ + DMZL_OFFSET(0x250)) = 0;
    *(s32*)(this_ + DMZL_OFFSET(0x254)) = 0;
    *(s32*)(this_ + DMZL_OFFSET(0x258)) = 0;
    *(s32*)(this_ + DMZL_OFFSET(0x25c)) = -1;
    *(s32*)(this_ + DMZL_OFFSET(0x260)) = 0;
    *(s32*)(this_ + DMZL_OFFSET(0x264)) = 0;
    *(f32*)(this_ + DMZL_OFFSET(0x268)) = lbl_8053C55C;
    *(f32*)(this_ + DMZL_OFFSET(0x26c)) = lbl_8053C55C;
    *(f32*)(this_ + DMZL_OFFSET(0x270)) = lbl_8053C5FC;
    *(f32*)(this_ + DMZL_OFFSET(0x274)) = lbl_8053C598;
    *(f32*)(this_ + DMZL_OFFSET(0x278)) = lbl_8053C55C;
    __construct_array(this_ + DMZL_OFFSET(0x288), (void*)__ct__Q29JGeometry8TVec3_f_Fv, 0, 0xc, 7);
    fn_801D267C(this_ + DMZL_OFFSET(0x2f4));
    fn_801D267C(this_ + DMZL_OFFSET(0x32c));
    *(s32*)(this_ + DMZL_OFFSET(0x364)) = 0;
    *(s32*)(this_ + DMZL_OFFSET(0x368)) = 0;
    *(s32*)(this_ + DMZL_OFFSET(0x36c)) = 0;
    for (s32 i = 0; i < 4; i++) {
        *(s32*)(this_ + DMZL_OFFSET(0x370) + i * 4) = 0;
        if (i < 2) {
            *(s32*)(this_ + DMZL_OFFSET(0x380) + i * 4) = 0;
        }
    }
    return this_;
}

// Does what a type 2 DMZL (Zelda) has to do once on entering a state: changes her animation, opens the
// state's message, shows an effect or sets up the camera. The caller stores the state itself. When a message
// opens, DemoState_PauseClock pauses the cutscene's clock; DemoState_ResumeClock starts it again and fn_80118384 ends the cutscene.
extern "C" void fn_8010E2D4(void* this_, s32 state) {
    DmzlActor* self = (DmzlActor*)this_;
    switch ((u32)state) {
    case 0:
    case DMZL_STATE_WAIT_TALK:
    case DMZL_STATE_TALKING:
        fn_801C0D70();
        fn_801C11A4();
        break;
    case 3:
    case 4: {
        u8* cutscene = (u8*)GetDemoState();
        cutscene[2] = 1;
        self->mViewHalfHeight = 130.0f;
        self->mViewOffsetY = 24.0f;
        break;
    }
    // Entering one of 5-8 also shows the effects of the states after it.
    case 5:
        SpawnParticleEffect(self->mRoomId, &self->mPos, 1.0f, 0x4d3, 0, 0, 0, 0, 1);
    case 6:
        SpawnParticleEffect(self->mRoomId, &self->mPos, 1.0f, 0x4d4, 0, 0, 0, 0, 1);
    case 7:
        SpawnParticleEffect(self->mRoomId, &self->mPos, 1.0f, 0x4d5, 0, 0, 0, 0, 1);
    case 8:
        SpawnParticleEffect(self->mRoomId, &self->mPos, 1.0f, 0x4d6, 0, 0, 0, 0, 1);
    case 9:
    case 10:
        Actor_PlaySound(self, 0x30079, 0);
        break;
    case 11:
        ((u8*)self)[0x11d] = 1;
        *(u16*)fn_801C0D70() |= 0x800;
        break;
    case 12:
    case 13: {
        Vec messageOffset;
        PlayerMgr_OfferInteraction(0, self->mRoomId, self->mHandle, 1, 0);
        messageOffset.x = 0.0f;
        messageOffset.y = -10.0f;
        messageOffset.z = 0.0f;
        if (fn_8038BD08(0, 0x2d4, self->mRoomId, &messageOffset, 0x4002)) {
            GetDemoState();
            DemoState_PauseClock();
        }
        break;
    }
    case 14:
        AnmSeqCtrl_SetSeq(&self->mAnim, 15, 0, 0);
        AnmSeqCtrl_SetFrame(&self->mAnim, 0.0f);
        break;
    case 15:
    case 16:
        AnmSeqCtrl_SetSeq(&self->mAnim, 21, 0, 0);
        AnmSeqCtrl_SetFrame(&self->mAnim, 0.0f);
        break;
    case 17:
        AnmSeqCtrl_SetSeq(&self->mAnim, 20, 2, 0);
        AnmSeqCtrl_SetFrame(&self->mAnim, 0.0f);
        fn_801C0D70();
        fn_801C115C();
        break;
    case 18:
    case 19: {
        Vec messageOffset;
        PlayerMgr_OfferInteraction(0, self->mRoomId, self->mHandle, 1, 0);
        messageOffset.x = 0.0f;
        messageOffset.y = -10.0f;
        messageOffset.z = 0.0f;
        if (fn_8038BD08(0, 0x2d3, self->mRoomId, &messageOffset, 0x4002)) {
            GetDemoState();
            DemoState_PauseClock();
        }
        break;
    }
    case 20:
        AnmSeqCtrl_SetSeq(&self->mAnim, 19, 2, 0);
        AnmSeqCtrl_SetFrame(&self->mAnim, 0.0f);
        *(u16*)fn_801C0D70() &= ~0x400;
        GetDemoState();
        fn_80118384();
        self->field_264 = 0;
        break;
    case 21:
    case 22: {
        u8* cutscene;
        self->mViewHalfHeight = 96.0f;
        setRoomSwitch(GetAreaManager(), self->mSceneFlag, 1, 0xff);
        cutscene = (u8*)GetDemoState();
        cutscene[2] = 1;
        GetDemoState();
        DemoState_PauseClock();
        break;
    }
    case 23:
        AnmSeqCtrl_SetSeq(&self->mAnim, 20, 2, 0);
        AnmSeqCtrl_SetFrame(&self->mAnim, 0.0f);
        GetDemoState();
        DemoState_ResumeClock();
        break;
    case 24:
    case 25: {
        Vec messageOffset;
        PlayerMgr_OfferInteraction(0, self->mRoomId, self->mHandle, 1, 0);
        Talk_GetRequestingPlayer((void*)self->mHandle);
        messageOffset.x = 0.0f;
        messageOffset.y = 0.0f;
        messageOffset.z = 0.0f;
        fn_8038BD08(0, 0x2d1, self->mRoomId, &messageOffset, 0x22);
        GetDemoState();
        DemoState_PauseClock();
        break;
    }
    case 26:
        AnmSeqCtrl_SetSeq(&self->mAnim, 19, 2, 0);
        AnmSeqCtrl_SetFrame(&self->mAnim, 0.0f);
        *(u16*)fn_801C0D70() &= ~0x1000;
        break;
    case 27:
    case 28: {
        Vec messageOffset;
        PlayerMgr_OfferInteraction(0, self->mRoomId, self->mHandle, 1, 0);
        messageOffset.x = 0.0f;
        messageOffset.y = -10.0f;
        messageOffset.z = 0.0f;
        if (fn_8038BD08(0, 0x2d5, self->mRoomId, &messageOffset, 0x4002)) {
            GetDemoState();
            DemoState_PauseClock();
        }
        break;
    }
    case 29:
        self->field_24C = 0;
        self->mViewHalfHeight = 96.0f;
        self->mViewOffsetY = -16.0f;
        AnmSeqCtrl_SetSeq(&self->mAnim, 13, 0, 0);
        AnmSeqCtrl_SetFrame(&self->mAnim, 0.0f);
        break;
    case 30:
    case 31:
        AnmSeqCtrl_SetSeq(&self->mAnim, 18, 0, 0);
        AnmSeqCtrl_SetFrame(&self->mAnim, 0.0f);
        break;
    case 32:
    case 33:
    case 34:
        ((Actor*)this_)->v10(0xff, 1);
        break;
    case 35:
        AnmSeqCtrl_SetSeq(&self->mAnim, 8, 2, 0);
        AnmSeqCtrl_SetFrame(&self->mAnim, 0.0f);
        break;
    case 36:
    case 37:
        AnmSeqCtrl_SetSeq(&self->mAnim, 0, 2, 0);
        AnmSeqCtrl_SetFrame(&self->mAnim, 0.0f);
        self->mAnim.mRate = 0.5f;
        break;
    case 38:
    case 39:
    case 40:
        AnmSeqCtrl_SetSeq(&self->mAnim, 8, 2, 0);
        AnmSeqCtrl_SetFrame(&self->mAnim, 0.0f);
        self->mAnim.mRate = 1.0f;
        break;
    case DMZL_STATE_STEP_ASIDE:
    case 42:
    case 43:
    case 44:
    case 45:
    case 46:
    case 47:
    case 48:
    case 49:
    case 50:
    case 51:
    case 52:
    case 53:
    case 54:
    case 55:
    case 56:
    case 57:
    case 58:
    case 59:
    case 60:
    case DMZL_STATE_ASIDE:
    case DMZL_STATE_IDLE:
        self->mCheckPlayers = 1;
        setRoomSwitch(GetAreaManager(), self->mAsideFlag, 1, 0xff);
        self->mPos.x = 64.0f + self->mHomePos.x;
        break;
    }
}

// The velocity that covers the way from one point to another in so many frames.
static inline void DMZLSetVelocity(JGeometry::TVec3<f32>* velocity, JGeometry::TVec3<f32>& to,
                                   const JGeometry::TVec3<f32>& from, f32 frames) {
    JGeometry::TVec3<f32> way;
    way = to - from;
    *velocity = JGeometry::TVec3<f32>(way.x / frames, way.y / frames, way.z / frames);
}

// Shows effect 0x33B a little below her position.
static inline void DMZLSpawnEffect33B(u8* p) {
    JGeometry::TVec3<f32> pos;
    JGeometry::setTVec3f((f32*)(p + 0xc), &pos.x);
    pos.y += lbl_8053C590;
    SpawnParticleEffect(*(u32*)(p + 4), &pos, lbl_8053C550, 0x33b, 0, 0, 0, 0, 1);
}

static inline void DMZLBoxCenter(const JGeometry::TBox2<f32>* box, JGeometry::TVec3<f32>& c) {
    f32 y1 = box->f.y;
    f32 x1 = box->f.x;
    f32 half = lbl_8053C58C;
    f32 dx = box->i.x - x1;
    f32 dy = box->i.y - y1;
    dy = half * dy + y1;
    dx = half * dx + x1;
    c.set(dx, dy, 0.0f);
}

// Shows effect 0xC5 in the middle of the camera's area.
static inline void DMZLSpawnEffectAtCenter(u8* p) {
    JGeometry::TBox2<f32> box;
    JGeometry::TVec3<f32> pos;
    u8* camera = (u8*)GetAreaManager();
    *(u32*)&box.i.x = *(u32*)(camera + 0xcc);
    *(u32*)&box.i.y = *(u32*)(camera + 0xd0);
    *(u32*)&box.f.x = *(u32*)(camera + 0xd4);
    *(u32*)&box.f.y = *(u32*)(camera + 0xd8);
    DMZLBoxCenter(&box, pos);
    SpawnParticleEffect(*(u32*)(p + 4), &pos, lbl_8053C550, 0xc5, 0, 0, 0, 0, 1);
}

// Stops the emitter kept at slot and forgets it.
static inline void DMZLStopEffect(void** slot) {
    u8* emitter = (u8*)*slot;
    if (emitter) {
        *(u32*)(emitter + 0xf4) |= 1;
        *(s32*)(emitter + 0x24) = 1;
        *slot = 0;
    }
}

#pragma opt_common_subs off
#pragma opt_strength_reduction off
extern "C" void fn_8010E7E8(void* this_, s32 state) {
    u8* p = (u8*)this_;
    JGeometry::TVec3<f32> dest3;
    JGeometry::TVec3<f32> from4;
    JGeometry::TVec3<f32> pos5;
    JGeometry::TVec3<f32> pos6;
    JGeometry::TVec3<f32> dest7;
    JGeometry::TVec3<f32> from8;
    JGeometry::TVec3<f32> dest10;
    JGeometry::TVec3<f32> v0;
    JGeometry::TVec3<f32> v1;
    JGeometry::TVec3<f32> v2;
    JGeometry::TVec3<f32> v9;
    JGeometry::TVec3<f32> v11;
    JGeometry::TVec3<f32> v14;

    switch (state) {
    case 3: {
        u8* mgr = (u8*)GetDemoState();
        mgr[2] = 1;
        fn_8043A450(gHud, 0, 3);
        break;
    }
    case 4:
        AnmSeqCtrl_SetSeq(p + DMZL_OFFSET(0x2f4), 2, 2, 0);
        AnmSeqCtrl_SetFrame(p + DMZL_OFFSET(0x2f4), lbl_8053C55C);
        break;
    case 5:
        AnmSeqCtrl_SetSeq(p + DMZL_OFFSET(0x2f4), 8, 2, 0);
        AnmSeqCtrl_SetFrame(p + DMZL_OFFSET(0x2f4), lbl_8053C55C);
        PlayerMgr_OfferInteraction(0, *(s32*)(p + 4), *(s32*)(p + 0x198), 1, 0);
        Talk_GetRequestingPlayer(*(void**)(p + 0x198));
        v0.set(lbl_8053C55C, lbl_8053C570, lbl_8053C55C);
        fn_8038BD08(0, lbl_8053C548[*(s32*)(p + DMZL_OFFSET(0x234))], *(s32*)(p + 4), &v0, 0x4022);
        GetDemoState();
        DemoState_PauseClock();
        break;
    case 6:
        *(f32*)(p + DMZL_OFFSET(0x278)) = lbl_8053C5A0;
        break;
    case 7:
        AnmSeqCtrl_SetSeq(p + DMZL_OFFSET(0x2f4), 14, 0, 0);
        AnmSeqCtrl_SetFrame(p + DMZL_OFFSET(0x2f4), lbl_8053C55C);
        *(f32*)(p + DMZL_OFFSET(0x324)) = lbl_8053C58C;
        PlayerMgr_OfferInteraction(0, *(s32*)(p + 4), *(s32*)(p + 0x198), 1, 0);
        Talk_GetRequestingPlayer(*(void**)(p + 0x198));
        v1.set(lbl_8053C55C, lbl_8053C5A4, lbl_8053C55C);
        fn_8038BD08(0, 0x233, *(s32*)(p + 4), &v1, 0x4022);
        GetDemoState();
        DemoState_PauseClock();
        break;
    case 8:
        AnmSeqCtrl_SetSeq(p + DMZL_OFFSET(0x2f4), 12, 0, 0);
        AnmSeqCtrl_SetFrame(p + DMZL_OFFSET(0x2f4), lbl_8053C55C);
        *(f32*)(p + DMZL_OFFSET(0x324)) = lbl_8053C58C;
        *(f32*)(p + DMZL_OFFSET(0x278)) = lbl_8053C5A8;
        break;
    case 9:
        PlayerMgr_OfferInteraction(0, *(s32*)(p + 4), *(s32*)(p + 0x198), 1, 0);
        Talk_GetRequestingPlayer(*(void**)(p + 0x198));
        v2.set(lbl_8053C55C, lbl_8053C570, lbl_8053C55C);
        fn_8038BD08(0, 0x234, *(s32*)(p + 4), &v2, 0x4022);
        GetDemoState();
        DemoState_PauseClock();
        break;
    case 10:
        AnmSeqCtrl_SetSeq(p + DMZL_OFFSET(0x2f4), 13, 0, 0);
        AnmSeqCtrl_SetFrame(p + DMZL_OFFSET(0x2f4), lbl_8053C55C);
        *(f32*)(p + DMZL_OFFSET(0x324)) = lbl_8053C58C;
        break;
    case 11: {
        AnmSeqCtrl_SetSeq(p + DMZL_OFFSET(0x2f4), 3, 2, 0);
        AnmSeqCtrl_SetFrame(p + DMZL_OFFSET(0x2f4), lbl_8053C55C);
        ((JGeometry::TVec3<f32>*)(p + DMZL_OFFSET(0x2e8)))->set(lbl_8053C55C, lbl_8053C5AC, lbl_8053C55C);
        Vec* player = GetPlayerPosition(0);
        *(f32*)(p + DMZL_OFFSET(0x2dc)) = player->x;
        *(f32*)(p + DMZL_OFFSET(0x2e0)) = player->y;
        *(f32*)(p + DMZL_OFFSET(0x2e4)) = player->z;
        *(f32*)(p + DMZL_OFFSET(0x2e0)) -= lbl_8053C5B0;
        break;
    }
    case 12:
        fn_80119998(getInstance__10ScreenFadeFv(), 90, 0, 2, 0, 0, 60, 0);
        break;
    case 13:
        AreaManager_SetDestination(GetAreaManager(), *(s32*)(p + DMZL_OFFSET(0x244)), *(s32*)(p + DMZL_OFFSET(0x248)));
        fn_802DA8DC(GetAreaManager());
        break;
    case 14: {
        u8* mgr = (u8*)GetDemoState();
        mgr[2] = 1;
        JGeometry::setTVec3f((f32*)(p + 0x24), &dest3.x);
        JGeometry::setTVec3f((f32*)GetPlayerPosition(0), &from4.x);
        from4.y += lbl_8053C5B4;
        dest3.y += lbl_8053C588;
        for (s32 i = 0; i < 4; i++) {
            u16 a = fn_8023CBC0(i);
            SetPlayerPoseAtPosition(i, &from4, a, 255, -128, -128, 1);
        }
        pos5 = from4;
        pos5.y -= lbl_8053C588;
        ((JGeometry::TVec3<f32>*)(p + 0xc))->set(pos5);
        AnmSeqCtrl_SetSeq(p + DMZL_OFFSET(0x2f4), 3, 2, 0);
        AnmSeqCtrl_SetFrame(p + DMZL_OFFSET(0x2f4), lbl_8053C55C);
        *(f32*)(p + DMZL_OFFSET(0x324)) = lbl_8053C58C;
        *(JGeometry::TVec3<f32>*)(p + DMZL_OFFSET(0x2dc)) = dest3;
        DMZLSetVelocity((JGeometry::TVec3<f32>*)(p + DMZL_OFFSET(0x2e8)), dest3, from4, lbl_8053C5B8);
        AnmSeqCtrl_SetSeq(p + DMZL_OFFSET(0x32c), 0, 2, 0);
        AnmSeqCtrl_SetFrame(p + DMZL_OFFSET(0x32c), lbl_8053C55C);
        break;
    }
    case 16: {
        JGeometry::setTVec3f((f32*)fn_8023E604(0), &pos6.x);
        pos6.y -= lbl_8053C5B4;
        ((JGeometry::TVec3<f32>*)(p + 0xc))->set(pos6);
        AnmSeqCtrl_SetSeq(p + DMZL_OFFSET(0x2f4), 3, 2, 0);
        AnmSeqCtrl_SetFrame(p + DMZL_OFFSET(0x2f4), lbl_8053C55C);
        *(f32*)(p + DMZL_OFFSET(0x324)) = lbl_8053C58C;
        JGeometry::setTVec3f((f32*)(p + 0x24), &dest7.x);
        JGeometry::setTVec3f((f32*)fn_8023E604(0), &from8.x);
        dest7.y += lbl_8053C588;
        from8.y -= lbl_8053C588;
        for (s32 i = 0; i < 4; i++) {
            u16 a = fn_8023CBC0(i);
            SetPlayerPoseAtPosition(i, &from8, a, 255, -128, -128, 1);
        }
        *(JGeometry::TVec3<f32>*)(p + DMZL_OFFSET(0x2dc)) = dest7;
        DMZLSetVelocity((JGeometry::TVec3<f32>*)(p + DMZL_OFFSET(0x2e8)), dest7, from8, lbl_8053C5BC);
        AnmSeqCtrl_SetSeq(p + DMZL_OFFSET(0x32c), 0, 2, 0);
        AnmSeqCtrl_SetFrame(p + DMZL_OFFSET(0x32c), lbl_8053C55C);
        break;
    }
    case 17:
        AnmSeqCtrl_SetSeq(p + DMZL_OFFSET(0x2f4), 8, 2, 0);
        AnmSeqCtrl_SetFrame(p + DMZL_OFFSET(0x2f4), lbl_8053C55C);
        *(f32*)(p + DMZL_OFFSET(0x324)) = lbl_8053C550;
        PlayerMgr_OfferInteraction(0, *(s32*)(p + 4), *(s32*)(p + 0x198), 1, 0);
        Talk_GetRequestingPlayer(*(void**)(p + 0x198));
        v9.set(lbl_8053C55C, lbl_8053C570, lbl_8053C55C);
        fn_8038BD08(0, 0x4b0, *(s32*)(p + 4), &v9, 0x4022);
        GetDemoState();
        DemoState_PauseClock();
        break;
    case 18: {
        JGeometry::setTVec3f((f32*)(p + 0xc), &dest10.x);
        dest10.y += lbl_8053C5C0;
        JGeometry::TVec3<f32>* from = (JGeometry::TVec3<f32>*)GetPlayerPosition(0);
        *(JGeometry::TVec3<f32>*)(p + DMZL_OFFSET(0x2dc)) = dest10;
        DMZLSetVelocity((JGeometry::TVec3<f32>*)(p + DMZL_OFFSET(0x2e8)), dest10, *from, lbl_8053C5C4);
        AnmSeqCtrl_SetSeq(p + DMZL_OFFSET(0x32c), 0, 2, 0);
        AnmSeqCtrl_SetFrame(p + DMZL_OFFSET(0x32c), lbl_8053C55C);
        break;
    }
    case 19: {
        GetDemoState();
        DemoState_ResumeClock();
        AnmSeqCtrl_SetSeq(p + DMZL_OFFSET(0x2f4), 15, 0, 0);
        AnmSeqCtrl_SetFrame(p + DMZL_OFFSET(0x2f4), lbl_8053C55C);
        u8* mgr = (u8*)GetDemoState();
        mgr[2] = 1;
        Sound_StartBgm(gSoundMgr, 0x100001b, 0, 0);
        break;
    }
    case 21:
        *(void**)(p + DMZL_OFFSET(0x364)) = SpawnParticleEffect(*(u32*)(p + 4), p + 0xc, lbl_8053C550, 0x309, 0, 0, 0, 0, 1);
        *(void**)(p + DMZL_OFFSET(0x368)) = SpawnParticleEffect(*(u32*)(p + 4), p + 0xc, lbl_8053C550, 0x30a, 0, 0, 0, 0, 1);
        SpawnParticleEffect(*(u32*)(p + 4), p + 0xc, lbl_8053C550, 0x2e1, 0, 0, 0, 0, 1);
        SpawnParticleEffect(*(u32*)(p + 4), p + 0xc, lbl_8053C550, 0x2e2, 0, 0, 0, 0, 1);
        SpawnParticleEffect(*(u32*)(p + 4), p + 0xc, lbl_8053C550, 0x2e3, 0, 0, 0, 0, 1);
        *(void**)(p + DMZL_OFFSET(0x36c)) = SpawnParticleEffect(*(u32*)(p + 4), p + 0xc, lbl_8053C550, 0x2ea, 0, 0, 0, 0, 1);
        AnmSeqCtrl_SetSeq(p + DMZL_OFFSET(0x2f4), 21, 0, 0);
        AnmSeqCtrl_SetFrame(p + DMZL_OFFSET(0x2f4), lbl_8053C55C);
        break;
    case 22:
        AnmSeqCtrl_SetSeq(p + DMZL_OFFSET(0x2f4), 20, 2, 0);
        AnmSeqCtrl_SetFrame(p + DMZL_OFFSET(0x2f4), lbl_8053C55C);
        break;
    case 23:
        DMZLStopEffect((void**)(p + DMZL_OFFSET(0x364)));
        DMZLStopEffect((void**)(p + DMZL_OFFSET(0x368)));
        DMZLStopEffect((void**)(p + DMZL_OFFSET(0x36c)));
        AnmSeqCtrl_SetSeq(p + DMZL_OFFSET(0x2f4), 24, 0, 0);
        AnmSeqCtrl_SetFrame(p + DMZL_OFFSET(0x2f4), lbl_8053C55C);
        break;
    case 25:
        AnmSeqCtrl_SetSeq(p + DMZL_OFFSET(0x2f4), 22, 0, 0);
        AnmSeqCtrl_SetFrame(p + DMZL_OFFSET(0x2f4), lbl_8053C55C);
        break;
    case 26:
        PlayerMgr_OfferInteraction(0, *(s32*)(p + 4), *(s32*)(p + 0x198), 1, 0);
        Talk_GetRequestingPlayer(*(void**)(p + 0x198));
        v11.set(lbl_8053C55C, lbl_8053C570, lbl_8053C55C);
        fn_8038BD08(0, 0x239, *(s32*)(p + 4), &v11, 0x4022);
        GetDemoState();
        DemoState_PauseClock();
        break;
    case 28:
        DMZLSpawnEffect33B(p);
        Actor_PlaySound(p, 0x400b5, 0);
        AnmSeqCtrl_SetSeq(p + DMZL_OFFSET(0x2f4), 13, 0, 0);
        AnmSeqCtrl_SetFrame(p + DMZL_OFFSET(0x2f4), lbl_8053C55C);
        break;
    case 30:
        DMZLSpawnEffect33B(p);
        Actor_PlaySound(p, 0x400b5, 0);
        break;
    case 31:
        PlayerMgr_OfferInteraction(0, *(s32*)(p + 4), *(s32*)(p + 0x198), 1, 0);
        Talk_GetRequestingPlayer(*(void**)(p + 0x198));
        v14.set(lbl_8053C55C, lbl_8053C570, lbl_8053C55C);
        fn_8038BD08(0, 0x4b1, *(s32*)(p + 4), &v14, 0x4022);
        GetDemoState();
        DemoState_PauseClock();
        break;
    case 33:
        Sound_StartBgm(gSoundMgr, 0x100002b, 1, 0);
        Actor_PlaySound(p, 0x40071, 0);
        SpawnParticleEffect(*(u32*)(p + 4), p + 0xc, lbl_8053C550, 0xc1, 0, 0, 0, 0, 1);
        SpawnParticleEffect(*(u32*)(p + 4), p + 0xc, lbl_8053C550, 0xc2, 0, 0, 0, 0, 1);
        SpawnParticleEffect(*(u32*)(p + 4), p + 0xc, lbl_8053C550, 0xc3, 0, 0, 0, 0, 1);
        SpawnParticleEffect(*(u32*)(p + 4), p + 0xc, lbl_8053C550, 0xc4, 0, 0, 0, 0, 1);
        DMZLSpawnEffectAtCenter(p);
        break;
    case 34:
        p[DMZL_OFFSET(0x230)] = 1;
        break;
    case 62:
    default:
        break;
    }
}
#pragma opt_strength_reduction reset
#pragma opt_common_subs reset
extern "C" void fn_8010F478(u8* this_, s32 param_2) {
    switch (*(s32*)(this_ + DMZL_OFFSET(0x234))) {
    case 3:
    default:
        break;
    case 0:
    case 1:
        fn_8010E7E8(this_, param_2);
        break;
    case 2:
        fn_8010E2D4(this_, param_2);
        break;
    }
    *(s32*)(this_ + DMZL_OFFSET(0x238)) = param_2;
}

extern "C" void fn_8010F4DC(u8* this_) {
    Mtx m1;
    Mtx m2;
    Vec v1;
    Vec v2;
    u8* e;
    s32 n;
    f32 z;

    *(f32*)(this_ + DMZL_OFFSET(0x268)) = *(f32*)(this_ + DMZL_OFFSET(0x268)) + lbl_8053C5C8;
    PSMTXTrans(m1, *(f32*)(this_ + 0xc), *(f32*)(this_ + 0x10), *(f32*)(this_ + 0x14));
    v1.x = 1.0f;
    v1.y = 0.0f;
    v1.z = 0.0f;
    fn_8010F668(m1, (f32*)&v1, lbl_8053C5CC);
    m2[2][3] = lbl_8053C55C;
    m2[1][3] = lbl_8053C55C;
    m2[0][3] = lbl_8053C55C;
    m2[2][2] = lbl_8053C55C;
    m2[1][2] = lbl_8053C55C;
    m2[0][2] = lbl_8053C55C;
    m2[2][1] = lbl_8053C55C;
    m2[1][1] = lbl_8053C55C;
    m2[0][1] = lbl_8053C55C;
    m2[2][0] = lbl_8053C55C;
    m2[1][0] = lbl_8053C55C;
    m2[0][0] = lbl_8053C55C;
    v2.x = lbl_8053C55C;
    v2.y = lbl_8053C55C;
    v2.z = lbl_8053C550;
    fn_8010F668(m2, (f32*)&v2, *(f32*)(this_ + DMZL_OFFSET(0x268)));
    PSMTXConcat(m1, m2, m1);

    n = *(s32*)(this_ + DMZL_OFFSET(0x240)) + 1;
    *(s32*)(this_ + DMZL_OFFSET(0x240)) = n;
    if (*(s32*)(this_ + DMZL_OFFSET(0x240)) >= 0xc8) {
        *(s32*)(this_ + DMZL_OFFSET(0x240)) = 0;
    }
    n = *(s32*)(this_ + DMZL_OFFSET(0x240));
    z = *(f32*)(this_ + DMZL_OFFSET(0x270));
    e = (u8*)fn_801902C0();
    if (*(u32*)(e + 0x284) != 0 && e[0x2a4] == 0) {
        e[0x2a4] = 1;
        *(f32*)(e + 0x248) = z;
        *(f32*)(e + 0x24c) = z;
        *(f32*)(e + 0x250) = z;
        JMath::gekko_ps_copy12(e + 0x254, m1);
        *(f32*)(e + 0x290) = lbl_8053C5D0;
        *(s32*)(e + 0x294) = n;
        *(s32*)(e + 0x29c) = 0;
        *(s32*)(e + 0x2a0) = 1;
    }
}

extern const f32 lbl_8053C58C;
extern const f32 lbl_8053C5B4;
extern const f32 lbl_8053C5D4;
extern int __float_epsilon[];
extern "C" f64 sin(f64);
extern "C" f64 cos(f64);
void fn_8010F668(f32 m[3][4], f32 axis[3], f32 angle) {
    struct Local {
        static inline f32 sinf(f32 x) { return sin(x); }
        static inline f32 cosf(f32 x) { return cos(x); }
    };
    JGeometry::TVec3<f32> v;
    v.normalize(*(JGeometry::TVec3<f32>*)axis);

    f32 s = Local::sinf(angle);
    f32 c = Local::cosf(angle);
    f32 t = lbl_8053C550 - c;
    f32 x = v.x;
    f32 y = v.y;
    f32 z = v.z;

    m[0][0] = t * (x * x) + c;
    m[0][1] = t * x * y - s * z;
    m[0][2] = t * x * z + s * y;
    m[1][0] = t * x * y + s * z;
    m[1][1] = t * (y * y) + c;
    m[1][2] = t * y * z - s * x;
    m[2][0] = t * x * z - s * y;
    m[2][1] = t * y * z + s * x;
    m[2][2] = t * (z * z) + c;
}

extern "C" void fn_8010F7EC(u8* this_, s32 param) {
    SwbmDrawParam prm;
    Mtx m;
    prm.reset();
    prm.m4D = *(u32*)(this_ + DMZL_OFFSET(0x24c));
    if (*(s32*)(this_ + DMZL_OFFSET(0x238)) == 0x2f) {
        *(s32*)(this_ + DMZL_OFFSET(0x264)) += 0x258;
        if (*(s32*)(this_ + DMZL_OFFSET(0x264)) >= 0x10000) {
            *(s32*)(this_ + DMZL_OFFSET(0x264)) -= 0x10000;
        }
        f32 zero = lbl_8053C55C;
        f32 s = sincosTable___5JMath[(u16)*(s32*)(this_ + DMZL_OFFSET(0x264)) >> 5].sin;
        s = lbl_8053C560 * s;
        m[0][3] = zero;
        m[1][3] = zero;
        m[2][3] = s;
        m[0][0] = 1.0f;
        m[0][1] = zero;
        m[0][2] = zero;
        m[1][0] = zero;
        m[1][1] = 1.0f;
        m[1][2] = zero;
        m[2][0] = zero;
        m[2][1] = zero;
        m[2][2] = 1.0f;
        prm.mMtx = m;
    }
    if (param == 0x21b) {
        Actor_DrawSobSprite(this_, lbl_8046464C, param + *(s32*)(this_ + DMZL_OFFSET(0x304)), &prm, 0x407, 0, 0, 1.0f, 1.0f);
    } else {
        Actor_DrawSobSprite(this_, lbl_80464660, param + *(s32*)(this_ + DMZL_OFFSET(0x304)), &prm, 0x407, 0, 0, 1.0f, 1.0f);
    }
}

extern "C" void fn_8010F9F0(u8* p) {
    switch (*(s32*)(p + DMZL_OFFSET(0x234))) {
    case 0:
    case 1:
        fn_8010E7E8(p, 0x31);
        break;
    case 2:
        fn_8010E2D4(p, 0x31);
        break;
    case 3:
        break;
    }
    *(s32*)(p + DMZL_OFFSET(0x238)) = 0x31;
}

extern "C" s32 fn_8010FA54(u8* this_) {
    switch (*(s32*)(this_ + DMZL_OFFSET(0x238))) {
    case 47:
    case 61:
    case 62:
        return 1;
    }
    return 0;
}
