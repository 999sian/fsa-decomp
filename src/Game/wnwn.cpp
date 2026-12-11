// Functions imported from EverydaySimpleDev/FSA-Decomp (CC0).
// TU 80184D64-80187144 (WNWN). Remaining functions are not yet decompiled.
#include "types.h"
#include <math.h>
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JMath/JMath.h"

extern const f32 lbl_8053DF40;
extern const f32 lbl_8053DF44;
extern const f32 lbl_8053DF54;
extern const f32 lbl_8053DF60;
extern const f32 lbl_8053DFD0;
extern const f32 lbl_8053DFD4;
extern const f32 lbl_8053DFD8;

// from src/Game/fn_80184D64_dtor.cpp
extern "C" void __dt__5ActorFv(void* this_, int flag);
extern "C" void __dl__FPv(void* this_);
extern void* lbl_804A18E0[];

extern "C" void* fn_80184D64(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        *(void**)this_ = lbl_804A18E0;
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

struct WnwnVec {
    f32 x, y, z;
};

struct Wnwn {
    u8 pad0[0xc];
    WnwnVec pos;          // 0x0c
    u8 pad18[0x274 - 0x18];
    s16 ang[10];          // 0x274
    u8 pad288[0x294 - 0x288];
    WnwnVec trail[10];    // 0x294
    WnwnVec trail2[10];   // 0x30c
    WnwnVec home;         // 0x384
};

struct WnwnRandom {
    u32 seed;
    f32 get_ufloat_1() {
        union { f32 f; u32 s; } out;
        seed = seed * 0x19660d + 0x3c6ef35f;
        out.s = (seed >> 9) | 0x3f800000;
        return out.f - lbl_8053DF40;
    }
};
struct WnwnGame {
    u8 pad[0xb4];
    WnwnRandom rnd;
    f32 getRandom() { return rnd.get_ufloat_1(); }
};
extern WnwnGame* lbl_8053AAF8;
extern "C" u16 fn_801F6874(s32 dir);

extern const f32 lbl_8053DF48;
extern const f32 lbl_8053DF4C;
extern const f32 lbl_8053DF50;
extern const f32 lbl_8053DF58;
extern const f32 lbl_8053DF5C;
extern const f64 lbl_8053DF68;
extern const f64 lbl_8053DF70;
extern const f64 lbl_8053DF78;
extern const f32 lbl_8053DF80;
extern const f32 lbl_8053DF84;
extern const f32 lbl_8053DF88;
extern const f32 lbl_8053DF8C;
extern const f32 lbl_8053DF90;
extern const f32 lbl_8053DF94;
extern const f32 lbl_8053DF98;
extern const f32 lbl_8053DF9C;
extern const f32 lbl_8053DFA0;
extern const f32 lbl_8053DFA4;
extern const f32 lbl_8053DFA8;
extern const f32 lbl_8053DFAC;
extern const f32 lbl_8053DFB0;
extern const f32 lbl_8053DFB4;
extern const f32 lbl_8053DFB8;
extern const f32 lbl_8053DFBC;
extern const f32 lbl_8053DFC0;
extern const f32 lbl_8053DFC4;

struct WnwnVec2 {
    f32 x, y;
    WnwnVec2() {}
    WnwnVec2(f32 x_, f32 y_) {
        x = x_;
        y = y_;
    }
};

struct WnwnBox {
    f32 x0, y0, x1, y1;
};

struct WnwnActorList {
    u8 pad[8];
    char* actors[0x400];  // 0x0008
    s32 count;            // 0x1008
};

static inline bool wnwnSameRoom(s32 a, s32 b) {
    return a == b;
}
static inline s16 wnwnRadToAngle(f32 rad) {
    return rad * 10430.378f;
}
static inline f32 wnwnRandom() {
    return lbl_8053AAF8->getRandom();
}
static inline f32 wnwnSqrt(f32 mag) {
    if (mag > 0.0f) {
        f64 tmpd = __frsqrte(mag);
        tmpd = 0.5 * tmpd * (3.0 - mag * (tmpd * tmpd));
        tmpd = 0.5 * tmpd * (3.0 - mag * (tmpd * tmpd));
        tmpd = 0.5 * tmpd * (3.0 - mag * (tmpd * tmpd));
        return mag * tmpd;
    } else if (mag < 0.0) {
        return NAN;
    } else if (fpclassify(mag) == 1) {
        return NAN;
    } else {
        return mag;
    }
}

#define WN_F32(o) (*(f32*)(this_ + (o)))
#define WN_S32(o) (*(s32*)(this_ + (o)))
#define WN_U16(o) (*(u16*)(this_ + (o)))
#define WN_VEC(o) (*(JGeometry::TVec3<f32>*)(this_ + (o)))

extern "C" void fn_80186D24(char* this_) {
    f32 b = lbl_8053DF60;
    f32 a = lbl_8053DFD0;
    *(f32*)(this_ + 0x60) = a;
    *(f32*)(this_ + 0x64) = a;
    *(f32*)(this_ + 0x68) = b;
    *(f32*)(this_ + 0x6c) = b;
    *(f32*)(this_ + 0x80) = a;
    *(f32*)(this_ + 0x84) = a;
    *(f32*)(this_ + 0x88) = b;
    *(f32*)(this_ + 0x8c) = b;
    *(f32*)(this_ + 0x70) = lbl_8053DFD4;
    *(f32*)(this_ + 0x74) = lbl_8053DFD4;
    *(f32*)(this_ + 0x78) = lbl_8053DF54;
    *(f32*)(this_ + 0x7c) = lbl_8053DF54;
    *(s32*)(this_ + 0x24c) = 0;
    *(s32*)(this_ + 0x250) = 0;
    *(s32*)(this_ + 0x254) = 0;
    *(s32*)(this_ + 0x258) = 0;
    *(s32*)(this_ + 0x25c) = 0;
    *(s32*)(this_ + 0x234) = 0;
    *(s32*)(this_ + 0x238) = 0;
    *(s32*)(this_ + 0x23c) = 0;
    *(s32*)(this_ + 0x240) = 0;
    *(s32*)(this_ + 0x244) = 0;
    *(s32*)(this_ + 0x248) = 0;
    *(s32*)(this_ + 0x98) = (s32)(lbl_8053DFD8 * lbl_8053AAF8->rnd.get_ufloat_1());
    *(s16*)(this_ + 0x272) = fn_801F6874(*(s32*)(this_ + 0x98));
    *(s32*)(this_ + 0x264) = (*(s32*)(this_ + 0x98) << 1) + *(s32*)(this_ + 0x24c);
    *(f32*)(this_ + 0x288) = *(f32*)(this_ + 0x28c) = *(f32*)(this_ + 0x290) = lbl_8053DF44;
    Wnwn* w = (Wnwn*)this_;
    w->home.x = w->pos.x;
    w->home.y = w->pos.y;
    w->home.z = w->pos.z;
    *(u16*)(this_ + 0x270) = 0xffff;
    for (s32 i = 0; i < 10; i++) {
        w->trail[i].x = w->pos.x;
        w->trail[i].y = w->pos.y;
        w->trail[i].z = w->pos.z;
        w->trail2[i].x = w->pos.x;
        w->trail2[i].y = w->pos.y;
        w->trail2[i].z = w->pos.z;
        w->ang[i] = 0;
    }
    *(f32*)(this_ + 0x26c) = lbl_8053DF44;
    *(s32*)(this_ + 0x268) = 3;
    *(s32*)(this_ + 0x260) = -1;
    *(s32*)(this_ + 0x118) = 4;
    *(u32*)(this_ + 0xb0) = 0x0a040004;
    *(s32*)(this_ + 0x230) = 0;
}

struct WnwnDrawKey {
    s32 a, b;
    WnwnDrawKey() { a = -1; b = -1; }
};

struct WnwnDrawParam {
    u8 map[16];      // 0x00
    WnwnDrawKey key; // 0x10
    s32 c;           // 0x18
    u8 palette;      // 0x1c
    s8 color;        // 0x1d
    u8 f1e, f1f, f20, f21, f22, f23, f24, f25, f26;
    s32 blend;       // 0x28
    u8 f2c, f2d, f2e;
    s32 g;           // 0x30
    s32 h;           // 0x34
    s32 i;           // 0x38

    WnwnDrawParam() {
        for (u8 n = 0; n < 16; n++) {
            map[n] = n;
        }
        key.a = -1;
        key.b = 0;
        c = 0;
        palette = 0;
        color = 0;
        f1e = 0;
        f1f = 1;
        f20 = 1;
        f21 = 0;
        f22 = 0;
        f23 = 0;
        f24 = 0;
        f25 = 0;
        f26 = 1;
        blend = 3;
        f2c = 1;
        f2d = 0;
        f2e = 0;
        g = -1;
        h = 0;
        i = 2;
    }
};

extern "C" void fn_801F06F0(void* actor, const char* tbl, s32 idx, WnwnDrawParam* param, s32 p5, f32 a, f32 b);
extern const char lbl_80466ED8[];

extern "C" void fn_80184DC4(char* this_) {
    Wnwn* w = (Wnwn*)this_;
    WnwnDrawParam param;
    s32 i = 0;
    JGeometry::TVec3<f32> save = *(JGeometry::TVec3<f32>*)&w->pos;
    if (*(s32*)(this_ + 0x260) >= 0) {
        i = 1;
    }
    for (; i < 9; i++) {
        w->pos.x = w->trail[i].x;
        w->pos.y = w->trail[i].y;
        w->pos.z = w->trail[i].z;
        param.f20 = 0;
        param.color = -1;
        fn_801F06F0(this_, lbl_80466ED8, 0x13b, &param, 7, 1.0f, 1.0f);
    }
    w->pos.x = save.x;
    w->pos.y = save.y;
    w->pos.z = save.z;
    param.f20 = 0;
    param.color = 0;
    fn_801F06F0(this_, lbl_80466ED8, *(s32*)(this_ + 0x264) + 0x134, &param, 0, lbl_8053DF40, lbl_8053DF40);
}

extern "C" void* fn_802D6A9C(void);
extern "C" u8 fn_802DCD0C(void* mgr);
extern "C" u16 fn_80226998(const WnwnVec2& pos, s32 room);
static inline u16 wnwnTileAt(const WnwnVec2& pos, s32 room) {
    return fn_80226998(pos, room);
}
extern "C" void fn_801F71A4(f32* value, f32 target, f32 rate, f32 step);
extern "C" void fn_801EF510(void* this_);
extern "C" s32 fn_801F285C(void* this_, s32 a, s32 b, s32 c, s32 d);
extern "C" u8 fn_80237948(s32 a, void* b);
extern "C" s32 fn_8013CC50(u32 id, void* p, f32 f, u32 a, u32 b, u32 c, u32 d, u32 e, u32 g);
extern "C" void fn_801F0E34(void* a, s32 b, s32 c);
extern "C" u8 fn_801F2B7C(void* this_, s32 a, s32 b, s32 c);
extern "C" u8 fn_801F2618(void* this_, s32 a, s32 b);
extern "C" s32 fn_8023AA18(void* box, s32 room, void* pos);
extern "C" s32 ClassifyBamAngleToQuadrant(u32 ang);
extern "C" u8 fn_8023F264(s32 i);
extern "C" s32 fn_8023DE58(s32 i);
static inline bool wnwnPlayerInRoom(int i, s32 room) {
    return room == fn_8023DE58(i);
}
extern "C" JGeometry::TVec3<f32>* fn_8023E724(s32 i);
extern "C" void fn_801EEC98(void* this_, s32 idx, u16* angOut, s32* quadOut, f32* distOut, s32* idxOut, s32 sel, s32 mode);
extern "C" s32 fn_80138A30(void* game);
extern "C" u8 fn_8022F478(s32 i);
extern "C" void* fn_801F856C(void);
extern "C" s32 fn_801F7664(void* list, void* pos, s32 a);
extern "C" char* fn_801F666C(void* list, s32 id);
extern "C" s32 fn_802265FC(void* pos, s32 room);
extern "C" u8 fn_801F6758(void* pos, f32 range, s32 room);
extern "C" u8 fn_801F2B20(void* this_, s32 a);
static inline char* wnwnGetActor(s32 id) {
    return fn_801F666C(fn_801F856C(), id);
}
static inline bool wnwnActorInSameRoom(char* this_, s32 id) {
    if (id >= 0) {
        char* a = fn_801F666C(fn_801F856C(), id);
        if (WN_S32(4) == *(s32*)(a + 4)) {
            return true;
        }
    }
    return false;
}
static inline s32 wnwnTargetId(char* this_) {
    return WN_S32(0x254);
}
static inline s32 wnwnActorCount() {
    return ((WnwnActorList*)fn_801F856C())->count;
}
static inline f32 wnwnAbsDiff(f32 a, f32 b) {
    return __fabs(a - b);
}
extern "C" void fn_80184FC0(char* this_) {
    Wnwn* w = (Wnwn*)this_;
    JGeometry::TVec3<f32> diff;
    WnwnBox box;
    WnwnVec2 c9;
    WnwnVec2 centre;
    f32 bx0 = WN_F32(0x80);
    f32 by0 = WN_F32(0x84);
    f32 bx1 = WN_F32(0x88);
    f32 by1 = WN_F32(0x8c);
    WnwnVec2 p(WN_F32(0xc), WN_F32(0x10));
    f32 dist = lbl_8053DF44;
    s32 dir = -1;

    WN_S32(0x108) = 10000;

    if (WN_U16(0x270) == 0xffff) {
        if (!fn_802DCD0C(fn_802D6A9C())) {
            s32 room = WN_S32(4);
            WN_U16(0x270) = fn_80226998(WnwnVec2(WN_F32(0x384), WN_F32(0x388)), room);
        }
        return;
    }

    fn_801F71A4(&WN_F32(0x3c), WN_F32(0x288), lbl_8053DF48, lbl_8053DF40);
    fn_801F71A4(&WN_F32(0x40), WN_F32(0x28c), lbl_8053DF48, lbl_8053DF40);
    WN_VEC(0xc).add(WN_VEC(0x3c));
    fn_801EF510(this_);

    for (int i = 0; i < 4; i++) {
        s32 r = fn_801F285C(this_, 0, 0, 0, i);
        if (r >= 0 && WN_S32(0x260) != r) {
            f32 cx;
            f32 cy;
            f32 x0;
            f32 y0;
            f32 x1;
            f32 y1;
            cy = WN_F32(0x10);
            y0 = WN_F32(0x64);
            y1 = WN_F32(0x6c);
            cx = WN_F32(0xc);
            y0 += cy;
            x0 = WN_F32(0x60);
            y1 += cy;
            x1 = WN_F32(0x68);
            x0 += cx;
            x1 += cx;
            centre.x = lbl_8053DF4C * (x0 - x1) + x1;
            centre.y = lbl_8053DF4C * (y0 - y1) + y1;
            if (fn_80237948(r, &centre)) {
                fn_8013CC50(WN_S32(4), this_ + 0xc, lbl_8053DF40, 0x117, 0, 1, 0, 0, 1);
                fn_8013CC50(WN_S32(4), this_ + 0xc, lbl_8053DF40, 0x118, 0, 1, 0, 0, 1);
                fn_801F0E34(this_, 0x400d1, 0);
            }
        }
    }

    if (fn_801F2B7C(this_, WN_S32(0x114), WN_S32(0x260), 6) && WN_S32(0x230) == 8 && WN_S32(0x238) == 0) {
        WN_F32(0x3c) *= lbl_8053DF50;
        WN_F32(0x40) *= lbl_8053DF50;
        WN_F32(0x288) = WN_F32(0x28c) = WN_F32(0x290) = lbl_8053DF44;
        WN_F32(0x44) = lbl_8053DF54;
        WN_S32(0x238) = 20;
        if (WN_S32(0x268) > 0) {
            WN_S32(0x268)--;
        }
    }

    if (WN_S32(0x230) == 7 || WN_S32(0x230) == 8) {
        fn_801F2618(this_, 0, 0);
    }

    if (WN_S32(0x260) < 0) {
        WnwnVec2 home(WN_F32(0x384), WN_F32(0x388));
        box = *(WnwnBox*)(this_ + 0x70);
        box.x0 += home.x;
        box.y0 += home.y;
        box.x1 += home.x;
        box.y1 += home.y;
        WN_S32(0x260) = fn_8023AA18(&box, WN_S32(4), &home);
        if (WN_S32(0x260) >= 0) {
            s32 room = WN_S32(4);
            if (WN_U16(0x270) != (u16)fn_80226998(WnwnVec2(WN_F32(0x384), WN_F32(0x388)), room)) {
                WN_S32(0x240) = (s32)(lbl_8053DF58 * wnwnRandom()) + 50;
                WN_S32(0x230) = 6;
            } else {
                WN_S32(0x260) = -1;
            }
        }
    }

    switch (WN_S32(0x230)) {
    case 0:
        WN_S32(0x234) = 0;
        WN_S32(0x24c) = 0;
        WN_S32(0x238) = (s32)(lbl_8053DF5C * wnwnRandom()) + 30;
        WN_F32(0x26c) = lbl_8053DF60;
        WN_F32(0x288) = WN_F32(0x28c) = WN_F32(0x290) = lbl_8053DF44;
        WN_S32(0x230) = 1;
    case 1: {
        f32 dx;
        f32 dy;
        dy = WN_F32(0x10) - WN_F32(0x388);
        dx = WN_F32(0xc) - WN_F32(0x384);
        if (wnwnSqrt(dx * dx + dy * dy) >= lbl_8053DF80) {
            f32 rad;
            w->pos.x = w->trail[9].x;
            w->pos.y = w->trail[9].y;
            w->pos.z = w->trail[9].z;
            WN_F32(0x3c) = WN_F32(0x40) = WN_F32(0x44) = lbl_8053DF44;
            WN_F32(0x288) = WN_F32(0x28c) = WN_F32(0x290) = lbl_8053DF44;
            rad = JMAAtan2Radian(-dx, -dy);
            rad *= 10430.378f;
            *(s16*)(this_ + 0x272) = (s16)rad;
            WN_S32(0x238) = (s32)(lbl_8053DF54 * wnwnRandom()) + 10;
        } else {
            w->trail[9].x = w->pos.x;
            w->trail[9].y = w->pos.y;
            w->trail[9].z = w->pos.z;
            w->trail2[9].x = w->pos.x;
            w->trail2[9].y = w->pos.y;
            w->trail2[9].z = w->pos.z;
        }
        if (WN_S32(0x238) == 0 && WN_S32(0x23c) == 0) {
            WN_S32(0x23c) = (s32)(lbl_8053DF54 * wnwnRandom()) + 10;
            WN_F32(0x3c) = WN_F32(0x40) = WN_F32(0x44) = lbl_8053DF44;
            WN_F32(0x288) = WN_F32(0x28c) = WN_F32(0x290) = lbl_8053DF44;
        }
        if (WN_S32(0x23c) == 1) {
            WN_S32(0x238) = (s32)(lbl_8053DF5C * wnwnRandom()) + 30;
            WN_U16(0x272) += (s32)(lbl_8053DF88 * wnwnRandom());
            fn_801F0E34(this_, 0x400b0, 0);
        }
        if (WN_F32(0x14) > lbl_8053DF44) {
            WN_F32(0x44) -= lbl_8053DF40;
        }
        if (WN_F32(0x14) <= 0.0f) {
            WN_F32(0x14) = 0.0f;
            if (WN_S32(0x23c) == 0) {
                WN_F32(0x44) = lbl_8053DF8C;
            }
        }
        if (WN_S32(0x23c) == 0) {
            WN_F32(0x288) = JMath::sincosTable_.sinShort((s16)WN_U16(0x272));
            WN_F32(0x28c) = JMath::sincosTable_.cosShort((s16)WN_U16(0x272));
            WN_S32(0x98) = ClassifyBamAngleToQuadrant(WN_U16(0x272));
        }
        if (WN_S32(0x240) == 0 && WN_S32(0x23c) != 0) {
            for (int i = 0; i < 4; i++) {
                if (fn_8023F264(i) && wnwnPlayerInRoom(i, WN_S32(4))) {
                    diff.sub(*fn_8023E724(i), WN_VEC(0xc));
                    if (diff.squared() < lbl_8053DF90) {
                        fn_801EEC98(this_, WN_S32(0x198), (u16*)(this_ + 0x272), 0, 0, 0, i, 2);
                        WN_S32(0x230) = 2;
                        break;
                    }
                }
            }
        }
        break;
    }
    case 2:
        WN_F32(0x288) = lbl_8053DF94 * JMath::sincosTable_.sinShort((s16)WN_U16(0x272));
        WN_F32(0x28c) = lbl_8053DF94 * JMath::sincosTable_.cosShort((s16)WN_U16(0x272));
        WN_S32(0x98) = ClassifyBamAngleToQuadrant(WN_U16(0x272));
        fn_801F0E34(this_, 0x400b0, 0);
        WN_F32(0x26c) = lbl_8053DF98;
        WN_S32(0x264) = WN_S32(0x98) << 1;
        if (WN_S32(0x98) != 3) {
            WN_S32(0x264)++;
        }
        WN_F32(0x44) = lbl_8053DF9C;
        WN_S32(0x230) = 3;
        break;
    case 3: {
        if (WN_F32(0x14) > lbl_8053DF44) {
            WN_F32(0x44) -= lbl_8053DF40;
        }
        if (WN_F32(0x14) <= 0.0f) {
            WN_F32(0x14) = 0.0f;
            WN_F32(0x44) = 0.0f;
        }
        WnwnVec2 d(WN_F32(0xc) - WN_F32(0x384), WN_F32(0x10) - WN_F32(0x388));
        if (wnwnSqrt(d.x * d.x + d.y * d.y) < lbl_8053DFA0) {
            break;
        }
        WN_F32(0x288) = WN_F32(0x28c) = WN_F32(0x290) = lbl_8053DF44;
        WN_F32(0x3c) = WN_F32(0x40) = WN_F32(0x44) = lbl_8053DF44;
        WN_S32(0x238) = 30;
        WN_S32(0x230) = 4;
    }
    case 4:
        if (WN_F32(0x14) > lbl_8053DF44) {
            WN_F32(0x44) -= lbl_8053DF40;
        }
        if (WN_F32(0x14) <= 0.0f) {
            WN_F32(0x14) = 0.0f;
            WN_F32(0x44) = 0.0f;
        }
        if (WN_S32(0x238) != 0) {
            break;
        }
        fn_801F0E34(this_, 0x400b0, 0);
        WN_F32(0x26c) = lbl_8053DF60;
        WN_S32(0x230) = 5;
    case 5: {
        f32 dx = WN_F32(0xc) - WN_F32(0x384);
        f32 dy = WN_F32(0x10) - WN_F32(0x388);
        f32 rad = JMAAtan2Radian(-dx, -dy);
        rad *= 10430.378f;
        *(s16*)(this_ + 0x272) = (s16)rad;
        WN_F32(0x288) = JMath::sincosTable_.sinShort((s16)WN_U16(0x272));
        WN_F32(0x28c) = JMath::sincosTable_.cosShort((s16)WN_U16(0x272));
        WN_S32(0x98) = ClassifyBamAngleToQuadrant(WN_U16(0x272));
        if (WN_F32(0x14) > lbl_8053DF44) {
            WN_F32(0x44) -= lbl_8053DF40;
        }
        if (WN_F32(0x14) <= 0.0f) {
            WN_F32(0x14) = 0.0f;
            WN_F32(0x44) = lbl_8053DF8C;
        }
        if (wnwnSqrt(dx * dx + dy * dy) < lbl_8053DFA4) {
            WN_S32(0x240) = (s32)(lbl_8053DFA8 * wnwnRandom()) + 20;
            WN_S32(0x230) = 0;
        }
        break;
    }
    case 6: {
        f32 dx = WN_F32(0xc) - WN_F32(0x384);
        f32 dy = WN_F32(0x10) - WN_F32(0x388);
        f32 rad = JMAAtan2Radian(-dx, -dy);
        rad *= 10430.378f;
        *(s16*)(this_ + 0x272) = (s16)rad;
        WN_S32(0x98) = ClassifyBamAngleToQuadrant(WN_U16(0x272));
        WN_F32(0x288) = lbl_8053DFAC * JMath::sincosTable_.sinShort((s16)WN_U16(0x272));
        WN_F32(0x28c) = lbl_8053DFAC * JMath::sincosTable_.cosShort((s16)WN_U16(0x272));
        if (wnwnSqrt(dx * dx + dy * dy) < lbl_8053DFB0) {
            WN_F32(0x288) = WN_F32(0x28c) = WN_F32(0x290) = lbl_8053DF44;
            WN_S32(0x230) = 7;
        }
        break;
    }
    case 7:
        if (WN_S32(0x248) == 0 && fn_80138A30(lbl_8053AAF8) > 1) {
            for (int i = 0; i < 4; i++) {
                if (i != WN_S32(0x260) && fn_8023F264(i) && !fn_8022F478(i) &&
                    wnwnPlayerInRoom(i, WN_S32(4))) {
                    diff.sub(*fn_8023E724(i), WN_VEC(0xc));
                    if (diff.squared() < lbl_8053DFB4) {
                        WN_S32(0x254) = i;
                        WN_S32(0x238) = 0;
                        WN_S32(0x25c) = 0;
                        WN_S32(0x23c) = 0;
                        WN_S32(0x258) = 0;
                        WN_S32(0x240) = (s32)(lbl_8053DF58 * wnwnRandom()) + 50;
                        WN_S32(0x230) = 8;
                        return;
                    }
                }
            }
        }
        if (WN_S32(0x240) == 0 && WN_S32(0x25c) == 0) {
            WN_S32(0x254) = fn_801F7664(fn_801F856C(), this_ + 0xc, 0);
            s32 id = WN_S32(0x254);
            if (WN_S32(0x254) >= 0) {
                char* a = fn_801F666C(fn_801F856C(), id);
                if (WN_S32(4) == *(s32*)(a + 4)) {
                    WN_S32(0x258) = 1;
                    WN_S32(0x25c) = 0;
                    WN_S32(0x238) = 0;
                    WN_S32(0x23c) = 0;
                    WN_S32(0x240) = (s32)(lbl_8053DF58 * wnwnRandom()) + 50;
                    WN_S32(0x230) = 8;
                    return;
                }
            }
            s32 count = wnwnActorCount();
            int i = 0;
            s32 found = 0;
            for (; i < count; i++) {
                char* a = ((WnwnActorList*)fn_801F856C())->actors[i];
                if (a != 0 && *(s32*)(a + 4) == WN_S32(4) && (u8)a[0x1a8] == 1) {
                    found = 1;
                    break;
                }
            }
            if (!found) {
                WN_U16(0x272) = fn_801F6874(WN_S32(0x98));
                WN_F32(0x288) = lbl_8053DFAC * JMath::sincosTable_.sinShort((s16)WN_U16(0x272));
                WN_F32(0x28c) = lbl_8053DFAC * JMath::sincosTable_.cosShort((s16)WN_U16(0x272));
                WN_S32(0x258) = 0;
                WN_S32(0x230) = 9;
                return;
            }
        }
        WN_S32(0x25c)++;
        WN_S32(0x25c) &= 0x1f;
        fn_801EEC98(this_, WN_S32(0x198), (u16*)(this_ + 0x272), &dir, &dist, 0, WN_S32(0x260), 2);
        if (dist > lbl_8053DF80) {
            WN_F32(0x288) = JMath::sincosTable_.sinShort((s16)WN_U16(0x272));
            WN_F32(0x28c) = JMath::sincosTable_.cosShort((s16)WN_U16(0x272));
        } else if (WN_S32(0x238) == 0 && WN_S32(0x23c) == 0) {
            fn_801F0E34(this_, 0x400b0, 0);
            WN_S32(0x23c) = (s32)(lbl_8053DF54 * wnwnRandom()) + 10;
            WN_F32(0x288) = WN_F32(0x28c) = WN_F32(0x290) = lbl_8053DF44;
            WN_F32(0x3c) = WN_F32(0x40) = WN_F32(0x44) = lbl_8053DF44;
        }
        if (WN_S32(0x23c) == 1) {
            WN_U16(0x272) += (s32)(lbl_8053DFB8 - lbl_8053DF88 * wnwnRandom());
            WN_F32(0x288) = JMath::sincosTable_.sinShort((s16)WN_U16(0x272));
            WN_F32(0x28c) = JMath::sincosTable_.cosShort((s16)WN_U16(0x272));
            WN_S32(0x238) = (s32)(lbl_8053DF58 * wnwnRandom()) + 50;
        }
        if (dir != -1) {
            WN_S32(0x98) = dir;
        }
        break;
    case 8:
        if (WN_S32(0x238) == 0) {
            dir = -1;
            if (WN_S32(0x258) == 0) {
                fn_801EEC98(this_, WN_S32(0x198), (u16*)(this_ + 0x272), &dir, &dist, 0, WN_S32(0x254), 2);
            } else {
                char* a = fn_801F666C(fn_801F856C(), WN_S32(0x254));
                if (a != 0 && *(s32*)(a + 0x108) > 0) {
                    f32 dx = WN_F32(0xc) - *(f32*)(a + 0xc);
                    f32 dy = WN_F32(0x10) - *(f32*)(a + 0x10);
                    f32 rad = JMAAtan2Radian(-dx, -dy);
                    rad *= 10430.378f;
                    *(s16*)(this_ + 0x272) = (s16)rad;
                    dir = ClassifyBamAngleToQuadrant(WN_U16(0x272));
                }
            }
            if (dir >= 0) {
                WN_F32(0x288) = lbl_8053DF8C * JMath::sincosTable_.sinShort((s16)WN_U16(0x272));
                WN_F32(0x28c) = lbl_8053DF8C * JMath::sincosTable_.cosShort((s16)WN_U16(0x272));
                WN_S32(0x98) = dir;
            } else if (WN_S32(0x258) == 0) {
                for (int i = 0; i < 4; i++) {
                    if (i != WN_S32(0x260) && fn_8023F264(i) && wnwnPlayerInRoom(i, WN_S32(4))) {
                        WN_S32(0x238) = 0;
                        WN_S32(0x254) = i;
                    }
                }
            } else {
                WN_S32(0x240) = 0;
                WN_S32(0x25c) = 1;
            }
        }
        if (WN_S32(0x240) != 0) {
            break;
        }
        WN_S32(0x238) = 0;
        WN_S32(0x23c) = 0;
        WN_S32(0x240) = (s32)(lbl_8053DF58 * wnwnRandom()) + 50;
        WN_S32(0x248) = 100;
        WN_S32(0x230) = 7;
        break;
    case 9:
        bx0 += p.x;
        bx1 += p.x;
        by0 += p.y;
        by1 += p.y;
        c9.x = lbl_8053DF4C * (bx0 - bx1) + bx1;
        c9.y = lbl_8053DF4C * (by0 - by1) + by1;
        if (((u16)fn_802265FC(&c9, WN_S32(4)) == 0xc || fn_801F6758(&w->pos, lbl_8053DFBC, WN_S32(4))) &&
            WN_S32(0x258) == 0) {
            WN_S32(0x258) = 1;
            WN_S32(0x238) = 100;
            fn_801F0E34(this_, 0x400b0, 0);
            WN_F32(0x288) = WN_F32(0x28c) = WN_F32(0x290) = lbl_8053DF44;
            WN_F32(0x3c) = WN_F32(0x40) = WN_F32(0x44) = lbl_8053DF44;
        }
        if (WN_S32(0x258) != 0) {
            if (WN_F32(0x14) > lbl_8053DF44) {
                WN_F32(0x44) -= lbl_8053DF40;
            }
            if (WN_F32(0x14) <= 0.0f) {
                WN_F32(0x14) = 0.0f;
            }
            fn_801EEC98(this_, WN_S32(0x198), 0, &dir, 0, 0, WN_S32(0x260), 2);
            if (dir >= 0) {
                WN_S32(0x98) = dir;
            }
            if (WN_S32(0x238) == 0) {
                WN_S32(0x258) = 2;
                WN_F32(0x288) = lbl_8053DFAC * JMath::sincosTable_.sinShort((s16)WN_U16(0x272));
                WN_F32(0x28c) = lbl_8053DFAC * JMath::sincosTable_.cosShort((s16)WN_U16(0x272));
                if (dir >= 0) {
                    WN_S32(0x98) = dir ^ 1;
                }
            }
        }
        if (WN_S32(0x258) == 2 && fn_801F6758(&w->pos, lbl_8053DFB0, WN_S32(4))) {
            this_[0x11c] = 0;
        }
        break;
    }

    if ((WN_S32(0x230) == 1 || WN_S32(0x230) == 5 || WN_S32(0x230) == 6 || WN_S32(0x230) == 7 ||
         WN_S32(0x230) == 8 || WN_S32(0x230) == 9) &&
        WN_S32(0x23c) == 0 && WN_S32(0x234) == 0) {
        if (WN_S32(0x98) == 3) {
            WN_S32(0x24c) = 0;
        }
        WN_S32(0x264) = (WN_S32(0x98) << 1) + WN_S32(0x24c);
        WN_S32(0x24c)++;
        WN_S32(0x24c) &= 1;
        WN_S32(0x234) = 6;
    }

    if (WN_S32(0x230) == 6 || WN_S32(0x230) == 7 || WN_S32(0x230) == 8 || WN_S32(0x230) == 9) {
        int i;
        fn_801F2B20(this_, 0);
        if (WN_F32(0x14) > lbl_8053DF44) {
            WN_F32(0x44) -= lbl_8053DF40;
        }
        if (WN_F32(0x14) <= lbl_8053DF44) {
            WN_F32(0x14) = lbl_8053DF44;
            if ((WN_F32(0x3c) != lbl_8053DF44 || WN_F32(0x40) != lbl_8053DF44) && WN_S32(0x23c) == 0) {
                if (WN_S32(0x230) == 7) {
                    WN_F32(0x44) = lbl_8053DF8C;
                } else {
                    WN_F32(0x44) = lbl_8053DFC0;
                    fn_801F0E34(this_, 0x400b0, 0);
                }
            }
        }
        if (WN_S32(0x244) == 0) {
            if (!(WN_S32(0x230) == 7 && WN_F32(0x3c) == lbl_8053DF44 && WN_F32(0x40) == lbl_8053DF44)) {
                w->trail2[9].x = w->pos.x;
                w->trail2[9].y = w->pos.y;
            }
        }
        w->trail2[9].z = w->pos.z;
        for (i = 1; i < 9; i++) {
            if (WN_S32(0x244) == 0) {
                if (!(WN_S32(0x230) == 7 && WN_F32(0x3c) == lbl_8053DF44 && WN_F32(0x40) == lbl_8053DF44)) {
                    w->trail2[i].x = w->trail2[i + 1].x;
                    w->trail2[i].y = w->trail2[i + 1].y;
                }
            }
            w->trail2[i].z = w->trail2[i + 1].z;
        }
        if (WN_S32(0x244) == 0) {
            WN_S32(0x244) = 8;
            if (WN_S32(0x230) == 8 || WN_S32(0x230) == 9) {
                WN_S32(0x244) = 2;
            }
        }
        for (i = 1; i < 9; i++) {
            fn_801F71A4(&w->trail[i].x, w->trail2[i].x, lbl_8053DF4C, lbl_8053DFC0);
            fn_801F71A4(&w->trail[i].y, w->trail2[i].y, lbl_8053DF4C, lbl_8053DFC0);
            w->trail[i].z = w->trail2[i].z * (lbl_8053DFC4 * (f32)i);
        }
    }

    if (WN_S32(0x230) == 3 || WN_S32(0x230) == 4 || WN_S32(0x230) == 5) {
        w->trail[9].x = w->pos.x;
        w->trail[9].y = w->pos.y;
        w->trail[9].z = w->pos.z;
        w->trail2[9].x = w->pos.x;
        w->trail2[9].y = w->pos.y;
        w->trail2[9].z = w->pos.z;
    }

    if (WN_S32(0x260) < 0) {
        int j;
        int k;
        w->trail2[0].x = w->trail2[1].x;
        w->trail2[0].y = w->trail2[1].y;
        w->trail2[0].z = w->trail2[1].z;
        for (k = 1; k < 9; k++) {
            w->trail2[k].x = w->trail2[k + 1].x;
            w->trail2[k].y = w->trail2[k + 1].y;
            w->trail2[k].z = w->trail2[k + 1].z;
        }
        for (j = 1; j < 9; j++) {
            f32 dx = w->trail[j - 1].x - w->trail2[j + 1].x;
            f32 dy = w->trail[j - 1].y - w->trail2[j + 1].y;
            f32 rad = JMAAtan2Radian(-dx, -dy);
            s16 ang;
            rad *= 10430.378f;
            ang = (s16)rad;
            if ((f32)__fabs(w->trail[j].x - (WN_F32(0x26c) * JMath::sincosTable_.sinShort(ang) + w->trail[j - 1].x)) >=
                lbl_8053DF94) {
                fn_801F71A4(&w->trail[j].x, WN_F32(0x26c) * JMath::sincosTable_.sinShort(ang) + w->trail[j - 1].x,
                            lbl_8053DF4C, lbl_8053DF54);
            }
            if ((f32)__fabs(w->trail[j].y - (WN_F32(0x26c) * JMath::sincosTable_.cosShort(ang) + w->trail[j - 1].y)) >=
                lbl_8053DF94) {
                fn_801F71A4(&w->trail[j].y, WN_F32(0x26c) * JMath::sincosTable_.cosShort(ang) + w->trail[j - 1].y,
                            lbl_8053DF4C, lbl_8053DF54);
            }
            w->trail[j].z = w->trail2[j + 1].z * (lbl_8053DFC4 * (f32)j);
        }
    }

    if (WN_S32(0x234) > 0) {
        WN_S32(0x234)--;
    }
    if (WN_S32(0x238) > 0) {
        WN_S32(0x238)--;
    }
    if (WN_S32(0x23c) > 0) {
        WN_S32(0x23c)--;
    }
    if (WN_S32(0x240) > 0) {
        WN_S32(0x240)--;
    }
    if (WN_S32(0x244) > 0) {
        WN_S32(0x244)--;
    }
    if (WN_S32(0x248) > 0) {
        WN_S32(0x248)--;
    }
}

#include "JSystem/JAudio/JASFakeMatchFSA.h"
