#include "Game/RegionalOffsets.h"
#include "types.h"
#include "Game/SinitPoolChain.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JParticle/JPAEmitter.h"
#include "JSystem/JMath/JMath.h"
#include "JSystem/JKernel/JKRArchive.h"
#include "Game/ItemBase.h"

extern "C" f32 lbl_8053C67C;
extern "C" const f32 lbl_8053C684;
extern "C" f32 lbl_8053C690;
extern "C" f32 lbl_8053C698;
extern "C" f32 lbl_8053C69C;
extern "C" u16 lbl_804648E8[];
extern "C" u32 lbl_804648F4[];
extern "C" char lbl_8049D820[];
extern "C" char gEnemyBoth2SobName[];
extern "C" char gEnemyGcSobName[];
extern "C" void* gGameContext;
extern "C" void Actor_DrawShadow(s32 a, void* b, void* c, s32 d, void* e, s32 f, s32 g);
extern "C" void Map_DrawSpriteFrame(void* a, void* b, void* c, s32 d, void* e, f32 f1, f32 f2);
extern "C" void* GetDemoState(void);
extern "C" s32 lbl_8046486C[];

// Animation scripts: {frame, duration} pairs, ended by -1, -1.
static const s16 sAnimScript2[] = {0, 1, 1, 1, 2, 1, 3, 1, 4, 1, 5, 1, -1, -1};
static const s16 sAnimScript4[] = {0, 9, 1, 9, 2, 9, 3, 9, 4, 9, 5, 9, -1, -1};
static const s16 sAnimScript5[] = {11, 10, 10, 30, 8, 10, -1, -1};
static const s16 sAnimScript6[] = {0, 9, 1, 9, 2, 9, -1, -1};
static const char sBlackTexName[] = "kk_black.bti";
// Tables indexed by the actor's variant (0x238).
static const s32 sSpriteFrames[8] = {0x199, 0x1e7, 0x17f, 0x201, 0x1cd, 0x1b3, 0x21b, 0x21b};
static const s32 sMessageIds[7] = {0x14c, 0x173, 0x20e, 0x21a, 0x29b, 0x2b1, 0x2cd};
// Demo frame at which each state starts.
static const s32 sDemoFrames[18] = {
    0, 0, 0, 150, 510, 810, 1010, 1310, 1410, 1460, 1760, 1760, 2030, 2130, 2130, 2220, 2260, 2420,
};
// First and last model frame of each animation phase (0x240).
static const s32 sPhaseStart[3] = {0, 201, 401};
static const s32 sPhaseEnd[3] = {200, 400, 600};
static const s32 sModelIds[7] = {1, 4, 0, 5, 3, 2, 6};
static const u16 sCornerEffects[5] = {0x105, 0x106, 0x107, 0x108, 0x109};
static const u32 sCornerEffectFlags[5] = {2, 0, 0, 0, 0};
static const u16 sAppearEffects[7] = {0x2ab, 0x2ac, 0x2ad, 0x2c4, 0x2c5, 0x2c7, 0x2c6};
static const u16 sVariantEffectsA[7] = {0x2c8, 0x2cd, 0x2ca, 0x2c9, 0x2cc, 0x2cb, 0x2ce};
static const u16 sVariantEffectsB[7] = {0x30b, 0x310, 0x30d, 0x30c, 0x30f, 0x30e, 0x311};
static const u16 sVariantEffectsC[7] = {0x2af, 0x2be, 0x2b5, 0x2b2, 0x2bb, 0x2b8, 0x2c1};
static const u16 sVariantEffectsD[7] = {0x2b0, 0x2bf, 0x2b6, 0x2b3, 0x2bc, 0x2b9, 0x2c2};
static const u16 sVariantEffectsE[7] = {0x2b1, 0x2c0, 0x2b7, 0x2b4, 0x2bd, 0x2ba, 0x2c3};
extern "C" s32 gSoundMgr;
extern "C" void Sound_StopBgm(s32, s32);
extern "C" f32 lbl_8053C680;
extern "C" f32 lbl_8053C6B8;
extern "C" f32 lbl_8053C6BC;
extern "C" f32 lbl_8053C6C0;
extern "C" f32 lbl_8053C6C4;
extern "C" f32 lbl_8053C6C8;
extern "C" f32 lbl_8053C6CC;
extern "C" s32 gPadState;
extern "C" char gSaveSlots[];
extern "C" void fn_8010DF78(void* p);
extern "C" void Camera_AddFocusPoint(void* p, void* v);
extern "C" void Sound_StartBgm(void* a, u32 b, s32 c, s32 d);
extern "C" s32 GetPlayerDrawAlpha(s32 i);
extern "C" void* GetPlayerPosition(s32 i);
extern "C" u16 fn_8023CBC0(s32 i);
extern "C" void SetPlayerPoseAtPosition(s32 i, void* v, u16 a, u8 b, s32 c, s32 d, s32 e);
extern "C" void* fn_8016A3AC(void);
extern "C" void UpdateEmitterPosition(void* obj, void* p, s32 a, s32 b, s32 c);
extern "C" void ApproachByStep(void* p, f32 a, f32 b);
extern "C" void fn_801D1C18(void* p);
extern "C" void PlayerMgr_OfferInteraction(s32 a, u32 b, void* c, s32 d, s32 e);
extern "C" u8 Talk_PollMessageDone(s32 a);
extern "C" void Talk_TryFinish(s32 a);
extern "C" void fn_80387494(s32 a);
extern "C" void DemoState_ResumeClock(void);
extern "C" void* Pad_IsTriggered(void* a, u32 b, s32 c);
extern "C" void Actor_PlaySound(void* a, u32 b, u32 c);
extern "C" s32 SpawnParticleEffect(void* obj, void* v, u16 a, s32 b, f32 c, u32 d, s32 e, s32 f, s32 g);

static inline BOOL stateEventFlag(s32 index) {
    if (index < 0 || index > 7) return FALSE;
    u32 mask = 1u << (index * 4 + 3);
    char* base = gSaveSlots;
    return (*(u32*)(base + *(s32*)(base + 0x10) * 0xc8 + 0x28) & mask) != 0;
}

static inline u8 stateRequestFlag(s32 index) {
    u8 result;
    if (!stateEventFlag(index)) {
        result = 0;
    } else {
        if (Pad_IsTriggered((void*)gPadState, 0x1000, -1) != 0) result = 1;
        else result = 0;
    }
    return result;
}

struct StateActor80113788 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void setState(s32 state);
};

static inline void CallVfn24(char* obj, s32 arg) {
    (*(void (***)(char*, s32))obj)[24](obj, arg);
}

struct SpriteResources_80113B54 {
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void v3();
    virtual void* v6(u32, void*);
};

struct Vec3_80113B54 {
    f32 x;
    f32 y;
    f32 z;
};

struct Vec2_80113B54 {
    f32 x, y;
};

struct Vec3xy_80113B54 {
    Vec2_80113B54 xy;
    f32 z;
};

struct Mtx34_8011395C {
    float m[3][4];
};

union EffWord {
    u32 w;
    u8 b[4];
};

struct EffArgs {
    u8 order[0x10];
    EffWord f10;
    EffWord f14;
    void* ptr;
    u8 b1c;
    u8 b1d;
    u8 b1e;
    u8 b1f;
    u8 b20;
    u8 b21;
    u8 b22;
    u8 b23;
    u8 b24;
    u8 b25;
    u8 b26;
    u8 pad27;
    u32 w28;
    u8 b2c;
    u8 b2d;
    u8 b2e;
    u8 pad2f;
    s32 x30;
    s32 x34;
    s32 x38;
};

#if defined(VERSION_G4SP01) || defined(VERSION_G4SE01) || defined(VERSION_G4SJ01)
#if defined(VERSION_G4SP01)
#define DEMO_ACTOR_OFFSET(offset) ((offset) + 0x48)
#else
#define DEMO_ACTOR_OFFSET(offset) (offset)
#endif

extern "C" int fn_80113788(char* self) {
    return *(int*)(self + 0x23c);
}

extern "C" void PSMTXTrans(f32 mtx[3][4], f32 x, f32 y, f32 z);
extern "C" void Sprite_DrawTexture(void* a, void* b, s32 c, void* d);
extern "C" void* gGraphicsMgr;
extern "C" f32 lbl_8053C6A0;
extern "C" void fn_80113790(char* self) {
    u8* p = (u8*)self;
    EffArgs args;
    f32 mtx[3][4];
    JGeometry::TVec3<f32> pos;

    if (*(s32*)(p + 0x248) > 0) {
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
        mtx[0][0] = 96.0f;
        mtx[0][1] = 0.0f;
        mtx[0][2] = 0.0f;
        mtx[1][0] = 0.0f;
        mtx[1][1] = 1.0f;
        mtx[1][2] = 0.0f;
        mtx[2][0] = 0.0f;
        mtx[2][1] = 0.0f;
        mtx[2][2] = 96.0f;
        s32 a = *(s32*)(p + 0x248);
        args.f14.b[0] = 0;
        args.f14.b[1] = 0;
        args.f14.b[2] = 0;
        args.f14.b[3] = a;
        args.ptr = mtx;
        *(s8*)&args.b1d = -1;
        args.b2d = 1;
        pos = *(JGeometry::TVec3<f32>*)(p + 0xc);
        pos.z = 0.0f;
        s32 tgt = *(s32*)(p + DEMO_ACTOR_OFFSET(0x260));
        if (*(s32*)(p + 4) < 8) {
            Sprite_DrawTexture(*(void**)((u8*)gGraphicsMgr + 0x20), &pos, tgt, &args);
        }
    }
}

extern "C" void fn_8010F668(float m[3][4], float* v, float s);
extern "C" char* fn_801902C0(void);
extern float lbl_8053C690;
extern float lbl_8053C694;
extern float lbl_8053C69C;
extern float lbl_8053C6A4;
extern float lbl_8053C6A8;
#pragma opt_strength_reduction off
extern "C" void fn_8011395C(char* self) {
    Mtx34_8011395C mtx;
    Mtx34_8011395C rot;
    float v0[3];
    float v1[3];
    PSMTXTrans(mtx.m, *(float*)(self + 0xc), *(float*)(self + 0x10), *(float*)(self + 0x14));
    v0[0] = 1.0f;
    v0[1] = 0.0f;
    v0[2] = 0.0f;
    fn_8010F668(mtx.m, v0, lbl_8053C6A4);
    rot.m[2][3] = lbl_8053C69C; rot.m[1][3] = lbl_8053C69C; rot.m[0][3] = lbl_8053C69C;
    rot.m[2][2] = lbl_8053C69C; rot.m[1][2] = lbl_8053C69C; rot.m[0][2] = lbl_8053C69C;
    rot.m[2][1] = lbl_8053C69C; rot.m[1][1] = lbl_8053C69C; rot.m[0][1] = lbl_8053C69C;
    rot.m[2][0] = lbl_8053C69C; rot.m[1][0] = lbl_8053C69C; rot.m[0][0] = lbl_8053C69C;
    v1[0] = lbl_8053C69C;
    v1[1] = lbl_8053C69C;
    v1[2] = lbl_8053C690;
    fn_8010F668(rot.m, v1, *(float*)(self + DEMO_ACTOR_OFFSET(0x258)));
    PSMTXConcat(mtx.m, rot.m, mtx.m);
    if (*(u8*)(self + 0x234) != 0) {
        (*(int*)(self + 0x24c))++;
    }
    switch (*(int*)(self + 0x240)) {
    case 0:
    case 2:
        if (*(int*)(self + 0x24c) >= sPhaseEnd[*(int*)(self + 0x240)]) {
            *(int*)(self + 0x24c) = sPhaseStart[*(int*)(self + 0x240)];
        }
        break;
    case 1:
        if (*(int*)(self + 0x24c) >= sPhaseEnd[*(int*)(self + 0x240)]) {
            *(int*)(self + 0x240) = 2;
        }
        break;
    }
    int idx = sModelIds[*(int*)(self + 0x238)];
    int cnt = *(int*)(self + 0x24c);
    char* e = fn_801902C0() + idx * 0x60 + 8;
    if (*(void**)(e + 0x3c) != 0 && *(u8*)(e + 0x5c) == 0) {
        *(u8*)(e + 0x5c) = 1;
        *(float*)(e + 0) = 0.5f;
        *(float*)(e + 4) = 0.5f;
        *(float*)(e + 8) = 0.5f;
        JMath::gekko_ps_copy12(e + 0xc, &mtx);
        *(float*)(e + 0x48) = -1.0f;
        *(int*)(e + 0x4c) = cnt;
        *(int*)(e + 0x54) = 0;
        *(int*)(e + 0x58) = 2;
    }
}
#pragma opt_strength_reduction reset
static inline void drawSprite_80113B54(char* self, int arg, char* name, void* record) {
    s32 idx;
    void* pos;
    pos = self+0xc;
    idx = arg + *(s32*)(self+DEMO_ACTOR_OFFSET(0x274));
    if (*(s32*)(self+4) < 8) {
        void* spr = (*(SpriteResources_80113B54**)((char*)gGameContext+GAME_UI_ARCHIVE))->v6(0x534f4220, name);
        Map_DrawSpriteFrame(*(void**)((char*)gGraphicsMgr+0x20), pos, spr, idx, record, lbl_8053C690, lbl_8053C690);
    }
}
// Draw sprite frame `frame` (plus the actor's frame offset at 0x274) at the actor's ground position:
// on the GBA, and on the TV when the actor is in a TV room. Frame 0x1d6 comes from
// enemy_both2_sob.bin, all others from enemy_gc_sob.bin.
extern "C" void Enemy_DrawSpriteFrame(char* self, int frame) {
    JGeometry::TVec3<f32> drawPos;
    DrawRec tvRec;
    DrawRec gbaRec;

    drawPos = *(JGeometry::TVec3<f32>*)(self + 0xc);
    drawPos.y = *(f32*)(self + 0x28);

    if (frame == 0x1d6) {
        Actor_DrawShadow(*(s32*)(self + 4), &drawPos, &gbaRec, 7, gEnemyBoth2SobName, frame + *(s32*)(self + DEMO_ACTOR_OFFSET(0x274)), 0);
        drawSprite_80113B54(self, frame, gEnemyBoth2SobName, &tvRec);
    } else {
        Actor_DrawShadow(*(s32*)(self + 4), &drawPos, &gbaRec, 7, gEnemyGcSobName, frame + *(s32*)(self + DEMO_ACTOR_OFFSET(0x274)), 0);
        drawSprite_80113B54(self, frame, gEnemyGcSobName, &tvRec);
    }
}
#pragma opt_propagation on
extern "C" int fn_80113E98(char* self) {
    switch (*(int*)(self + 0x23c)) {
    case 10:
    case 0x11:
        return 1;
    }
    return 0;
}

#if !defined(VERSION_G4SP01)
extern "C" void* GetActorPool();
extern "C" s32 ActorPool_FindFirstOfType(void*,u32);
extern "C" void* ActorPool_GetByHandle(void*,s32);
extern "C" void fn_802B3A3C(void*);
extern "C" void Sev2_ClearField_0x280(void*);
extern "C" u8* sManager__8JUTVideo;
extern "C" u8 fn_8038BD08(s32,s32,s32,const JGeometry::TVec3f&,s32);
extern "C" void DemoState_PauseClock(void*);
extern "C" void* getInstance__10ScreenFadeFv();
extern "C" void fn_80119998(void*,s32,s32,s32,s32,s32,s32,s32);
extern "C" void fn_80230BF4(s32,s32);
extern "C" void ReleaseEmitter(void*);
extern "C" void Actor_CreateByID(void*,u32,s32,void*,s32,s32,s32);
extern "C" void* lbl_8053AD70;
extern "C" void fn_8037AD00(void*,s32);
extern "C" void detach__5ActorFv(void*);
extern "C" void GetAreaManager(void);
extern "C" void setRoomSwitch(void*,s32,s32,s32);
extern "C" s32 Talk_GetRequestingPlayer(s32);
extern "C" void AnmSeqCtrl_SetSeq(char*,s32,s32,s32);
extern "C" void AnmSeqCtrl_SetFrame(char*,...);
extern f32 lbl_8053C678;
extern f32 lbl_8053C688;
extern f32 lbl_8053C68C;
extern f32 lbl_8053C6AC;

static inline void* findActor(u32 kind) {
    s32 handle = ActorPool_FindFirstOfType(GetActorPool(), kind);
    return ActorPool_GetByHandle(GetActorPool(), handle);
}

static inline void notifyActors() {
    void* actor = findActor(0x53574556);
    if (actor) fn_802B3A3C(actor);
    actor = findActor(0x53455632);
    if (actor) Sev2_ClearField_0x280(actor);
}

static inline void deleteEffects(char* self) {
    if (*(void**)(self + DEMO_ACTOR_OFFSET(0x2a0))) { ReleaseEmitter(*(void**)(self + DEMO_ACTOR_OFFSET(0x2a0))); *(void**)(self + DEMO_ACTOR_OFFSET(0x2a0)) = 0; }
    if (*(void**)(self + DEMO_ACTOR_OFFSET(0x29c))) { ReleaseEmitter(*(void**)(self + DEMO_ACTOR_OFFSET(0x29c))); *(void**)(self + DEMO_ACTOR_OFFSET(0x29c)) = 0; }
    for (s32 i = 0; i < 7; i++) {
        ReleaseEmitter(*(void**)(self + DEMO_ACTOR_OFFSET(0x2a8) + i * 4)); *(void**)(self + DEMO_ACTOR_OFFSET(0x2a8) + i * 4) = 0;
        if (i < 2) { ReleaseEmitter(*(void**)(self + DEMO_ACTOR_OFFSET(0x2e8) + i * 4)); *(void**)(self + DEMO_ACTOR_OFFSET(0x2e8) + i * 4) = 0; }
        if (i < 3) { ReleaseEmitter(*(void**)(self + DEMO_ACTOR_OFFSET(0x2c4) + i * 4)); *(void**)(self + DEMO_ACTOR_OFFSET(0x2c4) + i * 4) = 0; }
        if (i < 5) { ReleaseEmitter(*(void**)(self + DEMO_ACTOR_OFFSET(0x2d0) + i * 4)); *(void**)(self + DEMO_ACTOR_OFFSET(0x2d0) + i * 4) = 0; }
    }
    if (*(void**)(self + DEMO_ACTOR_OFFSET(0x2a4))) { ReleaseEmitter(*(void**)(self + DEMO_ACTOR_OFFSET(0x2a4))); *(void**)(self + DEMO_ACTOR_OFFSET(0x2a4)) = 0; }
    if (*(void**)(self + DEMO_ACTOR_OFFSET(0x2e4))) { ReleaseEmitter(*(void**)(self + DEMO_ACTOR_OFFSET(0x2e4))); *(void**)(self + DEMO_ACTOR_OFFSET(0x2e4)) = 0; }
}

static inline void spawnAppearEffects(char* self) {
    for (s32 i = 0; i < 7; i++) {
        *(s32*)(self + DEMO_ACTOR_OFFSET(0x2a8) + i * 4) = SpawnParticleEffect(*(void**)(self + 4), self + 0xc, sAppearEffects[i], 0, 0.5f, 2, 0, 0, 1);
    }
}

static inline void placePlayers(char* self, JGeometry::TVec3f& pos) {
    pos = *(JGeometry::TVec3f*)(self + 0x24);
    pos.y += 48.0f;
    pos.x -= 36.0f;
    for (s32 i = 0; i < 4; i++) {
        if (i > 0) pos.x += 24.0f;
        SetPlayerPoseAtPosition(i, &pos, 63, 255, -128, -128, 1);
        fn_80230BF4(i, 3);
    }
}

static inline void spawnVariantActor(char* self, JGeometry::TVec3f& pos) {
    s32 kind = *(s32*)(self + 0x238);
    if (kind < 6) {
        pos = *(JGeometry::TVec3f*)(self + 0x24);
        pos.z = 20.0f;
        Actor_CreateByID(GetActorPool(), 0x43524e56, *(s32*)(self + 4), &pos, kind, -1, -1);
    }
}

static inline u8 stateMessage(char* self, const s32* messages, const JGeometry::TVec3f& pos, JGeometry::TVec3f& argument) {
    s32 room = *(s32*)(self + 4);
    argument = pos;
    return fn_8038BD08(0, messages[*(s32*)(self + 0x238)], room, argument, 0x62);
}

extern "C" void fn_80113EC4(char* self, s32 state) {
    JGeometry::TVec3f playerPos;
    JGeometry::TVec3f screenPos;
    JGeometry::TVec3f screenArg;
    JGeometry::TVec3f fixedPos;
    JGeometry::TVec3f dropPos;
    JGeometry::TVec3f spawnPos;
    JGeometry::TVec3f finalPos;
    switch (state) {
    case 2:
        self[0x234] = 0;
        for (s32 i = 0; i < 5; i++) {
            u8* emitter = *(u8**)(self + DEMO_ACTOR_OFFSET(0x2d0) + i * 4);
            *(u32*)(emitter + 0xf4) |= 1;
            *(s32*)(emitter + 0x24) = 1;
            *(void**)(self + DEMO_ACTOR_OFFSET(0x2d0) + i * 4) = 0;
        }
        { u8* ctx = (u8*)GetDemoState(); ctx[2] = 1; }
        for (s32 i = 0; i < 4; i++) {
            playerPos = *(JGeometry::TVec3f*)GetPlayerPosition(i);
            u16 angle = ((u32(*)(s32))fn_8023CBC0)(i);
            SetPlayerPoseAtPosition(i, &playerPos, angle, 255, 0, 0, 1);
        }
        break;
    case 3: {
        self[0x234] = 1;
        *(s32*)(self + 0x240) = 1;
        *(s32*)(self + 0x24c) = sPhaseStart[1];
        *(s32*)(self + DEMO_ACTOR_OFFSET(0x2c4)) = SpawnParticleEffect(*(void**)(self + 4), self + 0xc, 0x2ae, 0, 0.5f, 2, 0, 0, 1);
        *(s32*)(self + 0x2c8) = SpawnParticleEffect(*(void**)(self + 4), self + 0xc, sVariantEffectsC[*(s32*)(self + 0x238)], 0, 0.5f, 2, 0, 0, 1);
        *(s32*)(self + 0x2cc) = SpawnParticleEffect(*(void**)(self + 4), self + 0xc, sVariantEffectsD[*(s32*)(self + 0x238)], 0, 0.5f, 2, 0, 0, 1);
        *(s32*)(self + DEMO_ACTOR_OFFSET(0x2a4)) = SpawnParticleEffect(*(void**)(self + 4), self + 0xc, sVariantEffectsE[*(s32*)(self + 0x238)], 0, 1.0f, 2, 0, 0, 1);
        notifyActors();
        Actor_PlaySound(self, 0x400d5, 0);
        break;
    }
    case 4:
        switch (*(s32*)(self + 0x238)) {
        case 6: Sound_StartBgm((void*)gSoundMgr, 0x100000f, 0, 0); break;
        default: Sound_StartBgm((void*)gSoundMgr, 0x100001c, 0, 0); break;
        }
        self[0x233] = 1;
        break;
    case 5: {
        u8* render = *(u8**)(sManager__8JUTVideo + 4);
        screenPos.x = (s32)*(u16*)(render + 4) / 2.0f;
        screenPos.y = (s32)*(u16*)(render + 6) / 2.0f;
        screenPos.z = 0.0f;
        screenPos.y += -16.0f;
        PlayerMgr_OfferInteraction(0, *(u32*)(self + 4), *(void**)(self + 0x198), 1, 0);
        if (stateMessage(self, sMessageIds, screenPos, screenArg))
            DemoState_PauseClock(GetDemoState());
        break;
    }
    case 6: {
        self[0x233] = 0;
        spawnAppearEffects(self);
        *(s32*)(self + DEMO_ACTOR_OFFSET(0x29c)) = SpawnParticleEffect(*(void**)(self + 4), self + 0xc, sVariantEffectsA[*(s32*)(self + 0x238)], 0, 0.5f, 2, 0, 0, 1);
        *(s32*)(self + DEMO_ACTOR_OFFSET(0x2a0)) = SpawnParticleEffect(*(void**)(self + 4), self + 0xc, sVariantEffectsB[*(s32*)(self + 0x238)], 0, 1.0f, 2, 0, 0, 1);
        Actor_PlaySound(self, 0x30082, 0);
        { u8* ctx = (u8*)GetDemoState(); ctx[2] = 0; }
        break;
    }
    case 7:
        self[0x230] = 0;
        self[0x232] = 1;
        break;
    case 8: {
        u8* emitter = *(u8**)(self + DEMO_ACTOR_OFFSET(0x2e4));
        if (emitter) {
            *(u32*)(emitter + 0xf4) |= 1;
            *(s32*)(emitter + 0x24) = 1;
            *(void**)(self + DEMO_ACTOR_OFFSET(0x2e4)) = 0;
        }
        break;
    }
    case 9: {
        fn_80119998(getInstance__10ScreenFadeFv(), 180, 0, 0, 0, 1, 0, 0);
        *(s32*)(self + 0x248) = 1;
        placePlayers(self, dropPos);
        if (*(s32*)(self + 0x238) == 0) { u8* ctx = (u8*)GetDemoState(); ctx[2] = 1; }
        else self[0x232] = 0;
        deleteEffects(self);
        s32 kind = *(s32*)(self + 0x238);
        if (kind != 0 && kind < 6) {
            spawnPos = *(JGeometry::TVec3f*)(self + 0x24);
            spawnPos.z = 20.0f;
            Actor_CreateByID(GetActorPool(), 0x43524e56, *(s32*)(self + 4), &spawnPos, kind, -1, -1);
        }
        break;
    }
    case 10: {
        fn_8037AD00(lbl_8053AD70, *(s32*)(self + 0x238));
        *(s32*)(self + 0x248) = 0;
        detach__5ActorFv(self);
        s32 flag = *(s32*)(self + 0x244);
        if (flag > 0) setRoomSwitch(((void*(*)())GetAreaManager)(), flag, 1, 255);
        break;
    }
    case 11:
        self[0x232] = 1;
        *(f32*)(self + DEMO_ACTOR_OFFSET(0x254)) = 0.0f;
        AnmSeqCtrl_SetSeq(self + DEMO_ACTOR_OFFSET(0x264), 4, 2, 0);
        ((void(*)(char*, f32))AnmSeqCtrl_SetFrame)(self + DEMO_ACTOR_OFFSET(0x264), 0.0f);
        break;
    case 12:
        AnmSeqCtrl_SetSeq(self + DEMO_ACTOR_OFFSET(0x264), 5, 0, 0);
        ((void(*)(char*, f32))AnmSeqCtrl_SetFrame)(self + DEMO_ACTOR_OFFSET(0x264), 0.0f);
        break;
    case 13:
        PlayerMgr_OfferInteraction(0, *(u32*)(self + 4), *(void**)(self + 0x198), 1, 0);
        Talk_GetRequestingPlayer(*(s32*)(self + 0x198));
        fixedPos.set(0.0f, -16.0f, 0.0f);
        fn_8038BD08(0, 0x14b, *(s32*)(self + 4), fixedPos, 0x4022);
        DemoState_PauseClock(GetDemoState());
        break;
    case 15:
        self[0x11d] = 0;
        *(f32*)(self + 0x14) = 20.0f;
        SpawnParticleEffect(*(void**)(self + 4), self + 0xc, 0x20, 0, 1.0f, 0, 0, 0, 1);
        SpawnParticleEffect(*(void**)(self + 4), self + 0xc, 0x21, 0, 1.0f, 0, 0, 0, 1);
        Actor_PlaySound(self, 0x400d9, 0);
        break;
    case 16:
        self[0x11d] = 1;
        *(s32*)(self + DEMO_ACTOR_OFFSET(0x2e8)) = SpawnParticleEffect(*(void**)(self + 4), self + 0xc, 0x32c, 0, 1.0f, 0, 0, 0, 1);
        *(s32*)(self + 0x2ec) = SpawnParticleEffect(*(void**)(self + 4), self + 0xc, 0x183, 0, 1.0f, 0, 0, 0, 1);
        AnmSeqCtrl_SetSeq(self + DEMO_ACTOR_OFFSET(0x264), 2, 2, 0);
        ((void(*)(char*, f32))AnmSeqCtrl_SetFrame)(self + DEMO_ACTOR_OFFSET(0x264), 0.0f);
        break;
    case 17: {
        { u8* ctx = (u8*)GetDemoState(); ctx[2] = 0; }
        fn_8037AD00(lbl_8053AD70, *(s32*)(self + 0x238));
        *(s32*)(self + 0x248) = 0;
        for (s32 i = 0; i < 2; i++) {
            u8* emitter = *(u8**)(self + DEMO_ACTOR_OFFSET(0x2e8) + i * 4);
            if (emitter) {
                *(u32*)(emitter + 0xf4) |= 1;
                *(s32*)(emitter + 0x24) = 1;
                *(void**)(self + DEMO_ACTOR_OFFSET(0x2e8) + i * 4) = 0;
            }
        }
        detach__5ActorFv(self);
        s32 flag = *(s32*)(self + 0x244);
        if (flag > 0) {
            setRoomSwitch(((void*(*)())GetAreaManager)(), flag, 1, 255);
            spawnVariantActor(self, finalPos);
        }
        break;
    }
    case 0: case 1: case 14: default: break;
    }
    *(s32*)(self + 0x23c) = state;
}
#pragma opt_common_subs reset
// Advance the actor's scripted state at the scheduled demo frames for its variant.
extern "C" void fn_80114860(char* actor) {
    s32 demoFrame = *(s32*)((u8*)GetDemoState() + 8);
    switch (*(s32*)(actor + 0x238)) {
    case 0: {
        if (demoFrame == lbl_8046486C[2]) {
            ((StateActor80113788*)actor)->setState(2);
        } else if (demoFrame == lbl_8046486C[3]) {
            ((StateActor80113788*)actor)->setState(3);
        } else if (demoFrame == lbl_8046486C[4]) {
            ((StateActor80113788*)actor)->setState(4);
        } else if (demoFrame == lbl_8046486C[5]) {
            ((StateActor80113788*)actor)->setState(5);
        } else if (demoFrame == lbl_8046486C[6]) {
            ((StateActor80113788*)actor)->setState(6);
        } else if (demoFrame == lbl_8046486C[7]) {
            ((StateActor80113788*)actor)->setState(7);
        } else if (demoFrame == lbl_8046486C[9]) {
            ((StateActor80113788*)actor)->setState(9);
        } else if (demoFrame == lbl_8046486C[11]) {
            ((StateActor80113788*)actor)->setState(11);
        } else if (demoFrame == lbl_8046486C[12]) {
            ((StateActor80113788*)actor)->setState(12);
        } else if (demoFrame == lbl_8046486C[13]) {
            ((StateActor80113788*)actor)->setState(13);
        } else if (demoFrame == lbl_8046486C[14]) {
            ((StateActor80113788*)actor)->setState(14);
        } else if (demoFrame == lbl_8046486C[15]) {
            ((StateActor80113788*)actor)->setState(15);
        } else if (demoFrame == lbl_8046486C[16]) {
            ((StateActor80113788*)actor)->setState(16);
        } else if (demoFrame == lbl_8046486C[17]) {
            ((StateActor80113788*)actor)->setState(17);
        }
    }
    break;
    default: {
        if (demoFrame == lbl_8046486C[2]) {
            ((StateActor80113788*)actor)->setState(2);
        } else if (demoFrame == lbl_8046486C[3]) {
            ((StateActor80113788*)actor)->setState(3);
        } else if (demoFrame == lbl_8046486C[4]) {
            ((StateActor80113788*)actor)->setState(4);
        } else if (demoFrame == lbl_8046486C[5]) {
            ((StateActor80113788*)actor)->setState(5);
        } else if (demoFrame == lbl_8046486C[6]) {
            ((StateActor80113788*)actor)->setState(6);
        } else if (demoFrame == lbl_8046486C[7]) {
            ((StateActor80113788*)actor)->setState(7);
        } else if (demoFrame == lbl_8046486C[9]) {
            ((StateActor80113788*)actor)->setState(9);
        } else if (demoFrame == lbl_8046486C[10]) {
            ((StateActor80113788*)actor)->setState(10);
        }
    }
    break;
    }
}

#endif

extern "C" void fn_8010DF58(char*);
extern "C" void fn_80113790(char*);
extern "C" void Enemy_DrawSpriteFrame(char*, int);
extern int lbl_80464830[];
extern "C" void fn_80114C1C(char* self) {
    fn_8010DF58(self);
    fn_80113790(self);
    switch (*(int*)(self + 0x23c)) {
    case 0x10:
        Enemy_DrawSpriteFrame(self, 0x1d6);
        break;
    default:
        if (*(unsigned char*)(self + 0x232) != 0) {
            Enemy_DrawSpriteFrame(self, lbl_80464830[*(int*)(self + 0x238)]);
        }
        break;
    }
}

// Advance the actor's scripted states, dialogue, animation, and particle effects.
extern "C" void fn_80114C98(char* actor) {
    JGeometry::TVec3f playerPosition;
    JGeometry::TVec3f heightAdjustedPosition;
    JGeometry::TVec3f offsetPosition;
    s32 state;
    s32 playerAlpha;
    s32 emitterIndex;
    char* emitterSlot;
    s32 playerIndex;
    s32 k;
    char* positionQueue;
    char* emitter;
    fn_8010DF78(actor);
    state = *(s32*)(actor + 0x23c);
    switch (state) {
    case 0:
    case 1:
    case 10:
    case 0x11:
        break;
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16: {
        offsetPosition = *(JGeometry::TVec3f*)(actor + 0xc);
        offsetPosition.y = offsetPosition.y + lbl_8053C67C;
        Camera_AddFocusPoint(*(void**)((char*)gGraphicsMgr + 0x24), &offsetPosition);
        emitter = *(char**)((char*)gGraphicsMgr + 0x24);
        if (*(u8*)(emitter + 0x7f5) == 0) {
            emitter[0x7f4] = 1;
            *(s32*)(emitter + 0x7f8) = 4;
            *(f32*)(emitter + 0x7fc) = offsetPosition.x;
            *(f32*)(emitter + 0x800) = offsetPosition.y;
            *(f32*)(emitter + 0x804) = offsetPosition.z;
            emitter[0x7f6] = 0;
        }
        break;
    }
    default: {
        heightAdjustedPosition = *(JGeometry::TVec3f*)(actor + 0xc);
        heightAdjustedPosition.y = heightAdjustedPosition.y + (lbl_8053C680 + ((*(f32*)(actor + 0x28) - *(f32*)(actor + 0x10)) - lbl_8053C67C));
        Camera_AddFocusPoint(*(void**)((char*)gGraphicsMgr + 0x24), &heightAdjustedPosition);
        emitter = *(char**)((char*)gGraphicsMgr + 0x24);
        if (*(u8*)(emitter + 0x7f5) == 0) {
            emitter[0x7f4] = 1;
            *(s32*)(emitter + 0x7f8) = 4;
            *(f32*)(emitter + 0x7fc) = heightAdjustedPosition.x;
            *(f32*)(emitter + 0x800) = heightAdjustedPosition.y;
            *(f32*)(emitter + 0x804) = heightAdjustedPosition.z;
            emitter[0x7f6] = 0;
        }
        break;
    }
    }
    switch (*(s32*)(actor + 0x23c)) {
    case 0: {
        Sound_StartBgm((void*)gSoundMgr, 0x100001b, 0, 0);
        ((StateActor80113788*)actor)->setState(1);
        break;
    }
    case 1:
    case 2:
        break;
    case 3: {
        for (playerIndex = 0; playerIndex < 4; playerIndex++) {
            emitterIndex = (u8)GetPlayerDrawAlpha(playerIndex) - 2;
            if (emitterIndex <= 0x1e) {
                emitterIndex = 0;
            }
            playerPosition = *(JGeometry::TVec3f*)GetPlayerPosition(playerIndex);
            SetPlayerPoseAtPosition(playerIndex, &playerPosition, (u16)fn_8023CBC0(playerIndex), (u8)emitterIndex, -0x80, -0x80, 1);
        }
        if (*(s32*)((char*)GetDemoState() + 8) == 0x1b8) {
            Sound_StopBgm(gSoundMgr, 0x3c);
        }
        emitter = (char*)fn_8016A3AC();
        if (*(u8*)(emitter + 0x1ef) == 0 && *(u32*)(actor + DEMO_ACTOR_OFFSET(0x2e4)) == 0) {
            *(s32*)(actor + DEMO_ACTOR_OFFSET(0x2e4)) = SpawnParticleEffect(*(void**)(actor + 4), actor + 0xc, 0x54c, 0, lbl_8053C690, 0, 0, 0, 1);
        }
        break;
    }
    case 4: {
        ApproachByStep(actor + DEMO_ACTOR_OFFSET(0x25c), lbl_8053C6B8, lbl_8053C6BC);
        ApproachByStep(actor + DEMO_ACTOR_OFFSET(0x254), lbl_8053C6C0, lbl_8053C6C4);
        *(f32*)(actor + 0x10) = *(f32*)(actor + 0x10) - *(f32*)(actor + DEMO_ACTOR_OFFSET(0x254));
        if (*(f32*)(actor + 0x10) <= *(f32*)(actor + 0x28) - lbl_8053C684) {
            *(f32*)(actor + 0x10) = *(f32*)(actor + 0x28) - lbl_8053C684;
        }
        *(s32*)(actor + 0x248) = *(s32*)(actor + 0x248) + 2;
        if (*(s32*)(actor + 0x248) >= 0xe1) {
            *(s32*)(actor + 0x248) = 0xe1;
        }
        break;
    }
    case 5: {
        if (stateEventFlag(*(s32*)(actor + 0x238))) {
            *(u8*)((char*)gGameContext + 0x85) = 2;
        }
        *(s32*)(actor + 0x248) = 0xe1;
        if (((u8*)GetDemoState())[1] == 0) {
            ApproachByStep(actor + DEMO_ACTOR_OFFSET(0x25c), lbl_8053C69C, lbl_8053C6C8);
        }
        PlayerMgr_OfferInteraction(0, *(u32*)(actor + 4), *(void**)(actor + 0x198), 1, 0);
        if (Talk_PollMessageDone(0)) {
            Talk_TryFinish(0);
            GetDemoState();
            DemoState_ResumeClock();
            break;
        }
        if (stateRequestFlag(*(s32*)(actor + 0x238))) {
            fn_80387494(0);
            GetDemoState();
            DemoState_ResumeClock();
        }
        break;
    }
    case 6: {
        s32 messageId = *(s32*)((char*)GetDemoState() + 8);
        switch (messageId) {
        case 0x43d:
            Actor_PlaySound(actor, 0x30082, 0);
            break;
        case 0x46a:
            Actor_PlaySound(actor, 0x30082, 0);
            Actor_PlaySound(actor, 0x30083, 0);
            break;
        }
        break;
    }
    case 7:
    case 8:
    case 9:
    case 10:
        break;
    case 11:
        ApproachByStep(actor + 0x10, *(f32*)(actor + 0x28), lbl_8053C6CC);
        break;
    case 12:
        break;
    case 13: {
        PlayerMgr_OfferInteraction(0, *(u32*)(actor + 4), *(void**)(actor + 0x198), 1, 0);
        if (Talk_PollMessageDone(0)) {
            Talk_TryFinish(0);
            GetDemoState();
            DemoState_ResumeClock();
        }
        break;
    }
    case 14:
    case 15:
        break;
    case 16: {
        emitterSlot = actor;
        for (emitterIndex = 0; emitterIndex < 2; emitterIndex++) {
            emitter = *(char**)(emitterSlot + DEMO_ACTOR_OFFSET(0x2e8));
            if (emitter != 0) {
                UpdateEmitterPosition(emitter, actor + 0xc, 0, 0, 1);
                emitter = *(char**)(emitterSlot + DEMO_ACTOR_OFFSET(0x2e8));
                emitter[0xbc] = 0x2d;
                emitter[0xbd] = 0x78;
                *(u8*)(emitter + 0xbe) = 0xff;
            }
            emitterSlot += 4;
        }
        break;
    }
    case 17:
        break;
    }
    if (*(u8*)(actor + 0x233) != 0) {
        *(f32*)(actor + DEMO_ACTOR_OFFSET(0x258)) = *(f32*)(actor + DEMO_ACTOR_OFFSET(0x258)) + *(f32*)(actor + DEMO_ACTOR_OFFSET(0x25c));
    }
    fn_801D1C18(actor + DEMO_ACTOR_OFFSET(0x264));
    if (*(u8*)(actor + 0x230) != 0) {
        fn_8011395C(actor);
    }
}

extern "C" void fn_8010DF98(char* self);
extern "C" void AnmSeqCtrl_SetSequenceTable(char* p, char* s, s32 n);
extern "C" void AnmSeqCtrl_SetSeq(char* p, s32 a, s32 b, s32 c);
extern "C" void AnmSeqCtrl_SetFrame(char* p, ...);
extern "C" s32 SpawnParticleEffect(void* obj, void* v, u16 a, s32 b, f32 c, u32 d, s32 e, s32 f, s32 g);
extern "C" void GetAreaManager(void);
extern "C" void fn_802D7440(s32 a);
extern "C" void* gGameContext;
extern "C" void* lbl_80539F00;
extern "C" f32 lbl_8053C680;
extern "C" f32 lbl_8053C6B8;
extern "C" f32 lbl_8053C6BC;
extern "C" f32 lbl_8053C6C0;
extern "C" f32 lbl_8053C6C4;
extern "C" f32 lbl_8053C6C8;
extern "C" f32 lbl_8053C6CC;
extern "C" s32 gPadState;
extern "C" char gSaveSlots[];
extern "C" void fn_8010DF78(void* p);
extern "C" void Camera_AddFocusPoint(void* p, void* v);
extern "C" void Sound_StartBgm(void* a, u32 b, s32 c, s32 d);
extern "C" s32 GetPlayerDrawAlpha(s32 i);
extern "C" void* GetPlayerPosition(s32 i);
extern "C" u16 fn_8023CBC0(s32 i);
extern "C" void SetPlayerPoseAtPosition(s32 i, void* v, u16 a, u8 b, s32 c, s32 d, s32 e);
extern "C" void* fn_8016A3AC(void);
extern "C" void UpdateEmitterPosition(void* obj, void* p, s32 a, s32 b, s32 c);
extern "C" void ApproachByStep(void* p, f32 a, f32 b);
extern "C" void fn_801D1C18(void* p);
extern "C" void PlayerMgr_OfferInteraction(s32 a, u32 b, void* c, s32 d, s32 e);
extern "C" u8 Talk_PollMessageDone(s32 a);
extern "C" void Talk_TryFinish(s32 a);
extern "C" void fn_80387494(s32 a);
extern "C" void DemoState_ResumeClock(void);
extern "C" void* Pad_IsTriggered(void* a, u32 b, s32 c);
extern "C" void Actor_PlaySound(void* a, u32 b, u32 c);
extern "C" void fn_80115248(char* self) {
    typedef JGeometry::TVec3<f32> Vec3f;
    struct Local {
        static inline s32 spawn(char* self, const u32& flags, const u16& id, Vec3f* pos) {
            return SpawnParticleEffect(*(void**)(self + 0x4), pos, id, 0, 1.0f, flags, 0, 0, 1);
        }
        static inline void spawnAll(char* self, Vec3f* vec) {
            vec[0] = *(Vec3f*)(self + 0xc);
            vec[1] = Vec3f(*(f32*)(self + 0x24) - 80.0f, *(f32*)(self + 0x28) - 48.0f, 0.0f);
            vec[2] = Vec3f(*(f32*)(self + 0x24) + 80.0f, *(f32*)(self + 0x28) - 48.0f, 0.0f);
            vec[3] = Vec3f(*(f32*)(self + 0x24) - 80.0f, *(f32*)(self + 0x28) + 48.0f, 0.0f);
            vec[4] = Vec3f(*(f32*)(self + 0x24) + 80.0f, *(f32*)(self + 0x28) + 48.0f, 0.0f);
            for (s32 i = 0; i < 5; i++) {
                *(s32*)(self + DEMO_ACTOR_OFFSET(0x2d0) + i * 4) = spawn(self, lbl_804648F4[i], lbl_804648E8[i], &vec[i]);
            }
        }
    };
    Vec3f vec[5];
    fn_8010DF98(self);
    *(u32*)(self + 0x238) = *(u32*)(self + 0x90) & 0xff;
    *(u32*)(self + 0x244) = (*(u32*)(self + 0x90) >> 22) & 0x1f;
    *(s32*)(self + DEMO_ACTOR_OFFSET(0x260)) = (s32)((JKRArchive*)*(void**)((char*)gGameContext + GAME_UI_ARCHIVE))->getResource(0x3f3f3f3f, (const char*)lbl_80539F00);
    AnmSeqCtrl_SetSequenceTable(self + DEMO_ACTOR_OFFSET(0x264), lbl_8049D820, 7);
    switch (*(s32*)(self + 0x238)) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        AnmSeqCtrl_SetSeq(self + DEMO_ACTOR_OFFSET(0x264), 4, 2, 0);
        break;
    case 6:
    default:
        AnmSeqCtrl_SetSeq(self + DEMO_ACTOR_OFFSET(0x264), 6, 2, 0);
        break;
    }
    ((void(*)(char*,f32))AnmSeqCtrl_SetFrame)(self + DEMO_ACTOR_OFFSET(0x264), 0.0f);
    *(f32*)(self + 0x10) -= 32.0f;
    Local::spawnAll(self, vec);
    ((void (*)(void*, s32))fn_802D7440)(((void* (*)())GetAreaManager)(), 0);
}

extern "C" void ReleaseEmitter(void* handle);
extern "C" void __dl__FPv(void* p);
extern "C" void __dt__13Base_8010E074Fv(void* p, s32 how);
extern "C" void* fn_80115430(char* p, s16 freeFlag) {
    extern void* lbl_8049D83C[];
    extern void* lbl_8049CC34[];
    if (p != 0) {
        *(void**)p = lbl_8049D83C;
        if (*(void**)(p + DEMO_ACTOR_OFFSET(0x2a0)) != 0) {
            ReleaseEmitter(*(void**)(p + DEMO_ACTOR_OFFSET(0x2a0)));
            *(s32*)(p + DEMO_ACTOR_OFFSET(0x2a0)) = 0;
        }
        if (*(void**)(p + DEMO_ACTOR_OFFSET(0x29c)) != 0) {
            ReleaseEmitter(*(void**)(p + DEMO_ACTOR_OFFSET(0x29c)));
            *(s32*)(p + DEMO_ACTOR_OFFSET(0x29c)) = 0;
        }
        s32 i = 0;
        char* q = p;
        for (; i < 7; i++) {
            ReleaseEmitter(*(void**)(q + DEMO_ACTOR_OFFSET(0x2a8)));
            *(s32*)(q + DEMO_ACTOR_OFFSET(0x2a8)) = 0;
            if (i < 2) {
                ReleaseEmitter(*(void**)(q + DEMO_ACTOR_OFFSET(0x2e8)));
                *(s32*)(q + DEMO_ACTOR_OFFSET(0x2e8)) = 0;
            }
            if (i < 3) {
                ReleaseEmitter(*(void**)(q + DEMO_ACTOR_OFFSET(0x2c4)));
                *(s32*)(q + DEMO_ACTOR_OFFSET(0x2c4)) = 0;
            }
            if (i < 5) {
                ReleaseEmitter(*(void**)(q + DEMO_ACTOR_OFFSET(0x2d0)));
                *(s32*)(q + DEMO_ACTOR_OFFSET(0x2d0)) = 0;
            }
            q += 4;
        }
        if (*(void**)(p + DEMO_ACTOR_OFFSET(0x2a4)) != 0) {
            ReleaseEmitter(*(void**)(p + DEMO_ACTOR_OFFSET(0x2a4)));
            *(s32*)(p + DEMO_ACTOR_OFFSET(0x2a4)) = 0;
        }
        if (*(void**)(p + DEMO_ACTOR_OFFSET(0x2e4)) != 0) {
            ReleaseEmitter(*(void**)(p + DEMO_ACTOR_OFFSET(0x2e4)));
            *(s32*)(p + DEMO_ACTOR_OFFSET(0x2e4)) = 0;
        }
        if (p + DEMO_ACTOR_OFFSET(0x264) != 0 && p + DEMO_ACTOR_OFFSET(0x288) != 0) {
            *(void**)(p + DEMO_ACTOR_OFFSET(0x288)) = lbl_8049CC34;
        }
        __dt__13Base_8010E074Fv(p, 0);
        if (freeFlag > 0) {
            __dl__FPv(p);
        }
    }
    return p;
}

extern "C" char lbl_8049D83C[];
extern "C" s32 gSoundMgr;
extern "C" f32 lbl_8053C69C;
extern "C" void fn_8010E074(void*);
struct fn_80115590_Arrays {
    u8 pad[DEMO_ACTOR_OFFSET(0x2a8)];
    s32 a2a8[7];
    s32 a2c4[3];
    s32 a2d0[5];
    s32 m2e4;
    s32 a2e8[2];
};
extern "C" void fn_801D267C(void*);
extern "C" void Sound_StopBgm(s32, s32);
static inline void clearEffectSlots(char* self, s32& i) {
    s32 offset = 0;
    for (i = 0; i < 7; offset += 4, i++) {
        *(s32*)(self + offset + DEMO_ACTOR_OFFSET(0x2a8)) = 0;
        if (i < 2) {
            *(s32*)(self + offset + DEMO_ACTOR_OFFSET(0x2e8)) = 0;
        }
        if (i < 3) {
            *(s32*)(self + offset + DEMO_ACTOR_OFFSET(0x2c4)) = 0;
        }
        if (i < 5) {
            *(s32*)(self + offset + DEMO_ACTOR_OFFSET(0x2d0)) = 0;
        }
    }
}

#pragma push
#pragma opt_common_subs off
#pragma opt_strength_reduction off
extern "C" void* fn_80115590(char* self) {
    s32 i;

    fn_8010E074(self);
    *(void**)self = lbl_8049D83C;
    *(u8*)(self + 0x230) = 1;
    *(u8*)(self + 0x231) = 1;
    *(u8*)(self + 0x232) = 0;
    *(u8*)(self + 0x233) = 0;
    *(u8*)(self + 0x234) = 1;
    *(s32*)(self + 0x238) = 0;
    *(s32*)(self + 0x23c) = 0;
    *(s32*)(self + 0x240) = 0;
    *(s32*)(self + 0x244) = 0;
    *(s32*)(self + 0x248) = 0;
    *(s32*)(self + 0x24c) = 0;
    *(f32*)(self + DEMO_ACTOR_OFFSET(0x250)) = 0.0f;
    *(f32*)(self + DEMO_ACTOR_OFFSET(0x254)) = 0.0f;
    *(f32*)(self + DEMO_ACTOR_OFFSET(0x258)) = 0.0f;
    *(f32*)(self + DEMO_ACTOR_OFFSET(0x25c)) = 0.0f;
    *(s32*)(self + DEMO_ACTOR_OFFSET(0x260)) = 0;
    fn_801D267C(self + DEMO_ACTOR_OFFSET(0x264));
    *(s32*)(self + DEMO_ACTOR_OFFSET(0x29c)) = 0;
    *(s32*)(self + DEMO_ACTOR_OFFSET(0x2a0)) = 0;
    *(s32*)(self + DEMO_ACTOR_OFFSET(0x2a4)) = 0;
    *(s32*)(self + DEMO_ACTOR_OFFSET(0x2e4)) = 0;
    clearEffectSlots(self, i);
    Sound_StopBgm(gSoundMgr, 0x3c);
    return self;
}
#pragma pop
// The compiler initializes the nine shared JAS memory pools and registers their destructors.
void __sinit_tu_80113788_cpp(void) {}

#undef DEMO_ACTOR_OFFSET
#endif
