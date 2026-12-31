#include "types.h"
// MWCC emits __sinit_DMNR_801286C0_cpp here to initialize the nine shared JAS pools and register their destructors.
#include "Game/SinitPoolChain.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JUtility/JUTVideo.h"
#include "Game/DMNR.h"

extern "C" void* getInstance__10ScreenFadeFv(void);
extern "C" void fn_80119998(void*, s32, s32, s32, s32, s32, s32, s32);
extern "C" void DemoState_PauseClock(void*);
extern "C" void DemoState_End(void*, s32);
extern "C" void Sound_StartBgm(void*, s32, s32, s32);
extern "C" void Sound_StopBgm(void*, s32);
extern "C" void PlayerMgr_OfferInteraction(s32, void*, void*, s32, s32);
extern "C" void* GetAreaManager(void);
extern "C" void AreaManager_SetDestination(void*, s32, s32);
extern "C" void fn_802DA8DC(void*);
extern "C" void* GetActorPool(void);
extern "C" s32 ActorPool_FindFirstOfType(void*, s32);
extern "C" void* ActorPool_GetByHandle(void*, s32);
extern "C" void detach__5ActorFv(void*);
extern "C" void Actor_CreateByID(void*, s32, s32, void*, s32, s32, s32);
extern "C" void SpawnParticleEffect(s32, void*, f32, s32, s32, s32, s32, s32, s32);
extern "C" u8 fn_8038BD08(s32, s32, u32, JGeometry::TVec3<f32>*, s32);
inline u8 requestMessage(s32 player, s32 id, u32 room, const JGeometry::TVec3<f32>& pos, s32 flags) {
    JGeometry::TVec3<f32> copy(pos);
    return fn_8038BD08(player, id, room, &copy, flags);
}
extern "C" void* sManager__8JUTVideo;
extern "C" void* gSoundMgr;
extern "C" const f32 lbl_8053CAE0;
extern "C" const f32 lbl_8053CAE4;
extern "C" const f32 lbl_8053CAE8;
extern "C" const f32 lbl_8053CAEC;

struct Box4 {
    f32 a, b, c, d;
};
static inline void spawnCase4Inner(void* p) {
    Box4 box = *(Box4*)((char*)GetAreaManager() + 0xcc);
    f32 pos[3];
    f32 cy = box.d;
    f32 cx = box.c;
    f32 k = lbl_8053CAE0;
    f32 x, y;
    x = box.a - cx;
    x = k * x + cx;
    y = box.b - cy;
    y = k * y + cy;
    pos[0] = x;
    pos[1] = y;
    pos[2] = lbl_8053CAE4;
    SpawnParticleEffect(*(s32*)((u8*)p + 4), pos, lbl_8053CAE8, 0x33c, 1, 2, 0, 0, 1);
    SpawnParticleEffect(*(s32*)((u8*)p + 4), pos, lbl_8053CAE8, 0x33d, 1, 2, 0, 0, 1);
}
static inline void spawnCase4(void* p) {
    Sound_StopBgm(gSoundMgr, 0x3c);
    u8* obj = (u8*)getInstance__10ScreenFadeFv();
    obj[1] = 0;
    spawnCase4Inner(p);
}

extern "C" void* GetDemoState(void);
extern "C" void DMNR_SetState(void* p, s32 x);
extern "C" const s32 lbl_80464FC0[];

extern "C" char lbl_8049E500[];
struct DMNRSndObj {
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual s32 v06(u32 a, void* b);
};
extern "C" void __dt__13Base_8010E074Fv(void*, s32);
extern "C" void* fn_801286C0(void* p, s16 n) {
    if (p) {
        *(void**)p = lbl_8049E500;
        *(s32*)((u8*)p + 0x23c) = 0;
        __dt__13Base_8010E074Fv(p, 0);
        if (n > 0) operator delete(p);
    }
    return p;
}

// Run the cutscene's fade, music, dialogue, and actor changes on entry to the next state.
extern "C" void DMNR_SetState(void* actor, s32 nextState) {
    switch (nextState) {
    case 0: {
        u8* screenFade = (u8*)getInstance__10ScreenFadeFv();
        fn_80119998(screenFade, 0xb4, 0, 0, 0, 0, 0, 0);
        screenFade = (u8*)getInstance__10ScreenFadeFv();
        screenFade[1] = 1;
        break;
    }
    case 1: {
        Sound_StartBgm(gSoundMgr, 0x100002c, 0, 0);
        DemoState_PauseClock(GetDemoState());
        u8* screenFade = (u8*)getInstance__10ScreenFadeFv();
        screenFade[1] = 0;
        break;
    }
    case 3: {
        u8* screenFade = (u8*)getInstance__10ScreenFadeFv();
        fn_80119998(screenFade, 0xb4, 0, 1, 0, 0, 0, 0);
        screenFade = (u8*)getInstance__10ScreenFadeFv();
        screenFade[1] = 0;
        break;
    }
    case 4:
        spawnCase4(actor);
        break;
    case 5: {
        JGeometry::TVec3<f32> messagePosition((f32)(s32)JUTVideo::getManager()->getFbWidth() / 2.0f, (f32)(s32)JUTVideo::getManager()->getEfbHeight() / 2.0f - lbl_8053CAEC, lbl_8053CAE4);
        PlayerMgr_OfferInteraction(0, *(void**)((u8*)actor + 4), *(void**)((u8*)actor + 0x198), 1, 0);
        if (requestMessage(0, 0x231, *(u32*)((u8*)actor + 4), messagePosition, 0x62)) {
            DemoState_PauseClock(GetDemoState());
        }
        break;
    }
    case 6:
        Sound_StartBgm(gSoundMgr, 0x100001d, 0, 0);
        Actor_CreateByID(GetActorPool(), 'SEV2', *(s32*)((u8*)actor + 4), (u8*)actor + 0xc, 0x2000, -1, -1);
        break;
    case 7: {
        JGeometry::TVec3<f32> messagePosition((f32)(s32)JUTVideo::getManager()->getFbWidth() / 2.0f, (f32)(s32)JUTVideo::getManager()->getEfbHeight() / 2.0f - lbl_8053CAEC, lbl_8053CAE4);
        PlayerMgr_OfferInteraction(0, *(void**)((u8*)actor + 4), *(void**)((u8*)actor + 0x198), 1, 0);
        if (requestMessage(0, 0x23c, *(u32*)((u8*)actor + 4), messagePosition, 0x62)) {
            DemoState_PauseClock(GetDemoState());
        }
        break;
    }
    case 8:
        fn_80119998(getInstance__10ScreenFadeFv(), 0x10e, 0, 2, 0, 0, 0x3c, 0);
        Sound_StopBgm(gSoundMgr, 0x96);
        break;
    case 9: {
        s32 eventHandle = ActorPool_FindFirstOfType(GetActorPool(), 'SEV2');
        if (eventHandle >= 0) {
            void* eventActor = ActorPool_GetByHandle(GetActorPool(), eventHandle);
            if (eventActor != 0) {
                detach__5ActorFv(eventActor);
            }
        }
        break;
    }
    case 10:
        DemoState_End(GetDemoState(), 0);
        AreaManager_SetDestination(GetAreaManager(), 2, 4);
        fn_802DA8DC(GetAreaManager());
        // Fall through.
    case 2:
        break;
    }
    *(s32*)((u8*)actor + 0x230) = nextState;
}

#pragma dont_inline on
extern "C" u8 fn_80128B18(char* p) {
    return *(s32*)(p + 0x230) == 10;
}

extern "C" s32 fn_80128B2C(char* p) {
    return *(s32*)(p + 0x230);
}

extern "C" void fn_80128B34(void* p) {
    if (*(s32*)((u8*)GetDemoState() + 4) == 0xc) {
        s32 v = *(s32*)((u8*)GetDemoState() + 8);
        if (v == lbl_80464FC0[1]) {
            DMNR_SetState(p, 1);
        } else if (v == lbl_80464FC0[4]) {
            DMNR_SetState(p, 4);
        } else if (v == lbl_80464FC0[5]) {
            DMNR_SetState(p, 5);
        } else if (v == lbl_80464FC0[6]) {
            DMNR_SetState(p, 6);
        } else if (v == lbl_80464FC0[7]) {
            DMNR_SetState(p, 7);
        } else if (v == lbl_80464FC0[8]) {
            DMNR_SetState(p, 8);
        } else if (v == lbl_80464FC0[9]) {
            DMNR_SetState(p, 9);
        } else if (v == lbl_80464FC0[10]) {
            DMNR_SetState(p, 10);
        }
    }
}

extern "C" void* gGraphicsMgr;
extern "C" void* gPrologueText;
extern "C" void* gGameContext;
extern "C" void* lbl_80539F38;
extern "C" void fn_8010DF58(void* p);
extern "C" void fn_8010DF98(void);
extern "C" void PrologueText_SetScroll(u8* this_, f32 val);
extern "C" void* GetAreaManager(void);
extern "C" void fn_802D7440(void* p, s32 x);
extern "C" void DMNR_SetState(void* p, s32 x);
extern "C" void fn_80128C58(s32 val) {
    *(u8*)(*(u8**)((u8*)gGraphicsMgr + 0x2c) + 0xc) = val;
}

extern "C" void fn_80128C68(char* p) {
    fn_80128C58((s32)*(f32*)(p + 0x234));
    s32 v = *(s32*)(p + 0x230);
    if (v >= 1 && v <= 3) {
        PrologueText_SetScroll((u8*)gPrologueText, *(f32*)(p + 0x238));
    }
    fn_8010DF58(p);
}

extern "C" void fn_8010DF78(void* p);
extern "C" s32 ApproachByStep(void* p, f32 a, f32 b);
extern "C" void* getInstance__10ScreenFadeFv(void);
extern "C" void DemoState_ResumeClock(void* p);
extern "C" void PlayerMgr_OfferInteraction(s32 a, void* b, void* c, s32 d, s32 e);
extern "C" s32 Talk_PollMessageDone(s32 a);
extern "C" void Talk_TryFinish(s32 a);
extern "C" void Sound_StopBgm(void* p, s32 x);
extern "C" void DemoState_TryStart(void* p, s32 x);
extern "C" void* gSoundMgr;
extern "C" const f32 lbl_8053CAF8;
extern "C" const f32 lbl_8053CAFC;
extern "C" const f32 lbl_8053CB00;
extern "C" const f32 lbl_8053CB04;
extern "C" const f32 lbl_8053CB08;
extern "C" const f32 lbl_8053CB0C;
extern "C" const f32 lbl_8053CB10;
extern "C" const f32 lbl_8053CB14;
extern "C" const f32 lbl_8053CB18;
// Scroll the prologue text and resume the demo as fades and dialogue finish.
extern "C" void DMNR_UpdatePrologue(DmnrActor* actor) {
    f32 halfHeight, centerY, minY, maxY, centerX;
    fn_8010DF78(actor);
    halfHeight = lbl_8053CAF8;
    (*(Camera**)((u8*)gGraphicsMgr + 0x24))->mUseDemoPreset = 1;
    centerY = actor->mPos.y;
    Camera* camera = *(Camera**)((u8*)gGraphicsMgr + 0x24);
    maxY = halfHeight + centerY;
    centerX = actor->mPos.x;
    minY = centerY - halfHeight;
    if (camera->mBlendRequested == 0) {
        camera->mBlendRequested = 1;
        camera->mBlendBox[0] = centerX;
        camera->mBlendBox[1] = minY;
        camera->mBlendBox[2] = centerX;
        camera->mBlendBox[3] = maxY;
        camera->mBlendWeight = lbl_8053CAE8;
        camera->mPadding = lbl_8053CAFC;
        camera->mMinHalfWidth = lbl_8053CAFC;
    }
    s32 state = actor->mState;
    if (state <= DMNR_REMOVE_EVENT) {
        u8* effect = *(u8**)((u8*)gGraphicsMgr + 0x30);
        if (effect[0x284] == 0) {
            effect[0x284] = 1;
            *(f32*)(effect + 0x28c) = lbl_8053CB00;
        }
    }
    state = actor->mState;
    if (state >= DMNR_SCROLL_IN && state <= DMNR_SCROLL_OUT) {
        PrologueText_SetScroll((u8*)gPrologueText, actor->mTextScroll);
    }
    switch (actor->mState) {
    case DMNR_START:
        if (*(u8*)GetDemoState() == 0) {
            Sound_StopBgm(gSoundMgr, 60);
            DemoState_TryStart(GetDemoState(), 0xc);
        }
        break;
    case DMNR_SCROLL_IN:
        ApproachByStep(&actor->mTextScroll, lbl_8053CB04, lbl_8053CB08);
        if (*(u8*)getInstance__10ScreenFadeFv() == 0) {
            DMNR_SetState(actor, DMNR_SCROLL);
        }
        break;
    case DMNR_SCROLL:
        if (ApproachByStep(&actor->mTextScroll, lbl_8053CB0C, lbl_8053CB08) == 0) {
            DMNR_SetState(actor, DMNR_SCROLL_OUT);
        }
        break;
    case DMNR_SCROLL_OUT:
        ApproachByStep(&actor->mTextScroll, lbl_8053CB10, lbl_8053CB08);
        if (*(s32*)((u8*)getInstance__10ScreenFadeFv() + 4) >= 179) {
            DemoState_ResumeClock(GetDemoState());
            u8* fade = (u8*)getInstance__10ScreenFadeFv();
            fade[1] = 1;
        }
        break;
    case DMNR_FIRST_MESSAGE:
        PlayerMgr_OfferInteraction(0, (void*)actor->mRoom, (void*)actor->mHandle, 1, 0);
        if ((u8)Talk_PollMessageDone(0)) {
            Talk_TryFinish(0);
            DemoState_ResumeClock(GetDemoState());
        }
        break;
    case DMNR_EVENT:
        ApproachByStep(&actor->mLayerValue, lbl_8053CB14, lbl_8053CB18);
        break;
    case DMNR_SECOND_MESSAGE:
        PlayerMgr_OfferInteraction(0, (void*)actor->mRoom, (void*)actor->mHandle, 1, 0);
        if ((u8)Talk_PollMessageDone(0)) {
            Talk_TryFinish(0);
            DemoState_ResumeClock(GetDemoState());
        }
        break;
    case DMNR_WAIT:
    case DMNR_FADE_OUT:
    case DMNR_REMOVE_EVENT:
    case DMNR_END:
        break;
    }
}

#pragma dont_inline reset
extern "C" void fn_80128F10(char* p) {
    fn_8010DF98();
    DMNRSndObj* obj = *(DMNRSndObj**)((u8*)gGameContext + 0xa4);
    *(s32*)(p + 0x23c) = obj->v06(0x3f3f3f3f, lbl_80539F38);
    fn_802D7440(GetAreaManager(), 0);
    DMNR_SetState(p, 0);
}

