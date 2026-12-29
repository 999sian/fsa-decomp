#include "Game/RegionalOffsets.h"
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


// THRN: keeps the area's transfer tiles (map tile type 0x22) closed until its trigger fires, then plays
// their opening by replacing their graphics with the next of three frames.
struct ThrnActor {
    /* 0x000 */ u8 mActor[0x230]; // Actor
    /* 0x230 */ s32 mState;       // ThrnState
    /* 0x234 */ s32 mTrigger;     // ThrnTrigger
    /* 0x238 */ s32 mTimer;       // frames left in the state
};

enum ThrnState {
    THRN_STATE_CLOSING = 0,
    THRN_STATE_CLOSED = 1,
    THRN_STATE_TRIGGERED = 2,
    THRN_STATE_OPENING = 3
};

// What opens the tiles.
enum ThrnTrigger {
    THRN_TRIGGER_ACTOR = 0, // Actor::v11
    THRN_TRIGGER_POOL = 1   // the actor pool's flag at +0x305C
};

// Offsets of the frames in sThrnTilesResName, and where their graphics go.
enum {
    THRN_TILES_CLOSED = 0,
    THRN_TILES_HALF_OPEN = 0xc0,
    THRN_TILES_OPEN = 0x180,
    THRN_TILES_SIZE = 0xc0,
    THRN_TILES_DEST = 0x40
};

extern "C" char lbl_804A8170[];
extern "C" void __dt__5ActorFv(Actor*, s32);
extern int* gGameContext;
extern int* gGraphicsMgr;
extern char sThrnTilesResName[];
extern "C" u8* GetActorPool(void);
extern "C" void LoadBgCharData(int, int, int, int, int, int);
extern "C" int GetAreaManager(void);
extern "C" void fn_802D7920(int, int);
extern "C" void Actor_PlaySound(void* this_, u32 id, s32 c);
extern "C" void Actor_PlayJingle(void* this_, s32 id);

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

// Shows the transfer tiles closed, waits for the trigger, then opens them in two steps: half open after
// 8 frames, open 2 frames later. Once they're open they can be used and the actor is done.
extern "C" void Thrn_Update(ThrnActor* self)
{
    u8 triggered;
    int tiles;

    switch (self->mState) {
    case THRN_STATE_CLOSING:
        self->mTimer = self->mTimer - 1;
        if (self->mTimer == 0) {
            JKRFileLoader* archive = *(JKRFileLoader**)((u8*)gGameContext + GAME_UI_ARCHIVE);
            tiles = (int)archive->getResource('SCH ', sThrnTilesResName);
            LoadBgCharData(*(int*)((u8*)gGraphicsMgr + 0x20), tiles, THRN_TILES_CLOSED, 0, THRN_TILES_DEST, THRN_TILES_SIZE);
            self->mState = THRN_STATE_CLOSED;
            Actor_PlaySound(self, 0x30015, 0);
        }
        /* fall through */
    case THRN_STATE_CLOSED:
        switch (self->mTrigger) {
        case THRN_TRIGGER_ACTOR:
            triggered = (u8)((Actor*)self)->v11();
            if (triggered != 0) {
                Actor_PlayJingle(self, 3);
                self->mState = THRN_STATE_TRIGGERED;
                self->mTimer = 8;
            }
            break;
        case THRN_TRIGGER_POOL:
        default:
            if (GetActorPool()[0x305c] == 1) {
                Actor_PlayJingle(self, 3);
                self->mTimer = 8;
                self->mState = THRN_STATE_TRIGGERED;
            }
            break;
        }
        break;
    case THRN_STATE_TRIGGERED:
        self->mTimer = self->mTimer - 1;
        if (self->mTimer == 0) {
            JKRFileLoader* archive = *(JKRFileLoader**)((u8*)gGameContext + GAME_UI_ARCHIVE);
            tiles = (int)archive->getResource('SCH ', sThrnTilesResName);
            LoadBgCharData(*(int*)((u8*)gGraphicsMgr + 0x20), tiles, THRN_TILES_HALF_OPEN, 0, THRN_TILES_DEST, THRN_TILES_SIZE);
            self->mState = THRN_STATE_OPENING;
            Actor_PlaySound(self, 0x30016, 0);
            self->mTimer = 2;
        }
        break;
    case THRN_STATE_OPENING:
        self->mTimer = self->mTimer - 1;
        if (self->mTimer == 0) {
            JKRFileLoader* archive = *(JKRFileLoader**)((u8*)gGameContext + GAME_UI_ARCHIVE);
            tiles = (int)archive->getResource('SCH ', sThrnTilesResName);
            LoadBgCharData(*(int*)((u8*)gGraphicsMgr + 0x20), tiles, THRN_TILES_OPEN, 0, THRN_TILES_DEST, THRN_TILES_SIZE);
            fn_802D7920(GetAreaManager(), 0); // the tiles no longer block
            ((Actor*)self)->field_11C = 0;
        }
        break;
    default:
        ((Actor*)self)->field_11C = 0;
        break;
    }
}

extern int* gGameContext;
extern int* gGraphicsMgr;
extern char sThrnTilesResName[];
u8* GetActorPool(void);
void LoadBgCharData(int, int, int, int, int, int);
int GetAreaManager(void);
void fn_802D7920(int, int);
extern "C" char sThrnTilesResName[];
extern "C" void fn_802AAEC0(int* param_1)
{
    param_1[0x8d] = param_1[0x24] & 0xff;
    if ((param_1[0x8d] == 0 && (u8)((Actor*)param_1)->v11()) ||
        (param_1[0x8d] != 0 && GetActorPool()[0x305c] == 1)) {
        JKRFileLoader* obj = *(JKRFileLoader**)((u8*)gGameContext + GAME_UI_ARCHIVE);
        int ret = (int)obj->getResource(0x53434820, sThrnTilesResName);
        LoadBgCharData(*(int*)((u8*)gGraphicsMgr + 0x20), ret, 0x180, 0, 0x40, 0xc0);
        fn_802D7920(GetAreaManager(), 0);
        *((u8*)param_1 + 0x11c) = 0;
    } else {
        fn_802D7920(GetAreaManager(), 1);
        param_1[0x8c] = 0;
        param_1[0x8e] = 0xf;
    }
}

extern "C" void fn_802AAFB0(void)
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

