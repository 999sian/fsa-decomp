#include "types.h"
// MWCC generates __sinit_DMGL_8011A4BC_cpp here to initialize the shared JAS pools and register their destructors.
#include "Game/SinitPoolChain.h"
#include "JSystem/JGeometry/Box.h"
#include "Game/DMGL.h"

enum {
    DMGL_EMITTERS = sizeof(DMGLFadeFields),
    DMGL_ANIM = DMGL_EMITTERS + 4 * sizeof(void*)
};

// Actor vtable view: slot 11 (vtable +0x34) is the "ready" query.
struct DMGLActor {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual u8 v11();
};

extern int __float_epsilon[];
extern f32 lbl_8053C7B8;
extern void* gGraphicsMgr;

static void fadeChannel(u8* channel, s32 count, s32 target)
{
    f32 fCount = (f32)count;
    if (fCount < *(f32*)__float_epsilon) {
        *channel = (u8)target;
    } else {
        *channel = (u8)(s32)((lbl_8053C7B8 / fCount) * (f32)(target - *channel) + (f32)*channel);
    }
}

extern "C" void fn_8010DF58();
extern "C" void fn_8010DF98();
extern "C" void AnmSeqCtrl_SetSequenceTable(void* p, u32 a, u32 b);
extern "C" void AnmSeqCtrl_SetSeq(void* p, u32 a, u32 b, u32 c);
extern "C" void AnmSeqCtrl_SetFrame(void* p, f32 f);
extern "C" void* GetAreaManager();
extern "C" void fn_802D7440(void* p, u32 a);
extern "C" void __dt__13Base_8010E074Fv(void* p, int how);
extern "C" void ReleaseEmitter(void* p);
extern void operator delete(void* p);
extern f32 lbl_8053C7D0;

extern void* lbl_8049DB30[];
extern void* lbl_8049CC34[];

extern f32 lbl_8053C7D0;
// Advance the lighting fade and apply its color and shadow intensity.
extern "C" void DMGL_UpdateLighting(void* actor)
{
    DMGLFadeFields* fade = (DMGLFadeFields*)actor;
    s32 state = fade->fadeState;
    switch (state) {
    case DMGL_FADE_TO_WHITE:
        fade->fadeFrames = fade->fadeFrames - 1;
        if (fade->fadeFrames <= 0) {
            fade->fadeFrames = 0;
        }
        fadeChannel(&fade->red, fade->fadeFrames, 0xff);
        fadeChannel(&fade->green, fade->fadeFrames, 0xff);
        fadeChannel(&fade->blue, fade->fadeFrames, 0xff);
        fadeChannel(&fade->alpha, fade->fadeFrames, 0);
        fadeChannel(&fade->shadowIntensity, fade->fadeFrames, 0xff);
        break;
    case DMGL_FADE_TO_PALE_BLUE:
        fade->fadeFrames = fade->fadeFrames - 1;
        if (fade->fadeFrames <= 0) {
            fade->fadeFrames = 0;
        }
        fadeChannel(&fade->red, fade->fadeFrames, 0x9f);
        fadeChannel(&fade->green, fade->fadeFrames, 0xaf);
        fadeChannel(&fade->blue, fade->fadeFrames, 0xff);
        fadeChannel(&fade->alpha, fade->fadeFrames, 0);
        fadeChannel(&fade->shadowIntensity, fade->fadeFrames, 0xff);
        break;
    }
    DMGLLighting* lighting = *(DMGLLighting**)((u8*)gGraphicsMgr + 0x2c);
    lighting->red = fade->red;
    lighting->green = fade->green;
    lighting->blue = fade->blue;
    lighting->alpha = fade->alpha;
    lighting = *(DMGLLighting**)((u8*)gGraphicsMgr + 0x2c);
    lighting->shadowIntensity = fade->shadowIntensity;
}

extern "C" u32 fn_8011AAB0(void* param_1) {
    u32 val = *(u32*)((u8*)param_1 + 0x234);
    return ((3U - val) | (val - 3U)) >> 31;
}

extern "C" void fn_8010DF58();
extern "C" void fn_8010DF98();
extern "C" void AnmSeqCtrl_SetSequenceTable(void* p, u32 a, u32 b);
extern "C" void AnmSeqCtrl_SetSeq(void* p, u32 a, u32 b, u32 c);
extern "C" void* GetAreaManager();
extern "C" void fn_802D7440(void* p, u32 a);
extern "C" void __dt__13Base_8010E074Fv(void* p, int how);
extern "C" void ReleaseEmitter(void* p);
extern void operator delete(void* p);
extern f32 lbl_8053C7D0;

extern void* lbl_8049DB30[];
extern void* lbl_8049CC34[];

extern f32 lbl_8053C7D0;

extern "C" s32 fn_8011AAC8(char* p) {
    return *(s32*)(p + 0x234);
}

extern "C" void* GetDemoState();
extern "C" void DemoState_End(void* p, s32 a);
extern "C" void AreaManager_SetDestination(void* p, s32 a, s32 b);
extern "C" void fn_802DA8DC();
extern "C" void* SpawnParticleEffect(void* p, void* q, f32 f, s32 id, s32 a, s32 b, s32 c, s32 d, s32 e);
extern f32 lbl_8053C7B8;
// Runs the actor's part of the cutscene off the demo's frame counter: at frame 1150 it spawns the
// light effects and starts the 3 second fade to white, at 1940 the 2 second fade to pale blue. Once a
// player has set off the warp it waits for the screen fade, ends the demo and enters the destination.
extern "C" void DMGL_DemoUpdate(void* self)
{
    enum {
        ROOM = 0x4,
        POSITION = 0xc,
        DEMO_FRAME = 0x8
    };
    u8* actor = (u8*)self;
    DMGLFadeFields* fade = (DMGLFadeFields*)self;
    s32 state = fade->fadeState;
    switch (state) {
    case DMGL_WARPING:
        if (*(s32*)((u8*)GetDemoState() + DEMO_FRAME) >= 120) {
            DemoState_End(GetDemoState(), 0);
            AreaManager_SetDestination(GetAreaManager(), fade->destArea, fade->destRoom);
            GetAreaManager();
            fn_802DA8DC(); // enters the destination
            fade->fadeState = DMGL_WARPED;
        }
        break;
    case DMGL_WARPED:
        break;
    case DMGL_WAIT_FOR_DEMO:
        if (*(s32*)((u8*)GetDemoState() + DEMO_FRAME) >= 1150) {
            SpawnParticleEffect(*(void**)(actor + ROOM), actor + POSITION, lbl_8053C7B8, 0x4d7, 0, 0, 0, 0, 1);
            SpawnParticleEffect(*(void**)(actor + ROOM), actor + POSITION, lbl_8053C7B8, 0x4d8, 0, 0, 0, 0, 1);
            SpawnParticleEffect(*(void**)(actor + ROOM), actor + POSITION, lbl_8053C7B8, 0x4d9, 0, 0, 0, 0, 1);
            SpawnParticleEffect(*(void**)(actor + ROOM), actor + POSITION, lbl_8053C7B8, 0x4da, 0, 0, 0, 0, 1);
            SpawnParticleEffect(*(void**)(actor + ROOM), actor + POSITION, lbl_8053C7B8, 0x4db, 0, 0, 0, 0, 1);
            SpawnParticleEffect(*(void**)(actor + ROOM), actor + POSITION, lbl_8053C7B8, 0x4dc, 0, 0, 0, 0, 1);
            SpawnParticleEffect(*(void**)(actor + ROOM), actor + POSITION, lbl_8053C7B8, 0x4dd, 0, 0, 0, 0, 1);
            // These two are kept so the destructor can release them.
            if (*(void**)(actor + DMGL_EMITTERS) == 0) {
                *(void**)(actor + DMGL_EMITTERS) = SpawnParticleEffect(*(void**)(actor + ROOM), actor + POSITION, lbl_8053C7B8, 0x4de, 0, 0, 0, 0, 1);
            }
            if (*(void**)(actor + DMGL_EMITTERS + 4) == 0) {
                *(void**)(actor + DMGL_EMITTERS + 4) = SpawnParticleEffect(*(void**)(actor + ROOM), actor + POSITION, lbl_8053C7B8, 0x4df, 0, 0, 0, 0, 1);
            }
            fade->fadeFrames = 180;
            fade->fadeState = DMGL_FADE_TO_WHITE;
        }
        break;
    case DMGL_FADE_TO_WHITE:
        if (*(s32*)((u8*)GetDemoState() + DEMO_FRAME) >= 1940) {
            fade->fadeFrames = 120;
            fade->fadeState = DMGL_FADE_TO_PALE_BLUE;
        }
        break;
    case DMGL_FADE_TO_PALE_BLUE:
        break;
    }
}

extern "C" void fn_8011AD30() {
    fn_8010DF58();
}

extern "C" void fn_8010DF78();
extern "C" void* fn_801902C0();
extern "C" void fn_8011888C(void* a, void* b);
extern "C" void DemoState_TryStart(void* a, s32 b);
extern "C" void* getInstance__10ScreenFadeFv();
extern "C" void fn_80119998(void* a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
extern "C" void fn_801D1C18(void* p);
extern "C" void DMGL_UpdateLighting(void* p);
extern "C" s32 FindPlayerInBox(void* a, void* b, f32 c, s32 d);
extern void* gGameContext;
extern void* gGraphicsMgr;
extern const f32 lbl_8053C7D4;
inline bool isPlayerOn(s32 idx) {
    if (idx < 0) {
        return false;
    }
    if ((((u8*)gGameContext)[0x82] & (u8)(1 << idx)) == 0) {
        return false;
    }
    return true;
}
extern "C" void DMGL_Update(void* self) {
    // Update the portal effects and start the warp demo when a player enters.
    u8* actor = (u8*)self;
    void* obj;

    fn_8010DF78();
    u8* mgr = (u8*)fn_801902C0();
    mgr[0x7a8] = 1;
    switch (*(s32*)(actor + 0x234)) {
    case DMGL_FADE_TO_WHITE:
        break;
    case DMGL_FADE_TO_PALE_BLUE:
        if (((DMGLActor*)self)->v11() != 0) {
            if (*(void**)(actor + DMGL_EMITTERS + 8) == 0) {
                *(void**)(actor + DMGL_EMITTERS + 8) = SpawnParticleEffect(*(void**)(actor + 4), actor + 0xc, lbl_8053C7B8, 0x111, 0, 0, 0, 0, 1);
            }
            if (*(void**)(actor + DMGL_EMITTERS + 12) == 0) {
                *(void**)(actor + DMGL_EMITTERS + 12) = SpawnParticleEffect(*(void**)(actor + 4), actor + 0xc, lbl_8053C7B8, 0x112, 0, 0, 0, 0, 1);
            }
        } else {
            obj = *(void**)(actor + DMGL_EMITTERS + 8);
            if (obj != 0) {
                *(u32*)((u8*)obj + 0xf4) |= 1;
                *(s32*)((u8*)obj + 0x24) = 1;
                *(void**)(actor + DMGL_EMITTERS + 8) = 0;
            }
            obj = *(void**)(actor + DMGL_EMITTERS + 12);
            if (obj != 0) {
                *(u32*)((u8*)obj + 0xf4) |= 1;
                *(s32*)((u8*)obj + 0x24) = 1;
                *(void**)(actor + DMGL_EMITTERS + 12) = 0;
            }
        }
        if (*(u8*)GetDemoState() == 0) {
            JGeometry::TBox2<f32> box(*(JGeometry::TVec2<f32>*)(actor + 0x60), *(JGeometry::TVec2<f32>*)(actor + 0x68));
            box.addPos(*(JGeometry::TVec2<f32>*)(actor + 0xc));
            if (isPlayerOn(FindPlayerInBox((f32*)&box, *(void**)(actor + 4), lbl_8053C7D0, 0))) {
                fn_8011888C(GetDemoState(), self);
                DemoState_TryStart(GetDemoState(), 0xe);
                fn_80119998(getInstance__10ScreenFadeFv(), 0xb4, 0, 2, 0, 1, 0x3c, 0);
                *(s32*)(actor + 0x234) = DMGL_WARPING;
            }
        }
        break;
    case DMGL_WARPING:
        break;
    }
    obj = *(void**)((u8*)gGraphicsMgr + 0x30);
    if (*(u8*)((u8*)obj + 0x284) == 0) {
        *(u8*)((u8*)obj + 0x284) = 1;
        *(f32*)((u8*)obj + 0x28c) = lbl_8053C7D4;
    }
    fn_801D1C18(actor + DMGL_ANIM);
    DMGL_UpdateLighting(self);
}
extern "C" u32 lbl_80539F18;
extern "C" void fn_8011AF9C(u8* param_1) {
    fn_8010DF98();
    *(u32*)(param_1 + 0x238) = *(u32*)(param_1 + 0x90) & 0xf;
    *(u32*)(param_1 + 0x23c) = (*(u32*)(param_1 + 0x90) >> 4) & 0xf;
    AnmSeqCtrl_SetSequenceTable(param_1 + DMGL_ANIM, (u32)&lbl_80539F18, 1);
    AnmSeqCtrl_SetSeq(param_1 + DMGL_ANIM, 0, 2, 0);
    AnmSeqCtrl_SetFrame(param_1 + DMGL_ANIM, lbl_8053C7D0);
    void* result = GetAreaManager();
    fn_802D7440(result, 0);
}

extern "C" void* fn_8011B01C(void* this_, s16 freeFlag) {
    if (this_) {
        *(void**)this_ = lbl_8049DB30;
        ReleaseEmitter(*(void**)((u8*)this_ + DMGL_EMITTERS));
        *(void**)((u8*)this_ + DMGL_EMITTERS) = 0;
        ReleaseEmitter(*(void**)((u8*)this_ + DMGL_EMITTERS + 4));
        *(void**)((u8*)this_ + DMGL_EMITTERS + 4) = 0;
        ReleaseEmitter(*(void**)((u8*)this_ + DMGL_EMITTERS + 8));
        *(void**)((u8*)this_ + DMGL_EMITTERS + 8) = 0;
        ReleaseEmitter(*(void**)((u8*)this_ + DMGL_EMITTERS + 12));
        *(void**)((u8*)this_ + DMGL_EMITTERS + 12) = 0;
        if ((void*)((u8*)this_ + DMGL_ANIM) != 0 && (void*)((u8*)this_ + DMGL_ANIM + 0x24) != 0) {
            *(void**)((u8*)this_ + (unsigned short)(DMGL_ANIM + 0x24)) = lbl_8049CC34;
        }
        __dt__13Base_8010E074Fv(this_, 0);
        if (freeFlag > 0) {
            operator delete(this_);
        }
    }
    return this_;
}

extern "C" void fn_8010E074(void* this_);
extern "C" void fn_801D267C(void* p);
extern "C" void* fn_8011B0DC(void* this_) {
    fn_8010E074(this_);
    *(void**)this_ = lbl_8049DB30;
    *((u8*)this_ + 0x230) = 1;
    *(s32*)((u8*)this_ + 0x234) = 0;
    *(s32*)((u8*)this_ + 0x238) = 0;
    *(s32*)((u8*)this_ + 0x23c) = 0;
    *(s32*)((u8*)this_ + 0x240) = 0;
    DMGLFadeFields* fade = (DMGLFadeFields*)this_;
    fade->red = 0x9f;
    fade->green = 0xaf;
    fade->blue = 0xff;
    fade->alpha = 0;
    fade->shadowIntensity = 0xff;
    *(s32*)((u8*)this_ + DMGL_EMITTERS) = 0;
    *(s32*)((u8*)this_ + DMGL_EMITTERS + 4) = 0;
    *(s32*)((u8*)this_ + DMGL_EMITTERS + 8) = 0;
    *(s32*)((u8*)this_ + DMGL_EMITTERS + 12) = 0;
    fn_801D267C((u8*)this_ + DMGL_ANIM);
    return this_;
}

