#include "Game/Actor.h"
#include "JSystem/JKernel/JKRFileLoader.h"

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


extern "C" char lbl_804A8170[];
extern "C" void __dt__5ActorFv(Actor*, s32);
extern int* lbl_8053AAF8;
extern int* lbl_8053AB10;
extern char lbl_8046C878[];
extern "C" u8* fn_801F856C(void);
extern "C" void fn_802FA160(int, int, int, int, int, int);
extern "C" int fn_802D6A9C(void);
extern "C" void fn_802D7920(int, int);
extern "C" void fn_801F0E34(void* this_, u32 id, s32 c);
extern "C" void fn_801F0D20(void* this_, s32 id);

extern "C" Actor* fn_802AABFC(Actor* param_1, s16 param_2)
{
    if (param_1 != 0) {
        *(void**)param_1 = lbl_804A8170;
        __dt__5ActorFv(param_1, 0);
        if (param_2 > 0) {
            operator delete(param_1);
        }
    }
    return param_1;
}

extern "C" void fn_802AAC5C(void)
{
    return;
}

extern "C" void fn_802AAC60(int* param_1)
{
    u8 cVar3;
    int ret;

    switch (param_1[0x8c]) {
    case 0:
        param_1[0x8e] = param_1[0x8e] - 1;
        if (param_1[0x8e] == 0) {
            JKRFileLoader* obj = *(JKRFileLoader**)((u8*)lbl_8053AAF8 + 0xa4);
            ret = (int)obj->getResource(0x53434820, lbl_8046C878);
            fn_802FA160(*(int*)((u8*)lbl_8053AB10 + 0x20), ret, 0, 0, 0x40, 0xc0);
            param_1[0x8c] = 1;
            fn_801F0E34(param_1, 0x30015, 0);
        }
        /* fall through */
    case 1:
        switch (param_1[0x8d]) {
        case 0:
            cVar3 = (u8)((Actor*)param_1)->v11();
            if (cVar3 != 0) {
                fn_801F0D20(param_1, 3);
                param_1[0x8c] = 2;
                param_1[0x8e] = 8;
            }
            break;
        case 1:
        default:
            if (((u8*)fn_801F856C())[0x305c] == 1) {
                fn_801F0D20(param_1, 3);
                param_1[0x8e] = 8;
                param_1[0x8c] = 2;
            }
            break;
        }
        break;
    case 2:
        param_1[0x8e] = param_1[0x8e] - 1;
        if (param_1[0x8e] == 0) {
            JKRFileLoader* obj = *(JKRFileLoader**)((u8*)lbl_8053AAF8 + 0xa4);
            ret = (int)obj->getResource(0x53434820, lbl_8046C878);
            fn_802FA160(*(int*)((u8*)lbl_8053AB10 + 0x20), ret, 0xc0, 0, 0x40, 0xc0);
            param_1[0x8c] = 3;
            fn_801F0E34(param_1, 0x30016, 0);
            param_1[0x8e] = 2;
        }
        break;
    case 3:
        param_1[0x8e] = param_1[0x8e] - 1;
        if (param_1[0x8e] == 0) {
            JKRFileLoader* obj = *(JKRFileLoader**)((u8*)lbl_8053AAF8 + 0xa4);
            ret = (int)obj->getResource(0x53434820, lbl_8046C878);
            fn_802FA160(*(int*)((u8*)lbl_8053AB10 + 0x20), ret, 0x180, 0, 0x40, 0xc0);
            fn_802D7920(fn_802D6A9C(), 0);
            *((u8*)param_1 + 0x11c) = 0;
        }
        break;
    default:
        *((u8*)param_1 + 0x11c) = 0;
        break;
    }
}

extern int* lbl_8053AAF8;
extern int* lbl_8053AB10;
extern char lbl_8046C878[];
u8* fn_801F856C(void);
void fn_802FA160(int, int, int, int, int, int);
int fn_802D6A9C(void);
void fn_802D7920(int, int);
extern "C" char lbl_8046C878[];
extern "C" void fn_802AAEC0(int* param_1)
{
    param_1[0x8d] = param_1[0x24] & 0xff;
    if ((param_1[0x8d] == 0 && (u8)((Actor*)param_1)->v11()) ||
        (param_1[0x8d] != 0 && fn_801F856C()[0x305c] == 1)) {
        JKRFileLoader* obj = *(JKRFileLoader**)((u8*)lbl_8053AAF8 + 0xa4);
        int ret = (int)obj->getResource(0x53434820, lbl_8046C878);
        fn_802FA160(*(int*)((u8*)lbl_8053AB10 + 0x20), ret, 0x180, 0, 0x40, 0xc0);
        fn_802D7920(fn_802D6A9C(), 0);
        *((u8*)param_1 + 0x11c) = 0;
    } else {
        fn_802D7920(fn_802D6A9C(), 1);
        param_1[0x8c] = 0;
        param_1[0x8e] = 0xf;
    }
}

void fn_802AAFB0(void) {}

