// TU 0x803d6434-0x803d7098 (actor BFIN).
// The dtor and init bodies were adapted from EverydaySimpleDev/FSA-Decomp (CC0), commit 09725c3.
#include "Game/RegionalOffsets.h"
#include "types.h"
#include "JSystem/JGeometry/Vec.h"

extern "C" void __dt__5ActorFv(void* this_, int flag);
extern "C" void __dl__FPv(void* this_);
extern void* lbl_804B0380[];

struct BfinReqTarget {
    u8 pad[0x7f4];
    u8 busy;
    u8 lock;
    u8 flag;
    u8 pad7f7;
    s32 id;
    bool request(s32 v) {
        if (lock != 0) {
            return false;
        }
        busy = 1;
        id = v;
        flag = 0;
        return true;
    }
};
struct BfinRoot {
    u8 pad[0x24];
    BfinReqTarget* target;
    BfinReqTarget* getTarget() { return target; }
    void request(s32 v) {
        getTarget()->request(v);
    }
};
extern BfinRoot* gGraphicsMgr;

struct BfinRandom {
    u32 seed;
    f32 get_ufloat_1() {
        union { f32 f; u32 s; } out;
        seed = seed * 0x19660d + 0x3c6ef35f;
        out.s = (seed >> 9) | 0x3f800000;
        return out.f - 1.0f;
    }
};
struct BfinGame {
    u8 pad[0x82];
    u8 players;
    u8 pad83[GAME_RNG_SEED - 0x83];
    BfinRandom rnd;
};
extern BfinGame* gGameContext;

struct BfinShared {
    u8 pad[SHARED_STATE_OFFSET(0x64)];
    s32 winner;
    u8 pad68[0x140 - 0x68];
    s32 wins[0x1a];
    s32 x1a8;
    u8 pad1ac[SHARED_FLAG_OFFSET(0x240) - SHARED_STATE_OFFSET(0x1ac)];
    u8 x240;
    u8 pad241[2];
    u8 mask;
};
extern "C" BfinShared gGameSharedState;

struct BfinFlags {
    u8 pad[0xdc];
    u8 flags;
    u8 padDD[0x256 - 0xdd];
    u8 x256;
};
extern BfinFlags* gHud;
struct BfinE4 { u8 pad[0xe4]; u8 xe4; };
extern BfinE4* gMsgMgr;
struct BfinADC8 { u8 pad[0x20]; u8 a; u8 b; };
extern BfinADC8* lbl_8053ADC8;
extern void* gSoundMgr;
extern void* gPadState;

extern "C" u32 Pad_IsTriggered(void* pad, s32 mask, s32 a);
extern "C" void fn_801367E0(void* game, s32 a);
extern "C" void fn_801365C8(void* game, s32 a);
extern "C" void PlayMenuSound(void* obj, s32 id, s32 a);
extern "C" void Sound_StartBgm(void* obj, s32 id, s32 a, s32 b);
extern "C" void Sound_StopBgm(void* obj, s32 a);
extern "C" s32 GetPlayerLinkTargetIndex(s32 i);
extern "C" JGeometry::TVec3<f32>* GetPlayerPosition(s32 i);
extern "C" void SetPlayerPoseAtPosition(s32 i, JGeometry::TVec3<f32>* pos, s32 a, s32 b, s32 c, s32 d, s32 e);
extern "C" void PlayPlayerSoundByIndex(s32 i, s32 a);
extern "C" void* SpawnParticleEffect(u32 room, JGeometry::TVec3<f32>* pos, u32 kind, u32 a, u32 b, u32 c, u32 d, u32 e, f32 scale);
extern "C" u8 fn_80236B50(s32 i);
extern "C" u8 fn_802300EC(s32 i);
extern "C" void fn_80230AD4(s32 i);
extern "C" u8 PlayerMgr_CanEndBattle(void* p);
struct BfinReg {
    u8 pad[8];
    u8* list[0x400];
    s32 count;
    s32 getCount() const { return count; }
    u8* getActor(s32 index) const { return list[index]; }
};
extern "C" BfinReg* GetActorPool();
extern "C" void fn_802B3A48(void* p);
extern "C" void* GetAreaManager();
extern "C" void fn_802D7440(void* p, s32 a);

class Bfin {
public:
    void state0();
    void state1();
    void state2();
    void state3();
    void state4();
    void state5();
    void state6();

    u8 pad0[0x4];
    u32 room;
    u8 pad8[0x11c - 0x8];
    u8 x11c;
    u8 pad11d[0x230 - 0x11d];
    s32 state;
    s32 player;
    s32 step;
    s32 timer;
    u8 x240;
    u8 active[4];
};

typedef void (Bfin::*BfinStateFn)();
static BfinStateFn lbl_804B032C[] = {
    &Bfin::state0, &Bfin::state1, &Bfin::state2, &Bfin::state3,
    &Bfin::state4, &Bfin::state5, &Bfin::state6,
};

extern "C" void* fn_803D6434(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        *(void**)this_ = lbl_804B0380;
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

void Bfin::state6() {
    s32 pl = player;
    if (pl != -1) {
        gGraphicsMgr->request(pl);
    } else {
        gGraphicsMgr->request(-1);
    }
    if (Pad_IsTriggered(gPadState, 0x1100, -1)) {
        fn_801367E0(gGameContext, 10);
        if (player != -1) {
            gGameSharedState.wins[player]++;
            gGameSharedState.mask = 0;
            gGameSharedState.winner = player;
            gGameSharedState.mask = 1 << player;
        } else {
            s32 r = (s32)(3.0f * gGameContext->rnd.get_ufloat_1());
            if (r >= 3) {
                r = 2;
            }
            gGameSharedState.winner = r;
        }
        gMsgMgr->xe4 = 0;
        PlayMenuSound(gSoundMgr, 0xb, -1);
        x11c = 0;
    }
}

void Bfin::state5() {
    s32 pl = player;
    if (pl != -1) {
        gGraphicsMgr->request(pl);
    } else {
        gGraphicsMgr->request(-1);
    }
    if (timer > 0) {
        timer--;
        if (timer == 0) {
            state = 6;
        }
    }
}

void Bfin::state4() {
    timer--;
    gGraphicsMgr->request(-1);
    if (timer <= 0) {
        x240 = 4;
        timer = 0x82;
        state = 5;
        PlayMenuSound(gSoundMgr, 0x2d, -1);
    }
}

// Battle finish state 3: advances the winning player's (and linked Links') victory-cheer pose
// every 2 frames across 13 steps, playing the cheer voice on step 1 and spawning the sword-flash
// sparkles and fanfare on step 13 before showing the winner banner and entering state 5.
void Bfin::state3() {
    enum {
        PLAYER_COUNT = 4,
        POSE_STEP_FRAMES = 2,
        VICTORY_POSE_BASE = 0xdb,
        VICTORY_FINAL_STEP = 0xd,
        SFX_PLAYER_CHEER = 0x10001,
        SFX_SWORD_FLASH = 0x2000e,
        PARTICLE_SWORD_SPARKLE_A = 0xcb,
        PARTICLE_SWORD_SPARKLE_B = 0xcc,
        BANNER_HOLD_FRAMES = 0x82,
        STATE_HOLD_RESULT = 5,
        MENU_SFX_VICTORY = 0x2a,
        BGM_BATTLE_VICTORY = 0x1000027
    };

    timer--;
    gGraphicsMgr->request(player);
    if (timer <= 0) {
        step++;
        timer = POSE_STEP_FRAMES;
        for (s32 playerIndex = 0; playerIndex < PLAYER_COUNT; playerIndex++) {
            if (active[playerIndex]) {
                if (playerIndex == player || player == GetPlayerLinkTargetIndex(playerIndex)) {
                    SetPlayerPoseAtPosition(playerIndex, GetPlayerPosition(playerIndex), step + VICTORY_POSE_BASE, 0xff, -0x80, -0x80, 1);
                    if (step == 1) {
                        PlayPlayerSoundByIndex(player, SFX_PLAYER_CHEER);
                    } else if (step == VICTORY_FINAL_STEP) {
                        JGeometry::TVec3<f32> playerPos = *GetPlayerPosition(playerIndex);
                        JGeometry::TVec3<f32> effectPosA;
                        effectPosA.x = 7.0f + playerPos.x;
                        effectPosA.y = playerPos.y - 27.0f;
                        effectPosA.z = playerPos.z;
                        SpawnParticleEffect(room, &effectPosA, PARTICLE_SWORD_SPARKLE_A, 1, 0, 0, 0, 1, 1.0f);
                        JGeometry::TVec3<f32> effectPosB;
                        effectPosB.x = 7.0f + playerPos.x;
                        effectPosB.y = playerPos.y - 27.0f;
                        effectPosB.z = playerPos.z;
                        SpawnParticleEffect(room, &effectPosB, PARTICLE_SWORD_SPARKLE_B, 1, 0, 0, 0, 1, 1.0f);
                        PlayPlayerSoundByIndex(player, SFX_SWORD_FLASH);
                    }
                }
            }
        }
        if (step == VICTORY_FINAL_STEP) {
            timer = BANNER_HOLD_FRAMES;
            state = STATE_HOLD_RESULT;
            switch (player) {
            case 0: x240 = 0; break;
            case 1: x240 = 1; break;
            case 2: x240 = 2; break;
            case 3: x240 = 3; break;
            }
            PlayMenuSound(gSoundMgr, MENU_SFX_VICTORY, -1);
            Sound_StartBgm(gSoundMgr, BGM_BATTLE_VICTORY, 1, 0);
        }
    }
}

void Bfin::state2() {
    timer--;
    gGraphicsMgr->request(-1);
    if (timer <= 0) {
        if (player == -1) {
            state = 4;
            Sound_StopBgm(gSoundMgr, 0x3c);
            fn_801365C8(gGameContext, 0);
            timer = 1;
        } else {
            for (s32 i = 0; i < 4; i++) {
                if (active[i]) {
                    if (i == player || player == GetPlayerLinkTargetIndex(i)) {
                        SetPlayerPoseAtPosition(i, GetPlayerPosition(i), 0x3e, 0xff, -0x80, -0x80, 1);
                    }
                }
            }
            state = 3;
            Sound_StopBgm(gSoundMgr, 0x3c);
            fn_801365C8(gGameContext, 0);
            timer = 1;
        }
    }
}

void Bfin::state1() {
    s32 total = 0;
    s32 ready = 0;
    s32 i;
    for (i = 0; i < 4; i++) {
        active[i] = 0;
        if (!fn_80236B50(i)) {
            total++;
            if (fn_802300EC(i) == 1) {
                active[i] = 1;
                ready++;
            }
        }
    }
    if (ready == total) {
        for (s32 k = 0; k < 4; k++) {
            if (active[k]) {
                fn_80230AD4(k);
            }
        }
        gGraphicsMgr->request(-1);
        gHud->flags |= 0x10;
        state = 2;
    }
}

void Bfin::state0() {
    if (PlayerMgr_CanEndBattle(this)) {
        for (s32 i = 0; i < 4; i++) {
            if ((gGameContext->players & (u8)(1 << i)) && !fn_80236B50(i)) {
                player = i;
            }
        }
        if (player >= 0) {
            gGameSharedState.x1a8 = player;
        } else {
            gGameSharedState.x1a8 = 4;
        }
        s32 n = GetActorPool()->getCount();
        for (s32 j = 0; j < n; j++) {
            u8* obj = GetActorPool()->getActor(j);
            if (obj && *(u32*)(obj + 0x1a0) == 'SWEV') {
                fn_802B3A48(obj);
            }
        }
        fn_802D7440(GetAreaManager(), 0);
        gGameSharedState.x240 = 1;
        state = 1;
    }
}

extern "C" void fn_803D6D00(Bfin* self) {
    if (self->x240 != 0xff) {
        gHud->x256 = self->x240;
    }
    if (self->state == 6) {
        lbl_8053ADC8->a = 1;
        lbl_8053ADC8->b = 3;
    }
}

extern "C" void fn_803D6D3C(Bfin* self) {
    (self->*lbl_804B032C[self->state])();
}

extern "C" void fn_803D6D74(void* thisObj) {
	char* p = (char*)thisObj;
	*(s32*)(p + 0x230) = 0;
	*(s32*)(p + 0x234) = -1;
	*(s32*)(p + 0x23c) = 0x82;
	*(s32*)(p + 0x238) = 0;
	*(u8*)(p + 0x240) = 0xff;
	*(u8*)(p + 0x244) = 0;
	*(u8*)(p + 0x243) = 0;
	*(u8*)(p + 0x242) = 0;
	*(u8*)(p + 0x241) = 0;
	*(u8*)(p + 0x11f) = 1;
	*(s32*)((u8*)&gGameSharedState + SHARED_STATE_OFFSET(0x1a8)) = -1;
}

// Emits this file's static initializer (__sinit_bfin_cpp): it has no source of its own.
#include "JSystem/JAudio/JASFakeMatchFSA.h"
