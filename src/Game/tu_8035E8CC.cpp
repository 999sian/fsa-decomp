#include "types.h"
#include "Game/RegionalOffsets.h"
#include "JSystem/JGeometry/Vec.h"


extern "C" void Actor_PlaySound(void* this_, u32 a, u32 b);
extern "C" void* GetActorPool();
extern "C" void* ActorPool_GetByHandle(void* base, s32 id);
extern "C" void* GetActorPool(void);
extern "C" void __dt__5ActorFv(void* this_, s32 flag);
extern "C" void __dl__FPv(void* p);
extern const f32 lbl_805429A8;
extern const f32 lbl_805429AC;
extern const f32 lbl_805429B0;
extern char lbl_804AD858[];
extern char lbl_804A5958[];
extern "C" void fn_80234810();
extern "C" void fn_802382D0(u32 a, u32 b);
extern "C" void Players_TryHoldAll();
extern "C" void* fn_8035E8CC(void* p, short f) {
    if (p) {
        *(void**)p = lbl_804AD858;
        if (p) {
            *(void**)p = lbl_804A5958;
            __dt__5ActorFv(p, 0);
        }
        if (f > 0) {
            __dl__FPv(p);
        }
    }
    return p;
}

extern "C" void state7__11Unk8035E8CCFv(void* this_) {
    char* p = (char*)this_;
    if (*(f32*)(p + 0x10) < lbl_805429A8) {
        if (*(s32*)(p + 0x244) == 0) {
            *(s32*)(p + 0x244) = 6;
            *(s32*)(p + 0x248) = *(s32*)(p + 0x248) + 1;
            if (*(s32*)(p + 0x248) >= 8) {
                *(s32*)(p + 0x248) = 0;
            }
        }
        *(f32*)(p + 0x10) = *(f32*)(p + 0x10) + lbl_805429AC;
    } else {
        *(u8*)(p + 0x11c) = 0;
    }
}

extern "C" void state6__11Unk8035E8CCFv(void* this_) {
    char* p = (char*)this_;
    void* base = GetActorPool();
    void* found = ActorPool_GetByHandle(base, *(s32*)(p + 0x90));
    if (found != 0) {
        if (*(f32*)((char*)found + 0x10) >= lbl_805429B0) {
            *(s32*)(p + 0x248) = 0;
            *(s32*)(p + 0x250) = 0x3d;
            if (*(s32*)((char*)found + 0x230) == 4 && *(s32*)((char*)found + 0x234) < 0xf0) {
                *(s32*)(p + 0x250) = 0x3f;
            }
        }
    }
    if (*(s32*)(p + 0x238) != 0) {
        *(s32*)(p + 0x248) = 0;
        *(s32*)(p + 0x250) = 0x10;
        *(s32*)(p + 0x230) = *(s32*)(p + 0x230) + 1;
    }
}

extern "C" void state5__11Unk8035E8CCFv(void* this_) {
    char* p = (char*)this_;
    if (*(s32*)(p + 0x234) == 0) {
        *(s32*)(p + 0x230) = *(s32*)(p + 0x230) + 1;
        void* base = GetActorPool();
        void* found = ActorPool_GetByHandle(base, *(s32*)(p + 0x23c));
        if (found != 0) {
            *(s32*)((char*)found + 0x230) = 3;
        }
    }
}

extern "C" void state4__11Unk8035E8CCFv(void* this_) {
    char* p = (char*)this_;
    if (*(s32*)(p + 0x234) == 0) {
        Actor_PlaySound(this_, 0x30085, 0);
        void* base = GetActorPool();
        void* found = ActorPool_GetByHandle(base, *(s32*)(p + 0x23c));
        if (found != 0) {
            *(s32*)((char*)found + 0x238) = 1;
        }
        *(s32*)(p + 0x234) = 0x78;
        *(s32*)(p + 0x230) = *(s32*)(p + 0x230) + 1;
    }
}

extern const f32 lbl_805429B4;
extern const f32 lbl_805429B8;
extern const f32 lbl_805429BC;
extern const f32 lbl_805429CC;
extern const f32 lbl_805429D0;
extern const f32 lbl_805429D4;
extern "C" void state3__11Unk8035E8CCFv(void* this_) {
    char* p = (char*)this_;
    if (*(s32*)(p + 0x234) == 0) {
        *(f32*)(p + 0xc) = *(f32*)(p + 0xc) + lbl_805429B4;
        *(f32*)(p + 0x10) = *(f32*)(p + 0x10) - lbl_805429B8;
        *(s32*)(p + 0x234) = 0x10e;
        *(s32*)(p + 0x230) = *(s32*)(p + 0x230) + 1;
    } else if (*(s32*)(p + 0x234) == 10) {
        Actor_PlaySound(this_, 0x30088, 0);
    }
}

extern "C" void SetPlayerPoseAtPosition(s32 a, void* b, s32 c, s32 d, s32 e, s32 f, s32 g);
extern "C" void state2__11Unk8035E8CCFv(void* this_) {
    s32 i;
    f32 y;
    if (*(s32*)((char*)this_ + 0x234) == 0) {
        *(f32*)((char*)this_ + 0x10) = *(f32*)((char*)this_ + 0x10) + lbl_805429B8;
        SetPlayerPoseAtPosition(0, (char*)this_ + 0xc, *(s32*)((char*)this_ + 0x250) + *(s32*)((char*)this_ + 0x248), 0xff, -0x80, -0x80, 1);
        *(f32*)((char*)this_ + 0x260) = *(f32*)((char*)this_ + 0x10);
        for (i = 0; i < 3; i++) {
            f32 vec[3];
            y = *(f32*)((char*)this_ + 0x260);
            vec[0] = *(f32*)((char*)this_ + 0x254 + i * 4);
            vec[1] = y;
            vec[2] = lbl_805429BC;
            SetPlayerPoseAtPosition(i + 1, vec, *(s32*)((char*)this_ + 0x264) + *(s32*)((char*)this_ + 0x268), 0xff, -0x80, -0x80, 1);
        }
        *(s32*)((char*)this_ + 0x264) = -1;
        *(s32*)((char*)this_ + 0x234) = 0x17c;
        *(s32*)((char*)this_ + 0x230) = *(s32*)((char*)this_ + 0x230) + 1;
    }
}

extern "C" void SpawnParticleEffect(void* this_, f32* pos, u16 id, s32 a, s32 b, s32 c, s32 d, s32 e, f32 f);
extern const f32 lbl_805429C0;
extern const f32 lbl_805429C4;
extern const f32 lbl_805429C8;
static const u16 lbl_80472820[] = {
    0x38a, 0x38b, 0x38c, 0x38d, 0x38e, 0x38f, 0x390, 0x391, 0x392,
    0x393, 0x394, 0x395, 0x2c,  0x2d,  0x2e,  0x2f,  0x30,
};
static inline void spawnEffects(char* p, const JGeometry::TVec3<f32>& pos) {
    for (int i = 0; i < 0x11; i++) {
        s32 id = lbl_80472820[i];
        SpawnParticleEffect(*(void**)(p + 4), (f32*)&pos, id, 1, 1, 0, 0, 1, lbl_805429C8);
    }
}
extern "C" void state1__11Unk8035E8CCFv(void* this_) {
    char* p = (char*)this_;
    if (*(s32*)(p + 0x234) == 0) {
        spawnEffects(p, JGeometry::TVec3<f32>(lbl_805429C0, lbl_805429C4, lbl_805429BC));
        Actor_PlaySound(this_, 0x30087, 0);
        *(s32*)(p + 0x234) = 0x14;
        *(s32*)(p + 0x230) = *(s32*)(p + 0x230) + 1;
    }
}

extern "C" void state0__11Unk8035E8CCFv(char* self) {
    *(f32*)(self + 0x260) = *(f32*)(self + 0x10);
    if (*(f32*)(self + 0x10) >= lbl_805429B0) {
        *(f32*)(self + 0x10) = *(f32*)(self + 0x10) - lbl_805429CC;
        if (*(s32*)(self + 0x244) == 0) {
            *(s32*)(self + 0x244) = 7;
            *(s32*)(self + 0x248) = *(s32*)(self + 0x248) + 1;
            if (*(s32*)(self + 0x248) >= 8) {
                *(s32*)(self + 0x248) = 0;
            }
        }
        *(s32*)(self + 0x268) = *(s32*)(self + 0x248);
    } else {
        *(s32*)(self + 0x268) = 0;
        *(s32*)(self + 0x248) = 0;
        *(s32*)(self + 0x244) = 0;
        char* p = (char*)ActorPool_GetByHandle(GetActorPool(), *(s32*)(self + 0x23c));
        if (p != 0) {
            *(s32*)(p + 0x230) = 2;
        }
        *(s32*)(self + 0x234) = 0x8f;
        *(s32*)(self + 0x230) = *(s32*)(self + 0x230) + 1;
    }
}

extern "C" void fn_8035EE30(void) {
}

struct Unk8035E8CC {
    void state0();
    void state1();
    void state2();
    void state3();
    void state4();
    void state5();
    void state6();
    void state7();
};
typedef void (Unk8035E8CC::*Unk8035E8CCFunc)();
static Unk8035E8CCFunc lbl_804AD7F8[] = {
    &Unk8035E8CC::state0, &Unk8035E8CC::state1, &Unk8035E8CC::state2, &Unk8035E8CC::state3,
    &Unk8035E8CC::state4, &Unk8035E8CC::state5, &Unk8035E8CC::state6, &Unk8035E8CC::state7,
};
extern u8 gGameSharedState[];
extern "C" u8 IsPlayerLinked(s32);
extern "C" s32 GetPlayerLinkTargetIndex(s32);
extern "C" void fn_8035EE34(void* this_) {
    f32* v;
    s32 i;
    f32 pos[3];
    f32 z;
    f32 y;
    if (*(s32*)((char*)this_ + 0x234) != 0) {
        *(s32*)((char*)this_ + 0x234) -= 1;
    }
    if (*(s32*)((char*)this_ + 0x244) != 0) {
        *(s32*)((char*)this_ + 0x244) -= 1;
    }
    (((Unk8035E8CC*)this_)->*lbl_804AD7F8[*(s32*)((char*)this_ + 0x230)])();
    if (*(s32*)((char*)this_ + 0x264) >= 0) {
        SetPlayerPoseAtPosition(0, (char*)this_ + 0xc, *(s32*)((char*)this_ + 0x250) + *(s32*)((char*)this_ + 0x248), 0xff, -0x80, -0x80, 1);
        z = lbl_805429BC;
        v = (f32*)this_;
        for (i = 0; i < 3; i++) {
            y = *(f32*)((char*)this_ + 0x260);
            pos[0] = v[0x254 / 4];
            pos[1] = y;
            pos[2] = z;
            SetPlayerPoseAtPosition(i + 1, pos, *(s32*)((char*)this_ + 0x264) + *(s32*)((char*)this_ + 0x268), 0xff, -0x80, -0x80, 1);
            v++;
        }
    } else {
        s32 t = *(s32*)(gGameSharedState + SHARED_STATE_OFFSET(0x1a4));
        s32 n = t;
        if (t < 0) {
            n = 0;
        }
        if (IsPlayerLinked(n)) {
            n = GetPlayerLinkTargetIndex(n);
        }
        SetPlayerPoseAtPosition(n, (char*)this_ + 0xc, *(s32*)((char*)this_ + 0x250) + *(s32*)((char*)this_ + 0x248), 0xff, -0x80, -0x80, 1);
    }
}

extern "C" void fn_8035EFB4(void* this_) {
    char* p = (char*)this_;
    *(s32*)(p + 0x230) = 0;
    *(s32*)(p + 0x234) = 0;
    *(s32*)(p + 0x238) = 0;
    *(s32*)(p + 0x240) = 0;
    *(s32*)(p + 0x244) = 0;
    *(s32*)(p + 0x248) = 0;
    *(s32*)(p + 0x24c) = 0;
    *(s32*)(p + 0x250) = 0x18;
    fn_80234810();
    fn_802382D0(0, 0);
    Players_TryHoldAll();
    *(f32*)(p + 0x254) = lbl_805429D0 + (*(f32*)(p + 0xc) + lbl_805429BC);
    *(f32*)(p + 0x258) = lbl_805429D0 + (*(f32*)(p + 0xc) + lbl_805429D0);
    *(f32*)(p + 0x25c) = lbl_805429D0 + (*(f32*)(p + 0xc) + lbl_805429D4);
    *(f32*)(p + 0x260) = *(f32*)(p + 0x10);
    *(s32*)(p + 0x264) = 0x18;
    *(s32*)(p + 0x268) = 0;
    *(s32*)(p + 0x26c) = 0;
}
#include "JSystem/JAudio/JASFakeMatchFSA.h"
