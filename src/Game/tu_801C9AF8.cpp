// Game TU 801C9AF8-801CB270 (unnamed). Function bodies adapted from EverydaySimpleDev/FSA-Decomp (CC0).
// Only functions that re-verify byte-exact are included; the rest remain asm.
#include "types.h"
#include "Game/Slk2.h"
#include "JSystem/JGeometry/Vec.h"


extern "C" bool fn_801CAED4(void* thisObj, s32 value) {
	s32 v = *(s32*)((char*)thisObj + 0x560);
	return v != 4 && v != value;
}

extern "C" u8 v17__5ActorFiPf(void* this_, s32 room, const f32* pos);
extern const f32 lbl_8053EF38;

// Whether the position, or one of the four corners around it, is blocked.
extern "C" BOOL fn_801CAEF4(void* this_, const f32* pos, s32 room) {
    BOOL r = FALSE;
    if (v17__5ActorFiPf(this_, room, pos)
        || v17__5ActorFiPf(this_, room, &JGeometry::TVec3f(pos[0] - 7.0f, pos[1] - 7.0f, pos[2]).x)
        || v17__5ActorFiPf(this_, room, &JGeometry::TVec3f(pos[0] + 7.0f, pos[1] - 7.0f, pos[2]).x)
        || v17__5ActorFiPf(this_, room, &JGeometry::TVec3f(pos[0] - 7.0f, pos[1] + 7.0f, pos[2]).x)
        || v17__5ActorFiPf(this_, room, &JGeometry::TVec3f(pos[0] + 7.0f, pos[1] + 7.0f, pos[2]).x)) {
        r = TRUE;
    }
    return r;
}

extern const f32 sSlk2Zero;
extern const f32 lbl_8053EF2C;
extern "C" u8 fn_801C53C4(void* p);
extern "C" void* GetActorPool(void);
extern "C" s32 fn_801F82CC(void* mgr, void* self, u8 room, f32 r);
extern "C" char* ActorPool_GetByHandle(void* mgr, s32 id);
extern "C" u8 Actor_ApplyHit(void* p, s32 a, JGeometry::TVec3f* d, s32 b, s32 c, s32 e);
extern "C" void Slk2_SetState(void* p, s32 st);

extern "C" u8 fn_801CA0F8(char* p) {
    if (*(f32*)(p + 0x68) - *(f32*)(p + 0x60) <= sSlk2Zero
        || *(f32*)(p + 0x6c) - *(f32*)(p + 0x64) <= sSlk2Zero
        || fn_801C53C4(p)) {
        return 0;
    }
    u8 r = 0;
    s32 id = fn_801F82CC(GetActorPool(), p, *(u8*)(p + 0x195), lbl_8053EF2C);
    if (id >= 0 && id != *(s32*)(p + 0x198)) {
        char* a = ActorPool_GetByHandle(GetActorPool(), id);
        if (a != 0) {
            switch (*(s32*)(a + 0x1a0)) {
            case 'SWBM':
            case 'FLME':
                return 0;
            }
            JGeometry::TVec3f d(*(JGeometry::TVec3f*)(p + 0xc));
            d.sub(*(JGeometry::TVec3f*)(a + 0x3c));
            r = Actor_ApplyHit(p, 0, &d, 0, *(s32*)(a + 0x168), *(s32*)(a + 0x110));
            if (r) {
                *(u8*)(a + 0x164) = 1;
                if (*(s32*)(p + 0x248) == 0x10) {
                    *(u32*)(p + 0x230) |= 0x800000;
                } else {
                    Slk2_SetState(p, 0x10);
                }
            }
        }
    }
    return r;
}

struct HitRectList;
struct HitRectMgr {
    u8 cur;
    u8 other;
    u8 pad[2];
    u8 lists[2][0x784];
};
extern "C" HitRectMgr* fn_8020D58C(void);
extern "C" bool fn_8020D6AC(void* l, s32 kind, const JGeometry::TVec3f& pos, s32 exclude, const u32* names);
extern "C" u16 getMapCellType(JGeometry::TVec3f* pos, s32 room);
extern "C" u16 getMapTileId(JGeometry::TVec3f* pos, s32 room);
extern "C" u8 Tile_IsBlockedAt(JGeometry::TVec3f* pos, s32 room, s32 zero);
extern const u32 lbl_8053EF18[2];
extern "C" void* GetAreaManager(void);

extern "C" u8 fn_801C9AF8(char* p, s32 room, const JGeometry::TVec3f* in) {
    JGeometry::TVec3f pos(*in);
    u8* cfg = (u8*)GetAreaManager() + 0x10000;
    if (cfg[room + 0x31df]) {
        pos.y -= pos.z;
        pos.z = sSlk2Zero;
    }
    u8 ok = 0;
    if (pos.z <= sSlk2Zero) {
        switch (*(s32*)(p + 0x248)) {
        case 0x11:
        case 0x17:
            ok = 1;
            break;
        }
    }
    if (ok) {
        switch (getMapCellType(&pos, room)) {
        case 0x27:
        case 0x28:
        case 0x29:
        case 0x2a:
        case 0x2b:
            return 0;
        case 3:
            if (getMapTileId(&pos, room) == 0x7a) {
                return 0;
            }
            break;
        case 1:
            switch (getMapTileId(&pos, room)) {
            case 0x9b:
            case 0x9c:
            case 0x322:
            case 0x323:
                return 0;
            }
            break;
        }
    }
    u8 r = 1;
    if (!Tile_IsBlockedAt(&pos, room, 0)) {
        s32 self = *(s32*)(p + 0x198);
        HitRectMgr* m = fn_8020D58C();
        if (!fn_8020D6AC(m->lists[m->other], room, pos, self, lbl_8053EF18)) {
            r = 0;
        }
    }
    return r;
}

extern const u8 lbl_8053EFC0;
extern const f32 lbl_8053EF24;
extern const f32 lbl_8053EF28;
extern "C" u8 Actor_ResolveTerrainCollision(void* p, void* a, u8 b);
extern "C" void fn_801CE800(void* p);

extern "C" u8 fn_801C9CB0(char* p) {
    s32 room;
    u8 flat;
    u8 r = 0;
    if (!(*(u32*)(p + 0x230) & 0x1000)
        && *(f32*)(p + 0x88) - *(f32*)(p + 0x80) > sSlk2Zero
        && *(f32*)(p + 0x8c) - *(f32*)(p + 0x84) > sSlk2Zero) {
        JGeometry::TVec3f prev(*(JGeometry::TVec3f*)(p + 0x18));
        JGeometry::TVec3f cur(*(JGeometry::TVec3f*)(p + 0xc));
        room = *(s32*)(p + 0x4);
        u8* cfg = (u8*)GetAreaManager() + 0x10000;
        flat = cfg[room + 0x31df];
        u8 adj = 0;
        if (*(s32*)(p + 0x248) == 0x1c) {
            bool above = !(*(f32*)(p + 0x14) <= sSlk2Zero);
            if (above && flat) {
                adj = 1;
                *(f32*)(p + 0x1c) = *(f32*)(p + 0x1c) - *(f32*)(p + 0x20);
                *(f32*)(p + 0x20) = sSlk2Zero;
                *(f32*)(p + 0x10) = *(f32*)(p + 0x10) - *(f32*)(p + 0x14);
                *(f32*)(p + 0x14) = sSlk2Zero;
            }
        }
        u8 hit = Actor_ResolveTerrainCollision(p, p + 0x264, lbl_8053EFC0);
        r = hit;
        if (adj) {
            ((JGeometry::TVec3f*)(p + 0x18))->set(prev.x, prev.y, prev.z);
            if (!hit) {
                ((JGeometry::TVec3f*)(p + 0xc))->set(cur.x, cur.y, cur.z);
            } else {
                *(f32*)(p + 0x14) = cur.z - (*(f32*)(p + 0x10) - (cur.y - cur.z));
                *(f32*)(p + 0x10) = cur.y;
                fn_801CE800(p);
            }
        } else if (hit && flat && !(*(u32*)(p + 0x230) & 0x8) && *(f32*)(p + 0x14) <= sSlk2Zero) {
            if (__fabs(*(f32*)(p + 0x268) - lbl_8053EF24) < lbl_8053EF28
                && __fabs(*(f32*)(p + 0x10) - *(f32*)(p + 0x1c)) < lbl_8053EF28) {
                *(f32*)(p + 0x14) = sSlk2Zero;
                *(f32*)(p + 0x44) = sSlk2Zero;
                *(u32*)(p + 0x230) |= 0x10;
            }
        }
    }
    return r;
}

extern "C" void Actor_GetProjectedBox70(void* p, void* box);
extern "C" s32 FindPlayerArrowTouchingBox(void* box, s32 room, void* info);
extern "C" s32 fn_8023AA18(void* box, s32 room, void* info);
extern "C" s32 FindPlayerTouchingBox(void* box, s32 room, void* info);
extern "C" s32 FindPlayerPcdmTouchingBox(void* box, s32 room, void* info);
extern "C" u8 Slk2_GetArrowVelocity(s32 idx, JGeometry::TVec3f* off);
extern "C" u8 Slk2_ResolveBoomerangHit(s32 idx, void* info, JGeometry::TVec3f* out, s32* id);
extern "C" void Slk2_ConsumePcdmHit(s32 idx, s32* id, JGeometry::TVec3f* off);
extern "C" void* GetPlayerPosition(int idx);

struct TuBox { f32 v[4]; };

// Apply the first matching player attack and flag repeated hits during the hit state.
extern "C" u8 Slk2_CheckPlayerHits(Slk2* slk) {
    if (slk->mBounds[1][2] - slk->mBounds[1][0] <= sSlk2Zero
        || slk->mBounds[1][3] - slk->mBounds[1][1] <= sSlk2Zero
        || fn_801C53C4(slk)) {
        return 0;
    }
    s32 player;
    s32 projectileHandle = -1;
    f32 contact[2];
    JGeometry::TVec3f boomerangOrigin;
    JGeometry::TVec3f velocity;
    TuBox box;
    velocity.set(sSlk2Zero, sSlk2Zero, sSlk2Zero);
    u8 arrowHit = 0;
    u8 hitBox5B0 = 0;
    u8 boomerangHit = 0;
    Actor_GetProjectedBox70(slk, &box);
    player = FindPlayerArrowTouchingBox(&box, slk->mRoom, contact);
    if (player >= 0) {
        arrowHit = Slk2_GetArrowVelocity(player, &velocity);
    } else if ((player = fn_8023AA18(&box, slk->mRoom, contact)) >= 0) {
        hitBox5B0 = 1;
    } else if ((player = FindPlayerTouchingBox(&box, slk->mRoom, contact)) >= 0) {
        boomerangHit = Slk2_ResolveBoomerangHit(player, contact, &boomerangOrigin, &projectileHandle);
    } else if ((player = FindPlayerPcdmTouchingBox(&box, slk->mRoom, contact)) >= 0) {
        Slk2_ConsumePcdmHit(player, &projectileHandle, &velocity);
    }
    u8 handled = 0;
    if (player >= 0) {
        JGeometry::TVec3f hitOrigin(*((JGeometry::TVec3f*)GetPlayerPosition(player)));
        s32 hitType = 0;
        if (hitBox5B0) {
            hitType = SLK2_HIT_PLAYER_BOX_5B0;
        } else if (boomerangHit) {
            hitOrigin.set(boomerangOrigin);
        } else {
            hitOrigin.set(*(JGeometry::TVec3f*)&slk->mPosX - velocity);
            if (arrowHit) {
                hitType = SLK2_HIT_ARROW;
            }
        }
        handled = Actor_ApplyHit(slk, 0, &hitOrigin, 0, hitType, player);
        if (handled) {
            if (slk->mState == SLK2_STATE_HIT) {
                slk->mFlags |= SLK2_FLAG_HIT_AGAIN;
            } else {
                Slk2_SetState(slk, SLK2_STATE_HIT);
            }
        }
    }
    return handled;
}

extern const f32 lbl_8053EF34;
extern "C" u8 fn_8021693C(void* box, u8 mask);
extern "C" void Player_HitGroupFromPosition(s32 idx, void* pos);
extern "C" u8 Actor_GetOverlappingPlayerMask(void* p, s32 a);
extern "C" void Actor_GetHitBoxCenter(void* p, JGeometry::TVec2<f32>* out);
extern "C" u8 Actor_NeedsGbaToTvPos(void* p, s32 idx);
extern "C" void Area_GbaToTvPos(JGeometry::TVec3f* in, JGeometry::TVec3f* out);
extern "C" void HitPlayerGroup(s32 idx, s32 a, JGeometry::TVec2<f32>* pos, s32 b);

#pragma opt_propagation on
// Shows the hit effect on every touched player in the mask; returns the players hit.
static inline u8 tuHitPlayers(char* p, s32 mask) {
    if (mask == 0) {
        return 0;
    }
    JGeometry::TVec2<f32> pos;
    JGeometry::TVec2<f32> out;
    JGeometry::TVec3f t;
    JGeometry::TVec3f v;
    u8 res = Actor_GetOverlappingPlayerMask(p, -1);
    if (res) {
        Actor_GetHitBoxCenter(p, &pos);
        for (s32 i = 0; i < 4; i++) {
            if (res & (1 << i)) {
                if (mask & (1 << i)) {
                    if (Actor_NeedsGbaToTvPos(p, i)) {
                        v.x = pos.x;
                        v.y = pos.y;
                        v.z = sSlk2Zero;
                        Area_GbaToTvPos(&v, &t);
                        out.x = t.x;
                        out.y = t.y;
                    } else {
                        out.x = pos.x;
                        out.y = pos.y;
                    }
                    HitPlayerGroup(i, *(s32*)(p + 0x114), &out, 2);
                } else {
                    res &= ~(1 << i);
                }
            }
        }
    }
    return res;
}

/* Checks the attack box (0x528): players who parry it (fn_8021693C) knock the actor back
   away from the first of them (state 0x20); the attack box then hurts the remaining target
   players (one player, or all four when 0x560 is 4). Returns the players hurt. */
extern "C" u8 Slk2_CheckAttackHit(char* p) {
    u8 hurt = 0;
    if (*(s32*)(p + 0x564) != 3) {
        u8 targets = 0xf;
        if (*(s32*)(p + 0x560) != 4) {
            targets = 1 << *(s32*)(p + 0x560);
        }
        u8 mask = targets;
        if (*(f32*)(p + 0x534) - *(f32*)(p + 0x52c) > sSlk2Zero
            && *(f32*)(p + 0x538) - *(f32*)(p + 0x530) > sSlk2Zero) {
            u8 parried = fn_8021693C(p + 0x528, (u8)targets);
            if (parried) {
                u8 knockedBack = 0;
                for (s32 i = 0; i < 4; i++) {
                    if (parried & (1 << i)) {
                        Player_HitGroupFromPosition(i, p + 0xc);
                        if (!knockedBack) {
                            knockedBack = 1;
                            JGeometry::TVec2<f32> away;
                            away.y = *(f32*)(p + 0x10) - ((JGeometry::TVec3f*)GetPlayerPosition(i))->y;
                            away.x = *(f32*)(p + 0xc) - ((JGeometry::TVec3f*)GetPlayerPosition(i))->x;
                            away.normalize();
                            away.scale(lbl_8053EF34);
                            *(f32*)(p + 0x3c) = away.x;
                            *(f32*)(p + 0x40) = away.y;
                            Slk2_SetState(p, 0x20);
                            *(u32*)(p + 0x230) |= 0x80000;
                        }
                        mask &= ~(1 << i);
                    }
                }
            }
            /* use the attack box as the hit box while hurting players */
            f32 savedX0 = *(f32*)(p + 0x60);
            f32 savedY0 = *(f32*)(p + 0x64);
            f32 savedX1 = *(f32*)(p + 0x68);
            f32 savedY1 = *(f32*)(p + 0x6c);
            *(f32*)(p + 0x60) = *(f32*)(p + 0x52c);
            *(f32*)(p + 0x64) = *(f32*)(p + 0x530);
            *(f32*)(p + 0x68) = *(f32*)(p + 0x534);
            *(f32*)(p + 0x6c) = *(f32*)(p + 0x538);
            hurt = tuHitPlayers(p, mask);
            *(f32*)(p + 0x60) = savedX0;
            *(f32*)(p + 0x64) = savedY0;
            *(f32*)(p + 0x68) = savedX1;
            *(f32*)(p + 0x6c) = savedY1;
        }
    }
    return hurt;
}
#pragma opt_lifetimes reset
#pragma opt_common_subs reset
#pragma opt_propagation reset
extern const f32 lbl_8053EF24;
extern const f32 lbl_8053EF38;
extern const f32 lbl_8053EF3C;
extern const f32 lbl_8053EF40;
extern const f32 lbl_8053EF44;
extern const f32 lbl_8053EF48;
extern const f32 lbl_8053EF4C;
extern const f32 lbl_8053EF50;
extern const f32 lbl_8053EF54;
extern "C" s32 Actor_FindOverlappingPlayer(void* self, JGeometry::TVec2<f32>* hit, s32* kind, s32 c, s32 idx);
extern "C" s32 fn_8023B6CC(s32 idx);
extern "C" void fn_80237948(s32 idx, void* pos);
extern "C" u8 Cooldown_TryStartForPlayer(void* obj, s32 idx);
extern "C" void PlayPlayerSoundByIndex(s32 idx, u32 flag);
extern "C" void fn_801CB4A4(s32 room, JGeometry::TVec3f* pos, s32 a, s32 b);
extern "C" s32 Actor_GetDirToPlayer(void* self, void* pos, s32 idx, s32 a);
extern "C" void fn_8021CDE4(void* self, s32 a);
extern "C" u8 fn_8021D020(void* self);
extern "C" void Actor_PlaySound(void* self, u32 se, s32 b);

static inline u8 tuOtherPlayer(char* p, s32 i) {
    s32 w = *(s32*)(p + 0x560);
    u8 r = 0;
    if (w != 4 && w != i) {
        r = 1;
    }
    return r;
}

static inline void tuPushAway(char* p, s32 who) {
    f32 dy = *(f32*)(p + 0x10) - ((JGeometry::TVec3f*)GetPlayerPosition(who))->y;
    f32 dx = *(f32*)(p + 0xc) - ((JGeometry::TVec3f*)GetPlayerPosition(who))->x;
    JGeometry::TVec2<f32> d;
    d.x = dx;
    d.y = dy;
    d.normalize();
    d.scale(lbl_8053EF34);
    *(f32*)(p + 0x3c) = d.x;
    *(f32*)(p + 0x40) = d.y;
}

static inline void tuPushAway2(char* p, const s32 who) {
    JGeometry::TVec2<f32> d;
    d.y = *(f32*)(p + 0x10) - ((JGeometry::TVec3f*)GetPlayerPosition(who))->y;
    d.x = *(f32*)(p + 0xc) - ((JGeometry::TVec3f*)GetPlayerPosition(who))->x;
    d.normalize();
    d.scale(lbl_8053EF34);
    *(f32*)(p + 0x3c) = d.x;
    *(f32*)(p + 0x40) = d.y;
}
// Player collision checks.
extern "C" u8 fn_801CA564(char* p) {
    switch (*(s32*)(p + 0x248)) {
    case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10: case 11: case 12: case 13:
    case 0x17: case 0x18: case 0x19: case 0x1a:
    case 0x29: case 0x2a: case 0x2b: case 0x2c: case 0x2d: case 0x2f:
        return 0;
    }
    s32 who;
    f32 hx, hy;
    u8 found;
    JGeometry::TVec2<f32> hit;
    JGeometry::TVec3f vel;
    JGeometry::TVec3f d;
    JGeometry::TVec3f fx1;
    JGeometry::TVec3f fx2;
    s32 kind;
    s32 j;
    int i;
    u8 held = fn_801C53C4(p);
    if (*(f32*)(p + 0x534) - *(f32*)(p + 0x52c) > sSlk2Zero
        && *(f32*)(p + 0x538) - *(f32*)(p + 0x530) > sSlk2Zero) {
        f32 s0 = *(f32*)(p + 0x60);
        f32 s1 = *(f32*)(p + 0x64);
        f32 s2 = *(f32*)(p + 0x68);
        f32 s3 = *(f32*)(p + 0x6c);
        found = 0;
        *(f32*)(p + 0x60) = *(f32*)(p + 0x52c);
        *(f32*)(p + 0x64) = *(f32*)(p + 0x530);
        *(f32*)(p + 0x68) = *(f32*)(p + 0x534);
        *(f32*)(p + 0x6c) = *(f32*)(p + 0x538);
        for (s32 i = 0; i < 4; i++) {
            if (i == Actor_FindOverlappingPlayer(p, &hit, 0, 1, i) && !tuOtherPlayer(p, i)) {
                hx = hit.x;
                hy = hit.y;
                found = 1;
                *(s32*)(p + 0x338) = i;
                fn_8023B6CC(i);
                fn_80237948(i, p + 0xc);
            }
        }
        *(f32*)(p + 0x60) = s0;
        *(f32*)(p + 0x64) = s1;
        *(f32*)(p + 0x68) = s2;
        *(f32*)(p + 0x6c) = s3;
        if (found) {
            who = *(s32*)(p + 0x338);
            tuPushAway(p, who);
            if (Cooldown_TryStartForPlayer(p + 0x1dc, who)) {
                PlayPlayerSoundByIndex(who, 0x20002);
                fx1.set(hx, hy, sSlk2Zero);
                fn_801CB4A4(*(s32*)(p + 0x4), &fx1, 0, 0);
            }
            Slk2_SetState(p, 0x20);
            *(u32*)(p + 0x230) |= 0x80000;
            return 0;
        }
    }
    f32 x0, y0, x1, y1;
    switch (*(s32*)(p + 0x248)) {
    case 0xe: case 0xf: case 0x11: case 0x1b: case 0x20:
    case 0x22: case 0x23: case 0x24: case 0x25: case 0x26: case 0x27: case 0x28:
        switch (*(s32*)(p + 0x98)) {
        case 0:
            x0 = lbl_8053EF38;
            y0 = lbl_8053EF3C;
            x1 = lbl_8053EF40;
            y1 = lbl_8053EF44;
            break;
        case 1:
            x0 = lbl_8053EF48;
            y0 = lbl_8053EF3C;
            x1 = lbl_8053EF4C;
            y1 = lbl_8053EF44;
            break;
        case 2:
            x0 = lbl_8053EF3C;
            y0 = lbl_8053EF38;
            x1 = lbl_8053EF44;
            y1 = lbl_8053EF40;
            break;
        case 3:
            x0 = lbl_8053EF3C;
            y0 = lbl_8053EF48;
            x1 = lbl_8053EF44;
            y1 = lbl_8053EF4C;
            break;
        }
        break;
    default:
        y0 = x0 = lbl_8053EF50;
        y1 = x1 = lbl_8053EF24;
        break;
    }
    if (x1 - x0 > sSlk2Zero && y1 - y0 > sSlk2Zero) {
        f32 s0 = *(f32*)(p + 0x60);
        f32 s1 = *(f32*)(p + 0x64);
        f32 s2 = *(f32*)(p + 0x68);
        f32 s3 = *(f32*)(p + 0x6c);
        found = 0;
        *(f32*)(p + 0x60) = x0;
        *(f32*)(p + 0x64) = y0;
        *(f32*)(p + 0x68) = x1;
        *(f32*)(p + 0x6c) = y1;
        for (s32 i = 0; i < 4; i++) {
            if (i != Actor_FindOverlappingPlayer(p, &hit, 0, 1, i)) continue;
            int direction = Actor_GetDirToPlayer(p, p + 0xc, i, 0);
            if (direction == *(s32*)(p + 0x98)) {
                if (held) {
                    fn_8023B6CC(i);
                fn_80237948(i, p + 0xc);
                } else if (!tuOtherPlayer(p, i)) {
                    hx = hit.x;
                    hy = hit.y;
                    found = 1;
                    *(s32*)(p + 0x338) = i;
                    fn_8023B6CC(i);
                    Player_HitGroupFromPosition(i, p + 0xc);
                }
            }
        }
        *(f32*)(p + 0x60) = s0;
        *(f32*)(p + 0x64) = s1;
        *(f32*)(p + 0x68) = s2;
        *(f32*)(p + 0x6c) = s3;
        if (found) {
            switch (*(s32*)(p + 0x98)) {
            case 0:
                hx = lbl_8053EF44 + *(f32*)(p + 0xc);
                break;
            case 1:
                hx = *(f32*)(p + 0xc) - lbl_8053EF44;
                break;
            case 2:
                hy = lbl_8053EF44 + *(f32*)(p + 0x10);
                break;
            case 3:
                hy = *(f32*)(p + 0x10) - lbl_8053EF44;
                break;
            }
            who = *(s32*)(p + 0x338);
            tuPushAway2(p, who);
            if (Cooldown_TryStartForPlayer(p + 0x1dc, who)) {
                Actor_PlaySound(p, 0x400d1, 0);
                fx2.set(hx, hy, sSlk2Zero);
                fn_801CB4A4(*(s32*)(p + 0x4), &fx2, 0, 0);
            }
            Slk2_SetState(p, 0x20);
            return 0;
        }
    }
    found = 0;
    if (*(f32*)(p + 0x68) - *(f32*)(p + 0x60) > sSlk2Zero
        && *(f32*)(p + 0x6c) - *(f32*)(p + 0x64) > sSlk2Zero) {
        u8 other = 0;
        for (i = 0; i < 4; i++) {
            if (i == Actor_FindOverlappingPlayer(p, 0, 0, 1, i)) {
                if (held) {
                    fn_8023B6CC(i);
                fn_80237948(i, p + 0xc);
                } else if (tuOtherPlayer(p, i)) {
                    other = 1;
                    *(s32*)(p + 0x590) = i;
                }
            }
        }
        if (other) {
            Actor_PlaySound(p, 0x400c0, 0);
            Actor_PlaySound(p, 0x400c7, 0);
            Slk2_SetState(p, 0x2a);
            if (*(s32*)(p + 0x564) == 3) {
                fn_8021CDE4(p, 2);
            }
            return 0;
        }
        if (!held) {
            vel = *(JGeometry::TVec3f*)(p + 0x3c);
            for (j = 0; j < 4; j++) {
                if (j == Actor_FindOverlappingPlayer(p, 0, &kind, 1, j)) {
                    if (Actor_ApplyHit(p, fn_8023B6CC(j), ((JGeometry::TVec3f*)GetPlayerPosition(j)), 0, kind, j)) {
                        found = 1;
                        *(s32*)(p + 0x338) = j;
                    }
                }
            }
            if (found) {
                y1 = *(f32*)(p + 0x10) - ((JGeometry::TVec3f*)GetPlayerPosition(*(s32*)(p + 0x338)))->y;
                f32 dx = *(f32*)(p + 0xc) - ((JGeometry::TVec3f*)GetPlayerPosition(*(s32*)(p + 0x338)))->x;
                d.set(dx, y1, 0.0f);
                d.normalize();
                ((JGeometry::TVec3f*)(p + 0x3c))->set(vel);
                d.scale(lbl_8053EF54);
                ((JGeometry::TVec3f*)(p + 0x3c))->add(d);
                *(f32*)(p + 0x44) = sSlk2Zero;
                *(s32*)(p + 0xf8) = 0;
                if (fn_8021D020(p) && *(s32*)(p + 0x564) == 2) {
                    *(u32*)(p + 0x230) |= 0x4000000;
                    *(s32*)(p + 0xd8) = 0x30;
                    *(s32*)(p + 0xdc) = 0x30;
                } else {
                    *(u32*)(p + 0x230) &= ~0x4000000;
                    *(s32*)(p + 0xd8) = 0x18;
                    *(s32*)(p + 0xdc) = 0x18;
                }
                Slk2_SetState(p, 0x21);
            }
        }
    }
    return found;
}

// MWCC generates the static initializer here to register the nine JAS pool destructors.
#include "JSystem/JAudio/JASFakeMatchFSA.h"
