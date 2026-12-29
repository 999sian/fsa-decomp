#include "types.h"
#include "Navi/JSystem/J2DPicture.h"
#include "Navi/d_anm_player.h"
#include "JSystem/J2D/J2DPane.h"
extern "C" int fn_800D69D4(char* param_1, short param_2, u8 param_3, int param_4, int param_5);
extern "C" void NaviMessage_setPicturePanes(void*, u32, u32, s32, s32);
extern "C" void NaviMessage_writeText(void*, u32, s32, u32, s32, s32, s32, s32);
extern "C" void fn_801E6768(void*, char*);
extern "C" int fn_800D6904(void*, s16, u8, s32, s32);
extern f32 lbl_80300FD8;
extern f32 lbl_80300FE8;
struct VObj_800BD938 {
    virtual void d0();
    virtual void d1();
    virtual void v4(f32, f32);
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9(s32);
};
extern "C" float fn_800D6DE8(char*, u8, short);
extern float lbl_80300FDC;
extern char lbl_802C579C[];
extern char lbl_802B7CA0[];
extern u32 lbl_80231428[];
extern u8 lbl_802FEE42;
extern "C" int fn_800D6700(void*, s16, u8, s32, s32, f32, f32, f32, f32);
extern "C" int fn_800D6A94(void*, s16, u8, s32, s32, f32, f32);
extern "C" void fn_8002FB68(u32, u8);
extern "C" void dNavi_startSe(s32, s32);
extern u32 g_NaviCameraOrder;
extern "C" int fn_80021994(void*);
extern "C" int fn_8002185C(void*);
extern char lbl_802BB0FC[];
extern "C" void fn_8017A4F8(void*);
extern "C" u8 fn_8010E8CC(void*);
extern "C" void fn_800C55B8(void*, u8);
extern unsigned short lbl_802FD540[2];
extern unsigned short lbl_802FD544[2];
extern unsigned short lbl_802FD548[2];
struct NaviState_800D6308;
typedef void (NaviState_800D6308::*NaviStateFn_800D6308)();
extern NaviStateFn_800D6308 lbl_802899D4[];
extern NaviStateFn_800D6308 lbl_802898E4[];
extern "C" void fn_8010CF1C(void*);
extern "C" void fn_8010D01C(void*);
extern "C" void fn_800EF1AC(void*);
extern "C" void fn_800EF378(void*, s32, s32);
extern "C" void fn_800EF4D0(void*, s32);
extern "C" unsigned short fn_800D5324(u8* p);
extern "C" unsigned short fn_800D53A4(u8* p);
extern "C" void fn_800D54EC(char* p);
extern "C" void fn_800D5424(u8* p);
extern "C" void fn_800D6288(char* param_1);
extern void* lbl_80289A64[];
extern void* lbl_8027EC78[];
extern void* lbl_8028EFB0[];
struct DtorVObj_800D64E4 { virtual void Destroy(int); };
struct VObj_800D65E8 {
    virtual void d0();
    virtual void d1();
    virtual void v4(f32, f32);
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9(s32);
};
struct VObj_800D69D4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7(int);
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
// .text 0x800d36d0-0x800d70bc (46 functions). split_file divides it into the game's real files.

struct VObj_800D6C70 {
    virtual void d0(s32);
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void d5();
    virtual void d6();
    virtual void d7();
};
extern "C" void mDoHIO_deleteChild(void*, s8 id = -1);
extern char g_mDoHIO_root[];
extern void* lbl_80289AD0[];
extern "C" void fn_8015AB1C(void* ptr);
extern void* lbl_8028EB48[];
extern void* lbl_8027EC78[];
extern char lbl_802894A0[], lbl_802FD530[], lbl_802FD534[];
extern char lbl_80289A9C[];
extern void* lbl_802FEC78;
extern "C" s8 mDoHIO_createChild(void*, char*, void*);
extern "C" void* fn_8015A90C(u32);
extern "C" void* J2DScreen_ctor(void*);
extern "C" void* JUTAssertion_getSDevice();
extern "C" void JUTAssertion_showAssert_f(void*, char*, int, char*, ...);
extern "C" void fn_80007AB8(char*, int, char*, ...);
extern "C" void J2DScreen_setPriority(void*, char*, u32, void*);
extern "C" void fn_8010CD28(void*);
extern "C" void fn_800D38A0(void*);
extern "C" void fn_800D4E58(void*);
extern char lbl_802FD530[4];
extern char lbl_802FD534[4];
extern char lbl_802894A0[];
extern "C" void fn_800D36D0(u8* p) {
    char* strings;
    char* h = lbl_802C579C;
    strings = lbl_802894A0;
    if (h[4] < 0) {
        h[4] = mDoHIO_createChild(g_mDoHIO_root + 4, strings + 0x318, h);
    }
    (*(s32*)(lbl_802C579C + 8))++;
    *(void**)(p + 0x10) = lbl_802FEC78;
    void* screen = fn_8015A90C(0x118);
    if (screen) screen = J2DScreen_ctor(screen);
    *(void**)(p + 8) = screen;
    if (!*(void**)(p + 8)) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), strings + 0x324, 196, lbl_802FD530, strings + 0x330);
        fn_80007AB8(strings + 0x324, 196, lbl_802FD534);
    }
    J2DScreen_setPriority(*(void**)(p + 8), strings + 0x344, 0x100000, *(void**)(p + 0x10));
    void** obj = (void**)fn_8015A90C(0x28);
    if (obj) {
        obj[0] = lbl_80289A9C;
        obj[1] = lbl_8027EC78;
        obj[1] = lbl_8028EB48;
    }
    *(void***)(p + 0x1c) = obj;
    fn_8010CD28(*(void**)(p + 0x1c));
    *(s32*)(p + 0x20) = 0;
    fn_800D38A0(p);
    fn_800D4E58(p);
    p[0x130] = 0;
    p[0x132] = 0;
    p[0x131] = 0;
    p[0x6d] = lbl_802C579C[0x22];
    p[0x136] = 0;
}

extern "C" void* fn_800D3844(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8028EB48;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8027EC78;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" int fn_800D65E8(void* param_1, s16 param_2, u8 param_5, s32 unused, s32 param_7, f32 param_3, f32 param_4);
extern "C" void fn_800D4E58(void* param_1) {
    u8* p = (u8*)param_1;
    *(s16*)(p + 0x134) = 0;
    fn_800D6700(p, *(s16*)(p + 0x134), ((u8*)lbl_802C579C)[0xc], 0, 0, 0.0f, 0.0f, *(f32*)(lbl_802C579C + 0x10), 0.0f);
    fn_800D65E8(p, *(s16*)(p + 0x134), ((u8*)lbl_802C579C)[0x14], 0, 0, *(f32*)(lbl_802C579C + 0x10), 0.0f);
}

extern "C" s32 fn_800D4EE4(u8* p) {
    s32 ret = 0;
    if (*(s16*)(p + 0x134) == 0) {
        dNavi_startSe(0x9a, 0);
    }
    s32 r1 = fn_800D6700(p, *(s16*)(p + 0x134), ((u8*)lbl_802C579C)[0xc], 0, 0, 0.0f, 0.0f, *(f32*)(lbl_802C579C + 0x10), 0.0f);
    s32 r2 = fn_800D65E8(p, *(s16*)(p + 0x134) - ((u8*)lbl_802C579C)[0x1c], ((u8*)lbl_802C579C)[0x14], 0, 0, *(f32*)(lbl_802C579C + 0x18), 0.0f);
    *(s16*)(p + 0x134) += 1;
    if (r1 == 1 && r2 == 1) {
        ret = 1;
        *(s16*)(p + 0x134) = 0;
    }
    return ret;
}

extern "C" s32 fn_800D4FCC(u8* p) {
    s32 ret = 0;
    if (*(s16*)(p + 0x134) == 0) {
        p[0xf8] = 0;
        dNavi_startSe(0x9c, 0);
    }
    s32 r1 = fn_800D6700(p, *(s16*)(p + 0x134) - ((u8*)lbl_802C579C)[0x1c], ((u8*)lbl_802C579C)[0xc], 0, 1, 0.0f, 0.0f, 0.0f, *(f32*)(lbl_802C579C + 0x10));
    s32 r2 = fn_800D65E8(p, *(s16*)(p + 0x134), ((u8*)lbl_802C579C)[0x14], 0, 1, 0.0f, *(f32*)(lbl_802C579C + 0x18));
    *(s16*)(p + 0x134) += 1;
    if (r1 == 1 && r2 == 1) {
        ret = 1;
        *(s16*)(p + 0x134) = 0;
    }
    return ret;
}

extern "C" void fn_800D50BC(u8* p) {
    switch (*(s32*)(lbl_802BB0FC + 0xf4)) {
    case 4:
        if (!(p[0x132] & 1)) {
            p[0x132] |= 1;
            fn_8010D01C(*(void**)(p + 0x1c));
            *(void**)(p + 0x1c) = 0;
        }
        break;
    case 6:
        if (!(p[0x132] & 0x10)) {
            p[0x132] |= 0x10;
            p[0x130] = 3;
        }
        break;
    case 0xb6:
        if (!(p[0x132] & 2)) {
            p[0x132] |= 2;
            p[0x137] = 0;
            p[0x130] = 7;
        }
        break;
    case 8:
        if (!(p[0x132] & 4)) {
            p[0x132] |= 4;
            p[0x136] = 0;
            u16 textId = fn_800D53A4(p);
            u8* s = p + p[0x5e] * 8;
            NaviMessage_setPicturePanes(*(void**)(p + 0xc), *(u32*)(s + 0x70), *(u32*)(s + 0x74), 0, 0);
            s = p + p[0x5e] * 4;
            NaviMessage_writeText(*(void**)(p + 0xc), *(u32*)(s + 0x60), 0, *(u32*)(s + 0x54), 0, textId, 1, 0);
            textId = fn_800D5324(p);
            NaviMessage_setPicturePanes(*(void**)(p + 0xc), 0, 0, 0, 0);
            NaviMessage_writeText(*(void**)(p + 0xc), *(u32*)(p + 0x40), 0, *(u32*)(p + 0x38), 0, textId, 0, 0);
            fn_801E6768(*(void**)(p + 0x3c), *(char**)(p + 0x40));
            fn_800EF1AC(*(void**)(p + 0x14));
            fn_800EF378(*(void**)(p + 0x14), 0x276, 0x277);
            fn_800EF4D0(*(void**)(p + 0x14), 1);
            p[0x138] = lbl_802C579C[0x24];
            p[0x130] = 4;
        }
        break;
    case 0x15:
        if (!(p[0x132] & 8)) {
            p[0x136] = 0;
            p[0x132] |= 8;
        }
        break;
    case 5:
        break;
    }
    fn_800D54EC((char*)p);
    fn_800D5424(p);
    (((NaviState_800D6308*)p)->*lbl_802898E4[p[0x130]])();
    fn_800D6288((char*)p);
    if (*(void**)(p + 0x1c) != 0) {
        fn_8010CF1C(*(void**)(p + 0x1c));
    }
}

extern "C" unsigned short fn_800D5324(u8* p) {
    u32 idx = (*(u32*)(lbl_802BB0FC + 0x40) >> 1) & 1;
    if (fn_80021994(lbl_802BB0FC) != -1) {
        return lbl_802FD544[idx];
    }
    if (fn_8002185C(lbl_802BB0FC) > 1) {
        return lbl_802FD540[idx];
    }
    return lbl_802FD548[idx];
}

extern unsigned short lbl_802FD54C[2];
extern unsigned short lbl_802FD550[2];
extern unsigned short lbl_802FD554[2];
extern "C" unsigned short fn_800D53A4(u8* p) {
    u32 idx = (*(u32*)(lbl_802BB0FC + 0x40) >> 1) & 1;
    if (fn_80021994(lbl_802BB0FC) != -1) {
        return lbl_802FD550[idx];
    }
    if (fn_8002185C(lbl_802BB0FC) > 1) {
        return lbl_802FD54C[idx];
    }
    return lbl_802FD554[idx];
}

extern "C" void fn_800D54EC(char* p)
{
    if (g_NaviCameraOrder & 2) {
        if (*(u8*)(p + 0x131) == 0) {
            *(u8*)(p + 0x131) = 1;
            *(u8*)(p + 0x130) = 5;
        }
    } else {
        if (*(u8*)(p + 0x131) == 1) {
            *(u8*)(p + 0x131) = 0;
            *(u8*)(p + 0x130) = 6;
        }
    }
}

extern "C" void fn_800D5538(u8* p) {
    int r = fn_800D65E8(p, *(s16*)(p + 0x134), ((u8*)lbl_802C579C)[0x14], 0, 1, 0.0f, *(f32*)(lbl_802C579C + 0x18));
    *(s16*)(p + 0x134) = *(s16*)(p + 0x134) + 1;
    if (r == 1) {
        *(s16*)(p + 0x134) = 0;
        NaviMessage_setPicturePanes(*(void**)(p + 0xc), 0, 0, 0, 0);
        NaviMessage_writeText(*(void**)(p + 0xc), *(u32*)(p + 0x40), 0, *(u32*)(p + 0x38), 0, 0x2b3, 0, 0);
        fn_801E6768(*(void**)(p + 0x3c), *(char**)(p + 0x40));
        p[0x130] = 2;
    }
}

extern "C" void fn_801E6768(void*, char*);
extern "C" int fn_800D6904(void*, s16, u8, s32, s32);
extern "C" void fn_800D55F0(u8* p) {
    u8* q = (u8*)lbl_802C579C;
    s32 r1 = fn_800D65E8(p, *(s16*)(p + 0x134), q[0x14], 0, 0, *(f32*)(q + 0x18), 0.0f);
    s32 r2 = fn_800D6904(p, *(s16*)(p + 0x134), q[0x14], 0, 0);
    (*(s16*)(p + 0x134))++;
    if (r1 == 1 && r2 == 1) {
        *(s16*)(p + 0x134) = 0;
        p[0x130] = 0;
    }
}

extern "C" void fn_800D5690(void* param_1) {
    u8* p = (u8*)param_1;
    f32 c = lbl_80300FD8;
    char* q = lbl_802C579C;
    s32 r = fn_800D6700(param_1, *(s16*)(p + 0x134), q[0xc], 0, 1, c, c, c, *(f32*)(q + 0x10));
    (*(s16*)(p + 0x134))++;
    if (r == 1) {
        *(s16*)(p + 0x134) = 0;
        p[0x130] = 0;
    }
}

extern "C" void fn_800D5704(char* p) {
    if (*(u8*)(p + 0x138) != 0) {
        p[0x138]--;
    } else {
        s32 r = fn_800D6700(p, *(s16*)(p + 0x134), ((u8*)lbl_802C579C)[0xc], 0, 0, 0.0f, 0.0f, *(f32*)(lbl_802C579C + 0x10), 0.0f);
        (*(s16*)(p + 0x134))++;
        if (r == 1) {
            *(s16*)(p + 0x134) = 0;
            char* s = p + ((*(u8*)(p + 0x5e) ^ 1) * 8);
            NaviMessage_setPicturePanes(*(void**)(p + 0xc), *(u32*)(s + 0x70), *(u32*)(s + 0x74), 0, 0);
            s = p + ((*(u8*)(p + 0x5e) ^ 1) * 4);
            NaviMessage_writeText(*(void**)(p + 0xc), *(u32*)(s + 0x60), 0, *(u32*)(s + 0x54), 0, 0x3d7, 1, 0);
            p[0x130] = 8;
        }
    }
}

#pragma use_lmw_stmw off
extern "C" void fn_800D57F0(u8* p) {
    u8* data = (u8*)lbl_802C579C;
    s32 a = fn_800D65E8(p, *(s16*)(p + 0x134), lbl_80300FD8, *(f32*)(data + 0x18), data[0x14], 0, 1);
    s32 b = fn_800D6700(p, *(s16*)(p + 0x134), ((u8*)lbl_802C579C)[0x20], 0, 2, lbl_80300FD8, lbl_80300FE8, lbl_80300FD8, lbl_80300FD8);
    s32 c = fn_800D6A94(p, *(s16*)(p + 0x134), ((u8*)lbl_802C579C)[0x20], 0, 2, lbl_80300FD8, lbl_80300FE8);
    s32 d = fn_800D6904(p, *(s16*)(p + 0x134), data[0x14], 0, 1);
    (*(s16*)(p + 0x134))++;
    if (a == 1 && b == 1 && c == 1 && d == 1) {
        *(s16*)(p + 0x134) = 0;
        p[0x5e] ^= 1;
        (*(u8**)(p + 0x68))[0xb0] = 1;
        NaviMessage_setPicturePanes(*(void**)(p + 0xc), 0, 0, 0, 0);
        NaviMessage_writeText(*(void**)(p + 0xc), *(u32*)(p + 0x40), 0, *(u32*)(p + 0x38), 0, 0x2b3, 0, 0);
        fn_801E6768(*(void**)(p + 0x3c), *(char**)(p + 0x40));
        p[0x130] = 2;
    }
}
#pragma use_lmw_stmw reset

extern "C" void fn_800D5954(char* p) {
    s32 a = fn_800D6700(p, *(s16*)(p + 0x134), lbl_802C579C[0x20], 0, 2, lbl_80300FE8, lbl_80300FD8, lbl_80300FD8, lbl_80300FD8);
    s32 b = fn_800D6A94(p, *(s16*)(p + 0x134), lbl_802C579C[0x20], 0, 2, lbl_80300FE8, lbl_80300FD8);
    *(s16*)(p + 0x134) = *(s16*)(p + 0x134) + 1;
    if (a == 1 && b == 1) {
        *(s16*)(p + 0x134) = 0;
        p[0x130] = 0;
    }
}

extern "C" void* fn_800D6DBC(void*, void*);
extern "C" f32* fn_80177B10(void*);
extern f32 lbl_80300FEC;
#pragma push
#pragma opt_loop_invariants off
#pragma use_lmw_stmw off
#pragma opt_propagation off
extern "C" void fn_800D5A04(char* p) {
    char* base = lbl_802894A0;
    if (*(u32*)(lbl_802BB0FC + 0x104) & 1) {
        u8* hio = (u8*)lbl_802C579C;
        int a = fn_800D65E8(p, *(s16*)(p + 0x134), hio[0x14], 0, 1, lbl_80300FD8, *(f32*)(hio + 0x18));
        int b = fn_800D6904(p, *(s16*)(p + 0x134), hio[0x14], 0, 1);
        ++*(s16*)(p + 0x134);
        if (a == 1 && b == 1) {
            *(s16*)(p + 0x134) = 0;
            p[0x5e] ^= 1;
            NaviMessage_setPicturePanes(*(void**)(p + 0xc), 0, 0, 0, 0);
            NaviMessage_writeText(*(void**)(p + 0xc), *(u32*)(p + 0x40), 0, *(u32*)(p + 0x38), 0, 0x3df, 0, 0);
            fn_801E6768(*(void**)(p + 0x3c), *(char**)(p + 0x40));
            {
                f32 y = lbl_80300FEC + fn_80177B10(*(void**)(p + 0x54))[1];
                f32 x = fn_80177B10(*(void**)(p + 0x54))[0];
                (*(VObj_800BD938**)(p + 0x54))->v4(x, y);
            }
            {
                f32 y = lbl_80300FEC + fn_80177B10(*(void**)(p + 0x58))[1];
                f32 x = fn_80177B10(*(void**)(p + 0x58))[0];
                (*(VObj_800BD938**)(p + 0x58))->v4(x, y);
            }
            (*(VObj_800BD938**)(p + 0x80))->v9(0);
            (*(u8**)(p + 0x80))[0xb0] = 1;
            void** names;
            char* q;
            int index = lbl_80231428[*(u8*)(lbl_802B7CA0 + 0x1419)];
            void** pictures = (void**)(base + 0x248);
            (*(NaviJ2DPictureEx**)(p + 0xcc))->changeTexture(fn_800D6DBC(p, pictures[index]), 0);
            q = p;
            names = (void**)(base + 0x1a4);
            names += index * 5;
            u16* ids = (u16*)(base + 0x18);
            ids += index * 5;
            for (int i = 0; i < 5; ++i) {
                (*(NaviJ2DPictureEx**)(q + 0x90))->changeTexture(fn_800D6DBC(p, *names), 0);
                NaviMessage_writeText(*(void**)(p + 0xc), *(u32*)(q + 0xb8), 0, (u32)(p + 0xa4), 0, *ids, 0, 0);
                names++;
                q += 4;
                ids++;
            }
            dNavi_startSe(0x103, 0);
            p[0x130] = 9;
        }
    }
}
#pragma pop
extern "C" void fn_800D5C90(u8* p) {
    u8* q = (u8*)lbl_802C579C;
    s32 r1 = fn_800D65E8(p, *(s16*)(p + 0x134), q[0x14], 0, 0, *(f32*)(q + 0x18), 0.0f);
    s32 r2 = fn_800D6904(p, *(s16*)(p + 0x134), q[0x14], 0, 0);
    s32 r3 = fn_800D69D4((char*)p, *(s16*)(p + 0x134), q[0x14], 0, 0);
    (*(s16*)(p + 0x134))++;
    if (r1 == 1 && r2 == 1 && r3 == 1) {
        u8* b = (u8*)lbl_802BB0FC;
        *(s16*)(p + 0x134) = 0;
        *(u32*)(b + 0x104) = *(u32*)(b + 0x104) & ~1;
        p[0x130] = 10;
    }
}

extern "C" int fn_800D6700(void*, s16, u8, s32, s32, f32, f32, f32, f32);
extern "C" int fn_800D6A94(void*, s16, u8, s32, s32, f32, f32);
extern "C" void NaviMessage_setPicturePanes(void*, u32, u32, s32, s32);
extern "C" void NaviMessage_writeText(void*, u32, s32, u32, s32, s32, s32, s32);
extern "C" void fn_8002FB68(u32, u8);
extern "C" void* fn_8015FDA8(void*, void*);
extern f32 lbl_80300FE8;
extern char lbl_802C579C[];
extern u32 lbl_80231428[];
extern u8 lbl_802FEE42;
extern "C" void fn_800D5D74(char* p) {
    if (*(u32*)(lbl_802BB0FC + 0x104) & 2) {
        char* q = p + ((*(u8*)(p + 0x5e) ^ 1) * 8);
        NaviMessage_setPicturePanes(*(void**)(p + 0xc), *(u32*)(q + 0x70), *(u32*)(q + 0x74), 0, 0);
        q = p + ((*(u8*)(p + 0x5e) ^ 1) * 4);
        NaviMessage_writeText(*(void**)(p + 0xc), *(u32*)(q + 0x60), 0, *(u32*)(q + 0x54), 0, 0x3de, 1, 0);
        p[0x130] = 0xb;
    }
}

extern "C" void fn_800D5E14(u8* p) {
    int r1 = fn_800D65E8(p, *(s16*)(p + 0x134), ((u8*)lbl_802C579C)[0x14], 0, 1, 0.0f, *(f32*)(lbl_802C579C + 0x18));
    int r2 = fn_800D6904(p, *(s16*)(p + 0x134), ((u8*)lbl_802C579C)[0x14], 0, 1);
    *(s16*)(p + 0x134) = *(s16*)(p + 0x134) + 1;
    if (r1 == 1 && r2 == 1) {
        *(s16*)(p + 0x134) = 0;
        p[0x5e] ^= 1;
        NaviMessage_setPicturePanes(*(void**)(p + 0xc), 0, 0, 0, 0);
        NaviMessage_writeText(*(void**)(p + 0xc), *(u32*)(p + 0x40), 0, *(u32*)(p + 0x38), 0, 0x3d6, 0, 0);
        fn_801E6768(*(void**)(p + 0x3c), *(char**)(p + 0x40));
        dNavi_startSe(0xf1, 0);
        p[0x130] = 0xc;
    }
}

extern "C" f32 fn_80116064(f32);
extern f32 lbl_80300FF0;
extern "C" void fn_800D5F18(void* param_1) {
    u8* p = (u8*)param_1;
    u8* q = (u8*)lbl_802C579C;
    s32 r1 = fn_800D65E8(param_1, *(s16*)(p + 0x134), q[0x14], 0, 0, *(f32*)(q + 0x18), 0.0f);
    s32 r2 = fn_800D6904(param_1, *(s16*)(p + 0x134), q[0x14], 0, 0);
    (*(s16*)(p + 0x134))++;
    if (r1 == 1 && r2 == 1) {
        *(s16*)(p + 0x134) = 0;
        *(u8*)(*(u8**)(p + 0xd0) + 0xb0) = 1;
        p[0xfa] = (s32)fn_80116064(5.0f);
        if (p[0xfa] > 4) {
            p[0xfa] = 4;
        }
        p[0xf9] = ((u8*)lbl_802C579C)[0x23] + p[0xfa];
        p[0x138] = 0x1e;
        p[0xfb] = 0xff;
        p[0xdc] = 0;
        p[0x130] = 0xd;
    }
}

#pragma push
#pragma fp_contract off
extern "C" void fn_800D6024(u8* p) {
    if (p[0x138] != 0) {
        p[0x138]--;
        return;
    }
    if (p[0xfb] == 0xff) {
        dNavi_startSe(0x41, 0);
        p[0xfb] = p[0xfa];
    }
    p[0xdc]++;
    if (p[0xdc] > 4) {
        p[0xdc] = 0;
    }
    (*(J2DPane**)(p + 0xd0))->move(*(f32*)(p + 0xd4) + 71.0f * p[0xdc], *(f32*)(p + 0xd8));
    p[0x138] = 2;
    p[0xf9]--;
    if (p[0xf9] == 0) {
        for (int i = 0; i < 5; i++) {
            if (i != p[0xfa]) {
                ((u8**)(p + 0x90))[i][0xb0] = 0;
                ((u8**)(p + 0xa4))[i][0xb0] = 0;
            }
        }
        p[0xf8] = 1;
        dNavi_startSe(0x3f, 0);
        p[0x138] = 0x1e;
        p[0x130] = 0xe;
    }
}
#pragma pop

extern "C" void fn_800D61D0(char* p) {
    if (*(u8*)(p + 0x138) != 0) {
        (*(u8*)(p + 0x138))--;
    } else {
        fn_8002FB68(lbl_80231428[((u8*)lbl_802B7CA0)[0x1419]], *(u8*)(p + 0xfa));
        lbl_802FEE42 = *(u8*)(p + 0xfa);
        *(u8*)(p + 0x138) = 0x3c;
        p[0x130] = 0xf;
    }
}

extern "C" void fn_800D624C(char* param_1) {
    if (*(u8*)(param_1 + 0x138) != 0) {
        (*(u8*)(param_1 + 0x138))--;
        return;
    }
    *(u32*)(lbl_802BB0FC + 0x104) |= 4;
    param_1[0x130] = 0;
}

extern "C" void fn_800D6284(void) {
}

extern "C" void fn_800D6288(char* param_1) {
    if (*(u8*)(param_1 + 0xf8) != 0) {
        ((NaviAnmPlayer*)(param_1 + 0xf0))->play();
        fn_8017A4F8(*(void**)(param_1 + 8));
    }
}

extern "C" void fn_800D6308(NaviState_800D6308* p) {
    (p->*lbl_802899D4[((u8*)p)[0x137]])();
}

extern "C" void* fn_8015A90C(unsigned long);
extern "C" void fn_8010D1DC(void*);
extern "C" void fn_800C5444(void*, int);
extern "C" void fn_800D6340(char* p) {
    if (*(void**)(p + 0x20) == 0) {
        void** o = (void**)fn_8015A90C(0xd8);
        if (o != 0) {
            o[0] = lbl_80289A64;
            o[1] = lbl_8027EC78;
            o[1] = lbl_8028EFB0;
        }
        *(void***)(p + 0x20) = o;
        *(void**)(*(char**)(p + 0x20) + 0xc) = *(void**)(p + 0xc);
        fn_8010D1DC(*(void**)(p + 0x20));
    }
    fn_800C5444(*(void**)(p + 0x18), 0);
    p[0x137] = 1;
}

extern void* lbl_8028EFB0[];
extern "C" void* fn_800D63D4(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8028EFB0;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8027EC78;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void fn_800D6430(char* param_1) {
    if (fn_8010E8CC(*(void**)(param_1 + 0x20)) == 1) {
        fn_800C55B8(*(void**)(param_1 + 0x18), *(*(u8**)(param_1 + 0x20) + 0xd7));
        param_1[0x137] = 2;
    }
}

extern "C" void fn_8010EC3C(void*);
extern "C" void fn_800C55B8(void*, u8);
extern "C" void fn_800D6484(char* param_1) {
    if (*(void**)(param_1 + 0x20) != 0) {
        fn_8010EC3C(*(void**)(param_1 + 0x20));
    }
    fn_800C55B8(*(void**)(param_1 + 0x18), *(*(u8**)(param_1 + 0x20) + 0xd7));
    if (*(*(u8**)(param_1 + 0x20) + 0xd6) == 1) {
        param_1[0x137] = 3;
    }
}

extern "C" unsigned char fn_8010EA18(void*);
extern "C" void fn_801103DC(void*);
extern char lbl_802BB0FC[];
extern "C" void fn_800D64E4(char* p) {
    if (fn_8010EA18(*(void**)(p + 0x20)) == 1) {
        if (*(void**)(p + 0x20) != 0) {
            fn_801103DC(*(void**)(p + 0x20));
            DtorVObj_800D64E4* o = *(DtorVObj_800D64E4**)(p + 0x20);
            if (o != 0) {
                o->Destroy(1);
            }
            *(void**)(p + 0x20) = 0;
        }
        *(unsigned int*)(lbl_802BB0FC + 0xf8) |= 0x400;
        *(unsigned char*)(p + 0x130) = 0;
    }
}

extern void* lbl_80283F48[];
extern "C" void* fn_800D6574(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80283F48;
        if ((s32)ptr + (unsigned)0x4 != 0) {
            ((void**)(ptr))[1] = lbl_8028EFB0;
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

extern "C" int fn_800D65E8(void* param_1, s16 param_2, u8 param_5, s32 unused, s32 param_7, f32 param_3, f32 param_4) {
    u8* p = (u8*)param_1;
    if (param_2 < 0) {
        return 0;
    }
    s32 idx = param_2;
    s32 max = param_5;
    if (idx > max) {
        return 1;
    }
    f32 t = fn_800D6DE8((char*)param_1, max, idx);
    f32 d = t * (param_4 - param_3);
    (*(VObj_800BD938**)(p + 0x24))->v4(*(f32*)(p + 0x28), *(f32*)(p + 0x2c) + (param_3 + d));
    if (param_7 != 2) {
        if (param_7 == 1) {
            t = lbl_80300FDC - t;
        }
        (*(VObj_800BD938**)(p + 0x24))->v9((s32)((f32)*(u8*)(p + 0x30) * t));
    }
    return 0;
}

extern "C" int fn_800D6700(void* self, s16 frame, u8 duration, s32 curve, s32 fade, f32 startX, f32 endX, f32 startY, f32 endY) {
    u8* p = (u8*)self;
    if (frame < 0) return 0;
    if (frame > duration) return 1;
    f32 rate = fn_800D6DE8((char*)p, (u8)duration, (s16)frame);
    VObj_800BD938* pane = *(VObj_800BD938**)(p + 0x44);
    f32 x = rate * (endX - startX);
    f32 y = rate * (endY - startY);
    pane->v4(*(f32*)(p + 0x4c) + (startX + x), *(f32*)(p + 0x50) + (startY + y));
    (*(VObj_800BD938**)(p + 0x80))->v4(*(f32*)(p + 0x88) + (startX + x), *(f32*)(p + 0x8c) + (startY + y));
    if (fade != 2) {
        if (fade == 1) rate = lbl_80300FDC - rate;
        (*(VObj_800BD938**)(p + 0x44))->v9((s32)(p[0x48] * rate));
        (*(VObj_800BD938**)(p + 0x80))->v9((s32)(p[0x84] * rate));
        int side = p[0x5e];
        f32 alpha = (p + 0x5c)[side];
        ((VObj_800BD938**)(p + 0x54))[side]->v9((s32)(alpha * rate));
    }
    return 0;
}

extern "C" int fn_800D6904(void* param_1, s16 param_2, u8 param_3, s32 param_4, s32 param_5) {
    u8* p = (u8*)param_1;
    f32 f;
    if (param_2 < 0) {
        return 0;
    }
    if (param_2 > param_3) {
        return 1;
    }
    f = fn_800D6DE8((char*)param_1, param_3, param_2);
    if (param_5 != 2) {
        if (param_5 == 1) {
            f = lbl_80300FDC - f;
        }
        ((VObj_800BD938*)*(void**)(p + p[0x5e] * 4 + 0x54))->v9((s32)(f * (f32)p[p[0x5e] + 0x5c]));
    }
    return 0;
}

extern float lbl_80300FDC;
extern "C" int fn_800D69D4(char* param_1, short param_2, u8 param_3, int param_4, int param_5) {
    float f;
    if (param_2 < 0) {
        return 0;
    }
    if (param_2 > param_3) {
        return 1;
    }
    f = fn_800D6DE8(param_1, (u8)param_3, (short)param_2);
    if (param_5 != 2) {
        if (param_5 == 1) {
            f = lbl_80300FDC - f;
        }
        (*(VObj_800D69D4**)(param_1 + 0x80))->v7((int)((float)*(u8*)(param_1 + 0x84) * f));
    }
    return 0;
}

extern "C" int fn_800D6A94(void* self, s16 frame, u8 duration, s32 curve, s32 fade, f32 start, f32 end) {
    char* p = (char*)self;
    s32 i;
    if (frame < 0) return 0;
    if (frame > duration) return 1;
    f32 rate = fn_800D6DE8(p, duration, frame);
    f32 offset = rate * (end - start);
    for (i = 0; i < 4; i++) {
        (*(VObj_800BD938**)(p + i * 4 + 0xfc))->v4(*(f32*)(p + i * 4 + 0x110) + (start + offset), *(f32*)(p + i * 4 + 0x120));
    }
    if (fade != 2) {
        if (fade == 1) rate = lbl_80300FDC - rate;
        for (i = 0; i < 4; i++) {
            if (*(u32*)(lbl_802B7CA0 + 0x3440) & (1 << i)) {
                f32 alpha = ((u8*)p + 0x10c)[i];
                (*(VObj_800BD938**)(p + i * 4 + 0xfc))->v9((s32)(alpha * rate));
            }
        }
    }
    return 0;
}

extern "C" void fn_800D6C70(char* p) {
    VObj_800D6C70* obj;
    obj = *(VObj_800D6C70**)(p + 0x8);
    if (obj != nullptr) {
        obj->d0(1);
    }
    obj = *(VObj_800D6C70**)(p + 0x1c);
    if (obj != nullptr) {
        obj->d0(1);
    }
    obj = *(VObj_800D6C70**)(p + 0xf0);
    if (obj != nullptr) {
        obj->d0(1);
    }
    (*(VObj_800D6C70**)(p + 0x10))->d7();
    s8 flag = *(s8*)(lbl_802C579C + 0x4);
    if (flag >= 0) {
        s32 n = *(s32*)(lbl_802C579C + 0x8) - 1;
        *(s32*)(lbl_802C579C + 0x8) = n;
        if (n == 0) {
            mDoHIO_deleteChild(g_mDoHIO_root + 4, flag);
            lbl_802C579C[0x4] = -1;
        }
    }
}

extern "C" void* fn_800D6D48(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80283F48;
        if ((s32)ptr + (unsigned)0x4 != 0) {
            ((void**)(ptr))[1] = lbl_8028EB48;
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

extern "C" void* fn_800D6DBC(void* param_1, void* param_2) {
    return fn_8015FDA8(param_2, *(void**)((u8*)param_1 + 0x10));
}

extern char lbl_802B7CA0[];
extern f32 lbl_80300FD8;
extern "C" void fn_80179CB4(void*, void*, f32, f32);
extern "C" void fn_800D7010(void* param_1) {
    VObj_800A1A64* obj = *(VObj_800A1A64**)(lbl_802B7CA0 + 0x1394);
    obj->v3();
    f32 c = lbl_80300FD8;
    fn_80179CB4(*(void**)((char*)param_1 + 4), obj, c, c);
}

extern "C" void* fn_800D7074(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80289AD0;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}
extern u32 g_NaviCameraOrder;
