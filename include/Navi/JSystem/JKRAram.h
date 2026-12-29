#ifndef NAVI_JSYSTEM_JKRARAM_H
#define NAVI_JSYSTEM_JKRARAM_H

#include "types.h"
#include "Navi/JSystem/JKRThread.h"

// Plain-struct views of JSystem's ARAM heap classes (JSystem/JKernel/JKRAram.h),
// for the Navi sources that don't use the classes themselves yet.

// JSystem's names for the symbols that still have placeholder names:
//   JKRAramBlock_construct   JKRAramBlock::JKRAramBlock
//   fn_8015F000   JKRAramBlock::~JKRAramBlock
//   lbl_80297AB0  JKRAramBlock's vtable
//   fn_8015F0BC   JKRAramBlock::allocHead
//   fn_8015F16C   JKRAramBlock::allocTail
//   fn_8015F520   JKRAMCommand::JKRAMCommand
//   fn_8015F590   JKRAMCommand::~JKRAMCommand
//   JKRHeap_free   JKRHeap::free(pointer, heap)
//   fn_80166B58   JSUPtrLink::JSUPtrLink
//   fn_80166B70   JSUPtrLink::~JSUPtrLink
//   fn_80166DF4   JSUPtrList::insert
//   fn_80166FC4   JSUPtrList::remove
//   fn_8015A9A8   operator new(size, heap, alignment)
//   fn_8015AB1C   operator delete
//
// and the SDK's names:
//   fn_801BE368   OSInitMutex
//   fn_801BE3A0   OSLockMutex
//   fn_801BE47C   OSUnlockMutex
//   fn_801BC2AC   DCStoreRangeNoSync
//   fn_801CF638   ARInit
//   fn_801CF5D0   ARAlloc
//   fn_801CF704   ARGetSize
//   fn_801D1148   ARQInit

// The decompressor's history buffer: an SZS (Yaz0) copy reaches back 0x1000 bytes and is up to 0x111 long.
#define NAVI_SZS_REF_BUFFER_SIZE 0x1120
#define NAVI_SZS_LENGTH_UNKNOWN 0xFFFFFFFF // read until the decompressor has all it needs

struct NaviJKRAramBlock;

// JSULink<JKRAramBlock>
struct NaviJKRAramBlockLink {
    /* 0x0 */ NaviJKRAramBlock* object;
    /* 0x4 */ void* list; // JSUList<JKRAramBlock>
    /* 0x8 */ NaviJKRAramBlockLink* prev;
    /* 0xC */ NaviJKRAramBlockLink* next;
};

// A piece of ARAM: `size` bytes in use, followed by `freeSize` free ones.
struct NaviJKRAramBlock {
    /* 0x00 */ void* vtable;
    /* 0x04 */ NaviJKRAramBlockLink link; // in the heap's block list, in address order
    /* 0x14 */ s32 address;
    /* 0x18 */ s32 size;
    /* 0x1C */ s32 freeSize;
    /* 0x20 */ u8 groupId;
    /* 0x21 */ u8 isTempMemory; // allocated from the tail
}; // size 0x24

// JKRAramHeap: hands out the blocks of ARAM.
struct NaviJKRAramHeap {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 disposerLink[0x14];
    /* 0x18 */ u8 mutex[0x18]; // OSMutex
    /* 0x30 */ void* heap;     // the main memory heap the JKRAramBlocks come from
    /* 0x34 */ u32 headAddress;
    /* 0x38 */ u32 tailAddress;
    /* 0x3C */ u32 size;
    /* 0x40 */ u8 groupId;
}; // size 0x44

#define NAVI_JKRARAM_STACK_SIZE 0x4000
#define NAVI_JKRARAM_MSG_COUNT 0x10
#define NAVI_JKRARAM_ALLOC_MAX 3 // ARAM areas ARAlloc can hand out: audio, graph and user
#define NAVI_JKRARAM_GRAPH_SIZE_REST 0xFFFFFFFF // graph size: all that the audio area leaves

// JKRAram: the thread that runs the transfers, and how ARAM is divided.
struct NaviJKRAram : NaviJKRThread {
    /* 0x7C */ u32 audioMemory; // ARAM addresses
    /* 0x80 */ u32 audioMemorySize;
    /* 0x84 */ u32 graphMemory;
    /* 0x88 */ u32 graphMemorySize;
    /* 0x8C */ u32 userMemory;
    /* 0x90 */ u32 userMemorySize;
    /* 0x94 */ NaviJKRAramHeap* aramHeap; // hands out the graph area
    /* 0x98 */ u32 allocSizes[NAVI_JKRARAM_ALLOC_MAX]; // the AR library's record of the areas' sizes
}; // size 0xA4

// JKRAMCommand: one transfer between main memory and ARAM.
struct NaviJKRAMCommand {
    /* 0x00 */ u8 request[0x20];             // ARQRequest
    /* 0x20 */ u8 pieceLink[0x10];           // JSULink<JKRAMCommand>
    /* 0x30 */ u8 unk_0x30[0x10];            // JSULink<JKRAMCommand>
    /* 0x40 */ s32 transferDirection;        // 1: ARAM to main memory
    /* 0x44 */ u32 dataLength;
    /* 0x48 */ u32 source;
    /* 0x4C */ u32 destination;
    /* 0x50 */ NaviJKRAramBlock* aramBlock;
    /* 0x54 */ u32 unk_0x54;
    /* 0x58 */ void (*callback)(void* command);
    /* 0x5C */ void* completionQueue;        // OSMessageQueue; messageQueue is used when NULL
    /* 0x60 */ s32 unk_0x60;
    /* 0x64 */ void* decompCommand;          // JKRDecompCommand
    /* 0x68 */ u8 messageQueue[0x20];        // OSMessageQueue
    /* 0x88 */ void* message;                // OSMessage
    /* 0x8C */ void* unk_0x8C;               // these three are freed with the command
    /* 0x90 */ void* unk_0x90;
    /* 0x94 */ void* unk_0x94;
}; // size 0x98

#endif
