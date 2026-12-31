// WPCN_80130FAC: .text 0x80130FAC-0x80131D98 (actor WPCN)
// Function bodies adapted from EverydaySimpleDev/FSA-Decomp (CC0).
#include "types.h"
#include "Game/Wpcn.h"

// ---- from Game/fn_80131A70_dtor.cpp

extern "C" void __dt__5ActorFv(void* this_, int flag);
#ifndef dtor_80084580
#define dtor_80084580(p) (::operator delete(p))
#endif
extern void* lbl_8049EAE0[];
extern void* lbl_8049CC34[];

extern "C" void* fn_80131A70(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        char* p = (char*)this_;
        *(void**)p = lbl_8049EAE0;
        if (p + 0x230 != 0) {
            if (p + 0x254 != 0) {
                *(void**)(p + 0x254) = lbl_8049CC34;
            }
        }
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            dtor_80084580(this_);
        }
    }
    return this_;
}

// ---- ctor

extern "C" void __ct__5ActorFv(void*);
extern "C" void fn_801D267C(void*);
extern const f32 lbl_8053CCA0;

extern "C" char* fn_80131AF0(char* p) {
    __ct__5ActorFv(p);
    *(void**)p = lbl_8049EAE0;
    fn_801D267C(p + 0x230);
    *(s32*)(p + 0x268) = 0;
    *(s32*)(p + 0x26c) = -1;
    *(s32*)(p + 0x270) = 0;
    *(s32*)(p + 0x274) = 0;
    *(s32*)(p + 0x278) = 0;
    *(f32*)(p + 0x27c) = lbl_8053CCA0;
    *(f32*)(p + 0x280) = lbl_8053CCA0;
    *(f32*)(p + 0x284) = lbl_8053CCA0;
    *(f32*)(p + 0x288) = lbl_8053CCA0;
    *(f32*)(p + 0x28c) = lbl_8053CCA0;
    *(f32*)(p + 0x290) = lbl_8053CCA0;
    *(f32*)(p + 0x294) = lbl_8053CCA0;
    *(f32*)(p + 0x298) = lbl_8053CCA0;
    return p;
}

extern "C" void AnmSeqCtrl_SetSequenceTable(void*, const char*, int);
extern "C" void AnmSeqCtrl_SetSeq(void*, int, int, int);
extern "C" void AnmSeqCtrl_SetFrame(void*, f32);
extern const f32 lbl_8053CCE8;
extern const f32 lbl_8053CCD8;
extern const f32 lbl_8053CCEC;
extern char lbl_80539F48[8];

extern "C" void fn_80131984(char* p) {
    *(s32*)(p + 0x274) = (*(u32*)(p + 0x90) >> 8) & 0xFF;
    *(s32*)(p + 0x270) = (*(u32*)(p + 0x90) >> 16) & 0xFF;
    *(f32*)(p + 0x60) = lbl_8053CCE8;
    *(f32*)(p + 0x64) = lbl_8053CCE8;
    *(f32*)(p + 0x68) = lbl_8053CCD8;
    *(f32*)(p + 0x6c) = lbl_8053CCEC;
    *(f32*)(p + 0x70) = *(f32*)(p + 0x60);
    *(f32*)(p + 0x74) = *(f32*)(p + 0x64);
    *(f32*)(p + 0x78) = *(f32*)(p + 0x68);
    *(f32*)(p + 0x7c) = *(f32*)(p + 0x6c);
    *(f32*)(p + 0x80) = lbl_8053CCA0;
    *(f32*)(p + 0x84) = lbl_8053CCA0;
    *(f32*)(p + 0x88) = lbl_8053CCA0;
    *(f32*)(p + 0x8c) = lbl_8053CCA0;
    *(s32*)(p + 0x108) = 0;
    *(s32*)(p + 0xb0) = 0x50303;
    AnmSeqCtrl_SetSequenceTable(p + 0x230, lbl_80539F48, 1);
    AnmSeqCtrl_SetSeq(p + 0x230, 0, 2, 0);
    AnmSeqCtrl_SetFrame(p + 0x230, lbl_8053CCA0);
    *(f32*)(p + 0x284) = *(f32*)(p + 0xc);
    *(f32*)(p + 0x288) = *(f32*)(p + 0x10);
    *(f32*)(p + 0x28c) = *(f32*)(p + 0x14);
}

struct WpcnDrawKey {
    s32 a, b;
    WpcnDrawKey() { a = -1; b = -1; }
};
struct WpcnDrawParam {
    u8 map[16];      // 0x00
    WpcnDrawKey key; // 0x10
    void* c;         // 0x18
    u8 palette;      // 0x1c
    u8 color;        // 0x1d
    u8 f1e, f1f, f20, f21, f22, f23, f24, f25, f26;
    s32 blend;       // 0x28
    u8 f2c, f2d, f2e;
    s32 g;           // 0x30
    s32 h;           // 0x34
    s32 i;           // 0x38

    WpcnDrawParam() {
        for (u8 n = 0; n < 16; n++) {
            map[n] = n;
        }
        key.a = -1;
        key.b = 0;
        c = 0;
        palette = 0;
        color = 0;
        f1e = 0;
        f1f = 1;
        f20 = 1;
        f21 = 0;
        f22 = 0;
        f23 = 0;
        f24 = 0;
        f25 = 0;
        f26 = 1;
        blend = 3;
        f2c = 1;
        f2d = 0;
        f2e = 0;
        g = -1;
        h = 0;
        i = 2;
    }
};
extern const char lbl_8046513C[];
extern const f32 lbl_8053CCC0;
extern const f32 lbl_8053CCA8;
extern "C" void Actor_DrawSobSprite(void* this_, const char* name, void* id, WpcnDrawParam* param, s32 a, s32 b, s32 c, f32 s0, f32 s1);

extern "C" void fn_8013123C(char* p) {
    WpcnDrawParam param;
    f32 m[3][4];
    param.color = 1;
    f32 one = lbl_8053CCC0;
    f32 zero = lbl_8053CCA0;
    m[0][3] = zero;
    m[1][3] = zero;
    m[2][3] = zero;
    m[0][0] = one;
    m[0][1] = zero;
    m[0][2] = zero;
    m[1][0] = zero;
    m[1][1] = one;
    m[1][2] = zero;
    m[2][0] = zero;
    m[2][1] = zero;
    m[2][2] = one;
    param.c = m;
    Actor_DrawSobSprite(p, lbl_8046513C, *(char**)(p + 0x240) + 0x14c, &param, 0x407, 1, 0, lbl_8053CCA8, lbl_8053CCA8);
}

#include "JSystem/JGeometry/Vec.h"
typedef JGeometry::TVec3<f32> WpcnVec;
extern const f32 lbl_8053CCDC;
extern const f32 lbl_8053CCB4;
extern const f32 lbl_8053CCE0;
extern const f32 lbl_8053CCCC;
extern char* gGameContext;
extern void* lbl_8053AD70;
extern char* gGraphicsMgr;
extern "C" void PlayPlayerSoundByIndex(s32 player, u32 id);
extern "C" void fn_80134DE4(void* game, s32 a, s32 b);
extern "C" void fn_8037AE00(void* p);
extern "C" void fn_8037AE30(void* p);
extern "C" WpcnVec* fn_8023E32C(s32 i);
extern "C" WpcnVec* GetPlayerPosition(s32 i);
extern "C" u8 fn_80230360(s32 i);
extern "C" void SetPlayerPoseAtPosition(s32 i, const WpcnVec& pos, s32 id, s32 a, s32 b, s32 c, s32 d);
extern "C" u16 fn_8023CBC0(s32 i);
extern "C" void SpriteMgr_AddWarpEffect(void* mgr, WpcnVec* pos, s32 a, s32 b, f32 c, f32 d);
extern "C" s32 SpawnParticleEffect(s32 room, void* pos, f32 scale, s32 id, s32 a, s32 b, s32 c, s32 d, s32 e);
extern "C" void Players_SetAllHoldMode(s32 i);
extern "C" void* GetAreaManager(void);
extern "C" void AreaManager_SetDestination(void* mgr, s32 a, s32 b);
extern "C" void GameContext_RequestStateChange(void* game, s32 a, s32 b);
extern "C" void Players_TryHoldAll(void);

// State 3: clears 0x278 when fn_80230360 holds for all four players, then updates each with the position at 0x290.
static inline void wpcnGatherPlayers(char* p) {
    s32 i;
    for (i = 0; i < 4; i++) {
        if (!fn_80230360(i)) {
            goto skip;
        }
    }
    *(s32*)(p + 0x278) = 0;
skip:
    for (i = 0; i < 4; i++) {
        SetPlayerPoseAtPosition(i, *(WpcnVec*)(p + 0x290), 0xb0, 0, -0x80, -0x80, 1);
    }
}

#pragma opt_common_subs off
extern "C" void WpcnEnterState(char* cannon, s32 nextState) {
    // Set up player motion, sounds and effects when the warp cannon changes nextState.
    s32 player;
    WpcnMotion& motion = *(WpcnMotion*)(cannon + 0x268);

    motion.state = nextState;
    switch (motion.state) {
    case WPCN_BOUNCE:
        PlayPlayerSoundByIndex(motion.player, 0x20035);
        break;
    case WPCN_GROUP_BOUNCE:
        motion.playerStep = lbl_8053CCDC;
        PlayPlayerSoundByIndex(0, 0x20036);
        fn_80134DE4(gGameContext, 1, 0);
        fn_8037AE00(lbl_8053AD70);
        break;
    case WPCN_GATHER:
        *(WpcnVec*)(cannon + 0x290) = *fn_8023E32C(0);
        wpcnGatherPlayers(cannon);
        break;
    case WPCN_LAUNCH:
        for (player = 0; player < 4; player++) {
            s32 poseID = fn_8023CBC0(player);
            SetPlayerPoseAtPosition(player, *GetPlayerPosition(player), poseID, 0xff, -0x80, -0x80, 1);
        }
        for (player = 0; player < 4; player++) {
            PlayPlayerSoundByIndex(player, 0x10003);
        }
        motion.playerStep = lbl_8053CCB4;
        SpriteMgr_AddWarpEffect(*(void**)(gGraphicsMgr + 0x20), (WpcnVec*)(cannon + 0x290), 1, 0, lbl_8053CCA8, lbl_8053CCE0);
        SpawnParticleEffect(0, cannon + 0x290, lbl_8053CCA8, 0x17d, 1, 0, 0, 0, 1);
        break;
    case WPCN_WARP:
        Players_SetAllHoldMode(0);
        AreaManager_SetDestination(GetAreaManager(), motion.destination[0], motion.destination[1]);
        GameContext_RequestStateChange(gGameContext, 0xd, 0);
        fn_8037AE30(lbl_8053AD70);
        break;
    case WPCN_DESCEND:
        Players_TryHoldAll();
        motion.waitFrames = 0;
        for (player = 0; player < 4; player++) {
            WpcnVec startPos(*GetPlayerPosition(player));
            startPos.z = lbl_8053CCCC;
            SetPlayerPoseAtPosition(player, startPos, 0xb0, 0xff, -0x80, -0x80, 1);
        }
        motion.playerStep = lbl_8053CCA0;
        break;
    case WPCN_DONE:
        Players_SetAllHoldMode(0);
        *(u8*)(cannon + 0x11c) = 0;
        break;
    }
}
#pragma opt_common_subs reset
#include "JSystem/JGeometry/Box.h"
typedef JGeometry::TBox2<f32> WpcnBox;
extern const f32 lbl_8053CCA4;
extern const f32 lbl_8053CCAC;
extern const f32 lbl_8053CCB0;
extern const f32 lbl_8053CCB8;
extern const f32 lbl_8053CCBC;
extern const f32 lbl_8053CCC4;
extern const f32 lbl_8053CCC8;
extern const f32 lbl_8053CCD0;
extern const f32 lbl_8053CCD4;
extern const f32 lbl_8053CCE4;
extern "C" u8 Player_CheckAreaByIndex(s32 i, WpcnBox* box, s32 room, s32 a, f32 r);
extern "C" u8 Players_GetField_0x454(s32 i);
extern "C" void fn_802308E0(s32 i);
extern "C" s32 ApproachByStep(f32* v, f32 target, f32 step);
extern "C" char* getInstance__10ScreenFadeFv(void);
extern "C" void fn_801D1C18(void* p);

extern "C" {
    s32 lbl_8053AAD0;
    s8 lbl_8053AAD4;
    f32 lbl_8053AAD8;
    s8 lbl_8053AADC;
}

static inline s32 wpcnFindPlayer(char* p, WpcnBox& box) {
    for (s32 i = 0; i < 4; ++i) {
        if ((*(u8*)(gGameContext + 0x82) & (u8)(1 << i)) &&
            Player_CheckAreaByIndex(i, &box, *(s32*)(p + 4), 0, lbl_8053CCD4) &&
            !Players_GetField_0x454(i) && *(s32*)(p + 0x26c) < 0) {
            return i;
        }
    }
    return -1;
}

static inline bool wpcnAllReady() {
    for (s32 i = 0; i < 4; i++) {
        if (!Players_GetField_0x454(i)) {
            return false;
        }
    }
    return true;
}


extern "C" void fn_801313BC(char* cannon) {
    // Bounce as players enter, then launch the group and lower them after the warp.
    WpcnMotion& motion = *(WpcnMotion*)(cannon + 0x268);
    s32 player;
    switch (motion.state) {
    case WPCN_WAIT: {
        WpcnBox box = *(WpcnBox*)(cannon + 0x60);
        box.addPos(*(f32*)(cannon + 0xc), *(f32*)(cannon + 0x10) - *(f32*)(cannon + 0x14));
        s32 playerIndex = wpcnFindPlayer(cannon, box);
        if (playerIndex >= 0) {
            motion.player = playerIndex;
            WpcnEnterState(cannon, WPCN_BOUNCE);
        }
        if (wpcnAllReady()) {
            WpcnEnterState(cannon, WPCN_GROUP_BOUNCE);
        }
        break;
    }
    case WPCN_BOUNCE: {
        fn_802308E0(motion.player);
        bool bounceFinished;
        f32 zero;
        f32 step;
        f32 progress;
        f32 scale;
        f32 midpoint;
        zero = 0.0f;
        step = 0.05f;
        progress = motion.bounceProgress;
        motion.bounceProgress = progress + step;
        midpoint = lbl_8053CCB0;
        scale = lbl_8053CCC0;
        WpcnVec offset(zero, scale * (midpoint - motion.bounceProgress), zero);
        ((WpcnVec*)(cannon + 0xc))->add(offset);
        if (*(f32*)(cannon + 0x10) < motion.restY) {
            *(f32*)(cannon + 0x10) = motion.restY;
        }
        if (motion.bounceProgress >= 1.0f) {
            motion.bounceProgress = 1.0f;
            bounceFinished = true;
        } else {
            bounceFinished = false;
        }
        if (bounceFinished) {
            motion.player = -1;
            WpcnEnterState(cannon, WPCN_WAIT);
        }
        break;
    }
    case WPCN_GROUP_BOUNCE: {
        ApproachByStep(&motion.playerStep, lbl_8053CCC4, lbl_8053CCC8);
        WpcnVec pos;
        s32 playerIndex = 0;
        WpcnVec* posPtr = &pos;
        for (; playerIndex < 4; playerIndex++) {
            *posPtr = *GetPlayerPosition(playerIndex);
            posPtr->y -= *&motion.playerStep;
            SetPlayerPoseAtPosition(playerIndex, *posPtr, 0xb0, 0xff, -0x80, -0x80, 1);
        }
        {
            bool bounced;
            if (lbl_8053AAD4 == 0) {
                lbl_8053AAD0 = 0;
                lbl_8053AAD4 = 1;
            }
            if (lbl_8053AADC == 0) {
                lbl_8053AADC = 1;
                lbl_8053AAD8 = lbl_8053CCA0;
            }
            lbl_8053AAD8 += lbl_8053CCA4;
            if (lbl_8053AAD8 >= 1.0f) {
                lbl_8053AAD8 = 1.0f;
            }
            lbl_8053AAD0++;
            f32 dy;
            if (lbl_8053AAD8 <= lbl_8053CCB8) {
                dy = lbl_8053CCAC * (lbl_8053CCB0 - lbl_8053AAD8);
            } else {
                dy = lbl_8053CCB4 * (lbl_8053CCB8 - lbl_8053AAD8);
            }
            WpcnVec offset(0.0f, dy, 0.0f);
            ((WpcnVec*)(cannon + 0xc))->add(offset);
            if (*(f32*)(cannon + 0x10) < motion.restY) {
                *(f32*)(cannon + 0x10) = motion.restY;
            }
            if (lbl_8053AAD8 >= lbl_8053CCA8 && lbl_8053AAD0 >= 30) {
                lbl_8053AAD0 = 0;
                lbl_8053AAD8 = lbl_8053CCA0;
                bounced = true;
            } else {
                bounced = false;
            }

            if (bounced) {
                WpcnEnterState(cannon, WPCN_GATHER);
            }
        }
        break;
    }
    case WPCN_GATHER:
        (motion.waitFrames)++;
        if (motion.waitFrames >= 60) {
            WpcnEnterState(cannon, WPCN_LAUNCH);
        }
        break;
    case WPCN_LAUNCH: {
        ApproachByStep(&motion.playerStep, lbl_8053CCC4, lbl_8053CCD0);
        WpcnVec pos;
        player = 0;
        f32* height = &pos.z;
        for (; player < 4; player++) {
            pos = *GetPlayerPosition(player);
            ApproachByStep(height, lbl_8053CCD4, *&motion.playerStep);
            SetPlayerPoseAtPosition(player, pos, 0xb0, 0xff, -0x80, -0x80, 1);
        }
        if (GetPlayerPosition(0)->z >= lbl_8053CCCC) {
            WpcnEnterState(cannon, WPCN_WARP);
        }
        break;
    }
    case WPCN_LAUNCH_FADE: {
        ApproachByStep(&motion.playerStep, lbl_8053CCC4, lbl_8053CCD0);
        WpcnVec pos;
        player = 0;
        f32* height = &pos.z;
        for (; player < 4; player++) {
            pos = *GetPlayerPosition(player);
            ApproachByStep(height, lbl_8053CCD4, *&motion.playerStep);
            SetPlayerPoseAtPosition(player, pos, 0xb0, 0xff, -0x80, -0x80, 1);
        }
        if (*(f32*)(getInstance__10ScreenFadeFv() + 0x14) >= lbl_8053CCE4) {
            WpcnEnterState(cannon, WPCN_WARP);
        }
        break;
    }
    case WPCN_WARP:
        WpcnEnterState(cannon, WPCN_DESCEND);
        break;
    case WPCN_DESCEND: {
        u8 landed = 0;
        ApproachByStep(&motion.playerStep, lbl_8053CCC4, lbl_8053CCC8);
        WpcnVec pos;
        s32 playerIndex = 0;
        f32* height = &pos.z;
        for (; playerIndex < 4; playerIndex++) {
            pos = *GetPlayerPosition(playerIndex);
            if (ApproachByStep(height, lbl_8053CCA0, *&motion.playerStep) == 0) {
                landed = 1;
            }
            SetPlayerPoseAtPosition(playerIndex, pos, 0xb0, 0xff, -0x80, -0x80, 1);
        }
        if (landed) {
            WpcnEnterState(cannon, WPCN_DONE);
        }
        break;
    }
    case WPCN_DONE:
        break;
    }
    fn_801D1C18(cannon + 0x230);
}

// Generate the startup code that constructs the nine shared JAS pools and registers their destructors.
#include "JSystem/JAudio/JASFakeMatchFSA.h"
