#include "Game/RegionalOffsets.h"
#include "types.h"
#include "Game/SinitPoolChain.h"
#include "Game/ResultsDigits.h"
struct J2DScreen {
    J2DScreen();
    u8 pad[0x118];
};


extern "C" {
extern void* lbl_804B1CC8[];
extern int lbl_8053AF20;
extern void __dl__FPv(void* obj);

    typedef void (*DestructorFunc)(void*, int);
}

struct VObj {
    virtual ~VObj();
};

extern "C" void* lbl_804AF86C[];

struct PaneState {
    PaneState() : vtable(lbl_804AF86C) {}
    void** vtable;
    u8 pad[0x28];
};

struct J2DScreenVt {
    virtual ~J2DScreenVt();
    virtual void m0() = 0;
    virtual void m1() = 0;
    virtual void m2() = 0;
    virtual void m3() = 0;
    virtual void m4() = 0;
    virtual void m5() = 0;
    virtual void m6() = 0;
    virtual void m7() = 0;
    virtual void m8() = 0;
    virtual void m9() = 0;
    virtual void m10() = 0;
    virtual void m11() = 0;
    virtual void m12() = 0;
    virtual u32 m13(u32, u32, u32) = 0;
};

struct J2DScreenVt2 {
    virtual ~J2DScreenVt2();
    virtual void m0() = 0;
    virtual void m1() = 0;
    virtual void m2() = 0;
    virtual void m3() = 0;
    virtual void m4() = 0;
    virtual void m5() = 0;
    virtual void m6() = 0;
    virtual void m7() = 0;
    virtual void m8() = 0;
    virtual void m9() = 0;
    virtual void m10() = 0;
    virtual void m11() = 0;
    virtual u32 m12(u32, u32, u32) = 0;
};

struct J2DScreenSearch {
    virtual ~J2DScreenSearch();
    virtual void m0() = 0;
    virtual void m1() = 0;
    virtual void m2() = 0;
    virtual void m3() = 0;
    virtual void m4() = 0;
    virtual void m5() = 0;
    virtual void m6() = 0;
    virtual void m7() = 0;
    virtual void m8() = 0;
    virtual void m9() = 0;
    virtual void m10() = 0;
    virtual void m11() = 0;
    virtual void* search(u64 tag) = 0;
};

extern "C" {
extern char lbl_80490DA8[];
extern void* gGameSharedState[];
extern void setPriority__9J2DScreenFPCcUlP10JKRArchive(J2DScreen*, const char*, u32, void*);
extern void PaneState_Init(void*, u32);
}

extern "C" void Graphics_SetOrthoPort(void*);
extern u8* gGraphicsMgr;
extern f32 lbl_80543DB0;
struct J2DGrafContext;
extern "C" void draw__9J2DScreenFffPC14J2DGrafContext(J2DScreen*, f32, f32, const J2DGrafContext*);
extern "C" void* GetSharedArchiveResource(u32 type, const char* name);
extern const char* lbl_804B1CA0[];
extern void* lbl_80490C40[];
extern void* lbl_80490C78[];

struct TblVObj {
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void* s15(void*, void*, void*);
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void s50();
    virtual void s51();
    virtual void s52();
    virtual void s53();
    virtual void s54();
    virtual void s55();
    virtual void s56();
    virtual void s57();
    virtual void s58();
    virtual void s59();
    virtual void s60();
    virtual void s61();
    virtual void s62();
    virtual void s63();
    virtual void s64();
    virtual void s65();
    virtual void s66();
    virtual void s67();
    virtual void s68(void*, u32);
};

static inline void* Create(void* obj, void** tbl, int i) {
    return ((TblVObj*)obj)->s15(tbl, tbl[i], tbl[i + 1]);
}

static inline void Hide(void* pane) {
    ((bool*)pane)[0xb0] = false;
}

static inline void Attach(void* obj, void* handle) {
    ((TblVObj*)obj)->s68(handle, 0);
}
static inline u8* Search(void* screen, void** tbl, int i) {
    return (u8*)((J2DScreenSearch*)screen)->search(*(u64*)&tbl[i]);
}

static inline void SetDigit(u8* self, void** tbl, int idx, int digit) {
    void* h = GetSharedArchiveResource(0x54494D47, lbl_804B1CA0[digit]);
    Attach(Search(*(void**)(self + 4), tbl, idx), h);
    Attach(Search(*(void**)(self + 4), tbl, idx + 2), h);
}

static inline void SetDigits(u8* self, void** tbl, int idx, int tens, int ones) {
    SetDigit(self, tbl, idx, tens);
    SetDigit(self, tbl, idx + 4, ones);
}

static inline void SetDigits4(u8* self, void** tbl, int idx, int d0, int d1, int d3, int d2) {
    SetDigit(self, tbl, idx, d0);
    SetDigit(self, tbl, idx + 4, d1);
    SetDigit(self, tbl, idx + 8, d2);
    SetDigit(self, tbl, idx + 12, d3);
}

static inline void SetTime(u8* self, void** tbl, int idx, int a, int b) {
    SetDigits4(self, tbl, idx, a / 10, a % 10, b % 10, b / 10);
}

extern "C" f32 Hud_GetTopSlideOffset(void*);
extern "C" void PaneState_MoveFromCenter(void*, f32, f32);
extern void* gHud;
#pragma opt_propagation off
extern "C" void fn_8044998C(void* self_) {
    u8 b;
    void* handle;
    int i;
    int a;
    void* obj;
    void** p;
    int tens;
    int rem;
    u8* self = (u8*)self_;
    p = (void**)self;

    for (i = 0; i < 2; i++) {
        PaneState_MoveFromCenter(p[2], lbl_80543DB0, Hud_GetTopSlideOffset(gHud));
        p++;
    }
    if (self[0x13] & 1) {
        obj = ((J2DScreenSearch*)*(void**)(self + 4))->search(*(u64*)&lbl_80490C40[12]);
        if (((u8*)obj)[0xb0] == 0) {
            obj = ((J2DScreenSearch*)*(void**)(self + 4))->search(*(u64*)&lbl_80490C40[12]);
            ((u8*)obj)[0xb0] = 1;
        }
    } else {
        obj = ((J2DScreenSearch*)*(void**)(self + 4))->search(*(u64*)&lbl_80490C40[12]);
        if (((u8*)obj)[0xb0] != 0) {
            obj = ((J2DScreenSearch*)*(void**)(self + 4))->search(*(u64*)&lbl_80490C40[12]);
            ((u8*)obj)[0xb0] = 0;
        }
    }

    obj = ((J2DScreenSearch*)*(void**)(self + 4))->search(*(u64*)&lbl_80490C40[12]);
    if (((u8*)obj)[0xb0] != 0) {
        if (self[0x10] >= 100) {
            self[0x10] = 99;
        }
        b = self[0x10];
        tens = b % 10;
        handle = GetSharedArchiveResource(0x54494D47, lbl_804B1CA0[b / 10]);
        obj = ((J2DScreenSearch*)*(void**)(self + 4))->search(*(u64*)&lbl_80490C40[4]);
        ((TblVObj*)obj)->s68(handle, 0);
        obj = ((J2DScreenSearch*)*(void**)(self + 4))->search(*(u64*)&lbl_80490C40[6]);
        ((TblVObj*)obj)->s68(handle, 0);
        handle = GetSharedArchiveResource(0x54494D47, lbl_804B1CA0[tens]);
        obj = ((J2DScreenSearch*)*(void**)(self + 4))->search(*(u64*)&lbl_80490C40[8]);
        ((TblVObj*)obj)->s68(handle, 0);
        obj = ((J2DScreenSearch*)*(void**)(self + 4))->search(*(u64*)&lbl_80490C40[10]);
        ((TblVObj*)obj)->s68(handle, 0);
    }

    if (self[0x13] & 2) {
        obj = ((J2DScreenSearch*)*(void**)(self + 4))->search(*(u64*)&lbl_80490C78[24]);
        if (((u8*)obj)[0xb0] == 0) {
            obj = ((J2DScreenSearch*)*(void**)(self + 4))->search(*(u64*)&lbl_80490C78[24]);
            ((u8*)obj)[0xb0] = 1;
        }
    } else {
        obj = ((J2DScreenSearch*)*(void**)(self + 4))->search(*(u64*)&lbl_80490C78[24]);
        if (((u8*)obj)[0xb0] != 0) {
            obj = ((J2DScreenSearch*)*(void**)(self + 4))->search(*(u64*)&lbl_80490C78[24]);
            ((u8*)obj)[0xb0] = 0;
        }
    }

    obj = ((J2DScreenSearch*)*(void**)(self + 4))->search(*(u64*)&lbl_80490C78[24]);
    if (((u8*)obj)[0xb0] != 0) {
        if (self[0x11] >= 100) {
            self[0x11] = 99;
            self[0x12] = 99;
        }
        if (self[0x12] >= 100) {
            self[0x12] = 99;
        }
        a = self[0x11];
        b = self[0x12];
        rem = a % 10;
        tens = b / 10;
        handle = GetSharedArchiveResource(0x54494D47, lbl_804B1CA0[a / 10]);
        obj = ((J2DScreenSearch*)*(void**)(self + 4))->search(*(u64*)&lbl_80490C78[8]);
        ((TblVObj*)obj)->s68(handle, 0);
        obj = ((J2DScreenSearch*)*(void**)(self + 4))->search(*(u64*)&lbl_80490C78[10]);
        ((TblVObj*)obj)->s68(handle, 0);
        handle = GetSharedArchiveResource(0x54494D47, lbl_804B1CA0[rem]);
        obj = ((J2DScreenSearch*)*(void**)(self + 4))->search(*(u64*)&lbl_80490C78[12]);
        ((TblVObj*)obj)->s68(handle, 0);
        obj = ((J2DScreenSearch*)*(void**)(self + 4))->search(*(u64*)&lbl_80490C78[14]);
        ((TblVObj*)obj)->s68(handle, 0);
        handle = GetSharedArchiveResource(0x54494D47, lbl_804B1CA0[tens]);
        obj = ((J2DScreenSearch*)*(void**)(self + 4))->search(*(u64*)&lbl_80490C78[16]);
        ((TblVObj*)obj)->s68(handle, 0);
        obj = ((J2DScreenSearch*)*(void**)(self + 4))->search(*(u64*)&lbl_80490C78[18]);
        ((TblVObj*)obj)->s68(handle, 0);
        handle = GetSharedArchiveResource(0x54494D47, lbl_804B1CA0[b % 10]);
        obj = ((J2DScreenSearch*)*(void**)(self + 4))->search(*(u64*)&lbl_80490C78[20]);
        ((TblVObj*)obj)->s68(handle, 0);
        obj = ((J2DScreenSearch*)*(void**)(self + 4))->search(*(u64*)&lbl_80490C78[22]);
        ((TblVObj*)obj)->s68(handle, 0);
    }
    self[0x13] = 0;
}
#pragma opt_propagation reset
extern "C" void fn_8044A024(void* self_) {
    u8* self = (u8*)self_;
    Graphics_SetOrthoPort(gGraphicsMgr);
    f32 f = lbl_80543DB0;
    draw__9J2DScreenFffPC14J2DGrafContext(*(J2DScreen**)(self + 4), f, f, *(const J2DGrafContext**)(gGraphicsMgr + 0x10));
}

// Initialize the score and time panes with zero digits and hide their data markers.
extern "C" void fn_8044A06C(void* display) {
    ResultsDigits* digits = (ResultsDigits*)display;
    void* zeroTexture;

    digits->flags &= ~RESULTS_SCORE_DIRTY;
    zeroTexture = GetSharedArchiveResource(RESULTS_TEXTURE_RESOURCE, *(const char**)lbl_804B1CA0);
    Attach(Create(digits->screen, lbl_80490C40, RESULTS_SCORE_TENS), zeroTexture);
    Attach(Create(digits->screen, lbl_80490C40, RESULTS_SCORE_TENS_SHADOW), zeroTexture);
    Attach(Create(digits->screen, lbl_80490C40, RESULTS_SCORE_ONES), zeroTexture);
    Attach(Create(digits->screen, lbl_80490C40, RESULTS_SCORE_ONES_SHADOW), zeroTexture);
    digits->flags &= ~RESULTS_TIME_DIRTY;
    zeroTexture = GetSharedArchiveResource(RESULTS_TEXTURE_RESOURCE, *(const char**)lbl_804B1CA0);
    Attach(Create(digits->screen, lbl_80490C78, RESULTS_TIME_FIRST), zeroTexture);
    Attach(Create(digits->screen, lbl_80490C78, RESULTS_TIME_FIRST_SHADOW), zeroTexture);
    Attach(Create(digits->screen, lbl_80490C78, RESULTS_TIME_SECOND), zeroTexture);
    Attach(Create(digits->screen, lbl_80490C78, RESULTS_TIME_SECOND_SHADOW), zeroTexture);
    Attach(Create(digits->screen, lbl_80490C78, RESULTS_TIME_THIRD), zeroTexture);
    Attach(Create(digits->screen, lbl_80490C78, RESULTS_TIME_THIRD_SHADOW), zeroTexture);
    Attach(Create(digits->screen, lbl_80490C78, RESULTS_TIME_FOURTH), zeroTexture);
    Attach(Create(digits->screen, lbl_80490C78, RESULTS_TIME_FOURTH_SHADOW), zeroTexture);
    Hide(Create(digits->screen, lbl_80490C40, RESULTS_SCORE_DATA));
    void* tagHigh = *(void* volatile*)&lbl_80490C78[RESULTS_TIME_DATA];
    TblVObj* screen = *(TblVObj* volatile*)&digits->screen;
    void* tagLow = lbl_80490C78[RESULTS_TIME_DATA + 1];
    Hide(screen->s15(lbl_80490C78, tagHigh, tagLow));
}

extern "C" void* fn_8044A418(VObj** param_1, short param_2) {
    if (param_1 != 0) {
        *(void**)param_1 = lbl_804B1CC8;
        delete param_1[1];
        param_1[1] = 0;
        for (int i = 0; i < 2; i++) {
            delete param_1[2 + i];
            param_1[2 + i] = 0;
        }
        lbl_8053AF20 = 0;
        if (param_2 > 0) {
            __dl__FPv(param_1);
        }
    }
    return param_1;
}

extern "C" void* fn_8044A4D4(void** param_1) {
    *param_1 = lbl_804B1CC8;
    lbl_8053AF20 = (int)param_1;
    param_1[1] = new J2DScreen();
    setPriority__9J2DScreenFPCcUlP10JKRArchive((J2DScreen*)param_1[1], lbl_80490DA8, 0x1100000, gGameSharedState[SHARED_SCENE_ARCHIVE / sizeof(void*)]);
    param_1[2] = new PaneState();
    PaneState_Init(param_1[2], (u32)((J2DScreenSearch*)param_1[1])->search(0x4e646174613030LL));
    param_1[3] = new PaneState();
    PaneState_Init(param_1[3], (u32)((J2DScreenSearch*)param_1[1])->search(0x4e646174613031LL));
    ((u8*)param_1)[0x10] = 0;
    ((u8*)param_1)[0x11] = 0;
    ((u8*)param_1)[0x12] = 0;
    ((u8*)param_1)[0x13] = 0;
    return param_1;
}

