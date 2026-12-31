#include "types.h"
#include "dolphin/mtx.h"
#include "Game/SinitPoolChain.h"
#include "JSystem/JGeometry/Vec.h"
#include "Game/Leaf.h"


extern u8 lbl_804AE2E0[];
extern "C" void __dt__5ActorFv(void* this_, s32 flags);
extern "C" void* fn_8036DD6C(void* this_, s16 param_2) {
    if (this_ != nullptr) {
        *(u8**)this_ = lbl_804AE2E0;
        __dt__5ActorFv(this_, 0);
        if (param_2 > 0) {
            operator delete(this_);
        }
    }
    return this_;
}

extern "C" void fn_8036DDCC(void) {}

extern "C" u32 Map_GetTileIndexAtPosition(f32* pos, s32 room);
extern "C" u16 MapData_GetTile(void* mgr, s32 room, s32 idx);
extern "C" u8 PlayerMgr_HasAnyStatusFlagSet(s32 i);
extern "C" s32 fn_802373EC(s32 i);
extern "C" void* GetPlayerPosition(s32 i);
extern "C" void SpawnParticleEffect(s32 id, void* pos, f32 scale, u16 kind, s32 a, s32 b, s32 c, s32 d, s32 e);
extern "C" void Actor_PlaySound(void* this_, s32 id, s32 a);
extern u8* gGraphicsMgr;
extern const u16 sLeafEffectIds[4];
extern const f32 sLeafEffectScale;
extern const f32 sLeafTriggerRadius;
extern const f32 sLeafTriggerHalfWidth;
#pragma opt_propagation off
// Emit leaves on player triggers, tile restoration in r/s stages, or a pending burst.
extern "C" void Leaf_Update(u8* self) {
    Leaf* leaf = (Leaf*)self;
    u32 tile = Map_GetTileIndexAtPosition(&leaf->mTilePos.x, leaf->mRoom);
    u16 tileType = MapData_GetTile(*(void**)(gGraphicsMgr + 0x20), leaf->mRoom, tile) & LEAF_TILE_MASK;
    s32 player;
    if (tileType != leaf->mTile) {
        leaf->mTileChanged = 1;
        return;
    }
    if (leaf->mStyle == LEAF_STYLE_R_S && leaf->mTileChanged == 1) {
        leaf->mTileChanged = 0;
        goto emitLeaves;
    }
    leaf->mTileChanged = 0;
    for (player = 0; player < 4; player++) {
        if (PlayerMgr_HasAnyStatusFlagSet(player)) {
            if (fn_802373EC(player) == 1) {
                goto checkDistance;
            }
        emitLeaves:
            SpawnParticleEffect(leaf->mRoom, self + 0xc, sLeafEffectScale, sLeafEffectIds[leaf->mStyle], 0, 2, 0, 0, 1);
            if ((u32)leaf->mSound != 0xffffffff) {
                Actor_PlaySound(self, leaf->mSound, 0);
            }
            goto pendingBurst;
        checkDistance:
            {
                Vec playerPos;
                const f32* position = (const f32*)GetPlayerPosition(player);
                JGeometry::setTVec3f(position, &playerPos.x);
                if (!(PSVECDistance((Vec*)(self + 0xc), &playerPos) <= sLeafTriggerRadius && __fabsf(leaf->mPos.x - playerPos.x) <= sLeafTriggerHalfWidth)) {
                    continue;
                }
            }
            SpawnParticleEffect(leaf->mRoom, self + 0xc, sLeafEffectScale, sLeafEffectIds[leaf->mStyle], 0, 2, 0, 0, 1);
            if ((u32)leaf->mSound != 0xffffffff) {
                Actor_PlaySound(self, leaf->mSound, 0);
            }
            break;
        }
    }
pendingBurst:
    if (leaf->mBurst == 1) {
        leaf->mBurst = 0;
        SpawnParticleEffect(leaf->mRoom, self + 0xc, sLeafEffectScale, sLeafEffectIds[leaf->mStyle], 0, 2, 0, 0, 1);
        if ((u32)leaf->mSound != 0xffffffff) {
            Actor_PlaySound(self, leaf->mSound, 0);
        }
    }
}
#pragma opt_propagation reset
extern const f32 lbl_80542D4C;
extern const f32 lbl_80542D50;
extern const f32 lbl_80542D54;
extern "C" void* GetAreaManager(void);
extern "C" void* GetStageTypeName(void);
// Sets up a LEAF: keeps only the one on the top-left tile of its 2x2 block (the others
// remove themselves when they find that tile next to them), remembers which tile to
// watch, and picks the leaf effect and sound from the stage type (none in '1b' stages).
extern "C" void Leaf_Init(u8* this_) {
    Leaf* leaf = (Leaf*)this_;
    u16 tileKind = leaf->mSpawnParam & LEAF_TILE_MASK;
    u32 tile;
    if (tileKind == LEAF_TILE_TOP_LEFT) {
        leaf->mTilePos = leaf->mPos;
        leaf->mPos.x += lbl_80542D4C;
        leaf->mPos.y += lbl_80542D50;
        leaf->mTile = tileKind;
        goto setStyle;
    } else if (tileKind == LEAF_TILE_TOP_RIGHT) {
        JGeometry::TVec2<f32> left;
        left.set(leaf->mPos.x - lbl_80542D4C, leaf->mPos.y);
        tile = Map_GetTileIndexAtPosition((f32*)&left, leaf->mRoom);
        tileKind = MapData_GetTile(*(void**)(gGraphicsMgr + 0x20), leaf->mRoom, tile) & LEAF_TILE_MASK;
        if (tileKind == LEAF_TILE_TOP_LEFT) {
            leaf->mActive = 0;
            return;
        }
        leaf->mTilePos = leaf->mPos;
        leaf->mPos.y += lbl_80542D50;
        leaf->mTile = tileKind;
        goto setStyle;
    } else if (tileKind == LEAF_TILE_BOTTOM_LEFT) {
        JGeometry::TVec2<f32> above;
        above.set(leaf->mPos.x, leaf->mPos.y - lbl_80542D4C);
        tile = Map_GetTileIndexAtPosition((f32*)&above, leaf->mRoom);
        tileKind = MapData_GetTile(*(void**)(gGraphicsMgr + 0x20), leaf->mRoom, tile) & LEAF_TILE_MASK;
        if (tileKind == LEAF_TILE_TOP_LEFT) {
            leaf->mActive = 0;
            return;
        }
        leaf->mTilePos = leaf->mPos;
        leaf->mPos.x += lbl_80542D4C;
        leaf->mPos.y += lbl_80542D54;
        leaf->mTile = tileKind;
        goto setStyle;
    } else {
        // bottom right
        JGeometry::TVec2<f32> left;
        left.set(leaf->mPos.x - lbl_80542D4C, leaf->mPos.y);
        tile = Map_GetTileIndexAtPosition((f32*)&left, leaf->mRoom);
        tileKind = MapData_GetTile(*(void**)(gGraphicsMgr + 0x20), leaf->mRoom, tile) & LEAF_TILE_MASK;
        if (tileKind == LEAF_TILE_BOTTOM_LEFT) {
            leaf->mActive = 0;
            return;
        }
        JGeometry::TVec2<f32> aboveLeft;
        aboveLeft.set(leaf->mPos.x - 16.0f, leaf->mPos.y - 16.0f);
        tile = Map_GetTileIndexAtPosition((f32*)&aboveLeft, leaf->mRoom);
        tileKind = MapData_GetTile(*(void**)(gGraphicsMgr + 0x20), leaf->mRoom, tile) & LEAF_TILE_MASK;
        if (tileKind == LEAF_TILE_TOP_RIGHT) {
            leaf->mActive = 0;
            return;
        }
        leaf->mTilePos = leaf->mPos;
        leaf->mPos.y += lbl_80542D54;
        leaf->mTile = tileKind;
        goto setStyle;
    }

setStyle:
    GetAreaManager();
    *(void**)&leaf->mStageType = GetStageTypeName();
    leaf->mSound = -1;
    {
        s8 type = *(s8*)leaf->mStageType;
        if (type == 'r' || type == 's') {
            leaf->mStyle = LEAF_STYLE_R_S;
            leaf->mSound = 0x50046;
        } else if (type == 'l' || type == 'x' || type == 'p' || type == 't') {
            leaf->mStyle = LEAF_STYLE_L_X_P_T;
            leaf->mSound = 0x50047;
        } else if (type == 'u') {
            leaf->mStyle = LEAF_STYLE_U;
            leaf->mSound = 0x50070;
        } else if (type != '1' || ((u8*)leaf->mStageType)[1] != 'b') {
            leaf->mStyle = LEAF_STYLE_DEFAULT;
            leaf->mSound = 0x50046;
        } else {
            leaf->mActive = 0;
        }
    }
    leaf->mTileChanged = 0;
    leaf->mBurst = 0;
}

