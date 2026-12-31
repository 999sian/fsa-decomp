// Game TU 801E6D48-801E7BF4 (IPOT). Function bodies adapted from EverydaySimpleDev/FSA-Decomp (CC0).
// Only functions that re-verify byte-exact are included; the rest remain asm.
#include "Game/RegionalOffsets.h"
#include "types.h"
#include "JSystem/JGeometry/Vec.h"

extern "C" void __construct_array(void* ptr, void* ctor, void* dtor, u32 size, u32 n);
extern "C" void* fn_80210AB4(void* this_);
extern void* lbl_804A5418[];
extern "C" void __dt__5ActorFv(void* this_, int flag);
extern "C" void __dl__FPv(void* this_);
extern void* lbl_804A61C8[];
extern void* lbl_804A4808[];
extern void* lbl_8049CC34[];
extern "C" void Actor_DrawBakudanOrAtari(void* this_, s32 flag18, s32 zero1, s32 zero2, s32 extra);
extern "C" void fn_801CDD58(void* this_);
extern "C" void* fn_801E9AFC();
extern "C" s32 fn_801EA6D8(void* entryPtr, u32 variant, s32 id);

extern "C" void* fn_801E6D48(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        char* p = (char*)this_;
        *(void**)p = lbl_804A5418;
        if (this_ != 0) {
            *(void**)p = lbl_804A61C8;
            if (this_ != 0) {
                *(void**)p = lbl_804A4808;
                if (p + 0x270 != 0) {
                    if (p + 0x294 != 0) {
                        *(void**)(p + 0x294) = lbl_8049CC34;
                    }
                }
                __dt__5ActorFv(this_, 0);
            }
        }
        if (freeFlag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

struct Vec2f {
    f32 x, y;
    Vec2f(f32 x_, f32 y_) { x = x_; y = y_; }
};

extern "C" f32 fn_80210B34(void* p);
extern "C" f32 fn_80210AF8(void* p);
extern "C" void fn_801EA108(void* mgr, f32* pos, s32 a, f32 r);
extern "C" u8 fn_80210A6C(void* this_);
// IPOT (pot) states, at +0x248.
enum IpotState {
    IPOT_STATE_IDLE = 0,
    IPOT_STATE_BROKEN = 1,
    IPOT_STATE_BURNING = 2,
};

// IPOT flags, at +0x230.
#define IPOT_FLAG_HAS_RUPEES 0x2000
#define IPOT_FLAG_BOMB 0x4000
#define IPOT_FLAG_INACTIVE 0x8000
#define IPOT_FLAG_BURNED_OUT 0x10000

extern "C" void Ipot_SetState(char* p, s32 type);
extern "C" void* GetAreaManager(void);
extern "C" void setRoomSwitch(void* cfg, s32 id, s32 a, s32 b);
extern "C" void detach__5ActorFv(void* this_);

extern "C" void Ipot_DrawTexturedQuad(char* p) {
    if (*(u32*)(p + 0x230) & 0x8000) {
        return;
    }
    static f32 radius = 128.0f;
    switch (*(s32*)(p + 0x248)) {
    case 0:
    case 2: {
        f32 dx = fn_80210B34(*(void**)(p + 0x98));
        f32 dz = fn_80210AF8(*(void**)(p + 0x98));
        Vec2f pos(*(f32*)(p + 0xc) + dx, *(f32*)(p + 0x10) + dz);
        fn_801EA108(fn_801E9AFC(), &pos.x, *(s16*)(p + 0x2b0), radius);
        break;
    }
    }
}

extern "C" void fn_801E6EAC(char* p) {
    if (*(u32*)(p + 0x230) & 0x8000) {
        s32 id = *(s32*)(p + 0x2b4);
        if (id != 0) {
            setRoomSwitch(GetAreaManager(), id, 1, 0xff);
        }
        detach__5ActorFv(p);
    } else if (*(s32*)(p + 0x248) != 1) {
        Ipot_SetState(p, 1);
    }
}

extern "C" void fn_801E6F28(void* this_) {
    u32 flags = *(u32*)((char*)this_ + 0x230);
    if (flags & 0x8000) {
        return;
    }
    s32 extra = 0;
    if (*(s32*)((char*)this_ + 0x248) == 2) {
        extra = (s32)*(f32*)((char*)this_ + 0x2a8);
    }
    Actor_DrawBakudanOrAtari(this_, (flags >> 13) & 1, 0, 0, extra);
}

extern "C" void fn_801E6F80(void* this_) {
    s32 flags = *(s32*)((char*)this_ + 0x230);
    if (!(flags & 0x8000)) {
        fn_801CDD58(this_);
    }
}

extern "C" void Fsob_GetBoundsOffset(s32 a, f32* out);
extern "C" s32 Actor_FindTouchingFire(void* this_);
extern "C" void* GetActorPool();
extern "C" s32 fn_801F82CC(void* mgr, void* actor, u8 a, f32 r);
extern "C" char* ActorPool_GetByHandle(void* mgr, s32 id);
extern "C" s32 fn_802BA9F8(char* actor, u32 id);
extern "C" void SpawnHitEffect117And118(s32 a, void* pos, s32 b, s32 c);
extern "C" u8 Cooldown_TryStartForActor(void* p, s32 id);
extern "C" void Actor_PlaySound(void* this_, s32 id, s32 a);

// Reacts to the actors touching the pot. An idle pot whose +0x2ac is -1 breaks when a 'FIRE', 'BLZE' or
// 'BMTY' actor touches a small box beside it, placed by the index at +0x98 and the angle at +0x2b0. Then
// the actor overlapping the pot's own box is flagged at +0x164: fire of kind 1 sets an idle pot burning, a
// 'SWBM' gets hit particles, and any other fire makes a sound, limited by the cooldown table at +0x1dc.
extern "C" s32 Ipot_CheckCollisions(char* pot) {
    s32 otherHandle;
    s32 fireHandle = -1;
    if (*(s32*)(pot + 0x248) == IPOT_STATE_IDLE && *(s32*)(pot + 0x2ac) == -1) {
        f32 left = *(f32*)(pot + 0x60);
        f32 top = *(f32*)(pot + 0x64);
        f32 right = *(f32*)(pot + 0x68);
        f32 bottom = *(f32*)(pot + 0x6c);
        f32 centerX = fn_80210B34(*(void**)(pot + 0x98));
        f32 centerY = fn_80210AF8(*(void**)(pot + 0x98));
        f32 radius = 6.0f;
        *(f32*)(pot + 0x60) = centerX - radius;
        *(f32*)(pot + 0x64) = centerY - radius;
        *(f32*)(pot + 0x68) = centerX + radius;
        *(f32*)(pot + 0x6c) = centerY + radius;
        f32 offset[2];
        Fsob_GetBoundsOffset(*(s16*)(pot + 0x2b0), offset);
        *(f32*)(pot + 0x60) += offset[0];
        *(f32*)(pot + 0x64) += offset[1];
        *(f32*)(pot + 0x68) += offset[0];
        *(f32*)(pot + 0x6c) += offset[1];
        fireHandle = Actor_FindTouchingFire(pot);
        if (fireHandle >= 0) {
            Ipot_SetState(pot, IPOT_STATE_BROKEN);
        }
        *(f32*)(pot + 0x60) = left;
        *(f32*)(pot + 0x64) = top;
        *(f32*)(pot + 0x68) = right;
        *(f32*)(pot + 0x6c) = bottom;
    }
    // Skip the test when the pot's box is empty.
    if (*(f32*)(pot + 0x68) - *(f32*)(pot + 0x60) > 0.0f && *(f32*)(pot + 0x6c) - *(f32*)(pot + 0x64) > 0.0f) {
        otherHandle = fn_801F82CC(GetActorPool(), pot, *(u8*)(pot + 0x195), 32.0f);
        if (otherHandle >= 0 && otherHandle != *(s32*)(pot + 0x198) && otherHandle != fireHandle) {
            char* other = ActorPool_GetByHandle(GetActorPool(), otherHandle);
            if (other != 0) {
                if (*(u32*)(other + 0x1a0) == 'FIRE' && fn_802BA9F8(other, *(u32*)(other + 0x1a0)) == 1) {
                    if (*(s32*)(pot + 0x248) == IPOT_STATE_IDLE) {
                        Ipot_SetState(pot, IPOT_STATE_BURNING);
                    }
                } else if (*(u32*)(other + 0x1a0) == 'SWBM') {
                    SpawnHitEffect117And118(*(s32*)(pot + 0x4), other + 0xc, 0, 0);
                } else if (Cooldown_TryStartForActor(pot + 0x1dc, *(s32*)(other + 0x198))) {
                    switch (*(u32*)(other + 0x1a0)) {
                    case 'FIRE':
                        Actor_PlaySound(pot, 0x3002e, 0);
                        break;
                    }
                }
                other[0x164] = 1;
            }
        }
    }
    return 0;
}

#include "JSystem/JMath/JMath.h"
struct IpotGame { u8 pad[GAME_RNG_SEED]; JMARandFast rnd; };
extern IpotGame* gGameContext;



struct RupyDrop {
    u32 param;
    s32 count;
};
extern const RupyDrop lbl_80469C40[4];

extern "C" void fn_80210A30(void* this_, void* box);
extern "C" void Actor_HitOverlappingPlayers(void* this_, s32 a, s32 b, s32 c);
extern "C" void Actor_GetHitBoxCenter(void* this_, JGeometry::TVec2<f32>* out);
extern "C" u16 fn_80226998(JGeometry::TVec2<f32>* pos, s32 room);
extern "C" u8 fn_801EE3C0(u16 tile);
extern "C" s32 Actor_CreateByID(void* mgr, u32 id, s32 owner, void* pos, u32 param, s32 a, s32 b);
extern "C" s32 Actor_Spawn(void* mgr, u32 id, s32 owner, void* pos, u32 param);
extern "C" void AreaManager_ShakeRoom(void* cfg, s32 id, s32 a, f32 x, f32 y);
extern "C" void fn_80134DE4(void* game, s32 a, s32 b);
extern "C" u32 SpawnParticleEffect(u32 id, void* pos, s32 type, s32 p4, u32 p5, u32 p6, u32 p7, u32 p8, f32 f);

// Next number of the game's generator, as the bits of a float in [1, 2).
static inline u32 ipotRandomBits() {
    IpotGame* game = gGameContext;
    u32 seed = *(u32*)&game->rnd * 0x19660d + 0x3c6ef35f;
    *(u32*)&game->rnd = seed;
    return (*(u32*)&game->rnd >> 9) | 0x3f800000;
}
// Throws a rupee up in a random direction.
static inline void ipotScatterRupee(char* rupy) {
    f32 z;
    f32 random;
    f32 two;
    f32 scale;
    f32 one;
    union { f32 f; u32 bits; } rx, ry, rz;
    JGeometry::TVec3<f32> vel;
    one = 1.0f;
    two = 2.0f;
    scale = 0.6f;
    z = 6.0f;
    rz.bits = ipotRandomBits();
    ry.bits = ipotRandomBits();
    rx.bits = ipotRandomBits();
    random = rz.f;
    random = random - one;
    vel.set(scale * (two * (rx.f - one) - one),
            scale * (two * (ry.f - one) - one),
            z + z * random);
    *(JGeometry::TVec3<f32>*)(rupy + 0x3c) = vel;
}
// Spawns the rupees of the drop table.
static inline void ipotDropRupees(char* p) {
    s32 j;
    s32 i;
    s32 n;
    for (i = 0; i < 4; i++) {
        n = lbl_80469C40[i].count;
        for (j = 0; j < n; j++) {
            s32 idx = Actor_Spawn(GetActorPool(), 'RUPY', *(s32*)(p + 0x4), p + 0xc, lbl_80469C40[i].param);
            if (idx >= 0) {
                char* rupy = ActorPool_GetByHandle(GetActorPool(), idx);
                if (rupy != 0) ipotScatterRupee(rupy);
            }
        }
    }
}
// Sets the 3x3 tiles around the pot on fire.
static inline void ipotBurn(char* p) {
    JGeometry::TVec2<f32> center;
    JGeometry::TVec2<f32> pos;
    s32 j;
    s32 i;
    Actor_GetHitBoxCenter(p, &center);
    pos.y = center.y - 16.0f;
    for (i = 0; i < 3; i++) {
        pos.x = center.x - 16.0f;
        for (j = 0; j < 3; j++) {
            if (fn_801EE3C0(fn_80226998(&pos, *(s32*)(p + 0x4)))) {
                JGeometry::TVec3<f32> spawn;
                spawn.x = pos.x;
                spawn.y = pos.y;
                spawn.z = 0.0f;
                Actor_CreateByID(GetActorPool(), 'BLZE', *(s32*)(p + 0x4), &spawn, 0xf, -1, -1);
            }
            pos.x += 16.0f;
        }
        pos.y += 16.0f;
    }
}

// Switches the pot to a new state. Breaking it (IPOT_STATE_BROKEN) either hands it over to an
// 'IBBM' actor or shatters it: sets the tiles around it on fire, shakes the screen, spawns the
// shard particles, drops its rupees and removes it.
extern "C" void Ipot_SetState(char* pot, s32 state) {
    switch (state) {
    case IPOT_STATE_BROKEN:
        if ((*(u32*)(pot + 0x230) & IPOT_FLAG_BOMB) && !(*(u32*)(pot + 0x230) & IPOT_FLAG_BURNED_OUT)) {
            Actor_CreateByID(GetActorPool(), 'IBBM', *(s32*)(pot + 0x4), pot + 0xc, *(u32*)(pot + 0x90),
                             *(s32*)(pot + 0x16c), -1);
            pot[0x11c] = 0;
            break;
        }
        {
            // Grow the hit box by half while burning the surroundings, then restore it.
            f32 left = *(f32*)(pot + 0x60);
            f32 top = *(f32*)(pot + 0x64);
            f32 right = *(f32*)(pot + 0x68);
            f32 bottom = *(f32*)(pot + 0x6c);
            fn_80210A30(pot, pot + 0x60);
            *(f32*)(pot + 0x60) *= 1.5f;
            *(f32*)(pot + 0x64) *= 1.5f;
            *(f32*)(pot + 0x68) *= 1.5f;
            *(f32*)(pot + 0x6c) *= 1.5f;
            Actor_HitOverlappingPlayers(pot, 4, -1, 0x16);
            ipotBurn(pot);
            *(f32*)(pot + 0x60) = left;
            *(f32*)(pot + 0x64) = top;
            *(f32*)(pot + 0x68) = right;
            *(f32*)(pot + 0x6c) = bottom;
        }
        AreaManager_ShakeRoom(GetAreaManager(), *(s32*)(pot + 0x4), 0, 8.0f, 0.0f);
        fn_80134DE4(gGameContext, 2, 0);
        SpawnParticleEffect(*(s32*)(pot + 0x4), pot + 0xc, 0x59, 0, 0, 0, 0, 1, 2.0f);
        SpawnParticleEffect(*(s32*)(pot + 0x4), pot + 0xc, 0x5a, 0, 0, 0, 0, 1, 2.0f);
        SpawnParticleEffect(*(s32*)(pot + 0x4), pot + 0xc, 0x5b, 0, 0, 0, 0, 1, 2.0f);
        SpawnParticleEffect(*(s32*)(pot + 0x4), pot + 0xc, 0x5c, 0, 0, 0, 0, 1, 1.0f);
        if (*(u32*)(pot + 0x230) & IPOT_FLAG_HAS_RUPEES) {
            SpawnParticleEffect(*(s32*)(pot + 0x4), pot + 0xc, 0x262, 0, 0, 0, 0, 1, 1.0f);
            ipotDropRupees(pot);
        } else {
            SpawnParticleEffect(*(s32*)(pot + 0x4), pot + 0xc, 0x261, 0, 0, 0, 0, 1, 1.0f);
        }
        {
            s32 eventId = *(s32*)(pot + 0x2b4);
            if (eventId != 0) {
                setRoomSwitch(GetAreaManager(), eventId, 1, 0xff);
            }
        }
        Actor_PlaySound(pot, 0x30001, 0);
        detach__5ActorFv(pot);
        break;
    case IPOT_STATE_BURNING:
        break;
    }
    *(s32*)(pot + 0x24c) = 0;
    *(s32*)(pot + 0x248) = state;
}
extern "C" void fn_801E722C(char* p) {
    switch (*(s32*)(p + 0x248)) {
    case 1:
        break;
    case 2:
        if (fn_80210A6C(p)) {
            *(u32*)(p + 0x230) |= 0x10000;
            Ipot_SetState(p, 1);
        }
        break;
    }
}

extern "C" void fn_801E773C(void* this_) {
    u32 variant = *(u32*)((char*)this_ + 0x90) >> 24;
    s32 id = *(s32*)((char*)this_ + 0x198);
    void* self = fn_801E9AFC();
    s32 slot = *(unsigned char*)((char*)self + 0xf0);
    void* entryPtr = (char*)self + slot * 0x78;
    *(s32*)((char*)this_ + 0x2ac) = fn_801EA6D8(entryPtr, variant, id);
}

extern "C" void ItemBase_Init(void* this_);
extern "C" void fn_80210990(void* this_, s32 type, void* box);
extern "C" s16 DirectionToAngle(s32 type);

#pragma opt_common_subs reset
extern "C" void fn_801E77A0(void* this_) {
    char* p = (char*)this_;
    ItemBase_Init(p);
    *(u32*)(p + 0x98) = *(u32*)(p + 0x90) & 3;
    *(u32*)(p + 0x2b4) = (*(u32*)(p + 0x90) >> 2) & 0x1f;
    if ((*(u32*)(p + 0x90) >> 21) & 1) {
        *(u32*)(p + 0x230) |= 0x8000;
    } else if ((*(u32*)(p + 0x90) >> 23) & 1) {
        *(u32*)(p + 0x230) |= 0x2000;
    } else if ((*(u32*)(p + 0x90) >> 22) & 1) {
        *(u32*)(p + 0x230) |= 0x4000;
    }
    f32 one = 1.0f;
    f32 neg = -1.0f;
    *(f32*)(p + 0x80) = one;
    *(f32*)(p + 0x84) = one;
    *(f32*)(p + 0x88) = neg;
    *(f32*)(p + 0x8c) = neg;
    if (*(u32*)(p + 0x230) & 0x8000) {
        *(f32*)(p + 0x60) = one;
        *(f32*)(p + 0x64) = one;
        *(f32*)(p + 0x68) = neg;
        *(f32*)(p + 0x6c) = neg;
        *(f32*)(p + 0x70) = *(f32*)(p + 0x60);
        *(f32*)(p + 0x74) = *(f32*)(p + 0x64);
        *(f32*)(p + 0x78) = *(f32*)(p + 0x68);
        *(f32*)(p + 0x7c) = *(f32*)(p + 0x6c);
        *(u32*)(p + 0xb0) = 0;
    } else {
        fn_80210990(p, *(s32*)(p + 0x98), p + 0x60);
        *(u32*)(p + 0xb0) = 0x40004;
    }
    *(u32*)(p + 0x230) |= 0x380;
    *(s32*)(p + 0x108) = 1000;
    *(s32*)(p + 0x244) = *(s32*)(p + 0x108);
    *(u16*)(p + 0x2b0) = DirectionToAngle(*(s32*)(p + 0x98));
    *(s32*)(p + 0x248) = 0;
    *(s32*)(p + 0x24c) = 0;
    *(s32*)(p + 0x250) = -1;
    *(f32*)(p + 0x254) = 0.0f;
    *(f32*)(p + 0x258) = 0.0f;
}
extern "C" void* fn_801E78F0(void* this_) {
    fn_80210AB4(this_);
    *(void**)this_ = lbl_804A5418;
    *(s32*)((char*)this_ + 0x2ac) = -1;
    *(s16*)((char*)this_ + 0x2b0) = 0;
    *(s32*)((char*)this_ + 0x2b4) = 0;
    return this_;
}

extern "C" void* fn_801E7940(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        char* p = (char*)this_;
        *(void**)p = lbl_804A61C8;
        if (this_ != 0) {
            *(void**)p = lbl_804A4808;
            if (p + 0x270 != 0) {
                if (p + 0x294 != 0) {
                    *(void**)(p + 0x294) = lbl_8049CC34;
                }
            }
            __dt__5ActorFv(this_, 0);
        }
        if (freeFlag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

// Initialize the nine shared JAS memory pools and register their destructors.
#include "JSystem/JAudio/JASFakeMatchFSA.h"
