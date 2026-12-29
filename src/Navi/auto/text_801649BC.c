#include "dolphin/os/OSFastCast.h"
typedef void (*VirtualMethod0)(void*, s16);
typedef void (*DispatchFn)(void*, void*, int, void*, void*);

// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x801649bc-0x801655bc (8 functions). split_file divides it into the game's real files.

extern "C" void fn_8015AB1C(void* ptr);
extern "C" void fn_80166C08(void*, int);
extern "C" void fn_80164484(void* buf);
extern "C" s32 fn_801C806C(void* param_1, void* param_2, u32 param_3, u32 param_4, s32 param_5);
extern "C" s32 fn_801CBA20(void);
extern "C" void DCInvalidateRange(void* addr, u32 nBytes);
extern u8 lbl_802FE390;
extern u32 lbl_802FF600;
extern u32 lbl_802FF604;
extern u32 lbl_802FF614;
extern u32 lbl_802FF618;
extern u32 lbl_802FF61C;
extern u32 lbl_802FF620;
extern "C" u8 fn_80164728(void* buf, s32 p);
extern "C" void fn_801645A8(void* buf, s32 p);
extern "C" s32 fn_80164ACC(void* buf, s32 p1, s32 p2, s32 p3, s32 p4, s32 p5, s32 p6, s32 p7, s32 p8);
typedef void (*VirtualMethod0)(void*, s16);
extern "C" void* fn_801649BC(void* param_1, s16 param_2) {
    if (param_1) {
        fn_80166C08(param_1, 0);
        if (param_2 > 0) {
            fn_8015AB1C(param_1);
        }
    }
    return param_1;
}

extern "C" s32 fn_80164A10(s32 p0, s32 p1, s32 p2, s32 p3, s32 p4, s32 p5, s32 p6, s32 p7, s32 p8) {
    u8 buf[288];
    fn_80164484(buf);
    if (fn_80164728(buf, p0) == 0) {
        fn_801645A8(buf, -1);
        return 0;
    } else {
        s32 result = fn_80164ACC(buf, p1, p2, p3, p4, p5, p6, p7, p8);
        fn_801645A8(buf, -1);
        return result;
    }
}

extern u32 lbl_802FF624, lbl_802FF62C, lbl_802FF628, lbl_802FF610, lbl_802FF60C, lbl_802FF608;
extern u32* lbl_802FF634;
extern "C" u8* fn_801654A8(u8*);
extern "C" int fn_8016511C(u32 address, void* output) {
    u8* src = (u8*)address;
    u8* end;
    int flags = 0;
    u32 written = 0;
    u8* dst = (u8*)output;
    int bits = 0;
    if (src[0] != 'Y' || src[1] != 'a' || src[2] != 'z' || src[3] != '0')
        return -1;
    end = dst + (*(u32*)(src + 4) - lbl_802FF624);
    if (end > dst + lbl_802FF62C)
        end = dst + lbl_802FF62C;
    src += 16;
    do {
        if (!bits) {
            if ((u32)src > lbl_802FF61C && lbl_802FF618) {
                src = (u8*)fn_801654A8(src);
                if (!src) return -1;
            }
            flags = *src++;
            bits = 8;
        }
        if (flags & 0x80) {
            if (lbl_802FF624) {
                if (lbl_802FF628 >= lbl_802FF624) {
                    *dst++ = *src;
                    written++;
                    if (dst == end) break;
                }
                *(u8*)lbl_802FF610++ = *src;
                if (lbl_802FF610 == lbl_802FF60C)
                    lbl_802FF610 = lbl_802FF608;
                src++;
            } else {
                *dst++ = *src++;
                written++;
                if (dst == end) break;
            }
            lbl_802FF628++;
        } else {
            int distance = ((src[0] & 15) << 8) | src[1];
            int length = src[0] >> 4;
            src += 2;
            u8* ref;
            if (lbl_802FF624) {
                ref = (u8*)lbl_802FF610 - distance - 1;
                if ((u32)ref < lbl_802FF608)
                    ref += lbl_802FF60C - lbl_802FF608;
            } else {
                ref = dst - distance - 1;
            }
            if (length == 0) length = *src++ + 18;
            else length += 2;
            if (lbl_802FF624) {
                do {
                    if (lbl_802FF628 >= lbl_802FF624) {
                        *dst++ = *ref;
                        written++;
                        if (dst == end) break;
                    }
                    *(u8*)lbl_802FF610++ = *ref;
                    if (lbl_802FF610 == lbl_802FF60C)
                        lbl_802FF610 = lbl_802FF608;
                    if ((u32)++ref == lbl_802FF60C)
                        ref = (u8*)lbl_802FF608;
                    lbl_802FF628++;
                } while (--length);
            } else {
                do {
                    *dst++ = *ref;
                    written++;
                    if (dst == end) break;
                    ref++;
                    lbl_802FF628++;
                } while (--length);
            }
        }
        flags <<= 1;
        bits--;
    } while (dst < end);
    *lbl_802FF634 = written;
    return 0;
}

extern "C" void* fn_801653D4(void) {
    u32 n;
    u32 len;
    void* base;
    s32 result;

    base = (void*)lbl_802FF600;
    n = lbl_802FF604 - (u32)base;
    lbl_802FF61C = lbl_802FF604 - 0x19;
    if (lbl_802FF618 < n) {
        n = lbl_802FF618;
    }
    len = n;
    do {
        result = fn_801C806C((void*)(lbl_802FF620 + 0x5c), base, len, lbl_802FF614, 2);
        if (result >= 0) {
            break;
        }
        if (result == -3 || !lbl_802FE390) {
            return NULL;
        }
        fn_801CBA20();
    } while (TRUE);
    DCInvalidateRange(base, n);
    lbl_802FF614 += n;
    lbl_802FF618 -= n;
    return base;
}

extern u8 lbl_802FE390;
extern "C" u8 fn_801655B4(void) {
    return lbl_802FE390;
}

