#pragma use_lmw_stmw off
#include "types.h"
// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x8010cb9c-0x8010cd28 (1 functions). split_file divides it into the game's real files.

extern "C" void __register_global_object(void* object, void* destructor, void* regmem);
extern "C" void* fn_8010CB54(void* ptr, s16 param_2);
extern "C" void fn_8010BAE0(void);
extern "C" void fn_8010BD04(void);
extern "C" void fn_8010BD6C(void);
extern "C" void fn_8010BD90(void);
extern "C" void fn_8010BDDC(void);
extern "C" void fn_8010BE20(void);
extern "C" void fn_8010BEC4(void);
extern "C" void fn_8010C0EC(void);
extern "C" void fn_8010C188(void);
extern void* lbl_8028EAF8[];
extern u8 g_naviBackModeHIO[];
extern u8 lbl_802C5AF0[];

struct BackMode_8010CB9C {
    void f0();
    void f1();
    void f2();
    void f3();
    void f4();
    void f5();
    void f6();
    void f7();
    void f8();
};
typedef void (BackMode_8010CB9C::*Proc_8010CB9C)();

union PtmfUnion_8010CB9C {
    struct {
        s32 a;
        s32 b;
        void* c;
    } raw;
    Proc_8010CB9C p;
};

u8 lbl_8028E970[0x48] = {
    0x83, 0x82, 0x81, 0x5b, 0x83, 0x68, 0x91, 0x49, 0x91, 0xf0, 0x82, 0xd6, 0x96, 0xdf, 0x82, 0xe9,
    0x89, 0xe6, 0x96, 0xca, 0x00, 0x00, 0x00, 0x00, 0x64, 0x5f, 0x62, 0x61, 0x63, 0x6b, 0x4d, 0x6f,
    0x64, 0x65, 0x2e, 0x63, 0x70, 0x70, 0x00, 0x00, 0x6d, 0x42, 0x6d, 0x6f, 0x64, 0x65, 0x2e, 0x73,
    0x63, 0x72, 0x65, 0x65, 0x6e, 0x20, 0x21, 0x3d, 0x20, 0x30, 0x00, 0x00, 0x6d, 0x6f, 0x64, 0x65,
    0x2e, 0x62, 0x6c, 0x6f, 0x00, 0x00, 0x00, 0x00,
};
static PtmfUnion_8010CB9C s_p0 = { { 0, -1, (void*)fn_8010BAE0 } };
static PtmfUnion_8010CB9C s_p1 = { { 0, -1, (void*)fn_8010BD04 } };
static PtmfUnion_8010CB9C s_p2 = { { 0, -1, (void*)fn_8010BD6C } };
static PtmfUnion_8010CB9C s_p3 = { { 0, -1, (void*)fn_8010BD90 } };
static PtmfUnion_8010CB9C s_p4 = { { 0, -1, (void*)fn_8010BDDC } };
static PtmfUnion_8010CB9C s_p5 = { { 0, -1, (void*)fn_8010BE20 } };
static PtmfUnion_8010CB9C s_p6 = { { 0, -1, (void*)fn_8010BEC4 } };
static PtmfUnion_8010CB9C s_p7 = { { 0, -1, (void*)fn_8010C0EC } };
static PtmfUnion_8010CB9C s_p8 = { { 0, -1, (void*)fn_8010C188 } };
__declspec(section ".data") Proc_8010CB9C lbl_8028EA24[9] = {};
#pragma push
extern "C" void fn_8010CB9C(void) {
    *(void**)g_naviBackModeHIO = lbl_8028EAF8;
    *(s8*)(g_naviBackModeHIO + 4) = -1;
    *(s32*)(g_naviBackModeHIO + 8) = 0;
    g_naviBackModeHIO[0xc] = 10;
    g_naviBackModeHIO[0xd] = 10;
    *(f32*)(g_naviBackModeHIO + 0x10) = 100.0f;
    g_naviBackModeHIO[0x14] = 10;
    *(f32*)(g_naviBackModeHIO + 0x18) = 100.0f;
    g_naviBackModeHIO[0x1c] = 10;
    g_naviBackModeHIO[0x1d] = 4;
    g_naviBackModeHIO[0x1e] = 30;
    g_naviBackModeHIO[0x1f] = 200;
    g_naviBackModeHIO[0x20] = 0;
    g_naviBackModeHIO[0x21] = 30;
    g_naviBackModeHIO[0x22] = 90;
    __register_global_object(g_naviBackModeHIO, (void*)fn_8010CB54, lbl_802C5AF0);

    lbl_8028EA24[0] = s_p0.p;
    lbl_8028EA24[1] = s_p1.p;
    lbl_8028EA24[2] = s_p2.p;
    lbl_8028EA24[3] = s_p3.p;
    lbl_8028EA24[4] = s_p4.p;
    lbl_8028EA24[5] = s_p5.p;
    lbl_8028EA24[6] = s_p6.p;
    lbl_8028EA24[7] = s_p7.p;
    lbl_8028EA24[8] = s_p8.p;
}
#pragma pop
