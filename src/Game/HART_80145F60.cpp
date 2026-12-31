#define GAME_ACTOR_USE_SDK_VEC
#include "Game/RegionalOffsets.h"
#include "types.h"
#include "Game/Heart.h"
#include "JSystem/JMath/Inline.h"
#include "Game/ItemBase.h"
// MWCC emits guarded initialization and destructor registration for the nine shared JAS pools.
#include "Game/SinitPoolChain.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JMath/JMath.h"

extern "C" const f32 lbl_8053D050;
extern "C" const f32 lbl_8053D060;
extern "C" const f32 lbl_8053D064;
extern "C" const f32 lbl_8053D068;
extern "C" const f32 lbl_8053D06C;
extern "C" const f32 lbl_8053D070;
extern "C" const f32 lbl_8053D074;
extern "C" s32 GetAreaManager(void);
extern "C" char lbl_8049F4F0[];
extern "C" void __dt__5ActorFv(Actor*, s32);
extern "C" Actor* fn_80145F60(Actor* this_, s16 n) {
    if (this_ != nullptr) {
        *(void**)this_ = lbl_8049F4F0;
        __dt__5ActorFv(this_, 0);
        if (n > 0) {
            operator delete(this_);
        }
    }
    return this_;
}

extern "C" void* fn_8020D58C(void);
extern "C" u8 fn_8020D6AC(void* entry, s32 a, void* b, s32 d, void* e);
extern "C" u16 getMapCellType(void* a, s32 b);
extern "C" u16 getMapTileId(void* a, s32 b);
extern "C" u32 lbl_8053D040;
extern "C" u32 lbl_8053D044;
extern "C" u32 fn_80145FC0(Actor* a, s32 b, void* c) {
    u32 tmp[2];
    tmp[0] = lbl_8053D040;
    tmp[1] = lbl_8053D044;
    s32 region = a->field_198;
    void* base = fn_8020D58C();
    u8 idx = static_cast<u8*>(base)[1];
    if (fn_8020D6AC(static_cast<u8*>(base) + idx * 0x784 + 4, b, c, region, tmp) == 1) {
        return 1;
    }
    s32 kind = getMapCellType(c, b);
    s32 sub = getMapTileId(c, b);
    if ((u32)(kind - 0x10) <= 7 || (sub >= 0x140 && sub <= 0x15f)) {
        return 0;
    }
    if (kind != 0x0 && kind != 0x4 && kind != 0x5 && kind != 0x6 && kind != 0x7 && kind != 0x2 && kind != 0x3 &&
        kind != 0x50 && kind != 0xe && kind != 0xc && kind != 0x27 && kind != 0x28 && kind != 0x29 &&
        kind != 0x2a && kind != 0x2b && kind != 0x2c && kind != 0x2d && kind != 0x2e && kind != 0x2f &&
        kind != 0x20 && kind != 0xd && kind != 0x39 && kind != 0x3a && kind != 0x3b && kind != 0x4c &&
        kind != 0x4d && kind != 0x4e && kind != 0x4f && kind != 0x24 && kind != 0x23) {
        if (kind == 0x25) {
            return ((u8*)GetAreaManager())[0x171] == 0;
        }
        if (kind == 0x26) {
            return ((u8*)GetAreaManager())[0x171] == 1;
        }
        if (kind != 0x22 || ((u8*)GetAreaManager())[0x170] == 1) {
            return 1;
        }
    }
    return 0;
}

extern "C" const f32 lbl_8053D048;
extern "C" char lbl_80465BC0[];
extern "C" void Actor_DrawSprite(void* this_, void* p, s32 n, void* ids, s32 flag, f32 fa, f32 fb);
extern "C" void Actor_SyncSpriteToGba(void* a, void* b, void* c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 i, s32 j);
extern "C" void fn_801461E4(void* this_) {
    DrawRec rec;
    rec.b2d = 1;
    if (*(s32*)((u8*)this_ + 0x234) >= 0x100 || (*(s32*)((u8*)this_ + 0x234) & 2) == 0) {
        Actor_DrawSprite(this_, lbl_80465BC0, 0x2c, rec.ids, 1, lbl_8053D048, lbl_8053D048);
        Actor_SyncSpriteToGba(*(void**)((u8*)this_ + 0x198), *(void**)((u8*)this_ + 4), (u8*)this_ + 0xc, 0x2c, 0, 2, -1, 0, 0, 0);
    }
}

extern "C" s32 FindPlayerInBox(f32* box, u32 room, s32 a, f32 f);
extern "C" s32 fn_8023B8E4(f32* box, u32 room, f32* pt, s32 flag);
extern "C" s32 fn_8023B768(f32* box, u32 room, f32* pt);
extern "C" s32 fn_80237810(s32 i);
extern "C" s32 fn_80237774(s32 i);
extern "C" void fn_80230EB8(s32 i, s32 a);
extern "C" void fn_80236554(s32 i, s32 a, s32 b);
extern "C" s32 fn_801F2718(void* a, u32 code);
extern "C" void Actor_PlaySound(void* a, u32 code, u32 z);
extern "C" void Camera_AddFocusPoint(void* a, void* b);
extern "C" const f32 lbl_8053D04C;
extern "C" const f32 lbl_8053D054;
extern "C" const f32 lbl_8053D058;
extern "C" const f32 lbl_8053D05C;
extern "C" u32 gGameContext;
extern "C" u32 gGraphicsMgr;
extern "C" s32 lbl_8053AB9C;
extern "C" s32 lbl_8053ABEC;
extern "C" u8 sincosTable___5JMath[];
// Moves the heart through its bounce and drift, then checks for a pickup.
extern "C" void fn_80146364(Heart* heart) {
    Vec* position = &heart->mPos;
    Vec* velocity = &heart->mVel;
    f32 previousY = position->y;
    register f32 previousX = position->x;
    f32 pickupBounds[4];
    Vec terrainProbe;
    Vec renderPos;
    f32 previousPosition[2];
    previousPosition[0] = previousX;
    previousPosition[1] = previousY;
    if (heart->mSpawnMode == HEART_TIMED_SPAWN) {
        heart->mLifetime -= 1;
        if (heart->mLifetime <= 0) {
            heart->field_11C = 0;
            return;
        }
    }
    JMathInlineVEC::PSVECAdd(position, velocity, position);
    switch (heart->mState) {
    case HEART_RISE:
        velocity->z -= lbl_8053D04C;
        if (velocity->z < lbl_8053D050) {
            heart->mDriftDirection = 0;
            u8* gameState = (u8*)gGameContext;
            *(u32*)(gameState + GAME_RNG_SEED) = *(u32*)(gameState + GAME_RNG_SEED) * 0x19660d + 0x3c6ef35f;
            u32 randomFloatBits = (*(u32*)(gameState + GAME_RNG_SEED) >> 9) | 0x3f800000;
            if (*(f32*)&randomFloatBits - lbl_8053D048 < lbl_8053D054) {
                heart->mDriftDirection = 1;
            }
            heart->mDriftAngle = 0;
            heart->mState = HEART_FALL;
        }
        break;
    case HEART_FALL: {
        velocity->z -= lbl_8053D058;
        if (heart->mDriftDirection == 0) {
            heart->mDriftAngle += HEART_DRIFT_ANGLE_STEP;
        } else {
            heart->mDriftAngle -= HEART_DRIFT_ANGLE_STEP;
        }
        s32 driftAngle = heart->mDriftAngle;
        position->x = position->x + *(f32*)(sincosTable___5JMath + (((u16)driftAngle >> 2) & 0x3ff8));
        if (position->z <= 0.0f) {
            velocity->x = 0.0f;
            velocity->z = 0.0f;
            position->z = 0.0f;
            heart->mState = HEART_WAIT_FOR_PICKUP;
        }
        break;
    }
    case HEART_SIDE_VIEW_RISE:
        velocity->y += lbl_8053D04C;
        if (velocity->y > lbl_8053D050) {
            heart->mDriftDirection = 0;
            register u8* gameState = (u8*)gGameContext;
            *(u32*)(gameState + GAME_RNG_SEED) = *(u32*)(gameState + GAME_RNG_SEED) * 0x19660d + 0x3c6ef35f;
            u32 randomFloatBits = (*(u32*)(gameState + GAME_RNG_SEED) >> 9) | 0x3f800000;
            if (*(f32*)&randomFloatBits - lbl_8053D048 < lbl_8053D054) {
                heart->mDriftDirection = 1;
            }
            heart->mDriftAngle = 0;
            heart->mState = HEART_SIDE_VIEW_FALL;
        }
        break;
    case HEART_SIDE_VIEW_FALL: {
        velocity->y += lbl_8053D058;
        if (velocity->y > 5.0f) {
            velocity->y = 5.0f;
        }
        if (heart->mDriftDirection == 0) {
            heart->mDriftAngle += HEART_DRIFT_ANGLE_STEP;
        } else {
            heart->mDriftAngle -= HEART_DRIFT_ANGLE_STEP;
        }
        s32 driftAngle = heart->mDriftAngle;
        position->x += JMath::sincosTable_.sinShort(driftAngle);
        terrainProbe.x = position->x;
        terrainProbe.y = position->y;
        terrainProbe.z = position->z;
        terrainProbe.y = terrainProbe.y + lbl_8053D060;
        if ((u8)heart->v17((s32)heart->mRoom, (f32*)&terrainProbe) == 1) {
            velocity->x = lbl_8053D050;
            velocity->y = lbl_8053D050;
            heart->mState = HEART_WAIT_FOR_PICKUP;
        }
        break;
    }
    case HEART_WAIT_FOR_PICKUP: {
        pickupBounds[0] = *(f32*)((u8*)heart + 0x60);
        pickupBounds[1] = *(f32*)((u8*)heart + 0x64);
        pickupBounds[2] = *(f32*)((u8*)heart + 0x68);
        pickupBounds[3] = *(f32*)((u8*)heart + 0x6c);
        pickupBounds[0] += previousPosition[0];
        pickupBounds[1] += previousPosition[1];
        pickupBounds[2] += previousPosition[0];
        pickupBounds[3] += previousPosition[1];
        s32 checkHeight = 1;
        if (*(u8*)(gGameContext + 0x7f) != 0) {
            checkHeight = 0;
        }
        s32 touchingPlayer = FindPlayerInBox(pickupBounds, heart->mRoom, checkHeight, lbl_8053D050);
        long overlappingPlayer = fn_8023B8E4(pickupBounds, heart->mRoom, previousPosition, 1);
        if (0 > overlappingPlayer) {
            fn_8023B768(pickupBounds, heart->mRoom, previousPosition);
        }
        if (0 <= touchingPlayer) {
            if (fn_80237774(touchingPlayer) == fn_80237810(touchingPlayer)) {
                fn_80230EB8(touchingPlayer, 9);
            }
            fn_80236554(touchingPlayer, 4, 0);
            heart->field_11C = 0;
        } else if (overlappingPlayer >= 0) {
            if (fn_80237774(overlappingPlayer) == fn_80237810(overlappingPlayer)) {
                fn_80230EB8(overlappingPlayer, 9);
            }
            fn_80236554(overlappingPlayer, 4, 0);
            heart->field_11C = 0;
        } else if (fn_801F2718(heart, 'ZLD2') >= 0) {
            Actor_PlaySound(heart, 0x400c9, 0);
            lbl_8053AB9C = 4;
            heart->field_11C = 0;
        } else if (fn_801F2718(heart, 'ZLD4') >= 0) {
            Actor_PlaySound(heart, 0x400c9, 0);
            lbl_8053ABEC = 4;
            heart->field_11C = 0;
        }
        break;
    }
    }
    if ((s32)heart->mRoom < 8) {
        ((JGeometry::TVec3f*)&renderPos)->set(position->x, position->y - position->z, lbl_8053D050);
        Camera_AddFocusPoint(*(void**)(gGraphicsMgr + 0x24), &renderPos);
    }
}

extern "C" void fn_80146890(void* this_) {
    f32 val = lbl_8053D050;
    *(f32*)((u8*)this_ + 0x44) = val;
    *(f32*)((u8*)this_ + 0x40) = val;
    *(f32*)((u8*)this_ + 0x3c) = val;
    *(u32*)((u8*)this_ + 0x230) = 4;
}

#pragma global_optimizer off
extern "C" void fn_801468AC(void* this_) {
    *(f32*)((u8*)this_ + 0x60) = lbl_8053D064;
    *(f32*)((u8*)this_ + 0x64) = lbl_8053D064;
    *(f32*)((u8*)this_ + 0x68) = lbl_8053D068;
    *(f32*)((u8*)this_ + 0x6c) = lbl_8053D068;
    *(f32*)((u8*)this_ + 0x80) = lbl_8053D06C;
    *(f32*)((u8*)this_ + 0x84) = lbl_8053D06C;
    *(f32*)((u8*)this_ + 0x88) = lbl_8053D060;
    *(f32*)((u8*)this_ + 0x8c) = lbl_8053D060;
    *(s32*)((u8*)this_ + 0x238) = 0;
    *(s32*)((u8*)this_ + 0x234) = 0x3ff;
    *(u32*)((u8*)this_ + 0x240) = *(u32*)((u8*)this_ + 0x90) & 3;
    *(u32*)((u8*)this_ + 0xb0) = 0x21000;
    if (*(s32*)((u8*)this_ + 0x240) != 1) {
        *(f32*)((u8*)this_ + 0x44) = lbl_8053D070;
        {
            s32 zero = 0;
            *(s32*)((u8*)this_ + 0x230) = zero;
        }
        s32 iVar1 = *(s32*)((u8*)this_ + 0x4);
        s32 iVar4 = GetAreaManager();
        if (*(u8*)(iVar4 + 0x10000 + iVar1 + 0x31df) != 0) {
            *(f32*)((u8*)this_ + 0x10) = *(f32*)((u8*)this_ + 0x10) - *(f32*)((u8*)this_ + 0x14);
            *(f32*)((u8*)this_ + 0x14) = lbl_8053D050;
            *(f32*)((u8*)this_ + 0x44) = lbl_8053D050;
            *(f32*)((u8*)this_ + 0x40) = lbl_8053D074;
            *(s32*)((u8*)this_ + 0x230) = 2;
        }
    } else {
        *(s32*)((u8*)this_ + 0x230) = 4;
    }
}
#pragma global_optimizer reset

