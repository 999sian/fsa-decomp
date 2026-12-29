#include "types.h"

extern f32 lbl_80301470;  // SDA label
extern f32 lbl_80301498;  // SDA label

// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x801162f4-0x8011695c (12 functions). split_file divides it into the game's real files.

extern "C" void memset(void);
extern "C" void fn_801162F4(void) {
    memset();
}

extern "C" f32 fn_80116314(f32* p, f32 target, f32 rate, f32 maxStep, f32 minStep) {
    f32 cur = *p;
    if (cur != target) {
        f32 negMin;
        f32 d = rate * (target - cur);
        if (d >= minStep || d <= (negMin = -minStep)) {
            if (d > maxStep) {
                d = maxStep;
            }
            if (d < -maxStep) {
                d = -maxStep;
            }
            *p += d;
        } else if (d > lbl_80301470) {
            if (d < minStep) {
                *p = cur + minStep;
                if (*p > target) {
                    *p = target;
                }
            }
        } else if (d > negMin) {
            *p = cur + negMin;
            if (*p < target) {
                *p = target;
            }
        }
    }
    f64 diff = __fabs(target - *p);
    return diff;
}

extern "C" u8 fn_80115B18(f32*, f32*);
extern "C" void fn_801158C0(f32*, f32*, f32*);
extern "C" f32 fn_801C6970(f32*);
extern "C" void fn_801C6910(f32*, f32*, f32);
extern "C" void fn_801C68EC(f32*, f32*, f32*);
extern "C" f32 fn_801C6A28(f32*, f32*);
extern f64 lbl_80301478;
extern f64 lbl_80301480;
extern f64 lbl_80301488;
extern f32 lbl_802FEAB0[];
extern f32 lbl_80301490;
#pragma fp_contract off
static inline f32 calcStepSqrt(f32 x) {
    if (x > lbl_80301470) {
        f64 guess = __frsqrte(x);
        guess = lbl_80301478 * guess * (lbl_80301480 - x * (guess * guess));
        guess = lbl_80301478 * guess * (lbl_80301480 - x * (guess * guess));
        guess = lbl_80301478 * guess * (lbl_80301480 - x * (guess * guess));
        return (f32)(x * guess);
    } else if (x < lbl_80301488) {
        return lbl_802FEAB0[0];
    } else {
        f32 copy = x;
        int bits = *(int*)&copy;
        int kind;
        switch (bits & 0x7f800000) {
        case 0x7f800000: if (bits & 0x7fffff) kind = 1; else kind = 2; break;
        case 0: if (bits & 0x7fffff) kind = 5; else kind = 3; break;
        default: kind = 4; break;
        }
        if (kind == 1) return lbl_802FEAB0[0];
    }
    return x;
}
#pragma opt_propagation off
#pragma fp_contract off
extern "C" f32 fn_801163D4(f32* p, f32* target, f32 rate, f32 maxStep, f32 minStep) {
    if (fn_80115B18(p, target)) {
        f32 delta[3];
        f32 tmp[3];
        fn_801158C0(tmp, p, target);
        delta[0] = tmp[0];
        delta[1] = tmp[1];
        delta[2] = tmp[2];
        f32 len = calcStepSqrt(fn_801C6970(delta));
        if (len < minStep) {
            f32 x = target[0];
            f32 y = target[1];
            p[0] = x;
            f32 z = target[2];
            p[1] = y;
            p[2] = z;
        } else {
            f32 step = len * rate;
            fn_801C6910(delta, delta, rate);
            if (!((f32)__fabs(step) < lbl_80301490)) {
                if (step > maxStep) fn_801C6910(delta, delta, maxStep / step);
                else if (step < minStep) fn_801C6910(delta, delta, minStep / step);
                fn_801C68EC(p, delta, p);
            } else {
                f32 x = target[0];
            f32 y = target[1];
                p[0] = x;
                f32 z = target[2];
                p[1] = y;
                p[2] = z;
            }
        }
    }
    return calcStepSqrt(fn_801C6A28(p, target));
}
#pragma fp_contract reset
#pragma opt_propagation reset

extern "C" int fn_80116708(s16* p, s16 target, s16 rate, s16 maxStep, s16 minStep) {
    s16 cur = *p;
    if (cur != target) {
        s16 diff = (s16)(target - cur);
        rate = diff / rate;
        if (rate <= minStep && rate >= -minStep) {
            if (diff < 0) {
                *p = cur - minStep;
                if (-1 < (s16)(target - *p)) {
                    *p = target;
                }
            } else {
                *p = cur + minStep;
                if ((s16)(target - *p) < 1) {
                    *p = target;
                }
            }
        } else {
            if (rate > maxStep) {
                rate = maxStep;
            }
            if (rate < -maxStep) {
                rate = -maxStep;
            }
            *p += rate;
        }
    }
    return (s16)(target - *p);
}

extern "C" int fn_801167D0(s16* p, s16 target, s16 step) {
    if (step != 0) {
        if (*p > target) {
            step = -step;
        }
        *p += step;
        if (step * (*p - target) >= 0) {
            *p = target;
            return 1;
        }
    } else if (*p == target) {
        return 1;
    }
    return 0;
}

extern "C" void fn_801168AC(void) {
    extern void* lbl_802FDC98;
    extern u8 lbl_802C5D58[];
    lbl_802FDC98 = lbl_802C5D58;
}

extern "C" void fn_8011691C(unsigned short* param_1, unsigned short param_2);
extern "C" void* fn_801168BC(unsigned short* param_1, unsigned short param_2) {
    fn_8011691C(param_1, param_2);
    return param_1;
}

extern "C" void fn_80116924(unsigned short* param_1, unsigned short param_2);
extern "C" void* fn_801168EC(unsigned short* param_1, unsigned short param_2) {
    fn_80116924(param_1, param_2);
    return param_1;
}

extern "C" void fn_8011691C(unsigned short* param_1, unsigned short param_2) {
    *param_1 = param_2;
}
extern "C" u8 lbl_802C5D58[];
extern "C" void* lbl_802FDC98;
extern "C" f32 lbl_80301470;
