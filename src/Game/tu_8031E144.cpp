#define GAME_ACTOR_USE_SDK_VEC
#include "Game/RegionalOffsets.h"
#include "Game/Actor.h"
#include "Game/TerrainSpriteActor.h"
#include "JSystem/JGeometry/Vec.h"
#include "Game/ItemBase.h"
#include "JSystem/JGeometry/Box.h"

// Instantiate the box setters here so MWCC emits initialization before the destructor.
template struct JGeometry::TBox2<f32>;

extern "C" char lbl_804AB1F0[];
extern "C" void __dt__5ActorFv(Actor*, s32);
extern "C" void ReleaseEmitter(void*);
extern "C" const f32 lbl_80541A20;
extern "C" const f32 lbl_80541A24;
extern "C" const f32 lbl_80541A38;
extern "C" f32 lbl_80541A3C;
extern "C" f32 lbl_80541A40;
extern "C" f32 lbl_80541A44;
extern "C" f32 lbl_80541A48;
extern "C" f32 lbl_80541A4C;
extern "C" f32 lbl_80541A50;
extern "C" void* gGameContext;
extern "C" s32 SpawnParticleEffect(void* p, void* q, f32 f, s32 a, s32 b, s32 c, s32 d, s32 e, s32 g);
extern "C" void Actor_PlaySound(Actor* p, s32 a, s32 b);
extern "C" s32 getMapCellType(s32 a);
extern "C" char lbl_80471718[];
extern "C" char lbl_8047172C[];
extern "C" char* gGraphicsMgr;
extern "C" double sin(double);
extern "C" double cos(double);
extern "C" void PSMTXIdentity(f32 m[3][4]);
extern "C" void Actor_DrawSprite(void* actor, const char* file, s32 idx, DrawRec* rec, s32 p5, f32 a, f32 b);
extern "C" void Actor_DrawShadow(s32 idx, void* pos, DrawRec* rec, u32 mask, const char* name, s32 id, s32 p7);
extern "C" void Map_DrawSpriteFrame(void* mgr, void* pos, void* res, s32 id, f32 sx, f32 sy, DrawRec* prm);
extern "C" void Actor_SyncSpriteToGba(void* a, s32 room, void* pos, s32 id, s32 a5, s32 a6, s32 a7, s32 a8, s32 a9, s32 a10);
struct FsaResourceManager {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void* getResource(u32 fourccType, const char* fileName);
};

static inline f32 tu31ESin(f32 x) { return sin(x); }
static inline f32 tu31ECos(f32 x) { return cos(x); }
static inline void tu31ERotMtx(f32 m[3][4], f32 ax, f32& ay, f32 az, f32& s) {
    f32 cx;
    f32 sx = tu31ESin(ax);
    f32 sy = tu31ESin(ay);
    f32 sz = tu31ESin(az);
    cx = tu31ECos(ax);
    f32 cy = tu31ECos(ay);
    f32 cz = tu31ECos(az);
    f32 cc = cx * cz;
    f32 ss = sx * sy;
    f32 cs = cx * sz;
    m[0][0] = s * (cy * cz);
    m[1][0] = s * (cy * sz);
    m[2][0] = s * -sy;
    m[0][1] = s * (ss * cz - cs);
    m[1][1] = s * (ss * sz + cc);
    m[2][1] = s * (sx * cy);
    m[0][2] = s * (cc * sy + sx * sz);
    m[1][2] = s * (cs * sy - sx * cz);
    m[2][2] = s * (cx * cy);
}

// Draw the room sprite and shadow, or the shrinking sprite for terrain-triggered removal.
extern "C" void fn_8031E144(Actor* actor) {
    TerrainSpriteActor* sprite = (TerrainSpriteActor*)actor;
    DrawRec draw;
    const char* spriteFile = lbl_80471718;
    s32 spriteFrame = TERRAIN_SPRITE_DEFAULT_FRAME;
    if (sprite->mSpriteVariant == TERRAIN_SPRITE_ANIMATED) {
        spriteFile = lbl_8047172C;
        spriteFrame = sprite->mFrameOffset + TERRAIN_SPRITE_ANIMATED_FIRST_FRAME;
    }
    draw.b2d = 1;
    draw.b1d = -1;
    s32 state = sprite->mState;
    if (state == TERRAIN_SPRITE_SHRINK || state == TERRAIN_SPRITE_SHRINK_WITH_EFFECT) {
        f32 shrinkMatrix[3][4];
        f32 shrinkScale = sprite->mShrinkScale * sprite->mBaseScale;
        PSMTXIdentity(shrinkMatrix);
        f32 shrinkYaw = sprite->mYaw;
        tu31ERotMtx(shrinkMatrix, lbl_80541A20, shrinkYaw, lbl_80541A20, shrinkScale);
        draw.w18 = shrinkMatrix;
        if ((s32)actor->mRoom < 8) {
            void* resourceManager = *(void**)((char*)gGameContext + GAME_UI_ARCHIVE);
            void* spriteResource = ((FsaResourceManager*)resourceManager)->getResource('SOB ', spriteFile);
            Map_DrawSpriteFrame(*(void**)(gGraphicsMgr + 0x20), &actor->mPos, spriteResource, spriteFrame, lbl_80541A24, lbl_80541A24, &draw);
        }
        return;
    }
    draw.b1d = 0;
    f32 spriteMatrix[3][4];
    PSMTXIdentity(spriteMatrix);
    f32 yaw = sprite->mYaw;
    f32 spriteScale = sprite->mBaseScale;
    tu31ERotMtx(spriteMatrix, lbl_80541A20, yaw, lbl_80541A20, spriteScale);
    draw.w18 = spriteMatrix;
    if (actor->mPos.z != lbl_80541A20) {
        draw.b1c = 1;
    }
    s32 spawnVariant = sprite->mSpawnVariant;
    if (spawnVariant == TERRAIN_SPRITE_SMALL_VARIANT_A || spawnVariant == TERRAIN_SPRITE_SMALL_VARIANT_B) {
        Actor_DrawSprite(actor, spriteFile, spriteFrame, &draw, -1, lbl_80541A24, lbl_80541A24);
        JGeometry::TVec3<f32> worldPosition = *(JGeometry::TVec3<f32>*)&actor->mPos;
        actor->mPos.y = actor->mPos.y - lbl_80541A24;
        if (actor->field_138 == 0) {
            Actor_DrawShadow((s32)actor->mRoom, &actor->mPos, &draw, 7, spriteFile, spriteFrame, 0);
        }
        *(JGeometry::TVec3<f32>*)&actor->mPos = worldPosition;
    } else {
        Actor_DrawSprite(actor, spriteFile, spriteFrame, &draw, 7, lbl_80541A24, lbl_80541A24);
    }
    Actor_SyncSpriteToGba(*(void**)&actor->field_198, (s32)actor->mRoom, &actor->mPos, spriteFrame, 0, 2, -1, 0, 0, 0);
}

extern "C" const f32 lbl_80541A28;
extern "C" const f32 lbl_80541A2C;
extern "C" const f32 lbl_80541A30;
extern "C" const f32 lbl_80541A34;
extern "C" char lbl_80471708[];
extern "C" void Players_RegisterArea(void* box, s32 room, void* handle);
extern "C" void fn_8020D8C0(void* a, void* box, s32 room, void* handle);
extern "C" void* fn_8020D58C();
extern "C" s32 fn_8023AB94(void* box, s32 room, void* pos);
extern "C" s32 fn_801F26CC(Actor* a, const char* name);
extern "C" void* GetActorPool();
extern "C" s32 Actor_CreateByID(void* mgr, u32 name, u32 id, f32* pos, u32 arg5, s32 arg6, s32 arg7);
extern "C" s32 Actor_Spawn(void* mgr, u32 tag, u32 id, f32* pos, s32 n);
extern "C" void* ActorPool_GetByHandle(void* mgr, s32 idx);
extern "C" void* GetAreaManager();
extern "C" void setRoomSwitch(void* mgr, u32 kind, u32 a, u32 b);
extern "C" void fn_8031E640(Actor* actor) {
    // Handle terrain sprite hits, timed rupee drops, shrink effects, and animation.
    char* actorBytes = (char*)actor;
    TerrainSpriteActor* sprite = (TerrainSpriteActor*)actor;
    // Template constructors would defer this update past the other actor methods.
    struct Point { f32 x, y; };
    struct Bounds { Point min, max; };
    Point probePosition;
    Bounds worldBounds;
    worldBounds.min.x = actor->mHitBoxMinX;
    worldBounds.min.y = actor->mHitBoxMinY;
    worldBounds.max.x = actor->mHitBoxMaxX;
    worldBounds.max.y = actor->mHitBoxMaxY;
    f32 x = actor->mPos.x;
    f32 y = actor->mPos.y;
    probePosition.x = x;
    probePosition.y = y;
    worldBounds.min.x += probePosition.x;
    worldBounds.min.y += probePosition.y;
    worldBounds.max.x += probePosition.x;
    worldBounds.max.y += probePosition.y;
    switch (sprite->mState) {
    case TERRAIN_SPRITE_IDLE: {
        Players_RegisterArea(&worldBounds, *(s32*)(actorBytes + 4), *(void**)(actorBytes + 0x198));
        void* actorHandle = *(void**)(actorBytes + 0x198);
        s32 room = *(s32*)(actorBytes + 4);
        u8* hitRectManager = (u8*)fn_8020D58C();
        fn_8020D8C0(hitRectManager + hitRectManager[0] * 0x784 + 4, &worldBounds, room, actorHandle);
        if (fn_8023AB94(&worldBounds, *(s32*)(actorBytes + 4), &probePosition) >= 0 || fn_801F26CC(actor, lbl_80471708) >= 0) {
            if (sprite->mSpriteVariant == 0) {
                Actor_PlaySound(actor, 0x30005, 0);
                Actor_CreateByID(GetActorPool(), 'BLZE', *(u32*)(actorBytes + 4), (f32*)(actorBytes + 0xc), 0, -1, -1);
            } else {
                SpawnParticleEffect(*(void**)(actorBytes + 4), actorBytes + 0xc, lbl_80541A28 * sprite->mBaseScale, 0x28d, 0, 0, 0, 0, 1);
                SpawnParticleEffect(*(void**)(actorBytes + 4), actorBytes + 0xc, lbl_80541A28 * sprite->mBaseScale, 0x28e, 0, 0, 0, 0, 1);
                Actor_PlaySound(actor, 0x30061, 0);
            }
            sprite->mState = TERRAIN_SPRITE_BREAK_DELAY;
            sprite->mBreakTimer = 0x28;
        }
        break;
    }
    case TERRAIN_SPRITE_BREAK_DELAY: {
        Players_RegisterArea(&worldBounds, *(s32*)(actorBytes + 4), *(void**)(actorBytes + 0x198));
        sprite->mBreakTimer = sprite->mBreakTimer - 1;
        if (sprite->mBreakTimer <= 0) {
            s32 spawnVariant = sprite->mSpawnVariant;
            s32 rupeeVariant;
            if (spawnVariant == 4 || spawnVariant == 5) {
                rupeeVariant = spawnVariant - 4;
            } else {
                rupeeVariant = spawnVariant + 4;
            }
            s32 rupeeHandle = Actor_Spawn(GetActorPool(), 'RUPY', *(u32*)(actorBytes + 4), (f32*)(actorBytes + 0xc), rupeeVariant);
            s32 breakFlag = sprite->mBreakFlag;
            if (breakFlag > 0) {
                setRoomSwitch(GetAreaManager(), breakFlag, 1, 0xff);
            }
            if (rupeeHandle >= 0) {
                Actor* rupee = (Actor*)ActorPool_GetByHandle(GetActorPool(), rupeeHandle);
                if (rupee != 0) {
                    JGeometry::TVec3<f32> velocity;
                    velocity.x = lbl_80541A20;
                    velocity.y = lbl_80541A20;
                    velocity.z = lbl_80541A2C;
                    *(JGeometry::TVec3<f32>*)&rupee->mVel = velocity;
                }
            }
            SpawnParticleEffect(*(void**)(actorBytes + 4), actorBytes + 0xc, lbl_80541A30, 0x19d, 0, 0, 0, 0, 1);
            actor->detach();
        }
        break;
    }
    case TERRAIN_SPRITE_SHRINK_WITH_EFFECT:
        if (sprite->mState == TERRAIN_SPRITE_SHRINK_WITH_EFFECT) {
            Actor* attachedEffect = sprite->mAttachedEffect;
            if (attachedEffect != 0) {
                *(u32*)((char*)attachedEffect + 0xf4) |= 1;
                *(s32*)((char*)attachedEffect + 0x24) = 1;
                sprite->mAttachedEffect = NULL;
            }
        }
    case TERRAIN_SPRITE_SHRINK:
        sprite->mYaw += lbl_80541A30;
        sprite->mShrinkScale -= lbl_80541A34;
        if (sprite->mShrinkScale < lbl_80541A30) {
            actor->detach();
        }
        break;
    }
    if (sprite->mSpriteVariant == TERRAIN_SPRITE_ANIMATED) {
        sprite->mFrameTimer = sprite->mFrameTimer - 1;
        if (sprite->mFrameTimer <= 0) {
            sprite->mFrameOffset = sprite->mFrameOffset + 1;
            sprite->mFrameOffset = sprite->mFrameOffset & 3;
            if (sprite->mFrameOffset == 0) {
                u32* seed = (u32*)((u8*)gGameContext + GAME_RNG_SEED);
                *seed = *seed * 0x19660du + 0x3c6ef35fu;
                u32 bits = (*seed >> 9) | 0x3f800000u;
                sprite->mFrameTimer = (s32)(lbl_80541A38 * (*(f32*)&bits - lbl_80541A24)) + 0x3c;
            } else {
                sprite->mFrameTimer = 2;
            }
        }
    }
}

extern "C" BOOL fn_8031EA3C(Actor* p, s32 param_2, s32 param_3) {
    s32 status = (u16)getMapCellType(param_3);
    if (status == 0xc || status == 3 || status == 0xe) {
        p->field_3C.x = p->field_3C.y = p->field_3C.z = lbl_80541A20;
        *(s32*)((char*)p + 0x230) = 2;
        return FALSE;
    } else if (status == 0xd) {
        p->field_3C.x = p->field_3C.y = p->field_3C.z = lbl_80541A20;
        if (*(u32*)((char*)p + 0x268) == 0) {
            *(s32*)((char*)p + 0x268) = SpawnParticleEffect(*(void**)((char*)p + 4), (char*)p + 0xc, lbl_80541A24, 0x3d0, 0, 0, 0, 0, 1);
            Actor_PlaySound(p, 0x30022, 0);
        }
        *(s32*)((char*)p + 0x230) = 3;
        return FALSE;
    }
    return status != 0;
}

extern "C" void fn_8031EB28(Actor* p) {
    char* c = (char*)p;
    f32 one = lbl_80541A24;
    *(u32*)(c + 0x258) = p->field_90 & 0xf;
    *(u32*)(c + 0x248) = (p->field_90 >> 16) & 0xf;
    *(u32*)(c + 0x268) = 0;
    *(u32*)(c + 0x260) = (p->field_90 >> 22) & 0x1f;
    *(u32*)(c + 0xb0) = 0x2300;
    *(u32*)(c + 0x230) = 0;
    *(u16*)(c + 0x264) = 0;
    *(u32*)(c + 0x108) = 10000;
    *(u32*)(c + 0x244) = 0;
    *(s32*)(c + 0x254) = -1;
    *(u32*)(c + 0x98) = 0;
    *(f32*)(c + 0x238) = one;
    *(f32*)(c + 0x23c) = lbl_80541A20;
    *(u32*)(c + 0x25c) = 0;

    u32* seed = (u32*)((u8*)gGameContext + GAME_RNG_SEED);
    *seed = *seed * 0x19660du + 0x3c6ef35fu;
    u32 bits = (*seed >> 9) | 0x3f800000u;
    *(s32*)(c + 0x24c) = (s32)(lbl_80541A38 * (*(f32*)&bits - one)) + 0x3c;
    *(u32*)(c + 0x250) = 0;

    s32 mode = *(s32*)(c + 0x258);
    if (mode == 4 || mode == 5) {
        *(f32*)(c + 0x240) = lbl_80541A3C;
    } else {
        *(f32*)(c + 0x240) = one;
    }

    if ((u8)p->v11()) {
        p->detach();
    } else {
        f32 x;
        f32 b;
        f32 a;
        f32 y;
        *(f32*)(c + 0x234) = lbl_80541A40;
        a = lbl_80541A44;
        p->field_3C.x = lbl_80541A20;
        b = lbl_80541A48;
        p->field_3C.y = lbl_80541A20;
        x = lbl_80541A4C;
        p->field_3C.z = lbl_80541A20;
        y = lbl_80541A50;
        ((JGeometry::TBox2<f32>*)(c + 0x80))->set(a, a, b, b);
        ((JGeometry::TBox2<f32>*)(c + 0x60))->set(x, x, y, y);
        if (((u8*)gGameContext)[0x7f] == 0) {
            p->detach();
        }
    }
}

extern "C" Actor* fn_8031ECBC(Actor* p, s16 n) {
    if (p) {
        *(void**)p = lbl_804AB1F0;
        ReleaseEmitter(*(void**)((char*)p + 0x268));
        __dt__5ActorFv(p, 0);
        if (n > 0) operator delete(p);
    }
    return p;
}

#include "JSystem/JAudio/JASFakeMatchFSA.h"

