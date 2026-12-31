// TU 0x802e0ab4-0x802e1b40 (actor PRTC).
// Function bodies from EverydaySimpleDev/FSA-Decomp (CC0), commit 09725c3.
#include "Game/WaveController.h"
#include "Game/esd/types.h"
#include "JSystem/JGeometry/Vec.h"
#define GAME_ACTOR_USE_SDK_VEC
#include "Game/Actor.h"
#include "Game/Prtc.h"

extern "C" u8 fn_802DEBA0(void);

extern "C" {
void* Prtc_dtor(void*, short);
void fn_802E111C(void*);
void fn_802E0AB8(void*);
void Prtc_EmptyHook(void);
void v02__5ActorFv();
void v04__5ActorFv();
void v05__5ActorFv();
void v07__5ActorFv();
void v08__5ActorFv();
void v09__5ActorFv();
void v10__5ActorFUlUl();
void v11__5ActorFv();
void v12__5ActorFv();
void v13__5ActorFv();
void v14__5ActorFv();
void v15__5ActorFv();
void v16__5ActorFv();
void v17__5ActorFiPf();
void v18__5ActorFiPf();
}

void* lbl_804A9AC8[] = {
    0,
    0,
    (void*)Prtc_dtor,
    (void*)fn_802E111C,
    (void*)v02__5ActorFv,
    (void*)fn_802E0AB8,
    (void*)v04__5ActorFv,
    (void*)v05__5ActorFv,
    (void*)Prtc_EmptyHook,
    (void*)v07__5ActorFv,
    (void*)v08__5ActorFv,
    (void*)v09__5ActorFv,
    (void*)v10__5ActorFUlUl,
    (void*)v11__5ActorFv,
    (void*)v12__5ActorFv,
    (void*)v13__5ActorFv,
    (void*)v14__5ActorFv,
    (void*)v15__5ActorFv,
    (void*)v16__5ActorFv,
    (void*)v17__5ActorFiPf,
    (void*)v18__5ActorFiPf,
};


extern "C" void Actor_PlaySound(void* this_, u32 code, u32 z);
extern "C" void* SpawnParticleEffect(s32 room, void* pos, s32 id, s32 a, s32 b, s32 c, s32 d, s32 e, f32 scale);

extern const f32 lbl_805411A8;
extern const f32 lbl_805411AC;

static inline void* PrtcSpawn(char* p, s32 id, s32 a) {
    JGeometry::TVec3<f32> pos(*(f32*)(p + 0xc) + *(f32*)(p + 0x244),
                             *(f32*)(p + 0x10) + *(f32*)(p + 0x248), lbl_805411A8);
    return SpawnParticleEffect(*(s32*)(p + 4), &pos, id, a, 0, 0, 0, 1, lbl_805411AC);
}


static inline void* PrtcSpawnA(char* p, s32 id) {
    JGeometry::TVec3<f32> pos(*(f32*)(p + 0xc) + *(f32*)(p + 0x244),
                             *(f32*)(p + 0x10) + *(f32*)(p + 0x248), lbl_805411A8);
    return SpawnParticleEffect(*(s32*)(p + 4), &pos, id, *(s32*)(p + 0x254), 0, 0, 0, 1, lbl_805411AC);
}

struct NonPolyBase {
    void* pad0;
    void* pad1;
};

struct NotifyTarget : NonPolyBase {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(s32* arg);
    virtual void v4();
    virtual void v5(void* arg);
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void Notify(int arg);
};

static inline void PrtcNotify(char* p) {
    s32 code = 0x30074;
    void* obj = *(void**)(p + 0x230);
    ((NotifyTarget*)obj)->v3(&code);
}

static inline void PrtcNotifyCheck(char* p) {
    s32 phase = *(s32*)(p + 0x250);
    if (phase != 7) {
        if (phase < 7) {
            if (phase >= 6) {
                PrtcNotify(p);
            }
        } else if (phase <= 8) {
            PrtcNotify(p);
        }
    }
}

extern "C" void Actor_PlaySound(void* this_, u32 code, u32 z);
extern "C" void* SpawnParticleEffect(s32 room, void* pos, s32 id, s32 a, s32 b, s32 c, s32 d, s32 e, f32 scale);

// ---- Prtc_EmptyHook.cpp ----
// PRTC (vtable lbl_804A9AC8, ctor fn_80201E80) cluster, part 1/4. No
// separate leading static-init this time - PRTC's cluster begins
// immediately after URAC's tail static-init. Prtc_EmptyHook - empty
// override (bare blr), no extab.
extern "C" {

void Prtc_EmptyHook(void) {}

// Spawn the selected emitter group once, then notify the target for effects 6 and 8.
extern "C" void fn_802E0AB8(void* actor) {
    PrtcActor* effect = (PrtcActor*)actor;
    if (effect->effectType <= 1) {
        Actor_PlaySound(actor, 0x30033, 0);
    }
    switch (effect->state) {
    case PRTC_WAIT:
        if ((u8)((Actor*)actor)->v11()) {
            switch (effect->effectType) {
            case 0:
                effect->emitters[0] = PrtcSpawnA((char*)effect, 0x188);
                effect->emitters[1] = PrtcSpawnA((char*)effect, 0x189);
                effect->emitters[2] = PrtcSpawnA((char*)effect, 0x18a);
                break;
            case 1:
                effect->emitters[0] = PrtcSpawnA((char*)effect, 0x18b);
                effect->emitters[1] = PrtcSpawnA((char*)effect, 0x18c);
                effect->emitters[2] = PrtcSpawnA((char*)effect, 0x18d);
                break;
            case 2:
                effect->emitters[0] = PrtcSpawnA((char*)effect, 0x552);
                break;
            case 3:
                effect->emitters[0] = PrtcSpawnA((char*)effect, 0x17e);
                break;
            case 4:
                effect->emitters[0] = PrtcSpawnA((char*)effect, 0x17f);
                break;
            case 5:
                effect->emitters[0] = PrtcSpawnA((char*)effect, 0x180);
                break;
            case 6:
                effect->emitters[0] = PrtcSpawnA((char*)effect, 0x6e);
                break;
            case 7:
                effect->emitters[0] = PrtcSpawn((char*)effect, 0xa9, -1);
                effect->emitters[1] = PrtcSpawnA((char*)effect, 0xaa);
                break;
            case 8:
                effect->emitters[0] = PrtcSpawnA((char*)effect, 0x6f);
                break;
            }
            effect->state = PRTC_ACTIVE;
        }
        break;
    case PRTC_ACTIVE:
        switch (effect->effectType) {
        case 6:
        case 8:
            PrtcNotify((char*)effect);
            break;
        }
        break;
    }
}

}

// ---- Prtc_dtor_802E1064.cpp ----
extern "C" void ReleaseEmitter(void* handle);
extern "C" void __dt__5ActorFv(void* this_, int how);


static inline void NotifySub(void* obj, int arg) {
    if (obj) {
        ((NotifyTarget*)obj)->Notify(arg);
    }
}

extern "C" void* Prtc_dtor(void* this_, short how) {
    if (this_) {
        *(void**)this_ = lbl_804A9AC8;
        void* h0 = *(void**)((char*)this_ + 0x234);
        if (h0) {
            ReleaseEmitter(h0);
        }
        void* h1 = *(void**)((char*)this_ + 0x238);
        if (h1) {
            ReleaseEmitter(h1);
        }
        void* h2 = *(void**)((char*)this_ + 0x23c);
        if (h2) {
            ReleaseEmitter(h2);
        }
        void* sub = *(void**)((char*)this_ + 0x230);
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

extern f32 lbl_805411B0;
extern f32 lbl_805411B4;
extern "C" void fn_802E111C(void* this_) {
    char* p = (char*)this_;
    *(s32*)(p + 0x250) = *(s32*)(p + 0x90) & 0xff;
    *(s32*)(p + 0x258) = (*(s32*)(p + 0x90) >> 12) & 0xf;
    *(s32*)(p + 0x254) = (*(s32*)(p + 0x90) >> 16) & 0xf;
    *(s32*)(p + 0x25c) = (*(s32*)(p + 0x90) >> 20) & 0xf;
    *(s32*)(p + 0x254) = 1;
    if (fn_802DEBA0()) {
        if (*(s32*)(p + 0x250) == 9) {
            *(s32*)(p + 0x254) = 0;
        }
    }
    if (*(s32*)(p + 0x90) & 0x4000000) {
        *(u8*)(p + 0x260) = 1;
    } else {
        *(u8*)(p + 0x260) = 0;
    }
    *(f32*)(p + 0x244) = lbl_805411A8;
    *(f32*)(p + 0x248) = lbl_805411A8;
    *(f32*)(p + 0x24c) = lbl_805411A8;
    if (*(s32*)(p + 0x90) & 0x800) {
        *(f32*)(p + 0x244) = *(f32*)(p + 0x244) + lbl_805411B0;
    }
    if (*(s32*)(p + 0x90) & 0x400) {
        *(f32*)(p + 0x244) = *(f32*)(p + 0x244) - lbl_805411B0;
    }
    if (*(s32*)(p + 0x90) & 0x200) {
        *(f32*)(p + 0x248) = *(f32*)(p + 0x248) + lbl_805411B4;
    }
    if (*(s32*)(p + 0x90) & 0x100) {
        *(f32*)(p + 0x248) = *(f32*)(p + 0x248) - lbl_805411B4;
    }
    *(void**)(p + 0x234) = 0;
    *(void**)(p + 0x238) = 0;
    *(void**)(p + 0x23c) = 0;
    if (*(s32*)(p + 0x25c) == 0) {
        switch (*(s32*)(p + 0x250)) {
        case 0:
            *(void**)(p + 0x234) = PrtcSpawnA(p, 0x188);
            *(void**)(p + 0x238) = PrtcSpawnA(p, 0x189);
            *(void**)(p + 0x23c) = PrtcSpawnA(p, 0x18a);
            break;
        case 1:
            *(void**)(p + 0x234) = PrtcSpawnA(p, 0x18b);
            *(void**)(p + 0x238) = PrtcSpawnA(p, 0x18c);
            *(void**)(p + 0x23c) = PrtcSpawnA(p, 0x18d);
            break;
        case 2:
            *(void**)(p + 0x234) = PrtcSpawnA(p, 0x552);
            break;
        case 3:
            *(void**)(p + 0x234) = PrtcSpawnA(p, 0x17e);
            break;
        case 4:
            *(void**)(p + 0x234) = PrtcSpawnA(p, 0x17f);
            break;
        case 5:
            *(void**)(p + 0x234) = PrtcSpawnA(p, 0x180);
            break;
        case 6:
            *(void**)(p + 0x234) = PrtcSpawnA(p, 0x6e);
            break;
        case 7:
            *(void**)(p + 0x234) = PrtcSpawn(p, 0xa9, -1);
            *(void**)(p + 0x238) = PrtcSpawnA(p, 0xaa);
            break;
        case 8:
            *(void**)(p + 0x234) = PrtcSpawnA(p, 0x6f);
            break;
        case 9:
            *(void**)(p + 0x234) = PrtcSpawnA(p, 0x185);
            *(void**)(p + 0x238) = PrtcSpawnA(p, 0x186);
            *(void**)(p + 0x23c) = PrtcSpawnA(p, 0x187);
            break;
        case 10:
            *(void**)(p + 0x234) = PrtcSpawn(p, 0x88, -1);
            *(void**)(p + 0x238) = PrtcSpawnA(p, 0x89);
            break;
        }
        *(s32*)(p + 0x240) = 1;
    } else {
        *(s32*)(p + 0x240) = 0;
    }
    WaveController* wc = new WaveController(0, 0, 8);
    *(WaveController**)(p + 0x230) = wc;
}

// Shared JAudio pool __sinit (docs/game/sinit_pools.md). Drop the ESD
// macros/typedefs that clash with the JSystem headers first.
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
