// Game TU 801BD108-801BD8C0 (EZMR). Function bodies adapted from EverydaySimpleDev/FSA-Decomp (CC0).
// Only functions that re-verify byte-exact are included; the rest remain asm.
#include "types.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JMath/JMath.h"
extern void* lbl_804A4808[];
extern void* lbl_8049CC34[];
extern "C" void __dt__5ActorFv(void* this_, int flag);
extern "C" void __dl__FPv(void* this_);

extern "C" void __construct_array(void* ptr, void* ctor, void* dtor, u32 size, u32 n);
extern "C" void* fn_801D0F40(void* this_);
extern void* lbl_804A3F90[];

extern "C" void* fn_801BD108(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        char* p = (char*)this_;
        *(void**)p = lbl_804A3F90;
        if (this_ != 0) {
            *(void**)p = lbl_804A4808;
            if (p + 0x270 != 0) {
                if (p + 0x294 != 0) {
                    *(void**)(p + 0x294) = lbl_8049CC34;
                }
            }
            __dt__5ActorFv(this_, 0);
        }
        if (freeFlag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

extern "C" void* fn_802D6A9C(void);
extern "C" u8 fn_802D800C(void* mgr, s32 id);
extern "C" void* fn_801F856C(void);
extern "C" void* fn_801F666C(void* mgr, s32 id);
extern "C" void fn_801BD8C0(void* obj, const JGeometry::TVec3<f32>& pos, s32 angle);
extern const f32 lbl_8053EC70;

static inline s16 ezmrGetSpeed(u8* this_) {
    s32 sw = *(s32*)(this_ + 0x2f0);
    s16 v = *(s16*)(this_ + 0x2f8);
    if (sw != 0 && fn_802D800C(fn_802D6A9C(), sw)) {
        v = -v;
    }
    return v;
}

extern "C" void fn_801BD198(u8* this_) {
    struct L {
        static inline s16 speed(u8* t) {
            s16 v = *(s16*)(t + 0x2f8);
            s32 sw = *(s32*)(t + 0x2f0);
            if (sw != 0) {
                if (fn_802D800C(fn_802D6A9C(), sw)) {
                    v = -v;
                }
            }
            return v;
        }
    };
    *(s16*)(this_ + 0x2fa) += ezmrGetSpeed(this_);
    if (L::speed(this_) < 0) {
        *(s16*)(this_ + 0x2fc) = *(s16*)(this_ + 0x2fa) - 0x4000;
    } else {
        *(s16*)(this_ + 0x2fc) = *(s16*)(this_ + 0x2fa) + 0x4000;
    }
    s16 ang = *(s16*)(this_ + 0x2fa);
    JGeometry::TVec3<f32> pos = *(JGeometry::TVec3<f32>*)(this_ + 0xc);
    f32 dx = JMath::sincosTable_.sinShort(ang);
    dx *= lbl_8053EC70;
    f32 dy = JMath::sincosTable_.cosShort(ang) * lbl_8053EC70;
    pos.x += (f32)*(s32*)(this_ + 0x2f4) * dx;
    pos.y += (f32)*(s32*)(this_ + 0x2f4) * dy;
    u8* p = this_;
    for (s32 i = 0; i < *(s32*)(this_ + 0x2a8); i++) {
        fn_801BD8C0(fn_801F666C(fn_801F856C(), *(s32*)(p + 0x2ac)), pos, *(s16*)(this_ + 0x2fc));
        pos.x += dx;
        pos.y += dy;
        p += 4;
    }
}

extern "C" void* fn_801BD640(void* this_) {
    fn_801D0F40(this_);
    *(void**)this_ = lbl_804A3F90;
    *(s32*)((char*)this_ + 0x2a8) = 0;
    *(u8*)((char*)this_ + 0x2ec) = 0;
    *(s32*)((char*)this_ + 0x2f0) = 0;
    *(s32*)((char*)this_ + 0x2f4) = 0;
    *(s16*)((char*)this_ + 0x2f8) = 0;
    *(s16*)((char*)this_ + 0x2fa) = 0;
    *(s16*)((char*)this_ + 0x2fc) = 0;
    return this_;
}

extern "C" void fn_801D0ED0(void* this_);
extern "C" void fn_801D0E58(void* this_);
extern "C" u16 fn_801F6874(s32 dir);
extern "C" s32 Actor_CreateByID(void* mgr, u32 id, s32 owner, void* pos, u32 param, s32 a, s32 b);
extern const f32 lbl_8053EC80;
extern const f32 lbl_8053EC84;

struct EzmrActor {
    u8 pad00[0x4];
    s32 mRoom; // 0x04
    u8 pad08[0x4];
    JGeometry::TVec3<f32> mPos; // 0x0c
    u8 pad18[0x2a8 - 0x18];
    s32 mNumBalls;    // 0x2a8
    s32 mBallIds[16]; // 0x2ac
    u8 mKeepBalls;    // 0x2ec
    s32 mSwitch;      // 0x2f0
    s32 mGap;         // 0x2f4
    s16 mSpeed;       // 0x2f8
    s16 mAngle;       // 0x2fa
    s16 mBallAngle;   // 0x2fc
};

// The turning speed, reversed while the switch is on.
static inline bool ezmrSwitchOn(s32 sw) {
    return sw != 0 && fn_802D800C(fn_802D6A9C(), sw);
}
static inline s16 ezmrTurnSpeed(EzmrActor* self) {
    s16 speed = self->mSpeed;
    if (ezmrSwitchOn(self->mSwitch)) {
        speed = -speed;
    }
    return speed;
}

static inline f32 ezmrScale(f32 value, f32 scale) {
    return value * scale;
}

#pragma opt_propagation off
extern "C" void fn_801BD348(u8* this_) {
    EzmrActor* self = (EzmrActor*)this_;
    u32 cw;
    fn_801D0ED0(this_);
    if (!((*(u32*)(this_ + 0x90) >> 17) & 1)) {
        fn_801D0E58(this_);
    }
    self->mKeepBalls = (*(u32*)(this_ + 0x90) >> 31) ^ 1;
    self->mSwitch = (*(u32*)(this_ + 0x90) >> 26) & 0x1f;
    s32 speed = (*(u32*)(this_ + 0x90) >> 24) & 3;
    if (speed > 2) {
        speed = 2;
    } else if (speed < 0) {
        speed = 0;
    }
    self->mGap = ((*(u32*)(this_ + 0x90) >> 20) & 0xf) + 1;
    s32 dir = (*(u32*)(this_ + 0x90) >> 8) & 0xff;
    cw = (*(u32*)(this_ + 0x90) >> 16) & 1;
    if (dir > 3) {
        dir = 3;
    } else if (dir < 0) {
        dir = 0;
    }
    s32 n = *(u32*)(this_ + 0x90) & 0xff;
    if (n > 16) {
        n = 16;
    } else if (n < 1) {
        n = 1;
    }
    self->mNumBalls = n;
    self->mAngle = fn_801F6874(dir);
    switch (speed) {
    case 0:
        self->mSpeed = 0x80;
        break;
    case 1:
        self->mSpeed = 0x100;
        break;
    default:
        self->mSpeed = 0x40;
        break;
    }
    if (cw == 0) {
        self->mSpeed = -self->mSpeed;
    }
    *(f32*)(this_ + 0x60) = 1.0f;
    *(f32*)(this_ + 0x64) = 1.0f;
    *(f32*)(this_ + 0x68) = -1.0f;
    *(f32*)(this_ + 0x6c) = -1.0f;
    *(f32*)(this_ + 0x70) = *(f32*)(this_ + 0x60);
    *(f32*)(this_ + 0x74) = *(f32*)(this_ + 0x64);
    *(f32*)(this_ + 0x78) = *(f32*)(this_ + 0x68);
    *(f32*)(this_ + 0x7c) = *(f32*)(this_ + 0x6c);
    *(f32*)(this_ + 0x80) = 1.0f;
    *(f32*)(this_ + 0x84) = 1.0f;
    *(f32*)(this_ + 0x88) = -1.0f;
    *(f32*)(this_ + 0x8c) = -1.0f;
    *(u32*)(this_ + 0xb0) = 0;
    *(s32*)(this_ + 0x98) = 2;
    s16 turn;
    s32 i;
    int flag;
    u8* p;
    s32 sw;
    sw = self->mSwitch;
    turn = self->mSpeed;
    if (sw != 0 && fn_802D800C(fn_802D6A9C(), sw)) {
        turn = -turn;
    }
    if (turn < 0) {
        self->mBallAngle = self->mAngle - 0x4000;
    } else {
        self->mBallAngle = self->mAngle + 0x4000;
    }
    f32 cosine = JMath::sincosTable_.mTable[(u16)self->mAngle >> 5].second;
    f32 dx = JMath::sincosTable_.mTable[(u16)self->mAngle >> 5].first;
    dx *= 16.0f;
    f32 dy = ezmrScale(cosine, 16.0f);
    JGeometry::TVec3<f32> pos = self->mPos;
    pos.x += (f32)self->mGap * dx;
    pos.y += (f32)self->mGap * dy;
    p = this_;
    for (i = 0; i < self->mNumBalls; i++) {
        flag = self->mKeepBalls ? 0 : 1;
        *(s32*)(p + 0x2ac) = Actor_CreateByID(fn_801F856C(), 'FBOB', self->mRoom, &pos, flag, -1, -1);
        fn_801BD8C0(fn_801F666C(fn_801F856C(), *(s32*)(p + 0x2ac)), pos, self->mBallAngle);
        pos.x += dx;
        pos.y += dy;
        p += 4;
    }
}
#pragma opt_propagation reset
#include "JSystem/JAudio/JASFakeMatchFSA.h"
