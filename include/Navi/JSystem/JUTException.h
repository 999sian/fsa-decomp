#ifndef NAVI_JSYSTEM_JUTEXCEPTION_H
#define NAVI_JSYSTEM_JUTEXCEPTION_H

#include "types.h"
#include "Navi/JSystem/JKRThread.h"

// Plain-struct views of JSystem's crash screen classes (JSystem/JUtility/JUTException.h),
// for the Navi sources that don't use the classes themselves yet.

// JSystem's and the SDK's names for the symbols that still have placeholder names:
//   JUTException_createFB   JUTException::createFB
//   JUTExternalFB_construct   JUTExternalFB::JUTExternalFB
//   JUTDirectPrint_changeFrameBuffer   JUTDirectPrint::changeFrameBuffer
//   fn_801BDDBC   OSInitMessageQueue
//   fn_801BDE1C   OSSendMessage
//   fn_801BDEE4   OSReceiveMessage
//   fn_801CB248   VISetPreRetraceCallback
//   fn_801CB28C   VISetPostRetraceCallback
//   fn_801CC8AC   VIGetCurrentFrameBuffer
//   fn_801C0848   OSYieldThread
//   fn_801CBEE8   VIConfigure
//   fn_801CC710   VIFlush
//   fn_801CC840   VISetNextFrameBuffer
//   fn_801CC8B4   VISetBlack
//   fn_801CC930   VIGetRetraceCount
//   lbl_8029E284  GXNtsc480Int

// GXGamma
#define NAVI_GX_GM_1_0 0
#define NAVI_GX_GM_1_7 1

// GXRenderModeObj
struct NaviGXRenderModeObj {
    /* 0x00 */ u32 viTVmode;
    /* 0x04 */ u16 fbWidth;
    /* 0x06 */ u16 efbHeight;
    /* 0x08 */ u16 xfbHeight;
    /* 0x0A */ u16 viXOrigin;
    /* 0x0C */ u16 viYOrigin;
    /* 0x0E */ u16 viWidth;
    /* 0x10 */ u16 viHeight;
    /* 0x14 */ u32 xFBmode;
    /* 0x18 */ u8 field_rendering;
    /* 0x19 */ u8 aa;
    /* 0x1A */ u8 sample_pattern[12][2];
    /* 0x32 */ u8 vfilter[7];
};

// Header describing an external framebuffer; it sits in memory just below the pixels.
struct NaviJUTExternalFB {
    /* 0x00 */ NaviGXRenderModeObj* renderMode;
    /* 0x04 */ u32 size;
    /* 0x08 */ u8 unk_0x08[4];
    /* 0x0C */ u16 unk_0x0C;
    /* 0x0E */ u16 gamma; // GXGamma
    /* 0x10 */ u8 unk_0x10;
};

// Draws text straight into a framebuffer, without GX.
struct NaviJUTDirectPrint {
    /* 0x00 */ void* framebuffer;
    /* 0x04 */ u16 fbWidth;
    /* 0x06 */ u16 fbHeight;
    /* 0x08 */ u16 stride; // fbWidth rounded up to 16 pixels
    /* 0x0C */ u32 fbSize;
    /* 0x10 */ u8 unk_0x10[4];
    /* 0x14 */ u16* frameMemory;
    /* 0x18 */ u32 charColor; // RGBA (JUtility::TColor)
    /* 0x1C */ u16 charColorY; // the same color in YCbCr, with the shifted copies drawChar needs
    /* 0x1E */ u16 charColorCb;
    /* 0x20 */ u16 charColorCb2;
    /* 0x22 */ u16 charColorCb4;
    /* 0x24 */ u16 charColorCr;
    /* 0x26 */ u16 charColorCr2;
    /* 0x28 */ u16 charColorCr4;
};

// More of JSystem's names for the symbols that still have placeholder names:
//   fn_8011D34C   JUTException::showStack
//   fn_8011DF90   JUTException::isEnablePad
//   fn_8011EA30   JUTException::waitTime
//   fn_8011EBB4   JUTException::setPreUserCallback
//   fn_8011EBC4   JUTException::setPostUserCallback
//   fn_8011EBD4   JUTException::appendMapFile
//   fn_8011EC68   JUTException::queryMapAddress
//   fn_8011ED50   JUTException::queryMapAddress_single
//   fn_8011F094   JUTException::createConsole
//   fn_8011F194   JUTException::~JUTException
//   lbl_802C6170  JUTException::sMapFileList

// The errors OSSetErrorHandler takes, as in dolphin/os/OSError.h.
#ifndef OS_ERROR_DSI
#define OS_ERROR_DSI 2        // access to a bad address
#define OS_ERROR_ISI 3        // the same, for running code there
#define OS_ERROR_ALIGNMENT 5
#define OS_ERROR_PROGRAM 6    // illegal instruction
#define OS_ERROR_PROTECTION 15 // access to protected memory
#endif

// How many OS errors there are; codes from here on are JSystem's own (a panic, for one) and have no crashed context.
#define NAVI_OS_ERROR_MAX 17

// MSR bits that let the FPU raise exceptions (FE0 and FE1)
#define NAVI_MSR_FP_EXCEPTIONS 0x900

#define NAVI_JUTEXCEPTION_STACK_SIZE 0x4000
#define NAVI_JUTEXCEPTION_MSG_COUNT 16

// NaviJUTException::padPort: no controller is looked for.
#define NAVI_JUTEXCEPTION_PAD_PORT_INVALID -1

// NaviJUTException::printFlags: what the crash screen shows.
enum NaviJUTExceptionPrintFlags {
    NAVI_JUTEXCEPTION_PRINT_GPR = 0x01,
    NAVI_JUTEXCEPTION_PRINT_GPR_MAP = 0x02,
    NAVI_JUTEXCEPTION_PRINT_SRR0_MAP = 0x04,
    NAVI_JUTEXCEPTION_PRINT_FLOAT = 0x08,
    NAVI_JUTEXCEPTION_PRINT_STACK = 0x10,
    NAVI_JUTEXCEPTION_PRINT_ALL = 0x1F
};

// The thread that shows the crash screen.
struct NaviJUTException : NaviJKRThread {
    /* 0x7C */ NaviJUTExternalFB* frameMemory;
    /* 0x80 */ NaviJUTDirectPrint* directPrint;
    /* 0x84 */ void* gamePad;        // JUTGamePad
    /* 0x88 */ s32 padPort;
    /* 0x8C */ s32 printWaitTime0;
    /* 0x90 */ s32 printWaitTime1;   // milliseconds to wait after each line
    /* 0x94 */ u32 traceSuppress;    // most lines of the stack trace to print
    /* 0x98 */ u32 unk_0x98;
    /* 0x9C */ u32 printFlags;       // NaviJUTExceptionPrintFlags
    /* 0xA0 */ u32 stackPointer;     // of the code that crashed
}; // size 0xA4

#endif
