// TU 0x80234e30-0x8023fbf0: player-manager wrappers (player index -> player object).
#include "Game/RegionalOffsets.h"
#include "types.h"
#include "Game/GameContext.h"
#include "JSystem/JGeometry/Vec.h"

struct Player {
    Player(int idx);
    virtual ~Player();
    u8 pad4[0x13BC - 4];
};
struct PlayerMgr {
    PlayerMgr();
    virtual ~PlayerMgr();
    Player* players[4];
    JGeometry::TVec3<f32> pos[4];
    int a44[4];
    int a54[4];
    u8 a64[4];
    int a68;
    u8 a6c[8];
};

extern "C" PlayerMgr* gPlayerMgr;
extern "C" const f32 lbl_80540008;
extern "C" char* GetAreaManager();
extern "C" u8 Player_IsEnabled(int idx);
extern "C" u8 Player_GetCapabilityFlag(Player* p);
extern "C" int fn_80247B9C(Player*);
extern "C" int fn_80247BD4(Player*);
struct GameState;
extern "C" BOOL fn_8023F98C(GameState* g, int i);
extern "C" GameState* fn_8023F9B0();
extern "C" u8 fn_8018A614(int idx);
extern "C" void fn_80270360(Player*, int);
extern "C" void FsaAudio_SetMusicEffect(void*, int);
extern "C" void* gSoundMgr;
// Retail addresses this off the TU .bss anchor in __sinit (as a static would), yet
// auto_fn_8022CFE8/auto_fn_802316C8 reference it cross-TU, so the unit cannot link while static.
// __sinit zeros this fallback for unavailable players before registering the nine JAS memory pools.
static JGeometry::TVec3<f32> gPlayerFallbackVector(lbl_80540008, lbl_80540008, lbl_80540008);

static inline u8 isPlayerEnabled(int idx) {
    if (gPlayerMgr == NULL) return 0;
    if (idx < 0) return 0;
    if (idx >= 4) return 0;
    if (gPlayerMgr->players[idx] == NULL) return 0;
    Player* p = gPlayerMgr->players[idx];
    return *(u8*)((char*)p + 0xcac);
}
static inline Player* getPlayer(int idx) {
    if (gPlayerMgr == NULL) return NULL;
    return gPlayerMgr->players[idx];
}
extern "C" {
u8 isSamePlayerGroup(int, int);
void Player_ApplyDamage(Player*, int);
void fn_80270DDC(Player*, int, int);
u8 fn_8024157C(Player*, int);
int Player_GetLinkedHandleOrInvalid(Player*);
void fn_80254660(Player*);
extern GameState* gGameContext;
}

extern "C" {
int fn_8024FF6C(Player*);
void fn_80252F80(Player*, const JGeometry::TVec3<f32>&, int, int, u8);
int Fairy_GetSubField_0x290(Player*);
int Fairy_GetSubField_0x294(Player*);
int Player_CheckField_0xc9c(Player*);
int Player_GetField_0xb9b(Player*);
int Player_HasAnyStatusFlagSet(Player*);
int fn_8023FC2C(Player*);
int Player_GetDrawAlpha(Player*);
int fn_8023FF50(Player*);
int fn_8023FF88(Player*);
int fn_8023FFC4(Player*);
int fn_8024018C(Player*);
int fn_80240354(Player*);
int fn_80240D64(Player*);
int fn_80240DAC(Player*);
int fn_80240ED4(Player*);
int fn_80240EF4(Player*);
int fn_80240F14(Player*);
int Player_IsInState39(Player*);
int fn_8024119C(Player*);
int fn_802411C4(Player*);
int fn_802411EC(Player*);
int fn_80241200(Player*);
int fn_80241258(Player*);
int fn_80241284(Player*);
int fn_802412CC(Player*);
int fn_80241380(Player*);
int fn_802413C8(Player*);
int fn_80241498(Player*);
int fn_802414DC(Player*);
int fn_80241544(Player*);
int Player_GetEquippedItemLevel(Player*);
int fn_802416C4(Player*);
int fn_80241794(Player*);
int fn_802417CC(Player*);
int fn_80241864(Player*);
int fn_8024189C(Player*);
int fn_802418E8(Player*);
int fn_80241920(Player*);
int fn_8024322C(Player*);
int fn_80247594(Player*, int);
int fn_8024EE0C(Player*);
int fn_8024EE14(Player*);
int fn_8024EE1C(Player*);
int fn_8024F5E4(Player*);
int fn_8024FF54(Player*);
int Player_GetPushedActorHandle(Player*);
int fn_802577E0(Player*);
int fn_8025F2CC(Player*);
int fn_8025F418(Player*);
int Player_HasCarryAttachment(Player*);
int fn_8025F500(Player*);
int fn_8025F534(Player*);
int fn_8025F55C(Player*);
int fn_8025F590(Player*);
int Player_GetCarriedType(Player*);
int Player_GetCarriedHandle(Player*);
int Player_IsCarrying(Player*);
int fn_8026FC20(Player*);
int fn_802702E4(Player*);
int fn_80270310(Player*);
int fn_80270350(Player*);
int fn_80270358(Player*);
int fn_80270A04(Player*);
int fn_80270A58(Player*);
int fn_80270A8C(Player*);
int fn_80270C88(Player*);
int fn_80271038(Player*, int);
int fn_80271068(Player*, int);
int fn_80271098(Player*, int);
int fn_80272184(Player*);
int fn_802721A8(Player*);
int fn_80272224(Player*, int, int, int, int, int);
int Player_CanBePickedUpInBox(Player*, int, int);
int fn_802729F0(Player*, int);
int fn_80272C20(Player*, int, int, int);
int Player_RegisterArea(Player*, int, int, int);
int Player_CanRequestState17InBox(Player*, int, int);
int fn_802730D8(Player*, int, int, int, f32);
u8 fn_80256C74(Player*, int, int);
u8 fn_80256DCC(Player*, int, int, int);
u8 fn_80256F44(Player*, int, int, int);
u8 Player_FindAttackBoxOverlap(Player*, int, int, int);
u8 fn_802574CC(Player*, int, int, int);
u8 fn_80272768(Player*, int, int, int);
u8 Player_IsVulnerableInBox(Player*, int, int);
u8 fn_80273518(Player*, int, int, int);
u8 fn_80273C30(Player*, int, int, int, int);
u8 fn_80273D44(Player*, int, int, int, int);
u8 Player_CheckGallopHit(Player*, int, int, int);
u8 fn_80274238(Player*, int, int, int, int);
void Fairy_SetField_0xd28(Player*, int);
void Fairy_SetSubField_0x298(Player*, int);
void Fairy_SetSubField_0x29c(Player*, int);
void fn_8024051C(Player*);
void fn_802412D4(Player*);
void fn_8024148C(Player*);
void fn_802414D0(Player*);
void fn_802416FC(Player*, int);
void fn_80241804(Player*, int);
void fn_80248DB8(Player*);
void fn_80248DCC(Player*);
void fn_8024E500(Player*);
void fn_8024E694(Player*, int, int);
void fn_8024ECCC(Player*, int);
void fn_8024ED4C(Player*, int);
void fn_80252BD0(Player*, int);
void fn_80252CF0(Player*, int);
void fn_80252F14(Player*, int);
void fn_8025F5CC(Player*);
void fn_802702EC(Player*);
void fn_80270318(Player*, int);
void fn_802708D0(Player*);
void fn_802708E8(Player*);
void fn_80270F00(Player*, int);

static inline int getFairy294(int idx) {
    if (gPlayerMgr == NULL) return 0;
    if (!isPlayerEnabled(idx)) return 0;
    return Fairy_GetSubField_0x294(gPlayerMgr->players[idx]);
}
static inline int getFairy290(int idx) {
    if (gPlayerMgr == NULL) return 0;
    if (!isPlayerEnabled(idx)) return 0;
    return Fairy_GetSubField_0x290(gPlayerMgr->players[idx]);
}

extern "C" u8 Player_GetField_0x454(Player*);
extern "C" u8 Player_GetField_0xce8(Player*);
extern "C" u8 Player_ShouldResolveLink(Player*);
extern "C" u8 Player_IsLinked(Player*);
extern "C" int Player_GetLinkTargetIndex(Player*);
extern "C" f32* fn_8024E018(Player*);
static inline u8 pGet454(int i) {
    if (gPlayerMgr == NULL) return 0;
    if (!isPlayerEnabled(i)) return 0;
    return Player_GetField_0x454(gPlayerMgr->players[i]);
}
static inline u8 pGetCE8(int i) {
    if (gPlayerMgr == NULL) return 0;
    if (!isPlayerEnabled(i)) return 0;
    return Player_GetField_0xce8(gPlayerMgr->players[i]);
}
static inline int pGetA04(int i) {
    if (gPlayerMgr == NULL) return 1;
    if (!isPlayerEnabled(i)) return 1;
    return fn_80270A04(gPlayerMgr->players[i]);
}
static inline u8 pGet670(int i) {
    if (gPlayerMgr == NULL) return 0;
    if (!isPlayerEnabled(i)) return 1;
    return Player_ShouldResolveLink(gPlayerMgr->players[i]);
}
static inline u8 pIsLinked(int i) {
    if (gPlayerMgr == NULL) return 0;
    if (!isPlayerEnabled(i)) return 0;
    return Player_IsLinked(gPlayerMgr->players[i]);
}
static inline int pLinkTarget(int i) {
    if (gPlayerMgr == NULL) return -1;
    if (!isPlayerEnabled(i)) return -1;
    return Player_GetLinkTargetIndex(gPlayerMgr->players[i]);
}
static inline int get3B4(int idx) {
    if (gPlayerMgr == NULL) return 0;
    if (!isPlayerEnabled(idx)) return 0;
    return *(int*)((char*)gPlayerMgr->players[idx] + 0x3b4);
}
static inline f32* getPosPtr(int idx) {
    if (gPlayerMgr == NULL) return (f32*)&gPlayerFallbackVector;
    if (!isPlayerEnabled(idx)) return (f32*)&gPlayerFallbackVector;
    return (f32*)((char*)gPlayerMgr->players[idx] + 0x8);
}
static inline JGeometry::TVec3<f32>* getOffsPtr(int idx) {
    if (gPlayerMgr == NULL) return &gPlayerFallbackVector;
    if (!isPlayerEnabled(idx)) return &gPlayerFallbackVector;
    return (JGeometry::TVec3<f32>*)fn_8024E018(gPlayerMgr->players[idx]);
}
static inline int getGroupId(int idx) {
    if (gPlayerMgr == NULL) return 0;
    if (!isPlayerEnabled(idx)) return 0;
    return fn_8024FF6C(gPlayerMgr->players[idx]);
}

extern "C" u8 IsPlayerLinked(int idx);
extern "C" int GetPlayerLinkTargetIndex(int idx);
static inline u8 isEnabled2(int i) {
    if (gPlayerMgr == NULL) return 0;
    if (i < 0) return 0;
    if (i >= 4) return 0;
    if (gPlayerMgr->players[i] == NULL) return 0;
    return Player_GetCapabilityFlag(gPlayerMgr->players[i]);
}
static inline u8 isLinked2(int i) {
    if (gPlayerMgr == NULL) return 0;
    if (!isEnabled2(i)) return 0;
    return Player_IsLinked(gPlayerMgr->players[i]);
}
static inline int linkTarget2(int i) {
    if (gPlayerMgr == NULL) return -1;
    if (!isEnabled2(i)) return -1;
    return Player_GetLinkTargetIndex(gPlayerMgr->players[i]);
}
static inline u8 isLinked3(int i) {
    if (gPlayerMgr == NULL) return 0;
    if (!Player_IsEnabled(i)) return 0;
    return Player_IsLinked(gPlayerMgr->players[i]);
}
static inline int linkTarget3(int i) {
    if (gPlayerMgr == NULL) return -1;
    if (!Player_IsEnabled(i)) return -1;
    return Player_GetLinkTargetIndex(gPlayerMgr->players[i]);
}

int fn_80234E30(int idx) {
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_80240D64(gPlayerMgr->players[idx]);
    return 0;
}

int fn_80234ECC(int idx) {
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_80240DAC(gPlayerMgr->players[idx]);
    return 0;
}

int fn_80234F68(int idx) {
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_80240ED4(gPlayerMgr->players[idx]);
    return 0;
}

int fn_80235004(int idx) {
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_80240EF4(gPlayerMgr->players[idx]);
    return 0;
}

int fn_802350A0(int idx) {
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_80240F14(gPlayerMgr->players[idx]);
    return 0;
}

int Player_IsInState39ByIndex(int idx) {
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(idx)) return Player_IsInState39(gPlayerMgr->players[idx]);
    return 0;
}

int fn_802351D8(int idx) {
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_8024119C(gPlayerMgr->players[idx]);
    return 0;
}

int fn_80235274(int idx) {
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_802411C4(gPlayerMgr->players[idx]);
    return 0;
}

int fn_80235310(int idx) {
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_80241258(gPlayerMgr->players[idx]);
    return 0;
}

int fn_802353AC(int idx) {
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_80241284(gPlayerMgr->players[idx]);
    return 0;
}

int fn_80235448(int idx) {
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_802412CC(gPlayerMgr->players[idx]);
    return 0;
}

int fn_802354E4(int idx) {
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_802411EC(gPlayerMgr->players[idx]);
    return 0;
}

int fn_80235580(int idx) {
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_80241200(gPlayerMgr->players[idx]);
    return 0;
}

int fn_8023561C(int idx) {
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_80241380(gPlayerMgr->players[idx]);
    return 0;
}

void fn_802356B8(int idx) {
    if (gPlayerMgr == NULL) return;
    if (isPlayerEnabled(idx)) fn_802412D4(gPlayerMgr->players[idx]);
}

int fn_80235744(int idx) {
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_802413C8(gPlayerMgr->players[idx]);
    return 0;
}

int fn_802357E0(int idx) {
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_802702E4(gPlayerMgr->players[idx]);
    return 0;
}

int fn_8023587C(int idx) {
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_80270310(gPlayerMgr->players[idx]);
    return 0;
}

void fn_80235918(int idx) {
    if (gPlayerMgr == NULL) return;
    if (isPlayerEnabled(idx)) fn_802702EC(gPlayerMgr->players[idx]);
}

void fn_802359A4(int idx, int a1) {
    if (gPlayerMgr == NULL) return;
    if (isPlayerEnabled(idx)) fn_80270318(gPlayerMgr->players[idx], a1);
}

int fn_80235A30(int idx) {
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_80270350(gPlayerMgr->players[idx]);
    return 0;
}

int fn_80235ACC(int idx) {
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_80270358(gPlayerMgr->players[idx]);
    return 0;
}

// Self-recursive link-chain walker, inlined three levels deep by MWCC (see fn_8023BEA8).
// Inline twin of fn_8023F98C.
static inline BOOL activeBit(GameState* g, int i) {
    return (*(u8*)((char*)g + 0x82) & (u8)(1 << i)) != 0;
}
// Credits the enemy defeat to the first active player in the link chain.
void fn_80235B68(int playerIndex, int enemyHandle) {
    if (gPlayerMgr == NULL) return;
    if (!isPlayerEnabled(playerIndex)) return;
    if (((GameContext*)gGameContext)->activePlayerMask & (u8)(1 << playerIndex)) {
        fn_80270360(gPlayerMgr->players[playerIndex], enemyHandle);
    } else if (pIsLinked(playerIndex)) {
        playerIndex = pLinkTarget(playerIndex);
        if (gPlayerMgr == NULL) return;
        if (!isPlayerEnabled(playerIndex)) return;
        if (activeBit(fn_8023F9B0(), playerIndex)) {
            fn_80270360(gPlayerMgr->players[playerIndex], enemyHandle);
        } else if (isLinked2(playerIndex)) {
            playerIndex = linkTarget3(playerIndex);
            if (gPlayerMgr == NULL) return;
            if (!isEnabled2(playerIndex)) return;
            if ((u8)fn_8023F98C(fn_8023F9B0(), playerIndex)) {
                fn_80270360(gPlayerMgr->players[playerIndex], enemyHandle);
            } else if (isLinked3(playerIndex)) {
                playerIndex = GetPlayerLinkTargetIndex(playerIndex);
                if (gPlayerMgr == NULL) return;
                if (!Player_IsEnabled(playerIndex)) return;
                if (fn_8018A614(playerIndex)) {
                    fn_80270360(gPlayerMgr->players[playerIndex], enemyHandle);
                } else if (IsPlayerLinked(playerIndex)) {
                    fn_80235B68(GetPlayerLinkTargetIndex(playerIndex), enemyHandle);
                }
            }
        }
    }
}

void fn_80235FE8(int idx) {
    if (gPlayerMgr == NULL) return;
    if (isPlayerEnabled(idx)) fn_8024E500(gPlayerMgr->players[idx]);
}

void fn_80236074(int idx, int a1, int a2) {
    if (gPlayerMgr == NULL) return;
    if (isPlayerEnabled(idx)) fn_8024E694(gPlayerMgr->players[idx], a1, a2);
}

int fn_80236100(int idx) {
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_802418E8(gPlayerMgr->players[idx]);
    return 0;
}

void fn_8023619C(int idx, int a1) {
    if (gPlayerMgr == NULL) return;
    if (isPlayerEnabled(idx)) fn_8024ECCC(gPlayerMgr->players[idx], a1);
}

int Players_GetForceGems(int idx) {
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_80241920(gPlayerMgr->players[idx]);
    return 0;
}

void fn_802362C4(int idx, int a1) {
    if (gPlayerMgr == NULL) return;
    if (isPlayerEnabled(idx)) fn_8024ED4C(gPlayerMgr->players[idx], a1);
}

void fn_80236350(int idx) {
    if (gPlayerMgr == NULL) return;
    if (isPlayerEnabled(idx)) fn_802708D0(gPlayerMgr->players[idx]);
}

void fn_802363DC(int idx) {
    if (gPlayerMgr == NULL) return;
    if (isPlayerEnabled(idx)) fn_802708E8(gPlayerMgr->players[idx]);
}

void fn_80236468(int idx, int a1) {
    if (gPlayerMgr == NULL) return;
    if (!isPlayerEnabled(idx)) return;
    for (int i = 0; i < 4; i++) {
        if (idx == i || isSamePlayerGroup(idx, i)) Player_ApplyDamage(gPlayerMgr->players[i], a1);
    }
}

void fn_80236554(int idx, int a1, int a2) {
    if (gPlayerMgr == NULL) return;
    if (!isPlayerEnabled(idx)) return;
    for (int i = 0; i < 4; i++) {
        if (idx == i || isSamePlayerGroup(idx, i)) fn_80270DDC(gPlayerMgr->players[i], a1, a2);
    }
}

int fn_80236630(int idx) {
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_8023FFC4(gPlayerMgr->players[idx]);
    return 0;
}

int fn_802366CC(int idx) {
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_8024018C(gPlayerMgr->players[idx]);
    return 0;
}

int fn_80236768(int idx) {
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_80240354(gPlayerMgr->players[idx]);
    return 0;
}

void fn_80236804(int idx, int a1) {
    if (gPlayerMgr == NULL) return;
    if (isPlayerEnabled(idx)) fn_80270F00(gPlayerMgr->players[idx], a1);
}

u8 fn_80236890() {
    if (gPlayerMgr == NULL) return 1;
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i) && (*(u8*)((char*)gGameContext + 0x82) & (u8)(1 << i))) {
            if (!(u8)fn_80270A04(gPlayerMgr->players[i])) return 0;
        }
    }
    return 1;
}

int fn_8023697C(int idx) {
    if (gPlayerMgr == NULL) return -1;
    if (isPlayerEnabled(idx)) return fn_8024322C(gPlayerMgr->players[idx]);
    return -1;
}

int fn_80236A18(int idx) {
    if (gPlayerMgr == NULL) return 1;
    if (isPlayerEnabled(idx)) return fn_80270A04(gPlayerMgr->players[idx]);
    return 1;
}

int fn_80236AB4(int idx) {
    if (gPlayerMgr == NULL) return 1;
    if (isPlayerEnabled(idx)) return fn_80270A58(gPlayerMgr->players[idx]);
    return 1;
}

int fn_80236B50(int idx) {
    if (gPlayerMgr == NULL) return 1;
    if (isPlayerEnabled(idx)) return fn_80270A8C(gPlayerMgr->players[idx]);
    return 1;
}

int fn_80236BEC(int idx) {
    if (gPlayerMgr == NULL) return 1;
    if (isPlayerEnabled(idx)) return fn_80270C88(gPlayerMgr->players[idx]);
    return 1;
}

void fn_80236C88(int idx) {
    if (gPlayerMgr == NULL) return;
    if (isPlayerEnabled(idx)) fn_8024148C(gPlayerMgr->players[idx]);
}

int fn_80236D14(int idx) {
    if (gPlayerMgr == NULL) return 1;
    if (isPlayerEnabled(idx)) return fn_80241498(gPlayerMgr->players[idx]);
    return 1;
}

void fn_80236DB0(int idx) {
    if (gPlayerMgr == NULL) return;
    if (isPlayerEnabled(idx)) fn_802414D0(gPlayerMgr->players[idx]);
}

int fn_80236E3C(int idx) {
    if (gPlayerMgr == NULL) return 1;
    if (isPlayerEnabled(idx)) return fn_802414DC(gPlayerMgr->players[idx]);
    return 1;
}

u8 fn_80241514(Player*, int);
u8 fn_80236ED8(int idx, int a1) {
    if (gPlayerMgr == NULL) return 0;
    if (!isPlayerEnabled(idx)) return 0;
    if (*(u8*)((char*)gGameContext + 0x7f)) {
        for (int i = 0; i < 4; i++) {
            if (isPlayerEnabled(i) && isSamePlayerGroup(idx, i)) {
                if (!fn_80241514(gPlayerMgr->players[i], a1)) return 0;
            }
        }
        return 1;
    }
    return fn_80241514(gPlayerMgr->players[idx], a1);
}

int fn_80237060(int idx) {
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_80241544(gPlayerMgr->players[idx]);
    return 0;
}

u8 fn_802370FC(int idx, int a1) {
    if (gPlayerMgr == NULL) return 0;
    if (!isPlayerEnabled(idx)) return 0;
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i) && isSamePlayerGroup(idx, i)) {
            if (!fn_8024157C(gPlayerMgr->players[i], a1)) return 0;
        }
    }
    return 1;
}

int fn_8023725C(int idx) {
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(idx)) return Player_GetEquippedItemLevel(gPlayerMgr->players[idx]);
    return 0;
}

u8 Player_SetEquippedItem(Player*, int, int);
u8 fn_802372F8(int idx, int a1, int a2) {
    if (gPlayerMgr == NULL) return 0;
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i) && isSamePlayerGroup(idx, i)) {
            if (!Player_SetEquippedItem(gPlayerMgr->players[i], a1, a2)) return 0;
        }
    }
    return 1;
}

int fn_802373EC(int idx) {
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_802416C4(gPlayerMgr->players[idx]);
    return 0;
}

int fn_80237488(int idx, int a1) {
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_80247594(gPlayerMgr->players[idx], a1);
    return 0;
}

void fn_80237524(int idx, int a1) {
    if (gPlayerMgr == NULL) return;
    if (isPlayerEnabled(idx)) fn_802416FC(gPlayerMgr->players[idx], a1);
}

int fn_802375B0(int idx) {
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_80241794(gPlayerMgr->players[idx]);
    return 0;
}

void fn_8023764C(int idx, int a1) {
    if (gPlayerMgr == NULL) return;
    if (isPlayerEnabled(idx)) fn_80241804(gPlayerMgr->players[idx], a1);
}

int fn_802376D8(int idx) {
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_80241864(gPlayerMgr->players[idx]);
    return 0;
}

int fn_80237774(int idx) {
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_8024189C(gPlayerMgr->players[idx]);
    return 0;
}

int fn_80237810(int idx) {
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_802417CC(gPlayerMgr->players[idx]);
    return 0;
}

int fn_802378AC(int idx, int a1) {
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_80271038(gPlayerMgr->players[idx], a1);
    return 0;
}

int fn_80237948(int idx, int a1) {
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_80271068(gPlayerMgr->players[idx], a1);
    return 0;
}

int Player_HitGroupFromPosition(int idx, int a1) {
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_80271098(gPlayerMgr->players[idx], a1);
    return 0;
}

extern "C" int Player_GetFormation(Player*);
extern "C" u8 fn_80240AD4(Player*);
extern "C" u8 fn_80240AF0(Player*);
extern "C" u8 GetBusyLocked(Player*);
extern "C" u8 Player_CanRequestState(Player*, int);
extern "C" void fn_80248B9C(Player*);
extern "C" u8 gGameSharedState[];
static inline int p86A0(int i) {
    if (gPlayerMgr == NULL) return 0;
    if (!isPlayerEnabled(i)) return 0;
    return Player_GetFormation(gPlayerMgr->players[i]);
}
static inline u8 p0AD4(int i) {
    if (gPlayerMgr == NULL) return 0;
    if (!isPlayerEnabled(i)) return 0;
    return fn_80240AD4(gPlayerMgr->players[i]);
}
static inline int pF448(int i) {
    if (gPlayerMgr == NULL) return 0;
    if (!isPlayerEnabled(i)) return 0;
    return Player_HasCarryAttachment(gPlayerMgr->players[i]);
}
static inline u8 p0AF0(int i) {
    if (gPlayerMgr == NULL) return 0;
    if (!isPlayerEnabled(i)) return 0;
    return fn_80240AF0(gPlayerMgr->players[i]);
}
static inline u8 pBusy(int i) {
    if (gPlayerMgr == NULL) return 0;
    if (!isPlayerEnabled(i)) return 0;
    return GetBusyLocked(gPlayerMgr->players[i]);
}
u8 fn_80237A80(int idx) {
    if (gPlayerMgr == NULL) return 0;
    if (p86A0(idx) == 4 && pGet670(idx)) return 0;
    for (int i = 0; i < 4; i++) {
        if (!pIsLinked(i) && p0AD4(i)) return 0;
    }
    if ((u8)pF448(idx)) return 0;
    if (*(u8*)((char*)gGameContext + 0x7f) && *(int*)(gGameSharedState + SHARED_STAGE) == 0 && *(int*)(gGameSharedState + SHARED_STAGE_PART) == 0) {
        for (int i = 0; i < 4; i++) {
            if (isPlayerEnabled(i) && !p0AF0(i)) {
                if (pBusy(i)) return 0;
                if (!Player_CanRequestState(gPlayerMgr->players[i], 0x38)) return 0;
            }
        }
        for (int j = 0; j < 4; j++) fn_80248B9C(gPlayerMgr->players[j]);
    } else {
        for (int i = 0; i < 4; i++) {
            if (isPlayerEnabled(i) && !p0AF0(i) && isSamePlayerGroup(idx, i)) {
                if (!Player_CanRequestState(gPlayerMgr->players[i], 0x38)) return 0;
            }
        }
        for (int j = 0; j < 4; j++) {
            if (isPlayerEnabled(j) && !p0AF0(j) && isSamePlayerGroup(idx, j)) fn_80248B9C(gPlayerMgr->players[j]);
        }
    }
    return 1;
}

void fn_802381B8(int idx) {
    if (gPlayerMgr == NULL) return;
    if (isPlayerEnabled(idx)) fn_80248DB8(gPlayerMgr->players[idx]);
}

void fn_80238244(int idx) {
    if (gPlayerMgr == NULL) return;
    if (isPlayerEnabled(idx)) fn_80248DCC(gPlayerMgr->players[idx]);
}

void fn_80248E94(Player*, int);
void fn_802382D0(int idx, int a1) {
    if (gPlayerMgr == NULL) return;
    if (!isPlayerEnabled(idx)) return;
    if (!(*(u8*)((char*)gGameContext + 0x82) & (u8)(1 << idx))) return;
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i) && (idx == i || isSamePlayerGroup(idx, i))) {
            fn_80248E94(gPlayerMgr->players[i], a1);
        }
    }
}

void* fn_80238430(int idx) {
    if (gPlayerMgr == NULL) return &gPlayerFallbackVector;
    if (isPlayerEnabled(idx)) return (char*)gPlayerMgr->players[idx] + 0x324;
    return &gPlayerFallbackVector;
}

void fn_802384BC(int idx) {
    if (gPlayerMgr == NULL) return;
    if (isPlayerEnabled(idx)) fn_8024051C(gPlayerMgr->players[idx]);
}

u8 fn_80250030(Player*, int);
static inline int countGroup(int id) {
    int last = -1;
    int n = 0;
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i) && id == getGroupId(i)) {
            if (last != -1 && last != *(int*)((char*)gPlayerMgr->players[i] + 0x3dc)) return 0;
            n++;
            last = *(int*)((char*)gPlayerMgr->players[i] + 0x3dc);
        }
    }
    return n;
}
u8 fn_8024FFC8(Player*, int);
typedef JGeometry::TVec2<f32> PVec2;
u8 Player_TakeHit(Player*, int, int, void*, int);
void Player_ReleaseHeld(Player*);
// Hits player `target` and every player linked with them, each from the same offset relative to
// their own position as `from` is to the target's. Linked players then lower their shared health.
// Returns whether the target itself was hit.
u8 HitPlayerGroup(int target, int damage, const PVec2* from, int action) {
    if (gPlayerMgr == NULL) return 0;
    if (!isPlayerEnabled(target)) return 0;
    BOOL targetHit = 0;
    for (int i = 0; i < 4; i++) {
        if (isSamePlayerGroup(i, target)) {
            PVec2 hitFrom, offset;
            PVec2* targetPos = (PVec2*)getPosPtr(target);
            PVec2* off = &offset;
            off->set(*from);
            f32 dx = off->x -= targetPos->x;
            f32 dy = off->y -= targetPos->y;
            PVec2* pos = (PVec2*)getPosPtr(i);
            hitFrom.set(*pos);
            hitFrom.x += dx;
            hitFrom.y += dy;
            if (Player_TakeHit(gPlayerMgr->players[i], target, damage, &hitFrom, action)) {
                Player_ReleaseHeld(gPlayerMgr->players[i]);
                if (i == target) targetHit = 1;
            }
        }
    }
    for (int j = 0; j < 4; j++) {
        if (pIsLinked(j)) Player_ApplyDamage(gPlayerMgr->players[j], damage);
    }
    return targetHit;
}

int fn_8023885C(int id) {
    if (countGroup(id) <= 0) return -1;
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i) && fn_8024FFC8(gPlayerMgr->players[i], id)) {
            return *(int*)((char*)gPlayerMgr->players[i] + 0x3dc);
        }
    }
    return -1;
}

int fn_80238A68(int id) {
    int last = -1;
    int n = 0;
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i) && id == getGroupId(i)) {
            if (last != -1 && last != *(int*)((char*)gPlayerMgr->players[i] + 0x3dc)) return 0;
            n++;
            last = *(int*)((char*)gPlayerMgr->players[i] + 0x3dc);
        }
    }
    return n;
}

int CountPlayersStandingOn(int);
int fn_80238BC4(int a1) {
    if (CountPlayersStandingOn(a1) <= 0) return -1;
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i) && fn_80250030(gPlayerMgr->players[i], a1)) {
            return *(int*)((char*)gPlayerMgr->players[i] + 0x3dc);
        }
    }
    return -1;
}

int GetPlayerPushedActorHandle(int idx) {
    if (gPlayerMgr == NULL) return -1;
    if (isPlayerEnabled(idx)) return Player_GetPushedActorHandle(gPlayerMgr->players[idx]);
    return -1;
}

void fn_8024FF9C(Player*, int);
void fn_80238D50(int a1) {
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i)) fn_8024FF9C(gPlayerMgr->players[i], a1);
    }
}

void fn_8024FFB4(Player*, int);
void fn_80238E08(int a1) {
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i) && fn_80250030(gPlayerMgr->players[i], a1)) {
            fn_8024FFB4(gPlayerMgr->players[i], a1);
        }
    }
}

int fn_80238EDC(int idx) {
    if (gPlayerMgr == NULL) return -1;
    if (isPlayerEnabled(idx)) return fn_8024FF54(gPlayerMgr->players[idx]);
    return -1;
}

int fn_80238F78(int a1) {
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i) && a1 == fn_8024FF6C(gPlayerMgr->players[i])) return i;
    }
    return -1;
}

int fn_80239040(int a1) {
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i) && a1 == Player_GetPushedActorHandle(gPlayerMgr->players[i])) return i;
    }
    return -1;
}

u8 fn_802728AC(Player*, int, int, int);
u8 Player_UpdatePlayerPush(Player*);
u8 Player_IsPushing(Player*);
static inline int pA9F0(int i, int a) {
    if (gPlayerMgr == NULL) return 0;
    if (!isPlayerEnabled(i)) return 0;
    return fn_802729F0(gPlayerMgr->players[i], a);
}
static inline u8 p0090(int i) {
    if (gPlayerMgr == NULL) return 0;
    if (!isPlayerEnabled(i)) return 0;
    return Player_UpdatePlayerPush(gPlayerMgr->players[i]);
}
static inline u8 p0D30(int i) {
    if (gPlayerMgr == NULL) return 0;
    if (!isPlayerEnabled(i)) return 0;
    return Player_IsPushing(gPlayerMgr->players[i]);
}
static inline int p13C8(int i) {
    if (gPlayerMgr == NULL) return 0;
    if (!isPlayerEnabled(i)) return 0;
    return fn_802413C8(gPlayerMgr->players[i]);
}
// Counts the players standing on the object with handle `handle` (touching it, on the ground, not
// lifted above lbl_80540008). Returns 0 if they don't all share the same +0x3dc value.
int CountPlayersStandingOn(int handle) {
    int lastGroup = -1;
    int count = 0;
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i) && ((u8)pA9F0(i, handle) || p0090(i)) && p0D30(i) && !(u8)p13C8(i)
            && !(getPosPtr(i)[2] > lbl_80540008)) {
            if (lastGroup != -1 && lastGroup != *(int*)((char*)gPlayerMgr->players[i] + 0x3dc)) return 0;
            count++;
            lastGroup = *(int*)((char*)gPlayerMgr->players[i] + 0x3dc);
        }
    }
    return count;
}

int fn_80239470(int a1, int a2, int a3) {
    if (gPlayerMgr == NULL) return 0;
    int r = -1;
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i) && fn_802728AC(gPlayerMgr->players[i], a1, a2, a3) && r < 0) r = i;
    }
    return r;
}

int fn_80239558(int a1, int a2, int a3) {
    if (gPlayerMgr == NULL) return 0;
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i) && fn_80272768(gPlayerMgr->players[i], a1, a2, a3)) return i;
    }
    return -1;
}

u8 Players_HasRegisteredArea(int a1) {
    if (gPlayerMgr == NULL) return 0;
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i) && (u8)fn_802729F0(gPlayerMgr->players[i], a1)) return 1;
    }
    return 0;
}

int fn_80239718(int idx, int a1) {
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_802729F0(gPlayerMgr->players[idx], a1);
    return 0;
}

void fn_802397B4(int a1, int a2, int a3) {
    if (gPlayerMgr == NULL) return;
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i)) fn_80272C20(gPlayerMgr->players[i], a1, a2, a3);
    }
}

int fn_80239878(int idx, int a1, int a2, int a3) {
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_80272C20(gPlayerMgr->players[idx], a1, a2, a3);
    return 0;
}

void Players_RegisterArea(int a1, int a2, int a3) {
    if (gPlayerMgr == NULL) return;
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i)) Player_RegisterArea(gPlayerMgr->players[i], a1, a2, a3);
    }
}

int fn_802399D8(int idx, int a1, int a2, int a3) {
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(idx)) return Player_RegisterArea(gPlayerMgr->players[idx], a1, a2, a3);
    return 0;
}

int fn_80239A74(int a1, int a2, int a3, int a4, int a5) {
    if (gPlayerMgr == NULL) return -1;
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i) && (u8)fn_80272224(gPlayerMgr->players[i], a1, a2, a3, a4, a5)) return i;
    }
    return -1;
}

int fn_80239B64(int idx, int a1, int a2, int a3, int a4, int a5) {
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_80272224(gPlayerMgr->players[idx], a1, a2, a3, a4, a5);
    return 0;
}

int fn_80239C00(int idx, int a1, int a2) {
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(idx)) return Player_CanRequestState17InBox(gPlayerMgr->players[idx], a1, a2);
    return 0;
}

int fn_80239C9C(int idx, int a1, int a2) {
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(idx)) return Player_CanBePickedUpInBox(gPlayerMgr->players[idx], a1, a2);
    return 0;
}

static inline int checkA(int idx) {
    if (gPlayerMgr == NULL) return 1;
    if (!isPlayerEnabled(idx)) return 1;
    return fn_80270A58(gPlayerMgr->players[idx]);
}
static inline int checkB(int idx) {
    if (gPlayerMgr == NULL) return 1;
    if (!isPlayerEnabled(idx)) return 1;
    return fn_80270A8C(gPlayerMgr->players[idx]);
}
u8 fn_80239D38() {
    if (gPlayerMgr == NULL) return 0;
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i) && (*(u8*)((char*)gGameContext + 0x82) & (u8)(1 << i))) {
            if ((u8)checkA(i)) return 0;
            if (!(u8)checkB(i)) return 0;
        }
    }
    return 1;
}

bool PlayerMgr_CanEndBattle() {
    // Allow a win or draw once no participant blocks the end of battle.
    if (gPlayerMgr == NULL) return 0;
    if (((GameContext*)gGameContext)->unk_0x7f) return 0;

    int remaining = 0;
    for (int slot = 0; slot < 4; slot++) {
        if (isPlayerEnabled(slot) && (((GameContext*)gGameContext)->activePlayerMask & (u8)(1 << slot))) {
            if (pGet454(slot)) return 0;
            if (pGetCE8(slot)) return 0;
            if (!(u8)pGetA04(slot)) remaining++;
        }
    }
    return remaining <= 1;
}

int fn_8023A1A4(int idx) {
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_8026FC20(gPlayerMgr->players[idx]);
    return 0;
}

int fn_8023A240() {
    if (gPlayerMgr == NULL) return -1;
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i)) {
            int h = Player_GetLinkedHandleOrInvalid(gPlayerMgr->players[i]);
            if (h >= 0) return h;
        }
    }
    return -1;
}

u8 fn_8023A30C() {
    if (gPlayerMgr == NULL) return 0;
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i) && (u8)Player_HasAnyStatusFlagSet(gPlayerMgr->players[i])) return 1;
    }
    return 0;
}

int fn_8023A3DC(int idx) {
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(idx)) return Player_CheckField_0xc9c(gPlayerMgr->players[idx]);
    return 0;
}

void* Player_GetModeSubPtr_0xb9a(Player*);
void* fn_8023A478(int idx) {
    if (gPlayerMgr == NULL) return &gPlayerFallbackVector;
    if (isPlayerEnabled(idx)) return Player_GetModeSubPtr_0xb9a(gPlayerMgr->players[idx]);
    return &gPlayerFallbackVector;
}

int PlayerMgr_HasAnyStatusFlagSet(int idx) {
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(idx)) return Player_HasAnyStatusFlagSet(gPlayerMgr->players[idx]);
    return 0;
}

int fn_8023A5B8(int idx) {
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(idx)) return Player_GetField_0xb9b(gPlayerMgr->players[idx]);
    return 0;
}

void fn_8023A654(int idx) {
    if (gPlayerMgr == NULL) return;
    if (isPlayerEnabled(idx)) *(u8*)((char*)gPlayerMgr->players[idx] + 0xb9f) = 1;
}

int fn_8023A6CC(int a1, int a2) {
    if (gPlayerMgr == NULL) return -1;
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i) && fn_80256C74(gPlayerMgr->players[i], a1, a2)) return i;
    }
    return -1;
}

int fn_8023A7BC(int a1, int a2, int a3) {
    if (gPlayerMgr == NULL) return -1;
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i) && Player_CheckGallopHit(gPlayerMgr->players[i], a1, a2, a3)) return i;
    }
    return -1;
}

int fn_8023A89C(int a1, int a2, int a3) {
    if (gPlayerMgr == NULL) return -1;
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i) && fn_80256DCC(gPlayerMgr->players[i], a1, a2, a3)) return i;
    }
    return -1;
}

u8 fn_8023A97C(int idx, int a1, int a2, int a3) {
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_80256DCC(gPlayerMgr->players[idx], a1, a2, a3);
    return 0;
}

int fn_8023AA18(int a1, int a2, int a3) {
    if (gPlayerMgr == NULL) return -1;
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i) && fn_80256F44(gPlayerMgr->players[i], a1, a2, a3)) return i;
    }
    return -1;
}

u8 fn_8023AAF8(int idx, int a1, int a2, int a3) {
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_80256F44(gPlayerMgr->players[idx], a1, a2, a3);
    return 0;
}

int fn_8023AB94(int a1, int a2, int a3) {
    if (gPlayerMgr == NULL) return -1;
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i) && Player_FindAttackBoxOverlap(gPlayerMgr->players[i], a1, a2, a3)) return i;
    }
    return -1;
}

int FindPlayerTouchingBox(int a1, int a2, int a3) {
    if (gPlayerMgr == NULL) return -1;
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i) && fn_802574CC(gPlayerMgr->players[i], a1, a2, a3)) return i;
    }
    return -1;
}

u8 fn_802575B8(Player*, int, int, int);
int FindPlayerPcdmTouchingBox(int a1, int a2, int a3) {
    int r = -1;
    if (gPlayerMgr == NULL) return -1;
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i) && fn_802575B8(gPlayerMgr->players[i], a1, a2, a3)) r = i;
    }
    return r;
}

u8 fn_802576CC(Player*, int, int, int);
int FindPlayerArrowTouchingBox(int a1, int a2, int a3) {
    int r = -1;
    if (gPlayerMgr == NULL) return -1;
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i) && fn_802576CC(gPlayerMgr->players[i], a1, a2, a3)) r = i;
    }
    return r;
}

int FindPlayerInBox(int a1, int a2, int a3, f32 f) {
    if (gPlayerMgr == NULL) return -1;
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i) && (u8)fn_802730D8(gPlayerMgr->players[i], a1, a2, a3, f)) return i;
    }
    return -1;
}

int fn_8023B004(int a1, int a2) {
    if (gPlayerMgr == NULL) return -1;
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i) && Player_IsVulnerableInBox(gPlayerMgr->players[i], a1, a2)) return i;
    }
    return -1;
}

int Player_CheckAreaByIndex(int idx, int a1, int a2, int a3, f32 f) {
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_802730D8(gPlayerMgr->players[idx], a1, a2, a3, f);
    return 0;
}

u8 fn_8023B190(int idx, int a1, int a2) {
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(idx)) return Player_IsVulnerableInBox(gPlayerMgr->players[idx], a1, a2);
    return 0;
}

int GetPlayerActorHandle(int idx) {
    if (gPlayerMgr == NULL) return -1;
    if (isPlayerEnabled(idx)) return *(int*)((char*)gPlayerMgr->players[idx] + 0xb18);
    return -1;
}

int fn_8023B2B0(int idx) {
    if (gPlayerMgr == NULL) return -1;
    if (!isPlayerEnabled(idx)) return -1;
    char* p = (char*)gPlayerMgr->players[idx];
    int k = *(int*)(p + 0xb7c);
    if (k < 0 || k >= 3) return -1;
    return ((int*)(p + 0xb00))[k];
}

int fn_8023B358(int idx) {
    if (gPlayerMgr == NULL) return -1;
    if (!isPlayerEnabled(idx)) return -1;
    char* p = (char*)gPlayerMgr->players[idx];
    int k = *(int*)(p + 0xb80);
    if (k < 0 || k >= 3) return -1;
    return ((int*)(p + 0xb0c))[k];
}

u8 fn_8023B400(int idx) {
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(idx)) return *(u8*)((char*)gPlayerMgr->players[idx] + 0xb78);
    return 0;
}

int fn_8023B484(int idx) {
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_802577E0(gPlayerMgr->players[idx]);
    return 0;
}

int fn_8023B520(int idx) {
    if (gPlayerMgr == NULL) return 0;
    if (!isPlayerEnabled(idx)) return 0;
    if (*(u8*)((char*)gPlayerMgr->players[idx] + 0xb9b) != 0) return 0x10;
    return 8;
}

int fn_8023B5B4(int idx) {
    if (gPlayerMgr == NULL) return 0;
    return isPlayerEnabled(idx) ? 4 : 0;
}

int fn_8023B630(int idx) {
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_80272184(gPlayerMgr->players[idx]);
    return 0;
}

int fn_8023B6CC(int idx) {
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_802721A8(gPlayerMgr->players[idx]);
    return 0;
}

int fn_8023B768(int a1, int a2, int a3) {
    if (gPlayerMgr == NULL) return -1;
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i) && fn_80273518(gPlayerMgr->players[i], a1, a2, a3)) return i;
    }
    return -1;
}

u8 fn_8023B848(int idx, int a1, int a2, int a3) {
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_80273518(gPlayerMgr->players[idx], a1, a2, a3);
    return 0;
}

int fn_8023B8E4(int a1, int a2, int a3, int a4) {
    if (gPlayerMgr == NULL) return -1;
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i) && fn_80274238(gPlayerMgr->players[i], a1, a2, a3, a4)) return i;
    }
    return -1;
}

u8 fn_8023B9CC(int idx, int a1, int a2, int a3, int a4) {
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_80274238(gPlayerMgr->players[idx], a1, a2, a3, a4);
    return 0;
}

int fn_8023BA68(int a1, int a2, int a3, int a4) {
    if (gPlayerMgr == NULL) return -1;
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i) && fn_80273C30(gPlayerMgr->players[i], a1, a2, a3, a4)) return i;
    }
    return -1;
}

int Players_FindAttackOverlap(int a1, int a2, int a3, int a4) {
    if (gPlayerMgr == NULL) return -1;
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i) && fn_80273D44(gPlayerMgr->players[i], a1, a2, a3, a4)) return i;
    }
    return -1;
}

int fn_8023BC38(int idx) {
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_8023FC2C(gPlayerMgr->players[idx]);
    return 0;
}

int GetPlayerDrawAlpha(int idx) {
    if (gPlayerMgr == NULL) return 255;
    if (isPlayerEnabled(idx)) return Player_GetDrawAlpha(gPlayerMgr->players[idx]);
    return 255;
}

int fn_8023BD70(int idx) {
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_8023FF50(gPlayerMgr->players[idx]);
    return 0;
}

int fn_8023BE0C(int idx) {
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_8023FF88(gPlayerMgr->players[idx]);
    return 0;
}

int Player_StartTimedState(Player*);
// The retail body is a self-recursive "follow the link chain" helper that
// MWCC inlined three levels deep; the deeper levels call the out-of-line
// copies (Player_GetCapabilityFlag, Player_IsEnabled, IsPlayerLinked/GetPlayerLinkTargetIndex).
// Written out here level by level.
int fn_80247B9C(Player*);
// Follows enabled players' links to read the counter from the player that owns it.
int fn_8023BEA8(int playerIndex) {
    if (gPlayerMgr == NULL) {
        return 0;
    }
    if (!isPlayerEnabled(playerIndex)) {
        return 0;
    }
    if (pIsLinked(playerIndex)) {
        playerIndex = pLinkTarget(playerIndex);
        if (gPlayerMgr == NULL) {
            return 0;
        }
        if (!isPlayerEnabled(playerIndex)) {
            return 0;
        }
        if (isLinked2(playerIndex)) {
            playerIndex = linkTarget2(playerIndex);
            if (gPlayerMgr == NULL) {
                return 0;
            }
            if (!isEnabled2(playerIndex)) {
                return 0;
            }
            if (isLinked3(playerIndex)) {
                playerIndex = linkTarget3(playerIndex);
                if (gPlayerMgr == NULL) {
                    return 0;
                }
                if (!Player_IsEnabled(playerIndex)) {
                    return 0;
                }
                if (IsPlayerLinked(playerIndex)) {
                    return fn_8023BEA8(GetPlayerLinkTargetIndex(playerIndex));
                }
                return fn_80247B9C(gPlayerMgr->players[playerIndex]);
            }
            return fn_80247B9C(gPlayerMgr->players[playerIndex]);
        }
        return fn_80247B9C(gPlayerMgr->players[playerIndex]);
    }
    return fn_80247B9C(gPlayerMgr->players[playerIndex]);
}

// Follows enabled players' links to read the timer from the player that owns it.
int fn_8023C36C(int playerIndex) {
    if (gPlayerMgr == NULL) {
        return 0;
    }
    if (!isPlayerEnabled(playerIndex)) {
        return 0;
    }
    if (pIsLinked(playerIndex)) {
        playerIndex = pLinkTarget(playerIndex);
        if (gPlayerMgr == NULL) {
            return 0;
        }
        if (!isPlayerEnabled(playerIndex)) {
            return 0;
        }
        if (isLinked2(playerIndex)) {
            playerIndex = linkTarget2(playerIndex);
            if (gPlayerMgr == NULL) {
                return 0;
            }
            if (!isEnabled2(playerIndex)) {
                return 0;
            }
            if (isLinked3(playerIndex)) {
                playerIndex = linkTarget3(playerIndex);
                if (gPlayerMgr == NULL) {
                    return 0;
                }
                if (!Player_IsEnabled(playerIndex)) {
                    return 0;
                }
                if (IsPlayerLinked(playerIndex)) {
                    return fn_8023C36C(GetPlayerLinkTargetIndex(playerIndex));
                }
                return fn_80247BD4(gPlayerMgr->players[playerIndex]);
            }
            return fn_80247BD4(gPlayerMgr->players[playerIndex]);
        }
        return fn_80247BD4(gPlayerMgr->players[playerIndex]);
    }
    return fn_80247BD4(gPlayerMgr->players[playerIndex]);
}

// Start the timed state on the link target when the eligible player is linked.
int TryStartPlayerTimedState(int playerIndex) {
    if (gPlayerMgr == NULL) return 0;
    if (!isPlayerEnabled(playerIndex)) return 0;
    if (pGet670(playerIndex)) return 0;
    if (pIsLinked(playerIndex)) return Player_StartTimedState(gPlayerMgr->players[pLinkTarget(playerIndex)]);
    return Player_StartTimedState(gPlayerMgr->players[playerIndex]);
}

int GetPlayerDrawLayer(int idx) {
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_8024EE14(gPlayerMgr->players[idx]);
    return 0;
}

int GetPlayerDrawSubLayer(int idx) {
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_8024EE0C(gPlayerMgr->players[idx]);
    return 0;
}

int fn_8023CBC0(int idx) {
    if (gPlayerMgr == NULL) return 289;
    if (isPlayerEnabled(idx)) return fn_8024EE1C(gPlayerMgr->players[idx]);
    return 289;
}

void SetPlayerScreenShakeY(int idx, int a1) {
    if (gPlayerMgr == NULL) return;
    if (isPlayerEnabled(idx)) Fairy_SetSubField_0x29c(gPlayerMgr->players[idx], a1);
}

void SetPlayerScreenShakeX(int idx, int a1) {
    if (gPlayerMgr == NULL) return;
    if (isPlayerEnabled(idx)) Fairy_SetSubField_0x298(gPlayerMgr->players[idx], a1);
}

int fn_8023CD74(int idx) {
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(idx)) return Fairy_GetSubField_0x294(gPlayerMgr->players[idx]);
    return 0;
}

int fn_8023CE10(int idx) {
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(idx)) return Fairy_GetSubField_0x290(gPlayerMgr->players[idx]);
    return 0;
}

// Screen Y of player `player` on player `viewer`'s screen: the player's height
// on the ground (y - z) relative to its room's origin (TV rooms 0-7 or GBA rooms)
// minus the viewer's vertical scroll. 0xe0 means off screen.
u16 GetPlayerScreenY(int player, int viewer) {
    if (gPlayerMgr == NULL) return 0;
    if (!isPlayerEnabled(player)) return 0xe0;
    if (!isPlayerEnabled(viewer)) return 0xe0;
    int room = get3B4(player);
    char* stage = GetAreaManager();
    f32* origin;
    if (room < 8) origin = (f32*)(stage + 0xcc);
    else origin = (f32*)(stage + 0xdc);
    int screenY = (int)(getPosPtr(player)[1] - getPosPtr(player)[2] - origin[1]) - getFairy294(viewer);
    if (screenY >= -0x30 && screenY < 0xd0) return screenY;
    return 0xe0;
}

// Screen X of player `player` on player `viewer`'s screen: the player's x relative to
// its room's origin (TV rooms 0-7 or GBA rooms) minus the viewer's horizontal scroll.
// 0x180 means off screen; 0 means no such player.
u16 GetPlayerScreenX(int player, int viewer) {
    if (gPlayerMgr == NULL) return 0;
    if (!isPlayerEnabled(player)) return 0;
    if (!isPlayerEnabled(viewer)) return 0;
    int room = get3B4(player);
    char* stage = GetAreaManager();
    f32* origin;
    if (room < 8) origin = (f32*)(stage + 0xcc);
    else origin = (f32*)(stage + 0xdc);
    f32* pos = getPosPtr(player);
    int screenX = (int)(pos[0] - origin[0]) - getFairy290(viewer);
    if (screenX >= -0x40 && screenX < 0x140) return screenX;
    return 0x180;
}

u16 GetWorldPosScreenY(const JGeometry::TVec3<f32>& pos, int idx) {
    if (gPlayerMgr == NULL) return 0xe0;
    if (!isPlayerEnabled(idx)) return 0xe0;
    int d = (int)(pos.y - pos.z) - getFairy294(idx);
    if (d >= -0x20 && d < 0xe0) return d;
    return 0xe0;
}

// Screen Y on player `viewer`'s screen of player `player`'s position plus its offset
// vector (fn_8024E018). 0xe0 means off screen or no such player.
u16 GetPlayerOffsetScreenY(int player, int viewer) {
    if (gPlayerMgr == NULL) return 0xe0;
    if (!isPlayerEnabled(player)) return 0xe0;
    if (!isPlayerEnabled(viewer)) return 0xe0;
    return GetWorldPosScreenY(*(JGeometry::TVec3<f32>*)getPosPtr(player) + *getOffsPtr(player), viewer);
}

u16 GetWorldPosScreenX(const JGeometry::TVec3<f32>& pos, int idx) {
    if (gPlayerMgr == NULL) return 0x180;
    if (!isPlayerEnabled(idx)) return 0x180;
    int d = (int)pos.x - getFairy290(idx);
    if (d >= -0x40 && d < 0x140) return d;
    return 0x180;
}

// Screen X on player `viewer`'s screen of player `player`'s position plus its offset
// vector (fn_8024E018). 0x180 means off screen or no such player.
u16 GetPlayerOffsetScreenX(int player, int viewer) {
    if (gPlayerMgr == NULL) return 0x180;
    if (!isPlayerEnabled(player)) return 0x180;
    if (!isPlayerEnabled(viewer)) return 0x180;
    return GetWorldPosScreenX(*(JGeometry::TVec3<f32>*)getPosPtr(player) + *getOffsPtr(player), viewer);
}

int GetPlayerRoom(int idx) {
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(idx)) return *(int*)((char*)gPlayerMgr->players[idx] + 0x3b4);
    return 0;
}

void fn_8023DEDC(int idx, int a1) {
    if (gPlayerMgr == NULL) return;
    if (isPlayerEnabled(idx)) fn_80252BD0(gPlayerMgr->players[idx], a1);
}

void Player_ApplyPlatformMove(int idx, int a1) {
    if (gPlayerMgr == NULL) return;
    if (isPlayerEnabled(idx)) fn_80252CF0(gPlayerMgr->players[idx], a1);
}

void Player_AddDisplacement(int idx, int a1) {
    if (gPlayerMgr == NULL) return;
    if (isPlayerEnabled(idx)) fn_80252F14(gPlayerMgr->players[idx], a1);
}

void fn_8023E080(int idx, int a1) {
    if (gPlayerMgr == NULL) return;
    if (isPlayerEnabled(idx)) Fairy_SetField_0xd28(gPlayerMgr->players[idx], a1);
}

int fn_8023E10C(int idx) {
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(idx)) return *(int*)((char*)gPlayerMgr->players[idx] + 0xce4);
    return 0;
}

int fn_8023E190(int idx) {
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(idx)) return *(int*)((char*)gPlayerMgr->players[idx] + 0xce0);
    return 0;
}

void* fn_8023E214(int idx) {
    if (gPlayerMgr == NULL) return &gPlayerFallbackVector;
    if (isPlayerEnabled(idx)) return (char*)gPlayerMgr->players[idx] + 0xcd4;
    return &gPlayerFallbackVector;
}

void* fn_8023E2A0(int idx) {
    if (gPlayerMgr == NULL) return &gPlayerFallbackVector;
    if (isPlayerEnabled(idx)) return (char*)gPlayerMgr->players[idx] + 0xcc8;
    return &gPlayerFallbackVector;
}

void* fn_8023E32C(int idx) {
    if (gPlayerMgr == NULL) return &gPlayerFallbackVector;
    if (isPlayerEnabled(idx)) return (char*)gPlayerMgr->players[idx] + 0xcb0;
    return &gPlayerFallbackVector;
}

void* fn_8024C378(Player*);
void* fn_8023E3B8(int idx) {
    if (gPlayerMgr == NULL) return &gPlayerFallbackVector;
    if (isPlayerEnabled(idx)) return fn_8024C378(gPlayerMgr->players[idx]);
    return &gPlayerFallbackVector;
}

struct PlayerB { u8 pad[0x284]; u8 a284[8]; };
u8 fn_8023E45C(int idx, int j) {
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(idx)) {
        PlayerB* p = (PlayerB*)gPlayerMgr->players[idx];
        return p->a284[j];
    }
    return 0;
}

void* fn_8023E4E4(int idx, int j) {
    if (gPlayerMgr == NULL) return &gPlayerFallbackVector;
    if (isPlayerEnabled(idx)) return (char*)gPlayerMgr->players[idx] + 0x38 + j * 0xc;
    return &gPlayerFallbackVector;
}

void* fn_8023E578(int idx) {
    if (gPlayerMgr == NULL) return &gPlayerFallbackVector;
    if (isPlayerEnabled(idx)) return (char*)gPlayerMgr->players[idx] + 0x14;
    return &gPlayerFallbackVector;
}

void* fn_8023E604(int idx) {
    if (gPlayerMgr == NULL) return &gPlayerFallbackVector;
    if (isPlayerEnabled(idx)) return (char*)gPlayerMgr->players[idx] + 0x2c4;
    return &gPlayerFallbackVector;
}

void fn_8023E690(int idx, const f32* v) {
    if (gPlayerMgr == NULL) return;
    if (isPlayerEnabled(idx)) {
        f32 z = v[2];
        f32 y = v[1];
        f32 x = v[0];
        f32* p = (f32*)gPlayerMgr->players[idx];
        p[2] = x; p[3] = y; p[4] = z;
        p[11] = x; p[12] = y; p[13] = z;
    }
}

void* GetPlayerPosition(int idx) {
    if (gPlayerMgr == NULL) return &gPlayerFallbackVector;
    if (isPlayerEnabled(idx)) return (char*)gPlayerMgr->players[idx] + 0x8;
    return &gPlayerFallbackVector;
}

void* fn_8024145C(Player*);
void* GetPlayerPos(int idx) {
    if (gPlayerMgr == NULL) return &gPlayerFallbackVector;
    if (isPlayerEnabled(idx)) return fn_8024145C(gPlayerMgr->players[idx]);
    return &gPlayerFallbackVector;
}

int fn_8023E854(int idx) {
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_8024F5E4(gPlayerMgr->players[idx]);
    return 0;
}

int fn_8023E8F0(int idx) {
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_8025F2CC(gPlayerMgr->players[idx]);
    return 0;
}

int fn_8023E98C(int idx) {
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_8025F418(gPlayerMgr->players[idx]);
    return 0;
}

int Player_IsBeingCarried(int idx) {
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(idx)) return Player_HasCarryAttachment(gPlayerMgr->players[idx]);
    return 0;
}

u8 fn_8025F484(Player*);
u8 fn_8023EAC4(int idx) {
    if (gPlayerMgr == NULL) return 0;
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i) && isSamePlayerGroup(idx, i) && fn_8025F484(gPlayerMgr->players[i])) return 1;
    }
    return 0;
}

int fn_8023EBB8(int idx) {
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_8025F500(gPlayerMgr->players[idx]);
    return 0;
}

int fn_8023EC54(int idx) {
    if (gPlayerMgr == NULL) return -1;
    if (isPlayerEnabled(idx)) return fn_8025F534(gPlayerMgr->players[idx]);
    return -1;
}

int fn_8023ECF0(int idx) {
    if (gPlayerMgr == NULL) return -1;
    if (isPlayerEnabled(idx)) return fn_8025F55C(gPlayerMgr->players[idx]);
    return -1;
}

int fn_8023ED8C(int idx) {
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_8025F590(gPlayerMgr->players[idx]);
    return 0;
}

void fn_8023EE28(int idx) {
    if (gPlayerMgr == NULL) return;
    if (isPlayerEnabled(idx)) fn_8025F5CC(gPlayerMgr->players[idx]);
}

int GetPlayerCarriedType(int idx) {
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(idx)) return Player_GetCarriedType(gPlayerMgr->players[idx]);
    return 0;
}

int GetPlayerCarriedHandle(int idx) {
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(idx)) return Player_GetCarriedHandle(gPlayerMgr->players[idx]);
    return 0;
}

int IsPlayerCarrying(int idx) {
    if (gPlayerMgr == NULL) return 0;
    if (isPlayerEnabled(idx)) return Player_IsCarrying(gPlayerMgr->players[idx]);
    return 0;
}

struct GameRng { u8 pad[GAME_RNG_SEED]; u32 seed; };
extern const f32 lbl_8054001C;
extern const f32 lbl_8054002C;
void fn_8023F088() {
    if (gPlayerMgr == NULL) return;
    for (int i = 0; i < 4; i++) {
        GameRng* g = (GameRng*)gGameContext;
        g->seed = g->seed * 0x19660d + 0x3c6ef35f;
        union { f32 f; u32 s; } u;
        u.s = (g->seed >> 9) | 0x3f800000;
        int r = (int)(lbl_8054002C * (u.f - lbl_8054001C));
        if (r >= 4) r = 3;
        JGeometry::TVec3<f32> tmp = gPlayerMgr->pos[i];
        gPlayerMgr->pos[i] = gPlayerMgr->pos[r];
        gPlayerMgr->pos[r] = tmp;
    }
    for (int j = 0; j < 4; j++) {
        fn_80252F80(gPlayerMgr->players[j], gPlayerMgr->pos[j], gPlayerMgr->a44[j], gPlayerMgr->a54[j], gPlayerMgr->a64[j]);
    }
}

void fn_8023F1D4(int idx, const JGeometry::TVec3<f32>& v, int a, int b, u8 c) {
    fn_80252F80(gPlayerMgr->players[idx], v, a, b, c);
    gPlayerMgr->pos[idx] = v;
    gPlayerMgr->a44[idx] = a;
    gPlayerMgr->a54[idx] = b;
    gPlayerMgr->a64[idx] = c;
}

u8 Player_IsEnabled(int idx) {
    return isPlayerEnabled(idx);
}

void fn_80264998(Player*);
void fn_8023F2BC() {
    int i;
    for (i = 3; i >= 0; i--) {
        if (!(*(u8*)((char*)gGameContext + 0x82) & (u8)(1 << i))) fn_80264998(getPlayer(i));
    }
    for (i = 3; i >= 0; i--) {
        if (*(u8*)((char*)gGameContext + 0x82) & (u8)(1 << i)) fn_80264998(getPlayer(i));
    }
}

void Player_PreUpdate(Player*);
void Player_Update(Player*);
void EmptyHook_80252FBC(Player*);
extern "C" void Players_CheckPlayerCollisions();
extern "C" void fn_80231DE4();
extern "C" void fn_80457DFC(void*, int);
static inline void updateFloorFlag() {
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i) && !pGet670(i) && get3B4(i) < 8) {
            fn_80457DFC(gSoundMgr, 0);
            return;
        }
    }
    fn_80457DFC(gSoundMgr, 1);
}
// Per-frame update of the four players: pre-update always; unless the game's byte 0x94 is 1
// (frozen), the main update, player-vs-player collisions, the mode-0x7F extra pass, and the
// sound manager's flag for whether any active player stands in a TV room.
void Players_Update() {
    for (int i = 0; i < 4; i++) Player_PreUpdate(getPlayer(i));
    if (*(u8*)((char*)gGameContext + 0x94) == 1) return;
    for (int i = 0; i < 4; i++) Player_Update(getPlayer(i));
    for (int i = 0; i < 4; i++) {
        *((u8*)getPlayer(i) + 0x434) = 0;
        *((u8*)getPlayer(i) + 0x435) = 0;
    }
    Players_CheckPlayerCollisions();
    if (*(u8*)((char*)gGameContext + 0x7f)) fn_80231DE4();
    for (int i = 0; i < 4; i++) EmptyHook_80252FBC(getPlayer(i));
    if (gPlayerMgr == NULL) return;
    updateFloorFlag();
}

void fn_8023F6C4(void) {
    for (int i = 0; i < 4; i++) {
        fn_80254660(getPlayer(i));
    }
}

void fn_802544B0(Player*);
void fn_8023F728() {
    for (int i = 0; i < 4; i++) fn_802544B0(getPlayer(i));
}

void fn_80254744(Player*);
extern int gTransitionLeader;
void fn_8023F78C() {
    for (int i = 0; i < 4; i++) fn_80254744(getPlayer(i));
    gTransitionLeader = -1;
}


PlayerMgr::~PlayerMgr() {
    FsaAudio_SetMusicEffect(gSoundMgr, 0);
    for (int i = 0; i < 4; i++) {
        if (players[i]) delete players[i];
    }
    gPlayerMgr = NULL;
}

PlayerMgr::PlayerMgr() {
    gPlayerMgr = this;
    for (int i = 0; i < 4; i++) players[i] = new Player(i);
    a68 = 0;
    a6c[0] = 0; a6c[1] = 0; a6c[2] = 0; a6c[3] = 0;
    a6c[4] = 0; a6c[5] = 0; a6c[6] = 0; a6c[7] = 0;
    FsaAudio_SetMusicEffect(gSoundMgr, 0);
}

u8 Player_GetCapabilityFlag(Player* p) {
    return *(u8*)((char*)p + 0xcac);
}


BOOL fn_8023F98C(GameState* g, int i) {
    return (*(u8*)((char*)g + 0x82) & (u8)(1 << i)) != 0;
}

GameState* fn_8023F9B0() {
    return gGameContext;
}


}
#include "JSystem/JAudio/JASFakeMatchFSA.h"
