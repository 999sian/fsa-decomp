#include "types.h"
#include "Navi/JSystem/J2DPicture.h"
#include "Navi/power_menu.h"
#include "Navi/d_pad.h"
extern "C" void fn_8002F358(s32, s32);
extern "C" void dNavi_startStreamVoice(s32 id);

extern u8 lbl_802BB0FC[];
extern char lbl_8028EE98[]; // "it_linkTinkleSet_00.bti"
extern "C" void NaviMessage_setPicturePanes(void*, void*, void*, void*, void*);
extern "C" void NaviMessage_writeText(void*, char*, s32, void*, s32, s32, s32, s32);
extern "C" void* fn_80110494(void* param_1, void* param_2);
extern "C" void fn_8010F81C(u8* param_1);
extern "C" void fn_8010FD00(u8* param_1);
extern "C" void fn_8010FACC(u8* param_1);

extern "C" s32 dNavi_getPlayingVoice();

struct VObj_8010F81C_b {
    virtual void v0();
    virtual void v1();
    virtual void v2(f32, f32);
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
// .text 0x8010d1dc-0x80110794 (35 functions). split_file divides it into the game's real files.

extern void* lbl_8028F058[];
extern "C" void fn_8015AB1C(void* ptr);
extern char lbl_802B7CA0[];
extern f32 lbl_803012EC;
extern "C" void dNavi_startSe(s32, s32);
extern "C" void fn_8010F880(u8*);
extern "C" s32 fn_8010FFF4(u8*, s32, s16, u8, s32, s32, f32, f32);
extern f32 lbl_80301300;
struct Pane_8010D1DC {
    virtual void v0();
    virtual void v1();
    virtual void move(f32, f32);
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void setAlpha(s32);
};
extern "C" f32 fn_801104C0(u8* p, s32 a, s32 b, s32 c);
extern "C" void fn_80179CB4(void*, void*, f32, f32);
extern "C" void fn_80060794(void*, void*, void*, void*);
extern "C" void fn_8010EA4C(u8* p);
extern "C" s32 fn_8010EB54(u8* p);
extern u8 lbl_802C5B44[];
extern u8 g_mDoHIO_root[];
extern "C" void fn_8010E634(u8* p);
extern "C" s32 fn_8010FD74(u8* p, s16 t, u8 a, s32 b, s32 c, f32 x, f32 y);
extern "C" s32 fn_8011024C(u8* p, s16 t, u8 a, s32 b, s32 c);
extern "C" s32 fn_8010FEDC(u8* p, s16 t, u8 a, s32 b, s32 c, f32 x, f32 y);
extern "C" s32 fn_8010FFF4(u8*, s32, s16, u8, s32, s32, f32, f32);
extern char lbl_8028EB90[];
extern void* lbl_802FECC0;
extern char lbl_802FDC18[3];
extern char lbl_802FDC1C[5];
extern "C" s8 mDoHIO_createChild(void*, const char*, void*);
extern "C" void* __nw__FUl(u32);
extern "C" void* J2DScreen_ctor(void*);
extern "C" void* JUTAssertion_getSDevice(void);
extern "C" void JUTAssertion_showAssert_f(void*, const char*, s32, const char*, ...);
extern "C" void OSPanic(const char*, s32, const char*, ...);
extern "C" void J2DScreen_setPriority(void*, const char*, u32, void*);
extern "C" void fn_8010D2F4(u8*);
extern "C" void fn_8010E744(u8*);
#pragma use_lmw_stmw off
extern "C" void fn_8010D1DC(u8* self) {
    char* strBase = lbl_8028EB90;
    u8* hio = lbl_802C5B44;
    if ((s8)hio[4] < 0) {
        hio[4] = mDoHIO_createChild(g_mDoHIO_root + 4, strBase + 0x290, hio);
    }
    *(s32*)(lbl_802C5B44 + 8) += 1;
    *(void**)(self + 0x10) = lbl_802FECC0;
    void* screen = __nw__FUl(0x118);
    if (screen != 0) {
        screen = J2DScreen_ctor(screen);
    }
    *(void**)(self + 8) = screen;
    if (*(void**)(self + 8) == 0) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), strBase + 0x2a4, 0xea, lbl_802FDC18, strBase + 0x2b8);
        OSPanic(strBase + 0x2a4, 0xea, lbl_802FDC1C);
    }
    J2DScreen_setPriority(*(void**)(self + 8), strBase + 0x2cc, 0x100000, *(void**)(self + 0x10));
    fn_8010D2F4(self);
    fn_8010E634(self);
    fn_8010E744(self);
    self[0xcf] = 0;
}
#pragma use_lmw_stmw reset

extern "C" void fn_8010E634(u8* p) {
    *(s16*)(p + 0xcc) = 0;
    (*(u8**)(p + 0x60))[0xb0] = 0;
    (*(u8**)(p + 0x84))[0xb0] = 0;
    f32 end = lbl_803012EC;
    (*(u8**)(p + 0xa0))[0xb0] = 0;
    (*(u8**)(p + 0xb0))[0xb0] = 0;
    (*(u8**)(p + 0xb8))[0xb0] = 0;
    fn_8010FD74(p, *(s16*)(p + 0xcc), lbl_802C5B44[0x10], 0, 0, *(f32*)(lbl_802C5B44 + 0xc), end);
    fn_8010FEDC(p, *(s16*)(p + 0xcc), lbl_802C5B44[0x18], 0, 0, *(f32*)(lbl_802C5B44 + 0x14), lbl_803012EC);
    fn_8011024C(p, *(s16*)(p + 0xcc), lbl_802C5B44[0x19], 0, 0);
    for (s32 i = 0; i < 2; i++) {
        fn_8010FFF4(p, i, *(s16*)(p + 0xcc), lbl_802C5B44[0x20], 0, 0, *(f32*)(lbl_802C5B44 + 0x1c), lbl_803012EC);
    }
}

extern "C" void fn_8010E744(u8* p) {
    PowerMenu* menu = (PowerMenu*)p;
    NaviMessage_setPicturePanes(menu->unk_0x0C, 0, 0, 0, 0);
    NaviMessage_writeText(menu->unk_0x0C, menu->messageString[menu->messageIndex], 0, menu->messageText[menu->messageIndex], 0, 0x30d, 1, 1);
    NaviMessage_setPicturePanes(menu->unk_0x0C, menu->messagePicture[0], menu->messagePicture[1], 0, 0);
    NaviMessage_writeText(menu->unk_0x0C, menu->messageString[menu->messageIndex ^ 1], 0, menu->messageText[menu->messageIndex ^ 1], 0, 0x30e, 1, 1);
    menu->cursorIndex = 0;
    ((NaviJ2DPictureEx*)menu->cursorPicture[0])->changeTexture(fn_80110494(p, lbl_8028EE98), 0);
    ((NaviJ2DPictureEx*)menu->cursorPicture[1])->changeTexture(fn_80110494(p, lbl_8028EE98), 0);
    fn_8010F81C(p);
    s32 level = *(s32*)(lbl_802BB0FC + 0x70);
    if (level >= 0) {
        menu->meterLevel = level;
        if (menu->meterLevel > 10) {
            menu->meterLevel = 10;
        }
    } else {
        menu->meterLevel = 0;
    }
    fn_8010FD00(p);
    fn_8010FACC(p);
    menu->unk_0xD0 = 0;
    menu->unk_0xD2 = ((PowerMenuParams*)lbl_802C5B44)->unk_0x26;
    menu->result = 0;
}

#pragma use_lmw_stmw off
extern "C" s32 fn_8010E8CC(u8* p) {
    s32 ret = 0;
    s32 result[2];
    if (*(s16*)(p + 0xcc) == 0) {
        dNavi_startSe(0x9a, 0);
    }
    s32 a = fn_8010FD74(p, *(s16*)(p + 0xcc), lbl_802C5B44[0x10], 0, 0, *(f32*)(lbl_802C5B44 + 0xc), lbl_803012EC);
    for (s32 i = 0; i < 2; i++) {
        result[i] = fn_8010FFF4(p, i, *(s16*)(p + 0xcc) - lbl_802C5B44[0x10] - lbl_802C5B44[0x21] * i, lbl_802C5B44[0x20], 0, 0, *(f32*)(lbl_802C5B44 + 0x1c), lbl_803012EC);
    }
    (*(s16*)(p + 0xcc))++;
    if (a == 1 && result[0] == 1 && result[1] == 1) {
        *(s16*)(p + 0xcc) = 0;
        (*(u8**)(p + 0x60))[0xb0] = 1;
        fn_8010F880(p);
        p[0xce] = 0;
        *(s32*)(p + 0x80) = *(s16*)(lbl_802C5B44 + 0x2a);
        p[0x7f] = 0;
        p[0xd7] = 2;
        ret = 1;
    }
    return ret;
}
#pragma use_lmw_stmw reset
extern "C" void fn_8010EA18(u8* p) {
    if (p[0xce] == 0) {
        fn_8010EA4C(p);
    } else {
        fn_8010EB54(p);
    }
}

#pragma use_lmw_stmw off
extern "C" s32 fn_8010EB54(u8* p) {
    s32 ret;
    s32 r1;
    s32 r2;
    s32 r3;

    ret = 0;
    r1 = fn_8010FD74(p, *(s16*)(p + 0xcc) - lbl_802C5B44[0x18], lbl_802C5B44[0x10], 0, 1, lbl_803012EC, *(f32*)(lbl_802C5B44 + 0xc));
    r2 = fn_8011024C(p, *(s16*)(p + 0xcc), lbl_802C5B44[0x19], 0, 1);
    r3 = fn_8010FEDC(p, *(s16*)(p + 0xcc), lbl_802C5B44[0x18], 0, 1, lbl_803012EC, *(f32*)(lbl_802C5B44 + 0x14));
    *(s16*)(p + 0xcc) += 1;
    if (r1 == 1 && r2 == 1 && r3 == 1) {
        *(s16*)(p + 0xcc) = 0;
        ret = 1;
    }
    return ret;
}
#pragma use_lmw_stmw reset
struct NaviState_8010D1DC;
typedef void (NaviState_8010D1DC::*NaviStateFn_8010D1DC)();
extern NaviStateFn_8010D1DC lbl_8028EF1C[];
extern "C" void fn_8010EC3C(NaviState_8010D1DC* p) {
    ((u8*)p)[0xd7] = 0;
    (p->*lbl_8028EF1C[((u8*)p)[0xcf]])();
}

#pragma use_lmw_stmw off
extern "C" void fn_8010F05C(u8* p) {
    if (dNavi_getPlayingVoice() == 0) {
        if (p[0xd4] != 0) {
            p[0xd4]--;
        } else {
            u8* hio = lbl_802C5B44;
            s32 done[2];
            for (s32 i = 0; i < 2; i++) {
                done[i] = fn_8010FFF4(p, i, *(s16*)(p + 0xcc) - hio[0x21] * i, hio[0x20], 0, 1, lbl_803012EC, *(f32*)(hio + 0x1c));
            }
            *(s16*)(p + 0xcc) += 1;
            if (done[0] == 1 && done[1] == 1) {
                *(s16*)(p + 0xcc) = 0;
                (*(u8**)(p + 0x84))[0xb0] = 1;
                (*(u8**)(p + 0xa0))[0xb0] = 1;
                (*(u8**)(p + 0xb0))[0xb0] = 1;
                (*(u8**)(p + 0xb8))[0xb0] = 1;
                p[0xcf] = 2;
            }
        }
    }
}
#pragma use_lmw_stmw reset

extern "C" s32 fn_80110130(u8* p, s16 t, u8 a, s32 b);
extern "C" void dNavi_startStreamVoice(s32 id);
extern "C" void fn_8010F170(u8* p) {
    s32 r1 = fn_80110130(p, *(s16*)(p + 0xcc), lbl_802C5B44[0x22], 0);
    s32 r2 = fn_8011024C(p, *(s16*)(p + 0xcc), lbl_802C5B44[0x19], 0, 0);
    s32 r3 = fn_8010FEDC(p, *(s16*)(p + 0xcc), lbl_802C5B44[0x18], 0, 0, *(f32*)(lbl_802C5B44 + 0x14), lbl_803012EC);
    *(s16*)(p + 0xcc) += 1;
    if (r1 == 1 && r2 == 1 && r3 == 1) {
        *(s16*)(p + 0xcc) = 0;
        p[0xd7] = 2;
        p[0x38] ^= 1;
        p[0xce] = 1;
        p[0xd4] = 10;
        *(s32*)(p + 0xac) = 0;
        dNavi_startStreamVoice(0x4e);
        p[0xcf] = 3;
        p[0xd0] = 0;
        *(s16*)(p + 0xd2) = *(s16*)(lbl_802C5B44 + 0x26);
    }
}

extern u8 g_naviPads[];
extern s32 lbl_8028EDC8[], lbl_8028EE04[];
extern "C" void fn_8010F9F8(u8*);
extern "C" void fn_8010F28C(u8* p) {
    PowerMenu* menu = (PowerMenu*)p;
    u16 left = 0;
    u16 right = 0;
    u16 decide = 0;
    u16 cancel = 0;
    if (menu->waitTimer) {
        --menu->waitTimer;
        return;
    }
    for (int i = 0; i < NAVI_PAD_NUM; ++i) {
        u8 player = i;
        if ((1 << player) & lbl_802BB0FC[0xEC]) { // NaviPlayInfo::connectedPlayerMask
            NaviPad* pad = &((NaviPad*)g_naviPads)[i];
            left |= pad->repeat.left;
            right |= pad->repeat.right;
            decide |= pad->trig.a;
            cancel |= pad->trig.b;
        }
    }

    if (decide) {
        dNavi_startSe(0xad, 0);
        menu->unk_0xD7 = 1;
        *(s32*)(lbl_802BB0FC + 0x70) = menu->meterLevel;
        lbl_802B7CA0[0x410] = menu->meterLevel;
        menu->nextResult = 1;
        menu->waitTimer = 14;
        menu->state = 6;
    } else if (cancel) {
        dNavi_startStreamVoice(0x4d);
        dNavi_startSe(0xab, 0);
        menu->unk_0xD7 = 5;
        menu->state = 4;
    } else if (left) {
        if (menu->meterLevel != 0) {
            --menu->meterLevel;
            fn_8002F358(lbl_8028EDC8[menu->meterLevel], 0);
            fn_8010FD00(p);
            fn_8010FACC(p);
        }
    } else if (right) {
        if (menu->meterLevel != 10) {
            ++menu->meterLevel;
            fn_8002F358(lbl_8028EDC8[menu->meterLevel], 0);
            fn_8010FD00(p);
            fn_8010FACC(p);
        }
    }
    fn_8010F9F8(p);
    if (menu->unk_0xD2 == 0) {
        fn_8002F358(lbl_8028EE04[menu->unk_0xD0], 0);
        ++menu->unk_0xD0;
        if (menu->unk_0xD0 > 6)
            menu->unk_0xD0 = 0;
        menu->unk_0xD2 = ((PowerMenuParams*)lbl_802C5B44)->unk_0x26;
    } else {
        --menu->unk_0xD2;
    }
}

extern u8 lbl_802C5B44[];
extern u8 g_mDoHIO_root[];
extern f32 lbl_80301310;
extern "C" void* fn_80177B10(void* p);
extern "C" void mDoHIO_deleteChild(void* p, s8 flag);
struct VObj_8010FD00 {
    virtual void v0();
    virtual void v1();
    virtual void v2(f32, f32);
};
struct VObj_8010F880 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7(u8);
};
struct VObj_801103DC {
    virtual void v0(u8);
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
};
extern "C" s32 fn_8011024C(u8* p, s16 t, u8 a, s32 b, s32 c);
extern "C" s32 fn_8010FEDC(u8* p, s16 t, u8 a, s32 b, s32 c, f32 x, f32 y);
extern "C" void fn_8010F570(u8* p) {
    s32 r1 = fn_8011024C(p, *(s16*)(p + 0xcc), lbl_802C5B44[0x19], 0, 1);
    s32 r2 = fn_8010FEDC(p, *(s16*)(p + 0xcc), lbl_802C5B44[0x18], 0, 1, lbl_803012EC, *(f32*)(lbl_802C5B44 + 0x14));
    *(s16*)(p + 0xcc) += 1;
    if (r1 == 1 && r2 == 1) {
        *(s16*)(p + 0xcc) = 0;
        p[0xcf] = 5;
    }
}

extern "C" void fn_8010F880(u8*);
#pragma use_lmw_stmw off
extern "C" void fn_8010F614(u8* p) {
    s32 done[2];
    s32 fade = fn_80110130(p, *(s16*)(p + 0xcc), lbl_802C5B44[0x22], 0);
    for (s32 i = 0; i < 2; i++) {
        done[i] = fn_8010FFF4(p, i, *(s16*)(p + 0xcc) - lbl_802C5B44[0x21] * i, lbl_802C5B44[0x20], 0, 0, *(f32*)(lbl_802C5B44 + 0x1c), lbl_803012EC);
    }
    (*(s16*)(p + 0xcc))++;
    if (fade == 1 && done[0] == 1 && done[1] == 1) {
        *(s16*)(p + 0xcc) = 0;
        (*(u8**)(p + 0x84))[0xb0] = 0;
        (*(u8**)(p + 0xa0))[0xb0] = 0;
        (*(u8**)(p + 0xb0))[0xb0] = 0;
        p[0x38] ^= 1;
        (*(u8**)(p + 0x60))[0xb0] = 1;
        fn_8010F880(p);
        p[0xd7] = 2;
        p[0xce] = 0;
        *(s32*)(p + 0xac) = 0;
        *(s32*)(p + 0xc8) = 0;
        *(s32*)(p + 0x80) = *(s16*)(lbl_802C5B44 + 0x2a);
        p[0x7f] = 0;
        p[0xd0] = 0;
        *(s16*)(p + 0xd2) = *(s16*)(lbl_802C5B44 + 0x26);
        p[0xcf] = 0;
    }
}
#pragma use_lmw_stmw reset
extern "C" s32 dNavi_getPlayingVoice();
extern "C" void dNavi_startSe(s32, s32);
extern "C" void fn_8010F760(u8* p) {
    if (p[0xd4] != 0) {
        p[0xd4]--;
    } else {
        if (dNavi_getPlayingVoice() == 0) {
            p[0xd6] = p[0xd5];
            p[0xcf] = 8;
            dNavi_startSe(0x9c, 0);
        }
    }
}

extern "C" void fn_8002F358(s32, s32);
extern "C" void fn_8010F7C8(u8* param_1) {
    if (dNavi_getPlayingVoice() == 0) {
        param_1[0xd4] = 0x3c;
        fn_8002F358(0x143c, 0);
        param_1[0xcf] = 1;
    }
}

extern "C" void fn_8010F818(void)
{
}

extern "C" void fn_8010F81C(u8* param_1) {
    f32 off = 53.0f * param_1[0x7c];
    (*(VObj_8010F81C_b**)(param_1 + 0x60))->v2(*(f32*)(param_1 + 0x74), *(f32*)(param_1 + 0x78) + off);
}

extern "C" void fn_8010F880(u8* param_1) {
    param_1[0x7d] = 0;
    param_1[0x7e] = 1;
    (*(VObj_8010F880**)(param_1 + 0x64))->v7(lbl_802C5B44[0x24]);
    (*(VObj_8010F880**)(param_1 + 0x68))->v7(lbl_802C5B44[0x24]);
}

extern "C" void fn_8010F8F8(u8* p) {
    f32 f = fn_801104C0(p, lbl_802C5B44[0x23], p[0x7d], 0);
    if (p[0x7e] != 0) {
        f = lbl_80301300 - f;
    }
    u32 n = f * (f32)(lbl_802C5B44[0x24] - lbl_802C5B44[0x25]);
    (*(VObj_8010F880**)(p + 0x64))->v7(lbl_802C5B44[0x25] + n);
    (*(VObj_8010F880**)(p + 0x68))->v7(lbl_802C5B44[0x25] + n);
    if (p[0x7d] == 0) {
        p[0x7d] = lbl_802C5B44[0x23];
        p[0x7e] ^= 1;
    } else {
        p[0x7d]--;
    }
}

extern "C" void fn_8017A4F8(void* p);
extern "C" void fn_8010F9F8(u8* param_1) {
    if (*(u8*)(*(u8**)(param_1 + 0xa0) + 0xb0) != 0) {
        *(s32*)(param_1 + 0xac) += 1;
        s32 lim = *(s16*)(*(u8**)(param_1 + 0xa8) + 6);
        if (*(s32*)(param_1 + 0xac) >= lim) {
            *(s32*)(param_1 + 0xac) -= lim;
        }
        *(f32*)(*(u8**)(param_1 + 0xa8) + 8) = (f32)*(s32*)(param_1 + 0xac);
        *(s32*)(param_1 + 0xc8) += 1;
        s32 lim2 = *(s16*)(*(u8**)(param_1 + 0xc4) + 6);
        if (*(s32*)(param_1 + 0xc8) >= lim2) {
            *(s32*)(param_1 + 0xc8) -= lim2;
        }
        *(f32*)(*(u8**)(param_1 + 0xc4) + 8) = (f32)*(s32*)(param_1 + 0xc8);
        fn_8017A4F8(*(void**)(param_1 + 8));
    }
}

extern "C" void fn_8010FACC(u8* p) {
    PowerMenu* menu = (PowerMenu*)p;
    char* base = lbl_8028EB90;
    char** digits = (char**)(base + 0x210);
    int value = menu->meterLevel * 10 + 50;
    if (value / 100 == 0) {
        ((u8*)menu->powerNumber[0])[0xb0] = 0;
    } else {
        ((u8*)menu->powerNumber[0])[0xb0] = 1;
        ((NaviJ2DPictureEx*)menu->powerNumber[0])->changeTexture(fn_80110494(p, *(char**)((base + 0x210) + (value / 100) * 4)), 0);
    }
    value %= 100;
    ((NaviJ2DPictureEx*)menu->powerNumber[1])->changeTexture(fn_80110494(p, *(char**)((base + 0x210) + (value / 10) * 4)), 0);
    ((NaviJ2DPictureEx*)menu->powerNumber[2])->changeTexture(fn_80110494(p, *(char**)((base + 0x210) + (value % 10) * 4)), 0);
    for (int i = 0; i < 3; i++) {
        u8* src = (u8*)(base + 0x11c) + menu->meterLevel * 4;
        u32 color;
        u8 rgba[4];
        rgba[0] = src[0];
        rgba[1] = src[1];
        rgba[2] = src[2];
        rgba[3] = src[3];
        color = *(u32*)rgba;
        J2DPane* pane = menu->powerNumber[i];
        typedef void (*SetColor)(J2DPane*, u32*);
        (*(SetColor**)pane)[0x12c / 4](pane, &color);
    }
    typedef NaviJ2DPictureEx* (*Search)(void*, u64);
    void* found = (*(Search**)menu->screen)[0x3c / 4](menu->screen, 0x74696e6b6c65ULL);
    NaviJ2DPictureEx* picture = (NaviJ2DPictureEx*)found;
    picture->changeTexture(fn_80110494(p, *(char**)((base + 0xf0) + (menu->meterLevel) * 4)), 0);
}

extern "C" void fn_8010FD00(u8* param_1) {
    f32* r = (f32*)fn_80177B10(*(void**)(param_1 + 0xb8));
    u8 b = param_1[0xc1];
    f32 f2 = r[1];
    f32 off = lbl_80301310 * b;
    (*(VObj_8010FD00**)(param_1 + 0xb8))->v2(*(f32*)(param_1 + 0xbc) + off, f2);
}

extern "C" s32 fn_8010FD74(u8* p, s16 t, u8 a, s32 curve, s32 fade, f32 start, f32 end) {
    PowerMenu* menu = (PowerMenu*)p;
    if (t < 0) return 0;
    if (t > a) return 1;
    f32 rate = fn_801104C0(p, a, t, curve);
    f32 moved = rate * (end - start);
    f32 offset = start + moved;
    ((Pane_8010D1DC*)menu->messagePane)->move(menu->messageX + offset, menu->messageY);
    if (fade != POWER_MENU_FADE_NONE) {
        if (fade == POWER_MENU_FADE_OUT) rate = 1.0f - rate;
        ((Pane_8010D1DC*)menu->messagePane)->setAlpha(menu->messageAlpha * rate);
        ((Pane_8010D1DC*)menu->messageText[menu->messageIndex])->setAlpha(menu->messageTextAlpha[menu->messageIndex] * rate);
    }
    return 0;
}

extern "C" s32 fn_8010FEDC(u8* p, s16 t, u8 a, s32 b, s32 c, f32 x, f32 y) {
    if (t < 0) return 0;
    if (t > a) return 1;
    f32 rate = fn_801104C0(p, a, t, b);
    f32 offset = rate * (y - x);
    Pane_8010D1DC* pane = *(Pane_8010D1DC**)(p + 0x84);
    pane->move(*(f32*)(p + 0x8c), *(f32*)(p + 0x90) + (x + offset));
    if (c != 2) {
        if (c == 1) rate = 1.0f - rate;
        (*(Pane_8010D1DC**)(p + 0x84))->setAlpha(p[0x88] * rate);
    }
    return 0;
}

#pragma use_lmw_stmw off
extern "C" s32 fn_8010FFF4(u8* p, s32 idx, s16 t, u8 a, s32 curve, s32 fade, f32 start, f32 end) {
    PowerMenu* menu = (PowerMenu*)p;
    if (t < 0) return 0;
    if (t > a) return 1;
    f32 rate = fn_801104C0(p, a, t, curve);
    f32 offset = rate * (end - start);
    ((Pane_8010D1DC*)menu->choicePane[idx])->move(menu->choiceX[idx], menu->choiceY[idx] + (start + offset));
    if (fade != POWER_MENU_FADE_NONE) {
        if (fade == POWER_MENU_FADE_OUT) rate = 1.0f - rate;
        // The original sets the same choice's alpha each time: i isn't used.
        for (s32 i = 0; i < 2; i++) {
            ((Pane_8010D1DC*)menu->choicePane[idx])->setAlpha(menu->choiceAlpha[idx] * rate);
        }
    }
    return 0;
}
#pragma use_lmw_stmw reset
extern "C" s32 fn_80110130(u8* p, s16 frame, u8 frameNum, s32 curve) {
    if (frame < 0) {
        return 0;
    }
    if (frame > frameNum) {
        return 1;
    }
    f32 rate = fn_801104C0(p, frameNum, frame, curve);
    s32 nextSide = p[0x38] ^ 1;
    f32 nextAlpha = p[0x2c + nextSide];
    ((Pane_8010D1DC**)(p + 0x24))[nextSide]->setAlpha((s32)(nextAlpha * rate));
    s32 shownSide = p[0x38];
    ((Pane_8010D1DC**)(p + 0x24))[shownSide]->setAlpha((s32)(p[0x2c + shownSide] * (lbl_80301300 - rate)));
    return 0;
}

extern "C" s32 fn_8011024C(u8* p, s16 t, u8 a, s32 b, s32 c) {
    if (t < 0) return 0;
    if (t > a) return 1;
    f32 rate = fn_801104C0(p, a, t, b);
    if (c != 2) {
        if (c == 1) rate = lbl_80301300 - rate;
        (*(Pane_8010D1DC**)(p + 0xa0))->setAlpha((s32)(p[0xa4] * rate));
        (*(Pane_8010D1DC**)(p + 0xb0))->setAlpha((s32)(p[0xb4] * rate));
        (*(Pane_8010D1DC**)(p + 0xb8))->setAlpha((s32)(p[0xc0] * rate));
    }
    return 0;
}

extern "C" void fn_801103A0(u8* p) {
    char* base = lbl_802B7CA0 + 0x1424;
    fn_80060794(base, base + 0x204, base + 0x208, p + 4);
}

extern "C" void fn_801103DC(u8* param_1) {
    VObj_801103DC* a = *(VObj_801103DC**)(param_1 + 8);
    if (a != 0) {
        a->v0(1);
    }
    VObj_801103DC* b = *(VObj_801103DC**)(param_1 + 0xa8);
    if (b != 0) {
        b->v0(1);
    }
    (*(VObj_801103DC**)(param_1 + 0x10))->v7();
    s8 flag = *(s8*)(lbl_802C5B44 + 4);
    if (flag >= 0) {
        s32 n = *(s32*)(lbl_802C5B44 + 8) - 1;
        *(s32*)(lbl_802C5B44 + 8) = n;
        if (n == 0) {
            mDoHIO_deleteChild(g_mDoHIO_root + 4, flag);
            *(s8*)(lbl_802C5B44 + 4) = -1;
        }
    }
}

extern "C" void* fn_8015FDA8(void*, void*);
extern "C" void* fn_80110494(void* param_1, void* param_2) {
    return fn_8015FDA8(param_2, *(void**)((u8*)param_1 + 0x10));
}

extern "C" void fn_801106E8(void* param_1) {
    VObj_800A1A64* obj = *(VObj_800A1A64**)(lbl_802B7CA0 + 0x1394);
    obj->v3();
    f32 c = lbl_803012EC;
    fn_80179CB4(*(void**)((char*)param_1 + 4), obj, c, c);
}

extern "C" void* fn_8011074C(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8028F058;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}