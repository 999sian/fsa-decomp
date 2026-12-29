// TU 0x802ec1d4-0x802ec73c — Actor 'GEN3' (Table-Driven Multi-Actor Spawner).
#include "Game/RegionalOffsets.h"
#include "Game/esd/types.h"
#include "Game/esd/Actor.h"

extern "C" void __dt__5ActorFv(void* this_, int how);
extern void* lbl_804AA1D0[];

struct Gen3VT {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10();
    virtual u8 check();
};

struct Gen3Actor {
    /* 0x000 */ void* mVtable;
    /* 0x004 */ u32 mRoomId;
    /* 0x008 */ u32 mField08;
    /* 0x00C */ f32 mPos[3];
    /* 0x018 */ u8 _pad18[0x90 - 0x18];
    /* 0x090 */ u32 mSpawnParam;
    /* 0x094 */ u8 _pad94[0x230 - 0x94];
    /* 0x230 */ s32 mState;          // 0 = wait switch, 1 = pre-spawn smoke, 2 = spawn actor, 4 = wait reset
    /* 0x234 */ u32 mTypeIndex;      // Unpacked from spawnParam & 0x7F
    /* 0x238 */ s32 mSpawnInterval;  // Unpacked from (spawnParam >> 7) & 0x1FF
    /* 0x23C */ s32 mTotalCount;     // Unpacked from (spawnParam >> 16) & 0xF
    /* 0x240 */ s32 mRepeatMode;     // Unpacked from (spawnParam >> 20) & 0xF
    /* 0x244 */ s32 mSuppressBgm;    // Unpacked from (spawnParam >> 24) & 1
    /* 0x248 */ s32 mRemainingCount;
    /* 0x24C */ s32 mTimer;
    /* 0x250 */ u32 mTargetFourCC;   // Looked up from gGen3SpawnTypes[mTypeIndex]
};

extern "C" void* fn_802EC1D4(Gen3Actor* this_, short how) {
    if (this_) {
        this_->mVtable = lbl_804AA1D0;
        __dt__5ActorFv(this_, 0);
        if (how > 0) {
            operator delete(this_);
        }
    }
    return this_;
}

extern "C" {
void Gen3_EmptyHook(void) {}
}

extern const u32 gGen3SpawnParams[];
extern const f32 lbl_805413F0;
extern char* gSoundMgr;
extern char* gGameContext;
extern "C" void* GetActorPool();
extern "C" s32 ActorPool_FindNextOfType(void* reg, u32 fourCC, s32 prev);
extern "C" s32 Actor_CreateByID(void* base, u32 fourCC, u32 owner, void* posPtr, u32 param, s32 p6, s32 p7);
extern "C" void SpawnParticleEffect(f32 scale, u32 owner, void* pos, s32 id, s32 a, s32 b, s32 c, s32 d, s32 e);
extern "C" void Sound_StartBgm(void* obj, u32 id, s32 a, s32 b);
extern "C" void Actor_Deactivate(void* this_);

// Updates the 'GEN3' spawner state machine: waits for its room switch, plays a smoke effect
// (skipping the wave if 30 instances of the target actor already exist in repeat mode), spawns the
// target actor and starts battle BGM in adventure mode unless suppressed, then deactivates or waits
// for the switch to clear.
extern "C" void Gen3_Update(Gen3Actor* spawner) {
    enum Gen3State {
        STATE_WAIT_SWITCH = 0,
        STATE_PRE_SPAWN = 1,
        STATE_SPAWN = 2,
        STATE_WAIT_RESET = 4
    };
    enum Gen3RepeatMode {
        REPEAT_ONCE = 0,
        REPEAT_ON_TRIGGER = 1
    };
    enum {
        MAX_ACTIVE_INSTANCES = 30,
        GBA_ROOM_START = 8,
        GBA_SMOKE_ACTOR_ID = 'KMRI',
        GBA_SMOKE_PARAM = 3,
        TV_SMOKE_EFFECT_ID = 0x35C,
        PRE_SPAWN_DELAY = 2,
        BGM_BATTLE = 0x1000021,
        GAME_CTX_ADVENTURE_MODE = 0x7F
    };

    s32 countOrParam;
    s32 actorHandle;
    switch (spawner->mState) {
    case STATE_WAIT_SWITCH:
        if (((Gen3VT*)spawner)->check()) {
            spawner->mState = STATE_PRE_SPAWN;
            spawner->mTimer = 1;
        }
        break;
    case STATE_PRE_SPAWN:
        spawner->mTimer = spawner->mTimer - 1;
        if (spawner->mTimer == 0) {
            countOrParam = 0;
            if (spawner->mRepeatMode == REPEAT_ON_TRIGGER) {
                actorHandle = -1;
                for (; countOrParam < MAX_ACTIVE_INSTANCES; countOrParam++) {
                    s32 nextHandle = ActorPool_FindNextOfType(GetActorPool(), spawner->mTargetFourCC, actorHandle);
                    actorHandle = nextHandle;
                    if (nextHandle < 0) {
                        goto spawn_smoke;
                    }
                }
                spawner->mRemainingCount = spawner->mTotalCount;
                spawner->mState = STATE_WAIT_RESET;
                break;
            }
        spawn_smoke:
            countOrParam = spawner->mRoomId;
            if (countOrParam >= GBA_ROOM_START) {
                Actor_CreateByID(GetActorPool(), GBA_SMOKE_ACTOR_ID, countOrParam, spawner->mPos, GBA_SMOKE_PARAM, -1, -1);
            } else {
                SpawnParticleEffect(lbl_805413F0, countOrParam, spawner->mPos, TV_SMOKE_EFFECT_ID, 1, 1, 0, 0, 1);
            }
        }
        spawner->mState = STATE_SPAWN;
        spawner->mTimer = PRE_SPAWN_DELAY;
        break;
    case STATE_SPAWN:
        spawner->mTimer = spawner->mTimer - 1;
        if (spawner->mTimer == 0) {
            countOrParam = gGen3SpawnParams[spawner->mTypeIndex];
            Actor_CreateByID(GetActorPool(), spawner->mTargetFourCC, spawner->mRoomId, spawner->mPos, countOrParam, -1, -1);
            if (*(u32*)(gSoundMgr + SOUND_CURRENT_BGM) != BGM_BATTLE &&
                *(u8*)(gGameContext + GAME_CTX_ADVENTURE_MODE) == 1 &&
                spawner->mSuppressBgm == 0) {
                Sound_StartBgm(gSoundMgr, BGM_BATTLE, 1, 0);
            }
            spawner->mTimer = spawner->mSpawnInterval;
            spawner->mRemainingCount = spawner->mRemainingCount - 1;
            if (spawner->mRemainingCount == 0) {
                s32 repeatMode = spawner->mRepeatMode;
                if (repeatMode == REPEAT_ONCE) {
                    Actor_Deactivate(spawner);
                } else if (repeatMode == REPEAT_ON_TRIGGER) {
                    spawner->mRemainingCount = spawner->mTotalCount;
                    spawner->mState = STATE_WAIT_RESET;
                }
            } else {
                spawner->mState = STATE_PRE_SPAWN;
            }
        }
        break;
    case STATE_WAIT_RESET:
        if (!((Gen3VT*)spawner)->check()) {
            spawner->mState = STATE_WAIT_SWITCH;
        }
        break;
    }
}

extern "C" {
extern u32 gGen3SpawnTypes[0x2e];

// GEN3 init (vtable slot 1)
void Gen3_SetParams(Gen3Actor* p) {
    u32 typeIdx = p->mSpawnParam & 0x7f;
    p->mTypeIndex = typeIdx;
    u32 idx = p->mTypeIndex;
    p->mTargetFourCC = gGen3SpawnTypes[idx];
    p->mSpawnInterval = (p->mSpawnParam >> 7) & 0x1ff;
    p->mTotalCount = (p->mSpawnParam >> 16) & 0xf;
    p->mRepeatMode = (p->mSpawnParam >> 20) & 0xf;
    p->mSuppressBgm = (p->mSpawnParam >> 24) & 0x1;
    p->mRemainingCount = p->mTotalCount;
    p->mTimer = 1;
    p->mState = 0;
}
}

#undef ALIGN_NEXT
#undef ALIGN_PREV
#undef ARRAY_SIZE
#undef ASM
#undef ATTRIBUTE_ALIGN
#undef IS_ALIGNED
#undef IS_NOT_ALIGNED
#undef MACROS_H
#undef MAX
#undef MIN
#undef NULL
#define NULL 0
#define unknown jsys_unknown
#include "JSystem/JAudio/JASFakeMatchFSA.h"
