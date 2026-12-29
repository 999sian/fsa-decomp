#include "types.h"
// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x8004f844-0x800575d8 (67 functions). split_file divides it into the game's real files.

extern void* lbl_80222428[];
struct Unk802C04D0 { int id; int unk4; int value; };
extern "C" Unk802C04D0 lbl_802C04D0[];
extern "C" void fn_8015AB1C(void* ptr);
extern void* lbl_80249D24[];
extern "C" int fn_80021DDC(void* p);
extern void* lbl_80247684[];
extern "C" void fn_8004F77C(void);
extern "C" void fn_801E0D40(void* dst, void* fn, s32 size, s32 count);
extern char lbl_802BB0FC[];
extern int lbl_802FF0E4;
extern "C" char lbl_802BB0FC[];
extern "C" int lbl_802FF0E4;
extern "C" char lbl_802C050C[];
extern "C" float lbl_803001FC;
extern int lbl_802FF0EC;
extern int lbl_802FF0E8;
extern "C" char lbl_802C05A0[];
extern "C" char lbl_802B7CA0[];
extern "C" u32 lbl_802313F8[];
extern "C" u8 lbl_802FEE34;
extern "C" u32 lbl_802FF1D0;
extern "C" int fn_80030390(u8);
extern "C" u32 lbl_8023133C[];
extern "C" void fn_800279A8(void* p, u32 a, s32 b, s32 c, s32 d);
extern "C" void fn_8002F358(s32 a, s32 b);
extern "C" void fn_8002A3CC(void* p, void* q, s32 a, s32 b);
extern "C" void fn_80056B08(void* p);
extern "C" int fn_800572C0(int a, u32 mask);
extern "C" void fn_80058B64(s32 a);
extern "C" void fn_80058A28(s32 a);
extern "C" char lbl_80247690[];
extern "C" void fn_800300C0(int id, unsigned int flags, int val, int idx, float f);
extern "C" void fn_80089634(void* p, s32 n);
extern "C" void fn_801BEC7C(u32 param_1, u32 param_2);
extern "C" u32 lbl_802FF0D4;
extern "C" char lbl_802BB924[];
extern "C" u32 lbl_802FF0D8;
extern "C" s32 lbl_802FF0D0;
extern "C" u8 lbl_802C0490[];
extern "C" u32 lbl_802FEE20;
extern "C" s32 fn_8002584C(void* p);
extern "C" void fn_80052A38(void);
extern "C" u32 fn_80021D04(void);
extern "C" u32 fn_8002185C(void* p);
extern "C" u32 fn_800218C4(void* p);
extern "C" char lbl_80228748[];
extern "C" u32 lbl_80248A38[];
extern "C" s32 lbl_802FED8C;
extern "C" void fn_80055950(const char*, ...);
extern "C" char lbl_80249704[];
extern "C" u16 lbl_802BEBA8[4][8];
extern "C" u8 lbl_802FBE64[];
extern "C" void* fn_8004F844(void* param_1, s16 param_2) {
    if (param_1 != nullptr) {
        *(void**)param_1 = lbl_80247684;
        fn_801E0D40((char*)param_1 + 0x8, &fn_8004F77C, 0x90, 5);
        if (param_1 != nullptr) {
            *(void**)param_1 = lbl_80222428;
        }
        if (param_2 > 0) {
            fn_8015AB1C(param_1);
        }
    }
    return param_1;
}

extern "C" void fn_801BEC88(u32*, u32*);
extern "C" void fn_8004F8C8(void) {
    fn_801BEC88(&lbl_802FF0D4, &lbl_802FF0D8);
    if (!((u32)lbl_802FF0D4 & 0x80000000)) {
        lbl_802FF0D4 = 0x80700000;
        lbl_802FF0D8 = 0x80700020;
    }
    lbl_802FF0D0 = lbl_802FF0D8 - lbl_802FF0D4;
    for (s32 i = 0; i < lbl_802FF0D0; i++) {
        lbl_802C0490[i] = ((u8*)lbl_802FF0D4)[i];
    }
}

extern "C" void fn_8004F9D8(void) {
    u8* src;
    s32 i;
    fn_801BEC7C(lbl_802FF0D4, lbl_802FF0D8);
    for (i = 0, src = lbl_802C0490; i < lbl_802FF0D0; i++) {
        ((u8*)lbl_802FF0D4)[i] = *src++;
    }
}

extern "C" void fn_8004FA30(void) {}

extern "C" f32 lbl_803001F0;
extern "C" f32 lbl_803001F4;
#pragma opt_strength_reduction off
extern "C" void fn_8004FA34(u8* self) {
    *(void* volatile*)self = lbl_80222428;
    *(void* volatile*)self = lbl_80249D24;
    char* players = lbl_802BB0FC;
    self[0x6f] = 0;
    self[0x70] = 0;
    self[0x71] = 0;
    self[0x72] = 0;
    self[0x73] = 0;
    self[0x74] = 0;
    self[0x75] = 0;
    self[0x76] = 0;
    self[0x77] = 0;
    self[0x8a] = 0;
    self[0x8f] = 0;
    self[0x6e] = 4;
    *(u16*)(self + 0x44) = 0;
    *(u16*)(self + 0x4c) = 0;
    *(u16*)(self + 0x54) = 0;
    *(u16*)(self + 0x5c) = 0;
    self[0x78] = 0x1a;
    self[0x7c] = 2;
    self[0x80] = players[0x1e8];
    self[0x84] = players[0x1e9];
    *(u16*)(self + 0x46) = 0;
    *(u16*)(self + 0x4e) = 0;
    *(u16*)(self + 0x56) = 0;
    *(u16*)(self + 0x5e) = 0;
    self[0x79] = 0x1a;
    self[0x7d] = 2;
    self[0x81] = players[0x234];
    self[0x85] = players[0x235];
    *(u16*)(self + 0x48) = 0;
    *(u16*)(self + 0x50) = 0;
    *(u16*)(self + 0x58) = 0;
    *(u16*)(self + 0x60) = 0;
    self[0x7a] = 0x1a;
    self[0x7e] = 2;
    self[0x82] = players[0x280];
    self[0x86] = players[0x281];
    *(u16*)(self + 0x4a) = 0;
    *(u16*)(self + 0x52) = 0;
    *(u16*)(self + 0x5a) = 0;
    *(u16*)(self + 0x62) = 0;
    self[0x7b] = 0x1a;
    self[0x7f] = 2;
    self[0x83] = players[0x2cc];
    self[0x87] = players[0x2cd];
    self[0x88] = 0;
    *(u32*)(self + 0x4) = 0;
    *(u16*)(self + 0x64) = 0xBB8;
    *(u16*)(self + 0x66) = 0x1388;
    *(u16*)(self + 0x68) = 0;
    *(u16*)(self + 0x6a) = 0x1000;
    *(f32*)(self + 0x8) = 0.5f;
    *(f32*)(self + 0xc) = 0.5f;
    *(f32*)(self + 0x10) = 0.5f;
    *(f32*)(self + 0x1c) = 0.5f;
    *(f32*)(self + 0x20) = 0.5f;
    *(f32*)(self + 0x24) = 0.5f;
    *(f32*)(self + 0x28) = 0.5f;
    *(f32*)(self + 0x30) = 0.5f;
    *(f32*)(self + 0x34) = 0.5f;
    *(f32*)(self + 0x2c) = 1.0f;
    *(f32*)(self + 0x3c) = 1.0f;
    *(f32*)(self + 0x38) = 1.0f;
    *(f32*)(self + 0x14) = 1.0f;
    *(f32*)(self + 0x18) = 0.5f;
    *(f32*)(self + 0x40) = 0.5f;
    self[0x89] = 0;
    self[0x8b] = 0;
    self[0x8e] = 0;
    self[0x8c] = 0;
    self[0x90] = 0;
    *(u16*)(self + 0x6c) = 0x1E;
}

extern u16* lbl_8024850C[];
extern u16* lbl_802485FC[];
extern "C" void fn_8004FBBC(void) {
    char* dst = lbl_802BB0FC;
    *(int*)(lbl_802BB0FC + 0x428) = 4;
    int stage = ((u8*)lbl_802B7CA0)[0x1419];
    *(int*)(lbl_802BB0FC + 0x424) = *(int*)(lbl_802BB0FC + 0x420);
    *(int*)(lbl_802BB0FC + 0x428) |= 1 << *(int*)(lbl_802BB0FC + 0x420);
    int i;
    u16* src = lbl_8024850C[stage];
    for (i = 0; i < 16; i++, src += 4, dst += 8) {
        if (src[0] == 0xffff) break;
        s16 x = src[0] - 0xe00;
        s16 y = src[1] - 0x2c00;
        *(s16*)(dst + 0x34c) = x;
        *(s16*)(dst + 0x34e) = y;
    }
    *(int*)(lbl_802BB0FC + 0x3fc) = i;
    src = lbl_802485FC[stage];
    {
        s16 x = src[6] - 0xe00;
        s16 y = src[6+1] - 0x2c00;
        if (x < 0) x -= 0x8000;
        *(s16*)(lbl_802BB0FC + 0x3cc) = x;
        *(s16*)(lbl_802BB0FC + 0x3ce) = y;
    }
    {
        s16 x = src[4] - 0xe00;
        s16 y = src[4+1] - 0x2c00;
        if (x < 0) x -= 0x8000;
        *(s16*)(lbl_802BB0FC + 0x3d0) = x;
        *(s16*)(lbl_802BB0FC + 0x3d2) = y;
    }
    {
        s16 x = src[2] - 0xe00;
        s16 y = src[2+1] - 0x2c00;
        if (x < 0) x -= 0x8000;
        *(s16*)(lbl_802BB0FC + 0x3d4) = x;
        *(s16*)(lbl_802BB0FC + 0x3d6) = y;
    }
    {
        s16 x = src[0] - 0xe00;
        s16 y = src[1] - 0x2c00;
        if (x < 0) x -= 0x8000;
        *(s16*)(lbl_802BB0FC + 0x3d8) = x;
        *(s16*)(lbl_802BB0FC + 0x3da) = y;
    }
}

#pragma opt_strength_reduction reset
extern "C" void fn_8004FD8C(void* param_1) {
    if (fn_8002584C(lbl_802BB924) == 4) {
        fn_80089634(param_1, 4);
    }
}

extern "C" u8 lbl_802FF1D4[8];
extern "C" u32 lbl_8023132C[];
extern "C" void fn_800F03F4(void* p);
extern "C" void fn_8004FDD4(void* param_1) {
    u8* p = (u8*)param_1;
    *(u32*)(p + 0xf6c) = 0;
    *(u32*)(p + 0xf70) = 0x78;
    *(u32*)(p + 0xf74) = 0;
    *(u32*)(p + 0xf7c) = 0;
    *(u32*)(p + 0xf84) = 0x3c;
    *(u32*)(p + 0xf80) = 0;
    for (int i = 0; i < 4; i++) {
        if (*(u32*)(lbl_802B7CA0 + 0x3440) & (1 << i)) {
            if (lbl_802FF1D4[i * 2] != 0x47u) {
                *(u32*)(p + 0xf80) |= 1;
            } else {
                *(u32*)(p + 0xf80) |= 2;
            }
        }
    }
    fn_80058B64(0x121);
    fn_800279A8(p + 0x1cc, lbl_8023132C[*(u32*)(lbl_802BB0FC + 0x420)], 0, 0, 1);
    fn_800F03F4(lbl_802B7CA0);
}

extern "C" void fn_800505D4(void* param_1)
{
    u32 r = fn_80030390(*(u8*)(lbl_802B7CA0 + 0x1419));
    u32 v;
    lbl_802FEE34 = 1;
    v = *(u32*)((u8*)lbl_802313F8 + (r << 2));
    lbl_802FF1D0 = 1;
    *(u32*)(lbl_802BB0FC + 0xfc) = v;
    *(u32*)((u8*)param_1 + 0xf6c) = 0;
}

extern "C" BOOL fn_800573C0(void*, s32);
extern "C" int fn_80058A88(s32);
extern "C" int fn_80058B18(s32);
extern s32* lbl_802285FC[];
extern u32 lbl_802284B0[];
extern char lbl_802284C8[];
extern "C" void fn_8005063C(u8* p) {
    *(int*)(lbl_802BB0FC + 0x44) = 11;
    if (!p[0x1005] && fn_800573C0(p, 1)) {
        fn_8002F358(0xad, 0);
        p[0x1005] = 1;
    }
    s32* list;
    switch (*(int*)(p + 0xf6c)) {
    case 0: {
        list = lbl_802285FC[*(int*)(lbl_802B7CA0 + 0x343c)];
        for (; *list; list++) {
            fn_80058A28(*list);
        }
        *(int*)(p + 0xf6c) = 1;
        break;
    }
    case 1: {
        int ready = 1;
        list = lbl_802285FC[*(int*)(lbl_802B7CA0 + 0x343c)];
        for (; *list; list++) {
            if (!fn_80058A88(*list) && fn_80058B18(*list)) {
                ready = 0;
                break;
            }
        }
        if (ready) {
            fn_800279A8(p + 0x1cc, lbl_802284B0[*(int*)(lbl_802B7CA0 + 0x343c)], 0, 0, 1);
            *(int*)(p + 0xf70) = 30;
            *(int*)(p + 0xf6c) = 2;
        }
        break;
    }
    case 2:
        if (*(u32*)(p + 0xfec) & 0x08000000) {
            p[0x1005] = 1;
            *(int*)(p + 0xf6c) = 3;
        } else if (*(int*)(p + 0xf70)) {
            --*(int*)(p + 0xf70);
        } else if (p[0x1005]) {
            fn_800279A8(p + 0x1cc, (u32)lbl_802284C8, 0, 0, 1);
            if (!p[0x1005]) fn_8002F358(0xad, 0);
            *(int*)(p + 0xf6c) = 3;
        }
        /* fallthrough */
    case 3:
        if (*(u32*)(p + 0xfec) & 0x10000000) {
            p[0x1005] = 1;
            *(int*)(p + 0xf6c) = 4;
        }
        break;
    case 4: {
        list = lbl_802285FC[*(int*)(lbl_802B7CA0 + 0x343c)];
        s32 id;
        for (; (id = *list) != 0; list++) {
            if (id != 0x130) fn_80058B64(id);
        }
        *(u16*)(lbl_802B7CA0 + 0x412) |= 1 << *(int*)(lbl_802B7CA0 + 0x343c);
        fn_80089634(p, 6);
        break;
    }
    }
    fn_80056B08(p);
}

extern "C" void fn_800508D8(void* param_1)
{
    fn_800279A8((u8*)param_1 + 0x1cc, lbl_8023133C[*(u32*)(lbl_802BB0FC + 0x420)], 0, 0, 1);
    fn_8002F358(0x7a, 0);
    lbl_802FF1D0 = 0;
}

extern "C" void fn_80050938(void* param_1)
{
    u32 v;
    *(u32*)(lbl_802BB0FC + 0x44) = 0xb;
    v = *(u32*)((u8*)param_1 + 0xfec);
    if (v & 0x20000000) {
        *(u32*)((u8*)param_1 + 0xfec) = v | 0x100;
    } else if (*(s32*)(lbl_802BB0FC + 0x58) >= 90000) {
        *(u32*)((u8*)param_1 + 0xfec) = v | 0x100;
    }
    fn_80056B08(param_1);
    if (fn_800572C0((int)param_1, *(u8*)((u8*)param_1 + 0xffa)) != 0 && (*(u32*)((u8*)param_1 + 0xfec) & 0x100) != 0) {
        fn_80058B64(0x130);
        lbl_802FEE34 = 0;
        fn_80089634(param_1, 7);
    }
}

extern "C" void fn_800509E8(void) {
    *(u32*)(lbl_802BB0FC + 0x104) |= 0x2;
}

extern "C" char lbl_80228614[];
extern "C" int lbl_802FED90;
extern "C" void fn_80050A00(u8* p) {
    fn_800279A8(p + 0x1cc, (u32)lbl_80228614, 0, 0, 0);
    p[0xffb] = 0;
    p[0xffc] = 0;
    p[0xffd] = 0;
    p[0xffe] = 0;
    p[0xfff] = 0;
    *(int*)(p + 0xf6c) = 0;
    *(int*)(p + 0xfe8) = 0;
    *(u32*)(lbl_802BB0FC + 0x444) &= ~8;
    *(u32*)(lbl_802BB0FC + 0x450) &= ~8;
    *(u32*)(lbl_802BB0FC + 0x468) &= ~8;
    *(int*)(lbl_802BB0FC + 0x70) = (s8)lbl_802B7CA0[0x410];
    *(u32*)(lbl_802BB0FC + 0xf8) |= 0x40000000;
    fn_80058A28(0xae);
    fn_80058A28(0xad);
    fn_80058A28(0xab);
    fn_80058A28(0x48);
    fn_80058A28(0x49);
    fn_80058A28(0x4a);
    fn_80058A28(0x4b);
    fn_80058A28(0x4c);
    fn_80058A28(0x4d);
    fn_80058A28(0x4e);
    fn_80058A28(0x4f);
    fn_80058A28(0x50);
    fn_80058A28(0x51);
    fn_80058A28(0x52);
    fn_80058A28(0x53);
    fn_80058A28(0x54);
    fn_80058A28(0x55);
    fn_80058A28(0x56);
    lbl_802FED90 = 1;
}

extern "C" char lbl_802BEF44[];
extern "C" void* lbl_802313CC[4][2];
extern "C" u8 lbl_802FEE38[4];
extern "C" void fn_80017FEC(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g);
extern "C" s32 fn_800F0D64(void* p);
extern "C" void fn_80030B00(void* p);
extern "C" void fn_800523A8(u8* p) {
    u8 stage = lbl_802B7CA0[0x1419];
    int idx = *(int*)(lbl_802BB0FC + 0x420) * 2;
    fn_800279A8(p + 0x1cc, (u32)lbl_802313CC[0][idx], (s32)lbl_802313CC[0][idx + 1], (s32)(1000.0f * *(f32*)(lbl_802BEF44 + 0xb4)), 1);
    if (*(s32*)(lbl_802BB0FC + 0xfc) < 0) {
        *(u32*)(lbl_802BB0FC + 0xfc) = lbl_802313F8[fn_80030390(stage)];
    }
    if (0.0f == *(f32*)(lbl_802BEF44 + 0xb4)) {
        if (*(u32*)(lbl_802BB0FC + 0x40) & 2) {
            fn_80017FEC(6, 6, 0, 0, 0, -1, 0);
        } else {
            fn_80017FEC(6, 5, 0, 0, 0, -1, 0);
        }
    }
    fn_80017FEC(6, 0, 0, 0, 0, -1, 0);
    *(s32*)(lbl_802BB0FC + 0x3ec) = 0;
    *(s32*)(lbl_802BB0FC + 0x6c) = fn_800F0D64(lbl_802B7CA0);
    *(u32*)(lbl_802BB0FC + 0xf8) &= ~0x60000000;
    lbl_802C050C[0x74] = 0;
    for (int i = 0; i < 4; i++) {
        lbl_802FEE38[i] = 0;
        lbl_802BB0FC[0x1e4 + i * 0x4c] = 0;
        lbl_802BB0FC[0x1e5 + i * 0x4c] = 0;
        lbl_802BB0FC[0x1e6 + i * 0x4c] = 0;
        lbl_802BB0FC[0x1e7 + i * 0x4c] = 0;
    }
    fn_80058A28(0x6c);
    fn_80058A28(0x86);
    fn_80030B00(p + 0x1cc);
    *(s32*)(p + 0xf6c) = *(s16*)(lbl_802C050C + 0x6c);
}

extern "C" int fn_80021E14(int);
extern "C" int fn_8002A2B8(void*, int);
extern u32 lbl_802FF1F8;
extern s32 lbl_802FEDDC;
extern u8 lbl_802FEE3E;
extern u32 lbl_802313AC[];
extern u32 lbl_802313BC[];
extern "C" void fn_800525BC(char* p) {
    *(int*)(lbl_802BB0FC + 0x44) = 12;
    if (*(int*)(p + 0xf6c)) {
        --*(int*)(p + 0xf6c);
        if (!*(int*)(p + 0xf6c)) lbl_802FF1F8 |= 0x80000;
    }
    for (int i = 0; i < 4; i++) {
        *(int*)(lbl_802BB0FC + i*4 + 0x42c) = fn_80021E14(i);
    }
    if (!(*(u32*)(p + 0xfec) & 0x20000)) {
        int time = *(int*)(lbl_802BB0FC + 0x60);
        if (*(int*)(lbl_802BB0FC + 0x60) > 540000) time = 540000;
        *(int*)(p + 0xfa8) = time;
        int left = 540000 - time;
        if (left % 1000) left += 1000;
        *(int*)(lbl_802BB0FC + 0x64) = left;
    }
    char* g = lbl_802BB0FC;
    if (*(int*)(g + 0x58) >= 540000) {
        fn_800279A8(p + 0x1cc, lbl_802313AC[*(int*)(g + 0x420)], 0, 0, 1);
        fn_80089634(p, 9);
        lbl_802FEDDC |= 0x40;
    } else if (((u8*)lbl_802C050C)[0x74]) {
        lbl_802C050C[0x74] = 0;
        switch (*(int*)(g + 0x420)) {
        case 1: *(u32*)(g + 0x450) |= 0x400; break;
        case 2: break;
        case 3: *(u32*)(g + 0x468) |= 0x100; break;
        }
        if (fn_8002A2B8(p + 0x1cc, 1) || fn_8002A2B8(p + 0x1cc, 2)) lbl_802FEE3E = 1;
        fn_800279A8(p + 0x1cc, lbl_802313BC[*(int*)(g + 0x420)], 0, 0, 1);
        *(u32*)(p + 0xfec) |= 0xc20000;
        *(int*)(lbl_802BB0FC + 0x424) = *(int*)(g + 0x420);
        fn_80089634(p, 9);
        lbl_802FEDDC |= 0x40;
    }
}

extern "C" void fn_80052818(void* param_1) {
    fn_80052A38();
    *(u32*)((u8*)param_1 + 0xf6c) = 0;
    lbl_802FEE20 = *(u32*)(lbl_802BB0FC + 0x70);
}

extern "C" int fn_800294AC(int self, int entry, int c, int d, int e, int f, int g, float h, unsigned char i, unsigned char j);
extern "C" int fn_80021994(void* p);
extern "C" void fn_8002EEEC(unsigned char a, unsigned short b);
extern "C" unsigned int lbl_802FC710;
extern "C" s32 lbl_80248A2C[];
extern "C" char lbl_80248968[];
extern "C" void fn_8005285C(u8* p) {
    *(s32*)(lbl_802BB0FC + 0x44) = 0xd;
    if (*(u32*)(p + 0xfec) & 0x80000000) {
        fn_80089634(p, 10);
    } else {
        switch (*(s32*)(p + 0xf6c)) {
        case 0:
            if ((*(u32*)(p + 0xfec) & 0x400000) || (u8)lbl_802C050C[0x74] != 0) {
                lbl_802C050C[0x74] = 0;
                *(u32*)(p + 0xfec) |= 0x800000;
                *(s32*)(p + 0xf6c) = 1;
                *(s32*)(p + 0xf70) = 3000.0f + *(s32*)(lbl_802BB0FC + 0x58);
                if ((*(u8*)(lbl_802BB0FC + 0x4d3) & 0xfu) == 4) {
                    unsigned int seed = lbl_802FC710 = lbl_802FC710 * 1664525 + 1013904223;
                    fn_8002F358(lbl_80248A2C[((seed & 0x7fff) * 3) >> 15], 0);
                }
            }
            break;
        case 1:
            if (*(s32*)(p + 0xf70) < *(s32*)(lbl_802BB0FC + 0x58)) {
                if (fn_800294AC((int)(p + 0x1cc), (int)lbl_80248968, 0xf, 0, 0, 0, 0, 0.0f, 0, 1)) {
                    *(s32*)(p + 0xf6c) = 2;
                }
            }
            break;
        }
    }
    if ((*(u32*)(p + 0xfec) & 0x800000) && !(*(u32*)(lbl_802BB0FC + 0x4c) & 2)) {
        *(u32*)(p + 0xfec) &= ~0x800000;
        int id = *(u8*)(lbl_802BB0FC + 0x4d3) & 0xf;
        if (id == 4) {
            id = fn_80021994(lbl_802BB0FC);
        }
        fn_8002EEEC(0x22, id);
    }
}

extern "C" void fn_80052AFC(void) {
    f32 f = *(f32*)(lbl_802C050C + 0x8);
    lbl_802FF0E4 = (s32)(lbl_803001FC * f) + *(s32*)(lbl_802BB0FC + 0x58);
}

extern "C" void fn_80052B3C(void) {
    char* p = lbl_802C050C;
    lbl_802FF0E4 = (int)(lbl_803001FC * *(f32*)(p + 0xc)) + *(int*)(lbl_802BB0FC + 0x58);
}

extern "C" void fn_80052B7C(void) {
    char* p = lbl_802C050C;
    lbl_802FF0E4 = (int)(lbl_803001FC * *(f32*)(p + 0x40)) + *(int*)(lbl_802BB0FC + 0x58);
}

extern "C" void fn_80052BBC(void* param_1) {
    fn_8002A3CC(param_1, lbl_802C05A0, 0x93, 1);
}

extern "C" void fn_80052BEC(void) {
    char* p = lbl_802C050C;
    lbl_802FF0E4 = (int)(lbl_803001FC * *(f32*)(p + 0x14)) + *(int*)(lbl_802BB0FC + 0x58);
}

extern "C" void fn_80052C2C(void) {
    char* p = lbl_802C050C;
    int base = *(int*)(lbl_802BB0FC + 0x58);
    lbl_802FF0E4 = (int)(lbl_803001FC * *(float*)(p + 0x18)) + base;
}

extern "C" void fn_80052C6C(void) {
    char* p = lbl_802C050C;
    lbl_802FF0E4 = (int)(lbl_803001FC * *(f32*)(p + 0x1c)) + *(int*)(lbl_802BB0FC + 0x58);
}

extern "C" void fn_80052CAC(void) {
    char* p = lbl_802C050C;
    lbl_802FF0E4 = (int)(lbl_803001FC * *(f32*)(p + 0x24)) + *(int*)(lbl_802BB0FC + 0x58);
}

extern "C" void fn_80052CEC(void) {
    f32 f = *(f32*)(lbl_802C050C + 0x28);
    lbl_802FF0E4 = (s32)(lbl_803001FC * f) + *(s32*)(lbl_802BB0FC + 0x58);
}

extern "C" void fn_80052D2C(void) {
    s32 t = *(s32*)(lbl_802BB0FC + 0x58);
    lbl_802FF0E4 = t + (s32)(lbl_803001FC * *(f32*)(lbl_802C050C + 0x2c));
}

extern "C" void fn_80052D6C(void) {
    s32 t = *(s32*)(lbl_802BB0FC + 0x58);
    lbl_802FF0E4 = t + (s32)(lbl_803001FC * *(f32*)(lbl_802C050C + 0x30));
}

extern "C" void fn_80052DAC(void) {
    s32 t = *(s32*)(lbl_802BB0FC + 0x58);
    lbl_802FF0E4 = t + (s32)(lbl_803001FC * *(f32*)(lbl_802C050C + 0x34));
}

extern "C" void fn_80052DEC(void)
{
	int base = *(int*)(lbl_802BB0FC + 0x58);
	lbl_802FF0E4 = (int)(lbl_803001FC * *(float*)(lbl_802C050C + 0x38)) + base;
}

extern "C" void fn_80052E2C(void)
{
	lbl_802FF0E4 = *(int*)(lbl_802BB0FC + 0x58) + 1000;
}

extern "C" char lbl_802C050C[];
extern "C" float lbl_803001FC;
extern "C" void fn_80052E44(void)
{
	lbl_802FF0E4 = *(int*)(lbl_802BB0FC + 0x58) + 500;
}

extern "C" void fn_80052E5C(void)
{
	int base = *(int*)(lbl_802BB0FC + 0x58);
	lbl_802FF0E4 = (int)(lbl_803001FC * *(float*)(lbl_802C050C + 0x3c)) + base;
}

#pragma push
#pragma use_lmw_stmw off
extern "C" void fn_80052E9C(void* param_1) {
    struct H {
        static inline u32 getMask() { return *(u32*)(lbl_802B7CA0 + 0x3440); }
        static inline void setStart(u32 m) { *(u32*)(lbl_802B7CA0 + 0x3448) = m; }
    };
    u8* p = (u8*)param_1;
    u32 idx;
    lbl_802FED8C = 0;
    *(u32*)(lbl_802BB0FC + 0x40) |= 4;
    H::setStart(H::getMask());
    *(u32*)(p + 0xf84) = fn_80021D04();
    idx = *(u32*)(lbl_802BB0FC + 0x420);
    fn_800279A8(p + 0x1cc, (u32)lbl_80228748, 0, 0, 1);
    *(u32*)(lbl_802BB0FC + 0x100) = 0;
    fn_80058A28(0x121);
    fn_80058A28(lbl_80248A38[idx]);
    *(u32*)(p + 0xf6c) = 0;
    *(u32*)(p + 0xfc0) = fn_8002185C(lbl_802BB0FC);
    *(u32*)(p + 0xfc4) = fn_800218C4(lbl_802BB0FC);
    *(u32*)(p + 0xf74) = 1;
    *(u32*)(p + 0xf7c) = 1;
    p[0x1006] = 0;
    *(u32*)(p + 0xf80) = 0;
    p[0x1001] = 0;
    if (*(s32*)(p + 0xfc0) == 0) {
        *(u32*)(p + 0xf6c) = 0x7e;
        fn_80055950((const char*)p, lbl_80249704);
    }
    ((u8*)lbl_802BB0FC)[0x114] = 0xff;
    ((u8*)lbl_802BB0FC)[0x115] = 0xff;
    ((u8*)lbl_802BB0FC)[0x116] = 0xff;
    ((u8*)lbl_802BB0FC)[0x117] = 0xff;
    for (u8 i = 0; i < 4; i++) {
        for (int j = 0; j < 8; j++) {
            if (lbl_802BEBA8[i][j] != 0) {
                lbl_802FEE38[i] |= (1 << j);
            }
        }
        u8 bits = lbl_802FEE38[i];
        if ((*(u32*)(lbl_802B7CA0 + 0x3440) & (1 << i)) != 0) {
            for (int j = 0; j < 8; j++) {
                if ((bits & (1 << j)) != 0) {
                    lbl_802BB0FC[i * 0x4c + 0x1e4 + lbl_802FBE64[j]]++;
                }
            }
        }
    }
}
#pragma pop

extern "C" u32 fn_80021D04(void);
extern "C" u32 fn_8002185C(void* p);
extern "C" u32 fn_800218C4(void* p);
extern "C" char lbl_80228748[];
extern "C" u32 lbl_80248A38[];
extern "C" s32 lbl_802FED8C;
extern "C" void fn_80053190(void* param_1) {
    u32 idx;
    lbl_802FED8C = 0;
    *(u32*)(lbl_802BB0FC + 0x40) |= 4;
    *(u32*)(lbl_802B7CA0 + 0x3448) = *(u32*)(lbl_802B7CA0 + 0x3440);
    *(u32*)((u8*)param_1 + 0xf84) = fn_80021D04();
    *((u8*)param_1 + 0x1006) = 0;
    idx = *(u32*)(lbl_802BB0FC + 0x420);
    fn_800279A8((u8*)param_1 + 0x1cc, (u32)lbl_80228748, 0, 0, 1);
    *(u32*)(lbl_802BB0FC + 0x100) = 0;
    fn_80058A28(lbl_80248A38[idx]);
    *(u32*)((u8*)param_1 + 0xf6c) = 0x7e;
    *(u32*)((u8*)param_1 + 0xfc0) = fn_8002185C(lbl_802BB0FC);
    *(u32*)((u8*)param_1 + 0xfc4) = fn_800218C4(lbl_802BB0FC);
}

extern "C" void fn_8005556C(void* self, void* p) {
    fn_80021DDC(p);
}

extern "C" void fn_80055950(const char*, ...);
extern char lbl_80249AA4[];
extern char lbl_80249AB0[];
#pragma use_lmw_stmw off
extern "C" void fn_80055590(const char* output) {
    int count = 0;
    for (int i = 0; i < 4; i++) {
        lbl_802C04D0[i].id = -1;
        lbl_802C04D0[i].unk4 = -1;
        lbl_802C04D0[i].value = -1;
        if (*(u32*)(lbl_802B7CA0 + 0x3448) & (1 << i)) {
            lbl_802C04D0[count].id = i;
            lbl_802C04D0[count].unk4 = fn_80021DDC((void*)i);
            lbl_802C04D0[count].value = 0;
            count++;
        }
    }
    if (count > 0) {
        int rank, i, id, value;
        for (int end = count - 1; end > 0; end--) {
            for (int j = 0; j < end; j++) {
                if (lbl_802C04D0[j].unk4 < lbl_802C04D0[j + 1].unk4) {
                    id = lbl_802C04D0[j].id;
                    int unk4 = lbl_802C04D0[j].unk4;
                    value = lbl_802C04D0[j].value;
                    lbl_802C04D0[j].id = lbl_802C04D0[j + 1].id;
                    lbl_802C04D0[j].unk4 = lbl_802C04D0[j + 1].unk4;
                    lbl_802C04D0[j].value = lbl_802C04D0[j + 1].value;
                    lbl_802C04D0[j + 1].id = id;
                    lbl_802C04D0[j + 1].unk4 = unk4;
                    lbl_802C04D0[j + 1].value = value;
                }
            }
        }
        rank = 0;
        fn_80055950(output, lbl_80249AA4);
        for (i = 0; i < count; i++) {
            if (i && lbl_802C04D0[i].unk4 != lbl_802C04D0[i - 1].unk4) {
                rank = i;
            }
            lbl_802C04D0[i].value = rank;
            fn_80055950(output, lbl_80249AB0, lbl_802C04D0[i].value + 1, lbl_802C04D0[i].id + 1, lbl_802C04D0[i].unk4);
        }
    }
}
#pragma use_lmw_stmw reset

extern "C" int fn_80055720(u8* p, u8 rank)
{
    struct Save {
        u8 pad[0x3bc];
        u8 scores[4][12];
        u8 pad2[0x956 - 0x3ec];
        u8 rank[4];
    };
    Save& save = *(Save*)lbl_802B7CA0;
    u8 score;
    u8 min = 3;
    int mode = 0;
    if ((*(u32*)(lbl_802BB0FC + 0x40) & 2)) mode = 1;
    int type = 0;
    if (*(int*)(p + 0xfc0) == 1) type = 1;
    int index = mode + type * 2;
    for (int i = 0; i < 12; i++) {
        score = save.scores[index][i];
        if (min > score) min = score;
    }
    if (min > rank) {
        save.rank[index] = 3;
        return 1;
    }
    return 0;
}

extern "C" u32 lbl_802496F4[];
extern "C" int fn_8005583C(void* self, int value) {
    u32& flags = *(u32*)(lbl_802BB0FC + 0x100);
    flags &= ~0x780;
    Unk802C04D0* entry = lbl_802C04D0;
    u32 mask = *(u32*)(lbl_802B7CA0 + 0x3448);
    int count = 0;
    for (int i = 0; i < 4; i++, entry++) {
        if (value == entry->value) {
            int id = entry->id;
            if (mask & (1 << id)) {
                flags |= lbl_802496F4[id];
                count++;
            }
        }
    }
    return count;
}

extern "C" void fn_80055950(const char*, ...) {
}

extern "C" int fn_80021C6C(void*, int);
#pragma push
#pragma use_lmw_stmw off
extern "C" void fn_800559A0(void*, int mode, int stage)
{
    struct Pair { u8 a, b; };
    struct Save {
        u8 pad[0x1c4];
        Pair pairs[4][12][4];
        u8 values[2][12][4];
        u8 results[2][12];
        u8 pad2[0x3448 - 0x3bc];
        u32 flags;
    };
    Save& save = *(Save*)lbl_802B7CA0;
    int index = mode & 1;
    int type = (mode & 2) / 2;
    for (int i = 0; i < 4; i++) {
        if (save.flags & (1 << i)) {
            ((Save*)lbl_802B7CA0)->pairs[mode][stage][i] = *(Pair*)(lbl_802BB0FC + 0x1e8 + i * 0x4c);
            if (!type) ((Save*)lbl_802B7CA0)->values[index][stage][i] = fn_80021C6C(lbl_802BB0FC, i);
        } else {
            ((Save*)lbl_802B7CA0)->pairs[mode][stage][i].a = 0x47;
            ((Save*)lbl_802B7CA0)->pairs[mode][stage][i].b = 0x47;
            if (!type) ((Save*)lbl_802B7CA0)->values[index][stage][i] = 0;
        }
    }
    if (!type) {
        if (*(u8*)(lbl_802BB0FC + 0xee))
            save.results[index][stage] = *(int*)(lbl_802BB0FC + 0x70);
        else
            save.results[index][stage] = 0xff;
    }
}
#pragma pop
extern "C" int fn_80055AD8(void)
{
    struct Save {
        u8 pad[0x93c];
        u8 scores[2][12];
        u8 rank[2];
    };
    Save& save = *(Save*)lbl_802B7CA0;
    u8 score;
    u8 min = 11;
    int mode = 0;
    if ((*(u32*)(lbl_802BB0FC + 0x40) & 2)) mode = 1;
    if (!*(u8*)(lbl_802BB0FC + 0xee)) return 0;
    if (save.rank[mode]) return 0;
    for (int i = 0; i < 12; i++) {
        score = save.scores[mode][i];
        if (min > score) min = score;
    }
    if (min == 11) {
        save.rank[mode] = 1;
        return 1;
    }
    return 0;
}

extern "C" void fn_80055C08(void) {}

extern int lbl_802FF0E8;
extern "C" void fn_80055C0C(void)
{
	lbl_802FF0E8 = *(int*)(lbl_802BB0FC + 0x58) + 1000;
}

extern "C" void fn_80055C24(void* param_1) {
    lbl_802FF0E8 = *(int*)(lbl_802BB0FC + 0x58) + 1000;
    fn_8002A3CC(param_1, lbl_802C05A0, 0xa3, 1);
}

extern "C" void fn_80055C68(void) {
    *(u32*)(lbl_802BB0FC + 0x108) |= 0x4000;
}

extern "C" void fn_80055C80(void* param_1) {
    *(u32*)((u8*)param_1 + 0xf6c) = 0;
    *(s32*)(lbl_802BB0FC + 0x44) = 0xf;
}

extern "C" int fn_8005625C(u8* p)
{
    struct Save {
        u8 pad[0x3bc];
        u8 scores[4][12];
        u8 rank[4];
    };
    Save& save = *(Save*)lbl_802B7CA0;
    u8 score;
    u8 min = 3;
    int mode = 0;
    if ((*(u32*)(lbl_802BB0FC + 0x40) & 2)) mode = 1;
    int type = 0;
    if (*(int*)(p + 0xfc0) == 1) type = 1;
    int index = mode + type * 2;
    for (int i = 0; i < 12; i++) {
        score = save.scores[index][i];
        if (min > score) min = score;
    }
    if (min > save.rank[index]) {
        save.rank[index] = min;
        return 1;
    }
    return 0;
}

extern "C" void fn_80056374(void) {
    lbl_802FF0E8 = lbl_802FF0EC + *(int*)(lbl_802BB0FC + 0x58);
}

extern "C" void fn_80056390(void* p) {
    *(u32*)(lbl_802BB0FC + 0x44) = 0x11;
    *(u32*)(lbl_802BB0FC + 0x10c) = 0;
    *(u32*)((u8*)p + 0xf6c) = 0;
    fn_80058A28(0x37);
    fn_80058A28(0x99);
    *(u32*)(lbl_802BB0FC + 0x444) &= ~0x8;
}

extern "C" void fn_80056B08(void* p) {
    u32 bit;
    for (u8 i = 0; i < 4; i++) {
        bit = 1 << i;
        if (*(u32*)(lbl_802B7CA0 + 0x3440) & bit) {
            if (*(u16*)(lbl_802BB0FC + 0xe4 + i * 2) == 0x30 && !(((u8*)p)[0xffa] & bit)) {
                ((u8*)p)[0xffa] |= bit;
            }
        }
    }
}

extern "C" int fn_800572C0(int a, u32 mask) {
    u8 m = *(u32*)(lbl_802B7CA0 + 0x3444);
    u8 v = mask & m;
    if (v != 0 && (v ^ m) == 0) {
        return 1;
    }
    return 0;
}

extern "C" int fn_800572F4(int a, u32 mask) {
    u8 m = *(u8*)(lbl_802BB0FC + 0xec);
    u8 v = mask & m;
    if (v != 0 && (v ^ m) == 0) {
        return 1;
    }
    return 0;
}

extern "C" BOOL fn_80057324(void* p, u16 id) {
    u32 bit;
    for (u8 i = 0; i < 4; i++) {
        bit = 1 << i;
        if (*(u32*)(lbl_802B7CA0 + 0x3440) & bit) {
            if (id == *(u16*)(lbl_802BB0FC + 0xe4 + i * 2)) {
                ((u8*)p)[0xffc] |= bit;
            }
        }
    }
    u8 flags = ((u8*)p)[0xffc];
    u8 m = *(u32*)(lbl_802B7CA0 + 0x3444);
    flags &= m;
    if (flags != 0 && (flags ^ m) == 0) {
        return TRUE;
    }
    return FALSE;
}

extern "C" u16 fn_800F0E58(char* p);
extern "C" u8 g_naviGbaPads[];
extern "C" BOOL fn_800573C0(void* p, s32 param_2) {
    u8 i;
    if (param_2 != 0) {
        if ((*(u16*)(lbl_802B7CA0 + 0x412) & (1 << *(u32*)(lbl_802B7CA0 + 0x343c))) == 0) {
            return 0;
        }
    } else if ((s32)fn_800F0E58(lbl_802B7CA0) == 0) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        if (*(u32*)(lbl_802B7CA0 + 0x3440) & (1 << i)) {
            if (g_naviGbaPads[i * 0x50 + 0x32] & 1) {
                return 1;
            }
        }
    }
    return 0;
}

extern "C" int fn_80057488(u32 mask) {
    u32* bits = (u32*)(lbl_80247690 + 0x2590);
    f32* fs = (f32*)(lbl_80247690 + 0x2600);
    s16* vals = (s16*)(lbl_80247690 + 0x262c);
    u32* flags = (u32*)(lbl_80247690 + 0x25d4);
    s16* ids = (s16*)(lbl_80247690 + 0x25bc);
    int n = 0;
    int i = 0;
    do {
        if (mask & (1 << *bits)) {
            fn_800300C0(*ids, *flags, *vals, 0, *fs);
            vals++;
            n++;
        }
        i++;
        fs++;
        flags++;
        ids++;
        bits++;
    } while (i < 11);
    return n;
}

extern "C" int fn_80057530(int id) {
    int i;
    for (i = 0; i < 4; i++) {
        if (id == lbl_802C04D0[i].id) {
            return lbl_802C04D0[i].value;
        }
    }
    return -1;
}

extern "C" void* fn_8005757C(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80249D24;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_80222428;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}
extern "C" s32 lbl_802FF178;
extern "C" s32 lbl_802FEDDC;
extern "C" s32 lbl_802FEE0C;
extern "C" u8 lbl_802FF05A;
extern "C" u8 lbl_802FF05B;
