#include "Game/RegionalOffsets.h"
#include "types.h"
#define GAME_ACTOR_USE_SDK_VEC
#include "Game/Actor.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JMath/JMath.h"
extern "C" void* GetAreaManager(void);
extern "C" s32 Actor_CreateByID(void*, u32, u32, f32*, u32, s32, s32);
extern "C" void Actor_PlaySound(Actor*, u32, s32);
extern void* gGameContext;
extern const f32 kCrgnTen;
extern const f32 kCrgnItemModeThreshold;

// MWCC generates __sinit_CRGN_801291A0_cpp here to initialize the nine shared JAS pools and register their destructors.
#include "Game/SinitPoolChain.h"

extern "C" char lbl_8049E5B8[];
extern "C" void __dt__5ActorFv(Actor*, s32);
extern "C" s32 Crgn_Spawn(Actor*);
extern "C" void* GetActorPool(void);
extern "C" void* ActorPool_GetByHandle(void* mgr, s32 idx);
// Actor 'CRGN': respawns a container, an item or an enemy at its position once the last one is gone.
struct CRGNState {
    u8 pad00[0x90];
    u32 flags90;     // spawn parameter: bits 0-3 what to spawn (15 = random), 5-15 allowed items, 16-19 allowed kinds
    u8 pad94[0x234 - 0x94];
    u32 field234;    // what to spawn: 0 'CRTL', 2 'LSTI' item, 3 'NNJN', 15 random from list270
    s32 field238;    // respawn timer
    u8 pad23c[0x240 - 0x23c]; // handle of the spawned actor
    s32 count240;    // number of entries in list248
    s32 count244;    // number of entries in list270
    s32 list248[10]; // allowed item kinds
    s32 list270[4];  // allowed spawn kinds for field234 == 15
    u32 flags280;    // spawn parameter passed to 'CRTL'
};

// Which spawn parameter bits allow each item, the bit of flags280 it sets, and the item
static const s32 sItemParamBits[11] = {5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15};
static const s32 sItemFlagBits[11] = {18, 19, 20, 21, 22, 23, 24, 25, 26, 4, 4};
static const s32 sItemKinds[11] = {10, 3, 4, 8, 6, 5, 7, 1, 9, 2, 11};
// Which spawn parameter bits allow each actor
static const s32 sActorParamBits[4] = {16, 17, 18, 19};

extern "C" Actor* fn_801291A0(Actor* p, s16 n) {
    if (p) {
        *(void**)p = lbl_8049E5B8;
        __dt__5ActorFv(p, 0);
        if (n > 0) operator delete(p);
    }
    return p;
}

static inline f32 crgnRandomFrom(void* game, int multiplier) {
    u32* seed = (u32*)game;
    seed[GAME_RNG_SEED / 4] = seed[GAME_RNG_SEED / 4] * multiplier + 0x3c6ef35f;
    u32 bits = (seed[GAME_RNG_SEED / 4] >> 9) | 0x3f800000;
    return *(f32*)&bits - 1.0f;
}

// Spawns what this generator makes (a 'CRTL' container, a random allowed 'LSTI' item or an
// 'NNJN'; kind 15 picks one of the allowed kinds at random), keeps its handle and resets the timer.
extern "C" s32 Crgn_Spawn(Actor* self)
{
    JGeometry::TVec3<f32> pos(self->field_0C);
    CRGNState* crgn = (CRGNState*)self;
    s32 room = self->field_04;
    u8* __restrict stage = (u8*)GetAreaManager() + 0x10000;
    if (stage[room + 0x31df] == 0) {
        pos.z = kCrgnTen;
    }
    s32 kind = crgn->field234;
    if (kind == 15) {
        if (crgn->count244 <= 0) {
            kind = 1;
        } else {
            kind = crgn->list270[(s32)((f32)crgn->count244 * crgnRandomFrom(gGameContext, 0x19660d))];
        }
    }
    switch (kind) {
    case 0:
        *(s32*)((u8*)self + 0x23c) = Actor_CreateByID(GetActorPool(), 'CRTL', self->field_04, &pos.x, crgn->flags280, -1, -1);
        break;
    case 2: {
        f32 random = crgnRandomFrom(gGameContext, 0x19660d);
        s32 count = crgn->count240;
        s32 item = crgn->list248[(s32)((f32)count * random)];
        if (count == 0) {
            item = crgn->list248[(s32)(kCrgnTen * crgnRandomFrom(gGameContext, 0x19660d))];
        }
        u32 param;
        if ((crgnRandomFrom(gGameContext, 0x19660d) >= kCrgnItemModeThreshold && item != 2) || item == 11) {
            param = item | 0x800180;
        } else {
            param = item | 0x400180;
        }
        *(s32*)((u8*)self + 0x23c) = Actor_CreateByID(GetActorPool(), 'LSTI', self->field_04, &pos.x, param, -1, -1);
        Actor_PlaySound(self, 0x3004a, 0);
        break;
    }
    case 3:
        *(s32*)((u8*)self + 0x23c) = Actor_CreateByID(GetActorPool(), 'NNJN', self->field_04, &pos.x, 1, -1, -1);
        break;
    default:
        *(s32*)((u8*)self + 0x23c) = Actor_CreateByID(GetActorPool(), 'CRTL', self->field_04, &pos.x, 0, -1, -1);
        break;
    }
    *(s32*)((u8*)self + 0x238) = 0;
    return 1;
}
extern "C" void Crgn_SetState(Actor* p, s32 state) {
    switch (state) {
    case 0:
        break;
    case 1:
        *(s32*)((u8*)p + 0x23c) = -1;
        *(s32*)((u8*)p + 0x238) = 0;
        break;
    case 2:
        Crgn_Spawn(p);
        break;
    }
    *(s32*)((u8*)p + 0x230) = state;
}

#pragma dont_inline on
extern "C" void fn_80129598(Actor* p) {
    s32 id;
    s32 threshold;
    s32 type;
    void* obj;
    u8 flag;

    if (p->v13() > 0 && (u8)p->v11() == 0) {
        return;
    }
    switch (*(s32*)((u8*)p + 0x230)) {
    case 0:
        id = *(s32*)((u8*)p + 0x23c);
        if (id < 0) {
            flag = 1;
        } else {
            obj = ActorPool_GetByHandle(GetActorPool(), id);
            if (obj == 0) {
                flag = 1;
            } else {
                type = *(s32*)((u8*)obj + 0x1a0);
                switch (type) {
                default:
                    flag = 1;
                    break;
                case 0x4352544c:
                case 0x4c535449:
                case 0x4e4e4a4e:
                    flag = 0;
                    break;
                }
            }
        }
        if (flag) {
            Crgn_SetState(p, 1);
        }
        break;
    case 1:
        *(s32*)((u8*)p + 0x238) = *(s32*)((u8*)p + 0x238) + 1;
        threshold = 600;
        if (*(s32*)((u8*)p + 0x234) == 2) {
            threshold = 300;
        }
        if (*(s32*)((u8*)p + 0x238) >= threshold) {
            Crgn_SetState(p, 2);
        }
        break;
    case 2:
        Crgn_SetState(p, 0);
        break;
    }
}

extern "C" void fn_801296FC(CRGNState* p) {
    p->field234 = p->flags90 & 0xf;
    p->flags280 |= 2;
    for (int j = 0; j < 11; j++) {
        p->list248[j] = 10;
    }
    for (int i = 0; i < 11; i++) {
        if (((p->flags90 >> sItemParamBits[i]) & 1) == 1) {
            p->flags280 |= 1 << sItemFlagBits[i];
            p->list248[p->count240] = sItemKinds[i];
            p->count240++;
        }
    }
    for (int k = 0; k < 4; k++) {
        p->list270[k] = 1;
    }
    for (int m = 0; m < 4; m++) {
        if (((p->flags90 >> sActorParamBits[m]) & 1) == 1) {
            p->list270[p->count244] = m;
            p->count244++;
        }
    }
    p->field238 = 150;
}

#pragma dont_inline reset
