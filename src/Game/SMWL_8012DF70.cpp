#include "types.h"
// Initialize the nine shared JAS memory pools and register their destructors.
#include "Game/SinitPoolChain.h"
#define GAME_ACTOR_USE_SDK_VEC
#include "Game/Actor.h"
#include "JSystem/JGeometry/Vec.h"
#include "Game/ItemBase.h"
#include "JSystem/JGeometry/Box.h"

extern "C" char lbl_8049E8A0[];
extern "C" const f32 lbl_8053CC3C;
extern "C" void __ct__5ActorFv(Actor*);
extern "C" void __dt__5ActorFv(Actor*, s32);
extern "C" void ReleaseEmitter(void*);
extern "C" const f32 lbl_8053CC50;
extern "C" const f32 lbl_8053CC58;
extern "C" const f32 lbl_8053CC5C;
extern "C" const f32 lbl_8053CC60;
extern "C" const char* lbl_80539F40;
extern "C" void* Archive10_GetResource(u32 type, const char* name);
extern "C" void* SpawnParticleEffect(s32 id, void* pos, s32 kind, s32 a, s32 b, s32 c, s32 d, s32 e, f32 scale);
extern "C" void v01__5ActorFv(void* this_);
extern "C" u8* gGraphicsMgr;
extern "C" void Sprite_DrawTexture(void* a, void* b, s32 c, void* d);
extern int __float_epsilon[];

extern const f32 lbl_8053CC54;
#pragma opt_propagation on
#pragma opt_common_subs on
#pragma opt_lifetimes on
// SMWL draw: base draw, then the image at 0x23c through a scale matrix (field_54 scale,
// raised by 32 * (1 - grow) with grow at 0x238) on the TV when the scale isn't zero.
extern "C" void Smwl_Draw(Actor* this_) {
    u8* p = (u8*)this_;
    this_->Actor::v06();
    DrawRec rec;
    DrawRec shadow;
    f32 mtx[3][4];
    BOOL drawShadow = FALSE;
    if (!(((JGeometry::TVec3<f32>*)(p + 0x54))->squared() <= lbl_8053CC50 * *(f32*)__float_epsilon)) {
        mtx[0][3] = lbl_8053CC54;
        mtx[1][3] = lbl_8053CC54;
        mtx[2][3] = lbl_8053CC54;
        f32 scaleY = *(f32*)(p + 0x58);
        f32 scaleX = *(f32*)(p + 0x54);
        f32 scaleZ = *(f32*)(p + 0x5c);
        mtx[0][0] = scaleX;
        mtx[0][1] = lbl_8053CC54;
        mtx[0][2] = lbl_8053CC54;
        mtx[1][0] = lbl_8053CC54;
        mtx[1][1] = scaleY;
        mtx[1][2] = lbl_8053CC54;
        mtx[2][0] = lbl_8053CC54;
        mtx[2][1] = lbl_8053CC54;
        mtx[2][2] = scaleZ;
        f32 offsetY = lbl_8053CC50 * (lbl_8053CC3C - *(f32*)(p + 0x238));
        mtx[0][3] = lbl_8053CC54;
        mtx[2][3] = lbl_8053CC54;
        mtx[1][3] = offsetY;
        rec.w18 = mtx;
    }
    void* pos = p + 0xc;
    s32 image = *(s32*)(p + 0x23c);
    if (drawShadow) {
        Sprite_DrawTexture(*(void**)(gGraphicsMgr + 0x20), pos, image, &shadow);
    }
    if (*(s32*)(p + 0x4) < 8) {
        Sprite_DrawTexture(*(void**)(gGraphicsMgr + 0x20), pos, image, &rec);
    }
}
extern "C" void v03__5ActorFv(void* this_);
extern "C" void detach__5ActorFv(void* this_);
extern "C" void Players_RegisterArea(f32* box, s32 room, s32 handle);
extern "C" void Actor_PlaySound(void* this_, s32 a, s32 b);
extern "C" void fn_801F2DB4(void* this_, s32 a, s32 b, s32 c);
extern "C" s32 Actor_FindOverlappingPlayer(void* this_, s32 a, s32 b, s32 c, s32 d);
extern "C" void Player_HitGroupFromPosition(s32 r, f32* pos);
extern "C" s32 fn_801F2718(void* this_, u32 type);
extern "C" void* GetActorPool(void);
extern "C" s32 ActorPool_GetByHandle(void* a, s32 b);
extern "C" s32 fn_802BA9F8(void);
extern "C" s32 ApproachByStep(f32* t, f32 a, f32 b);
extern "C" void Actor_PlayJingle(void* this_, s32 st);
extern "C" f32 lbl_8053CC38;
extern "C" f32 lbl_8053CC40;
extern "C" f32 lbl_8053CC44;
extern "C" f32 lbl_8053CC48;
extern "C" f32 lbl_8053CC4C;
extern "C" void ReleaseEmitter(void* p);
#pragma opt_propagation off
// SMWL update. State 0: idle; while a FIRE actor touches it, it smoulders
// (smoke effects on the first frame) and after 60 frames it bursts into flame
// and goes to state 1, where its scale (+0x238) shrinks until it detaches
// itself (state 2). The scale is copied to the actor's xyz scale every frame.
extern "C" void Smwl_Update(Actor* this_) {
    u8* self = (u8*)this_;
    v03__5ActorFv(this_);
    JGeometry::TBox2f bounds;
    f32* box = (f32*)&bounds;
    JGeometry::TVec3f effectPos;
    f32 soundPos[2];
    bounds.set(*(JGeometry::TBox2f*)(self+0x60));
    bounds.addPos(*(JGeometry::TVec2f*)(self+0xc));
    Players_RegisterArea(box, *(s32*)(self + 0x4), *(s32*)(self + 0x198));
    switch (*(s32*)(self + 0x230)) {
    case 2:
    default: break;
    case 0:
        Actor_PlaySound(this_, 0x50069, 0);
        fn_801F2DB4(this_, 'NULL', 'NULL', 0);
        s32 hitPlayer = Actor_FindOverlappingPlayer(this_, 0, 0, 1, -1);
        u8 burning;
        if (hitPlayer >= 0) {
            Actor_PlaySound(this_, 0x400d1, 0);
            f32 y = *(f32*)(self + 0x10);
            soundPos[0] = *(f32*)(self + 0xc);
            soundPos[1] = y;
            Player_HitGroupFromPosition(hitPlayer, soundPos);
        }
        s32 fire = fn_801F2718(this_, 'FIRE');
            if (fire <= 0) {
                burning = 0;
            } else {
                if ((u32)ActorPool_GetByHandle(GetActorPool(), fire) == 0) {
                    burning = 0;
                } else {
                    if (fn_802BA9F8() == 1) {
                        burning = 1;
                    } else {
                        burning = 0;
                    }
                }
            }
        if (!burning) {
            *(s32*)(self + 0x234) = 0;
        } else {
            if (*(s32*)(self + 0x234) == 0) {
                effectPos = *(JGeometry::TVec3f*)(self + 0xc);
                effectPos.y = effectPos.y + lbl_8053CC38;
                SpawnParticleEffect(*(s32*)(self + 0x4), &effectPos, 0x28d, 0, 0, 0, 0, 1, *(f32*)(self + 0x238));
                SpawnParticleEffect(*(s32*)(self + 0x4), &effectPos, 0x28e, 0, 0, 0, 0, 1, *(f32*)(self + 0x238));
                Actor_PlaySound(this_, 0x30061, 0);
            }
            *(s32*)(self + 0x234) = *(s32*)(self + 0x234) + 1;
            if (*(s32*)(self + 0x234) >= 60) {
                *(s32*)(self + 0x230) = 1;
                ReleaseEmitter(*(void**)(self + 0x240));
                ReleaseEmitter(*(void**)(self + 0x244));
                SpawnParticleEffect(*(s32*)(self + 0x4), self + 0xc, 0x44f, 0, 0, 0, 0, 1, lbl_8053CC3C);
                SpawnParticleEffect(*(s32*)(self + 0x4), self + 0xc, 0x450, 0, 0, 0, 0, 1, lbl_8053CC3C);
                SpawnParticleEffect(*(s32*)(self + 0x4), self + 0xc, 0x451, 0, 0, 0, 0, 1, lbl_8053CC3C);
                Actor_PlaySound(this_, 0x5006a, 0);
            }
        }
        break;
    case 1:
        self[0x11d] = 0;
        f32 limit = 0.5f;
        u8 done;
        if (*(f32*)(self+0x238)>=limit && ApproachByStep((f32*)(self+0x238),limit,lbl_8053CC44)!=0) {
            done=0;
        } else {
            if (ApproachByStep((f32*)(self+0x238),lbl_8053CC48,lbl_8053CC4C)==0) done=1; else done=0;
        }
        if (done) {
            *(s32*)(self + 0x230) = 2;
            Actor_PlayJingle(this_, 3);
            detach__5ActorFv(this_);
        }
        break;
    }
    f32 scale = *(f32*)(self + 0x238);
    *(f32*)(self + 0x54) = scale;
    *(f32*)(self + 0x58) = scale;
    *(f32*)(self + 0x5c) = scale;
}
#pragma opt_propagation reset
extern "C" void v01__5ActorFv(void*);
#pragma opt_propagation off
extern "C" void fn_8012E5A0(Actor* p) {
    v01__5ActorFv(p);
    f32 b;
    f32 a;
    f32 d;
    f32 c;
    a = lbl_8053CC58;
    b = lbl_8053CC5C;
    *(f32*)((char*)p + 0x60) = a;
    c = lbl_8053CC60;
    *(f32*)((char*)p + 0x64) = b;
    d = lbl_8053CC50;
    *(f32*)((char*)p + 0x68) = c;
    *(f32*)((char*)p + 0x6c) = d;
    *(f32*)((char*)p + 0x70) = *(f32*)((char*)p + 0x60);
    *(f32*)((char*)p + 0x74) = *(f32*)((char*)p + 0x64);
    *(f32*)((char*)p + 0x78) = *(f32*)((char*)p + 0x68);
    *(f32*)((char*)p + 0x7c) = *(f32*)((char*)p + 0x6c);
    *(f32*)((char*)p + 0x80) = *(f32*)((char*)p + 0x60);
    *(f32*)((char*)p + 0x84) = *(f32*)((char*)p + 0x64);
    *(f32*)((char*)p + 0x88) = *(f32*)((char*)p + 0x68);
    *(f32*)((char*)p + 0x8c) = *(f32*)((char*)p + 0x6c);
    *(s32*)((char*)p + 0x108) = 1000;
    *(s32*)((char*)p + 0xb8) = 1;
    *(s32*)((char*)p + 0xf8) = 2;
    *(s32*)((char*)p + 0xbc) = 3;
    *(s32*)((char*)p + 0x1a4) = 1;
    *(s32*)((char*)p + 0xb0) = 0xa040304;
    if (*(void**)((char*)p + 0x23c) == 0) {
        *(void**)((char*)p + 0x23c) = Archive10_GetResource('TIMG', lbl_80539F40);
    }
    if (*(void**)((char*)p + 0x240) == 0) {
        *(void**)((char*)p + 0x240) = SpawnParticleEffect(p->field_04, (char*)p + 0xc, 0x452, 0, 0, 0, 0, 1, lbl_8053CC3C);
    }
    if (*(void**)((char*)p + 0x244) == 0) {
        *(void**)((char*)p + 0x244) = SpawnParticleEffect(p->field_04, (char*)p + 0xc, 0x453, 0, 0, 0, 0, 1, lbl_8053CC3C);
    }
}
#pragma opt_propagation reset
extern "C" Actor* fn_8012E6EC(Actor* p, s16 n) {
    if (p != 0) {
        *(void**)p = lbl_8049E8A0;
        if (*(void**)((char*)p + 0x240) != 0) {
            ReleaseEmitter(*(void**)((char*)p + 0x240));
            *(s32*)((char*)p + 0x240) = 0;
        }
        if (*(void**)((char*)p + 0x244) != 0) {
            ReleaseEmitter(*(void**)((char*)p + 0x244));
            *(s32*)((char*)p + 0x244) = 0;
        }
        __dt__5ActorFv(p, 0);
        if (n > 0) operator delete(p);
    }
    return p;
}

extern "C" Actor* fn_8012E780(Actor* p) {
    __ct__5ActorFv(p);
    *(void**)p = lbl_8049E8A0;
    *(s32*)((char*)p + 0x230) = 0;
    *(s32*)((char*)p + 0x234) = 0;
    *(f32*)((char*)p + 0x238) = lbl_8053CC3C;
    *(s32*)((char*)p + 0x23c) = 0;
    *(s32*)((char*)p + 0x240) = 0;
    *(s32*)((char*)p + 0x244) = 0;
    return p;
}
