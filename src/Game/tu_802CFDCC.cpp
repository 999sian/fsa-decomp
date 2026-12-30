#define GAME_ACTOR_USE_SDK_VEC
#include "Game/RegionalOffsets.h"
#include "Game/Actor.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JUtility/TColor.h"

struct FsaResourceManager {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual u32 getResource(u32 fourccType, const char* fileName); // slot 6 (+0x18)
};

struct FsaGameManager {
    u8 _pad00[GAME_UI_ARCHIVE];
    FsaResourceManager* mResMgr; // +0xA4
};

struct FsaRenderManager {
    u8 _pad00[0x20];
    u32 mSobRenderer; // +0x20: 2D SOB sprite renderer instance
    u8 _pad24[0x8];
    u32 mFxMgr;       // +0x2C: LightRenderer_DrawShadow manager
};

// 0x3C-byte 2D SOB draw configuration payload (same layout as tu_802AFA10.cpp)
struct SobDrawParams {
    u8 paletteMap[0x10];
    union {
        s32 raw;
        struct {
            u8 r, g, b, a;
        } rgba;
    } primaryColor;
    s32 envColor;
    void* transformMtx;
    s8 renderFlags[0xB];
    s32 blendMode;
    u8 shadowFlags[3];
    s32 lightId;
    s32 animPhase;
    s32 cullMode;

    SobDrawParams() {
        s32 i;
        primaryColor.raw = -1;
        envColor = -1;
        for (i = 0; (u8)i < 0x10; i += 8) {
            paletteMap[(u8)i] = i;
            paletteMap[(u8)(i + 1)] = i + 1;
            paletteMap[(u8)(i + 2)] = i + 2;
            paletteMap[(u8)(i + 3)] = i + 3;
            paletteMap[(u8)(i + 4)] = i + 4;
            paletteMap[(u8)(i + 5)] = i + 5;
            paletteMap[(u8)(i + 6)] = i + 6;
            paletteMap[(u8)(i + 7)] = i + 7;
        }
        primaryColor.raw = -1;
        envColor = 0;
        transformMtx = 0;
        renderFlags[0] = 0;
        renderFlags[1] = 0;
        renderFlags[2] = 0;
        renderFlags[3] = 1;
        renderFlags[4] = 1;
        renderFlags[5] = 0;
        renderFlags[6] = 0;
        renderFlags[7] = 0;
        renderFlags[8] = 0;
        renderFlags[9] = 0;
        renderFlags[10] = 1;
        blendMode = 3;
        shadowFlags[0] = 1;
        shadowFlags[1] = 0;
        shadowFlags[2] = 0;
        lightId = -1;
        animPhase = 0;
        cullMode = 2;
    }
};

enum {
    FOURCC_SOB = 0x534F4220, // 'SOB ' (Sprite Object Binary resource type)
};

extern FsaGameManager* gGameContext;
extern FsaRenderManager* gGraphicsMgr;
extern "C" const char lbl_8046E040[];
extern "C" s32 lbl_8046DFD0[];

#include "Game/CFActor.h"
extern "C" const f64 lbl_80540E70;
extern "C" const f32 lbl_80540E78;
extern "C" const f32 lbl_80540E80;
extern "C" const f32 sCFSpawnOffsetX;
extern "C" const f32 lbl_80540E84;
extern "C" void Map_DrawSpriteFrame(u32 sobRenderer, Vec* pos, u32 sobResource, s32 spriteId,
                            f32 scaleX, f32 scaleY, SobDrawParams* drawParams);
#include "dolphin/gx/GXStruct.h"
#include "JSystem/JAudio/JASFakeMatchFSA.h"

extern "C" void LightRenderer_DrawShadow(u32 mgr, s32 room, Vec* pos, GXColor color, f32 size);
static inline void drawShadowCF(s32 room, const JGeometry::TVec3f& pos, f32 size, u8 alpha = 0x80) {
    LightRenderer_DrawShadow(gGraphicsMgr->mFxMgr, room, (Vec*)&pos, JUtility::TColor(0, 0, 0, alpha), size);
}
static inline void drawSobCF(Actor* actor, const JGeometry::TVec3f& pos, s32 spriteId, SobDrawParams& drawParams) {
    if ((s32)actor->field_04 < 8) {
        Map_DrawSpriteFrame(gGraphicsMgr->mSobRenderer, (Vec*)&pos,
                    gGameContext->mResMgr->getResource(FOURCC_SOB, lbl_8046E040), spriteId, 1.0f, 1.0f, &drawParams);
    }
}
extern "C" void* GetActorPool();
extern "C" void* ActorPool_GetByHandle(void* mgr, s32 idx);
extern "C" s32 ActorPool_FindFirstOfType(void* a, u32 b);
extern "C" void Actor_Deactivate(Actor* a);
extern "C" void ApproachClamped(void* a, f32 b, f32 c, f32 d);
extern "C" s32 RandomInt(s32 n);
extern "C" u8 fn_802DE764(s32 a, s32 b, s32 c);
extern "C" void Sound_StartBgm(void* a, s32 b, s32 c, s32 d);
extern "C" s32 SpawnParticleEffect(u32 id, void* p, u32 f, u32 a, u32 b, u32 c, u32 d, u32 e, f32 g);
extern "C" s32 Actor_CreateByID(void* mgr, u32 name, u32 id, f32* pos, u32 arg5, s32 arg6, s32 arg7);
extern "C" const f32 lbl_80540E88;
extern "C" const f32 sCFInitialFadeAlpha;
extern "C" const f32 lbl_80540E90;
extern "C" const f32 lbl_80540E94;
extern "C" const f32 lbl_80540E98;
extern void* gSoundMgr;

static const s32 sNextFrame[4] = {1, 2, 1, 0};
static const u32 sSpawnParams[20] = {
    0x00000000, 0x00000002, 0x00010002, 0x00000004, 0x00010004, 0x00000006, 0x00030003,
    0x00030004, 0x00030005, 0x00030006, 0x00040100, 0x00010100, 0x00000003, 0x00010102,
    0x00000102, 0x00000004, 0x00000014, 0x00000103, 0x00000100, 0x00071107,
};
static const s32 sFrameTime[4] = {12, 18, 12, 18};


extern "C" char lbl_804A9328[];
extern "C" void __dt__5ActorFv(Actor*, s32);
extern "C" Actor* fn_802CFDCC(Actor* p, s16 n) {
    if (p != NULL) {
        *(void**)p = lbl_804A9328;
        __dt__5ActorFv(p, 0);
        if (n > 0) {
            operator delete(p);
        }
    }
    return p;
}

#pragma opt_propagation on
// CF spawner draw: when its marker is shown, cross-fades the current animation frame into the next
// one (sNextFrame) by the fade alpha at +0x270 and draws a shadow under it.
extern "C" void CF_Draw(Actor* actor) {
    CFActor* self = (CFActor*)actor;
    if (self->markerVisible == 1) {
        SobDrawParams drawParams;

        drawParams.renderFlags[1] = -1;
        drawParams.primaryColor.rgba.a = 255.0 - self->fadeAlpha;
        drawSobCF(actor, JGeometry::TVec3f(actor->field_0C.x + 8.0f, actor->field_0C.y + 24.0f, actor->field_0C.z),
                  self->markerFrame + 0x175, drawParams);

        drawParams.primaryColor.rgba.a = self->fadeAlpha;
        drawSobCF(actor, JGeometry::TVec3f(actor->field_0C.x + 8.0f, actor->field_0C.y + 24.0f, actor->field_0C.z),
                  sNextFrame[self->markerFrame] + 0x175, drawParams);

        drawShadowCF(actor->field_04, JGeometry::TVec3f(actor->field_0C.x + 8.0f, actor->field_0C.y + 24.0f, actor->field_0C.z), 30.0f);
    }
}
#pragma opt_propagation on
#pragma opt_strength_reduction on
// Spawn actors at intervals, then track their removal before deactivating the spawner.
extern "C" void fn_802D010C(Actor* actor) {
    enum { SPAWNER_WAITING, SPAWNER_SPAWNING, SPAWNER_TRACKING };

    CFActor* spawner = (CFActor*)actor;
    u32 spawnParam;
    s32 spawnedHandle;
    s32 uniqueBombAllowed;
    s32 spawnIndex;

    switch (spawner->state) {
    case SPAWNER_WAITING:
    case SPAWNER_SPAWNING:
        if (spawner->activationCondition == 0 || (u8)spawner->v11()) {
            if (spawner->state == SPAWNER_WAITING) {
                spawner->state = SPAWNER_SPAWNING;
                spawner->frameTimer = 12;
                spawner->markerFrame = 0;
                if (fn_802DE764(0, 3, 10)) {
                    Sound_StartBgm(gSoundMgr, 0x1000021, 0, 0);
                }
            }
            spawner->spawnTimer--;
            if (spawner->spawnTimer == 0) {
                if (fn_802DE764(0, 3, 6)) {
                    if (spawner->spawnCount == 0) {
                        spawner->spawnTypeIndex = 1;
                    } else {
                        spawner->spawnTypeIndex = 0;
                    }
                }
                spawner->spawnTimer = spawner->spawnInterval;
                if (spawner->spawnCount < spawner->spawnLimit) {
                    s32 spawnType = spawner->spawnTypes[spawner->spawnTypeIndex];
                    switch (spawnType) {
                    case 0:
                        spawner->spawnedHandles[spawner->spawnCount] = Actor_CreateByID(GetActorPool(), 'HINO', spawner->field_04, &spawner->spawnPos.x, 0, -1, -1);
                        break;
                    case 1:
                    case 2:
                    case 3:
                    case 4:
                    case 5:
                    case 10:
                    case 11:
                    case 13:
                    case 14:
                    case 18:
                        spawnParam = sSpawnParams[spawnType];
                        spawner->spawnedHandles[spawner->spawnCount] = Actor_CreateByID(GetActorPool(), 'SLR1', spawner->field_04, &spawner->spawnPos.x, spawnParam, -1, -1);
                        break;
                    case 6:
                    case 7:
                    case 8:
                    case 9:
                        spawnParam = sSpawnParams[spawnType];
                        spawner->spawnedHandles[spawner->spawnCount] = Actor_CreateByID(GetActorPool(), 'RUPY', spawner->field_04, &spawner->spawnPos.x, spawnParam, -1, -1);
                        break;
                    case 12:
                    case 15:
                    case 17:
                        spawnParam = sSpawnParams[spawnType];
                        spawner->spawnedHandles[spawner->spawnCount] = Actor_CreateByID(GetActorPool(), 'BMTY', spawner->field_04, &spawner->spawnPos.x, spawnParam, -1, -1);
                        break;
                    case 19:
                        spawnParam = sSpawnParams[spawnType];
                        spawner->spawnedHandles[spawner->spawnCount] = Actor_CreateByID(GetActorPool(), 'HNRY', spawner->field_04, &spawner->spawnPos.x, spawnParam, -1, -1);
                        break;
                    case 16:
                        if (ActorPool_FindFirstOfType(GetActorPool(), 'BMTY') < 0) {
                            spawner->spawnedHandles[spawner->spawnCount] = Actor_CreateByID(GetActorPool(), 'BMTY', spawner->field_04, &spawner->spawnPos.x, 0x14, -1, -1);
                        }
                        break;
                    }
                    spawner->spawnCount++;
                    if (spawner->spawnCount >= spawner->spawnLimit) {
                        spawner->state = SPAWNER_TRACKING;
                    }
                } else {
                    spawner->state = SPAWNER_TRACKING;
                }
            } else if (spawner->spawnTimer == 29) {
                uniqueBombAllowed = -1;
                s32 roll = RandomInt(100);
                if (roll < 10) {
                    spawner->spawnTypeIndex = 2;
                } else if (roll < 40) {
                    spawner->spawnTypeIndex = 1;
                } else {
                    spawner->spawnTypeIndex = 0;
                }
                if (spawner->spawnTypes[spawner->spawnTypeIndex] == 16) {
                    if (ActorPool_FindFirstOfType(GetActorPool(), 'BMTY') < 0) {
                        uniqueBombAllowed = 1;
                    }
                }
                s32 spawnType = spawner->spawnTypes[spawner->spawnTypeIndex];
                if (!(spawnType == 10 || (u32)(spawnType - 11) <= 4 || spawnType == 17 || spawnType == 19 || spawnType == 16) || uniqueBombAllowed >= 0) {
                    SpawnParticleEffect(spawner->field_04, &JGeometry::TVec3f(spawner->spawnPos.x, spawner->spawnPos.y - 2.0f, spawner->spawnPos.z), 0x1d3, 0, 0, 0, 0, 1, 1.0f);
                    SpawnParticleEffect(spawner->field_04, &JGeometry::TVec3f(spawner->spawnPos.x, spawner->spawnPos.y - 2.0f, spawner->spawnPos.z), 0x1d4, 0, -1, 0, 0, 1, 1.0f);
                    SpawnParticleEffect(spawner->field_04, &JGeometry::TVec3f(spawner->spawnPos.x, spawner->spawnPos.y - 2.0f, spawner->spawnPos.z), 0x1d5, 0, 0, 0, 0, 1, 1.0f);
                }
            }
        } else if (spawner->state == SPAWNER_SPAWNING) {
            spawner->state = SPAWNER_WAITING;
            spawner->markerFrame = 3;
        }
        if (spawner->state == SPAWNER_SPAWNING) {
            if (spawner->frameTimer == 0) {
                spawner->frameTimer = sFrameTime[spawner->markerFrame];
                spawner->markerFrame = sNextFrame[spawner->markerFrame];
                spawner->fadeAlpha = 0.0f;
            } else {
                spawner->frameTimer--;
            }
        }
        ApproachClamped(&spawner->fadeAlpha, 255.0f, 0.9f, 20.0f);
        break;
    case SPAWNER_TRACKING:
        for (spawnIndex = 0; spawnIndex < spawner->spawnLimit + 1; spawnIndex++) {
            spawnedHandle = spawner->spawnedHandles[spawnIndex];
            if (spawnedHandle >= 0) {
                if (ActorPool_GetByHandle(GetActorPool(), spawnedHandle) == 0) {
                    spawner->spawnedHandles[spawnIndex] = -1;
                    spawner->removedCount++;
                }
            }
        }
        if (spawner->removedCount >= spawner->spawnLimit - 1) {
            Actor_Deactivate(spawner);
        }
        break;
    }
}
extern "C" const f32 sCFSpawnOffsetX;
extern "C" const f32 sCFInitialFadeAlpha;
extern "C" const f32 sCFBoundsMin;
extern "C" const f32 sCFBoundsMax;
extern "C" const f32 sCFSpawnOffsetY;
// Decode the spawn settings and hide the marker if any slot requires it.
extern "C" void CF_Init(Actor* actor) {
    CFActor* spawner = (CFActor*)actor;

    for (int index = 0; index < CF_MAX_SPAWNS; index++) {
        spawner->spawnedHandles[index] = -1;
    }
    actor->field_60 = sCFBoundsMin;
    actor->field_64 = sCFBoundsMin;
    actor->field_68 = sCFBoundsMax;
    actor->field_6C = sCFBoundsMax;
    spawner->spawnTypes[0] = (actor->field_90 >> 22) & 0x1f;
    spawner->spawnTypes[1] = (actor->field_90 >> 17) & 0x1f;
    spawner->spawnTypes[2] = (actor->field_90 >> 12) & 0x1f;
    spawner->spawnInterval = ((actor->field_90 >> 7) & 0x1f) * CF_INTERVAL_UNIT;
    if (spawner->spawnInterval == 0) {
        spawner->spawnInterval = CF_DEFAULT_INTERVAL;
    }
    spawner->spawnTimer = 1;
    spawner->spawnLimit = actor->field_90 & 0x7f;
    if (spawner->spawnLimit == 0) {
        spawner->spawnLimit = CF_MAX_SPAWNS;
    }
    spawner->spawnCount = 0;
    spawner->activationCondition = actor->field_90 >> 27;
    spawner->state = 0;
    spawner->markerFrame = 3;
    spawner->frameTimer = 0;
    spawner->removedCount = 0;
    spawner->markerVisible = 1;
    for (int slot = 0; slot < CF_SPAWN_SLOTS; slot++) {
        s32 spawnType = spawner->spawnTypes[slot];
        if (spawnType == 10 || spawnType == 0x11 || spawnType == 0x13 || (u32)(spawnType - 0xb) <= 2 || spawnType == 0xf || spawnType == 0xe) {
            spawner->markerVisible = 0;
        }
    }
    spawner->fadeAlpha = sCFInitialFadeAlpha;
    spawner->spawnTypeIndex = 0;
    spawner->spawnPos.x = sCFSpawnOffsetX + actor->field_0C.x;
    spawner->spawnPos.y = sCFSpawnOffsetY + actor->field_0C.y;
    spawner->spawnPos.z = actor->field_0C.z;
}



