#include "types.h"
#include "Navi/JSystem/JKRAram.h"

extern "C" void fn_8015D29C(void* p, s32 a);
extern "C" void* fn_8015A9A8(s32 size, void* vtbl, s32 a);
extern "C" void* JKRAram_construct(NaviJKRAram* aram, u32 audioSize, u32 graphSize, s32 priority);
extern "C" void fn_8015F67C(void* p);
extern "C" void fn_80166478(void* p);
extern "C" void fn_801C0EEC(void* p);
extern "C" void* memcpy(void* dst, const void* src, unsigned long n);
extern "C" void* JKRHeap_sSystemHeap;
extern "C" void* lbl_802FF5A0;
extern "C" char JKRAram_vtable[];

typedef void (*VirtualMethod0)(void*, s16);
typedef void (*DispatchFn)(void*, void*, int, void*, void*);

// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x8015dbf4-0x8015ea78 (12 functions). split_file divides it into the game's real files.

extern "C" void fn_8015AB1C(void* ptr);
extern "C" void fn_80166C08(void*, int);
extern "C" void fn_8015AB1C(void*);
typedef void (*VirtualMethod0)(void*, s16);
extern "C" void* fn_8015DBF4(void* param_1, s16 param_2) {
    if (param_1) {
        fn_80166C08(param_1, 0);
        if (param_2 > 0) {
            fn_8015AB1C(param_1);
        }
    }
    return param_1;
}

extern "C" void* fn_8015DC48(void* param_1, s16 param_2) {
    if (param_1) {
        fn_80166C08(param_1, 0);
        if (param_2 > 0) {
            fn_8015AB1C(param_1);
        }
    }
    return param_1;
}

#pragma push
#pragma use_lmw_stmw off
extern u32 JKRAram_szpBuf;
extern u32 JKRAram_szpEnd;
extern u32 JKRAram_srcOffset;
extern u32 JKRAram_transLeft;
extern u32 JKRAram_srcLimit;
extern u32 JKRAram_srcAddress;
extern u8 lbl_802979C8[];
extern u8 lbl_802979D8[];
extern "C" void fn_801BDDBC(void* a, void* b, s32 c);
extern "C" void fn_801BDEE4(void* a, void* b, s32 c);
extern "C" void fn_8015F248(s32 a, u32 b, u32 c, u32 d, s32 e);
extern "C" void fn_8015F400(s32 a);

extern "C" void* fn_8015DC9C(void* param_1, void* param_2, void* param_3, void* param_4, s32 param_5) {
    if (lbl_802FF5A0 == 0) {
        void* obj = fn_8015A9A8(0xa4, JKRHeap_sSystemHeap, 0);
        if (obj != 0) {
            obj = JKRAram_construct((NaviJKRAram*)obj, (u32)param_1, (u32)param_2, param_5);
        }
        lbl_802FF5A0 = obj;
    }
    fn_8015F67C(param_3);
    fn_80166478(param_4);
    fn_801C0EEC(*(void**)((u8*)lbl_802FF5A0 + 0x2c));
    return lbl_802FF5A0;
}

extern "C" void* JKRThread_construct(void*, u32, int, s32);
extern "C" u32 fn_801CF638(void*, u32);
extern "C" void fn_801D1148();
extern "C" u32 fn_801CF704();
extern "C" u32 fn_801CF5D0(u32);
extern "C" void* JKRAramHeap_construct(u8*, u32, u32);
#pragma use_lmw_stmw off
/**
 * JKRAram::JKRAram: starts the ARAM library and divides ARAM into an audio, a graph and a user area. Makes the heap
 * that hands out the graph area. The user area gets what the other two leave, or nothing when graphSize is
 * NAVI_JKRARAM_GRAPH_SIZE_REST.
 */
extern "C" void* JKRAram_construct(NaviJKRAram* aram, u32 audioSize, u32 graphSize, s32 priority) {
    JKRThread_construct(aram, NAVI_JKRARAM_STACK_SIZE, NAVI_JKRARAM_MSG_COUNT, priority);
    aram->vtable = JKRAram_vtable;

    u32 aramBase = fn_801CF638(aram->allocSizes, NAVI_JKRARAM_ALLOC_MAX); // ARInit
    fn_801D1148(); // ARQInit
    u32 aramSize = fn_801CF704(); // ARGetSize

    aram->audioMemorySize = audioSize;
    if (graphSize == NAVI_JKRARAM_GRAPH_SIZE_REST) {
        aram->graphMemorySize = aramSize - audioSize - aramBase;
        aram->userMemorySize = 0;
    } else {
        aram->graphMemorySize = graphSize;
        aram->userMemorySize = aramSize - (audioSize + graphSize) - aramBase;
    }

    // fn_801CF5D0 is ARAlloc
    aram->audioMemory = fn_801CF5D0(aram->audioMemorySize);
    aram->graphMemory = fn_801CF5D0(aram->graphMemorySize);
    if (aram->userMemorySize) {
        aram->userMemory = fn_801CF5D0(aram->userMemorySize);
    } else {
        aram->userMemory = 0;
    }

    void* heap = fn_8015A9A8(sizeof(NaviJKRAramHeap), JKRHeap_sSystemHeap, 0); // operator new
    if (heap) {
        heap = JKRAramHeap_construct((u8*)heap, aram->graphMemory, aram->graphMemorySize);
    }
    aram->aramHeap = (NaviJKRAramHeap*)heap;
    return aram;
}
#pragma use_lmw_stmw reset

#pragma pop
extern "C" void* fn_8015DE54(void* param_1, s16 param_2) {
    if (param_1) {
        *(void**)param_1 = (void*)JKRAram_vtable;
        lbl_802FF5A0 = 0;
        void* obj = *(void**)((u8*)param_1 + 0x94);
        if (obj) {
            (*(VirtualMethod0*)((u8*)*(void**)obj + 8))(obj, 1);
        }
        fn_8015D29C(param_1, 0);
        if (param_2 > 0) {
            fn_8015AB1C(param_1);
        }
    }
    return param_1;
}

extern "C" void fn_8015DEE4(void) {
    s32* msg;
    s32 type;
    s32 data;
    fn_801BDDBC(&lbl_802979D8, &lbl_802979C8, 4);
    while (true) {
        fn_801BDEE4(&lbl_802979D8, &msg, 1);
        type = msg[0];
        data = msg[1];
        fn_8015AB1C(msg);
        switch (type) {
        case 1:
            fn_8015F400(data);
            break;
        }
    }
}

extern "C" u32 JKRAram_firstSrcData(void);
extern "C" int OSDisableInterrupts();
extern "C" int OSRestoreInterrupts(int);
extern "C" void fn_801BE368(void*);
extern "C" void fn_801BE3A0(void*);
extern "C" void fn_801BE47C(void*);
extern "C" u32 JKRHeap_alloc(void*, u32, int);
extern "C" void JKRHeap_free(u32, void*);
extern "C" void JKRAram_decompSZS(u32, void*);
extern "C" void fn_801BC2AC(void*, u32);
extern u8 JKRAram_decompMutex[];
extern u32 JKRAram_sSZSBufferSize;
extern u32 JKRAram_refBuf;
extern u32 JKRAram_refEnd;
extern u32 JKRAram_refCurrent;
extern u32 JKRAram_fileOffset;
extern u32 JKRAram_readCount;
extern u32 JKRAram_maxDest;
extern u8 JKRAram_isInitMutex;
extern u32* JKRAram_tsPtr;
extern u32 JKRAram_tsArea;
#pragma push
#pragma use_lmw_stmw off
// Decompresses SZS data from ARAM to main memory, reading it through a small buffer. Skips the first
// `fileOffset` bytes of the decompressed data and writes at most `maxDest`; the number of bytes
// written goes to `writtenSize`, unless it's NULL. A `srcLength` of 0 means the length is unknown.
extern "C" int JKRAram_decompressToMainRam(u32 srcAddress, void* dst, u32 srcLength, u32 maxDest, u32 fileOffset, u32* writtenSize) {
    int enabled = OSDisableInterrupts();
    if (!JKRAram_isInitMutex) {
        fn_801BE368(JKRAram_decompMutex);
        JKRAram_isInitMutex = 1;
    }
    OSRestoreInterrupts(enabled);
    fn_801BE3A0(JKRAram_decompMutex);
    u32 bufferSize = JKRAram_sSZSBufferSize;
    JKRAram_szpBuf = JKRHeap_alloc(JKRHeap_sSystemHeap, bufferSize, 32);
    JKRAram_szpEnd = JKRAram_szpBuf + bufferSize;
    if (fileOffset) {
        // skipped data isn't in dst, so copies need a history buffer of their own
        JKRAram_refBuf = JKRHeap_alloc(JKRHeap_sSystemHeap, NAVI_SZS_REF_BUFFER_SIZE, 0);
        JKRAram_refEnd = JKRAram_refBuf + NAVI_SZS_REF_BUFFER_SIZE;
        JKRAram_refCurrent = JKRAram_refBuf;
    } else {
        JKRAram_refBuf = 0;
    }
    JKRAram_srcAddress = srcAddress;
    JKRAram_srcOffset = 0;
    u32 transLeft = NAVI_SZS_LENGTH_UNKNOWN;
    if (srcLength) {
        transLeft = srcLength;
    }
    JKRAram_transLeft = transLeft;
    JKRAram_fileOffset = fileOffset;
    JKRAram_readCount = 0;
    JKRAram_maxDest = maxDest;
    JKRAram_tsPtr = writtenSize ? writtenSize : &JKRAram_tsArea;
    *JKRAram_tsPtr = 0;
    JKRAram_decompSZS(JKRAram_firstSrcData(), dst);
    JKRHeap_free(JKRAram_szpBuf, 0);
    if (JKRAram_refBuf) {
        JKRHeap_free(JKRAram_refBuf, 0);
    }
    fn_801BC2AC(dst, *JKRAram_tsPtr);
    fn_801BE47C(JKRAram_decompMutex);
    return 0;
}
#pragma pop
extern "C" u32 JKRAram_firstSrcData(void) {
    u32 tail = JKRAram_szpEnd;
    u32 head = JKRAram_szpBuf;
    JKRAram_srcLimit = tail - 0x19;
    u32 size = tail - head;
    u32 left = JKRAram_transLeft;
    if (left < size) {
        size = left;
    }
    fn_8015F248(1, JKRAram_srcAddress + JKRAram_srcOffset, head, (size + 0x1f) & ~0x1f, 0);
    left = JKRAram_transLeft - size;
    JKRAram_srcOffset += size;
    JKRAram_transLeft = left;
    if (left == 0) {
        JKRAram_srcLimit = head + size;
    }
    return head;
}

#pragma use_lmw_stmw off
extern "C" void* JKRAram_nextSrcData(void* param_1) {
    u32 size = JKRAram_szpEnd - (u32)param_1;
    void* dst;
    u32 left;
    u32 chunk;
    u8* end;
    if (size & 0x1f) {
        dst = (u8*)JKRAram_szpBuf + 0x20 - (size & 0x1f);
    } else {
        dst = (void*)JKRAram_szpBuf;
    }
    memcpy(dst, param_1, size);
    end = (u8*)dst + size;
    chunk = JKRAram_szpEnd - (u32)end;
    if (chunk > JKRAram_transLeft) {
        chunk = JKRAram_transLeft;
    }
    fn_8015F248(1, JKRAram_srcAddress + JKRAram_srcOffset, (u32)end, (chunk + 0x1f) & ~0x1f, 0);
    left = JKRAram_transLeft - chunk;
    JKRAram_srcOffset += chunk;
    JKRAram_transLeft = left;
    if (left == 0) {
        JKRAram_srcLimit = (u32)end + chunk;
    }
    return dst;
}
#pragma use_lmw_stmw reset

