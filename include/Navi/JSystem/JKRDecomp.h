#ifndef NAVI_JSYSTEM_JKRDECOMP_H
#define NAVI_JSYSTEM_JKRDECOMP_H

#include "types.h"

// Plain-struct view of JSystem's decompression command (JSystem/JKernel/JKRDecomp.h),
// for the Navi sources that don't use the classes themselves yet.

// JSystem's names for the symbols that still have placeholder names:
//   fn_80166478   JKRDecomp::create
//   fn_801664D8   JKRDecomp::JKRDecomp
//   fn_80166528   JKRDecomp::~JKRDecomp
//   fn_80166588   JKRDecomp::run
//   fn_80166650   JKRDecomp::sendCommand
//   fn_80166680   JKRDecomp::orderSync
//   fn_80166728   JKRDecomp::decode
//   fn_801667B4   JKRDecomp::decodeSZP
//   fn_80166970   JKRDecomp::decodeSZS
//   fn_80166A54   JKRDecomp::checkCompressed
//   fn_80166ACC   JKRDecompCommand::JKRDecompCommand
//   fn_80166B1C   JKRDecompCommand::~JKRDecompCommand
//   lbl_80298290  JKRDecomp::sMessageBuffer
//   lbl_802982A0  JKRDecomp::sMessageQueue
//   lbl_80298304  JKRDecomp's vtable
//   lbl_802FF688  JKRDecomp::sDecompObject
//   JKRHeap_sSystemHeap  JKRHeap::sSystemHeap
//   fn_8015A9A8   operator new(size, heap, alignment)
//   fn_801BDDBC   OSInitMessageQueue
//   fn_801BDE1C   OSSendMessage
//   fn_801BDEE4   OSReceiveMessage

// JKRDecompCommand: one request to the decompression thread.
struct NaviJKRDecompCommand {
    /* 0x00 */ u32 unk_0x00;
    /* 0x04 */ u32 srcBuffer;
    /* 0x08 */ u32 dstBuffer;
    /* 0x0C */ u32 srcLength;
    /* 0x10 */ u32 dstLength;
    /* 0x14 */ void (*callback)(void* command);
    /* 0x18 */ NaviJKRDecompCommand* self;
    /* 0x1C */ void* completionQueue;  // OSMessageQueue; messageQueue is used when NULL
    /* 0x20 */ s32 unk_0x20;           // 1: finish aramCommand instead of answering here
    /* 0x24 */ void* aramCommand;      // JKRAMCommand
    /* 0x28 */ u8 messageQueue[0x20];  // OSMessageQueue
    /* 0x48 */ void* message;          // OSMessage
}; // size 0x4C

#endif
