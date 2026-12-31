#include "Game/ArrowSwitch.h"

struct SwtcVec2 {
    f32 x, y;
    SwtcVec2() {}
    SwtcVec2(f32 x_, f32 y_) { set(x_, y_); }
    void set(f32 x_, f32 y_) {
        x = x_;
        y = y_;
    }
    void set(const SwtcVec2& o) {
        x = o.x;
        y = o.y;
    }
    void add(const SwtcVec2& o) {
        x += o.x;
        y += o.y;
    }
};

struct SwtcBox2 {
    SwtcVec2 i, f;
    SwtcBox2() {}
    SwtcBox2(const SwtcBox2& o) {
        i.set(o.i);
        f.set(o.f);
    }
    void addPos(const SwtcVec2& p) {
        i.add(p);
        f.add(p);
    }
};


struct SwtcActorPool {
    s32 unk_0;
    s32 unk_4;
    u8* mActors[0x400];
    s32 mCount;

    s32 getCount() { return mCount; }
    u8* getActor(s32 index) { return mActors[index]; }
};

extern "C" void __dt__5ActorFv(void* this_, int how);
extern "C" void __dl__FPv(void* p);
extern "C" void ReleaseEmitter(void);
extern "C" void* GetParticleSystem(void);
extern "C" void forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(int a, int b);
extern char lbl_804AE678[];
extern "C" void* GetActorPool(void);
extern "C" void* GetAreaManager(void);
extern "C" unsigned char isRoomSwitchSet(void* mgr, unsigned int kind);
extern "C" void Map_SetTileAndSetFlagAtPosition(void* mgr, void* pos, unsigned int room, int value, int kind);
extern "C" void Map_SetTileAndClearFlagAtPosition(void* mgr, void* pos, unsigned int room, int value, int kind);
extern unsigned int lbl_80475138[];
extern void* lbl_8053AC98;
extern "C" void Players_RegisterArea(void* box, s32 room, s32 handle);
extern "C" u8* fn_8020D58C(void);
extern "C" void fn_8020D7D0(void* entry, s32 handle);
extern "C" u8* ActorPool_GetByHandle(void* mgr, s32 id);
extern "C" s32 fn_8023BA68(void* box, s32 room, void* pos, s32 a);
extern "C" s32 fn_801F8108(void* actor, u32 type, s32 handle, f32 radius);
extern "C" void fn_802D78B4(void* mgr, s32 bit, u8 set);
extern "C" s32 SpawnParticleEffect(s32 room, void* pos, f32 scale, s32 id, s32 a, s32 b, s32 c, s32 d, s32 e);
extern "C" void Actor_PlaySound(void* actor, u32 a, s32 b);
extern const f32 lbl_80542F20;
extern const f32 lbl_80542F24;
extern const f32 sArrowSwitchHalfTile;
extern const f32 sArrowSwitchZero;
extern const f32 sArrowSwitchHitMin;
extern const f32 sArrowSwitchHitMax;
extern const f32 sArrowSwitchTileMin;
extern "C" void __dt__5ActorFv(void* p, int how);
extern "C" void fn_80375970(int param_1) {
    if (*(unsigned int*)(param_1 + 0x230) != 0) {
        void* emitter_mgr = GetParticleSystem();
        forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(
            *(int*)((char*)emitter_mgr + 0xc),
            *(unsigned int*)(param_1 + 0x230)
        );
        *(unsigned int*)(param_1 + 0x230) = 0;
    }
    *(char*)(param_1 + 0x11c) = 0;
}

// Toggle the switch when an arrow hits it and maintain its active particle effect.
extern "C" void fn_803759C4(u8* arrowSwitch) {
    SwtcVec2 position(*(f32*)(arrowSwitch + 0xc), *(f32*)(arrowSwitch + 0x10));
    SwtcBox2 worldBounds(*(SwtcBox2*)(arrowSwitch + 0x60));
    worldBounds.addPos(position);
    Players_RegisterArea(&worldBounds, *(s32*)(arrowSwitch + 4), *(s32*)(arrowSwitch + 0x198));
    {
        s32 switchHandle = *(s32*)(arrowSwitch + 0x198);
        u8* hitRectManager = fn_8020D58C();
        fn_8020D7D0(hitRectManager + 4 + hitRectManager[0] * 0x784, switchHandle);
    }
    s32 latchedArrowHandle = *(s32*)(arrowSwitch + 0x250);
    if (latchedArrowHandle != -1) {
        u8* arrow = ActorPool_GetByHandle(GetActorPool(), latchedArrowHandle);
        if (arrow != 0 && *(u32*)(arrow + 0x1a0) == 'ARRW') {
            return;
        }
        *(s32*)(arrowSwitch + 0x250) = -1;
    }
    switch (*(s32*)(arrowSwitch + 0x234)) {
    case 0:
        if (*(s32*)(arrowSwitch + 0x238) != 0) {
            *(s32*)(arrowSwitch + 0x238) -= 1;
        } else {
            fn_8023BA68(&worldBounds, *(s32*)(arrowSwitch + 4), &position, 1);
            s32 overlappingArrowHandle = fn_801F8108(arrowSwitch, 'ARRW', -1, lbl_80542F24);
            if (overlappingArrowHandle >= 0) {
                u8* arrow = ActorPool_GetByHandle(GetActorPool(), overlappingArrowHandle);
                if (arrow != 0 && *(u32*)(arrow + 0x1a0) == 'ARRW') {
                    arrowSwitch[0x244] ^= 1;
                    *(s32*)(arrowSwitch + 0x250) = overlappingArrowHandle;
                    if (*(s32*)(arrowSwitch + 0x23c) >= 3) {
                        void* stage = GetAreaManager();
                        u8 switchOn = *(volatile u8*)(arrowSwitch + 0x244);
                        fn_802D78B4(stage, *(s32*)(arrowSwitch + 0x248), switchOn);
                    }
                    if (*(s32*)(arrowSwitch + 0x23c) == 0 || *(s32*)(arrowSwitch + 0x23c) == 4) {
                        ((Actor*)arrowSwitch)->v10(0xff, 1);
                        Map_SetTileAndSetFlagAtPosition(lbl_8053AC98, arrowSwitch + 0xc, 0, *(s32*)(arrowSwitch + 4), 0x35);
                        SpawnParticleEffect(*(s32*)(arrowSwitch + 4), arrowSwitch + 0xc, lbl_80542F20, 0x181, 0, 0, 0, 0, 1);
                        Actor_PlaySound(arrowSwitch, 0x3008f, 0);
                        *(s32*)(arrowSwitch + 0x234) = 2;
                    } else {
                        if (*(s32*)(arrowSwitch + 0x23c) == 2) {
                            *(s32*)(arrowSwitch + 0x234) = 1;
                            *(s32*)(arrowSwitch + 0x238) = *(s32*)(arrowSwitch + 0x24c);
                        } else {
                            *(s32*)(arrowSwitch + 0x238) = 0x19;
                        }
                        if (arrowSwitch[0x244] == 0) {
                            ((Actor*)arrowSwitch)->v10(0xff, 0);
                            Map_SetTileAndClearFlagAtPosition(lbl_8053AC98, arrowSwitch + 0xc, 0, *(s32*)(arrowSwitch + 4), 0xac);
                        } else {
                            ((Actor*)arrowSwitch)->v10(0xff, 1);
                            Map_SetTileAndSetFlagAtPosition(lbl_8053AC98, arrowSwitch + 0xc, 0, *(s32*)(arrowSwitch + 4), 0x35);
                            SpawnParticleEffect(*(s32*)(arrowSwitch + 4), arrowSwitch + 0xc, lbl_80542F20, 0x181, 0, 0, 0, 0, 1);
                            Actor_PlaySound(arrowSwitch, 0x3008f, 0);
                        }
                    }
                }
            }
        }
        break;
    case 1:
        if (*(s32*)(arrowSwitch + 0x238) != 0) {
            *(s32*)(arrowSwitch + 0x238) -= 1;
            if (*(s32*)(arrowSwitch + 0x238) == 0) {
                *(s32*)(arrowSwitch + 0x234) = 0;
                ((Actor*)arrowSwitch)->v10(0xff, 0);
                Map_SetTileAndClearFlagAtPosition(lbl_8053AC98, arrowSwitch + 0xc, 0, *(s32*)(arrowSwitch + 4), 0xac);
                arrowSwitch[0x244] = 0;
            }
        }
        break;
    case 2:
        arrowSwitch[0x244] = 1;
        break;
    }
    if (arrowSwitch[0x244] == 1) {
        if (*(u32*)(arrowSwitch + 0x230) == 0) {
            *(u32*)(arrowSwitch + 0x230) = SpawnParticleEffect(*(s32*)(arrowSwitch + 4), arrowSwitch + 0xc, lbl_80542F20, 0x182, 0, 0, 0, 0, 1);
        }
    } else {
        if (*(u32*)(arrowSwitch + 0x230) != 0) {
            void* particleSystem = GetParticleSystem();
            forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(*(int*)((char*)particleSystem + 0xc), *(u32*)(arrowSwitch + 0x230));
            *(u32*)(arrowSwitch + 0x230) = 0;
        }
    }
}

extern "C" void* fn_80375DBC(void* param_1, short param_2) {
    if (param_1 != 0) {
        *(void**)param_1 = (void*)lbl_804AE678;
        void* val = *(void**)((char*)param_1 + 0x230);
        if (val != 0) {
            ((void (*)(void*))ReleaseEmitter)(val);
            *(void**)((char*)param_1 + 0x230) = 0;
        }
        __dt__5ActorFv(param_1, 0);
        if (param_2 > 0) {
            __dl__FPv(param_1);
        }
    }
    return param_1;
}

extern "C" void* GetActorPool(void);
extern "C" void* GetAreaManager(void);
extern "C" unsigned char isRoomSwitchSet(void* mgr, unsigned int kind);
extern "C" void Map_SetTileAndSetFlagAtPosition(void* mgr, void* pos, unsigned int room, int value, int kind);
extern unsigned int lbl_80475138[];
extern void* lbl_8053AC98;
// A lock's spawn parameter holds four 5-bit switch numbers (see lbl_80475138) and, at the top, its own.
static inline u32 GetLockParamBits(u8* lock) { return *(u32*)(lock + 0x90); }
static inline u32 GetLockSwitchNo(u32 param, s32 index) {
    return (param >> lbl_80475138[index]) & 0x1f;
}

extern "C" void fn_80375E38(char* param_1) {
    s32 i;
    s32 count = ((SwtcActorPool*)GetActorPool())->getCount();
    for (i = 0; i < count; i++) {
        u8* actor = ((SwtcActorPool*)GetActorPool())->getActor(i);
        if (actor != 0 && (*(u32*)(actor + 0x1a0) == 'SWT4' || *(u32*)(actor + 0x1a0) == 'LOSW')
            && *(s32*)(param_1 + 0x170) == *(s32*)(actor + 0x170)) {
            u32 bits = GetLockParamBits(actor);
            u32 kind = bits >> 27;
            for (s32 j = 0; j < 4; j++) {
                if (*(u32*)(param_1 + 0x248) == GetLockSwitchNo((u32)bits, j)) {
                    *(u32*)(param_1 + 0x254) = kind;
                    if (isRoomSwitchSet(GetAreaManager(), *(u32*)(param_1 + 0x254))) {
                        Map_SetTileAndSetFlagAtPosition(lbl_8053AC98, param_1 + 0xc, 0, *(s32*)(param_1 + 4), 0x35);
                        *(u32*)(param_1 + 0x234) = 2;
                        break;
                    }
                }
            }
        }
    }
}

extern void* gGameContext;
extern "C" unsigned char fn_802D7888(void* mgr, unsigned int id);
extern "C" unsigned char Game_CountActivePlayers(void* game);
extern "C" void Map_SetTileAndClearFlagAtPosition(void* mgr, void* pos, unsigned int room, int value, int kind);
// Set the arrow switch tile from the player count and saved room switch.
extern "C" void ArrowSwitch_Init(ArrowSwitch* sw) {
    u8 playerCount;
    int enabled;
    void* area;

    sw->mPos.x += sArrowSwitchHalfTile;
    sw->mPos.y += sArrowSwitchHalfTile;
    sw->mVel.x = sArrowSwitchZero;
    sw->mVel.y = sArrowSwitchZero;
    sw->mVel.z = sArrowSwitchZero;
    sw->mHitBoxMinX = sArrowSwitchHitMin;
    sw->mHitBoxMinY = sArrowSwitchHitMin;
    sw->mHitBoxMaxX = sArrowSwitchHitMax;
    sw->mHitBoxMaxY = sArrowSwitchHitMax;
    sw->field_7C.y = sArrowSwitchTileMin;
    sw->field_7C.z = sArrowSwitchTileMin;
    sw->field_88 = sArrowSwitchHalfTile;
    sw->field_8C = sArrowSwitchHalfTile;
    sw->mArrowHandle = -1;
    sw->mDuration = sw->field_90 & 0xfff;
    sw->mMode = (sw->field_90 >> 12) & 7;
    sw->mRoomSwitch = sw->field_90 >> 27;
    sw->mPlayerFilter = (sw->field_90 >> 25) & 3;
    sw->mTimer = 0;
    sw->v10(0xff, 0);
    sw->mOn = 0;
    sw->mState = ArrowSwitch::Ready;
    sw->mEmitter = 0;

    playerCount = (u8)Game_CountActivePlayers(gGameContext);
    enabled = 0;
    if (sw->mPlayerFilter == ArrowSwitch::AnyCount) {
        enabled = 1;
    } else if (sw->mPlayerFilter == ArrowSwitch::SkipTwo) {
        if (playerCount != 2) {
            enabled = 1;
        }
    } else if (sw->mPlayerFilter == ArrowSwitch::SkipTwoOrThree) {
        if (1 < (u8)(playerCount - 2U)) {
            enabled = 1;
        }
    } else if (sw->mPlayerFilter == ArrowSwitch::AllCounts) {
        enabled = 1;
    }
    if (enabled == 1) {
        if (sw->mMode >= ArrowSwitch::FirstPersistentMode) {
            area = GetAreaManager();
            if (isRoomSwitchSet(area, sw->mRoomSwitch) == 1) {
                Map_SetTileAndSetFlagAtPosition(lbl_8053AC98, &sw->mPos, 0, sw->mRoom, ArrowSwitch::OnTile);
                sw->v10(0xff, 1);
                if (sw->mMode == ArrowSwitch::PersistentLatch) {
                    sw->mState = ArrowSwitch::Latched;
                } else {
                    sw->mOn = 1;
                }
                return;
            }
        }
        Map_SetTileAndClearFlagAtPosition(lbl_8053AC98, &sw->mPos, 0, sw->mRoom, ArrowSwitch::OffTile);
    } else {
        Map_SetTileAndSetFlagAtPosition(lbl_8053AC98, &sw->mPos, 0, sw->mRoom, ArrowSwitch::OnTile);
        sw->v10(0xff, 1);
        sw->mState = ArrowSwitch::Latched;
        sw->mOn = 1;
    }
}

// Shared JAudio pool __sinit (docs/game/sinit_pools.md).
#include "JSystem/JAudio/JASFakeMatchFSA.h"

