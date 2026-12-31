#include "Game/RegionalOffsets.h"
#include "types.h"

#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JGeometry/Util.h"
#include "JSystem/JMath/JMath.h"
#include "Game/ItemBase.h"
#include "JSystem/JGeometry/Box.h"

extern "C" void Actor_PlaySound(void* self, u32 id, s32 b);
extern "C" u8 IsPlayerLinked(s32);
extern "C" s32 GetPlayerFormation(s32);
extern "C" void* GetPlayerPosition(s32);
extern "C" s32 GetPlayerLinkTargetIndex(s32);
extern const f32 lbl_80542618;
extern const f32 lbl_80542604;
// These tables' constructors, plus the JAudio pools from JASFakeMatchFSA.h,
// make up the compiler-generated __sinit_tu_8034EDDC_cpp.
// Top, bottom, left and right edges of the 62x62 block (shape 4).
static JGeometry::TBox2f sSquareEdgeBoxes[4] = {
    JGeometry::TBox2f(-31.0f, -31.0f, 31.0f, -17.0f),
    JGeometry::TBox2f(-31.0f, 17.0f, 31.0f, 31.0f),
    JGeometry::TBox2f(-31.0f, -31.0f, -17.0f, 31.0f),
    JGeometry::TBox2f(17.0f, -31.0f, 31.0f, 17.0f),
};
static JGeometry::TBox2f sShapeBoxPairs[10] = {
    JGeometry::TBox2f(-14.0f, -6.0f, 0.0f, 22.0f),
    JGeometry::TBox2f(0.0f, -22.0f, 14.0f, 6.0f),
    JGeometry::TBox2f(-14.0f, -22.0f, 0.0f, -8.0f),
    JGeometry::TBox2f(0.0f, -22.0f, 14.0f, 22.0f),
    JGeometry::TBox2f(-22.0f, -14.0f, 6.0f, 0.0f),
    JGeometry::TBox2f(-6.0f, 0.0f, 22.0f, 14.0f),
    JGeometry::TBox2f(-14.0f, 8.0f, 0.0f, 22.0f),
    JGeometry::TBox2f(0.0f, -22.0f, 14.0f, 22.0f),
    JGeometry::TBox2f(-14.0f, -22.0f, 0.0f, 22.0f),
    JGeometry::TBox2f(0.0f, -22.0f, 14.0f, -8.0f),
};

extern const f32 lbl_8054261C;
extern const f64 lbl_805425F8;
extern const f32 lbl_805425D8;
extern const f32 lbl_805425DC;
extern const f32 lbl_805425E0;
extern const f32 lbl_805425E4;
extern const f32 lbl_805425E8;
extern const f32 lbl_805425EC;
extern const f32 lbl_805425F0;
extern const f32 lbl_80542600;

struct Actor {
    ~Actor();
};

extern "C" void __dt__5ActorFv(Actor* self, s16 flag);
extern u8 lbl_804ACA00[];
void operator delete(void* p);

extern "C" Actor* fn_8034EDDC(Actor* self, s16 flag) {
    if (self != 0) {
        *(u8**)self = lbl_804ACA00;
        __dt__5ActorFv(self, 0);
        if (flag > 0) {
            operator delete(self);
        }
    }
    return self;
}

extern "C" void Actor_DrawSprite(u8* self, const char* tbl, s32 idx, DrawRec* rec, s32 p5, f32 a, f32 b);
extern "C" void fn_80307AC8(u32 x, u32 y, void* v, s32 idx, int p6, u32 u, int minus1);
extern "C" void PSMTXIdentity(f32 (*m)[4]);
extern "C" double sin(double);
extern "C" double cos(double);
extern "C" char lbl_80472228[];
static inline f32 enemyDrawSin(f32 x) { return sin(x); }
static inline f32 enemyDrawCos(f32 x) { return cos(x); }
static inline void enemyDrawRot(f32 m[3][4], f32 ax, f32 ay, f32 az, f32 s) {
    f32 cx;
    f32 sx = enemyDrawSin(ax);
    f32 sy = enemyDrawSin(ay);
    f32 sz = enemyDrawSin(az);
    cx = enemyDrawCos(ax);
    f32 cy = enemyDrawCos(ay);
    f32 cz = enemyDrawCos(az);
    f32 cc = cx * cz;
    f32 ss = sx * sy;
    f32 cs = cx * sz;
    m[0][0] = s * (cy * cz);
    m[1][0] = s * (cy * sz);
    m[2][0] = s * -sy;
    m[0][1] = s * (ss * cz - cs);
    m[1][1] = s * (ss * sz + cc);
    m[2][1] = s * (sx * cy);
    m[0][2] = s * (cc * sy + sx * sz);
    m[1][2] = s * (cs * sy - sx * cz);
    m[2][2] = s * (cx * cy);
}
// Draw the transformed enemy sprite, fading on TV and blinking on GBA.
extern "C" void fn_8034EE3C(u8* enemy) {
    f32& spriteScale = *(f32*)(enemy + 0x28c);
    s32& variant = *(s32*)(enemy + 0x258);
    s32& state = *(s32*)(enemy + 0x230);
    s32 alpha = 0xff;
    int blinkTimer;
    int fadeTimer;

    if (state == 4) {
        return;
    }
    if (*(u8*)(enemy + 0x282) == 1) {
        blinkTimer = *(s32*)(enemy + 0x24c);
        if (blinkTimer % 40 < 20) {
            return;
        }
    }
    if (*(s32*)(enemy + 0x254) > 0) {
        return;
    }
    if (spriteScale <= lbl_805425D8) {
        return;
    }
    fadeTimer = *(s32*)(enemy + 0x250);
    if (fadeTimer > 120) {
        if (*(s32*)(enemy + 4) < 8) {
            int phase = fadeTimer % 40;
            if (phase > 20) {
                f32 maxAlpha;
                f32 halfPeriod;
                f32 frame = phase;
                halfPeriod = 20.0f;
                maxAlpha = 255.0f;
                alpha = (s32)(maxAlpha * ((frame - halfPeriod) / halfPeriod));
            } else {
                f32 frame = phase;
                f32 halfPeriod = 20.0f;
                f32 maxAlpha = 255.0f;
                alpha = (s32)(maxAlpha * ((halfPeriod - frame) / halfPeriod));
            }
        } else if (fadeTimer % 40 < 20) {
            return;
        }
    }

    DrawRec rec;
    f32 mtx[3][4];
    PSMTXIdentity(mtx);
    ((u8*)&rec)[0x13] = (u8)alpha;
    rec.b20 = 0;

    if (variant == 0xb) {
        f32 adjustedScale = lbl_805425E4 * spriteScale;
        mtx[0][0] = adjustedScale;
        mtx[0][1] = 0.0f;
        mtx[0][2] = 0.0f;
        mtx[1][0] = 0.0f;
        mtx[1][1] = adjustedScale;
        mtx[1][2] = 0.0f;
        mtx[2][0] = 0.0f;
        mtx[2][1] = 0.0f;
        mtx[2][2] = adjustedScale;
    } else if (variant == 0x11) {
        mtx[0][0] = -spriteScale;
        mtx[0][1] = 0.0f;
        mtx[0][2] = 0.0f;
        mtx[1][0] = 0.0f;
        mtx[1][1] = spriteScale;
        mtx[1][2] = 0.0f;
        mtx[2][0] = 0.0f;
        mtx[2][1] = 0.0f;
        mtx[2][2] = spriteScale;
    } else if (variant == 0x13) {
        f32 cosSinXZ;
        f32 sinXZSinY;
        f32 cosSqXZ;
        f32 sinY;
        f32 scale;
        f32 sinXZ = JMath::sincosTable_.mTable[0].first;
        scale = spriteScale;
        sinY = JMath::sincosTable_.mTable[1536].first;
        f32 cosXZ = JMath::sincosTable_.mTable[0].second;
        f32 cosY = JMath::sincosTable_.mTable[1536].second;
        f32 sinSqXZ = sinXZ * sinXZ;
        cosSqXZ = cosXZ * cosXZ;
        sinXZSinY = sinXZ * sinY;
        cosSinXZ = cosXZ * sinXZ;
        mtx[0][0] = scale * (cosY * cosXZ);
        mtx[1][0] = scale * (cosY * sinXZ);
        mtx[2][0] = scale * -sinY;
        mtx[0][1] = scale * (sinXZSinY * cosXZ - cosSinXZ);
        mtx[1][1] = scale * (sinXZSinY * sinXZ + cosSqXZ);
        mtx[2][1] = scale * (cosY * sinXZ);
        mtx[0][2] = scale * (cosSqXZ * sinY + sinSqXZ);
        mtx[1][2] = scale * (cosSinXZ * sinY - cosSinXZ);
        mtx[2][2] = scale * (cosY * cosXZ);
    } else if (variant == 5) {
        f32 scale;
        f32 angle = lbl_805425E8 * (lbl_805425EC * (lbl_805425F0 - (scale = spriteScale)));
        enemyDrawRot(mtx, lbl_805425D8, angle, lbl_805425D8, scale);
    } else {
        mtx[0][0] = spriteScale;
        mtx[0][1] = 0.0f;
        mtx[0][2] = 0.0f;
        mtx[1][0] = 0.0f;
        mtx[1][1] = spriteScale;
        mtx[1][2] = 0.0f;
        mtx[2][0] = 0.0f;
        mtx[2][1] = 0.0f;
        mtx[2][2] = spriteScale;
    }

    rec.w18 = mtx;
    rec.b21 = 1;
    if ((variant <= 4 && *(s32*)(enemy + 0x268) == 2 &&
         (state == 1 || state == 3 || state == 6)) ||
        (*(s32*)(enemy + 0x268) == 3 && (((state == 1 || state == 3) &&
         *(s32*)(enemy + 0x244) > 0) || state == 5))) {
        ((s8*)&rec)[0x1c] = -1;
    } else {
        ((s8*)&rec)[0x1c] = 0;
    }
    rec.b1d = -3;
    if (variant == 0xb) {
        rec.b1d = -4;
    }

    Actor_DrawSprite(enemy, lbl_80472228, *(s32*)(enemy + 0x240) + 0x14, &rec, -1, lbl_805425F0, lbl_805425F0);
    fn_80307AC8(*(u32*)(enemy + 0x198), *(u32*)(enemy + 4), enemy + 0xc, *(s32*)(enemy + 0x240) + 0x14, 0, 0, -1);
}

extern "C" u32 SpawnParticleEffect(u32 owner, void* pos, u16 id, s32 a, f32 f, s32 b, s32 c, s32 d, s32 e);
extern "C" void* GetActorPool(void);
extern "C" void Actor_CreateByID(void* mgr, u32 id, s32 kind, void* pos, s32 a, s32 b, s32 c);
extern "C" void Actor_PlayJingle(void* self, s32 a);
extern "C" s32 GetPlayerRoom(s32 player);
extern "C" u8 fn_8022F478(s32 i);
extern "C" s32 fn_80350974(u8* self);
extern "C" s32 Block_GetPushDirFromPlayers(u8* self);
extern "C" s32 fn_80350530(u8* self);
extern "C" s32 BlockEnemy_ResolveTerrainCollision(u8* self);
extern "C" void BlockEnemy_SetDirectionalVelocity(u8* self, u32 kind);
extern const f32 lbl_80542608;
extern const f32 lbl_8054260C;
extern const f32 lbl_80542610;
extern const f32 lbl_80542614;
struct EnemyVt_8034 {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10(s32 a, s32 b);
    virtual u8 v11();
};
static inline f32 tu8034_dist(f32 x) {
    if (x <= lbl_805425D8) {
        return x;
    }
    f32 y = __frsqrte(x);
    y = lbl_80542600 * y * (lbl_80542604 - (x * (y * y)));
    return x * y;
}
static inline f32 tu8034_sqrt2(f32 x) {
    if (x <= 0.0f) {
        return x;
    }
    f32 y = __frsqrte(x);
    x *= 0.5f * y * (3.0f - (x * (y * y)));
    return x;
}
static inline void tu8034_land(u8* self) {
    SpawnParticleEffect(*(s32*)(self + 4), self + 0xc, 0x97, 0, lbl_805425F0, -3, 0, 0, 1);
    SpawnParticleEffect(*(s32*)(self + 4), self + 0xc, 0x98, 0, lbl_805425F0, -3, 0, 0, 1);
    *(s32*)(self + 0x258) = 0xb;
    self[0x282] = 0;
    *(s32*)(self + 0x24c) = 0;
    *(s32*)(self + 0x230) = 7;
    *(s32*)(self + 0x240) = 0xb;
    *(s32*)(self + 0x248) = 0xa;
    *(s32*)(self + 0x274) = -1;
    *(s32*)(self + 0x268) = *(s32*)(self + 0x264);
    f32 dx = *(f32*)(self + 0xc) - *(f32*)(self + 0x24);
    f32 dy = *(f32*)(self + 0x10) - *(f32*)(self + 0x28);
    f32 dx2 = dx * dx;
    f32 dy2 = dy * dy;
    if (tu8034_dist(dx2 + dy2) > lbl_80542608) {
        *(JGeometry::TVec3f*)(self + 0xc) = *(JGeometry::TVec3f*)(self + 0x24);
        s32 kind = *(s32*)(self + 4);
        if (kind >= 8) {
            Actor_CreateByID(GetActorPool(), 0x4b4d5249, kind, self + 0xc, 0x83, -1, -1);
            *(f32*)(self + 0x28c) = lbl_805425F0;
        } else {
            SpawnParticleEffect(kind, self + 0xc, 0x503, 1, lbl_805425E8, 0, 0, 0, 1);
        }
        Actor_PlaySound(self, 0x30003, 0);
    } else {
        *(JGeometry::TVec3f*)(self + 0xc) = *(JGeometry::TVec3f*)(self + 0x24);
    }
    if (*(s32*)(self + 4) < 8) {
        *(f32*)(self + 0x28c) = lbl_805425D8;
    }
}
extern "C" void fn_8034F43C(u8* self) {
    s32 kind;
    if (*(s32*)(self + 0x230) == 4) {
        if (((EnemyVt_8034*)self)->v11() == 1) {
            kind = *(s32*)(self + 4);
            if (kind >= 8) {
                Actor_CreateByID(GetActorPool(), 0x4b4d5249, kind, self + 0xc, 0x83, -1, -1);
                *(f32*)(self + 0x28c) = lbl_805425F0;
            } else {
                SpawnParticleEffect(kind, self + 0xc, 0x503, 1, lbl_805425E8, 0, 0, 0, 1);
            }
            Actor_PlaySound(self, 0x30003, 0);
            Actor_PlayJingle(self, 0x42);
            *(s32*)(self + 0x25c) = 0;
            if (*(s32*)(self + 0x258) == 0xb) {
                *(s32*)(self + 0x230) = 7;
            } else {
                *(s32*)(self + 0x230) = 0;
            }
        }
        return;
    }
    s32 near = 0;
    for (s32 i = 0; i < 4; i++) {
        if (*(s32*)(self + 4) == GetPlayerRoom(i) && !fn_8022F478(i)) {
            near = 1;
            break;
        }
    }
    if (*(s32*)(self + 0x254) > 0) {
        *(s32*)(self + 0x254) = *(s32*)(self + 0x254) - 1;
        return;
    }
    if (self[0x282] == 1) {
        if (*(s32*)(self + 0x24c) % 40 == 19) {
            Actor_PlaySound(self, 0x30068, 0);
        }
        *(s32*)(self + 0x24c) = *(s32*)(self + 0x24c) - 1;
        if (*(s32*)(self + 0x24c) <= 0) {
                SpawnParticleEffect(*(s32*)(self + 4), self + 0xc, 0x97, 0, lbl_805425F0, -3, 0, 0, 1);
    SpawnParticleEffect(*(s32*)(self + 4), self + 0xc, 0x98, 0, lbl_805425F0, -3, 0, 0, 1);
    *(s32*)(self + 0x258) = 0xb;
    self[0x282] = 0;
    *(s32*)(self + 0x24c) = 0;
    *(s32*)(self + 0x230) = 7;
    *(s32*)(self + 0x240) = 0xb;
    *(s32*)(self + 0x248) = 0xa;
    *(s32*)(self + 0x274) = -1;
    *(s32*)(self + 0x268) = *(s32*)(self + 0x264);
    f32 dx = *(f32*)(self + 0xc) - *(f32*)(self + 0x24);
    f32 dy = *(f32*)(self + 0x10) - *(f32*)(self + 0x28);
    f32 dx2 = dx * dx;
    f32 dy2 = dy * dy;
    
    f32 x = dx2 + dy2;
    if (x <= lbl_805425D8) { x = x; } else
    {
        f32 y = __frsqrte(x);
        x *= lbl_80542600 * y * (lbl_80542604 - x * (y * y));
    }
    
    if (x > lbl_80542608) {
        *(JGeometry::TVec3f*)(self + 0xc) = *(JGeometry::TVec3f*)(self + 0x24);
        kind = *(s32*)(self + 4);
        if (kind >= 8) {
            Actor_CreateByID(GetActorPool(), 0x4b4d5249, kind, self + 0xc, 0x83, -1, -1);
            *(f32*)(self + 0x28c) = lbl_805425F0;
        } else {
            SpawnParticleEffect(kind, self + 0xc, 0x503, 1, lbl_805425E8, 0, 0, 0, 1);
        }
        Actor_PlaySound(self, 0x30003, 0);
    } else {
        *(JGeometry::TVec3f*)(self + 0xc) = *(JGeometry::TVec3f*)(self + 0x24);
    }
    if (*(s32*)(self + 4) < 8) {
        *(f32*)(self + 0x28c) = lbl_805425D8;
    }
            return;
        }
    }
    if (*(f32*)(self + 0x28c) < lbl_805425F0) {
        *(f32*)(self + 0x28c) += lbl_8054260C;
        if (*(f32*)(self + 0x28c) >= lbl_805425F0) {
            *(f32*)(self + 0x28c) = lbl_805425F0;
        }
        return;
    }
    *(JGeometry::TVec3f*)(self + 0x234) = *(JGeometry::TVec3f*)(self + 0xc);
    *(s32*)(self + 0x26c) = 0;
    *(s32*)(self + 0x26c) = fn_80350974(self);
    if (self[0x288] == 0 &&
        (*(s32*)(self + 0x230) == 1 || *(s32*)(self + 0x230) == 3 ||
         ((*(s32*)(self + 0x258) == 5 || *(s32*)(self + 0x258) == 0xc) &&
          PSVECMag((Vec*)(self + 0x3c)) > lbl_805425D8))) {
        ((JGeometry::TVec3f*)(self + 0xc))->add(*(JGeometry::TVec3f*)(self + 0x3c));
    }
    switch (*(u32*)(self + 0x230)) {
    case 0: {
        s32 dir;
        if (*(s32*)(self + 0x260) == 0) {
            dir = -1;
        } else {
            switch (*(u32*)(self + 0x258)) {
            case 0: case 1: case 2: case 3: case 4:
            case 16: case 17: case 18: case 19: case 20:
                if (self[0x281] != 1 || *(s32*)(self + 0x26c) < 4) {
                    goto noDir;
                }
                if (*(s32*)(self + 0x25c) == 1 && !((EnemyVt_8034*)self)->v11()) {
                    ((EnemyVt_8034*)self)->v10(0xff, 1);
                }
                Actor_PlaySound(self, 0x30009, 0);
                *(s32*)(self + 0x244) = 0x1e;
                self[0x289] = 1;
                *(s32*)(self + 0x230) = 5;
                dir = *(s32*)(self + 0x268);
                break;
            case 5:
                dir = Block_GetPushDirFromPlayers(self);
                break;
            case 6: case 7: case 8: case 9:
                if (self[0x281] != 1 || self[0x280] != 1) {
                    goto noDir;
                }
                if (*(s32*)(self + 0x25c) == 1 && !((EnemyVt_8034*)self)->v11()) {
                    ((EnemyVt_8034*)self)->v10(0xff, 1);
                }
                Actor_PlaySound(self, 0x30009, 0);
                *(s32*)(self + 0x230) = 1;
                dir = *(s32*)(self + 0x268);
                break;
            case 12:
                dir = fn_80350530(self);
                break;
            default:
            noDir:
                dir = -1;
                break;
            }
        }
        BlockEnemy_SetDirectionalVelocity(self, dir);
        if (*(s32*)(self + 0x268) != -1) {
            JGeometry::TVec3f old = *(JGeometry::TVec3f*)(self + 0xc);
            ((JGeometry::TVec3f*)(self + 0xc))->add(*(JGeometry::TVec3f*)(self + 0x3c));
            if ((u8)BlockEnemy_ResolveTerrainCollision(self) == 1) {
                *(f32*)(self + 0x3c) = *(f32*)(self + 0x40) = *(f32*)(self + 0x44) = lbl_805425D8;
                *(s32*)(self + 0x230) = 0;
                if (*(s32*)(self + 0x258) != 0xc) {
                    *(s32*)(self + 0x244) = 0;
                } else {
                    *(s32*)(self + 0x244) = 0x78;
                    *(s32*)(self + 0x268) ^= 1;
                }
            }
            *(JGeometry::TVec3f*)(self + 0xc) = old;
        } else if (*(s32*)(self + 0x258) >= 6 && *(s32*)(self + 0x258) <= 9) {
            if (self[0x280] == 0) {
                self[0x281] = 1;
                *(s32*)(self + 0x244) = 0;
            }
        } else if (*(s32*)(self + 0x26c) <= 0) {
            self[0x281] = 1;
            *(s32*)(self + 0x244) = 0;
        }
        break;
    }
    case 5:
        if (near == 1 && self[0x288] == 0) {
            Actor_PlaySound(self, 0x30066, 0);
        }
        *(f32*)(self + 0x10) += lbl_80542610;
        *(f32*)(self + 0x290) -= lbl_80542610;
        if (*(s32*)(self + 0x244) <= 0) {
            if (*(s32*)(self + 0x268) == *(s32*)(self + 0x264)) {
                *(s32*)(self + 0x230) = 1;
            } else {
                *(s32*)(self + 0x230) = 3;
            }
            *(s32*)(self + 0x244) = 10;
        }
        break;
    case 1:
    case 3:
        if ((u8)BlockEnemy_ResolveTerrainCollision(self) == 1) {
            *(f32*)(self + 0x3c) = *(f32*)(self + 0x40) = *(f32*)(self + 0x44) = lbl_805425D8;
            *(JGeometry::TVec3f*)(self + 0xc) = *(JGeometry::TVec3f*)(self + 0x234);
            if (*(s32*)(self + 0x258) <= 4 || (*(s32*)(self + 0x258) >= 0x10 && *(s32*)(self + 0x258) <= 0x14)) {
                *(s32*)(self + 0x230) = 6;
                self[0x281] = 0;
                *(s32*)(self + 0x244) = 0x1e;
            } else if (*(s32*)(self + 0x258) == 5) {
                *(s32*)(self + 0x230) = 0;
                *(s32*)(self + 0x244) = 0;
                if (near == 1 && self[0x288] == 0) {
                    Actor_PlaySound(self, 0x30067, 0);
                }
            } else {
                *(s32*)(self + 0x268) ^= 1;
                *(s32*)(self + 0x244) = 0x78;
                self[0x281] = 0;
                if (*(s32*)(self + 0x230) == 1) {
                    *(s32*)(self + 0x230) = 2;
                } else if (self[0x287] == 1) {
                    *(s32*)(self + 0x230) = 0;
                } else {
                    *(s32*)(self + 0x230) = 2;
                }
                if (near == 1 && self[0x288] == 0) {
                    Actor_PlaySound(self, 0x30067, 0);
                }
            }
        }
        if (near == 1 && self[0x288] == 0) {
            Actor_PlaySound(self, 0x30066, 0);
        }
        break;
    case 6:
        *(f32*)(self + 0x10) -= lbl_80542610;
        *(f32*)(self + 0x290) += lbl_80542610;
        if (*(s32*)(self + 0x244) <= 0) {
            if (*(s32*)(self + 0x268) == *(s32*)(self + 0x264)) {
                *(s32*)(self + 0x230) = 2;
            } else if (self[0x287] == 1) {
                *(s32*)(self + 0x230) = 0;
            } else {
                *(s32*)(self + 0x230) = 2;
            }
            *(s32*)(self + 0x244) = 0x78;
            *(s32*)(self + 0x268) ^= 1;
            if (near == 1 && self[0x288] == 0) {
                Actor_PlaySound(self, 0x30067, 0);
            }
        }
        if (*(s32*)(self + 0x26c) <= 0) {
            self[0x281] = 1;
        }
        if (*(s32*)(self + 0x230) == 6 && near == 1 && self[0x288] == 0) {
            Actor_PlaySound(self, 0x30066, 0);
        }
        break;
    case 2:
        if (self[0x281] == 1 && *(s32*)(self + 0x244) == 0) {
            BlockEnemy_SetDirectionalVelocity(self, *(s32*)(self + 0x268));
            if (near == 1 && self[0x288] == 0) {
                Actor_PlaySound(self, 0x30009, 0);
            }
            if (*(s32*)(self + 0x258) <= 4 || (*(s32*)(self + 0x258) >= 0x10 && *(s32*)(self + 0x258) <= 0x14)) {
                *(s32*)(self + 0x244) = 0x1e;
                *(s32*)(self + 0x230) = 5;
            } else {
                *(s32*)(self + 0x230) = 3;
            }
        } else if (*(s32*)(self + 0x258) >= 6 && *(s32*)(self + 0x258) <= 9) {
            if (self[0x280] == 0) {
                self[0x281] = 1;
            }
            if (self[0x281] == 1 && self[0x280] == 1) {
                *(s32*)(self + 0x244) = 0;
            }
        } else {
            if (*(s32*)(self + 0x26c) <= 0) {
                self[0x281] = 1;
            }
            if (self[0x281] == 1 && *(s32*)(self + 0x26c) >= 4) {
                *(s32*)(self + 0x244) = 0;
            }
        }
        break;
    case 7:
        *(s32*)(self + 0x248) = *(s32*)(self + 0x248) - 1;
        if (*(s32*)(self + 0x248) <= 0) {
            *(s32*)(self + 0x248) = 10;
            *(s32*)(self + 0x240) = *(s32*)(self + 0x240) + 1;
            if (*(s32*)(self + 0x240) > 12) {
                *(s32*)(self + 0x240) = 11;
            }
        }
        break;
    }
    if (*(s32*)(self + 0x244) > 0) {
        *(s32*)(self + 0x244) = *(s32*)(self + 0x244) - 1;
        if (*(s32*)(self + 0x244) <= 0) {
            if (*(s32*)(self + 0x230) == 0 || *(s32*)(self + 0x230) == 2) {
                self[0x281] = 1;
            }
        }
    }
    if (near == 1 && self[0x288] == 0 && (*(s32*)(self + 0x258) == 5 || *(s32*)(self + 0x258) == 0xc)) {
        u8 still = ((JGeometry::TVec3f*)(self + 0x3c))->isZero();
        if (still == 0) {
            Actor_PlaySound(self, 0x30066, 0);
        } else {
            u8 wasStill = ((JGeometry::TVec3f*)(self + 0x294))->isZero();
            if (wasStill == 0) {
                Actor_PlaySound(self, 0x30067, 0);
            }
        }
    }
    *(JGeometry::TVec3f*)(self + 0x294) = *(JGeometry::TVec3f*)(self + 0x3c);
}

extern "C" void BlockEnemy_SetDirectionalVelocity(u8* enemy, u32 direction) {
    // Apply the full step on each moving axis, including both axes on diagonals.
    JGeometry::TVec3<f32>* velocity = (JGeometry::TVec3<f32>*)(enemy + 0x3c);
    enum Direction { PosX, NegX, PosY, NegY, PosXPosY, NegXPosY, PosXNegY, NegXNegY };

    switch (direction) {
    case PosX:
        velocity->set(0.5f * (f32)*(s32*)(enemy + 0x260), 0.0f, 0.0f);
        break;
    case NegX:
        velocity->set(0.5f * -(f32)*(s32*)(enemy + 0x260), 0.0f, 0.0f);
        break;
    case PosY:
        velocity->set(0.0f, 0.5f * (f32)*(s32*)(enemy + 0x260), 0.0f);
        break;
    case NegY:
        velocity->set(0.0f, 0.5f * -(f32)*(s32*)(enemy + 0x260), 0.0f);
        break;
    case PosXPosY:
        velocity->set(0.5f * (f32)*(s32*)(enemy + 0x260), 0.5f * (f32)*(s32*)(enemy + 0x260), 0.0f);
        break;
    case NegXPosY:
        velocity->set(0.5f * -(f32)*(s32*)(enemy + 0x260), 0.5f * (f32)*(s32*)(enemy + 0x260), 0.0f);
        break;
    case PosXNegY:
        velocity->set(0.5f * (f32)*(s32*)(enemy + 0x260), 0.5f * -(f32)*(s32*)(enemy + 0x260), 0.0f);
        break;
    case NegXNegY:
        velocity->set(0.5f * -(f32)*(s32*)(enemy + 0x260), 0.5f * -(f32)*(s32*)(enemy + 0x260), 0.0f);
        break;
    default:
        velocity->x = velocity->y = velocity->z = 0.0f;
        break;
    }
}

extern "C" u32 SpawnParticleEffect(u32 owner, void* pos, u16 id, s32 a, f32 f, s32 b, s32 c, s32 d, s32 e);
extern "C" void* GetActorPool(void);
extern "C" void Actor_CreateByID(void* mgr, u32 id, s32 kind, void* pos, s32 a, s32 b, s32 c);
extern const f32 lbl_805425F0;
extern const f32 lbl_805425D8;
extern "C" void fn_803511F0(u8* self);
extern "C" double sqrt(double);
extern const f32 lbl_80542608;
extern const f32 lbl_805425E8;
extern "C" s16 getMapCellType(void*, s32);
extern "C" s32 fn_80350274(s32 param_1, s32 param_2, s32 param_3) {
    s32 r = (u16)((s16(*)(s32))getMapCellType)(param_3);
    if (r == 0x3a || r == 3 || (u32)(r - 0xd) <= 1 || r == 0x3b) {
        return 0;
    }
    return 1;
}

extern "C" s32 Actor_ResolveTerrainCollision(void* this_, s32 a, s32 b);
extern "C" s32 BlockEnemy_ResolveTerrainCollision(u8* block) {
    // Test each edge or component separately, restoring the block's terrain box even on a hit.
    f32 savedLeft = *(f32*)(block + 0x80);
    f32 savedTop = *(f32*)(block + 0x84);
    f32 savedRight = *(f32*)(block + 0x88);
    f32 savedBottom = *(f32*)(block + 0x8c);
    JGeometry::TBox2f* box = (JGeometry::TBox2f*)(block + 0x80);

    if ((*(s32*)(block + 0x258)) == 4) {
        for (s32 i = 0; i < 4; i++) {
            box->set(((JGeometry::TBox2f*)sSquareEdgeBoxes)[i]);
            if ((*(s32*)(block + 0x268)) == 0 || (*(s32*)(block + 0x268)) == 1) {
                *(f32*)(block + 0x8c) -= lbl_80542604;
            } else {
                *(f32*)(block + 0x84) += (*(f32*)(block + 0x290));
                *(f32*)(block + 0x8c) += (*(f32*)(block + 0x290));
            }
            if ((u8)Actor_ResolveTerrainCollision(block, 0, 0) == 1) {
                *(f32*)(block + 0x80) = savedLeft;
                *(f32*)(block + 0x84) = savedTop;
                *(f32*)(block + 0x88) = savedRight;
                *(f32*)(block + 0x8c) = savedBottom;
                return 1;
            }
        }
    } else if ((*(s32*)(block + 0x258)) >= 0x10 && (*(s32*)(block + 0x258)) <= 0x14) {
        for (s32 i = 0; i < 2; i++) {
            box->set(((JGeometry::TBox2f(*)[2])sShapeBoxPairs)[(*(s32*)(block + 0x258)) - 0x10][i]);
            if ((*(s32*)(block + 0x268)) == 0 || (*(s32*)(block + 0x268)) == 1) {
                *(f32*)(block + 0x8c) -= lbl_80542604;
            } else {
                *(f32*)(block + 0x84) += (*(f32*)(block + 0x290));
                *(f32*)(block + 0x8c) += (*(f32*)(block + 0x290));
            }
            if ((u8)Actor_ResolveTerrainCollision(block, 0, 0) == 1) {
                *(f32*)(block + 0x80) = savedLeft;
                *(f32*)(block + 0x84) = savedTop;
                *(f32*)(block + 0x88) = savedRight;
                *(f32*)(block + 0x8c) = savedBottom;
                return 1;
            }
        }
    } else {
        return Actor_ResolveTerrainCollision(block, 0, 0);
    }
    *(f32*)(block + 0x80) = savedLeft;
    *(f32*)(block + 0x84) = savedTop;
    *(f32*)(block + 0x88) = savedRight;
    *(f32*)(block + 0x8c) = savedBottom;
    return 0;
}

extern "C" s32 fn_80350530(u8* self) {
    s32 prev = *(s32*)(self + 0x270);
    s32 i;
    *(s32*)(self + 0x270) = 0;
    for (i = 0; i < 4; i++) {
        f32 x;
        f32 y;
        f32 r2;
        f32* p;
        f32 dx;
        f32 dy;
        f32 dx2;
        f32 dy2;
        if (IsPlayerLinked(i) == 1 && GetPlayerFormation(i) == 5) {
            continue;
        }
        x = *(f32*)(self + 0xc);
        y = *(f32*)(self + 0x10);
        r2 = lbl_80542618;
        if (prev != 0) {
            r2 = lbl_8054261C + (f32)*(s32*)(self + 0x260);
            r2 = r2 * r2;
        }
        p = (f32*)GetPlayerPosition(i);
        dx = x - p[0];
        dy = y - p[1];
        dx2 = dx * dx;
        dy2 = dy * dy;
        if (dx2 + dy2 < r2) {
            if (lbl_805425D8 == ((f32*)GetPlayerPosition(i))[2]) {
                if (prev == 0) {
                    Actor_PlaySound(self, 0x30009, 0);
                    *(s32*)(self + 0x27c) = 0;
                    *(s32*)(self + 0x274) = i;
                    if (IsPlayerLinked(i) == 1) {
                        *(s32*)(self + 0x274) = GetPlayerLinkTargetIndex(i);
                    }
                }
                *(s32*)(self + 0x270) = 1;
                return *(s32*)(self + 0x244) <= 0 ? *(s32*)(self + 0x268) : -1;
            }
        }
    }
    *(s32*)(self + 0x27c) = 0;
    *(s32*)(self + 0x274) = -1;
    *(s32*)(self + 0x244) = 0;
    return -1;
}

extern const f32 lbl_80542614;
extern const f32 lbl_80542620;
extern u8 sBlockSideOffsetsInit;
static f32 sBlockSideOffsets[8];

/* Finds which sides of the block (+x, -x, +y, -y, 32 units out) have a grounded player at them; a side
   already touched gets a wider radius that grows with +0x260. Opposite sides cancel out. Stores and
   returns the push direction: 0-3 for one side, 4-7 for two adjacent sides, -1 for none. */
extern "C" s32 Block_GetPushDirFromPlayers(u8* self) {
    const f32* tbl;
    s32 sideBit;
    s32 side;
    s32 prevSides;
    s32 player;
    s32 wasTouching;
    f32 x;
    f32 y;
    f32 radiusSq;
    f32 dx;
    f32 dy;
    f32 dxSq;
    f32 dySq;
    f32* playerPos;
    s32 idx;

    if (!*(s8*)&sBlockSideOffsetsInit) {
        sBlockSideOffsets[0] = 32.0f;
        sBlockSideOffsets[1] = 0.0f;
        sBlockSideOffsets[2] = -32.0f;
        sBlockSideOffsets[3] = 0.0f;
        sBlockSideOffsets[4] = 0.0f;
        sBlockSideOffsets[5] = 32.0f;
        sBlockSideOffsets[6] = 0.0f;
        sBlockSideOffsets[7] = -32.0f;
        sBlockSideOffsetsInit = 1;
    }

    prevSides = *(s32*)(self + 0x270);
    *(s32*)(self + 0x270) = 0;
    for (player = 0; player < 4; player++) {
        if (IsPlayerLinked(player) == 1 && GetPlayerFormation(player) == 5) {
            continue;
        }
        for (side = 0; side < 4; side++) {
            sideBit = 1 << side;
            x = sBlockSideOffsets[side*2];
            y = sBlockSideOffsets[side*2+1];
            x += *(f32*)(self + 0xc);
            y += *(f32*)(self + 0x10);
            radiusSq = lbl_80542618;
            wasTouching = prevSides & sideBit;
            if (wasTouching != 0) {
                radiusSq = lbl_8054261C + (f32)*(s32*)(self + 0x260);
                radiusSq = radiusSq * radiusSq;
            }
            playerPos = (f32*)GetPlayerPosition(player);
            dx = x - playerPos[0];
            dy = y - playerPos[1];
            dxSq = dx * dx;
            dySq = dy * dy;
            if (dxSq + dySq < radiusSq) {
                if (0.0f == ((f32*)GetPlayerPosition(player))[2]) {
                    if (wasTouching == 0) {
                        Actor_PlaySound(self, 0x30009, 0);
                    }
                    *(s32*)(self + 0x270) |= sideBit;
                }
            }
        }
    }

    prevSides = *(s32*)(self + 0x270);
    if ((prevSides & 1) && ((prevSides >> 1) & 1)) prevSides &= 12;
    if (((prevSides >> 2) & 1) && ((prevSides >> 3) & 1)) prevSides &= 3;
    if (prevSides == 1) {
        *(s32*)(self + 0x268) = 0;
    } else if (prevSides == 2) {
        *(s32*)(self + 0x268) = 1;
    } else if (prevSides == 4) {
        *(s32*)(self + 0x268) = 2;
    } else if (prevSides == 8) {
        *(s32*)(self + 0x268) = 3;
    } else if (prevSides == 5) {
        *(s32*)(self + 0x268) = 4;
    } else if (prevSides == 6) {
        *(s32*)(self + 0x268) = 5;
    } else if (prevSides == 9) {
        *(s32*)(self + 0x268) = 6;
    } else if (prevSides == 10) {
        *(s32*)(self + 0x268) = 7;
    } else {
        *(s32*)(self + 0x268) = -1;
    }
    return *(s32*)(self + 0x268);
}

extern const f32 lbl_80542610;
extern const f32 lbl_80542624;
extern "C" s32 fn_80351020(u8* this_, s32 player);
extern "C" u8 Players_GetField_0x454(s32 i);
extern "C" s32 fn_8022CCAC(s32 i);
extern "C" u8 fn_8022F478(s32 i);
extern "C" s32 GetPlayerLinkTargetIndex(s32 i);
extern "C" s32 GetPlayerFormation(s32 i);
extern "C" u8 fn_80235580(s32 i);
extern "C" s32 GetPlayerRoom(s32);
extern "C" void fn_8023DEDC(s32,const JGeometry::TVec3<f32>*);
extern "C" void fn_8022CB94(s32);
static inline f32 enemyDistance2(const JGeometry::TVec2<f32>& a, const JGeometry::TVec2<f32>& b) {
    f32 bx = b.x;
    f32 dx = a.x - bx;
    f32 dy = a.y - b.y;
    f32 xx = dx * dx;
    f32 yy = dy * dy;
    return xx + yy;
}
extern "C" s32 fn_80350974(u8* self) {
    s32 flag;
    s32 cnt;
    JGeometry::TVec2<f32>* pos;
    s32 i;
    s32 j;
    s32 k;
    JGeometry::TVec3<f32> tmp;

    self[0x283] = 0;
    self[0x284] = 0;
    self[0x285] = 0;
    self[0x286] = 0;
    if (*(s32*)(self + 0x230) == 7) {
        return 0;
    }
    flag = 0;
    cnt = 0;
    tmp.z = lbl_805425D8;
    tmp.y = lbl_805425D8;
    tmp.x = lbl_805425D8;

    for (i = 0; i < 4; i++) {
        if (*(s32*)(self + 0x258) == 4) {
            f32 sv0 = *(f32*)(self + 0x80);
            f32 sv1 = *(f32*)(self + 0x84);
            f32 sv2 = *(f32*)(self + 0x88);
            f32 sv3 = *(f32*)(self + 0x8c);
            for (j = 0; j < 4; j++) {
                f32* p = (f32*)&sSquareEdgeBoxes[j];
                *(f32*)(self + 0x80) = p[0];
                *(f32*)(self + 0x84) = p[1];
                *(f32*)(self + 0x88) = p[2];
                *(f32*)(self + 0x8c) = p[3];
                u8 hit = ((u8 (*)(u8*, s32))fn_80351020)(self, i);
                self[i + 0x283] = hit;
                if (hit == 1 && *(f32*)((u8*)GetPlayerPosition(i) + 8) <= lbl_805425D8) {
                    cnt++;
                    break;
                }
            }
            *(f32*)(self + 0x80) = sv0;
            *(f32*)(self + 0x84) = sv1;
            *(f32*)(self + 0x88) = sv2;
            *(f32*)(self + 0x8c) = sv3;
        } else if (*(s32*)(self + 0x258) >= 0x10 && *(s32*)(self + 0x258) <= 0x14) {
            f32 sv0 = *(f32*)(self + 0x80);
            f32 sv1 = *(f32*)(self + 0x84);
            f32 sv2 = *(f32*)(self + 0x88);
            f32 sv3 = *(f32*)(self + 0x8c);
            for (k = 0; k < 2; k++) {
                f32* p = (f32*)((u8*)sShapeBoxPairs + (*(s32*)(self + 0x258) - 0x10) * 0x20 + k * 16);
                *(f32*)(self + 0x80) = p[0];
                *(f32*)(self + 0x84) = p[1];
                *(f32*)(self + 0x88) = p[2];
                *(f32*)(self + 0x8c) = p[3];
                u8 hit = ((u8 (*)(u8*, s32))fn_80351020)(self, i);
                self[i + 0x283] = hit;
                if (hit == 1 && *(f32*)((u8*)GetPlayerPosition(i) + 8) <= lbl_805425D8) {
                    cnt++;
                    break;
                }
            }
            *(f32*)(self + 0x80) = sv0;
            *(f32*)(self + 0x84) = sv1;
            *(f32*)(self + 0x88) = sv2;
            *(f32*)(self + 0x8c) = sv3;
        } else if (*(s32*)(self + 0x258) >= 6 && *(s32*)(self + 0x258) <= 9) {
            u8 hit = ((u8 (*)(u8*, s32))fn_80351020)(self, i);
            self[i + 0x283] = hit;
            if (i == *(s32*)(self + 0x258) - 6) {
                self[0x280] = hit;
            }
        } else {
            u8 hit = ((u8 (*)(u8*, s32))fn_80351020)(self, i);
            self[i + 0x283] = hit;
            if (hit == 1 && *(f32*)((u8*)GetPlayerPosition(i) + 8) <= lbl_805425D8) {
                cnt++;
            }
        }
    }

    if (*(s32*)(self + 0x258) >= 6 && *(s32*)(self + 0x258) <= 9) {
        tmp = *(JGeometry::TVec3<f32>*)(self + 0x3c);
    } else if (*(s32*)(self + 0x230) == 1 || *(s32*)(self + 0x230) == 3 ||
               ((*(s32*)(self + 0x258) == 5 || *(s32*)(self + 0x258) == 0xc) && PSVECMag((Vec*)(self + 0x3c)) > lbl_805425D8)) {
        tmp = *(JGeometry::TVec3<f32>*)(self + 0x3c);
    } else if (*(s32*)(self + 0x230) == 5) {
        tmp.y = lbl_80542610;
    } else if (*(s32*)(self + 0x230) == 6) {
        tmp.y = lbl_80542624;
    }

    for (s32 player = 0; player < 4; player++) {
        if (self[player + 0x283] == 1) {
            if ((u8)Players_GetField_0x454(player) == 1 || (u8)fn_8022CCAC(player) == 1) {
                flag = 1;
            }
        }
    }

    if (*(s32*)(self + 0x258) == 5 && cnt == 0 &&
        enemyDistance2(*(pos = (JGeometry::TVec2<f32>*)(self+0xc)), *(JGeometry::TVec2<f32>*)(self+0x24)) > lbl_8054261C) {
            *(s32*)(self + 0x250) += 1;
            if (*(s32*)(self + 0x250) > 0xf0) {
                i = *(s32*)(self + 4);
                if (i >= 8) {
                    Actor_CreateByID(GetActorPool(), 0x4b4d5249, i, self + 0xc, 0x83, -1, -1);
                    *(f32*)(self + 0x28c) = lbl_805425F0;
                } else {
                    SpawnParticleEffect(i, pos, 0x503, 1, lbl_805425E8, 0, 0, 0, 1);
                }

                *(JGeometry::TVec3<f32>*)(self + 0xc) = *(JGeometry::TVec3<f32>*)(self + 0x24);
                *(f32*)(self + 0x28c) = lbl_805425D8;
                i = *(s32*)(self + 4);
                if (i >= 8) {
                    Actor_CreateByID(GetActorPool(), 0x4b4d5249, i, self + 0xc, 0x83, -1, -1);
                    *(f32*)(self + 0x28c) = lbl_805425F0;
                } else {
                    SpawnParticleEffect(i, self + 0xc, 0x503, 1, lbl_805425E8, 0, 0, 0, 1);
                }
                Actor_PlaySound(self, 0x30003, 0);
            }
    } else {
        *(s32*)(self + 0x250) = 0;
    }
    self[0x288] = flag;
    if (self[0x289] == 1) {
        for (s32 player = 0; player < 4; player++) {
            if (self[player + 0x283] == 0 &&
                (u16)getMapCellType(GetPlayerPosition(player), GetPlayerRoom(player)) == 0) {
                self[0x289] = 0;
                break;
            }
        }
    }
    for (s32 player = 0; player < 4; player++) {
        if (self[player + 0x283] == 1 && *(f32*)((u8*)GetPlayerPosition(player) + 8) <= lbl_805425D8 && self[0x288] == 0 &&
            (tmp.squared() <= lbl_80542614 * *(f32*)__float_epsilon) != true) {
            if ((u8)fn_8022F478(player) != 0) {
                if (self[GetPlayerLinkTargetIndex(player) + 0x283] != 1 || (GetPlayerFormation(player) != 5 && GetPlayerFormation(player) != 4)) {
                    if (fn_80235580(player) != 1) continue;
                }
            }
            if (self[0x289] == 1 && *(s32*)(self + 0x258) != 5 && *(s32*)(self + 0x258) != 0xc &&
                !(*(s32*)(self + 0x258) >= 6 && *(s32*)(self + 0x258) <= 9)) {
                fn_8023DEDC(player, &tmp);
            } else {
                fn_8023DEDC(player, &tmp);
                for (j = 0; j < 3; j++) fn_8022CB94(player);
            }
        }
    }
    return cnt;
}

extern const f32 lbl_80542628;
extern const f32 lbl_8054262C;
extern "C" s32 GetPlayerRoom(s32 player);
extern "C" void Players_GetCollisionProbePosition(s32 player, s32 idx, JGeometry::TVec3<f32>* out);
extern "C" void Players_MarkPlatformContact(s32 player);
extern const f32 lbl_80542600;
extern const f32 lbl_80542604;
static inline f32 tu8034_sqrtf(f32 x) { // same shape as JGeometry::TUtilf::sqrt, on this file's literals
    if (x <= lbl_805425D8) {
        return x;
    }
    f32 y = __frsqrte(x);
    y = lbl_80542600 * y * (lbl_80542604 - (x * (y * y)));
    return x * y;
}
static inline f32 tu8034_length2(const f32 x, const f32 y) {
    f32 xx = x * x;
    f32 yy = y * y;
    f32 sum = xx + yy;
    return tu8034_sqrtf(sum);
}
extern "C" s32 fn_80351020(u8* this_, s32 player) {
    s32 room = *(s32*)(this_ + 4);
    s32 r = GetPlayerRoom(player);
    if (r != room) {
        return 0;
    }
    f32 margin;
    f32 scale;
    f32 zero;
    zero = lbl_805425D8;
    scale = lbl_80542628;
    margin = lbl_8054262C;
    for (s32 i = 0; i < 8; i++) {
        JGeometry::TVec3f pt;
        Players_GetCollisionProbePosition(player, i, &pt);
        pt -= *(JGeometry::TVec3f*)(this_ + 0xc);
        pt.z = zero;
        f32 a = JMath::atanTable_.atan2_(pt.y, pt.x);
        s16 ang = a * scale;
        f32 len = tu8034_sqrtf(pt.x * pt.x + pt.y * pt.y);
        pt.z = zero;
        pt.x = len * JMath::sincosTable_.cosShort(ang);
        pt.y = len * JMath::sincosTable_.sinShort(ang);
        f32 x0, y0, x1, y1;
        x0 = *(f32*)(this_ + 0x80);
        y0 = *(f32*)(this_ + 0x84);
        x1 = *(f32*)(this_ + 0x88);
        y1 = *(f32*)(this_ + 0x8c);
        x0 -= margin;
        y0 -= margin;
        x1 += margin;
        y1 += margin;
        u8 in = 0;
        if (pt.x >= x0 && pt.y >= y0 && pt.x < x1 && pt.y < y1) {
            in = 1;
        }
        if (in) {
            Players_MarkPlatformContact(player);
            return 1;
        }
    }
    return 0;
}

extern "C" void fn_803511F0(u8* self) {
    SpawnParticleEffect(*(s32*)(self + 4), self + 0xc, 0x97, 0, lbl_805425F0, -3, 0, 0, 1);
    SpawnParticleEffect(*(s32*)(self + 4), self + 0xc, 0x98, 0, lbl_805425F0, -3, 0, 0, 1);
    *(s32*)(self + 0x258) = 0xb;
    self[0x282] = 0;
    *(s32*)(self + 0x24c) = 0;
    *(s32*)(self + 0x230) = 7;
    *(s32*)(self + 0x240) = 0xb;
    *(s32*)(self + 0x248) = 0xa;
    *(s32*)(self + 0x274) = -1;
    *(s32*)(self + 0x268) = *(s32*)(self + 0x264);
    f32 dx = *(f32*)(self + 0xc) - *(f32*)(self + 0x24); // offset from start
    f32 dy = *(f32*)(self + 0x10) - *(f32*)(self + 0x28);
    if (tu8034_length2(dx, dy) > lbl_80542608) {
        *(JGeometry::TVec3f*)(self + 0xc) = *(JGeometry::TVec3f*)(self + 0x24);
        s32 kind = *(s32*)(self + 4);
        if (kind >= 8) {
            Actor_CreateByID(GetActorPool(), 0x4b4d5249, kind, self + 0xc, 0x83, -1, -1);
            *(f32*)(self + 0x28c) = lbl_805425F0;
        } else {
            SpawnParticleEffect(kind, self + 0xc, 0x503, 1, lbl_805425E8, 0, 0, 0, 1);
        }
        Actor_PlaySound(self, 0x30003, 0);
    } else {
        *(JGeometry::TVec3f*)(self + 0xc) = *(JGeometry::TVec3f*)(self + 0x24);
    }
    if (*(s32*)(self + 4) < 8) {
        *(f32*)(self + 0x28c) = lbl_805425D8;
    }
}

extern "C" u32 SpawnParticleEffect(u32 owner, void* pos, u16 id, s32 a, f32 f, s32 b, s32 c, s32 d, s32 e);
extern "C" void* GetActorPool(void);
extern "C" void Actor_CreateByID(void* mgr, u32 id, s32 kind, void* pos, s32 a, s32 b, s32 c);
extern "C" void Actor_PlaySound(void* self, u32 id, s32 b);
extern "C" void fn_803513C0(u8* self) {
    s32 kind = *(s32*)(self + 4);
    if (kind >= 8) {
        if (kind >= 8) {
            Actor_CreateByID(GetActorPool(), 0x4b4d5249, kind, self + 0xc, 0x83, -1, -1);
            *(f32*)(self + 0x28c) = 1.0f;
        } else {
            SpawnParticleEffect(kind, self + 0xc, 0x503, 1, 2.0f, 0, 0, 0, 1);
        }
        Actor_PlaySound(self, 0x30003, 0);
    } else {
        SpawnParticleEffect(kind, self + 0xc, 0x459, 0, 1.0f, -3, 0, 0, 1);
        SpawnParticleEffect(*(s32*)(self + 4), self + 0xc, 0x45a, 0, 1.0f, -3, 0, 0, 1);
        SpawnParticleEffect(*(s32*)(self + 4), self + 0xc, 0x45b, 0, 1.0f, -3, 0, 0, 1);
    }
    Actor_PlaySound(self, 0x30065, 0);
    *(s32*)(self + 0x254) = 0x1e;
    *(s32*)(self + 0x258) = 0xc;
    *(s32*)(self + 0x230) = 0;
    *(s32*)(self + 0x240) = 0xa;
}

extern const f32 lbl_80542630;
extern const f32 lbl_80542634;
extern const f32 lbl_80542638;
extern const f32 lbl_8054263C;
extern const f32 lbl_80542640;
extern const f32 lbl_80542644;
extern const f32 lbl_80542648;
extern const f32 lbl_8054264C;
extern const f32 lbl_80542650;
extern const f32 lbl_80542654;
extern const f32 lbl_80542658;
extern "C" s32 ActorPool_FindNextOfType(void* mgr, u32 code, s32 idx);
extern "C" u8* ActorPool_GetByHandle(void* mgr, s32 idx);
extern void* gGameContext;
extern "C" void fn_8035151C(u8* self) {
    s32 st;
    s32 i;
    s32 room;
    u8 flags[4];
    s32 list[4];
    s32 count;
    f32 fv;
    u32 bits;
    JGeometry::TVec3<f32>* pos=(JGeometry::TVec3<f32>*)(self+0xc);

    *(s32*)(self + 0x258) = (*(u32*)(self + 0x90) & 0xf) + ((*(u32*)(self + 0x90) >> 12) & 0xf0);
    *(s32*)(self + 0x260) = (*(u32*)(self + 0x90) >> 4) & 0xf;
    *(s32*)(self + 0x264) = (*(u32*)(self + 0x90) >> 8) & 0xf;
    *(s32*)(self + 0x25c) = (*(u32*)(self + 0x90) >> 12) & 0xf;
    *(s32*)(self + 0x268) = *(s32*)(self + 0x264);
    *(s32*)(self + 0x26c) = 0;
    *(s32*)(self + 0x244) = 0;
    *(s32*)(self + 0x248) = 10;
    *(s32*)(self + 0x254) = 0;
    *(s32*)(self + 0x240) = *(s32*)(self + 0x258);
    *(u8*)(self + 0x287) = (*(u32*)(self + 0x90) >> 24) & 1;
    *(s32*)(self + 0x230) = 0;
    *(s32*)(self + 0x270) = 0;
    *(u8*)(self + 0x280) = 0;
    *(u8*)(self + 0x281) = 1;
    *(s32*)(self + 0x274) = -1;
    *(s32*)(self + 0x27c) = 0;
    *(s32*)(self + 0x250) = 0;
    *(s32*)(self + 0x24c) = 0;
    *(u8*)(self + 0x282) = 0;
    *(u8*)(self + 0x288) = 0;
    *(f32*)(self + 0x290) = lbl_805425D8;
    *(f32*)(self + 0x29c) = lbl_805425D8;
    *(f32*)(self + 0x298) = lbl_805425D8;
    *(f32*)(self + 0x294) = lbl_805425D8;
    *(u8*)(self + 0x283) = 0;
    *(u8*)(self + 0x284) = 0;
    *(u8*)(self + 0x285) = 0;
    *(u8*)(self + 0x286) = 0;
    *(JGeometry::TVec3<f32>*)(self + 0x234) = *pos;

    switch (*(s32*)(self + 0x258)) {
    case 0:
        *(f32*)(self + 0x80) = lbl_80542630;
        *(f32*)(self + 0x84) = lbl_80542630;
        *(f32*)(self + 0x88) = lbl_80542634;
        *(f32*)(self + 0x8c) = lbl_80542634;
        break;
    case 1:
        *(f32*)(self + 0x80) = lbl_80542638;
        *(f32*)(self + 0x84) = lbl_80542638;
        *(f32*)(self + 0x88) = lbl_8054263C;
        *(f32*)(self + 0x8c) = lbl_8054263C;
        break;
    case 2:
        *(f32*)(self + 0x80) = lbl_80542638;
        *(f32*)(self + 0x84) = lbl_80542630;
        *(f32*)(self + 0x88) = lbl_8054263C;
        *(f32*)(self + 0x8c) = lbl_80542634;
        break;
    case 3:
        *(f32*)(self + 0x80) = lbl_80542630;
        *(f32*)(self + 0x84) = lbl_80542638;
        *(f32*)(self + 0x88) = lbl_80542634;
        *(f32*)(self + 0x8c) = lbl_8054263C;
        break;
    case 4:
        *(f32*)(self + 0x80) = lbl_80542630;
        *(f32*)(self + 0x84) = lbl_80542630;
        *(f32*)(self + 0x88) = lbl_80542634;
        *(f32*)(self + 0x8c) = lbl_80542634;
        break;
    case 5:
        *(f32*)(self + 0x80) = lbl_80542640;
        *(f32*)(self + 0x84) = lbl_80542640;
        *(f32*)(self + 0x88) = lbl_80542644;
        *(f32*)(self + 0x8c) = lbl_80542644;
        break;
    case 6:
    case 7:
    case 8:
    case 9:
        *(f32*)(self + 0x80) = lbl_80542648;
        *(f32*)(self + 0x84) = lbl_80542648;
        *(f32*)(self + 0x88) = lbl_8054264C;
        *(f32*)(self + 0x8c) = lbl_8054264C;
        break;
    case 10:
        *(f32*)(self + 0x80) = lbl_80542648;
        *(f32*)(self + 0x84) = lbl_80542648;
        *(f32*)(self + 0x88) = lbl_8054264C;
        *(f32*)(self + 0x8c) = lbl_8054264C;
        flags[0] = 1;
        flags[1] = 1;
        flags[2] = 1;
        flags[3] = 1;
        count = 0;
        i = -1;
        for (;;) {
            if(count>=4) break;
            i = ActorPool_FindNextOfType(GetActorPool(), 0x4f424c46, i);
            if (i < 0) {
                break;
            }
            if (i != *(s32*)(self + 0x198)) {
                u8* e = ActorPool_GetByHandle(GetActorPool(), i);
                if (e != 0) {
                    st = *(s32*)(e + 0x258);
                    if (*(s32*)(self+4) != *(s32*)(e+4)) continue;
                    if (st >= 6 && st <= 9 && flags[st - 6] == 1) {
                        count++;
                        flags[st - 6] = 0;
                    }
                }
            }
        }
        if(count>=4 || count==0) {
            *(s32*)(self+0x258)=(s32)(lbl_80542650*((JMath::TRandom_fast_*)((u8*)gGameContext+GAME_RNG_SEED))->get_ufloat_1())+6;
        } else {
            s32* out=list;
            s32 j;
            int available=0;
            for(j=0;j<4;j++) {
                if(flags[j]==1) { *out++=j; available++; }
            }
            *(s32*)(self+0x258)=list[(s32)((f32)available*((JMath::TRandom_fast_*)((u8*)gGameContext+GAME_RNG_SEED))->get_ufloat_1())]+6;
        }
        *(s32*)(self+0x240)=*(s32*)(self+0x258);
        break;
    case 11:
        *(f32*)(self + 0x80) = lbl_80542654;
        *(f32*)(self + 0x84) = lbl_80542654;
        *(f32*)(self + 0x88) = lbl_80542658;
        *(f32*)(self + 0x8c) = lbl_80542658;
        *(f32*)(self + 0x60) = lbl_80542654;
        *(f32*)(self + 0x64) = lbl_80542654;
        *(f32*)(self + 0x68) = lbl_80542658;
        *(f32*)(self + 0x6c) = lbl_80542658;
        *(s32*)(self + 0x230) = 7;
        break;
    case 12:
        *(f32*)(self + 0x80) = lbl_80542654;
        *(f32*)(self + 0x84) = lbl_80542654;
        *(f32*)(self + 0x88) = lbl_80542658;
        *(f32*)(self + 0x8c) = lbl_80542658;
        *(f32*)(self + 0x60) = lbl_80542654;
        *(f32*)(self + 0x64) = lbl_80542654;
        *(f32*)(self + 0x68) = lbl_80542658;
        *(f32*)(self + 0x6c) = lbl_80542658;
        *(s32*)(self + 0x240) = 10;
        room=*(s32*)(self+4);
        if(room>=8) {
            if(room>=8) {
                Actor_CreateByID(GetActorPool(),0x4b4d5249,room,self+0xc,0x83,-1,-1);
                *(f32*)(self+0x28c)=lbl_805425F0;
            } else {
                SpawnParticleEffect(room,self+0xc,0x503,1,lbl_805425E8,0,0,0,1);
            }
            Actor_PlaySound(self,0x30003,0);
        } else {
            SpawnParticleEffect(room,self+0xc,0x459,0,lbl_805425F0,-3,0,0,1);
            SpawnParticleEffect(*(s32*)(self+4),self+0xc,0x45a,0,lbl_805425F0,-3,0,0,1);
            SpawnParticleEffect(*(s32*)(self+4),self+0xc,0x45b,0,lbl_805425F0,-3,0,0,1);
        }
        Actor_PlaySound(self,0x30065,0);
        *(s32*)(self+0x254)=30;
        *(s32*)(self+0x258)=12;
        *(s32*)(self+0x230)=0;
        *(s32*)(self+0x240)=10;
        break;
    case 13: case 14: case 15:
        break;
    case 16:
    case 17:
        *(f32*)(self + 0x80) = lbl_80542638;
        *(f32*)(self + 0x84) = lbl_80542654;
        *(f32*)(self + 0x88) = lbl_8054263C;
        *(f32*)(self + 0x8c) = lbl_80542658;
        *(s32*)(self + 0x240) = *(s32*)(self + 0x258) - 3;
        break;
    case 18:
    case 19:
        *(f32*)(self + 0x80) = lbl_80542654;
        *(f32*)(self + 0x84) = lbl_80542638;
        *(f32*)(self + 0x88) = lbl_80542658;
        *(f32*)(self + 0x8c) = lbl_8054263C;
        *(s32*)(self + 0x240) = *(s32*)(self + 0x258) - 3;
        break;
    case 20:
        *(f32*)(self + 0x80) = lbl_80542638;
        *(f32*)(self + 0x84) = lbl_80542654;
        *(f32*)(self + 0x88) = lbl_8054263C;
        *(f32*)(self + 0x8c) = lbl_80542658;
        *(s32*)(self + 0x240) = 0xe;
        break;
    }
    *(f32*)(self+0x28c)=lbl_805425F0;
    switch(*(s32*)(self+0x25c)) {
    case 2:
        *(s32*)(self+0x230)=4;
        *(f32*)(self+0x28c)=lbl_805425D8;
        break;
    default: break;
    }
}

extern "C" const f32 lbl_80542630;
extern "C" const f32 lbl_80542634;
extern "C" const f32 lbl_8054265C;
extern "C" const f32 lbl_80542660;
extern "C" const f32 lbl_80542664;
extern "C" const f32 lbl_80542668;
extern "C" const f32 lbl_8054266C;
extern "C" const f32 lbl_80542670;
extern "C" const f32 lbl_80542674;
extern "C" const f32 lbl_80542678;
extern "C" const f32 lbl_8054267C;
extern "C" char memPool___58JASPoolAllocObject_MultiThreaded_Q28JASTrack11TChannelMgr[];
extern "C" void __dt__50JASMemPool_MultiThreaded_Q28JASTrack11TChannelMgrFv(void*);
extern "C" char __init__memPool___58JASPoolAllocObject_MultiThreaded_Q28JASTrack11TChannelMgr;
extern "C" char memPool___43JASPoolAllocObject_MultiThreaded_8JASTrack[];
extern "C" void __dt__35JASMemPool_MultiThreaded_8JASTrackFv(void*);
extern "C" char __init__memPool___43JASPoolAllocObject_MultiThreaded_8JASTrack;
extern "C" char memPool___46JASPoolAllocObject_MultiThreaded_10JASChannel[];
extern "C" void __dt__38JASMemPool_MultiThreaded_10JASChannelFv(void*);
extern "C" char __init__memPool___46JASPoolAllocObject_MultiThreaded_10JASChannel;
extern "C" char memPool___37JASPoolAllocObject_15JASPoolObj3_FSA[];
extern "C" void __dt__29JASMemPool_15JASPoolObj3_FSAFv(void*);
extern "C" char __init__memPool___37JASPoolAllocObject_15JASPoolObj3_FSA;
extern "C" char memPool___37JASPoolAllocObject_15JASPoolObj4_FSA[];
extern "C" void __dt__29JASMemPool_15JASPoolObj4_FSAFv(void*);
extern "C" char __init__memPool___37JASPoolAllocObject_15JASPoolObj4_FSA;
extern "C" char memPool___30JASPoolAllocObject_9JAIStream[];
extern "C" void __dt__22JASMemPool_9JAIStreamFv(void*);
extern "C" char __init__memPool___30JASPoolAllocObject_9JAIStream;
extern "C" char memPool___35JASPoolAllocObject_13JAISoundChild[];
extern "C" void __dt__27JASMemPool_13JAISoundChildFv(void*);
extern "C" char __init__memPool___35JASPoolAllocObject_13JAISoundChild;
extern "C" char memPool___27JASPoolAllocObject_6JAISeq[];
extern "C" void __dt__19JASMemPool_6JAISeqFv(void*);
extern "C" char __init__memPool___27JASPoolAllocObject_6JAISeq;
extern "C" char memPool___26JASPoolAllocObject_5JAISe[];
extern "C" void __dt__18JASMemPool_5JAISeFv(void*);
extern "C" char __init__memPool___26JASPoolAllocObject_5JAISe;
extern "C" void __ct__17JASGenericMemPoolFv(void*);
extern "C" void __register_global_object(void*, void (*)(void*), void*);
extern "C" const f32 lbl_8054261C;
extern "C" const f32 lbl_805425D8;
#include "JSystem/JAudio/JASFakeMatchFSA.h"
