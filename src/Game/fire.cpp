// TU 0x802ba558-0x802bc83c (actor FIRE).
// Function bodies from EverydaySimpleDev/FSA-Decomp (CC0), commit 09725c3.
#include "Game/esd/types.h"

#undef ALIGN_NEXT
#undef ALIGN_PREV
#undef ARRAY_SIZE
#undef ASM
#undef ATTRIBUTE_ALIGN
#undef IS_ALIGNED
#undef IS_NOT_ALIGNED
#undef MACROS_H
#undef MAX
#undef MIN
#undef NULL
#define NULL 0
#ifndef unknown
#define unknown jsys_unknown
#endif
#include "JSystem/JGeometry/Box.h"
#include "JSystem/JGeometry/Vec.h"

extern "C" char* fn_8020D58C(void);
extern "C" u8 fn_8020D6AC(char* a, s32 b, void* c, void* d, u32* e);
extern "C" s32 fn_80226AE0(void* a, s32 b);
extern "C" s32 MapData_GetTile(void* a, s32 b, s32 c);
extern "C" u8 fn_801EE3C0(u16 a);
extern "C" void fn_80226CA8(s32 a, s32 b, f32* c);
extern "C" u16 getMapCellType(void* a, s32 b);
extern "C" void* GetAreaManager(void);
extern u16 gTerrainByTileId[];
extern f32 lbl_80540B50;
extern f32 lbl_80540B54;
extern f32 lbl_80540B58;
extern const f32 lbl_80540B5C;
extern void* gGraphicsMgr;
extern f32 lbl_80540B60;
extern f32 lbl_80540B64;
extern f32 lbl_80540B68;
extern "C" u32 __cvt_fp2unsigned(f64);
extern "C" void* SpawnParticleEffect(s32 id, void* pos, s32 kind, s32 a, s32 b, s32 c, s32 d, s32 e, f32 scale);
extern s32 lbl_8046D388[];
void JPAGetXYZRotateMtx(s16 x, s16 y, s16 z, float (*m)[4]);

#define GAME_ACTOR_USE_SDK_VEC
#include "Game/Fire.h"


// The manager keeps two 0x784-byte tables; byte 1 selects the active one.
static inline u8 fireFindActor(int room, void* pos, void* handle, u32* names) {
    char* mgr = fn_8020D58C();
    return fn_8020D6AC(mgr + (u8)mgr[1] * 0x784 + 4, room, pos, handle, names);
}

// Check whether fire can spread to the target position and queue any tile effects.
extern "C" u8 fn_802BA558(FireSpreadState* fire, int roomOrCell, JGeometry::TVec3<f32> targetPosition) {
    u32 reactiveActors[5] = {'TOMI', 'IPOT', 'WDRY', 'ICEB', 'NULL'};
    JGeometry::TVec3<f32> tileCenter;
    s32 targetTile;
    s32 animation;
    s32 tileType;
    s32 cellIndex;
    u16 tileId;

    if (fire->fireType != 1) {
        reactiveActors[3] = 'NULL';
    }
    if (fireFindActor(roomOrCell, &targetPosition, *(void**)((char*)fire + 0x198), reactiveActors) == 1) {
        return 1;
    }
    if (fire->fireType != 3 && fire->fireType != 4) {
        if (fire->spreadCooldown == 0) {
            roomOrCell = fn_80226AE0(&targetPosition, fire->mRoom);
            cellIndex = roomOrCell;
            fire->tileId = MapData_GetTile(*(void**)((char*)gGraphicsMgr + 0x20), fire->mRoom, cellIndex);
            if (fn_801EE3C0(fire->tileId) == 1) {
                fn_80226CA8(cellIndex, fire->mRoom, &tileCenter.x);
                tileCenter.x += 8.0f;
                tileCenter.y += 8.0f;
                fire->v19(tileCenter, 0);
                fire->spreadCooldown = 5;
                fire->spreadEffectPending = 1;
                return 1;
            }
            fire->spreadEffectPending = 0;
            tileId = fire->tileId;
            if (tileId >= 0x140 && tileId <= 0x15f) {
                fire->spreadCooldown = 0x10;
                if (fire->blocksSpread == 0) {
                    fire->blocksSpread = 1;
                } else {
                    fire->blocksSpread = 0;
                }
                return 0;
            }
            if (tileId == 0x3eb || tileId == 0x34 || tileId == 0x33) {
                fn_80226CA8(roomOrCell, fire->mRoom, &tileCenter.x);
                tileCenter.x += 8.0f;
                tileCenter.y += 8.0f;
                fire->v19(tileCenter, 1);
                return 0;
            }
            fire->tileType = gTerrainByTileId[tileId];
            tileType = fire->tileType;
            if (tileType == 0 || tileType == 0x61) {
                goto reject;
            }
            if ((u32)(tileType - 2) <= 5) {
                goto reject;
            }
            if (tileType == 0x50) {
                goto reject;
            }
            if ((u32)(tileType - 0x27) <= 8) {
                goto reject;
            }
            if (tileType == 0x20) {
                goto reject;
            }
            if ((u32)(tileType - 0xc) <= 2) {
                goto reject;
            }
            if ((u32)(tileType - 0x39) <= 2) {
                goto reject;
            }
            if ((u32)(tileType - 0x23) <= 1) {
                goto reject;
            }
            if (tileType >= 4 && tileType <= 7) {
                goto reject;
            }
            if (tileType >= 0x18 && tileType <= 0x1f) {
                goto reject;
            }
            if ((u32)(tileType - 0x10) <= 6 || tileType == 0x17) {
                fire->spreadCooldown = 0x10;
                if (fire->blocksSpread == 0) {
                    fire->blocksSpread = 1;
                } else {
                    fire->blocksSpread = 0;
                }
                return 0;
            }
            u16 tile = fire->tileId;
            if (tile == 0x3a || (u16)(tile - 0x8b) <= 3 || tile == 0x3d) {
                return 0;
            }
            if (tileType == 0x25) {
                return *(u8*)((char*)GetAreaManager() + 0x171) == 0;
            }
            if (tileType == 0x26) {
                return *(u8*)((char*)GetAreaManager() + 0x171) == 1;
            }
            if (tileType == 0x22) {
                if (*(u8*)((char*)GetAreaManager() + 0x170) != 1) {
                    goto reject;
                }
            }
            if (fire->blocksSpread == 0) return 1;
            return 0;
        }
reject:
        return 0;
    } else {
        if (fire->spreadCooldown > 0) {
            return 0;
        }
        JGeometry::TVec3<f32> position(targetPosition);
        targetTile = (u16)getMapCellType(&position, roomOrCell);
        if (targetTile == 0) {
            goto end_reject;
        }
        if (targetTile >= 0x28 && targetTile <= 0x2b) {
            goto end_reject;
        }
        animation = *(s32*)((char*)fire + 0x98);
        switch (animation) {
        case 2: if (targetTile == 0x40) break; return 1;
        case 3: if (targetTile == 0x41) break; return 1;
        case 0: if (targetTile == 0x42) break; return 1;
        case 1: if (targetTile == 0x43) break; return 1;
        }
end_reject:
        return 0;
    }
}

extern "C" s32 fn_802BA9F0(char* p) { return *(s32*)(p + 0x260); }
extern "C" s32 fn_802BA9F8(char* p) { return *(s32*)(p + 0x264); }
extern "C" void fn_802BAA00(char* p) { *(u8*)(p + 0x11c) = 0; }

extern "C" void* GetAreaManager(void);
#pragma opt_propagation off
extern "C" void fn_802BAA0C(char* p, const f32* v) {
    f32 v3;
    f32 v2;
    f32 v1;
    f32 v0;
    f32 h;
    f32 bottom;
    f32 na;
    f32 nb;
    h = 0.5f;
    f32 x = h * (v[0] - v[2]) + v[2];
    bottom = v[3];
    f32 y = h * (v[1] - bottom) + bottom;
    ((JGeometry::TVec3<f32>*)(p + 0xc))->set(x, y, 0.0f);
    f32* w = (f32*)v;
    v0 = w[0];
    v1 = w[1];
    v2 = w[2];
    v3 = w[3];
    na = -x;
    nb = -y;
    *(f32*)(p + 0x60) = v0;
    *(f32*)(p + 0x64) = v1;
    *(f32*)(p + 0x68) = v2;
    *(f32*)(p + 0x6c) = v3;
    *(f32*)(p + 0x60) += na;
    *(f32*)(p + 0x64) += nb;
    *(f32*)(p + 0x68) += na;
    *(f32*)(p + 0x6c) += nb;
    *(f32*)(p + 0x80) = v0;
    *(f32*)(p + 0x84) = v1;
    *(f32*)(p + 0x88) = v2;
    *(f32*)(p + 0x8c) = v3;
    *(f32*)(p + 0x80) += na;
    *(f32*)(p + 0x84) += nb;
    *(f32*)(p + 0x88) += na;
    *(f32*)(p + 0x8c) += nb;

    if (*(s32*)(p + 0x268) == 1 || *(s32*)(p + 0x268) == 2) {
        s32 idx = *(s32*)(p + 0x4);
        u8* m = (u8*)GetAreaManager();
        if (m[idx + 0x131df] != 0) {
            if (*(s32*)(p + 0x98) < 2) {
                *(f32*)(p + 0x84) += lbl_80540B5C;
                *(f32*)(p + 0x8c) -= lbl_80540B5C;
            } else {
                *(f32*)(p + 0x80) += lbl_80540B5C;
                *(f32*)(p + 0x88) -= lbl_80540B5C;
            }
        }
    }
}
#pragma opt_propagation reset
// fn_802BAB80 - FIRE: snap back to the saved position, or play the
// extinguish sound and delete.
struct FireVec { f32 x, y, z; };
struct FireVT {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void kill();
};
extern "C" void Actor_PlaySound(void* this_, s32 p1, s32 p2);
extern "C" void fn_802BAB80(char* p) {
    if (*(u8*)(p + 0x291) == 1) {
        *(JGeometry::TVec3<f32>*)(p + 0xc) = *(JGeometry::TVec3<f32>*)(p + 0x248);
    } else {
        Actor_PlaySound(p, 0x3002e, 0);
        ((FireVT*)p)->kill();
    }
}

// ---- fn_802BBDFC_dtor.cpp ----
extern "C" void* GetActorPool(void);
extern "C" s32 Actor_CreateByID(void* base, u32 fourCC, u32 owner, void* posPtr, u32 param, s32 p6, s32 p7);

extern "C" void fn_802BABEC(char* p, void* pos, u8 flag) {
    if (flag == 0) {
        if (*(s32*)(p + 0x264) == 0 || *(s32*)(p + 0x264) == 1 || *(s32*)(p + 0x264) == 5) {
            s32 n = *(s32*)(p + 0x260);
            if (n < 0) {
                Actor_CreateByID(GetActorPool(), 'BLZE', *(u32*)(p + 0x4), pos,
                                 (*(s32*)(p + 0x98) << 4) | 0xf, -1, -1);
            } else {
                Actor_CreateByID(GetActorPool(), 'BLZE', *(u32*)(p + 0x4), pos,
                                 (*(s32*)(p + 0x98) << 4) | n, -1, *(s32*)(p + 0x110));
            }
        }
    } else {
        Actor_CreateByID(GetActorPool(), 'BLZE', *(u32*)(p + 0x4), pos,
                         (*(s32*)(p + 0x98) << 4) | 0x18f, -1, -1);
    }
}

extern "C" s32 ActorPool_FindNextOfType(void*, u32, s32);
extern "C" char* ActorPool_GetByHandle(void*, s32);
extern "C" BOOL fn_802BACE4(char* p) {
    if (*(s32*)(p + 0x264) != 0) {
        return FALSE;
    }
    f32 x0 = *(f32*)(p + 0x60);
    f32 y0 = *(f32*)(p + 0x64);
    f32 x1 = *(f32*)(p + 0x68);
    f32 y1 = *(f32*)(p + 0x6c);
    f32 px = *(f32*)(p + 0xc);
    f32 py = *(f32*)(p + 0x10);
    x0 += px;
    y0 += py;
    x1 += px;
    y1 += py;
    s32 idx = -1;
    for (;;) {
        idx = ActorPool_FindNextOfType(GetActorPool(), 'ICEB', idx);
        if (idx < 0) {
            return FALSE;
        }
        char* o = ActorPool_GetByHandle(GetActorPool(), idx);
        if (o == NULL || *(s32*)(p + 4) != *(s32*)(o + 4)) {
            continue;
        }
        f32 ox0 = *(f32*)(o + 0x60);
        f32 oy0 = *(f32*)(o + 0x64);
        f32 ox1 = *(f32*)(o + 0x68);
        f32 oy1 = *(f32*)(o + 0x6c);
        f32 opx = *(f32*)(o + 0xc);
        f32 opy = *(f32*)(o + 0x10);
        ox0 += opx;
        oy0 += opy;
        ox1 += opx;
        oy1 += opy;
        if (ox0 <= x0) ox0 = x0;
        if (oy0 <= y0) oy0 = y0;
        if (ox1 >= x1) ox1 = x1;
        if (oy1 >= y1) oy1 = y1;
        bool hit = false;
        if (ox1 >= ox0 && oy1 >= oy0) {
            hit = true;
        }
        if (hit) {
            return TRUE;
        }
    }
}

extern "C" void fn_802BAE78(char* p) {
    s32 r30;
    s32 kind = 0;
    s32 mode;
    s32 st = *(s32*)(p + 0x264);

    if (st != 3 && st != 4) {
        if (st == 0) {
            *(f32*)(p + 0xc) = (f32)(s32)(__cvt_fp2unsigned(*(f32*)(p + 0xc)) & ~0xF);
            *(f32*)(p + 0x10) = (f32)(s32)(__cvt_fp2unsigned(*(f32*)(p + 0x10)) & ~0xF);
            switch (*(s32*)(p + 0x98)) {
            case 0:
                *(f32*)(p + 0xc) += 24.0f;
                *(f32*)(p + 0x10) += 8.0f;
                break;
            case 1:
                *(f32*)(p + 0xc) -= 8.0f;
                *(f32*)(p + 0x10) += 8.0f;
                break;
            case 2:
                *(f32*)(p + 0xc) += 8.0f;
                *(f32*)(p + 0x10) += 16.0f;
                break;
            case 3:
                *(f32*)(p + 0xc) += 8.0f;
                *(f32*)(p + 0x10) -= 8.0f;
                break;
            }
            if (*(s32*)(p + 0x264) == 0) {
                if (*(s32*)(p + 4) < 8) {
                    SpawnParticleEffect(*(s32*)(p + 4), p + 0xc, 0x19d, 0, 0, 0, 0, 1, lbl_80540B68);
                }
                if (*(s32*)(p + 4) < 8) {
                    *(u8*)(p + 0x11c) = 0;
                } else {
                    *(s32*)(p + 0x238) = 4;
                    *(s32*)(p + 0x26c) = 0;
                    *(s32*)(p + 0x270) = 0;
                }
            } else {
                *(u8*)(p + 0x11c) = 0;
            }
        } else {
            *(JGeometry::TVec3<f32>*)(p + 0xc) = *(JGeometry::TVec3<f32>*)(p + 0x248);
            *(u8*)(p + 0x11c) = 0;
        }
        if ((u8)fn_802BACE4(p) == 1) {
            return;
        }
        kind = 0;
        if (*(s32*)(p + 0x264) == 5) {
            kind = 4;
        }
        if (*(s32*)(p + 0x264) == 5 && *(u8*)(p + 0x291) == 0) {
            r30 = *(s32*)(p + 4);
            if (r30 < 8) {
                SpawnParticleEffect(r30, p + 0xc, 0x19d, 0, 0, 0, 0, 1, lbl_80540B68);
            } else {
                Actor_CreateByID(GetActorPool(), 'KMRI', r30, p + 0xc, 6, -1, -1);
            }
        } else {
            r30 = *(s32*)(p + 0x260);
            if (r30 < 0) {
                Actor_CreateByID(GetActorPool(), 'BLZE', *(s32*)(p + 4), p + 0xc,
                                 (*(s32*)(p + 0x98) << 4) | (kind << 6) | 0xf, -1, -1);
            } else {
                Actor_CreateByID(GetActorPool(), 'BLZE', *(s32*)(p + 4), p + 0xc,
                                 r30 | ((*(s32*)(p + 0x98) << 4) | (kind << 6)), -1, *(s32*)(p + 0x110));
            }
        }
    } else {
        if (*(s32*)(p + 4) < 8) {
            *(u8*)(p + 0x11c) = 0;
        } else {
            *(s32*)(p + 0x238) = 4;
            *(s32*)(p + 0x26c) = 0;
            *(s32*)(p + 0x270) = 0;
        }
    }

    if (*(char**)(p + 0x230) != 0) {
        char* e = *(char**)(p + 0x230);
        *(u32*)(e + 0xf4) |= 1;
        *(s32*)(e + 0x24) = 1;
        *(s32*)(p + 0x230) = 0;
    }
    if (*(char**)(p + 0x234) != 0) {
        char* e = *(char**)(p + 0x234);
        *(u32*)(e + 0xf4) |= 1;
        *(s32*)(e + 0x24) = 1;
        *(s32*)(p + 0x234) = 0;
    }
}

extern f32 lbl_80540B50;
extern f32 lbl_80540B64;
extern f32 lbl_80540B78;
extern f32 lbl_80540B7C;
extern void* gGraphicsMgr;
extern "C" u8 fn_8022CCAC(void* p);
extern "C" u8 Players_GetField_0x454(void* p);
extern "C" void Actor_SyncSpriteToGba(void* a, s32 b, void* c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 i, s32 j);
#include "JSystem/JUtility/TColor.h"
extern "C" void LightRenderer_DrawShadow(void* mgr, s32 room, JGeometry::TVec3<f32>* pos, GXColor color, f32 size);
static inline void drawShadow(s32 room, JGeometry::TVec3<f32>* pos, f32 size, u8 alpha = 0x80) {
    LightRenderer_DrawShadow(*(void**)((char*)gGraphicsMgr + 0x2c), room, pos, JUtility::TColor(0, 0, 0, alpha), size);
}
// Sync the fire sprite in GBA rooms or draw its direction-adjusted shadow on the TV.
extern "C" void Fire_DrawShadowOrSyncGbaSprite(char* fire) {
    enum { FIRST_GBA_ROOM = 8, OFFSET_FRAME_BASE = 0xF1, CENTERED_FRAME_BASE = 0x109 };
    s32 fireType;
    s32 flipX;
    s32 room;
    s32 direction;

    fireType = ((FireSpreadState*)fire)->fireType;
    if (fireType == 5) {
        return;
    }
    if (fireType == 6) {
        return;
    }
    JGeometry::TVec3<f32> drawPos(*(JGeometry::TVec3<f32>*)(fire + 0xc));
    flipX = *(s32*)(fire + 0x268) == 2 ? 1 : 0;
    room = (s32)((FireSpreadState*)fire)->mRoom;
    if (room >= FIRST_GBA_ROOM) {
        if (fireType == 0 || fireType == 3 || fireType == 4 || fireType == 5) {
            Actor_SyncSpriteToGba(*(void**)(fire + 0x198), room, fire + 0xc, CENTERED_FRAME_BASE + *(s32*)(fire + 0x26c) + *(s32*)(fire + 0x270), flipX != 0, 2, -1, 1, 0, 0);
            return;
        }
        if (fireType == 1) {
            if (fn_8022CCAC(*(void**)(fire + 0x260))) {
                return;
            }
            if (Players_GetField_0x454(*(void**)(fire + 0x260))) {
                return;
            }
        }
        direction = (s32)((FireSpreadState*)fire)->field_98;
        switch (direction) {
        case 0:
            drawPos.x -= lbl_80540B64;
            break;
        case 1:
            drawPos.x += lbl_80540B64;
            break;
        case 2:
            drawPos.y -= lbl_80540B64;
            break;
        case 3:
            drawPos.y += lbl_80540B64;
            break;
        }
        Actor_SyncSpriteToGba(*(void**)(fire + 0x198), (s32)((FireSpreadState*)fire)->mRoom, &drawPos, OFFSET_FRAME_BASE + *(s32*)(fire + 0x26c) + *(s32*)(fire + 0x270), flipX != 0, 2, -1, 1, 0, 0);
        return;
    } else {
        direction = (s32)((FireSpreadState*)fire)->field_98;
        switch (direction) {
        case 0:
            drawPos.x -= lbl_80540B78;
            drawPos.y -= lbl_80540B50;
            break;
        case 1:
            drawPos.x += lbl_80540B78;
            drawPos.y -= lbl_80540B50;
            break;
        case 2:
            drawPos.y -= lbl_80540B50;
            break;
        case 3:
        default:
            break;
        }
    }
    drawShadow((s32)((FireSpreadState*)fire)->mRoom, &drawPos, lbl_80540B7C);
}

extern f32 lbl_80540B58;
extern f32 lbl_80540B80;
extern f32 lbl_80540B84;
extern f32 lbl_80540B88;
extern f32 lbl_80540B8C;
extern char* gGameContext;
extern "C" u8 Actor_ResolveTerrainCollision(void* this_, s32 a, s32 b);
extern "C" u8 Actor_HitOverlappingPlayers(void* this_, s32 a, s32 b, s32 c);
extern "C" u8 fn_801F2B20(void* this_, s32 a);
extern "C" void ApproachClamped(f32* v, f32 target, f32 a, f32 b);
extern "C" s32 fn_80239A74(f32* box, s32 room, s32 dir, s32 a, s32 b);
extern "C" void Camera_AddFocusPoint(void* a, void* b);
extern "C" void PlayPlayerSoundByIndex(s32 i, s32 v);
extern "C" void fn_802BB468(char* p) {
    s32 t;
    s32 r30;
    s32 room;

    switch (*(s32*)(p + 0x238)) {
    case 0: {
        if (*(s32*)(p + 0x278) != (room = *(s32*)(p + 4))) {
            t = *(s32*)(p + 0x264);
            if (t == 0 || t == 3 || t == 4 || t == 5) {
                if (room < 8) {
                    JGeometry::TVec3<f32> pos = *(JGeometry::TVec3<f32>*)(p + 0xc);
                    switch (*(s32*)(p + 0x98)) {
                    case 0:
                        pos.x += lbl_80540B50;
                        break;
                    case 1:
                        pos.x -= lbl_80540B50;
                        break;
                    case 2:
                        pos.y += lbl_80540B50;
                        break;
                    case 3:
                        pos.y -= lbl_80540B50;
                        break;
                    }
                    *(void**)(p + 0x230) = SpawnParticleEffect(*(s32*)(p + 4), &pos, 0x19b, 0, 0, 0, 0, 1, lbl_80540B68);
                    if (*(void**)(p + 0x230) != NULL) {
                        JPAGetXYZRotateMtx(0, lbl_8046D388[*(s32*)(p + 0x98)], 0, (float (*)[4])((char*)*(void**)(p + 0x230) + 0x68));
                    }
                    *(void**)(p + 0x234) = SpawnParticleEffect(*(s32*)(p + 4), &pos, 0x19c, 0, 0, 0, 0, 1, lbl_80540B68);
                    if (*(void**)(p + 0x234) != NULL) {
                        JPAGetXYZRotateMtx(0, lbl_8046D388[*(s32*)(p + 0x98)], 0, (float (*)[4])((char*)*(void**)(p + 0x234) + 0x68));
                    }
                } else {
                    if (*(char**)(p + 0x230) != 0) {
                        char* e = *(char**)(p + 0x230);
                        *(u32*)(e + 0xf4) |= 1;
                        *(s32*)(e + 0x24) = 1;
                        *(s32*)(p + 0x230) = 0;
                    }
                    if (*(char**)(p + 0x234) != 0) {
                        char* e = *(char**)(p + 0x234);
                        *(u32*)(e + 0xf4) |= 1;
                        *(s32*)(e + 0x24) = 1;
                        *(s32*)(p + 0x234) = 0;
                    }
                }
                *(s32*)(p + 0x278) = *(s32*)(p + 4);
            }
        }
        if (*(s32*)(p + 0x264) == 3 || *(s32*)(p + 0x264) == 4) {
            if ((u8)((Actor*)p)->v11()) {
                if (*(u8*)(p + 0x292) == 1) {
                    *(u8*)(p + 0x293) = 1;
                } else {
                    return;
                }
            }
        }
        t = *(s32*)(p + 0x264);
        if ((t == 0 || t == 3 || t == 4) && *(void**)(p + 0x230) != NULL) {
            JGeometry::TVec3<f32> pos = *(JGeometry::TVec3<f32>*)(p + 0xc);
            switch (*(s32*)(p + 0x98)) {
            case 0:
                pos.x += lbl_80540B50;
                break;
            case 1:
                pos.x -= lbl_80540B50;
                break;
            case 2:
                pos.y += lbl_80540B50;
                break;
            case 3:
                pos.y -= lbl_80540B50;
                break;
            }
            char* e = *(char**)(p + 0x230);
            *(f32*)(e + 0xa4) = pos.x;
            *(f32*)(e + 0xa8) = pos.y;
            *(f32*)(e + 0xac) = pos.z;
            e = *(char**)(p + 0x234);
            *(f32*)(e + 0xa4) = pos.x;
            *(f32*)(e + 0xa8) = pos.y;
            *(f32*)(e + 0xac) = pos.z;
            if (*(u8*)(p + 0x293) == 1) {
                *(f32*)(p + 0x28c) -= 0.03f;
                if (*(f32*)(p + 0x28c) < 0.05f) {
                    ((Actor*)p)->detach();
                    return;
                }
                f32 s = *(f32*)(p + 0x28c);
                e = *(char**)(p + 0x230);
                *(f32*)(e + 0xb0) = s;
                *(f32*)(e + 0xb4) = s;
                s = *(f32*)(p + 0x28c);
                e = *(char**)(p + 0x234);
                *(f32*)(e + 0xb0) = s;
                *(f32*)(e + 0xb4) = s;
            }
        }
        f32 box[4];
        f32 px;
        f32 py;
        box[0] = *(f32*)(p + 0x60);
        box[1] = *(f32*)(p + 0x64);
        box[2] = *(f32*)(p + 0x68);
        box[3] = *(f32*)(p + 0x6c);
        py = *(f32*)(p + 0x10);
        px = *(f32*)(p + 0xc);
        box[0] += px;
        box[1] += py;
        box[2] += px;
        box[3] += py;
        t = *(s32*)(p + 0x264);
        if (t == 0 || t == 3 || t == 4) {
            if (*(u8*)(p + 0x293) == 0) {
                ApproachClamped((f32*)(p + 0x3c), *(f32*)(p + 0x23c), lbl_80540B88, lbl_80540B68);
                ApproachClamped((f32*)(p + 0x40), *(f32*)(p + 0x240), lbl_80540B88, lbl_80540B68);
            } else {
                ApproachClamped((f32*)(p + 0x3c), lbl_80540B58, lbl_80540B8C, lbl_80540B88);
                ApproachClamped((f32*)(p + 0x40), lbl_80540B58, lbl_80540B8C, lbl_80540B88);
            }
            *(JGeometry::TVec3<f32>*)(p + 0xc) += *(JGeometry::TVec3<f32>*)(p + 0x3c);
        }
        *(JGeometry::TVec3<f32>*)(p + 0x248) = *(JGeometry::TVec3<f32>*)(p + 0xc);
        t = *(s32*)(p + 0x264);
        if (t != 2 && (u32)(t - 3) > 2) {
            r30 = *(s32*)(p + 0x114);
            if (((u8*)gGameContext)[0x7f] == 1) {
                r30 = 0;
            }
            if (t == 1) {
                if (fn_8022CCAC(*(void**)(p + 0x260))) {
                    goto tail;
                }
                if (Players_GetField_0x454(*(void**)(p + 0x260))) {
                    goto tail;
                }
            }
            if (Actor_HitOverlappingPlayers(p, r30, *(s32*)(p + 0x260), 0x16) || fn_801F2B20(p, 5)) {
                if (*(s32*)(p + 0x264) == 0) {
                    if (*(s32*)(p + 4) < 8) {
                        *(u8*)(p + 0x11c) = 0;
                    } else {
                        *(s32*)(p + 0x238) = 4;
                        *(s32*)(p + 0x26c) = 0;
                        *(s32*)(p + 0x270) = 0;
                    }
                } else if (Actor_ResolveTerrainCollision(p, 0, 0)) {
                    ((FireActorInterface*)p)->v20();
                }
            } else {
                if (Actor_ResolveTerrainCollision(p, 0, 0)) {
                    ((FireActorInterface*)p)->v20();
                }
                if (*(u8*)(p + 0x11c) != 0 && *(s32*)(p + 0x264) == 0 && *(s32*)(p + 0x268) == 2 &&
                    *(u8*)(p + 0x290) == 0) {
                    *(JGeometry::TVec3<f32>*)(p + 0x248) = *(JGeometry::TVec3<f32>*)(p + 0xc);
                    r30 = *(s32*)(p + 0x254);
                    *(s32*)(p + 0x254) = 0;
                    switch (*(s32*)(p + 0x98)) {
                    case 0:
                    case 1:
                        *(f32*)(p + 0x10) += lbl_80540B64;
                        break;
                    case 2:
                    case 3:
                        *(f32*)(p + 0xc) += lbl_80540B64;
                        break;
                    }
                    if (Actor_ResolveTerrainCollision(p, 0, 0)) {
                        ((FireActorInterface*)p)->v20();
                    }
                    if (*(s32*)(p + 0x254) == 0) {
                        *(s32*)(p + 0x254) = r30;
                    }
                    *(JGeometry::TVec3<f32>*)(p + 0xc) = *(JGeometry::TVec3<f32>*)(p + 0x248);
                }
            }
        } else {
            r30 = -1;
            if (t == 3 || t == 4) {
                r30 = fn_80239A74(box, *(s32*)(p + 4), *(s32*)(p + 0x98), 0, 0);
            }
            t = *(s32*)(p + 0x264);
            if ((t == 3 || t == 4) && r30 >= 0) {
                SpawnParticleEffect(*(s32*)(p + 4), p + 0xc, 0x19d, 0, 0, 0, 0, 1, *(f32*)(p + 0x28c));
                PlayPlayerSoundByIndex(r30, 0x20050);
                *(s32*)(p + 0x25c) = 5;
                *(s32*)(p + 0x238) = 5;
            } else if (t != 5 && *(u8*)(p + 0x293) == 0) {
                Actor_HitOverlappingPlayers(p, -0x64, -1, 1);
            }
            if (Actor_ResolveTerrainCollision(p, 0, 0)) {
                if (*(s32*)(p + 0x264) == 3 || *(s32*)(p + 0x264) == 4) {
                    SpawnParticleEffect(*(s32*)(p + 4), p + 0xc, 0x19d, 0, 0, 0, 0, 1, *(f32*)(p + 0x28c));
                    Actor_PlaySound(p, 0x3002e, 0);
                    ((Actor*)p)->v07();
                } else {
                    *(s32*)(p + 0x25c) = 5;
                    *(s32*)(p + 0x238) = 5;
                }
            }
        }
    tail:
        if (*(s32*)(p + 4) >= 8) {
            t = *(s32*)(p + 0x264);
            if (t == 0 || t == 3 || t == 4) {
                *(s32*)(p + 0x274) = *(s32*)(p + 0x274) - 1;
                if (*(s32*)(p + 0x238) == 0 && *(s32*)(p + 0x274) == 0) {
                    *(s32*)(p + 0x274) = 2;
                    *(s32*)(p + 0x270) = *(s32*)(p + 0x270) + 1;
                    if (*(s32*)(p + 0x270) >= 4) {
                        *(s32*)(p + 0x270) = 0;
                    }
                }
            } else {
                *(s32*)(p + 0x270) = *(s32*)(p + 0x270) + 1;
                if (*(s32*)(p + 0x270) >= 6) {
                    *(s32*)(p + 0x270) = 3;
                }
            }
        }
        if (*(s32*)(p + 0x264) == 5 && *(u8*)(p + 0x11c) != 0) {
            *(s32*)(p + 0x270) = 0;
            if (*(s32*)(p + 0x280) == 0) {
                if (Actor_ResolveTerrainCollision(p, 0, 0)) {
                    ((FireActorInterface*)p)->v20();
                }
                ((Actor*)p)->v07();
            } else {
                *(s32*)(p + 0x280) = *(s32*)(p + 0x280) - 1;
            }
        }
        break;
    }
    case 4:
        *(s32*)(p + 0x270) = *(s32*)(p + 0x270) + 1;
        if (*(s32*)(p + 0x270) >= 0x10) {
            *(u8*)(p + 0x11c) = 0;
        }
        break;
    case 5:
        if (*(s32*)(p + 0x25c) == 0) {
            Actor_PlaySound(p, 0x3002e, 0);
            ((Actor*)p)->v07();
        } else {
            *(s32*)(p + 0x25c) = *(s32*)(p + 0x25c) - 1;
        }
        break;
    }

    if (*(s32*)(p + 0x264) == 0) {
        Camera_AddFocusPoint(*(void**)((char*)gGraphicsMgr + 0x24), p + 0xc);
    }
    if (*(s32*)(p + 0x254) != 0) {
        *(s32*)(p + 0x254) = *(s32*)(p + 0x254) - 1;
    }
}

extern "C" void __dt__5ActorFv(void* this_, int flag);
extern "C" void __dl__FPv(void* this_);
extern "C" void ReleaseEmitter(void* handle);
extern void* lbl_804A89F0[];

extern "C" void* fn_802BBDFC(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        *(void**)this_ = lbl_804A89F0;
        char* p = (char*)this_;
        void* h1 = *(void**)(p + 0x230);
        if (h1 != 0) {
            ReleaseEmitter(h1);
        }
        void* h2 = *(void**)(p + 0x234);
        if (h2 != 0) {
            ReleaseEmitter(h2);
        }
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

void JPAGetXYZRotateMtx(s16 x, s16 y, s16 z, float (*m)[4]);
extern s32 lbl_8046D388[];
extern "C" void fn_802BBE80(char* p) {
    *(u32*)(p + 0x284) = (*(u32*)(p + 0x90) >> 11) & 1;
    *(u32*)(p + 0x98) = (*(u32*)(p + 0x90) >> 4) & 3;
    *(u32*)(p + 0x260) = *(u32*)(p + 0x90) & 3;
    *(u8*)(p + 0x292) = (*(u32*)(p + 0x90) >> 16) & 1;
    *(u8*)(p + 0x293) = 0;
    *(f32*)(p + 0x28c) = 1.0f;
    if (*(s32*)(p + 0x260) == 0xf) {
        *(s32*)(p + 0x260) = -1;
    }
    *(u32*)(p + 0x264) = (*(u32*)(p + 0x90) >> 6) & 0xf;
    *(u32*)(p + 0x268) = (*(u32*)(p + 0x90) >> 12) & 0xf;
    if (*(s32*)(p + 0x268) < 2) {
        s32 idx = *(s32*)(p + 4);
        u8* mgr = (u8*)GetAreaManager();
        if ((mgr + 0x10000)[idx + 0x31df] != 0) {
            if (*(s32*)(p + 0x98) < 2) {
                *(f32*)(p + 0x80) = -6.0f;
                *(f32*)(p + 0x84) = -4.0f;
                *(f32*)(p + 0x88) = 6.0f;
                *(f32*)(p + 0x8c) = 4.0f;
            } else {
                *(f32*)(p + 0x80) = -4.0f;
                *(f32*)(p + 0x84) = -6.0f;
                *(f32*)(p + 0x88) = 4.0f;
                *(f32*)(p + 0x8c) = 6.0f;
            }
        } else {
            *(f32*)(p + 0x80) = -6.0f;
            *(f32*)(p + 0x84) = -6.0f;
            *(f32*)(p + 0x88) = 6.0f;
            *(f32*)(p + 0x8c) = 6.0f;
        }
        *(f32*)(p + 0x60) = -6.0f;
        *(f32*)(p + 0x64) = -6.0f;
        *(f32*)(p + 0x68) = 6.0f;
        *(f32*)(p + 0x6c) = 6.0f;
    } else {
        *(f32*)(p + 0x60) = -12.0f;
        *(f32*)(p + 0x64) = -12.0f;
        *(f32*)(p + 0x68) = 12.0f;
        *(f32*)(p + 0x6c) = 12.0f;
        *(f32*)(p + 0x80) = -12.0f;
        *(f32*)(p + 0x84) = -12.0f;
        *(f32*)(p + 0x88) = 12.0f;
        *(f32*)(p + 0x8c) = 12.0f;
    }
    switch (*(s32*)(p + 0x98)) {
    case 0:
        if (*(s32*)(p + 0x264) == 3) {
            *(f32*)(p + 0x23c) = 1.5f;
            *(f32*)(p + 0x240) = 0.0f;
            *(f32*)(p + 0x244) = 0.0f;
        } else if (*(s32*)(p + 0x264) == 4) {
            *(f32*)(p + 0x23c) = 0.7f;
            *(f32*)(p + 0x240) = 0.0f;
            *(f32*)(p + 0x244) = 0.0f;
        } else {
            *(f32*)(p + 0x23c) = 2.0f;
            *(f32*)(p + 0x240) = 0.0f;
            *(f32*)(p + 0x244) = 0.0f;
        }
        if (*(s32*)(p + 0x264) == 0 || *(s32*)(p + 0x264) == 3 || *(s32*)(p + 0x264) == 4) {
            *(s32*)(p + 0x26c) = 0x10;
        } else {
            *(s32*)(p + 0x26c) = 0;
        }
        break;
    case 1:
        if (*(s32*)(p + 0x264) == 3) {
            *(f32*)(p + 0x23c) = -1.5f;
            *(f32*)(p + 0x240) = 0.0f;
            *(f32*)(p + 0x244) = 0.0f;
        } else if (*(s32*)(p + 0x264) == 4) {
            *(f32*)(p + 0x23c) = -0.7f;
            *(f32*)(p + 0x240) = 0.0f;
            *(f32*)(p + 0x244) = 0.0f;
        } else {
            *(f32*)(p + 0x23c) = -2.0f;
            *(f32*)(p + 0x240) = 0.0f;
            *(f32*)(p + 0x244) = 0.0f;
        }
        if (*(s32*)(p + 0x264) == 0 || *(s32*)(p + 0x264) == 3 || *(s32*)(p + 0x264) == 4) {
            *(s32*)(p + 0x26c) = 0x14;
        } else {
            *(s32*)(p + 0x26c) = 6;
        }
        break;
    case 2:
        if (*(s32*)(p + 0x264) == 3) {
            *(f32*)(p + 0x23c) = 0.0f;
            *(f32*)(p + 0x240) = 1.5f;
            *(f32*)(p + 0x244) = 0.0f;
        } else if (*(s32*)(p + 0x264) == 4) {
            *(f32*)(p + 0x23c) = 0.0f;
            *(f32*)(p + 0x240) = 0.7f;
            *(f32*)(p + 0x244) = 0.0f;
        } else {
            *(f32*)(p + 0x23c) = 0.0f;
            *(f32*)(p + 0x240) = 2.0f;
            *(f32*)(p + 0x244) = 0.0f;
        }
        if (*(s32*)(p + 0x264) == 0 || *(s32*)(p + 0x264) == 3 || *(s32*)(p + 0x264) == 4) {
            *(s32*)(p + 0x26c) = 0x18;
        } else {
            *(s32*)(p + 0x26c) = 0xc;
        }
        break;
    case 3:
        if (*(s32*)(p + 0x264) == 3) {
            *(f32*)(p + 0x23c) = 0.0f;
            *(f32*)(p + 0x240) = -1.5f;
            *(f32*)(p + 0x244) = 0.0f;
        } else if (*(s32*)(p + 0x264) == 4) {
            *(f32*)(p + 0x23c) = 0.0f;
            *(f32*)(p + 0x240) = -0.7f;
            *(f32*)(p + 0x244) = 0.0f;
        } else {
            *(f32*)(p + 0x23c) = 0.0f;
            *(f32*)(p + 0x240) = -2.0f;
            *(f32*)(p + 0x244) = 0.0f;
        }
        if (*(s32*)(p + 0x264) == 0 || *(s32*)(p + 0x264) == 3 || *(s32*)(p + 0x264) == 4) {
            *(s32*)(p + 0x26c) = 0x1c;
        } else {
            *(s32*)(p + 0x26c) = 0x12;
        }
        break;
    }
    if (*(s32*)(p + 0x264) == 5) {
        *(s32*)(p + 0x26c) = 0x20;
    }
    *(s32*)(p + 0x254) = 0;
    if (*(s32*)(p + 0x264) == 3 || *(s32*)(p + 0x264) == 4) {
        *(s32*)(p + 0x254) = 0x28;
    }
    *(s32*)(p + 0x230) = 0;
    *(s32*)(p + 0x234) = 0;
    *(s32*)(p + 0x25c) = 0;
    *(s32*)(p + 0x280) = 0;
    if (*(s32*)(p + 0x264) == 5) {
        *(s32*)(p + 0x280) = 5;
        *(f32*)(p + 0x23c) = 0.0f;
        *(f32*)(p + 0x240) = 0.0f;
        *(f32*)(p + 0x244) = 0.0f;
        switch (*(s32*)(p + 0x98)) {
        case 0:
            *(f32*)(p + 0xc) += 16.0f;
            break;
        case 1:
            *(f32*)(p + 0xc) -= 16.0f;
            break;
        case 2:
            *(f32*)(p + 0x10) += 16.0f;
            break;
        case 3:
            *(f32*)(p + 0x10) -= 16.0f;
            break;
        }
    }
    s32 st = *(s32*)(p + 0x264);
    if (st == 0 || st == 3 || st == 4 || st == 5) {
        if (*(s32*)(p + 4) < 8) {
            JGeometry::TVec3<f32> pos = *(JGeometry::TVec3<f32>*)(p + 0xc);
            f32 scale = 1.0f;
            if (*(s32*)(p + 0x264) != 5) {
                switch (*(s32*)(p + 0x98)) {
                case 0:
                    pos.x += 8.0f;
                    break;
                case 1:
                    pos.x -= 8.0f;
                    break;
                case 2:
                    pos.y += 8.0f;
                    break;
                case 3:
                    pos.y -= 8.0f;
                    break;
                }
                if (*(s32*)(p + 0x268) == 2) {
                    scale = 2.0f;
                    switch (*(s32*)(p + 0x98)) {
                    case 0:
                        pos.x += 8.0f;
                        *(f32*)(p + 0x23c) = 4.0f;
                        *(f32*)(p + 0x240) = 0.0f;
                        *(f32*)(p + 0x244) = 0.0f;
                        break;
                    case 1:
                        pos.x -= 8.0f;
                        *(f32*)(p + 0x23c) = -4.0f;
                        *(f32*)(p + 0x240) = 0.0f;
                        *(f32*)(p + 0x244) = 0.0f;
                        break;
                    case 2:
                        pos.y += 8.0f;
                        *(f32*)(p + 0x23c) = 0.0f;
                        *(f32*)(p + 0x240) = 4.0f;
                        *(f32*)(p + 0x244) = 0.0f;
                        break;
                    case 3:
                        pos.y -= 8.0f;
                        *(f32*)(p + 0x23c) = 0.0f;
                        *(f32*)(p + 0x240) = -4.0f;
                        *(f32*)(p + 0x244) = 0.0f;
                        break;
                    }
                }
                if (*(s32*)(p + 0x264) != 5) {
                    *(void**)(p + 0x230) = SpawnParticleEffect(*(s32*)(p + 4), &pos, 0x19b, 0, 0, 0, 0, 1, scale);
                    if (*(void**)(p + 0x230) != NULL) {
                        JPAGetXYZRotateMtx(0, lbl_8046D388[*(s32*)(p + 0x98)], 0, (float (*)[4])((char*)*(void**)(p + 0x230) + 0x68));
                    }
                    *(void**)(p + 0x234) = SpawnParticleEffect(*(s32*)(p + 4), &pos, 0x19c, 0, 0, 0, 0, 1, scale);
                    if (*(void**)(p + 0x234) != NULL) {
                        JPAGetXYZRotateMtx(0, lbl_8046D388[*(s32*)(p + 0x98)], 0, (float (*)[4])((char*)*(void**)(p + 0x234) + 0x68));
                    }
                }
            }
        }
        if (*(s32*)(p + 0x264) == 3 || *(s32*)(p + 0x264) == 4) {
            *(s32*)(p + 0x260) = -1;
        }
    } else if (st == 2) {
        *(s32*)(p + 0x260) = -1;
    }
    *(s32*)(p + 0x274) = 2;
    *(s32*)(p + 0x270) = 0;
    *(s32*)(p + 0x278) = *(s32*)(p + 4);
    *(s16*)(p + 0x288) = 0;
    *(u8*)(p + 0x290) = 0;
    *(u8*)(p + 0x291) = 0;
    *(s32*)(p + 0x238) = 0;
    Actor_PlaySound(p, 0x30034, 0);
}

// Shared JAudio pool __sinit (docs/game/sinit_pools.md). Drop the ESD
// macros/typedefs that clash with the JSystem headers first.
#undef ALIGN_NEXT
#undef ALIGN_PREV
#undef ARRAY_SIZE
#undef ASM
#undef ATTRIBUTE_ALIGN
#undef IS_ALIGNED
#undef IS_NOT_ALIGNED
#undef MACROS_H
#undef MAX
#undef MIN
#undef NULL
#define NULL 0
#define unknown jsys_unknown
#include "JSystem/JAudio/JASFakeMatchFSA.h"
