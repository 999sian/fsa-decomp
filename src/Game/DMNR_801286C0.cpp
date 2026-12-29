#include "types.h"
#include "Game/SinitPoolChain.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JUtility/JUTVideo.h"

extern "C" void* getInstance__10ScreenFadeFv(void);
extern "C" void fn_80119998(void*, s32, s32, s32, s32, s32, s32, s32);
extern "C" void DemoState_PauseClock(void*);
extern "C" void DemoState_End(void*, s32);
extern "C" void Sound_StartBgm(void*, s32, s32, s32);
extern "C" void Sound_StopBgm(void*, s32);
extern "C" void fn_8022FE80(s32, void*, void*, s32, s32);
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
extern "C" void fn_80128728(void* p, s32 x);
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
extern "C" void fn_80128728(void* actor, s32 nextState) {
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
        fn_8022FE80(0, *(void**)((u8*)actor + 4), *(void**)((u8*)actor + 0x198), 1, 0);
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
        fn_8022FE80(0, *(void**)((u8*)actor + 4), *(void**)((u8*)actor + 0x198), 1, 0);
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
            fn_80128728(p, 1);
        } else if (v == lbl_80464FC0[4]) {
            fn_80128728(p, 4);
        } else if (v == lbl_80464FC0[5]) {
            fn_80128728(p, 5);
        } else if (v == lbl_80464FC0[6]) {
            fn_80128728(p, 6);
        } else if (v == lbl_80464FC0[7]) {
            fn_80128728(p, 7);
        } else if (v == lbl_80464FC0[8]) {
            fn_80128728(p, 8);
        } else if (v == lbl_80464FC0[9]) {
            fn_80128728(p, 9);
        } else if (v == lbl_80464FC0[10]) {
            fn_80128728(p, 10);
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
extern "C" void fn_80128728(void* p, s32 x);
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
extern "C" void fn_801183BC(void* p);
extern "C" void fn_8022FE80(s32 a, void* b, void* c, s32 d, s32 e);
extern "C" s32 fn_803865B8(s32 a);
extern "C" void Talk_TryFinish(s32 a);
extern "C" void Sound_StopBgm(void* p, s32 x);
extern "C" void fn_801186B0(void* p, s32 x);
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
extern "C" void fn_80128CCC(char* p) {
    f32 f0, f1, f2, f3, f4;
    fn_8010DF78(p);
    f0 = lbl_8053CAF8;
    *(u8*)(*(u8**)((u8*)gGraphicsMgr + 0x24) + 0x179) = 1;
    f1 = *(f32*)(p + 0x10);
    u8* obj = *(u8**)((u8*)gGraphicsMgr + 0x24);
    f3 = f0 + f1;
    f4 = *(f32*)(p + 0xc);
    f2 = f1 - f0;
    if (obj[0x840] == 0) {
        obj[0x840] = 1;
        *(f32*)(obj + 0x844) = f4;
        *(f32*)(obj + 0x848) = f2;
        *(f32*)(obj + 0x84c) = f4;
        *(f32*)(obj + 0x850) = f3;
        *(f32*)(obj + 0x854) = lbl_8053CAE8;
        *(f32*)(obj + 0x1d4) = lbl_8053CAFC;
        *(f32*)(obj + 0x1d8) = lbl_8053CAFC;
    }
    s32 v = *(s32*)(p + 0x230);
    if (v <= 9) {
        u8* obj2 = *(u8**)((u8*)gGraphicsMgr + 0x30);
        if (obj2[0x284] == 0) {
            obj2[0x284] = 1;
            *(f32*)(obj2 + 0x28c) = lbl_8053CB00;
        }
    }
    v = *(s32*)(p + 0x230);
    if (v >= 1 && v <= 3) {
        PrologueText_SetScroll((u8*)gPrologueText, *(f32*)(p + 0x238));
    }
    switch (*(s32*)(p + 0x230)) {
    case 0:
        if (*(u8*)GetDemoState() == 0) {
            Sound_StopBgm(gSoundMgr, 0x3c);
            fn_801186B0(GetDemoState(), 0xc);
        }
        break;
    case 1:
        ApproachByStep(p + 0x238, lbl_8053CB04, lbl_8053CB08);
        if (*(u8*)getInstance__10ScreenFadeFv() == 0) {
            fn_80128728(p, 2);
        }
        break;
    case 2:
        if (ApproachByStep(p + 0x238, lbl_8053CB0C, lbl_8053CB08) == 0) {
            fn_80128728(p, 3);
        }
        break;
    case 3:
        ApproachByStep(p + 0x238, lbl_8053CB10, lbl_8053CB08);
        if (*(s32*)((u8*)getInstance__10ScreenFadeFv() + 4) >= 0xb3) {
            fn_801183BC(GetDemoState());
            u8* p2 = (u8*)getInstance__10ScreenFadeFv();
            p2[1] = 1;
        }
        break;
    case 5:
        fn_8022FE80(0, *(void**)(p + 4), *(void**)(p + 0x198), 1, 0);
        if ((u8)fn_803865B8(0)) {
            Talk_TryFinish(0);
            fn_801183BC(GetDemoState());
        }
        break;
    case 6:
        ApproachByStep(p + 0x234, lbl_8053CB14, lbl_8053CB18);
        break;
    case 7:
        fn_8022FE80(0, *(void**)(p + 4), *(void**)(p + 0x198), 1, 0);
        if ((u8)fn_803865B8(0)) {
            Talk_TryFinish(0);
            fn_801183BC(GetDemoState());
        }
        break;
    case 4:
    case 8:
    case 9:
    case 10:
        break;
    }
}

#pragma dont_inline reset
extern "C" void fn_80128F10(char* p) {
    fn_8010DF98();
    DMNRSndObj* obj = *(DMNRSndObj**)((u8*)gGameContext + 0xa4);
    *(s32*)(p + 0x23c) = obj->v06(0x3f3f3f3f, lbl_80539F38);
    fn_802D7440(GetAreaManager(), 0);
    fn_80128728(p, 0);
}

