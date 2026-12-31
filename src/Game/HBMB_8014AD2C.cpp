#include "Game/RegionalOffsets.h"
#include "types.h"
#include <math.h>
#include "Game/ItemBase.h"
#include "JSystem/JGeometry/Box.h"
#include "JSystem/JMath/JMath.h"

extern "C" f32 lbl_8053D128;
extern "C" f32 lbl_8053D12C;
extern "C" f32 lbl_8053D130;
extern "C" f32 lbl_8053D138;
extern "C" f32 lbl_8053D144;
extern "C" f32 lbl_8053D16C;
extern "C" f32 lbl_8053D170;
extern "C" f32 lbl_8053D174;
extern "C" f32 lbl_8053D19C;
extern "C" f32 lbl_8053D1A0;
extern "C" u8* gGameContext;
extern "C" s32 lbl_8049F760[];
extern "C" char lbl_80465D48[];
extern "C" bool fn_80236B50(s32 idx);
extern "C" s32 GetPlayerDrawSubLayer(s32 v);
extern "C" s32 GetPlayerDrawLayer(s32 v);
extern "C" void Actor_DrawSprite(u8* this_, void* p, s32 idx, DrawRec* rec, s32 mode, f32 x, f32 y);
extern "C" void Actor_SyncSpriteToGba(void* h, s32 room, void* pos, s32 idx, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
extern "C" s32 SpawnParticleEffect(u32 id, void* p, f32 f, u32 a, u32 b, u32 c, u32 d, u32 e, u32 g);
extern "C" void Actor_PlaySound(void* a, s32 b, s32 c);
extern "C" u16 getMapCellType(s32 a, s32 b);
extern "C" u16 getMapTileId(s32 a, s32 b);
extern "C" void* GetAreaManager(void);
extern "C" void AreaManager_ShakeRoom(void* mgr, u32 room, s32 b, f32 x, f32 y);
extern "C" void fn_80134DE4(void* game, s32 a, s32 b);
extern "C" void* GetParticleSystem(void);
extern "C" void forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(void* mgr, void* emitter);
extern "C" u8 fn_8029EDB8(void* mgr, void* pos, s32 a, u32 room, void* out);
extern "C" void fn_8014D868(u8* this_, f32* pos);
extern "C" void* lbl_8053AC98;
extern "C" f32 lbl_8053D134;
extern "C" f32 lbl_8053D17C;
extern "C" f32 lbl_8053D180;
extern "C" f32 lbl_8053D184;
extern "C" f32 lbl_8053D188;
extern "C" f32 lbl_8053D1A4;
extern "C" f64 lbl_8053D1A8;

static inline f64 sqrtStep(f64 tmpd, f32 mag) {
    return tmpd * 0.5 * (3.0 - mag * (tmpd * tmpd));
}
static inline f32 dolsqrtfull(f32 mag) {
    if (mag > 0.0f) {
        f64 tmpd = __frsqrte(mag);
        tmpd = sqrtStep(tmpd, mag);
        tmpd = sqrtStep(tmpd, mag);
        tmpd = sqrtStep(tmpd, mag);
        return mag * tmpd;
    } else if (mag < 0.0) {
        return NAN;
    } else if (fpclassify(mag) == 1) {
        return NAN;
    } else {
        return mag;
    }
}

extern "C" s32 ActorPool_ListOfTypeInRoom(void* mgr, u32 name, u32 id, void* list, s32 max);
extern "C" s32 Actor_CreateByID(void* mgr, u32 name, u32 id, f32* pos, u32 arg5, s32 arg6, s32 arg7);

extern "C" char lbl_8049F784[];
extern "C" void __dt__5ActorFv(void* this_, int flag);
extern "C" void __dl__FPv(void* p);
extern "C" void ReleaseEmitter(void* p);
extern "C" void* GetActorPool(void);
extern "C" void* ActorPool_GetByHandle(void* a, s32 b);
extern "C" void UpdateEmitterPosition(void* a, void* b, s8 c, s32 d, s32 e);
// Whether the map tile at pos stops a moving bomb. A bomb that goes over a ledge keeps its "crossing a ledge"
// flag (+0x264) set until it reaches one of the tiles that clear it, and nothing blocks it meanwhile.
extern "C" BOOL Bomb_IsBlockedByTile(u8* bomb, s32 room, f32* pos) {
    enum { CROSSING_LEDGE = 0x264 };                               // bomb field
    enum { AREA_FLAG_170 = 0x170, AREA_TOGGLE_BLOCK_STATE = 0x171 }; // area manager fields
    enum {
        CELL_LEDGE_FIRST = 0x10, // eight kinds, 0x10-0x17
        CELL_BLOCKS_IF_FLAG_170 = 0x22,
        CELL_BLOCKS_IN_STATE_0 = 0x25,
        CELL_BLOCKS_IN_STATE_1 = 0x26
    };
    int roomIndex = room;
    s32 cellType = ((u16 (*)(f32*, s32))getMapCellType)(pos, roomIndex);
    s32 tileId = ((u16 (*)(f32*, s32))getMapTileId)(pos, roomIndex);

    if ((u32)(cellType - CELL_LEDGE_FIRST) <= 7 || (tileId >= 0x140 && tileId <= 0x15f)) {
        *(s32*)(bomb + CROSSING_LEDGE) = 1;
        return 0;
    }
    if (cellType == 3) {
        *(s32*)(bomb + CROSSING_LEDGE) = 0;
        return 0;
    }
    if (cellType == 0xe) {
        *(s32*)(bomb + CROSSING_LEDGE) = 0;
        return 0;
    }
    if (cellType == 0xd || cellType == 0x3b) {
        *(s32*)(bomb + CROSSING_LEDGE) = 0;
        return 0;
    }
    // None of these cell types ever block a bomb.
    if (cellType != 0x0 && cellType != 0x4 && cellType != 0x5 && cellType != 0x6 && cellType != 0x7 &&
        cellType != 0x2 && cellType != 0x50 && cellType != 0xc && cellType != 0x27 && cellType != 0x28 &&
        cellType != 0x29 && cellType != 0x2a && cellType != 0x2b && cellType != 0x2c && cellType != 0x2d &&
        cellType != 0x2e && cellType != 0x2f && cellType != 0x20 && cellType != 0x39 && cellType != 0x3a &&
        cellType != 0x4c && cellType != 0x4d && cellType != 0x4e && cellType != 0x4f && cellType != 0x24 &&
        cellType != 0x23) {
        if (((u16 (*)(f32*, s32))getMapTileId)(pos, roomIndex) == 0x3a ||
            ((u16 (*)(f32*, s32))getMapTileId)(pos, roomIndex) == 0x3d) {
            *(s32*)(bomb + CROSSING_LEDGE) = 0;
            return 0;
        }
        // Two sets of blocks take turns being solid, depending on the area's state.
        if (cellType == CELL_BLOCKS_IN_STATE_0) {
            if (*(s32*)(bomb + CROSSING_LEDGE) == 0 && ((u8*)GetAreaManager())[AREA_TOGGLE_BLOCK_STATE] == 0) {
                return 1;
            }
            return 0;
        }
        if (cellType == CELL_BLOCKS_IN_STATE_1) {
            if (*(s32*)(bomb + CROSSING_LEDGE) == 0 && ((u8*)GetAreaManager())[AREA_TOGGLE_BLOCK_STATE] == 1) {
                return 1;
            }
            return 0;
        }
        if (*(s32*)(bomb + CROSSING_LEDGE) == 0 &&
            (cellType != CELL_BLOCKS_IF_FLAG_170 || ((u8*)GetAreaManager())[AREA_FLAG_170] == 1)) {
            return 1;
        }
    }
    return 0;
}

// Build the bomb sprite transform and send its frame to the TV and GBA render paths.
extern "C" void fn_8014AFB4(u8* bomb) {
    s32 playerIndex;
    s32 readyPlayerCount;
    s32 useAlternateFrame;
    s32 spriteFrame;
    s32 shadowMode;
    f32 sinXSinY;
    f32 cosZ;
    f32 cosXSinZ, rotation00, rotation10, rotation20, rotation01, rotation11, rotation21, rotation02, rotation12, rotation22;
    f32 cosXCosZ;
    f32 sinX;
    f32 sinY;
    f32 sinZ;
    f32 cosX;
    f32 cosY;
    f32 yaw;
    f32 scale;

    if (*(s32*)(bomb + 0x230) == 9) {
        return;
    }
    DrawRec draw;
    f32 modelMatrix[3][4];
    f32 zero = 0.0f;
    modelMatrix[0][3] = zero;
    modelMatrix[1][3] = zero;
    modelMatrix[2][3] = zero;
    playerIndex = 0;
    readyPlayerCount = 0;
    for (; playerIndex < 4; playerIndex++) {
        if (fn_80236B50(playerIndex)) {
            readyPlayerCount++;
        }
    }
    if (readyPlayerCount == 4 && *(s32*)(bomb + 0x230) == 5) {
        if (*(s32*)(bomb + 0x234) == 0) {
            *(s32*)(bomb + 0x24c) += 1;
            if (*(s32*)(bomb + 0x24c) > 8) {
                *(s32*)(bomb + 0x24c) = 8;
                *(s32*)(bomb + 0x234) = 0;
                return;
            }
            *(s32*)(bomb + 0x234) = lbl_8049F760[*(s32*)(bomb + 0x24c)];
        } else {
            *(s32*)(bomb + 0x234) -= 1;
        }
    }
    if (*(u32*)(bomb + 0x90) == 8 || *(u32*)(bomb + 0x90) == 9) {
        if (*(s32*)(bomb + 0x230) != 5) {
            scale = *(f32*)(bomb + 0x274) * lbl_8053D12C;
            useAlternateFrame = 0;
            spriteFrame = *(s32*)(bomb + 0x24c) + 0x312;
        } else {
            spriteFrame = *(s32*)(bomb + 0x24c) + 0xe8;
            useAlternateFrame = 1;
        }
    } else {
        useAlternateFrame = 0;
        scale = *(f32*)(bomb + 0x274);
        spriteFrame = *(s32*)(bomb + 0x24c) + 0xe8;
    }
    yaw = *(f32*)(bomb + 0x278);
    sinX = sin(zero);
    sinY = sin(yaw);
    sinZ = sin(zero);
    cosX = cos(zero);
    cosY = cos(yaw);
    cosZ = cos(zero);
    draw.w18 = modelMatrix;
    draw.b1d = 1;
    draw.b1c = 1;
    cosXCosZ = cosX * cosZ;
    sinXSinY = sinX * sinY;
    cosXSinZ = cosX * sinZ;
    rotation00 = cosY * cosZ;
    rotation10 = cosY * sinZ;
    rotation20 = -sinY;
    rotation01 = sinXSinY * cosZ - cosXSinZ;
    rotation11 = sinXSinY * sinZ + cosXCosZ;
    rotation21 = sinX * cosY;
    rotation02 = cosXCosZ * sinY + sinX * sinZ;
    rotation12 = cosXSinZ * sinY - sinX * cosZ;
    rotation22 = cosX * cosY;
    modelMatrix[0][0] = scale * rotation00;
    modelMatrix[1][0] = scale * rotation10;
    modelMatrix[2][0] = scale * rotation20;
    modelMatrix[0][1] = scale * rotation01;
    modelMatrix[1][1] = scale * rotation11;
    modelMatrix[2][1] = scale * rotation21;
    modelMatrix[0][2] = scale * rotation02;
    modelMatrix[1][2] = scale * rotation12;
    modelMatrix[2][2] = scale * rotation22;
    if (*(s32*)(bomb + 0x90) == 0xb) {
        Actor_SyncSpriteToGba(*(void**)(bomb + 0x198), *(s32*)(bomb + 0x4), bomb + 0xc, *(s32*)(bomb + 0x24c) + 0x2d5, 0, 2, -1, 1, 0, 0);
        return;
    }
    if (*(s32*)(bomb + 0x230) == 0xa || *(s32*)(bomb + 0x230) == 2) {
        draw.b1d = 0;
        draw.b1c = 0;
    }
    if (*(u8*)(bomb + 0xc4) != 0) {
        draw.b20 = 0;
        draw.b1d = GetPlayerDrawSubLayer(*(s32*)(bomb + 0xc8)) + 1;
        draw.b1c = GetPlayerDrawLayer(*(s32*)(bomb + 0xc8));
    }
    shadowMode = -1;
    if (*(s32*)(bomb + 0x24c) < 2) {
        s32 state = *(s32*)(bomb + 0x230);
        if (state != 0xa && state != 0 && state != 6 && state != 7 && state != 8 && *(u8*)(bomb + 0xc4) == 0) {
            if (*(u32*)(bomb + 0x90) == 8 || *(u32*)(bomb + 0x90) == 9) {
                shadowMode = 7;
            } else {
                shadowMode = 0;
            }
        }
        if (state != 5) {
            Actor_DrawSprite(bomb, lbl_80465D48, spriteFrame, &draw, shadowMode, 1.0f, 1.0f);
        }
    }
    s32 displayKind = 0;
    if (*(u8*)(bomb + 0xc4) != 0 || *(s32*)(bomb + 0x90) == 0xb) {
        displayKind = 1;
    }
    Actor_SyncSpriteToGba(*(void**)(bomb + 0x198), *(s32*)(bomb + 0x4), bomb + 0xc, spriteFrame, useAlternateFrame != 0, 2, -1, displayKind, 0, 0);
}

extern "C" f32* GetPlayerPos(s32 player);
extern "C" s32 GetPlayerRoom(s32 player);
extern "C" u8 Actor_ResolveTerrainCollision(void* this_, void* out, s32 a);
extern "C" void ApproachClamped(f32* p, f32 target, f32 rate, f32 max);
extern "C" void PlayPlayerSoundByIndex(s32 player, s32 code);
extern "C" u8 Player_IsEnabled(s32 player);
extern "C" u8 fn_80239C00(s32 player, void* box, s32 room);
extern "C" u8 TryPlayerPickUpActor(s32 player, void* draw, s32 a, s32 b);
extern "C" void fn_802A381C(void* mgr, void* pos, s32 room, s32 id);
extern "C" void Actor_HitOverlappingPlayers(void* this_, s32 a, s32 b, s32 c);
extern "C" u8 fn_801F2B20(void* this_, s32 a);
extern "C" s32 FindPlayerInBox(void* box, s32 room, f32 range, s32 a);
extern "C" u8 Actor_GetOverlappingPlayerMask(void* this_, s32 a);
extern "C" u8 IsPlayerLinked(s32 player);
extern "C" s32 GetPlayerLinkTargetIndex(s32 player);
extern "C" void Actor_GetHitBoxCenter(void* this_, void* pos);
extern "C" void HitPlayerGroup(s32 player, s32 type, void* pos, s32 a);
extern "C" u8 fn_801F2DB4(void* this_, u32 a, u32 b, void* c);
extern "C" s32 fn_801F2718(void* this_, u32 name);
extern "C" s32 fn_801A4F5C(void* draw, void* box, void* pos);
extern "C" s32 fn_801A4D1C(void* draw, void* box, void* pos);
extern "C" s32 fn_801A6108(void* draw, void* box, void* pos);
extern "C" s32 fn_801A46FC(void* draw, void* box, void* pos);
extern "C" s32 Actor_FindOverlappingPlayer(void* this_, s32 a, s32 b, s32 c, s32 d);
extern "C" u16 Map_GetTerrainAtPosition(f32* pos, s32 room);
extern "C" u8 fn_802DEB58(void);
extern "C" BOOL fn_8014D6DC(u8* this_);

struct HBMBEmitter {
    u8 pad00[0x24];
    s32 mMaxFrame;
    u8 pad28[0xcc];
    u32 mFlags;

    void becomeInvalidEmitter() {
        mFlags |= 1;
        mMaxFrame = 1;
    }
};

struct HBMBRandom {
    u32 seed;

    f32 get_ufloat_1() {
        union {
            f32 f;
            u32 s;
        } out;
        seed = seed * 0x19660d + 0x3c6ef35f;
        out.s = (seed >> 9) | 0x3f800000;
        return out.f - 1.0f;
    }
};

struct HBMBGame {
    u8 pad00[GAME_RNG_SEED];
    HBMBRandom mRandom;

    f32 getRandom() {
        union {
            f32 f;
            u32 s;
        } out;
        mRandom.seed = mRandom.seed * 0x19660d + 0x3c6ef35f;
        out.s = (mRandom.seed >> 9) | 0x3f800000;
        return out.f - 1.0f;
    }
};

static inline u8 HBMB_IsSideView(s32 room) {
    u8* mgr = (u8*)GetAreaManager();
    mgr += 0x10000;
    return mgr[room + 0x31df];
}

extern "C" void fn_8014B49C(u8* this_) {
    struct VObj {
        virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
        virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
        virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
        virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
        virtual void v20(); virtual void v21();
    };
    JGeometry::TBox2f box;
    f32 hitB[3];
    f32 hitA[3];
    JGeometry::TVec2f pos2;
    JGeometry::TVec2f centre;
    s32 hitType;
    s32 landed = 0;
    s32 colB = 0;
    s8 colA = 0;
    s32 i;
    f32 zero = 0.0f;

    box.set(*(JGeometry::TBox2f*)(this_ + 0x60));
    pos2.set(*(f32*)(this_ + 0xc), *(f32*)(this_ + 0x10));
    hitType = *(s32*)(this_ + 0x114);
    box.addPos(pos2);
    centre.set(box.f.x + 0.5f * (box.i.x - box.f.x), box.f.y + 0.5f * (box.i.y - box.f.y));

    if (*(s32*)(this_ + 0x230) != 9) {
        if (this_[0xc4] != 0) {
            *(s32*)(this_ + 0x264) = 0;
            if (*(s32*)(this_ + 0x230) != 5) {
                if (*(u32*)(this_ + 0x294) == 0) {
                    *(s32*)(this_ + 0x294) = SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0xc, *(f32*)(this_ + 0x274), 0x66, 0, 0, 0, 0, 0);
                }
                if (*(u32*)(this_ + 0x298) == 0) {
                    *(s32*)(this_ + 0x298) = SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0xc, *(f32*)(this_ + 0x274), 0x67, 0, 0, 0, 0, 0);
                }
            }
            *(s32*)(this_ + 0x244) = 5;
            *(s32*)(this_ + 0x240) = 5;
            *(s32*)(this_ + 0x25c) = 0;
            f32* src = GetPlayerPos(*(s32*)(this_ + 0xc8));
            *(f32*)(this_ + 0xc) = src[0];
            *(f32*)(this_ + 0x10) = src[1];
            *(f32*)(this_ + 0x14) = src[2];
            if (*(u32*)(this_ + 0x90) == 8) {
                if (HBMB_IsSideView(*(s32*)(this_ + 4))) {
                    *(f32*)(this_ + 0x10) -= 8.0f;
                } else {
                    *(f32*)(this_ + 0x14) += 8.0f;
                }
            }
            *(s32*)(this_ + 4) = GetPlayerRoom(*(s32*)(this_ + 0xc8));
            *(s32*)(this_ + 0x260) = *(s32*)(this_ + 0xc8);
        } else {
            ((JGeometry::TVec3f*)(this_ + 0xc))->add(*(JGeometry::TVec3f*)(this_ + 0x3c));
        }
    }

    switch (*(s32*)(this_ + 0x230)) {
    case 0:
        if (*(u32*)(this_ + 0x294) == 0) {
            *(s32*)(this_ + 0x294) = SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0xc, *(f32*)(this_ + 0x274), 0x66, 0, 0, 0, 0, 0);
        }
        if (*(u32*)(this_ + 0x298) == 0) {
            *(s32*)(this_ + 0x298) = SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0xc, *(f32*)(this_ + 0x274), 0x67, 0, 0, 0, 0, 0);
        }
        if (*(f32*)(this_ + 0x3c) == zero && *(f32*)(this_ + 0x40) == zero && *(f32*)(this_ + 0x44) == zero) {
            break;
        }
        if (HBMB_IsSideView(*(s32*)(this_ + 4))) {
            *(f32*)(this_ + 0x10) = *(f32*)(this_ + 0x10) - *(f32*)(this_ + 0x14);
            *(f32*)(this_ + 0x14) = 0.0f;
            *(f32*)(this_ + 0x44) = 0.0f;
        }
        if (*(s32*)(this_ + 0x240) == 0) {
            *(s32*)(this_ + 0x240) = 5;
        }
        *(s32*)(this_ + 0x25c) = 1;
        *(s32*)(this_ + 0x230) = 1;
    case 1:
        if (this_[0xc4] != 0) {
            colB = (s8)GetPlayerDrawSubLayer(*(s32*)(this_ + 0xc8)) + 1;
            colA = GetPlayerDrawLayer(*(s32*)(this_ + 0xc8));
        }
        UpdateEmitterPosition(*(void**)(this_ + 0x294), this_ + 0xc, colA, colB, 0);
        UpdateEmitterPosition(*(void**)(this_ + 0x298), this_ + 0xc, colA, colB, 0);
        if (*(u32*)(this_ + 0x294) != 0) {
            Actor_PlaySound(this_, 0x3003e, 0);
        }
        if (!HBMB_IsSideView(*(s32*)(this_ + 4))) {
            if (*(s32*)(this_ + 0x90) != 6) {
                *(f32*)(this_ + 0x44) -= 1.0f;
                if (*(s32*)(this_ + 0x90) == 9) {
                    if (*(f32*)(this_ + 0x44) < -10.0f) {
                        *(f32*)(this_ + 0x44) = -10.0f;
                    }
                } else {
                    if (*(f32*)(this_ + 0x44) < -4.0f) {
                        *(f32*)(this_ + 0x44) = -4.0f;
                    }
                }
            } else {
                *(f32*)(this_ + 0x44) -= 0.15f;
                if (*(f32*)(this_ + 0x44) < -4.0f) {
                    *(f32*)(this_ + 0x44) = -4.0f;
                }
            }
            if (*(f32*)(this_ + 0x14) < 0.0f && *(f32*)(this_ + 0x44) < 0.0f) {
                landed = 1;
                if (this_[0xc4] == 0) {
                    if (fn_8014D6DC(this_)) {
                        break;
                    }
                }
            }
        } else {
            *(f32*)(this_ + 0x40) += 0.15f;
            if (*(f32*)(this_ + 0x40) > 10.0f) {
                *(f32*)(this_ + 0x40) = 10.0f;
            }
            JGeometry::TVec3f saved;
            saved.set(*(JGeometry::TVec3f*)(this_ + 0xc));
            *(f32*)(this_ + 0x10) += 8.0f;
            if (Actor_ResolveTerrainCollision(this_, 0, 0)) {
                landed = 1;
                *(f32*)(this_ + 0x44) = 0.0f;
                *(f32*)(this_ + 0x40) = 0.0f;
                *(f32*)(this_ + 0x3c) = 0.0f;
            }
            ((JGeometry::TVec3f*)(this_ + 0xc))->set(saved);
        }
        if (!landed) {
            break;
        }
        *(f32*)(this_ + 0x14) = 0.0f;
        if (*(s32*)(this_ + 0x260) >= 0) {
            PlayPlayerSoundByIndex(*(s32*)(this_ + 0x260), 0x20006);
        } else {
            Actor_PlaySound(this_, 0x30077, 0);
        }
        if (*(s32*)(this_ + 0x238) == 0) {
            *(s32*)(this_ + 0x238) = 300;
            if (*(s32*)(this_ + 0x90) == 6) {
                *(s32*)(this_ + 0x238) = 200;
            } else if (*(s32*)(this_ + 0x90) == 9) {
                *(s32*)(this_ + 0x238) = 420;
            }
        }
        *(s32*)(this_ + 0x254) = 0;
        if (*(u32*)(this_ + 0x90) == 3 && *(s32*)(this_ + 0x250) == 0) {
            *(f32*)(this_ + 0x44) = 5.0f;
            *(f32*)(this_ + 0x3c) = JMath::sincosTable_.sinShort((s16)(65536.0f * ((HBMBGame*)gGameContext)->getRandom()));
            *(f32*)(this_ + 0x40) = JMath::sincosTable_.cosShort((s16)(65536.0f * ((HBMBGame*)gGameContext)->getRandom()));
            *(f32*)(this_ + 0x3c) = 0.0f;
            *(f32*)(this_ + 0x40) = 0.0f;
            *(f32*)(this_ + 0x44) = 0.0f;
            *(s32*)(this_ + 0x250) = 1;
        } else {
            *(s32*)(this_ + 0x240) = 5;
            *(s32*)(this_ + 0x25c) = 1;
            *(s32*)(this_ + 0x230) = 3;
        }
        break;
    case 10:
        if (*(s32*)(this_ + 0x258) == 0 && *(f32*)(this_ + 0x274) < 0.98f) {
            ApproachClamped((f32*)(this_ + 0x274), 1.0f, 0.4f, 0.4f);
            break;
        }
        if (*(s32*)(this_ + 0x258) == 0) {
            *(s32*)(this_ + 0x258) = 1;
            *(f32*)(this_ + 0x274) = 0.0f;
        }
        *(s32*)(this_ + 0x25c) = 2;
        *(s32*)(this_ + 0x238) = 300;
    case 2:
        if (this_[0xc4] != 0) {
            colB = (s8)GetPlayerDrawSubLayer(*(s32*)(this_ + 0xc8)) + 1;
            colA = GetPlayerDrawLayer(*(s32*)(this_ + 0xc8));
        }
        UpdateEmitterPosition(*(void**)(this_ + 0x294), this_ + 0xc, colA, colB, 0);
        UpdateEmitterPosition(*(void**)(this_ + 0x298), this_ + 0xc, colA, colB, 0);
        if (*(u32*)(this_ + 0x294) != 0) {
            Actor_PlaySound(this_, 0x3003e, 0);
        }
        if (!HBMB_IsSideView(*(s32*)(this_ + 4))) {
            if (*(s32*)(this_ + 0x26c) == 0) {
                *(f32*)(this_ + 0x44) = 0.0f;
                *(f32*)(this_ + 0x40) = 0.0f;
                *(f32*)(this_ + 0x3c) = 0.0f;
            } else {
                ApproachClamped((f32*)(this_ + 0x3c), 0.0f, 0.3f, 0.2f);
                ApproachClamped((f32*)(this_ + 0x40), 0.0f, 0.3f, 0.2f);
                if ((f32)__fabs(*(f32*)(this_ + 0x3c)) < 0.1f && (f32)__fabs(*(f32*)(this_ + 0x40)) < 0.1f) {
                    *(f32*)(this_ + 0x3c) = 0.0f;
                    *(f32*)(this_ + 0x40) = 0.0f;
                    *(f32*)(this_ + 0x44) = 0.0f;
                    *(s32*)(this_ + 0x26c) = 0;
                }
            }
            if (this_[0xc4] == 0) {
                if (fn_8014D6DC(this_)) {
                    break;
                }
            }
            if (!(*(f32*)(this_ + 0x3c) == zero && *(f32*)(this_ + 0x40) == zero && *(f32*)(this_ + 0x44) == zero) && *(s32*)(this_ + 0x90) != 6 && *(s32*)(this_ + 0x230) != 10) {
                Actor_ResolveTerrainCollision(this_, 0, 0);
            }
        } else {
            *(f32*)(this_ + 0x40) += 0.15f;
            if (*(f32*)(this_ + 0x40) > 10.0f) {
                *(f32*)(this_ + 0x40) = 10.0f;
            }
            if (Actor_ResolveTerrainCollision(this_, hitB, 0)) {
                if (__fabsf(hitB[1] - -1.0f) < 0.001f) {
                    *(f32*)(this_ + 0x44) = 0.0f;
                    *(f32*)(this_ + 0x40) = 0.0f;
                    *(f32*)(this_ + 0x3c) = 0.0f;
                } else if (hitB[0] != zero) {
                    *(f32*)(this_ + 0x3c) = 0.0f;
                }
            }
        }
        for (i = 0; i < 4; i++) {
            if (Player_IsEnabled(i) && fn_80239C00(i, &box, *(s32*)(this_ + 4)) && TryPlayerPickUpActor(i, *(void**)(this_ + 0x198), 1, 0)) {
                *(s32*)(this_ + 0x244) = 5;
                *(s32*)(this_ + 0x240) = 5;
                *(s32*)(this_ + 0x254) = 0;
                if (*(s32*)(this_ + 0x230) == 10) {
                    *(u32*)(this_ + 0xb0) = 0x73308;
                    *(s32*)(this_ + 0x90) = 0;
                    if (*(s32*)(this_ + 0x270) == 0) {
                        fn_802A381C(lbl_8053AC98, this_ + 0xc, *(s32*)(this_ + 4), 0x59);
                    } else {
                        fn_802A381C(lbl_8053AC98, this_ + 0xc, *(s32*)(this_ + 4), 0x85);
                    }
                    ((JGeometry::TBox2f*)(this_ + 0x60))->set(-7.0f, -7.0f, 7.0f, 7.0f);
                    *(f32*)(this_ + 0x274) = 1.0f;
                }
                if (*(s32*)(this_ + 0x90) == 6) {
                    *(s32*)(this_ + 0x90) = 0;
                }
                *(s32*)(this_ + 0x230) = 3;
                break;
            }
        }
        break;
    case 3:
        if (this_[0xc4] != 0) {
            colB = (s8)GetPlayerDrawSubLayer(*(s32*)(this_ + 0xc8)) + 1;
            colA = GetPlayerDrawLayer(*(s32*)(this_ + 0xc8));
        }
        UpdateEmitterPosition(*(void**)(this_ + 0x294), this_ + 0xc, colA, colB, 0);
        UpdateEmitterPosition(*(void**)(this_ + 0x298), this_ + 0xc, colA, colB, 0);
        if (*(u32*)(this_ + 0x294) != 0) {
            Actor_PlaySound(this_, 0x3003e, 0);
        }
        if (!HBMB_IsSideView(*(s32*)(this_ + 4))) {
            if (this_[0xc4] == 0) {
                if (fn_8014D6DC(this_)) {
                    break;
                }
                if (*(s32*)(this_ + 0x260) >= 0 && *(s32*)(this_ + 0x25c) == 0) {
                    *(f32*)(this_ + 0x44) -= 0.15f;
                    if (*(f32*)(this_ + 0x44) < -4.0f) {
                        *(f32*)(this_ + 0x44) = -4.0f;
                    }
                } else {
                    *(f32*)(this_ + 0x44) -= 1.0f;
                    if (*(f32*)(this_ + 0x44) < -4.0f) {
                        *(f32*)(this_ + 0x44) = -4.0f;
                    }
                }
                if (*(s32*)(this_ + 0x90) != 6) {
                    Actor_ResolveTerrainCollision(this_, 0, 0);
                }
            }
            if (*(f32*)(this_ + 0x14) < 0.0f && *(f32*)(this_ + 0x44) < 0.0f) {
                if (*(s32*)(this_ + 0x26c) == 0 && *(f32*)(this_ + 0x14) < 2.0f && (*(f32*)(this_ + 0x3c) != zero || *(f32*)(this_ + 0x40) != zero)) {
                    if (Map_GetTerrainAtPosition(&centre.x, *(s32*)(this_ + 4)) == 0x50) {
                        *(s32*)(this_ + 0x26c) = 1;
                    }
                }
                *(f32*)(this_ + 0x14) = 0.0f;
                *(f32*)(this_ + 0x44) = 0.0f;
                if (*(s32*)(this_ + 0x260) >= 0) {
                    PlayPlayerSoundByIndex(*(s32*)(this_ + 0x260), 0x20006);
                } else {
                    Actor_PlaySound(this_, 0x30077, 0);
                }
                if (*(s32*)(this_ + 0x26c) == 0) {
                    *(f32*)(this_ + 0x3c) *= 0.3f;
                    *(f32*)(this_ + 0x40) *= 0.3f;
                }
                if (*(s32*)(this_ + 0x25c) == 0) {
                    if (*(s32*)(this_ + 0x26c) == 0) {
                        *(f32*)(this_ + 0x44) = 3.0f;
                    }
                    *(s32*)(this_ + 0x25c) = 1;
                } else {
                    if (*(s32*)(this_ + 0x26c) == 0) {
                        *(f32*)(this_ + 0x44) = 0.0f;
                        *(f32*)(this_ + 0x40) = 0.0f;
                        *(f32*)(this_ + 0x3c) = 0.0f;
                    }
                    *(s32*)(this_ + 0x258) = 1;
                    *(s32*)(this_ + 0x230) = 2;
                }
            }
        } else {
            if (this_[0xc4] != 0) {
                break;
            }
            *(f32*)(this_ + 0x10) -= *(f32*)(this_ + 0x14);
            *(f32*)(this_ + 0x14) = 0.0f;
            *(f32*)(this_ + 0x44) = 0.0f;
            *(f32*)(this_ + 0x184) = 16.0f;
            if (*(f32*)(this_ + 0x40) < 10.0f) {
                *(f32*)(this_ + 0x40) += 0.15f;
            }
            if (Actor_ResolveTerrainCollision(this_, hitA, 0)) {
                if (__fabsf(hitA[1] - -1.0f) < 0.001f) {
                    if (*(s32*)(this_ + 0x25c) < 2) {
                        *(f32*)(this_ + 0x3c) *= 0.1f;
                        *(f32*)(this_ + 0x40) = -1.0f;
                        *(s32*)(this_ + 0x25c) = 2;
                    } else {
                        *(s32*)(this_ + 0x258) = 1;
                        *(f32*)(this_ + 0x44) = 0.0f;
                        *(f32*)(this_ + 0x40) = 0.0f;
                        *(f32*)(this_ + 0x3c) = 0.0f;
                        *(s32*)(this_ + 0x230) = 2;
                    }
                } else if (hitA[0] != zero) {
                    *(f32*)(this_ + 0x3c) = 0.0f;
                }
            }
        }
        break;
    case 4:
        SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0xc, *(f32*)(this_ + 0x27c), 0x59, 1, 1, 0, 0, 1);
        SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0xc, *(f32*)(this_ + 0x27c), 0x5a, 1, 1, 0, 0, 1);
        SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0xc, *(f32*)(this_ + 0x27c), 0x5b, 1, 1, 0, 0, 1);
        if (*(s32*)(this_ + 0x90) == 0xb) {
            *(s32*)(this_ + 0x234) = 0;
            *(s32*)(this_ + 0x24c) = 0;
        }
        *(s32*)(this_ + 0x230) = 5;
    case 5:
        *(f32*)(this_ + 0x3c) = 0.0f;
        *(f32*)(this_ + 0x40) = 0.0f;
        *(f32*)(this_ + 0x44) = 0.0f;
        if (*(s32*)(this_ + 0x24c) < 4 && *(s32*)(this_ + 0x90) != 7 && *(s32*)(this_ + 0x90) != 0xd && *(s32*)(this_ + 0x90) != 0xb) {
            ((JGeometry::TBox2f*)(this_ + 0x60))->set(-16.0f, -16.0f, 16.0f, 16.0f);
            if (*(s32*)(this_ + 0x90) == 8 || *(s32*)(this_ + 0x90) == 9) {
                ((JGeometry::TBox2f*)(this_ + 0x60))->set(-32.0f, -32.0f, 32.0f, 32.0f);
            }
            Actor_HitOverlappingPlayers(this_, hitType, -1, 5);
            fn_801F2B20(this_, 0);
        }
        if (*(s32*)(this_ + 0x90) != 0xb) {
            if (*(s32*)(this_ + 0x234) == 0) {
                (*(s32*)(this_ + 0x24c))++;
                if (*(s32*)(this_ + 0x24c) > 8) {
                    this_[0x11c] = 0;
                }
                *(s32*)(this_ + 0x234) = lbl_8049F760[*(s32*)(this_ + 0x24c)];
            }
        } else {
            if (*(s32*)(this_ + 0x234) == 0) {
                (*(s32*)(this_ + 0x24c))++;
                if (*(s32*)(this_ + 0x24c) > 7) {
                    this_[0x11c] = 0;
                }
                *(s32*)(this_ + 0x234) = 2;
            }
        }
        break;
    case 7:
        if (HBMB_IsSideView(*(s32*)(this_ + 4))) {
            if (*(u32*)(this_ + 0x294) != 0) {
                forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(*(void**)((char*)GetParticleSystem() + 0xc), *(void**)(this_ + 0x294));
                *(s32*)(this_ + 0x294) = 0;
            }
            if (*(u32*)(this_ + 0x298) != 0) {
                forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(*(void**)((char*)GetParticleSystem() + 0xc), *(void**)(this_ + 0x298));
                *(s32*)(this_ + 0x298) = 0;
            }
            this_[0x11c] = 0;
            break;
        }
        if (*(u32*)(this_ + 0x290) == 0) {
            *(f32*)(this_ + 0x27c) = 0.66f;
            if (*(u32*)(this_ + 0x90) == 8) {
                *(f32*)(this_ + 0x27c) = 1.32f;
            }
            if (*(f32*)(this_ + 0x3c) != zero || *(f32*)(this_ + 0x40) != zero) {
                *(s32*)(this_ + 0x290) = SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0xc, *(f32*)(this_ + 0x27c), 0x3d4, 1, 1, 0, 0, 1);
                Actor_PlaySound(this_, 0x30022, 0);
                SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0xc, *(f32*)(this_ + 0x27c), 0x4f3, -1, 1, 0, 0, 1);
                SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0xc, *(f32*)(this_ + 0x27c), 0x4f4, 0, 0, 0, 0, 1);
                SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0xc, *(f32*)(this_ + 0x27c), 0x4f5, 0, 0, 0, 0, 1);
                SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0xc, *(f32*)(this_ + 0x27c), 0x4f6, 0, 0, 0, 0, 1);
            } else {
                SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0xc, *(f32*)(this_ + 0x27c), 0x3d0, 1, 1, 0, 0, 1);
            }
        }
        *(s32*)(this_ + 0x250) = 0;
        *(f32*)(this_ + 0x284) = *(f32*)(this_ + 0xc);
        *(f32*)(this_ + 0x288) = *(f32*)(this_ + 0x10);
        *(f32*)(this_ + 0x28c) = *(f32*)(this_ + 0x14);
        *(f32*)(this_ + 0x44) = 0.0f;
        *(f32*)(this_ + 0x40) = 0.0f;
        *(f32*)(this_ + 0x3c) = 0.0f;
        *(s32*)(this_ + 0x230) = 6;
    case 6:
        if (*(u32*)(this_ + 0x294) != 0) {
            (*(HBMBEmitter**)(this_ + 0x294))->becomeInvalidEmitter();
            *(s32*)(this_ + 0x294) = 0;
        }
        if (*(u32*)(this_ + 0x298) != 0) {
            (*(HBMBEmitter**)(this_ + 0x298))->becomeInvalidEmitter();
            *(s32*)(this_ + 0x298) = 0;
        }
        ApproachClamped((f32*)(this_ + 0xc), *(f32*)(this_ + 0x284), 0.1f, 1.0f);
        ApproachClamped((f32*)(this_ + 0x10), *(f32*)(this_ + 0x288), 0.1f, 1.0f);
        ApproachClamped((f32*)(this_ + 0x274), 0.0f, 0.1f, 0.1f);
        *(f32*)(this_ + 0x278) += 0.5f;
        if (*(f32*)(this_ + 0x274) < 0.1f) {
            if (*(u32*)(this_ + 0x290) != 0) {
                (*(s32*)(this_ + 0x250))++;
                if (*(s32*)(this_ + 0x250) < 40) {
                    break;
                }
                (*(HBMBEmitter**)(this_ + 0x290))->becomeInvalidEmitter();
            }
            this_[0x11c] = 0;
        }
        break;
    case 8:
        *(f32*)(this_ + 0x14) = 0.0f;
        *(f32*)(this_ + 0x27c) = 0.66f;
        if (*(u32*)(this_ + 0x90) == 8) {
            *(f32*)(this_ + 0x27c) = 1.32f;
        }
        SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0xc, *(f32*)(this_ + 0x27c), 0x4f7, -1, 1, 0, 0, 1);
        SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0xc, *(f32*)(this_ + 0x27c), 0x4f8, 0, 0, 0, 0, 1);
        SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0xc, *(f32*)(this_ + 0x27c), 0x4f9, 0, 0, 0, 0, 1);
        SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0xc, *(f32*)(this_ + 0x27c), 0x4fa, 0, 0, 0, 0, 1);
        if (fn_802DEB58() == 1) {
            Actor_PlaySound(this_, 0x30022, 0);
        } else {
            Actor_PlaySound(this_, 0x5005f, 0);
        }
        *(s32*)(this_ + 0x250) = 0;
        *(f32*)(this_ + 0x284) = *(f32*)(this_ + 0xc);
        *(f32*)(this_ + 0x288) = *(f32*)(this_ + 0x10);
        *(f32*)(this_ + 0x28c) = *(f32*)(this_ + 0x14);
        *(f32*)(this_ + 0x44) = 0.0f;
        *(f32*)(this_ + 0x40) = 0.0f;
        *(f32*)(this_ + 0x3c) = 0.0f;
        *(s32*)(this_ + 0x230) = 6;
        break;
    case 9: {
        s32 child = *(s32*)(this_ + 0x268);
        if (child < 0) {
            if (*(s32*)(this_ + 0x234) != 0) {
                break;
            }
            if (FindPlayerInBox(&box, *(s32*)(this_ + 4), 200.0f, 0) >= 0) {
                break;
            }
            s32 param = 2;
            if (*(s32*)(this_ + 0x250) == 0) {
                param = 4;
            }
            param |= *(s32*)(this_ + 0x270) << 8;
            *(s32*)(this_ + 0x268) = Actor_CreateByID(GetActorPool(), 0x48424d42, *(s32*)(this_ + 4), (f32*)(this_ + 0xc), param, -1, -1);
            if (*(s32*)(this_ + 0x268) < 0) {
                break;
            }
            if (*(s32*)(this_ + 0x270) == 0) {
                fn_802A381C(lbl_8053AC98, this_ + 0xc, *(s32*)(this_ + 4), 0x58);
            } else {
                fn_802A381C(lbl_8053AC98, this_ + 0xc, *(s32*)(this_ + 4), 0x84);
            }
            if (*(s32*)(this_ + 0x250) != 0) {
                Actor_PlaySound(this_, 0x3001a, 0);
            }
            *(s32*)(this_ + 0x250) = 1;
        } else {
            u8* actor = (u8*)ActorPool_GetByHandle(GetActorPool(), child);
            if (actor == 0 || actor[0xc4] != 0) {
                *(s32*)(this_ + 0x234) = 360;
                *(s32*)(this_ + 0x268) = -1;
            }
        }
        break;
    }
    }

    if (this_[0x280] == 1) {
        *(s32*)(this_ + 0x24c) = 0;
        *(f32*)(this_ + 0x44) = 0.0f;
        *(f32*)(this_ + 0x40) = 0.0f;
        *(f32*)(this_ + 0x3c) = 0.0f;
        return;
    }

    u8 hit = 0;
    if (this_[0xc4] == 0 && *(s32*)(this_ + 0x230) != 5 &&
        (*(s32*)(this_ + 0x230) == 1 || *(s32*)(this_ + 0x230) == 2 || *(s32*)(this_ + 0x230) == 3 || (*(s32*)(this_ + 0x230) == 10 && *(s32*)(this_ + 0x258) == 1))) {
        if (((*(f32*)(this_ + 0x14) != zero && *(s32*)(this_ + 0x90) != 6) || (*(f32*)(this_ + 0x14) != zero && *(f32*)(this_ + 0x14) < 8.0f && *(s32*)(this_ + 0x90) == 6)) &&
            *(s32*)(this_ + 0x240) == 0 && *(s32*)(this_ + 0x244) == 0) {
            u8 mask = Actor_GetOverlappingPlayerMask(this_, -1);
            u8 other = 0;
            if (mask != 0) {
                i = 0;
                while (mask != 0) {
                    mask >>= 1;
                    if (mask != 0) {
                        i++;
                    }
                }
                s32 owner = *(s32*)(this_ + 0x260);
                if (owner >= 0) {
                    if (i != owner) {
                        if (!IsPlayerLinked(owner)) {
                            if (*(s32*)(this_ + 0x260) != GetPlayerLinkTargetIndex(i)) {
                                other = 1;
                            }
                        } else if (i != GetPlayerLinkTargetIndex(*(s32*)(this_ + 0x260))) {
                            s32 teamA = GetPlayerLinkTargetIndex(i);
                            s32 teamB = GetPlayerLinkTargetIndex(*(s32*)(this_ + 0x260));
                            if (teamB != teamA) {
                                other = 1;
                            }
                        }
                        if (other == 1) {
                            Actor_GetHitBoxCenter(this_, &centre);
                            HitPlayerGroup(i, hitType, &centre, 5);
                            hit = 1;
                        }
                    }
                } else {
                    hit = 1;
                }
            }
        }
        if (*(s32*)(this_ + 0x240) == 0) {
            if (!((*(s32*)(this_ + 0x90) == 5 || *(s32*)(this_ + 0x90) == 6) && *(s32*)(this_ + 0x258) != 1)) {
                if (*(s32*)(this_ + 0x230) == 10) {
                    if (fn_801F2DB4(this_, 0x4e554c4c, 0x4e554c4c, 0)) {
                        hit = 2;
                    }
                } else if (*(s32*)(this_ + 0x248) == 0) {
                    s32 id = fn_801F2718(this_, 0x48424d42);
                    if (!HBMB_IsSideView(*(s32*)(this_ + 4))) {
                        if (id >= 0) {
                            u8* actor = (u8*)ActorPool_GetByHandle(GetActorPool(), id);
                            if (actor != 0) {
                                if (*(u16*)(actor + 0x94) != 0 ||
                                    (*(u32*)(actor + 0x90) != 1 && *(f32*)(actor + 0x14) == zero && *(f32*)(this_ + 0x14) != zero)) {
                                    hit = 2;
                                } else if (*(f32*)(actor + 0x14) == zero && *(f32*)(this_ + 0x14) == zero) {
                                    if (fn_801F2DB4(this_, 0x4e554c4c, 0x48424d42, 0)) {
                                        hit = 2;
                                    }
                                }
                                ((JGeometry::TBox2f*)(this_ + 0x60))->set(-3.0f, -3.0f, 3.0f, 3.0f);
                            }
                        } else if (fn_801F2DB4(this_, 0x4e554c4c, 0x4e554c4c, 0)) {
                            hit = 2;
                        } else if (!(*(f32*)(this_ + 0x3c) == zero && *(f32*)(this_ + 0x40) == zero && *(f32*)(this_ + 0x44) == zero)) {
                            if (fn_801F2B20(this_, 0)) {
                                hit = 2;
                            }
                        }
                    } else {
                        if (id >= 0) {
                            u8* actor = (u8*)ActorPool_GetByHandle(GetActorPool(), id);
                            if (actor != 0) {
                                if (*(u16*)(actor + 0x94) != 0 || fn_801F2DB4(this_, 0x4e554c4c, 0x48424d42, 0)) {
                                    hit = 2;
                                }
                                ((JGeometry::TBox2f*)(this_ + 0x60))->set(-3.0f, -3.0f, 3.0f, 3.0f);
                            }
                        } else if (fn_801F2DB4(this_, 0x4e554c4c, 0x4e554c4c, 0)) {
                            hit = 2;
                        } else if (*(f32*)(this_ + 0x10) != *(f32*)(this_ + 0x1c)) {
                            if (fn_801F2B20(this_, 0)) {
                                hit = 2;
                            }
                        }
                    }
                }
            }
            if (!hit && fn_801A4F5C(*(void**)(this_ + 0x198), &box, &pos2) != 0) {
                hit = 1;
            }
            if (!hit && *(s32*)(this_ + 0x230) == 10) {
                if (fn_801A4D1C(*(void**)(this_ + 0x198), &box, &pos2) != 0 ||
                    fn_801A6108(*(void**)(this_ + 0x198), &box, &pos2) != 0 ||
                    fn_801A46FC(*(void**)(this_ + 0x198), &box, &pos2) != 0) {
                    hit = 1;
                }
            }
            for (i = 0; i < 4; i++) {
                if (!hit && Actor_FindOverlappingPlayer(this_, 0, 0, 1, i) >= 0) {
                    hit = 2;
                }
            }
            if (hit || *(s32*)(this_ + 0x108) == 0) {
                if (*(s32*)(this_ + 0x230) == 10) {
                    if (*(s32*)(this_ + 0x270) == 0) {
                        fn_802A381C(lbl_8053AC98, this_ + 0xc, *(s32*)(this_ + 4), 0x59);
                    } else {
                        fn_802A381C(lbl_8053AC98, this_ + 0xc, *(s32*)(this_ + 4), 0x85);
                    }
                }
                ((VObj*)this_)->v19();
            }
        }
    }

    if (*(s32*)(this_ + 0x230) == 2 || *(s32*)(this_ + 0x230) == 3) {
        if (*(s32*)(this_ + 0x238) < 100) {
            (*(s32*)(this_ + 0x254))++;
            if (*(s32*)(this_ + 0x238) < 50 && (*(s32*)(this_ + 0x254) & 1)) {
                (*(s32*)(this_ + 0x254))++;
            }
            *(s32*)(this_ + 0x254) &= 7;
            if (*(s32*)(this_ + 0x254) == 0) {
                *(s32*)(this_ + 0x24c) ^= 1;
            }
        }
        if (*(s32*)(this_ + 0x238) == 0) {
            ((VObj*)this_)->v19();
        }
    }
    if (*(s32*)(this_ + 0x234) > 0) {
        (*(s32*)(this_ + 0x234))--;
    }
    if (*(s32*)(this_ + 0x238) > 0) {
        (*(s32*)(this_ + 0x238))--;
    }
    if (*(s32*)(this_ + 0x23c) > 0) {
        (*(s32*)(this_ + 0x23c))--;
    }
    if (*(s32*)(this_ + 0x240) > 0) {
        (*(s32*)(this_ + 0x240))--;
    }
    if (*(s32*)(this_ + 0x244) > 0) {
        (*(s32*)(this_ + 0x244))--;
    }
    if (*(s32*)(this_ + 0x248) > 0) {
        (*(s32*)(this_ + 0x248))--;
    }
}

extern "C" void* fn_8014CF28(u32* this_, s16 freeFlag) {
    if (this_ != 0) {
        u32* p = this_;
        s32 i = 0;
        *(char**)this_ = lbl_8049F784;
        do {
            ReleaseEmitter((void*)p[0xa4]);
            i++;
            p++;
        } while (i < 3);
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

#pragma opt_propagation on
#pragma opt_lifetimes on
/* Init: clears the timers and effect handles, splits the spawn parameter into a flag (bit 8)
 * and a variant (low byte), then sets hit boxes, scale, starting state and particle effects
 * for that variant. Variant 12 removes itself right away (vtable slot 19). */
extern "C" void fn_8014CFBC(u8* self) {
    struct VObj {
        virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
        virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
        virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
        virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
        virtual void v20(); virtual void v21();
    };

    *(f32*)(self + 0x60) = -7.0f;
    *(f32*)(self + 0x64) = -7.0f;
    *(f32*)(self + 0x68) = 7.0f;
    *(f32*)(self + 0x6c) = 7.0f;
    *(f32*)(self + 0x80) = -7.0f;
    *(f32*)(self + 0x84) = -7.0f;
    *(f32*)(self + 0x88) = 7.0f;
    *(f32*)(self + 0x8c) = 7.0f;
    *(s32*)(self + 0x24c) = 0;
    *(s32*)(self + 0x250) = 0;
    *(s32*)(self + 0x254) = 0;
    *(s32*)(self + 0x258) = 0;
    *(s32*)(self + 0x25c) = 0;
    *(s32*)(self + 0x260) = 0;
    *(s32*)(self + 0x264) = 0;
    *(s32*)(self + 0x234) = 0;
    *(s32*)(self + 0x238) = 0;
    *(s32*)(self + 0x23c) = 0;
    *(s32*)(self + 0x240) = 0;
    *(s32*)(self + 0x244) = 0;
    *(s32*)(self + 0x248) = 0;
    *(s32*)(self + 0x108) = 2;
    *(s32*)(self + 0x26c) = 0;
    *(u8*)(self + 0x280) = 0;
    *(f32*)(self + 0x27c) = 1.0f;
    *(s32*)(self + 0x290) = 0;
    *(s32*)(self + 0x294) = 0;
    *(s32*)(self + 0x298) = 0;
    *(f32*)(self + 0x274) = 1.0f;
    *(s32*)(self + 0x268) = -1;
    *(u32*)(self + 0xb0) = 0x53308;
    *(u32*)(self + 0x270) = (*(u32*)(self + 0x90) >> 8) & 1;
    *(u32*)(self + 0x90) = *(u32*)(self + 0x90) & 0xff;
    *(u16*)(self + 0x94) = 0;
    *(s32*)(self + 0x260) = -1;
    *(f32*)(self + 0x278) = 0.0f;
    switch (*(u32*)(self + 0x90)) {
    case 10:
        *(s32*)(self + 0x248) = 0x14;
    case 0:
    case 8: {
        *(s32*)(self + 0x238) = 0x12c;
        *(s32*)(self + 0x230) = 2;
        *(u32*)(self + 0xb0) = 0x73308;
        s32 room = *(s32*)(self + 4);
        u8* area = (u8*)GetAreaManager() + 0x10000;
        /* flat room: drop the height into y */
        if (area[room + 0x31df] != 0) {
            *(f32*)(self + 0x10) = *(f32*)(self + 0x10) - *(f32*)(self + 0x14);
            *(f32*)(self + 0x14) = 0.0f;
            *(f32*)(self + 0x44) = 0.0f;
        }
        if (*(u32*)(self + 0x90) == 8) {
            *(f32*)(self + 0x60) = -13.0f;
            *(f32*)(self + 0x64) = -13.0f;
            *(f32*)(self + 0x68) = 13.0f;
            *(f32*)(self + 0x6c) = 13.0f;
            *(f32*)(self + 0x274) = 2.0f;
        }
        if (*(u32*)(self + 0x294) == 0) {
            *(s32*)(self + 0x294) = SpawnParticleEffect(*(s32*)(self + 4), self + 0xc, *(f32*)(self + 0x274), 0x66, 0, 0, 0, 0, 0);
        }
        if (*(u32*)(self + 0x298) == 0) {
            *(s32*)(self + 0x298) = SpawnParticleEffect(*(s32*)(self + 4), self + 0xc, *(f32*)(self + 0x274), 0x67, 0, 0, 0, 0, 0);
        }
        break;
    }
    default:
    case 5:
    case 6:
        *(s32*)(self + 0x240) = 0x32;
    case 3:
    case 9:
        *(s32*)(self + 0x240) = 0x32;
        if (*(u32*)(self + 0x90) == 9) {
            *(f32*)(self + 0x60) = -13.0f;
            *(f32*)(self + 0x64) = -13.0f;
            *(f32*)(self + 0x68) = 13.0f;
            *(f32*)(self + 0x6c) = 13.0f;
            *(f32*)(self + 0x274) = 2.0f;
        }
        *(u32*)(self + 0xb0) = 0x73308;
        *(s32*)(self + 0x230) = 0;
        break;
    case 1:
        *(f32*)(self + 0x60) = 0.0f;
        *(f32*)(self + 0x64) = 0.0f;
        *(f32*)(self + 0x68) = 0.0f;
        *(f32*)(self + 0x6c) = 0.0f;
        *(f32*)(self + 0x274) = 0.0f;
        *(u32*)(self + 0xb0) = 0;
        *(s32*)(self + 0x230) = 9;
        break;
    case 2:
        *(f32*)(self + 0x274) = 0.0f;
    case 4:
        if (gGameContext[0x7f] == 0) {
            *(u8*)(self + 0x11f) = 1;
        }
        *(f32*)(self + 0x60) = -10.0f;
        *(f32*)(self + 0x64) = -10.0f;
        *(f32*)(self + 0x68) = 10.0f;
        *(f32*)(self + 0x6c) = 10.0f;
        *(u32*)(self + 0xb0) = 0x53303;
        *(s32*)(self + 0x230) = 10;
        break;
    case 12:
        ((VObj*)self)->v19();
        break;
    case 7:
    case 11:
    case 13:
        *(s32*)(self + 0x24c) = 2;
        *(f32*)(self + 0x274) = 1.0f;
        if (*(s32*)(self + 0x90) == 13) {
            *(f32*)(self + 0x274) = 2.0f;
            *(f32*)(self + 0x27c) = 2.0f;
        }
        Actor_PlaySound(self, 0x30001, 0);
        *(s32*)(self + 0x234) = lbl_8049F760[*(s32*)(self + 0x24c)];
        *(s32*)(self + 0x230) = 4;
        break;
    }
}
extern "C" void fn_8014D304(u8* this_) {
    struct VObj {
        virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
        virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
        virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
        virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
        virtual void v20(); virtual void v21();
    };
    ((VObj*)this_)->v19();
}

#pragma opt_propagation off
// Starts the bomb explosion, replaces its emitters, and checks nearby tiles for blast hits.
extern "C" void fn_8014D330(u8* bomb) {
    f32 hitPos[3];
    JGeometry::TVec3f samplePos;
    f32 zero = lbl_8053D128;

    *(f32*)(bomb + 0x44) = zero;
    *(f32*)(bomb + 0x40) = zero;
    *(f32*)(bomb + 0x3c) = zero;
    *(s32*)(bomb + 0xb0) = 0;
    AreaManager_ShakeRoom(GetAreaManager(), *(u32*)(bomb + 4), 0, lbl_8053D1A4, lbl_8053D128);
    fn_80134DE4(gGameContext, 1, 0);
    *(u16*)(bomb + 0x94) = 1;
    if (*(u32*)(bomb + 0x90) == 8 || *(u32*)(bomb + 0x90) == 9) {
        *(f32*)(bomb + 0x27c) = lbl_8053D174;
    }
    if (*(u32*)(bomb + 0x294) != 0) {
        forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(*(void**)((char*)GetParticleSystem() + 0xc), *(void**)(bomb + 0x294));
        *(s32*)(bomb + 0x294) = 0;
    }
    if (*(u32*)(bomb + 0x298) != 0) {
        forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(*(void**)((char*)GetParticleSystem() + 0xc), *(void**)(bomb + 0x298));
        *(s32*)(bomb + 0x298) = 0;
    }
    SpawnParticleEffect(*(u32*)(bomb + 4), bomb + 0xc, *(f32*)(bomb + 0x27c), 0x59, 1, 1, 0, 0, 1);
    SpawnParticleEffect(*(u32*)(bomb + 4), bomb + 0xc, *(f32*)(bomb + 0x27c), 0x5a, 1, 1, 0, 0, 1);
    SpawnParticleEffect(*(u32*)(bomb + 4), bomb + 0xc, *(f32*)(bomb + 0x27c), 0x5b, 1, 1, 0, 0, 1);
    if (*(u32*)(bomb + 0x90) == 8 || *(u32*)(bomb + 0x90) == 9) {
        SpawnParticleEffect(*(u32*)(bomb + 4), bomb + 0xc, lbl_8053D130, 0x5c, 1, 1, 0, 0, 1);
    }
    Actor_PlaySound(bomb, 0x30001, 0);
    *(s32*)(bomb + 0x24c) = 0;
    f32 zeroCoord=0.0f;
    *(s32*)(bomb + 0x234) = lbl_8049F760[*(s32*)(bomb + 0x24c)];
    hitPos[0] = hitPos[1] = hitPos[2] = zeroCoord;
    if (*(s32*)(bomb + 0x90) != 7 && *(s32*)(bomb + 0x90) != 0xd && *(s32*)(bomb + 0x90) != 0xb) {
        ((JGeometry::TBox2f*)(bomb+0x60))->set(-16.0f,-16.0f,16.0f,16.0f);
        if (*(s32*)(bomb + 0x90) == 8 || *(s32*)(bomb + 0x90) == 9) {
            ((JGeometry::TBox2f*)(bomb+0x60))->set(-32.0f,-32.0f,32.0f,32.0f);
        }
    }
    if (*(u32*)(bomb + 0x90) != 0xc) {
        if (*(u32*)(bomb + 0x90) != 8 && *(u32*)(bomb + 0x90) != 9) {
            if (fn_8029EDB8(lbl_8053AC98, bomb + 0xc, 0, *(u32*)(bomb + 4), hitPos) == 1) {
                fn_8014D868(bomb, hitPos);
            }
        } else {
            for (s32 column = 0; column < 2; column++) {
                f32 columnOffset = 16.0f * (f32)column;
                for (s32 row = 0; row < 2; row++) {
                    u32 room=*(u32*)(bomb+4);
                    samplePos.set((*(f32*)(bomb+0xc)-8.0f)+columnOffset,16.0f*(f32)row+(*(f32*)(bomb+0x10)-8.0f),*(f32*)(bomb+0x14));
                    if (fn_8029EDB8(lbl_8053AC98, &samplePos, 0, room, hitPos) == 1) {
                        fn_8014D868(bomb, hitPos);
                    }
                }
            }
        }
    } else {
        fn_8029EDB8(lbl_8053AC98, bomb + 0xc, 0, *(u32*)(bomb + 4), hitPos);
    }
    *(s32*)(bomb + 0x230) = 5;
}
#pragma opt_propagation reset
extern "C" u16 Map_GetTerrainAtPosition(f32* pos, s32 room);
extern "C" u8 fn_802DE9A0(void);
extern "C" u8 fn_802DEB58(void);
extern "C" f32 lbl_8053D128;
extern "C" f32 lbl_8053D12C;
extern "C" f32 lbl_8053D160;
extern "C" f32 lbl_8053D178;
extern "C" f32 lbl_8053D198;
extern "C" BOOL fn_8014D6DC(u8* this_) {
    f32 pos[2];

    if (*(f32*)(this_ + 0x14) > 0.1f) {
        return 0;
    }
    JGeometry::TBox2<f32> box(-3.0f, -3.0f, 3.0f, 3.0f);
    box.addPos(*(f32*)(this_ + 0xc), *(f32*)(this_ + 0x10));
    pos[0] = box.f.x + 0.5f * (box.i.x - box.f.x);
    pos[1] = box.f.y + 0.5f * (box.i.y - box.f.y);
    u16 kind = Map_GetTerrainAtPosition(pos, *(s32*)(this_ + 4));
    if (kind == 3) {
        *(f32*)(this_ + 0x284) = *(f32*)(this_ + 0xc);
        *(f32*)(this_ + 0x288) = *(f32*)(this_ + 0x10);
        *(f32*)(this_ + 0x28c) = *(f32*)(this_ + 0x14);
        *(f32*)(this_ + 0x44) = 0.0f;
        *(f32*)(this_ + 0x40) = 0.0f;
        *(f32*)(this_ + 0x3c) = 0.0f;
        *(s32*)(this_ + 0x230) = 6;
        return 1;
    } else if (kind == 0xe) {
        *(f32*)(this_ + 0x284) = *(f32*)(this_ + 0xc);
        *(f32*)(this_ + 0x288) = *(f32*)(this_ + 0x10);
        *(f32*)(this_ + 0x28c) = *(f32*)(this_ + 0x14);
        *(f32*)(this_ + 0x44) = 0.0f;
        *(f32*)(this_ + 0x40) = 0.0f;
        *(f32*)(this_ + 0x3c) = 0.0f;
        if (fn_802DE9A0() == 1 || fn_802DEB58() == 1) {
            *(s32*)(this_ + 0x230) = 8;
        } else {
            *(s32*)(this_ + 0x230) = 6;
        }
        return 1;
    } else if (kind == 0xd || kind == 0x3b) {
        *(f32*)(this_ + 0x284) = *(f32*)(this_ + 0xc);
        *(f32*)(this_ + 0x288) = *(f32*)(this_ + 0x10);
        *(f32*)(this_ + 0x28c) = *(f32*)(this_ + 0x14);
        *(f32*)(this_ + 0x44) = 0.0f;
        *(f32*)(this_ + 0x40) = 0.0f;
        *(f32*)(this_ + 0x3c) = 0.0f;
        *(s32*)(this_ + 0x230) = 7;
        return 1;
    }
    return 0;
}

extern "C" void fn_8014D868(u8* this_, f32* pos) {
    u8* list[1024];
    f32* q;
    s32 count;
    f32* pos2 = pos;
    u8** entry;
    s32 i;
    count = ActorPool_ListOfTypeInRoom(GetActorPool(), 0x57415250, *(u32*)(this_ + 4), list, -1);
    entry = list;
    for (i = 0; i < count; i++) {
        if (*entry != 0 && *entry != 0) {
            u8* p = *entry;
            f32 dx = *(f32*)(p + 0xc) - pos2[0];
            f32 dz = *(f32*)(p + 0x10) - pos2[1];
            if (dolsqrtfull(dx * dx + dz * dz) < 24.0f) {
                q = (f32*)(p + 0x238);
                u32 type = (*(u32*)(p + 0x90) >> 24) & 7;
                Actor_CreateByID(GetActorPool(), 0x48424d42, type == 0 ? type : type + 7, q, 0xc, -1, -1);
            }
        }
        entry++;
    }
}

extern "C" void fn_8014DA20(u8* this_) {
    s32 idx = *(s32*)(this_ + 0xa0);
    if (idx >= 0) {
        void* p = ActorPool_GetByHandle(GetActorPool(), idx);
        if (p != 0 && *(u32*)((u8*)p + 0x1a0) == 0x41525257) {
            UpdateEmitterPosition(*(void**)(this_ + 0x294), this_ + 0xc, 0, 0, 0);
            UpdateEmitterPosition(*(void**)(this_ + 0x298), this_ + 0xc, 0, 0, 0);
        }
    }
}
// Generate __sinit_HBMB_8014AD2C_cpp to initialize the shared JAS pools and register their destructors.
#include "Game/SinitPoolChain.h"
