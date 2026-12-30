#define Vec SDKVec
#define PSMTXIdentity SDK_PSMTXIdentity
#include "Game/RegionalOffsets.h"
#include "JSystem/JGeometry/Vec.h"
#undef PSMTXIdentity
#undef Vec
#include "Game/Actor.h"
#include "Game/SinitPoolChain.h"
#include "Game/ItemBase.h"
#include "JSystem/JGeometry/Box.h"


extern "C" char lbl_804AB464[];
struct TVec3fAdd {
    f32 x, y, z;
    TVec3fAdd& operator+=(const TVec3fAdd& o) {
        x += o.x;
        y += o.y;
        z += o.z;
        return *this;
    }
};
extern "C" void __dt__5ActorFv(Actor*, s32);
extern "C" u8 Actor_ResolveTerrainCollision(Actor* a, f32* out, u32 c);
extern "C" void* GetAreaManager(void);
extern const f32 lbl_80541BC8;
extern const f64 lbl_80541BD8;
extern const f32 lbl_80541BE0;
extern const f32 lbl_80541BE4;
extern const f32 lbl_80541BE8;
extern const f32 lbl_80541BEC;
extern const f32 lbl_80541BF0;
static inline void turtleReflect(Actor* a) {
    u8* p = (u8*)a;
    if (*(f32*)(p + 0x234) > 0.0f) {
        if (a->field_3C.x > 0.0f) a->field_3C.x = -a->field_3C.x;
        else *(f32*)(p + 0x234) = -*(f32*)(p + 0x234);
    } else {
        if (a->field_3C.x > 0.0f) *(f32*)(p + 0x234) = -*(f32*)(p + 0x234);
        else a->field_3C.x = -a->field_3C.x;
    }
}
extern "C" Actor* fn_8032500C(Actor* p, s16 n) {
    if (p != 0) {
        *(void**)p = lbl_804AB464;
        __dt__5ActorFv(p, 0);
        if (n > 0) {
            operator delete(p);
        }
    }
    return p;
}

// Advances the turtle and reflects or redirects its movement when it hits room geometry.
extern "C" void fn_8032506C(Actor* turtle) {
    u8* turtleBytes = (u8*)turtle;
    f32 collisionDelta[3];
    JGeometry::TVec3f primaryXStep;
    JGeometry::TVec3f secondaryYStep;
    JGeometry::TVec3f primaryYStep;
    JGeometry::TVec3f secondaryXStep;
    s32 room = turtle->mRoom;
    u8* roomFlagsBase = (u8*)GetAreaManager() + 0x10000;
    if (roomFlagsBase[room + 0x31df] == 0) {
        *(JGeometry::TVec3f*)&turtle->mPos += *(JGeometry::TVec3f*)&turtle->mVel;
        if (Actor_ResolveTerrainCollision(turtle, collisionDelta, 0) != 1) return;
        if (0.0f != collisionDelta[0]) {
            if (turtleBytes[0x275] != 0) {
                turtle->mVel.x *= lbl_80541BD8;
                turtle->mVel.y = -turtle->mVel.x;
                turtleBytes[0x275] = 0;
            } else {
                turtle->mVel.x = -turtle->mVel.x;
            }
        } else {
            if (turtleBytes[0x275] != 0) {
                turtle->mVel.y *= lbl_80541BD8;
                turtle->mVel.x = turtle->mVel.y;
                turtleBytes[0x275] = 0;
            } else {
                turtle->mVel.y = -turtle->mVel.y;
            }
        }
        return;
    }
    if (turtleBytes[0x276] == 1) {
        if (*(s32*)(turtleBytes + 0x260) != 1) return;
        primaryXStep.set(turtle->mVel.x, 0.0f, 0.0f);
        *(JGeometry::TVec3f*)&turtle->mPos += primaryXStep;
        if (Actor_ResolveTerrainCollision(turtle, 0, 0)) {
            turtleReflect(turtle);
            turtle->mVel.y = 0.0f;
            turtleBytes[0x276] = 0;
        }
        if (turtleBytes[0x276] == 1) {
            turtle->mVel.y += *(f32*)(turtleBytes + 0x234);
            secondaryYStep.set(0.0f, turtle->mVel.y, 0.0f);
            *(JGeometry::TVec3f*)&turtle->mPos += secondaryYStep;
            if (Actor_ResolveTerrainCollision(turtle, 0, 0)) {
                turtle->mVel.y = 0.0f;
                turtleBytes[0x277] = 0;
                return;
            }
            if (*(s32*)(turtleBytes + 0x24c) <= 0 && turtleBytes[0x277] == 0) {
                if (turtle->mVel.x < 0.0f) {
                    if (*(f32*)(turtleBytes + 0x234) > 0.0f) turtle->mVel.x = -turtle->mVel.x;
                    turtle->mVel.y = lbl_80541BE0;
                    if (*(s32*)(turtleBytes + 0x270) == 1) *(f32*)(turtleBytes + 0x234) = lbl_80541BE4;
                    else *(f32*)(turtleBytes + 0x234) = lbl_80541BE8;
                } else {
                    if (*(f32*)(turtleBytes + 0x234) < 0.0f) turtle->mVel.x = -turtle->mVel.x;
                    turtle->mVel.y = 0.0f;
                    if (*(s32*)(turtleBytes + 0x270) == 1) *(f32*)(turtleBytes + 0x234) = lbl_80541BEC;
                    else *(f32*)(turtleBytes + 0x234) = lbl_80541BF0;
                }
                turtleBytes[0x276] = 0;
            }
        }
    } else {
        if (*(s32*)(turtleBytes + 0x260) != 1) return;
        primaryYStep.set(0.0f, turtle->mVel.x, 0.0f);
        *(JGeometry::TVec3f*)&turtle->mPos += primaryYStep;
        if (Actor_ResolveTerrainCollision(turtle, 0, 0)) {
            turtleReflect(turtle);
            turtle->mVel.y = 0.0f;
            turtleBytes[0x276] = 1;
        }
        if (turtleBytes[0x276] == 0) {
            turtle->mVel.y += *(f32*)(turtleBytes + 0x234);
            secondaryXStep.set(turtle->mVel.y, 0.0f, 0.0f);
            *(JGeometry::TVec3f*)&turtle->mPos += secondaryXStep;
            if (Actor_ResolveTerrainCollision(turtle, 0, 0)) {
                turtle->mVel.y = 0.0f;
                return;
            }
            if (turtle->mVel.x < 0.0f) {
                if (*(f32*)(turtleBytes + 0x234) > 0.0f) turtle->mVel.x = -turtle->mVel.x;
                turtle->mVel.y = 0.0f;
                if (*(s32*)(turtleBytes + 0x270) == 1) *(f32*)(turtleBytes + 0x234) = lbl_80541BE4;
                else *(f32*)(turtleBytes + 0x234) = lbl_80541BE8;
            } else {
                if (*(f32*)(turtleBytes + 0x234) < 0.0f) turtle->mVel.x = -turtle->mVel.x;
                turtle->mVel.y = 0.0f;
                if (*(s32*)(turtleBytes + 0x270) == 1) *(f32*)(turtleBytes + 0x234) = lbl_80541BEC;
                else *(f32*)(turtleBytes + 0x234) = lbl_80541BF0;
            }
            turtleBytes[0x276] = 1;
        }
    }
}

extern "C" void* fn_8020D58C(void);
extern "C" u8 fn_8020D6AC(void* entry, s32 a, f32* b, s32 d, s32 e);
extern "C" u16 getMapCellType(s32 a, s32 b);
extern "C" u16 getMapTileId(s32 a, s32 b);
extern "C" void* GetAreaManager(void);
extern "C" void* lbl_8053AC98;
extern "C" void fn_8029EDB8(void*, void*, s32, s32, void*);
extern "C" u8 TryPlayerPickUpActor(s32 a, s32 b, s32 c, s32 d);
extern "C" u8 Player_IsEnabled(s32 a);
extern "C" u8 fn_80239C00(s32 a, f32* b, s32 c);
extern "C" s32 fn_801A4F5C(s32 a, f32* b, f32* c);
extern "C" u8 fn_801F305C(Actor* a);
extern "C" void* GetPlayerPos(s32 a);
extern "C" s32 GetPlayerRoom(s32 a);
extern "C" void AreaManager_ShakeRoom(void* a, s32 b, s32 c, f32 d, f32 e);
extern "C" void fn_80134DE4(void* a, s32 b, s32 c);
extern "C" u8 Actor_HitOverlappingPlayers(Actor* a, s32 b, s32 c, s32 d);
extern "C" void fn_801F2B20(Actor* a, s32 b);
extern "C" void Actor_PlaySound(Actor* a, s32 b, s32 c);
extern "C" void fn_80236074(s32 a, s32 b, s32 c);
extern "C" void SpawnParticleEffect(u32 a, Vec* b, f32 c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 i);
extern "C" void* gGameContext;
extern "C" u32 lbl_804AB440[];
struct JMathSinCos { f32 sin; f32 cos; };
extern "C" JMathSinCos sincosTable___5JMath[];

static inline f32 rand01() {
    u32* s = (u32*)((u8*)gGameContext + GAME_RNG_SEED);
    *s = *s * 0x19660du + 0x3c6ef35fu;
    u32 a = (*s >> 9) | 0x3f800000u;
    return *(f32*)&a - 1.0f;
}
extern "C" u32 fn_80325548(Actor* a, s32 b, s32 c) {
    s32 region = a->field_198;
    u8* base = static_cast<u8*>(fn_8020D58C());
    if (fn_8020D6AC(base + base[1] * 0x784 + 4, b, reinterpret_cast<f32*>(c), region, 0) != 0) {
        return 1;
    }
    s32 kind = getMapCellType(c, b);
    s32 sub = getMapTileId(c, b);
    if (kind == 0x20) {
        return 1;
    }
    if (sub == 0x230 || sub == 0x231) {
        return 0;
    }
    if (kind != 0x0 && kind != 0x4 && kind != 0x5 && kind != 0x6 && kind != 0x7 && kind != 0x2 &&
        kind != 0x50 && kind != 0xe && kind != 0xc && kind != 0x27 && kind != 0x28 && kind != 0x29 &&
        kind != 0x2a && kind != 0x2b && kind != 0x2c && kind != 0x2d && kind != 0x2e && kind != 0x2f &&
        kind != 0xd && kind != 0x39 && kind != 0x3a && kind != 0x3b && kind != 0x4c && kind != 0x4d &&
        kind != 0x4e && kind != 0x4f && kind != 0x24) {
        if (sub == 0x3a) {
            return 0;
        }
        if (kind == 0x25) {
            return static_cast<u8*>(GetAreaManager())[0x171] == 0;
        }
        if (kind == 0x26) {
            return static_cast<u8*>(GetAreaManager())[0x171] == 1;
        }
        if (kind != 0x22 || static_cast<u8*>(GetAreaManager())[0x170] == 1) {
            return 1;
        }
    }
    return 0;
}

extern "C" char sEnemyBoth2SobName[];
extern "C" void Actor_DrawSprite(Actor* a, void* p2, s32 id, DrawRec* rec, s32 p5, f32 f6, f32 f7);
extern "C" void Actor_SyncSpriteToGba(void* h, s32 room, void* pos, s32 id, s32 sign, s32 two, s32 minus1, s32 p7, s32 u, s32 zero);
extern "C" s32 GetPlayerDrawSubLayer(s32 a);
extern "C" s32 GetPlayerDrawLayer(s32 a);
extern "C" void PSMTXIdentity(f32 m[12]);
extern "C" double sin(double);
extern "C" double cos(double);
#pragma opt_propagation off
// Draws the turtle from enemy_both2_sob.bin, turned about the Y axis by its spin angle (+0x27c),
// on the TV and on the GBA. While a player carries it (+0xc4, carrier at +0xc8) it is drawn on
// that player's layer; in state 3 (+0x230) it is only shown on the GBA, with a different frame.
extern "C" void Turtle_Draw(Actor* turtle) {
    s32 carried;
    u8* p = (u8*)turtle;
    s32 drawMode;
    DrawRec rec;
    f32 rotation[12];
    f32 angle;
    f32 sinAngle;
    f32 cosAngle;

    carried = 0;
    drawMode = 7;
    if (*(f32*)(p + 0x14) == 0.0f && (s32)getMapCellType((s32)(p + 0xc), *(s32*)(p + 4)) == 0x39) {
        drawMode = 0;
    }
    PSMTXIdentity(rotation);
    angle = *(f32*)(p + 0x27c);
    sinAngle = sin(angle);
    cosAngle = cos(angle);
    rotation[5] = 1.0f;
    rotation[0] = cosAngle;
    rotation[2] = sinAngle;
    rotation[8] = -sinAngle;
    rotation[10] = cosAngle;
    rotation[1] = rotation[4] = rotation[6] = rotation[9] = 0.0f;
    rec.mMatrix = rotation;
    rec.mSubLayer = 1;
    rec.mLayer = 1;
    if (*(s32*)(p + 0x230) == 0) {
        rec.mSubLayer = 0;
        rec.mLayer = 0;
    }
    if (*(u8*)(p + 0xc4) != 0) {
        rec.b20 = 0;
        rec.mSubLayer = GetPlayerDrawSubLayer(*(s32*)(p + 0xc8)) + 1;
        rec.mLayer = GetPlayerDrawLayer(*(s32*)(p + 0xc8));
        carried = 1;
        drawMode = -1;
    }
    if (*(s32*)(p + 0x230) != 3) {
        Actor_DrawSprite((Actor*)p, sEnemyBoth2SobName, *(s32*)(p + 0x250) + 0x8c, &rec, drawMode, 1.0f, 1.0f);
    }
    if (*(s32*)(p + 0x230) != 3) {
        Actor_SyncSpriteToGba(*(void**)(p + 0x198), *(s32*)(p + 4), p + 0xc, *(s32*)(p + 0x250) + 0x8c, 0, 2, -1, 0, 0, 0);
    } else {
        Actor_SyncSpriteToGba(*(void**)(p + 0x198), *(s32*)(p + 4), p + 0xc, *(s32*)(p + 0x250) + 0xe8, 0, 2, -1, carried, 0, 0);
    }
}
#pragma opt_propagation reset
#pragma opt_lifetimes off
extern "C" void fn_80325A30(Actor* a) {
    s32* w = (s32*)a;
    f32* f = (f32*)a;
    u8* b = (u8*)a;
    s32 i;
    s32 j;

    if (w[0x8c] == 1) {
        if (TryPlayerPickUpActor(w[0x9b], w[0x66], 0, 0) == 1) {
            w[0x8c] = 2;
        }
    } else {
        JGeometry::TBox2<f32> box(*(JGeometry::TVec2<f32>*)(f + 0x18), *(JGeometry::TVec2<f32>*)(f + 0x1a));
        JGeometry::TVec2<f32> p2(f[3], f[4]);
        box.addPos(p2);

        if (b[0xc4] != 0) {
            f32* v;
            w[0x98] = 0;
            v = (f32*)GetPlayerPos(w[0x32]);
            f[3] = v[0];
            f[4] = v[1];
            f[5] = v[2];
            w[1] = GetPlayerRoom(w[0x32]);
            w[0x99] = w[0x32];
        } else {
            fn_8032506C(a);
        }

        if (b[0x278] == 1 && w[0x8c] != 3) {
            w[0x8f] = 300;
        }

        switch (w[0x8c]) {
        case 0:
            f[0xf] = 0.0f;
            f[0x10] = 0.0f;
            f[0x11] = 0.0f;
            f[5] = 0.0f;
            for (j = 0; j < 4; j++) {
                if (Player_IsEnabled(j) && fn_80239C00(j, (f32*)&box, w[1]) && TryPlayerPickUpActor(j, w[0x66], 1, 0)) {
                    w[0x96] = 0;
                    w[0x8c] = 2;
                }
            }
            break;
        case 2: {
            u8* base;
            i = w[1];
            base = (u8*)GetAreaManager() + 0x10000;
            if (base[i + 0x31df] == 0) {
                if (b[0xc4] == 0) {
                    if (w[0x98] == 0) {
                        w[0x92] = 30;
                        w[0x98] = 1;
                    }
                    if (w[0x98] == 1) {
                        f[0x11] += -0.15f;
                    }
                }
                if (f[5] < 0.0f && f[0x11] < 0.0f) {
                    f[5] = 0.0f;
                }
                if (f[5] == 0.0f && w[0x92] <= 0) {
                    if (((u8*)gGameContext)[0x7f] == 0 || (w[0x24] & 0xf) == 4 || (w[0x24] & 0xf) == 3) {
                        j = Actor_HitOverlappingPlayers(a, w[0x45], -1, 1);
                    } else {
                        j = Actor_HitOverlappingPlayers(a, 0, -1, 1);
                    }
                    if (j > 0) {
                        for (i = 0; i < 4; i++) {
                            if ((j >> i) & 1) {
                                fn_80236074(i, 100, 0);
                            }
                        }
                    }
                    fn_801F2B20(a, 5);
                }
            } else if (b[0xc4] == 0) {
                if (w[0x98] == 0) {
                    w[0x92] = 10;
                    f[4] = f[4] - f[5];
                    f[5] = 0.0f;
                    f[0x11] = 0.0f;
                    w[0x98] = 1;
                }
                if (b[0x276] == 1) {
                    if (f[0x8d] > 0.0f) {
                        f[0x9f] = 0.0f;
                    } else {
                        f[0x9f] = 3.14159265f;
                    }
                } else {
                    if (f[0x8d] > 0.0f) {
                        f[0x9f] = 4.71238898f;
                    } else {
                        f[0x9f] = 1.57079633f;
                    }
                }
                if (w[0x92] <= 0) {
                    if (((u8*)gGameContext)[0x7f] == 0 || (w[0x24] & 0xf) == 4 || (w[0x24] & 0xf) == 3) {
                        i = Actor_HitOverlappingPlayers(a, w[0x45], -1, 1);
                    } else {
                        i = Actor_HitOverlappingPlayers(a, 0, -1, 1);
                    }
                    if (i > 0) {
                        for (j = 0; j < 4; j++) {
                            if ((i >> j) & 1) {
                                fn_80236074(j, 100, 0);
                            }
                        }
                    }
                }
                fn_801F2B20(a, 5);
            }
            break;
        }
        case 3:
            f[0xf] = 0.0f;
            f[0x10] = 0.0f;
            f[0x11] = 0.0f;
            if (((u8*)gGameContext)[0x7f] == 0 || (w[0x24] & 0xf) == 4 || (w[0x24] & 0xf) == 3) {
                i = Actor_HitOverlappingPlayers(a, w[0x45], -1, 1);
            } else {
                i = Actor_HitOverlappingPlayers(a, 0, -1, 1);
            }
            fn_801F2B20(a, 5);
            if (i > 0) {
                for (j = 0; j < 4; j++) {
                    if ((i >> j) & 1) {
                        fn_80236074(j, 100, 0);
                    }
                }
            }
            if (w[0x8e] == 0) {
                w[0x94] += 1;
                if (w[0x94] > 8) {
                    b[0x11c] = 0;
                }
                w[0x8e] = lbl_804AB440[w[0x94]];
            }
            break;
        }

        if (b[0xc4] == 0 && w[0x8c] != 3 && (w[0x8c] == 0 || w[0x8c] == 2)) {
            u8 hit = 0;
            f32 out2[3];
            if (fn_801A4F5C(w[0x66], (f32*)&box, (f32*)&p2) != 0) {
                hit = 1;
            }
            if (w[0x92] <= 0 && fn_801F305C(a)) {
                hit = 2;
            }
            if (hit != 0 || w[0x42] == 0) {
                ((ItemBase*)a)->v19();
                fn_8029EDB8(lbl_8053AC98, &a->field_0C, 0, w[1], out2);
                w[0x8c] = 3;
            }
        }

        {
            s32 seq[4] = {0, 3, 2, 1};
            if (w[0x8c] != 0 && b[0xc4] == 0 && w[0x8c] != 3 && w[0x8f] % 4 == 0) {
                if (w[0x8f] > 100) {
                    w[0x94] ^= 1;
                } else {
                    w[0x96] = (w[0x96] + 1) % 4;
                    w[0x94] = seq[w[0x96]];
                }
            }
        }
        if (w[0x8c] != 3 && w[0x8f] == 0) {
            f32 out[3];
            ((ItemBase*)a)->v19();
            fn_8029EDB8(lbl_8053AC98, &a->field_0C, 0, w[1], out);
            w[0x8c] = 3;
        }
        if (w[0x8c] != 0 && b[0xc4] == 0) {
            if (w[0x8e] > 0) {
                w[0x8e]--;
            }
            if (w[0x8f] > 0) {
                w[0x8f]--;
            }
            if (w[0x90] > 0) {
                w[0x90]--;
            }
            if (w[0x91] > 0) {
                w[0x91]--;
            }
            if (w[0x92] > 0) {
                w[0x92]--;
            }
            if (w[0x93] > 0) {
                w[0x93]--;
            }
        }
    }
}
extern "C" void* lbl_8053AC98;
extern "C" void fn_8029EDB8(void*, void*, s32, s32, void*);
extern "C" void fn_803261B0(u8* p) {
    struct VObj {
        virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0C();
        virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C();
        virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C();
        virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3C();
        virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4C();
        virtual void v50(); virtual void v54();
    };
    u8 buf[8];
    ((VObj*)p)->v4C();
    fn_8029EDB8(lbl_8053AC98, p + 0xc, 0, *(s32*)(p + 0x4), buf);
    *(s32*)(p + 0x230) = 3;
}

// Blows the turtle up: stops it, widens its hit box to 32x32, shakes the room, hits the
// players caught in the blast (Actor_HitOverlappingPlayers returns them as a bit mask), spawns the explosion
// effects and sound, and an extra effect and sound on tile types 0x0D, 0x39 and 0x3B.
extern "C" void Turtle_Explode(Actor* turtle) {
    s32 hitPlayers;
    s32 i;
    s32 cellType;

    turtle->field_3C.x = 0.0f;
    turtle->field_3C.y = 0.0f;
    turtle->field_3C.z = 0.0f;
    turtle->field_0C.z = 0.0f;
    turtle->field_B0 = 0;
    turtle->field_60 = -16.0f;
    turtle->field_64 = -16.0f;
    turtle->field_68 = 16.0f;
    turtle->field_6C = 16.0f;
    AreaManager_ShakeRoom(GetAreaManager(), turtle->field_04, 0, 4.0f, 0.0f);
    fn_80134DE4(gGameContext, 1, 0);
    if (((u8*)gGameContext)[0x7f] == 0 || ((s32)turtle->field_90 & 0xf) == 4 || ((s32)turtle->field_90 & 0xf) == 3) {
        hitPlayers = Actor_HitOverlappingPlayers(turtle, turtle->field_114, -1, 1);
    } else {
        hitPlayers = Actor_HitOverlappingPlayers(turtle, 0, -1, 1);
    }
    *(s32*)((u8*)turtle + 0x250) = 0;
    *(u32*)((u8*)turtle + 0x238) = lbl_804AB440[*(s32*)((u8*)turtle + 0x250)];
    fn_801F2B20(turtle, 5);
    if (hitPlayers > 0) {
        i = 0;
        do {
            if (((hitPlayers >> i) & 1) != 0) {
                fn_80236074(i, 100, 0);
            }
            i++;
        } while (i < 4);
    }
    SpawnParticleEffect(turtle->field_04, &turtle->field_0C, 1.0f, 0x59, 1, 1, 0, 0, 1);
    SpawnParticleEffect(turtle->field_04, &turtle->field_0C, 1.0f, 0x5a, 1, 1, 0, 0, 1);
    SpawnParticleEffect(turtle->field_04, &turtle->field_0C, 1.0f, 0x5b, 1, 1, 0, 0, 1);
    Actor_PlaySound(turtle, 0x30001, 0);
    cellType = (u16)getMapCellType(reinterpret_cast<s32>(&turtle->field_0C), turtle->field_04);
    if (cellType == 0x39 || cellType == 0xd || cellType == 0x3b) {
        SpawnParticleEffect(turtle->field_04, &turtle->field_0C, 1.0f, 0x4f3, -1, 1, 0, 0, 1);
        SpawnParticleEffect(turtle->field_04, &turtle->field_0C, 1.0f, 0x4f4, 0, 0, 0, 0, 1);
        SpawnParticleEffect(turtle->field_04, &turtle->field_0C, 1.0f, 0x4f5, 0, 0, 0, 0, 1);
        SpawnParticleEffect(turtle->field_04, &turtle->field_0C, 1.0f, 0x4f6, 0, 0, 0, 0, 1);
        Actor_PlaySound(turtle, 0x30022, 0);
    }
}

extern "C" void Players_SetGroupHoldMode(s32 a, s32 b);
extern "C" u8 TryPlayerPickUpActor(s32 a, s32 b, s32 c, s32 d);
// Initializes collision bounds and selects the actor's initial movement from its spawn parameters.
extern "C" void fn_803264C0(Actor* actor) {
    u8* actorBytes = (u8*)actor;
    f32 launchSpeed = 2.5f;
    *(s32*)(actorBytes + 0x26c) = (actor->field_90 >> 16) & 3;
    actor->field_60 = -8.0f;
    actor->field_64 = -8.0f;
    actor->field_68 = 8.0f;
    actor->field_6C = 8.0f;
    *(f32*)(actorBytes + 0x80) = -7.0f;
    *(f32*)(actorBytes + 0x84) = -4.0f;
    actor->field_88 = 7.0f;
    actor->field_8C = 7.0f;
    *(s32*)(actorBytes + 0x250) = 0;
    *(s32*)(actorBytes + 0x254) = 0;
    *(s32*)(actorBytes + 0x258) = 0;
    *(s32*)(actorBytes + 0x25c) = 0;
    *(s32*)(actorBytes + 0x260) = 0;
    *(s32*)(actorBytes + 0x264) = 0;
    *(s32*)(actorBytes + 0x238) = 0;
    *(s32*)(actorBytes + 0x23c) = 0;
    *(s32*)(actorBytes + 0x240) = 0;
    *(s32*)(actorBytes + 0x244) = 0;
    *(s32*)(actorBytes + 0x248) = 0;
    *(s32*)(actorBytes + 0x24c) = 0;
    actor->field_108 = 2;
    actor->field_118 = 2;
    actor->field_114 = 2;
    *(f32*)(actorBytes + 0x280) = 1.0f;
    *(f32*)(actorBytes + 0x27c) = 0.0f;
    *(u8*)(actorBytes + 0x278) = (actor->field_90 >> 4) & 1;
    *(s32*)(actorBytes + 0x268) = 0;
    *(u32*)(actorBytes + 0xb0) = 0x53308;
    *(s32*)(actorBytes + 0x270) = (actor->field_90 >> 8) & 0xf;
    actor->field_90 = actor->field_90 & 0xf;
    *(s32*)(actorBytes + 0x264) = -1;
    *(u8*)(actorBytes + 0x274) = 0;
    *(u8*)(actorBytes + 0x275) = 1;
    *(u8*)(actorBytes + 0x277) = 1;
    *(f32*)(actorBytes + 0x234) = 0.3f;
    *(u8*)(actorBytes + 0x276) = 1;
    if (*(s32*)(actorBytes + 0x270) == 1) {
        launchSpeed = 1.25f;
    }
    switch (actor->field_90 & 0xf) {
    case 0:
        actor->field_3C.x = 0.0f;
        actor->field_3C.y = 0.0f;
        actor->field_3C.z = 0.0f;
        *(s32*)(actorBytes + 0x23c) = 300;
        *(s32*)(actorBytes + 0x230) = 0;
        *(u32*)(actorBytes + 0xb0) = 0x73308;
        break;
    case 1:
        *(s32*)(actorBytes + 0x23c) = 300;
        *(s32*)(actorBytes + 0x248) = 10;
        *(s32*)(actorBytes + 0x230) = 2;
        *(u32*)(actorBytes + 0xb0) = 0x73308;
        break;
    case 2:
        *(s32*)(actorBytes + 0x23c) = 300;
        *(s32*)(actorBytes + 0x248) = 10;
        *(s32*)(actorBytes + 0x230) = 2;
        *(u32*)(actorBytes + 0xb0) = 0x73308;
        *(u8*)(actorBytes + 0x275) = 0;
        break;
    case 4: {
        s32 launchAngle;
        *(s32*)(actorBytes + 0x23c) = 300;
        *(s32*)(actorBytes + 0x248) = 120;
        *(s32*)(actorBytes + 0x230) = 2;
        *(u32*)(actorBytes + 0xb0) = 0x73308;
        launchAngle = (s32)(65536.0f * rand01());
        actor->field_3C.x = launchSpeed * sincosTable___5JMath[(u16)launchAngle >> 5].sin;
        actor->field_3C.y = launchSpeed * sincosTable___5JMath[(u16)launchAngle >> 5].cos;
        actor->field_3C.z = 0.0f;
        *(u8*)(actorBytes + 0x275) = 0;
        break;
    }
    case 3: {
        s32 launchDirection;
        *(s32*)(actorBytes + 0x23c) = 300;
        *(s32*)(actorBytes + 0x24c) = 10;
        *(s32*)(actorBytes + 0x230) = 2;
        *(u32*)(actorBytes + 0xb0) = 0x73308;
        launchDirection = (s32)(2.0f * rand01());
        *(u8*)(actorBytes + 0x277) = 0;
        if (launchDirection != 0) {
            actor->field_3C.x = launchSpeed;
        } else {
            actor->field_3C.x = -launchSpeed;
        }
        actor->field_3C.y = 0.0f;
        actor->field_3C.z = 0.0f;
        *(u8*)(actorBytes + 0x275) = 0;
        break;
    }
    case 5:
        *(s32*)(actorBytes + 0x23c) = 300;
        actor->field_90 = 0;
        *(s32*)(actorBytes + 0x230) = 2;
        *(u32*)(actorBytes + 0xb0) = 0x73308;
        Players_SetGroupHoldMode(*(s32*)(actorBytes + 0x26c), 0);
        if (TryPlayerPickUpActor(*(s32*)(actorBytes + 0x26c), actor->field_198, 0, 0) == 1) {
            *(s32*)(actorBytes + 0x230) = 2;
        } else {
            *(s32*)(actorBytes + 0x230) = 1;
        }
        break;
    }
}


