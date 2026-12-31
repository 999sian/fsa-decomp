// Game TU 801B27DC-801B3F60 (unnamed). Function bodies adapted from EverydaySimpleDev/FSA-Decomp (CC0).
// Only functions that re-verify byte-exact are included; the rest remain asm.
#include "types.h"
#include "Game/RegionalOffsets.h"

extern "C" u16 getMapCellType(void* pos, s32 room);
extern "C" u16 getMapTileId(void* pos, s32 room);
extern "C" u8* GetAreaManager(void);

#pragma opt_propagation off
extern "C" u8 fn_801B27DC(void* this_, u32 room, void* pos) {
    s32 kind = getMapCellType(pos, room);
    s32 attr = getMapTileId(pos, room);
    if ((u32)(attr - 0x230) <= 1 || attr == 0x234) {
        return 0;
    }
    if (kind != 0 && kind != 4 && kind != 5 && kind != 6 && kind != 7 && kind != 2 && kind != 3 && kind != 0x50 && kind != 0xE && kind != 0xC && kind != 0x27 && kind != 0x28 && kind != 0x29 && kind != 0x2A && kind != 0x2B && kind != 0x2C && kind != 0x2D && kind != 0x2E && kind != 0x2F && kind != 0x20 && kind != 0xD && kind != 0x39 && kind != 0x3A && kind != 0x3B && kind != 0x4C && kind != 0x4D && kind != 0x4E && kind != 0x4F && kind != 0x24) {
        if (kind == 0x25) {
            return GetAreaManager()[0x171] == 0;
        }
        if (kind == 0x26) {
            return GetAreaManager()[0x171] == 1;
        }
        if (kind != 0x22 || GetAreaManager()[0x170] == 1) {
            return 1;
        }
    }
    return 0;
}
#pragma opt_propagation reset
extern "C" void Actor_DrawSprite(void* this_, const char* name, s32 idx, s32 a, s32 b, f32 x, f32 y);
extern const char lbl_804690E0[];

extern "C" void fn_801B2998(u8* this_) {
    s32 f = *(s32*)(this_ + 0x308);
    if (f == 0 || (f & 2)) {
        Actor_DrawSprite(this_, lbl_804690E0, *(s32*)(this_ + 0x320) + 0x9B, 0, 7, 1.0f, 1.0f);
    }
}

#include "std/math.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JMath/JMath.h"

s32 sLimtDir[4] = {0, 2, 1, 3};
s32 sLimtAnim[5] = {0x20, 0x21, 0x22, 0x23, 0x24};
s32 sLimtTime[5] = {3, 5, 6, 7, 0x1e};
extern u8 lbl_8053ABE8;
extern s32 lbl_8053ABEC;
extern u8 lbl_8053ABF0;
extern u8* gGameContext;
extern void* gSoundMgr;
extern "C" {
void* GetActorPool(void);
u8* ActorPool_GetByHandle(void* mgr, s32 id);
void fn_8022ADE4(void);
void AreaManager_ShakeRoom(u8*, s32, s32, f32, f32);
void fn_802D79A4(u8*, s32, f32, f32, f32);
u8 Player_IsEnabled(s32);
void RailRing_CalcVelocity(void*, void*, void*, s32*, void*, s32, f32);
void fn_801F3D94(void*, s32);
void ApproachClamped(void*, f32, f32, f32);
void Actor_FindNearestPlayer(void*, s32, s32, s32*, f32*, s32, s32, s32);
void Actor_ResolveTerrainCollision(void*, void*, s32);
s32 fn_801F2718(void*, u32);
void Actor_PlaySound(void*, s32, s32);
void* SpawnParticleEffect(void* a, void* pos, s32 kind, s32 b, s32 c, s32 d, void* e, s32 f, f32 scale);
u8 fn_800FE3EC(void*, s32, void*, s32);
s32 GetPlayerRoom(s32);
s32 ResolveLinkedPlayerIndex(s32);
u8 Players_GetField_0x454(s32);
u8 Player_IsGrabbed(s32);
u8 fn_80236B50(s32);
u8 Players_GetResolvedField_0xce8(s32);
Vec* GetPlayerPosition(s32);
s32 Game_CountActivePlayers(void*);
void Sound_StartBgm(void*, s32, s32, s32);
void fn_8022ADCC(void);
u8 fn_802DCD0C(u8*);
}
struct LimtActorPool {
    u8 m000[8];
    /* 0x0008 */ u8* mActors[0x400];
    /* 0x1008 */ s32 mCount;

    u8* get(int i) { return mActors[i]; }
    s32 getCount() { return mCount; }
};
// A room rectangle: left, top, right, bottom.
struct LimtBox {
    f32 edge[4];
};
// The visible area of a room: 0..7 on the TV, 8 and up on a GBA.
static inline LimtBox* limtRoomBox(s32 room) {
    u8* mgr = GetAreaManager();
    return (LimtBox*)(room < 8 ? mgr + 0xcc : mgr + 0xdc);
}
static inline u8* limtActor(s32 id) {
    return ActorPool_GetByHandle(GetActorPool(), id);
}
static inline s32 limtRoom(u8* p) {
    return *(s32*)(p + 0x4);
}
static inline s32 limtHandle(u8* p) {
    return *(s32*)(p + 0x310);
}
static inline f32 limtLength(f32 x, f32 y) {
    return std::sqrtf(x * x + y * y);
}
static inline s32 limtRandomInt(f32 range) {
    return range * ((JMath::TRandom_fast_*)(gGameContext + 0xb4))->get_ufloat_1();
}
static f32 limtRandomAuto() {
    return ((JMath::TRandom_fast_*)(gGameContext + 0xb4))->get_ufloat_1();
}
static inline f32 limtBitsToFloat(const u32& bits) {
    return *(const f32*)&bits;
}
static inline f32 limtRandomRef() {
    return limtBitsToFloat((((JMath::TRandom_fast_*)(gGameContext + 0xb4))->get() >> 9) | 0x3f800000) - 1.0f;
}
static inline bool limtIsNan(const f32& x) {
    return (*(const u32*)&x & 0x7f800000) == 0x7f800000 && (*(const u32*)&x & 0x7fffff) != 0;
}
static f32 limtSqrtAuto(f32 x) {
    return std::sqrtf(x);
}
static inline f32 limtPlayerDistance(u8* p, s32 i) {
    f32 dx = GetPlayerPosition(i)->x - *(f32*)(p + 0xc);
    f32 dy = GetPlayerPosition(i)->y - *(f32*)(p + 0x10);
    return std::sqrtf(dx * dx + dy * dy);
}
static inline f32 limtSqrt(f32 x) {
    if (x > 0.0f) {
        double xd = (double)x;
        double guess = __frsqrte(xd);
        guess = 0.5 * guess * (3.0 - guess * guess * xd);
        guess = 0.5 * guess * (3.0 - guess * guess * xd);
        guess = 0.5 * guess * (3.0 - guess * guess * xd);
        x = (f32)(xd * guess);
    } else if (x < 0.0) {
        x = NAN;
    } else if (isnan(x)) {
        x = NAN;
    }
    return x;
}
static inline f32 limtRandom() {
    return ((JMath::TRandom_fast_*)(gGameContext + GAME_RNG_SEED))->get_ufloat_1();
}
// A random wait of 20 to 39 frames.
static inline s32 limtRandomWait() {
    return (s32)(20.0f * limtRandom()) + 0x14;
}

extern "C" void fn_801B29EC(u8* p) {
    JGeometry::TVec3<f32> q;
    LimtBox box;
    JGeometry::TVec3<f32> vel;
    JGeometry::TVec3<f32> v2;
    JGeometry::TVec3<f32> pos;
    JGeometry::TVec3<f32> pos2;
    JGeometry::TVec3<f32> tmp;
    s32 hit;
    f32 hitf;
    s32 rm;
    s16 angle;
    s32 i;
    box = *limtRoomBox(*(s32*)(p + 0x4));
    vel.x = 0.0f;
    vel.y = 0.0f;
    vel.z = 0.0f;
    rm = *(s32*)(p + 0x4);
    u8* mg = GetAreaManager();
    AreaManager_ShakeRoom(mg, *(s32*)(p + 0x4), 0, 1.0f, 0.0f);
    for (i = 0; i < 4; i++) {
        if (Player_IsEnabled(i)) {
            u8* mg2 = GetAreaManager();
            fn_802D79A4(mg2, i, 2.0f, 1.0f, 1.0f);
        }
    }
    if (*(s32*)(p + 0x2f8) != 0) {
        pos = *(JGeometry::TVec3<f32>*)(p + 0xc);
        RailRing_CalcVelocity(p + 0x230, &pos, &vel, &rm, &angle, 0x200, 20.0f);
    }
    fn_801F3D94(p, 1);
    ApproachClamped(p + 0x3c, *(f32*)(p + 0x334), 0.3f, 1.0f);
    ApproachClamped(p + 0x40, *(f32*)(p + 0x338), 0.3f, 1.0f);
    *(JGeometry::TVec3<f32>*)(p + 0xc) += *(JGeometry::TVec3<f32>*)(p + 0x3c);
    Actor_FindNearestPlayer(p, *(s32*)(p + 0x198), 0, &hit, &hitf, 0, 0, 0);
    v2.x = v2.y = v2.z = 0.0f;
    if (*(s32*)(p + 0x2f8) != 9) {
        Actor_ResolveTerrainCollision(p, &v2, 0);
    }
    *(s32*)(p + 0x108) = 10000;
    if (*(s32*)(p + 0x308) == 0 || *(s32*)(p + 0x2f8) == 7) {
        if (*(s32*)(p + 0x2f8) == 2 || *(s32*)(p + 0x2f8) == 6 || *(s32*)(p + 0x2f8) == 7) {
            if (*(s32*)(p + 0x314) == 0) {
                s32 count = ((LimtActorPool*)GetActorPool())->getCount();
                *(u8*)(p + 0x32c) = 0;
                for (i = 0; i < count; i++) {
                    u8* a = ((LimtActorPool*)GetActorPool())->get(i);
                    if (a == NULL || *(u8*)(a + 0x1a8) != 1) {
                        continue;
                    }
                    *(f32*)(p + 0x60) = -8.0f;
                    *(f32*)(p + 0x64) = -14.0f;
                    *(f32*)(p + 0x68) = 8.0f;
                    *(f32*)(p + 0x6c) = 10.0f;
                    if (*(s32*)(p + 0x308) == 0 && fn_801F2718(p, *(u32*)(a + 0x1a0)) >= 0) {
                        *(f32*)(p + 0x334) = 0.0f;
                        *(f32*)(p + 0x44) = 0.0f;
                        *(f32*)(p + 0x40) = 0.0f;
                        *(f32*)(p + 0x3c) = 0.0f;
                        *(s32*)(p + 0x2f8) = 0xb;
                        break;
                    }
                    if (*(s32*)(p + 0x2f8) != 7) {
                        if (*(u32*)(a + 0x1a0) != 'KETH') {
                            *(f32*)(p + 0x60) = -64.0f;
                            *(f32*)(p + 0x64) = -48.0f;
                            *(f32*)(p + 0x68) = 64.0f;
                            *(f32*)(p + 0x6c) = 48.0f;
                            if (fn_801F2718(p, *(u32*)(a + 0x1a0)) >= 0) {
                                *(s32*)(p + 0x304) = limtRandomWait();
                                if (*(s32*)(p + 0x2f8) != 6) {
                                    Actor_PlaySound(p, 0x400b5, 0);
                                    q.x = *(f32*)(p + 0xc);
                                    q.y = *(f32*)(p + 0x10);
                                    q.z = *(f32*)(p + 0x14);
                                    q.y -= 16.0f;
                                    SpawnParticleEffect((void*)*(s32*)(p + 0x4), &q, 0x33b, 0, 1, 0, 0, 1, 1.0f);
                                }
                                hit = *(s32*)(p + 0x98);
                                *(f32*)(p + 0x334) = 0.0f;
                                *(f32*)(p + 0x44) = 0.0f;
                                *(f32*)(p + 0x40) = 0.0f;
                                *(f32*)(p + 0x3c) = 0.0f;
                                *(u8*)(p + 0x32d) = 1;
                                *(s32*)(p + 0x2f8) = 6;
                                break;
                            }
                        }
                    } else {
                        *(f32*)(p + 0x60) = -256.0f;
                        *(f32*)(p + 0x64) = -48.0f;
                        *(f32*)(p + 0x68) = 256.0f;
                        *(f32*)(p + 0x6c) = 48.0f;
                        if (fn_801F2718(p, *(u32*)(a + 0x1a0)) >= 0) {
                            *(u8*)(p + 0x32c) = 1;
                            break;
                        }
                    }
                }
            }
            (*(s32*)(p + 0x314))++;
            *(s32*)(p + 0x314) &= 3;
        }
    }
    *(f32*)(p + 0x60) = -8.0f;
    *(f32*)(p + 0x64) = -14.0f;
    *(f32*)(p + 0x68) = 8.0f;
    *(f32*)(p + 0x6c) = 10.0f;
    if (*(s32*)(p + 0x324) >= 0) {
        *(s32*)(p + 0x328) += lbl_8053ABEC / 4;
        lbl_8053ABEC = 0;
        if (*(s32*)(p + 0x328) > 5) {
            *(s32*)(p + 0x328) = 5;
        }
        u8* a = ActorPool_GetByHandle(GetActorPool(), *(s32*)(p + 0x324));
        if (a != 0) {
            s32 v = *(s32*)(p + 0x328);
            *(s32*)(a + 0x250) = *(s32*)(p + 0x198);
            *(f32*)(a + 0x254) = -28.0f;
            *(s32*)(a + 0x24c) = v;
        }
    }
    switch (*(s32*)(p + 0x2f8)) {
    case 0:
        pos2 = *(JGeometry::TVec3<f32>*)(p + 0xc);
        if (!fn_800FE3EC(p + 0x230, *(s32*)(p + 0x330), &pos2, *(s32*)(p + 0x4))) {
            break;
        }
    case 1:
        *(s32*)(p + 0x310) = -1;
        *(u8*)(p + 0x2fc) = 0;
        *(u8*)(p + 0x32d) = 0;
        *(f32*)(p + 0x340) = *(f32*)(p + 0x10);
        *(s32*)(p + 0x31c) = 0;
        *(s32*)(p + 0x2f8) = 2;
    case 2: {
        s32 id = fn_801F2718(p, 'ZDCO');
        u8* a;
        if (id >= 0 && (a = ActorPool_GetByHandle(GetActorPool(), id)) != 0 && *(u16*)(a + 0x94) == 0) {
            *(s32*)(a + 0x25c) = 1;
            tmp = *(JGeometry::TVec3<f32>*)(p + 0xc);
            *(f32*)(a + 0x26c) = tmp.x;
            *(f32*)(a + 0x270) = tmp.y;
            *(f32*)(a + 0x274) = tmp.z;
            *(s32*)(p + 0x310) = id;
            switch (*(s32*)(a + 0x250)) {
            case 4:
                *(s32*)(p + 0x2f8) = 3;
                break;
            case 6:
                *(s32*)(p + 0x318) = 0;
                *(s32*)(p + 0x2f8) = 8;
                break;
            case 2:
                *(f32*)(p + 0x334) = 0.0f;
                *(f32*)(p + 0x44) = 0.0f;
                *(f32*)(p + 0x40) = 0.0f;
                *(f32*)(p + 0x3c) = 0.0f;
                *(s32*)(p + 0x320) = *(s32*)(p + 0x98) << 3;
                *(s32*)(p + 0x304) = 100;
                *(s32*)(p + 0x2f8) = 7;
                break;
            default:
                if (hit >= 0) {
                    *(s32*)(p + 0x98) = hit;
                    *(s32*)(p + 0x320) = *(s32*)(p + 0x98) << 3;
                    *(s32*)(p + 0x300) = 5;
                }
                *(s32*)(p + 0x2f8) = 5;
                break;
            }
            break;
        }
        if (0.0f == v2.y) {
            if (*(s32*)(p + 0x308) == 0 && *(f32*)(p + 0x340) < *(f32*)(p + 0x10) - 16.0f) {
                *(f32*)(p + 0x3c) = 0.0f;
                *(f32*)(p + 0x334) = 0.0f;
                *(u8*)(p + 0x2fc) = 1;
            }
        } else {
            *(f32*)(p + 0x340) = *(f32*)(p + 0x10);
            if (*(u8*)(p + 0x2fc) == 1) {
                *(s32*)(p + 0x2f8) = 0xb;
                break;
            }
        }
        *(f32*)(p + 0x338) = 3.0f;
        *(f32*)(p + 0x334) = vel.x;
        if (vel.x) {
            if ((f32)__fabs(*(f32*)(p + 0xc) - *(f32*)(p + 0x18)) <= 0.7f) {
                *(s32*)(p + 0x31c) = *(s32*)(p + 0x31c) + 1;
                if (*(s32*)(p + 0x31c) > 10) {
                    *(s32*)(p + 0x2f8) = 0;
                }
            } else {
                *(s32*)(p + 0x31c) = 0;
            }
        }
        *(s32*)(p + 0x98) = 1;
        if (*(f32*)(p + 0x334) > 0.0f) {
            *(s32*)(p + 0x98) = 0;
        }
        break;
    }
    case 3:
        *(f32*)(p + 0x33c) = 0.0f;
        *(f32*)(p + 0x338) = 0.0f;
        *(f32*)(p + 0x334) = 0.0f;
        *(f32*)(p + 0x44) = 0.0f;
        *(f32*)(p + 0x40) = 0.0f;
        *(f32*)(p + 0x3c) = 0.0f;
        *(s32*)(p + 0x304) = 0;
        *(s32*)(p + 0x2f8) = 4;
    case 4: {
        if (limtHandle(p) < 0) {
            break;
        }
        u8* a = limtActor(limtHandle(p));
        if (a != 0) {
            q.x = *(f32*)(a + 0xc);
            q.y = *(f32*)(a + 0x10);
            q.z = *(f32*)(a + 0x14);
            q.x += 8.0f;
            if ((f32)__fabs(*(f32*)(p + 0xc) - q.x) > 0.1f) {
                ApproachClamped(p + 0xc, q.x, 0.2f, 0.6f);
                *(s32*)(p + 0x98) = 0;
                if (*(f32*)(p + 0xc) > q.x) {
                    *(s32*)(p + 0x98) = 1;
                }
                *(s32*)(p + 0x304) = 0x14;
                break;
            }
            *(f32*)(p + 0xc) = q.x;
            *(s32*)(p + 0x98) = 3;
            *(f32*)(p + 0x338) = 0.5f;
            if (*(s32*)(p + 0x304) == 0 && v2.y < 0.0f) {
                *(u8*)(a + 0x11c) = 0;
                *(s32*)(p + 0x2f8) = 0;
            }
        } else {
            *(s32*)(p + 0x2f8) = 0;
        }
        break;
    }
    case 5:
        *(f32*)(p + 0x334) = 0.0f;
        *(f32*)(p + 0x44) = 0.0f;
        *(f32*)(p + 0x40) = 0.0f;
        *(f32*)(p + 0x3c) = 0.0f;
        *(u8*)(p + 0x32d) = 0;
        *(s32*)(p + 0x2f8) = 6;
    case 6: {
        if (*(u8*)(p + 0x32d) == 0 && hit >= 0) {
            *(s32*)(p + 0x98) = hit;
            *(s32*)(p + 0x320) = *(s32*)(p + 0x98) << 3;
        }
        if (0.0f == v2.y) {
            if (*(s32*)(p + 0x308) == 0 && *(f32*)(p + 0x340) < *(f32*)(p + 0x10) - 16.0f) {
                *(f32*)(p + 0x3c) = 0.0f;
                *(f32*)(p + 0x334) = 0.0f;
                *(u8*)(p + 0x2fc) = 1;
            }
        } else {
            *(f32*)(p + 0x340) = *(f32*)(p + 0x10);
            if (*(u8*)(p + 0x2fc) == 1) {
                *(s32*)(p + 0x2f8) = 0xb;
                break;
            }
        }
        *(s32*)(p + 0x300) = 5;
        if (*(u8*)(p + 0x32d) == 1) {
            if (hit >= 0 && *(s32*)(p + 0x304) == 0) {
                *(s32*)(p + 0x2f8) = 1;
            }
            break;
        }
        if (limtHandle(p) >= 0) {
            u8* a = limtActor(limtHandle(p));
            if (a == 0 || *(u16*)(a + 0x94) != 0) {
                *(s32*)(p + 0x2f8) = 1;
            }
            break;
        }
        if (hit >= 0 && hitf < 24.0f && *(s32*)(p + 0x304) == 0) {
            *(s32*)(p + 0x2f8) = 1;
        }
        break;
    }
    case 7: {
        if (*(s32*)(p + 0x304) != 0 || *(u8*)(p + 0x32c) == 1) {
            break;
        }
        if (limtHandle(p) >= 0) {
            u8* a = limtActor(limtHandle(p));
            if (a != 0) {
                *(u8*)(a + 0x11c) = 0;
            }
        }
        Sound_StartBgm(gSoundMgr, 0x1000022, 0, 0);
        *(s32*)(p + 0x310) = -1;
        *(s32*)(p + 0x2f8) = 1;
        break;
    }
    case 8: {
        *(f32*)(p + 0x33c) = 0.0f;
        *(f32*)(p + 0x338) = 0.0f;
        *(f32*)(p + 0x334) = 0.0f;
        *(f32*)(p + 0x44) = 0.0f;
        *(f32*)(p + 0x40) = 0.0f;
        *(f32*)(p + 0x3c) = 0.0f;
        if (hit >= 0) {
            *(s32*)(p + 0x98) = hit;
            *(s32*)(p + 0x320) = *(s32*)(p + 0x98) << 3;
        }
        s32 i;
        s32 cnt;
        for (i = 0, cnt = 0; i < 4; i++) {
            if (Player_IsEnabled(i)) {
                if (limtRoom(p) == GetPlayerRoom(i) && i == ResolveLinkedPlayerIndex(i) && !Players_GetField_0x454(i) && !Player_IsGrabbed(i) && !fn_80236B50(i) &&
                    !Players_GetResolvedField_0xce8(i)) {
                    f32 dx = GetPlayerPosition(i)->x - *(f32*)(p + 0xc);
                    f32 dy = GetPlayerPosition(i)->y - *(f32*)(p + 0x10);
                    if (std::sqrtf(dx * dx + dy * dy) < 128.0f) {
                        cnt++;
                    }
                }
            }
        }
        if (cnt < Game_CountActivePlayers(gGameContext)) {
            break;
        }
        if (hit < 0) {
            break;
        }
        if (hitf > 32.0f) {
            break;
        }
        *(s32*)(p + 0x2f8) = 9;
    }
    case 9: {
        if (limtHandle(p) < 0) {
            break;
        }
        u8* a = limtActor(limtHandle(p));
        if (a == 0) {
            break;
        }
        q.x = *(f32*)(a + 0xc);
        q.y = *(f32*)(a + 0x10);
        q.z = *(f32*)(a + 0x14);
        q.x += 8.0f;
        if ((f32)__fabs(*(f32*)(p + 0xc) - q.x) > 0.1f) {
            ApproachClamped(p + 0xc, q.x, 0.2f, 0.6f);
            *(s32*)(p + 0x98) = 0;
            if (*(f32*)(p + 0xc) > q.x) {
                *(s32*)(p + 0x98) = 1;
            }
            *(s32*)(p + 0x304) = 100;
            break;
        }
        *(f32*)(p + 0xc) = q.x;
        *(s32*)(p + 0x98) = 3;
        *(f32*)(p + 0x338) = 1.0f;
        if (*(s32*)(p + 0x304) != 0) {
            break;
        }
        if (!(*(f32*)(p + 0x10) > 16.0f + box.edge[3])) {
            break;
        }
        *(u8*)(a + 0x11c) = 0;
        fn_8022ADCC();
        *(f32*)(p + 0x33c) = 0.0f;
        *(f32*)(p + 0x338) = 0.0f;
        *(f32*)(p + 0x334) = 0.0f;
        *(f32*)(p + 0x44) = 0.0f;
        *(f32*)(p + 0x40) = 0.0f;
        *(f32*)(p + 0x3c) = 0.0f;
        *(s32*)(p + 0x2f8) = 0xa;
        break;
    }
    case 10:
        if (fn_802DCD0C(GetAreaManager())) {
            fn_8022ADE4();
            *(s32*)(p + 0x2f8) = 0;
        }
        break;
    case 11:
        *(f32*)(p + 0x334) = 0.0f;
        *(f32*)(p + 0x44) = 0.0f;
        *(f32*)(p + 0x40) = 0.0f;
        *(f32*)(p + 0x3c) = 0.0f;
        Actor_PlaySound(p, 0x400b6, 0);
        *(f32*)(p + 0x44) = 5.0f;
        *(s32*)(p + 0x2f8) = 0xc;
        break;
    case 12:
        if (*(f32*)(p + 0x14) > 0.0f) {
            *(f32*)(p + 0x44) -= 1.0f;
            break;
        }
        *(f32*)(p + 0x14) = 0.0f;
        *(f32*)(p + 0x44) = 0.0f;
        (*(s32*)(p + 0x328))--;
        if (*(s32*)(p + 0x328) > 0) {
            *(s32*)(p + 0x308) = 300;
            if (limtHandle(p) >= 0) {
                u8* a = limtActor(limtHandle(p));
                if (a != 0 && *(s32*)(a + 0x250) == 2) {
                    *(u8*)(p + 0x32c) = 1;
                    *(s32*)(p + 0x2f8) = 7;
                    break;
                }
            }
            if (*(u8*)(p + 0x2fc) == 1) {
                *(s32*)(p + 0x2f8) = 0;
            } else {
                *(s32*)(p + 0x2f8) = 1;
            }
        } else {
            *(s32*)(p + 0x2f8) = 0xd;
        }
        break;
    case 13:
        *(s32*)(p + 0x30c) = 0;
        *(s32*)(p + 0x310) = 0;
        *(s32*)(p + 0x314) = 0;
        *(s32*)(p + 0x318) = 0;
        *(s32*)(p + 0x31c) = 0;
        *(s32*)(p + 0x300) = 0;
        *(s32*)(p + 0x304) = 0;
        *(s32*)(p + 0x308) = 0;
        Actor_PlaySound(p, 0x400b7, 0);
        for (s32 i = 0; i < 4; i++) {
            if (*(s32*)(p + 0x98) == sLimtDir[i]) {
                *(s32*)(p + 0x30c) = i;
                *(s32*)(p + 0x300) = 8;
                *(s32*)(p + 0x2f8) = 0xe;
                break;
            }
        }
        break;
    case 14:
        if (*(s32*)(p + 0x300) == 0) {
            *(s32*)(p + 0x30c) = *(s32*)(p + 0x30c) + 1;
            *(s32*)(p + 0x30c) &= 3;
            *(s32*)(p + 0x300) = 8;
            *(s32*)(p + 0x98) = sLimtDir[*(s32*)(p + 0x30c)];
            *(s32*)(p + 0x310) = *(s32*)(p + 0x310) + 1;
            if (*(s32*)(p + 0x310) >= 12 && *(s32*)(p + 0x98) == 0) {
                *(s32*)(p + 0x2f8) = 0xf;
                break;
            }
        }
        *(s32*)(p + 0x320) = *(s32*)(p + 0x98) << 3;
        break;
    case 15:
        *(s32*)(p + 0x30c) = 0;
        *(s32*)(p + 0x300) = sLimtTime[*(s32*)(p + 0x30c)];
        *(s32*)(p + 0x320) = sLimtAnim[*(s32*)(p + 0x30c)];
        *(s32*)(p + 0x2f8) = 0x10;
    case 16:
        if (*(s32*)(p + 0x300) != 0) {
            break;
        }
        *(s32*)(p + 0x30c) = *(s32*)(p + 0x30c) + 1;
        if (*(s32*)(p + 0x30c) > 4) {
            *(s32*)(p + 0x30c) = 0;
            lbl_8053ABF0 = 1;
            *(s32*)(p + 0x2f8) = 0x11;
            break;
        }
        *(s32*)(p + 0x300) = sLimtTime[*(s32*)(p + 0x30c)];
        *(s32*)(p + 0x320) = sLimtAnim[*(s32*)(p + 0x30c)];
        break;
    case 17:
        if (lbl_8053ABE8 == 1) {
            lbl_8053ABE8 = 0;
            lbl_8053ABF0 = 0;
            *(s32*)(p + 0x2f8) = 0x12;
        }
        break;
    case 18:
        *(s32*)(p + 0x30c) = 4;
        *(s32*)(p + 0x300) = sLimtTime[*(s32*)(p + 0x30c)];
        *(s32*)(p + 0x320) = sLimtAnim[*(s32*)(p + 0x30c)];
        *(s32*)(p + 0x2f8) = 0x13;
    case 19:
        if (*(s32*)(p + 0x300) != 0) {
            break;
        }
        *(s32*)(p + 0x328) = *(s32*)(p + 0x328) + 1;
        if (*(s32*)(p + 0x328) > 5) {
            *(s32*)(p + 0x328) = 5;
        }
        *(s32*)(p + 0x30c) = *(s32*)(p + 0x30c) - 1;
        if (*(s32*)(p + 0x30c) < 0) {
            *(s32*)(p + 0x328) = 5;
            *(s32*)(p + 0x2f8) = 1;
            break;
        }
        *(s32*)(p + 0x300) = sLimtTime[*(s32*)(p + 0x30c)];
        *(s32*)(p + 0x320) = sLimtAnim[*(s32*)(p + 0x30c)];
        break;
    }
    s32 st = *(s32*)(p + 0x2f8);
    if ((st == 2 || st == 4 || st == 6 || st == 0xc || st == 9 || st == 0xa) && *(s32*)(p + 0x300) == 0) {
        *(s32*)(p + 0x320) = (*(s32*)(p + 0x98) << 3) + *(s32*)(p + 0x30c);
        *(s32*)(p + 0x300) = 5;
        *(s32*)(p + 0x30c) = *(s32*)(p + 0x30c) + 1;
        *(s32*)(p + 0x30c) &= 7;
    }
    if (*(s32*)(p + 0x300) > 0) {
        *(s32*)(p + 0x300) -= 1;
    }
    if (*(s32*)(p + 0x304) > 0) {
        *(s32*)(p + 0x304) -= 1;
    }
    if (*(s32*)(p + 0x308) > 0) {
        *(s32*)(p + 0x308) -= 1;
    }
}

extern "C" void __dt__5ActorFv(void* this_, int flag);
extern "C" void __dl__FPv(void* this_);
extern void* lbl_804A3698[];

extern u8 lbl_8053ABE8;
extern s32 lbl_8053ABEC;
extern u8 lbl_8053ABF0;
extern void* gHud;
extern "C" void* GetActorPool(void);
extern "C" u8* ActorPool_GetByHandle(void* mgr, s32 id);
extern "C" s32 Actor_CreateByID(void* mgr, u32 id, s32 owner, void* pos, u32 param, s32 a, s32 b);
extern "C" void fn_8022ADE4(void);
extern "C" void fn_8043A450(void* p, s32 a, s32 b);

extern "C" void fn_801B3B7C(u8* this_) {
    lbl_8053ABF0 = 0;
    *(f32*)(this_ + 0x80) = -4.0f;
    *(f32*)(this_ + 0x84) = -8.0f;
    *(f32*)(this_ + 0x88) = 4.0f;
    *(f32*)(this_ + 0x8C) = 8.0f;
    *(s32*)(this_ + 0x30C) = 0;
    *(s32*)(this_ + 0x310) = 0;
    *(s32*)(this_ + 0x314) = 0;
    *(s32*)(this_ + 0x318) = 0;
    *(s32*)(this_ + 0x31C) = 0;
    *(s32*)(this_ + 0x300) = 0;
    *(s32*)(this_ + 0x304) = 0;
    *(s32*)(this_ + 0x308) = 0;
    *(s32*)(this_ + 0x330) = *(u32*)(this_ + 0x90) & 7;
    *(s32*)(this_ + 0x328) = 5;
    *(s32*)(this_ + 0x324) = Actor_CreateByID(GetActorPool(), 'LIMT', *(s32*)(this_ + 4), this_ + 0xC, 0, -1, -1);
    *(u8*)(this_ + 0x11E) = 1;
    fn_8022ADE4();
    s32 id = *(s32*)(this_ + 0x324);
    if (id >= 0) {
        u8* a = ActorPool_GetByHandle(GetActorPool(), id);
        if (a != 0) {
            s32 v = *(s32*)(this_ + 0x328);
            *(s32*)(a + 0x250) = *(s32*)(this_ + 0x198);
            *(f32*)(a + 0x254) = -28.0f;
            *(s32*)(a + 0x24C) = v;
        }
    }
    fn_8043A450(gHud, 6, 3);
    *(s32*)(this_ + 0x320) = 1;
    *(f32*)(this_ + 0x33C) = 0.0f;
    *(f32*)(this_ + 0x338) = 0.0f;
    *(f32*)(this_ + 0x334) = 0.0f;
    *(f32*)(this_ + 0x44) = 0.0f;
    *(f32*)(this_ + 0x40) = 0.0f;
    *(f32*)(this_ + 0x3C) = 0.0f;
    *(f32*)(this_ + 0x340) = *(f32*)(this_ + 0x10);
    lbl_8053ABEC = 0;
    *(u8*)(this_ + 0x2FC) = 0;
    *(u8*)(this_ + 0x32D) = 0;
    *(u8*)(this_ + 0x32C) = 0;
    *(u8*)(this_ + 0x1A8) = 0;
    lbl_8053ABE8 = 0;
    *(s32*)(this_ + 0x2F8) = 0;
}

extern "C" void* fn_801B3CD0(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        *(void**)this_ = lbl_804A3698;
        lbl_8053ABE8 = 0;
        lbl_8053ABF0 = 0;
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

// Generate the startup code that initializes the nine shared JAS pools and registers their destructors.
#include "JSystem/JAudio/JASFakeMatchFSA.h"
