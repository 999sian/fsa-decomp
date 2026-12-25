#define GAME_ACTOR_USE_SDK_VEC
#include "Game/Actor.h"
#include "JSystem/JGeometry/Vec.h"
#include "dolphin/gx/GXStruct.h"
#include "JSystem/JParticle/JPAEmitter.h"

extern "C" char lbl_804A84C8[];
extern "C" void __dt__5ActorFv(Actor*, s32);
extern "C" void ReleaseEmitter(void*);
extern "C" const f32 lbl_805409A0;
extern "C" const f32 lbl_805409A4;
extern "C" const f32 lbl_80540990;
extern const f32 lbl_80540994;
extern const f32 lbl_80540998;
extern const f32 lbl_8054099C;
extern void* lbl_8053AB10;

/* Actor that glows and burns (particle effects 189-192, 1354) while it is
 * active or any of its three room switches is set. */
struct SwitchFireActor : public Actor {
    /* 0x230 */ s32 mState;               /* 0 idle, 1 burning */
    /* 0x234 */ JPABaseEmitter* mEmitters[5];
    /* 0x248 */ u32 mSwitchIds[3];        /* from mSpawnParam bits 22, 17, 12 */
    /* 0x254 */ s32 mBurning;
    /* 0x258 */ f32 mGlowSize;            /* grows to 200 while burning */
};
extern "C" void LightRenderer_DrawShadow(void* mgr, void* room, void* pos, GXColor col, f32 size);
extern "C" void fn_802B055C(char* p) {
    if (*(s32*)(p + 0x254) == 0) {
        if (*(f32*)(p + 0x258) > 0.0f) {
            *(f32*)(p + 0x258) -= 6.0f;
            if (*(f32*)(p + 0x258) <= 0.0f)
                *(f32*)(p + 0x258) = 0.0f;
        } else {
            *(f32*)(p + 0x258) = 0.0f;
        }
    } else {
        if (*(f32*)(p + 0x258) < 200.0f)
            *(f32*)(p + 0x258) += 6.0f;
        else
            *(f32*)(p + 0x258) = 200.0f;
    }
    f32 size = *(f32*)(p + 0x258);
    GXColor color;
    JGeometry::TVec3<f32> pos(8.0f + *(f32*)(p + 0xc), 8.0f + *(f32*)(p + 0x10), 0.0f);
    color.r = 0;
    color.g = 0;
    color.b = 0;
    color.a = 0x80;
    void* room = *(void**)(p + 4);
    LightRenderer_DrawShadow(*(void**)((char*)lbl_8053AB10 + 0x2c), room, &pos, color, size);
}

extern "C" void* GetAreaManager();
extern "C" u8 isRoomSwitchSet(void*, u32);
extern "C" void* SpawnParticleEffect(u32, void*, f32, s32, s32, s32, s32, s32, s32);
extern "C" void Actor_PlaySound(void*, u32, s32);
extern "C" u8 fn_801F2B20(void*, u32);
extern "C" const f32 lbl_805409A8;
extern "C" const f32 lbl_805409AC;
/* Update: starts burning (fire effects and sounds) once the actor is active
 * or any of its three room switches is set, and goes out again, restoring
 * its normal hit box, when none of them is. */
extern "C" void fn_802B0644(char* p) {
SwitchFireActor* self = (SwitchFireActor*)p;
switch (self->mState) {
case 0:
if ((u8)self->v11() || isRoomSwitchSet(GetAreaManager(), self->mSwitchIds[0]) || isRoomSwitchSet(GetAreaManager(), self->mSwitchIds[1]) || isRoomSwitchSet(GetAreaManager(), self->mSwitchIds[2])) {
self->mBurning = 1;
if (!self->mEmitters[1]) self->mEmitters[1] = (JPABaseEmitter*)SpawnParticleEffect(self->mRoom, &self->mPos, lbl_805409A0, 190, 0, 0, 0, 0, 1);
if (!self->mEmitters[2]) self->mEmitters[2] = (JPABaseEmitter*)SpawnParticleEffect(self->mRoom, &self->mPos, lbl_805409A0, 191, 0, 0, 0, 0, 1);
if (!self->mEmitters[3]) self->mEmitters[3] = (JPABaseEmitter*)SpawnParticleEffect(self->mRoom, &self->mPos, lbl_805409A0, 192, 0, 0, 0, 0, 1);
if (!self->mEmitters[0]) self->mEmitters[0] = (JPABaseEmitter*)SpawnParticleEffect(self->mRoom, &self->mPos, lbl_805409A0, 189, 0, 0, 0, 0, 1);
if (!self->mEmitters[4]) self->mEmitters[4] = (JPABaseEmitter*)SpawnParticleEffect(self->mRoom, &self->mPos, lbl_805409A0, 1354, 0, 0, 0, 0, 1);
Actor_PlaySound(self, 0x30005, 0); Actor_PlaySound(self, 0x30023, 0); self->mState = 1;
} break;
case 1:
if (!((u8)self->v11() || isRoomSwitchSet(GetAreaManager(), self->mSwitchIds[0]) || isRoomSwitchSet(GetAreaManager(), self->mSwitchIds[1]) || isRoomSwitchSet(GetAreaManager(), self->mSwitchIds[2]))) {
self->mBurning = 0;
if (self->mEmitters[1]) { self->mEmitters[1]->becomeInvalidEmitter(); self->mEmitters[1] = 0; }
if (self->mEmitters[2]) { self->mEmitters[2]->becomeInvalidEmitter(); self->mEmitters[2] = 0; }
if (self->mEmitters[3]) { self->mEmitters[3]->becomeInvalidEmitter(); self->mEmitters[3] = 0; }
if (self->mEmitters[0]) { self->mEmitters[0]->becomeInvalidEmitter(); self->mEmitters[0] = 0; }
if (self->mEmitters[4]) { self->mEmitters[4]->becomeInvalidEmitter(); self->mEmitters[4] = 0; }
self->field_60 = lbl_805409A0; self->field_64 = lbl_805409A0; self->field_68 = lbl_805409A4; self->field_6C = lbl_805409A4; self->mState = 0;
} else {
self->field_60 = lbl_805409A8; self->field_64 = lbl_805409A8; self->field_68 = lbl_805409AC; self->field_6C = lbl_805409AC; fn_801F2B20(self, 0);
} break;
}
}

extern "C" void* fn_802B0998(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        char* p = (char*)this_;
        *(void**)p = lbl_804A84C8;
        if (*(void**)(p + 0x234) != 0) {
            ReleaseEmitter(*(void**)(p + 0x234));
        }
        if (*(void**)(p + 0x238) != 0) {
            ReleaseEmitter(*(void**)(p + 0x238));
        }
        if (*(void**)(p + 0x23c) != 0) {
            ReleaseEmitter(*(void**)(p + 0x23c));
        }
        if (*(void**)(p + 0x240) != 0) {
            ReleaseEmitter(*(void**)(p + 0x240));
        }
        if (*(void**)(p + 0x244) != 0) {
            ReleaseEmitter(*(void**)(p + 0x244));
        }
        __dt__5ActorFv((Actor*)this_, 0);
        if (freeFlag > 0) {
            operator delete(this_);
        }
    }
    return this_;
}

extern "C" void fn_802B0A4C(char* p) {
    *(u32*)(p + 0x248) = (*(u32*)(p + 0x90) >> 22) & 0x1f;
    *(u32*)(p + 0x24c) = (*(u32*)(p + 0x90) >> 17) & 0x1f;
    *(u32*)(p + 0x250) = (*(u32*)(p + 0x90) >> 12) & 0x1f;
    *(f32*)(p + 0x60) = lbl_805409A0;
    *(f32*)(p + 0x64) = lbl_805409A0;
    *(f32*)(p + 0x68) = lbl_805409A4;
    *(f32*)(p + 0x6c) = lbl_805409A4;
    *(u32*)(p + 0x234) = 0;
    *(u32*)(p + 0x238) = 0;
    *(u32*)(p + 0x23c) = 0;
    *(u32*)(p + 0x240) = 0;
    *(u32*)(p + 0x244) = 0;
    *(u32*)(p + 0x230) = 0;
    *(u32*)(p + 0x254) = 0;
    *(f32*)(p + 0x258) = lbl_80540990;
}


#include "JSystem/JAudio/JASFakeMatchFSA.h"
