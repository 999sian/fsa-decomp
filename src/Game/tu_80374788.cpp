#include "Game/RegionalOffsets.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JGeometry/Box.h"
#define Vec ActorVec
#include "Game/Actor.h"
#include "Game/ItemBase.h"
#include "Game/ColorPushBlock.h"


extern "C" char lbl_804AE620[];
extern "C" void __dt__5ActorFv(Actor*, s32);
extern "C" Actor* fn_80374788(Actor* p, s16 n) {
    if (p != 0) {
        *(void**)p = lbl_804AE620;
        __dt__5ActorFv(p, 0);
        if (n > 0) {
            operator delete(p);
        }
    }
    return p;
}

extern "C" char lbl_80475120[];
extern "C" const f32 lbl_80542ED8;
extern "C" void Actor_DrawSprite(void* actor, const char* file, s32 idx, void* rec, s32 p5, f32 a, f32 b);
extern "C" void fn_80307AC8(void* obj, u32 id, void* pos, u32 kind, u32 a, u32 b, s32 c);
static inline void drawTypeSprite(Actor* actor, DrawRec* rec, s32 idx) {
    rec->b1d = -1;
    Actor_DrawSprite(actor, lbl_80475120, idx + 0x45, rec, 0, lbl_80542ED8, lbl_80542ED8);
}
#pragma push
extern "C" void fn_803747E8(Actor* this_) {
    DrawRec rec;
    s32 idx = 0;
    s32 type = *(s32*)((char*)this_ + 0x240);
    if (type) {
        idx = type + 3;
    }
    drawTypeSprite(this_, &rec, idx);
    fn_80307AC8(*(void**)((char*)this_ + 0x198), this_->field_04, (char*)this_ + 0xc, idx + 0x45, 0, 0, -1);
}
#pragma pop
extern "C" f32 const lbl_80542EDC;
extern "C" u8 Actor_ResolveTerrainCollision(Actor* actor, s32 delta, s32 flags);
extern "C" const Vec gColorBlockProbeOffsets[];
extern "C" bool Player_CheckAreaByIndex(int, void*, int, f32, int);
extern "C" int GetPlayerFormation(int);
extern "C" bool fn_8022F478(int);
extern "C" int GetPlayerPushedActorHandle(int);
#pragma push
#pragma opt_propagation off
// Probe one tile ahead and check for blocking players if terrain pushes the block back.
extern "C" bool ColorPushBlock_CanMove(Actor* block, u8 direction) {
    f32 probeY;
    JGeometry::TVec3f savedPos;
    JGeometry::TVec3f correction;
    JGeometry::TBox2f bounds;
    s32 blockHandle;
    bool canMove = false;
    savedPos = *(JGeometry::TVec3f*)&block->field_0C;
    block->field_3C.x = gColorBlockProbeOffsets[direction].x;
    probeY = gColorBlockProbeOffsets[direction].y;
    block->field_3C.y = probeY;
    block->field_3C.z = gColorBlockProbeOffsets[direction].z;
    *(JGeometry::TVec3f*)&block->field_0C += *(JGeometry::TVec3f*)&block->field_3C;
    correction.set(0.0f, 0.0f, 0.0f);
    if (Actor_ResolveTerrainCollision(block, (s32)&correction, 0)) {
        switch (direction) {
        case COLOR_BLOCK_POS_X:
            if (correction.x >= 0.0f) canMove = true;
            break;
        case COLOR_BLOCK_NEG_X:
            if (correction.x <= 0.0f) canMove = true;
            break;
        case COLOR_BLOCK_POS_Y:
            if (correction.y >= 0.0f) canMove = true;
            break;
        case COLOR_BLOCK_NEG_Y:
            if (correction.y <= 0.0f) canMove = true;
            break;
        }
    } else {
        canMove = true;
    }
    if (!canMove) {
        bounds.set(*(JGeometry::TBox2f*)&block->field_60);
        bounds.addPos(*(JGeometry::TVec2f*)&block->field_0C);
        canMove = true;
        for (int player = 0; player < 4; player++) {
            if (Player_CheckAreaByIndex(player, &bounds, block->field_04, 0.0f, 0)) {
                if (GetPlayerFormation(player) != 5 || !fn_8022F478(player)) {
                    blockHandle = block->field_198;
                    s32 pushedHandle = GetPlayerPushedActorHandle(player);
                    if (pushedHandle != blockHandle) canMove = false;
                }
            }
        }
    }
    *(JGeometry::TVec3f*)&block->field_0C = savedPos;
    ((JGeometry::TVec3f*)&block->field_3C)->set(0.0f, 0.0f, 0.0f);
    return canMove;
}
#pragma pop
extern "C" f32 lbl_80542EE0;
extern "C" f32 lbl_80542EE4;
extern "C" f32 lbl_80542EE8;
extern "C" void Players_RegisterArea(f32* box, s32 room, s32 handle);
extern "C" u8* fn_8020D58C(s32 a);
extern "C" void fn_8020D7D0(u8* rec, s32 handle);
extern "C" const f32 lbl_80542EDC;
extern "C" const f32 lbl_80542EEC;
extern "C" const f32 lbl_80542EFC;
extern "C" const f32 lbl_80542F00;
extern "C" u8 Actor_ResolveTerrainCollision(Actor*,s32,s32);
extern "C" u16 getMapCellType(void*,s32);
extern "C" s32 CountPlayersStandingOn(s32);
extern "C" s32 fn_80238BC4(s32);
extern "C" s32 fn_80239558(void*,s32,s32);
extern "C" void* GetAreaManager();
extern "C" void AreaManager_SetActorFlag(void*,s32,u8);
extern "C" void fn_80238E08(s32);
extern "C" void Actor_PlaySound(Actor*,s32,s32);
extern "C" JGeometry::TVec3f lbl_804A79E0[];
extern "C" const Vec lbl_804750C0[];

extern "C" void fn_80374BAC(Actor* this_) {
    u8* p = (u8*)this_;
    JGeometry::TBox2f bounds;
    bounds.set(*(JGeometry::TBox2f*)(p + 0x60));
    bounds.addPos(*(JGeometry::TVec2f*)(p + 0xc));
    if (*(s32*)(p + 0x244) != 0) {
        ((f32*)&bounds)[0] -= lbl_80542EE0;
        ((f32*)&bounds)[1] -= lbl_80542EE0;
        ((f32*)&bounds)[2] += lbl_80542EE0;
        ((f32*)&bounds)[3] += lbl_80542EE0;
    } else {
        ((f32*)&bounds)[0] -= lbl_80542ED8;
        ((f32*)&bounds)[1] -= lbl_80542ED8;
        ((f32*)&bounds)[2] += lbl_80542ED8;
        ((f32*)&bounds)[3] += lbl_80542ED8;
    }
    Players_RegisterArea((f32*)&bounds, *(s32*)(p + 4), *(s32*)(p + 0x198));
    if (*(s32*)(p + 0x244) != 0) {
        ((f32*)&bounds)[0] -= lbl_80542EE4;
        ((f32*)&bounds)[1] -= lbl_80542EE4;
        ((f32*)&bounds)[2] += lbl_80542EE4;
        ((f32*)&bounds)[3] += lbl_80542EE4;
    } else {
        ((f32*)&bounds)[0] -= lbl_80542EE8;
        ((f32*)&bounds)[1] -= lbl_80542EE8;
        ((f32*)&bounds)[2] += lbl_80542EE8;
        ((f32*)&bounds)[3] += lbl_80542EE8;
    }

    s32 handle = *(s32*)(p + 0x198);
    u8* mgr = ((u8* (*)())fn_8020D58C)();
    fn_8020D7D0(mgr + mgr[0] * 0x784 + 4, handle);
    JGeometry::TVec3f probe;
    if (*(s32*)(p + 0x244) != 0) {
        (*(JGeometry::TVec3f*)(p + 0xc)).x = (s32)((s32)(*(JGeometry::TVec3f*)(p + 0xc)).x + 4) / 8 * 8;
        (*(JGeometry::TVec3f*)(p + 0xc)).y = (s32)((s32)(*(JGeometry::TVec3f*)(p + 0xc)).y + 4) / 8 * 8;
        return;
    }
    if (PSVECDistance(&(*(JGeometry::TVec3f*)(p + 0xc)), &(*(JGeometry::TVec3f*)(p + 0x230))) >= lbl_80542EEC) {
        if (!Actor_ResolveTerrainCollision(this_, 0, 0)) {
            probe = (*(JGeometry::TVec3f*)(p + 0x3c));
            probe.normalize();
            probe.scale(lbl_80542EFC);
            probe.add((*(JGeometry::TVec3f*)(p + 0xc)));
            u16 tile = getMapCellType(&probe, *(s32*)(p + 4));
            u16 current = getMapCellType(&(*(JGeometry::TVec3f*)(p + 0xc)), *(s32*)(p + 4));
            if (current == 0x50 && (tile == 0 || tile == 0x50)) {
                JGeometry::TVec3f saved((*(JGeometry::TVec3f*)(p + 0x3c)));
                if (ColorPushBlock_CanMove(this_, *(u32*)(p + 0x90) & 3) == 1) {
                    (*(JGeometry::TVec3f*)(p + 0x3c)) = saved;
                    (*(JGeometry::TVec3f*)(p + 0x230)).x = (*(JGeometry::TVec3f*)(p + 0xc)).x;
                    (*(JGeometry::TVec3f*)(p + 0x230)).y = (*(JGeometry::TVec3f*)(p + 0xc)).y;
                    (*(JGeometry::TVec3f*)(p + 0x230)).z = (*(JGeometry::TVec3f*)(p + 0xc)).z;
                    (*(JGeometry::TVec3f*)(p + 0x230)).x = (s32)((s32)(*(JGeometry::TVec3f*)(p + 0x230)).x + 4) / 8 * 8;
                    (*(JGeometry::TVec3f*)(p + 0x230)).y = (s32)((s32)(*(JGeometry::TVec3f*)(p + 0x230)).y + 4) / 8 * 8;
                    return;
                }
            }
        }
        if ((*(JGeometry::TVec3f*)(p + 0xc)).x <= lbl_80542F00 + *(f32*)(p + 0x24) && (*(JGeometry::TVec3f*)(p + 0xc)).x >= *(f32*)(p + 0x24) - lbl_80542F00) {
            (*(JGeometry::TVec3f*)(p + 0xc)).x = *(f32*)(p + 0x24);
        } else {
            (*(JGeometry::TVec3f*)(p + 0xc)).x = (s32)((s32)(*(JGeometry::TVec3f*)(p + 0xc)).x + 4) / 8 * 8;
        }
        if ((*(JGeometry::TVec3f*)(p + 0xc)).y <= lbl_80542F00 + *(f32*)(p + 0x28) && (*(JGeometry::TVec3f*)(p + 0xc)).y >= *(f32*)(p + 0x28) - lbl_80542F00) {
            (*(JGeometry::TVec3f*)(p + 0xc)).y = *(f32*)(p + 0x28);
        } else {
            (*(JGeometry::TVec3f*)(p + 0xc)).y = (s32)((s32)(*(JGeometry::TVec3f*)(p + 0xc)).y + 4) / 8 * 8;
        }
        (*(JGeometry::TVec3f*)(p + 0x230)) = (*(JGeometry::TVec3f*)(p + 0xc));
        (*(JGeometry::TVec3f*)(p + 0x3c)).x = lbl_80542EDC;
        (*(JGeometry::TVec3f*)(p + 0x3c)).y = lbl_80542EDC;
        (*(JGeometry::TVec3f*)(p + 0x3c)).z = lbl_80542EDC;
        *(JGeometry::TVec3f*)(p + 0x18) = (*(JGeometry::TVec3f*)(p + 0xc));
        this_->v10(0xff, 1);
        *(s32*)(p + 0x240) = 0;
        *(s32*)(p + 0x244) = 1;
        return;
    }
    JGeometry::TVec3f previous((*(JGeometry::TVec3f*)(p + 0xc)));
    (*(JGeometry::TVec3f*)(p + 0xc)).add((*(JGeometry::TVec3f*)(p + 0x3c)));
    if ((u8)(*(JGeometry::TVec3f*)(p + 0x3c)).isZero() == 0) {
        if (*(s32*)(p + 0x9c) >= 0) (*(JGeometry::TVec3f*)(p + 0xc)) = previous;
        return;
    }
    if (CountPlayersStandingOn(*(s32*)(p + 0x198)) < 1) return;
    if (!(PSVECDistance(&(*(JGeometry::TVec3f*)(p + 0xc)), (JGeometry::TVec3f*)(p + 0x24)) < lbl_80542EEC)) return;
    s32 direction = fn_80238BC4(*(s32*)(p + 0x198));
    JGeometry::TVec3f step;
    JGeometry::TVec3f savedPos((*(JGeometry::TVec3f*)(p + 0xc)));
    step.x = lbl_804A79E0[direction].x;
    step.y = lbl_804A79E0[direction].y;
    step.z = lbl_804A79E0[direction].z;
    if (*(s32*)(p + 0x240) != 0) {
        s32 hit = fn_80239558((f32*)&bounds, *(s32*)(p + 4), *(s32*)(p + 0x198));
        if (*(s32*)(p + 0x240) - 1 != hit) return;
    }
    if (direction != (s32)(*(u32*)(p + 0x90) & 3)) return;
    if (!ColorPushBlock_CanMove(this_, direction)) return;
    if (*(u8*)(p + 0x248) == 0) {
        AreaManager_SetActorFlag(GetAreaManager(), *(s32*)(p + 0x16c), direction + 1);
    }
    (*(JGeometry::TVec3f*)(p + 0xc)).add(step);
    if (Actor_ResolveTerrainCollision(this_, 0, 0)) {
        (*(JGeometry::TVec3f*)(p + 0xc)) = savedPos;
        return;
    }
    (*(JGeometry::TVec3f*)(p + 0xc)) = savedPos;
    if (direction >= 0 && direction < 4) {
    fn_80238E08(*(s32*)(p + 0x198));
    this_->field_3C.x = lbl_804750C0[direction].x;
    this_->field_3C.y = lbl_804750C0[direction].y;
    this_->field_3C.z = lbl_804750C0[direction].z;
    probe = (*(JGeometry::TVec3f*)(p + 0x3c));
    probe.normalize();
    probe.scale(lbl_80542EFC);
    probe.add((*(JGeometry::TVec3f*)(p + 0xc)));
    if (getMapCellType(&probe, *(s32*)(p + 4)) == 0x50) {
        (*(JGeometry::TVec3f*)(p + 0x3c)).normalize();
        (*(JGeometry::TVec3f*)(p + 0x3c)).scale(lbl_80542ED8);
    }
    (*(JGeometry::TVec3f*)(p + 0x230)).x = (*(JGeometry::TVec3f*)(p + 0xc)).x;
    (*(JGeometry::TVec3f*)(p + 0x230)).y = (*(JGeometry::TVec3f*)(p + 0xc)).y;
    (*(JGeometry::TVec3f*)(p + 0x230)).z = (*(JGeometry::TVec3f*)(p + 0xc)).z;
    Actor_PlaySound(this_, 0x30004, 0);
    }
}

extern "C" void* GetActorPool(void);
extern "C" s32 ActorPool_FindNextOfType(void* a, u32 b, s32 c);
extern "C" void* ActorPool_GetByHandle(void* a, s32 b);
extern "C" u8 Actor_ApplySavedPush(void* a, s32 b, s32 c);
extern "C" u8* gGameContext;
extern "C" const f32 lbl_80542EDC;
extern "C" const f32 lbl_80542F10;
extern "C" const f32 lbl_80542F14;
extern "C" const f32 lbl_80542F18;
// Sets up a 'BCK2' push block: picks the color of the player who can push it, centers it on its tile, and
// if it was already pushed (on an earlier visit, or by its spawn parameter) leaves it where it ended up.
extern "C" void ColorPushBlock_Init(Actor* this_) {
    s32 usedColors;
    ColorPushBlock* block = (ColorPushBlock*)this_;
    s32 otherHandle;
    s32 color;
    union {
        u32 i;
        f32 f;
    } bits;
    f32 centerX;
    f32 centerY;

    block->mVelX = lbl_80542EDC;
    block->mVelY = lbl_80542EDC;
    block->mVelZ = lbl_80542EDC;
    color = (block->mSpawnParam >> COLOR_BLOCK_COLOR_SHIFT) & COLOR_BLOCK_COLOR_MASK;
    if (color == COLOR_BLOCK_RANDOM) {
        usedColors = 0;
        otherHandle = -1;
        while (true) {
            otherHandle = ActorPool_FindNextOfType(GetActorPool(), 'BCK2', otherHandle);
            if (otherHandle < 0) {
                break;
            }
            if (otherHandle == block->mHandle) {
                continue;
            }
            void* other = ActorPool_GetByHandle(GetActorPool(), otherHandle);
            if (other != 0 && ((ColorPushBlock*)other)->mColor != COLOR_BLOCK_ANY_PLAYER) {
                usedColors |= 1 << ((ColorPushBlock*)other)->mColor;
            }
        }
        // Draw colors 1 to 4 until one is free; any will do when all four are taken.
        f32 one;
        f32 range;
        range = lbl_80542F10;
        one = lbl_80542ED8;
        for (;;) {
            u8* game = gGameContext;
            *(u32*)(game + GAME_RNG_SEED) = *(u32*)(game + GAME_RNG_SEED) * 0x19660d + 0x3c6ef35f;
            bits.i = (*(u32*)(game + GAME_RNG_SEED) >> 9) | 0x3f800000;
            block->mColor = (s32)(range * (bits.f - one) + one);
            if ((usedColors & COLOR_BLOCK_ALL_COLORS) == COLOR_BLOCK_ALL_COLORS) {
                break;
            }
            if (((1 << block->mColor) & usedColors) == 0) {
                break;
            }
        }
    } else {
        block->mColor = color;
    }
    centerX = (f32)((s32)block->mPosX / 16 * 16 + 8);
    block->mStartX = centerX;
    block->mPosX = centerX;
    centerY = (f32)((s32)block->mPosY / 16 * 16 + 8);
    block->mStartY = centerY;
    block->mPosY = centerY;
    JGeometry::setTVec3f(&block->mPosX, block->mMoveStart);
    block->mRect[0] = lbl_80542F14;
    block->mRect[1] = lbl_80542F14;
    block->mRect[2] = lbl_80542F18;
    block->mRect[3] = lbl_80542F18;
    block->mRect2[0] = lbl_80542F14;
    block->mRect2[1] = lbl_80542F14;
    block->mRect2[2] = lbl_80542F18;
    block->mRect2[3] = lbl_80542F18;
    block->unk_0x1a4 = 1;
    block->unk_0x0b8 = 2;
    block->mPushed = 0;
    block->mNotSaved = (block->mSpawnParam >> COLOR_BLOCK_NOT_SAVED_SHIFT) & 1;
    if (block->mNotSaved == 0 && Actor_ApplySavedPush(&block->mPosX, 0, block->mPlacementIndex) != 0) {
        block->mPushed = 1;
        this_->v10(0xff, 1);
        block->mColor = COLOR_BLOCK_ANY_PLAYER;
    }
    if (((block->mSpawnParam >> COLOR_BLOCK_STARTS_PUSHED_SHIFT) & COLOR_BLOCK_STARTS_PUSHED_MASK) != 0) {
        block->mPushed = 1;
    }
}

extern "C" void __ct__17JASGenericMemPoolFv(void*);
extern "C" void __register_global_object(void*, void (*)(void*), void*);
extern "C" void __dt__50JASMemPool_MultiThreaded_Q28JASTrack11TChannelMgrFv(void*);
extern "C" void __dt__35JASMemPool_MultiThreaded_8JASTrackFv(void*);
extern "C" void __dt__38JASMemPool_MultiThreaded_10JASChannelFv(void*);
extern "C" void __dt__29JASMemPool_15JASPoolObj3_FSAFv(void*);
extern "C" void __dt__29JASMemPool_15JASPoolObj4_FSAFv(void*);
extern "C" void __dt__22JASMemPool_9JAIStreamFv(void*);
extern "C" void __dt__27JASMemPool_13JAISoundChildFv(void*);
extern "C" void __dt__19JASMemPool_6JAISeqFv(void*);
extern "C" void __dt__18JASMemPool_5JAISeFv(void*);
extern "C" char memPool___58JASPoolAllocObject_MultiThreaded_Q28JASTrack11TChannelMgr[];
extern "C" char __init__memPool___58JASPoolAllocObject_MultiThreaded_Q28JASTrack11TChannelMgr;
extern "C" char memPool___43JASPoolAllocObject_MultiThreaded_8JASTrack[];
extern "C" char __init__memPool___43JASPoolAllocObject_MultiThreaded_8JASTrack;
extern "C" char memPool___46JASPoolAllocObject_MultiThreaded_10JASChannel[];
extern "C" char __init__memPool___46JASPoolAllocObject_MultiThreaded_10JASChannel;
extern "C" char memPool___37JASPoolAllocObject_15JASPoolObj3_FSA[];
extern "C" char __init__memPool___37JASPoolAllocObject_15JASPoolObj3_FSA;
extern "C" char memPool___37JASPoolAllocObject_15JASPoolObj4_FSA[];
extern "C" char __init__memPool___37JASPoolAllocObject_15JASPoolObj4_FSA;
extern "C" char memPool___30JASPoolAllocObject_9JAIStream[];
extern "C" char __init__memPool___30JASPoolAllocObject_9JAIStream;
extern "C" char memPool___35JASPoolAllocObject_13JAISoundChild[];
extern "C" char __init__memPool___35JASPoolAllocObject_13JAISoundChild;
extern "C" char memPool___27JASPoolAllocObject_6JAISeq[];
extern "C" char __init__memPool___27JASPoolAllocObject_6JAISeq;
extern "C" char memPool___26JASPoolAllocObject_5JAISe[];
extern "C" char __init__memPool___26JASPoolAllocObject_5JAISe;
extern "C" void fn_8037574C(void) {
    static u32 c0[3], c1[3], c2[3], c3[3], c4[3], c5[3], c6[3], c7[3], c8[3];
    if (__init__memPool___58JASPoolAllocObject_MultiThreaded_Q28JASTrack11TChannelMgr == 0) {
        __ct__17JASGenericMemPoolFv(memPool___58JASPoolAllocObject_MultiThreaded_Q28JASTrack11TChannelMgr);
        __register_global_object(memPool___58JASPoolAllocObject_MultiThreaded_Q28JASTrack11TChannelMgr, __dt__50JASMemPool_MultiThreaded_Q28JASTrack11TChannelMgrFv, c0);
        __init__memPool___58JASPoolAllocObject_MultiThreaded_Q28JASTrack11TChannelMgr = 1;
    }
    if (__init__memPool___43JASPoolAllocObject_MultiThreaded_8JASTrack == 0) {
        __ct__17JASGenericMemPoolFv(memPool___43JASPoolAllocObject_MultiThreaded_8JASTrack);
        __register_global_object(memPool___43JASPoolAllocObject_MultiThreaded_8JASTrack, __dt__35JASMemPool_MultiThreaded_8JASTrackFv, c1);
        __init__memPool___43JASPoolAllocObject_MultiThreaded_8JASTrack = 1;
    }
    if (__init__memPool___46JASPoolAllocObject_MultiThreaded_10JASChannel == 0) {
        __ct__17JASGenericMemPoolFv(memPool___46JASPoolAllocObject_MultiThreaded_10JASChannel);
        __register_global_object(memPool___46JASPoolAllocObject_MultiThreaded_10JASChannel, __dt__38JASMemPool_MultiThreaded_10JASChannelFv, c2);
        __init__memPool___46JASPoolAllocObject_MultiThreaded_10JASChannel = 1;
    }
    if (__init__memPool___37JASPoolAllocObject_15JASPoolObj3_FSA == 0) {
        __ct__17JASGenericMemPoolFv(memPool___37JASPoolAllocObject_15JASPoolObj3_FSA);
        __register_global_object(memPool___37JASPoolAllocObject_15JASPoolObj3_FSA, __dt__29JASMemPool_15JASPoolObj3_FSAFv, c3);
        __init__memPool___37JASPoolAllocObject_15JASPoolObj3_FSA = 1;
    }
    if (__init__memPool___37JASPoolAllocObject_15JASPoolObj4_FSA == 0) {
        __ct__17JASGenericMemPoolFv(memPool___37JASPoolAllocObject_15JASPoolObj4_FSA);
        __register_global_object(memPool___37JASPoolAllocObject_15JASPoolObj4_FSA, __dt__29JASMemPool_15JASPoolObj4_FSAFv, c4);
        __init__memPool___37JASPoolAllocObject_15JASPoolObj4_FSA = 1;
    }
    if (__init__memPool___30JASPoolAllocObject_9JAIStream == 0) {
        __ct__17JASGenericMemPoolFv(memPool___30JASPoolAllocObject_9JAIStream);
        __register_global_object(memPool___30JASPoolAllocObject_9JAIStream, __dt__22JASMemPool_9JAIStreamFv, c5);
        __init__memPool___30JASPoolAllocObject_9JAIStream = 1;
    }
    if (__init__memPool___35JASPoolAllocObject_13JAISoundChild == 0) {
        __ct__17JASGenericMemPoolFv(memPool___35JASPoolAllocObject_13JAISoundChild);
        __register_global_object(memPool___35JASPoolAllocObject_13JAISoundChild, __dt__27JASMemPool_13JAISoundChildFv, c6);
        __init__memPool___35JASPoolAllocObject_13JAISoundChild = 1;
    }
    if (__init__memPool___27JASPoolAllocObject_6JAISeq == 0) {
        __ct__17JASGenericMemPoolFv(memPool___27JASPoolAllocObject_6JAISeq);
        __register_global_object(memPool___27JASPoolAllocObject_6JAISeq, __dt__19JASMemPool_6JAISeqFv, c7);
        __init__memPool___27JASPoolAllocObject_6JAISeq = 1;
    }
    if (__init__memPool___26JASPoolAllocObject_5JAISe == 0) {
        __ct__17JASGenericMemPoolFv(memPool___26JASPoolAllocObject_5JAISe);
        __register_global_object(memPool___26JASPoolAllocObject_5JAISe, __dt__18JASMemPool_5JAISeFv, c8);
        __init__memPool___26JASPoolAllocObject_5JAISe = 1;
    }
}

