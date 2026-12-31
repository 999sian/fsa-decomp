#include "types.h"
#include "Game/RegionalOffsets.h"
// Emit __sinit_tu_80139BE8_cpp to initialize the shared JAS pools and register their destructors.
#include "Game/SinitPoolChain.h"

extern unsigned char* gGameContext;
extern unsigned char gGameSharedState[];
extern void* lbl_8053AC98;
extern "C" void fn_80136500(void*);
extern "C" void Players_Update(void);
extern "C" void fn_801914C4(void*);
extern "C" void fn_8016DE30(void*);
extern "C" void fn_801F871C(void*);
extern "C" void fn_80190DC8(void*);
extern "C" void fn_8016DCEC(void*);
extern "C" void UpdateBgTileAnimation(void*);
extern "C" void MsgMgr_Update(void);
extern "C" void fn_80136364(void*);
extern "C" void StaffRoll_UpdateLoad(void*);
extern "C" void DemoState_Update(void);
extern "C" void* fn_80236100(s32);
extern "C" void* fn_80237774(s32);
extern "C" void* fn_80235A30(s32);
extern "C" void* fn_8023587C(s32);
extern "C" void* fn_80235ACC(s32);

static inline bool isStateLocked() {
    bool locked;
    if (gGameContext[0x7f] != 0 && *(s32*)(gGameSharedState + SHARED_STAGE) == 9 && *(s32*)(gGameSharedState + SHARED_STAGE_PART) == 3) {
        locked = true;
    } else {
        locked = false;
    }
    return locked;
}

static inline void setStateWord(s32 off, void* v) {
    if (!isStateLocked()) {
        *(void**)(gGameSharedState + off) = v;
    }
}

static inline void setStateByte(s32 off, u8 v) {
    if (!isStateLocked()) {
        gGameSharedState[off] = v;
    }
}

static inline void setUpdateWord(s32 off, void* value, unsigned char* player, unsigned char* base) {
    bool locked;
    if (player[0x7f] != 0 && *(s32*)(base + SHARED_STAGE) == 9 && *(s32*)(base + SHARED_STAGE_PART) == 3) locked = true;
    else locked = false;
    if (!locked) *(void**)(gGameSharedState + off) = value;
}
static inline void setUpdateByte(s32 off, u8 value, unsigned char* player, unsigned char* base) {
    bool locked;
    if (player[0x7f] != 0 && *(s32*)(base + SHARED_STAGE) == 9 && *(s32*)(base + SHARED_STAGE_PART) == 3) locked = true;
    else locked = false;
    if (!locked) gGameSharedState[off] = value;
}

struct VObj2 {
        virtual void v00();
        virtual void v04();
        virtual void v08();
        virtual void v0C();
        virtual void v10();
    };

struct ManagerDtorObj {
    virtual void v08(int);
    virtual void v0C();
};

class VObj {
public:
    virtual void v00();
    virtual void v0C();
};

extern "C" void fn_8043D644(void*);
extern "C" void Hud_Update(void*);
extern "C" void fn_8016DB60(void*);
extern void* gHud;
extern unsigned char* gGraphicsMgr;
extern "C" void fn_801F857C(void*);
extern "C" void fn_8030361C(void);
extern "C" void fn_8038D454(void);
extern "C" void* GetDemoState(void);
extern "C" void DemoState_End(void*, int);
extern unsigned char lbl_8053ACD0;
extern "C" void fn_80139BE8(unsigned char* p) {
    fn_801F857C(*(void**)(p + 8));
    lbl_8053ACD0 = 0;
    fn_8030361C();
    fn_8038D454();
    DemoState_End(GetDemoState(), 1);
    (*(unsigned char**)(gGraphicsMgr + 0x20))[0x235c] = 0;
    (*(unsigned char**)(gGraphicsMgr + 0x20))[0x235d] = 0;
    (*(unsigned char**)(gGraphicsMgr + 0x20))[0x235e] = 0;
    (*(unsigned char**)(gGraphicsMgr + 0x20))[0x235f] = 0;
}

extern "C" void fn_8043D5F0(void*);
extern "C" void fn_8038D4A8(void);
extern "C" void Hud_Draw(void*);
extern "C" void StaffRoll_Draw(void*);
extern "C" void fn_8013B438(void*);
extern "C" void fn_8023F2BC(void);
extern "C" void fn_801F8658(void*);
extern "C" void fn_801902D0(void*);
extern "C" void fn_8016DA6C(void*);
extern "C" void fn_80139C5C(void) {
    fn_8043D5F0(gHud);
    fn_8038D4A8();
}

extern "C" void fn_80139C84(unsigned char* p) {
    Hud_Draw(gHud);
    if (*(void**)(p + 0x2c) != 0) {
        StaffRoll_Draw(*(void**)(p + 0x2c));
    }
}

extern "C" void fn_80139CC4(unsigned char* p) {
    struct VObj { virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0C(); };
    fn_8013B438(gGraphicsMgr);
    (*(VObj**)(p + 0xc))->v0C();
    fn_8013B438(gGraphicsMgr);
    fn_8023F2BC();
    fn_801F8658(*(void**)(p + 8));
    fn_801902D0(*(void**)(p + 0x20));
    if (gGraphicsMgr[0x39] == 0) {
        fn_8016DA6C(*(void**)(p + 0x24));
    }
}

extern "C" void fn_80139D3C(unsigned char* p) {
    if (gGraphicsMgr[0x39] == 0) {
        fn_8016DB60(*(void**)(p + 0x24));
    }
}

extern "C" void fn_80139D70(void) {
    fn_8043D644(gHud);
    Hud_Update(gHud);
}

extern "C" void fn_80139D9C(u8* scene) {
    // Tick the scene and refresh the shared player state unless writes are locked.
    bool locked;
    s32 sceneMode = *(s32*)(gGameContext + 0x4c);
    if (sceneMode != 7 || *(s32*)(gGameContext + 0x60) < 4) {
        if (*(s32*)(gGameContext + 0x4c) == 0xb) {
            locked = true;
        } else {
            locked = gGameContext[0x88] == 2;
        }
        if (!locked && (gGameContext[0x7f] != 0 || (sceneMode != 0xa && sceneMode != 0xc))) {
            goto UPDATE_CORE_ONLY;
        }
    }
    fn_80136500(gGameContext);
    ((VObj2*)*(void**)(scene + 0xc))->v08();
    Players_Update();
    fn_801914C4(*(void**)(scene + 0x20));
    fn_8016DE30(*(void**)(scene + 0x24));
    fn_801F871C(*(void**)(scene + 8));
    fn_80190DC8(*(void**)(scene + 0x20));
    fn_8016DCEC(*(void**)(scene + 0x24));
    UpdateBgTileAnimation(lbl_8053AC98);
    MsgMgr_Update();
    fn_80136364(gGameContext);
    if (*(void**)(scene + 0x2c) != 0) {
        StaffRoll_UpdateLoad(*(void**)(scene + 0x2c));
    }
    goto UPDATE_PLAYER_STATE;
UPDATE_CORE_ONLY:
    Players_Update();
    UpdateBgTileAnimation(lbl_8053AC98);
UPDATE_PLAYER_STATE:
    GetDemoState();
    DemoState_Update();
    *(s32*)(scene + 0x34) += 1;
    u8* stateBase = gGameSharedState;
    u8* playerStateSlot = gGameSharedState;
    for (s32 playerIndex = 0; playerIndex < 4; playerIndex++) {
        void* playerValue = fn_80236100(playerIndex);
        if (gGameContext[0x7f] != 0 && *(s32*)(stateBase + SHARED_STAGE) == 9 && *(s32*)(stateBase + SHARED_STAGE_PART) == 3) {
            locked = true;
        } else {
            locked = false;
        }
        if (!locked) {
            *(void**)(playerStateSlot + SHARED_STATE_OFFSET(0x150)) = playerValue;
        }
        playerValue = fn_80237774(playerIndex);
        if (gGameContext[0x7f] != 0 && *(s32*)(stateBase + SHARED_STAGE) == 9 && *(s32*)(stateBase + SHARED_STAGE_PART) == 3) {
            locked = true;
        } else {
            locked = false;
        }
        if (!locked) {
            *(void**)(playerStateSlot + SHARED_STATE_OFFSET(0x160)) = playerValue;
        }
        playerValue = fn_80235A30(playerIndex);
        if (gGameContext[0x7f] != 0 && *(s32*)(stateBase + SHARED_STAGE) == 9 && *(s32*)(stateBase + SHARED_STAGE_PART) == 3) {
            locked = true;
        } else {
            locked = false;
        }
        if (!locked) {
            *(void**)(playerStateSlot + SHARED_STATE_OFFSET(0x170)) = playerValue;
        }
        playerValue = fn_8023587C(playerIndex);
        if (gGameContext[0x7f] != 0 && *(s32*)(stateBase + SHARED_STAGE) == 9 && *(s32*)(stateBase + SHARED_STAGE_PART) == 3) {
            locked = true;
        } else {
            locked = false;
        }
        if (!locked) {
            *(void**)(playerStateSlot + SHARED_STATE_OFFSET(0x180)) = playerValue;
        }
        playerValue = fn_80235ACC(playerIndex);
        if (gGameContext[0x7f] != 0 && *(s32*)(stateBase + SHARED_STAGE) == 9 && *(s32*)(stateBase + SHARED_STAGE_PART) == 3) {
            locked = true;
        } else {
            locked = false;
        }
        if (!locked) {
            *(void**)(playerStateSlot + SHARED_STATE_OFFSET(0x190)) = playerValue;
        }
        playerStateSlot += 4;
    }
    u8* gameState = gGameContext;
    setUpdateWord(SHARED_STATE_OFFSET(0x1b0), *(void**)(gameState + GAME_CONTEXT_OFFSET(0xf8)), gameState, stateBase);
    setUpdateByte(SHARED_STATE_OFFSET(0x214), gameState[GAME_CONTEXT_OFFSET(0xfc)], gameState, stateBase);
    u8 flags = gGameSharedState[SHARED_FLAG_OFFSET(0x24a)];
    if ((flags & 1) == 0 && (flags & 2) == 0 && (flags & 4) == 0 && (flags & 8) == 0) {
        setUpdateByte(SHARED_STATE_OFFSET(0x215), 1, gameState, stateBase);
    } else {
        setUpdateByte(SHARED_STATE_OFFSET(0x215), 0, gameState, stateBase);
    }
}

extern "C" void fn_8016EDB0(void*);
extern "C" void fn_801F8E4C(void*);
extern "C" void fn_8023F088(void);
extern "C" void fn_8023F78C(void);
extern "C" void fn_8023F728(void);
extern "C" void fn_802A3D80(void*);
extern "C" void fn_8043EDF8(void*);
extern "C" void fn_80439AB0(void*);
extern "C" void fn_8037AFC0(void*);
extern "C" void fn_8019169C(void*);
extern "C" void fn_8038D870(void);
extern "C" unsigned char fn_803B8C90(void);
extern unsigned char* gGameContext;
extern unsigned char gGameSharedState[];
extern "C" void fn_8013A1A4(unsigned char* p) {
    fn_8016EDB0(*(void**)(p + 0x24));
    fn_801F8E4C(*(void**)(p + 8));
    ((VObj*)*(void**)(p + 0xc))->v0C();
    if (gGameContext[0x7e] == 1) {
        fn_8023F088();
    }
    fn_8023F78C();
    fn_8023F728();
    lbl_8053ACD0 = 1;
    fn_802A3D80(*(void**)(p + 0x10));
    fn_8043EDF8(*(void**)(p + 0x14));
    fn_80439AB0(*(void**)(p + 0x18));
    fn_8037AFC0(*(void**)(p + 0x1c));
    fn_8019169C(*(void**)(p + 0x20));
    fn_8038D870();
    *(void**)(p + 0x34) = 0;
    gGameSharedState[SHARED_FLAG_OFFSET(0x240)] = 0;
    *(short*)(gGameSharedState + SHARED_STATE_OFFSET(0x1f4)) = 0;
    *(short*)(gGameSharedState + SHARED_STATE_OFFSET(0x1f6)) = 0;
    *(short*)(gGameSharedState + SHARED_STATE_OFFSET(0x1f8)) = 0;
    *(short*)(gGameSharedState + SHARED_STATE_OFFSET(0x1fa)) = 0;
    gGameSharedState[SHARED_FLAG_OFFSET(0x24f)] = fn_803B8C90();
    gGameSharedState[SHARED_FLAG_OFFSET(0x253)] = 0;
}

extern unsigned char __vt__19ManagerSet_8013A27C[];
extern void* sGameSystemsHeap;
extern s32 sExpHeapFailReported;
extern s8 sExpHeapFailReported_init;
extern "C" void fn_8013A884(const unsigned char* src);
extern "C" void* GetParticleSystem(void);
extern "C" void forceDeleteAllEmitter__17JPAEmitterManagerFv(void*);
extern "C" void AreaEffects_Destroy(void*, int);
extern "C" void fn_80191744(void*, int);
extern "C" void freeAll__7JKRHeapFv(void*);
extern "C" void destroy__7JKRHeapFv(void*);
extern "C" s32 getTotalFreeSize__7JKRHeapFv(void*);
extern "C" s32 getFreeSize__7JKRHeapFv(void*);
extern "C" void* becomeCurrentHeap__7JKRHeapFv(void*);
extern "C" void* __nw__FUlP7JKRHeapi(u32, JKRHeap*, int);
extern "C" void* create__10JKRExpHeapFUlP7JKRHeapb(u32, JKRHeap*, bool);
extern "C" void* fn_802DE64C(void*);
extern "C" void* __ct__9PlayerMgrFv(void*);
extern "C" void* fn_801F9078(void*, JKRHeap*);
extern "C" void* fn_802A3E2C(void*);
extern "C" void* fn_8043F504(void*);
extern "C" void* GameOver_Construct(void*);
extern "C" void* fn_8037B0B8(void*);
extern "C" void* fn_801917E0(void*, JKRHeap*);
extern "C" void* fn_8016F0BC(void*, JKRHeap*);
extern "C" void* fn_8044BDCC(void*);
extern "C" void OSReport(const char*, ...);
extern char sExpHeapCreateFailedMsg[];
extern char sExpHeapCreatedMsg[];
extern "C" void __dl__FPv(void* this_);
#pragma opt_propagation off
extern "C" void* __dt__19ManagerSet_8013A27CFv(unsigned char* managers, s16 deleteFlag) {
	// Clear all emitters before releasing the managers and their heap.

	if (managers != 0) {
		*(void**)managers = __vt__19ManagerSet_8013A27C;
		s32 resetValue = -0x100;
		fn_8013A884((const unsigned char*)&resetValue);

		void* particleSystem = GetParticleSystem();
		forceDeleteAllEmitter__17JPAEmitterManagerFv(*(void**)((char*)particleSystem + 0xc));

		if (((u8*)gGameSharedState)[SHARED_FLAG_OFFSET(0x24b)] != 0) {
			((u8*)gGameSharedState)[SHARED_FLAG_OFFSET(0x24b)] = 0;
		}

		if (*(void**)(managers + 0x2c) != 0) {
			if (*(void**)(managers + 0x2c) != 0) {
				((ManagerDtorObj*)*(void**)(managers + 0x2c))->v08(1);
			}
			*(void**)(managers + 0x2c) = 0;
		}

		if (*(void**)(managers + 0x30) != 0) {
			freeAll__7JKRHeapFv(*(void**)(managers + 0x30));
			destroy__7JKRHeapFv(*(void**)(managers + 0x30));
		}

		getTotalFreeSize__7JKRHeapFv(sGameSystemsHeap);
		AreaEffects_Destroy(*(void**)(managers + 0x24), 1);
		*(void**)(managers + 0x24) = 0;

		getTotalFreeSize__7JKRHeapFv(sGameSystemsHeap);
		fn_80191744(*(void**)(managers + 0x20), 1);
		*(void**)(managers + 0x20) = 0;

		getTotalFreeSize__7JKRHeapFv(sGameSystemsHeap);
		if (*(void**)(managers + 0x1c) != 0) {
			((ManagerDtorObj*)*(void**)(managers + 0x1c))->v08(1);
		}
		*(void**)(managers + 0x1c) = 0;

		getTotalFreeSize__7JKRHeapFv(sGameSystemsHeap);
		if (*(void**)(managers + 0x18) != 0) {
			((ManagerDtorObj*)*(void**)(managers + 0x18))->v08(1);
		}
		*(void**)(managers + 0x18) = 0;

		getTotalFreeSize__7JKRHeapFv(sGameSystemsHeap);
		if (*(void**)(managers + 0x14) != 0) {
			((ManagerDtorObj*)*(void**)(managers + 0x14))->v08(1);
		}
		*(void**)(managers + 0x14) = 0;

		getTotalFreeSize__7JKRHeapFv(sGameSystemsHeap);
		if (*(void**)(managers + 0x10) != 0) {
			((ManagerDtorObj*)*(void**)(managers + 0x10))->v08(1);
		}
		*(void**)(managers + 0x10) = 0;

		getTotalFreeSize__7JKRHeapFv(sGameSystemsHeap);
		if (*(void**)(managers + 0x8) != 0) {
			((ManagerDtorObj*)*(void**)(managers + 0x8))->v08(1);
		}
		*(void**)(managers + 0x8) = 0;

		getTotalFreeSize__7JKRHeapFv(sGameSystemsHeap);
		if (*(void**)(managers + 0x4) != 0) {
			((ManagerDtorObj*)*(void**)(managers + 0x4))->v08(1);
		}
		*(void**)(managers + 0x4) = 0;

		getTotalFreeSize__7JKRHeapFv(sGameSystemsHeap);
		if (*(void**)(managers + 0xc) != 0) {
			((ManagerDtorObj*)*(void**)(managers + 0xc))->v08(1);
		}
		*(void**)(managers + 0xc) = 0;

		u8* gameState = (u8*)gGameSharedState;
		if (*(void**)(gameState + SHARED_SCENE_ARCHIVE) != 0) {
			((ManagerDtorObj*)*(void**)(gameState + SHARED_SCENE_ARCHIVE))->v0C();
			*(void**)(gameState + SHARED_SCENE_ARCHIVE) = 0;
		}

		gameState = (u8*)gGameSharedState;
		if (*(void**)(gameState + SHARED_STATE_OFFSET(0x4c)) != 0) {
			((ManagerDtorObj*)*(void**)(gameState + SHARED_STATE_OFFSET(0x4c)))->v0C();
			*(void**)(gameState + SHARED_STATE_OFFSET(0x4c)) = 0;
		}

		if (deleteFlag > 0) {
			__dl__FPv(managers);
		}
	}
	return managers;
}
#pragma opt_propagation reset
// Builds the in-game systems object: allocates each manager (room manager, PlayerMgr, ...) from
// the scene heap, and on stages 9-3 and 8-2 also carves out a 0x86470-byte expanded heap for an
// extra manager at +0x2c (reporting once if it can't be created).
extern "C" void* GameSystems_Create(u8* systems, JKRHeap* heap) {
    *(void**)systems = __vt__19ManagerSet_8013A27C;
    sGameSystemsHeap = heap;
    getTotalFreeSize__7JKRHeapFv(heap);
    {
        void* obj = __nw__FUlP7JKRHeapi(78480, heap, 0);
        if (obj) obj = fn_802DE64C(obj);
        *(void**)(systems + 12) = obj;
    }
    getTotalFreeSize__7JKRHeapFv(heap);
    {
        void* obj = __nw__FUlP7JKRHeapi(116, heap, 0);
        if (obj) obj = __ct__9PlayerMgrFv(obj);
        *(void**)(systems + 4) = obj;
    }
    getTotalFreeSize__7JKRHeapFv(heap);
    {
        void* obj = __nw__FUlP7JKRHeapi(12384, heap, 0);
        if (obj) obj = fn_801F9078(obj, heap);
        *(void**)(systems + 8) = obj;
    }
    getTotalFreeSize__7JKRHeapFv(heap);
    {
        void* obj = __nw__FUlP7JKRHeapi(40, heap, 0);
        if (obj) obj = fn_802A3E2C(obj);
        *(void**)(systems + 16) = obj;
    }
    getTotalFreeSize__7JKRHeapFv(heap);
    getTotalFreeSize__7JKRHeapFv(heap);
    {
        void* obj = __nw__FUlP7JKRHeapi(704, heap, 0);
        if (obj) obj = fn_8043F504(obj);
        *(void**)(systems + 20) = obj;
    }
    getTotalFreeSize__7JKRHeapFv(heap);
    {
        void* obj = __nw__FUlP7JKRHeapi(96, heap, 0);
        if (obj) obj = GameOver_Construct(obj);
        *(void**)(systems + 24) = obj;
    }
    getTotalFreeSize__7JKRHeapFv(heap);
    {
        void* obj = __nw__FUlP7JKRHeapi(16, heap, 0);
        if (obj) obj = fn_8037B0B8(obj);
        *(void**)(systems + 28) = obj;
    }
    getTotalFreeSize__7JKRHeapFv(heap);
    {
        void* obj = __nw__FUlP7JKRHeapi(2032, heap, 0);
        if (obj) obj = fn_801917E0(obj, heap);
        *(void**)(systems + 32) = obj;
    }
    getTotalFreeSize__7JKRHeapFv(heap);
    {
        void* obj = __nw__FUlP7JKRHeapi(504, heap, 0);
        if (obj) obj = fn_8016F0BC(obj, heap);
        *(void**)(systems + 36) = obj;
    }
    if ((*(s32*)(gGameSharedState + SHARED_STAGE) == 9 && *(s32*)(gGameSharedState + SHARED_STAGE_PART) == 3) ||
        (*(s32*)(gGameSharedState + SHARED_STAGE) == 8 && *(s32*)(gGameSharedState + SHARED_STAGE_PART) == 2)) {
        *(void**)(systems + 0x30) = create__10JKRExpHeapFUlP7JKRHeapb(0x86470, heap, false);
        if (*(void**)(systems + 0x30) == 0) {
            if (sExpHeapFailReported_init == 0) {
                sExpHeapFailReported = 0;
                sExpHeapFailReported_init = 1;
            }
            if (sExpHeapFailReported == 0) {
                sExpHeapFailReported = 1;
                f32 totalFreeKB = (f32)getTotalFreeSize__7JKRHeapFv(heap) / 1024.0f;
                OSReport(sExpHeapCreateFailedMsg, 585.9375 /* 0x86470 / 1024 */, (f32)getFreeSize__7JKRHeapFv(heap) / 1024.0f, totalFreeKB);
            }
        } else {
            OSReport(sExpHeapCreatedMsg);
        }
        becomeCurrentHeap__7JKRHeapFv(heap);
        void* obj = __nw__FUlP7JKRHeapi(STAFF_ROLL_SIZE, heap, 0);
        if (obj) obj = fn_8044BDCC(obj);
        *(void**)(systems + 0x2c) = obj;
    } else {
        *(void**)(systems + 0x30) = 0;
        *(void**)(systems + 0x2c) = 0;
    }
    return systems;
}

extern "C" void fn_8013A884(const unsigned char* src) {
    unsigned char* dst = *(unsigned char**)(gGraphicsMgr + 0x2c);
    dst[4] = src[0];
    dst[5] = src[1];
    dst[6] = src[2];
    dst[7] = src[3];
}

