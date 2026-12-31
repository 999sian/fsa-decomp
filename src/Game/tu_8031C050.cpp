#define GAME_ACTOR_USE_SDK_VEC
#include "Game/RegionalOffsets.h"
#include "Game/Actor.h"
#include "Game/ItemBase.h"
#include "JSystem/JGeometry/Vec.h"

extern "C" double sin(double x);
extern "C" double cos(double x);
extern const f32 lbl_805419BC;
extern "C" s32 lbl_804AB130[];
extern "C" char lbl_804716F0[];
extern "C" u8* gGraphicsMgr;
extern "C" u8* gGameContext;
extern "C" void Map_DrawSpriteFrame(void* a, void* b, void* c, s32 d, DrawRec* e, f32 f, f32 g);
extern "C" void Actor_DrawSprite(Actor* p, void* b, s32 c, DrawRec* d, s32 e, f32 f, f32 g);
extern "C" void Actor_SyncSpriteToGba(void* a, s32 b, void* c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 i, s32 j);
extern "C" s32 GetPlayerDrawSubLayer(s32 a);
extern "C" s32 GetPlayerDrawLayer(s32 a);

typedef f32 Mtx[3][4];
extern "C" void PSMTXIdentity(Mtx m);

struct FsaResourceManager {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void* getResource(u32 fourccType, const char* fileName);
};


extern "C" char lbl_804AB170[];
extern const f32 sEnemyBoth2Zero;
extern "C" u16 getMapCellType(void* pos);
extern "C" void __dt__5ActorFv(Actor*, s32);
extern "C" Actor* fn_8031C050(Actor* p, s16 n) {
    if (p) {
        *(void**)p = lbl_804AB170;
        __dt__5ActorFv(p, 0);
        if (n > 0) operator delete(p);
    }
    return p;
}

// Draw the enemy sprite with the current state transform and synchronize its GBA frame.
extern "C" void fn_8031C0B0(Actor* actor) {
    JGeometry::TVec3<f32> originalPosition;
    DrawRec draw;
    f32 modelMatrix[3][4];
    u8* enemy = (u8*)actor;
    s32 spriteFrame;
    f32 sinXSinY;
    f32 cosZ;
    f32 cosXSinZ;
    f32 cosXCosZ;
    f32 sinX;
    f32 sinY;
    f32 sinZ;
    f32 cosX;
    f32 cosY;
    f32 yaw;
    f32 scale;
    draw.b2d = 1;
    draw.b1d = 0;
    draw.b20 = 0;
    s32 state = *(s32*)(enemy + 0x230);
    if (state == 8 || state == 9) {
        return;
    }
    if (state == 5 || state == 6 || state == 7) {
        PSMTXIdentity(modelMatrix);
        yaw = *(f32*)(enemy + 0x23c);
        scale = *(f32*)(enemy + 0x238);
        sinX = sin(sEnemyBoth2Zero);
        sinY = sin(yaw);
        sinZ = sin(sEnemyBoth2Zero);
        cosX = cos(sEnemyBoth2Zero);
        cosY = cos(yaw);
        cosZ = cos(sEnemyBoth2Zero);
        draw.w18 = modelMatrix;
        cosXCosZ = cosX * cosZ;
        sinXSinY = sinX * sinY;
        cosXSinZ = cosX * sinZ;
        modelMatrix[0][0] = scale * (cosY * cosZ);
        modelMatrix[1][0] = scale * (cosY * sinZ);
        modelMatrix[2][0] = scale * -sinY;
        modelMatrix[0][1] = scale * (sinXSinY * cosZ - cosXSinZ);
        modelMatrix[1][1] = scale * (sinXSinY * sinZ + cosXCosZ);
        modelMatrix[2][1] = scale * (sinX * cosY);
        modelMatrix[0][2] = scale * (cosXCosZ * sinY + sinX * sinZ);
        modelMatrix[1][2] = scale * (cosXSinZ * sinY - sinX * cosZ);
        modelMatrix[2][2] = scale * (cosX * cosY);
        spriteFrame = *(s32*)(enemy + 0x254) + lbl_804AB130[*(s32*)(enemy + 0x268)];
        if (*(s32*)(enemy + 4) < 8) {
            void* spriteResource = ((FsaResourceManager*)*(void**)(gGameContext + GAME_UI_ARCHIVE))->getResource('SOB ', lbl_804716F0);
            Map_DrawSpriteFrame(*(void**)(gGraphicsMgr + 0x20), enemy + 0xc, spriteResource, spriteFrame, &draw, lbl_805419BC, lbl_805419BC);
        }
        return;
    }
    if (state != 2) {
        draw.b1d = 0;
        draw.w30 = 0x11;
        if (*(f32*)(enemy + 0x14) > sEnemyBoth2Zero) {
            draw.b1c = 1;
        }
        originalPosition = *(JGeometry::TVec3<f32>*)(enemy + 0xc);
        *(JGeometry::TVec3<f32>*)(enemy + 0xc) += *(JGeometry::TVec3<f32>*)(enemy + 0x294);
        Actor_DrawSprite(actor, lbl_804716F0, *(s32*)(enemy + 0x254) + lbl_804AB130[*(s32*)(enemy + 0x268)], &draw, 7, 1.0f, 1.0f);
        Actor_SyncSpriteToGba(*(void**)(enemy + 0x198), *(s32*)(enemy + 4), enemy + 0xc,
            *(s32*)(enemy + 0x254) + lbl_804AB130[*(s32*)(enemy + 0x268)], 0, 2, -1, 0, 0, 0);
        *(JGeometry::TVec3<f32>*)(enemy + 0xc) = originalPosition;
    } else {
        if (*(s32*)(enemy + 0x264) >= 0 && *(s32*)(enemy + 0x264) <= 3) {
            draw.b1d = GetPlayerDrawSubLayer(*(s32*)(enemy + 0x264)) + 1;
            draw.b1c = GetPlayerDrawLayer(*(s32*)(enemy + 0x264));
        }
        draw.b2d = 1;
        spriteFrame = *(s32*)(enemy + 0x254) + lbl_804AB130[*(s32*)(enemy + 0x268)];
        if (*(s32*)(enemy + 4) < 8) {
            void* spriteResource = ((FsaResourceManager*)*(void**)(gGameContext + GAME_UI_ARCHIVE))->getResource('SOB ', lbl_804716F0);
            Map_DrawSpriteFrame(*(void**)(gGraphicsMgr + 0x20), enemy + 0xc, spriteResource, spriteFrame, &draw, lbl_805419BC, lbl_805419BC);
        }
        Actor_SyncSpriteToGba(*(void**)(enemy + 0x198), *(s32*)(enemy + 4), enemy + 0xc,
            *(s32*)(enemy + 0x254) + lbl_804AB130[*(s32*)(enemy + 0x268)], 0, 2, -1, 0, 0, 0);
    }
}

#include "JSystem/JGeometry/Box.h"
extern const f32 lbl_805419C0, lbl_805419C4, lbl_805419C8, lbl_805419CC, lbl_805419D0, lbl_805419D4, lbl_805419D8,
    lbl_805419DC, lbl_805419E0, lbl_805419E4, lbl_805419E8, lbl_805419EC, lbl_805419F0, lbl_805419F4, lbl_805419F8,
    lbl_805419FC, lbl_80541A00, lbl_80541A04, lbl_80541A08, lbl_80541A0C;
extern "C" const s32 lbl_804716E0[];
extern "C" s32 lbl_804AB160[];
extern "C" void* gHud;
extern "C" u8* GetAreaManager(void);
extern "C" void* GetActorPool();
extern "C" void detach__5ActorFv(Actor* p);
extern "C" void* Actor_CreateByID(void*, u32, s32, void*, s32, s32, s32);
extern "C" void SpawnParticleEffect(s32, void*, f32, s32, s32, s32, s32, s32, s32);
extern "C" void Actor_FindNearestPlayer(Actor* p, void* h, u16* a, s32* b, f32* c, s32* d, u32 e, u32 f);
extern "C" void Actor_PlayJingle(Actor*, s32);
extern "C" void Actor_PlaySound(Actor*, s32, s32);
extern "C" void ApproachClamped(void*, f32, f32, f32);
extern "C" u8 Actor_ResolveTerrainCollision(Actor*, s32, s32);
extern "C" void Actor_DetachFromArea(Actor*);
extern "C" s32 FindPlayerInBox(void*, s32, s32, f32);
extern "C" u8 PlayerMgr_HasAnyStatusFlagSet(s32);
extern "C" f32* fn_8023A478(s32);
extern "C" s32 fn_8023A240(void);
extern "C" s32 GetPlayerRoom(s32);
extern "C" JGeometry::TVec3<f32>* GetPlayerPosition(s32);
extern "C" u8 Players_GetField_0x454(s32);
extern "C" u8 Player_IsBeingCarried(s32);
extern "C" u8 fn_8023B9CC(s32, void*, s32, void*, s32);
extern "C" u8 fn_8023B848(s32, void*, s32, void*);
extern "C" u8 fn_80234C5C(s32);
extern "C" u8 fn_8022B7C4(s32);
extern "C" u8 fn_80234ECC(s32);
extern "C" u8 fn_8023ED8C(s32);
extern "C" u8 fn_8023EBB8(s32);
extern "C" u8 fn_80233DA4(s32);
extern "C" u8 fn_802308E0(s32);
extern "C" u8 fn_80233E40(s32);
extern "C" void SetPlayerPoseAtPosition(s32, void*, s32, s32, s32, s32, s32);
extern "C" u8 IsPlayerLinked(s32);
extern "C" s32 GetPlayerLinkTargetIndex(s32);
extern "C" u8 Player_IsEnabled(s32);
extern "C" void Hud_ShowMessage(void*, s32, s32, s32);
extern "C" void fn_8043D874(void*, s32, s32, s32);
extern "C" void Camera_AddFocusPoint(void*, void*);
extern "C" u8 fn_802DEB58(void);
extern "C" u8 fn_802DE9A0(void);

inline f32 actorRandomUnit() {
    union { u32 bits; f32 value; } out;
    u32* seed = (u32*)(gGameContext + GAME_RNG_SEED);
    *seed = *seed * 0x19660d + 0x3c6ef35f;
    out.bits = (*seed >> 9) | 0x3f800000;
    return out.value - lbl_805419BC;
}

struct ActorRoomModes {
    u8 pad_0x0[0xcc];
    JGeometry::TBox2f boxTV;
    JGeometry::TBox2f boxGBA;
    u8 pad_0xec[0x131df - 0xec];
    u8 mode[16];
};

inline u8 actorRoomMode(u32 room) {
    ActorRoomModes* g = (ActorRoomModes*)GetAreaManager();
    return g->mode[room];
}

inline void actorSetLightPos(void* mgr, const JGeometry::TVec3<f32>& pos) {
    Camera_AddFocusPoint(mgr, (void*)&pos);
}

inline s32 actorRandomInt(f32 range) {
    return (s32)(range * actorRandomUnit());
}

inline bool actorPlayerInRoom(s32 room, s32 player) {
    return room == GetPlayerRoom(player);
}

struct ActorRectArr {
    f32 v[4];
};

inline const ActorRectArr& actorRoomRectArr(s32 room) {
    u8* g = GetAreaManager();
    return room < 8 ? *(ActorRectArr*)(g + 0xcc) : *(ActorRectArr*)(g + 0xdc);
}

inline void actorBob9(Actor* p) {
    u8* self = (u8*)p;
    f32 amp;
    f32 step;
    if (*(s32*)(self + 0x230) == 4) {
        amp = lbl_805419E0;
        step = lbl_805419EC;
        *(s32*)(self + 0x26c) = (actorRandomInt(lbl_805419E8) + 0x500) + *(s32*)(self + 0x26c);
    } else {
        amp = lbl_805419F4;
        step = lbl_805419C0;
        *(s32*)(self + 0x26c) = (0x200 + actorRandomInt(lbl_805419F0)) + *(s32*)(self + 0x26c);
    }
    ApproachClamped(self + 0x29c, amp * JMASSin(*(s32*)(self + 0x26c)) + lbl_805419E0, lbl_805419C0, step);
}

inline bool actorEpsilonEquals(f32 a, f32 b, f32 eps) {
    bool equal = false;
    f32 d = a - b;
    if (-eps <= d && d <= eps) {
        equal = true;
    }
    return equal;
}

inline bool actorVecEpsilonEqualsXY(const JGeometry::TVec3<f32>& a, const JGeometry::TVec3<f32>& b, f32 eps) {
    bool equal = false;
    if (actorEpsilonEquals(a.x, b.x, eps) && actorEpsilonEquals(a.y, b.y, eps)) {
        equal = true;
    }
    return equal;
}

inline bool actorVecEpsilonEquals2(const JGeometry::TVec3<f32>& a, const JGeometry::TVec3<f32>& b, f32 eps) {
    bool equal = false;
    if (actorVecEpsilonEqualsXY(a, b, eps) && actorEpsilonEquals(a.z, b.z, eps)) {
        equal = true;
    }
    return equal;
}

extern "C" void fn_8031C598(Actor* p) {
    u8* self = (u8*)p;
    bool found;
    s32 i;
    s32 hit;
    s32 j;
    u16 ang;
    s32 a2c;
    s32 a28;
    f32 dist;

    found = false;
    a2c = 0;
    ang = 0;
    a28 = 0;
    dist = sEnemyBoth2Zero;
    JGeometry::TVec2<f32> old2(*(f32*)(self + 0xc), *(f32*)(self + 0x10));
    (*(JGeometry::TVec3<f32>*)(self + 0x288)).set(*(JGeometry::TVec3<f32>*)(self + 0xc));
    JGeometry::TBox2f box;
    ActorRectArr lim;
    box.set(*(JGeometry::TBox2f*)(self + 0x60));
    box.addPos(old2);

    if (*(u16*)(self + 0x94) != 1 && *(s32*)(self + 0x250) == 0) {
        ApproachClamped(self + 0x3c, *(f32*)(self + 0x27c), lbl_805419C0, lbl_805419BC);
        ApproachClamped(self + 0x40, *(f32*)(self + 0x280), lbl_805419C0, lbl_805419BC);
    }
    if (*(u16*)(self + 0x94) != 0) {
        (*(JGeometry::TVec3<f32>*)(self + 0xc)).add(*(JGeometry::TVec3<f32>*)(self + 0x3c));
    }
    if (*(u16*)(self + 0x94) == 3 && *(s32*)(self + 0x230) != 7 && *(s32*)(self + 0x230) != 6) {
        Actor_ResolveTerrainCollision(p, 0, 0);
    }

    if (*(s32*)(self + 0x230) == 0 || *(s32*)(self + 0x230) == 3 || *(s32*)(self + 0x230) == 4 ||
        *(s32*)(self + 0x230) == 10) {
        for (i = 0; i < 4; i++) {
            if (PlayerMgr_HasAnyStatusFlagSet(i) && actorPlayerInRoom(*(s32*)(self + 4), i)) {
                f32* q = fn_8023A478(i);
                f32 dx = q[0] - *(f32*)(self + 0xc);
                f32 dy = q[1] - *(f32*)(self + 0x10);
                f32 xx = dx * dx;
                f32 yy = dy * dy;
                if (!(xx + yy > lbl_805419C4)) {
                    found = true;
                    break;
                }
            }
        }
        if (found && *(f32*)(self + 0x44) <= sEnemyBoth2Zero && *(f32*)(self + 0x14) <= sEnemyBoth2Zero) {
            *(f32*)(self + 0x44) = lbl_805419C8;
            switch (fn_8023A240()) {
            case 0:
                *(JGeometry::TVec3<f32>*)(self + 0x3c) =
                    JGeometry::TVec3<f32>(lbl_805419CC, sEnemyBoth2Zero, *(f32*)(self + 0x44));
                break;
            case 1:
                *(JGeometry::TVec3<f32>*)(self + 0x3c) =
                    JGeometry::TVec3<f32>(lbl_805419D0, sEnemyBoth2Zero, *(f32*)(self + 0x44));
                break;
            case 2:
                *(JGeometry::TVec3<f32>*)(self + 0x3c) =
                    JGeometry::TVec3<f32>(sEnemyBoth2Zero, lbl_805419CC, *(f32*)(self + 0x44));
                break;
            case 3:
                *(JGeometry::TVec3<f32>*)(self + 0x3c) =
                    JGeometry::TVec3<f32>(sEnemyBoth2Zero, lbl_805419D0, *(f32*)(self + 0x44));
                break;
            }
            *(JGeometry::TVec3<f32>*)(self + 0x27c) = *(JGeometry::TVec3<f32>*)(self + 0x3c);
            *(u16*)(self + 0x94) = 3;
        }
        if (*(f32*)(self + 0x14) > sEnemyBoth2Zero) {
            *(f32*)(self + 0x44) -= lbl_805419D4;
        } else if (*(f32*)(self + 0x14) <= sEnemyBoth2Zero && *(f32*)(self + 0x44) < sEnemyBoth2Zero) {
            *(f32*)(self + 0x14) = sEnemyBoth2Zero;
            *(f32*)(self + 0x44) = sEnemyBoth2Zero;
            *(f32*)(self + 0x40) = sEnemyBoth2Zero;
            *(f32*)(self + 0x3c) = sEnemyBoth2Zero;
            *(u16*)(self + 0x94) = 0;
            if (*(u8*)(self + 0x278) == 1) {
                Actor_PlayJingle(p, 0x42);
                *(u8*)(self + 0x278) = 0;
            }
        }
        hit = FindPlayerInBox(&box, *(s32*)(self + 4), 0, *(f32*)(self + 0x14));
        Actor_FindNearestPlayer(p, *(void**)(self + 0x198), &ang, &a28, &dist, &a2c, 0, 0);
        if (hit < 0) {
            for (j = 0; j < 4; j++) {
                if (Players_GetField_0x454(j) || Player_IsBeingCarried(j)) continue;
                if (fn_8023B9CC(j, &box, *(s32*)(self + 4), &old2, 1) == 1 ||
                    fn_8023B848(j, &box, *(s32*)(self + 4), &old2) == 1) {
                    hit = j;
                    break;
                }
            }
        }
        if (hit >= 0 && !fn_80234C5C(hit) && !fn_8022B7C4(hit) && !Players_GetField_0x454(hit) && !fn_80234ECC(hit) &&
            !Player_IsBeingCarried(hit)) {
            if (IsPlayerLinked(hit) == 1) {
                GetPlayerLinkTargetIndex(hit);
            }
            if (*(s32*)(self + 0x230) == 3 || *(s32*)(self + 0x230) == 4) {
                if (fn_8023ED8C(hit) || fn_8023EBB8(hit) || fn_80233DA4(hit)) {
                    goto pickup;
                } else if (fn_802308E0(hit) == 1) {
                    JGeometry::TVec3<f32> playerPos(*GetPlayerPosition(hit));
                    JGeometry::TVec3<f32> spawn(playerPos.x, playerPos.y - lbl_805419D8, playerPos.z);
                    if (fn_80233E40(hit)) {
                        SetPlayerPoseAtPosition(hit, &playerPos, 0x336, 255, -128, -128, 1);
                    } else {
                        SetPlayerPoseAtPosition(hit, &playerPos, 0xed, 255, -128, -128, 1);
                    }
                    Actor_CreateByID(GetActorPool(), 0x494d5550, *(s32*)(self + 4), &spawn,
                        (*(u32*)(self + 0x90) & 3) + 0xa00000 + (hit << 24) + (hit << 26) + 4, -1, -1);
                    detach__5ActorFv(p);
                    return;
                }
                goto afterPickup;
            pickup:
                *(s32*)(self + 0x264) = hit;
                *(s32*)(self + 0x230) = 1;
                *(s32*)(self + 0xb0) = 0;
            afterPickup:;
            }
        }
    }

    if (*(u8*)(self + 0x17d) != 0) {
        *(s32*)(self + 0x250) = 20;
        *(s32*)(self + 0x270) = *(s32*)(self + 4);
        *(JGeometry::TVec3<f32>*)(self + 0x27c) = *(JGeometry::TVec3<f32>*)(self + 0x3c);
    }

    if (a2c >= 0 || *(s32*)(self + 0x250) != 0) {
        switch (*(s32*)(self + 0x230)) {
        case 0:
            if (dist < lbl_805419DC) {
                *(s32*)(self + 0x244) = 0;
                *(s32*)(self + 0x230) = 4;
            }
            break;
        case 1:
            *(f32*)(self + 0x44) = sEnemyBoth2Zero;
            *(f32*)(self + 0x40) = sEnemyBoth2Zero;
            *(f32*)(self + 0x3c) = sEnemyBoth2Zero;
            *(f32*)(self + 0x14) = sEnemyBoth2Zero;
            *(s32*)(self + 0x244) = 30;
            *(f32*)(self + 0x44) = lbl_805419E0;
            *(s32*)(self + 0x230) = 2;
        case 2: {
            s32 player = *(s32*)(self + 0x264);
            if (IsPlayerLinked(*(s32*)(self + 0x264)) == 1) {
                player = GetPlayerLinkTargetIndex(*(s32*)(self + 0x264));
            }
            fn_8043D874(gHud, player, lbl_804AB160[*(s32*)(self + 0x268)], 0);
            if (GetPlayerRoom(player) >= 8 && *(gGameContext + 0x7e) == 1) {
                Hud_ShowMessage(gHud, 0x194 - (*(u32*)(self + 0x90) & 3), player, 0);
            }
            Actor_DetachFromArea(p);
            *(f32*)(self + 0x44) -= lbl_805419D4;
            if (*(f32*)(self + 0x14) <= 0.0f && *(f32*)(self + 0x44) < 0.0f) {
                (*(JGeometry::TVec3<f32>*)(self + 0x3c)).zero();
                *(f32*)(self + 0x14) = 0.0f;
            }
            if (Player_IsEnabled(*(s32*)(self + 0x264))) {
                *(f32*)(self + 0xc) = GetPlayerPosition(*(s32*)(self + 0x264))->x;
                *(f32*)(self + 0x10) = GetPlayerPosition(*(s32*)(self + 0x264))->y - lbl_805419E4;
            }
            if (*(s32*)(self + 0x244) == 0) {
                p->v10(255, 1);
                detach__5ActorFv(p);
            }
            break;
        }
        case 3:
            actorBob9(p);
            if (dist < lbl_805419DC) {
                *(s32*)(self + 0x244) = 0;
                *(s32*)(self + 0x230) = 4;
            }
            if ((*(JGeometry::TVec3<f32>*)(self + 0x3c)).squared() > lbl_805419C0) {
                (*(JGeometry::TVec3<f32>*)(self + 0xc)).add(*(JGeometry::TVec3<f32>*)(self + 0x3c));
            } else {
                *(f32*)(self + 0x44) = sEnemyBoth2Zero;
                *(f32*)(self + 0x40) = sEnemyBoth2Zero;
                *(f32*)(self + 0x3c) = sEnemyBoth2Zero;
            }
            Actor_ResolveTerrainCollision(p, 0, 0);
            break;
        case 4:
            actorBob9(p);
            if (*(f32*)(self + 0x14) <= sEnemyBoth2Zero && *(f32*)(self + 0x44) <= sEnemyBoth2Zero) {
                if (actorRoomMode(*(s32*)(self + 4)) == 0) {
                    if (*(u16*)(self + 0x94) == 1) {
                        *(u16*)(self + 0x94) = 0;
                    }
                    *(f32*)(self + 0x14) = sEnemyBoth2Zero;
                    *(f32*)(self + 0x44) = sEnemyBoth2Zero;
                    if (dist < lbl_805419F8 || *(s32*)(self + 0x250) != 0) {
                        *(u16*)(self + 0x274) = *(u16*)(self + 0x276);
                        lim = actorRoomRectArr(*(s32*)(self + 4));
                        if (*(f32*)(self + 0xc) < lbl_805419FC + lim.v[0] ||
                            *(f32*)(self + 0xc) > lim.v[2] - lbl_805419FC) {
                            *(JGeometry::TVec3<f32>*)(self + 0xc) +=
                                JGeometry::TVec3<f32>(*(f32*)(self + 0x27c), 0.0f, 0.0f);
                        } else if (*(f32*)(self + 0x10) < lbl_805419FC + lim.v[1] ||
                                   *(f32*)(self + 0x10) > lim.v[3] - lbl_805419FC) {
                            *(JGeometry::TVec3<f32>*)(self + 0xc) +=
                                JGeometry::TVec3<f32>(0.0f, *(f32*)(self + 0x280), 0.0f);
                        } else {
                            (*(JGeometry::TVec3<f32>*)(self + 0xc)).add(*(JGeometry::TVec3<f32>*)(self + 0x27c));
                            Actor_ResolveTerrainCollision(p, 0, 0);
                        }
                        if (lim.v[0] - lbl_80541A00 > *(f32*)(self + 0xc) ||
                            lbl_80541A00 + lim.v[2] < *(f32*)(self + 0xc) ||
                            lim.v[1] - lbl_80541A00 > *(f32*)(self + 0x10) ||
                            lbl_80541A00 + lim.v[3] < *(f32*)(self + 0x10)) {
                            detach__5ActorFv(p);
                        }
                        if (*(s32*)(self + 0x250) <= 0) {
                            *(u16*)(self + 0x274) = ang + 0x8000;
                            if (actorVecEpsilonEquals2(*(JGeometry::TVec3<f32>*)(self + 0x288),
                                    *(JGeometry::TVec3<f32>*)(self + 0xc), lbl_80541A04 * FLT_EPSILON) &&
                                *(s32*)(self + 0x244) == 0) {
                                *(s32*)(self + 0x244) = 2;
                                if (actorRandomInt(lbl_805419D0) != 0) {
                                    *(u16*)(self + 0x274) += 0x2000;
                                } else {
                                    *(u16*)(self + 0x274) -= 0x2000;
                                }
                            }
                            *(u16*)(self + 0x276) = *(u16*)(self + 0x274);
                            *(f32*)(self + 0x27c) = lbl_805419D0 * JMASSin(*(u16*)(self + 0x274));
                            *(f32*)(self + 0x280) = lbl_805419D0 * JMASCos(*(u16*)(self + 0x274));
                        }
                    } else {
                        *(f32*)(self + 0x27c) = sEnemyBoth2Zero;
                        *(f32*)(self + 0x280) = sEnemyBoth2Zero;
                        *(f32*)(self + 0x284) = sEnemyBoth2Zero;
                        *(s32*)(self + 0x230) = 3;
                        Actor_ResolveTerrainCollision(p, 0, 0);
                    }
                } else {
                    if (*(s32*)(self + 0x270) != *(s32*)(self + 4)) {
                        *(s32*)(self + 0x270) = *(s32*)(self + 4);
                        *(f32*)(self + 0x27c) = sEnemyBoth2Zero;
                        *(f32*)(self + 0x280) = lbl_805419D0 * JMASCos(*(u16*)(self + 0x276));
                    }
                    if (*(u16*)(self + 0x94) == 1) {
                        *(u16*)(self + 0x94) = 0;
                    }
                    *(f32*)(self + 0x14) = sEnemyBoth2Zero;
                    *(f32*)(self + 0x44) = sEnemyBoth2Zero;
                    if (dist < lbl_805419F8 || *(s32*)(self + 0x174) != 0) {
                        *(u16*)(self + 0x274) = *(u16*)(self + 0x276);
                        (*(JGeometry::TVec3<f32>*)(self + 0xc)).add(*(JGeometry::TVec3<f32>*)(self + 0x27c));
                        Actor_ResolveTerrainCollision(p, 0, 0);
                        if (*(s32*)(self + 0x174) == 0 || *(s32*)(self + 0x244) == 0) {
                            *(u16*)(self + 0x274) = ang + 0x8000;
                            if (actorVecEpsilonEquals2(*(JGeometry::TVec3<f32>*)(self + 0x288),
                                    *(JGeometry::TVec3<f32>*)(self + 0xc), lbl_80541A04 * FLT_EPSILON)) {
                                *(s32*)(self + 0x244) = 2;
                                if (actorRandomInt(lbl_805419D0) != 0) {
                                    *(u16*)(self + 0x274) += 0x2000;
                                } else {
                                    *(u16*)(self + 0x274) -= 0x2000;
                                }
                            }
                            *(u16*)(self + 0x276) = *(u16*)(self + 0x274);
                            *(f32*)(self + 0x27c) = lbl_805419D0 * JMASSin(*(u16*)(self + 0x274));
                            *(f32*)(self + 0x280) = lbl_805419D0;
                        }
                    } else {
                        *(f32*)(self + 0x27c) = sEnemyBoth2Zero;
                        *(f32*)(self + 0x280) = sEnemyBoth2Zero;
                        *(f32*)(self + 0x284) = sEnemyBoth2Zero;
                        *(s32*)(self + 0x230) = 3;
                        Actor_ResolveTerrainCollision(p, 0, 0);
                    }
                }
            }
            break;
        case 5:
        case 6:
        case 7:
            (*(JGeometry::TVec3<f32>*)(self + 0xc)).add(*(JGeometry::TVec3<f32>*)(self + 0x27c));
            Actor_ResolveTerrainCollision(p, 0, 0);
            if (*(s32*)(self + 0x248) <= 0) {
                *(f32*)(self + 0x44) = sEnemyBoth2Zero;
                *(f32*)(self + 0x40) = sEnemyBoth2Zero;
                *(f32*)(self + 0x3c) = sEnemyBoth2Zero;
                *(f32*)(self + 0x284) = sEnemyBoth2Zero;
                *(f32*)(self + 0x280) = sEnemyBoth2Zero;
                *(f32*)(self + 0x27c) = sEnemyBoth2Zero;
                if (*(s32*)(self + 0x230) == 7) {
                    bool done = false;
                    s32 effect1;
                    s32 effect2;
                    if (fn_802DEB58()) {
                        effect1 = 0x45e;
                        effect2 = 0x45f;
                        Actor_PlaySound(p, 0x5003f, 0);
                        done = true;
                    } else if (fn_802DE9A0() == 1) {
                        effect1 = 0x2a9;
                        effect2 = 0x2aa;
                        Actor_PlaySound(p, 0x50040, 0);
                        done = true;
                    } else {
                        *(f32*)(self + 0x23c) += lbl_805419C0;
                        *(f32*)(self + 0x238) -= lbl_80541A08;
                    }
                    if (done == true) {
                        *(f32*)(self + 0x238) = sEnemyBoth2Zero;
                        SpawnParticleEffect(*(s32*)(self + 4), self + 0xc, lbl_805419BC, effect1, -1, 1, 0, 0, 1);
                        SpawnParticleEffect(*(s32*)(self + 4), self + 0xc, lbl_805419BC, effect2, 0, 0, 0, 0, 1);
                    }
                } else if (*(s32*)(self + 0x230) == 6) {
                    SpawnParticleEffect(*(s32*)(self + 4), self + 0xc, lbl_805419BC, 0x3d0, 0, 0, 0, 0, 1);
                    Actor_PlaySound(p, 0x30022, 0);
                }
            }
            if (*(s32*)(self + 0x230) == 5) {
                *(f32*)(self + 0x23c) += lbl_805419C0;
                *(f32*)(self + 0x238) -= lbl_80541A08;
            }
            if (*(f32*)(self + 0x238) < lbl_805419C0) {
                detach__5ActorFv(p);
            }
            break;
        case 8:
            if ((u8)p->v11()) {
                *(s32*)(self + 0x24c) = 0;
                *(s32*)(self + 0x230) = 9;
            }
            break;
        case 9:
            if (*(s32*)(self + 0x24c) <= 0) {
                *(s32*)(self + 0x268) = *(u32*)(self + 0x90) & 3;
                *(s32*)(self + 0x230) = 10;
                *(s32*)(self + 0x24c) = 30;
                Actor_PlayJingle(p, 0x42);
            }
            break;
        case 10:
            if (*(s32*)(self + 0x24c) <= 0) {
                *(s32*)(self + 0x268) = *(u32*)(self + 0x90) & 3;
                *(s32*)(self + 0x230) = 0;
            }
            break;
        }
    } else {
        *(f32*)(self + 0x27c) = sEnemyBoth2Zero;
        *(f32*)(self + 0x280) = sEnemyBoth2Zero;
        if (*(s32*)(self + 0x230) == 4) {
            *(s32*)(self + 0x268) = *(u32*)(self + 0x90) & 3;
            *(s32*)(self + 0x230) = 3;
        }
        Actor_ResolveTerrainCollision(p, 0, 0);
    }

    if ((*(JGeometry::TVec3<f32>*)(self + 0x3c)).squared() > lbl_805419C0) {
        SpawnParticleEffect(*(s32*)(self + 4), self + 0xc, lbl_80541A0C, 0x345, 0, 0, 0, 0, 1);
    }
    if (*(s32*)(self + 0x230) != 8 && *(s32*)(self + 0x230) != 9 && *(s32*)(self + 4) < 8) {
        actorSetLightPos(*(void**)(gGraphicsMgr + 0x24),
            JGeometry::TVec3<f32>(*(f32*)(self + 0xc), *(f32*)(self + 0x10) - *(f32*)(self + 0x14), sEnemyBoth2Zero));
    }
    ++*(s32*)(self + 0x240);
    if (*(s32*)(self + 0x230) == 4 || *(s32*)(self + 0x230) == 7 || *(s32*)(self + 0x230) == 6) {
        if (*(s32*)(self + 0x240) > lbl_804716E0[*(s32*)(self + 0x254)]) {
            ++*(s32*)(self + 0x254);
        }
        if (*(s32*)(self + 0x254) >= 4) {
            *(s32*)(self + 0x254) = 0;
            *(s32*)(self + 0x240) = 0;
        }
    } else {
        if (*(s32*)(self + 0x240) > lbl_804716E0[*(s32*)(self + 0x254)]) {
            ++*(s32*)(self + 0x254);
        }
        if (*(s32*)(self + 0x254) >= 4) {
            *(s32*)(self + 0x254) = 0;
            *(s32*)(self + 0x240) = 0;
        }
    }
    if (*(s32*)(self + 0x244) > 0) --*(s32*)(self + 0x244);
    if (*(s32*)(self + 0x248) > 0) --*(s32*)(self + 0x248);
    if (*(s32*)(self + 0x24c) > 0) --*(s32*)(self + 0x24c);
    if (*(s32*)(self + 0x250) > 0) --*(s32*)(self + 0x250);
}

extern "C" s32 EnemyBoth2_CheckTerrain(Actor* actor, s32 unused, void* cellPos) {
    // Start terrain effects and test which half of a split cell blocks movement.
    EnemyBoth2Actor* enemy = (EnemyBoth2Actor*)actor;
    s32 cellType = (u16)getMapCellType(cellPos);

    if (cellType == 3) {
        enemy->mVel.z = sEnemyBoth2Zero;
        enemy->mVel.y = sEnemyBoth2Zero;
        enemy->mVel.x = sEnemyBoth2Zero;
        enemy->state = EnemyBoth2Actor::Shrink;
        return 0;
    }
    if (cellType == 0xe) {
        if (enemy->state != EnemyBoth2Actor::VariableEffect) {
            enemy->effectTimer = EnemyBoth2Actor::EffectDelay;
            enemy->state = EnemyBoth2Actor::VariableEffect;
        }
        return 0;
    }
    if (cellType == 0xd) {
        if (enemy->state != EnemyBoth2Actor::FixedEffect) {
            enemy->effectTimer = EnemyBoth2Actor::EffectDelay;
            enemy->state = EnemyBoth2Actor::FixedEffect;
        }
        return 0;
    }
    if (cellType != 0 && cellType != 0x27 && cellType != 2 &&
        (cellType != CELL_TOP_HALF || (s32)enemy->mPos.y % CELL_SIZE_PIXELS <= CELL_MIDPOINT) &&
        (cellType != CELL_BOTTOM_HALF || (s32)enemy->mPos.y % CELL_SIZE_PIXELS >= CELL_MIDPOINT) &&
        (cellType != CELL_TOP_HALF_ALT || (s32)enemy->mPos.y % CELL_SIZE_PIXELS <= CELL_MIDPOINT) &&
        (cellType != CELL_BOTTOM_HALF_ALT || (s32)enemy->mPos.y % CELL_SIZE_PIXELS >= CELL_MIDPOINT) &&
        (cellType != CELL_LEFT_HALF || (s32)enemy->mPos.x % CELL_SIZE_PIXELS <= CELL_MIDPOINT) &&
        (cellType != CELL_RIGHT_HALF || (s32)enemy->mPos.x % CELL_SIZE_PIXELS >= CELL_MIDPOINT) &&
        (cellType != CELL_LEFT_HALF_ALT || (s32)enemy->mPos.x % CELL_SIZE_PIXELS <= CELL_MIDPOINT) &&
        (cellType != CELL_RIGHT_HALF_ALT || (s32)enemy->mPos.x % CELL_SIZE_PIXELS >= CELL_MIDPOINT)) {
        return 1;
    }
    return 0;
}

extern "C" u8* gGameContext;
extern const f32 sEnemyBoth2Zero;
extern const f32 lbl_805419BC;
extern const f32 lbl_80541A10;
extern const f32 lbl_80541A14;
extern const f32 lbl_80541A18;
extern const f32 lbl_80541A1C;
extern "C" void detach__5ActorFv(Actor* p);
extern "C" void fn_8031DD28(Actor* p) {
    u8* self = (u8*)p;
    u32 bits;
    u16 mode;

    *(u32*)(self + 0x268) = *(u32*)(self + 0x90) & 3;
    *(s16*)(self + 0x94) = (*(u32*)(self + 0x90) >> 16) & 0xff;
    *(u32*)(self + 0x254) = 0;
    *(u32*)(self + 0x258) = 0;
    *(u32*)(self + 0x25c) = 0;
    *(u32*)(self + 0x260) = 0;
    *(u32*)(self + 0x240) = 0;
    *(u32*)(self + 0x244) = 0;
    *(u32*)(self + 0x248) = 0;
    *(u32*)(self + 0x24c) = 0;
    *(u32*)(self + 0x250) = 0;
    *(u16*)(self + 0x274) = 0;
    *(u16*)(self + 0x276) = *(u16*)(self + 0x274);
    *(u32*)(self + 0x108) = 10000;
    *(s32*)(self + 0x264) = -1;
    *(u32*)(self + 0x98) = 0;
    *(f32*)(self + 0x288) = *(f32*)(self + 0xc);
    *(f32*)(self + 0x28c) = *(f32*)(self + 0x10);
    *(f32*)(self + 0x290) = *(f32*)(self + 0x14);
    *(s32*)(self + 0x260) = 100;
    *(f32*)(self + 0x238) = lbl_805419BC;
    *(f32*)(self + 0x23c) = sEnemyBoth2Zero;
    *(u8*)(self + 0x278) = 0;
    *(u32*)(self + 0x270) = *(u32*)(self + 0x4);
    *(f32*)(self + 0x234) = lbl_80541A10;

    {
        u8* rng = gGameContext;
        *(u32*)(rng + GAME_RNG_SEED) = *(u32*)(rng + GAME_RNG_SEED) * 0x19660d + 0x3c6ef35f;
        bits = (*(u32*)(rng + GAME_RNG_SEED) >> 9) | 0x3f800000;
    }
    *(s32*)(self + 0x25c) = (s32)(lbl_80541A14 * (*(f32*)&bits - lbl_805419BC));

    *(u32*)(self + 0xb0) = 0x2000a;
    *(f32*)(self + 0x29c) = sEnemyBoth2Zero;
    *(f32*)(self + 0x298) = sEnemyBoth2Zero;
    *(f32*)(self + 0x294) = sEnemyBoth2Zero;
    *(u32*)(self + 0x26c) = 0;

    mode = *(u16*)(self + 0x94);
    switch (mode) {
    case 0:
        *(u32*)(self + 0x268) = *(u32*)(self + 0x90) & 3;
        *(u32*)(self + 0x230) = 0;
        *(u8*)(self + 0x278) = 1;
        break;
    case 1:
        *(u32*)(self + 0x268) = *(u32*)(self + 0x90) & 3;
        *(u32*)(self + 0x230) = 4;
        break;
    case 2:
        *(u32*)(self + 0x230) = 8;
        break;
    }

    *(f32*)(self + 0x27c) = sEnemyBoth2Zero;
    *(f32*)(self + 0x280) = sEnemyBoth2Zero;
    *(f32*)(self + 0x284) = sEnemyBoth2Zero;
    *(f32*)(self + 0x3c) = sEnemyBoth2Zero;
    *(f32*)(self + 0x40) = sEnemyBoth2Zero;
    *(f32*)(self + 0x44) = sEnemyBoth2Zero;
    *(u32*)(self + 0xb8) = 1;
    *(f32*)(self + 0x80) = lbl_80541A18;
    *(f32*)(self + 0x84) = lbl_80541A18;
    *(f32*)(self + 0x88) = lbl_80541A1C;
    *(f32*)(self + 0x8c) = lbl_80541A1C;
    *(f32*)(self + 0x60) = lbl_80541A18;
    *(f32*)(self + 0x64) = lbl_80541A18;
    *(f32*)(self + 0x68) = lbl_80541A1C;
    *(f32*)(self + 0x6c) = lbl_80541A1C;

    if (*(gGameContext + 0x7f) == 0) {
        detach__5ActorFv(p);
    } else {
        *(u8*)(self + 0x194) = 1;
    }
}
#include "JSystem/JAudio/JASFakeMatchFSA.h"
