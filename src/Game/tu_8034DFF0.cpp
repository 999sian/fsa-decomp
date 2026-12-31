#define GAME_ACTOR_USE_SDK_VEC
#include "Game/RegionalOffsets.h"
#include "Game/Actor.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JAudio/JASFakeMatchFSA.h"
extern const f32 lbl_805425CC;
extern const f32 lbl_805425D0;
extern const f32 lbl_805425D4;
extern const f32 lbl_805425C0;
extern const f32 sYnswSearchOrigin;
extern const f32 sYnswSearchSpacing;
extern const f32 sYnswTargetOrigin;
extern const f32 sYnswTargetSpacing;
extern const f32 sYnswSearchRadius;
extern const f32 sYnswFrameHeight[];
extern "C" f32 PSVECDistance(const Vec* a, const Vec* b);
extern "C" Vec* GetPlayerPosition(s32 idx);
extern "C" u8 Player_IsEnabled(s32 idx);
extern "C" u8 Player_IsBeingCarried(s32 idx);
extern "C" u8 Player_CheckAreaByIndex(s32 idx, f32* rect, s32 room, f32 f, s32 zero);
extern "C" s32 Game_CountActivePlayers(void* mgr);
extern "C" s32 GetPlayerFormation(s32 idx);
extern "C" void Actor_PlaySound(Actor* self, s32 soundId, s32 flag);
extern "C" u8 Players_TryHoldAll(void);
extern "C" void SetPlayerPoseAtPosition(s32 idx, Vec* v, s32 a, s32 b, s32 c, s32 d, s32 e);
extern "C" void fn_8022FFC4(s32 idx, Vec* v);
extern "C" void PlayPlayerSoundByIndex(s32 idx, s32 id);
extern "C" void Actor_PlayJingle(Actor* self, s32 id);
extern "C" u8 Players_SetAllHoldMode(s32 idx);
extern "C" s32 lbl_804721D4[];
extern "C" const f32 lbl_805425C4;
extern "C" const f32 lbl_805425C8;
extern "C" const f32 lbl_805425CC;

enum YnswConstants {
    FOURCC_SOB           = 0x534F4220, // 'SOB ' (Sprite Object Binary resource type)
    MAX_TV_LAYER_ID      = 8,          // Layers 0..7 render on TV; 8..15 are GBA sub-screens
    YNSW_SPRITE_BASE_ID  = 0x0D,       // Base sprite index in "enemy_both_sob.bin" (+ mAnimFrame)
    YNSW_Z_SORT_PRIORITY = -3,         // Sub-layer Z-bias so ground switch draws beneath actors
};

struct FsaResourceManager {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual u32 getResource(u32 fourccType, char* fileName); // slot 6 (+0x18)
};

struct FsaGameManager {
    u8 _pad00[GAME_UI_ARCHIVE];
    FsaResourceManager* mResMgr; // +0xA4
};

struct FsaRenderManager {
    u8 _pad00[0x20];
    u32 mSobRenderer; // +0x20: 2D SOB sprite renderer instance
};

struct SobDrawParams {
    /* 0x00 (r1+0x08) */ u8 paletteMap[0x10];
    /* 0x10 (r1+0x18) */ s32 primaryColor;
    /* 0x14 (r1+0x1C) */ s32 envColor;
    /* 0x18 (r1+0x20) */ s32 transformMtx;
    /* 0x1C (r1+0x24) */ s8 renderFlags[0xB];
    /* 0x28 (r1+0x30) */ s32 blendMode;
    /* 0x2C (r1+0x34) */ u8 shadowFlags[3];
    /* 0x30 (r1+0x38) */ s32 lightId;
    /* 0x34 (r1+0x3C) */ s32 animPhase;
    /* 0x38 (r1+0x40) */ s32 cullMode;

    SobDrawParams() {
        s32 i;
        primaryColor = -1;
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
        primaryColor = -1;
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

struct YnswVirt {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual u8 v11();
          virtual void v12(u8 a, s32 b); virtual u8 v13();
};

// Same as YnswVirt without v10/v11: v12 lands at vtable +0x30 (the implicit slots take 0x00-0x04).
struct YnswVirtShort {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09();
          virtual void v12(u8 a, s32 b); virtual u8 v13();
};

// YNSW ('YNSW') - Floor/Step Switch Actor.
// Total size: 0x284 bytes (derives from Actor, base size 0x230).
struct YnswActor : public Actor {
    /* 0x230 */ s32 mState;          // 0 = unpressed, 4 = pressed/latched
    /* 0x234 */ s32 mSwitchType;     // Unpacked from spawnParam & 0xF (1 = persistent room-flag switch)
    /* 0x238 */ s32 mAnimFrame;      // 0 = up, 2 = depressed (added to YNSW_SPRITE_BASE_ID 0x0D)
    /* 0x23C */ s32 mPrevAnimFrame;
    /* 0x240 */ s32 mTimer;
    /* 0x244 */ s32 mSubTimer;
    /* 0x248 */ s32 mUnused248;
    /* 0x24C */ u8 mPlayerOn[4];     // Per-player current contact flags
    /* 0x250 */ u8 mPlayerWasOn[4];  // Per-player previous-frame contact flags
    /* 0x254 */ Vec mPlayerPos[4];   // Per-player tracked positions (4 x 0x0C bytes)
};

extern FsaGameManager* gGameContext;
extern FsaRenderManager* gGraphicsMgr;
extern char lbl_80472210[]; // "enemy_both_sob.bin"

extern "C" void Map_DrawSpriteFrame(u32 sobRenderer, void* pos, u32 sobResource, s32 spriteId,
                            f32 scaleX, f32 scaleY, void* drawParams);
extern "C" void fn_80307AC8(s32 gbaActorHandle, s32 layerId, void* pos, s32 spriteId,
                            s32 on, s32 modeFlags, s32 targetPlayer);

#define Ynsw_Draw          fn_8034E2F0
#define Ynsw_Init          fn_8034EAB4
#define SobRenderer_Draw   Map_DrawSpriteFrame
#define GbaEffect_Dispatch fn_80307AC8

extern "C" char __vt__4YNSW[];
extern "C" void __dt__5ActorFv(Actor*, s32);

extern "C" Actor* fn_8034DFF0(Actor* p, s16 freeFlag) {
    if (p) {
        *(void**)p = __vt__4YNSW;
        __dt__5ActorFv(p, 0);
        if (freeFlag > 0) operator delete(p);
    }
    return p;
}

// Assign each corner to the nearest unassigned player, then move its target onto the switch.
extern "C" void Ynsw_AssignPlayerTargets(YnswActor* floorSwitch) {
    s32 player;
    u8 assigned[4];
    JGeometry::TVec3f playerPos[4];
    JGeometry::TVec3f searchPoint;
    JGeometry::TVec3f target;
    s32 candidate, column, row, nearest;
    f32 minDistance, searchX, targetX;

    for (player = 0; player < 4; player++) {
        assigned[player] = 0;
        playerPos[player] = *(JGeometry::TVec3f*)GetPlayerPosition(player);
    }

    for (column = 0; column < 2; column++) {
        searchX = sYnswSearchSpacing * (f32)column + sYnswSearchOrigin;
        targetX = sYnswTargetSpacing * (f32)column + sYnswTargetOrigin;
        for (row = 0; row < 2; row++) {
            searchPoint = *(JGeometry::TVec3f*)&floorSwitch->field_0C;
            searchPoint.x += searchX;
            searchPoint.y += sYnswSearchSpacing * (f32)row + sYnswSearchOrigin;
            nearest = -1;
            minDistance = sYnswSearchRadius;
            for (candidate = 0; candidate < 4; candidate++) {
                if (!assigned[candidate]) {
                    f32 distance = PSVECDistance(&searchPoint, &playerPos[candidate]);
                    if (minDistance > distance) {
                        minDistance = distance;
                        nearest = candidate;
                    }
                }
            }

            target = *(JGeometry::TVec3f*)&floorSwitch->field_0C;
            target.x += targetX;
            target.y += (sYnswTargetSpacing * (f32)row + sYnswTargetOrigin) + sYnswFrameHeight[floorSwitch->mAnimFrame];
            JGeometry::TVec3f displacement = target - playerPos[nearest];
            *(JGeometry::TVec3f*)&floorSwitch->mPlayerPos[nearest] = target;
            assigned[nearest] = 1;
        }
    }
}

// Track player contact and run the floor switch's four-player activation sequence.
extern "C" void fn_8034E49C(YnswActor* floorSwitch) {
    f32 contactBounds[4];
    JGeometry::TVec3<f32> initialOffset;
    JGeometry::TVec3<f32> contactOffset;
    JGeometry::TVec3<f32> holdPosition;
    JGeometry::TVec3<f32> pressOffset;
    JGeometry::TVec3<f32> sequencePosition;
    JGeometry::TVec3<f32> clearOffset;
    s32 playerIndex;
    s32 playersOnSwitch = 0;
    u8 advancePressTimer;

    f32 contactYOffset, minX, minY, switchY, maxY, maxX, switchX;
    contactYOffset = lbl_805425C4;
    minY = floorSwitch->field_64;
    switchY = floorSwitch->field_0C.y;
    maxY = floorSwitch->field_6C;
    minY += switchY;
    minX = floorSwitch->field_60;
    maxY += switchY;
    switchX = floorSwitch->field_0C.x;
    maxX = floorSwitch->field_68;
    minX += switchX;
    maxX += switchX;
    minY += contactYOffset;
    maxY += contactYOffset;
    contactBounds[0] = minX;
    contactBounds[1] = minY;
    contactBounds[2] = maxX;
    contactBounds[3] = maxY;

    switch (floorSwitch->mState) {
    case 0:
        for (playerIndex = 0; playerIndex < 4; playerIndex++) {
            floorSwitch->mPlayerWasOn[playerIndex] = floorSwitch->mPlayerOn[playerIndex];
            if (!Player_IsEnabled(playerIndex)) {
                continue;
            }
            if (Player_IsBeingCarried(playerIndex)) {
                continue;
            }
            floorSwitch->mPlayerOn[playerIndex] = Player_CheckAreaByIndex(playerIndex, contactBounds, floorSwitch->field_04, lbl_805425C8, 0);
            if (floorSwitch->mPlayerOn[playerIndex] == 1) {
                playersOnSwitch++;
            }
        }

        advancePressTimer = 0;
        if (Game_CountActivePlayers(gGameContext) != 1) {
            advancePressTimer = 1;
        } else if (GetPlayerFormation(0) == 2) {
            advancePressTimer = 1;
        }

        switch (playersOnSwitch) {
        case 0:
            floorSwitch->mAnimFrame = 0;
            floorSwitch->mSubTimer = 0;
            break;
        case 1:
        case 2:
        case 3:
            if (floorSwitch->mPrevAnimFrame == 0) {
                Actor_PlaySound(floorSwitch, 0x5006E, 0);
            }
            floorSwitch->mAnimFrame = 1;
            floorSwitch->mSubTimer = 0;
            break;
        case 4:
            if (floorSwitch->mTimer != playersOnSwitch) {
                if (floorSwitch->mPrevAnimFrame == 0) {
                    Actor_PlaySound(floorSwitch, 0x5006E, 0);
                }
                floorSwitch->mAnimFrame = 1;
                floorSwitch->mSubTimer = 5;
            } else if (floorSwitch->mSubTimer <= 0 && !((YnswVirtShort*)floorSwitch)->v13()) {
                if (!Players_TryHoldAll()) {
                    break;
                }
                initialOffset.z = lbl_805425CC;
                initialOffset.y = lbl_805425CC;
                initialOffset.x = lbl_805425CC;
                initialOffset.y = sYnswFrameHeight[floorSwitch->mAnimFrame];
                Ynsw_AssignPlayerTargets(floorSwitch);
                for (playerIndex = 0; playerIndex < 4; playerIndex++) {
                    SetPlayerPoseAtPosition(playerIndex, &floorSwitch->mPlayerPos[playerIndex], 0xe8, 0xff, -0x80, -0x80, 1);
                    fn_8022FFC4(playerIndex, &initialOffset);
                }
                floorSwitch->mState = 2;
                floorSwitch->mSubTimer = 0xf;
                break;
            }
            if (advancePressTimer == 1 && floorSwitch->mSubTimer > 0) {
                floorSwitch->mSubTimer--;
            }
            break;
        }

        if (floorSwitch->mSwitchType == 0 && floorSwitch->mTimer == 4 && playersOnSwitch < 4) {
            ((YnswVirtShort*)floorSwitch)->v12(0xff, 0);
        }
        for (playerIndex = 0; playerIndex < 4; playerIndex++) {
            if (!Player_IsEnabled(playerIndex)) {
                continue;
            }
            if (Player_IsBeingCarried(playerIndex)) {
                continue;
            }
            contactOffset.z = lbl_805425CC;
            contactOffset.y = lbl_805425CC;
            contactOffset.x = lbl_805425CC;
            if (floorSwitch->mPlayerOn[playerIndex] == 1) {
                contactOffset.y = sYnswFrameHeight[floorSwitch->mAnimFrame];
            }
            if (sYnswFrameHeight[floorSwitch->mAnimFrame] != lbl_805425CC || floorSwitch->mPlayerWasOn[playerIndex] != floorSwitch->mPlayerOn[playerIndex]) {
                fn_8022FFC4(playerIndex, &contactOffset);
            }
        }
        floorSwitch->mTimer = playersOnSwitch;
        break;
    case 2:
        if (floorSwitch->mSubTimer <= 0) {
            for (playerIndex = 0; playerIndex < 4; playerIndex++) {
                holdPosition = *(JGeometry::TVec3<f32>*)GetPlayerPosition(playerIndex);
                SetPlayerPoseAtPosition(playerIndex, &holdPosition, 0xe8, 0xff, -0x80, -0x80, 1);
            }
            Actor_PlaySound(floorSwitch, 0x30009, 0);
            floorSwitch->mAnimFrame = 2;
            floorSwitch->mUnused248 = 0;
            floorSwitch->mSubTimer = 0x1e;
            floorSwitch->mState = 1;
        }
        for (playerIndex = 0; playerIndex < 4; playerIndex++) {
            pressOffset.z = lbl_805425CC;
            pressOffset.y = lbl_805425CC;
            pressOffset.x = lbl_805425CC;
            pressOffset.y = sYnswFrameHeight[floorSwitch->mAnimFrame];
            fn_8022FFC4(playerIndex, &pressOffset);
        }
        floorSwitch->mSubTimer--;
        break;
    case 1:
        floorSwitch->mSubTimer--;
        if (floorSwitch->mSubTimer == 0) {
            if (floorSwitch->mUnused248 < 0xd) {
                floorSwitch->mUnused248++;
            } else {
                Actor_PlayJingle(floorSwitch, 3);
                ((YnswVirtShort*)floorSwitch)->v12(0xff, 1);
                floorSwitch->mSubTimer = 0xf;
                floorSwitch->mState = 3;
                break;
            }
            floorSwitch->mSubTimer = lbl_804721D4[floorSwitch->mUnused248];
            for (playerIndex = 0; playerIndex < 4; playerIndex++) {
                sequencePosition = *(JGeometry::TVec3<f32>*)GetPlayerPosition(playerIndex);
                SetPlayerPoseAtPosition(playerIndex, &sequencePosition, floorSwitch->mUnused248 + 0xdb, 0xff, -0x80, -0x80, 1);
                if (floorSwitch->mUnused248 == 1) {
                    PlayPlayerSoundByIndex(playerIndex, 0x10001);
                }
            }
        }
        break;
    case 3:
        floorSwitch->mSubTimer--;
        if (floorSwitch->mSubTimer < 0 && Players_SetAllHoldMode(0)) {
            floorSwitch->mSubTimer = 0;
            for (int playerIndex = 0; playerIndex < 4; playerIndex++) {
                clearOffset.z = lbl_805425CC;
                clearOffset.y = lbl_805425CC;
                clearOffset.x = lbl_805425CC;
                fn_8022FFC4(playerIndex, &clearOffset);
            }
            if (floorSwitch->mSwitchType == 1) {
                floorSwitch->mState = 4;
            } else {
                floorSwitch->mState = 0;
            }
        }
        break;
    case 4:
        break;
    }

    floorSwitch->mPrevAnimFrame = floorSwitch->mAnimFrame;
}

void __sinit_tu_8034DFF0_cpp(void) {
}

extern "C" void Ynsw_Draw(YnswActor* this_) {
    SobDrawParams drawParams;
    drawParams.renderFlags[1] = YNSW_Z_SORT_PRIORITY;
    drawParams.renderFlags[0] = 0;

    s32 spriteId = this_->mAnimFrame + YNSW_SPRITE_BASE_ID;
    if ((s32)this_->field_04 < MAX_TV_LAYER_ID) {
        u32 sobRes = gGameContext->mResMgr->getResource(FOURCC_SOB, lbl_80472210);
        SobRenderer_Draw(gGraphicsMgr->mSobRenderer, &this_->field_0C, sobRes, spriteId,
                         lbl_805425C0, lbl_805425C0, &drawParams);
    }
    GbaEffect_Dispatch(this_->field_198, this_->field_04, &this_->field_0C,
                       this_->mAnimFrame + YNSW_SPRITE_BASE_ID, 0, 0, -1);
}

extern "C" void Ynsw_Init(YnswActor* this_) {
    this_->field_7C.y = lbl_805425D0;
    this_->field_7C.z = lbl_805425D0;
    this_->field_88 = lbl_805425D4;
    this_->field_8C = lbl_805425D4;
    this_->field_60 = lbl_805425D0;
    this_->field_64 = lbl_805425D0;
    this_->field_68 = lbl_805425D4;
    this_->field_6C = lbl_805425D4;
    this_->mAnimFrame = 0;
    this_->mPrevAnimFrame = this_->mAnimFrame;
    this_->mSubTimer = 0;
    this_->mTimer = 0;
    this_->mSwitchType = this_->field_90 & 0xf;
    this_->mPlayerOn[0] = 0;
    this_->mPlayerWasOn[0] = 0;
    this_->mPlayerPos[0].z = lbl_805425CC;
    this_->mPlayerPos[0].y = lbl_805425CC;
    this_->mPlayerPos[0].x = lbl_805425CC;
    this_->mPlayerOn[1] = 0;
    this_->mPlayerWasOn[1] = 0;
    this_->mPlayerPos[1].z = lbl_805425CC;
    this_->mPlayerPos[1].y = lbl_805425CC;
    this_->mPlayerPos[1].x = lbl_805425CC;
    this_->mPlayerOn[2] = 0;
    this_->mPlayerWasOn[2] = 0;
    this_->mPlayerPos[2].z = lbl_805425CC;
    this_->mPlayerPos[2].y = lbl_805425CC;
    this_->mPlayerPos[2].x = lbl_805425CC;
    this_->mPlayerOn[3] = 0;
    this_->mPlayerWasOn[3] = 0;
    this_->mPlayerPos[3].z = lbl_805425CC;
    this_->mPlayerPos[3].y = lbl_805425CC;
    this_->mPlayerPos[3].x = lbl_805425CC;
    this_->mState = 0;
    if (this_->mSwitchType == 1 && (u8)((YnswVirt*)this_)->v11() == 1) {
        this_->mAnimFrame = 2;
        this_->mState = 4;
    }
}

