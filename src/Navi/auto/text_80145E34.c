#include "dolphin/types.h"
// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x80145e34-0x8014614c (1 functions). split_file divides it into the game's real files.

extern "C" void fn_80141B20(s32);
extern "C" void fn_80141CD4(s32);
extern "C" void fn_8014208C(s32, int, int);
extern "C" void fn_80145D34(u8*, void (*)(void*));
extern "C" void fn_8014CD3C(u32);
extern "C" s16 fn_80156D60(u8,u8,u8,u8);
extern "C" u8 fn_80157664();
extern "C" void fn_80158210();
extern "C" s16 inpGetAuxA(u8,u8,u8,u8);
extern "C" void fn_80144B20(void*);
extern "C" void fn_801452D4(void*);
extern "C" void fn_80145984(void*);
extern u8 lbl_802D46C0[];
extern u8 lbl_802FF3B1;
extern u8 lbl_802FF3B4[8];
extern u8 lbl_802FF3BC[8];
extern u8 lbl_802FF3C4[8];
extern u8 lbl_802FF3CC[8];
extern u32 lbl_802FF3D4;
extern u32 lbl_802FF3D8;
extern u64 lbl_802FF3F0;
extern f32 lbl_80301918;
#pragma opt_propagation off
#pragma fp_contract off
extern "C" void fn_80145E34(u32 delta) {
    u8* base = lbl_802D46C0;
    if (*(u32*)(base + 0x3c4)) {
        fn_8014CD3C(delta);
        u8* queue = base + lbl_802FF3B1 * 12 + 0x240;
        fn_80145D34(queue, fn_80144B20);
        fn_80145D34(queue + 4, fn_80145984);
        fn_80145D34(queue + 8, fn_801452D4);
        lbl_802FF3B1 = (lbl_802FF3B1 + 1) & 31;
        if (!fn_80157664()) {
            if (lbl_802FF3D8 | lbl_802FF3D4) {
                f32* p = (f32*)(base + 0x5d4);
                u32 mask = 1;
                for (u32 i = 0; i < 32; i++, mask <<= 1, p += 12) {
                    if (lbl_802FF3D8 & mask) {
                        p[0] = p[1] - p[3] * (p[1] - p[2]);
                        p[3] -= p[4];
                        if (p[3] <= 0.0f) {
                            p[0] = p[1];
                            switch (((u8*)p)[0x2c]) {
                            case 1: fn_80141CD4(((s32*)p)[10]); break;
                            case 2: fn_80141B20(((s32*)p)[10]); break;
                            case 3: fn_8014208C(((s32*)p)[10], 0, 0); break;
                            }
                            lbl_802FF3D8 &= ~mask;
                            if (!lbl_802FF3D8 && !lbl_802FF3D4) break;
                        }
                    }
                    if (lbl_802FF3D4 & mask) {
                        p[5] = p[6] - p[8] * (p[6] - p[7]);
                        p[8] -= p[9];
                        if (p[8] <= 0.0f) {
                            p[5] = p[6];
                            lbl_802FF3D4 &= ~mask;
                            if (!lbl_802FF3D4 && !lbl_802FF3D8) break;
                        }
                    }
                }
            }
            u8* a = lbl_802FF3CC;
            u8* b = lbl_802FF3C4;
            u8* c = lbl_802FF3BC;
            u8* d = lbl_802FF3B4;
            u8* ctx = base + 0xc14;
            void (**first)(int, s16*, void*) = (void (**)(int, s16*, void*))(ctx + 0x20);
            void (**second)(int, s16*, void*) = (void (**)(int, s16*, void*))(ctx + 0x60);
            for (u8 i = 0; i < 8; i++, a++, b++, ctx += 4, first++, c++, d++, second++) {
                if (*a != 0xff) {
                    s16 aux[6];
                    s16* out = aux;
                    for (u8 k = 0; k < 4; k++) {
                        *out++ = inpGetAuxA(i, k, *a, *b);
                    }
                    (*first)(1, aux, *(void**)ctx);
                }
                if (*c != 0xff) {
                    s16 aux[6];
                    s16* out = aux;
                    for (u8 k = 0; k < 4; k++) {
                        *out++ = fn_80156D60(i, k, *c, *d);
                    }
                    (*second)(1, aux, *(void**)(ctx + 0x40));
                }
            }
        }
        fn_80158210();
        lbl_802FF3F0 += delta;
    }
}
#pragma fp_contract reset
#pragma opt_propagation reset
