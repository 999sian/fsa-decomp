#include "types.h"
#include "JSystem/JAudio/JASFakeMatchFSA.h"
#include "JSystem/JGeometry/Vec.h"
typedef Vec SDKVec;
#define Vec ActorVec
#include "Game/Actor.h"

extern "C" void Actor_DrawSprite(void* this_, void* name, s32 a, s32 b, s32 c, f32 x, f32 y);
extern f32 lbl_80540710;
extern char lbl_8046C3E8[];
extern "C" void __dt__5ActorFv(void* this_, int flag);
#ifndef dtor_80084580
#define dtor_80084580(p) (::operator delete(p))
#endif
extern void* lbl_804A7B90[];

extern "C" void* fn_8029BD18(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        *(void**)this_ = lbl_804A7B90;
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) dtor_80084580(this_);
    }
    return this_;
}

extern "C" void fn_8029BD78(u8* this_) { this_[0x11c] = 0; }

extern "C" void fn_8029BD84(void* this_) {
    Actor_DrawSprite(this_, lbl_8046C3E8, 0x17e, 0, 0, 1.0f, 1.0f);
}

#include "Game/PushBlock.h"

extern "C" void Players_RegisterArea(f32* box, s32 room, s32 handle);

extern "C" u16 getMapTileId(const Vec* pos, s32 room);
extern "C" void Map_SetTileAndSetFlagAtPosition(void* mgr, Vec* pos, s32 flag, s32 room, s32 id);
extern "C" void* GetActorPool(void);
extern "C" s32 Actor_CreateByID(void* mgr, u32 name, u32 id, f32* pos, u32 arg5, s32 arg6, s32 arg7);
extern "C" s32 CountPlayersStandingOn(s32 handle);
extern "C" s32 fn_80238BC4(s32 handle);
extern "C" u8 fn_802260DC(f32* pos, s32 room, s32 flag);
extern "C" void fn_80238E08(s32 handle);
extern "C" void Actor_PlaySound(void* this_, s32 a, s32 b);
extern void* lbl_8053AC98;
extern int __float_epsilon[];
extern const f32 lbl_8046C398[8];
extern const f32 lbl_8046C3B8[12];
#pragma opt_common_subs on
extern "C" void fn_8029BDC0(PushBlock* block) {
    // Move a pushed block one tile, restoring the tile it covered as it leaves.
    f32 worldBounds[4];
    worldBounds[0] = block->field_60;
    worldBounds[1] = block->field_64;
    worldBounds[2] = block->field_68;
    worldBounds[3] = block->field_6C;
    worldBounds[0] += block->mPos.x;
    worldBounds[1] += block->mPos.y;
    worldBounds[2] += block->mPos.x;
    worldBounds[3] += block->mPos.y;
    Players_RegisterArea(worldBounds, block->mRoom, block->field_198);

    if (PSVECDistance((SDKVec*)&block->mPos, &block->mMoveStart) >= 15.9f) {
        if (block->mPos.x <= 15.5f + block->field_24.x && block->mPos.x >= block->field_24.x - 15.5f) {
            block->mPos.x = block->field_24.x;
        } else {
            block->mPos.x = (f32)(((s32)block->mPos.x + 4) / PushBlock::GRID_STEP * PushBlock::GRID_STEP);
        }
        if (block->mPos.y <= 15.5f + block->field_24.y && block->mPos.y >= block->field_24.y - 15.5f) {
            block->mPos.y = block->field_24.y;
        } else {
            block->mPos.y = (f32)(((s32)block->mPos.y + 4) / PushBlock::GRID_STEP * PushBlock::GRID_STEP);
        }

        block->mMoveStart = *(JGeometry::TVec3f*)&block->mPos;
        block->mVel.x = 0.0f;
        block->mVel.y = 0.0f;
        block->mVel.z = 0.0f;
        *(JGeometry::TVec3f*)&block->field_18 = *(JGeometry::TVec3f*)&block->mPos;
        block->mCooldown = PushBlock::MOVE_COOLDOWN;
        block->mCoveredTileId = getMapTileId(&block->mPos, block->mRoom);
        Map_SetTileAndSetFlagAtPosition(lbl_8053AC98, &block->mPos, 0, block->mRoom, PushBlock::OCCUPIED_TILE_ID);
        return;
    }

    ((JGeometry::TVec3f*)&block->mPos)->add(*(JGeometry::TVec3f*)&block->mVel);
    if (block->mCooldown > 0) {
        block->mCooldown--;
        return;
    }
    if (!(((JGeometry::TVec3f*)&block->mVel)->squared() <= 32.0f * *(f32*)__float_epsilon)) {
        return;
    }
    if (getMapTileId(&block->mPos, block->mRoom) != PushBlock::OCCUPIED_TILE_ID) {
        switch ((u8)block->field_90) {
        case 1:
            Actor_CreateByID(GetActorPool(), 'RUPY', block->mRoom, (f32*)&block->mPos, 2, -1, -1);
            break;
        case 2:
            Actor_CreateByID(GetActorPool(), 'RUPY', block->mRoom, (f32*)&block->mPos, 4, -1, -1);
            break;
        case 3:
            Actor_CreateByID(GetActorPool(), 'RUPY', block->mRoom, (f32*)&block->mPos, 7, -1, -1);
            break;
        }
        block->field_11C = 0;
        return;
    }
    if (CountPlayersStandingOn(block->field_198) == 1) {
        s32 pushDirection = fn_80238BC4(block->field_198);
        if (pushDirection >= 0 && pushDirection < 4) {
            f32 probePosition[2];
            probePosition[0] = lbl_8046C398[pushDirection * 2];
            probePosition[1] = lbl_8046C398[pushDirection * 2 + 1];
            probePosition[0] += block->mPos.x;
            probePosition[1] += block->mPos.y;
            if (fn_802260DC(probePosition, block->mRoom, 0)) {
                return;
            }
            fn_80238E08(block->field_198);
            block->mVel.x = lbl_8046C3B8[pushDirection * 3];
            block->mVel.y = lbl_8046C3B8[pushDirection * 3 + 1];
            block->mVel.z = lbl_8046C3B8[pushDirection * 3 + 2];
            block->mMoveStart.x = block->mPos.x;
            block->mMoveStart.y = block->mPos.y;
            block->mMoveStart.z = block->mPos.z;
            Actor_PlaySound(block, 0x30004, 0);
            Map_SetTileAndSetFlagAtPosition(lbl_8053AC98, &block->mPos, 0, block->mRoom, block->mCoveredTileId);
        }
    }
}
extern "C" void fn_8029C1D0(Actor* this_) {
    this_->field_0C.x += (f32)(s32)(8.0f - (f32)((s32)this_->field_0C.x % 8));
    this_->field_0C.y += (f32)(s32)(8.0f - (f32)((s32)this_->field_0C.y % 8));
    this_->field_3C.x = 0.0f;
    this_->field_3C.y = 0.0f;
    this_->field_3C.z = 0.0f;
    *(JGeometry::TVec3<f32>*)&this_->field_24 = *(JGeometry::TVec3<f32>*)&this_->field_0C;
    *(JGeometry::TVec3<f32>*)((u8*)this_ + 0x230) = *(JGeometry::TVec3<f32>*)&this_->field_24;
    *(f32*)((u8*)this_ + 0x60) = -8.0f;
    *(f32*)((u8*)this_ + 0x64) = -8.0f;
    this_->field_68 = 8.0f;
    this_->field_6C = 8.0f;
    *(f32*)((u8*)this_ + 0x80) = -8.0f;
    *(f32*)((u8*)this_ + 0x84) = -8.0f;
    *(f32*)((u8*)this_ + 0x88) = 8.0f;
    *(f32*)((u8*)this_ + 0x8C) = 8.0f;
    this_->field_1A4 = 1;
    *(s32*)((u8*)this_ + 0x23c) = 0;
    *(s32*)((u8*)this_ + 0xb8) = 2;
    *(u16*)((u8*)this_ + 0x240) = getMapTileId(&this_->field_0C, this_->field_04);
    Map_SetTileAndSetFlagAtPosition(lbl_8053AC98, &this_->field_0C, 0, this_->field_04, 0x159);
}



