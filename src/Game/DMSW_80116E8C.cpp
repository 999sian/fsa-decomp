#include "types.h"
#include "JSystem/JGeometry/Vec.h"
#include "Game/SinitPoolChain.h"
#include "Game/RegionalOffsets.h"
#include "JSystem/JGeometry/Box.h"

struct SwbmDrawParam {
    SwbmDrawParam() : m40(-1), m44(-1) {
        for (u8 i = 0; i < 16; i++) {
            mIdx[i] = i;
        }
    }
    void reset() {
        m40 = -1;
        m44 = 0;
        mMtx = NULL;
        m4C = 0;
        m4D = 0;
        m4E = 0;
        m4F = 1;
        m50 = 1;
        m51 = 0;
        m52 = 0;
        m53 = 0;
        m54 = 0;
        m55 = 0;
        m56 = 1;
        m58 = 3;
        m5C = 1;
        m5D = 0;
        m5E = 0;
        m60 = -1;
        m64 = 0;
        m68 = 2;
    }
    u8 mIdx[16];
    s32 m40;
    s32 m44;
    f32 (*mMtx)[4];
    u8 m4C, m4D, m4E, m4F, m50, m51, m52, m53, m54, m55, m56;
    s32 m58;
    u8 m5C, m5D, m5E;
    s32 m60;
    s32 m64;
    s32 m68;
};

struct SwbmResMgr {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void* getRes(u32 type, const char* name);
};

extern "C" void fn_8010DF58(void);
extern "C" void* GetAreaManager(void);
extern "C" void Actor_DrawShadow(s32 room, void* pos, SwbmDrawParam* prm, s32 a, void* name, s32 id, s32 e);
extern "C" void Map_DrawSpriteFrame(void* mgr, void* pos, void* res, s32 id, f32 sx, f32 sy, SwbmDrawParam* prm);
extern u8* gGameContext;
extern u8* gGraphicsMgr;
extern char lbl_80464AC0[];
extern f32 lbl_8053C754;
extern f32 lbl_8053C78C;

extern "C" char lbl_8049DA0C[];
extern "C" char lbl_8049CC34[];
extern "C" f32 lbl_8053C75C;
extern "C" void ReleaseEmitter(void*);
extern "C" void __dt__13Base_8010E074Fv(void*, s32);
extern "C" void __dl__FPv(void*);
extern "C" void fn_8010E074(void*);
extern "C" void fn_801D267C(void*);
extern "C" u8* gGraphicsMgr;
extern "C" f32 lbl_8053C748;
extern "C" const f32 lbl_8053C74C;
extern "C" const f32 lbl_8053C750;
extern "C" f32 lbl_8053C754;
extern "C" const f32 lbl_8053C758;
extern "C" void ApproachByStep(f32* value, f32 target, f32 step);
extern "C" void Camera_AddFocusPoint(void* p, void* q);
extern "C" void* GetDemoState(void);
extern "C" void* getInstance__10ScreenFadeFv(void);
extern "C" void fn_80119998(void* a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
extern "C" void fn_80234810(void);
extern "C" void fn_802382D0(s32, s32);
extern "C" void Sound_StartBgm(void* a, s32 b, s32 c, s32 d);
extern "C" void* gSoundMgr;
extern "C" JGeometry::TVec3<f32>* GetPlayerPosition(s32 i);
extern "C" void PlayPlayerSoundByIndex(s32 player, s32 id);
extern "C" void fn_80230BF4(s32 a, s32 b);
extern "C" void SetPlayerPoseAtPosition(s32 i, JGeometry::TVec3<f32>* pos, s32 a, s32 b, s32 c, s32 d, s32 e);
extern "C" void DemoState_PauseClock(void*);
extern "C" void DemoState_ResumeClock(void*);
extern "C" void AnmSeqCtrl_SetSeq(void*, s32, s32, s32);
extern "C" void AnmSeqCtrl_SetFrame(void*, f32);
extern "C" void* SpawnParticleEffect(s32, void*, s32, s32, s32, s32, s32, s32, f32);
extern "C" const u16 lbl_8053C740[4];
extern "C" f32 lbl_8053C788;
extern "C" f32 lbl_8053C790;

struct Vec3 {
	f32 x, y, z;
};
extern "C" void fn_80116E8C(char* p) {
	if (*(s32*)(p + 0x234) >= 2 && *(s32*)(p + 0x234) <= 0xb) {
		if (*(s32*)((char*)GetDemoState() + 8) >= 0x32) {
			u8* mgr = *(u8**)(gGraphicsMgr + 0x30);
			if (mgr[0x284] == 0) {
				mgr[0x284] = 1;
				*(f32*)(mgr + 0x28c) = 0.05f;
			}
		}
	}

	switch (*(s32*)(p + 0x234)) {
	case 9: {
		JGeometry::TVec3<f32> xy = *(JGeometry::TVec3<f32>*)(p + 0xc);
		xy.y += *(f32*)(p + 0x240);
		ApproachByStep((f32*)(p + 0x240), lbl_8053C74C + *(f32*)(p + 0x10), lbl_8053C750);
		u8* mgr = *(u8**)(gGraphicsMgr + 0x24);
		if (mgr[0x840] == 0) {
			mgr[0x840] = 1;
			*(f32*)(mgr + 0x84c) = xy.x;
			*(f32*)(mgr + 0x844) = xy.x;
			*(f32*)(mgr + 0x850) = xy.y;
			*(f32*)(mgr + 0x848) = xy.y;
			*(f32*)(mgr + 0x854) = 1.0f;
			*(f32*)(mgr + 0x1d4) = -1.0f;
			*(f32*)(mgr + 0x1d8) = -1.0f;
		}
		break;
	}
	case 10:
	case 11: {
		JGeometry::TVec3<f32> xy = *(JGeometry::TVec3<f32>*)(p + 0xc);
		xy.y += *(f32*)(p + 0x240);
		u8* mgr = *(u8**)(gGraphicsMgr + 0x24);
		if (mgr[0x840] == 0) {
			mgr[0x840] = 1;
			*(f32*)(mgr + 0x84c) = xy.x;
			*(f32*)(mgr + 0x844) = xy.x;
			*(f32*)(mgr + 0x850) = xy.y;
			*(f32*)(mgr + 0x848) = xy.y;
			*(f32*)(mgr + 0x854) = 1.0f;
			*(f32*)(mgr + 0x1d4) = -1.0f;
			*(f32*)(mgr + 0x1d8) = -1.0f;
		}
		break;
	}
	case 12:
		break;
	case 0:
	case 1:
	case 2:
		break;
	default: {
		u8* mgr = *(u8**)(gGraphicsMgr + 0x24);
		if (mgr[0x840] == 0) {
			f32 x, y;
			mgr[0x840] = 1;
			x = *(f32*)(p + 0xc);
			*(f32*)(mgr + 0x84c) = x;
			*(f32*)(mgr + 0x844) = x;
			y = *(f32*)(p + 0x10);
			*(f32*)(mgr + 0x850) = y;
			*(f32*)(mgr + 0x848) = y;
			*(f32*)(mgr + 0x854) = 1.0f;
			*(f32*)(mgr + 0x1d4) = -1.0f;
			*(f32*)(mgr + 0x1d8) = -1.0f;
		}
		Camera_AddFocusPoint(*(void**)(gGraphicsMgr + 0x24), p + 0xc);
		break;
	}
	}
}

static inline void dmswKillEmitter(u8*& slot) {
    u8* e = slot;
    if (e) {
        *(u32*)(e + 0xf4) |= 1;
        *(s32*)(e + 0x24) = 1;
        slot = 0;
    }
}

static inline void dmswKillEmitters(char* p) {
    u8* e;
    u8** fx;
    int i;
    for (i = 0, fx = (u8**)p; i < 4; fx++, i++) {
        e = fx[0x288 / 4];
        if (e) {
            *(u32*)(e + 0xf4) |= 1;
            *(s32*)(e + 0x24) = 1;
            fx[0x288 / 4] = 0;
        }
        e = fx[0x298 / 4];
        if (e) {
            *(u32*)(e + 0xf4) |= 1;
            *(s32*)(e + 0x24) = 1;
            fx[0x298 / 4] = 0;
        }
    }
}

extern "C" void fn_80117074(char* actor, s32 nextState) {
    // Run the fade, particle, and player cues for the new state before storing it.
    JGeometry::TVec3<f32>* burstOrigin;
    int burstPlayer;
    JGeometry::TVec3<f32>* emitterOrigin;
    int player;
    const u16* effectIds;
    void** emitterSlots;
    int cuePlayer;
    JGeometry::TVec3<f32> emitterPosition;
    JGeometry::TVec3<f32> burstPosition;
    f32 verticalOffset;
    f32 horizontalOffset;
    JGeometry::TVec3<f32> finalEffectPosition;
    switch (nextState) {
    case 2:
        fn_80119998(getInstance__10ScreenFadeFv(), 0x78, 0, 2, 0, 1, 0, 0);
        fn_80234810();
        fn_802382D0(0, 0);
        Sound_StartBgm(gSoundMgr, 0x1000020, 1, 0);
        dmswKillEmitter(*(u8**)(actor + 0x2a8));
        break;
    case 4:
        *(f32*)(actor + 0x280) = lbl_8053C754;
        break;
    case 5: {
        emitterOrigin = &emitterPosition;
        for (player = 0, effectIds = lbl_8053C740, emitterSlots = (void**)actor; player < 4; player++, effectIds++, emitterSlots++) {
            *emitterOrigin = *GetPlayerPosition(player);
            emitterSlots[0x288 / 4] = SpawnParticleEffect(*(s32*)(actor + 4), emitterOrigin, *effectIds, 0, -1, 0, 0, 1, 1.0f);
            emitterSlots[0x298 / 4] = SpawnParticleEffect(*(s32*)(actor + 4), &emitterPosition, 0x475, 0, -1, 0, 0, 1, 1.0f);
        }
        for (cuePlayer = 0; cuePlayer < 4; cuePlayer++) {
            PlayPlayerSoundByIndex(cuePlayer, 0x20048);
        }
        *(f32*)(actor + 0x23c) = lbl_8053C75C;
        DemoState_PauseClock(GetDemoState());
        break;
    }
    case 6:
        DemoState_ResumeClock(GetDemoState());
        break;
    case 7: {
        burstOrigin = &burstPosition;
        horizontalOffset = lbl_8053C78C;
        verticalOffset = lbl_8053C790;
        for (burstPlayer = 0; burstPlayer < 4; burstPlayer++) {
            *burstOrigin = *GetPlayerPosition(burstPlayer);
            burstPosition.x += horizontalOffset;
            burstPosition.y += verticalOffset;
            SpawnParticleEffect(*(s32*)(actor + 4), burstOrigin, 0xcb, 0, 0, 0, 0, 1, 1.0f);
            SpawnParticleEffect(*(s32*)(actor + 4), &burstPosition, 0xcc, 0, 0, 0, 0, 1, 1.0f);
        }
        dmswKillEmitters(actor);
        break;
    }
    case 8:
        AnmSeqCtrl_SetSeq(actor + 0x250, 2, 0, 0);
        AnmSeqCtrl_SetFrame(actor + 0x250, lbl_8053C75C);
        *(f32*)(actor + 0x280) = lbl_8053C754;
        for (player = 0; player < 4; player++) {
            PlayPlayerSoundByIndex(player, 0x20047);
        }
        break;
    case 11: {
        finalEffectPosition = *(JGeometry::TVec3<f32>*)(actor + 0xc);
        verticalOffset = lbl_8053C788;
        for (player = 0; player < 4; player++) {
            JGeometry::TVec3<f32>* playerPosition = GetPlayerPosition(player);
            finalEffectPosition.x = playerPosition->x;
            finalEffectPosition.y = playerPosition->y;
            finalEffectPosition.z = playerPosition->z;
            finalEffectPosition.y += verticalOffset;
            SpawnParticleEffect(*(s32*)(actor + 4), &finalEffectPosition, 0x33a, 0, 0, 0, 0, 1, 1.0f);
        }
        for (player = 0; player < 4; player++) {
            fn_80230BF4(player, 3);
            SetPlayerPoseAtPosition(player, GetPlayerPosition(player), 0x3f, 0xff, -0x80, -0x80, 1);
            PlayPlayerSoundByIndex(player, 0x10015);
        }
        break;
    }
    case 12:
        break;
    }
    *(s32*)(actor + 0x234) = nextState;
}

extern "C" s32 fn_80117498(char* p) {
    switch (*(s32*)(p + 0x234)) {
    case 12:
        return 1;
    }
    return 0;
}

extern "C" s32 fn_801174B8(char* p) {
    return *(s32*)(p + 0x234);
}

extern s32 lbl_80464A7C[];
extern "C" void* GetDemoState(void);
extern "C" void fn_801174C0(char* param_1) {
    if (*(s32*)((char*)GetDemoState() + 4) == 2) {
        s32 v = *(s32*)((char*)GetDemoState() + 8);
        if (v == lbl_80464A7C[2]) {
            fn_80117074(param_1, 2);
        } else if (v == lbl_80464A7C[3]) {
            fn_80117074(param_1, 3);
        } else if (v == lbl_80464A7C[4]) {
            fn_80117074(param_1, 4);
        } else if (v == lbl_80464A7C[5]) {
            fn_80117074(param_1, 5);
        } else if (v == lbl_80464A7C[7]) {
            fn_80117074(param_1, 7);
        } else if (v == lbl_80464A7C[8]) {
            fn_80117074(param_1, 8);
        } else if (v == lbl_80464A7C[9]) {
            fn_80117074(param_1, 9);
        } else if (v == lbl_80464A7C[11]) {
            fn_80117074(param_1, 11);
        } else if (v == lbl_80464A7C[12]) {
            fn_80117074(param_1, 12);
        }
    }
}

extern "C" void fn_80117600(char* this_) {
    fn_8010DF58();
    SwbmDrawParam prm;
    prm.reset();
    if (*(u32*)(this_ + 0x138) == 0) {
        Actor_DrawShadow(*(s32*)(this_ + 4), this_ + 0xc, &prm, 1, lbl_80464AC0, 0x179, 0);
    }
    JGeometry::TVec3f pos = *(JGeometry::TVec3f*)(this_ + 0xc);
    pos.y += lbl_8053C78C;
    if (*(s32*)(this_ + 4) < 8) {
        void* res = (*(SwbmResMgr**)(gGameContext + GAME_UI_ARCHIVE))->getRes('SOB ', lbl_80464AC0);
        Map_DrawSpriteFrame(*(void**)(gGraphicsMgr + 0x20), &pos, res, 0x179, lbl_8053C754, lbl_8053C754, 0);
    }
}

extern "C" void fn_8010DF78(char* p);
extern "C" s32 fn_8023561C(s32 i);
extern "C" s32 Player_GetFacingByIndex(s32 i);
extern "C" void Actor_FindNearestPlayer(char* p, s32 h, s32* a, s32* b, f32* c, s32* d, s32 e, s32 f);
extern "C" void Players_TryHoldAll(void);
extern "C" void PlayerMgr_OfferInteraction(s32 a, s32 room, s32 h, s32 b, s32 c);
extern "C" void Talk_GetRequestingPlayer(s32 h);
extern "C" u8 fn_8038BD08(s32 a, s32 id, s32 room, f32* v, s32 c);
extern "C" s32 Talk_PollMessageDone(s32 a);
extern "C" s32 fn_8037EFB4(s32 a);
extern "C" void Talk_IsFinished(s32 a, s32 h);
extern "C" void Players_SetAllHoldMode(s32 a);
extern "C" void DemoState_TryStart(void* p, s32 n);
extern "C" void Actor_PlaySound(char* p, s32 a, s32 b);
extern "C" void fn_801D1C18(void* p);
extern "C" void fn_802303FC(s32 i, JGeometry::TVec3<f32>* v, s32 c);
extern "C" void Players_RegisterArea(f32* box, s32 room, s32 h);
extern "C" u32 lbl_80464AB0[];
extern "C" f32 lbl_8053C760;
extern "C" f32 lbl_8053C764;
extern "C" const f32 lbl_8053C768;
extern "C" const f32 lbl_8053C76C;
extern "C" f32 lbl_8053C770;
extern "C" f32 lbl_8053C774;
extern "C" const f32 lbl_8053C778;
extern "C" f32 lbl_8053C77C;
extern "C" f32 lbl_8053C780;

struct DmswRect {
    f32 x0;
    f32 y0;
    f32 x1;
    f32 y1;
};

static inline u8 dmswCanSwitch(char* this_) {
    s32 kind;
    s32 type;
    s32 id;
    f32 dist;
    for (s32 i = 0; i < 4; i++) {
        if (!(u8)fn_8023561C(i)) {
            return 0;
        }
    }
    if (Player_GetFacingByIndex(0) != 3) {
        return 0;
    }
    Actor_FindNearestPlayer(this_, *(s32*)(this_ + 0x198), &kind, &type, &dist, &id, 0, 0);
    if (type != 2) {
        return 0;
    }
    if (dist <= lbl_8053C764) {
        return 1;
    }
    return 0;
}

static inline void dmswStartLift(char* this_) {
    *(u8*)(this_ + 0x11d) = 0;
    *(f32*)(this_ + 0x244) = *(f32*)(this_ + 0xc);
    *(f32*)(this_ + 0x248) = *(f32*)(this_ + 0x10);
    *(f32*)(this_ + 0x24c) = *(f32*)(this_ + 0x14);
    *(f32*)(this_ + 0x248) = *(f32*)(this_ + 0x248) + lbl_8053C74C;
    for (s32 i = 0; i < 4; i++) {
        fn_80230BF4(i, 2);
        SetPlayerPoseAtPosition(i, (JGeometry::TVec3<f32>*)(this_ + 0x244), 0x31a, 0xff, -0x80, -0x80, 1);
    }
    AnmSeqCtrl_SetSeq(this_ + 0x250, 1, 0, 0);
    AnmSeqCtrl_SetFrame(this_ + 0x250, lbl_8053C75C);
    *(f32*)(this_ + 0x280) = lbl_8053C75C;
}

static inline u8 dmswSpreadPlayers(char* this_) {
    u8 done = 0;
    for (s32 i = 0; i < 4; i++) {
        JGeometry::TVec3<f32> pos = *GetPlayerPosition(i);
        ApproachByStep((f32*)(this_ + 0x23c), lbl_8053C770, lbl_8053C774);
        ApproachByStep(&pos.x, *(f32*)(this_ + 0x244) + lbl_8053C778 * ((s32*)lbl_80464AB0)[i], *(f32*)(this_ + 0x23c) * (f32)((int*)lbl_80464AB0)[i]);
        fn_80230BF4(i, 2);
        SetPlayerPoseAtPosition(i, &pos, *(s32*)(this_ + 0x260), 0xff, -0x80, -0x80, 1);
        char* fx = *(char**)(this_ + 0x288 + i * 4);
        *(f32*)(fx + 0xa4) = pos.x;
        *(f32*)(fx + 0xa8) = pos.y;
        *(f32*)(fx + 0xac) = pos.z;
        fx = *(char**)(this_ + 0x298 + i * 4);
        *(f32*)(fx + 0xa4) = pos.x;
        *(f32*)(fx + 0xa8) = pos.y;
        *(f32*)(fx + 0xac) = pos.z;
        if (i == 0 && *(f32*)(this_ + 0x244) - pos.x >= lbl_8053C77C) {
            done = 1;
        }
    }
    return done;
}

static inline void dmswSpawnFlash(char* this_) {
    DmswRect view = *(DmswRect*)((char*)GetAreaManager() + 0xcc);
    f32 pos[3];
    f32 cy = view.y1;
    f32 cx = view.x1;
    f32 k = lbl_8053C750;
    f32 x, y;
    x = view.x0 - cx;
    x = k * x + cx;
    y = view.y0 - cy;
    y = k * y + cy;
    pos[0] = x;
    pos[1] = y;
    pos[2] = lbl_8053C75C;
    SpawnParticleEffect(*(s32*)(this_ + 4), pos, 0x102, 0, 0, 0, 0, 1, lbl_8053C754);
    SpawnParticleEffect(*(s32*)(this_ + 4), pos, 0x103, 0, 0, 0, 0, 1, lbl_8053C754);
    SpawnParticleEffect(*(s32*)(this_ + 4), pos, 0x104, 0, 0, 0, 0, 1, lbl_8053C754);
}

static inline u8 dmswDropPlayers(char* this_) {
    u8 done = 0;
    for (s32 i = 0; i < 4; i++) {
        JGeometry::TVec3<f32> pos = *GetPlayerPosition(i);
        pos.y += lbl_8053C768;
        f32 lim = lbl_8053C76C + *(f32*)(this_ + 0x10);
        if (pos.y >= lim) {
            pos.y = lim;
            done = 1;
        }
        fn_802303FC(i, &pos, 0xff);
    }
    return done;
}
extern "C" void fn_801177C0(char* this_) {
    fn_8010DF78(this_);
    JGeometry::TBox2<f32> box;
    box.set(*(const JGeometry::TBox2<f32>*)(this_ + 0x60));
    box.addPos(*(JGeometry::TVec2<f32>*)(this_ + 0xc));
    fn_80116E8C(this_);
    switch (*(s32*)(this_ + 0x234)) {
    case 0:
        if (*(u8*)GetDemoState() != 0) {
            break;
        }
        Players_RegisterArea((f32*)&box, *(s32*)(this_ + 4), *(s32*)(this_ + 0x198));
        if (dmswCanSwitch(this_)) {
            if (*(u8*)(this_ + 0x231) != 0) {
                break;
            }
            Players_TryHoldAll();
            PlayerMgr_OfferInteraction(0, *(s32*)(this_ + 4), *(s32*)(this_ + 0x198), 1, 0);
            Talk_GetRequestingPlayer(*(s32*)(this_ + 0x198));
            s32 id = 0x4b2;
            if (*(u8*)(this_ + 0x230) != 0) {
                id = 0x4b3;
            }
            f32 v[3];
            v[0] = lbl_8053C75C;
            v[1] = lbl_8053C760;
            v[2] = lbl_8053C75C;
            bool ok = fn_8038BD08(0, (u16)id, *(s32*)(this_ + 4), v, 0x22);
            if (ok) {
                fn_80117074(this_, 1);
            }
        } else {
            *(u8*)(this_ + 0x231) = 0;
        }
        break;
    case 1:
        PlayerMgr_OfferInteraction(0, *(s32*)(this_ + 4), *(s32*)(this_ + 0x198), 1, 0);
        if ((u8)Talk_PollMessageDone(0)) {
            switch (fn_8037EFB4(0)) {
            case 0:
                Talk_IsFinished(0, *(s32*)(this_ + 0x198));
                for (s32 i = 0; i < 4; i++) {
                    fn_80230BF4(i, 3);
                    SetPlayerPoseAtPosition(i, GetPlayerPosition(i), 0x3f, 0xff, -0x80, -0x80, 1);
                }
                Players_SetAllHoldMode(0);
                DemoState_TryStart(GetDemoState(), 2);
                break;
            case 1:
            default:
                Talk_IsFinished(0, *(s32*)(this_ + 0x198));
                Players_SetAllHoldMode(0);
                fn_80117074(this_, 0);
                *(u8*)(this_ + 0x230) = 1;
                *(u8*)(this_ + 0x231) = 1;
                break;
            }
        }
        break;
    case 2:
        if (*(s32*)((char*)GetDemoState() + 8) == 0x3c) {
            dmswStartLift(this_);
        }
        if (*(s32*)((char*)GetDemoState() + 8) > 0x3c) {
            u8* mgr = *(u8**)(gGraphicsMgr + 0x24);
            if (mgr[0x840] == 0) {
                f32 x, y;
                mgr[0x840] = 1;
                x = *(f32*)(this_ + 0xc);
                *(f32*)(mgr + 0x84c) = x;
                *(f32*)(mgr + 0x844) = x;
                y = *(f32*)(this_ + 0x10);
                *(f32*)(mgr + 0x850) = y;
                *(f32*)(mgr + 0x848) = y;
                *(f32*)(mgr + 0x854) = 1.0f;
                *(f32*)(mgr + 0x1d4) = -1.0f;
                *(f32*)(mgr + 0x1d8) = -1.0f;
            }
            Camera_AddFocusPoint(*(void**)(gGraphicsMgr + 0x24), this_ + 0xc);
        }
        if (*(s32*)((char*)GetDemoState() + 8) >= 0x32) {
            u8* demo = (u8*)GetDemoState();
            demo[2] = 1;
        }
        break;
    case 5:
        if (dmswSpreadPlayers(this_)) {
            fn_80117074(this_, 6);
        }
        break;
    case 8: {
        for (s32 i = 0; i < 4; i++) {
            SetPlayerPoseAtPosition(i, GetPlayerPosition(i), *(s32*)(this_ + 0x260), 0xff, -0x80, -0x80, 1);
            if (*(s32*)(this_ + 0x260) == 0xdc) {
                PlayPlayerSoundByIndex(i, 0x10001);
            }
        }
        char* demo = (char*)GetDemoState();
        s32 goal = lbl_80464A7C[9] - 0x1e;
        if (goal == *(s32*)(demo + 8)) {
            dmswSpawnFlash(this_);
            *(s32*)(this_ + 0x238) = 0;
        }
        break;
    }
    case 9:
        if (dmswDropPlayers(this_)) {
            fn_80117074(this_, 0xa);
        }
        break;
    case 12:
        break;
    }
    s32 timer = *(s32*)(this_ + 0x238);
    if (timer >= 0) {
        *(s32*)(this_ + 0x238) = timer + 1;
        if (*(s32*)(this_ + 0x238) <= 0x474) {
            Actor_PlaySound(this_, 0x3007a, 0);
        }
    }
    fn_801D1C18(this_ + 0x250);
}

extern "C" void fn_8010DF98(void*);
extern "C" void AnmSeqCtrl_SetSequenceTable(void*, void*, s32);
extern "C" char lbl_8049DA00[];
struct DMSWBox4 { f32 a, b, c, d; };
static inline void spawnDMSWInner(char* p) {
    DMSWBox4 box = *(DMSWBox4*)((char*)GetAreaManager() + 0xCC);
    f32 pos[3];
    f32 cy = box.d;
    f32 cx = box.c;
    f32 k = lbl_8053C750;
    f32 x, y;
    x = box.a - cx;
    x = k * x + cx;
    y = box.b - cy;
    y = k * y + cy;
    pos[0] = x;
    pos[1] = y;
    pos[2] = lbl_8053C75C;
    *(void**)(p + 0x2a8) = SpawnParticleEffect(*(s32*)(p + 4), pos, 0x33e, 0, 0, 0, 0, 1, lbl_8053C754);
}
extern "C" void fn_80117F34(char* p) {
    fn_8010DF98(p);
    AnmSeqCtrl_SetSequenceTable(p + 0x250, lbl_8049DA00, 3);
    AnmSeqCtrl_SetSeq(p + 0x250, 0, 2, 0);
    AnmSeqCtrl_SetFrame(p + 0x250, lbl_8053C75C);
    spawnDMSWInner(p);
}

extern "C" void* fn_80118018(char* p, s16 flag) {
    if (p != 0) {
        *(void**)p = lbl_8049DA0C;
        for (s32 i = 0; i < 4; i++) {
            ReleaseEmitter(*(void**)(p + 0x288 + i * 4));
            *(void**)(p + 0x288 + i * 4) = 0;
            ReleaseEmitter(*(void**)(p + 0x298 + i * 4));
            *(void**)(p + 0x298 + i * 4) = 0;
            ReleaseEmitter(*(void**)(p + 0x2a8));
            *(void**)(p + 0x2a8) = 0;
        }
        if (p + 0x250 != 0 && p + 0x274 != 0) {
            *(void**)(p + 0x274) = lbl_8049CC34;
        }
        __dt__13Base_8010E074Fv(p, 0);
        if (flag > 0) {
            __dl__FPv(p);
        }
    }
    return p;
}

extern "C" void* fn_801180D0(char* p) {
    fn_8010E074(p);
    *(void**)p = lbl_8049DA0C;
    f32 f = lbl_8053C75C;
    *(u8*)(p + 0x230) = 0;
    *(u8*)(p + 0x231) = 0;
    *(s32*)(p + 0x234) = 0;
    *(s32*)(p + 0x238) = -1;
    *(f32*)(p + 0x23c) = f;
    *(f32*)(p + 0x240) = f;
    fn_801D267C(p + 0x250);
    *(s32*)(p + 0x2a8) = 0;
    for (s32 i = 0; i < 4; i++) {
        *(s32*)(p + 0x288 + i * 4) = 0;
        *(s32*)(p + 0x298 + i * 4) = 0;
    }
    return p;
}

