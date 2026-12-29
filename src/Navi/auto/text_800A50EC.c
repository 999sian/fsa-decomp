#include "types.h"
extern "C" s32 fn_800AEF20(u8*, s16, u8, s32);
extern "C" void fn_800AC6BC(u8*);
#include "JSystem/J2D/J2DPicture.h"
struct PictureGroups_800AE094 {
    u8 pad[0x50];
    J2DPicture* small[6][4];
    J2DPicture* large[4][19];
};
#include "JSystem/J2D/J2DScreen.h"
extern "C" void fn_8017C0A8(J2DPicture*, JUtility::TColor, JUtility::TColor, JUtility::TColor, JUtility::TColor);

static inline void setPaneColors(J2DPicture* pane, JUtility::TColor color) {
    fn_8017C0A8(pane, color, color, color, color);
}
#include "Navi/d_pad.h"
struct VObj_800A1A64 {
    virtual void v0();
    virtual void v1();
    virtual void v2(f32 x, f32 y);
    virtual void v3();
    virtual void v4(f32 x, f32 y);
    virtual void v5();
    virtual void v6();
    virtual void v7(u8 a);
    virtual void v8();
    virtual void v9(u8 a);
};

// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x800a50ec-0x800b08f8 (97 functions). split_file divides it into the game's real files.

extern void* lbl_8028739C[];
extern "C" void fn_8015AB1C(void* ptr);
extern char lbl_802B7CA0[];
extern f32 lbl_80300BFC;
extern f32 lbl_80300C1C;
extern f32 lbl_80300C20;
extern f32 lbl_80300C18;
extern "C" f32 fn_800B0624(u8* p, s32 a, s32 b, s32 c);
extern "C" void fn_80179CB4(void*, void*, f32, f32);
extern "C" ResTIMG* fn_8015FDA8(void*, void*);
extern u8 lbl_802C5524[];
extern u8 g_mDoHIO_root[];
extern u8 g_mDoMemCd_control[];
extern u8 lbl_80287060[];
extern "C" s32 fn_800A7C3C(u8* p);
extern "C" void fn_801E10DC(void* p, void* q);
extern "C" void fn_800ACF58(u8* p);
extern "C" void fn_8015AB1C(void*);
extern "C" void mDoHIO_deleteChild(void*);
extern "C" s32 fn_800AEE04(u8* p, s16 frame, u8 frameNum, s32 curve);
extern "C" s32 fn_800AC208(u8* p);
extern "C" s32 fn_800AE784(void* p, s32 a, u8 b, f32 x, f32 y, s32 c, s32 d);
extern "C" void fn_80017248(u8* base, u8 idx);
extern "C" void fn_800161C0(void* a, void* b, u32 c, s32 d);
extern "C" s32 fn_80016320(void*);
extern "C" s32 fn_800ACDAC(void* p, s32 x);
extern "C" void NaviMessage_setPicturePanes(void*, u32, u32, s32, s32);
extern "C" void NaviMessage_writeText(void*, u32, s32, u32, s32, s32, s32, s32);
extern u8 g_mDoMemCd_control[];
extern u8 lbl_802BB0FC[];
extern "C" s32 fn_800AE60C(u8* p, s32 a, s16 b, u8 c, f32 d, f32 e, f32 f, f32 g, s32 h, s32 i);
extern "C" s32 fn_800AE8A4(void* p, s32 a, u8 b, s32 c, s32 d, f32 x, f32 y, f32 z, f32 w);
extern "C" void fn_800ACEE0(u8* p);
extern "C" void fn_800AC868(u8* p);
extern "C" s32 fn_800AC3CC(u8* p);
extern "C" void fn_800AC738(u8* p);
extern "C" void fn_8002F358(int, int);
extern "C" void dNavi_startStreamVoice(int);
extern "C" void dNavi_startSe(u32, int);
extern "C" s32 fn_800AE36C(u8* p, s16 t, u8 a, s32 b, s32 c, f32 x, f32 y);
extern "C" s32 fn_800AE9FC(u8* p, s16 t, u8 a, s32 curve, s32 fade, f32 start, f32 end);
extern "C" s32 fn_800AE484(u8* p, s32 idx, s16 frame, u8 frameNum, f32 startX, f32 endX, f32 startY, f32 endY, s32 curve, s32 fade);
extern "C" s32 fn_800AEB64(u8* p, s32 idx, s16 frame, u8 frameNum, s32 curve, s32 fade, f32 startY, f32 endY);
extern "C" s32 fn_800AECB4(u8* p, s32 idx, s16 frame, u8 frameNum, s32 curve, s32 fade, f32 startY, f32 endY);
extern "C" void fn_800AC8CC(u8* p);
extern "C" void fn_800A923C(u8* p, s32 x);
extern "C" void fn_800AD488(u8* p, u8 a, s32 b);
extern "C" s32 fn_800A91C8(u8* p, s32 mode, f32 a, f32 b);
extern "C" void fn_800A77B8(u8*);
extern "C" void fn_800A53D8(u8*);
extern "C" void fn_8002F228(s32);
extern u8 lbl_802FEE3F;
extern "C" void fn_800A50EC(u8* p) {
    *(void**)p = lbl_8028739C;
    *(s8*)(p + 0x4) = -1;
    *(s32*)(p + 0x8) = 0;
    *(f32*)(p + 0xc) = -300.0f;
    p[0x10] = 10;
    *(f32*)(p + 0x14) = -50.0f;
    p[0x18] = 10;
    p[0x19] = 6;
    *(f32*)(p + 0x1c) = 80.0f;
    p[0x20] = 10;
    p[0x21] = 4;
    p[0x22] = 10;
    *(f32*)(p + 0x24) = 10.0f;
    *(f32*)(p + 0x28) = 186.0f;
    *(f32*)(p + 0x2c) = 118.0f;
    *(f32*)(p + 0x30) = 50.0f;
    p[0x34] = 10;
    p[0x35] = 4;
    *(f32*)(p + 0x38) = 70.0f;
    *(f32*)(p + 0x3c) = 150.0f;
    *(f32*)(p + 0x40) = 70.0f;
    p[0x44] = 10;
    p[0x45] = 4;
    p[0x46] = 10;
    *(f32*)(p + 0x48) = 100.0f;
    p[0x4c] = 10;
    *(f32*)(p + 0x50) = 300.0f;
    *(f32*)(p + 0x54) = 100.0f;
    p[0x58] = 10;
    p[0x59] = 30;
    p[0x5a] = 200;
    p[0x5b] = 0;
    p[0x5c] = 30;
    p[0x5d] = 200;
    p[0x5e] = 0;
    p[0x5f] = 30;
    p[0x60] = 200;
    p[0x61] = 0;
    p[0x62] = 15;
    *(f32*)(p + 0x64) = 160.0f;
    p[0x68] = 180;
    *(f32*)(p + 0x6c) = 20.0f;
    *(s16*)(p + 0x6a) = 600;
}

extern char lbl_80286DD8[];
extern void* lbl_802FEC88;
extern char lbl_802FD2A0[3];
extern char lbl_802FD2A4[5];
extern "C" s8 mDoHIO_createChild(void*, char*, void*);
extern "C" void* __nw__FUl(u32);
extern "C" void* J2DScreen_ctor(void*);
extern "C" void* JUTAssertion_getSDevice(void);
extern "C" void JUTAssertion_showAssert_f(void*, char*, s32, char*, char*, ...);
extern "C" void J2DScreen_setPriority(void*, char*, u32, void*);
extern "C" void fn_8000829C(u8, u8);
extern "C" void fn_800A54E8(void*);
extern "C" void fn_800A5200(u8* p) {
    char* strBase = lbl_80286DD8;
    u8* hio = lbl_802C5524;
    u8* self = p;
    if ((s8)hio[4] < 0) {
        hio[4] = mDoHIO_createChild(g_mDoHIO_root + 4, strBase + 0x40, hio);
    }
    *(s32*)(lbl_802C5524 + 8) += 1;
    *(void**)(self + 4) = lbl_802FEC88;
    void* screen = __nw__FUl(0x118);
    if (screen != 0) {
        screen = J2DScreen_ctor(screen);
    }
    *(void**)(self + 0xc) = screen;
    if (*(void**)(self + 0xc) == 0) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), strBase + 0x4c, 0x10d, lbl_802FD2A0, strBase + 0x60);
        OSPanic(strBase + 0x4c, 0x10d, lbl_802FD2A4);
    }
    J2DScreen_setPriority(*(void**)(self + 0xc), strBase + 0x74, 0x100000, *(void**)(self + 4));
    *(void**)(self + 0x14) = __nw__FUl(0x9b8);
    fn_8000829C(0x14, 0xa);
    fn_800A54E8(self);
    *(s32*)(self + 0x3ec) = 0;
    *(s32*)(self + 0x3e0) = *(s16*)(lbl_802C5524 + 0x6a);
    self[0x3dd] = 0;
    self[0x3b0] = 0;
}

extern "C" void fn_800A5338(u8* p)
{
    fn_800A77B8(p);
    fn_800A53D8(p);
    (*(u8**)(p + 0xb0))[0xb0] = 1;
    (*(u8**)(p + 0x50))[0xb0] = 1;
    (*(u8**)(p + 0xfc))[0xb0] = 1;
    (*(u8**)(p + 0x60))[0xb0] = 1;
    (*(u8**)(p + 0x148))[0xb0] = 1;
    (*(u8**)(p + 0x70))[0xb0] = 1;
    *(s32*)(p + 0x3e0) = *(s16*)(lbl_802C5524 + 0x6a);
    p[0x3dd] = 0;
    p[0x3ac] = 0;
    if (lbl_802FEE3F == 0) {
        fn_8002F228(0x25);
        lbl_802FEE3F = 1;
    }
}

extern "C" void fn_800AC658(u8*);
extern "C" void fn_800AD010(u8*);
extern "C" void fn_800A53D8(u8* p)
{
    p[0x3d3] = 0;
    fn_800AC658(p);
    (*(u8**)(p + 0x3b8))[0xb0] = 0;
    (*(u8**)(p + 0x3c4))[0xb0] = 0;
    p[0x3e7] = 0;
    p[0x3e8] = 0;
    p[0x3e9] = 0;
    if (*(void**)(p + 0x3ec)) {
        fn_800AD010(p);
    }
    p[0x3d2] = 0;
    p[0x4c] = 0;
    ((VObj_800A1A64**)(p + 0x38))[p[0x4c]]->v7(255);
    ((VObj_800A1A64**)(p + 0x38))[p[0x4c] ^ 1]->v7(0);
    NaviMessage_setPicturePanes(*(void**)(p + 0x10), 0, 0, 0, 0);
    u8* q = p + p[0x4c] * 4;
    NaviMessage_writeText(*(void**)(p + 0x10), *(u32*)(q + 0x44), 0, *(u32*)(q + 0x38), 0, 0x226, 0, 0);
    p[0x3da] = 0;
}

extern "C" void fn_800A77A0(u32* param_1, u8* param_2) {
    *param_1 = *(u32*)(param_2 + 0x148);
}

extern "C" void fn_800A77AC(u32* param_1, u8* param_2) {
    *param_1 = *(u32*)(param_2 + 0x14c);
}

#pragma push
#pragma use_lmw_stmw off
extern "C" void fn_800A77B8(u8* p) {
    s32 i;
    *(s16*)(p + 0x3d8) = 0;
    (*(J2DPane**)(p + 0xa4))->hide();
    (*(J2DPane**)(p + 0x384))->hide();
    fn_800AE36C(p, *(s16*)(p + 0x3d8), lbl_802C5524[0x10], 0, 0, lbl_802C5524[0x10], 0.0f);
    fn_800AE9FC(p, *(s16*)(p + 0x3d8), lbl_802C5524[0x18], 0, 0, *(f32*)(lbl_802C5524 + 0x14), 0.0f);
    for (i = 0; i < 3; i++) {
        fn_800AE484(p, i, *(s16*)(p + 0x3d8), lbl_802C5524[0x20], *(f32*)(lbl_802C5524 + 0x1c), 0.0f, 0.0f, 0.0f, 0, 0);
        fn_800AE60C(p, i, *(s16*)(p + 0x3d8), lbl_802C5524[0x34], 0.0f, 0.0f, *(f32*)(lbl_802C5524 + i * 4 + 0x28), 0.0f, 0, 0);
    }
    for (i = 0; i < 4; i++) {
        fn_800AEB64(p, i, *(s16*)(p + 0x3d8), lbl_802C5524[0x44], 0, 0, *(f32*)(lbl_802C5524 + 0x40), 0.0f);
    }
    (*(J2DPane**)(p + 0x2e4))->hide();
    (*(J2DPane**)(p + 0x2f4))->hide();
    (*(J2DPane**)(p + 0x304))->hide();
    (*(J2DPane**)(p + 0x314))->hide();
    for (i = 0; i < 2; i++) {
        fn_800AECB4(p, i, *(s16*)(p + 0x3d8), lbl_802C5524[0x44], 0, 0, *(f32*)(lbl_802C5524 + 0x54), 0.0f);
    }
    (*(J2DPane**)(p + 0x348))->hide();
    (*(J2DPane**)(p + 0x358))->hide();
    fn_800AE784(p, *(s16*)(p + 0x3d8), lbl_802C5524[0x4c], *(f32*)(lbl_802C5524 + 0x50), 0.0f, 0, 0);
    (*(J2DPane**)(p + 0x390))->hide();
    fn_800AE8A4(p, *(s16*)(p + 0x3d8), lbl_802C5524[0x4c], 0, 0, *(f32*)(lbl_802C5524 + 0x50), 0.0f, 0.0f, 0.0f);
    (*(J2DPane**)(p + 0x244))->hide();
}
#pragma pop

#pragma push
#pragma use_lmw_stmw off
extern "C" s32 fn_800A79FC(u8* p) {
    s32 finished = 0;
    s32 doneA[3];
    s32 doneB[3];
    if (*(s16*)(p + 0x3d8) == 0) {
        fn_8002F358(0xa4, 0);
    }
    s32 r0 = fn_800AE36C(p, *(s16*)(p + 0x3d8), lbl_802C5524[0x10], 0, 0, *(f32*)(lbl_802C5524 + 0xc), 0.0f);
    s32 r1 = fn_800AE9FC(p, *(s16*)(p + 0x3d8) - lbl_802C5524[0x19], lbl_802C5524[0x18], 0, 0, *(f32*)(lbl_802C5524 + 0x14), 0.0f);
    for (s32 i = 0; i < 3; i++) {
        doneA[i] = fn_800AE484(p, i, *(s16*)(p + 0x3d8) - lbl_802C5524[0x21] * i, lbl_802C5524[0x20], -*(f32*)(lbl_802C5524 + 0x1c), 0.0f, 0.0f, 0.0f, 0, 0);
        doneB[i] = fn_800AE60C(p, i, *(s16*)(p + 0x3d8) - lbl_802C5524[0x35] * i, lbl_802C5524[0x34], 0.0f, 0.0f, *(f32*)(lbl_802C5524 + i * 4 + 0x28), 0.0f, 0, 0);
    }
    (*(s16*)(p + 0x3d8))++;
    if (r0 == 1 && r1 == 1 && doneA[0] == 1 && doneA[1] == 1 && doneA[2] == 1 && doneB[0] == 1 && doneB[1] == 1 && doneB[2] == 1) {
        *(s16*)(p + 0x3d8) = 0;
        (*(u8**)(p + 0xa4))[0xb0] = 1;
        fn_800AC738(p);
        dNavi_startStreamVoice(8);
        p[0x3da] = 2;
        finished = 1;
    }
    return finished;
}
#pragma pop

extern "C" s32 fn_800A7BF8(u8* p) {
    switch (p[0x3d2]) {
    case 2:
        return 1;
    case 1:
        return fn_800A7C3C(p);
    }
}

#pragma use_lmw_stmw off
extern "C" s32 fn_800A7C3C(u8* p) {
    extern f32 lbl_80300C08;
    u8* hio = lbl_802C5524;
    s32 finished = 0;
    s32 done[4];
    if (*(s16*)(p + 0x3d8) == hio[0x19]) fn_8002F358(0xa6, 0);
    s32 a = fn_800AE36C(p, *(s16*)(p + 0x3d8) - hio[0x19], lbl_802C5524[0x10], 0, 1, lbl_80300BFC, *(f32*)(lbl_802C5524 + 0xc));
    s32 b = fn_800AE9FC(p, *(s16*)(p + 0x3d8), lbl_802C5524[0x18], 0, 1, lbl_80300BFC, *(f32*)(lbl_802C5524 + 0x14));
    u32 idx = p[0x3b0];
    s32 c = fn_800AE484(p, idx, *(s16*)(p + 0x3d8), lbl_802C5524[0x20], lbl_80300BFC, *(f32*)(lbl_802C5524 + 0x1c), lbl_80300C08 * idx, lbl_80300C08 * idx, 0, 1);
    idx = p[0x3b0];
    s32 d = fn_800AE60C(p, idx, *(s16*)(p + 0x3d8), lbl_802C5524[0x34], lbl_80300BFC, *(f32*)(lbl_802C5524 + 0x1c), lbl_80300C08 * idx, lbl_80300C08 * idx, 0, 1);
    for (s32 i = 0; i < 4; i++) {
        done[i] = fn_800AEB64(p, i, *(s16*)(p + 0x3d8) - lbl_802C5524[0x45] * i, lbl_802C5524[0x44], 0, 1, lbl_80300BFC, *(f32*)(lbl_802C5524 + 0x40));
    }
    s32 slide = fn_800AE8A4(p, *(s16*)(p + 0x3d8), lbl_802C5524[0x4c], 0, 1, lbl_80300BFC, *(f32*)(lbl_802C5524 + 0x50), lbl_80300BFC, lbl_80300BFC);
    (*(s16*)(p + 0x3d8))++;
    if (a == 1 && c == 1 && d == 1 && b == 1 && slide == 1 && done[0] == 1 && done[1] == 1 && done[2] == 1 && done[3] == 1) {
        finished = 1;
        *(s16*)(p + 0x3d8) = 0;
        (*(J2DPane**)(p + 0x2e4))->hide();
        (*(J2DPane**)(p + 0x2f4))->hide();
        (*(J2DPane**)(p + 0x304))->hide();
        (*(J2DPane**)(p + 0x314))->hide();
    }
    return finished;
}
#pragma use_lmw_stmw reset

extern "C" void fn_800A7EBC(u8* p) {
    u8 st;
    p[0x3da] = 0;
    st = g_mDoMemCd_control[0x1fa6];
    if ((st == 0 || st == 1) && p[0x3d3] == 0) {
        p[0x3d2] = 2;
        p[0x3da] = 1;
        p[0x3ac] = 0x2a;
    } else {
        fn_801E10DC(p, lbl_80287060 + p[0x3ac] * 12);
        fn_800ACF58(p);
    }
    g_mDoMemCd_control[0x1fa6] = 2;
}

#pragma push
#pragma fp_contract off
extern "C" void fn_800A84A8(u8* p) {
    u8* tbl = lbl_802C5524;
    f32 fn_800B0624(u8*, u8, s16, s32);
    f32 t = fn_800B0624(p, tbl[0x22], *(s16*)(p + 0x3d8), 5);
    *(f32*)(p + 0x9c) = (s8)p[0xa0] * (*(f32*)(lbl_802C5524 + 0x24) * t);
    int i = p[0x3b0];
    f32 y = ((f32*)(p + 0x8c))[i];
    VObj_800A1A64* obj = ((VObj_800A1A64*(*)[4])(p + 0x50))[i][0];
    obj->v2(((f32*)(p + 0x80))[i], y + *(f32*)(p + 0x9c));
    obj = *(VObj_800A1A64**)(p + 0xa4);
    obj->v2(*(f32*)(p + 0xa8), *(f32*)(p + 0x9c) + (*(f32*)(p + 0xac) + 68.0f * (f32)p[0x3b0]));
    (*(s16*)(p + 0x3d8))++;
    if (*(s16*)(p + 0x3d8) > tbl[0x22]) {
        *(s16*)(p + 0x3d8) = 0;
        p[0x3ac] = 0;
    }
}

#pragma use_lmw_stmw off
extern "C" void fn_800A85D8(u8* p) {
    s32 ready = fn_800AC3CC(p);
    s32 done[4];
    for (s32 i = 0; i < 4; i++) {
        done[i] = fn_800AEB64(p, i, *(s16*)(p + 0x3d8) - lbl_802C5524[0x45] * i, lbl_802C5524[0x44], 0, 0, *(f32*)(lbl_802C5524 + 0x40), lbl_80300BFC);
    }
    s32 slide = fn_800AE8A4(p, *(s16*)(p + 0x3d8), lbl_802C5524[0x4c], 0, 0, *(f32*)(lbl_802C5524 + 0x50), lbl_80300BFC, lbl_80300BFC, lbl_80300BFC);
    (*(s16*)(p + 0x3d8))++;
    if (ready == 1 && slide == 1 && done[0] == 1 && done[1] == 1 && done[2] == 1 && done[3] == 1) {
        *(s16*)(p + 0x3d8) = 0;
        fn_800AC8CC(p);
        p[0x3ad] = 0;
        fn_800AC868(p);
        (*(u8**)(p + 0x384))[0xb0] = 1;
        if ((p[0x3e9] & 7) & (1 << p[0x3b0])) {
            if (*(u32*)(lbl_802BB0FC + 0x40) & 2) {
                (*(u8**)(p + 0x3b8))[0xb0] = 1;
            } else {
                (*(u8**)(p + 0x3c4))[0xb0] = 1;
            }
            fn_800ACEE0(p);
        }
        p[0x3ac] = 4;
    }
}
#pragma use_lmw_stmw reset
extern "C" s32 fn_800AC3CC(u8* p);
extern "C" s32 fn_800AECB4(u8* p, s32 idx, s16 frame, u8 frameNum, s32 curve, s32 fade, f32 startY, f32 endY);
extern "C" void fn_800AC9FC(u8* p);
#pragma use_lmw_stmw off
extern "C" void fn_800A8760(u8* p) {
    s32 done[2];
    s32 i;
    s32 fade;
    s32 slide;
    s32 ready = fn_800AC3CC(p);
    for (i = 0; i < 2; i++) {
        done[i] = fn_800AECB4(p, i, *(s16*)(p + 0x3d8) - lbl_802C5524[0x45] * i, lbl_802C5524[0x44], 0, 0, *(f32*)(lbl_802C5524 + 0x54), lbl_80300BFC);
    }
    slide = fn_800AE784(p, *(s16*)(p + 0x3d8), lbl_802C5524[0x4c], *(f32*)(lbl_802C5524 + 0x50), lbl_80300BFC, 0, 0);
    u8* tbl = lbl_802C5524;
    s32 frame = *(s16*)(p + 0x3d8);
    fade = fn_800AEE04(p, frame, tbl[0x58], 1);
    (*(s16*)(p + 0x3d8))++;
    if (ready == 1 && done[0] == 1 && done[1] == 1 && slide == 1 && fade == 1) {
        *(s16*)(p + 0x3d8) = 0;
        p[0x3da] = 2;
        p[0x3b3] = 1;
        (*(u8**)(p + 0x384))[0xb0] = 1;
        fn_800AC8CC(p);
        fn_800AC9FC(p);
        p[0x4c] ^= 1;
        p[0x3ac] = 0x1a;
    }
}
#pragma use_lmw_stmw reset
extern "C" void fn_800A8FC0(u8* p)
{
    f32 z = lbl_80300BFC;
    f32 a = *(f32*)(lbl_802C5524 + 0x64);
    if (fn_800A91C8(p, 1, z, a) == 1) {
        *(u32*)(lbl_802BB0FC + 0x40) &= ~2;
        fn_800A923C(p, 0);
        fn_800AD488(p, p[0x3b0], 0);
        p[0x3ac] = 6;
    }
}

extern "C" void fn_800A9040(u8* p)
{
    f32 c = lbl_80300BFC;
    u8* tbl = lbl_802C5524;
    f32 a = *(f32*)(tbl + 0x64);
    if (fn_800A91C8(p, 0, -a, c) == 1) {
        *(u8*)(*(u8**)(p + 0x3c4) + 0xb0) = 1;
        fn_800ACEE0(p);
        *(u8*)(*(u8**)(p + 0x384) + 0xb0) = 1;
        fn_800AC8CC(p);
        p[0x3da] = 2;
        p[0x3ac] = 4;
    }
}

extern "C" void fn_800A90C4(u8* p)
{
    f32 z = lbl_80300BFC;
    f32 a = *(f32*)(lbl_802C5524 + 0x64);
    if (fn_800A91C8(p, 1, z, -a) == 1) {
        *(u32*)(lbl_802BB0FC + 0x40) |= 2;
        fn_800A923C(p, 1);
        fn_800AD488(p, p[0x3b0], 1);
        p[0x3ac] = 8;
    }
}

extern "C" void fn_800A9148(u8* p)
{
    f32 z = lbl_80300BFC;
    f32 a = *(f32*)(lbl_802C5524 + 0x64);
    if (fn_800A91C8(p, 0, a, z) == 1) {
        *(u8*)(*(u8**)(p + 0x3b8) + 0xb0) = 1;
        fn_800ACEE0(p);
        *(u8*)(*(u8**)(p + 0x384) + 0xb0) = 1;
        fn_800AC8CC(p);
        p[0x3da] = 2;
        p[0x3ac] = 4;
    }
}

extern "C" s32 fn_800A91C8(u8* p, s32 mode, f32 a, f32 b)
{
    u8* tbl = lbl_802C5524;
    s32 r = fn_800AE8A4(p, *(s16*)(p + 0x3d8), tbl[0x4c], 0, mode, a, b, lbl_80300BFC, lbl_80300BFC);
    *(s16*)(p + 0x3d8) = *(s16*)(p + 0x3d8) + 1;
    if (r == 1) {
        *(s16*)(p + 0x3d8) = 0;
        return 1;
    }
    return 0;
}

extern "C" void fn_800A923C(u8* p, s32 x) {
    J2DPicture* pic = (J2DPicture*)(*(J2DScreen**)(p + 0xc))->search('r_kami');
    if (x != 0) {
        pic->setBlackWhite(JUtility::TColor(0xb4, 0x78, 0, 0), JUtility::TColor(0xb4, 0x78, 0, 0xff));
    } else {
        pic->setBlackWhite(JUtility::TColor(0x6e, 0xaa, 0, 0), JUtility::TColor(0x6e, 0xaa, 0, 0xff));
    }
}

extern "C" s32 fn_800A9340(u8* p, u8* a, u8* b)
{
    u8 t0 = a[0];
    u8 t1 = a[1];
    p[0x14c] = t0;
    u8 t2 = a[2];
    p[0x14d] = t1;
    u8 t3 = a[3];
    p[0x14e] = t2;
    u8 t4 = b[0];
    p[0x14f] = t3;
    u8 t5 = b[1];
    p[0x148] = t4;
    u8 t6 = b[2];
    p[0x149] = t5;
    u8 t7 = b[3];
    p[0x14a] = t6;
    p[0x14b] = t7;
    return 1;
}

#pragma use_lmw_stmw off
extern "C" void fn_800A9388(u8* p) {
    s32 a[3], b[3], c[4];
    s32 i, j;
    for (i = 0; i < 4; i++) {
        c[i] = fn_800AEB64(p, i, *(s16*)(p + 0x3d8) - lbl_802C5524[0x45] * i, lbl_802C5524[0x44], 0, 1, 0.0f, *(f32*)(lbl_802C5524 + 0x40));
    }
    j = 0;
    for (i = 0; i < 3; i++) {
        if (i == p[0x3b0]) {
            a[i] = 1;
            b[i] = 1;
        } else {
            f32 y = *(f32*)(p + i * 4 + 0x238) + *(f32*)(lbl_802C5524 + 0x6c);
            a[i] = fn_800AE484(p, i, *(s16*)(p + 0x3d8) - lbl_802C5524[0x21] * j, lbl_802C5524[0x20], *(f32*)(lbl_802C5524 + 0x1c), 0.0f, y, y, 0, 0);
            y = *(f32*)(p + i * 4 + 0x238) + *(f32*)(lbl_802C5524 + 0x6c);
            b[i] = fn_800AE60C(p, i, *(s16*)(p + 0x3d8) - lbl_802C5524[0x35] * j, lbl_802C5524[0x34], *(f32*)(lbl_802C5524 + 0x1c), 0.0f, y, y, 0, 0);
            j++;
        }
    }
    s32 d = fn_800AEE04(p, *(s16*)(p + 0x3d8), lbl_802C5524[0x58], 1);
    s32 e = fn_800AEF20(p, *(s16*)(p + 0x3d8), lbl_802C5524[0x58], 1);
    s32 f = fn_800AE8A4(p, *(s16*)(p + 0x3d8), lbl_802C5524[0x4c], 0, 1, 0.0f, *(f32*)(lbl_802C5524 + 0x50), 0.0f, 0.0f);
    (*(s16*)(p + 0x3d8))++;
    if (a[0] == 1 && a[1] == 1 && a[2] == 1 && b[0] == 1 && b[1] == 1 && b[2] == 1 &&
        c[0] == 1 && c[1] == 1 && c[2] == 1 && c[3] == 1 && d == 1 && e == 1 && f == 1) {
        (*(u8**)(p + 0x244))[0xb0] = 0;
        (*(u8**)(p + 0x2e4))[0xb0] = 0;
        (*(u8**)(p + 0x2f4))[0xb0] = 0;
        (*(u8**)(p + 0x304))[0xb0] = 0;
        (*(u8**)(p + 0x314))[0xb0] = 0;
        *(s16*)(p + 0x3d8) = 0;
        p[0x4c] ^= 1;
        p[0x3b4] = 0;
        (*(u8**)(p + 0xa4))[0xb0] = 1;
        fn_800AC738(p);
        fn_800AC6BC(p);
        p[0x3ac] = 10;
    }
}
#pragma use_lmw_stmw reset

extern "C" void fn_800A9B98(u8* p) {
    int i;
    switch (p[0x3b5]) {
    case 0: i = (u8)(p[0x3b4] + 1); break;
    case 1: i = (u8)(p[0x3b4] * 2); break;
    case 2: i = p[0x3b4]; break;
    }
    u8* tbl = lbl_802C5524;
    f32 fn_800B0624(u8*, u8, s16, s32);
    f32 t = fn_800B0624(p, tbl[0x22], *(s16*)(p + 0x3d8), 5);
    *(f32*)(p + 0x9c) = (s8)p[0xa0] * (*(f32*)(lbl_802C5524 + 0x24) * t);
    f32 y = ((f32*)(p + 0x8c))[i];
    VObj_800A1A64* obj = ((VObj_800A1A64*(*)[4])(p + 0x50))[i][0];
    obj->v2(((f32*)(p + 0x80))[i], *(f32*)(p + 0x9c) + (*(f32*)(lbl_802C5524 + 0x6c) + (y + ((f32*)(p + 0x238))[i])));
    obj = *(VObj_800A1A64**)(p + 0xa4);
    obj->v2(*(f32*)(p + 0xa8), *(f32*)(p + 0x9c) + (*(f32*)(p + 0xac) + (68.0f * (p[0x3b4] + 1) + *(f32*)(lbl_802C5524 + 0x6c))));
    (*(s16*)(p + 0x3d8))++;
    if (*(s16*)(p + 0x3d8) > tbl[0x22]) {
        *(s16*)(p + 0x3d8) = 0;
        p[0x3ac] = 10;
    }
}

#pragma use_lmw_stmw off
extern "C" void fn_800A9D44(u8* p) {
    extern f32 lbl_80300C08;
    s32 c[2];
    int i;
    f32 dest;
    if (!p[0x3b4]) dest = ((f32*)(p + 0x238))[p[0x3b6]];
    else if (p[0x3b5] == 2) dest = lbl_80300BFC;
    else dest = lbl_80300C08;
    s32 r0 = fn_800AE484(p, p[0x3b6], *(s16*)(p + 0x3d8), lbl_802C5524[0x20], lbl_80300BFC, lbl_80300BFC, ((f32*)(p + 0x238))[p[0x3b6]] + *(f32*)(lbl_802C5524 + 0x6c), dest + *(f32*)(lbl_802C5524 + 0x6c), 0, 2);
    s32 r1 = fn_800AE60C(p, p[0x3b6], *(s16*)(p + 0x3d8), lbl_802C5524[0x34], lbl_80300BFC, lbl_80300BFC, ((f32*)(p + 0x238))[p[0x3b6]] + *(f32*)(lbl_802C5524 + 0x6c), dest + *(f32*)(lbl_802C5524 + 0x6c), 0, 2);
    s32 r2 = fn_800AE484(p, p[0x3b7], *(s16*)(p + 0x3d8), lbl_802C5524[0x20], lbl_80300BFC, *(f32*)(lbl_802C5524 + 0x1c), ((f32*)(p + 0x238))[p[0x3b7]] + *(f32*)(lbl_802C5524 + 0x6c), ((f32*)(p + 0x238))[p[0x3b7]] + *(f32*)(lbl_802C5524 + 0x6c), 0, 1);
    s32 r3 = fn_800AE60C(p, p[0x3b7], *(s16*)(p + 0x3d8), lbl_802C5524[0x34], lbl_80300BFC, *(f32*)(lbl_802C5524 + 0x1c), ((f32*)(p + 0x238))[p[0x3b7]] + *(f32*)(lbl_802C5524 + 0x6c), ((f32*)(p + 0x238))[p[0x3b7]] + *(f32*)(lbl_802C5524 + 0x6c), 0, 1);
    for (i = 0; i < 2; i++) {
        c[i] = fn_800AECB4(p, i, (s16)(*(s16*)(p + 0x3d8) - lbl_802C5524[0x45] * i), lbl_802C5524[0x44], 0, 0, *(f32*)(lbl_802C5524 + 0x54), lbl_80300BFC);
    }
    s32 frames = lbl_802C5524[0x58];
    s32 fade = fn_800AEE04(p, *(s16*)(p + 0x3d8), frames, 1);
    s32 slide;
    if ((p[0x3e8] & 7) & (1 << p[0x3b6]))
        slide = fn_800AE784(p, *(s16*)(p + 0x3d8), lbl_802C5524[0x4c], *(f32*)(lbl_802C5524 + 0x50), lbl_80300BFC, 0, 0);
    else
        slide = fn_800AE8A4(p, *(s16*)(p + 0x3d8), lbl_802C5524[0x4c], 0, 0, *(f32*)(lbl_802C5524 + 0x50), lbl_80300BFC, lbl_80300BFC, lbl_80300BFC);
    (*(s16*)(p + 0x3d8))++;
    if (r0 == 1 && r1 == 1 && r2 == 1 && r3 == 1 && c[0] == 1 && c[1] == 1 && fade == 1 && slide == 1) {
        *(s16*)(p + 0x3d8) = 0;
        p[0x4c] ^= 1;
        p[0x3da] = 2;
        p[0x3dc] = 10;
        ((f32*)(p + 0x238))[p[0x3b6]] = dest;
        ((f32*)(p + 0x238))[p[0x3b7]] = lbl_80300BFC;
        p[0x3b3] = 1;
        (*(u8**)(p + 0x384))[0xb0] = 1;
        fn_800AC8CC(p);
        fn_800AC9FC(p);
        p[0x3ac] = 13;
    }
}
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw off
extern "C" void fn_800AA180(u8* p) {
    s32 done[2];
    for (s32 i = 0; i < 2; i++) {
        done[i] = fn_800AECB4(p, i, *(s16*)(p + 0x3d8) - lbl_802C5524[0x45] * i, lbl_802C5524[0x44], 0, 1, lbl_80300BFC, *(f32*)(lbl_802C5524 + 0x54));
    }
    u8* hio = lbl_802C5524;
    s16 frame = *(s16*)(p + 0x3d8);
    s32 fade = fn_800AEE04(p, frame, hio[0x58], 1);
    s32 slide;
    if ((p[0x3e8] & 7) & (1 << p[0x3b6])) {
        slide = fn_800AE784(p, *(s16*)(p + 0x3d8), lbl_802C5524[0x4c], lbl_80300BFC, -*(f32*)(lbl_802C5524 + 0x50), 0, 1);
    } else {
        slide = fn_800AE8A4(p, *(s16*)(p + 0x3d8), lbl_802C5524[0x4c], 0, 1, lbl_80300BFC, -*(f32*)(lbl_802C5524 + 0x50), lbl_80300BFC, lbl_80300BFC);
    }
    (*(s16*)(p + 0x3d8))++;
    if (done[0] == 1 && done[1] == 1 && fade == 1 && slide == 1) {
        *(s16*)(p + 0x3d8) = 0;
        p[0x4c] ^= 1;
        (*(u8**)(p + 0x244))[0xb0] = 0;
        (*(u8**)(p + 0x348))[0xb0] = 0;
        (*(u8**)(p + 0x358))[0xb0] = 0;
        NaviMessage_setPicturePanes(*(void**)(p + 0x10), 0, 0, 0, 0);
        u8* q = p + (p[0x4c] ^ 1) * 4;
        NaviMessage_writeText(*(void**)(p + 0x10), *(u32*)(q + 0x44), 0, *(u32*)(q + 0x38), 0, 0x22e, 0, 0);
        NaviMessage_writeText(*(void**)(p + 0x10), *(u32*)(p + 0x39c), 0, *(u32*)(p + 0x394), 0, 0x235, 0, 0);
        p[0x3ac] = 15;
    }
}
#pragma use_lmw_stmw reset

extern "C" void fn_800AA390(u8* p)
{
    s32 r1 = fn_800AEE04(p, *(s16*)(p + 0x3d8), lbl_802C5524[0x58], 1);
    s32 frame = *(s16*)(p + 0x3d8);
    s32 r2 = fn_800AE784(p, (s16)frame, lbl_802C5524[0x4c], *(f32*)(lbl_802C5524 + 0x50), lbl_80300BFC, 0, 0);
    *(s16*)(p + 0x3d8) = *(s16*)(p + 0x3d8) + 1;
    if (r1 == 1 && r2 == 1) {
        *(s16*)(p + 0x3d8) = 0;
        p[0x4c] ^= 1;
        p[0x3ac] = 0x10;
    }
}

extern "C" void* memcpy(void* dst, const void* src, unsigned long n);
extern "C" void fn_800AA43C(u8* p)
{
    u8* base = *(u8**)(p + 0x3ec) + 0x258;
    memcpy(base + p[0x3b6] * 0x9c4, base + p[0x3b5] * 0x9c4, 0x9c4);
    fn_80017248(*(u8**)(p + 0x3ec), p[0x3b6]);
    fn_800161C0(g_mDoMemCd_control, *(void**)(p + 0x3ec), 0x1fa4, 0);
    p[0x3ac] = 0x11;
}

extern "C" void fn_800AA4B8(u8* p)
{
    struct Obj {
        u8 pad0[0x44];
        u8* text[2];
        u8 idx;
    };
    s32 res = fn_80016320(g_mDoMemCd_control);
    if (res == 0) {
        return;
    }
    if (res == 2) {
        Obj* o = (Obj*)p;
        o->text[o->idx ^ 1][0] = 0;
        NaviMessage_setPicturePanes(*(void**)(p + 0x10), 0, 0, 0, 0);
        NaviMessage_writeText(*(void**)(p + 0x10), *(u32*)(p + 0x39c), 0, *(u32*)(p + 0x394), 0, 0x239, 0, 0);
        p[0x3ac] = 0x14;
    } else if (res == 1) {
        NaviMessage_setPicturePanes(*(void**)(p + 0x10), 0, 0, 0, 0);
        u8* q = p + ((p[0x4c] ^ 1) * 4);
        NaviMessage_writeText(*(void**)(p + 0x10), *(u32*)(q + 0x44), 0, *(u32*)(q + 0x38), 0, 0x22f, 0, 0);
        p[0x3ac] = 0x12;
    }
}

#pragma push
#pragma use_lmw_stmw off
extern "C" void fn_800AA5BC(u8* p) {
    s32 idx = p[0x3b6];
    s32 frame = *(s16*)(p + 0x3d8);
    f32 y = ((f32*)(p + 0x238))[p[0x3b6]];
    s32 r0 = fn_800AE60C(p, (u8)idx, frame, lbl_802C5524[0x34], 0.0f, 0.0f, y + *(f32*)(lbl_802C5524 + 0x6c), *(f32*)(lbl_802C5524 + 0x6c) + (y + *(f32*)(lbl_802C5524 + 0x38)), 0, 1);
    frame = *(s16*)(p + 0x3d8);
    s32 fade = fn_800AEE04(p, frame, lbl_802C5524[0x58], 1);
    frame = *(s16*)(p + 0x3d8);
    s32 slide = fn_800AE784(p, (s16)frame, lbl_802C5524[0x4c], 0.0f, -*(f32*)(lbl_802C5524 + 0x50), 0, 1);
    (*(s16*)(p + 0x3d8))++;
    if (r0 == 1 && fade == 1 && slide == 1) {
        *(s16*)(p + 0x3d8) = 0;
        fn_800AD010(p);
        fn_800AD488(p, p[0x3b6], ((p[0x3e9] & 7) & (1 << p[0x3b6])) != 0);
        bool used = ((p[0x3e9] & 7) & (1 << p[0x3b6])) != 0;
        fn_800A923C(p, used);
        (*(J2DPane**)(p + 0x390))->hide();
        (*(J2DPane**)(p + 0x244))->show();
        p[0x4c] ^= 1;
        p[0x3ac] = 0x13;
        dNavi_startSe(0xa2, 0);
    }
}
#pragma pop

extern "C" void fn_800AA824(u8* p) {
    u8* tbl = lbl_802C5524;
    u8 idx = p[0x3b6];
    s16 frame = *(s16*)(p + 0x3d8);
    f32 y = ((f32*)(p + 0x238))[idx];
    s32 r1 = fn_800AE60C(p, idx, frame, tbl[0x34], 0.0f, 0.0f, y + *(f32*)(tbl + 0x6c) - 68.0f,
                         y + *(f32*)(tbl + 0x6c), 0, 0);
    u8 count = lbl_802C5524[0x4c];
    f32 y2 = ((f32*)(p + 0x238))[p[0x3b6]];
    s32 r2 = fn_800AE8A4(p, *(s16*)(p + 0x3d8), count, 0, 0, 0.0f, 0.0f,
                         y2 + *(f32*)(tbl + 0x6c) - 68.0f, 0.0f);
    *(s16*)(p + 0x3d8) = *(s16*)(p + 0x3d8) + 1;
    if (r1 == 1 && r2 == 1) {
        *(s16*)(p + 0x3d8) = 0;
        p[0x3dc] = lbl_802C5524[0x68];
        p[0x3ac] = 0x15;
    }
}

extern "C" void fn_800F0D04(void*, void*, u8);
extern "C" void fn_800AA92C(u8* p)
{
    s32 r1 = fn_800AEE04(p, *(s16*)(p + 0x3d8), lbl_802C5524[0x58], 1);
    s32 frame = *(s16*)(p + 0x3d8);
    s32 r2 = fn_800AE784(p, (s16)frame, lbl_802C5524[0x4c], *(f32*)(lbl_802C5524 + 0x50), lbl_80300BFC, 0, 0);
    *(s16*)(p + 0x3d8) += 1;
    if (r1 == 1 && r2 == 1) {
        *(s16*)(p + 0x3d8) = 0;
        p[0x4c] ^= 1;
        p[0x3dc] = lbl_802C5524[0x68];
        p[0x3ac] = 0x28;
    }
}

extern "C" void fn_800AA9E8(u8* p)
{
    if (fn_800ACDAC(p, 1) == 1) {
        NaviMessage_setPicturePanes(*(void**)(p + 0x10), 0, 0, 0, 0);
        u8* q = p + ((p[0x4c] ^ 1) * 4);
        NaviMessage_writeText(*(void**)(p + 0x10), *(u32*)(q + 0x44), 0, *(u32*)(q + 0x38), 0, 0x226, 0, 0);
        p[0x3da] = 2;
        p[0x3ac] = 0x18;
    }
}

#pragma use_lmw_stmw off
extern "C" void fn_800AAA7C(u8* p) {
    s32 a[3], b[3];
    s32 i;
    if (*(s16*)(p + 0x3d8) == 0) fn_8002F358(0xa8, 0);
    for (i = 0; i < 3; i++) {
        f32 x, y;
        s32 mode;
        if (i == p[0x3b7]) {
            x = *(f32*)(lbl_802C5524 + 0x1c);
            mode = 0;
        } else {
            x = lbl_80300BFC;
            mode = 2;
        }
        if (i == p[0x3b6]) y = *(f32*)(lbl_802C5524 + 0x6c);
        else y = lbl_80300BFC;
        f32 pos = *(f32*)(p + i * 4 + 0x238);
        a[i] = fn_800AE484(p, i, *(s16*)(p + 0x3d8), lbl_802C5524[0x20], x, lbl_80300BFC, pos + y, lbl_80300BFC, 0, mode);
        f32 pos2 = *(f32*)(p + i * 4 + 0x238);
        b[i] = fn_800AE60C(p, i, *(s16*)(p + 0x3d8), lbl_802C5524[0x34], x, lbl_80300BFC, pos2 + y, lbl_80300BFC, 0, mode);
    }
    s32 frames = lbl_802C5524[0x58];
    s32 fade = fn_800AEE04(p, *(s16*)(p + 0x3d8), frames, 1);
    s32 slide = fn_800AE8A4(p, *(s16*)(p + 0x3d8), lbl_802C5524[0x4c], 0, 1, lbl_80300BFC, *(f32*)(lbl_802C5524 + 0x50), lbl_80300BFC, lbl_80300BFC);
    (*(s16*)(p + 0x3d8))++;
    if (a[0] == 1 && a[1] == 1 && a[2] == 1 && b[0] == 1 && b[1] == 1 && b[2] == 1 && fade == 1 && slide == 1) {
        *(s16*)(p + 0x3d8) = 0;
        (*(u8**)(p + 0x244))[0xb0] = 0;
        (*(u8**)(p + 0xa4))[0xb0] = 1;
        fn_800AC738(p);
        fn_800AC658(p);
        p[0x4c] ^= 1;
        *(s32*)(p + 0x3e0) = *(s16*)(lbl_802C5524 + 0x6a);
        p[0x3dd] = 0;
        p[0x3ac] = 0;
    }
}
#pragma use_lmw_stmw reset
extern "C" s32 fn_800AE484(u8*, s32, s16, u8, f32, f32, f32, f32, s32, s32);
extern "C" s32 fn_800AEF20(u8*, s16, u8, s32);
extern "C" void fn_800AC738(u8*);
#pragma push
#pragma use_lmw_stmw off
extern "C" void fn_800AACBC(u8* p) {
    s32 a[3], b[3];
    s32 i;
    for (i = 0; i < 3; i++) {
        f32 y = i == p[0x3b5] ? lbl_80300BFC : *(f32*)(lbl_802C5524 + 0x6c);
        f32 pos = *(f32*)(p + i * 4 + 0x238);
        a[i] = fn_800AE484(p, i, *(s16*)(p + 0x3d8), lbl_802C5524[0x20], lbl_80300BFC, lbl_80300BFC, pos + y, lbl_80300BFC, 0, 2);
        f32 pos2 = *(f32*)(p + i * 4 + 0x238);
        b[i] = fn_800AE60C(p, i, *(s16*)(p + 0x3d8), lbl_802C5524[0x34], lbl_80300BFC, lbl_80300BFC, pos2 + y, lbl_80300BFC, 0, 2);
    }
    s32 frames = lbl_802C5524[0x58];
    s32 fade = fn_800AEE04(p, *(s16*)(p + 0x3d8), frames, 1);
    s32 slide = fn_800AEF20(p, *(s16*)(p + 0x3d8), lbl_802C5524[0x58], 0);
    (*(s16*)(p + 0x3d8))++;
    if (a[0] == 1 && a[1] == 1 && a[2] == 1 && b[0] == 1 && b[1] == 1 && b[2] == 1 && fade == 1 && slide == 1) {
        *(s16*)(p + 0x3d8) = 0;
        p[0x4c] ^= 1;
        (*(u8**)(p + 0xa4))[0xb0] = 1;
        fn_800AC738(p);
        fn_800AC658(p);
        *(s32*)(p + 0x3e0) = *(s16*)(lbl_802C5524 + 0x6a);
        p[0x3dd] = 0;
        p[0x3ac] = 0;
    }
}

#pragma use_lmw_stmw off
extern "C" void fn_800AAE90(u8* p) {
    s32 a[3], b[3], c[2];
    s32 i;
    for (i = 0; i < 3; i++) {
        f32 x, y;
        s32 mode;
        if (i == p[0x3b7]) {
            x = *(f32*)(lbl_802C5524 + 0x1c);
            mode = 0;
        } else {
            x = lbl_80300BFC;
            mode = 2;
        }
        if (i == p[0x3b6]) y = *(f32*)(lbl_802C5524 + 0x6c);
        else y = lbl_80300BFC;
        f32 pos = *(f32*)(p + i * 4 + 0x238);
        a[i] = fn_800AE484(p, i, *(s16*)(p + 0x3d8), lbl_802C5524[0x20], x, lbl_80300BFC, pos + y, lbl_80300BFC, 0, mode);
        f32 pos2 = *(f32*)(p + i * 4 + 0x238);
        b[i] = fn_800AE60C(p, i, *(s16*)(p + 0x3d8), lbl_802C5524[0x34], x, lbl_80300BFC, pos2 + y, lbl_80300BFC, 0, mode);
    }
    for (i = 0; i < 2; i++) {
        c[i] = fn_800AECB4(p, i, (s16)(*(s16*)(p + 0x3d8) - lbl_802C5524[0x45] * i), lbl_802C5524[0x44], 0, 1, lbl_80300BFC, *(f32*)(lbl_802C5524 + 0x54));
    }
    s32 frames = lbl_802C5524[0x58];
    s32 fade = fn_800AEE04(p, *(s16*)(p + 0x3d8), frames, 1);
    s32 fade2 = fn_800AEF20(p, *(s16*)(p + 0x3d8), lbl_802C5524[0x58], 0);
    s32 slide;
    if ((p[0x3e8] & 7) & (1 << p[0x3b6]))
        slide = fn_800AE784(p, *(s16*)(p + 0x3d8), lbl_802C5524[0x4c], lbl_80300BFC, *(f32*)(lbl_802C5524 + 0x50), 0, 1);
    else
        slide = fn_800AE8A4(p, *(s16*)(p + 0x3d8), lbl_802C5524[0x4c], 0, 1, lbl_80300BFC, *(f32*)(lbl_802C5524 + 0x50), lbl_80300BFC, lbl_80300BFC);
    (*(s16*)(p + 0x3d8))++;
    if (a[0] == 1 && a[1] == 1 && a[2] == 1 && b[0] == 1 && b[1] == 1 && b[2] == 1 && c[0] == 1 && c[1] == 1 && fade == 1 && fade2 == 1 && slide == 1) {
        p[0x3da] = 2;
        *(s16*)(p + 0x3d8) = 0;
        p[0x4c] ^= 1;
        (*(u8**)(p + 0x244))[0xb0] = 0;
        (*(u8**)(p + 0x390))[0xb0] = 0;
        (*(u8**)(p + 0x348))[0xb0] = 0;
        (*(u8**)(p + 0x358))[0xb0] = 0;
        (*(u8**)(p + 0xa4))[0xb0] = 1;
        fn_800AC738(p);
        fn_800AC658(p);
        *(s32*)(p + 0x3e0) = *(s16*)(lbl_802C5524 + 0x6a);
        p[0x3dd] = 0;
        p[0x3ac] = 0;
    }
}
#pragma use_lmw_stmw reset

#pragma pop

#pragma push
#pragma use_lmw_stmw off
extern "C" void fn_800AB1B0(u8* p)
{
    s32 i;
    s32 done[4];
    for (i = 0; i < 4; i++) {
        done[i] = fn_800AEB64(p, i, *(s16*)(p + 0x3d8) - lbl_802C5524[0x45] * i, lbl_802C5524[0x44], 0, 1, lbl_80300BFC, *(f32*)(lbl_802C5524 + 0x40));
    }
    s32 other[2];
    for (i = 0; i < 2; i++) {
        other[i] = fn_800AECB4(p, i, *(s16*)(p + 0x3d8) - lbl_802C5524[0x45] * i, lbl_802C5524[0x44], 0, 0, *(f32*)(lbl_802C5524 + 0x54), lbl_80300BFC);
    }
    s32 frames = lbl_802C5524[0x58];
    s32 r3 = fn_800AEE04(p, *(s16*)(p + 0x3d8), frames, 1);
    (*(s16*)(p + 0x3d8))++;
    if (done[0] == 1 && done[1] == 1 && done[2] == 1 && done[3] == 1 && other[0] == 1 && other[1] == 1 && r3 == 1) {
        *(s16*)(p + 0x3d8) = 0;
        p[0x4c] ^= 1;
        for (i = 0; i < 4; i++) {
            (*(u8**)(p + 0x2e4 + i * 0x10))[0xb0] = 0;
        }
        p[0x3da] = 2;
        p[0x3dc] = 10;
        p[0x3b3] = 1;
        (*(u8**)(p + 0x384))[0xb0] = 1;
        fn_800AC8CC(p);
        fn_800AC9FC(p);
        p[0x3ac] = 26;
    }
}
#pragma pop
extern "C" s32 fn_800ACA60(u8*, int);
extern "C" void dNavi_startStreamVoice(int);
extern "C" void fn_800AB374(u8* p)
{
    if (p[0x3dc]) {
        p[0x3dc]--;
        return;
    }
    s32 result = fn_800ACA60(p, 1);
    if (result != -1) {
        p[0x3da] = 3;
        if (!result) {
            dNavi_startStreamVoice(14);
            u8* q = p + ((p[0x4c] ^ 1) * 4);
            ((u8**)(p + 0x44))[p[0x4c] ^ 1][0] = 0;
            p[0x3ac] = 0x1c;
            return;
        }
        dNavi_startStreamVoice(12);
        NaviMessage_setPicturePanes(*(void**)(p + 0x10), 0, 0, 0, 0);
        u8* q = p + ((p[0x4c] ^ 1) * 4);
        NaviMessage_writeText(*(void**)(p + 0x10), *(u32*)(q + 0x44), 0, *(u32*)(q + 0x38), 0, 0x226, 0, 0);
        for (s32 i = 0; i < 3; i++) {
            if (i != p[0x3b0]) {
                (*(u8**)(p + 0xb0 + i * 0x4c))[0xb0] = 1;
                (*(u8**)(p + 0x50 + i * 0x10))[0xb0] = 1;
            }
        }
        p[0x3ac] = 0x1b;
    }
}

#pragma use_lmw_stmw off
extern "C" void fn_800AB4C4(u8* p) {
    s32 done[2];
    s32 i;
    s32 slide;
    s32 fade;
    s32 ready = fn_800AC208(p);
    for (i = 0; i < 2; i++) {
        done[i] = fn_800AECB4(p, i, *(s16*)(p + 0x3d8) - lbl_802C5524[0x45] * i, lbl_802C5524[0x44], 0, 1, lbl_80300BFC, *(f32*)(lbl_802C5524 + 0x54));
    }
    u8* tbl = lbl_802C5524;
    s32 frame = *(s16*)(p + 0x3d8);
    fade = fn_800AEE04(p, frame, tbl[0x58], 1);
    if ((p[0x3e8] & 7) & (1 << p[0x3b0])) {
        slide = fn_800AE784(p, *(s16*)(p + 0x3d8), lbl_802C5524[0x4c], lbl_80300BFC, *(f32*)(lbl_802C5524 + 0x50), 0, 1);
    } else {
        slide = fn_800AE8A4(p, *(s16*)(p + 0x3d8), lbl_802C5524[0x4c], 0, 1, lbl_80300BFC, *(f32*)(lbl_802C5524 + 0x50), lbl_80300BFC, lbl_80300BFC);
    }
    (*(s16*)(p + 0x3d8))++;
    if (ready == 1 && done[0] == 1 && done[1] == 1 && fade == 1) {
        *(s16*)(p + 0x3d8) = 0;
        p[0x3da] = 2;
        (*(J2DPane**)(p + 0xa4))->show();
        (*(J2DPane**)(p + 0x244))->hide();
        (*(J2DPane**)(p + 0x390))->hide();
        (*(J2DPane**)(p + 0x348))->hide();
        (*(J2DPane**)(p + 0x358))->hide();
        p[0x4c] ^= 1;
        *(s32*)(p + 0x3e0) = *(s16*)(lbl_802C5524 + 0x6a);
        p[0x3dd] = 0;
        p[0x3ac] = 0;
    }
}

#pragma use_lmw_stmw off
extern "C" void fn_800AB680(u8* p)
{
    s32 done[2];
    s32 i;
    s32 slide;
    s32 fade;
    for (i = 0; i < 2; i++) {
        done[i] = fn_800AECB4(p, i, *(s16*)(p + 0x3d8) - lbl_802C5524[0x45] * i, lbl_802C5524[0x44], 0, 1, lbl_80300BFC, *(f32*)(lbl_802C5524 + 0x54));
    }
    u8* tbl = lbl_802C5524;
    s32 frame = *(s16*)(p + 0x3d8);
    fade = fn_800AEE04(p, frame, tbl[0x58], 1);
    if ((p[0x3e8] & 7) & (1 << p[0x3b0])) {
        slide = fn_800AE784(p, *(s16*)(p + 0x3d8), lbl_802C5524[0x4c], lbl_80300BFC, -*(f32*)(lbl_802C5524 + 0x50), 0, 1);
    } else {
        slide = fn_800AE8A4(p, *(s16*)(p + 0x3d8), lbl_802C5524[0x4c], 0, 1, lbl_80300BFC, -*(f32*)(lbl_802C5524 + 0x50), lbl_80300BFC, lbl_80300BFC);
    }
    (*(s16*)(p + 0x3d8))++;
    if (done[0] == 1 && done[1] == 1 && fade == 1 && slide == 1) {
        *(s16*)(p + 0x3d8) = 0;
        p[0x4c] ^= 1;
        (*(J2DPane**)(p + 0x244))->hide();
        (*(J2DPane**)(p + 0x348))->hide();
        (*(J2DPane**)(p + 0x358))->hide();
        NaviMessage_setPicturePanes(*(void**)(p + 0x10), 0, 0, 0, 0);
        u8* q = p + (p[0x4c] ^ 1) * 4;
        NaviMessage_writeText(*(void**)(p + 0x10), *(u32*)(q + 0x44), 0, *(u32*)(q + 0x38), 0, 0x22a, 0, 0);
        NaviMessage_writeText(*(void**)(p + 0x10), *(u32*)(p + 0x39c), 0, *(u32*)(p + 0x394), 0, 0x235, 0, 0);
        (*(J2DPane**)(p + 0x390))->show();
        p[0x3ac] = 0x1d;
    }
}
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw reset

extern "C" void fn_800AB89C(u8* p)
{
    s32 r1 = fn_800AEE04(p, *(s16*)(p + 0x3d8), lbl_802C5524[0x58], 1);
    s32 frame = *(s16*)(p + 0x3d8);
    s32 r2 = fn_800AE784(p, (s16)frame, lbl_802C5524[0x4c], *(f32*)(lbl_802C5524 + 0x50), lbl_80300BFC, 0, 0);
    *(s16*)(p + 0x3d8) = *(s16*)(p + 0x3d8) + 1;
    if (r1 == 1 && r2 == 1) {
        *(s16*)(p + 0x3d8) = 0;
        p[0x4c] ^= 1;
        p[0x3ac] = 0x1e;
    }
}

extern "C" void fn_800AB948(u8* p)
{
    fn_800F0D04(lbl_802B7CA0, *(void**)(p + 0x3ec), p[0x3b0]);
    fn_80017248(*(u8**)(p + 0x3ec), p[0x3b0]);
    fn_800161C0(g_mDoMemCd_control, *(void**)(p + 0x3ec), 0x1fa4, 0);
    p[0x3ac] = 0x1f;
}

extern "C" s32 fn_80016320(void*);
extern "C" void fn_800AB9B0(u8* p)
{
    struct Work {
        u8 pad_0x0[0x44];
        char* text[2];
        u8 textIdx;
    };
    s32 result = fn_80016320(g_mDoMemCd_control);
    if (result == 0) {
        return;
    }
    if (result == 2) {
        Work* work = (Work*)p;
        work->text[work->textIdx ^ 1][0] = 0;
        NaviMessage_setPicturePanes(*(void**)(p + 0x10), 0, 0, 0, 0);
        NaviMessage_writeText(*(void**)(p + 0x10), *(u32*)(p + 0x39c), 0, *(u32*)(p + 0x394), 0, 0x238, 0, 0);
        (*(u8**)(p + 0x390))[0xb0] = 1;
        p[0x3ac] = 0x22;
    } else if (result == 1) {
        NaviMessage_setPicturePanes(*(void**)(p + 0x10), 0, 0, 0, 0);
        u8* q = p + ((p[0x4c] ^ 1) * 4);
        NaviMessage_writeText(*(void**)(p + 0x10), *(u32*)(q + 0x44), 0, *(u32*)(q + 0x38), 0, 0x22b, 0, 0);
        p[0x3ac] = 0x20;
    }
}

extern float lbl_80300C08;
extern "C" void dNavi_startSe(u32, int);
#pragma use_lmw_stmw off
extern "C" void fn_800ABAC0(u8* p) {
    u8 idx = p[0x3b0];
    int a = fn_800AE60C(p, idx, *(s16*)(p + 0x3d8), lbl_802C5524[0x34], 0.0f, 0.0f, -68.0f * (f32)idx, *(f32*)(lbl_802C5524 + 0x38), 0, 1);
    int b = fn_800AEE04(p, *(s16*)(p + 0x3d8), lbl_802C5524[0x58], 1);
    int c = fn_800AE784(p, *(s16*)(p + 0x3d8), lbl_802C5524[0x4c], 0.0f, -*(f32*)(lbl_802C5524 + 0x50), 0, 1);
    (*(s16*)(p + 0x3d8))++;
    if (a == 1 && b == 1 && c == 1) {
        *(s16*)(p + 0x3d8) = 0;
        fn_800AD010(p);
        fn_800AD488(p, p[0x3b0], ((p[0x3e9] & 7) & (1 << p[0x3b0])) != 0);
        fn_800A923C(p, 0);
        (*(u8**)(p + 0x390))[0xb0] = 0;
        (*(u8**)(p + 0x244))[0xb0] = 1;
        p[0x4c] ^= 1;
        p[0x3ac] = 0x21;
        dNavi_startSe(0xa3, 0);
    }
}
#pragma use_lmw_stmw reset

extern "C" s32 fn_800AE60C(u8* p, s32 a, s16 b, u8 c, f32 d, f32 e, f32 f, f32 g, s32 h, s32 i);
extern f32 lbl_80300C08;
extern "C" void fn_800ABCA4(u8* p)
{
    s32 r1 = fn_800AE60C(p, p[0x3b0], *(s16*)(p + 0x3d8), lbl_802C5524[0x34], *(f32*)(lbl_802C5524 + 0x3c), lbl_80300BFC, lbl_80300C08 * (f32)p[0x3b0], lbl_80300C08 * (f32)p[0x3b0], 0, 0);
    s32 r2 = fn_800AE8A4(p, *(s16*)(p + 0x3d8), lbl_802C5524[0x4c], 0, 0, *(f32*)(lbl_802C5524 + 0x50), lbl_80300BFC, lbl_80300BFC, lbl_80300BFC);
    *(s16*)(p + 0x3d8) = *(s16*)(p + 0x3d8) + 1;
    if (r1 == 1 && r2 == 1) {
        *(s16*)(p + 0x3d8) = 0;
        p[0x3dc] = lbl_802C5524[0x68];
        p[0x3ac] = 0x23;
    }
}

extern "C" void fn_800ABD90(u8* p)
{
    s32 r1 = fn_800AEE04(p, *(s16*)(p + 0x3d8), lbl_802C5524[0x58], 1);
    s32 frame = *(s16*)(p + 0x3d8);
    s32 r2 = fn_800AE784(p, (s16)frame, lbl_802C5524[0x4c], *(f32*)(lbl_802C5524 + 0x50), lbl_80300BFC, 0, 0);
    *(s16*)(p + 0x3d8) += 1;
    if (r1 == 1 && r2 == 1) {
        *(s16*)(p + 0x3d8) = 0;
        p[0x4c] ^= 1;
        p[0x3dc] = lbl_802C5524[0x68];
        p[0x3ac] = 0x28;
    }
}

extern "C" void fn_800ABE4C(u8* p)
{
    if (fn_800ACDAC(p, 1) == 1) {
        NaviMessage_setPicturePanes(*(void**)(p + 0x10), 0, 0, 0, 0);
        u8* q = p + ((p[0x4c] ^ 1) * 4);
        NaviMessage_writeText(*(void**)(p + 0x10), *(u32*)(q + 0x44), 0, *(u32*)(q + 0x38), 0, 0x226, 0, 0);
        for (s32 i = 0; i < 3; i++) {
            if (i != p[0x3b0]) {
                (*(u8**)(p + 0xb0 + i * 0x4c))[0xb0] = 1;
                (*(u8**)(p + 0x50 + i * 0x10))[0xb0] = 1;
            }
        }
        p[0x3da] = 2;
        p[0x3ac] = 0x24;
    }
}

extern "C" void fn_8002F358(int, int);
extern "C" s32 fn_800AC208(u8*);
extern "C" void fn_800ABF44(u8* p)
{
    if (*(s16*)(p + 0x3d8) == 0) {
        fn_8002F358(0xa8, 0);
    }
    u8* tbl = lbl_802C5524;
    s32 r1 = fn_800AC208(p);
    s32 r2 = fn_800AEE04(p, *(s16*)(p + 0x3d8), tbl[0x58], 1);
    s32 r3 = fn_800AE8A4(p, *(s16*)(p + 0x3d8), lbl_802C5524[0x4c], 0, 1, lbl_80300BFC, *(f32*)(lbl_802C5524 + 0x50), lbl_80300BFC, lbl_80300BFC);
    (*(s16*)(p + 0x3d8))++;
    if (r1 == 1 && r2 == 1 && r3 == 1) {
        *(s16*)(p + 0x3d8) = 0;
        (*(u8**)(p + 0x244))[0xb0] = 0;
        (*(u8**)(p + 0xa4))[0xb0] = 1;
        p[0x4c] ^= 1;
        *(s32*)(p + 0x3e0) = *(s16*)(lbl_802C5524 + 0x6a);
        p[0x3dd] = 0;
        p[0x3ac] = 0;
    }
}

extern "C" s32 fn_800AEB64(u8* p, s32 idx, s16 frame, u8 frameNum, s32 curve, s32 fade, f32 startY, f32 endY);
#pragma push
#pragma use_lmw_stmw off
extern "C" void fn_800AC054(u8* p)
{
    s32 r1 = fn_800AC208(p);
    s32 done[4];
    for (s32 i = 0; i < 4; i++) {
        done[i] = fn_800AEB64(p, i, *(s16*)(p + 0x3d8) - lbl_802C5524[0x45] * i, lbl_802C5524[0x44], 0, 1, lbl_80300BFC, *(f32*)(lbl_802C5524 + 0x40));
    }
    s32 r3 = fn_800AE8A4(p, *(s16*)(p + 0x3d8), lbl_802C5524[0x4c], 0, 1, lbl_80300BFC, *(f32*)(lbl_802C5524 + 0x50), lbl_80300BFC, lbl_80300BFC);
    (*(s16*)(p + 0x3d8))++;
    if (r1 == 1 && r3 == 1 && done[0] == 1 && done[1] == 1 && done[2] == 1 && done[3] == 1) {
        *(s16*)(p + 0x3d8) = 0;
        for (s32 i = 0; i < 4; i++) {
            (*(u8**)(p + 0x2e4 + i * 0x10))[0xb0] = 0;
        }
        (*(u8**)(p + 0x244))[0xb0] = 0;
        (*(u8**)(p + 0xa4))[0xb0] = 1;
        *(s32*)(p + 0x3e0) = *(s16*)(lbl_802C5524 + 0x6a);
        p[0x3dd] = 0;
        p[0x3ac] = 0;
    }
}
#pragma pop
extern "C" void fn_800AC1B4(u8* p)
{
    *(u8*)(*(u8**)(p + 0xa4) + 0xb0) = 1;
    p[0x3da] = 2;
    *(s32*)(p + 0x3e0) = *(s16*)(lbl_802C5524 + 0x6a);
    p[0x3dd] = 0;
    p[0x3ac] = 0;
}

extern "C" void fn_800AC1E8(u8* p)
{
    *(u8*)(*(u8**)(p + 0x384) + 0xb0) = 1;
    p[0x3da] = 2;
    p[0x3ac] = 4;
}

#pragma push
#pragma use_lmw_stmw off
extern "C" s32 fn_800AC208(u8* p)
{
    s32 doneA[3];
    s32 doneB[3];
    for (s32 i = 0; i < 3; i++) {
        f32 startX;
        f32 startY;
        f32 endX;
        f32 endY;
        s32 fade;
        if (i == p[0x3b0]) {
            startX = 0.0f;
            endX = 0.0f;
            startY = -68.0f * (f32)i;
            endY = 0.0f;
            fade = 2;
        } else {
            startX = *(f32*)(lbl_802C5524 + 0x1c);
            endX = 0.0f;
            startY = 0.0f;
            endY = 0.0f;
            fade = 0;
        }
        doneA[i] = fn_800AE484(p, i, *(s16*)(p + 0x3d8) - lbl_802C5524[0x21] * i, lbl_802C5524[0x20], startX, endX, startY, endY, 0, fade);
        doneB[i] = fn_800AE60C(p, i, *(s16*)(p + 0x3d8) - lbl_802C5524[0x35] * i, lbl_802C5524[0x34], startX, endX, startY, endY, 0, fade);
    }
    if (doneA[0] == 1 && doneA[1] == 1 && doneA[2] == 1 && doneB[0] == 1 && doneB[1] == 1 && doneB[2] == 1) {
        return 1;
    }
    return 0;
}

#pragma push
#pragma use_lmw_stmw off
extern "C" s32 fn_800AC3CC(u8* p)
{
    s32 i;
    s32 doneA[3];
    s32 doneB[3];
    for (i = 0; i < 3; i++) {
        f32 endX;
        f32 endY;
        s32 fade;
        if (i == p[0x3b0]) {
            endX = 0.0f;
            endY = -68.0f * (f32)i;
            fade = 2;
        } else {
            endX = *(f32*)(lbl_802C5524 + 0x1c);
            endY = 0.0f;
            fade = 1;
        }
        register u32 duration = lbl_802C5524[0x20];
        doneA[i] = fn_800AE484(p, i, *(s16*)(p + 0x3d8) - lbl_802C5524[0x21] * i, duration, lbl_80300BFC, endX, lbl_80300BFC, endY, 0, fade);
        doneB[i] = fn_800AE60C(p, i, *(s16*)(p + 0x3d8) - lbl_802C5524[0x35] * i, lbl_802C5524[0x34], lbl_80300BFC, endX, lbl_80300BFC, endY, 0, fade);
    }
    if (doneA[0] == 1 && doneA[1] == 1 && doneA[2] == 1 && doneB[0] == 1 && doneB[1] == 1 && doneB[2] == 1) {
        for (i = 0; i < 3; i++) {
            if (i != p[0x3b0]) {
                (*(u8**)(p + 0xb0 + i * 0x4c))[0xb0] = 0;
                (*(u8**)(p + 0x50 + i * 0x10))[0xb0] = 0;
            }
        }
        return 1;
    }
    return 0;
}
#pragma pop

#pragma pop

extern "C" s32 dNavi_getPlayingVoice(void* p);
extern f32 lbl_80300C0C;
extern "C" void fn_800AC5C8(u8* p) {
    if (fn_800ACDAC(p, 0) == 1) {
        p[0x3d2] = 2;
        p[0x3da] = 1;
    }
}

extern "C" void fn_800AC610(u8* p) {
    if (dNavi_getPlayingVoice(p) == 0) {
        p[0x3d2] = 1;
        p[0x3ac] = 0x2a;
    }
}

extern "C" void fn_800AC654(void) {}

extern "C" void fn_800AC658(u8* p) {
    VObj_800A1A64* obj = *(VObj_800A1A64**)(p + 0xa4);
    obj->v4(*(f32*)(p + 0xa8), *(f32*)(p + 0xac) + lbl_80300C0C * (f32)p[0x3b0]);
}

extern "C" void fn_800AC6BC(u8* p) {
    VObj_800A1A64* obj = *(VObj_800A1A64**)(p + 0xa4);
    obj->v4(*(f32*)(p + 0xa8), *(f32*)(p + 0xac) + (*(f32*)(lbl_802C5524 + 0x6c) + lbl_80300C0C * (f32)(p[0x3b4] + 1)));
}

extern "C" void fn_800AC738(u8* p)
{
    p[0x3b1] = 0;
    p[0x3b2] = 1;
    (*(VObj_800A1A64**)(p + 0xa4))->v7(lbl_802C5524[0x5a]);
}

extern "C" void fn_800AC784(u8* p) {
    f32 t = fn_800B0624(p, lbl_802C5524[0x59], p[0x3b1], 0);
    if (p[0x3b2] != 0) {
        u8 b;
        t = lbl_80300C18 - t;
        b = lbl_802C5524[0x5b];
        t = t * (f32)(lbl_802C5524[0x5a] - b);
        (*(VObj_800A1A64**)(p + 0xa4))->v7((u8)(b + (u32)t));
    }
    if (p[0x3b1] == 0) {
        p[0x3b1] = lbl_802C5524[0x59];
        p[0x3b2] ^= 1;
    } else {
        p[0x3b1]--;
    }
}

extern "C" void fn_800AC868(u8* p) {
    f32 k = lbl_80300C1C;
    VObj_800A1A64* o = *(VObj_800A1A64**)(p + 0x384);
    f32 d = k * (f32)p[0x3ad];
    f32 y = *(f32*)(p + 0x38c);
    f32 x = *(f32*)(p + 0x388);
    o->v2(x + d, y);
}

extern "C" void fn_800AC8CC(u8* p) {
    p[0x3ae] = 0;
    p[0x3af] = 1;
    (*(VObj_800A1A64**)(p + 0x384))->v7(lbl_802C5524[0x5d]);
}

extern f32 lbl_80300C18;
extern "C" void fn_800AC918(u8* p) {
    u8* tbl = lbl_802C5524;
    f32 t = fn_800B0624(p, tbl[0x5c], p[0x3ae], 0);
    if (p[0x3af] != 0) {
        t = lbl_80300C18 - t;
    }
    {
        u8 lo = lbl_802C5524[0x5e];
        f32 range = lbl_802C5524[0x5d] - lo;
        u8 v = lo + (u32)(range * t);
        (*(VObj_800A1A64**)(p + 0x384))->v7(v);
    }
    if (p[0x3ae] == 0) {
        p[0x3ae] = tbl[0x5c];
        p[0x3af] ^= 1;
    } else {
        p[0x3ae]--;
    }
}

extern "C" void fn_800AC9FC(u8* p) {
    VObj_800A1A64* o = *(VObj_800A1A64**)(p + 0x384);
    f32 y = *(f32*)(p + 0x380);
    f32 d = lbl_80300C20 * (f32)p[0x3b3];
    o->v2(*(f32*)(p + 0x37c) + d, y);
}

extern u8 g_naviPads[0x140];
extern "C" s32 fn_800ACA60(u8* p, int mode) {
    u16 left = 0, right = 0, accept = 0;
    for (int i = 0; i < NAVI_PAD_NUM; i++) {
        u8 player = i;
        if ((1 << player) & lbl_802BB0FC[0xec]) {
            NaviPad* pad = &((NaviPad*)g_naviPads)[i];
            left |= pad->repeat.left;
            right |= pad->repeat.right;
            accept |= pad->trig.a;
        }
    }
    s32 result = -1;
    if (accept) {
        if (!p[0x3b3]) dNavi_startSe(0xaa, 0);
        else dNavi_startSe(0xa8, 0);
        (*(u8**)(p + 0x384))[0xb0] = 0;
        result = p[0x3b3];
    } else if (left) {
        if (p[0x3b3] != 0) {
            dNavi_startSe(0xa9, 0);
            if (mode) dNavi_startStreamVoice(0x23);
            else dNavi_startStreamVoice(0x21);
            p[0x3b3]--;
            f32 index = p[0x3b3];
            f32 offset = lbl_80300C20 * index;
            f32 x = *(f32*)(p + 0x37c);
            (*(VObj_800A1A64**)(p + 0x384))->v2(x + offset, *(f32*)(p + 0x380));
        }
    } else if (right) {
        if (p[0x3b3] != 1) {
            dNavi_startSe(0xa9, 0);
            if (mode) dNavi_startStreamVoice(0x24);
            else dNavi_startStreamVoice(0x22);
            p[0x3b3]++;
            f32 index = p[0x3b3];
            f32 offset = lbl_80300C20 * index;
            f32 x = *(f32*)(p + 0x37c);
            (*(VObj_800A1A64**)(p + 0x384))->v2(x + offset, *(f32*)(p + 0x380));
        }
    }
    f32 t = fn_800B0624(p, lbl_802C5524[0x5c], p[0x3ae], 0);
    if (p[0x3af]) t = lbl_80300C18 - t;
    f32 range = lbl_802C5524[0x5d] - lbl_802C5524[0x5e];
    u8 minAlpha = lbl_802C5524[0x5e];
    (*(VObj_800A1A64**)(p + 0x384))->v7(minAlpha + (u32)(range * t));
    if (!p[0x3ae]) {
        p[0x3ae] = lbl_802C5524[0x5c];
        p[0x3af] ^= 1;
    } else {
        p[0x3ae]--;
    }
    return result;
}

extern u8 g_naviPads[];
extern "C" s32 fn_800ACDAC(void* p, s32 x) {
    u16 pressed = 0;
    if (x == 1 && ((u8*)p)[0x3dc] != 0) {
        --((u8*)p)[0x3dc];
    }
    for (int i = 0; i < NAVI_PAD_NUM; ++i) {
        u8 player = i;
        if ((1 << player) & lbl_802BB0FC[0xec]) {
            NaviPad* pad = &((NaviPad*)g_naviPads)[i];
            pressed |= pad->trig.start | (pad->trig.a | pad->trig.b);
        }
    }
    s32 ret = 0;
    if (pressed || !((u8*)p)[0x3dc]) {
        ret = 1;
    }
    return ret;
}

extern "C" s32 fn_800A7C3C(u8* p);
extern "C" void fn_801E10DC(void* p, void* q);
extern "C" void fn_800ACF58(u8* p);
extern "C" void fn_800ACEE0(u8* p) {
    u8** arr = (u8**)p;
    p[0x3d1] = 0;
    p[0x3d0] = lbl_802C5524[0x62];
    *(u8*)(arr[239 + p[0x3d1]] + 0xb0) = 1;
    *(u8*)(arr[239 + (p[0x3d1] ^ 1)] + 0xb0) = 0;
    *(u8*)(arr[242 + p[0x3d1]] + 0xb0) = 1;
    *(u8*)(arr[242 + (p[0x3d1] ^ 1)] + 0xb0) = 0;
}

extern "C" void fn_800ACF58(u8* p) {
    u8** arr = (u8**)p;
    if (*(arr[238] + 0xb0) == 0 && *(arr[241] + 0xb0) == 0) {
        return;
    }
    if (p[0x3d0] == 0) {
        *(u8*)(arr[239 + (p[0x3d1] ^ 1)] + 0xb0) = 1;
        *(u8*)(arr[239 + p[0x3d1]] + 0xb0) = 0;
        *(u8*)(arr[242 + (p[0x3d1] ^ 1)] + 0xb0) = 1;
        *(u8*)(arr[242 + p[0x3d1]] + 0xb0) = 0;
        p[0x3d1] ^= 1;
        p[0x3d0] = lbl_802C5524[0x62];
        return;
    }
    p[0x3d0]--;
}

extern "C" s32 fn_8001719C(void*);
extern "C" void fn_800AD78C(void*, s32);
extern "C" void fn_800AD228(void*, s32);
// The pictures fn_800AD800 colors, one row and one entry per player.
struct NaviColorPics_800AD800 {
    /* 0x000 */ u8 pad_0x000[0x54];
    /* 0x054 */ J2DPicture* rowPics[4][4];
    /* 0x094 */ u8 pad_0x094[0x20];
    /* 0x0B4 */ J2DPicture* entryPics[4][19];
};
extern "C" void fn_800AD800(void*, s32);
extern "C" void fn_800ADA1C(void*, s32, s32);
extern "C" void fn_801E6768(void*, const char*);
extern char lbl_80287264[];
extern char lbl_80287270[];
#pragma use_lmw_stmw off
extern "C" void fn_800AD010(u8* p) {
    s32 i;
    u8* slot = *(u8**)(p + 0x3ec) + 0x258;
    for ( i = 0; i < 3; slot += 0x9c4, i++) {
        if (*(unsigned long long*)(slot + 0x9bc) == 0) {
            u8 index = i;
            void* data = *(void**)(p + 0x3ec);
            fn_800F0D04(lbl_802B7CA0, data, index);
            fn_80017248(*(u8**)(p + 0x3ec), i);
        }
        if (fn_8001719C(slot)) {
            memcpy(*(void**)(p + 0x14), slot, 0x9b8);
            if (**(unsigned long long**)(p + 0x14) == 0) {
                fn_800AD78C(p, i);
                fn_801E6768(*(void**)(p + i * 4 + 0x1b0), lbl_80287264);
                p[0x3e7] = (p[0x3e7] & 7) | (1 << (u8)i);
            } else {
                fn_800AD228(p, i);
                p[0x3e7] = (p[0x3e7] & 7) & ~(u8)(1 << (u8)i);
            }
            p[0x3e8] = (p[0x3e8] & 7) & ~(u8)(1 << (u8)i);
            u32 flag = (*(u32*)(*(u8**)(p + 0x14) + 0x3f4) >> 11) & 1;
            p[0x3e9] = (p[0x3e9] & 7) & ~(u8)(1 << (u8)i);
            p[0x3e9] = (p[0x3e9] & 7) | (flag << (u8)i);
            s32 value = ((*(u8**)(p + 0x14))[0x3fc] >> 4) & 15;
            p[0x3e4 + i] = value;
            fn_800ADA1C(p, i, value);
        } else {
            fn_800AD78C(p, i);
            fn_800AD800(p, i);
            fn_801E6768(*(void**)(p + i * 4 + 0x1b0), lbl_80287270);
            p[0x3e8] = (p[0x3e8] & 7) | (1 << (u8)i);
            p[0x3e7] = (p[0x3e7] & 7) & ~(u8)(1 << (u8)i);
        }
    }
}

extern "C" s32 fn_800F0D64(void*);
extern "C" void fn_801C20AC(long long, s32*);
extern "C" int fn_801E41AC(char*, const char*, ...);
extern u8 lbl_802313EC[];
extern char lbl_80287280[];
extern char lbl_80287290[];
extern char lbl_802FD2B0[4];
extern "C" void fn_800AD228(void* self, s32 index) {
    u8* p = (u8*)self;
    s32 time[10];
    s32 count;
    (((u8* (*)[19])(p + 0xc8))[index][0])[0xb0] = 0;
    (((u8* (*)[19])(p + 0xcc))[index][0])[0xb0] = 1;
    (((u8* (*)[19])(p + 0xd0))[index][0])[0xb0] = 1;
    for (count = 0; count < 12; count++) {
        if (!(u16)(*(u16*)(*(u8**)(p + 0x14) + 0xc) & (1 << lbl_802313EC[count]))) break;
    }
    fn_801E41AC(((char**)(p + 0x1c8))[index], lbl_80287280, count);
    if (count == 0) p[0x3d4 + index] = 0;
    else p[0x3d4 + index] = count - 1;
    (((u8* (*)[19])(p + 0xbc))[index][0])[0xb0] = 1;
    if (*(u32*)(*(u8**)(p + 0x14) + 0x3f4) & 1) (((u8* (*)[19])(p + 0xc0))[index][0])[0xb0] = 1;
    else (((u8* (*)[19])(p + 0xc0))[index][0])[0xb0] = 0;
    if (*(u32*)(*(u8**)(p + 0x14) + 0x3f4) & 4) (((u8* (*)[19])(p + 0xc4))[index][0])[0xb0] = 1;
    else (((u8* (*)[19])(p + 0xc4))[index][0])[0xb0] = 0;
    (((u8* (*)[19])(p + 0xf0))[index][0])[0xb0] = 1;
    (((u8* (*)[19])(p + 0xf4))[index][0])[0xb0] = 1;
    (((u8* (*)[19])(p + 0xf8))[index][0])[0xb0] = 1;
    (((u8* (*)[19])(p + 0xe4))[index][0])[0xb0] = 1;
    (((u8* (*)[19])(p + 0xe8))[index][0])[0xb0] = 1;
    (((u8* (*)[19])(p + 0xec))[index][0])[0xb0] = 1;
    fn_801E41AC(((char**)(p + 0x1d4))[index], lbl_802FD2B0, fn_800F0D64(*(void**)(p + 0x14)));
    fn_801C20AC(**(long long**)(p + 0x14), time);
    fn_801E41AC(((char**)(p + 0x1bc))[index], lbl_80287290, time[5], time[4] + 1, time[3], time[2], time[1], time[0]);
}

extern "C" ResTIMG* fn_800B05F8(void*, void*);
extern "C" void fn_8017C0A8(J2DPicture*, JUtility::TColor, JUtility::TColor, JUtility::TColor, JUtility::TColor);
#pragma push
#pragma opt_propagation off
#pragma use_lmw_stmw off
extern "C" void fn_800AD488(u8* p, u8 index, s32 player) {
    extern char lbl_80286DD8[];
    extern u8 lbl_802313EC[];
    extern char lbl_802FD2B0[4];
    char* base = lbl_80286DD8;
    memcpy(*(void**)(p + 0x14), (index * 0x9c4 + 0x258) + *(u8**)(p + 0x3ec), 0x9b8);
    int offset = player * 12;
    u8* order = lbl_802313EC;
    u64* tags = (u64*)(base + 0x4d8);
    u8* slot = p;
    for (int i = 0; i < 12; ++i, ++tags, slot += 4, ++order) {
        u8 value = (*(u8**)(p + 0x14) + *order + 0x194)[offset];
        J2DPicture* pic = (J2DPicture*)(*(J2DScreen**)(p + 0xc))->search(*tags);
        if (value == 100) {
            pic->changeTexture(fn_800B05F8(p, base + 0x538), 0);
            **(char**)(slot + 0x2b4) = 0;
        } else {
            pic->changeTexture(fn_800B05F8(p, base + 0x54c), 0);
            fn_801E41AC(*(char**)(slot + 0x2b4), lbl_802FD2B0, value);
        }
        if ((u16)(*(u16*)(*(u8**)(p + 0x14) + 0xc) & (1 << *order))) {
            void* box = *(void**)(slot + 0x254);
            (*(void (***)(void*, JUtility::TColor, JUtility::TColor))box)[42](box, JUtility::TColor(0x73, 0x4e, 0x1b, 255), JUtility::TColor(0xf5, 0xfe, 0x92, 255));
            setPaneColors(*(J2DPicture**)(slot + 0x254), JUtility::TColor(0xf5, 0xfe, 0x92, 255));
        } else {
            void* box = *(void**)(slot + 0x254);
            (*(void (***)(void*, JUtility::TColor, JUtility::TColor))box)[42](box, JUtility::TColor(0x73, 0x4e, 0x1b, 255), JUtility::TColor(150, 150, 150, 255));
            setPaneColors(*(J2DPicture**)(slot + 0x254), JUtility::TColor(150, 150, 150, 255));
        }
    }
}
#pragma pop

#pragma use_lmw_stmw reset

extern "C" u32 fn_800AD744(void* param_1, u8* param_2, u8* param_3) {
    u8 r6 = param_2[0];
    u8 r0 = param_2[1];
    *(u8*)((u8*)param_1 + 0x13c) = r6;
    r6 = param_2[2];
    r0 = param_2[3];
    *(u8*)((u8*)param_1 + 0x13d) = r0;
    u8 r4 = param_3[0];
    *(u8*)((u8*)param_1 + 0x13e) = r6;
    *(u8*)((u8*)param_1 + 0x13f) = r0;
    r0 = param_3[1];
    *(u8*)((u8*)param_1 + 0x138) = r4;
    r4 = param_3[2];
    *(u8*)((u8*)param_1 + 0x139) = r0;
    r0 = param_3[3];
    *(u8*)((u8*)param_1 + 0x13a) = r4;
    *(u8*)((u8*)param_1 + 0x13b) = r0;
    return 1;
}

extern "C" void fn_800AD78C(void* param_1, s32 param_2) {
    void* base = (void*)((u8*)param_1 + param_2 * 0x4c);
    void* p1 = *(void**)((u8*)base + 0xc8);
    *(u8*)((u8*)p1 + 0xb0) = 1;
    void* p2 = *(void**)((u8*)base + 0xcc);
    *(u8*)((u8*)p2 + 0xb0) = 0;
    void* p3 = *(void**)((u8*)base + 0xd0);
    *(u8*)((u8*)p3 + 0xb0) = 0;
    void* p4 = *(void**)((u8*)base + 0xbc);
    *(u8*)((u8*)p4 + 0xb0) = 0;
    register void* p5 = *(void**)((u8*)base + 0xc0);
    *(u8*)((u8*)p5 + 0xb0) = 0;
    void* p6 = *(void**)((u8*)base + 0xc4);
    *(u8*)((u8*)p6 + 0xb0) = 0;
    void* p7 = *(void**)((u8*)base + 0xf0);
    *(u8*)((u8*)p7 + 0xb0) = 0;
    register void* p8 = *(void**)((u8*)base + 0xf4);
    *(u8*)((u8*)p8 + 0xb0) = 0;
    void* p9 = *(void**)((u8*)base + 0xf8);
    *(u8*)((u8*)p9 + 0xb0) = 0;
    void* p10 = *(void**)((u8*)base + 0xe4);
    *(u8*)((u8*)p10 + 0xb0) = 0;
    void* p11 = *(void**)((u8*)base + 0xe8);
    *(u8*)((u8*)p11 + (unsigned short)0xb0) = 0;
    void* p12 = *(void**)((u8*)base + 0xec);
    *(u8*)((u8*)p12 + 0xb0) = 0;
}

extern "C" void fn_800AD800(void* param_1, s32 i) {
    NaviColorPics_800AD800* p = (NaviColorPics_800AD800*)param_1;
    p->rowPics[i][0]->setBlackWhite(JUtility::TColor(0x82, 0x82, 0x82, 0), JUtility::TColor(0xb4, 0xb4, 0xb4, 0xff));
    p->rowPics[i][1]->setBlackWhite(JUtility::TColor(0, 0, 0, 0), JUtility::TColor(0x80, 0x80, 0x80, 0xff));
    p->rowPics[i][2]->setBlackWhite(JUtility::TColor(0x50, 0x50, 0x50, 0), JUtility::TColor(0x80, 0x80, 0x80, 0xff));
    p->entryPics[i][0]->setBlackWhite(JUtility::TColor(0x64, 0x64, 0x64, 0), JUtility::TColor(0x82, 0x82, 0x82, 0xff));
    p->entryPics[i][1]->setBlackWhite(JUtility::TColor(0xb4, 0xb4, 0xb4, 0), JUtility::TColor(0xb4, 0xb4, 0xb4, 0xff));
}

extern "C" void fn_800ADF3C(u8* p) {
    JUtility::TColor* colors = (JUtility::TColor*)(p + 0x228);
    if ((p[0x3e7] & 7) & (1 << p[0x3b0])) {
        (*(J2DPicture**)(p + 0x2fc))->setBlackWhite(
            JUtility::TColor(0x5a, 0x5a, 0x5a, colors[0].a),
            JUtility::TColor(0xc8, 0xc8, 0xc8, colors[1].a));
        (*(J2DPicture**)(p + 0x30c))->setBlackWhite(
            JUtility::TColor(0x5a, 0x5a, 0x5a, colors[2].a),
            JUtility::TColor(0xc8, 0xc8, 0xc8, colors[3].a));
    } else {
        (*(J2DPicture**)(p + 0x2fc))->setBlackWhite(colors[0], colors[1]);
        (*(J2DPicture**)(p + 0x30c))->setBlackWhite(colors[2], colors[3]);
    }
}

extern "C" void fn_800AE094(PictureGroups_800AE094* self) {
    u8* p = (u8*)self;
    s32 i, j;
    for (i = 0, j = 1; i < 3; i++, j++) {
        *(JUtility::TColor*)(p + i * 4 + 0x1e0) = self->small[p[0x3b0]][j]->getWhite();
        *(JUtility::TColor*)(p + i * 4 + 0x1ec) = self->small[p[0x3b0]][j]->getBlack();
    }
    for (i = 0, j = 1; i < 2; i++, j++) {
        *(JUtility::TColor*)(p + i * 4 + 0x1f8) = self->large[p[0x3b0]][j]->getWhite();
        *(JUtility::TColor*)(p + i * 4 + 0x200) = self->large[p[0x3b0]][j]->getBlack();
    }
    for (i = 0, j = 3; i < 3; i++, j++) {
        *(JUtility::TColor*)(p + i * 4 + 0x208) = self->large[p[0x3b0]][j]->getWhite();
        *(JUtility::TColor*)(p + i * 4 + 0x214) = self->large[p[0x3b0]][j]->getBlack();
    }
    *(JUtility::TColor*)(p + 0x220) = self->large[p[0x3b0]][14]->getWhite();
    *(JUtility::TColor*)(p + 0x224) = self->large[p[0x3b0]][14]->getBlack();
}

extern "C" s32 fn_800AE36C(u8* p, s16 t, u8 a, s32 b, s32 c, f32 x, f32 y) {
    if (t < 0) return 0;
    if (t > a) return 1;
    f32 rate = fn_800B0624(p, a, t, b);
    f32 offset = rate * (y - x);
    VObj_800A1A64* pane = *(VObj_800A1A64**)(p + 0x18);
    pane->v2(*(f32*)(p + 0x1c) + (x + offset), *(f32*)(p + 0x20));
    if (c != 2) {
        if (c == 1) rate = lbl_80300C18 - rate;
        (*(VObj_800A1A64**)(p + 0x18))->v7(p[0x24] * rate);
    }
    return 0;
}

extern "C" s32 fn_800AE484(u8* p, s32 idx, s16 frame, u8 frameNum, f32 startX, f32 endX, f32 startY, f32 endY, s32 curve, s32 fade) {
    struct Entry {
        VObj_800A1A64* pane;
        u8 pad[0xc];
    };
    struct State {
        u8 pad[0x50];
        Entry entries[3];
        f32 baseX[3];
        f32 baseY[3];
        u8 alphas[3];
    };
    State* s = (State*)p;
    if (frame < 0) {
        return 0;
    }
    if (frame > frameNum) {
        return 1;
    }
    f32 rate = fn_800B0624(p, frameNum, frame, curve);
    f32 movedX = rate * (endX - startX);
    f32 moved = rate * (endY - startY);
    s->entries[idx].pane->v2(s->baseX[idx] + (startX + movedX), s->baseY[idx] + (startY + moved));
    if (fade != 2) {
        if (fade == 1) {
            rate = lbl_80300C18 - rate;
        }
        s->entries[idx].pane->v7(s->alphas[idx] * rate);
    }
    return 0;
}

extern "C" s32 fn_800AE60C(u8* p, s32 idx, s16 frame, u8 frameNum, f32 startX, f32 endX, f32 startY, f32 endY, s32 curve, s32 fade) {
    struct Entry {
        VObj_800A1A64* pane;
        u8 pad[0x48];
    };
    struct State {
        u8 pad[0xb0];
        Entry entries[3];
        f32 baseX[3];
        f32 baseY[3];
        u8 alphas[3];
    };
    State* s = (State*)p;
    if (frame < 0) {
        return 0;
    }
    if (frame > frameNum) {
        return 1;
    }
    f32 rate = fn_800B0624(p, frameNum, frame, curve);
    f32 movedX = rate * (endX - startX);
    f32 moved = rate * (endY - startY);
    s->entries[idx].pane->v2(s->baseX[idx] + (startX + movedX), s->baseY[idx] + (startY + moved));
    if (fade != 2) {
        if (fade == 1) {
            rate = lbl_80300C18 - rate;
        }
        s->entries[idx].pane->v7(s->alphas[idx] * rate);
    }
    return 0;
}

extern "C" s32 fn_800AE784(void* self, s32 frame, u8 duration, f32 x, f32 y, s32 mode, s32 alpha)
{
    u8* p = (u8*)self;
    if ((s16)frame < 0) return 0;
    if ((s16)frame > duration) return 1;
    f32 rate = fn_800B0624(p, duration, (s16)frame, mode);
    f32 offset = rate * (y - x);
    VObj_800A1A64* pane = *(VObj_800A1A64**)(p + 0x390);
    pane->v2(*(f32*)(p + 0x3a0) + (x + offset), *(f32*)(p + 0x3a4) + *(f32*)(p + 0x3a8));
    if (alpha != 2) {
        if (alpha == 1) rate = lbl_80300C18 - rate;
        (*(VObj_800A1A64**)(p + 0x390))->v7(p[0x398] * rate);
    }
    return 0;
}

#pragma push
#pragma fp_contract off
extern "C" s32 fn_800AE8A4(void* self, s32 frame, u8 duration, s32 mode, s32 alpha, f32 x, f32 y, f32 a, f32 b)
{
    u8* p = (u8*)self;
    if ((s16)frame < 0) return 0;
    if ((s16)frame > duration) return 1;
    f32 rate = fn_800B0624(p, duration, (s16)frame, mode);
    f32 offset = rate * (y - x);
    VObj_800A1A64* pane = *(VObj_800A1A64**)(p + 0x244);
    pane->v2(*(f32*)(p + 0x24c) + (x + offset), *(f32*)(p + 0x250) + *(f32*)(p + 0x3a8) + (a + rate * (b - a)));
    if (alpha != 2) {
        if (alpha == 1) rate = lbl_80300C18 - rate;
        (*(VObj_800A1A64**)(p + 0x244))->v7(p[0x248] * rate);
    }
    return 0;
}
#pragma pop
extern "C" s32 fn_800AE9FC(u8* p, s16 t, u8 a, s32 curve, s32 fade, f32 start, f32 end) {
    struct State {
        u8 pad0[0x28];
        VObj_800A1A64* messagePane;
        f32 messageX;
        f32 messageY;
        u8 messageAlpha;
        u8 pad1[3];
        VObj_800A1A64* messageText[2];
        u8 messageTextAlpha[2];
        u8 pad2[0xa];
        u8 messageIndex;
    };
    State* menu = (State*)p;
    if (t < 0) return 0;
    if (t > a) return 1;
    f32 rate = fn_800B0624(p, a, t, curve);
    f32 moved = rate * (end - start);
    f32 offset = start + moved;
    menu->messagePane->v2(menu->messageX, menu->messageY + offset);
    if (fade != 2) {
        if (fade == 1) rate = lbl_80300C18 - rate;
        menu->messagePane->v7(menu->messageAlpha * rate);
        menu->messageText[menu->messageIndex]->v7(menu->messageTextAlpha[menu->messageIndex] * rate);
    }
    return 0;
}

#pragma pop

extern "C" s32 fn_800AEB64(u8* p, s32 idx, s16 frame, u8 duration, s32 curve, s32 fade, f32 x, f32 y) {
    if (frame < 0) return 0;
    if (frame > duration) return 1;
    f32 rate = fn_800B0624(p, duration, frame, curve);
    u8* slot = p + idx * 0x10;
    f32 offset = rate * (y - x);
    VObj_800A1A64* pane = *(VObj_800A1A64**)(slot + 0x2e4);
    pane->v2(*(f32*)(p + idx * 4 + 0x328), *(f32*)(p + idx * 4 + 0x338) + (x + offset));
    if (fade != 2) {
        if (fade == 1) rate = lbl_80300C18 - rate;
        f32 alpha = p[idx + 0x324];
        (*(VObj_800A1A64**)(slot + 0x2e4))->v7(alpha * rate);
    }
    return 0;
}

extern "C" s32 fn_800AECB4(u8* p, s32 idx, s16 frame, u8 frameNum, s32 curve, s32 fade, f32 startY, f32 endY) {
    struct Entry {
        VObj_800A1A64* pane;
        u8 pad[0xc];
    };
    struct State {
        u8 pad[0x348];
        Entry entries[2];
        u8 alphas[4];
        f32 baseX[2];
        f32 baseY[2];
    };
    State* s = (State*)p;
    if (frame < 0) {
        return 0;
    }
    if (frame > frameNum) {
        return 1;
    }
    f32 rate = fn_800B0624(p, frameNum, frame, curve);
    f32 moved = rate * (endY - startY);
    s->entries[idx].pane->v2(s->baseX[idx], s->baseY[idx] + (startY + moved));
    if (fade != 2) {
        if (fade == 1) {
            rate = lbl_80300C18 - rate;
        }
        s->entries[idx].pane->v7(s->alphas[idx] * rate);
    }
    return 0;
}

extern "C" s32 fn_800AEE04(u8* p, s16 frame, u8 frameNum, s32 curve) {
    if (frame < 0) {
        return 0;
    }
    if (frame > frameNum) {
        return 1;
    }
    f32 rate = fn_800B0624(p, frameNum, frame, curve);
    s32 nextSide = p[0x4c] ^ 1;
    f32 nextAlpha = p[0x40 + nextSide];
    ((VObj_800A1A64**)(p + 0x38))[nextSide]->v7(nextAlpha * rate);
    s32 shownSide = p[0x4c];
    ((VObj_800A1A64**)(p + 0x38))[shownSide]->v7(p[0x40 + shownSide] * (lbl_80300C18 - rate));
    return 0;
}

extern "C" void fn_80060794(void*, void*, void*, void*);
extern "C" void fn_800B051C(u8* param_1) {
    char* base = (char*)lbl_802B7CA0 + 0x1424;
    fn_80060794(base, base + 0xfc, base + 0x100, param_1 + 8);
}

extern "C" void fn_800B0558(void* param_1) {
    void* obj = *(void**)((u8*)param_1 + 0xc);
    if (obj != nullptr) {
        register void** vtbl = *(void***)obj;
        void (*method)(void*, int) = (void(*)(void*, int))*(void**)((u8*)vtbl + 8);
        method(obj, 1);
    }
    fn_8015AB1C(*(void**)((u8*)param_1 + 0x14));
    void* obj2 = *(void**)((u8*)param_1 + 4);
    void** vtbl2 = *(void***)obj2;
    void (*method2)(void*) = (void(*)(void*))*(void**)((u8*)vtbl2 + 0x24);
    method2(obj2);
    
    s8 byte = *(s8*)(lbl_802C5524 + 4);
    if (byte >= 0) {
        s32 val = *(s32*)(lbl_802C5524 + 8) - 1;
        *(s32*)(lbl_802C5524 + 8) = val;
        if (val == 0) {
            mDoHIO_deleteChild((void*)(g_mDoHIO_root + 4));
            *(s8*)(lbl_802C5524 + 4) = -1;
        }
    }
}

extern "C" ResTIMG* fn_800B05F8(void* param_1, void* param_2) {
    return fn_8015FDA8(param_2, *(void**)((u8*)param_1 + 4));
}

extern "C" void fn_800B084C(void* param_1) {
    VObj_800A1A64* obj = *(VObj_800A1A64**)(lbl_802B7CA0 + 0x1394);
    obj->v3();
    f32 c = lbl_80300BFC;
    fn_80179CB4(*(void**)((char*)param_1 + 4), obj, c, c);
}

extern "C" void* fn_800B08B0(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8028739C;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

