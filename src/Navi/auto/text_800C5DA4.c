#include "types.h"
#include "Navi/d_pad.h"
extern "C" s32 fn_800F0C44(void* a, void* b, u8 c);
extern "C" void* JUTAssertion_getSDevice(void);
extern "C" void JUTAssertion_showAssert_f(void* a, void* b, s32 c, void* d, void* e, ...);
extern "C" void fn_80007AB8(void* a, s32 b, void* c, ...);
extern "C" void* fn_80016320(void* a);
extern "C" void dNavi_startStreamVoice(s32 a);
extern "C" void dNavi_startSe(s32 id, s32 arg);
extern "C" void fn_80017248(u8* base, u8 idx);
extern "C" void fn_800161C0(void* a, void* b, u32 c, s32 d);
extern char lbl_802B7CA0[];
extern char lbl_8028846C[];
extern char lbl_802886DC[];
extern char lbl_802FD3D8;
extern char lbl_802FD3DC;
extern char g_mDoMemCd_control[];
extern "C" s32 fn_80016294(void* a, void* b, u32 c, s32 d);
extern "C" void NaviMessage_setPicturePanes(void* a, u32 b, u32 c, u32 d, u32 e);
extern "C" void NaviMessage_writeText(void* a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g, u32 h);
struct VObj_800A1A64 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};

// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x800c5da4-0x800c98b8 (48 functions). split_file divides it into the game's real files.

extern void* lbl_80288750[];
extern "C" void fn_8015AB1C(void* ptr);
extern char lbl_802B7CA0[];
extern char lbl_802C567C[];
extern f32 lbl_80300DD4;
extern "C" void fn_80179CB4(void*, void*, f32, f32);
extern "C" int fn_800C91A4(u8* p, s32 idx, s16 t, u8 max, s32 b, s32 mode, f32 from, f32 to);
extern "C" int fn_800C93F4(void*, s16, u8, int);
extern "C" void fn_80060794(void*, void*, void*, void*);
extern "C" s32 fn_80020384(void*, s32);
extern "C" s32 dNavi_getPlayingVoice(void);
extern "C" s32 fn_80058A88(s32);
extern "C" void fn_801CA690(void);
extern s32 g_mDoRst_reset;
struct VObj_800C954C {
    virtual void v0(int);
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
};
extern u8 lbl_802BB0FC[];
extern u8 g_naviPads[];
extern char g_mDoHIO_root[];
extern "C" void mDoHIO_deleteChild(void* self, s8 idx = 0);
extern "C" void fn_800C8D48(u8* param_1, s32 param_2);
extern "C" void fn_800C8D90(u8* param_1);
extern "C" void fn_800C8DF4(u8* param_1);
extern "C" void fn_8002F308(s32 a);
extern "C" void fn_800C8E40(u8* p);
struct VObj_800C8D90 {
    virtual void v0();
    virtual void v1();
    virtual void v2(f32, f32);
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7(u8);
};
struct VObj_800C91A4 {
    virtual void v0();
    virtual void v1();
    virtual void SetPos(f32 x, f32 y);
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void SetAlpha(s32 a);
};
extern f32 lbl_80300DE8;
extern f64 lbl_80300DE0;
extern "C" f32 fn_800C95E4(u8* p, s32 max, s32 t, s32 b);
extern "C" s32 fn_800C8F24(u8*, s16, u8, s32, s32, f32, f32);
extern "C" s32 fn_800C92E0(u8*, s16, u8, s32, s32);
extern "C" s32 fn_800C908C(u8*, s16, u8, s32, s32, f32, f32);
#pragma use_lmw_stmw off
extern char lbl_80288460[];
extern void* lbl_802FEC94;
extern "C" s8 mDoHIO_createChild(void*, char*, void*);
extern "C" void* __nw__FUl(u32);
extern "C" void* J2DScreen_ctor(void*);
extern "C" void J2DScreen_setPriority(void*, char*, u32, void*);
extern "C" void OSPanic(char*, int, char*, ...);
extern "C" void fn_800C5EDC(u8*);
extern "C" void fn_800C6AEC(u8*);
extern "C" void fn_800C6C10(u8*);
extern "C" void fn_800C5DA4(u8* p) {
    static char name[] = "\x83\x47\x83\x89\x81\x5b\x89\xe6\x96\xca";
    static char file[] = "d_fileSave.cpp";
    static char check[] = "mSave.screen != 0";
    static char layout[] = "save.blo";
    char* hio = lbl_802C567C;
    if (hio[4] < 0) {
        hio[4] = mDoHIO_createChild(g_mDoHIO_root + 4, name, hio);
    }
    (*(s32*)(lbl_802C567C + 8))++;
    *(void**)(p + 0x10) = lbl_802FEC94;
    void* screen = __nw__FUl(0x118);
    if (screen) screen = J2DScreen_ctor(screen);
    *(void**)(p + 8) = screen;
    if (!*(void**)(p + 8)) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), file, 165, &lbl_802FD3D8, check);
        OSPanic(file, 165, &lbl_802FD3DC);
    }
    J2DScreen_setPriority(*(void**)(p + 8), layout, 0x100000, *(void**)(p + 0x10));
    fn_800C5EDC(p);
    fn_800C6AEC(p);
    fn_800C6C10(p);
    lbl_802B7CA0[0x141b] = 0;
    lbl_802B7CA0[0x141c] = 0;
    g_mDoMemCd_control[0x1fa6] = 2;
    p[0x88] = 0;
}

#pragma use_lmw_stmw off
extern "C" void fn_800C6AEC(u8* p) {
    *(s16*)(p + 0x86) = 0;
    p[0x40] = 0;
    ((VObj_800C91A4**)(p + 0x2c))[p[0x40] ^ 1]->SetAlpha(0);
    (*(u8**)(p + 0x70))[0xb0] = 0;
    fn_800C8F24(p, *(s16*)(p + 0x86), ((u8*)lbl_802C567C)[0x14], 0, 0, *(f32*)(((u8*)lbl_802C567C) + 0x10), 0.0f);
    fn_800C92E0(p, *(s16*)(p + 0x86), ((u8*)lbl_802C567C)[0xc], 0, 0);
    fn_800C908C(p, *(s16*)(p + 0x86), ((u8*)lbl_802C567C)[0x1c], 0, 0, *(f32*)(((u8*)lbl_802C567C) + 0x18), lbl_80300DD4);
    for (s32 i = 0; i < 2; i++) {
        fn_800C91A4(p, i, *(s16*)(p + 0x86), ((u8*)lbl_802C567C)[0x24], 0, 0, *(f32*)(((u8*)lbl_802C567C) + 0x20), lbl_80300DD4);
    }
}

#pragma use_lmw_stmw off
extern "C" void fn_800C6CA4(u8* p) {
    *(s16*)(p + 0x86) = 0;
    p[0x40] = 0;
    ((VObj_800C91A4**)(p + 0x2c))[p[0x40] ^ 1]->SetAlpha(0);
    (*(u8**)(p + 0x70))[0xb0] = 0;
    fn_800C8F24(p, *(s16*)(p + 0x86), ((u8*)lbl_802C567C)[0x14], 0, 0, *(f32*)(lbl_802C567C + 0x10), 0.0f);
    fn_800C92E0(p, *(s16*)(p + 0x86), ((u8*)lbl_802C567C)[0xc], 0, 0);
    fn_800C908C(p, *(s16*)(p + 0x86), ((u8*)lbl_802C567C)[0x1c], 0, 0, *(f32*)(lbl_802C567C + 0x18), 0.0f);
    for (s32 i = 0; i < 2; i++) {
        fn_800C91A4(p, i, *(s16*)(p + 0x86), ((u8*)lbl_802C567C)[0x24], 0, 0, *(f32*)(lbl_802C567C + 0x20), 0.0f);
    }
    p[0x8f] = 0;
    NaviMessage_setPicturePanes(*(void**)(p + 0xc), 0, 0, 0, 0);
    u8* q = p + p[0x40] * 4;
    NaviMessage_writeText(*(void**)(p + 0xc), *(u32*)(q + 0x38), 0, *(u32*)(q + 0x2c), 0, 0x267, 0, 0);
    p[0x7c] = 0;
    fn_800C8D90(p);
    p[0x8d] = 0;
    p[0x8c] = 0;
    p[0x88] = 0;
}

extern "C" s32 fn_800C6E38(u8* p) {
    s32 finished = 0;
    s32 done[2];
    if (*(s16*)(p + 0x86) == 0) {
        dNavi_startSe(0x9a, 0);
    }
    s32 r0 = fn_800C8F24(p, *(s16*)(p + 0x86), ((u8*)lbl_802C567C)[0x14], 0, 0, *(f32*)(lbl_802C567C + 0x10), 0.0f);
    s32 r1 = fn_800C908C(p, *(s16*)(p + 0x86) - ((u8*)lbl_802C567C)[0x1d], ((u8*)lbl_802C567C)[0x1c], 0, 0, *(f32*)(lbl_802C567C + 0x18), 0.0f);
    s32 r2 = fn_800C92E0(p, *(s16*)(p + 0x86), ((u8*)lbl_802C567C)[0xc], 0, 0);
    for (s32 i = 0; i < 2; i++) {
        done[i] = fn_800C91A4(p, i, *(s16*)(p + 0x86) - ((u8*)lbl_802C567C)[0x25] * i, ((u8*)lbl_802C567C)[0x24], 0, 0, *(f32*)(lbl_802C567C + 0x20), 0.0f);
    }
    (*(s16*)(p + 0x86))++;
    if (r0 == 1 && done[0] == 1 && done[1] == 1 && r1 == 1 && r2 == 1) {
        *(s16*)(p + 0x86) = 0;
        (*(u8**)(p + 0x70))[0xb0] = 1;
        fn_800C8DF4(p);
        dNavi_startStreamVoice(0x4f);
        p[0x8d] = 2;
        finished = 1;
    }
    return finished;
}

#pragma push
#pragma use_lmw_stmw off
extern "C" s32 fn_800C7018(u8* p) {
    u8* hio = (u8*)lbl_802C567C;
    s32 finished = 0;
    s32 done[2];
    if (*(s16*)(p + 0x86) == hio[0x1d]) {
        dNavi_startSe(0x9c, 0);
    }
    s32 r0 = fn_800C8F24(p, *(s16*)(p + 0x86) - hio[0x1d], ((u8*)lbl_802C567C)[0x14], 0, 1, 0.0f, *(f32*)(lbl_802C567C + 0x10));
    s32 r1 = fn_800C908C(p, *(s16*)(p + 0x86), ((u8*)lbl_802C567C)[0x1c], 0, 1, 0.0f, *(f32*)(lbl_802C567C + 0x18));
    s32 r2 = fn_800C92E0(p, *(s16*)(p + 0x86), ((u8*)lbl_802C567C)[0xc], 0, 1);
    for (s32 i = 0; i < 2; i++) {
        done[i] = fn_800C91A4(p, i, *(s16*)(p + 0x86) - ((u8*)lbl_802C567C)[0x25] * i, ((u8*)lbl_802C567C)[0x24], 0, 1, 0.0f, *(f32*)(lbl_802C567C + 0x20));
    }
    (*(s16*)(p + 0x86))++;
    if (r0 == 1 && done[0] == 1 && done[1] == 1 && r1 == 1 && r2 == 1) {
        finished = 1;
        *(s16*)(p + 0x86) = 0;
    }
    return finished;
}

extern "C" u32 mDoMemCd_getStatus(void*, s32);
extern "C" void fn_80016244(void*);
extern "C" void fn_800C7230(u8* p) {
    u16 left = 0;
    u16 right = 0;
    u16 decide = 0;
    for (int i = 0; i < NAVI_PAD_NUM; ++i) {
        u8 player = i;
        if ((1 << player) & lbl_802BB0FC[0xec]) {
            NaviPad* pad = &((NaviPad*)g_naviPads)[i];
            left |= pad->repeat.left;
            right |= pad->repeat.right;
            decide |= pad->trig.a;
        }
    }

    if (decide) {
        (*(u8**)(p + 0x70))[0xb0] = 0;
        p[0x8f] = 1;
        p[0x8d] = 1;
        if (p[0x7c] == 0) {
            dNavi_startSe(0xad, 0);
            if (mDoMemCd_getStatus(g_mDoMemCd_control, 0) != 2) {
                p[0x8c] = 2;
                p[0x88] = 0x15;
            } else {
                lbl_802B7CA0[0x141d] = 0;
                fn_80016244(g_mDoMemCd_control);
                p[0x88] = 0x14;
            }
        } else {
            p[0x8a] = 1;
            p[0x8f] = 1;
            dNavi_startSe(0xab, 0);
            dNavi_startStreamVoice(0x53);
            NaviMessage_setPicturePanes(*(void**)(p + 0xc), 0, 0, 0, 0);
            u8* q = p + ((p[0x40] ^ 1) * 4);
            NaviMessage_writeText(*(void**)(p + 0xc), *(u32*)(q + 0x38), 0, *(u32*)(q + 0x2c), 0, 0x260, 0, 0);
            p[0x88] = 2;
        }
    } else if (left) {
        if (p[0x7c] != 0) {
            dNavi_startSe(0xae, 0);
            dNavi_startStreamVoice(0x50);
            --p[0x7c];
            fn_800C8D90(p);
            fn_800C8DF4(p);
        }
    } else if (right) {
        if (p[0x7c] != 1) {
            dNavi_startSe(0xae, 0);
            dNavi_startStreamVoice(0x51);
            ++p[0x7c];
            fn_800C8D90(p);
            fn_800C8DF4(p);
        }
    }
    fn_800C8E40(p);
}

#pragma pop

#pragma use_lmw_stmw reset

#pragma use_lmw_stmw reset

extern "C" void fn_800C74DC(u8* p)
{
    s32 r = fn_80016294(g_mDoMemCd_control, *(void**)(p + 0x90), 0x1fa4, 0);
    if (r == 0) {
    } else if (r == 1) {
        p[0x8a] = 0;
        NaviMessage_setPicturePanes(*(void**)(p + 0xc), 0, 0, 0, 0);
        u8* q = p + ((p[0x40] ^ 1) * 4);
        NaviMessage_writeText(*(void**)(p + 0xc), *(u32*)(q + 0x38), 0, *(u32*)(q + 0x2c), 0, 0x25e, 0, 0);
        p[0x88] = 1;
    } else if (r == 2) {
        p[0x8c] = 2;
        p[0x88] = 0x15;
    }
}

extern "C" void fn_800C75A4(u8* p) {
    if (dNavi_getPlayingVoice() == 0) {
        s32 r = fn_800C93F4(p, *(s16*)(p + 0x86), (u8)lbl_802C567C[0x1e], 0);
        (*(s16*)(p + 0x86))++;
        if (r == 1) {
            *(s16*)(p + 0x86) = 0;
            p[0x8d] = 2;
            p[0x40] ^= 1;
            (*(u8**)(p + 0x70))[0xb0] = 1;
            p[0x7c] = 0;
            fn_800C8DF4(p);
            fn_800C8D90(p);
            dNavi_startStreamVoice(0x57);
            p[0x88] = 0xe;
        }
    }
}

extern "C" void fn_800C7654(u8* param_1) {
    u8* tbl = (u8*)lbl_802C567C;
    s32 res[2];
    s32 i;
    s32 r;
    for (i = 0; i < 2; i++) {
        res[i] = fn_800C91A4(param_1, i, *(s16*)(param_1 + 0x86), tbl[0x24], 0, 1, lbl_80300DD4, *(f32*)(tbl + 0x20));
    }
    r = fn_800C93F4(param_1, *(s16*)(param_1 + 0x86), *(u8*)((u8*)lbl_802C567C + 0x1e), 0);
    *(s16*)(param_1 + 0x86) = *(s16*)(param_1 + 0x86) + 1;
    if (r == 1 && res[0] == 1 && res[1] == 1) {
        *(s16*)(param_1 + 0x86) = 0;
        param_1[0x40] ^= 1;
        param_1[0x88] = 3;
    }
}

extern "C" void fn_800C7E94(u8*);
extern "C" void fn_800C7740(u8* self) {
    u8 valid;
    if (((u8*)lbl_802B7CA0)[0x1371] == 1) {
        if (*(u64*)(lbl_802B7CA0 + 0x1380) != *(u64*)(g_mDoMemCd_control + 0x1fd0)) valid = 0;
        else valid = 1;
    } else if (((u8*)lbl_802B7CA0)[0x1372]) {
        valid = 0;
    } else if (*(u64*)(lbl_802B7CA0 + 0x1378) != *(u64*)(g_mDoMemCd_control + 0x1fd0)) {
        valid = 0;
    } else {
        valid = 1;
    }
    if (valid) {
        u8 (*files)[0x9c4] = *(u8 (**)[0x9c4])(self + 0x90);
        if (*(u64*)(files[((u8*)lbl_802B7CA0)[0x1370]] + 0xc14) == 0) {
            fn_800C7E94(self);
            self[0x88] = 8;
            return;
        }
        fn_800C7E94(self);
        self[0x88] = 8;
        return;
    }
    dNavi_startStreamVoice(0x56);
    self[0x8f] = 0;
    lbl_802B7CA0[0x141d] = 1;
    self[0x8d] = 13;
    NaviMessage_setPicturePanes(*(void**)(self + 12), 0, 0, 0, 0);
    u8* entry = self + (self[0x40] ^ 1) * 4;
    NaviMessage_writeText(*(void**)(self + 12), *(u32*)(entry + 0x38), 0, *(u32*)(entry + 0x2c), 0, 0x25c, 0, 0);
    self[0x88] = 6;
}

extern "C" void fn_800C78E0(u8* p) {
    u8* tbl = (u8*)lbl_802C567C;
    s32 res[2];
    s32 i;
    int r;
    for (i = 0; i < 2; i++) {
        res[i] = fn_800C91A4(p, i, *(s16*)(p + 0x86), tbl[0x24], 0, 0, *(f32*)(tbl + 0x20), lbl_80300DD4);
    }
    r = fn_800C93F4(p, *(s16*)(p + 0x86), *(u8*)((u8*)lbl_802C567C + 0x1e), 0);
    (*(s16*)(p + 0x86))++;
    if (r == 1 && res[0] == 1 && res[1] == 1) {
        *(s16*)(p + 0x86) = 0;
        p[0x40] ^= 1;
        (*(u8**)(p + 0x70))[0xb0] = 1;
        p[0x7c] = 0;
        fn_800C8DF4(p);
        fn_800C8D90(p);
        p[0x88] = 5;
    }
}

extern "C" void fn_800F0D04(void*, u8*, u8);
extern "C" void fn_800C79EC(u8* p) {
    u16 left = 0;
    u16 right = 0;
    u16 decide = 0;
    for (int i = 0; i < NAVI_PAD_NUM; ++i) {
        u8 player = i;
        if ((1 << player) & lbl_802BB0FC[0xec]) {
            NaviPad* pad = &((NaviPad*)g_naviPads)[i];
            left |= pad->repeat.left;
            right |= pad->repeat.right;
            decide |= pad->trig.a;
        }
    }

    if (decide) {
        (*(u8**)(p + 0x70))[0xb0] = 0;
        p[0x8d] = 1;
        if (p[0x7c] == 0) {
            p[0x8f] = 1;
            dNavi_startSe(0xad, 0);
            NaviMessage_setPicturePanes(*(void**)(p + 0xc), 0, 0, 0, 0);
            u8* q = p + ((p[0x40] ^ 1) * 4);
            NaviMessage_writeText(*(void**)(p + 0xc), *(u32*)(q + 0x38), 0, *(u32*)(q + 0x2c), 0, 0x25e, 0, 0);
            fn_800F0D04(lbl_802B7CA0, *(u8**)(p + 0x90), ((u8*)lbl_802B7CA0)[0x1370]);
            fn_80017248(*(u8**)(p + 0x90), ((u8*)lbl_802B7CA0)[0x1370]);
            p[0x88] = 1;
        } else {
            p[0x8f] = 0;
            dNavi_startSe(0xab, 0);
            NaviMessage_setPicturePanes(*(void**)(p + 0xc), 0, 0, 0, 0);
            u8* q = p + ((p[0x40] ^ 1) * 4);
            NaviMessage_writeText(*(void**)(p + 0xc), *(u32*)(q + 0x38), 0, *(u32*)(q + 0x2c), 0, 0x267, 0, 0);
            p[0x88] = 0x11;
        }
    } else if (left) {
        if (p[0x7c] != 0) {
            dNavi_startSe(0xae, 0);
            --p[0x7c];
            fn_800C8D90(p);
            fn_800C8DF4(p);
        }
    } else if (right) {
        if (p[0x7c] != 1) {
            dNavi_startSe(0xae, 0);
            ++p[0x7c];
            fn_800C8D90(p);
            fn_800C8DF4(p);
        }
    }
    fn_800C8E40(p);
}

extern "C" void fn_800C7CAC(u8* p) {
    s32 r = fn_800C93F4(p, *(s16*)(p + 0x86), lbl_802C567C[0x1e], 0);
    (*(s16*)(p + 0x86))++;
    if (r == 1 && dNavi_getPlayingVoice() == 0) {
        p[0x8d] = 2;
        *(s16*)(p + 0x86) = 0;
        p[0x40] ^= 1;
        p[0x8b] = 8;
        p[0x88] = 7;
    }
}

extern u8 lbl_802BB0FC[];
extern u8 g_naviPads[];
extern "C" void fn_8002F358(s32 a, s32 b);
extern "C" void fn_800C7D38(u8* p) {
    struct NaviPad {
        u8 pad0[0x32];
        u8 b32_7 : 1;
        u8 b32_6 : 1;
        u8 b32_5 : 1;
        u8 b32_4 : 1;
        u8 b32_3 : 1;
        u8 b32_2 : 1;
        u8 b32_1 : 1;
        u8 b32_0 : 1;
        u8 b33_7 : 1;
        u8 b33_6 : 1;
        u8 b33_5 : 1;
        u8 b33_4 : 1;
        u8 b33_3 : 1;
        u8 b33_2 : 1;
        u8 b33_1 : 1;
        u8 b33_0 : 1;
        u8 pad1[0x1c];
    };
    NaviPad* pads = (NaviPad*)g_naviPads;
    s32 i;
    u16 pressed = 0;
    for (i = 0; i < 4; i++) {
        if ((1 << (u8)i) & lbl_802BB0FC[0xec]) {
            pressed |= pads[i].b32_0 | pads[i].b33_7 | pads[i].b32_1 | pads[i].b32_2 | pads[i].b33_4;
        }
    }
    if (pressed != 0) {
        fn_8002F358(0xa5, 0);
        p[0x8d] = 0xc;
        NaviMessage_setPicturePanes(*(void**)(p + 0xc), 0, 0, 0, 0);
        u8* q = p + ((p[0x40] ^ 1) * 4);
        NaviMessage_writeText(*(void**)(p + 0xc), *(u32*)(q + 0x38), 0, *(u32*)(q + 0x2c), 0, 0x267, 0, 0);
        p[0x88] = 0x12;
    }
}

extern "C" void fn_800C7E94(u8* p) {
    s32 r = fn_800F0C44(lbl_802B7CA0, *(void**)(p + 0x90), lbl_802B7CA0[0x1370]);
    if (r == -1) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), lbl_8028846C, 0x42d, &lbl_802FD3D8, lbl_802886DC);
        fn_80007AB8(lbl_8028846C, 0x42d, &lbl_802FD3DC);
    }
    fn_80017248(*(u8**)(p + 0x90), lbl_802B7CA0[0x1370]);
    fn_800161C0(g_mDoMemCd_control, *(void**)(p + 0x90), 0x1fa4, 0);
    *(void**)(p + 0x94) = fn_80016320(g_mDoMemCd_control);
}

extern "C" void dNavi_startSe(s32, s32);
extern "C" void fn_800C7F54(u8* p) {
    *(void**)(p + 0x94) = fn_80016320(g_mDoMemCd_control);
    s32 result = *(s32*)(p + 0x94);
    if (!result) return;
    if (result == 1) {
        dNavi_startStreamVoice(0x54);
        dNavi_startSe(0xac, 0);
        *(u64*)(lbl_802B7CA0 + 0x1378) = *(u64*)(g_mDoMemCd_control + 0x1fd0);
        lbl_802B7CA0[0x1371] = 0;
        lbl_802B7CA0[0x1372] = 0;
        NaviMessage_setPicturePanes(*(void**)(p + 0xc), 0, 0, 0, 0);
        u8* q = p + ((p[0x40] ^ 1) * 4);
        NaviMessage_writeText(*(void**)(p + 0xc), *(u32*)(q + 0x38), 0, *(u32*)(q + 0x2c), 0, 0x261, 0, 0);
        lbl_802B7CA0[0x141b] = 1;
        lbl_802B7CA0[0x141c] = 1;
        p[0x8d] = 13;
        p[0x88] = 9;
    } else if (result == 2) {
        dNavi_startStreamVoice(0x55);
        NaviMessage_setPicturePanes(*(void**)(p + 0xc), 0, 0, 0, 0);
        u8* q = p + ((p[0x40] ^ 1) * 4);
        NaviMessage_writeText(*(void**)(p + 0xc), *(u32*)(q + 0x38), 0, *(u32*)(q + 0x2c), 0, 0x25f, 0, 0);
        p[0x8d] = 13;
        p[0x88] = 10;
    }
    lbl_802B7CA0[0x141d] = 1;
}

extern "C" void fn_800C80D0(u8* p) {
    s32 r = fn_800C93F4(p, *(s16*)(p + 0x86), lbl_802C567C[0x1e], 0);
    (*(s16*)(p + 0x86))++;
    if (r == 1 && dNavi_getPlayingVoice() == 0) {
        *(s16*)(p + 0x86) = 0;
        p[0x40] ^= 1;
        NaviMessage_setPicturePanes(*(void**)(p + 0xc), 0, 0, 0, 0);
        u8* q = p + ((p[0x40] ^ 1) * 4);
        NaviMessage_writeText(*(void**)(p + 0xc), *(u32*)(q + 0x38), 0, *(u32*)(q + 0x2c), 0, 0x260, 0, 0);
        p[0x8b] = lbl_802C567C[0x2b];
        p[0x88] = 0xb;
    }
}

extern "C" void fn_800C81A8(u8* p) {
    s32 r = fn_800C93F4(p, *(s16*)(p + 0x86), lbl_802C567C[0x1e], 0);
    (*(s16*)(p + 0x86))++;
    if (r == 1 && dNavi_getPlayingVoice() == 0) {
        *(s16*)(p + 0x86) = 0;
        p[0x40] ^= 1;
        p[0x8b] = lbl_802C567C[0x2b];
        p[0x88] = 0xb;
    }
}

extern "C" void fn_800C8234(u8* p) {
    if (p[0x8b] != 0) {
        p[0x8b]--;
    } else {
        p[0x8d] = 2;
        p[0x8b] = 8;
        p[0x88] = 0xc;
    }
}

extern "C" void fn_800C8268(u8* p) {
    u16 pressed = 0;
    if (p[0x8b] != 0) {
        p[0x8b]--;
        return;
    }
    for (int i = 0; i < NAVI_PAD_NUM; ++i) {
        u8 player = i;
        if ((1 << player) & lbl_802BB0FC[0xec]) {
            NaviPad* pad = &((NaviPad*)g_naviPads)[i];
            pressed |= pad->trig.start | (pad->trig.a | pad->trig.b);
        }
    }
    if (pressed) {
        fn_8002F358(0xa5, 0);
        p[0x8d] = 0xc;
        if (*(s32*)(p + 0x94) == 1) {
            p[0x88] = 0xd;
        } else {
            p[0x88] = 0x15;
            p[0x8c] = 2;
        }
    }
}

#pragma push
#pragma use_lmw_stmw off
extern "C" void fn_800C83E0(u8* p) {
    s32 done[2];
    s32 fade = fn_800C93F4(p, *(s16*)(p + 0x86), *(u8*)(lbl_802C567C + 0x1e), 0);
    for (s32 i = 0; i < 2; i++) {
        done[i] = fn_800C91A4(p, i, *(s16*)(p + 0x86), *(u8*)(lbl_802C567C + 0x24), 0, 0, *(f32*)(lbl_802C567C + 0x20), lbl_80300DD4);
    }
    (*(s16*)(p + 0x86))++;
    if (fade == 1 && done[0] == 1 && done[1] == 1) {
        dNavi_startStreamVoice(0x57);
        p[0x8d] = 2;
        *(s16*)(p + 0x86) = 0;
        p[0x40] ^= 1;
        (*(u8**)(p + 0x70))[0xb0] = 1;
        p[0x7c] = 0;
        fn_800C8DF4(p);
        fn_800C8D90(p);
        p[0x88] = 0xe;
    }
}

extern "C" void fn_800C84EC(u8* p) {
    u16 left = 0;
    u16 right = 0;
    u16 decide = 0;
    for (int i = 0; i < NAVI_PAD_NUM; ++i) {
        u8 player = i;
        if ((1 << player) & lbl_802BB0FC[0xec]) {
            NaviPad* pad = &((NaviPad*)g_naviPads)[i];
            left |= pad->repeat.left;
            right |= pad->repeat.right;
            decide |= pad->trig.a;
        }
    }

    if (decide) {
        (*(u8**)(p + 0x70))[0xb0] = 0;
        p[0x8d] = 1;
        if (p[0x7c] == 0) {
            dNavi_startSe(0xad, 0);
            dNavi_startStreamVoice(0x5a);
            p[0x8e] = 1;
            lbl_802B7CA0[0x141a] = 1;
            fn_8002F308(0x1e);
            p[0x88] = 0x16;
        } else {
            dNavi_startSe(0xab, 0);
            if (p[0x8a] != 0) {
                NaviMessage_setPicturePanes(*(void**)(p + 0xc), 0, 0, 0, 0);
                u8* q = p + ((p[0x40] ^ 1) * 4);
                NaviMessage_writeText(*(void**)(p + 0xc), *(u32*)(q + 0x38), 0, *(u32*)(q + 0x2c), 0, 0x2bb, 0, 0);
                p[0x88] = 0xf;
            } else {
                dNavi_startStreamVoice(0x5b);
                fn_8002F308(0x1e);
                p[0x8e] = 0;
                p[0x88] = 0x16;
            }
        }
    } else if (left) {
        if (p[0x7c] != 0) {
            dNavi_startSe(0xae, 0);
            dNavi_startStreamVoice(0x58);
            --p[0x7c];
            fn_800C8D90(p);
            fn_800C8DF4(p);
        }
    } else if (right) {
        if (p[0x7c] != 1) {
            dNavi_startSe(0xae, 0);
            dNavi_startStreamVoice(0x59);
            ++p[0x7c];
            fn_800C8D90(p);
            fn_800C8DF4(p);
        }
    }
    fn_800C8E40(p);
}

#pragma pop

extern "C" void fn_800C8790(u8* p) {
    char* base = lbl_802C567C;
    s32 r = fn_800C93F4(p, *(s16*)(p + 0x86), base[0x1e], 0);
    (*(s16*)(p + 0x86))++;
    if (r == 1) {
        *(s16*)(p + 0x86) = 0;
        p[0x8d] = 2;
        p[0x40] ^= 1;
        (*(u8**)(p + 0x70))[0xb0] = 1;
        p[0x7c] = 1;
        fn_800C8DF4(p);
        fn_800C8D90(p);
        p[0x88] = 0x10;
    }
}

extern "C" void fn_8002F308(s32 a);
extern "C" void fn_80058A28(s32 a);
extern "C" void fn_800C8E40(u8* p);
extern "C" void fn_800C8828(u8* p) {
    u16 left = 0;
    u16 right = 0;
    u16 decide = 0;
    for (int i = 0; i < NAVI_PAD_NUM; ++i) {
        u8 player = i;
        if ((1 << player) & lbl_802BB0FC[0xec]) {
            NaviPad* pad = &((NaviPad*)g_naviPads)[i];
            left |= pad->repeat.left;
            right |= pad->repeat.right;
            decide |= pad->trig.a;
        }
    }

    if (decide) {
        p[0x8d] = 1;
        (*(u8**)(p + 0x70))[0xb0] = 0;
        if (p[0x7c] == 0) {
            dNavi_startSe(0xad, 0);
            dNavi_startStreamVoice(0x5b);
            fn_8002F308(0x1e);
            p[0x8b] = 0xf;
            fn_80058A28(0x70);
            p[0x88] = 0x17;
        } else {
            p[0x8f] = 0;
            p[0x8a] = 0;
            dNavi_startSe(0xab, 0);
            dNavi_startStreamVoice(0x4f);
            NaviMessage_setPicturePanes(*(void**)(p + 0xc), 0, 0, 0, 0);
            u8* q = p + ((p[0x40] ^ 1) * 4);
            NaviMessage_writeText(*(void**)(p + 0xc), *(u32*)(q + 0x38), 0, *(u32*)(q + 0x2c), 0, 0x267, 0, 0);
            p[0x88] = 0x11;
        }
    } else if (left) {
        if (p[0x7c] != 0) {
            dNavi_startSe(0xae, 0);
            --p[0x7c];
            fn_800C8D90(p);
            fn_800C8DF4(p);
        }
    } else if (right) {
        if (p[0x7c] != 1) {
            dNavi_startSe(0xae, 0);
            ++p[0x7c];
            fn_800C8D90(p);
            fn_800C8DF4(p);
        }
    }
    fn_800C8E40(p);
}

extern "C" void fn_800C8A98(u8* p) {
    char* base = lbl_802C567C;
    s32 r = fn_800C93F4(p, *(s16*)(p + 0x86), base[0x1e], 0);
    (*(s16*)(p + 0x86))++;
    if (r == 1) {
        p[0x8d] = 2;
        *(s16*)(p + 0x86) = 0;
        p[0x40] ^= 1;
        (*(u8**)(p + 0x70))[0xb0] = 1;
        p[0x7c] = 0;
        fn_800C8DF4(p);
        fn_800C8D90(p);
        p[0x88] = 0;
    }
}

extern "C" void fn_800C8B30(void* param_1)
{
    char* base = lbl_802C567C;
    int local_18[2];
    int i = 0;
    
    do {
        s16 val = *(s16*)((char*)param_1 + 0x86);
        u8 byte_val = (u8)base[0x24];
        f32 fval = *(f32*)(base + 0x20);
        f32 fval2 = lbl_80300DD4;
        local_18[i] = 0;
        i++;
    } while (i < 2);
    
    s16 val = *(s16*)((char*)param_1 + 0x86);
    u8 byte_val = (u8)base[0x1e];
    int result = fn_800C93F4(param_1, val, byte_val, 0);
    
    *(s16*)((char*)param_1 + 0x86) = val + 1;
    
    if (result == 1 && local_18[0] == 1 && local_18[1] == 1) {
        *(u8*)((char*)param_1 + 0x8d) = 2;
        *(s16*)((char*)param_1 + 0x86) = 0;
        *(u8*)((char*)param_1 + 0x40) ^= 1;
        *(u8*)((char*)param_1 + 0x8b) = 8;
        *(u8*)((char*)param_1 + 0x88) = 0x13;
    }
}

extern "C" void fn_800C8C2C(u8* p) {
    if (p[0x8b] != 0) {
        p[0x8b]--;
    } else {
        (*(u8**)(p + 0x70))[0xb0] = 1;
        p[0x7c] = 0;
        fn_800C8DF4(p);
        fn_800C8D90(p);
        p[0x88] = 0;
    }
}

extern "C" void fn_800C8C94(void) {}

extern "C" void fn_800C8C98(u8* p) {
    if (dNavi_getPlayingVoice() == 0) {
        fn_800C8D48(p, p[0x8e]);
    }
}

extern "C" void fn_800C8CD8(u8* param_1) {
    if (param_1[0x8b] != 0) {
        param_1[0x8b]--;
    } else if (dNavi_getPlayingVoice() == 0 && fn_80058A88(0x70) != 0) {
        fn_801CA690();
        g_mDoRst_reset = 1;
        param_1[0x88] = 0x15;
    }
}

extern "C" void fn_800C8D48(u8* param_1, s32 param_2) {
    s32 r = fn_80020384(lbl_802B7CA0 + 0x1388, param_2);
    if (r == 1) {
        param_1[0x88] = 0x15;
    }
}

extern "C" void fn_800C8D90(u8* param_1) {
    f32 off = 0.5f * param_1[0x7c];
    (*(VObj_800C8D90**)(param_1 + 0x70))->v2(*(f32*)(param_1 + 0x74) + off, *(f32*)(param_1 + 0x78));
}

extern "C" void fn_800C8DF4(u8* param_1) {
    param_1[0x7d] = 0;
    param_1[0x7e] = 1;
    (*(VObj_800C8D90**)(param_1 + 0x70))->v7(lbl_802C567C[0x27]);
}

extern "C" void fn_800C8E40(u8* p) {
    char* base = lbl_802C567C;
    f32 u, v;
    f32 r = fn_800C95E4(p, (u8)base[0x26], p[0x7d], 0);
    if (p[0x7e]) {
        r = lbl_80300DE8 - r;
    }
    (*(VObj_800C8D90**)(p + 0x70))->v7((u8)lbl_802C567C[0x28] + (u32)((f32)((u8)lbl_802C567C[0x27] - (u8)lbl_802C567C[0x28]) * r));
    if (p[0x7d] == 0) {
        p[0x7d] = base[0x26];
        p[0x7e] ^= 1;
    } else {
        p[0x7d]--;
    }
}

extern "C" s32 fn_800C8F24(u8* p, s16 t, u8 a, s32 b, s32 c, f32 x, f32 y) {
    if (t < 0) return 0;
    if (t > a) return 1;
    f32 rate = fn_800C95E4(p, a, t, b);
    f32 offset = rate * (y - x);
    VObj_800C91A4* pane = *(VObj_800C91A4**)(p + 0x1c);
    pane->SetPos(*(f32*)(p + 0x20), *(f32*)(p + 0x24) + (x + offset));
    if (c != 2) {
        if (c == 1) rate = lbl_80300DE8 - rate;
        (*(VObj_800C91A4**)(p + 0x1c))->SetAlpha(p[0x28] * rate);
        ((VObj_800C91A4**)(p + 0x2c))[p[0x40]]->SetAlpha((p + 0x34)[p[0x40]] * rate);
    }
    return 0;
}

#pragma use_lmw_stmw off
extern "C" s32 fn_800C908C(u8* p, s16 t, u8 a, s32 b, s32 c, f32 x, f32 y) {
    if (t < 0) return 0;
    if (t > a) return 1;
    f32 rate = fn_800C95E4(p, a, t, b);
    f32 offset = rate * (y - x);
    VObj_800C91A4* pane = *(VObj_800C91A4**)(p + 0x44);
    pane->SetPos(*(f32*)(p + 0x48), *(f32*)(p + 0x4c) + (x + offset));
    if (c != 2) {
        if (c == 1) rate = lbl_80300DE8 - rate;
        (*(VObj_800C91A4**)(p + 0x44))->SetAlpha(p[0x50] * rate);
    }
    return 0;
}
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw off
extern "C" int fn_800C91A4(u8* p, s32 idx, s16 t, u8 max, s32 b, s32 mode, f32 from, f32 to) {
    s32 n = idx;
    if (t < 0) {
        return 0;
    }
    if (t > max) {
        return 1;
    }
    f32 r = fn_800C95E4(p, max, t, b);
    s32 off = n * 4;
    f32 d = r * (to - from);
    VObj_800C91A4* o = *(VObj_800C91A4**)(p + off + 0x54);
    o->SetPos(*(f32*)(p + off + 0x5c), *(f32*)(p + off + 0x64) + (from + d));
    if (mode != 2) {
        if (mode == 1) {
            r = lbl_80300DE8 - r;
        }
        for (s32 i = 0; i < 3; i++) {
            u8 a = p[n + 0x6c];
            o = *(VObj_800C91A4**)(p + (off + 0x54));
            o->SetAlpha((s32)(a * r));
        }
    }
    return 0;
}

extern "C" s32 fn_800C92E0(u8* self, s16 frame, u8 frameNum, s32 curve, s32 fade) {
    if (frame < 0) {
        return 0;
    }
    if (frame > frameNum) {
        return 1;
    }
    f32 rate = fn_800C95E4(self, frameNum, frame, curve);
    if (fade != 2) {
        if (fade == 1) {
            rate = lbl_80300DE8 - rate; // 1.0f - rate
        }
        (*(VObj_800C91A4**)(self + 0x80))->SetAlpha((s32)(self[0x84] * rate));
        (*(VObj_800C91A4**)(self + 0x14))->SetAlpha((s32)(self[0x18] * rate));
    }
    return 0;
}

extern "C" int fn_800C93F4(void* self, s16 frame, u8 frameNum, int curve) {
    u8* p = (u8*)self;
    if (frame < 0) {
        return 0;
    }
    if (frame > frameNum) {
        return 1;
    }
    f32 rate = fn_800C95E4(p, frameNum, frame, curve);
    s32 nextSide = p[0x40] ^ 1;
    f32 nextAlpha = p[0x34 + nextSide];
    ((VObj_800C91A4**)(p + 0x2c))[nextSide]->SetAlpha((s32)(nextAlpha * rate));
    s32 shownSide = p[0x40];
    ((VObj_800C91A4**)(p + 0x2c))[shownSide]->SetAlpha((s32)(p[0x34 + shownSide] * (lbl_80300DE8 - rate)));
    return 0;
}

#pragma use_lmw_stmw reset
extern "C" void fn_800C9510(u8* p) {
    char* base = lbl_802B7CA0 + 0x1424;
    fn_80060794(base, base + 0x204, base + 0x208, p + 4);
}

extern "C" void* JUTAssertion_getSDevice(void);
extern "C" void NaviMessage_setPicturePanes(void* a, u32 b, u32 c, u32 d, u32 e);
extern "C" void NaviMessage_writeText(void* a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g, u32 h);
extern "C" void fn_800C8D90(u8* p);
extern "C" void fn_801E10DC(void);
extern "C" s32 fn_800C7018(u8* p);

extern "C" void fn_800C954C(u8* p) {
    VObj_800C954C* o = *(VObj_800C954C**)(p + 8);
    if (o != 0) {
        o->v0(1);
    }
    (*(VObj_800C954C**)(p + 0x10))->v7();
    char* base = lbl_802C567C;
    if (*(s8*)(base + 4) >= 0) {
        if (--*(s32*)(base + 8) == 0) {
            mDoHIO_deleteChild(g_mDoHIO_root + 4);
            *(s8*)(base + 4) = -1;
        }
    }
}

extern "C" void fn_800C980C(void* param_1) {
    VObj_800A1A64* obj = *(VObj_800A1A64**)(lbl_802B7CA0 + 0x1394);
    obj->v3();
    f32 c = lbl_80300DD4;
    fn_80179CB4(*(void**)((char*)param_1 + 4), obj, c, c);
}

extern "C" void* fn_800C9870(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80288750;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}
