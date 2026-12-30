#include "Game/RegionalOffsets.h"
#include "types.h"
#define Vec SDKVec
#include "JSystem/JGeometry/Vec.h"
#undef Vec
#include "Game/Actor.h"
#include "Game/Fish.h"
#include "Game/ItemBase.h"
#include "Game/NearbyPlayerTarget.h"
extern const f32 lbl_805423A0;
extern const f32 lbl_805423A4;
extern const f32 lbl_805423A8;
extern const char sEnemyGcSobBin[];
extern "C" void Actor_DrawSprite(void*, const char*, s32, DrawRec*, s32, f32, f32);
#include <math.h>


extern "C" s16 getMapCellType(s32);
extern "C" char lbl_804AC658[];
extern "C" void __dt__5ActorFv(Actor*, s32);
extern "C" Actor* fn_8034543C(Actor* this_, s16 n) {
    if (this_ != nullptr) {
        *(void**)this_ = lbl_804AC658;
        __dt__5ActorFv(this_, 0);
        if (n > 0) {
            operator delete(this_);
        }
    }
    return this_;
}

// Draws the actor's sprite from enemy_gc_sob.bin (frame 0x283 + its sprite
// offset at 0x24C) at 200 alpha, rotated by its yaw angle (u16 at 0x252)
// through an unscaled X/Y/Z Euler rotation matrix with only Y non-zero.
extern "C" void EnemySob_DrawYawed(char* actor) {
    DrawRec rec;
    f32 mtx[3][4];
    f32 cosX; f32 yaw; f32 sinX; f32 sinY; f32 sinZ; f32 cosY; f32 sinXsinY; f32 cosZ;
    mtx[0][3] = lbl_805423A0;
    mtx[1][3] = lbl_805423A0;
    mtx[2][3] = lbl_805423A0;
    yaw = *(u16*)(actor + 0x252) / lbl_805423A4;
    sinX = sin(lbl_805423A0);
    sinY = sin(yaw);
    sinZ = sin(lbl_805423A0);
    cosX = cos(lbl_805423A0);
    cosY = cos(yaw);
    cosZ = cos(lbl_805423A0);
    rec.mMatrix = &mtx;
    rec.b21 = 1;
    rec.mLayer = -1;
    rec.mSubLayer = -1;
    ((u8*)&rec.w10)[3] = 200;
    f32 scale = lbl_805423A8;
    f32 cosXsinZ;
    f32 cosXcosZ;
    cosXcosZ = cosX * cosZ;
    sinXsinY = sinX * sinY;
    cosXsinZ = cosX * sinZ;
    f32 sinXsinZ = sinX * sinZ;
    f32 sinXcosZ = sinX * cosZ;
    mtx[0][0] = scale * (cosY * cosZ);
    mtx[1][0] = scale * (cosY * sinZ);
    mtx[2][0] = scale * -sinY;
    mtx[0][1] = scale * (sinXsinY * cosZ - cosXsinZ);
    mtx[1][1] = scale * (sinXsinY * sinZ + cosXcosZ);
    mtx[2][1] = scale * (sinX * cosY);
    mtx[0][2] = scale * (cosXcosZ * sinY + sinXsinZ);
    mtx[1][2] = scale * (cosXsinZ * sinY - sinXcosZ);
    mtx[2][2] = scale * (cosX * cosY);
    Actor_DrawSprite(actor, sEnemyGcSobBin, *(s32*)(actor + 0x24c) + 0x283, &rec, -1, scale, scale);
}

extern "C" void ApproachClamped(f32* value, f32 target, f32 rate, f32 limit);
extern "C" u8 Actor_ResolveTerrainCollision(Actor* this_, Vec* push, s32 flag);
extern "C" u8 Tile_IsBlockedAt(f32* pos, s32 room, s32 flag);
extern "C" s32 fn_80346330(u8* this_);
extern void* gGameContext;
extern const f32 lbl_805423B8;
extern const f32 lbl_805423BC;
extern const f32 lbl_805423C0;
extern const f32 lbl_805423C4;
extern const f32 lbl_805423C8;
extern const f32 lbl_805423CC;
extern const f32 lbl_805423D0;
extern const f32 lbl_805423D4;
extern const f32 lbl_805423D8;
extern const f32 lbl_805423DC;
extern const f32 lbl_805423E0;
extern const f32 lbl_805423E4;
extern const f32 lbl_805423E8;
extern const f32 lbl_805423EC;
extern const f32 lbl_805423F0;
extern const f32 lbl_805423F4;
extern const f32 lbl_805423F8;
static inline f32 tuRandUnit() {
    u8* g = (u8*)gGameContext;
    *(u32*)(g + GAME_RNG_SEED) = *(u32*)(g + GAME_RNG_SEED) * 0x19660d + 0x3c6ef35f;
    u32 bits = (*(u32*)(g + GAME_RNG_SEED) >> 9) | 0x3f800000;
    return *(f32*)&bits - lbl_805423A8;
}
static inline f32 tuRandLit() {
    u8* g = (u8*)gGameContext;
    *(u32*)(g + GAME_RNG_SEED) = *(u32*)(g + GAME_RNG_SEED) * 0x19660d + 0x3c6ef35f;
    u32 bits = (*(u32*)(g + GAME_RNG_SEED) >> 9) | 0x3f800000;
    return *(f32*)&bits - 1.0f;
}
static inline void tuSetSwimVel(u8* self, f32 speed) {
    *(f32*)(self + 0x3c) = speed * JMASinShort(*(u16*)(self + 0x250));
    *(f32*)(self + 0x40) = speed * JMACosShort(*(u16*)(self + 0x250));
}
extern "C" void fn_80345744(u8* self) {
    ApproachClamped((f32*)(self + 0x3c), *(f32*)(self + 0x254), lbl_805423B8, *(f32*)(self + 0x260));
    ApproachClamped((f32*)(self + 0x40), *(f32*)(self + 0x258), lbl_805423B8, *(f32*)(self + 0x260));
    ((JGeometry::TVec3f*)(self + 0xc))->add(*(JGeometry::TVec3f*)(self + 0x3c));
    Vec push;
    push.x = push.y = push.z = lbl_805423A0;
    u8 hit = Actor_ResolveTerrainCollision((Actor*)self, &push, 0);
    switch (*(s32*)(self + 0x230)) {
    case 0: {
        *(f32*)(self + 0x260) = lbl_805423BC;
        *(u16*)(self + 0x250) += (s32)(8192.0f - 16384.0f * tuRandLit());
        f32 speed = 0.4f * tuRandLit() + 0.4f;
        *(f32*)(self + 0x3c) = speed * JMASinShort(*(u16*)(self + 0x250));
        *(f32*)(self + 0x40) = speed * JMACosShort(*(u16*)(self + 0x250));
        *(s32*)(self + 0x238) = (s32)(lbl_805423CC * tuRandLit()) + 0x41;
        *(s32*)(self + 0x230) = 1;
    }
    case 1:
        if (hit) {
            s32 i;
            s32 angle;
            JGeometry::TVec3f* pos;
            angle = *(u16*)(self + 0x250);
            f32 zero = lbl_805423A0;
            *(f32*)(self + 0x3c) = *(f32*)(self + 0x40) = *(f32*)(self + 0x44) = zero;
            i = 0;
            angle += 0x4000;
            f32 x = *(f32*)(self + 0xc);
            f32 y = *(f32*)(self + 0x10);
            f32 z = *(f32*)(self + 0x14);
            for (; i < 15; i++) {
                *(f32*)(self + 0xc) = x;
                *(f32*)(self + 0x10) = y;
                *(f32*)(self + 0x14) = z;
                JGeometry::TVec3f d;
                d.x = zero;
                d.y = zero;
                d.x = lbl_805423D0 * JMASinShort(angle);
                d.y = lbl_805423D0 * JMACosShort(angle);
                d.z = zero;
                pos = (JGeometry::TVec3f*)(self + 0xc);
                pos->add(d);
                if (!Tile_IsBlockedAt((f32*)pos, *(s32*)(self + 0x4), 0)) {
                    break;
                }
                angle += 0x1000;
            }
            *(u16*)(self + 0x250) = angle;
            *(u16*)(self + 0x252) = *(u16*)(self + 0x250) + 0x4000;
            *(f32*)(self + 0xc) = x;
            *(f32*)(self + 0x10) = y;
            *(f32*)(self + 0x14) = z;
            f32 speed = lbl_805423C8 * tuRandUnit() + lbl_805423C8;
            *(f32*)(self + 0x3c) = speed * JMASinShort(*(u16*)(self + 0x250));
            *(f32*)(self + 0x40) = speed * JMACosShort(*(u16*)(self + 0x250));
        } else {
            *(u16*)(self + 0x252) = *(u16*)(self + 0x250) + 0x4000;
            if (fn_80346330(self)) {
                *(s32*)(self + 0x230) = 4;
            } else if (*(s32*)(self + 0x238) == 0) {
                if (tuRandUnit() < lbl_805423D4) {
                    *(s32*)(self + 0x230) = 2;
                } else if (tuRandUnit() < lbl_805423D8) {
                    *(s32*)(self + 0x230) = 0;
                }
            }
        }
        break;
    case 2:
        *(s32*)(self + 0x238) = (s32)(lbl_805423CC * tuRandUnit()) + 0x41;
        *(s32*)(self + 0x230) = 3;
    case 3:
        if (fn_80346330(self)) {
            *(s32*)(self + 0x230) = 4;
        } else if (*(s32*)(self + 0x238) == 0) {
            *(s32*)(self + 0x230) = 0;
        }
        break;
    case 4:
        if (fn_80346330(self)) {
            *(u16*)(self + 0x250) = *(u16*)(self + 0x268) + 0x8000;
            *(u16*)(self + 0x250) += (s32)(lbl_805423DC - lbl_805423C0 * tuRandUnit());
        }
        *(f32*)(self + 0x254) = lbl_805423E0 * JMASinShort(*(u16*)(self + 0x250));
        *(f32*)(self + 0x258) = lbl_805423E0 * JMACosShort(*(u16*)(self + 0x250));
        *(f32*)(self + 0x3c) = *(f32*)(self + 0x254);
        *(f32*)(self + 0x40) = *(f32*)(self + 0x258);
        *(f32*)(self + 0x44) = *(f32*)(self + 0x25c);
        *(s32*)(self + 0x234) = 0;
        *(s32*)(self + 0x238) = (s32)(lbl_805423E4 * tuRandUnit()) + 0x14;
        *(s32*)(self + 0x240) = 0;
        *(s32*)(self + 0x230) = 5;
    case 5:
        if (hit && *(s32*)(self + 0x234) == 0) {
            *(u16*)(self + 0x250) = *(u16*)(self + 0x268) + 0x8000;
            if (push.x != lbl_805423A0) {
                *(s32*)(self + 0x234) = (s32)(lbl_805423E8 * tuRandUnit()) + 8;
                if (*(s32*)(self + 0x244) == 0) {
                    *(s32*)(self + 0x240) = 1;
                    if (push.x > lbl_805423A0) {
                        if (*(u16*)(self + 0x250) >= 0x4000 && *(u16*)(self + 0x250) <= 0xc000) {
                            *(u16*)(self + 0x250) = (s32)(lbl_805423EC - lbl_805423C0 * tuRandUnit());
                        } else {
                            f32 range = lbl_805423C0;
                            *(u16*)(self + 0x250) = (s32)(range * tuRandUnit() + lbl_805423A8);
                        }
                    } else {
                        if (*(u16*)(self + 0x250) >= 0x4000 && *(u16*)(self + 0x250) <= 0xc000) {
                            *(u16*)(self + 0x250) = (s32)(lbl_805423C0 * tuRandUnit() + lbl_805423EC);
                        } else {
                            f32 range = lbl_805423C0;
                            *(u16*)(self + 0x250) = (s32)(lbl_805423A8 - range * tuRandUnit());
                        }
                    }
                } else {
                    *(u16*)(self + 0x250) = *(u16*)(self + 0x268);
                    *(s32*)(self + 0x234) = (s32)(lbl_805423E4 * tuRandUnit()) + 0x14;
                }
            } else if (push.y != lbl_805423A0) {
                *(s32*)(self + 0x234) = (s32)(lbl_805423E8 * tuRandUnit()) + 8;
                if (*(s32*)(self + 0x240) == 0) {
                    *(s32*)(self + 0x244) = 1;
                    if (push.y > lbl_805423A0) {
                        if (*(u16*)(self + 0x250) & 0x8000) {
                            *(u16*)(self + 0x250) = (s32)(lbl_805423F0 - lbl_805423DC * tuRandUnit());
                        } else {
                            *(u16*)(self + 0x250) = (s32)(lbl_805423DC * tuRandUnit() + lbl_805423DC);
                        }
                    } else {
                        if (*(u16*)(self + 0x250) & 0x8000) {
                            *(u16*)(self + 0x250) = (s32)(lbl_805423F4 - lbl_805423DC * tuRandUnit());
                        } else {
                            *(u16*)(self + 0x250) = (s32)(lbl_805423DC * tuRandUnit() + lbl_805423F8);
                        }
                    }
                } else {
                    *(u16*)(self + 0x250) = *(u16*)(self + 0x268);
                    *(s32*)(self + 0x234) = (s32)(lbl_805423E4 * tuRandUnit()) + 0x14;
                }
            }
            *(f32*)(self + 0x254) = lbl_805423E0 * JMASinShort(*(u16*)(self + 0x250));
            *(f32*)(self + 0x258) = lbl_805423E0 * JMACosShort(*(u16*)(self + 0x250));
            *(f32*)(self + 0x3c) = *(f32*)(self + 0x254);
            *(f32*)(self + 0x40) = *(f32*)(self + 0x258);
            *(f32*)(self + 0x44) = *(f32*)(self + 0x25c);
        } else {
            *(u16*)(self + 0x252) = *(u16*)(self + 0x250) + 0x4000;
            if (!hit && *(s32*)(self + 0x234) == 0) {
                *(s32*)(self + 0x240) = 0;
                *(s32*)(self + 0x244) = 0;
            }
            if (*(s32*)(self + 0x238) == 0 && *(s32*)(self + 0x234) == 0) {
                if (!fn_80346330(self)) {
                    *(f32*)(self + 0x254) = *(f32*)(self + 0x258) = *(f32*)(self + 0x25c) = lbl_805423A0;
                    *(s32*)(self + 0x230) = 0;
                } else {
                    *(s32*)(self + 0x230) = 4;
                }
            }
        }
        break;
    }
    if (*(s32*)(self + 0x234) > 0) {
        *(s32*)(self + 0x234) = *(s32*)(self + 0x234) - 1;
    }
    if (*(s32*)(self + 0x238) > 0) {
        *(s32*)(self + 0x238) = *(s32*)(self + 0x238) - 1;
    }
    if (*(s32*)(self + 0x23c) > 0) {
        *(s32*)(self + 0x23c) = *(s32*)(self + 0x23c) - 1;
    }
}

extern "C" void Actor_FindNearestPlayer(void*, s32, u16*, s32*, f32*, s32*, s32, s32);
extern "C" u8 fn_80233E40(s32);
extern "C" u8 fn_8022B7C4(s32);
extern "C" s32 GetPlayerFormation(s32);
extern "C" s32 GetPlayerRoom(s32);
extern "C" Vec* GetPlayerPosition(s32);
extern "C" s32 ClassifyBamAngleToQuadrant(u16);
extern const f32 lbl_805423A0;
extern const f32 lbl_805423FC;
extern const f64 lbl_80542400;
extern const f64 lbl_80542408;
extern const f64 lbl_80542410;
extern const f32 lbl_80542418;

static inline f64 sqrtStep(f64 tmpd, f32 mag) {
    return lbl_80542400 * tmpd * (lbl_80542408 - mag * (tmpd * tmpd));
}

static inline f32 tuSqrt(f32 mag) {
    if (mag > lbl_805423A0) {
        f64 tmpd = __frsqrte(mag);
        tmpd = sqrtStep(tmpd, mag);
        tmpd = sqrtStep(tmpd, mag);
        tmpd = sqrtStep(tmpd, mag);
        return mag * tmpd;
    } else if (mag < lbl_80542410) {
        return *(f32*)__float_nan;
    } else if (fpclassify(mag) == 1) {
        return *(f32*)__float_nan;
    } else {
        return mag;
    }
}
extern "C" s32 fn_80346330(u8* actor) {
    // Keep the nearby eligible target or look for another eligible player in the same room.
    s32 playerIndex;
    s32 room;
    f32 deltaY;
    f32 deltaX;

    *(f32*)(actor + 0x264) = lbl_805423A0;
    *(u16*)(actor + 0x268) = 0;
    *(s32*)(actor + 0x26c) = -1;
    *(s32*)(actor + 0x270) = -1;
    Actor_FindNearestPlayer(actor, *(s32*)(actor + 0x198), (u16*)(actor + 0x268), (s32*)(actor + 0x26c), (f32*)(actor + 0x264), (s32*)(actor + 0x270), 0, 0);

    if (*(s32*)(actor + 0x26c) >= 0 && *(f32*)(actor + 0x264) < lbl_805423FC) {
        if (*(s32*)(actor + 0x270) >= 0) {
            if (fn_80233E40(*(s32*)(actor + 0x270)) == 1 || fn_8022B7C4(*(s32*)(actor + 0x270)) == 1) {
                return 1;
            }
        }
    }

    for (playerIndex = 0; playerIndex < 4; playerIndex++) {
        if (GetPlayerFormation(playerIndex) == 4 || GetPlayerFormation(playerIndex) == 5) {
            continue;
        }
        if (*(s32*)(actor + 0x270) == playerIndex) {
            continue;
        }
        room = *(s32*)(actor + 0x4);
        if (room != GetPlayerRoom(playerIndex)) {
            continue;
        }
        if (fn_80233E40(playerIndex) != 1 && fn_8022B7C4(playerIndex) != 1) {
            continue;
        }
        deltaX = *(f32*)(actor + 0xc) - GetPlayerPosition(playerIndex)->x;
        deltaY = *(f32*)(actor + 0x10) - GetPlayerPosition(playerIndex)->y;

        if (tuSqrt(deltaX * deltaX + deltaY * deltaY) < lbl_805423FC) {
            f32 bearing;
            *(f32*)(actor + 0x264) = tuSqrt(deltaX * deltaX + deltaY * deltaY);
            bearing = JMath::atanTable_.atan2_(-deltaX, -deltaY);
            bearing *= lbl_80542418;
            *(s16*)(actor + 0x268) = (s16)bearing;
            *(s32*)(actor + 0x270) = playerIndex;
            *(s32*)(actor + 0x26c) = ClassifyBamAngleToQuadrant(*(u16*)(actor + 0x268));
            return 1;
        }
    }
    return 0;
}

extern void* gGameContext;
extern const f32 lbl_805423A8;
extern const f32 lbl_805423D0;
extern const f32 lbl_805423D4;
extern const f32 sFishBoundsMin;
extern const f32 sFishBoundsMax;
extern const f32 sFishGroupThreshold;
extern const f32 sFishFullTurn;
extern "C" void IsOutsideAreaBounds(void* pos, s32 room);
extern "C" u8* GetAreaManager(void);
extern "C" s32 Map_GetTerrainAtPosition(f32* pos, s32 room);
extern "C" void* GetActorPool(void);
extern "C" s32 Actor_CreateByID(void* mgr, u32 id, u32 room, void* pos, u32 arg, s32 a, s32 b);

static inline f32 tuRandF() {
    u8* g = (u8*)gGameContext;
    *(u32*)(g + GAME_RNG_SEED) = *(u32*)(g + GAME_RNG_SEED) * 0x19660d + 0x3c6ef35f;
    u32 bits = (*(u32*)(g + GAME_RNG_SEED) >> 9) | 0x3f800000;
    return *(f32*)&bits - lbl_805423A8;
}

static inline void tuInitSchool(u8* self, u32 spawn) {
    *(u32*)(self + 0x90) = spawn & 0xfff;
    *(s32*)(self + 0x108) = 10000;
    *(f32*)(self + 0x60) = sFishBoundsMin;
    *(f32*)(self + 0x64) = sFishBoundsMin;
    *(f32*)(self + 0x68) = sFishBoundsMax;
    *(f32*)(self + 0x6c) = sFishBoundsMax;
    *(f32*)(self + 0x80) = sFishBoundsMin;
    *(f32*)(self + 0x84) = sFishBoundsMin;
    *(f32*)(self + 0x88) = sFishBoundsMax;
    *(f32*)(self + 0x8c) = sFishBoundsMax;
    *(s32*)(self + 0x240) = 0;
    *(s32*)(self + 0x244) = 0;
    *(s32*)(self + 0x248) = 0;
    *(s32*)(self + 0x234) = 0;
    *(s32*)(self + 0x238) = 0;
    *(s32*)(self + 0x23c) = 0;
    *(f32*)(self + 0x264) = lbl_805423A0;
    *(u16*)(self + 0x268) = 0;
    *(s32*)(self + 0x26c) = -1;
    *(s32*)(self + 0x270) = -1;
}

static inline void tuSpawnFish(u8* self, f32 fx, f32 fy) {
    Vec pos;
    f32 ry = tuRandF();
    f32 rx = tuRandF();
    pos.y = lbl_805423D0 * ry + fy;
    pos.x = lbl_805423D0 * rx + fx;
    pos.z = lbl_805423A0;
    Actor_CreateByID(GetActorPool(), 0x46495348, *(s32*)(self + 0x4), &pos, 0, -1, -1);
}

extern "C" s32 fn_803466C0(s32 param_1, s32 param_2, s32 param_3) {
    s32 r = (u16)getMapCellType(param_3);
    if (r == 0xd || r == 0x3a) {
        return 0;
    }
    return 1;
}

extern "C" void Fish_Init(Actor* actor) {
    // Spawn the requested fish in random groups on eligible tiles within the area.
    s32 tileIndex;
    u32 fishCount;
    s32 minGroupSize;
    s32 spawned, groupSize, member;
    u8* self;
    u16* columnOut;
    s32 column;
    u32 params;
    u16 spawnTiles[FISH_MAX_SPAWN_TILES];

    s32 room;
    s32 tileCount;
    u16* nextTile;
    s32 groupRange;
    s32 width;
    s32 height;
    s32 x;
    u32 actorAddress = 0;

    params = *(u32*)((u8*)actor + 0x90);
    actorAddress += (u32)actor;
    self = (u8*)actorAddress;
    *(u32*)(self + 0x90) = params & 0xfff;
    minGroupSize = (params >> 12) & 0xff;
    groupRange = (params >> 20) & 0xff;
    *(s32*)(self + 0x108) = 10000;
    struct Bounds {
        static inline void set(f32* box, f32 lo, f32 hi) {
            box[0] = lo;
            box[1] = lo;
            box[2] = hi;
            box[3] = hi;
        }
        static inline void init(u8* p, const f32& high, f32 low, const f32& zero) {
            f32 bottom = low, initial = zero, top = high;
            set((f32*)(p + 0x60), bottom, top);
            set((f32*)(p + 0x80), bottom, top);
            *(s32*)(p + 0x240) = 0;
            *(s32*)(p + 0x244) = 0;
            *(s32*)(p + 0x248) = 0;
            *(s32*)(p + 0x234) = 0;
            *(s32*)(p + 0x238) = 0;
            *(s32*)(p + 0x23c) = 0;
            *(f32*)(p + 0x264) = initial;
        }
    };
    Bounds::init(self, sFishBoundsMax, sFishBoundsMin, lbl_805423A0);

    *(u16*)(self + 0x268) = 0;
    *(s32*)(self + 0x26c) = -1;
    *(s32*)(self + 0x270) = -1;
    IsOutsideAreaBounds(self + 0xc, *(s32*)(self + 0x4));

    fishCount = *(u32*)(self + 0x90);
    if (fishCount != 0) {
        room = *(s32*)(self + 0x4);
        u8* areaManager = GetAreaManager();
        f32* box;
        if (room < 8) {
            box = (f32*)(areaManager + 0xcc);
        } else {
            box = (f32*)(areaManager + 0xdc);
        }
        f32 left = box[0];
        f32 top = box[1];
        width = (s32)(box[2] - left);
        height = (s32)(box[3] - top);
        nextTile = spawnTiles;
        tileCount = 0;
        x = FISH_TILE_SIZE;
        for (column = 1; x < width; column++, x += FISH_TILE_SIZE) {
            f32 worldX = (f32)x + left;
            columnOut = nextTile;
            tileIndex = column + FISH_ROW_STRIDE;
            for (s32 y = FISH_TILE_SIZE; y < height; tileIndex += FISH_ROW_STRIDE, y += FISH_TILE_SIZE) {
                f32 pos[2];
                pos[0] = worldX;
                pos[1] = (f32)y + top;
                s32 terrain = (u16)Map_GetTerrainAtPosition(pos, *(s32*)(self + 0x4));
                if (terrain == FISH_TERRAIN_0D || terrain == FISH_TERRAIN_3A) {
                    if (tileCount >= FISH_MAX_SPAWN_TILES) {
                        return;
                    }
                    *columnOut++ = tileIndex;
                    nextTile++;
                    tileCount++;
                }
            }
        }
        if (tileCount == 0) {
            return;
        }
        for (spawned = 0; spawned < (s32)fishCount;) {
            s32 choice = (s32)((f32)tileCount * tuRandF());
            u16 tile = spawnTiles[choice];
            groupSize = minGroupSize + (s32)((f32)(groupRange + 1) * tuRandF());
            if (!(tuRandF() > sFishGroupThreshold && (s32)fishCount - spawned > groupSize)) {
                groupSize = 1;
            }
            f32 worldX = (f32)((tile & 0x1f) << 4) + left;
            f32 worldY = (f32)(((tile >> 5) & 0x7ff) << 4) + top;
            for (member = 0; member < groupSize; member++) {
                tuSpawnFish(self, worldX, worldY);
                spawned++;
            }
        }
    }

    *(s16*)(self + 0x250) = (s32)(sFishFullTurn * tuRandF());
    *(u16*)(self + 0x252) = *(u16*)(self + 0x250) + 0x4000;
    *(s32*)(self + 0x24c) = 0;
    *(s16*)(self + 0x250) = 0;
    *(f32*)(self + 0x25c) = lbl_805423A0;
    *(f32*)(self + 0x258) = lbl_805423A0;
    *(f32*)(self + 0x254) = lbl_805423A0;
    *(f32*)(self + 0x260) = lbl_805423D4;
    *(s32*)(self + 0x230) = 0;
}
#include "JSystem/JAudio/JASFakeMatchFSA.h"

