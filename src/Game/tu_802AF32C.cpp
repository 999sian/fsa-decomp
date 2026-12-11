#include "Game/Actor.h"
#include "Game/ItemBase.h"
#include "JSystem/JAudio/JASFakeMatchFSA.h"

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
struct PukuGameRes { u8 pad[0xa4]; PukuResMgr* res; };
extern "C" PukuGameRes* lbl_8053AAF8;
extern "C" void* lbl_8053AB10;
extern "C" char lbl_8046CA50[];
extern "C" char lbl_804668A8[];
extern "C" void fn_802F86CC(void* layer, void* pos, void* res, s32 id, f32 sx, f32 sy, DrawRec* rec);
extern "C" void fn_803075AC(void* a, s32 room, void* pos, s32 id, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g);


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

extern "C" void fn_802AF38C(Actor* thisObj) {
	u8* p = (u8*)thisObj;
	DrawRec rec;
	s32 flag = *(s32*)(p + 0x23c) != 0;
	if (*(s32*)(p + 0x238) == 2) {
		fn_803075AC(*(void**)(p + 0x198), *(s32*)(p + 4), p + 0xc, 0x1c2, flag != 0, 2, -1, 1, 0, 0);
	} else if (*(s32*)(p + 0x238) == 3) {
		fn_803075AC(*(void**)(p + 0x198), *(s32*)(p + 4), p + 0xc, *(s32*)(p + 0x234) + 0x2d5, flag != 0, 2, -1, 1, 0, 0);
	} else if (*(s32*)(p + 0x238) == 4) {
		fn_803075AC(*(void**)(p + 0x198), *(s32*)(p + 4), p + 0xc, *(s32*)(p + 0x234) + 0x2ee, flag != 0, 2, -1, 1, 0, 0);
	} else if (*(s32*)(p + 0x238) == 5) {
		fn_803075AC(*(void**)(p + 0x198), *(s32*)(p + 4), p + 0xc, *(s32*)(p + 0x234) + 0x2f7, flag != 0, 2, -1, 1, 0, 0);
	} else if (*(s32*)(p + 0x238) == 6) {
		fn_803075AC(*(void**)(p + 0x198), *(s32*)(p + 4), p + 0xc, *(s32*)(p + 0x234) + 0x129, flag != 0, 2, -1, 1, 0, 0);
	} else {
		s32 frame = *(s32*)(p + 0x234) + 0x70;
		if (*(s32*)(p + 4) < 8) {
			void* res = lbl_8053AAF8->res->get(0x534F4220, lbl_8046CA50);
			fn_802F86CC(*(void**)((u8*)lbl_8053AB10 + 0x20), p + 0xc, res, frame, 1.0f, 1.0f, &rec);
		}
		fn_803075AC(*(void**)(p + 0x198), *(s32*)(p + 4), p + 0xc, *(s32*)(p + 0x234) + 0x70, flag != 0, 2, -1, 1, 0, 0);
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
extern "C" void fn_802AF7EC(void) {
	static u8 __init__memPool_58[1];
	if (__init__memPool_58[0] == 0) {
		__register_global_object(&JASPoolAllocObject_MultiThreaded<JASTrack::TChannelMgr>::memPool_, 0, 0);
		__init__memPool_58[0] = 1;
	}
}

