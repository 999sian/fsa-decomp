#include "types.h"
#define JGEOMETRY_VEC2_EXPLICIT_COPY
#include "JSystem/JGeometry/Vec.h"
#include "Game/ItemBase.h"
#define GAME_ACTOR_USE_SDK_VEC
#include "Game/Actor.h"
#include "Game/PlayerForcedMovement.h"

#pragma auto_inline off

#define S32(p, off) (*(s32*)((p) + (off)))
#define U32(p, off) (*(u32*)((p) + (off)))
#define U8(p, off) (*(u8*)((p) + (off)))
#define F32(p, off) (*(f32*)((p) + (off)))
#define VEC(p, off) (*(JGeometry::TVec3<f32>*)((p) + (off)))

static inline bool isAttached(char* p) {
    if (((S32(p, 0xd70) >= 0 && S32(p, 0xd70) < 4) || S32(p, 0xd68) >= 0) && U8(p, 0xd64) == 0)
        return true;
    return false;
}

static inline u8 isCarried(char* p) {
    return U8(p, 0xd64) == 1;
}

static inline u8 isCarriedByPlayer(char* p, u8 flag) {
    if ((u8)(flag == 1) == 1 && S32(p, 0xd70) >= 0 && S32(p, 0xd70) < 4)
        return 1;
    return 0;
}

static inline u8 isCarriedByPlayer(char* p) {
    if (isCarried(p) == 1 && S32(p, 0xd70) >= 0 && S32(p, 0xd70) < 4)
        return 1;
    return 0;
}

extern "C" {
void* GetActorPool();
char* ActorPool_GetByHandle(void*, s32);
u8 fn_801F36D4(char*, s32);
s32 GetLinkedOrOwnPlayerIndex(u32);
bool Player_IsLinked(char*);
s32 Player_GetFormation(char*);
void Player_ReleaseHeld(char*);
void PlayPlayerSound(char*, s32);
u8 Player_RequestState(char*, s32);
void fn_80258BBC(char*);
void fn_80259660(char*);
bool Player_ResetBlockedCarryPosition(char*);
void fn_8025F698(char*, u8);
void Player_CheckDirectionalStateChange(char*);
u8 fn_802604CC(char*);
u8 fn_80260C08(char*);
void fn_80268B3C(char*);
s32 fn_80270A8C(char*);
void fn_8027221C(char*, s32);
void fn_80283D2C(char*);
u8 Player_GetField_0xce8(char*);
u8 Player_GetField_0x454(char*);
u8 fn_80241230(char*);
s32 Actor_CreateByID(void*, u32, u32, void*, u32, s32, s32);
void* GetPlayerPosition(s32);
void Player_InitJumpToTarget(char*);
u16 Map_GetTerrainAtPosition(void*, s32);
s32 GetPlayerRoom(s32);
char* GetAreaManager();
u16 getMapCellType(JGeometry::TVec3<f32>*, s32);
u8 Tile_IsBlockedAt(JGeometry::TVec3<f32>*, s32, s32);
u8 Player_RecordRoomRectHit(char*, JGeometry::TVec3<f32>*, s32);
u8 fn_802412A4(char*);
u8 fn_801F3744(char*, s32);
u8 fn_8022B1F8(char*);
u8 fn_8022AF10();
u8 fn_8022C0A0(s32);
u8 Player_IsEnabled(s32);
u8 IsPlayerCarrying(s32);
u8 Player_IsBeingCarried(s32);
u8 fn_80233DA4(s32);
u8 Players_GetField_0x454(s32);
u8 fn_80236AB4(s32);
u8 fn_802354E4(s32);
u8 fn_8022D894(s32);
s32 GetPlayerFormation(s32);
u8 IsPlayerLinked(s32);
u8 fn_80236B50(s32);
u8 fn_80239C9C(s32, JGeometry::TVec3<f32>*, s32);
u8 fn_802260DC(JGeometry::TVec3<f32>*, s32, s32);
f32 fn_80246F28(char*);
void fn_80231230(s32, s32);
void fn_802312CC(s32, s32);
void fn_802702A4(char*);
u8 Player_CanRequestState(char*, s32);
}
extern const f32 sPlayerProbeZero;
extern const f32 sPlayerProbeTileSize;
extern const f32 sPlayerProbeTwo;
extern JGeometry::TVec3<f32> lbl_8046B400[];
extern char* gGameContext;
extern JGeometry::TVec3<f32> lbl_8046B490[20];
extern JGeometry::TVec3<f32> lbl_8046B580[];
extern const f32 lbl_80540188;
extern const f32 lbl_805401E0;
extern const f32 lbl_80540178;
extern const f32 lbl_8054019C;
extern const f32 lbl_805401A0;
extern const f32 lbl_805401A4;
extern const f32 lbl_805401A8;
extern const f32 lbl_805401AC;
extern const f32 lbl_805401B0;
extern const f32 lbl_805401B4;
extern const f32 lbl_805401B8;
extern const f32 lbl_805401BC;
extern const f32 lbl_805401C0;
extern "C" void fn_801F3708(char*, JGeometry::TVec3<f32>*);

static inline bool canReleaseCarried(char* p, u8 flag) {
    s32 state = S32(p, 0x1244);
    if (state == 0x11 || (u32)(state - 0x12) <= 4 || state == 0x18 || (u32)(state - 0x1b) <= 2)
        goto blocked;
    if (flag == 1 && !isCarriedByPlayer(p, flag) && (u32)(state - 0x20) <= 5)
        goto blocked;
    if (S32(p, 0xd6c) == 'KEY0' && (u32)(state - 0x1e) <= 1)
        goto blocked;
    if (flag != 1)
        goto allowed;
    if (isCarriedByPlayer(p, flag))
        goto allowed;
    if (state == 0x4c)
        goto blocked;
    if (state != 0x4d)
        goto allowed;
blocked:
    return false;
allowed:
    return true;
}

extern "C" s32 fn_8024189C(char*);
extern "C" void fn_80230D80(s32, JGeometry::TVec3<f32>*);
extern "C" s32 GetPlayerCarriedHandle(s32);
extern "C" u8 isSamePlayerGroup(s32, u32);
extern "C" void fn_80230C6C(s32);
extern "C" void Player_WalkWithStick(char*, f32);
extern "C" void Player_UpdateFacing(char*);
extern "C" void Player_GetFormationTarget(char*, JGeometry::TVec3<f32>*);
extern "C" u8 fn_8022C13C(s32);
extern "C" s32 fn_802416C4(char*);
extern "C" u8 fn_8024B24C(char*);
extern "C" u8 Player_IsAttackTriggered(char*);
extern "C" u8 fn_8022C0A0(s32);
extern const f32 lbl_8054017C;
extern const f32 lbl_805401E4;
extern "C" int __float_epsilon[];
extern u8 lbl_8046B790[];
extern "C" f32 lbl_8046B7B0[];

static inline void fn_80263C64_snap(char* p) {
    f32 thr = lbl_8054017C * (*(f32*)__float_epsilon);
    f32 nthr = -thr;
    f32 dx = F32(p, 0x8) - F32(p, 0x14);
    f32 dy = F32(p, 0xc) - F32(p, 0x18);
    f32 dz = F32(p, 0x10) - F32(p, 0x1c);
    if (nthr <= dx && dx <= thr && nthr <= dy && dy <= thr && nthr <= dz && dz <= thr) {
        f32 x = F32(p, 0x368);
        f32 y = F32(p, 0x36c);
        f32 z = F32(p, 0x370);
        if (x * x + y * y + z * z <= thr) {
            U8(p, 0x3f8) = U8(p, 0x3f8) + 1;
            if (U8(p, 0x3f8) >= 0x18) {
                U8(p, 0x3f8) = 0;
            }
        } else {
            U8(p, 0x3f8) = 0;
        }
        U8(p, 0x3f9) = lbl_8046B790[(S32(p, 0x3dc) << 3) + U8(p, 0x3f8) / 3];
        char* e = (char*)lbl_8046B7B0 + U8(p, 0x3f9) * 0x14;
        F32(p, 0x2f4) = F32(e, 0) + F32(p, 0x8);
        F32(p, 0x2f8) = F32(e, 4) + F32(p, 0xc);
        F32(p, 0x2fc) = F32(e, 8) + F32(p, 0x10);
    }
}

extern JGeometry::TVec3<f32> lbl_8046B8FC[];
extern JGeometry::TVec3<f32> lbl_8046B92C[];
extern const f32 lbl_80540158;
extern const f32 lbl_8054015C;
extern const f32 lbl_80540160;
extern const f32 lbl_80540164;
extern const f32 lbl_80540168;

// Checks the player's next position (+0x2f4) against the map and, if it is blocked (a solid tile
// that isn't one of the passable cell types, a room-rect hit, or the carrier actor refusing it),
// snaps it back to the current position (+0x8) and returns true. When the player is carried from
// the GBA area (room 8) by a TV-screen player, the position is first shifted between the two
// screens' area origins.
extern "C" bool Player_ResetBlockedCarryPosition(char* player) {
    u8 carriedByPlayer = isCarriedByPlayer(player);
    if (carriedByPlayer && S32(player, 0x3b4) == 8 && GetPlayerRoom(S32(player, 0xd70)) < 8) {
        JGeometry::TVec3<f32> pos = VEC(player, 0x2f4);
        s32 carrierRoom = GetPlayerRoom(S32(player, 0xd70));
        char* carrierOrigin = GetAreaManager();
        if (carrierRoom < 8)
            carrierOrigin += 0xcc;
        else
            carrierOrigin += 0xdc;
        f32 carrierX = F32(carrierOrigin, 0);
        f32 carrierY = F32(carrierOrigin, 4);
        s32 ownRoom = S32(player, 0x3b4);
        char* ownOrigin = GetAreaManager();
        if (ownRoom < 8)
            ownOrigin += 0xcc;
        else
            ownOrigin += 0xdc;
        f32 ownX = F32(ownOrigin, 0);
        f32 ownY = F32(ownOrigin, 4);
        pos.x += carrierX - ownX;
        pos.y += carrierY - ownY;
        u16 cellType = getMapCellType(&pos, GetPlayerRoom(S32(player, 0xd70)));
        if ((Tile_IsBlockedAt(&pos, GetPlayerRoom(S32(player, 0xd70)), 1) && cellType != 0xe && cellType != 0x39 && cellType != 0xd) ||
            Player_RecordRoomRectHit(player, &pos, GetPlayerRoom(S32(player, 0xd70)))) {
            F32(player, 0x2f4) = F32(player, 0x8);
            F32(player, 0x2f8) = F32(player, 0xc);
            return true;
        }
    } else {
        u16 cellType = getMapCellType(&VEC(player, 0x2f4), S32(player, 0x3b4));
        u8 carried = isCarriedByPlayer(player);
        if (carried) {
            if ((Tile_IsBlockedAt(&VEC(player, 0x2f4), S32(player, 0x3b4), 1) && cellType != 0xe && cellType != 0x39 && cellType != 0xd) ||
                Player_RecordRoomRectHit(player, &VEC(player, 0x2f4), S32(player, 0x3b4))) {
                F32(player, 0x2f4) = F32(player, 0x8);
                F32(player, 0x2f8) = F32(player, 0xc);
                return true;
            }
        } else {
            char* carrier = ActorPool_GetByHandle(GetActorPool(), S32(player, 0xd68));
            if (carrier && ((ItemBase*)carrier)->v17(S32(player, 0x3b4), (f32*)&VEC(player, 0x2f4))) {
                F32(player, 0x2f4) = F32(player, 0x8);
                F32(player, 0x2f8) = F32(player, 0xc);
                return true;
            }
        }
    }
    return false;
}

extern "C" bool fn_8025EDD4(char* p, s32 id, const JGeometry::TVec3<f32>* pos) {
    if (S32(p, 0xd68) == id) {
        S32(p, 0xd68) = -1;
        VEC(p, 0xd78) = *pos;
        return true;
    }
    return false;
}

extern "C" void fn_8025EE0C(char* p, s32 id, const JGeometry::TVec3<f32>* pos) {
    if (S32(p, 0xd68) == id) {
        f32 x = pos->x;
        f32 y = pos->y;
        f32 z = pos->z;
        F32(p, 0x300) = x;
        F32(p, 0x304) = y;
        F32(p, 0x308) = z;
    }
}

extern "C" bool fn_8025EE34(char* p, s32 id) {
    return S32(p, 0xd68) == id;
}

extern "C" bool fn_8025EE48(char* p, s32 id) {
    struct Local {
        static inline bool isOne(char* p) { return U8(p, 0xd64) == 1; }
        static inline u8 isBusy(char* p) { u8 r = isOne(p); return r; }
    };
    bool ng;
    if ((u8)fn_80270A8C(p))
        return false;
    u8 e = Local::isBusy(p);
    if (e)
        return false;
    if (((S32(p, 0xd70) >= 0 && S32(p, 0xd70) < 4) || S32(p, 0xd68) >= 0) && U8(p, 0xd64) == 0)
        ng = true;
    else
        ng = false;
    if (ng)
        return false;
    if (Player_GetField_0xce8(p))
        return false;
    if (fn_80241230(p))
        return false;
    if (Player_GetField_0x454(p))
        return false;
    if (S32(p, 0xd68) < 0 && Player_RequestState(p, 0x19)) {
        S32(p, 0xd68) = id;
        return true;
    }
    return false;
}

extern "C" bool fn_8025EF68(char* p, s32 id) {
    if (S32(p, 0xd88) == id)
        return true;
    if (S32(p, 0xd88) >= 0)
        return false;
    char* actor = ActorPool_GetByHandle(GetActorPool(), id);
    if (actor) {
        if (fn_801F36D4(actor, S32(p, 4))) {
            S32(p, 0xd88) = id;
            return true;
        }
        return false;
    }
    return false;
}

#pragma opt_propagation off
// Makes the player pick up the actor `handle`. With queueIfBusy, a player who is already carrying or
// busy remembers the actor as the next pickup instead; otherwise the player must be free to lift it.
extern "C" bool Player_TryPickUpActor(char* p, s32 handle, u8 overhead, u8 queueIfBusy) {
    char* actor;
    bool carrying;
    u8 canLift;
    if (queueIfBusy == 0) {
        goto checkFree;
    }
    carrying = U8(p, 0xd64) == 1;
    if (carrying) {
        goto queue;
    }
    canLift = isAttached(p);
    if (canLift) {
        goto queue;
    }
    if ((u8)fn_80241230(p)) {
        goto queue;
    }
    if (!(u8)fn_802412A4(p)) {
        goto pickUp;
    }
queue:
    if (S32(p, 0xd88) != handle && S32(p, 0xd88) < 0) {
        actor = ActorPool_GetByHandle(GetActorPool(), handle);
        if (actor != 0 && fn_801F36D4(actor, S32(p, 4))) {
            S32(p, 0xd88) = handle;
        }
    }
    return true;
checkFree:
    if ((u8)fn_80270A8C(p)) {
        canLift = 0;
        goto decided;
    }
    carrying = U8(p, 0xd64) == 1;
    if (carrying) {
        canLift = 0;
        goto decided;
    }
    canLift = isAttached(p);
    if (canLift) {
        canLift = 0;
        goto decided;
    }
    if ((u8)Player_GetField_0xce8(p)) {
        canLift = 0;
        goto decided;
    }
    if ((u8)fn_80241230(p)) {
        canLift = 0;
        goto decided;
    }
    if ((u8)fn_802412A4(p)) {
        canLift = 0;
        goto decided;
    }
    if ((u8)Player_GetField_0x454(p)) {
        canLift = 0;
        goto decided;
    }
    if (F32(p, 0x10) > sPlayerProbeZero) {
        canLift = 0;
        goto decided;
    }
    if (S32(p, 0xd88) < 0 && Player_IsLinked(p) && Player_GetFormation(p) == 5) {
        canLift = 0;
        goto decided;
    }
    canLift = 1;
decided:
    if (!canLift) return false;
pickUp:
    actor = ActorPool_GetByHandle(GetActorPool(), handle);
    if (actor != 0) {
        char* player = p;
        s32 state = 0x12;
        if (overhead) state = 0x11;
        if (Player_RequestState(player, state)) {
        S32(p, 0xd88) = -1;
        U32(p, 0xd6c) = U32(actor, 0x1a0);
        VEC(p, 0x2f4) = VEC(actor, 0xc);
        U8(p, 0xd64) = 1;
        S32(p, 0xd68) = handle;
        fn_801F3744(actor, S32(p, 4));
        S32(p, 0xd74) = 3;
        U8(p, 0x1174) = 1;
        PlayPlayerSound(p, 0x20022);
        return true;
    }
    }
    return false;
}
#pragma opt_propagation reset
extern "C" bool fn_8025F2CC(char* p) {
    struct Local {
        static inline bool isD64(char* p) { return U8(p, 0xd64) == 1; }
        static inline u8 isCarry(char* p) { u8 r = isD64(p); return r; }
    };
    bool bVar1;
    if ((u8)fn_80270A8C(p) != 0) {
        return false;
    }
    u8 e = Local::isCarry(p);
    if (e) {
        return false;
    }
    if (!(((S32(p, 0xd70) < 0 || S32(p, 0xd70) >= 4) && S32(p, 0xd68) < 0) || U8(p, 0xd64) != 0)) {
        bVar1 = true;
    } else {
        bVar1 = false;
    }
    if (bVar1) {
        return false;
    }
    if (Player_GetField_0xce8(p) != 0) {
        return false;
    }
    if (fn_80241230(p) != 0) {
        return false;
    }
    if (fn_802412A4(p) != 0) {
        return false;
    }
    if (Player_GetField_0x454(p) != 0) {
        return false;
    }
    if (F32(p, 0x10) > sPlayerProbeZero) {
        return false;
    }
    if (S32(p, 0xd88) < 0 && Player_IsLinked(p) && Player_GetFormation(p) == 5) {
        return false;
    }
    return true;
}

extern "C" bool fn_8025F418(char* p) {
    if (S32(p, 0xd70) >= 0 && S32(p, 0xd70) < 4 && U8(p, 0xd64) == 0)
        return true;
    return false;
}

extern "C" bool Player_HasCarryAttachment(char* p) {
    if (((S32(p, 0xd70) >= 0 && S32(p, 0xd70) < 4) || S32(p, 0xd68) >= 0) && U8(p, 0xd64) == 0)
        return true;
    return false;
}

extern "C" bool fn_8025F484(const char* p) {
    if ((u8)(*(const u8*)(p + 0xd64) == 1) == 1) {
        s32 id = *(const s32*)(p + 0xd68);
        if (id >= 0) {
            char* actor = ActorPool_GetByHandle(GetActorPool(), id);
            if (actor && S32(actor, 0x1a4) > 0)
                return true;
            return false;
        }
    }
    return false;
}

extern "C" bool fn_8025F500(char* p) {
    if ((u8)(U8(p, 0xd64) == 1) == 1 && S32(p, 0xd68) >= 0)
        return true;
    return false;
}

extern "C" s32 fn_8025F534(char* p) {
    if (U8(p, 0xd64) != 1) {
        s32 id = S32(p, 0xd70);
        if (id >= 0 && id < 4)
            return id;
    }
    return -1;
}

extern "C" s32 fn_8025F55C(char* p) {
    if ((u8)(U8(p, 0xd64) == 1) == 1) {
        s32 id = S32(p, 0xd70);
        if (id >= 0 && id < 4)
            return id;
    }
    return -1;
}

extern "C" bool fn_8025F590(char* p) {
    if ((u8)(U8(p, 0xd64) == 1) == 1 && S32(p, 0xd70) >= 0 && S32(p, 0xd70) < 4)
        return true;
    return false;
}

extern "C" void fn_8025F5CC(char* p) {
    if (U8(p, 0xd64) != 0) {
        s32 id = S32(p, 0xd68);
        if (id >= 0) {
            char* actor = ActorPool_GetByHandle(GetActorPool(), id);
            if (actor) {
                actor[0x11c] = 0;
                U32(p, 0xd6c) = 'NULL';
                p[0xd64] = 0;
                S32(p, 0xd68) = -1;
            }
        }
    }
}

extern "C" u32 Player_GetCarriedType(char* p) {
    if (U8(p, 0xd64) == 1)
        return U32(p, 0xd6c);
    return 'NULL';
}

extern "C" s32 Player_GetCarriedHandle(char* p) {
    if (U8(p, 0xd64) == 1)
        return S32(p, 0xd68);
    return -1;
}

extern "C" int Player_IsCarrying(char* p) {
    return (u8)(U8(p, 0xd64) == 1);
}

#pragma opt_common_subs off
// Release a carried player or actor and propagate the release to eligible linked players.
extern "C" void fn_8025F698(char* player, u8 checkCanRelease) {
    u8 carryState = U8(player, 0xd64);
    if (carryState == 0)
        return;
    if (checkCanRelease && !canReleaseCarried(player, carryState))
        return;
    u8 notifyLinkedPlayers = 1;
    if (U32(player, 0xd6c) == 'NULL')
        notifyLinkedPlayers = 0;
    if (isCarriedByPlayer(player, carryState)) {
        JGeometry::TVec3<f32> releaseVelocity;
        JGeometry::TVec3<f32> probeStep;
        probeStep.set(lbl_8046B8FC[S32(player, 0x3dc)]);
        probeStep.scale(sPlayerProbeTileSize);
        s32 playerState = S32(player, 0x1244);
        if (playerState == 0x1e || playerState == 0x32 || fn_8024189C(player) <= 0) {
            releaseVelocity.x = sPlayerProbeZero;
            releaseVelocity.y = sPlayerProbeZero;
            releaseVelocity.z = sPlayerProbeZero;
        } else {
            JGeometry::TVec3<f32> probePosition = *(JGeometry::TVec3<f32>*)GetPlayerPosition(S32(player, 0xd70));
            s32 matchingTiles = 0;
            for (s32 i = 0; i < 3; i++) {
                probePosition += probeStep;
                u16 tileKind = getMapCellType(&probePosition, GetPlayerRoom(S32(player, 0xd70)));
                if (tileKind == 3 || tileKind == 0xe || tileKind == 0x3a)
                    matchingTiles++;
            }
            releaseVelocity.set(lbl_8046B8FC[S32(player, 0x3dc)]);
            if (matchingTiles >= 2) {
                s32 facing = S32(player, 0x3dc);
                if (facing == 0 || facing == 1) {
                    probePosition.x = (s32)probePosition.x / 16 * 16 + 8;
                } else {
                    probePosition.y = (s32)probePosition.y / 16 * 16 + 8;
                }
                JGeometry::TVec3<f32> displacement = probePosition - *(JGeometry::TVec3<f32>*)GetPlayerPosition(S32(player, 0xd70));
                releaseVelocity.set(displacement);
                releaseVelocity.scale(lbl_80540158);
            } else {
                releaseVelocity.scale(lbl_8054015C);
            }
        }
        fn_80230D80(S32(player, 0xd70), &releaseVelocity);
        S32(player, 0xd70) = -1;
        PlayPlayerSound(player, 0x20014);
    } else {
        char* actor = ActorPool_GetByHandle(GetActorPool(), S32(player, 0xd68));
        if (actor) {
            JGeometry::TVec3<f32> throwVelocity;
            throwVelocity.set(lbl_8046B92C[S32(player, 0x3dc)]);
            u32 actorId = U32(actor, 0x1a0);
            if (actorId == 'CRTL' || actorId == 'BMTY') {
                throwVelocity *= lbl_80540160;
            } else if (actorId == 'GRAS') {
                throwVelocity *= lbl_80540164;
            } else if (S32(actor, 0x1a4) == 0) {
                throwVelocity *= lbl_80540168;
            } else {
                throwVelocity *= lbl_80540164;
            }
            fn_801F3708(actor, &throwVelocity);
            PlayPlayerSound(player, 0x20014);
        }
        S32(player, 0xd68) = -1;
    }
    player[0xd64] = 0;
    U32(player, 0xd6c) = 'NULL';
    S32(player, 0xd74) = 3;
    if (notifyLinkedPlayers == 1 && Player_GetFormation(player) != 4 && (U8(gGameContext, 0x82) & (u8)(1 << S32(player, 4)))) {
        for (s32 i = 0; i < 4; i++) {
            if (isSamePlayerGroup(S32(player, 4), i) && i != S32(player, 4)) {
                char* linkedCarriedActor = ActorPool_GetByHandle(GetActorPool(), GetPlayerCarriedHandle(i));
                if (linkedCarriedActor && S32(linkedCarriedActor, 0x1a4) <= 0)
                    fn_80230C6C(i);
            }
        }
    }
}
#pragma opt_common_subs reset

#pragma opt_common_subs off
extern "C" bool fn_8025FCC8(char* p) {
    s32 state = S32(p, 0x1244);
    if (state == 0x11 || (u32)(state - 0x12) <= 4 || state == 0x18 || (u32)(state - 0x1b) <= 2)
        goto blocked;
    u8 flag = U8(p, 0xd64);
    switch ((u8)(flag == 1)) {
    case 0: break;
    default:
        if (!isCarriedByPlayer(p, flag) && (u32)(state - 0x20) <= 5) goto blocked;
        break;
    }
    if (S32(p, 0xd6c) == 0x4b455930 && (u32)(state - 0x1e) <= 1)
        goto blocked;
    if (flag != 1) goto allowed;
    if (isCarriedByPlayer(p, flag)) goto allowed;
    if (state == 0x4c) goto blocked;
    if (state != 0x4d) goto allowed;
blocked:
    return false;
allowed:
    return true;
}
#pragma opt_common_subs reset
extern "C" char* GetPlayerPos(s32);
extern "C" s32 GetPlayerRoom(s32);
extern "C" char* GetAreaManager();
extern "C" bool fn_8025FDD0(char* p, const JGeometry::TVec3<f32>* v) {
    *(JGeometry::TVec3<f32>*)(p + 0x8) = *(JGeometry::TVec3<f32>*)GetPlayerPos(S32(p, 0xd70));
    s32 idx = GetPlayerRoom(S32(p, 0xd70));
    char* r = GetAreaManager();
    f32* o = idx < 8 ? (f32*)(r + 0xcc) : (f32*)(r + 0xdc);
    f32 ox = o[0];
    f32 oy = o[1];
    s32 idx2 = S32(p, 0x3b4);
    r = GetAreaManager();
    o = idx2 < 8 ? (f32*)(r + 0xcc) : (f32*)(r + 0xdc);
    f32 x = o[0];
    f32 y = o[1];
    F32(p, 0x8) += x - ox;
    F32(p, 0xc) += y - oy;
    S32(p, 0xd70) = -1;
    S32(p, 0xd58) = 5;
    *(JGeometry::TVec3<f32>*)(p + 0xd78) = *v;
    return true;
}

extern "C" bool fn_8025FEDC(char* p) {
    u8 attached;
    if (((S32(p, 0xd70) >= 0 && S32(p, 0xd70) < 4) || S32(p, 0xd68) >= 0) && U8(p, 0xd64) == 0)
        attached = true;
    else
        attached = false;
    if (!attached)
        return false;
    Player_RequestState(p, 0);
    f32 height = sPlayerProbeZero;
    S32(p, 0xd70) = -1;
    bool ok = true;
    S32(p, 0xd68) = -1;
    F32(p, 0x10) = height;
    return ok;
}

extern "C" bool fn_8025FF70(char* p) {
    u8 carrying;
    if ((u8)(U8(p, 0xd64) == 1) == 1 && S32(p, 0xd70) >= 0 && S32(p, 0xd70) < 4)
        carrying = true;
    else
        carrying = false;
    if (!carrying)
        return false;
    Player_RequestState(p, 0);
    p[0xd64] = 0;
    S32(p, 0xd70) = -1;
    U32(p, 0xd6c) = 'NULL';
    return true;
}

extern "C" void fn_8026000C(char* p) {
    fn_8025F698(p, 0);
    Player_RequestState(p, 0);
}

extern "C" bool fn_80260048(char* p, s32 id) {
    if (!(u8)fn_80270A8C(p))
        return false;
    S32(p, 0xd70) = id;
    Player_ReleaseHeld(p);
    return true;
}

s32 GetPlayerRoom(u32);
s32 Player_GetLinkTargetIndex(char*);
void fn_80233F78(s32);
extern "C" u8 Player_IsInSameGroup(char*, s32);
extern "C" u8 fn_802600A0(char* p, u32 id) {
    if ((u8)fn_80270A8C(p)) {
        return 0;
    }
    if ((U8(gGameContext, 0x82) & (u8)(1 << S32(p, 4))) == 0 && !isSamePlayerGroup(S32(p, 4), id) &&
        (U8(gGameContext, 0x7e) == 0 || Player_GetFormation(p) != 4) &&
        (GetPlayerRoom(id) != 8 || S32(p, 0x3b4) >= 8)) {
        S32(p, 0xd60) = GetLinkedOrOwnPlayerIndex(id);
        S32(p, 0x11ec) = GetLinkedOrOwnPlayerIndex(id);
        Actor_CreateByID(GetActorPool(), 'TSNO', S32(p, 0x3b4), p + 8, (id & 3) | (S32(p, 4) << 2), -1, id);
        if ((s32)id > S32(p, 4)) {
            fn_80233F78(Player_GetLinkTargetIndex(p));
        }
    } else if (Player_RequestState(p, 0x19)) {
        S32(p, 0xd70) = id;
        if (Player_GetFormation(p) != 4) {
            for (s32 i = 0; i < 4; i++) {
                if (Player_IsInSameGroup(p, i) && i != S32(p, 4)) {
                    fn_80230C6C(i);
                }
            }
        }
    } else {
        return 0;
    }
    Player_ReleaseHeld(p);
    return 1;
}

extern JGeometry::TVec3<f32> sPlayerGroundProbeOffsets[];
extern JGeometry::TVec3<f32> sPlayerOppositeProbeOffsets[];
extern "C" u8 fn_8022BF68(s32);
extern "C" u8 fn_8022C004(s32);
extern "C" u8 fn_8022B244(char*);
extern "C" u8 fn_80272B4C(char*, JGeometry::TVec3<f32>);
extern "C" u8 fn_8025190C(char*, s32);
extern "C" u8 fn_802517F8(char*, s32);
extern "C" u8 fn_8025197C(char*, s32);
static inline u8 playerRoomFlag(const s32 room) {
    u8* table = (u8*)GetAreaManager() + 0x10000;
    return table[room + 0x31df];
}
#pragma opt_common_subs on
/* Check opposite sides of the player for obstacles before requesting a state change. */
extern "C" void Player_CheckDirectionalStateChange(char* player) {
    JGeometry::TVec3<f32>* groundOffset = &sPlayerGroundProbeOffsets[S32(player, 0x3dc)];
    JGeometry::TVec3<f32> groundProbe;
    groundProbe.x = groundOffset->x;
    groundProbe.y = groundOffset->y;
    groundProbe.z = groundOffset->z;
    groundProbe += VEC(player, 8);
    groundProbe.z = sPlayerProbeZero;

    JGeometry::TVec3<f32>* oppositeOffset = &sPlayerOppositeProbeOffsets[S32(player, 0x3dc)];
    JGeometry::TVec3<f32> oppositeProbe;
    oppositeProbe.x = oppositeOffset->x;
    oppositeProbe.y = oppositeOffset->y;
    oppositeProbe.z = oppositeOffset->z;
    oppositeProbe.add(VEC(player, 8));

    if (U8(player, 0x1174) == 0 && U8(player, 0xd64) == 0 && S32(player, 0xd74) == 0) {
        if (fn_8022BF68(S32(player, 4))) {
            if (!Tile_IsBlockedAt(&oppositeProbe, S32(player, 0x3b4), 1) &&
                !Player_RecordRoomRectHit(player, &oppositeProbe, S32(player, 0x3b4)) &&
                !fn_8024B24C(player) &&
                (Tile_IsBlockedAt(&groundProbe, S32(player, 0x3b4), 1) || fn_80272B4C(player, groundProbe))) {
                Player_RequestState(player, 0x1a);
            } else if (sPlayerProbeZero == fn_80246F28(player)) {
                if (!((u8(*)())fn_8022B1F8)() && Player_RequestState(player, 0x11)) {
                    U8(player, 0xd64) = 1;
                    S32(player, 0xd68) = -1;
                    U32(player, 0xd6c) = 'NULL';
                }
            } else if (!((u8(*)())fn_8022B244)() || fn_802416C4(player) == 5) {
                Player_RequestState(player, 0x4f);
            }
        } else if (S32(player, 0x1240) == 0x4f && fn_8022C004(S32(player, 4)) && !fn_8024B24C(player)) {
            if (playerRoomFlag(S32(player, 0x3b4))) {
                if (fn_8025190C(player, 1) || fn_802517F8(player, 0)) {
                    Player_RequestState(player, 0x1a);
                }
            } else if (fn_8025197C(player, 1)) {
                Player_RequestState(player, 0x1a);
            }
        }
    }
}
#pragma opt_common_subs reset
extern JGeometry::TVec3<f32> lbl_8046B86C[];

static inline char* carryRoomOrigin(s32 room)
{
    char* mgr = GetAreaManager();
    if (room < 8) return mgr + 0xcc;
    return mgr + 0xdc;
}
static inline u8 carryPointOverlaps(s32 player, s32 room, const JGeometry::TVec3f& base)
{
    f32 bounds[4];
    bounds[0] = base.x; bounds[1] = base.y;
    bounds[2] = base.x; bounds[3] = base.y;
    return fn_80239C9C(player, (JGeometry::TVec3f*)bounds, room);
}
#pragma opt_propagation off
static inline JGeometry::TVec2f carryAdd(const JGeometry::TVec2f& a, const JGeometry::TVec2f& b)
{
    JGeometry::TVec2f v(a);
    v.x += b.x;
    v.y += b.y;
    return v;
}
static inline JGeometry::TVec2f carrySub(const JGeometry::TVec2f& a, const JGeometry::TVec2f& b)
{
    JGeometry::TVec2f v(a);
    v.x -= b.x;
    v.y -= b.y;
    return v;
}
#pragma opt_propagation reset
extern "C" u8 fn_802604CC(char* p) {
    if (fn_8022B1F8(p)) return 0;
    if (fn_8022AF10()) return 0;
    if (Player_GetFormation(p) != 4 && Player_IsLinked(p)) return 0;
    if (U8(gGameContext, 0x7e) == 0 && Player_GetFormation(p) != 4) return 0;
    if (fn_8022C0A0(S32(p, 4))) {
        JGeometry::TVec3<f32> base;
        base.set(lbl_8046B86C[S32(p, 0x3dc)]);
        base += VEC(p, 8);
        base.z = sPlayerProbeZero;
        for (s32 i = 0; i < 4; i++) {
            if (i == S32(p, 4) || !Player_IsEnabled(i) || IsPlayerCarrying(i) || Player_IsBeingCarried(i) ||
                fn_80233DA4(i) || Players_GetField_0x454(i) || fn_80236AB4(i) || fn_802354E4(i) || fn_8022D894(i)) continue;
            if (S32(p, 0x3b4) == 8 && GetPlayerRoom(i) < 8 && GetPlayerFormation(i) != 4 && IsPlayerLinked(i)) continue;
            if (Player_GetFormation(p) != 4 && isSamePlayerGroup(S32(p, 4), i) && fn_80246F28(p) > sPlayerProbeZero) continue;
            char* a = carryRoomOrigin(GetPlayerRoom(i));
            char* b = carryRoomOrigin(S32(p, 0x3b4));
            JGeometry::TVec2f v = (*(JGeometry::TVec2f*)(p + 8) - *(JGeometry::TVec2f*)b) + *(JGeometry::TVec2f*)a;
            if ((fn_802260DC((JGeometry::TVec3f*)&v, GetPlayerRoom(i), 1) ||
                 Player_RecordRoomRectHit(p, (JGeometry::TVec3f*)&v, GetPlayerRoom(i))) &&
                Map_GetTerrainAtPosition(&v, GetPlayerRoom(i)) != 0x20) continue;
            a = carryRoomOrigin(GetPlayerRoom(i));
            char* target = (char*)GetPlayerPosition(i);
            b = carryRoomOrigin(S32(p, 0x3b4));
            JGeometry::TVec2f mid = (*(JGeometry::TVec2f*)(p + 8) - *(JGeometry::TVec2f*)b + *(JGeometry::TVec2f*)target) - *(JGeometry::TVec2f*)a;
            mid.scale(0.5f);
            f32 x = mid.x;
            f32 y = mid.y;
            a = carryRoomOrigin(GetPlayerRoom(i));
            v = mid + *(JGeometry::TVec2f*)a;
            if ((fn_802260DC((JGeometry::TVec3f*)&v, GetPlayerRoom(i), 1) ||
                 Player_RecordRoomRectHit(p, (JGeometry::TVec3f*)&v, GetPlayerRoom(i))) &&
                Map_GetTerrainAtPosition(&v, GetPlayerRoom(i)) != 0x20) continue;
            s32 ownRoom = S32(p, 0x3b4);
            if (ownRoom != GetPlayerRoom(i)) {
                b = carryRoomOrigin(S32(p, 0x3b4));
                v = mid + *(JGeometry::TVec2f*)b;
                if ((fn_802260DC((JGeometry::TVec3f*)&v, S32(p, 0x3b4), 1) ||
                     Player_RecordRoomRectHit(p, (JGeometry::TVec3f*)&v, S32(p, 0x3b4))) &&
                    Map_GetTerrainAtPosition(&v, GetPlayerRoom(i)) != 0x20) continue;
            }
            if (!carryPointOverlaps(i, S32(p, 0x3b4), base)) continue;
            if ((U8(gGameContext, 0x82) & (u8)(1 << i)) ||
                isSamePlayerGroup(S32(p, 4), i) ||
                (U8(gGameContext, 0x7e) && GetPlayerFormation(i) == 4) ||
                (S32(p, 0x3b4) == 8 && GetPlayerRoom(i) < 8)) {
                if (!fn_80236B50(i) && !Player_CanRequestState(p, 0x19)) continue;
                if (!Player_RequestState(p, 0x11)) continue;
                if (fn_80236B50(i)) fn_80231230(i, S32(p, 4));
                else fn_802312CC(i, S32(p, 4));
                VEC(p, 0x2f4) = base;
                U8(p, 0xd64) = 1;
                S32(p, 0xd70) = i;
                U32(p, 0xd6c) = 'PLAY';
                PlayPlayerSound(p, 0x20022);
                fn_802702A4(p);
                return 1;
            } else {
                if (fn_80236B50(i)) {
                    if (Player_RequestState(p, 0x11)) {
                        fn_80231230(i, S32(p, 4));
                        VEC(p, 0x2f4) = base;
                        U8(p, 0xd64) = 1;
                        S32(p, 0xd70) = i;
                        U32(p, 0xd6c) = 'PLAY';
                        PlayPlayerSound(p, 0x20022);
                        fn_802702A4(p);
                    }
                } else fn_802312CC(i, S32(p, 4));
                return 1;
            }
        }
    }
    return 0;
}

extern JGeometry::TVec3<f32> lbl_8046B83C[];
extern "C" u8 fn_8022C1D8(s32);
extern "C" u8 fn_802A01F0(char*, JGeometry::TVec3<f32>*, s32, s32);
extern "C" s32 fn_802A02A8(char*, JGeometry::TVec3<f32>*, s32, s32);
extern "C" u32 fn_80226AE0(JGeometry::TVec3<f32>*, s32);
extern "C" u8 fn_8029E888(char*, JGeometry::TVec3<f32>*, s32, s32);
extern "C" f32 fn_80247330(char*);
extern "C" f32 fn_8024712C(char*);
extern "C" u8 fn_802D6AC4(char*, s32);
extern "C" void fn_802D6B24(char*, s32, u8);
extern char* lbl_8053AC98;
static inline u8 carryRoomFlag(const s32 room) {
    u8* table = (u8*)GetAreaManager() + 0x10000;
    return table[room + 0x31df];
}
static inline u8 carryCheckOffsetTile(s32 player, s32 room, f32 x, f32 y, f32 z) {
    JGeometry::TVec3<f32> pos(x, y, z);
    return fn_8029E888(lbl_8053AC98, &pos, player, room);
}

extern "C" u8 fn_80260C08(char* p) {
    u32 r29;
    s32 r30;
    if (fn_8022B1F8(p))
        return 0;
    if (!Player_CanRequestState(p, 0x11))
        return 0;
    JGeometry::TVec3<f32>* tp = &lbl_8046B83C[S32(p, 0x3dc)];
    JGeometry::TVec3<f32> v;
    v.x = tp->x;
    v.y = tp->y;
    v.z = tp->z;
    v += VEC(p, 0x8);
    v.z = sPlayerProbeZero;
    if (fn_8022C1D8(S32(p, 0x4)) || fn_8022C0A0(S32(p, 0x4))) {
        if (carryRoomFlag(S32(p, 0x3b4)) != 0) {
            if (S32(p, 0x3dc) == 3 || S32(p, 0x3dc) == 1 || S32(p, 0x3dc) == 0) {
                if (fn_8029E888(lbl_8053AC98, &v, S32(p, 0x4), S32(p, 0x3b4)) == 1)
                    return 1;
            }
        } else if (S32(p, 0x3dc) == 3) {
            if (fn_80247330(p) < sPlayerProbeZero) {
                if (carryCheckOffsetTile(S32(p, 0x4), S32(p, 0x3b4), v.x - sPlayerProbeTileSize, v.y, v.z) == 1)
                    return 1;
            } else if (fn_80247330(p) > sPlayerProbeZero) {
                if (carryCheckOffsetTile(S32(p, 0x4), S32(p, 0x3b4), sPlayerProbeTileSize + v.x, v.y, v.z) == 1)
                    return 1;
            }
            if (fn_8029E888(lbl_8053AC98, &v, S32(p, 0x4), S32(p, 0x3b4)) == 1)
                return 1;
        } else if (S32(p, 0x3dc) == 1 || S32(p, 0x3dc) == 0) {
            if (fn_8024712C(p) > sPlayerProbeZero) {
                if (carryCheckOffsetTile(S32(p, 0x4), S32(p, 0x3b4), v.x, v.y - sPlayerProbeTileSize, v.z) == 1)
                    return 1;
            }
        }
    }
    if (fn_8022C1D8(S32(p, 0x4)) && fn_802A01F0(lbl_8053AC98, &v, S32(p, 0x4), S32(p, 0x3b4)))
        return 1;
    if (!fn_8022C0A0(S32(p, 0x4)))
        goto done;
    r30 = fn_802A02A8(lbl_8053AC98, &v, S32(p, 0x4), S32(p, 0x3b4));
    r29 = fn_80226AE0(&v, S32(p, 0x3b4));
    switch (r30) {
    case 0:
    case 1:
    case 2:
    case 3: {
        s32 act;
        if (r30 == 3) {
            if (!fn_802D6AC4(GetAreaManager(), r29)) {
                act = Actor_CreateByID(GetActorPool(), 0x47524153, S32(p, 0x3b4), &v, 3, -1, S32(p, 0x4));
                fn_802D6B24(GetAreaManager(), r29, 1);
            } else {
                act = Actor_CreateByID(GetActorPool(), 0x47524153, S32(p, 0x3b4), &v, 4, -1, S32(p, 0x4));
            }
        } else {
            act = Actor_CreateByID(GetActorPool(), 0x47524153, S32(p, 0x3b4), &v, r30, -1, S32(p, 0x4));
        }
        r30 = (s32)ActorPool_GetByHandle(GetActorPool(), act);
        if (r30 && Player_RequestState(p, 0x11)) {
            S32(p, 0xd6c) = 0x47524153;
            VEC(p, 0x2f4) = v;
            U8(p, 0xd64) = 1;
            S32(p, 0xd68) = act;
            fn_801F3744((char*)r30, S32(p, 0x4));
        }
        return 1;
    }
    case 5: {
        r30 = Actor_CreateByID(GetActorPool(), 0x53544f4e, S32(p, 0x3b4), &v, 0, -1, S32(p, 0x4));
        r29 = (u32)ActorPool_GetByHandle(GetActorPool(), r30);
        if (r29 && Player_RequestState(p, 0x11)) {
            S32(p, 0xd6c) = 0x53544f4e;
            VEC(p, 0x2f4) = v;
            U8(p, 0xd64) = 1;
            S32(p, 0xd68) = r30;
            fn_801F3744((char*)r29, S32(p, 0x4));
        }
        return 1;
    }
    case 6: {
        r29 = S32(p, 0x4);
        r29 = Actor_CreateByID(GetActorPool(), 0x5353544e, S32(p, 0x3b4), &v, r29 << 4, -1, r29);
        r30 = (s32)ActorPool_GetByHandle(GetActorPool(), r29);
        if (r30 && Player_RequestState(p, 0x11)) {
            S32(p, 0xd6c) = 0x5353544e;
            VEC(p, 0x2f4) = v;
            U8(p, 0xd64) = 1;
            S32(p, 0xd68) = r29;
            fn_801F3744((char*)r30, S32(p, 0x4));
        }
        return 1;
    }
    case 7: {
        r29 = Actor_CreateByID(GetActorPool(), 0x424f5244, S32(p, 0x3b4), &v, 0, -1, S32(p, 0x4));
        r30 = (s32)ActorPool_GetByHandle(GetActorPool(), r29);
        if (r30 && Player_RequestState(p, 0x11)) {
            S32(p, 0xd6c) = 0x424f5244;
            VEC(p, 0x2f4) = v;
            U8(p, 0xd64) = 1;
            S32(p, 0xd68) = r29;
            fn_801F3744((char*)r30, S32(p, 0x4));
        }
        return 1;
    }
    case 8: {
        r29 = Actor_CreateByID(GetActorPool(), 0x524f434b, S32(p, 0x3b4), &v, 0, -1, S32(p, 0x4));
        r30 = (s32)ActorPool_GetByHandle(GetActorPool(), r29);
        if (r30 && Player_RequestState(p, 0x11)) {
            S32(p, 0xd6c) = 0x524f434b;
            VEC(p, 0x2f4) = v;
            U8(p, 0xd64) = 1;
            S32(p, 0xd68) = r29;
            fn_801F3744((char*)r30, S32(p, 0x4));
            U8((char*)r30, 0x11d) = 0;
        }
        return 1;
    }
    case 12: {
        r29 = S32(p, 0x4);
        r29 = Actor_CreateByID(GetActorPool(), 0x5353544e, S32(p, 0x3b4), &v, (r29 << 4) + 1, -1, r29);
        r30 = (s32)ActorPool_GetByHandle(GetActorPool(), r29);
        if (r30 && Player_RequestState(p, 0x11)) {
            S32(p, 0xd6c) = 0x524f434b;
            VEC(p, 0x2f4) = v;
            U8(p, 0xd64) = 1;
            S32(p, 0xd68) = r29;
            fn_801F3744((char*)r30, S32(p, 0x4));
            U8((char*)r30, 0x11d) = 0;
        }
        return 1;
    }
    case 39: {
        r29 = Actor_CreateByID(GetActorPool(), 0x59415349, S32(p, 0x3b4), &v, 0, -1, S32(p, 0x4));
        r30 = (s32)ActorPool_GetByHandle(GetActorPool(), r29);
        if (r30 && Player_RequestState(p, 0x11)) {
            S32(p, 0xd6c) = 0x59415349;
            VEC(p, 0x2f4) = v;
            U8(p, 0xd64) = 1;
            S32(p, 0xd68) = r29;
            fn_801F3744((char*)r30, S32(p, 0x4));
        }
        return 1;
    }
    case 24:
    case 25:
    case 26:
    case 27:
    case 28:
    case 29:
    case 30:
    case 31:
    case 32:
    case 33:
    case 34:
    case 35: {
        u32 k28 = 0;
        if (r30 == 0x22)
            k28 = 1;
        else if (r30 == 0x23)
            k28 = 2;
        s32 k29 = r30 - 0x18;
        if (r30 >= 0x1d)
            k29 = r30 - 0x1d;
        r29 = Actor_CreateByID(GetActorPool(), 0x5455424f, S32(p, 0x3b4), &v, (k28 << 7) | k29, -1, S32(p, 0x4));
        r30 = (s32)ActorPool_GetByHandle(GetActorPool(), r29);
        if (r30 && Player_RequestState(p, 0x11)) {
            S32(p, 0xd6c) = 0x5455424f;
            VEC(p, 0x2f4) = v;
            U8(p, 0xd64) = 1;
            S32(p, 0xd68) = r29;
            fn_801F3744((char*)r30, S32(p, 0x4));
        }
        return 1;
    }
    default:
        break;
    }
done:
    return 0;
}

extern "C" void fn_80261468(char* p) {
    if (S32(p, 0xd74) > 0)
        --S32(p, 0xd74);
}

extern "C" void fn_80261480(char* p) {
    if (S32(p, 0xc9c) > 0)
        return;
    if (S32(p, 0xd74) != 0)
        return;
    if (Player_IsLinked(p) && Player_GetFormation(p) == 5)
        return;
    if (fn_80260C08(p)) {
        S32(p, 0xd74) = 3;
        p[0x1174] = 1;
    } else if (fn_802604CC(p)) {
        S32(p, 0xd74) = 3;
        p[0x1174] = 1;
    } else {
        Player_CheckDirectionalStateChange(p);
    }
}


extern "C" u8 lbl_8046B790[];
extern "C" f32 lbl_8046B7B0[];
static inline bool carriedPositionSettled(char* p) {
    bool inZ;
    bool inX;
    bool inY;
    inZ = false;
    inY = inZ;
    inX = inZ;
    f32 d;
    f32 eps;
    f32 machineEps = *(f32*)__float_epsilon;
    eps = lbl_8054017C * machineEps;
    d = F32(p, 0x8) - F32(p, 0x14);
    if (-eps <= d && d <= eps) {
        inX = 1;
    }
    if (inX) {
        inX = 0;
        d = F32(p, 0xc) - F32(p, 0x18);
        if (-eps <= d && d <= eps) {
            inX = 1;
        }
        if (inX) {
            inY = 1;
        }
    }
    if (inY) {
        inY = 0;
        d = F32(p, 0x10) - F32(p, 0x1c);
        if (-eps <= d && d <= eps) {
            inY = 1;
        }
        if (inY) {
            inZ = 1;
        }
    }

    return inZ;
}

extern "C" void fn_8026152C(char* p, u8 flag) {
    if (carriedPositionSettled(p) && VEC(p, 0x368).squared() <= lbl_8054017C * *(f32*)__float_epsilon) {
        U8(p, 0x3f8) = 0;
    } else {
        U8(p, 0x3f8)++;
        if (flag != 0) {
            if (U8(p, 0x3f8) >= 0x30) {
                U8(p, 0x3f8) = 0;
            }
        } else if (U8(p, 0x3f8) >= 0x18) {
            U8(p, 0x3f8) = 0;
        }
    }
    if (flag != 0) {
        U8(p, 0x3f9) = (lbl_8046B790 + S32(p, 0x3dc) * 8)[U8(p, 0x3f8) / 6];
    } else {
        U8(p, 0x3f9) = (lbl_8046B790 + S32(p, 0x3dc) * 8)[U8(p, 0x3f8) / 3];
    }
    JGeometry::TVec3<f32>* pos = (JGeometry::TVec3<f32>*)((char*)lbl_8046B7B0 + U8(p, 0x3f9) * 0x14);
    f32* src = &pos->x;
    f32 x = *src++;
    f32 y = *src++;
    F32(p,0x2f4) = x;
    f32 z = *src;
    F32(p,0x2f8) = y;
    F32(p,0x2fc) = z;
    VEC(p, 0x2f4).add(VEC(p, 0x8));
}
#pragma opt_common_subs reset
#pragma opt_propagation reset
extern "C" void fn_8026173C(char* p) {
    p[0x121c] = 0;
    S32(p, 0xd84) = 20;
}

#include "JSystem/JGeometry/Box.h"
extern JGeometry::TVec3<f32> lbl_8046B760[];
extern const f32 lbl_80540184;
extern const f64 lbl_80540190;
extern const f32 lbl_80540198;
extern "C" {
u8 fn_8022D75C(s32);
u8 fn_80234ECC(s32);
u8 fn_80234BC0(s32);
void* SpawnParticleEffect(s32, void*, f32, s32, s32, s32, s32, s32, s32);
u8 fn_80241E28(char*, s32, void*);
void Player_SetFormation(char*, s32, s32);
void* fn_8023E2A0(s32);
s32 fn_8023E190(s32);
u8 fn_8022BC38(s32, s32, void*);
u32 fn_8022C5EC(s32, s32);
void fn_8026E464(void*);
u8 fn_802518AC(char*, s32);
void fn_8024BAEC(char*);
void fn_80231194(s32);
void fn_8030BD3C(void*, s32);
s32 Player_GetFacingByIndex(s32);
void fn_802685D4(char*);
}



static inline bool isAttachedPlayer(char* p) {
    if (S32(p, 0xd70) >= 0 && S32(p, 0xd70) < 4 && U8(p, 0xd64) == 0)
        return true;
    return false;
}

static inline f32* roomOffset(s32 room) {
    char* r = GetAreaManager();
    return room < 8 ? (f32*)(r + 0xcc) : (f32*)(r + 0xdc);
}

static inline u8 isSideView(s32 room) {
    return *(u8*)(GetAreaManager() + 0x10000 + room + 0x31df);
}

static inline bool playerBoxContains(const JGeometry::TBox2f& b, const JGeometry::TVec3<f32>& v) {
    f32 x;
    f32 y;
    bool in = false;
    if ((x = v.x) >= b.i.x && (y = v.y) >= b.i.y && x < b.f.x && y < b.f.y) {
        in = true;
    }
    return in;
}

static inline bool anyBtn(char* p) {
    u8* s = (u8*)S32(p, 0xbf0);
    for (s32 i = 0; i < 8; i++) {
        if (s[0xb4] == 1 && (i == 2 || i == 4 || i == 5)) {
            continue;
        }
        if (s[i + 0x48] == 1) {
            return true;
        }
    }
    return false;
}

extern "C" void fn_802685D4(char*);

#pragma inline_max_size(4000)
#pragma inline_max_total_size(20000)
extern "C" void fn_80261750(char* self) {
    s32 leftRoom;
    char* p = self;
    s32 value;
    s32 area;
    s32 id = S32(p, 0xd70);
    bool attached;
    if (((id >= 0 && id < 4) || S32(p, 0xd68) >= 0) && U8(p, 0xd64) == 0)
        attached = true;
    else
        attached = false;
    if (attached) {
        bool attachedPlayer;
        if (id >= 0 && id < 4 && U8(p, 0xd64) == 0)
            attachedPlayer = true;
        else
            attachedPlayer = false;
        if (attachedPlayer) {
            if (!IsPlayerCarrying(id)) {
                if (F32(p, 0x10) <= lbl_80540164) {
                    f32 zero = sPlayerProbeZero;
                    F32(p, 0xd78) = zero;
                    F32(p, 0xd7c) = zero;
                    F32(p, 0xd80) = zero;
                } else {
                    const f32* src = &lbl_8046B760[S32(p, 0x3dc)].x;
                    f32 x = *src++;
                    f32 y = *src++;
                    F32(p, 0xd78) = x;
                    f32 z = *src;
                    F32(p, 0xd7c) = y;
                    F32(p, 0xd80) = z;
                }
                PlayPlayerSound(p, 0x20014);
                S32(p, 0xd70) = -1;
                S32(p, 0xd58) = 5;
            } else {
                if ((fn_8022D75C(S32(p, 0xd70)) && !fn_80234ECC(S32(p, 0xd70))) || S32(p, 0x3b4) >= 8 ||
                    GetPlayerRoom(S32(p, 0xd70)) != 8) {
                    S32(p, 0x3b4) = GetPlayerRoom(S32(p, 0xd70));
                }
                VEC(p, 0x8) = *(JGeometry::TVec3<f32>*)GetPlayerPos(S32(p, 0xd70));
                value = GetPlayerRoom(S32(p, 0xd70));
                char* r = GetAreaManager();
                f32* o = value < 8 ? (f32*)(r + 0xcc) : (f32*)(r + 0xdc);
                f32 ox = o[0];
                f32 oy = o[1];
                value = S32(p, 0x3b4);
                r = GetAreaManager();
                o = value < 8 ? (f32*)(r + 0xcc) : (f32*)(r + 0xdc);
                f32 x = o[0];
                f32 y = o[1];
                F32(p, 0x8) += x - ox;
                F32(p, 0xc) += y - oy;
                F32(p, 0xc) += sPlayerProbeTwo;
                F32(p, 0x10) += sPlayerProbeTwo;
                if (U8(p, 0x121c) == 0 && !(U8(gGameContext, 0x82) & (u8)(1 << S32(p, 4))) &&
                    !fn_80234BC0(S32(p, 0xd70)) && S32(p, 0xd60) < 0 && F32(p, 0x10) >= lbl_80540184) {
                    SpawnParticleEffect(S32(p, 0x3b4), p + 8, lbl_80540188, 0x28f, 1, 1, 0, 0, 1);
                    U8(p, 0x121c) = 1;
                }
                if (fn_8022D75C(S32(p, 0xd70)) && !fn_80234ECC(S32(p, 0xd70))) {
                    if (!fn_80241E28(p, S32(p, 0x3b4), p + 8)) {
                        if (S32(p, 0x3b8) < 8) {
                            VEC(p, 0xcb0) = VEC(p, 0x14);
                        }
                        VEC(p, 0xcc8) = VEC(p, 0x14);
                        S32(p, 0xce0) = S32(p, 0x3b8);
                        VEC(p, 0xcd4) = VEC(p, 0x8);
                        S32(p, 0xce4) = S32(p, 0x3b4);
                        value = S32(p, 0x3b4);
                        if (*(u8*)((s32)GetAreaManager() + 0x10000 + value + 0x31df)) {
                            if (Player_GetFormation(p) != 5 && Player_GetFormation(p) != 4) {
                                Player_SetFormation(p, 5, 0);
                            }
                        }
                    }
                    if (!fn_8022BC38(S32(p, 0xd70), fn_8023E190(S32(p, 0xd70)), fn_8023E2A0(S32(p, 0xd70)))) {
                        VEC(p, 0xd1c) = VEC(p, 0xcbc) = VEC(p, 0xcd4) = VEC(p, 0x8);
                        F32(p, 0xcdc) = sPlayerProbeZero;
                        F32(p, 0xcc4) = sPlayerProbeZero;
                        F32(p, 0xd24) = sPlayerProbeZero;
                    }
                    U8(p, 0x1216) = 0;
                    fn_8024BAEC(p);
                    fn_8030BD3C((void*)S32(p, 0xbec), S32(p, 4));
                }
                S32(p, 0x3e8) = S32(p, 0x3dc) = Player_GetFacingByIndex(S32(p, 0xd70));
                if (!fn_8022D75C(S32(p, 0xd70))) {
                    if (!Player_IsInSameGroup(p, S32(p, 0xd70)) && fn_8022C5EC(S32(p, 4), 0xf)) {
                        U8(p, 0x3fa) += 1;
                        U8(p, 0x3fc) += 6;
                    } else {
                        U8(p, 0x3fc) += 1;
                    }
                    if (U8(p, 0x3fa) > 0x10) {
                        fn_80231194(S32(p, 0xd70));
                    }
                }
            }
            if (S32(p, 0x3b4) < 8 && S32(p, 0xd70) >= 0 && GetPlayerRoom(S32(p, 0xd70)) > 8) {
                fn_80230C6C(S32(p, 0xd70));
            }
        } else {
            char* actor = ActorPool_GetByHandle(GetActorPool(), S32(p, 0xd68));
            if (actor) {
                F32(p, 0x8) = F32(p, 0x300);
                F32(p, 0xc) = F32(p, 0x304);
                F32(p, 0x10) = F32(p, 0x308);
                if (fn_8022C5EC(S32(p, 4), 0xf)) {
                    U8(p, 0x3fc) += 6;
                } else {
                    U8(p, 0x3fc) += 1;
                }
            } else {
                f32 zero = sPlayerProbeZero;
                S32(p, 0xd68) = -1;
                F32(p, 0xd78) = zero;
                F32(p, 0xd7c) = zero;
                F32(p, 0xd80) = zero;
            }
        }
        fn_8026E464((void*)S32(p, 0xbf0));
        S32((char*)S32(p, 0xbf0), 0xa0) = 0;
    } else {
        fn_8027221C(p, 4);
        leftRoom = 0;
        VEC(p, 0x8) += VEC(p, 0xd78);
        F32(p, 0xd80) -= lbl_80540190;
        area = S32(p, 0x3b4);
        char* world = GetAreaManager();
        JGeometry::TBox2f box;
        JGeometry::TBox2f* bounds = area < 8 ? (JGeometry::TBox2f*)(world + 0xcc) : (JGeometry::TBox2f*)(world + 0xdc);
        ((u32*)&box)[0] = ((u32*)bounds)[0];
        ((u32*)&box)[1] = ((u32*)bounds)[1];
        ((u32*)&box)[2] = ((u32*)bounds)[2];
        ((u32*)&box)[3] = ((u32*)bounds)[3];
        f32 m = lbl_80540198;
        box.i.x -= m;
        box.i.y -= m;
        box.f.x += m;
        box.f.y += m;
        area = S32(p, 0x3b4);
        if (*(u8*)((s32)GetAreaManager() + 0x10000 + area + 0x31df)) {
            if (!playerBoxContains(box, VEC(p, 0x8))) {
                F32(p, 0x10) = sPlayerProbeZero;
                leftRoom = 1;
            }
        }
        if (F32(p, 0x10) <= sPlayerProbeZero) {
            area = S32(p, 0x3b4);
            if (*(u8*)((s32)GetAreaManager() + 0x10000 + area + 0x31df)) {
                if ((u8)leftRoom || fn_802518AC(p, 1)) {
                    F32(p, 0x10) = sPlayerProbeZero;
                } else {
                    F32(p, 0xc) += lbl_80540188 - F32(p, 0x10);
                    F32(p, 0x10) = lbl_80540188;
                }
            }
            if (F32(p, 0x10) <= sPlayerProbeZero) {
                VEC(p, 0x368).set(F32(p, 0xd78), F32(p, 0xd7c), sPlayerProbeZero);
                F32(p, 0xd78) = sPlayerProbeZero;
                F32(p, 0xd7c) = sPlayerProbeZero;
                F32(p, 0xd80) = sPlayerProbeZero;
                F32(p, 0x10) = sPlayerProbeZero;
                if (U8(gGameContext, 0x7e) != 0 && !(U8(gGameContext, 0x82) & (u8)(1 << S32(p, 4))) && S32(p, 0xd60) < 0) {
                    Player_RequestState(p, 1);
                } else {
                    Player_RequestState(p, 0);
                }
            }
        } else if (Player_IsAttackTriggered(p) && Player_RequestState(p, 7)) {
            VEC(p, 0x344).set(VEC(p, 0xd78));
            VEC(p, 0x368).set(F32(p, 0xd78), F32(p, 0xd7c), sPlayerProbeZero);
            F32(p, 0xd78) = sPlayerProbeZero;
            F32(p, 0xd7c) = sPlayerProbeZero;
            F32(p, 0xd80) = sPlayerProbeZero;
        }
        fn_802685D4(p);
        s32 room = S32(p, 0x3b4);
        if (*(u8*)((s32)GetAreaManager() + 0x10000 + room + 0x31df)) {
            char* bf0 = (char*)S32(p, 0xbf0);
            bool hit;
            if (U8(bf0, 0x49) == 1) {
                hit = true;
            } else if (U8(bf0, 0x48) == 1) {
                hit = true;
            } else {
                hit = false;
            }
            if (hit) {
                F32(p, 0xd78) = -F32(p, 0xd78) * lbl_80540178;
            }
        } else {
            if (anyBtn(p)) {
                f32 scale = lbl_80540178;
                F32(p, 0xd78) = -F32(p, 0xd78) * scale;
                F32(p, 0xd7c) = -F32(p, 0xd7c) * scale;
            }
        }
    }
    if (U8(p, 0x3fc) >= 0x24) {
        U8(p, 0x3fc) = 0;
    }
    if (U8(p, 0x3fc) < 0x6) {
        U8(p, 0x3fd) = 0;
    } else if (U8(p, 0x3fc) < 0xc) {
        U8(p, 0x3fd) = 1;
    } else if (U8(p, 0x3fc) < 0x12) {
        U8(p, 0x3fd) = 0;
    } else if (U8(p, 0x3fc) < 0x18) {
        U8(p, 0x3fd) = 2;
    } else if (U8(p, 0x3fc) < 0x1e) {
        U8(p, 0x3fd) = 3;
    } else {
        U8(p, 0x3fd) = 2;
    }
}
#pragma opt_lifetimes reset
#pragma inline_max_size reset
#pragma inline_max_total_size reset
extern "C" void fn_80262188(char* p) {
    p[0x458] = 0;
    if (S32(p, 0x1248) != 0x33 && U8(p, 0xcfe) == 0)
        PlayPlayerSound(p, 0x10007);
    s32 id = S32(p, 0xd70);
    if (id >= 0 && U8(gGameContext, 0x7e) != 0 &&
        !((u8)gGameContext[0x82] & (u8)(1U << U32(p, 4))) && S32(p, 0xd60) < 0) {
        S32(p, 0x11ec) = GetLinkedOrOwnPlayerIndex(id);
        S32(p, 0xd60) = GetLinkedOrOwnPlayerIndex(S32(p, 0xd70));
    }
}

extern "C" void fn_80262234(char* p) {
    fn_80258BBC(p);
}

extern "C" f32 fn_8022C6AC(s32);
extern "C" f32 Player_GetStickXByIndex(s32);
extern "C" f32 Player_GetStickYByIndex(s32);
extern "C" u8 fn_8022C274(s32);
extern "C" u8 fn_8022C310(s32);
extern "C" void fn_80259778(char*);
extern "C" u8 Player_IsRTriggered(char*);
extern "C" s32 Player_GetEquippedItemLevel(char*);
extern const f32 lbl_805401C4;
extern const f32 lbl_805401C8;
extern JGeometry::TVec3<f32> lbl_8046B670[];
extern "C" void Player_GetCollisionProbePosition(char*,s32,JGeometry::TVec3<f32>*);
static inline f32 playerVelocitySquared(const JGeometry::TVec3<f32>& velocity) {
    return velocity.squared();
}
#pragma opt_common_subs off
#pragma opt_propagation on
extern "C" void fn_80262254(char* self) {
 char* p = self;
 if (fn_8022C6AC(U32(p,4)) > sPlayerProbeZero) {
if (sPlayerProbeZero == F32(p,0x344)) {
 F32(p,0x344) = lbl_8054019C * Player_GetStickXByIndex(S32(p,4));
} else if (F32(p,0x344) > sPlayerProbeZero) {
 if (F32(p,0x34c) >= sPlayerProbeZero) F32(p,0x344) += lbl_805401A0 * Player_GetStickXByIndex(S32(p,4));
 else F32(p,0x344) += lbl_805401A4 * Player_GetStickXByIndex(S32(p,4));
 if (F32(p,0x344) <= lbl_805401A8 || U8(((char*)S32(p,0xbf0)),0x48)) F32(p,0x344) = lbl_805401A8;
} else if (F32(p,0x344) < sPlayerProbeZero) {
 if (F32(p,0x34c) >= sPlayerProbeZero) F32(p,0x344) += lbl_805401A0 * Player_GetStickXByIndex(S32(p,4));
 else F32(p,0x344) += lbl_805401A4 * Player_GetStickXByIndex(S32(p,4));
 if (F32(p,0x344) >= lbl_805401AC || U8(((char*)S32(p,0xbf0)),0x49)) F32(p,0x344) = lbl_805401AC;
}
if (sPlayerProbeZero == F32(p,0x348)) {
 F32(p,0x348) = lbl_8054019C * -Player_GetStickYByIndex(S32(p,4));
} else if (F32(p,0x348) > sPlayerProbeZero) {
 if (F32(p,0x34c) >= sPlayerProbeZero) F32(p,0x348) -= lbl_805401A0 * Player_GetStickYByIndex(S32(p,4));
 else F32(p,0x348) -= lbl_805401A4 * Player_GetStickYByIndex(S32(p,4));
 if (F32(p,0x348) <= lbl_805401A8 || U8(((char*)S32(p,0xbf0)),0x4a)) F32(p,0x348) = lbl_805401A8;
} else if (F32(p,0x348) < sPlayerProbeZero) {
 if (F32(p,0x34c) >= sPlayerProbeZero) F32(p,0x348) -= lbl_805401A0 * Player_GetStickYByIndex(S32(p,4));
 else F32(p,0x348) -= lbl_805401A4 * Player_GetStickYByIndex(S32(p,4));
 if (F32(p,0x348) >= lbl_805401AC || U8(((char*)S32(p,0xbf0)),0x4b)) F32(p,0x348) = lbl_805401AC;
}
f32 savedZ = F32(p,0x34c);
 F32(p,0x34c)=sPlayerProbeZero;
 f32 mag=VEC(p,0x344).length();
 if(mag>=lbl_805401B0)mag=lbl_805401B0;
 VEC(p,0x344).normalize(); VEC(p,0x344).scale(mag);
 F32(p,0x34c)=savedZ;
 } else {
 JGeometry::TVec3<f32>& velocity = VEC(p,0x344);
 f32 xSquared=velocity.x*velocity.x;
 f32 ySquared=velocity.y*velocity.y;
 f32 sq=xSquared+ySquared;
 if (!(sq<=lbl_8054017C * *(f32*)__float_epsilon)) {
 f32 savedZ=F32(p,0x34c);
 F32(p,0x34c)=sPlayerProbeZero;
 f32 mag=velocity.length();
 if(fn_8022C274(U32(p,4))) {
 if(savedZ>=sPlayerProbeZero) {
 mag+=lbl_805401A0; if(mag>=lbl_805401B0)mag=lbl_805401B0;
 }else {mag+=lbl_805401A4;if(mag>=lbl_805401B0)mag=lbl_805401B0;}
 }else {mag-=lbl_805401B8;if(mag<=lbl_805401A8)mag=lbl_805401A8;}
 VEC(p,0x344).normalize(); VEC(p,0x344).scale(mag);
 F32(p,0x34c)=savedZ;
 }
 }

 if (playerVelocitySquared(VEC(p,0x344)) <= lbl_8054017C * *(f32*)__float_epsilon) {
     if (!(F32(p,0x10) > sPlayerProbeZero)) goto afterPhysics;
 }
 if (U8(p,0x3fa) < 1) goto afterPhysics;
 F32(p,0x34c) -= lbl_805401BC;
 if (F32(p,0x34c) < lbl_805401C0) F32(p,0x34c) = lbl_805401C0;
 {
     s32 room = S32(p,0x3b4);
     u8* rooms = (u8*)GetAreaManager();
     if ((rooms + room)[0x131df]) {
         F32(p,8) += F32(p,0x344);
         F32(p,0xc) -= F32(p,0x34c);
         F32(p,0x10) = lbl_80540178;
         if (F32(p,0x34c) < sPlayerProbeZero && U8((char*)S32(p,0xbf0),0x4a)) {
             VEC(p,0x368).set(F32(p,0x344),F32(p,0x348),sPlayerProbeZero);
             F32(p,0x344)=sPlayerProbeZero; F32(p,0x348)=sPlayerProbeZero; F32(p,0x34c)=sPlayerProbeZero; F32(p,0x10)=sPlayerProbeZero;
         }
     } else {
         VEC(p,8).add(VEC(p,0x344));
         if (F32(p,0x34c) < sPlayerProbeZero && F32(p,0x10) <= sPlayerProbeZero) {
             F32(p,0x10)=sPlayerProbeZero;
             VEC(p,0x368).set(F32(p,0x344),F32(p,0x348),sPlayerProbeZero);
             F32(p,0x344)=sPlayerProbeZero; F32(p,0x348)=sPlayerProbeZero; F32(p,0x34c)=sPlayerProbeZero;
         }
     }
 }
 afterPhysics:
 if (Player_IsRTriggered(p)) U8(p,0x3fb)=1;
 if (U8(p,0x3fb)==1) {
     ++U8(p,0x3fc);
     if (U8(p,0x3fc)<8) U8(p,0x3fd)=0;
     else if (U8(p,0x3fc)<9) { fn_8025F698(p,0); U8(p,0x3fd)=1; }
     else if (U8(p,0x3fc)<11) U8(p,0x3fd)=2;
     else if (U8(p,0x3fc)<21) U8(p,0x3fd)=3;
     else if (U8(p,0x3fc)<25) U8(p,0x3fd)=4;
     else U8(p,0x3fd)=2;
     const f32* src = &lbl_8046B670[S32(p,0x3dc)*5+U8(p,0x3fd)].x;
     f32 x = *src++;
     f32 y = *src++;
     F32(p,0x2f4) = x;
     f32 z = *src;
     F32(p,0x2f8) = y;
     F32(p,0x2fc) = z;
     VEC(p,0x2f4).add(VEC(p,8));
     fn_80268B3C(p);
 }
 if(U8(p,0xb79)==0 && F32(p,0x10)>sPlayerProbeZero && Player_GetEquippedItemLevel(p)>=2 && fn_8022C310(S32(p,4))) {
     U8(p,0x3fa)=0; fn_80259778(p); U8(p,0xb79)=1;
 }
 if(U8(p,0x3fa)>=2 && F32(p,0x10)<=sPlayerProbeZero) {
     F32(p,0x10)=sPlayerProbeZero;
     if(U8(p,0xd64)==1) Player_RequestState(p,0x12); else Player_RequestState(p,0);
 }
 if(U8(p,0x3fa)>=8) {
     s32 room=S32(p,0x3b4);
     u8* rooms=(u8*)GetAreaManager();
     if((rooms + room)[0x131df] && F32(p,0x34c)<sPlayerProbeZero && F32(p,0x10)<=lbl_80540188) {
         JGeometry::TVec3<f32> pos;
         Player_GetCollisionProbePosition(p,2,&pos);
         pos.y+=sPlayerProbeTwo;
         if(getMapCellType(&pos,S32(p,0x3b4))!=2) {
             if(U8(p,0xd64)==1) Player_RequestState(p,0x12); else Player_RequestState(p,0);
         }
     }
 }
 ++U8(p,0x3fa);
 fn_802685D4(p);
 VEC(p,0x2f4).set(sPlayerProbeZero,sPlayerProbeZero,lbl_805401C4);
 VEC(p,0x2f4).add(VEC(p,8));
 if(F32(p,0x34c)<lbl_805401C8) U8(p,0x3f9)=1; else U8(p,0x3f9)=0;
}
#pragma opt_common_subs reset
#pragma opt_propagation reset
extern "C" void fn_80262B6C(char* p) {
    fn_80259660(p);
}

extern "C" void fn_80262B8C(char* p) {
    fn_80283D2C(p);
}

extern const f32 lbl_80540178;
extern const f32 lbl_805401CC;
extern const f32 lbl_805401BC;
extern const f32 lbl_805401C0;
extern const f32 lbl_805401D0;
extern const f32 lbl_805401B8;
extern const f32 lbl_805401C4;
extern const f32 lbl_805401D4;
extern const f32 lbl_805401D8;
extern const f32 lbl_805401DC;

#pragma opt_common_subs off
#pragma opt_propagation off
static inline bool carriedPositionUnchanged(char* p) {
    bool inZ;
    bool inX;
    bool inY;
    inZ = false;
    inY = inZ;
    inX = inZ;
    f32 neg;
    f32 d;
    f32 eps;
    f32 machineEps = *(f32*)__float_epsilon;
    eps = lbl_8054017C * machineEps;
    neg = -eps;
    d = F32(p, 0x8) - F32(p, 0x14);
    if (neg <= d && d <= eps) {
        inX = 1;
    }
    if (inX) {
        inX = 0;
        d = F32(p, 0xc) - F32(p, 0x18);
        if (neg <= d && d <= eps) {
            inX = 1;
        }
        if (inX) {
            inY = 1;
        }
    }
    if (inY) {
        inY = 0;
        d = F32(p, 0x10) - F32(p, 0x1c);
        if (neg <= d && d <= eps) {
            inY = 1;
        }
        if (inY) {
            inZ = 1;
        }
    }

    return inZ;
}
#pragma opt_propagation reset
#pragma opt_common_subs reset

#pragma optimization_level 3
#pragma opt_common_subs off
// Updates the player's airborne movement, handles the Cucco return path, and requests a state change on landing.
extern "C" void fn_80262BAC(char* player) {
    if (U32(player, 0xd6c) == 'NIWA' && U8(player, 0x441) == 0) {
        const volatile JGeometry::TVec3<f32>& currentPosition = VEC(player, 0x8);
        f32 horizontalError = F32(player, 0x324) - currentPosition.x;
        if (horizontalError >= lbl_80540178) {
            F32(player, 0x8) += lbl_80540178;
        } else if (horizontalError <= lbl_805401CC) {
            F32(player, 0x8) -= lbl_80540178;
        } else if (sPlayerProbeZero != horizontalError) {
            F32(player, 0x8) = F32(player, 0x324);
        }
        if (sPlayerProbeZero != horizontalError) {
            F32(player, 0x34c) -= lbl_805401BC;
            if (F32(player, 0x34c) <= sPlayerProbeZero)
                F32(player, 0x34c) = sPlayerProbeZero;
            F32(player, 0x10) += F32(player, 0x34c);
            s32 bobAngle = (s32)(lbl_805401D0 * horizontalError);
            F32(player, 0x10) += lbl_805401B8 * JMath::sincosTable_.mTable[(u16)bobAngle >> 5].first;
        } else {
            F32(player, 0x34c) -= lbl_805401BC;
            if (F32(player, 0x34c) <= lbl_805401C0)
                F32(player, 0x34c) = lbl_805401C0;
            F32(player, 0x10) += F32(player, 0x34c);
            if (F32(player, 0x10) <= sPlayerProbeZero) {
                F32(player, 0x10) = sPlayerProbeZero;
                if (Player_RequestState(player, 0x12)) U8(player, 0xce8) = 0;
            }
        }
        F32(player, 0x2f4) = sPlayerProbeZero;
        F32(player, 0x2f8) = sPlayerProbeZero;
        F32(player, 0x2fc) = lbl_805401C4;
        VEC(player, 0x2f4) += VEC(player, 0x8);
        goto updateFallFrame;
    }
    if (F32(player, 0x10) >= sPlayerProbeZero)
        VEC(player, 0x8) += VEC(player, 0x344);
    if (U8(player, 0x43f) != 0 || U8(player, 0x441) != 0) {
        if (F32(player, 0x34c) >= lbl_805401D4) {
            F32(player, 0x34c) -= lbl_805401D8;
            if (F32(player, 0x34c) < lbl_805401D4)
                F32(player, 0x34c) = lbl_805401D4;
        }
    } else {
        F32(player, 0x34c) -= lbl_805401BC;
    }
    if (F32(player, 0x10) <= sPlayerProbeZero) {
        if ((U8(player, 0x43f) != 0 || U8(player, 0x441) != 0) && F32(player, 0xc) < F32(player, 0x328)) {
            F32(player, 0x10) = lbl_805401DC;
        } else {
            F32(player, 0x10) = sPlayerProbeZero;
            U8(player, 0x124d) = 0;
            Player_RequestState(player, 0x12);
        }
    }
    bool positionUnchanged = carriedPositionUnchanged(player);
    if (positionUnchanged && VEC(player, 0x368).squared() <= lbl_8054017C * *(f32*)__float_epsilon) {
        U8(player, 0x3f8) = 0;
    } else {
        U8(player, 0x3f8)++;
        if (U8(player, 0x3f8) >= 0x18)
            U8(player, 0x3f8) = 0;
    }
    U8(player, 0x3f9) = (lbl_8046B790 + S32(player, 0x3dc) * 8)[U8(player, 0x3f8) / 3];
    JGeometry::TVec3<f32>* frameOffset = (JGeometry::TVec3<f32>*)((char*)lbl_8046B7B0 + U8(player, 0x3f9) * 0x14);
    f32* offsetComponent = &frameOffset->x;
    f32 x = *offsetComponent++;
    f32 y = *offsetComponent++;
    F32(player,0x2f4) = x;
    f32 z = *offsetComponent;
    F32(player,0x2f8) = y;
    F32(player,0x2fc) = z;
    VEC(player, 0x2f4).add(VEC(player, 0x8));
    if (U8(player, 0x440) != 0 && F32(player, 0x34c) < sPlayerProbeZero) {
        PlayPlayerSound(player, 0x1000d);
        PlayPlayerSound(player, 0x2003e);
    }
updateFallFrame:
    if (F32(player, 0x34c) < lbl_805401E0) {
        U8(player, 0x3f9) = 1;
    } else {
        U8(player, 0x3f9) = 0;
    }
}
#pragma opt_common_subs reset
#pragma optimization_level reset
// When carrying a chicken, aim one tile beyond the second qualifying tile in the jump direction.
extern "C" void Player_InitJumpWithChickenCheck(char* player) {
    JGeometry::TVec2<f32> pos;
    Player_InitJumpToTarget(player);
    if (U32(player, JUMP_HELD_TYPE) == 'NIWA' && U8(player, JUMP_FLAG_441) == 0) {
        char* chicken = ActorPool_GetByHandle(GetActorPool(), S32(player, JUMP_HELD_HANDLE));
        if (chicken != NULL && *(s8*)(chicken + 0x2a1) == 1) {
            s32 room;
            s32 tilesNeeded = CHICKEN_JUMP_REQUIRED_TILES;
            pos.x = F32(player, FORCED_MOVE_X);
            pos.y = F32(player, FORCED_MOVE_Y);
            do {
                if (F32(player, JUMP_VELOCITY_X) > sPlayerProbeZero) {
                    pos.x += sPlayerProbeTileSize;
                } else {
                    pos.x -= sPlayerProbeTileSize;
                }
                room = S32(player, AREA_CHECK_ROOM);
                char* bounds = GetAreaManager();
                if (room < 8) {
                    bounds += JUMP_TV_BOUNDS;
                } else {
                    bounds += JUMP_GBA_BOUNDS;
                }
                f32 y;
                f32 x;
                u8 inside = 0;
                if ((x = pos.x) >= F32(bounds, 0) && (y = pos.y) >= F32(bounds, 4) && x < F32(bounds, 8) && y < F32(bounds, 0xc)) {
                    inside = 1;
                }
                if (!inside) {
                    break;
                }
                u16 terrain = Map_GetTerrainAtPosition(&pos, S32(player, AREA_CHECK_ROOM));
                if (terrain >= CHICKEN_JUMP_TERRAIN_MIN && terrain <= CHICKEN_JUMP_TERRAIN_MAX) {
                    tilesNeeded--;
                }
            } while (tilesNeeded > 0);
            if (tilesNeeded == 0) {
                if (F32(player, JUMP_VELOCITY_X) > sPlayerProbeZero) {
                    pos.x += sPlayerProbeTileSize;
                } else {
                    pos.x -= sPlayerProbeTileSize;
                }
                F32(player, JUMP_TARGET_X) = pos.x;
                F32(player, JUMP_TARGET_Y) = pos.y;
                F32(player, JUMP_VELOCITY_Z) = sPlayerProbeTwo;
            } else {
                F32(player, JUMP_VELOCITY_Z) = sPlayerProbeTwo;
                F32(player, AREA_CHECK_POSITION_Z) = F32(player, JUMP_TARGET_Y) - F32(player, FORCED_MOVE_Y);
                F32(player, FORCED_MOVE_Y) = F32(player, JUMP_TARGET_Y);
            }
        } else {
            F32(player, JUMP_VELOCITY_Z) = sPlayerProbeTwo;
            F32(player, AREA_CHECK_POSITION_Z) = F32(player, JUMP_TARGET_Y) - F32(player, FORCED_MOVE_Y);
            F32(player, FORCED_MOVE_Y) = F32(player, JUMP_TARGET_Y);
        }
        if (F32(player, JUMP_VELOCITY_X) > sPlayerProbeZero) {
            S32(player, FORCED_MOVE_DIRECTION) = FORCED_MOVE_POSITIVE_X;
            S32(player, FORCED_MOVE_FACING) = FORCED_MOVE_POSITIVE_X;
        } else if (F32(player, JUMP_VELOCITY_X) < sPlayerProbeZero) {
            S32(player, FORCED_MOVE_DIRECTION) = FORCED_MOVE_NEGATIVE_X;
            S32(player, FORCED_MOVE_FACING) = FORCED_MOVE_NEGATIVE_X;
        }
    }
}

extern "C" void fn_802632A4(void) {}

// Player state 24: setting down what the player carries. Steps the put-down animation
// frame over 12 ticks, then returns to idle, drops the carried actor (unless a player is
// being carried) and clears the carry slots; the held object follows the per-facing offset.
extern "C" void Player_StatePutDown(char* p) {
    U8(p, 0x3fc)++;
    if (U8(p, 0x3fc) < 8) {
        U8(p, 0x3fd) = 0;
    } else if (U8(p, 0x3fc) < 10) {
        U8(p, 0x3fd) = 1;
    } else if (U8(p, 0x3fc) < 11) {
        U8(p, 0x3fd) = 2;
    } else if (U8(p, 0x3fc) < 12) {
        if (isCarriedByPlayer(p)) U8(p, 0x3fd) = 4;
        else U8(p, 0x3fd) = 3;
    } else {
        U8(p, 0x3fc) = 12;
        if (Player_RequestState(p, 0)) {
            if (isCarriedByPlayer(p)) {
                U8(p, 0x3fd) = 4;
            } else {
                U8(p, 0x3fd) = 3;
                char* carried = ActorPool_GetByHandle(GetActorPool(), S32(p, 0xd68));
                if (carried) {
                    JGeometry::TVec3<f32> zero(0.0f, 0.0f, 0.0f);
                    fn_801F3708(carried, &zero);
                }
            }
            S32(p, 0xd70) = -1;
            S32(p, 0xd68) = -1;
            U8(p, 0xd64) = 0;
            S32(p, 0xd6c) = 'NULL';
            S32(p, 0xd74) = 3;
        }
    }
    const volatile Vec* holdOffset = &lbl_8046B580[S32(p, 0x3dc)*5 + U8(p, 0x3fd)];
    f32 ox = holdOffset->x;
    f32 oy = holdOffset->y;
    F32(p, 0x2f4) = ox;
    f32 oz = holdOffset->z;
    F32(p, 0x2f8) = oy;
    F32(p, 0x2fc) = oz;
    VEC(p, 0x2f4).add(VEC(p, 0x8));
    if (Player_ResetBlockedCarryPosition(p) && VEC(p, 0x35c).length() < lbl_80540188) {
        const volatile Vec* pushDir = &lbl_8046B580[S32(p, 0x3dc)*5 + 3];
        f32 dx = pushDir->x;
        f32 dy = pushDir->y;
        F32(p, 0x35c) = dx;
        f32 dz = pushDir->z;
        F32(p, 0x360) = dy;
        F32(p, 0x364) = dz;
        F32(p, 0x364) = 0.0f;
        VEC(p, 0x35c).normalize();
        VEC(p, 0x35c).scale(lbl_805401E0);
    }
    fn_80268B3C(p);
}

extern "C" void fn_802635C8(char* p) {
    p[0x458] = 0;
}

extern "C" void fn_802635D4(void) {
}

#pragma opt_propagation off
extern "C" void fn_802635D8(char* p) {
    ++U8(p, 0x3fc);
    if (U8(p, 0x3fc) < 2) {
        p[0x3fd] = 2;
    } else if (U8(p, 0x3fc) < 10) {
        p[0x3fd] = 3;
    } else if (U8(p, 0x3fc) < 14) {
        p[0x3fd] = 4;
    } else {
        p[0x3fd] = 2;
        Player_RequestState(p, 0);
    }
    const JGeometry::TVec3<f32>& pos = lbl_8046B490[S32(p, 0x3dc) * 5 + U8(p, 0x3fd)];
    f32 x;
    f32 y;
    x = pos.x;
    y = pos.y;
    F32(p, 0x2f4) = x;
    f32 z = pos.z;
    F32(p, 0x2f8) = y;
    F32(p, 0x2fc) = z;
    VEC(p, 0x2f4).add(VEC(p, 8));
    Player_ResetBlockedCarryPosition(p);
    fn_80268B3C(p);
}
#pragma opt_propagation reset
extern "C" void fn_802636C4(char* p) {
    p[0x458] = 0;
}

extern "C" void fn_80263848(char* p) {
    p[0x458] = 0;
}

extern "C" void fn_80263854(char* p) {
    p[0x459] = 0;
}

extern "C" void Tzok_DropStolenRupees(char*);
extern "C" u8 fn_802A3164(char*, JGeometry::TVec3<f32>*, s32, s32);
extern JGeometry::TVec3<f32> lbl_8046B310[];
extern char* lbl_8053AC98;
extern const f32 lbl_80540188;
extern const f32 lbl_805401E0;
// Player state 21: steps a 22-frame timed animation (+0x3fc frame, +0x3fd pose)
// that moves the carried object's position (+0x2f4) through per-facing offsets
// (lbl_8046B310[facing * 5 + pose]); on frame 11 it notifies a held 'TZOK',
// at pose 2 it hits whatever the object lands on, and at the end returns to state 0x12.
extern "C" void fn_80263860(char* p) {
    U8(p, 0x3fc)++;
    if (U8(p, 0x3fc) < 8) {
        p[0x3fd] = 0;
    } else if (U8(p, 0x3fc) < 9) {
        p[0x3fd] = 1;
    } else if (U8(p, 0x3fc) < 10) {
        p[0x459] = 1;
        p[0x3fd] = 2;
    } else if (U8(p, 0x3fc) < 0x12) {
        p[0x3fd] = 3;
        if (U8(p, 0x3fc) == 0xb && U32(p, 0xd6c) == 'TZOK') {
            char* held = ActorPool_GetByHandle(GetActorPool(), S32(p, 0xd68));
            if (held)
                Tzok_DropStolenRupees(held);
        }
    } else if (U8(p, 0x3fc) < 0x16) {
        p[0x3fd] = 4;
    } else {
        p[0x3fd] = 2;
        Player_RequestState(p, 0x12);
    }
    const volatile JGeometry::TVec3<f32>& offset = lbl_8046B310[S32(p, 0x3dc) * 5 + U8(p, 0x3fd)];
    f32 x = offset.x;
    f32 y = offset.y;
    F32(p, 0x2f4) = x;
    f32 z = offset.z;
    F32(p, 0x2f8) = y;
    F32(p, 0x2fc) = z;
    VEC(p, 0x2f4).add(VEC(p, 8));
    if (U8(p, 0x3fd) == 2) {
        JGeometry::TVec3<f32> groundPos = VEC(p, 0x2f4);
        groundPos.z = 0.0f;
        if (fn_802A3164(lbl_8053AC98, &groundPos, S32(p, 4), S32(p, 0x3b4))) {
            char* held = ActorPool_GetByHandle(GetActorPool(), S32(p, 0xd68));
            if (held)
                ((Actor*)held)->v16();
        }
    }
    // Blocked: fall back to pose 1 and give the player a push if standing still
    if (Player_ResetBlockedCarryPosition(p)) {
        p[0x3fd] = 1;
        p[0x459] = 0;
        const volatile JGeometry::TVec3<f32>& offset2 = lbl_8046B310[S32(p, 0x3dc) * 5 + U8(p, 0x3fd)];
        f32 x2 = offset2.x;
        f32 y2 = offset2.y;
        F32(p, 0x2f4) = x2;
        f32 z2 = offset2.z;
        F32(p, 0x2f8) = y2;
        F32(p, 0x2fc) = z2;
        VEC(p, 0x2f4).add(VEC(p, 8));
        if (VEC(p, 0x35c).length() < lbl_80540188) {
            const volatile JGeometry::TVec3<f32>& push = lbl_8046B310[S32(p, 0x3dc) * 5 + 2];
            f32 x3 = push.x;
            f32 y3 = push.y;
            F32(p, 0x35c) = x3;
            f32 z3 = push.z;
            F32(p, 0x360) = y3;
            F32(p, 0x364) = z3;
            VEC(p, 0x35c).z = 0.0f;
            VEC(p, 0x35c).normalize();
            VEC(p, 0x35c).scale(lbl_805401E0);
        }
    }
    fn_80268B3C(p);
}

extern "C" void fn_80263BA0(char* p) {
    p[0x458] = 0;
    p[0x459] = 0;
    u8 carrying;
    if ((u8)(U8(p, 0xd64) == 1) == 1 && S32(p, 0xd70) >= 0 && S32(p, 0xd70) < 4)
        carrying = true;
    else
        carrying = false;
    if (carrying) {
        fn_8027221C(p, 4);
    } else {
        char* actor = ActorPool_GetByHandle(GetActorPool(), S32(p, 0xd68));
        if (actor)
            fn_8027221C(p, S32(actor, 0x118));
        else
            fn_8027221C(p, 0);
    }
    PlayPlayerSound(p, 0x1000e);
}

static inline void updateCarrySnap(char* p) {
    bool inZ = carriedPositionUnchanged(p);
    if (inZ && VEC(p, 0x368).squared() <= lbl_8054017C * *(f32*)__float_epsilon) {
        U8(p, 0x3f8) = 0;
    } else {
        U8(p, 0x3f8)++;
        if (U8(p, 0x3f8) >= 0x18)
            U8(p, 0x3f8) = 0;
    }
    U8(p, 0x3f9) = (lbl_8046B790 + S32(p, 0x3dc) * 8)[(s32)U8(p, 0x3f8) / 3];
    JGeometry::TVec3<f32>* pos = (JGeometry::TVec3<f32>*)((char*)lbl_8046B7B0 + U8(p, 0x3f9) * 0x14);
    f32* src = &pos->x;
    f32 x = *src++;
    f32 y = *src++;
    F32(p,0x2f4) = x;
    f32 z = *src;
    F32(p,0x2f8) = y;
    F32(p,0x2fc) = z;
    VEC(p, 0x2f4).add(VEC(p, 0x8));
}

extern const f32 lbl_805401E8;
extern "C" void fn_80263C64(char* p) {
    JGeometry::TVec3<f32> v;
    char* actor;
    Player_GetFormationTarget(p, &v);
    if (sPlayerProbeZero == v.z && sPlayerProbeZero != F32(p, 0x10) && U8(p, 0x434) == 0)
        F32(p, 0x10) = sPlayerProbeZero;
    actor = ActorPool_GetByHandle(GetActorPool(), S32(p, 0xd68));
    if (fn_8022C13C(S32(p, 4))) {
        if (fn_802416C4(p) != 7) {
            if (fn_8024B24C(p)) goto play16;
            {
                if ((isCarriedByPlayer(p) && !fn_80236B50(S32(p, 0xd70))) ||
                    (U8(p, 0xd64) == 1 ? U32(p, 0xd6c) : (u32)'NULL') == 'HBMB' ||
                    (U8(p, 0xd64) == 1 ? U32(p, 0xd6c) : (u32)'NULL') == 'KEY0') {
                    Player_RequestState(p, 0x18);
                } else {
play16:
                    Player_RequestState(p, 0x16);
                }
            }
        }
    } else if (fn_8022C0A0(S32(p, 4))) {
        Player_RequestState(p, 0x16);
    } else if (Player_IsAttackTriggered(p)) {
        if (!actor || S32(actor, 0x1a4) < 2)
            Player_RequestState(p, 0x15);
    }
    if (isCarriedByPlayer(p)) {
        if (Player_IsBeingCarried(S32(p, 0xd70))) {
            Player_WalkWithStick(p, lbl_805401E4);
            Player_UpdateFacing(p);
            updateCarrySnap(p);
        } else {
            Player_RequestState(p, 0);
            S32(p, 0xd70) = -1;
        }
    } else if (actor) {
        if (S32(actor, 0x1a4) == 0) {
            Player_WalkWithStick(p, lbl_805401E8);
            Player_UpdateFacing(p);
            updateCarrySnap(p);
        } else {
            Player_UpdateFacing(p);
            updateCarrySnap(p);
        }
    } else {
        Player_RequestState(p, 0);
        U8(p, 0xd64) = 0;
        S32(p, 0xd68) = -1;
        U32(p, 0xd6c) = 'NULL';
    }
    fn_80268B3C(p);
}

extern "C" void fn_80264410(char* p) {
    p[0x458] = 0;
}

extern JGeometry::TVec3<f32> sPlayerLiftHoldOffsets[];
#pragma opt_propagation off
// Player state 17: lifting something overhead. Advances the lift timer (+0x3fc) and picks the
// animation frame (+0x3fd) and hold-offset phase from it (slower for heavy actors, +0x1a4), then
// switches to the carry state (0x12) when done; drops back to state 0 if the lifted actor is gone.
extern "C" void Player_UpdateLift(char* player) {
    s32 phase = 0;
    U8(player, 0x3fc)++;
    char* lifted = ActorPool_GetByHandle(GetActorPool(), S32(player, 0xd68));
    u8 liftingPlayer = isCarriedByPlayer(player);
    if (liftingPlayer) {
        if (U8(player, 0x3fc) < 8) {
            phase = 0;
            U8(player, 0x3fd) = 0;
        } else if (U8(player, 0x3fc) < 0x10) {
            phase = 0;
            U8(player, 0x3fd) = 1;
        } else if (U8(player, 0x3fc) < 0x18) {
            phase = 1;
            U8(player, 0x3fd) = 2;
        } else {
            U8(player, 0x3fd) = 3;
            phase = 2;
            Player_RequestState(player, 0x12);
        }
    } else if (S32(player, 0xd68) < 0) {
        phase=0;
        if (U8(player, 0x3fc) >= 0x16) {
            U8(player, 0x3fd) = 1;
            Player_RequestState(player, 0);
        } else if (U8(player, 0x3fc) <= 8) {
            U8(player, 0x3fd) = 0;
        } else {
            U8(player, 0x3fd) = 1;
        }
    } else if (lifted == 0) {
        Player_RequestState(player, 0);
        U8(player, 0xd64) = 0;
        U32(player, 0xd6c) = 0x4e554c4c; // 'NULL'
        S32(player, 0xd68) = -1;
    } else if (S32(lifted, 0x1a4) != 0) {
        if (U8(player, 0x3fc) <= 8) {
            phase = 3;
            U8(player, 0x3fd) = 0;
        } else if (U8(player, 0x3fc) <= 0x18) {
            phase = 3;
            U8(player, 0x3fd) = 1;
        } else if (U8(player, 0x3fc) <= 0x20) {
            phase = 3;
            U8(player, 0x3fd) = 0;
        } else if (U8(player, 0x3fc) < 0x30) {
            phase = 3;
            U8(player, 0x3fd) = 1;
        } else if (U8(player, 0x3fc) == 0x30) {
            phase = 0;
            U8(player, 0x3fd) = 0;
        } else if (U8(player, 0x3fc) <= 0x38) {
            phase = 0;
            U8(player, 0x3fd) = 0;
        } else if (U8(player, 0x3fc) <= 0x40) {
            phase = 0;
            U8(player, 0x3fd) = 1;
        } else if (U8(player, 0x3fc) <= 0x48) {
            phase = 1;
            U8(player, 0x3fd) = 2;
        } else if (U8(player, 0x3fc) <= 0x50) {
            phase = 2;
            U8(player, 0x3fd) = 3;
        } else {
            U8(player, 0x3fd) = 3;
            phase = 2;
            Player_RequestState(player, 0x12);
        }
    } else {
        if (U8(player, 0x3fc) < 8) {
            phase = 0;
            U8(player, 0x3fd) = 0;
        } else if (U8(player, 0x3fc) < 0x10) {
            phase = 0;
            U8(player, 0x3fd) = 1;
        } else if (U8(player, 0x3fc) < 0x18) {
            phase = 1;
            U8(player, 0x3fd) = 2;
        } else {
            U8(player, 0x3fd) = 3;
            phase = 2;
            Player_RequestState(player, 0x12);
        }
    }
    if (phase >= 0) {
        // one row of 4 phases per facing direction (+0x3dc)
        JGeometry::TVec3<f32>* offset = &sPlayerLiftHoldOffsets[phase + S32(player, 0x3dc) * 4];
        f32 x=offset->x;
        f32 y=offset->y;
        F32(player,0x2f4)=x;
        f32 z=offset->z;
        F32(player,0x2f8)=y;
        F32(player,0x2fc)=z;
        VEC(player, 0x2f4) += VEC(player, 0x8);
    }
    Player_ResetBlockedCarryPosition(player);
    fn_80268B3C(player);
}
#pragma opt_propagation reset
extern "C" void fn_80264768(char* p) {
    p[0x458] = 0;
}



#if !defined(VERSION_G4SJ01)
extern "C" void fn_802636D4(char* p) {
    U8(p, 0x3fc)++;
    if (U8(p, 0x3fc) < 8) {
        U8(p, 0x3fd) = 0;
    } else if (U8(p, 0x3fc) < 10) {
        U8(p, 0x3fd) = 1;
    } else {
        U8(p, 0x3fd) = 2;
        if (Player_RequestState(p, 0x17)) {
            u8 carrying;
            if ((u8)(U8(p, 0xd64) == 1) == 1 && S32(p, 0xd70) >= 0 && S32(p, 0xd70) < 4)
                carrying = true;
            else
                carrying = false;
            if (carrying) {
                void* pos;
                u32 param;
                s32 id;
                param = U32(p, 0x4) & 0xffff;
                id = S32(p, 0xd70);
                pos = GetPlayerPosition(id);
                Actor_CreateByID(GetActorPool(), 0x5448434c, S32(p, 0x3b4), pos, id, -1, param);
            }
        }
    }
    const f32* src = &lbl_8046B400[U8(p, 0x3fd) + S32(p, 0x3dc) * 3].x;
    f32 x = *src++;
    f32 y = *src++;
    F32(p, 0x2f4) = x;
    f32 z = *src;
    F32(p, 0x2f8) = y;
    F32(p, 0x2fc) = z;
    VEC(p, 0x2f4).add(VEC(p, 8));
    Player_ResetBlockedCarryPosition(p);
    fn_80268B3C(p);
}
#endif


extern "C" void fn_802636D0(void) {}

// Keep regional definitions that were present before source-tree consolidation.
#if defined(VERSION_G4SJ01)
extern "C" void fn_802636D4(char* p) {
    U8(p, 0x3fc)++;
    if (U8(p, 0x3fc) < 8) {
        U8(p, 0x3fd) = 0;
    } else if (U8(p, 0x3fc) < 10) {
        U8(p, 0x3fd) = 1;
    } else {
        U8(p, 0x3fd) = 2;
        u8 carrying;
        if (Player_RequestState(p, 0x17)) {
            if (U8(p, 0xd64) == 1 && S32(p, 0xd70) >= 0 && S32(p, 0xd70) < 4)
                carrying = true;
            else
                carrying = false;
        } else {
            carrying = false;
        }
        if (carrying) {
            u32 param = U32(p, 0x4) & 0xffff;
            s32 id = S32(p, 0xd70);
            void* pos = GetPlayerPosition(id);
            void* mgr = GetActorPool();
            Actor_CreateByID(mgr, 0x5448434c, S32(p, 0x3b4), pos, id, -1, param);
        }
    }
    VEC(p, 0x2f4) = lbl_8046B400[U8(p, 0x3fd) + S32(p, 0x3dc) * 3];
    VEC(p, 0x2f4) += VEC(p, 0x8);
    Player_ResetBlockedCarryPosition(p);
    fn_80268B3C(p);
}

#endif
#undef S32
#undef U8
#undef U32
#undef F32
#undef VEC
#include "JSystem/JAudio/JASFakeMatchFSA.h"
#include "JSystem/JMath/JMath.h"
