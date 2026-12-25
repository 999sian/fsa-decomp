// TU 0x802144f0-0x802153a8.
// Function bodies from EverydaySimpleDev/FSA-Decomp (CC0), commit 09725c3.
#include "types.h"
#include "JSystem/JGeometry.h"
#define GAME_ACTOR_USE_SDK_VEC
#include "Game/Actor.h"

// ---- fn_80214900.cpp ----
extern "C" void* SpatialRegistry_GetBase();
extern "C" void* ActorPool_GetByHandle(void* base, s32 id);
extern "C" void* GetActorPool(void);
extern "C" u8 IsGbaRoom(void* p);
extern "C" f32 fn_802F5E9C(void*, const f32*);
extern "C" void UpdateEmitterPosition(void* a, JGeometry::TVec3f* b, s32 c, s32 d, s32 e);
extern const f32 lbl_8053FBBC;
extern const f32 lbl_8053FBC0;
extern char* lbl_8053AB10;
extern "C" void* GetParticleSystem();
extern "C" void fn_800EC240(void* table, s32 id);
extern "C" void fn_801CDC8C(void* this_, s32 event);
extern const f32 lbl_8053FBD0;
extern "C" u8* SpawnParticleEffect(f32 scale, u32 owner, void* pos, s32 id, s32 a, s32 b, s32 c, s32 d, s32 e);
extern "C" void Actor_PlaySound(void* this_, s32 event, s32 arg);
extern "C" s32 Actor_CreateByID(void* mgr, u32 name, u32 id, void* pos, u32 arg5, s32 arg6, s32 arg7);
extern "C" void forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(void* mgr, void* em);

extern "C" void fn_80214900(void* this_) {
    char* p = (char*)this_;
    s32 id = *(s32*)(p + 0x30);
    if (id >= 0) {
        void* base = SpatialRegistry_GetBase();
        void* found = ActorPool_GetByHandle(base, id);
        if (found != 0) {
            *(u8*)((char*)found + 0x11c) = 0;
        }
        *(s32*)(p + 0x30) = -1;
    }
    if (*(u32*)(p + 0x18) != 0) {
        void* table = GetParticleSystem();
        fn_800EC240(*(void**)((char*)table + 0xc), *(s32*)(p + 0x18));
        *(s32*)(p + 0x18) = 0;
    }
    fn_801CDC8C(*(void**)(p + 0x34), 0x4000E);
}

inline void selectPositionOffsets(f32 z, s32& hi, s32& lo) {
    if (z > 0.0f) {
        hi = lo;
        lo = 0;
    }
}

static inline f32 calcLayerOffset(f32 z, s32 b, s32 a) {
    if (z > 0.0f) {
        a++;
        b--;
    }
    return (f32)((a << 10) + (b << 7));
}

extern const f64 lbl_8053FBC8;
#pragma opt_propagation off
extern "C" void fn_80214994(void* this_)
{
	char* p = (char*)this_;
	JGeometry::TVec3f v;
	char* q = *(char**)(p + 0x34);

	v = *(JGeometry::TVec3f*)(q + 0xc);
	v.y += lbl_8053FBBC;
	if (IsGbaRoom(*(void**)(q + 0x4))) {
		s32 id = *(s32*)(p + 0x30);
		if (id >= 0) {
			char* found = (char*)ActorPool_GetByHandle(GetActorPool(), id);
			if (found != 0) {
				*(JGeometry::TVec3f*)(found + 0xc) = v;
			}
		}
	} else {
		if (*(void**)(p + 0x18) != 0) {
			f32 limf = calcLayerOffset(v.z, 1, 0);
			f32 x = v.x;
			f32 y = v.y + limf;
			f32 z = v.z + limf;
			f32 w = fn_802F5E9C(*(void**)(lbl_8053AB10 + 0x20), &v.x);
			z += w - v.z;
			*(f32*)(p + 0x20) = x;
			*(f32*)(p + 0x24) = y;
			*(f32*)(p + 0x28) = z;
			UpdateEmitterPosition(*(void**)(p + 0x18), &v, 0, 1, 1);
		}
	}
}
#pragma opt_propagation reset
extern "C" void fn_80214AF8(void* this_)
{
	char* p = (char*)this_;
	register s32 id = *(s32*)(p + 0x30);
	if (0 <= id) {
		char* found = (char*)ActorPool_GetByHandle(GetActorPool(), id);
		if (found) {
			*(u8*)(found + 0x11c) = 0;
		}
		*(s32*)(p + 0x30) = -1;
	}
	if (*(void**)(p + 0x18) != 0) {
		void* mgr = *(void**)((char*)GetParticleSystem() + 0xc);
		forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(mgr, *(void**)(p + 0x18));
		*(void**)(p + 0x18) = 0;
	}
	fn_801CDC8C(*(void**)(p + 0x34), 0x4000E);

	JGeometry::TVec3f v;
	char* q = *(char**)(p + 0x34);

	v = *(JGeometry::TVec3f*)(q + 0xc);
	v.y += lbl_8053FBBC;
	if (IsGbaRoom(*(void**)(q + 0x4))) {
		*(s32*)(p + 0x30) = Actor_CreateByID(GetActorPool(), 'SLEF', *(u32*)(*(char**)(p + 0x34) + 0x4), &v, 0, -1, -1);
	} else {
		f32 off = calcLayerOffset(v.z, 1, 0);
		f32 x = v.x;
		f32 y = v.y + off;
		f32 z = v.z + off;
		f32 w = fn_802F5E9C(*(void**)(lbl_8053AB10 + 0x20), &v.x);
		z += w - v.z;
		*(f32*)(p + 0x20) = x;
		*(f32*)(p + 0x24) = y;
		*(f32*)(p + 0x28) = z;
		*(u8**)(p + 0x18) = SpawnParticleEffect(lbl_8053FBD0, *(u32*)(*(char**)(p + 0x34) + 0x4), &v, 0x565, 0, 1, 0, (s32)(p + 0x1c), 1);
	}
	Actor_PlaySound(*(void**)(p + 0x34), 0x4000E, 0);
}

extern "C" void forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(void* mgr, void* em);
extern "C" void fn_80214CE4(u8* this_) {
    if (*(u8**)(this_ + 0) != 0) {
        JGeometry::TVec3<f32> pos(*(JGeometry::TVec3<f32>*)(*(u8**)(this_ + 0x34) + 0xc));
        pos.y += -24.0f;
        f32 off = calcLayerOffset(pos.z, 1, 0);
        f32 x = pos.x;
        f32 y = pos.y + off;
        f32 z = pos.z + off;
        f32 d = fn_802F5E9C(*(void**)(lbl_8053AB10 + 0x20), &pos.x) - pos.z;
        *(f32*)(this_ + 0x8) = x;
        *(f32*)(this_ + 0xc) = y;
        z += d;
        *(f32*)(this_ + 0x10) = z;
        UpdateEmitterPosition(*(void**)(this_ + 0), &pos, 0, 1, 1);
        u8* e = *(u8**)(this_ + 0);
        bool del = (*(u32*)(e + 0xf4) & 0x8) != 0 && *(s32*)(e + 0xd0) + *(s32*)(e + 0xdc) == 0;
        if (del && e != 0) {
            void* mgr = *(void**)((char*)GetParticleSystem() + 0xc);
            forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(mgr, *(void**)(this_ + 0));
            *(u8**)(this_ + 0) = 0;
        }
    }
}

// ---- Slk2_InitVtablePairRecord.cpp ----
// Slk2_InitVtablePairRecord(this) - initializes a small record with TWO pointer-typed
// fields (+0x4, +0x1c) - each is installed with an interposed value
// (lbl_8049C178) that's IMMEDIATELY overwritten by a second, final value
// (lbl_804A64A8) - the same base-overridden-by-derived double-install
// pattern documented in project_fsa_multiple_inheritance_pattern.md,
// applied to two separate pointer slots within this one record rather
// than the record's own primary vtable. Also zeroes +0x0/+0x14/+0x18/
// +0x2c/+0x34 and sets +0x30=-1. Embedded by SLK2 at its own +0x4ec.
// Declared as functions (not data objects) so MWCC never treats these
// address-only references as small-data-relative - the actual symbols
// live in plain .data (vtables), not .sdata/.sbss, and a bare `extern
// void*` scalar declaration triggers MWCC's small-data-eligible
// heuristic regardless of the real section (same class of bug as the
// "large-bss-struct declared as bare scalar" case in
// project_fsa_phase4_kickoff.md's second batch).
extern "C" void lbl_8049C178();
extern "C" void lbl_804A64A8();

extern "C" {

void Slk2_InitVtablePairRecord(void* thisPtr) {
	char* p = (char*)thisPtr;
	*(u32*)(p + 0x0) = 0;
	*(void**)(p + 0x4) = (void*)lbl_8049C178;
	*(void**)(p + 0x4) = (void*)lbl_804A64A8;
	*(u8*)(p + 0x14) = 0;
	*(u32*)(p + 0x18) = 0;
	*(void**)(p + 0x1c) = (void*)lbl_8049C178;
	*(void**)(p + 0x1c) = (void*)lbl_804A64A8;
	*(u8*)(p + 0x2c) = 0;
	*(s32*)(p + 0x30) = -1;
	*(u32*)(p + 0x34) = 0;
}

}

extern "C" void __dt__19JPAParticleCallBackFv(void* this_, s16 flag);
extern "C" void __dl__FPv(void* p);
extern "C" void* GetActorPool(void);
extern "C" void Actor_PlaySound(void* this_, s32 id, s32 c);
extern "C" u8* SpawnParticleEffect(f32 scale, u32 owner, void* pos, s32 id, s32 a, s32 b, s32 c, s32 d, s32 e);
extern "C" f32 fn_802F5E9C(void*, const f32*);
extern char* lbl_8053AB10;
class JPABaseEmitter;
class JPAEmitterManager {
public:
    void forceDeleteEmitter(JPABaseEmitter*);
};
extern const f32 lbl_8053FBA0;
extern const f32 lbl_8053FBA4;

static inline void spawn(u8* o, s32 id, s32 f) {
    SpawnParticleEffect(lbl_8053FBA4, *(u32*)(o + 4), o + 0xc, id, 0, f, 0, 0, 1);
}

static inline void spawn2(u8* self, s32 id, s32 f) {
    u8* o = *(u8**)(self + 0x34);
    SpawnParticleEffect(lbl_8053FBA4, *(u32*)(o + 4), o + 0xc, id, 0, f, 0, 0, 1);
}

static inline void spawn3(void* pos, u32 owner, s32 id, s32 f) {
    SpawnParticleEffect(lbl_8053FBA4, owner, pos, id, 0, f, 0, 0, 1);
}

struct CbActor {
    u8 _0[4];
    u32 mId;
    u8 _8[4];
    f32 mPos[3];
};
static inline u32 cbOwner(u8* o) { return ((CbActor*)o)->mId; }
static inline u32& cbOwnerR(u8* o) { return ((CbActor*)o)->mId; }
static inline f32* cbPos(u8* o) { return ((CbActor*)o)->mPos; }
static inline f32* cbPosR(u8* o) { return &((CbActor*)o)->mPos[0]; }

static inline void killEmitter(JPABaseEmitter** pe) {
    if (*pe != 0) {
        JPAEmitterManager* mgr = *(JPAEmitterManager**)((char*)GetParticleSystem() + 0xc);
        mgr->forceDeleteEmitter(*pe);
        *pe = 0;
    }
}

static inline void releaseId(u8* p) {
    s32 id = *(s32*)(p + 0x30);
    if (id >= 0) {
        u8* a = (u8*)ActorPool_GetByHandle(GetActorPool(), id);
        if (a != 0) {
            a[0x11c] = 0;
        }
        *(s32*)(p + 0x30) = -1;
    }
}

static inline void cleanup(u8* p) {
    killEmitter((JPABaseEmitter**)(p + 0));
    releaseId(p);
    killEmitter((JPABaseEmitter**)(p + 0x18));
    fn_801CDC8C(*(void**)(p + 0x34), 0x4000e);
}

static inline u8* findActor(s32 id) {
    return (u8*)ActorPool_GetByHandle(GetActorPool(), id);
}
static inline void releaseHandle(s32& handle) {
    s32 id = handle;
    if (id >= 0) {
        u8* a = (u8*)ActorPool_GetByHandle(GetActorPool(), id);
        if (a != 0) {
            a[0x11c] = 0;
        }
        handle = -1;
    }
}
static inline void releaseFound(s32& handle) {
    s32 id = handle;
    if (id >= 0) {
        u8* a = findActor(id);
        if (a != 0) {
            a[0x11c] = 0;
        }
        handle = -1;
    }
}
static inline void releaseArg(u8* p, s32 id) {
    if (id >= 0) {
        u8* a = findActor(id);
        if (a != 0) {
            a[0x11c] = 0;
        }
        *(s32*)(p + 0x30) = -1;
    }
}

static inline void cbDtor(u8* s) {
    if (s != 0) {
        *(void**)s = (void*)lbl_804A64A8;
        __dt__19JPAParticleCallBackFv(s, 0);
    }
}

// Particle callback that keeps its emitter's particles at mPos (vtable lbl_804A64A8).
struct Slk2EffectCallback {
    ~Slk2EffectCallback() {
        mVtable = (void*)lbl_804A64A8;
        __dt__19JPAParticleCallBackFv(this, 0);
    }

    void* mVtable;
    f32 mPos[3];
    u8 mDisabled;
};

// The effects SLK2 owns at +0x4ec.
struct Slk2EffectGroup {
    ~Slk2EffectGroup() {
        killEmitter(&mEmitter0);
        releaseActor();
        killEmitter(&mEmitter1);
        fn_801CDC8C(mOwner, 0x4000e);
    }

    void releaseActor() {
        s32 id = mActorId;
        if (id >= 0) {
            u8* actor = (u8*)ActorPool_GetByHandle(GetActorPool(), id);
            if (actor != 0) {
                actor[0x11c] = 0;
            }
            mActorId = -1;
        }
    }

    /* 0x00 */ JPABaseEmitter* mEmitter0;
    /* 0x04 */ Slk2EffectCallback mCallback0;
    /* 0x18 */ JPABaseEmitter* mEmitter1;
    /* 0x1C */ Slk2EffectCallback mCallback1;
    /* 0x30 */ s32 mActorId;
    /* 0x34 */ void* mOwner;
};

extern "C" {

void fn_802144F0(u8* this_) {
    Actor_PlaySound(*(void**)(this_ + 0x34), 0x400c3, 0);
    u8* o = *(u8**)(this_ + 0x34);
    JGeometry::TVec3<f32> pos(*(JGeometry::TVec3<f32>*)(o + 0xc));
    pos.y += lbl_8053FBA0;
    SpawnParticleEffect(lbl_8053FBA4, *(u32*)(o + 4), &pos, 0x3cf, 0, 0, 0, 0, 1);
}

void fn_80214578(u8* this_) {
    u8* o = *(u8**)(this_ + 0x34);
    JGeometry::TVec3<f32> pos(*(JGeometry::TVec3<f32>*)(o + 0xc));
    switch (*(s32*)(o + 0x98)) {
    case 0:
        pos.x -= 24.0f;
        break;
    case 1:
        pos.x += 24.0f;
        break;
    case 2:
        pos.x += 2.0f;
        pos.y -= 26.0f;
        break;
    case 3:
        pos.x -= 4.0f;
        pos.y += 18.0f;
        break;
    }
    SpawnParticleEffect(lbl_8053FBA4, *(u32*)(*(u8**)(this_ + 0x34) + 4), &pos, 0xcb, 0, 1, 0, 0, 1);
    SpawnParticleEffect(lbl_8053FBA4, *(u32*)(*(u8**)(this_ + 0x34) + 4), &pos, 0xcc, 0, 1, 0, 0, 1);
}

#pragma opt_propagation off
void fn_802146A4(const u8* this_) {
    const u8* self = this_;
    u8* o = *(u8* const*)(this_ + 0x34);
    int f = 0;
    if (*(u32*)(o + 0x524) & 0x400) {
        f = 1;
    }
    ((u8* (*)(u32, void*, s32, s32, s32, s32, s32, s32, f32))SpawnParticleEffect)(*(u32*)(o + 4), o + 0xc, 0x416, 0, f - 1, 0, 0, 1, lbl_8053FBA4);
    u8* pos = *(u8* const*)(self + 0x34) + 0xc;
    ((u8* (*)(u32, void*, s32, s32, s32, s32, s32, s32, f32))SpawnParticleEffect)(*(u32*)(*(u8* const*)(self + 0x34) + 4), pos, 0x417, 0, f, 0, 0, 1, lbl_8053FBA4);
}
#pragma opt_propagation reset
extern "C" u8* fn_801C0D70(void* o);
extern "C" void fn_801CDCD0(u8* o, u32 owner, void* pos, s32 id);
extern const u16 lbl_8053FB90[3];
extern const u16 lbl_8053FB98[3];
extern "C" void fn_80214740(u8* this_, u32 owner, void* pos, u8 flag) {
    typedef u8* (*SpawnFn)(u32, void*, s32, s32, s32, s32, s32, s32, f32);
    s32 f = 0;
    if (*(u32*)(*(u8**)(this_ + 0x34) + 0x524) & 0x400) {
        f = 1;
    }
    if (*(s32*)(fn_801C0D70(*(u8**)(this_ + 0x34)) + 0x50) >= 0) {
        ((SpawnFn)SpawnParticleEffect)(owner, pos, 0x1d6, 0, f, 0, 0, 1, lbl_8053FBA4);
        ((SpawnFn)SpawnParticleEffect)(owner, pos, 0x1d7, 0, f, 0, 0, 1, lbl_8053FBA4);
        ((SpawnFn)SpawnParticleEffect)(owner, pos, 0x1d8, 0, f, 0, 0, 1, lbl_8053FBA4);
        ((SpawnFn)SpawnParticleEffect)(owner, pos, 0x1d9, 0, f, 0, 0, 1, lbl_8053FBA4);
        Actor_PlaySound(*(void**)(this_ + 0x34), 0x400d6, 0);
    } else {
        const u16* ids = lbl_8053FB90;
        if (flag) {
            ids = lbl_8053FB98;
        }
        ((SpawnFn)SpawnParticleEffect)(owner, pos, ids[0], 0, f - 1, 0, 0, 1, lbl_8053FBA4);
        ((SpawnFn)SpawnParticleEffect)(owner, pos, ids[1], 0, f, 0, 0, 1, lbl_8053FBA4);
        ((SpawnFn)SpawnParticleEffect)(owner, pos, ids[2], 0, f, 0, 0, 1, lbl_8053FBA4);
        s32 id = 0x40048;
        if (flag) {
            id = 0x4004e;
        }
        fn_801CDCD0(*(u8**)(this_ + 0x34), owner, pos, id);
    }
}

#pragma opt_propagation on
extern "C" void fn_80214E50(u8* this_) {
    if (*(u8**)(this_ + 0) == 0) {
        JGeometry::TVec3<f32> pos(*(JGeometry::TVec3<f32>*)(*(u8**)(this_ + 0x34) + 0xc));
        pos.y += -24.0f;
        f32 off = calcLayerOffset(pos.z, 1, 0);
        f32 x = pos.x;
        f32 y = pos.y + off;
        f32 z = pos.z + off;
        f32 d = fn_802F5E9C(*(void**)(lbl_8053AB10 + 0x20), &pos.x) - pos.z;
        *(f32*)(this_ + 0x8) = x;
        *(f32*)(this_ + 0xc) = y;
        z += d;
        *(f32*)(this_ + 0x10) = z;
        *(u8**)(this_ + 0) = SpawnParticleEffect(lbl_8053FBA4, *(u32*)(*(u8**)(this_ + 0x34) + 4), &pos, 0x33b, 0, 1, 0, (s32)(this_ + 4), 1);
        u8* e = *(u8**)(this_ + 0);
        if (e != 0) *(u32*)(e + 0xf4) |= 0x40;
    }
}
void* dtor_80214F9C(void* this_, u16 flag) {
    u8* p;
    if ((p = (u8*)this_) != 0) {
        cleanup(p);
        cbDtor(p + 0x1c);
        cbDtor(p + 0x4);
        if ((s16)flag > 0) {
            __dl__FPv(p);
        }
    }
    return p;
}

void* dtor_802150FC(void* this_, s16 flag) {
    if (this_ != 0) {
        *(void**)this_ = (void*)lbl_804A64A8;
        __dt__19JPAParticleCallBackFv(this_, 0);
        if (flag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

void fn_8021515C(u8* this_, void* emitter, u8* particle) {
    if (this_[0x10] == 0) {
        *(f32*)(particle + 0x18) = *(f32*)(this_ + 0x4);
        *(f32*)(particle + 0x1c) = *(f32*)(this_ + 0x8);
        *(f32*)(particle + 0x20) = *(f32*)(this_ + 0xc);
    }
}

}

#include "JSystem/JAudio/JASFakeMatchFSA.h"
