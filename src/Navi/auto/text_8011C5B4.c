#include "types.h"
// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x8011c5b4-0x8011f1f4 (28 functions). split_file divides it into the game's real files.

extern "C" void fn_8015AB1C(void*);
extern "C" void fn_8015D29C(void*, int);
extern char JUTException_vtable[];
extern u32 JUTException_sPreUserCallback;
extern u8* JUTException_sErrorManager;
extern void* JKRHeap_sSystemHeap;
extern "C" void* fn_8015A9A8(u32, void*, int);
extern "C" void JKRThread_construct(void*, u32, int, int);
extern "C" s32 fn_801C0EEC(void*);
extern void* lbl_802C6170[];
extern "C" void* fn_801E6578(void* param_1, void* param_2);
extern "C" void* fn_8015A90C(u32 size);
extern "C" void fn_80166B58(void* param_1, void* param_2);
extern "C" void JSUPtrList_append(void* param_1, void* param_2);
extern "C" s64 OSGetTime(void);
extern u32 lbl_802FE970;
#include "dolphin/os/OSContext.h"
#include "dolphin/os/OSMemory.h"
#include "dolphin/base/PPCArch.h"
#include "Navi/JSystem/JUTException.h"
#include "stdarg.h"
#include "string.h"

struct ExceptionMessage {
    u32 callback;
    u16 error;
    OSContext* context;
    u32 dsisr;
    u32 dar;
};
extern "C" char JUTException_sMessageQueue[];
extern ExceptionMessage JUTException_exCallbackObject;
extern u32 JUTException_msr;
extern u32 JUTException_fpscr;
extern "C" int fn_801BDE1C(void*, void*, int);
extern "C" s32 OSEnableScheduler(void);
extern "C" void fn_801C0848(void);
extern "C" void JUTException_errorHandler(u16, OSContext*, u32, u32);
extern "C" void JUTException_setFPException(u32);
extern u32 JUTException_sPostUserCallback;
extern "C" void OSSetErrorHandler(u16 code, void* handler);
extern "C" void fn_80166C08(void*, int);
extern void* lbl_802FF2FC;
extern void* lbl_802FF300;
extern void* lbl_802FF304;
extern "C" void fn_8012359C(void*, const char*, ...);
extern void* lbl_802FF360;
extern f32 lbl_8030156C;
extern f32 lbl_80301570;
extern "C" u32 fn_80122FC0(void*, u32);
extern "C" void* fn_80122DA8(u32, void*, void*);
extern "C" void fn_80123D7C(void*, void*);
extern "C" void* fn_8011C5B4(void* param_1, s16 param_2) {
    if (param_1) {
        fn_80166C08(param_1, 0);
        if (param_2 > 0) {
            fn_8015AB1C(param_1);
        }
    }
    return param_1;
}

extern f32 lbl_80301540;
extern "C" void fn_8011C608(void* param_1) {
    f32 v = lbl_80301540;
    *(f32*)((char*)param_1 + 0x0) = v;
    *(f32*)((char*)param_1 + 0x4) = v;
    *(f32*)((char*)param_1 + 0x8) = v;
    *(s16*)((char*)param_1 + 0xc) = 0;
}

extern "C" void fn_8011C624(void* param_1) {
    char* p = (char*)param_1;
    *(s32*)(p + 0x0) = 0;
    *(s32*)(p + 0x4) = 0;
    *(s32*)(p + 0x8) = 0;
    *(s32*)(p + 0x18) = 0;
    *(u8*)(p + 0xc) = 0;
    *(u8*)(p + 0xd) = 0;
    *(u8*)(p + 0xe) = 0;
    *(u8*)(p + 0xf) = 0;
    *(s32*)(p + 0x1c) = 0;
    *(s32*)(p + 0x20) = 0;
    *(s32*)(p + 0x24) = 0;
    *(s32*)(p + 0x28) = 0;
    *(s32*)(p + 0x2c) = 0;
}

extern "C" void fn_80166C08(void*, int);
extern "C" void* fn_8011C660(void* param_1, s16 param_2) {
    if (param_1) {
        fn_80166C08(param_1, 0);
        if (param_2 > 0) {
            fn_8015AB1C(param_1);
        }
    }
    return param_1;
}

/**
 * JUTException::create: returns the thread that shows the crash screen. The first call creates it with its default
 * settings, sends the CPU's errors to it and starts it. directPrint (JUTDirectPrint) draws the crash screen's text.
 */
extern "C" u8* JUTException_create(void* directPrint) {
    if (!JUTException_sErrorManager) {
        NaviJUTException* exception = (NaviJUTException*)fn_8015A9A8(sizeof(NaviJUTException), JKRHeap_sSystemHeap, 0); // operator new
        if (exception) {
            JKRThread_construct(exception, NAVI_JUTEXCEPTION_STACK_SIZE, NAVI_JUTEXCEPTION_MSG_COUNT, 0);
            exception->vtable = JUTException_vtable;
            exception->directPrint = (NaviJUTDirectPrint*)directPrint;
            OSSetErrorHandler(OS_ERROR_DSI, (void*)JUTException_errorHandler);
            OSSetErrorHandler(OS_ERROR_ISI, (void*)JUTException_errorHandler);
            OSSetErrorHandler(OS_ERROR_PROGRAM, (void*)JUTException_errorHandler);
            OSSetErrorHandler(OS_ERROR_ALIGNMENT, (void*)JUTException_errorHandler);
            OSSetErrorHandler(OS_ERROR_PROTECTION, (void*)JUTException_errorHandler);
            JUTException_setFPException(0);
            JUTException_sPreUserCallback = 0;
            JUTException_sPostUserCallback = 0;
            exception->gamePad = NULL;
            exception->padPort = NAVI_JUTEXCEPTION_PAD_PORT_INVALID;
            exception->printWaitTime0 = 10;
            exception->printWaitTime1 = 10;
            exception->traceSuppress = -1; // no limit
            exception->unk_0x98 = 0;
            exception->printFlags = NAVI_JUTEXCEPTION_PRINT_ALL;
        }
        JUTException_sErrorManager = (u8*)exception;
        fn_801C0EEC(exception->threadRecord); // OSResumeThread
    }
    return JUTException_sErrorManager;
}

extern void* JUTException_sMessageBuffer;
extern "C" void fn_801BDDBC(void*, void**, int);
extern "C" int fn_801BDEE4(void*, ExceptionMessage**, int);
extern "C" void fn_801CB248(int);
extern "C" void fn_801CB28C(int);
extern "C" u32 fn_801CC8AC();
extern "C" int OSDisableInterrupts();
extern "C" void JUTException_createFB(u8*);
extern "C" void JUTDirectPrint_changeFrameBuffer(u32, u32, u16, u16);
extern "C" void JUTException_printContext(u8*, u16, OSContext*, u32, u32);
#pragma use_lmw_stmw off
// JUTException::run: the exception thread. Waits for JUTException_errorHandler to hand over an error, points the
// direct printer at the framebuffer on screen (making one if there is none), calls the game's own handler if it set
// one, and prints the crash screen.
extern "C" void JUTException_run(u8* self) {
    PPCMtmsr(PPCMfmsr() & ~NAVI_MSR_FP_EXCEPTIONS);
    fn_801BDDBC(JUTException_sMessageQueue, &JUTException_sMessageBuffer, 1); // OSInitMessageQueue
    for (;;) {
        ExceptionMessage* message;
        fn_801BDEE4(JUTException_sMessageQueue, &message, 1); // OSReceiveMessage, OS_MESSAGE_BLOCK
        fn_801CB248(0); // VISetPreRetraceCallback
        fn_801CB28C(0); // VISetPostRetraceCallback
        void (*callback)(u16, OSContext*, u32, u32) = (void (*)(u16, OSContext*, u32, u32))message->callback;
        u16 error = message->error;
        OSContext* context = message->context;
        u32 dsisr = message->dsisr;
        u32 dar = message->dar;
        if (error < (u32)NAVI_OS_ERROR_MAX) {
            ((NaviJUTException*)self)->stackPointer = context->gpr[1];
        }
        ((NaviJUTException*)self)->frameMemory = (NaviJUTExternalFB*)fn_801CC8AC(); // VIGetCurrentFrameBuffer
        if (!((NaviJUTException*)self)->frameMemory) {
            JUTException_createFB(JUTException_sErrorManager);
        }
        NaviJUTDirectPrint* directPrint = ((NaviJUTException*)JUTException_sErrorManager)->directPrint;
        JUTDirectPrint_changeFrameBuffer((u32)directPrint, (u32)((NaviJUTException*)self)->frameMemory, directPrint->fbWidth, directPrint->fbHeight);
        if (callback) {
            callback(error, context, dsisr, dar);
        }
        OSDisableInterrupts();
        // The callback may have changed the framebuffer.
        ((NaviJUTException*)self)->frameMemory = (NaviJUTExternalFB*)fn_801CC8AC();
        directPrint = ((NaviJUTException*)JUTException_sErrorManager)->directPrint;
        JUTDirectPrint_changeFrameBuffer((u32)directPrint, (u32)((NaviJUTException*)self)->frameMemory, directPrint->fbWidth, directPrint->fbHeight);
        JUTException_printContext(JUTException_sErrorManager, error, context, dsisr, dar);
    }
}
#pragma use_lmw_stmw reset
// Called by the OS when the CPU raises an exception. Saves the registers the crash screen shows, turns this error's
// handler and the memory protection off so that they can't get in the way, and hands the error over to the exception
// thread (JUTException_run), which shows it.
extern "C" void JUTException_errorHandler(u16 error, OSContext* context, u32 dsisr, u32 dar) {
    JUTException_msr = PPCMfmsr();
    JUTException_fpscr = context->fpscr;
    OSFillFPUContext(context);
    OSSetErrorHandler(error, nullptr);
    if (error == 15) { // OS_ERROR_PROTECTION
        OSProtectRange(OS_PROTECT_CHAN0, nullptr, 0, OS_PROTECT_CONTROL_RDWR);
        OSProtectRange(OS_PROTECT_CHAN1, nullptr, 0, OS_PROTECT_CONTROL_RDWR);
        OSProtectRange(OS_PROTECT_CHAN2, nullptr, 0, OS_PROTECT_CONTROL_RDWR);
        OSProtectRange(OS_PROTECT_CHAN3, nullptr, 0, OS_PROTECT_CONTROL_RDWR);
    }
    JUTException_exCallbackObject.callback = JUTException_sPreUserCallback;
    JUTException_exCallbackObject.error = error;
    JUTException_exCallbackObject.context = context;
    JUTException_exCallbackObject.dsisr = dsisr;
    JUTException_exCallbackObject.dar = dar;
    fn_801BDE1C(JUTException_sMessageQueue, &JUTException_exCallbackObject, 1); // OS_MESSAGE_BLOCK
    OSEnableScheduler();
    fn_801C0848();
}

extern "C" int fn_801E4334(char*,u32,const char*,va_list);
extern "C" void OSPanic(const char*,int,const char*,...);
extern "C" void OSReport(const char*,...);
extern "C" void* OSGetCurrentThread();
extern "C" void fn_801C1174(void*);
extern OSContext lbl_802C6180;
extern char lbl_802902B8[];
extern "C" void fn_8011C9EC(const char* file, int line, const char* fmt, ...) {
    char buffer[256];
    va_list args;
    va_start(args, fmt);
    fn_801E4334(buffer, 255, fmt, args);
    va_end(args);
    if (!JUTException_sErrorManager) OSPanic(file, line, buffer);
    memcpy(&lbl_802C6180, OSGetCurrentContext(), sizeof(OSContext));
    *(u32*)(JUTException_sErrorManager + 0xa0) = (u32)OSGetStackPointer();
    JUTException_exCallbackObject.callback = JUTException_sPreUserCallback;
    JUTException_exCallbackObject.error = 255;
    JUTException_exCallbackObject.context = &lbl_802C6180;
    JUTException_exCallbackObject.dsisr = 0;
    JUTException_exCallbackObject.dar = 0;
    if (!lbl_802FF304 || (lbl_802FF304 && !(*(u32*)((u8*)lbl_802FF304 + 0x58) & 2)))
        OSReport(lbl_802902B8, buffer, file, line);
    if (lbl_802FF304) fn_8012359C(lbl_802FF304, lbl_802902B8, buffer, file, line);
    fn_801BDE1C(JUTException_sMessageQueue, &JUTException_exCallbackObject, 1);
    fn_801C1174(OSGetCurrentThread());
}

extern "C" void JUTException_setFPException(u32 param_1) {
    lbl_802FE970 = param_1;
    if (param_1 != 0) {
        OSSetErrorHandler(0x10, (void*)JUTException_errorHandler);
    } else {
        OSSetErrorHandler(0x10, nullptr);
    }
}

extern "C" void fn_80123628(void*, const char*);
extern "C" void fn_8012359C(void*, const char*, ...);
static inline bool findModuleSection(u32 addr, u32* id, u32* section, u32* offset, u8** path) {
    if (!addr) return false;
    {
        for (u32* mod = *(u32**)0x800030C8; mod; mod = (u32*)mod[1]) {
            u32* sec = (u32*)mod[4];
            for (u32 i = 0; i < mod[3]; sec += 2, ++i) {
                if (sec[1]) {
                    u32 base = sec[0] & ~1;
                    if (base <= addr && addr < base + sec[1]) {
                        if (id) *id = mod[0];
                        if (section) *section = i;
                        if (offset) *offset = addr - base;
                        if (path) *path = (u8*)mod[5];
                        return true;
                    }
                }
            }
        }
    }
    return false;
}
static inline void getModuleName(char* dst, u8* src) {
    u8* p;
    for (p = src; *p; ++p)
        if (*p == '\\') src = p;
    if (*src == '\\') ++src;
    for (int i = 0; *src && i < 32; ++i) {
        if (*src == '.') break;
        *dst++ = *src++;
    }
    *dst = 0;
}
extern "C" bool fn_8011D690(u8*, u32, u8);
extern "C" void fn_80123D00(void*, u32);
extern "C" void fn_8011EA30(s32);
extern "C" void fn_8011D34C(u8* param_1) {
    char* s = JUTException_sMessageQueue;
    u32 i;
    u32* e;
    if (lbl_802FF304 == 0) {
        return;
    }
    fn_80123628(lbl_802FF304, s + 0x1d4);
    e = *(u32**)(param_1 + 0xa0);
    fn_8012359C(lbl_802FF304, s + 0x1fc);
    i = 0;
    while (e != 0 && e != (u32*)0xFFFFFFFF && i++ < 0x10) {
        if (i > *(u32*)(param_1 + 0x94)) {
            fn_80123628(lbl_802FF304, s + 0x21c);
            return;
        }
        fn_8012359C(lbl_802FF304, s + 0x230, e, e[0], e[1]);
        fn_8011D690(param_1, e[1], 0);
        fn_80123D00(lbl_802FF360, 1);
        fn_8011EA30(*(s32*)(param_1 + 0x90));
        e = (u32*)e[0];
    }
}

extern char lbl_802FDD44[7];
extern char lbl_802FDD4C[8];
#pragma use_lmw_stmw off
#pragma opt_propagation off
extern "C" void fn_8011D448(void* self, u16 error, OSContext* context, u32 dsisr, u32 dar) {
    char* s = JUTException_sMessageQueue;
    if (lbl_802FF304 == NULL) {
        return;
    }

    if (error < 17) {
        u32 off = error * 4;
        const char* tbl = s + 0xfc;
        fn_8012359C(lbl_802FF304, s + 0x248, context, *(const char**)(tbl + off));
    } else {
        fn_8012359C(lbl_802FF304, s + 0x268, context);
    }

    if (error == 16) {
        u32 fpe = JUTException_fpscr & (((JUTException_fpscr & 0xf8) << 22) | 0x01f80700);
        if (fpe & 0x20000000) {
            fn_8012359C(lbl_802FF304, s + 0x278);
            if (JUTException_fpscr & 0x01000000) {
                fn_8012359C(lbl_802FF304, lbl_802FDD44);
            }
            if (JUTException_fpscr & 0x00800000) {
                fn_8012359C(lbl_802FF304, s + 0x294);
            }
            if (JUTException_fpscr & 0x00400000) {
                fn_8012359C(lbl_802FF304, s + 0x2ac);
            }
            if (JUTException_fpscr & 0x00200000) {
                fn_8012359C(lbl_802FF304, lbl_802FDD4C);
            }
            if (JUTException_fpscr & 0x00100000) {
                fn_8012359C(lbl_802FF304, s + 0x2c4);
            }
            if (JUTException_fpscr & 0x00080000) {
                fn_8012359C(lbl_802FF304, s + 0x2d4);
            }
            if (JUTException_fpscr & 0x00000400) {
                fn_8012359C(lbl_802FF304, s + 0x2e8);
            }
            if (JUTException_fpscr & 0x00000200) {
                fn_8012359C(lbl_802FF304, s + 0x2fc);
            }
            if (JUTException_fpscr & 0x00000100) {
                fn_8012359C(lbl_802FF304, s + 0x314);
            }
        }
        if (fpe & 0x10000000) {
            fn_8012359C(lbl_802FF304, s + 0x330);
        }
        if (fpe & 0x08000000) {
            fn_8012359C(lbl_802FF304, s + 0x340);
        }
        if (fpe & 0x04000000) {
            fn_8012359C(lbl_802FF304, s + 0x354);
        }
        if (fpe & 0x02000000) {
            fn_8012359C(lbl_802FF304, s + 0x36c);
        }
    }

    fn_8012359C(lbl_802FF304, s + 0x384, context->srr0, context->srr1);
    fn_8012359C(lbl_802FF304, s + 0x3a0, dsisr, dar);
}
#pragma opt_propagation reset
#pragma use_lmw_stmw reset
extern char lbl_802FDD40[4];
extern char lbl_802FDD54[4];
extern char lbl_802905A0[];
typedef u32* QueryOutU32;
typedef char* QueryOutBuf;
extern "C" BOOL fn_8011EC68(void*, u32, s32, QueryOutU32, QueryOutU32, QueryOutBuf, u32, u32, u8);
extern "C" bool fn_8011D690(u8*, u32 addr, u8 print) {
    char buffer[256];
    char name[33];
    u8* path;
    u32 id, section, offset, start, size;
    if (addr < 0x80000000 || addr > 0x82ffffff)
        return false;
    char* prefix = !print ? lbl_802FDD54 : lbl_802FDD40;
    bool found = findModuleSection(addr, &id, &section, &offset, &path);
    if (found == true) {
        getModuleName(name, path);
        fn_8012359C(lbl_802FF304, lbl_802905A0, prefix, name, offset, section);
        print = 0;
    }
    if (lbl_802C6170[0]) {
        BOOL result;
        if (found == true)
            result = fn_8011EC68(name, offset, section, &start, &size, buffer, 256, 1, print);
        else
            result = fn_8011EC68(0, addr, -1, &start, &size, buffer, 256, 1, print);
        if ((u8)result == 1) return true;
    }
    return false;
}

static inline void search_name_part(u8* src, u8* dst, int dst_length) {
    for (u8* p = src; *p; p++) {
        if (*p == '\\') {
            src = p;
        }
    }
    if (*src == '\\') {
        src++;
    }
    for (int i = 0; (*src != 0) && (i < dst_length);) {
        if (*src == '.')
            break;
        *dst++ = *src++;
        i++;
    }
    *dst = '\0';
}

static inline bool showMapInfo_inline(char* s, u32 addr, u8 print) {
    char buffer[256];
    char name[36];
    u8* path;
    u32 id, section, offset, start, size;
    if (addr < 0x80000000 || addr > 0x82ffffff)
        return false;
    char* prefix = !print ? lbl_802FDD54 : lbl_802FDD40;
    bool found = findModuleSection(addr, &id, &section, &offset, &path);
    if (found == true) {
        search_name_part(path, (u8*)name, 32);
        fn_8012359C(lbl_802FF304, s + 0x428, prefix, name, offset, section);
        print = 0;
    }
    if (lbl_802C6170[0]) {
        BOOL result;
        if (found == true)
            result = fn_8011EC68(name, offset, section, &start, &size, buffer, 256, 1, print);
        else
            result = fn_8011EC68(0, addr, -1, &start, &size, buffer, 256, 1, print);
        if ((u8)result == 1) return true;
    }
    return false;
}

#pragma use_lmw_stmw off
extern "C" void fn_8011D8E8(u8* self, OSContext* context) {
    char* s = JUTException_sMessageQueue;
    if (lbl_802FF304 == NULL) {
        return;
    }

    bool found_address_register = false;
    fn_80123628(lbl_802FF304, s + 0x440);

    for (int i = 0; i < 31; i++) {
        u32 address = context->gpr[i];

        if (address >= 0x80000000 && address <= 0x82ffffff) {
            found_address_register = true;

            fn_8012359C(lbl_802FF304, s + 0x46c, i, address);
            if (!showMapInfo_inline(s, address, 1)) {
                fn_80123628(lbl_802FF304, s + 0x47c);
            }
            fn_80123D00(lbl_802FF360, 1);
            fn_8011EA30(*(s32*)(self + 0x90));
        }
    }

    if (!found_address_register) {
        fn_80123628(lbl_802FF304, s + 0x490);
    }
}
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw reset

extern "C" u32 fn_8011DF90(void* param_1) {
    u32 val = *(u32*)((u8*)param_1 + 0x84);
    if (val == 0xffffffff) return 1;
    if (*(s32*)((u8*)param_1 + 0x88) >= 0) return 1;
    return ((-val) | val) >> 31;
}

extern "C" void fn_8011EA30(s32 param_1) {
    if (param_1 == 0) {
        return;
    }
    
    s64 time1 = OSGetTime();
    s64 time2 = OSGetTime();
    s64 elapsed = time2 - time1;
    
    u32 clock_speed = *(u32*)0x800000f8 >> 2;
    
    // Divisor = ((constant * (clock_speed >> 2)) >> 32) >> 6
    // Which is: (constant * clock_speed) >> 40
    s64 divisor_calc = 0x10624dd3LL * clock_speed;
    s64 divisor = divisor_calc >> 40;
    
    s64 quotient = elapsed / divisor;
    
    // Convert param to 64-bit and compare
    s64 param_s64 = (s64)(s32)param_1;
    
    if ((quotient ^ 0x8000000000000000LL) < (param_s64 ^ 0x8000000000000000LL)) {
        return;
    }
}

extern "C" NaviGXRenderModeObj GXNtsc480Int;
extern "C" void* OSGetArenaHi(void);
extern "C" void JUTExternalFB_construct(void* param_1, u32 param_2, u16 param_3, u32 param_4, u32 param_5);
extern "C" void JUTDirectPrint_changeFrameBuffer(u32 print, u32 framebuffer, u16 width, u16 height);
extern "C" void fn_801CBEE8(void*);
extern "C" void fn_801CC840(u32);
extern "C" void fn_801CC8B4(u32);
extern "C" void fn_801CC710(void);
extern "C" u32 fn_801CC930(void);
// JUTException::createFB: makes a framebuffer for the crash screen when the game has none. Takes the memory at the top
// of the arena, with the JUTExternalFB header just below the pixels, points the direct printer and the video interface
// at it, and waits three retraces for it to be on screen.
extern "C" void JUTException_createFB(u8* self) {
    NaviGXRenderModeObj* renderMode = &GXNtsc480Int;
    u32 arenaHi = (u32)OSGetArenaHi();
    u32 size = (u16)((GXNtsc480Int.fbWidth + 15) & 0xFFF0) * GXNtsc480Int.xfbHeight * 2; // 2 bytes per pixel
    u32 framebuffer = (arenaHi - size) & ~0x1F;
    u32 externalFB = (framebuffer - sizeof(NaviJUTExternalFB)) & ~0x1F;
    if (externalFB != 0) {
        JUTExternalFB_construct((void*)externalFB, (u32)renderMode, NAVI_GX_GM_1_7, framebuffer, size);
    }
    JUTDirectPrint_changeFrameBuffer((u32)((NaviJUTException*)self)->directPrint, framebuffer, renderMode->fbWidth, renderMode->efbHeight);
    fn_801CBEE8(renderMode); // VIConfigure
    fn_801CC840(framebuffer); // VISetNextFrameBuffer
    fn_801CC8B4(FALSE); // VISetBlack
    fn_801CC710(); // VIFlush
    fn_801CC710();
    for (s32 i = 0; i < 3; i++) {
        u32 retraceCount = fn_801CC930(); // VIGetRetraceCount
        while (retraceCount == fn_801CC930()) {
        }
    }
    ((NaviJUTException*)self)->frameMemory = (NaviJUTExternalFB*)externalFB;
}

extern "C" u32 fn_8011EBB4(u32 param_1) {
    u32 old = JUTException_sPreUserCallback;
    JUTException_sPreUserCallback = param_1;
    return old;
}

extern u32 JUTException_sPostUserCallback;
extern "C" u32 fn_8011EBC4(u32 param_1) {
    u32 old = JUTException_sPostUserCallback;
    JUTException_sPostUserCallback = param_1;
    return old;
}

extern "C" void fn_8011EBD4(void* param_1) {
    if (param_1 != nullptr) {
        void* current = lbl_802C6170;
        
        while (current != nullptr) {
            void* first_ptr = *(void**)current;
            void* val = *(void**)first_ptr;
            if (fn_801E6578(param_1, val) == nullptr) {
                return;
            }
            current = *(void**)((u8*)current + 12);
        }
        
        void* new_node = fn_8015A90C(0x14);
        if (new_node != nullptr) {
            fn_80166B58((u8*)new_node + 4, new_node);
            *(void**)new_node = param_1;
            JSUPtrList_append((void**)&lbl_802C6170, (u8*)new_node + 4);
        }
    }
}

extern "C" char lbl_802FDD58[4];
extern "C" void fn_801E6768(void*, char*);
extern "C" void fn_801E66C0(void*, char*);
extern "C" u8 fn_8011ED50(void*, u32, s32, u32, u32, u32, u32, u32, u8);
extern "C" BOOL fn_8011EC68(void* param_1, u32 param_2, s32 param_3, QueryOutU32 param_4, QueryOutU32 param_5, QueryOutBuf param_6, u32 param_7, u32 param_8, u8 param_9) {
    char buf[0x50];
    if (param_1) {
        fn_801E6768(buf, (char*)param_1);
        fn_801E66C0(buf, lbl_802FDD58);
        if (fn_8011ED50(buf, param_2, param_3, (u32)param_4, (u32)param_5, (u32)param_6, param_7, param_8, param_9) == 1) {
            return 1;
        }
    } else if (lbl_802C6170[0]) {
        if (fn_8011ED50(*(void**)(*(void**)lbl_802C6170[0]), param_2, -1, (u32)param_4, (u32)param_5, (u32)param_6, param_7, param_8, param_9) == 1) {
            return 1;
        }
    }
    return 0;
}

extern "C" void fn_8012413C(void*);
extern "C" void fn_80124160(void*, int);
extern "C" bool fn_801241A4(void*, void*);
extern "C" void fn_8012424C(void*);
extern "C" int fn_801242AC(void*, char*, int);
extern "C" u32 fn_801E6878(const char*, char**, int);
extern const char lbl_80290710[];
extern "C" u8 fn_8011ED50(void* file, u32 address, s32 section, u32 start, u32 size, u32 buffer, u32 limit, u32 flags, u8 first) {
    u32 capacity = limit;
    u8 header = first;
    u8 stream[0x878];
    char line[512];
    char title[16];
    if (!file) return false;
    fn_8012413C(stream);
    int index = 0;
    if (!fn_801241A4(stream, file)) {
        fn_80124160(stream, -1);
        return false;
    }
    u8 found = false;
    for (;;) {
        u8 valid = false;
        ++index;
        for (;;) {
            if (fn_801242AC(stream, line, 512) < 0) break;
            if (line[0] != '.') continue;
            char* p = line + 1;
            char* dst = title;
            int i = 0;
            while (*p) {
                *dst = *p;
                if (*p == ' ' || i == 15) break;
                ++dst;
                ++i;
                ++p;
            }
            title[i] = 0;
            if (!*p) break;
            if (p[1] == 's' && p[2] == 'e' && p[3] == 'c' && p[4] == 't') {
                valid = true;
                break;
            }
        }
        if (!valid) break;
        if (section < 0 || section == index) {
            int len;
            for (;;) {
                len = fn_801242AC(stream, line, 512);
                if (len <= 4) break;
                if (len < 28 || line[28] != '4') continue;
                u32 addr = ((line[18] - '0') << 28) | fn_801E6878(line + 19, 0, 16);
                u32 bytes = fn_801E6878(line + 11, 0, 16);
                if (addr > address || address >= addr + bytes) continue;
                if (start) *(u32*)start = addr;
                if (size) *(u32*)size = bytes;
                if (buffer) {
                    char* src = line + 30;
                    char* dst = (char*)buffer;
                    u32 n = 0;
                    while (n < capacity - 1) {
                        u8 c = *src;
                        if (c < 32U && c != 9U) break;
                        if ((c == ' ' || c == 9U) && n) {
                            if (dst[-1] != ' ') {
                                *dst++ = ' ';
                                ++n;
                            }
                        } else {
                            *dst++ = c;
                            ++n;
                        }
                        ++src;
                    }
                    if (n && dst[-1] == ' ') --dst;
                    *dst = 0;
                    if ((u8)flags) {
                        if (header) fn_80123628(lbl_802FF304, lbl_802FDD40);
                        fn_8012359C(lbl_802FF304, lbl_80290710, address, title, addr, bytes, (char*)buffer);
                        header = false;
                    }
                }
                found = true;
                break;
            }
            if (section >= 0 && section == index) {
                if ((u8)flags && header) fn_80123628(lbl_802FF304, lbl_802FDD40);
                break;
            }
        }
    }
    fn_8012424C(stream);
    fn_80124160(stream, -1);
    return found != 0;
}

extern "C" void fn_8011F094(void* param_1, void* param_2)
{
    if (param_1 != nullptr && param_2 != nullptr) {
        if (fn_80122FC0(param_2, 0x32) != 0) {
            lbl_802FF2FC = param_1;
            lbl_802FF300 = param_2;
            lbl_802FF304 = fn_80122DA8(0x32, param_1, param_2);
            fn_80123D7C(lbl_802FF360, lbl_802FF304);
            void* obj = lbl_802FF304;
            f32 a = lbl_8030156C;
            f32 b = lbl_80301570;
            *(f32*)((u8*)obj + 0x50) = a;
            *(f32*)((u8*)obj + 0x54) = b;
            obj = lbl_802FF304;
            *(u32*)((u8*)obj + 0x40) = 0xf;
            *(u32*)((u8*)obj + 0x44) = 0x1a;
            obj = lbl_802FF304;
            *(u32*)((u8*)obj + 0x48) = 0x17;
            if (*(u32*)((u8*)obj + 0x48) > *(u32*)((u8*)obj + 0x24)) {
                *(u32*)((u8*)obj + 0x48) = *(u32*)((u8*)obj + 0x24);
            }
            obj = lbl_802FF304;
            *(u8*)((u8*)obj + 0x68) = 1;
            obj = lbl_802FF304;
            *(u32*)((u8*)obj + 0x58) = 3;
        }
    }
}

extern "C" void JUTExternalFB_construct(void* param_1, u32 param_2, u16 param_3, u32 param_4, u32 param_5) {
    *(u32*)param_1 = param_2;
    *(u32*)((u8*)param_1 + 4) = param_5;
    *(u16*)((u8*)param_1 + 12) = 1;
    *(u16*)((u8*)param_1 + 14) = param_3;
    *(u8*)((u8*)param_1 + 16) = 0;
}

extern "C" void* fn_8011F194(void* param_1, s16 param_2) {
    if (param_1 != nullptr) {
        *(void**)param_1 = (void*)JUTException_vtable;
        fn_8015D29C(param_1, 0);
        if (param_2 > 0) {
            fn_8015AB1C(param_1);
        }
    }
    return param_1;
}
