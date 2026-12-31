#define GAME_ACTOR_USE_SDK_VEC
#include "Game/Actor.h"
#include "Game/SinitPoolChain.h"
#include "dolphin/gx/GXStruct.h"
#include "JSystem/JParticle/JPAEmitter.h"

extern void* lbl_804A84C8[];
extern "C" void __dt__5ActorFv(Actor*, s32);
extern "C" void ReleaseEmitter(void*);
extern void* gGraphicsMgr;

/* Actor that glows and burns (particle effects 189-192, 1354) while it is
 * active or any of its three room switches is set. */
struct SwitchFireActor : public Actor {
    /* 0x230 */ s32 mState;               /* 0 idle, 1 burning */
    /* 0x234 */ JPABaseEmitter* mEmitters[5];
    /* 0x248 */ u32 mSwitchIds[3];        /* from mSpawnParam bits 22, 17, 12 */
    /* 0x254 */ s32 mBurning;
    /* 0x258 */ f32 mGlowSize;            /* grows to 200 while burning */
};

struct ShadowPosition : Vec {
    ShadowPosition(f32 px, f32 py, f32 pz) {
        x = px;
        y = py;
        z = pz;
    }
};

extern "C" void LightRenderer_DrawShadow(void* mgr, u32 room, Vec* pos, GXColor col, f32 size);
extern "C" void fn_802B055C(SwitchFireActor* self) {
    if (!self->mBurning) {
        if (self->mGlowSize > 0.0f) {
            self->mGlowSize -= 6.0f;
            if (self->mGlowSize <= 0.0f)
                self->mGlowSize = 0.0f;
        } else {
            self->mGlowSize = 0.0f;
        }
    } else {
        if (self->mGlowSize < 200.0f)
            self->mGlowSize += 6.0f;
        else
            self->mGlowSize = 200.0f;
    }
    f32 size = self->mGlowSize;
    GXColor color;
    ShadowPosition pos(8.0f + self->mPos.x, 8.0f + self->mPos.y, 0.0f);
    color.r = 0;
    color.g = 0;
    color.b = 0;
    color.a = 0x80;
    u32 room = self->mRoom;
    LightRenderer_DrawShadow(*(void**)((char*)gGraphicsMgr + 0x2c), room, &pos, color, size);
}

extern "C" void* GetAreaManager();
extern "C" u8 isRoomSwitchSet(void*, u32);
extern "C" void* SpawnParticleEffect(u32, void*, f32, s32, s32, s32, s32, s32, s32);
extern "C" void Actor_PlaySound(void*, u32, s32);
extern "C" u8 fn_801F2B20(void*, u32);

static inline void startEmitter(SwitchFireActor* self, int slot, int effect) {
    if (!self->mEmitters[slot])
        self->mEmitters[slot] = (JPABaseEmitter*)SpawnParticleEffect(self->mRoom, &self->mPos, 1.0f, effect, 0, 0, 0, 0, 1);
}

static inline void stopEmitter(JPABaseEmitter*& emitter) {
    if (emitter) {
        emitter->becomeInvalidEmitter();
        emitter = 0;
    }
}

/* Update: starts burning (fire effects and sounds) once the actor is active
 * or any of its three room switches is set, and goes out again, restoring
 * its normal hit box, when none of them is. */
extern "C" void fn_802B0644(char* p) {
    SwitchFireActor* self = (SwitchFireActor*)p;
    switch (self->mState) {
    case 0:
        if ((u8)self->v11() || isRoomSwitchSet(GetAreaManager(), self->mSwitchIds[0]) ||
            isRoomSwitchSet(GetAreaManager(), self->mSwitchIds[1]) ||
            isRoomSwitchSet(GetAreaManager(), self->mSwitchIds[2])) {
            self->mBurning = 1;
            startEmitter(self, 1, 190);
            startEmitter(self, 2, 191);
            startEmitter(self, 3, 192);
            startEmitter(self, 0, 189);
            startEmitter(self, 4, 1354);
            Actor_PlaySound(self, 0x30005, 0);
            Actor_PlaySound(self, 0x30023, 0);
            self->mState = 1;
        }
        break;
    case 1:
        if (!((u8)self->v11() || isRoomSwitchSet(GetAreaManager(), self->mSwitchIds[0]) ||
              isRoomSwitchSet(GetAreaManager(), self->mSwitchIds[1]) ||
              isRoomSwitchSet(GetAreaManager(), self->mSwitchIds[2]))) {
            self->mBurning = 0;
            stopEmitter(self->mEmitters[1]);
            stopEmitter(self->mEmitters[2]);
            stopEmitter(self->mEmitters[3]);
            stopEmitter(self->mEmitters[0]);
            stopEmitter(self->mEmitters[4]);
            self->mHitBoxMinX = 1.0f;
            self->mHitBoxMinY = 1.0f;
            self->mHitBoxMaxX = -1.0f;
            self->mHitBoxMaxY = -1.0f;
            self->mState = 0;
        } else {
            self->mHitBoxMinX = -56.0f;
            self->mHitBoxMinY = -56.0f;
            self->mHitBoxMaxX = 56.0f;
            self->mHitBoxMaxY = 56.0f;
            fn_801F2B20(self, 0);
        }
        break;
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
    SwitchFireActor* self = (SwitchFireActor*)p;
    self->mSwitchIds[0] = (self->field_90 >> 22) & 0x1f;
    self->mSwitchIds[1] = (self->field_90 >> 17) & 0x1f;
    self->mSwitchIds[2] = (self->field_90 >> 12) & 0x1f;
    self->mHitBoxMinX = 1.0f;
    self->mHitBoxMinY = 1.0f;
    self->mHitBoxMaxX = -1.0f;
    self->mHitBoxMaxY = -1.0f;
    self->mEmitters[0] = 0;
    self->mEmitters[1] = 0;
    self->mEmitters[2] = 0;
    self->mEmitters[3] = 0;
    self->mEmitters[4] = 0;
    self->mState = 0;
    self->mBurning = 0;
    self->mGlowSize = 0.0f;
}

extern "C" {
void v02__5ActorFv();
void v04__5ActorFv();
void v05__5ActorFv();
void v07__5ActorFv();
void v08__5ActorFv();
void v09__5ActorFv();
void v10__5ActorFUlUl();
void v11__5ActorFv();
void v12__5ActorFv();
void v13__5ActorFv();
void v14__5ActorFv();
void v15__5ActorFv();
void v16__5ActorFv();
void v17__5ActorFiPf();
void v18__5ActorFiPf();
}

void* lbl_804A84C8[] = {
    0,
    0,
    (void*)fn_802B0998,
    (void*)fn_802B0A4C,
    (void*)v02__5ActorFv,
    (void*)fn_802B0644,
    (void*)v04__5ActorFv,
    (void*)v05__5ActorFv,
    (void*)fn_802B055C,
    (void*)v07__5ActorFv,
    (void*)v08__5ActorFv,
    (void*)v09__5ActorFv,
    (void*)v10__5ActorFUlUl,
    (void*)v11__5ActorFv,
    (void*)v12__5ActorFv,
    (void*)v13__5ActorFv,
    (void*)v14__5ActorFv,
    (void*)v15__5ActorFv,
    (void*)v16__5ActorFv,
    (void*)v17__5ActorFiPf,
    (void*)v18__5ActorFiPf,
};
