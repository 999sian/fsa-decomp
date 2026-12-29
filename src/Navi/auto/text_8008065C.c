#include "types.h"
extern u8 lbl_802BB0FC[];
extern u8 lbl_802C5144[];
extern u8 g_mDoHIO_root[];

extern "C" int fn_80020EA4(u8* p, int q);
extern "C" void* fn_8008090C(u8* p);
extern "C" int fn_800183AC(u8* p, void* f, void* q);
extern "C" int fn_80081BA0(u8* p);
extern "C" void fn_80081308();
extern u8 lbl_802FCC10;
extern "C" char fn_8000D6F4(void*);
extern "C" void fn_801C5D74(void* p, void* q);
extern void* g_dPa_control;
extern u16 lbl_801FA1CC[];
extern "C" void* dPa_control_set(void* a, int b, u16 c, void* d, void* e, void* f, int g, int h, int i, int j, int k);
extern "C" void* fn_801324FC(void* a, void* b, void* c);
extern void* lbl_80283038[];
extern "C" void fn_80083D50(u8* p, void* q);
extern "C" void* fn_800638A4(void* a, void* b, void* c, s32 d);
extern "C" void* JUTAssertion_getSDevice(void);
extern "C" void JUTAssertion_showAssert_f(void* a, void* b, s32 c, ...);
extern "C" void fn_80007AB8(void* a, s32 b, ...);
extern "C" s32 fn_8000E124(void* a, void* b, void* c, s32 d, s32 e, s32 f, s32 g, f32 h);
extern "C" u8 lbl_802B7CA0[];
extern "C" u8 lbl_802FCC18;
extern "C" u8 lbl_802FCC1C;
extern "C" u8 lbl_802830C8[];
extern "C" u8 lbl_80283548[];
extern "C" const f32 lbl_80300904;
extern u8 lbl_80283020[];
extern u16 lbl_801FA234[];
extern "C" void OSPanic(void*, int, void*, ...);
extern "C" int fn_8000DABC(void*, void*, void*, int, u16, f32, s16, s16);
extern u8 lbl_80283020[];
extern u16 lbl_801FA204[];
extern "C" void OSPanic(void*, int, void*, ...);
extern "C" int fn_8000DABC(void*, void*, void*, int, u16, f32, s16, s16);

struct StateObj_80082364;
typedef BOOL (StateObj_80082364::*StateFunc_80082364)(void*);
struct StateObj_80082364 {
    u8 pad_0[0x2f5];
    u8 m_2f5;
    u8 pad_2f6[0x62];
    u8** m_358;
    u8 pad_35c[0x104];
    s8 m_460;
    u8 pad_461[0x33];
    StateFunc_80082364 m_func;
};
extern StateFunc_80082364 lbl_80283238;

// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x8008065c-0x800868f4 (51 functions). split_file divides it into the game's real files.

extern void* lbl_80283B18[];
extern "C" void fn_8015AB1C(void* ptr);
extern "C" void* fn_800808C4(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80283B18;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void fn_800175B8(void* p);
extern "C" void fn_8003C2A4(void* p);
extern void* lbl_8027F6DC[];
extern void* lbl_8027FB48[];
extern void* lbl_8027FB70[];
extern void* lbl_8027FCA8[];
extern void* lbl_8027FCD0[];
extern void* lbl_8027FDCC[];
#pragma push
#pragma use_lmw_stmw off
extern "C" void* fn_8008090C(u8* p) {
    union { u8* a; u32 b; } u;
    u.a = p;
    u8* q = (u8*)u.b;
    fn_800175B8(p);
    *(void**)(q + 0x250) = lbl_8027F6DC;
    *(u32*)(q + 0x254) = 0;
    *(void**)(q + 0x250) = lbl_8027FCD0;
    *(u32*)(q + 0x258) = 0;
    *(void**)(q + 0x25c) = lbl_8027F6DC;
    *(u32*)(q + 0x260) = 0;
    *(void**)(q + 0x25c) = lbl_8027FCA8;
    *(u32*)(q + 0x264) = 0;
    *(void**)(q + 0x26c) = lbl_8027F6DC;
    *(u32*)(q + 0x270) = 0;
    *(void**)(q + 0x26c) = lbl_8027FB70;
    *(u32*)(q + 0x274) = 0;
    *(void**)(q + 0x278) = lbl_8027F6DC;
    *(u32*)(q + 0x27c) = 0;
    *(void**)(q + 0x278) = lbl_8027FCD0;
    *(u32*)(q + 0x280) = 0;
    *(void**)(q + 0x284) = lbl_8027F6DC;
    *(u32*)(q + 0x288) = 0;
    *(void**)(q + 0x284) = lbl_8027FCA8;
    *(u32*)(q + 0x28c) = 0;
    *(void**)(q + 0x294) = lbl_8027F6DC;
    *(u32*)(q + 0x298) = 0;
    *(void**)(q + 0x294) = lbl_8027FCD0;
    *(u32*)(q + 0x29c) = 0;
    fn_8003C2A4(p + 0x310);
    *(void**)(p + 0x360) = lbl_8027F6DC;
    *(u32*)(p + 0x364) = 0;
    *(void**)(p + 0x360) = lbl_8027FB48;
    *(u32*)(p + 0x368) = 0;
    *(void**)(p + 0x36c) = lbl_8027F6DC;
    *(u32*)(p + 0x370) = 0;
    *(void**)(p + 0x36c) = lbl_8027FCD0;
    *(u32*)(p + 0x374) = 0;
    *(void**)(p + 0x378) = lbl_8027F6DC;
    *(u32*)(p + 0x37c) = 0;
    *(void**)(p + 0x378) = lbl_8027FDCC;
    *(u32*)(p + 0x384) = 0;
    *(void**)(p + 0x394) = lbl_8027F6DC;
    *(u32*)(p + 0x398) = 0;
    *(void**)(p + 0x394) = lbl_8027FB48;
    *(u32*)(p + 0x39c) = 0;
    *(void**)(p + 0x3a0) = lbl_8027F6DC;
    *(u32*)(p + 0x3a4) = 0;
    *(void**)(p + 0x3a0) = lbl_8027FB70;
    *(u32*)(p + 0x3a8) = 0;
    *(void**)(p + 0x3b4) = lbl_8027F6DC;
    *(u32*)(p + 0x3b8) = 0;
    *(void**)(p + 0x3b4) = lbl_8027FB48;
    *(u32*)(p + 0x3bc) = 0;
    return p;
}
#pragma pop

extern "C" void* fn_80080A64(u8* p) {
    if (*(void**)(p + 0x3c0) == nullptr) {
        void* r;
        void* m = g_dPa_control;
        u16 id = lbl_801FA1CC[0];
        if (m != nullptr) {
            r = dPa_control_set(m, 1, id, p + 0x128, p + 0x13c, p + 0x144, 0xff, 0, 0, 0, 0);
        } else {
            r = nullptr;
        }
        *(void**)(p + 0x3c0) = r;
    }
    u8* e = *(u8**)(*(u8**)(*(u8**)(*(u8**)(p + 0x358) + 4) + 0x84) + 0xc) + (s8)p[0x459] * 0x30;
    u8* o = *(u8**)(p + 0x3c0);
    if (o != nullptr) {
        e = (u8*)fn_801324FC(e, o + 0x68, o + 0xa4);
    }
    return e;
}

extern "C" void fn_80080B1C(u8* p) {
    if (*(void**)(p + 0x3c4) == nullptr) {
        void* r;
        void* m = g_dPa_control;
        u16 id = lbl_801FA1CC[1];
        if (m != nullptr) {
            r = dPa_control_set(m, 1, id, p + 0x128, p + 0x13c, p + 0x144, 0xff, 0, 0, 0, 0);
        } else {
            r = nullptr;
        }
        *(void**)(p + 0x3c4) = r;
    }
    if (*(void**)(p + 0x3c8) == nullptr) {
        void* r;
        void* m = g_dPa_control;
        u16 id = lbl_801FA1CC[2];
        if (m != nullptr) {
            r = dPa_control_set(m, 1, id, p + 0x128, p + 0x13c, p + 0x144, 0xff, 0, 0, 0, 0);
        } else {
            r = nullptr;
        }
        *(void**)(p + 0x3c8) = r;
    }
    u8* e = *(u8**)(*(u8**)(*(u8**)(*(u8**)(p + 0x358) + 4) + 0x84) + 0xc) + (s8)p[0x45d] * 0x30;
    u8* o = *(u8**)(p + 0x3c4);
    if (o != nullptr) {
        fn_801324FC(e, o + 0x68, o + 0xa4);
    }
    e = *(u8**)(*(u8**)(*(u8**)(*(u8**)(p + 0x358) + 4) + 0x84) + 0xc) + (s8)p[0x45c] * 0x30;
    o = *(u8**)(p + 0x3c8);
    if (o != nullptr) {
        fn_801324FC(e, o + 0x68, o + 0xa4);
    }
    void* m = g_dPa_control;
    if (m != nullptr) {
        dPa_control_set(m, 1, 0xb9, p + 0x128, p + 0x13c, p + 0x144, 0xff, 0, 0, 0, 0);
    }
}

extern "C" void fn_80080CA8(u8* p) {
    if (*(void**)(p + 0x3cc) == nullptr) {
        void* r;
        void* m = g_dPa_control;
        u16 id = lbl_801FA1CC[3];
        if (m != nullptr) {
            r = dPa_control_set(m, 1, id, p + 0x128, p + 0x13c, p + 0x144, 0xff, 0, 0, 0, 0);
        } else {
            r = nullptr;
        }
        *(void**)(p + 0x3cc) = r;
    }
    if (*(void**)(p + 0x3d0) == nullptr) {
        void* r;
        void* m = g_dPa_control;
        u16 id = lbl_801FA1CC[4];
        if (m != nullptr) {
            r = dPa_control_set(m, 1, id, p + 0x128, p + 0x13c, p + 0x144, 0xff, 0, 0, 0, 0);
        } else {
            r = nullptr;
        }
        *(void**)(p + 0x3d0) = r;
    }
    u8* e = *(u8**)(*(u8**)(*(u8**)(*(u8**)(p + 0x358) + 4) + 0x84) + 0xc) + (s8)p[0x45d] * 0x30;
    u8* o = *(u8**)(p + 0x3cc);
    if (o != nullptr) {
        fn_801324FC(e, o + 0x68, o + 0xa4);
    }
    e = *(u8**)(*(u8**)(*(u8**)(*(u8**)(p + 0x358) + 4) + 0x84) + 0xc) + (s8)p[0x45c] * 0x30;
    o = *(u8**)(p + 0x3d0);
    if (o != nullptr) {
        fn_801324FC(e, o + 0x68, o + 0xa4);
    }
}

extern "C" void fn_80080DF8(u8* p) {
    if (*(void**)(p + 0x3d4) == nullptr) {
        void* r;
        void* m = g_dPa_control;
        u16 id = lbl_801FA1CC[5];
        if (m != nullptr) {
            r = dPa_control_set(m, 1, id, p + 0x128, p + 0x13c, p + 0x144, 0xff, 0, 0, 0, 0);
        } else {
            r = nullptr;
        }
        *(void**)(p + 0x3d4) = r;
    }
    if (*(void**)(p + 0x3d8) == nullptr) {
        void* r;
        void* m = g_dPa_control;
        u16 id = lbl_801FA1CC[6];
        if (m != nullptr) {
            r = dPa_control_set(m, 1, id, p + 0x128, p + 0x13c, p + 0x144, 0xff, 0, 0, 0, 0);
        } else {
            r = nullptr;
        }
        *(void**)(p + 0x3d8) = r;
    }
    u8* e = *(u8**)(*(u8**)(*(u8**)(*(u8**)(p + 0x358) + 4) + 0x84) + 0xc) + (s8)p[0x45d] * 0x30;
    u8* o = *(u8**)(p + 0x3d4);
    if (o != nullptr) {
        fn_801324FC(e, o + 0x68, o + 0xa4);
    }
    e = *(u8**)(*(u8**)(*(u8**)(*(u8**)(p + 0x358) + 4) + 0x84) + 0xc) + (s8)p[0x45c] * 0x30;
    o = *(u8**)(p + 0x3d8);
    if (o != nullptr) {
        fn_801324FC(e, o + 0x68, o + 0xa4);
    }
}

extern "C" void fn_80080F48(u8* p) {
    if (*(void**)(p + 0x3dc) == nullptr) {
        void* r;
        void* m = g_dPa_control;
        u16 id = lbl_801FA1CC[7];
        if (m != nullptr) {
            r = dPa_control_set(m, 1, id, p + 0x128, p + 0x13c, p + 0x144, 0xff, 0, 0, 0, 0);
        } else {
            r = nullptr;
        }
        *(void**)(p + 0x3dc) = r;
    }
    if (*(void**)(p + 0x3e0) == nullptr) {
        void* r;
        void* m = g_dPa_control;
        u16 id = lbl_801FA1CC[8];
        if (m != nullptr) {
            r = dPa_control_set(m, 1, id, p + 0x128, p + 0x13c, p + 0x144, 0xff, 0, 0, 0, 0);
        } else {
            r = nullptr;
        }
        *(void**)(p + 0x3e0) = r;
    }
    u8* e = *(u8**)(*(u8**)(*(u8**)(*(u8**)(p + 0x358) + 4) + 0x84) + 0xc) + (s8)p[0x45d] * 0x30;
    u8* o = *(u8**)(p + 0x3dc);
    if (o != nullptr) {
        fn_801324FC(e, o + 0x68, o + 0xa4);
    }
    e = *(u8**)(*(u8**)(*(u8**)(*(u8**)(p + 0x358) + 4) + 0x84) + 0xc) + (s8)p[0x45c] * 0x30;
    o = *(u8**)(p + 0x3e0);
    if (o != nullptr) {
        fn_801324FC(e, o + 0x68, o + 0xa4);
    }
}

extern u8 g_j3dSys[];
extern void* lbl_802FDC98;
extern u8 lbl_802EE58C[];
extern "C" void fn_8000CB28(void* a, s16 b);
extern "C" void fn_8000CA54(void* a, s16 b);
extern "C" void fn_8000CBFC(void* a, s16 b);
extern "C" BOOL fn_80081098(u8* p, s32 mode)
{
    if (mode == 0) {
        s32 idx = *(u16*)(p + 0x14);
        u8* w;
        u8* obj = *(u8**)(g_j3dSys + 0x38);
        u32 off;
        w = *(u8**)(obj + 0x14);
        off = idx * 0x30;
        fn_801C5D74(*(u8**)(*(u8**)(obj + 0x84) + 0xc) + off, lbl_802FDC98);
        if (idx == (s8)w[0x310]) {
            fn_8000CB28(lbl_802FDC98, -*(s16*)(w + 0x33a));
            fn_8000CA54(lbl_802FDC98, -*(s16*)(w + 0x33c));
            fn_8000CBFC(lbl_802FDC98, -*(s16*)(w + 0x33e));
        }
        if (idx == (s8)w[0x311]) {
            fn_8000CA54(lbl_802FDC98, -*(s16*)(w + 0x342));
            fn_8000CB28(lbl_802FDC98, (s16)*(s16*)(w + 0x340));
            fn_8000CBFC(lbl_802FDC98, (s16)*(s16*)(w + 0x344));
        }
        fn_801C5D74(lbl_802FDC98, *(u8**)(*(u8**)(obj + 0x84) + 0xc) + off);
        fn_801C5D74(lbl_802FDC98, lbl_802EE58C);
    }
    return TRUE;
}

extern "C" BOOL fn_800811B8(void);
extern "C" BOOL fn_800811B8(void)
{
    return TRUE;
}

extern "C" void fn_800811C0(u8* p1, u8* p2) {
    u32 i;
    s32 j;
    for (i = 0, j = 0; i < 8; i++, j += 8) {
        if (*(u16*)(p1 + (j + 0x16)) != 0) {
            u8* o = *(u8**)(p2 + 0x28);
            u8* q = *(u8**)(*(u8**)(g_j3dSys + 0x38) + 0x14);
            u8* r = ((u8* (*)(u8*, u32))(*(void***)o)[0x14])(o, i);
            *(f32*)(r + 0x1c) = *(f32*)(r + 0x1c) - *(f32*)(q + 0x424);
            *(f32*)(r + 0x20) = *(f32*)(r + 0x20) + *(f32*)(q + 0x428);
        }
    }
}

#pragma push
#pragma use_lmw_stmw off
extern "C" void fn_80081264(u8* p1, u8* p2) {
    s32 j;
    u8* base;
    u32 i;
    base = g_j3dSys;
    for (i = 0, j = 0; i < 8; i++, j += 8) {
        if (*(u16*)(p1 + (j + 0x16)) != 0) {
            u8* o = *(u8**)(p2 + 0x28);
            u8* q = *(u8**)(*(u8**)(base + 0x38) + 0x14);
            u8* r = ((u8* (*)(u8*, u32))(*(void***)o)[0x14])(o, i);
            *(f32*)(r + 0x1c) = *(f32*)(r + 0x1c) + *(f32*)(q + 0x424);
            *(f32*)(r + 0x20) = *(f32*)(r + 0x20) + *(f32*)(q + 0x428);
        }
    }
}
#pragma pop

extern "C" void fn_800813BC(void);
extern "C" void fn_80081308(void) {
    fn_800813BC();
}

extern u8 lbl_802FCC64[8];
extern "C" void fn_800827C4(u8*);
extern "C" BOOL daNpcIshi_setAnm(u8*, s32);
extern "C" s8 mDoHIO_createChild(void*, void*, void*);
extern "C" int fn_80081BA0(u8* p) {
	*(u8**)(lbl_802BB0FC + 0x30) = p;
	*(u8**)(p + 0x15c) = *(u8**)(*(u8**)(p + 0x358) + 4) + 0x24;
	fn_800827C4(p);
	daNpcIshi_setAnm(p, 0);
	*(u8*)(p + 0x2f5) = 0;
	*(u8*)(p + 0x46a) = 0;
	*(u8*)(p + 0x466) = 4;
	*(s16*)(p + 0x442) = 10;
	*(u8*)(p + 0x468) = 0;
	*(u8*)(p + 0x469) = 0;
	*(s16*)(p + 0x444) = 0;
	*(s16*)(p + 0x446) = 0;
	*(s16*)(p + 0x44a) = 0;
	*(s16*)(p + 0x44c) = 0;
	*(s16*)(p + 0x44e) = 0;
	*(u8*)(p + 0x46b) = 1;
	*(f32*)(p + 0x420) = 0.0f;
	*(f32*)(p + 0x424) = 0.0f;
	*(f32*)(p + 0x428) = 0.0f;
	*(u8*)(p + 0x2f7) = 0;
	*(u8*)(p + 0x2f8) = 0;
	*(s16*)(p + 0x2f0) = 0;
	*(s16*)(p + 0x2ee) = 0;
	*(f32*)(p + 0x2b8) = 7.0f;
	*(f32*)(p + 0x2bc) = 0.0f;
	*(f32*)(p + 0x2c0) = 7.0f;
	*(s16*)(p + 0x2d0) = 0x4000;
	*(s16*)(p + 0x2d2) = 0;
	*(s16*)(p + 0x2d4) = 0;
	*(f32*)(p + 0x2e4) = 0.0f;
	*(f32*)(p + 0x2e8) = 1.0f;
	*(u8*)(p + 0x2fc) = 0;
	if ((s8)lbl_802C5144[4] < 0) {
		lbl_802C5144[4] = mDoHIO_createChild(g_mDoHIO_root + 4, lbl_802FCC64, lbl_802C5144);
	}
	*(s32*)(lbl_802C5144 + 8) += 1;
	return 4;
}

extern "C" bool fn_8008325C(u8* param_1, u8* param_2, void* param_3, u16 param_4, s32 param_5, s32 param_6, f32 param_7);
extern "C" BOOL fn_80082364(StateObj_80082364* self) {
    if (self->m_460 == 0) {
        fn_8008325C((u8*)self, *(u8**)(self->m_358[1] + 4), (void*)0x2e, 2, 0, -1, lbl_80300904);
        self->m_460++;
    } else if (self->m_460 != -1 && (s32)self->m_2f5 == 1) {
        StateFunc_80082364 f = lbl_80283238;
        if (self->m_func != f) {
            if (self->m_func) {
                self->m_460 = -1;
                (self->*self->m_func)(0);
            }
            self->m_func = f;
            self->m_460 = 0;
            (self->*self->m_func)(0);
        }
    }
    return TRUE;
}

extern StateFunc_80082364 lbl_80283244;
extern "C" BOOL fn_8008247C(StateObj_80082364* self) {
    if (self->m_460 == 0) {
        fn_8008325C((u8*)self, *(u8**)(self->m_358[1] + 4), (void*)0x2f, 0, 0, -1, lbl_80300904);
        self->m_460++;
    } else if (self->m_460 != -1 && *((s8*)self + 0x46c) != 0) {
        StateFunc_80082364 f = lbl_80283244;
        if (self->m_func != f) {
            if (self->m_func) {
                self->m_460 = -1;
                (self->*self->m_func)(0);
            }
            self->m_func = f;
            self->m_460 = 0;
            (self->*self->m_func)(0);
        }
    }
    return TRUE;
}

extern StateFunc_80082364 lbl_80283250;
extern "C" BOOL fn_80082594(StateObj_80082364* self) {
    if (self->m_460 == 0) {
        fn_8008325C((u8*)self, *(u8**)(self->m_358[1] + 4), (void*)0x2c, 2, 0, -1, lbl_80300904);
        self->m_460++;
    } else if (self->m_460 != -1 && (s8)self->m_2f5 == 0) {
        StateFunc_80082364 f = lbl_80283250;
        if (self->m_func != f) {
            if (self->m_func) {
                self->m_460 = -1;
                (self->*self->m_func)(0);
            }
            self->m_func = f;
            self->m_460 = 0;
            (self->*self->m_func)(0);
        }
    }
    return TRUE;
}

extern StateFunc_80082364 lbl_8028325C;
extern "C" BOOL fn_800826AC(StateObj_80082364* self) {
    if (self->m_460 == 0) {
        fn_8008325C((u8*)self, *(u8**)(self->m_358[1] + 4), (void*)0x2D, 0, 0, -1, lbl_80300904);
        self->m_460++;
    } else if (self->m_460 != -1 && *((s8*)self + 0x46c) != 0) {
        StateFunc_80082364 f = lbl_8028325C;
        if (self->m_func != f) {
            if (self->m_func) {
                self->m_460 = -1;
                (self->*self->m_func)(0);
            }
            self->m_func = f;
            self->m_460 = 0;
            (self->*self->m_func)(0);
        }
    }
    return TRUE;
}

extern u8 g_mDoMtx_stack_now[];
extern "C" void fn_801C61AC(void* p, f32 x, f32 y, f32 z);
extern "C" void fn_8000C8A4(void* m, s32 a, s32 b, s32 c);
extern "C" void fn_801C5D74(void* p, void* q);
extern "C" void fn_800827C4(u8* p)
{
	u8* q = *(u8**)(*(u8**)(p + 0x358) + 4);
	*(f32*)(q + 0x18) = *(f32*)(p + 0x144);
	*(f32*)(q + 0x1c) = *(f32*)(p + 0x148);
	*(f32*)(q + 0x20) = *(f32*)(p + 0x14c);
	fn_801C61AC(g_mDoMtx_stack_now, *(f32*)(p + 0x128), *(f32*)(p + 0x12c), *(f32*)(p + 0x130));
	fn_8000C8A4(g_mDoMtx_stack_now, *(s16*)(p + 0x13c), *(s16*)(p + 0x13e), *(s16*)(p + 0x140));
	fn_801C5D74(g_mDoMtx_stack_now, *(u8**)(*(u8**)(p + 0x358) + 4) + 0x24);
}

#pragma push
#pragma use_lmw_stmw off
extern "C" int fn_80082854(u8* p, int index) {
    *(int*)(p + 0x3f8) = index;
    u8* base = lbl_80283020;
    u8* model;
    u8* entry = base + 0x248;
    entry += *(int*)(p + 0x3f8) * 12;
    *(u16*)(p + 0x440) = *(u16*)entry;
    model = (*(u8****)(p + 0x358))[1][1];
    *(void**)(p + 0x35c) = fn_800638A4(&lbl_802FCC10, (void*)(u32)lbl_801FA204[*(u16*)(p + 0x440)], lbl_802B7CA0 + 0x2200, 0x40);
    if (!*(void**)(p + 0x35c)) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), base + 0xa8, 0x6f5, &lbl_802FCC18, base + 0x2cc);
        OSPanic(base + 0xa8, 0x6f5, &lbl_802FCC1C);
    }
    if (!fn_8000DABC(p + 0x360, model + 0x58, *(void**)(p + 0x35c), 1, *(u16*)(entry + 2), *(f32*)(entry + 4), *(s16*)(entry + 8), *(s16*)(entry + 10))) {
        return 0;
    }
    *(s16*)(p + 0x42c) = 0;
    *(s16*)(p + 0x42e) = 0;
    return 1;
}

#pragma push
#pragma use_lmw_stmw off
extern "C" int fn_80082974(u8* p, s32 index) {
    u8* base = lbl_80283020;
    if (*(s32*)(p + 0x3f8) != index) {
        *(s32*)(p + 0x3f8) = index;
        u8* entry = base + 0x248;
        entry += *(s32*)(p + 0x3f8) * 12;
        *(u16*)(p + 0x440) = *(u16*)entry;
        u8* model = (*(u8****)(p + 0x358))[1][1];
        *(void**)(p + 0x35c) = fn_800638A4(&lbl_802FCC10, (void*)(u32)lbl_801FA204[*(u16*)(p + 0x440)], lbl_802B7CA0 + 0x2200, 0x40);
        if (!*(void**)(p + 0x35c)) {
            JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), base + 0xa8, 0x6f5, &lbl_802FCC18, base + 0x2cc);
            OSPanic(base + 0xa8, 0x6f5, &lbl_802FCC1C);
        }
        if (!fn_8000DABC(p + 0x360, model + 0x58, *(void**)(p + 0x35c), 1, *(u16*)(entry + 2), *(f32*)(entry + 4), *(s16*)(entry + 8), *(s16*)(entry + 10))) {
            return 0;
        }
        *(s16*)(p + 0x42c) = 0;
        *(s16*)(p + 0x42e) = 0;
        return 1;
    }
    return 1;
}
#pragma pop

extern "C" u16 lbl_801FA21C[];
extern "C" int fn_80082AA8(u8* p, int index) {
    *(int*)(p + 0x400) = index;
    u8* base = lbl_80283020;
    u8* model;
    u8* entry = base + 0x2dc;
    entry += *(int*)(p + 0x400) * 12;
    *(u16*)(p + 0x43c) = *(u16*)entry;
    model = *(u8**)(*(u8**)(p + 0x38c) + 4);
    *(void**)(p + 0x390) = fn_800638A4(&lbl_802FCC10, (void*)lbl_801FA21C[*(u16*)(p + 0x43c)], lbl_802B7CA0 + 0x2200, 0x40);
    if (!*(void**)(p + 0x390)) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), base + 0xa8, 0x743, &lbl_802FCC18, base + 0x378);
        OSPanic(base + 0xa8, 0x743, &lbl_802FCC1C);
    }
    if (!fn_8000DABC(p + 0x394, model + 0x58, *(void**)(p + 0x390), 1, *(u16*)(entry + 2), *(f32*)(entry + 4), *(s16*)(entry + 8), *(s16*)(entry + 10))) {
        return 0;
    }
    *(f32*)(p + 0x414) = 1.0f;
    p[0x464] = 0;
    *(f32*)(p + 0x410) = *(f32*)(*(u8**)(p + 0x398) + 0x10);
    return 1;
}

extern "C" int fn_80082BD4(u8* p, int index) {
    u8* base = lbl_80283020;
    if (*(int*)(p + 0x400) != index) {
        *(int*)(p + 0x400) = index;
        u8* entry = base + 0x2dc;
        entry += *(int*)(p + 0x400) * 12;
        *(u16*)(p + 0x43c) = *(u16*)entry;
        u8* model = *(u8**)(*(u8**)(p + 0x38c) + 4);
        *(void**)(p + 0x390) = fn_800638A4(&lbl_802FCC10, (void*)lbl_801FA21C[*(u16*)(p + 0x43c)], lbl_802B7CA0 + 0x2200, 0x40);
        if (!*(void**)(p + 0x390)) {
            JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), base + 0xa8, 0x743, &lbl_802FCC18, base + 0x378);
            OSPanic(base + 0xa8, 0x743, &lbl_802FCC1C);
        }
        if (fn_8000DABC(p + 0x394, model + 0x58, *(void**)(p + 0x390), 1, *(u16*)(entry + 2), *(f32*)(entry + 4), *(s16*)(entry + 8), *(s16*)(entry + 10))) {
            *(f32*)(p + 0x414) = 1.0f;
            p[0x464] = 0;
            *(f32*)(p + 0x410) = *(f32*)(*(u8**)(p + 0x398) + 0x10);
        }
    }
    return 1;
}

extern "C" int fn_80082D04(u8* p, int index) {
    *(int*)(p + 0x404) = index;
    u8* base = lbl_80283020;
    u8* model;
    u8* entry = base + 0x38c;
    entry += *(int*)(p + 0x404) * 12;
    *(u16*)(p + 0x43e) = *(u16*)entry;
    model = *(u8**)(*(u8**)(p + 0x3ac) + 4);
    *(void**)(p + 0x3b0) = fn_800638A4(&lbl_802FCC10, (void*)(u32)lbl_801FA234[*(u16*)(p + 0x43e)], lbl_802B7CA0 + 0x2200, 0x40);
    if (!*(void**)(p + 0x3b0)) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), base + 0xa8, 0x78e, &lbl_802FCC18, base + 0x41c);
        OSPanic(base + 0xa8, 0x78e, &lbl_802FCC1C);
    }
    if (!fn_8000DABC(p + 0x3b4, model + 0x58, *(void**)(p + 0x3b0), 1, *(u16*)(entry + 2), *(f32*)(entry + 4), *(s16*)(entry + 8), *(s16*)(entry + 10))) {
        return 0;
    }
    *(s16*)(p + 0x434) = 0;
    *(s16*)(p + 0x436) = 0;
    return 1;
}

#pragma push
#pragma use_lmw_stmw off
extern "C" int fn_80082E20(u8* p, s32 index) {
    u8* base = lbl_80283020;
    if (*(s32*)(p + 0x404) != index) {
        *(s32*)(p + 0x404) = index;
        u8* entry = base + 0x38c;
        entry += *(s32*)(p + 0x404) * 12;
        *(u16*)(p + 0x43e) = *(u16*)entry;
        u8* model = *(u8**)(*(u8**)(p + 0x3ac) + 4);
        *(void**)(p + 0x3b0) = fn_800638A4(&lbl_802FCC10, (void*)(u32)lbl_801FA234[*(u16*)(p + 0x43e)], lbl_802B7CA0 + 0x2200, 0x40);
        if (!*(void**)(p + 0x3b0)) {
            JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), base + 0xa8, 0x78e, &lbl_802FCC18, base + 0x41c);
            OSPanic(base + 0xa8, 0x78e, &lbl_802FCC1C);
        }
        if (fn_8000DABC(p + 0x3b4, model + 0x58, *(void**)(p + 0x3b0), 1, *(u16*)(entry + 2), *(f32*)(entry + 4), *(s16*)(entry + 8), *(s16*)(entry + 10))) {
            *(s16*)(p + 0x434) = 0;
            *(s16*)(p + 0x436) = 0;
        }
    }
    return 1;
}
#pragma pop

#pragma pop

extern u8 lbl_80283020[];
extern "C" void OSPanic(void*, int, void*, ...);
extern "C" int fn_8000DE00(void*, void*, void*, int, u16, f32, s16, s16);
#pragma push
#pragma use_lmw_stmw off
extern "C" int fn_80082F40(u8* p, s32 index) {
    struct Entry { u16 id; u16 mode; f32 speed; s16 start; s16 end; };
    struct DataPool {
        u8 pad0[0xa8];
        char fileName[0x430 - 0xa8];
        u16 ids[16];
        Entry entries[16];
        u8 pad1[0x51c - 0x450 - 16 * 12];
        char assertMsg[0x40];
    };
    struct Actor {
        u8 pad[0x468];
        int setAnm(s32 index) {
            *(int*)((u8*)this + 0x3fc) = index;
            DataPool* pool = (DataPool*)lbl_80283020;
            void* res;
            Entry* entry = pool->entries;
            u16* id = pool->ids;
            u8* model;
            entry += *(int*)((u8*)this + 0x3fc);
            *(u16*)((u8*)this + 0x43a) = entry->id;
            model = *(u8**)(*(u8**)((u8*)this + 0x38c) + 4);
            id += *(u16*)((u8*)this + 0x43a);
            res = fn_800638A4(&lbl_802FCC10, (void*)(u32)*id, lbl_802B7CA0 + 0x2200, 0x40);
            if (!res) {
                JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), pool->fileName, 0x7e6, &lbl_802FCC18, pool->assertMsg);
                OSPanic(pool->fileName, 0x7e6, &lbl_802FCC1C);
            }
            if (!fn_8000DE00((u8*)this + 0x3a0, model + 0x58, res, 1, entry->mode, entry->speed, entry->start, entry->end)) {
                return 0;
            }
            *(f32*)((u8*)this + 0x41c) = entry->speed;
            ((u8*)this)[0x465] = 0;
            *(f32*)((u8*)this + 0x418) = *(f32*)(*(u8**)((u8*)this + 0x3a4) + 0x10);
            return 1;
        }
    };
    return ((Actor*)p)->setAnm(index);
}

#pragma pop

#pragma push
#pragma use_lmw_stmw off
extern "C" int fn_80083050(u8* p, s32 index) {
    u8* base = lbl_80283020;
    s32 current = *(s32*)(p + 0x3fc);
    if (current == 2 && index == 1) {
        return 1;
    }
    if (current != index) {
        *(s32*)(p + 0x3fc) = index;
        void* res;
        u8* entry = base + 0x450;
        u16* ids = (u16*)(base + 0x430);
        entry += *(s32*)(p + 0x3fc) * 12;
        *(u16*)(p + 0x43a) = *(u16*)entry;
        u8* model = *(u8**)(*(u8**)(p + 0x38c) + 4);
        ids += *(u16*)(p + 0x43a);
        res = fn_800638A4(&lbl_802FCC10, (void*)(u32)*ids, lbl_802B7CA0 + 0x2200, 0x40);
        if (!res) {
            JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), base + 0xa8, 0x7e6, &lbl_802FCC18, base + 0x51c);
            OSPanic(base + 0xa8, 0x7e6, &lbl_802FCC1C);
        }
        if (fn_8000DE00(p + 0x3a0, model + 0x58, res, 1, *(u16*)(entry + 2), *(f32*)(entry + 4), *(s16*)(entry + 8), *(s16*)(entry + 10))) {
            *(f32*)(p + 0x41c) = *(f32*)(entry + 4);
            p[0x465] = 0;
            *(f32*)(p + 0x418) = *(f32*)(*(u8**)(p + 0x3a4) + 0x10);
        }
    }
    return 1;
}
#pragma pop

extern "C" bool fn_8008317C(u8* param_1, void* param_2) {
    u8* p = *(u8**)(*(u8**)(*(u8**)(param_1 + 0x358) + 4) + 4);
    void* r = fn_800638A4(&lbl_802FCC10, param_2, lbl_802B7CA0 + 0x2200, 0x40);
    if (r == 0) {
        void* uVar2 = JUTAssertion_getSDevice();
        JUTAssertion_showAssert_f(uVar2, lbl_802830C8, 0x809, (s32)&lbl_802FCC18, lbl_80283548);
        fn_80007AB8(lbl_802830C8, 0x809, (s32)&lbl_802FCC1C);
    }
    if (fn_8000E124(param_1 + 0x36c, p + 0x58, r, 1, 2, 0, -1, lbl_80300904) == 0) {
        return false;
    }
    param_1[0x46c] = 0;
    return true;
}

#pragma push
#pragma use_lmw_stmw off
extern "C" bool fn_8008325C(u8* param_1, u8* param_2, void* param_3, u16 param_4, s32 param_5, s32 param_6, f32 param_7) {
    void* r = fn_800638A4(&lbl_802FCC10, param_3, lbl_802B7CA0 + 0x2200, 0x40);
    if (r == 0) {
        void* uVar2 = JUTAssertion_getSDevice();
        JUTAssertion_showAssert_f(uVar2, lbl_802830C8, 0x819, (s32)&lbl_802FCC18, lbl_80283548);
        fn_80007AB8(lbl_802830C8, 0x819, (s32)&lbl_802FCC1C);
    }
    if (fn_8000E124(param_1 + 0x36c, param_2 + 0x58, r, 1, param_4, param_5, param_6, param_7) == 0) {
        return false;
    }
    param_1[0x46c] = 0;
    return true;
}
#pragma pop
extern "C" s32 fn_80083584(u8* p) {
    if (*(s8*)(p + 0x462) == 0) {
        (*(s8*)(p + 0x462))++;
    } else if (*(s8*)(p + 0x462) != -1) {
        fn_8000D6F4(p + 0x394);
    }
    return 1;
}

extern "C" BOOL fn_80083B80(void* param_1) {
    char* p = (char*)param_1;
    if (p[0x461] == 0) {
        p[0x461] = p[0x461] + 1;
    } else if (p[0x461] != -1) {
        float* sample;
        p[0x465] = fn_8000D6F4(p + 0x3a0);
        sample = *(float**)(p + 0x3a4);
        if (sample[3] < 0.0f) {
            if (*(float*)(p + 0x418) < sample[4]) {
                p[0x465] = 1;
            }
        } else if (sample[3] > 0.0f) {
            if (*(float*)(p + 0x418) > sample[4]) {
                p[0x465] = 1;
            }
        }
        *(float*)(p + 0x418) = (*(float**)(p + 0x3a4))[4];
    }
    return TRUE;
}

extern "C" void fn_80083C34(u8* p, s32 idx)
{
	s32* table;

	*(s32*)(p + 0x3ec) = idx;
	*(s32*)(p + 0x3f0) = 0;
	table = (s32*)lbl_80283038[*(s32*)(p + 0x3ec)];
	*(s32*)(p + 0x3f4) = table[*(s32*)(p + 0x3f0) * 2 + 1];
	fn_80083D50(p, (void*)table[*(s32*)(p + 0x3f0) * 2]);
}

extern "C" BOOL fn_80083C94(u8* p)
{
	if (*(s8*)(p + 0x463) != 0) {
		s32* table = (s32*)lbl_80283038[*(s32*)(p + 0x3ec)];
		s32 n = *(s32*)(p + 0x3f4);
		if (n == 0) {
			*(s32*)(p + 0x3f0) += 1;
			fn_80083D50(p, (void*)table[*(s32*)(p + 0x3f0) * 2]);
			*(s32*)(p + 0x3f4) = table[*(s32*)(p + 0x3f0) * 2 + 1];
		} else if (n > 0) {
			*(s32*)(p + 0x3f4) = n - 1;
			fn_80083D50(p, (void*)table[*(s32*)(p + 0x3f0) * 2]);
		} else {
			return 1;
		}
	}
	return 0;
}

extern "C" s16 fn_80116708(s16* p, s16 target, s16 rate, s16 maxStep, s16 minStep);
extern s16 lbl_801FA088[];
extern "C" void fn_800856CC(u8* p) {
    if (p[0x46a] == 0) {
        *(s16*)(p + 0x448) = lbl_801FA088[p[0x466]];
        *(s16*)(p + 0x44a) = *(s16*)(p + 0x448);
        p[0x46a]++;
        p[0x467] = p[0x466];
    } else if (p[0x46a] != -1) {
        if (p[0x467] != p[0x466]) {
            p[0x46a] = 0;
        }
        if (p[0x46a] == 1) {
            s16 rest;
            if (p[0x469] != 0) {
                rest = fn_80116708((s16*)(p + 0x446), *(s16*)(p + 0x448), *(s16*)(p + 0x442), 0x1000, 0x100);
                *(s16*)(p + 0x342) = *(s16*)(p + 0x446);
            } else {
                rest = fn_80116708((s16*)(p + 0x444), *(s16*)(p + 0x44a), *(s16*)(p + 0x442), 0x1000, 0x100);
                *(s16*)(p + 0x33c) = *(s16*)(p + 0x444);
            }
            if (rest == 0) {
                p[0x46a]++;
            }
        } else if (p[0x46a] == 2) {
            if (p[0x468] == 0 && p[0x469] == 0) {
                s16 rest = fn_80116708((s16*)(p + 0x446), *(s16*)(p + 0x448), *(s16*)(p + 0x442), 0x1000, 0x100);
                *(s16*)(p + 0x342) = *(s16*)(p + 0x446);
                *(s16*)(p + 0x33c) = *(s16*)(p + 0x444);
                if (rest == 0) {
                    p[0x46a]++;
                }
            }
        }
        p[0x467] = p[0x466];
        *(f32*)(p + 0x420) = *(s16*)(p + 0x444) / 4096.0f;
    }
    if (p[0x2fd] == 5) {
        *(s16*)(p + 0x44e) = *(s16*)(lbl_802C5144 + 0x100);
    } else {
        *(s16*)(p + 0x44e) = 0;
    }
    fn_80116708((s16*)(p + 0x44c), *(s16*)(p + 0x44e), *(s16*)(p + 0x442), 0x1000, 0x100);
    *(s16*)(p + 0x33e) = *(s16*)(p + 0x44c);
}

extern "C" void fn_80081328(void);
extern "C" void fn_80086710(void) {
    fn_80081328();
}

extern u8 lbl_802BB0FC[];
extern u8 lbl_802C5144[];
extern u8 g_mDoHIO_root[];
extern "C" void fn_800636F4(void*, void*, u32);
extern "C" void mDoHIO_deleteChild(void*, s8);
extern "C" BOOL fn_80086730(u8* p) {
    struct Obj {
        u8 pad[0x3c0];
        u8* em[9];
        void clearAll() {
            u8* e;
            int i;
            for (i = 0; i < 9; i++) {
                e = em[i];
                if (e != nullptr) {
                    *(u32*)(e + 0xf4) |= 1;
                    *(u32*)(e + 0x24) = 1;
                    em[i] = nullptr;
                }
            }
        }
    };
    *(u32*)(lbl_802BB0FC + 0x30) = 0;
    ((Obj*)p)->clearAll();
    fn_800636F4(&lbl_802FCC10, lbl_802B7CA0 + 0x2200, 0x40);
    u8* hio = lbl_802C5144;
    if (*(s8*)(hio + 4) >= 0 && --*(s32*)(hio + 8) == 0) {
        mDoHIO_deleteChild(g_mDoHIO_root + 4, *(s8*)(hio + 4));
        *(s8*)(hio + 4) = -1;
    }
    return TRUE;
}

extern "C" void fn_80085F24(void);
extern "C" void fn_80086838(void) {
    fn_80085F24();
}

extern "C" void fn_80081CD4(void);
extern "C" void fn_80086858(void) {
    fn_80081CD4();
}

extern "C" BOOL fn_80086878(void);
extern "C" BOOL fn_80086878(void)
{
    return TRUE;
}

extern void* lbl_80283AF0[];
extern void* lbl_80281904[];
extern "C" void* fn_80086880(void* param_1, s16 param_2) {
    if (param_1 != nullptr) {
        *(void**)param_1 = lbl_80283AF0;
        if ((s32)param_1 + 0x38 != 0) {
            *(void**)((char*)param_1 + 0x38) = lbl_80283B18;
        }
        if ((s32)param_1 + 0xc != 0) {
            *(void**)((char*)param_1 + 0xc) = lbl_80281904;
        }
        if (param_2 > 0) {
            fn_8015AB1C(param_1);
        }
    }
    return param_1;
}