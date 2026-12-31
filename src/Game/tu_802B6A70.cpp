#define GAME_ACTOR_USE_SDK_VEC
#include "Game/RegionalOffsets.h"
#include "Game/Actor.h"
#include "JSystem/JKernel/JKRArchive.h"
#include "Game/ItemBase.h"
#include "JSystem/JMath/Inline.h"
#include "JSystem/JGeometry/Vec.h"
#include "Game/CarryableTile.h"
#include "JSystem/JParticle/JPAEmitter.h"

struct Vec3f {
    f32 x, y, z;
    Vec3f(f32 ax, f32 ay, f32 az) {
        x = ax;
        y = ay;
        z = az;
    }
    operator void*() { return this; }
};

extern "C" void* gGameContext;

/* Advance the game RNG and return a [0,1) float. */
static inline f32 rand01() {
    u8* s = (u8*)gGameContext;
    *(u32*)(s + GAME_RNG_SEED) = *(u32*)(s + GAME_RNG_SEED) * 0x19660du + 0x3c6ef35fu;
    u32 a = (*(u32*)(s + GAME_RNG_SEED) >> 9) | 0x3f800000u;
    return *(f32*)&a - 1.0f;
}
extern "C" u8 lbl_8046CAD0[];
extern "C" void Actor_DrawTexture(Actor* p, void* obj, f32 x, f32 y, f32 z, void* buf, s32 n);


extern "C" char lbl_804A87A8[];
extern "C" void __dt__5ActorFv(Actor*, s32);
extern "C" void ReleaseEmitter(void*);
extern "C" void* GetActorPool(void);
extern "C" s32 SpawnParticleEffect(u32 id, void* p, f32 f, u32 a, u32 b, u32 c, u32 d, u32 e, u32 g);
extern "C" void Actor_PlaySound(Actor* a, u32 code, u32 z);
extern "C" s32 Actor_Spawn(void* mgr, u32 tag, u32 id, f32* pos, s32 n);
extern "C" Actor* ActorPool_GetByHandle(void* mgr, s32 idx);
extern "C" s32 Actor_CreateByID(void* mgr, u32 id, u32 room, void* pos, u32 param, s32 a, s32 b);
extern "C" s32 sWoodBlockRupeeDrops[];
extern const f32 lbl_80540A7C;
extern const f32 lbl_80540A80;
extern const f32 lbl_80540A84;
extern "C" void* GetAreaManager(void);
extern "C" void* GetStageTypeName(void* mgr);
extern "C" u8 AreaManager_GetActorFlag(void* mgr, void* arg);
extern "C" void WaveMgr_SetTileBlock(void* mgr, const Vec3f& pos, s32 room, s32 n, s32 flag);
extern "C" void* lbl_8053AC98;
#pragma opt_lifetimes off
// Breaks the wooden block: plays the splinter effects for its stage variant and the break
// sound, then drops either four rupees flung in random directions (drop type 0) or a fairy
// (drop type 2), and deactivates the actor.
extern "C" void WoodBlock_Break(Actor* block) {
    s32 i;
    s32 variant = **(char**)((char*)block + 0x248);

    if ((s16)variant == 'r' || variant == 's' || variant == 'y') {
        SpawnParticleEffect(block->field_04, &block->field_0C, 1.0f, 0xad, 1, 0, 0, 0, 1);
        SpawnParticleEffect(block->field_04, &block->field_0C, 1.0f, 0xb1, 1, 0, 0, 0, 1);
        SpawnParticleEffect(block->field_04, &block->field_0C, 1.0f, 0xb2, 1, 0, 0, 0, 1);
    } else if (variant == 'u') {
        SpawnParticleEffect(block->field_04, &block->field_0C, 1.0f, 0xae, 1, 0, 0, 0, 1);
        SpawnParticleEffect(block->field_04, &block->field_0C, 1.0f, 0xb3, 1, 0, 0, 0, 1);
        SpawnParticleEffect(block->field_04, &block->field_0C, 1.0f, 0xb4, 1, 0, 0, 0, 1);
    } else {
        SpawnParticleEffect(block->field_04, &block->field_0C, 1.0f, 0xad, 1, 0, 0, 0, 1);
        SpawnParticleEffect(block->field_04, &block->field_0C, 1.0f, 0xaf, 1, 0, 0, 0, 1);
        SpawnParticleEffect(block->field_04, &block->field_0C, 1.0f, 0xb0, 1, 0, 0, 0, 1);
    }
    Actor_PlaySound(block, 0x30003, 0);
    if (*(s32*)((char*)block + 0x238) == 0) {
        i = 0;
        do {
            s32 handle = Actor_Spawn(GetActorPool(), 'RUPY', block->field_04, (f32*)&block->field_0C, sWoodBlockRupeeDrops[i]);
            if (handle >= 0) {
                Actor* rupee = ActorPool_GetByHandle(GetActorPool(), handle);
                if (rupee) {
                    JGeometry::TVec3f vel(2.0f - 4.0f * rand01(), 2.0f - 4.0f * rand01(), 3.0f * rand01() + 3.0f);
                    *(JGeometry::TVec3f*)&rupee->field_3C = vel;
                }
            }
            i++;
        } while (i < 4);
    } else if (*(s32*)((char*)block + 0x238) == 2) {
        Actor_CreateByID(GetActorPool(), 'FARY', block->field_04, &block->field_0C, 0, -1, -1);
    }
    block->field_11C = 0;
}
#pragma opt_lifetimes reset
/* Draw a carryable tile while it is off the map (resetting or lifted): the TIMG texture
 * for its stage type, chosen by the first letter of the stage name, from the UI archive. */
extern "C" void CarryableTile_Draw(Actor* tile) {
    u8* unusedCursor;
    u8* rodata;
    s32 unusedIndex;
    void* archive;
    void* texture;
    s32 stageType;

    rodata = lbl_8046CAD0;
    if (*(s32*)((char*)tile + TILE_STATE) == TILE_RESETTING || *(s32*)((char*)tile + TILE_STATE) >= TILE_LIFTED) {
        DrawRec rec;
        rec.b1c = 0;
        rec.b1d = 1;

        stageType = **(char**)((char*)tile + TILE_STAGE_NAME);
        if ((s16)stageType == 'r' || stageType == 's' || stageType == 'y') {
            archive = *(void**)((char*)gGameContext + GAME_UI_ARCHIVE);
            texture = ((JKRArchive*)archive)->getResource('TIMG', (const char*)rodata + 0x30);
            Actor_DrawTexture(tile, texture, 0.0f, -18.0f, 0.0f, &rec, 7);
        } else if (stageType == 'l' || stageType == 'x' || stageType == 'p') {
            archive = *(void**)((char*)gGameContext + GAME_UI_ARCHIVE);
            texture = ((JKRArchive*)archive)->getResource('TIMG', (const char*)rodata + 0x40);
            Actor_DrawTexture(tile, texture, 0.0f, -18.0f, 0.0f, &rec, 7);
        } else if (stageType == 'u') {
            archive = *(void**)((char*)gGameContext + GAME_UI_ARCHIVE);
            texture = ((JKRArchive*)archive)->getResource('TIMG', (const char*)rodata + 0x50);
            Actor_DrawTexture(tile, texture, 0.0f, -18.0f, 0.0f, &rec, 7);
        } else {
            archive = *(void**)((char*)gGameContext + GAME_UI_ARCHIVE);
            texture = ((JKRArchive*)archive)->getResource('TIMG', (const char*)rodata + 0x60);
            Actor_DrawTexture(tile, texture, 0.0f, -18.0f, 0.0f, &rec, 7);
        }
    }
}
#pragma peephole reset
extern "C" u8 Player_IsEnabled(s32);
extern "C" u8 fn_80236E3C(s32);
extern "C" u8 fn_80239C00(s32, void*, u32);
extern "C" f32* GetPlayerPosition(s32);
extern "C" s32 Player_GetFacingByIndex(s32);
extern "C" u8 TryPlayerPickUpActor(s32, s32, s32, s32);
extern "C" void AreaManager_SetActorFlag(void*, s32, s32);
extern "C" s32 GetPlayerFormation(s32);
extern "C" u8 fn_8022F478(s32);
extern "C" void fn_80230C6C(s32);
extern "C" s32 GetPlayerRoom(s32);
extern "C" f32* GetPlayerPos(s32);
extern "C" u8 Actor_HitOverlappingPlayers(Actor*, s32, s32, s32);
extern "C" u8 fn_801F2B20(Actor*, s32);
extern "C" void* gGraphicsMgr;
extern "C" void Camera_AddFocusPoint(void*, void*);
// Detect a pickup, remove the tile from the room, and update it while carried or thrown.
extern "C" void fn_802B7044(Actor* tile) {
    u8* tileBytes = (u8*)tile;
    switch (*(s32*)(tileBytes + TILE_STATE)) {
    case TILE_WAITING: {
        f32 bounds[4];
        s32 playerIndex = 0;
        tile->field_60 = -30.0f;
        tile->field_64 = -20.0f;
        tile->field_68 = 30.0f;
        tile->field_6C = 20.0f;
        bounds[0] = tile->field_60;
        bounds[1] = tile->field_64;
        bounds[2] = tile->field_68;
        bounds[3] = tile->field_6C;
        f32 x;
        f32 y = tile->mPos.y;
        x = tile->mPos.x;
        bounds[0] += x;
        bounds[1] += y;
        bounds[2] += x;
        bounds[3] += y;
        for (; playerIndex < 4; playerIndex++) {
            if (Player_IsEnabled(playerIndex) && fn_80236E3C(playerIndex) && fn_80239C00(playerIndex, bounds, tile->mRoom)) {
                f32* pos = GetPlayerPosition(playerIndex);
                f32 reachX = pos[0];
                f32 reachY = pos[1];
                s32 facing = Player_GetFacingByIndex(playerIndex);
                f32* reachOffset = (f32*)(lbl_8046CAD0 + facing * 8);
                reachX += reachOffset[0];
                reachY += reachOffset[1];
                u8 inReach = 0;
                if (reachX >= bounds[0] && reachY >= bounds[1] && reachX < bounds[2] && reachY < bounds[3]) {
                    inReach = 1;
                }
                if (inReach == 1 && TryPlayerPickUpActor(playerIndex, tile->field_198, 1, 0)) {
                    AreaManager_SetActorFlag(GetAreaManager(), tile->field_16C, 1);
                    *(s32*)(tileBytes + TILE_LIFT_TIMER) = 50;
                    *(s32*)(tileBytes + TILE_STATE) = TILE_LIFT_DELAY;
                    break;
                }
            }
        }
        if (*(s32*)(tileBytes + TILE_STATE) == TILE_WAITING && *(s32*)(tileBytes + TILE_LIFT_TIMER) != 0) {
            *(s32*)(tileBytes + TILE_LIFT_TIMER) -= 1;
        }
        break;
    }
    case TILE_RESETTING:
        *(s32*)(tileBytes + TILE_STATE) = TILE_WAITING;
        *(s32*)(tileBytes + TILE_LIFT_TIMER) = 20;
        break;
    case TILE_LIFT_DELAY:
        *(s32*)(tileBytes + TILE_LIFT_TIMER) -= 1;
        if (*(s32*)(tileBytes + TILE_LIFT_TIMER) == 0) {
            s32 roomMask = *(s32*)(tileBytes + TILE_ROOM_MASK);
            s32 room = tile->mRoom;
            WaveMgr_SetTileBlock(lbl_8053AC98, Vec3f(tile->mPos.x - 8.0f, tile->mPos.y, tile->mPos.z), room, roomMask, 0);
            *(s32*)(tileBytes + TILE_STATE) = TILE_LIFTED;
            if (**(u8**)(tileBytes + TILE_STAGE_NAME) == 'u') {
                *(s32*)(tileBytes + TILE_EMITTER) = SpawnParticleEffect(tile->mRoom, Vec3f(tile->mPos.x, tile->mPos.y, tile->mPos.z), 1.0f, 0x280, 0, 0, 0, 0, 1);
            } else {
                *(s32*)(tileBytes + TILE_EMITTER) = SpawnParticleEffect(tile->mRoom, Vec3f(tile->mPos.x, tile->mPos.y, tile->mPos.z), 1.0f, 0x27f, 0, 0, 0, 0, 1);
            }
            *(s32*)(tileBytes + TILE_EMITTER_TIMER) = 50;
        }
        break;
    case TILE_LIFTED:
        if (tile->field_C4 != 0) {
            if ((GetPlayerFormation(tile->field_C8) == 4 || GetPlayerFormation(tile->field_C8) == 5) && fn_8022F478(tile->field_C8)) {
                fn_80230C6C(tile->field_C8);
            } else if (GetPlayerRoom(tile->field_C8) < 8) {
                f32* pos = GetPlayerPos(tile->field_C8);
                tile->mPos.x = pos[0];
                tile->mPos.y = pos[1];
                tile->mPos.z = pos[2];
                JPABaseEmitter* emitter = *(JPABaseEmitter**)(tileBytes + TILE_EMITTER);
                if (emitter != 0) {
                    if (*(s32*)(tileBytes + TILE_EMITTER_TIMER) == 0) {
                        emitter->mFlags |= JPAEMIT_StopEmitting;
                        emitter->mMaxFrame = 1;
                        *(void**)(tileBytes + TILE_EMITTER) = 0;
                    } else {
                        f32 x = tile->mPos.x;
                        f32 y = tile->mPos.y;
                        f32 z = tile->mPos.z;
                        emitter->mGlobalTrs.x = x;
                        emitter->mGlobalTrs.y = y;
                        emitter->mGlobalTrs.z = z;
                        *(s32*)(tileBytes + TILE_EMITTER_TIMER) -= 1;
                    }
                }
            } else {
                fn_80230C6C(tile->field_C8);
            }
        } else {
            tile->mVel.z += -0.15f;
            JMathInlineVEC::PSVECAdd(&tile->mPos, &tile->mVel, &tile->mPos);
            if (tile->mPos.z < 0.0f) {
                tile->v07();
            } else if (Actor_HitOverlappingPlayers(tile, 0, tile->field_C8, 6) || fn_801F2B20(tile, 0)) {
                tile->v07();
            }
        }
        Camera_AddFocusPoint(*(void**)((u8*)gGraphicsMgr + 0x24), &tile->mPos);
        break;
    }
}

extern "C" Actor* fn_802B74F4(Actor* p, s16 n) {
    if (p) {
        *(void**)p = lbl_804A87A8;
        if (*(void**)((char*)p + 0x230)) {
            ReleaseEmitter(*(void**)((char*)p + 0x230));
        }
        __dt__5ActorFv(p, 0);
        if (n > 0) operator delete(p);
    }
    return p;
}

extern "C" void fn_802B7568(u8* p) {
    f32 vec[3];
    void* mgr;
    s32 room;
    s32 n;

    *(s32*)(p + 0x238) = (*(u32*)(p + 0x90) >> 22) & 0x1f;
    *(f32*)(p + 0xc) += 8.0f;
    *(f32*)(p + 0x60) = -48.0f;
    *(f32*)(p + 0x64) = -16.0f;
    *(f32*)(p + 0x68) = 48.0f;
    *(f32*)(p + 0x6c) = 40.0f;
    *(s32*)(p + 0x1a4) = 1;
    if (*(s32*)(p + 4) < 8) {
        *(s32*)(p + 0x244) = 1;
    } else {
        *(s32*)(p + 0x244) = 8;
    }
    *(s32*)(p + 0x23c) = 2;
    *(s32*)(p + 0x234) = 0;
    mgr = GetAreaManager();
    *(void**)(p + 0x248) = GetStageTypeName(mgr);
    *(s32*)(p + 0x230) = 0;
    *(s32*)(p + 0x240) = 0;
    if (AreaManager_GetActorFlag(GetAreaManager(), *(void**)(p + 0x16c))) {
        n = *(s32*)(p + 0x244);
        room = *(s32*)(p + 4);
        WaveMgr_SetTileBlock(lbl_8053AC98, Vec3f(*(f32*)(p + 0xc) - 8.0f, *(f32*)(p + 0x10), *(f32*)(p + 0x14)), room, n, 0);
        *(u8*)(p + 0x11c) = 0;
    }
}
#include "JSystem/JAudio/JASFakeMatchFSA.h"
