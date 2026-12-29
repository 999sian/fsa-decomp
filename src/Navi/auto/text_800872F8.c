#include "types.h"
// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x800872f8-0x80089858 (57 functions). split_file divides it into the game's real files.

struct MenuStage_80088BA0 {
    char name[0x2c];
};

struct MenuCategory_80088BA0 {
    char name[0x24];
    MenuStage_80088BA0* stages;
};

struct MenuInfo_80088BA0 {
    u8 num;
    MenuCategory_80088BA0* categories;
};

struct NaviObj_8008971C;
typedef void (NaviObj_8008971C::*NaviFunc_8008971C)(void);
struct NaviObj_8008971C {
    u8 pad[0xf5c];
    NaviFunc_8008971C m_func;
};
extern void* lbl_80283F48[];
struct NaviObj_800883E4;
typedef BOOL (NaviObj_800883E4::*NaviFunc_800883E4)(int);
struct NaviObj_800883E4 {
    u8 pad[0x1cc];
    void* m_1cc;
    void* m_1d0;
    s8 m_state;
    NaviFunc_800883E4 m_func;
    s16 m_1e4;
    s16 m_1e6;
    s16 m_1e8;
    s16 m_1ea;
    f32 m_1ec;
    f32 m_1f0;
};
struct NaviXyz {
    f32 x, y, z;
    void set(f32 newX, f32 newY, f32 newZ) {
        x = newX;
        y = newY;
        z = newZ;
    }
};
struct NaviSxyz {
    s16 x, y, z;
    void set(s16 newX, s16 newY, s16 newZ) {
        x = newX;
        y = newY;
        z = newZ;
    }
};
extern NaviXyz lbl_802BB0FC[];
extern "C" s32 fn_80017FEC(s16 procName, u32 parameters, NaviXyz* pos, NaviSxyz* angle, NaviXyz* scale, s8 subtype, void* createFunc);
extern "C" void fn_80063F94(void);
struct NaviObj_800878A0;
typedef BOOL (NaviObj_800878A0::*NaviFunc_800878A0)(int);
struct NaviObj_800878A0 {
    u8 pad[0x404];
    u16 m_404;
    NaviFunc_800878A0 m_func;
    s16 m_414;
    s16 m_416;
    s16 m_418;
    s16 m_41a;
    f32 m_41c;
    s8 m_state;
    u8* m_424;
    u8 m_428;
};
extern NaviFunc_800878A0 lbl_80283CBC;
extern u8 lbl_802BB924[];
extern "C" u8 lbl_802FF1B0;
extern "C" u8 lbl_802FF20E;
extern "C" s32 lbl_802FED88;
extern "C" s32 lbl_802FEC58;
extern "C" s32 fn_80019930(void);
extern "C" void fn_80025824(void* p);
extern "C" void fn_80020078(s32 a);
extern "C" void fn_80040664(void);
extern "C" void fn_800C55B8(u8* p, u8 v);
extern "C" void fn_800C4B04(u8* p);
extern "C" int fn_80012AE8(void* a);
extern "C" int fn_801E1070(void*);
extern "C" int fn_801E10A0(void*, void*);
extern u8 lbl_80283DE0[];
extern "C" void fn_8015AB1C(void* ptr);
extern void* lbl_802883C4[];
extern void* lbl_8027EC78[];
extern "C" int fn_800636A0(void*, void*, int);
extern "C" int fn_80058A88(int x);
extern "C" int fn_80058A28(int x);
extern "C" void fn_80057C38(int x);
extern "C" void fn_8001A454(void* self, int a, int b, int c);
extern u8 lbl_802B7CA0[];
extern u8 lbl_80284340[];
extern u8 lbl_8028407C[];
extern "C" s32 fn_80021240(void* a, void* b, void* c);
extern "C" void fn_8011AC24(void* a, void* b);
extern "C" void JKRHeap_free(void* a, s32 b);
extern void* lbl_802FF2B0;
extern void* lbl_802FF268;
extern void* lbl_802FCCF0;
extern "C" void fn_8005E990(void* a, int b, int c);
extern "C" void fn_80060794(void* a, void* b, void* c, void* d);
struct VObj_80088E18 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual s32 v5();
    virtual s32 v6();
};
extern u8 lbl_80283CAC[];
extern "C" int mDoRst_resetProc(void);
extern "C" void fn_800636F4(void* a, void* b, int c);
extern "C" void fn_8001F37C(void);
extern "C" void fn_800C57A8(u8*);
extern "C" void fn_80058B64(int x);
extern "C" void fn_8004D270(void* p);
extern "C" void fn_800C576C(void);
extern "C" void fn_8001C984(void);
extern "C" void fn_8001AA98(void (*f)(void), int b);
struct VObj_Fader_800880D4 {
    virtual void v0();
    virtual void v1(s32);
};
extern "C" s32 fn_800137B8(void*, s32, s32);
extern "C" void* JUTAssertion_getSDevice(void);
extern "C" void JUTAssertion_showAssert_f(void*, void*, ...);
extern "C" void OSPanic(const char*, int, const char*, ...);
extern "C" void* __nw__FUl(u32);
extern "C" void* fn_8005E74C(void*, void*, s32, s32, s32);
struct VObj_80088954 {
    virtual void v0(s32);
};
struct VObj_80088CF8 {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual void m6();
    virtual void m7();
};
extern "C" void fn_8011A194(void* obj, float x, float y, float z);
extern "C" float lbl_803009F8;
extern "C" int fn_8006347C(void*, void*, int, const char*, int, int);
extern const char lbl_80283C88[];
extern "C" int fn_800872F8(void* param_1) {
    int ret = fn_8006347C(param_1, lbl_802B7CA0 + 0x2200, 0x40, lbl_80283C88, 0, 0);
    if (ret == 0) {
        return 5;
    }
    return 2;
}

extern "C" int fn_80087348(void* param_1) {
    int ret = fn_800636A0(param_1, lbl_802B7CA0 + 0x2200, 0x40);
    if (ret < 0) {
        return 5;
    }
    return ret > 0 ? 0 : 2;
}

extern "C" int fn_8008739C(void) {
    fn_80058A28(0xb);
    return 2;
}

extern "C" int fn_800873C4(void) {
    int x = fn_80058A88(0xb);
    int neg_x = -x;
    int tmp = (neg_x | x) >> 31;
    return 4 & tmp;
}

extern "C" int fn_80058A88(int x);
extern "C" int fn_80058A28(int x);
extern "C" void fn_80057C38(int x);
extern "C" void fn_8001A454(void* self, int a, int b, int c);
extern void* lbl_80283D2C[];
extern "C" void* fn_800873FC(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80283D2C;
        if ((s32)ptr + (unsigned)0x4 != 0) {
            ((void**)(ptr))[1] = lbl_802883C4;
            if ((s32)ptr + 0x4 != 0) {
                ((void**)(ptr))[1] = lbl_8027EC78;
            }
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern NaviFunc_800878A0 lbl_80283CC8, lbl_80283CD4;
extern "C" s16 fn_80015CA4(s16*);
extern "C" int fn_80020658();
extern "C" void fn_80020808();
extern "C" void fn_8002096C();
extern "C" void dButtonIcon_create(void*);
extern "C" void fn_800C5444(void*, int);
extern "C" u32 fn_80025DE4();
extern "C" void fn_8002F358(int, int);
extern "C" BOOL fn_80087470(NaviObj_800878A0* self) {
    extern u8 g_naviPads[];
    if (self->m_state == 0) {
        self->m_414 = 60;
        self->m_416 = 0;
        self->m_state++;
    } else if (self->m_state != -1) {
        if (lbl_802FF1B0 == 2) {
            if (!fn_80015CA4(&self->m_414)) {
                NaviFunc_800878A0 func = lbl_80283CC8;
                if (self->m_func != func) {
                    if (self->m_func) {
                        self->m_state = -1;
                        (self->*self->m_func)(0);
                    }
                    self->m_func = func;
                    self->m_state = 0;
                    self->m_414 = 0;
                    self->m_416 = 0;
                    self->m_418 = 0;
                    self->m_41a = 0;
                    self->m_41c = 0.0f;
                    (self->*self->m_func)(0);
                }
            }
        } else {
            if (self->m_state == 1 && fn_80020658()) {
                fn_80020808();
                fn_8002096C();
                if (!self->m_424) {
                    void** icon = (void**)__nw__FUl(0x3c);
                    if (icon) {
                        icon[0] = lbl_80283D2C;
                        icon[1] = lbl_8027EC78;
                        icon[1] = lbl_802883C4;
                    }
                    self->m_424 = (u8*)icon;
                    dButtonIcon_create(self->m_424);
                    fn_800C5444(self->m_424, 2);
                }
                self->m_428 = 1;
                self->m_state++;
            }
            if (self->m_state == 2) {
                if (fn_80025DE4() || ((u8*)lbl_802BB0FC)[0xec]) {
                    self->m_428 = 2;
                    self->m_state++;
                }
            } else if (!fn_80025DE4() && !((u8*)lbl_802BB0FC)[0xec]) {
                self->m_428 = 1;
                self->m_state = 2;
            } else {
                for (int i = 0; i < 4; i++) {
                    if (g_naviPads[i * 0x50 + 0x30] & 1) {
                        fn_8002F358(0xad, 0);
                        self->m_428 = 1;
                        NaviFunc_800878A0 func = lbl_80283CD4;
                        if (self->m_func != func) {
                            if (self->m_func) {
                                self->m_state = -1;
                                (self->*self->m_func)(0);
                            }
                            self->m_func = func;
                            self->m_state = 0;
                            self->m_414 = 0;
                            self->m_416 = 0;
                            self->m_418 = 0;
                            self->m_41a = 0;
                            self->m_41c = 0.0f;
                            (self->*self->m_func)(0);
                        }
                        break;
                    }
                }
            }
        }
    }
    return TRUE;
}

extern "C" void* fn_80087788(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_802883C4;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8027EC78;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" int fn_800877E4(void* param_1) {
    register s8 byte = *(s8*)((u8*)param_1 + 0x420);
    if (!byte) {
        fn_80057C38(0x1e);
        (*(u8*)((u8*)param_1 + 0x420))++;
    } else if (byte != -1) {
        fn_8001A454(param_1, 4, 0, 5);
    }
    return 1;
}

extern "C" s32 fn_80087850(void* param_1) {
    fn_8004D270(param_1);
    if (*(void**)((u8*)param_1 + 0x424) != 0) {
        fn_800C576C();
    }
    fn_8001AA98(fn_8001C984, 0);
    return 1;
}

extern "C" BOOL fn_800878A0(NaviObj_800878A0* self) {
    if (fn_80012AE8(self) != 0) {
        return TRUE;
    }
    if (fn_80019930() == 0 && lbl_802FF1B0 == 0) {
        lbl_802FF1B0 = 1;
    }
    fn_80025824(lbl_802BB924);
    if (self->m_404 != 0) {
        self->m_404--;
        if (self->m_404 == 0) {
            lbl_802FED88 = 1;
        }
    }
    if (lbl_802FF1B0 == 1) {
        if (lbl_802FF20E == 0) {
            fn_80020078(lbl_802FEC58);
        } else if (lbl_802FF20E & 2) {
            fn_80020078(lbl_802FEC58);
        }
    }
    fn_80040664();
    self->m_428 = 0;
    if (fn_801E1070(&self->m_func) == 0) {
        NaviFunc_800878A0 func = lbl_80283CBC;
        if (self->m_func != func) {
            if (self->m_func) {
                self->m_state = -1;
                (self->*self->m_func)(0);
            }
            self->m_func = func;
            self->m_state = 0;
            self->m_414 = 0;
            self->m_416 = 0;
            self->m_418 = 0;
            self->m_41a = 0;
            self->m_41c = 0.0f;
            (self->*self->m_func)(0);
        }
    }
    (self->*self->m_func)(0);
    if (self->m_424 != 0) {
        fn_800C55B8(self->m_424, self->m_428);
        fn_800C4B04(self->m_424);
    }
    return TRUE;
}

extern "C" BOOL fn_80087A60(void);
extern "C" BOOL fn_80087A60(void)
{
    return TRUE;
}

extern "C" s32 fn_80087A68(void* param_1) {
    if (mDoRst_resetProc() != 0) {
        fn_800636F4(lbl_80283CAC, lbl_802B7CA0 + 0x2200, 0x40);
        fn_8001F37C();
        lbl_802B7CA0[0x1418] = 0;
        if (*(void**)((u8*)param_1 + 0x424) != 0) {
            fn_800C57A8(*(u8**)((u8*)param_1 + 0x424));
            if (*(void**)((u8*)param_1 + 0x424) != 0) {
                ((VObj_80088954*)*(void**)((u8*)param_1 + 0x424))->v0(1);
            }
            *(void**)((u8*)param_1 + 0x424) = 0;
        }
        fn_80058B64(0xb);
        return 1;
    }
    return 0;
}

extern u8 lbl_80283C9C[];
extern u8* JFWDisplay_sManager;
extern u16* lbl_802FB7C8;
extern s32 lbl_802FED8C, lbl_802FED90;
extern u8 lbl_802FF20D;
extern f32 lbl_803009D8, lbl_803009DC, lbl_803009E0;
extern "C" void fn_80020F9C(void*);
extern "C" void fn_800213C8(void*);
extern "C" void fn_800196C4(int,int,int,int);
extern "C" void fn_8003C418();
extern "C" void fn_8005CC04(void*,f32,f32,f32,f32,f32,f32);
extern "C" void fn_8005CC20(void*,f32,f32,f32,f32);
extern "C" void fn_8003CEF0();
extern "C" void fn_8001F300();
extern "C" s32 fn_80087B18(NaviObj_800878A0* p) {
    s32 phase = fn_80021240((u8*)p + 0x1c4, lbl_80283C9C, lbl_80283CAC);
    if (phase == 4) {
        lbl_802FF1B0 = 0;
        fn_80020F9C(lbl_802B7CA0 + 0x3400);
        lbl_802FED8C = 0;
        lbl_802FED90 = 0;
        p->m_404 = 60;
        fn_800213C8(lbl_802BB0FC);
        lbl_802FF20D = 3;
        fn_800196C4(0, 31, 0, 0);
        fn_8003C418();
        fn_80063F94();
        lbl_802B7CA0[0x1418] = 1;
        u8* view = lbl_802B7CA0 + 0x1398;
        f32 w, h;
        h = lbl_802FB7C8[3];
        w = lbl_802FB7C8[2];
        fn_8005CC04(view, 0, 0, w, h, 0, 1);
        fn_8005CC20(view, 0, 0, w, h);
        lbl_802B7CA0[0x13c0] = 0;
        lbl_802B7CA0[0x13c1] = 2;
        u8* display = JFWDisplay_sManager;
        *(u32*)(display + 0x20) = (*(volatile u32*)0x800000f8 >> 2) / 60;
        *(u16*)(display + 0x1c) = 0;
        fn_8003CEF0();
        fn_8001F300();
        fn_80017FEC(7, 0, NULL, NULL, NULL, -1, NULL);
        fn_80017FEC(8, 0, NULL, NULL, NULL, -1, NULL);
        NaviXyz pos;
        NaviSxyz angle;
        pos.set(lbl_803009D8, lbl_803009DC, lbl_803009E0);
        angle.set(0, 0, 0);
        fn_80017FEC(0x12, 0, &pos, &angle, NULL, -1, NULL);
        fn_80017FEC(0x1a, 0, NULL, NULL, NULL, -1, NULL);
        p->m_424 = NULL;
    }
    return phase;
}

extern char lbl_80283D38[ ];
extern char lbl_802FCCC8[4], lbl_802FCCCC[4], lbl_802FCCD4[8];
extern s32 lbl_802FF1B8, lbl_802FF138, lbl_802FF13C;
extern u32 lbl_802FC710;
extern void* g_dPa_control;
extern "C" s32 cLib_calcTimer_s32(s32*);
extern "C" int fn_80063AF8(void*, int);
extern "C" s32 fn_800638A4(char*, s32, void*, s32);
extern "C" void fn_8004D130(void*, void*);
extern "C" s64 OSGetTime();
extern "C" void fn_801C20AC(s64, s32*);
#pragma opt_propagation off
extern "C" BOOL fn_80087D6C(NaviObj_800883E4* self) {
    char* base = lbl_80283D38;
    if (!self->m_state) {
        self->m_state++;
    } else if (self->m_state != -1) {
        s32 timer = cLib_calcTimer_s32((s32*)&self->m_1d0);
        if ((int)(u8)self->m_state == 1) {
            u8* data = lbl_802B7CA0 + 0x2200;
            int result;
            if (fn_80063AF8(data, 0x40)) {
                result = 0;
            } else if ((int)*(u8*)(lbl_802FF1B8 + 0xc) == 0) {
                result = 0;
            } else {
                s32 id = fn_800638A4(lbl_802FCCD4, 3, data, 0x40);
                if (!id) {
                    JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), base + 0x24, 203, lbl_802FCCC8, base + 0x98);
                    OSPanic(base + 0x24, 203, lbl_802FCCCC);
                }
                lbl_802FF138 = id;
                id = fn_800638A4(lbl_802FCCD4, 4, data, 0x40);
                if (!id) {
                    JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), base + 0x24, 207, lbl_802FCCC8, base + 0x98);
                    OSPanic(base + 0x24, 207, lbl_802FCCCC);
                }
                lbl_802FF13C = id;
                void* resource = *(void**)(lbl_802FF1B8 + 0x1c);
                if (g_dPa_control) fn_8004D130(g_dPa_control, resource);
                if ((void*)lbl_802FF1B8) {
                    ((void (*)(s32, int))(*(void***)(lbl_802FF1B8 + 0x10))[2])(lbl_802FF1B8, 1);
                }
                lbl_802B7CA0[0x141a] = 0;
                lbl_802B7CA0[0x141b] = 0;
                lbl_802B7CA0[0x141c] = 0;
                lbl_802B7CA0[0x141d] = 0;
                ((u8*)lbl_802BB0FC)[0x1e8] = 0x47;
                ((u8*)lbl_802BB0FC)[0x1e9] = 0x47;
                ((u8*)lbl_802BB0FC)[0x234] = 0x47;
                ((u8*)lbl_802BB0FC)[0x235] = 0x47;
                ((u8*)lbl_802BB0FC)[0x280] = 0x47;
                ((u8*)lbl_802BB0FC)[0x281] = 0x47;
                ((u8*)lbl_802BB0FC)[0x2cc] = 0x47;
                ((u8*)lbl_802BB0FC)[0x2cd] = 0x47;
                *(s32*)((u8*)lbl_802BB0FC + 0x428) = 15;
                *(s32*)((u8*)lbl_802BB0FC + 0x420) = 0;
                *(s32*)((u8*)lbl_802BB0FC + 0x424) = 0;
                *(s32*)((u8*)lbl_802BB0FC + 0x74) = -1;
                s32 date[10];
                fn_801C20AC(OSGetTime(), date);
                lbl_802FC710 = date[8];
                u32 seed = lbl_802FC710;
                seed *= 1664525;
                seed += 1013904223;
                lbl_802FC710 = seed;
                u32 index = ((seed & 0x7fff) * 3) >> 15;
                s32* table = (s32*)(base + 0x8c);
                *(s32*)(lbl_802B7CA0 + 0x343c) = table[index];
                result = 4;
            }
            if (result == 4) self->m_state++;
        } else if (!timer) {
            NaviFunc_800883E4 func = *(NaviFunc_800883E4*)(base + 0xb4);
            if (fn_801E10A0(&self->m_func, &func) != 0) {
                if (fn_801E1070(&self->m_func) != 0) {
                    self->m_state = -1;
                    (self->*self->m_func)(0);
                }
                self->m_func = func;
                self->m_state = 0;
                self->m_1e4 = 0;
                self->m_1e6 = 0;
                self->m_1e8 = 0;
                self->m_1ea = 0;
                self->m_1ec = 0.0f;
                self->m_1f0 = 0.0f;
                (self->*self->m_func)(0);
            }
        }
    }
    return TRUE;
}
#pragma opt_propagation reset
extern "C" int fn_80088080(void* param_1) {
    register s8 byte = *(s8*)((u8*)param_1 + 0x1d4);
    if (!byte) {
        *(u8*)((u8*)param_1 + 0x1d4) = byte + 1;
    } else if (byte != -1) {
        fn_8001A454(param_1, 3, 0, 5);
    }
    return 1;
}

extern u8 lbl_801FA260[];
extern char lbl_80283D38[];
extern char lbl_802FCCC8[4], lbl_802FCCCC[4], lbl_802FCCD4[8], lbl_802FCCDC[8], lbl_802FCCE4[8];
extern "C" void* fn_8005E74C(void*, void*, s32, s32, s32);
extern "C" void JFWDisplay_waitBlanking(u8*, s32);
extern "C" void fn_80012A60(s32);
extern s32 g_mDoRst_reset;
extern s32 lbl_802FEBC4;
extern s32 lbl_802FEBCC;
extern u8 lbl_802FF2E9;
extern void* lbl_802FF2D4;
extern s32 lbl_802FF2D8;
extern s32 lbl_802FF0B4;
extern s32 lbl_802FF1B8;
#pragma push
#pragma opt_propagation off
extern "C" s32 fn_800880D4(NaviObj_800883E4* self) {
    char* strBase = lbl_80283D38;
    void* new_var[2];
    new_var[1] = lbl_801FA260;
    new_var[0] = __nw__FUl(0x178);
    if (new_var[0] != NULL) {
        new_var[0] = fn_8005E74C(new_var[0], new_var[1], 0, 0, 0xff);
    }
    self->m_1cc = new_var[0];
    if (self->m_1cc == NULL) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), strBase + 0x24, 0x8e, lbl_802FCCC8, strBase + 0x34);
        OSPanic(strBase + 0x24, 0x8e, lbl_802FCCCC);
    }
    u8* mgr = JFWDisplay_sManager;
    *(u32*)(mgr + 0x20) = (*(u32*)0x800000F8 / 4) / 60;
    *(u16*)(mgr + 0x1c) = 0;
    JFWDisplay_waitBlanking(JFWDisplay_sManager, 0);
    VObj_Fader_800880D4* fader = *(VObj_Fader_800880D4**)(JFWDisplay_sManager + 4);
    if (fader != NULL) {
        fader->v1(0x1e);
    }
    *(s32*)&self->m_1d0 = 0x96;
    g_mDoRst_reset = 0;
    lbl_802FEBC4 = 0;
    lbl_802FEBCC = 0;
    lbl_802FF2E9 = 0;
    lbl_802FF2D4 = (void*)fn_80012A60;
    lbl_802FF2D8 = 0;
    NaviFunc_800883E4* state = &self->m_func;
    NaviFunc_800883E4 func = *(NaviFunc_800883E4*)(strBase + 0x18);
    if (fn_801E10A0(state, &func) != 0) {
        if (fn_801E1070(state) != 0) {
            self->m_state = -1;
            (self->**state)(0);
        }
        *state = func;
        self->m_state = 0;
        self->m_1e4 = 0;
        self->m_1e6 = 0;
        self->m_1e8 = 0;
        self->m_1ea = 0;
        self->m_1ec = 0.0f;
        self->m_1f0 = 0.0f;
        (self->**state)(0);
    }
    u8* resCtrl = lbl_802B7CA0 + 0x2200;
    if (fn_8006347C(lbl_802FCCD4, resCtrl, 0x40, strBase + 0x48, 0, 0) != 1) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), strBase + 0x24, 0xa7, lbl_802FCCC8, lbl_802FCCDC);
        OSPanic(strBase + 0x24, 0xa7, lbl_802FCCCC);
    }
    if (fn_8006347C(lbl_802FCCE4, resCtrl, 0x40, strBase + 0x48, 0, 0) != 1) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), strBase + 0x24, 0xab, lbl_802FCCC8, lbl_802FCCDC);
        OSPanic(strBase + 0x24, 0xab, lbl_802FCCCC);
    }
    lbl_802FF1B8 = fn_800137B8(strBase + 0x5c, 0, lbl_802FF0B4);
    return 4;
}
#pragma pop
extern "C" s32 fn_80088384(u8* param_1) {
    if (mDoRst_resetProc() != 0) {
        VObj_80088954* p = *(VObj_80088954**)(param_1 + 0x1cc);
        if (p != 0) {
            p->v0(1);
        }
        return 1;
    }
    return 0;
}

extern "C" BOOL fn_800883E4(NaviObj_800883E4* self) {
    if (fn_80012AE8(self) != 0) {
        return TRUE;
    }
    NaviFunc_800883E4* state = &self->m_func;
    if (fn_801E1070(state) == 0) {
        NaviFunc_800883E4 func = *(NaviFunc_800883E4*)lbl_80283DE0;
        if (fn_801E10A0(state, &func) != 0) {
            if (fn_801E1070(state) != 0) {
                self->m_state = -1;
                (self->**state)(0);
            }
            *state = func;
            self->m_state = 0;
            self->m_1e4 = 0;
            self->m_1e6 = 0;
            self->m_1e8 = 0;
            self->m_1ea = 0;
            self->m_1ec = 0.0f;
            self->m_1f0 = 0.0f;
            (self->**state)(0);
        }
    }
    (self->**state)(0);
    return TRUE;
}

extern "C" s32 fn_80088504(u8* param_1) {
    fn_8005E990(*(void**)(param_1 + 0x1cc), 0x50, 0xd0);
    u8* base = lbl_802B7CA0 + 0x1424;
    fn_80060794(base, base + 0x204, base + 0x208, *(void**)(param_1 + 0x1cc));
    fn_8001AA98(fn_8001C984, 0);
    return 1;
}

extern "C" BOOL fn_8008856C(void);
extern "C" BOOL fn_8008856C(void)
{
    return TRUE;
}

extern "C" s32 fn_800885B4(void* param_1);
extern "C" void fn_80088574(void* param_1) {
    fn_800885B4(param_1);
}

struct DvdCmdBase_80088690 {
    u8 pad0[0xc];
    u8 status;
    u8 pad1[3];
};

struct DvdCmd_80088690 : DvdCmdBase_80088690 {
    virtual ~DvdCmd_80088690();
    u8 pad2[8];
    void* data;
};

struct GXColor_80088690 {
    u8 r, g, b, a;
};

extern "C" s32 fn_80088690(void* param_1);
extern "C" s32 fn_80088594(void* param_1) {
    return fn_80088690(param_1);
}

extern u8 lbl_80283E58[];
extern "C" s32 lbl_802FCCF8;
extern "C" s32 lbl_802FCCFC;
extern "C" s32 fn_800137B8(void*, s32, s32);
extern "C" void* JUTAssertion_getSDevice(void);
extern "C" void JUTAssertion_showAssert_f(void*, void*, ...);
extern "C" void fn_80007AB8(void*, s32, void*, ...);
extern "C" void OSPanic(const char*, int, const char*, ...);
extern "C" void* fn_8015AA14(u32);
extern "C" void* __nw__FUl(u32);
extern "C" void* fn_80119904(void*, void*, int);
extern s8* lbl_802FF1C8;
extern char lbl_80283FC4[];
extern u8* JFWDisplay_sManager;
extern GXColor_80088690 lbl_802FBA70;
extern GXColor_80088690 lbl_802FB7A4;
extern "C" s32 fn_800885B4(void* param_1) {
    u8* self = (u8*)param_1;
    u8* base = lbl_80283E58;
    *(u32*)(self + 0x1cc) = fn_800137B8(&lbl_80283E58[0], 0, 0);
    if (*(u32*)(self + 0x1cc) == 0) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), base + 0x1c, 0x5a, &lbl_802FCCF8, base + 0x2c);
        fn_80007AB8(base + 0x1c, 0x5a, &lbl_802FCCFC);
    }
    *(u32*)(self + 0x1d0) = fn_800137B8(base + 0x3c, 0, 0);
    if (*(u32*)(self + 0x1d0) == 0) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), base + 0x1c, 0x5e, &lbl_802FCCF8, base + 0x60);
        fn_80007AB8(base + 0x1c, 0x5e, &lbl_802FCCFC);
    }
    return 2;
}

extern "C" s32 fn_80088690(void* param_1) {
    u8* self = (u8*)param_1;
    char* strBase = (char*)lbl_80283E58;
    DvdCmd_80088690* cmd = *(DvdCmd_80088690**)(self + 0x1cc);

    if ((s32)cmd->status == 0 || (s32)(*(DvdCmd_80088690**)(self + 0x1d0))->status == 0) {
        return 0;
    }

    *(void**)(self + 0x1d4) = cmd->data;
    if (*(void**)(self + 0x1d4) == NULL) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), strBase + 0x1c, 0x83, &lbl_802FCCF8, strBase + 0x74);
        OSPanic(strBase + 0x1c, 0x83, (const char*)&lbl_802FCCFC);
    }

    delete *(DvdCmd_80088690**)(self + 0x1cc);

    MenuInfo_80088BA0* info = *(MenuInfo_80088BA0**)(self + 0x1d4);
    info->categories = (MenuCategory_80088BA0*)((u32)info->categories + (u32)info);
    for (int i = 0; i < info->num; i++) {
        info->categories[i].stages = (MenuStage_80088BA0*)((u32)info + (u32)info->categories[i].stages);
    }

    if (lbl_802FF1C8 == NULL) {
        lbl_802FF1C8 = (s8*)fn_8015AA14(info->num);
        if (lbl_802FF1C8 == NULL) {
            JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), strBase + 0x1c, 0x91, &lbl_802FCCF8, strBase + 0x80);
            OSPanic(strBase + 0x1c, 0x91, (const char*)&lbl_802FCCFC);
        }
        for (int i = 0; i < info->num; i++) {
            lbl_802FF1C8[i] = 0;
        }
    }

    *(void**)(self + 0x1d8) = (*(DvdCmd_80088690**)(self + 0x1d0))->data;
    delete *(DvdCmd_80088690**)(self + 0x1d0);

    if (*(void**)(self + 0x1d8) != NULL) {
        void* font = __nw__FUl(0x70);
        if (font != NULL) {
            fn_80119904(font, *(void**)(self + 0x1d8), 0);
            *(void**)font = lbl_80283FC4;
        }
        *(void**)(self + 0x1dc) = font;
        if (*(void**)(self + 0x1dc) != NULL) {
            fn_8011AC24(lbl_802FF2B0, *(void**)(self + 0x1dc));
        }
    }

    u8* mgr = JFWDisplay_sManager;
    *(u32*)(mgr + 0x20) = (*(u32*)0x800000F8 / 4) / 60;
    *(u16*)(mgr + 0x1c) = 0;
    lbl_802FB7A4 = lbl_802FBA70;
    return 4;
}

extern "C" void* fn_800888E0(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80283F48;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void fn_80088928(u8* param_1) {
    fn_80021240(param_1 + 0x1c4, &lbl_802FCCF0, param_1);
}

extern "C" s32 fn_80088954(u8* param_1) {
    fn_8011AC24(lbl_802FF2B0, lbl_802FF268);
    VObj_80088954* p = *(VObj_80088954**)(param_1 + 0x1dc);
    if (p != 0) {
        p->v0(1);
    }
    JKRHeap_free(*(void**)(param_1 + 0x1d4), 0);
    JKRHeap_free(*(void**)(param_1 + 0x1d8), 0);
    return 1;
}

extern u8 g_naviPads[];
extern int lbl_802FF1C4;
extern s8* lbl_802FF1C8;
extern char lbl_802FCD04[8];
extern char lbl_802FCD0C[8];
extern "C" int strcmp(const char*, const char*);
extern "C" int fn_800889C4(u8* self) {
    MenuInfo_80088BA0* menu = *(MenuInfo_80088BA0**)(self + 0x1d4);
    volatile u8* pad = g_naviPads;
    int buttons = pad[0x34];
    if ((buttons >> 4) & 1) {
        if (--lbl_802FF1C4 < 0) lbl_802FF1C4 = menu->num - 1;
    } else if ((buttons >> 5) & 1) {
        if (++lbl_802FF1C4 >= menu->num) lbl_802FF1C4 = 0;
    }
    if (pad[0x34] & 1) {
        if (++lbl_802FF1C8[lbl_802FF1C4] >= (u8)menu->categories[lbl_802FF1C4].name[0x21])
            lbl_802FF1C8[lbl_802FF1C4] = 0;
    } else if ((g_naviPads[0x35] >> 7) & 1) {
        if (--lbl_802FF1C8[lbl_802FF1C4] < 0)
            lbl_802FF1C8[lbl_802FF1C4] = (u8)menu->categories[lbl_802FF1C4].name[0x21] - 1;
    }
    if ((g_naviPads[0x33] >> 4) & 1) {
        MenuStage_80088BA0* stage = &menu->categories[lbl_802FF1C4].stages[lbl_802FF1C8[lbl_802FF1C4]];
        if (!strcmp(stage->name + 0x21, lbl_802FCD04)) {
            fn_8001A454(self, 3, 0, 5);
        } else if (!strcmp(stage->name + 0x21, lbl_802FCD0C)) {
            fn_8001A454(self, 5, 0, 5);
        } else {
            fn_8001A454(self, 4, 0, 5);
        }
    }
    return 1;
}

extern "C" BOOL fn_80088CF0(void);
extern "C" BOOL fn_80088CF0(void)
{
    return TRUE;
}

extern "C" void fn_80088CF8(VObj_80088CF8* obj) {
    obj->m1();
}

extern "C" void fn_80088D24(VObj_80088CF8* obj) {
    obj->m7();
}

extern "C" void fn_80119978(void*, int);
extern char lbl_80283FC4[];
extern "C" void* fn_80088D50(void* param_1, s16 param_2) {
    if (param_1 != nullptr) {
        *(void**)param_1 = (void*)lbl_80283FC4;
        fn_80119978(param_1, 0);
        if (param_2 > 0) {
            fn_8015AB1C(param_1);
        }
    }
    return param_1;
}

extern "C" void fn_80088DB0(void* obj, float x, float y) {
    fn_8011A194(obj, x, y, 12.0f);
}

extern "C" void* fn_80088DD4(u8* p) {
    return *(void**)(p + 0x48);
}

extern "C" u16 fn_80088DDC(u8* p) {
    return *(u16*)(*(u8**)(p + 0x4c) + 0x8);
}

extern "C" u16 fn_80088DE8(u8* p) {
    return *(u16*)(*(u8**)(p + 0x4c) + 0x10);
}

extern "C" u16 fn_80088DF4(u8* p) {
    return *(u16*)(*(u8**)(p + 0x4c) + 0xe);
}

extern "C" u16 fn_80088E00(void* obj) {
    return *(u16*)(*(char**)((char*)obj + 0x4c) + 0xa);
}

extern "C" u16 fn_80088E0C(void* param_1) {
    return *(u16*)(*(u8**)((u8*)param_1 + 0x4c) + 0xc);
}

extern "C" s32 fn_80088E18(VObj_80088E18* obj) {
    s32 a = obj->v6();
    s32 b = obj->v5();
    return b + a;
}

extern "C" void fn_80088ED4(void);
extern "C" void fn_80088E74(void) {
    fn_80088ED4();
}

extern "C" int fn_80088F58(void);
extern "C" void fn_80088E94(void) {
    fn_80088F58();
}

extern "C" void fn_80088F9C(void);
extern "C" void fn_80088EB4(void) {
    fn_80088F9C();
}

extern "C" int fn_80063AF8(void* p, int n);
extern "C" int fn_80088F58(void) {
    int x = fn_80063AF8(lbl_802B7CA0 + 0x2200, 0x40);
    int neg_x = -x;
    int t = (neg_x | x) >> 31;
    return ~t & 2;
}

extern "C" void fn_80069BEC(void);
extern "C" void fn_80089420(void) {
    fn_80069BEC();
}

extern "C" void fn_80089440(void) {
    NaviSxyz angle;
    fn_80017FEC(7, 0, 0, 0, 0, -1, 0);
    fn_80017FEC(9, 0, 0, 0, 0, -1, 0);
    fn_80017FEC(0x13, 0, 0, 0, 0, -1, 0);
    fn_80017FEC(0x14, 0, 0, 0, 0, -1, 0);
    lbl_802BB0FC[0].set(117.5f, 350.0f, 275.0f);
    angle.set(0, -0x2337, 0);
    fn_80017FEC(0xe, 0, &lbl_802BB0FC[0], &angle, 0, -1, 0);
    lbl_802BB0FC[1].set(111.328f, -350.0f, 275.0f);
    angle.set(0, 0x2cb, 0);
    fn_80017FEC(0xd, 0, &lbl_802BB0FC[1], &angle, 0, -1, 0);
    lbl_802BB0FC[3].set(150.0f, -815.0f, 170.0f);
    angle.set(0, -0xfa0, 0);
    fn_80017FEC(0xb, 0, &lbl_802BB0FC[3], &angle, 0, -1, 0);
    lbl_802BB0FC[2].set(-155.0f, 0.0f, 170.0f);
    angle.set(0, 0xc71, 0);
    fn_80017FEC(0xc, 0, &lbl_802BB0FC[2], &angle, 0, -1, 0);
    fn_80063F94();
}

extern "C" void fn_8008962C(void) {}

extern "C" void fn_80089630(void) {}

extern "C" void fn_80089634(u8* param_1, s32 param_2) {
    void** entry = (void**)(lbl_80284340 + param_2 * 12);
    *(s32*)(param_1 + 0xf68) = param_2;
    *(void**)(param_1 + 0xf5c) = entry[0];
    *(void**)(param_1 + 0xf60) = entry[1];
    *(void**)(param_1 + 0xf64) = entry[2];
    *(s32*)(param_1 + 0xf6c) = 0;
    *(s32*)(param_1 + 0xf70) = 0;
    *(s32*)(param_1 + 0xf74) = 0;
    *(s32*)(param_1 + 0xf78) = 0;
    *(s32*)(param_1 + 0xf88) = 1;
}

extern "C" void fn_80089680(u8* param_1) {
    fn_80021240(param_1 + 0x1c4, lbl_8028407C, param_1);
}

extern u8 lbl_80284340[];
extern u8 lbl_8028407C[];
extern "C" void fn_80058BC4(void);
extern "C" void fn_80159BB4(void* a);
extern "C" BOOL fn_800896B0(void) {
    if (mDoRst_resetProc() != 0) {
        fn_80159BB4(*(void**)(lbl_802B7CA0 + 0x1420));
        *(void**)(lbl_802B7CA0 + 0x1420) = 0;
        fn_8001F37C();
        lbl_802B7CA0[0x1418] = 0;
        fn_80058BC4();
        return TRUE;
    }
    return FALSE;
}

extern "C" int fn_80012AE8(void* a);
extern "C" void fn_8002E55C(void* a);
extern "C" void fn_80027CB8(void* a);
extern "C" void fn_800F0FA0(void* a);
extern "C" void fn_80027D6C(void* a);
extern "C" void fn_80056B74(void* a);
extern "C" void fn_801E10DC(void* p, void* q);
extern "C" void fn_80027D4C(void* a);
extern "C" void fn_800570CC(void* a);
extern "C" void fn_80020078(s32 a);
extern "C" void fn_80040664(void);
extern "C" void fn_8006EEB8(void);
extern "C" s32 lbl_802FED88;
extern "C" s32 lbl_802FEC58;
extern u8 lbl_80284190[];
extern "C" BOOL fn_8008971C(u8* param_1) {
    if (fn_80012AE8(param_1) != 0) {
        return TRUE;
    }
    if (*(s32*)(param_1 + 0xf8c) != 0) {
        *(s32*)(param_1 + 0xf8c) -= 1;
        if (*(s32*)(param_1 + 0xf8c) == 0) {
            lbl_802FED88 = 1;
        }
    }
    u8* a = param_1 + 0x1cc;
    fn_8002E55C(a);
    fn_80027CB8(a);
    fn_800F0FA0(param_1 + 0xe3c);
    fn_80027D6C(a);
    fn_80056B74(param_1);
    NaviObj_8008971C* self = (NaviObj_8008971C*)param_1;
    if (*(s32*)(param_1 + 0xf88) != 0) {
        (self->*(*(NaviFunc_8008971C*)(lbl_80284190 + *(s32*)(param_1 + 0xf68) * 12)))();
        *(s32*)(param_1 + 0xf88) = 0;
    }
    (self->*self->m_func)();
    fn_80027D4C(a);
    fn_800570CC(param_1);
    fn_80020078(lbl_802FEC58);
    fn_80040664();
    fn_8006EEB8();
    return TRUE;
}

extern "C" s32 fn_8008981C(void* param_1) {
    fn_8004D270(param_1);
    fn_8001AA98(fn_8001C984, 0);
    return 1;
}

extern "C" BOOL fn_80089850(void);
extern "C" BOOL fn_80089850(void)
{
    return TRUE;
}

