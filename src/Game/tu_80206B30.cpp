#include "Game/esd/types.h"
#include "types.h"
#include "JSystem/JGeometry/Vec.h"
#include "Game/Tzok.h"

extern "C" const f32 sTzokZero;
extern "C" const f32 lbl_8053F8BC;
extern "C" const f32 lbl_8053F8C0;
extern "C" const f32 lbl_8053F8C4;
extern "C" u8 lbl_8053EFC0;
extern "C" u8 fn_8020609C(u8* p);
extern "C" u8 Actor_ResolveTerrainCollision(u8* p, u8* q, u8 c);
extern "C" u8 fn_801F2DB4(u8* p, u32 a, u32 b, u32 c);
extern "C" void Tzok_SetState(u8* p, s32 n);
extern "C" void* TzokManager_Get(void);
extern "C" u8 Tzok_IsSwitchSet(u8* p);
extern "C" u16 getMapCellType(f32* pos, s32 room);
extern "C" s32 v17__5ActorFiPf(u8* p, s32 a, f32* b);
extern "C" f32 sTzokOne;
extern "C" const f32 sTzokStealBoxMinX;
extern "C" const f32 sTzokStealBoxMinY;
extern "C" const f32 sTzokStealBoxMax;
extern "C" u8 sTzokVariantParams[];
extern "C" u8 Actor_GetOverlappingPlayerMask(u8* p, s32 n);
extern "C" void Actor_GetHitBoxCenter(u8* p, f32* out);
extern "C" u8 Actor_NeedsGbaToTvPos(u8* p, s32 i);
extern "C" void Area_GbaToTvPos(f32* a, f32* b);
extern "C" void Actor_GetHitBox(u8* p, f32* out);
extern "C" void fn_802397B4(f32* a, void* b, s32 c);
extern "C" void HitPlayerGroup(s32 i, s32 n, f32* v, s32 t);
extern "C" void Knockback_Start(u8* p, f32* v, f32 f, void* q, s32 n);
extern "C" void* GetPlayerPosition(s32 i);
static inline void xformVec(f32* pos, f32* out) {
    f32 src[3];
    src[0] = pos[0];
    src[1] = pos[1];
    src[2] = sTzokZero;
    Area_GbaToTvPos(src, out);
}
static inline void xformPos2(f32* pos, f32* dst) {
    JGeometry::TVec3f out;
    xformVec(pos, &out.x);
    dst[0] = out.x;
    dst[1] = out.y;
}
static inline void drawRect2(u8* p) {
    f32 rect[4];
    Actor_GetHitBox(p, rect);
    fn_802397B4(rect, *(void**)(p + 4), *(s32*)(p + 0x198));
}
extern "C" s32 fn_80206B30(u8* p1, s32 p2, f32* p3) {
    if (p1[0xc4] != 0 || *(s32*)(p1 + 0x248) == 3) {
        return 0;
    }
    switch (getMapCellType(p3, p2)) {
    case 0x39:
        return 0;
    case 0x20:
        if (*(u8*)TzokManager_Get() != 0 || (u8)Tzok_IsSwitchSet(p1)) {
            return 1;
        }
        if (*(s32*)(p1 + 0x248) == 4 && *(f32*)(p1 + 0x14) > sTzokOne) {
            return 0;
        }
    }
    return v17__5ActorFiPf(p1, p2, p3);
}

extern "C" u8 fn_80206C18(u8* p) {
    u8 ret = 0;
    if (!fn_8020609C(p) && !(*(u32*)(p + 0x230) & 0x1000) &&
        *(f32*)(p + 0x88) - *(f32*)(p + 0x80) > sTzokZero &&
        *(f32*)(p + 0x8c) - *(f32*)(p + 0x84) > sTzokZero) {
        ret = Actor_ResolveTerrainCollision(p, p + 0x264, lbl_8053EFC0);
    }
    return ret;
}

extern "C" u8 Tzok_CheckPlayerCollision(u8* actor) {
    // Test the steal box while chasing and recoil from the first player hit.
    TzokThief* thief = (TzokThief*)actor;
    u8 playerMask = 0;
    s32 player;
    f32 center[2];
    f32 hitPos[2];
    f32 minX, minY, maxX, maxY;

    if (thief->isHeld == 0 && thief->hitBoxMaxX - thief->hitBoxMinX > sTzokZero &&
        thief->hitBoxMaxY - thief->hitBoxMinY > sTzokZero && !Tzok_IsSwitchSet(actor)) {
        switch (thief->state) {
        case TZOK_CHASE_PLAYER:
            minX = thief->hitBoxMinX;
            minY = thief->hitBoxMinY;
            maxX = thief->hitBoxMaxX;
            maxY = thief->hitBoxMaxY;
            thief->hitBoxMinX = sTzokStealBoxMinX;
            thief->hitBoxMinY = sTzokStealBoxMinY;
            thief->hitBoxMaxX = sTzokStealBoxMax;
            thief->hitBoxMaxY = sTzokStealBoxMax;
            playerMask = Actor_GetOverlappingPlayerMask(actor, -1);
            thief->hitBoxMinX = minX;
            thief->hitBoxMinY = minY;
            thief->hitBoxMaxX = maxX;
            thief->hitBoxMaxY = maxY;
            if (playerMask != 0) {
                Actor_GetHitBoxCenter(actor, center);
                for (player = 0; player < 4; player++) {
                    if ((u8)playerMask & (1 << player)) {
                        if (Actor_NeedsGbaToTvPos(actor, player)) {
                            xformPos2(center, hitPos);
                        } else {
                            hitPos[0] = center[0];
                            hitPos[1] = center[1];
                        }
                        HitPlayerGroup(player, 0, hitPos, ((TzokVariantParams*)sTzokVariantParams)[thief->variant].hitAction);
                        if (thief->state != TZOK_WAIT) {
                            Knockback_Start(thief->knockback, hitPos, sTzokOne, GetPlayerPosition(player), TZOK_KNOCKBACK_FRAMES);
                            Tzok_SetState(actor, TZOK_WAIT);
                        }
                    }
                }
            }
            break;
        case TZOK_HIT:
        case TZOK_FALL:
        case TZOK_WANDER:
            break;
        default:
            drawRect2(actor);
            break;
        }
    }
    return playerMask;
}

extern "C" s32 Actor_FindOverlappingPlayer(u8* a, f32* b, u32* c, u32 e, s32 d);
extern "C" u32 Actor_ApplyHit(u8* a, u32 x, void* p, u32 d, u32 buf, s32 i);
extern "C" u32 fn_8023B6CC(s32 i);
extern "C" void* GetPlayerPosition(s32 i);
extern "C" void Tzok_SetState(u8* p, s32 type);
extern "C" u8 fn_80206EFC(u8* p) {
    u8 ret = 0;
    s32 i;
    u32 buf;

    if (p[0xc4] == 0 && *(s32*)(p + 0x248) != 3 && *(s32*)(p + 0x248) != 4 &&
        *(f32*)(p + 0x68) - *(f32*)(p + 0x60) > sTzokZero &&
        *(f32*)(p + 0x6c) - *(f32*)(p + 0x64) > sTzokZero) {
        for (i = 0; i < 4; i++) {
            if (i == Actor_FindOverlappingPlayer(p, 0, &buf, 1, i)) {
                fn_8023B6CC(i);
                if ((u8)Actor_ApplyHit(p, 0, GetPlayerPosition(i), 0, buf, i)) {
                    ret = 1;
                }
            }
        }
        if (ret) {
            Tzok_SetState(p, 7);
        }
    }
    return ret;
}

extern "C" u8 fn_80207004(u8* p) {
    u8 ret = 0;
    if (p[0xc4] == 0 && *(s32*)(p + 0x248) != 3 && *(s32*)(p + 0x248) != 4 &&
        *(f32*)(p + 0x68) - *(f32*)(p + 0x60) > sTzokZero &&
        *(f32*)(p + 0x6c) - *(f32*)(p + 0x64) > sTzokZero) {
        ret = fn_801F2DB4(p, 0x4e554c4c, 0x4e554c4c, 0);
        if (ret) {
            Tzok_SetState(p, 7);
        }
    }
    return ret;
}

extern "C" void fn_801F317C(void* p, void* box);
extern "C" s32 fn_8023AE34(void* box, s32 room, void* info);
extern "C" s32 fn_8023AA18(void* box, s32 room, void* info);
extern "C" s32 FindPlayerTouchingBox(void* box, s32 room, void* info);
extern "C" s32 fn_8023AD54(void* box, s32 room, void* info);
extern "C" u8 fn_801CC820(s32 idx, JGeometry::TVec3f* off);
extern "C" u8 fn_801CC538(s32 idx, void* info, JGeometry::TVec3f* out, s32* id);
extern "C" void fn_801CC640(s32 idx, s32* id, JGeometry::TVec3f* off);
extern "C" void Slk2_SetState(void* p, s32 st);
extern "C" s32 fn_802070B4(u8* p) {
    if (p[0xc4] != 0 || *(s32*)(p + 0x248) == 3 || *(s32*)(p + 0x248) == 4 ||
        *(f32*)(p + 0x78) - *(f32*)(p + 0x70) <= sTzokZero ||
        *(f32*)(p + 0x7c) - *(f32*)(p + 0x74) <= sTzokZero) {
        return 0;
    }
    s32 idx;
    s32 id = -1;
    u32 info[2];
    JGeometry::TVec3f alt;
    JGeometry::TVec3f off;
    u32 box[4];
    off.set(sTzokZero, sTzokZero, sTzokZero);
    u8 useOff = 0;
    u8 isB = 0;
    u8 isC = 0;
    fn_801F317C(p, box);
    idx = fn_8023AE34(box, *(s32*)(p + 0x4), info);
    if (idx >= 0) {
        useOff = fn_801CC820(idx, &off);
    } else if ((idx = fn_8023AA18(box, *(s32*)(p + 0x4), info)) >= 0) {
        isB = 1;
    } else if ((idx = FindPlayerTouchingBox(box, *(s32*)(p + 0x4), info)) >= 0) {
        isC = fn_801CC538(idx, info, &alt, &id);
    } else if ((idx = fn_8023AD54(box, *(s32*)(p + 0x4), info)) >= 0) {
        fn_801CC640(idx, &id, &off);
    }
    s32 r = 0;
    if (idx >= 0) {
        JGeometry::TVec3f d(*(JGeometry::TVec3f*)GetPlayerPosition(idx));
        s32 mode = 0;
        if (isB) {
            mode = 4;
        } else if (isC) {
            d.set(alt);
        } else {
            d.set(*(JGeometry::TVec3f*)(p + 0xc) - off);
            if (useOff) {
                mode = 3;
            }
        }
        r = Actor_ApplyHit(p, 0, &d, 0, mode, idx);
        if ((u8)r) {
            Tzok_SetState(p, 7);
        }
    }
    return r;
}

extern "C" void fn_802072E4(u8* p) {
    *(f32*)(p + 0x60) = lbl_8053F8BC;
    *(f32*)(p + 0x64) = lbl_8053F8C0;
    *(f32*)(p + 0x68) = lbl_8053F8C4;
    *(f32*)(p + 0x6c) = lbl_8053F8C4;
    *(f32*)(p + 0x70) = *(f32*)(p + 0x60);
    *(f32*)(p + 0x74) = *(f32*)(p + 0x64);
    *(f32*)(p + 0x78) = *(f32*)(p + 0x68);
    *(f32*)(p + 0x7c) = *(f32*)(p + 0x6c);
}
#include "JSystem/JAudio/JASFakeMatchFSA.h"
