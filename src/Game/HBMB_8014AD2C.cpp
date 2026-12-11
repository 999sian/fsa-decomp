#include "types.h"
#include <math.h>
#include "Game/ItemBase.h"
#include "JSystem/JGeometry/Box.h"
#include "JSystem/JMath/JMath.h"

extern "C" f32 lbl_8053D128;
extern "C" f32 lbl_8053D12C;
extern "C" f32 lbl_8053D130;
extern "C" f32 lbl_8053D138;
extern "C" f32 lbl_8053D144;
extern "C" f32 lbl_8053D16C;
extern "C" f32 lbl_8053D170;
extern "C" f32 lbl_8053D174;
extern "C" f32 lbl_8053D19C;
extern "C" f32 lbl_8053D1A0;
extern "C" u8* lbl_8053AAF8;
extern "C" s32 lbl_8049F760[];
extern "C" char lbl_80465D48[];
extern "C" bool fn_80236B50(s32 idx);
extern "C" s32 fn_8023CB24(s32 v);
extern "C" s32 fn_8023CA88(s32 v);
extern "C" void fn_801F06F0(u8* this_, void* p, s32 idx, DrawRec* rec, s32 mode, f32 x, f32 y);
extern "C" void fn_803075AC(void* h, s32 room, void* pos, s32 idx, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
extern "C" s32 fn_8013CC50(u32 id, void* p, f32 f, u32 a, u32 b, u32 c, u32 d, u32 e, u32 g);
extern "C" void fn_801F0E34(void* a, s32 b, s32 c);
extern "C" u16 fn_8022461C(s32 a, s32 b);
extern "C" u16 fn_80226850(s32 a, s32 b);
extern "C" void* fn_802D6A9C(void);
extern "C" void fn_802D79E8(void* mgr, u32 room, s32 b, f32 x, f32 y);
extern "C" void fn_80134DE4(void* game, s32 a, s32 b);
extern "C" void* fn_8013C824(void);
extern "C" void forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(void* mgr, void* emitter);
extern "C" u8 fn_8029EDB8(void* mgr, void* pos, s32 a, u32 room, void* out);
extern "C" void fn_8014D868(u8* this_, f32* pos);
extern "C" void* lbl_8053AC98;
extern "C" f32 lbl_8053D134;
extern "C" f32 lbl_8053D17C;
extern "C" f32 lbl_8053D180;
extern "C" f32 lbl_8053D184;
extern "C" f32 lbl_8053D188;
extern "C" f32 lbl_8053D1A4;
extern "C" f64 lbl_8053D1A8;

static inline f64 sqrtStep(f64 tmpd, f32 mag) {
    return tmpd * 0.5 * (3.0 - mag * (tmpd * tmpd));
}
static inline f32 dolsqrtfull(f32 mag) {
    if (mag > 0.0f) {
        f64 tmpd = __frsqrte(mag);
        tmpd = sqrtStep(tmpd, mag);
        tmpd = sqrtStep(tmpd, mag);
        tmpd = sqrtStep(tmpd, mag);
        return mag * tmpd;
    } else if (mag < 0.0) {
        return NAN;
    } else if (fpclassify(mag) == 1) {
        return NAN;
    } else {
        return mag;
    }
}

extern "C" s32 fn_801F7818(void* mgr, u32 name, u32 id, void* list, s32 max);
extern "C" s32 Actor_CreateByID(void* mgr, u32 name, u32 id, f32* pos, u32 arg5, s32 arg6, s32 arg7);

extern "C" char lbl_8049F784[];
extern "C" void __dt__5ActorFv(void* this_, int flag);
extern "C" void __dl__FPv(void* p);
extern "C" void fn_801EE434(void* p);
extern "C" void* fn_801F856C(void);
extern "C" void* fn_801F666C(void* a, s32 b);
extern "C" void fn_8013CB44(void* a, void* b, s8 c, s32 d, s32 e);
extern "C" BOOL fn_8014AD2C(u8* this_, int b, int c) {
    s32 kind = (u16)fn_8022461C(c, b);
    s32 sub = (u16)fn_80226850(c, b);

    if ((u32)(kind - 0x10) <= 7 || (sub >= 0x140 && sub <= 0x15f)) {
        *(s32*)(this_ + 0x264) = 1;
        return 0;
    }
    if (kind == 3) {
        *(s32*)(this_ + 0x264) = 0;
        return 0;
    }
    if (kind == 0xe) {
        *(s32*)(this_ + 0x264) = 0;
        return 0;
    }
    if (kind == 0xd || kind == 0x3b) {
        *(s32*)(this_ + 0x264) = 0;
        return 0;
    }
    if (kind != 0x0 && kind != 0x4 && kind != 0x5 && kind != 0x6 && kind != 0x7 && kind != 0x2 && kind != 0x50 &&
        kind != 0xc && kind != 0x27 && kind != 0x28 && kind != 0x29 && kind != 0x2a && kind != 0x2b && kind != 0x2c &&
        kind != 0x2d && kind != 0x2e && kind != 0x2f && kind != 0x20 && kind != 0x39 && kind != 0x3a && kind != 0x4c &&
        kind != 0x4d && kind != 0x4e && kind != 0x4f && kind != 0x24 && kind != 0x23) {
        if (fn_80226850(c, b) == 0x3a || fn_80226850(c, b) == 0x3d) {
            *(s32*)(this_ + 0x264) = 0;
            return 0;
        }
        if (kind == 0x25) {
            if (*(s32*)(this_ + 0x264) == 0 && ((u8*)fn_802D6A9C())[0x171] == 0) {
                return 1;
            }
            return 0;
        }
        if (kind == 0x26) {
            if (*(s32*)(this_ + 0x264) == 0 && ((u8*)fn_802D6A9C())[0x171] == 1) {
                return 1;
            }
            return 0;
        }
        if (*(s32*)(this_ + 0x264) == 0 && (kind != 0x22 || ((u8*)fn_802D6A9C())[0x170] == 1)) {
            return 1;
        }
    }
    return 0;
}

extern "C" void fn_8014AFB4(u8* this_) {
    s32 i;
    s32 n;
    s32 idx;
    s32 mode;
    f32 ss;
    f32 cz;
    f32 cs, a0, a1, a2, a3, a4, a5, a6, a7, a8;
    f32 cc;
    f32 sx;
    f32 sy;
    f32 sz;
    f32 cx;
    f32 cy;
    f32 angle;
    f32 scale;

    if (*(s32*)(this_ + 0x230) == 9) {
        return;
    }
    DrawRec rec;
    f32 mtx[3][4];
    f32 zero = 0.0f;
    mtx[0][3] = zero;
    mtx[1][3] = zero;
    mtx[2][3] = zero;
    i = 0;
    n = 0;
    for (; i < 4; i++) {
        if (fn_80236B50(i)) {
            n++;
        }
    }
    if (n == 4 && *(s32*)(this_ + 0x230) == 5) {
        if (*(s32*)(this_ + 0x234) == 0) {
            *(s32*)(this_ + 0x24c) += 1;
            if (*(s32*)(this_ + 0x24c) > 8) {
                *(s32*)(this_ + 0x24c) = 8;
                *(s32*)(this_ + 0x234) = 0;
                return;
            }
            *(s32*)(this_ + 0x234) = lbl_8049F760[*(s32*)(this_ + 0x24c)];
        } else {
            *(s32*)(this_ + 0x234) -= 1;
        }
    }
    if (*(u32*)(this_ + 0x90) == 8 || *(u32*)(this_ + 0x90) == 9) {
        if (*(s32*)(this_ + 0x230) != 5) {
            scale = *(f32*)(this_ + 0x274) * lbl_8053D12C;
            n = 0;
            idx = *(s32*)(this_ + 0x24c) + 0x312;
        } else {
            idx = *(s32*)(this_ + 0x24c) + 0xe8;
            n = 1;
        }
    } else {
        n = 0;
        scale = *(f32*)(this_ + 0x274);
        idx = *(s32*)(this_ + 0x24c) + 0xe8;
    }
    angle = *(f32*)(this_ + 0x278);
    sx = sin(zero);
    sy = sin(angle);
    sz = sin(zero);
    cx = cos(zero);
    cy = cos(angle);
    cz = cos(zero);
    rec.w18 = mtx;
    rec.b1d = 1;
    rec.b1c = 1;
    cc = cx * cz;
    ss = sx * sy;
    cs = cx * sz;
    a0 = cy * cz;
    a1 = cy * sz;
    a2 = -sy;
    a3 = ss * cz - cs;
    a4 = ss * sz + cc;
    a5 = sx * cy;
    a6 = cc * sy + sx * sz;
    a7 = cs * sy - sx * cz;
    a8 = cx * cy;
    mtx[0][0] = scale * a0;
    mtx[1][0] = scale * a1;
    mtx[2][0] = scale * a2;
    mtx[0][1] = scale * a3;
    mtx[1][1] = scale * a4;
    mtx[2][1] = scale * a5;
    mtx[0][2] = scale * a6;
    mtx[1][2] = scale * a7;
    mtx[2][2] = scale * a8;
    if (*(s32*)(this_ + 0x90) == 0xb) {
        fn_803075AC(*(void**)(this_ + 0x198), *(s32*)(this_ + 0x4), this_ + 0xc, *(s32*)(this_ + 0x24c) + 0x2d5, 0, 2, -1, 1, 0, 0);
        return;
    }
    if (*(s32*)(this_ + 0x230) == 0xa || *(s32*)(this_ + 0x230) == 2) {
        rec.b1d = 0;
        rec.b1c = 0;
    }
    if (*(u8*)(this_ + 0xc4) != 0) {
        rec.b20 = 0;
        rec.b1d = fn_8023CB24(*(s32*)(this_ + 0xc8)) + 1;
        rec.b1c = fn_8023CA88(*(s32*)(this_ + 0xc8));
    }
    mode = -1;
    if (*(s32*)(this_ + 0x24c) < 2) {
        s32 st = *(s32*)(this_ + 0x230);
        if (st != 0xa && st != 0 && st != 6 && st != 7 && st != 8 && *(u8*)(this_ + 0xc4) == 0) {
            if (*(u32*)(this_ + 0x90) == 8 || *(u32*)(this_ + 0x90) == 9) {
                mode = 7;
            } else {
                mode = 0;
            }
        }
        if (st != 5) {
            fn_801F06F0(this_, lbl_80465D48, idx, &rec, mode, 1.0f, 1.0f);
        }
    }
    s32 flag = 0;
    if (*(u8*)(this_ + 0xc4) != 0 || *(s32*)(this_ + 0x90) == 0xb) {
        flag = 1;
    }
    fn_803075AC(*(void**)(this_ + 0x198), *(s32*)(this_ + 0x4), this_ + 0xc, idx, n != 0, 2, -1, flag, 0, 0);
}

extern "C" f32* fn_8023E7B0(s32 player);
extern "C" s32 fn_8023DE58(s32 player);
extern "C" u8 fn_801F2618(void* this_, void* out, s32 a);
extern "C" void fn_801F71A4(f32* p, f32 target, f32 rate, f32 max);
extern "C" void fn_80230FD0(s32 player, s32 code);
extern "C" u8 fn_8023F264(s32 player);
extern "C" u8 fn_80239C00(s32 player, void* box, s32 room);
extern "C" u8 fn_8022F9E4(s32 player, void* draw, s32 a, s32 b);
extern "C" void fn_802A381C(void* mgr, void* pos, s32 room, s32 id);
extern "C" void fn_801F2B7C(void* this_, s32 a, s32 b, s32 c);
extern "C" u8 fn_801F2B20(void* this_, s32 a);
extern "C" s32 fn_8023AF14(void* box, s32 room, f32 range, s32 a);
extern "C" u8 fn_801F2740(void* this_, s32 a);
extern "C" u8 fn_8022F514(s32 player);
extern "C" s32 fn_8022F3DC(s32 player);
extern "C" void fn_801F3128(void* this_, void* pos);
extern "C" void fn_80238548(s32 player, s32 type, void* pos, s32 a);
extern "C" u8 fn_801F2DB4(void* this_, u32 a, u32 b, void* c);
extern "C" s32 fn_801F2718(void* this_, u32 name);
extern "C" s32 fn_801A4F5C(void* draw, void* box, void* pos);
extern "C" s32 fn_801A4D1C(void* draw, void* box, void* pos);
extern "C" s32 fn_801A6108(void* draw, void* box, void* pos);
extern "C" s32 fn_801A46FC(void* draw, void* box, void* pos);
extern "C" s32 fn_801F285C(void* this_, s32 a, s32 b, s32 c, s32 d);
extern "C" u16 fn_802265FC(f32* pos, s32 room);
extern "C" u8 fn_802DEB58(void);
extern "C" BOOL fn_8014D6DC(u8* this_);

struct HBMBSinCos {
    f32 sin;
    f32 cos;
};
extern "C" HBMBSinCos sincosTable___5JMath[];

struct HBMBEmitter {
    u8 pad00[0x24];
    s32 mMaxFrame;
    u8 pad28[0xcc];
    u32 mFlags;

    void becomeInvalidEmitter() {
        mFlags |= 1;
        mMaxFrame = 1;
    }
};

struct HBMBRandom {
    u32 seed;

    f32 get_ufloat_1() {
        union {
            f32 f;
            u32 s;
        } out;
        seed = seed * 0x19660d + 0x3c6ef35f;
        out.s = (seed >> 9) | 0x3f800000;
        return out.f - 1.0f;
    }
};

struct HBMBGame {
    u8 pad00[0xb4];
    HBMBRandom mRandom;

    f32 getRandom() {
        union {
            f32 f;
            u32 s;
        } out;
        mRandom.seed = mRandom.seed * 0x19660d + 0x3c6ef35f;
        out.s = (mRandom.seed >> 9) | 0x3f800000;
        return out.f - 1.0f;
    }
};

static inline HBMBGame* HBMB_GetGame() {
    return (HBMBGame*)lbl_8053AAF8;
}

static inline u8 HBMB_IsSideView(s32 room) {
    u8* mgr = (u8*)fn_802D6A9C();
    mgr += 0x10000;
    return mgr[room + 0x31df];
}

static inline f32 HBMB_Sin(s16 angle) {
    return sincosTable___5JMath[(u16)angle >> 5].sin;
}

static inline f32 HBMB_Cos(s16 angle) {
    return sincosTable___5JMath[(u16)angle >> 5].cos;
}

extern "C" void fn_8014B49C(u8* this_) {
    struct VObj {
        virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
        virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
        virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
        virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
        virtual void v20(); virtual void v21();
    };
    JGeometry::TBox2f box;
    f32 hitB[3];
    f32 hitA[3];
    JGeometry::TVec2f pos2;
    JGeometry::TVec2f centre;
    s32 hitType;
    s32 landed = 0;
    s32 colB = 0;
    s8 colA = 0;
    s32 i;
    f32 zero = 0.0f;

    box.set(*(JGeometry::TBox2f*)(this_ + 0x60));
    pos2.set(*(f32*)(this_ + 0xc), *(f32*)(this_ + 0x10));
    hitType = *(s32*)(this_ + 0x114);
    box.addPos(pos2);
    centre.set(box.f.x + 0.5f * (box.i.x - box.f.x), box.f.y + 0.5f * (box.i.y - box.f.y));

    if (*(s32*)(this_ + 0x230) != 9) {
        if (this_[0xc4] != 0) {
            *(s32*)(this_ + 0x264) = 0;
            if (*(s32*)(this_ + 0x230) != 5) {
                if (*(u32*)(this_ + 0x294) == 0) {
                    *(s32*)(this_ + 0x294) = fn_8013CC50(*(s32*)(this_ + 4), this_ + 0xc, *(f32*)(this_ + 0x274), 0x66, 0, 0, 0, 0, 0);
                }
                if (*(u32*)(this_ + 0x298) == 0) {
                    *(s32*)(this_ + 0x298) = fn_8013CC50(*(s32*)(this_ + 4), this_ + 0xc, *(f32*)(this_ + 0x274), 0x67, 0, 0, 0, 0, 0);
                }
            }
            *(s32*)(this_ + 0x244) = 5;
            *(s32*)(this_ + 0x240) = 5;
            *(s32*)(this_ + 0x25c) = 0;
            f32* src = fn_8023E7B0(*(s32*)(this_ + 0xc8));
            *(f32*)(this_ + 0xc) = src[0];
            *(f32*)(this_ + 0x10) = src[1];
            *(f32*)(this_ + 0x14) = src[2];
            if (*(u32*)(this_ + 0x90) == 8) {
                if (HBMB_IsSideView(*(s32*)(this_ + 4))) {
                    *(f32*)(this_ + 0x10) -= 8.0f;
                } else {
                    *(f32*)(this_ + 0x14) += 8.0f;
                }
            }
            *(s32*)(this_ + 4) = fn_8023DE58(*(s32*)(this_ + 0xc8));
            *(s32*)(this_ + 0x260) = *(s32*)(this_ + 0xc8);
        } else {
            ((JGeometry::TVec3f*)(this_ + 0xc))->add(*(JGeometry::TVec3f*)(this_ + 0x3c));
        }
    }

    switch (*(s32*)(this_ + 0x230)) {
    case 0:
        if (*(u32*)(this_ + 0x294) == 0) {
            *(s32*)(this_ + 0x294) = fn_8013CC50(*(s32*)(this_ + 4), this_ + 0xc, *(f32*)(this_ + 0x274), 0x66, 0, 0, 0, 0, 0);
        }
        if (*(u32*)(this_ + 0x298) == 0) {
            *(s32*)(this_ + 0x298) = fn_8013CC50(*(s32*)(this_ + 4), this_ + 0xc, *(f32*)(this_ + 0x274), 0x67, 0, 0, 0, 0, 0);
        }
        if (*(f32*)(this_ + 0x3c) == zero && *(f32*)(this_ + 0x40) == zero && *(f32*)(this_ + 0x44) == zero) {
            break;
        }
        if (HBMB_IsSideView(*(s32*)(this_ + 4))) {
            *(f32*)(this_ + 0x10) = *(f32*)(this_ + 0x10) - *(f32*)(this_ + 0x14);
            *(f32*)(this_ + 0x14) = 0.0f;
            *(f32*)(this_ + 0x44) = 0.0f;
        }
        if (*(s32*)(this_ + 0x240) == 0) {
            *(s32*)(this_ + 0x240) = 5;
        }
        *(s32*)(this_ + 0x25c) = 1;
        *(s32*)(this_ + 0x230) = 1;
    case 1:
        if (this_[0xc4] != 0) {
            colB = (s8)fn_8023CB24(*(s32*)(this_ + 0xc8)) + 1;
            colA = fn_8023CA88(*(s32*)(this_ + 0xc8));
        }
        fn_8013CB44(*(void**)(this_ + 0x294), this_ + 0xc, colA, colB, 0);
        fn_8013CB44(*(void**)(this_ + 0x298), this_ + 0xc, colA, colB, 0);
        if (*(u32*)(this_ + 0x294) != 0) {
            fn_801F0E34(this_, 0x3003e, 0);
        }
        if (!HBMB_IsSideView(*(s32*)(this_ + 4))) {
            if (*(s32*)(this_ + 0x90) != 6) {
                *(f32*)(this_ + 0x44) -= 1.0f;
                if (*(s32*)(this_ + 0x90) == 9) {
                    if (*(f32*)(this_ + 0x44) < -10.0f) {
                        *(f32*)(this_ + 0x44) = -10.0f;
                    }
                } else {
                    if (*(f32*)(this_ + 0x44) < -4.0f) {
                        *(f32*)(this_ + 0x44) = -4.0f;
                    }
                }
            } else {
                *(f32*)(this_ + 0x44) -= 0.15f;
                if (*(f32*)(this_ + 0x44) < -4.0f) {
                    *(f32*)(this_ + 0x44) = -4.0f;
                }
            }
            if (*(f32*)(this_ + 0x14) < 0.0f && *(f32*)(this_ + 0x44) < 0.0f) {
                landed = 1;
                if (this_[0xc4] == 0) {
                    if (fn_8014D6DC(this_)) {
                        break;
                    }
                }
            }
        } else {
            *(f32*)(this_ + 0x40) += 0.15f;
            if (*(f32*)(this_ + 0x40) > 10.0f) {
                *(f32*)(this_ + 0x40) = 10.0f;
            }
            JGeometry::TVec3f saved;
            saved.set(*(JGeometry::TVec3f*)(this_ + 0xc));
            *(f32*)(this_ + 0x10) += 8.0f;
            if (fn_801F2618(this_, 0, 0)) {
                landed = 1;
                *(f32*)(this_ + 0x44) = 0.0f;
                *(f32*)(this_ + 0x40) = 0.0f;
                *(f32*)(this_ + 0x3c) = 0.0f;
            }
            ((JGeometry::TVec3f*)(this_ + 0xc))->set(saved);
        }
        if (!landed) {
            break;
        }
        *(f32*)(this_ + 0x14) = 0.0f;
        if (*(s32*)(this_ + 0x260) >= 0) {
            fn_80230FD0(*(s32*)(this_ + 0x260), 0x20006);
        } else {
            fn_801F0E34(this_, 0x30077, 0);
        }
        if (*(s32*)(this_ + 0x238) == 0) {
            *(s32*)(this_ + 0x238) = 300;
            if (*(s32*)(this_ + 0x90) == 6) {
                *(s32*)(this_ + 0x238) = 200;
            } else if (*(s32*)(this_ + 0x90) == 9) {
                *(s32*)(this_ + 0x238) = 420;
            }
        }
        *(s32*)(this_ + 0x254) = 0;
        if (*(u32*)(this_ + 0x90) == 3 && *(s32*)(this_ + 0x250) == 0) {
            *(f32*)(this_ + 0x44) = 5.0f;
            *(f32*)(this_ + 0x3c) = JMath::sincosTable_.sinShort((s16)(65536.0f * HBMB_GetGame()->mRandom.get_ufloat_1()));
            *(f32*)(this_ + 0x40) = JMath::sincosTable_.cosShort((s16)(65536.0f * HBMB_GetGame()->mRandom.get_ufloat_1()));
            *(f32*)(this_ + 0x3c) = 0.0f;
            *(f32*)(this_ + 0x40) = 0.0f;
            *(f32*)(this_ + 0x44) = 0.0f;
            *(s32*)(this_ + 0x250) = 1;
        } else {
            *(s32*)(this_ + 0x240) = 5;
            *(s32*)(this_ + 0x25c) = 1;
            *(s32*)(this_ + 0x230) = 3;
        }
        break;
    case 10:
        if (*(s32*)(this_ + 0x258) == 0 && *(f32*)(this_ + 0x274) < 0.98f) {
            fn_801F71A4((f32*)(this_ + 0x274), 1.0f, 0.4f, 0.4f);
            break;
        }
        if (*(s32*)(this_ + 0x258) == 0) {
            *(s32*)(this_ + 0x258) = 1;
            *(f32*)(this_ + 0x274) = 0.0f;
        }
        *(s32*)(this_ + 0x25c) = 2;
        *(s32*)(this_ + 0x238) = 300;
    case 2:
        if (this_[0xc4] != 0) {
            colB = (s8)fn_8023CB24(*(s32*)(this_ + 0xc8)) + 1;
            colA = fn_8023CA88(*(s32*)(this_ + 0xc8));
        }
        fn_8013CB44(*(void**)(this_ + 0x294), this_ + 0xc, colA, colB, 0);
        fn_8013CB44(*(void**)(this_ + 0x298), this_ + 0xc, colA, colB, 0);
        if (*(u32*)(this_ + 0x294) != 0) {
            fn_801F0E34(this_, 0x3003e, 0);
        }
        if (!HBMB_IsSideView(*(s32*)(this_ + 4))) {
            if (*(s32*)(this_ + 0x26c) == 0) {
                *(f32*)(this_ + 0x44) = 0.0f;
                *(f32*)(this_ + 0x40) = 0.0f;
                *(f32*)(this_ + 0x3c) = 0.0f;
            } else {
                fn_801F71A4((f32*)(this_ + 0x3c), 0.0f, 0.3f, 0.2f);
                fn_801F71A4((f32*)(this_ + 0x40), 0.0f, 0.3f, 0.2f);
                if ((f32)__fabs(*(f32*)(this_ + 0x3c)) < 0.1f && (f32)__fabs(*(f32*)(this_ + 0x40)) < 0.1f) {
                    *(f32*)(this_ + 0x3c) = 0.0f;
                    *(f32*)(this_ + 0x40) = 0.0f;
                    *(f32*)(this_ + 0x44) = 0.0f;
                    *(s32*)(this_ + 0x26c) = 0;
                }
            }
            if (this_[0xc4] == 0) {
                if (fn_8014D6DC(this_)) {
                    break;
                }
            }
            if (!(*(f32*)(this_ + 0x3c) == zero && *(f32*)(this_ + 0x40) == zero && *(f32*)(this_ + 0x44) == zero) && *(s32*)(this_ + 0x90) != 6 && *(s32*)(this_ + 0x230) != 10) {
                fn_801F2618(this_, 0, 0);
            }
        } else {
            *(f32*)(this_ + 0x40) += 0.15f;
            if (*(f32*)(this_ + 0x40) > 10.0f) {
                *(f32*)(this_ + 0x40) = 10.0f;
            }
            if (fn_801F2618(this_, hitB, 0)) {
                if (__fabsf(hitB[1] - -1.0f) < 0.001f) {
                    *(f32*)(this_ + 0x44) = 0.0f;
                    *(f32*)(this_ + 0x40) = 0.0f;
                    *(f32*)(this_ + 0x3c) = 0.0f;
                } else if (hitB[0] != zero) {
                    *(f32*)(this_ + 0x3c) = 0.0f;
                }
            }
        }
        for (i = 0; i < 4; i++) {
            if (fn_8023F264(i) && fn_80239C00(i, &box, *(s32*)(this_ + 4)) && fn_8022F9E4(i, *(void**)(this_ + 0x198), 1, 0)) {
                *(s32*)(this_ + 0x244) = 5;
                *(s32*)(this_ + 0x240) = 5;
                *(s32*)(this_ + 0x254) = 0;
                if (*(s32*)(this_ + 0x230) == 10) {
                    *(u32*)(this_ + 0xb0) = 0x73308;
                    *(s32*)(this_ + 0x90) = 0;
                    if (*(s32*)(this_ + 0x270) == 0) {
                        fn_802A381C(lbl_8053AC98, this_ + 0xc, *(s32*)(this_ + 4), 0x59);
                    } else {
                        fn_802A381C(lbl_8053AC98, this_ + 0xc, *(s32*)(this_ + 4), 0x85);
                    }
                    ((JGeometry::TBox2f*)(this_ + 0x60))->set(-7.0f, -7.0f, 7.0f, 7.0f);
                    *(f32*)(this_ + 0x274) = 1.0f;
                }
                if (*(s32*)(this_ + 0x90) == 6) {
                    *(s32*)(this_ + 0x90) = 0;
                }
                *(s32*)(this_ + 0x230) = 3;
                break;
            }
        }
        break;
    case 3:
        if (this_[0xc4] != 0) {
            colB = (s8)fn_8023CB24(*(s32*)(this_ + 0xc8)) + 1;
            colA = fn_8023CA88(*(s32*)(this_ + 0xc8));
        }
        fn_8013CB44(*(void**)(this_ + 0x294), this_ + 0xc, colA, colB, 0);
        fn_8013CB44(*(void**)(this_ + 0x298), this_ + 0xc, colA, colB, 0);
        if (*(u32*)(this_ + 0x294) != 0) {
            fn_801F0E34(this_, 0x3003e, 0);
        }
        if (!HBMB_IsSideView(*(s32*)(this_ + 4))) {
            if (this_[0xc4] == 0) {
                if (fn_8014D6DC(this_)) {
                    break;
                }
                if (*(s32*)(this_ + 0x260) >= 0 && *(s32*)(this_ + 0x25c) == 0) {
                    *(f32*)(this_ + 0x44) -= 0.15f;
                    if (*(f32*)(this_ + 0x44) < -4.0f) {
                        *(f32*)(this_ + 0x44) = -4.0f;
                    }
                } else {
                    *(f32*)(this_ + 0x44) -= 1.0f;
                    if (*(f32*)(this_ + 0x44) < -4.0f) {
                        *(f32*)(this_ + 0x44) = -4.0f;
                    }
                }
                if (*(s32*)(this_ + 0x90) != 6) {
                    fn_801F2618(this_, 0, 0);
                }
            }
            if (*(f32*)(this_ + 0x14) < 0.0f && *(f32*)(this_ + 0x44) < 0.0f) {
                if (*(s32*)(this_ + 0x26c) == 0 && *(f32*)(this_ + 0x14) < 2.0f && (*(f32*)(this_ + 0x3c) != zero || *(f32*)(this_ + 0x40) != zero)) {
                    if (fn_802265FC(&centre.x, *(s32*)(this_ + 4)) == 0x50) {
                        *(s32*)(this_ + 0x26c) = 1;
                    }
                }
                *(f32*)(this_ + 0x14) = 0.0f;
                *(f32*)(this_ + 0x44) = 0.0f;
                if (*(s32*)(this_ + 0x260) >= 0) {
                    fn_80230FD0(*(s32*)(this_ + 0x260), 0x20006);
                } else {
                    fn_801F0E34(this_, 0x30077, 0);
                }
                if (*(s32*)(this_ + 0x26c) == 0) {
                    *(f32*)(this_ + 0x3c) *= 0.3f;
                    *(f32*)(this_ + 0x40) *= 0.3f;
                }
                if (*(s32*)(this_ + 0x25c) == 0) {
                    if (*(s32*)(this_ + 0x26c) == 0) {
                        *(f32*)(this_ + 0x44) = 3.0f;
                    }
                    *(s32*)(this_ + 0x25c) = 1;
                } else {
                    if (*(s32*)(this_ + 0x26c) == 0) {
                        *(f32*)(this_ + 0x44) = 0.0f;
                        *(f32*)(this_ + 0x40) = 0.0f;
                        *(f32*)(this_ + 0x3c) = 0.0f;
                    }
                    *(s32*)(this_ + 0x258) = 1;
                    *(s32*)(this_ + 0x230) = 2;
                }
            }
        } else {
            if (this_[0xc4] != 0) {
                break;
            }
            *(f32*)(this_ + 0x10) -= *(f32*)(this_ + 0x14);
            *(f32*)(this_ + 0x14) = 0.0f;
            *(f32*)(this_ + 0x44) = 0.0f;
            *(f32*)(this_ + 0x184) = 16.0f;
            if (*(f32*)(this_ + 0x40) < 10.0f) {
                *(f32*)(this_ + 0x40) += 0.15f;
            }
            if (fn_801F2618(this_, hitA, 0)) {
                if (__fabsf(hitA[1] - -1.0f) < 0.001f) {
                    if (*(s32*)(this_ + 0x25c) < 2) {
                        *(f32*)(this_ + 0x3c) *= 0.1f;
                        *(f32*)(this_ + 0x40) = -1.0f;
                        *(s32*)(this_ + 0x25c) = 2;
                    } else {
                        *(s32*)(this_ + 0x258) = 1;
                        *(f32*)(this_ + 0x44) = 0.0f;
                        *(f32*)(this_ + 0x40) = 0.0f;
                        *(f32*)(this_ + 0x3c) = 0.0f;
                        *(s32*)(this_ + 0x230) = 2;
                    }
                } else if (hitA[0] != zero) {
                    *(f32*)(this_ + 0x3c) = 0.0f;
                }
            }
        }
        break;
    case 4:
        fn_8013CC50(*(s32*)(this_ + 4), this_ + 0xc, *(f32*)(this_ + 0x27c), 0x59, 1, 1, 0, 0, 1);
        fn_8013CC50(*(s32*)(this_ + 4), this_ + 0xc, *(f32*)(this_ + 0x27c), 0x5a, 1, 1, 0, 0, 1);
        fn_8013CC50(*(s32*)(this_ + 4), this_ + 0xc, *(f32*)(this_ + 0x27c), 0x5b, 1, 1, 0, 0, 1);
        if (*(s32*)(this_ + 0x90) == 0xb) {
            *(s32*)(this_ + 0x234) = 0;
            *(s32*)(this_ + 0x24c) = 0;
        }
        *(s32*)(this_ + 0x230) = 5;
    case 5:
        *(f32*)(this_ + 0x3c) = 0.0f;
        *(f32*)(this_ + 0x40) = 0.0f;
        *(f32*)(this_ + 0x44) = 0.0f;
        if (*(s32*)(this_ + 0x24c) < 4 && *(s32*)(this_ + 0x90) != 7 && *(s32*)(this_ + 0x90) != 0xd && *(s32*)(this_ + 0x90) != 0xb) {
            ((JGeometry::TBox2f*)(this_ + 0x60))->set(-16.0f, -16.0f, 16.0f, 16.0f);
            if (*(s32*)(this_ + 0x90) == 8 || *(s32*)(this_ + 0x90) == 9) {
                ((JGeometry::TBox2f*)(this_ + 0x60))->set(-32.0f, -32.0f, 32.0f, 32.0f);
            }
            fn_801F2B7C(this_, hitType, -1, 5);
            fn_801F2B20(this_, 0);
        }
        if (*(s32*)(this_ + 0x90) != 0xb) {
            if (*(s32*)(this_ + 0x234) == 0) {
                (*(s32*)(this_ + 0x24c))++;
                if (*(s32*)(this_ + 0x24c) > 8) {
                    this_[0x11c] = 0;
                }
                *(s32*)(this_ + 0x234) = lbl_8049F760[*(s32*)(this_ + 0x24c)];
            }
        } else {
            if (*(s32*)(this_ + 0x234) == 0) {
                (*(s32*)(this_ + 0x24c))++;
                if (*(s32*)(this_ + 0x24c) > 7) {
                    this_[0x11c] = 0;
                }
                *(s32*)(this_ + 0x234) = 2;
            }
        }
        break;
    case 7:
        if (HBMB_IsSideView(*(s32*)(this_ + 4))) {
            if (*(u32*)(this_ + 0x294) != 0) {
                forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(*(void**)((char*)fn_8013C824() + 0xc), *(void**)(this_ + 0x294));
                *(s32*)(this_ + 0x294) = 0;
            }
            if (*(u32*)(this_ + 0x298) != 0) {
                forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(*(void**)((char*)fn_8013C824() + 0xc), *(void**)(this_ + 0x298));
                *(s32*)(this_ + 0x298) = 0;
            }
            this_[0x11c] = 0;
            break;
        }
        if (*(u32*)(this_ + 0x290) == 0) {
            *(f32*)(this_ + 0x27c) = 0.66f;
            if (*(u32*)(this_ + 0x90) == 8) {
                *(f32*)(this_ + 0x27c) = 1.32f;
            }
            if (*(f32*)(this_ + 0x3c) != zero || *(f32*)(this_ + 0x40) != zero) {
                *(s32*)(this_ + 0x290) = fn_8013CC50(*(s32*)(this_ + 4), this_ + 0xc, *(f32*)(this_ + 0x27c), 0x3d4, 1, 1, 0, 0, 1);
                fn_801F0E34(this_, 0x30022, 0);
                fn_8013CC50(*(s32*)(this_ + 4), this_ + 0xc, *(f32*)(this_ + 0x27c), 0x4f3, -1, 1, 0, 0, 1);
                fn_8013CC50(*(s32*)(this_ + 4), this_ + 0xc, *(f32*)(this_ + 0x27c), 0x4f4, 0, 0, 0, 0, 1);
                fn_8013CC50(*(s32*)(this_ + 4), this_ + 0xc, *(f32*)(this_ + 0x27c), 0x4f5, 0, 0, 0, 0, 1);
                fn_8013CC50(*(s32*)(this_ + 4), this_ + 0xc, *(f32*)(this_ + 0x27c), 0x4f6, 0, 0, 0, 0, 1);
            } else {
                fn_8013CC50(*(s32*)(this_ + 4), this_ + 0xc, *(f32*)(this_ + 0x27c), 0x3d0, 1, 1, 0, 0, 1);
            }
        }
        *(s32*)(this_ + 0x250) = 0;
        *(f32*)(this_ + 0x284) = *(f32*)(this_ + 0xc);
        *(f32*)(this_ + 0x288) = *(f32*)(this_ + 0x10);
        *(f32*)(this_ + 0x28c) = *(f32*)(this_ + 0x14);
        *(f32*)(this_ + 0x44) = 0.0f;
        *(f32*)(this_ + 0x40) = 0.0f;
        *(f32*)(this_ + 0x3c) = 0.0f;
        *(s32*)(this_ + 0x230) = 6;
    case 6:
        if (*(u32*)(this_ + 0x294) != 0) {
            (*(HBMBEmitter**)(this_ + 0x294))->becomeInvalidEmitter();
            *(s32*)(this_ + 0x294) = 0;
        }
        if (*(u32*)(this_ + 0x298) != 0) {
            (*(HBMBEmitter**)(this_ + 0x298))->becomeInvalidEmitter();
            *(s32*)(this_ + 0x298) = 0;
        }
        fn_801F71A4((f32*)(this_ + 0xc), *(f32*)(this_ + 0x284), 0.1f, 1.0f);
        fn_801F71A4((f32*)(this_ + 0x10), *(f32*)(this_ + 0x288), 0.1f, 1.0f);
        fn_801F71A4((f32*)(this_ + 0x274), 0.0f, 0.1f, 0.1f);
        *(f32*)(this_ + 0x278) += 0.5f;
        if (*(f32*)(this_ + 0x274) < 0.1f) {
            if (*(u32*)(this_ + 0x290) != 0) {
                (*(s32*)(this_ + 0x250))++;
                if (*(s32*)(this_ + 0x250) < 40) {
                    break;
                }
                (*(HBMBEmitter**)(this_ + 0x290))->becomeInvalidEmitter();
            }
            this_[0x11c] = 0;
        }
        break;
    case 8:
        *(f32*)(this_ + 0x14) = 0.0f;
        *(f32*)(this_ + 0x27c) = 0.66f;
        if (*(u32*)(this_ + 0x90) == 8) {
            *(f32*)(this_ + 0x27c) = 1.32f;
        }
        fn_8013CC50(*(s32*)(this_ + 4), this_ + 0xc, *(f32*)(this_ + 0x27c), 0x4f7, -1, 1, 0, 0, 1);
        fn_8013CC50(*(s32*)(this_ + 4), this_ + 0xc, *(f32*)(this_ + 0x27c), 0x4f8, 0, 0, 0, 0, 1);
        fn_8013CC50(*(s32*)(this_ + 4), this_ + 0xc, *(f32*)(this_ + 0x27c), 0x4f9, 0, 0, 0, 0, 1);
        fn_8013CC50(*(s32*)(this_ + 4), this_ + 0xc, *(f32*)(this_ + 0x27c), 0x4fa, 0, 0, 0, 0, 1);
        if (fn_802DEB58() == 1) {
            fn_801F0E34(this_, 0x30022, 0);
        } else {
            fn_801F0E34(this_, 0x5005f, 0);
        }
        *(s32*)(this_ + 0x250) = 0;
        *(f32*)(this_ + 0x284) = *(f32*)(this_ + 0xc);
        *(f32*)(this_ + 0x288) = *(f32*)(this_ + 0x10);
        *(f32*)(this_ + 0x28c) = *(f32*)(this_ + 0x14);
        *(f32*)(this_ + 0x44) = 0.0f;
        *(f32*)(this_ + 0x40) = 0.0f;
        *(f32*)(this_ + 0x3c) = 0.0f;
        *(s32*)(this_ + 0x230) = 6;
        break;
    case 9: {
        s32 child = *(s32*)(this_ + 0x268);
        if (child < 0) {
            if (*(s32*)(this_ + 0x234) != 0) {
                break;
            }
            if (fn_8023AF14(&box, *(s32*)(this_ + 4), 200.0f, 0) >= 0) {
                break;
            }
            s32 param = 2;
            if (*(s32*)(this_ + 0x250) == 0) {
                param = 4;
            }
            param |= *(s32*)(this_ + 0x270) << 8;
            *(s32*)(this_ + 0x268) = Actor_CreateByID(fn_801F856C(), 0x48424d42, *(s32*)(this_ + 4), (f32*)(this_ + 0xc), param, -1, -1);
            if (*(s32*)(this_ + 0x268) < 0) {
                break;
            }
            if (*(s32*)(this_ + 0x270) == 0) {
                fn_802A381C(lbl_8053AC98, this_ + 0xc, *(s32*)(this_ + 4), 0x58);
            } else {
                fn_802A381C(lbl_8053AC98, this_ + 0xc, *(s32*)(this_ + 4), 0x84);
            }
            if (*(s32*)(this_ + 0x250) != 0) {
                fn_801F0E34(this_, 0x3001a, 0);
            }
            *(s32*)(this_ + 0x250) = 1;
        } else {
            u8* actor = (u8*)fn_801F666C(fn_801F856C(), child);
            if (actor == 0 || actor[0xc4] != 0) {
                *(s32*)(this_ + 0x234) = 360;
                *(s32*)(this_ + 0x268) = -1;
            }
        }
        break;
    }
    }

    if (this_[0x280] == 1) {
        *(s32*)(this_ + 0x24c) = 0;
        *(f32*)(this_ + 0x44) = 0.0f;
        *(f32*)(this_ + 0x40) = 0.0f;
        *(f32*)(this_ + 0x3c) = 0.0f;
        return;
    }

    u8 hit = 0;
    if (this_[0xc4] == 0 && *(s32*)(this_ + 0x230) != 5 &&
        (*(s32*)(this_ + 0x230) == 1 || *(s32*)(this_ + 0x230) == 2 || *(s32*)(this_ + 0x230) == 3 || (*(s32*)(this_ + 0x230) == 10 && *(s32*)(this_ + 0x258) == 1))) {
        if (((*(f32*)(this_ + 0x14) != zero && *(s32*)(this_ + 0x90) != 6) || (*(f32*)(this_ + 0x14) != zero && *(f32*)(this_ + 0x14) < 8.0f && *(s32*)(this_ + 0x90) == 6)) &&
            *(s32*)(this_ + 0x240) == 0 && *(s32*)(this_ + 0x244) == 0) {
            u8 mask = fn_801F2740(this_, -1);
            u8 other = 0;
            if (mask != 0) {
                i = 0;
                while (mask != 0) {
                    mask >>= 1;
                    if (mask != 0) {
                        i++;
                    }
                }
                s32 owner = *(s32*)(this_ + 0x260);
                if (owner >= 0) {
                    if (i != owner) {
                        if (!fn_8022F514(owner)) {
                            if (*(s32*)(this_ + 0x260) != fn_8022F3DC(i)) {
                                other = 1;
                            }
                        } else if (i != fn_8022F3DC(*(s32*)(this_ + 0x260))) {
                            s32 teamA = fn_8022F3DC(i);
                            s32 teamB = fn_8022F3DC(*(s32*)(this_ + 0x260));
                            if (teamB != teamA) {
                                other = 1;
                            }
                        }
                        if (other == 1) {
                            fn_801F3128(this_, &centre);
                            fn_80238548(i, hitType, &centre, 5);
                            hit = 1;
                        }
                    }
                } else {
                    hit = 1;
                }
            }
        }
        if (*(s32*)(this_ + 0x240) == 0) {
            if (!((*(s32*)(this_ + 0x90) == 5 || *(s32*)(this_ + 0x90) == 6) && *(s32*)(this_ + 0x258) != 1)) {
                if (*(s32*)(this_ + 0x230) == 10) {
                    if (fn_801F2DB4(this_, 0x4e554c4c, 0x4e554c4c, 0)) {
                        hit = 2;
                    }
                } else if (*(s32*)(this_ + 0x248) == 0) {
                    s32 id = fn_801F2718(this_, 0x48424d42);
                    if (!HBMB_IsSideView(*(s32*)(this_ + 4))) {
                        if (id >= 0) {
                            u8* actor = (u8*)fn_801F666C(fn_801F856C(), id);
                            if (actor != 0) {
                                if (*(u16*)(actor + 0x94) != 0 ||
                                    (*(u32*)(actor + 0x90) != 1 && *(f32*)(actor + 0x14) == zero && *(f32*)(this_ + 0x14) != zero)) {
                                    hit = 2;
                                } else if (*(f32*)(actor + 0x14) == zero && *(f32*)(this_ + 0x14) == zero) {
                                    if (fn_801F2DB4(this_, 0x4e554c4c, 0x48424d42, 0)) {
                                        hit = 2;
                                    }
                                }
                                ((JGeometry::TBox2f*)(this_ + 0x60))->set(-3.0f, -3.0f, 3.0f, 3.0f);
                            }
                        } else if (fn_801F2DB4(this_, 0x4e554c4c, 0x4e554c4c, 0)) {
                            hit = 2;
                        } else if (!(*(f32*)(this_ + 0x3c) == zero && *(f32*)(this_ + 0x40) == zero && *(f32*)(this_ + 0x44) == zero)) {
                            if (fn_801F2B20(this_, 0)) {
                                hit = 2;
                            }
                        }
                    } else {
                        if (id >= 0) {
                            u8* actor = (u8*)fn_801F666C(fn_801F856C(), id);
                            if (actor != 0) {
                                if (*(u16*)(actor + 0x94) != 0 || fn_801F2DB4(this_, 0x4e554c4c, 0x48424d42, 0)) {
                                    hit = 2;
                                }
                                ((JGeometry::TBox2f*)(this_ + 0x60))->set(-3.0f, -3.0f, 3.0f, 3.0f);
                            }
                        } else if (fn_801F2DB4(this_, 0x4e554c4c, 0x4e554c4c, 0)) {
                            hit = 2;
                        } else if (*(f32*)(this_ + 0x10) != *(f32*)(this_ + 0x1c)) {
                            if (fn_801F2B20(this_, 0)) {
                                hit = 2;
                            }
                        }
                    }
                }
            }
            if (!hit && fn_801A4F5C(*(void**)(this_ + 0x198), &box, &pos2) != 0) {
                hit = 1;
            }
            if (!hit && *(s32*)(this_ + 0x230) == 10) {
                if (fn_801A4D1C(*(void**)(this_ + 0x198), &box, &pos2) != 0 ||
                    fn_801A6108(*(void**)(this_ + 0x198), &box, &pos2) != 0 ||
                    fn_801A46FC(*(void**)(this_ + 0x198), &box, &pos2) != 0) {
                    hit = 1;
                }
            }
            for (i = 0; i < 4; i++) {
                if (!hit && fn_801F285C(this_, 0, 0, 1, i) >= 0) {
                    hit = 2;
                }
            }
            if (hit || *(s32*)(this_ + 0x108) == 0) {
                if (*(s32*)(this_ + 0x230) == 10) {
                    if (*(s32*)(this_ + 0x270) == 0) {
                        fn_802A381C(lbl_8053AC98, this_ + 0xc, *(s32*)(this_ + 4), 0x59);
                    } else {
                        fn_802A381C(lbl_8053AC98, this_ + 0xc, *(s32*)(this_ + 4), 0x85);
                    }
                }
                ((VObj*)this_)->v19();
            }
        }
    }

    if (*(s32*)(this_ + 0x230) == 2 || *(s32*)(this_ + 0x230) == 3) {
        if (*(s32*)(this_ + 0x238) < 100) {
            (*(s32*)(this_ + 0x254))++;
            if (*(s32*)(this_ + 0x238) < 50 && (*(s32*)(this_ + 0x254) & 1)) {
                (*(s32*)(this_ + 0x254))++;
            }
            *(s32*)(this_ + 0x254) &= 7;
            if (*(s32*)(this_ + 0x254) == 0) {
                *(s32*)(this_ + 0x24c) ^= 1;
            }
        }
        if (*(s32*)(this_ + 0x238) == 0) {
            ((VObj*)this_)->v19();
        }
    }
    if (*(s32*)(this_ + 0x234) > 0) {
        (*(s32*)(this_ + 0x234))--;
    }
    if (*(s32*)(this_ + 0x238) > 0) {
        (*(s32*)(this_ + 0x238))--;
    }
    if (*(s32*)(this_ + 0x23c) > 0) {
        (*(s32*)(this_ + 0x23c))--;
    }
    if (*(s32*)(this_ + 0x240) > 0) {
        (*(s32*)(this_ + 0x240))--;
    }
    if (*(s32*)(this_ + 0x244) > 0) {
        (*(s32*)(this_ + 0x244))--;
    }
    if (*(s32*)(this_ + 0x248) > 0) {
        (*(s32*)(this_ + 0x248))--;
    }
}

extern "C" void* fn_8014CF28(u32* this_, s16 freeFlag) {
    if (this_ != 0) {
        u32* p = this_;
        s32 i = 0;
        *(char**)this_ = lbl_8049F784;
        do {
            fn_801EE434((void*)p[0xa4]);
            i++;
            p++;
        } while (i < 3);
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

#pragma opt_propagation off
#pragma opt_lifetimes off
extern "C" void fn_8014CFBC(u8* p) {
    struct VObj {
        virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
        virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
        virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
        virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
        virtual void v20(); virtual void v21();
    };
    s32 room;
    u8* this_ = p;
    u32 tag = 0x53308;
    s32 neg = -1;
    u32 priority = 2;
    u32 zero = 0;

    *(f32*)(p + 0x60) = -7.0f;
    *(f32*)(p + 0x64) = -7.0f;
    *(f32*)(p + 0x68) = 7.0f;
    *(f32*)(p + 0x6c) = 7.0f;
    *(f32*)(p + 0x80) = -7.0f;
    *(f32*)(p + 0x84) = -7.0f;
    *(f32*)(p + 0x88) = 7.0f;
    *(f32*)(p + 0x8c) = 7.0f;
    *(s32*)(p + 0x24c) = zero;
    *(s32*)(p + 0x250) = zero;
    *(s32*)(p + 0x254) = zero;
    *(s32*)(p + 0x258) = zero;
    *(s32*)(p + 0x25c) = zero;
    *(s32*)(p + 0x260) = zero;
    *(s32*)(p + 0x264) = zero;
    *(s32*)(p + 0x234) = zero;
    *(s32*)(p + 0x238) = zero;
    *(s32*)(p + 0x23c) = zero;
    *(s32*)(p + 0x240) = zero;
    *(s32*)(p + 0x244) = zero;
    *(s32*)(p + 0x248) = zero;
    *(s32*)(p + 0x108) = 2;
    *(s32*)(p + 0x26c) = zero;
    *(u8*)(p + 0x280) = zero;
    *(f32*)(p + 0x27c) = 1.0f;
    *(s32*)(p + 0x290) = zero;
    *(s32*)(p + 0x294) = zero;
    *(s32*)(p + 0x298) = zero;
    *(f32*)(p + 0x274) = 1.0f;
    *(s32*)(p + 0x268) = -1;
    *(u32*)(p + 0xb0) = 0x53308;
    *(u32*)(p + 0x270) = (*(u32*)(p + 0x90) >> 8) & 1;
    *(u32*)(p + 0x90) = *(u32*)(p + 0x90) & 0xff;
    *(u16*)(p + 0x94) = zero;
    *(s32*)(p + 0x260) = -1;
    *(f32*)(p + 0x278) = 0.0f;
    switch (*(u32*)(p + 0x90)) {
    case 10:
        *(s32*)(this_ + 0x248) = 0x14;
    case 0:
    case 8:
        *(s32*)(this_ + 0x238) = 0x12c;
        *(s32*)(this_ + 0x230) = 2;
        *(u32*)(this_ + 0xb0) = 0x73308;
        room = *(s32*)(this_ + 4);
        u8* state = (u8*)fn_802D6A9C();
        state += 0x10000;
        if (state[room + 0x31df] != 0) {
            *(f32*)(this_ + 0x10) = *(f32*)(this_ + 0x10) - *(f32*)(this_ + 0x14);
            *(f32*)(this_ + 0x14) = 0.0f;
            *(f32*)(this_ + 0x44) = 0.0f;
        }
        if (*(u32*)(this_ + 0x90) == 8) {
            *(f32*)(this_ + 0x60) = -13.0f;
            *(f32*)(this_ + 0x64) = -13.0f;
            *(f32*)(this_ + 0x68) = 13.0f;
            *(f32*)(this_ + 0x6c) = 13.0f;
            *(f32*)(this_ + 0x274) = 2.0f;
        }
        if (*(u32*)(this_ + 0x294) == 0) {
            *(s32*)(this_ + 0x294) = fn_8013CC50(*(s32*)(this_ + 4), this_ + 0xc, *(f32*)(this_ + 0x274), 0x66, 0, 0, 0, 0, 0);
        }
        if (*(u32*)(this_ + 0x298) == 0) {
            *(s32*)(this_ + 0x298) = fn_8013CC50(*(s32*)(this_ + 4), this_ + 0xc, *(f32*)(this_ + 0x274), 0x67, 0, 0, 0, 0, 0);
        }
        break;
    default:
    case 5:
    case 6:
        *(s32*)(this_ + 0x240) = 0x32;
    case 3:
    case 9:
        *(s32*)(this_ + 0x240) = 0x32;
        if (*(u32*)(this_ + 0x90) == 9) {
            *(f32*)(this_ + 0x60) = -13.0f;
            *(f32*)(this_ + 0x64) = -13.0f;
            *(f32*)(this_ + 0x68) = 13.0f;
            *(f32*)(this_ + 0x6c) = 13.0f;
            *(f32*)(this_ + 0x274) = 2.0f;
        }
        *(u32*)(this_ + 0xb0) = 0x73308;
        *(s32*)(this_ + 0x230) = 0;
        break;
    case 1:
        *(f32*)(this_ + 0x60) = 0.0f;
        *(f32*)(this_ + 0x64) = 0.0f;
        *(f32*)(this_ + 0x68) = 0.0f;
        *(f32*)(this_ + 0x6c) = 0.0f;
        *(f32*)(this_ + 0x274) = 0.0f;
        *(u32*)(this_ + 0xb0) = zero;
        *(s32*)(this_ + 0x230) = 9;
        break;
    case 2:
        *(f32*)(this_ + 0x274) = 0.0f;
    case 4:
        if (lbl_8053AAF8[0x7f] == 0) {
            *(u8*)(this_ + 0x11f) = 1;
            f32 high;
            f32 low;
            low = -10.0f;
            high = 10.0f;
            *(f32*)(this_ + 0x60) = low;
            *(f32*)(this_ + 0x64) = low;
            *(f32*)(this_ + 0x68) = high;
            *(f32*)(this_ + 0x6c) = high;
            *(u32*)(this_ + 0xb0) = 0x53303;
            *(s32*)(this_ + 0x230) = 10;
        } else {
            ((VObj*)lbl_8053AAF8)->v19();
        }
        break;
    case 7:
    case 11:
    case 12:
    case 13:
        *(s32*)(this_ + 0x24c) = 2;
        *(f32*)(this_ + 0x274) = 1.0f;
        if (*(s32*)(this_ + 0x90) == 13) {
            *(f32*)(this_ + 0x274) = 2.0f;
            *(f32*)(this_ + 0x27c) = 2.0f;
        }
        fn_801F0E34(this_, 0x30001, 0);
        *(s32*)(this_ + 0x234) = lbl_8049F760[*(s32*)(this_ + 0x24c)];
        *(s32*)(this_ + 0x230) = 4;
        break;

    }
}
#pragma opt_lifetimes reset
#pragma opt_propagation reset
extern "C" void fn_8014D304(u8* this_) {
    struct VObj {
        virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
        virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
        virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
        virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
        virtual void v20(); virtual void v21();
    };
    ((VObj*)this_)->v19();
}

#pragma opt_propagation off
extern "C" void fn_8014D330(u8* this_) {
    f32 out[3];
    JGeometry::TVec3f pos;
    f32 zero = lbl_8053D128;

    *(f32*)(this_ + 0x44) = zero;
    *(f32*)(this_ + 0x40) = zero;
    *(f32*)(this_ + 0x3c) = zero;
    *(s32*)(this_ + 0xb0) = 0;
    fn_802D79E8(fn_802D6A9C(), *(u32*)(this_ + 4), 0, lbl_8053D1A4, lbl_8053D128);
    fn_80134DE4(lbl_8053AAF8, 1, 0);
    *(u16*)(this_ + 0x94) = 1;
    if (*(u32*)(this_ + 0x90) == 8 || *(u32*)(this_ + 0x90) == 9) {
        *(f32*)(this_ + 0x27c) = lbl_8053D174;
    }
    if (*(u32*)(this_ + 0x294) != 0) {
        forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(*(void**)((char*)fn_8013C824() + 0xc), *(void**)(this_ + 0x294));
        *(s32*)(this_ + 0x294) = 0;
    }
    if (*(u32*)(this_ + 0x298) != 0) {
        forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(*(void**)((char*)fn_8013C824() + 0xc), *(void**)(this_ + 0x298));
        *(s32*)(this_ + 0x298) = 0;
    }
    fn_8013CC50(*(u32*)(this_ + 4), this_ + 0xc, *(f32*)(this_ + 0x27c), 0x59, 1, 1, 0, 0, 1);
    fn_8013CC50(*(u32*)(this_ + 4), this_ + 0xc, *(f32*)(this_ + 0x27c), 0x5a, 1, 1, 0, 0, 1);
    fn_8013CC50(*(u32*)(this_ + 4), this_ + 0xc, *(f32*)(this_ + 0x27c), 0x5b, 1, 1, 0, 0, 1);
    if (*(u32*)(this_ + 0x90) == 8 || *(u32*)(this_ + 0x90) == 9) {
        fn_8013CC50(*(u32*)(this_ + 4), this_ + 0xc, lbl_8053D130, 0x5c, 1, 1, 0, 0, 1);
    }
    fn_801F0E34(this_, 0x30001, 0);
    *(s32*)(this_ + 0x24c) = 0;
    f32 z=0.0f;
    *(s32*)(this_ + 0x234) = lbl_8049F760[*(s32*)(this_ + 0x24c)];
    out[0] = out[1] = out[2] = z;
    if (*(s32*)(this_ + 0x90) != 7 && *(s32*)(this_ + 0x90) != 0xd && *(s32*)(this_ + 0x90) != 0xb) {
        ((JGeometry::TBox2f*)(this_+0x60))->set(-16.0f,-16.0f,16.0f,16.0f);
        if (*(s32*)(this_ + 0x90) == 8 || *(s32*)(this_ + 0x90) == 9) {
            ((JGeometry::TBox2f*)(this_+0x60))->set(-32.0f,-32.0f,32.0f,32.0f);
        }
    }
    if (*(u32*)(this_ + 0x90) != 0xc) {
        if (*(u32*)(this_ + 0x90) != 8 && *(u32*)(this_ + 0x90) != 9) {
            if (fn_8029EDB8(lbl_8053AC98, this_ + 0xc, 0, *(u32*)(this_ + 4), out) == 1) {
                fn_8014D868(this_, out);
            }
        } else {
            
            for (s32 j = 0; j < 2; j++) {
                f32 fj = 16.0f * (f32)j;
                for (s32 i = 0; i < 2; i++) {
                    u32 room=*(u32*)(this_+4);
                    pos.set((*(f32*)(this_+0xc)-8.0f)+fj,16.0f*(f32)i+(*(f32*)(this_+0x10)-8.0f),*(f32*)(this_+0x14));
                    if (fn_8029EDB8(lbl_8053AC98, &pos, 0, room, out) == 1) {
                        fn_8014D868(this_, out);
                    }
                }
            }
        }
    } else {
        fn_8029EDB8(lbl_8053AC98, this_ + 0xc, 0, *(u32*)(this_ + 4), out);
    }
    *(s32*)(this_ + 0x230) = 5;
}
#pragma opt_propagation reset
extern "C" u16 fn_802265FC(f32* pos, s32 room);
extern "C" u8 fn_802DE9A0(void);
extern "C" u8 fn_802DEB58(void);
extern "C" f32 lbl_8053D128;
extern "C" f32 lbl_8053D12C;
extern "C" f32 lbl_8053D160;
extern "C" f32 lbl_8053D178;
extern "C" f32 lbl_8053D198;
extern "C" BOOL fn_8014D6DC(u8* this_) {
    f32 pos[2];
    f32 x;
    f32 y;
    f32 minX;
    f32 maxX;
    f32 minY;
    f32 maxY;

    if (*(f32*)(this_ + 0x14) > 0.1f) {
        return 0;
    }
    y = *(f32*)(this_ + 0x10);
    x = *(f32*)(this_ + 0xc);
    minX = x + -3.0f;
    maxX = x + 3.0f;
    minY = y + -3.0f;
    maxY = y + 3.0f;
    pos[0] = maxX + 0.5f * (minX - maxX);
    pos[1] = maxY + 0.5f * (minY - maxY);
    u16 kind = fn_802265FC(pos, *(s32*)(this_ + 4));
    if (kind == 3) {
        *(f32*)(this_ + 0x284) = *(f32*)(this_ + 0xc);
        *(f32*)(this_ + 0x288) = *(f32*)(this_ + 0x10);
        *(f32*)(this_ + 0x28c) = *(f32*)(this_ + 0x14);
        *(f32*)(this_ + 0x44) = 0.0f;
        *(f32*)(this_ + 0x40) = 0.0f;
        *(f32*)(this_ + 0x3c) = 0.0f;
        *(s32*)(this_ + 0x230) = 6;
        return 1;
    } else if (kind == 0xe) {
        *(f32*)(this_ + 0x284) = *(f32*)(this_ + 0xc);
        *(f32*)(this_ + 0x288) = *(f32*)(this_ + 0x10);
        *(f32*)(this_ + 0x28c) = *(f32*)(this_ + 0x14);
        *(f32*)(this_ + 0x44) = 0.0f;
        *(f32*)(this_ + 0x40) = 0.0f;
        *(f32*)(this_ + 0x3c) = 0.0f;
        if (fn_802DE9A0() == 1 || fn_802DEB58() == 1) {
            *(s32*)(this_ + 0x230) = 8;
        } else {
            *(s32*)(this_ + 0x230) = 6;
        }
        return 1;
    } else if (kind == 0xd || kind == 0x3b) {
        *(f32*)(this_ + 0x284) = *(f32*)(this_ + 0xc);
        *(f32*)(this_ + 0x288) = *(f32*)(this_ + 0x10);
        *(f32*)(this_ + 0x28c) = *(f32*)(this_ + 0x14);
        *(f32*)(this_ + 0x44) = 0.0f;
        *(f32*)(this_ + 0x40) = 0.0f;
        *(f32*)(this_ + 0x3c) = 0.0f;
        *(s32*)(this_ + 0x230) = 7;
        return 1;
    }
    return 0;
}

extern "C" void fn_8014D868(u8* this_, f32* pos) {
    s32 list[1024];
    s32 i;
    s32* entry;
    f32* pos2 = pos;
    s32 count;
    s32 id;
    f32* q;
    u8* base = this_;
    count = fn_801F7818(fn_801F856C(), 0x57415250, *(u32*)(base + 4), list, -1);
    entry = list;
    for (i = 0; i < count; i++) {
        u8* p = (u8*)*entry;
        if (p != 0) {
            f32 dx = *(f32*)(p + 0xc) - pos2[0];
            f32 dz = *(f32*)(p + 0x10) - pos2[1];
            f32 dist = dolsqrtfull(dx * dx + dz * dz);
            if (dist < 24.0f) {
                u32 type = (*(u32*)(p + 0x90) >> 24) & 7;
                q = (f32*)(p + 0x238);
                id = type + 7;
                if (type == 0) {
                    id = type;
                }
                Actor_CreateByID(fn_801F856C(), 0x48424d42, id, q, 0xc, -1, -1);
            }
        }
        entry++;
    }
}

extern "C" void fn_8014DA20(u8* this_) {
    s32 idx = *(s32*)(this_ + 0xa0);
    if (idx >= 0) {
        void* p = fn_801F666C(fn_801F856C(), idx);
        if (p != 0 && *(u32*)((u8*)p + 0x1a0) == 0x41525257) {
            fn_8013CB44(*(void**)(this_ + 0x294), this_ + 0xc, 0, 0, 0);
            fn_8013CB44(*(void**)(this_ + 0x298), this_ + 0xc, 0, 0, 0);
        }
    }
}
#include "JSystem/JAudio/JASFakeMatchFSA.h"
