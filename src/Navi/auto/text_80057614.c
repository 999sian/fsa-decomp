#include "types.h"
extern "C" u32 fn_8005BBEC(s32, s32, s32, s32, s32);
extern "C" void fn_8005BE20(u8*);
// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x80057614-0x800618fc (176 functions). split_file divides it into the game's real files.

extern u8 lbl_802C05F0[];
extern char lbl_8027D36C[];
extern char lbl_8027D49C[];
extern "C" void fn_8005C330(const char*, ...);

inline BOOL fn_8005A74C_isBadPtr(const void* const p) {
    const u32 addr = (u32)p;
    BOOL bad;
    if ((addr & 0xF0000000) != 0x80000000) {
        fn_8005C330((const char*)1, lbl_8027D36C, lbl_8027D49C, addr);
        bad = TRUE;
    } else {
        bad = FALSE;
    }
    return bad;
}
extern char lbl_8027D4EC[];
inline BOOL fn_8005AAC0_isBadPtr(const void* const p) {
    const u32 addr = (u32)p;
    BOOL bad;
    if ((addr & 0xF0000000) != 0x80000000) {
        fn_8005C330((const char*)1, lbl_8027D36C, lbl_8027D4EC, addr);
        bad = TRUE;
    } else {
        bad = FALSE;
    }
    return bad;
}
extern char lbl_8027D500[];
inline BOOL fn_8005ABF0_isBadPtr(const void* const p) {
    const u32 addr = (u32)p;
    BOOL bad;
    if ((addr & 0xF0000000) != 0x80000000) {
        fn_8005C330((const char*)1, lbl_8027D36C, lbl_8027D500, addr);
        bad = TRUE;
    } else {
        bad = FALSE;
    }
    return bad;
}
extern "C" void fn_80149580(void* voice);
extern u8 lbl_802FF0F8;
extern u32 lbl_802FF0FC;
extern s32 lbl_802FF104;
extern s32 lbl_802FF108;
extern "C" s32 fn_8005C248(s32 idx);
extern u8 lbl_802C2130[];
extern char lbl_8027D730[];
extern "C" void fn_8005C21C(s32 idx);
extern "C" void OSRestoreInterrupts(u32 level);
extern u8 lbl_802B7CA0[];
extern u8 lbl_802BB0FC[];
extern "C" void fn_8002F8D4(void*);
extern "C" double fn_80059DA0(void*);
extern "C" void fn_80059338(void*);
extern "C" void fn_80059768(void*);
extern "C" void fn_80059B68(void*);
extern const double lbl_803002B0;
extern "C" unsigned char lbl_802C05B0[];
extern "C" void fn_8005869C(s32 param_1, s32 param_2);
extern "C" s32 fn_8005871C(s32 p);
extern "C" void fn_800583D8(s32 idx);
extern u8 lbl_8026D4BC[];
extern "C" void fn_800592CC(void* p);
extern "C" void fn_80059290(void* p);
extern "C" s32 fn_80058D70(s32 idx);
extern u8 lbl_802FC71C[4];
extern void* lbl_802FE960;
extern "C" void fn_801BBDC4(void*, s32);
extern "C" void fn_8005C170(s32 param_1);
extern char lbl_8027D714[];
extern "C" void* fn_801BBCC8(void*, s32);
extern "C" void fn_8005C0BC(void*, s32, s32, s32);
extern "C" void fn_80058E5C(s32 idx, s32* a, s32* b);
extern void* lbl_8027EC78[];
extern void* lbl_80299A8C[];
extern void* lbl_802044AC[];
extern u8 lbl_8027D7C0[];
extern s32 lbl_8027D340[];
extern u8 lbl_802FF140;
extern f32 lbl_802FF144;
extern f32 lbl_802FF148;
extern const f32 lbl_803002D0;
extern const f32 lbl_803002F4;
extern const f32 lbl_80300338;
extern const f32 lbl_80300340;
extern u8 lbl_802C2D7C[];
extern void* JUTVideo_sManager;
extern u8 lbl_802BF75C[];
extern u8 lbl_8027EA6C[];
extern "C" void fn_801DC264(s32, s32, s32, s32);
extern "C" void fn_801DBBFC(s32, s32, s32, s32);
extern "C" void fn_801DBCAC(s32, s32, s32, s32);
extern "C" void fn_801DC5E8(void*, u8);
extern "C" void fn_801DB4F8(void);
extern "C" void* JUTAssertion_getSDevice(void);
extern "C" void JUTAssertion_showAssert_f(void*, void*, s32, ...);
extern "C" void fn_80007AB8(void*, s32, ...);
extern "C" void fn_80089634(void* p, s32 n);
extern "C" void fn_80058B64(s32 a);
extern "C" void fn_80057EE0(void);
extern "C" void fn_80058D00(void);
extern "C" void fn_8005A484(void);
extern s32 lbl_80249DA0[];
extern u8 lbl_802FF100;
extern u8 lbl_802FF101;
extern s32 lbl_802FF10C;
extern s32 lbl_802FF110;
extern s32 lbl_802FF114;
extern u8 lbl_802C2D30[];
extern u8 lbl_8027D790[];
extern u8 lbl_8027D780[];
extern u8 lbl_802C2D60[];
extern "C" void fn_801473F8(s32, void*, void*, s32, s32, void*, void*, s32, s32);
extern "C" void fn_8005C5DC(void);
extern "C" void fn_8017E1A4(void*, s32);
extern "C" void NaviAudio_setOutputMode(s32);
extern "C" void fn_80057D38(void);
extern "C" void fn_8005CB00(void);
extern "C" void fn_8005B400(void);
extern "C" void fn_80058C5C(void);
extern "C" void fn_80057D70(void);
extern "C" void fn_8005C380(void);
extern "C" void fn_8005CAC8(void);
extern "C" void fn_8005C710(void);
extern "C" void fn_80057CF8(void);
extern "C" void fn_8015AB1C(void*);
extern void* lbl_8027EC68[];
extern "C" void fn_801BFEBC(void* param_1, void* param_2);
extern "C" void fn_801BFEE8(void* param_1);
extern "C" void fn_801BFF24(void* param_1);
extern "C" void fn_801BFFF0(void* param_1);
extern u8 lbl_802FC720[4];
extern "C" void fn_80057DF0(void);
extern "C" void fn_8005C3CC(void);
extern "C" void fn_8005CB14(void);
extern "C" void fn_80058CB0(void);
extern "C" void fn_8005A480(void);
extern "C" void fn_8005B450(void);
extern "C" s32 fn_80058A88(s32);
extern "C" void fn_80075618(s32);
extern "C" void fn_80089634(void*, s32);
extern "C" void fn_80147300(s32);
extern u32 lbl_802FBA78;
extern "C" void fn_801DA39C(s32, s32, s32, s32, s32);
extern "C" void fn_801DA364(void);
extern "C" void fn_801D9F18(s32, s32);
extern "C" void fn_801DAC08(s32, void*, s32);
extern "C" void fn_801DF2A4(void*, s32);
extern "C" void fn_801DF344(s32);
extern "C" void fn_801DE4F4(s32, void*);
extern "C" void fn_801DF0BC(void*, s32);
extern "C" void fn_801DEE10(s32);
extern "C" void fn_801DEE3C(s32);
extern "C" void fn_8015AB1C(void* ptr);
extern "C" void fn_8005845C(void*, s32, s32, f32, s32, s32);
extern "C" void fn_8005C424(void);
extern "C" void fn_8005B454(s32, s32, s32);
extern "C" s32 fn_80058DB8(s32);
extern "C" s32 fn_8005B82C(s32, s32, s32);
extern "C" u32 fn_8005B97C(s32, s32, s32);
extern "C" void fn_8005B6CC(s32, s32, s32);
extern "C" void fn_8005C460(void);
extern "C" s32 fn_80059190(s32 idx);
extern "C" void fn_800595FC(void*);
struct VObj_8005E8B8 {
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
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56(s32, s32, s32, s32);
};

extern "C" void fn_80057614(u8* p) {
    *(u32*)(p + 0xf6c) = 0;
}

extern "C" s32 fn_80025824(void*);
extern "C" void fn_80058A28(s32);
extern "C" void NaviCamera_setState(void*, void*, s32);
extern "C" void fn_80057620(u8* p) {
    extern u8 lbl_802BB924[];
    extern s32 lbl_80249D40[];
    extern u32 lbl_80249D94[];
    extern u8 g_NaviCameraStatus;
    s32* camera = *(s32**)(lbl_802B7CA0 + 0x13e4);
    s32 result = fn_80025824(lbl_802BB924);
    if (*(s32*)(p + 0xf6c) == 0) {
        *(s32*)(lbl_802BB0FC + 0x44) = 0;
        if (camera) {
            struct State { u32 words[3]; };
            State state = *(State*)lbl_80249D94;
            NaviCamera_setState(camera, &state, 0);
            (*(s32*)(p + 0xf6c))++;
        }
    } else if (*(s32*)(p + 0xf6c) == -1) {
        if (result == 4) {
            for (camera = lbl_80249D40; *camera; camera++) {
                fn_80058A28(*camera);
            }
            fn_80089634(p, 1);
            *(u32*)(lbl_802BB0FC + 0x428) &= ~4;
        }
    } else if (g_NaviCameraStatus != 1) {
        *(s32*)(p + 0xf6c) = -1;
    }
}

extern "C" void fn_80057734(u8* p) {
    *(u32*)(p + 0xf6c) = 0;
    fn_80075618(0);
}

extern "C" s32 fn_8005625C(void);
extern "C" s32 cLib_calcTimer_s32(s32*);
extern "C" void dNavi_startStreamVoice(s32);
extern "C" void fn_80057760(u8* p) {
    extern s32 lbl_802FF190;
    s32 state = *(s32*)(p + 0xf6c);
    if (state == 0) {
        *(s32*)(lbl_802BB0FC + 0x44) = 16;
        *(s32*)(p + 0xf6c) = state + 1;
        *(s32*)(p + 0xf70) = 20;
        *(s32*)(p + 0xf74) = 0;
        *(s32*)(p + 0xf78) = 90;
    } else if (state == -1) {
        if (fn_8005625C()) {
            fn_80089634(p, 14);
        } else {
            fn_80089634(p, 16);
        }
    } else {
        if (!*(s32*)(p + 0xf74) && !cLib_calcTimer_s32((s32*)(p + 0xf78))) {
            *(s32*)(p + 0xf74) = 1;
            dNavi_startStreamVoice(97);
        }
        if (*(s32*)(p + 0xf6c) == 1) {
            if (!cLib_calcTimer_s32((s32*)(p + 0xf70))) {
                (*(s32*)(p + 0xf6c))++;
            }
        } else if (!lbl_802FF190) {
            *(s32*)(p + 0xf6c) = -1;
        }
    }
}

extern "C" void fn_80057868(void) {
}

extern "C" void fn_8005786C(void* param_1) {
    s32 i;
    s32 v;
    s32 flag = 1;
    for (i = 0; (v = lbl_80249DA0[i]) != 0; i++) {
        if (fn_80058A88(v) == 0) {
            flag = 0;
        }
    }
    if (flag != 0) {
        fn_80089634(param_1, 2);
    }
}

extern "C" void fn_800578E8(void) {
    if (lbl_802B7CA0[0x141a] != 0) {
        if (*(u32*)(lbl_802B7CA0 + 0x3f4) & 1) {
            *(u32*)(lbl_802BB0FC + 0x44) = 6;
        } else {
            *(u32*)(lbl_802BB0FC + 0x44) = 4;
        }
        fn_8002F8D4(*(void**)(lbl_802BB0FC + 0x420));
    } else {
        *(u32*)(lbl_802BB0FC + 0x44) = 1;
    }
}

extern "C" void fn_8005796C(void* p) {
    s32 i;
    s32 v;
    if (*(s32*)(lbl_802BB0FC + 0x44) == 8) {
        fn_80089634(p, 3);
        for (i = 0; (v = ((s32*)lbl_80249DA0)[i]) != 0; i++) {
            fn_80058B64(v);
        }
    }
}

extern "C" void fn_800579CC(void) {
    *(s32*)(lbl_802BB0FC + 0x44) = 0x13;
}

extern "C" void fn_800579E0(void) {
}

extern "C" void fn_800579E4(void) {
    *(s32*)(lbl_802BB0FC + 0x44) = 0x12;
}

extern "C" void fn_800579F8(void) {
}

extern u8 lbl_802FF0F0;
extern u32 lbl_80300228;
extern u32 lbl_8030022C;
extern u8 lbl_8027D350[];
extern u8 lbl_8027D35C[];
extern "C" void fn_801CF638(void* p, s32 n);
extern "C" void fn_801CEFCC(s32 n);
extern "C" void fn_801554E0(s32, s32, s32, s32, s32, s32);
extern "C" void fn_80158214(s32 p);
extern "C" void fn_801472A0(void* p1, void* p2, void* p3);
extern "C" void fn_8005A33C(void);
extern "C" void fn_801D1148(void);
extern "C" void fn_8005C074(void);
extern "C" void fn_800579FC(void) {
    u32 buf[2];

    buf[0] = lbl_80300228;
    buf[1] = lbl_8030022C;
    fn_8005C330(0, lbl_8027D350);
    lbl_802FF100 = 1;
    lbl_802FF0F8 = 0;
    fn_801CF638(&lbl_802FF0F0, 2);
    fn_801D1148();
    fn_801CEFCC(0);
    fn_8005C074();
    fn_80158214((s32)buf);
    fn_801554E0(0x40, 0x20, 0x20, 1, 0, 0x800000);
    NaviAudio_setOutputMode(lbl_802FF101);
    fn_80057D38();
    fn_8005CB00();
    fn_8005B400();
    fn_8005A33C();
    fn_80058C5C();
    fn_80057D70();
    fn_8005C380();
    fn_8005CAC8();
    fn_801472A0((void*)0x7f, 0, (void*)0xff);
    fn_8005C710();
    fn_80057CF8();
    fn_8005C330(0, lbl_8027D35C);
}

extern "C" void NaviAudio_setOutputMode(s32 param_1) {
    if (lbl_802FF100 != 0 && lbl_802FF101 < 2) {
        lbl_802FF101 = param_1;
        fn_80147300(lbl_802FC720[param_1]);
    }
}

extern "C" void fn_80057B24(void) {
    if (lbl_802FF100 != 0) {
        fn_8005C424();
        fn_80057DF0();
        fn_8005CB14();
        fn_80058CB0();
        fn_8005A480();
        fn_8005B450();
        fn_8005C460();
        fn_8005C3CC();
    }
}

extern "C" void fn_80057B6C(void) {
    fn_8005C424();
    fn_80057EE0();
    fn_80058D00();
    fn_8005A484();
    fn_8005C460();
}

#pragma use_lmw_stmw off
extern "C" void fn_80057B9C(s32 param_1) {
    u32 max = 0x10000;
    s32 i;
    u8* p;
    void fn_80058D50(void* p);
    fn_8005C424();
    i = 0;
    p = lbl_802C05F0;
    do {
        if (p[0x12] != 0) {
            if (p[0x12] == 1) {
                fn_80058D50(p);
            } else {
                p[0x13] = 3;
                if (param_1 > 0) {
                    *(s16*)(p + 0x10) = *(u16*)(p + 0xa) / param_1;
                } else {
                    *(s16*)(p + 0x10) = (u16)max - 0x218;
                }
            }
        }
        i++;
        p += 0x18;
    } while (i < 0x10);
    fn_8005C460();
}
#pragma use_lmw_stmw reset
extern "C" void fn_80057C38(s32 param_1) {
    s32 i;
    u8* p;
    void fn_80058D50(void* p);
    fn_8005C424();
    i = 0;
    p = lbl_802C05F0;
    do {
        if (p[0x12] != 0 && (s32)lbl_8026D4BC[*(s32*)p * 0xc] == 1) {
            if (p[0x12] == 1) {
                fn_80058D50(p);
            } else {
                p[0x13] = 3;
                if (param_1 > 0) {
                    *(s16*)(p + 0x10) = *(u16*)(p + 0xa) / param_1;
                } else {
                    *(s16*)(p + 0x10) = (0x10000 - 0x218);
                }
            }
        }
        i++;
        p += 0x18;
    } while (i < 0x10);
    fn_8005C460();
}

extern "C" void fn_80057CF8(void) {
    u8 n = lbl_802FF0F8;
    if (n != 0) {
        n--;
        lbl_802FF0F8 = n;
        if (n == 0) {
            OSRestoreInterrupts(lbl_802FF0FC);
        }
    }
}

extern u8 lbl_802FF0F8;
extern u32 lbl_802FF0FC;
extern "C" BOOL OSDisableInterrupts(void);
extern "C" void fn_80057F74(u8* p);
extern "C" void fn_80057D38(void) {
    u8 n = lbl_802FF0F8;
    lbl_802FF0F8 = n + 1;
    if (n == 0) {
        lbl_802FF0FC = OSDisableInterrupts();
    }
}

extern "C" void fn_80057D70(void) {
    u32* base = (u32*)lbl_802C05B0;
    u32* p = base;
    s32 i = 0;
    base[0] = 0;
    base[1] = 0;
    do {
        fn_80057F74((u8*)(p + 2));
        i++;
        p++;
    } while (i < 2);
    base[4] = 0;
    base[5] = -1;
    base[6] = 0;
    *(u8*)&base[7] = 0;
}

extern "C" void fn_80057EE0(void) {
    s32 i = 0;
    do {
        fn_800583D8(i);
        i++;
    } while (i < 2);
    u32* base = (u32*)lbl_802C05B0;
    u32* p = base;
    i = 0;
    base[0] = 0;
    base[1] = 0;
    do {
        fn_80057F74((u8*)(p + 2));
        i++;
        p++;
    } while (i < 2);
    base[4] = 0;
    base[5] = -1;
    base[6] = 0;
    *(u8*)&base[7] = 0;
}

extern "C" void fn_80057F74(u8* p) {
    if (p == nullptr) {
        return;
    }
    *(u16*)p = 0;
    p[2] = 0;
    p[3] = 1;
}

extern char lbl_8027D38C[];
#pragma use_lmw_stmw off
extern "C" void fn_80057F94(void) {
    struct Event { int time, type, arg; };
    struct State {
        Event* current;
        Event* first;
        u8 slots[8];
        int time, seek, ticks;
        u8 active;
    };
    State* s = (State*)lbl_802C05B0;
    if (s->active) {
        s->ticks++;
        int target = s->seek;
        if (target >= 0) {
            int delta = target - s->time;
            int sign = delta >> 31;
            if (((sign ^ delta) - sign) > 5000) {
                Event* event = s->first;
                fn_8005C424();
                for (int i = 0; i < 2; i++) {
                    fn_800583D8(i);
                }
                State* base = (State*)lbl_802C05B0;
                base->current = 0;
                base->first = 0;
                u8* slot = (u8*)base;
                for (int i = 0; i < 2; i++, slot += 4) {
                    u8* e = slot + 8;
                    if (e) {
                        *(u16*)e = 0;
                        e[2] = 0;
                        e[3] = 1;
                    }
                }
                base->time = 0;
                base->seek = -1;
                base->ticks = 0;
                base->active = 0;
                s->active = 1;
                s->time = target;
                s->first = event;
                s->current = event;
                Event* prev;
                while ((prev = event++)[1].type != 5) {
                    if (event->time < prev->time) {
                        fn_8005C330(0, lbl_8027D38C, event->time, prev->time);
                    }
                }
                while (s->current->time < target) {
                    if (s->current->type == 5) {
                        for (int i = 0; i < 2; i++) {
                            fn_800583D8(i);
                        }
                        State* reset = (State*)lbl_802C05B0;
                        base->first = 0;
                        State* base = reset;
                        base->current = 0;
                        u8* slot = (u8*)base;
                        for (int i = 0; i < 2; i++, slot += 4) {
                            u8* e = slot + 8;
                            if (e) {
                                *(u16*)e = 0;
                                e[2] = 0;
                                e[3] = 1;
                            }
                        }
                        base->time = 0;
                        base->seek = -1;
                        base->ticks = 0;
                        base->active = 0;
                        break;
                    }
                    s->current++;
                }
                fn_8005C460();
            } else {
                s->time = target;
                s->seek = -1;
            }
        } else {
            s->time += (s->ticks % 3 == 0 ? 16 : 17);
        }
    }
}
#pragma use_lmw_stmw reset

extern "C" void fn_800581CC(void) {
    unsigned char* base = lbl_802C05B0;
    if (base[0xa] == 1) {
        s32 v = 1;
        s32 old = base[0xb];
        if (base[0xe] == 1) {
            v = 2;
        }
        base[0xb] = v;
        if ((unsigned char)v != old) {
            fn_8005869C(0x8000, (unsigned char)v);
        }
    }
}

extern "C" void fn_80058230(void) {
    s32 i = 0;
    do {
        s32 id = i + 0x8000;
        if (lbl_802C05B0[i * 4 + 0xa] != 0 && fn_8005871C(id) == 0) {
            fn_800583D8(i);
        }
        i++;
    } while (i < 2);
}

extern "C" void fn_800583D8(s32 idx);
extern "C" void fn_80058628(void* a, s32 b, s32 c);
extern "C" void fn_800582A0(s32 idx, s32 val) {
    unsigned char* base = lbl_802C05B0;
    unsigned char* e = base + idx * 4 + 8;
    if (idx < 0 || idx >= 2) {
        return;
    }
    fn_800583D8(idx);
    bool b = false;
    if (idx == 0 && base[0xe] == 1) {
        b = true;
    }
    s32 mode = 1;
    if (b) {
        mode = 2;
    }
    fn_80058628((void*)(idx + 0x8000), val, mode);
    *(unsigned short*)e = val;
    e[2] = 1;
    e[3] = mode;
}

extern "C" void fn_8005835C(s32 idx) {
    s32 id = idx + 0x8000;
    unsigned char* e = lbl_802C05B0 + idx * 4 + 8;
    switch (idx) {
    case 0:
    case 1:
        if (e[2] == 1) {
            fn_8005869C(id, 3);
            e[2] = 2;
            e[3] = 3;
        }
        break;
    }
}

extern "C" unsigned char lbl_802C05B0[];
extern "C" void fn_8005869C(s32 param_1, s32 param_2);

extern "C" unsigned char lbl_802C05B0[];
extern "C" void NaviAudio_stopSe(s32 param_1);
extern "C" void fn_800583D8(s32 idx) {
    s32 id = idx + 0x8000;
    unsigned char* e = lbl_802C05B0 + idx * 4 + 8;
    switch (idx) {
    case 0:
    case 1:
        if (e[2] != 0) {
            NaviAudio_stopSe(id);
        }
        if (e != 0) {
            *(unsigned short*)e = 0;
            e[2] = 0;
            e[3] = 1;
        }
        break;
    }
}

extern "C" void fn_800590D0(s32, s32*, s32*);
extern "C" void fn_8005CB2C(int);
extern "C" s32 fn_8005C764(s32);
extern "C" void fn_8005C940(s32);
extern s32 lbl_802FF124;
#pragma push
#pragma use_lmw_stmw off
extern "C" void fn_8005845C(void* handle, s32 id, s32 mode, f32 volume, s32 x, s32 y) {
    u8* p;
    u8* slots = lbl_802C05F0;
    fn_8005C424();
    if (((s32)handle >= 1) && ((s32)handle <= 0xFFFF) && ((mode == 1) || (mode == 2)) && (fn_80058D70(id) != 0)) {
        fn_8005B454(0xC0, id, 0);
        if (fn_80058DB8(id) != 0) {
            fn_8005B454(0xC0, id, 1);
        }
        p = (u8*)fn_80059190((s32)handle);
        if (p) {
            fn_800595FC(p);
        }
        fn_800590D0(id, &x, &y);
        if (id == 0x89) {
            lbl_802FF124 = 1;
        }
        if ((id == 2) || (id == 0x70) || (id == 0x25)) {
            lbl_802FF124 = 0;
        }
        p = (u8*)fn_80059190(0);
        if (p == 0) {
            p = slots + (id % 16) * 0x18;
            fn_800595FC(p);
        }
        *(s16*)(p + 0x8) = (s32)handle;
        *(s32*)(p + 0x0) = id;
        *(u8*)(p + 0x13) = mode;
        *(s16*)(p + 0x10) = 0x80;
        *(s32*)(p + 0x4) = 0;
        *(f32*)(p + 0xC) = volume;
        *(u8*)(p + 0x14) = (s8) x;
        *(u8*)(p + 0x15) = (s8) y;
        fn_80059338(p);
        fn_8005B6CC(0xC0, id, 0);
        if (fn_80058DB8(id) != 0) {
            fn_8005B6CC(0xC0, id, 1);
        }
        fn_8005CB2C(id);
        fn_8005C764(id);
        fn_8005C940(id);
    }
    fn_8005C460();
}
#pragma pop

extern "C" void fn_80058628(void* a, s32 b, s32 c) {
    fn_8005845C(a, b, c, 0.0f, -1, -1);
}

extern "C" void fn_80058654(void* a, s32 b, s32 c, f32 d) {
    fn_8005845C(a, b, c, d, -1, -1);
}

extern "C" void NaviAudio_startSePanPitch(void* a, s32 b, s32 c, f32 d, s32 e, s32 f) {
    fn_8005845C(a, b, c, d, e, f);
}

extern "C" void fn_8005869C(s32 param_1, s32 param_2) {
    fn_8005C424();
    if (param_1 >= 1 && param_1 <= 0xffff && param_2 >= 1 && param_2 <= 3) {
        u8* p = (u8*)fn_80059190(param_1);
        if (p != 0) {
            p[0x13] = param_2;
            *(u16*)(p + 0x10) = 0x80;
        }
    }
    fn_8005C460();
}

extern "C" s32 fn_80058740(s32, s32);
extern "C" s32 fn_8005871C(s32 p) {
    return fn_80058740(p, 0);
}

extern "C" s32 fn_80058740(s32 param_1, s32 param_2) {
    s32 result = 0;
    fn_8005C424();
    if (param_1 >= 1 && param_1 <= 0xffff) {
        s32* p = (s32*)fn_80059190(param_1);
        if (p != 0 && (param_2 == 0 || param_2 == *p)) {
            result = 1;
        }
    }
    fn_8005C460();
    return result;
}

extern "C" s32 fn_800587CC(s32 param_1, s32 param_2) {
    s32 result = 0;
    fn_8005C424();
    if (param_1 >= 1 && param_1 <= 0xffff) {
        s32* p = (s32*)fn_80059190(param_1);
        if (p != 0 && (param_2 == 0 || param_2 == *p)) {
            switch (((u8*)p)[0x12]) {
            case 1:
                result = 1;
                break;
            case 2:
                result = 2;
                break;
            }
        }
    }
    fn_8005C460();
    return result;
}

extern "C" u32 strlen(const char*);
extern "C" int strncmp(const char*, const char*, u32);
extern u32 lbl_802FC724;
extern "C" s32 fn_8005887C(s32 param_1) {
    extern f64 lbl_80300238;
    extern f64 lbl_80300240;
    extern f64 lbl_80300248;
    union {
        f64 d;
        u32 w[2];
    } u;
    u8* p;
    s32 r;
    u32 v;
    if (fn_80058D70(param_1) == 0) {
        return 0;
    }
    p = lbl_8026D4BC + param_1 * 0xc;
    v = *(u32*)(p + 4);
    u.w[0] = 0x43300000;
    u.w[1] = v ^ 0x80000000;
    r = lbl_8027D340[p[0]];
    r += (s32)((lbl_80300238 * (u.d - lbl_80300248)) / lbl_80300240);
    if (v == 1000000) {
        r = 1000000;
    }
    return r;
}

extern "C" s32 fn_80058930(s32 idx) {
    extern f64 lbl_80300238;
    extern f64 lbl_80300240;
    extern f64 lbl_80300248;
    union {
        f64 d;
        u32 w[2];
    } u;
    u32 v;
    s32 r;
    if (fn_80058D70(idx) == 0) {
        return 0;
    }
    v = *(u32*)(lbl_8026D4BC + idx * 0xc + 4);
    u.w[0] = 0x43300000;
    u.w[1] = v ^ 0x80000000;
    r = (s32)((lbl_80300238 * (lbl_80300248 - u.d)) / lbl_80300240);
    if (v == 1000000) {
        r = 1000000;
    }
    return r;
}

extern "C" void NaviAudio_stopSe(s32 param_1) {
    fn_8005C424();
    if (param_1 >= 1 && param_1 <= 0xffff) {
        u32 handle = fn_80059190(param_1);
        if (handle != 0) {
            fn_800595FC((void*)handle);
        }
    }
    fn_8005C460();
}

extern "C" void fn_80058A28(s32 param_1) {
    fn_8005C424();
    fn_8005B454(1, param_1, 0);
    if (fn_80058DB8(param_1) != 0) {
        fn_8005B454(1, param_1, 1);
    }
    fn_8005C460();
}

extern "C" s32 fn_80058A88(s32 param_1) {
    s32 result;
    fn_8005C424();
    result = fn_8005B82C(1, param_1, 0) != 0;
    if (result != 0) {
        if (fn_80058DB8(param_1) != 0) {
            result = fn_8005B82C(1, param_1, 1) != 0;
        }
    }
    fn_8005C460();
    return result;
}

extern "C" BOOL fn_80058B18(s32 param_1) {
    u32 result;
    fn_8005C424();
    result = fn_8005B97C(1, param_1, 0);
    fn_8005C460();
    return !result;
}

extern "C" void fn_80058B64(s32 param_1) {
    fn_8005C424();
    fn_8005B6CC(1, param_1, 0);
    if (fn_80058DB8(param_1) != 0) {
        fn_8005B6CC(1, param_1, 1);
    }
    fn_8005C460();
}

extern "C" void fn_80058BC4(void) {
    fn_8005C424();
    fn_8005B6CC(1, -1, 0);
    fn_8005B6CC(1, -1, 1);
    fn_8005C460();
}

extern "C" s32 NaviAudio_getSeHandle(s32 idx) {
    u8* p = lbl_8026D4BC + idx * 0xc;
    if (fn_80058D70(idx) != 0) {
        return (p[1] << 3) + 0x4000;
    }
    return 0;
}

extern "C" void fn_80058C5C(void) {
    s32 i = 0;
    do {
        fn_80059290(&lbl_802C05F0[i * 0x18]);
        lbl_802C05F0[i * 0x18 + 0x16] = i;
        i++;
    } while (i < 0x10);
}

extern "C" void fn_80058CB0(void) {
    s32 i = 0;
    do {
        fn_800592CC(&lbl_802C05F0[i * 0x18]);
        i++;
    } while (i < 0x10);
}

extern "C" void fn_80058D00(void) {
    void fn_800595FC(void* p);
    s32 i = 0;
    do {
        fn_800595FC(&lbl_802C05F0[i * 0x18]);
        i++;
    } while (i < 0x10);
}

extern "C" void fn_80058D50(void* p) {
    fn_800595FC(p);
}

extern "C" s32 fn_80058D70(s32 idx) {
    u8* base = lbl_8026D4BC;
    s32 off = idx * 0xc;
    u8 t;
    if (idx <= 0 || idx > 0x152a) {
        return 0;
    }
    t = base[off];
    if (t == 0 || t >= 4) {
        return 0;
    }
    return 1;
}

extern "C" s32 fn_80058DB8(s32 param_1) {
    u8* p;
    s32 valid;
    s32 t;
    s32 r;
    p = lbl_8026D4BC + param_1 * 0xc;
    if (param_1 <= 0 || param_1 > 0x152a) {
        valid = 0;
    } else if (p[0] == 0 || p[0] >= 4) {
        valid = 0;
    } else {
        valid = 1;
    }
    if (valid == 0) {
        return 0;
    }
    t = strlen(*(char**)(p + 8));
    t += *(s32*)(p + 8);
    t -= 6;
    r = strncmp((char*)t, (char*)&lbl_802FC724, 3);
    return (u32)r == 0 ? 1 : 0;
}

extern "C" void fn_80058E5C(s32 idx, s32* a, s32* b) {
    *a = 0x40;
    *b = 0;
    if (idx == 0xe || idx == 0xe1 || idx == 0xe2) {
        *b = 0x50;
    } else if ((idx >= 0x77 && idx <= 0x7a) || idx == 0x88 || idx == 0x89) {
        *b = 0x60;
    } else if (idx >= 0x5c && idx <= 0x6e) {
        *b = 0x30;
    } else if (idx == 0x8b || idx == 0x8c) {
        *b = 0x50;
    } else if (idx <= 0x2d) {
        *b = 0x20;
    } else if (idx == 0x39 || idx == 0xf0 || idx == 0x115 || idx == 0x116 || idx == 0x117 || idx == 0x11a) {
        *b = 0x30;
    } else if (idx >= 0x128 && idx <= 0x16d) {
        *b = 0x40;
        *a = 0x20;
    } else if ((idx >= 0x72d && idx <= 0x78e) || (idx >= 0x131f && idx <= 0x143a) || (idx >= 0xfb && idx <= 0x102)) {
        *a = 0x30;
    } else if (idx == 0x2e5 || idx == 0x350 || idx == 0x8f4 || idx == 0x94e || idx == 0xeb6 || idx == 0xf0d) {
        *a = 0x40;
    } else if (idx >= 0x16e && idx <= 0x17d) {
        *b = 0x7f;
        *a = 0x60;
    } else if ((idx >= 0x17e && idx <= 0x131e) || idx == 0x36 || idx == 0x72 || idx == 0x74 || idx == 0x75 || (idx >= 0x11c && idx <= 0x123)) {
        *a = 0x50;
    } else if (idx >= 0xf6 && idx <= 0xf9) {
        *a = 0x20;
    } else if (idx == 0x86 || idx == 0x87) {
        *a = 0x50;
    } else if (idx == 0x83) {
        *b = 0x40;
    } else if (idx == 0x84) {
        *b = 0x30;
    } else if (idx == 0x85) {
        *b = 0x38;
    } else if (idx == 0x10e || idx == 0x10f) {
        *b = 0x40;
    }
}

extern "C" void fn_800590D0(s32 param_1, s32* param_2, s32* param_3) {
    s32 local_14;
    s32 local_18;
    fn_80058E5C(param_1, &local_14, &local_18);
    if (*param_2 == -1) {
        *param_2 = local_14;
    }
    if (*param_2 < 0) {
        *param_2 = 0;
    }
    if (*param_2 > 0x7f) {
        *param_2 = 0x7f;
    }
    if (*param_3 == -1) {
        *param_3 = local_18;
    }
    if (*param_3 < 0) {
        *param_3 = 0;
    }
    if (*param_3 > 0x7f) {
        *param_3 = 0x7f;
    }
    *param_3 = 0;
}

extern "C" s32 fn_80059190(s32 idx)
{
    u8* p = lbl_802C05F0;
    u8* ret = NULL;
    s32 i;

    if (idx >= 0 && idx <= 0xffff) {
        for (i = 0; i < 16; i++) {
            if (*(u16*)(p + 0x8) == idx) {
                ret = p;
                break;
            }
            p += 0x18;
        }
    }
    return (s32)ret;
}

extern "C" float lbl_80300230;
extern "C" void fn_80059290(void* p) {
    unsigned char* q = (unsigned char*)p;
    if (q == 0) {
        return;
    }
    *(s32*)(q + 0x0) = 0;
    *(s32*)(q + 0x4) = 0;
    *(s16*)(q + 0x8) = 0;
    q[0x12] = 0;
    q[0x13] = 0;
    *(s16*)(q + 0xa) = 0;
    *(float*)(q + 0xc) = 0.0f;
    q[0x14] = 0x40;
    q[0x15] = 0;
}

extern "C" void fn_800592CC(void* p) {
    if (p != nullptr && *((u8*)p + 0x12) != 0) {
        if (*((u8*)p + 0x12) == 1) {
            fn_80059338(p);
        }
        if (*((u8*)p + 0x12) == 2) {
            fn_80059768(p);
        }
        if (*((u8*)p + 0x12) == 2) {
            fn_80059B68(p);
        }
    }
}

extern "C" void fn_8005A4D4(s32,s32,s32,s32,s32,s32,s32,f32);
#pragma push
#pragma use_lmw_stmw off
extern "C" void fn_80059338(void* p) {
    extern s32 fn_80059FE8(s32, void*);
    extern void fn_8005A4D4(s32,s32,s32,s32,s32,s32,s32,f32);
    extern char lbl_8027D40C[];
    extern s32 lbl_802FF120;
    s32 status;
    s32 right;
    u8* q = (u8*)p;
    if (!q) return;
    s32 key = *(s32*)q;
    u8* entry = lbl_8026D4BC + key * 12;
    int valid;
    if (key <= 0 || key > 0x152a) valid = 0;
    else if (!*entry || *entry >= 4) valid = 0;
    else valid = 1;
    if (!valid) {
        fn_800595FC(q);
        return;
    }
    key = *(s32*)q;
    u8* base = lbl_8026D4BC;
    s32 offset = key * 12;
    entry = lbl_8026D4BC + key * 12;
    if (key <= 0 || key > 0x152a) valid = 0;
    else if (!*entry || *entry >= 4) valid = 0;
    else valid = 1;
    int stereo;
    if (!valid) stereo = 0;
    else {
        u32 len = strlen(*(char**)(entry + 8));
        len += *(u32*)(entry + 8);
        len -= 6;
        s32 r = strncmp((char*)len, (char*)&lbl_802FC724, 3);
        stereo = (u32)__cntlzw(r) >> 5;
    }
    if (q[0x13] < 1 || q[0x13] >= 3) return;
    *(s16*)(q + 10) = fn_80059FE8(q[0x13], *(void**)q);
    switch (base[offset]) {
    case 1: case 2: case 3: break;
    case 0: default: fn_800595FC(q); return;
    }
    s32 ch = q[0x16] * 2 + 128;
    switch (q[0x12]) {
    case 2: break;
    case 0:
        fn_8005B454(ch, *(s32*)q, 0);
        if (stereo) fn_8005B454(ch+1, *(s32*)q, 1);
        q[0x12] = 1;
    case 1:
        s32 left = fn_8005B82C(ch, *(s32*)q, 0);
        if (left && (!stereo || (right = fn_8005B82C(ch+1, *(s32*)q, 1)))) {
            lbl_802FF120 = *(s32*)q;
            fn_8005A4D4(ch, *(s32*)q, left, 0, (u8)((u32)*(u16*)(q+10) >> 8), (u8)(stereo ? 0 : q[20]), q[21], *(f32*)(q+12));
            if (stereo) fn_8005A4D4(ch+1, *(s32*)q, right, 0, (u8)((u32)*(u16*)(q+10) >> 8), 127, q[21], *(f32*)(q+12));
            q[0x12] = 2;
        } else if ((status = fn_8005B97C(ch, *(s32*)q, 0)) != 0 || (stereo && (status = fn_8005B97C(ch+1, *(s32*)q, 1)) != 0)) {
            fn_8005C330(0, lbl_8027D40C);
            fn_800595FC(q);
        }
    }
}
#pragma pop
extern "C" void fn_8005CAD4(int);
extern "C" s32 fn_8005C854(s32);
extern "C" void fn_8005A6F4(void*);
extern "C" u32 strlen(const char*);
extern "C" int strncmp(const char*, const char*, u32);
#pragma push
#pragma use_lmw_stmw off
extern "C" void fn_800595FC(void* p) {
    u8* q = (u8*)p;
    s32 id = *(s32*)q;
    s32 ch = q[0x16] * 2 + 128;
    if (!q) return;
    fn_8005CAD4(id);
    if (!q[0x12]) return;
    s32 key = *(s32*)q;
    u8* entry = lbl_8026D4BC + key * 12;
    int valid;
    if (key <= 0 || key > 0x152a) valid = 0;
    else if (!*entry || *entry >= 4) valid = 0;
    else valid = 1;
    int stereo;
    if (!valid) stereo = 0;
    else {
        u32 len = strlen(*(char**)(entry + 8));
        stereo = strncmp(len + *(char**)(entry + 8) - 6, (char*)&lbl_802FC724, 3) == 0;
    }
    switch (*entry) {
    case 1: case 2: case 3:
        fn_8005A6F4((void*)ch);
        fn_8005B6CC(ch, *(s32*)q, 0);
        if (stereo) {
            fn_8005A6F4((void*)(ch+1));
            fn_8005B6CC(ch+1, *(s32*)q, 1);
        }
    }
    if (q != 0) {
    *(s32*)(q + 0x0) = 0;
    *(s32*)(q + 0x4) = 0;
    *(s16*)(q + 0x8) = 0;
    q[0x12] = 0;
    q[0x13] = 0;
    *(s16*)(q + 0xa) = 0;
    *(float*)(q + 0xc) = 0.0f;
    q[0x14] = 0x40;
    q[0x15] = 0;
    }
    fn_8005C854(id);
}

extern "C" s32 fn_80059FE8(s32, void*);
extern "C" void fn_8005A06C(void*);
extern "C" void fn_80059B68(void* p) {
    u8* q = (u8*)p;
    if (!q) return;
    if (q[0x12] != 2) return;
    int offset;
    s32 id, ch;
    int stereo;
    s32 volume = *(u16*)(q + 0xa);
    s32 key = *(s32*)q;
    u8* entry = lbl_8026D4BC + key * 12;
    int valid;
    if (key <= 0 || key > 0x152a) valid = 0;
    else if (!*entry || *entry >= 4) valid = 0;
    else valid = 1;
    if (!valid) {
        *(u16*)(q + 0xa) = 0;
    } else {
        s32 target = fn_80059FE8(q[0x13], (void*)key);
        if (target > volume) {
            volume += *(u16*)(q + 0x10);
            if (volume > target) volume = target;
        } else if (target < volume) {
            volume -= *(u16*)(q + 0x10);
            if (volume < target) volume = target;
        }
    }
    *(u16*)(q + 0xa) = volume;
    if (volume == 0) {
        id = *(s32*)q;
        ch = q[0x16] * 2 + 128;
        if (!q) return;
        fn_8005CAD4(id);
        if (!q[0x12]) return;
        s32 key = *(s32*)q;
        u8* table = lbl_8026D4BC;
        offset = key * 12;
        u8* entry = table + offset;
        int valid;
        if (key <= 0 || key > 0x152a) valid = 0;
        else if (!*entry || *entry >= 4) valid = 0;
        else valid = 1;
        if (!valid) stereo = 0;
        else {
            s32 t = strlen(*(char**)(entry + 8));
            t += *(s32*)(entry + 8);
            t -= 6;
            s32 r = strncmp((char*)t, (char*)&lbl_802FC724, 3);
            stereo = (u32)r == 0 ? 1 : 0;
        }
        switch ((s32)table[offset]) {
        case 1: case 2: case 3:
            fn_8005A6F4((void*)ch);
            fn_8005B6CC(ch, *(s32*)q, 0);
            if (stereo) {
                fn_8005A6F4((void*)(ch+1));
                fn_8005B6CC(ch+1, *(s32*)q, 1);
            }
        }
        if (q != 0) {
            *(s32*)(q + 0x0) = 0;
            *(s32*)(q + 0x4) = 0;
            *(s16*)(q + 0x8) = 0;
            q[0x12] = 0;
            q[0x13] = 0;
            *(s16*)(q + 0xa) = 0;
            *(float*)(q + 0xc) = 0.0f;
            q[0x14] = 0x40;
            q[0x15] = 0;
        }
        fn_8005C854(id);
    } else {
        fn_8005A06C(q);
    }
}

extern "C" double fn_80059DA0(void* p) {
    extern const double lbl_80300250;
    extern const double lbl_80300258;
    extern const double lbl_80300260;
    extern const double lbl_80300268;
    extern const double lbl_80300270;
    extern const double lbl_80300278;
    extern const double lbl_80300280;
    extern const double lbl_80300288;
    extern const double lbl_80300290;
    extern const double lbl_80300298;
    extern const double lbl_803002A0;
    s32 id = (s32)p;
    u8* entry = lbl_8026D4BC + id * 12;
    double volume = lbl_80300250;
    int valid;
    if (id <= 0 || id > 0x152a) {
        valid = 0;
    } else if (!entry[0] || entry[0] >= 4u) {
        valid = 0;
    } else {
        valid = 1;
    }
    if (!valid) {
        return lbl_80300258;
    }
    if (entry[2]) {
        volume *= (double)entry[2] * lbl_80300260;
    }
    if ((id >= 0x17E && id <= 0x72C) || (id >= 0x16E && id <= 0x172)) {
        return volume * lbl_80300268;
    }
    if ((id >= 0x78F && id <= 0xD4F) || (id >= 0x173 && id <= 0x178)) {
        return volume * lbl_80300268;
    }
    if ((id >= 0xD50 && id <= 0x131E) || (id >= 0x179 && id <= 0x17D)) {
        return volume * lbl_80300270;
    }
    if (id >= 0x128 && id <= 0x16D) {
        return volume * lbl_80300268;
    }
    if ((id >= 0x72D && id <= 0x78E) || (id >= 0x131F && id <= 0x143A)) {
        return volume * lbl_80300268;
    }
    if (id >= 0x143B && id <= 0x14E3) {
        volume *= lbl_80300278;
        if (lbl_802FF124 != 0) {
            return volume * lbl_80300280;
        }
        return volume;
    }
    if (id >= 0x14E4 && id <= 0x152A) {
        return volume * lbl_80300288;
    }
    if (id < 0x128) {
        if (id <= 0x2D) {
            volume *= lbl_80300290;
        } else {
            volume *= lbl_80300298;
        }
        if ((lbl_802FF124 != 0) && id >= 0x2E && id != 0x89
            && id != 0x39 && id != 0x3A && id != 0x3B && id != 0x3C
            && id != 0xDF && id != 0xE0 && (id < 0xFB || id > 0x102)
            && id != 0x71 && id != 0x8B) {
            volume *= lbl_803002A0;
        }
    }
    return volume;
}

#pragma pop

extern "C" s32 fn_8005CB9C(s32 param_1, s32 param_2);
typedef u8 VoiceParam; // volume, pan... (0-0x7f)
extern "C" void fn_8005A688(void* a, VoiceParam b, VoiceParam c, VoiceParam d, f32 f);

extern "C" s32 fn_80059FE8(s32 mode, void* p) {
    s32 result;
    double v = fn_80059DA0(p);
    if (v > lbl_803002B0) {
        v = lbl_803002B0;
    }
    switch (mode) {
    default:
        result = 0;
        break;
    case 1:
        result = (s32)v;
        break;
    case 2:
        result = (s32)v / 2;
        break;
    }
    return result;
}

extern "C" void fn_8005A06C(void* p) {
    u8* q = (u8*)p;
    s32 ch = q[0x16] * 2 + 128;
    s32 stereo = fn_80058DB8(*(s32*)q);
    s32 volume;
    s32 pan;
    if (q != NULL && q[0x12] != 0) {
        if (fn_80058D70(*(s32*)q) != 0) {
            switch (lbl_8026D4BC[*(s32*)q * 0xc]) {
            case 0:
                break;
            case 1:
            case 2:
            case 3:
                volume = fn_8005CB9C(*(s32*)q, *(u16*)(q + 0xa));
                if (stereo) {
                    pan = 0;
                } else {
                    pan = q[0x14];
                }
                volume /= 256;
                fn_8005A688((void*)ch, volume, pan, q[0x15], *(f32*)(q + 0xc));
                if (stereo) {
                    fn_8005A688((void*)(ch + 1), volume, 0x7f, q[0x15], *(f32*)(q + 0xc));
                }
                break;
            }
        }
    }
}

extern "C" char* fn_8005A220(s32 param_1, char* out) {
    u8* p = lbl_8026D4BC + param_1 * 0xc;
    s32 valid;
    char* s;
    char* name;
    s32 i;
    out[0] = 0;
    if (param_1 <= 0 || param_1 > 0x152a) {
        valid = 0;
    } else if (p[0] == 0 || p[0] >= 4) {
        valid = 0;
    } else {
        valid = 1;
    }
    if (valid == 0) {
        return out;
    }
    name = *(char**)(p + 8);
    for (s = name; *s != 0; s++) {
        if (*s == '/') {
            name = s + 1;
        }
    }
    for (i = 0; i < 0xff; i++, name++) {
        if (*name == '.') {
            break;
        }
        out[i] = *name;
    }
    out[i] = 0;
    return out;
}

extern char lbl_8027D45C[];
extern char lbl_8027D478[];
extern "C" void fn_8005A74C(u8*);
extern "C" void* fn_8005BF40(s32, s32, s32);
extern "C" u32 fn_8005B2C8(void*, u32, void*, u32, void*);
extern "C" u32 fn_80148694(int, void*, int, int, int, int, int, int, int, int, int, u32 (*)(void*, u32, void*, u32, void*), void*, int);
extern "C" void fn_8005A33C(void) {
    extern u8 lbl_802C0770[];
    u8* p = lbl_802C0770;
    if (lbl_802FF0F8++ == 0) {
        lbl_802FF0FC = OSDisableInterrupts();
    }
    for (int i = 0; i < 16; i++, p += 0x2c) {
        fn_8005A74C(p);
        *(void**)p = fn_8005BF40(0x580, 2, i);
        if (!*(void**)p) {
            fn_8005C330((const char*)1, lbl_8027D45C);
        } else {
            *(u32*)(p + 4) = fn_80148694(255, *(void**)p, 0x9a0, 48000, 0, 64, 0, 0,
                                        0, 0, 0x30001, fn_8005B2C8, p, 0);
            if (*(u32*)(p + 4) == -1) {
                fn_8005C330((const char*)1, lbl_8027D478);
            }
        }
    }
    if (lbl_802FF0F8 && --lbl_802FF0F8 == 0) {
        OSRestoreInterrupts(lbl_802FF0FC);
    }
}

extern "C" void fn_8005A480(void) {}

extern "C" void fn_80059338(void*);
extern "C" void fn_80059768(void*);
extern "C" void fn_80059B68(void*);
extern "C" double fn_80059DA0(void*);
extern const double lbl_803002B0;
extern u8 lbl_802C0770[];
extern "C" void fn_8005ABF0(void*);
extern "C" BOOL fn_8005AD7C(u32);
extern "C" void fn_8005A484(void) {
    s32 i = 0;
    do {
        fn_8005ABF0(&lbl_802C0770[i * 0x2c]);
        i++;
    } while (i < 0x10);
}

extern char lbl_8027D490[];
extern "C" void fn_8005A830(void*, s32, s32, s32, s32, s32, f32);
#pragma push
#pragma use_lmw_stmw off
extern "C" void fn_8005A4D4(s32 id, s32 key, s32 a, s32 b, s32 c, s32 d, s32 e, f32 volume)
{
  u8 *voice;
  int i;
  u8 *voices = lbl_802C0770;
  if (id <= 0)
  {
    return;
    voice = voices;
  }
  for (i = 0; i < 16; i++, voice += 0x2c)
  {
    if ((*((s32 *) (voice + 0x14))) == id)
    {
      fn_8005ABF0(voice);
    }
  }

  for (i = 0; i < 16; i++)
  {
    voice = voices + (i * 0x2c);
    if (!fn_8005AD7C((u32) voice))
    {
      goto found;
    }
  }

  {
    fn_8005C330((const char *) 1, lbl_8027D490);
    int j;
    int lowest = 1000001;
    for (j = 0; j < 16; j++)
    {
      u8 *p = voices + (j * 0x2c);
      int priority = *((s32 *) ((lbl_8026D4BC + ((*((s32 *) (p + 0x10))) * 12)) + 4));
      if (priority <= lowest)
      {
        voice = p;
        lowest = priority;
      }
    }

  }
  found:
  fn_8005ABF0(voice);

  *((s32 *) (voice + 0x10)) = key;
  *((s32 *) (voice + 0x14)) = id;
  fn_8005A830(voice, a, b, c, d, e, volume);
}
#pragma pop

extern "C" void* fn_8005AE08(void*);
extern "C" void fn_8005AAC0(void*, f32, VoiceParam, VoiceParam, VoiceParam);
extern "C" void fn_8005A688(void* a, VoiceParam b, VoiceParam c, VoiceParam d, f32 f) {
    void* p = fn_8005AE08(a);
    if (p != 0) {
        fn_8005AAC0(p, f, b, c, d);
    }
}

extern "C" void fn_8005A6F4(void* a) {
    void* p = fn_8005AE08(a);
    if (p != 0) {
        fn_8005ABF0(p);
    }
}

extern "C" BOOL fn_8005A720(void* a) {
    return fn_8005AE08(a) != 0;
}

extern "C" void fn_8005A74C(u8* p) {
    u8 n;
    if (fn_8005A74C_isBadPtr(p)) {
        return;
    }
    n = lbl_802FF0F8;
    lbl_802FF0F8 = n + 1;
    if (n == 0) {
        lbl_802FF0FC = OSDisableInterrupts();
    }
    *(u32*)(p + 0x14) = 0;
    *(u32*)(p + 0x18) = 0;
    *(u32*)(p + 0x1c) = 0;
    *(f32*)(p + 0x20) = 0.0f;
    p[0x24] = 0;
    p[0x25] = 0x40;
    p[0x26] = 0;
    *(u32*)(p + 0xc) = 0;
    p[0x27] = 0;
    p[0x28] = 0;
    *(u32*)(p + 0x10) = 0;
    n = lbl_802FF0F8;
    if (n != 0) {
        n--;
        lbl_802FF0F8 = n;
        if (n == 0) {
            OSRestoreInterrupts(lbl_802FF0FC);
        }
    }
}

extern "C" void fn_80148AF8(void*, void*);
extern "C" void fn_8014826C(void*, int, int, int, int);
extern "C" u8 fn_80149380(void*);
extern "C" u32 fn_8005B32C(u8*);
extern "C" void fn_80148D3C(void*, u8, u8, u8, u8, u8);
extern "C" void fn_801490D8(void*, u32);
#pragma push
#pragma opt_propagation off
#pragma use_lmw_stmw off
extern "C" void fn_8005A830(void* voice, s32 data, s32 arg, s32 a, s32 b, s32 c, f32 rate) {
    extern void fn_8005AEFC(void*);
    extern u8 lbl_80249DF8[];
    extern s32 lbl_802FF120;
    u8* base = lbl_80249DF8 + 0x30000;
    s32 id = lbl_802FF120;
    u8* sample = (u8*)data;
    u8* p = (u8*)voice;
    int invalid;
    if (((u32)p & 0xf0000000) != 0x80000000) {
        fn_8005C330((const char*)1, base + 0x3574, base + 0x36b4, p);
        invalid = 1;
    } else invalid = 0;
    if (invalid) return;
    if (((u32)sample & 0xf0000000) != 0x80000000) {
        fn_8005C330((const char*)1, base + 0x3574, base + 0x36c8, sample);
        invalid = 1;
    } else invalid = 0;
    if (invalid) {
        fn_8005ABF0(p);
        return;
    }
    if (!lbl_802FF0F8++) lbl_802FF0FC = OSDisableInterrupts();
    *(u8**)(p + 0x18) = sample;
    *(s32*)(p + 0x1c) = arg;
    p[0x24] = a;
    p[0x25] = b;
    p[0x26] = c;
    *(f32*)(p + 0x20) = rate;
    p[8] = p[9] = 0;
    *(int*)(p + 0xc) = 0;
    bool first = id >= 0x17e && id <= 0x143a;
    p[0x27] = first ? 127 : 0;
    int second;
    if ((id >= 0x128 && id <= 0x16d) || (id >= 0x143b && id < 0x1460) ||
                 (id >= 0x1471 && id < 0x148b) || (id >= 0x1493 && id < 0x149c) ||
                 (id >= 0x14ab && id <= 0x14b8)) second = 1;
    else second = 0;
    p[0x28] = second ? 127 : 0;
    if (*(u32*)(sample + 8) > 48000) fn_8005C330((const char*)1, base + 0x36dc);
    fn_8005AEFC(p);
    fn_80148D3C(*(void**)(p + 4), p[0x24], p[0x25], p[0x26], p[0x27], p[0x28]);
    fn_801490D8(*(void**)(p + 4), fn_8005B32C(p));
    fn_80148AF8(*(void**)(p + 4), sample + 0x1c);
    fn_8014826C(*(void**)(p + 4), 0, 0x4d0, 0, 0);
    if (fn_80149380(*(void**)(p + 4))) fn_8005AEFC(p);
    else fn_8005ABF0(p);
    if (lbl_802FF0F8 && !--lbl_802FF0F8) OSRestoreInterrupts(lbl_802FF0FC);
}
#pragma pop

extern "C" BOOL fn_8005AD7C(u32 p);
extern "C" u32 fn_8005B32C(u8* p);
extern "C" void fn_80148D3C(void* voice, u8 a, u8 b, u8 c, u8 d, u8 e);
extern "C" void fn_801490D8(void* voice, u32 rate);
extern "C" void fn_8005AAC0(void* p, f32 f, VoiceParam b, VoiceParam c, VoiceParam d) {
    u8 n;
    if (fn_8005AAC0_isBadPtr(p)) {
        return;
    }
    if (!fn_8005AD7C((u32)p)) {
        return;
    }
    ((u8*)p)[0x24] = b;
    ((u8*)p)[0x25] = c;
    ((u8*)p)[0x26] = d;
    *(f32*)((u8*)p + 0x20) = f;
    n = lbl_802FF0F8;
    lbl_802FF0F8 = n + 1;
    if (n == 0) {
        lbl_802FF0FC = OSDisableInterrupts();
    }
    fn_80148D3C(*(void**)((u8*)p + 4), ((u8*)p)[0x24], ((u8*)p)[0x25], ((u8*)p)[0x26], ((u8*)p)[0x27],
                ((u8*)p)[0x28]);
    fn_801490D8(*(void**)((u8*)p + 4), fn_8005B32C((u8*)p));
    n = lbl_802FF0F8;
    if (n != 0) {
        n--;
        lbl_802FF0F8 = n;
        if (n == 0) {
            OSRestoreInterrupts(lbl_802FF0FC);
        }
    }
}

extern "C" void fn_8005ABF0(void* voice) {
    u8* p = (u8*)voice;
    u8 n;
    if (fn_8005ABF0_isBadPtr(p)) {
        return;
    }
    n = lbl_802FF0F8;
    lbl_802FF0F8 = n + 1;
    if (n == 0) {
        lbl_802FF0FC = OSDisableInterrupts();
    }
    if (fn_8005AD7C((u32)p)) {
        fn_80149580(*(void**)(p + 4));
    }
    fn_8005A74C(p);
    n = lbl_802FF0F8;
    if (n != 0) {
        n--;
        lbl_802FF0F8 = n;
        if (n == 0) {
            OSRestoreInterrupts(lbl_802FF0FC);
        }
    }
}

extern char lbl_8027D36C[];
extern char lbl_8027D510[];
extern "C" void fn_8005C330(const char*, ...);
extern "C" BOOL fn_8005AD7C(u32 p) {
    BOOL bad;
    if ((p & 0xF0000000) != 0x80000000) {
        fn_8005C330((const char*)1, lbl_8027D36C, lbl_8027D510, p);
        bad = TRUE;
    } else {
        bad = FALSE;
    }
    if (bad) {
        return FALSE;
    }
    return *(s32*)(p + 0x14) >= 1;
}

void* fn_8005AE08(s32 param_1)
{
    u8* p;
    s32 i;

    if (param_1 <= 0) {
        return NULL;
    }
    p = lbl_802C0770;
    for (i = 0; i < 2; i++) {
        if (*(s32*)(p + 0x14) == param_1) {
            return p;
        }
        if (*(s32*)(p + 0x40) == param_1) {
            return p + 0x2c;
        }
        if (*(s32*)(p + 0x6c) == param_1) {
            return p + 0x58;
        }
        if (*(s32*)(p + 0x98) == param_1) {
            return p + 0x84;
        }
        if (*(s32*)(p + 0xc4) == param_1) {
            return p + 0xb0;
        }
        if (*(s32*)(p + 0xf0) == param_1) {
            return p + 0xdc;
        }
        if (*(s32*)(p + 0x11c) == param_1) {
            return p + 0x108;
        }
        if (*(s32*)(p + 0x148) == param_1) {
            return p + 0x134;
        }
        p += 0x160;
    }
    return NULL;
}

extern char lbl_8027D550[];
extern "C" void fn_8005AEFC(void*);
extern "C" u32 fn_8005B2C8(void* a, u32 b, void* c, u32 d, void* e) {
    if (b + d < 0x4d0) {
        return 0;
    }
    if (b + d > 0x9a0) {
        fn_8005C330((const char*)1, lbl_8027D550);
    }
    fn_8005AEFC(e);
    return 0x4d0;
}

extern char lbl_8027D56C[];
extern "C" double fn_801E9FC0(double a, double b);
extern const double lbl_803002B8;
extern const double lbl_803002C0;
extern "C" u32 fn_8005B32C(u8* p) {
    BOOL bad;
    u8* q = *(u8**)(p + 0x18);
    u32 v;
    if (((u32)q & 0xF0000000) != 0x80000000) {
        fn_8005C330((const char*)1, lbl_8027D36C, lbl_8027D56C, q);
        bad = TRUE;
    } else {
        bad = FALSE;
    }
    if (bad) {
        return 24000;
    }
    v = (u32)(fn_801E9FC0(lbl_803002B8, *(f32*)(p + 0x20) / lbl_803002C0) * (double)*(u32*)(q + 8));
    if (v > 48000) {
        v = 48000;
    }
    if (v < 12000) {
        v = 12000;
    }
    return v;
}

extern u8 lbl_802C0A30[];
extern "C" void fn_8005BB28(u8* p);
extern "C" void fn_8005B400(void) {
    s32 i = 0;
    do {
        fn_8005BB28(&lbl_802C0A30[i * 0x5c]);
        i++;
    } while (i < 0x40);
}

extern "C" void fn_8005B450(void) {}

extern u8 lbl_80249DF8[];
extern "C" s32 fn_8005BAB4(s32);
extern "C" s32 fn_8005C1F0(s32);
extern "C" void fn_8005BD38(s32, u8*);
extern "C" char* fn_801E6768(char*, const char*);
extern "C" char* fn_801E66C0(char*, const char*);
extern "C" int DVDOpen(const char*, void*);
extern "C" int DVDClose(void*);
extern "C" int DVDReadAsyncPrio(void*, void*, s32, s32, void (*)(s32, u8*), s32);
#pragma push
#pragma use_lmw_stmw off
#pragma opt_propagation off
extern "C" void fn_8005B454(s32 ch, s32 id, s32 group) {
    char* base = (char*)lbl_80249DF8 + 0x30000;
    int channel = ch;
    if (!lbl_802FF0F8++) lbl_802FF0FC = OSDisableInterrupts();
    if (!fn_8005BAB4(id)) {
        u8* active = (u8*)fn_8005BBEC(id, group, -1, 1, 3);
        if (active) {
            for (int i = 0; i < active[1]; i++) {
                int current = active[i + 2];
                if (current == channel) goto done;
            }
            if (active[1] >= 16) {
                fn_8005C330(0, base + 0x3788, id);
            } else {
                active[2 + active[1]++] = channel;
            }
        } else {
            u8* p = (u8*)fn_8005BBEC(0, 0, -1, 0, -1);
            if (p) {
                char path[256];
                u8* entry = lbl_8026D4BC + id * 12;
                char* dirs = base + 0x34c8;
                u32 offset = entry[0] << 5;
                fn_801E6768(path, &dirs[offset]);
                fn_801E66C0(path, *(char**)(entry + 8));
                if (group) path[strlen(path) - 5] = 'r';
                if (!DVDOpen(path, p + 0x20)) {
                    fn_8005C330(0, base + 0x37b4, path);
                    goto done;
                }
                s32 size = (*(u32*)(p + 0x54) + 31) & ~31;
                void* buf = fn_8005BF40(size, fn_8005C1F0(id), id);
                if (!buf) {
                    fn_8005C330((char*)1, base + 0x37e8);
                    goto done;
                }
                *(void**)(p + 0x18) = buf;
                *(s32*)(p + 0x1c) = size;
                if (!DVDReadAsyncPrio(p + 0x20, buf, size, 0, fn_8005BD38, 2)) {
                    DVDClose(p + 0x20);
                    fn_8005C330(0, base + 0x3810, path);
                    fn_8005BE20(p);
                    goto done;
                }
                p[0] = 1;
                p[1] = 1;
                p[2] = channel;
                *(s32*)(p + 0x14) = id;
                p[0x12] = group;
            } else {
                fn_8005C330((char*)1, base + 0x3844);
            }
        }
    }
done:
    if (lbl_802FF0F8 && !--lbl_802FF0F8) OSRestoreInterrupts(lbl_802FF0FC);
}
extern "C" void fn_8005B6CC(s32 value, s32 id, s32 group) {
    u8* p;
    int i;
    int done = 0;
    if (lbl_802FF0F8++ == 0) {
        lbl_802FF0FC = OSDisableInterrupts();
    }
    while (!done) {
        done = 1;
        p = (u8*)fn_8005BBEC(id, group, value, 1, 3);
        if (!p) break;
        for (i = 0; i < p[1]; i++) {
            s32 current = p[i + 2];
            if (current == value) {
                if (p[1] == 1) {
                    p[1] = 0;
                    p[2] = 0;
                    if (p[0] == 1) {
                        p[0] = 2;
                    } else {
                        fn_8005BE20(p);
                    }
                } else if (p[1] >= 2) {
                    for (int j = i; j < p[1] - 1; j++) {
                        p[j + 2] = p[j + 3];
                    }
                    p[p[1] + 1] = 0;
                    p[1]--;
                }
                if (id < 0) done = 0;
            }
        }
    }
    if (lbl_802FF0F8 && --lbl_802FF0F8 == 0) {
        OSRestoreInterrupts(lbl_802FF0FC);
    }
}
#pragma pop
extern "C" s32 fn_8005B82C(s32 a, s32 id, s32 b) {
    u8* ptr;
    s32 result;
    u8 n = lbl_802FF0F8;
    lbl_802FF0F8 = n + 1;
    if (n == 0) {
        lbl_802FF0FC = OSDisableInterrupts();
    }
    if (a < 1 || a > 255) {
        result = 0;
    } else {
        int valid;
        u8* entry = lbl_8026D4BC + id * 12;
        if (id <= 0 || id > 0x152a) {
            valid = 0;
        } else {
            u8 type = *entry;
            if (type == 0 || type >= 4) valid = 0;
            else valid = 1;
        }
        if (!valid) result = 0;
        else if (lbl_802FC71C[*entry]) result = 1;
        else {
            ptr = (u8*)fn_8005BBEC(id, b, a, 3, -1);
            if (ptr != NULL) result = 1;
            else result = 0;
        }
    }
    n = lbl_802FF0F8;
    if (n != 0) {
        n--;
        lbl_802FF0F8 = n;
        if (n == 0) {
            OSRestoreInterrupts(lbl_802FF0FC);
        }
    }
    if (result != 0) {
        return *(s32*)(ptr + 0x18);
    }
    return 0;
}

extern "C" u32 fn_8005BBEC(s32, s32, s32, s32, s32);
extern "C" u32 fn_8005B97C(s32 a, s32 id, s32 b) {
    u32 result;
    u8 n = lbl_802FF0F8;
    lbl_802FF0F8 = n + 1;
    if (n == 0) {
        lbl_802FF0FC = OSDisableInterrupts();
    }
    if (a < 1 || a > 255) {
        result = 1;
    } else {
        int valid;
        u8* entry = lbl_8026D4BC + id * 12;
        if (id <= 0 || id > 0x152a) {
            valid = 0;
        } else {
            u8 type = *entry;
            if (type == 0 || type >= 4) valid = 0;
            else valid = 1;
        }
        if (!valid) result = 1;
        else if (lbl_802FC71C[*entry]) result = 0;
        else if (fn_8005BBEC(id, b, a, 1, 3)) result = 0;
        else result = 1;
    }
    n = lbl_802FF0F8;
    if (n != 0) {
        n--;
        lbl_802FF0F8 = n;
        if (n == 0) {
            OSRestoreInterrupts(lbl_802FF0FC);
        }
    }
    return result;
}

extern "C" s32 fn_8005BAB4(s32 idx) {
    u8* base = lbl_8026D4BC;
    s32 off = idx * 0xc;
    int t;
    if (!fn_80058D70(idx)) {
        return 1;
    }
    t = base[off];
    if (t >= 4) {
        return 1;
    }
    return lbl_802FC71C[t];
}

extern "C" void fn_8005BB28(u8* p) {
    u8 n = lbl_802FF0F8;
    lbl_802FF0F8 = n + 1;
    if (n == 0) {
        lbl_802FF0FC = OSDisableInterrupts();
    }
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    p[4] = 0;
    p[5] = 0;
    p[6] = 0;
    p[7] = 0;
    p[8] = 0;
    p[9] = 0;
    p[10] = 0;
    p[11] = 0;
    p[12] = 0;
    p[13] = 0;
    p[14] = 0;
    p[15] = 0;
    p[16] = 0;
    p[17] = 0;
    p[18] = 0;
    *(u32*)(p + 0x14) = 0;
    *(u32*)(p + 0x18) = 0;
    *(u32*)(p + 0x1c) = 0;
    n = lbl_802FF0F8;
    if (n != 0) {
        n--;
        lbl_802FF0F8 = n;
        if (n == 0) {
            OSRestoreInterrupts(lbl_802FF0FC);
        }
    }
}

#pragma push
#pragma use_lmw_stmw off
extern "C" u32 fn_8005BBEC(s32 id, s32 group, s32 value, s32 a, s32 b) {
    u8* base = lbl_802C0A30;
    u8* result = 0;
    u8 n = lbl_802FF0F8;
    lbl_802FF0F8 = n + 1;
    if (n == 0) {
        lbl_802FF0FC = OSDisableInterrupts();
    }
    int i = 0;
    u8* p = base;
    for (; i < 64; i++, p += 0x5c) {
        if (p[0x12] != group) continue;
        if (id >= 0) {
            if (*(s32*)(p + 0x14) != id) continue;
        } else if (!*(s32*)(p + 0x14)) continue;
        if (a >= 0 && p[0] != a) {
            if (b < 0) continue;
            if (b >= 0 && *(volatile u8*)p != b) continue;
        }
        if (value >= 0) {
            int count = p[1];
            int j;
            for (j = 0; j < count; j++) {
                if (p[j + 2] == value) break;
            }
            if (j >= count) continue;
        }
        result = p;
        break;
    }
    n = lbl_802FF0F8;
    if (n != 0) {
        n--;
        lbl_802FF0F8 = n;
        if (n == 0) {
            OSRestoreInterrupts(lbl_802FF0FC);
        }
    }
    return (u32)result;
}
#pragma pop
extern "C" s32 fn_801C7D34(void* p);
extern "C" void fn_8005BE20(u8*);
extern char lbl_8027D65C[];
extern char lbl_8027D69C[];
extern char lbl_8027D6C4[];
extern "C" void fn_8005BD38(s32 p1, u8* p2) {
    u8* p = lbl_802C0A30;
    if (fn_801C7D34(p2) == 0) {
        fn_8005C330((const char*)1, lbl_8027D65C, p2);
    }
    if (p1 <= 0) {
        fn_8005C330((const char*)1, lbl_8027D69C, p1);
    } else {
        u8* q = p;
        for (s32 i = 0; i < 0x40; i++) {
            if (q + 0x20 == p2) {
                if (q[0] == 2) {
                    fn_8005BE20(q);
                } else {
                    q[0] = 3;
                }
                return;
            }
            q += 0x5c;
        }
        fn_8005C330((const char*)0, lbl_8027D6C4);
    }
}

extern "C" void fn_8005C038(s32);
extern "C" void fn_8005BE20(u8* p) {
    u8 n = lbl_802FF0F8;
    lbl_802FF0F8 = n + 1;
    if (n == 0) {
        lbl_802FF0FC = OSDisableInterrupts();
    }
    if (*(u32*)(p + 0x18)) {
        fn_8005C038(*(s32*)(p + 0x18));
        *(u32*)(p + 0x18) = 0;
        *(u32*)(p + 0x1c) = 0;
    }
    {
    u8 n = lbl_802FF0F8;
    lbl_802FF0F8 = n + 1;
    if (n == 0) {
        lbl_802FF0FC = OSDisableInterrupts();
    }
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    p[4] = 0;
    p[5] = 0;
    p[6] = 0;
    p[7] = 0;
    p[8] = 0;
    p[9] = 0;
    p[10] = 0;
    p[11] = 0;
    p[12] = 0;
    p[13] = 0;
    p[14] = 0;
    p[15] = 0;
    p[16] = 0;
    p[17] = 0;
    p[18] = 0;
    *(u32*)(p + 0x14) = 0;
    *(u32*)(p + 0x18) = 0;
    *(u32*)(p + 0x1c) = 0;
    n = lbl_802FF0F8;
    if (n != 0) {
        n--;
        lbl_802FF0F8 = n;
        if (n == 0) {
            OSRestoreInterrupts(lbl_802FF0FC);
        }
    }
}
    n = lbl_802FF0F8;
    if (n != 0) {
        n--;
        lbl_802FF0F8 = n;
        if (n == 0) {
            OSRestoreInterrupts(lbl_802FF0FC);
        }
    }
}

extern "C" void* fn_8005BF40(s32 param_1, s32 param_2, s32 param_3) {
    void* p = fn_801BBCC8(lbl_802FE960, param_1);
    if (p == 0) {
        fn_8005C330((const char*)1, lbl_8027D714);
    } else {
        fn_8005C0BC(p, param_1, param_2, param_3);
    }
    return p;
}

extern "C" void* fn_8005BFC8(s32 param_1) {
    void* p = fn_801BBCC8(lbl_802FE960, param_1);
    if (p == 0) {
        fn_8005C330((const char*)1, lbl_8027D714);
    } else {
        fn_8005C0BC(p, param_1, 1, 0);
    }
    return p;
}

extern "C" void fn_8005C038(s32 param_1) {
    fn_801BBDC4(lbl_802FE960, param_1);
    fn_8005C170(param_1);
}

extern "C" void fn_8005C074(void) {
    s32 i = 0;
    lbl_802FF104 = 0;
    lbl_802FF108 = 0;
    do {
        fn_8005C21C(i);
        i++;
    } while (i < 0x100);
}

extern "C" void fn_8005C0BC(void* param_1, s32 param_2, s32 param_3, s32 param_4) {
    s32 idx = fn_8005C248(0);
    if (idx >= 0) {
        u8* p = lbl_802C2130 + idx * 12;
        *(void**)p = param_1;
        *(s32*)(p + 4) = param_2;
        p[0xa] = param_3;
        *(s16*)(p + 8) = param_4;
        lbl_802FF104 = lbl_802FF104 + 1;
        lbl_802FF108 = lbl_802FF108 + param_2;
    } else {
        fn_8005C330(0, lbl_8027D730, param_3, param_4);
    }
}

extern char lbl_8027D758[];
extern "C" void fn_8005C170(s32 param_1) {
    s32 idx = fn_8005C248(param_1);
    if (idx >= 0) {
        lbl_802FF104 = lbl_802FF104 - 1;
        lbl_802FF108 = lbl_802FF108 - *(s32*)((u8*)lbl_802C2130 + 4 + idx * 12);
        fn_8005C21C(idx);
    } else {
        fn_8005C330(0, lbl_8027D758, param_1);
    }
}

extern "C" s32 fn_8005C1F0(s32 idx) {
    if (idx < 0x2e) {
        return 3;
    }
    return idx >= 0x128 ? 5 : 4;
}

extern "C" s32 fn_8005C248(s32 idx) {
    s32 i;
    s32 ret = -1;
    for (i = 0; i < 0x100; i++) {
        if ((u32)idx == *(u32*)(lbl_802C2130 + i * 12)) {
            ret = i;
            break;
        }
    }
    return ret;
}

extern "C" void fn_8005C330(const char*, ...) {
}

extern "C" void fn_8005C380(void) {
    lbl_802FF114 = 0;
    lbl_802FF110 = 0;
    lbl_802FF10C = 0;
    fn_801BFEBC(lbl_802C2D30, lbl_8027D780);
    fn_801BFFF0(lbl_802C2D30);
}

extern "C" void fn_8005C3CC(void) {
    s32 t = *(s32*)(lbl_802C2D30 + 0x8);
    lbl_802FF110 = t;
    lbl_802FF114 = *(s32*)(lbl_802C2D30 + 0xc);
    fn_801BFFF0(lbl_802C2D30);
    if (lbl_802FF10C != 0) {
        fn_8005C330(0, lbl_8027D790);
    }
}

extern "C" void fn_8005C424(void) {
    lbl_802FF10C = lbl_802FF10C + 1;
    if (lbl_802FF10C == 1) {
        fn_801BFEE8(lbl_802C2D30);
    }
}

extern "C" void fn_8005C460(void) {
    lbl_802FF10C = lbl_802FF10C - 1;
    if (lbl_802FF10C == 0) {
        fn_801BFF24(lbl_802C2D30);
    }
}

extern "C" void* lbl_802FF118;
extern "C" void* fn_8005C498(void)
{
	return lbl_802FF118;
}

extern "C" void* lbl_802FF11C;
extern "C" void* fn_8005C4A0(void)
{
	return lbl_802FF11C;
}

extern "C" void* memset(void*, int, unsigned long);
extern "C" void fn_8005C4A8(u8 flag, s32** bufs)
{
    if (flag == 0) {
        s32* b;
        s32* a;
        int i;
        s32 first;
        BOOL same;
        s32 max;
        max = 0;
        b = bufs[1];
        a = bufs[0];
        same = TRUE;
        first = (a[0] + b[0]) / 2;
        for (i = 0; i < 160; i++) {
            s32 v = (a[i] + b[i]) / 2;
            s32 av = v < 0 ? -v : v;
            if (av > max) {
                max = av;
            }
            if (v != first) {
                same = FALSE;
            }
        }
        if (same) {
            max = 0;
        }
        memset(bufs[0], 0, 0x280);
        memset(bufs[1], 0, 0x280);
        memset(bufs[2], 0, 0x280);
        *(s32*)&lbl_802FF118 = max;
    }
}

extern "C" void fn_8005C710(void) {
    fn_801473F8(0, (void*)fn_8005C4A8, lbl_802C2D60, 0xff, 0, (void*)fn_8005C5DC, lbl_802C2D60, 0xff, 0);
}

extern "C" s32 fn_8005C764(s32 idx) {
    s32 i;
    s32 count;
    s32 flag = 0;
    u8* found;
    u8* p;

    if ((idx >= 0x107 && idx <= 0x10c) || idx == 0xcb || idx == 0xcc) {
        flag = 1;
    }
    if (flag == 0) {
        return idx;
    }
    count = 0;
    found = NULL;
    p = lbl_802C05F0;
    for (i = 0; i < 4; i++) {
        if (p[0x12] != 0 && *(s32*)p == 0x24) {
            found = p;
        }
        p += 0x18;
        if (p[0x12] != 0 && *(s32*)p == 0x24) {
            found = p;
        }
        p += 0x18;
        if (p[0x12] != 0 && *(s32*)p == 0x24) {
            found = p;
        }
        p += 0x18;
        if (p[0x12] != 0 && *(s32*)p == 0x24) {
            found = p;
        }
        p += 0x18;
        count += 3;
    }
    if (found == NULL) {
        return count;
    }
    found[0x13] = 2;
    *(u16*)(found + 0x10) = *(u16*)(found + 0xa) >> 2;
    return count;
}

extern "C" s32 fn_8005C854(s32 param) {
    u8* found;
    u8* p;
    s32 count;
    s32 i;
    s32 inRange = 0;

    if (param >= 0x107) {
        if (param <= 0x10c) {
            inRange = 1;
        }
    }
    if (param == 0xcb || param == 0xcc) {
        inRange = 1;
    }
    if (inRange == 0) {
        return param;
    }
    found = 0;
    p = lbl_802C05F0;
    count = 0;
    for (i = 0; i < 4; i++) {
        if (p[0x12] != 0 && *(s32*)p == 0x24) {
            found = p;
        }
        p += 0x18;
        if (p[0x12] != 0 && *(s32*)p == 0x24) {
            found = p;
        }
        p += 0x18;
        if (p[0x12] != 0 && *(s32*)p == 0x24) {
            found = p;
        }
        p += 0x18;
        if (p[0x12] != 0 && *(s32*)p == 0x24) {
            found = p;
        }
        p += 0x18;
        count += 3;
    }
    if (found == 0) {
        return count;
    }
    found[0x13] = 1;
    *(u16*)(found + 0x10) = 0x80;
    return 1;
}

extern "C" void fn_8005C940(s32 id) {
    s32 i;
    if (id == 0x45) {
        u8* found = NULL;
        u8* p = lbl_802C05F0;
        for (i = 0; i < 16; i++, p += 0x18) {
            if (p[0x12] && *(s32*)p <= 45) {
                found = p;
            }
        }
        if (found) {
            found[0x13] = 2;
            *(s16*)(found + 0x10) = 0x80;
        }
    } else if (id == 0x46) {
        u8* found = NULL;
        u8* p = lbl_802C05F0;
        for (i = 0; i < 16; i++, p += 0x18) {
            if (p[0x12] && *(s32*)p <= 45) {
                found = p;
            }
        }
        if (found) {
            found[0x13] = 1;
            *(s16*)(found + 0x10) = 0x80;
        }
    }
}

extern int lbl_802FF128;
extern int lbl_802FF12C;
extern int lbl_802FF130;
extern "C" void fn_8005CAC8(void) {
    lbl_802FF128 = 0;
}

extern "C" void fn_8005CAD4(int param_1) {
    if (param_1 != 0x13) {
        return;
    }
    lbl_802FF128 = 0;
}

extern "C" void fn_8005CAE8(int param_1, int param_2) {
    if (param_1 != 0x13) {
        return;
    }
    lbl_802FF128 += param_2;
}

extern "C" void fn_8005CB00(void) {
    lbl_802FF12C = 0;
    lbl_802FF130 = 0x20;
}

extern "C" void fn_8005CB14(void) {
    if (lbl_802FF130 >= 0x20) {
        return;
    }
    lbl_802FF130++;
}

extern "C" void fn_8005CB2C(int param_1) {
    s32 prev = lbl_802FF12C;
    if (lbl_802FF12C == 0 && param_1 == 0xd4) {
        lbl_802FF12C = 1;
    } else if (lbl_802FF12C != 0 && param_1 == 0xd3) {
        lbl_802FF12C = 0;
    }
    if (lbl_802FF12C != prev) {
        lbl_802FF130 = 1;
    }
}

extern "C" int fn_8005CB7C(int param_1) {
    if (param_1 == 0xd4 || param_1 == 0xd3) {
        return 0;
    }
    return 1;
}

extern "C" s32 fn_8005CB9C(s32 param_1, s32 param_2) {
    s32 bVar1;
    s32 flag;
    s32 lvl;
    s32 v;
    if (param_1 == 0xd4 || param_1 == 0xd3) {
        bVar1 = 0;
    } else {
        bVar1 = 1;
    }
    if (!bVar1) {
        return param_2;
    }
    if (param_2 <= 0) {
        return param_2;
    }
    flag = lbl_802FF12C;
    lvl = lbl_802FF130;
    if (flag != 0) {
        v = param_2 * (0x21 - lvl) / 32;
        if (v != 0) {
            return v;
        }
    }
    return 1;
}

extern "C" void fn_801D9F18(s32 a, s32 b);
extern "C" void GXClearVtxDesc(void);
extern "C" void GXSetNumChans(s32 a);
extern "C" void GXSetChanCtrl(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g);
extern "C" void GXSetChanMatColor(s32 a, void* b);
extern "C" void GXSetNumTexGens(s32 a);
extern "C" void GXSetNumTevStages(s32 a);
extern "C" void GXSetTevOrder(s32 a, s32 b, s32 c, s32 d);
extern "C" void GXSetTevOp(s32 a, s32 b);
extern "C" void GXSetBlendMode(s32 a, s32 b, s32 c, s32 d);
extern "C" void GXSetAlphaCompare(s32, s32, s32, s32, s32);
extern "C" void GXSetArray(s32, void*, s32);
extern "C" void GXLoadPosMtxImm(void*, s32);
extern "C" void GXSetCurrentMtx(s32);
extern "C" void GXCallDisplayList(void*, s32);
extern "C" void GXSetTevColorIn(s32, s32, s32, s32, s32);
extern "C" void GXSetTevColorOp(s32, s32, s32, s32, s32, s32);
extern "C" void GXSetTevAlphaIn(s32, s32, s32, s32, s32);
extern "C" void GXSetTevAlphaOp(s32, s32, s32, s32, s32, s32);
extern "C" void GXSetZCompLoc(s32);
extern "C" void GXSetZMode(s32, s32, s32);
extern "C" void GXSetFog(s32, f32, f32, f32, f32, void*);
extern "C" void GXSetCullMode(s32);
extern "C" void fn_801C5DA8(void*, void*, void*); // PSMTXConcat
extern u8 g_j3dSys[];
extern u32 lbl_802FBA70; // the fog's color
extern "C" void GXSetPointSize(s32 a, s32 b);
extern "C" void GXBegin(s32 a, s32 b, s32 c);
extern f32 lbl_802F0BC0[][2]; // JMath's sine/cosine table: {sin, cos} pairs, indexed by angle >> 5

inline f32 NaviSin(s16 angle) { return lbl_802F0BC0[(u16)angle >> 5][0]; }
inline f32 NaviCos(s16 angle) { return lbl_802F0BC0[(u16)angle >> 5][1]; }

static inline void NaviPosition3s16(const s16 x, const s16 y, const s16 z) {
    *(volatile s16*)0xCC008000 = x;
    *(volatile s16*)0xCC008000 = y;
    *(volatile s16*)0xCC008000 = z;
}

extern "C" void fn_8005CC04(void* self, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f) {
    *(f32*)((u8*)self + 0x0) = a;
    *(f32*)((u8*)self + 0x4) = b;
    *(f32*)((u8*)self + 0x8) = c;
    *(f32*)((u8*)self + 0xc) = d;
    *(f32*)((u8*)self + 0x10) = e;
    *(f32*)((u8*)self + 0x14) = f;
}

extern "C" void fn_8005CC20(void* self, f32 a, f32 b, f32 c, f32 d) {
    *(f32*)((u8*)self + 0x18) = a;
    *(f32*)((u8*)self + 0x1c) = b;
    *(f32*)((u8*)self + 0x20) = c;
    *(f32*)((u8*)self + 0x24) = d;
}

#pragma push
#pragma fp_contract off
extern "C" void fn_8005CC34(u8* p) {
    s16 x[3];
    s16 y[3];
    u32 color;
    f32 cos = NaviCos(*(s16*)(p + 0xc));
    f32 sin = NaviSin(*(s16*)(p + 0xc));
    int angle = 0;
    for (int i = 0; i < 3; i++, angle -= 0x5555) {
        f32 dx = *(f32*)(p + 0x10) * NaviSin(angle);
        f32 dy = *(f32*)(p + 0x14) * NaviCos(angle);
        x[i] = *(s16*)(p + 4) + (s32)(dx * cos + dy * sin);
        y[i] = *(s16*)(p + 6) + (s32)(dy * cos - dx * sin);
    }
    GXClearVtxDesc();
    fn_801D9F18(9, 1);
    GXSetNumChans(1);
    GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);
    color = *(u32*)(p + 8);
    GXSetChanMatColor(4, &color);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0xff, 0xff, 4);
    GXSetTevOp(0, 4);
    GXSetBlendMode(1, 4, 5, 0xf);
    GXBegin(0x90, 0, 3);
    NaviPosition3s16(x[0], y[0], 0);
    NaviPosition3s16(x[1], y[1], 0);
    NaviPosition3s16(x[2], y[2], 0);
}
#pragma pop
extern "C" void fn_8005CDE8(u8* param_1) {
    u32 local[2];
    s16 a;
    s16 b;
    volatile s16* hw;
    GXClearVtxDesc();
    fn_801D9F18(9, 1);
    GXSetNumChans(1);
    GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);
    local[0] = *(u32*)(param_1 + 8);
    GXSetChanMatColor(4, local);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0xff, 0xff, 4);
    GXSetTevOp(0, 4);
    GXSetBlendMode(1, 4, 5, 0xf);
    GXSetPointSize(param_1[0xc], 0);
    GXBegin(0xb8, 0, 1);
    a = *(s16*)(param_1 + 6);
    hw = (volatile s16*)0xCC008000;
    b = *(s16*)(param_1 + 4);
    *hw = b;
    *hw = a;
    *hw = 0;
}

extern "C" void GXInitTexObj(void*, void*, u16, u16, u32, u32, u32, u8);
extern "C" void GXLoadTexObj(void*, u32);
extern "C" void fn_801DD24C(void* obj, u32, u32, f32, f32, f32, u32, u32, u32);
extern u32 lbl_802FC728;
extern f32 lbl_80203B38[];
extern "C" void fn_8005CED8(u8* p) {
    u32 tex[8];
    u32 color;
    f32 x = *(f32*)(p + 0x1c);
    f32 w = *(u16*)(p + 0xe);
    f32 h = *(u16*)(p + 0x10);
    f32 dx = 0.5f * (*(s16*)(p + 0x16) - *(s16*)(p + 0x12)) / *(f32*)(p + 0x24);
    f32 y = *(f32*)(p + 0x20);
    f32 dy = 0.5f * (*(s16*)(p + 0x18) - *(s16*)(p + 0x14)) / *(f32*)(p + 0x28);
    s16 s0 = 32768.0f * ((x - dx) / w);
    s16 t0 = 32768.0f * ((y - dy) / h);
    GXInitTexObj(tex, *(void**)(p + 4), *(u16*)(p + 0xe), *(u16*)(p + 0x10), p[0xc], 0, 0, 0);
    fn_801DD24C(tex, 1, 1, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    GXLoadTexObj(tex, 0);
    GXClearVtxDesc();
    fn_801D9F18(9, 1);
    fn_801D9F18(11, 1);
    fn_801D9F18(13, 1);
    GXSetNumChans(1);
    GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);
    ((u8*)&lbl_802FC728)[3] = p[0xd];
    color = lbl_802FC728;
    GXSetChanMatColor(4, &color);
    GXSetNumTexGens(1);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0, 0, 4);
    GXSetTevOp(0, 0);
    GXSetBlendMode(0, 0, 0, 15);
    GXLoadPosMtxImm(lbl_80203B38, 0);
    GXSetCurrentMtx(0);
    GXBegin(0x80, 0, 4);
    NaviPosition3s16(*(s16*)(p + 0x12), *(s16*)(p + 0x14), 0);
    *(volatile u32*)0xCC008000 = -1;
    *(volatile s16*)0xCC008000 = s0;
    *(volatile s16*)0xCC008000 = t0;
    NaviPosition3s16(*(s16*)(p + 0x16), *(s16*)(p + 0x14), 0);
    *(volatile u32*)0xCC008000 = -1;
    s16 s1 = 32768.0f * ((x + dx) / w);
    s16 t1 = 32768.0f * ((y + dy) / h);
    *(volatile s16*)0xCC008000 = s1;
    *(volatile s16*)0xCC008000 = t0;
    NaviPosition3s16(*(s16*)(p + 0x16), *(s16*)(p + 0x18), 0);
    *(volatile u32*)0xCC008000 = -1;
    *(volatile s16*)0xCC008000 = s1;
    *(volatile s16*)0xCC008000 = t1;
    NaviPosition3s16(*(s16*)(p + 0x12), *(s16*)(p + 0x18), 0);
    *(volatile u32*)0xCC008000 = -1;
    *(volatile s16*)0xCC008000 = s0;
    *(volatile s16*)0xCC008000 = t1;
}

extern "C" void* fn_8005E7D8(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8027EC78;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void fn_8005E820(void* self) {
    ((void (*)(void*, u8))(*(void***)((u8*)self + 8))[0x24 / 4])((u8*)self + 8, *((u8*)self + 0x174));
    s16 x = *(s16*)((u8*)self + 0x170);
    s16 y = *(s16*)((u8*)self + 0x172);
    ((void (*)(void*, s32, s32, s32, f32, f32))(*(void***)((u8*)self + 8))[0xe4 / 4])((u8*)self + 8, 0, 0, 0, x, y);
}

extern "C" void fn_8005E8B8(void* self, s32 a, s32 b, s32 c) {
    ((VObj_8005E8B8*)self)->v56(0, a, b, c);
}

extern "C" void fn_8005E8F8(void* self, u8 idx, f32 p1, f32 p2, s32 a, s32 b, s32 c) {
    if (idx < *((u8*)self + 0x110)) {
        void* slot = *(void**)((u8*)self + (idx << 2) + 0x100);
        if (slot != nullptr) {
            u8* q = *(u8**)((u8*)slot + 0x20);
            s32 y = *(u16*)(q + 4);
            s32 x = *(u16*)(q + 2);
            ((void (*)(void*, s32, s32, s32, f32, f32, f32, f32))(*(void***)self)[0xec / 4])(self, a, b, c, p1, p2, (f32)x, (f32)y);
        }
    }
}

extern "C" void fn_8005E990(void* self, s16 a, s16 b) {
    *(s16*)((u8*)self + 0x170) = a;
    *(s16*)((u8*)self + 0x172) = b;
}

extern "C" void* fn_8005F864(void* ptr, s16 param_2) {
    if (ptr != nullptr && param_2 > 0) {
        fn_8015AB1C(ptr);
    }
    return ptr;
}

extern "C" void fn_8005F8A0(void) {
}

extern "C" void fn_801DF0BC(void* p, s32 n);
extern "C" void fn_80158E18(void* p);
extern "C" void fn_80159138(s32 a, void* p);
extern "C" void fn_801DF628(s32 v);
extern "C" void fn_8005F258(void* a, void* b);
extern "C" void fn_80159528(s32, s32, s32, s32, s32, s32, s32);
extern "C" s32 fn_8005F8A4(u8* p, void* arg) {
    u8* base = lbl_8027D7C0;
    u8* q;
    s32 i;
    if (*(s16*)(p + 6) == 0) {
        return 0;
    }
    fn_801DF0BC(base + 0xe00, 0x60);
    fn_80158E18(base + 0xe64);
    fn_80159138(0, base + 0xe74);
    fn_801DF628(0);
    q = *(u8**)(p + 8);
    for (i = 0; i < *(s16*)(p + 6); i++) {
        fn_8005F258(q, arg);
        q += 8;
    }
    fn_80159528(0, 0, 0, 0, 1, 0, 1);
    return 1;
}

extern "C" void fn_8005F97C(u8* self) {
    u8* base = lbl_8027D7C0;
    f32 mtx[3][4];
    u32 matColor;
    u32 fogColor;
    GXSetNumChans(1);
    GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);
    matColor = *(u32*)(self + 0x11);
    GXSetChanMatColor(4, &matColor);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0xff, 0xff, 4);
    GXSetTevColorIn(0, 0xf, 0xf, 0xf, 0xa);
    GXSetTevColorOp(0, 0, 0, 0, 1, 0);
    GXSetTevAlphaIn(0, 7, 7, 7, 5);
    GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
    GXSetZCompLoc(1);
    GXSetZMode(1, 3, 0);
    GXSetBlendMode(1, 4, 5, 0);
    GXSetAlphaCompare(4, 0, 1, 4, 0);
    fogColor = lbl_802FBA70;
    GXSetFog(0, lbl_803002D0, lbl_803002D0, lbl_803002D0, lbl_803002D0, &fogColor);
    GXSetCullMode(1);
    GXClearVtxDesc();
    fn_801D9F18(9, 2);
    fn_801DA39C(0, 9, 1, 4, 0);
    fn_801C5DA8(g_j3dSys, *(void**)(self + 0x18), mtx);
    GXLoadPosMtxImm(mtx, 0);
    GXSetCurrentMtx(0);
    if (self[0x10] == 0) {
        GXSetArray(9, base + 0xcc, 0xc);
        GXCallDisplayList(base + 0x2e0, 0xa0);
    } else if (self[0x10] == 1) {
        GXSetArray(9, base + 0xcc, 0xc);
        GXCallDisplayList(base + 0x2e0, 0xa0);
    } else if (self[0x10] == 2) {
        GXSetArray(9, base + 0x388, 0xc);
        GXCallDisplayList(base + 0x580, 0xe0);
    } else if (self[0x10] == 3) {
        GXSetArray(9, base + 0x678, 0xc);
        GXCallDisplayList(base + 0x6e0, 0x40);
    }
}

extern "C" void GXSetAlphaCompare(s32, s32, s32, s32, s32);
extern "C" void GXSetChanCtrl(s32, s32, s32, s32, s32, s32, s32);
extern "C" void GXSetTevColor(s32, void*);
extern "C" void GXClearVtxDesc(void);
extern "C" void GXSetArray(s32, void*, s32);
extern "C" void GXLoadPosMtxImm(void*, s32);
extern "C" void GXSetCurrentMtx(s32);
extern "C" void GXCallDisplayList(void*, s32);
extern "C" void GXSetColorUpdate(s32);
extern "C" void GXSetAlphaUpdate(s32);
extern "C" void fn_8005FBDC(u8* self) {
    struct DisplayData {
        u8 pad[0x1080];
        u8 first[0x60];
        u8 second[0x3c];
        u8 vertices[0xc4];
        u8 common[0x40];
    };
    DisplayData& data = *(DisplayData*)lbl_8027D7C0;
    u32 buf[2];
    GXSetChanCtrl(2, 0, 0, 0, 0, 0, 2);
    GXSetAlphaCompare(7, 0, 1, 7, 0);
    buf[0] = lbl_802FBA78;
    GXSetTevColor(1, buf);
    fn_801DA39C(0, 9, 1, 4, 0);
    GXClearVtxDesc();
    fn_801D9F18(9, 2);
    GXSetArray(9, data.vertices, 0xc);
    GXLoadPosMtxImm(self + 0x10, 0);
    GXSetCurrentMtx(0);
    GXCallDisplayList(data.first, 0x40);
    GXCallDisplayList(data.common, 0x40);
    GXCallDisplayList(data.second, 0x20);
    GXCallDisplayList(data.common, 0x40);
    GXSetColorUpdate(1);
    GXSetAlphaUpdate(0);
}

extern "C" void fn_8005FCEC(void* self) {
    u8* base = lbl_8027D7C0;
    u32 buf[2];
    fn_801DA39C(0, 9, 1, 4, 0);
    fn_801DA364();
    fn_801D9F18(9, 2);
    fn_801DAC08(9, base + 0x111c, 0xc);
    fn_801DF2A4((u8*)self + 0x10, 0);
    fn_801DF344(0);
    buf[0] = lbl_802FBA78;
    fn_801DE4F4(1, buf);
    fn_801DF0BC(base + 0x1240, 0x60);
    fn_801DF0BC(base + 0x11e0, 0x40);
    fn_801DEE10(1);
    fn_801DEE3C(0);
}

extern "C" void fn_801E0DB8(void* self, void* a, void* b, u32 size, u32 count);
extern "C" void fn_8005FEB4(u8* self);
extern "C" void fn_8005FE84(void** p);
extern "C" void fn_80011E54(void);
extern "C" u8* fn_8005FDAC(u8* p) {
    fn_801E0DB8(p + 0x2c0, (void*)fn_8005FEB4, 0, 0x110, 8);
    *(u8*)(p + 0x2b8) = 0;
    fn_801E0DB8(p + 0xb88, (void*)fn_8005FE84, (void*)fn_80011E54, 0x14, 2);
    *(u8*)(p + 0xbb0) = 0;
    *(u8**)(p + 0x70) = p + 0x6c;
    *(u8**)(p + 0xb8) = p + 0xb4;
    *(u8**)(p + 0x100) = p + 0xfc;
    *(u8**)(p + 0x208) = p + 0x204;
    *(u8**)(p + 0x290) = p + 0x28c;
    *(u32*)(p + 0x0) = 0;
    *(u32*)(p + 0x4) = 0;
    *(u32*)(p + 0x8) = 0;
    *(u32*)(p + 0xc) = 0;
    *(u32*)(p + 0x10) = 0;
    *(u32*)(p + 0x14) = 0;
    *(u32*)(p + 0x18) = 0;
    *(u32*)(p + 0x1c) = 0;
    *(u32*)(p + 0x20) = 0;
    *(u32*)(p + 0x24) = 0;
    *(u32*)(p + 0x28) = 0;
    *(u32*)(p + 0x2ac) = 0;
    *(u32*)(p + 0x2b0) = 0;
    *(u32*)(p + 0xdb4) = 0;
    return p;
}

extern "C" void fn_8005FE84(void** p) {
    p[0] = lbl_80299A8C;
    p[1] = nullptr;
    p[2] = nullptr;
    p[3] = nullptr;
    p[0] = lbl_802044AC;
    p[4] = nullptr;
}

extern "C" void fn_8005FEB4(u8* self) {
    *self = 0;
}

extern "C" void fn_801A7344(void*, s16);
extern "C" void fn_801E0D40(void*, void*, u32, u32);
extern "C" u8* fn_8006058C(u8* p, s16 freeMem) {
    if (p) {
        fn_801A7344(((void**)p)[0], 1);
        fn_801A7344(((void**)p)[1], 1);
        fn_801A7344(((void**)p)[2], 1);
        fn_801A7344(((void**)p)[3], 1);
        fn_801A7344(((void**)p)[4], 1);
        fn_801A7344(((void**)p)[5], 1);
        fn_801A7344(((void**)p)[6], 1);
        fn_801A7344(((void**)p)[7], 1);
        fn_801A7344(((void**)p)[8], 1);
        fn_801A7344(((void**)p)[9], 1);
        fn_801A7344(((void**)p)[10], 1);
        if (*(void**)(p + 0x2ac)) {
            fn_8015AB1C(*(void**)(p + 0x2ac));
        }
        if (*(void**)(p + 0x2b0)) {
            fn_8015AB1C(*(void**)(p + 0x2b0));
        }
        fn_8015AB1C(*(void**)(p + 0xdb4));
        fn_801E0D40(p + 0xb88, (void*)fn_80011E54, 0x14, 2);
        if (freeMem > 0) {
            fn_8015AB1C(p);
        }
    }
    return p;
}

extern "C" void fn_801A73A4(u32);
extern "C" void fn_80060EF0(void* param_1);
extern u8 g_j3dSys[];
extern "C" void fn_8006069C(u32* p) {
    fn_801A73A4(p[0]);
    fn_801A73A4(p[1]);
    fn_801A73A4(p[2]);
    fn_801A73A4(p[3]);
    fn_801A73A4(p[4]);
    fn_801A73A4(p[5]);
    fn_801A73A4(p[6]);
    fn_801A73A4(p[7]);
    fn_801A73A4(p[8]);
    fn_801A73A4(p[9]);
    fn_801A73A4(p[10]);
    *(u32*)(g_j3dSys + 0x48) = p[4];
    *(u32*)(g_j3dSys + 0x4c) = p[5];
    p[0x1b] = (u32)(p + 0xb);
    p[0x2d] = (u32)(p + 0x1d);
    p[0x3f] = (u32)(p + 0x2f);
    p[0x81] = (u32)(p + 0x41);
    p[0xa3] = (u32)(p + 0x83);
    *(s16*)(*(u8**)(lbl_802B7CA0 + 0x16d0) + 6) = 0;
    *(s16*)(*(u8**)(lbl_802B7CA0 + 0x16d4) + 6) = 0;
    *(s16*)(*(u8**)(lbl_802B7CA0 + 0x16d8) + 6) = 0;
    fn_80060EF0(p + 0xae);
    p[0x2e6] = 0;
    p[0x2eb] = 0;
}

extern "C" BOOL fn_80060794(void* param_1, u32* param_2, u32* param_3, u32 param_4) {
    if (*param_2 >= *param_3) {
        return 0;
    }
    *(u32*)*param_2 = param_4;
    *param_2 += 4;
    return 1;
}

extern "C" void fn_800607C4(void* self, VObj_8005E8B8** start, VObj_8005E8B8** end) {
    for (; start < end; start++) {
        (*start)->v1();
    }
}

extern "C" void fn_8006081C(void) {
}

extern "C" void* fn_800638A4(void*, int, void*, int);
extern "C" void fn_80012220(void*, void*, int, int);
extern "C" int fn_801DD3D8(void*);
extern "C" int fn_801DD3E4(void*);
extern "C" void OSPanic(const char*, int, const char*, ...);
extern "C" void fn_80060820(f32 speed) {
    struct Color { u8 r, g, b, a; };
    extern Color lbl_802FBA74, lbl_802FC72C;
    extern char lbl_802FC730[8], lbl_802FC738[4], lbl_802FC73C[4];
    extern u8 lbl_8027EA7C[];
    extern const Color lbl_803002F8;
    extern const f32 lbl_80300328, lbl_8030032C, lbl_80300330, lbl_80300334, lbl_80300338, lbl_8030033C;
    lbl_802FF140 = 1;
    speed = -speed;
    lbl_802FF148 = speed;
    lbl_802FC72C = lbl_802FBA74;
    lbl_802FF144 = speed >= lbl_803002D0 ? lbl_803002D0 : lbl_803002F4;
    void* res = fn_800638A4(lbl_802FC730, 100, lbl_802B7CA0 + 0x2200, 0x40);
    if (!res) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), lbl_8027EA6C, 0xf7b, lbl_802FC738, lbl_8027EA7C);
        OSPanic((const char*)lbl_8027EA6C, 0xf7b, lbl_802FC73C);
    }
    u8* tex = lbl_802C2D7C + 4;
    fn_80012220(res, tex, 0, 0);
    *(f32*)(lbl_802C2D7C + 0x24) = lbl_80300328;
    *(f32*)(lbl_802C2D7C + 0x28) = lbl_8030032C;
    *(f32*)(lbl_802C2D7C + 0x2c) = lbl_80300330;
    *(f32*)(lbl_802C2D7C + 0x30) = lbl_80300334;
    *(f32*)(lbl_802C2D7C + 0x34) = lbl_80300338;
    *(f32*)(lbl_802C2D7C + 0x38) = lbl_8030033C;
    Color color = lbl_803002F8;
    *(Color*)(lbl_802C2D7C + 0x3c) = color;
    lbl_802C2D7C[0x40] = 1;
    if (lbl_802C2D7C[0x40] && fn_801DD3D8(tex) == 2)
        lbl_802C2D7C[0x40] = 0;
    lbl_802C2D7C[0x41] = 1;
    if (lbl_802C2D7C[0x41] && fn_801DD3E4(tex) == 2)
        lbl_802C2D7C[0x41] = 0;
    lbl_802C2D7C[0x42] = 0;
}

extern "C" void fn_800609E8(void) {
    if (lbl_802FF140 == 0) {
        return;
    }
    f32 v = lbl_802FF144 + lbl_802FF148;
    lbl_802FF144 = v;
    if (v < lbl_803002D0) {
        lbl_802FF144 = lbl_803002D0;
    } else if (v > lbl_803002F4) {
        lbl_802FF144 = lbl_803002F4;
        lbl_802FF140 = 0;
    }
    u8* obj = lbl_802C2D7C;
    f32 a = lbl_80300338 * lbl_802FF144;
    *(f32*)(obj + 0x34) = a;
    *(f32*)(obj + 0x38) = lbl_80300340 * a;
    u8* base = lbl_802B7CA0;
    if (*(u8**)(base + 0x1628) >= *(u8**)(base + 0x162c)) {
        return;
    }
    **(u8***)(base + 0x1628) = obj;
    *(u8**)(base + 0x1628) = *(u8**)(base + 0x1628) + 4;
}

extern "C" void fn_80060A80(void* self) {
    s32 v = *(s32*)((u8*)JUTVideo_sManager + 4);
    fn_801DC264(0, v + 0x1a, 0, v + 0x32);
    fn_801DBBFC(0, 0, 0x168, 0x120);
    fn_801DBCAC(0x168, 0x120, 6, 0);
    fn_801DC5E8(*(void**)((u8*)self + 0xdb4), lbl_802BF75C[0xf]);
    fn_801DB4F8();
    v = *(s32*)((u8*)JUTVideo_sManager + 4);
    fn_801DC264(1, v + 0x1a, 1, v + 0x32);
}

extern "C" void fn_801158C0(void*, void*, void*);
extern "C" u8 fn_80115B58(void*);
extern "C" void mDoMtx_lookAt(void*, void*, void*, s16);
extern "C" void fn_801C65A8(void*, f32, f32, f32, f32, f32, f32, f32, f32);
extern "C" void fn_801C6830(void*, f32, f32, f32, f32, f32, f32);
extern "C" void fn_801C68C8(void*, void*, void*);
extern "C" void fn_801C6910(void*, void*, f32);
extern "C" f32 fn_801C6970(void*);
extern f64 lbl_803002C8;
extern f32 lbl_803002D4;
extern f32 lbl_803002F0;
extern f32 lbl_80300344;
extern f32 lbl_80300348;
extern f64 lbl_80300350;
extern f64 lbl_80300358;
extern f32 lbl_80300360;
extern f32 lbl_80300364;
extern f32 lbl_80300368;
extern f32 lbl_802FEAB0[];
#pragma fp_contract off
#pragma use_lmw_stmw off
extern "C" u8 fn_80060B20(u8* view, u8* proj, u8* tex, f32* pos, s32 target, f32 size, f32 height, f32 fade) {
    struct Vector { f32 x, y, z; };
    Vector eye, direction, delta, diff;
    s32 result;
    if (fade >= lbl_803002F4) return 0;
    f32 alpha = lbl_803002F4 - fade;
    if (alpha > lbl_803002F4) alpha = lbl_803002F4;
    result = (s32)(lbl_80300344 * alpha);
    fn_801158C0(&delta, pos, ((Vector*)target));
    eye.y = delta.y;
    eye.x = delta.x;
    eye.z = delta.z;
    eye.y += height;
    f32 scale = lbl_803002F0 * (lbl_80300348 - height);
    if (scale < lbl_803002D0) {
        eye.x = lbl_803002D0;
        eye.z = lbl_803002D0;
    } else if (scale < lbl_803002F4) {
        eye.x *= scale;
        eye.z *= scale;
    }
    f32 len = fn_801C6970(&eye);
    if (len > lbl_803002D0) {
        f64 r = __frsqrte(len);
        r = lbl_80300350 * r * (lbl_80300358 - len * (r * r));
        r = lbl_80300350 * r * (lbl_80300358 - len * (r * r));
        r = lbl_80300350 * r * (lbl_80300358 - len * (r * r));
        len = (f32)(len * r);
    } else if (len < lbl_803002C8) {
        len = lbl_802FEAB0[0];
    } else {
        f32 value = len;
        s32 bits = *(s32*)&value;
        int type;
        switch (bits & 0x7f800000) {
        case 0x7f800000:
            if (bits & 0x7fffff) type = 1;
            else type = 2;
            break;
        case 0:
            if (bits & 0x7fffff) type = 5;
            else type = 3;
            break;
        default: type = 4; break;
        }
        if (type == 1) len = lbl_802FEAB0[0];
    }
    if (lbl_803002D0 != len) len = lbl_803002D4 * size / len;
    fn_801C6910(&eye, &eye, len);
    fn_801C68C8(&eye, ((Vector*)target), &eye);
    f32 half = lbl_80300360 * size;
    fn_801158C0(&diff, ((Vector*)target), &eye);
    direction.x = diff.x;
    direction.y = diff.y;
    direction.z = diff.z;
    if (fn_80115B58(&direction)) eye.y = lbl_803002F4 + ((Vector*)target)->y;
    mDoMtx_lookAt(view, &eye, ((Vector*)target), 0);
    fn_801C6830(proj, half, -half, -half, half, lbl_803002F4, lbl_80300364);
    fn_801C65A8(tex, -half, half, -half, half, lbl_803002F4, lbl_80300368, lbl_803002D0, lbl_803002D0);
    fn_801C5DA8(tex, view, tex);
    return result;
}
#pragma use_lmw_stmw reset
#pragma fp_contract reset
extern "C" u32 fn_801DCD94(u32, u32, u32, u32, u32);
extern "C" void* fn_8015AA60(u32, u32);
extern "C" void fn_801DCFB8(void*, void*, u32, u32, u32, u32, u32, u32);
extern "C" void fn_801DD24C(void*, u32, u32, f32, f32, f32, u32, u32, u32);
extern "C" void fn_80060E18(u8* p) {
    u8* q;
    u8* r;
    u32 size;
    s32 i;
    size = fn_801DCD94(0x1c0, 0x1c0, 5, 0, 0);
    q = p;
    r = p;
    for (i = 0; i < 2; i++) {
        *(void**)(q + 0x8c8) = fn_8015AA60(size, 0x20);
        fn_801DCFB8(r + 0x888, *(void**)(q + 0x8c8), 0x1c0, 0x1c0, 5, 0, 0, 0);
        fn_801DD24C(r + 0x888, 1, 1, 0.0f, 0.0f, 0.0f, 0, 0, 0);
        q += 4;
        r += 0x20;
    }
}

extern "C" void* memset(void* s, int c, unsigned long n);
extern "C" void fn_80060EF0(void* param_1) {
    u8* p = (u8*)param_1 + 8;
    s32 i;
    s32 j;
    u32* w;
    for (i = 0; i < 8; i++) {
        if (p[0] == 1) {
            p[0] = 2;
        } else {
            p[0] = 0;
            ((s8*)p)[1] = -1;
        }
        p[3] = 0;
        w = (u32*)p;
        for (j = 42; j < 68; j++) {
            w[j] = 0;
        }
        p += 0x110;
    }
}

#pragma push
#pragma use_lmw_stmw off
extern "C" void GXSetViewport(f32, f32, f32, f32, f32, f32);
extern "C" void GXSetScissor(s32, s32, s32, s32);
extern "C" void GXSetClipMode(s32);
extern "C" void GXSetTexCopySrc(s32, s32, s32, s32);
extern "C" void GXSetTexCopyDst(s32, s32, s32, s32);
extern "C" void GXCopyTex(void*, s32);
extern "C" void GXSetDither(s32);
extern "C" void fn_801DF12C(void*, s32);
extern "C" void fn_801969C8(void*);
extern "C" void fn_80194830(void*);
#pragma push
#pragma opt_propagation off
#pragma use_lmw_stmw off
extern "C" void fn_80060FC8(u8* p, void* matrix) {
    extern char lbl_802FC738[4], lbl_802FC73C[4];
    extern s32 lbl_802FF6E0;
    extern f32 lbl_80300370;
    u8* base = lbl_8027D7C0;
    GXSetViewport(lbl_803002D0, lbl_803002D0, lbl_80300370, lbl_80300370, lbl_803002D0, lbl_803002F4);
    GXSetScissor(0, 0, 0x1C0, 0x1C0);
    GXCallDisplayList(base + 0x1300, 0x60);
    GXSetZMode(0, 3, 0);
    GXSetZCompLoc(1);
    GXSetBlendMode(2, 1, 1, 7);
    GXSetClipMode(1);
    GXSetTexCopySrc(0, 0, 0x1C0, 0x1C0);
    GXSetTexCopyDst(0x1C0, 0x1C0, 5, 0);
    *(s32*)(g_j3dSys + 0x50) = 3;
    lbl_802FF6E0 = 0;
    u16 k;
    u8 j;
    u8** model;
    u8* data;
    u8* slot = p + 8;
    int channel = 0, tex = 0;
    for (int i = 0; i < 8; i++, slot += 0x110) {
        if (slot[0] != 1) continue;
        int offset = channel * 4;
        u32* colors = (u32*)(base + 0x137c);
        u32 color = *(u32*)((u8*)colors + offset);
        GXSetTevColor(1, &color);
        if (channel == 3) {
            GXSetColorUpdate(0);
            GXSetAlphaUpdate(1);
        }
        if (slot[3]) {
            fn_801DF12C(slot + 0x38, 1);
            if (!slot[3]) {
                JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), base + 0x12ac, 0x100a, lbl_802FC738, base + 0x12cc);
                OSPanic((char*)(base + 0x12ac), 0x100a, lbl_802FC73C);
            }
            model = (u8**)(slot + 0xa8);
            for (j = 0; j < slot[3]; ++model, ++j) {
                data = *(u8**)(*model + 4);
                fn_801969C8((*(u8***)(data + 0x80))[0]);
                for (k = 0; k < *(u16*)(data + 0x7c); ++k) {
                    if (!(*(u32*)((*(u8***)(data + 0x80))[k] + 0xc) & 1)) {
                        u8* packet = *(u8**)(*model + 0xc4) + k * 0x3c;
                        *(void**)(packet + 0x30) = slot + 8;
                        fn_80194830(packet);
                        *(void**)(packet + 0x30) = matrix;
                    }
                }
            }
        }
        channel = (channel + 1) % 4;
        if (!channel) {
            if (tex >= 2) {
                JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), base + 0x12ac, 0x11db, lbl_802FC738, base + 0x138c);
                OSPanic((char*)(base + 0x12ac), 0x11db, lbl_802FC73C);
            }
            GXSetColorUpdate(1);
            int texOffset = tex++ * 4 + 0x8c8;
            GXCopyTex(*(void**)(p + texOffset), 1);
            fn_801DB4F8();
            GXSetAlphaUpdate(0);
        }
    }
    if (channel) {
        if (tex >= 2) {
            JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), base + 0x12ac, 0x1208, lbl_802FC738, base + 0x138c);
            OSPanic((char*)(base + 0x12ac), 0x1208, lbl_802FC73C);
        }
        GXCopyTex(((void**)(p + 0x8c8))[tex], 1);
        fn_801DB4F8();
        GXSetAlphaUpdate(0);
    }
    GXSetClipMode(0);
    GXSetDither(1);
}
#pragma pop

extern const f32 lbl_8030036C;
extern "C" f32* NaviLight_getPosition(f32* out);
extern "C" u8 fn_80060B20(u8* a, u8* b, u8* c, f32* d, s32 e, f32 f, f32 g, f32 h);
extern "C" BOOL fn_800612EC(u8* self, f32 a, f32 b, s8 kind, s32 c, u8* d) {
    f32 tmp[3];
    f32 v[3];
    f32 scale;

    NaviLight_getPosition(tmp);
    v[0] = tmp[0];
    v[1] = tmp[1];
    v[2] = tmp[2];
    if (d != NULL) {
        v[0] = *(f32*)(d + 0x74);
        v[1] = *(f32*)(d + 0x78);
        v[2] = *(f32*)(d + 0x7c);
    }
    if (kind == 0) {
        scale = lbl_803002D0;
    } else {
        scale = lbl_8030036C * b;
    }
    self[0xa] = fn_80060B20(self + 0x10, self + 0x40, self + 0x80, v, c, a, b, scale);
    self[8] = 1;
    self[9] = kind;
    return 1;
}

extern "C" s32 fn_800613EC(void* self, s32 val) {
    u8* base = (u8*)self + 8;
    if (val == 0) {
        return 0;
    }
    if (base[3] >= 0x1a) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), lbl_8027EA6C, 0x111b, "%s", "mModelNum < MODE");
        fn_80007AB8(lbl_8027EA6C, 0x111b, "Halt");
    }
    u32 idx = base[3];
    base[3] = idx + 1;
    u8* p = base + ((idx & 0xff) << 2);
    *(s32*)(p + 0xa8) = val;
    return 1;
}

extern void* lbl_8027EB8C[];
extern void* lbl_80299A8C[];
extern "C" void* fn_80061490(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8027EB8C;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_80299A8C;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern void* lbl_8027EBC4[];
extern "C" void* fn_800614EC(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8027EBC4;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_80299A8C;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern void* lbl_8027EBFC[];
extern "C" void* fn_80061548(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8027EBFC;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_80299A8C;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern void* lbl_8027EC40[];
extern "C" void* fn_800615A4(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8027EC40;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8027EC78;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void* fn_80061600(void* param_1, s16 param_2) {
    s16 n = param_2;
    void** p = (void**)param_1;
    if (p != 0) {
        p[0] = lbl_8027EC68;
        fn_8017E1A4((u8*)p + 8, -1);
        if (p != 0) {
            p[0] = lbl_8027EC78;
        }
        if (n > 0) {
            fn_8015AB1C(p);
        }
    }
    return p;
}

extern void* lbl_8027ECA4[];
extern "C" void* fn_80061678(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8027ECA4;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8027EC78;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern void* lbl_8027ECCC[];
extern "C" void* fn_800616D4(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8027ECCC;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8027EC78;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern void* lbl_8027ECF4[];
extern "C" void* fn_80061730(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8027ECF4;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8027EC78;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern void* lbl_8027ED20[];
extern "C" void* fn_8006178C(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8027ED20;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8027EC78;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern void* lbl_8027ED48[];
extern "C" void* fn_800617E8(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8027ED48;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8027EC78;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern void* lbl_8027ED74[];
extern "C" void* fn_80061844(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8027ED74;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8027EC78;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern void* lbl_8027EDA0[];
extern "C" void* fn_800618A0(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8027EDA0;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8027EC78;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}
