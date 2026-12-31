#include "types.h"
#include "JSystem/JGeometry/Vec.h"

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


extern "C" u8* GetAreaManager(void);
extern "C" void fn_801CE010(void*, void*);
extern "C" void Camera_AddFocusPoint(void*, void*);
extern u8* gGraphicsMgr;
extern f32 lbl_8053FC40;
extern "C" bool IsGbaRoom(s32 id);
extern "C" u8 fn_8022BA58(s32 room, f32* pos);
extern "C" bool Camera_IsPointInsideInsetViewport(u8* p, f32* v);
extern "C" bool fn_801E1DE8(void* this_);
extern "C" void Actor_PlaySound(void* p, u32 id, s32 flag);
#pragma opt_propagation off
extern "C" void fn_8021827C(u8* p) {
    u8 buf[0x10];
    if (*(s32*)(p + 0x248) != 0) {
        s32 kind = *(s32*)(p + 4);
        u8* mgr = GetAreaManager();
        f32* b;
        if (kind < 8) b = (f32*)(mgr + 0xcc);
        else b = (f32*)(mgr + 0xdc);
        if (b[1] < *(f32*)(p + 0x10) && *(f32*)(p + 0x10) < b[3]) {
            f32 hi;
            f32 min;
            f32 max;
            max = *(const volatile f32*)(p + 0x68);
            min = *(const volatile f32*)(p + 0x60);
            hi = *(const f32*)(p + 0xc);
            f32 lo = hi;
            if (max - min > lbl_8053FC40) {
                lo = hi + min;
                hi = hi + max;
            }
            bool in = false;
            if (b[0] < lo && hi < b[2]) in = true;
            if (in) {
                fn_801CE010(p, buf);
                Camera_AddFocusPoint(*(void**)(gGraphicsMgr + 0x24), buf);
            }
        }
    }
}
#pragma opt_propagation reset
extern "C" void fn_8021835C(u8* p) {
    if (*(s32*)(p + 0x248) == 1) {
        JGeometry::TVec3<f32> v;
        JGeometry::TVec3<f32> lo;
        JGeometry::TVec3<f32> hi;
        bool ok = false;
        fn_801CE010(p, &v);
        lo = v;
        hi = v;
        if (*(f32*)(p + 0x68) - *(f32*)(p + 0x60) > lbl_8053FC40) {
            lo.x = lo.x + *(f32*)(p + 0x60);
            hi.x = hi.x + *(volatile f32*)(p + 0x68);
        }
        if (IsGbaRoom(*(s32*)(p + 4))) {
            if (fn_8022BA58(*(s32*)(p + 4), &lo.x) && fn_8022BA58(*(s32*)(p + 4), &hi.x)) {
                ok = true;
            }
        } else {
            if (Camera_IsPointInsideInsetViewport(*(u8**)(gGraphicsMgr + 0x24), &lo.x) && Camera_IsPointInsideInsetViewport(*(u8**)(gGraphicsMgr + 0x24), &hi.x)) {
                ok = true;
            }
        }
        if (ok) {
            u32 f = *(u32*)(p + 0x230);
            if (!(f & 0x200000) && !(f & 0x4000)) {
                if (!fn_801E1DE8(p)) {
                    if (*(u32*)(p + 0x230) & 0x20000) {
                        Actor_PlaySound(p, 0x5001C, 0);
                    } else {
                        Actor_PlaySound(p, 0x50018, 0);
                    }
                }
                *(u32*)(p + 0x230) |= 0x200000;
            }
        } else {
            u32 f = *(u32*)(p + 0x230);
            if ((f & 0x200000) && !(f & 0x400000) && (f & 0x4000) && !(f & 0x80000) && *(s32*)(p + 0x2bc) >= 0) {
                if (!fn_801E1DE8(p)) {
                    Actor_PlaySound(p, 0x5001B, 0);
                }
                *(u32*)(p + 0x230) |= 0x400000;
            }
        }
    }
}

extern "C" bool IsGbaRoom(s32 id);
extern "C" u8 fn_8022B978(s32 room, f32* pos, u8 mode);
extern "C" bool Camera_IsPointInsideInsetViewport(u8* p, f32* v);
#pragma opt_propagation off
extern "C" u32 fn_80218538(const u8* __restrict this_) {
    u8* cam;
    bool ok;
    u32 ret;
    const u8* p = this_;
    f32 pt[2][2];
    f32 w[3];
    f32 v[3];
    f32 max;
    f32 y;
    f32 x;
    f32 min;
    max = *(const volatile f32*)(p + 0x68);
    min = *(const volatile f32*)(p + 0x60);
    y = *(const f32*)(p + 0x10);
    x = *(const f32*)(p + 0xc);
    pt[0][1] = y;
    ret = 0;
    pt[0][0] = x;
    pt[1][0] = x;
    pt[1][1] = y;
    if (max - min > 0.0f) {
        pt[0][0] = x + min;
        pt[1][0] = x + max;
    }
    max = *(const volatile f32*)(p + 0x6c);
    min = *(const volatile f32*)(p + 0x64);
    if (max - min > 0.0f) {
        pt[0][1] += min;
        pt[1][1] += max;
    }
    if (IsGbaRoom(*(s32*)(p + 4))) {
        if (fn_8022B978(*(s32*)(p + 4), pt[0], 0)) ret = 1;
    } else {
        ok = false;
        cam = *(u8**)(gGraphicsMgr + 0x24);
        v[0] = pt[0][0];
        v[1] = pt[0][1];
        v[2] = 0.0f;
        if (Camera_IsPointInsideInsetViewport(cam, v)) {
            w[0] = pt[1][0];
            w[1] = pt[1][1];
            w[2] = 0.0f;
            if (Camera_IsPointInsideInsetViewport(cam, w)) ok = true;
        }
        if (ok) ret = 1;
    }
    return ret;
}

extern "C" void fn_8021868C(void)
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

#pragma opt_propagation reset

