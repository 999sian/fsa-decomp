// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x80115d98-0x801162dc (5 functions). split_file divides it into the game's real files.

#include "types.h"

// Seeds of the random number generator.
s32 lbl_802FF228;
s32 lbl_802FF22C;
s32 lbl_802FF230;

extern const f32 lbl_802FF238;
extern const u16 lbl_8028F6B8[];

// Arc tangent of y / x, for 0 <= y <= x.
static inline u16 getAtanTable(f32 y, f32 x)
{
    return lbl_8028F6B8[(int)(1024.0f * (y / x))];
}

extern "C" f64 fn_801E9FA0(f64 a, f64 b);
extern "C" s16 fn_80115D98(f64 a)
{
    f32 f;
    s32 v;

    f = (f32)fn_801E9FA0(a, 6.283185958862305);
    v = (s32)(10430.4f * f);
    if (v < -0x8000) {
        v += 0x10000;
    } else if (v > 0x7fff) {
        v -= 0x10000;
    }
    return (s16)v;
}

extern "C" s16 fn_80115DF4(f32 y, f32 x)
{
    int angle;

    if ((f32)__fabs(y) < lbl_802FF238) {
        if (x >= 0.0f) {
            angle = 0;
        } else {
            angle = 0x8000;
        }
    } else if ((f32)__fabs(x) < lbl_802FF238) {
        if (y >= 0.0f) {
            angle = 0x4000;
        } else {
            angle = 0xc000;
        }
    } else if (y >= 0.0f) {
        if (x >= 0.0f) {
            if (x >= y) {
                angle = getAtanTable(y, x);
            } else {
                angle = 0x4000 - getAtanTable(x, y);
            }
        } else {
            if (-x < y) {
                angle = getAtanTable(-x, y) + 0x4000;
            } else {
                angle = 0x8000 - getAtanTable(y, -x);
            }
        }
    } else {
        if (x < 0.0f) {
            if (x <= y) {
                angle = getAtanTable(y, x) + 0x8000;
            } else {
                angle = 0xc000 - getAtanTable(x, y);
            }
        } else {
            if (x < -y) {
                angle = getAtanTable(x, -y) + 0xc000;
            } else {
                angle = -getAtanTable(-y, x);
            }
        }
    }
    return angle;
}

extern "C" void fn_80116054(u32 param_1, u32 param_2, u32 param_3)
{
    lbl_802FF228 = param_1;
    lbl_802FF22C = param_2;
    lbl_802FF230 = param_3;
}

// Wichmann-Hill random number in [0, 1).
static inline f32 getRandom()
{
    lbl_802FF228 = (lbl_802FF228 * 171) % 30269;
    lbl_802FF22C = (lbl_802FF22C * 172) % 30307;
    lbl_802FF230 = (lbl_802FF230 * 170) % 30323;
    f32 random = fn_801E9FA0(lbl_802FF228 / 30269.0f + lbl_802FF22C / 30307.0f + lbl_802FF230 / 30323.0f, 1.0);
    return (f32)__fabs(random);
}

extern "C" f32 fn_80116064(f32 max)
{
    return max * getRandom();
}

extern "C" f32 fn_80116198(f32 max)
{
    lbl_802FF228 = (lbl_802FF228 * 171) % 30269;
    lbl_802FF22C = (lbl_802FF22C * 172) % 30307;
    lbl_802FF230 = (lbl_802FF230 * 170) % 30323;
    f32 random = fn_801E9FA0(lbl_802FF228 / 30269.0f + lbl_802FF22C / 30307.0f + lbl_802FF230 / 30323.0f, 1.0);
    return 2.0f * (max * ((f32)__fabs(random) - 0.5f));
}

