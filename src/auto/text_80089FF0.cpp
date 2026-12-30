#include "dolphin/os.h"
#include "dolphin/base/PPCArch.h"
#include "JSystem/JSupport/JSUList.h"
#include "JSystem/JUtility/JUTException.h"
#include "JSystem/JUtility/JUTConsole.h"
#include "JSystem/JUtility/JUTDirectPrint.h"
#include "JSystem/JUtility/JUTExternalFB.h"
#include "JSystem/JUtility/JUTDirectFile.h"
#include "stdlib.h"
#include "dolphin/pad.h"
// Code of main that had no source file yet.
// split_file divides it into the game's real files (file_status shows its range).

extern "C" JUTConsole* JUTException_sConsole;
extern "C" char lbl_8045E934[];
typedef u8 NewLineFlag;
typedef u32* MapOut;
typedef char* MapLine;
extern "C" BOOL JUTException_queryMapAddress(char* param_1, u32 param_2, s32 param_3, MapOut param_4, MapOut param_5, MapLine param_6, u32 param_7, u32 param_8, NewLineFlag param_9);
extern JSUPtrList lbl_8052E894;
extern "C" u8 lbl_804BA1D0[];
extern "C" void fn_8008A220(u16 param_1, OSContext* param_2, u32 param_3, u32 param_4);
extern "C" void fn_8008A4C4(unsigned int param_1);
extern "C" unsigned int lbl_8053A904;
extern "C" unsigned int lbl_8053A908;
extern "C" JUTException* lbl_8053A900;
extern "C" void* __nw__FUlP7JKRHeapi(size_t size, JKRHeap* heap, int align);
extern "C" void __ct__9JKRThreadFUlii(JKRThread* this_, u32 stackSize, int msgCount, int threadPriority);
extern "C" u32 lbl_8053A918;
extern "C" u32 JUTException_savedFPSCR;
extern "C" u8 lbl_804BA1B0[];
extern "C" OSMessageQueue lbl_80499390;
extern "C" void JUTException_waitTime(s32 param_1);
// The string literals of JUTException, pooled one after the other.
extern char JUTException_messages[];
// Offsets of those strings from JUTException_messages.
enum ExceptionMessageOffset {
    MSG_FLOAT_NAN = 0xd4,           // "F%02d: Nan      "
    MSG_FLOAT_SIGNED_INF = 0xe8,    // "F%02d:+Inf     " (the original prints + for a set sign bit)
    MSG_FLOAT_UNSIGNED_INF = 0xf8,  // "F%02d:-Inf     "
    MSG_FLOAT_ZERO = 0x108,         // "F%02d: 0.0      "
    MSG_FLOAT_VALUE = 0x11c,        // "F%02d:%+.3E"
    MSG_FPR_HEADER = 0x128,         // "---- FPR\n"
    MSG_TRACE_HEADER = 0x150,       // "---- TRACE\n"
    MSG_TRACE_COLUMNS = 0x178,      // "Address:   BackChain   LR save\n"
    MSG_TRACE_SUPPRESSED = 0x198,   // "Suppress trace.\n"
    MSG_TRACE_ENTRY = 0x1ac,        // "%08X:  %08X    %08X\n"
    MSG_CONTEXT_EXCEPTION = 0x1c4,  // "CONTEXT:%08XH  (%s EXCEPTION)\n"
    MSG_CONTEXT = 0x1e4,            // "CONTEXT:%08XH\n"
    MSG_FPE_INVALID_OP = 0x1f4,     // " FPE: Invalid operation\n"
    MSG_FPE_INF_MINUS_INF = 0x210,  // " Infinity - Infinity\n"
    MSG_FPE_INF_DIV_INF = 0x228,    // " Infinity / Infinity\n"
    MSG_FPE_INF_TIMES_ZERO = 0x240, // " Infinity * 0\n"
    MSG_FPE_INVALID_COMPARE = 0x250, // " Invalid compare\n"
    MSG_FPE_SOFTWARE = 0x264,       // " Software request\n"
    MSG_FPE_INVALID_SQRT = 0x278,   // " Invalid square root\n"
    MSG_FPE_INVALID_CONVERT = 0x290, // " Invalid integer convert\n"
    MSG_FPE_OVERFLOW = 0x2ac,       // " FPE: Overflow\n"
    MSG_FPE_UNDERFLOW = 0x2bc,      // " FPE: Underflow\n"
    MSG_FPE_ZERO_DIVIDE = 0x2d0,    // " FPE: Zero division\n"
    MSG_FPE_INEXACT = 0x2e8,        // " FPE: Inexact result\n"
    MSG_SRR = 0x300,                // "SRR0:   %08XH   SRR1:%08XH\n"
    MSG_DSISR_DAR = 0x31c,          // "DSISR:  %08XH   DAR: %08XH\n"
    MSG_GPR_HEADER = 0x338,         // "---- GPR\n"
    MSG_GPR_THREE = 0x360,          // "R%02d:%08XH  R%02d:%08XH  R%02d:%08XH\n"
    MSG_GPR_TWO = 0x388,            // "R%02d:%08XH  R%02d:%08XH\n"
    MSG_MODULE_SECTION = 0x3a4,     // "%s %s:%x section:%d\n"
    MSG_GPRMAP_HEADER = 0x3bc,      // "---- GPRMAP\n"
    MSG_GPRMAP_REGISTER = 0x3e8,    // "R%02d: %08XH"
    MSG_NO_INFORMATION = 0x3f8,     // "  no information\n"
    MSG_GPRMAP_NONE = 0x40c,        // "  no register which seem to address.\n"
    MSG_SRR0MAP_HEADER = 0x434,     // "---- SRR0MAP\n"
    MSG_SRR0MAP_ADDRESS = 0x460,    // "SRR0: %08XH"
    MSG_MSR_FPSCR = 0x46c,          // " MSR:%08XH\t FPSCR:%08XH\n"
    MSG_EXCEPTION_OCCURRED = 0x488, // "******** EXCEPTION OCCURRED! ********\nFrameMemory:%XH\n"
    MSG_USER_HALT = 0x4c0,          // "******** USER HALT ********\nFrameMemory:%XH\n"
    MSG_SEPARATOR = 0x4f0           // "--------------------------------\n"
};
extern "C" char lbl_8053B868;
static inline bool findModuleAddress(const u32 addr, u32* id, u32* index, u32* offset, char** name)
{
    u32 size;
    if (addr == 0) return false;
    for (u32* module = *(u32**)0x800030c8; module; module = (u32*)module[1]) {
        u32* section = (u32*)module[4];
        u32 count = module[3];
        for (u32 i = 0; i < count; section += 2, i++) {
            size = section[1];
            if (size) {
                u32 start = section[0] & ~1;
                if (start <= addr && addr < start + size) {
                    if (id) *id = module[0];
                    if (index) *index = i;
                    if (offset) *offset = addr - start;
                    if (name) *name = (char*)module[5];
                    return true;
                }
            }
        }
    }
    return false;
}
static inline void copyModuleName(u8* src, u8* dst, int length)
{
    u8* p = src;
    while (*p) {
        if (*p == '\\') src = p;
        p++;
    }
    if (*src == '\\') src++;
    int n = 0;
    while (*src && n < length) {
        if (*src == '.') break;
        n++;
        *dst++ = *src++;
    }
    *dst = 0;
}
static inline bool showExceptionAddress(u32 addr, char* const base = JUTException_messages)
{
          bool ok;
    NewLineFlag flag = true;
    if (addr < 0x80000000 || addr > 0x82ffffff) {
        ok = false;
    } else {
        char* mapName;
        u32 sectionBase;
        u32 sectionIndex;
        u32 sectionOffset;
        u32 outA, outB;
        char name[0x24];
        char buf[0x100];
        char* zero = &lbl_8053B868;
        bool mapped = findModuleAddress(addr, &sectionBase, &sectionIndex, &sectionOffset, &mapName);
        if (mapped == true) {
            copyModuleName((u8*)mapName, (u8*)name, 0x20);
            JUTException_sConsole->print_f(base + 0x3a4, zero, name, sectionOffset, sectionIndex);
            flag = 0;
        }
        if (lbl_8052E894.getFirstLink()) {
            BOOL result;
            if (mapped == true)
                result = JUTException_queryMapAddress(name, sectionOffset, sectionIndex, (MapOut)&outA, (MapOut)&outB, (MapLine)buf, 0x100, 1, flag);
            else
                result = JUTException_queryMapAddress(0, addr, -1, (MapOut)&outA, (MapOut)&outB, (MapLine)buf, 0x100, 1, flag);
            if ((u8)result == 1) return true;
        }
        ok = false;
    }
    return ok;
}

static int fpKind(f32 value)
{
    u32 bits = *(u32*)&value;
    s32 exp = bits & 0x7f800000;
    s32 expMax = 0x7f800000;
    int kind;
    switch (exp) {
    case 0x7f800000:
        if (bits & 0x7fffff) kind = 1;
        else kind = 2;
        break;
    case 0:
        if (bits & 0x7fffff) kind = 5;
        else kind = 3;
        break;
    default:
        kind = 4;
        break;
    }
    return kind;
}

static void showFloat(f32 value, int col)
{
    int kind = fpKind(value);
    if (kind == 1) {
        JUTException_sConsole->print_f(JUTException_messages + 0xd4, col);
    } else {
        kind = fpKind(value);
        if (kind == 2) {
            u8 sign = *(u8*)&value;
            if (sign & 0x80) {
                JUTException_sConsole->print_f(JUTException_messages + 0xe8, col);
            } else {
                JUTException_sConsole->print_f(JUTException_messages + 0xf8, col);
            }
        } else if (value == 0.0f) {
            JUTException_sConsole->print_f(JUTException_messages + 0x108, col);
        } else {
            JUTException_sConsole->print_f(JUTException_messages + 0x11c, col, value);
        }
    }
}
static void showFloatAt(char* fmt, f32 value, int col)
{
    int kind = fpKind(value);
    if (kind == 1) {
        JUTException_sConsole->print_f(fmt + 0xd4, col);
    } else {
        kind = fpKind(value);
        if (kind == 2) {
            u8 sign = *(u8*)&value;
            if (sign & 0x80) {
                JUTException_sConsole->print_f(fmt + 0xe8, col);
            } else {
                JUTException_sConsole->print_f(fmt + 0xf8, col);
            }
        } else if (value == 0.0f) {
            JUTException_sConsole->print_f(fmt + 0x108, col);
        } else {
            JUTException_sConsole->print_f(fmt + 0x11c, col, value);
        }
    }
}
extern "C" void* __nw__FUlP7JKRHeapi(size_t size, JKRHeap* heap, int align);
extern void* lbl_80499414[];
extern "C" void __ct__9JKRThreadFUlii(JKRThread* this_, u32 stackSize, int msgCount, int threadPriority);
JUTException* JUTException::create(JUTDirectPrint* directPrint)
{
    extern void* lbl_80499414[];

    if (lbl_8053A900 == nullptr) {
        JUTException* manager = (JUTException*)__nw__FUlP7JKRHeapi(sizeof(JUTException), JKRGetSystemHeap(), 0);
        if (manager != nullptr) {
            __ct__9JKRThreadFUlii(manager, 0x4000, 0x10, 0);
            *(void**)manager = lbl_80499414;
            manager->mDirectPrint = directPrint;

            OSSetErrorHandler(OS_ERROR_DSI, (OSErrorHandler)fn_8008A220);
            OSSetErrorHandler(OS_ERROR_ISI, (OSErrorHandler)fn_8008A220);
            OSSetErrorHandler(OS_ERROR_PROGRAM, (OSErrorHandler)fn_8008A220);
            OSSetErrorHandler(OS_ERROR_ALIGNMENT, (OSErrorHandler)fn_8008A220);
            OSSetErrorHandler(OS_ERROR_PROTECTION, (OSErrorHandler)fn_8008A220);
            fn_8008A4C4(0);

            lbl_8053A904 = 0;
            lbl_8053A908 = 0;
            manager->mGamePad = nullptr;
            manager->mPadPort = JUTGamePad::Port_Invalid;
            manager->mPrintWaitTime0 = 10;
            manager->mPrintWaitTime1 = 10;
            manager->mTraceSuppress = 0xffffffff;
            manager->_98 = 0;
            manager->mPrintFlags = EXPRINTFLAG_All;
        }
        lbl_8053A900 = manager;
        lbl_8053A900->resume();
    }
    return lbl_8053A900;
}

extern "C" void fn_8008C390(JUTException* this_);
extern "C" void fn_8008BE24(JUTException* this_, u16 param_1, OSContext* param_2, u32 param_3, u32 param_4);
struct FSAPad {
    u8 _00[0x18];
    u32 _18;
    u32 _1c;
    u8 _20[0x5c];
    s16 _7c;
    u8 _7e[0x1a];
    u8 _98;
    u8 _99[0x17];
};
extern "C" s64 lbl_804993B0[4];
extern "C" void fn_8008CF54(FSAPad* this_, s32 index);
extern "C" void JUTGamePad_checkResetCallback(FSAPad* this_, s64 elapsed);
extern "C" void dtor_8008D028(FSAPad* this_, s16 freeFlag);
extern "C" u32 JUTGamePad_read(void);
extern "C" BOOL fn_8008B8B4(JUTException* this_, u32* param_1, u32* param_2);
extern "C" void fn_8008A100(JUTException* this_)
{
    extern JUTException* lbl_8053A900;
    extern void* lbl_80539D90;

    PPCMtmsr(PPCMfmsr() & ~0x900);
    OSInitMessageQueue(&lbl_80499390, &lbl_80539D90, 1);
    while (true)
    {
        OSMessage message;
        OSReceiveMessage(&lbl_80499390, &message, 1);
        VISetPreRetraceCallback(0);
        VISetPostRetraceCallback(0);
        JUTErrorHandler callback = *(JUTErrorHandler*)message;
        u16 error = *(u16*)((u8*)message + 4);
        OSContext* context = *(OSContext**)((u8*)message + 8);
        u32 dsisr = *(u32*)((u8*)message + 0xc);
        u32 dar = *(u32*)((u8*)message + 0x10);

        if (error < OS_ERROR_MAX)
        {
            this_->mStackPointer = context->gpr[1];
        }

        this_->mFrameMemory = (JUTExternalFB*)VIGetCurrentFrameBuffer();
        if (this_->mFrameMemory == 0)
        {
            fn_8008C390(lbl_8053A900);
        }
        lbl_8053A900->mDirectPrint->changeFrameBuffer(this_->mFrameMemory);

        if (callback)
        {
            callback(error, context, dsisr, dar);
        }

        OSDisableInterrupts();

        this_->mFrameMemory = (JUTExternalFB*)VIGetCurrentFrameBuffer();
        lbl_8053A900->mDirectPrint->changeFrameBuffer(this_->mFrameMemory);
        fn_8008BE24(lbl_8053A900, error, context, dsisr, dar);
    }
}

extern "C" void fn_8008A220(u16 param_1, OSContext* param_2, u32 param_3, u32 param_4)
{
    lbl_8053A918 = PPCMfmsr();
    JUTException_savedFPSCR = *(u32*)((u8*)param_2 + 0x194);
    OSFillFPUContext(param_2);
    OSSetErrorHandler(param_1, 0);
    if (param_1 == 0xf) {
        OSProtectRange(0, 0, 0, 3);
        OSProtectRange(1, 0, 0, 3);
        OSProtectRange(2, 0, 0, 3);
        OSProtectRange(3, 0, 0, 3);
    }
    u8* msg = lbl_804BA1B0;
    *(u32*)(msg + 0) = lbl_8053A904;
    *(u16*)(msg + 4) = param_1;
    *(u32*)(msg + 8) = (u32)param_2;
    *(u32*)(msg + 12) = param_3;
    *(u32*)(msg + 16) = param_4;
    OSSendMessage(&lbl_80499390, msg, 1);
    OSEnableScheduler();
    OSYieldThread();
}

void JUTException::panic_f(const char* file, int line, const char* fmt, ...)
{
    va_list vl;
    va_start(vl, fmt);
    char buf[256];
    vsnprintf(buf, sizeof(buf) - 1, fmt, vl);
    if (lbl_8053A900 == nullptr)
    {
        OSPanic(file, line, buf);
    }
    memcpy(lbl_804BA1D0, OSGetCurrentContext(), sizeof(OSContext));
    lbl_8053A900->mStackPointer = OSGetStackPointer();

    *(u32*)(lbl_804BA1B0 + 0) = lbl_8053A904;
    *(u16*)(lbl_804BA1B0 + 4) = 0xff;
    *(u32*)(lbl_804BA1B0 + 8) = (u32)lbl_804BA1D0;
    *(u32*)(lbl_804BA1B0 + 12) = 0;
    *(u32*)(lbl_804BA1B0 + 16) = 0;

    if (JUTException_sConsole == nullptr || JUTException_sConsole && FLAG_ON(JUTException_sConsole->getOutput(), JUTConsole::OUTPUT_CONSOLE))
    {
        OSReport(lbl_8045E934, buf, file, line);
    }
    if (JUTException_sConsole)
    {
        JUTException_sConsole->print_f(lbl_8045E934, buf, file, line);
    }
    OSSendMessage(&lbl_80499390, lbl_804BA1B0, 1);
    OSSuspendThread(OSGetCurrentThread());
    va_end(vl);
}

extern "C" void fn_8008A4C4(unsigned int param_1)
{
    __OSFpscrEnableBits = param_1;
    if (param_1 != 0) {
        OSSetErrorHandler(OS_ERROR_FPE, (OSErrorHandler)fn_8008A220);
    } else {
        OSSetErrorHandler(OS_ERROR_FPE, 0);
    }
}

extern "C" void fn_8008A50C(JUTException* this_, OSContext* context)
{
    char* fmt = JUTException_messages;
    if (JUTException_sConsole != nullptr) {
        JUTException_sConsole->print(fmt + 0x128);
        for (int i = 0; i < 10; i++) {
            showFloatAt(fmt, (f32)context->fpr[i], i);
            JUTException_sConsole->print(" ");
            showFloatAt(fmt, (f32)context->fpr[i + 11], i + 11);
            JUTException_sConsole->print(" ");
            showFloatAt(fmt, (f32)context->fpr[i + 22], i + 22);
            JUTException_sConsole->print("\n");
        }
        showFloatAt(fmt, (f32)context->fpr[10], 10);
        JUTException_sConsole->print(" ");
        showFloatAt(fmt, (f32)context->fpr[21], 21);
        JUTException_sConsole->print("\n");
    }
}

extern "C" char lbl_8053B868;
extern "C" char lbl_8053B87C;
extern "C" char lbl_8045EC1C[];

static BOOL searchSection(u32 addr, u32* id, u32* index, u32* offset, char** name)
{
    OSModuleInfo* module = *(OSModuleInfo**)0x800030C8;
    for (; module != nullptr; module = module->link.next) {
        OSSectionInfo* section = (OSSectionInfo*)module->sectionInfoOffset;
        u32 i = 0;
        for (u32 n = module->numSections; n != 0; n--) {
            u32 base = OS_SECTIONINFO_OFFSET(section->offset);
            if (section->size != 0 && base <= addr && addr < base + section->size) {
                if (id != nullptr) {
                    *id = module->id;
                }
                if (index != nullptr) {
                    *index = i;
                }
                if (offset != nullptr) {
                    *offset = addr - base;
                }
                if (name != nullptr) {
                    *name = (char*)module->nameOffset;
                }
                return TRUE;
            }
            section++;
            i++;
        }
    }
    return FALSE;
}

static bool searchPartialModule(u32 addr, u32* id, u32* index, u32* offset, char** name)
{
    if (addr == 0) {
        return false;
    }
    OSModuleInfo* module = *(OSModuleInfo**)0x800030C8;
    for (; module != nullptr; module = module->link.next) {
        OSSectionInfo* section = (OSSectionInfo*)module->sectionInfoOffset;
        for (u32 i = 0; i < module->numSections; section++, i++) {
            if (section->size != 0) {
                u32 base = OS_SECTIONINFO_OFFSET(section->offset);
                if (base <= addr && addr < base + section->size) {
                    if (id != nullptr) {
                        *id = module->id;
                    }
                    if (index != nullptr) {
                        *index = i;
                    }
                    if (offset != nullptr) {
                        *offset = addr - base;
                    }
                    if (name != nullptr) {
                        *name = (char*)module->nameOffset;
                    }
                    return true;
                }
            }
        }
    }
    return false;
}

static inline void searchNamePart(u8* src, u8* dst, int length)
{
    for (u8* p = src; *p; p++) {
        if (*p == '\\') src = p;
    }
    if (*src == '\\') src++;
    for (int i = 0; *src != 0 && i < length;) {
        if (*src == '.') break;
        *dst++ = *src++;
        i++;
    }
    *dst = '\0';
}

extern "C" BOOL JUTException_printAddressInfo(JUTException* this_, u32 param_1, NewLineFlag param_2);
extern "C" JUTConsole* JUTException_sConsole;
extern "C" void fn_8008AC7C(JUTException* this_, OSContext* context)
{
    char* base = JUTException_messages;
    if (!JUTException_sConsole)
    {
        return;
    }

    u32 i;

    JUTException_sConsole->print(base + 0x150);
    u32* stackPointer = (u32*)this_->mStackPointer;
    JUTException_sConsole->print_f(base + 0x178);

    for (i = 0; (stackPointer != nullptr) && (stackPointer != (u32*)0xFFFFFFFF) && (i++ < 0x10);)
    {
        if (i > this_->mTraceSuppress)
        {
            JUTException_sConsole->print(base + 0x198);
            return;
        }

        JUTException_sConsole->print_f(base + 0x1ac, stackPointer, stackPointer[0], stackPointer[1]);
        JUTException_printAddressInfo(this_, stackPointer[1], false);
        JUTConsoleManager::sManager->drawDirect(true);
        JUTException_waitTime(this_->mPrintWaitTime1);
        stackPointer = (u32*)stackPointer[0];
    }
}

extern "C" char JUTException_msgSNaN;
extern "C" char JUTException_msgZeroDivZero;
extern "C" const char* JUTException_errorNames[];
// Print the exception cause, enabled floating-point faults and saved processor registers.
extern "C" void JUTException_printErrorInfo(JUTException* exception, u16 error, OSContext* context, u32 dsisr, u32 dar)
{
    char* messages = JUTException_messages;

    if (JUTException_sConsole != nullptr) {
        if (error < OS_ERROR_MAX) {
            JUTException_sConsole->print_f(messages + MSG_CONTEXT_EXCEPTION, (u32)context, JUTException_errorNames[error]);
        } else {
            JUTException_sConsole->print_f(messages + MSG_CONTEXT);
        }
        if (error == OS_ERROR_FPE) {
            u32 enabledExceptions = JUTException_savedFPSCR & (((JUTException_savedFPSCR & 0xf8) << 22) | 0x1f80700);
            if (enabledExceptions & FPSCR_VX) {
                JUTException_sConsole->print_f(messages + MSG_FPE_INVALID_OP);
                if (JUTException_savedFPSCR & FPSCR_VXSNAN) {
                    JUTException_sConsole->print_f((const char*)&JUTException_msgSNaN);
                }
                if (JUTException_savedFPSCR & FPSCR_VXISI) {
                    JUTException_sConsole->print_f(messages + MSG_FPE_INF_MINUS_INF);
                }
                if (JUTException_savedFPSCR & FPSCR_VXIDI) {
                    JUTException_sConsole->print_f(messages + MSG_FPE_INF_DIV_INF);
                }
                if (JUTException_savedFPSCR & FPSCR_VXZDZ) {
                    JUTException_sConsole->print_f((const char*)&JUTException_msgZeroDivZero);
                }
                if (JUTException_savedFPSCR & FPSCR_VXIMZ) {
                    JUTException_sConsole->print_f(messages + MSG_FPE_INF_TIMES_ZERO);
                }
                if (JUTException_savedFPSCR & FPSCR_VXVC) {
                    JUTException_sConsole->print_f(messages + MSG_FPE_INVALID_COMPARE);
                }
                if (JUTException_savedFPSCR & FPSCR_VXSOFT) {
                    JUTException_sConsole->print_f(messages + MSG_FPE_SOFTWARE);
                }
                if (JUTException_savedFPSCR & FPSCR_VXSQRT) {
                    JUTException_sConsole->print_f(messages + MSG_FPE_INVALID_SQRT);
                }
                if (JUTException_savedFPSCR & FPSCR_VXCVI) {
                    JUTException_sConsole->print_f(messages + MSG_FPE_INVALID_CONVERT);
                }
            }
            if (enabledExceptions & FPSCR_OX) {
                JUTException_sConsole->print_f(messages + MSG_FPE_OVERFLOW);
            }
            if (enabledExceptions & FPSCR_UX) {
                JUTException_sConsole->print_f(messages + MSG_FPE_UNDERFLOW);
            }
            if (enabledExceptions & FPSCR_ZX) {
                JUTException_sConsole->print_f(messages + MSG_FPE_ZERO_DIVIDE);
            }
            if (enabledExceptions & FPSCR_XX) {
                JUTException_sConsole->print_f(messages + MSG_FPE_INEXACT);
            }
        }
        JUTException_sConsole->print_f(messages + MSG_SRR, context->srr0, context->srr1);
        JUTException_sConsole->print_f(messages + MSG_DSISR_DAR, dsisr, dar);
    }
}

extern "C" BOOL JUTException_printAddressInfo(JUTException* exception, u32 address, NewLineFlag startNewLine)
{
    // Print the module location and look up the address in the available map files.
    if (address < 0x80000000 || address > 0x82FFFFFF) {
        return 0;
    }
    char* modulePath;
    u32 moduleId;
    u32 sectionIndex;
    u32 sectionOffset;
    u32 symbolAddress;
    u32 symbolSize;
    char moduleName[0x24];
    char mapLine[0x100];
    const char* prefix = (const char*)&lbl_8053B868;
    if (startNewLine == false) prefix = (const char*)&lbl_8053B87C;
    bool inModule = searchPartialModule(address, &moduleId, &sectionIndex, &sectionOffset, &modulePath);
    if (inModule == true) {
        searchNamePart((u8*)modulePath, (u8*)moduleName, 32);
        JUTException_sConsole->print_f(lbl_8045EC1C, prefix, moduleName, sectionOffset, sectionIndex);
        startNewLine = false;
    }
    if (lbl_8052E894.getFirstLink() != nullptr) {
        u32 mapResult;
        if (inModule == true) {
            mapResult = JUTException_queryMapAddress(moduleName, sectionOffset, sectionIndex, (MapOut)&symbolAddress, (MapOut)&symbolSize, (MapLine)mapLine, 0x100, 1, startNewLine);
        } else {
            mapResult = JUTException_queryMapAddress(nullptr, address, -1, (MapOut)&symbolAddress, (MapOut)&symbolSize, (MapLine)mapLine, 0x100, 1, startNewLine);
        }
        if ((u8)mapResult == true) {
            return 1;
        }
    }
    return 0;
}

static inline bool showMapInfo2(u32 addr, char* const base)
{
    NewLineFlag flag = true;
    if (addr < 0x80000000 || addr > 0x82ffffff) {
        return false;
    }
    char* mapName;
    u32 sectionBase;
    u32 sectionIndex;
    u32 sectionOffset;
    u32 outA, outB;
    char name[0x24];
    char buf[0x100];
    char* prefix = &lbl_8053B868;
    bool mapped = findModuleAddress(addr, &sectionBase, &sectionIndex, &sectionOffset, &mapName);
    if (mapped == true) {
        u8* dst = (u8*)name;
        u8* src = (u8*)mapName;
        u8* p;
        int n;
        for (p = src; *p; p++) {
            if (*p == '\\') src = p;
        }
        if (*src == '\\') src++;
        for (n = 0; *src != 0 && n < 0x20;) {
            if (*src == '.') break;
            *dst++ = *src++;
            n++;
        }
        *dst = '\0';
        JUTException_sConsole->print_f(base + 0x3a4, prefix, name, sectionOffset, sectionIndex);
        flag = false;
    }
    if (lbl_8052E894.getFirstLink() != nullptr) {
        BOOL result;
        if (mapped == true) {
            result = JUTException_queryMapAddress(name, sectionOffset, sectionIndex, &outA, &outB, buf, 0x100, 1, flag);
        } else {
            result = JUTException_queryMapAddress(nullptr, addr, -1, &outA, &outB, buf, 0x100, 1, flag);
        }
        if ((u8)result == true) {
            return true;
        }
    }
    return false;
}

#pragma opt_loop_invariants off
// Lists the general-purpose registers that hold what looks like an address, with the map-file symbol for each.
extern "C" void JUTException_showGPRMap(JUTException* exception, u32* gpr)
{
    char* messages = JUTException_messages;
    if (JUTException_sConsole != nullptr) {
        bool found = false;
        JUTException_sConsole->print(messages + MSG_GPRMAP_HEADER);
        for (int i = 0; i < 0x1f; i++) {
            u32 addr = gpr[i];
            if (addr >= 0x80000000 && addr <= 0x82ffffff) {
                found = true;
                JUTException_sConsole->print_f(messages + MSG_GPRMAP_REGISTER, i, addr);
                if (!showMapInfo2(addr, messages)) JUTException_sConsole->print(messages + MSG_NO_INFORMATION);
                JUTConsoleManager::sManager->drawDirect(true);
                JUTException_waitTime(exception->mPrintWaitTime1);
            }
        }
        if (!found) JUTException_sConsole->print(messages + MSG_GPRMAP_NONE);
    }
}
#pragma opt_loop_invariants reset
extern "C" void fn_8008A50C(JUTException* this_, OSContext* context);
static BOOL FindModuleSection(u32 addr, u32* moduleId, s32* sectionIndex, u32* sectionOffset, char** mapName);
extern "C" void fn_8008B508(JUTException* exception, JUTException::EInfoPage page, u16 error, OSContext* context, u32 dsisr, u32 dar)
{
    // JUTException::printDebugInfo: prints one page of the crash report (registers, floats, stack trace or map lookups).
    char* messages = JUTException_messages;

    switch (page)
    {
    case JUTException::INFOPAGE_GPR:
        if (JUTException_sConsole == nullptr)
        {
            return;
        }
        JUTException_sConsole->print(messages + MSG_GPR_HEADER);
        for (s32 i = 0; i < 10; i++)
        {
            JUTException_sConsole->print_f(messages + MSG_GPR_THREE, i, context->gpr[i], i + 11, context->gpr[i + 11], i + 22, context->gpr[i + 22]);
        }
        JUTException_sConsole->print_f(messages + MSG_GPR_TWO, 10, context->gpr[10], 21, context->gpr[21]);
        return;
    case JUTException::INFOPAGE_Float:
        fn_8008A50C(exception, context);
        if (JUTException_sConsole != nullptr)
        {
            JUTException_sConsole->print_f(messages + MSG_MSR_FPSCR, lbl_8053A918, JUTException_savedFPSCR);
        }
        return;
    case JUTException::INFOPAGE_Stack:
        fn_8008AC7C(exception, context);
        return;
    case JUTException::INFOPAGE_GPRMap:
        JUTException_showGPRMap(exception, (u32*)context);
        return;
    case JUTException::INFOPAGE_SRR0Map: {
        if (JUTException_sConsole == nullptr)
        {
            return;
        }
        JUTException_sConsole->print(messages + MSG_SRR0MAP_HEADER);
        u32 address = context->srr0;
        if (address < 0x80000000) return;
        if (address > 0x82ffffff) return;
        JUTException_sConsole->print_f(messages + MSG_SRR0MAP_ADDRESS, address);

        if (!showExceptionAddress(address, messages)) {
            JUTException_sConsole->print(messages + MSG_NO_INFORMATION);
        }
        JUTConsoleManager::sManager->drawDirect(true);
        return;
    }
    default: return;
    }
}

extern "C" BOOL fn_8008B8B4(JUTException* exception, u32* trigger, u32* held)
{
    // Poll the exception screen controls and time the reset combination on each port.
    BOOL result = FALSE;
    s64 start = OSGetTime();
    s64 ms;
    do {
        ms = (OSGetTime() - start) / ((*(u32*)0x800000F8 / 4) / 1000);
    } while (ms < 50);

    if ((u32)exception->mGamePad == 0xFFFFFFFF) {
        FSAPad pad0;
        FSAPad pad1;
        FSAPad pad2;
        FSAPad pad3;
        fn_8008CF54(&pad0, 0);
        fn_8008CF54(&pad1, 1);
        fn_8008CF54(&pad2, 2);
        fn_8008CF54(&pad3, 3);
        JUTGamePad_read();

        bool resetHeld = false;
        if (pad0._7c != JUTGamePad::Port_Invalid && pad0._98 != 0) {
            resetHeld = true;
        }
        s64 resetStart0 = resetHeld ? (lbl_804993B0[0] != 0 ? lbl_804993B0[0] : OSGetTime()) : 0;
        lbl_804993B0[0] = resetStart0;

        resetHeld = false;
        if (pad1._7c != JUTGamePad::Port_Invalid && pad1._98 != 0) {
            resetHeld = true;
        }
        s64 resetStart1 = resetHeld ? (lbl_804993B0[1] != 0 ? lbl_804993B0[1] : OSGetTime()) : 0;
        lbl_804993B0[1] = resetStart1;

        resetHeld = false;
        if (pad2._7c != JUTGamePad::Port_Invalid && pad2._98 != 0) {
            resetHeld = true;
        }
        s64 resetStart2 = resetHeld ? (lbl_804993B0[2] != 0 ? lbl_804993B0[2] : OSGetTime()) : 0;
        lbl_804993B0[2] = resetStart2;

        resetHeld = false;
        if (pad3._7c != JUTGamePad::Port_Invalid && pad3._98 != 0) {
            resetHeld = true;
        }
        s64 resetStart3 = resetHeld ? (lbl_804993B0[3] != 0 ? lbl_804993B0[3] : OSGetTime()) : 0;
        lbl_804993B0[3] = resetStart3;

        s64 heldTicks0 = lbl_804993B0[0] != 0 ? OSGetTime() - lbl_804993B0[0] : 0;
        s64 heldTicks1 = lbl_804993B0[1] != 0 ? OSGetTime() - lbl_804993B0[1] : 0;
        s64 heldTicks2 = lbl_804993B0[2] != 0 ? OSGetTime() - lbl_804993B0[2] : 0;
        s64 heldTicks3 = lbl_804993B0[3] != 0 ? OSGetTime() - lbl_804993B0[3] : 0;
        JUTGamePad_checkResetCallback(&pad0, heldTicks0);
        JUTGamePad_checkResetCallback(&pad1, heldTicks1);
        JUTGamePad_checkResetCallback(&pad2, heldTicks2);
        JUTGamePad_checkResetCallback(&pad3, heldTicks3);

        if (trigger != nullptr) {
            *trigger = pad0._1c | pad1._1c | pad2._1c | pad3._1c;
        }
        if (held != nullptr) {
            *held = pad0._18 | pad1._18 | pad2._18 | pad3._18;
        }
        result = TRUE;
        dtor_8008D028(&pad3, -1);
        dtor_8008D028(&pad2, -1);
        dtor_8008D028(&pad1, -1);
        dtor_8008D028(&pad0, -1);
    } else if (exception->mPadPort >= 0) {
        FSAPad pad;
        fn_8008CF54(&pad, exception->mPadPort);
        s64* resetStartTimes = lbl_804993B0;
        bool resetHeld = false;
        if (pad._7c != JUTGamePad::Port_Invalid && pad._98 != 0) {
            resetHeld = true;
        }
        s64 resetStart0 = resetHeld ? (resetStartTimes[0] != 0 ? resetStartTimes[0] : OSGetTime()) : 0;
        resetStartTimes[0] = resetStart0;
        s64 heldTicks0 = resetStartTimes[0] != 0 ? OSGetTime() - resetStartTimes[0] : 0;
        JUTGamePad_checkResetCallback(&pad, heldTicks0);
        JUTGamePad_read();
        if (trigger != nullptr) {
            *trigger = pad._1c;
        }
        if (held != nullptr) {
            *held = pad._18;
        }
        result = TRUE;
        dtor_8008D028(&pad, -1);
    } else {
        if ((u32)exception->mGamePad != 0) {
            JUTGamePad_read();
            if (trigger != nullptr) {
                *trigger = exception->mGamePad->mButtons.mTrigger;
            }
            if (held != nullptr) {
                *held = exception->mGamePad->mButtons.mButton;
            }
            result = TRUE;
        }
    }
    return result;
}

// Displays the exception report, with controller scrolling when a pad is available.
extern "C" void fn_8008BE24(JUTException* exception, u16 error, OSContext* context, u32 dsisr, u32 dar)
{
    char* messageBase = JUTException_messages;
    bool padAvailable;
    if (exception->mGamePad == (JUTGamePad*)0xFFFFFFFF)
    {
        padAvailable = true;
    }
    else if (exception->mPadPort >= JUTGamePad::Port1)
    {
        padAvailable = true;
    }
    else if (exception->mGamePad)
    {
        padAvailable = true;
    }
    else
    {
        padAvailable = false;
    }
    bool autoScroll = padAvailable ? false : true;
    if (!lbl_8053A900->mDirectPrint->isActive())
    {
        return;
    }
    VISetPreRetraceCallback(nullptr);
    VISetPostRetraceCallback(nullptr);
    VISetBlack(FALSE);
    VIFlush();

    if (!JUTException_sConsole)
    {
        return;
    }

    if (error < OS_ERROR_MAX)
    {
        JUTException_sConsole->print_f(messageBase + 0x488, exception->getFrameMemory());
    }
    else
    {
        JUTException_sConsole->print_f(messageBase + 0x4c0, exception->getFrameMemory());
    }

    int postCallbackRan = false;
    while (true)
    {
        ((void (*)(JUTException*, u16, OSContext*, u32, u32))JUTException_printErrorInfo)(exception, error, context, dsisr, dar);
        JUTConsoleManager::sManager->drawDirect(true);
        JUTException_waitTime(exception->mPrintWaitTime0);

        if ((exception->mPrintFlags & EXPRINTFLAG_GPR) != 0)
        {
            fn_8008B508(exception, JUTException::INFOPAGE_GPR, error, context, dsisr, dar);
            JUTConsoleManager::sManager->drawDirect(true);
            JUTException_waitTime(exception->mPrintWaitTime0);
        }
        if ((exception->mPrintFlags & EXPRINTFLAG_SRR0Map) != 0)
        {
            fn_8008B508(exception, JUTException::INFOPAGE_SRR0Map, error, context, dsisr, dar);
            JUTConsoleManager::sManager->drawDirect(true);
            JUTException_waitTime(exception->mPrintWaitTime0);
        }
        if ((exception->mPrintFlags & EXPRINTFLAG_GPRMap) != 0)
        {
            fn_8008B508(exception, JUTException::INFOPAGE_GPRMap, error, context, dsisr, dar);
            JUTConsoleManager::sManager->drawDirect(true);
            JUTException_waitTime(exception->mPrintWaitTime0);
        }
        if ((exception->mPrintFlags & EXPRINTFLAG_Float) != 0)
        {
            fn_8008B508(exception, JUTException::INFOPAGE_Float, error, context, dsisr, dar);
            JUTConsoleManager::sManager->drawDirect(true);
            JUTException_waitTime(exception->mPrintWaitTime0);
        }
        if ((exception->mPrintFlags & EXPRINTFLAG_Stack) != 0)
        {
            fn_8008B508(exception, JUTException::INFOPAGE_Stack, error, context, dsisr, dar);
            JUTConsoleManager::sManager->drawDirect(true);
            JUTException_waitTime(exception->mPrintWaitTime1);
        }

        JUTException_sConsole->print(messageBase + 0x4f0);
        JUTConsoleManager::sManager->drawDirect(true);

        if (postCallbackRan == 0 && lbl_8053A908)
        {
            BOOL interruptsEnabled = OSEnableInterrupts();
            postCallbackRan = true;
            ((JUTErrorHandler)lbl_8053A908)(error, context, dsisr, dar);
            OSRestoreInterrupts(interruptsEnabled);
        }

        if (exception->_98 == 0 || !autoScroll)
        {
            break;
        }

        JUTException_sConsole->setOutput(JUTException_sConsole->getOutput() & 1);
    }

    if (!autoScroll)
    {
        OSEnableInterrupts();

        u32 heldButtons;
        u32 pressedButtons;

        int upRepeat = 0;
        int downRepeat = 0;
        do
        {
            fn_8008B8B4(exception, &pressedButtons, &heldButtons);

            bool redraw = false;
            if (pressedButtons == PAD_BUTTON_A)
            {
                JUTException_sConsole->scrollToLastLine();
                redraw = true;
            }

            if (pressedButtons == PAD_BUTTON_B)
            {
                JUTException_sConsole->scrollToFirstLine();
                redraw = true;
            }

            if (heldButtons == PAD_BUTTON_UP)
            {
                JUTConsole* console = JUTException_sConsole;
                downRepeat = (upRepeat < 3) ? -1 : ((upRepeat < 5) ? -2 : ((upRepeat < 7) ? -4 : -8));

                console->scroll(downRepeat);
                redraw = true;
                downRepeat = 0;
                upRepeat++;
            }
            else if (heldButtons == PAD_BUTTON_DOWN)
            {
                JUTConsole* console = JUTException_sConsole;
                upRepeat = (downRepeat < 3) ? 1 : ((downRepeat < 5) ? 2 : ((downRepeat < 7) ? 4 : 8));

                console->scroll(upRepeat);
                redraw = true;
                upRepeat = 0;
                downRepeat++;
            }
            else
            {
                upRepeat = 0;
                downRepeat = 0;
            }

            if (redraw == true)
            {
                u32 retrace = VIGetRetraceCount();
                while (retrace == VIGetRetraceCount())
                    ;
                JUTConsoleManager::sManager->drawDirect(true);
            }

            JUTException_waitTime(0x1e);
        } while (true);
    }

    while (true)
    {
        JUTException_sConsole->scrollToFirstLine();
        JUTConsoleManager::sManager->drawDirect(true);
        JUTException_waitTime(2000);

        int lineOffset;
        int usedLines;
        u32 height;
    scrollPage:
        for (u32 i = JUTException_sConsole->getHeight(); i > 0; i--)
        {
            JUTException_sConsole->scroll(1);
            JUTConsoleManager::sManager->drawDirect(true);

            height = JUTException_sConsole->getHeight();
            JUTConsole* console = JUTException_sConsole;
            lineOffset = console->getLineOffset();
            usedLines = console->getUsedLine();
            if ((usedLines - height) + 1U <= lineOffset)
                break;
            JUTException_waitTime(0x14);
        }

        JUTException_waitTime(3000);
        height = JUTException_sConsole->getHeight();
        JUTConsole* console = JUTException_sConsole;
        lineOffset = console->getLineOffset();
        usedLines = console->getUsedLine();
        if ((usedLines - height) + 1U <= lineOffset)
        {
            continue;
        }
        goto scrollPage;
    }
}

extern "C" s64 __div2i(s64 num, s64 den);
extern "C" OSTime OSGetTime(void);
extern "C" void JUTException_waitTime(s32 param_1) {
    OSTime start;
    s64 elapsed;

    if (param_1 != 0) {
        start = OSGetTime();
        do {
            elapsed = __div2i(OSGetTime() - start, *(u32*)0x800000f8 / 4 / 1000);
        } while (elapsed < param_1);
    }
}

extern "C" void fn_8008CA24(unsigned int* p, unsigned int a, unsigned short b, unsigned int unused, unsigned int c);
extern "C" void fn_8008C390(JUTException* this_)
{
    GXRenderModeObj* renderMode = &GXNtsc480Int;
    void* end = (void*)OSGetArenaHi();
    u16 width = ALIGN_NEXT(renderMode->fbWidth, 16);
    u16 height = renderMode->xfbHeight;
    u32 pixel_count = width * height;
    u32 size = pixel_count * 2;

    void* begin = (void*)ALIGN_PREV((u32)end - size, 32);
    void* object = (void*)ALIGN_PREV((s32)begin - sizeof(JUTExternalFB), 32);
    if (object != 0) {
        fn_8008CA24((unsigned int*)object, (unsigned int)renderMode, 1, (unsigned int)begin, size);
    }

    this_->mDirectPrint->changeFrameBuffer(begin, renderMode->fbWidth, renderMode->efbHeight);
    VIConfigure(renderMode);
    VISetNextFrameBuffer(begin);
    VISetBlack(FALSE);
    VIFlush();
    VIFlush();

    for (int i = 0; i < 3; i++) {
        u32 retraceCount = VIGetRetraceCount();
        do {
        } while (retraceCount == VIGetRetraceCount());
    }

    this_->mFrameMemory = (JUTExternalFB*)object;
}

extern "C" unsigned int lbl_8053A904;
extern "C" unsigned int fn_8008C484(unsigned int value)
{
    unsigned int old = lbl_8053A904;
    lbl_8053A904 = value;
    return old;
}

extern JSUPtrList lbl_8054BBDC;
extern "C" void* __nw__FUl(unsigned long size);
extern "C" int strcmp(const char* s1, const char* s2);
extern "C" void __ct__10JSUPtrLinkFPv(JSUPtrLink* this_, void* data);
extern "C" void fn_8008C494(char* param_1) {
    JSUPtrLink* link;
    void** entry;

    if (param_1 != 0) {
        for (link = lbl_8054BBDC.getFirstLink(); link != 0; link = link->getNext()) {
            if (strcmp(param_1, *(char**)link->getObjectPtr()) == 0) {
                return;
            }
        }
        entry = (void**)__nw__FUl(0x14);
        if (entry != 0) {
            __ct__10JSUPtrLinkFPv((JSUPtrLink*)(entry + 1), entry);
            entry[0] = param_1;
        }
        lbl_8054BBDC.append((JSUPtrLink*)(entry + 1));
    }
}

extern "C" bool JUTException_queryMapAddress_single(char* param_1, u32 param_2, s32 param_3, u32 param_4, u32 param_5, u32 param_6, int param_7, u32 param_8, u8 param_9);
extern JSUPtrList lbl_8052E894;
extern "C" BOOL JUTException_queryMapAddress(char* param_1, u32 param_2, s32 param_3, MapOut param_4, MapOut param_5, MapLine param_6, u32 param_7, u32 param_8, NewLineFlag param_9) {
    char buf[80];

    if (param_1 != 0) {
        strcpy(buf, param_1);
        strcat(buf, ".map");
        if (JUTException_queryMapAddress_single(buf, param_2, param_3, (u32)param_4, (u32)param_5, (u32)param_6, param_7, param_8, param_9) == 1) {
            return 1;
        }
    } else {
        JSUPtrLink* link = lbl_8052E894.getFirstLink();
        if (link != 0 && JUTException_queryMapAddress_single(*(char**)link->getObjectPtr(), param_2, -1, (u32)param_4, (u32)param_5, (u32)param_6, param_7, param_8, param_9) == 1) {
            return 1;
        }
    }
    return 0;
}

extern "C" char sMapAddressFormat[];
#pragma opt_propagation off
// Looks up `address` in one linker map file: scans its section headers (all of them, or only
// section number sectionId), and for the symbol line whose range holds the address returns its
// start, size and the (whitespace-collapsed) line text, optionally printing them to the console.
extern "C" bool JUTException_queryMapAddress_single(char* mapPath, u32 address, s32 sectionId, u32 outAddr, u32 outSize, u32 outLine, int lineLength, u32 print, u8 beginWithNewline) {
    if (!mapPath) {
        return false;
    }

    char sectionName[16];
    char buffer[0x200];
    JUTDirectFile file;
    int sectionIdx = 0;
    if (!file.fopen(mapPath)) {
        return false;
    }

    bool result = false;
    bool foundSection;

    while (true) {
        sectionIdx++;
        foundSection = false;
        // Find the next ".name section layout" header.
        while (true) {
            char* src;
            char* dst;

            if (file.fgets(buffer, sizeof(buffer)) < 0)
                break;
            if (buffer[0] != '.')
                continue;

            int i = 0;
            src = buffer + 1;
            while (*src != '\0') {
                sectionName[i] = *src;
                if (*src == ' ' || i == 0xf)
                    break;
                i++;
                src++;
            }

            sectionName[i] = 0;
            if (*src == 0)
                break;

            if (src[1] == 's' && src[2] == 'e' && src[3] == 'c' && src[4] == 't') {
                foundSection = true;
                break;
            }
        }

        if (!foundSection)
            break;

        if (sectionId >= 0 && sectionId != sectionIdx)
            continue;

        int length;

        // Symbol lines: size at column 11, address at 18, alignment '4' at 28, name from 30.
        while (true) {
            if ((length = file.fgets(buffer, sizeof(buffer))) <= 4)
                break;
            if (length < 28)
                continue;
            if (buffer[28] == '4') {
                u32 addr = ((buffer[18] - '0') << 28) | strtol(buffer + 19, NULL, 16);
                int size = strtol(buffer + 11, NULL, 16);
                if (addr <= address && address < addr + size) {
                    if (outAddr)
                        *(u32*)outAddr = addr;

                    if (outSize)
                        *(u32*)outSize = size;

                    if (outLine) {
                        const u8* src = (const u8*)&buffer[0x1e];
                        u8* dst = (u8*)outLine;
                        u32 capacity = lineLength;
                        u32 i = 0;

                        for (i = 0; i < capacity - 1; ++src) {
                            if ((u32)(*src) < ' ' && (u32)*src != '\t')
                                break;
                            if ((*src == ' ' || (u32)*src == '\t') && (i != 0)) {
                                if (dst[-1] != ' ') {
                                    *dst = ' ';
                                    dst++;
                                    ++i;
                                }
                            } else {
                                *dst++ = *src;
                                i++;
                            }
                        }

                        if (i != 0 && dst[-1] == ' ') {
                            dst--;
                            i--;
                        }
                        *dst = 0;

                        if ((u8)print) {
                            if (beginWithNewline) {
                                JUTException_sConsole->print(&lbl_8053B868);
                            }
                            JUTException_sConsole->print_f(sMapAddressFormat, address, sectionName, addr, size, outLine);
                            beginWithNewline = false;
                        }
                    }
                    result = true;
                    break;
                }
            }
        }

        if (sectionId < 0 || sectionId != sectionIdx) {
            goto nextSection;
        }
        if ((u8)print && beginWithNewline) {
            JUTException_sConsole->print(&lbl_8053B868);
        }
        break;
    nextSection:;
    }

    file.fclose();
    return result ? true : false;
}
#pragma opt_propagation on
void JUTException::createConsole(void* console_buffer, u32 console_buffer_size)
{
    if (!console_buffer || !console_buffer_size)
    {
        return;
    }

    u32 lines = JUTConsole::getLineFromObjectSize(console_buffer_size, 0x32);
    if (lines != 0)
    {
        sConsoleBuffer = console_buffer;
        sConsoleBufferSize = console_buffer_size;
        sConsole = JUTConsole::create(0x32, console_buffer, console_buffer_size);

        JUTConsoleManager* manager = JUTConsoleManager::sManager;
        manager->setDirectConsole(sConsole);

        sConsole->setFontSize(10.0, 6.0);
        sConsole->setPosition(15, 26);
        sConsole->setHeight(23);
        sConsole->setVisible(true);
        sConsole->setOutput(JUTConsole::OUTPUT_OSR_AND_CONSOLE);
    }
}

extern "C" void fn_8008CA24(unsigned int* p, unsigned int a, unsigned short b, unsigned int unused, unsigned int c)
{
    p[0] = a;
    p[1] = c;
    *(unsigned short*)((unsigned char*)p + 0xc) = 1;
    *(unsigned short*)((unsigned char*)p + 0xe) = b;
    *(unsigned char*)((unsigned char*)p + 0x10) = 0;
}

extern "C" void __dt__9JKRThreadFv(void* this_, int flag);
extern void* lbl_804B623C[];
extern "C" void dtor_80084580(void* this_);
extern "C" void __dl__FPv(void* this_);
extern "C" void* fn_8008CA44(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        *(void**)this_ = lbl_804B623C;
        __dt__9JKRThreadFv(this_, 0);
        if (freeFlag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}
static BOOL FindModuleSection(u32 addr, u32* moduleId, s32* sectionIndex, u32* sectionOffset, char** mapName)
{
    u32* module;

    if (addr == 0)
    {
        return FALSE;
    }
    for (module = *(u32**)0x800030c8; module != nullptr; module = (u32*)module[1])
    {
        u32* section = (u32*)module[4];
        for (s32 j = 0; j < (s32)module[3]; j++)
        {
            u32 start = section[0] & 0xfffffffe;
            if (section[1] != 0 && start <= addr && addr < start + section[1])
            {
                if (moduleId)
                {
                    *moduleId = *module;
                }
                if (sectionIndex)
                {
                    *sectionIndex = j;
                }
                if (sectionOffset)
                {
                    *sectionOffset = addr - start;
                }
                if (mapName)
                {
                    *mapName = (char*)module[5];
                }
                return TRUE;
            }
            section += 2;
        }
    }
    return FALSE;
}
