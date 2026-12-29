#include "types.h"
extern "C" f32 fn_800BAA10(u8*, int, int, s32);
struct Screen_800B8204 {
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
    virtual void* search(u64);
};
extern u64 lbl_80287858[];
extern f32 lbl_80300C9C;
extern f32 lbl_80300CA0;
extern void* g_dPa_control;
extern "C" f32* fn_80177B10(void*);
extern "C" void* dPa_control_set(void*, u8, u16, f32*, void*, void*, u8, void*, void*, void*, void*);
struct VObj_800A1A64 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct VObj_800B98AC {
virtual void v0(int a);
};
struct VObj2_800B98AC {
virtual void v0();
virtual void v1();
virtual void v2();
virtual void v3();
virtual void v4();
virtual void v5();
virtual void v6();
virtual void v7();
};
struct VObj_800B95E4 {
    virtual void v0();
    virtual void v1();
    virtual void v2(f32 x, f32 y);
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void setAlpha(s32 alpha);
    virtual void v8();
    virtual void calcMtx();

    void scale(f32 x, f32 y) {
        scaleX = x;
        scaleY = y;
        calcMtx();
    }

    u8 pad4[0xc8];
    f32 scaleX;
    f32 scaleY;
};
struct Obj_800B72AC {
    u8 pad0[0x64];
    VObj_800B95E4* pane64[2];
    u8 alpha6c[2];
    u8 pad6e[0xa];
    VObj_800B95E4* pane78[2];
    u8 alpha80[2];
    u8 pad82[0x106];
    VObj_800B95E4* pane188[2];
    u8 alpha190[2];
    u8 pad192[0x1eb];
    u8 sel;
    u8 pad37e;
    u8 flag;
};

// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x800b0ee8-0x800bace4 (71 functions). split_file divides it into the game's real files.

extern char lbl_802FD2E8[4];
extern "C" int fn_801E41AC(char*, const char*, ...);
extern void* lbl_8028794C[];
extern "C" void fn_8015AB1C(void* ptr);
extern void* lbl_80287910[];
extern void* lbl_80286A30[];
extern unsigned char lbl_802313EC[];
extern u32 lbl_80287510[];
extern "C" void dNavi_startStreamVoice(u32 a);
extern "C" void dNavi_startSe(s32 a, s32 b);
extern "C" s32 fn_800BA298(u8* p, s32 a, s32 b, s32 c, s32 d);
extern unsigned char lbl_802C55A4[];
extern "C" int dNavi_getPlayingVoice(void);
extern "C" void fn_800B9570(u8* p);
extern "C" void fn_800B95E4(u8* p);
extern "C" void fn_800B9668(u8* p);
extern "C" void fn_800B6F64(u8* p);
extern "C" void fn_800B72AC(u8* p);
extern "C" void fn_800B7528(u8* p);
extern "C" void fn_800B78BC(u8* p, int a, int b);
extern "C" void fn_800B73D8(u8* p);
extern "C" void fn_800B6F18(u8* p);
extern char lbl_802B7CA0[];
extern u32 lbl_802BB0FC[];
extern u32 lbl_80287550[];
extern void* lbl_802FEC84;
extern "C" void fn_800B15E0(u8* p);
extern "C" void fn_8002F7C0(u32 a, s32 b);
struct NaviState_800B51F8;
typedef void (NaviState_800B51F8::*NaviStateFn_800B51F8)();
extern NaviStateFn_800B51F8 lbl_802876DC[];
extern "C" void fn_800B7234(u8* p);
extern "C" void fn_800B7448(u8* p);
extern "C" s32 fn_800B9D60(u8* p, s16 idx, u8 max, s32 unused, s32 mode, f32 a, f32 b);
extern f32 lbl_80300C88;
extern "C" void fn_800B9754(char* self);
extern "C" void fn_800B9588(u8* p);
extern "C" void fn_800B96D8(char* p);
extern "C" void fn_8017A4F8(void* p);
extern "C" void fn_80060794(void*, void*, void*, void*);
extern "C" void fn_800B10D4(u8* p);
extern "C" void fn_800B4D64(u8* p);
extern "C" void fn_800B48F8(u8* p);
extern "C" void fn_800B4E7C(u8* p);
extern "C" void fn_800B0EE8(u8* p) {
    *(void**)p = lbl_802FEC84;
    u8 v = (u8)lbl_802B7CA0[0x3fc] & 0xf;
    if (v >= 12) {
        v = 0;
    }
    p[0x387] = v % 4;
    p[0x388] = v / 4;
    p[0x386] = 0;
    p[0x60] = 0;
    p[0x3a0] = 0;
    p[0x3a1] = 0;
    p[0x385] = 1;
    p[0x384] = 0;
    p[0x39a] = 0;
    fn_800B15E0(p);
    fn_800B10D4(p);
    fn_800B4D64(p);
    fn_800B48F8(p);
    fn_800B4E7C(p);
    fn_800B95E4(p);
    p[0x39d] = 0;
    if (p[0x39b] != 0 && p[0x39c] != 0) {
        p[0x39d] = 1;
    }
    p[0x3a3] = 0;
    *(u32*)(p + 0x378) = 0;
    p[0x3a2] = 0;
}

extern "C" void fn_800B0FE8(u8* p) {
    p[0x3a0] = 0;
    p[0x3a1] = 0;
    if (p[0x39a] != 0) {
        u8 v = (u8)lbl_802B7CA0[0x3fc] & 0xf;
        if (v >= 12) {
            v = 0;
        }
        p[0x387] = v % 4;
        p[0x388] = v / 4;
        p[0x39a] = 0;
    }
    fn_800B10D4(p);
    fn_800B4D64(p);
    fn_800B95E4(p);
    fn_800B48F8(p);
    fn_800B4E7C(p);
    p[0x39d] = 0;
    if (p[0x39b] != 0 && p[0x39c] != 0) {
        p[0x39d] = 1;
    }
    p[0x3a3] = 0;
    *(u32*)(p + 0x378) = 0;
    p[0x3a2] = 0;
}

extern "C" void fn_800B4454(void) {}

extern "C" s32 fn_800B9A08(u8* p, s16 idx, u8 max, s32 curve, s32 fade, f32 x0, f32 x1, f32 y0, f32 y1);
extern "C" s32 fn_800B9C48(u8* p, s16 idx, u8 max, s32 curve, s32 fade, f32 x0, f32 x1);
extern "C" void fn_800B4458(u8* p);
extern "C" void fn_800B4D64(u8* p) {
    p[0x37c] = 0;
    (*(u8**)(p + 0x19c))[0xb0] = 0;
    (*(u8**)(p + 0x1b0))[0xb0] = 0;
    (*(u8**)(p + 0x1b4))[0xb0] = 0;
    (*(u8**)(p + 0x3c))[0xb0] = 0;
    fn_800B9A08(p, p[0x37c], lbl_802C55A4[0x14], 0, 0, 0.0f, 0.0f, *(f32*)(lbl_802C55A4 + 0x18), 0.0f);
    fn_800B9C48(p, p[0x37c], lbl_802C55A4[0x1c], 0, 0, *(f32*)(lbl_802C55A4 + 0x20), 0.0f);
    fn_800B9D60(p, p[0x37c], lbl_802C55A4[0x24], 0, 0, *(f32*)(lbl_802C55A4 + 0x28), 0.0f);
    if ((lbl_802BB0FC[0x10] & 2) != 0) {
        (*(u8**)(p + 0x1b0))[0xb0] = 1;
    } else if (((*(u32*)(lbl_802B7CA0 + 0x3f4) >> 11) & 1) != 0) {
        (*(u8**)(p + 0x1b4))[0xb0] = 1;
    }
    fn_800B4458(p);
}

extern "C" u8 fn_800B51E8(void*, int);
extern "C" void fn_800B97C0(u8*);
extern "C" void fn_800B9800(u8*);
extern "C" void* fn_800BA9E4(void** self, void* tex);
extern "C" void NaviMessage_setPicturePanes(void* self, int, int, int, int);
extern "C" void NaviMessage_writeText(void* self, void*, int, void*, int, u16, int, int);
extern unsigned char lbl_802873A8[];
extern float lbl_80300C8C;
#pragma opt_propagation off
extern "C" void fn_800B4E7C(u8* p) {
    u8* table = lbl_802873A8;
    if (p[0x399]) {
        if (p[0x39c]) p[0x60] = 1;
        else p[0x60] = 0;
    }
    *(u32*)(p + 0x3a4) = 0;
    int id = (lbl_802313EC + p[0x387])[p[0x388] * 4];
    if ((u16)(*(u16*)(lbl_802B7CA0 + 12) & (1 << fn_800B51E8(p, p[0x387] + p[0x388] * 4)))) {
        void* tex = fn_800BA9E4((void**)p, *(void**)((table + 0x120) + id * 4));
        void* pic = ((void**)(p + 0x78))[p[0x37d]];
        (*(void (***)(void*, void*, int))pic)[0x110 / 4](pic, tex, 0);
        NaviMessage_setPicturePanes(*(void**)(p + 12), 0, 0, 0, 0);
        u8* q = p + (p[0x37d]) * 4;
        NaviMessage_writeText(*(void**)(p + 12), *(void**)(q + 0x70), 0, *(void**)(q + 0x64), 0, ((u16*)(table + 0x150))[id], 0, 0);
    } else {
        void* tex = fn_800BA9E4((void**)p, table + 0x218);
        void* pic = ((void**)(p + 0x78))[p[0x37d]];
        (*(void (***)(void*, void*, int))pic)[0x110 / 4](pic, tex, 0);
        ((u8**)(p + 0x70))[p[0x37d]][0] = 0;
    }
    u8* row = p;
    for (int i = 0; i < 12; ++i, row += 4) {
        f32 scale = lbl_80300C8C;
        if (!p[0x60] && i == p[0x387] + p[0x388] * 4)
            scale = *(f32*)(lbl_802C55A4 + 0x10);
        ((VObj_800B95E4**)(row + 0xe4))[0]->scale(scale, scale);
        ((VObj_800B95E4**)(row + 0x114))[0]->scale(scale, scale);
    }
    u32 mode = (lbl_802BB0FC[16] >> 1) & 1;
    u8 level = ((u8(*)[12])(lbl_802B7CA0 + 0x93c))[mode][fn_800B51E8(p, p[0x387] + p[0x388] * 4)];
    if (!level) {
        ((u8**)(p + 0x188))[p[0x37d]][0xb0] = 0;
    } else {
        ((u8**)(p + 0x188))[p[0x37d]][0xb0] = 1;
        fn_801E41AC(((char**)(p + 0x194))[p[0x37d]], lbl_802FD2E8, (level - 1) * 10 + 50);
    }
    p[0x37e] = 0;
    p[0x37f] = 0;
    p[0x382] = 0;
    p[0x383] = 0;
    fn_800B78BC(p, fn_800B51E8(p, p[0x387] + p[0x388] * 4), p[0x381]);
    if (p[0x60] == 1) {
        fn_800B97C0(p);
    } else {
        fn_800B9800(p);
        if (p[0x398] == 1) {
            ((u8**)(p + 0x78))[p[0x37d]][0xb0] = 0;
            ((u8**)(p + 0x64))[p[0x37d]][0xb0] = 0;
        }
    }
}
#pragma opt_propagation reset

extern "C" unsigned char fn_800B51E8(void* self, int i) {
    return lbl_802313EC[i];
}

extern "C" void fn_800B51F8(NaviState_800B51F8* p) {
    ((u8*)p)[0x3a2] = 0;
    (p->*lbl_802876DC[*(u32*)((u8*)p + 0x378)])();
    fn_800B7234((u8*)p);
    fn_800B7448((u8*)p);
    fn_800B9754((char*)p);
    fn_800B9588((u8*)p);
    fn_800B96D8((char*)p);
    fn_8017A4F8(*(void**)((u8*)p + 8));
}

extern "C" void fn_800B562C(u8* p) {
    if (dNavi_getPlayingVoice() == 0) {
        if (p[0x39e] != 0) {
            p[0x39e]--;
        } else {
            dNavi_startStreamVoice(lbl_80287510[0]);
            *(u32*)(p + 0x378) = 0xb;
        }
    }
}

extern "C" void fn_800B5690(u8* p) {
    if (dNavi_getPlayingVoice() == 0) {
        *(s32*)(p + 0x394) = 0;
        p[0x38a] = 1;
        fn_800B9570(p);
        if ((u8)lbl_802B7CA0[0x141a] != 0) {
            (*(u8**)(p + 0x30))[0xb0] = 0;
            *(s32*)(p + 0x378) = 3;
        } else {
            p[0x3a2] = 2;
            if (p[0x399] != 0) {
                if (p[0x39c] != 0) {
                    (*(u8**)(p + 0x30))[0xb0] = 0;
                    p[0x386] = 0;
                    fn_800B9668(p);
                    (*(u8**)(p + 0x3c))[0xb0] = 1;
                    if (p[0x386] != 3) {
                        fn_8002F7C0(lbl_80287550[p[0x386]], 0);
                    } else {
                        dNavi_startStreamVoice(lbl_80287550[p[0x386]]);
                    }
                } else {
                    (*(u8**)(p + 0x30))[0xb0] = 1;
                }
            } else if (p[0x60] == 1) {
                (*(u8**)(p + 0x30))[0xb0] = 0;
                (*(u8**)(p + 0x3c))[0xb0] = 1;
                if (p[0x386] != 3) {
                    fn_8002F7C0(lbl_80287550[p[0x386]], 0);
                } else {
                    dNavi_startStreamVoice(lbl_80287550[p[0x386]]);
                }
            } else {
                if (p[0x39b] == 0) {
                    dNavi_startStreamVoice(0x2e);
                    p[0x38a] = 0;
                }
                (*(u8**)(p + 0x30))[0xb0] = 1;
                (*(u8**)(p + 0x3c))[0xb0] = 0;
            }
            *(s32*)(p + 0x378) = 4;
        }
    }
}

extern "C" void fn_800B583C(u8* p) {
    ((VObj_800B95E4**)(p + 0x188))[p[0x37d]]->setAlpha(0);
    ((u8*)((VObj_800B95E4**)(p + 0x78))[p[0x37d]])[0xb0] = 1;
    ((VObj_800B95E4**)(p + 0x78))[p[0x37d]]->setAlpha(0);
    ((u8*)((VObj_800B95E4**)(p + 0x64))[p[0x37d]])[0xb0] = 1;
    ((VObj_800B95E4**)(p + 0x64))[p[0x37d]]->setAlpha(0);
    ((u8*)((VObj_800B95E4**)(p + 0xe4))[p[0x387] + p[0x388] * 4])[0xb0] = 1;
    ((VObj_800B95E4**)(p + 0xe4))[p[0x387] + p[0x388] * 4]->setAlpha(0);
    ((u8*)((VObj_800B95E4**)(p + 0x114))[p[0x387] + p[0x388] * 4])[0xb0] = 1;
    ((VObj_800B95E4**)(p + 0x114))[p[0x387] + p[0x388] * 4]->setAlpha(0);
    f32* scale = (f32*)(lbl_802C55A4 + 0x30);
    ((VObj_800B95E4**)(p + 0xe4))[p[0x387] + p[0x388] * 4]->scale(*scale, *scale);
    ((VObj_800B95E4**)(p + 0x114))[p[0x387] + p[0x388] * 4]->scale(*scale, *scale);
    p[0x39e] = lbl_802C55A4[0x45];
}

extern "C" void fn_800B5A38(u8* p) {
    if (p[0x39e] != 0) {
        p[0x39e]--;
    } else {
        if (p[0x37c] == 0) {
            dNavi_startStreamVoice(0x3e);
            dNavi_startSe(0xb6, 0);
        }
        s32 r = fn_800BA298(p, p[0x37c], lbl_802C55A4[0x34], 0, 0);
        p[0x37c]++;
        if (r == 1 && dNavi_getPlayingVoice() == 0) {
            p[0x37c] = 0;
            p[0x39e] = lbl_802C55A4[0x45];
            *(s32*)(p + 0x378) = 2;
        }
    }
}

extern "C" s32 fn_800BA3EC(u8* p, s16 frame, u8 duration, s32 curve, s32 fade);
extern "C" void fn_800B5AF8(u8* p) {
    if (p[0x39e] != 0) {
        p[0x39e]--;
        return;
    }
    if (p[0x37c] == 0) {
        dNavi_startStreamVoice(lbl_80287510[p[0x387] + p[0x388] * 4]);
    }
    s32 a = fn_800BA3EC(p, p[0x37c], lbl_802C55A4[0x34], 0, 0);
    s32 b = fn_800B9D60(p, p[0x37c], lbl_802C55A4[0x24], 0, 0, *(f32*)(lbl_802C55A4 + 0x28), 0.0f);
    p[0x37c]++;
    if (a == 1 && b == 1 && dNavi_getPlayingVoice() == 0) {
        p[0x37c] = 0;
        *(s32*)(p + 0x394) = 0;
        p[0x38a] = 1;
        p[0x3a3] = 1;
        fn_800B9570(p);
        ((VObj_800B95E4**)(p + 0xe4))[p[0x387] + p[0x388] * 4]->scale(*(f32*)(lbl_802C55A4 + 0x10), *(f32*)(lbl_802C55A4 + 0x10));
        ((VObj_800B95E4**)(p + 0x114))[p[0x387] + p[0x388] * 4]->scale(*(f32*)(lbl_802C55A4 + 0x10), *(f32*)(lbl_802C55A4 + 0x10));
        (*(u8**)(p + 0x19c))[0xb0] = 1;
        *(u16*)(lbl_802B7CA0 + 0xa) |= 1 << lbl_802313EC[p[0x387] + p[0x388] * 4];
        if ((u8)lbl_802B7CA0[0x141a] != 0) {
            (*(u8**)(p + 0x30))[0xb0] = 0;
            *(s32*)(p + 0x378) = 3;
        } else {
            p[0x3a2] = 2;
            *(s32*)(p + 0x378) = 4;
        }
    }
}

extern "C" void fn_800B5CF0(u8* p) {
    if (*(u32*)(lbl_802B7CA0 + 0x3440) != 0) {
        if (p[0x60] == 1) {
            (*(u8**)(p + 0x30))[0xb0] = 0;
            (*(u8**)(p + 0x3c))[0xb0] = 1;
            if (p[0x386] != 3) {
                fn_8002F7C0(lbl_80287550[p[0x386]], 0);
            } else {
                dNavi_startStreamVoice(lbl_80287550[p[0x386]]);
            }
        } else {
            (*(u8**)(p + 0x30))[0xb0] = 1;
            (*(u8**)(p + 0x3c))[0xb0] = 0;
            if (p[0x51] != 1 && p[0x3a3] == 0) {
                dNavi_startStreamVoice(0x2e);
                p[0x38a] = 0;
            }
        }
        p[0x3a2] = 2;
        *(s32*)(p + 0x378) = 4;
    }
}

extern "C" void dNavi_startSe(s32 a, s32 b);
extern "C" s32 fn_800BA298(u8* p, s32 a, s32 b, s32 c, s32 d);
extern "C" void fn_800B68EC(u8* p) {
    if (dNavi_getPlayingVoice() == 0) {
        if (p[0x39e] != 0) {
            p[0x39e]--;
        } else {
            dNavi_startStreamVoice(lbl_80287510[0]);
            *(s32*)(p + 0x378) = 0x14;
        }
    }
}

extern "C" void fn_800B6950(u8* p) {
    if (dNavi_getPlayingVoice() == 0) {
        p[0x3a2] = 2;
        p[0x39e] = 8;
        *(s32*)(p + 0x378) = 0x15;
    }
}

extern "C" void fn_800B699C(u8* p) {
    if (p[0x39e] != 0) {
        p[0x39e]--;
        return;
    }
    p[0x39d] = 0;
    *(u8*)(*(u8**)(p + 0x30) + 0xb0) = 1;
    *(s32*)(p + 0x378) = 4;
}

extern "C" void fn_800B6D90(u8*);
extern "C" void fn_800B69D4(u8* p, int dx, int dy) {
    int x = p[0x387];
    int y = p[0x388];
    if (dx) {
        do {
            x += dx;
            if (x > 3) x = 0;
            else if (x < 0) x = 3;
        } while (!(u16)(*(u16*)(lbl_802B7CA0 + 0xc) & (1 << lbl_802313EC[x + y * 4])));
        if (x != p[0x387]) {
            dNavi_startSe(0xa1, 0);
            p[0x389] = p[0x387] + p[0x388] * 4;
            p[0x387] = x;
            fn_800B6D90(p);
        }
    }
    if (dy) {
        do {
            y += dy;
            if (y > 2) y = 0;
            else if (y < 0) y = 2;
        } while (!(u16)(*(u16*)(lbl_802B7CA0 + 0xc) & (1 << lbl_802313EC[x + y * 4])));
        if (y != p[0x388]) {
            dNavi_startSe(0xa1, 0);
            p[0x389] = p[0x387] + p[0x388] * 4;
            p[0x388] = y;
            fn_800B6D90(p);
        }
    }
}

extern "C" void fn_800B6E5C(u8*);
extern "C" void fn_800B6B48(u8* p, int dy) {
    u8 initial = p[0x386];
    int x = initial;
    if (!(u16)(*(u16*)(lbl_802B7CA0 + 0xc) & (1 << lbl_802313EC[initial]))) {
        for (x = 3; x >= 0; --x) {
            if ((u16)(*(u16*)(lbl_802B7CA0 + 0xc) & (1 << lbl_802313EC[x]))) break;
        }
    }
    if (dy) {
        int y = dy < 0 ? 2 : 0;
        while (!(u16)(*(u16*)(lbl_802B7CA0 + 0xc) & (1 << lbl_802313EC[x + y * 4]))) {
            y += dy;
            if (y > 2) y = 0;
            else if (y < 0) y = 2;
        }
        if (y != p[0x388] || x != p[0x387]) {
            dNavi_startSe(0xa1, 0);
            p[0x389] = p[0x387] + p[0x388] * 4;
            p[0x387] = x;
            p[0x388] = y;
            fn_800B6E5C(p);
        } else {
            dNavi_startSe(0xa1, 0);
            p[0x384] = 0;
            f32* scale = (f32*)(lbl_802C55A4 + 0x10);
            ((VObj_800B95E4**)(p + 0xe4))[p[0x387] + p[0x388] * 4]->scale(*scale, *scale);
            ((VObj_800B95E4**)(p + 0x114))[p[0x387] + p[0x388] * 4]->scale(*scale, *scale);
            if (!p[0x39d])
                dNavi_startStreamVoice(lbl_80287510[p[0x387] + p[0x388] * 4]);
            *(s32*)(p + 0x394) = 0;
            p[0x38a] = 1;
        }
    }
}

extern "C" void fn_800B6D90(u8* p) {
    if ((u16)(*(u16*)(lbl_802B7CA0 + 0xc) & (1 << lbl_802313EC[p[0x387] + p[0x388] * 4])) != 0) {
        p[0x384] = 0;
        dNavi_startStreamVoice(lbl_80287510[p[0x387] + p[0x388] * 4]);
        *(u32*)(p + 0x394) = 0;
    } else {
        p[0x384] = 1;
    }
    fn_800B73D8(p);
    fn_800B95E4(p);
    fn_800B6F18(p);
    if (p[0x38a] == 0) {
        p[0x38a] = 1;
    }
}

extern "C" void fn_800B6E5C(u8* p) {
    p[0x384] = 0;
    dNavi_startStreamVoice(lbl_80287510[p[0x387] + p[0x388] * 4]);
    *(u32*)(p + 0x394) = 0;
    fn_800B95E4(p);
    fn_800B78BC(p, fn_800B51E8(p, p[0x387] + p[0x388] * 4), p[0x381] ^ 1);
    fn_800B7528(p);
    fn_800B6F64(p);
    fn_800B72AC(p);
    if (p[0x38a] == 0) {
        p[0x38a] = 1;
    }
}

extern "C" void fn_800B6F18(u8* p) {
    if (p[0x37e] == 1) {
        fn_800B72AC(p);
    } else {
        p[0x37e] = 1;
    }
    fn_800B6F64(p);
}

extern "C" void* fn_800BA9E4(void**, void*);
extern "C" void NaviMessage_setPicturePanes(void*, int, int, int, int);
extern "C" void NaviMessage_writeText(void*, void*, int, void*, int, u16, int, int);
extern u8 lbl_802873A8[];
extern f32 lbl_80300C8C;
#pragma opt_propagation off
extern "C" void fn_800B6F64(u8* p) {
    u8* table = lbl_802873A8;
    int index = p[0x387] + p[0x388] * 4;
    int id = (lbl_802313EC + p[0x387])[p[0x388] * 4];
    if ((u16)(*(u16*)(lbl_802B7CA0 + 12) & (1 << lbl_802313EC[index]))) {
        void* tex = fn_800BA9E4((void**)p, ((void**)(table + 0x120))[id]);
        void* pic = ((void**)(p + 0x78))[p[0x37d] ^ 1];
        (*(void (***)(void*, void*, int))pic)[0x110 / 4](pic, tex, 0);
        NaviMessage_setPicturePanes(*(void**)(p + 12), 0, 0, 0, 0);
        u8* q = p + (p[0x37d] ^ 1) * 4;
        NaviMessage_writeText(*(void**)(p + 12), *(void**)(q + 0x70), 0, *(void**)(q + 0x64), 0, ((u16*)(table + 0x150))[id], 0, 0);
    } else {
        void* tex = fn_800BA9E4((void**)p, table + 0x218);
        void* pic = ((void**)(p + 0x78))[p[0x37d] ^ 1];
        (*(void (***)(void*, void*, int))pic)[0x110 / 4](pic, tex, 0);
        ((u8**)(p + 0x70))[p[0x37d] ^ 1][0] = 0;
    }
    ((VObj_800B95E4**)(p + 0xe4))[index]->scale(*(f32*)(lbl_802C55A4 + 0x10), *(f32*)(lbl_802C55A4 + 0x10));
    ((VObj_800B95E4**)(p + 0x114))[index]->scale(*(f32*)(lbl_802C55A4 + 0x10), *(f32*)(lbl_802C55A4 + 0x10));
    ((VObj_800B95E4**)(p + 0xe4))[p[0x389]]->scale(lbl_80300C8C, lbl_80300C8C);
    ((VObj_800B95E4**)(p + 0x114))[p[0x389]]->scale(lbl_80300C8C, lbl_80300C8C);
    u8 level = lbl_802B7CA0[0x93c + ((lbl_802BB0FC[16] >> 1) & 1) * 12 + lbl_802313EC[p[0x387] + p[0x388] * 4]];
    if (!level) {
        ((u8**)(p + 0x188))[p[0x37d] ^ 1][0xb0] = 0;
        return;
    }
    ((u8**)(p + 0x188))[p[0x37d] ^ 1][0xb0] = 1;
    fn_801E41AC(((char**)(p + 0x194))[p[0x37d] ^ 1], lbl_802FD2E8, (level - 1) * 10 + 50);
}
#pragma opt_propagation reset
extern unsigned char lbl_802C55A4[];
extern "C" int fn_800BA614(u8* p, s16 a, u8 b, int c);
extern "C" void fn_800B7234(u8* p) {
    if (p[0x37e] != 0) {
        s32 r = fn_800BA614(p, p[0x37f], lbl_802C55A4[0xc], 0);
        p[0x37f]++;
        if (r == 1) {
            p[0x37f] = 0;
            p[0x37e] = 0;
            p[0x37d] ^= 1;
        }
    }
}

extern "C" void fn_800B72AC(u8* self) {
    Obj_800B72AC* p = (Obj_800B72AC*)self;
    p->flag = 0;
    p->pane188[p->sel]->setAlpha(0);
    p->pane188[p->sel ^ 1]->setAlpha(p->alpha190[p->sel ^ 1]);
    p->pane78[p->sel]->setAlpha(0);
    p->pane78[p->sel ^ 1]->setAlpha(p->alpha80[p->sel ^ 1]);
    p->pane64[p->sel]->setAlpha(0);
    p->pane64[p->sel ^ 1]->setAlpha(p->alpha6c[p->sel ^ 1]);
    p->sel ^= 1;
}

extern "C" void fn_800B7528(u8* p);
extern "C" void fn_800B78BC(u8* p, int a, int b);
extern "C" void fn_800B73D8(u8* p) {
    if (p[0x382] == 1) {
        fn_800B7528(p);
    } else {
        p[0x382] = 1;
    }
    fn_800B78BC(p, fn_800B51E8(p, p[0x387] + p[0x388] * 4), p[0x381] ^ 1);
}

extern "C" void fn_800B7448(u8* p) {
    s32 r;

    if (p[0x382] != 0) {
        if (p[0x380] != 0) {
            r = fn_800B9D60(p, p[0x383], (u32)((u8*)lbl_802C55A4)[0xc] >> 1, 1, 0, *(f32*)((u8*)lbl_802C55A4 + 0x2c), lbl_80300C88);
        } else {
            r = fn_800B9D60(p, p[0x383], (u32)((u8*)lbl_802C55A4)[0xc] >> 1, 1, 1, lbl_80300C88, *(f32*)((u8*)lbl_802C55A4 + 0x2c));
        }
        p[0x383]++;
        if (r == 1) {
            p[0x383] = 0;
            if (p[0x380] == 0) {
                p[0x380] = 1;
                p[0x381] ^= 1;
            } else {
                p[0x382] = 0;
                p[0x385] = p[0x384];
            }
        }
    }
}

extern "C" void fn_800B8000(u8* p) {
    f32 pos[3];
    void* pane = (*(Screen_800B8204**)(p + 8))->search(0x705F6D617077ULL);
    f32 x = (*(f32*)(p + 0x18) + (fn_80177B10(((void**)(p + 0x84))[p[0x387] + p[0x388] * 4])[0] + fn_80177B10(pane)[0])) - lbl_80300C9C;
    f32 y = (*(f32*)(p + 0x1c) + (fn_80177B10(((void**)(p + 0x84))[p[0x387] + p[0x388] * 4])[1] + fn_80177B10(pane)[1])) - lbl_80300CA0;
    pos[0] = x;
    pos[1] = y;
    pos[2] = lbl_80300C88;
    if (g_dPa_control) dPa_control_set(g_dPa_control, 9, 0x7c, pos, 0, 0, 0xff, 0, 0, 0, 0);
    if (g_dPa_control) dPa_control_set(g_dPa_control, 9, 0x7d, pos, 0, 0, 0xff, 0, 0, 0, 0);
    if (g_dPa_control) dPa_control_set(g_dPa_control, 9, 0x7e, pos, 0, 0, 0xff, 0, 0, 0, 0);
    *(void**)(p + 0x3a4) = g_dPa_control ? dPa_control_set(g_dPa_control, 9, 0x7b, pos, 0, 0, 0xff, 0, 0, 0, 0) : 0;
}

#pragma use_lmw_stmw off
extern "C" void fn_800B8204(u8* p) {
    f32 pos[3];
    void* pane = (*(Screen_800B8204**)(p + 8))->search(0x00705F696E666F77ULL);
    void* item = (*(Screen_800B8204**)(p + 8))->search(lbl_80287858[p[0x386]]);
    f32 x = *(f32*)(lbl_802C55A4 + 0x3c) + ((*(f32*)(p + 0x18) + (fn_80177B10(item)[0] + fn_80177B10(pane)[0])) - lbl_80300C9C);
    f32 y = *(f32*)(lbl_802C55A4 + 0x40) + ((*(f32*)(p + 0x1c) + (fn_80177B10(item)[1] + fn_80177B10(pane)[1])) - lbl_80300CA0);
    pos[0] = x;
    pos[1] = y;
    pos[2] = lbl_80300C88;
    if (g_dPa_control) dPa_control_set(g_dPa_control, 9, 0x86, pos, 0, 0, 0xff, 0, 0, 0, 0);
    if (g_dPa_control) dPa_control_set(g_dPa_control, 9, 0x87, pos, 0, 0, 0xff, 0, 0, 0, 0);
}
#pragma use_lmw_stmw reset

extern "C" int fn_8002F87C(void);
extern "C" int dNavi_getPlayingVoice(void);
extern "C" void fn_8002F9B4(void);
extern "C" void fn_80130974(void* obj);
extern "C" void* fn_8015FDA8(void* a, void* b);
extern "C" void fn_800B9570(u8* p);
extern "C" void fn_800B83C0(u8* p) {
    if (fn_8002F87C() == 0 && dNavi_getPlayingVoice() == 0) {
        if (p[0x39e] != 0) {
            p[0x39e]--;
        } else {
            *(u32*)(p + 0x378) = 6;
        }
    }
}

extern "C" void fn_800B8420(u8* p) {
    if (dNavi_getPlayingVoice() == 0) {
        if ((*(u32*)(lbl_802B7CA0 + 0x3f4) & 1) == 0 && p[0x39f] == 2) {
            fn_8002F9B4();
        }
        if (*(u8**)(p + 0x3a4) != nullptr) {
            fn_80130974(*(void**)(p + 0x3a4));
            u8* obj = *(u8**)(p + 0x3a4);
            *(u32*)(obj + 0xf4) |= 1;
            *(u32*)(obj + 0x24) = 1;
        }
        p[0x3a0] = p[0x39f];
        *(u32*)(p + 0x378) = 7;
    }
}

extern f32 lbl_80300C90;
extern "C" s32 fn_800BA888(u8* p, s16 frame, u8 duration, s32 curve, s32 fade, f32 startOffsetY, f32 endOffsetY);
#pragma push
#pragma use_lmw_stmw off
extern "C" void fn_800B84B0(u8* p) {
    u8* hio = lbl_802C55A4;
    s32 a = fn_800B9A08(p, p[0x37c] - hio[0x44], hio[0x14], 0, 1, 0.0f, 0.0f, 0.0f, *(f32*)(hio + 0x18));
    s32 b = fn_800B9C48(p, p[0x37c], lbl_802C55A4[0x1c], 0, 1, 0.0f, *(f32*)(lbl_802C55A4 + 0x20));
    s32 c;
    if ((u16)(*(u16*)(lbl_802B7CA0 + 0xc) & (1 << fn_800B51E8(p, p[0x387] + p[0x388] * 4))) != 0) {
        c = fn_800B9D60(p, p[0x37c] - hio[0x44], lbl_802C55A4[0x24], 0, 1, 0.0f, *(f32*)(lbl_802C55A4 + 0x28));
    } else {
        c = 1;
    }
    s32 d = fn_800BA888(p, p[0x37c] - hio[0x44], lbl_802C55A4[0x24], 1, 0, *(f32*)(lbl_802C55A4 + 0x28), lbl_80300C90);
    p[0x37c]++;
    if (a == 1 && b == 1 && c == 1 && d == 1) {
        p[0x37c] = 0;
        *(s32*)(p + 0x378) = 8;
        p[0x3a1] = p[0x3a0];
    }
}
#pragma pop

extern "C" void fn_800B8634(void) {}

extern "C" void fn_800B8638(u8* p) {
    *(s32*)(p + 0x394) = *(s16*)(lbl_802C55A4 + 0x36);
    p[0x38a] = 0;
    fn_800B9570(p);
    p[0x3a2] = 2;
    if (p[0x60] == 1) {
        (*(u8**)(p + 0x30))[0xb0] = 0;
        (*(u8**)(p + 0x3c))[0xb0] = 1;
    } else {
        (*(u8**)(p + 0x30))[0xb0] = 1;
        (*(u8**)(p + 0x3c))[0xb0] = 0;
    }
    *(u32*)(p + 0x378) = 4;
}

extern "C" void fn_800B86CC(u8* p) {
    u8* hio = lbl_802C55A4;
    s32 a = fn_800B9A08(p, p[0x37c] - hio[0x44], hio[0x14], 0, 1, 0.0f, -*(f32*)(hio + 0x38), 0.0f, 0.0f);
    s32 b = fn_800B9C48(p, p[0x37c], lbl_802C55A4[0x1c], 0, 1, 0.0f, *(f32*)(lbl_802C55A4 + 0x20));
    s32 c;
    if ((u16)(*(u16*)(lbl_802B7CA0 + 0xc) & (1 << fn_800B51E8(p, p[0x387] + p[0x388] * 4))) != 0) {
        c = fn_800B9D60(p, p[0x37c] - hio[0x44], lbl_802C55A4[0x24], 0, 1, 0.0f, *(f32*)(lbl_802C55A4 + 0x28));
    } else {
        c = 1;
    }
    p[0x37c]++;
    if (a == 1 && b == 1 && c == 1) {
        p[0x37c] = 0;
        u32* state = lbl_802BB0FC;
        state[0x10] &= ~2;
        fn_800B4458(p);
        fn_800B48F8(p);
        fn_800B78BC(p, fn_800B51E8(p, p[0x387] + p[0x388] * 4), p[0x381]);
        u8 level = ((u8(*)[12])(lbl_802B7CA0 + 0x93c))[((state[0x10] >> 1) & 1)][fn_800B51E8(p, p[0x387] + p[0x388] * 4)];
        if (!level) {
            ((u8**)(p + 0x188))[p[0x37d]][0xb0] = 0;
        } else {
            ((u8**)(p + 0x188))[p[0x37d]][0xb0] = 1;
            fn_801E41AC(((char**)(p + 0x194))[p[0x37d]], lbl_802FD2E8, (level - 1) * 10 + 50);
        }
        *(s32*)(p + 0x378) = 13;
    }
}

extern "C" void fn_800B96CC(u8*);
#pragma use_lmw_stmw off
extern "C" void fn_800B8910(u8* p) {
    s32 a = fn_800B9A08(p, p[0x37c], lbl_802C55A4[0x14], 0, 0, *(f32*)(lbl_802C55A4 + 0x38), 0.0f, 0.0f, 0.0f);
    s32 b = fn_800B9C48(p, p[0x37c] - lbl_802C55A4[0x44], lbl_802C55A4[0x1c], 0, 0, *(f32*)(lbl_802C55A4 + 0x20), 0.0f);
    s32 c;
    if ((u16)(*(u16*)(lbl_802B7CA0 + 0xc) & (1 << fn_800B51E8(p, p[0x387] + p[0x388] * 4)))) {
        c = fn_800B9D60(p, p[0x37c], lbl_802C55A4[0x24], 0, 0, *(f32*)(lbl_802C55A4 + 0x28), 0.0f);
    } else {
        c = 1;
    }
    p[0x37c]++;
    if (a == 1 && b == 1 && c == 1) {
        p[0x37c] = 0;
        fn_800B96CC(p);
        (*(u8**)(p + 0x1b4))[0xb0] = 1;
        fn_800B9570(p);
        fn_800B95E4(p);
        if (p[0x60] == 1) {
            (*(u8**)(p + 0x30))[0xb0] = 0;
            (*(u8**)(p + 0x3c))[0xb0] = 1;
        }
        *(s32*)(p + 0x394) = *(s16*)(lbl_802C55A4 + 0x36);
        p[0x38a] = 0;
        p[0x3a2] = 2;
        *(s32*)(p + 0x378) = 4;
    }
}

extern char lbl_802FD2E8[4];
extern "C" int fn_801E41AC(char*, const char*, ...);
extern "C" void fn_800B8AB8(u8* p) {
    u8* hio = lbl_802C55A4;
    s32 a = fn_800B9A08(p, p[0x37c] - hio[0x44], hio[0x14], 0, 1, 0.0f, *(f32*)(hio + 0x38), 0.0f, 0.0f);
    s32 b = fn_800B9C48(p, p[0x37c], lbl_802C55A4[0x1c], 0, 1, 0.0f, *(f32*)(lbl_802C55A4 + 0x20));
    s32 c;
    if ((u16)(*(u16*)(lbl_802B7CA0 + 0xc) & (1 << fn_800B51E8(p, p[0x387] + p[0x388] * 4))) != 0) {
        c = fn_800B9D60(p, p[0x37c] - hio[0x44], lbl_802C55A4[0x24], 0, 1, 0.0f, *(f32*)(lbl_802C55A4 + 0x28));
    } else {
        c = 1;
    }
    p[0x37c]++;
    if (a == 1 && b == 1 && c == 1) {
        p[0x37c] = 0;
        u32* state = lbl_802BB0FC;
        state[0x10] |= 2;
        fn_800B4458(p);
        fn_800B48F8(p);
        fn_800B78BC(p, fn_800B51E8(p, p[0x387] + p[0x388] * 4), p[0x381]);
        u8 level = ((u8(*)[12])(lbl_802B7CA0 + 0x93c))[((state[0x10] >> 1) & 1)][fn_800B51E8(p, p[0x387] + p[0x388] * 4)];
        if (!level) {
            ((u8**)(p + 0x188))[p[0x37d]][0xb0] = 0;
        } else {
            ((u8**)(p + 0x188))[p[0x37d]][0xb0] = 1;
            fn_801E41AC(((char**)(p + 0x194))[p[0x37d]], lbl_802FD2E8, (level - 1) * 10 + 50);
        }
        *(s32*)(p + 0x378) = 15;
    }
}

extern "C" void fn_800B96CC(u8* p);
extern "C" void fn_800B8CF8(u8* p) {
    s32 a = fn_800B9A08(p, p[0x37c], lbl_802C55A4[0x14], 0, 0, -*(f32*)(lbl_802C55A4 + 0x38), 0.0f, 0.0f, 0.0f);
    s32 b = fn_800B9C48(p, p[0x37c] - lbl_802C55A4[0x44], lbl_802C55A4[0x1c], 0, 0, *(f32*)(lbl_802C55A4 + 0x20), 0.0f);
    s32 c;
    if ((u16)(*(u16*)(lbl_802B7CA0 + 0xc) & (1 << fn_800B51E8(p, p[0x387] + p[0x388] * 4)))) {
        c = fn_800B9D60(p, p[0x37c], lbl_802C55A4[0x24], 0, 0, *(f32*)(lbl_802C55A4 + 0x28), 0.0f);
    } else {
        c = 1;
    }
    p[0x37c]++;
    if (a == 1 && b == 1 && c == 1) {
        p[0x37c] = 0;
        (*(u8**)(p + 0x1b0))[0xb0] = 1;
        fn_800B96CC(p);
        fn_800B9570(p);
        fn_800B95E4(p);
        if (p[0x60] == 1) {
            (*(u8**)(p + 0x30))[0xb0] = 0;
            (*(u8**)(p + 0x3c))[0xb0] = 1;
        }
        *(s32*)(p + 0x394) = *(s16*)(lbl_802C55A4 + 0x36);
        p[0x38a] = 0;
        p[0x3a2] = 2;
        *(s32*)(p + 0x378) = 4;
    }
}

extern "C" void fn_800B9800(u8* p);
extern "C" f32 fn_80116064(f32 max);
extern "C" void fn_800B8EA4(u8* p) {
    if (fn_8002F87C() == 0 && dNavi_getPlayingVoice() == 0) {
        p[0x389] = p[0x387] + p[0x388] * 4;
        (*(u8**)(p + 0x30))[0xb0] = 1;
        p[0x387] = 0;
        p[0x388] = 0;
        fn_800B95E4(p);
        ((VObj_800B95E4**)(p + 0xe4))[p[0x387] + p[0x388] * 4]->scale(*(f32*)(lbl_802C55A4 + 0x10), *(f32*)(lbl_802C55A4 + 0x10));
        ((VObj_800B95E4**)(p + 0x114))[p[0x387] + p[0x388] * 4]->scale(*(f32*)(lbl_802C55A4 + 0x10), *(f32*)(lbl_802C55A4 + 0x10));
        fn_800B9800(p);
        fn_800B78BC(p, fn_800B51E8(p, p[0x387] + p[0x388] * 4), p[0x381] ^ 1);
        fn_800B7528(p);
        fn_800B6F64(p);
        fn_800B72AC(p);
        p[0x52] = (u8)fn_80116064((f32)p[0x51]);
        if (p[0x52] > p[0x51] - 1) {
            p[0x52] = p[0x51] - 1;
        }
        p[0x54] = p[0x52] + p[0x51] * 4;
        p[0x39e] = 30;
        p[0x53] = 0xff;
        p[0x55] = 0;
        *(u32*)(p + 0x378) = 0x11;
    }
}

#pragma use_lmw_stmw reset

#pragma dont_inline on
extern "C" void fn_800B915C(u8* p) {
    if (p[0x39e]) {
        p[0x39e]--;
        return;
    }
    p[0x55]++;
    if (p[0x55] >= p[0x51]) p[0x55] = 0;
    p[0x389] = p[0x387] + p[0x388] * 4;
    p[0x387] = p[0x55] % 4;
    p[0x388] = p[0x55] / 4;
    fn_800B95E4(p);
    dNavi_startSe(0xa1, 0);
    if (p[0x382] == 1) fn_800B7528(p);
    else p[0x382] = 1;
    int index = p[0x387] + p[0x388] * 4;
    fn_800B78BC(p, lbl_802313EC[index], p[0x381] ^ 1);
    fn_800B95E4(p);
    fn_800B6F18(p);
    p[0x39e] = 2;
    p[0x54]--;
    if (p[0x54] == 0) {
        p[0x39e] = 30;
        *(s32*)(p + 0x378) = 18;
    }
}

extern "C" void fn_800B929C(u8* p) {
    if (p[0x39e]) {
        p[0x39e]--;
        return;
    }
    dNavi_startSe(0x9f, 0);
    dNavi_startStreamVoice(lbl_80287510[p[0x387] + p[0x388] * 4]);
    ((u8*)lbl_802B7CA0)[0x3fc] = (((u8*)lbl_802B7CA0)[0x3fc] & 0xf0) | (u8)(p[0x387] + p[0x388] * 4);
    ((u8*)lbl_802B7CA0)[0x3fc] = (((u8*)lbl_802B7CA0)[0x3fc] & 15) | ((lbl_802BB0FC[16] & 2) << 3);
    (*(u8**)(p + 0x30))[0xb0] = 0;
    f32 pos[3];
    void* pane = (*(Screen_800B8204**)(p + 8))->search(0x705F6D617077ULL);
    f32 x = (*(f32*)(p + 0x18) + (fn_80177B10(((void**)(p + 0x84))[p[0x387] + p[0x388] * 4])[0] + fn_80177B10(pane)[0])) - lbl_80300C9C;
    f32 y = (*(f32*)(p + 0x1c) + (fn_80177B10(((void**)(p + 0x84))[p[0x387] + p[0x388] * 4])[1] + fn_80177B10(pane)[1])) - lbl_80300CA0;
    pos[0] = x;
    pos[1] = y;
    pos[2] = lbl_80300C88;
    if (g_dPa_control) dPa_control_set(g_dPa_control, 9, 0x7c, pos, 0, 0, 0xff, 0, 0, 0, 0);
    if (g_dPa_control) dPa_control_set(g_dPa_control, 9, 0x7d, pos, 0, 0, 0xff, 0, 0, 0, 0);
    if (g_dPa_control) dPa_control_set(g_dPa_control, 9, 0x7e, pos, 0, 0, 0xff, 0, 0, 0, 0);
    *(void**)(p + 0x3a4) = g_dPa_control ? dPa_control_set(g_dPa_control, 9, 0x7b, pos, 0, 0, 0xff, 0, 0, 0, 0) : 0;
    int index = p[0x387] + p[0x388] * 4;
    lbl_802B7CA0[0x1419] = *(index + lbl_802313EC);
    p[0x39f] = 1;
    *(s32*)(p + 0x378) = 5;
}

#pragma dont_inline reset
extern "C" void fn_800B9570(u8* param_1) {
    *(u8*)(*(u8**)(param_1 + 0x30) + 0xb0) = 1;
    *(u32*)(param_1 + 0x5c) = 0;
}

extern "C" void fn_800B9588(u8* param_1) {
    (*(s32*)(param_1 + 0x5c))++;
    if (*(s16*)(*(u8**)(param_1 + 0x58) + 6) <= *(s32*)(param_1 + 0x5c)) {
        *(s32*)(param_1 + 0x5c) -= *(s16*)(*(u8**)(param_1 + 0x58) + 6);
    }
    *(f32*)(*(u8**)(param_1 + 0x58) + 8) = *(s32*)(param_1 + 0x5c);
}

extern "C" void fn_800B95E4(u8* p) {
    f32 offX = *(f32*)(p + 0x38c) * p[0x387];
    f32 offY = *(f32*)(p + 0x390) * p[0x388];
    (*(VObj_800B95E4**)(p + 0x30))->v2(*(f32*)(p + 0x34) + offX, *(f32*)(p + 0x38) + offY);
}

extern "C" void fn_800B9668(u8* p) {
    f32 off = *(f32*)(p + 0x38c) * p[0x386];
    (*(VObj_800B95E4**)(p + 0x3c))->v2(*(f32*)(p + 0x40) + off, *(f32*)(p + 0x44));
}

extern "C" void fn_800B96CC(u8* p) {
    *(u32*)(p + 0x1bc) = 0;
}

extern "C" void fn_800B96D8(char* p) {
    if (*(u8*)(*(char**)(p + 0x1b0) + 0xb0) != 0 || *(u8*)(*(char**)(p + 0x1b4) + 0xb0) != 0) {
        *(s32*)(p + 0x1bc) += 1;
        char* q = *(char**)(p + 0x1b8);
        s32 c = *(s32*)(p + 0x1bc);
        if (c >= *(s16*)(q + 6)) {
            *(s32*)(p + 0x1bc) = c - *(s16*)(q + 6);
        }
        *(f32*)(*(char**)(p + 0x1b8) + 8) = *(s32*)(p + 0x1bc);
    }
}

extern "C" void fn_800B9754(char* self) {
    if (*(unsigned char*)(*(char**)(self + 0x19c) + 0xb0) != 0) {
        *(int*)(self + 0x1ac) += 1;
        char* p = *(char**)(self + 0x1a8);
        int v = *(int*)(self + 0x1ac);
        if (v >= *(short*)(p + 6)) {
            *(int*)(self + 0x1ac) = v - *(short*)(p + 6);
        }
        *(float*)(*(char**)(self + 0x1a8) + 8) = (float)*(int*)(self + 0x1ac);
    }
}

extern u32 lbl_802BB0FC[];
extern "C" void fn_80060794(void*, void*, void*, void*);
extern "C" void fn_800B97C0(u8* p) {
    (*(u8**)(p + 0x1c0))[0xb0] = 0;
    (*(u8**)(p + 0x64))[0xb0] = 0;
    (*(u8**)(p + 0x78))[0xb0] = 0;
    (*(u8**)(p + 0x188))[0xb0] = 0;
    (*(u8**)(p + 0x68))[0xb0] = 0;
    (*(u8**)(p + 0x7c))[0xb0] = 0;
    (*(u8**)(p + 0x18c))[0xb0] = 0;
}

extern "C" void fn_800B9800(u8* p) {
    u8 one = 1;
    (*(u8**)(p + 0x1c0))[0xb0] = one;
    (*(u8**)(p + 0x64))[0xb0] = one;
    (*(u8**)(p + 0x78))[0xb0] = one;
    (*(u8**)(p + 0x68))[0xb0] = one;
    (*(u8**)(p + 0x7c))[0xb0] = one;
    if ((u8)lbl_802B7CA0[((lbl_802BB0FC[0x10] >> 1) & 1) * 0xc + ((u8(*)[4])lbl_802313EC)[p[0x388]][p[0x387]] + 0x93c] == 0) {
        ((u8**)(p + 0x188))[p[0x37d]][0xb0] = 0;
    } else {
        ((u8**)(p + 0x188))[p[0x37d]][0xb0] = one;
    }
}

extern "C" void fn_80130974(void* p);
extern "C" void fn_800B98AC(u8* p) {
    VObj_800B98AC* obj;
    u8* q;

    obj = *(VObj_800B98AC**)(p + 0x8);
    if (obj != 0) {
        obj->v0(1);
    }
    obj = *(VObj_800B98AC**)(p + 0x1a8);
    if (obj != 0) {
        obj->v0(1);
    }
    obj = *(VObj_800B98AC**)(p + 0x58);
    if (obj != 0) {
        obj->v0(1);
    }
    (*(VObj2_800B98AC**)p)->v7();
    if (*(void**)(p + 0x3a4) != 0) {
        fn_80130974(*(void**)(p + 0x3a4));
        q = *(u8**)(p + 0x3a4);
        *(u32*)(q + 0xf4) |= 1;
        *(u32*)(q + 0x24) = 1;
    }
}

extern "C" void* fn_800B9970(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80287910;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_80286A30;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void fn_800B99CC(u8* p) {
    char* base = lbl_802B7CA0 + 0x1424;
    fn_80060794(base, base + 0x204, base + 0x208, p + 4);
}

extern "C" s32 fn_800B9A08(u8* p, s16 idx, u8 max, s32 curve, s32 fade, f32 x0, f32 x1, f32 y0, f32 y1) {
    if (idx < 0) return 0;
    s32 frame = idx;
    s32 duration = max;
    if (frame > duration) return 1;
    f32 rate = fn_800BAA10(p, duration, frame, curve);
    f32 dy = rate * (y1 - y0);
    f32 dx = rate * (x1 - x0);
    (*(VObj_800B95E4**)(p + 0x10))->v2(*(f32*)(p + 0x18) + (x0 + dx), *(f32*)(p + 0x1c) + (y0 + dy));
    if (fade != 2) {
        if (fade == 1) rate = 1.0f - rate;
        (*(VObj_800B95E4**)(p + 0x10))->setAlpha((s32)(p[0x14] * rate));
        s32 side = p[0x37d];
        f32 alpha;
        u8 value = p[0x6c + side];
        ((VObj_800B95E4**)(p + 0x64))[side]->setAlpha((s32)(value * rate));
        side = p[0x37d];
        alpha = p[0x80 + side];
        ((VObj_800B95E4**)(p + 0x78))[side]->setAlpha((s32)(alpha * rate));
        side = p[0x37d];
        alpha = p[0x190 + side];
        ((VObj_800B95E4**)(p + 0x188))[side]->setAlpha((s32)(alpha * rate));
    }
    return 0;
}

extern "C" f32 fn_800BAA10(u8*, int, int, s32);
extern "C" s32 fn_800B9C48(u8* p, s16 t, u8 a, s32 b, s32 c, f32 x, f32 y) {
    if (t < 0) return 0;
    if (t > a) return 1;
    f32 rate = fn_800BAA10(p, a, t, b);
    f32 offset = rate * (y - x);
    VObj_800B95E4* pane = *(VObj_800B95E4**)(p + 0x20);
    pane->v2(*(f32*)(p + 0x28), *(f32*)(p + 0x2c) + (x + offset));
    if (c != 2) {
        if (c == 1) rate = 1.0f - rate;
        (*(VObj_800B95E4**)(p + 0x20))->setAlpha(p[0x24] * rate);
    }
    return 0;
}

#pragma fp_contract off
extern "C" s32 fn_800BA298(u8* p, s32 a, s32 b, s32 curve, s32 fade) {
    if ((s16)a < 0) return 0;
    int frame = (s16)a;
    int frames = (u8)b;
    if (frame > frames) return 1;
    f32 rate = fn_800BAA10(p, frames, frame, curve);
    if (fade != 2) {
        if (fade == 1) rate = 1.0f - rate;
        ((VObj_800B95E4**)(p + 0xe4))[p[0x387] + p[0x388]*4]->setAlpha(((p + p[0x387] + p[0x388]*4)[0x170] * rate));
        ((VObj_800B95E4**)(p + 0x114))[p[0x387] + p[0x388]*4]->setAlpha(((p + p[0x387] + p[0x388]*4)[0x17c] * rate));
    }
    return 0;
}
#pragma fp_contract reset
extern "C" s32 fn_800BA3EC(u8* p, s16 frame, u8 duration, s32 curve, s32 fade) {
    if (frame < 0) return 0;
    if (frame > duration) return 1;
    f32 rate = fn_800BAA10(p, duration, frame, curve);
    f32 inv = 1.0f - rate;
    f32 offset = (*(f32*)(lbl_802C55A4 + 0x30) - 1.0f) * inv;
    f32 scale = 1.0f + offset;
    ((VObj_800B95E4**)(p + 0xe4))[p[0x387] + p[0x388] * 4]->scale(scale, scale);
    ((VObj_800B95E4**)(p + 0x114))[p[0x387] + p[0x388] * 4]->scale(scale, scale);
    if (fade != 2) {
        if (fade == 1) rate = inv;
        Obj_800B72AC* obj = (Obj_800B72AC*)p;
        obj->pane78[obj->sel]->setAlpha(obj->alpha80[obj->sel] * rate);
        obj->pane64[obj->sel]->setAlpha(obj->alpha6c[obj->sel] * rate);
        obj->pane188[obj->sel]->setAlpha(obj->alpha190[obj->sel] * rate);
    }
    return 0;
}

extern "C" int fn_800BA614(u8* p, s16 frame, u8 frameNum, int curve) {
    if (frame < 0) return 0;
    s32 idx = frame;
    s32 max = frameNum;
    if (idx > max) return 1;
    f32 rate = fn_800BAA10(p, max, idx, curve);
    f32 rest = 1.0f - rate;
    s32 side = p[0x37d];
    f32 a0 = p[0x190 + side];
    ((VObj_800B95E4**)(p + 0x188))[side]->setAlpha((s32)(a0 * rest));
    side = p[0x37d];
    f32 a1 = p[0x80 + side];
    ((VObj_800B95E4**)(p + 0x78))[side]->setAlpha((s32)(a1 * rest));
    side = p[0x37d];
    f32 a2 = p[0x6c + side];
    ((VObj_800B95E4**)(p + 0x64))[side]->setAlpha((s32)(a2 * rest));
    side = p[0x37d] ^ 1;
    f32 a3 = p[0x190 + side];
    ((VObj_800B95E4**)(p + 0x188))[side]->setAlpha((s32)(a3 * rate));
    side = p[0x37d] ^ 1;
    f32 a4 = p[0x80 + side];
    ((VObj_800B95E4**)(p + 0x78))[side]->setAlpha((s32)(a4 * rate));
    side = p[0x37d] ^ 1;
    f32 a5 = p[0x6c + side];
    ((VObj_800B95E4**)(p + 0x64))[side]->setAlpha((s32)(a5 * rate));
    return 0;
}

#pragma push
#pragma use_lmw_stmw off
extern "C" s32 fn_800BA888(u8* p, s16 frame, u8 duration, s32 curve, s32 fade, f32 startOffsetY, f32 endOffsetY) {
    struct Screen {
        u8 pad0[0x334];
        VObj_800B95E4* panes[4];
        u8 alphas[4];
        f32 posX[4];
        f32 posY[4];
    };
    int i;
    if (frame < 0) return 0;
    if (frame > duration) return 1;
    f32 rate = fn_800BAA10(p, duration, frame, curve);
    Screen* screen = (Screen*)p;
    f32 offset = rate * (endOffsetY - startOffsetY);
    for (i = 0; i < 4; ++i) {
        screen->panes[i]->v2(screen->posX[i], screen->posY[i] + (startOffsetY + offset));
    }
    if (fade != 2) {
        if (fade == 1) rate = 1.0f - rate;
        for (i = 0; i < 4; ++i) {
            VObj_800B95E4* pane = screen->panes[i];
            f32 alpha = screen->alphas[i];
            pane->setAlpha(alpha * rate);
        }
    }
    return 0;
}
#pragma pop

extern "C" void* fn_800BA9E4(void** p, void* x) {
    return fn_8015FDA8(x, *p);
}

extern char lbl_802B7CA0[];
extern f32 lbl_80300C88;
extern "C" void fn_80179CB4(void*, void*, f32, f32);
extern "C" void fn_800BAC38(void* param_1) {
    VObj_800A1A64* obj = *(VObj_800A1A64**)(lbl_802B7CA0 + 0x1394);
    obj->v3();
    f32 c = lbl_80300C88;
    fn_80179CB4(*(void**)((char*)param_1 + 4), obj, c, c);
}

extern "C" void* fn_800BAC9C(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8028794C;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}
