#include "types.h"
#include "Navi/d_anm_player.h"
#include "JSystem/J2D/J2DPane.h"
#include "Navi/JSystem/J2DPicture.h"
#include "Navi/d_save.h"
#include "JSystem/J2D/J2DPicture.h"
extern "C" void fn_80130974(void* pane);
extern u8 lbl_802FEE42;
extern "C" void fn_800E927C(u8* p);
extern "C" s32 fn_800EE044(void);
extern "C" void fn_8002F358(s32, s32);
extern "C" void fn_8017A4F8(void* p);
extern "C" s32 fn_800ED0E8(void*, s16, u8, s32, s32, f32, f32);
extern "C" s32 fn_800EC85C(void*, s32, u8, f32, f32, s32, s32);
extern "C" s32 fn_800EC744(void*, s32, u8, f32, f32, s32, s32);
extern "C" s32 fn_800EC62C(void*, s16, u8, s32, s32, f32, f32);
extern "C" int fn_800ED200(void*, s16, u8, int, int);
extern "C" int fn_800ED308(void*, s16, u8, int, int);
extern "C" int fn_800ED4DC(u8*, s16, u8, s32, s32);
extern "C" int fn_800ECAEC(void*, s16, u8, f32, f32, int, int);
extern "C" s32 fn_800EC974(void*, s16, u8, s32, s32, f32, f32);
extern "C" void fn_800E53A0(u8* p);
extern "C" void fn_800E54B0(u8* p);
extern u32 lbl_802FC710;
extern "C" char lbl_802B7CA0[];
struct VObj_800E7E60 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void* v13(s32, s32, s32);
};
extern "C" void* J2DTextBox_getStringPtr(void* p);
extern "C" void fn_801E41AC(void* dst, void* src, ...);
extern "C" void fn_801E6768(void* dst, char* src);
extern "C" int fn_80030390(unsigned char c);
extern "C" s32 fn_8002192C(void);
extern "C" char lbl_8028B50C[];
extern "C" void fn_80060794(void*, void*, void*, void*);
extern "C" s32 fn_8002F168(u8* p);
struct RankVoice_80289AE0 {
    char* names[71];
    u8 unk_0x11c[0xbac];
    s32 nameVoices[71];
    s32 randomVoices[5];
};
extern "C" RankVoice_80289AE0 lbl_80289AE0;
extern "C" void fn_80021A98(void*, u8*, char*, s32);
extern "C" void fn_8002FA80(int, int, int, int);
extern "C" void fn_8002FAD4(int);
extern "C" f32 fn_80116064(f32);
extern "C" int strcmp(const char*, const char*);
struct Picture_800D73FC {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21();
    virtual void vf60(s32);
};
struct Screen_800D73FC {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void* search(u64 tag);
};
struct VObj_800D73FC {
    virtual void v0();
    virtual void v1();
    virtual void move(f32, f32);
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7(int);
};
extern "C" f32 fn_800EE11C(void* self, s32 duration, s32 frame, s32 curve);
struct Pane_800D73FC {
    virtual void v0();
    virtual void v1();
    virtual void move(f32 x, f32 y);
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void setAlpha(u8 alpha);
};
struct VObj_800A1A64 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};

// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x800d73fc-0x800ee3f0 (167 functions). split_file divides it into the game's real files.

extern void* lbl_8028B80C[];
extern "C" char lbl_802BB0FC[];
extern "C" s32 fn_80021994(void*);
extern u8 lbl_802C5890[][5];
extern "C" void fn_8015AB1C(void* ptr);
extern char lbl_802B7CA0[];
extern f32 lbl_80301058;
extern f32 lbl_803010D0;
extern "C" f32* fn_80177B10(void* p);
extern "C" void fn_800E6770(u8* p);
extern "C" int dPa_control_set(void* a, s32 b, s32 c, void* d, void* e, void* f, s32 g, s32 h, s32 i, s32 j, s32 k);
extern void* g_dPa_control;
extern f32 lbl_803010EC;
extern f32 lbl_803010F0;
extern "C" void fn_80179CB4(void*, void*, f32, f32);
extern "C" void* fn_8015FDA8(void*, void*);
extern "C" void* fn_800EE0F0(void* param_1, void* param_2);
extern "C" s32 fn_8005887C(int);
extern void* lbl_8028A3A8[];
extern char* lbl_8028A4F0[];
extern "C" int fn_8002F0A8(int);
struct NaviSlot_802C04D0 {
    s32 bit;
    s32 unk4;
    s32 id;
};
extern NaviSlot_802C04D0 lbl_802C04D0[];
extern "C" u32 lbl_8028A8D8[];
extern "C" int fn_80057530(int id);
extern "C" s32 fn_800EE044(void);
extern "C" void dNavi_startSe(s32 a, s32 b);
extern "C" void fn_800E7F50(void*, s32, s32, s32);
extern char lbl_802C57D4[];
extern "C" void fn_800EB138(u8* p);
extern "C" void fn_800EB1DC(u8* p);
extern "C" void fn_800EA4BC(void* param_1);
extern "C" s32 fn_800ED994(u8*, s32, s32, f32, f32, s32, s32);
extern "C" s32 fn_800ED83C(u8*, s32, s32, s32, f32, f32, f32, f32, s32, s32);
extern "C" s32 fn_800ECFD0(void*, s32, u8, s32, s32, f32, f32);
extern "C" s32 fn_800ED5AC(void*, s32, u8, s32, s32, f32, f32);
extern "C" s32 fn_800ED6C4(void*, s16, u8, s32, s32, f32, f32);
extern "C" void fn_8002F358(s32 a, s32 b);
extern "C" void fn_800EBD88(char* p);
extern "C" void NaviAudio_stopSe(s32 a);
extern "C" s32 fn_800E6DA4(void* p);
extern "C" s32 fn_800ECDA0(void*, s16, u8, s32, s32, f32, f32);
extern "C" s32 fn_800ECEB8(void*, s32, u8, s32, s32, f32, f32);
extern "C" int fn_800ECC04(void*, s16, u8, int, int, f32, f32);
#pragma push
#pragma use_lmw_stmw off
extern "C" void fn_800D73FC(u8* p) {
    *(void**)p = lbl_8028B80C;
    *(s8*)(p + 0x4) = -1;
    *(s32*)(p + 0x8) = 0;
    *(f32*)(p + 0xc) = -300.0f;
    p[0x10] = 10;
    *(f32*)(p + 0x14) = -50.0f;
    p[0x18] = 10;
    *(f32*)(p + 0x24) = -100.0f;
    p[0x28] = 10;
    *(f32*)(p + 0x2c) = -100.0f;
    p[0x30] = 10;
    *(f32*)(p + 0x34) = 100.0f;
    p[0x38] = 10;
    *(f32*)(p + 0x3c) = -60.0f;
    p[0x40] = 10;
    p[0x41] = 3;
    *(s16*)(p + 0x42) = 60;
    p[0x44] = 6;
    p[0x45] = 30;
    p[0x46] = 30;
    *(s16*)(p + 0x48) = 30;
    *(s16*)(p + 0x4a) = 120;
    *(s16*)(p + 0x4c) = 30;
    p[0x4e] = 5;
    p[0x4f] = 1;
    p[0x50] = p[0x45] + 180;
    *(s16*)(p + 0x52) = 0;
    *(s16*)(p + 0x54) = 0;
    *(s16*)(p + 0x56) = 0;
    *(s16*)(p + 0x58) = 0;
    *(s16*)(p + 0x5a) = 0;
    *(s16*)(p + 0x5c) = 0;
    p[0x5e] = 30;
    p[0x5f] = 60;
    *(f32*)(p + 0x1c) = 50.0f;
    *(f32*)(p + 0x20) = 50.0f;
    *(s16*)(p + 0x62) = 200;
    *(s16*)(p + 0x60) = 240;
    p[0x64] = 30;
    p[0x66] = 5;
    p[0x67] = 20;
    *(f32*)(p + 0x68) = -37.0f;
    *(f32*)(p + 0x6c) = -7.0f;
    *(f32*)(p + 0x70) = -96.0f;
    p[0x74] = 5;
    *(f32*)(p + 0x78) = 200.0f;
    *(f32*)(p + 0x7c) = 30.0f;
    p[0x75] = 10;
    p[0x65] = 20;
    p[0x80] = 30;
    p[0x81] = 30;
    p[0x82] = 120;
    *(f32*)(p + 0x84) = -60.0f;
    *(f32*)(p + 0x88) = -224.0f;
    p[0x8c] = 40;
    *(s16*)(p + 0x8e) = 60;
    p[0x91] = 4;
    p[0x92] = 15;
    p[0x93] = 30;
    p[0x94] = 0;
    p[0x95] = 15;
}

extern "C" char g_mDoHIO_root[];
extern "C" s8 mDoHIO_createChild(void*, char*, void*);
extern void* lbl_802FEC68;
extern "C" void* J2DScreen_ctor(void*);
extern "C" void* JUTAssertion_getSDevice();
extern "C" void JUTAssertion_showAssert_f(void*, char*, int, char*, ...);
extern "C" void J2DScreen_setPriority(void*, char*, int, void*);
extern "C" void fn_80058A28(int);
extern "C" void fn_800E030C(u8*, u8);
extern "C" void fn_800D7A9C(u8*);
extern "C" void fn_800D8824(u8*);
extern "C" void fn_800DAC0C(u8*);
extern "C" void fn_800DB758(u8*);
extern "C" void fn_800DDA94(u8*);
extern "C" void fn_800E0694(u8*);
extern "C" void fn_800D77CC(u8*);
extern "C" void fn_800D7940(u8*);
extern "C" void fn_800D7A08(u8*);
extern char lbl_802FD808[4];
extern char lbl_802FD80C[4];
extern "C" void fn_800D759C(u8* arg) {
    char* base = (char*)&lbl_80289AE0;
    char* hio = lbl_802C57D4;
    u8* p = arg;
    if (hio[4] < 0)
        hio[4] = mDoHIO_createChild(g_mDoHIO_root + 4, base + 0x1058, hio);
    ++*(int*)(lbl_802C57D4 + 8);
    *(void**)(p + 4) = lbl_802FEC68;
    fn_800D7A9C(p);
    fn_800D8824(p);
    void* screen = ::operator new(0x118);
    if (screen) screen = J2DScreen_ctor(screen);
    *(void**)(p + 0x14) = screen;
    if (!*(void**)(p + 0x14)) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), base + 0x1064, 528, lbl_802FD808, base + 0x1074);
        OSPanic(base + 0x1064, 528, lbl_802FD80C);
    }
    J2DScreen_setPriority(*(void**)(p + 0x14), base + 0x1088, 0x1100000, *(void**)(p + 4));
    fn_800DAC0C(p);
    fn_800DB758(p);
    fn_800DDA94(p);
    fn_800E030C(p, 5);
    p[0x5e1] = 0;
    p[0x5e2] = 0;
    fn_800E0694(p);
    fn_800D77CC(p);
    fn_800D7940(p);
    fn_800D7A08(p);
    *(int*)(p + 0xa90) = 0;
    *(int*)(p + 0xa94) = 0;
    p[0x329] = 0;
    p[0x32b] = 0;
    p[0x32d] = 0;
    p[0x340] = 0;
    p[0x341] = 0;
    p[0xb10] = 0;
    *(s16*)(p + 0xa9e) = 0;
    *(s16*)(p + 0xaa6) = 0;
    *(s16*)(p + 0xaa0) = 0;
    *(s16*)(p + 0xaa8) = 0;
    *(s16*)(p + 0xaa2) = 0;
    *(s16*)(p + 0xaaa) = 0;
    *(s16*)(p + 0xaa4) = 0;
    *(s16*)(p + 0xaac) = 0;
    *(int*)(p + 0xb18) = 0;
    *(int*)(p + 0xb1c) = 0;
    *(int*)(p + 0xb20) = 0;
    *(int*)(p + 0xb24) = 0;
    *(int*)(p + 0xb28) = 0;
    *(int*)(p + 0xb2c) = 0;
    *(int*)(p + 0xb30) = 0;
    *(int*)(p + 0xb3c) = 0;
    *(int*)(p + 0xb40) = 0;
    *(int*)(p + 0xb44) = 0;
    *(int*)(p + 0xb38) = 0;
    *(int*)(p + 0xb34) = 0;
    p[0x43c] = 0;
    fn_80058A28(0xE5);
    fn_80058A28(0xE6);
    fn_80058A28(0xE7);
    fn_80058A28(0xE3);
    fn_80058A28(0xE4);
    fn_80058A28(0xED);
    fn_80058A28(0xEC);
    fn_80058A28(0xEB);
    fn_80058A28(0xEE);
    p[0xb11] = 0;
    p[0xa4c] = 0;
    p[0xb48] = 1;
    p[0xa76] = 0;
}

#pragma pop

extern "C" void fn_800D77CC(u8* p) {
    *(s16*)(p + 0xb12) = 0;
    fn_800EC974(p, *(s16*)(p + 0xb12), ((u8*)lbl_802C57D4)[0x10], 0, 0, *(f32*)(lbl_802C57D4 + 0xc), 0.0f);
    fn_800ECAEC(p, *(s16*)(p + 0xb12), ((u8*)lbl_802C57D4)[0x18], *(f32*)(lbl_802C57D4 + 0x14), 0.0f, 0, 0);
    fn_800ED200(p, *(s16*)(p + 0xb12), ((u8*)lbl_802C57D4)[0x10], 0, 0);
    fn_800ED308(p, *(s16*)(p + 0xb12), ((u8*)lbl_802C57D4)[0x10], 0, 0);
    fn_800EC85C(p, *(s16*)(p + 0xb12), ((u8*)lbl_802C57D4)[0x38], *(f32*)(lbl_802C57D4 + 0x34), 0.0f, 0, 0);
    (*(u8**)(p + 0x54))[0xb0] = 0;
    fn_800EC744(p, *(s16*)(p + 0xb12), ((u8*)lbl_802C57D4)[0x10], *(f32*)(lbl_802C57D4 + 0xc), 0.0f, 0, 0);
    (*(u8**)(p + 0xf8))[0xb0] = 0;
    fn_800EC62C(p, *(s16*)(p + 0xb12), ((u8*)lbl_802C57D4)[0x28], 0, 0, *(f32*)(lbl_802C57D4 + 0x24), 0.0f);
    (*(u8**)(p + 0x31c))[0xb0] = 0;
    fn_800ED0E8(p, *(s16*)(p + 0xb12), ((u8*)lbl_802C57D4)[0x28], 0, 0, *(f32*)(lbl_802C57D4 + 0x24), 0.0f);
    (*(u8**)(p + 0x384))[0xb0] = 0;
}

extern "C" void fn_800D7940(u8* p) {
    fn_800ECDA0(p, *(s16*)(p + 0xb12), (u8)lbl_802C57D4[0x10], 0, 0, *(f32*)(lbl_802C57D4 + 0xc), 0.0f);
    (*(u8**)(p + 0x4f8))[0xb0] = 0;
    u8* d = (u8*)lbl_802C57D4;
    fn_800ECFD0(p, *(s16*)(p + 0xb12), d[0x18], 0, 0, *(f32*)(d + 0x20), 0.0f);
    (*(u8**)(p + 0x594))[0xb0] = 0;
    fn_800ECEB8(p, *(s16*)(p + 0xb12), d[0x18], 0, 0, *(f32*)(lbl_802C57D4 + 0x14), 0.0f);
    (*(u8**)(p + 0x578))[0xb0] = 0;
}

extern "C" void fn_800D7A08(u8* p) {
    fn_800ED5AC(p, *(s16*)(p + 0xb12), (u8)lbl_802C57D4[0x10], 0, 0, *(f32*)(lbl_802C57D4 + 0xc), 0.0f);
    (*(u8**)(p + 0x858))[0xb0] = 0;
    u8* d = (u8*)lbl_802C57D4;
    fn_800ED6C4(p, *(s16*)(p + 0xb12), d[0x18], 0, 0, *(f32*)(d + 0x20), 0.0f);
    (*(u8**)(p + 0x9c8))[0xb0] = 0;
    (*(u8**)(p + 0x9d8))[0xb0] = 0;
}

extern "C" BOOL fn_800DDA6C(void* p, u8* src) {
    u8* c = (u8*)p;
    u8 a;
    u8 b;
    b = src[1];
    c[0x128] = src[0];
    a = src[2];
    c[0x129] = b;
    b = src[3];
    c[0x12a] = a;
    c[0x12b] = b;
    return 1;
}

extern "C" void fn_800E29F4(u8* p);
extern "C" void fn_800E29CC(u8* p) {
    p[0xb11] = 0;
    fn_800E29F4(p);
}

extern "C" int NaviSave_getRankingPlace(void*, int, int, u16);
extern "C" void fn_800F0044(void*, int, int, int, u16, u8, u8, u8, int, u8);
#pragma use_lmw_stmw off
extern "C" void fn_800E3360(u8* p) {
    s32 fn_8002192C(void*);
    int i;
    p[0xb49] = 1;
    u8 flags = 0;
    if (*(u32*)(lbl_802BB0FC + 0x40) & 2) flags = 0x10;
    u8 mode = fn_8002192C(lbl_802BB0FC);
    for (i = 0; i < 4; i++) {
        if ((*(u32*)(lbl_802B7CA0 + 0x3448) & (1 << i)) && !p[0xa78 + i]) {
            int place = (s8)NaviSave_getRankingPlace(lbl_802B7CA0, p[0xb49], *(u8*)(lbl_802B7CA0 + 0x1419), *(volatile u16*)(p + i * 2 + 0xa7c));
            if (place != -1) {
                flags = (flags & 0xf0) | (u8)(i + 1);
                fn_800F0044(lbl_802B7CA0, p[0xb49], *(u8*)(lbl_802B7CA0 + 0x1419), place,
                            *(volatile u16*)(p + i * 2 + 0xa7c), ((u8*)lbl_802BB0FC)[i * 0x4c + 0x1e8],
                            ((u8*)lbl_802BB0FC)[i * 0x4c + 0x1e9], flags, 0xff, mode);
            }
        }
    }
}
extern "C" void fn_800E347C(u8* p) {
    s32 i;
    for (i = 0; i < 4; i++) {
        p[0xa78 + i] = 0xff;
        if (*(u32*)(lbl_802B7CA0 + 0x3448) & (1 << i)) {
            p[0xa78 + i] = fn_80057530(i);
        }
    }
}

extern "C" s32 fn_800E3638(void* param_1, s32 param_2);
extern "C" void fn_800E34F0(u8* p) {
    struct S {
        u8 pad0[0xa7c];
        u16 a7c[4];
        u8 pad1[0xaa6 - 0xa84];
        u16 aa6[4];
        u16 aae[4];
        u16 ab6[4];
        u8 pad2[0xaec - 0xabe];
        f32 aec;
        f32 af0[4];
        f32 b00[4];
    };
    S* s = (S*)p;
    s32 top = fn_800E3638(p, 0);
    s->aec = 166.0f / (f32)s->a7c[top];
    for (int i = 0; i < 4; i++) {
        if (*(u32*)(lbl_802B7CA0 + 0x3448) & (1 << i)) {
            s->aa6[i] = s->a7c[i];
            s->af0[i] = s->aec * (f32)s->aa6[i];
            s->aae[i] = s->aa6[i];
            s->ab6[i] = s->aae[i];
            s->b00[i] = (f32)(s->a7c[top] / (s32)*(u8*)(lbl_802C57D4 + 0x5f));
            if (0.0f == s->b00[i]) {
                s->b00[i] = 1.0f;
            }
        } else {
            s->aae[i] = 0;
            s->af0[i] = 0.0f;
            s->b00[i] = 1.0f;
        }
    }
}

#pragma use_lmw_stmw reset
extern "C" s32 fn_800E3638(void* param_1, s32 param_2) {
    NaviSlot_802C04D0* s = lbl_802C04D0;
    u32 flags = *(u32*)(lbl_802B7CA0 + 0x3448);
    s32 i;
    for (i = 0; i < 4; s++, i++) {
        if (flags & (1 << s->bit)) {
            if (param_2 == s->id) {
                return lbl_802C04D0[i].bit;
            }
        }
    }
    return -1;
}

extern "C" void fn_800E36A0(u8* p) {
    p[0x3a8] = 0xff;
    if (*(s32*)(lbl_802BB0FC + 0x3f0) == 100) {
        p[0x3a8] = lbl_802BB0FC[0x4d3] & 15;
        if (p[0x3a8] == 4) {
            p[0x3a8] = fn_80021994(lbl_802BB0FC);
        }
        s32 seconds = *(s32*)(lbl_802BB0FC + 0x68) / 1000;
        if (seconds > 240) *(u16*)(p + 0x3c0) = 2000;
        else if (seconds > 180) *(u16*)(p + 0x3c0) = 1500;
        else if (seconds > 120) *(u16*)(p + 0x3c0) = 1000;
        else if (seconds > 60) *(u16*)(p + 0x3c0) = 750;
        else *(u16*)(p + 0x3c0) = 500;
        ((s32 (*)[19])(lbl_802BB0FC + 0x1b0))[p[0x3a8]][0] = *(u16*)(p + 0x3c0);
    }
    s32 i;
    u8* table = &lbl_802C5890[0][lbl_802FEE42];
    for (i = 0; i < 4; i++) {
        if (*(u32*)(lbl_802B7CA0 + 0x3448) & (1 << i)) {
            u8* player = (u8*)lbl_802BB0FC + i * 0x4c;
            s32 score = 0;
            score += player[0x1e4] * 50;
            if (player[0x1e4] == 3) score += 250;
            score += player[0x1e6] * 80;
            if (player[0x1e6] == 2) score += 500;
            score += player[0x1e7] * 100;
            if (player[0x1e7] == 3) score += 1000;
            *(s32*)(player + 0x1c8) = score;
            *(s32*)(player + 0x1cc) = table[i * 5] * 100;
        }
    }
}

extern "C" void fn_800E38B8(void) {}

#pragma push
#pragma use_lmw_stmw off
extern "C" void fn_800E38BC(u8* p) {
    if (*(s16*)(p + 0xb12) == 0) {
        fn_8002F358(0x9c, 0);
    }
    int a = fn_800ECDA0(p, *(s16*)(p + 0xb12), ((u8*)lbl_802C57D4)[0x10], 0, 0, *(f32*)(lbl_802C57D4 + 0xc), lbl_80301058);
    int b = fn_800ECEB8(p, *(s16*)(p + 0xb12), ((u8*)lbl_802C57D4)[0x18], 0, 0, *(f32*)(lbl_802C57D4 + 0x14), lbl_80301058);
    int c = fn_800ECFD0(p, *(s16*)(p + 0xb12), ((u8*)lbl_802C57D4)[0x18], 0, 0, *(f32*)(lbl_802C57D4 + 0x20), lbl_80301058);
    int d = fn_800ECC04(p, *(s16*)(p + 0xb12), ((u8*)lbl_802C57D4)[0x18], 0, 1, lbl_80301058, *(f32*)(lbl_802C57D4 + 0x1c));
    (*(s16*)(p + 0xb12))++;
    if (a == 1 && b == 1 && c == 1 && d == 1) {
        *(s16*)(p + 0xb12) = 0;
        *(s16*)(p + 0xa9c) = 0;
        p[0xa76] = 0;
    }
}

#pragma push
#pragma opt_propagation off
extern "C" void fn_800E702C(u8*, int);
extern "C" void fn_800E73E4(u8*, int);
struct RankPicture : NaviJ2DPictureEx {
    virtual void v114();
    virtual void v118();
    virtual void v11c();
    virtual void v120();
    virtual void v124();
    virtual void v128();
    virtual void setWhite(JUtility::TColor);
};
extern "C" void fn_800E39EC(u8* p) {
    typedef RankPicture Picture;
    struct RankTable {
        u8 pad[0xa80];
        u32 colors[0x3c7];
        char hundredthName[0x1c];
        char blankName[0x1c];
    };
    RankTable* table;
    u8* slot;
    u8* pane;
    u8* mark;
    int i;
    table = (RankTable*)&lbl_80289AE0;
    slot = (u8*)lbl_802BB0FC;
    pane = p;
    mark = p;
    for (i = 0; i < *(s32*)(lbl_802BB0FC + 0x3f0); slot++, pane += 4, i++) {
        u8 rank = slot[0x470] & 0xf;
        if (rank == 4) {
            if (i == 99) {
                (*(Picture**)(pane + 0x5e8))->changeTexture(fn_800EE0F0(p, table->hundredthName), 0);
            } else {
                (*(Picture**)(pane + 0x5e8))->changeTexture(fn_800EE0F0(p, table->blankName), 0);
            }
        } else {
            u32 offset = rank * sizeof(u32);
            u32* colors = table->colors;
            (*(Picture**)(pane + 0x5e8))->setWhite(*(u32*)((u8*)colors + offset));
        }
        if (slot[0x4d4]) {
            (*(J2DPane**)(pane + 0x5e8))->setAnimation(*(J2DAnmTransform**)(p + 0x84c));
            f32 y = fn_80177B10(*(void**)(pane + 0x5e8))[1] - 11.0f;
            f32 x = fn_80177B10(*(void**)(pane + 0x5e8))[0] - 11.0f;
            (*(J2DPane**)(mark + 0x77c))->move(x, y);
            (*(J2DPane**)(mark + 0x77c))->setAnimation(*(J2DAnmColor**)(p + 0x844));
            mark += 4;
        }
    }
    p[0x5e0] = *(s32*)(lbl_802BB0FC + 0x3f0) / 10;
    if (*(s32*)(lbl_802BB0FC + 0x3f0) % 10 != 0) {
        p[0x5e0]++;
    }
    if (p[0x5e0] < 5) {
        p[0x5e0] = 5;
    }
}
#pragma pop
extern "C" s32 fn_800F0E58(void* p);
extern "C" void fn_800E030C(u8* p, u8 b);
extern "C" void fn_800EC3A4(u8* p, u8 b);
extern "C" s32 fn_800E3BE0(u8* p) {
    s32 ret = 0;
    if (fn_800EE044() != 0) {
        if (fn_800F0E58(lbl_802B7CA0) != 0) {
            u8* g = (u8*)lbl_802BB0FC;
            s32 i;
            if (*(s32*)(g + 0x3f0) != 0) {
                fn_8002F358(0xf4, 0);
            }
            for (i = 0; i < *(s32*)(g + 0x3f0); i++) {
                *(u8*)(*(u8**)(p + 0x5e8 + i * 4) + 0xb0) = 1;
            }
            fn_800E030C(p, *(u8*)(p + 0x5e0));
            fn_800EC3A4(p, (u8)*(s32*)(g + 0x3f0));
            ret = 1;
            *(s16*)(p + 0xa9c) = *(s16*)(lbl_802C57D4 + 0x48);
            *(u8*)(p + 0xa76) = 0x12;
        }
    }
    return ret;
}

extern "C" void fn_800EC108(u8* p, u8 count);
extern char* lbl_8028A2E0[10];
#pragma push
#pragma dont_inline on
#pragma opt_propagation off
extern "C" void fn_800E3CBC(u8* p) {
    if (fn_800E3BE0(p) == 1) {
        return;
    }
    if (*(u16*)(p + 0xa9c) != 0) {
        *(u16*)(p + 0xa9c) = *(u16*)(p + 0xa9c) - 1;
        return;
    }
    if (p[0xa98] < *(s32*)(lbl_802BB0FC + 0x3f0)) {
        u8* slot = (u8*)((u8**)p + p[0xa98]);
        (*(u8**)(slot + 0x5e8))[0xb0] = 1;
        *(u16*)(p + 0xa9c) = ((u8*)lbl_802C57D4)[0x4e];
        p[0xa98]++;
        if (p[0xa98] == 100) {
            fn_8002F358(0xb7, 0);
        } else {
            fn_8002F358(0xf4, 0);
        }
        if (p[0xa98] % 10 == 1) {
            p[0x5e1]++;
        }
        if (p[0x5e1] > 5 && p[0x5e2] != p[0x5e1]) {
            fn_800E030C(p, p[0x5e1]);
        }
        p[0x5e2] = p[0x5e1];
        fn_800EC108(p, p[0xa98]);
        return;
    }
    if (p[0xa98] != 100) {
        if (p[0xa98] / 10 == 0) {
            (*(u8**)(p + 0x598))[0xb0] = 0;
        } else {
            (*(u8**)(p + 0x598))[0xb0] = 1;
            (*(NaviJ2DPictureEx**)(p + 0x598))->changeTexture(fn_800EE0F0(p, lbl_8028A2E0[p[0xa98] / 10]), 0);
        }
        (*(u8**)(p + 0x59c))[0xb0] = 1;
        (*(NaviJ2DPictureEx**)(p + 0x59c))->changeTexture(fn_800EE0F0(p, lbl_8028A2E0[p[0xa98] % 10]), 0);
    }
    *(u16*)(p + 0xa9c) = (u16)(*(s16*)(lbl_802C57D4 + 0x48) * 2);
    p[0xa76] = 0x12;
}
#pragma pop
extern "C" void fn_800E3EF0(void* param_1) {
    if (*(u16*)((u8*)param_1 + 0xa9c) != 0) {
        *(u16*)((u8*)param_1 + 0xa9c) = *(u16*)((u8*)param_1 + 0xa9c) - 1;
        return;
    }
    *(u8*)((u8*)param_1 + 0xa76) = 0;
    *(u32*)(lbl_802BB0FC + 0x100) |= 0x4;
}

extern "C" void fn_800E3F28(void* param_1) {
    if (*(u16*)((u8*)param_1 + 0xa9c) != 0) {
        *(u16*)((u8*)param_1 + 0xa9c) = *(u16*)((u8*)param_1 + 0xa9c) - 1;
        return;
    }
    *(u8*)((u8*)param_1 + 0xa76) = 0x14;
}

extern "C" void fn_800E3F4C(void* param_1) {
    if (*(u16*)((u8*)param_1 + 0xa9c) != 0) {
        *(u16*)((u8*)param_1 + 0xa9c) = *(u16*)((u8*)param_1 + 0xa9c) - 1;
        return;
    }
    *(u8*)((u8*)param_1 + 0xb11) = 2;
    *(u16*)((u8*)param_1 + 0xa9c) = 10;
    *(u8*)((u8*)param_1 + 0xa76) = 0x15;
}

extern "C" void fn_800E3F80(void* param_1) {
    if (*(u16*)((u8*)param_1 + 0xa9c) != 0) {
        *(u16*)((u8*)param_1 + 0xa9c) = *(u16*)((u8*)param_1 + 0xa9c) - 1;
        return;
    }
    if (fn_800EE044() != 0) {
        fn_8002F358(0xa5, 0);
        *(u8*)((u8*)param_1 + 0xb11) = 1;
        *(u16*)((u8*)param_1 + 0xa9c) = 10;
        *(u8*)((u8*)param_1 + 0xa76) = 0x16;
    }
}

extern "C" void fn_800E3FF0(void* param_1) {
    if (*(u16*)((u8*)param_1 + 0xa9c) != 0) {
        *(u16*)((u8*)param_1 + 0xa9c) = *(u16*)((u8*)param_1 + 0xa9c) - 1;
        return;
    }
    *(u8*)((u8*)param_1 + 0xa76) = 0;
    *(u32*)(lbl_802BB0FC + 0x100) |= 0x800;
}

extern s32 lbl_80231428[];
extern void* lbl_8028A758[][5];
extern char lbl_8028B4B0[];
#pragma push
#pragma opt_propagation off
extern "C" void fn_800E4028(u8* p) {
    u16 timer = *(u16*)(p + 0xa9c);
    if (timer) {
        *(u16*)(p + 0xa9c) = timer - 1;
        return;
    }
    if (!*(s16*)(p + 0xb12)) {
        if (p[0x5dc] == 1) {
            if (*(u8**)(p + 0xb34)) {
                fn_80130974(*(u8**)(p + 0xb34));
                u8* q = *(u8**)(p + 0xb34);
                *(u32*)(q + 0xf4) |= 1;
                *(s32*)(q + 0x24) = 1;
                *(u8**)(p + 0xb34) = 0;
            }
            p[0x5dc] = 0;
        }
        fn_8002F358(0xf1, 0);
        s32 row;
        u8 index = lbl_802FEE42;
        row = lbl_80231428[((u8*)lbl_802B7CA0)[0x1419]];
        if (index > 4) index = 0;
        (*(NaviJ2DPictureEx**)(p + 0x588))->changeTexture(fn_800EE0F0(p, lbl_8028B4B0), 0);
        (*(NaviJ2DPictureEx**)(p + 0x58c))->changeTexture(fn_800EE0F0(p, lbl_8028A758[row][index]), 0);
        (*(NaviJ2DPictureEx**)(p + 0x590))->changeTexture(fn_800EE0F0(p, lbl_8028A758[row][index]), 0);
    }
    s32 done = fn_800ECFD0(p, *(s16*)(p + 0xb12), ((u8*)lbl_802C57D4)[0x18], 0, 1, lbl_80301058, *(f32*)(lbl_802C57D4 + 0x20));
    (*(s16*)(p + 0xb12))++;
    if (done == 1) {
        *(s16*)(p + 0xb12) = 0;
        *(u16*)(p + 0xa9c) = 30;
        (*(u8**)(p + 0x5b8))[0xb0] = 0;
        (*(u8**)(p + 0x5bc))[0xb0] = 1;
        p[0xa76] = 25;
    }
}
#pragma pop
extern "C" void fn_800E41F8(u8* p) {
    if (*(u16*)(p + 0xa9c) != 0) {
        *(u16*)(p + 0xa9c) = *(u16*)(p + 0xa9c) - 1;
    } else {
        fn_8002F0A8(lbl_8028A8D8[*(u32*)(lbl_802BB0FC + 0x420)]);
        *(u32*)(lbl_802BB0FC + 0xf8) |= 0x20000000;
        *(u16*)(p + 0xa9c) = 0x78;
        p[0xa76] = 0x1a;
    }
}

extern char lbl_8028B4C4[];
extern char lbl_8028B4E0[];
#pragma use_lmw_stmw off
extern "C" void fn_800E427C(u8* p) {
    s32 fn_8002F168(void);
    s32 fn_8005887C(int);
    if (*(u16*)(p + 0xa9c)) {
        --*(u16*)(p + 0xa9c);
    } else if (fn_8002F168() != 1) {
        u8* data = (u8*)lbl_802BB0FC;
        u8* pane = p;
        u8* mark = data;
        for (int i = 0; i < *(int*)(data + 0x3f0); pane += 4, mark++, i++) {
            f32 pos[3];
            pos[0] = 14.0f + (*(f32*)(p + 0x500) + fn_80177B10(*(void**)(p + 0x5e4))[0] + fn_80177B10(*(void**)(pane + 0x5e8))[0] - 304.0f);
            pos[1] = *(f32*)(p + 0x500) + fn_80177B10(*(void**)(p + 0x5e4))[1] + fn_80177B10(*(void**)(pane + 0x5e8))[1] - 224.0f - 14.0f;
            pos[2] = 0.0f;
            if (g_dPa_control) {
                dPa_control_set(g_dPa_control, 8, 0x52, pos, 0, 0, 255, 0, 0, 0, 0);
            }
            if ((mark[0x470] & 15) == 4u) {
                (*(NaviJ2DPictureEx**)(pane + 0x5e8))->changeTexture(fn_800EE0F0(p, lbl_8028B4C4), 0);
            } else {
                (*(NaviJ2DPictureEx**)(pane + 0x5e8))->changeTexture(fn_800EE0F0(p, lbl_8028B4E0), 0);
            }
        }
        if (*(int*)(data + 0x3f0)) {
            fn_8002F358(0xbf, 0);
            *(u16*)(p + 0xa9c) = (u8)lbl_802C57D4[0x92] + fn_8005887C(0xbf);
        } else {
            *(u16*)(p + 0xa9c) = (u8)lbl_802C57D4[0x92];
        }
        p[0xa76] = 0x1b;
    }
}

#pragma push
#pragma use_lmw_stmw off
#pragma opt_propagation off
#pragma opt_common_subs off
extern "C" void fn_800E44B8(u8* p) {
    struct Picture : NaviJ2DPictureEx {
        virtual void v114();
        virtual void v118();
        virtual void v11c();
        virtual void v120();
        virtual void v124();
        virtual void v128();
        virtual void setWhite(JUtility::TColor);
    };
    struct RankTable {
        u8 unk_0x0000[0x800];
        char* digitNames[0xa4];
        u32 colors[0x3e1];
        char markName[0x1c];
    };
    u8* game;
    RankTable* table;
    u8* slot;
    u8* pane;
    u8* mark;
    int count;
    int i;
    table = (RankTable*)&lbl_80289AE0;
    if (*(u16*)(p + 0xa9c) != 0) {
        *(u16*)(p + 0xa9c) = *(u16*)(p + 0xa9c) - 1;
        return;
    }
    pane = p;
    game = (u8*)lbl_802BB0FC;
    mark = p;
    slot = game;
    u8 found = 0;
    count = 0;
    for (i = 0; i < *(s32*)(game + 0x3f0); slot++, pane += 4, i++) {
        u8 rank = slot[0x470] & 0xf;
        if (slot[0x4d4]) {
            if (rank != 4) {
                (*(Picture**)(pane + 0x5e8))->changeTexture(fn_800EE0F0(p, table->markName), 0);
                u32 offset = rank * sizeof(u32);
                u32* colors = table->colors;
                (*(Picture**)(pane + 0x5e8))->setWhite(*(u32*)((u8*)colors + offset));
            } else {
                (*(Picture**)(pane + 0x5e8))->changeTexture(fn_800EE0F0(p, table->markName), 0);
            }
            (*(u8**)(mark + 0x77c))[0xb0] = 1;
            found = 1;
            mark += 4;
            count++;
        }
    }
    *(s32*)(p + 0xb54) = count;
    p[0x854] = 1;
    if (found) {
        fn_8002F358(0xef, 0);
        *(s16*)(p + 0xa9c) = fn_8005887C(0xef);
    } else {
        fn_8002F358(0xf9, 0);
        *(s16*)(p + 0xa9c) = fn_8005887C(0xf9);
    }
    int tens = count / 10;
    if (tens != 0) {
        u32 offset = tens * sizeof(char*);
        char** names = table->digitNames;
        (*(NaviJ2DPictureEx**)(p + 0x5c0))->changeTexture(fn_800EE0F0(p, *(char**)((u8*)names + offset)), 0);
    } else {
        (*(u8**)(p + 0x5c0))[0xb0] = 0;
    }
    char** names = table->digitNames;
    (*(NaviJ2DPictureEx**)(p + 0x5c4))->changeTexture(fn_800EE0F0(p, names[count % 10]), 0);
    p[0xa76] = 0x1c;
}
#pragma pop

#pragma use_lmw_stmw reset

extern "C" void fn_800E46F4(void* param_1) {
    u8* p = (u8*)param_1;
    if (*(u16*)(p + 0xa9c) != 0) {
        *(u16*)(p + 0xa9c) = *(u16*)(p + 0xa9c) - 1;
    }
    s32 r = fn_800ECFD0(param_1, *(s16*)(p + 0xb12), (u8)lbl_802C57D4[0x18], 0, 0, *(f32*)(lbl_802C57D4 + 0x20), lbl_80301058);
    *(s16*)(p + 0xb12) = *(s16*)(p + 0xb12) + 1;
    if (r == 1 && *(u16*)(p + 0xa9c) == 0) {
        if (*(s32*)(lbl_802BB0FC + 0x3f0) == 0x64) {
            p[0x5dc] = 1;
        }
        *(u16*)(p + 0xb12) = 0;
        *(u16*)(p + 0xa9c) = (u8)lbl_802C57D4[0x93];
        p[0xa76] = 0x1d;
    }
}

extern "C" s32 fn_80030668(s32);
extern "C" void fn_800E47B4(u8* p) {
    if (*(u16*)(p + 0xa9c) != 0) {
        *(u16*)(p + 0xa9c) = *(u16*)(p + 0xa9c) - 1;
    }
    *(s32*)(p + 0xb50) = fn_80030668(*(s32*)(p + 0xb54));
    *(u32*)(lbl_802BB0FC + 0xf8) &= 0xdfffffff;
    *(u16*)(p + 0xa9c) = (u8)lbl_802C57D4[0x93];
    p[0xa76] = 0x1e;
}

extern "C" u8* fn_800306DC(int);
extern "C" void fn_800E4828(u8* p) {
    if (fn_800306DC(*(s32*)(p + 0xb50)) == 0) {
        if (*(u16*)(p + 0xa9c) != 0) {
            *(u16*)(p + 0xa9c) = *(u16*)(p + 0xa9c) - 1;
        } else {
            p[0xb11] = 2;
            *(u16*)(p + 0xa9c) = 10;
            p[0xa76] = 0x1f;
        }
    }
}

#pragma push
#pragma use_lmw_stmw off
extern "C" void fn_800E4940(u8* p) {
    if (*(s16*)(p + 0xb12) == 0) {
        fn_8002F358(0x9c, 0);
    }
    int a = fn_800ECDA0(p, *(s16*)(p + 0xb12), ((u8*)lbl_802C57D4)[0x10], 0, 1, lbl_80301058, *(f32*)(lbl_802C57D4 + 0xc));
    int b = fn_800ECEB8(p, *(s16*)(p + 0xb12), ((u8*)lbl_802C57D4)[0x18], 0, 1, lbl_80301058, *(f32*)(lbl_802C57D4 + 0x14));
    int c = fn_800ECFD0(p, *(s16*)(p + 0xb12), ((u8*)lbl_802C57D4)[0x18], 0, 1, lbl_80301058, *(f32*)(lbl_802C57D4 + 0x20));
    int d = fn_800ECC04(p, *(s16*)(p + 0xb12), ((u8*)lbl_802C57D4)[0x18], 0, 0, *(f32*)(lbl_802C57D4 + 0x1c), lbl_80301058);
    (*(s16*)(p + 0xb12))++;
    if (a == 1 && b == 1 && c == 1 && d == 1) {
        *(s16*)(p + 0xb12) = 0;
        (*(u8**)(p + 0x4f8))[0xb0] = 0;
        (*(u8**)(p + 0x594))[0xb0] = 0;
        (*(u8**)(p + 0x578))[0xb0] = 0;
        p[0xa76] = 0;
        *(u32*)(lbl_802BB0FC + 0x100) |= 0x80000000;
    }
}
#pragma pop
extern "C" s32 fn_800EC85C(void*, s32, u8, f32, f32, s32, s32);
extern "C" s32 fn_800EC744(void*, s32, u8, f32, f32, s32, s32);
extern "C" void fn_80058654(int, void*, int, float);
extern "C" void fn_800E4A98(u8* p) {
    if (*(s16*)(p + 0xb12) == 0) {
        fn_8002F358(0x9a, 0);
        fn_80058654(3, (void*)0xf1, 1, lbl_80301058);
    }
    s32 a = fn_800EC85C(p, *(s16*)(p + 0xb12), ((u8*)lbl_802C57D4)[0x38], *(f32*)((u8*)lbl_802C57D4 + 0x34), lbl_80301058, 0, 0);
    s32 b = fn_800EC744(p, *(s16*)(p + 0xb12), ((u8*)lbl_802C57D4)[0x10], *(f32*)((u8*)lbl_802C57D4 + 0xc), lbl_80301058, 0, 0);
    *(s16*)(p + 0xb12) = *(s16*)(p + 0xb12) + 1;
    if (a == 1 && b == 1) {
        *(s16*)(p + 0xb12) = 0;
        p[0xa76] = 0;
    }
}

extern "C" void fn_800E4B70(u8* p) {
    if (p[0x3a8] != 0xff) {
        fn_8002F358(0xc0, 0);
        ((u8**)(p + 0x16c))[p[0x3a8]][0xb0] = 1;
        ((NaviJ2DPictureEx* (*)[4])(p + 0x18c))[p[0x3a8]][0]->changeTexture(fn_800EE0F0(p, lbl_8028A3A8[*(u16*)(p + 0x3c0) / 1000]), 0);
        int value = *(u16*)(p + 0x3c0) % 1000;
        ((NaviJ2DPictureEx* (*)[4])(p + 0x18c))[p[0x3a8]][1]->changeTexture(fn_800EE0F0(p, lbl_8028A3A8[value / 100]), 0);
        value %= 100;
        ((NaviJ2DPictureEx* (*)[4])(p + 0x18c))[p[0x3a8]][2]->changeTexture(fn_800EE0F0(p, lbl_8028A3A8[value / 10]), 0);
        ((NaviJ2DPictureEx* (*)[4])(p + 0x18c))[p[0x3a8]][3]->changeTexture(fn_800EE0F0(p, lbl_8028A3A8[value % 10]), 0);
        *(int*)(p + 0x310) = 0;
        *(f32*)(*(u8**)(p + 0x30c) + 8) = *(int*)(p + 0x310);
        fn_8017A4F8(*(void**)(p + 0x2c));
        *(s16*)(p + 0xa9c) = *(s16*)(lbl_802C57D4 + 0x48);
        p[0xa76] = 12;
    } else {
        *(s16*)(p + 0xa9c) = *(s16*)(lbl_802C57D4 + 0x48);
        p[0xa76] = 9;
    }
}

#pragma push
#pragma use_lmw_stmw off
extern "C" void fn_800E4DEC(u8* p) {
    struct Work {
        u8 pad[0x18c];
        Picture_800D73FC* pictures[4][4];
    };
    if (*(u16*)(p + 0xa9c) != 0) {
        *(u16*)(p + 0xa9c) = *(u16*)(p + 0xa9c) - 1;
        return;
    }
    if (*(s32*)(p + 0x310) == 0) {
        fn_8002F358(0xba, 0);
    }
    *(s32*)(p + 0x310) = *(s32*)(p + 0x310) + 1;
    if (*(s32*)(p + 0x310) > *(s16*)(*(u8**)(p + 0x30c) + 6)) {
        *(s32*)(p + 0x310) = 0;
        fn_8002F358(0xbc, 0);
        for (s32 i = 0; i < 4; i++) {
            for (s32 j = 0; j < 4; j++) {
                ((Work*)p)->pictures[i][j]->vf60(0);
            }
        }
        (*(NaviJ2DPictureEx**)(p + 0x3a4))->changeTexture(fn_800EE0F0(p, lbl_8028A4F0[p[0x3a8]]), 0);
        s32 sec = *(s32*)(lbl_802BB0FC + 0x68) / 1000;
        if (sec > 999) {
            sec = 999;
        }
        (*(NaviJ2DPictureEx**)(p + 0x394))->changeTexture(fn_800EE0F0(p, lbl_8028A2E0[sec / 60]), 0);
        sec %= 60;
        (*(NaviJ2DPictureEx**)(p + 0x39c))->changeTexture(fn_800EE0F0(p, lbl_8028A2E0[sec / 10]), 0);
        (*(NaviJ2DPictureEx**)(p + 0x3a0))->changeTexture(fn_800EE0F0(p, lbl_8028A2E0[sec % 10]), 0);
        (*(u8**)(p + 0x384))[0xb0] = 1;
        p[0xa76] = 13;
    } else {
        *(f32*)(*(u8**)(p + 0x30c) + 8) = (f32)*(s32*)(p + 0x310);
        fn_8017A4F8(*(void**)(p + 0x2c));
    }
}
#pragma pop

extern "C" void fn_800E5084(u8* p) {
    if (*(s16*)(p + 0xb12) == 0) {
        fn_8002F358(0x9a, 0);
    }
    s32 r = fn_800ED0E8(p, *(s16*)(p + 0xb12), (u8)lbl_802C57D4[0x28], 0, 0, *(f32*)(lbl_802C57D4 + 0x24), lbl_80301058);
    *(s16*)(p + 0xb12) = *(s16*)(p + 0xb12) + 1;
    if (r == 1) {
        *(s16*)(p + 0xb12) = 0;
        fn_8002F358(0xb7, 0);
        fn_800E53A0(p);
        p[0x3bc] = 1;
        *(s16*)(p + 0xa9c) = *(s16*)(lbl_802C57D4 + 0x8e);
        p[0xa76] = 0xe;
    }
}

extern "C" void fn_800E53A0(u8* p);
extern "C" void fn_800E5458(u8* p);
extern "C" void fn_800E560C(u8* p);
extern "C" void fn_800E513C(u8* p) {
    if (*(u16*)(p + 0xa9c) != 0) {
        *(u16*)(p + 0xa9c) = *(u16*)(p + 0xa9c) - 1;
    } else {
        p[0x3bc] = 0;
        fn_800E5458(p);
        fn_800E560C(p);
        *(s32*)(p + 0x3b0) = 0;
        *(f32*)(*(u8**)(p + 0x3ac) + 8) = *(s32*)(p + 0x3b0);
        fn_8017A4F8(*(void**)(p + 0x14));
        p[0xa76] = 0xf;
    }
}

extern "C" void fn_800E51D0(u8* p) {
    if (*(s16*)(p + 0xb12) == 0) {
        fn_8002F358(0x9c, 0);
    }
    s32 r = fn_800ED0E8(p, *(s16*)(p + 0xb12), (u8)lbl_802C57D4[0x28], 0, 1, lbl_80301058, *(f32*)(lbl_802C57D4 + 0x24));
    *(s16*)(p + 0xb12) = *(s16*)(p + 0xb12) + 1;
    if (r == 1) {
        *(s16*)(p + 0xb12) = 0;
        *(u8*)(*(u8**)(p + 0x384) + 0xb0) = 0;
        *(u16*)(p + 0xa9c) = *(s16*)(lbl_802C57D4 + 0x48);
        p[0xa76] = 9;
    }
}

extern "C" void fn_800E5274(u8* p) {
    if (p[0x3bc] != 0) {
        if (*(u16*)(p + 0x3be) != 0) {
            *(u16*)(p + 0x3be) = *(u16*)(p + 0x3be) - 1;
        } else {
            fn_800E54B0(p);
            *(s32*)(p + 0x3b8) = *(s32*)(p + 0x3b8) + 1;
            if (*(s32*)(p + 0x3b8) >= (*(NaviAnmBase**)(p + 0x3b4))->getFrameMax()) {
                fn_800E560C(p);
                *(s32*)(p + 0x3b8) = 0;
                lbl_802FC710 = lbl_802FC710 * 0x19660d + 0x3c6ef35f;
                *(u16*)(p + 0x3be) = ((lbl_802FC710 & 3) + 1) * 0x14;
            }
            ((NaviAnmPlayer*)(p + 0x3b4))->apply();
        }
        ((NaviAnmPlayer*)(p + 0x3ac))->play();
        fn_8017A4F8(*(void**)(p + 0x2c));
    }
}

extern "C" void fn_800E53A0(u8* p) {
    f32 v[3];
    int r;
    v[0] = (*(f32*)(p + 0x38c) + fn_80177B10(*(void**)(p + 0x3a4))[0]) - lbl_803010EC;
    v[1] = (*(f32*)(p + 0x390) + fn_80177B10(*(void**)(p + 0x3a4))[1]) - lbl_803010F0;
    v[2] = lbl_80301058;
    if (g_dPa_control != 0) {
        r = dPa_control_set(g_dPa_control, 8, 0x10, v, 0, 0, 0xff, 0, 0, 0, 0);
    } else {
        r = 0;
    }
    *(int*)(p + 0xb38) = r;
}

extern "C" void fn_80130974(void*);
extern "C" void fn_800E5458(u8* p) {
    if (*(u8**)(p + 0xb38) != 0) {
        fn_80130974(*(u8**)(p + 0xb38));
        u8* q = *(u8**)(p + 0xb38);
        *(u32*)(q + 0xf4) |= 1;
        *(u32*)(q + 0x24) = 1;
        *(u32*)(p + 0xb38) = 0;
    }
}

extern "C" void fn_800E54B0(u8* p) {
    f32 v[3];
    int r;
    if (p[0x3bd]) return;
    v[0] = (*(f32*)(p + 0x38c) + fn_80177B10(*(void**)(p + 0x3a4))[0]) - lbl_803010EC;
    v[1] = (*(f32*)(p + 0x390) + fn_80177B10(*(void**)(p + 0x3a4))[1]) - lbl_803010F0;
    v[2] = lbl_80301058;
    if (g_dPa_control != 0) {
        r = dPa_control_set(g_dPa_control, 8, 0x11, v, 0, 0, 0xff, 0, 0, 0, 0);
    } else {
        r = 0;
    }
    *(int*)(p + 0xb3c) = r;
    if (g_dPa_control != 0) {
        r = dPa_control_set(g_dPa_control, 8, 0x12, v, 0, 0, 0xff, 0, 0, 0, 0);
    } else {
        r = 0;
    }
    *(int*)(p + 0xb40) = r;
    if (g_dPa_control != 0) {
        r = dPa_control_set(g_dPa_control, 8, 0x13, v, 0, 0, 0xff, 0, 0, 0, 0);
    } else {
        r = 0;
    }
    *(int*)(p + 0xb44) = r;
    p[0x3bd] = 1;
}

#pragma use_lmw_stmw off
extern "C" void fn_800E560C(u8* p) {
    u8* q = p;
    s32 i;
    for (i = 0; i < 3; i++, q += 4) {
        if (*(u8**)(q + 0xb3c) != 0) {
            fn_80130974(*(u8**)(q + 0xb3c));
            u8* obj = *(u8**)(q + 0xb3c);
            *(u32*)(obj + 0xf4) |= 1;
            *(u32*)(obj + 0x24) = 1;
            *(u8**)(q + 0xb3c) = 0;
        }
    }
    p[0x3bd] = 0;
}

extern "C" void fn_800E5924(u8*, int);
extern "C" void fn_800E568C(u8* p) {
    if (*(u16*)(p + 0xa9c)) {
        --*(u16*)(p + 0xa9c);
        return;
    }
    int i;
    p[0x314] = 0;
    for (i = 0; i < 4; ++i) {
        if (*(u32*)(lbl_802B7CA0 + 0x3448) & (1u << i)) {
            (*(u8**)(p + i * 4 + 0x11c))[0xb0] = 1;
            *(u16*)(p + i * 2 + 0xabe) = *(int*)(lbl_802BB0FC + i * 0x4c + 0x1ac) / *(int*)(lbl_802BB0FC + 0x78);
            fn_800E5924(p, i);
            if (p[0x314] < *(u16*)(p + i * 2 + 0xabe))
                p[0x314] = *(u16*)(p + i * 2 + 0xabe);
        }
    }
    if (p[0x314]) fn_8002F358(0xc1, 0);
    *(int*)(p + 0x310) = 0;
    (*(f32**)(p + 0x30c))[2] = *(int*)(p + 0x310);
    fn_8017A4F8(*(void**)(p + 0x2c));
    *(s16*)(p + 0xa9c) = *(s16*)(lbl_802C57D4 + 0x48);
    p[0xa76] = 10;
}

#pragma push
#pragma use_lmw_stmw off
extern "C" void fn_800E57C4(u8* p) {
    if (*(u16*)(p + 0xa9c)) {
        --*(u16*)(p + 0xa9c);
        return;
    }
    if (!*(int*)(p + 0x310)) fn_8002F358(0xba, 0);
    ++*(int*)(p + 0x310);
    if (*(int*)(p + 0x310) > (*(NaviAnmBase**)(p + 0x30c))->getFrameMax()) {
        *(int*)(p + 0x310) = 0;
        fn_8002F358(0xbc, 0);
        if (!p[0x314]) fn_8002F358(0xf9, 0);
        else fn_8002F358(0xc8, 0);
        for (int i = 0; i < 4; ++i) {
            J2DPane* pane = *(J2DPane**)(p + i * 4 + 0x13c);
            pane->setAnimation((J2DAnmTransform*)0);
            for (int j = 0; j < 2; ++j) {
                J2DPane* child = *(J2DPane**)(p + i * 8 + j * 4 + 0x14c);
                child->setAnimation((J2DAnmTransform*)0);
            }
        }
        *(u16*)(p + 0xa9c) = 0;
        p[0xa76] = 0x28;
    } else {
        (*(f32**)(p + 0x30c))[2] = *(int*)(p + 0x310);
        fn_8017A4F8(*(J2DPane**)(p + 0x2c));
    }
}

extern "C" s32 fn_80021994(void* game);
extern char lbl_8028B47C[];
extern "C" void fn_800E5924(u8* p, int i) {
    struct Picture : NaviJ2DPictureEx {
        virtual void v114();
        virtual void v118();
        virtual void v11c();
        virtual void v120();
        virtual void v124();
        virtual void v128();
        virtual void setWhite(u32&);
    };
    struct Display {
        u8 pad[0x13c];
        Picture* icons[4];
        NaviJ2DPictureEx* digits[4][2];
        u8 pad2[0xabe - 0x16c];
        u16 values[4];
    };
    Display* d = (Display*)p;
    if (d->values[i] == 100) {
        if (i == fn_80021994(lbl_802BB0FC)) {
            d->icons[i]->changeTexture(fn_800EE0F0(p, lbl_8028B47C), 0);
            u32 copy = -1;
            volatile u32 color = copy;
            d->icons[i]->setWhite(copy);
        }
        ((u8*)d->digits[i][0])[0xb0] = 0;
        ((u8*)d->digits[i][1])[0xb0] = 0;
        ((u8*)d->icons[i])[0xb0] = 1;
    } else {
        d->digits[i][0]->changeTexture(fn_800EE0F0(p, lbl_8028A3A8[d->values[i] / 10]), 0);
        d->digits[i][1]->changeTexture(fn_800EE0F0(p, lbl_8028A3A8[d->values[i] % 10]), 0);
    }
}

extern u8 lbl_802FEE42;
extern u8 lbl_802C5890[][5];
extern "C" void fn_800E5AC0(u8* p) {
    if (*(u16*)(p + 0xa9c)) {
        --*(u16*)(p + 0xa9c);
        return;
    }
    u8 index = lbl_802FEE42;
    p[0x318] = 0;
    for (int i = 0; i < 4; i++) {
        if (*(u32*)(lbl_802B7CA0 + 0x3448) & (1 << i)) {
            (*(u8**)(p + i * 4 + 0x344))[0xb0] = 1;
            int value = lbl_802C5890[i][index];
            int tens = value / 10;
            if (tens) {
                (*(NaviJ2DPictureEx**)(p + i * 8 + 0x364))->changeTexture(fn_800EE0F0(p, lbl_8028A3A8[tens]), 0);
            } else {
                (*(u8**)(p + i * 8 + 0x364))[0xb0] = 0;
            }
            (*(NaviJ2DPictureEx**)(p + i * 8 + 0x368))->changeTexture(fn_800EE0F0(p, lbl_8028A3A8[value % 10]), 0);
            if (p[0x318] < value) p[0x318] = value;
        }
    }
    *(int*)(p + 0x310) = 0;
    (*(f32**)(p + 0x30c))[2] = *(int*)(p + 0x310);
    fn_8017A4F8(*(void**)(p + 0x2c));
    *(s16*)(p + 0xa9c) = *(s16*)(lbl_802C57D4 + 0x48);
    p[0xa76] = 0x29;
}

#pragma push
#pragma use_lmw_stmw off
extern "C" void fn_800E5C80(u8* p) {
    if (*(u16*)(p + 0xa9c)) {
        --*(u16*)(p + 0xa9c);
        return;
    }
    if (!*(int*)(p + 0x310)) fn_8002F358(0xba, 0);
    ++*(int*)(p + 0x310);
    if (*(int*)(p + 0x310) > (*(NaviAnmBase**)(p + 0x30c))->getFrameMax()) {
        *(int*)(p + 0x310) = 0;
        fn_8002F358(0xbc, 0);
        if (!p[0x318]) fn_8002F358(0xf9, 0);
        else fn_8002F358(0xc5, 0);
        for (int i = 0; i < 4; ++i) {
            if (*(u32*)(lbl_802B7CA0 + 0x3448) & (1 << i)) {
                J2DPane* pane = *(J2DPane**)(p + i * 4 + 0x354);
                pane->setAnimation((J2DAnmTransform*)0);
                for (int j = 0; j < 2; ++j) {
                    J2DPane* child = *(J2DPane**)(p + i * 8 + j * 4 + 0x364);
                    child->setAnimation((J2DAnmTransform*)0);
                }
            }
        }
        *(u16*)(p + 0xa9c) = 0;
        p[0xa76] = 1;
    } else {
        (*(f32**)(p + 0x30c))[2] = *(int*)(p + 0x310);
        fn_8017A4F8(*(J2DPane**)(p + 0x2c));
    }
}
#pragma pop

#pragma pop

extern "C" void fn_800E6084(u8* p, s32 idx);
extern "C" void fn_800E5DFC(u8* p) {
    int i;
    if (*(u16*)(p + 0xa9c) != 0) {
        *(u16*)(p + 0xa9c) = *(u16*)(p + 0xa9c) - 1;
        return;
    }
    *(u16*)(p + 0x316) = i = 0;
    for (; i < 4; i++) {
        if (*(u32*)(lbl_802B7CA0 + 0x3448) & (1 << i)) {
            (*(u8**)(p + 0x1cc + i * 4))[0xb0] = 1;
            *(u16*)(p + 0xabe + i * 2) = *(s32*)(lbl_802BB0FC + 0x1a8 + i * 0x4c);
            fn_800E6084(p, i);
            if (*(u16*)(p + 0x316) < *(u16*)(p + 0xabe + i * 2)) {
                *(u16*)(p + 0x316) = *(u16*)(p + 0xabe + i * 2);
            }
        }
    }
    if (*(u16*)(p + 0x316) != 0) {
        fn_8002F358(0xbe, 0);
    }
    *(s32*)(p + 0x310) = 0;
    *(f32*)(*(u8**)(p + 0x30c) + 8) = *(s32*)(p + 0x310);
    fn_8017A4F8(*(void**)(p + 0x2c));
    *(u16*)(p + 0xa9c) = *(s16*)(lbl_802C57D4 + 0x48);
    p[0xa76] = 2;
}

extern "C" void fn_800E5F28(u8* p) {
    struct Work {
        u8 pad[0x1dc];
        Picture_800D73FC* pictures[4][3];
    };
    if (*(u16*)(p + 0xa9c) != 0) {
        *(u16*)(p + 0xa9c) = *(u16*)(p + 0xa9c) - 1;
        return;
    }
    if (*(s32*)(p + 0x310) == 0) {
        fn_8002F358(0xba, 0);
    }
    *(s32*)(p + 0x310) = *(s32*)(p + 0x310) + 1;
    if (*(s32*)(p + 0x310) > *(s16*)(*(u8**)(p + 0x30c) + 6)) {
        *(s32*)(p + 0x310) = 0;
        fn_8002F358(0xbc, 0);
        if (*(u16*)(p + 0x316) == 0) {
            fn_8002F358(0xf9, 0);
        } else {
            fn_8002F358(0xc7, 0);
        }
        for (s32 i = 0; i < 4; i++) {
            if (*(u32*)(lbl_802B7CA0 + 0x3448) & (1 << i)) {
                for (s32 j = 0; j < 3; j++) {
                    ((Work*)p)->pictures[i][j]->vf60(0);
                }
            }
        }
        *(u16*)(p + 0xa9c) = 0;
        p[0xa76] = 3;
    } else {
        *(f32*)(*(u8**)(p + 0x30c) + 8) = (f32)*(s32*)(p + 0x310);
        fn_8017A4F8(*(void**)(p + 0x2c));
    }
}

extern "C" void fn_800E6084(u8* p, s32 idx) {
    struct S {
        u8 pad0[0x1dc];
        NaviJ2DPictureEx* panes[4][3];
        u8 pad1[0xabe - 0x20c];
        u16 abe[4];
    };
    S* s = (S*)p;
    s32 rem;

    s->panes[idx][0]->changeTexture(fn_800EE0F0(p, lbl_8028A3A8[s->abe[idx] / 100]), 0);

    rem = s->abe[idx] % 100;
    s->panes[idx][1]->changeTexture(fn_800EE0F0(p, lbl_8028A3A8[rem / 10]), 0);

    s->panes[idx][2]->changeTexture(fn_800EE0F0(p, lbl_8028A3A8[rem % 10]), 0);
}

#pragma use_lmw_stmw reset
extern "C" void fn_800E61E8(u8* p) {
    if (*(u16*)(p + 0xa9c) != 0) {
        *(u16*)(p + 0xa9c) = *(u16*)(p + 0xa9c) - 1;
    } else {
        fn_800E6770(p);
        *(s32*)(p + 0x310) = 0;
        *(f32*)(*(u8**)(p + 0x30c) + 8) = *(s32*)(p + 0x310);
        fn_8017A4F8(*(void**)(p + 0x2c));
        *(u16*)(p + 0xa9c) = *(s16*)(lbl_802C57D4 + 0x48);
        p[0xa76] = 4;
    }
}

extern "C" s32 fn_8005887C(int id);
extern "C" void fn_800E627C(u8* p) {
    if (*(u16*)(p + 0xa9c)) {
        --*(u16*)(p + 0xa9c);
        return;
    }
    if (!*(int*)(p + 0x310) && p[0x31a] == 1) fn_8002F358(0xba, 0);
    ++*(int*)(p + 0x310);
    if (*(int*)(p + 0x310) > (*(NaviAnmBase**)(p + 0x30c))->getFrameMax()) {
        *(int*)(p + 0x310) = 0;
        if (p[0x31a] == 1) fn_8002F358(0xbc, 0);
        int i;
        s32 delay;
        if (!p[0x319]) {
            fn_8002F358(0xf9, 0);
            delay = fn_8005887C(0xf9);
        } else {
            fn_8002F358(0xc6, 0);
            delay = fn_8005887C(0xc6);
        }
        for (i = 0; i < 4; ++i) {
            if (*(u32*)(lbl_802B7CA0 + 0x3448) & (1 << i)) {
                (*(J2DPane**)(p + i * 4 + 0x22c))->setAnimation((J2DAnmTransform*)0);
                (*(J2DPane**)(p + i * 4 + 0x27c))->setAnimation((J2DAnmTransform*)0);
                (*(J2DPane**)(p + i * 4 + 0x2bc))->setAnimation((J2DAnmTransform*)0);
            }
        }
        if (p[0x329] || p[0x32b] || p[0x32d]) {
            (*(u8**)(p + 0x31c))[0xb0] = 1;
            *(u16*)(p + 0xa9c) = *(s16*)(lbl_802C57D4 + 0x4c);
            p[0xa76] = 5;
        } else {
            *(u16*)(p + 0xa9c) = (u8)lbl_802C57D4[0x94] + delay;
            p[0xa76] = 0x2b;
        }
    } else {
        (*(f32**)(p + 0x30c))[2] = *(int*)(p + 0x310);
        fn_8017A4F8(*(J2DPane**)(p + 0x2c));
    }
}

extern "C" void fn_800E6478(u8* p) {
    if (p[0x340] != 0) {
        ((NaviAnmPlayer*)(p + 0x338))->advance();
    }
    ((NaviAnmPlayer*)(p + 0x338))->apply();
    if (p[0x341] != 0) {
        ((NaviAnmPlayer*)(p + 0x330))->advance();
    }
    ((NaviAnmPlayer*)(p + 0x330))->apply();
    fn_8017A4F8(*(void**)(p + 0x2c));
}

extern "C" s32 fn_800EC62C(void*, s16, u8, s32, s32, f32, f32);
extern "C" void fn_800E6554(u8* p) {
    u16 t = *(u16*)(p + 0xa9c);
    if (t != 0) {
        *(s16*)(p + 0xa9c) = t - 1;
        return;
    }
    if (*(s16*)(p + 0xb12) == 0) {
        p[0x340] = 1;
        fn_8002F358(0x9a, 0);
    }
    s32 r = fn_800EC62C(p, *(s16*)(p + 0xb12), (u8)lbl_802C57D4[0x28], 0, 0, *(f32*)(lbl_802C57D4 + 0x24), lbl_80301058);
    *(s16*)(p + 0xb12) = *(s16*)(p + 0xb12) + 1;
    if (r == 1) {
        *(s16*)(p + 0xb12) = 0;
        fn_8002F358(0x7f, 0);
        *(s16*)(p + 0xa9c) = *(s16*)(lbl_802C57D4 + 0x4c) * 6;
        p[0xa76] = 6;
    }
}

extern "C" void fn_800E6620(void* param_1) {
    if (*(u16*)((u8*)param_1 + 0xa9c) != 0) {
        *(u16*)((u8*)param_1 + 0xa9c) = *(u16*)((u8*)param_1 + 0xa9c) - 1;
        return;
    }
    *(u8*)((u8*)param_1 + 0xa76) = 7;
}

extern "C" s32 fn_8005887C(int);
extern "C" void fn_800E6644(u8* p) {
    if (*(s16*)(p + 0xb12) == 0) {
        fn_8002F358(0x9c, 0);
    }
    s32 r = fn_800EC62C(p, *(s16*)(p + 0xb12), (u8)lbl_802C57D4[0x28], 0, 1, lbl_80301058, *(f32*)(lbl_802C57D4 + 0x24));
    *(s16*)(p + 0xb12) = *(s16*)(p + 0xb12) + 1;
    if (r == 1) {
        *(s16*)(p + 0xb12) = 0;
        *(int*)(p + 0x334) = 0;
        fn_8002F358(0xc3, 0);
        *(int*)(p + 0x33c) = 0;
        p[0x340] = 0;
        if (p[0x329]) {
            p[0x341] = 1;
            ((u8**)(p + 0x26c))[p[0x32a]][0xb0] = 1;
        }
        if (p[0x32b]) {
            p[0x341] = 1;
            ((u8**)(p + 0x2ac))[p[0x32c]][0xb0] = 1;
        }
        if (p[0x32d]) {
            p[0x341] = 1;
            ((u8**)(p + 0x2fc))[p[0x32e]][0xb0] = 1;
        }
        *(s16*)(p + 0xa9c) = fn_8005887C(0xc3);
        p[0xa76] = 0x2b;
    }
}

extern "C" u8 lbl_802FEE38[4];
#pragma use_lmw_stmw off
extern "C" void fn_800E6770(u8* p) {
    int i;
    int j;
    int count;
    u8 bits;
    u8 mask;
    p[0x319] = 0;
    p[0x31a] = 0;
    for (i = 0; i < 4; i++) {
        if (*(u32*)(lbl_802B7CA0 + 0x3448) & (1 << i)) {
            count = 0;
            (*(u8**)(p + i * 4 + 0x20c))[0xb0] = 1;
            (*(u8**)(p + i * 4 + 0x21c))[0xb0] = 1;
            (*(J2DPane**)(p + i * 4 + 0x22c))->setAnimation(*(J2DAnmTransform**)(p + 0x30c));
            (*(J2DPane**)(p + i * 4 + 0x27c))->setAnimation(*(J2DAnmTransform**)(p + 0x30c));
            (*(J2DPane**)(p + i * 4 + 0x2bc))->setAnimation(*(J2DAnmTransform**)(p + 0x30c));
            bits = lbl_802FEE38[i];
            mask = 1;
            for (j = 0; j < 3; j++) {
                if (bits & mask) {
                    count++;
                    (*(u8**)(p + i * 12 + j * 4 + 0x23c))[0xb0] = 1;
                    p[0x31a] = 1;
                }
                mask = (u8)(mask * 2);
            }
            if (((u8*)lbl_802BB0FC)[i * 0x4c + 0x1e4] == 3) {
                p[0x32a] = i;
                p[0x329] = 1;
                for (j = 0; j < 3; j++) {
                    (*(J2DPane**)(p + i * 12 + j * 4 + 0x23c))->setAnimation(*(J2DAnmColor**)(p + 0x338));
                }
            }
            mask = 8;
            for (j = 0; j < 2; j++) {
                if (bits & mask) {
                    count++;
                    (*(u8**)(p + i * 8 + j * 4 + 0x28c))[0xb0] = 1;
                    p[0x31a] = 1;
                }
                mask = (u8)(mask * 2);
            }
            if (((u8*)lbl_802BB0FC)[i * 0x4c + 0x1e6] == 2) {
                p[0x32c] = i;
                p[0x32b] = 1;
                for (j = 0; j < 2; j++) {
                    (*(J2DPane**)(p + i * 8 + j * 4 + 0x28c))->setAnimation(*(J2DAnmColor**)(p + 0x338));
                }
            }
            mask = 0x20;
            for (j = 0; j < 3; j++) {
                if (bits & mask) {
                    count++;
                    (*(u8**)(p + i * 12 + j * 4 + 0x2cc))[0xb0] = 1;
                    p[0x31a] = 1;
                }
                mask = (u8)(mask * 2);
            }
            if (((u8*)lbl_802BB0FC)[i * 0x4c + 0x1e7] == 3) {
                p[0x32e] = i;
                p[0x32d] = 1;
                for (j = 0; j < 3; j++) {
                    (*(J2DPane**)(p + i * 12 + j * 4 + 0x2cc))->setAnimation(*(J2DAnmColor**)(p + 0x338));
                }
            }
            if (p[0x319] < count) {
                p[0x319] = count;
            }
        }
    }
    if (p[0x31a] != 0) {
        fn_8002F358(0xb8, 0);
    }
}
extern "C" void fn_800E6A4C(void* param_1) {
    if (*(u16*)((u8*)param_1 + 0xa9c) != 0) {
        *(u16*)((u8*)param_1 + 0xa9c) = *(u16*)((u8*)param_1 + 0xa9c) - 1;
        return;
    }
    *(u16*)((u8*)param_1 + 0xa9c) = 10;
    *(u8*)((u8*)param_1 + 0xb11) = 2;
    *(u8*)((u8*)param_1 + 0xa76) = 0x2a;
}

extern "C" void fn_800E6A80(u8* p) {
    if (*(u16*)(p + 0xa9c) != 0) {
        *(u16*)(p + 0xa9c) = *(u16*)(p + 0xa9c) - 1;
    } else if (fn_800EE044() != 0) {
        fn_8002F358(0xa5, 0);
        p[0xb11] = 1;
        p[0xa76] = 0x2c;
    }
}

extern "C" void fn_800E6AE8(u8* p) {
    if (*(s16*)(p + 0xb12) == 0) {
        fn_8002F358(0x9c, 0);
    }
    s32 a = fn_800EC744(p, *(s16*)(p + 0xb12), ((u8*)lbl_802C57D4)[0x10], lbl_80301058, *(f32*)((u8*)lbl_802C57D4 + 0xc), 0, 1);
    s32 b = fn_800EC85C(p, *(s16*)(p + 0xb12), ((u8*)lbl_802C57D4)[0x38], lbl_80301058, *(f32*)((u8*)lbl_802C57D4 + 0x34), 0, 1);
    *(s16*)(p + 0xb12) = *(s16*)(p + 0xb12) + 1;
    if (a == 1 && b == 1) {
        *(s16*)(p + 0xb12) = 0;
        p[0x341] = 0;
        *(u32*)((u8*)lbl_802BB0FC + 0x100) |= 0x20;
        p[0xa76] = 0;
    }
}

extern "C" void fn_800E6BC4(u8* p) {
    int a = fn_800ECAEC(p, *(s16*)(p + 0xb12), ((u8*)lbl_802C57D4)[0x18], *(f32*)(lbl_802C57D4 + 0x14), 0.0f, 0, 0);
    u8* d = (u8*)lbl_802C57D4;
    s32 b = fn_800EC974(p, *(s16*)(p + 0xb12), d[0x10], 0, 0, *(f32*)(d + 0xc), 0.0f);
    s32 c = fn_800ED200(p, *(s16*)(p + 0xb12), d[0x10], 0, 0);
    ++*(s16*)(p + 0xb12);
    if (a == 1 && b == 1 && c == 1) {
        *(s16*)(p + 0xb12) = 0;
        (*(u8**)(p + 0x64))[0xb0] = 1;
        *(s32*)(p + 0x4cc) = 0;
        p[0x4d0] = 1;
        for (int i = 0; i < 4; ++i) {
            if (*(u32*)(lbl_802B7CA0 + 0x3448) & (1 << i))
                ((u8**)(p + 0x74))[i][0xb0] = 1;
        }
        *(u32*)(lbl_802BB0FC + 0x100) |= 0x40;
        p[0xa76] = 0;
    }
}

extern "C" void fn_800E6D44(void* param_1) {
    u8* p = (u8*)param_1;
    if (fn_800E6DA4(p) == 0) {
        NaviAudio_stopSe(2);
        fn_8002F358(0xca, 0);
        *(s16*)(p + 0xa9c) = *(s16*)(lbl_802C57D4 + 0x4a);
        p[0xa76] = 0x2f;
    }
}

#pragma use_lmw_stmw off
extern "C" s32 fn_800E6DA4(void* self) {
    s32 fn_8002192C(void*);
    int i;
    s32 active;
    u8* p = (u8*)self;
    void** table = (void**)&lbl_80289AE0;
    if (p[0xa9a]) {
        p[0xa9a]--;
        return 1;
    }
    if (!p[0x855]) {
        fn_8002F358(0xee, 0);
        p[0x855] = 1;
    }
    active = 0;
    for (i = 0; i < 4; i++) {
        if (p[0xa78 + i] == 0xff || *(u16*)(p + i * 2 + 0xaae) == 0xffff) continue;
        if (*(u16*)(p + i * 2 + 0xaae) == 0) {
            if (fn_8002192C(lbl_802BB0FC) > 1) {
                (*(u8**)(p + i * 4 + 0xd4))[0xb0] = 1;
                (*(RankPicture**)(p + i * 4 + 0xd4))->changeTexture(fn_800EE0F0(p, ((void**)(table + 0x9b0 / 4))[p[0xa78 + i]]), 0);
                if (p[0xa78 + i] == 0) {
                    (*(J2DPane**)(p + i * 4 + 0xd4))->setAnimation(*(J2DAnmTevRegKey**)(p + 0xe4));
                    p[0xec] = 1;
                } else {
                    (*(RankPicture**)(p + i * 4 + 0xa18))->setWhite(((u32*)(table + 0xab0 / 4))[i]);
                    if (i == fn_80021994(lbl_802BB0FC)) {
                        (*(RankPicture**)(p + i * 4 + 0x3f8))->changeTexture(fn_800EE0F0(p, ((void**)(table + 0xf58 / 4))[i]), 0);
                    } else {
                        (*(RankPicture**)(p + i * 4 + 0x3f8))->changeTexture(fn_800EE0F0(p, ((void**)(table + 0xe68 / 4))[i]), 0);
                    }
                }
            }
            if (p[0xa78 + i] == 0) {
                (*(J2DPane**)(p + i * 4 + 0x74))->setAnimation(*(J2DAnmTransform**)(p + 0xf0));
                for (int j = 0; j < 5; j++) {
                    (*(J2DPane**)(p + i * 20 + j * 4 + 0x84))->setAnimation(*(J2DAnmTevRegKey**)(p + 0xe4));
                }
                p[0xec] = 1;
            }
            *(u16*)(p + i * 2 + 0xaae) = 0xffff;
        } else {
            fn_800E702C(p, i);
            fn_800E73E4(p, i);
            active = 1;
        }
    }
    p[0xa9a] = lbl_802C57D4[0x4f];
    return active;
}
#pragma use_lmw_stmw reset

extern "C" f32* fn_80177B10(void* pane);
#pragma push
#pragma fp_contract off
extern "C" void fn_800E702C(u8* p, int i) {
    struct Gauge {
        u8 pad[0x3d8];
        J2DPane* top[4];
        J2DPane* bottom[4];
        u8 pad2[0xaa6 - 0x3f8];
        u16 goal[4], remaining[4], limit[4], value[4];
        u8 pad3[0xaec - 0xac6];
        f32 scale;
        u8 pad4[0x10];
        f32 step[4];
    };
    Gauge* g = (Gauge*)p;
    f32 topY, bottomY;
    f32 delta;
    if (g->value[i] + (int)g->step[i] > g->limit[i])
        delta = g->limit[i] - g->value[i];
    else
        delta = g->step[i];
    if (g->value[i] != g->goal[i]) {
        g->value[i] += (int)delta;
        g->remaining[i] -= (int)delta;
    }
    topY = fn_80177B10(g->top[i])[1] - g->scale * delta;
    f32 topX = fn_80177B10(g->top[i])[0];
    g->top[i]->move(topX, topY);
    bottomY = g->scale * delta + fn_80177B10(g->bottom[i])[1];
    f32 bottomX = fn_80177B10(g->bottom[i])[0];
    g->bottom[i]->move(bottomX, bottomY);
    f32* box = (f32*)g->top[i];
    g->top[i]->resize(box[10] - box[8], g->scale * delta + (box[11] - box[9]));
}
#pragma pop
extern "C" void fn_800E71CC(u8* p) {
    if (*(u16*)(p + 0xa9c) != 0) {
        *(u16*)(p + 0xa9c) = *(u16*)(p + 0xa9c) - 1;
        return;
    }
    *(u32*)(lbl_802BB0FC + 0x100) |= 0x100000;
    *(u32*)(lbl_802BB0FC + 0x100) &= 0xFFFFF87F;
    *(u8*)(p + 0xa4c) = 1;
    *(u8*)(p + 0xa76) = 0;
}

extern "C" void fn_800E7214(u8* p) {
    if (p[0xec] != 0) {
        *(s32*)(p + 0xe8) += 1;
        if (*(s16*)(*(u8**)(p + 0xe4) + 6) <= *(s32*)(p + 0xe8)) {
            *(s32*)(p + 0xe8) -= *(s16*)(*(u8**)(p + 0xe4) + 6);
        }
        *(f32*)(*(u8**)(p + 0xe4) + 8) = (f32)*(s32*)(p + 0xe8);
        *(s32*)(p + 0xf4) += 1;
        if (*(s16*)(*(u8**)(p + 0xf0) + 6) <= *(s32*)(p + 0xf4)) {
            *(s32*)(p + 0xf4) -= *(s16*)(*(u8**)(p + 0xf0) + 6);
        }
        *(f32*)(*(u8**)(p + 0xf0) + 8) = (f32)*(s32*)(p + 0xf4);
        fn_8017A4F8(*(void**)(p + 0xc));
    }
}

extern "C" void fn_800E72E4(u8* p) {
    if (p[0x4c4] != 0) {
        ((NaviAnmPlayer*)(p + 0x4bc))->play();
        fn_8017A4F8(*(void**)(p + 0x14));
    }
}

extern "C" void fn_800E7364(u8* p) {
    if (p[0x4d0] != 0) {
        ((NaviAnmPlayer*)(p + 0x4c8))->play();
        fn_8017A4F8(*(void**)(p + 0x14));
    }
}

#pragma push
#pragma opt_lifetimes off
#pragma use_lmw_stmw off
extern "C" void fn_800E73E4(u8* p, int row) {
    u16 score = ((u16*)(p + 0xabe))[row];
    int value;
    ((NaviJ2DPictureEx* (*)[5])(p + 0x84))[row][0]->changeTexture(fn_800EE0F0(p, lbl_8028A3A8[score / 10000 % 10]), 0);
    value = score % 10000;
    ((NaviJ2DPictureEx* (*)[5])(p + 0x84))[row][1]->changeTexture(fn_800EE0F0(p, lbl_8028A3A8[value / 1000]), 0);
    value %= 1000;
    ((NaviJ2DPictureEx* (*)[5])(p + 0x84))[row][2]->changeTexture(fn_800EE0F0(p, lbl_8028A3A8[value / 100]), 0);
    value %= 100;
    ((NaviJ2DPictureEx* (*)[5])(p + 0x84))[row][3]->changeTexture(fn_800EE0F0(p, lbl_8028A3A8[value / 10]), 0);
    ((NaviJ2DPictureEx* (*)[5])(p + 0x84))[row][4]->changeTexture(fn_800EE0F0(p, lbl_8028A3A8[value % 10]), 0);
    for (int i = 0; i < 4; i++) {
        ((u8* (*)[5])(p + 0x84))[row][i][0xb0] = 1;
    }
    int remaining = score;
    int divisor = 10000;
    for (int i = 0; i < 4; i++) {
        if (remaining / divisor) break;
        (*(u8**)(p + row * 20 + i * 4 + 0x84))[0xb0] = 0;
        remaining %= 10000;
        divisor /= 10;
    }
}
#pragma use_lmw_stmw reset
#pragma pop

extern f32 lbl_8030106C;
extern "C" void fn_800E7724(u8* p) {
    f32 pos[3];
    u8* pane = *(u8**)(p + 0x564);
    f32* origin = fn_80177B10(pane);
    f32 Width = (*(f32*)(pane + 0x28) - *(f32*)(pane + 0x20));
    f32 halfWidth = Width * lbl_8030106C;
    f32 x = origin[0] + halfWidth - lbl_803010EC;
    pane = *(u8**)(p + 0x564);
    origin = fn_80177B10(pane);
    f32 Height = (*(f32*)(pane + 0x2c) - *(f32*)(pane + 0x24));
    f32 halfHeight = Height * lbl_8030106C;
    pos[1] = origin[1] + halfHeight - lbl_803010F0;
    pos[0] = x;
    pos[2] = lbl_80301058;
    if (g_dPa_control) {
        dPa_control_set(g_dPa_control, 8, 0x74, pos, 0, 0, 0xff, 0, 0, 0, 0);
    }
    if (g_dPa_control) {
        dPa_control_set(g_dPa_control, 8, 0x75, pos, 0, 0, 0xff, 0, 0, 0, 0);
    }
    if (g_dPa_control) {
        dPa_control_set(g_dPa_control, 8, 0x76, pos, 0, 0, 0xff, 0, 0, 0, 0);
    }
}

extern "C" void fn_800E7888(u8* p) {
    f32 v[3];
    u8* pane = *(u8**)(p + 0x4ec);
    f32* c = fn_80177B10(pane);
    f32 w = *(f32*)(pane + 0x28) - *(f32*)(pane + 0x20);
    f32 halfW = w * lbl_8030106C;
    f32 x = (c[0] + halfW) - lbl_803010EC;
    pane = *(u8**)(p + 0x4ec);
    c = fn_80177B10(pane);
    f32 h = *(f32*)(pane + 0x2c) - *(f32*)(pane + 0x24);
    f32 halfH = h * lbl_8030106C;
    f32 y = (c[1] + halfH) - lbl_803010F0;
    v[0] = x;
    v[1] = y;
    v[2] = lbl_80301058;
    if (g_dPa_control != 0) {
        dPa_control_set(g_dPa_control, 8, 0x4e, v, 0, 0, 0xff, 0, 0, 0, 0);
    }
    if (g_dPa_control != 0) {
        dPa_control_set(g_dPa_control, 8, 0x4f, v, 0, 0, 0xff, 0, 0, 0, 0);
    }
    if (g_dPa_control != 0) {
        dPa_control_set(g_dPa_control, 8, 0x50, v, 0, 0, 0xff, 0, 0, 0, 0);
    }
}

extern "C" void fn_800E79EC(u8* p) {
    if (*(u16*)(p + 0xa9c) != 0) {
        *(u16*)(p + 0xa9c) = *(u16*)(p + 0xa9c) - 1;
    } else {
        fn_8002F358(0xf2, 0);
        *(u8*)(*(u8**)(p + 0x564) + 0xb0) = 1;
        *(u16*)(p + 0xa9c) = (u8)lbl_802C57D4[0x64];
        p[0xa76] = 0x21;
    }
}

extern "C" void fn_800E7A5C(u8* p) {
    if (*(u16*)(p + 0xa9c) != 0) {
        *(u16*)(p + 0xa9c) = *(u16*)(p + 0xa9c) - 1;
    } else {
        fn_8002F358(0xf3, 0);
        p[0x4f4] = 0;
        *(u16*)(p + 0xa9c) = *(s16*)(lbl_802C57D4 + 0x60);
        p[0xa76] = 0x22;
    }
}

extern "C" void fn_800E7AC8(u8* p)
{
    s16 n;
    (*(u16*)(p + 0xa9c))--;
    p[0x574]++;
    n = *(s16*)(*(u8**)(p + 0x570) + 6);
    if ((s16)p[0x574] >= n) {
        p[0x574] -= n;
    }
    *(f32*)(*(u8**)(p + 0x570) + 8) = p[0x574];
    fn_8017A4F8(*(void**)(p + 0x1c));
    if (*(u16*)(p + 0xa9c) == 0) {
        *(u8*)(*(u8**)(p + 0x564) + 0xb0) = 0;
        *(u16*)(p + 0xa9c) = 0x1e;
        p[0xa76] = 0x23;
    }
}

extern "C" void fn_800E7B7C(void* param_1) {
    if (*(u16*)((u8*)param_1 + 0xa9c) != 0) {
        *(u16*)((u8*)param_1 + 0xa9c) = *(u16*)((u8*)param_1 + 0xa9c) - 1;
        return;
    }
    *(u8*)((u8*)param_1 + 0xa76) = 0;
    *(u32*)(lbl_802BB0FC + 0x100) |= 0x10;
}

extern "C" void fn_800E7BB4(u8* p) {
    if (*(u16*)(p + 0xa9c) != 0) {
        *(u16*)(p + 0xa9c) = *(u16*)(p + 0xa9c) - 1;
    } else {
        fn_8002F358(0xf2, 0);
        *(u8*)(*(u8**)(p + 0x4ec) + 0xb0) = 1;
        *(u16*)(p + 0xa9c) = (u8)lbl_802C57D4[0x64];
        p[0xa76] = 0x25;
    }
}

extern "C" void fn_800E7C24(u8* p) {
    if (*(u16*)(p + 0xa9c) != 0) {
        *(u16*)(p + 0xa9c) = *(u16*)(p + 0xa9c) - 1;
    } else {
        fn_8002F358(0xf3, 0);
        p[0x4f4] = 0;
        *(u16*)(p + 0xa9c) = *(s16*)(lbl_802C57D4 + 0x62);
        p[0xa76] = 0x26;
    }
}

extern "C" void fn_800E7C90(u8* p) {
    *(u16*)(p + 0xa9c) = *(u16*)(p + 0xa9c) - 1;
    p[0x4f4]++;
    u16 n = *(u16*)(*(u8**)(p + 0x4f0) + 6);
    if (p[0x4f4] >= (s16)n) {
        p[0x4f4] -= n;
    }
    *(f32*)(*(u8**)(p + 0x4f0) + 8) = p[0x4f4];
    fn_8017A4F8(*(void**)(p + 0x14));
    if (*(u16*)(p + 0xa9c) == 0) {
        (*(u8**)(p + 0x4ec))[0xb0] = 0;
        *(u16*)(p + 0xa9c) = 0x1e;
        p[0xa76] = 0x27;
    }
}

extern "C" void fn_800E7D44(void* p) {
    if (*(u16*)((u8*)p + 0xa9c) != 0) {
        *(u16*)((u8*)p + 0xa9c) = *(u16*)((u8*)p + 0xa9c) - 1;
        return;
    }
    *(u8*)((u8*)p + 0xa76) = 0;
    *(u32*)(lbl_802BB0FC + 0x100) |= 0x8000;
}

extern "C" void fn_800E7D7C(u8* p) {
    s32 m = fn_80030390(*(u8*)((u8*)lbl_802B7CA0 + 0x1419));
    s32 bit = (*(u32*)((u8*)lbl_802BB0FC + 0x40) >> 1) & 1;
    s32 r = fn_8002192C();
    u8* t = (u8*)lbl_802B7CA0 + (bit + ((__cntlzw(1 - r) >> 4) & 0xfffffffe)) * 0xc + *(u8*)((u8*)lbl_802B7CA0 + 0x1419);
    p[0x4e9] = t[0x3bc];
    if (p[0xb15] != 0) {
        (*(u8**)(p + 0x5c8))[0xb0] = 1;
        (*(u8**)(p + 0x5cc))[0xb0] = 1;
    }
    if (bit == 1 || m == 0xb) {
        (*(u8**)(p + 0x5c8))[0xb0] = 0;
        (*(u8**)(p + 0x5cc))[0xb0] = 0;
        (*(u8**)(p + 0x5d0))[0xb0] = 0;
    }
}

extern "C" void fn_800E7E60(u8* p) {
    void* a;
    void* b;
    if (p[0xb49] == 1) {
        *(u8*)(*(u8**)(p + 0x9d8) + 0xb0) = 0;
    } else {
        *(u8*)(*(u8**)(p + 0x9d8) + 0xb0) = 1;
    }
    a = ((VObj_800E7E60*)*(u8**)(p + 0x24))->v13(0x72730000, 0x636f, 0x72736531);
    b = ((VObj_800E7E60*)*(u8**)(p + 0x24))->v13(0x72730000, 0x636f, 0x72736532);
    a = J2DTextBox_getStringPtr(a);
    b = J2DTextBox_getStringPtr(b);
    s32 n = fn_80030390(lbl_802B7CA0[0x1419]);
    fn_801E41AC(a, lbl_8028B50C, n + 1);
    fn_801E6768(b, (char*)a);
}

extern "C" void fn_800E8640(u8* p) {
    if (p[0x854] != 0) {
        *(s32*)(p + 0x848) = *(s32*)(p + 0x848) + 1;
        u8* a = *(u8**)(p + 0x844);
        s32 n = *(s32*)(p + 0x848);
        if (n >= *(s16*)(a + 6)) {
            *(s32*)(p + 0x848) = n - *(s16*)(a + 6);
        }
        *(f32*)(*(u8**)(p + 0x844) + 8) = (f32)*(s32*)(p + 0x848);
        *(s32*)(p + 0x850) = *(s32*)(p + 0x850) + 1;
        u8* b = *(u8**)(p + 0x84c);
        s32 m = *(s32*)(p + 0x850);
        if (m >= *(s16*)(b + 6)) {
            *(s32*)(p + 0x850) = m - *(s16*)(b + 6);
        }
        *(f32*)(*(u8**)(p + 0x84c) + 8) = (f32)*(s32*)(p + 0x850);
        fn_8017A4F8(*(void**)(p + 0x1c));
    }
}

extern u32 lbl_802FC710;
extern "C" void fn_800E87EC(u8* p);
extern "C" void fn_800E88D0(u8* p);
extern "C" void fn_800E8710(u8* p) {
    if (p[0x5dc] != 0) {
        if (*(u16*)(p + 0x5de) != 0) {
            *(u16*)(p + 0x5de) = *(u16*)(p + 0x5de) - 1;
            return;
        }
        fn_800E87EC(p);
        *(s32*)(p + 0x5d8) = *(s32*)(p + 0x5d8) + 1;
        if (*(s32*)(p + 0x5d8) >= *(s16*)(*(u8**)(p + 0x5d4) + 6)) {
            fn_800E88D0(p);
            *(s32*)(p + 0x5d8) = 0;
            lbl_802FC710 = lbl_802FC710 * 0x19660d + 0x3c6ef35f;
            *(u16*)(p + 0x5de) = ((lbl_802FC710 & 3) + 1) * 0x1e;
        }
        *(f32*)(*(u8**)(p + 0x5d4) + 8) = (f32)*(s32*)(p + 0x5d8);
        fn_8017A4F8(*(void**)(p + 0x1c));
    }
}

extern "C" void fn_800E87EC(u8* p) {
    f32 v[3];
    int r;
    if (p[0x5dd] == 0) {
        v[2] = lbl_80301058;
        if (*(u8*)(*(u8**)(p + 0x5a0) + 0xb0) != 0) {
            v[0] = (*(f32*)(p + 0x5ac) + fn_80177B10(*(void**)(p + 0x5a0))[0]) - lbl_803010EC;
            v[1] = (*(f32*)(p + 0x5b0) + fn_80177B10(*(void**)(p + 0x5a0))[1]) - lbl_803010F0;
            if (g_dPa_control != 0) {
                r = dPa_control_set(g_dPa_control, 8, 0x14, v, 0, 0, 0xff, 0, 0, 0, 0);
            } else {
                r = 0;
            }
            *(int*)(p + 0xb34) = r;
        } else {
            *(int*)(p + 0xb34) = 0;
        }
        p[0x5dd] = 1;
    }
}

extern "C" void fn_800E88D0(u8* p) {
    u8* obj = *(u8**)(p + 0xb34);
    if (obj != nullptr) {
        *(u32*)(obj + 0xf4) |= 1;
        *(s32*)(obj + 0x24) = 1;
    }
    *(u8*)(p + 0x5dd) = 0;
}

extern "C" int fn_800ED200(void*, s16, u8, int, int);
extern "C" int fn_800ED308(void*, s16, u8, int, int);
extern "C" int fn_800ECAEC(void*, s16, u8, f32, f32, int, int);
extern "C" void fn_800E9128(u8*);
extern "C" void fn_800E88FC(u8* p) {
    int a = fn_800ED200(p, *(s16*)(p + 0xb12), ((u8*)lbl_802C57D4)[0x45], 0, 1);
    int b = fn_800ED308(p, *(s16*)(p + 0xb12), ((u8*)lbl_802C57D4)[0x45], 0, 0);
    int c = fn_800ECAEC(p, *(s16*)(p + 0xb12), ((u8*)lbl_802C57D4)[0x18], *(f32*)(lbl_802C57D4 + 0x14), lbl_80301058, 0, 0);
    (*(s16*)(p + 0xb12))++;
    if (a == 1 && b == 1 && c == 1) {
        *(s16*)(p + 0xb12) = 0;
        if ((*(u8**)(p + 0x4a4))[0xb0]) {
            *(int*)(p + 0x4c0) = 0;
            p[0x4c4] = 1;
        } else {
            p[0x4d0] = 0;
        }
        p[0xb14] = ((u8*)lbl_802C57D4)[0x8c];
        fn_800E9128(p);
        p[0xa76] = 0x31;
    }
}

extern "C" void fn_800E8A08(u8* p) {
    if (p[0xb14] != 0) {
        p[0xb14]--;
    } else if (*(u32*)(lbl_802BB0FC + 0x100) & 1) {
        fn_800E927C(p);
        p[0xb14] = 0x3c;
        p[0xa76] = 0x32;
    }
}

extern "C" void fn_800E8A70(void* param_1) {
    u8* p = (u8*)param_1;
    u8 v = p[0xb14];
    if (v != 0) {
        p[0xb14] = v - 1;
        return;
    }
    *(u32*)(lbl_802BB0FC + 0x100) |= 0x1000;
    *(u32*)(lbl_802BB0FC + 0xf8) |= 0x80000000;
    p[0xa76] = 0;
}

extern "C" void fn_800E8AB4(u8* p) {
    u8 v = p[0xb14];
    if (v != 0) {
        p[0xb14] = v - 1;
    } else if (fn_800EE044() != 0) {
        fn_8002F358(0xa5, 0);
        p[0xb11] = 1;
        p[0xb14] = 0xe;
        p[0xa76] = 0x34;
    }
}

extern "C" void fn_800E8B24(u8* p) {
    if (p[0xb14] != 0) {
        p[0xb14]--;
    } else {
        p[0x4c4] = 0;
        p[0xa76] = 0x35;
    }
}

extern "C" void fn_800E8B50(u8* p) {
    s32 fn_8002192C(void*);
    if (*(s16*)(p + 0xb12) == 0) {
        fn_8002F358(0x9c, 0);
    }
    int a = fn_800EC974(p, *(s16*)(p + 0xb12) - ((u8*)lbl_802C57D4)[0x44], ((u8*)lbl_802C57D4)[0x10], 0, 1, lbl_80301058, *(f32*)(lbl_802C57D4 + 0xc));
    int b = fn_800ED308(p, *(s16*)(p + 0xb12) - ((u8*)lbl_802C57D4)[0x44], ((u8*)lbl_802C57D4)[0x18], 0, 1);
    int c = fn_800ECAEC(p, *(s16*)(p + 0xb12), ((u8*)lbl_802C57D4)[0x18], lbl_80301058, *(f32*)(lbl_802C57D4 + 0x14), 0, 1);
    int d;
    int e;
    if (fn_8002192C(lbl_802BB0FC) == 1 || fn_80021994(lbl_802BB0FC) != -1) {
        d = 1;
        e = 1;
    } else {
        d = fn_800ECC04(p, *(s16*)(p + 0xb12), ((u8*)lbl_802C57D4)[0x18], 0, 1, lbl_80301058, *(f32*)(lbl_802C57D4 + 0x1c));
        e = fn_800ED4DC(p, *(s16*)(p + 0xb12), ((u8*)lbl_802C57D4)[0x18], 0, 1);
    }
    (*(s16*)(p + 0xb12))++;
    if (a == 1 && b == 1 && c == 1 && d == 1 && e == 1) {
        *(s16*)(p + 0xb12) = 0;
        if (fn_8002192C(lbl_802BB0FC) != 1 && fn_80021994(lbl_802BB0FC) == -1) {
            p[0xec] = 0;
        }
        p[0xa4c] = 0;
        (*(u8**)(p + 0x34))[0xb0] = 0;
        (*(u8**)(p + 0x44))[0xb0] = 0;
        *(u32*)(lbl_802BB0FC + 0x100) |= 2;
        p[0xa76] = 0;
    }
}

extern "C" void fn_800E8D40(u8* p) {
    s32 fn_8002192C(void*);
    if (*(s16*)(p + 0xb12) == 0) {
        fn_8002F358(0x9c, 0);
    }
    int a = fn_800EC974(p, *(s16*)(p + 0xb12) - ((u8*)lbl_802C57D4)[0x44], ((u8*)lbl_802C57D4)[0x10], 0, 1, lbl_80301058, *(f32*)(lbl_802C57D4 + 0xc));
    int b = fn_800ED200(p, *(s16*)(p + 0xb12) - ((u8*)lbl_802C57D4)[0x44], ((u8*)lbl_802C57D4)[0x18], 0, 1);
    int c = fn_800ECAEC(p, *(s16*)(p + 0xb12), ((u8*)lbl_802C57D4)[0x18], lbl_80301058, *(f32*)(lbl_802C57D4 + 0x14), 0, 1);
    int d;
    int e;
    if (fn_8002192C(lbl_802BB0FC) == 1 || fn_80021994(lbl_802BB0FC) != -1) {
        d = 1;
        e = 1;
    } else {
        d = fn_800ECC04(p, *(s16*)(p + 0xb12), ((u8*)lbl_802C57D4)[0x18], 0, 1, lbl_80301058, *(f32*)(lbl_802C57D4 + 0x1c));
        e = fn_800ED4DC(p, *(s16*)(p + 0xb12), ((u8*)lbl_802C57D4)[0x18], 0, 1);
    }
    (*(s16*)(p + 0xb12))++;
    if (a == 1 && b == 1 && c == 1 && d == 1 && e == 1) {
        *(s16*)(p + 0xb12) = 0;
        (*(u8**)(p + 0x34))[0xb0] = 0;
        (*(u8**)(p + 0x44))[0xb0] = 0;
        p[0xa76] = 0;
    }
}

extern u16 lbl_802FD83C[4];
extern u16 lbl_802FD844[4];
extern u16 lbl_802FD84C[4];
extern u16 lbl_802FD854[4];
extern "C" void fn_800E8EE4(u8* p) {
    s32 fn_8002192C(void*);
    fn_8002F358(0x80, 0);
    f32 offset = 0.0f;
    if (fn_8002192C(lbl_802BB0FC) <= 1) {
        offset = *(f32*)(lbl_802C57D4 + 0x70);
    }
    f32 pos[3];
    pos[0] = -304.0f + offset;
    pos[1] = -224.0f;
    pos[2] = 0.0f;
    u16 id = lbl_802FD83C[p[0x4e8]];
    if (g_dPa_control) {
        dPa_control_set(g_dPa_control, 8, id, pos, 0, 0, 0xff, 0, 0, 0, 0);
    }
    id = lbl_802FD844[p[0x4e8]];
    if (g_dPa_control) {
        dPa_control_set(g_dPa_control, 8, id, pos, 0, 0, 0xff, 0, 0, 0, 0);
    }
    id = lbl_802FD84C[p[0x4e8]];
    if (g_dPa_control) {
        dPa_control_set(g_dPa_control, 8, id, pos, 0, 0, 0xff, 0, 0, 0, 0);
    }
    id = lbl_802FD854[p[0x4e8]];
    if (g_dPa_control) {
        dPa_control_set(g_dPa_control, 8, id, pos, 0, 0, 0xff, 0, 0, 0, 0);
    }
    p[0xb14] = 0x19;
    p[0xa76] = 0x37;
}

extern "C" void fn_800E927C(u8* p);
extern "C" s32 fn_800EE044(void);
extern "C" void fn_800E9098(u8* p) {
    if (p[0xb14] != 0) {
        p[0xb14]--;
        return;
    }
    if (p[0x4e9] != 0) {
        u8 idx = p[0x4e9];
        *(u8*)(*(u8**)(p + 0x4a8 + idx * 4) + 0xb0) = 0;
    }
    *(u8*)(*(u8**)(p + 0x4a4) + 0xb0) = 1;
    *(u8*)(*(u8**)(p + 0x4b8) + 0xb0) = 1;
    p[0x4c4] = 1;
    *(u32*)(p + 0x4c0) = 0;
    *(u8*)(*(u8**)(p + 0x4ac + p[0x4e8] * 4) + 0xb0) = 1;
    p[0x4d0] = 1;
    *(u32*)(p + 0x4cc) = 0;
    *(u32*)(lbl_802BB0FC + 0x100) |= 0x2000;
    p[0xa76] = 0;
}

extern "C" s32 fn_80021994(void*);
extern u16 lbl_802FD85C[4];
extern "C" void fn_800E9128(u8* p) {
    f32 v[3];
    int r;
    int i;
    fn_8002F358(0xd2, 0);
    v[0] = *(f32*)(lbl_802C57D4 + 0x84);
    v[1] = *(f32*)(lbl_802C57D4 + 0x88);
    v[2] = lbl_80301058;
    if (g_dPa_control != 0) {
        r = dPa_control_set(g_dPa_control, 8, 0x65, v, 0, 0, 0xff, 0, 0, 0, 0);
    } else {
        r = 0;
    }
    *(int*)(p + 0xb18) = r;
    for (i = 0; i < 4; i++) {
        if (p[0xa78 + i] != 0) {
            *(int*)(p + 0xb1c + i * 4) = 0;
        } else {
            s32 id;
            if (i == fn_80021994(lbl_802BB0FC)) {
                id = lbl_802FD85C[0];
            } else {
                id = lbl_802FD85C[i];
            }
            if (g_dPa_control != 0) {
                r = dPa_control_set(g_dPa_control, 8, id, v, 0, 0, 0xff, 0, 0, 0, 0);
            } else {
                r = 0;
            }
            *(int*)(p + 0xb1c + i * 4) = r;
        }
    }
}

extern "C" void fn_800E927C(u8* p) {
    u32** slot = (u32**)(p + 0xb18);
    u32* obj;
    s32 i;
    for (i = 0; i < 2; i++) {
        obj = slot[i];
        if (obj != 0) {
            obj[0xf4 / 4] |= 1;
            obj[0x24 / 4] = 1;
            slot[i] = 0;
        }
    }
    slot += 2;
    for (i = 0; i < 3; i++) {
        obj = slot[i];
        if (obj != 0) {
            obj[0xf4 / 4] |= 1;
            obj[0x24 / 4] = 1;
            slot[i] = 0;
        }
    }
}

extern "C" void fn_800E932C(u8* p) {
    u32* flags = (u32*)(lbl_802BB0FC + 0x100);
    if (*flags & 0x40000000) {
        *flags &= ~0x40000000;
        if (!p[0x43c]) {
            fn_8002F358(0xb9, 0);
            f32 pos[3];
            f32 zero = 0.0f;
            pos[0] = *(f32*)(lbl_802C57D4 + 0x84);
            pos[1] = zero;
            pos[2] = zero;
            if (g_dPa_control) {
                dPa_control_set(g_dPa_control, 8, 0x6a, pos, 0, 0, 0xff, 0, 0, 0, 0);
            }
            if (g_dPa_control) {
                dPa_control_set(g_dPa_control, 8, 0x6b, pos, 0, 0, 0xff, 0, 0, 0, 0);
            }
            if (g_dPa_control) {
                dPa_control_set(g_dPa_control, 8, 0x6c, pos, 0, 0, 0xff, 0, 0, 0, 0);
            }
            p[0x43c] = 1;
        }
    }
}

extern "C" void fn_800E96B8(u8*);
#pragma opt_propagation off
#pragma use_lmw_stmw off
extern "C" void fn_800E9460(u8* p) {
    struct Scores { u8 pad[0x414]; u16 value; };
    int count;
    u8* save = (u8*)lbl_802B7CA0;
    u8* player = p + p[0xa6c] * 2;
    p[0xa6a] = NaviSave_getRankingPlace(save, p[0xb49], save[0x1419], *(u16*)(player + 0xa7c));
    if ((s8)p[0xa6a] == -1) {
        p[0xa6a] = 10;
    }
    fn_800E96B8(p);
    p[0xa06] = 5;
    int place = (s8)p[0xa6a];
    if (place > 9) {
        p[0xa4d] = 4;
        count = 7;
    } else if (place == 9) {
        (*(u8**)(p + 0x880))[0xb0] = 0;
        p[0xa4d] = 5;
        count = 6;
    } else {
        int start = place - 3;
        if (start < 0) p[0xa4d] = 0;
        else if (start > 14) p[0xa4d] = 4;
        else p[0xa4d] = start;
        count = 7;
    }
    p[0xa56] = 0;
    int prev = ((Scores*)(lbl_802B7CA0 + p[0xb49] * 0xf0 + save[0x1419] * 0x14))->value;
    for (int i = 1, j = 2; i < 10; j += 2, i++) {
        int score = ((Scores*)(lbl_802B7CA0 + p[0xb49] * 0xf0 + save[0x1419] * 0x14 + j))->value;
        if (score == prev) {
            p[0xa56 + i] = p[0xa55 + i];
        } else {
            prev = score;
            p[0xa56 + i] = i;
        }
    }
    int i;
    int rank = *(volatile s8*)(p + 0xa4d);
    for (i = 1; i < count; i++) {
        fn_800E7F50(p, i, rank, 1);
        rank++;
    }
}
#pragma use_lmw_stmw reset
#pragma opt_propagation reset

#pragma push
#pragma opt_propagation off
extern "C" void fn_800E96B8(u8* p) {
    s32 fn_8002192C(void*);
    struct Player { u8 pad[0xa7c]; u16 value; };
    struct LastPlace { u8 pad[0x426]; u16 score; u8 pad2[0x606 - 0x428]; u8 name[2]; };
    if ((s8)p[0xa6a] > 9) {
        Player* player = (Player*)(p + p[0xa6c] * 2);
        *(u16*)(p + 0xa6e) = player->value;
        u8* icons = (u8*)lbl_802BB0FC + 0x1e8;
        p[0xa70] = icons[p[0xa6c] * 0x4c];
        u8* colors = (u8*)lbl_802BB0FC + 0x1e9;
        p[0xa71] = colors[p[0xa6c] * 0x4c];
        p[0xa74] = 0xff;
        p[0xa75] = 0xff;
        if (p[0xb49] == 1) {
            if (p[0xa6c] == fn_80021994(lbl_802BB0FC)) {
                p[0xa72] = 5;
                s32 i;
                for (i = 0; i < 4; i++) {
                    if ((*(u32*)(lbl_802B7CA0 + 0x3448) & (1 << i)) && i != fn_80021994(lbl_802BB0FC)) {
                        break;
                    }
                }
                p[0xa70] = icons[i * 0x4c];
                p[0xa71] = colors[i * 0x4c];
            } else {
                p[0xa72] = p[0xa6c] + 1;
            }
            if (fn_80021994(lbl_802BB0FC) != -1) {
                p[0xa74] = *(s32*)(lbl_802BB0FC + 0x70);
            }
            p[0xa75] = fn_8002192C(lbl_802BB0FC);
        } else {
            p[0xa72] = p[0xa6c] + 1;
        }
        p[0xa73] = *(u32*)(lbl_802BB0FC + 0x40) & 2;
    } else {
        u8* save = (u8*)lbl_802B7CA0;
        u8* last;
        last = save + p[0xb49] * 0xf0;
        last += save[0x1419] * 0x14;
        *(u16*)(p + 0xa6e) = ((LastPlace*)last)->score;
        last = save + p[0xb49] * 0xf0;
        last += save[0x1419] * 0x14;
        p[0xa70] = ((LastPlace*)last)->name[0];
        last = save + p[0xb49] * 0xf0;
        last += save[0x1419] * 0x14;
        p[0xa71] = ((LastPlace*)last)->name[1];
        u8* flags = save + 0x7dd;
        p[0xa72] = flags[p[0xb49] * 0x78 + save[0x1419] * 0xa] & 0xf;
        p[0xa73] = (flags[p[0xb49] * 0x78 + save[0x1419] * 0xa] >> 4) & 0xf;
        u8* flags2 = save + 0x8cd;
        p[0xa74] = (flags2[save[0x1419] * 0xa] >> 4) & 0xf;
        p[0xa75] = flags2[save[0x1419] * 0xa] & 0xf;
    }
}

#pragma push
#pragma use_lmw_stmw off
extern "C" void fn_800E9904(u8* p) {
    struct Scores { u8 pad[0x414]; u16 value; };
    struct Pane { u8 pad[0x868]; u8* ptr; };
    struct Player { u8 pad[0xa7c]; u16 value; };
    int a = fn_800ED5AC(p, *(s16*)(p + 0xb12), ((u8*)lbl_802C57D4)[0x10], 0, 0, *(f32*)(((u8*)lbl_802C57D4) + 0xc), lbl_80301058);
    int b = fn_800ED6C4(p, *(s16*)(p + 0xb12), ((u8*)lbl_802C57D4)[0x18], 0, 0, *(f32*)(((u8*)lbl_802C57D4) + 0x14), lbl_80301058);
    ++*(s16*)(p + 0xb12);
    if (a == 1 && b == 1) {
        *(s16*)(p + 0xb12) = 0;
        (*(u8**)(p + 0x868))[0xb0] = 1;
        (*(u8**)(p + 0x884))[0xb0] = 1;
        *(int*)(p + 0xb2c) = 0;
        *(int*)(p + 0xb30) = 0;
        if ((s8)p[0xa6a] > 9) {
            fn_800E7F50(p, 8, (s8)p[0xa6a], 0);
            ((volatile Pane*)((u32*)p + p[0xa55]))->ptr[0xb0] = 0;
            p[0xa76] = 0x44;
            return;
        }
        u8* first = (u8*)lbl_802BB0FC + 0x1e8;
        u8 x, y;
        u8* second = (u8*)lbl_802BB0FC + 0x1e9;
        int player, other;
        x = first[p[0xa6c] * 0x4c];
        y = second[p[0xa6c] * 0x4c];
        u8 count = fn_8002192C();
        player = p[0xa6c];
        other = 0xff;
        if (p[0xb49] == 1) {
            if (fn_80021994(lbl_802BB0FC) != -1) other = *(int*)(lbl_802BB0FC + 0x70) & 0xff;
            if (player == fn_80021994(lbl_802BB0FC)) {
                player = 4;
                for (int i = 0; i < 4; ++i) {
                    if ((*(int*)(lbl_802B7CA0 + 0x3448) & (1 << i)) && i != fn_80021994(lbl_802BB0FC)) {
                        x = first[i * 0x4c];
                        y = second[i * 0x4c];
                        break;
                    }
                }
            }
        }
        u8 flags = player + 1;
        if (*(int*)(lbl_802BB0FC + 0x40) & 2) flags = (player + 1) | 0x10;
        u8* save = (u8*)lbl_802B7CA0;
        fn_800F0044(save, p[0xb49], save[0x1419], (s8)p[0xa6a],
                    ((volatile Player*)((u16*)p + p[0xa6c]))->value, x, y, flags, other, count);
        p[0xa56] = 0;
        int prev = ((Scores*)(lbl_802B7CA0 + p[0xb49] * 0xf0 + save[0x1419] * 0x14))->value;
        for (int i = 1, j = 2; i < 10; j += 2, i++) {
            int score = ((Scores*)(lbl_802B7CA0 + p[0xb49] * 0xf0 + save[0x1419] * 0x14 + j))->value;
            if (score == prev) {
                p[0xa56 + i] = p[0xa55 + i];
            } else {
                prev = score;
                p[0xa56 + i] = i;
            }
        }
        p[0xa77] = 0x3a;
        p[0xb14] = ((u8*)lbl_802C57D4)[0x81];
        p[0xa76] = 0x4e;
    }
}
#pragma pop

#pragma pop
extern "C" void fn_800E9C7C(u8* p) {
    struct Scores { u8 pad[0x414]; u16 value; };
    struct Player { u8 pad[0xa7c]; u16 value; };
    int n = (s8)p[0xa4d] - 1;
    if (n < 0 || n < (s8)p[0xa6b]) {
        dNavi_startSe(0xa7, 0);
        int i = p[0xa6c];
        u8* player = (u8*)lbl_802BB0FC + i * 0x4c;
        u8 b = *(volatile u8*)(player + 0x1e9);
        u8* save = (u8*)lbl_802B7CA0;
        fn_800F0044(save, p[0xb49], save[0x1419], (s8)p[0xa6a],
                    ((volatile Player*)(p + i * 2))->value, player[0x1e8], b, i + 1, 0xff, 0xff);
        p[0xa56] = 0;
        int prev = ((Scores*)(lbl_802B7CA0 + p[0xb49] * 0xf0 + save[0x1419] * 0x14))->value;
        for (int j = 2, i = 1; i < 10; i++, j += 2) {
            int score = ((Scores*)(lbl_802B7CA0 + p[0xb49] * 0xf0 + save[0x1419] * 0x14 + j))->value;
            if (score == prev) {
                p[0xa56 + i] = p[0xa55 + i];
            } else {
                prev = score;
                p[0xa56 + i] = i;
            }
        }
        p[0xa76] = 0x3a;
    } else {
        dNavi_startSe(0xa7, 0);
        p[0xa4d]--;
        fn_800E7F50(p, p[0xa4e], (s8)p[0xa4d], 0);
        p[0xa76] = 0x4b;
        p[0xa77] = 0x39;
    }
}

#pragma opt_propagation off
#pragma fp_contract off
#pragma use_lmw_stmw off
extern "C" void fn_800E9EA4(u8* p) {
    s32 fn_800ED83C(u8*, s32, s32, s32, f32, f32, f32, f32, s32, s32);
    void fn_800EA0E0(u8*, s32);
    struct Entry { u8 pad[0x868]; u8* pane; };
    int i, idx, rank;
    int start = (s8)p[0xa6a] - (s8)p[0xa4d] + 1;
    for (i = start; i < 7; i++) {
        idx = *(volatile u8*)(p + 0xa4e + i);
        int frame = *(volatile s16*)(p + 0xb12);
        fn_800ED83C(p, idx, frame, (u8)lbl_802C57D4[0x74], lbl_80301058, lbl_80301058, lbl_80301058, 40.0f, 0, 2);
    }
    ++*(s16*)(p + 0xb12);
    if (*(s16*)(p + 0xb12) > (u8)lbl_802C57D4[0x74]) {
        *(s16*)(p + 0xb12) = 0;
        fn_8002F358(0xe9, 0);
        for (i = start; i < 6; i++) {
            fn_800EA0E0(p, p[0xa4e + i]);
        }
        if ((s8)p[0xa6a] == 9) {
            (*(u8**)(p + 0x880))[0xb0] = 1;
        }
        rank = *(volatile s8*)(p + 0xa6a);
        for (i = start; i < 7; i++) {
            idx = p[0xa4e + i];
            fn_800E7F50(p, idx, rank, 0);
            u8* entry = p + idx * 4;
            (*(J2DPane**)(entry + 0x868))->move(*(f32*)(entry + 0x8b0), *(f32*)(entry + 0x8f8));
            rank++;
        }
        Entry* first = (Entry*)(p + p[0xa4e + start] * 4);
        first->pane[0xb0] = 0;
        (*(u8**)(p + 0x888))[0xb0] = 1;
        fn_800E7F50(p, 8, *(volatile s8*)(p + 0xa6a), 0);
        *(f32*)(p + 0x918) = *(f32*)(p + 0x8f4) - 40.0f * (f32)(7 - start);
        (*(J2DPane**)(p + 0x888))->move(*(f32*)(p + 0x8d0), *(f32*)(p + 0x918));
        fn_800ED83C(p, 8, *(s16*)(p + 0xb12), (u8)lbl_802C57D4[0x75], *(volatile f32*)(lbl_802C57D4 + 0x78), 0.0f, 0.0f, 0.0f, 0, 0);
        p[0xb14] = (u8)lbl_802C57D4[0x81];
        p[0xa76] = 0x3b;
    }
}
#pragma use_lmw_stmw reset
#pragma fp_contract reset
#pragma opt_propagation reset

extern "C" void fn_800EA0E0(u8* p, s32 idx) {
    u8* slot;
    f32 pos[3];
    void* pane = (*(Screen_800D73FC**)(p + 0x24))->search(0x00705F6C616E6B77ULL);
    f32 x = (*(f32*)(p + 0x860) + (fn_80177B10(*(void**)((slot = p + idx * 4) + 0x868))[0] + fn_80177B10(pane)[0])) - lbl_803010EC;
    f32 y = (*(f32*)(p + 0x864) + (fn_80177B10(*(void**)(slot + 0x868))[1] + fn_80177B10(pane)[1])) - lbl_803010F0;
    pos[0] = x;
    pos[1] = y;
    pos[2] = lbl_80301058;
    if (g_dPa_control != 0) {
        dPa_control_set(g_dPa_control, 8, 0x54, pos, 0, 0, 0xff, 0, 0, 0, 0);
    }
}

extern "C" void fn_800EB018(u8* p);
extern "C" void fn_800EA20C(u8* p) {
    if (p[0xb14] != 0) {
        p[0xb14]--;
    } else {
        fn_800EB018(p);
        p[0xa76] = 0x3c;
    }
}

extern "C" void fn_800EA258(u8* p) {
    if (*(s16*)(p + 0xb12) == 0) {
        fn_8002F358(0xe8, 0);
    }
    s32 done = fn_800ED83C(p, 8, *(s16*)(p + 0xb12), *(u8*)(lbl_802C57D4 + 0x75),
                           *(f32*)(lbl_802C57D4 + 0x78), 0.0f, 0.0f, 0.0f, 0, 0);
    fn_800EB138(p);
    ++*(s16*)(p + 0xb12);
    if (done == 1) {
        fn_800EB1DC(p);
        fn_800EA4BC(p);
        *(s16*)(p + 0xb12) = 0;
        int row = (s8)p[0xa6a] - (s8)p[0xa4d] + 1;
        ((u8**)(p + 0x868))[p[0xa4e + row]][0xb0] = 1;
        u8* flags = ((NaviSaveData*)lbl_802B7CA0)->unk_0x7D4[p[0xb49]][((u8*)lbl_802B7CA0)[0x1419]];
        u8 flag = flags[(s8)p[0xa6a]] & 0xf;
        u8 next;
        if ((s8)p[0xa6a] == 9) {
            next = p[0xa72];
        } else {
            next = flags[(s8)p[0xa6a] + 1] & 0xf;
        }
        if (next == 0 || (next == 5 && flag != 5)) {
            ((u8**)(p + 0x868))[p[0xa4f + row]][0xb0] = 0;
            fn_800E7F50(p, 8, (s8)p[0xa6a] + 1, 0);
            *(f32*)(p + 0x918) += 40.0f;
            (*(J2DPane**)(p + 0x888))->move(*(f32*)(p + 0x8d0), *(f32*)(p + 0x918));
            (*(u8**)(p + 0x9b0))[0xb0] = 1;
            f32 offset = 40.0f * (row + 1);
            *(f32*)(p + 0x9bc) += offset;
            fn_800ED994(p, *(s16*)(p + 0xb12), *(u8*)(lbl_802C57D4 + 0x75), 0.0f, *(f32*)(lbl_802C57D4 + 0x7c), 0, 0);
            p[0xa8c] = 1;
            p[0xa76] = 0x3d;
        } else {
            p[0xa8c] = 0;
            (*(u8**)(p + 0x888))[0xb0] = 0;
            p[0xa76] = 0x3d;
        }
        p[0xb14] = *(u8*)(lbl_802C57D4 + 0x81) * 6;
    }
}

extern "C" void fn_8002F358(s32 a, s32 b);
extern "C" void fn_800EA4BC(void* param_1) {
    s8 v = *(s8*)((u8*)param_1 + 0xa6a);
    if (v == 0) {
        fn_8002F358(0xe5, 0);
    } else if (v < 3) {
        fn_8002F358(0xe6, 0);
    } else if (v < 5) {
        fn_8002F358(0xe7, 0);
    } else if (v < 7) {
        fn_8002F358(0xe3, 0);
    } else if (v < 10) {
        fn_8002F358(0xe4, 0);
    } else {
        fn_8002F358(0xed, 0);
    }
}

extern "C" void fn_800EA564(void* param_1) {
    u8* p = (u8*)param_1;
    u8 v = p[0xb14];
    if (v != 0) {
        p[0xb14] = v - 1;
        return;
    }
    *(u32*)(lbl_802BB0FC + 0x100) |= 0x4000000;
    p[0xa76] = 0;
}

extern "C" s32 fn_800EA6D0(void* param_1, s32 param_2);
extern "C" void fn_800EA59C(void* param_1) {
    u8* p = (u8*)param_1;
    *(s32*)(p + 0xa88) = fn_800EA6D0(param_1, (s8)p[0xa6a] + 1);
    p[0xa76] = 0x3f;
}

extern "C" s32 fn_800ED994(u8*, s32, s32, f32, f32, s32, s32);
extern "C" s32 fn_800ED83C(u8*, s32, s32, s32, f32, f32, f32, f32, s32, s32);
extern "C" void fn_800EA5E0(u8* p) {
    s32 iVar1;
    s32 iVar2;
    if (fn_8002F168(p) != 1) {
        if (*(s16*)(p + 0xb12) == 0) {
            fn_8002F358(0xec, 0);
        }
        iVar1 = fn_800ED994(p, *(s16*)(p + 0xb12), (u8)lbl_802C57D4[0x75], lbl_80301058, *(f32*)(lbl_802C57D4 + 0x7c), 0, 0);
        iVar2 = fn_800ED83C(p, 8, *(s16*)(p + 0xb12), (u8)lbl_802C57D4[0x75], lbl_80301058, *(f32*)(lbl_802C57D4 + 0x7c), lbl_80301058, lbl_80301058, 0, 2);
        *(s16*)(p + 0xb12) = *(s16*)(p + 0xb12) + 1;
        if (iVar1 == 1 && iVar2 == 1) {
            *(s16*)(p + 0xb12) = 0;
            p[0xb14] = lbl_802C57D4[0x81];
            p[0xa76] = 0x40;
        }
    }
}

#pragma push
#pragma opt_propagation off
extern "C" s32 fn_800EA6D0(void* param_1, s32 param_2) {
    struct RankData {
        u8 pad[0x5f4];
        u8 codes[2][12][10][2];
        u8 flags[2][12][10];
    };
    RankVoice_80289AE0* tbl = &lbl_80289AE0;
    u8* p = (u8*)param_1;
    u8 code[2];
    char name[12];
    u8 flag;
    char** entry;
    s32 i;
    if ((s8)p[0xa6a] == 9) {
        code[0] = p[0xa70];
        code[1] = p[0xa71];
        flag = p[0xa72];
    } else {
        RankData* rank = (RankData*)lbl_802B7CA0;
        u8 course = ((u8*)lbl_802B7CA0)[0x1419];
        code[0] = rank->codes[p[0xb49]][course][param_2][0];
        code[1] = rank->codes[p[0xb49]][course][param_2][1];
        flag = rank->flags[p[0xb49]][course][param_2] & 0xf;
    }
    if (flag == 0) {
        fn_80021A98(lbl_802BB0FC, code, name, 1);
        s32 first = 0;
        for (i = 0, entry = (char**)((u8*)tbl + first); i < 71; i++, entry++) {
            if (strcmp(name, *entry) == 0) break;
        }
        fn_8002FA80(param_2, i, code[0], code[1]);
        s32* voices;
        if (i < 71) {
            s32 offset = i * 4;
            voices = tbl->nameVoices;
            return *(s32*)((u8*)voices + offset);
        }
        voices = tbl->nameVoices;
        return voices[70];
    }
    fn_8002FAD4(param_2);
    s32 r = (s32)fn_80116064(5.0f);
    if (r > 4) r = 4;
    s32 offset = r * 4;
    s32* voices = tbl->randomVoices;
    return *(s32*)((u8*)voices + offset);
}
#pragma pop
extern "C" void fn_800EA848(u8* p) {
    if (p[0xb14] != 0) {
        p[0xb14]--;
    } else {
        p[0xb14] = lbl_802C57D4[0x81];
        fn_8002F0A8(*(int*)(p + 0xa88));
        p[0xa76] = 0x41;
    }
}

extern "C" void fn_800EA8A8(u8* p) {
    s32 iVar1;
    s32 iVar2;
    if (fn_8002F168(p) != 1) {
        if (p[0xb14]) {
            --p[0xb14];
            return;
        }
        if (*(s16*)(p + 0xb12) == 0) {
            fn_8002F358(0xeb, 0);
            *(s32*)(p + 0xb4c) = fn_8005887C(0xeb);
        }
        iVar1 = fn_800ED994(p, *(s16*)(p + 0xb12), *(u8*)(lbl_802C57D4 + 0x75), *(f32*)(lbl_802C57D4 + 0x7c), lbl_80301058, 0, 1);
        iVar2 = fn_800ED83C(p, 8, *(s16*)(p + 0xb12), *(u8*)(lbl_802C57D4 + 0x75), *(f32*)(lbl_802C57D4 + 0x7c), lbl_80301058, lbl_80301058, lbl_80301058, 0, 2);
        if (*(s32*)(p + 0xb4c)) --*(s32*)(p + 0xb4c);
        *(s16*)(p + 0xb12) = *(s16*)(p + 0xb12) + 1;
        if (iVar1 == 1 && iVar2 == 1 && !*(s32*)(p + 0xb4c)) {
            *(s16*)(p + 0xb12) = 0;
            (*(u8**)(p + 0x9b0))[0xb0] = 0;
            (*(u8**)(p + 0x888))[0xb0] = 0;
            ((u8**)(p + 0x868))[p[0xa50 + ((s8)p[0xa6a] - (s8)p[0xa4d])]][0xb0] = 1;
            if ((s8)p[0xa6a] == 9) {
                p[0xb14] = lbl_802C57D4[0x81];
                p[0xa76] = 0x4e;
                p[0xa77] = 0x42;
            } else {
                *(s16*)(p + 0xa9c) = (u8)lbl_802C57D4[0x95];
                p[0xa76] = 0x49;
            }
        }
    }
}

extern "C" void fn_800EAA4C(u8* p) {
    ((s8*)p)[0xa4d]--;
    fn_800E7F50(p, p[0xa4e], ((s8*)p)[0xa4d], 0);
    dNavi_startSe(0xa7, 0);
    p[0xa76] = 0x4b;
    p[0xa77] = 0x43;
}

extern "C" void fn_800EAAB0(u8* p) {
    *(u16*)(p + 0xa9c) = (u8)lbl_802C57D4[0x95];
    p[0xa76] = 0x49;
}

extern "C" void fn_800EAACC(u8* p) {
    for (int i = 1; i < 8; i++) {
        fn_800ED83C(p, p[0xa4e + i], *(s16*)(p + 0xb12), *(u8*)(lbl_802C57D4 + 0x74), 0.0f, 0.0f, 0.0f, -40.0f, 2, 2);
    }
    (*(s16*)(p + 0xb12))++;
    if (*(s16*)(p + 0xb12) > *(u8*)(lbl_802C57D4 + 0x74)) {
        *(s16*)(p + 0xb12) = 0;
        for (int i = 1; i < 8; i++) {
            ((f32*)(p + 0x8f8))[p[0xa4e + i]] -= 40.0f;
        }
        (*(u8**)(p + 0x888))[0xb0] = 1;
        *(f32*)(p + 0x918) = 16.0f + (*(f32*)(p + 0x8f4) - 40.0f);
        (*(Pane_800D73FC**)(p + 0x888))->move(*(f32*)(p + 0x8d0), *(f32*)(p + 0x918));
        fn_800ED83C(p, 8, *(s16*)(p + 0xb12), *(u8*)(lbl_802C57D4 + 0x75), *(f32*)(lbl_802C57D4 + 0x78), 0.0f, 0.0f, 0.0f, 0, 0);
        p[0xa76] = 0x45;
    }
}

extern "C" void fn_800EB1DC(u8*);
extern "C" void fn_800EAC94(u8* p) {
    if (*(s16*)(p + 0xb12) == 0) {
        (*(u8**)(p + 0x9ac))[0xb0] = 1;
        dNavi_startSe(0xea, 0);
    }
    s32 done = fn_800ED83C(p, 8, *(s16*)(p + 0xb12), *(u8*)(lbl_802C57D4 + 0x75),
                            *(f32*)(lbl_802C57D4 + 0x78), 0.0f, 0.0f, 0.0f, 0, 0);
    ++*(s16*)(p + 0xb12);
    if (done == 1) {
        *(s16*)(p + 0xb12) = 0;
        fn_800EB1DC(p);
        if (*(s8*)(p + 0xa6a) == 0) fn_8002F358(0xe5, 0);
        else if (*(s8*)(p + 0xa6a) < 3) fn_8002F358(0xe6, 0);
        else if (*(s8*)(p + 0xa6a) < 5) fn_8002F358(0xe7, 0);
        else if (*(s8*)(p + 0xa6a) < 7) fn_8002F358(0xe3, 0);
        else if (*(s8*)(p + 0xa6a) < 10) fn_8002F358(0xe4, 0);
        else fn_8002F358(0xed, 0);
        p[0xb14] = (u8)lbl_802C57D4[0x81] * 6;
        p[0xa76] = 0x46;
    }
}

extern f32 lbl_803010FC;
#pragma push
#pragma opt_propagation off
extern "C" void fn_800EADE0(u8* p) {
    struct Ranking {
        u8 pad[0x8f8];
        f32 y;
    };
    if (p[0xb14]) {
        --p[0xb14];
        return;
    }
    if ((*(u8**)(p + 0x9ac))[0xb0]) (*(u8**)(p + 0x9ac))[0xb0] = 0;
    for (int i = 1; i < 8; ++i) {
        fn_800ED83C(p, p[0xa4e + i], *(s16*)(p + 0xb12), *(u8*)(lbl_802C57D4 + 0x74),
                    lbl_80301058, lbl_80301058, lbl_80301058, lbl_803010FC, 2, 2);
    }
    fn_800ED83C(p, 8, *(s16*)(p + 0xb12), *(u8*)(lbl_802C57D4 + 0x74),
                lbl_80301058, lbl_80301058, lbl_80301058, lbl_803010FC, 0, 1);
    ++*(s16*)(p + 0xb12);
    if (*(s16*)(p + 0xb12) > *(u8*)(lbl_802C57D4 + 0x74)) {
        *(s16*)(p + 0xb12) = 0;
        f32 offset = lbl_803010FC;
        (*(u8**)(p + 0x888))[0xb0] = 0;
        (*(u8**)(p + 0x884))[0xb0] = 1;
        for (int i = 1; i < 8; ++i) {
            int index = p[0xa4e + i];
            Ranking* row = (Ranking*)((f32*)p + index);
            row->y += offset;
        }
        p[0xa76] = 0x47;
    }
}
#pragma pop
extern "C" void fn_800EAFA8(void* p) {
    *(u32*)(lbl_802BB0FC + 0x100) |= 0x4000000;
    *(u8*)((u8*)p + 0xa8c) = 0;
    *(u8*)((u8*)p + 0xa76) = 0;
}

extern "C" s32 fn_8002F168(u8* p);
extern "C" void fn_800EAFCC(u8* p) {
    if (fn_8002F168(p) != 1) {
        *(u16*)(p + 0xa9c) = (u8)lbl_802C57D4[0x95];
        p[0xa76] = 0x49;
    }
}

extern "C" void fn_800EB018(u8* p) {
    f32 v[3];
    int r;
    if (*(s8*)(p + 0xa6a) > 2) return;
    f32 x = (*(f32*)(p + 0x860) + fn_80177B10(*(void**)(p + 0x888))[0]) - lbl_803010EC;
    f32 y = (*(f32*)(p + 0x864) + fn_80177B10(*(void**)(p + 0x888))[1]) - lbl_803010F0;
    v[0] = x;
    v[1] = y;
    v[2] = lbl_80301058;
    if (g_dPa_control != 0) {
        r = dPa_control_set(g_dPa_control, 8, 0x5e, v, 0, 0, 0xff, 0, 0, 0, 0);
    } else {
        r = 0;
    }
    *(int*)(p + 0xb2c) = r;
    if (g_dPa_control != 0) {
        r = dPa_control_set(g_dPa_control, 8, 0x5f, v, 0, 0, 0xff, 0, 0, 0, 0);
    } else {
        r = 0;
    }
    *(int*)(p + 0xb30) = r;
}

extern "C" void fn_800EB138(u8* p) {
    if ((s8)p[0xa6a] <= 2) {
        f32 y = (*(f32*)(p + 0x864) + fn_80177B10(*(void**)(p + 0x888))[1]) - lbl_803010F0;
        f32 x = fn_80177B10(*(void**)(p + 0x888))[0];
        x = (*(f32*)(p + 0x860) + x) - lbl_803010EC;
        u8* obj = *(u8**)(p + 0xb2c);
        f32 z = lbl_80301058;
        *(f32*)(obj + 0xa4) = x;
        *(f32*)(obj + 0xa8) = y;
        *(f32*)(obj + 0xac) = z;
        obj = *(u8**)(p + 0xb30);
        *(f32*)(obj + 0xa4) = x;
        *(f32*)(obj + 0xa8) = y;
        *(f32*)(obj + 0xac) = z;
    }
}

extern "C" void fn_800EB6E0(char* p) {
    if (*(u16*)(p + 0xa9c) != 0) {
        *(u16*)(p + 0xa9c) = *(u16*)(p + 0xa9c) - 1;
    } else {
        fn_800EBD88(p);
        p[0xa76] = 0x4a;
    }
}

extern u8 g_naviPads[];
extern "C" void fn_800EBDC0(u8*);
extern "C" void fn_800EB72C(u8* p) {
    if (p[0xb14]) {
        p[0xb14]--;
        return;
    }
    u16& left = *(u16*)(p + 0xa02);
    u16& right = *(u16*)(p + 0xa04);
    left = 0;
    right = 0;
    int i;
    u32 up = 0, down = 0, accept = 0;
    for (i = 0; i < 4; i++) {
        u8* pad = g_naviPads + 0x50 * i;
        if ((1 << (u8)i) & (u8)lbl_802BB0FC[0xec]) {
            left |= (pad[0x30] >> 4) & 1;
            right |= (pad[0x30] >> 5) & 1;
            up |= (pad[0x34] >> 4) & 1;
            down |= (pad[0x34] >> 5) & 1;
            accept |= pad[0x32] & 1;
        }
    }
    if ((u16)up && !right) {
        if ((s8)p[0xa4d] != 0) {
            dNavi_startSe(0xa7, 0);
            p[0xa4d]--;
            fn_800E7F50(p, p[0xa4e], *(volatile s8*)(p + 0xa4d), 0);
            p[0xa76] = 0x4b;
            p[0xa77] = 0x4a;
        }
    } else if ((u16)down && !left) {
        if ((s8)p[0xa4d] != p[0xa06]) {
            dNavi_startSe(0xa7, 0);
            p[0xa4d]++;
            fn_800E7F50(p, p[0xa55], (s8)p[0xa4d] + 5, 0);
            p[0xa76] = 0x4c;
            p[0xa77] = 0x4a;
        }
    } else if ((u16)accept) {
        fn_8002F358(0xa5, 0);
        (*(u8**)(p + 0x9e8))[0xb0] = 0;
        p[0xb11] = 1;
        *(u32*)(lbl_802BB0FC + 0x100) |= 0x02000000;
        *(u32*)(lbl_802BB0FC + 0xf8) |= 0x80000000;
        p[0xa76] = 0;
    }
    fn_800EBDC0(p);
}

extern "C" void fn_800EB99C(u8* p) {
    int i;
    int mask = 0;
    for (i = 0; i < 7; i++) {
        if (fn_800ED83C(p, p[0xa4e + i], *(s16*)(p + 0xb12), ((u8*)lbl_802C57D4)[0x74],
                        lbl_80301058, lbl_80301058, lbl_80301058, lbl_803010FC, 2, 2) == 1)
            mask |= 1 << i;
    }
    (*(s16*)(p + 0xb12))++;
    if (mask == 0x7f) {
        *(s16*)(p + 0xb12) = 0;
        for (int i = 0; i < 7; i++)
            ((f32*)(p + 0x8f8))[p[0xa4e + i]] += 40.0f;
        ((f32*)(p + 0x8f8))[p[0xa55]] = *(f32*)(p + 0x8d4);
        for (int i = 0; i < 8; i++)
            p[0xa4e + i] = (p[0xa4e + i] - 1) & 7;
        p[0xa76] = p[0xa77];
    }
}

extern f32 lbl_80301104;
#pragma push
#pragma use_lmw_stmw off
extern "C" void fn_800EBB90(u8* p) {
    int i;
    int mask = 0;
    for (i = 1; i < 8; i++) {
        if (fn_800ED83C(p, p[0xa4e + i], *(s16*)(p + 0xb12), ((u8*)lbl_802C57D4)[0x74],
                        lbl_80301058, lbl_80301058, lbl_80301058, lbl_80301104, 2, 2) == 1)
            mask |= 1 << (i - 1);
    }
    (*(s16*)(p + 0xb12))++;
    if (mask == 0x7f) {
        *(s16*)(p + 0xb12) = 0;
        for (int i = 1; i < 8; i++)
            ((f32*)(p + 0x8f8))[p[0xa4e + i]] -= 40.0f;
        ((f32*)(p + 0x8f8))[p[0xa4e]] = *(f32*)(p + 0x8f0);
        for (int i = 0; i < 8; i++)
            p[0xa4e + i] = (p[0xa4e + i] + 1) & 7;
        p[0xa76] = p[0xa77];
    }
}
#pragma pop

extern "C" void fn_800EBD88(char* p) {
    p[0xb11] = 2;
    p[0xb14] = 10;
    *(unsigned char*)(*(char**)(p + 0x9e8) + 0xb0) = 1;
    p[0xa00] = lbl_802C57D4[0x80];
    p[0xa01] = 0;
}

extern "C" void fn_800EBDC0(u8* p) {
    extern f32 lbl_802FD864[2];
    u16& a = *(u16*)(p + 0xa02);
    u16& b = *(u16*)(p + 0xa04);
    J2DPane*& pane = *(J2DPane**)(p + 0x9ec);
    J2DPane*& left = *(J2DPane**)(p + 0x9f0);
    J2DPane*& right = *(J2DPane**)(p + 0x9f4);
    u8*& anim = *(u8**)(p + 0x9f8);
    s32& frame = *(s32*)(p + 0x9fc);
    if (a && !b) {
        pane->setAngle(0.0f);
        *(f32*)(anim + 8) = 0.0f;
        if (right->isVisible()) right->hide();
    } else if (!a && b) {
        pane->setAngle(180.0f);
        *(f32*)(anim + 8) = 0.0f;
        if (left->isVisible()) left->hide();
    } else {
        if (!right->isVisible()) right->show();
        if (!left->isVisible()) left->show();
        if (!p[0xa00]) {
            p[0xa01] ^= 1;
            pane->setAngle(lbl_802FD864[p[0xa01]]);
            if (a && b) p[0xa00] = ((u8*)lbl_802C57D4)[0x80] / 2;
            else p[0xa00] = lbl_802C57D4[0x80];
        } else {
            p[0xa00]--;
        }
        if (a && b) {
            *(f32*)(anim + 8) = 15.0f;
        } else {
            frame++;
            s32 current = frame;
            u8* animation = anim;
            s16 length = *(s16*)(animation + 6);
            if (current >= length) frame = current - length;
            *(f32*)(anim + 8) = frame;
        }
    }
    fn_8017A4F8(*(void**)(p + 0x24));
}

extern "C" int fn_800ED4DC(u8*, s16, u8, s32, s32);
extern "C" int fn_800ECC04(void*, s16, u8, int, int, f32, f32);
#pragma push
#pragma use_lmw_stmw off
extern "C" void fn_800EBFD8(u8* p) {
    int a = fn_800ED5AC(p, *(s16*)(p + 0xb12), ((u8*)lbl_802C57D4)[0x10], 0, 1, lbl_80301058, *(f32*)(lbl_802C57D4 + 0xc));
    int b = fn_800ED6C4(p, *(s16*)(p + 0xb12), ((u8*)lbl_802C57D4)[0x18], 0, 1, lbl_80301058, *(f32*)(lbl_802C57D4 + 0x14));
    int c = fn_800ECC04(p, *(s16*)(p + 0xb12), ((u8*)lbl_802C57D4)[0x18], 0, 1, lbl_80301058, *(f32*)(lbl_802C57D4 + 0x1c));
    int d = fn_800ED4DC(p, *(s16*)(p + 0xb12), ((u8*)lbl_802C57D4)[0x18], 0, 1);
    (*(s16*)(p + 0xb12))++;
    if (a == 1 && b == 1 && c == 1 && d == 1) {
        *(s16*)(p + 0xb12) = 0;
        p[0xec] = 0;
        p[0xb10] = 1;
        p[0xa76] = 0;
    }
}
#pragma pop
extern "C" void fn_800EC0E4(void* param_1) {
    if (*(u8*)((u8*)param_1 + 0xb14) != 0) {
        *(u8*)((u8*)param_1 + 0xb14) = *(u8*)((u8*)param_1 + 0xb14) - 1;
        return;
    }
    *(u8*)((u8*)param_1 + 0xa76) = *(u8*)((u8*)param_1 + 0xa77);
}

extern "C" void fn_800EC108(u8* p, u8 b) {
    extern char* lbl_8028A4F0[];
    extern s32 fn_8002192C(void*);
    fn_8002192C(lbl_802BB0FC);
    if (b == 100) {
        (*(u8**)(p + 0x598))[0xb0] = 0;
        (*(u8**)(p + 0x59c))[0xb0] = 0;
        (*(u8**)(p + 0x5a0))[0xb0] = 1;
        (*(u8**)(p + 0x5a4))[0xb0] = 1;
        int id = lbl_802BB0FC[0x46f + b] & 15;
        if (id == 4) id = fn_80021994(lbl_802BB0FC);
        (*(NaviJ2DPictureEx**)(p + 0x5a0))->changeTexture(fn_800EE0F0(p, lbl_8028A4F0[id]), 0);
        p[0x5dc] = 1;
    } else {
        if (b == 30) {
            if ((*(u8**)(p + 0x5d0))[0xb0] && !p[0xb15]) {
                fn_8002F358(0xb6, 0);
                (*(u8**)(p + 0x5c8))[0xb0] = 1;
                (*(u8**)(p + 0x5cc))[0xb0] = 1;
            }
            (*(J2DPicture**)(p + 0x598))->setWhite(JUtility::TColor(250, 250, 0, 255));
            (*(J2DPicture**)(p + 0x59c))->setWhite(JUtility::TColor(250, 250, 0, 255));
        }
        int tens = b / 10;
        if (tens == 0) {
            (*(u8**)(p + 0x598))[0xb0] = 0;
        } else {
            if (!(*(u8**)(p + 0x598))[0xb0]) (*(u8**)(p + 0x598))[0xb0] = 1;
            (*(NaviJ2DPictureEx**)(p + 0x598))->changeTexture(fn_800EE0F0(p, lbl_8028A2E0[tens]), 0);
        }
        if (!b) {
            (*(u8**)(p + 0x59c))[0xb0] = 0;
            return;
        }
        if (!(*(u8**)(p + 0x59c))[0xb0]) (*(u8**)(p + 0x59c))[0xb0] = 1;
        (*(NaviJ2DPictureEx**)(p + 0x59c))->changeTexture(fn_800EE0F0(p, lbl_8028A2E0[b % 10]), 0);
    }
}

extern "C" void fn_800EC3A4(u8* p, u8 b) {
    extern char* lbl_8028A4F0[];
    fn_80030390(lbl_802B7CA0[0x1419]);
    extern s32 fn_8002192C(void*);
    fn_8002192C(lbl_802BB0FC);
    if (b == 100) {
        (*(u8**)(p + 0x598))[0xb0] = 0;
        (*(u8**)(p + 0x59c))[0xb0] = 0;
        (*(u8**)(p + 0x5a0))[0xb0] = 1;
        (*(u8**)(p + 0x5a4))[0xb0] = 1;
        p[0x5dc] = 1;
        int id = lbl_802BB0FC[0x46f + b] & 15;
        if (id == 4) id = fn_80021994(lbl_802BB0FC);
        (*(NaviJ2DPictureEx**)(p + 0x5a0))->changeTexture(fn_800EE0F0(p, lbl_8028A4F0[id]), 0);
        if ((*(u8**)(p + 0x5d0))[0xb0]) {
            (*(u8**)(p + 0x5c8))[0xb0] = 1;
            (*(u8**)(p + 0x5cc))[0xb0] = 1;
        }
    } else {
        if (b >= 30) {
            if ((*(u8**)(p + 0x5d0))[0xb0]) {
                (*(u8**)(p + 0x5c8))[0xb0] = 1;
                (*(u8**)(p + 0x5cc))[0xb0] = 1;
            }
            (*(J2DPicture**)(p + 0x598))->setWhite(JUtility::TColor(250, 250, 0, 255));
            (*(J2DPicture**)(p + 0x59c))->setWhite(JUtility::TColor(250, 250, 0, 255));
        }
        int tens = b / 10;
        if (tens == 0) {
            (*(u8**)(p + 0x598))[0xb0] = 0;
        } else {
            if (!(*(u8**)(p + 0x598))[0xb0]) (*(u8**)(p + 0x598))[0xb0] = 1;
            (*(NaviJ2DPictureEx**)(p + 0x598))->changeTexture(fn_800EE0F0(p, lbl_8028A2E0[tens]), 0);
        }
        (*(u8**)(p + 0x59c))[0xb0] = 1;
        (*(NaviJ2DPictureEx**)(p + 0x59c))->changeTexture(fn_800EE0F0(p, lbl_8028A2E0[b % 10]), 0);
    }
}

extern "C" s32 fn_800EC62C(void* self, s16 a, u8 b, s32 c, s32 d, f32 e, f32 f) {
    u8* p = (u8*)self;
    if (a < 0) return 0;
    if (a > b) return 1;
    f32 rate = fn_800EE11C(p, b, a, c);
    f32 offset = rate * (f - e);
    Pane_800D73FC* pane = *(Pane_800D73FC**)(p + 0x31c);
    pane->move(*(f32*)(p + 0x320) + (e + offset), *(f32*)(p + 0x324));
    if (d != 2) {
        if (d == 1) rate = lbl_803010D0 - rate;
        (*(Pane_800D73FC**)(p + 0x31c))->setAlpha(p[0x328] * rate);
    }
    return 0;
}

extern "C" s32 fn_800EC744(void* self, s32 frame, u8 duration, f32 x, f32 y, s32 curve, s32 fade) {
    f32 fn_800EE11C(u8*, int, int, s32);
    u8* p = (u8*)self;
    if ((s16)frame < 0) return 0;
    if ((s16)frame > duration) return 1;
    f32 rate = fn_800EE11C(p, duration, (s16)frame, curve);
    f32 offset = rate * (y - x);
    VObj_800D73FC* pane = *(VObj_800D73FC**)(p + 0xf8);
    pane->move(*(f32*)(p + 0xfc) + (x + offset), *(f32*)(p + 0x100));
    if (fade != 2) {
        if (fade == 1) rate = lbl_803010D0 - rate;
        (*(VObj_800D73FC**)(p + 0xf8))->v7(p[0x104] * rate);
    }
    return 0;
}

extern "C" s32 fn_800EC85C(void* self, s32 frame, u8 duration, f32 x, f32 y, s32 curve, s32 fade) {
    u8* p = (u8*)self;
    if ((s16)frame < 0) return 0;
    if ((s16)frame > duration) return 1;
    f32 rate = fn_800EE11C(p, duration, (s16)frame, curve);
    f32 offset = rate * (y - x);
    Pane_800D73FC* pane = *(Pane_800D73FC**)(p + 0x54);
    pane->move(*(f32*)(p + 0x58) + (x + offset), *(f32*)(p + 0x5c));
    if (fade != 2) {
        if (fade == 1) rate = lbl_803010D0 - rate;
        (*(Pane_800D73FC**)(p + 0x54))->setAlpha(p[0x60] * rate);
    }
    return 0;
}

extern "C" s32 fn_800EC974(void* self, s16 frame, u8 frameNum, s32 curve, s32 fade, f32 start, f32 end) {
    struct Entry {
        Pane_800D73FC* pane;
        u8 alpha;
        f32 baseX;
        f32 baseY;
    };
    struct State {
        u8 pad[0x34];
        Entry first;
        u8 gap[0x490];
        Entry second;
    };
    State* s = (State*)self;
    if (frame < 0) return 0;
    if (frame > frameNum) return 1;
    f32 rate = fn_800EE11C(self, frameNum, frame, curve);
    f32 moved = rate * (end - start);
    s->first.pane->move(s->first.baseX + (start + moved), s->first.baseY);
    s->second.pane->move(s->second.baseX + (start + moved), s->second.baseY);
    if (fade != 2) {
        if (fade == 1) rate = lbl_803010D0 - rate;
        s->first.pane->setAlpha(s->first.alpha * rate);
        s->second.pane->setAlpha(s->second.alpha * rate);
    }
    return 0;
}

extern "C" int fn_800ECAEC(void* self, s16 t, u8 a, f32 x, f32 y, int b, int c) {
    u8* p = (u8*)self;
    if (t < 0) return 0;
    if (t > a) return 1;
    f32 rate = fn_800EE11C(p, a, t, b);
    f32 offset = rate * (y - x);
    Pane_800D73FC* pane = *(Pane_800D73FC**)(p + 0x44);
    pane->move(*(f32*)(p + 0x4c), *(f32*)(p + 0x50) + (x + offset));
    if (c != 2) {
        if (c == 1) rate = 1.0f - rate;
        (*(Pane_800D73FC**)(p + 0x44))->setAlpha(p[0x48] * rate);
    }
    return 0;
}

extern "C" int fn_800ECC04(void* self, s16 frame, u8 duration, int curve, int fade, f32 startOffsetY, f32 endOffsetY) {
    f32 fn_800EE11C(void*, int, int, int);
    struct Screen {
        u8 pad0[0x64];
        VObj_800D73FC* titlePane;
        f32 titleX;
        f32 titleY;
        u8 pad70[0xa08 - 0x70];
        VObj_800D73FC* panes[4];
        u8 padA18[0x10];
        u8 alphas[4];
        f32 posX[4];
        f32 posY[4];
    };
    int i;
    if (frame < 0) return 0;
    if (frame > duration) return 1;
    f32 rate = fn_800EE11C(self, duration, frame, curve);
    Screen* screen = (Screen*)self;
    f32 offset = rate * (endOffsetY - startOffsetY);
    VObj_800D73FC* title = screen->titlePane;
    if (((u8*)title)[0xb0] != 0) {
        title->move(screen->titleX, screen->titleY + (startOffsetY + offset));
    }
    for (i = 0; i < 4; ++i) {
        screen->panes[i]->move(screen->posX[i], screen->posY[i] + (startOffsetY + offset));
    }
    if (fade != 2) {
        if (fade == 1) rate = lbl_803010D0 - rate;
        for (i = 0; i < 4; ++i) {
            VObj_800D73FC* pane = screen->panes[i];
            f32 alpha = screen->alphas[i];
            pane->v7(alpha * rate);
        }
    }
    return 0;
}

extern "C" s32 fn_800ECDA0(void* self, s16 a, u8 b, s32 c, s32 d, f32 e, f32 f) {
    u8* p = (u8*)self;
    if (a < 0) return 0;
    if (a > b) return 1;
    f32 rate = fn_800EE11C(p, b, a, c);
    f32 offset = rate * (f - e);
    Pane_800D73FC* pane = *(Pane_800D73FC**)(p + 0x4f8);
    pane->move(*(f32*)(p + 0x500) + (e + offset), *(f32*)(p + 0x504));
    if (d != 2) {
        if (d == 1) rate = lbl_803010D0 - rate;
        (*(Pane_800D73FC**)(p + 0x4f8))->setAlpha(p[0x4fc] * rate);
    }
    return 0;
}

extern "C" s32 fn_800ECEB8(void* self, s32 frame, u8 duration, s32 curve, s32 fade, f32 x, f32 y) {
    f32 fn_800EE11C(u8*, int, int, s32);
    u8* p = (u8*)self;
    if ((s16)frame < 0) return 0;
    if ((s16)frame > duration) return 1;
    f32 rate = fn_800EE11C(p, duration, (s16)frame, curve);
    f32 offset = rate * (y - x);
    VObj_800D73FC* pane = *(VObj_800D73FC**)(p + 0x578);
    pane->move(*(f32*)(p + 0x580), *(f32*)(p + 0x584) + (x + offset));
    if (fade != 2) {
        if (fade == 1) rate = lbl_803010D0 - rate;
        (*(VObj_800D73FC**)(p + 0x578))->v7(p[0x57c] * rate);
    }
    return 0;
}

extern "C" s32 fn_800ECFD0(void* self, s32 frame, u8 duration, s32 curve, s32 fade, f32 x, f32 y) {
    u8* p = (u8*)self;
    if ((s16)frame < 0) return 0;
    if ((s16)frame > duration) return 1;
    f32 rate = fn_800EE11C(p, duration, (s16)frame, curve);
    f32 offset = rate * (y - x);
    Pane_800D73FC* pane = *(Pane_800D73FC**)(p + 0x594);
    pane->move(*(f32*)(p + 0x5ac), *(f32*)(p + 0x5b0) + (x + offset));
    if (fade != 2) {
        if (fade == 1) rate = lbl_803010D0 - rate;
        (*(Pane_800D73FC**)(p + 0x594))->setAlpha(p[0x5a8] * rate);
    }
    return 0;
}

extern "C" s32 fn_800ED0E8(void* self, s16 a, u8 b, s32 c, s32 d, f32 e, f32 f) {
    u8* p = (u8*)self;
    if (a < 0) return 0;
    if (a > b) return 1;
    f32 rate = fn_800EE11C(p, b, a, c);
    f32 offset = rate * (f - e);
    Pane_800D73FC* pane = *(Pane_800D73FC**)(p + 0x384);
    pane->move(*(f32*)(p + 0x38c) + (e + offset), *(f32*)(p + 0x390));
    if (d != 2) {
        if (d == 1) rate = lbl_803010D0 - rate;
        (*(Pane_800D73FC**)(p + 0x384))->setAlpha(p[0x388] * rate);
    }
    return 0;
}

extern "C" int fn_800ED200(void* self, s16 frame, u8 duration, int curve, int fade) {
    f32 fn_800EE11C(void*, int, int, int);
    struct Screen {
        u8 pad0[0x3c4];
        VObj_800D73FC* panes[4];
        u8 alphas[4];
    };
    int i;
    if (frame < 0) return 0;
    if (frame > duration) return 1;
    f32 rate = fn_800EE11C(self, duration, frame, curve);
    if (fade == 1) rate = lbl_803010D0 - rate;
    Screen* screen = (Screen*)self;
    for (i = 0; i < 4; ++i) {
        VObj_800D73FC* pane = screen->panes[i];
        f32 alpha = screen->alphas[i];
        pane->v7(alpha * rate);
    }
    return 0;
}

extern "C" int fn_800ED308(void* self, s16 frame, u8 duration, int curve, int fade) {
    struct Entry {
        Pane_800D73FC* pane;
        u8 alpha;
        f32 baseX;
        f32 baseY;
    };
    struct State {
        u8 pad[0x40c];
        Entry title;
        u8 pad_0x41c[0x440 - 0x41c];
        Pane_800D73FC* panes[4];
        u8 alphas[4];
        u8 pad_0x454[0x4a4 - 0x454];
        Entry first;
        u8 pad_0x4b4[0x4d4 - 0x4b4];
        Entry second;
    };
    int i;
    State* s;
    if (frame < 0) return 0;
    if (frame > duration) return 1;
    f32 rate = fn_800EE11C(self, duration, frame, curve);
    if (fade == 1) rate = lbl_803010D0 - rate;
    s = (State*)self;
    s->title.pane->setAlpha(s->title.alpha * rate);
    s->first.pane->setAlpha(s->first.alpha * rate);
    s->second.pane->setAlpha(s->second.alpha * rate);
    for (i = 0; i < 4; i++) {
        if (((u8*)s->panes[i])[0xb0]) {
            s->panes[i]->setAlpha(s->alphas[i] * rate);
        }
    }
    return 0;
}

extern "C" int fn_800ED4DC(u8* param_1, s16 param_2, u8 param_3, s32 param_4, s32 param_5) {
    float f;
    s32 mode = param_5;
    if (*(u8*)(*(u8**)(param_1 + 0x64) + 0xb0) == 0) {
        return 1;
    }
    if (param_2 < 0) {
        return 0;
    }
    if (param_2 > param_3) {
        return 1;
    }
    f = fn_800EE11C(param_1, param_3, param_2, param_4);
    if (mode == 1) {
        f = lbl_803010D0 - f;
    }
    (*(VObj_800D73FC**)(param_1 + 0x64))->v7((int)((float)*(u8*)(param_1 + 0x70) * f));
    return 0;
}

extern "C" s32 fn_800ED5AC(void* self, s32 frame, u8 duration, s32 curve, s32 fade, f32 x, f32 y) {
    f32 fn_800EE11C(u8*, int, int, s32);
    u8* p = (u8*)self;
    if ((s16)frame < 0) return 0;
    if ((s16)frame > duration) return 1;
    f32 rate = fn_800EE11C(p, duration, (s16)frame, curve);
    f32 offset = rate * (y - x);
    VObj_800D73FC* pane = *(VObj_800D73FC**)(p + 0x858);
    pane->move(*(f32*)(p + 0x860) + (x + offset), *(f32*)(p + 0x864));
    if (fade != 2) {
        if (fade == 1) rate = lbl_803010D0 - rate;
        (*(VObj_800D73FC**)(p + 0x858))->v7(p[0x85c] * rate);
    }
    return 0;
}

extern "C" s32 fn_800ED6C4(void* self, s16 frame, u8 frameNum, s32 curve, s32 fade, f32 start, f32 end) {
    struct Entry {
        Pane_800D73FC* pane;
        u8 alpha;
        f32 baseX;
        f32 baseY;
    };
    struct State {
        u8 pad[0x9c8];
        Entry first;
        Entry second;
    };
    State* s = (State*)self;
    if (frame < 0) return 0;
    if (frame > frameNum) return 1;
    f32 rate = fn_800EE11C(self, frameNum, frame, curve);
    f32 moved = rate * (end - start);
    s->first.pane->move(s->first.baseX, s->first.baseY + (start + moved));
    s->second.pane->move(s->second.baseX, s->second.baseY + (start + moved));
    if (fade != 2) {
        if (fade == 1) rate = lbl_803010D0 - rate;
        s->first.pane->setAlpha(s->first.alpha * rate);
        s->second.pane->setAlpha(s->second.alpha * rate);
    }
    return 0;
}

extern "C" s32 fn_800ED83C(u8* p, s32 index, s32 frame, s32 duration, f32 x0, f32 x1, f32 y0, f32 y1, s32 curve, s32 fade) {
    f32 fn_800EE11C(u8*, int, int, s32);
    if ((s16)frame < 0) return 0;
    if ((s16)frame > (u8)duration) return 1;
    f32 rate = fn_800EE11C(p, (u8)duration, (s16)frame, curve);
    f32 dy = rate * (y1 - y0);
    f32 dx = rate * (x1 - x0);
    u8* slot = p + index * 4;
    (*(VObj_800D73FC**)(slot + 0x868))->move(*(f32*)(slot + 0x8b0) + (x0 + dx),
                                             *(f32*)(slot + 0x8f8) + (y0 + dy));
    if (fade != 2) {
        if (fade == 1) rate = 1.0f - rate;
        f32 alpha = ((f32*)(p + 0x88c))[index];
        (*(VObj_800D73FC**)(slot + 0x868))->v7(alpha * rate);
    }
    return 0;
}

extern "C" s32 fn_800ED994(u8* p, s32 frame, s32 duration, f32 x, f32 y, s32 curve, s32 fade) {
    if ((s16)frame < 0) return 0;
    if ((s16)frame > (u8)duration) return 1;
    f32 rate = fn_800EE11C(p, (u8)duration, (s16)frame, curve);
    f32 offset = rate * (y - x);
    Pane_800D73FC* pane = *(Pane_800D73FC**)(p + 0x9b0);
    pane->move(*(f32*)(p + 0x9b8) + (x + offset), *(f32*)(p + 0x9bc));
    if (fade != 2) {
        if (fade == 1) rate = lbl_803010D0 - rate;
        (*(Pane_800D73FC**)(p + 0x9b0))->setAlpha(p[0x9b4] * rate);
    }
    return 0;
}

extern "C" void fn_800EDAAC(u8* p) {
    char* a;
    char* c;
    char* b;
    switch (p[0xb48]) {
    case 1:
        a = lbl_802B7CA0 + 0x1424;
        fn_80060794(a, a + 0xfc, a + 0x100, p + 0x18);
        break;
    case 2:
        a = lbl_802B7CA0 + 0x1424;
        fn_80060794(a, a + 0x204, a + 0x208, p + 0x28);
        break;
    case 3:
        a = lbl_802B7CA0 + 0x1424;
        fn_80060794(a, a + 0xfc, a + 0x100, p + 0x10);
        break;
    case 4:
        a = lbl_802B7CA0 + 0x1424;
        b = a + 0xfc;
        c = a + 0x100;
        fn_80060794(a, b, c, p + 0x20);
        fn_80060794(a, b, c, p + 0x10);
        break;
    }
}

extern "C" void fn_800EDBB4(u8* p) {
    s32 v = p[0xb48];
    if (v != 1 && v >= 1 && v < 5) {
        char* base = lbl_802B7CA0 + 0x1424;
        fn_80060794(base, base + 0x204, base + 0x208, p + 8);
    }
}

extern "C" void* fn_800EE0F0(void* param_1, void* param_2) {
    return fn_8015FDA8(param_2, *(void**)((u8*)param_1 + 4));
}

extern "C" void fn_800EE344(void* param_1) {
    VObj_800A1A64* obj = *(VObj_800A1A64**)(lbl_802B7CA0 + 0x1394);
    obj->v3();
    f32 c = lbl_80301058;
    fn_80179CB4(*(void**)((char*)param_1 + 4), obj, c, c);
}

extern "C" void* fn_800EE3A8(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8028B80C;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}
