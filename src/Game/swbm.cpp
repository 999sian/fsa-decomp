// SWBM actor. TU 8017A44C-8017B140.
// Functions: dtor, draw (slot 6, TODO), update (slot 3, TODO), helper (TODO), init (slot 1).
#include "Game/RegionalOffsets.h"
#include "types.h"

extern "C" void __dt__5ActorFv(void* this_, int flag);
extern "C" void __dl__FPv(void* this_);
extern "C" void Actor_PlaySound(void* this_, s32 p1, s32 p2);
extern "C" s32 fn_80237060(s32 id);
extern "C" u32 fn_8023B630(s32 id);
extern void* lbl_804A1160[];
extern const char lbl_80466880[];
extern "C" void* fn_8020D58C(void);
extern "C" u8 fn_8020D6AC(void* entry, s32 a, s32 b, void* d, const char* e);
extern "C" u16 getMapCellType(s32 a, s32 b);
extern "C" u16 getMapTileId(s32 a, s32 b);
extern "C" void* GetAreaManager(void);
struct SinCos {
    f32 first;
    f32 second;
};
struct TVec3f {
    f32 x;
    f32 y;
    f32 z;
    void operator+=(const TVec3f& o) {
        x += o.x;
        y += o.y;
        z += o.z;
    }
    TVec3f operator+(const TVec3f& o) const {
        TVec3f r;
        r.x = x + o.x;
        r.y = y + o.y;
        r.z = z + o.z;
        return r;
    }
};
extern "C" SinCos sincosTable___5JMath[];
extern void* lbl_8053AC98;
extern s32 lbl_804A10A0[];
extern s32 lbl_804A1100[];
extern f32 lbl_8053DC78;
extern f32 lbl_8053DC7C;
extern f32 lbl_8053DC80;
extern f32 lbl_8053DC84;
extern f32 lbl_8053DC88;

// SWBM destructor
extern "C" void* fn_8017A44C(char* this_, s16 freeFlag) {
    if (this_ != 0) {
        *(void**)this_ = lbl_804A1160;
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

// SWBM init (vtable slot 1)
extern "C" void fn_8017AE18(char* this_) {
    *(f32*)(this_ + 0x80) = -2.0f;
    *(f32*)(this_ + 0x84) = -2.0f;
    *(f32*)(this_ + 0x88) = 2.0f;
    *(f32*)(this_ + 0x8c) = 2.0f;
    *(f32*)(this_ + 0x60) = -4.0f;
    *(f32*)(this_ + 0x64) = -4.0f;
    *(f32*)(this_ + 0x68) = 4.0f;
    *(f32*)(this_ + 0x6c) = 4.0f;
    *(u32*)(this_ + 0x98) = (*(u32*)(this_ + 0x90) >> 4) & 3;
    *(u32*)(this_ + 0x258) = *(u32*)(this_ + 0x90) & 0xf;
    *(u32*)(this_ + 0x25c) = (*(u32*)(this_ + 0x90) >> 8) & 0xf;
    *(s32*)(this_ + 0x248) = 0;
    *(s32*)(this_ + 0x24c) = 0;
    *(s32*)(this_ + 0x250) = 0;
    *(s32*)(this_ + 0x23c) = 0;
    *(s32*)(this_ + 0x240) = 0;
    *(s32*)(this_ + 0x244) = 0;
    if (fn_80237060(*(s32*)(this_ + 0x258)) == 1) {
        *(u8*)(this_ + 0x11c) = 0;
        return;
    }
    *(u8*)(this_ + 0x234) = 0;
    *(s32*)(this_ + 0x238) = 0;
    *(s32*)(this_ + 0x254) = 0;
    *(u32*)(this_ + 0x118) = fn_8023B630(*(s32*)(this_ + 0x258));
    *(f32*)(this_ + 0x44) = 0.0f;
    *(f32*)(this_ + 0x40) = 0.0f;
    *(f32*)(this_ + 0x3c) = 0.0f;
    *(s32*)(this_ + 0x23c) = 2;
    *(s32*)(this_ + 0x230) = 0;
    Actor_PlaySound(this_, 0x30026, 0);
}

struct SwbmDrawParam {
    SwbmDrawParam() : m40(-1), m44(-1) {
        for (u8 i = 0; i < 16; i++) {
            mIdx[i] = i;
        }
    }
    void reset() {
        m40 = -1;
        m44 = 0;
        mMtx = NULL;
        m4C = 0;
        m4D = 0;
        m4E = 0;
        m4F = 1;
        m50 = 1;
        m51 = 0;
        m52 = 0;
        m53 = 0;
        m54 = 0;
        m55 = 0;
        m56 = 1;
        m58 = 3;
        m5C = 1;
        m5D = 0;
        m5E = 0;
        m60 = -1;
        m64 = 0;
        m68 = 2;
    }
    u8 mIdx[16];
    s32 m40;
    s32 m44;
    f32 (*mMtx)[4];
    u8 m4C, m4D, m4E, m4F, m50, m51, m52, m53, m54, m55, m56;
    s32 m58;
    u8 m5C, m5D, m5E;
    s32 m60;
    s32 m64;
    s32 m68;
};

struct SwbmResMgr {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void* getRes(u32 type, const char* name);
};

extern u8* gGameContext;
extern u8* gGraphicsMgr;
extern const char lbl_80466894[];
extern "C" void Map_DrawSpriteFrame(void* mgr, void* pos, void* res, s32 id, f32 sx, f32 sy, SwbmDrawParam* prm);
extern "C" void Actor_SyncSpriteToGba(void* p, s32 room, void* pos, s32 id, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);

extern "C" void fn_8017A4AC(char* this_) {
    SwbmDrawParam prm;
    prm.reset();
    if (*(s32*)(this_ + 0x230) == 1 || *(s32*)(this_ + 0x230) == 2) {
        if (*(s32*)(this_ + 0x240) == 0) {
            return;
        }
        prm.m4D = 1;
        prm.m60 = 0x11;
    }
    s32 id = *(s32*)(this_ + 0x254) + 0x12d;
    if (*(s32*)(this_ + 4) < 8) {
        void* res = (*(SwbmResMgr**)(gGameContext + GAME_UI_ARCHIVE))->getRes('SOB ', lbl_80466894);
        Map_DrawSpriteFrame(*(void**)(gGraphicsMgr + 0x20), this_ + 0xc, res, id, 1.0f, 1.0f, &prm);
    }
    Actor_SyncSpriteToGba(*(void**)(this_ + 0x198), *(s32*)(this_ + 4), this_ + 0xc, *(s32*)(this_ + 0x254) + 0x12d, 0, 2,
                -1, 0, 0, 0);
}

extern "C" void SpawnParticleEffect(s32 room, void* pos, f32 scale, s32 id, s32 a, s32 b, s32 c, s32 d, s32 e);
extern "C" s32 DirectionToAngle(s32 id);
extern "C" u8 Actor_ResolveTerrainCollision(void* this_, s32 a, s32 b);
extern "C" u8 fn_801F2B20(void* this_, s32 a);
extern "C" u8 fn_801F2A10(void* this_, s32 a, s32 b, s32 c, s32 d);
extern "C" void fn_802A20F0(void* a, void* pos, s32 b, s32 room, s32 c, s32 d);
extern "C" void* GetActorPool(void);
#include "JSystem/JGeometry/Vec.h"
extern "C" void Actor_CreateByID(void*, u32, s32, void*, s32, s32, s32);
extern "C" void Camera_AddFocusPoint(void* a, void* pos);
extern "C" f64 __psq_l(void* ptr, s32 offset, s32 w, s32 i);
extern "C" void __psq_st(f64 v, void* ptr, s32 offset, s32 w, s32 i);
extern "C" f64 __ps_add(f64 a, f64 b);
#pragma opt_common_subs off
// Advance the sword beam, handle impacts, and update its animation and lifetime.
extern "C" void fn_8017A68C(char* projectile) {
    s32 room;
    *(JGeometry::TVec3<f32>*)(projectile + 0xc) += *(JGeometry::TVec3<f32>*)(projectile + 0x3c);

    if (*(s32*)(projectile + 0x25c) == 1) {
        s16 trailAngle = DirectionToAngle(*(s32*)(projectile + 0x98));
        f32 trailRadius = 8.0f;
        trailAngle += 0x2000;
        for (int trailSide = 0; trailSide < 2; trailSide++) {
            TVec3f trailPos;
            SinCos* sinCos = &sincosTable___5JMath[(u16)trailAngle >> 5];
            trailPos.x = *(f32*)(projectile + 0xc);
            trailPos.y = *(f32*)(projectile + 0x10);
            trailPos.z = *(f32*)(projectile + 0x14);
            trailPos.x = trailRadius * sinCos->first + trailPos.x;
            trailPos.y = trailRadius * sinCos->second + trailPos.y;
            fn_802A20F0(lbl_8053AC98, &trailPos, *(s32*)(projectile + 0x258), *(s32*)(projectile + 4), 0, 0);
            trailAngle -= 0x4000;
        }
    }

    u8 hitWall = Actor_ResolveTerrainCollision(projectile, 0, 0);
    if (*(s32*)(projectile + 0x230) != 2) {
        if (hitWall != 0 || fn_801F2B20(projectile, 2)) {
            if (hitWall == 0) {
                *(u8*)(projectile + 0x11c) = 0;
                return;
            }
            room = *(s32*)(projectile + 4);
            if (room < 8) {
                SpawnParticleEffect(room, projectile + 0xc, 1.0f, 0x339, 0, 1, 0, 0, 1);
            } else {
                Actor_CreateByID(GetActorPool(), 'HTMK', room, projectile + 0xc, 0, -1, -1);
            }
            *(s32*)(projectile + 0x240) = 0;
            *(s32*)(projectile + 0x244) = 0x24;
            *(s32*)(projectile + 0x230) = 2;
            return;
        }
    }

    switch (*(s32*)(projectile + 0x230)) {
    case 0:
        if (*(s32*)(projectile + 0x23c) == 0) {
            *(s32*)(projectile + 0x23c) = 2;
            *(s32*)(projectile + 0x248) += 1;
            if (*(s32*)(projectile + 0x248) > 2) {
                *(s32*)(projectile + 0x23c) = 1;
                *(s32*)(projectile + 0x248) = 0;
                *(s32*)(projectile + 0x240) = 0x64;
                *(s32*)(projectile + 0x244) = 0x88;
                switch (*(s32*)(projectile + 0x98)) {
                case 0:
                    *(f32*)(projectile + 0x3c) = 5.0f;
                    *(f32*)(projectile + 0x40) = 0.0f;
                    *(f32*)(projectile + 0x44) = 0.0f;
                    break;
                case 1:
                    *(f32*)(projectile + 0x3c) = -5.0f;
                    *(f32*)(projectile + 0x40) = 0.0f;
                    *(f32*)(projectile + 0x44) = 0.0f;
                    break;
                case 2:
                    *(f32*)(projectile + 0x3c) = 0.0f;
                    *(f32*)(projectile + 0x40) = 5.0f;
                    *(f32*)(projectile + 0x44) = 0.0f;
                    break;
                case 3:
                    *(f32*)(projectile + 0x3c) = 0.0f;
                    *(f32*)(projectile + 0x40) = -5.0f;
                    *(f32*)(projectile + 0x44) = 0.0f;
                    break;
                }
                *(s32*)(projectile + 0x230) = 1;
            }
        }
        break;
    case 1:
        if (fn_801F2A10(projectile, *(s32*)(projectile + 0x258), *(s32*)(projectile + 0x98), 1, 1)) {
            room = *(s32*)(projectile + 4);
            if (room < 8) {
                SpawnParticleEffect(room, projectile + 0xc, 1.0f, 0x339, 0, 1, 0, 0, 1);
            } else {
                Actor_CreateByID(GetActorPool(), 'HTMK', room, projectile + 0xc, 0, -1, -1);
            }
            *(u8*)(projectile + 0x11c) = 0;
            return;
        }
        if (*(s32*)(projectile + 0x23c) == 0) {
            *(s32*)(projectile + 0x23c) = 2;
            *(s32*)(projectile + 0x248) += 1;
            if (*(s32*)(projectile + 0x248) > 2) *(s32*)(projectile + 0x248) = 0;
        }
        // Fall through to update the remaining lifetime and trail.
    case 2:
        if (*(s32*)(projectile + 0x240) == 0) {
            *(f32*)(projectile + 0x44) = 0.0f;
            *(f32*)(projectile + 0x40) = 0.0f;
            *(f32*)(projectile + 0x3c) = 0.0f;
        }
        if (*(s32*)(projectile + 0x244) == 0) {
            *(u8*)(projectile + 0x11c) = 0;
        }
        if (*(s32*)(projectile + 4) < 8) {
            Camera_AddFocusPoint(*(void**)(gGraphicsMgr + 0x24), projectile + 0xc);
        }
        break;
    }
    if (*(s32*)(projectile + 0x230) == 0) {
        *(s32*)(projectile + 0x254) = lbl_804A10A0[*(s32*)(projectile + 0x98) * 3 + *(s32*)(projectile + 0x248)];
    } else {
        *(s32*)(projectile + 0x254) = lbl_804A1100[*(s32*)(projectile + 0x98) * 3 + *(s32*)(projectile + 0x248)];
    }
    if (*(s32*)(projectile + 0x23c) > 0) {
        *(s32*)(projectile + 0x23c) -= 1;
    }
    if (*(s32*)(projectile + 0x240) > 0) {
        *(s32*)(projectile + 0x240) -= 1;
    }
    if (*(s32*)(projectile + 0x244) > 0) {
        *(s32*)(projectile + 0x244) -= 1;
    }
}
#pragma opt_common_subs on
// Map collision test for the sword beam: returns 1 if the tile stops it. Water-like
// cells and tiles 0x140-0x15F start a 12-frame pass-through window (+0x234/+0x238)
// during which blocking tiles are ignored.
extern "C" s32 SwordBeam_IsBlockedByTile(char* this_, s32 tile, s32 layer) {
    void* handle = *(void**)(this_ + 0x198);
    u8* base = (u8*)fn_8020D58C();
    int tileAgain = tile;
    if (fn_8020D6AC(base + 4 + base[1] * 0x784, tile, layer, handle, lbl_80466880) == 1) {
        return 1;
    }
    s32 cellType = getMapCellType(layer, tile);
    s32 tileId = getMapTileId(layer, tile);
    if ((u32)(cellType - 0x10) <= 7 || (tileId >= 0x140 && tileId <= 0x15f)) {
        *(s32*)(this_ + 0x238) = 0;
        *(u8*)(this_ + 0x234) = 1;
        return 0;
    }
    if ((u32)(tileId - 0x230) <= 1 || tileId == 0x234) {
        *(u8*)(this_ + 0x234) = 0;
        return 0;
    }
    if (cellType != 0x0 && cellType != 0x4 && cellType != 0x5 && cellType != 0x6 && cellType != 0x7 && cellType != 0x2 && cellType != 0x3 &&
        cellType != 0x50 && cellType != 0xe && cellType != 0xc && cellType != 0x27 && cellType != 0x28 && cellType != 0x29 &&
        cellType != 0x2a && cellType != 0x2b && cellType != 0x2c && cellType != 0x2d && cellType != 0x2e && cellType != 0x2f &&
        cellType != 0x20 && cellType != 0xd && cellType != 0x39 && cellType != 0x3a && cellType != 0x3b && cellType != 0x4c &&
        cellType != 0x4d && cellType != 0x4e && cellType != 0x4f && cellType != 0x24) {
        if (getMapTileId(layer, tileAgain) == 0x3a || getMapTileId(layer, tileAgain) == 0x3d) {
            *(u8*)(this_ + 0x234) = 0;
            return 0;
        }
        if (tileId == 0x14) {
            *(u8*)(this_ + 0x234) = 0;
            return 0;
        }
        if (cellType == 0x25) {
            if (*(u8*)(this_ + 0x234) == 0 && ((u8*)GetAreaManager())[0x171] == 0) {
                return 1;
            }
            *(u8*)(this_ + 0x234) = 0;
            return 0;
        }
        if (cellType == 0x26) {
            if (*(u8*)(this_ + 0x234) == 0 && ((u8*)GetAreaManager())[0x171] == 1) {
                return 1;
            }
            *(u8*)(this_ + 0x234) = 0;
            return 0;
        }
        if (*(u8*)(this_ + 0x234) == 0 && (cellType != 0x22 || ((u8*)GetAreaManager())[0x170] == 1)) {
            return 1;
        }
        if (*(u8*)(this_ + 0x234) == 1) {
            return 0;
        }
    }
    if (*(u8*)(this_ + 0x234) == 1) {
        (*(s32*)(this_ + 0x238))++;
        if (*(s32*)(this_ + 0x238) > 0xb) {
            *(s32*)(this_ + 0x238) = 0;
            *(u8*)(this_ + 0x234) = 0;
        }
    }
    return 0;
}
#pragma opt_propagation reset
// MWCC generates __sinit_swbm_cpp here. Each shared JAudio pool has a guard
// so only the first initializer constructs it and registers its destructor.
#include "JSystem/JAudio/JASFakeMatchFSA.h"
