#include "types.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JAudio/JASFakeMatchFSA.h"


extern void* gGameContext;
extern "C" u8 fn_802413F0(void);
extern "C" u8 fn_80241E28(char* p, s32 a, char* b);
extern "C" s32 Player_GetLinkTargetIndex(char* p);
extern "C" u8 fn_80270A8C(char* p);
extern "C" u8 fn_8024B24C(char* p);
extern "C" u8 fn_802DEB58(void);
extern "C" u8 fn_802412CC(char* p);
extern "C" void PlayPlayerSound(char* p, s32 msg);
extern "C" u32 getMapCellType(char* p, s32 a);
extern "C" u8 Tile_IsSwimmable(char* p, s32 a);
extern "C" u8 Player_GetField_0x454(char* p);
extern "C" u8 fn_80240B84(char* p);
extern "C" u8 fn_80240D50(char* p);
extern "C" u8 fn_802412A4(char* p);
extern "C" u8 Player_ShouldResolveLink(char* p);
extern "C" u8 Player_IsInState39(char* p);
extern "C" void SpawnParticleEffect(s32, void*, f32, s32, s32, s32, s32, s32, s32);
extern "C" s32 fn_8024064C(void* p);
extern "C" s32 GetPlayerRoom(void* p);
extern "C" s32 PlayerIndexToPadChannel(s32 i);
extern "C" void* fn_8008E328(s32 slot);
extern "C" u8 fn_80247534(void* p);
extern "C" u8 isSamePlayerGroup(s32 h, s32 i);
extern "C" u8 fn_80236B50(s32 i);
extern "C" u8 fn_8022D75C(s32 i);
extern "C" u8 Player_IsLinked(char* p);
extern "C" s32 Player_GetFormation(char* p);
extern "C" s32 ResolveLinkedPlayerIndex(s32 h);
extern "C" u8 Players_GetField_0x454(s32 h);
extern "C" void* GetPlayerPosition(s32 h);
extern "C" u8 Player_IsBeingCarried(s32 h);
extern "C" u8 fn_80234ECC(s32 h);
extern "C" u8 fn_80235274(s32 h);
extern "C" u8 fn_80234CF8(s32 h);
extern "C" u8 fn_80234C5C(s32 h);
extern "C" u8 fn_80235744(s32 h);
extern "C" u8 fn_802353AC(s32 h);
extern "C" u8 fn_80233DA4(s32 h);
extern "C" u8 fn_80233EDC(s32 h);
extern "C" u8 fn_80234E30(s32 h);
extern "C" s32 Player_GetGroupMemberCount(char* p);
extern "C" void* Pad_GetTriggeredButtons(void* p, s32 a, s32 n);
extern "C" void Player_SetFormation(char* p, s32 a, s32 b);
extern "C" u8 fn_80234134(void);
extern "C" u8 fn_8022BC38(s32 a, s32 b, void* c);
extern "C" void PlayPlayerSoundByIndex(s32 h, void* s);
extern "C" u8 fn_8023ED8C(s32 h);
extern "C" void fn_8023ECF0(s32 h);
extern "C" void fn_8023105C(void);
extern "C" void fn_802310F8(s32 h);
extern void* gPadState;
extern const f32 lbl_80540410;
extern const f32 lbl_8054042C;
extern const f32 lbl_80540430;
extern const f32 lbl_80540434;
extern "C" s32 fn_80241794(char*);
extern "C" u8 fn_80241200(char*);
extern "C" void fn_802870C8(char* p);
extern "C" void fn_80265E88(char* p);
extern "C" void fn_8024CA20(char* p);
extern "C" void fn_80285E58(char* p) {
    s32 count = *(s32*)(p + 0x11f4);
    if (count > 0) {
        *(s32*)(p + 0x11f4) = count - 1;
        char* q = p;
        for (int i = 0; i < 80; i++) {
            *(s32*)(q + 0xdb0) = -1;
            *(s32*)(q + 0x1030) = -1;
            q += 4;
        }
    } else {
        fn_802870C8(p);
    }
    fn_80265E88(p);
    fn_8024CA20(p);
}

extern "C" void* GetAreaManager();
static inline u8 playerRoomFlag(char* p) {
    s32 room = *(s32*)(p + 0x3b4);
    u8* base = (u8*)GetAreaManager() + 0x10000;
    return base[room + 0x31df];
}
extern const f32 lbl_80540414;
extern const f32 lbl_80540418;
extern const f32 lbl_80540424;
extern "C" u8 fn_80224B88(char*, s32);
extern "C" u8 fn_8022517C(char*, s32);
extern "C" u8 fn_80224E88(char*, s32);
extern "C" void* GetActorPool();
extern "C" void Actor_CreateByID(void*, u32, s32, void*, u32, s32, s32);
extern "C" void fn_80285F44(char* p) {
    if (!fn_802413F0() || !fn_80241E28(p, *(s32*)(p + 0x3b8), p + 0x14) ||
        (Player_IsLinked(p) && fn_80234E30(Player_GetLinkTargetIndex(p))) || fn_80270A8C(p)) {
        *(s32*)(p + 0x448) = 4;
    } else {
        if ((*(f32*)(p + 0x10) <= lbl_80540410 && *(f32*)(p + 0x1c) > lbl_80540410 &&
             (*(s32*)(p + 0x1240) != 0x1f || !playerRoomFlag(p))) ||
            (playerRoomFlag(p) && (*(u8**)(p + 0xbf0))[0xb5] == 1 && (*(u8**)(p + 0xbf0))[0xb4] == 0)) {
            if (*(s32*)(p + 0x448) == 0) {
                *(s32*)(p + 0x448) = 4;
                s32 kind = getMapCellType(p + 8, *(s32*)(p + 0x3b4));
                if (fn_8024B24C(p)) {
                    if (fn_802DEB58()) {
                        if (fn_802412CC(p)) PlayPlayerSound(p, 0x20065);
                        else PlayPlayerSound(p, 0x20055);
                    } else PlayPlayerSound(p, 0x2001f);
                } else if ((u16)kind != 0xe && (u16)kind != 3) {
                    if ((u16)kind == 0x39) PlayPlayerSound(p, 0x20055);
                    else if ((u16)kind == 0xd) PlayPlayerSound(p, 0x2003a);
                    else if (fn_80224B88(p + 8, *(s32*)(p + 0x3b4))) PlayPlayerSound(p, 0x20056);
                    else if (fn_8022517C(p + 8, *(s32*)(p + 0x3b4))) PlayPlayerSound(p, 0x20054);
                    else if (fn_80224E88(p + 8, *(s32*)(p + 0x3b4))) PlayPlayerSound(p, 0x2005f);
                    else PlayPlayerSound(p, 0x2001f);
                }
                if (*(s32*)(p + 0x1240) != 4 || *(s32*)(p + 0x45c) != 4) {
                    JGeometry::TVec3f pos = *(JGeometry::TVec3f*)(p + 8);
                    pos.y += lbl_80540414;
                    if (!fn_8024B24C(p) && ((u16)kind == 0xe || (fn_802DEB58() && Tile_IsSwimmable(p + 8, *(s32*)(p + 0x3b4)))) && fn_802412CC(p)) {
                        SpawnParticleEffect(*(s32*)(p + 0x3b4), &pos, lbl_80540418, 0x4f7, -1, 0, 0, 0, 1);
                        SpawnParticleEffect(*(s32*)(p + 0x3b4), &pos, lbl_80540418, 0x4f8, 0, 0, 0, 0, 1);
                        SpawnParticleEffect(*(s32*)(p + 0x3b4), &pos, lbl_80540418, 0x4f9, 0, 0, 0, 0, 1);
                        SpawnParticleEffect(*(s32*)(p + 0x3b4), &pos, lbl_80540418, 0x4fa, 0, 0, 0, 0, 1);
                    }
                    if (fn_8024B24C(p)) {
                        SpawnParticleEffect(*(s32*)(p + 0x3b4), &pos, lbl_80540418, 0x3cf, 0, 0, 0, 0, 1);
                    } else if ((u16)kind != 0xe && (u16)kind != 3) {
                        if (Tile_IsSwimmable(p + 8, *(s32*)(p + 0x3b4))) {
                            if (fn_802412CC(p)) {
                                SpawnParticleEffect(*(s32*)(p + 0x3b4), &pos, lbl_80540418, 0x4f3, -1, 0, 0, 0, 1);
                                SpawnParticleEffect(*(s32*)(p + 0x3b4), &pos, lbl_80540418, 0x4f4, 0, 0, 0, 0, 1);
                                SpawnParticleEffect(*(s32*)(p + 0x3b4), &pos, lbl_80540418, 0x4f5, 0, 0, 0, 0, 1);
                                SpawnParticleEffect(*(s32*)(p + 0x3b4), &pos, lbl_80540418, 0x4f6, 0, 0, 0, 0, 1);
                                s32 index = *(s32*)(p + 4);
                                Actor_CreateByID(GetActorPool(), 'PEFF', *(s32*)(p + 0x3b4), p + 8, (index & 3) | 0x2c, -1, index);
                            } else {
                                SpawnParticleEffect(*(s32*)(p + 0x3b4), &pos, lbl_80540418, 0x3d0, 0, 0, 0, 0, 1);
                            }
                        } else if ((u16)kind == 0x39) {
                            SpawnParticleEffect(*(s32*)(p + 0x3b4), &pos, lbl_80540418, 0x3d0, 0, 0, 0, 0, 1);
                        } else {
                            SpawnParticleEffect(*(s32*)(p + 0x3b4), &pos, lbl_80540418, 0x3cf, 0, 0, 0, 0, 1);
                        }
                    }
                }
            } else *(s32*)(p + 0x448) = 4;
        } else if (*(s32*)(p + 0x448) > 0) {
            --*(s32*)(p + 0x448);
        }
    }
    if ((!playerRoomFlag(p) && *(f32*)(p + 0x10) <= lbl_80540410) ||
        (playerRoomFlag(p) && (*(u8**)(p + 0xbf0))[0xb4] == 0)) {
        if (!Player_GetField_0x454(p) && !fn_80240B84(p) && !fn_80240D50(p) &&
            !fn_802412A4(p) && !Player_ShouldResolveLink(p) && !Player_IsInState39(p)) {
            const JGeometry::TVec3f& movement = *(JGeometry::TVec3f*)(p + 8) - *(JGeometry::TVec3f*)(p + 0x14);
            f32 distance = ((JGeometry::TVec2f&)movement).length();
            if (distance >= lbl_80540424) {
                s32 kind = getMapCellType(p + 8, *(s32*)(p + 0x3b4));
                if ((u16)kind != 0xe && (u16)kind != 3 && (u16)kind != 0xd) {
                    if ((u16)kind == 0x39) PlayPlayerSound(p, 0x2001e);
                    else if (fn_8022517C(p + 8, *(s32*)(p + 0x3b4))) PlayPlayerSound(p, 0x2001c);
                }
            }
        }
    }
}

extern "C" void fn_80286688(u8* p) {
    void* pad;
    s32 ok = *(s32*)((u8*)gGameContext + 0x4c) == 0xb;
    if (ok != 0) return;
    if (!(*((u8*)gGameContext + 0x7e) == 0 && (*((u8*)gGameContext + 0x82) & ((1 << *(u32*)(p + 4)) & 0xff)) != 0)) return;
    {
        if (GetPlayerRoom((void*)fn_8024064C(p)) < 8) {
            p[0x13b8] = 0;
        } else {
            pad = fn_8008E328(PlayerIndexToPadChannel(*(s32*)(p + 0x11ec)));
            if (fn_80247534(p) == 0 && pad != 0 && (*(u32*)((u8*)pad + 0x1c) & 0x10) != 0) {
                if (p[0x13b8] == 1) p[0x13b8] = 0;
                else p[0x13b8] = 1;
            }
        }
    }
}

#include "Game/PlayerFollow.h"
extern "C" void Player_GetFormationTarget(char*, void*);   // the player's place in the formation
extern "C" u8 fn_8025197C(char*, s32);       // is it against something solid?
extern "C" u8 Player_IsPushing(char*);
extern "C" u8 fn_8024FEFC(char*);
extern "C" u8 fn_80240DAC(char*);
extern "C" u8 fn_80240D8C(char*);
extern f32 lbl_80540428;
static inline f32 linkedSqrt(const f32 x) {
    if (x <= 0.0f) return x;
    f32 y = __frsqrte(x);
    y = 0.5f * y * (3.0f - x * (y * y));
    return x * y;
}

static inline f32 linkedDistanceXY(const JGeometry::TVec3f& v) {
    return JGeometry::TUtilf::sqrt(v.x * v.x + v.y * v.y);
}

// Makes sure a player gets to its place in the formation. One that is linked but farther from its
// place than the player it follows is put on that player when a wall stops it or after 180
// frames. One that isn't linked but on its way back to a place of its own is put there likewise.
extern "C" void fn_8028676C(char* p) {
    PlayerFollow* player = (PlayerFollow*)p;
    JGeometry::TVec3f target;
    Player_GetFormationTarget(p, &target);
    if (!Player_IsLinked(p)) {
        if (player->mReturning) {
            ++player->mCatchUpFrames;
            if (fn_8025197C(p, 1) || player->mCatchUpFrames > PLAYER_CATCH_UP_LIMIT) {
                player->mPos.x = player->mReturnPos.x;
                player->mPos.y = player->mReturnPos.y;
                player->mPos.z = player->mReturnPos.z;
                player->mPrevPos.x = player->mPos.x;
                player->mPrevPos.y = player->mPos.y;
                player->mPrevPos.z = player->mPos.z;
                player->mCatchUpFrames = 0;
            }
        } else {
            player->mCatchUpFrames = 0;
        }
        return;
    }

    // On the ground, free to move, and inside the part of the room the leader sees
    if (!Player_GetField_0x454(p) && !fn_80270A8C(p) && !Player_IsPushing(p) && !fn_8024FEFC(p) &&
        player->mPos.z <= lbl_80540410 &&
        fn_8022BC38(Player_GetLinkTargetIndex(p), player->mRoom, &player->mPos)) {
        if (!fn_80234ECC(Player_GetLinkTargetIndex(p))) {
            const JGeometry::TVec3f& leaderToTarget =
                *(JGeometry::TVec3f*)GetPlayerPosition(Player_GetLinkTargetIndex(p)) - target;
            f32 leaderDistance = ((const JGeometry::TVec2f&)leaderToTarget).length();
            const JGeometry::TVec3f& playerToTarget = player->mPos - target;
            f32 playerDistance = ((const JGeometry::TVec2f&)playerToTarget).length();
            if (leaderDistance <= playerDistance) {
                ++player->mCatchUpFrames;
                if (player->mFollowTimer > 0) --player->mFollowTimer;
                if ((!fn_80240DAC(p) && !fn_80240D8C(p) && !player->mFormationChanged &&
                     fn_8025197C(p, 1)) ||
                    (Player_GetFormation(p) == PLAYER_FORMATION_TRAIL && fn_80240B84(p)) ||
                    player->mCatchUpFrames > PLAYER_CATCH_UP_LIMIT) {
                    f32* leaderPos = (f32*)GetPlayerPosition(Player_GetLinkTargetIndex(p));
                    player->mPos.x = leaderPos[0];
                    player->mPos.y = leaderPos[1];
                    player->mPos.z = leaderPos[2];
                    player->mCatchUpFrames = 0;
                    player->mFollowTimer = 0;
                }
                goto checkArrival;
            }
        }
        player->mCatchUpFrames = 0;
    } else {
        player->mCatchUpFrames = 0;
    }

checkArrival:
    if (fn_80234E30(Player_GetLinkTargetIndex(p))) player->mCatchUpFrames = 0;
    if (Player_GetFormation(p) == PLAYER_FORMATION_SINGLE) {
        player->mFollowTimer = 0;
    } else {
        // Within 8 units, it's there.
        const JGeometry::TVec3f& delta = target - player->mPos;
        if (JGeometry::TUtilf::sqrt(delta.x * delta.x + delta.y * delta.y) < lbl_80540428) player->mFollowTimer = 0;
    }
}

// Moves the player's look-ahead point (0x338) toward a target: the player's position, or 16 units
// ahead in the facing direction when that mode is on and the player is free. Steps 4 units a frame
// while the target is between 4 and 65 units away, otherwise snaps to it.
extern "C" void Player_UpdateLookAheadPoint(char* player) {
    JGeometry::TVec3f target;
    JGeometry::TVec3f step;
    if (*(f32*)(player + 0xb90) <= lbl_80540410) return;
    if (*((u8*)gGameContext + 0x7f) != 0 && fn_80241794(player) <= 0 && !fn_80241200(player)) {
        s32 facing = *(s32*)(player + 0x3dc);
        if (facing == 0) { // right
            target.set(lbl_8054042C + *(f32*)(player + 8), *(f32*)(player + 0xc), *(f32*)(player + 0x10));
        } else if (facing == 1) { // left
            target.set(*(f32*)(player + 8) - lbl_8054042C, *(f32*)(player + 0xc), *(f32*)(player + 0x10));
        } else if (facing == 2) { // down
            target.set(*(f32*)(player + 8), lbl_8054042C + *(f32*)(player + 0xc), *(f32*)(player + 0x10));
        } else { // up
            target.set(*(f32*)(player + 8), *(f32*)(player + 0xc) - lbl_8054042C, *(f32*)(player + 0x10));
        }
    } else {
        target.set(*(JGeometry::TVec3f*)(player + 8));
    }
    step = target - *(JGeometry::TVec3f*)(player + 0x338);
    if (step.length() < lbl_80540430 && step.length() > lbl_80540434) {
        step.normalize();
        step.scale(lbl_80540434);
        *(JGeometry::TVec3f*)(player + 0x338) += step;
    } else {
        ((JGeometry::TVec3f*)(player + 0x338))->set(target);
    }
}

// Per-frame check of the X button (0x400) for switching the controlled member: when nothing
// blocks it (busy, linked, carried, airborne, in an action...) and the group has 2+ members,
// in formation 4 it hands control to the next member that can stand at the current leader's
// spot; in any other formation it switches the group to formation 4.
extern "C" void Player_CheckLeaderSwitch(u8* player) {
    s32 next;
    s32 leader;
    s32 startIndex;
    s32 target;
    if (*(s32*)(player + 0x1220) > 0) {
        return;
    }
    if (player[0x1216] == 1) {
        return;
    }
    for (s32 i = 0; i < 4; i++) {
        if (isSamePlayerGroup(*(s32*)(player + 0x4), i)) {
            if (fn_80236B50(i)) {
                return;
            }
            if (fn_8022D75C(i)) {
                return;
            }
        }
    }
    if (Player_IsLinked((char*)player)) {
        return;
    }
    target = *(s32*)(player + 0x4);
    if (Player_GetFormation((char*)player) == 4) {
        target = ResolveLinkedPlayerIndex(*(s32*)(player + 0x4));
    }
    if (Players_GetField_0x454(target)) {
        return;
    }
    if (!(*(f32*)((u8*)GetPlayerPosition(target) + 0x8) <= lbl_80540410)) { /* on the ground */
        return;
    }
    if (Player_IsBeingCarried(target)) {
        return;
    }
    if (fn_80234ECC(target)) {
        return;
    }
    if (fn_80235274(target)) {
        return;
    }
    if (fn_80234CF8(target)) {
        return;
    }
    if (fn_80234C5C(target)) {
        return;
    }
    if (fn_80235744(target)) {
        return;
    }
    if (fn_802353AC(target)) {
        return;
    }
    if (fn_80233DA4(target)) {
        return;
    }
    if (fn_80233EDC(target)) {
        return;
    }
    if (fn_80234E30(target)) {
        return;
    }
    if (Player_GetGroupMemberCount((char*)player) < 2) {
        return;
    }
    if (player[0x121e] != 0) {
        return;
    }
    if (Pad_GetTriggeredButtons(gPadState, PlayerIndexToPadChannel(*(s32*)(player + 0x11ec)), 0x400) == 0) {
        return;
    }
    if (Player_GetFormation((char*)player) == 4) {
        /* 0x1224: index of the controlled member within the group */
        startIndex = *(s32*)(player + 0x1224);
        leader = ResolveLinkedPlayerIndex(*(s32*)(player + 0x4));
        do {
            *(s32*)(player + 0x1224) = *(s32*)(player + 0x1224) + 1;
            if (*(s32*)(player + 0x1224) >= Player_GetGroupMemberCount((char*)player)) {
                *(s32*)(player + 0x1224) = 0;
            }
            next = ResolveLinkedPlayerIndex(*(s32*)(player + 0x4));
            if (fn_80234134() || Player_IsBeingCarried(next)) {
                continue;
            }
            if (fn_8022BC38(next, GetPlayerRoom((void*)leader), GetPlayerPosition(leader))) {
                break;
            }
        } while (startIndex != *(s32*)(player + 0x1224));
        if (startIndex == *(s32*)(player + 0x1224)) {
            return;
        }
        PlayPlayerSoundByIndex(next, (void*)0x10010);
        if (fn_8023ED8C(leader)) {
            fn_8023ECF0(leader);
            fn_8023105C();
            fn_802310F8(leader);
        }
    } else {
        Player_SetFormation((char*)player, 4, 1);
    }
}

extern "C" {
// state leave handlers
void fn_80285388(char*); void fn_8027D4F4(char*); void fn_8027CBB0(char*); void fn_8027CB24(char*);
void fn_8027C6B8(char*); void fn_8027BC90(char*); void fn_8027B5F0(char*); void fn_8027AA10(char*);
void fn_8027A178(char*); void fn_80285074(char*); void fn_80284DE4(char*); void fn_8028496C(char*);
void fn_80277EBC(char*); void fn_8027774C(char*); void fn_802775C8(char*); void fn_80279F94(char*);
void fn_802796B8(char*); void fn_802791AC(char*); void fn_8028447C(char*); void fn_80283D2C(char*);
void fn_80263854(char*); void fn_802636D0(char*); void fn_802635D4(char*); void fn_802632A4(char*);
void fn_80262B8C(char*); void fn_80262234(char*); void fn_8026173C(char*); void fn_80290E90(char*);
void fn_80290D58(char*); void fn_80290F20(char*); void fn_802771C8(char*); void fn_80277100(char*);
void fn_8025B368(char*); void fn_8025C7BC(char*); void fn_8025BDD8(char*); void fn_8025D9FC(char*);
void fn_80284290(char*); void fn_8025D6A0(char*); void fn_8025AEC4(char*); void fn_8025AAF4(char*);
void fn_8025A0B0(char*); void fn_80259784(char*); void fn_80258BBC(char*); void fn_8025888C(char*);
void fn_802586CC(char*); void fn_80283944(char*); void fn_80282FC8(char*); void fn_80282AA8(char*);
void fn_802828A8(char*); void fn_8028211C(char*); void fn_80281E84(char*); void Player_EnterDash(char*);
void fn_802811C0(char*); void fn_80280DD8(char*);
// state enter handlers
void fn_80285C28(char*); void fn_802859B8(char*); void fn_802857C8(char*); void fn_80285668(char*);
void fn_8027DEA0(char*); void fn_8027D320(char*); void fn_8027CB9C(char*); void fn_8027CAA8(char*);
void fn_8027C4FC(char*); void Player_EnterSpinAttack(char*); void fn_8027B304(char*); void fn_8027A908(char*);
void fn_8027A0D4(char*); void fn_80264768(char*); void fn_80264410(char*); void fn_80263BA0(char*);
void fn_80263848(char*); void fn_802636C4(char*); void fn_802635C8(char*); void Player_InitJumpWithChickenCheck(char*);
void fn_80262B6C(char*); void fn_80262188(char*); void fn_8028537C(char*); void fn_80285068(char*);
void Player_EnterState15(char*); void fn_8027966C(char*); void fn_80284DD0(char*); void fn_802848F0(char*);
void fn_80294ADC(char*); void fn_80294374(char*); void fn_80293E8C(char*); void fn_80293B1C(char*);
void fn_802938B8(char*); void fn_80293760(char*); void fn_80293534(char*); void fn_802932BC(char*);
void fn_80292E90(char*); void fn_80292944(char*); void fn_802927B0(char*); void fn_802925C4(char*);
void fn_80292454(char*); void fn_802922D0(char*); void fn_80291CB8(char*); void fn_80291B64(char*);
void fn_80295584(char*); void fn_802954B8(char*); void fn_80295334(char*); void fn_80295240(char*);
void fn_80292124(char*); void fn_80291E44(char*); void fn_8029185C(char*); void fn_802790C0(char*);
void fn_80277E18(char*); void fn_8027769C(char*); void fn_80277580(char*); void fn_802771BC(char*);
void Player_InitJumpToTarget(char*); void fn_8025E79C(char*); void fn_8025D090(char*); void fn_8025C79C(char*);
void fn_8025BDC8(char*); void fn_8025B35C(char*); void fn_80283D20(char*); void fn_80284430(char*);
void fn_80284328(char*); void fn_8025D7E4(char*); void fn_8025B218(char*); void fn_8025AEB0(char*);
void fn_8025A9C0(char*); void fn_8025A04C(char*); void fn_80259660(char*); void fn_80258BA8(char*);
void fn_80258880(char*); void fn_80283CEC(char*); void fn_80283848(char*); void fn_80282E6C(char*);
void fn_80282A24(char*); void fn_8028286C(char*); void fn_80282094(char*); void fn_80281D50(char*);
void Player_StartFire(char*); void fn_802810E4(char*);
// state update handlers
void Player_UpdateIdle(char*); void fn_802857F0(char*); void fn_80285690(char*); void Player_UpdateFollow(char*);
void fn_8027D5F0(char*); void fn_8027CC90(char*); void fn_8027CB44(char*); void fn_8027C6C4(char*);
void fn_8027BE74(char*); void fn_8027B648(char*); void fn_8027AAD0(char*); void fn_8027A1E0(char*);
void fn_80279FE8(char*); void Player_UpdateLift(char*); void fn_80263C64(char*); void fn_80263860(char*);
void fn_802636D4(char*); void fn_802635D8(char*); void Player_StatePutDown(char*); void fn_80262BAC(char*);
void fn_80262254(char*); void fn_80261750(char*); void Player_UpdatePush(char*); void Player_UpdatePushMove(char*);
void fn_80279824(char*); void fn_802791B0(char*); void fn_80284978(char*); void fn_802844F8(char*);
void fn_802948C0(char*); void fn_80293FE4(char*); void Player_UpdateWarpMove(char*); void fn_80293900(char*);
void fn_80293774(char*); void fn_802935A4(char*); void fn_80293398(char*); void fn_80292ECC(char*);
void fn_802929FC(char*); void fn_80292820(char*); void fn_802925E4(char*); void fn_802924AC(char*);
void fn_802922EC(char*); void fn_80292198(char*); void fn_80291B8C(char*); void Player_UpdateDelayedAirborneSpin(char*);
void fn_802954DC(char*); void fn_802953A0(char*); void fn_80295268(char*); void fn_8029513C(char*);
void fn_80291F10(char*); void fn_80291D28(char*); void fn_80290FC0(char*); void fn_80277F98(char*);
void fn_8027776C(char*); void fn_8027761C(char*); void fn_80277220(char*); void fn_80277104(char*);
void Player_UpdateLeapFall(char*); void fn_8025DACC(char*); void fn_8025C894(char*); void fn_8025BEB0(char*);
void fn_8025B3F0(char*); void fn_8025B22C(char*); void fn_80283D00(char*); void fn_8028434C(char*);
void fn_80284294(char*); void fn_8025D6AC(char*); void Player_UpdateSpinPullState(char*); void fn_8025AB00(char*);
void fn_8025A15C(char*); void fn_80259830(char*); void fn_80258BE8(char*); void fn_80258890(char*);
void fn_802586D0(char*); void fn_80283948(char*); void fn_80282FE0(char*); void fn_80282ACC(char*);
void fn_80282958(char*); void fn_80282178(char*); void fn_80281E98(char*); void Player_UpdateDash(char*);
void fn_8028126C(char*); void Player_UpdateMashFree(char*);
// per-frame player parts
void fn_80242BC0(char*); void Player_UpdateSwimTimer(char*); void fn_80242CB0(char*); void Player_UpdateIceSlide(char*);
void Player_ClampToAreaBounds(char*); void fn_80270D08(char*); void fn_80261468(char*); void fn_80265DB0(char*);
void fn_8024EE24(char*); void fn_802585F4(char*); void fn_8025851C(char*); void fn_80258470(char*);
void fn_80258384(char*); void fn_8025825C(char*); void fn_8025819C(char*); void fn_802580E0(char*);
void fn_80258070(char*); void fn_80257FF4(char*); void Player_HandleItemUse(char*); void fn_8024BBB8(char*);
void fn_80247F58(char*); void fn_80247F0C(char*); void fn_8024762C(char*); void Player_UpdateFeetEffects(char*);
void fn_8027F1C8(char*); void Player_UpdatePlayerPush(char*); void fn_8024F63C(char*); void fn_80265D8C(char*);
void fn_80265D68(char*); void fn_80241E64(char*);
u8 fn_8025F418(char* p);
u8 fn_8022F478(s32 h);
s32 fn_8022D498(s32 h);
u8 Player_GetField_0xce8(char* p);
void* fn_8023E214(s32 h);
s32 fn_8023E10C(s32 h);
void Player_RequestState(char* p, s32 state);
void* fn_8023E32C(s32 h);
void fn_8030BD3C(void* a, s32 h);
s32 Player_GetFacingByIndex(s32 h);
void* ActorPool_GetByHandle(void* mgr, s32 handle);
u8 Player_TryPickUpActor(char* p, s32 handle, s32 a, s32 b);
void fn_8025F698(char* p, s32 a);
void* fn_80131F0C(void);
u8 fn_80131D98(void* a);
void HitPlayerGroup(s32 h, s32 a, void* pos, s32 b);
s32 fn_8024189C(char* p);
u8 fn_80241380(char* p);
u8 fn_802431B8(char* p);
u8 Tile_IsBlockedAt(char* pos, s32 room, s32 a);
void fn_8029E508(void* map, void* pos, s32 h, s32 room);
u8 Player_IsAttackHeld(char* p);
u8 fn_8025F590(char* p);
s32 fn_80239040(s32 a);
s32 fn_80238F78(s32 a);
u8 fn_802DEBF8(void);
u8 fn_802DEBA0(void);
void* Player_IsButtonHeld(char* p, s32 mask);
u8 GetPlayerDrawAlpha(s32 h);
u8 fn_802DEA34(void);
u8 fn_802DEABC(void);
s8 fn_8024EE0C(char* p);
s8 fn_8024EE14(char* p);
void UpdateEmitterPosition(void* effect, void* pos, s32 a, s32 b, s32 c);
u8 fn_802518AC(char* p, s32 a);
u8 fn_802255F4(const JGeometry::TVec3f& pos, s32 room);
void getMapTileId(char* pos, s32 room);
s32 fn_8026FC20(char* p);
}
extern bool lbl_8053ABA8;
extern bool lbl_8053ABF0;
extern void* lbl_8053AC98;
extern char* gGraphicsMgr;
extern const f32 lbl_8054043C;
extern const f32 lbl_80540440;
extern const f32 lbl_80540444;
extern const f32 lbl_80540448;
extern const f32 lbl_8054044C;
extern const f32 lbl_80540450;
extern const f32 lbl_80540454;

// fn_802413F0 takes the player, though the older callers here pass nothing.
static inline u8 playerCanAct(char* p) {
    return ((u8 (*)(char*))fn_802413F0)(p);
}

// Stops the looping effect held in `slot`.
static inline void playerStopEffect(char** slot) {
    char* effect = *slot;
    if (effect != 0) {
        *(u32*)(effect + 0xf4) |= 1;
        *(s32*)(effect + 0x24) = 1;
        *slot = 0;
    }
}

// Starts looping effect `id` at the player, facing the way the player faces.
static inline void* playerStartEffect(char* p, s32 id) {
    s32 room = *(s32*)(p + 0x3b4);
    return ((void* (*)(s32, void*, f32, s32, s32, s32, s32, s32, s32))SpawnParticleEffect)(
        room, p + 8, lbl_80540418, id, fn_8024EE14(p), fn_8024EE0C(p), 0, 0, 1);
}

extern "C" void fn_8027F16C(char* p);
extern "C" s32 fn_80240888(char* p);
extern "C" s32 fn_80248778(char* p);
static inline u8 gameModeIs(s32 mode) {
    u8 result = *(s32*)((char*)gGameContext + 0x4c) == mode;
    return result;
}

static inline u8 playerGroundAt(char* p, f32 y) {
    return fn_802255F4(JGeometry::TVec3f(*(f32*)(p + 8), y, *(f32*)(p + 0x10)), *(s32*)(p + 0x3b4));
}

#define pos (*(JGeometry::TVec3f*)(p + 8))
#define prev (*(JGeometry::TVec3f*)(p + 0x14))
#define vel (*(JGeometry::TVec3f*)(p + 0x35c))

extern "C" void fn_802870C8(char* p) {
    if (Player_GetField_0x454(p)) {
        pos = *(JGeometry::TVec3f*)(p + 0x32c);
        if (*(u8*)(p + 0x455)) {
            *(s32*)(p + 0x3b4) = 0;
            *(u8*)(p + 0x455) = 0;
        }
        *(u8*)(p + 0x11e9) = 0;
        if (*(u8*)(p + 0x1201) == 1) {
            *(u8*)(p + 0x1201) = 0;
        } else {
            fn_8027F16C(p);
        }
        *(u8*)(p + 0x1202) = 0;
        *(s32*)(p + 0xca8) = 0;
    } else {
        if (Player_GetFormation(p) == 4) {
            if (*(s32*)(p + 0x123c) == 1) {
                if (fn_80240888(p) != fn_80248778(p)) {
                    *(s32*)(p + 0x123c) = 0;
                    u32 kind = getMapCellType(p + 8, *(s32*)(p + 0x3b4));
                    if (!((u16)kind >= 4 && (u16)kind <= 7) && !((u16)kind >= 8 && (u16)kind <= 0xb) &&
                        !((u16)kind >= 0x18 && (u16)kind <= 0x1b) && !((u16)kind >= 8 && (u16)kind <= 0xb) &&
                        !((u16)kind >= 0x28 && (u16)kind <= 0x2b) && !((u16)kind >= 0x2c && (u16)kind <= 0x2f)) {
                        pos.x = 8.0f + (f32)(u32)((s32)pos.x & ~0xf);
                        pos.y = 8.0f + (f32)(u32)((s32)pos.y & ~0xf);
                    }
                }
            } else if (fn_80240888(p) == fn_80248778(p)) {
                *(s32*)(p + 0x123c) = 1;
            }
        } else {
            *(s32*)(p + 0x123c) = 0;
        }

        if (Player_GetFormation(p) != 4 && Player_IsLinked(p) && (!fn_8025F418(p) || fn_8022F478(*(s32*)(p + 0xd70)))) {
            if (fn_8022D75C(Player_GetLinkTargetIndex(p)) && !fn_80234ECC(Player_GetLinkTargetIndex(p)) &&
                fn_8022D498(Player_GetLinkTargetIndex(p)) != 0xc && fn_8022D498(Player_GetLinkTargetIndex(p)) != 0xd &&
                fn_8022D498(Player_GetLinkTargetIndex(p)) != 0x26) {
                if (!Player_GetField_0xce8(p) &&
                    !fn_8022BC38(Player_GetLinkTargetIndex(p), fn_8023E10C(Player_GetLinkTargetIndex(p)),
                                 fn_8023E214(Player_GetLinkTargetIndex(p)))) {
                    s32 state = *(s32*)(p + 0x1240);
                    if ((state == 8 || (u32)(state - 9) <= 1 || state == 0x39) &&
                        fn_8022D75C(ResolveLinkedPlayerIndex(*(s32*)(p + 4)))) {
                        Player_RequestState(p, 0);
                    }
                    *(u8*)(p + 0xcee) = 1;
                    if (fn_80234E30(Player_GetLinkTargetIndex(p))) {
                        *(u8*)(p + 0xcef) = 1;
                    }
                    fn_80241E64(p);
                    if (fn_80234E30(Player_GetLinkTargetIndex(p))) {
                        *(u8*)(p + 0xce9) = 0;
                    }
                    if (!fn_8022BC38(Player_GetLinkTargetIndex(p), *(s32*)(p + 0x3b4), p + 8)) {
                        u8 wasLower = 0;
                        if (*(s32*)(p + 0x3b4) < 8) {
                            wasLower = 1;
                        }
                        *(s32*)(p + 0x3b4) = GetPlayerRoom((void*)Player_GetLinkTargetIndex(p));
                        *(s32*)(p + 0xce4) = *(s32*)(p + 0x3b4);
                        pos = *(JGeometry::TVec3f*)GetPlayerPosition(Player_GetLinkTargetIndex(p));
                        *(JGeometry::TVec3f*)(p + 0xd1c) = *(JGeometry::TVec3f*)(p + 0xcbc) = pos;
                        if (wasLower) {
                            *(JGeometry::TVec3f*)(p + 0xcb0) = *(JGeometry::TVec3f*)fn_8023E32C(Player_GetLinkTargetIndex(p));
                        }
                        fn_8030BD3C(*(void**)(p + 0xbec), *(s32*)(p + 4));
                    }
                }
            } else if ((*(u8*)(p + 0xcee) == 1 || !fn_8022BC38(Player_GetLinkTargetIndex(p), *(s32*)(p + 0x3b4), p + 8)) &&
                       (*(u8*)(p + 0xcef) != 1 || !fn_80234E30(Player_GetLinkTargetIndex(p)))) {
                u8 wasLower = 0;
                if (*(s32*)(p + 0x3b4) < 8) {
                    wasLower = 1;
                }
                *(u8*)(p + 0xcee) = 0;
                *(u8*)(p + 0xcef) = 0;
                *(s32*)(p + 0x3b4) = GetPlayerRoom((void*)Player_GetLinkTargetIndex(p));
                *(s32*)(p + 0xce4) = *(s32*)(p + 0x3b4);
                pos = *(JGeometry::TVec3f*)GetPlayerPosition(Player_GetLinkTargetIndex(p));
                *(JGeometry::TVec3f*)(p + 0xd1c) = *(JGeometry::TVec3f*)(p + 0xcbc) = pos;
                if (wasLower) {
                    *(JGeometry::TVec3f*)(p + 0xcb0) = *(JGeometry::TVec3f*)fn_8023E32C(Player_GetLinkTargetIndex(p));
                }
                *(s32*)(p + 0x3dc) = *(s32*)(p + 0x3e8) = Player_GetFacingByIndex(Player_GetLinkTargetIndex(p));
                fn_8030BD3C(*(void**)(p + 0xbec), *(s32*)(p + 4));
            }
        }

        if (*(u8*)(p + 0xcee) == 0) {
            s32 carried = *(s32*)(p + 0xd88);
            if (carried >= 0) {
                if (ActorPool_GetByHandle(GetActorPool(), carried) != 0) {
                    if (Player_TryPickUpActor(p, *(s32*)(p + 0xd88), 1, 0)) {
                        *(s32*)(p + 0xd88) = -1;
                    }
                } else {
                    *(s32*)(p + 0xd88) = -1;
                }
            }

            if (*(u8*)(p + 0x124c)) {
                *(u8*)(p + 0x124c) = 0;
                switch (*(s32*)(p + 0x1240)) {
                case 3: fn_80285388(p); break;
                case 4: fn_8027D4F4(p); break;
                case 5: fn_8027CBB0(p); break;
                case 6: fn_8027CB24(p); break;
                case 7: fn_8027C6B8(p); break;
                case 8: fn_8027BC90(p); break;
                case 9: fn_8027B5F0(p); break;
                case 10: fn_8027AA10(p); break;
                case 11: fn_8027A178(p); break;
                case 13: fn_80285074(p); break;
                case 14: fn_80284DE4(p); break;
                case 26: fn_8028496C(p); break;
                case 51: fn_80277EBC(p); break;
                case 52: fn_8027774C(p); break;
                case 53: fn_802775C8(p); break;
                case 12: fn_80279F94(p); break;
                case 15: fn_802796B8(p); break;
                case 16: fn_802791AC(p); break;
                case 27: fn_8028447C(p); break;
                case 56: fn_80283D2C(p); break;
                case 21: fn_80263854(p); break;
                case 22: fn_802636D0(p); break;
                case 23: fn_802635D4(p); break;
                case 24: fn_802632A4(p); break;
                case 19: fn_80262B8C(p); break;
                case 20: fn_80262234(p); break;
                case 25: fn_8026173C(p); break;
                case 28: case 30: case 32: case 34: case 36: case 38: case 40: case 42: case 44: case 46: case 48:
                    fn_80290E90(p);
                    break;
                case 29: case 31: case 33: case 35: case 37: case 39: case 41: case 43: case 45: case 47: case 49:
                    fn_80290D58(p);
                    break;
                case 50:
                    fn_80290D58(p);
                    fn_80290F20(p);
                    break;
                case 54: fn_802771C8(p); break;
                case 55: fn_80277100(p); break;
                case 60: fn_8025B368(p); break;
                case 58: fn_8025C7BC(p); break;
                case 59: fn_8025BDD8(p); break;
                case 57: fn_8025D9FC(p); break;
                case 64: fn_80284290(p); break;
                case 65: fn_8025D6A0(p); break;
                case 66: fn_8025AEC4(p); break;
                case 67: fn_8025AAF4(p); break;
                case 68: fn_8025A0B0(p); break;
                case 69: fn_80259784(p); break;
                case 70: fn_80258BBC(p); break;
                case 71: fn_8025888C(p); break;
                case 72: fn_802586CC(p); break;
                case 73: fn_80283944(p); break;
                case 74: fn_80282FC8(p); break;
                case 75: fn_80282AA8(p); break;
                case 76: fn_802828A8(p); break;
                case 77: fn_8028211C(p); break;
                case 78: fn_80281E84(p); break;
                case 79: Player_EnterDash(p); break;
                case 80: fn_802811C0(p); break;
                case 81: fn_80280DD8(p); break;
                }
                *(u8*)(p + 0x124d) = 0;
                *(s32*)(p + 0x1248) = *(s32*)(p + 0x1240);
                *(s32*)(p + 0x1240) = *(s32*)(p + 0x1244);
                *(u8*)(p + 0x437) = *(u8*)(p + 0x3f8);
                *(u8*)(p + 0x438) = *(u8*)(p + 0x3f9);
                *(u8*)(p + 0x439) = *(u8*)(p + 0x3fa);
                *(u8*)(p + 0x43a) = *(u8*)(p + 0x3fb);
                *(u8*)(p + 0x43b) = *(u8*)(p + 0x3fc);
                *(u8*)(p + 0x43c) = *(u8*)(p + 0x3fd);
                *(u8*)(p + 0x3f9) = 0;
                *(u8*)(p + 0x3f8) = 0;
                *(u8*)(p + 0x3fb) = 0;
                *(u8*)(p + 0x3fa) = 0;
                *(u8*)(p + 0x3fd) = 0;
                *(u8*)(p + 0x3fc) = 0;
                *(u8*)(p + 0x43d) = 0;
                *(f32*)(p + 0x38c) = 0.0f;
                *(f32*)(p + 0x390) = 0.0f;
                *(f32*)(p + 0x2b8) = 0.0f;
                *(f32*)(p + 0x2bc) = 0.0f;
                *(f32*)(p + 0x2c0) = 0.0f;
                fn_8025F698(p, 1);
                switch (*(s32*)(p + 0x1240)) {
                case 0: fn_80285C28(p); break;
                case 1: fn_802859B8(p); break;
                case 2: fn_802857C8(p); break;
                case 3: fn_80285668(p); break;
                case 4: fn_8027DEA0(p); break;
                case 5: fn_8027D320(p); break;
                case 6: fn_8027CB9C(p); break;
                case 7: fn_8027CAA8(p); break;
                case 8: fn_8027C4FC(p); break;
                case 9: Player_EnterSpinAttack(p); break;
                case 10: fn_8027B304(p); break;
                case 11: fn_8027A908(p); break;
                case 12: fn_8027A0D4(p); break;
                case 17: fn_80264768(p); break;
                case 18: fn_80264410(p); break;
                case 21: fn_80263BA0(p); break;
                case 22: fn_80263848(p); break;
                case 23: fn_802636C4(p); break;
                case 24: fn_802635C8(p); break;
                case 19: Player_InitJumpWithChickenCheck(p); break;
                case 20: fn_80262B6C(p); break;
                case 25: fn_80262188(p); break;
                case 13: fn_8028537C(p); break;
                case 14: fn_80285068(p); break;
                case 15: Player_EnterState15(p); break;
                case 16: fn_8027966C(p); break;
                case 26: fn_80284DD0(p); break;
                case 27: fn_802848F0(p); break;
                case 28: fn_80294ADC(p); break;
                case 29: fn_80294374(p); break;
                case 30: fn_80293E8C(p); break;
                case 31: fn_80293B1C(p); break;
                case 32: fn_802938B8(p); break;
                case 33: fn_80293760(p); break;
                case 34: fn_80293534(p); break;
                case 35: fn_802932BC(p); break;
                case 36: fn_80292E90(p); break;
                case 37: fn_80292944(p); break;
                case 38: fn_802927B0(p); break;
                case 39: fn_802925C4(p); break;
                case 40: fn_80292454(p); break;
                case 41: fn_802922D0(p); break;
                case 42: fn_80291CB8(p); break;
                case 43: fn_80291B64(p); break;
                case 44: fn_80295584(p); break;
                case 45: fn_802954B8(p); break;
                case 46: fn_80295334(p); break;
                case 47: fn_80295240(p); break;
                case 48: fn_80292124(p); break;
                case 49: fn_80291E44(p); break;
                case 50: fn_8029185C(p); break;
                case 51: fn_802790C0(p); break;
                case 52: fn_80277E18(p); break;
                case 53: fn_8027769C(p); break;
                case 54: fn_80277580(p); break;
                case 55: fn_802771BC(p); break;
                case 56: Player_InitJumpToTarget(p); break;
                case 57: fn_8025E79C(p); break;
                case 58: fn_8025D090(p); break;
                case 59: fn_8025C79C(p); break;
                case 60: fn_8025BDC8(p); break;
                case 61: fn_8025B35C(p); break;
                case 62: fn_80283D20(p); break;
                case 63: fn_80284430(p); break;
                case 64: fn_80284328(p); break;
                case 65: fn_8025D7E4(p); break;
                case 66: fn_8025B218(p); break;
                case 67: fn_8025AEB0(p); break;
                case 68: fn_8025A9C0(p); break;
                case 69: fn_8025A04C(p); break;
                case 70: fn_80259660(p); break;
                case 71: fn_80258BA8(p); break;
                case 72: fn_80258880(p); break;
                case 73: fn_80283CEC(p); break;
                case 74: fn_80283848(p); break;
                case 75: fn_80282E6C(p); break;
                case 76: fn_80282A24(p); break;
                case 77: fn_8028286C(p); break;
                case 78: fn_80282094(p); break;
                case 79: fn_80281D50(p); break;
                case 80: Player_StartFire(p); break;
                case 81: fn_802810E4(p); break;
                }
            }

            if (fn_80131D98(fn_80131F0C()) || (s32)lbl_8053ABA8 != 0 || (s32)lbl_8053ABF0 != 0) {
                HitPlayerGroup(*(s32*)(p + 4), 0x20, p + 8, 0x12);
            } else if (fn_8024189C(p) <= 0 && !fn_80270A8C(p)) {
                Player_RequestState(p, 0x33);
            }
            *(u8*)(p + 0x11e9) = 0;
            *(u8*)(p + 0x1200) = 0;
            if (*(u8*)(p + 0x1201) == 1) {
                *(u8*)(p + 0x1201) = 0;
            } else {
                fn_8027F16C(p);
            }
            *(u8*)(p + 0x1202) = 0;
            *(u8*)(p + 0xb78) = 0;
            vel.z = 0.0f;
            if (fn_80241380(p) || *(s32*)(p + 0x1240) == 8 || *(s32*)(p + 0x1240) == 0x37) {
                pos += vel;
                if (vel.length() > 2.0f) {
                    vel.scale(0.95f);
                } else {
                    vel.scale(0.9f);
                }
            } else if (*(s32*)(p + 0x1240) == 0x12 || *(s32*)(p + 0x1240) == 0x15 || *(s32*)(p + 0x1240) == 0x16 ||
                       *(s32*)(p + 0x1240) == 0x17 || *(s32*)(p + 0x1240) == 0x18) {
                pos += vel;
                vel.scale(0.6f);
            } else {
                vel.scale(0.9f);
            }
            if (vel.length() < 0.2f) {
                vel.x = 0.0f;
                vel.y = 0.0f;
                vel.z = 0.0f;
            }
            switch (*(s32*)(p + 0x1240)) {
            case 0: Player_UpdateIdle(p); break;
            case 1: fn_802857F0(p); break;
            case 2: fn_80285690(p); break;
            case 3: Player_UpdateFollow(p); break;
            case 4: fn_8027D5F0(p); break;
            case 5: fn_8027CC90(p); break;
            case 6: fn_8027CB44(p); break;
            case 7: fn_8027C6C4(p); break;
            case 8: fn_8027BE74(p); break;
            case 9: fn_8027B648(p); break;
            case 10: fn_8027AAD0(p); break;
            case 11: fn_8027A1E0(p); break;
            case 12: fn_80279FE8(p); break;
            case 17: Player_UpdateLift(p); break;
            case 18: fn_80263C64(p); break;
            case 21: fn_80263860(p); break;
            case 22: fn_802636D4(p); break;
            case 23: fn_802635D8(p); break;
            case 24: Player_StatePutDown(p); break;
            case 19: fn_80262BAC(p); break;
            case 20: fn_80262254(p); break;
            case 25: fn_80261750(p); break;
            case 13: Player_UpdatePush(p); break;
            case 14: Player_UpdatePushMove(p); break;
            case 15: fn_80279824(p); break;
            case 16: fn_802791B0(p); break;
            case 26: fn_80284978(p); break;
            case 27: fn_802844F8(p); break;
            case 28: fn_802948C0(p); break;
            case 29: fn_80293FE4(p); break;
            case 30: Player_UpdateWarpMove(p); break;
            case 31: fn_80293900(p); break;
            case 32: fn_80293774(p); break;
            case 33: fn_802935A4(p); break;
            case 34: fn_80293398(p); break;
            case 35: fn_80292ECC(p); break;
            case 36: fn_802929FC(p); break;
            case 37: fn_80292820(p); break;
            case 38: fn_802925E4(p); break;
            case 39: fn_802924AC(p); break;
            case 40: fn_802922EC(p); break;
            case 41: fn_80292198(p); break;
            case 42: fn_80291B8C(p); break;
            case 43: Player_UpdateDelayedAirborneSpin(p); break;
            case 44: fn_802954DC(p); break;
            case 45: fn_802953A0(p); break;
            case 46: fn_80295268(p); break;
            case 47: fn_8029513C(p); break;
            case 48: fn_80291F10(p); break;
            case 49: fn_80291D28(p); break;
            case 50: fn_80290FC0(p); break;
            case 51: fn_80277F98(p); break;
            case 52: fn_8027776C(p); break;
            case 53: fn_8027761C(p); break;
            case 54: fn_80277220(p); break;
            case 55: fn_80277104(p); break;
            case 56: Player_UpdateLeapFall(p); break;
            case 57: fn_8025DACC(p); break;
            case 58: fn_8025C894(p); break;
            case 59: fn_8025BEB0(p); break;
            case 60: fn_8025B3F0(p); break;
            case 61: fn_8025B22C(p); break;
            case 62: fn_80283D00(p); break;
            case 63: fn_8028434C(p); break;
            case 64: fn_80284294(p); break;
            case 65: fn_8025D6AC(p); break;
            case 66: Player_UpdateSpinPullState(p); break;
            case 67: fn_8025AB00(p); break;
            case 68: fn_8025A15C(p); break;
            case 69: fn_80259830(p); break;
            case 70: fn_80258BE8(p); break;
            case 71: fn_80258890(p); break;
            case 72: fn_802586D0(p); break;
            case 73: fn_80283948(p); break;
            case 74: fn_80282FE0(p); break;
            case 75: fn_80282ACC(p); break;
            case 76: fn_80282958(p); break;
            case 77: fn_80282178(p); break;
            case 78: fn_80281E98(p); break;
            case 79: Player_UpdateDash(p); break;
            case 80: fn_8028126C(p); break;
            case 81: Player_UpdateMashFree(p); break;
            }

            if (fn_802431B8(p) && !Player_GetField_0xce8(p)) {
                if (playerRoomFlag(p)) {
                    JGeometry::TVec3f move = pos - prev;
                    move.x *= 0.25f;
                    if (move.y < 0.0f) {
                        move.y *= 0.25f;
                    }
                    if (move.z > 0.0f) {
                        move.z *= 0.25f;
                    }
                    pos.set(prev);
                    pos += move;
                } else {
                    JGeometry::TVec3f move = pos - prev;
                    move.x *= 0.25f;
                    move.y *= 0.25f;
                    if (move.z > 0.0f) {
                        move.z *= 0.25f;
                    }
                    pos.set(prev);
                    pos += move;
                }
            }
        }
    }

    if (*(u8*)(p + 0x3c0) == 0) {
        ((JGeometry::TVec3f*)(p + 0x2c))->set(pos);
        *(s32*)(p + 0x3bc) = *(s32*)(p + 0x3b4);
    }
    *(u8*)(p + 0x3c0) = 0;
    {
        u32 kind = getMapCellType(p + 0xd1c, *(s32*)(p + 0x3b4));
        if (Tile_IsBlockedAt(p + 0xd1c, *(s32*)(p + 0x3b4), 1) || (u16)kind == 3 || (u16)kind == 0xe) {
            if (*(s32*)(p + 0x3b4) < 8) {
                ((JGeometry::TVec3f*)(p + 0xd1c))->set(*(JGeometry::TVec3f*)(p + 0x2c4));
            } else {
                ((JGeometry::TVec3f*)(p + 0xd1c))->set(*(JGeometry::TVec3f*)(p + 0xcbc));
            }
        }
    }
    if (*(s32*)(p + 0x3dc) == 3) {
        JGeometry::TVec3f at = pos;
        at.y -= 10.0f;
        at.z = 0.0f;
        fn_8029E508(lbl_8053AC98, &at, *(s32*)(p + 4), *(s32*)(p + 0x3b4));
    }
    {
        char* q = p;
        for (int i = 0; i < 80; i++) {
            *(s32*)(q + 0xdb0) = -1;
            *(s32*)(q + 0x1030) = -1;
            q += 4;
        }
    }
    if (*(u8*)(p + 0xcad) == 1 && !Player_IsAttackHeld(p)) {
        *(u8*)(p + 0xcad) = 0;
        *(u8*)(p + 0x403) = 0;
    }
    Player_CheckLeaderSwitch((u8*)p);
    if (*(u8*)(p + 0x1215) == 1) {
        if (*(s32*)(p + 0x1240) != 3) {
            Player_RequestState(p, 3);
        }
        pos.set(*(JGeometry::TVec3f*)GetPlayerPosition(Player_GetLinkTargetIndex(p)));
        pos.z = 0.0f;
    }
    fn_80242BC0(p);
    Player_UpdateSwimTimer(p);
    fn_80242CB0(p);
    Player_UpdateIceSlide(p);
    Player_ClampToAreaBounds(p);
    if (!Player_GetField_0x454(p)) {
        fn_80270D08(p);
    }
    fn_80261468(p);
    fn_80265DB0(p);
    fn_8024EE24(p);
    fn_802585F4(p);
    fn_8025851C(p);
    fn_80258470(p);
    fn_80258384(p);
    fn_8025825C(p);
    fn_8025819C(p);
    fn_802580E0(p);
    fn_80258070(p);
    fn_80257FF4(p);
    Player_HandleItemUse(p);
    fn_8024BBB8(p);
    fn_80247F58(p);
    fn_80247F0C(p);
    fn_8024762C(p);
    Player_UpdateFeetEffects(p);
    fn_8027F1C8(p);
    if (fn_8025F590(p) && fn_80236B50(*(s32*)(p + 0xd70)) && *(s32*)(p + 0x1240) != 0x11 && *(s32*)(p + 0x1244) != 0x11) {
        fn_8025F698(p, 0);
    }
    if (*(s32*)(p + 0x488) > 0) {
        --*(s32*)(p + 0x488);
    }
    if (*(s32*)(p + 0xd58) > 0) {
        --*(s32*)(p + 0xd58);
    }
    if (*(s32*)(p + 0x122c) > 0) {
        --*(s32*)(p + 0x122c);
    }
    if (*(s32*)(p + 0x3f4) > 0) {
        --*(s32*)(p + 0x3f4);
    }
    if (*(s32*)(p + 0xd84) > 0) {
        --*(s32*)(p + 0xd84);
    }
    if (*(s32*)(p + 0x1218) > 0) {
        --*(s32*)(p + 0x1218);
    }
    if (*(s32*)(p + 0x44c) > 0) {
        --*(s32*)(p + 0x44c);
    }
    if (*(s32*)(p + 0x1220) > 0) {
        --*(s32*)(p + 0x1220);
    }
    if (*(s32*)(p + 0x3b0) > 0 && !fn_80240B84(p)) {
        --*(s32*)(p + 0x3b0);
    }
    if (Player_GetField_0x454(p)) {
        *(u8*)(p + 0x1200) = 0;
    }
    Player_UpdatePlayerPush(p);
    if (*(s32*)(p + 0xd98) > 0) {
        --*(s32*)(p + 0xd98);
        if (*(s32*)(p + 0xd98) == 0) {
            *(s32*)(p + 0xd9c) = -1;
        }
        if (*(s32*)(p + 0xd9c) >= 0) {
            s32 self = *(s32*)(p + 4);
            s32 owner = fn_80239040(*(s32*)(p + 0xd9c));
            if (owner == self) {
                *(s32*)(p + 0xd9c) = -1;
                *(s32*)(p + 0xd98) = 0;
            }
        }
    }
    fn_8024F63C(p);
    if (*(s32*)(p + 0xda8) > 0) {
        --*(s32*)(p + 0xda8);
        if (*(s32*)(p + 0xda8) == 0) {
            *(s32*)(p + 0xdac) = -1;
        }
        if (*(s32*)(p + 0xdac) >= 0) {
            s32 self = *(s32*)(p + 4);
            s32 owner = fn_80238F78(*(s32*)(p + 0xdac));
            if (owner == self) {
                *(s32*)(p + 0xdac) = -1;
                *(s32*)(p + 0xda8) = 0;
            }
        }
    }
    fn_80285F44(p);
    if (gameModeIs(0xb) == 0 && *((u8*)gGameContext + 0x7e) == 0 &&
        (*((u8*)gGameContext + 0x82) & (u8)(1 << *(s32*)(p + 4)))) {
        if (GetPlayerRoom((void*)fn_8024064C(p)) < 8) {
            *(u8*)(p + 0x13b8) = 0;
        } else {
            char* pad = (char*)fn_8008E328(PlayerIndexToPadChannel(*(s32*)(p + 0x11ec)));
            if (!fn_80247534(p) && pad != 0 && (*(u32*)(pad + 0x1c) & 0x10)) {
                if (*(u8*)(p + 0x13b8) == 1) {
                    *(u8*)(p + 0x13b8) = 0;
                } else {
                    *(u8*)(p + 0x13b8) = 1;
                }
            }
        }
    }
    Player_UpdateLookAheadPoint(p);
    fn_8028676C(p);
    if (Player_IsLinked(p) && *(u8*)(p + 0xcfe) == 1 && Player_GetFormation(p) != 4) {
        *(u8*)(p + 0xcfe) = 0;
    }
    if (!Player_GetField_0x454(p) && !fn_802DEBF8() && !fn_802DEBA0() && *((u8*)gGameContext + 0x7e) == 0 &&
        !Player_ShouldResolveLink(p) && Player_IsButtonHeld(p, 0x40) != 0) {
        if (Player_IsButtonHeld(p, 0x100) != 0) {
            char* game = *(char**)(gGraphicsMgr + 0x24);
            if (*(u8*)(game + 0x7f4) == 0) {
                *(u8*)(game + 0x7f5) = 1;
            }
        } else if (Player_IsButtonHeld(p, 0x200) != 0) {
            char* game = *(char**)(gGraphicsMgr + 0x24);
            s32 h = *(s32*)(p + 4);
            if (*(u8*)(game + 0x7f5) == 0) {
                *(u8*)(game + 0x7f4) = 1;
                *(s32*)(game + 0x7f8) = h;
                *(u8*)(game + 0x7f6) = 1;
            }
        }
    }
    if (fn_8025F418(p)) {
        if (fn_8022D75C(*(s32*)(p + 0xd70)) && fn_80234E30(*(s32*)(p + 0xd70))) {
            *(u8*)(p + 0xca0) = 0;
        } else {
            *(u8*)(p + 0xca0) = GetPlayerDrawAlpha(*(s32*)(p + 0xd70));
        }
    } else if (!Player_GetField_0xce8(p)) {
        if (Player_GetFormation(p) == 4 && fn_80240888(p) != fn_80248778(p)) {
            fn_80265D8C(p);
        } else if (Player_IsLinked(p) && fn_8022D75C(Player_GetLinkTargetIndex(p)) &&
                   fn_8022D498(Player_GetLinkTargetIndex(p)) != 0x27 &&
                   !fn_8022BC38(Player_GetLinkTargetIndex(p), fn_8023E10C(Player_GetLinkTargetIndex(p)),
                                fn_8023E214(Player_GetLinkTargetIndex(p)))) {
            *(u8*)(p + 0xca0) = 0;
        } else if (Player_GetFormation(p) != 4 && Player_IsLinked(p) && Player_IsBeingCarried(Player_GetLinkTargetIndex(p)) &&
                   !fn_80236B50(Player_GetLinkTargetIndex(p)) && !fn_80270A8C(p)) {
            fn_80265D68(p);
        } else {
            fn_80265D8C(p);
        }
    }
    if (fn_802DEA34()) {
        char* effect = *(char**)(p + 0x138c);
        if (effect != 0 && *(s32*)(p + 0x3e4) != *(s32*)(p + 0x3dc)) {
            *(u32*)(effect + 0xf4) |= 1;
            *(s32*)(effect + 0x24) = 1;
            *(char**)(p + 0x138c) = 0;
        }
        if (Player_GetField_0x454(p) || *(u8*)(p + 0x456) != 0 || fn_80270A8C(p) || fn_802412A4(p) || !playerCanAct(p) ||
            (Player_GetFormation(p) == 4 && Player_ShouldResolveLink(p))) {
            playerStopEffect((char**)(p + 0x138c));
        } else if (*(char**)(p + 0x138c) == 0) {
            switch (*(s32*)(p + 0x3dc)) {
            case 0:
                *(void**)(p + 0x138c) = playerStartEffect(p, 0x501);
                break;
            case 1:
                *(void**)(p + 0x138c) = playerStartEffect(p, 0x500);
                break;
            case 2:
                *(void**)(p + 0x138c) = playerStartEffect(p, 0x4ff);
                break;
            case 3:
                *(void**)(p + 0x138c) = playerStartEffect(p, 0x502);
                break;
            }
        } else {
            UpdateEmitterPosition(*(void**)(p + 0x138c), p + 8, fn_8024EE14(p), fn_8024EE0C(p), 1);
        }
    }
    if (fn_802DEABC()) {
        f32 y; f32 z; s32 room;
        if (Player_GetField_0x454(p) || fn_80270A8C(p) || fn_802412A4(p) || !playerCanAct(p) ||
            (playerRoomFlag(p) && (!fn_802518AC(p, 1) || !(y = 8.0f + pos.y, room = *(s32*)(p + 0x3b4), z = pos.z, fn_802255F4(JGeometry::TVec3f(pos.x, y, z), room)))) ||
            (!playerRoomFlag(p) && (pos.z > 0.0f || !fn_802255F4(pos, *(s32*)(p + 0x3b4)))) ||
            linkedDistanceXY(pos - prev) < 1.0f) {
            playerStopEffect((char**)(p + 0x1390));
        } else if (*(char**)(p + 0x1390) == 0) {
            *(void**)(p + 0x1390) = playerStartEffect(p, 0xd7);
        } else {
            UpdateEmitterPosition(*(void**)(p + 0x1390), p + 8, fn_8024EE14(p), fn_8024EE0C(p), 0);
        }
    }
    getMapTileId(p + 8, *(s32*)(p + 0x3b4));
    if (Player_GetField_0x454(p) || fn_80270A8C(p) || fn_802412A4(p) || fn_80240D50(p) || !playerCanAct(p) ||
        fn_8026FC20(p) > 0 || playerRoomFlag(p) || pos.z > 0.0f || linkedDistanceXY(pos - prev) < 1.0f ||
        (!fn_80224E88(p + 8, *(s32*)(p + 0x3b4)) && !fn_80224B88(p + 8, *(s32*)(p + 0x3b4)))) {
        playerStopEffect((char**)(p + 0x1394));
    } else if (*(char**)(p + 0x1394) == 0) {
        *(void**)(p + 0x1394) = ((void* (*)(s32, void*, f32, s32, s32, s32, s32, s32, s32))SpawnParticleEffect)(
            *(s32*)(p + 0x3b4), p + 8, 1.0f, 0x1b1, 0, -1, 0, 0, 1);
    } else {
        UpdateEmitterPosition(*(void**)(p + 0x1394), p + 8, 0, -1, 1);
    }
    if (*(u8*)(p + 0xce9) == 0) {
        if ((*(JGeometry::TVec3f*)(p + 0xcbc) - pos).length() > 10.0f && Player_IsLinked(p) &&
            !fn_8022D75C(Player_GetLinkTargetIndex(p))) {
            *(u8*)(p + 0xce9) = 1;
        }
    }
}

