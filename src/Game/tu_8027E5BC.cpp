#include "Game/RegionalOffsets.h"
#include "types.h"
#define JGEOMETRY_VEC2_EXPLICIT_COPY
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JMath/JMath.h"
#include "JSystem/JGeometry/Box.h"
static inline f32 negativePlayerVelocity(const f32& value) { return -value; }
static inline void boundPlayerVelocity(f32& value, const f32 lower, const f32 upper) {
    if (value < lower) value = lower;
    else if (value > upper) value = upper;
}
static inline bool playerBoxContains(const JGeometry::TBox2f& b, const JGeometry::TVec3<f32>& p) { return p.x >= b.i.x && p.y >= b.i.y && p.x < b.f.x && p.y < b.f.y; }
#include "JSystem/JGeometry/Box.h"
#include "string.h"
#include "Game/PlayerSwim.h"
#include "Game/PlayerWarp.h"
#include "JSystem/JAudio/JASFakeMatchFSA.h"
#include "Game/PlayerFollow.h"
#include "Game/PlayerPush.h"
#include "dolphin/pad.h"
extern "C" JGeometry::TVec3<f32> lbl_8046BF38[];

#define U8(p, o) (*(u8*)((char*)(p) + (o)))
#define S32(p, o) (*(s32*)((char*)(p) + (o)))
#define F32(p, o) (*(f32*)((char*)(p) + (o)))
#define PTR(p, o) (*(void**)((char*)(p) + (o)))
#define VEC(p, o) (*(JGeometry::TVec3<f32>*)((char*)(p) + (o)))

// Turns the fall velocity (y, z) round when the player changes to a side with normal gravity.
static inline void turnPlayerFall(char* p) {
    VEC(p, 0x344).set(F32(p, 0x344), -F32(p, 0x34c), -F32(p, 0x348));
    if (F32(p, 0x34c) < 7.0f) F32(p, 0x34c) = 7.0f;
    else if (F32(p, 0x34c) > 10.0f) F32(p, 0x34c) = 10.0f;
}


#pragma auto_inline off

struct PlayerWalk {
    u8 pad0[8];
    JGeometry::TVec3<f32> pos;
    JGeometry::TVec3<f32> oldPos;
    u8 pad20[0x344-0x20];
    JGeometry::TVec3<f32> velocity;
};

static inline f32 playerWalkStepLength(const JGeometry::TVec2<f32>& step) {
    f32 x2=step.x*step.x;
    f32 y2=step.y*step.y;
    return JGeometry::TUtil<f32>::sqrt(x2+y2);
}

// Per-mode player tables at lbl_8046BDA8.
struct PlayerModeTbl {
    u8 pad0[0x60];
    s32 ids[4];                          // 0x60
    JGeometry::TVec3<f32> ofsA[4];       // 0x70
    JGeometry::TVec3<f32> ofsB[4];       // 0xa0

    static const JGeometry::TVec3<f32>& get(const JGeometry::TVec3<f32>* tbl, s32 i) { return tbl[i]; }
    static s32 getId(const s32* tbl, s32 i) { return tbl[i]; }
};

static inline void copyPlayerDirection(JGeometry::TVec3<f32>& out, const JGeometry::TVec3<f32>& in) {
    const f32* src = &in.x;
    f32* dst = &out.x;
    f32 x = *src++;
    f32 y = *src++;
    *dst++ = x;
    f32 z = *src;
    *dst++ = y;
    *dst = z;
}

extern "C" {
extern const f32 kPlayerZero, lbl_80540364, lbl_80540368, kPlayerActionOne;
extern const f32 lbl_80540390;
extern const f32 kPlayerHalf, lbl_80540384, lbl_80540398;
extern const f32 lbl_805403A4, kPlayerMinusOne, lbl_805403B4, lbl_80540404;
extern const f32 lbl_80540380;
extern const f32 lbl_805403B0, lbl_805403FC, lbl_80540400;
extern void* gGameContext;
extern void* gGraphicsMgr;
bool Player_IsLinked(char*);
s32 Player_GetLinkTargetIndex(char*);
u8 fn_80234ECC(s32);
bool Player_IsPushing(char*);
u8 fn_80241230();
bool fn_802412A4(char*);
bool fn_8022D75C(s32);
s32 Player_GetGroupMemberCount(char*);
bool Player_GetField_0x454(char*);
u8 fn_802341D0(s32);
s32 fn_802487FC(char*);
u8 fn_80241284(char*);
u8 isSamePlayerGroup(s32, s32);
void fn_8022B860(s32, s32);
void fn_8024EFF8(char*, s32);
void UpdateEmitterPosition(void*, void*, s32, s32, s32, s32);
s32 Player_GetFacingByIndex(s32);
s32 Player_GetDirectionByIndex(s32);
extern u32 lbl_8046C0B8[];
extern u32 lbl_8046C0C8[];
bool Player_IsAHeld(char*);
bool Player_IsATriggered(char*);
bool Player_RequestState(char*, s32);
void fn_802416FC(char*, s32);
void fn_8024BAEC(char*);
void fn_8024E3D8(char*);
void PlayPlayerSound(char*, s32);
void fn_802685D4(char*);
void fn_80268B3C(char*);
void fn_80248604(char*);
void fn_8024D134(char*);
void Player_UpdateFacing(char*);
void* GetActorPool();
void* ActorPool_GetByHandle(void*, s32);
f32 fn_801080B8(void*);
void fn_80107360(void*);
void* GetAreaManager();
void* SpawnParticleEffect(s32, void*, s32, s32, s32, s32, s32, s32, f32);
void fn_802BAA00(void*);
void AreaManager_ShakeRoom(void*, s32, s32, f32, f32);
void SpriteMgr_AddWarpEffect(void*, void*, s32, s32, f32, f32);
s32 Player_GetFormation(char*);
s32 GetPlayerLinkTargetIndex(s32);
void fn_802384BC(s32);
u32 getMapCellType(char*, s32);
bool fn_8022B244();
void* GetParticleSystem();
void forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(void*, void*);
void fn_802BAA0C(void*, void*);
f32 Player_GetStickXByIndex(s32);
f32 Player_GetStickYByIndex(s32);
void Player_GetCollisionProbePosition(char*, s32, void*);
s32 fn_802416C4(char*);
void* Player_IsButtonHeld(char*, s32);
u8 fn_80235580(s32);
s32 fn_80240888(char*);
s32 fn_80248778(char*);
JGeometry::TVec3<f32>* GetPlayerPosition(s32);
extern const f32 lbl_80540350, lbl_80540354, lbl_80540358;

extern const f32 lbl_80540348, lbl_8054034C;
extern const f32 lbl_80540368;
extern const f32 kPlayerEpsilonScale, kPlayerWalkSpeedBoost;
extern const f32 lbl_80540388, lbl_8054038C, lbl_80540390, lbl_80540394, lbl_8054039C;
extern const JGeometry::TVec3<f32> lbl_8046BED8[];
bool Player_IsActionTriggered(char*);
bool Player_IsActionHeld(char*);
f32 fn_80246F28(char*);
u8 Player_GetField_0xce8(char* p);
void Player_GetFormationTarget(char*, f32*);
u8 Player_IsBeingCarried(s32);
u8 Player_IsGrabbed(s32);
JGeometry::TVec3<f32>* Fairy_GetField_0x11b4Ptr(char*);
JGeometry::TVec3<f32>* fn_8023E4E4(s32, s32);
bool Player_TryStartAttack(char*);
f32 fn_8022C6AC(s32);
s32 GetPlayerRoom(s32);
void Player_UpdateWalkAnimation(char*);
void fn_80261480(char*);
#pragma opt_propagation off
void fn_8027E5BC(char* p, f32 f) {
    s32 area;
    if (!Player_GetField_0xce8(p)) {
        JGeometry::TVec3<f32> d;
        JGeometry::TVec3<f32> a(VEC(p, 0x3a4));
        a.sub(VEC(p, 0x398));
        d = a;
        f32 speed = f * PSVECMag(&d);
        f = speed * lbl_80540348;
    }
    if (F32(p, 0x3a4) > F32(p, 0x398)) {
        S32(p, 0x3dc) = 0;
        S32(p, 0x3e8) = 0;
        F32(p, 0x8) += f;
        if (F32(p, 0x8) > F32(p, 0x3a4)) {
            F32(p, 0x8) = F32(p, 0x3a4);
        }
    } else if (F32(p, 0x3a4) < F32(p, 0x398)) {
        S32(p, 0x3dc) = 1;
        S32(p, 0x3e8) = 1;
        F32(p, 0x8) -= f;
        if (F32(p, 0x8) < F32(p, 0x3a4)) {
            F32(p, 0x8) = F32(p, 0x3a4);
        }
    }
    if (F32(p, 0x3a8) > F32(p, 0x39c)) {
        S32(p, 0x3dc) = 2;
        S32(p, 0x3e8) = 2;
        if (Player_GetField_0xce8(p) && (S32(p, 0xcf4) == 0x15 || S32(p, 0xcf4) == 0x23) && (area = S32(p, 0x3b4), *(u8*)((s32)GetAreaManager() + 0x10000 + area + 0x31df) != 0)) {
            F32(p, 0xc) += f * lbl_8054034C;
        } else {
            F32(p, 0xc) += f;
        }
        if (F32(p, 0xc) > F32(p, 0x3a8)) {
            F32(p, 0xc) = F32(p, 0x3a8);
        }
    } else if (F32(p, 0x3a8) < F32(p, 0x39c)) {
        S32(p, 0x3dc) = 3;
        S32(p, 0x3e8) = 3;
        if (Player_GetField_0xce8(p) && (S32(p, 0xcf4) == 0x15 || S32(p, 0xcf4) == 0x23) && (area = S32(p, 0x3b4), *(u8*)((s32)GetAreaManager() + 0x10000 + area + 0x31df) != 0)) {
            F32(p, 0xc) -= f * lbl_8054034C;
        } else {
            F32(p, 0xc) -= f;
        }
        if (F32(p, 0xc) < F32(p, 0x3a8)) {
            F32(p, 0xc) = F32(p, 0x3a8);
        }
    }
}
#pragma opt_propagation reset
/* Keeps a target player at +0x11fc (dropped when it leaves the room or gets too far),
 * switches to any clearly closer player, then turns the player (facing +0x3dc/+0x3e8)
 * towards the target in one of four directions; with no target it faces 2. */
void Player_FaceNearestPlayer(char* player) {
    s32 myRoom;
    s32 i;
    f32 minDist;
    if (S32(player, 0x11fc) >= 0) {
        if (!fn_80235580(S32(player, 0x11fc))) {
            myRoom = S32(player, 0x3b4);
            s32 targetRoom = GetPlayerRoom(S32(player, 0x11fc));
            if (targetRoom == myRoom) {
                if (!((*GetPlayerPosition(S32(player, 0x11fc)) - VEC(player, 0x8)).length() > lbl_80540350)) {
                    goto keepTarget;
                }
            }
        }
        S32(player, 0x11fc) = -1;
    }
keepTarget:
    if (S32(player, 0x11fc) >= 0) {
        minDist = (*GetPlayerPosition(S32(player, 0x11fc)) - VEC(player, 0x8)).length();
    } else {
        minDist = lbl_80540350;
    }
    for (i = 0; i < 4; i++) {
        if (i == S32(player, 0x4)) {
            continue;
        }
        if (Player_GetFormation(player) == 4) {
            s32 state = fn_80248778(player);
            s32 current = fn_80240888(player);
            if (current != state) continue;
        }
        /* only switch when the other player is closer by a margin */
        if ((*GetPlayerPosition(i) - VEC(player, 0x8)).length() < minDist - lbl_80540354) {
            S32(player, 0x11fc) = i;
            minDist = (*GetPlayerPosition(i) - VEC(player, 0x8)).length();
        }
    }
    if (S32(player, 0x11fc) < 0) {
        S32(player, 0x3dc) = 2;
        S32(player, 0x3e8) = 2;
        return;
    }
    JGeometry::TVec3<f32> toTarget(*GetPlayerPosition(S32(player, 0x11fc)) - VEC(player, 0x8));
    f32 angle = JMath::atanTable_.atan2_(toTarget.y, toTarget.x);
    angle *= lbl_80540358;
    s16 ang = (s16)angle;
    if (ang < -0x6000) {
        S32(player, 0x3dc) = 1;
        S32(player, 0x3e8) = 1;
    } else if (ang < -0x2000) {
        S32(player, 0x3dc) = 3;
        S32(player, 0x3e8) = 3;
    } else if (ang < 0x2000) {
        S32(player, 0x3dc) = 0;
        S32(player, 0x3e8) = 0;
    } else if (ang < 0x6000) {
        S32(player, 0x3dc) = 2;
        S32(player, 0x3e8) = 2;
    } else {
        S32(player, 0x3dc) = 1;
        S32(player, 0x3e8) = 1;
    }
}

#pragma opt_propagation off
// Updates the player's facing and 8-way direction: copied from the link target or set by area rules when
// those apply, otherwise from the held D-pad (a diagonal keeps the facing if it's already one of its two).
void Player_UpdateFacing(char* p) {
    PlayerAreaTransition* player = (PlayerAreaTransition*)p;
    if (!fn_80241230() && !fn_802412A4(p) && !U8(p, 0x1214)) {
        if (Player_GetFormation(p) != 4 && Player_IsLinked(p)) {
            if (fn_8022D75C(Player_GetLinkTargetIndex(p))) {
                return;
            }
        }
        if (Player_GetFormation(p) == 3 && Player_GetGroupMemberCount(p) >= 2) {
            u32 room = S32(p, 0x3b4);
            u32 ofs = (u32)GetAreaManager();
            ofs += 0x10000;
            u8* addr=(u8*)ofs;
            ofs=(u32)&addr[room];
            if (*(u8*)(ofs + 0x31df) != 0) {
                s32 dir = lbl_8046C0B8[player->mPlayerIndex];
                player->mFacing = dir;
                player->mDirection = dir;
            } else {
                s32 dir = lbl_8046C0C8[player->mPlayerIndex];
                player->mFacing = dir;
                player->mDirection = dir;
            }
            return;
        }
        if (Player_IsLinked(p) && Player_GetFormation(p) != 5 && Player_GetFormation(p) != 4) {
            player->mFacing = Player_GetFacingByIndex(Player_GetLinkTargetIndex(p));
            player->mDirection = Player_GetDirectionByIndex(Player_GetLinkTargetIndex(p));
            return;
        }
    }
    if (Player_IsButtonHeld(p, PAD_BUTTON_RIGHT) != 0) {
        if (Player_IsButtonHeld(p, PAD_BUTTON_UP) != 0) {
            if (player->mFacing != PLAYER_FACING_RIGHT && player->mFacing != PLAYER_FACING_UP) {
                player->mFacing = PLAYER_FACING_RIGHT;
            }
            player->mDirection = PLAYER_DIR_UP_RIGHT;
        } else if (Player_IsButtonHeld(p, PAD_BUTTON_DOWN) != 0) {
            if (player->mFacing != PLAYER_FACING_RIGHT && player->mFacing != PLAYER_FACING_DOWN) {
                player->mFacing = PLAYER_FACING_RIGHT;
            }
            player->mDirection = PLAYER_DIR_DOWN_RIGHT;
        } else {
            player->mFacing = PLAYER_FACING_RIGHT;
            player->mDirection = PLAYER_DIR_RIGHT;
        }
    } else if (Player_IsButtonHeld(p, PAD_BUTTON_LEFT) != 0) {
        if (Player_IsButtonHeld(p, PAD_BUTTON_UP) != 0) {
            if (player->mFacing != PLAYER_FACING_LEFT && player->mFacing != PLAYER_FACING_UP) {
                player->mFacing = PLAYER_FACING_LEFT;
            }
            player->mDirection = PLAYER_DIR_UP_LEFT;
        } else if (Player_IsButtonHeld(p, PAD_BUTTON_DOWN) != 0) {
            if (player->mFacing != PLAYER_FACING_LEFT && player->mFacing != PLAYER_FACING_DOWN) {
                player->mFacing = PLAYER_FACING_LEFT;
            }
            player->mDirection = PLAYER_DIR_DOWN_LEFT;
        } else {
            player->mFacing = PLAYER_FACING_LEFT;
            player->mDirection = PLAYER_DIR_LEFT;
        }
    } else if (Player_IsButtonHeld(p, PAD_BUTTON_UP) != 0) {
        player->mFacing = PLAYER_FACING_UP;
        player->mDirection = PLAYER_DIR_UP;
    } else if (Player_IsButtonHeld(p, PAD_BUTTON_DOWN) != 0) {
        player->mFacing = PLAYER_FACING_DOWN;
        player->mDirection = PLAYER_DIR_DOWN;
    }
}
#pragma opt_propagation reset
void Player_AdvanceWarpAnimation(char* p) {
    if (U8(p, 0x3fc) < 8) U8(p, 0x3fd) = 0;
    else if (U8(p, 0x3fc) < 16) U8(p, 0x3fd) = 1;
    else if (U8(p, 0x3fc) < 24) U8(p, 0x3fd) = 2;
    else if (U8(p, 0x3fc) < 30) U8(p, 0x3fd) = 3;
    else if (U8(p, 0x3fc) < 36) U8(p, 0x3fd) = 4;
    else if (U8(p, 0x3fc) < 42) U8(p, 0x3fd) = 5;
    else if (U8(p, 0x3fc) < 48) U8(p, 0x3fd) = 4;
    else U8(p, 0x3fd) = 3;
    U8(p, 0x3fc)++;
}

void fn_8027EE84(char* p) {
    U8(p, 0x3f8)++;
    if (U8(p, 0x3f8) >= 16) U8(p, 0x3f8) = 0;
    U8(p, 0x3f9) = (u32)U8(p, 0x3f8) >> 1;
}

// Whether the player stayed in place since the last frame (pos == oldPos).
static inline bool playerPositionSettled(char* p) {
    bool inZ;
    bool inX;
    bool inY;
    inZ = false;
    inY = inZ;
    inX = inZ;
    f32 d;
    f32 eps;
    f32 machineEps = *(f32*)__float_epsilon;
    eps = kPlayerEpsilonScale * machineEps;
    d = F32(p, 0x8) - F32(p, 0x14);
    if (-eps <= d && d <= eps) {
        inX = true;
    }
    if (inX) {
        inX = false;
        d = F32(p, 0xc) - F32(p, 0x18);
        if (-eps <= d && d <= eps) {
            inX = true;
        }
        if (inX) {
            inY = true;
        }
    }
    if (inY) {
        inY = false;
        d = F32(p, 0x10) - F32(p, 0x1c);
        if (-eps <= d && d <= eps) {
            inY = true;
        }
        if (inY) {
            inZ = true;
        }
    }
    return inZ;
}

// Advance the eight-frame walk cycle, resetting it when movement stops.
void Player_UpdateWalkAnimation(char* player) {
    enum { walkTimer = 0x3F8, walkFrame = 0x3F9, cycleTicks = 8 * 3 };
    void* input;
    u8 fastCycle;
    if ((!Player_IsLinked(player) || !fn_80234ECC(Player_GetLinkTargetIndex(player))) && Player_IsPushing(player)) {
        Player_RequestState(player, 0xd);
        goto finish;
    }
    if (S32(player, 0x1240) != 3 && U8(PTR(player, 0xbf0), 0xb7) != 0 &&
        VEC(player, 0x368).squared() <= JGeometry::TUtilf::epsilon() &&
        S32(PTR(player, 0xbf0), 0xa0) == 0) {
        Player_RequestState(player, 0);
        U8(player, walkTimer) = 0;
        goto finish;
    }
    if (U8(PTR(player, 0xbf0), 0xb7) != 0) {
        f32 movement = fn_8022C6AC(S32(player, 4));
        f32 zero = 0.0f;
        if (movement != zero) goto next;
        if (S32(PTR(player, 0xbf0), 0xa0) != 0) goto next;
        U8(player, walkTimer) = 0;
        goto finish;
    }
next:
    input = PTR(player, 0xbf0);
    fastCycle = U8(input, 0xb7);
    if (fastCycle == 0 && playerPositionSettled(player) && S32(input, 0xa0) == 0 && U8(player, 0x434) == 0) {
        Player_RequestState(player, 0);
        U8(player, walkTimer) = 0;
        goto finish;
    }
    if (fastCycle != 0) {
        if (U8(player, walkTimer) % 3 == 0) {
            U8(player, walkTimer) += 2;
        } else {
            U8(player, walkTimer) += 1;
        }
    } else {
        U8(player, walkTimer)++;
    }
    if (U8(player, walkTimer) >= cycleTicks) {
        U8(player, walkTimer) = 0;
    }
finish:
    U8(player, walkFrame) = U8(player, walkTimer) / 3;
}
#pragma opt_propagation reset
void fn_8027F16C(char* p) {
    if (!Player_IsLinked(p) && !Player_IsAHeld(p) && U8(p, 0x1201) != 1)
        fn_802416FC(p, 0x180);
}

void fn_8027F1C8(char* p) {
    JGeometry::TVec3<f32> pos;
    s32 state;
    s32 i;

    if ((U8(gGameContext, 0x82) & (u8)(1 << S32(p, 0x4))) && !Player_GetField_0x454(p)) {
        if (!fn_802341D0(S32(p, 0x4)) || Player_GetField_0xce8(p)) {
            if (PTR(p, 0x1388)) {
                void* mgr = GetParticleSystem();
                forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(*(void**)((char*)mgr + 0xc), PTR(p, 0x1388));
                PTR(p, 0x1388) = 0;
            }
        } else {
            pos.x = F32(p, 0x8);
            pos.y = F32(p, 0xc);
            pos.z = F32(p, 0x10);
            pos.z = kPlayerZero;
            switch (Player_GetFormation(p)) {
            case 0:
                pos.x += lbl_80540364 * (f32)(fn_802487FC(p) - 1);
                break;
            case 1:
                pos.y += lbl_80540364 * (f32)(fn_802487FC(p) - 1);
                break;
            case 2:
                pos.x += lbl_80540364;
                pos.y += lbl_80540364;
                break;
            case 3:
                if (fn_80241284(p)) {
                    pos.x = F32(p, 0x11b4);
                    pos.y = F32(p, 0x11b8);
                    pos.z = F32(p, 0x11bc);
                } else {
                    switch (S32(p, 0x4)) {
                    case 0:
                        pos.y += lbl_80540368;
                        break;
                    case 1:
                        pos.x += lbl_80540368;
                        break;
                    case 2:
                        pos.x -= lbl_80540368;
                        break;
                    case 3:
                        pos.y -= lbl_80540368;
                        break;
                    }
                }
                break;
            }
            if (U8(p, 0x121d) == 0) {
                if (U8(gGameContext, 0x7e) == 0) {
                    if (PTR(p, 0x1388)) {
                        ((void (*)(void*, void*, s32, s32, s32))UpdateEmitterPosition)(PTR(p, 0x1388), &pos, 0, -1, 1);
                    } else {
                        switch (Player_GetFormation(p)) {
                        case 0:
                            PTR(p, 0x1388) = SpawnParticleEffect(S32(p, 0x3b4), &pos, 0x35e, 0, -1, 0, 0, 1, kPlayerActionOne);
                            break;
                        case 1:
                            PTR(p, 0x1388) = SpawnParticleEffect(S32(p, 0x3b4), &pos, 0x360, 0, -1, 0, 0, 1, kPlayerActionOne);
                            break;
                        case 2:
                            PTR(p, 0x1388) = SpawnParticleEffect(S32(p, 0x3b4), &pos, 0x35f, 0, -1, 0, 0, 1, kPlayerActionOne);
                            break;
                        case 3:
                            PTR(p, 0x1388) = SpawnParticleEffect(S32(p, 0x3b4), &pos, 0x361, 0, -1, 0, 0, 1, kPlayerActionOne);
                            break;
                        }
                    }
                } else if (PTR(p, 0x1388)) {
                    void* mgr = GetParticleSystem();
                    forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(*(void**)((char*)mgr + 0xc), PTR(p, 0x1388));
                    PTR(p, 0x1388) = 0;
                }
            } else {
                if (PTR(p, 0x1388)) {
                    void* mgr = GetParticleSystem();
                    forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(*(void**)((char*)mgr + 0xc), PTR(p, 0x1388));
                    PTR(p, 0x1388) = 0;
                }
                switch (Player_GetFormation(p)) {
                case 0:
                    PTR(p, 0x1388) = SpawnParticleEffect(S32(p, 0x3b4), &pos, 0x35e, 0, -1, 0, 0, 1, kPlayerActionOne);
                    SpawnParticleEffect(S32(p, 0x3b4), &pos, 0x1ba, 0, -1, 0, 0, 1, kPlayerActionOne);
                    SpawnParticleEffect(S32(p, 0x3b4), &pos, 0x1bb, 0, -1, 0, 0, 1, kPlayerActionOne);
                    break;
                case 1:
                    PTR(p, 0x1388) = SpawnParticleEffect(S32(p, 0x3b4), &pos, 0x360, 0, -1, 0, 0, 1, kPlayerActionOne);
                    SpawnParticleEffect(S32(p, 0x3b4), &pos, 0x1b8, 0, -1, 0, 0, 1, kPlayerActionOne);
                    SpawnParticleEffect(S32(p, 0x3b4), &pos, 0x1b9, 0, -1, 0, 0, 1, kPlayerActionOne);
                    break;
                case 2:
                    PTR(p, 0x1388) = SpawnParticleEffect(S32(p, 0x3b4), &pos, 0x35f, 0, -1, 0, 0, 1, kPlayerActionOne);
                    SpawnParticleEffect(S32(p, 0x3b4), &pos, 0x1b5, 0, -1, 0, 0, 1, kPlayerActionOne);
                    SpawnParticleEffect(S32(p, 0x3b4), &pos, 0x1b6, 0, -1, 0, 0, 1, kPlayerActionOne);
                    SpawnParticleEffect(S32(p, 0x3b4), &pos, 0x1b7, 0, -1, 0, 0, 1, kPlayerActionOne);
                    break;
                case 3:
                    PTR(p, 0x1388) = SpawnParticleEffect(S32(p, 0x3b4), &pos, 0x361, 0, -1, 0, 0, 1, kPlayerActionOne);
                    SpawnParticleEffect(S32(p, 0x3b4), &pos, 0x1b2, 0, -1, 0, 0, 1, kPlayerActionOne);
                    SpawnParticleEffect(S32(p, 0x3b4), &pos, 0x1b3, 0, -1, 0, 0, 1, kPlayerActionOne);
                    SpawnParticleEffect(S32(p, 0x3b4), &pos, 0x1b4, 0, -1, 0, 0, 1, kPlayerActionOne);
                    break;
                }
                for (i = 0; i < 4; i++) {
                    if (isSamePlayerGroup(S32(p, 0x4), i)) {
                        fn_8022B860(i, 5);
                    }
                }
                U8(p, 0x121d) = 0;
                if (Player_GetFormation(p) != 5 && Player_GetFormation(p) != 4) {
                    fn_8024EFF8(p, 0x37);
                }
            }
        }
    }
}

extern "C" JGeometry::TVec3<f32>* GetPlayerPosition(s32 i);
extern "C" s32 fn_8022E8D4(s32 i);
extern "C" s32 fn_80248778(char* p);
extern const f32 lbl_8046BF98[][4][2];
extern const f32 lbl_8046C018[][4][2];
void fn_8027F854(char* p, JGeometry::TVec3<f32>* out, s32 i) {
    JGeometry::TVec3<f32>* v = GetPlayerPosition(i);
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
    switch (Player_GetFormation(p)) {
    case 3:
        out->x += lbl_8046BF98[i][S32(p, 0x4)][0];
        out->y += lbl_8046BF98[i][S32(p, 0x4)][1];
        break;
    case 2:
        out->x += lbl_8046C018[i][S32(p, 0x4)][0];
        out->y += lbl_8046C018[i][S32(p, 0x4)][1];
        break;
    case 0:
        out->x += lbl_80540368 * (f32)(fn_80248778(p) - fn_8022E8D4(i));
        break;
    case 1:
        out->y += lbl_80540368 * (f32)(fn_80248778(p) - fn_8022E8D4(i));
        break;
    case 5:
        break;
    }
}

void Player_GetFormationTarget(char* p, f32* outp) {
    JGeometry::TVec3<f32>& out = *(JGeometry::TVec3<f32>*)outp;
    s32 area;
    u8* base;
    if (!Player_IsLinked(p) && U8(p, 0x1216)) {
        out = VEC(p, 0x38);
        return;
    }
    if (Player_IsLinked(p)) {
        if (Player_IsGrabbed(Player_GetLinkTargetIndex(p))) {
            out = VEC(p, 0x8);
            return;
        }
        area = S32(p, 0x3b4);
        if (area != GetPlayerRoom(Player_GetLinkTargetIndex(p))) {
            out = VEC(p, 0x8);
            return;
        }
        if (S32(p, 0x1240) == 0x46) {
            out = VEC(p, 0x8);
            return;
        }
        out = *GetPlayerPosition(Player_GetLinkTargetIndex(p));
        if (Player_GetFormation(p) == 5) {
            out.z = F32(p, 0x10);
        }
    } else {
        out = VEC(p, 0x8);
    }
    if (Player_GetFormation(p) != 4 && Player_IsLinked(p) && Player_IsBeingCarried(Player_GetLinkTargetIndex(p))) {
        return;
    }
    if (U8(p, 0x1214) != 0) {
        return;
    }
    switch (Player_GetFormation(p)) {
    case 3:
        if (fn_80241284(p) && Player_GetGroupMemberCount(p) >= 2) {
            JGeometry::TVec3<f32> tmp(*Fairy_GetField_0x11b4Ptr(p));
            out.x = lbl_80540368 * JMath::sincosTable_.mTable[(u16)*(s16*)(p + 0x11c0) >> 5].second + tmp.x;
            area = S32(p, 0x3b4);
            base = (u8*)GetAreaManager() + 0x10000;
            if (base[area + 0x31df] != 0) {
                out.y = lbl_80540384 * -JMath::sincosTable_.mTable[(u16)*(s16*)(p + 0x11c0) >> 5].first + tmp.y;
            } else {
                out.y = lbl_80540368 * JMath::sincosTable_.mTable[(u16)*(s16*)(p + 0x11c0) >> 5].first + tmp.y;
            }
            out.z = tmp.z;
            return;
        }
        if (!Player_IsLinked(p)) {
            return;
        }
        switch (Player_GetLinkTargetIndex(p)) {
        case 0:
            area = S32(p, 0x3b4);
            base = (u8*)GetAreaManager() + 0x10000;
            if (base[area + 0x31df] != 0) {
                out.y -= lbl_80540384;
            } else {
                out.y += lbl_80540368;
            }
            break;
        case 1:
            out.x += lbl_80540368;
            break;
        case 2:
            out.x -= lbl_80540368;
            break;
        case 3:
            area = S32(p, 0x3b4);
            base = (u8*)GetAreaManager() + 0x10000;
            if (base[area + 0x31df] != 0) {
                out.y += lbl_80540384;
            } else {
                out.y -= lbl_80540368;
            }
            break;
        }
        switch (S32(p, 0x4)) {
        case 0:
            area = S32(p, 0x3b4);
            base = (u8*)GetAreaManager() + 0x10000;
            if (base[area + 0x31df] != 0) {
                out.y += lbl_80540384;
            } else {
                out.y -= lbl_80540368;
            }
            break;
        case 1:
            out.x -= lbl_80540368;
            break;
        case 2:
            out.x += lbl_80540368;
            break;
        case 3:
            area = S32(p, 0x3b4);
            base = (u8*)GetAreaManager() + 0x10000;
            if (base[area + 0x31df] != 0) {
                out.y -= lbl_80540384;
            } else {
                out.y += lbl_80540368;
            }
            break;
        }
        break;
    case 2:
        out.x += lbl_80540368 * (f32)(fn_80248778(p) & 1);
        area = S32(p, 0x3b4);
        base = (u8*)GetAreaManager() + 0x10000;
            if (base[area + 0x31df] != 0) {
            f32 v = lbl_80540368 * (f32)(fn_80248778(p) & 2);
            out.y -= v * kPlayerHalf;
        } else {
            f32 v = lbl_80540368 * (f32)(fn_80248778(p) & 2);
            out.y += v * kPlayerHalf;
        }
        break;
    case 0:
        out.x += lbl_80540368 * (f32)fn_80248778(p);
        break;
    case 1:
        area = S32(p, 0x3b4);
        base = (u8*)GetAreaManager() + 0x10000;
            if (base[area + 0x31df] != 0) {
            out.y -= lbl_80540368 * (f32)fn_80248778(p);
        } else {
            out.y += lbl_80540368 * (f32)fn_80248778(p);
        }
        break;
    case 5:
        if (Player_IsLinked(p)) {
            s32 s = fn_80248778(p) * 12;
            JGeometry::TVec3<f32>* q = fn_8023E4E4(Player_GetLinkTargetIndex(p), s);
            out.x = q->x;
            out.y = q->y;
            out.z = q->z;
        } else {
            out = *GetPlayerPosition(S32(p, 0x4));
        }
        break;
    case 4:
        out.x = F32(p, 0x8);
        out.y = F32(p, 0xc);
        out.z = F32(p, 0x10);
        break;
    }
}

#pragma opt_propagation on
// Moves a player swimming in the side view. A linked player follows its place in the formation;
// otherwise A or R starts a stroke that pushes the player the way they face, and they slow down
// between strokes.
extern "C" void fn_80280074(char* player) {
    JGeometry::TVec3<f32> target;
    JGeometry::TVec3<f32> step;
    bool linked = Player_IsLinked(player);
    if (Player_GetFormation(player) == SWIM_FORMATION_SINGLE && fn_80240888(player) == fn_80248778(player)) {
        linked = false;
    }
    if (linked) {
        Player_GetFormationTarget(player, (f32*)&target);
        step = target - VEC(player, SWIM_POSITION);
        step.z = kPlayerZero;
        f32 length = step.length();
        if (length >= lbl_80540388) {
            step.normalize();
            step.scale(lbl_80540388);
            VEC(player, SWIM_POSITION) += step;
        } else {
            F32(player, SWIM_X) = target.x;
            F32(player, SWIM_Y) = target.y;
            F32(player, SWIM_Z) = target.z;
        }
        if (U8(player, SWIM_STROKE_FRAME) == 0) {
            if (Player_IsActionTriggered(player)) {
                U8(player, SWIM_STROKE_FRAME) = 1;
                PlayPlayerSound(player, SWIM_STROKE_SOUND);
            }
        } else {
            U8(player, SWIM_STROKE_FRAME)++;
            if (U8(player, SWIM_STROKE_FRAME) >= SWIM_STROKE_LAST_FRAME) {
                U8(player, SWIM_STROKE_FRAME) = 0;
            }
        }
        return;
    }
    if (Player_IsButtonHeld(player, SWIM_HOLD_STILL_BUTTON)) {
        return;
    }
    f32 speed;
    if (U8(player, SWIM_STROKE_FRAME) == 0) {
        if (Player_IsActionTriggered(player)) {
            U8(player, SWIM_STROKE_FRAME) = 1;
            PlayPlayerSound(player, SWIM_STROKE_SOUND);
            return;
        }
        // Slow down to a speed that depends on the stroke button and the stick
        speed = PSVECMag((Vec*)(player + SWIM_VELOCITY));
        if (Player_IsActionHeld(player)) {
            speed -= lbl_8054038C;
            if (speed < 1.2f) speed = 1.2f;
        } else if (fn_80246F28(player) > kPlayerZero) {
            speed -= lbl_8054038C;
            if (speed < 1.0f) speed = 1.0f;
        } else {
            speed -= lbl_8054038C;
            if (speed < kPlayerZero) speed = kPlayerZero;
        }
        const JGeometry::TVec3<f32>& direction = lbl_8046BF38[S32(player, SWIM_FACING)];
        const f32* src = &direction.x;
        f32 x = *src++;
        f32 y = *src++;
        F32(player, SWIM_VELOCITY_X) = x;
        f32 z = *src;
        F32(player, SWIM_VELOCITY_Y) = y;
        F32(player, SWIM_VELOCITY_Z) = z;
        VEC(player, SWIM_VELOCITY).scale(speed);
        VEC(player, SWIM_POSITION) += VEC(player, SWIM_VELOCITY);
        return;
    }
    u8 strokeFrame = U8(player, SWIM_STROKE_FRAME);
    if (strokeFrame < SWIM_STROKE_PUSH_FRAME) {
        speed = PSVECMag((Vec*)(player + SWIM_VELOCITY));
    } else if (strokeFrame == SWIM_STROKE_PUSH_FRAME) {
        F32(player, SWIM_SINK_SPEED) = lbl_80540394;
        speed = 1.0f;
    } else if (strokeFrame < SWIM_STROKE_GLIDE_FRAME) {
        speed = PSVECMag((Vec*)(player + SWIM_VELOCITY));
        speed += lbl_80540398;
    } else {
        speed = PSVECMag((Vec*)(player + SWIM_VELOCITY));
        speed -= lbl_8054038C;
        if (speed < 1.2f) speed = 1.2f;
    }
    const JGeometry::TVec3<f32>& direction = lbl_8046BF38[S32(player, SWIM_FACING)];
    const f32* src = &direction.x;
    f32 x = *src++;
    f32 y = *src++;
    F32(player, SWIM_VELOCITY_X) = x;
    f32 z = *src;
    F32(player, SWIM_VELOCITY_Y) = y;
    F32(player, SWIM_VELOCITY_Z) = z;
    VEC(player, SWIM_VELOCITY).scale(speed);
    VEC(player, SWIM_POSITION) += VEC(player, SWIM_VELOCITY);
    if (U8(player, SWIM_STROKE_FRAME) >= SWIM_STROKE_LAST_FRAME) U8(player, SWIM_STROKE_FRAME) = 0;
    else U8(player, SWIM_STROKE_FRAME)++;
}
#pragma opt_propagation reset
// Moves the player toward their link target or advances their own movement and timed speed changes.
void fn_802804E0(char* player) {
    f32 speed;
    JGeometry::TVec3<f32> linkPosition;
    JGeometry::TVec3<f32> linkStep;
    bool followingLink = Player_IsLinked(player);
    if (Player_GetFormation(player) == 4 && fn_80240888(player) == fn_80248778(player)) {
        followingLink = false;
    }
    if (followingLink) {
        Player_GetFormationTarget(player, (f32*)&linkPosition);
        linkStep = linkPosition - VEC(player, 0x8);
        linkStep.z = kPlayerZero;
        speed = linkStep.length();
        if (speed >= lbl_80540388) {
            linkStep.normalize();
            linkStep.scale(lbl_80540388);
            VEC(player, 0x8) += linkStep;
        } else {
            F32(player, 0x8) = linkPosition.x;
            F32(player, 0xc) = linkPosition.y;
            F32(player, 0x10) = linkPosition.z;
        }
        if (U8(player, 0x3ff) == 0) {
            if (Player_IsActionTriggered(player)) {
                U8(player, 0x3ff) = 1;
                PlayPlayerSound(player, 0x20039);
            }
        } else {
            U8(player, 0x3ff)++;
            if (U8(player, 0x3ff) >= 0x21) {
                U8(player, 0x3ff) = 0;
            }
        }
        return;
    }
    if (Player_IsButtonHeld(player, 0x40)) {
        return;
    }
    speed = PSVECMag((Vec*)(player + 0x344));
    if (S32(player, 0x430) > 0) {
        speed -= lbl_8054038C;
        if (speed < 0.0f) {
            speed = 0.0f;
        }
    } else if (U8(player, 0x3ff) == 0) {
        if (Player_IsActionTriggered(player)) {
            U8(player, 0x3ff) = 1;
            PlayPlayerSound(player, 0x20039);
        } else if (Player_IsActionHeld(player)) {
            speed -= lbl_8054038C;
            if (speed < 1.2f) {
                speed = 1.2f;
            }
        } else if (fn_80246F28(player) > kPlayerZero) {
            speed -= lbl_8054038C;
            if (speed < 1.0f) {
                speed = 1.0f;
            }
        } else {
            speed -= lbl_8054038C;
            if (speed < kPlayerZero) {
                speed = kPlayerZero;
            }
        }
    } else {
        u8 motionTimer = U8(player, 0x3ff);
        if (motionTimer >= 10) {
            if (motionTimer == 10) {
                F32(player, 0x410) = lbl_80540394;
                speed = 1.0f;
            } else if (motionTimer < 16) {
                speed += lbl_8054039C;
            } else {
                speed -= lbl_8054038C;
                if (speed < 1.2f) {
                    speed = 1.2f;
                }
            }
        }
        if (U8(player, 0x3ff) >= 0x21) {
            U8(player, 0x3ff) = 0;
        } else {
            U8(player, 0x3ff)++;
        }
    }
    const JGeometry::TVec3<f32>& direction = lbl_8046BED8[S32(player, 0x3e8)];
    copyPlayerDirection(VEC(player, 0x344), direction);
    VEC(player, 0x344).scale(speed);
    VEC(player, 0x8) += VEC(player, 0x344);
}

void Player_WalkWithStick(char* player, f32 walkSpeed) {
    // Apply stick movement, blocking upward travel when all probes hit cell type 2.
    JGeometry::TVec3<f32> probePos;
    f32 speedX = walkSpeed;
    f32 speedY = walkSpeed;
    if (U8(player, 0x1216) != 0) {
        return;
    }
    if (JMathInlineVEC::PSVECSquareMag(&VEC(player, 0x35c)) <= kPlayerEpsilonScale * FLT_EPSILON) {
    } else {
        speedX = kPlayerZero;
        speedY = speedX;
    }
    if (U8(player, 0x3c1)) {
        speedX = kPlayerZero;
    }
    if (U8(player, 0x3c2)) {
        speedY = kPlayerZero;
    }
    u32 cellType = getMapCellType(player + 8, S32(player, 0x3b4));
    if ((u16)(cellType - 0x2c) <= 2 || (u16)cellType == 0x2f) {
        speedY *= kPlayerHalf;
    }
    if (((bool (*)())fn_8022B244)() && fn_802416C4(player) == 5) {
        speedX *= kPlayerWalkSpeedBoost;
        speedY *= kPlayerWalkSpeedBoost;
    }
    F32(player, 0x38c) = speedX;
    F32(player, 0x390) = speedY;
    if (speedX * speedX + speedY * speedY <= kPlayerEpsilonScale * FLT_EPSILON) {
        return;
    }
    if (U8(PTR(player, 0xbf0), 0xb7)) {
        return;
    }
    if (Player_IsButtonHeld(player, 0x40)) {
        F32(player, 0x368) = kPlayerZero;
        F32(player, 0x36c) = kPlayerZero;
        return;
    }
    F32(player, 0x8) += speedX * Player_GetStickXByIndex(S32(player, 0x4));
    s32 area = S32(player, 0x3b4);
    if (*(u8*)((s32)GetAreaManager() + 0x10000 + area + 0x31df) != 0) {
        if (Player_GetStickYByIndex(S32(player, 0x4)) > kPlayerZero) {
            s32 probeIndex;
            for (probeIndex = 0; probeIndex < 8; probeIndex++) {
                Player_GetCollisionProbePosition(player, probeIndex, &probePos);
                probePos.y += speedY * -Player_GetStickYByIndex(S32(player, 0x4));
                if ((u16)getMapCellType((char*)&probePos, S32(player, 0x3b4)) != 2) {
                    F32(player, 0xc) += speedY * -Player_GetStickYByIndex(S32(player, 0x4));
                    return;
                }
            }
            F32(player, 0x36c) = kPlayerZero;
            return;
        }
    }
    F32(player, 0xc) += speedY * -Player_GetStickYByIndex(S32(player, 0x4));
}

extern const f32 kPlayerEpsilonScale, lbl_80540378, lbl_805403A8;
bool Player_IsPushing(char*);
bool fn_80240B5C(char*);
bool fn_80270A8C(char*);
bool Player_GetField_0x454(char*);
// Slippery-floor momentum (0x368): on the ground the stick pushes it (a sound plays when the push slows the
// player down), it is clamped to a speed range and added to the position. Cleared when the player can't
// slide, and when off slippery ground unless the cell under them is type 3.
void Player_UpdateIceSlide(char* player) {
    if (Player_IsPushing(player) || fn_80240B5C(player)) {
        F32(player, 0x368) = 0.0f;
        F32(player, 0x36c) = 0.0f;
        F32(player, 0x370) = 0.0f;
        return;
    }
    if (Player_GetField_0xce8(player)) return;
    if (Player_GetField_0x454(player)) return;
    if (fn_80270A8C(player)) return;
    if (U8(PTR(player, 0xbf0), 0xb7) != 0) {
        if (F32(player, 0x10) <= 0.0f) { // on the ground
            if (!Player_IsButtonHeld(player, 0x40)) {
                f32 speedBefore = PSVECMag((JGeometry::TVec3<f32>*)(player + 0x368));
                F32(player, 0x368) += lbl_805403A4 * (F32(player, 0x38c) * Player_GetStickXByIndex(S32(player, 0x4)));
                F32(player, 0x36c) += lbl_805403A4 * (F32(player, 0x390) * -Player_GetStickYByIndex(S32(player, 0x4)));
                if (PSVECMag((JGeometry::TVec3<f32>*)(player + 0x368)) < speedBefore) {
                    PlayPlayerSound(player, 0x20059);
                }
            }
        } else {
            F32(player, 0x368) = 0.0f;
            F32(player, 0x36c) = 0.0f;
        }
        F32(player, 0x370) = 0.0f;
        f32 speed = PSVECMag((JGeometry::TVec3<f32>*)(player + 0x368));
        speed -= lbl_805403A8; // friction
        if (speed < 0.0f) {
            speed = 0.0f;
        } else if (speed >= lbl_80540378) {
            speed = lbl_80540378;
        }
        VEC(player, 0x368).normalize();
        VEC(player, 0x368).scale(speed);
        F32(player, 0x8) += F32(player, 0x368);
        F32(player, 0xc) += F32(player, 0x36c);
    } else if ((u16)getMapCellType(player + 0x14, 0) != 3) {
        F32(player, 0x368) = 0.0f;
        F32(player, 0x36c) = 0.0f;
        F32(player, 0x370) = 0.0f;
    }
}

void fn_80280DD8(char* p) {
    void* emitter = PTR(p, 0x1350);
    if (emitter != NULL) {
        S32(emitter, 0xf4) |= 1;
        S32(emitter, 0x24) = 1;
        PTR(p, 0x1350) = NULL;
    }
    U8(p, 0x484) = 0;
    VEC(p, 8).sub(VEC(p, 8), VEC(p, 0x474));
    F32(p, 0x474) = kPlayerZero;
    F32(p, 0x478) = kPlayerZero;
    F32(p, 0x47c) = kPlayerZero;
    S32(p, 0x464) = 60;
}

s32 Player_CheckPadButtons(char*, s32);
void UpdateEmitterPosition(void*, void*, s32, s32, s32, s32);
// Player state 81: stuck and mashing free. Each d-pad press (left 1, right 2, down 4, up 8) takes 10 off the
// escape timer (+0x46C) and jolts the player 1 unit that way for 5 frames (offset kept at +0x474); the timer
// also runs down by itself. At 0 the player breaks out with two effects and a sound. While held (+0x484),
// the player instead waits out +0x480 and is released.
void Player_UpdateMashFree(char* player) {
 if(U8(player,0x484)!=0) {
 S32(player,0x46c)=0;
 if(S32(player,0x480)>0) S32(player,0x480)--;
 if(S32(player,0x480)<=0 && Player_RequestState(player,0)) fn_8024E3D8(player);
 } else {
 if(S32(player,0x470)>0) {
 S32(player,0x470)--;
 if(S32(player,0x470)==0) {
 VEC(player,8).sub(VEC(player,0x474));
 VEC(player,0x474).setAll(kPlayerZero);
 }
 }
 if((u32)Player_CheckPadButtons(player,15)!=0) {
 S32(player,0x46c)-=10;
 if(S32(player,0x46c)<0) S32(player,0x46c)=0;
 S32(player,0x470)=5;
 VEC(player,8).sub(VEC(player,0x474));
 if((u32)Player_CheckPadButtons(player,2)!=0) VEC(player,0x474).set(kPlayerActionOne,kPlayerZero,kPlayerZero);
 else if((u32)Player_CheckPadButtons(player,1)!=0) VEC(player,0x474).set(kPlayerMinusOne,kPlayerZero,kPlayerZero);
 else if((u32)Player_CheckPadButtons(player,4)!=0) VEC(player,0x474).set(kPlayerZero,kPlayerActionOne,kPlayerZero);
 else VEC(player,0x474).set(kPlayerZero,kPlayerMinusOne,kPlayerZero);
 VEC(player,8).add(VEC(player,0x474));
 } else if(S32(player,0x46c)>0) S32(player,0x46c)--;
 if(S32(player,0x46c)==0 && Player_RequestState(player,0)) {
 SpawnParticleEffect(S32(player,0x3b4),player+8,0x28b,0,1,0,0,1,kPlayerActionOne);
 SpawnParticleEffect(S32(player,0x3b4),player+8,0x28c,0,1,0,0,1,kPlayerActionOne);
 PlayPlayerSound(player,0x2003c);
 }
 }
 fn_80268B3C(player);
 if(PTR(player,0x1350)) ((void(*)(void*,void*,s32,s32,s32))UpdateEmitterPosition)(PTR(player,0x1350),player+8,0,1,1);
}

void fn_802810E4(char* p) {
    U8(p, 0x458) = 0;
    SpawnParticleEffect(S32(p, 0x3b4), p + 8, 0x289, 0, 1, 0, 0, 1, kPlayerActionOne);
    if (PTR(p, 0x1350) == NULL)
        PTR(p, 0x1350) = SpawnParticleEffect(S32(p, 0x3b4), p + 8, 0x28a, 0, 1, 0, 0, 1, kPlayerActionOne);
    if (!Player_IsLinked(p)) fn_8024E3D8(p);
    S32(p, 0x46c) = 300;
    U8(p, 0x484) = 0;
    S32(p, 0x470) = 0;
    F32(p, 0x474) = kPlayerZero;
    F32(p, 0x478) = kPlayerZero;
    F32(p, 0x47c) = kPlayerZero;
    PlayPlayerSound(p, 0x2003b);
}

void fn_802811C0(char* p) {
    void* emitter = PTR(p, 0x132c);
    if (emitter != NULL) {
        S32(emitter, 0xf4) |= 1;
        S32(emitter, 0x24) = 1;
        PTR(p, 0x132c) = NULL;
    }
    emitter = PTR(p, 0x135c);
    if (emitter != NULL) {
        S32(emitter, 0xf4) |= 1;
        S32(emitter, 0x24) = 1;
        PTR(p, 0x135c) = NULL;
    }
    s32 actorId = S32(p, 0xb28);
    if (actorId >= 0) {
        void* actor = ActorPool_GetByHandle(GetActorPool(), actorId);
        if (actor != NULL) fn_802BAA00(actor);
        S32(p, 0xb28) = -1;
    }
}

// Advance player movement and refresh the attached effects when facing changes.
void fn_8028126C(char* player) {
    s32 boundsActorHandle;
    s32 previousFacing = S32(player, 0x3dc);
    if (F32(player, 0x10) <= kPlayerZero && F32(player, 0x34c) <= kPlayerZero) {
        F32(player, 0x34c) = kPlayerZero;
        Player_UpdateFacing(player);
        JMathInlineVEC::PSVECAdd((Vec*)(player + 8), (Vec*)(player + 0x344), (Vec*)(player + 8));
        switch (S32(player, 0x3dc)) {
        case 0:
            F32(player, 0x344) = lbl_805403B0;
            F32(player, 0x348) = kPlayerZero;
            F32(player, 0x34c) = kPlayerZero;
            break;
        case 1:
            F32(player, 0x344) = lbl_805403B4;
            F32(player, 0x348) = kPlayerZero;
            F32(player, 0x34c) = kPlayerZero;
            break;
        case 2:
            F32(player, 0x344) = kPlayerZero;
            F32(player, 0x348) = lbl_805403B0;
            F32(player, 0x34c) = kPlayerZero;
            break;
        case 3:
            F32(player, 0x344) = kPlayerZero;
            F32(player, 0x348) = lbl_805403B4;
            F32(player, 0x34c) = kPlayerZero;
            break;
        }
        S32(player, 0x408)++;
        if (S32(player, 0x408) >= 300 || (u16)getMapCellType(player + 8, S32(player, 0x3b4)) == 0x39) {
            Player_RequestState(player, 0);
        }
    } else {
        F32(player, 0x34c) -= lbl_80540398;
        F32(player, 0x10) += F32(player, 0x34c);
        if (F32(player, 0x10) <= 0.0f) {
            F32(player, 0x34c) = 0.0f;
        }
    }
    boundsActorHandle = S32(player, 0xb28);
    if (boundsActorHandle >= 0) {
        void* boundsActor = ActorPool_GetByHandle(GetActorPool(), boundsActorHandle);
        if (boundsActor != NULL) {
            fn_802BAA0C(boundsActor, player + 0x4c0);
        }
    }
    fn_80268B3C(player);
    U8(player, 0x3f8)++;
    if (U8(player, 0x3f8) >= 0x10) {
        U8(player, 0x3f8) = 0;
    }
    U8(player, 0x3f9) = (u32)U8(player, 0x3f8) >> 1;
    if (previousFacing != S32(player, 0x3dc)) {
        char* emitter = (char*)PTR(player, 0x135c);
        if (emitter != NULL) {
            S32(emitter, 0xf4) |= 1;
            S32(emitter, 0x24) = 1;
            PTR(player, 0x135c) = NULL;
        }
        if (PTR(player, 0x135c) == NULL) {
            switch (S32(player, 0x3dc)) {
            case 0:
                PTR(player, 0x135c) = SpawnParticleEffect(S32(player, 0x3b4), player + 8, 0x248, 0, 0, 0, 0, 1, kPlayerActionOne);
                break;
            case 1:
                PTR(player, 0x135c) = SpawnParticleEffect(S32(player, 0x3b4), player + 8, 0x247, 0, 0, 0, 0, 1, kPlayerActionOne);
                break;
            case 2:
                PTR(player, 0x135c) = SpawnParticleEffect(S32(player, 0x3b4), player + 8, 0x246, 0, -1, 0, 0, 1, kPlayerActionOne);
                break;
            case 3:
                PTR(player, 0x135c) = SpawnParticleEffect(S32(player, 0x3b4), player + 8, 0x249, 0, 0, 0, 0, 1, kPlayerActionOne);
                break;
            }
        }
        if (PTR(player, 0x132c) != NULL) {
            void* particleSystem = GetParticleSystem();
            forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(*(void**)((char*)particleSystem + 0xc), PTR(player, 0x132c));
            PTR(player, 0x132c) = NULL;
        }
        if (PTR(player, 0x132c) == NULL) {
            switch (S32(player, 0x3dc)) {
            case 0:
                PTR(player, 0x132c) = SpawnParticleEffect(S32(player, 0x3b4), player + 8, 0x244, 0, 0, 0, (s32)(player + 0x1330), 1, kPlayerActionOne);
                break;
            case 1:
                PTR(player, 0x132c) = SpawnParticleEffect(S32(player, 0x3b4), player + 8, 0x243, 0, 0, 0, (s32)(player + 0x1330), 1, kPlayerActionOne);
                break;
            case 2:
                PTR(player, 0x132c) = SpawnParticleEffect(S32(player, 0x3b4), player + 8, 0x242, 0, -1, 0, (s32)(player + 0x1330), 1, kPlayerActionOne);
                break;
            case 3:
                PTR(player, 0x132c) = SpawnParticleEffect(S32(player, 0x3b4), player + 8, 0x245, 0, 0, 0, (s32)(player + 0x1330), 1, kPlayerActionOne);
                break;
            }
        }
    }
    if (PTR(player, 0x135c) != NULL) {
        switch (S32(player, 0x3dc)) {
        case 0:
        case 1:
        case 3:
            ((void (*)(void*, void*, s32, s32, s32))UpdateEmitterPosition)(PTR(player, 0x135c), player + 8, 0, 0, 1);
            break;
        case 2:
            ((void (*)(void*, void*, s32, s32, s32))UpdateEmitterPosition)(PTR(player, 0x135c), player + 8, 0, -1, 1);
            break;
        }
    }
    if (PTR(player, 0x132c) != NULL) {
        F32(player, 0x1344) = F32(player, 0x8);
        F32(player, 0x1348) = F32(player, 0xc);
        F32(player, 0x134c) = F32(player, 0x10);
        if (S32(player, 0x3dc) == 2) {
            F32(player, 0x1348) -= lbl_80540380;
        } else if (S32(player, 0x3dc) == 3) {
            F32(player, 0x1348) += lbl_80540380;
        }
        F32(player, 0x1334) = F32(player, 0x1344);
        F32(player, 0x1338) = F32(player, 0x1348);
        F32(player, 0x133c) = F32(player, 0x134c);
    }
}

extern "C" s32 Actor_CreateByID(void*,u32,u32,void*,u32,s32,s32);
extern "C" const JGeometry::TVec3<f32> sPlayerFireOffsets[];
#pragma opt_lifetimes off
// Start both facing-dependent effects and spawn the player's FIRE actor if needed.
void Player_StartFire(char* player) {
    U8(player, 0x458) = 0;
    copyPlayerDirection(VEC(player, FIRE_FACING_OFFSET), sPlayerFireOffsets[S32(player, FIRE_PLAYER_FACING)]);
    if (PTR(player, FIRE_SECOND_EMITTER) == NULL) {
        switch (S32(player, FIRE_PLAYER_FACING)) {
        case PLAYER_FACING_RIGHT:
            PTR(player, FIRE_SECOND_EMITTER) = SpawnParticleEffect(S32(player, FIRE_PLAYER_ROOM), player + FIRE_PLAYER_POS, 0x248, 0, 0, 0, 0, 1, kPlayerActionOne);
            break;
        case PLAYER_FACING_LEFT:
            PTR(player, FIRE_SECOND_EMITTER) = SpawnParticleEffect(S32(player, FIRE_PLAYER_ROOM), player + FIRE_PLAYER_POS, 0x247, 0, 0, 0, 0, 1, kPlayerActionOne);
            break;
        case PLAYER_FACING_DOWN:
            PTR(player, FIRE_SECOND_EMITTER) = SpawnParticleEffect(S32(player, FIRE_PLAYER_ROOM), player + FIRE_PLAYER_POS, 0x246, 0, -1, 0, 0, 1, kPlayerActionOne);
            break;
        case PLAYER_FACING_UP:
            PTR(player, FIRE_SECOND_EMITTER) = SpawnParticleEffect(S32(player, FIRE_PLAYER_ROOM), player + FIRE_PLAYER_POS, 0x249, 0, 0, 0, 0, 1, kPlayerActionOne);
            break;
        }
    }
    if (PTR(player, FIRE_EMITTER) == NULL) {
        switch (S32(player, FIRE_PLAYER_FACING)) {
        case PLAYER_FACING_RIGHT:
            PTR(player, FIRE_EMITTER) = SpawnParticleEffect(S32(player, FIRE_PLAYER_ROOM), player + FIRE_PLAYER_POS, 0x244, 0, 0, 0, (s32)(player + FIRE_CALLBACK), 1, kPlayerActionOne);
            break;
        case PLAYER_FACING_LEFT:
            PTR(player, FIRE_EMITTER) = SpawnParticleEffect(S32(player, FIRE_PLAYER_ROOM), player + FIRE_PLAYER_POS, 0x243, 0, 0, 0, (s32)(player + FIRE_CALLBACK), 1, kPlayerActionOne);
            break;
        case PLAYER_FACING_DOWN:
            PTR(player, FIRE_EMITTER) = SpawnParticleEffect(S32(player, FIRE_PLAYER_ROOM), player + FIRE_PLAYER_POS, 0x242, 0, -1, 0, (s32)(player + FIRE_CALLBACK), 1, kPlayerActionOne);
            break;
        case PLAYER_FACING_UP:
            PTR(player, FIRE_EMITTER) = SpawnParticleEffect(S32(player, FIRE_PLAYER_ROOM), player + FIRE_PLAYER_POS, 0x245, 0, 0, 0, (s32)(player + FIRE_CALLBACK), 1, kPlayerActionOne);
            break;
        }
    }
    if (S32(player, FIRE_ACTOR_INDEX) < 0) {
        u32 playerIndex = S32(player, FIRE_PLAYER_INDEX);
        void* actorPool = GetActorPool();
        S32(player, FIRE_ACTOR_INDEX) = Actor_CreateByID(actorPool, 'FIRE', S32(player, FIRE_PLAYER_ROOM), player + FIRE_PLAYER_POS, (((S32(player, FIRE_PLAYER_FACING) & 3) << 4) | 0x180) | (playerIndex & 3), -1, playerIndex);
    }
    S32(player, 0x408) = 0;
    PlayPlayerSound(player, 0x10014);
    PlayPlayerSound(player, 0x2004c);
}
#pragma opt_lifetimes reset
void Player_EnterDash(char* p) {
    U8(p, 0x11d8) = 0;
    S32(p, 0x11d4) = 10;
    VEC(p, 0x368).set(F32(p, 0x344), F32(p, 0x348), kPlayerZero);
    void* emitter = PTR(p, 0x1354);
    if (emitter != NULL) {
        S32(emitter, 0xf4) |= 1;
        S32(emitter, 0x24) = 1;
        PTR(p, 0x1354) = NULL;
    }
    emitter = PTR(p, 0x1358);
    if (emitter != NULL) {
        S32(emitter, 0xf4) |= 1;
        S32(emitter, 0x24) = 1;
        PTR(p, 0x1358) = NULL;
    }
}

bool Player_IsAttackTriggered(char*);
bool fn_802DEBF8();
// Player state 79 (dash): moves the player by the dash velocity (0x344) plus Player_GetStickXByIndex/Player_GetStickYByIndex
// offsets, steps the 6-phase animation stage (0x3fb) over 20 frames and then returns to state 0;
// after frame 5 an attack cancels into state 9. On the ground it keeps a dust trail emitter
// (or a splash one on tile kind 0x39) running and stops the other one.
void Player_UpdateDash(char* player) {
    s32 room;
    s32 stage;
    if (U8(player, 0x3fa) >= 5) {
        if (Player_IsAttackTriggered(player)) {
            if (!fn_802DEBF8() && Player_RequestState(player, 9)) {
                S32(player, 0x11ac) = 4;
            }
        }
    }
    F32(player, 0x8) += F32(player, 0x344);
    F32(player, 0x8) += Player_GetStickXByIndex(S32(player, 0x4));
    room = S32(player, 0x3b4);
    stage = (s32)GetAreaManager();
    if (*((u8*)(stage + 0x10000 + room + 0x31df)) == 0 || (u16)getMapCellType(player + 8, S32(player, 0x3b4)) != 2) {
        F32(player, 0xc) += F32(player, 0x348);
        F32(player, 0xc) -= Player_GetStickYByIndex(S32(player, 0x4));
    }
    F32(player, 0x368) = kPlayerZero;
    F32(player, 0x36c) = kPlayerZero;
    F32(player, 0x370) = kPlayerZero;
    {
        u8 frame = U8(player, 0x3fa);
        if (frame < 4) {
            U8(player, 0x3fb) = 0;
        } else if (frame < 8) {
            U8(player, 0x3fb) = 1;
        } else if (frame < 11) {
            U8(player, 0x3fb) = 2;
        } else if (frame < 14) {
            U8(player, 0x3fb) = 3;
        } else if (frame < 17) {
            U8(player, 0x3fb) = 4;
        } else if (frame < 20) {
            U8(player, 0x3fb) = 5;
        } else {
            U8(player, 0x3fb) = 5;
            Player_RequestState(player, 0);
        }
    }
    U8(player, 0x3fa)++;
    fn_80268B3C(player);
    if (F32(player, 0x10) <= kPlayerZero) {
        if ((u16)getMapCellType(player + 8, S32(player, 0x3b4)) == 0x39) {
            if (PTR(player, 0x1358) == 0) {
                PTR(player, 0x1358) = SpawnParticleEffect(S32(player, 0x3b4), player + 8, 0x3d4, 0, -1, (s32)(player + 0x13a8), 0, 1, kPlayerActionOne);
            } else {
                ((void (*)(void*, void*, s32, s32, s32))UpdateEmitterPosition)(PTR(player, 0x1358), player + 8, 0, -1, 1);
            }
            char* dust = (char*)PTR(player, 0x1354);
            if (dust != 0) {
                S32(dust, 0xf4) |= 1;
                S32(dust, 0x24) = 1;
                PTR(player, 0x1354) = 0;
            }
        } else {
            if (PTR(player, 0x1354) == 0) {
                PTR(player, 0x1354) = SpawnParticleEffect(S32(player, 0x3b4), player + 8, 0x3d3, 0, -1, (s32)(player + 0x1398), 0, 1, kPlayerActionOne);
            } else {
                ((void (*)(void*, void*, s32, s32, s32))UpdateEmitterPosition)(PTR(player, 0x1354), player + 8, 0, -1, 1);
            }
            char* splash = (char*)PTR(player, 0x1358);
            if (splash != 0) {
                S32(splash, 0xf4) |= 1;
                S32(splash, 0x24) = 1;
                PTR(player, 0x1358) = 0;
            }
        }
    }
}

extern const f32 lbl_8046BE78[];
u8 Player_ShouldResolveLink(char*);
void* Player_IsButtonHeld(char*, s32);
s32 Player_GetFacingByIndex(s32);
s32 Player_GetLinkTargetIndex(char*);
void fn_80281D50(char* p) {
    U8(p, 0x458) = 0;
    if ((u8)Player_ShouldResolveLink(p)) {
        s32 idx = Player_GetFacingByIndex(Player_GetLinkTargetIndex(p));
        S32(p, 0x3dc) = idx;
        S32(p, 0x3e8) = idx;
    } else if (Player_IsButtonHeld(p, 2)) {
        S32(p, 0x3dc) = 0;
        S32(p, 0x3e8) = 0;
    } else if (Player_IsButtonHeld(p, 1)) {
        S32(p, 0x3dc) = 1;
        S32(p, 0x3e8) = 1;
    } else if (Player_IsButtonHeld(p, 8)) {
        S32(p, 0x3dc) = 3;
        S32(p, 0x3e8) = 3;
    } else if (Player_IsButtonHeld(p, 4)) {
        S32(p, 0x3dc) = 2;
        S32(p, 0x3e8) = 2;
    }
    {
        const f32* v = &lbl_8046BE78[S32(p, 0x3dc) * 3];
        F32(p, 0x344) = v[0];
        F32(p, 0x348) = v[1];
        F32(p, 0x34c) = v[2];
    }
    PlayPlayerSound(p, 0x1000c);
    F32(p, 0x368) = kPlayerZero;
    F32(p, 0x36c) = kPlayerZero;
    F32(p, 0x370) = kPlayerZero;
    U8(p, 0x11d8) = 0;
}

void fn_80281E84(char* p) {
    F32(p, 0xc84) = kPlayerActionOne;
    F32(p, 0xc88) = kPlayerActionOne;
    F32(p, 0xc8c) = kPlayerActionOne;
}

extern const f32 lbl_805403B8, lbl_805403BC, lbl_805403C0;
bool fn_802517F8(char*, s32);
bool fn_802518AC(char*, s32);
void fn_80281E98(char* p) {
    if (U8(p, 0x3fc) != 0) {
        U8(p, 0x3fc)--;
    } else {
        F32(p, 0x348) -= 0.1f;
        if (F32(p, 0x348) <= -1.0f) {
            F32(p, 0x348) = -1.0f;
        }
        if (F32(p, 0x344) > kPlayerZero) {
            F32(p, 0x344) += lbl_805403B8;
            if (F32(p, 0x344) > lbl_805403BC || fn_802517F8(p, 0)) {
                F32(p, 0x344) = kPlayerMinusOne;
                F32(p, 0x348) = lbl_80540380;
                F32(p, 0x34c) = kPlayerZero;
                U8(p, 0x3fc) = 10;
                U8(p, 0x3fa)++;
            }
        } else {
            F32(p, 0x344) -= lbl_805403B8;
            if (F32(p, 0x344) < lbl_805403C0 || fn_802517F8(p, 0)) {
                F32(p, 0x344) = kPlayerActionOne;
                F32(p, 0x348) = lbl_80540380;
                F32(p, 0x34c) = kPlayerZero;
                U8(p, 0x3fc) = 10;
                U8(p, 0x3fa)++;
            }
        }
    }
    if (U8(p, 0x3fc) == 0) {
        VEC(p, 8).add(VEC(p, 8), VEC(p, 0x344));
    }
    if ((U8(p, 0x3fa) >= 2 && F32(p, 0x348) <= kPlayerZero) || U8(p, 0x3fd) == 1 || fn_802518AC(p, 0)) {
        U8(p, 0x3fd) = 1;
        F32(p, 0x344) = kPlayerZero;
        F32(p, 0x348) = kPlayerZero;
        F32(p, 0x34c) = kPlayerZero;
        F32(p, 0x10) = kPlayerZero;
        if (F32(p, 0xc8c) >= kPlayerActionOne) {
            Player_RequestState(p, 0);
        }
    } else {
        F32(p, 0xc84) = kPlayerActionOne;
        F32(p, 0xc88) = kPlayerActionOne;
        F32(p, 0xc8c) = kPlayerHalf;
    }
    fn_802685D4(p);
}

void fn_80282094(char* p) {
    U8(p, 0x458) = 0;
    F32(p, 0x344) = kPlayerMinusOne;
    F32(p, 0x348) = lbl_80540380;
    F32(p, 0x34c) = kPlayerZero;
    AreaManager_ShakeRoom(GetAreaManager(), S32(p, 0x3b4), 0, lbl_80540384, kPlayerZero);
    SpriteMgr_AddWarpEffect(PTR(gGraphicsMgr, 0x20), p + 0xcb0, 1, 0, kPlayerActionOne, lbl_805403B4);
    U8(p, 0x3fc) = 20;
}

void fn_8028211C(char* p) {
    if (U8(p, 0xce8) == 1 && (S32(p, 0xcf4) == 0x13 || S32(p, 0xcf4) == 0x16))
        U8(p, 0xce8) = 0;
    U8(p, 0xcea) = 0;
    if (S32(p, 0x3b4) < 8) fn_8024BAEC(p);
}

extern "C" void fn_8030BD3C(void*, s32);
extern "C" const f32 lbl_805403C4, lbl_805403C8, lbl_805403CC, lbl_805403D0, lbl_805403D4, lbl_805403D8, lbl_805403DC, lbl_805403E0, lbl_805403E4, lbl_805403E8, lbl_805403EC, lbl_805403F0;
extern "C" bool fn_80301CD0(s32);
extern "C" void ResetPlayerFade(s32);
extern "C" bool fn_8025190C(char*, u8);
extern "C" bool Player_IsCarrying(char*);
extern "C" bool fn_8022C3AC(s32);
extern "C" void fn_80290D58(char*);
extern "C" void fn_80282178(char* p) {
int area;
S32(p,0x394)++;
if(S32(p,0x394)==0x48) PlayPlayerSound(p,0x10003);
if(U8(p,0x3fc)) {
if(!fn_80301CD0(S32(p,4))) {
if(U8(p,0xcea)==1) {
if(S32(p,0x3b4)<8) VEC(p,0xcb0)=VEC(p,8);
S32(p,0x3b4)=S32(p,0xce4);
VEC(p,8)=VEC(p,0xcd4);
F32(p,0x10)=1.25f;
fn_8030BD3C(PTR(p,0xbec),S32(p,4));
area=S32(p,0x3b4);
if(*(u8*)((u32)GetAreaManager() + 0x10000 + area + 0x31df)) {
if(F32(p,0x348)>-7.0f) F32(p,0x348)=-7.0f;
else if(F32(p,0x348)<-10.0f) F32(p,0x348)=-10.0f;
} else {
turnPlayerFall(p);
}
ResetPlayerFade(S32(p,4));
U8(p,0xcea)=0;
}
U8(p,0x3fc)--;
if(U8(p,0x3fc)==0) {
fn_80290D58(p);
JGeometry::TVec3<f32>* pos = &VEC(p,8);
if(S32(p,0x3b4)<8) SpriteMgr_AddWarpEffect(PTR(gGraphicsMgr,0x20),pos,1,0,kPlayerActionOne,lbl_805403B4);
SpawnParticleEffect(S32(p,0x3b4),p+8,0x17d,1,0,0,0,1,kPlayerActionOne);
U8(p,0x124d)=0;
}
}
} else {
VEC(p,8).add(VEC(p,8),VEC(p,0x344));
VEC(p,8).add(VEC(p,8),VEC(p,0x380));
if(U8(p,0xce8)==1) {
if(S32(p,0xce4)<8) U8(p,0x3fc)=60;
else U8(p,0x3fc)=20;
U8(p,0x124d)=1;
U8(p,0xcea)=1;
}
area=S32(p,0x3b4);
if(*(u8*)((u32)GetAreaManager() + 0x10000 + area + 0x31df)) {
{ f32 limit=6.0f;
F32(p,0x348)+=0.25f;
if(F32(p,0x348)>limit) F32(p,0x348)=limit;
}
area=S32(p,0x3b4);
char* world=(char*)GetAreaManager();
JGeometry::TBox2f box;
JGeometry::TBox2f* bounds = area < 8 ? (JGeometry::TBox2f*)(world+0xcc) : (JGeometry::TBox2f*)(world+0xdc);
((u32*)&box)[0]=((u32*)bounds)[0];
((u32*)&box)[1]=((u32*)bounds)[1];
((u32*)&box)[2]=((u32*)bounds)[2];
((u32*)&box)[3]=((u32*)bounds)[3];
box.i.x-=-16.0f; box.i.y-=-16.0f;
box.f.x+=-16.0f; box.f.y+=-16.0f;
if(fn_8025190C(p,1)) {
Player_RequestState(p,0x4e);
F32(p,0x10)=kPlayerZero;
} else {
if(F32(p,0x348)>=kPlayerZero && (fn_802518AC(p,1) || !playerBoxContains(box,VEC(p,8)))) {
if(Player_IsCarrying(p)) Player_RequestState(p,0x12); else Player_RequestState(p,0);
F32(p,0x10)=kPlayerZero;
} else F32(p,0x10)=1.25f;
}
} else {
{ f32 limit=-6.0f;
F32(p,0x34c)-=0.25f;
if(F32(p,0x34c)<limit) F32(p,0x34c)=limit;
}
if(F32(p,0x10)<kPlayerZero) {
if(Player_IsCarrying(p)) Player_RequestState(p,0x12); else Player_RequestState(p,0);
F32(p,0x10)=kPlayerZero;
}
}

if(F32(p,0x380) > kPlayerZero) {
if(Player_GetStickXByIndex(S32(p,4)) > kPlayerZero) {
F32(p,0x380) += 0.1f;
if(F32(p,0x380) > 1.6f) F32(p,0x380)=1.6f;
} else {
F32(p,0x380) -= 0.1f;
if(F32(p,0x380) < 0.1f) F32(p,0x380)=0.1f;
}
} else if(F32(p,0x380) < kPlayerZero) {
if(Player_GetStickXByIndex(S32(p,4)) < kPlayerZero) {
F32(p,0x380) -= 0.1f;
if(F32(p,0x380) < -1.6f) F32(p,0x380)=-1.6f;
} else {
F32(p,0x380) += 0.1f;
if(F32(p,0x380) > -0.1f) F32(p,0x380)=-0.1f;
}
} else F32(p,0x380) = 0.8f * Player_GetStickXByIndex(S32(p,4));

area=S32(p,0x3b4);
if(!*(u8*)((u32)GetAreaManager() + 0x10000 + area + 0x31df)) {

if(F32(p,0x384) > kPlayerZero) {
if(-Player_GetStickYByIndex(S32(p,4)) > kPlayerZero) {
F32(p,0x384) += 0.1f;
if(F32(p,0x384) > 1.6f) F32(p,0x384)=1.6f;
} else {
F32(p,0x384) -= 0.1f;
if(F32(p,0x384) < 0.1f) F32(p,0x384)=0.1f;
}
} else if(F32(p,0x384) < kPlayerZero) {
if(-Player_GetStickYByIndex(S32(p,4)) < kPlayerZero) {
F32(p,0x384) -= 0.1f;
if(F32(p,0x384) < -1.6f) F32(p,0x384)=-1.6f;
} else {
F32(p,0x384) += 0.1f;
if(F32(p,0x384) > -0.1f) F32(p,0x384)=-0.1f;
}
} else F32(p,0x384) = 0.8f * -Player_GetStickYByIndex(S32(p,4));

}
if(!U8(p,0xce8) && fn_8022C3AC(S32(p,4))) Player_RequestState(p,5);
}
fn_802685D4(p);
if(Player_IsCarrying(p)) {
F32(p,0x2f4)=kPlayerZero;
F32(p,0x2f8)=kPlayerZero;
F32(p,0x2fc)=18.0f;
VEC(p,0x2f4).add(VEC(p,0x2f4),VEC(p,8));
if(F32(p,0x34c)<kPlayerMinusOne) U8(p,0x3f9)=1; else U8(p,0x3f9)=0;
}
}

void fn_8028286C(char* p) {
    F32(p, 0x344) = F32(p, 0x374);
    F32(p, 0x348) = F32(p, 0x378);
    F32(p, 0x34c) = F32(p, 0x37c);
    F32(p, 0x380) = kPlayerZero;
    F32(p, 0x384) = kPlayerZero;
    F32(p, 0x388) = kPlayerZero;
    U8(p, 0x458) = 0;
    S32(p, 0x394) = 0;
    U8(p, 0xcea) = 0;
}

void fn_802828A8(char* p) {
    u32 area;
    void* actor = ActorPool_GetByHandle(GetActorPool(), S32(p, 0xd8c));
    if (actor != NULL) {
        area = S32(p, 0x3b4);
        u8* base = (u8*)GetAreaManager();
        if (base[0x10000 + area + 0x31df] != 0) {
            f32 speed = -fn_801080B8(actor);
            F32(p, 0x374) = kPlayerZero;
            F32(p, 0x378) = speed;
            F32(p, 0x37c) = kPlayerZero;
        } else {
            f32 speed = fn_801080B8(actor);
            F32(p, 0x374) = kPlayerZero;
            F32(p, 0x378) = kPlayerZero;
            F32(p, 0x37c) = speed;
        }
    }
    S32(p, 0xd8c) = -1;
    U8(p, 0xd90) = 0;
}

void fn_80282958(char* p) {
    void* actor = ActorPool_GetByHandle(GetActorPool(), S32(p, 0xd8c));
    if (actor != NULL) {
        F32(p, 8) = F32(actor, 0xc);
        F32(p, 0xc) = F32(actor, 0x10);
        F32(p, 0x10) = F32(actor, 0x14);
        F32(p, 0xc) -= lbl_80540368;
    }
    F32(p, 0x10) = kPlayerZero;
    if (Player_IsATriggered(p) || U8(p, 0xd90) == 1) {
        U8(p, 0x124d) = 0;
        if (Player_RequestState(p, 0x4d)) {
            if (actor != NULL) fn_80107360(actor);
            fn_802685D4(p);
        }
    }
    fn_8024BAEC(p);
}

void fn_80282A24(char* p) {
    U8(p, 0x124d) = 1;
    U8(p, 0x458) = 0;
    void* actor = ActorPool_GetByHandle(GetActorPool(), S32(p, 0xd8c));
    if (actor != NULL) {
        F32(p, 8) = F32(actor, 0xc);
        F32(p, 0xc) = F32(actor, 0x10);
        F32(p, 0x10) = F32(actor, 0x14);
        F32(p, 0xc) -= lbl_80540368;
    }
    F32(p, 0x10) = kPlayerZero;
    U8(p, 0xd90) = 0;
}

void fn_80282AA8(char* p) {
    s32 st = S32(p, 0x1244);
    if (st == 15) return;
    if (st == 16) return;
    S32(p, 0xbe4) = 0;
    U8(p, 0xbe8) = 0;
}

extern "C" s32 fn_8024189C(char*);
extern "C" bool Tile_IsSwimmable(char*, s32);
extern "C" void fn_80242DAC(char*);
extern "C" const f32 lbl_805403D4, lbl_805403A8, lbl_805403F4;
#pragma opt_common_subs off
extern "C" void fn_80282ACC(char* player) {
    // Updates a player swimming in a room seen from the side: bubbles, animation, movement, facing and slow sinking.
    // Leaves the state when the player has no health left or is no longer in water.
    int bubbleGain;
    if (fn_8024189C(player) <= 0 && Player_RequestState(player, PLAYER_STATE_NO_HEALTH)) return;
    if (Player_IsLinked(player) && U8(player, SWIM_CARRIED_BY_LINK)) {
        S32(player, SWIM_ROOM) = GetPlayerRoom(Player_GetLinkTargetIndex(player));
        VEC(player, SWIM_POSITION) = *GetPlayerPosition(Player_GetLinkTargetIndex(player));
        s32 room = S32(player, SWIM_ROOM);
        u8 (*roomManager)[0x10000] = (u8 (*)[0x10000])GetAreaManager();
        // Byte 0x131df + room: the room is seen from the side.
        if (roomManager[1][room + 0x31df] == 0) Player_RequestState(player, PLAYER_STATE_SWIM);
        return;
    }
    // Moving fast fills the bubble meter faster: by -2 to 7 a frame instead of -4 to 5.
    if (PSVECMag(&VEC(player, SWIM_VELOCITY)) > kPlayerActionOne) {
        u32* seed = (u32*)((u8*)gGameContext + GAME_RNG_SEED);
        *seed = *seed * 0x19660d + 0x3c6ef35f;
        union { u32 u; f32 f; } random;
        random.u = (*seed >> 9) | 0x3f800000;
        bubbleGain = (int)(lbl_80540354 * (random.f - kPlayerActionOne)) - 2;
    } else {
        u32* seed = (u32*)((u8*)gGameContext + GAME_RNG_SEED);
        *seed = *seed * 0x19660d + 0x3c6ef35f;
        union { u32 u; f32 f; } random;
        random.u = (*seed >> 9) | 0x3f800000;
        bubbleGain = (int)(lbl_80540354 * (random.f - kPlayerActionOne)) - 4;
    }
    if (U8(player, SWIM_BUBBLE_METER) + bubbleGain >= 0) U8(player, SWIM_BUBBLE_METER) += bubbleGain;
    if (U8(player, SWIM_BUBBLE_METER) >= SWIM_BUBBLE_METER_FULL) {
        U8(player, SWIM_BUBBLE_METER) = 0;
        JGeometry::TVec3<f32> bubblePos(VEC(player, SWIM_POSITION));
        if (S32(player, SWIM_SPRITE_FACING) == PLAYER_FACING_RIGHT) bubblePos.x += lbl_805403D4;
        else if (S32(player, SWIM_SPRITE_FACING) == PLAYER_FACING_LEFT) bubblePos.x -= lbl_805403D4;
        s32 playerIndex = S32(player, 4);
        Actor_CreateByID(GetActorPool(), SWIM_BUBBLE_ACTOR, S32(player, SWIM_ROOM), &bubblePos, (playerIndex & 3) | 0xc, -1, playerIndex);
    }
    if (PSVECMag(&VEC(player, SWIM_VELOCITY)) > kPlayerActionOne) U8(player, SWIM_ANIM_TIMER) += 2;
    else U8(player, SWIM_ANIM_TIMER) += 1;
    if (U8(player, SWIM_ANIM_TIMER) >= SWIM_ANIM_CYCLE) U8(player, SWIM_ANIM_TIMER) = 0;
    // Pictures 0 to 3 paddle, 4 to 7 make a stroke.
    if (U8(player, SWIM_STROKE_FRAME) == 0) U8(player, SWIM_ANIM_FRAME) = (int)U8(player, SWIM_ANIM_TIMER) / 6;
    else if (U8(player, SWIM_STROKE_FRAME) < 7) U8(player, SWIM_ANIM_FRAME) = 4;
    else if (U8(player, SWIM_STROKE_FRAME) < 13) U8(player, SWIM_ANIM_FRAME) = 5;
    else if (U8(player, SWIM_STROKE_FRAME) < 19) U8(player, SWIM_ANIM_FRAME) = 6;
    else U8(player, SWIM_ANIM_FRAME) = 7;
    fn_80280074(player); // moves the player
    fn_80242DAC(player);
    if (Player_IsButtonHeld(player, SWIM_FACE_FRONT_BUTTON)) {
        S32(player, SWIM_SPRITE_FACING) = PLAYER_FACING_DOWN;
        S32(player, SWIM_FACING) = PLAYER_FACING_DOWN;
    } else {
        if (Player_GetFormation(player) == SWIM_FORMATION_SINGLE) {
            s32 target = fn_80248778(player);
            s32 current = fn_80240888(player);
            if (current != target) {
                Player_FaceNearestPlayer(player); // faces the nearest other player
                goto sink;
            }
        }
        Player_UpdateFacing(player); // faces where the player steers
    }
sink:
    F32(player, SWIM_Y) += F32(player, SWIM_SINK_SPEED);
    F32(player, SWIM_SINK_SPEED) += lbl_805403A8;
    if (F32(player, SWIM_SINK_SPEED) >= lbl_805403F4) F32(player, SWIM_SINK_SPEED) = lbl_805403F4;
    if (!Tile_IsSwimmable(player + SWIM_POSITION, S32(player, SWIM_ROOM))) Player_RequestState(player, PLAYER_STATE_NORMAL); // out of the water
    fn_80268B3C(player);
}
#pragma opt_common_subs on
u8 Player_IsEnabled(s32);
extern "C" u8 Player_IsInSameGroup(char*, s32);
s32 fn_8024189C(char*);
s32 GetPlayerFormation(s32);
void fn_8023E080(s32, s32);
void fn_80282E6C(char* p) {
    U8(p, 0x458) = 0;
    F32(p, 0x344) = kPlayerZero;
    F32(p, 0x348) = kPlayerZero;
    F32(p, 0x34c) = kPlayerZero;
    F32(p, 0x414) = kPlayerZero;
    F32(p, 0x418) = kPlayerZero;
    F32(p, 0x41c) = kPlayerZero;
    U8(p, 0x3ff) = 0;
    F32(p, 0x410) = kPlayerZero;
    U8(p, 0x402) = 0;
    F32(p, 0x10) = kPlayerZero;
    s32 state = S32(p, 0x1248);
    if (state != 0x1b && state != 0x3 && state != 0x1d) {
        PlayPlayerSound(p, 0x2003a);
    }
    if (Player_IsLinked(p)) {
        s32 target = Player_GetFacingByIndex(Player_GetLinkTargetIndex(p));
        S32(p, 0x3e8) = target;
        S32(p, 0x3dc) = target;
    }
    if (U8(p, 0xbe8) == 0) {
        S32(p, 0xbe4) = 0x258;
        U8(p, 0xbe8) = 1;
    }
    if (!Player_ShouldResolveLink(p) && S32(p, 0x1248) != 0xf && S32(p, 0x1248) != 0x10) {
        if (S32(p, 0x1248) == 0x27) {
            S32(p, 0xd28) = 0;
        } else {
            S32(p, 0xd28) = S32(p, 0x3b4);
        }
        s32 i = 0;
        do {
            if (Player_IsEnabled(i) && Player_IsInSameGroup(p, i) && GetPlayerFormation(i) != 4) {
                fn_8023E080(i, S32(p, 0xd28));
            }
            i++;
        } while (i < 4);
    }
}

void fn_80282FC8(char* p) {
    U8(p, 0x42c) = 0;
    S32(p, 0x430) = 0;
    U8(p, 0x42d) = 0;
    U8(p, 0x400) = 0;
}

void fn_80231928(s32);
void ResolveLinkedPlayerIndex(s32);
bool fn_8022B7C4();
bool Tile_IsSwimmable(char*, s32);
bool fn_8024B24C(char*);
void fn_80242DAC(char*);
extern const f32 lbl_805403B8;
#pragma opt_propagation off
void fn_80282FE0(char* this_) {
    char* p=this_;
    PlayerWalk* player=(PlayerWalk*)p;
    s32 i;
    s32 t;
    s32 area;
    f32 dx, dy, dist;

    if (fn_8024189C(p) <= 0 && Player_RequestState(p, 0x33)) {
        return;
    }
    if (Player_IsLinked(p) && U8(p, 0x1215) != 0) {
        S32(p, 0x3b4) = GetPlayerRoom(Player_GetLinkTargetIndex(p));
        VEC(p, 0x8) = *GetPlayerPosition(Player_GetLinkTargetIndex(p));
        area = S32(p, 0x3b4);
        u8* table=(u8*)GetAreaManager()+0x10000;
        if (table[area+0x31df] != 0) {
            Player_RequestState(p, 0x4b);
        }
        return;
    }
    F32(p, 0x10) = kPlayerZero;
    if (PSVECMag(&player->velocity) > kPlayerActionOne) {
        U8(p, 0x3f8) += 2;
    } else {
        U8(p, 0x3f8) += 1;
    }
    if (U8(p, 0x3f8) >= 0x18) {
        U8(p, 0x3f8) = 0;
    }
    if (Player_ShouldResolveLink(p)) {
        if (S32(p, 0xbe0) > 0) {
            S32(p, 0xbe0) -= 1;
        }
        if (S32(p, 0x430) > 0 && U8(p, 0x400) == 0) {
            S32(p, 0x430) -= 1;
        }
        if (U8(p, 0x42d) == 1) {
            U8(p, 0x42c) = 0;
            U8(p, 0x42d) = 0;
            S32(p, 0x430) = 0x5a;
            player->velocity.x = kPlayerZero;
            player->velocity.y = kPlayerZero;
            player->velocity.z = kPlayerZero;
            SpawnParticleEffect(S32(p, 0x3b4), p + 8, 0x15b, 0, 1, 0, 0, 1, kPlayerActionOne);
            SpawnParticleEffect(S32(p, 0x3b4), p + 8, 0x15c, -1, 0, 0, 0, 1, kPlayerActionOne);
            PlayPlayerSound(p, 0x20041);
            PlayPlayerSound(p, 0x1000f);
        } else {
            if (Player_GetFormation(p) == 4) {
                if (fn_80240888(p) != fn_80248778(p)) {
                    if (U8(p, 0x42c) == 1) {
                        U8(p, 0x42c) = 0;
                        S32(p, 0xbe0) = 0;
                        SpawnParticleEffect(S32(p, 0x3b4), p + 8, 0x15b, 0, 1, 0, 0, 1, kPlayerActionOne);
                        SpawnParticleEffect(S32(p, 0x3b4), p + 8, 0x15c, -1, 0, 0, 0, 1, kPlayerActionOne);
                    }
                    goto tail;
                }
            }
            ResolveLinkedPlayerIndex(S32(p, 4));
            if (!fn_8022B7C4()) {
                if (U8(p, 0x42c) == 1) {
                    U8(p, 0x42c) = 0;
                    S32(p, 0xbe0) = 0;
                    SpawnParticleEffect(S32(p, 0x3b4), p + 8, 0x15b, 0, 1, 0, 0, 1, kPlayerActionOne);
                    SpawnParticleEffect(S32(p, 0x3b4), p + 8, 0x15c, -1, 0, 0, 0, 1, kPlayerActionOne);
                    PlayPlayerSound(p, 0x20041);
                }
            } else if (U8(p, 0x42c) == 0) {
                U8(p, 0x42c) = 1;
                S32(p, 0xbe0) = 300;
                SpawnParticleEffect(S32(p, 0x3b4), p + 8, 0x15b, 0, 1, 0, 0, 1, kPlayerActionOne);
                SpawnParticleEffect(S32(p, 0x3b4), p + 8, 0x15c, -1, 0, 0, 0, 1, kPlayerActionOne);
                PlayPlayerSound(p, 0x20040);
            }
        }
    } else {
        if (S32(p, 0x430) <= 0) {
            if (Player_IsAttackTriggered(p)) {
                if (U8(p, 0x42c) == 1) {
                    U8(p, 0x42c) = 0;
                    S32(p, 0xbe0) = 0;
                    SpawnParticleEffect(S32(p, 0x3b4), p + 8, 0x15b, 0, 1, 0, 0, 1, kPlayerActionOne);
                    SpawnParticleEffect(S32(p, 0x3b4), p + 8, 0x15c, -1, 0, 0, 0, 1, kPlayerActionOne);
                    PlayPlayerSound(p, 0x20041);
                } else {
                    U8(p, 0x42c) = 1;
                    S32(p, 0xbe0) = 0x12c;
                    SpawnParticleEffect(S32(p, 0x3b4), p + 8, 0x15b, 0, 1, 0, 0, 1, kPlayerActionOne);
                    SpawnParticleEffect(S32(p, 0x3b4), p + 8, 0x15c, -1, 0, 0, 0, 1, kPlayerActionOne);
                    PlayPlayerSound(p, 0x20040);
                }
            }
        } else if (U8(p, 0x400) == 0) {
            S32(p, 0x430) -= 1;
        }
        if (S32(p, 0xbe0) > 0) {
            S32(p, 0xbe0) -= 1;
            if (S32(p, 0xbe0) == 0) {
                U8(p, 0x42c) = 0;
                S32(p, 0x430) = 0x5a;
                player->velocity.x = kPlayerZero;
                player->velocity.y = kPlayerZero;
                player->velocity.z = kPlayerZero;
                SpawnParticleEffect(S32(p, 0x3b4), p + 8, 0x15b, 0, 1, 0, 0, 1, kPlayerActionOne);
                SpawnParticleEffect(S32(p, 0x3b4), p + 8, 0x15c, -1, 0, 0, 0, 1, kPlayerActionOne);
                PlayPlayerSound(p, 0x20041);
                PlayPlayerSound(p, 0x1000f);
                for (i = 0; i < 4; i++) {
                    if (i != S32(p, 4) && Player_IsInSameGroup(p, i)) {
                        fn_80231928(i);
                    }
                }
            }
        }
    }
tail:
    fn_802804E0(p);
    fn_80242DAC(p);
    if (Player_GetFormation(p) == 4) {
        if (fn_80240888(p) != fn_80248778(p)) {
            Player_FaceNearestPlayer(p);
            goto tail2;
        }
    }
    Player_UpdateFacing(p);
tail2:
    if (!Tile_IsSwimmable(p + 8, S32(p, 0x3b4)) || fn_8024B24C(p)) {
        Player_RequestState(p, 0);
    }
    fn_80268B3C(p);
    dx = F32(p, 0x8);
    dy = F32(p, 0xc);
    dx -= F32(p, 0x14);
    dy -= F32(p, 0x18);
    const JGeometry::TVec2<f32>& delta=JGeometry::TVec2<f32>(dx,dy);
    dist=playerWalkStepLength(delta);
    if (dist > kPlayerActionOne) {
        U8(p, 0x401) += 6;
    } else if (dist > lbl_805403B8) {
        U8(p, 0x401) += 3;
    } else {
        U8(p, 0x401) += 1;
    }
    if (U8(p, 0x401) >= 0x28 && kPlayerZero == F32(p, 0x10)) {
        SpawnParticleEffect(S32(p, 0x3b4), p + 8, 0x54e, -1, 0, 0, 0, 1, kPlayerActionOne);
        U8(p, 0x401) = 0;
    }
    if (U8(p, 0x42c) == 1) {
        U8(p, 0x400) += 1;
        if (U8(p, 0x400) > 8) {
            U8(p, 0x400) = 8;
        }
    } else if (U8(p, 0x400) != 0) {
        U8(p, 0x400) -= 1;
    }
    if (S32(p, 0x430) > 0) {
        U8(p, 0x3fb) = 3;
        if (S32(p, 0x430) > 0x54) {
            U8(p, 0x3f9) = (0x5a - S32(p, 0x430)) / 2;
        } else {
            U8(p, 0x3f9) = ((((0x54 - S32(p, 0x430)) / 6) & 3) + 3);
        }
    } else if (U8(p, 0x42c) == 1 && U8(p, 0x400) >= 8) {
        U8(p, 0x3fb) = 1;
        U8(p, 0x3f9) = U8(p, 0x3f8) / 6;
    } else if (U8(p, 0x3ff) != 0 && U8(p, 0x3ff) < 0x18) {
        U8(p, 0x3fb) = 2;
        U8(p, 0x3f9) = U8(p, 0x3ff) / 6;
    } else {
        U8(p, 0x3fb) = 0;
        U8(p, 0x3f9) = U8(p, 0x3f8) / 6;
    }
}
#pragma opt_propagation reset
void fn_80283848(char* p) {
    U8(p, 0x458) = 0;
    F32(p, 0x344) = kPlayerZero;
    F32(p, 0x348) = kPlayerZero;
    F32(p, 0x34c) = kPlayerZero;
    F32(p, 0x414) = kPlayerZero;
    F32(p, 0x418) = kPlayerZero;
    F32(p, 0x41c) = kPlayerZero;
    U8(p, 0x3ff) = 0;
    U8(p, 0x400) = 0;
    U8(p, 0x401) = 0;
    F32(p, 0x410) = kPlayerZero;
    U8(p, 0x42c) = 0;
    S32(p, 0xbe0) = 0;
    U8(p, 0x42d) = 0;
    S32(p, 0x430) = 0;
    if (S32(p, 0x44c) == 0 && S32(p, 0x1248) != 0x1b &&
        S32(p, 0x1248) != 3 && S32(p, 0x1248) != 0x1d) {
        SpawnParticleEffect(S32(p, 0x3b4), p + 8, 0x15b, 0, 1, 0, 0, 1, kPlayerActionOne);
        SpawnParticleEffect(S32(p, 0x3b4), p + 8, 0x15c, -1, 0, 0, 0, 1, kPlayerActionOne);
        PlayPlayerSound(p, 0x2003a);
        S32(p, 0x44c) = 5;
    }
}

void fn_80283944(void) {
}

s32 fn_80303750(s32);
void fn_8030BD3C(void*, s32);
void fn_80290E90(char*);
void fn_80290D58(char*);
s32 fn_8024189C(char*);
s32 Game_CountActivePlayers(void*);
void fn_80283948(char* player) { // Update the state 0x49 animation and respond to directional input.
    if (U8(player, 0xce8) == 1) {
        S32(player, WARP_ROOM) = S32(player, WARP_DESTINATION_ROOM);
        VEC(player, WARP_POSITION) = VEC(player, WARP_DESTINATION_POSITION);
        if (S32(player, WARP_DESTINATION_ROOM) == S32(player, WARP_SOURCE_ROOM) || Player_IsLinked(player) || !(u8)fn_80303750(S32(player, WARP_PLAYER_INDEX))) {
            fn_8030BD3C(PTR(player, WARP_ROOM_VIEW), S32(player, WARP_PLAYER_INDEX));
            fn_80290E90(player);
            fn_80290D58(player);
        } else {
            return;
        }
    }
    if (fn_8024189C(player) <= 0) {
        U8(player, WARP_STATE_LOCKED) = 0;
        Player_RequestState(player, 0x33);
    } else if (S32(player, 0x1178) == 2) {
        U8(player, WARP_FRAMES) += 1;
        if (U8(player, WARP_FRAMES) >= 0x24) {
            U8(player, WARP_FRAMES) = 0;
        }
        if (U8(player, WARP_FRAMES) < 6) {
            U8(player, WARP_ANIMATION_PHASE) = 0;
        } else if (U8(player, WARP_FRAMES) < 0xc) {
            U8(player, WARP_ANIMATION_PHASE) = 1;
        } else if (U8(player, WARP_FRAMES) < 0x12) {
            U8(player, WARP_ANIMATION_PHASE) = 0;
        } else if (U8(player, WARP_FRAMES) < 0x18) {
            U8(player, WARP_ANIMATION_PHASE) = 2;
        } else if (U8(player, WARP_FRAMES) < 0x1e) {
            U8(player, WARP_ANIMATION_PHASE) = 3;
        } else {
            U8(player, WARP_ANIMATION_PHASE) = 2;
        }
    } else {
        if ((u32)Player_CheckPadButtons(player, 0xf) != 0) {
            U8(player, WARP_FRAMES) += 1;
            U8(player, 0x3fa) = 0;
            U8(player, 0x3f8) = 0;
            U8(player, 0x3f9) += 1;
            if (S32(player, 0x1178) == 1) {
                if (Game_CountActivePlayers(gGameContext) <= 1) {
                    if (U8(player, WARP_FRAMES) >= 0xf) {
                        U8(player, WARP_STATE_LOCKED) = 0;
                        Player_RequestState(player, 0);
                    }
                } else if (U8(player, WARP_FRAMES) >= 0x1e) {
                    U8(player, WARP_STATE_LOCKED) = 0;
                    Player_RequestState(player, 0);
                }
            }
        } else {
            U8(player, 0x3fa) += 1;
            if (U8(player, 0x3fa) >= 0x14) {
                U8(player, 0x3fa) = 0;
                if (U8(player, WARP_FRAMES) != 0) {
                    U8(player, WARP_FRAMES) -= 1;
                }
            }
        }
        if (S32(player, 0x1178) == 0) {
            if (U8(player, WARP_FRAMES) < 4) {
                U8(player, 0x3f8) += 1;
                if (U8(player, 0x3f8) >= 5) {
                    U8(player, 0x3f8) = 0;
                    U8(player, 0x3f9) += 1;
                }
                U8(player, WARP_ANIMATION_PHASE) = 0;
            } else {
                U8(player, 0x3f8) += 1;
                if (U8(player, 0x3f8) >= 6) {
                    U8(player, 0x3f8) = 0;
                    U8(player, 0x3f9) += 1;
                }
                if ((U8(player, 0x3f9) & 3) == 1) {
                    U8(player, WARP_ANIMATION_PHASE) = 1;
                } else if ((U8(player, 0x3f9) & 3) == 3) {
                    U8(player, WARP_ANIMATION_PHASE) = 2;
                } else {
                    U8(player, WARP_ANIMATION_PHASE) = 0;
                }
            }
        } else if (U8(player, WARP_FRAMES) < 4) {
            U8(player, 0x3f8) += 1;
            if (U8(player, 0x3f8) >= 5) {
                U8(player, 0x3f8) = 0;
                U8(player, 0x3f9) += 1;
            }
            U8(player, WARP_ANIMATION_PHASE) = U8(player, 0x3f9) & 1;
        } else {
            U8(player, 0x3f8) += 1;
            if (U8(player, 0x3f8) >= 6) {
                U8(player, 0x3f8) = 0;
                U8(player, 0x3f9) += 1;
            }
            if ((U8(player, 0x3f9) & 3) == 1) {
                U8(player, WARP_ANIMATION_PHASE) = 3;
            } else if ((U8(player, 0x3f9) & 3) == 3) {
                U8(player, WARP_ANIMATION_PHASE) = 4;
            } else {
                U8(player, WARP_ANIMATION_PHASE) = 2;
            }
        }
        Player_UpdateFacing(player);
    }
}

void fn_80283CEC(char* p) {
    U8(p, 0x124d) = 1;
    U8(p, 0x458) = 0;
}

void fn_80283D00(char* p) { Player_UpdateFacing(p); }

void fn_80283D20(char* p) { U8(p, 0x458) = 0; }

void fn_80283D2C(char* p) {
    if (U8(p, 0x440) != 0) {
        F32(p, 0x2c4) = F32(p, 0x8);
        F32(p, 0x2c8) = F32(p, 0xc);
        F32(p, 0x2cc) = F32(p, 0x10);
    }
    if (S32(p, 0xcf4) != 0x24) {
        U8(p, 0xce8) = 0;
        if (U8(p, 0x43f) == 0) {
            if (Player_GetFormation(p) != 4 && !Player_IsLinked(p)) {
                s32 id;
                s32 i = 0;
                do {
                    id = S32(p, 0x4);
                    s32 found = GetPlayerLinkTargetIndex(i);
                    if (found == id) {
                        fn_802384BC(i);
                    }
                    i++;
                } while (i < 4);
            }
            if ((u16)getMapCellType(p + 0x8, S32(p, 0x3b4)) == 0xd) {
                SpawnParticleEffect(S32(p, 0x3b4), p + 0x8, 0x3d0, 0, -1, 0, 0, 1, lbl_80540390);
            }
        } else if (S32(p, 0x1244) != 0x1b) {
            U8(p, 0x43f) = 0;
            U8(p, 0x440) = 0;
            F32(p, 0x444) = kPlayerZero;
        } else {
            F32(p, 0x444) = F32(p, 0x34c);
        }
    }
    U8(p, 0x441) = 0;
    fn_8024BAEC(p);
}

extern const f32 lbl_80540364, lbl_805403D4, lbl_805403DC, lbl_805403F8;
void fn_80134DE4(void*, s32, s32);
// Player state 56: a leap through the air. Moves by the velocity (+0x344) while above
// the ground and applies gravity to the height velocity (+0x34C), gentler and capped
// during a big leap (+0x43F/+0x441). On touching down the player is pushed back up to
// the ledge (+0x328) if it fell short during a big leap; otherwise it lands (state 0,
// or 8 when +0xCAD is 1), and a big leap's landing spawns four dust effects (smaller
// unless +0x440) and calls fn_80134DE4(gGameContext, 1, 0). Plays a sound while falling
// when +0x440 is set.
void Player_UpdateLeapFall(char* player) {
    if (F32(player, 0x10) >= kPlayerZero) {
        VEC(player, 8).add(VEC(player, 8), VEC(player, 0x344));
    }
    if (U8(player, 0x43f) || U8(player, 0x441)) {
        if (F32(player, 0x34c) >= lbl_805403DC) {
            F32(player, 0x34c) -= lbl_805403F8;
            if (F32(player, 0x34c) < lbl_805403DC) {
                F32(player, 0x34c) = lbl_805403DC;
            }
        }
    } else {
        F32(player, 0x34c) -= lbl_80540398;
    }
    if (F32(player, 0x10) <= 0.0f) {
        if ((U8(player, 0x43f) || U8(player, 0x441)) && F32(player, 0xc) < F32(player, 0x328)) {
            F32(player, 0xc) += F32(player, 0x328) - F32(player, 0xc);
            F32(player, 0x10) = lbl_80540364;
        } else {
            F32(player, 0x10) = 0.0f;
            s32 landState = 0;
            if (U8(player, 0xcad) == 1) {
                landState = 8;
            }
            U8(player, 0x124d) = 0;
            if (Player_RequestState(player, landState) && U8(player, 0x43f)) {
                JGeometry::TVec3<f32> pos = VEC(player, 8);
                pos.y += lbl_805403D4;
                void* dust0 = SpawnParticleEffect(S32(player, 0x3b4), &pos, 0x4f3, -1, 0, 0, 0, 1, kPlayerActionOne);
                void* dust1 = SpawnParticleEffect(S32(player, 0x3b4), &pos, 0x4f4, 0, 0, 0, 0, 1, kPlayerActionOne);
                void* dust2 = SpawnParticleEffect(S32(player, 0x3b4), &pos, 0x4f5, 0, 0, 0, 0, 1, kPlayerActionOne);
                void* dust3 = SpawnParticleEffect(S32(player, 0x3b4), &pos, 0x4f6, 0, 0, 0, 0, 1, kPlayerActionOne);
                if (!U8(player, 0x440)) {
                    // Scale the emitters down.
                    F32(dust0, 0x98) = kPlayerHalf;
                    F32(dust0, 0x9c) = kPlayerHalf;
                    F32(dust0, 0xa0) = kPlayerHalf;
                    F32(dust0, 0xb0) = kPlayerHalf;
                    F32(dust0, 0xb4) = kPlayerHalf;
                    F32(dust1, 0x98) = kPlayerHalf;
                    F32(dust1, 0x9c) = kPlayerHalf;
                    F32(dust1, 0xa0) = kPlayerHalf;
                    F32(dust1, 0xb0) = kPlayerHalf;
                    F32(dust1, 0xb4) = kPlayerHalf;
                    F32(dust2, 0x98) = kPlayerHalf;
                    F32(dust2, 0x9c) = kPlayerHalf;
                    F32(dust2, 0xa0) = kPlayerHalf;
                    F32(dust2, 0xb0) = kPlayerHalf;
                    F32(dust2, 0xb4) = kPlayerHalf;
                    F32(dust3, 0x98) = kPlayerHalf;
                    F32(dust3, 0x9c) = kPlayerHalf;
                    F32(dust3, 0xa0) = kPlayerHalf;
                    F32(dust3, 0xb0) = kPlayerHalf;
                    F32(dust3, 0xb4) = kPlayerHalf;
                }
                fn_80134DE4(gGameContext, 1, 0);
            }
        }
    }
    if (U8(player, 0x440) && F32(player, 0x34c) < kPlayerZero) {
        PlayPlayerSound(player, 0x1000d);
        PlayPlayerSound(player, 0x2003e);
    }
}

void Player_InitJumpToTarget(char* p) {
    U8(p, 0x458) = 0;
    U8(p, 0xce8) = 1;
    if (!U8(p, 0x43f)) {
        U8(p, 0x124d) = 1;
    }
    F32(p, 0x318) = F32(p, 8);
    F32(p, 0x31c) = F32(p, 0xc);
    F32(p, 0x320) = F32(p, 0x10);
    f32 dx = F32(p, 0x324) - F32(p, 8);
    f32 dy = F32(p, 0x328) - F32(p, 0xc);
    if (U8(p, 0x43f) || U8(p, 0x441)) {
        F32(p, 0x10) = kPlayerZero;
        F32(p, 0xc) += dy;
        F32(p, 0x10) += dy;
        F32(p, 0x344) = kPlayerZero;
        F32(p, 0x348) = kPlayerZero;
        if (U8(p, 0x43f) && S32(p, 0x1248) == 0x1b) {
            F32(p, 0x34c) = F32(p, 0x444);
        } else {
            F32(p, 0x34c) = lbl_805403B0;
        }
    } else {
        F32(p, 0x10) = kPlayerZero;
        F32(p, 0x344) = dx / lbl_805403FC;
        F32(p, 0x348) = dy / lbl_805403FC;
        F32(p, 0x34c) = lbl_80540400;
    }
    if (S32(p, 0x1248) != 0x1b) {
        if (!U8(p, 0x440)) {
            PlayPlayerSound(p, 0x10002);
        }
        PlayPlayerSound(p, 0x20008);
    }
}

void fn_80284290(void) {
}

void fn_80284294(char* p) {
    if (U8(p, 0x3fc) < 10) {
        F32(p, 0xc8c) = lbl_805403A4 * (10 - U8(p, 0x3fc)) + kPlayerHalf;
    } else {
        F32(p, 0xc8c) = kPlayerHalf;
        U8(p, 0x124d) = 0;
        Player_RequestState(p, 0);
    }
    U8(p, 0x3fc)++;
    fn_80268B3C(p);
}

void fn_80284328(char* p) {
    U8(p, 0x124d) = 1;
    U8(p, 0x458) = 0;
    F32(p, 0xc84) = kPlayerActionOne;
    F32(p, 0xc88) = kPlayerActionOne;
    F32(p, 0xc8c) = kPlayerActionOne;
}

extern const f32 lbl_80540398;
extern const f32 lbl_80540404;
#pragma opt_propagation off
void fn_8028434C(char* p) {
    VEC(p, 8).add(VEC(p, 0x344));
    F32(p, 0x34c) -= 0.25f;
    if (F32(p, 0x34c) < -4.0f) F32(p, 0x34c) = -4.0f;
    if (F32(p, 0x34c) < 0.0f && F32(p, 0x10) <= 0.0f) {
        F32(p, 0x10) = 0.0f;
        U8(p, 0x124d) = 0;
        if (!(U8(gGameContext, 0x82) & (u8)(1 << S32(p, 4))) && !Player_IsLinked(p))
            Player_RequestState(p, 0);
        else
            Player_RequestState(p, 12);
    }
}
#pragma opt_propagation reset
void fn_80284430(char* p) {
    U8(p, 0x124d) = 1;
    U8(p, 0x458) = 0;
    F32(p, 0x344) = kPlayerZero;
    F32(p, 0x348) = kPlayerZero;
    F32(p, 0x34c) = lbl_80540384;
    PlayPlayerSound(p, 0x2002f);
}

void fn_8028447C(char* p) {
    VEC(p, 0x318) = VEC(p, 8);
    F32(p, 0x2c) = F32(p, 8);
    F32(p, 0x30) = F32(p, 0xc);
    F32(p, 0x34) = F32(p, 0x10);
    S32(p, 0x3bc) = S32(p, 0x3b4);
    U8(p, 0x43e) = 0;
    fn_80248604(p);
    U8(p, 0x3fe) = 0;
    S32(p, 0x1220) = 5;
    fn_8024D134(p);
}

extern "C" const f32 lbl_80540408;             // 39.0f: how far inside the view a player has arrived
extern "C" s32 gTransitionLeader;                   // index of the player that started the area transition
extern "C" u8 fn_80233EDC(s32);                // is this player in its area transition?
extern "C" void fn_80248A24(char*);            // finds the floor below and goes on falling to it
extern "C" void fn_80231368();                 // ends the transition for all players
extern "C" void fn_8026152C(char*, s32);       // animates a player that carries something
// State PLAYER_STATE_AREA_TRANSITION, every frame: walks the player into the new area. Once every
// player in transition is well inside the view, the player goes back to what it was doing before.
void fn_802844F8(char* p) {
    PlayerAreaTransition* player = (PlayerAreaTransition*)p;
    bool allArrived = true;
    player->mFrames++;
    JGeometry::TBox2f view;
    char* roomManager = (char*)GetAreaManager();
    *(u32*)((char*)&view + 0) = *(u32*)(roomManager + AREA_BOUNDS_MIN_X);
    *(u32*)((char*)&view + 4) = *(u32*)(roomManager + AREA_BOUNDS_MIN_Y);
    *(u32*)((char*)&view + 8) = *(u32*)(roomManager + AREA_BOUNDS_MAX_X);
    *(u32*)((char*)&view + 12) = *(u32*)(roomManager + AREA_BOUNDS_MAX_Y);
    if (player->mFacing == PLAYER_FACING_UP || player->mFacing == PLAYER_FACING_DOWN) {
        view.i.y += lbl_80540408;
        view.f.y -= lbl_80540408;
    } else {
        view.i.x += lbl_80540408;
        view.f.x -= lbl_80540408;
    }
    if (!playerBoxContains(view, VEC(player, TRANSITION_X)) || player->mFrames >= TRANSITION_MAX_WAIT_FRAMES) {
        if (player->mMoveKind == TRANSITION_MOVE_STATE_0B) fn_8027E5BC(p, lbl_80540380);
        else fn_8027E5BC(p, lbl_805403B0);
    }
    f32 top = view.i.y;
    f32 right = view.f.x;
    f32 bottom = view.f.y;
    for (s32 i = 0; i < 4; i++) {
        if (Player_IsEnabled(i) && fn_80233EDC(i)) {
            JGeometry::TVec3<f32>* pos = GetPlayerPosition(i);
            bool inside = pos->x >= view.i.x && pos->y >= top && pos->x < right && pos->y < bottom;
            if (!inside) { allArrived = false; break; }
        }
    }
    if (allArrived) {
        player->mStateLocked = 0;
        if (player->mFalling) {
            fn_80248A24(p);
            if (gTransitionLeader == player->mPlayerIndex) fn_80231368();
        } else {
            if (Player_IsCarrying(p)) Player_RequestState(p, PLAYER_STATE_CARRY);
            else if (player->mMoveKind == TRANSITION_MOVE_SWIM) Player_RequestState(p, PLAYER_STATE_SWIM);
            else if (player->mMoveKind == TRANSITION_MOVE_SWIM_SIDE_VIEW) Player_RequestState(p, PLAYER_STATE_SWIM_SIDE_VIEW);
            else if (player->mMoveKind == TRANSITION_MOVE_STATE_0B) Player_RequestState(p, PLAYER_STATE_0B);
            else Player_RequestState(p, PLAYER_STATE_NORMAL);
            if (gTransitionLeader == player->mPlayerIndex) fn_80231368();
        }
    }
    if (!player->mFalling) {
        if (Player_IsCarrying(p)) fn_8026152C(p, 0);
        else if (player->mMoveKind == TRANSITION_MOVE_WALK) {
            player->mAnimTimer++;
            if (player->mAnimTimer >= TRANSITION_WALK_FRAMES) player->mAnimTimer = 0;
            player->mAnimFrame = (u32)player->mAnimTimer >> 1;
        } else if (player->mMoveKind == TRANSITION_MOVE_STATE_0B) {
            player->mAnimTimer++;
            if (player->mAnimTimer >= TRANSITION_STATE_0B_FRAMES) player->mAnimTimer = 0;
            if (player->mAnimTimer < 7) player->mAnimFrame = 0;
            else if (player->mAnimTimer < 12) player->mAnimFrame = 1;
            else player->mAnimFrame = 2;
        } else {
            player->mAnimTimer++;
            if (player->mAnimTimer >= TRANSITION_SWIM_FRAMES) player->mAnimTimer = 0;
            player->mAnimFrame = player->mAnimTimer / 6;
        }
    }
    if (player->mFallingOffArea) {
        PlayPlayerSound(p, TRANSITION_FALL_SOUND_1);
        PlayPlayerSound(p, TRANSITION_FALL_SOUND_2);
    }
}

void fn_802848F0(char* p) {
    U8(p, 0x124d) = 1;
    U8(p, 0xce8) = 0;
    U8(p, 0x458) = 0;
    if (U8(p, 0x43f) == 0) F32(p, 0x10) = kPlayerZero;
    if (S32(p, 0x1248) == 0x4a) U8(p, 0x3fd) = 1;
    else if (S32(p, 0x1248) == 0x4b) U8(p, 0x3fd) = 2;
    else if (S32(p, 0x1248) == 0xb) U8(p, 0x3fd) = 3;
    else U8(p, 0x3fd) = 0;
    U8(p, 0x3fe) = 0;
}

void fn_8028496C(char* p) { S32(p, 0xda4) = -1; }

extern "C" JGeometry::TVec3<f32> lbl_8046BDA8[];
extern "C" const f32 lbl_805403B8;
extern "C" u8 Tile_IsBlockedAt(f32* b, int a, int c);
extern "C" s32 Player_GetPushedActorHandle(char*);
extern "C" s32 Player_RecordRoomRectHit(char*, f32*, s32);
extern "C" bool fn_8024F63C(char*);
extern "C" s32 fn_8024FF6C(char*);
extern "C" bool Player_IsRHeld(char*);
extern "C" bool fn_8024FEFC(char*);
extern "C" s32 Player_CheckPadButtons(char*, s32);
// Check both sides of the player, follow the grabbed actor, and advance the movement animation.
void fn_80284978(char* player) {
    JGeometry::TVec3<f32> frontProbe;
    JGeometry::TVec3<f32> rearProbe;
    JGeometry::TVec3<f32> frontActorDelta;
    JGeometry::TVec3<f32> rearActorDelta;
    JGeometry::TVec3<f32> frontDisplacement;
    JGeometry::TVec3<f32> rearDisplacement;
    u32 tileKind;
    bool movedWithActor;
    PlayerModeTbl* modeTable = (PlayerModeTbl*)lbl_8046BDA8;
    JGeometry::TVec3<f32>* frontOffsets = modeTable->ofsA;
    JGeometry::TVec3<f32>* rearOffsets = modeTable->ofsB;
    s32 direction = S32(player, 0x3dc);
    frontOffsets += direction;
    rearOffsets += direction;
    frontProbe.set(*frontOffsets);
    frontProbe.add(VEC(player, 0x8));
    rearProbe.set(*rearOffsets);
    rearProbe.add(VEC(player, 0x8));
    tileKind = getMapCellType((char*)&frontProbe, S32(player, 0x3b4));
    if (!Tile_IsBlockedAt((f32*)&frontProbe, S32(player, 0x3b4), 1) || (u16)tileKind == 0xe || (u16)tileKind == 0x39 || (u16)tileKind == 0xd) {
        if (!(u8)Player_RecordRoomRectHit(player, (f32*)&frontProbe, S32(player, 0x3b4)) && !fn_8024F63C(player)) {
            Player_RequestState(player, 0);
            goto updateCollision;
        }
    }
    if (Tile_IsBlockedAt((f32*)&rearProbe, S32(player, 0x3b4), 1) || (u8)Player_RecordRoomRectHit(player, (f32*)&rearProbe, S32(player, 0x3b4))) {
        Player_RequestState(player, 0);
        goto updateCollision;
    }
    if (Player_GetPushedActorHandle(player) >= 0) {
        char* actor = (char*)ActorPool_GetByHandle(GetActorPool(), Player_GetPushedActorHandle(player));
        if (actor != 0) {
            frontDisplacement = VEC(actor, 0xc);
            frontDisplacement.sub(VEC(actor, 0x18));
            frontActorDelta = frontDisplacement;
            if (PSVECMag(&frontActorDelta) >= lbl_805403B8) {
                Player_RequestState(player, 0xe);
                return;
            }
        }
    }
    movedWithActor = false;
    if (S32(player, 0xda4) >= 0) {
        char* actor = (char*)ActorPool_GetByHandle(GetActorPool(), fn_8024FF6C(player));
        if (actor != 0) {
            rearDisplacement = VEC(actor, 0xc);
            rearDisplacement.sub(VEC(actor, 0x18));
            rearActorDelta = rearDisplacement;
            if (PSVECMag(&rearActorDelta) >= lbl_805403B8) {
                movedWithActor = true;
                VEC(player, 0x8).add(VEC(actor, 0x3c));
            } else if (!Player_IsRHeld(player)) {
                Player_RequestState(player, 0);
            } else if (Player_IsRHeld(player)) {
                s32* directionMasks = modeTable->ids;
                directionMasks += S32(player, 0x3dc);
                if ((u32)Player_CheckPadButtons(player, *directionMasks) != 0) {
                    Player_RequestState(player, 0xd);
                }
            }
        } else {
            S32(player, 0xda4) = -1;
            if (Player_IsRHeld(player)) {
                s32* directionMasks = modeTable->ids;
                directionMasks += S32(player, 0x3dc);
                if ((u32)Player_CheckPadButtons(player, *directionMasks) != 0) {
                    Player_RequestState(player, 0xd);
                }
            }
        }
    } else if (!Player_IsRHeld(player)) {
        Player_RequestState(player, 0);
    } else if (Player_IsRHeld(player)) {
        s32* directionMasks = modeTable->ids;
        directionMasks += S32(player, 0x3dc);
        if ((u32)Player_CheckPadButtons(player, *directionMasks) != 0) {
            Player_RequestState(player, 0xd);
        }
    }
    if (fn_8024FEFC(player) || movedWithActor) {
        U8(player, 0x3f8) += 1;
        if (U8(player, 0x3f8) == 0x10) {
            PlayPlayerSound(player, 0x10012);
        } else if (U8(player, 0x3f8) >= 0x40) {
            U8(player, 0x3f8) = 0;
        }
        if (U8(player, 0x3f8) >= 0x20) {
            U8(player, 0x3f9) = (U8(player, 0x3f8) - 0x20) / 8;
        } else {
            U8(player, 0x3f9) = (U8(player, 0x3f8) >> 3) & 0x1f;
        }
    } else {
        U8(player, 0x3f8) = 0;
        U8(player, 0x3f9) = 0;
    }
updateCollision:
    fn_80268B3C(player);
}

void fn_80284DD0(char* p) {
    U8(p, 0x458) = 0;
    S32(p, 0xda4) = -1;
}

void fn_80284DE4(char* p) {
    S32(p, 0xd94) = -1;
    S32(p, 0xd9c) = -1;
    S32(p, 0xd98) = 0;
    S32(p, 0x1170) = 60;
}

extern "C" u8 Tile_IsBlockedAt(f32*, int, int);
extern "C" bool Player_UpdatePlayerPush(char*);
extern "C" u8 kPlayerPushAnimFrames[];
extern "C" const JGeometry::TVec3<f32> kPlayerPushMoveProbeOffsets[];
extern "C" bool Player_IsPressingFacingDir(char*);
// Player state 14 (push-move): while the pushed object ahead is moving, follow its velocity
// and advance the push animation and sound; once it stops, return to grab (0x1a) or push (0xd),
// or to idle (0) if nothing remains blocking ahead.
void Player_UpdatePushMove(char* player) {
    enum {
        CELL_DEEP_WATER = 0xd,
        CELL_PIT = 0xe,
        CELL_SHALLOW_WATER = 0x39
    };

    JGeometry::TVec3<f32> probePos;
    JGeometry::TVec3<f32> actorDelta;
    JGeometry::TVec3<f32> actorMove;
    const JGeometry::TVec3<f32>* probeOffset = &kPlayerPushMoveProbeOffsets[S32(player, PUSH_PLAYER_FACING)];
    probePos.x = probeOffset->x;
    probePos.y = probeOffset->y;
    probePos.z = probeOffset->z;
    probePos.add(VEC(player, PUSH_PLAYER_POSITION));

    u32 cellType = getMapCellType((char*)&probePos, S32(player, PUSH_PLAYER_ROOM));
    if (!Tile_IsBlockedAt((f32*)&probePos, S32(player, PUSH_PLAYER_ROOM), 1) ||
        (u16)cellType == CELL_PIT || (u16)cellType == CELL_SHALLOW_WATER || (u16)cellType == CELL_DEEP_WATER) {
        if (!(u8)Player_RecordRoomRectHit(player, (f32*)&probePos, S32(player, PUSH_PLAYER_ROOM)) &&
            !Player_UpdatePlayerPush(player)) {
            Player_RequestState(player, PUSH_STATE_NONE);
            goto updateCollision;
        }
    }

    {
        s32 pushedHandle = Player_GetPushedActorHandle(player);
        char* pushedActor = (char*)ActorPool_GetByHandle(GetActorPool(), pushedHandle);
        if (pushedActor) {
            actorMove = VEC(pushedActor, PUSHED_ACTOR_POSITION);
            actorMove.sub(VEC(pushedActor, PUSHED_ACTOR_PREVIOUS_POSITION));
            actorDelta = actorMove;
            if (PSVECMag(&actorDelta) >= lbl_805403B8) {
                VEC(player, PUSH_PLAYER_POSITION).add(VEC(pushedActor, PUSHED_ACTOR_VELOCITY));
                U8(player, PUSH_PLAYER_ANIMATION_TIMER)++;
                if (U8(player, PUSH_PLAYER_ANIMATION_TIMER) >= PUSH_ANIMATION_LENGTH) {
                    U8(player, PUSH_PLAYER_ANIMATION_TIMER) = 0;
                }
                if (U8(player, PUSH_PLAYER_ANIMATION_TIMER) >= PUSH_ANIMATION_HALF) {
                    U8(player, PUSH_PLAYER_ANIMATION_FRAME) =
                        (kPlayerPushAnimFrames + S32(player, PUSH_PLAYER_FACING) * PUSH_ANIMATION_FRAMES)
                        [(U8(player, PUSH_PLAYER_ANIMATION_TIMER) - PUSH_ANIMATION_HALF) / PUSH_ANIMATION_FRAME_TICKS];
                } else {
                    U8(player, PUSH_PLAYER_ANIMATION_FRAME) =
                        (kPlayerPushAnimFrames + S32(player, PUSH_PLAYER_FACING) * PUSH_ANIMATION_FRAMES)
                        [U8(player, PUSH_PLAYER_ANIMATION_TIMER) / PUSH_ANIMATION_FRAME_TICKS];
                }
                if (U8(player, PUSH_PLAYER_ANIMATION_TIMER) == PUSH_ANIMATION_SOUND_TICK) {
                    PlayPlayerSound(player, PUSH_SOUND);
                }
                goto updateCollision;
            }
        }
    }

    if (Player_IsRHeld(player) && !Player_IsPressingFacingDir(player)) {
        Player_RequestState(player, PUSH_STATE_GRAB);
    } else {
        Player_RequestState(player, PUSH_STATE_PUSH);
    }
updateCollision:
    fn_80268B3C(player);
}

void fn_80285068(char* p) { U8(p, 0x458) = 0; }

void fn_80285074(char* p) {
    if (S32(p, 0x1244) == 14) return;
    S32(p, 0xd94) = -1;
    S32(p, 0xd9c) = -1;
    S32(p, 0xd98) = 0;
}

extern JGeometry::TVec3<f32> lbl_8046BDA8[];
extern u8 kPlayerPushAnimFrames[];
extern const f32 lbl_805403B8, lbl_80540378;
u8 Tile_IsBlockedAt(f32* b, int a, int c);
s32 Player_GetPushedActorHandle(char*);
s32 Player_RecordRoomRectHit(char*, f32*, s32);
bool Player_UpdatePlayerPush(char*);
extern JGeometry::TVec3<f32> lbl_8046BDA8[];
extern u8 kPlayerPushAnimFrames[];
extern const f32 lbl_805403B8, lbl_80540378;
u8 Tile_IsBlockedAt(f32* b, int a, int c);
void* GetActorPool();
void* ActorPool_GetByHandle(void*, s32);
s32 Player_GetPushedActorHandle(char*);
s32 Player_RecordRoomRectHit(char*, f32*, s32);
bool Player_UpdatePlayerPush(char*);
void* Player_IsButtonHeld(char*, s32);
bool Player_TryStartAttack(char*);
void Player_UpdateFacing(char*);
void fn_80261480(char*);
void PlayPlayerSound(char*, s32);
void fn_80268B3C(char*);
// Player state 13, pushing: keeps pushing while the cell ahead (per facing direction) blocks the
// way, switches to state 14 once the pushed object moves, and plays the push animation and sound.
void Player_UpdatePush(char* player) {
    s32 dir;
    s32 cellType;
    JGeometry::TVec3<f32> ahead;
    JGeometry::TVec3<f32> delta;
    JGeometry::TVec3<f32> moved;
    JGeometry::TVec3<f32>* offset = &lbl_8046BDA8[S32(player, 0x3dc)];
    ahead.x = offset->x;
    ahead.y = offset->y;
    ahead.z = offset->z;
    ahead.add(VEC(player, 0x8));
    cellType = getMapCellType((char*)&ahead, S32(player, 0x3b4));
    if (!Tile_IsBlockedAt((f32*)&ahead, S32(player, 0x3b4), 1) || (u16)cellType == 0xe || (u16)cellType == 0x39 || (u16)cellType == 0xd) {
        if (!(u8)Player_RecordRoomRectHit(player, (f32*)&ahead, S32(player, 0x3b4)) && !Player_UpdatePlayerPush(player)) {
            Player_RequestState(player, 0);
            goto tail;
        }
    }
    {
        s32 handle = Player_GetPushedActorHandle(player);
        char* pushed = (char*)ActorPool_GetByHandle(GetActorPool(), handle);
        if (pushed != 0) {
            moved = VEC(pushed, 0xc);
            moved.sub(VEC(pushed, 0x18));
            delta = moved;
            if (PSVECMag(&delta) >= lbl_805403B8) {
                Player_RequestState(player, 0xe);
                goto tail;
            }
        }
    }
    S32(player, 0xd94) = -1;
    Player_TryStartAttack(player);
    if (Player_IsButtonHeld(player, 0x40) == 0) {
        dir = S32(player, 0x3dc);
        if (dir == 0 || dir == 1) {
            F32(player, 0x8) += lbl_80540378 * Player_GetStickXByIndex(S32(player, 0x4));
        } else {
            F32(player, 0xc) += lbl_80540378 * -Player_GetStickYByIndex(S32(player, 0x4));
        }
    }
    dir = S32(player, 0x3dc);
    Player_UpdateFacing(player);
    if (dir != S32(player, 0x3dc) || S32(S32(player, 0xbf0), 0xa0) == 0) {
        Player_RequestState(player, 0);
        S32(player, 0xd9c) = -1;
        S32(player, 0xd98) = 0;
        S32(S32(player, 0xbf0), 0xa0) = 0;
        S32(S32(player, 0xbf0), 0xa4) = 0;
    }
    fn_80261480(player);
    // Animation timer: 128 ticks, frames from the direction's 8-entry table.
    U8(player, 0x3f8) += 1;
    if (U8(player, 0x3f8) >= 0x80) {
        U8(player, 0x3f8) = 0;
    }
    if (U8(player, 0x3f8) >= 0x40) {
        U8(player, 0x3f9) = (kPlayerPushAnimFrames + S32(player,0x3dc)*8)[(U8(player,0x3f8)-0x40)/8];
    } else {
        U8(player, 0x3f9) = (kPlayerPushAnimFrames + S32(player,0x3dc)*8)[U8(player,0x3f8)/8];
    }
    if (U8(player, 0x3f8) == 0x10) {
        PlayPlayerSound(player, 0x10012);
    }
tail:
    fn_80268B3C(player);
}

void fn_8028537C(char* p) { U8(p, 0x458) = 0; }

void fn_80285388(void) {
}

// Player state 3: walk to the player's place in the formation (Player_GetFormationTarget) at 0.5 units
// a frame. When carried by its link target it just takes that player's room and position; in the trail
// formation it is steered with the stick instead. Once there, it goes back to idle (0) or walking (2).
void Player_UpdateFollow(char* player) {
    f32 invLen; f32 speed;
    JGeometry::TVec3<f32> target;
    Player_GetFormationTarget(player, (f32*)&target);
    if (kPlayerZero == target.z && kPlayerZero != F32(player, SWIM_Z) && U8(player, 0x434) == 0) {
        F32(player, SWIM_Z) = kPlayerZero;
    }
    if (Player_IsLinked(player) && U8(player, SWIM_CARRIED_BY_LINK) != 0) {
        S32(player, SWIM_ROOM) = GetPlayerRoom(Player_GetLinkTargetIndex(player));
        VEC(player, SWIM_POSITION) = *GetPlayerPosition(Player_GetLinkTargetIndex(player));
        return;
    }
    Player_TryStartAttack(player);
    if (Player_GetFormation(player) == PLAYER_FORMATION_TRAIL && U8(PTR(player, 0xbf0), 0xb4) != 0) {
        Player_WalkWithStick(player, lbl_80540378);
    } else if (S32(player, 0x122c) <= 0) {
        JGeometry::TVec3<f32> toTarget;
        JGeometry::TVec3<f32> step;
        JGeometry::TVec3<f32> dest;
        Player_GetFormationTarget(player, (f32*)&dest);
        { JGeometry::TVec3<f32> work(dest); work.sub(VEC(player, SWIM_POSITION)); toTarget = work; }
        step = toTarget;
        step.z = kPlayerZero;
        if (step.length() >= 0.5f) {
            f32 lenSq = step.squared();
            if (!(lenSq <= JGeometry::TUtilf::epsilon())) { invLen = JGeometry::TUtilf::inv_sqrt(lenSq); step.scale(invLen); }
            speed = 0.5f;
            step.scale(speed);
            VEC(player, SWIM_POSITION) += step;
        } else {
            VEC(player, SWIM_POSITION).set(dest);
            if (Player_GetFormation(player) != PLAYER_FORMATION_TRAIL) {
                if (0.0f != fn_8022C6AC(S32(player, 4))) Player_RequestState(player, 2);
                else Player_RequestState(player, 0);
            } else if (!Player_IsLinked(player)) Player_RequestState(player, 0);
        }
    }
    Player_UpdateFacing(player);
    Player_UpdateWalkAnimation(player);
    fn_80261480(player);
    fn_80268B3C(player);
}

void fn_80285668(char* p) {
    if (S32(p, 0x1248) == 2) {
        U8(p, 0x3f8) = U8(p, 0x437);
        U8(p, 0x3f9) = U8(p, 0x438);
    }
    U8(p, 0x458) = 0;
}

bool Player_TryStartAttack(char*);
void Player_GetFormationTarget(char*, f32*);
u32 fn_8022C5EC(s32, s32);
u32 fn_8022C52C(s32, s32);
f32 fn_8022C6AC(s32);
f32 fn_8022CFE8(s32);
s32 GetPlayerRoom(s32);
void Player_WalkWithStick(char*, f32);
void Player_UpdateWalkAnimation(char*);
void fn_80261480(char*);
s32 fn_80240888(char*);
s32 fn_80248778(char*);
f32 fn_80246F28(char*);
void Player_FaceNearestPlayer(char*);
extern const f32 lbl_80540378;
void fn_80285690(char* p) {
    f32 pos[2];
    if (!Player_TryStartAttack(p) && Player_IsLinked(p)) {
        s32 linkIdx;
        Player_GetFormationTarget(p, pos);
        if (fn_8022C5EC(Player_GetLinkTargetIndex(p), 0x40)) {
            Player_RequestState(p, 3);
        } else if (fn_8022C52C(Player_GetLinkTargetIndex(p), 0x40) && fn_8022C6AC(S32(p, 4)) != kPlayerZero) {
            Player_RequestState(p, 3);
        } else if (fn_8022C6AC(Player_GetLinkTargetIndex(p)) == kPlayerZero && fn_8022CFE8(S32(p, 4)) > kPlayerZero) {
            s32 idx;
            linkIdx = S32(p, 0x3b4);
            idx = GetPlayerRoom(Player_GetLinkTargetIndex(p));
            if (idx == linkIdx) {
                Player_RequestState(p, 3);
            }
        }
    }
    Player_WalkWithStick(p, lbl_80540378);
    Player_UpdateFacing(p);
    Player_UpdateWalkAnimation(p);
    fn_80261480(p);
    fn_80268B3C(p);
}

void fn_802857C8(char* p) {
    if (S32(p, 0x1248) == 3) {
        U8(p, 0x3f8) = U8(p, 0x437);
        U8(p, 0x3f9) = U8(p, 0x438);
    }
    U8(p, 0x458) = 0;
}

void Player_FaceNearestPlayer(char*);
u8 Player_IsBeingCarried(s32);
u8 fn_802300EC(s32);
u8 Player_CheckAreaByIndex(s32, void*, s32, f32, s32);
s32 Actor_CreateByID(void*, u32, u32, void*, u32, s32, s32);
void fn_802857F0(char* p) {
    f32 zero = 0.0f;
    if (F32(p, 0x10) > zero && !U8(p, 0x434)) {
        F32(p, 0x10) = zero;
    }
    u16 state = (u16)getMapCellType(p + 8, S32(p, 0x3b4));
    if (state == 3 || state == 0xe || state == 0x3a) {
        SpawnParticleEffect(S32(p, 0x3b4), p + 8, 0x503, 1, 1, 0, 0, 1, kPlayerActionOne);
        S32(p, 0x3b4) = 0;
        F32(p, 8) = F32(p, 0x2c4);
        F32(p, 0xc) = F32(p, 0x2c8);
        F32(p, 0x10) = F32(p, 0x2cc);
        SpawnParticleEffect(S32(p, 0x3b4), p + 8, 0x503, 1, 1, 0, 0, 1, kPlayerActionOne);
    }
    Player_FaceNearestPlayer(p);
    fn_80268B3C(p);
    for (s32 i = 0; i < 4; i++) {
        if (i != S32(p, 4) && (U8(gGameContext, 0x82) & (u8)(1 << i)) && !Player_IsBeingCarried(i) && fn_802300EC(i) && Player_CheckAreaByIndex(i, p + 0x4c0, S32(p, 0x3b4), kPlayerActionOne, 0) && S32(p, 0xd60) < 0) {
            S32(p, 0xd60) = i;
            if (Player_RequestState(p, 0)) {
                S32(p, 0x11ec) = i;
                void* mgr = GetActorPool();
                Actor_CreateByID(mgr, 0x54534e4f, S32(p, 0x3b4), p + 8, i & 3, -1, S32(p, 4));
                return;
            }
            S32(p, 0xd60) = -1;
        }
    }
}

void fn_802859B8(char* p) { U8(p, 0x458) = 0; }

// Updates a standing/idle player: snaps Z to ground unless forced to keep walking, handles
// transitions into attack, walk, or formation follow, updates facing, and runs action/map checks.
void Player_UpdateIdle(char* player) {
    enum {
        PLAYER_INDEX = 0x4,
        PLAYER_POS_Z = 0x10,
        PLAYER_ROOM = 0x3b4,
        PLAYER_FORCE_WALK = 0x434,
        PLAYER_STATE_WALK = 2,
        PLAYER_STATE_FOLLOW = 3
    };

    if (kPlayerZero != F32(player, PLAYER_POS_Z) && U8(player, PLAYER_FORCE_WALK) == 0) {
        F32(player, PLAYER_POS_Z) = kPlayerZero;
    }
    if (!Player_TryStartAttack(player)) {
        if (Player_IsLinked(player)) {
            if (Player_GetFormation(player) == PLAYER_FORMATION_SINGLE && fn_80240888(player) != fn_80248778(player)) {
                if (fn_80246F28(player) != kPlayerZero) {
                    Player_RequestState(player, PLAYER_STATE_WALK);
                }
            } else {
                if (fn_8022C5EC(Player_GetLinkTargetIndex(player), PAD_TRIGGER_L)) {
                    Player_RequestState(player, PLAYER_STATE_FOLLOW);
                } else {
                    if (fn_8022C6AC(S32(player, PLAYER_INDEX)) != kPlayerZero) {
                        Player_RequestState(player, PLAYER_STATE_FOLLOW);
                    } else {
                        if (fn_8022C6AC(Player_GetLinkTargetIndex(player)) == kPlayerZero && fn_8022CFE8(S32(player, PLAYER_INDEX)) > kPlayerZero) {
                            s32 playerRoom = S32(player, PLAYER_ROOM);
                            s32 leaderRoom = GetPlayerRoom(Player_GetLinkTargetIndex(player));
                            if (leaderRoom == playerRoom) {
                                Player_RequestState(player, PLAYER_STATE_FOLLOW);
                            }
                        }
                    }
                }
            }
        } else {
            if (Player_GetFormation(player) == PLAYER_FORMATION_CROSS) {
                if (fn_80246F28(player) != kPlayerZero) {
                    if (Player_IsButtonHeld(player, PAD_TRIGGER_L)) {
                        Player_RequestState(player, PLAYER_STATE_FOLLOW);
                    } else {
                        Player_RequestState(player, PLAYER_STATE_WALK);
                    }
                } else if (fn_8022CFE8(S32(player, PLAYER_INDEX)) != kPlayerZero) {
                    Player_RequestState(player, PLAYER_STATE_FOLLOW);
                }
            } else if (fn_80246F28(player) != kPlayerZero) {
                Player_RequestState(player, PLAYER_STATE_WALK);
            }
        }
    }
    if (Player_GetFormation(player) == PLAYER_FORMATION_SINGLE && fn_80240888(player) != fn_80248778(player)) {
        Player_FaceNearestPlayer(player);
    } else {
        Player_UpdateFacing(player);
        if (U8(player, PLAYER_FORCE_WALK) != 0) {
            Player_RequestState(player, PLAYER_STATE_WALK);
        }
    }
    fn_80261480(player);
    fn_80268B3C(player);
}

void fn_80285C28(char* p) { U8(p, 0x458) = 0; }



}
