#include "Game/RegionalOffsets.h"
#include "types.h"
#define GAME_ACTOR_USE_SDK_VEC
#include "Game/Actor.h"
#include "JSystem/JGeometry/Vec.h"


extern "C" void __dt__5ActorFv(void* this_, int flag);
extern "C" void __dl__FPv(void* p);
extern void* lbl_804AB2B0[];
extern u8* gGameContext;
extern f32 lbl_80541AA0;
extern f32 lbl_80541AC8;
extern "C" void* fn_8031FD60(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        *(void**)this_ = lbl_804AB2B0;
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

extern f64 lbl_80541AA8;
extern f32 lbl_80541A98;
extern f32 lbl_80541A9C;
extern f32 lbl_80541AB0;
extern f32 lbl_80541AB4;
extern f32 lbl_80541AB8;
extern "C" void* GetActorPool(void);

// Fireball launcher: spawns a 'FIRE' actor every time mTimer runs out.
class FireLauncher : public Actor {
public:
    /* 0x230 */ JGeometry::TVec3f mSpawnPos;
    /* 0x23c */ f32 mProbability;
    /* 0x240 */ s32 mTimer;
    /* 0x244 */ u8 mBaseInterval;
    /* 0x245 */ u8 mRandomInterval;
    /* 0x248 */ u32 mDirection;
    /* 0x24c */ u32 mFireParam;
    /* 0x250 */ u32 mSpeed;
    /* 0x254 */ u8 m254;
    /* 0x255 */ u8 m255;
};

static inline f32 rand01(void) {
    u32* s = (u32*)(gGameContext + GAME_RNG_SEED);
    *s = *s * 0x19660du + 0x3c6ef35fu;
    u32 a = (*s >> 9) | 0x3f800000u;
    return *(f32*)&a - 1.0f;
}
extern "C" void Actor_CreateByID(void* manager, s32 procName, u32 param, Vec* pos, u32 flags, s32 r8, s32 r9);
// Spawn a fireball when the countdown expires, then choose the next firing interval.
extern "C" void FireLauncher_Update(void* this_) {
    // Fire when the countdown expires, then randomize the next interval.
    FireLauncher* launcher = (FireLauncher*)this_;
    JGeometry::TVec3<f32> pos(*(Vec*)&launcher->mSpawnPos);

    if ((u8)launcher->v11()) {
        return;
    }
    if (launcher->mTimer == 0) {
        switch ((s32)launcher->mDirection) {
        case 0:
            pos.x += lbl_80541A98;
            break;
        case 1:
            pos.x -= lbl_80541A98;
            break;
        case 2:
            pos.y += lbl_80541A9C;
            break;
        case 3:
            pos.y -= lbl_80541A9C;
            break;
        }
        if (launcher->mDirection >= 2) {
            if (launcher->m254 == 0) {
                u8* rng = gGameContext;
                *(u32*)(rng + GAME_RNG_SEED) = *(u32*)(rng + GAME_RNG_SEED) * 0x19660d + 0x3c6ef35f;
                u32 bits = (*(u32*)(rng + GAME_RNG_SEED) >> 9) | 0x3f800000;
                f32 sideRoll = *(f32*)&bits - 1.0f;
                if (sideRoll <= launcher->mProbability) {
                    pos.x = pos.x + lbl_80541AA8;
                    launcher->mProbability = lbl_80541AB0;
                } else {
                    pos.x = pos.x - lbl_80541AA8;
                    launcher->mProbability = lbl_80541AB4;
                }
            } else {
                if (launcher->mDirection == 2) {
                    pos.y -= lbl_80541AB8;
                } else {
                    pos.y += lbl_80541AB8;
                }
            }
        }
        Actor_CreateByID(GetActorPool(), 'FIRE', launcher->mRoom, &pos, launcher->mFireParam & 0xF80101FF, -1, -1);
    }
    if (launcher->mTimer <= 0) {
        u8* rng = gGameContext;
        *(u32*)(rng + GAME_RNG_SEED) = *(u32*)(rng + GAME_RNG_SEED) * 0x19660d + 0x3c6ef35f;
        u32 bits = (*(u32*)(rng + GAME_RNG_SEED) >> 9) | 0x3f800000;
        launcher->mTimer = launcher->mBaseInterval + (s32)((f32)(int)launcher->mRandomInterval * (*(f32*)&bits - 1.0f));
    } else {
        (launcher->mTimer)--;
    }
}

#pragma opt_common_subs reset
#pragma opt_lifetimes off
extern "C" void fn_80320024(void* this_) {
    FireLauncher* self = (FireLauncher*)this_;
    self->mFireParam = 0;
    self->mSpeed = self->field_90 & 0xf;
    if (self->mSpeed < 3) {
        self->mSpeed = 3;
    }
    f32 probability = 0.5f;
    self->mSpawnPos = *(JGeometry::TVec3f*)&self->mPos;
    self->mProbability = probability;
    self->mBaseInterval = self->field_90 >> 8;
    self->mRandomInterval = self->field_90 >> 16;
    self->mTimer = (s32)(rand01() * self->mRandomInterval);
    self->m254 = (self->field_90 >> 24) & 1;
    self->m255 = (self->field_90 >> 25) & 1;
    u32 v = self->field_90;
    u32 t = ((v & 0x30) ^ 0x20) | 0xf;
    self->mFireParam = (v & 0xF8000000) | (t | (self->mSpeed << 6)) | (self->m255 << 16);
    self->mDirection = ((self->field_90 >> 4) & 3) ^ 2;
}
#pragma opt_lifetimes reset
#include "JSystem/JAudio/JASFakeMatchFSA.h"
