// TKTA_801549B0: .text 0x801549B0-0x801555D8 (actor TKTA)
// Function bodies adapted from EverydaySimpleDev/FSA-Decomp (CC0).
#include "Game/RegionalOffsets.h"
#include "types.h"
#include "JSystem/JMath/JMath.h"

extern const f32 lbl_8053D330;
extern const f32 lbl_8053D334;
extern const f32 lbl_8053D338;
extern const f32 lbl_8053D340;
extern const f32 lbl_8053D344;
extern const f32 lbl_8053D350;
extern const f32 lbl_8053D358;
extern "C" void GetAreaManager();
extern "C" u8 fn_802DCD0C();
extern "C" u16 fn_80226998(f32* pos, void* room);
extern "C" s32 fn_801F3D94(void* this_, s32 a);
extern "C" u8 fn_801F305C(void* this_);
extern "C" u8 Actor_ResolveTerrainCollision(void* this_, s32 a, s32 b);
extern "C" void Actor_HitOverlappingPlayers(void* this_, s32 a, s32 b, s32 c);
extern "C" void ApproachClamped(void* vec, f32 a, f32 b, f32 c);

// ---- from Game/fn_801549B0_dtor.cpp

extern "C" void __dt__5ActorFv(void* this_, int flag);
#ifndef dtor_80084580
#define dtor_80084580(p) (::operator delete(p))
#endif
extern void* lbl_8049FD50[];

extern "C" void* fn_801549B0(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        *(void**)this_ = lbl_8049FD50;
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            dtor_80084580(this_);
        }
    }
    return this_;
}

// ---- from Game/fn_80154A10.cpp

extern "C" void* GetActorPool();
extern "C" void Actor_Spawn(void* base, u32 fourCC, u32 owner, void* posPtr, s32 flag);
extern "C" void Actor_CreateByID(void* base, u32 fourCC, u32 owner, void* posPtr, s32 a, s32 b, s32 c);
extern "C" void v07__5ActorFv(void* this_);

extern "C" void fn_80154A10(void* this_) {
    char* p = (char*)this_;
    *(s32*)(p + 0x18c) = 0;
    if (*(u32*)(p + 0x90) != 0) {
        void* base = GetActorPool();
        Actor_Spawn(base, 0x52555059, *(u32*)(p + 0x4), p + 0xc, 3);
    } else {
        void* base = GetActorPool();
        Actor_CreateByID(base, 0x48415254, *(u32*)(p + 0x4), p + 0xc, 0, -1, -1);
    }
    v07__5ActorFv(this_);
}

extern "C" void Actor_DrawSprite(void* this_, void* table, u32 id, void* data, f32 f1, f32 f2, s32 mode);
extern char lbl_80465DE8[];
extern const f32 lbl_8053D330;
extern const f32 lbl_8053D334;

extern "C" void fn_80154A98(char* this_) {
    f32 mtx[3][4];
    u8 buf[0x48];

    *(s32*)(buf + 0x10) = -1;
    *(s32*)(buf + 0x14) = -1;

    for (u8 i = 0; i < 16; i++) {
        buf[i] = i;
    }

    *(s32*)(buf + 0x10) = -1;
    *(s32*)(buf + 0x14) = 0;
    *(s32*)(buf + 0x18) = 0;
    buf[0x1c] = 0;
    buf[0x1d] = 0;
    buf[0x1e] = 0;
    buf[0x1f] = 1;
    buf[0x20] = 1;
    buf[0x21] = 0;
    buf[0x22] = 0;
    buf[0x23] = 0;
    buf[0x24] = 0;
    buf[0x25] = 0;
    buf[0x26] = 1;
    *(s32*)(buf + 0x28) = 3;
    buf[0x2c] = 1;
    buf[0x2d] = 0;
    buf[0x2e] = 0;
    *(s32*)(buf + 0x30) = -1;
    *(s32*)(buf + 0x34) = 0;
    *(s32*)(buf + 0x38) = 2;

    mtx[0][3] = lbl_8053D330;
    mtx[1][3] = lbl_8053D330;
    mtx[2][3] = lbl_8053D330;

    if (!(*(u32*)(this_ + 0x90) & 2)) {
        if (*(u32*)(this_ + 0x90) != 0) {
            f32 sx;
            f32 sy;
            f32 sz;
            sz = *(f32*)(this_ + 0x5c);
            sy = *(f32*)(this_ + 0x58);
            sx = *(f32*)(this_ + 0x54);
            mtx[0][0] = sx;
            mtx[0][1] = lbl_8053D330;
            mtx[0][2] = lbl_8053D330;
            mtx[1][0] = lbl_8053D330;
            mtx[1][1] = sy;
            mtx[1][2] = lbl_8053D330;
            mtx[2][0] = lbl_8053D330;
            mtx[2][1] = lbl_8053D330;
            mtx[2][2] = sz;
            buf[0x1f] = 0;
            *(void**)(buf + 0x18) = mtx;
        }
        Actor_DrawSprite(this_, lbl_80465DE8, *(s32*)(this_ + 0x250) + (*(s32*)(this_ + 0x90) * 3 + 0x49), buf, lbl_8053D334, lbl_8053D334, 7);
    }
}

struct TktaRandom {
    unsigned int seed;
    unsigned int next() {
        seed = seed * 0x19660d + 0x3c6ef35f;
        return seed;
    }
    f32 get() {
        union { f32 f; u32 s; } out;
        out.s = (next() >> 9) | 0x3f800000;
        return out.f - lbl_8053D334;
    }
};
struct TktaGame { u8 pad[GAME_RNG_SEED]; TktaRandom rnd; };
extern TktaGame* gGameContext;
extern "C" void Actor_FindNearestPlayer(void* this_, u32 a, u16* ang, s32* out, s32 b, s32 c, s32 d, s32 e);
extern const f32 lbl_8053D33C;
extern const f32 lbl_8053D348;
extern const f32 lbl_8053D34C;
extern const f32 lbl_8053D354;
extern "C" void SpawnParticleEffect(u32 room, Vec* pos, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, f32 g);
#include "JSystem/JGeometry/Vec.h"

// Wait for a tile change when configured, then update the enemy's hopping and landing behavior.
extern "C" void fn_80154C30(void* actor) {
    char* hopper = (char*)actor;
    u8 hitWall;

    if (*(u32*)(hopper + 0x90) == 2 || *(u32*)(hopper + 0x90) == 3) {
        if (*(u16*)(hopper + 0x254) == 0xffff) {
            GetAreaManager();
            if (fn_802DCD0C()) {
                return;
            }
            void* room = *(void**)(hopper + 4);
            JGeometry::TVec2<f32> tilePosition(*(f32*)(hopper + 0xc), *(f32*)(hopper + 0x10));
            *(u16*)(hopper + 0x254) = fn_80226998(&tilePosition.x, room);
            return;
        }
        void* room = *(void**)(hopper + 4);
            JGeometry::TVec2<f32> tilePosition(*(f32*)(hopper + 0xc), *(f32*)(hopper + 0x10));
        if (*(u16*)(hopper + 0x254) == fn_80226998(&tilePosition.x, room)) {
            return;
        }
        *(u32*)(hopper + 0x90) &= 1;
    }

    if (fn_801F3D94(actor, 1) != 0) {
        Actor_ResolveTerrainCollision(actor, 0, 0);
        return;
    }
    if (*(s32*)(hopper + 0x230) == 0 && fn_801F305C(actor)) {
        *(s32*)(hopper + 0x238) = 0;
        Actor_ResolveTerrainCollision(actor, 0, 0);
        return;
    }
    if (*(s32*)(hopper + 0x234) > 0) {
        *(s32*)(hopper + 0x234) -= 1;
    }
    if (*(s32*)(hopper + 0x238) > 0) {
        *(s32*)(hopper + 0x238) -= 1;
    }
    if (*(s32*)(hopper + 0x23c) > 0) {
        *(s32*)(hopper + 0x23c) -= 1;
    }
    ApproachClamped(hopper + 0x3c, *(f32*)(hopper + 0x258), lbl_8053D338, lbl_8053D334);
    ApproachClamped(hopper + 0x40, *(f32*)(hopper + 0x25c), lbl_8053D338, lbl_8053D334);
    ((JGeometry::TVec3<f32>*)(hopper + 0xc))->add(*(JGeometry::TVec3<f32>*)(hopper + 0x3c));
    Actor_HitOverlappingPlayers(actor, -100, -1, 1);
    hitWall = Actor_ResolveTerrainCollision(actor, 0, 0);

    switch (*(s32*)(hopper + 0x230)) {
    case 0:
        if (*(s32*)(hopper + 0x238) == 0) {
            u16 heading = 0;
            s32 playerQuadrant = 0;
            if (!(*(u32*)(hopper + 0x90) & 1)) {
                *(f32*)(hopper + 0x44) = lbl_8053D33C;
            } else {
                *(f32*)(hopper + 0x44) = lbl_8053D340;
            }
            f32 steeringRoll = gGameContext->rnd.get();
            if (steeringRoll < lbl_8053D344) {
                Actor_FindNearestPlayer(actor, *(u32*)(hopper + 0x198), &heading, &playerQuadrant, 0, 0, 0, 0);
            } else {
                TktaGame* game = gGameContext;
                heading = (s32)(lbl_8053D348 * game->rnd.get());
            }
            *(f32*)(hopper + 0x258) = lbl_8053D34C * JMath::sincosTable_.sinShort(heading);
            *(f32*)(hopper + 0x25c) = lbl_8053D34C * JMath::sincosTable_.cosShort(heading);
            if (playerQuadrant == -1) {
                *(f32*)(hopper + 0x258) = lbl_8053D330;
                *(f32*)(hopper + 0x25c) = lbl_8053D330;
                *(f32*)(hopper + 0x260) = lbl_8053D330;
            }
            *(u32*)(hopper + 0xb0) = 0;
            *(s32*)(hopper + 0x250) = 2;
            *(s32*)(hopper + 0x230) = 1;
        } else if (*(s32*)(hopper + 0x234) == 0) {
            (*(s32*)(hopper + 0x250))++;
            *(s32*)(hopper + 0x250) &= 1;
            *(s32*)(hopper + 0x234) = 8;
        }
        break;
    case 1:
        if (hitWall) {
            *(f32*)(hopper + 0x258) = lbl_8053D330;
            *(f32*)(hopper + 0x25c) = lbl_8053D330;
            *(f32*)(hopper + 0x260) = lbl_8053D330;
            *(f32*)(hopper + 0x3c) = lbl_8053D330;
            *(f32*)(hopper + 0x40) = lbl_8053D330;
        }
        *(f32*)(hopper + 0x44) -= lbl_8053D350;
        if (*(f32*)(hopper + 0x14) <= 0.0f && *(f32*)(hopper + 0x44) < 0.0f) {
            JGeometry::TVec3<f32> dustPosition;
            dustPosition.set(*(JGeometry::TVec3<f32>*)(hopper + 0xc));
            dustPosition.y += lbl_8053D354;
            SpawnParticleEffect(*(u32*)(hopper + 4), &dustPosition, 0x3cf, 0, 0, 0, 0, 1, lbl_8053D334);
            *(s32*)(hopper + 0x234) = 16;
            *(s32*)(hopper + 0x250) = 1;
            *(f32*)(hopper + 0x258) = lbl_8053D330;
            *(f32*)(hopper + 0x25c) = lbl_8053D330;
            *(f32*)(hopper + 0x260) = lbl_8053D330;
            *(f32*)(hopper + 0x44) = lbl_8053D330;
            *(f32*)(hopper + 0x14) = lbl_8053D330;
            *(u32*)(hopper + 0xb0) = 0x11101;
            *(s32*)(hopper + 0x238) = (s32)(lbl_8053D358 * gGameContext->rnd.get()) + 50;
            if ((*(u32*)(hopper + 0x90) & 1) && *(s32*)(hopper + 0x108) < 8) {
                TktaGame* game = gGameContext;
                *(s32*)(hopper + 0x238) = (s32)(lbl_8053D354 * game->rnd.get()) + 4;
            }
            *(s32*)(hopper + 0x230) = 0;
        }
        break;
    }
}
extern const f32 lbl_8053D35C;
extern const f32 lbl_8053D360;
extern const f32 lbl_8053D364;
extern const f32 lbl_8053D368;
extern const f32 lbl_8053D36C;
extern const f32 lbl_8053D370;

// Set size-dependent bounds and either wait or jump away from the nearest player.
extern "C" void TKTA_Init(char* hopper) {
    *(s32*)(hopper + 0x240) = 0;
    *(s32*)(hopper + 0x244) = 0;
    *(s32*)(hopper + 0x248) = 0;
    *(s32*)(hopper + 0x234) = 0;
    *(s32*)(hopper + 0x238) = 0;
    *(s32*)(hopper + 0x23c) = 0;
    *(u32*)(hopper + 0x90) &= 7;
    if (!(*(u32*)(hopper + 0x90) & 1)) {
        *(f32*)(hopper + 0x60) = lbl_8053D35C;
        *(f32*)(hopper + 0x64) = lbl_8053D35C;
        *(f32*)(hopper + 0x68) = lbl_8053D33C;
        *(f32*)(hopper + 0x6c) = lbl_8053D33C;
        *(f32*)(hopper + 0x80) = lbl_8053D360;
        *(f32*)(hopper + 0x84) = lbl_8053D360;
        *(f32*)(hopper + 0x88) = lbl_8053D354;
        *(f32*)(hopper + 0x8c) = lbl_8053D354;
        *(s32*)(hopper + 0x108) = 4;
    } else {
        *(f32*)(hopper + 0x54) = lbl_8053D364;
        *(f32*)(hopper + 0x58) = lbl_8053D364;
        *(f32*)(hopper + 0x5c) = lbl_8053D364;
        *(f32*)(hopper + 0x60) = lbl_8053D360;
        *(f32*)(hopper + 0x64) = lbl_8053D360;
        *(f32*)(hopper + 0x68) = lbl_8053D354;
        *(f32*)(hopper + 0x6c) = lbl_8053D354;
        *(f32*)(hopper + 0x80) = lbl_8053D368;
        *(f32*)(hopper + 0x84) = lbl_8053D368;
        *(f32*)(hopper + 0x88) = lbl_8053D36C;
        *(f32*)(hopper + 0x8c) = lbl_8053D36C;
        *(s32*)(hopper + 0x108) = 8;
    }
    *(f32*)(hopper + 0x258) = lbl_8053D330;
    *(f32*)(hopper + 0x25c) = lbl_8053D330;
    *(f32*)(hopper + 0x260) = lbl_8053D330;
    *(f32*)(hopper + 0x3c) = lbl_8053D330;
    *(f32*)(hopper + 0x40) = lbl_8053D330;
    *(f32*)(hopper + 0x44) = lbl_8053D330;
    *(u16*)(hopper + 0x254) = 0xffffu;
    if (*(u32*)(hopper + 0x90) == 4 ||
        *(u32*)(hopper + 0x90) == 5) {
        u16 heading;
        s32 playerIndex;
        heading = (s32)(lbl_8053D348 * gGameContext->rnd.get());
        Actor_FindNearestPlayer(hopper, *(u32*)(hopper + 0x198), &heading, &playerIndex, 0, 0, 0, 0);
        if (playerIndex >= 0) {
            heading += 0x8000;
        }
        *(f32*)(hopper + 0x258) = lbl_8053D34C * JMath::sincosTable_.sinShort(heading);
        *(f32*)(hopper + 0x25c) = lbl_8053D34C * JMath::sincosTable_.cosShort(heading);
        *(f32*)(hopper + 0x44) = lbl_8053D33C;
        *(s32*)(hopper + 0x238) = 0;
        *(u32*)(hopper + 0x90) &= 1;
        *(u32*)(hopper + 0xb0) = 0;
        *(s32*)(hopper + 0x250) = 2;
        *(s32*)(hopper + 0x230) = 1;
    } else {
        TktaGame* game = gGameContext;
        *(s32*)(hopper + 0x238) = (s32)(lbl_8053D370 * game->rnd.get()) + 20;
        *(s32*)(hopper + 0x250) = 0;
        *(u32*)(hopper + 0xb0) = 0x11101;
        *(s32*)(hopper + 0x230) = 0;
    }
}

// Construct the nine shared JAS memory pools and register their destructors.
#include "JSystem/JAudio/JASFakeMatchFSA.h"
