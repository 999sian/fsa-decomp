#include "types.h"
#define GAME_ACTOR_USE_SDK_VEC
#include "Game/Actor.h"
#include "Game/Camera.h"
#include "Game/GraphicsMgr.h"
#include "Game/SinitPoolChain.h"
#include "Game/RegionalOffsets.h"
#include "JSystem/JGeometry/Box.h"

enum {
#if defined(VERSION_G4SP01)
    SPFR_ANIM = 0x2bc,
#else
    SPFR_ANIM = 0x250,
#endif
    SPFR_EMITTER = SPFR_ANIM + 0x38
};

enum {
    ACTOR_ID_BARI = 0x42415249 // 'BARI'
};

// Actor 'SPFR': cutscene fairy/event actor driven by demo 0xE.
struct SpfrActor : Actor {
    /* 0x230 */ u8 mRegisterBounds; // registers world bounds with Players_RegisterArea each frame
    /* 0x234 */ s32 mState;         // current cutscene state (0..26)
    /* 0x238 */ s32 mScript;        // script variant (0 or 1, from mSpawnParam & 1)
    /* 0x23C */ s32 mTalkingPlayer; // requesting player index, -1 = none
    /* 0x240 */ s32 field_240;
    /* 0x244 */ s32 mStateTimer;
    /* 0x248 */ s32 mSwitchId;      // room switch set in state 23
    /* 0x24C */ s32 mSpawnTimer;
};

extern "C" void fn_8010DF58(void);
extern "C" void* GetDemoState(void);
extern "C" void Spfr_SetState(char* a, s32 b);
extern "C" s32 SpfrStateStartFrames[];
extern const char lbl_80465270[];
extern const f32 lbl_8053CD00;
extern "C" void Actor_DrawSobSprite(void* this_, const char* name, s32 id, struct SPFR_DrawParam* param, s32 a, s32 b, s32 c, f32 s0, f32 s1);
extern "C" void PlayerMgr_OfferInteraction(s32 a, s32 b, void* c, s32 d, s32 e);
extern "C" void Players_OfferInteractionInArea(void* box, s32 room, void* handle, s32 a, s32 b);
extern "C" void fn_8022FF8C(s32 a, void* box, s32 room, void* handle, s32 b, s32 c);
extern "C" s32 Talk_GetRequestingPlayer(void* handle);
extern "C" bool fn_802300EC(void);
extern "C" bool Msg_OpenMessage(s32 a, s32 b, void* c, s32 d, void* e, s32 f);
extern "C" bool Talk_IsFinished(s32 a, void* b);
extern "C" bool Talk_PollMessageDone(s32 a);
extern "C" void Talk_TryFinish(s32 a);
extern "C" void DemoState_ResumeClock(void);
extern "C" void DemoState_TryStart(void* a, s32 b);
extern "C" void Actor_PlaySound(void* a, s32 b, s32 c);
extern "C" void fn_8037AE00(void* a);
extern "C" void fn_8010DF78(void);
extern "C" void Players_RegisterArea(void* box, u32 a, u32 b);
extern "C" void fn_801D1C18(void* p);
extern "C" void Camera_AddFocusPoint(void* a, void* b);
extern "C" void UpdateEmitterPosition(void* a, void* b, s32 c, s32 d, s32 e);
extern "C" s32 SpawnParticleEffect(void* a, void* b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h, f32 i);
extern "C" s32 Actor_CreateByID(void* mgr, u32 name, u32 id, f32* pos, u32 arg5, s32 arg6, s32 arg7);
extern u8* gGameContext;
extern void* lbl_8053AD70;
extern f32 lbl_8053CCF0;
extern f32 lbl_8053CCF4;
extern f32 lbl_8053CCF8;
extern const f32 lbl_8053CCFC;
extern const f32 lbl_8053CD04;
extern f32 lbl_8053CD14;
extern const f32 lbl_8053CD08;
extern f32 lbl_8053CD0C;
extern f32 lbl_8053CD10;
extern f32 lbl_8053CD24;
static inline s32 spfrTrySpawn(char* p) {
    JGeometry::TVec3f v;
    JGeometry::TVec3f pos;
    JGeometry::TBox2f box2;
    box2.i.x = *(f32*)(p + 0x60);
    box2.i.y = *(f32*)(p + 0x64);
    box2.f.x = *(f32*)(p + 0x68);
    box2.f.y = *(f32*)(p + 0x6c);
    box2.i.x += *(f32*)(p + 0xc);
    box2.i.y += *(f32*)(p + 0x10);
    box2.f.x += *(f32*)(p + 0xc);
    box2.f.y += *(f32*)(p + 0x10);
    Players_OfferInteractionInArea(&box2, *(s32*)(p + 4), *(void**)(p + 0x198), 1, 0);
    s32 id = Talk_GetRequestingPlayer(*(void**)(p + 0x198));
    if (id < 0) return -1;
    if (!fn_802300EC()) return -1;
    pos = *(JGeometry::TVec3f*)(p + 0xc);
    pos.y -= lbl_8053CD14;
    void* handle = *(void**)(p + 0x198);
    s32 room = *(s32*)(p + 4);
    v = pos;
    if (Msg_OpenMessage(id, 0x2b6, handle, room, &v, 0x28)) {
        return id;
    }
    return -1;
}

static inline s32 spfrTrySpawn(char* p, JGeometry::TBox2f& box2, JGeometry::TVec3f& pos, JGeometry::TVec3f& v) {
    box2.i.x = *(f32*)(p + 0x60);
    box2.i.y = *(f32*)(p + 0x64);
    box2.f.x = *(f32*)(p + 0x68);
    box2.f.y = *(f32*)(p + 0x6c);
    box2.i.x += *(f32*)(p + 0xc);
    box2.i.y += *(f32*)(p + 0x10);
    box2.f.x += *(f32*)(p + 0xc);
    box2.f.y += *(f32*)(p + 0x10);
    Players_OfferInteractionInArea(&box2, *(s32*)(p + 4), *(void**)(p + 0x198), 1, 0);
    s32 id = Talk_GetRequestingPlayer(*(void**)(p + 0x198));
    if (id < 0) return -1;
    if (!fn_802300EC()) return -1;
    pos = *(JGeometry::TVec3f*)(p + 0xc);
    pos.y -= lbl_8053CD14;
    void* handle = *(void**)(p + 0x198);
    s32 room = *(s32*)(p + 4);
    v = pos;
    if (Msg_OpenMessage(id, 0x2b6, handle, room, &v, 0x28)) {
        return id;
    }
    return -1;
}

static inline f32 spfrRand01() {
    u32* s = (u32*)(gGameContext + GAME_RNG_SEED);
    *s = *s * 0x19660du + 0x3c6ef35fu;
    u32 a = (*s >> 9) | 0x3f800000u;
    return *(f32*)&a - lbl_8053CD00;
}

struct SPFR_DrawKey {
    s32 a, b;
    SPFR_DrawKey() { a = -1; b = -1; }
};
struct SPFR_DrawParam {
    u8 map[16];
    SPFR_DrawKey key;
    s32 c;
    u8 palette;
    u8 color;
    u8 f1e, f1f, f20, f21, f22, f23, f24, f25, f26;
    s32 blend;
    u8 f2c, f2d, f2e;
    s32 g;
    s32 h;
    s32 i;

    SPFR_DrawParam() {
        for (u8 n = 0; n < 16; n++) {
            map[n] = n;
        }
        key.a = -1;
        key.b = 0;
        c = 0;
        palette = 0;
        color = 0;
        f1e = 0;
        f1f = 1;
        f20 = 1;
        f21 = 0;
        f22 = 0;
        f23 = 0;
        f24 = 0;
        f25 = 0;
        f26 = 1;
        blend = 3;
        f2c = 1;
        f2d = 0;
        f2e = 0;
        g = -1;
        h = 0;
        i = 2;
    }
};

extern "C" s32 fn_801321DC(char* p) {
    return *(s32*)(p + 0x234);
}

extern "C" void* GetActorPool(void);
extern "C" s32 ActorPool_FindFirstOfType(void* mgr, u32 type);
extern "C" void* ActorPool_GetByHandle(void* mgr, s32 idx);
extern u8* gGraphicsMgr;
extern const f32 lbl_8053CD18;
extern const f32 lbl_8053CD1C;
extern const f32 lbl_8053CD20;
/* Frame SPFR or the BARI actor according to the current sequence state. */
extern "C" void Spfr_UpdateCamera(char* spfr) {
    JGeometry::TVec3<f32> bariPos;
    char* camera;
    char* bari;
    s32 bariHandle;
    switch (*(s32*)(spfr + 0x234)) {
    case 4:
    case 5:
    case 6:
    case 7:
    case 22:
        if (*(s32*)(spfr + 0x238) == 0) {
            camera = *(char**)(gGraphicsMgr + 0x24);
            *(u8*)(camera + 0x17d) = 1;
        } else {
            f32 minY, maxY, centerY, centerX;
            minY = lbl_8053CD18;
            camera = *(char**)(gGraphicsMgr + 0x24);
            *(u8*)(camera + 0x179) = 1;
            centerY = ((Actor*)spfr)->mPos.y;
            camera = *(char**)(gGraphicsMgr + 0x24);
            maxY = minY + centerY;
            centerX = ((Actor*)spfr)->mPos.x;
            minY = centerY - minY;
            if (*(u8*)(camera + 0x7f5) == 0) {
                *(u8*)(camera + 0x7f4) = 1;
                *(s32*)(camera + 0x7f8) = 5;
                *(f32*)(camera + 0x808) = centerX;
                *(f32*)(camera + 0x80c) = minY;
                *(f32*)(camera + 0x810) = centerX;
                *(f32*)(camera + 0x814) = maxY;
                *(u8*)(camera + 0x7f6) = 0;
            }
        }
        break;
    case 8: {
        f32 centerY, minY, maxY, centerX;
        camera = *(char**)(gGraphicsMgr + 0x24);
        *(u8*)(camera + 0x179) = 1;
        bariHandle = ActorPool_FindFirstOfType(GetActorPool(), 'BARI');
        if (bariHandle >= 0) {
            bari = (char*)ActorPool_GetByHandle(GetActorPool(), bariHandle);
            if (bari != 0) {
                bariPos = *(JGeometry::TVec3<f32>*)(bari + 0xc);
            }
        }
        centerY = bariPos.y + lbl_8053CD18;
        bariPos.y = centerY;
        camera = *(char**)(gGraphicsMgr + 0x24);
        centerX = bariPos.x;
        maxY = lbl_8053CD1C + centerY;
        minY = centerY - lbl_8053CD1C;
        if (*(u8*)(camera + 0x840) == 0) {
            *(u8*)(camera + 0x840) = 1;
            *(f32*)(camera + 0x844) = centerX;
            *(f32*)(camera + 0x848) = minY;
            *(f32*)(camera + 0x84c) = centerX;
            *(f32*)(camera + 0x850) = maxY;
            *(f32*)(camera + 0x854) = lbl_8053CD00;
            *(f32*)(camera + 0x1d4) = lbl_8053CD20;
            *(f32*)(camera + 0x1d8) = lbl_8053CD20;
        }
        break;
    }
    case 9:
    case 10: {
        f32 halfHeight, centerY, minY, maxY, centerX;
        halfHeight = lbl_8053CD18;
        camera = *(char**)(gGraphicsMgr + 0x24);
        *(u8*)(camera + 0x179) = 1;
        centerY = ((Actor*)spfr)->mPos.y;
        camera = *(char**)(gGraphicsMgr + 0x24);
        maxY = halfHeight + centerY;
        centerX = ((Actor*)spfr)->mPos.x;
        minY = centerY - halfHeight;
        if (*(u8*)(camera + 0x840) == 0) {
            *(u8*)(camera + 0x840) = 1;
            *(f32*)(camera + 0x844) = centerX;
            *(f32*)(camera + 0x848) = minY;
            *(f32*)(camera + 0x84c) = centerX;
            *(f32*)(camera + 0x850) = maxY;
            *(f32*)(camera + 0x854) = lbl_8053CD00;
            *(f32*)(camera + 0x1d4) = lbl_8053CD20;
            *(f32*)(camera + 0x1d8) = lbl_8053CD20;
        }
        break;
    }
    case 11:
        camera = *(char**)(gGraphicsMgr + 0x24);
        if (*(u8*)(camera + 0x7f4) == 0) {
            *(u8*)(camera + 0x7f5) = 1;
        }
        break;
    case 12:
    case 13:
        camera = *(char**)(gGraphicsMgr + 0x24);
        *(u8*)(camera + 0x17d) = 1;
        break;
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20: {
        f32 halfHeight, centerY, minY, maxY, centerX;
        halfHeight = lbl_8053CD18;
        camera = *(char**)(gGraphicsMgr + 0x24);
        *(u8*)(camera + 0x179) = 1;
        centerY = ((Actor*)spfr)->mPos.y;
        camera = *(char**)(gGraphicsMgr + 0x24);
        maxY = halfHeight + centerY;
        centerX = ((Actor*)spfr)->mPos.x;
        minY = centerY - halfHeight;
        if (*(u8*)(camera + 0x840) == 0) {
            *(u8*)(camera + 0x840) = 1;
            *(f32*)(camera + 0x844) = centerX;
            *(f32*)(camera + 0x848) = minY;
            *(f32*)(camera + 0x84c) = centerX;
            *(f32*)(camera + 0x850) = maxY;
            *(f32*)(camera + 0x854) = lbl_8053CD00;
            *(f32*)(camera + 0x1d4) = lbl_8053CD20;
            *(f32*)(camera + 0x1d8) = lbl_8053CD20;
        }
        break;
    }
    case 0:
    case 1:
    case 2:
    case 3:
    case 21:
    case 23:
    case 24:
    case 25:
    case 26:
        break;
    }
}

extern "C" void fn_80119998(void* a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
extern "C" void* getInstance__10ScreenFadeFv(void);
extern "C" void AnmSeqCtrl_SetSeq(void* anim, s32 a, s32 b, s32 c);
extern "C" void AnmSeqCtrl_SetFrame(void* anim, f32 scale);
extern "C" void fn_80138B7C(void* mgr);
extern "C" void fn_8037AE30(void* a);
extern "C" void fn_80230BF4(void* a, s32 b);
extern "C" void SetPlayerPoseAtPosition(void* a, void* b, s32 c, s32 d, s32 e, s32 f, s32 g);
extern "C" void fn_802303FC(void* a, void* b, s32 c);
extern "C" void* GetAreaManager(void);
extern "C" void setRoomSwitch(void* mgr, void* kind, u32 a, u32 b);
extern "C" void Actor_PlayJingle(char* p, s32 n);
extern "C" void Sound_StartBgm(void* a, s32 b, s32 c, s32 d);
extern "C" void fn_8038BD08(s32 a, s32 b, s32 c, void* d, s32 e);
extern "C" void DemoState_PauseClock(void);
extern "C" void fn_80118384(void);
extern void* gSoundMgr;
extern f32 lbl_8053CD0C;
extern f32 lbl_8053CD10;
extern f32 lbl_8053CD24;
extern "C" void detach__5ActorFv(void* a);
extern "C" void Spfr_SetState(char* p, s32 state) {
    s32 sfx;
    s32 id;
    s32 i;
    char* obj;
    f32 x;
    f32 y1;
    JGeometry::TVec3<f32> tmp12;
    JGeometry::TVec3<f32> vv6;
    JGeometry::TVec3<f32> vv9;
    JGeometry::TVec3<f32> vv15;
    JGeometry::TVec3<f32> vv20;
    JGeometry::TVec3<f32> tmp5;
    JGeometry::TVec3<f32> v;
    *(s32*)(p + 0x234) = state;
    switch (state) {
    case 0:
    case 3:
    case 11:
    case 25:
    case 26:
        break;
    case 1:
        SpawnParticleEffect(*(void**)(p + 4), p + 0xc, 0x31, 0, 0, 0, 0, 1, lbl_8053CD00);
        SpawnParticleEffect(*(void**)(p + 4), p + 0xc, 0x32, 0, 0, 0, 0, 1, lbl_8053CD00);
        Actor_PlaySound(p, 0x400d9, 0);
        break;
    case 2:
        *(s32*)(p + 0x23c) = -1;
        break;
    case 4:
        SpawnParticleEffect(*(void**)(p + 4), p + 0xc, 0x31, 0, 0, 0, 0, 1, lbl_8053CD00);
        SpawnParticleEffect(*(void**)(p + 4), p + 0xc, 0x32, 0, 0, 0, 0, 1, lbl_8053CD00);
        Actor_PlaySound(p, 0x400d9, 0);
        break;
    case 5: {
        tmp5 = *(JGeometry::TVec3<f32>*)(p + 0xc);
        *(s32*)(p + SPFR_EMITTER) = SpawnParticleEffect(*(void**)(p + 4), &tmp5, 0x184, 0, -1, 0, 0, 1, lbl_8053CD00);
        *(u8*)(p + 0x11d) = 1;
        Actor_PlaySound(p, 0x40090, 0);
        break;
    }
    case 6: {
        PlayerMgr_OfferInteraction(0, *(s32*)(p + 4), *(void**)(p + 0x198), 1, 0);
        Talk_GetRequestingPlayer(*(void**)(p + 0x198));
        sfx = 0x2b5;
        if (*(s32*)(p + 0x238) == 1) {
            sfx = 0x2b6;
        }
        vv6.x = lbl_8053CCF0;
        vv6.y = lbl_8053CD24;
        vv6.z = lbl_8053CCF0;
        fn_8038BD08(0, (u16)sfx, *(s32*)(p + 4), &vv6, 0x4022);
        GetDemoState();
        DemoState_PauseClock();
        break;
    }
    case 7:
        Actor_PlayJingle(p, 0x3b);
        break;
    case 8:
        Sound_StartBgm(gSoundMgr, 0x1000021, 0, 0);
        break;
    case 9: {
        PlayerMgr_OfferInteraction(0, *(s32*)(p + 4), *(void**)(p + 0x198), 1, 0);
        Talk_GetRequestingPlayer(*(void**)(p + 0x198));
        vv9.x = lbl_8053CCF0;
        vv9.y = lbl_8053CD24;
        vv9.z = lbl_8053CCF0;
        fn_8038BD08(0, 0x2b0, *(s32*)(p + 4), &vv9, 0x4022);
        GetDemoState();
        DemoState_PauseClock();
        break;
    }
    case 10:
        AnmSeqCtrl_SetSeq(p + SPFR_ANIM, 1, 0, 0);
        AnmSeqCtrl_SetFrame(p + SPFR_ANIM, lbl_8053CCF0);
        Actor_PlaySound(p, 0x400ef, 0);
        break;
    case 12: {
        tmp12 = *(JGeometry::TVec3<f32>*)(p + 0xc);
        tmp12.y = tmp12.y - lbl_8053CD10;
        Actor_CreateByID(GetActorPool(), 0x414C4345, *(s32*)(p + 4), (f32*)&tmp12, 3, -1, -1);
        break;
    }
    case 13:
        AnmSeqCtrl_SetSeq(p + SPFR_ANIM, 0, 2, 0);
        AnmSeqCtrl_SetFrame(p + SPFR_ANIM, lbl_8053CCF0);
        fn_80119998(getInstance__10ScreenFadeFv(), 0x3c, 0, 2, 0, 0, 0, 0);
        fn_80138B7C(gGameContext);
        fn_8037AE00(lbl_8053AD70);
        break;
    case 14: {
        f32 k;
        v.x = lbl_8053CCF0;
        v.y = lbl_8053CCF0;
        v.z = lbl_8053CCF0;
        id = ActorPool_FindFirstOfType(GetActorPool(), 0x42415249);
        if (id >= 0) {
            obj = (char*)ActorPool_GetByHandle(GetActorPool(), id);
            if (obj != 0) {
                v = *(JGeometry::TVec3<f32>*)(obj + 0xc);
            }
        }
        v.y += 32.0f;
        x = v.x;
        y1 = v.y;
        ((Actor*)p)->field_0C.x = x;
        ((Actor*)p)->field_0C.y = y1;
        ((Actor*)p)->field_0C.z = 8.0f;
        v.y += 32.0f;
        v.x -= 50.0f;
        k = 20.0f;
        for (i = 0; i < 4; i++) {
            v.x += k;
            fn_80230BF4((void*)i, 3);
            SetPlayerPoseAtPosition((void*)i, &v, 0x3f, 0xff, -0x80, -0x80, 1);
            fn_802303FC((void*)i, &v, 0xff);
        }
        break;
    }
    case 15: {
        PlayerMgr_OfferInteraction(0, *(s32*)(p + 4), *(void**)(p + 0x198), 1, 0);
        Talk_GetRequestingPlayer(*(void**)(p + 0x198));
        vv15.x = lbl_8053CCF0;
        vv15.y = lbl_8053CD24;
        vv15.z = lbl_8053CCF0;
        fn_8038BD08(0, 0x2b8, *(s32*)(p + 4), &vv15, 0x4022);
        GetDemoState();
        DemoState_PauseClock();
        break;
    }
    case 16:
        AnmSeqCtrl_SetSeq(p + SPFR_ANIM, 1, 0, 0);
        AnmSeqCtrl_SetFrame(p + SPFR_ANIM, lbl_8053CCF0);
        Actor_PlaySound(p, 0x400ef, 0);
        break;
    case 17: {
        void* o = (void*)((Actor*)p)->v13();
        setRoomSwitch(GetAreaManager(), o, 1, 0xff);
        break;
    }
    case 18:
        AnmSeqCtrl_SetSeq(p + SPFR_ANIM, 0, 2, 0);
        AnmSeqCtrl_SetFrame(p + SPFR_ANIM, lbl_8053CCF0);
        break;
    case 19:
        AnmSeqCtrl_SetSeq(p + SPFR_ANIM, 0, 2, 0);
        AnmSeqCtrl_SetFrame(p + SPFR_ANIM, lbl_8053CCF0);
    case 20: {
        PlayerMgr_OfferInteraction(0, *(s32*)(p + 4), *(void**)(p + 0x198), 1, 0);
        Talk_GetRequestingPlayer(*(void**)(p + 0x198));
        vv20.x = lbl_8053CCF0;
        vv20.y = lbl_8053CD24;
        vv20.z = lbl_8053CCF0;
        fn_8038BD08(0, 0x2b9, *(s32*)(p + 4), &vv20, 0x4022);
        GetDemoState();
        DemoState_PauseClock();
        break;
    }
    case 21:
        obj = *(char**)(p + SPFR_EMITTER);
        if (obj != 0) {
            *(u32*)(obj + 0xf4) = *(u32*)(obj + 0xf4) | 1;
            *(s32*)(obj + 0x24) = 1;
        }
        SpawnParticleEffect(*(void**)(p + 4), p + 0xc, 0x31, 0, 0, 0, 0, 1, lbl_8053CD00);
            SpawnParticleEffect(*(void**)(p + 4), p + 0xc, 0x32, 0, 0, 0, 0, 1, lbl_8053CD00);
            Actor_PlaySound(p, 0x400d9, 0);
        *(u8*)(p + 0x11d) = 0;
        Actor_PlaySound(p, 0x40090, 0);
        break;
    case 22:
        fn_8037AE30(lbl_8053AD70);
        GetDemoState();
        fn_80118384();
        *(u8*)(p + 0x11c) = 0;
        break;
    case 23:
        setRoomSwitch(GetAreaManager(), *(void**)(p + 0x248), 1, 0xff);
        break;
    case 24:
        GetDemoState();
        fn_80118384();
        detach__5ActorFv(p);
        break;
    default:
        break;
    }
}

extern "C" char lbl_8049EB8C[];
extern "C" char lbl_8049CC34[];
extern "C" void ReleaseEmitter(void*);
extern "C" void __dt__13Base_8010E074Fv(void*, int);
extern "C" void fn_8010E074(void*);
extern "C" void fn_801D267C(void*);
void operator delete(void*);
extern "C" s32 fn_80132AE0(char* p) {
    switch (*(s32*)(p + 0x234)) {
    case 21:
    case 25:
    case 26:
        return 1;
    }
    return 0;
}

/* SPFR cutscene cues: while demo 0xE runs, switch the actor to the state whose start frame
 * the demo clock has just reached (which states apply depends on the actor's script, 0 or 1). */
extern "C" void Spfr_UpdateDemoCues(char* actor)
{
    s32 script;
    s32 frame;

    if (*(s32*)((char*)GetDemoState() + 4) == 0xe) {
        char* demo = (char*)GetDemoState();
        script = *(s32*)(actor + 0x238);
        frame = *(s32*)(demo + 8);
        switch (script) {
        case 0:
            if (frame == SpfrStateStartFrames[5]) {
                Spfr_SetState(actor, 5);
            } else if (frame == SpfrStateStartFrames[6]) {
                Spfr_SetState(actor, 6);
            } else if (frame == SpfrStateStartFrames[7]) {
                Spfr_SetState(actor, 7);
            } else if (frame == SpfrStateStartFrames[8]) {
                Spfr_SetState(actor, 8);
            } else if (frame == SpfrStateStartFrames[9]) {
                Spfr_SetState(actor, 9);
            } else if (frame == SpfrStateStartFrames[10]) {
                Spfr_SetState(actor, 10);
            } else if (frame == SpfrStateStartFrames[11]) {
                Spfr_SetState(actor, 11);
            } else if (frame == SpfrStateStartFrames[12]) {
                Spfr_SetState(actor, 12);
            } else if (frame == SpfrStateStartFrames[13]) {
                Spfr_SetState(actor, 13);
            } else if (frame == SpfrStateStartFrames[14]) {
                Spfr_SetState(actor, 14);
            } else if (frame == SpfrStateStartFrames[15]) {
                Spfr_SetState(actor, 15);
            } else if (frame == SpfrStateStartFrames[16]) {
                Spfr_SetState(actor, 16);
            } else if (frame == SpfrStateStartFrames[17]) {
                Spfr_SetState(actor, 17);
            } else if (frame == SpfrStateStartFrames[18]) {
                Spfr_SetState(actor, 18);
            } else if (frame == SpfrStateStartFrames[19]) {
                Spfr_SetState(actor, 19);
            } else if (frame == SpfrStateStartFrames[20]) {
                Spfr_SetState(actor, 20);
            } else if (frame == SpfrStateStartFrames[21]) {
                Spfr_SetState(actor, 21);
            }
            break;
        case 1:
            if (frame == SpfrStateStartFrames[4]) {
                Spfr_SetState(actor, 4);
            } else if (frame == SpfrStateStartFrames[5]) {
                Spfr_SetState(actor, 5);
            } else if (frame == SpfrStateStartFrames[6]) {
                Spfr_SetState(actor, 6);
            } else if (frame == SpfrStateStartFrames[22]) {
                Spfr_SetState(actor, 22);
            } else if (frame == SpfrStateStartFrames[23]) {
                Spfr_SetState(actor, 19);
            } else if (frame == SpfrStateStartFrames[24]) {
                Spfr_SetState(actor, 20);
            } else if (frame == SpfrStateStartFrames[25]) {
                Spfr_SetState(actor, 25);
            }
            break;
        }
    }
}

extern "C" void fn_80132E18(void* param_1) {
    fn_8010DF58();
    SPFR_DrawParam param;
    Actor_DrawSobSprite(param_1, lbl_80465270, *(s32*)((char*)param_1 + SPFR_ANIM + 0x10) + 0x2fb, &param, 0x407, 0, 0, lbl_8053CD00, lbl_8053CD00);
}

// Updates the SPFR event, including its player prompts, actor spawns, and attached effects.
extern "C" void fn_80132F60(char* event) {
    JGeometry::TBox2f worldBounds;
    JGeometry::TVec3f effectPosition;
    JGeometry::TVec3f promptPositionCopy;
    JGeometry::TVec3f promptPosition;
    JGeometry::TBox2f promptBounds;
    JGeometry::TVec3f spawnPosition;
    s32 handle;
    f32 spawnHeight, unitFloat, spawnWidth;
    int rngMultiplier;
    u8* rngOwner;

    fn_8010DF78();
    worldBounds.i.x = ((Actor*)event)->field_60;
    worldBounds.i.y = ((Actor*)event)->field_64;
    worldBounds.f.x = ((Actor*)event)->field_68;
    worldBounds.f.y = ((Actor*)event)->field_6C;
    worldBounds.i.x += ((Actor*)event)->mPos.x;
    worldBounds.i.y += ((Actor*)event)->mPos.y;
    worldBounds.f.x += ((Actor*)event)->mPos.x;
    worldBounds.f.y += ((Actor*)event)->mPos.y;
    Spfr_UpdateCamera(event);
    switch (*(s32*)(event + 0x234)) {
    case 0:
        switch (*(s32*)(event + 0x238)) {
        case 0:
            GetDemoState();
            DemoState_ResumeClock();
            Spfr_SetState(event, 4);
            break;
        case 1:
            if ((u8)((Actor*)event)->v11()) {
                DemoState_TryStart(GetDemoState(), 0xe);
            }
            break;
        }
        break;
    case 1:
        *(s32*)(event + 0x244) += 1;
        if (*(s32*)(event + 0x244) >= 0x28) {
            effectPosition = *(JGeometry::TVec3f*)(event + 0xc);
            *(s32*)(event + SPFR_EMITTER) = SpawnParticleEffect(*(void**)(event + 4), &effectPosition, 0x184, 0, -1, 0, 0, 1, lbl_8053CD00);
            *(u8*)(event + 0x11d) = 1;
            Actor_PlaySound(event, 0x40090, 0);
            Spfr_SetState(event, 2);
        }
        break;
    case 2:
        switch (*(s32*)(event + 0x238)) {
        case 0:
        default:
            break;
        case 1: {
            handle = spfrTrySpawn(event, promptBounds, promptPosition, promptPositionCopy);
            if (handle >= 0) {
                *(s32*)(event + 0x23c) = handle;
                Spfr_SetState(event, 3);
            }
            break;
        }
        }
        break;
    case 3:
        fn_8022FF8C(*(s32*)(event + 0x23c), &worldBounds, *(s32*)(event + 4), *(void**)(event + 0x198), 1, 0);
        if (Talk_IsFinished(*(s32*)(event + 0x23c), *(void**)(event + 0x198))) {
            Spfr_SetState(event, 2);
        }
        break;
    case 6:
        PlayerMgr_OfferInteraction(0, *(s32*)(event + 4), *(void**)(event + 0x198), 1, 0);
        if (Talk_PollMessageDone(0)) {
            Talk_TryFinish(0);
            GetDemoState();
            DemoState_ResumeClock();
        }
        break;
    case 8:
        *(s32*)(event + 0x24c) += 1;
        if (*(s32*)(event + 0x24c) >= 0xf) {
            void* anchorActor;

            *(s32*)(event + 0x24c) = 0;
            spawnPosition.set(0.0f, 0.0f, 0.0f);
            handle = ActorPool_FindFirstOfType(GetActorPool(), 0x42415249);
            if (handle >= 0) {
                anchorActor = ActorPool_GetByHandle(GetActorPool(), handle);
                if (anchorActor != 0) {
                    spawnPosition = *(JGeometry::TVec3f*)((char*)anchorActor + 0xc);
                }
            }
            spawnPosition.x -= lbl_8053CCF4;
            spawnPosition.y += lbl_8053CCF8;
            unitFloat = lbl_8053CD00;
            spawnWidth = lbl_8053CCFC;
            spawnHeight = lbl_8053CD04;
            rngMultiplier = 0x19660d;
            {
                rngOwner = gGameContext;
                *(u32*)(rngOwner + GAME_RNG_SEED) = *(u32*)(rngOwner + GAME_RNG_SEED) * rngMultiplier + 0x3c6ef35f;
                u32 bits = (*(u32*)(rngOwner + GAME_RNG_SEED) >> 9) | 0x3f800000;
                spawnPosition.x += (*(f32*)&bits - unitFloat) * spawnWidth;
            }
            {
                rngOwner = gGameContext;
                *(u32*)(rngOwner + GAME_RNG_SEED) = *(u32*)(rngOwner + GAME_RNG_SEED) * rngMultiplier + 0x3c6ef35f;
                u32 bits = (*(u32*)(rngOwner + GAME_RNG_SEED) >> 9) | 0x3f800000;
                spawnPosition.y += (*(f32*)&bits - unitFloat) * spawnHeight;
            }
            Actor_CreateByID(GetActorPool(), 0x534c5231, *(u32*)(event + 4), (f32*)&spawnPosition, 0x102, -1, -1);
        }
        break;
    case 9:
        PlayerMgr_OfferInteraction(0, *(s32*)(event + 4), *(void**)(event + 0x198), 1, 0);
        if (Talk_PollMessageDone(0)) {
            Talk_TryFinish(0);
            GetDemoState();
            DemoState_ResumeClock();
        }
        break;
    case 12:
        fn_8037AE00(lbl_8053AD70);
        break;
    case 15:
        PlayerMgr_OfferInteraction(0, *(s32*)(event + 4), *(void**)(event + 0x198), 1, 0);
        if (Talk_PollMessageDone(0)) {
            Talk_TryFinish(0);
            GetDemoState();
            DemoState_ResumeClock();
        }
        break;
    case 19:
        PlayerMgr_OfferInteraction(0, *(s32*)(event + 4), *(void**)(event + 0x198), 1, 0);
        if (Talk_PollMessageDone(0)) {
            Talk_TryFinish(0);
            GetDemoState();
            DemoState_ResumeClock();
        }
        break;
    case 26:
        break;
    }
    UpdateEmitterPosition(*(void**)(event + SPFR_EMITTER), event + 0xc, 0, -1, 1);
    if (*(u8*)(event + 0x230) != 0) {
        Players_RegisterArea(&worldBounds, *(u32*)(event + 4), *(u32*)(event + 0x198));
    }
    fn_801D1C18(event + SPFR_ANIM);
    if (*(u8*)(event + 0x11d) != 0) {
        Camera_AddFocusPoint(*(void**)(gGraphicsMgr + 0x24), event + 0xc);
    }
}

extern "C" void fn_8010DF98(void);
extern "C" void AnmSeqCtrl_SetSequenceTable(void* a, void* b, s32 c);
extern "C" void AnmSeqCtrl_SetSeq(void* a, s32 b, s32 c, s32 d);
extern "C" void AnmSeqCtrl_SetFrame(void* a, f32 b);
extern "C" s32 SpawnParticleEffect(void* a, void* b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h, f32 i);
extern "C" void Spfr_SetState(char* a, s32 b);
extern char lbl_8049EB80[];
extern const f32 lbl_8053CD28;
extern f32 lbl_8053CCF0;
extern "C" void fn_801334CC(char* p) {
    JGeometry::TVec3<f32> pos;
    fn_8010DF98();
    f32 b = lbl_8053CD08;
    f32 a = lbl_8053CD28;
    *(s32*)(p + 0x238) = *(s32*)(p + 0x90) & 1;
    *(s32*)(p + 0x248) = (*(u32*)(p + 0x90) >> 22) & 0x1f;
    *(f32*)(p + 0x60) = a;
    *(f32*)(p + 0x64) = a;
    *(f32*)(p + 0x68) = b;
    *(f32*)(p + 0x6c) = b;
    *(f32*)(p + 0x70) = *(f32*)(p + 0x60);
    *(f32*)(p + 0x74) = *(f32*)(p + 0x64);
    *(f32*)(p + 0x78) = *(f32*)(p + 0x68);
    *(f32*)(p + 0x7c) = *(f32*)(p + 0x6c);
    *(f32*)(p + 0x80) = *(f32*)(p + 0x60);
    *(f32*)(p + 0x84) = *(f32*)(p + 0x64);
    *(f32*)(p + 0x88) = *(f32*)(p + 0x68);
    *(f32*)(p + 0x8c) = *(f32*)(p + 0x6c);
    AnmSeqCtrl_SetSequenceTable(p + SPFR_ANIM, lbl_8049EB80, 3);
    AnmSeqCtrl_SetSeq(p + SPFR_ANIM, 0, 2, 0);
    AnmSeqCtrl_SetFrame(p + SPFR_ANIM, lbl_8053CCF0);
    *(f32*)(p + 0x14) = lbl_8053CD08;
    *(u8*)(p + 0x11d) = 0;
    if (*(s32*)(p + 0x238) == 1) {
        if ((u8)((Actor*)p)->v11()) {
            *(u8*)(p + 0x11d) = 1;
            pos = *(JGeometry::TVec3<f32>*)(p + 0xc);
            *(s32*)(p + SPFR_EMITTER) = SpawnParticleEffect(*(void**)(p + 0x4), &pos, 0x184, 0, -1, 0, 0, 1, lbl_8053CD00);
            Spfr_SetState(p, 2);
        }
    }
}

extern "C" void* fn_80133624(char* p, s16 flag) {
    if (p != 0) {
        *(void**)p = lbl_8049EB8C;
        ReleaseEmitter(*(void**)(p + SPFR_EMITTER));
        *(void**)(p + SPFR_EMITTER) = 0;
        if (p + SPFR_ANIM != 0 && p + SPFR_ANIM + 0x24 != 0) {
            *(void**)(p + SPFR_ANIM + 0x24) = lbl_8049CC34;
        }
        __dt__13Base_8010E074Fv(p, 0);
        if (flag > 0) {
            operator delete(p);
        }
    }
    return p;
}

extern "C" void* fn_801336B4(char* p) {
    fn_8010E074(p);
    *(void**)p = lbl_8049EB8C;
    p[0x230] = 0;
    *(s32*)(p + 0x234) = 0;
    *(s32*)(p + 0x238) = 0;
    *(s32*)(p + 0x23c) = -1;
    *(s32*)(p + 0x240) = 0;
    *(s32*)(p + 0x244) = 0;
    *(s32*)(p + 0x248) = 0;
    *(s32*)(p + 0x24c) = 0;
    fn_801D267C(p + SPFR_ANIM);
    *(void**)(p + SPFR_EMITTER) = 0;
    return p;
}

// The compiler emits initialization and destructor registration for nine shared JAS pools.
void __sinit_SPFR_801321DC_cpp(void) {}

