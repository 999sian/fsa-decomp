#include "types.h"
#include "JSystem/JGeometry/Box.h"
#include "JSystem/JGeometry/Vec.h"
// Initialize the nine shared JAS pools once and register their destructors.
#include "JSystem/JAudio/JASFakeMatchFSA.h"
#include "Game/ItemBase.h"
#include "Game/PalActorLayout.h"
#include "std/math.h"

struct PendingPositionRequest {
    u8 pad[0x7f4];
    u8 active;
    u8 blocked;
    u8 flag;
    u8 pad7f7;
    u32 state;
    JGeometry::TVec3<f32> position;
};

extern void* gGraphicsMgr;
extern f32 lbl_8053DDC8;
extern const f32 lbl_8053DD28;
extern "C" u8 Camera_IsPointInsideInsetViewport(void* mgr, f32* vec);
extern "C" void Actor_PlaySound(void* this_, s32 p1, s32 p2);
extern "C" void* SpawnParticleEffect(s32 room, void* pos, s32 id, s32 a, s32 b, s32 c, s32 d, s32 e, f32 scale);
u16 sFganPlayerEffectIds[4][2] = { { 0x374, 0x375 }, { 0x378, 0x379 }, { 0x372, 0x373 }, { 0x376, 0x377 } };
u16 lbl_804A1220[4][2] = { { 0x368, 0x369 }, { 0x36c, 0x36d }, { 0x366, 0x367 }, { 0x36a, 0x36b } };
s32 lbl_804A1230[6] = { 4, 4, 4, 4, 2, 4 };
s32 lbl_804A1248[5] = { 2, 2, 2, 2, 5 };
s32 lbl_804A125C[8] = { 4, 4, 4, 4, 4, 4, 4, 4 };
s32 lbl_804A127C[5] = { 4, 4, 4, 8, 4 };
extern u8 lbl_80539F88[8];

struct ActorVt_tu8017C01C {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void setShadow(s32 type, f32 x, f32 y);
    virtual u8 v9(f32 a, f32 b, f32 c);
};

extern "C" void fn_8017C01C(ActorVt_tu8017C01C* this_) {
    Actor_PlaySound(this_, 0x40047, 0);
    this_->setShadow(*(s8*)((char*)this_ + 0x2ba), 8.0f, -16.0f);
}

extern const f32 lbl_8053DD2C;
extern const f32 lbl_8053DD30;
extern "C" void* Archive10_GetResource(u32, const char*);
extern "C" void Actor_DrawTexture(void*, void*, DrawRec*, s32, f32, f32, f32);
#pragma opt_propagation off
// Draws the FGAN sprite and, for spawn variant zero, its translucent shadow.
extern "C" void fn_8017C078(char* actor) {
    const char* resourceTableBase = (const char*)sFganPlayerEffectIds;
    DrawRec draw;
    f32 offsetY = lbl_8053DD28;
    f32 offsetX = offsetY;
    JGeometry::TVec3<f32> savedPosition(*(Vec*)(actor + 0xc));
    f32 spriteMatrix[3][4];
    void* texture;
    u8* tint = (u8*)&draw.w10;
    spriteMatrix[0][3] = offsetY;
    spriteMatrix[1][3] = offsetY;
    spriteMatrix[2][3] = offsetY;
    draw.b1f = 0;
    draw.b2d = 1;
    if (*(u32*)(actor + 0x90) != 0 && *(u32*)(actor + 0x90) != 1) {
        return;
    }
    *(f32*)(actor + 0x14) = lbl_8053DD28;
    switch (*(s32*)(actor + 0x27c)) {
    case 0: {
        const char* const* textureNames = (const char* const*)(resourceTableBase + 0x80);
        texture = Archive10_GetResource('FGAN', textureNames[*(s32*)(actor + 0x268)]);
        break;
    }
    case 1: {
        const char* const* textureNames = (const char* const*)(resourceTableBase + 0xc0);
        texture = Archive10_GetResource('FGAN', textureNames[*(s32*)(actor + 0x268)]);
        const f32 (*spriteOffsets)[2] = (const f32 (*)[2])(resourceTableBase + 0x98);
        offsetX = spriteOffsets[*(s32*)(actor + 0x268)][0];
        offsetY = spriteOffsets[*(s32*)(actor + 0x268)][1];
        break;
    }
    case 2: {
        const char* const* textureNames = (const char* const*)(resourceTableBase + 0xd4);
        texture = Archive10_GetResource('FGAN', textureNames[*(s32*)(actor + 0x268)]);
        offsetY = lbl_8053DD2C;
        break;
    }
    case 3: {
        const char* const* textureNames = (const char* const*)(resourceTableBase + 0xf4);
        texture = Archive10_GetResource('FGAN', textureNames[*(s32*)(actor + 0x268)]);
        break;
    }
    }
    if (*(u32*)(actor + 0x90) == 0) {
        draw.mSubLayer = -2;
        draw.mLayer = 0;
        tint[0] = 0;
        tint[1] = 0;
        tint[2] = 0;
        tint[3] = 100;
        f32 shadowScaleY = lbl_8053DD30 * *(f32*)(actor + 0x2b0);
        spriteMatrix[0][0] = *(f32*)(actor + 0x2ac);
        spriteMatrix[0][1] = lbl_8053DD28;
        spriteMatrix[0][2] = lbl_8053DD28;
        spriteMatrix[1][0] = lbl_8053DD28;
        spriteMatrix[1][1] = shadowScaleY;
        spriteMatrix[1][2] = lbl_8053DD28;
        spriteMatrix[2][0] = lbl_8053DD28;
        spriteMatrix[2][1] = lbl_8053DD28;
        spriteMatrix[2][2] = spriteMatrix[1][1];
        draw.mMatrix = spriteMatrix;
        Actor_DrawTexture(actor, texture, &draw, -1, offsetX, offsetY, lbl_8053DD28);
    }
    *(Vec*)(actor + 0xc) = savedPosition;
    draw.mSubLayer = *(u8*)(actor + 0x2ba);
    draw.w30 = 14;
    f32 spriteScaleY = *(f32*)(actor + 0x2b0);
    spriteMatrix[0][0] = *(f32*)(actor + 0x2ac);
    spriteMatrix[0][1] = lbl_8053DD28;
    spriteMatrix[0][2] = lbl_8053DD28;
    spriteMatrix[1][0] = lbl_8053DD28;
    spriteMatrix[1][1] = spriteScaleY;
    spriteMatrix[1][2] = lbl_8053DD28;
    spriteMatrix[2][0] = lbl_8053DD28;
    spriteMatrix[2][1] = lbl_8053DD28;
    spriteMatrix[2][2] = spriteScaleY;
    draw.mMatrix = spriteMatrix;
    tint[0] = 0xff;
    tint[1] = 0xff;
    tint[2] = 0xff;
    tint[3] = (u8)*(f32*)(actor + 0x290);
    Actor_DrawTexture(actor, texture, &draw, -1, offsetX, offsetY, lbl_8053DD28);
}

#pragma opt_propagation reset
extern "C" void fn_801546F4(void* dst, void* src);
extern "C" void fn_8017ECE8(void* dst, f32 x, f32 y);
extern "C" void fn_801546BC(void* v);
extern "C" void fn_801545F0(void* dst, void* src);
extern "C" void fn_80154558(void* dst, void* src);
extern "C" f32 fn_80154744(void);
extern "C" f32 fn_80154378(f32);
extern "C" u16 fn_8015465C(f32 x, f32 y);
extern "C" f32 fn_801544FC(s16 angle);
extern "C" f32 fn_801544E4(s16 angle);
extern "C" void fn_80154590(void*, f32, f32, f32, f32);
extern "C" char* fn_8016A3AC(void);
extern "C" void Camera_AddFocusPoint(void*, void*);
extern "C" s32 fn_801F3D94(void*, s32);
extern "C" u8 fn_801F2FAC(void*);
extern "C" void ApproachClamped(f32*, f32, f32, f32);
extern "C" void UpdateEmitterPosition(void*, void*, s32, s32, s32);
extern "C" void Sound_StopBgm(void*, s32);
extern "C" void Sound_StartBgm(void*, u32, s32, s32);
extern "C" s32 fn_801F68E0(void*);
extern "C" void fn_801F6884(void*);
extern "C" void fn_8022ADE4(void);
extern "C" void fn_8013A884(void*);
extern "C" s32 Game_CountActivePlayers(void*);
extern "C" void Actor_FindNearestPlayer(void*, s32, u16*, s32*, f32*, s32*, s32, s32);
extern "C" u8 Actor_HitOverlappingPlayers(void*, s32, s32, s32);
extern "C" u8 IsOutsideAreaBounds(void* pos, f32 r, s32 room);
extern "C" s32 Actor_FindOverlappingPlayer(void*, s32, s32, s32, s32);
extern "C" s32 fn_801F2718(void*, u32);
extern "C" s32 GetPlayerLinkTargetIndex(void);
extern "C" void fn_8023B6CC(s32);
extern "C" void PlayPlayerSoundByIndex(s32, s32);
extern "C" u8 Player_IsEnabled(s32);
extern "C" s32 GetPlayerRoom(s32);
extern "C" u8 Players_GetField_0x454(s32);
extern "C" s32 Actor_CreateByID(void*, u32, s32, void*, s32, s32, s32);
extern "C" s32 ClassifyBamAngleToQuadrant(u16 angle);
extern "C" void* GetParticleSystem(void);
#if defined(VERSION_G4SP01)
extern "C" void fn_8013DC44(void*);
extern "C" void fn_8013DC1C(void*);
#endif
extern "C" void forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(void* mgr, void* emitter);
extern "C" void* GetActorPool(void);
extern "C" void* ActorPool_GetByHandle(void* mgr, s32 idx);
extern "C" void fn_8017EAB4(void* thisPtr);
extern "C" void fn_8017EACC(void* thisPtr, u8 a, u8 b, u8 c);
extern "C" void fn_8017EADC(f32* dst, const f32* src);
extern "C" void fn_8017EAF8(void* dst, const f32* src);
extern "C" void* fn_8017EB0C(void* thisObj, f32 x, f32 y, f32 z);
extern "C" u32 fn_8017EB1C(f32 value);
extern "C" u8 fn_8017EB44(const f32* pos);
extern "C" u32 fn_8017EB94(const f32* param_1);
extern "C" void fn_8017EC38(u32* dst, const u32* src);
extern "C" JGeometry::TBox2<f32>* fn_8017EC5C(JGeometry::TBox2<f32>* box, f32 x0, f32 y0, f32 x1, f32 y1);
extern "C" u8 fn_8017EC70(const f32* pos, f32 val);
extern "C" u8 fn_8017ECC0(void);
extern "C" void* fn_8017ECF4(void* thisPtr, u8 a, u8 b, u8 c, u8 d);
extern "C" void fn_8017ED08(void);
extern void* gSoundMgr;
extern void* gGameContext;
extern u16 lbl_80539F90[4];
extern const f32 lbl_8053DD5C;
extern const f32 lbl_8053DD20, lbl_8053DD24, lbl_8053DD34, lbl_8053DD38, lbl_8053DD3C, lbl_8053DD40;
extern const f32 lbl_8053DD44, lbl_8053DD48, lbl_8053DD4C, lbl_8053DD50, lbl_8053DD54, lbl_8053DD58;
extern const f32 lbl_8053DD60, lbl_8053DD64, lbl_8053DD68, lbl_8053DD6C, lbl_8053DD70, lbl_8053DD74;
extern const f32 lbl_8053DD78, lbl_8053DD7C, lbl_8053DD80, lbl_8053DD84, lbl_8053DD88, lbl_8053DD8C;
extern const f32 lbl_8053DD90, lbl_8053DD94, lbl_8053DD98, lbl_8053DD9C, lbl_8053DDA0, lbl_8053DDA4;
extern const f32 lbl_8053DDA8, lbl_8053DDAC, lbl_8053DDB0, lbl_8053DDB4, lbl_8053DDB8;
static inline void advanceFganIntro(char* actor, s32 frame) {
    *(s32*)(actor + 0x254) = frame + 1;
#if defined(VERSION_G4SP01)
    if (PAL_ACTOR_50HZ() && *(s32*)(actor + 0x250) % 5 == 0 && *(void**)(actor + 0x2e0)) {
        fn_8013DC44(*(void**)(actor + 0x2e0));
        fn_8013DC1C(*(void**)(actor + 0x2e0));
    }
#endif
}

#pragma inline_max_size(4000)
#pragma inline_max_total_size(20000)
extern "C" void fn_8017C40C(char* this_) {
    f32 box[4];
    f32 v5c[3];
    f32 v50[3];
    Vec saved;
    f32 tmpBox[4];
    f32 v28[3];
    f32 v20[2];
    f32 dist;
    f32 z;
    s16 angle;
    s32 idx;
    u8 c14[4];
    u8 c10[4];
    u8 c0c[4];
    s32 room;
    s32 handle;
    u16 ang;
    fn_801546F4(box, this_ + 0x60);
    fn_8017ECE8(v20, *(f32*)(this_ + 0x2a0), *(f32*)(this_ + 0x2a4));
    idx = -1;
    ang = 0;
    fn_801546BC(v50);
    if (*(u32*)(this_ + 0x90) == 0) {
        fn_8017ECC0();
    }
    if (*(u32*)(this_ + 0x90) == 0) {
        char* cam = fn_8016A3AC();
        *(u8*)(cam + 0x1c6) = 1;
    }
    if (((ActorVt_tu8017C01C*)this_)->v9(lbl_8053DD20, lbl_8053DD24, lbl_8053DD34)) {
        fn_8017EC70((f32*)(this_ + 0xc), lbl_8053DD38);
        fn_8017ED08();
        return;
    }
    if (*(u32*)(this_ + 0x90) == 0) {
        *(s32*)(this_ + 0x108) = 10000;
    }
    fn_8017EADC(v5c, (f32*)(this_ + 0xc));
    v5c[1] -= lbl_8053DD3C;
    Camera_AddFocusPoint(*(void**)((char*)gGraphicsMgr + 0x24), v5c);
    if (*(s32*)(this_ + 0x234) > 0) (*(s32*)(this_ + 0x234))--;
    if (*(s32*)(this_ + 0x238) > 0) (*(s32*)(this_ + 0x238))--;
    if (*(s32*)(this_ + 0x23c) > 0) (*(s32*)(this_ + 0x23c))--;
    if (*(s32*)(this_ + 0x240) > 0) (*(s32*)(this_ + 0x240))--;
    if (*(s32*)(this_ + 0x244) > 0) (*(s32*)(this_ + 0x244))--;
    if (*(s32*)(this_ + 0x248) > 0) (*(s32*)(this_ + 0x248))--;
    fn_801F3D94(this_, 0);
    if (*(s32*)(this_ + 0x230) == 0x14 && (*(u32*)(this_ + 0x90) == 0 || *(u32*)(this_ + 0x90) == 1)) {
        (*(s32*)(this_ + 0x250))++;
        if (*(s32*)(this_ + 0x250) > 400) {
            *(s32*)(this_ + 0x268) = 5;
            *(f32*)(this_ + 0x280) = lbl_8053DD28;
            *(s32*)(this_ + 0x270) = 0;
            *(s32*)(this_ + 0x234) = lbl_804A1230[*(s32*)(this_ + 0x268)];
            *(s32*)(this_ + 0x230) = 0x15;
            return;
        }
        if (fn_801F2FAC(this_)) {
            if (*(f32*)(this_ + 0x14) == lbl_8053DD28 && *(s32*)(this_ + 0x254) != 0) {
                *(s32*)(this_ + 0x268) = 0;
                *(s32*)(this_ + 0x254) = 0;
                *(s32*)(this_ + 0x270) += 10000 - *(s32*)(this_ + 0x108);
                *(s32*)(this_ + 0x26c) -= 10000 - *(s32*)(this_ + 0x108);
                if (*(s32*)(this_ + 0x270) > 0x4b) {
                    *(s32*)(this_ + 0x250) = 400;
                }
                Actor_PlaySound(this_, 0x40046, 0);
                if (*(s32*)(this_ + 0x26c) <= 0) {
                    *(s32*)(this_ + 0x230) = 0x16;
                }
            }
            fn_801546BC(this_ + 0x3c);
        }
    }
    if (*(u32*)(this_ + 0x90) == 0 || *(u32*)(this_ + 0x90) == 1) {
        ApproachClamped((f32*)(this_ + 0x3c), *(f32*)(this_ + 0x294), lbl_8053DD40, lbl_8053DD38);
        ApproachClamped((f32*)(this_ + 0x40), *(f32*)(this_ + 0x298), lbl_8053DD40, lbl_8053DD38);
        ApproachClamped((f32*)(this_ + 0x14), *(f32*)(this_ + 0x288), lbl_8053DD40, *(f32*)(this_ + 0x280));
    }
    fn_801545F0(this_ + 0xc, this_ + 0x3c);
    if (*(void**)(this_ + 0x2dc) != 0) {
        UpdateEmitterPosition(*(void**)(this_ + 0x2dc), this_ + 0xc, 0, 1, 1);
        fn_8017EACC(*(void**)(this_ + 0x2dc), 0x9f, 0x7f, 0xff);
    }
    switch (*(s32*)(this_ + 0x230)) {
    case 0: {
        f32 low = lbl_8053DD44;
        f32 high = lbl_8053DD48;
        fn_8017EC38((u32*)box, (u32*)fn_8017EC5C((JGeometry::TBox2<f32>*)tmpBox, low, low, high, high));
        fn_80154558(&box[0], v20);
        fn_80154558(&box[2], v20);
        if (*(s32*)(this_ + 0x250) == 0) {
            if (!(u8)fn_8017EB94(box)) {
                break;
            }
            Sound_StopBgm(gSoundMgr, 0x3c);
            *(s32*)(this_ + 0x250) = 1;
        }
        if (fn_801F68E0(GetActorPool()) == 0) {
            break;
        }
        fn_8022ADE4();
        fn_8013A884(fn_8017ECF4(c14, 0xff, 0xff, 0xff, 0));
        *(s32*)(this_ + 0x250) = 0;
        *(s32*)(this_ + 0x254) = 0;
        *(s32*)(this_ + 0x230) = 1;
    }
    case 1:
        fn_8017EB44((f32*)(this_ + 0xc));
        fn_8017EB1C(lbl_8053DD4C);
        (*(s32*)(this_ + 0x254))++;
        if (*(s32*)(this_ + 0x254) < actorFrames(this_, 100)) {
            break;
        }
        if (*(s32*)(this_ + 0x254) == actorFrames(this_, 100)) {
            Actor_PlaySound(this_, 0x40074, 0);
            SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0xc, 0x362, 0, 4, 0, 0, 1, lbl_8053DD38);
            SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0xc, 0x363, 0, 4, 0, 0, 1, lbl_8053DD38);
            SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0xc, 0x364, 0, 4, 0, 0, 1, lbl_8053DD38);
            SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0xc, 0x365, 0, 4, 0, 0, 1, lbl_8053DD38);
        }
        advanceFganIntro(this_, actorFrames(this_, 100));
        (*(s32*)(this_ + 0x250))++;
        if (*(s32*)(this_ + 0x250) < actorFrames(this_, 300)) {
            break;
        }
        Actor_PlaySound(this_, 0x40042, 0);
        *(s32*)(this_ + 0x27c) = 2;
        *(s32*)(this_ + 0x250) = 0;
        *(s32*)(this_ + 0x254) = 0;
        *(f32*)(this_ + 0x2b0) = lbl_8053DD50;
        *(f32*)(this_ + 0x2ac) = lbl_8053DD28;
        *(s32*)(this_ + 0x230) = 2;
    case 2:
        fn_8017EB44((f32*)(this_ + 0xc));
        fn_8017EB1C(lbl_8053DD4C);
        if (*(s32*)(this_ + 0x234) == 0) {
            (*(s32*)(this_ + 0x268))++;
            if (*(s32*)(this_ + 0x268) > 7) {
                *(s32*)(this_ + 0x268) = 0;
            }
            *(s32*)(this_ + 0x234) = lbl_804A125C[*(s32*)(this_ + 0x268)];
        }
        ApproachClamped((f32*)(this_ + 0x290), lbl_8053DD54, lbl_8053DD58, actorStep(this_, lbl_8053DD50));
        ApproachClamped((f32*)(this_ + 0x2b0), lbl_8053DD38, lbl_8053DD40, actorStep(this_, lbl_8053DD5C));
        ApproachClamped((f32*)(this_ + 0x2ac), lbl_8053DD38, lbl_8053DD40, actorStep(this_, lbl_8053DD60));
        if (*(f32*)(this_ + 0x2ac) >= lbl_8053DD64 && *(f32*)(this_ + 0x290) >= lbl_8053DD68) {
            fn_8017EADC((f32*)(this_ + 0x2ac), (f32*)fn_8017EB0C(v28, lbl_8053DD38, lbl_8053DD38, lbl_8053DD38));
            *(f32*)(this_ + 0x290) = lbl_8053DD54;
            *(s32*)(this_ + 0x238) = actorFrames(this_, 100);
            *(s32*)(this_ + 0x230) = 3;
        }
        break;
    case 3:
        fn_8017EB44((f32*)(this_ + 0xc));
        fn_8017EB1C(lbl_8053DD4C);
        if (*(s32*)(this_ + 0x234) == 0) {
            (*(s32*)(this_ + 0x268))++;
            if (*(s32*)(this_ + 0x268) > 7) {
                *(s32*)(this_ + 0x268) = 0;
            }
            *(s32*)(this_ + 0x234) = lbl_804A125C[*(s32*)(this_ + 0x268)];
        }
        if (*(s32*)(this_ + 0x238) == 0) {
            *(s32*)(this_ + 0x27c) = 1;
            Actor_PlaySound(this_, 0x40043, 0);
            *(s32*)(this_ + 0x268) = 0;
            *(s32*)(this_ + 0x230) = 4;
        }
        break;
    case 4:
        fn_8017EB44((f32*)(this_ + 0xc));
        fn_8017EB1C(lbl_8053DD4C);
        if (*(s32*)(this_ + 0x234) == 0) {
            *(s32*)(this_ + 0x234) = lbl_804A1248[*(s32*)(this_ + 0x268)];
            *(s32*)(this_ + 0x27c) = 1;
            (*(s32*)(this_ + 0x268))++;
            if (*(s32*)(this_ + 0x268) == 4) {
                *(s32*)(this_ + 0x234) = 0x32;
                *(s32*)(this_ + 0x230) = 5;
                *(s32*)(this_ + 0x250) = 0xff;
                *(s32*)(this_ + 0x254) = 0xff;
            }
        }
        break;
    case 5:
        fn_8017EB44((f32*)(this_ + 0xc));
        fn_8017EB1C(lbl_8053DD4C);
        *(s32*)(this_ + 0x250) -= 2;
        if (*(s32*)(this_ + 0x250) < 0x9f) {
            *(s32*)(this_ + 0x250) = 0x9f;
        }
        *(s32*)(this_ + 0x254) -= 3;
        if (*(s32*)(this_ + 0x254) < 0x7f) {
            *(s32*)(this_ + 0x254) = 0x7f;
        }
        fn_8013A884(fn_8017ECF4(c10, *(s32*)(this_ + 0x250), *(s32*)(this_ + 0x254), 0xff, 0));
        if (*(s32*)(this_ + 0x234) != 0) {
            break;
        }
        (*(s32*)(this_ + 0x268))--;
        *(s32*)(this_ + 0x234) = lbl_804A1248[*(s32*)(this_ + 0x268)];
        if (*(s32*)(this_ + 0x268) >= 0) {
            break;
        }
        *(s32*)(this_ + 0x250) = 0;
        *(s32*)(this_ + 0x254) = 0;
        fn_8013A884(fn_8017ECF4(c0c, 0x9f, 0x7f, 0xff, 0));
        *(s32*)(this_ + 0x268) = 0;
        Sound_StartBgm(gSoundMgr, 0x1000004, 0, 0);
        fn_801F6884(GetActorPool());
        *(s32*)(this_ + 0x230) = 6;
    case 6: {
        f32 r;
        *(s32*)(this_ + 0x238) = lbl_8053DD70 * fn_80154744() + lbl_8053DD6C;
        r = fn_80154744();
        *(s32*)(this_ + 0x248) = lbl_8053DD34 * r + lbl_8053DD34;
        if (*(void**)(this_ + 0x2dc) == 0) {
            *(void**)(this_ + 0x2dc) = SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0xc, 0x380, 0, 0, 0, 0, 1, lbl_8053DD38);
            fn_8017EACC(*(void**)(this_ + 0x2dc), 0x9f, 0x7f, 0xff);
        }
        *(f32*)(this_ + 0x280) = lbl_8053DD74;
        *(s32*)(this_ + 0x268) = 0;
        *(s32*)(this_ + 0x234) = lbl_804A125C[*(s32*)(this_ + 0x268)];
        *(f32*)(this_ + 0x28c) = lbl_8053DD5C;
        *(s32*)(this_ + 0x278) = 0;
        *(s32*)(this_ + 0x27c) = 2;
        *(s32*)(this_ + 0x230) = 7;
    }
    case 7: {
        f32 dy;
        f32 dx;
        ApproachClamped((f32*)(this_ + 0x290), lbl_8053DD54, lbl_8053DD38, lbl_8053DD78);
        if (*(s32*)(this_ + 0x234) == 0) {
            (*(s32*)(this_ + 0x268))++;
            if (*(s32*)(this_ + 0x268) > 7) {
                *(s32*)(this_ + 0x268) = 0;
            }
            *(s32*)(this_ + 0x234) = lbl_804A125C[*(s32*)(this_ + 0x268)];
        }
        dx = *(f32*)(this_ + 0x2a0) - *(f32*)(this_ + 0xc);
        dy = *(f32*)(this_ + 0x2a4) - *(f32*)(this_ + 0x10);
        if (*(f32*)(this_ + 0x14) >= lbl_8053DD7C) {
            handle = lbl_8053DD80 - lbl_8053DD84 * fn_80154744();
            if (*(s32*)(this_ + 0x250) != 0) {
                handle = (handle + fn_8015465C(dx, dy)) & 0xffff;
            }
            if (*(s32*)(this_ + 0x23c) == 0) {
                f32 r;
                angle = handle;
                *(f32*)(this_ + 0x294) = lbl_8053DD74 * fn_801544FC((s16)angle);
                *(f32*)(this_ + 0x298) = lbl_8053DD74 * fn_801544E4((s16)angle);
                r = fn_80154744();
                *(s32*)(this_ + 0x23c) = lbl_8053DD34 * r + lbl_8053DD34;
            }
        }
        if (fn_80154378(dx * dx + dy * dy) > lbl_8053DD88) {
            if (*(s32*)(this_ + 0x250) == 0) {
                fn_801546BC(this_ + 0x294);
                *(s32*)(this_ + 0x250) = 1;
            }
        } else if (Game_CountActivePlayers(gGameContext) <= 1) {
            *(s32*)(this_ + 0x250) = 0;
            if (*(s32*)(this_ + 0x248) == 0) {
                Actor_FindNearestPlayer(this_, *(s32*)(this_ + 0x198), &ang, &idx, 0, 0, 0, 1);
                if (idx >= 0) {
                    *(s32*)(this_ + 0x230) = 8;
                    break;
                }
            }
        }
        if (*(s32*)(this_ + 0x238) == 0) {
            *(s32*)(this_ + 0x230) = 0xb;
        }
        break;
    }
    case 8:
        fn_801546BC(this_ + 0x294);
        fn_801546BC(this_ + 0x3c);
        *(s32*)(this_ + 0x268) = 0;
        *(s32*)(this_ + 0x234) += 0x1e;
        fn_8017EADC(v5c, (f32*)(this_ + 0xc));
        v5c[0] -= lbl_8053DD8C;
        v5c[1] -= lbl_8053DD90;
        SpawnParticleEffect(*(s32*)(this_ + 4), v5c, 0xcb, 1, 5, 0, 0, 1, lbl_8053DD74);
        SpawnParticleEffect(*(s32*)(this_ + 4), v5c, 0xcc, 1, 5, 0, 0, 1, lbl_8053DD74);
        *(s32*)(this_ + 0x25c) = 0;
        *(s32*)(this_ + 0x230) = 9;
    case 9:
        if (*(s32*)(this_ + 0x234) == 0) {
            *(s32*)(this_ + 0x27c) = 1;
            fn_80154590(this_ + 0x60, lbl_8053DD24, lbl_8053DD94, lbl_8053DD88, lbl_8053DD98);
            if (*(s32*)(this_ + 0x268) == 0) {
                Actor_PlaySound(this_, 0x40043, 0);
                if (*(s32*)(this_ + 0x264) == 0) {
                    Actor_FindNearestPlayer(this_, *(s32*)(this_ + 0x198), &ang, &idx, 0, 0, 0, 1);
                } else {
                    Actor_FindNearestPlayer(this_, *(s32*)(this_ + 0x198), &ang, &idx, &dist, 0, 0, 0);
                }
                *(s32*)(this_ + 0x264) = 0;
                if (idx < 0) {
                    *(s32*)(this_ + 0x230) = 6;
                    break;
                }
                *(f32*)(this_ + 0x3c) = lbl_8053DD9C * fn_801544FC(ang);
                *(f32*)(this_ + 0x40) = lbl_8053DD9C * fn_801544E4(ang);
            }
            (*(s32*)(this_ + 0x268))++;
            *(s32*)(this_ + 0x234) = lbl_804A1248[*(s32*)(this_ + 0x268)];
            if (*(s32*)(this_ + 0x268) == 4) {
                *(s32*)(this_ + 0x234) = 0x32;
                *(s32*)(this_ + 0x230) = 0xa;
            }
        }
        if (*(s32*)(this_ + 0x27c) == 1) {
            fn_8017EADC(v5c, (f32*)(this_ + 0xc));
            *(f32*)(this_ + 0x10) -= *(f32*)(this_ + 0x14);
            *(f32*)(this_ + 0x14) = lbl_8053DD28;
            Actor_HitOverlappingPlayers(this_, *(s32*)(this_ + 0x114), -1, 6);
            fn_8017EADC((f32*)(this_ + 0xc), v5c);
        }
        break;
    case 0xa: {
        f32 r;
        if (*(s32*)(this_ + 0x234) != 0) {
            if (IsOutsideAreaBounds(this_ + 0xc, lbl_8053DDA0, *(s32*)(this_ + 4))) {
                fn_801546BC(this_ + 0x294);
                fn_801546BC(this_ + 0x3c);
            }
            break;
        }
        if ((f32)__fabs(*(f32*)(this_ + 0x3c) - *(f32*)(this_ + 0x294)) > lbl_8053DD60) {
            break;
        }
        if ((f32)__fabs(*(f32*)(this_ + 0x40) - *(f32*)(this_ + 0x298)) > lbl_8053DD60) {
            break;
        }
        (*(s32*)(this_ + 0x268))--;
        if (*(s32*)(this_ + 0x268) >= 0) {
            *(s32*)(this_ + 0x234) = lbl_804A1248[*(s32*)(this_ + 0x268)];
            break;
        }
        *(s32*)(this_ + 0x268) = 0;
        r = fn_80154744();
        *(s32*)(this_ + 0x248) = lbl_8053DD34 * r + lbl_8053DD34;
        fn_80154590(this_ + 0x60, lbl_8053DD24, lbl_8053DD94, lbl_8053DD3C, lbl_8053DD7C);
        *(s32*)(this_ + 0x268) = 0;
        *(s32*)(this_ + 0x234) = lbl_804A125C[*(s32*)(this_ + 0x268)];
        *(f32*)(this_ + 0x28c) = lbl_8053DD5C;
        *(s32*)(this_ + 0x278) = 0;
        *(s32*)(this_ + 0x250) = 0;
        *(s32*)(this_ + 0x23c) = 0;
        *(s32*)(this_ + 0x27c) = 2;
        *(s32*)(this_ + 0x230) = 7;
        break;
    }
    case 0xb: {
        handle = lbl_8053DDA4 + (lbl_8053DDA8 - lbl_8053DD80 * fn_80154744());
        angle = handle;
        *(f32*)(this_ + 0x294) = lbl_8053DDAC * fn_801544FC((s16)angle);
        *(f32*)(this_ + 0x298) = lbl_8053DDAC * fn_801544E4((s16)angle);
        *(s32*)(this_ + 0x230) = 0xc;
    }
    case 0xc:
        if (*(f32*)(this_ + 0x2a4) - lbl_8053DDB0 < *(f32*)(this_ + 0x10)) {
            break;
        }
        *(f32*)(this_ + 0x294) = lbl_8053DD28;
        *(f32*)(this_ + 0x298) = lbl_8053DD28;
        fn_801546BC(this_ + 0x3c);
        *(s32*)(this_ + 0x268) = 0;
        *(u16*)(this_ + 0x2b8) = 0;
        *(s32*)(this_ + 0x230) = 0xd;
    case 0xd: {
        char* o;
        fn_8017EADC(v5c, (f32*)(this_ + 0xc));
        v5c[0] -= lbl_8053DD8C;
        v5c[1] -= lbl_8053DDB4;
        v5c[2] = lbl_8053DD28;
        *(s32*)(this_ + 0x274) = Actor_CreateByID(GetActorPool(), 'FGAN', *(s32*)(this_ + 4), v5c, 0xa, -1, -1);
        *(s32*)(this_ + 0x27c) = 2;
        if (*(s32*)(this_ + 0x274) < 0) {
            break;
        }
        *(s32*)(this_ + 0x238) = 0x28;
        o = (char*)ActorPool_GetByHandle(GetActorPool(), *(s32*)(this_ + 0x274));
        if (o == 0) {
            break;
        }
        *(s32*)(this_ + 0x258) = 0;
        Actor_PlaySound(this_, 0x3002c, 0);
        *(s32*)(o + 0x274) = *(s32*)(this_ + 0x198);
        *(s32*)(this_ + 0x230) = 0xe;
        break;
    }
    case 0xe:
        if (*(s32*)(this_ + 0x238) != 0) {
            break;
        }
        *(s32*)(this_ + 0x250) = 0;
        *(s32*)(this_ + 0x268) = 0;
        *(s32*)(this_ + 0x234) = lbl_804A1248[*(s32*)(this_ + 0x268)];
        handle = *(s32*)(this_ + 0x274);
        if (handle >= 0) {
            char* o = (char*)ActorPool_GetByHandle(GetActorPool(), handle);
            *(s32*)(this_ + 0x27c) = 1;
            Actor_PlaySound(this_, 0x40043, 0);
            if (o != 0) {
                JGeometry::setTVec3f((f32*)(this_ + 0xc), &saved.x);
                fn_8017EADC((f32*)(this_ + 0xc), (f32*)(o + 0xc));
                Actor_FindNearestPlayer(this_, *(s32*)(this_ + 0x198), &ang, &idx, 0, 0, 0, 2);
                fn_8017EADC((f32*)(this_ + 0xc), (f32*)&saved);
                if (Game_CountActivePlayers(gGameContext) <= 1) {
                    if (*(s32*)(this_ + 0x258) == 0) {
                        ang += *(u16*)(this_ + 0x2b8);
                    } else {
                        ang -= *(u16*)(this_ + 0x2b8);
                    }
                }
                (*(s32*)(this_ + 0x258))++;
                *(s32*)(this_ + 0x258) &= 1;
                *(u16*)(this_ + 0x2b8) = 0x800;
                v50[0] = *(f32*)(this_ + 0x28c) * fn_801544FC(ang);
                v50[1] = *(f32*)(this_ + 0x28c) * fn_801544E4(ang);
                *(u8*)(o + 0x2bb) = lbl_80539F88[0];
                fn_8017EAF8(o, v50);
                *(s32*)(o + 0x98) = ClassifyBamAngleToQuadrant(ang);
            } else {
                *(s32*)(this_ + 0x274) = -1;
            }
        }
        *(s32*)(this_ + 0x230) = 0xf;
        break;
    case 0xf:
        if (*(s32*)(this_ + 0x268) >= 4) {
            break;
        }
        if (*(s32*)(this_ + 0x234) == 0) {
            *(s32*)(this_ + 0x234) = lbl_804A1248[*(s32*)(this_ + 0x268)];
            (*(s32*)(this_ + 0x268))++;
            if (*(s32*)(this_ + 0x268) == 4) {
                *(s32*)(this_ + 0x234) = 0x14;
                *(s32*)(this_ + 0x230) = 0x10;
            }
        }
        break;
    case 0x10:
        if (*(s32*)(this_ + 0x234) != 0) {
            break;
        }
        *(s32*)(this_ + 0x230) = 0x11;
    case 0x11:
        Actor_FindNearestPlayer(this_, *(s32*)(this_ + 0x198), &ang, &idx, &dist, 0, 0, 0);
        if (idx >= 0 && dist < lbl_8053DD34) {
            *(s32*)(this_ + 0x264) = 1;
            *(s32*)(this_ + 0x230) = 8;
            break;
        }
        handle = *(s32*)(this_ + 0x274);
        if (handle >= 0) {
            if (ActorPool_GetByHandle(GetActorPool(), handle) == 0) {
                *(s32*)(this_ + 0x274) = -1;
                *(s32*)(this_ + 0x230) = 6;
                break;
            }
        } else {
            *(s32*)(this_ + 0x230) = 6;
            break;
        }
        if (*(s32*)(this_ + 0x234) != 0) {
            break;
        }
        if (*(s32*)(this_ + 0x27c) == 1) {
            (*(s32*)(this_ + 0x268))--;
            if (*(s32*)(this_ + 0x268) < 0) {
                *(s32*)(this_ + 0x268) = 0;
                *(s32*)(this_ + 0x27c) = 2;
            }
            *(s32*)(this_ + 0x234) = lbl_804A1248[*(s32*)(this_ + 0x268)];
        } else {
            (*(s32*)(this_ + 0x268))++;
            if (*(s32*)(this_ + 0x268) > 7) {
                *(s32*)(this_ + 0x268) = 0;
            }
            *(s32*)(this_ + 0x234) = lbl_804A125C[*(s32*)(this_ + 0x268)];
        }
        break;
    case 0x12:
        *(s32*)(this_ + 0x268) = 0;
        *(s32*)(this_ + 0x234) = lbl_804A127C[*(s32*)(this_ + 0x268)];
        fn_8017EADC(v5c, (f32*)(this_ + 0xc));
        if (*(void**)(this_ + 0x2dc) != 0) {
            fn_8017EAB4(*(void**)(this_ + 0x2dc));
            *(void**)(this_ + 0x2dc) = 0;
        }
        if (fn_801F68E0(GetActorPool()) == 0) {
            break;
        }
        if (*(s32*)(this_ + 0x260) < 2) {
            Actor_CreateByID(GetActorPool(), 'GOLD', *(s32*)(this_ + 4), this_ + 0xc, 0x63, -1, -1);
            (*(s32*)(this_ + 0x260))++;
        }
        SpawnParticleEffect(*(s32*)(this_ + 4), v5c, 0x370, 0, 1, 0, 0, 1, lbl_8053DD38);
        SpawnParticleEffect(*(s32*)(this_ + 4), v5c, 0x371, 0, 1, 0, 0, 1, lbl_8053DD38);
        *(s32*)(this_ + 0x234) = 10;
        *(s32*)(this_ + 0x27c) = 3;
        *(s32*)(this_ + 0x230) = 0x13;
    case 0x13:
        fn_8017EADC(v5c, (f32*)(this_ + 0xc));
        v5c[1] -= lbl_8053DD3C;
        fn_8017EC70(v5c, lbl_8053DD38);
        if (*(s32*)(this_ + 0x234) != 0) {
            break;
        }
        if (*(s32*)(this_ + 0x268) < 4) {
            (*(s32*)(this_ + 0x268))++;
            *(s32*)(this_ + 0x234) = lbl_804A127C[*(s32*)(this_ + 0x268)];
        } else {
            *(f32*)(this_ + 0x288) = lbl_8053DD28;
            *(s32*)(this_ + 0x268) = 0;
            *(s32*)(this_ + 0x27c) = 0;
            *(s32*)(this_ + 0x234) = lbl_804A1230[*(s32*)(this_ + 0x268)];
            *(f32*)(this_ + 0x280) = lbl_8053DD5C;
            *(s32*)(this_ + 0x250) = 0;
            *(s32*)(this_ + 0x254) = 0;
            fn_801F6884(GetActorPool());
            *(s32*)(this_ + 0xb8) = 1;
            *(s32*)(this_ + 0x230) = 0x14;
        }
        break;
    case 0x14:
        if (*(f32*)(this_ + 0x14) < lbl_8053DD60) {
            *(f32*)(this_ + 0x14) = lbl_8053DD28;
        }
        if (*(s32*)(this_ + 0x254) == 0) {
            if (*(s32*)(this_ + 0x268) < 5) {
                if (*(s32*)(this_ + 0x234) == 0) {
                    (*(s32*)(this_ + 0x268))++;
                    *(s32*)(this_ + 0x234) = lbl_804A1230[*(s32*)(this_ + 0x268)];
                }
            } else {
                *(s32*)(this_ + 0x254) = 1;
            }
            break;
        }
        if ((*(s32*)(this_ + 0x250) & 0x1f) == 0) {
            Actor_PlaySound(this_, 0x40045, 0);
        }
        if (*(s32*)(this_ + 0x234) != 0) {
            break;
        }
        *(s32*)(this_ + 0x268) ^= 1;
        if (*(s32*)(this_ + 0x268) == 4) {
            *(s32*)(this_ + 0x234) = 4;
        } else {
            *(s32*)(this_ + 0x234) = 8;
        }
        break;
    case 0x15:
        if (*(s32*)(this_ + 0x234) == 0) {
            (*(s32*)(this_ + 0x268))--;
            *(s32*)(this_ + 0x234) = lbl_804A1230[*(s32*)(this_ + 0x268)];
            *(f32*)(this_ + 0x280) = lbl_8053DD38;
        }
        if (*(s32*)(this_ + 0x268) <= 0) {
            *(s32*)(this_ + 0x250) = 0;
            *(s32*)(this_ + 0xb8) = 0;
            *(s32*)(this_ + 0x230) = 6;
        }
        break;
    case 0x1a: {
        char* o;
        s32 i;
        s32 hit;
        s32 dead;
        for (i = 0; i < 4; i++) {
            if (i != *(s32*)(this_ + 0x24c)) {
                if (*(char**)(this_ + 0x2bc + i * 4) != 0) {
                    *(u32*)(*(char**)(this_ + 0x2bc + i * 4) + 0xf4) |= 4;
                }
                if (*(char**)(this_ + 0x2cc + i * 4) != 0) {
                    *(u32*)(*(char**)(this_ + 0x2cc + i * 4) + 0xf4) |= 4;
                }
            } else {
                if (*(char**)(this_ + 0x2bc + i * 4) != 0) {
                    *(u32*)(*(char**)(this_ + 0x2bc + i * 4) + 0xf4) &= ~4;
                }
                if (*(char**)(this_ + 0x2cc + i * 4) != 0) {
                    *(u32*)(*(char**)(this_ + 0x2cc + i * 4) + 0xf4) &= ~4;
                }
            }
        }
        if (*(f32*)(this_ + 0x3c) == lbl_8053DD28 && *(f32*)(this_ + 0x40) == lbl_8053DD28) {
            break;
        }
        for (i = 0; i < 4; i++) {
            if (*(void**)(this_ + 0x2bc + i * 4) != 0) {
                UpdateEmitterPosition(*(void**)(this_ + 0x2bc + i * 4), this_ + 0xc, 1, 2, 1);
            }
            if (*(void**)(this_ + 0x2cc + i * 4) != 0) {
                UpdateEmitterPosition(*(void**)(this_ + 0x2cc + i * 4), this_ + 0xc, 1, 2, 1);
            }
        }
        if (*(s32*)(this_ + 0x238) != 0) {
            break;
        }
        if (*(s32*)(this_ + 0x254) <= 0x32) {
            if (*(s32*)(this_ + 0x254) == 0) {
                Actor_PlaySound(this_, 0x3002b, 0);
            }
            (*(s32*)(this_ + 0x254))++;
        }
        if (*(s32*)(this_ + 0x254) > 0x32 && IsOutsideAreaBounds(this_ + 0xc, lbl_8053DD3C, *(s32*)(this_ + 4))) {
            u16 a = 0;
            for (i = 0; i < 4; i++) {
                if (*(void**)(this_ + 0x2bc + i * 4) != 0) {
                    void* mgr = *(void**)((u8*)GetParticleSystem() + 0xc);
                    forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(mgr, *(void**)(this_ + 0x2bc + i * 4));
                    *(void**)(this_ + 0x2bc + i * 4) = 0;
                }
                if (*(void**)(this_ + 0x2cc + i * 4) != 0) {
                    void* mgr = *(void**)((u8*)GetParticleSystem() + 0xc);
                    forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(mgr, *(void**)(this_ + 0x2cc + i * 4));
                    *(void**)(this_ + 0x2cc + i * 4) = 0;
                }
            }
            SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0xc, lbl_804A1220[*(s32*)(this_ + 0x24c)][0], 1, 2, 0, 0, 1, lbl_8053DD38);
            SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0xc, lbl_804A1220[*(s32*)(this_ + 0x24c)][1], 1, 2, 0, 0, 1, lbl_8053DD38);
            Actor_FindNearestPlayer(this_, *(s32*)(this_ + 0x198), &a, 0, 0, 0, 0, 1);
            a += 0xd000;
            for (i = 0; i < 7; i++) {
                struct Spawn {
                    static inline char* lookup(s32 id) {
                        char* actor = (char*)ActorPool_GetByHandle(GetActorPool(), id);
                        return actor;
                    }
                    static inline char* create(char* self) {
                        s32 id = (s32)Actor_CreateByID(GetActorPool(), 'FGAN', *(s32*)(self + 4), self + 0xc, 0xb, -1, -1);
                        return (char*)id;
                    }
                };
                o = Spawn::create(this_);
                if (o != 0) {
                    Actor_PlaySound(this_, 0x30037, 0);
                    o = Spawn::lookup((s32)o);
                    if (o != 0) {
                        *(u16*)(o + 0x94) = *(s32*)(this_ + 0x24c);
                        v50[0] = lbl_8053DD50 * fn_801544FC(a);
                        v50[1] = lbl_8053DD50 * fn_801544E4(a);
                        fn_8017EAF8(o, v50);
                    }
                }
                a += 0x1000;
            }
            handle = *(s32*)(this_ + 0x274);
            if (handle >= 0) {
                char* b = (char*)ActorPool_GetByHandle(GetActorPool(), handle);
                if (b != 0) {
                    *(f32*)(b + 0x28c) = lbl_8053DD5C;
                    *(s32*)(b + 0x278) = 0;
                    *(s32*)(this_ + 0x274) = -1;
                }
            }
            *(u8*)(this_ + 0x11c) = 0;
            break;
        }
        Actor_FindNearestPlayer(this_, *(s32*)(this_ + 0x198), 0, &idx, &dist, 0, *(s32*)(this_ + 0x24c), 2);
        hit = Actor_FindOverlappingPlayer(this_, 0, 0, 1, -1);
        if (hit >= 0 && (*(s32*)(this_ + 0x24c) == hit || *(s32*)(this_ + 0x24c) == GetPlayerLinkTargetIndex())) {
            char* b = (char*)ActorPool_GetByHandle(GetActorPool(), *(s32*)(this_ + 0x274));
            if (b != 0) {
                (*(s32*)(this_ + 0x24c))++;
                (*(s32*)(this_ + 0x250))++;
                (*(s32*)(b + 0x278))++;
                if (*(s32*)(b + 0x278) > 4) {
                    *(s32*)(b + 0x278) = 4;
                }
                if (*(f32*)(b + 0x28c) < lbl_8053DD50) {
                    *(s32*)(this_ + 0xd8) = 0;
                    fn_8023B6CC(hit);
                    PlayPlayerSoundByIndex(hit, 0x20038);
                    if (*(s32*)(this_ + 0x24c) >= Game_CountActivePlayers(gGameContext)) {
                        f32 dy;
                        f32 dx;
                        dx = *(f32*)(b + 0xc) - *(f32*)(this_ + 0xc);
                        dy = *(f32*)(b + 0x10) - (lbl_8053DD20 + *(f32*)(b + 0x14)) - *(f32*)(this_ + 0x10);
                        *(s32*)(this_ + 0x24c) = Game_CountActivePlayers(gGameContext) - 1;
                        ang = fn_8015465C(dx, dy);
                        *(f32*)(this_ + 0x3c) = *(f32*)(b + 0x28c) * fn_801544FC(ang);
                        *(f32*)(this_ + 0x40) = *(f32*)(b + 0x28c) * fn_801544E4(ang);
                        *(f32*)(b + 0x28c) += lbl_8053DDB8 * *(s32*)(this_ + 0x250);
                        
                        if (*(f32*)(b + 0x28c) > 5.0f) {
                            *(f32*)(b + 0x28c) = 5.0f;
                        }
                        SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0xc, lbl_80539F90[*(s32*)(this_ + 0x24c)], 1, 2, 0, 0, 1, lbl_8053DD38);
                        *(u8*)(this_ + 0x2bb) = lbl_80539F88[4];
                        *(s32*)(this_ + 0x238) = 0x1e;
                        *(s32*)(this_ + 0x23c) = 0x64;
                        break;
                    }
                    struct Room {
                        static inline s32 get(char* self) {
                            s32 room = *(s32*)(self + 4);
                            return room;
                        }
                    };
                    if (Player_IsEnabled(*(s32*)(this_ + 0x24c)) && (Room::get(this_) == GetPlayerRoom(*(s32*)(this_ + 0x24c))) &&
                        !Players_GetField_0x454(*(s32*)(this_ + 0x24c))) {
                        Actor_FindNearestPlayer(this_, *(s32*)(this_ + 0x198), &ang, 0, 0, 0, *(s32*)(this_ + 0x24c), 2);
                        *(u8*)(this_ + 0x2bb) = lbl_80539F88[*(s32*)(this_ + 0x24c)];
                        (*(s32*)(this_ + 0x258))++;
                        *(s32*)(this_ + 0x258) &= 1;
                        *(u16*)(this_ + 0x2b8) = 0x800;
                        SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0xc, lbl_80539F90[*(s32*)(this_ + 0x24c)], 1, 2, 0, 0, 1, lbl_8053DD38);
                        *(f32*)(this_ + 0x3c) = *(f32*)(b + 0x28c) * fn_801544FC(ang);
                        *(f32*)(this_ + 0x40) = *(f32*)(b + 0x28c) * fn_801544E4(ang);
                        *(s32*)(this_ + 0x238) = 0x1e;
                        *(s32*)(this_ + 0x23c) = 0x32;
                        break;
                    }
                }
            }
        }
        dead = 0;
        if (*(s32*)(this_ + 0x23c) == 0 && Actor_HitOverlappingPlayers(this_, -100, -1, 1)) {
            Actor_PlaySound(this_, 0x40042, 0);
            Actor_PlaySound(this_, 0x30037, 0);
            dead = 1;
        }
        if (dead == 0 && *(s32*)(this_ + 0x108) != 0) {
            break;
        }
        for (i = 0; i < 4; i++) {
            if (*(void**)(this_ + 0x2bc + i * 4) != 0) {
                void* mgr = *(void**)((u8*)GetParticleSystem() + 0xc);
                forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(mgr, *(void**)(this_ + 0x2bc + i * 4));
                *(void**)(this_ + 0x2bc + i * 4) = 0;
            }
            if (*(void**)(this_ + 0x2cc + i * 4) != 0) {
                void* mgr = *(void**)((u8*)GetParticleSystem() + 0xc);
                forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(mgr, *(void**)(this_ + 0x2cc + i * 4));
                *(void**)(this_ + 0x2cc + i * 4) = 0;
            }
        }
        SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0xc, lbl_804A1220[*(s32*)(this_ + 0x24c)][0], 1, 2, 0, 0, 1, lbl_8053DD38);
        SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0xc, lbl_804A1220[*(s32*)(this_ + 0x24c)][1], 1, 2, 0, 0, 1, lbl_8053DD38);
        o = (char*)ActorPool_GetByHandle(GetActorPool(), *(s32*)(this_ + 0x274));
        if (o != 0 && *(u8*)(o + 0x11c) == 1) {
            *(f32*)(o + 0x28c) = lbl_8053DD5C;
            *(s32*)(this_ + 0x274) = -1;
        }
        *(u8*)(this_ + 0x11c) = 0;
        break;
    }
    case 0x1b:
        *(u16*)(this_ + 0x94) &= 3;
        *(void**)(this_ + 0x2bc) = SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0xc, sFganPlayerEffectIds[*(u16*)(this_ + 0x94)][0], 1, 2, 0, 0, 1, lbl_8053DD58);
        *(void**)(this_ + 0x2cc) = SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0xc, sFganPlayerEffectIds[*(u16*)(this_ + 0x94)][1], 1, 2, 0, 0, 1, lbl_8053DD58);
        *(s32*)(this_ + 0x230) = 0x1c;
    case 0x1c:
        if (*(void**)(this_ + 0x2bc) != 0) {
            UpdateEmitterPosition(*(void**)(this_ + 0x2bc), this_ + 0xc, 1, 2, 1);
            *(u8*)(*(char**)(this_ + 0x2bc) + 0xbb) = (u8)*(f32*)(this_ + 0x290);
        }
        if (*(void**)(this_ + 0x2cc) != 0) {
            UpdateEmitterPosition(*(void**)(this_ + 0x2cc), this_ + 0xc, 1, 2, 1);
            *(u8*)(*(char**)(this_ + 0x2cc) + 0xbb) = (u8)*(f32*)(this_ + 0x290);
        }
        if (Actor_HitOverlappingPlayers(this_, -100, -1, 1)) {
            if (*(void**)(this_ + 0x2bc) != 0) {
                void* mgr = *(void**)((u8*)GetParticleSystem() + 0xc);
                forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(mgr, *(void**)(this_ + 0x2bc));
                *(void**)(this_ + 0x2bc) = 0;
            }
            if (*(void**)(this_ + 0x2cc) != 0) {
                void* mgr = *(void**)((u8*)GetParticleSystem() + 0xc);
                forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(mgr, *(void**)(this_ + 0x2cc));
                *(void**)(this_ + 0x2cc) = 0;
            }
            SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0xc, 0x36e, 1, 2, 0, 0, 1, lbl_8053DD58);
            SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0xc, 0x36f, 1, 2, 0, 0, 1, lbl_8053DD58);
            Actor_PlaySound(this_, 0x30037, 0);
            *(u8*)(this_ + 0x11c) = 0;
            break;
        }
        if (*(s32*)(this_ + 0x234) != 0) {
            break;
        }
        ApproachClamped((f32*)(this_ + 0x290), lbl_8053DD28, lbl_8053DD58, lbl_8053DD50);
        if (*(f32*)(this_ + 0x290) < lbl_8053DD78) {
            *(u8*)(this_ + 0x11c) = 0;
        }
        break;
    case 0x16:
        if (fn_801F68E0(GetActorPool()) == 0) {
            break;
        }
        *(s32*)(this_ + 0x268) = 0;
        *(s32*)(this_ + 0x24c) = 0;
        *(s32*)(this_ + 0x250) = 0;
        *(s32*)(this_ + 0x234) = 0;
        *(s32*)(this_ + 0x27c) = 3;
        *(s32*)(this_ + 0x268) = 4;
        *(f32*)(this_ + 0x280) = lbl_8053DD78;
        *(f32*)(this_ + 0x288) = lbl_8053DD7C;
        *(u8*)(this_ + 0x2ba) = 0;
        *(s32*)(this_ + 0x230) = 0x17;
    case 0x17:
        if ((f32)__fabs(*(f32*)(this_ + 0x14) - *(f32*)(this_ + 0x288)) <= lbl_8053DD38) {
            if (*(void**)(this_ + 0x2dc) != 0) {
                fn_8017EAB4(*(void**)(this_ + 0x2dc));
                *(void**)(this_ + 0x2dc) = 0;
            }
            fn_801F6884(GetActorPool());
            ((ActorVt_tu8017C01C*)this_)->v7();
        }
        break;
    case 0x18:
        ApproachClamped((f32*)(this_ + 0x2b0), lbl_8053DD50, lbl_8053DD40, lbl_8053DD5C);
        ApproachClamped((f32*)(this_ + 0x2ac), lbl_8053DD28, lbl_8053DD40, lbl_8053DD60);
        if (*(f32*)(this_ + 0x2ac) < lbl_8053DD60) {
            *(u8*)(this_ + 0x11c) = 0;
        }
        break;
    }
    {
        s32 st = *(s32*)(this_ + 0x230);
        if (st == 7 || st == 0x11 || (u32)(st - 8) <= 2 || st == 0x15) {
            *(f32*)(this_ + 0x288) = lbl_8053DDAC * fn_801544E4(*(s32*)(this_ + 0x24c)) + lbl_8053DD7C;
            *(s32*)(this_ + 0x24c) += 0x300;
        }
    }
    if (*(s32*)(this_ + 0x230) == 0x10 || *(s32*)(this_ + 0x230) == 0x11 || *(s32*)(this_ + 0x230) == 9 ||
        *(s32*)(this_ + 0x230) == 0xa) {
        s32 hit;
        z = *(f32*)(this_ + 0x14);
        *(f32*)(this_ + 0x10) -= z;
        *(f32*)(this_ + 0x14) = lbl_8053DD28;
        hit = fn_801F2718(this_, 'FGAN');
        *(f32*)(this_ + 0x14) = z;
        *(f32*)(this_ + 0x10) += *(f32*)(this_ + 0x14);
        if (hit >= 0) {
            char* o = (char*)ActorPool_GetByHandle(GetActorPool(), hit);
            if (o != 0 && *(u32*)(o + 0x90) == 0xa) {
                u8 clear = 0;
                if (*(s32*)(this_ + 0x230) == 9 || *(s32*)(this_ + 0x230) == 0xa) {
                    clear = 0;
                } else if (*(u8*)(o + 0x2bb) == lbl_80539F88[4]) {
                    if (*(s32*)(this_ + 0x278) >= 4) {
                        *(s32*)(this_ + 0x230) = 0x12;
                        clear = 1;
                        Actor_PlaySound(this_, 0x40044, 0);
                    } else {
                        *(s32*)(o + 0x24c) = 0;
                        *(s32*)(o + 0x254) = 1;
                        *(s32*)(o + 0x238) = 0;
                        *(s32*)(o + 0x23c) = 0;
                        SpawnParticleEffect(*(s32*)(this_ + 4), o + 0xc, lbl_80539F90[0], 1, 2, 0, 0, 1, lbl_8053DD38);
                        Actor_PlaySound(this_, 0x3002b, 0);
                        *(s32*)(this_ + 0x230) = 0xe;
                    }
                }
                if (clear) {
                    *(s32*)(o + 0x108) = 0;
                }
            }
        }
    }
}
#pragma inline_max_total_size reset
#pragma inline_max_size reset
#pragma opt_propagation reset

extern "C" void ReleaseEmitter(void* handle);
extern "C" void fn_8022ADCC(void);
extern "C" void* GetAreaManager(void);
extern "C" void fn_802D7440(void* mgr, s32 v);
extern "C" void* GetActorPool(void);
extern "C" void* ActorPool_GetByHandle(void* mgr, s32 idx);
extern "C" void __dt__5ActorFv(void* this_, s32 flag);
extern "C" void __dl__FPv(void* p);
extern char lbl_804A1318[];
extern "C" void* fn_8017E640(char* this_, s16 freeFlag) {
    if (this_ != 0) {
        *(void**)this_ = lbl_804A1318;
        void** p = (void**)this_;
        s32 h;
        for (int i = 0; i < 4; i++) {
            ReleaseEmitter(p[0xaf]);
            ReleaseEmitter(p[0xb3]);
            p++;
        }
        ReleaseEmitter(((void**)this_)[0xb7]);
        if (*(u32*)(this_ + 0x90) == 0) {
            u8* q = *(u8**)((char*)gGraphicsMgr + 0x2c);
            q[4] = 0xff;
            q[5] = 0xff;
            q[6] = 0xff;
            q[7] = 0;
            fn_802D7440(GetAreaManager(), 1);
            fn_8022ADCC();
        }
        if (*(u32*)(this_ + 0x90) == 10) {
            h = *(s32*)(this_ + 0x274);
            if (h >= 0) {
                u8* c = (u8*)ActorPool_GetByHandle(GetActorPool(), h);
                if (c != 0 && *(u8*)(c + 0x11c) == 1) {
                    *(f32*)(c + 0x28c) = lbl_8053DD5C;
                    *(s32*)(c + 0x278) = 0;
                    *(s32*)(this_ + 0x274) = -1;
                }
            }
        }
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

#pragma opt_propagation off
#pragma opt_strength_reduction off
// Initialises an FGAN actor from its spawn parameter (+0x90: low nibble the variant, next nibble
// a player number kept at +0x94): clears its state, remembers its home position 16 units up,
// and sets the hit boxes per variant; variant 10 also starts a pair of effects per player.
extern "C" void Fgan_Init(char* this_) {
    *(u16*)(this_ + 0x94) = (*(u32*)(this_ + 0x90) >> 4) & 0xf;
    *(u32*)(this_ + 0x90) = *(u32*)(this_ + 0x90) & 0xf;
    *(u32*)(this_ + 0x24c) = 0;
    *(u32*)(this_ + 0x250) = 0;
    *(u32*)(this_ + 0x254) = 0;
    *(u32*)(this_ + 0x258) = 0;
    *(u32*)(this_ + 0x25c) = 0;
    *(u32*)(this_ + 0x260) = 0;
    *(u32*)(this_ + 0x264) = 0;
    *(u32*)(this_ + 0x234) = 0;
    *(u32*)(this_ + 0x238) = 0;
    *(u32*)(this_ + 0x23c) = 0;
    *(u32*)(this_ + 0x240) = 0;
    *(u32*)(this_ + 0x244) = 0;
    *(u32*)(this_ + 0x248) = 0;
    *(u32*)(this_ + 0x268) = 0;
    *(u8*)(this_ + 0x196) = 1;
    *(f32*)(this_ + 0x29c) = 0.0f;
    *(f32*)(this_ + 0x298) = 0.0f;
    *(f32*)(this_ + 0x294) = 0.0f;
    *(f32*)(this_ + 0x14) = 1.0f;
    *(f32*)(this_ + 0x280) = 2.0f;
    *(f32*)(this_ + 0x28c) = 0.0f;
    *(u32*)(this_ + 0x2bc) = 0;
    *(u32*)(this_ + 0x2cc) = 0;
    *(u32*)(this_ + 0x2c0) = 0;
    *(u32*)(this_ + 0x2d0) = 0;
    *(u32*)(this_ + 0x2c4) = 0;
    *(u32*)(this_ + 0x2d4) = 0;
    *(u32*)(this_ + 0x2c8) = 0;
    *(u32*)(this_ + 0x2d8) = 0;
    *(u32*)(this_ + 0x2dc) = 0;
    *(u8*)(this_ + 0x2bb) = lbl_80539F88[0];
    *(s32*)(this_ + 0x274) = -1;
    *(s32*)(this_ + 0x27c) = 2;
    *(s32*)(this_ + 0x26c) = 0xd2;
    *(u32*)(this_ + 0x270) = 0;
    *(s32*)(this_ + 0x108) = 10000;
    *(u16*)(this_ + 0x2b8) = 0;
    *(f32*)(this_ + 0x290) = 255.0f;
    *(f32*)(this_ + 0x284) = 0.0f;
    *(f32*)(this_ + 0x288) = 0.0f;
    *(f32*)(this_ + 0x2ac) = 1.0f;
    *(f32*)(this_ + 0x2b0) = 1.0f;
    *(f32*)(this_ + 0x2b4) = 1.0f;
    *(u32*)(this_ + 0x278) = 0;
    *(f32*)(this_ + 0x2a0) = *(f32*)(this_ + 0xc);
    *(f32*)(this_ + 0x2a4) = *(f32*)(this_ + 0x10);
    *(f32*)(this_ + 0x2a8) = *(f32*)(this_ + 0x14);
    *(f32*)(this_ + 0x2a4) += 16.0f;

    switch (*(u32*)(this_ + 0x90)) {
    case 0:
        // Starts invisible.
        *(f32*)(this_ + 0x2b4) = 0.0f;
        *(f32*)(this_ + 0x2b0) = 0.0f;
        *(f32*)(this_ + 0x2ac) = 0.0f;
        *(f32*)(this_ + 0x290) = 0.0f;
        fn_802D7440(GetAreaManager(), 0);
        // fallthrough
    case 1:
    default:
        *(f32*)(this_ + 0x60) = -16.0f;
        *(f32*)(this_ + 0x64) = -8.0f;
        *(f32*)(this_ + 0x68) = 16.0f;
        *(f32*)(this_ + 0x6c) = 40.0f;
        *(f32*)(this_ + 0x80) = -8.0f;
        *(f32*)(this_ + 0x84) = -8.0f;
        *(f32*)(this_ + 0x88) = 8.0f;
        *(f32*)(this_ + 0x8c) = 8.0f;
        *(u32*)(this_ + 0x114) = 2;
        *(u8*)(this_ + 0x2ba) = 1;
        *(u32*)(this_ + 0x230) = 0;
        break;
    case 10: {
        char* slot = this_;
        u16* effectIds;
        s32 player;
        for (player = 0; player < 4; player++, slot += 4) {
            effectIds = sFganPlayerEffectIds[player];
            *(void**)(slot + 0x2bc) = SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0xc, effectIds[0], 1, 2, 0, 0, 1, 1.0f);
            *(void**)(slot + 0x2cc) = SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0xc, effectIds[1], 1, 2, 0, 0, 1, 1.0f);
            // Only the first player's pair is drawn at first.
            if (player != 0) {
                if (*(char**)(slot + 0x2bc) != 0) {
                    *(u32*)(*(char**)(slot + 0x2bc) + 0xf4) |= 4;
                }
                if (*(char**)(slot + 0x2cc) != 0) {
                    *(u32*)(*(char**)(slot + 0x2cc) + 0xf4) |= 4;
                }
            }
        }
        *(u32*)(this_ + 0x118) = 4;
        *(f32*)(this_ + 0x2b4) = 0.0f;
        *(f32*)(this_ + 0x2b0) = 0.0f;
        *(f32*)(this_ + 0x2ac) = 0.0f;
        *(u8*)(this_ + 0x2ba) = 2;
        *(f32*)(this_ + 0x60) = -7.0f;
        *(f32*)(this_ + 0x64) = -7.0f;
        *(f32*)(this_ + 0x68) = 7.0f;
        *(f32*)(this_ + 0x6c) = 7.0f;
        *(f32*)(this_ + 0x80) = -2.0f;
        *(f32*)(this_ + 0x84) = -2.0f;
        *(f32*)(this_ + 0x88) = 2.0f;
        *(f32*)(this_ + 0x8c) = 2.0f;
        *(u32*)(this_ + 0x230) = 0x1a;
        break;
    }
    case 11:
        *(u8*)(this_ + 0x2bb) = lbl_80539F88[4];
        *(u16*)(this_ + 0x94) = 0;
        *(u32*)(this_ + 0x118) = 2;
        *(u32*)(this_ + 0x234) = 0x1e;
        *(u8*)(this_ + 0x2ba) = 2;
        *(f32*)(this_ + 0x60) = -2.0f;
        *(f32*)(this_ + 0x64) = -2.0f;
        *(f32*)(this_ + 0x68) = 2.0f;
        *(f32*)(this_ + 0x6c) = 2.0f;
        *(f32*)(this_ + 0x80) = -2.0f;
        *(f32*)(this_ + 0x84) = -2.0f;
        *(f32*)(this_ + 0x88) = 2.0f;
        *(f32*)(this_ + 0x8c) = 2.0f;
        *(u32*)(this_ + 0x230) = 0x1b;
        break;
    }
#if defined(VERSION_G4SP01)
    *(void**)(this_ + 0x2e0) = 0;
    *(void**)(this_ + 0x2e0) = GetParticleSystem();
#endif
}
#pragma opt_strength_reduction reset
#pragma opt_propagation reset
extern "C" void fn_8017EAB4(void* thisPtr) {
    *(u32*)((char*)thisPtr + 0xf4) |= 1;
    *(u32*)((char*)thisPtr + 0x24) = 1;
}

extern "C" void fn_8017EACC(void* thisPtr, u8 a, u8 b, u8 c) {
    *(u8*)((char*)thisPtr + 0xbc) = a;
    *(u8*)((char*)thisPtr + 0xbd) = b;
    *(u8*)((char*)thisPtr + 0xbe) = c;
}

extern void* gGraphicsMgr;
extern f32 lbl_8053DDC8;
extern "C" u8 Camera_IsPointInsideInsetViewport(void* mgr, f32* vec);

extern "C" void fn_8017EADC(f32* dst, const f32* src) { dst[0] = src[0]; dst[1] = src[1]; dst[2] = src[2]; }

extern "C" void fn_8017EAF8(void* dst, const f32* src) {
    *(JGeometry::TVec3<f32>*)((char*)dst + 0x3c) = *(JGeometry::TVec3<f32>*)src;
}

extern "C" void* fn_8017EB0C(void* thisObj, f32 x, f32 y, f32 z) {
	*(f32*)((char*)thisObj + 0x0) = x;
	*(f32*)((char*)thisObj + 0x4) = y;
	*(f32*)((char*)thisObj + 0x8) = z;
	return thisObj;
}

extern "C" u32 fn_8017EB1C(f32 value) {
    void* p = *(void**)((char*)gGraphicsMgr + 0x30);
    if (*(u8*)((char*)p + 0x284) == 0) {
        *(u8*)((char*)p + 0x284) = 1;
        *(f32*)((char*)p + 0x28c) = value;
    }
    return 0;
}

#pragma opt_propagation off
static inline s32 requestPosition(PendingPositionRequest* request, const f32* pos) {
    s32 done = 0;
    if (request->blocked == 0) {
        request->active = 1;
        request->state = 4;
        request->position.x = pos[0];
        request->position.y = pos[1];
        request->position.z = pos[2];
        request->flag = 0;
        done = 1;
    }
    return done;
}

extern "C" u8 fn_8017EB44(const f32* pos) {
    return requestPosition(*(PendingPositionRequest**)((char*)gGraphicsMgr + 0x24), pos);
}
extern "C" u32 fn_8017EB94(const f32* param_1) {
    JGeometry::TVec3<f32> v1;
    JGeometry::TVec3<f32> v0;
    void* p = *(void**)((char*)gGraphicsMgr + 0x24);
    u32 result = 0;
    v0.set(param_1[0], param_1[1], lbl_8053DD28);
    if (Camera_IsPointInsideInsetViewport(p, (f32*)&v0)) {
        v1.set(param_1[2], param_1[3], lbl_8053DD28);
        if (Camera_IsPointInsideInsetViewport(p, (f32*)&v1)) result = 1;
    }
    return result;
}
#pragma opt_propagation reset
extern "C" void fn_8017EC38(u32* dst, const u32* src) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
}

extern "C" JGeometry::TBox2<f32>* fn_8017EC5C(JGeometry::TBox2<f32>* box, f32 x0, f32 y0, f32 x1, f32 y1)
{
    box->i.x = x0;
    box->i.y = y0;
    box->f.x = x1;
    box->f.y = y1;
    return box;
}

extern "C" u8 fn_8017EC70(const f32* pos, f32 val) {
    s32 ret = 0;
    char* p = *(char**)((char*)gGraphicsMgr + 0x24);
    if (*(u8*)(p + 0x840) == 0) {
        f32 c, y, x;
        x = pos[0];
        *(u8*)(p + 0x840) = ++ret;
        y = pos[1];
        *(f32*)(p + 0x84c) = x;
        c = lbl_8053DDC8;
        *(f32*)(p + 0x844) = x;
        *(f32*)(p + 0x850) = y;
        *(f32*)(p + 0x848) = y;
        *(f32*)(p + 0x854) = val;
        *(f32*)(p + 0x1d4) = c;
        *(f32*)(p + 0x1d8) = c;
    }
    return ret;
}

extern "C" u8 fn_8017ECC0(void) {
    u32 result = 0;
    void* p = *(void**)((char*)gGraphicsMgr + 0x24);
    if (*(u8*)((char*)p + 0x179) == 0) {
        *(u8*)((char*)p + 0x178) = result = 1;
    }
    return result;
}

extern "C" void fn_8017ECE8(void* thisPtr, f32 a, f32 b) { 
    *(f32*)((char*)thisPtr + 0x0) = a; 
    *(f32*)((char*)thisPtr + 0x4) = b; 
}

extern "C" void* fn_8017ECF4(void* thisPtr, u8 a, u8 b, u8 c, u8 d) {
    *(u8*)((char*)thisPtr + 0x0) = a;
    *(u8*)((char*)thisPtr + 0x1) = b;
    *(u8*)((char*)thisPtr + 0x2) = c;
    *(u8*)((char*)thisPtr + 0x3) = d;
    return thisPtr;
}

extern void* fn_8053AB10_ptr;
extern void* gGraphicsMgr;
extern "C" void fn_8017ED08(void) {
    void* p = *(void**)((char*)gGraphicsMgr + 0x20);
    *(u8*)((char*)p + 0x216) = 1;
}

// JASFakeMatchFSA.h generates the guarded initialization and destructor registration for nine shared pools.
void __sinit_tu_8017C01C_cpp(void) {
}

