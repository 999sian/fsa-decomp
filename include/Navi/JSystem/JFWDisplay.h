#ifndef NAVI_JSYSTEM_JFWDISPLAY_H
#define NAVI_JSYSTEM_JFWDISPLAY_H

#include "types.h"

// Plain-struct view of JSystem's JFWDisplay (JSystem/JFramework/JFWDisplay.h), for the Navi sources that don't
// use the class itself yet. This version of the class is smaller than the one in that header.

// GXFBClamp
#define NAVI_GX_CLAMP_TOP 1
#define NAVI_GX_CLAMP_BOTTOM 2

#define NAVI_GX_MAX_Z24 0xFFFFFF // the farthest depth

struct NaviJFWDisplay {
    /* 0x00 */ void* vtable;
    /* 0x04 */ void* fader; // JUTFader
    /* 0x08 */ u8 clearColor[4]; // RGBA (JUtility::TColor)
    /* 0x0C */ u32 zClear;
    /* 0x10 */ void* xfb; // JUTXfb
    /* 0x14 */ u16 gamma; // GXGamma
    /* 0x18 */ u32 drawDoneMethod; // JFWDisplay::EDrawDone
    /* 0x1C */ u16 frameRate; // retraces per frame, used when tickRate is 0
    /* 0x20 */ u32 tickRate; // ticks per frame
    /* 0x24 */ u8 enableAlpha;
    /* 0x26 */ u16 clamp; // GXFBClamp
    /* 0x28 */ f32 combinationRatio; // 0-1
    /* 0x2C */ u32 unk_0x2C; // starts as the current tick
    /* 0x30 */ u32 unk_0x30; // a time in ticks, see calcCombinationRatio
    /* 0x34 */ u32 unk_0x34;
    /* 0x38 */ s16 unk_0x38;
    /* 0x3A */ u8 unk_0x3A;
}; // size 0x3C

// JSystem's and the SDK's names for the symbols that still have placeholder names:
//   fn_80116DC4   JFWDisplay::~JFWDisplay
//   fn_80117A2C   JFWThreadAlarmHandler
//   fn_80117F60   JFWDisplay::calcCombinationRatio
//   lbl_802C5F84  JFWAlarm::sList
//   fn_801BDEE4   OSReceiveMessage
//   fn_801CC930   VIGetRetraceCount

// OSReceiveMessage flags
#define NAVI_OS_MESSAGE_BLOCK 1

struct NaviJUTVideo {
    /* 0x00 */ void* vtable;
    /* 0x04 */ void* renderMode; // GXRenderModeObj
    /* 0x08 */ u8 unk_0x08[0x1C];
    /* 0x24 */ void (*preRetraceCallback)(void* retraceCount);
    /* 0x28 */ void (*postRetraceCallback)(void* retraceCount);
    /* 0x2C */ bool isSetBlack;
    /* 0x30 */ s32 setBlackFrameCount; // retraces the screen still stays black
    /* 0x34 */ void* message;
    /* 0x38 */ u8 messageQueue[0x20]; // OSMessageQueue: gets the retrace count at every retrace
};

#endif
