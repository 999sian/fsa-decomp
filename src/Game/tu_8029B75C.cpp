// tu_8029B75C
// Function bodies adapted from EverydaySimpleDev/FSA-Decomp (CC0).
#include "types.h"
#include "Game/Actor.h"

extern "C" void __ct__17JASGenericMemPoolFv(void*);
extern "C" void __register_global_object(void*, void*, void*);
extern "C" char memPool___58JASPoolAllocObject_MultiThreaded_Q28JASTrack11TChannelMgr[];
extern "C" void __dt__50JASMemPool_MultiThreaded_Q28JASTrack11TChannelMgrFv(void*);
extern "C" char __init__memPool___58JASPoolAllocObject_MultiThreaded_Q28JASTrack11TChannelMgr;
extern "C" char memPool___43JASPoolAllocObject_MultiThreaded_8JASTrack[];
extern "C" void __dt__35JASMemPool_MultiThreaded_8JASTrackFv(void*);
extern "C" char __init__memPool___43JASPoolAllocObject_MultiThreaded_8JASTrack;
extern "C" char memPool___46JASPoolAllocObject_MultiThreaded_10JASChannel[];
extern "C" void __dt__38JASMemPool_MultiThreaded_10JASChannelFv(void*);
extern "C" char __init__memPool___46JASPoolAllocObject_MultiThreaded_10JASChannel;
extern "C" char memPool___37JASPoolAllocObject_15JASPoolObj3_FSA[];
extern "C" void __dt__29JASMemPool_15JASPoolObj3_FSAFv(void*);
extern "C" char __init__memPool___37JASPoolAllocObject_15JASPoolObj3_FSA;
extern "C" char memPool___37JASPoolAllocObject_15JASPoolObj4_FSA[];
extern "C" void __dt__29JASMemPool_15JASPoolObj4_FSAFv(void*);
extern "C" char __init__memPool___37JASPoolAllocObject_15JASPoolObj4_FSA;
extern "C" char memPool___30JASPoolAllocObject_9JAIStream[];
extern "C" void __dt__22JASMemPool_9JAIStreamFv(void*);
extern "C" char __init__memPool___30JASPoolAllocObject_9JAIStream;
extern "C" char memPool___35JASPoolAllocObject_13JAISoundChild[];
extern "C" void __dt__27JASMemPool_13JAISoundChildFv(void*);
extern "C" char __init__memPool___35JASPoolAllocObject_13JAISoundChild;
extern "C" char memPool___27JASPoolAllocObject_6JAISeq[];
extern "C" void __dt__19JASMemPool_6JAISeqFv(void*);
extern "C" char __init__memPool___27JASPoolAllocObject_6JAISeq;
extern "C" char memPool___26JASPoolAllocObject_5JAISe[];
extern "C" void __dt__18JASMemPool_5JAISeFv(void*);
extern "C" char __init__memPool___26JASPoolAllocObject_5JAISe;

struct DtorChain {
    void* next;
    void* dtor;
    void* obj;
};
static DtorChain sChain0;
static DtorChain sChain1;
static DtorChain sChain2;
static DtorChain sChain3;
static DtorChain sChain4;
static DtorChain sChain5;
static DtorChain sChain6;
static DtorChain sChain7;
static DtorChain sChain8;

extern "C" void __dt__5ActorFv(void* this_, int flag);
#ifndef dtor_80084580
#define dtor_80084580(p) (::operator delete(p))
#endif
extern void* lbl_804A7B38[];

extern "C" void* fn_8029B75C(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        *(void**)this_ = lbl_804A7B38;
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            dtor_80084580(this_);
        }
    }
    return this_;
}

extern "C" void fn_8029B7BC(void) {
}

extern "C" int GetPlayerRoom(int);
extern "C" int Player_GetFacingByIndex(int);
extern "C" f32* GetPlayerPosition(int);
extern "C" bool IsPlayerPushing(int);
extern "C" void fn_8029B7C0(void* this_) {
    s32 owner;
    s32 count;
    s32 i;
    f32 left;
    f32 top;
    f32 right;
    f32 bottom;
    u8* self;

    self = (u8*)this_;
    left = *(f32*)(self + 0x60);
    top = *(f32*)(self + 0x64);
    right = *(f32*)(self + 0x68);
    bottom = *(f32*)(self + 0x6c);
    left += *(f32*)(self + 0xc);
    top += *(f32*)(self + 0x10);
    right += *(f32*)(self + 0xc);
    bottom += *(f32*)(self + 0x10);
    count = 0;

    for (i = 0; i < 4; i++) {
        owner = *(s32*)(self + 4);
        int room = GetPlayerRoom(i);
        if (room != owner) continue;
        if (IsPlayerPushing(i)) {
            s32 mode = (*(u32*)(self + 0x90) >> 17) & 3;
            if (Player_GetFacingByIndex(i) == mode) {
                f32* pos = GetPlayerPosition(i);
                BOOL inside = pos[0] >= left && pos[1] >= top && pos[0] < right && pos[1] < bottom;
                if (inside) {
                    count++;
                }
            }
        }
    }

    {
        int t = (*(u32*)(self + 0x90) >> 22) & 0x1f;
        int need = t ? t : 1;
        if (count >= need) {
            ((Actor*)this_)->v10( 0xff, 1);
        } else {
            ((Actor*)this_)->v10( 0xff, 0);
        }
    }
}

extern "C" void fn_8029B95C(void* this_) {
    f32* v = (f32*)((u8*)this_ + 0x60);
    u32 w = *(u32*)((u8*)this_ + 0x90);
    switch ((w >> 17) & 3) {
    case 0: {
        s32 n = 1;
        s32 m = (w >> 12) & 0x1f;
        if (m != 0) {
            n = m;
        }
        v[0] = -15.0f;
        v[1] = 0.0f;
        v[2] = 0.0f;
        v[3] = 16.0f * (f32)n;
        break;
    }
    case 1: {
        s32 n = 1;
        s32 m = (w >> 12) & 0x1f;
        if (m != 0) {
            n = m;
        }
        v[0] = 16.0f;
        v[1] = 0.0f;
        v[2] = 31.0f;
        v[3] = 16.0f * (f32)n;
        break;
    }
    case 2: {
        s32 n = 1;
        s32 m = (w >> 12) & 0x1f;
        if (m != 0) {
            n = m;
        }
        v[0] = 0.0f;
        v[1] = -15.0f;
        v[2] = 16.0f * (f32)n;
        v[3] = 0.0f;
        break;
    }
    case 3: {
        s32 n = 1;
        s32 m = (w >> 12) & 0x1f;
        if (m != 0) {
            n = m;
        }
        v[0] = 0.0f;
        v[1] = 16.0f;
        v[2] = 16.0f * (f32)n;
        v[3] = 31.0f;
        break;
    }
    }
    v[8] = v[0];
    v[9] = v[1];
    v[10] = v[2];
    v[11] = v[3];
}

extern "C" void fn_8029BAF4(void)
{
    if (__init__memPool___58JASPoolAllocObject_MultiThreaded_Q28JASTrack11TChannelMgr == 0) {
        __ct__17JASGenericMemPoolFv(memPool___58JASPoolAllocObject_MultiThreaded_Q28JASTrack11TChannelMgr);
        __register_global_object(memPool___58JASPoolAllocObject_MultiThreaded_Q28JASTrack11TChannelMgr,
                                 (void*)__dt__50JASMemPool_MultiThreaded_Q28JASTrack11TChannelMgrFv, &sChain0);
        __init__memPool___58JASPoolAllocObject_MultiThreaded_Q28JASTrack11TChannelMgr = 1;
    }
    if (__init__memPool___43JASPoolAllocObject_MultiThreaded_8JASTrack == 0) {
        __ct__17JASGenericMemPoolFv(memPool___43JASPoolAllocObject_MultiThreaded_8JASTrack);
        __register_global_object(memPool___43JASPoolAllocObject_MultiThreaded_8JASTrack,
                                 (void*)__dt__35JASMemPool_MultiThreaded_8JASTrackFv, &sChain1);
        __init__memPool___43JASPoolAllocObject_MultiThreaded_8JASTrack = 1;
    }
    if (__init__memPool___46JASPoolAllocObject_MultiThreaded_10JASChannel == 0) {
        __ct__17JASGenericMemPoolFv(memPool___46JASPoolAllocObject_MultiThreaded_10JASChannel);
        __register_global_object(memPool___46JASPoolAllocObject_MultiThreaded_10JASChannel,
                                 (void*)__dt__38JASMemPool_MultiThreaded_10JASChannelFv, &sChain2);
        __init__memPool___46JASPoolAllocObject_MultiThreaded_10JASChannel = 1;
    }
    if (__init__memPool___37JASPoolAllocObject_15JASPoolObj3_FSA == 0) {
        __ct__17JASGenericMemPoolFv(memPool___37JASPoolAllocObject_15JASPoolObj3_FSA);
        __register_global_object(memPool___37JASPoolAllocObject_15JASPoolObj3_FSA,
                                 (void*)__dt__29JASMemPool_15JASPoolObj3_FSAFv, &sChain3);
        __init__memPool___37JASPoolAllocObject_15JASPoolObj3_FSA = 1;
    }
    if (__init__memPool___37JASPoolAllocObject_15JASPoolObj4_FSA == 0) {
        __ct__17JASGenericMemPoolFv(memPool___37JASPoolAllocObject_15JASPoolObj4_FSA);
        __register_global_object(memPool___37JASPoolAllocObject_15JASPoolObj4_FSA,
                                 (void*)__dt__29JASMemPool_15JASPoolObj4_FSAFv, &sChain4);
        __init__memPool___37JASPoolAllocObject_15JASPoolObj4_FSA = 1;
    }
    if (__init__memPool___30JASPoolAllocObject_9JAIStream == 0) {
        __ct__17JASGenericMemPoolFv(memPool___30JASPoolAllocObject_9JAIStream);
        __register_global_object(memPool___30JASPoolAllocObject_9JAIStream,
                                 (void*)__dt__22JASMemPool_9JAIStreamFv, &sChain5);
        __init__memPool___30JASPoolAllocObject_9JAIStream = 1;
    }
    if (__init__memPool___35JASPoolAllocObject_13JAISoundChild == 0) {
        __ct__17JASGenericMemPoolFv(memPool___35JASPoolAllocObject_13JAISoundChild);
        __register_global_object(memPool___35JASPoolAllocObject_13JAISoundChild,
                                 (void*)__dt__27JASMemPool_13JAISoundChildFv, &sChain6);
        __init__memPool___35JASPoolAllocObject_13JAISoundChild = 1;
    }
    if (__init__memPool___27JASPoolAllocObject_6JAISeq == 0) {
        __ct__17JASGenericMemPoolFv(memPool___27JASPoolAllocObject_6JAISeq);
        __register_global_object(memPool___27JASPoolAllocObject_6JAISeq,
                                 (void*)__dt__19JASMemPool_6JAISeqFv, &sChain7);
        __init__memPool___27JASPoolAllocObject_6JAISeq = 1;
    }
    if (__init__memPool___26JASPoolAllocObject_5JAISe == 0) {
        __ct__17JASGenericMemPoolFv(memPool___26JASPoolAllocObject_5JAISe);
        __register_global_object(memPool___26JASPoolAllocObject_5JAISe,
                                 (void*)__dt__18JASMemPool_5JAISeFv, &sChain8);
        __init__memPool___26JASPoolAllocObject_5JAISe = 1;
    }
}

