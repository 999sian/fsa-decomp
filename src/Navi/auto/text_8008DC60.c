#include "types.h"
extern "C" void* fn_800A1748(void*, void*);
extern "C" s32 fn_800A1310(void* self, s16 frame, u8 frameNum, u8 curve, s32 fade, f32 start, f32 end);
extern void* lbl_80283D2C[];
extern void* lbl_802883C4[];
extern void* lbl_802869E8[];
extern "C" void dButtonIcon_create(u8* p);
extern "C" void NaviBackMode_create(u8* self);
extern void* lbl_80286AB0[];
extern "C" void fn_800A3040(u8*);
extern void* lbl_8028EAA0[];
extern void* lbl_80286D24[];
#include "Navi/d_anm_player.h"
extern "C" void fn_8017A4F8(void*);
#include "math.h"
#include "Navi/d_particle.h"
#include "JSystem/JUtility/TColor.h"
#include "JSystem/J2D/J2DPicture.h"
#include "Navi/JSystem/J2DPicture.h"
extern void* lbl_80286BA8[];
extern void* lbl_80287ADC[];
extern void* lbl_8028EAA0[];
extern void* lbl_80286A80[];
extern void* lbl_80287344[];
extern "C" void __ct__Q28JUtility6TColorFv(s32* param_1);
extern "C" void dFileError_createScreen(void*);
extern "C" void fn_800A5200(u8* p);
extern f32 lbl_80300AB0;
extern f32 lbl_80300AB4;
extern f32 lbl_80300AB8;
extern f32 lbl_80300ABC;
extern f32 lbl_80300AC0;
extern f32 lbl_80300AC4;
extern f32 lbl_80300AC8;
extern f32 lbl_80300ACC;
extern f32 lbl_80300AD0;
extern f32 lbl_80300AD4;
extern f32 lbl_80300AD8;
extern f32 lbl_80300ADC;
extern f32 lbl_80300AE0;
extern f32 lbl_80300AE4;
extern f32 lbl_80300AE8;
extern f32 lbl_80300AEC;
extern f32 lbl_80300AFC;
extern "C" f32 fn_80116064(f32 x);
extern "C" s32 fn_80096F0C(void* p);
extern "C" u8 fn_800C6E38(void* p);
extern "C" u8 fn_800C6FD4(void* p);
extern "C" void fn_800CBB28(void* p);
extern "C" void fn_800EF4D0(void* p, s32 v);
extern "C" void fn_80097180(void* p);
extern "C" s32 fn_8009D0D8(s16* param_1);
struct NaviObjTbl_80097EB0 { u8 pad[0x64c]; u8* objs[1]; };
extern f32 lbl_80300B40;
struct Pane_800A1488 {
    virtual void v0();
    virtual void v1();
    virtual void move(f32, f32);
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void setAlpha(u8);
};

struct VObj_8009F478 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(f32, f32);
    virtual void v5();
    virtual void v6(f32, f32);
};
extern "C" void fn_800F4C70(void* p);
extern void* lbl_80286A98[];
extern void* lbl_8028E870[];
extern "C" void fn_8010B64C(void* p);
extern "C" void fn_800A5338(void* p);

struct NaviColor4 {
    u8 r, g, b, a;
    NaviColor4() {}
    NaviColor4(u8 red, u8 green, u8 blue, u8 alpha) {
        r = red;
        g = green;
        b = blue;
        a = alpha;
    }
};

struct cXyz {
    f32 x, y, z;
    cXyz() {}
    cXyz(f32 ax, f32 ay, f32 az) {
        x = ax;
        y = ay;
        z = az;
    }
    cXyz(const cXyz& o) {
        x = o.x;
        y = o.y;
        z = o.z;
    }
    ~cXyz() {}
};

extern u8 lbl_802FEE42;
// A text box pane.
struct VObj_8009C2BC {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(int); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
    virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64();
    virtual void v65(); virtual void changeTexture(void* image, s32 no); virtual void v67(); virtual void v68(); virtual void v69();
    virtual void v70(); virtual void v71(); virtual void v72();
    virtual void setColor(NaviColor4 color);
};

// A point of the map.
struct NaviMapPoint {
    s16 x, y;
    NaviMapPoint() {}
    NaviMapPoint(s16 ax, s16 ay) {
        x = ax;
        y = ay;
    }
    NaviMapPoint(const NaviMapPoint& o) {
        x = o.x;
        y = o.y;
    }
};

typedef NaviMapPoint NaviPos;
extern "C" NaviPos fn_800A1B2C(NaviPos pos);

extern f32 lbl_802C53CC[];
extern "C" cXyz fn_8008D5BC(NaviMapPoint point);
extern "C" void fn_801C68C8(f32* a, f32* b, f32* out);
extern void* lbl_80289A14[];
extern "C" char lbl_802C545C[];
extern "C" char lbl_802BB0FC[];
extern "C" char lbl_802864E4[];
extern "C" void fn_801E10DC(void* p, void* q);
extern f32 lbl_80300B20;
extern "C" f32 fn_800A1774(void*, s32, s32, u8);
extern f64 lbl_80300B00;
extern f64 lbl_80300B58;
extern f64 lbl_80300B60;
extern f32 lbl_80300B38;
extern f64 lbl_80300B68;
extern f32 lbl_80300B70;
extern f32 lbl_80300B74;
extern f32 lbl_80300AFC;
extern f32 lbl_802FEAB0[];
extern f32 lbl_802F0BC0[];
extern f32 lbl_80300AF0;

#pragma fp_contract off
static inline f32 navi_sqrtf_800A1774(f32 x)
{
    f32 r;
    if (x > lbl_80300AF0) {
        f64 guess = __frsqrte((f64)x);
        guess = lbl_80300B58 * guess * (lbl_80300B60 - guess * guess * x);
        guess = lbl_80300B58 * guess * (lbl_80300B60 - guess * guess * x);
        guess = lbl_80300B58 * guess * (lbl_80300B60 - guess * guess * x);
        r = (f32)(x * guess);
    } else if (x < lbl_80300B68) {
        r = lbl_802FEAB0[0];
    } else if (fpclassify(x) == 1) {
        r = lbl_802FEAB0[0];
    } else {
        r = x;
    }
    return r;
}
#pragma fp_contract reset
extern "C" void fn_800D1EE8(void* p);
struct DtorVObj_800A0008 { virtual void Destroy(int); };
extern "C" void fn_800D3274(u8* p);
extern "C" u8 fn_800BC784(void* p);
extern "C" void fn_800C55B8(void* p, u8 v);
extern "C" void fn_800C1278(void* p);
extern "C" void fn_800C3EE8();
extern "C" void fn_800E29CC(void* p);
class NaviState_8008DC60;
extern void (NaviState_8008DC60::*lbl_8028635C[])();
extern "C" void fn_800CAB58(void* p);
extern "C" void fn_800C6CA4(void* p);
extern "C" char g_mDoMemCd_control[];
extern "C" void* fn_80016320(void* p);
extern "C" void fn_800CA7C4(void* p);
extern "C" void fn_80177C20(void* p, f32 v);
extern "C" u8 g_naviStampDeleteTossed;
extern "C" char lbl_80285B94[];
extern "C" u8 fn_800FFBBC(void* p);
struct VObj_80098354 {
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
    virtual void v13();
    virtual void v14(f32, f32);
    virtual void v15(f32, f32);
    virtual void v16(f32, f32, f32, f32);
    virtual void v17(f32, f32);
};

extern void* lbl_80283F48[];
extern void* lbl_802886F8[];

extern void* lbl_80283F48[];
extern void* lbl_80289A14[];
extern void* lbl_80289110[];
extern void* lbl_80286964[];

extern void* lbl_80283F48[];

struct NaviState_8009E6F0 {
    void f();
};
typedef void (NaviState_8009E6F0::*NaviStateFunc_8009E6F0)();
extern NaviStateFunc_8009E6F0 lbl_802865A4[];
extern NaviStateFunc_8009E6F0 lbl_802862F0[];
extern NaviStateFunc_8009E6F0 lbl_802863BC[];
extern u32 g_naviRuleFlags;
extern s32 lbl_802FEDE4;
extern char lbl_802B7CA0[];
extern f32 lbl_80300AF0;
extern "C" void* fn_8015FDA8(void*, void*);
extern "C" char lbl_802BB0FC[];
extern "C" u8 fn_8010B734(void*);
extern "C" void fn_8010BAA0(void*);
extern "C" u8 fn_8010B8D4(void*);
extern "C" void fn_800C55B8(void*, u8);
extern "C" u8 fn_800BC8A4(void*);
extern "C" u8 fn_800F39B4(void*);
extern "C" u8 fn_800A79FC(void*);
extern "C" void fn_800F3D84(void*);
extern "C" void fn_800FFBCC(void*);
extern "C" u8 fn_800FFBC4(void*);
extern "C" void fn_80109960(void*);
extern "C" void NaviMenuStart_create(void*);
extern "C" void NaviMenuStart_reset(void*);
extern "C" void fn_800C5548(void*);
extern "C" void* fn_8015A90C(u32);
extern void* lbl_802869B4[];
extern void* lbl_8028C578[];
extern void* lbl_8027EC78[];
extern void* lbl_80286A58[];
extern void* lbl_8028B750[];
extern void* lbl_80286948[];
struct Pair_800936E0 {
    s32 a, b;
};
extern void* lbl_802893EC[];
extern "C" void fn_800D0910(void*);
extern "C" void fn_801E0DB8(void* arr, void* ctor, void* dtor, u32 size, u32 n); // __construct_array
struct Obj_8009287C {
    u8 pad[0x7e8];
    u8 state;
};
typedef void (Obj_8009287C::*StateFn_8009287C)();
extern StateFn_8009287C lbl_80285C30[];
struct VObj_80098918 {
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
};

struct VObj_800A1A64 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
extern "C" void fn_80179CB4(void*, void*, f32, f32);
extern "C" void fn_80092228(void);
extern "C" void fn_80092444(void);
extern "C" void fn_800911F0(void);
extern "C" void fn_8006F0F4(void);
extern void* lbl_80286B1C[];
extern void* lbl_8028F164[];
extern "C" void fn_8011093C(void*);
// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x8008dc60-0x800a1dc0 (285 functions). split_file divides it into the game's real files.

extern void* lbl_80286A30[];
extern "C" void fn_8015AB1C(void* ptr);
extern void* lbl_80286908[];
extern void* lbl_8027EC78[];
extern void* lbl_80286B38[];
extern void* lbl_80288854[];
extern void* lbl_8028B3B8[];
extern void* lbl_80288B1C[];
extern void* lbl_80288EDC[];
extern void* lbl_80288520[];
extern void* lbl_8028699C[];
extern void* lbl_80288988[];
extern void* lbl_802995E0[];
extern void* lbl_80299580[];
extern void* lbl_8029970C[];
extern void* lbl_80286A4C[];
extern void* lbl_80286A30[];
extern void* lbl_80285CCC[];
extern void fn_801E10DC();
extern void fn_800CAB58();
extern "C" void fn_8008DC60(u8* p) {
    s32 zero = 0;
    s16 neg = -1;
    *(void**)p = lbl_80286BA8;
    p[0x4] = neg;
    *(s32*)(p + 0x8) = zero;
    *(f32*)(p + 0xc) = lbl_80300AB0;
    *(f32*)(p + 0x10) = lbl_80300AB0;
    *(s16*)(p + 0x14) = zero;
    *(s16*)(p + 0x16) = zero;
    *(s16*)(p + 0x1a) = neg;
    p[0x1c] = zero;
    p[0x1e] = zero;
    p[0x1d] = zero;
    *(s16*)(p + 0x20) = 8;
    *(s16*)(p + 0x22) = 0xc;
    *(s16*)(p + 0x24) = 0xb4;
    p[0x26] = 0x1e;
    p[0x27] = 0x1e;
    p[0x28] = 0x1e;
    *(s16*)(p + 0x2a) = 0x258;
    p[0x2c] = 0xf;
    *(f32*)(p + 0x30) = lbl_80300AB4;
    *(f32*)(p + 0x34) = lbl_80300AB8;
    p[0x38] = 8;
    p[0x39] = 0xf;
    *(f32*)(p + 0x3c) = lbl_80300ABC;
    *(f32*)(p + 0x40) = lbl_80300AC0;
    *(f32*)(p + 0x44) = lbl_80300AC4;
    *(f32*)(p + 0x48) = lbl_80300AC8;
    p[0x4c] = 0xa;
    *(f32*)(p + 0x50) = lbl_80300ACC;
    *(f32*)(p + 0x54) = lbl_80300AD0;
    p[0x58] = 5;
    p[0x59] = 5;
    p[0x5a] = 0x14;
    p[0x5b] = 0xf;
    p[0x5c] = 0xa;
    *(f32*)(p + 0x60) = lbl_80300AD4;
    p[0x64] = 0xa;
    *(f32*)(p + 0x68) = lbl_80300AD4;
    *(f32*)(p + 0x6c) = lbl_80300AD8;
    *(f32*)(p + 0x70) = lbl_80300ADC;
    p[0x74] = 0x80;
    *(f32*)(p + 0x78) = lbl_80300AE0;
    *(f32*)(p + 0x7c) = lbl_80300AE4;
    *(f32*)(p + 0x80) = lbl_80300AE8;
    p[0x84] = zero;
    p[0x85] = zero;
    p[0x86] = zero;
    p[0x87] = zero;
    p[0x88] = zero;
    p[0x89] = zero;
    p[0x8a] = zero;
    *(f32*)(p + 0x8c) = lbl_80300AEC;
}

extern "C" void* fn_8008DDD4(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80286908;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8027EC78;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern void* lbl_80286928[];
extern void* lbl_8027EC78[];
extern "C" void* fn_8008DE30(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80286928;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8027EC78;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern void* lbl_8028B8A8[];
extern "C" void* fn_8008E134(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8028B8A8;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8027EC78;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void fn_8008F374(void) {}

extern "C" int fn_8008F378()
{
	return 0;
}

extern "C" void fn_80090D44(void) {}

extern "C" void fn_80090D48(void) {}

extern char lbl_802C545C[];
extern f32 lbl_80300AF8;
extern "C" s32 fn_800A15D8(void*, s32, s32, f32, f32, u8, f32, f32, u8, s32);
extern void* lbl_80286B04[];
extern void* lbl_802880BC[];
#pragma use_lmw_stmw off
extern "C" void fn_80090D4C(u8* p) {
    s32 i;
    *(s16*)(p + 0x7fa) = 0;
    for (i = 0; i < 4; i++) {
        fn_800A15D8(p, i, *(s16*)(p + 0x7fa), lbl_80300AF0, lbl_80300AF0, *(u8*)(lbl_802C545C + 0x4c), lbl_80300AF8, lbl_80300AF0, 0, 2);
        p[i + 0x875] = 0xff;
        p[i + 0x491] = 0;
        p[i + 0x499] = 0;
        *(s32*)(p + i * 4 + 0x348) = 0;
        *(s32*)(p + i * 4 + 0x358) = 0;
    }
    p[0x874] = 0;
    *(s32*)(p + 0x860) = 0;
    *(s32*)(p + 0x864) = 0;
}

extern "C" void fn_80090DF8(u8* p) {
    for (int i = 0; i < *(s32*)(lbl_802BB0FC + 0x3fc); i++) {
        NaviPos pos;
        pos.x = *(s16*)(lbl_802BB0FC + i * 8 + 0x34c);
        pos.y = *(s16*)(lbl_802BB0FC + i * 8 + 0x34e);
        pos.x += 8;
        pos.y += 8;
        pos.x += 0xe00;
        pos.y += 0x2c00;
        s32 converted = fn_8009D0D8(&pos.x);
        pos.x -= 0xe00;
        pos.y -= 0x2c00;
        if (converted != 0) {
            J2DPicture* pane = *(J2DPicture**)(p + i * 4 + 0x680);
            if (((u8*)pane)[0xb2] != 0x78) {
                pane->setAlpha(0x78);
            }
        } else {
            J2DPicture* pane = *(J2DPicture**)(p + i * 4 + 0x680);
            if (((u8*)pane)[0xb2] != 0xff) {
                pane->setAlpha(0xff);
            }
        }
        pos = fn_800A1B2C(pos);
        J2DPicture* pane = *(J2DPicture**)(p + i * 4 + 0x680);
        s32 w = (s32)(pane->getWidth() / 2.0f);
        s32 h = (s32)(pane->getHeight() / 2.0f);
        pos.x -= w;
        pos.y -= h;
        pane->move(pos.x, pos.y);
        p[0x729 + i] = 0xff;
    }
}

inline void fn_800A1B2C(s16*, s16*);
extern "C" NaviMapPoint fn_800A1B2C(NaviMapPoint);
extern "C" void fn_80090FF4(u8* p) {
    for (int i = 0; i < 4; i++) {
        NaviPos pos;
        pos.x = *(s16*)(lbl_802BB0FC + i * 4 + 0x3cc);
        pos.y = *(s16*)(lbl_802BB0FC + i * 4 + 0x3ce);
        pos.x += 16;
        pos.y += 16;
        pos.x += 0xe00;
        pos.y += 0x2c00;
        s32 converted = fn_8009D0D8(&pos.x);
        pos.x -= 0xe00;
        pos.y -= 0x2c00;
        if (converted != 0) {
            J2DPicture* pane = *(J2DPicture**)(p + i * 4 + 0x574);
            if (((u8*)pane)[0xb2] != 0x78) {
                pane->setAlpha(0x78);
            }
        } else {
            J2DPicture* pane = *(J2DPicture**)(p + i * 4 + 0x574);
            if (((u8*)pane)[0xb2] != 0xff) {
                pane->setAlpha(0xff);
            }
        }
        pos = fn_800A1B2C(pos);
        J2DPicture* pane = *(J2DPicture**)(p + i * 4 + 0x574);
        s32 w = (s32)(pane->getWidth() / 2.0f);
        s32 h = (s32)(pane->getHeight() / 2.0f);
        pos.x -= w;
        pos.y -= h;
        pane->move(pos.x, pos.y);
        (*(u8**)(p + i * 4 + 0x574))[0xb0] = 1;
    }
}

extern "C" void* fn_80091918(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80286B38;
        if ((s32)ptr + (unsigned)0x8 != 0) {
            ((void**)(ptr))[2] = lbl_80288854;
            if ((s32)ptr + 0x8 != 0) {
                ((void**)((unsigned)ptr))[2] = lbl_8027EC78;
            }
        }
        if (0 < param_2) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void* fn_8009198C(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80288EDC;
        if ((s32)ptr + (unsigned)0x8 != 0) {
            ((void**)(ptr))[2] = lbl_80288520;
            if ((s32)ptr + 0x8 != 0) {
                ((void**)((unsigned)ptr))[2] = lbl_8027EC78;
            }
        }
        if (0 < param_2) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void* fn_80091A00(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80286B04;
        if ((s32)ptr + (unsigned)0x20 != 0) {
            ((void**)ptr)[8] = lbl_802880BC;
            if ((s32)ptr + 0x20 != 0) {
                ((void**)ptr)[8] = lbl_8027EC78;
            }
        }
        if ((s32)ptr + (unsigned)0x18 != 0) {
            ((void**)ptr)[6] = lbl_802880BC;
            if ((s32)ptr + 0x18 != 0) {
                ((void**)ptr)[6] = lbl_8027EC78;
            }
        }
        if ((s32)ptr + (unsigned)0x10 != 0) {
            ((void**)ptr)[4] = lbl_802880BC;
            if ((s32)ptr + 0x10 != 0) {
                ((void**)ptr)[4] = lbl_8027EC78;
            }
        }
        if ((s32)ptr + (unsigned)0x8 != 0) {
            ((void**)ptr)[2] = lbl_802880BC;
            if ((s32)ptr + 0x8 != 0) {
                ((void**)ptr)[2] = lbl_8027EC78;
            }
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void* fn_80091AEC(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80283F48;
        if ((s32)ptr + (unsigned)0x4 != 0) {
            ((void**)(ptr))[1] = lbl_802886F8;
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

extern "C" void* fn_80091B60(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80288EDC;
        if ((s32)ptr + (unsigned)0x8 != 0) {
            ((void**)(ptr))[2] = lbl_80288520;
            if ((s32)ptr + 0x8 != 0) {
                ((void**)((unsigned)ptr))[2] = lbl_8027EC78;
            }
        }
        if (0 < param_2) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void* fn_80091DD8(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80288EDC;
        if ((s32)ptr + (unsigned)0x8 != 0) {
            ((void**)(ptr))[2] = lbl_80288520;
            if ((s32)ptr + 0x8 != 0) {
                ((void**)((unsigned)ptr))[2] = lbl_8027EC78;
            }
        }
        if (0 < param_2) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void* fn_80091E4C(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80283F48;
        if ((s32)ptr + (unsigned)0x4 != 0) {
            ((void**)(ptr))[1] = lbl_80289A14;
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

extern "C" void* fn_80091EC0(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80286A58;
        if ((s32)ptr + (unsigned)0x28 != 0) {
            ((void**)ptr)[10] = lbl_8028B750;
            if ((s32)ptr + 0x28 != 0) {
                ((void**)ptr)[10] = lbl_8027EC78;
            }
        }
        if ((s32)ptr + (unsigned)0x20 != 0) {
            ((void**)ptr)[8] = lbl_8028B750;
            if ((s32)ptr + 0x20 != 0) {
                ((void**)ptr)[8] = lbl_8027EC78;
            }
        }
        if ((s32)ptr + (unsigned)0x18 != 0) {
            ((void**)ptr)[6] = lbl_8028B750;
            if ((s32)ptr + 0x18 != 0) {
                ((void**)ptr)[6] = lbl_8027EC78;
            }
        }
        if ((s32)ptr + (unsigned)0x10 != 0) {
            ((void**)ptr)[4] = lbl_8028B750;
            if ((s32)ptr + 0x10 != 0) {
                ((void**)ptr)[4] = lbl_8027EC78;
            }
        }
        if ((s32)ptr + (unsigned)0x8 != 0) {
            ((void**)ptr)[2] = lbl_8028B750;
            if ((s32)ptr + 0x8 != 0) {
                ((void**)ptr)[2] = lbl_8027EC78;
            }
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void* fn_80091FD4(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80288EDC;
        if ((s32)ptr + (unsigned)0x8 != 0) {
            ((void**)(ptr))[2] = lbl_80288520;
            if ((s32)ptr + 0x8 != 0) {
                ((void**)((unsigned)ptr))[2] = lbl_8027EC78;
            }
        }
        if (0 < param_2) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void* fn_80092048(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_802995E0;
        if ((s32)ptr + 0x70 != 0) {
            ((void**)(ptr))[0x1c] = lbl_80286A4C;
        }
        if ((s32)ptr + 0x38 != 0) {
            ((void**)(ptr))[0xe] = lbl_80286A4C;
        }
        if (ptr != nullptr) {
            *(void**)ptr = lbl_80286A30;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void* fn_800920D0(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80299580;
        if ((s32)ptr + 0x3c != 0) {
            ((void**)(ptr))[0xf] = lbl_80286A4C;
        }
        if ((s32)ptr + 0x28 != 0) {
            ((void**)(ptr))[0xa] = lbl_80286A4C;
        }
        if (ptr != nullptr) {
            *(void**)ptr = lbl_80286A30;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern void* lbl_80286A1C[];
extern "C" void* fn_80092158(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80286A1C;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_80286A30;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void* fn_800921B4(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8029970C;
        if ((s32)ptr + 0x20 != 0) {
            ((void**)(ptr))[8] = lbl_80286A4C;
        }
        if (ptr != nullptr) {
            *(void**)ptr = lbl_80286A30;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void fn_8009271C(u8* p) {
    if (p[0x5bc]) {
        NaviAnmBase** anm = (NaviAnmBase**)(p + 0x59c);
        s32& frame = *(s32*)(p + 0x5b0);
        s32& next = *(s32*)(p + 0x5b4);
        frame++;
        if (frame >= anm[0]->getFrameMax())
            frame -= anm[0]->getFrameMax();
        for (int i = 0; i < 4; i++) {
            if (p[0x5b8 + i])
                anm[i]->setFrame(frame);
        }
        next++;
        if (next >= anm[4]->getFrameMax())
            next -= anm[4]->getFrameMax();
        anm[4]->setFrame(next);
        fn_8017A4F8(*(void**)(p + 0x248));
    }
}

extern "C" void fn_8009287C(Obj_8009287C* param_1) {
    (param_1->*lbl_80285C30[param_1->state])();
}

extern "C" void fn_800928B4(u8* p) {
    (*(u8**)(p + 0x39C))[0xB0] = 1;
    (*(u8**)(p + 0x3A0))[0xB0] = 1;
    (*(u8**)(p + 0x3A4))[0xB0] = 1;
    (*(u8**)(p + 0x3A8))[0xB0] = 1;
    if (!*(void**)(p + 0x284)) {
        void** obj = (void**)operator new(0x3C);
        if (obj) {
            obj[0] = lbl_80283D2C;
            obj[1] = lbl_8027EC78;
            obj[1] = lbl_802883C4;
        }
        *(void***)(p + 0x284) = obj;
        dButtonIcon_create(*(u8**)(p + 0x284));
    }
    if (!*(void**)(p + 0x29C)) {
        void** obj = (void**)operator new(0xA0);
        if (obj) {
            obj[0] = lbl_802869E8;
            obj[2] = lbl_8027EC78;
            obj[2] = lbl_8028EAA0;
        }
        *(void***)(p + 0x29C) = obj;
        (*(void***)(p + 0x29C))[4] = *(void**)(p + 0x260);
        NaviBackMode_create(*(u8**)(p + 0x29C));
    }
    if (!*(void**)(p + 0x264)) {
        void** obj = (void**)operator new(0x1A0);
        if (obj) {
            obj[0] = lbl_80286AB0;
            obj[2] = lbl_8027EC78;
            obj[2] = lbl_80286D24;
        }
        *(void***)(p + 0x264) = obj;
        (*(void***)(p + 0x264))[4] = *(void**)(p + 0x260);
        (*(void***)(p + 0x264))[5] = *(void**)(p + 0x284);
        fn_800A3040(*(u8**)(p + 0x264));
        (*(u32**)(p + 0x288))[16] = 0x271;
        (*(u32**)(p + 0x288))[17] = 0x272;
        fn_800EF4D0(*(void**)(p + 0x288), 1);
        p[0x7EA] = 1;
    }
    *(u16*)(p + 0x872) = 0;
    p[0x7E8] = 1;
}

extern void* lbl_8028EAA0[];
extern void* lbl_80286D24[];
extern "C" void* fn_80092A44(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80286D24;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8027EC78;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern void* lbl_8028EAA0[];
extern "C" void* fn_80092AA0(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8028EAA0;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8027EC78;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void fn_800A41C4(void*);
extern "C" void fn_800A4C10(void*);
extern "C" void fn_80092AFC(u8* param_1) {
    struct VDel {
        virtual ~VDel();
    };
    if (*(void**)(param_1 + 0x264) != nullptr) {
        fn_800A41C4(*(void**)(param_1 + 0x264));
    }
    fn_800C55B8(*(void**)(param_1 + 0x284), *(*(u8**)(param_1 + 0x264) + 0x19c));
    if (param_1[0x86f] != 0) {
        *(s32*)(*(u8**)(param_1 + 0x288) + 0x44) = 0x272;
        *(*(u8**)(param_1 + 0x264) + 0x199) = 0;
    } else {
        *(s32*)(*(u8**)(param_1 + 0x288) + 0x44) = 0x273;
        *(*(u8**)(param_1 + 0x264) + 0x199) = 1;
    }
    switch (*(*(u8**)(param_1 + 0x264) + 0x19b)) {
    case 0:
        break;
    case 1:
        param_1[0x7e8] = 0;
        fn_800A4C10(*(void**)(param_1 + 0x264));
        delete *(VDel**)(param_1 + 0x264);
        *(void**)(param_1 + 0x264) = nullptr;
        param_1[0x7fc] = 0;
        *(s32*)(lbl_802BB0FC + 0x44) = 2;
        break;
    case 2:
        param_1[0x7e8] = 2;
        break;
    }
}

extern "C" void fn_80092C00(char* param_1) {
    if (fn_8010B734(*(void**)(param_1 + 0x29c)) == 1) {
        fn_800C55B8(*(void**)(param_1 + 0x284), *(*(u8**)(param_1 + 0x29c) + 0x9d));
        param_1[0x7e8] = 3;
    }
}

extern "C" void fn_80092C54(char* param_1) {
    fn_8010BAA0(*(void**)(param_1 + 0x29c));
    fn_800C55B8(*(void**)(param_1 + 0x284), *(*(u8**)(param_1 + 0x29c) + 0x9d));
    if (*(*(u8**)(param_1 + 0x29c) + 0x9c) == 1) {
        param_1[0x7e8] = 4;
    }
}

extern "C" void fn_80092CAC(char* param_1) {
    if (fn_8010B8D4(*(void**)(param_1 + 0x29c)) == 1) {
        char* p = *(char**)(param_1 + 0x264);
        p[0x19a] = 3;
        p[0x19b] = 0;
        param_1[0x7e8] = 1;
    }
}

extern "C" void fn_80092D04(void* param_1) {
    u8 state = *(u8*)((char*)param_1 + 0x7e8);
    u32 fn_base = (u32)lbl_80285CCC;
    u32 fn_ptr = fn_base + state * 0xc;
    fn_801E10DC();
    if (*(void**)((char*)param_1 + 0x280) != nullptr) {
        fn_800CAB58();
    }
}

extern "C" void fn_80092D58(u8* p) {
    // TColor[3] and TColor[2]: fn_801E0DB8 is __construct_array, which the compiler would call by its real name.
    struct Colors3 {
        u32 v[3];
        Colors3() { fn_801E0DB8(this, (void*)__ct__Q28JUtility6TColorFv, 0, 4, 3); }
    };
    struct Colors2 {
        u32 v[2];
        Colors2() { fn_801E0DB8(this, (void*)__ct__Q28JUtility6TColorFv, 0, 4, 2); }
    };
    struct DlstBase {
        void* vtbl;
        void* unk_0x4;
        DlstBase() { vtbl = lbl_8027EC78; }
        ~DlstBase() { vtbl = lbl_8027EC78; }
    };
    struct Dlst : DlstBase {
        Dlst() { vtbl = lbl_80287344; }
        ~Dlst() { vtbl = lbl_80287344; }
    };
    struct ScreenBase {
        void* vtbl;
        void* unk_0x4;
        ScreenBase() { vtbl = lbl_80286A80; }
        ~ScreenBase() { vtbl = lbl_80286A80; }
    };
    struct Screen : ScreenBase {
        Dlst dlst;
        void* heap;
        u8 unk_0x14[0x1e0 - 0x14];
        Colors3 unk_0x1e0;
        Colors3 unk_0x1ec;
        Colors2 unk_0x1f8;
        Colors2 unk_0x200;
        Colors3 unk_0x208;
        Colors3 unk_0x214;
        JUtility::TColor unk_0x220;
        JUtility::TColor unk_0x224;
        JUtility::TColor unk_0x228;
        JUtility::TColor unk_0x22c;
        JUtility::TColor unk_0x230;
        JUtility::TColor unk_0x234;
        u8 unk_0x238[0x3ec - 0x238];
        u8* unk_0x3ec;
        u32 unk_0x3f0;
    };
    if (!*(void**)(p + 0x268)) {
        *(Screen**)(p + 0x268) = new Screen;
        (*(Screen**)(p + 0x268))->heap = *(void**)(p + 0x260);
        fn_800A5200(*(u8**)(p + 0x268));
        (*(Screen**)(p + 0x268))->unk_0x3ec = p + 0x883;
    }
    if (!*(void**)(p + 0x280)) {
        void** o = (void**)::operator new(0x168);
        if (o) {
            o[0] = lbl_80286B38;
            o[2] = lbl_8027EC78;
            o[2] = lbl_80288854;
        }
        *(void***)(p + 0x280) = o;
        (*(void***)(p + 0x280))[4] = *(void**)(p + 0x260);
        dFileError_createScreen(*(void**)(p + 0x280));
    }
    p[0x282f] = 0;
    p[0x282c] = 0;
    p[0x85c] = 0;
    p[0x7e8] = 1;
}

extern void* lbl_80288854[];
extern "C" void* fn_80092F20(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80288854;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8027EC78;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void __ct__Q28JUtility6TColorFv(s32* param_1) {
    *param_1 = -1;
}

extern void* lbl_80287344[];
extern "C" void* fn_80092F88(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80287344;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8027EC78;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void fn_80092FE4(char* param_1) {
    if (fn_800A79FC(*(void**)(param_1 + 0x268)) == 1) {
        param_1[0x7e8] = 3;
        fn_800C55B8(*(void**)(param_1 + 0x284), *(*(u8**)(param_1 + 0x268) + 0x3da));
    }
}

extern "C" void fn_800A7EBC(u8* p);
extern "C" void fn_80093038(u8* param_1) {
    if (*(u8**)(param_1 + 0x268) != 0) {
        fn_800A7EBC(*(u8**)(param_1 + 0x268));
        fn_800C55B8(*(void**)(param_1 + 0x284), *(*(u8**)(param_1 + 0x268) + 0x3da));
        u8 v = *(*(u8**)(param_1 + 0x268) + 0x3d2);
        if (v != 0) {
            if (v == 3) {
                param_1[0x7e8] = 5;
            } else {
                param_1[0x7e8] = 4;
            }
        }
    }
}

extern "C" void fn_8002F8D4(s32);
extern "C" u8 fn_800A7BF8(void*);
extern "C" void fn_800930AC(u8 *p) {
    u8 result;
    u8 *menu;
    u8 *menu2;

    if (fn_800A7BF8((*(u8**)(p + 0x268))) != 0) {
        result = (*(u8**)(p + 0x268))[0x3D2];
        switch ((s32) result) {
        case 1:
            if ((u8) lbl_802B7CA0[0x141A] == 0) {
                fn_800EF4D0((*(u8**)(p + 0x288)), 2);
            }
            if (*(u32*)(lbl_802B7CA0 + 0x3F4) & 1) {
                menu = (*(u8**)(p + 0x268));
                if (menu[0x3E7] & 7 & (1 << menu[0x3B0])) {
                    p[0x2834] = 1;
                } else {
                    p[0x2834] = 0;
                }
                p[0x7E8] = 0;
                p[0x85C] = 3;
                *(s32*)(lbl_802BB0FC + 0x44) = 6;
            } else {
                menu2 = (*(u8**)(p + 0x268));
                if (menu2[0x3E7] & 7 & (1 << menu2[0x3B0])) {
                    p[0x2834] = 1;
                    p[0x7E8] = 0;
                    p[0x85C] = 4;
                    *(s32*)(lbl_802BB0FC + 0x44) = 3;
                } else {
                    p[0x2834] = 0;
                    p[0x2836] = 0;
                    p[0x7E8] = 0;
                    p[0x85C] = 2;
                    *(s32*)(lbl_802BB0FC + 0x44) = 4;
                }
            }
            p[0x85E] = 1;
            fn_8002F8D4(*(s32*)(lbl_802BB0FC + 0x420));
            return;
        case 2:
            p[0x85C] = 0;
            p[0x7E8] = 1;
            p[0x282C] = 0;
            fn_800A5338((*(u8**)(p + 0x268)));
            break;
        }
    }
}

extern "C" void fn_80093234(u8* p) {
    if (fn_8010B734(*(u8**)(p + 0x29c)) == 1) {
        fn_800C55B8(*(u8**)(p + 0x284), *(*(u8**)(p + 0x29c) + 0x9d));
        *(u8*)(p + 0x282e) = 0;
        *(u8*)(p + 0x7e8) = 6;
    }
}

extern "C" void fn_80093290(u8* p) {
    u32 flag = (u8)g_mDoMemCd_control[0x1fa6];
    if ((flag == 0 || flag == 1) && p[0x282e] == 0) {
        fn_800C55B8(*(void**)(p + 0x284), 1);
        fn_8010B64C(*(void**)(p + 0x29c));
        p[0x85c] = 0;
        p[0x7e8] = 1;
        p[0x282c] = 0;
        fn_800A5338(*(void**)(p + 0x268));
    } else {
        fn_8010BAA0(*(void**)(p + 0x29c));
        fn_800C55B8(*(void**)(p + 0x284), (*(u8**)(p + 0x29c))[0x9d]);
        if ((*(u8**)(p + 0x29c))[0x9c] == 1) {
            p[0x7e8] = 7;
        }
        if ((*(u8**)(p + 0x29c))[0x9c] == 2) {
            p[0x282e] = 1;
        }
    }
    g_mDoMemCd_control[0x1fa6] = 2;
}

extern "C" u8 fn_8010B8D4(void* p);
extern "C" void fn_8009336C(char* param_1)
{
    if (fn_8010B8D4(*(void**)(param_1 + 0x29c)) == 1) {
        char* p = *(char**)(param_1 + 0x268);
        p[0x3d2] = 0;
        p[0x3ac] = p[0x3db];
        param_1[0x7e8] = 3;
    }
}

extern "C" u8 lbl_80285DF8[];
extern "C" s32 g_mDoRst_reset;
extern "C" void fn_800933C4(u8* p) {
    u32 flag = (u8)g_mDoMemCd_control[0x1fa6];
    if ((flag == 0 || flag == 1) && g_mDoRst_reset == 0 && p[0x282e] == 0 && (*(u8**)(p + 0x280))[0x159] == 1) {
        fn_800CA7C4(*(u8**)(p + 0x280));
        *(u16*)(p + 0x2830) = 0xffff;
        p[0x282d] = 0;
        p[0x282c] = 2;
    }
    (((NaviState_8008DC60*)p)->*lbl_8028635C[p[0x282c]])();
    g_mDoMemCd_control[0x1fa6] = 2;
}

extern "C" u32 fn_80016294(void* a, void* b, u32 c, s32 d);
extern "C" void fn_800A5338(void*);
extern "C" void fn_800C6CA4(void*);
extern "C" void fn_800936E0(u8* p) {
    s32 r = fn_80016294(g_mDoMemCd_control, p + 0x883, 0x1fa4, 0);
    if (r != 0) {
        if (r == 1) {
            if (*(u8*)(lbl_802B7CA0 + 0x1372) != 0) {
                *(u8*)(lbl_802B7CA0 + 0x1372) = 0;
            }
            if (p[0x282f] == 0) {
                s32* src = (s32*)(g_mDoMemCd_control + 0x1fd0);
                s32* dst = (s32*)(lbl_802B7CA0 + 0x1378);
                s32 a = src[0];
                s32 b = src[1];
                dst[0] = a;
                dst[1] = b;
                fn_800A5338(*(void**)(p + 0x268));
                p[0x7e8] = 2;
                p[0x85c] = 1;
            } else {
                fn_800C6CA4(*(void**)(p + 0x27c));
                p[0x2a5] = 2;
                p[0x85c] = 5;
            }
        } else if (r == 2) {
            p[0x282c] = 0;
        }
    }
}

extern "C" void fn_800CA434(void* a, u16 b, s32 c);
extern "C" void fn_800937C0(u8* p) {
    u8* q = *(u8**)(p + 0x280);
    if (q[0x159] == 2) {
        if (*(u16*)(p + 0x2830) != 0xffff) {
            fn_800CA434(q, *(u16*)(p + 0x2830), 0);
        }
        *(u8*)(p + 0x282c) = *(u8*)(p + 0x282d);
    }
}

extern "C" void fn_80093814(u8* p) {
    u8* q = *(u8**)(p + 0x280);
    if (q[0x159] == 2) {
        if (*(u16*)(p + 0x2830) != 0xffff) {
            fn_800CA434(q, *(u16*)(p + 0x2830), 0);
            *(u16*)(p + 0x2830) = 0xffff;
            *(u8*)(p + 0x282c) = 3;
        } else {
            fn_800CA434(q, *(u16*)(p + 0x2832), 0);
            *(u8*)(p + 0x282c) = *(u8*)(p + 0x282d);
        }
    }
}

extern "C" void fn_8009388C(char* param_1) {
    if (*(u8*)(*(char**)(param_1 + 0x280) + 0x159) == 2) {
        fn_800C6CA4(*(void**)(param_1 + 0x27c));
        param_1[0x2a5] = 2;
        param_1[0x85c] = 5;
    }
}

#include "JSystem/J2D/J2DPicture.h"
#include "Navi/JSystem/J2DPicture.h"
#include "Navi/d_anm_player.h"
#include "JSystem/J2D/J2DPane.h"
extern "C" void fn_800F0D04(void* a, void* b, s32 c);
extern "C" void fn_80017248(void* p, s32 v);
extern "C" void fn_800938DC(u8* p) {
    if ((*(u8**)(p + 0x280))[0x159] == 2) {
        if ((u8)((*(u8**)(p + 0x280))[0x158] ^ 1)) {
            memset(p + 0x883, 0, 0x258);
            fn_800F0D04(lbl_802B7CA0, p + 0x883, 0);
            fn_80017248(p + 0x883, 0);
            fn_800F0D04(lbl_802B7CA0, p + 0x883, 1);
            fn_80017248(p + 0x883, 1);
            fn_800F0D04(lbl_802B7CA0, p + 0x883, 2);
            fn_80017248(p + 0x883, 2);
            *(u8*)(lbl_802B7CA0 + 0x1372) = 1;
            fn_800A5338(*(void**)(p + 0x268));
            p[0x7e8] = 2;
            p[0x85c] = 1;
        } else {
            p[0x282c] = 0;
        }
    }
}

extern "C" void fn_800939C8(u8* p) {
    u8* q = *(u8**)(p + 0x280);
    if (q[0x159] == 2) {
        if ((u8)(q[0x158] ^ 1)) {
            fn_800CA434(q, 0x242, 0);
            *(u8*)(p + 0x282c) = 7;
        } else {
            if (*(u8*)(p + 0x282f) == 0) {
                fn_800CA434(q, 0x241, 0);
                *(u8*)(p + 0x282d) = 5;
                *(u16*)(p + 0x2830) = 0x24b;
                *(u8*)(p + 0x282c) = 2;
            } else {
                fn_800CA434(q, 0x252, 0);
                *(u8*)(p + 0x282c) = 4;
            }
        }
    }
}

extern "C" void fn_80016170(void* p);
extern "C" void fn_80093A70(u8* p) {
    u8* q = *(u8**)(p + 0x280);
    if (q[0x159] == 2) {
        if ((u8)(q[0x158] ^ 1)) {
            fn_80016170(g_mDoMemCd_control);
            fn_800CA434(*(u8**)(p + 0x280), 0x243, 1);
            *(u8*)(p + 0x282c) = 8;
            *(u8*)(p + 0x282e) = 1;
        } else {
            if (*(u8*)(p + 0x282f) == 0) {
                fn_800CA434(q, 0x241, 0);
                *(u8*)(p + 0x282d) = 5;
                *(u16*)(p + 0x2830) = 0x24b;
                *(u8*)(p + 0x282c) = 2;
            } else {
                fn_800CA434(q, 0x252, 0);
                *(u8*)(p + 0x282c) = 4;
            }
        }
    }
}

extern "C" void* fn_800164D0(void* p);
extern "C" void fn_80093B30(u8* p) {
    *(s32*)(p + 0x2828) = (s32)fn_800164D0(g_mDoMemCd_control);
    if (*(s32*)(p + 0x2828) != 0) {
        fn_800CA7C4(*(void**)(p + 0x280));
        p[0x282c] = 9;
    }
}

extern "C" void dNavi_startSe(s32 a, s32 b);
extern "C" void fn_80093B84(u8* p) {
    u8* q = *(u8**)(p + 0x280);
    if (q[0x159] == 2) {
        if (*(s32*)(p + 0x2828) == 2) {
            *(u16*)(p + 0x2830) = 0xffff;
            p[0x282d] = 0;
            fn_800CA434(*(u8**)(p + 0x280), 0x245, 0);
            p[0x282c] = 2;
        } else if (*(s32*)(p + 0x2828) == 1) {
            dNavi_startSe(0xac, 0);
            *(u16*)(p + 0x2830) = 0xffff;
            p[0x282d] = 0;
            fn_800CA434(*(u8**)(p + 0x280), 0x244, 0);
            (*(u8**)(p + 0x280))[0x15f] = 1;
            p[0x282c] = 2;
        }
        p[0x282e] = 0;
        *(u16*)(p + 0x2830) = 0xff;
    }
}

extern "C" void fn_800161C0(void*, void*, s32, s32);
extern "C" void fn_80093C54(u8* p) {
    if ((*(u8**)(p + 0x280))[0x159] == 2) {
        if ((u8)((*(u8**)(p + 0x280))[0x158] ^ 1)) {
            memset(p + 0x883, 0, 0x258);
            fn_800F0D04(lbl_802B7CA0, p + 0x883, 0);
            fn_80017248(p + 0x883, 0);
            fn_800F0D04(lbl_802B7CA0, p + 0x883, 1);
            fn_80017248(p + 0x883, 1);
            fn_800F0D04(lbl_802B7CA0, p + 0x883, 2);
            fn_80017248(p + 0x883, 2);
            fn_800161C0(g_mDoMemCd_control, p + 0x883, 0x1fa4, 0);
            fn_800CA434(*(u8**)(p + 0x280), 0x248, 1);
            p[0x282c] = 11;
            p[0x282e] = 1;
        } else if (!p[0x282f]) {
            fn_800CA434(*(u8**)(p + 0x280), 0x247, 0);
            p[0x282d] = 5;
            *(u16*)(p + 0x2830) = 0x24b;
            p[0x282c] = 2;
        } else {
            fn_800CA434(*(u8**)(p + 0x280), 0x258, 0);
            p[0x282c] = 4;
        }
    }
}

extern "C" void fn_80093D90(u8* p) {
    *(s32*)(p + 0x2828) = (s32)fn_80016320(g_mDoMemCd_control);
    if (*(s32*)(p + 0x2828) != 0) {
        fn_800CA7C4(*(void**)(p + 0x280));
        p[0x282c] = 0xc;
    }
}

extern "C" s32 CARDGetSerialNo(s32, u64*);
extern "C" void fn_80093DE4(u8* p) {
    u8* q = *(u8**)(p + 0x280);
    if (q[0x159] == 2) {
        if (*(s32*)(p + 0x2828) == 2) {
            *(u16*)(p + 0x2830) = 0xffff;
            p[0x282d] = 0;
            fn_800CA434(*(u8**)(p + 0x280), 0x249, 0);
            p[0x282c] = 2;
        } else if (*(s32*)(p + 0x2828) == 1) {
            if (p[0x282f] == 1) {
                u64 serial;
                u8* card = (u8*)g_mDoMemCd_control;
                u8* save = (u8*)lbl_802B7CA0;
                save[0x1371] = 1;
                CARDGetSerialNo(card[0x1fa4], &serial);
                *(u64*)(lbl_802B7CA0 + 0x1380) = serial;
            }
            dNavi_startSe(0xac, 0);
            *(u16*)(p + 0x2830) = 0xffff;
            p[0x282d] = 13;
            fn_800CA434(*(u8**)(p + 0x280), 0x24a, 0);
            (*(u8**)(p + 0x280))[0x15f] = 1;
            p[0x282c] = 2;
        }
        p[0x282e] = 0;
        *(u16*)(p + 0x2830) = 0xffff;
    }
}

extern "C" void fn_800A5338(void* p);
extern "C" void fn_80093F00(u8* p) {
    if (*(u8*)(p + 0x282f) == 0) {
        fn_800A5338(*(void**)(p + 0x268));
        *(u8*)(p + 0x7e8) = 1;
        *(u8*)(p + 0x282c) = 0;
        *(u8*)(p + 0x85c) = 0;
    } else {
        fn_800C6CA4(*(void**)(p + 0x27c));
        *(u8*)(p + 0x2a5) = 1;
        *(u8*)(p + 0x282c) = 0;
        *(u8*)(p + 0x85c) = 0;
    }
}

extern "C" void fn_80093F70(u8* p) {
    u8* q = *(u8**)(p + 0x280);
    if (q[0x159] == 2) {
        if ((u8)(q[0x158] ^ 1)) {
            if (*(u8*)(p + 0x282f) == 0) {
                *(u8*)(p + 0x282c) = 0x10;
            } else {
                fn_800CA434(q, 0x265, 0);
                *(u8*)(p + 0x282c) = 0xf;
            }
        } else {
            if (*(u8*)(p + 0x282f) == 0) {
                fn_800CA434(q, 0x24b, 0);
                *(u8*)(p + 0x282c) = 5;
            } else {
                fn_800C6CA4(*(void**)(p + 0x27c));
                *(u8*)(p + 0x2a5) = 2;
                *(u8*)(p + 0x85c) = 5;
            }
        }
    }
}

extern "C" void fn_80094024(u8* p) {
    u8* q = *(u8**)(p + 0x280);
    if (q[0x159] == 2) {
        if ((u8)(q[0x158] ^ 1)) {
            *(u8*)(p + 0x282c) = 0x10;
        } else {
            fn_800C6CA4(*(void**)(p + 0x27c));
            *(u8*)(p + 0x2a5) = 2;
            *(u8*)(p + 0x85c) = 5;
        }
    }
}

extern "C" void OSResetSystem(int, u32, int);
extern "C" void fn_80094090(void) {
    OSResetSystem(1, 1, 1);
}

extern StateFn_8009287C lbl_80285F58[];
extern "C" void fn_800940BC(Obj_8009287C* param_1) {
    (param_1->*lbl_80285F58[param_1->state])();
}

extern void* lbl_802869D0[];
extern void* lbl_80283D2C[];
extern void* lbl_802883C4[];
extern void* lbl_802869E8[];
extern "C" void NaviSelectScreen_create(u8* self);
extern "C" void fn_800BB1B4(u8* param_1);
extern "C" void dButtonIcon_create(u8* p);
extern "C" void NaviBackMode_create(u8* self);
extern "C" void fn_800940F4(u8* p) {
    for (int i = 0; i < 4; i++) {
        if ((*(u8**)(p + (0x39c + i * 4)))[0xb0] == 0) {
            (*(u8**)(p + (0x39c + i * 4)))[0xb0] = 1;
        }
    }
    if (!*(void**)(p + 0x26c)) {
        void** o = (void**)::operator new(0xe8);
        if (o) {
            o[0] = lbl_802869D0;
            o[1] = lbl_8027EC78;
            o[1] = lbl_80287ADC;
        }
        *(void***)(p + 0x26c) = o;
        (*(void***)(p + 0x26c))[3] = *(void**)(p + 0x260);
        NaviSelectScreen_create(*(u8**)(p + 0x26c));
    } else {
        fn_800BB1B4(*(u8**)(p + 0x26c));
    }
    if (!*(void**)(p + 0x284)) {
        void** o = (void**)::operator new(0x3c);
        if (o) {
            o[0] = lbl_80283D2C;
            o[1] = lbl_8027EC78;
            o[1] = lbl_802883C4;
        }
        *(void***)(p + 0x284) = o;
        dButtonIcon_create(*(u8**)(p + 0x284));
    }
    if (!*(void**)(p + 0x29c)) {
        void** o = (void**)::operator new(0xa0);
        if (o) {
            o[0] = lbl_802869E8;
            o[2] = lbl_8027EC78;
            o[2] = lbl_8028EAA0;
        }
        *(void***)(p + 0x29c) = o;
        (*(void***)(p + 0x29c))[4] = *(void**)(p + 0x260);
        NaviBackMode_create(*(u8**)(p + 0x29c));
    }
    p[0x85c] = 3;
    p[0x7e8] = 1;
}

extern void* lbl_80287ADC[];
extern "C" void* fn_80094284(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80287ADC;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8027EC78;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void fn_800942E0(char* param_1) {
    if (fn_800BC784(*(void**)(param_1 + 0x26c)) == 1) {
        param_1[0x7e8] = 2;
        fn_800C55B8(*(void**)(param_1 + 0x284), *(*(u8**)(param_1 + 0x26c) + 0xe4));
    }
}

extern "C" void fn_800BC984(void*);
extern "C" void fn_80094334(char* param_1) {
    if (*(void**)(param_1 + 0x26c) != nullptr) {
        fn_800BC984(*(void**)(param_1 + 0x26c));
    }
    fn_800C55B8(*(void**)(param_1 + 0x284), *(*(u8**)(param_1 + 0x26c) + 0xe4));
    s32 x = *(*(u8**)(param_1 + 0x26c) + 0xe1);
    switch (x) {
    case 2:
        param_1[0x7e8] = 5;
        break;
    case 1:
    case 3:
        param_1[0x7e8] = 3;
        break;
    }
}

extern "C" void fn_800943BC(void* p) {
    if (fn_800BC8A4(*(void**)((char*)p + 0x26c))) {
        if (*(unsigned char*)(*(char**)((char*)p + 0x26c) + 0xe1) == 3) {
            *(unsigned char*)((char*)p + 0x7e8) = 0;
            *(unsigned int*)((char*)lbl_802BB0FC + 0x44) = 2;
            *(unsigned char*)((char*)p + 0x85c) = 7;
        } else {
            *(unsigned char*)((char*)p + 0x7e8) = 0;
            *(unsigned char*)((char*)p + 0x2836) = 0;
            *(unsigned int*)((char*)lbl_802BB0FC + 0x44) = 4;
        }
    }
}

extern "C" void fn_80094444(void* ptr) {
    if (((u8*)ptr)[0x85d] != 0) {
        ((u8*)ptr)[0x85d]--;
        return;
    }
    ((u8*)ptr)[0x7e8] = 0;
}

extern "C" void fn_80094468(char* param_1) {
    if (fn_8010B734(*(void**)(param_1 + 0x29c)) == 1) {
        fn_800C55B8(*(void**)(param_1 + 0x284), *(*(u8**)(param_1 + 0x29c) + 0x9d));
        param_1[0x7e8] = 6;
    }
}

extern "C" void fn_8010BAA0(void* p);
extern "C" void fn_800C55B8(void* p, u8 x);
extern "C" void fn_800944BC(char* param_1) {
    fn_8010BAA0(*(void**)(param_1 + 0x29c));
    fn_800C55B8(*(void**)(param_1 + 0x284), *(*(u8**)(param_1 + 0x29c) + 0x9d));
    if (*(*(u8**)(param_1 + 0x29c) + 0x9c) == 1) {
        param_1[0x7e8] = 7;
    }
}

extern "C" void fn_80094514(char* param_1) {
    if (fn_8010B8D4(*(void**)(param_1 + 0x29c)) == 1) {
        char* p = *(char**)(param_1 + 0x26c);
        p[0xe1] = 0;
        p[0xd4] = 7;
        param_1[0x7e8] = 2;
    }
}

extern StateFn_8009287C lbl_80285FE8[];
extern "C" void fn_8009456C(Obj_8009287C* param_1) {
    (param_1->*lbl_80285FE8[param_1->state])();
}

extern "C" void fn_800945A4(char* param_1) {
    if (*(void**)(param_1 + 0x278) == 0) {
        void** o = (void**)fn_8015A90C(100);
        if (o != 0) {
            o[0] = lbl_802869B4;
            o[1] = lbl_8027EC78;
            o[1] = lbl_8028C578;
        }
        *(void***)(param_1 + 0x278) = o;
        *(void**)(*(char**)(param_1 + 0x278) + 0xc) = *(void**)(param_1 + 0x260);
        *(*(u8**)(param_1 + 0x278) + 0x63) = 0;
        NaviMenuStart_create(*(void**)(param_1 + 0x278));
    } else {
        *(*(u8**)(param_1 + 0x278) + 0x63) = 0;
        NaviMenuStart_reset(*(void**)(param_1 + 0x278));
    }
    fn_800C5548(*(void**)(param_1 + 0x284));
    param_1[0x85c] = 4;
    param_1[0x7e8] = 1;
}

extern void* lbl_8028C578[];
extern "C" void* fn_8009465C(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8028C578;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8027EC78;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void fn_800946B8(char* param_1) {
    if (fn_800F39B4(*(void**)(param_1 + 0x278)) == 1) {
        param_1[0x7e8] = 2;
        fn_800C55B8(*(void**)(param_1 + 0x284), *(*(u8**)(param_1 + 0x278) + 0x62));
    }
}

extern "C" void fn_8009470C(char* param_1) {
    if (*(void**)(param_1 + 0x278) != 0) {
        fn_800F3D84(*(void**)(param_1 + 0x278));
    }
    fn_800C55B8(*(void**)(param_1 + 0x284), *(*(u8**)(param_1 + 0x278) + 0x62));
    if (*(*(u8**)(param_1 + 0x278) + 0x61) != 0) {
        *(u8*)(param_1 + 0x2837) = *(*(u8**)(param_1 + 0x278) + 0x58) ^ 1;
        param_1[0x7e8] = 3;
    }
}

extern "C" u8 NaviMenuStart_slideOut(void* p);
extern "C" void fn_80094778(void* p) {
    if (NaviMenuStart_slideOut(*(void**)((char*)p + 0x278))) {
        if (*(unsigned char*)(*(char**)((char*)p + 0x278) + 0x61) == 2) {
            *(unsigned char*)((char*)p + 0x7e8) = 0;
            *(unsigned int*)((char*)lbl_802BB0FC + 0x44) = 2;
            *(unsigned char*)((char*)p + 0x85c) = 7;
        } else {
            *(unsigned char*)((char*)p + 0x2836) = 1;
            if ((unsigned char)(*(unsigned char*)(*(char**)((char*)p + 0x278) + 0x58) ^ 1)) {
                *(unsigned char*)((char*)p + 0x7e8) = 0;
                *(unsigned char*)((char*)p + 0x2835) = 0;
                *(unsigned int*)((char*)lbl_802BB0FC + 0x44) = 5;
                *(unsigned char*)((char*)p + 0x85c) = 7;
            } else {
                *(unsigned char*)((char*)p + 0x7e8) = 0;
                *(unsigned char*)((char*)p + 0x85c) = 2;
                *(unsigned int*)((char*)lbl_802BB0FC + 0x44) = 4;
            }
        }
    }
}

extern void* lbl_80287888[];
extern "C" void* fn_80094AFC(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80287888;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8027EC78;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void fn_800B51F8(void* p);
extern "C" void fn_8010B5B4(void* p);
extern "C" void fn_80094B58(u8* p) {
    if (*(void**)(p + 0x270) != nullptr) {
        fn_800B51F8(*(void**)(p + 0x270));
    }
    fn_800C55B8(*(void**)(p + 0x284), (*(u8**)(p + 0x270))[0x3a2]);
    switch ((*(u8**)(p + 0x270))[0x3a1]) {
    case 2:
        if (*(u32*)(lbl_802B7CA0 + 0x3f4) & 1) {
            p[0x7e8] = 0;
            p[0x85c] = 3;
            *(u32*)(lbl_802BB0FC + 0x44) = 6;
        } else {
            p[0x7e8] = 0;
            *(u32*)(lbl_802BB0FC + 0x44) = 2;
            p[0x85c] = 7;
        }
        break;
    case 3:
        p[0x7e8] = 0;
        p[0x2835] = (*(u8**)(p + 0x270))[0x386];
        p[0x2836] = 0;
        *(u32*)(lbl_802BB0FC + 0x44) = 5;
        p[0x85c] = 7;
        break;
    case 4:
        fn_8010B5B4(*(void**)(p + 0x29c));
        p[0x7e8] = 2;
        break;
    case 1:
        p[0x7e8] = 0;
        p[0x85c] = 7;
        *(u32*)(lbl_802BB0FC + 0x44) = 7;
        break;
    }
}

extern StateFn_8009287C lbl_80286054[];
extern "C" void fn_80094C90(Obj_8009287C* param_1) {
    (param_1->*lbl_80286054[param_1->state])();
}

extern "C" void fn_80094CC8(char* param_1) {
    if (fn_8010B734(*(void**)(param_1 + 0x29c)) == 1) {
        fn_800C55B8(*(void**)(param_1 + 0x284), *(*(u8**)(param_1 + 0x29c) + 0x9d));
        param_1[0x7e8] = 3;
    }
}

extern "C" void fn_80094D1C(char* param_1) {
    fn_8010BAA0(*(void**)(param_1 + 0x29c));
    fn_800C55B8(*(void**)(param_1 + 0x284), *(*(u8**)(param_1 + 0x29c) + 0x9d));
    if (*(*(u8**)(param_1 + 0x29c) + 0x9c) == 1) {
        param_1[0x7e8] = 4;
    }
}

extern "C" void fn_80094D74(char* param_1) {
    if (fn_8010B8D4(*(void**)(param_1 + 0x29c)) == 1) {
        char* p = *(char**)(param_1 + 0x270);
        p[0x3a1] = 0;
        *(s32*)(p + 0x378) = 9;
        param_1[0x7e8] = 1;
    }
}

extern StateFn_8009287C lbl_802860CC[];
extern "C" void fn_80094DCC(Obj_8009287C* param_1) {
    (param_1->*lbl_802860CC[param_1->state])();
}

extern "C" void fn_80094E04(u8* p) {
    void** o;
    if (*(void**)(p + 0x274) == 0) {
        o = (void**)fn_8015A90C(0x52c);
        if (o != 0) {
            o[0] = lbl_80286A98;
            o[2] = lbl_8027EC78;
            o[2] = lbl_8028E870;
            o[4] = lbl_8027EC78;
            o[4] = lbl_8028E870;
            o[6] = lbl_8027EC78;
            o[6] = lbl_8028E870;
            o[8] = lbl_8027EC78;
            o[8] = lbl_8028E870;
            o[10] = lbl_8027EC78;
            o[10] = lbl_8028E870;
            o[12] = lbl_8027EC78;
            o[12] = lbl_8028E870;
            o[14] = lbl_8027EC78;
            o[14] = lbl_8028E870;
            o[16] = lbl_8027EC78;
            o[16] = lbl_8028E870;
            o[18] = lbl_8027EC78;
            o[18] = lbl_8028E870;
            o[20] = lbl_8027EC78;
            o[20] = lbl_8028E870;
            o[22] = lbl_8027EC78;
            o[22] = lbl_8028E870;
        }
        *(void***)(p + 0x274) = o;
        *(void**)(*(u8**)(p + 0x274) + 0x60) = *(void**)(p + 0x260);
        (*(u8**)(p + 0x274))[0x52a] = p[0x2835];
        fn_800F4C70(*(void**)(p + 0x274));
    }
    p[0x7e8] = 1;
}

extern void* lbl_8028E870[];
extern "C" void* fn_80094EE8(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8028E870;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8027EC78;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void fn_80094F44(char* param_1) {
    if (fn_800FFBBC(*(void**)(param_1 + 0x274)) == 1) {
        param_1[0x7e8] = 2;
        fn_800C55B8(*(void**)(param_1 + 0x284), *(*(u8**)(param_1 + 0x274) + 0xf2));
    }
}

extern "C" void fn_80094F98(char* param_1) {
    if (*(void**)(param_1 + 0x274) != 0) {
        fn_800FFBCC(*(void**)(param_1 + 0x274));
    }
    fn_800C55B8(*(void**)(param_1 + 0x284), *(*(u8**)(param_1 + 0x274) + 0xf2));
    if (*(*(u8**)(param_1 + 0x274) + 0xf1) == 1) {
        param_1[0x7e8] = 3;
    }
}

extern "C" void fn_80094FF8(char* param_1) {
    if (fn_800FFBC4(*(void**)(param_1 + 0x274)) == 1) {
        fn_80109960(*(void**)(param_1 + 0x274));
        DtorVObj_800A0008* o = *(DtorVObj_800A0008**)(param_1 + 0x274);
        if (o != 0) {
            o->Destroy(1);
        }
        *(void**)(param_1 + 0x274) = 0;
        param_1[0x7e8] = 0;
        param_1[0x85c] = 2;
        *(s32*)(lbl_802BB0FC + 0x44) = 4;
    }
}

extern "C" void fn_80095080(void) {}

extern StateFn_8009287C lbl_80286144[];
extern "C" void fn_80095084(Obj_8009287C* param_1) {
    (param_1->*lbl_80286144[param_1->state])();
}

extern "C" void fn_800950BC(char* param_1) {
    if (*(void**)(param_1 + 0x278) == 0) {
        void** o = (void**)fn_8015A90C(100);
        if (o != 0) {
            o[0] = lbl_802869B4;
            o[1] = lbl_8027EC78;
            o[1] = lbl_8028C578;
        }
        *(void***)(param_1 + 0x278) = o;
        *(void**)(*(char**)(param_1 + 0x278) + 0xc) = *(void**)(param_1 + 0x260);
        *(*(u8**)(param_1 + 0x278) + 0x63) = 1;
        NaviMenuStart_create(*(void**)(param_1 + 0x278));
    } else {
        *(*(u8**)(param_1 + 0x278) + 0x63) = 1;
        NaviMenuStart_reset(*(void**)(param_1 + 0x278));
    }
    param_1[0x85c] = 4;
    param_1[0x7e8] = 1;
}

extern "C" void fn_8009516C(char* param_1) {
    if (fn_800F39B4(*(void**)(param_1 + 0x278)) == 1) {
        param_1[0x7e8] = 2;
        fn_800C55B8(*(void**)(param_1 + 0x284), *(*(u8**)(param_1 + 0x278) + 0x62));
    }
}

extern "C" void fn_800951C0(char* param_1) {
    if (*(void**)(param_1 + 0x278) != 0) {
        fn_800F3D84(*(void**)(param_1 + 0x278));
    }
    fn_800C55B8(*(void**)(param_1 + 0x284), *(*(u8**)(param_1 + 0x278) + 0x62));
    if (*(*(u8**)(param_1 + 0x278) + 0x61) != 0) {
        param_1[0x7e8] = 3;
    }
}

extern "C" void* fn_800954A8(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80283F48;
        if ((s32)ptr + (unsigned)0x4 != 0) {
            ((void**)(ptr))[1] = lbl_8028C578;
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

extern "C" void* fn_8009551C(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80288EDC;
        if ((s32)ptr + (unsigned)0x8 != 0) {
            ((void**)(ptr))[2] = lbl_80288520;
            if ((s32)ptr + 0x8 != 0) {
                ((void**)((unsigned)ptr))[2] = lbl_8027EC78;
            }
        }
        if (0 < param_2) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern void* lbl_80283F48[];
extern "C" void* fn_80095590(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80283F48;
        if ((s32)ptr + (unsigned)0x4 != 0) {
            ((void**)(ptr))[1] = lbl_80287ADC;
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

extern "C" void fn_80095604(void* ptr) {
    if (((u8*)ptr)[0x85d] != 0) {
        ((u8*)ptr)[0x85d]--;
        return;
    }
    ((u8*)ptr)[0x7e8] = 0;
}

extern StateFn_8009287C lbl_802861BC[];
extern "C" void fn_80095628(Obj_8009287C* param_1) {
    (param_1->*lbl_802861BC[param_1->state])();
}

extern void* lbl_80286A64[];
extern "C" void fn_800D36D0(void*);
extern "C" void fn_80095660(u8* p) {
    fn_800C5548(*(void**)(p + 0x284));
    if (*(void**)(p + 0x28c) == nullptr) {
        void** o = (void**)::operator new(0x13c);
        if (o != nullptr) {
            o[0] = lbl_80286A64;
            o[1] = lbl_8027EC78;
            o[1] = lbl_80289A14;
        }
        *(void***)(p + 0x28c) = o;
        *(void**)(*(u8**)(p + 0x28c) + 0xc) = *(void**)(p + 0x260);
        fn_800D36D0(*(void**)(p + 0x28c));
        *(void**)(*(u8**)(p + 0x28c) + 0x14) = *(void**)(p + 0x288);
        *(void**)(*(u8**)(p + 0x28c) + 0x18) = *(void**)(p + 0x284);
        u8* dst = *(u8**)(p + 0x28c);
        for (int i = 0; i < 4; i++) {
            *(u32*)(dst + 0xfc + i * 4) = *(u32*)(p + 0x368 + i * 4);
            dst[0x10c + i] = p[0x398 + i];
            *(f32*)(dst + 0x110 + i * 4) = *(f32*)(p + 0x378 + i * 4);
            *(f32*)(dst + 0x120 + i * 4) = *(f32*)(p + 0x388 + i * 4);
        }
    }
    if (p[0x7ea] == 0) {
        p[0x7ea] = 1;
    }
    if (p[0x7eb] == 0) {
        p[0x7eb] = 1;
    }
    p[0x7ec] = 0;
    p[0x7e8] = 1;
}

extern void* lbl_80289A14[];
extern "C" void* fn_800957BC(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80289A14;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8027EC78;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" u8 fn_800D4EE4(void*);
extern void* lbl_80285490[];
extern void* lbl_802FD168[2];
#pragma push
#pragma use_lmw_stmw off
extern "C" void fn_80095818(u8* p) {
    if (fn_800D4EE4(*(void**)(p + 0x28C)) == 1) {
        (*(VObj_8009C2BC**)(p + 0x6CC))->changeTexture(fn_800A1748(p, lbl_80285490[((u8*)lbl_802B7CA0)[0x1419]]), 0);
        s32& frame = *(s32*)(p + 0x5B0);
        frame = 0;
        for (int i = 0; i < 4; i++)
            ((NaviAnmBase**)(p + 0x59C))[i]->setFrame(frame);
        for (int i = 0; i < 4; i++)
            p[0x5B8 + i] = 0;
        fn_8017A4F8(*(void**)(p + 0x248));
        for (int i = 0; i < 4; i++) {
            p[0x874] = 1;
            (*(VObj_8009C2BC**)(p + i * 4 + 0x39C))->v23(0);
            if (*(u32*)(lbl_802B7CA0 + 0x3440) & (1 << i))
                (*(VObj_8009C2BC**)(p + i * 4 + 0x58C))->changeTexture(fn_800A1748(p, lbl_802FD168[p[0x874]]), 0);
        }
        p[0x7E8] = 2;
    }
}
#pragma pop

extern "C" int fn_80095E00(u8* p, u8* c) {
    u8 a, b;
    a = c[0];
    b = c[1];
    p[0x148] = a;
    a = c[2];
    p[0x149] = b;
    b = c[3];
    p[0x14a] = a;
    p[0x14b] = b;
    return 1;
}

extern "C" void fn_80095E28(u8* p) {
    s32 done[4];
    for (int i = 0; i < 4; i++) {
        if ((p + i)[0x491] != 0) {
            if ((p + i)[0x491] == 1) {
                done[i] = fn_800A15D8(p, i, (p + i)[0x495], lbl_80300AF0, lbl_80300AF0, *(u8*)(lbl_802C545C + 0x4c), lbl_80300AF8, lbl_80300AF0, 0, 2);
            } else {
                done[i] = fn_800A15D8(p, i, (p + i)[0x495], lbl_80300AF0, lbl_80300AF0, *(u8*)(lbl_802C545C + 0x4c), lbl_80300AF0, lbl_80300AF8, 0, 2);
            }
            (p + i)[0x495]++;
            if (done[i] == 1) {
                if ((p + i)[0x491] == 1) {
                    (p + i)[0x499] = 1;
                } else {
                    (p + i)[0x499] = 0;
                }
                (p + i)[0x495] = 0;
                (p + i)[0x491] = 0;
            }
        }
    }
}

extern "C" u8 fn_800D4FCC(void* p);
extern "C" void fn_800D6C70(void* p);
extern "C" void fn_800C57A8(void* p);
extern "C" void fn_80095F38(u8* p) {
    if (fn_800D4FCC(*(void**)(p + 0x28c)) == 1) {
        if (*(void**)(p + 0x28c) != 0) {
            fn_800D6C70(*(void**)(p + 0x28c));
            DtorVObj_800A0008* o = *(DtorVObj_800A0008**)(p + 0x28c);
            if (o != 0) {
                o->Destroy(1);
            }
            *(void**)(p + 0x28c) = 0;
        }
        if (*(void**)(p + 0x284) != 0) {
            fn_800C57A8(*(void**)(p + 0x284));
            DtorVObj_800A0008* o = *(DtorVObj_800A0008**)(p + 0x284);
            if (o != 0) {
                o->Destroy(1);
            }
            *(void**)(p + 0x284) = 0;
        }
        p[0x7e8] = 4;
    }
}

extern "C" void fn_80095FEC(void) {}

extern "C" void fn_80096324(u8* p) {
    struct Pane {
        virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
        virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
        virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
        virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
        virtual void v20(); virtual void v21();
        virtual void setAnimationTransform(void*);
        virtual void setAnimationColor(void*);
        u8 pad[0xac];
        u8 visible;
        void hide() { visible = 0; }
    };

    struct Obj {
        u8 pad0[0x248];
        void* screen;
        u8 pad1[0x39c - 0x24c];
        Pane* panes39c[4];
        u8 pad2[0x3ec - 0x3ac];
        Pane* panes3ec[4];
        u8 pad3[0x58c - 0x3fc];
        Pane* panes58c[4];
        NaviAnmBase* anms[5];
        s32 frame0;
        s32 frame1;
        u8 pad4[0x5bc - 0x5b8];
        u8 flag5bc;
        u8 pad5[0x7fc - 0x5bd];
        u8 flag7fc;
    };

    Obj* obj = (Obj*)p;
    obj->flag7fc = 0;
    obj->frame0 = 0;
    obj->frame1 = 0;

    for (int i = 0; i < 4; i++) {
        obj->anms[i]->setFrame(obj->frame0);
    }
    obj->anms[4]->setFrame(obj->frame1);

    fn_8017A4F8(obj->screen);

    for (int i = 0; i < 4; i++) {
        obj->panes39c[i]->setAnimationColor(0);
        obj->panes58c[i]->setAnimationTransform(0);
        obj->panes58c[i]->hide();
        obj->panes3ec[i]->hide();
    }

    obj->flag5bc = 0;
}

extern void* lbl_8028B750[];
extern "C" void* fn_8009672C(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8028B750;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8027EC78;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void fn_80096788(char* param_1) {
    fn_800E29CC(*(void**)(param_1 + 0x290));
    fn_800C55B8(*(void**)(param_1 + 0x284), *(*(u8**)(param_1 + 0x290) + 0xb11));
    if (*(*(u8**)(param_1 + 0x290) + 0xb10) != 0) {
        param_1[0x2a4] = 1;
    }
}

extern "C" void fn_800967E0(void) {}

extern StateFn_8009287C lbl_802862A8[];
extern "C" void fn_800967E4(Obj_8009287C* param_1) {
    (param_1->*lbl_802862A8[param_1->state])();
}

extern "C" void fn_800EDC04(void*);
extern "C" void fn_800BE1CC(void*);
extern "C" void fn_800C5444(void*, int);
extern "C" void fn_8009681C(u8* p) {
    struct VDel { virtual ~VDel(); };
    if (*(void**)(p + 0x290)) {
        fn_800EDC04(*(void**)(p + 0x290));
        delete *(VDel**)(p + 0x290);
        *(void**)(p + 0x290) = 0;
    }
    for (int i = 0; i < 8; ++i)
        ((void**)(p + 0x348))[i] = 0;

    if (*(void**)(p + 0x294) == 0) {
        void** o = (void**)::operator new(0x268);
        if (o != 0) {
            o[0] = lbl_80286B04;
            o[2] = lbl_8027EC78;
            o[2] = lbl_802880BC;
            o[4] = lbl_8027EC78;
            o[4] = lbl_802880BC;
            o[6] = lbl_8027EC78;
            o[6] = lbl_802880BC;
            o[8] = lbl_8027EC78;
            o[8] = lbl_802880BC;
        }
        *(void***)(p + 0x294) = o;
        *(u32*)(*(u8**)(p + 0x294) + 0x28) = *(u32*)(p + 0x260);
        (*(u8**)(p + 0x294))[0x223] = p[0x86c];
        fn_800BE1CC(*(void**)(p + 0x294));
    }
    fn_800C5548(*(void**)(p + 0x284));
    fn_800C5444(*(void**)(p + 0x284), 1);
    fn_800C55B8(*(void**)(p + 0x284), (*(u8**)(p + 0x294))[0x222]);
    p[0x85c] = 6;
    p[0x7e8] = 1;
}

extern void* lbl_802880BC[];
extern "C" void* fn_80096950(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_802880BC;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8027EC78;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void fn_800969AC(u8* p) {
    fn_800C1278(*(void**)(p + 0x294));
    fn_800C55B8(*(void**)(p + 0x284), ((u8*)*(void**)(p + 0x294))[0x222]);
    if (((u8*)*(void**)(p + 0x294))[0x21d] != 0) {
        fn_800C3EE8();
        DtorVObj_800A0008* o = *(DtorVObj_800A0008**)(p + 0x294);
        if (o != 0) {
            o->Destroy(1);
        }
        *(void**)(p + 0x294) = 0;
        p[0x7e8] = 2;
        p[0x85c] = 7;
    }
}

extern "C" void fn_80096A38(void) {}

extern "C" void fn_80096A3C(NaviState_8009E6F0* p) {
    (p->*lbl_802862F0[((u8*)p)[0x2a6]])();
}

extern "C" void fn_80096A74(u8* p) {
    if (*(void**)(p + 0x2a0) == 0) {
        void** o = (void**)fn_8015A90C(0x120);
        if (o != 0) {
            o[0] = lbl_80286B1C;
            o[2] = lbl_8027EC78;
            o[2] = lbl_8028F164;
        }
        *(void***)(p + 0x2a0) = o;
        *(void**)(*(u8**)(p + 0x2a0) + 0x10) = *(void**)(p + 0x260);
        fn_8011093C(*(void**)(p + 0x2a0));
    }
    p[0x2a6] = 1;
}

extern void* lbl_8028F164[];
extern "C" void* fn_80096AFC(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8028F164;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8027EC78;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void fn_80111170(u8* p);
extern "C" void fn_80096B58(u8* p) {
    fn_80111170(*(u8**)(p + 0x2a0));
    if (*(u8*)(*(u8**)(p + 0x2a0) + 0x11e)) {
        *(s32*)(lbl_802BB0FC + 0x44) = 0x13;
        *(u8*)(p + 0x2a6) = 2;
    }
}

extern "C" void fn_80096BB0(void) {}

extern "C" void fn_80096BB4(u8* p) {
    (((NaviState_8008DC60*)p)->*lbl_8028635C[p[0x2a5]])();
    void* v = *(void**)(p + 0x280);
    if (v != 0) {
        fn_800CAB58(v);
    }
}

extern void* lbl_80286AE8[];
extern "C" void fn_800C5DA4(void*);
extern "C" void dFileError_createScreen(void*);
extern "C" void fn_80058A28(int);
extern "C" void fn_8002F72C();
extern "C" void fn_80096C08(u8* p) {
    struct VDel { virtual ~VDel(); };
    if (*(void**)(p + 0x290)) {
        fn_800EDC04(*(void**)(p + 0x290));
        delete *(VDel**)(p + 0x290);
        *(void**)(p + 0x290) = 0;
    }
    if (!*(void**)(p + 0x27c)) {
        void** o = (void**)::operator new(0x98);
        if (o) {
            o[0] = lbl_80286AE8;
            o[1] = lbl_8027EC78;
            o[1] = lbl_802886F8;
        }
        *(void***)(p + 0x27c) = o;
        (*(void***)(p + 0x27c))[3] = *(void**)(p + 0x260);
        fn_800C5DA4(*(void**)(p + 0x27c));
        (*(void***)(p + 0x27c))[0x24] = p + 0x883;
    } else {
        fn_800C6CA4(*(void**)(p + 0x27c));
    }
    if (!*(void**)(p + 0x280)) {
        void** o = (void**)::operator new(0x168);
        if (o) {
            o[0] = lbl_80286B38;
            o[2] = lbl_8027EC78;
            o[2] = lbl_80288854;
        }
        *(void***)(p + 0x280) = o;
        (*(void***)(p + 0x280))[4] = *(void**)(p + 0x260);
        dFileError_createScreen(*(void**)(p + 0x280));
    }
    fn_800C5548(*(void**)(p + 0x284));
    fn_800C5444(*(void**)(p + 0x284), 0);
    fn_80058A28(0x9A);
    fn_80058A28(0x9C);
    fn_80058A28(0xAD);
    fn_80058A28(0xAB);
    fn_80058A28(0xAE);
    fn_80058A28(0xAC);
    fn_80058A28(0xEF);
    fn_8002F72C();
    p[0x85c] = 5;
    p[0x2a5] = 2;
}

extern void* lbl_802886F8[];
extern "C" void* fn_80096D8C(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_802886F8;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8027EC78;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void fn_80096DE8(u8* p) {
    if (fn_80096F0C(p) == 1) {
        if (fn_800C6E38(*(void**)(p + 0x27c)) == 1) {
            fn_800C55B8(*(void**)(p + 0x284), *(*(u8**)(p + 0x27c) + 0x8d));
            p[0x2a5] = 3;
        }
    }
}

extern "C" void fn_800C719C(void* p);
extern "C" void fn_80096E48(char* param_1) {
    fn_800C719C(*(void**)(param_1 + 0x27c));
    fn_800C55B8(*(void**)(param_1 + 0x284), *(*(u8**)(param_1 + 0x27c) + 0x8d));
    if (*(*(u8**)(param_1 + 0x27c) + 0x8c) != 0) {
        param_1[0x2a5] = 4;
    }
}

extern "C" void fn_80096EA0(u8* p) {
    if (fn_800C6FD4(*(void**)(p + 0x27c))) {
        switch (*(*(u8**)(p + 0x27c) + 0x8c)) {
            case 2:
                p[0x282f] = 1;
                p[0x282c] = 0;
                p[0x85c] = 0;
                p[0x2a5] = 1;
                break;
            default:
                break;
        }
    }
}

extern "C" void fn_80096F08(void) {}

extern "C" s32 fn_80058A88(s32);
extern "C" s32 fn_80096F0C(void* p) {
    s32 ret = 0;
    if (fn_80058A88(0x9a) != 0 &&
        fn_80058A88(0x9c) != 0 &&
        fn_80058A88(0xad) != 0 &&
        fn_80058A88(0xab) != 0 &&
        fn_80058A88(0xae) != 0 &&
        fn_80058A88(0xac) != 0 &&
        fn_80058A88(0xef) != 0 &&
        fn_80058A88(0x4f) != 0 &&
        fn_80058A88(0x50) != 0 &&
        fn_80058A88(0x51) != 0 &&
        fn_80058A88(0x52) != 0 &&
        fn_80058A88(0x53) != 0 &&
        fn_80058A88(0x54) != 0 &&
        fn_80058A88(0x55) != 0 &&
        fn_80058A88(0x56) != 0) {
        ret = 1;
    }
    return ret;
}

extern "C" void fn_8009702C(NaviState_8009E6F0* p) {
    (p->*lbl_802863BC[((u8*)p)[0x86d]])();
}

extern "C" void fn_80097064(u8* p) {
    if (*(void**)(p + 0x298) == 0) {
        void** o = (void**)fn_8015A90C(0x30);
        if (o != 0) {
            o[0] = lbl_8028699C;
            o[2] = lbl_8027EC78;
            o[2] = lbl_80288988;
        }
        *(void***)(p + 0x298) = o;
        *(void**)(*(u8**)(p + 0x298) + 0x10) = *(void**)(p + 0x260);
        fn_800CBB28(*(void**)(p + 0x298));
    }
    fn_800EF4D0(*(void**)(p + 0x288), 2);
    p[0x86d] = 1;
}

extern void* lbl_80288988[];
extern "C" void* fn_800970F8(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80288988;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8027EC78;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void fn_800CBF78(void* p);
extern "C" void fn_80097154(u8* self) {
    void* p = *(void**)(self + 0x298);
    if (p != NULL) {
        fn_800CBF78(p);
    }
}

extern "C" void fn_80097180(void* self) {
    u8* p = (u8*)self;
    f32 rate = fn_800A1774(p, ((u8*)lbl_802C545C)[0x26], p[0x7b6], 2);
    (*(Pane_800A1488**)(p + 0x2ec))->setAlpha(p[0x2f0] * rate);
    (*(Pane_800A1488**)(p + 0x308))->setAlpha(p[0x31c] * rate);
    (*(Pane_800A1488**)(p + 0x2c0))->setAlpha(p[0x2c4] * rate);
    if (p[0x7b6] != 0) {
        p[0x7b6]--;
    } else {
        (*(Pane_800A1488**)(p + 0x6c4))->setAlpha(0);
        (*(Pane_800A1488**)(p + 0x6cc))->setAlpha(0);
        p[0x79d] = 2;
    }
}

extern "C" void fn_80097EB0(u8* p, s32 idx, s16 x, s16 y);
extern "C" void fn_80097DE8(u8* p) {
    s32 i;
    char* tbl = lbl_802BB0FC;
    u8* self = p;
    if (*(s32*)(tbl + 0x44) != 0xa) {
        for (i = 0; i < 0xa; i++) {
            char* e = tbl + (i % 10) * 0xc;
            u16* flag = (u16*)(e + 0x2dc);
            if (*flag & 2) {
                *flag = *flag & ~2;
                if (*(u8*)(e + 0x2de) >= *(s32*)(tbl + 0x3f0)) {
                    fn_80097EB0(self, i, *(s16*)(e + 0x2d8), *(s16*)(e + 0x2da));
                }
            }
        }
    }
}

extern "C" void fn_80097EB0(u8* p, s32 idx, s16 x, s16 y) {
    struct Pane {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6();
        virtual void setAlpha(u8 alpha);
    };
    s16 pos[2];
    pos[0] = x;
    pos[1] = y;
    if (fn_8009D0D8(pos) != 0) {
        u8* slot = p;
        slot += idx * 4;
        Pane* pane = *(Pane**)(slot + 0x64c);
        if (((u8*)pane)[0xb2] != 0x78) {
            pane->setAlpha(0x78);
        }
    } else {
        u8* slot = p;
        slot += idx * 4;
        Pane* pane = *(Pane**)(slot + 0x64c);
        if (((u8*)pane)[0xb2] != 0xff) {
            pane->setAlpha(0xff);
        }
    }
    idx *= 0xc;
    pos[0] -= 0xe00;
    pos[1] -= 0x2c00;
    *(s16*)(lbl_802BB0FC + idx + 0x2d4) = pos[0];
    *(s16*)(lbl_802BB0FC + idx + 0x2d6) = pos[1];
}

extern "C" void fn_80098354(char* param_1) {
    if (*(void**)(param_1 + 0xec) != nullptr) {
        VObj_80098354* obj = (VObj_80098354*)param_1;
        obj->v15(*(f32*)(param_1 + 0xd4), *(f32*)(param_1 + 0xd8));
    }
}

extern "C" void fn_80098394(char* param_1, f32 param_2, f32 param_3) {
    VObj_80098354* obj = (VObj_80098354*)param_1;
    obj->v16(param_2, param_3, -*(f32*)(param_1 + 0x20), -*(f32*)(param_1 + 0x24));
}

extern "C" void fn_80098908(u8* p) {
    p[0x7b4] = 0;
    p[0x7b5] = 0;
}

extern "C" void fn_80098918(char* param_1) {
    if (*(s32*)(lbl_802BB0FC + 0x44) == 0xc && *(u8*)(param_1 + 0x7b2) == 0) {
        char* p = lbl_802C545C;
        f32 t = fn_800A1774(param_1, *(u8*)(p + 0x2c), *(u8*)(param_1 + 0x7b4), 2);
        if (*(u8*)(param_1 + 0x7b5) == 0) {
            t = lbl_80300B20 - t;
        }
        VObj_80098918* obj = *(VObj_80098918**)(param_1 + 0x2d0);
        f32 a = *(f32*)(lbl_802C545C + 0x34);
        f32 d = *(f32*)(lbl_802C545C + 0x30) - a;
        d *= t;
        f32 v = a + d;
        *(f32*)((char*)obj + 0xcc) = v;
        *(f32*)((char*)obj + 0xd0) = v;
        obj->v9();
        if (*(u8*)(param_1 + 0x7b4) == 0) {
            *(u8*)(param_1 + 0x7b4) = *(u8*)(p + 0x2c);
            *(u8*)(param_1 + 0x7b5) ^= 1;
        } else {
            *(u8*)(param_1 + 0x7b4) -= 1;
        }
    }
}

extern "C" void fn_80098B00(char* param_1, s32 param_2);
extern "C" void fn_80098BD4(u8* param_1, s32 param_2);
extern "C" void fn_80098DE0(u8* param_1, s32 param_2);
extern "C" void fn_80098F68(u8* param_1, s32 param_2);
extern "C" void fn_80099574(u8* param_1, s32 param_2);
extern "C" void fn_800991EC(u8* param_1, s32 param_2);
extern "C" void fn_80099320(u8* param_1, s32 param_2);
extern "C" void fn_8009970C(u8* p, s32 idx);
extern "C" void fn_80099790(u8* param_1, s32 param_2);
extern "C" void fn_8009A394(u8* p);
extern "C" void fn_800989F8(u8* p) {
    for (s32 i = 0; i < 4; i++) {
        if (((1 << i) & *(u8*)(lbl_802BB0FC + 0xec)) == 0) {
            *(u32*)(lbl_802BB0FC + i * 0x4c + 0x1d4) &= ~1;
            u8* pane = *(u8**)(p + i * 4 + 0x61c);
            if (pane[0xb0] != 0) {
                pane[0xb0] = 0;
            }
        } else {
            fn_80098B00((char*)p, i);
            fn_80098BD4(p, i);
            fn_80098DE0(p, i);
            fn_80098F68(p, i);
            fn_80099574(p, i);
            fn_800991EC(p, i);
            fn_80099320(p, i);
            fn_8009970C(p, i);
            fn_80099790(p, i);
        }
    }
    fn_8009A394(p);
}

extern "C" void fn_80098B00(char* param_1, s32 param_2) {
    if (*(u8*)(param_1 + 0x719) != 0 && ((u16*)((char*)lbl_802BB0FC + 0xe4))[param_2] == 0x253 && *(u8*)(param_1 + 0x71a) == 0) {
        char* p = lbl_802C545C;
        *(u8*)(param_1 + 0x71a) = 1;
        char* obj = *(char**)(param_1 + 0x700);
        f32 d = *(f32*)(obj + 0x28) - *(f32*)(obj + 0x20);
        f32 r = fn_80116064(*(f32*)(p + 0x7c));
        f32 t = d * lbl_80300AFC;
        *(f32*)(param_1 + 0x720) = t + r;
        obj = *(char**)(param_1 + 0x700);
        d = *(f32*)(obj + 0x2c) - *(f32*)(obj + 0x24);
        r = fn_80116064(*(f32*)(p + 0x7c));
        t = d * lbl_80300AFC;
        *(f32*)(param_1 + 0x724) = t + r;
    }
}

extern "C" u8 lbl_802FEE43;
extern "C" void fn_80098DE0(u8* p, s32 i) {
    void** pane;
    switch (((u16*)(lbl_802BB0FC + 0xe4))[i]) {
    case 0x231:
        p[0x50c + i] = 1;
        pane = ((void***)(p + 0x62c))[i];
        ((void (*)(void*, void*))(*(void***)pane)[28])(pane, ((void**)(p + 0x4ec))[i]);
        pane = ((void***)(p + 0x63c))[i];
        ((void (*)(void*, void*))(*(void***)pane)[28])(pane, ((void**)(p + 0x4ec))[i]);
        lbl_802FEE43 |= 4;
        *(u32*)(lbl_802BB0FC + i * 0x4c + 0x1d4) |= 2;
        break;
    case 0x232:
        p[0x50c + i] = 0;
        ((int*)(p + 0x4fc))[i] = 0;
        *(f32*)(((u8**)(p + 0x4ec))[i] + 8) = ((int*)(p + 0x4fc))[i];
        fn_8017A4F8(*(void**)(p + 0x250));
        pane = ((void***)(p + 0x62c))[i];
        ((void (*)(void*, void*))(*(void***)pane)[28])(pane, 0);
        pane = ((void***)(p + 0x63c))[i];
        ((void (*)(void*, void*))(*(void***)pane)[28])(pane, 0);
        lbl_802FEE43 |= 4;
        *(u32*)(lbl_802BB0FC + i * 0x4c + 0x1d4) &= ~2;
        break;
    }
}

extern "C" void fn_800991EC(u8* p, s32 idx) {
    char* player = lbl_802BB0FC + idx * 0x4c;
    if (!(*(u32*)(player + 0x1d4) & 2) && *(u16*)(lbl_802BB0FC + idx * 2 + 0xe4) == 0x24b) {
        NaviMapPoint point(*(NaviMapPoint*)(player + 0x1a4));
        fn_8009D0D8(&point.x);
        point.x -= 0xe00;
        point.y -= 0x2c00;
        cXyz pos(fn_8008D5BC(point));
        fn_801C68C8(&pos.x, lbl_802C53CC, &pos.x);
        if (g_dPa_control) {
            dPa_control_set(g_dPa_control, 1, 0x9e, &pos, 0, 0, NAVI_PA_ALPHA_OPAQUE, 0, 0, 0, 0);
        }
        if (g_dPa_control) {
            dPa_control_set(g_dPa_control, 1, 0x9f, &pos, 0, 0, NAVI_PA_ALPHA_OPAQUE, 0, 0, 0, 0);
        }
    }
}

extern "C" void* fn_800A1748(void* self, void* name);
extern "C" char lbl_80284CA8[];
extern "C" void fn_80099574(u8* p, s32 i) {
    char* data = lbl_80284CA8;

    if (((u16*)(lbl_802BB0FC + 0xe4))[i] == 0x25b) {
        void* tex = fn_800A1748(p, data + 0x17b0);
        void* pane = *(void**)(p + i * 4 + 0x62c);
        ((void (*)(void*, void*, int))(*(void***)pane)[68])(pane, tex, 0);
        (p + i)[0x879] = 1;
    }
    if (((u16*)(lbl_802BB0FC + 0xe4))[i] == 0x25e) {
        void** names = (void**)(data + 0xb7c);
        void* tex = fn_800A1748(p, *(names + i));
        void* pane = *(void**)(p + i * 4 + 0x62c);
        ((void (*)(void*, void*, int))(*(void***)pane)[68])(pane, tex, 0);
        (p + i)[0x879] = 1;
    }
    if (((u16*)(lbl_802BB0FC + 0xe4))[i] == 0x25c || ((u16*)(lbl_802BB0FC + 0xe4))[i] == 0x25f) {
        void** names = (void**)(data + 0xadc);
        void* tex = fn_800A1748(p, *(names + i));
        void* pane = *(void**)(p + i * 4 + 0x62c);
        ((void (*)(void*, void*, int))(*(void***)pane)[68])(pane, tex, 0);
        (p + i)[0x879] = 0;
    }
    if ((p + i)[0x879] == 1 && !(u8)lbl_802BB0FC[i * 0x4c + 0x1ed]) {
        void** names = (void**)(data + 0xadc);
        void* tex = fn_800A1748(p, *(names + i));
        void* pane = *(void**)(p + i * 4 + 0x62c);
        ((void (*)(void*, void*, int))(*(void***)pane)[68])(pane, tex, 0);
        (p + i)[0x879] = 0;
    }
}

extern "C" void fn_8009970C(u8* p, s32 idx) {
    if (*(u16*)(lbl_802BB0FC + 0xe4 + idx * 2) == 0x24d && p[0x754] == 0) {
        p[0x754] = 1;
        *(s32*)(p + 0x750) = 0;
        *(s32*)(p + 0x748) = 0;
        *(u8*)(*(u8**)(p + 0x740) + 0xb0) = 1;
        (*(void (**)(void*, void*, s32))(**(u32**)(p + 0x740) + 0x110))(*(void**)(p + 0x740), *(void**)(lbl_802B7CA0 + 0x21dc), 0);
    }
}

extern "C" s32 fn_80099D00(u8*, s32);
extern "C" s32 fn_80099960(u8*, s32);
extern "C" s32 fn_8009A084(u8*, s32);
extern "C" void fn_80099790(u8* p, s32 i) {
    if (p[i + 0x548]) return;
    s32 first = fn_80099D00(p, i);
    s32 second = first | fn_80099960(p, i);
    s32 active = second | fn_8009A084(p, i);
    if (p[i + 0x50c]) active = 0;
    if (active) {
        if (!p[i + 0x4e8]) {
            if (!p[i + 0x4e0]) {
                p[i + 0x4e0] = 1;
                (((VObj_8009C2BC**)(p + 0x62c))[i])->v23(((int*)(p + 0x4a0))[i]);
            }
        } else if (!p[i + 0x4e4]) {
            p[i + 0x4e4] = 1;
            (((VObj_8009C2BC**)(p + 0x62c))[i])->v23(((int*)(p + 0x4b0))[i]);
        }
    } else {
        if (p[i + 0x4e4] == 1) {
            p[i + 0x4e4] = 0;
            ((s32*)(p + 0x4d0))[i] = 0;
            (((VObj_8009C2BC**)(p + 0x62c))[i])->v23(((int*)(p + 0x4a0))[i]);
            ((s32*)(p + 0x4c0))[i] = 0;
            *(f32*)(((u8**)(p + 0x4a0))[i] + 8) = ((s32*)(p + 0x4c0))[i];
        }
        if (p[i + 0x4e0] == 1) {
            p[i + 0x4e0] = 0;
            ((s32*)(p + 0x4c0))[i] = 0;
            *(f32*)(((u8**)(p + 0x4a0))[i] + 8) = ((s32*)(p + 0x4c0))[i];
        }
    }
}

extern "C" void fn_800A1178(void* p, s32 idx);
extern "C" void fn_8009A394(u8* p) {
    u8* q = p;
    s32 i;
    for (i = 0; i < 10; i++) {
        if ((*(u16*)(lbl_802BB0FC + (i % 10) * 12 + 0x2dc) & 1) == 0) {
            if (((u8*)*(void**)(q + 0x64c))[0xb0] != 0) {
                ((u8*)*(void**)(q + 0x64c))[0xb0] = 0;
            }
        } else {
            if (((u8*)*(void**)(q + 0x64c))[0xb0] == 0) {
                ((u8*)*(void**)(q + 0x64c))[0xb0] = 1;
            }
            fn_800A1178(p, i);
        }
        q += 4;
    }
}

extern "C" void* fn_800A1748(void*, void*);
extern "C" void* lbl_802FD160[2];
extern "C" void fn_8009A458(u8* p) {
    u16 state;
    if (*(u32*)(lbl_802BB0FC + 0xf8) & 8) {
        for (int i = 0; i < *(int*)(lbl_802BB0FC + 0x3fc); i++) {
            u8** pane = (u8**)(p + i * 4 + 0x680);
            if (!(*pane)[0xb0])
                (*pane)[0xb0] = 1;
            state = *(u32*)(lbl_802BB0FC + i * 8 + 0x350) & 1;
            if ((int)state != p[i + 0x729]) {
                ((VObj_8009C2BC*)*pane)->changeTexture(fn_800A1748(p, lbl_802FD160[(int)state]), 0);
                p[i + 0x729] = state;
            }
        }
    } else {
        for (int i = 0; i < *(int*)(lbl_802BB0FC + 0x3fc); i++) {
            u8** pane = (u8**)(p + i * 4 + 0x680);
            if ((*pane)[0xb0]) {
                p[i + 0x729] = 0xff;
                (*pane)[0xb0] = 0;
            }
        }
    }
}

extern "C" NaviMapPoint lbl_802FEDC8;
extern "C" void fn_8009AC10(u8* p) {
    if (*(s32*)(lbl_802BB0FC + 0x44) == 12) {
        NaviMapPoint point(lbl_802FEDC8);
        point.x += 0xe00;
        point.y += 0x2c00;
        fn_8009D0D8(&point.x);
        point.x -= 0xe00;
        point.y -= 0x2c00;
        point.x += 8;
        point.y += 12;
        cXyz pos(fn_8008D5BC(point));
        fn_801C68C8(&pos.x, lbl_802C53CC, &pos.x);
        *(s32*)(p + 0x860) = g_dPa_control ? dPa_control_set(g_dPa_control, 1, 0x9b, &pos, 0, 0, NAVI_PA_ALPHA_OPAQUE, 0, 0, 0, 0) : 0;
        *(s32*)(p + 0x864) = g_dPa_control ? dPa_control_set(g_dPa_control, 1, 0x9c, &pos, 0, 0, NAVI_PA_ALPHA_OPAQUE, 0, 0, 0, 0) : 0;
    }
}

extern "C" void fn_8009CCD8();
extern "C" void fn_8009CF80(void* p);
extern "C" void fn_8002F358(void* p, s32 v);
extern "C" void fn_80130974(void* p);
extern "C" void* fn_8015A90C(u32 n);
extern "C" void NaviBingoScreen_create(void* p);
extern "C" void NaviQuizScreen_create(void* p);
extern "C" void* lbl_80285698[];
extern "C" void* lbl_80285708[];
extern "C" void* lbl_80286980[];
extern "C" void* lbl_80288AB4[];
extern "C" void* lbl_8027EC78[];
extern "C" void fn_8009AD78(u8* p) {
    u8* q = p;
    s32 i = 0;
    do {
        if (*(void**)(q + 0x860) != 0) {
            fn_80130974(*(void**)(q + 0x860));
            u8* r = *(u8**)(q + 0x860);
            *(u32*)(r + 0xf4) |= 1;
            *(u32*)(r + 0x24) = 1;
            *(void**)(q + 0x860) = 0;
        }
        i++;
        q += 4;
    } while (i < 2);
}

extern "C" s32 fn_8009B574(void);
extern "C" s32 fn_8009B220(void* p);
extern "C" s32 fn_8009B8B4(void* p);
extern "C" void fn_8009B154(u8* p) {
    s32 a = fn_8009B574();
    s32 b = fn_8009B220(p);
    a = b | a;
    unsigned c = fn_8009B8B4(p);
    if ((c | a) != 0) {
        if (p[0x718] == 0) {
            void* obj = *(void**)(p + 0x700);
            ((void (*)(void*, void*))(*(void***)obj)[25])(obj, *(void**)(p + 0x710));
            *(s32*)(p + 0x714) = 0;
            p[0x718] = 1;
        }
    } else {
        if (p[0x718] == 1) {
            *(s32*)(p + 0x714) = 0;
            *(f32*)(*(u8**)(p + 0x710) + 8) = (f32)*(s32*)(p + 0x714);
            p[0x718] = 0;
        }
    }
}

// A screen position.
typedef NaviMapPoint NaviPos;
extern "C" NaviPos fn_800A1B2C(NaviPos pos);
extern "C" u8 lbl_802FEE3C;
extern "C" f32 lbl_80300AFC;
extern "C" void fn_8009BB68(u8* p) {
    if (lbl_802FEE3C && !p[0x728]) {
        p[0x728] = 1;
        (*(u8**)(p + 0x6d8))[0xb0] = 1;
        NaviPos src;
        src.x = 760;
        src.y = 1152;
        NaviPos pos = fn_800A1B2C(src);
        s32 x = pos.x;
        s32 y = pos.y;
        J2DPicture* pane = *(J2DPicture**)(p + 0x6d8);
        x -= (s32)(pane->getWidth() / 2.0f);
        y -= (s32)(pane->getHeight() / 2.0f);
        pane->move((s16)x, (s16)y);
    }
    if (p[0x728]) {
        *(f32*)(p + 0x6e4) += *(f32*)(lbl_802C545C + 0x80);
        fn_80177C20(*(void**)(p + 0x6d8), *(f32*)(p + 0x6e4));
        if (!lbl_802FEE3C) {
            p[0x728] = 0;
            *(f32*)(p + 0x6e4) = 0.0f;
            fn_80177C20(*(void**)(p + 0x6d8), 0.0f);
            (*(u8**)(p + 0x6d8))[0xb0] = 0;
        }
    }
}

extern "C" void fn_8009C1A0(void* p) {
    *(u8*)((u8*)p + 0x7ba) = ((u8*)lbl_802C545C)[0x39];
    *(u8*)((u8*)p + 0x7bb) = 0;
}

extern "C" void fn_8009C1BC(u8* p) {
    if (p[0x7bc] != 0) {
        u8* q = (u8*)lbl_802C545C;
        f32 t = fn_800A1774(p, q[0x39], p[0x7ba], 2);
        if (p[0x7bb] == 0) {
            t = lbl_80300B20 - t;
        }
        s32 idx = *(s32*)(lbl_802BB0FC + 0x3f0) % 10;
        f32 a = *(f32*)(lbl_802C545C + 0x40);
        f32 d = *(f32*)(lbl_802C545C + 0x3c) - a;
        d *= t;
        f32 v = a + d;
        u8* slot = p;
        slot += idx * 4;
        VObj_80098918* obj = *(VObj_80098918**)(slot + 0x64c);
        *(f32*)((char*)obj + 0xcc) = v;
        *(f32*)((char*)obj + 0xd0) = v;
        obj->v9();
        if (p[0x7ba] == 0) {
            p[0x7ba] = q[0x39];
            p[0x7bb] ^= 1;
        } else {
            p[0x7ba] -= 1;
        }
    }
}

extern "C" void fn_8009C2BC(u8* p) {
    if (p[0x7b8] != 0) {
        u8 player = lbl_802FEE42;
        int i;
        s32 no = *(s32*)(lbl_802BB0FC + 0x3f0);
        s32 slot = *(s32*)(lbl_802BB0FC + 0x3f0) % 10;
        for (i = 0; i < 10; i++) {
            u8 owner = *(u8*)(lbl_802BB0FC + (no % 10) * 0xc + 0x2df);
            if (owner == player) {
                (*(VObj_8009C2BC**)(p + slot * 4 + 0x64c))->setColor(NaviColor4(0xff, 0xff, 0x9b, 0xff));
            } else {
                (*(VObj_8009C2BC**)(p + slot * 4 + 0x64c))->setColor(NaviColor4(0xff, 0xff, 0xff, 0xff));
            }
            slot = (slot + 1) % 10;
            no++;
        }
    }
}

extern "C" void fn_8009C6A4(u8* p, u8 v) {
    void* o = *(void**)(p + 0x554);
    ((void (*)(void*, void*, s32))(*(void***)o)[0x114 / 4])(o, ((void**)lbl_80285698)[v / 10], 0);
    o = *(void**)(p + 0x558);
    ((void (*)(void*, void*, s32))(*(void***)o)[0x114 / 4])(o, ((void**)lbl_80285698)[v % 10], 0);
}

extern "C" void fn_8009CC30(u8* p) {
    if (p[0x7b2] != 0) {
        u32 n = *(u16*)(p + 0x7ae);
        if (n != 0) {
            n--;
            *(u16*)(p + 0x7ae) = n;
            if (*(u16*)(p + 0x7ae) == p[0x882]) {
                fn_8002F358(((void**)lbl_80285708)[p[0x7b1] - 1], 0);
            }
        } else {
            p[0x7b4] = 0;
            p[0x7b5] = 0;
            fn_8009CCD8();
            fn_8009CF80(p);
            if (p[0x7b8] != 0) {
                p[0x7bc] = 1;
            }
        }
    }
}

extern "C" void fn_801E41AC(void* dst, void* src, ...);
extern char lbl_80285B84[];
extern "C" void fn_8009CF80(void* p) {
    char name[32];
    if (((u8*)p)[0x7b8] != 0 || ((u8*)lbl_802C545C)[0x1e] == 1) {
        int i;
        s32 idx = *(s32*)(lbl_802BB0FC + 0x3f0) % 10;
        f32 y = 32.0f;
        for (i = 0; i < 5; i++) {
            (*(VObj_8009F478**)((u8*)p + idx * 4 + 0x64c))->v4(y, y);
            fn_801E41AC(name, lbl_80285B84, ((u8*)p)[idx + 0x79e] + 1);
            (*(VObj_8009C2BC**)((u8*)p + idx * 4 + 0x64c))->changeTexture(fn_800A1748(p, name), 0);
            ((u8*)p)[idx + 0x674] = 1;
            fn_800A1178(p, idx);
            y -= 2.8f;
            idx = (idx + 1) % 10;
        }
    }
}

extern f32 lbl_80300B30;
extern "C" char* J2DTextBox_getStringPtr(void*);
extern "C" void NaviMessage_setPicturePanes(void*, void*, void*, void*, void*);
extern "C" void NaviMessage_writeText(void*, char*, int, void*, int, int, int, int);
extern "C" void fn_801E6768(void*, char*);
extern "C" s32 fn_800A1488(void* p, s16 a, u8 b, f32 e, f32 f, f32 g, f32 h, u8 c, s32 d);
// Shows the stamp or the clock ("tokei") of the title and writes its message, with its shadow.
static inline void setTitle_8009D588(u8* p, bool showStamp, bool showTokei, int messageId) {
    J2DPane* stamp = (*(J2DPane**)(p + 0x248))->search(0x7374616d70ULL);
    J2DPane* stampk = (*(J2DPane**)(p + 0x248))->search(0x7374616d706bULL);
    J2DPane* tokei = (*(J2DPane**)(p + 0x248))->search(0x746f6b6569ULL);
    J2DPane* tokeik = (*(J2DPane**)(p + 0x248))->search(0x746f6b65696bULL);
    J2DPane* txt01 = (*(J2DPane**)(p + 0x248))->search(0x7478743031ULL);
    J2DPane* txt02 = (*(J2DPane**)(p + 0x248))->search(0x7478743032ULL);
    stamp->mIsVisible = showStamp;
    stampk->mIsVisible = showStamp;
    tokei->mIsVisible = showTokei;
    tokeik->mIsVisible = showTokei;
    char* str = J2DTextBox_getStringPtr(txt01);
    char* shadowStr = J2DTextBox_getStringPtr(txt02);
    NaviMessage_setPicturePanes(*(void**)(p + 0x260), 0, 0, 0, 0);
    NaviMessage_writeText(*(void**)(p + 0x260), str, 0, txt01, 0, messageId, 0, 0);
    fn_801E6768(shadowStr, str);
}
extern "C" void fn_8017A4F8(void* p);
extern char lbl_801FDAF8[];
extern "C" s32 fn_8009D0D8(s16* param_1) {
    s32 uVar3 = 0;
    u8 mode = *(u8*)(lbl_802B7CA0 + 0x1419);
    if ((u8)lbl_801FDAF8[mode] != 0) {
        s16 sVar1 = param_1[0];
        s32 xHi = sVar1 >> 8;
        s32 yHi = param_1[1] >> 8;
        if (mode == 8) {
            if (xHi == 0xe && yHi == 0x2c) {
                uVar3 = 1;
                param_1[0] = sVar1 + 0x250;
                param_1[1] = param_1[1] + 0x120;
            }
            if (((xHi & 0xfe) == 0x12) && yHi == 0x2c) {
                uVar3 = 1;
                param_1[0] = param_1[0] + -0x1f0;
                param_1[1] = param_1[1] + 0x210;
            }
        } else if (yHi >= 0x31) {
            uVar3 = 1;
            param_1[0] = sVar1 + 0x30;
            param_1[1] = param_1[1] + -0x370;
        }
    }
    return uVar3;
}

extern "C" void fn_8017A4F8(void*);
extern "C" void fn_8009D198(u8* p) {
    struct Slot {
        u8 pad[0x4a0];
        NaviAnmBase* anmA;
        u8 pad1[0xc];
        NaviAnmBase* anmB;
        u8 pad2[0xc];
        s32 frameA;
        u8 pad3[0xc];
        s32 frameB;
        u8 pad4[0x18];
        NaviAnmBase* anmC;
        u8 pad5[0xc];
        s32 frameC;
    };
    Slot* slot = (Slot*)p;
    u8* flags;
    s32 i;
    for (i = 0; i < 4; slot = (Slot*)((u8*)slot + 4), i++) {
        flags = p + i;
        if (flags[0x4e0] != 0) {
            slot->frameA++;
            if (slot->frameA >= slot->anmA->getFrameMax()) {
                slot->frameA -= slot->anmA->getFrameMax();
            }
            slot->anmA->setFrame(slot->frameA);
        }
        if (flags[0x4e4] != 0) {
            slot->frameB++;
            if (slot->frameB >= slot->anmB->getFrameMax()) {
                slot->frameB -= slot->anmB->getFrameMax();
            }
            slot->anmB->setFrame(slot->frameB);
        }
        if (flags[0x50c] != 0) {
            slot->frameC++;
            if (slot->frameC >= slot->anmC->getFrameMax()) {
                slot->frameC -= slot->anmC->getFrameMax();
            }
            slot->anmC->setFrame(slot->frameC);
        }
    }
    fn_8017A4F8(*(void**)(p + 0x250));
}

extern "C" void fn_8009D2F0(u8* p) {
    if (((u8*)lbl_802BB0FC)[0xee] != 0) {
        if (p[0x70c] != 0) {
            *(s32*)(p + 0x708) = *(s32*)(p + 0x708) + 1;
            s16 sVar1 = *(s16*)(*(u8**)(p + 0x704) + 6);
            if (*(s32*)(p + 0x708) >= sVar1) {
                *(s32*)(p + 0x708) = *(s32*)(p + 0x708) - sVar1;
            }
            *(f32*)(*(u8**)(p + 0x704) + 8) = (f32)*(s32*)(p + 0x708);
        }
        if (p[0x718] != 0) {
            *(s32*)(p + 0x714) = *(s32*)(p + 0x714) + 1;
            s16 sVar1 = *(s16*)(*(u8**)(p + 0x710) + 6);
            if (*(s32*)(p + 0x714) >= sVar1) {
                *(s32*)(p + 0x714) = *(s32*)(p + 0x714) - sVar1;
            }
            *(f32*)(*(u8**)(p + 0x710) + 8) = (f32)*(s32*)(p + 0x714);
        }
        fn_8017A4F8(*(void**)(p + 0x250));
    }
}

extern "C" void fn_8009D3E0(u8* p) {
    s16 sVar1;
    s32 n;
    *(s32*)(p + 0x588) = *(s32*)(p + 0x588) + 1;
    sVar1 = *(s16*)(*(u8**)(p + 0x584) + 6);
    n = *(s32*)(p + 0x588);
    if (n >= sVar1) {
        *(s32*)(p + 0x588) = n - sVar1;
    }
    *(f32*)(*(u8**)(p + 0x584) + 8) = (f32)*(s32*)(p + 0x588);
    fn_8017A4F8(*(void**)(p + 0x250));
}

extern "C" void fn_8009D454(u8* p) {
    if (*(s32*)(lbl_802BB0FC + 0x44) == 0xc && p[0x754] != 0) {
        s32 n;
        s32 c;
        u8* a;
        (*(s32*)(p + 0x748))++;
        a = *(u8**)(p + 0x744);
        c = *(s32*)(p + 0x748);
        n = *(s16*)(a + 6);
        if (c >= n) {
            *(s32*)(p + 0x748) = n;
            p[0x754] = 0;
            *(*(u8**)(p + 0x740) + 0xb0) = 0;
        }
        *(f32*)(*(u8**)(p + 0x744) + 8) = *(s32*)(p + 0x748);
        (*(s32*)(p + 0x750))++;
        a = *(u8**)(p + 0x74c);
        c = *(s32*)(p + 0x750);
        n = *(s16*)(a + 6);
        if (c >= n) {
            *(s32*)(p + 0x750) = c - n;
        }
        *(f32*)(*(u8**)(p + 0x74c) + 8) = *(s32*)(p + 0x750);
        fn_8017A4F8(*(void**)(p + 0x250));
    }
}

extern "C" void fn_8009D544(char* p) {
    s8 s = p[0x7e0];
    if (s != -1) {
        fn_801E10DC(p, lbl_802864E4 + s * 12);
    }
}

extern "C" void fn_8009D588(u8* p) {
    setTitle_8009D588(p, true, false, 0x2b5);
    (*(J2DPane**)(p + 0x338))->show();
    *(s16*)(p + 0x7fa) = 0;
    if (p[0x7eb] != 0) {
        *(f32*)(p + 0x7e4) = *(f32*)(lbl_802C545C + 0x70);
    } else {
        *(f32*)(p + 0x7e4) = *(f32*)(lbl_802C545C + 0x6c);
    }
    fn_800A1488(p, *(s16*)(p + 0x7fa), *(u8*)(lbl_802C545C + 0x64), *(f32*)(lbl_802C545C + 0x68), lbl_80300B30, *(f32*)(p + 0x7e4), *(f32*)(p + 0x7e4), 0, 0);
    p[0x7e0] = 1;
}

extern "C" void fn_8009D784(u8* p) {
    f32 k = lbl_80300B30;
    u8* q = (u8*)lbl_802C545C;
    s32 r = fn_800A1488(p, *(s16*)(p + 0x7fa), q[0x64], *(f32*)(q + 0x68), k, *(f32*)(p + 0x7e4), *(f32*)(p + 0x7e4), 1, 0);
    (*(s16*)(p + 0x7fa))++;
    if (r == 1) {
        *(s16*)(p + 0x7fa) = 0;
        *(s8*)(p + 0x7e0) = -1;
    }
}

extern "C" void fn_8009D7FC(u8* p) {
    f32 k = lbl_80300B30;
    u8* q = (u8*)lbl_802C545C;
    s32 r = fn_800A1488(p, *(s16*)(p + 0x7fa), q[0x64], k, *(f32*)(q + 0x68), *(f32*)(p + 0x7e4), *(f32*)(p + 0x7e4), 0, 1);
    (*(s16*)(p + 0x7fa))++;
    if (r == 1) {
        *(u8*)(*(u8**)(p + 0x338) + 0xb0) = 0;
        *(s16*)(p + 0x7fa) = 0;
        *(s8*)(p + 0x7e0) = -1;
    }
}

extern "C" void fn_8009D87C(u8* p) {
    setTitle_8009D588(p, false, true, 0x2b7);
    (*(J2DPane**)(p + 0x338))->show();
    *(s16*)(p + 0x7fa) = 0;
    fn_800A1488(p, *(s16*)(p + 0x7fa), *(u8*)(lbl_802C545C + 0x64), *(f32*)(lbl_802C545C + 0x68), 0.0f, 0.0f, 0.0f, 0, 0);
    p[0x7e0] = 4;
}

extern "C" void fn_8009DA48(u8* p) {
    s32 i;
    s32 done[4];
    s32 r = fn_800A1488(p, *(s16*)(p + 0x7fa), *(u8*)(lbl_802C545C + 0x64),
                        *(f32*)(lbl_802C545C + 0x68), 0.0f, 0.0f, 0.0f, 1, 0);
    s32 fade = fn_800A1310(p, *(s16*)(p + 0x7fa), *(u8*)(lbl_802C545C + 0x64), 1, 2, 0.0f, 125.0f);
    for (s32 i = 0; i < 4; i++) {
        if (!(*(u32*)(lbl_802B7CA0 + 0x3440) & (1 << i))) {
            done[i] = 1;
        } else {
            done[i] = fn_800A15D8(p, i, *(s16*)(p + 0x7fa), 0.0f, 0.0f,
                                  *(u8*)(lbl_802C545C + 0x4c), 0.0f, *(f32*)(lbl_802C545C + 0x50), 0, 1);
        }
    }
    (*(s16*)(p + 0x7fa))++;
    if (r == 1 && fade == 1 && done[0] == 1 && done[1] == 1 && done[2] == 1 && done[3] == 1) {
        *(s16*)(p + 0x7fa) = 0;
        *(f32*)(p + 0x858) = 130.0f;
        for (i = 0; i < 4; i++) {
            if (*(u32*)(lbl_802B7CA0 + 0x3440) & (1 << i)) {
                fn_800A15D8(p, i, *(s16*)(p + 0x7fa), 0.0f, *(f32*)(p + 0x858),
                            *(u8*)(lbl_802C545C + 0x4c), *(f32*)(lbl_802C545C + 0x50), 0.0f, 0, 0);
            }
        }
        *(s8*)(p + 0x7e0) = -1;
    }
}

#pragma push
#pragma use_lmw_stmw off
extern "C" s32 fn_800A1310(void* self, s16 frame, u8 frameNum, u8 curve, s32 fade, f32 start, f32 end);
extern "C" void fn_8009DBF0(u8* p) {
    s32 done[4];
    s32 r = fn_800A1488(p, *(s16*)(p + 0x7fa), *(u8*)(lbl_802C545C + 0x64),
                        0.0f, *(f32*)(lbl_802C545C + 0x68), 0.0f, 0.0f, 0, 1);
    for (s32 i = 0; i < 4; i++) {
        if (!(*(u32*)(lbl_802B7CA0 + 0x3440) & (1 << i))) {
            done[i] = 1;
        } else {
            done[i] = fn_800A15D8(p, i, *(s16*)(p + 0x7fa), *(f32*)(p + 0x858), *(f32*)(p + 0x858),
                                  *(u8*)(lbl_802C545C + 0x4c), *(f32*)(lbl_802C545C + 0x50), 0.0f, 1, 0);
        }
    }
    (*(s16*)(p + 0x7fa))++;
    if (r == 1 && done[0] == 1 && done[1] == 1 && done[2] == 1 && done[3] == 1) {
        (*(u8**)(p + 0x338))[0xb0] = 0;
        *(s16*)(p + 0x7fa) = 0;
        p[0x7e0] = 7;
    }
}

extern "C" void fn_8009DD20(u8* p) {
    s32 done[4];
    s32 r = fn_800A1488(p, *(s16*)(p + 0x7fa), *(u8*)(lbl_802C545C + 0x64),
                        0.0f, *(f32*)(lbl_802C545C + 0x68), 0.0f, 0.0f, 0, 1);
    s32 fade = fn_800A1310(p, *(s16*)(p + 0x7fa), *(u8*)(lbl_802C545C + 0x64), 1, 2, 125.0f, 0.0f);
    for (s32 i = 0; i < 4; i++) {
        if (!(*(u32*)(lbl_802B7CA0 + 0x3440) & (1 << i))) {
            done[i] = 1;
        } else {
            done[i] = fn_800A15D8(p, i, *(s16*)(p + 0x7fa), 0.0f, 0.0f,
                                  *(u8*)(lbl_802C545C + 0x4c), *(f32*)(lbl_802C545C + 0x50), 0.0f, 1, 0);
        }
    }
    (*(s16*)(p + 0x7fa))++;
    if (r == 1 && fade == 1 && done[0] == 1 && done[1] == 1 && done[2] == 1 && done[3] == 1) {
        (*(u8**)(p + 0x338))[0xb0] = 0;
        *(s16*)(p + 0x7fa) = 0;
        *(s8*)(p + 0x7e0) = -1;
    }
}

#pragma pop

extern "C" void fn_8009DE7C(void* param_1) {
    if (*(s32*)(lbl_802BB0FC + 0x424) == 2) {
        return;
    }
    *((u8*)param_1 + 0x7e0) = 8;
}

extern "C" void fn_8009DE9C(u8* p) {
    s32 done[4];
    s32 r = fn_800A1310(p, *(s16*)(p + 0x7fa), *(u8*)(lbl_802C545C + 0x64), 1, 2, 125.0f, 0.0f);
    for (s32 i = 0; i < 4; i++) {
        if (!(*(u32*)(lbl_802B7CA0 + 0x3440) & (1 << i))) {
            done[i] = 1;
        } else {
            done[i] = fn_800A15D8(p, i, *(s16*)(p + 0x7fa), *(f32*)(p + 0x858), *(f32*)(p + 0x858),
                                  *(u8*)(lbl_802C545C + 0x4c), 0.0f, *(f32*)(lbl_802C545C + 0x50), 0, 1);
        }
    }
    (*(s16*)(p + 0x7fa))++;
    if (r == 1 && done[0] == 1 && done[1] == 1 && done[2] == 1 && done[3] == 1) {
        *(s16*)(p + 0x7fa) = 0;
        *(f32*)(p + 0x858) = 0.0f;
        p[0x85d] = 0x32;
        p[0x7e0] = 9;
    }
}

#pragma push
#pragma use_lmw_stmw off
extern "C" void fn_8009DFCC(u8* p) {
    s32 done[4];
    if (p[0x85d]) {
        p[0x85d]--;
        return;
    }
    for (s32 i = 0; i < 4; i++) {
        if (!(*(u32*)(lbl_802B7CA0 + 0x3440) & (1 << i))) {
            done[i] = 1;
        } else {
            done[i] = fn_800A15D8(p, i, *(s16*)(p + 0x7fa), lbl_80300AF0, lbl_80300AF0,
                                  *(u8*)(lbl_802C545C + 0x4c), *(f32*)(lbl_802C545C + 0x50), lbl_80300AF0, 1, 0);
        }
    }
    (*(s16*)(p + 0x7fa))++;
    if (done[0] == 1 && done[1] == 1 && done[2] == 1 && done[3] == 1) {
        *(s16*)(p + 0x7fa) = 0;
        *(s8*)(p + 0x7e0) = -1;
    }
}

extern u32 lbl_802FEDDC;
extern void* lbl_80285884[];
extern "C" u8 fn_80030638(int);
#pragma push
#pragma use_lmw_stmw off
extern "C" void fn_8009E344(u8* p) {
    if (lbl_802FEDDC & 0x2000) {
        p[0x739] = 1;
        *(u16*)(p + 0x73A) = 1800;
        lbl_802FEDDC &= ~0x2000;
        for (int i = 0; i < 4; i++) {
            if (*(u32*)(lbl_802B7CA0 + 0x3440) & (1 << (u8)i)) {
                p[0x73C + i] = fn_80030638(i);
                (*(u8**)(p + i * 4 + 0x3EC))[0xB0] = 1;
                (*(VObj_8009C2BC**)(p + i * 4 + 0x3EC))->changeTexture(fn_800A1748(p, lbl_80285884[p[0x73C + i]]), 0);
            }
        }
        p[0x5BC] = 1;
    }
    if (p[0x739] == 1) {
        --*(u16*)(p + 0x73A);
        if (*(u16*)(p + 0x73A) == 0) {
            p[0x739] = 0;
            p[0x5BC] = 0;
            for (int i = 0; i < 4; i++) {
                if (*(u32*)(lbl_802B7CA0 + 0x3440) & (1 << (u8)i))
                    (*(u8**)(p + i * 4 + 0x3EC))[0xB0] = 0;
            }
        }
    }
}
#pragma pop

extern u32 lbl_802FF1F8;
extern "C" void fn_800983D0(u8* p);
extern "C" void fn_8009E4E8(u8* p) {
    if (lbl_802FF1F8 & 0x80000) {
        fn_800983D0(p);
        fn_8009C2BC(p);
    }
}

#pragma pop

extern "C" void fn_8009E6F0(NaviState_8009E6F0* p);
extern "C" void fn_8009EBA0(NaviState_8009E6F0* p);
extern "C" void fn_8009F01C(NaviState_8009E6F0* p);
extern "C" void fn_8009F440(NaviState_8009E6F0* p);
extern "C" void fn_8009E640(NaviState_8009E6F0* p) {
    if (!(g_naviRuleFlags & 1)) {
        if (((u8*)p)[0x800] != 0) {
            ((u8*)p)[0x800] = 2;
        } else {
            return;
        }
    }
    if ((g_naviRuleFlags & 2) && ((u8*)p)[0x800] != 0) {
        ((u8*)p)[0x800] = 2;
    }
    switch (lbl_802FEDE4) {
    case 0:
    case 1:
        fn_8009E6F0(p);
        break;
    case 2:
    case 3:
        fn_8009EBA0(p);
        break;
    case 4:
        fn_8009F01C(p);
        break;
    case 5:
        fn_8009F440(p);
        break;
    }
}

extern "C" void fn_8009E6F0(NaviState_8009E6F0* p) {
    (p->*lbl_802865A4[((u8*)p)[0x800]])();
}

extern "C" void fn_8009E960(void) {
}

extern "C" void fn_8009E964(u8* p) {
    void fn_8009CCD8(u8*);
    u16 flags;
    char* e;
    if (p[0x7b8] != 1) {
        p[0x7bc] = 0;
    }
    if (p[0x7fe] != 0) {
        g_naviStampDeleteTossed = 1;
        p[0x7fe] = 0;
    }
    s32 idx = p[0x79c];
    e = lbl_802BB0FC;
    e += (idx % 10) * 12;
    flags = *(u16*)(e += 0x2dc);
    if ((flags & 1) == 0 && p[0x7ff] == 1) {
        *(u16*)e = flags | 1;
    }
    u8* q = p + idx * 4;
    (*(NaviJ2DPictureEx**)(q + 0x64c))->scale(1.0f, 1.0f);
    if (p[0x7b8] != 1) {
        (*(NaviJ2DPictureEx**)(q + 0x64c))->resize(18.0f, 18.0f);
        (*(NaviJ2DPictureEx**)(q + 0x64c))->changeTexture(fn_800A1748(p, lbl_80285B94), 0);
        p[idx + 0x674] = 0;
    }
    fn_800A1178(p, idx);
    if (p[0x869] != 0) {
        fn_8009CCD8(p);
    }
    p[0x7ff] = 0;
    p[0x800] = 0;
}

extern "C" void fn_8009EAD4(void) {
}

extern "C" void fn_8009EAD8(u8* p) {
    *(u8*)(p + 0x85d) = ((u8*)lbl_802C545C)[0x5a];
    fn_8006F0F4();
    p[0x7fe] = 1;
    p[0x800] = 5;
}

extern "C" void fn_8009EB24(u8* p) {
    if ((g_naviRuleFlags & 4) == 0) {
        return;
    }
    p[0x7fe] = 0;
    s32 idx = *(s32*)((u8*)lbl_802BB0FC + 0x3f0);
    *(u16*)((u8*)lbl_802BB0FC + ((idx % 10) % 10) * 12 + 0x2dc) |= 1;
    p[0x7ff] = 0;
    p[0x800] = 1;
}

extern NaviStateFunc_8009E6F0 lbl_8028661C[];
extern "C" void fn_8009EBA0(NaviState_8009E6F0* p) {
    (p->*lbl_8028661C[((u8*)p)[0x800]])();
}

extern "C" void fn_8009EBD8(u8* p)
{
    *(s32*)(p + 0x798) = 0;
    *(u8*)(p + 0x800) = 3;
}

extern "C" void fn_8009EE18(u8* p) {
    *(u8*)(*(u8**)(p + 0x780) + 0xb0) = 0;
    p[0x800] = 0;
}

extern f32 lbl_80300B3C;
extern f32 lbl_80300B2C;
extern "C" void fn_8009EE2C(u8* p) {
    if (!(g_naviRuleFlags & 4)) return;
    s32 idx = *(s32*)(lbl_802BB0FC + 0x3f0) % 10;
    char* entry = lbl_802BB0FC + (idx % 10) * 12;
    NaviPos src;
    src.x = *(s16*)(entry + 0x2d4);
    src.y = *(s16*)(entry + 0x2d6);
    NaviPos pos = fn_800A1B2C(src);
    s16 x = pos.x;
    s16 y = pos.y;
    f32 count;
    if (lbl_802FEDE4 == 3) {
        (*(J2DPane**)(p + 0x780))->resize(lbl_80300B38 * *(f32*)(p + 0x784), lbl_80300B38 * *(f32*)(p + 0x788));
        count = lbl_80300B3C;
    } else {
        (*(J2DPane**)(p + 0x780))->resize(*(f32*)(p + 0x784), *(f32*)(p + 0x788));
        count = lbl_80300B2C;
    }
    J2DPane* map = *(J2DPane**)(p + 0x6cc);
    f32 w = map->getWidth() / count;
    f32 h = map->getHeight() / count;
    f32 dx = (int)(x / w) * w;
    f32 dy = (int)(y / h) * h;
    (*(J2DPane**)(p + 0x780))->move(*(f32*)(p + 0x790) + dx, *(f32*)(p + 0x794) + dy);
    (*(u8**)(p + 0x780))[0xb0] = 1;
    p[0x800] = 1;
}

extern NaviStateFunc_8009E6F0 lbl_80286694[];
extern "C" void fn_8009F01C(NaviState_8009E6F0* p) {
    (p->*lbl_80286694[((u8*)p)[0x800]])();
}

extern "C" void fn_8009F054(u8* p) {
    int i;
    s32 idx;
    idx = *(s32*)(lbl_802BB0FC + 0x3f0) % 10;
    p[0x79c] = idx;
    for (i = 0; i < 5; i++) {
        (*(VObj_8009F478**)(p + idx * 4 + 0x64c))->v4(lbl_80300B40, lbl_80300B40);
        fn_800A1178(p, idx);
        idx = (idx + 1) % 10;
    }
    p[0x7ba] = ((u8*)lbl_802C545C)[0x39];
    p[0x7bb] = 0;
    p[0x7bc] = 1;
    p[0x802] = ((u8*)lbl_802C545C)[0x58];
    p[0x803] = (*(s32*)(lbl_802BB0FC + 0x3f0) + 4) % 10;
    p[0x804] = 0;
    p[0x805] = 5;
    p[0x800] = 4;
}

extern f32 lbl_802866DC[];
extern "C" void fn_8009F178(u8* p) {
    u8* q = (u8*)lbl_802C545C;
    f32 t = lbl_80300B20 - fn_800A1774(p, q[0x58], p[0x802], 2);
    f32 d = t * lbl_802866DC[p[0x804]];
    f32 v = lbl_80300B40;
    v += d;
    u8* slot = p;
    slot += *(s8*)(p + 0x803) * 4;
    (*(VObj_8009F478**)(slot + 0x64c))->v4(v, v);
    fn_800A1178(p, *(s8*)(p + 0x803));
    if (p[0x802] == 0) {
        if (*(s8*)(p + 0x803) == 0) {
            *(s8*)(p + 0x803) = 10;
        }
        (*(s8*)(p + 0x803))--;
        *(s8*)(p + 0x803) = *(s8*)(p + 0x803) % 10;
        p[0x805]--;
        if (p[0x805] == 0) {
            p[0x800] = 1;
        } else {
            p[0x802] = q[0x58];
            p[0x804]++;
            p[0x85d] = ((u8*)lbl_802C545C)[0x59];
            p[0x800] = 5;
        }
    }
    p[0x802]--;
}

extern "C" void fn_8009F2D4(u8* p) {
    if (p[0x85d] != 0) {
        p[0x85d]--;
        return;
    }
    p[0x800] = 4;
}

extern "C" void fn_8009F2F8(void) {}

extern "C" void fn_8009F2FC(u8* p) {
    int i;
    s32 idx;
    if (p[0x7b8] != 1) {
        p[0x7bc] = 0;
    }
    if (p[0x7fe] != 0) {
        g_naviStampDeleteTossed = 1;
        p[0x7fe] = 0;
    }
    idx = p[0x79c];
    for (i = 0; i < 10; i++) {
        fn_80177C20(*(void**)(p + idx * 4 + 0x64c), 0.0f);
        if (p[0x7b8] != 1) {
            (*(NaviJ2DPictureEx**)(p + idx * 4 + 0x64c))->scale(1.0f, 1.0f);
            (*(NaviJ2DPictureEx**)(p + idx * 4 + 0x64c))->resize(18.0f, 18.0f);
            (*(NaviJ2DPictureEx**)(p + idx * 4 + 0x64c))->changeTexture(fn_800A1748(p, lbl_80285B94), 0);
            p[idx + 0x674] = 0;
            fn_800A1178(p, idx);
        }
        idx = (idx + 1) % 10;
    }
    p[0x800] = 0;
}

extern "C" void fn_8009F43C(void) {}

extern NaviStateFunc_8009E6F0 lbl_8028673C[];
extern "C" void fn_8009F440(NaviState_8009E6F0* p) {
    (p->*lbl_8028673C[((u8*)p)[0x800]])();
}

extern "C" void fn_8009F478(u8* p) {
    s32 idx;
    s32 i;
    u8* obj;
    if (p[0x7bc] == 1) {
        p[0x7bc] = 0;
    }
    i = 0;
    idx = *(s32*)(lbl_802BB0FC + 0x3f0) % 10;
    p[0x79c] = idx;
    do {
        obj = *(u8**)(p + idx * 4 + 0x64c);
        ((VObj_8009F478*)obj)->v4(lbl_80300B40, lbl_80300B40);
        fn_800A1178(p, idx);
        i++;
        idx = (idx + 1) % 10;
    } while (i < 5);
    p[0x800] = 4;
}

extern "C" void fn_80177C20(void* p, f32 v);
extern "C" void fn_8009F560(u8* p) {
    u8* q = p;
    s32 i = 0;
    s32 idx = *(s32*)(lbl_802BB0FC + 0x3f0) % 10;
    for (i = 0; i < 5; i++) {
        fn_80177C20(*(void**)(p + idx * 4 + 0x64c), *(f32*)(q + 0x808));
        idx = (idx + 1) % 10;
        *(f32*)(q + 0x808) = *(f32*)(q + 0x808) + *(f32*)(q + 0x830);
        q += 4;
    }
}

extern "C" u8 g_naviStampDeleteTossed;
extern char lbl_80285B94[];
extern f32 lbl_80300B0C;
extern "C" void fn_8009F614(u8* p) {
    if (p[0x7fe]) {
        g_naviStampDeleteTossed = 1;
        p[0x7fe] = 0;
    }
    if (p[0x7b8] != 1 && p[0x7bc] == 1)
        p[0x7bc] = 0;
    int i;
    int idx = p[0x79c];
    for (i = 0; i < 5; ++i) {
        fn_80177C20((*(J2DPicture**)(p + idx * 4 + 0x64c)), lbl_80300AF0);
        if (p[0x7b8] != 1) {
            (*(J2DPicture**)(p + idx * 4 + 0x64c))->updateScale(1.0f, 1.0f);
            (*(J2DPicture**)(p + idx * 4 + 0x64c))->resize(lbl_80300B0C, lbl_80300B0C);
            (*(J2DPicture**)(p + idx * 4 + 0x64c))->changeTexture((ResTIMG*)fn_800A1748(p, lbl_80285B94), 0);
            p[idx + 0x674] = 0;
            fn_800A1178(p, idx);
        }
        idx = (idx + 1) % 10;
    }
    p[0x800] = 0;
}

extern "C" void fn_8009F760(u8* p) {
    p[0x85d] = lbl_802C545C[0x5a];
    s32 index = *(s32*)(lbl_802BB0FC + 0x3f0) % 10;
    for (int i = 0; i < 5; ++i) {
        ((u16 (*)[6])(lbl_802BB0FC + 0x2dc))[index % 10][0] &= ~1;
        index = (index + 1) % 10;
    }
    fn_8006F0F4();
    p[0x7fe] = 1;
    p[0x800] = 5;
}

extern "C" void fn_8009FBB0(void) {}

struct NaviState_8008DC60;
typedef void (NaviState_8008DC60::*NaviStateFn_8008DC60)();
extern NaviStateFn_8008DC60 lbl_802867B4[];
extern "C" void fn_8009FBB4(NaviState_8008DC60* p) {
    (p->*lbl_802867B4[((u8*)p)[0x2b4]])();
}

extern "C" void fn_8009FBEC(u8* p) {
    if (*(void**)(p + 0x2b0) == 0) {
        void** o = (void**)fn_8015A90C(0xa0);
        if (o != 0) {
            o[0] = lbl_80286980;
            o[2] = lbl_8027EC78;
            o[2] = lbl_80288AB4;
            ((s32*)o)[0x23] = -1;
            ((s32*)o)[0x24] = -1;
        }
        *(void***)(p + 0x2b0) = o;
        *(void**)(*(u8**)(p + 0x2b0) + 0x10) = *(void**)(p + 0x260);
        NaviBingoScreen_create(*(void**)(p + 0x2b0));
    }
    p[0x7e0] = 3;
    p[0x2b4] = 1;
}

extern void* lbl_80288AB4[];
extern "C" void* fn_8009FC88(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80288AB4;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8027EC78;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void fn_800CCFEC(u8* self);
extern "C" void fn_8009FCE4(u8* p) {
    fn_800CCFEC(*(u8**)(p + 0x2b0));
    if (*(u8*)(*(u8**)(p + 0x2b0) + 0x9f)) {
        *(u8*)(p + 0x2b4) = 2;
    }
}

extern "C" void fn_800CDA38(void);
extern "C" void fn_8009FD2C(u8* p) {
    DtorVObj_800A0008* o = *(DtorVObj_800A0008**)(p + 0x2b0);
    if (o != 0) {
        fn_800CDA38();
        o = *(DtorVObj_800A0008**)(p + 0x2b0);
        if (o != 0) {
            o->Destroy(1);
        }
        *(void**)(p + 0x2b0) = 0;
    }
    if (*(s32*)(lbl_802BB0FC + 0x44) == 0xd) {
        *(u8*)(p + 0x7e0) = 6;
    } else {
        *(u8*)(p + 0x7e0) = 5;
    }
    *(u8*)(p + 0x2b4) = 3;
}

extern "C" void* fn_8009FDBC(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80288EDC;
        if ((s32)ptr + (unsigned)0x8 != 0) {
            ((void**)(ptr))[2] = lbl_80288520;
            if ((s32)ptr + 0x8 != 0) {
                ((void**)((unsigned)ptr))[2] = lbl_8027EC78;
            }
        }
        if (0 < param_2) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void fn_8009FE30(void* param_1) {
    if (*(s32*)(lbl_802BB0FC + 0xf4) != 0x31) {
        return;
    }
    *((u8*)param_1 + 0x2b4) = 0;
}

struct NaviState_8009FE50;
typedef void (NaviState_8009FE50::*NaviStateFn_8009FE50)();
extern NaviStateFn_8009FE50 lbl_80286814[];
extern NaviStateFn_8009FE50 lbl_80286874[];
extern "C" void fn_8009FE50(NaviState_8009FE50* p) {
    (p->*lbl_80286814[((u8*)p)[0x2ac]])();
}

extern "C" void fn_8009FE88(u8* p) {
    if (*(void**)(p + 0x2a8) == 0) {
        void** o = (void**)fn_8015A90C(0x294);
        if (o != 0) {
            o[0] = lbl_80286964;
            o[2] = lbl_8027EC78;
            o[2] = lbl_80289110;
            fn_801E0DB8(o + 0x6b, (void*)__ct__Q28JUtility6TColorFv, 0, 4, 0x14);
            fn_801E0DB8(o + 0x7f, (void*)__ct__Q28JUtility6TColorFv, 0, 4, 0x14);
        }
        *(void***)(p + 0x2a8) = o;
        *(void**)(*(u8**)(p + 0x2a8) + 0x10) = *(void**)(p + 0x260);
        NaviQuizScreen_create(*(void**)(p + 0x2a8));
    }
    (*(u8**)(p + 0x2a8))[0x28f] = p[0x2ad];
    p[0x7e0] = 3;
    p[0x2ac] = 1;
}

extern void* lbl_80289110[];
extern "C" void* fn_8009FF64(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80289110;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8027EC78;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void fn_800CF138(u8* p);
extern "C" void fn_8009FFC0(u8* p) {
    fn_800CF138(*(u8**)(p + 0x2a8));
    if (*(u8*)(*(u8**)(p + 0x2a8) + 0x290)) {
        *(u8*)(p + 0x2ac) = 2;
    }
}

extern "C" void fn_800D044C(void*);
extern "C" void fn_800A0008(char* p) {
    if (*(void**)(p + 0x2a8) != 0) {
        fn_800D044C(*(void**)(p + 0x2a8));
        DtorVObj_800A0008* o = *(DtorVObj_800A0008**)(p + 0x2a8);
        if (o != 0) {
            o->Destroy(1);
        }
        *(void**)(p + 0x2a8) = 0;
    }
    if (*(s32*)(lbl_802BB0FC + 0x44) == 0xd) {
        *(u8*)(p + 0x7e0) = 6;
    } else {
        *(u8*)(p + 0x7e0) = 5;
    }
    *(u8*)(p + 0x2ac) = 3;
}

extern "C" void* fn_800A0098(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80288EDC;
        if ((s32)ptr + (unsigned)0x8 != 0) {
            ((void**)(ptr))[2] = lbl_80288520;
            if ((s32)ptr + 0x8 != 0) {
                ((void**)((unsigned)ptr))[2] = lbl_8027EC78;
            }
        }
        if (0 < param_2) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void fn_800A010C(void* p) {
    s32 v = *(s32*)(lbl_802BB0FC + 0xf4);
    if (v != 0x42) {
        return;
    }
    *(u8*)((u8*)p + 0x2ad) = v;
    *(u8*)((u8*)p + 0x2ac) = 0;
}

extern "C" void fn_800A0130(NaviState_8009FE50* p) {
    (p->*lbl_80286874[((u8*)p)[0x2bc]])();
}

extern "C" void fn_800A0168(u8* p) {
    if (*(void**)(p + 0x2b8) == 0) {
        void** o = (void**)fn_8015A90C(0x288);
        if (o != 0) {
            void** q = o;
            q[0] = lbl_80286948;
            q[2] = lbl_8027EC78;
            o[2] = lbl_802893EC;
            fn_801E0DB8(o + 0x29, (void*)__ct__Q28JUtility6TColorFv, 0, 4, 0x10);
            fn_801E0DB8(o + 0x39, (void*)__ct__Q28JUtility6TColorFv, 0, 4, 0x10);
        }
        *(void***)(p + 0x2b8) = o;
        *(void**)(*(u8**)(p + 0x2b8) + 0x10) = *(void**)(p + 0x260);
        fn_800D0910(*(void**)(p + 0x2b8));
    }
    p[0x7e0] = 3;
    p[0x2bc] = 1;
}

extern void* lbl_802893EC[];
extern "C" void* fn_800A0238(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_802893EC;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8027EC78;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void fn_800A0294(u8* p) {
    fn_800D1EE8(*(u8**)(p + 0x2b8));
    if (*(u8*)(*(u8**)(p + 0x2b8) + 0x286)) {
        *(u8*)(p + 0x2bc) = 2;
    }
}

extern "C" void fn_800A02DC(char* p) {
    if (*(void**)(p + 0x2b8) != 0) {
        fn_800D3274(*(u8**)(p + 0x2b8));
        DtorVObj_800A0008* o = *(DtorVObj_800A0008**)(p + 0x2b8);
        if (o != 0) {
            o->Destroy(1);
        }
        *(void**)(p + 0x2b8) = 0;
    }
    if (*(s32*)(lbl_802BB0FC + 0x44) == 0xd) {
        *(u8*)(p + 0x7e0) = 6;
    } else {
        *(u8*)(p + 0x7e0) = 5;
    }
    *(u8*)(p + 0x2bc) = 3;
}

extern "C" void* fn_800A036C(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80288EDC;
        if ((s32)ptr + (unsigned)0x8 != 0) {
            ((void**)(ptr))[2] = lbl_80288520;
            if ((s32)ptr + 0x8 != 0) {
                ((void**)((unsigned)ptr))[2] = lbl_8027EC78;
            }
        }
        if (0 < param_2) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void fn_800A03E0(void* param_1) {
    if (*(s32*)(lbl_802BB0FC + 0xf4) != 0x4d) {
        return;
    }
    *((u8*)param_1 + 0x2bc) = 0;
}

extern "C" void fn_800A06D0(u8* p) {
    if (*(s32*)(lbl_802BB0FC + 0x44) == 12) {
        if (*(u32*)(lbl_802BB0FC + 0xF8) & 0x80) {
            if (p[0x7F8] == 0) {
                f32 pos[3];
                p[0x7F8] = 1;
                pos[0] = *(f32*)(lbl_802C545C + 0x44);
                pos[1] = *(f32*)(lbl_802C545C + 0x48);
                pos[2] = 0.0f;
                if (g_dPa_control) {
                    dPa_control_set(g_dPa_control, 8, 0x15, pos, 0, 0, NAVI_PA_ALPHA_OPAQUE, 0, 0, 0, 0);
                }
                if (g_dPa_control) {
                    dPa_control_set(g_dPa_control, 8, 0x17, pos, 0, 0, NAVI_PA_ALPHA_OPAQUE, 0, 0, 0, 0);
                }
                *(s32*)(p + 0x7F0) = g_dPa_control ? dPa_control_set(g_dPa_control, 8, 0x16, pos, 0, 0, NAVI_PA_ALPHA_OPAQUE, 0, 0, 0, 0) : 0;
                *(s32*)(p + 0x7F4) = g_dPa_control ? dPa_control_set(g_dPa_control, 8, 0x18, pos, 0, 0, NAVI_PA_ALPHA_OPAQUE, 0, 0, 0, 0) : 0;
            }
        } else if (p[0x7F8] == 1) {
            u32* emitter = *(u32**)(p + 0x7F0);
            emitter[0xF4 / 4] |= 1;
            emitter[0x24 / 4] = 1;
            emitter = *(u32**)(p + 0x7F4);
            emitter[0xF4 / 4] |= 1;
            emitter[0x24 / 4] = 1;
            p[0x7F8] = 0;
        }
    }
}

extern u8 lbl_802FEE3D;
extern f32 lbl_80300B14;
extern "C" void fn_800A106C() {
    if (lbl_802FEE3D) {
        f32 pos[3];
        lbl_802FEE3D = 0;
        pos[0] = lbl_80300B14;
        pos[1] = lbl_80300AF0;
        pos[2] = *(f32*)(*(u8**)(lbl_802B7CA0 + 0x13e4) + 0xe0);
        if (g_dPa_control) {
            dPa_control_set(g_dPa_control, 8, 0x1a, pos, 0, 0, NAVI_PA_ALPHA_OPAQUE, 0, 0, 0, 0);
        }
        pos[2] = lbl_80300AF0;
        if (g_dPa_control) {
            dPa_control_set(g_dPa_control, 8, 0x19, pos, 0, 0, NAVI_PA_ALPHA_OPAQUE, 0, 0, 0, 0);
        }
        if (g_dPa_control) {
            dPa_control_set(g_dPa_control, 8, 0x1b, pos, 0, 0, NAVI_PA_ALPHA_OPAQUE, 0, 0, 0, 0);
        }
    }
}

extern "C" f32* fn_80177B10(void* pane);
extern "C" void fn_800A1178(void* p, s32 idx) {
    s32 y;
    u8* slot;
    s32 x;
    NaviPos src;
    char* entry = lbl_802BB0FC;
    entry += (idx % 10) * 12;
    src.y = *(s16*)(entry + 0x2d6) + 10;
    src.x = *(s16*)(entry + 0x2d4) + 8;
    NaviPos pos = fn_800A1B2C(src);
    slot = (u8*)p;
    slot += idx * 4;
    x = pos.x;
    y = pos.y;
    J2DPicture* pane = *(J2DPicture**)(slot + 0x64c);
    x -= (s32)(pane->getWidth() / 2.0f);
    y -= (s32)(pane->getHeight() / 2.0f);
    if ((s16)x != fn_80177B10(pane)[0] || (s16)y != fn_80177B10(*(void**)(slot + 0x64c))[1]) {
        (*(J2DPicture**)(slot + 0x64c))->move((s16)x, (s16)y);
    }
}

extern "C" s32 fn_800A1310(void* self, s16 frame, u8 frameNum, u8 curve, s32 fade, f32 start, f32 end) {
    struct Entry {
        Pane_800A1488* pane;
        u8 alpha;
        f32 baseX;
        f32 baseY;
    };
    struct State {
        u8 pad[0x2c0];
        Entry first;
        u8 pad2[0x1c];
        Entry second;
    };
    State* s = (State*)self;
    if (frame < 0) return 0;
    if (frame > frameNum) return 1;
    f32 rate = fn_800A1774(self, frameNum, frame, curve);
    f32 moved = rate * (end - start);
    s->first.pane->move(s->first.baseX + (start + moved), s->first.baseY);
    s->second.pane->move(s->second.baseX + (start + moved), s->second.baseY);
    if (fade != 2) {
        if (fade == 1) rate = lbl_80300B20 - rate;
        s->first.pane->setAlpha(s->first.alpha * rate);
        s->second.pane->setAlpha(s->second.alpha * rate);
    }
    return 0;
}

extern "C" s32 fn_800A1488(void* self, s16 frame, u8 duration, f32 x, f32 y, f32 a, f32 b, u8 mode, s32 alpha)
{
    u8* p = (u8*)self;
    if (frame < 0) return 0;
    if ((s16)frame > duration) return 1;
    f32 rate = fn_800A1774(p, duration, (s16)frame, mode);
    f32 offset = rate * (y - x);
    f32 dy = rate * (b - a);
    Pane_800A1488* pane = *(Pane_800A1488**)(p + 0x338);
    pane->move(*(f32*)(p + 0x340) + (x + offset), *(f32*)(p + 0x344) + (a + dy));
    if (alpha != 2) {
        if (alpha == 1) rate = lbl_80300B20 - rate;
        (*(Pane_800A1488**)(p + 0x338))->setAlpha(p[0x33c] * rate);
    }
    return 0;
}

extern "C" s32 fn_800A15D8(void* p, s32 idx, s32 frame, f32 startX, f32 endX, u8 frameNum, f32 startY, f32 endY, u8 curve, s32 fade) {
    struct State {
        u8 pad[0x368];
        Pane_800A1488* panes[4];
        f32 baseX[4];
        f32 baseY[4];
        u8 alphas[4];
    };
    State* s = (State*)p;
    if ((s16)frame < 0) return 0;
    if ((s16)frame > frameNum) return 1;
    f32 rate = fn_800A1774(p, frameNum, (s16)frame, curve);
    f32 movedX = rate * (endX - startX);
    f32 movedY = rate * (endY - startY);
    s->panes[idx]->move(s->baseX[idx] + (startX + movedX), s->baseY[idx] + (startY + movedY));
    if (fade != 2) {
        if (fade == 1) rate = lbl_80300B20 - rate;
        s->panes[idx]->setAlpha(s->alphas[idx] * rate);
    }
    return 0;
}

extern "C" void* fn_800A1748(void* param_1, void* param_2) {
    return fn_8015FDA8(param_2, *(void**)((char*)param_1 + 0x25c));
}

#pragma fp_contract off
extern "C" f32 fn_800A1774(void* unused, s32 param_1, s32 param_2, u8 param_3)
{
    f32 t;
    f32 result;
    if (param_1 <= 0) {
        return lbl_80300B20;
    }
    if (param_2 < 0) {
        param_2 = 0;
    } else if (param_2 > param_1) {
        param_2 = param_1;
    }
    t = (f32)param_2 / (f32)param_1;
    switch (param_3) {
    case 0:
        result = t * t;
        break;
    case 1:
        result = navi_sqrtf_800A1774(t);
        break;
    default:
        result = t;
        break;
    case 3: {
        f32 threshold = lbl_80300B38;
        f32 bias = lbl_80300B20;
        result = threshold * (threshold * t - bias) - bias;
        break;
    }
    case 4: {
        f32 val = *(f32*)((u8*)lbl_802F0BC0 + (((u32)(s32)(lbl_80300AFC * (lbl_80300B70 * t)) >> 2) & 0x3FF8));
        result = val * val;
        break;
    }
    case 5: {
        f32 val = *(f32*)((u8*)lbl_802F0BC0 + (((u32)(s32)(lbl_80300AFC * (lbl_80300B74 * t)) >> 2) & 0x3FF8));
        result = val * val;
        break;
    }
    }
    return result;
}
#pragma fp_contract reset
extern f32 lbl_80300B20;
extern f64 lbl_80300B00;
extern f64 lbl_80300B58;
extern f64 lbl_80300B60;
extern f32 lbl_80300B38;
extern f64 lbl_80300B68;
extern f32 lbl_80300B70;
extern f32 lbl_80300B74;
extern f32 lbl_80300AFC;
extern f32 lbl_802FEAB0[];
extern f32 lbl_802F0BC0[];


extern "C" void fn_800175B8(void*);
extern "C" void fn_8008DE8C(void*);
extern "C" void fn_800A199C(void* ptr)
{
	if (ptr != nullptr) {
		fn_800175B8(ptr);
		*(void**)((char*)ptr + 0x244) = lbl_8027EC78;
		*(void**)((char*)ptr + 0x244) = lbl_80286928;
		*(void**)((char*)ptr + 0x24c) = lbl_8027EC78;
		*(void**)((char*)ptr + 0x24c) = lbl_80286908;
	}
	fn_8008DE8C(ptr);
}

extern "C" void fn_800A19FC(void) {
    fn_800911F0();
}

extern "C" void fn_800A1A1C(void) {
    fn_80092444();
}

extern "C" void fn_800A1A3C(void) {
    fn_80092228();
}

extern "C" BOOL fn_800A1A5C(void);
extern "C" BOOL fn_800A1A5C(void)
{
    return TRUE;
}

extern "C" void fn_80179CB4(void*, void*, f32, f32);
extern char lbl_802B7CA0[];
extern f32 lbl_80300AF0;
extern "C" void fn_80092228(void);
extern "C" void fn_80092444(void);
extern "C" void fn_800911F0(void);
extern "C" void fn_800A1A64(void* param_1) {
    VObj_800A1A64* obj = *(VObj_800A1A64**)(lbl_802B7CA0 + 0x1394);
    obj->v3();
    f32 c = lbl_80300AF0;
    fn_80179CB4(*(void**)((char*)param_1 + 4), obj, c, c);
}

extern "C" void fn_800A1AC8(void* param_1) {
    VObj_800A1A64* obj = *(VObj_800A1A64**)(lbl_802B7CA0 + 0x1394);
    obj->v3();
    f32 c = lbl_80300AF0;
    fn_80179CB4(*(void**)((char*)param_1 + 4), obj, c, c);
}

extern "C" char lbl_802C545C[];
extern "C" char lbl_802BB0FC[];
extern "C" NaviPos fn_800A1B2C(NaviPos pos) {
    char* p = lbl_802C545C;
    f32 x = pos.x;
    f32 y = pos.y;
    x *= *(f32*)(p + 0xc);
    y *= *(f32*)(p + 0x10);
    pos.x = *(s16*)(p + 0x14) + x;
    pos.y = *(s16*)(p + 0x16) + y;
    return pos;
}

extern "C" int fn_800A1BE8(int i) {
    char* p = lbl_802BB0FC + i * 0x4c;
    s16 x = *(s16*)(p + 0x1a4) - 0xe00;
    s16 y = *(s16*)(p + 0x1a6) - 0x2c00;
    if (x < 0) {
        x = 0;
    } else if (x >= 0x600) {
        x = 0x5ff;
    }
    if ((s16)y < 0) {
        y = 0;
    } else if ((s16)(s32)(s16)y >= 0x600) {
        y = 0x5ff;
    }
    return x / 256 + (y / 256) * 6;
}

extern void* lbl_80286B38[];
extern void* lbl_8028B3B8[];
extern void* lbl_80288B1C[];
extern void* lbl_80288EDC[];
extern void* lbl_80288520[];
extern void* lbl_8028699C[];
extern "C" void* fn_800A1C6C(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8028699C;
        if ((s32)ptr + (unsigned)0x8 != 0) {
            ((void**)(ptr))[2] = lbl_80288988;
            if ((s32)ptr + 0x8 != 0) {
                ((void**)(ptr))[2] = lbl_8027EC78;
            }
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void fn_800A1CE0(void) {
}

extern "C" void fn_800A1CE4(void) {
}

extern "C" void* fn_800A1CE8(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80286A30;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern void* lbl_80286A4C[];
extern "C" void* fn_800A1D30(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80286A4C;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern void* lbl_80286BA8[];
extern "C" void* fn_800A1D78(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80286BA8;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}
