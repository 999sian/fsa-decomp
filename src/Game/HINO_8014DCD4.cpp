#include "types.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JMath/JMath.h"

extern "C" char lbl_80465D60[];
extern "C" const f32 lbl_8053D1D0;
extern "C" const f32 lbl_8053D1D4;
extern "C" void fn_801F06F0(void* this_, const char* str, s32 a, s32 b, s32 c, f32 f1, f32 f2);
extern "C" void fn_8014DCD4(u8* this_) {
    fn_801F06F0(this_, lbl_80465D60, *(s32*)(this_ + 0x264) + 0x2b, 0, 7, 1.0f, 1.0f);
}

extern "C" void* fn_801F856C(void);
extern "C" void* fn_801F666C(void* reg, s32 id);
extern "C" s32 fn_801F0E34(void* a, u32 code, u32 z);
extern "C" f32 lbl_8053D1EC;
extern "C" const f32 lbl_8053D1DC;
extern "C" const f32 lbl_8053D210;
extern "C" const f32 lbl_8053D21C;
extern "C" const f32 lbl_8053D250;
extern "C" const f32 lbl_8053D254;

struct HinoRandom {
    u32 seed;
    f32 get_ufloat_1() {
        union { f32 f; u32 s; } out;
        seed = seed * 0x19660d + 0x3c6ef35f;
        out.s = (seed >> 9) | 0x3f800000;
        return out.f - lbl_8053D1D0;
    }
};
struct HinoGame { u8 pad[0xb4]; HinoRandom rnd; };
extern HinoGame* lbl_8053AAF8;

struct HinoRect {
    f32 x0;
    f32 y0;
    f32 x1;
    f32 y1;
};

struct HinoActor {
    /* 0x000 */ void* vtbl;
    /* 0x004 */ s32 mRoom;
    /* 0x008 */ u8 pad008[4];
    /* 0x00C */ JGeometry::TVec3f mPos;
    /* 0x018 */ u8 pad018[0x24];
    /* 0x03C */ JGeometry::TVec3f mVel;
    /* 0x048 */ u8 pad048[0x48];
    /* 0x090 */ u32 mSpawnParam;
    /* 0x094 */ u8 pad094[4];
    /* 0x098 */ s32 mDir;
    /* 0x09C */ s32 mHitActorId;
    /* 0x0A0 */ u8 pad0A0[0x10];
    /* 0x0B0 */ u32 mFieldB0;
    /* 0x0B4 */ u8 pad0B4[8];
    /* 0x0BC */ s32 mFieldBC;
    /* 0x0C0 */ u8 pad0C0[0x48];
    /* 0x108 */ s32 mPriority;
    /* 0x10C */ u8 pad10C[8];
    /* 0x114 */ s32 mHitType;
    /* 0x118 */ u8 pad118[0x80];
    /* 0x198 */ s32 mField198;
    /* 0x19C */ u8 pad19C[0x94];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 mTimer0;
    /* 0x238 */ s32 mTimer1;
    /* 0x23C */ s32 mTimer2;
    /* 0x240 */ s32 mTimer3;
    /* 0x244 */ s32 mTimer4;
    /* 0x248 */ s32 mStep;
    /* 0x24C */ s32 mCount;
    /* 0x250 */ s32 mChildId;
    /* 0x254 */ s32 mGrabId;
    /* 0x258 */ s32 mField258;
    /* 0x25C */ s32 mField25C;
    /* 0x260 */ s32 mField260;
    /* 0x264 */ s32 mAnim;
    /* 0x268 */ s32 mTargetId;
    /* 0x26C */ u16 mAngle;
    /* 0x26E */ u16 mThrowAngle;
    /* 0x270 */ JGeometry::TVec3f mMove;
    /* 0x27C */ JGeometry::TVec3f mThrow;
};

extern "C" s32 lbl_8049F840[];
extern "C" f32 lbl_8053D1E0;
extern "C" f32 lbl_8053D1E4;
extern "C" f32 lbl_8053D1E8;
extern "C" const f32 lbl_8053D1D8;
extern "C" const f32 lbl_8053D1F0;
extern "C" const f32 lbl_8053D1F4;
extern "C" const f32 lbl_8053D1F8;
extern "C" const f32 lbl_8053D1FC;
extern "C" const f32 lbl_8053D200;
extern "C" const f32 lbl_8053D204;
extern "C" const f32 lbl_8053D208;
extern "C" const f32 lbl_8053D20C;
extern "C" const f32 lbl_8053D214;
extern "C" const f32 lbl_8053D218;
extern "C" const f32 lbl_8053D220;
extern "C" const f32 lbl_8053D224;
extern "C" const f32 lbl_8053D228;
extern "C" const f32 lbl_8053D22C;
extern "C" const f32 lbl_8053D230;
extern "C" const f32 lbl_8053D234;
extern "C" const f32 lbl_8053D238;
extern "C" const f32 lbl_8053D23C;
extern "C" const f32 lbl_8053D240;
extern "C" void* fn_8023E724(s32 i);
extern "C" u8 fn_801F2618(void* this_, void* out, s32 a);
extern "C" int fn_8022F784(int index, int a0, const JGeometry::TVec3<f32>& a1);
extern "C" s32 fn_801F3D94(void* a, u8 b);
extern "C" void fn_801EEC98(void*, s32, u16*, s32*, f32*, s32*, s32, s32);
extern "C" u8 fn_801F2DB4(void* this_, u32 a, u32 b, void* c);
extern "C" u8 fn_801F2FAC(void* a);
extern "C" s32 fn_801F285C(void*, s32, s32, s32, s32);
extern "C" void fn_801F71A4(f32* p, f32 a, f32 b, f32 c);
extern "C" s32 fn_80237774(s32 i);
extern "C" s32 fn_80236228(s32 i);
extern "C" u8 fn_80236BEC(s32 i);
extern "C" void fn_801F2B7C(void* this_, s32 a, s32 b, s32 c);
extern "C" u8 fn_801F6758(void*, f32, s32);
extern "C" void* fn_802D6A9C(void);
extern "C" void* fn_8022C5EC(s32 i, s32 a);
extern "C" s32 fn_801F8544(void* mgr, u32 tag, s32 room, void* pos, s32 n);
extern "C" void fn_802362C4(s32 i, s32 n);
extern "C" u8 fn_80236B50(s32 i);
extern "C" u8 fn_80230188(s32 i);
extern "C" u8 fn_8022DCD8(s32 i);
extern "C" u8 fn_8022F478(s32 i);
extern "C" u8 fn_8022D534(s32 i);
extern "C" u8 fn_8022F8AC(s32 i, s32 a);
extern "C" u8 fn_8022F948(s32 i, s32 a);
extern "C" void fn_8022F820(s32 i, s32 a, void* pos);
extern "C" s32 fn_801F6874(s32 dir);
extern "C" s32 Actor_CreateByID(void* mgr, u32 id, s32 room, void* pos, u32 param, s32 a, s32 b);

static inline HinoRect* hinoRoomRect(s32 room) {
    u8* mgr = (u8*)fn_802D6A9C();
    if (room < 8) {
        return (HinoRect*)(mgr + 0xcc);
    }
    return (HinoRect*)(mgr + 0xdc);
}

static inline bool hinoThrowGrabbed(HinoActor* self) {
    JGeometry::TVec3f v;
    v.z = lbl_8053D1D4;
    v.y = lbl_8053D1D4;
    v.x = lbl_8053D1D4;
    if (self->mDir == 2) {
        v.x = lbl_8053D1D4;
        v.y = lbl_8053D1E0;
        v.z = lbl_8053D1D4;
    } else {
        v.x = lbl_8053D1D4;
        v.y = lbl_8053D1E4;
        v.z = lbl_8053D1D4;
    }
    if (self->mGrabId >= 0) {
        f32 ox = self->mPos.x;
        f32 oy = self->mPos.y;
        f32 oz = self->mPos.z;
        f32* t = (f32*)fn_8023E724(self->mGrabId);
        self->mPos.x = t[0];
        self->mPos.y = t[1];
        self->mPos.z = t[2];
        if (fn_801F2618(self, 0, 0)) {
            f32 ang = JMath::atanTable_.atan2_(ox - self->mPos.x, oy - self->mPos.y);
            s32 idx = (s32)(ang * lbl_8053D1E8);
            v.x = lbl_8053D1EC * JMath::sincosTable_.sinShort(idx);
            v.y = lbl_8053D1EC * JMath::sincosTable_.cosShort(idx);
        }
        self->mPos.x = ox;
        self->mPos.y = oy;
        self->mPos.z = oz;
        if ((u8)fn_8022F784(self->mGrabId, self->mField198, v)) {
            return true;
        }
    }
    return false;
}

extern "C" void fn_8014DD14(u8* this_) {
    u8* self = this_;
    if (*(u32*)(self + 0x90) == 1) {
        if (*(f32*)(self + 0x14) > lbl_8053D1D4) {
            if (*(f32*)(self + 0x44) != lbl_8053D1D4) {
                *(f32*)(self + 0x44) -= lbl_8053D1D0;
            }
        }
        *(u32*)(self + 0xb0) = 0x9042012;
    }
    *(u32*)(self + 0x90) = 0;
}
extern "C" void fn_8014F76C(u8* this_) {
    s32 id = *(s32*)(this_ + 0x250);
    if (id >= 0) {
        u8* p = (u8*)fn_801F666C(fn_801F856C(), id);
        if (p != 0) {
            JGeometry::TVec3f v;
            v.y = 0.0f;
            v.x = 0.0f;
            v.z = 0.0f;
            v.z = lbl_8053D1EC;
            *(JGeometry::TVec3f*)(p + 0x3c) = v;
            *(s32*)(this_ + 0x250) = -1;
            fn_801F0E34(this_, 0x40008, 0);
        }
    }
}

extern "C" char lbl_8049F9B4[];
extern "C" f32 lbl_8053D1E0;
extern "C" f32 lbl_8053D1E4;
extern "C" f32 lbl_8053D1E8;
extern "C" void* fn_8023E724(s32 i);
extern "C" u8 fn_801F2618(void* this_, void* out, s32 a);
extern "C" void __dt__5ActorFv(void* this_, s32 in);
extern "C" int fn_8022F784(int index, int a0, const JGeometry::TVec3<f32>& a1);
extern "C" void* fn_8014F7FC(u8* this_, int flag) {
    s32 id;
    u8* self = this_;
    int del = flag;
    JGeometry::TVec3f w;
    JGeometry::TVec3f v;
    if (self != 0) {
        *(void**)self = lbl_8049F9B4;
        v.z = 0.0f;
        v.y = 0.0f;
        v.x = 0.0f;
        if (*(s32*)(self + 0x98) == 2) {
            v.x = 0.0f;
            v.y = lbl_8053D1E0;
            v.z = 0.0f;
        } else {
            v.x = 0.0f;
            v.y = lbl_8053D1E4;
            v.z = 0.0f;
        }
        if (*(s32*)(self + 0x254) >= 0) {
            f32 ox = *(f32*)(self + 0xc);
            f32 oy = *(f32*)(self + 0x10);
            f32 oz = *(f32*)(self + 0x14);
            f32* t = (f32*)fn_8023E724(*(s32*)(self + 0x254));
            *(f32*)(self + 0xc) = t[0];
            *(f32*)(self + 0x10) = t[1];
            *(f32*)(self + 0x14) = t[2];
            if (fn_801F2618(self, 0, 0)) {
                f32 ang = JMath::atanTable_.atan2_(ox - *(f32*)(self + 0xc), oy - *(f32*)(self + 0x10));
                s32 idx = (s32)(ang * lbl_8053D1E8);
                v.x = lbl_8053D1EC * JMath::sincosTable_.sinShort(idx);
                v.y = lbl_8053D1EC * JMath::sincosTable_.cosShort(idx);
            }
            *(f32*)(self + 0xc) = ox;
            *(f32*)(self + 0x10) = oy;
            *(f32*)(self + 0x14) = oz;
            fn_8022F784(*(s32*)(self + 0x254), *(s32*)(self + 0x198), v);
        }
        id = *(s32*)(self + 0x250);
        if (id >= 0) {
            u8* p = (u8*)fn_801F666C(fn_801F856C(), id);
            if (p != 0) {
                w.y = 0.0f;
                w.x = 0.0f;
                w.z = 0.0f;
                w.z = lbl_8053D1EC;
                *(JGeometry::TVec3f*)(p + 0x3c) = w;
                *(s32*)(self + 0x250) = -1;
                fn_801F0E34(self, 0x40008, 0);
            }
        }
        __dt__5ActorFv(self, 0);
        if ((s16)del > 0) {
            operator delete(self);
        }
    }
    return self;
}

#pragma opt_propagation off
extern "C" void fn_8014F9FC(u8* this_) {
    f32 lim;
    f32 result;
    f32 one;
    f32 random;
    f32 a = lbl_8053D250;
    f32 c = lbl_8053D21C;
    *(f32*)(this_ + 0x60) = a;
    f32 b = lbl_8053D254;
    *(f32*)(this_ + 0x64) = a;
    f32 d = lbl_8053D210;
    *(f32*)(this_ + 0x68) = b;
    *(f32*)(this_ + 0x6c) = c;
    *(f32*)(this_ + 0x80) = d;
    *(f32*)(this_ + 0x84) = d;
    *(f32*)(this_ + 0x88) = c;
    *(f32*)(this_ + 0x8c) = c;
    *(s32*)(this_ + 0x248) = 0;
    *(s32*)(this_ + 0x24c) = 0;
    *(s32*)(this_ + 0x250) = 0;
    *(s32*)(this_ + 0x254) = 0;
    *(s32*)(this_ + 0x258) = 0;
    *(s32*)(this_ + 0x25c) = 0;
    *(s32*)(this_ + 0x260) = 0;
    *(s32*)(this_ + 0x234) = 0;
    *(s32*)(this_ + 0x238) = 0;
    *(s32*)(this_ + 0x23c) = 0;
    *(s32*)(this_ + 0x240) = 0;
    *(s32*)(this_ + 0x244) = 0;
    *(u32*)(this_ + 0x90) &= 1;
    *(s32*)(this_ + 0x264) = 0;
    *(s32*)(this_ + 0x268) = -1;
    if (*(u32*)(this_ + 0x90) != 1) {
        *(u32*)(this_ + 0xb0) = 0x9042012;
    }
    *(s32*)(this_ + 0xbc) = 3;
    *(s32*)(this_ + 0xb8) = 1;
    one = lbl_8053D1D0;
    *(s32*)(this_ + 0x98) = 2;
    lim = lbl_8053D1DC;
    HinoRandom* rnd = &lbl_8053AAF8->rnd;
    rnd->seed = rnd->seed * 0x19660d + 0x3c6ef35f;
    union {
        f32 f;
        u32 s;
    } u;
    u.s = (rnd->seed >> 9) | 0x3f800000;
    random = u.f;
    result = random - one;
    if (result < lim) {
        *(s32*)(this_ + 0x98) = 3;
    }
    *(s16*)(this_ + 0x26c) = 0;
    f32 z = lbl_8053D1D4;
    *(f32*)(this_ + 0x278) = z;
    *(f32*)(this_ + 0x274) = z;
    *(f32*)(this_ + 0x270) = z;
    *(f32*)(this_ + 0x284) = z;
    *(f32*)(this_ + 0x280) = z;
    *(f32*)(this_ + 0x27c) = z;
    *(s16*)(this_ + 0x26e) = 0;
    *(s32*)(this_ + 0x250) = -1;
    *(s32*)(this_ + 0x254) = -1;
    *(s32*)(this_ + 0x230) = 0;
}
#pragma opt_propagation reset
#include "JSystem/JAudio/JASFakeMatchFSA.h"
