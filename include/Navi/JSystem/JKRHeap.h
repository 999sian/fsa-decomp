#ifndef NAVI_JSYSTEM_JKRHEAP_H
#define NAVI_JSYSTEM_JKRHEAP_H

#include "types.h"

// Plain-struct views of JSystem's heap classes (JSystem/JKernel/JKRHeap.h and JKRExpHeap.h),
// for the Navi sources that don't use the classes themselves yet.

// JSystem's names for the symbols that still have placeholder names:
//   fn_8015CA24   JKRSolidHeap::do_alloc
//   fn_8015CAD4   JKRSolidHeap::allocFromHead
//   fn_8015CBAC   JKRSolidHeap::allocFromTail
//   fn_801BE3A0   OSLockMutex
//   fn_801BE47C   OSUnlockMutex

#define NAVI_JKR_GROUP_ID_MAX 0xff // a larger id means "every group"

struct NaviJKRHeap {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 disposerLink[0x14];
    /* 0x18 */ u8 mutex[0x18]; // OSMutex
    /* 0x30 */ u32 startAddress;
    /* 0x34 */ u32 endAddress;
    /* 0x38 */ u32 heapSize;
    /* 0x3C */ u8 heapTree[0x20];     // JSUTree<JKRHeap>
    /* 0x5C */ u8 disposerList[0x0C]; // JSUList<JKRDisposer>
    /* 0x68 */ u8 errorFlag;
};

// Header in front of every block of an expanding heap; the block's memory follows it.
struct NaviJKRExpHeapBlock {
    /* 0x0 */ u16 magic; // 'HM' while the block is in use
    /* 0x2 */ u8 flags;  // 0x80: allocated from the tail
    /* 0x3 */ u8 groupId;
    /* 0x4 */ u32 size; // without this header
    /* 0x8 */ NaviJKRExpHeapBlock* prev;
    /* 0xC */ NaviJKRExpHeapBlock* next;
};

struct NaviJKRExpHeap : NaviJKRHeap {
    /* 0x6C */ u8 allocMode;
    /* 0x6D */ u8 currentGroupId;
    /* 0x6E */ u8 isRoot;
    /* 0x70 */ u32 unk_0x70;
    /* 0x74 */ u32 unk_0x74;
    /* 0x78 */ NaviJKRExpHeapBlock* freeHead;
    /* 0x7C */ NaviJKRExpHeapBlock* freeTail;
    /* 0x80 */ NaviJKRExpHeapBlock* usedHead;
    /* 0x84 */ NaviJKRExpHeapBlock* usedTail;
};

#define NAVI_JKR_SOLID_HEAP_MIN_ALLOC 4 // smallest size and alignment of an allocation

// A heap that only grows: blocks are taken from the head or the tail of one free area,
// and are only freed all together.
struct NaviJKRSolidHeap : NaviJKRHeap {
    /* 0x6C */ u32 freeSize;
    /* 0x70 */ u32 solidHead; // start of the free area
    /* 0x74 */ u32 solidTail; // end of the free area
    /* 0x78 */ void* savedStates;
};

// JKRHeap::TState: a snapshot of a heap's usage, compared later to find leaks.
struct NaviJKRHeapState {
    /* 0x00 */ u32 usedSize;
    /* 0x04 */ u32 checkCode;
    /* 0x08 */ u32 buf;
    /* 0x0C */ u32 unk_0x0C;
    /* 0x10 */ void* heap;
    /* 0x14 */ u32 groupId;
};

#endif
