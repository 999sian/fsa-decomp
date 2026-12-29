// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x80006500-0x8000b470 (36 functions). split_file divides it into the game's real files.
#include "types.h"
#include "Navi/m_Do/m_Do_graphic.h"
#include "Navi/f_ap_game.h"
#include "Navi/f_op_view.h"
#include "Navi/JSystem/JUTException.h" // NaviGXRenderModeObj
#include "Navi/JSystem/jut_proc_bar.h"
#include "dolphin/gx/GXCull.h"
#include "dolphin/gx/GXPixel.h"
#include "dolphin/gx/GXTev.h"
#include "dolphin/gx/GXTransform.h"
#include "stdarg.h"
#include "dolphin/mtx.h"
#include "dolphin/gx.h"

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
extern "C" void fn_80006EF0(void);
extern "C" void NaviCom_updateActivePlayers(void*);
extern "C" void OSDisableScheduler();
extern "C" void OSEnableScheduler();
extern "C" void OSInit();
extern "C" void OSSetArenaLo(s32);
extern "C" void fn_80006500();
extern "C" int fn_80007FB0();
extern "C" s32 fn_80008158();
extern "C" int fn_8000B414();
extern "C" void fn_8000BF1C();
extern "C" void fn_8000C478();
extern "C" s32 fn_8000F484();
extern "C" s32 fn_8000F5E4();
extern "C" void fn_80017490();
extern "C" void fn_800174C4(s32);
extern "C" void fn_800204F0(void *);
extern "C" void fn_800204F4();
extern "C" void fn_80020F9C(void *);
extern "C" void fn_800229C0();
extern "C" void fn_80022CF0(s32, s32);
extern "C" void fn_80022D54();
extern "C" void fn_80025268(void*);
extern "C" void fn_800252B4(void*);
extern "C" void fn_80025878(void*);
extern "C" void fn_800268A4();
extern "C" void fn_8004CF74();
extern "C" s32 fn_80159DB4(void *);
extern "C" s32 fn_8015BAE8(void *);
extern "C" void fn_801BBE40();
extern "C" s32 fn_801BBE50(s32, s32, s32);
extern "C" void fn_801BBEC0(s32, s32);
extern "C" void fn_801C1638();
extern "C" s32 mDoExt_getArchiveHeap();
extern "C" s32 mDoExt_getZeldaHeap();
extern "C" void mDoMemCd_update(void*);
extern "C" s32 JKRHeap_sSystemHeap;
extern "C" u8 g_mDoMemCd_control[];
extern "C" u8 lbl_802033E0[];
extern "C" void* lbl_8029F3F8[4];
extern "C" u8 lbl_802BB924[];
extern "C" u8 lbl_802FB70F;
extern "C" u8 lbl_802FEAE0;
extern "C" u8 lbl_802FEAF8;
extern "C" u8 lbl_802FEAFA;
extern "C" u32 lbl_802FEB04;
extern "C" s32 lbl_802FF548;
#pragma opt_strength_reduction off
extern "C" void* fn_80006A70(void*) {
    u8* base = lbl_802033E0;
    OSInit();
    fn_8004FA30();
    s32 lo = (s32)OSGetArenaLo();
    s32 hi = lo + 0x500000;
    OSSetArenaLo(hi);
    fn_8000C478();
    fn_80006EF0();
    lo = fn_801BBE50(lo, hi, 1);
    fn_801BBEC0((lo + 31) & ~31, hi & ~31);
    fn_801BBE40();
    fn_80022CF0(lo, hi);
    fn_8000B414();
    fn_80008158();
    ((s32*)(base + 0x4c))[1] = lbl_802FF548;
    ((s32*)(base + 0x70))[1] = JKRHeap_sSystemHeap;
    ((s32*)(base + 0x94))[1] = mDoExt_getZeldaHeap();
    ((s32*)(base + 0xb8))[1] = fn_8000F484();
    ((s32*)(base + 0xdc))[1] = mDoExt_getArchiveHeap();
    ((s32*)(base + 0x100))[1] = fn_8000F5E4();
    s32 mode = 0;
    if (mDoMain_developmentMode) mode = 3;
    s32* console = (s32*)lbl_802FF270;
    console[22] = mode;
    console[16] = 32;
    console[17] = 42;
    fn_800174C4(32);
    lbl_802FEAF8 = 0;
    fn_800204F0(lbl_802B7CA0 + 0x1388);
    fn_80020F9C(lbl_802B7CA0 + 0x3400);
    fn_80025268(lbl_802BB924);
    fn_8004CF74();
    fn_800204F4();
    for (;;) {
        ++lbl_802FEB04;
        if (lbl_802FEAE0 && lbl_802FEB04 % lbl_802FEAE0 == 0) fn_8000BF1C();
        mDoMemCd_update(g_mDoMemCd_control);
        fn_800252B4(lbl_802BB924);
        fn_80007FB0();
        fn_800229C0();
        fn_80025878(lbl_802BB924);
        fn_800268A4();
        fn_80017490();
        fn_80022D54();
        if (mDoMain_developmentMode) {
            if (lbl_802FEAFA) {
                u32* pad = (u32*)lbl_8029F3F8[2];
                fn_8000BF1C();
                fn_801C1638();
                bool sample = (pad[6] & ~16) == 0x60 && (pad[7] & 16);
                s32** entries = (s32**)(base + 0x124);
                for (int i = 0; i < 6; i++, entries++) {
                    s32* entry = *entries;
                    s32 used = fn_8015BAE8((void*)entry[1]);
                    s32 freeSize = fn_80159DB4((void*)entry[1]);
                    if (entry[2] < used) entry[2] = used;
                    if (entry[3] > freeSize) entry[3] = freeSize;
                    if (sample) {
                        entry = *entries;
                        u8* heap = (u8*)entry[1];
                        OSDisableScheduler();
                        int count = 0;
                        for (u8* node = *(u8**)(heap + 0x80); node; node = *(u8**)(node + 12)) count++;
                        OSEnableScheduler();
                        entry[7] = count;
                        entry[8] = fn_8015BAE8((void*)entry[1]);
                    }
                }
            }
            u32* pad = (u32*)lbl_8029F3F8[2];
            if ((pad[6] & ~16) == 0x20 && (pad[7] & 16)) lbl_802FEAF8 ^= 1;
            if (lbl_802FEAF8) {
                if ((pad[6] & ~16) == 0x40 && (pad[7] & 16)) {
                    if (lbl_802FB70F < 5) ++lbl_802FB70F;
                    else lbl_802FB70F = 1;
                }
                fn_80006500();
            }
        }
        NaviCom_updateActivePlayers(lbl_802BB924);
    }
}
#pragma opt_strength_reduction reset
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

#include "dolphin/os/OSModule.h"
extern "C" u32 OSGetStackPointer();
extern "C" int fn_801E43D4(const char*, va_list);
extern "C" int fn_801E445C(const char*, ...);
extern u8 lbl_802FEB0B, lbl_802FEB10, lbl_802FEB11, lbl_802FB768;
extern u8* lbl_802FEB0C;
extern u32 lbl_802FEB14;
extern char lbl_802FB76C[8], lbl_802FB774[8], lbl_802FB77C[8], lbl_802FB784[4];

static inline u32 reportCaller(u32 depth) {
    u32* frame = (u32*)OSGetStackPointer();
    for (u32 i = 0; i <= depth; i++) {
        frame = (u32*)frame[0];
        if (!frame || frame == (u32*)-1) return 0;
    }
    return frame[1];
}

static inline int reportSection(u32 addr, u32* id, u32* section, u32* offset) {
    if (!addr) return -1;
    for (OSModuleInfo* mod = *(OSModuleInfo**)0x800030c8; mod; mod = mod->link.next) {
        u32 i, start;
        OSSectionInfo* entry = (OSSectionInfo*)mod->sectionInfoOffset;
        for (i = 0; i < mod->numSections; entry++, i++) {
            if (entry->size) {
                start = entry->offset & ~1;
                if (start <= addr && addr < start + entry->size) {
                    if (id) *id = mod->id;
                    if (section) *section = i;
                    if (offset) *offset = addr - start;
                    return 0;
                }
            }
        }
    }
    return -1;
}

extern "C" void fn_80006EFC(void) {
    if (lbl_802FEB20 != 0) {
        return;
    }
    lbl_802FEB20 = 1;
}

#pragma push
#pragma opt_lifetimes off
extern "C" void OSReport(const char* msg, ...) {
    va_list args;
    va_start(args, msg);
    if (!lbl_802FEB20) fn_80006EFC();
    if (!lbl_802FEB0B && lbl_802FEB08) return;
    u8* thread = (u8*)OSGetCurrentThread();
    if (thread && *(u16*)(thread + 0x2c8) != 2) thread = 0;
    if (lbl_802FEB0C && lbl_802FEB0C != thread) return;
    if (lbl_802FEB10) {
        int index = -1;
        BOOL enabled = OSDisableInterrupts();
        u8* it;
        for (it = *(u8**)0x800000dc; it; it = *(u8**)(it + 0x2fc), index++) {
            if (it == thread) break;
        }
        OSRestoreInterrupts(enabled);
        fn_801E445C(lbl_802FB76C, it ? index : -1);
    }
    if (lbl_802FEB11) {
        fn_801E445C(lbl_802FB774);
        for (u32 depth = 3; depth <= lbl_802FB768; depth++) {
            u32 offset, section, id;
            u32 addr = reportCaller(depth);
            fn_801E445C(lbl_802FB77C, reportSection(addr, &id, &section, &offset) == 0 ?
                        (section << 28) + (offset & 0x1ffffff) : addr);
        }
        fn_801E445C(lbl_802FB784);
    }
    fn_801E43D4(msg, args);
    va_end(args);
    lbl_802FEB14++;
}

extern "C" void OSReport(const char*, ...);
extern char lbl_80203708[], lbl_8020372C[];
extern u32 lbl_802FEB18;
extern "C" void OSReport_FatalError(const char* fmt, ...) {
    va_list args;
    va_start(args, fmt);
    lbl_802FEB0B = 1;
    OSReport(lbl_80203708);
    if (!lbl_802FEB20) fn_80006EFC();
    if (lbl_802FEB0B || !lbl_802FEB08) {
        u8* thread = (u8*)OSGetCurrentThread();
        if (thread && *(u16*)(thread + 0x2c8) != 2) thread = NULL;
        if (!lbl_802FEB0C || lbl_802FEB0C == thread) {
            if (lbl_802FEB10) {
                int index = -1;
                BOOL enabled = OSDisableInterrupts();
                u8* p;
                for (p = *(u8**)0x800000dc; p; p = *(u8**)(p + 0x2fc), index++) {
                    if (p == thread) break;
                }
                OSRestoreInterrupts(enabled);
                fn_801E445C(lbl_802FB76C, p ? index : -1);
            }
            if (lbl_802FEB11) {
                fn_801E445C(lbl_802FB774);
                for (u32 i = 3; i <= lbl_802FB768; i++) {
                    u32 offset, section, id;
                    u32 addr = reportCaller(i);
                    fn_801E445C(lbl_802FB77C, reportSection(addr, &id, &section, &offset) == 0 ?
                        (section << 28) + (offset & 0x1ffffff) : addr);
                }
                fn_801E445C(lbl_802FB784);
            }
            fn_801E43D4(fmt, args);
            lbl_802FEB14++;
        }
    }
    OSReport(lbl_8020372C);
    lbl_802FEB0B = 0;
    lbl_802FEB18++;
    va_end(args);
}

#pragma pop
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

extern "C" void fn_80008504(void);
extern "C" void JFWDisplay_createManager(void*, u32, int, bool);
extern "C" void* fn_80120880(void*, int, int, int, int, GXColor);
static inline GXColor transparentBlack() {
    GXColor color;
    color.a = color.b = color.g = color.r = 0;
    return color;
}
extern "C" u32 fn_801DCD94(int, int, int, int, int);
extern "C" u8* fn_80159BE0(u32, int, void*);
extern "C" void fn_80174E9C(int);
extern "C" void fn_801CC8B4(int);
extern char lbl_802037EC[];
extern void* lbl_802FEB28;
extern u8 *lbl_802FEB2C, *lbl_802FEB30, *lbl_802FEB34;
extern u8 lbl_802FEB39, lbl_802FEB3B, lbl_802FB7AC, lbl_802FB7AD;
extern GXColor lbl_802FB7A4, lbl_802FB7A8;
#pragma inline_depth 1
extern "C" void fn_800082C8(void) {
    JFWDisplay_createManager(0, JKRHeap_sCurrentHeap, 2, true);
    ((u32*)JFWDisplay_sManager)[6] = 1;
    void* fader = ::operator new(0x28);
    if (fader) {
        u16** video = (u16**)JUTVideo_sManager;
        fader = fn_80120880(fader, 0, 0, video[1][2], video[1][3], transparentBlack());
    }
    if (!fader) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), lbl_802037D8, 0x1B6, lbl_802FB790, lbl_802037EC);
        OSPanic(lbl_802037D8, 0x1B6, lbl_802FB794);
    }
    ((void**)JFWDisplay_sManager)[1] = fader;
    lbl_802FEB28 = fader;
    ((void**)JFWDisplay_sManager)[1] = fader;
    lbl_802FF348->mHeapBarVisible = false;
    lbl_802FF348->mVisible = false;
    lbl_802FF2B0->visible = false;
    fn_80008504();
    u32 size = fn_801DCD94(304, 224, 6, 0, 0) + 32;
    lbl_802FEB2C = fn_80159BE0(size, 32, 0);
    lbl_802FEB30 = lbl_802FEB2C + 32;
    fn_801162F4(lbl_802FEB2C, 0, size);
    lbl_802FEB2C[0] = 6;
    lbl_802FEB2C[1] = 0;
    ((u16*)lbl_802FEB2C)[1] = 304;
    ((u16*)lbl_802FEB2C)[2] = 224;
    lbl_802FEB2C[20] = 1;
    lbl_802FEB2C[21] = 1;
    ((u32*)lbl_802FEB2C)[7] = 32;
    size = fn_801DCD94(304, 224, 3, 0, 0);
    lbl_802FEB34 = fn_80159BE0(size, 32, 0);
    fn_801162F4(lbl_802FEB34, 0, size);
    fn_80174E9C(1024);
    lbl_802FEB39 = 0;
    lbl_802FEB3B = 0;
    lbl_802FB7A4.r = lbl_802FBA70.r;
    lbl_802FB7A4.g = lbl_802FBA70.g;
    lbl_802FB7A4.b = lbl_802FBA70.b;
    lbl_802FB7A4.a = lbl_802FBA70.a;
    lbl_802FB7A8.r = lbl_802FBA70.r;
    lbl_802FB7A8.g = lbl_802FBA70.g;
    lbl_802FB7A8.b = lbl_802FBA70.b;
    lbl_802FB7A8.a = lbl_802FBA70.a;
    lbl_802FB7AC = 1;
    lbl_802FB7AD = 1;
    fn_801CC8B4(1);
}
#pragma inline_depth reset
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

extern Mtx lbl_80203B38;
extern const GXColor lbl_80302380; // black, transparent
extern "C" void fn_801C6830(Mtx44, f32, f32, f32, f32, f32, f32);
extern "C" void fn_801DF12C(Mtx44, GXProjectionType);
extern "C" void fn_801D9F18(GXAttr, GXAttrType);
extern "C" void fn_801DA39C(GXVtxFmt, GXAttr, GXCompCnt, GXCompType, u8);
// Fills the alpha of the whole screen with one value, leaving its colors alone, then goes back to the view's
// projection.
extern "C" void fn_800087C8(NaviView* view, u8 alpha) {
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, 0, GX_DF_NONE, GX_AF_NONE);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_A0);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetZCompLoc(GX_TRUE);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetBlendMode(GX_BM_NONE, GX_BL_ZERO, GX_BL_ZERO, GX_LO_OR);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
    GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, lbl_802FBA70);
    GXSetFogRangeAdj(GX_FALSE, 0, NULL);
    GXSetCullMode(GX_CULL_NONE);
    GXSetDither(GX_TRUE);
    GXSetColorUpdate(GX_FALSE);
    GXSetAlphaUpdate(GX_TRUE);
    GXColor color = lbl_80302380;
    color.a = alpha;
    GXSetTevColor(GX_TEVREG0, color);
    Mtx44 projection;
    fn_801C6830(projection, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 10.0f); // C_MTXOrtho
    fn_801DF12C(projection, GX_ORTHOGRAPHIC);
    GXLoadPosMtxImm(lbl_80203B38, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXClearVtxDesc();
    fn_801D9F18(GX_VA_POS, GX_DIRECT);
    fn_801DA39C(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_S8, 0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3s8(0, 0, -5);
    GXPosition3s8(1, 0, -5);
    GXPosition3s8(1, 1, -5);
    GXPosition3s8(0, 1, -5);
    GXEnd();
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_FALSE);
    fn_801DF12C(view->projMtx, GX_PERSPECTIVE);
}

extern "C" void fn_80008A40(NaviView* view, GXColor* color) {
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, 0, GX_DF_NONE, GX_AF_NONE);
    GXSetChanMatColor(GX_COLOR0, *color);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_RASC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetZCompLoc(GX_TRUE);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_DSTALPHA, GX_BL_ONE, GX_LO_OR);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
    GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, lbl_802FBA70);
    GXSetFogRangeAdj(GX_FALSE, 0, NULL);
    GXSetCullMode(GX_CULL_NONE);
    GXSetDstAlpha(GX_TRUE, 0);
    GXSetDither(GX_TRUE);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_TRUE);
    Mtx44 projection;
    fn_801C6830(projection, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 10.0f); // C_MTXOrtho
    fn_801DF12C(projection, GX_ORTHOGRAPHIC);
    GXLoadPosMtxImm(lbl_80203B38, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXClearVtxDesc();
    fn_801D9F18(GX_VA_POS, GX_DIRECT);
    fn_801DA39C(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_S8, 0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3s8(0, 0, -5);
    GXPosition3s8(1, 0, -5);
    GXPosition3s8(1, 1, -5);
    GXPosition3s8(0, 1, -5);
    GXEnd();
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_FALSE);
    GXSetDstAlpha(GX_FALSE, 0);
    fn_801DF12C(view->projMtx, GX_PERSPECTIVE);
}

extern u8 lbl_802FEB3A;
extern GXTexObj lbl_8029F548;
extern Mtx lbl_8029F568;
extern "C" void fn_80008CC4(NaviView* view) {
    if (!lbl_802FEB39) return;
    GXLoadTexObj(&lbl_8029F548, GX_TEXMAP0);
    GXColor color;
    color.a = lbl_802FEB3A;
    GXSetNumChans(0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0, GX_FALSE, GX_PTIDENTITY);
    GXLoadTexMtxImm(lbl_8029F568, GX_TEXMTX0, GX_MTX2x4);
    GXSetNumTevStages(1);
    GXSetTevColor(GX_TEVREG0, color);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_A0);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetZCompLoc(GX_TRUE);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
    GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, lbl_802FBA70);
    GXSetCullMode(GX_CULL_NONE);
    GXSetDither(GX_TRUE);
    Mtx44 projection;
    fn_801C6830(projection, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 10.0f); // C_MTXOrtho
    fn_801DF12C(projection, GX_ORTHOGRAPHIC);
    GXLoadPosMtxImm(lbl_80203B38, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXClearVtxDesc();
    fn_801D9F18(GX_VA_POS, GX_DIRECT);
    fn_801D9F18(GX_VA_TEX0, GX_DIRECT);
    fn_801DA39C(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_S8, 0);
    fn_801DA39C(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_S8, 0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3s8(0, 0, -5);
    GXTexCoord2s8(0, 0);
    GXPosition3s8(1, 0, -5);
    GXTexCoord2s8(1, 0);
    GXPosition3s8(1, 1, -5);
    GXTexCoord2s8(1, 1);
    GXPosition3s8(0, 1, -5);
    GXTexCoord2s8(0, 1);
    GXEnd();
    fn_801DF12C(view->projMtx, GX_PERSPECTIVE);
}

extern u8 lbl_802FEB60;
extern "C" void fn_80008F6C(void) {
    fn_801C13D0(&lbl_802FEB60);
}

extern GXColor lbl_802FB7B8, lbl_802FB7BC;
extern "C" void fn_80009AD0() {
    GXSetNumChans(0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetNumTevStages(1);
    GXSetTevColor(GX_TEVREG0, lbl_802FB7B8);
    GXSetTevColor(GX_TEVREG1, lbl_802FB7BC);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_C0, GX_CC_C1, GX_CC_TEXC, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetZCompLoc(GX_TRUE);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_COPY);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
    GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, lbl_802FBA70);
    GXSetClipMode(GX_CLIP_DISABLE);
    GXSetCullMode(GX_CULL_NONE);
    GXSetDither(GX_TRUE);
    GXSetNumIndStages(0);
    GXSetTevDirect(GX_TEVSTAGE0);
    Mtx44 projection;
    fn_801C6830(projection, 0.0f, 448.0f, 0.0f, 608.0f, 0.0f, 10.0f);
    fn_801DF12C(projection, GX_ORTHOGRAPHIC);
    GXLoadPosMtxImm(lbl_80203B38, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXClearVtxDesc();
    fn_801D9F18(GX_VA_POS, GX_DIRECT);
    fn_801D9F18(GX_VA_TEX0, GX_DIRECT);
    fn_801DA39C(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_S16, 0);
    fn_801DA39C(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_S8, 0);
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

