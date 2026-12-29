#include "Game/RegionalOffsets.h"
#include "Game/Actor.h"
#include "Game/ItemBase.h"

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

struct PukuResMgr {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void* get(u32 type, const char* name);
};
struct PukuGameRes { u8 pad[GAME_UI_ARCHIVE]; PukuResMgr* res; };
extern "C" PukuGameRes* gGameContext;
extern "C" void* gGraphicsMgr;
extern "C" char sEnemyBoth2SobName_8046CA50[];
extern "C" char lbl_804668A8[];
extern "C" void Map_DrawSpriteFrame(void* layer, void* pos, void* res, s32 id, f32 sx, f32 sy, DrawRec* rec);
extern "C" void Actor_SyncSpriteToGba(void* a, s32 room, void* pos, s32 id, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g);


extern "C" char lbl_804A8418[];
extern "C" void __dt__5ActorFv(Actor*, s32);
extern "C" Actor* fn_802AF32C(Actor* p, s16 n) {
	if (p != nullptr) {
		*(void**)p = lbl_804A8418;
		__dt__5ActorFv(p, 0);
		if (n > 0) {
			operator delete(p);
		}
	}
	return p;
}

/* Draws the actor's "enemy_both2_sob" sprite: kinds 2-6 (+0x238) only send their frame to
 * the GBA screen; any other kind also draws it on the TV when in a TV room (< 8). */
extern "C" void EnemyBoth2_Draw(Actor* thisObj) {
	u8* self = (u8*)thisObj;
	DrawRec rec;
	s32 flipped = *(s32*)(self + 0x23c) != 0;
	if (*(s32*)(self + 0x238) == 2) {
		Actor_SyncSpriteToGba(*(void**)(self + 0x198), *(s32*)(self + 4), self + 0xc, 0x1c2, flipped != 0, 2, -1, 1, 0, 0);
	} else if (*(s32*)(self + 0x238) == 3) {
		Actor_SyncSpriteToGba(*(void**)(self + 0x198), *(s32*)(self + 4), self + 0xc, *(s32*)(self + 0x234) + 0x2d5, flipped != 0, 2, -1, 1, 0, 0);
	} else if (*(s32*)(self + 0x238) == 4) {
		Actor_SyncSpriteToGba(*(void**)(self + 0x198), *(s32*)(self + 4), self + 0xc, *(s32*)(self + 0x234) + 0x2ee, flipped != 0, 2, -1, 1, 0, 0);
	} else if (*(s32*)(self + 0x238) == 5) {
		Actor_SyncSpriteToGba(*(void**)(self + 0x198), *(s32*)(self + 4), self + 0xc, *(s32*)(self + 0x234) + 0x2f7, flipped != 0, 2, -1, 1, 0, 0);
	} else if (*(s32*)(self + 0x238) == 6) {
		Actor_SyncSpriteToGba(*(void**)(self + 0x198), *(s32*)(self + 4), self + 0xc, *(s32*)(self + 0x234) + 0x129, flipped != 0, 2, -1, 1, 0, 0);
	} else {
		s32 frame = *(s32*)(self + 0x234) + 0x70;
		if (*(s32*)(self + 4) < 8) {
			void* sprite = gGameContext->res->get('SOB ', sEnemyBoth2SobName_8046CA50);
			Map_DrawSpriteFrame(*(void**)((u8*)gGraphicsMgr + 0x20), self + 0xc, sprite, frame, 1.0f, 1.0f, &rec);
		}
		Actor_SyncSpriteToGba(*(void**)(self + 0x198), *(s32*)(self + 4), self + 0xc, *(s32*)(self + 0x234) + 0x70, flipped != 0, 2, -1, 1, 0, 0);
	}
}

extern "C" void fn_802AF6B0(Actor* thisObj) {
	u8* p = (u8*)thisObj;
	*(s32*)(p + 0x230) -= 1;
	if (*(s32*)(p + 0x230) != 0) {
		return;
	}
	if (*(s32*)(p + 0x238) == 2) {
		*(u8*)(p + 0x11c) = 0;
		return;
	}
	*(s32*)(p + 0x230) = 2;
	*(s32*)(p + 0x234) += 1;
	if (*(s32*)(p + 0x238) == 4) {
		*(s32*)(p + 0x230) = 4;
		if (*(s32*)(p + 0x234) < 7) {
			return;
		}
		*(u8*)(p + 0x11c) = 0;
		return;
	}
	if (*(s32*)(p + 0x234) >= 4 && *(s32*)(p + 0x238) == 6) {
		*(u8*)(p + 0x11c) = 0;
		return;
	}
	if (*(s32*)(p + 0x234) < 8) {
		return;
	}
	if (*(s32*)(p + 0x238) == 1) {
		*(s32*)(p + 0x240) += 1;
		if (*(s32*)(p + 0x240) >= 8) {
			*(u8*)(p + 0x11c) = 0;
			return;
		}
		*(s32*)(p + 0x234) = 0;
		return;
	}
	*(u8*)(p + 0x11c) = 0;
}

extern "C" void fn_802AF78C(Actor* thisObj) {
	u8* p = (u8*)thisObj;
	*(u32*)(p + 0x238) = *(u32*)(p + 0x90) & 0x3f;
	*(u32*)(p + 0x23c) = (*(u32*)(p + 0x90) >> 7) & 0x1f;
	*(s32*)(p + 0x234) = 0;
	if (*(s32*)(p + 0x238) == 2) {
		*(s32*)(p + 0x230) = 10;
	} else if (*(s32*)(p + 0x238) == 4) {
		*(s32*)(p + 0x230) = 4;
	} else {
		*(s32*)(p + 0x230) = 2;
	}
	*(s32*)(p + 0x240) = 0;
}

extern "C" void __register_global_object(void* obj, void* dtor, void* reg);
extern "C" void fn_802AF7EC(void)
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

