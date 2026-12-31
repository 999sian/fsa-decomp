// TU 0x802ecad4-0x802ed140 — Actor 'SDSM' (Sandstorm / Screen-Wide Weather Effect Controller).
#include "Game/esd/types.h"

extern "C" {
void Sdsm_EmptyHook(void) {}
}

struct SdsmMsg { u32 id; };
struct SdsmWaveBase { u8 pad[8]; };
struct SdsmWave : SdsmWaveBase {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void send(SdsmMsg*);
};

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
#include "JSystem/JParticle/JPAEmitter.h"
#include "Game/WaveController.h"


#include "Game/Sdsm.h"

extern const f32 lbl_805413F8;
extern const f32 lbl_805413FC;
extern char* gGraphicsMgr;
extern char* gGameContext;
extern "C" void* GetAreaManager(void);
extern "C" void AreaManager_SetDestination(void* rec, u32 a, u32 b);
extern "C" void GameContext_RequestStateChange(void* obj, int id, int arg);
extern "C" void UpdateEmitterPosition(void* handle, f32* pos, s32 a, s32 b, s32 c);
extern "C" JPABaseEmitter* SpawnParticleEffect(s32 player, f32* pos, f32 scale, s32 id, s32 a, s32 b, s32 c, s32 d, s32 e);
extern "C" u8 Players_TryHoldAll();
extern "C" u8 Players_SetAllHoldMode(s32 a);

static inline void sdsmSetPos(SdsmActor* p) {
    char* cam = *(char**)(gGraphicsMgr + 0x24);
    p->mEffectPos[0] = -*(f32*)(cam + 0x10);
    p->mEffectPos[1] = -*(f32*)(cam + 0x20);
    p->mEffectPos[2] = lbl_805413F8;
}

static inline void sdsmSpawn(SdsmActor* p, s32 a, s32 b, s32 c, s32 d) {
    u32 f = p->mVariantFlags;
    if (f & 1) {
        p->mEmitter = SpawnParticleEffect(p->mRoomId, p->mEffectPos, lbl_805413FC, a, 1, 1, 0, 0, 1);
    } else if (f & 2) {
        p->mEmitter = SpawnParticleEffect(p->mRoomId, p->mEffectPos, lbl_805413FC, b, 1, 1, 0, 0, 1);
    } else if (f & 4) {
        p->mEmitter = SpawnParticleEffect(p->mRoomId, p->mEffectPos, lbl_805413FC, c, 1, 1, 0, 0, 1);
    } else {
        p->mEmitter = SpawnParticleEffect(p->mRoomId, p->mEffectPos, lbl_805413FC, d, 1, 1, 0, 0, 1);
    }
}

// Keep the storm centered on the camera, then change areas after the clearing effect.
extern "C" void Sdsm_Update(SdsmActor* storm) {
    sdsmSetPos(storm);
    UpdateEmitterPosition(storm->mEmitter, storm->mEffectPos, 1, 1, 1);
    if (storm->mEndCountdown != 0) {
        storm->mEndCountdown = storm->mEndCountdown - 1;
        if (storm->mEndCountdown == 0) {
            Players_SetAllHoldMode(0);
            u32 spawnParam = storm->mSpawnParam;
            AreaManager_SetDestination(GetAreaManager(), (spawnParam >> 8) & 0xf, (spawnParam >> 12) & 0xf);
            GameContext_RequestStateChange(gGameContext, 0xd, 0);
        }
    } else {
        if (*(s32*)(gGameContext + 0x4c) != 0xb) {
            SdsmMsg stormSound;
            stormSound.id = SDSM_STORM_SOUND;
            ((SdsmWave*)storm->mWaveCtrl)->send(&stormSound);
        }
        if (storm->mIsCleared == 0 && *((u8*)GetAreaManager() + 0xc9) != 0) {
            storm->mIsCleared = 1;
            storm->mEmitter->becomeInvalidEmitter();
            storm->mEmitter = 0;
            sdsmSpawn(storm, 0x3e9, 0x3e8, 0x3e7, 0x3ea);
            storm->mEndCountdown = SDSM_CLEAR_FRAMES;
            Players_TryHoldAll();
            SdsmMsg clearSound;
            clearSound.id = SDSM_CLEAR_SOUND;
            ((SdsmWave*)storm->mWaveCtrl)->send(&clearSound);
        }
    }
}

extern "C" void ReleaseEmitter(void* handle);
extern "C" void __dt__5ActorFv(void* this_, int how);
extern void* lbl_804AA280[];

struct NonPolyBase {
    void* pad0;
    void* pad1;
};

struct NotifyTarget : NonPolyBase {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9();
    virtual void Notify(int arg);
};

static inline void NotifySub(void* obj, int arg) {
    if (obj) {
        ((NotifyTarget*)obj)->Notify(arg);
    }
}

extern "C" void* fn_802ECD0C(SdsmActor* this_, short how) {
    if (this_) {
        this_->mVtable = lbl_804AA280;
        void* handle = this_->mEmitter;
        if (handle) {
            ReleaseEmitter(handle);
        }
        void* sub = this_->mWaveCtrl;
        if (sub) {
            NotifySub(sub, 1);
        }
        __dt__5ActorFv(this_, 0);
        if (how > 0) {
            operator delete(this_);
        }
    }
    return this_;
}

// SDSM init (vtable slot 1)
extern "C" void fn_802ECDA4(SdsmActor* p) {
    p->mVariantFlags = p->mSpawnParam & 0xF;
    p->mSubVariant = (p->mSpawnParam >> 4) & 0xF;
    sdsmSetPos(p);
    sdsmSpawn(p, 0x3e6, 0x3e5, 0x3e4, 0x3eb);
    p->mEndCountdown = 0;
    p->mIsCleared = 0;
    p->mWaveCtrl = new WaveController(0, 0, 8);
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
