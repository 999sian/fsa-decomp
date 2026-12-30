#include "types.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JGeometry/Box.h"

#pragma auto_inline off

struct Player;
struct PlayerManager {
    void* vtable;
    Player* players[4];
};

extern "C" PlayerManager* gPlayerMgr;
extern "C" const f32 lbl_80540008;
extern "C" const f32 lbl_8054000C;
extern "C" const f32 lbl_80540014;
extern "C" const f32 lbl_80540018;
extern "C" void* gGameContext;
extern "C" void* lbl_8053AC98;
extern "C" void* lbl_8053AD70;
extern "C" void* gSoundMgr;

static inline u8 isPlayerEnabled(int index)
{
    if (gPlayerMgr == NULL) return 0;
    if (index < 0) return 0;
    if (index >= 4) return 0;
    if (gPlayerMgr->players[index] == NULL) return 0;
    return *((u8*)gPlayerMgr->players[index] + 0xcac);
}

static inline f32 lerp8022(f32 t, f32 to, f32 from)
{
    return from + t * (to - from);
}

static inline u8 isPlayerEnabledP(int index, Player* player)
{
    if (gPlayerMgr == NULL) return 0;
    if (index < 0) return 0;
    if (index >= 4) return 0;
    if (player == NULL) return 0;
    return *((u8*)player + 0xcac);
}

extern "C" {
int fn_80240AF0(Player*);
int Player_GetFormation(Player*);
int fn_80257DB4(Player*);
int fn_802416C4(Player*);
int fn_80257DB4(Player*);
int fn_8023FC08(Player*);
int fn_8023FC24(Player*);
int fn_8023FFAC(Player*);
int fn_802454C0(Player*);
int fn_802456FC(Player*);
int fn_80245938(Player*);
int fn_80245B74(Player*);
int fn_80245DB0(Player*);
int fn_80245FEC(Player*);
int fn_80246228(Player*);
u8 fn_802408C0(Player*);
int Player_GetFormation(Player*);
int GetBusyLocked(Player*);
int fn_8024BB94(Player*);
int Player_GetField_0xce8(Player*);
int fn_8024FF6C(Player*);
int fn_802517E4(Player*);
int fn_80241478(Player*);
int Player_UpdatePlayerPush(Player*);
int Player_HasPushedWallLongEnough(Player*);
int Player_IsPushing(Player*);
int fn_8024F630(Player*);
int fn_8028FC2C(Player*);
int fn_80240818(Player*);
int fn_8024AFF8(Player*);
int fn_8024B24C(Player*);
int fn_80248778(Player*);
int Player_GetGroupMemberCount(Player*);
int Player_IsLinked(Player*);
int fn_8024C35C(Player*);
int fn_80240DCC(Player*);
int fn_8024C458(Player*);
int fn_8024E03C(Player*);
int fn_8024E060(Player*);
int Player_GetField_0x454(Player*);
int fn_8024D98C(Player*);
int fn_8024DCD0(Player*);
int fn_8025FEDC(Player*);
int fn_8025FF70(Player*);
int fn_8026000C(Player*);
int fn_802413F0(Player*);
int fn_80241230(Player*);
int fn_802412A4(Player*);
int fn_80240B84(Player*);
int fn_80240888(Player*);
int GetField_0xcfe(Player*);
int fn_80240AD4(Player*);
int fn_80240AF0(Player*);
int fn_80240AF8(Player*);
int fn_80240B00(Player*);
int fn_80240B20(Player*);
int fn_80240B5C(Player*);
int fn_80240B70(Player*);
int fn_80240D50(Player*);
int fn_80240628(Player*);
int Player_GetLinkTargetIndex(Player*);
int Player_IsAttackTriggered(Player*);
int fn_80247534(Player*);
int fn_80247564(Player*);
int fn_80246904(Player*, int);
int Player_IsButtonHeld(Player*, int);
int Player_CheckPadButtons(Player*, int);
f32 fn_80246F28(Player*);
f32 fn_8024712C(Player*);
f32 fn_80247330(Player*);
void fn_8024B9E8(Player*);
void fn_8024BAEC(Player*);
void Player_ReleaseHeld(Player*);
void fn_8024B274(Player*);
void fn_8023FBF0(Player*);
void IncrementField_0x1224(Player*);
void fn_8023FC10(Player*, int);
void fn_80241B44(Player*, f32*);
void fn_8024B2BC(Player*, JGeometry::TVec3<f32>*);
void fn_8024E020(Player*, const JGeometry::TVec3<f32>&);
void fn_8024EFF8(Player*, int);
void fn_8024F54C(Player*, int);
void PlayPlayerSound(Player*, int);
int fn_80241E28(Player*, int, const JGeometry::TVec3<f32>&);
int fn_8025EDD4(Player*, int, const JGeometry::TVec3<f32>&);
int fn_8024DA64(Player*, int, u8);
int fn_8024D99C(Player*, const JGeometry::TVec3<f32>&, u8);
void Player_SetFormation(Player*, int, int);
void Player_GetCollisionProbePosition(Player*, int, JGeometry::TVec2<f32>*);
void fn_8025EE0C(Player*, int, const JGeometry::TVec3<f32>&);
void fn_802408C8(Player*, int, const JGeometry::TVec3<f32>&);
int fn_8024B108(Player*, int);
int fn_8025AA24(Player*, int);
int fn_8025AA8C(Player*, int);
int ClaimField_0x11f4(Player*, int);
int fn_8025EF68(Player*, int);
int fn_8025EE34(Player*, int);
int fn_8025EE48(Player*, int);
int fn_8024C460(Player*, int);
int fn_8024C4C4(Player*, int);
int Player_TryActivateTargetEffect(Player*, int);
int fn_8024C828(Player*, int);
int fn_8025FDD0(Player*, const JGeometry::TVec3<f32>&);
int fn_8024EFA0(Player*, u8);
int fn_80260048(Player*, int);
int fn_802600A0(Player*, int);
int fn_802426E0(Player*, int);
int fn_80242704(Player*, int);
int Player_CanRequestState(Player*, int);
int fn_80240670(Player*);
int Player_TryPickUpActor(Player*, int, u8, u8);
int fn_8024DC00(Player*, const JGeometry::TVec3<f32>&, int, u8, u8, u8, u8);
int fn_80290070(Player*, int, const JGeometry::TVec3<f32>&, const JGeometry::TVec3<f32>&, int);
void fn_80138B7C(void*);
void fn_8029D898(void*, int);
void fn_80248DD8(Player*);
void fn_8026FC8C(Player*);
void fn_80241E64(Player*);
void fn_80242560(Player*);
void fn_80248DAC(Player*);
void fn_80248E94(Player*, int);
u8 fn_80241BA0(Player*, int, const JGeometry::TVec3<f32>&, u8);
int fn_80241DD0(Player*, int, const JGeometry::TVec3<f32>&);
void fn_8023FF90(Player*, const JGeometry::TVec3<f32>&);
bool isSamePlayerGroup(int, int);
void SetBusyLocked(Player*);
const JGeometry::TVec2<f32>& fn_802422C4(Player*);
u8 GbaLink_GetState(int);
u8 fn_8024CA0C(Player*, int);
void Player_OfferInteraction(Player*, int, int, u8, u8);
void Player_OfferInteractionInArea(Player*, const JGeometry::TBox2<f32>&, int, int, u8, u8);
u8 fn_8024D058(Player*, u8);
void fn_8037AE30(void*);
void fn_8025F698(Player*, int);
void Player_PlaceAfterTransition(Player*);
void fn_80457F6C(void*);
int fn_80242624(Player*, const JGeometry::TVec3<f32>&);
int GetPtrField_0x4(Player*);

static inline int pIsLinked(int i) {
    if (gPlayerMgr == NULL) return 0;
    if (!isPlayerEnabled(i)) return 0;
    return Player_IsLinked(gPlayerMgr->players[i]);
}
static inline int pLinkTarget(int i) {
    if (gPlayerMgr == NULL) return -1;
    if (!isPlayerEnabled(i)) return -1;
    return Player_GetLinkTargetIndex(gPlayerMgr->players[i]);
}
extern "C" u8 Player_GetCapabilityFlag(Player* p);
extern "C" u8 Player_IsEnabled(int idx);
extern "C" int fn_80241964(Player*);
static inline u8 isEnabled2(int i) {
    if (gPlayerMgr == NULL) return 0;
    if (i < 0) return 0;
    if (i >= 4) return 0;
    if (gPlayerMgr->players[i] == NULL) return 0;
    return Player_GetCapabilityFlag(gPlayerMgr->players[i]);
}
static inline int isLinked2(int i) {
    if (gPlayerMgr == NULL) return 0;
    if (!isEnabled2(i)) return 0;
    return Player_IsLinked(gPlayerMgr->players[i]);
}
static inline int linkTarget2(int i) {
    if (gPlayerMgr == NULL) return -1;
    if (!isEnabled2(i)) return -1;
    return Player_GetLinkTargetIndex(gPlayerMgr->players[i]);
}
static inline int isLinked3(int i) {
    if (gPlayerMgr == NULL) return 0;
    if (!Player_IsEnabled(i)) return 0;
    return Player_IsLinked(gPlayerMgr->players[i]);
}
static inline int linkTarget3(int i) {
    if (gPlayerMgr == NULL) return -1;
    if (!Player_IsEnabled(i)) return -1;
    return Player_GetLinkTargetIndex(gPlayerMgr->players[i]);
}

void ResumeStageMusic()
{
    fn_80138B7C(gGameContext);
}

void PlayTimedStateMusic()
{
    fn_8029D898(lbl_8053AC98, 0x19);
}

u8 fn_8022ADB0()
{
    if (gPlayerMgr == NULL) return 0;
    return *((u8*)gPlayerMgr + 0x73);
}

void fn_8022ADCC()
{
    if (gPlayerMgr == NULL) return;
    *((u8*)gPlayerMgr + 0x73) = 0;
}

void fn_8022ADE4()
{
    if (gPlayerMgr == NULL) return;
    *((u8*)gPlayerMgr + 0x73) = 1;
}

static inline u8 playerMgrByte(u32 offset)
{
    if (gPlayerMgr == NULL) return 0;
    return *((u8*)gPlayerMgr + offset);
}

u8 fn_8022ADFC()
{
    u8 r;
    if (gPlayerMgr == NULL) return 0;
    if (playerMgrByte(0x6c)) return 1;
    if (playerMgrByte(0x6d)) return 1;
    if (playerMgrByte(0x6e)) return 1;
    if (playerMgrByte(0x6f)) return 1;
    if (playerMgrByte(0x70)) return 1;
    if (playerMgrByte(0x71)) return 1;
    if (playerMgrByte(0x72)) return 1;
    return 0;
}


u8 fn_8022AF10()
{
    if (gPlayerMgr == NULL) return 0;
    return *((u8*)gPlayerMgr + 0x72);
}

void fn_8022AF2C()
{
    if (gPlayerMgr == NULL) return;
    *((u8*)gPlayerMgr + 0x72) = 0;
}

void fn_8022AF44()
{
    if (gPlayerMgr == NULL) return;
    *((u8*)gPlayerMgr + 0x72) = 1;
}

u8 fn_8022AF5C()
{
    if (gPlayerMgr == NULL) return 0;
    return *((u8*)gPlayerMgr + 0x71);
}

void fn_8022AF78()
{
    if (gPlayerMgr == NULL) return;
    *((u8*)gPlayerMgr + 0x71) = 0;
    for (int index = 0; index < 4; index++) {
        if (isPlayerEnabled(index)) {
            fn_8024D98C(gPlayerMgr->players[index]);
            fn_8024BAEC(gPlayerMgr->players[index]);
            fn_80248E94(gPlayerMgr->players[index], 0);
            fn_8026FC8C(gPlayerMgr->players[index]);
        }
    }
}

void fn_8022B064()
{
    if (gPlayerMgr == NULL) return;
    *((u8*)gPlayerMgr + 0x71) = 1;
    for (int index = 0; index < 4; index++) {
        if (isPlayerEnabled(index)) {
            fn_8024D98C(gPlayerMgr->players[index]);
            fn_80248DD8(gPlayerMgr->players[index]);
        }
    }
}

void fn_8022B130()
{
    if (gPlayerMgr == NULL) return;
    *((u8*)gPlayerMgr + 0x70) = 0;
}

void fn_8022B148()
{
    if (gPlayerMgr == NULL) return;
    *((u8*)gPlayerMgr + 0x70) = 1;
}

u8 fn_8022B160()
{
    if (gPlayerMgr == NULL) return 0;
    return *((u8*)gPlayerMgr + 0x6f);
}

void fn_8022B17C()
{
    if (gPlayerMgr == NULL) return;
    *((u8*)gPlayerMgr + 0x6f) = 0;
}

void fn_8022B194()
{
    if (gPlayerMgr == NULL) return;
    *((u8*)gPlayerMgr + 0x6f) = 1;
}

u8 fn_8022B1AC()
{
    if (gPlayerMgr == NULL) return 0;
    return *((u8*)gPlayerMgr + 0x6e);
}

void fn_8022B1C8()
{
    if (gPlayerMgr == NULL) return;
    *((u8*)gPlayerMgr + 0x6e) = 0;
}

void fn_8022B1E0()
{
    if (gPlayerMgr == NULL) return;
    *((u8*)gPlayerMgr + 0x6e) = 1;
}

u8 fn_8022B1F8()
{
    if (gPlayerMgr == NULL) return 0;
    return *((u8*)gPlayerMgr + 0x6d);
}

void fn_8022B214()
{
    if (gPlayerMgr == NULL) return;
    *((u8*)gPlayerMgr + 0x6d) = 0;
}

void fn_8022B22C()
{
    if (gPlayerMgr == NULL) return;
    *((u8*)gPlayerMgr + 0x6d) = 1;
}

u8 fn_8022B244()
{
    if (gPlayerMgr == NULL) return 0;
    return *((u8*)gPlayerMgr + 0x6c);
}

void fn_8022B260()
{
    if (gPlayerMgr == NULL) return;
    *((u8*)gPlayerMgr + 0x6c) = 0;
}

void fn_8022B278()
{
    if (gPlayerMgr == NULL) return;
    *((u8*)gPlayerMgr + 0x6c) = 1;
    for (int index = 0; index < 4; index++) {
        if (isPlayerEnabled(index)) {
            fn_8026FC8C(gPlayerMgr->players[index]);
        }
    }
}

static inline int p40AF0(int i) {
    if (gPlayerMgr == NULL) return 0;
    if (!isPlayerEnabled(i)) return 0;
    return fn_80240AF0(gPlayerMgr->players[i]);
}
static inline int p486A0(int i) {
    if (gPlayerMgr == NULL) return 0;
    if (!isPlayerEnabled(i)) return 0;
    return Player_GetFormation(gPlayerMgr->players[i]);
}
static inline int pIsLinkedU8(int i) {
    if (gPlayerMgr == NULL) return 0;
    if (!isPlayerEnabled(i)) return 0;
    return Player_IsLinked(gPlayerMgr->players[i]);
}
static inline int p416C4(int i) {
    if (gPlayerMgr == NULL) return 0;
    if (!isPlayerEnabled(i)) return 0;
    return fn_802416C4(gPlayerMgr->players[i]);
}

// Check whether the player's action can update, including the state of any linked players.
int fn_8022B334(int playerIndex)
{
    if (gPlayerMgr == NULL) return 0;
    if ((u8)p40AF0(playerIndex)) return 0;
    if (p486A0(playerIndex) == 4) {
        if (!(u8)fn_80257DB4(gPlayerMgr->players[playerIndex])) return 0;
    } else if (p486A0(playerIndex) == 5) {
        if ((u8)pIsLinked(playerIndex)) {
            if (p416C4(playerIndex) != 7 || !(u8)fn_8024B24C(gPlayerMgr->players[playerIndex])) return 0;
        }
        if (!(u8)fn_80257DB4(gPlayerMgr->players[playerIndex])) return 0;
    } else {
        for (int linkedIndex = 0; linkedIndex < 4; linkedIndex++) {
            if (isPlayerEnabled(linkedIndex) && (playerIndex == linkedIndex || isSamePlayerGroup(playerIndex, linkedIndex))) {
                if (!(u8)p40AF0(linkedIndex) && !(u8)fn_80257DB4(gPlayerMgr->players[linkedIndex])) return 0;
            }
        }
    }
    return 1;
}

int fn_8022B7C4(int index)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return fn_8023FC08(gPlayerMgr->players[index]);
    return 0;
}

void fn_8022B860(int index, int a0)
{
    if (gPlayerMgr == NULL) return;
    if (isPlayerEnabled(index)) fn_8023FC10(gPlayerMgr->players[index], a0);
}

void fn_8022B8EC(int index, f32* a0)
{
    if (gPlayerMgr == NULL) return;
    if (isPlayerEnabled(index)) fn_80241B44(gPlayerMgr->players[index], a0);
}

u8 fn_8022B978(int room, const JGeometry::TVec3<f32>& position, u8 mode)
{
    if (gPlayerMgr == NULL) return 0;
    for (int index = 0; index < 4; index++) {
        if (isPlayerEnabled(index) && (u8)fn_80241BA0(gPlayerMgr->players[index], room, position, mode)) return 1;
    }
    return 0;
}

u8 fn_8022BA58(int room, const JGeometry::TVec3<f32>& position)
{
    if (gPlayerMgr == NULL) return 0;
    for (int index = 0; index < 4; index++) {
        if (isPlayerEnabled(index) && (u8)fn_80241DD0(gPlayerMgr->players[index], room, position)) return 1;
    }
    return 0;
}

u8 fn_8022BB48(int room, const JGeometry::TVec3<f32>& position)
{
    if (gPlayerMgr == NULL) return 0;
    for (int index = 0; index < 4; index++) {
        if (isPlayerEnabled(index) && (u8)fn_80241E28(gPlayerMgr->players[index], room, position)) return 1;
    }
    return 0;
}

int fn_8022BC38(int index, int a0, const JGeometry::TVec3<f32>& a1)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return fn_80241E28(gPlayerMgr->players[index], a0, a1);
    return 0;
}

int fn_8022BCD4(int index)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return fn_8023FC24(gPlayerMgr->players[index]);
    return 0;
}

void fn_8022BD70()
{
    if (gPlayerMgr == NULL) return;
    for (int index = 0; index < 4; index++) {
        if (isPlayerEnabled(index)) fn_80241E64(gPlayerMgr->players[index]);
    }
}

void fn_8022BE24(int index, const JGeometry::TVec3<f32>& position)
{
    if (gPlayerMgr == NULL) return;
    if (isPlayerEnabled(index)) {
        JGeometry::TVec3<f32> copy(position);
        fn_8023FF90(gPlayerMgr->players[index], copy);
    }
}

int fn_8022BECC(int index)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return fn_8023FFAC(gPlayerMgr->players[index]);
    return 0;
}

int fn_8022BF68(int index)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return fn_802454C0(gPlayerMgr->players[index]);
    return 0;
}

int fn_8022C004(int index)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return fn_802456FC(gPlayerMgr->players[index]);
    return 0;
}

int fn_8022C0A0(int index)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return fn_80245938(gPlayerMgr->players[index]);
    return 0;
}

int fn_8022C13C(int index)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return fn_80245B74(gPlayerMgr->players[index]);
    return 0;
}

int fn_8022C1D8(int index)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return fn_80245DB0(gPlayerMgr->players[index]);
    return 0;
}

int fn_8022C274(int index)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return fn_80245FEC(gPlayerMgr->players[index]);
    return 0;
}

int fn_8022C310(int index)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return fn_80246228(gPlayerMgr->players[index]);
    return 0;
}

int fn_8022C3AC(int index)
{
    if (gPlayerMgr == NULL) return 0;
    if (index < 0) return 0;
    if (index >= 4) return 0;
    if (isPlayerEnabled(index)) return Player_IsAttackTriggered(gPlayerMgr->players[index]);
    return 0;
}

int fn_8022C46C(int index, int a0)
{
    if (gPlayerMgr == NULL) return 0;
    if (index < 0) return 0;
    if (index >= 4) return 0;
    if (isPlayerEnabled(index)) return fn_80246904(gPlayerMgr->players[index], a0);
    return 0;
}

int fn_8022C52C(int index, int a0)
{
    if (gPlayerMgr == NULL) return 0;
    if (index < 0) return 0;
    if (index >= 4) return 0;
    if (isPlayerEnabled(index)) return Player_IsButtonHeld(gPlayerMgr->players[index], a0);
    return 0;
}

int fn_8022C5EC(int index, int a0)
{
    if (gPlayerMgr == NULL) return 0;
    if (index < 0) return 0;
    if (index >= 4) return 0;
    if (isPlayerEnabled(index)) return Player_CheckPadButtons(gPlayerMgr->players[index], a0);
    return 0;
}

f32 fn_8022C6AC(int index)
{
    if (gPlayerMgr == NULL) return lbl_80540008;
    if (index < 0) return lbl_80540008;
    if (index >= 4) return lbl_80540008;
    if (isPlayerEnabled(index)) return fn_80246F28(gPlayerMgr->players[index]);
    return lbl_80540008;
}

f32 Player_GetStickYByIndex(int index)
{
    if (gPlayerMgr == NULL) return lbl_80540008;
    if (index < 0) return lbl_80540008;
    if (index >= 4) return lbl_80540008;
    if (isPlayerEnabled(index)) return fn_8024712C(gPlayerMgr->players[index]);
    return lbl_80540008;
}

f32 Player_GetStickXByIndex(int index)
{
    if (gPlayerMgr == NULL) return lbl_80540008;
    if (index < 0) return lbl_80540008;
    if (index >= 4) return lbl_80540008;
    if (isPlayerEnabled(index)) return fn_80247330(gPlayerMgr->players[index]);
    return lbl_80540008;
}

int fn_8022C8EC(int index)
{
    if (gPlayerMgr == NULL) return 0;
    if (index < 0) return 0;
    if (index >= 4) return 0;
    if (isPlayerEnabled(index)) return fn_80247534(gPlayerMgr->players[index]);
    return 0;
}

int fn_8022C9AC(int index)
{
    if (gPlayerMgr == NULL) return 0;
    if (index < 0) return 0;
    if (index >= 4) return 0;
    if (isPlayerEnabled(index)) return fn_80247564(gPlayerMgr->players[index]);
    return 0;
}

void SetPlayerFormation(int index, int a0, int a1)
{
    if (gPlayerMgr == NULL) return;
    if (isPlayerEnabled(index)) Player_SetFormation(gPlayerMgr->players[index], a0, a1);
}

int GetPlayerFormation(int index)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return Player_GetFormation(gPlayerMgr->players[index]);
    return 0;
}

void fn_8022CB94(int index)
{
    if (gPlayerMgr == NULL) return;
    if (isPlayerEnabled(index)) fn_8024B9E8(gPlayerMgr->players[index]);
}

void fn_8022CC20(int index)
{
    if (gPlayerMgr == NULL) return;
    if (isPlayerEnabled(index)) fn_8024BAEC(gPlayerMgr->players[index]);
}

int fn_8022CCAC(int index)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return GetBusyLocked(gPlayerMgr->players[index]);
    return 0;
}

void ReleasePlayerHeld(int index)
{
    if (gPlayerMgr == NULL) return;
    if (isPlayerEnabled(index)) Player_ReleaseHeld(gPlayerMgr->players[index]);
}

int fn_80241380(Player*);
void Player_GetFormationTarget(Player*, JGeometry::TVec3<f32>*);
extern JGeometry::TVec3<f32> lbl_804CF460;
static inline int playerLinkReady(int index)
{
    if (gPlayerMgr == NULL) return 0;
    if (!isPlayerEnabled(index)) return 0;
    return fn_80241380(gPlayerMgr->players[index]);
}
static inline JGeometry::TVec3<f32>& playerPosition(int index)
{
    if (gPlayerMgr == NULL) return *(JGeometry::TVec3<f32>*)(u32)&lbl_804CF460;
    if (!isPlayerEnabled(index)) return *(JGeometry::TVec3<f32>*)(u32)&lbl_804CF460;
    return *(JGeometry::TVec3<f32>*)((u8*)gPlayerMgr->players[index] + 8);
}
void ClearBusyLocked(Player*);
void fn_8022CDD4(int index)
{
    if (gPlayerMgr == NULL) return;
    if (isPlayerEnabled(index)) {
        for (int i = 0; i < 4; i++) {
            if (isPlayerEnabled(i) && (index == i || isSamePlayerGroup(index, i))) {
                ClearBusyLocked(gPlayerMgr->players[i]);
            }
        }
    }
}

void fn_8022CF08(int owner)
{
    if (gPlayerMgr == NULL) return;
    for (int index = 0; index < 4; index++) {
        if (isPlayerEnabled(index) && (owner == index || isSamePlayerGroup(owner, index))) {
            SetBusyLocked(gPlayerMgr->players[index]);
        }
    }
}

#pragma opt_loop_invariants off
f32 fn_8022CFE8(int index)
{
    if (gPlayerMgr == NULL) return lbl_80540008;
    f32 maximum = lbl_80540008;
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i) && (u8)pIsLinked(i) && (u8)playerLinkReady(i) && isSamePlayerGroup(index, i)) {
            JGeometry::TVec3<f32> pos;
            Player_GetFormationTarget(gPlayerMgr->players[i], &pos);
            if ((playerPosition(i) - pos).length() > maximum) {
                maximum = (playerPosition(i) - pos).length();
            }
        }
    }
    return maximum;
}
#pragma opt_loop_invariants reset
void fn_8024BB88(Player*);
void fn_8022D36C(int index)
{
    if (gPlayerMgr == NULL) return;
    if (isPlayerEnabled(index)) {
        for (int i = 0; i < 4; i++) {
            if (isPlayerEnabled(i) && isSamePlayerGroup(index, i)) {
                fn_8024BB88(gPlayerMgr->players[i]);
            }
        }
    }
}

int fn_8022D498(int index)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return fn_8024BB94(gPlayerMgr->players[index]);
    return 0;
}

int IsPlayerLinked(int);
int GetPlayerLinkTargetIndex(int);
int fn_80234004(int);

static inline int linkMode3(int i) {
    if (gPlayerMgr == NULL) return 0;
    if (!Player_IsEnabled(i)) return 0;
    return Player_GetFormation(gPlayerMgr->players[i]);
}
static inline int linkCount3(int i) {
    if (gPlayerMgr == NULL) return 0;
    if (!Player_IsEnabled(i)) return 0;
    return fn_80240888(gPlayerMgr->players[i]);
}
static inline int linkCount1(int i) {
    if (gPlayerMgr == NULL) return 0;
    if (!isPlayerEnabled(i)) return 0;
    return fn_80240888(gPlayerMgr->players[i]);
}
static inline bool sameLinkDeep(int a, int b) {
    if (gPlayerMgr == NULL) return 0;
    if (a < 0) return 0;
    if (a >= 4) return 0;
    if (b < 0) return 0;
    if (b >= 4) return 0;
    if (!Player_IsEnabled(a)) return 0;
    if (!Player_IsEnabled(b)) return 0;
    if (a == b) return 1;
    if ((u8)IsPlayerLinked(a)) {
        if (b == GetPlayerLinkTargetIndex(a)) return 1;
        if (GetPlayerLinkTargetIndex(a) == GetPlayerLinkTargetIndex(b)) return 1;
        else return 0;
    }
    if ((u8)IsPlayerLinked(b)) return GetPlayerLinkTargetIndex(b) == a;
    return 0;
}
static inline bool sameLinkOuter(int a, int b) {
    if (gPlayerMgr == NULL) return 0;
    if (a < 0) return 0;
    if (a >= 4) return 0;
    if (b < 0) return 0;
    if (b >= 4) return 0;
    if (!isEnabled2(a)) return 0;
    if (!isEnabled2(b)) return 0;
    if (a == b) return 1;
    if ((u8)isLinked3(a)) {
        if (b == linkTarget3(a)) return 1;
        if (linkTarget3(a) == linkTarget3(b)) return 1;
        else return 0;
    }
    if ((u8)isLinked3(b)) return linkTarget3(b) == a;
    return 0;
}

int ResolveLinkedPlayerIndex(int idx);

static inline int lastLinkedPlayer(int target)
{
    if (gPlayerMgr == NULL) return -1;
    if (!isEnabled2(target)) return target;
    if ((u8)isLinked3(target)) {
        target = linkTarget3(target);
        if (gPlayerMgr == NULL) return -1;
        if (!Player_IsEnabled(target)) return target;
        if ((u8)IsPlayerLinked(target)) target = ResolveLinkedPlayerIndex(GetPlayerLinkTargetIndex(target));
        else switch (GetPlayerFormation(target)) {
        case 4: {
            int count;
            int scan;
            scan = target;
            count = 0;
            while (count < fn_80234004(target)) {
                ++count;
                ++scan;
                while (!isSamePlayerGroup(scan, target)) ++scan;
            }
            target = scan;
            break;
        }
        default: break;
        }
    } else switch (linkMode3(target)) {
    case 4: {
        int count;
        int scan;
        scan = target;
        count = 0;
        while (count < linkCount3(target)) {
            ++count;
            ++scan;
            while (!sameLinkDeep(scan, target)) ++scan;
        }
        target = scan;
        break;
    }
    default: break;
    }
    return target;
}

int fn_8022D534(int idx) {
    int cVar;
    int iVar;

    if (gPlayerMgr == NULL) return 0;
    if (!isPlayerEnabled(idx)) return 0;
    if (gPlayerMgr == NULL) {
        cVar = 0;
    } else if (!isPlayerEnabled(idx)) {
        cVar = 1;
    } else {
        cVar = fn_80240670(gPlayerMgr->players[idx]);
    }
    if ((u8)cVar) {
        iVar = ResolveLinkedPlayerIndex(idx);
        if (gPlayerMgr == NULL) return 0;
        return !isPlayerEnabled(iVar) ? 0 : Player_GetField_0xce8(gPlayerMgr->players[iVar]);
    }
    if (gPlayerMgr == NULL) return 0;
    return !isPlayerEnabled(idx) ? 0 : Player_GetField_0xce8(gPlayerMgr->players[idx]);
}

int fn_8022D75C(int index)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return Player_GetField_0xce8(gPlayerMgr->players[index]);
    return 0;
}

int fn_8022D7F8(int index)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return fn_8024FF6C(gPlayerMgr->players[index]);
    return 0;
}

int fn_8022D894(int index)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return fn_802517E4(gPlayerMgr->players[index]);
    return 0;
}

int fn_8022D930(int index)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return fn_80241478(gPlayerMgr->players[index]);
    return 0;
}

int fn_8022D9CC(int index)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return Player_UpdatePlayerPush(gPlayerMgr->players[index]);
    return 0;
}

int HasPlayerPushedWallLongEnough(int index)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return Player_HasPushedWallLongEnough(gPlayerMgr->players[index]);
    return 0;
}

int IsPlayerPushing(int index)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return Player_IsPushing(gPlayerMgr->players[index]);
    return 0;
}

int fn_8022DBA0(int index)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return fn_8024F630(gPlayerMgr->players[index]);
    return 0;
}

int fn_8022DC3C(int index)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return fn_8028FC2C(gPlayerMgr->players[index]);
    return 0;
}

int Player_IsGrabbed(int index)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return fn_80240818(gPlayerMgr->players[index]);
    return 0;
}

int Player_ReleaseGrab(int index)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return fn_8024AFF8(gPlayerMgr->players[index]);
    return 0;
}

int fn_8022DE10(int index, int a0)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return fn_8024B108(gPlayerMgr->players[index], a0);
    return 0;
}

int fn_8022DEAC(int index)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return fn_8024B24C(gPlayerMgr->players[index]);
    return 0;
}

void fn_8022DF48(int index)
{
    if (gPlayerMgr == NULL) return;
    if (isPlayerEnabled(index)) fn_8024B274(gPlayerMgr->players[index]);
}

// Retail returns a reference to a stack temporary on both failure paths.
const JGeometry::TVec2<f32>& fn_8022DFD4(int index)
{
    if (gPlayerMgr == NULL) return JGeometry::TVec2<f32>(lbl_80540008, lbl_80540008);
    if (!isPlayerEnabled(index)) return JGeometry::TVec2<f32>(lbl_80540008, lbl_80540008);
    return fn_802422C4(gPlayerMgr->players[index]);
}

void fn_8022E088(int index, int a0, JGeometry::TVec2<f32>* a1)
{
    if (gPlayerMgr == NULL) return;
    if (isPlayerEnabled(index)) Player_GetCollisionProbePosition(gPlayerMgr->players[index], a0, a1);
}

void fn_8022E114(int index, JGeometry::TVec3<f32>* a0)
{
    if (gPlayerMgr == NULL) return;
    if (isPlayerEnabled(index)) fn_8024B2BC(gPlayerMgr->players[index], a0);
}

int fn_8022E1A0(int index, int a0)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return fn_8025AA24(gPlayerMgr->players[index], a0);
    return 0;
}

int fn_8022E23C(int index, int a0)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return fn_8025AA8C(gPlayerMgr->players[index], a0);
    return 0;
}

void fn_8022E2D8(int value)
{
    if (gPlayerMgr == NULL) return;
    for (int index = 0; index < 4; index++) {
        if (isPlayerEnabled(index)) ClaimField_0x11f4(gPlayerMgr->players[index], value);
    }
}

int fn_8022E39C(int index, int a0)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return ClaimField_0x11f4(gPlayerMgr->players[index], a0);
    return 0;
}

// Whether two players belong to the same linked group: they're the same player, one is linked to the
// other, or both are linked to the same player. False when either isn't playing.
extern "C" bool isSamePlayerGroup(int playerA, int playerB)
{
    if (gPlayerMgr == NULL) return false;
    if (playerA < 0) return false;
    if (playerA >= 4) return false;
    if (playerB < 0) return false;
    if (playerB >= 4) return false;
    if (!isPlayerEnabled(playerA)) return false;
    if (!isPlayerEnabled(playerB)) return false;
    if (playerA == playerB) return true;
    if ((u8)pIsLinked(playerA)) {
        if (playerB == pLinkTarget(playerA)) return true;
        return (u8)(pLinkTarget(playerA) == pLinkTarget(playerB));
    }
    if ((u8)pIsLinked(playerB)) {
        return pLinkTarget(playerB) == playerA;
    }
    return false;
}

int fn_8022E8D4(int index)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return fn_80248778(gPlayerMgr->players[index]);
    return 0;
}

int fn_8022E970(int index)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return Player_GetGroupMemberCount(gPlayerMgr->players[index]);
    return 0;
}

int ResolveLinkedPlayerIndex(int index)
{
    if (gPlayerMgr == NULL) return -1;
    if (!isPlayerEnabled(index)) return index;
    if ((u8)pIsLinked(index)) return lastLinkedPlayer(pLinkTarget(index));
    if (p486A0(index) != 4) return index;
    int scan = index;
    int count = 0;
    while (count < linkCount1(index)) {
        ++scan;
        ++count;
        while (!sameLinkOuter(scan, index)) ++scan;
    }
    return scan;
}

int fn_8022F340(int index)
{
    if (gPlayerMgr == NULL) return -1;
    if (isPlayerEnabled(index)) return fn_80240628(gPlayerMgr->players[index]);
    return -1;
}

int GetPlayerLinkTargetIndex(int index)
{
    if (gPlayerMgr == NULL) return -1;
    if (isPlayerEnabled(index)) return Player_GetLinkTargetIndex(gPlayerMgr->players[index]);
    return -1;
}

int fn_8022F478(int index)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return fn_80240670(gPlayerMgr->players[index]);
    return 1;
}

int IsPlayerLinked(int index)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return Player_IsLinked(gPlayerMgr->players[index]);
    return 0;
}

int fn_8022F5B0(int index)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return fn_8024C35C(gPlayerMgr->players[index]);
    return 0;
}

int fn_8022F64C(int index)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return fn_80240DCC(gPlayerMgr->players[index]);
    return 0;
}

int fn_8022F6E8(int index, int a0)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return fn_8025EF68(gPlayerMgr->players[index], a0);
    return 0;
}

int fn_8022F784(int index, int a0, const JGeometry::TVec3<f32>& a1)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return fn_8025EDD4(gPlayerMgr->players[index], a0, a1);
    return 0;
}

void fn_8022F820(int index, int a0, const JGeometry::TVec3<f32>& a1)
{
    if (gPlayerMgr == NULL) return;
    if (isPlayerEnabled(index)) fn_8025EE0C(gPlayerMgr->players[index], a0, a1);
}

int fn_8022F8AC(int index, int a0)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return fn_8025EE34(gPlayerMgr->players[index], a0);
    return 0;
}

int fn_8022F948(int index, int a0)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return fn_8025EE48(gPlayerMgr->players[index], a0);
    return 0;
}

int TryPlayerPickUpActor(int index, int a0, u8 a1, u8 a2)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return Player_TryPickUpActor(gPlayerMgr->players[index], a0, a1, a2);
    return 0;
}

int fn_8022FA80(int index)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return fn_8024C458(gPlayerMgr->players[index]);
    return 0;
}

int fn_8022FB1C(int index, int a0)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return fn_8024C460(gPlayerMgr->players[index], a0);
    return 0;
}

int fn_8022FBB8(int index, int a0)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return fn_8024C4C4(gPlayerMgr->players[index], a0);
    return 0;
}

int fn_8022FC54(int index, int a0)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return Player_TryActivateTargetEffect(gPlayerMgr->players[index], a0);
    return 0;
}

int fn_8022FCF0(int index, int a0)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return fn_8024C828(gPlayerMgr->players[index], a0);
    return 0;
}

int Talk_GetRequestingPlayer(int value)
{
    if (gPlayerMgr == NULL) return -1;
    for (int index = 0; index < 4; index++) {
        if (isPlayerEnabled(index) && !GbaLink_GetState(index) && fn_8024CA0C(gPlayerMgr->players[index], value)) return index;
    }
    return -1;
}

void fn_8022FE80(int index, int room, int handle, u8 mode, u8 flags)
{
    if (gPlayerMgr == NULL) return;
    Player_OfferInteraction(gPlayerMgr->players[index], room, handle, mode, flags);
}

void Players_OfferInteractionInArea(const JGeometry::TBox2<f32>& bounds, int room, int handle, u8 mode, u8 flags)
{
    if (gPlayerMgr == NULL) return;
    for (int index = 0; index < 4; index++) {
        if (isPlayerEnabled(index)) Player_OfferInteractionInArea(gPlayerMgr->players[index], bounds, room, handle, mode, flags);
    }
}

void fn_8022FF8C(int index, const JGeometry::TBox2<f32>& bounds, int room, int handle, u8 mode, u8 flags)
{
    if (gPlayerMgr == NULL) return;
    Player_OfferInteractionInArea(gPlayerMgr->players[index], bounds, room, handle, mode, flags);
}

void fn_8022FFC4(int index, const JGeometry::TVec3<f32>& a0)
{
    if (gPlayerMgr == NULL) return;
    if (isPlayerEnabled(index)) fn_8024E020(gPlayerMgr->players[index], a0);
}

int fn_80230050(int index)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return fn_8024E03C(gPlayerMgr->players[index]);
    return 0;
}

int fn_802300EC(int index)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return fn_8024E060(gPlayerMgr->players[index]);
    return 0;
}

int fn_80230188(int index)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return Player_GetField_0x454(gPlayerMgr->players[index]);
    return 0;
}

u8 fn_80230224(int index, int value)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return fn_8024D058(gPlayerMgr->players[index], value);
    return 0;
}

int fn_802302C4(int index, int a0, u8 a1)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return fn_8024DA64(gPlayerMgr->players[index], a0, a1);
    return 0;
}

int fn_80230360(int index)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return fn_8024D98C(gPlayerMgr->players[index]);
    return 0;
}

int fn_802303FC(int index, const JGeometry::TVec3<f32>& a0, u8 a1)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return fn_8024D99C(gPlayerMgr->players[index], a0, a1);
    return 0;
}

int SetPlayerPoseAtPosition(int index, const JGeometry::TVec3<f32>& a0, int a1, u8 a2, u8 a3, u8 a4, u8 a5)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return fn_8024DC00(gPlayerMgr->players[index], a0, a1, a2, a3, a4, a5);
    return 0;
}

u8 fn_80230534(int value)
{
    if (gPlayerMgr == NULL) return 0;
    u8 narrowed = (u8)value;
    for (int index = 0; index < 4; index++) {
        if (isPlayerEnabled(index) && !fn_8024D058(gPlayerMgr->players[index], narrowed)) return 0;
    }
    fn_8037AE30(lbl_8053AD70);
    return 1;
}

int fn_8023061C(int index, int a1)
{
    if (gPlayerMgr == NULL) return 0;
    if (!isPlayerEnabled(index)) return 0;
    u8 flag = a1;
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i) && isSamePlayerGroup(index, i) && !fn_8024D058(gPlayerMgr->players[i], flag)) return 0;
    }
    return 1;
}

void fn_8037AE00(void*);
u8 fn_8023077C()
{
    if (gPlayerMgr == NULL) return 0;
    for (int index = 0; index < 4; index++) {
        if (isPlayerEnabled(index) && !(u8)fn_8024E060(gPlayerMgr->players[index])) return 0;
    }
    for (int index = 0; index < 4; index++) {
        if (isPlayerEnabled(index) && !(u8)fn_8024DCD0(gPlayerMgr->players[index])) return 0;
    }
    fn_8037AE00(lbl_8053AD70);
    return 1;
}

int fn_802308E0(int index)
{
    if (gPlayerMgr == NULL) return 0;
    if (!isPlayerEnabled(index)) return 0;
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i) && isSamePlayerGroup(index, i) && !(u8)fn_8024E060(gPlayerMgr->players[i])) return 0;
    }
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i) && isSamePlayerGroup(index, i) && !(u8)fn_8024DCD0(gPlayerMgr->players[i])) return 0;
    }
    return 1;
}

int fn_80230AD4(int index)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return fn_8024DCD0(gPlayerMgr->players[index]);
    return 0;
}

int Player_GetDirectionByIndex(int index)
{
    if (gPlayerMgr == NULL) return 2;
    if (isPlayerEnabled(index) == 0) return 2;
    return *(int*)((u8*)gPlayerMgr->players[index] + 0x3e8);
}

void fn_80230BF4(int index, int value)
{
    if (gPlayerMgr == NULL) return;
    if (!isPlayerEnabled(index)) return;
    Player* player = gPlayerMgr->players[index];
    *(int*)((u8*)player + 0x3e8) = value;
    *(int*)((u8*)player + 0x3dc) = value;
}

void fn_80230C6C(int index)
{
    if (gPlayerMgr == NULL) return;
    if (isPlayerEnabled(index)) fn_8025F698(gPlayerMgr->players[index], 0);
}

int Player_GetFacingByIndex(int index)
{
    if (gPlayerMgr == NULL) return 2;
    if (isPlayerEnabled(index) == 0) return 2;
    return *(int*)((u8*)gPlayerMgr->players[index] + 0x3dc);
}

int fn_80230D80(int index, const JGeometry::TVec3<f32>& a0)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return fn_8025FDD0(gPlayerMgr->players[index], a0);
    return 0;
}

int fn_80230E1C(int index, u8 a0)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return fn_8024EFA0(gPlayerMgr->players[index], a0);
    return 0;
}

void fn_80230EB8(int index, int a0)
{
    if (gPlayerMgr == NULL) return;
    if (isPlayerEnabled(index)) fn_8024EFF8(gPlayerMgr->players[index], a0);
}

void fn_80230F44(int index, int a0)
{
    if (gPlayerMgr == NULL) return;
    if (isPlayerEnabled(index)) fn_8024F54C(gPlayerMgr->players[index], a0);
}

void PlayPlayerSoundByIndex(int index, int a0)
{
    if (gPlayerMgr == NULL) return;
    if (isPlayerEnabled(index)) PlayPlayerSound(gPlayerMgr->players[index], a0);
}

int fn_8023105C(int index)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return fn_8025FEDC(gPlayerMgr->players[index]);
    return 0;
}

int fn_802310F8(int index)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return fn_8025FF70(gPlayerMgr->players[index]);
    return 0;
}

int fn_80231194(int index)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return fn_8026000C(gPlayerMgr->players[index]);
    return 0;
}

int fn_80231230(int index, int a0)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return fn_80260048(gPlayerMgr->players[index], a0);
    return 0;
}

int fn_802312CC(int index, int a0)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return fn_802600A0(gPlayerMgr->players[index], a0);
    return 0;
}

void fn_80231368()
{
    if (gPlayerMgr == NULL) return;
    for (int index = 0; index < 4; index++) {
        if (isPlayerEnabled(index)) Player_PlaceAfterTransition(gPlayerMgr->players[index]);
    }
    fn_80457F6C(gSoundMgr);
}

void fn_80231424()
{
    if (gPlayerMgr == NULL) return;
    for (int index = 0; index < 4; index++) {
        if (isPlayerEnabled(index)) fn_80242560(gPlayerMgr->players[index]);
    }
}

int Player_RequestKnockback(int index, const JGeometry::TVec3<f32>& position)
{
    if (gPlayerMgr == NULL) return 0;
    if (!isPlayerEnabled(index)) return 0;
    JGeometry::TVec3<f32> copy(position);
    return fn_80242624(gPlayerMgr->players[index], copy);
}

int fn_80231590(int index, int a0)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return fn_802426E0(gPlayerMgr->players[index], a0);
    return 0;
}

int fn_8023162C(int index, int a0)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return fn_80242704(gPlayerMgr->players[index], a0);
    return 0;
}

extern JGeometry::TVec3<f32> lbl_804CF460;
int fn_802316C8(int idx, int p2, const JGeometry::TVec3<f32>& p3) {
    if (gPlayerMgr == NULL) return 0;
    if (!isPlayerEnabled(idx)) return 0;
    return fn_80290070(gPlayerMgr->players[idx], p2, playerPosition(idx), p3, 0x11);
}

int fn_802317F0(int index, int a0, const JGeometry::TVec3<f32>& a1, const JGeometry::TVec3<f32>& a2, int a3)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return fn_80290070(gPlayerMgr->players[index], a0, a1, a2, a3);
    return 0;
}

int fn_8023188C(int index)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return fn_802413F0(gPlayerMgr->players[index]);
    return 0;
}

void fn_80231928(int index)
{
    if (gPlayerMgr == NULL) return;
    if (isPlayerEnabled(index)) fn_8023FBF0(gPlayerMgr->players[index]);
}

int fn_802319B4(int index, int a0)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return Player_CanRequestState(gPlayerMgr->players[index], a0);
    return 0;
}

u8 fn_802527B0(Player*, s32*);
static inline u8 playerMgrBusy()
{
    if (gPlayerMgr == NULL) return 0;
    if (playerMgrByte(0x6c)) return 1;
    if (playerMgrByte(0x6d)) return 1;
    if (playerMgrByte(0x6e)) return 1;
    if (playerMgrByte(0x6f)) return 1;
    if (playerMgrByte(0x70)) return 1;
    if (playerMgrByte(0x71)) return 1;
    if (playerMgrByte(0x72)) return 1;
    return 0;
}
static inline int playerUnavailable(int index)
{
    if (gPlayerMgr == NULL) return 0;
    if (!isPlayerEnabled(index)) return 1;
    return fn_80240670(gPlayerMgr->players[index]);
}
static inline int playerRoom(int index)
{
    if (gPlayerMgr == NULL) return 0;
    if (!isPlayerEnabled(index)) return 0;
    return *((int*)((u8*)gPlayerMgr->players[index] + 0x3b4));
}
int fn_80231A50(void)
{
    // Find the sole eligible player without an exit direction if that player is on a GBA and the others agree on their exit.
    if (playerMgrBusy()) return -1;
    if (playerMgrByte(0x73)) return -1;
    JGeometry::TVec2<s32> sharedExitDirection;
    sharedExitDirection.set(0, 0);
    int remainingPlayer = -1;
    for (int playerIndex = 0; playerIndex < 4; playerIndex++) {
        Player* player = gPlayerMgr->players[playerIndex];
        if (player != NULL && isPlayerEnabled(playerIndex) && !(u8)playerUnavailable(playerIndex)) {
            s32 exitDirection[2];
            if (!fn_802527B0(player, exitDirection)) {
                if (remainingPlayer == -1) remainingPlayer = playerIndex;
                else return -1;
            } else {
                if (sharedExitDirection.x * sharedExitDirection.x + sharedExitDirection.y * sharedExitDirection.y <=
                    (s32)(lbl_8054000C * FLT_EPSILON)) {
                    sharedExitDirection.x = exitDirection[0];
                    sharedExitDirection.y = exitDirection[1];
                } else {
                    u8 sameDirection = sharedExitDirection.x == exitDirection[0] && sharedExitDirection.y == exitDirection[1];
                    if (!sameDirection) return -1;
                }
            }
        }
    }
    if (remainingPlayer < 0) return -1;
    return playerRoom(remainingPlayer) < 8 ? -1 : remainingPlayer;
}

u8 fn_802527B0(Player*, s32*);
void fn_80248DB8(Player*);
void* GetAreaManager(void);
int fn_80124600(s32*);
int fn_802DD3D4(void*, s32*);
void fn_80457F60(void*);
void fn_802DCE5C(void*, s32*);
void fn_802520C0(Player*, s32*);
int fn_8025F590(Player*);
int fn_8025F418(Player*);
int fn_80270A8C(Player*);
int fn_80270A04(Player*);
int fn_80270A58(Player*);
int fn_8025F448(Player*);
static inline int gate_Player_GetField_0x454(int i) {
 if(gPlayerMgr==NULL) return 0;
 if(!isPlayerEnabled(i)) return 0;
 return Player_GetField_0x454(gPlayerMgr->players[i]);
}
static inline int gate_fn_80240818(int i) {
 if(gPlayerMgr==NULL) return 0;
 if(!isPlayerEnabled(i)) return 0;
 return fn_80240818(gPlayerMgr->players[i]);
}
static inline int gate_Player_GetField_0xce8(int i) {
 if(gPlayerMgr==NULL) return 0;
 if(!isPlayerEnabled(i)) return 0;
 return Player_GetField_0xce8(gPlayerMgr->players[i]);
}
static inline int gate_GetBusyLocked(int i) {
 if(gPlayerMgr==NULL) return 0;
 if(!isPlayerEnabled(i)) return 0;
 return GetBusyLocked(gPlayerMgr->players[i]);
}
static inline int gate_GetField_0xcfe(int i) {
 if(gPlayerMgr==NULL) return 0;
 if(!isPlayerEnabled(i)) return 0;
 return GetField_0xcfe(gPlayerMgr->players[i]);
}
static inline int gate_fn_80270A58(int i) {
 if(gPlayerMgr==NULL) return 1;
 if(!isPlayerEnabled(i)) return 1;
 return fn_80270A58(gPlayerMgr->players[i]);
}
static inline int gate_fn_8025F448(int i) {
 if(gPlayerMgr==NULL) return 0;
 if(!isPlayerEnabled(i)) return 0;
 return fn_8025F448(gPlayerMgr->players[i]);
}
static inline int gate_fn_80270A04(int i) {
 if(gPlayerMgr==NULL) return 1;
 if(!isPlayerEnabled(i)) return 1;
 return fn_80270A04(gPlayerMgr->players[i]);
}
static inline int gate_fn_8025F590(int i) {
 if(gPlayerMgr==NULL) return 0;
 if(!isPlayerEnabled(i)) return 0;
 return fn_8025F590(gPlayerMgr->players[i]);
}
static inline int gate_fn_8025F418(int i) {
 if(gPlayerMgr==NULL) return 0;
 if(!isPlayerEnabled(i)) return 0;
 return fn_8025F418(gPlayerMgr->players[i]);
}
static inline int gate_fn_80270A8C(int i) {
 if(gPlayerMgr==NULL) return 1;
 if(!isPlayerEnabled(i)) return 1;
 return fn_80270A8C(gPlayerMgr->players[i]);
}
static inline u8 playerGate43f(int i) {
 if(gPlayerMgr==NULL) return 0;
 if(!isPlayerEnabled(i)) return 0;
 return ((u8*)gPlayerMgr->players[i])[0x43f];
}
extern "C" s32 gTransitionLeader;
static inline void clearTransitionPlayers() {
    if (gPlayerMgr==NULL) return;
    for(int i=0;i<4;i++) {
        if(isPlayerEnabled(i)) fn_80241E64(gPlayerMgr->players[i]);
    }
}
void fn_80231DE4(void) {
    int i;
    for(i=0;i<4;i++) {
        Player* p=gPlayerMgr->players[i];
        if(p!=NULL && isPlayerEnabled(i)) {
            s32 local[2]; local[0]=0;local[1]=0;
            if(fn_802527B0(p,local)) {
                for(int j=0;j<4;j++) {
                    if((u8)isSamePlayerGroup(i,j) && gPlayerMgr!=NULL && isPlayerEnabled(j)) fn_80248DB8(gPlayerMgr->players[j]);
                }
            }
        }
    }
    if(playerMgrBusy()) return;
    if(((u8*)gGameContext)[0x96]) return;
    if(playerMgrByte(0x73)) return;
    GetAreaManager();
    JGeometry::TVec2<s32> best;
    best.set(0,0);
    for(int i=0;i<4;i++) {
        Player* p=gPlayerMgr->players[i];
        if(p!=NULL && isPlayerEnabled(i)) {
            if((u8)gate_Player_GetField_0x454(i)) return;
            if((u8)gate_fn_80240818(i)) return;
            if((u8)gate_Player_GetField_0xce8(i)) {
                if(!playerGate43f(i)) return;
                if(*(s32*)((u8*)GetAreaManager()+4)!=0) return;
                switch(*(s32*)((u8*)GetAreaManager()+8)) { case 0: break; default: return; }
            }
            if((u8)gate_GetBusyLocked(i)) return;
            if((u8)gate_GetField_0xcfe(i)) return;
            if((u8)gate_fn_80270A58(i)) return;
            if(!(u8)gate_fn_8025F448(i)) {
                if(!(u8)Player_CanRequestState(p,0x1b)) return;
                if(!(u8)playerUnavailable(i)) {
                    if(!(u8)gate_fn_80270A04(i) || ((u8*)p)[0xd2d]) {
                        s32 out[2];
                        if(!fn_802527B0(p,out)) return;
                        if(best.x*best.x+best.y*best.y<=(s32)(lbl_8054000C*FLT_EPSILON)) {
                            best.x=out[0];best.y=out[1];
                            gTransitionLeader=i;
                        } else {
                            u8 same=best.x==out[0] && best.y==out[1];
                            if(!same) return;
                        }
                    }
                }
            }
        }
    }
    switch(fn_80124600(&best.x)) {case 0:return;case 1:return;}
    if(best.x*best.x+best.y*best.y<=(s32)(lbl_8054000C*FLT_EPSILON)) return;
    if(!(u8)fn_802DD3D4(GetAreaManager(),&best.x)) return;
    fn_80457F60(gSoundMgr);
    clearTransitionPlayers();
    fn_802DCE5C(GetAreaManager(),&best.x);
    for(int i=0;i<4;i++) {
        Player* p=gPlayerMgr->players[i];
        if((u8)gate_fn_8025F590(i)) {
            *(s32*)((u8*)p+0xd70)=-1;
            ((u8*)p)[0xd64]=0;
            *(u32*)((u8*)p+0xd6c)=0x4e554c4c;
        } else if((u8)gate_fn_8025F418(i)) {
            *(s32*)((u8*)p+0xd70)=-1;
            *(f32*)((u8*)p+0x10)=lbl_80540008;
        }
        if(p!=NULL && isPlayerEnabled(i) && !(u8)gate_fn_80270A8C(i)) fn_802520C0(p,&best.x);
    }
}

#define PF(p, off, T) (*(T*)((u8*)(p) + (off)))

struct PlayerBoxes8022 {
    u8 pad0[0x8];
    u8 m8[0x354];
    JGeometry::TVec3<f32> m35c;
    u8 pad368[0x4c];
    s32 m3b4;
    u8 pad3b8[0x24];
    s32 m3dc;
    u8 pad3e0[0x10];
    s32 m3f0;
    u8 pad3f4[0x64];
    u8 m458;
    u8 pad459[0x47];
    JGeometry::TBox2<f32> m4a0;
    JGeometry::TBox2<f32> m4b0;
    u8 m4c0[0x12c];
    JGeometry::TBox2<f32> m5ec;
};
#define PB(p) ((PlayerBoxes8022*)(p))

struct PlainVec8022 {
    f32 x, y, z;
};

static inline JGeometry::TVec3<f32> negated8022(const JGeometry::TVec3<f32>& v)
{
    JGeometry::TVec3<f32> r;
    r.negate(v);
    return r;
}

static inline bool isZero8022(const JGeometry::TVec3<f32>& v)
{
    return v.squared() <= lbl_8054000C * FLT_EPSILON;
}

struct RoomFlags8022 {
    u8 flag(u32 i) { return mFlags[i]; }
    u8 pad[0x131df];
    u8 mFlags[1];
};

extern "C" const f32 lbl_80540010;
extern "C" const f32 lbl_8054001C;
extern "C" const f32 lbl_80540020;
extern "C" const f32 lbl_80540024;
extern "C" const f32 lbl_80540028;
int fn_80233EDC(int);
int fn_802349EC(int);
int Player_IsBeingCarried(int);
int fn_8023E854(int);
int fn_80236AB4(int);
int IsPlayerCarrying(int);
int fn_8023ECF0(int);
int GetPlayerRoom(int);
JGeometry::TVec3<f32>* GetPlayerPosition(int);
void Player_AddDisplacement(int, JGeometry::TVec3<f32>*);
JGeometry::TBox2<f32> fn_801546F4(const void*);
void HitPlayerGroup(int, int, void*, int);
int fn_8023B6CC(int);
int fn_8023B630(int);
int fn_8023A3DC(int);
int fn_8023A5B8(int);
void fn_802379E4(int, void*);
int fn_80270C88(Player*);
int fn_8025F55C(Player*);
int fn_80273E7C(Player*, void*, int, void*, int);
int fn_80273518(Player*, void*, int, void*);
int fn_802573E0(Player*, void*, int, void*);
int Player_CheckGallopHit(Player*, void*, int, void*);
int fn_80256F44(Player*, void*, int, void*);
int fn_80272224(Player*, JGeometry::TBox2<f32>*, int, int, int, int);
JGeometry::TBox2<f32>& fn_80233BA0(JGeometry::TBox2<f32>& destination, const JGeometry::TBox2<f32>& source);
JGeometry::TVec3<f32> fn_80233BC4(JGeometry::TVec3<f32>& left, const JGeometry::TVec3<f32>& right);
f32 fn_80233C08(JGeometry::TVec3<f32>& value);
bool fn_80233C9C(const JGeometry::TBox2<f32>& left, const JGeometry::TBox2<f32>& right);

// Hits target with half of source's attack power, coming from the given position.
static inline void hitWithHalfPower(int target, int source, void* from)
{
    HitPlayerGroup(target, fn_8023B6CC(source) / 2, from, 1);
}

#pragma push
#pragma opt_common_subs off
#pragma opt_loop_invariants off
#pragma opt_propagation off
void Players_CheckPlayerCollisions(void)
{
    u8 clear = 0;
    if (gPlayerMgr->players[0] != NULL) *((u8*)gPlayerMgr->players[0] + 0xafc) = clear;
    if (gPlayerMgr->players[1] != NULL) *((u8*)gPlayerMgr->players[1] + 0xafc) = clear;
    if (gPlayerMgr->players[2] != NULL) *((u8*)gPlayerMgr->players[2] + 0xafc) = clear;
    if (gPlayerMgr->players[3] != NULL) *((u8*)gPlayerMgr->players[3] + 0xafc) = clear;

    {
    int slot, i;
    for (i = 0, slot = 0; i < 3; i++, slot += 4) {
        int offset = slot + 4;
        Player* p = *(Player**)((u8*)gPlayerMgr + offset);
        Player* a = p;
        if (p == NULL || !isPlayerEnabledP(i, p)) continue;
        if (PF(a, 0x1240, s32) == 3) continue;
        if ((u8)fn_80233EDC(i)) continue;
        if ((u8)fn_8022D75C(i)) continue;
        if ((u8)fn_802349EC(i)) continue;
        if ((u8)Player_IsBeingCarried(i)) continue;
        if ((u8)fn_8023E854(i)) continue;
        if (GetPlayerPosition(i)->z >= lbl_80540010) continue;
        if ((u8)fn_80236AB4(i)) continue;
        int room = GetPlayerRoom(i);
        if (((RoomFlags8022*)GetAreaManager())->flag(room) && (u8)IsPlayerLinked(i)) continue;
        if (!(u8)fn_8023188C(i)) continue;
        if (PF(a, 0xd58, s32) > 0) continue;
        if (PF(a, 0xd08, s32) >= 0) continue;
        JGeometry::TBox2<f32> boxA;
        ((void (*)(JGeometry::TBox2<f32>*, const void*))fn_801546F4)(&boxA, PB(a)->m4c0);
        room = GetPlayerRoom(i);
        u8* mgr = (u8*)GetAreaManager();
        f32* off = room < 8 ? (f32*)(mgr + 0xcc) : (f32*)(mgr + 0xdc);
        JGeometry::TVec2<f32> o;
        o.x = -off[0];
        o.y = -off[1];
        boxA.addPos(o);

        for (int j = i + 1; j < 4; j++) {
            Player* q = gPlayerMgr->players[j];
            Player* b = q;
            if (q == NULL || !isPlayerEnabledP(j, q)) continue;
            if (PF(b, 0x1240, s32) == 3) continue;
            if (GetPlayerFormation(j) != 4 && (u8)isSamePlayerGroup(i, j)) continue;
            if ((u8)IsPlayerCarrying(i) && (u8)isSamePlayerGroup(fn_8023ECF0(i), j) && GetPlayerFormation(j) != 4) continue;
            if ((u8)IsPlayerCarrying(j) && (u8)isSamePlayerGroup(fn_8023ECF0(j), i) && GetPlayerFormation(i) != 4) continue;
            if ((u8)fn_80233EDC(j)) continue;
            if ((u8)fn_8022D75C(j)) continue;
            if ((u8)fn_802349EC(j)) continue;
            if ((u8)Player_IsBeingCarried(j)) continue;
            if ((u8)fn_8023E854(j)) continue;
            if (GetPlayerPosition(j)->z >= lbl_80540010) continue;
            if ((u8)fn_80236AB4(j)) continue;
            room = GetPlayerRoom(j);
            if (((RoomFlags8022*)GetAreaManager())->flag(room) && (u8)IsPlayerLinked(j)) continue;
            if (!(u8)fn_8023188C(j)) continue;
            if (PF(b, 0xd58, s32) > 0) continue;
            if (PF(b, 0xd08, s32) >= 0) continue;
            JGeometry::TBox2<f32> boxB;
            ((void (*)(JGeometry::TBox2<f32>*, const void*))fn_801546F4)(&boxB, PB(b)->m4c0);
            room = GetPlayerRoom(j);
            mgr = (u8*)GetAreaManager();
            off = room < 8 ? (f32*)(mgr + 0xcc) : (f32*)(mgr + 0xdc);
            o.x = -off[0];
            o.y = -off[1];
            boxB.addPos(o);

            for (int k = 0;; k++) {
                if (GetPlayerRoom(i) != GetPlayerRoom(j)) break;
                if (!fn_80233C9C(boxA, boxB)) break;
                if (PF(a, 0xd70, s32) == j) break;
                if (PF(b, 0xd70, s32) == i) break;
                if (GetPlayerFormation(i) != 4) {
                    if ((u8)IsPlayerLinked(j) && PF(a, 0xd70, s32) == GetPlayerLinkTargetIndex(j)) break;
                    if ((u8)IsPlayerLinked(i) && PF(b, 0xd70, s32) == GetPlayerLinkTargetIndex(i)) break;
                }
                JGeometry::TVec3<f32> push;
                f32 yy, xx, dy, by, ay, dx, bx, ax, afx, bfx, bfy, afy;
                afx = boxA.f.x;
                bfx = boxB.f.x;
                afy = boxA.f.y;
                bfy = boxB.f.y;
                ax = afx + lbl_80540014 * (boxA.i.x - afx);
                bx = bfx + lbl_80540014 * (boxB.i.x - bfx);
                ay = afy + lbl_80540014 * (boxA.i.y - afy);
                by = bfy + lbl_80540014 * (boxB.i.y - bfy);
                dx = ax - bx;
                dy = ay - by;
                push.x = dx;
                push.y = dy;
                push.z = lbl_80540008;
                xx = dx * dx;
                yy = dy * dy;
                if (!(xx + yy >= lbl_80540018) && PF(a, 0xd54, s32) <= 0 && PF(b, 0xd54, s32) <= 0) break;
                if (PF(a, 0xd54, s32) > 0) PF(a, 0xd54, s32)--;
                if (PF(b, 0xd54, s32) > 0) PF(b, 0xd54, s32)--;
                fn_80233C08(push);
                if (isZero8022(push)) {
                    push.set(lbl_8054001C, lbl_80540008, lbl_80540008);
                } else if (push.x < lbl_80540020 && push.x > lbl_80540024) {
                    push.x = lbl_80540020;
                } else if (push.y < lbl_80540020 && push.y > lbl_80540024) {
                    push.y = lbl_80540020;
                }
                if ((u8)fn_8022CCAC(i)) {
                    ((void (*)(int, JGeometry::TVec3<f32>))Player_AddDisplacement)(j, negated8022(push));
                    o.x = -push.x;
                    o.y = -push.y;
                    boxB.addPos(o);
                    PF(b, 0xafc, u8) = 1;
                } else if ((u8)fn_8022CCAC(j)) {
                    Player_AddDisplacement(i, &push);
                    boxA.addPos(*(JGeometry::TVec2<f32>*)&push);
                    PF(a, 0xafc, u8) = 1;
                } else if (!((u8*)gGameContext)[0x7e] && GetPlayerFormation(i) == 4) {
                    if (i != fn_80234004(i)) {
                        Player_AddDisplacement(i, &push);
                        boxA.addPos(*(JGeometry::TVec2<f32>*)&push);
                        PF(a, 0xafc, u8) = 1;
                    }
                    if (j != fn_80234004(j)) {
                        ((void (*)(int, JGeometry::TVec3<f32>))Player_AddDisplacement)(j, negated8022(push));
                        o.x = -push.x;
                        o.y = -push.y;
                        boxB.addPos(o);
                        PF(b, 0xafc, u8) = 1;
                    }
                } else {
                    if (!(u8)Player_IsPushing(a)) {
                        Player_AddDisplacement(i, &push);
                        boxA.addPos(*(JGeometry::TVec2<f32>*)&push);
                        PF(a, 0xafc, u8) = 1;
                    }
                    if (!(u8)Player_IsPushing(b)) {
                        ((void (*)(int, JGeometry::TVec3<f32>))Player_AddDisplacement)(j, negated8022(push));
                        o.x = -push.x;
                        o.y = -push.y;
                        boxB.addPos(o);
                        PF(b, 0xafc, u8) = 1;
                    }
                }
                if (k >= 3) break;
            }
        }
    }

    }

    int slot, i;
    for (i = 0, slot = 0; i < 4; i++, slot += 4) {
        int offset = slot + 4;
        Player* p = *(Player**)((u8*)gPlayerMgr + offset);
        Player* a = p;
        if (p == NULL || !isPlayerEnabledP(i, p)) continue;
        if (PF(a, 0xbd4, u8)) continue;
        int otherSlot, j;
        for (j = 0, otherSlot = 0; j < 4; j++, otherSlot += 4) {
            if (i == j) continue;
            if ((u8)isSamePlayerGroup(i, j)) continue;
            int otherOffset = otherSlot + 4;
            Player* q = *(Player**)((u8*)gPlayerMgr + otherOffset);
            Player* b = q;
            if (q == NULL || !isPlayerEnabledP(j, q)) continue;
            if ((u8)Player_GetField_0x454(b)) continue;
            if ((u8)fn_80270C88(b)) continue;
            if (PF(b, 0xbd4, u8)) continue;
            f32 z = GetPlayerPosition(j)->z;
            if ((f32)__fabs(GetPlayerPosition(i)->z - z) >= lbl_80540010) continue;
            if (GetPlayerRoom(i) == GetPlayerRoom(j) && PB(a)->m458 == 1 && PB(b)->m458 == 1 &&
                (fn_80233C9C(PB(a)->m4a0, PB(b)->m4a0) || fn_80233C9C(PB(a)->m4a0, PB(b)->m4b0) ||
                 fn_80233C9C(PB(a)->m4b0, PB(b)->m4a0))) {
                HitPlayerGroup(i, 0, PB(b)->m8, 0x10);
                PlayPlayerSound(a, 0x20002);
                HitPlayerGroup(j, 0, PB(a)->m8, 0x10);
                PlayPlayerSound(b, 0x20002);
                *(PlainVec8022*)&PB(a)->m35c = ((PlainVec8022 (*)(JGeometry::TVec3<f32>&, const JGeometry::TVec3<f32>&))fn_80233BC4)(*GetPlayerPosition(i), *GetPlayerPosition(j));
                fn_80233C08(PB(a)->m35c);
                PB(a)->m35c.scale(lbl_80540028);
                *(PlainVec8022*)&PB(b)->m35c = ((PlainVec8022 (*)(JGeometry::TVec3<f32>&, const JGeometry::TVec3<f32>&))fn_80233BC4)(*GetPlayerPosition(j), *GetPlayerPosition(i));
                fn_80233C08(PB(b)->m35c);
                PB(b)->m35c.scale(lbl_80540028);
                continue;
            }
            JGeometry::TVec2<f32> hit;
            if ((u8)fn_80273E7C(a, PB(b)->m4c0, PB(b)->m3b4, &hit, 1)) {
                JGeometry::TBox2<f32> box;
                fn_80233BA0(box, PB(b)->m5ec);
                if ((u8)fn_80272224(b, &box, PB(a)->m3b4, PB(a)->m458 == 1 ? PB(a)->m3f0 : PB(a)->m3dc, 1, 1)) {
                    *(PlainVec8022*)&PB(a)->m35c = ((PlainVec8022 (*)(JGeometry::TVec3<f32>&, const JGeometry::TVec3<f32>&))fn_80233BC4)(*GetPlayerPosition(i), *GetPlayerPosition(j));
                    fn_80233C08(PB(a)->m35c);
                    PB(a)->m35c.scale(lbl_80540028);
                    *(PlainVec8022*)&PB(b)->m35c = ((PlainVec8022 (*)(JGeometry::TVec3<f32>&, const JGeometry::TVec3<f32>&))fn_80233BC4)(*GetPlayerPosition(j), *GetPlayerPosition(i));
                    fn_80233C08(PB(b)->m35c);
                    PB(b)->m35c.scale(lbl_80540028);
                } else if (((u8*)gGameContext)[0x7f]) {
                    HitPlayerGroup(j, 0, GetPlayerPosition(i), 1);
                } else if (fn_8023B6CC(i) == 1) {
                    HitPlayerGroup(j, 1, GetPlayerPosition(i), 1);
                } else {
                    hitWithHalfPower(j, i, GetPlayerPosition(i));
                }
                continue;
            }
            if (!((u8)fn_8025F590(a) && (u8)isSamePlayerGroup(fn_8025F55C(a), PF(b, 4, s32))) &&
                (u8)fn_80273518(a, PB(b)->m4c0, PB(b)->m3b4, &hit)) {
                JGeometry::TBox2<f32> box;
                fn_80233BA0(box, PB(b)->m5ec);
                if ((u8)fn_80272224(b, &box, PB(a)->m3b4, PB(a)->m3dc, 1, 0)) {
                    PlayPlayerSound(b, 0x20003);
                    fn_802379E4(i, &hit);
                } else {
                    HitPlayerGroup(j, 0, GetPlayerPosition(i), 0xb);
                }
                continue;
            }
            if (PF(a, 0xb68, u8) == 1 && (u8)fn_802573E0(a, PB(b)->m4c0, PB(b)->m3b4, &hit)) {
                if (((u8*)gGameContext)[0x7f]) {
                    HitPlayerGroup(j, 0, &hit, 1);
                } else {
                    HitPlayerGroup(j, fn_8023B630(i) / 2, &hit, 1);
                }
                continue;
            }
            if (!playerMgrByte(0x71) && !(u8)fn_8023A3DC(j) && (u8)Player_CheckGallopHit(a, PB(b)->m4c0, PB(b)->m3b4, &hit)) {
                if (((u8*)gGameContext)[0x7f]) {
                    HitPlayerGroup(j, 0, GetPlayerPosition(i), 0x1b);
                } else {
                    HitPlayerGroup(j, 2, GetPlayerPosition(i), 0x1b);
                }
                continue;
            }
            if (!playerMgrByte(0x71) && !(u8)fn_8023A3DC(j) && (u8)fn_80256F44(a, PB(b)->m4c0, PB(b)->m3b4, &hit)) {
                if (((u8*)gGameContext)[0x7f]) {
                    if ((u8)fn_8023A5B8(i)) HitPlayerGroup(j, 0, GetPlayerPosition(i), 0x15);
                    else HitPlayerGroup(j, 0, GetPlayerPosition(i), 0x14);
                } else {
                    if ((u8)fn_8023A5B8(i)) HitPlayerGroup(j, 4, GetPlayerPosition(i), 0x15);
                    else HitPlayerGroup(j, 2, GetPlayerPosition(i), 0x14);
                }
            }
        }
    }
}
#pragma pop
JGeometry::TBox2<f32>& fn_80233BA0(JGeometry::TBox2<f32>& destination, const JGeometry::TBox2<f32>& source)
{
    destination.i.x = source.i.x;
    destination.i.y = source.i.y;
    destination.f.x = source.f.x;
    destination.f.y = source.f.y;
    return destination;
}

static inline void subtractVecZFirst(register const Vec* left, register const Vec* right, register Vec* dst)
{
#ifdef __MWERKS__
    // Reuse the left Z register for the XY result to keep Z subtraction first.
    register f32 lxy, rxy, tmp, rz, dz;
    // clang-format off
    __asm {
        psq_l  tmp, 8(left), 1, 0
        psq_l  rz, 8(right), 1, 0
        ps_sub dz, tmp, rz
        psq_st dz, 8(dst), 1, 0

        psq_l  lxy, 0(left), 0, 0
        psq_l  rxy, 0(right), 0, 0
        ps_sub tmp, lxy, rxy
        psq_st tmp, 0(dst), 0, 0
    }
    // clang-format on
#else
    dst->x = left->x - right->x;
    dst->y = left->y - right->y;
    dst->z = left->z - right->z;
#endif
}

static inline void subtractInPlace(JGeometry::TVec3<f32>& left, const JGeometry::TVec3<f32>& right)
{
    subtractVecZFirst(&left, &right, &left);
}

#pragma push
#pragma peephole off
JGeometry::TVec3<f32> fn_80233BC4(JGeometry::TVec3<f32>& left, const JGeometry::TVec3<f32>& right)
{
    JGeometry::TVec3<f32> difference(left);
    subtractInPlace(difference, right);
    return difference;
}
#pragma pop
f32 fn_80233C08(JGeometry::TVec3<f32>& value)
{
    f32 squared = value.squared();
    if (squared <= lbl_8054000C * FLT_EPSILON) return lbl_80540008;
    f32 inverse = JGeometry::TUtilf::inv_sqrt(squared);
    value.scale(inverse);
    return inverse * squared;
}

bool fn_80233C9C(const JGeometry::TBox2<f32>& left, const JGeometry::TBox2<f32>& right)
{
    JGeometry::TBox2<f32> intersection(left);
    intersection.i.setMax(right.i);
    intersection.f.setMin(right.f);
    return intersection.f.x >= intersection.i.x && intersection.f.y >= intersection.i.y;
}

u8 fn_80233D20(int index)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return *((u8*)gPlayerMgr->players[index] + 0x43f);
    return 0;
}

int fn_80233DA4(int index)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return fn_80241230(gPlayerMgr->players[index]);
    return 0;
}

int fn_80233E40(int index)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return fn_802412A4(gPlayerMgr->players[index]);
    return 0;
}

int fn_80233EDC(int index)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return fn_80240B84(gPlayerMgr->players[index]);
    return 0;
}

void fn_80233F78(int index)
{
    if (gPlayerMgr == NULL) return;
    if (isPlayerEnabled(index)) IncrementField_0x1224(gPlayerMgr->players[index]);
}

int fn_80234004(int index)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return fn_80240888(gPlayerMgr->players[index]);
    return 0;
}

int fn_802340A0(int index)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return GetPtrField_0x4(gPlayerMgr->players[index]);
    return index;
}

int fn_80234134(int index)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return GetField_0xcfe(gPlayerMgr->players[index]);
    return 0;
}

u8 fn_802341D0(int idx)
{
    if (gPlayerMgr == NULL) return 0;
    if (!isPlayerEnabled(idx)) return 0;
    if (!(*((u8*)gGameContext + 0x82) & (u8)(1 << idx))) return 0;
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i) && idx != i && isSamePlayerGroup(idx, i)) {
            if (!fn_802408C0(gPlayerMgr->players[i])) return 0;
        }
    }
    return 1;
}

// Follows player links and checks whether the final player's group is ready.
int fn_8023434C(int playerIndex) {
    if (gPlayerMgr == NULL) {
        return 0;
    }
    if (!isPlayerEnabled(playerIndex)) {
        return 0;
    }
    if ((u8)pIsLinked(playerIndex)) {
        playerIndex = pLinkTarget(playerIndex);
        if (gPlayerMgr == NULL) {
            return 0;
        }
        if (!isPlayerEnabled(playerIndex)) {
            return 0;
        }
        if ((u8)isLinked2(playerIndex)) {
            playerIndex = linkTarget2(playerIndex);
            if (gPlayerMgr == NULL) {
                return 0;
            }
            if (!isEnabled2(playerIndex)) {
                return 0;
            }
            if ((u8)isLinked3(playerIndex)) {
                playerIndex = linkTarget3(playerIndex);
                if (gPlayerMgr == NULL) {
                    return 0;
                }
                if (!Player_IsEnabled(playerIndex)) {
                    return 0;
                }
                if ((u8)IsPlayerLinked(playerIndex)) {
                    return fn_8023434C(GetPlayerLinkTargetIndex(playerIndex));
                }
                return fn_80241964(gPlayerMgr->players[playerIndex]);
            }
            return fn_80241964(gPlayerMgr->players[playerIndex]);
        }
        return fn_80241964(gPlayerMgr->players[playerIndex]);
    }
    return fn_80241964(gPlayerMgr->players[playerIndex]);
}

void fn_80234810()
{
    if (gPlayerMgr == NULL) return;
    for (int index = 0; index < 4; index++) {
        if (isPlayerEnabled(index)) fn_80248DAC(gPlayerMgr->players[index]);
    }
}

void fn_802348C4(int index, int a0, const JGeometry::TVec3<f32>& a1)
{
    if (gPlayerMgr == NULL) return;
    if (isPlayerEnabled(index)) fn_802408C8(gPlayerMgr->players[index], a0, a1);
}

int fn_80234950(int index)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return fn_80240AD4(gPlayerMgr->players[index]);
    return 0;
}

int fn_802349EC(int index)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return fn_80240AF0(gPlayerMgr->players[index]);
    return 0;
}

int fn_80234A88(int index)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return fn_80240AF8(gPlayerMgr->players[index]);
    return 0;
}

#if !defined(VERSION_G4SJ01)
int fn_80234B24(int index)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return fn_80240B00(gPlayerMgr->players[index]);
    return 0;
}
#endif

int fn_80234BC0(int index)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return fn_80240B20(gPlayerMgr->players[index]);
    return 0;
}

int fn_80234C5C(int index)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return fn_80240B5C(gPlayerMgr->players[index]);
    return 0;
}

int fn_80234CF8(int index)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return fn_80240B70(gPlayerMgr->players[index]);
    return 0;
}

int fn_80234D94(int index)
{
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(index)) return fn_80240D50(gPlayerMgr->players[index]);
    return 0;
}
}