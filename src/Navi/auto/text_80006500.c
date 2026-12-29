// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x80006500-0x8000b470 (36 functions). split_file divides it into the game's real files.
#include "types.h"
#include "Navi/m_Do/m_Do_graphic.h"
#include "Navi/f_ap_game.h"
#include "Navi/JSystem/JUTException.h" // NaviGXRenderModeObj
#include "Navi/JSystem/jut_proc_bar.h"
#include "dolphin/gx/GXCull.h"
#include "dolphin/gx/GXPixel.h"
#include "dolphin/gx/GXTev.h"
#include "dolphin/gx/GXTransform.h"
#include "stdarg.h"

// Bits of fapGm_HIO_c::unk_0x07.
#define NAVI_HIO_DEBUG_PRINT 1      // show JUTDbPrint's text
#define NAVI_HIO_DEBUG_PRINT_ONLY 2 // show it even outside development mode, without the meters

// JUTDbPrint, as far as it is known.
struct NaviJUTDbPrint {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ bool visible;
};

// JUTConsole, as far as it is known.
struct NaviJUTConsole {
    /* 0x00 */ u8 unk_0x00[0x68];
    /* 0x68 */ bool visible;
};

// JFWDisplay's virtual functions.
struct NaviJFWDisplayVirtual {
    virtual void destroy();
    virtual void beginRender();
    virtual void endRender();
};

extern NaviProcBar* lbl_802FF348;    // JUTProcBar::sManager
extern NaviJUTDbPrint* lbl_802FF2B0; // JUTDbPrint::sDebugPrint
extern NaviJUTConsole* lbl_802FF270; // the crash screen's console
extern NaviGXRenderModeObj* lbl_802FB7C8;
extern GXColor lbl_802FBA70; // the fog's color
extern NaviJFWDisplayVirtual* JFWDisplay_sManager;
extern "C" void JUTVideo_setRenderMode(void* video, NaviGXRenderModeObj* renderMode);

extern void* lbl_80298574[];
extern void* lbl_80298520[];
extern u8 lbl_802B7CA0[];
extern u8 lbl_8029F8B0[];
extern char lbl_802037D8[];
extern char lbl_8020383C[];
extern char lbl_802FB790[4];
extern char lbl_802FB794[4];
extern s16 lbl_802FEB42;
extern u8 lbl_802FEB08;
extern u8 lbl_802FEB20;
extern u8 g_mDoCPd_cpadInfo[];
extern void* lbl_802FEB5C;
extern void* lbl_802FEB4C;
extern void* lbl_802FEB50;
extern u32 lbl_802FEB54;
extern u8 lbl_802FB7B0, lbl_802FB7B1, lbl_802FB7B2;
extern u32 lbl_802FB79C[2];
extern u8 lbl_802FEB38;
extern u32 JKRHeap_sCurrentHeap;
extern char lbl_802037C0[];
extern "C" {
void fn_8015AB1C(void*);
u32 fn_8000F74C(u32, u32, u32);
void fn_800082C8(void);
void fn_8005FEC0(void*);
void fn_8000F9E8(u32);
void fn_8000FAB4(void);
void fn_801BB7E0(void*);
BOOL OSDisableInterrupts(void);
BOOL OSRestoreInterrupts(BOOL);
void (*fn_801DB640(void*))(void);
void* JUTAssertion_getSDevice(void);
void JUTAssertion_showAssert_f(void*, const char*, int, const char*, ...);
void fn_80007AB8(const char*, int, const char*, ...);
u32 fn_800095BC(void*, void*, u8, u8, u8);
void DCFlushRange(void*, u32);
void fn_801C0A6C(u32);
void fn_801C13D0(void*);
void fn_8006069C(void*);
u32 fn_8015C788(u32, u32, u32);
}

extern "C" void fn_8004F8C8();
extern "C" void fn_8004FA30();
extern "C" void* OSGetCurrentThread();
extern "C" void* OSGetArenaHi();
extern "C" void* OSGetArenaLo();
extern "C" u64 OSGetTime();
extern "C" void fn_80006EFC();
extern "C" int strcmp(const char*, const char*);
extern "C" void OSReport_Error(const char* fmt, ...);
extern "C" u8* DVDGetCurrentDiskID();
extern "C" u32 OSGetConsoleType();
extern "C" s32 fn_801C1594(void*);
extern "C" void* fn_80006A70(void*);
extern "C" BOOL fn_801C0884(void*, void* (*)(void*), void*, void*, u32, s32, u16);
extern "C" void fn_801C0EEC(void*);
extern "C" void fn_801C14D4(void*, s32);
extern "C" void fn_801C1174(void*);
extern void* lbl_802FEAFC;
extern void* lbl_802FEB00;
extern u32 lbl_802FEAE8;
extern u32 lbl_802FEAEC;
extern char lbl_802033F4[];
extern char lbl_802FB708[8];
extern char lbl_80203400[];
extern s8 mDoMain_developmentMode;
extern u8 lbl_8029F0E0[];
extern "C" void main() {
    u8 stack[0xF000] ATTRIBUTE_ALIGN(32);
    fn_8004F8C8();
    fn_8004FA30();
    void* thread = OSGetCurrentThread();
    lbl_802FEAFC = OSGetArenaHi();
    lbl_802FEB00 = OSGetArenaLo();
    u64 time = OSGetTime();
    lbl_802FEAEC = time;
    lbl_802FEAE8 = time >> 32;
    fn_80006EFC();
    if (strcmp(lbl_802033F4, lbl_802033F4) || strcmp(lbl_802FB708, lbl_802FB708)) {
        OSReport_Error(lbl_80203400);
        for (;;) {}
    }
    if (mDoMain_developmentMode < 0) {
        u8 version = DVDGetCurrentDiskID()[7];
        if (version > 0x90) {
            mDoMain_developmentMode = 1;
        } else if (version > 0x80) {
            mDoMain_developmentMode = (OSGetConsoleType() >> 28) & 1;
        } else {
            mDoMain_developmentMode = 0;
        }
    }
    fn_801C0884(lbl_8029F0E0, fn_80006A70, 0, stack + sizeof(stack), sizeof(stack), fn_801C1594(thread), 0);
    fn_801C0EEC(lbl_8029F0E0);
    fn_801C14D4(thread, 31);
    fn_801C1174(thread);
}

extern "C" void fn_80006EE4(void) {
    lbl_802FEB08 = 1;
}

extern "C" void fn_80006EF0(void) {
    lbl_802FEB08 = 0;
}

extern "C" void fn_80006EFC(void) {
    if (lbl_802FEB20 != 0) {
        return;
    }
    lbl_802FEB20 = 1;
}

extern char lbl_80203708[];
extern "C" int fn_801E43D4(const char* fmt, va_list args);
extern "C" void OSReport(const char* msg, ...);
extern "C" u32 OSGetStackPointer();
extern "C" void PPCHalt(void);
extern "C" void OSPanic(const char* file, int line, const char* msg, ...) {
    va_list args;
    struct Strings { char pad[0x58]; char where[0x18]; char header[0x28]; char frame[0x20]; };
    Strings* str = (Strings*)lbl_80203708;
    u32 i;
    u32* stack;

    OSDisableInterrupts();
    va_start(args, msg);
    fn_801E43D4(msg, args);
    va_end(args);
    OSReport(str->where, file, line);
    OSReport(str->header);
    for (i = 0, stack = (u32*)OSGetStackPointer(); stack != NULL && stack != (u32*)0xFFFFFFFF && i++ < 0x10; stack = (u32*)*stack) {
        OSReport(str->frame, stack, stack[0], stack[1]);
    }
    *(u32*)0x01234567 = 0x01234567;
    PPCHalt();
}

extern "C" void fn_8011B20C();
extern "C" u8* fn_8011C244(void*);
extern "C" void fn_80007BF0(u8*, void*);
extern "C" void* fn_801162F4(void*, int, u32);
extern int g_mDoRst_reset;
extern int lbl_802FEBC8;
extern void* lbl_802FB900;
extern u8 lbl_802BB0FC[];
extern f32 g_fapGmHIO[];
#pragma use_lmw_stmw off
extern "C" int fn_80007FB0() {
    extern void* lbl_8029F3F8[4];
    fn_8011B20C();
    if (!g_mDoRst_reset && lbl_802FEBC8) {
        u8* state = fn_8011C244(lbl_802FB900);
        bool active = *(s16*)(state + 0x7c) != -1 && state[0x98];
        if (!active) lbl_802FEBC8 = 0;
    }
    void** inputs = lbl_8029F3F8;
    u8* pad = g_mDoCPd_cpadInfo;
    for (int i = 0; i < 4; i++, inputs++) {
        if (*inputs) {
            u8* dst = pad;
            pad += 0x50;
            fn_80007BF0(dst, *inputs);
        } else if (!((1 << (u8)i) & lbl_802BB0FC[0xec])) {
            u8* dst = pad;
            pad += 0x50;
            fn_801162F4(dst, 0, 0x50);
        }
    }
    u8* p = g_mDoCPd_cpadInfo;
    f32 high = g_fapGmHIO[9];
    f32 low = g_fapGmHIO[10];
    for (int i = 0; i < 4; i++, p += 0x50) {
        f32 left = *(f32*)(p + 0x28);
        p[0x4a] = 0;
        p[0x4c] = 0;
        if (left > high) {
            if (p[0x49] != 1) p[0x4a] = 1;
            p[0x49] = 1;
        } else if (left < low) {
            p[0x49] = 0;
        }
        f32 right = *(f32*)(p + 0x2c);
        if (right > high) {
            if (p[0x4b] != 1) p[0x4c] = 1;
            p[0x4b] = 1;
        } else if (right < low) {
            p[0x4b] = 0;
        }
    }
    return 1;
}
#pragma use_lmw_stmw reset

extern void* lbl_8029F3F8[4];
extern u32 lbl_802FF2C4;
extern void* lbl_802FF2D4;
extern void* lbl_802FF2D8;
extern u8 lbl_802FF2E9;
extern "C" void* __nw__FUl(u32);
extern "C" void* fn_8011B004(void*, s32);
extern "C" void PADSetAnalogMode(u32);
extern "C" void fn_80012A60(void);
extern "C" void* fn_801244E4(void*);
extern "C" void fn_8000829C(u8, u8);
extern "C" s32 fn_80008158(void) {
    void* p0 = __nw__FUl(0xb0);
    if (p0 != 0) {
        p0 = fn_8011B004(p0, 0);
    }
    lbl_8029F3F8[0] = p0;

    void* p1 = __nw__FUl(0xb0);
    if (p1 != 0) {
        p1 = fn_8011B004(p1, 1);
    }
    lbl_8029F3F8[1] = p1;

    void* p2 = __nw__FUl(0xb0);
    if (p2 != 0) {
        p2 = fn_8011B004(p2, 2);
    }
    lbl_8029F3F8[2] = p2;

    void* p3 = __nw__FUl(0xb0);
    if (p3 != 0) {
        p3 = fn_8011B004(p3, 3);
    }
    lbl_8029F3F8[3] = p3;

    lbl_802FF2C4 = 3;
    PADSetAnalogMode(3);

    lbl_802FF2E9 = 0;
    lbl_802FF2D4 = (void*)fn_80012A60;
    lbl_802FF2D8 = 0;
    fn_801244E4(0);

    for (s32 i = 0; i < 4; i++) {
        u8* pad = g_mDoCPd_cpadInfo + i * 0x50;
        pad[0x4a] = 0;
        pad[0x49] = 0;
        pad[0x4c] = 0;
        pad[0x4b] = 0;
    }

    fn_8000829C(20, 4);
    return 1;
}

extern "C" void fn_8000829C(u8 param_1, u8 param_2) {
    g_mDoCPd_cpadInfo[0x46] = param_1;
    g_mDoCPd_cpadInfo[0x47] = param_2;
    g_mDoCPd_cpadInfo[0x96] = param_1;
    g_mDoCPd_cpadInfo[0x97] = param_2;
    g_mDoCPd_cpadInfo[0xe6] = param_1;
    g_mDoCPd_cpadInfo[0xe7] = param_2;
    g_mDoCPd_cpadInfo[0x136] = param_1;
    g_mDoCPd_cpadInfo[0x137] = param_2;
}

extern "C" void fn_80008504(void) {
    char* str = lbl_802037C0;
    void* val = (void*)JKRHeap_sCurrentHeap;
    u32 r = fn_8015C788(0x10000, (u32)val, 0);
    lbl_802FB79C[0] = r;
    if (r == 0) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), str + 0x18, 0x203, lbl_802FB790, str + 0x3C);
        fn_80007AB8(str + 0x18, 0x203, lbl_802FB794);
    }
    r = fn_8015C788(0x10000, (u32)val, 0);
    lbl_802FB79C[1] = r;
    if (r == 0) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), str + 0x18, 0x205, lbl_802FB790, str + 0x4C);
        fn_80007AB8(str + 0x18, 0x205, lbl_802FB794);
    }
    lbl_802FEB38 = 0;
}

extern "C" void fn_800085E0(void) {}

extern "C" void fn_800085E4(void) {}

extern "C" int fn_800085E8(void) {
    fn_8006069C(lbl_802B7CA0 + 0x1424);
    return 1;
}

extern "C" int fn_80008618(void) {
    if (((fapGm_HIO_c*)g_fapGmHIO)->unk_0x07 & NAVI_HIO_DEBUG_PRINT_ONLY) {
        lbl_802FF348->mVisible = false;
        lbl_802FF348->mHeapBarVisible = false;
        lbl_802FF2B0->visible = true;
    } else {
        BOOL consoleVisible = lbl_802FF270->visible;
        bool showMeter = ((fapGm_HIO_c*)g_fapGmHIO)->unk_0x06 != 0 && !consoleVisible;
        BOOL meter = showMeter;
        BOOL print = ((fapGm_HIO_c*)g_fapGmHIO)->unk_0x07 & NAVI_HIO_DEBUG_PRINT;
        if (mDoMain_developmentMode == 0) {
            meter = FALSE;
            print = FALSE;
        }
        lbl_802FF348->mVisible = meter != 0;
        lbl_802FF348->mHeapBarVisible = meter != 0;
        lbl_802FF2B0->visible = print != 0;
    }
    GXSetZCompLoc(GX_TRUE);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetAlphaCompare(GX_GREATER, 0, GX_AOP_OR, GX_GREATER, 0);
    GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, lbl_802FBA70);
    GXSetFogRangeAdj(GX_FALSE, 0, NULL);
    GXSetCoPlanar(GX_FALSE);
    GXSetZTexture(GX_ZT_DISABLE, GX_TF_Z8, 0);
    GXSetDither(GX_FALSE);
    GXSetClipMode(GX_CLIP_ENABLE);
    GXSetCullMode(GX_CULL_NONE);
    lbl_802FB7C8->fbWidth = ((fapGm_HIO_c*)g_fapGmHIO)->width;
    lbl_802FB7C8->efbHeight = ((fapGm_HIO_c*)g_fapGmHIO)->height;
    JUTVideo_setRenderMode(JUTVideo_sManager, lbl_802FB7C8);
    JFWDisplay_sManager->endRender();
    return 1;
}

extern u8 lbl_802FEB60;
extern "C" void fn_80008F6C(void) {
    fn_801C13D0(&lbl_802FEB60);
}

extern "C" u32 fn_8000A1AC(void) {
    u32 value = fn_800095BC(lbl_802FEB4C, lbl_802FEB50, lbl_802FB7B1, lbl_802FB7B2, lbl_802FB7B0);
    DCFlushRange(lbl_802FEB50, lbl_802FEB54);
    fn_801C0A6C(value);
    return value;
}

extern "C" void fn_8000A208(void) {
    fn_801BB7E0(lbl_8029F8B0);
    BOOL enabled = OSDisableInterrupts();
    if (lbl_802FEB42 == 2) {
        if (fn_801DB640(lbl_802FEB5C) != fn_8000A208) {
            JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), lbl_802037D8, 0x9D3, lbl_802FB790, lbl_8020383C);
            fn_80007AB8(lbl_802037D8, 0x9D3, lbl_802FB794);
        }
        lbl_802FEB5C = nullptr;
        lbl_802FEB42++;
    }
    OSRestoreInterrupts(enabled);
}

extern char lbl_80203860[];
extern "C" void OSReport_Error(const char*, ...);
extern char lbl_802037C0[];
extern "C" void fn_8000A2BC(void) {
    char* str = lbl_802037C0;
    OSReport_Error(str + 0xA0);
    fn_801BB7E0(lbl_8029F8B0);
    BOOL enabled = OSDisableInterrupts();
    if (lbl_802FEB42 == 2) {
        if (fn_801DB640(lbl_802FEB5C) != fn_8000A208) {
            JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), str + 0x18, 0x9D3, lbl_802FB790, str + 0x7C);
            fn_80007AB8(str + 0x18, 0x9D3, lbl_802FB794);
        }
        lbl_802FEB5C = nullptr;
        lbl_802FEB42++;
    }
    OSRestoreInterrupts(enabled);
}

extern "C" void* fn_8000B3B8(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80298574;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_80298520;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" int fn_8000B414(void) {
    u32 value = fn_8000F74C(0, 0, 0);
    fn_800082C8();
    fn_8005FEC0(lbl_802B7CA0 + 0x1424);
    fn_8000F9E8(value);
    fn_8000FAB4();
    return 1;
}

