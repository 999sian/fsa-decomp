#ifndef NAVI_JSYSTEM_JUTGRAPHFIFO_H
#define NAVI_JSYSTEM_JUTGRAPHFIFO_H

#include "types.h"

// Plain-struct view of JSystem's JUTGraphFifo (JSystem/JUtility/JUTGraphFifo.h),
// for the Navi sources that don't use the class itself yet.

// JSystem's and GX's names for the symbols that still have placeholder names:
//   fn_80119514   JUTGraphFifo::JUTGraphFifo(u32)
//   fn_801195F0   JUTGraphFifo::~JUTGraphFifo()
//   lbl_80290080  JUTGraphFifo's vtable
//   lbl_802FF2A0  JUTGraphFifo::sInitiated
//   lbl_802FF2A4  JUTGraphFifo::sCurrentFifo
//   lbl_802FF2A8  JUTGraphFifo::mGpStatus
//   JKRHeap_sSystemHeap  JKRHeap::sSystemHeap
//   JKRHeap_alloc   JKRHeap::alloc(u32 size, int alignment)
//   fn_80159CB4   JKRHeap::free(void*)
//   fn_801D97E0   GXInitFifoPtrs
//   fn_801D9AFC   GXSaveCPUFifo
//   fn_801D9BF8   GXGetGPStatus

#define NAVI_GX_FIFO_OBJ_SIZE 0x80  // sizeof(GXFifoObj)
#define NAVI_GX_FIFO_ALIGNMENT 0x20 // of a FIFO's buffer and its size

struct NaviJUTGraphFifo {
    /* 0x00 */ void* vtable;
    /* 0x04 */ void* fifo; // GXFifoObj
    /* 0x08 */ void* base; // the FIFO's buffer
    /* 0x0C */ u32 size;   // of the buffer, a multiple of 0x20
};

#endif
