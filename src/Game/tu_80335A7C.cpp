#include "Game/RegionalOffsets.h"
#include "types.h"
#include "Game/SinitPoolChain.h"
#include "JSystem/JGeometry/Vec.h"
#define GAME_ACTOR_USE_SDK_VEC
#include "Game/Actor.h"


extern "C" void __dt__5ActorFv(void* this_, s32 flag);
extern "C" void __dl__FPv(void* p);
extern void* lbl_804ABA38[];
struct Vec2_FSA {
    f32 x;
    f32 y;
};

struct Vec3_FSA {
    Vec2_FSA xy;
    f32 z;
};

extern "C" void* gGameContext;
extern "C" s32 Actor_CreateByID(void* mgr, u32 name, u32 id, f32* pos, u32 arg5, s32 arg6, s32 arg7);
extern "C" void* GetActorPool(void);

static inline f32 rand01(void) {
    u32* s = (u32*)((u8*)gGameContext + GAME_RNG_SEED);
    *s = *s * 0x19660du + 0x3c6ef35fu;
    u32 a = (*s >> 9) | 0x3f800000u;
    return *(f32*)&a - 1.0f;
}

extern "C" void* fn_80335A7C(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        *(void**)this_ = lbl_804ABA38;
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

extern "C" void BallSpawner_Update(void* actor) {
    // In pattern mode, fire five offset shots followed by one from the origin.
    BallSpawner* spawner = (BallSpawner*)actor;
    JGeometry::TVec3f pos(*(JGeometry::TVec3f*)&spawner->origin);

    if ((u8)((Actor*)actor)->v11()) {
        return;
    }
    if (spawner->timer == 0) {
        if (spawner->pattern != 0) {
            u8 shotsLeft = spawner->offsetShotsLeft;
            if (shotsLeft == 0) {
                spawner->offsetShotsLeft = BallSpawner::OffsetShots;
                spawner->field_90 |= 1;
            } else {
                spawner->offsetShotsLeft = shotsLeft - 1;
                spawner->field_90 &= ~1ULL;
                if (spawner->direction < 2) {
                    f32 roll = rand01();
                    if (roll <= spawner->positiveChance) {
                        pos.x += 8.0;
                        spawner->positiveChance = 0.2f;
                    } else {
                        pos.x -= 8.0;
                        spawner->positiveChance = 0.8f;
                    }
                } else {
                    f32 roll = rand01();
                    if (roll <= spawner->positiveChance) {
                        pos.y += 8.0f;
                        spawner->positiveChance = 0.2f;
                    } else {
                        pos.y -= 8.0f;
                        spawner->positiveChance = 0.8f;
                    }
                }
            }
        }
        Actor_CreateByID(GetActorPool(), BallSpawner::BallID, spawner->mRoom,
                         (f32*)&pos, spawner->field_90 & 0xf80000ffu, -1, -1);
    }
    if (spawner->timer <= 0) {
        spawner->timer = spawner->minDelay + (s32)(spawner->delayRange * rand01());
    } else {
        spawner->timer -= 1;
    }
}

extern "C" void* gGameContext;
extern "C" f32 lbl_80542020;
extern "C" f32 lbl_80541FF8;
extern "C" void fn_80335D4C(void* this_) {
    u8* p = (u8*)this_;
    *(u32*)(p + 0xb0) = 0x2000;
    f32 probability = 0.5f;
    *(JGeometry::TVec3f*)(p + 0x230) = *(JGeometry::TVec3f*)(p + 0xc);
    *(f32*)(p + 0x23c) = probability;
    p[0x244] = (*(u32*)(p + 0x90) >> 8) & 0xff;
    p[0x245] = (*(u32*)(p + 0x90) >> 16) & 0xff;
    *(s32*)(p + 0x240) = (s32)((f32)p[0x245] * rand01());
    p[0x246] = 5;
    p[0x247] = *(u32*)(p + 0x90) & 0xf;
    p[0x248] = (*(u32*)(p + 0x90) >> 4) & 0xf;
}

