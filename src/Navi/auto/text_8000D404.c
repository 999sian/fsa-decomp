#include "types.h"
extern "C" char lbl_80203B80[];
extern "C" void OSReport_Error(const char*, ...);
extern "C" void OSPanic(const char*, int, const char*, ...);
extern "C" void fn_801AC4DC(void*, void*);
extern "C" void* __nw__FUl(u32);
struct Heap_8000E448 {
    virtual void m0();
    virtual void m1();
    virtual u32 getHeapType();
};
struct Strip_8001199C {
    u8 pad[8];
    void* positions[2];
    void* texCoords[2];
};
#include "dolphin/gx/GXVert.h"
#include "dolphin/gx/GXTev.h"
#include "Navi/JSystem/J3DTevStage.h"
#include "Dolphin/mtx.h"

struct NaviActor {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
};
extern void* lbl_802FEBA0;
extern void* lbl_802FEBA4;

extern void* lbl_80299A8C[];

extern "C" void* lbl_8020491C[];
extern void* lbl_80204948[];
extern "C" void fn_8015AB1C(void* ptr);
extern "C" void fn_801A9E44(void*);
extern "C" void fn_801A9A60(void*);
extern "C" void fn_801A9930(void*);
extern "C" void fn_80159528(int, int, int, int, int, int, int);
extern "C" int* lbl_802FF6E0;
extern "C" void* JUTAssertion_getSDevice(void);
extern "C" void JUTAssertion_showAssert_f(void*, const char*, int, const char*, const char*, ...);
extern "C" void fn_80007AB8(const char*, int, const char*, ...);
extern "C" char lbl_80203B9C[];
extern "C" char lbl_802FB810[3];
extern "C" char lbl_802FB814[5];
extern "C" float lbl_802FFB6C;
extern "C" float lbl_802FFB68;
extern "C" void fn_80116840(void* p, f32 a, f32 b);
extern "C" char lbl_80203E4C[];
extern "C" char lbl_80203E28[];
extern "C" char lbl_80203F2C[];
extern "C" void* lbl_802FEBA4;
extern "C" void* lbl_802FEBA8;
extern "C" void* lbl_802FEBAC;
extern "C" void* JKRHeap_sCurrentHeap;
extern "C" void* fn_8015C788(u32 size, void* heap, u32 flags);
extern "C" void fn_8015A644(void* ptr, s32 flag);
extern "C" void fn_80159BA4(void* p);
extern "C" char lbl_80202614[];
extern "C" u8 lbl_80301D1C[2];
extern "C" void* lbl_802046F4[];
extern "C" void* lbl_80204984[];
extern "C" void fn_801AA6C0(void* p, s32 v);
extern "C" int fn_800104BC(void* self, void* p2, f32 f, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11, u32 a12, u32 a13, u32 a14);

// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x8000d404-0x80012630 (157 functions). split_file divides it into the game's real files.

extern "C" void* fn_8000D404(void* ptr, s16 param_2) {
    if (ptr != nullptr && param_2 > 0) {
        fn_8015AB1C(ptr);
    }
    return ptr;
}

extern "C" void* fn_8000D440(void* ptr, s16 param_2) {
    if (ptr != nullptr && param_2 > 0) {
        fn_8015AB1C(ptr);
    }
    return ptr;
}

extern char g_j3dSys[];
extern f32 lbl_802FF238;
extern Vec lbl_802EE5C8;
extern Mtx lbl_802EE58C;
extern "C" void fn_801C5DA8(void*, void*, void*);
extern "C" void fn_801C5D74(void*, void*);
#pragma scheduling on
extern "C" void fn_8000D47C(void* matrix, void* transform, u16 joint) {
    f32* m = (f32*)matrix;
    f32* a = (f32*)transform;
    u8 unit;
    if ((f32)__fabs(a[0] - lbl_802FFB68) < lbl_802FF238 &&
        (f32)__fabs(a[1] - lbl_802FFB68) < lbl_802FF238 &&
        (f32)__fabs(a[2] - lbl_802FFB68) < lbl_802FF238) {
        (*(u8**)(*(char**)(*(char**)(g_j3dSys + 0x38) + 0x84) + 4))[joint] = 1;
        unit = 1;
    } else {
        (*(u8**)(*(char**)(*(char**)(g_j3dSys + 0x38) + 0x84) + 4))[joint] = 0;
        unit = 0;
    }
    m[3] = a[5];
    m[7] = a[6];
    m[11] = a[7];
    if (!unit) {
        f32 x = a[0], y = a[1], z = a[2];
        m[0] *= x;
        m[1] *= y;
        m[2] *= z;
        m[4] *= x;
        m[5] *= y;
        m[6] *= z;
        m[8] *= x;
        m[9] *= y;
        m[10] *= z;
    }
    char* model = *(char**)(g_j3dSys + 0x38);
    if ((*(u8***)(*(char**)(model + 4) + 0x28))[joint][0x17] == 1) {
        f32 x = lbl_802FFB68 / lbl_802EE5C8.x;
        f32 y = lbl_802FFB68 / lbl_802EE5C8.y;
        f32 z = lbl_802FFB68 / lbl_802EE5C8.z;
        m[0] *= x;
        m[1] *= x;
        m[2] *= x;
        m[4] *= y;
        m[5] *= y;
        m[6] *= y;
        m[8] *= z;
        m[9] *= z;
        m[10] *= z;
    }
    fn_801C5DA8(lbl_802EE58C, m, lbl_802EE58C);
    fn_801C5D74(lbl_802EE58C, (*(Mtx**)(*(char**)(*(char**)(g_j3dSys + 0x38) + 0x84) + 12))[joint]);
    lbl_802EE5C8 = *(Vec*)a;
}
#pragma scheduling reset
extern "C" void fn_801B016C(void*, void*);
extern "C" void fn_801B0240(void*, void*);
extern "C" void fn_801AA6F0(void*);
extern "C" char lbl_80203BC4[];
extern "C" char g_j3dSys[];
extern "C" char lbl_802FB81C[3];
extern "C" char lbl_80204000[];
extern "C" char lbl_802040A0[];
extern "C" char lbl_80203B38[];
extern "C" void fn_80192688(void*);
extern "C" void fn_801DE24C(s32);
extern "C" void fn_801DA364(void);
extern "C" void fn_801D9F18(s32, s32);
extern "C" void fn_801DA39C(s32, s32, s32, s32, s32);
extern "C" void fn_801DAC08(s32, void*, s32);
extern "C" void fn_801DF0BC(void*, s32);
extern "C" void fn_801DF2A4(void*, s32);
extern "C" void fn_801DF2F4(void*, s32);
extern "C" u8 fn_8000D6F4(void* self) {
    if (*(void**)((u8*)self + 4) == nullptr) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), lbl_80203B9C, 0x16e, lbl_802FB810, lbl_80203BC4);
        fn_80007AB8(lbl_80203B9C, 0x16e, lbl_802FB814);
    }
    fn_801AA6F0(*(void**)((u8*)self + 4));
    u32 result = 1;
    void* p = *(void**)((u8*)self + 4);
    if ((*(u8*)((u8*)p + 5) & 1) == 0 && lbl_802FFB6C != *(f32*)((u8*)p + 0xc)) {
        result = 0;
    }
    return (u8)result;
}

#pragma use_lmw_stmw off
extern "C" int fn_8000D798(u8** self, void* model, u8* anim, int play, int mode, f32 speed, int start, int end) {
    char* base = lbl_80203B80;
    bool ok = !play;
    if (!ok) {
        ok = self[1] != nullptr;
        if (!ok) {
            if ((*(u32 (***) (void*))JKRHeap_sCurrentHeap)[4](JKRHeap_sCurrentHeap) != 0x534C4944) {
            OSReport_Error(base);
            ok = false;
        } else {
            ok = true;
        }
        }
    }
    if (ok) ok = model != nullptr;
    if (ok) ok = anim != nullptr;
    if (!ok) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), base + 0x1c, 0x18b, lbl_802FB810, base + 0x54);
        OSPanic(base + 0x1c, 0x18b, lbl_802FB814);
    }
    self[2] = anim;
    fn_801AC4DC(self[2], model);
    if (play) {
        s16 maxFrame = *(s16*)(self[2]+6);
        if (mode < 0) mode = self[2][4];
        if (!self[1]) {
            if ((*(u32 (***) (void*))JKRHeap_sCurrentHeap)[4](JKRHeap_sCurrentHeap) != 0x534C4944) {
            OSReport_Error(base);
            ok = false;
        } else {
            ok = true;
        }
            if (!ok) {
                JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), base + 0x1c, 0x148, lbl_802FB810, base + 0x2c);
        OSPanic(base + 0x1c, 0x148, lbl_802FB814);
            }
            u8* ctrl = (u8*)__nw__FUl(20);
            if (ctrl) {
                *(void***)ctrl = lbl_80204984;
                fn_801AA6C0(ctrl, 0);
            }
            self[1] = ctrl;
            if (!self[1]) return 0;
        }
        u8* p = self[1];
        *(s16*)(p+6) = (s16)start;
        *(f32*)(p+16) = (s16)start;
        if ((s16)end < 0) fn_801AA6C0(self[1], maxFrame);
        else fn_801AA6C0(self[1], end);
        self[1][4] = mode;
        *(f32*)(self[1]+12) = speed;
        if (speed >= lbl_802FFB6C) *(f32*)(self[1]+16) = (s16)start;
        else *(f32*)(self[1]+16) = *(s16*)(self[1]+8);
        *(s16*)(self[1]+10) = *(f32*)(self[1]+16);
        return 1;
    }
    return 1;
}
#pragma use_lmw_stmw reset
extern "C" void mDoExt_bpkAnm_entry(void* self, void* arg, f32 value) {
    *(f32*)(*(u8**)((u8*)self + 8) + 8) = value;
    fn_801B016C(arg, *(void**)((u8*)self + 8));
}

extern "C" void fn_801ACD84(void*, void*);
#pragma use_lmw_stmw off
extern "C" int fn_8000DABC(u8** self, void* model, u8* anim, int play, int attr, f32 speed, int start, int end) {
    int mode = attr;
    char* base = lbl_80203B80;
    bool ok = !play;
    if (!ok) ok = self[1] != nullptr;
        if (!ok) {
            if ((*(u32 (***) (void*))JKRHeap_sCurrentHeap)[4](JKRHeap_sCurrentHeap) != 0x534C4944) {
            OSReport_Error(base);
            ok = false;
        } else {
            ok = true;
        }
        }
    if (ok) ok = model != nullptr;
    if (ok) ok = anim != nullptr;
    if (!ok) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), base + 0x1c, 0x1bc, lbl_802FB810, base + 0xb8);
        OSPanic(base + 0x1c, 0x1bc, lbl_802FB814);
    }
    self[2] = anim;
    fn_801ACD84(self[2], model);
    if (play) {
        s16 maxFrame = *(s16*)(self[2]+6);
        if (mode < 0) mode = self[2][4];
        if (!self[1]) {
            if ((*(u32 (***) (void*))JKRHeap_sCurrentHeap)[4](JKRHeap_sCurrentHeap) != 0x534C4944) {
            OSReport_Error(base);
            ok = false;
        } else {
            ok = true;
        }
            if (!ok) {
                JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), base + 0x1c, 0x148, lbl_802FB810, base + 0x2c);
        OSPanic(base + 0x1c, 0x148, lbl_802FB814);
            }
            u8* ctrl = (u8*)__nw__FUl(20);
            if (ctrl) {
                *(void***)ctrl = lbl_80204984;
                fn_801AA6C0(ctrl, 0);
            }
            self[1] = ctrl;
            if (!self[1]) return 0;
        }
        u8* p = self[1];
        *(s16*)(p+6) = (s16)start;
        *(f32*)(p+16) = (s16)start;
        if ((s16)end < 0) fn_801AA6C0(self[1], maxFrame);
        else fn_801AA6C0(self[1], end);
        self[1][4] = mode;
        *(f32*)(self[1]+12) = speed;
        if (speed >= lbl_802FFB6C) *(f32*)(self[1]+16) = (s16)start;
        else *(f32*)(self[1]+16) = *(s16*)(self[1]+8);
        *(s16*)(self[1]+10) = *(f32*)(self[1]+16);
        return 1;
    }
    return 1;
}
#pragma use_lmw_stmw reset
extern "C" void fn_801ACED4(void*, void*);
#pragma use_lmw_stmw off
extern "C" int fn_8000DE00(u8** self, void* model, u8* anim, int play, int attr, f32 speed, int start, int end) {
    char* base = lbl_80203B80;
    s16 mode = attr;
    bool ok = play == 0;
    if (!ok) {
        bool allocated = self[1] != nullptr;
        ok = allocated;
        if (!ok) {
            if ((*(u32 (***) (void*))JKRHeap_sCurrentHeap)[4](JKRHeap_sCurrentHeap) != 0x534C4944) {
            OSReport_Error(base);
            ok = false;
        } else {
            ok = true;
        }
        }
    }
    if (ok) ok = model != nullptr;
    if (ok) ok = anim != nullptr;
    if (!ok) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), base + 0x1c, 0x1ec, lbl_802FB810, base + 0x11c);
        OSPanic(base + 0x1c, 0x1ec, lbl_802FB814);
    }
    self[2] = anim;
    fn_801ACED4(self[2], model);
    if (play) {
        s16 maxFrame = *(s16*)(self[2]+6);
        if (mode < 0) mode = self[2][4];
        if (!self[1]) {
            if ((*(u32 (***) (void*))JKRHeap_sCurrentHeap)[4](JKRHeap_sCurrentHeap) != 0x534C4944) {
            OSReport_Error(base);
            ok = false;
        } else {
            ok = true;
        }
            if (!ok) {
                JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), base + 0x1c, 0x148, lbl_802FB810, base + 0x2c);
        OSPanic(base + 0x1c, 0x148, lbl_802FB814);
            }
            u8* ctrl = (u8*)__nw__FUl(20);
            if (ctrl) {
                *(void***)ctrl = lbl_80204984;
                fn_801AA6C0(ctrl, 0);
            }
            self[1] = ctrl;
            if (!self[1]) return 0;
        }
        u8* p = self[1];
        *(s16*)(p+6) = (s16)start;
        *(f32*)(p+16) = (s16)start;
        if ((s16)end < 0) fn_801AA6C0(self[1], maxFrame);
        else fn_801AA6C0(self[1], end);
        self[1][4] = mode;
        *(f32*)(self[1]+12) = speed;
        if (speed >= lbl_802FFB6C) *(f32*)(self[1]+16) = (s16)start;
        else *(f32*)(self[1]+16) = *(s16*)(self[1]+8);
        *(s16*)(self[1]+10) = *(f32*)(self[1]+16);
        return 1;
    }
    return 1;
}
#pragma use_lmw_stmw reset

extern "C" void fn_801B033C(void*, void*);
extern "C" void mDoExt_btkAnm_entry(void* self, void* arg, f32 value) {
    *(f32*)(*(u8**)((u8*)self + 8) + 8) = value;
    fn_801B033C(arg, *(void**)((u8*)self + 8));
}

#pragma opt_propagation off
extern "C" void fn_801AD598(void*, void*);
#pragma use_lmw_stmw off
extern "C" int fn_8000E124(u8** self, void* model, u8* anim, int play, int mode, f32 speed, int start, int end) {
    char* base = lbl_80203B80;
    bool ok = !play;
    if (!ok) ok = self[1] != nullptr;
    if (!ok) {
            if ((*(u32 (***) (void*))JKRHeap_sCurrentHeap)[4](JKRHeap_sCurrentHeap) != 0x534C4944) {
            OSReport_Error(base);
            ok = false;
        } else {
            ok = true;
        }
    }
    if (ok) ok = model != nullptr;
    if (ok) ok = anim != nullptr;
    if (!ok) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), base + 0x1c, 0x21c, lbl_802FB810, base + 0x180);
        OSPanic(base + 0x1c, 0x21c, lbl_802FB814);
    }
    self[2] = anim;
    fn_801AD598(self[2], model);
    if (play) {
        s16 maxFrame = *(s16*)(self[2]+6);
        if (mode < 0) mode = self[2][4];
        if (!self[1]) {
            if ((*(u32 (***) (void*))JKRHeap_sCurrentHeap)[4](JKRHeap_sCurrentHeap) != 0x534C4944) {
            OSReport_Error(base);
            ok = false;
        } else {
            ok = true;
        }
            if (!ok) {
                JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), base + 0x1c, 0x148, lbl_802FB810, base + 0x2c);
        OSPanic(base + 0x1c, 0x148, lbl_802FB814);
            }
            u8* ctrl = (u8*)__nw__FUl(20);
            if (ctrl) {
                *(void***)ctrl = lbl_80204984;
                fn_801AA6C0(ctrl, 0);
            }
            self[1] = ctrl;
            if (!self[1]) return 0;
        }
        u8* p = self[1];
        *(s16*)(p+6) = (s16)start;
        *(f32*)(p+16) = (s16)start;
        if ((s16)end < 0) fn_801AA6C0(self[1], maxFrame);
        else fn_801AA6C0(self[1], end);
        self[1][4] = mode;
        *(f32*)(self[1]+12) = speed;
        if (speed >= lbl_802FFB6C) *(f32*)(self[1]+16) = (s16)start;
        else *(f32*)(self[1]+16) = *(s16*)(self[1]+8);
        *(s16*)(self[1]+10) = *(f32*)(self[1]+16);
        return 1;
    }
    return 1;
}
#pragma use_lmw_stmw reset
#pragma opt_propagation reset

extern "C" void fn_801B05E0(void*, void*);
extern "C" void mDoExt_brkAnm_entry(void* self, void* arg, f32 value) {
    *(f32*)(*(u8**)((u8*)self + 8) + 8) = value;
    fn_801B05E0(arg, *(void**)((u8*)self + 8));
}

extern void* lbl_8029B5F8[];
#pragma use_lmw_stmw off
extern "C" int fn_8000E448(u8** obj, void* model, u8* anim, int play, int mode, f32 speed, int start, int end, bool reuse) {
    u8** self = obj;
    bool ok = reuse;
    char* base = lbl_80203B80;
    if (!ok) {
            if (((Heap_8000E448*)JKRHeap_sCurrentHeap)->getHeapType() != 0x534C4944) {
            OSReport_Error(base);
            ok = false;
        } else {
            ok = true;
        }
    }
    if (ok) ok = model != nullptr;
    if (ok) ok = anim != nullptr;
    if (!ok) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), base + 0x1c, 0x24a, lbl_802FB810, base + 0x1e4);
        OSPanic(base + 0x1c, 0x24a, lbl_802FB814);
    }
    self[2] = anim;
    if (!reuse) {
        u8* calc = (u8*)__nw__FUl(12);
        if (calc) {
            u8* anm = self[2];
            *(void***)calc = lbl_8029B5F8;
            *(u8**)(calc+4) = anm;
            *(u32*)(calc+8) = 1;
        }
        self[3] = calc;
        if (!self[3]) return 0;
    } else {
        *(u8**)(self[3]+4) = self[2];
    }
    if (play) {
        s16 maxFrame = *(s16*)(self[2]+6);
        int attr;
        if (mode < 0) attr = self[2][4];
        else attr = mode;
        if (!self[1]) {
            if (((Heap_8000E448*)JKRHeap_sCurrentHeap)->getHeapType() != 0x534C4944) {
            OSReport_Error(base);
            ok = false;
        } else {
            ok = true;
        }
            if (!ok) {
                JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), base + 0x1c, 0x148, lbl_802FB810, base + 0x2c);
        OSPanic(base + 0x1c, 0x148, lbl_802FB814);
            }
            u8* ctrl = (u8*)__nw__FUl(20);
            if (ctrl) {
                *(void***)ctrl = lbl_80204984;
                fn_801AA6C0(ctrl, 0);
            }
            self[1] = ctrl;
            if (!self[1]) return 0;
        }
        u8* p = self[1];
        *(s16*)(p+6) = (s16)start;
        *(f32*)(p+16) = (s16)start;
        if ((s16)end < 0) fn_801AA6C0(self[1], maxFrame);
        else fn_801AA6C0(self[1], end);
        self[1][4] = attr;
        *(f32*)(self[1]+12) = speed;
        if (speed >= 0.0f) *(f32*)(self[1]+16) = (s16)start;
        else *(f32*)(self[1]+16) = *(s16*)(self[1]+8);
        *(s16*)(self[1]+10) = *(f32*)(self[1]+16);
        return 1;
    }
    return 1;
}

#pragma push
#pragma opt_propagation off
#pragma scheduling on
#pragma use_lmw_stmw off
extern "C" int fn_8000E7B0(u8** self, u8* anim, int play, int mode, f32 speed, int start, int end, bool reuse) {
    extern void* lbl_802048F0[];
    char* base = lbl_80203B80;
    bool ok = reuse;
    if (!ok) {
            if (((Heap_8000E448*)JKRHeap_sCurrentHeap)->getHeapType() != 0x534C4944) {
            OSReport_Error(base);
            ok = false;
        } else {
            ok = true;
        }
    }
    if (ok) ok = anim != nullptr;
    if (!ok) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), base + 0x1c, 0x27e, lbl_802FB810, base + 0x228);
        OSPanic(base + 0x1c, 0x27e, lbl_802FB814);
    }
    self[2] = anim;
    if (!reuse) {
        u8* calc = (u8*)__nw__FUl(12);
        if (calc) {
            u8* anm = self[2];
            *(void***)calc = lbl_80204948;
            *(void***)calc = lbl_8020491C;
            *(u8**)(calc+4) = anm;
            *(void***)calc = lbl_802048F0;
        }
        self[3] = calc;
        if (!self[3]) return 0;
    } else {
        (*(void (***)(void*, void*))self[3])[3](self[3], self[2]);
    }
    if (play) {
        s16 maxFrame = *(s16*)(self[2]+6);
        u8 attr;
        if (mode < 0) attr = self[2][4];
        else attr = mode;
        if (!self[1]) {
            if (((Heap_8000E448*)JKRHeap_sCurrentHeap)->getHeapType() != 0x534C4944) {
            OSReport_Error(base);
            ok = false;
        } else {
            ok = true;
        }
            if (!ok) {
                JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), base + 0x1c, 0x148, lbl_802FB810, base + 0x2c);
        OSPanic(base + 0x1c, 0x148, lbl_802FB814);
            }
            u8* ctrl = (u8*)__nw__FUl(20);
            if (ctrl) {
                *(void***)ctrl = lbl_80204984;
                fn_801AA6C0(ctrl, 0);
            }
            self[1] = ctrl;
            if (!self[1]) return 0;
        }
        u8* p = self[1];
        *(s16*)(p+6) = (s16)start;
        *(f32*)(p+16) = (s16)start;
        if ((s16)end < 0) fn_801AA6C0(self[1], maxFrame);
        else fn_801AA6C0(self[1], end);
        self[1][4] = attr;
        *(f32*)(self[1]+12) = speed;
        if (speed >= 0.0f) *(f32*)(self[1]+16) = (s16)start;
        else *(f32*)(self[1]+16) = *(s16*)(self[1]+8);
        *(s16*)(self[1]+10) = *(f32*)(self[1]+16);
        return 1;
    }
    return 1;
}
#pragma use_lmw_stmw reset
#pragma pop

#pragma use_lmw_stmw reset

extern "C" void fn_8000EAE0(void* ptr, u32 value) {
    *(u32*)((char*)ptr + 4) = value;
}

extern "C" void* fn_8000EAE8(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8020491C;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_80204948;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern void* lbl_80204948[];
extern void* lbl_80204820[];
extern void* lbl_80204720[];
extern void* lbl_8020474C[];
extern "C" void fn_801AF42C(void*, void*);
extern "C" void fn_801AF744(void*);
extern char* lbl_802FF704;
extern "C" void fn_8015AB1C(void* ptr);
extern "C" void* fn_8000EB44(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80204948;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void fn_8000EBA8(void) {}

extern "C" void fn_8000EBAC(void) {
}

extern "C" void fn_8000EBB0(void) {
}

extern "C" void fn_8000EBB4(void) {
}

extern "C" void fn_801A9E44(void* p);
extern "C" void fn_801A9A60(void* p);
extern "C" void fn_801A9930(void* p);
extern "C" u32 fn_8015C960(u32 p);
extern "C" char lbl_80203E08[];
extern "C" void fn_8000EBB8(NaviActor* param_1) {
    u32* self = (u32*)param_1;
    if (*(u32*)(self[1] + 0x1c) == 1 && *(u16*)(self[1] + 0x74) != 1) {
        param_1->vf2();
        param_1->vf3();
        fn_801A9E44(param_1);
        param_1->vf1();
    } else {
        fn_801A9A60(param_1);
        param_1->vf0();
        fn_801A9930(param_1);
    }
    param_1->vf5();
}

extern "C" void fn_8000EC78(u32* param_1) {
    if (*(u32*)(param_1[1] + 0x1c) == 1 && *(u16*)(param_1[1] + 0x74) != 1) {
        (*(void (**)(u32*))(*(u32**)param_1 + 5))(param_1);
        fn_801A9E44(param_1);
        (*(void (**)(u32*))(*(u32**)param_1 + 3))(param_1);
    } else {
        fn_801A9A60(param_1);
        (*(void (**)(u32*))(*(u32**)param_1 + 3))(param_1);
        fn_801A9930(param_1);
    }
    (*(void (**)(u32*))(*(u32**)param_1 + 7))(param_1);
}

extern "C" int fn_8000ED24()
{
	return 0;
}

extern "C" int fn_8000ED2C()
{
	return 0;
}

extern "C" int fn_8000ED34()
{
	return 0;
}

extern "C" int fn_8000ED3C()
{
	return 0;
}

extern "C" int fn_8000ED44()
{
	return 0;
}

extern "C" int fn_8000ED4C()
{
	return 0;
}

extern "C" int fn_8000ED54()
{
	return 0;
}

extern "C" int fn_8000ED5C()
{
	return 0;
}

extern "C" int fn_8000ED64()
{
	return 0;
}

extern "C" int fn_8000ED6C()
{
	return 0;
}

extern "C" int fn_8000ED74()
{
	return 0;
}

extern "C" int fn_8000ED7C(void) {
    return 0xFFFF;
}

extern "C" int fn_8000ED88()
{
	return 0;
}

extern "C" int fn_8000ED90()
{
	return 0;
}

extern "C" int fn_8000ED98()
{
	return 0;
}

extern "C" int fn_8000EDA0()
{
	return 0;
}

extern "C" int fn_8000EDA8()
{
	return 0;
}

extern "C" int fn_8000EDB0()
{
	return 0;
}

extern "C" BOOL fn_8000EDB8(void);
extern "C" BOOL fn_8000EDB8(void)
{
    return TRUE;
}

extern "C" int fn_8000EDC0()
{
	return 0;
}

extern "C" int fn_8000EDC8()
{
	return 0;
}

extern "C" int fn_8000EDD0()
{
	return 0;
}

extern "C" int fn_8000EDD8()
{
	return 0;
}

extern "C" int fn_8000EDE0()
{
	return 0;
}

extern "C" int fn_8000EDE8()
{
	return 0;
}

extern "C" int fn_8000EDF0()
{
	return 0;
}

extern "C" void fn_8000EDF8(void) {
}

extern "C" void fn_8000EDFC(void) {
}

extern "C" void fn_8000EE00(void) {
}

extern "C" void fn_8000EE04(void) {
}

extern "C" void fn_8000EE08(void) {
}

extern "C" void* fn_8000EE0C(void* ptr, s16 param_2) {
    if (ptr != nullptr && param_2 > 0) {
        fn_8015AB1C(ptr);
    }
    return ptr;
}

extern "C" void fn_8000EE48(void) {
}

extern "C" void* fn_8000EE4C(void* ptr, s16 param_2) {
    if (ptr != nullptr && param_2 > 0) {
        fn_8015AB1C(ptr);
    }
    return ptr;
}

extern "C" void fn_8000EE88(void) {
}

extern "C" void fn_8000EE8C(void) {
}

extern "C" void fn_8000EE90(void) {}

extern "C" void fn_8000EE94(void) {}

extern "C" void fn_8000EE98(void) {}

extern "C" void fn_8000EE9C(void) {}

extern "C" void fn_8000EEA0(void) {}

extern "C" void fn_8000EEA4(void) {}

extern "C" void fn_8000EEA8(void) {}

extern "C" void fn_8000EEAC(void) {}

extern "C" void fn_8000EEB0(void) {}

extern "C" void fn_8000EEB4(void) {}

extern "C" void fn_8000EEB8(void) {}

extern "C" void fn_8000EEBC(void) {}

extern "C" void fn_8000EEC0(void) {
}

extern "C" void fn_8000EEC4(void) {
}

extern "C" void fn_8000EEC8(void) {
}

extern "C" u32 lbl_80301D14;
extern "C" void fn_8000EECC(u32* p) {
    *p = lbl_80301D14;
}

extern "C" u32 lbl_80301D08;
extern "C" void fn_8000EF10(u32* p) {
    *p = lbl_80301D08;
}

extern "C" u8 lbl_80301D30;
extern "C" void fn_8000EF1C(u8* p) {
    *p = lbl_80301D30;
}

extern "C" u32 lbl_80301D04;
extern "C" void fn_8000EF28(u32* p) {
    *p = lbl_80301D04;
}

extern "C" u8 lbl_80202628[];
extern "C" void fn_8000EF34(u32* param_1) {
    *param_1 = 0;
    *param_1 = (*param_1 & 0xfffffffc) | lbl_80202628[0];
    *param_1 = (*param_1 & 0xfffffff3) | ((lbl_80202628[1] & 0xff) << 2);
    *param_1 = (*param_1 & 0xffffff8f) | ((lbl_80202628[2] & 0xff) << 4);
    *param_1 = (*param_1 & 0xffffe1ff) | ((lbl_80202628[3] & 0xff) << 9);
    *param_1 = (*param_1 & 0xffff1fff) | ((lbl_80202628[4] & 0xff) << 13);
    *param_1 = (*param_1 & 0xfff8ffff) | ((lbl_80202628[5] & 0xff) << 16);
    *param_1 = (*param_1 & 0xffefffff) | ((lbl_80202628[6] & 0xff) << 20);
    *param_1 = (*param_1 & 0xfff7ffff) | ((lbl_80202628[7] & 0xff) << 19);
    *param_1 = (*param_1 & 0xfffffe7f) | ((lbl_80202628[8] & 0xff) << 7);
}

extern "C" u8 lbl_80301D1C[2];
extern "C" void fn_8000F080(NaviJ3DTevStage* stage, const NaviJ3DTevStageInfo& info);
extern "C" void* fn_8000F018(void* self) {
    fn_8000F080((NaviJ3DTevStage*)self, *(const NaviJ3DTevStageInfo*)lbl_80202614);
    u8* p = (u8*)self;
    p[7] = (p[7] & ~0x0c) | (((u8)lbl_80301D1C[1]) << 2);
    p[7] = (p[7] & ~3) | lbl_80301D1C[0];
    return self;
}

#pragma use_lmw_stmw off
#pragma opt_lifetimes off
extern "C" void fn_8000F080(NaviJ3DTevStage* __restrict stage, const NaviJ3DTevStageInfo& __restrict info) {
    stage->setTevColorOp(info.colorOp, info.colorBias, info.colorScale, info.colorClamp, info.colorRegId);
    stage->setTevColorAB(info.colorInA, info.colorInB);
    stage->setTevColorCD(info.colorInC, info.colorInD);
    stage->setAlphaABCD(info.alphaInA, info.alphaInB, info.alphaInC, info.alphaInD);
    stage->setTevAlphaOp(info.alphaOp, info.alphaBias, info.alphaScale, info.alphaClamp, info.alphaRegId);
}
#pragma opt_lifetimes reset
#pragma use_lmw_stmw reset
extern "C" void fn_8000F258(void) {}

extern "C" void fn_8000F328(void) {}

extern void* lbl_8020455C[];
extern "C" void* fn_8000F32C(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8020455C;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_80299A8C;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern void* lbl_80299A8C[];
extern "C" void* fn_8000F388(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80299A8C;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void* JUTAssertion_getSDevice(void);
extern "C" void JUTAssertion_showAssert_f(void*, const char*, int, const char*, const char*, ...);
extern "C" void fn_80007AB8(const char*, int, const char*, ...);
extern "C" void* fn_8015AC80(void*, void*, int);
extern "C" char lbl_80203B9C[];
extern "C" char lbl_80203DE8[];
extern "C" char lbl_802FB810[3];
extern "C" char lbl_802FB814[5];
extern "C" void* fn_8000F3D0(void* a, void* b) {
    bool ok = false;
    if (lbl_802FEBA0 == nullptr || a == nullptr) {
        ok = true;
    }
    if (!ok) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), lbl_80203B9C, 0x63f, lbl_802FB810, lbl_80203DE8);
        fn_80007AB8(lbl_80203B9C, 0x63f, lbl_802FB814);
    }
    lbl_802FEBA0 = fn_8015AC80(a, b, 1);
    *((u8*)lbl_802FEBA0 + 0x6c) = 1;
    return lbl_802FEBA0;
}

extern "C" void* fn_8000F484(void)
{
	return lbl_802FEBA0;
}

extern "C" void fn_8000F48C(void* a, void* b) {
    bool ok = false;
    if (lbl_802FEBA4 == nullptr || a == nullptr) {
        ok = true;
    }
    if (!ok) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), lbl_80203B9C, 0x67d, lbl_802FB810, lbl_80203E08);
        fn_80007AB8(lbl_80203B9C, 0x67d, lbl_802FB814);
    }
    lbl_802FEBA4 = fn_8015AC80(a, b, 1);
}

extern "C" void* lbl_802FEBA4;
extern "C" void* mDoExt_getZeldaHeap(void)
{
	return lbl_802FEBA4;
}

extern "C" void fn_8000F53C(void* a, void* b) {
    bool ok = false;
    if (lbl_802FEBA8 == nullptr || a == nullptr) {
        ok = true;
    }
    if (!ok) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), lbl_80203B9C, 0x6ba, lbl_802FB810, lbl_80203E28);
        fn_80007AB8(lbl_80203B9C, 0x6ba, lbl_802FB814);
    }
    lbl_802FEBA8 = fn_8015AC80(a, b, 1);
}

extern "C" void* lbl_802FEBA8;
extern "C" void* fn_8000F5E4(void)
{
	return lbl_802FEBA8;
}

extern "C" void* fn_8000F5EC(void* a, void* b) {
    bool ok = false;
    if (lbl_802FEBAC == nullptr || a == nullptr) {
        ok = true;
    }
    if (!ok) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), lbl_80203B9C, 0x6fa, lbl_802FB810, lbl_80203E4C);
        fn_80007AB8(lbl_80203B9C, 0x6fa, lbl_802FB814);
    }
    lbl_802FEBAC = fn_8015AC80(a, b, 1);
    *((u8*)lbl_802FEBAC + 0x6c) = 1;
    return lbl_802FEBAC;
}

extern "C" void* lbl_802FEBAC;
extern "C" void* mDoExt_getArchiveHeap(void)
{
	return lbl_802FEBAC;
}

extern "C" void* fn_8000F6A8(u32 param_1, u32 param_2) {
    void* heap = lbl_802FEBA4 == nullptr ? JKRHeap_sCurrentHeap : lbl_802FEBA4;
    void* result;
    if (param_1 == 0 || param_1 == 0xffffffff) {
        result = fn_8015C788(0xffffffff, heap, 0);
    } else {
        u32 size = ((param_1 + 0xf) & ~0xf) + 0x80;
        if (param_2 > 0x10) {
            size = param_2 + size;
            size -= 0x10;
        }
        result = fn_8015C788(size, heap, 0);
    }
    if (result != nullptr) {
        fn_8015A644(result, 1);
    }
    return result;
}

extern "C" void* OSGetCurrentThread(void);
extern "C" void OSPanic(const char*, int, const char*, ...);
extern "C" void fn_8000FA44(void*);
static inline void* createSolidHeap(u32 size, void* heap, u32 align) {
    extern char lbl_80203B80[];
    extern char lbl_8029F0E0[];
    extern void* lbl_802FEBB0;
    char* base = lbl_80203B80;
    void* result;
    if (!heap) heap = JKRHeap_sCurrentHeap;
    if (!size || size == 0xFFFFFFFF) {
        result = fn_8015C788(-1, heap, 0);
    } else {
        size = ((size + 15) & ~15) + 0x80;
        if (align > 16) size += align - 16;
        result = fn_8015C788(size, heap, 0);
    }
    if (result) fn_8015A644(result, 1);
    if (!result) {
        result = 0;
    } else {
        if (OSGetCurrentThread() != lbl_8029F0E0) {
            JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), base + 0x1C, 0x82E, lbl_802FB810, base + 0x36C);
            OSPanic(base + 0x1C, 0x82E, lbl_802FB814);
        }
        if (lbl_802FEBB0) {
            JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), base + 0x1C, 0x82F, lbl_802FB810, base + 0x390);
            OSPanic(base + 0x1C, 0x82F, lbl_802FB814);
        }
        lbl_802FEBB0 = JKRHeap_sCurrentHeap;
        fn_8000FA44(result);
    }
    return result;
}


extern "C" void* fn_8000F74C(u32 size, void* heap, u32 align) {
    extern char lbl_80203B80[];
    extern char lbl_8029F0E0[];
    extern void* lbl_802FEBB0;
    char* base = lbl_80203B80;
    void* result;
    if (!heap) heap = JKRHeap_sCurrentHeap;
    if (!size || size == 0xFFFFFFFF) {
        result = fn_8015C788(-1, heap, 0);
    } else {
        size = ((size + 15) & ~15) + 0x80;
        if (align > 16) size += align - 16;
        result = fn_8015C788(size, heap, 0);
    }
    if (result) fn_8015A644(result, 1);
    if (!result) return 0;
    if (OSGetCurrentThread() != lbl_8029F0E0) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), base + 0x1C, 0x82E, lbl_802FB810, base + 0x36C);
        OSPanic(base + 0x1C, 0x82E, lbl_802FB814);
    }
    if (lbl_802FEBB0) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), base + 0x1C, 0x82F, lbl_802FB810, base + 0x390);
        OSPanic(base + 0x1C, 0x82F, lbl_802FB814);
    }
    lbl_802FEBB0 = JKRHeap_sCurrentHeap;
    fn_8000FA44(result);
    return result;
}

extern "C" void* fn_8000F894(u32 size, u32 align) {
    extern void* lbl_802FEBA0;
    return createSolidHeap(size, lbl_802FEBA0, align);
}

extern "C" u32 fn_8000F9E8(u32 param_1) {
    if (param_1 == 0) {
        return 0;
    }
    u32 uVar1 = fn_8015C960(param_1);
    if (uVar1 >= 0x80) {
        uVar1 -= 0x80;
    }
    return uVar1;
}

extern "C" void fn_80159BB4(void);
extern "C" void fn_8000FA24(void) {
    fn_80159BB4();
}

extern "C" char lbl_80203E28[];
extern "C" char lbl_80203E4C[];
extern "C" void* JKRHeap_sCurrentHeap;
extern "C" void* fn_8015C788(u32 size, void* heap, u32 flags);
extern "C" void fn_8015A644(void* ptr, s32 flag);
extern "C" char lbl_80203F2C[];
extern "C" void fn_80159BA4(void* p);
extern "C" void fn_8000FA44(void* p) {
    if (p == nullptr) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), lbl_80203B9C, 0x8b9, lbl_802FB810, lbl_80203F2C);
        fn_80007AB8(lbl_80203B9C, 0x8b9, lbl_802FB814);
    }
    fn_80159BA4(p);
}

extern "C" void fn_801BA428(s16, s16, s16, void*);
extern "C" void fn_801BA4F4(void*, void*, void*, f32);
extern "C" void fn_801C62AC(void*, void*);
extern "C" void fn_8000D47C(void*, void*, u16);
#pragma use_lmw_stmw off
#pragma fp_contract off
extern "C" void fn_8000FB70(char* self) {
    char* p = self;
    typedef void (*GetTransform)(char*, int, f32*);
    u16 joint = *(u16*)(lbl_802FF704 + 0x14);
    *(char**)(g_j3dSys + 0x30) = p;
    u16 index = joint;
    Mtx m;
    f32 single[8], a[8], b[8];
    Quaternion q, r, out;
    char* anim;
    if (*(int*)(p + 4) == 1) {
        anim = *(char**)(*(char**)(p + 8) + 4);
        (*(GetTransform**)anim)[4](anim, index, single);
        fn_801AF744(single);
    } else {
        anim = *(char**)(*(char**)(p + 8) + 4);
        (*(GetTransform**)anim)[4](anim, index, a);
        fn_801BA428(((s16*)a)[6], ((s16*)a)[7], ((s16*)a)[8], &q);
        out = q;
        for (s32 i = 1; i < *(int*)(p + 4); i++) {
            anim = *(char**)(*(char**)(p + 8) + 8*i + 4);
            if (anim) {
                (*(GetTransform**)anim)[4](anim, index, b);
                f32 t = (*(f32**)(p + 8))[2*i];
                f32 u = lbl_802FFB68 - t;
                fn_801BA428(((s16*)b)[6], ((s16*)b)[7], ((s16*)b)[8], &r);
                fn_801BA4F4(&q, &r, &out, t);
                a[5] = a[5] * u + b[5] * t;
                a[6] = a[6] * u + b[6] * t;
                a[7] = a[7] * u + b[7] * t;
                a[0] = a[0] * u + b[0] * t;
                a[1] = a[1] * u + b[1] * t;
                a[2] = a[2] * u + b[2] * t;
                q = out;
            }
        }
        fn_801C62AC(m, &out);
        fn_8000D47C(m, a, joint);
    }
}
#pragma fp_contract reset
#pragma use_lmw_stmw reset

extern "C" float lbl_802FFB68;
extern "C" float lbl_802FFB6C;
extern "C" char lbl_80203B80[];
extern "C" char lbl_8029F0E0[];
extern "C" void* lbl_802FEBB0;
extern "C" void fn_800101A0(volatile float* p) {
    if (p[1] <= lbl_802FFB6C) {
        return;
    }
    p[1] = p[1] - lbl_802FFB68;
    if (p[1] <= lbl_802FFB6C) {
        p[1] = lbl_802FFB6C;
        p[2] = lbl_802FFB6C;
        p[3] = lbl_802FFB6C;
        float t = p[4];
        p[5] = t;
        p[4] = p[1] * p[2];
        float u = p[5];
        if (u > lbl_802FFB6C) {
            p[3] = lbl_802FFB68 - (u - p[4]) / u;
        } else {
            p[3] = lbl_802FFB6C;
        }
    }
}

extern void* lbl_80204984[];
extern "C" void* fn_80010224(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80204984;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void* lbl_80204720[];
extern "C" void* lbl_8020474C[];
extern "C" void* lbl_80204948[];
extern "C" void* fn_8001026C(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80204720;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8020474C;
            if (ptr != nullptr) {
                *(void**)ptr = lbl_80204948;
            }
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern void* lbl_8020474C[];
extern "C" void* fn_800102D8(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8020474C;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_80204948;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

#pragma use_lmw_stmw off
extern "C" void* fn_80010334(void* self, void* p2, f32 f, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11, u32 a12, u32 a13, u32 a14) {
    void** vt = (void**)self;
    vt[0] = lbl_80204948;
    vt[0] = lbl_8020474C;
    vt[0] = lbl_80204720;
    vt[0] = lbl_802046F4;
    vt[3] = lbl_80204984;
    fn_801AA6C0(&vt[3], 0);
    *((u8*)self + 0x3c) = 0;
    fn_800104BC(self, p2, f, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14);
    return self;
}
#pragma use_lmw_stmw reset
extern "C" void* lbl_802046F4[];
extern void* lbl_802047F4[];
extern void* lbl_80204820[];
extern "C" void* lbl_80204984[];
extern "C" void* fn_80010428(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_802046F4;
        if ((char*)ptr + (unsigned)0xC != nullptr) {
            *(void**)((char*)ptr + 0xC) = lbl_80204984;
        }
        if (ptr != nullptr) {
            *(void**)ptr = lbl_80204720;
            if (ptr != nullptr) {
                *(void**)ptr = lbl_8020474C;
                if (ptr != nullptr) {
                    *(void**)ptr = lbl_80204948;
                }
            }
        }
        if (0 < param_2) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void* fn_80011CF4(u8*, u32, u32);
extern "C" void fn_80010A58(u8*, u8*, int, f32, f32, f32, f32);
extern "C" void* fn_8015AA14(u32);
extern "C" void* fn_801E0F6C(void*, void*, void*, u32, u32);
#pragma push
#pragma use_lmw_stmw off
extern "C" int fn_800104BC(void* p, void* data, f32 speed, u32 cb1, u32 cb2, u32 anm, u32 loop, u32 start, u32 end, u32 a13, u32 a14, u32 type, u32 flags) {
    u8*& model = *(u8**)((u8*)p + 4);
    u8*& transforms = *(u8**)((u8*)p + 0x20);
    Quaternion*& rotations = *(Quaternion**)((u8*)p + 0x24);
    u32 count;
    model = 0;
    transforms = 0;
    rotations = 0;
    if (!data) return 0;
    if (*(u32*)((u8*)data + 0x1c) == 1 && !type) {
        if (*(u16*)((u8*)data + 0x74) == 1) type = 0x20000;
        else type = 0x80000;
    }
    model = (u8*)fn_80011CF4((u8*)data, type, flags);
    if (!model) return 0;
    if (type != 0x80000) {
        u16 i;
        u8* md = *(u8**)(model + 4);
        for (i = 0; i < *(u16*)(md + 0x5c); i++) {
            void* mat = (*(void***)(md + 0x60))[i];
            (*(void (***)(void*))mat)[11](mat);
        }
    }
    fn_80010A58((u8*)p, (u8*)anm, loop, 0.0f, speed, (int)start, (int)end);
    *(f32*)((u8*)p + 0x2c) = -1.0f;
    count = *(u16*)((u8*)data + 0x2c);
    transforms = (u8*)fn_801E0F6C(fn_8015AA14(count * 32 + 16), 0, 0, 32, count);
    if (transforms) {
        u16 joints = *(u16*)((u8*)data + 0x2c);
        rotations = (Quaternion*)fn_8015AA14(joints * 16);
        if (rotations) {
            u8* md = *(u8**)(model + 4);
            u8* t = transforms;
            int n = *(u16*)(md + 0x2c);
            Quaternion* q = rotations;
            for (int i = 0; i < n; t += 32, q++, i++) {
                u8* joint = (*(u8***)(md + 0x28))[(u16)i];
                *(Vec*)t = *(Vec*)(joint + 0x18);
                *(u32*)(t + 12) = *(u32*)(joint + 0x24);
                *(s16*)(t + 16) = *(s16*)(joint + 0x28);
                *(Vec*)(t + 20) = *(Vec*)(joint + 0x2c);
                fn_801BA428(((s16*)t)[6], ((s16*)t)[7], ((s16*)t)[8], q);
            }
            *(u32*)((u8*)p + 0x34) = cb1;
            *(u32*)((u8*)p + 0x38) = cb2;
            return 1;
        }
    }
    if (transforms) transforms = 0;
    if (rotations) rotations = 0;
    if (model) model = 0;
    return 0;
}

#pragma push
#pragma opt_propagation off
#pragma opt_lifetimes off
#pragma scheduling on
#pragma use_lmw_stmw off
#pragma fp_contract off
extern "C" void fn_80010748(char* p) {
    typedef void (*GetTransform)(void*, int, f32*);
    if (!*(void**)(p + 4)) return;
    u16 joint = *(u16*)(lbl_802FF704 + 0x14);
    *(char**)(g_j3dSys + 0x30) = p;
    Mtx m;
    f32 single[8], a[8];
    Quaternion tmp, r;
    f32* data = *(f32**)(p + 0x20);
    f32* t = !data ? single : data + joint * 8;
    Quaternion* rotations = *(Quaternion**)(p + 0x24);
    Quaternion* q = !rotations ? &tmp : rotations + joint;
    void* anim = *(void**)(p + 8);
    if (!anim) {
        char* md = *(char**)(*(char**)(p + 4) + 4);
        char* src = (*(char***)(md + 0x28))[joint];
        *(Vec*)t = *(Vec*)(src + 0x18);
        *(u32*)(t + 3) = *(u32*)(src + 0x24);
        *(s16*)(t + 4) = *(s16*)(src + 0x28);
        *(Vec*)(t + 5) = *(Vec*)(src + 0x2c);
        void* cb = *(void**)(p + 0x34);
        if (cb) (*(GetTransform**)cb)[3](cb, joint, t);
        fn_801BA428(((s16*)t)[6], ((s16*)t)[7], ((s16*)t)[8], q);
        fn_801AF744(t);
    } else if (*(f32*)(p + 0x28) >= lbl_802FFB68 || !data || !rotations) {
        (*(GetTransform**)anim)[4](anim, joint, t);
        void* cb = *(void**)(p + 0x34);
        if (cb) (*(GetTransform**)cb)[3](cb, joint, t);
        fn_801BA428(((s16*)t)[6], ((s16*)t)[7], ((s16*)t)[8], q);
        fn_801AF744(t);
    } else {
        f32 prev = *(f32*)(p + 0x2c);
        f32 w = (*(f32*)(p + 0x28) - prev) / (lbl_802FFB68 - prev);
        f32 inv = lbl_802FFB68 - w;
        (*(GetTransform**)anim)[4](anim, joint, a);
        void* cb = *(void**)(p + 0x34);
        if (cb) (*(GetTransform**)cb)[3](cb, joint, a);
        fn_801BA428(((s16*)a)[6], ((s16*)a)[7], ((s16*)a)[8], &r);
        fn_801BA4F4(q, &r, q, w);
        fn_801C62AC(m, q);
        t[5] = t[5] * inv + a[5] * w;
        t[6] = t[6] * inv + a[6] * w;
        t[7] = t[7] * inv + a[7] * w;
        t[0] = t[0] * inv + a[0] * w;
        t[1] = t[1] * inv + a[1] * w;
        t[2] = t[2] * inv + a[2] * w;
        fn_8000D47C(m, t, joint);
    }
    void* end = *(void**)(p + 0x38);
    if (end) (*(void (***)(void*, int))end)[3](end, joint);
}
#pragma fp_contract reset
#pragma use_lmw_stmw reset
#pragma pop

#pragma pop

extern "C" void fn_80010C28(void* self, f32 value);
#pragma push
#pragma use_lmw_stmw off
extern "C" void fn_80010A58(u8* self, u8* anm, int loopMode, f32 morf, f32 speed, f32 start, f32 end) {
    *(u8**)(self + 8) = anm;
    *(s16*)(self + 0x12) = (s16)start;
    *(f32*)(self + 0x1c) = (s16)start;
    if (end < 0.0f) {
        if (*(u8**)(self + 8) == nullptr) {
            fn_801AA6C0(self + 0xc, 0);
        } else {
            fn_801AA6C0(self + 0xc, *(s16*)(*(u8**)(self + 8) + 6));
        }
    } else {
        fn_801AA6C0(self + 0xc, (s32)end);
    }

    if (anm != nullptr && loopMode < 0) {
        loopMode = *(u8*)(anm + 4);
    }
    *(u8*)(self + 0x10) = loopMode;
    *(f32*)(self + 0x18) = speed;
    if (speed >= 0.0f) {
        *(f32*)(self + 0x1c) = (s16)start;
    } else {
        *(f32*)(self + 0x1c) = (s16)(f32)*(s16*)(self + 0x14);
    }
    *(s16*)(self + 0x16) = (s16)*(f32*)(self + 0x1c);
    fn_80010C28(self, morf);
}
#pragma pop

extern "C" void fn_80010C28(void* self, f32 value) {
    u8* p = (u8*)self;
    if (*(f32*)(p + 0x2c) < lbl_802FFB6C || value <= lbl_802FFB6C) {
        *(f32*)(p + 0x28) = lbl_802FFB68;
    } else {
        *(f32*)(p + 0x28) = lbl_802FFB6C;
        *(f32*)(p + 0x30) = lbl_802FFB68 / value;
    }
    *(f32*)(p + 0x2c) = *(f32*)(p + 0x28);
}

extern "C" u8 lbl_80301D1C[];
extern "C" char lbl_80202614[];
extern "C" f32 lbl_802FFB68;
extern "C" f32 lbl_802FFB6C;
extern "C" void fn_80116840(void* p, f32 a, f32 b);
extern "C" u8 fn_80010C6C(void* self) {
    u8* p = (u8*)self;
    f32 one = lbl_802FFB68;
    if (*(f32*)(p + 0x28) < one) {
        *(f32*)(p + 0x2c) = *(f32*)(p + 0x28);
        fn_80116840(p + 0x28, one, *(f32*)(p + 0x30));
    }
    fn_801AA6F0(p + 0xc);
    u32 result = 1;
    if ((p[0x11] & 1) == 0 && lbl_802FFB6C != *(f32*)(p + 0x18)) {
        result = 0;
    }
    return (u8)result;
}

extern "C" void mDoExt_McaMorf_updateDL(void* self) {
    if (*(void**)((u8*)self + 4) != nullptr) {
        if (*(void**)((u8*)self + 8) != nullptr) {
            *(f32*)((u8*)*(void**)((u8*)self + 8) + 8) = *(f32*)((u8*)self + 0x1c);
        }
        void* b = *(void**)((u8*)*(void**)((u8*)self + 4) + 4);
        void* d = **(void***)((u8*)b + 0x28);
        *(void**)((u8*)d + 0x54) = self;
        NaviActor* model = *(NaviActor**)((u8*)self + 4);
        u32* m = (u32*)model;
        if (*(u32*)(m[1] + 0x1c) == 1 && *(u16*)(m[1] + 0x74) != 1) {
            model->vf2();
            model->vf3();
            fn_801A9E44(model);
            model->vf1();
        } else {
            fn_801A9A60(model);
            model->vf0();
            fn_801A9930(model);
        }
        model->vf5();
        *(f32*)((u8*)self + 0x2c) = *(f32*)((u8*)self + 0x28);
    }
}

extern "C" void fn_80010DF0(void* self) {
    if (*(void**)((u8*)self + 4) != nullptr) {
        if (*(void**)((u8*)self + 8) != nullptr) {
            *(f32*)((u8*)*(void**)((u8*)self + 8) + 8) = *(f32*)((u8*)self + 0x1c);
        }
        void* b = *(void**)((u8*)*(void**)((u8*)self + 4) + 4);
        void* d = **(void***)((u8*)b + 0x28);
        *(void**)((u8*)d + 0x54) = self;
        ((NaviActor*)*(void**)((u8*)self + 4))->vf2();
    }
}

extern void* lbl_8020469C[];
extern "C" void* fn_80010E54(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8020469C;
        if ((char*)ptr + (unsigned)0x18 != nullptr) {
            *(void**)((char*)ptr + 0x18) = lbl_80204984;
        }
        if (ptr != nullptr) {
            *(void**)ptr = lbl_80204720;
            if (ptr != nullptr) {
                *(void**)ptr = lbl_8020474C;
                if (ptr != nullptr) {
                    *(void**)ptr = lbl_80204948;
                }
            }
        }
        if (0 < param_2) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void fn_8001154C(void)
{
	fn_80159528(0, 0, 0, 0, 0, 1, 1);
}

extern "C" void fn_80011588(void)
{
	fn_80159528(0, 0, 0, 0, 1, 0, 1);
}

extern "C" char lbl_80203F60[];
extern "C" void fn_801DF0BC(void* p, s32 size);
extern "C" void fn_801969C8(void* p);
extern "C" void fn_80194830(void* p);
extern "C" void fn_800115C4(void* param_1) {
    void* iVar1;
    void* r31;

    fn_801DF0BC(lbl_80203F60, 0x80);
    iVar1 = *(void**)((u8*)*(void**)((u8*)param_1 + 0x10) + 4);
    r31 = *(void**)((u8*)((void**)*(void**)((u8*)iVar1 + 0x28))[*(u16*)((u8*)param_1 + 0x14)] + 0x58);
    lbl_802FF6E0 = nullptr;
    fn_801969C8(**(void***)((u8*)iVar1 + 0x80));
    for (; r31 != nullptr; r31 = *(void**)((u8*)r31 + 4)) {
        fn_80194830((u8*)*(void**)((u8*)*(void**)((u8*)param_1 + 0x10) + 0xc4) + *(u16*)((u8*)*(void**)((u8*)r31 + 8) + 8) * 0x3c);
    }
    lbl_802FF6E0 = nullptr;
    fn_80159528(0, 0, 0, 0, 1, 0, 1);
}

extern "C" void fn_80011688(void) {}

extern "C" void fn_8001168C(void* param_1) {
    fn_80192688(g_j3dSys);
    fn_801DE24C(0);
    fn_801DA364();
    fn_801D9F18(9, 3);
    fn_801D9F18(10, 2);
    fn_801DA39C(0, 9, 1, 4, 0);
    fn_801DA39C(0, 10, 0, 1, 6);
    fn_801DAC08(10, lbl_802FB81C, 3);
    if (*(u32*)((u8*)param_1 + 0xc) != 0) {
        fn_801DF0BC(lbl_802040A0, 0x80);
    } else {
        fn_801DF0BC(lbl_80204000, 0x80);
    }
    fn_801DF2A4(g_j3dSys, 0);
    fn_801DF2F4(lbl_80203B38, 0);
}

#pragma push
#pragma use_lmw_stmw off
extern "C" void GXBegin(GXPrimitive, GXVtxFmt, u16);
extern "C" void GXSetArray(s32 attr, void* base, s32 stride);
#pragma push
#pragma use_lmw_stmw off
extern "C" void fn_80011774(u8* self) {
    GXSetTevColor(GX_TEVREG2, *(GXColor*)(self + 8));
    u8* data = *(u8**)(self + 12);
    if (data) {
        GXSetTevColorS10(GX_TEVREG0, *(GXColorS10*)(data + 0x80));
        GXSetTevColor(GX_TEVREG1, *(GXColor*)(*(u8**)(self + 12) + 0x88));
    }
    struct Strip { u8 pad[8]; void* positions[2]; u8 tail[8]; };
    Strip* strip = *(Strip**)(self + 0x18);
    u16 count = *(u16*)(self + 0x14) * 2;
    for (int i = 0; i < *(u16*)(self + 0x10); strip++, i++) {
        
        GXSetArray(9, strip->positions[self[0x16]], 12);
        GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, count);
        for (u16 j = 0; j < count; j += 2) {
            ((volatile PPCWGPipe*)&GXWGFifo)->u16 = j;
            ((volatile PPCWGPipe*)&GXWGFifo)->u8 = 0;
            ((volatile PPCWGPipe*)&GXWGFifo)->u16 = j + 1;
            ((volatile PPCWGPipe*)&GXWGFifo)->u8 = 1;
        }

    }
    self[0x16] ^= 1;
}
#pragma pop

extern "C" void GXSetNumIndStages(s32);
extern "C" void GXClearVtxDesc(void);
extern "C" void GXSetArray(s32, void*, s32);
extern "C" void GXCallDisplayList(void*, s32);
extern "C" void GXLoadPosMtxImm(void*, s32);
extern "C" void GXLoadNrmMtxImm(void*, s32);
extern "C" char lbl_802FB824[3];
extern "C" char lbl_80204200[];
extern "C" char lbl_80204160[];
extern "C" void fn_80158E18(void*);
extern "C" void fn_80159138(s32, void*);
extern "C" void fn_8015949C(int, void*, u8);
extern "C" void fn_801595B0(int, GXColor);
extern "C" void fn_80159608(int, GXColorS10);
extern "C" void fn_80159668(void*, u32);
extern "C" void fn_80159750(void*, int);
extern "C" u8 lbl_802FB82C[3];
extern "C" void fn_80011890(void* param_1) {
    fn_80192688(g_j3dSys);
    GXSetNumIndStages(0);
    GXClearVtxDesc();
    fn_801D9F18(9, 3);
    fn_801D9F18(10, 2);
    fn_801D9F18(13, 3);
    fn_801DA39C(0, 9, 1, 4, 0);
    fn_801DA39C(0, 10, 0, 1, 6);
    fn_801DA39C(0, 13, 1, 4, 0);
    GXSetArray(10, lbl_802FB824, 3);
    if (*(u32*)((u8*)param_1 + 0x2c) != 0) {
        GXCallDisplayList(lbl_80204200, 0xa0);
    } else {
        GXCallDisplayList(lbl_80204160, 0x80);
    }
    GXLoadPosMtxImm(g_j3dSys, 0);
    GXLoadNrmMtxImm(lbl_80203B38, 0);
}

extern "C" void GXLoadTexObj(void*, int);
extern "C" u16 fn_801DD3C0(void*);
extern "C" u16 fn_801DD3B0(void*);
extern "C" void fn_801DD84C(int, int, u16, u16);
extern "C" void fn_8001199C(u8* self) {
    GXLoadTexObj(self + 8, 0);
    fn_801DD84C(0, 1, fn_801DD3B0(self + 8), fn_801DD3C0(self + 8));
    GXSetTevColor(GX_TEVREG2, *(GXColor*)(self + 0x28));
    u8* data = *(u8**)(self + 0x2C);
    if (data) {
        GXSetTevColorS10(GX_TEVREG0, *(GXColorS10*)(data + 0x80));
        GXSetTevColor(GX_TEVREG1, *(GXColor*)(*(u8**)(self + 0x2C) + 0x88));
    }
    Strip_8001199C* strip = *(Strip_8001199C**)(self + 0x38);
    u16 count = *(u16*)(self + 0x34) * 2;
    for (int i = 0; i < *(u16*)(self + 0x30); strip++, i++) {
        GXSetArray(9, strip->positions[self[0x36]], 12);
        GXSetArray(13, strip->texCoords[self[0x36]], 8);
        GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, count);
        for (u16 j = 0; j < count;) {
            ((volatile PPCWGPipe*)&GXWGFifo)->u16 = j;
            ((volatile PPCWGPipe*)&GXWGFifo)->u8 = 0;
            ((volatile PPCWGPipe*)&GXWGFifo)->u16 = j++;
            ((volatile PPCWGPipe*)&GXWGFifo)->u16 = j;
            ((volatile PPCWGPipe*)&GXWGFifo)->u8 = 1;
            ((volatile PPCWGPipe*)&GXWGFifo)->u16 = j++;
        }
    }
    fn_801DD84C(0, 0, 0, 0);
    self[0x36] ^= 1;
}

extern "C" void fn_80011B24(void* param_1)
{
	void* ptr1 = *(void**)((char*)param_1 + 0x10);
	(*(void(*)(void))(*(void**)((char*)(*(void**)ptr1) + 0xc)))();
	
	ptr1 = *(void**)((char*)param_1 + 0x10);
	do {
		(*(void(*)(void*))*(void**)((char*)(*(void**)ptr1) + 0x10))(ptr1);
		ptr1 = *(void**)((char*)ptr1 + 0x4);
	} while (ptr1 != NULL);
	
	*(int*)lbl_802FF6E0 = 0;
}

extern "C" void fn_80011B8C(u8* self) {
    char* base = lbl_80203B80;
    fn_801595B0(3, *(GXColor*)(self + 0x10));
    u8* data = *(u8**)(self + 0x14);
    if (data) {
        fn_80159608(1, *(GXColorS10*)(data + 0x80));
        fn_801595B0(2, *(GXColor*)(*(u8**)(self + 0x14) + 0x88));
        GXCallDisplayList(base + 0x7e0, 0x80);
    } else {
        GXCallDisplayList(base + 0x740, 0x80);
    }
    fn_80158E18(base + 0x87c);
    fn_80159138(0, base + 0x894);
    fn_8015949C(9, ((void**)(self + 0x1c))[self[0x28]], 12);
    fn_8015949C(10, lbl_802FB82C, 3);
    fn_80159668(g_j3dSys, 0);
    fn_80159750(lbl_80203B38, 0);
    u16 count = *(u16*)(self + 0x26) * 2;
    ((volatile PPCWGPipe*)&GXWGFifo)->u8 = GX_TRIANGLESTRIP | GX_VTXFMT0;
    ((volatile PPCWGPipe*)&GXWGFifo)->u16 = count;
    for (u16 j = 0; j < count; j += 2) {
        ((volatile PPCWGPipe*)&GXWGFifo)->u16 = j;
        ((volatile PPCWGPipe*)&GXWGFifo)->u8 = 0;
        ((volatile PPCWGPipe*)&GXWGFifo)->u16 = j + 1;
        ((volatile PPCWGPipe*)&GXWGFifo)->u8 = 1;
    }
    self[0x28] ^= 1;
    lbl_802FF6E0 = nullptr;
}

extern "C" void fn_80192F08(void*);
extern "C" void fn_801A940C(void*);
extern "C" int fn_801A9490(void*, void*, u32, int);
extern "C" int fn_801A98A0(void*, u32);
extern "C" u8 lbl_8029B254[];
extern "C" void* fn_80011CF4(u8* data, u32 type, u32 flags) {
    u8* obj = (u8*)::operator new(0xDC);
    if (obj) {
        *(void**)obj = lbl_8029B254;
    }
    if (obj) {
        fn_80192F08(obj + 0x88);
        fn_801A940C(obj);
    }
    if (obj) {
        if (*(u32*)(data + 0x1C) == 1 && type == 0) {
            if (*(u16*)(data + 0x74) == 1)
                type = 0x20000;
            else
                type = 0x80000;
        }
        if (fn_801A9490(obj, data, type, 1) == 0) {
            if (type == 0x80000) {
                if (flags & 2)
                    flags |= 0x20;
                if (fn_801A98A0(obj, flags))
                    return NULL;
            }
            return obj;
        }
    }
    return NULL;
}

extern void* lbl_80204470[];
extern "C" void* fn_80011DF8(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80204470;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_80299A8C;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern void* lbl_802044AC[];
extern "C" void* fn_80011E54(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_802044AC;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_80299A8C;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" BOOL fn_80011EB0(void);
extern "C" BOOL fn_80011EB0(void)
{
    return TRUE;
}

extern "C" int fn_80011EB8()
{
	return 0;
}

extern void* lbl_80204598[];
extern "C" void* fn_80011EC0(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80204598;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_80299A8C;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern void* lbl_802045D4[];
extern "C" void* fn_80011F1C(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_802045D4;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_80299A8C;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void fn_80011F78(void)
{
}

extern "C" void fn_80011F7C(void) {
}

extern "C" int fn_80011F80()
{
	return 0;
}

extern "C" int fn_80011F88()
{
	return 0;
}

extern "C" void fn_80011F90(void) {
}

extern "C" float fn_80011F94(void) {
    return lbl_802FFB6C;
}

extern float lbl_802FFB6C;
extern void* lbl_802047F4[];
extern "C" void* fn_80011F9C(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_802047F4;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_80204820;
            if (ptr != nullptr) {
                *(void**)ptr = lbl_80204720;
                if (ptr != nullptr) {
                    *(void**)ptr = lbl_8020474C;
                    if (ptr != nullptr) {
                        *(void**)ptr = lbl_80204948;
                    }
                }
            }
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void* fn_80012028(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80204820;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_80204720;
            if (ptr != nullptr) {
                *(void**)ptr = lbl_8020474C;
                if (ptr != nullptr) {
                    *(void**)ptr = lbl_80204948;
                }
            }
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void* fn_800120A4(void* p) {
    return *(void**)((char*)p + 4);
}

extern "C" void fn_800120AC(void* ptr, u32 value) {
    *(u32*)((char*)ptr + 4) = value;
}

extern "C" void* lbl_802048F0[];
extern "C" void* lbl_8020491C[];
extern "C" void* fn_800120B4(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_802048F0;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8020491C;
            if (ptr != nullptr) {
                *(void**)ptr = lbl_80204948;
            }
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void fn_80012120(void* self, void* a, void* b) {
    fn_801AF42C(a, b);
}

extern "C" void fn_80012148(void* self, void* a, void* b) {
    fn_801AF42C(a, b);
}

extern "C" void* lbl_80204820[];
extern "C" void fn_801AF42C(void*, void*);
extern "C" void fn_801AF744(void*);
extern "C" char* lbl_802FF704;
extern "C" void fn_80012170(void) {
    fn_801AF744(lbl_802FF704 + 0x18);
}

extern "C" void fn_80012198(void* param_1)
{
	char buffer[0x20];
	
	unsigned int result = (*(unsigned int (*)(void))*(void**)((char*)(*(void**)param_1) + 0x10))();
	
	if (result) {
		unsigned short val = *(unsigned short*)((char*)lbl_802FF704 + 0x14);
		void* ptr2 = (*(void* (*)(void*, void*))*(void**)((char*)(*(void**)param_1) + 0x10))(param_1, (void*)lbl_802FF704);
		(*(void (*)(void*, unsigned short, void*))*(void**)((char*)(*(void**)ptr2) + 0x10))(ptr2, val, buffer);
		fn_801AF744(buffer);
	} else {
		fn_801AF744((void*)((char*)lbl_802FF704 + 0x18));
	}
}

extern "C" void GXInitTexObj(void*, void*, u16, u16, int, int, int, u8);
extern char lbl_80204990[];
extern char lbl_802049A0[];
extern char lbl_802FB8D0[4];
extern char lbl_802FB8D4[4];
extern "C" void fn_801DD5E0(void*, void*, u8, u16);
extern "C" void fn_801DD204(void*, void*, u16, u16, int, int, int, u8, u32);
extern "C" void fn_801DD24C(void*, int, int, f32, f32, f32, u8, u8, int);
#pragma use_lmw_stmw off
extern "C" u8 fn_80012220(const u8* img, void* tex, u32 id, void* lut) {
    if (img[8]) {
        if (!lut) {
            JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), lbl_80204990, 46, lbl_802FB8D0, lbl_802049A0);
            OSPanic(lbl_80204990, 46, lbl_802FB8D4);
        }
        fn_801DD5E0(lut, (u8*)img + *(const u32*)(img + 12), img[9], *(u16*)(img + 10));
        fn_801DD204(tex, (u8*)img + *(const u32*)(img + 28), *(u16*)(img + 2), *(u16*)(img + 4),
                     (GXTexFmt)img[0], (GXTexWrapMode)img[6], (GXTexWrapMode)img[7], img[24] > 1, id);
    } else {
        GXInitTexObj(tex, (u8*)img + *(const u32*)(img + 28), *(u16*)(img + 2), *(u16*)(img + 4),
                     (GXTexFmt)img[0], (GXTexWrapMode)img[6], (GXTexWrapMode)img[7], img[24] > 1);
    }
    fn_801DD24C(tex, (GXTexFilter)img[20], (GXTexFilter)img[21], 0.125f * *(s8*)(img + 22),
                0.125f * *(s8*)(img + 23), 0.01f * *(s16*)(img + 26), img[18], img[17], (GXAnisotropy)img[19]);
    return img[8];
}

extern "C" u8 lbl_802B7CA0[];
extern "C" const f32 lbl_802FFB94;
extern "C" const f32 lbl_802FFB98;
extern "C" const f32 lbl_802FFB9C;
extern "C" const f32 lbl_802FFBA0;
extern "C" const f32 lbl_802FFBA4;
extern "C" const f32 lbl_802FFBA8;
extern "C" const f32 lbl_802FFBAC;
extern "C" const f32 lbl_802FFBB0;
#pragma fp_contract off
extern "C" void fn_8001244C(Vec* src, Vec* dst) {
    u8* game = lbl_802B7CA0;
    u8* view = *(u8**)(game + 0x16c0);
    if (!view) {
        dst->x = 0.0f;
        dst->y = 0.0f;
        dst->z = 0.0f;
        return;
    }
    PSMTXMultVec((MtxPtr)(view + 0x1a0), src, dst);
    f32* row = (f32*)(*(u8**)(game + 0x16c0) + 0x1d0);
    f32 w = row[3] + (src->z * row[2] + (src->x * row[0] + src->y * row[1]));
    f32 scale;
    if (dst->z >= 0.0f) {
        dst->z = 0.0f;
    }
    if (w <= 0.0f) {
        if (0.0f == w) {
            dst->z *= 500000.0f;
        } else {
            dst->z *= 0.5f / w;
        }
        scale = 500000.0f;
    } else {
        scale = 0.5f / w;
        dst->z *= scale;
    }
    f32* vp = *(f32**)(lbl_802B7CA0 + 0x16bc);
    f32 left, top, width, height;
    if (0.0f != vp[0]) {
        width = 608.0f;
        left = 0.5f * (2.0f * vp[0] + vp[2]) - 304.0f;
    } else {
        left = vp[0];
        width = vp[2];
    }
    if (0.0f != vp[1]) {
        height = 448.0f;
        top = 0.5f * (2.0f * vp[1] + vp[3]) - 224.0f;
    } else {
        top = vp[1];
        height = vp[3];
    }
    dst->x = left + width * (0.5f + dst->x * scale);
    dst->y = top + height * (0.5f + dst->y * -scale);
}
#pragma fp_contract reset

#pragma use_lmw_stmw reset

