// TU 0x802f4aec-0x802f5040 — Actor 'GSCK' (3-Switch Synchronized Countdown Gate).
#include "Game/esd/types.h"

extern "C" void __dt__5ActorFv(void* this_, int how);
void operator delete(void* p);
extern void* lbl_804AA800[];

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
#ifndef unknown
#define unknown jsys_unknown
#endif
#include "JSystem/JGeometry/Vec.h"
typedef JGeometry::TVec3<f32> GsckVec;

struct GsckActor {
    /* 0x000 */ void* mVtable;
    /* 0x004 */ u8 _pad04[0x90 - 0x04];
    /* 0x090 */ u32 mSpawnParam;
    /* 0x094 */ u8 _pad94[0x230 - 0x94];
    /* 0x230 */ s32 mState;       // 0 = waiting for 3 switches, 1 = locking, 2 = counting 1..13, 3 = finishing
    /* 0x234 */ s32 mCountStep;   // 0..13 (displayed as 0xDB + mCountStep above players)
    /* 0x238 */ s32 mStepTimer;
};

extern "C" void* fn_802F4AEC(GsckActor* this_, short how) {
    if (this_) {
        this_->mVtable = lbl_804AA800;
        __dt__5ActorFv(this_, 0);
        if (how > 0) {
            operator delete(this_);
        }
    }
    return this_;
}

extern "C" {
void Gsck_EmptyHook(void) {}
}

extern char* gGraphicsMgr;
extern "C" void* GetAreaManager(void);
extern "C" u8 AreaManager_IsSwitchSet(void* rec, u32 sw);
extern "C" void AreaManager_SetSwitch(void* rec, u32 sw, s32 on);
extern "C" u8 Players_TryHoldAll();
extern "C" GsckVec* GetPlayerPosition(s32 player);
extern "C" void Camera_AddFocusPoint(void* obj, GsckVec pos);
extern "C" void SetPlayerPoseAtPosition(s32 player, GsckVec pos, s32 id, s32 a, s32 b, s32 c, s32 d);
extern "C" void PlayPlayerSoundByIndex(s32 player, s32 id);
extern "C" u8 Players_SetAllHoldMode(s32 a);
extern "C" void Actor_PlayJingle(void* this_, s32 id);
extern "C" void detach__5ActorFv(void* this_);

// GSCK update (vtable slot 3): once its three switches are set (and its own "done" switch isn't),
// waits for the players to be free, then poses every player through a 13-step countdown, and
// finally sets the done switch and removes itself.
extern "C" void Gsck_Update(GsckActor* gsck) {
    s32 player;
    u32 doneSwitch;
    u32 params;
    u32 switch2;
    u32 switch3;
    params = gsck->mSpawnParam;
    doneSwitch = (params >> 7) & 0x1f;
    switch (gsck->mState) {
    case 0: {
        switch2 = (params >> 17) & 0x1f;
        switch3 = (params >> 12) & 0x1f;
        if (AreaManager_IsSwitchSet(GetAreaManager(), (params >> 22) & 0x1f) &&
            AreaManager_IsSwitchSet(GetAreaManager(), switch2) &&
            AreaManager_IsSwitchSet(GetAreaManager(), switch3)) {
            if (!AreaManager_IsSwitchSet(GetAreaManager(), doneSwitch)) {
                if (Players_TryHoldAll()) {
                    gsck->mState = 2;
                    gsck->mCountStep = 0;
                    gsck->mStepTimer = 30;
                } else {
                    gsck->mState = 1;
                }
            } else {
                detach__5ActorFv(gsck);
            }
        }
        break;
    }
    case 1:
        if (Players_TryHoldAll()) {
            gsck->mState = 2;
            gsck->mCountStep = 0;
            gsck->mStepTimer = 30;
        }
        break;
    case 2:
        for (player = 0; player < 4; player++) {
            Camera_AddFocusPoint(*(void**)(gGraphicsMgr + 0x24), *GetPlayerPosition(player));
        }
        gsck->mStepTimer = gsck->mStepTimer - 1;
        if (gsck->mStepTimer == 0) {
            gsck->mCountStep = gsck->mCountStep + 1;
            for (player = 0; player < 4; player++) {
                SetPlayerPoseAtPosition(player, *GetPlayerPosition(player), gsck->mCountStep + 0xdb, 0xff, -0x80, -0x80, 1);
                if (gsck->mCountStep == 1) {
                    PlayPlayerSoundByIndex(player, 0x10001);
                }
            }
            gsck->mStepTimer = 2;
            if (gsck->mCountStep == 13) {
                gsck->mState = 3;
                gsck->mStepTimer = 10;
            }
        }
        break;
    case 3:
        for (player = 0; player < 4; player++) {
            Camera_AddFocusPoint(*(void**)(gGraphicsMgr + 0x24), *GetPlayerPosition(player));
        }
        if (gsck->mStepTimer == 0) {
            if (Players_SetAllHoldMode(0)) {
                AreaManager_SetSwitch(GetAreaManager(), doneSwitch, 1);
                Actor_PlayJingle(gsck, 3);
                detach__5ActorFv(gsck);
            }
        } else {
            gsck->mStepTimer = gsck->mStepTimer - 1;
        }
        break;
    }
}

struct ActorSlot5 {
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void slot5();
};

// GSCK init (vtable slot 1)
extern "C" void fn_802F4DE8(GsckActor* this_) {
    this_->mState = 0;
    ((ActorSlot5*)this_)->slot5();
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
