#ifndef NAVI_JSYSTEM_JKRTHREAD_H
#define NAVI_JSYSTEM_JKRTHREAD_H

#include "types.h"

// Plain-struct views of JSystem's thread classes (JSystem/JKernel/JKRThread.h),
// for the Navi sources that don't use the classes themselves yet.

// JSystem's names for the symbols that still have placeholder names:
//   JKRDisposer_construct   JKRDisposer::JKRDisposer
//   fn_8015D0B8   JKRDisposer::~JKRDisposer
//   JKRThread_construct   JKRThread::JKRThread(stackSize, msgCount, threadPriority)
//   fn_8015D1F4   JKRThread::JKRThread(threadRecord, msgCount)
//   fn_8015D29C   JKRThread::~JKRThread
//   fn_8015D374   JKRThread::setCommon_mesgQueue
//   fn_8015D3E4   JKRThread::setCommon_heapSpecified
//   fn_8015D474   JKRThread::start
//   lbl_802979B8  JKRThread's vtable
//   lbl_802EE20C  JKRThread::sThreadList
//   JKRHeap_sSystemHeap  JKRHeap::sSystemHeap
//   JKRHeap_findFromRoot   JKRHeap::findFromRoot
//   fn_80166B58   JSUPtrLink::JSUPtrLink

// JKRThread::TLoad: how much time a thread gets, kept by JKRThreadSwitch
struct NaviJKRThreadLoad {
    /* 0x00 */ u8 isValid;
    /* 0x04 */ u32 cost; // ticks spent in the thread
    /* 0x08 */ u32 switchCount;
    /* 0x0C */ u32 lastTick;
    /* 0x10 */ u32 threadId;
};

struct NaviJKRThread {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 disposerLink[0x14];
    /* 0x18 */ u8 threadListLink[0x10]; // JSUPtrLink in the thread list
    /* 0x28 */ void* heap;              // owns the stack and the thread record
    /* 0x2C */ void* threadRecord;      // OSThread
    /* 0x30 */ u8 messageQueue[0x20];   // OSMessageQueue
    /* 0x50 */ void* messageBuffer;
    /* 0x54 */ s32 messageCount;
    /* 0x58 */ void* stackMemory;
    /* 0x5C */ u32 stackSize;
    /* 0x60 */ NaviJKRThreadLoad loadInfo;
    /* 0x74 */ void* currentHeap;
    /* 0x78 */ s32 currentHeapError;
}; // size 0x7C

// JKRThreadSwitch's symbols that still have placeholder names:
//   fn_8015D4A0   JKRThreadSwitch::createManager
//   fn_8015D544   JKRThreadSwitch::callback
//   fn_8015DA4C   JKRThreadSwitch::~JKRThreadSwitch
//   lbl_8029796C  JKRThreadSwitch's vtable
//   lbl_802FF584  JKRThreadSwitch::sManager
//   lbl_802FF588  JKRThreadSwitch::sTotalCount
//   lbl_802FF590  JKRThreadSwitch::sTotalStart, high word
//   lbl_802FF594  JKRThreadSwitch::sTotalStart, low word
//   lbl_802FF598  JKRThreadSwitch::mUserPreCallback
//   lbl_802FF59C  JKRThreadSwitch::mUserPostCallback
//   lbl_802EE20C  JKRThread::sThreadList
//   JKRHeap_sCurrentHeap  JKRHeap::sCurrentHeap
//   fn_8015A9A8   operator new(u32, JKRHeap*, int)
//   fn_801C00A0   OSSetSwitchThreadCallback

// Watches the OS switch threads: counts the switches and makes each thread's heap current.
struct NaviJKRThreadSwitch {
    /* 0x00 */ void* vtable;
    /* 0x04 */ void* heap;
    /* 0x08 */ u8 setNextHeap; // make the next thread's heap current on a switch
    /* 0x0C */ u32 unk_0x0C;
    /* 0x10 */ u32 unk_0x10;
    /* 0x14 */ u8 pad_0x14[4];
    /* 0x18 */ u32 unk_0x18; // with unk_0x1C, one 64-bit value
    /* 0x1C */ u32 unk_0x1C;
    /* 0x20 */ void* console;     // JUTConsole
    /* 0x24 */ void* threadNames; // JKRThreadName_ table
};

#endif
