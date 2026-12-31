#include "types.h"
#include "Game/SinitPoolChain.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JGeometry/Box.h"
extern "C" s32 Actor_FindOverlappingPlayer(void*, void*, s32*, s32, s32);
extern "C" u8 fn_80235448(s32);
extern "C" f32* GetPlayerPosition(s32);
extern "C" s32 fn_8023B6CC(s32);
extern "C" void fn_80237948(s32, void*);
extern "C" u8 Cooldown_TryStartForPlayer(void*, s32);
extern "C" void Actor_PlaySound(void*, s32, s32);
extern "C" void fn_801E62D4(void*);
extern "C" void t84SetState(void*, s32);
extern const u8 lbl_8053F1C8;
extern const f32 lbl_8053F38C;
extern const f32 lbl_8053F3B4;
extern const f32 lbl_8053F3B8;
extern const f32 lbl_8053F3BC;
extern const f32 lbl_8053F3C0;
extern f32 lbl_8053F3C4;
extern const f32 lbl_8053F3C8;

extern "C" u8 Actor_ApplyHit(void*, s32, void*, s32, s32, s32);
extern "C" void SpawnHitEffect117And118(s32, void*, s32, s32);

static inline bool canHitPlayer(u8* p, s32 idx) {
    bool result = false;
    if (idx >= 0 && idx < 4 && !fn_80235448(idx)) {
        if (*(s32*)(p + 0x248) == 0x11) {
            result = true;
        } else if (lbl_8053F3C8 + GetPlayerPosition(idx)[1] >= *(f32*)(p + 0x10) + *(f32*)(p + 0x64)) {
            switch (*(s32*)(p + 0x248)) {
            case 12:
                result = true;
                break;
            case 11: case 13: case 14:
                if (GetPlayerPosition(idx)[1] - lbl_8053F3C8 > *(f32*)(p + 0x10) + *(f32*)(p + 0x6c)) {
                    result = true;
                } else if (*(u32*)(p + 0x230) & 0x2000) {
                    if (*(f32*)(p + 0xc) < GetPlayerPosition(idx)[0]) result = true;
                } else if (GetPlayerPosition(idx)[0] < *(f32*)(p + 0xc)) {
                    result = true;
                }
                break;
            default:
                break;
            }
        }
    }
    return result;
}

static inline void onPlayerHit(u8* p) {
    *(s32*)(p + 0xf8) = 0;
    f32 zero = lbl_8053F38C;
    *(f32*)(p + 0x44) = zero;
    *(f32*)(p + 0x14) = zero;
    Actor_PlaySound(p, 0x40005, 0);
    fn_801E62D4(p);
    if (*(s32*)(p + 0x248) != 0x11) {
        ++p[0x33f];
        if (p[0x33f] >= lbl_8053F1C8) {
            f32 vx = *(f32*)(p + 0x3c);
            f32 scale = 2.0f;
            *(f32*)(p + 0x3c) = vx * scale;
            *(f32*)(p + 0x40) *= scale;
            t84SetState(p, 15);
        }
    }
}
extern const f32 lbl_8053F3A4;
extern const f32 lbl_8053F3A8;
extern const f32 lbl_8053F3AC;
extern const f32 lbl_8053F3B0;
extern "C" void t84SetState(void*, s32);

extern const f32 lbl_8053F388;
extern const f32 lbl_8053F38C;
extern const f32 lbl_8053F390;
extern f32 lbl_8053F394;
extern f32 lbl_8053F398;
extern f32 lbl_8053F39C;
extern f32 lbl_8053F3A0;
extern "C" u8 fn_801DA904(void* p);
extern "C" s32 Actor_HitOverlappingPlayers(void* this_, s32 a, s32 b, s32 c);
extern "C" s32 fn_801DD1AC(u8* this_) {
    long result = 0;
    if (!(*(u32*)(this_ + 0x230) & 0x1000)) {
        if (*(f32*)(this_ + 0xc) < *(f32*)(this_ + 0x2d4)) {
            *(f32*)(this_ + 0xc) = *(f32*)(this_ + 0x2d4);
            result = 1;
            *(f32*)(this_ + 0x264) = lbl_8053F388;
            *(f32*)(this_ + 0x268) = lbl_8053F38C;
            *(f32*)(this_ + 0x26c) = lbl_8053F38C;
        } else if (*(f32*)(this_ + 0x2ec) < *(f32*)(this_ + 0xc)) {
            *(f32*)(this_ + 0xc) = *(f32*)(this_ + 0x2ec);
            result = 1;
            *(f32*)(this_ + 0x264) = lbl_8053F390;
            *(f32*)(this_ + 0x268) = lbl_8053F38C;
            *(f32*)(this_ + 0x26c) = lbl_8053F38C;
        }
        if (*(f32*)(this_ + 0x10) > *(f32*)(this_ + 0x2d0)) {
            *(f32*)(this_ + 0x10) = *(f32*)(this_ + 0x2d0);
            result = 1;
            *(f32*)(this_ + 0x264) = lbl_8053F38C;
            *(f32*)(this_ + 0x268) = lbl_8053F390;
            *(f32*)(this_ + 0x26c) = lbl_8053F38C;
        } else {
            switch (*(s32*)(this_ + 0x248)) {
            case 11:
            case 12:
            case 13:
            case 14:
            case 15:
            case 16:
                if (*(f32*)(this_ + 0x10) < *(f32*)(this_ + 0x2d8)) {
                    *(f32*)(this_ + 0x10) = *(f32*)(this_ + 0x2d8);
                    result = 1;
                    *(f32*)(this_ + 0x264) = lbl_8053F38C;
                    *(f32*)(this_ + 0x268) = lbl_8053F388;
                    *(f32*)(this_ + 0x26c) = lbl_8053F38C;
                }
                break;
            }
        }
    }
    return result;
}

#pragma optimization_level 3
extern "C" s32 fn_801DD28C(u8* this_) {
    s32 result = 0;
    f32 x0 = lbl_8053F388;
    f32 y0 = x0;
    f32 x1 = lbl_8053F390;
    f32 y1 = x1;
    switch (*(s32*)(this_ + 0x248)) {
    case 9:
        x0 = lbl_8053F394;
        y0 = lbl_8053F398;
        x1 = lbl_8053F39C;
        y1 = lbl_8053F3A0;
        break;
    }
    if (x1 - x0 > lbl_8053F38C && (*(u32*)(this_ + 0x230) & 0x2000) && fn_801DA904(this_ + 0x2a8)) {
        f32 tmp = x0;
        x0 = -x1;
        x1 = -tmp;
    }
    if (x1 - x0 > lbl_8053F38C && y1 - y0 > lbl_8053F38C) {
        f32 sx0 = *(f32*)(this_ + 0x60);
        f32 sy0 = *(f32*)(this_ + 0x64);
        f32 sx1 = *(f32*)(this_ + 0x68);
        f32 sy1 = *(f32*)(this_ + 0x6c);
        *(f32*)(this_ + 0x60) = x0;
        *(f32*)(this_ + 0x64) = y0;
        *(f32*)(this_ + 0x68) = x1;
        *(f32*)(this_ + 0x6c) = y1;
        result = Actor_HitOverlappingPlayers(this_, *(s32*)(this_ + 0x114), -1, 1);
        *(f32*)(this_ + 0x60) = sx0;
        *(f32*)(this_ + 0x64) = sy0;
        *(f32*)(this_ + 0x68) = sx1;
        *(f32*)(this_ + 0x6c) = sy1;
    }
    return result;
}
#pragma optimization_level reset
extern "C" u8 fn_801DD410(u8* p) {
    u8 hit = 0;
    s32 i;
    u8 effect;
    s32 hitType;
    f32 contact[2];
    bool check = false;
    switch (*(s32*)(p + 0x248)) {
    case 4: case 6: case 7: check = true; break;
    case 5: default: break;
    }
    if (check) {
        f32 x0 = *(f32*)(p + 0x60);
        f32 y0 = *(f32*)(p + 0x64);
        f32 x1 = *(f32*)(p + 0x68);
        f32 y1 = *(f32*)(p + 0x6c);
        *(f32*)(p + 0x60) = lbl_8053F3A4;
        *(f32*)(p + 0x64) = lbl_8053F3A8;
        *(f32*)(p + 0x68) = lbl_8053F3AC;
        *(f32*)(p + 0x6c) = lbl_8053F3B0;
        if (Actor_FindOverlappingPlayer(p, 0, 0, 1, -1) >= 0) t84SetState(p, 5);
        *(f32*)(p + 0x60) = x0;
        *(f32*)(p + 0x64) = y0;
        *(f32*)(p + 0x68) = x1;
        *(f32*)(p + 0x6c) = y1;
    }
    switch (*(s32*)(p + 0x248)) {
    case 0x11: {
        f32 x0 = *(f32*)(p + 0x60);
        f32 y0 = *(f32*)(p + 0x64);
        f32 x1 = *(f32*)(p + 0x68);
        f32 y1 = *(f32*)(p + 0x6c);
        *(f32*)(p + 0x60) = lbl_8053F3B4;
        *(f32*)(p + 0x64) = lbl_8053F3B8;
        *(f32*)(p + 0x68) = lbl_8053F3BC;
        *(f32*)(p + 0x6c) = lbl_8053F3C0;
        if (*(f32*)(p + 0x68) - *(f32*)(p + 0x60) > lbl_8053F38C &&
            (*(u32*)(p + 0x230) & 0x2000) && fn_801DA904(p + 0x2a8)) {
            f32 lo = *(f32*)(p + 0x60);
            f32 hi = *(f32*)(p + 0x68);
            *(f32*)(p + 0x60) = -hi;
            *(f32*)(p + 0x68) = -lo;
        }
        for (i = 0; i < 4; ++i) {
            if (i == Actor_FindOverlappingPlayer(p, 0, &hitType, 1, i) && fn_80235448(i) &&
                Actor_ApplyHit(p, 0, GetPlayerPosition(i), 0, hitType, i)) {
                hit = 1;
                break;
            }
        }
        if (hit) {
            *(s32*)(p + 0x108) = 0;
            onPlayerHit(p);
            t84SetState(p, 19);
        }
        *(f32*)(p + 0x60) = x0;
        *(f32*)(p + 0x64) = y0;
        *(f32*)(p + 0x68) = x1;
        *(f32*)(p + 0x6c) = y1;
        if (!hit && *(f32*)(p + 0x68) - *(f32*)(p + 0x60) > lbl_8053F38C &&
            *(f32*)(p + 0x6c) - *(f32*)(p + 0x64) > lbl_8053F38C) {
            for (i = 0; i < 4; ++i) {
                if (i == Actor_FindOverlappingPlayer(p, 0, &hitType, 1, i) && canHitPlayer(p, i)) {
                    if (Actor_ApplyHit(p, fn_8023B6CC(i), GetPlayerPosition(i), 0, hitType, i)) hit = 1;
                }
            }
            if (hit) {
                onPlayerHit(p);
                if (*(s32*)(p + 0x108) <= 0) t84SetState(p, 19);
            }
        }
        break;
    }
    case 11: case 12: case 13: case 14:
        if (*(f32*)(p + 0x68) - *(f32*)(p + 0x60) > lbl_8053F38C &&
            *(f32*)(p + 0x6c) - *(f32*)(p + 0x64) > lbl_8053F38C) {
            effect = 0;
            for (i = 0; i < 4; ++i) {
                if (i == Actor_FindOverlappingPlayer(p, contact, &hitType, 1, i)) {
                    fn_8023B6CC(i);
                    if (canHitPlayer(p, i)) {
                        if (Actor_ApplyHit(p, 0, GetPlayerPosition(i), 0, hitType, i)) hit = 1;
                    } else {
                        fn_80237948(i, p + 0xc);
                        if (hitType == 1 && Cooldown_TryStartForPlayer(p + 0x1dc, i)) {
                            JGeometry::TVec3f pos(contact[0], contact[1], lbl_8053F38C);
                            SpawnHitEffect117And118(*(s32*)(p + 4), &pos, 0, 0);
                            effect = 1;
                        }
                    }
                }
            }
            if (effect) Actor_PlaySound(p, 0x400d1, 0);
            if (hit) onPlayerHit(p);
        }
        break;
    default:
        break;
    }
    return hit;
}

extern "C" void* GetActorPool();
extern "C" s32 fn_801F82CC(void*, void*, u8, f32);
extern "C" void* ActorPool_GetByHandle(void*, s32);
extern "C" u8 Actor_ApplyHit(void*, s32, void*, s32, s32, s32);
extern "C" void Actor_PlaySound(void*, s32, s32);
extern "C" void fn_801E62D4(void*);
extern "C" u8 Cooldown_TryStartForActor(void*, s32);
extern "C" void SpawnHitEffect117And118(s32, void*, s32, s32);
extern "C" void* SpawnParticleEffect(s32, void*, f32, s32, s32, s32, s32, s32, s32);
extern f32 lbl_8053F3CC;
extern f32 lbl_8053F3C4;
extern f64 lbl_8053F3D0;
extern const u8 lbl_8053F1C8;
static inline u8 canHitFire(u8* p, u8* other) {
    switch (*(s32*)(other + 0x1a0)) {
    case 'SWBM': case 'FIRE': break;
    default: return 0;
    }
    if (*(s32*)(p + 0x248) == 0x11) return 1;
    u8 result = 0;
    if (!(*(f32*)(other + 0x40) > lbl_8053F38C)) {
        switch (*(s32*)(p + 0x248)) {
        case 12: result = 1; break;
        case 11: case 13: case 14:
            if (*(f32*)(other + 0x40) < 0.0f) result = 1;
            else if (*(u32*)(p + 0x230) & 0x2000) {
                if (*(f32*)(other + 0x3c) < lbl_8053F3D0) result = 1;
            } else if (*(f32*)(other + 0x3c) > lbl_8053F3D0) result = 1;
            break;
        default: break;
        }
    }
    return result;
}

// Check overlapping actors and handle damage or blocked-hit effects for the boss.
extern "C" u8 fn_801DDBE4(u8* boss) {
    u8 tookDamage = 0;
    bool checkExpandedBounds = false;
    switch (*(s32*)(boss + 0x248)) {
    case 4: case 6: case 7: checkExpandedBounds = true; break;
    case 5: default: break;
    }
    if (checkExpandedBounds) {
        f32 savedMinX = *(f32*)(boss + 0x60);
        f32 savedMinY = *(f32*)(boss + 0x64);
        f32 savedMaxX = *(f32*)(boss + 0x68);
        f32 savedMaxY = *(f32*)(boss + 0x6c);
        *(f32*)(boss + 0x60) = -40.0f;
        *(f32*)(boss + 0x64) = -16.0f;
        *(f32*)(boss + 0x68) = 40.0f;
        *(f32*)(boss + 0x6c) = 50.0f;
        s32 overlapHandle = fn_801F82CC(GetActorPool(), boss, boss[0x195], lbl_8053F3CC);
        if (overlapHandle >= 0 && overlapHandle != *(s32*)(boss + 0x198)) t84SetState(boss, 5);
        *(f32*)(boss + 0x60) = savedMinX;
        *(f32*)(boss + 0x64) = savedMinY;
        *(f32*)(boss + 0x68) = savedMaxX;
        *(f32*)(boss + 0x6c) = savedMaxY;
    }
    if (*(f32*)(boss + 0x68) - *(f32*)(boss + 0x60) > lbl_8053F38C &&
        *(f32*)(boss + 0x6c) - *(f32*)(boss + 0x64) > lbl_8053F38C) {
        s32 overlapHandle = fn_801F82CC(GetActorPool(), boss, boss[0x195], lbl_8053F3CC);
        if (overlapHandle >= 0 && overlapHandle != *(s32*)(boss + 0x198)) {
            u8* overlappingActor = (u8*)ActorPool_GetByHandle(GetActorPool(), overlapHandle);
            if ((u8)canHitFire(boss, overlappingActor)) {
                s32 previousHealth = *(s32*)(boss + 0x108);
                JGeometry::TVec3f hitSource = *(JGeometry::TVec3f*)(boss + 0xc);
                hitSource -= *(JGeometry::TVec3f*)(overlappingActor + 0x3c);
                if (Actor_ApplyHit(boss, *(s32*)(overlappingActor + 0x118), &hitSource, 0, *(s32*)(overlappingActor + 0x168), *(s32*)(overlappingActor + 0x110)) &&
                    previousHealth != *(s32*)(boss + 0x108)) {
                    tookDamage = 1;
                    if (*(s32*)(boss + 0x248) != 0x11) *(s32*)(boss + 0x108) = previousHealth;
                }
            }
            if (tookDamage) {
                *(s32*)(boss + 0xf8) = 0;
                f32 zero = 0.0f;
                *(f32*)(boss + 0x44) = zero;
                *(f32*)(boss + 0x14) = zero;
                Actor_PlaySound(boss, 0x40005, 0);
                fn_801E62D4(boss);
                if (*(s32*)(boss + 0x248) != 0x11) {
                    ++boss[0x33f];
                    if (boss[0x33f] >= lbl_8053F1C8) {
                        f32 horizontalVelocity = *(f32*)(boss + 0x3c);
                        f32 scale = 2.0f;
                        *(f32*)(boss + 0x3c) = horizontalVelocity * scale;
                        *(f32*)(boss + 0x40) *= scale;
                        t84SetState(boss, 15);
                    }
                }
                if (*(s32*)(boss + 0x108) <= 0) t84SetState(boss, 19);
            } else if (Cooldown_TryStartForActor(boss + 0x1dc, *(s32*)(overlappingActor + 0x198))) {
                Actor_PlaySound(boss, 0x400d1, 0);
                switch (*(u32*)(overlappingActor + 0x1a0)) {
                case 'SWBM': SpawnHitEffect117And118(*(s32*)(boss + 4), overlappingActor + 0xc, 0, 0); break;
                case 'FIRE':
                    SpawnHitEffect117And118(*(s32*)(boss + 4), overlappingActor + 0xc, 0, 0);
                    SpawnParticleEffect(*(s32*)(boss + 4), overlappingActor + 0xc, lbl_8053F388, 0x19d, 0, 0, 0, 0, 1);
                    break;
                }
            }
            overlappingActor[0x164] = 1;
        }
    }
    return tookDamage;
}

extern "C" s32 FindPlayerArrowTouchingBox(f32* pos, s32 arg, f32* out);
extern "C" s32 fn_8023AA18(f32* pos, s32 arg, f32* out);
extern "C" s32 FindPlayerTouchingBox(f32* pos, s32 arg, f32* out);
extern "C" s32 FindPlayerPcdmTouchingBox(f32* pos, s32 arg, f32* out);
extern "C" void t84SetState(void* this_, s32 state);
extern const f32 lbl_8053F3B0;
extern const f32 lbl_8053F3A8;
extern const f32 lbl_8053F3AC;
extern const f32 lbl_8053F3A4;
#pragma opt_propagation on
extern "C" s32 fn_801DE018(char* this_) {
    s32 r = 0;
    bool ok = false;
    switch (*(s32*)(this_ + 0x248)) {
    case 4:
    case 6:
    case 7:
        ok = true;
        break;
    case 5:
    default:
        break;
    }
    if (ok) {
        f32 tmp[2];
        JGeometry::TBox2f box(lbl_8053F3A4 + *(f32*)(this_ + 0xc),
                             lbl_8053F3A8 + *(f32*)(this_ + 0x10),
                             lbl_8053F3AC + *(f32*)(this_ + 0xc),
                             lbl_8053F3B0 + *(f32*)(this_ + 0x10));
        s32 res = FindPlayerArrowTouchingBox(&box.i.x, *(s32*)(this_ + 4), tmp);
        if (res < 0) {
            res = fn_8023AA18(&box.i.x, *(s32*)(this_ + 4), tmp);
            if (res < 0) {
                res = FindPlayerTouchingBox(&box.i.x, *(s32*)(this_ + 4), tmp);
                if (res < 0) res = FindPlayerPcdmTouchingBox(&box.i.x, *(s32*)(this_ + 4), tmp);
            }
        }
        if (res >= 0) {
            t84SetState(this_, 5);
            r = 1;
        }
    }
    return r;
}
#pragma opt_propagation reset
extern f32 lbl_8053F398;
extern const f32 lbl_8053F3B4;
extern const f32 lbl_8053F3C0;
extern const f32 lbl_8053F3C8;
extern f32 lbl_8053F3D8;
extern f32 lbl_8053F3DC;
extern f32 lbl_8053F3E0;
extern f32 lbl_8053F3E4;
extern f32 lbl_8053F3E8;
extern f32 lbl_8053F3EC;
extern f32 lbl_8053F3F0;
extern f32 lbl_8053F3F4;
extern f32 lbl_8053F3F8;
extern f32 lbl_8053F3FC;
extern f32 lbl_8053F400;
extern f32 lbl_8053F404;
extern f32 lbl_8053F408;
extern f32 lbl_8053F40C;
extern f32 lbl_8053F410;
extern f32 lbl_8053F414;
extern f32 lbl_8053F418;
extern f32 lbl_8053F41C;
extern f32 lbl_8053F420;
extern f32 lbl_8053F424;
extern f32 lbl_8053F428;
extern f32 lbl_8053F42C;
extern f32 lbl_8053F430;
extern f32 lbl_8053F434;
extern f32 lbl_8053F438;
extern f32 lbl_8053F43C;
extern f32 lbl_8053F440;
extern f32 lbl_8053F444;
extern f32 lbl_8053F448;
extern "C" u8 fn_801DA904(void* p);
extern "C" s32 fn_801DA96C(void* p);
// Set the hit and contact bounds for the current animation frame, mirroring them when needed.
extern "C" void fn_801DE12C(u8* actor) {
    JGeometry::TBox2f& hitBox = *(JGeometry::TBox2f*)(actor + 0x60);
    JGeometry::TBox2f& contactBox = *(JGeometry::TBox2f*)(actor + 0x70);
    switch (*(s32*)(actor + 0x248)) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 19:
    case 20:
        hitBox.i.x = 1.0f;
        hitBox.i.y = 1.0f;
        hitBox.f.x = -1.0f;
        hitBox.f.y = -1.0f;
        contactBox.i.x = hitBox.i.x;
        contactBox.i.y = hitBox.i.y;
        contactBox.f.x = hitBox.f.x;
        contactBox.f.y = hitBox.f.y;
        return;
    }

    switch (fn_801DA96C(actor + 0x2a8)) {
    case 0: case 1: case 2: case 3: case 4: case 5: case 11: case 12:
        hitBox.i.x = -24.0f;
        hitBox.i.y = -16.0f;
        hitBox.f.x = 24.0f;
        hitBox.f.y = 16.0f;
        break;
    case 6: case 7:
        hitBox.i.x = -24.0f;
        hitBox.i.y = -22.0f;
        hitBox.f.x = 24.0f;
        hitBox.f.y = 10.0f;
        break;
    case 8:
        hitBox.i.x = -24.0f;
        hitBox.i.y = -25.0f;
        hitBox.f.x = 24.0f;
        hitBox.f.y = 7.0f;
        break;
    case 9:
        hitBox.i.x = -24.0f;
        hitBox.i.y = -28.0f;
        hitBox.f.x = 24.0f;
        hitBox.f.y = 4.0f;
        break;
    case 10:
        hitBox.i.x = -24.0f;
        hitBox.i.y = -31.0f;
        hitBox.f.x = 24.0f;
        hitBox.f.y = 1.0f;
        break;
    case 13: case 14: case 15: case 16:
        hitBox.i.x = -24.0f;
        hitBox.i.y = -48.0f;
        hitBox.f.x = 24.0f;
        hitBox.f.y = 16.0f;
        break;
    case 17: case 23:
        hitBox.i.x = -24.0f;
        hitBox.i.y = -40.0f;
        hitBox.f.x = 24.0f;
        hitBox.f.y = 16.0f;
        break;
    case 18: case 19: case 20: case 21: case 22:
        hitBox.i.x = -24.0f;
        hitBox.i.y = -32.0f;
        hitBox.f.x = 24.0f;
        hitBox.f.y = 16.0f;
        break;
    case 24:
        hitBox.i.x = -24.0f;
        hitBox.i.y = -52.0f;
        hitBox.f.x = 24.0f;
        hitBox.f.y = 16.0f;
        break;
    case 25:
        hitBox.i.x = -41.0f;
        hitBox.i.y = -41.0f;
        hitBox.f.x = 6.0f;
        hitBox.f.y = 9.0f;
        break;
    case 26:
        hitBox.i.x = -41.0f;
        hitBox.i.y = -47.0f;
        hitBox.f.x = 6.0f;
        hitBox.f.y = 3.0f;
        break;
    case 27:
        hitBox.i.x = -38.0f;
        hitBox.i.y = -61.0f;
        hitBox.f.x = 8.0f;
        hitBox.f.y = -8.0f;
        break;
    case 28:
        hitBox.i.x = -38.0f;
        hitBox.i.y = -66.0f;
        hitBox.f.x = 10.0f;
        hitBox.f.y = -12.0f;
        break;
    case 29:
        hitBox.i.x = -35.0f;
        hitBox.i.y = -68.0f;
        hitBox.f.x = 14.0f;
        hitBox.f.y = -16.0f;
        break;
    case 30:
        hitBox.i.x = -24.0f;
        hitBox.i.y = -72.0f;
        hitBox.f.x = 24.0f;
        hitBox.f.y = -36.0f;
        break;
    case 31:
        hitBox.i.x = -24.0f;
        hitBox.i.y = -76.0f;
        hitBox.f.x = 28.0f;
        hitBox.f.y = -36.0f;
        break;
    case 32:
        hitBox.i.x = -24.0f;
        hitBox.i.y = -68.0f;
        hitBox.f.x = 28.0f;
        hitBox.f.y = -28.0f;
        break;
    case 33:
        hitBox.i.x = -24.0f;
        hitBox.i.y = -60.0f;
        hitBox.f.x = 28.0f;
        hitBox.f.y = -20.0f;
        break;
    case 34: case 35: case 36: case 37: case 38: case 39: case 40:
    case 41: case 42: case 43: case 44: case 45: case 46: case 47:
        hitBox.i.x = -24.0f;
        hitBox.i.y = -36.0f;
        hitBox.f.x = 28.0f;
        hitBox.f.y = 16.0f;
        break;
    }

    if (hitBox.f.x - hitBox.i.x > 0.0f &&
        (*(u32*)(actor + 0x230) & 0x2000) && fn_801DA904(actor + 0x2a8)) {
        f32 left = hitBox.i.x;
        f32 right = hitBox.f.x;
        hitBox.i.x = -right;
        hitBox.f.x = -left;
    }
    contactBox.i.x = hitBox.i.x;
    contactBox.i.y = hitBox.i.y;
    contactBox.f.x = hitBox.f.x;
    contactBox.f.y = hitBox.f.y;
}

// The compiler emits initialization and destructor registration for nine shared JAS pools here.
void __sinit_tu_801DD1AC_cpp(void) {}

