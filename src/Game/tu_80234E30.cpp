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

extern "C" PlayerMgr* lbl_8053AC90;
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
extern "C" void fn_8045815C(void*, int);
extern "C" void* gSoundMgr;
// Retail addresses this off the TU .bss anchor in __sinit (as a static would), yet
// auto_fn_8022CFE8/auto_fn_802316C8 reference it cross-TU, so the unit cannot link while static.
static JGeometry::TVec3<f32> lbl_804CF460(lbl_80540008, lbl_80540008, lbl_80540008);

static inline u8 isPlayerEnabled(int idx) {
    if (lbl_8053AC90 == NULL) return 0;
    if (idx < 0) return 0;
    if (idx >= 4) return 0;
    if (lbl_8053AC90->players[idx] == NULL) return 0;
    Player* p = lbl_8053AC90->players[idx];
    return *(u8*)((char*)p + 0xcac);
}
static inline Player* getPlayer(int idx) {
    if (lbl_8053AC90 == NULL) return NULL;
    return lbl_8053AC90->players[idx];
}
extern "C" {
u8 isSamePlayerGroup(int, int);
void Player_ApplyDamage(Player*, int);
void fn_80270DDC(Player*, int, int);
u8 fn_8024157C(Player*, int);
int Player_GetLinkedHandleOrInvalid(Player*);
void fn_80254660(Player*);
extern GameState* lbl_8053AAF8;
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
int fn_80240F28(Player*);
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
int fn_802415CC(Player*);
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
int fn_8024FF84(Player*);
int fn_802577E0(Player*);
int fn_8025F2CC(Player*);
int fn_8025F418(Player*);
int fn_8025F448(Player*);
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
int fn_802724E0(Player*, int, int);
int fn_802729F0(Player*, int);
int fn_80272C20(Player*, int, int, int);
int fn_80272DCC(Player*, int, int, int);
int fn_80272E98(Player*, int, int);
int fn_802730D8(Player*, int, int, int, f32);
u8 fn_80256C74(Player*, int, int);
u8 fn_80256DCC(Player*, int, int, int);
u8 fn_80256F44(Player*, int, int, int);
u8 Player_FindAttackBoxOverlap(Player*, int, int, int);
u8 fn_802574CC(Player*, int, int, int);
u8 fn_80272768(Player*, int, int, int);
u8 fn_802732C4(Player*, int, int);
u8 fn_80273518(Player*, int, int, int);
u8 fn_80273C30(Player*, int, int, int, int);
u8 fn_80273D44(Player*, int, int, int, int);
u8 fn_80273FB8(Player*, int, int, int);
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
    if (lbl_8053AC90 == NULL) return 0;
    if (!isPlayerEnabled(idx)) return 0;
    return Fairy_GetSubField_0x294(lbl_8053AC90->players[idx]);
}
static inline int getFairy290(int idx) {
    if (lbl_8053AC90 == NULL) return 0;
    if (!isPlayerEnabled(idx)) return 0;
    return Fairy_GetSubField_0x290(lbl_8053AC90->players[idx]);
}

extern "C" u8 Player_GetField_0x454(Player*);
extern "C" u8 Player_GetField_0xce8(Player*);
extern "C" u8 fn_80240670(Player*);
extern "C" u8 Player_IsLinked(Player*);
extern "C" int Player_GetLinkTargetIndex(Player*);
extern "C" f32* fn_8024E018(Player*);
static inline u8 pGet454(int i) {
    if (lbl_8053AC90 == NULL) return 0;
    if (!isPlayerEnabled(i)) return 0;
    return Player_GetField_0x454(lbl_8053AC90->players[i]);
}
static inline u8 pGetCE8(int i) {
    if (lbl_8053AC90 == NULL) return 0;
    if (!isPlayerEnabled(i)) return 0;
    return Player_GetField_0xce8(lbl_8053AC90->players[i]);
}
static inline int pGetA04(int i) {
    if (lbl_8053AC90 == NULL) return 1;
    if (!isPlayerEnabled(i)) return 1;
    return fn_80270A04(lbl_8053AC90->players[i]);
}
static inline u8 pGet670(int i) {
    if (lbl_8053AC90 == NULL) return 0;
    if (!isPlayerEnabled(i)) return 1;
    return fn_80240670(lbl_8053AC90->players[i]);
}
static inline u8 pIsLinked(int i) {
    if (lbl_8053AC90 == NULL) return 0;
    if (!isPlayerEnabled(i)) return 0;
    return Player_IsLinked(lbl_8053AC90->players[i]);
}
static inline int pLinkTarget(int i) {
    if (lbl_8053AC90 == NULL) return -1;
    if (!isPlayerEnabled(i)) return -1;
    return Player_GetLinkTargetIndex(lbl_8053AC90->players[i]);
}
static inline int get3B4(int idx) {
    if (lbl_8053AC90 == NULL) return 0;
    if (!isPlayerEnabled(idx)) return 0;
    return *(int*)((char*)lbl_8053AC90->players[idx] + 0x3b4);
}
static inline f32* getPosPtr(int idx) {
    if (lbl_8053AC90 == NULL) return (f32*)&lbl_804CF460;
    if (!isPlayerEnabled(idx)) return (f32*)&lbl_804CF460;
    return (f32*)((char*)lbl_8053AC90->players[idx] + 0x8);
}
static inline JGeometry::TVec3<f32>* getOffsPtr(int idx) {
    if (lbl_8053AC90 == NULL) return &lbl_804CF460;
    if (!isPlayerEnabled(idx)) return &lbl_804CF460;
    return (JGeometry::TVec3<f32>*)fn_8024E018(lbl_8053AC90->players[idx]);
}
static inline int getGroupId(int idx) {
    if (lbl_8053AC90 == NULL) return 0;
    if (!isPlayerEnabled(idx)) return 0;
    return fn_8024FF6C(lbl_8053AC90->players[idx]);
}

extern "C" u8 IsPlayerLinked(int idx);
extern "C" int GetPlayerLinkTargetIndex(int idx);
static inline u8 isEnabled2(int i) {
    if (lbl_8053AC90 == NULL) return 0;
    if (i < 0) return 0;
    if (i >= 4) return 0;
    if (lbl_8053AC90->players[i] == NULL) return 0;
    return Player_GetCapabilityFlag(lbl_8053AC90->players[i]);
}
static inline u8 isLinked2(int i) {
    if (lbl_8053AC90 == NULL) return 0;
    if (!isEnabled2(i)) return 0;
    return Player_IsLinked(lbl_8053AC90->players[i]);
}
static inline int linkTarget2(int i) {
    if (lbl_8053AC90 == NULL) return -1;
    if (!isEnabled2(i)) return -1;
    return Player_GetLinkTargetIndex(lbl_8053AC90->players[i]);
}
static inline u8 isLinked3(int i) {
    if (lbl_8053AC90 == NULL) return 0;
    if (!Player_IsEnabled(i)) return 0;
    return Player_IsLinked(lbl_8053AC90->players[i]);
}
static inline int linkTarget3(int i) {
    if (lbl_8053AC90 == NULL) return -1;
    if (!Player_IsEnabled(i)) return -1;
    return Player_GetLinkTargetIndex(lbl_8053AC90->players[i]);
}

int fn_80234E30(int idx) {
    if (lbl_8053AC90 == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_80240D64(lbl_8053AC90->players[idx]);
    return 0;
}

int fn_80234ECC(int idx) {
    if (lbl_8053AC90 == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_80240DAC(lbl_8053AC90->players[idx]);
    return 0;
}

int fn_80234F68(int idx) {
    if (lbl_8053AC90 == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_80240ED4(lbl_8053AC90->players[idx]);
    return 0;
}

int fn_80235004(int idx) {
    if (lbl_8053AC90 == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_80240EF4(lbl_8053AC90->players[idx]);
    return 0;
}

int fn_802350A0(int idx) {
    if (lbl_8053AC90 == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_80240F14(lbl_8053AC90->players[idx]);
    return 0;
}

int fn_8023513C(int idx) {
    if (lbl_8053AC90 == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_80240F28(lbl_8053AC90->players[idx]);
    return 0;
}

int fn_802351D8(int idx) {
    if (lbl_8053AC90 == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_8024119C(lbl_8053AC90->players[idx]);
    return 0;
}

int fn_80235274(int idx) {
    if (lbl_8053AC90 == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_802411C4(lbl_8053AC90->players[idx]);
    return 0;
}

int fn_80235310(int idx) {
    if (lbl_8053AC90 == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_80241258(lbl_8053AC90->players[idx]);
    return 0;
}

int fn_802353AC(int idx) {
    if (lbl_8053AC90 == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_80241284(lbl_8053AC90->players[idx]);
    return 0;
}

int fn_80235448(int idx) {
    if (lbl_8053AC90 == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_802412CC(lbl_8053AC90->players[idx]);
    return 0;
}

int fn_802354E4(int idx) {
    if (lbl_8053AC90 == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_802411EC(lbl_8053AC90->players[idx]);
    return 0;
}

int fn_80235580(int idx) {
    if (lbl_8053AC90 == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_80241200(lbl_8053AC90->players[idx]);
    return 0;
}

int fn_8023561C(int idx) {
    if (lbl_8053AC90 == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_80241380(lbl_8053AC90->players[idx]);
    return 0;
}

void fn_802356B8(int idx) {
    if (lbl_8053AC90 == NULL) return;
    if (isPlayerEnabled(idx)) fn_802412D4(lbl_8053AC90->players[idx]);
}

int fn_80235744(int idx) {
    if (lbl_8053AC90 == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_802413C8(lbl_8053AC90->players[idx]);
    return 0;
}

int fn_802357E0(int idx) {
    if (lbl_8053AC90 == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_802702E4(lbl_8053AC90->players[idx]);
    return 0;
}

int fn_8023587C(int idx) {
    if (lbl_8053AC90 == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_80270310(lbl_8053AC90->players[idx]);
    return 0;
}

void fn_80235918(int idx) {
    if (lbl_8053AC90 == NULL) return;
    if (isPlayerEnabled(idx)) fn_802702EC(lbl_8053AC90->players[idx]);
}

void fn_802359A4(int idx, int a1) {
    if (lbl_8053AC90 == NULL) return;
    if (isPlayerEnabled(idx)) fn_80270318(lbl_8053AC90->players[idx], a1);
}

int fn_80235A30(int idx) {
    if (lbl_8053AC90 == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_80270350(lbl_8053AC90->players[idx]);
    return 0;
}

int fn_80235ACC(int idx) {
    if (lbl_8053AC90 == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_80270358(lbl_8053AC90->players[idx]);
    return 0;
}

// Self-recursive link-chain walker, inlined three levels deep by MWCC (see fn_8023BEA8).
// Inline twin of fn_8023F98C.
static inline BOOL activeBit(GameState* g, int i) {
    return (*(u8*)((char*)g + 0x82) & (u8)(1 << i)) != 0;
}
// Credits the enemy defeat to the first active player in the link chain.
void fn_80235B68(int playerIndex, int enemyHandle) {
    if (lbl_8053AC90 == NULL) return;
    if (!isPlayerEnabled(playerIndex)) return;
    if (((GameContext*)lbl_8053AAF8)->activePlayerMask & (u8)(1 << playerIndex)) {
        fn_80270360(lbl_8053AC90->players[playerIndex], enemyHandle);
    } else if (pIsLinked(playerIndex)) {
        playerIndex = pLinkTarget(playerIndex);
        if (lbl_8053AC90 == NULL) return;
        if (!isPlayerEnabled(playerIndex)) return;
        if (activeBit(fn_8023F9B0(), playerIndex)) {
            fn_80270360(lbl_8053AC90->players[playerIndex], enemyHandle);
        } else if (isLinked2(playerIndex)) {
            playerIndex = linkTarget3(playerIndex);
            if (lbl_8053AC90 == NULL) return;
            if (!isEnabled2(playerIndex)) return;
            if ((u8)fn_8023F98C(fn_8023F9B0(), playerIndex)) {
                fn_80270360(lbl_8053AC90->players[playerIndex], enemyHandle);
            } else if (isLinked3(playerIndex)) {
                playerIndex = GetPlayerLinkTargetIndex(playerIndex);
                if (lbl_8053AC90 == NULL) return;
                if (!Player_IsEnabled(playerIndex)) return;
                if (fn_8018A614(playerIndex)) {
                    fn_80270360(lbl_8053AC90->players[playerIndex], enemyHandle);
                } else if (IsPlayerLinked(playerIndex)) {
                    fn_80235B68(GetPlayerLinkTargetIndex(playerIndex), enemyHandle);
                }
            }
        }
    }
}

void fn_80235FE8(int idx) {
    if (lbl_8053AC90 == NULL) return;
    if (isPlayerEnabled(idx)) fn_8024E500(lbl_8053AC90->players[idx]);
}

void fn_80236074(int idx, int a1, int a2) {
    if (lbl_8053AC90 == NULL) return;
    if (isPlayerEnabled(idx)) fn_8024E694(lbl_8053AC90->players[idx], a1, a2);
}

int fn_80236100(int idx) {
    if (lbl_8053AC90 == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_802418E8(lbl_8053AC90->players[idx]);
    return 0;
}

void fn_8023619C(int idx, int a1) {
    if (lbl_8053AC90 == NULL) return;
    if (isPlayerEnabled(idx)) fn_8024ECCC(lbl_8053AC90->players[idx], a1);
}

int fn_80236228(int idx) {
    if (lbl_8053AC90 == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_80241920(lbl_8053AC90->players[idx]);
    return 0;
}

void fn_802362C4(int idx, int a1) {
    if (lbl_8053AC90 == NULL) return;
    if (isPlayerEnabled(idx)) fn_8024ED4C(lbl_8053AC90->players[idx], a1);
}

void fn_80236350(int idx) {
    if (lbl_8053AC90 == NULL) return;
    if (isPlayerEnabled(idx)) fn_802708D0(lbl_8053AC90->players[idx]);
}

void fn_802363DC(int idx) {
    if (lbl_8053AC90 == NULL) return;
    if (isPlayerEnabled(idx)) fn_802708E8(lbl_8053AC90->players[idx]);
}

void fn_80236468(int idx, int a1) {
    if (lbl_8053AC90 == NULL) return;
    if (!isPlayerEnabled(idx)) return;
    for (int i = 0; i < 4; i++) {
        if (idx == i || isSamePlayerGroup(idx, i)) Player_ApplyDamage(lbl_8053AC90->players[i], a1);
    }
}

void fn_80236554(int idx, int a1, int a2) {
    if (lbl_8053AC90 == NULL) return;
    if (!isPlayerEnabled(idx)) return;
    for (int i = 0; i < 4; i++) {
        if (idx == i || isSamePlayerGroup(idx, i)) fn_80270DDC(lbl_8053AC90->players[i], a1, a2);
    }
}

int fn_80236630(int idx) {
    if (lbl_8053AC90 == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_8023FFC4(lbl_8053AC90->players[idx]);
    return 0;
}

int fn_802366CC(int idx) {
    if (lbl_8053AC90 == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_8024018C(lbl_8053AC90->players[idx]);
    return 0;
}

int fn_80236768(int idx) {
    if (lbl_8053AC90 == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_80240354(lbl_8053AC90->players[idx]);
    return 0;
}

void fn_80236804(int idx, int a1) {
    if (lbl_8053AC90 == NULL) return;
    if (isPlayerEnabled(idx)) fn_80270F00(lbl_8053AC90->players[idx], a1);
}

u8 fn_80236890() {
    if (lbl_8053AC90 == NULL) return 1;
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i) && (*(u8*)((char*)lbl_8053AAF8 + 0x82) & (u8)(1 << i))) {
            if (!(u8)fn_80270A04(lbl_8053AC90->players[i])) return 0;
        }
    }
    return 1;
}

int fn_8023697C(int idx) {
    if (lbl_8053AC90 == NULL) return -1;
    if (isPlayerEnabled(idx)) return fn_8024322C(lbl_8053AC90->players[idx]);
    return -1;
}

int fn_80236A18(int idx) {
    if (lbl_8053AC90 == NULL) return 1;
    if (isPlayerEnabled(idx)) return fn_80270A04(lbl_8053AC90->players[idx]);
    return 1;
}

int fn_80236AB4(int idx) {
    if (lbl_8053AC90 == NULL) return 1;
    if (isPlayerEnabled(idx)) return fn_80270A58(lbl_8053AC90->players[idx]);
    return 1;
}

int fn_80236B50(int idx) {
    if (lbl_8053AC90 == NULL) return 1;
    if (isPlayerEnabled(idx)) return fn_80270A8C(lbl_8053AC90->players[idx]);
    return 1;
}

int fn_80236BEC(int idx) {
    if (lbl_8053AC90 == NULL) return 1;
    if (isPlayerEnabled(idx)) return fn_80270C88(lbl_8053AC90->players[idx]);
    return 1;
}

void fn_80236C88(int idx) {
    if (lbl_8053AC90 == NULL) return;
    if (isPlayerEnabled(idx)) fn_8024148C(lbl_8053AC90->players[idx]);
}

int fn_80236D14(int idx) {
    if (lbl_8053AC90 == NULL) return 1;
    if (isPlayerEnabled(idx)) return fn_80241498(lbl_8053AC90->players[idx]);
    return 1;
}

void fn_80236DB0(int idx) {
    if (lbl_8053AC90 == NULL) return;
    if (isPlayerEnabled(idx)) fn_802414D0(lbl_8053AC90->players[idx]);
}

int fn_80236E3C(int idx) {
    if (lbl_8053AC90 == NULL) return 1;
    if (isPlayerEnabled(idx)) return fn_802414DC(lbl_8053AC90->players[idx]);
    return 1;
}

u8 fn_80241514(Player*, int);
u8 fn_80236ED8(int idx, int a1) {
    if (lbl_8053AC90 == NULL) return 0;
    if (!isPlayerEnabled(idx)) return 0;
    if (*(u8*)((char*)lbl_8053AAF8 + 0x7f)) {
        for (int i = 0; i < 4; i++) {
            if (isPlayerEnabled(i) && isSamePlayerGroup(idx, i)) {
                if (!fn_80241514(lbl_8053AC90->players[i], a1)) return 0;
            }
        }
        return 1;
    }
    return fn_80241514(lbl_8053AC90->players[idx], a1);
}

int fn_80237060(int idx) {
    if (lbl_8053AC90 == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_80241544(lbl_8053AC90->players[idx]);
    return 0;
}

u8 fn_802370FC(int idx, int a1) {
    if (lbl_8053AC90 == NULL) return 0;
    if (!isPlayerEnabled(idx)) return 0;
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i) && isSamePlayerGroup(idx, i)) {
            if (!fn_8024157C(lbl_8053AC90->players[i], a1)) return 0;
        }
    }
    return 1;
}

int fn_8023725C(int idx) {
    if (lbl_8053AC90 == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_802415CC(lbl_8053AC90->players[idx]);
    return 0;
}

u8 fn_80241618(Player*, int, int);
u8 fn_802372F8(int idx, int a1, int a2) {
    if (lbl_8053AC90 == NULL) return 0;
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i) && isSamePlayerGroup(idx, i)) {
            if (!fn_80241618(lbl_8053AC90->players[i], a1, a2)) return 0;
        }
    }
    return 1;
}

int fn_802373EC(int idx) {
    if (lbl_8053AC90 == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_802416C4(lbl_8053AC90->players[idx]);
    return 0;
}

int fn_80237488(int idx, int a1) {
    if (lbl_8053AC90 == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_80247594(lbl_8053AC90->players[idx], a1);
    return 0;
}

void fn_80237524(int idx, int a1) {
    if (lbl_8053AC90 == NULL) return;
    if (isPlayerEnabled(idx)) fn_802416FC(lbl_8053AC90->players[idx], a1);
}

int fn_802375B0(int idx) {
    if (lbl_8053AC90 == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_80241794(lbl_8053AC90->players[idx]);
    return 0;
}

void fn_8023764C(int idx, int a1) {
    if (lbl_8053AC90 == NULL) return;
    if (isPlayerEnabled(idx)) fn_80241804(lbl_8053AC90->players[idx], a1);
}

int fn_802376D8(int idx) {
    if (lbl_8053AC90 == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_80241864(lbl_8053AC90->players[idx]);
    return 0;
}

int fn_80237774(int idx) {
    if (lbl_8053AC90 == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_8024189C(lbl_8053AC90->players[idx]);
    return 0;
}

int fn_80237810(int idx) {
    if (lbl_8053AC90 == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_802417CC(lbl_8053AC90->players[idx]);
    return 0;
}

int fn_802378AC(int idx, int a1) {
    if (lbl_8053AC90 == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_80271038(lbl_8053AC90->players[idx], a1);
    return 0;
}

int fn_80237948(int idx, int a1) {
    if (lbl_8053AC90 == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_80271068(lbl_8053AC90->players[idx], a1);
    return 0;
}

int fn_802379E4(int idx, int a1) {
    if (lbl_8053AC90 == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_80271098(lbl_8053AC90->players[idx], a1);
    return 0;
}

extern "C" int Player_GetFormation(Player*);
extern "C" u8 fn_80240AD4(Player*);
extern "C" u8 fn_80240AF0(Player*);
extern "C" u8 GetBusyLocked(Player*);
extern "C" u8 Player_CanRequestState(Player*, int);
extern "C" void fn_80248B9C(Player*);
extern "C" u8 lbl_80529DEC[];
static inline int p86A0(int i) {
    if (lbl_8053AC90 == NULL) return 0;
    if (!isPlayerEnabled(i)) return 0;
    return Player_GetFormation(lbl_8053AC90->players[i]);
}
static inline u8 p0AD4(int i) {
    if (lbl_8053AC90 == NULL) return 0;
    if (!isPlayerEnabled(i)) return 0;
    return fn_80240AD4(lbl_8053AC90->players[i]);
}
static inline int pF448(int i) {
    if (lbl_8053AC90 == NULL) return 0;
    if (!isPlayerEnabled(i)) return 0;
    return fn_8025F448(lbl_8053AC90->players[i]);
}
static inline u8 p0AF0(int i) {
    if (lbl_8053AC90 == NULL) return 0;
    if (!isPlayerEnabled(i)) return 0;
    return fn_80240AF0(lbl_8053AC90->players[i]);
}
static inline u8 pBusy(int i) {
    if (lbl_8053AC90 == NULL) return 0;
    if (!isPlayerEnabled(i)) return 0;
    return GetBusyLocked(lbl_8053AC90->players[i]);
}
u8 fn_80237A80(int idx) {
    if (lbl_8053AC90 == NULL) return 0;
    if (p86A0(idx) == 4 && pGet670(idx)) return 0;
    for (int i = 0; i < 4; i++) {
        if (!pIsLinked(i) && p0AD4(i)) return 0;
    }
    if ((u8)pF448(idx)) return 0;
    if (*(u8*)((char*)lbl_8053AAF8 + 0x7f) && *(int*)(lbl_80529DEC + SHARED_STAGE) == 0 && *(int*)(lbl_80529DEC + SHARED_STAGE_PART) == 0) {
        for (int i = 0; i < 4; i++) {
            if (isPlayerEnabled(i) && !p0AF0(i)) {
                if (pBusy(i)) return 0;
                if (!Player_CanRequestState(lbl_8053AC90->players[i], 0x38)) return 0;
            }
        }
        for (int j = 0; j < 4; j++) fn_80248B9C(lbl_8053AC90->players[j]);
    } else {
        for (int i = 0; i < 4; i++) {
            if (isPlayerEnabled(i) && !p0AF0(i) && isSamePlayerGroup(idx, i)) {
                if (!Player_CanRequestState(lbl_8053AC90->players[i], 0x38)) return 0;
            }
        }
        for (int j = 0; j < 4; j++) {
            if (isPlayerEnabled(j) && !p0AF0(j) && isSamePlayerGroup(idx, j)) fn_80248B9C(lbl_8053AC90->players[j]);
        }
    }
    return 1;
}

void fn_802381B8(int idx) {
    if (lbl_8053AC90 == NULL) return;
    if (isPlayerEnabled(idx)) fn_80248DB8(lbl_8053AC90->players[idx]);
}

void fn_80238244(int idx) {
    if (lbl_8053AC90 == NULL) return;
    if (isPlayerEnabled(idx)) fn_80248DCC(lbl_8053AC90->players[idx]);
}

void fn_80248E94(Player*, int);
void fn_802382D0(int idx, int a1) {
    if (lbl_8053AC90 == NULL) return;
    if (!isPlayerEnabled(idx)) return;
    if (!(*(u8*)((char*)lbl_8053AAF8 + 0x82) & (u8)(1 << idx))) return;
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i) && (idx == i || isSamePlayerGroup(idx, i))) {
            fn_80248E94(lbl_8053AC90->players[i], a1);
        }
    }
}

void* fn_80238430(int idx) {
    if (lbl_8053AC90 == NULL) return &lbl_804CF460;
    if (isPlayerEnabled(idx)) return (char*)lbl_8053AC90->players[idx] + 0x324;
    return &lbl_804CF460;
}

void fn_802384BC(int idx) {
    if (lbl_8053AC90 == NULL) return;
    if (isPlayerEnabled(idx)) fn_8024051C(lbl_8053AC90->players[idx]);
}

u8 fn_80250030(Player*, int);
static inline int countGroup(int id) {
    int last = -1;
    int n = 0;
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i) && id == getGroupId(i)) {
            if (last != -1 && last != *(int*)((char*)lbl_8053AC90->players[i] + 0x3dc)) return 0;
            n++;
            last = *(int*)((char*)lbl_8053AC90->players[i] + 0x3dc);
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
    if (lbl_8053AC90 == NULL) return 0;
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
            if (Player_TakeHit(lbl_8053AC90->players[i], target, damage, &hitFrom, action)) {
                Player_ReleaseHeld(lbl_8053AC90->players[i]);
                if (i == target) targetHit = 1;
            }
        }
    }
    for (int j = 0; j < 4; j++) {
        if (pIsLinked(j)) Player_ApplyDamage(lbl_8053AC90->players[j], damage);
    }
    return targetHit;
}

int fn_8023885C(int id) {
    if (countGroup(id) <= 0) return -1;
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i) && fn_8024FFC8(lbl_8053AC90->players[i], id)) {
            return *(int*)((char*)lbl_8053AC90->players[i] + 0x3dc);
        }
    }
    return -1;
}

int fn_80238A68(int id) {
    int last = -1;
    int n = 0;
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i) && id == getGroupId(i)) {
            if (last != -1 && last != *(int*)((char*)lbl_8053AC90->players[i] + 0x3dc)) return 0;
            n++;
            last = *(int*)((char*)lbl_8053AC90->players[i] + 0x3dc);
        }
    }
    return n;
}

int CountPlayersStandingOn(int);
int fn_80238BC4(int a1) {
    if (CountPlayersStandingOn(a1) <= 0) return -1;
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i) && fn_80250030(lbl_8053AC90->players[i], a1)) {
            return *(int*)((char*)lbl_8053AC90->players[i] + 0x3dc);
        }
    }
    return -1;
}

int fn_80238CB4(int idx) {
    if (lbl_8053AC90 == NULL) return -1;
    if (isPlayerEnabled(idx)) return fn_8024FF84(lbl_8053AC90->players[idx]);
    return -1;
}

void fn_8024FF9C(Player*, int);
void fn_80238D50(int a1) {
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i)) fn_8024FF9C(lbl_8053AC90->players[i], a1);
    }
}

void fn_8024FFB4(Player*, int);
void fn_80238E08(int a1) {
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i) && fn_80250030(lbl_8053AC90->players[i], a1)) {
            fn_8024FFB4(lbl_8053AC90->players[i], a1);
        }
    }
}

int fn_80238EDC(int idx) {
    if (lbl_8053AC90 == NULL) return -1;
    if (isPlayerEnabled(idx)) return fn_8024FF54(lbl_8053AC90->players[idx]);
    return -1;
}

int fn_80238F78(int a1) {
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i) && a1 == fn_8024FF6C(lbl_8053AC90->players[i])) return i;
    }
    return -1;
}

int fn_80239040(int a1) {
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i) && a1 == fn_8024FF84(lbl_8053AC90->players[i])) return i;
    }
    return -1;
}

u8 fn_802728AC(Player*, int, int, int);
u8 fn_80250090(Player*);
u8 fn_80250D30(Player*);
static inline int pA9F0(int i, int a) {
    if (lbl_8053AC90 == NULL) return 0;
    if (!isPlayerEnabled(i)) return 0;
    return fn_802729F0(lbl_8053AC90->players[i], a);
}
static inline u8 p0090(int i) {
    if (lbl_8053AC90 == NULL) return 0;
    if (!isPlayerEnabled(i)) return 0;
    return fn_80250090(lbl_8053AC90->players[i]);
}
static inline u8 p0D30(int i) {
    if (lbl_8053AC90 == NULL) return 0;
    if (!isPlayerEnabled(i)) return 0;
    return fn_80250D30(lbl_8053AC90->players[i]);
}
static inline int p13C8(int i) {
    if (lbl_8053AC90 == NULL) return 0;
    if (!isPlayerEnabled(i)) return 0;
    return fn_802413C8(lbl_8053AC90->players[i]);
}
// Counts the players standing on the object with handle `handle` (touching it, on the ground, not
// lifted above lbl_80540008). Returns 0 if they don't all share the same +0x3dc value.
int CountPlayersStandingOn(int handle) {
    int lastGroup = -1;
    int count = 0;
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i) && ((u8)pA9F0(i, handle) || p0090(i)) && p0D30(i) && !(u8)p13C8(i)
            && !(getPosPtr(i)[2] > lbl_80540008)) {
            if (lastGroup != -1 && lastGroup != *(int*)((char*)lbl_8053AC90->players[i] + 0x3dc)) return 0;
            count++;
            lastGroup = *(int*)((char*)lbl_8053AC90->players[i] + 0x3dc);
        }
    }
    return count;
}

int fn_80239470(int a1, int a2, int a3) {
    if (lbl_8053AC90 == NULL) return 0;
    int r = -1;
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i) && fn_802728AC(lbl_8053AC90->players[i], a1, a2, a3) && r < 0) r = i;
    }
    return r;
}

int fn_80239558(int a1, int a2, int a3) {
    if (lbl_8053AC90 == NULL) return 0;
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i) && fn_80272768(lbl_8053AC90->players[i], a1, a2, a3)) return i;
    }
    return -1;
}

u8 fn_80239638(int a1) {
    if (lbl_8053AC90 == NULL) return 0;
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i) && (u8)fn_802729F0(lbl_8053AC90->players[i], a1)) return 1;
    }
    return 0;
}

int fn_80239718(int idx, int a1) {
    if (lbl_8053AC90 == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_802729F0(lbl_8053AC90->players[idx], a1);
    return 0;
}

void fn_802397B4(int a1, int a2, int a3) {
    if (lbl_8053AC90 == NULL) return;
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i)) fn_80272C20(lbl_8053AC90->players[i], a1, a2, a3);
    }
}

int fn_80239878(int idx, int a1, int a2, int a3) {
    if (lbl_8053AC90 == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_80272C20(lbl_8053AC90->players[idx], a1, a2, a3);
    return 0;
}

void fn_80239914(int a1, int a2, int a3) {
    if (lbl_8053AC90 == NULL) return;
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i)) fn_80272DCC(lbl_8053AC90->players[i], a1, a2, a3);
    }
}

int fn_802399D8(int idx, int a1, int a2, int a3) {
    if (lbl_8053AC90 == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_80272DCC(lbl_8053AC90->players[idx], a1, a2, a3);
    return 0;
}

int fn_80239A74(int a1, int a2, int a3, int a4, int a5) {
    if (lbl_8053AC90 == NULL) return -1;
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i) && (u8)fn_80272224(lbl_8053AC90->players[i], a1, a2, a3, a4, a5)) return i;
    }
    return -1;
}

int fn_80239B64(int idx, int a1, int a2, int a3, int a4, int a5) {
    if (lbl_8053AC90 == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_80272224(lbl_8053AC90->players[idx], a1, a2, a3, a4, a5);
    return 0;
}

int fn_80239C00(int idx, int a1, int a2) {
    if (lbl_8053AC90 == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_80272E98(lbl_8053AC90->players[idx], a1, a2);
    return 0;
}

int fn_80239C9C(int idx, int a1, int a2) {
    if (lbl_8053AC90 == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_802724E0(lbl_8053AC90->players[idx], a1, a2);
    return 0;
}

static inline int checkA(int idx) {
    if (lbl_8053AC90 == NULL) return 1;
    if (!isPlayerEnabled(idx)) return 1;
    return fn_80270A58(lbl_8053AC90->players[idx]);
}
static inline int checkB(int idx) {
    if (lbl_8053AC90 == NULL) return 1;
    if (!isPlayerEnabled(idx)) return 1;
    return fn_80270A8C(lbl_8053AC90->players[idx]);
}
u8 fn_80239D38() {
    if (lbl_8053AC90 == NULL) return 0;
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i) && (*(u8*)((char*)lbl_8053AAF8 + 0x82) & (u8)(1 << i))) {
            if ((u8)checkA(i)) return 0;
            if (!(u8)checkB(i)) return 0;
        }
    }
    return 1;
}

bool fn_80239F10() {
    if (lbl_8053AC90 == NULL) return 0;
    if (*(u8*)((char*)lbl_8053AAF8 + 0x7f)) return 0;
    int n = 0;
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i) && (*(u8*)((char*)lbl_8053AAF8 + 0x82) & (u8)(1 << i))) {
            if (pGet454(i)) return 0;
            if (pGetCE8(i)) return 0;
            if (!(u8)pGetA04(i)) n++;
        }
    }
    return n <= 1;
}

int fn_8023A1A4(int idx) {
    if (lbl_8053AC90 == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_8026FC20(lbl_8053AC90->players[idx]);
    return 0;
}

int fn_8023A240() {
    if (lbl_8053AC90 == NULL) return -1;
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i)) {
            int h = Player_GetLinkedHandleOrInvalid(lbl_8053AC90->players[i]);
            if (h >= 0) return h;
        }
    }
    return -1;
}

u8 fn_8023A30C() {
    if (lbl_8053AC90 == NULL) return 0;
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i) && (u8)Player_HasAnyStatusFlagSet(lbl_8053AC90->players[i])) return 1;
    }
    return 0;
}

int fn_8023A3DC(int idx) {
    if (lbl_8053AC90 == NULL) return 0;
    if (isPlayerEnabled(idx)) return Player_CheckField_0xc9c(lbl_8053AC90->players[idx]);
    return 0;
}

void* Player_GetModeSubPtr_0xb9a(Player*);
void* fn_8023A478(int idx) {
    if (lbl_8053AC90 == NULL) return &lbl_804CF460;
    if (isPlayerEnabled(idx)) return Player_GetModeSubPtr_0xb9a(lbl_8053AC90->players[idx]);
    return &lbl_804CF460;
}

int fn_8023A51C(int idx) {
    if (lbl_8053AC90 == NULL) return 0;
    if (isPlayerEnabled(idx)) return Player_HasAnyStatusFlagSet(lbl_8053AC90->players[idx]);
    return 0;
}

int fn_8023A5B8(int idx) {
    if (lbl_8053AC90 == NULL) return 0;
    if (isPlayerEnabled(idx)) return Player_GetField_0xb9b(lbl_8053AC90->players[idx]);
    return 0;
}

void fn_8023A654(int idx) {
    if (lbl_8053AC90 == NULL) return;
    if (isPlayerEnabled(idx)) *(u8*)((char*)lbl_8053AC90->players[idx] + 0xb9f) = 1;
}

int fn_8023A6CC(int a1, int a2) {
    if (lbl_8053AC90 == NULL) return -1;
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i) && fn_80256C74(lbl_8053AC90->players[i], a1, a2)) return i;
    }
    return -1;
}

int fn_8023A7BC(int a1, int a2, int a3) {
    if (lbl_8053AC90 == NULL) return -1;
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i) && fn_80273FB8(lbl_8053AC90->players[i], a1, a2, a3)) return i;
    }
    return -1;
}

int fn_8023A89C(int a1, int a2, int a3) {
    if (lbl_8053AC90 == NULL) return -1;
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i) && fn_80256DCC(lbl_8053AC90->players[i], a1, a2, a3)) return i;
    }
    return -1;
}

u8 fn_8023A97C(int idx, int a1, int a2, int a3) {
    if (lbl_8053AC90 == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_80256DCC(lbl_8053AC90->players[idx], a1, a2, a3);
    return 0;
}

int fn_8023AA18(int a1, int a2, int a3) {
    if (lbl_8053AC90 == NULL) return -1;
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i) && fn_80256F44(lbl_8053AC90->players[i], a1, a2, a3)) return i;
    }
    return -1;
}

u8 fn_8023AAF8(int idx, int a1, int a2, int a3) {
    if (lbl_8053AC90 == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_80256F44(lbl_8053AC90->players[idx], a1, a2, a3);
    return 0;
}

int fn_8023AB94(int a1, int a2, int a3) {
    if (lbl_8053AC90 == NULL) return -1;
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i) && Player_FindAttackBoxOverlap(lbl_8053AC90->players[i], a1, a2, a3)) return i;
    }
    return -1;
}

int FindPlayerTouchingBox(int a1, int a2, int a3) {
    if (lbl_8053AC90 == NULL) return -1;
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i) && fn_802574CC(lbl_8053AC90->players[i], a1, a2, a3)) return i;
    }
    return -1;
}

u8 fn_802575B8(Player*, int, int, int);
int fn_8023AD54(int a1, int a2, int a3) {
    int r = -1;
    if (lbl_8053AC90 == NULL) return -1;
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i) && fn_802575B8(lbl_8053AC90->players[i], a1, a2, a3)) r = i;
    }
    return r;
}

u8 fn_802576CC(Player*, int, int, int);
int fn_8023AE34(int a1, int a2, int a3) {
    int r = -1;
    if (lbl_8053AC90 == NULL) return -1;
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i) && fn_802576CC(lbl_8053AC90->players[i], a1, a2, a3)) r = i;
    }
    return r;
}

int fn_8023AF14(int a1, int a2, int a3, f32 f) {
    if (lbl_8053AC90 == NULL) return -1;
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i) && (u8)fn_802730D8(lbl_8053AC90->players[i], a1, a2, a3, f)) return i;
    }
    return -1;
}

int fn_8023B004(int a1, int a2) {
    if (lbl_8053AC90 == NULL) return -1;
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i) && fn_802732C4(lbl_8053AC90->players[i], a1, a2)) return i;
    }
    return -1;
}

int fn_8023B0F4(int idx, int a1, int a2, int a3, f32 f) {
    if (lbl_8053AC90 == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_802730D8(lbl_8053AC90->players[idx], a1, a2, a3, f);
    return 0;
}

u8 fn_8023B190(int idx, int a1, int a2) {
    if (lbl_8053AC90 == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_802732C4(lbl_8053AC90->players[idx], a1, a2);
    return 0;
}

int GetPlayerActorHandle(int idx) {
    if (lbl_8053AC90 == NULL) return -1;
    if (isPlayerEnabled(idx)) return *(int*)((char*)lbl_8053AC90->players[idx] + 0xb18);
    return -1;
}

int fn_8023B2B0(int idx) {
    if (lbl_8053AC90 == NULL) return -1;
    if (!isPlayerEnabled(idx)) return -1;
    char* p = (char*)lbl_8053AC90->players[idx];
    int k = *(int*)(p + 0xb7c);
    if (k < 0 || k >= 3) return -1;
    return ((int*)(p + 0xb00))[k];
}

int fn_8023B358(int idx) {
    if (lbl_8053AC90 == NULL) return -1;
    if (!isPlayerEnabled(idx)) return -1;
    char* p = (char*)lbl_8053AC90->players[idx];
    int k = *(int*)(p + 0xb80);
    if (k < 0 || k >= 3) return -1;
    return ((int*)(p + 0xb0c))[k];
}

u8 fn_8023B400(int idx) {
    if (lbl_8053AC90 == NULL) return 0;
    if (isPlayerEnabled(idx)) return *(u8*)((char*)lbl_8053AC90->players[idx] + 0xb78);
    return 0;
}

int fn_8023B484(int idx) {
    if (lbl_8053AC90 == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_802577E0(lbl_8053AC90->players[idx]);
    return 0;
}

int fn_8023B520(int idx) {
    if (lbl_8053AC90 == NULL) return 0;
    if (!isPlayerEnabled(idx)) return 0;
    if (*(u8*)((char*)lbl_8053AC90->players[idx] + 0xb9b) != 0) return 0x10;
    return 8;
}

int fn_8023B5B4(int idx) {
    if (lbl_8053AC90 == NULL) return 0;
    return isPlayerEnabled(idx) ? 4 : 0;
}

int fn_8023B630(int idx) {
    if (lbl_8053AC90 == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_80272184(lbl_8053AC90->players[idx]);
    return 0;
}

int fn_8023B6CC(int idx) {
    if (lbl_8053AC90 == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_802721A8(lbl_8053AC90->players[idx]);
    return 0;
}

int fn_8023B768(int a1, int a2, int a3) {
    if (lbl_8053AC90 == NULL) return -1;
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i) && fn_80273518(lbl_8053AC90->players[i], a1, a2, a3)) return i;
    }
    return -1;
}

u8 fn_8023B848(int idx, int a1, int a2, int a3) {
    if (lbl_8053AC90 == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_80273518(lbl_8053AC90->players[idx], a1, a2, a3);
    return 0;
}

int fn_8023B8E4(int a1, int a2, int a3, int a4) {
    if (lbl_8053AC90 == NULL) return -1;
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i) && fn_80274238(lbl_8053AC90->players[i], a1, a2, a3, a4)) return i;
    }
    return -1;
}

u8 fn_8023B9CC(int idx, int a1, int a2, int a3, int a4) {
    if (lbl_8053AC90 == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_80274238(lbl_8053AC90->players[idx], a1, a2, a3, a4);
    return 0;
}

int fn_8023BA68(int a1, int a2, int a3, int a4) {
    if (lbl_8053AC90 == NULL) return -1;
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i) && fn_80273C30(lbl_8053AC90->players[i], a1, a2, a3, a4)) return i;
    }
    return -1;
}

int fn_8023BB50(int a1, int a2, int a3, int a4) {
    if (lbl_8053AC90 == NULL) return -1;
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i) && fn_80273D44(lbl_8053AC90->players[i], a1, a2, a3, a4)) return i;
    }
    return -1;
}

int fn_8023BC38(int idx) {
    if (lbl_8053AC90 == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_8023FC2C(lbl_8053AC90->players[idx]);
    return 0;
}

int fn_8023BCD4(int idx) {
    if (lbl_8053AC90 == NULL) return 255;
    if (isPlayerEnabled(idx)) return Player_GetDrawAlpha(lbl_8053AC90->players[idx]);
    return 255;
}

int fn_8023BD70(int idx) {
    if (lbl_8053AC90 == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_8023FF50(lbl_8053AC90->players[idx]);
    return 0;
}

int fn_8023BE0C(int idx) {
    if (lbl_8053AC90 == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_8023FF88(lbl_8053AC90->players[idx]);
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
    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    if (!isPlayerEnabled(playerIndex)) {
        return 0;
    }
    if (pIsLinked(playerIndex)) {
        playerIndex = pLinkTarget(playerIndex);
        if (lbl_8053AC90 == NULL) {
            return 0;
        }
        if (!isPlayerEnabled(playerIndex)) {
            return 0;
        }
        if (isLinked2(playerIndex)) {
            playerIndex = linkTarget2(playerIndex);
            if (lbl_8053AC90 == NULL) {
                return 0;
            }
            if (!isEnabled2(playerIndex)) {
                return 0;
            }
            if (isLinked3(playerIndex)) {
                playerIndex = linkTarget3(playerIndex);
                if (lbl_8053AC90 == NULL) {
                    return 0;
                }
                if (!Player_IsEnabled(playerIndex)) {
                    return 0;
                }
                if (IsPlayerLinked(playerIndex)) {
                    return fn_8023BEA8(GetPlayerLinkTargetIndex(playerIndex));
                }
                return fn_80247B9C(lbl_8053AC90->players[playerIndex]);
            }
            return fn_80247B9C(lbl_8053AC90->players[playerIndex]);
        }
        return fn_80247B9C(lbl_8053AC90->players[playerIndex]);
    }
    return fn_80247B9C(lbl_8053AC90->players[playerIndex]);
}

// Follows enabled players' links to read the timer from the player that owns it.
int fn_8023C36C(int playerIndex) {
    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    if (!isPlayerEnabled(playerIndex)) {
        return 0;
    }
    if (pIsLinked(playerIndex)) {
        playerIndex = pLinkTarget(playerIndex);
        if (lbl_8053AC90 == NULL) {
            return 0;
        }
        if (!isPlayerEnabled(playerIndex)) {
            return 0;
        }
        if (isLinked2(playerIndex)) {
            playerIndex = linkTarget2(playerIndex);
            if (lbl_8053AC90 == NULL) {
                return 0;
            }
            if (!isEnabled2(playerIndex)) {
                return 0;
            }
            if (isLinked3(playerIndex)) {
                playerIndex = linkTarget3(playerIndex);
                if (lbl_8053AC90 == NULL) {
                    return 0;
                }
                if (!Player_IsEnabled(playerIndex)) {
                    return 0;
                }
                if (IsPlayerLinked(playerIndex)) {
                    return fn_8023C36C(GetPlayerLinkTargetIndex(playerIndex));
                }
                return fn_80247BD4(lbl_8053AC90->players[playerIndex]);
            }
            return fn_80247BD4(lbl_8053AC90->players[playerIndex]);
        }
        return fn_80247BD4(lbl_8053AC90->players[playerIndex]);
    }
    return fn_80247BD4(lbl_8053AC90->players[playerIndex]);
}

int fn_8023C830(int idx) {
    if (lbl_8053AC90 == NULL) return 0;
    if (!isPlayerEnabled(idx)) return 0;
    if (pGet670(idx)) return 0;
    if (pIsLinked(idx)) return Player_StartTimedState(lbl_8053AC90->players[pLinkTarget(idx)]);
    return Player_StartTimedState(lbl_8053AC90->players[idx]);
}

int GetPlayerDrawLayer(int idx) {
    if (lbl_8053AC90 == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_8024EE14(lbl_8053AC90->players[idx]);
    return 0;
}

int GetPlayerDrawSubLayer(int idx) {
    if (lbl_8053AC90 == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_8024EE0C(lbl_8053AC90->players[idx]);
    return 0;
}

int fn_8023CBC0(int idx) {
    if (lbl_8053AC90 == NULL) return 289;
    if (isPlayerEnabled(idx)) return fn_8024EE1C(lbl_8053AC90->players[idx]);
    return 289;
}

void SetPlayerScreenShakeY(int idx, int a1) {
    if (lbl_8053AC90 == NULL) return;
    if (isPlayerEnabled(idx)) Fairy_SetSubField_0x29c(lbl_8053AC90->players[idx], a1);
}

void SetPlayerScreenShakeX(int idx, int a1) {
    if (lbl_8053AC90 == NULL) return;
    if (isPlayerEnabled(idx)) Fairy_SetSubField_0x298(lbl_8053AC90->players[idx], a1);
}

int fn_8023CD74(int idx) {
    if (lbl_8053AC90 == NULL) return 0;
    if (isPlayerEnabled(idx)) return Fairy_GetSubField_0x294(lbl_8053AC90->players[idx]);
    return 0;
}

int fn_8023CE10(int idx) {
    if (lbl_8053AC90 == NULL) return 0;
    if (isPlayerEnabled(idx)) return Fairy_GetSubField_0x290(lbl_8053AC90->players[idx]);
    return 0;
}

// Screen Y of player `player` on player `viewer`'s screen: the player's height
// on the ground (y - z) relative to its room's origin (TV rooms 0-7 or GBA rooms)
// minus the viewer's vertical scroll. 0xe0 means off screen.
u16 GetPlayerScreenY(int player, int viewer) {
    if (lbl_8053AC90 == NULL) return 0;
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
    if (lbl_8053AC90 == NULL) return 0;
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
    if (lbl_8053AC90 == NULL) return 0xe0;
    if (!isPlayerEnabled(idx)) return 0xe0;
    int d = (int)(pos.y - pos.z) - getFairy294(idx);
    if (d >= -0x20 && d < 0xe0) return d;
    return 0xe0;
}

// Screen Y on player `viewer`'s screen of player `player`'s position plus its offset
// vector (fn_8024E018). 0xe0 means off screen or no such player.
u16 GetPlayerOffsetScreenY(int player, int viewer) {
    if (lbl_8053AC90 == NULL) return 0xe0;
    if (!isPlayerEnabled(player)) return 0xe0;
    if (!isPlayerEnabled(viewer)) return 0xe0;
    return GetWorldPosScreenY(*(JGeometry::TVec3<f32>*)getPosPtr(player) + *getOffsPtr(player), viewer);
}

u16 GetWorldPosScreenX(const JGeometry::TVec3<f32>& pos, int idx) {
    if (lbl_8053AC90 == NULL) return 0x180;
    if (!isPlayerEnabled(idx)) return 0x180;
    int d = (int)pos.x - getFairy290(idx);
    if (d >= -0x40 && d < 0x140) return d;
    return 0x180;
}

// Screen X on player `viewer`'s screen of player `player`'s position plus its offset
// vector (fn_8024E018). 0x180 means off screen or no such player.
u16 GetPlayerOffsetScreenX(int player, int viewer) {
    if (lbl_8053AC90 == NULL) return 0x180;
    if (!isPlayerEnabled(player)) return 0x180;
    if (!isPlayerEnabled(viewer)) return 0x180;
    return GetWorldPosScreenX(*(JGeometry::TVec3<f32>*)getPosPtr(player) + *getOffsPtr(player), viewer);
}

int GetPlayerRoom(int idx) {
    if (lbl_8053AC90 == NULL) return 0;
    if (isPlayerEnabled(idx)) return *(int*)((char*)lbl_8053AC90->players[idx] + 0x3b4);
    return 0;
}

void fn_8023DEDC(int idx, int a1) {
    if (lbl_8053AC90 == NULL) return;
    if (isPlayerEnabled(idx)) fn_80252BD0(lbl_8053AC90->players[idx], a1);
}

void Player_ApplyPlatformMove(int idx, int a1) {
    if (lbl_8053AC90 == NULL) return;
    if (isPlayerEnabled(idx)) fn_80252CF0(lbl_8053AC90->players[idx], a1);
}

void fn_8023DFF4(int idx, int a1) {
    if (lbl_8053AC90 == NULL) return;
    if (isPlayerEnabled(idx)) fn_80252F14(lbl_8053AC90->players[idx], a1);
}

void fn_8023E080(int idx, int a1) {
    if (lbl_8053AC90 == NULL) return;
    if (isPlayerEnabled(idx)) Fairy_SetField_0xd28(lbl_8053AC90->players[idx], a1);
}

int fn_8023E10C(int idx) {
    if (lbl_8053AC90 == NULL) return 0;
    if (isPlayerEnabled(idx)) return *(int*)((char*)lbl_8053AC90->players[idx] + 0xce4);
    return 0;
}

int fn_8023E190(int idx) {
    if (lbl_8053AC90 == NULL) return 0;
    if (isPlayerEnabled(idx)) return *(int*)((char*)lbl_8053AC90->players[idx] + 0xce0);
    return 0;
}

void* fn_8023E214(int idx) {
    if (lbl_8053AC90 == NULL) return &lbl_804CF460;
    if (isPlayerEnabled(idx)) return (char*)lbl_8053AC90->players[idx] + 0xcd4;
    return &lbl_804CF460;
}

void* fn_8023E2A0(int idx) {
    if (lbl_8053AC90 == NULL) return &lbl_804CF460;
    if (isPlayerEnabled(idx)) return (char*)lbl_8053AC90->players[idx] + 0xcc8;
    return &lbl_804CF460;
}

void* fn_8023E32C(int idx) {
    if (lbl_8053AC90 == NULL) return &lbl_804CF460;
    if (isPlayerEnabled(idx)) return (char*)lbl_8053AC90->players[idx] + 0xcb0;
    return &lbl_804CF460;
}

void* fn_8024C378(Player*);
void* fn_8023E3B8(int idx) {
    if (lbl_8053AC90 == NULL) return &lbl_804CF460;
    if (isPlayerEnabled(idx)) return fn_8024C378(lbl_8053AC90->players[idx]);
    return &lbl_804CF460;
}

struct PlayerB { u8 pad[0x284]; u8 a284[8]; };
u8 fn_8023E45C(int idx, int j) {
    if (lbl_8053AC90 == NULL) return 0;
    if (isPlayerEnabled(idx)) {
        PlayerB* p = (PlayerB*)lbl_8053AC90->players[idx];
        return p->a284[j];
    }
    return 0;
}

void* fn_8023E4E4(int idx, int j) {
    if (lbl_8053AC90 == NULL) return &lbl_804CF460;
    if (isPlayerEnabled(idx)) return (char*)lbl_8053AC90->players[idx] + 0x38 + j * 0xc;
    return &lbl_804CF460;
}

void* fn_8023E578(int idx) {
    if (lbl_8053AC90 == NULL) return &lbl_804CF460;
    if (isPlayerEnabled(idx)) return (char*)lbl_8053AC90->players[idx] + 0x14;
    return &lbl_804CF460;
}

void* fn_8023E604(int idx) {
    if (lbl_8053AC90 == NULL) return &lbl_804CF460;
    if (isPlayerEnabled(idx)) return (char*)lbl_8053AC90->players[idx] + 0x2c4;
    return &lbl_804CF460;
}

void fn_8023E690(int idx, const f32* v) {
    if (lbl_8053AC90 == NULL) return;
    if (isPlayerEnabled(idx)) {
        f32 z = v[2];
        f32 y = v[1];
        f32 x = v[0];
        f32* p = (f32*)lbl_8053AC90->players[idx];
        p[2] = x; p[3] = y; p[4] = z;
        p[11] = x; p[12] = y; p[13] = z;
    }
}

void* GetPlayerPosition(int idx) {
    if (lbl_8053AC90 == NULL) return &lbl_804CF460;
    if (isPlayerEnabled(idx)) return (char*)lbl_8053AC90->players[idx] + 0x8;
    return &lbl_804CF460;
}

void* fn_8024145C(Player*);
void* GetPlayerPos(int idx) {
    if (lbl_8053AC90 == NULL) return &lbl_804CF460;
    if (isPlayerEnabled(idx)) return fn_8024145C(lbl_8053AC90->players[idx]);
    return &lbl_804CF460;
}

int fn_8023E854(int idx) {
    if (lbl_8053AC90 == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_8024F5E4(lbl_8053AC90->players[idx]);
    return 0;
}

int fn_8023E8F0(int idx) {
    if (lbl_8053AC90 == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_8025F2CC(lbl_8053AC90->players[idx]);
    return 0;
}

int fn_8023E98C(int idx) {
    if (lbl_8053AC90 == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_8025F418(lbl_8053AC90->players[idx]);
    return 0;
}

int Player_IsBeingCarried(int idx) {
    if (lbl_8053AC90 == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_8025F448(lbl_8053AC90->players[idx]);
    return 0;
}

u8 fn_8025F484(Player*);
u8 fn_8023EAC4(int idx) {
    if (lbl_8053AC90 == NULL) return 0;
    for (int i = 0; i < 4; i++) {
        if (isPlayerEnabled(i) && isSamePlayerGroup(idx, i) && fn_8025F484(lbl_8053AC90->players[i])) return 1;
    }
    return 0;
}

int fn_8023EBB8(int idx) {
    if (lbl_8053AC90 == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_8025F500(lbl_8053AC90->players[idx]);
    return 0;
}

int fn_8023EC54(int idx) {
    if (lbl_8053AC90 == NULL) return -1;
    if (isPlayerEnabled(idx)) return fn_8025F534(lbl_8053AC90->players[idx]);
    return -1;
}

int fn_8023ECF0(int idx) {
    if (lbl_8053AC90 == NULL) return -1;
    if (isPlayerEnabled(idx)) return fn_8025F55C(lbl_8053AC90->players[idx]);
    return -1;
}

int fn_8023ED8C(int idx) {
    if (lbl_8053AC90 == NULL) return 0;
    if (isPlayerEnabled(idx)) return fn_8025F590(lbl_8053AC90->players[idx]);
    return 0;
}

void fn_8023EE28(int idx) {
    if (lbl_8053AC90 == NULL) return;
    if (isPlayerEnabled(idx)) fn_8025F5CC(lbl_8053AC90->players[idx]);
}

int GetPlayerCarriedType(int idx) {
    if (lbl_8053AC90 == NULL) return 0;
    if (isPlayerEnabled(idx)) return Player_GetCarriedType(lbl_8053AC90->players[idx]);
    return 0;
}

int GetPlayerCarriedHandle(int idx) {
    if (lbl_8053AC90 == NULL) return 0;
    if (isPlayerEnabled(idx)) return Player_GetCarriedHandle(lbl_8053AC90->players[idx]);
    return 0;
}

int IsPlayerCarrying(int idx) {
    if (lbl_8053AC90 == NULL) return 0;
    if (isPlayerEnabled(idx)) return Player_IsCarrying(lbl_8053AC90->players[idx]);
    return 0;
}

struct GameRng { u8 pad[GAME_RNG_SEED]; u32 seed; };
extern const f32 lbl_8054001C;
extern const f32 lbl_8054002C;
void fn_8023F088() {
    if (lbl_8053AC90 == NULL) return;
    for (int i = 0; i < 4; i++) {
        GameRng* g = (GameRng*)lbl_8053AAF8;
        g->seed = g->seed * 0x19660d + 0x3c6ef35f;
        union { f32 f; u32 s; } u;
        u.s = (g->seed >> 9) | 0x3f800000;
        int r = (int)(lbl_8054002C * (u.f - lbl_8054001C));
        if (r >= 4) r = 3;
        JGeometry::TVec3<f32> tmp = lbl_8053AC90->pos[i];
        lbl_8053AC90->pos[i] = lbl_8053AC90->pos[r];
        lbl_8053AC90->pos[r] = tmp;
    }
    for (int j = 0; j < 4; j++) {
        fn_80252F80(lbl_8053AC90->players[j], lbl_8053AC90->pos[j], lbl_8053AC90->a44[j], lbl_8053AC90->a54[j], lbl_8053AC90->a64[j]);
    }
}

void fn_8023F1D4(int idx, const JGeometry::TVec3<f32>& v, int a, int b, u8 c) {
    fn_80252F80(lbl_8053AC90->players[idx], v, a, b, c);
    lbl_8053AC90->pos[idx] = v;
    lbl_8053AC90->a44[idx] = a;
    lbl_8053AC90->a54[idx] = b;
    lbl_8053AC90->a64[idx] = c;
}

u8 Player_IsEnabled(int idx) {
    return isPlayerEnabled(idx);
}

void fn_80264998(Player*);
void fn_8023F2BC() {
    int i;
    for (i = 3; i >= 0; i--) {
        if (!(*(u8*)((char*)lbl_8053AAF8 + 0x82) & (u8)(1 << i))) fn_80264998(getPlayer(i));
    }
    for (i = 3; i >= 0; i--) {
        if (*(u8*)((char*)lbl_8053AAF8 + 0x82) & (u8)(1 << i)) fn_80264998(getPlayer(i));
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
    if (*(u8*)((char*)lbl_8053AAF8 + 0x94) == 1) return;
    for (int i = 0; i < 4; i++) Player_Update(getPlayer(i));
    for (int i = 0; i < 4; i++) {
        *((u8*)getPlayer(i) + 0x434) = 0;
        *((u8*)getPlayer(i) + 0x435) = 0;
    }
    Players_CheckPlayerCollisions();
    if (*(u8*)((char*)lbl_8053AAF8 + 0x7f)) fn_80231DE4();
    for (int i = 0; i < 4; i++) EmptyHook_80252FBC(getPlayer(i));
    if (lbl_8053AC90 == NULL) return;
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
extern int lbl_8053A190;
void fn_8023F78C() {
    for (int i = 0; i < 4; i++) fn_80254744(getPlayer(i));
    lbl_8053A190 = -1;
}


PlayerMgr::~PlayerMgr() {
    fn_8045815C(gSoundMgr, 0);
    for (int i = 0; i < 4; i++) {
        if (players[i]) delete players[i];
    }
    lbl_8053AC90 = NULL;
}

PlayerMgr::PlayerMgr() {
    lbl_8053AC90 = this;
    for (int i = 0; i < 4; i++) players[i] = new Player(i);
    a68 = 0;
    a6c[0] = 0; a6c[1] = 0; a6c[2] = 0; a6c[3] = 0;
    a6c[4] = 0; a6c[5] = 0; a6c[6] = 0; a6c[7] = 0;
    fn_8045815C(gSoundMgr, 0);
}

u8 Player_GetCapabilityFlag(Player* p) {
    return *(u8*)((char*)p + 0xcac);
}


BOOL fn_8023F98C(GameState* g, int i) {
    return (*(u8*)((char*)g + 0x82) & (u8)(1 << i)) != 0;
}

GameState* fn_8023F9B0() {
    return lbl_8053AAF8;
}


}
#include "JSystem/JAudio/JASFakeMatchFSA.h"
