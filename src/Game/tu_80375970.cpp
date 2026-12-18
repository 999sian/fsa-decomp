#include "Game/Actor.h"

struct SwtcVec2 {
    f32 x, y;
    SwtcVec2() {}
    SwtcVec2(f32 x_, f32 y_) { set(x_, y_); }
    void set(f32 x_, f32 y_) {
        x = x_;
        y = y_;
    }
    void set(const SwtcVec2& o) {
        x = o.x;
        y = o.y;
    }
    void add(const SwtcVec2& o) {
        x += o.x;
        y += o.y;
    }
};

struct SwtcBox2 {
    SwtcVec2 i, f;
    SwtcBox2() {}
    SwtcBox2(const SwtcBox2& o) {
        i.set(o.i);
        f.set(o.f);
    }
    void addPos(const SwtcVec2& p) {
        i.add(p);
        f.add(p);
    }
};


struct SwtcActorPool {
    s32 unk_0;
    s32 unk_4;
    u8* mActors[0x400];
    s32 mCount;

    s32 getCount() { return mCount; }
    u8* getActor(s32 index) { return mActors[index]; }
};

extern "C" void __dt__5ActorFv(void* this_, int how);
extern "C" void __dl__FPv(void* p);
extern "C" void fn_801EE434(void);
extern "C" void* GetParticleSystem(void);
extern "C" void forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(int a, int b);
extern char lbl_804AE678[];
extern "C" void* GetActorPool(void);
extern "C" void* fn_802D6A9C(void);
extern "C" unsigned char fn_802D800C(void* mgr, unsigned int kind);
extern "C" void fn_802A3948(void* mgr, void* pos, unsigned int room, int value, int kind);
extern "C" void fn_802A3884(void* mgr, void* pos, unsigned int room, int value, int kind);
extern unsigned int lbl_80475138[];
extern void* lbl_8053AC98;
extern "C" void fn_80239914(void* box, s32 room, s32 handle);
extern "C" u8* fn_8020D58C(void);
extern "C" void fn_8020D7D0(void* entry, s32 handle);
extern "C" u8* ActorPool_GetByHandle(void* mgr, s32 id);
extern "C" s32 fn_8023BA68(void* box, s32 room, void* pos, s32 a);
extern "C" s32 fn_801F8108(void* actor, u32 type, s32 handle, f32 radius);
extern "C" void fn_802D78B4(void* mgr, s32 bit, u8 set);
extern "C" s32 SpawnParticleEffect(s32 room, void* pos, f32 scale, s32 id, s32 a, s32 b, s32 c, s32 d, s32 e);
extern "C" void fn_801F0E34(void* actor, u32 a, s32 b);
extern const f32 lbl_80542F20;
extern const f32 lbl_80542F24;
extern "C" void __dt__5ActorFv(void* p, int how);
extern "C" void fn_80375970(int param_1) {
    if (*(unsigned int*)(param_1 + 0x230) != 0) {
        void* emitter_mgr = GetParticleSystem();
        forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(
            *(int*)((char*)emitter_mgr + 0xc),
            *(unsigned int*)(param_1 + 0x230)
        );
        *(unsigned int*)(param_1 + 0x230) = 0;
    }
    *(char*)(param_1 + 0x11c) = 0;
}

// Toggle the switch when an arrow hits it and maintain its active particle effect.
extern "C" void fn_803759C4(u8* arrowSwitch) {
    SwtcVec2 position(*(f32*)(arrowSwitch + 0xc), *(f32*)(arrowSwitch + 0x10));
    SwtcBox2 worldBounds(*(SwtcBox2*)(arrowSwitch + 0x60));
    worldBounds.addPos(position);
    fn_80239914(&worldBounds, *(s32*)(arrowSwitch + 4), *(s32*)(arrowSwitch + 0x198));
    {
        s32 switchHandle = *(s32*)(arrowSwitch + 0x198);
        u8* hitRectManager = fn_8020D58C();
        fn_8020D7D0(hitRectManager + 4 + hitRectManager[0] * 0x784, switchHandle);
    }
    s32 latchedArrowHandle = *(s32*)(arrowSwitch + 0x250);
    if (latchedArrowHandle != -1) {
        u8* arrow = ActorPool_GetByHandle(GetActorPool(), latchedArrowHandle);
        if (arrow != 0 && *(u32*)(arrow + 0x1a0) == 'ARRW') {
            return;
        }
        *(s32*)(arrowSwitch + 0x250) = -1;
    }
    switch (*(s32*)(arrowSwitch + 0x234)) {
    case 0:
        if (*(s32*)(arrowSwitch + 0x238) != 0) {
            *(s32*)(arrowSwitch + 0x238) -= 1;
        } else {
            fn_8023BA68(&worldBounds, *(s32*)(arrowSwitch + 4), &position, 1);
            s32 overlappingArrowHandle = fn_801F8108(arrowSwitch, 'ARRW', -1, lbl_80542F24);
            if (overlappingArrowHandle >= 0) {
                u8* arrow = ActorPool_GetByHandle(GetActorPool(), overlappingArrowHandle);
                if (arrow != 0 && *(u32*)(arrow + 0x1a0) == 'ARRW') {
                    arrowSwitch[0x244] ^= 1;
                    *(s32*)(arrowSwitch + 0x250) = overlappingArrowHandle;
                    if (*(s32*)(arrowSwitch + 0x23c) >= 3) {
                        void* stage = fn_802D6A9C();
                        u8 switchOn = *(volatile u8*)(arrowSwitch + 0x244);
                        fn_802D78B4(stage, *(s32*)(arrowSwitch + 0x248), switchOn);
                    }
                    if (*(s32*)(arrowSwitch + 0x23c) == 0 || *(s32*)(arrowSwitch + 0x23c) == 4) {
                        ((Actor*)arrowSwitch)->v10(0xff, 1);
                        fn_802A3948(lbl_8053AC98, arrowSwitch + 0xc, 0, *(s32*)(arrowSwitch + 4), 0x35);
                        SpawnParticleEffect(*(s32*)(arrowSwitch + 4), arrowSwitch + 0xc, lbl_80542F20, 0x181, 0, 0, 0, 0, 1);
                        fn_801F0E34(arrowSwitch, 0x3008f, 0);
                        *(s32*)(arrowSwitch + 0x234) = 2;
                    } else {
                        if (*(s32*)(arrowSwitch + 0x23c) == 2) {
                            *(s32*)(arrowSwitch + 0x234) = 1;
                            *(s32*)(arrowSwitch + 0x238) = *(s32*)(arrowSwitch + 0x24c);
                        } else {
                            *(s32*)(arrowSwitch + 0x238) = 0x19;
                        }
                        if (arrowSwitch[0x244] == 0) {
                            ((Actor*)arrowSwitch)->v10(0xff, 0);
                            fn_802A3884(lbl_8053AC98, arrowSwitch + 0xc, 0, *(s32*)(arrowSwitch + 4), 0xac);
                        } else {
                            ((Actor*)arrowSwitch)->v10(0xff, 1);
                            fn_802A3948(lbl_8053AC98, arrowSwitch + 0xc, 0, *(s32*)(arrowSwitch + 4), 0x35);
                            SpawnParticleEffect(*(s32*)(arrowSwitch + 4), arrowSwitch + 0xc, lbl_80542F20, 0x181, 0, 0, 0, 0, 1);
                            fn_801F0E34(arrowSwitch, 0x3008f, 0);
                        }
                    }
                }
            }
        }
        break;
    case 1:
        if (*(s32*)(arrowSwitch + 0x238) != 0) {
            *(s32*)(arrowSwitch + 0x238) -= 1;
            if (*(s32*)(arrowSwitch + 0x238) == 0) {
                *(s32*)(arrowSwitch + 0x234) = 0;
                ((Actor*)arrowSwitch)->v10(0xff, 0);
                fn_802A3884(lbl_8053AC98, arrowSwitch + 0xc, 0, *(s32*)(arrowSwitch + 4), 0xac);
                arrowSwitch[0x244] = 0;
            }
        }
        break;
    case 2:
        arrowSwitch[0x244] = 1;
        break;
    }
    if (arrowSwitch[0x244] == 1) {
        if (*(u32*)(arrowSwitch + 0x230) == 0) {
            *(u32*)(arrowSwitch + 0x230) = SpawnParticleEffect(*(s32*)(arrowSwitch + 4), arrowSwitch + 0xc, lbl_80542F20, 0x182, 0, 0, 0, 0, 1);
        }
    } else {
        if (*(u32*)(arrowSwitch + 0x230) != 0) {
            void* particleSystem = GetParticleSystem();
            forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(*(int*)((char*)particleSystem + 0xc), *(u32*)(arrowSwitch + 0x230));
            *(u32*)(arrowSwitch + 0x230) = 0;
        }
    }
}

extern "C" void* fn_80375DBC(void* param_1, short param_2) {
    if (param_1 != 0) {
        *(void**)param_1 = (void*)lbl_804AE678;
        void* val = *(void**)((char*)param_1 + 0x230);
        if (val != 0) {
            ((void (*)(void*))fn_801EE434)(val);
            *(void**)((char*)param_1 + 0x230) = 0;
        }
        __dt__5ActorFv(param_1, 0);
        if (param_2 > 0) {
            __dl__FPv(param_1);
        }
    }
    return param_1;
}

extern "C" void* GetActorPool(void);
extern "C" void* fn_802D6A9C(void);
extern "C" unsigned char fn_802D800C(void* mgr, unsigned int kind);
extern "C" void fn_802A3948(void* mgr, void* pos, unsigned int room, int value, int kind);
extern unsigned int lbl_80475138[];
extern void* lbl_8053AC98;
// A lock's spawn parameter holds four 5-bit switch numbers (see lbl_80475138) and, at the top, its own.
static inline u32 GetLockSwitchNo(u32 param, s32 index) {
    return (param >> lbl_80475138[index]) & 0x1f;
}

// Turns the switch on when one of the lock's switch numbers is its own and the lock's is set.
static inline void CheckLockParam(char* arrowSwitch, u32 param) {
    u32 lockNo = param >> 27;
    for (s32 i = 0; i < 4; i++) {
        if (*(u32*)(arrowSwitch + 0x248) == GetLockSwitchNo(param, i)) {
            *(u32*)(arrowSwitch + 0x254) = lockNo;
            if (fn_802D800C(fn_802D6A9C(), *(u32*)(arrowSwitch + 0x254))) {
                fn_802A3948(lbl_8053AC98, arrowSwitch + 0xc, 0, *(s32*)(arrowSwitch + 4), 0x35);
                *(u32*)(arrowSwitch + 0x234) = 2;
                break;
            }
        }
    }
}

extern "C" void fn_80375E38(char* param_1) {
    s32 i;
    u32 bits;
    s32 count = ((SwtcActorPool*)GetActorPool())->getCount();
    for (i = 0; i < count; i++) {
        u8* actor = ((SwtcActorPool*)GetActorPool())->getActor(i);
        if (actor != 0 && (*(u32*)(actor + 0x1a0) == 'SWT4' || *(u32*)(actor + 0x1a0) == 'LOSW')
            && *(s32*)(param_1 + 0x170) == *(s32*)(actor + 0x170)) {
            bits = *(u32*)(actor + 0x90);
            u32 kind = bits >> 27;
            for (s32 j = 0; j < 4; j++) {
                if (*(u32*)(param_1 + 0x248) == GetLockSwitchNo(bits, j)) {
                    *(u32*)(param_1 + 0x254) = kind;
                    if (fn_802D800C(fn_802D6A9C(), *(u32*)(param_1 + 0x254))) {
                        fn_802A3948(lbl_8053AC98, param_1 + 0xc, 0, *(s32*)(param_1 + 4), 0x35);
                        *(u32*)(param_1 + 0x234) = 2;
                        break;
                    }
                }
            }
        }
    }
}

extern void* lbl_8053AAF8;
extern "C" unsigned char fn_802D7888(void* mgr, unsigned int id);
extern "C" unsigned char fn_80138A30(void* game);
extern "C" void fn_802A3884(void* mgr, void* pos, unsigned int room, int value, int kind);
extern "C" void fn_80375F3C(int param_1) {
    unsigned char cVar5;
    int bVar2;
    void* mgr;

    *(float*)(param_1 + 0xc) += 8.0f;
    *(float*)(param_1 + 0x10) += 8.0f;
    *(float*)(param_1 + 0x3c) = 0.0f;
    *(float*)(param_1 + 0x40) = 0.0f;
    *(float*)(param_1 + 0x44) = 0.0f;
    *(float*)(param_1 + 0x60) = -8.5f;
    *(float*)(param_1 + 0x64) = -8.5f;
    *(float*)(param_1 + 0x68) = 8.5f;
    *(float*)(param_1 + 0x6c) = 8.5f;
    *(float*)(param_1 + 0x80) = -8.0f;
    *(float*)(param_1 + 0x84) = -8.0f;
    *(float*)(param_1 + 0x88) = 8.0f;
    *(float*)(param_1 + 0x8c) = 8.0f;
    *(int*)(param_1 + 0x250) = -1;
    *(unsigned int*)(param_1 + 0x24c) = *(unsigned int*)(param_1 + 0x90) & 0xfff;
    *(unsigned int*)(param_1 + 0x23c) = (*(unsigned int*)(param_1 + 0x90) >> 12) & 7;
    *(unsigned int*)(param_1 + 0x248) = *(unsigned int*)(param_1 + 0x90) >> 27;
    *(unsigned int*)(param_1 + 0x240) = (*(unsigned int*)(param_1 + 0x90) >> 25) & 3;
    *(unsigned int*)(param_1 + 0x238) = 0;
    ((Actor*)param_1)->v10( 0xff, 0);
    *(unsigned char*)(param_1 + 0x244) = 0;
    *(unsigned int*)(param_1 + 0x234) = 0;
    *(unsigned int*)(param_1 + 0x230) = 0;

    cVar5 = (unsigned char)fn_80138A30(lbl_8053AAF8);
    bVar2 = 0;
    if (*(int*)(param_1 + 0x240) == 0) {
        bVar2 = 1;
    } else if (*(int*)(param_1 + 0x240) == 1) {
        if (cVar5 != 2) {
            bVar2 = 1;
        }
    } else if (*(int*)(param_1 + 0x240) == 2) {
        if (1 < (unsigned char)(cVar5 - 2U)) {
            bVar2 = 1;
        }
    } else if (*(int*)(param_1 + 0x240) == 3) {
        bVar2 = 1;
    }
    if (bVar2 == 1) {
        if (*(int*)(param_1 + 0x23c) >= 3) {
            mgr = fn_802D6A9C();
            if (fn_802D7888(mgr, *(unsigned int*)(param_1 + 0x248)) == 1) {
                fn_802A3948(lbl_8053AC98, (void*)(param_1 + 0xc), 0, *(int*)(param_1 + 4), 0x35);
                ((Actor*)param_1)->v10( 0xff, 1);
                if (*(int*)(param_1 + 0x23c) == 4) {
                    *(unsigned int*)(param_1 + 0x234) = 2;
                } else {
                    *(unsigned char*)(param_1 + 0x244) = 1;
                }
                return;
            }
        }
        fn_802A3884(lbl_8053AC98, (void*)(param_1 + 0xc), 0, *(int*)(param_1 + 4), 0xac);
    } else {
        fn_802A3948(lbl_8053AC98, (void*)(param_1 + 0xc), 0, *(int*)(param_1 + 4), 0x35);
        ((Actor*)param_1)->v10( 0xff, 1);
        *(unsigned int*)(param_1 + 0x234) = 2;
        *(unsigned char*)(param_1 + 0x244) = 1;
    }
}

extern "C" void __ct__17JASGenericMemPoolFv(void*);
extern "C" void __register_global_object(void*, void (*)(void*), void*);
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
extern "C" void fn_80376170(void) {
    static unsigned int c0[3], c1[3], c2[3], c3[3], c4[3], c5[3], c6[3], c7[3], c8[3];
    if (__init__memPool___58JASPoolAllocObject_MultiThreaded_Q28JASTrack11TChannelMgr == 0) {
        __ct__17JASGenericMemPoolFv(memPool___58JASPoolAllocObject_MultiThreaded_Q28JASTrack11TChannelMgr);
        __register_global_object(memPool___58JASPoolAllocObject_MultiThreaded_Q28JASTrack11TChannelMgr, __dt__50JASMemPool_MultiThreaded_Q28JASTrack11TChannelMgrFv, c0);
        __init__memPool___58JASPoolAllocObject_MultiThreaded_Q28JASTrack11TChannelMgr = 1;
    }
    if (__init__memPool___43JASPoolAllocObject_MultiThreaded_8JASTrack == 0) {
        __ct__17JASGenericMemPoolFv(memPool___43JASPoolAllocObject_MultiThreaded_8JASTrack);
        __register_global_object(memPool___43JASPoolAllocObject_MultiThreaded_8JASTrack, __dt__35JASMemPool_MultiThreaded_8JASTrackFv, c1);
        __init__memPool___43JASPoolAllocObject_MultiThreaded_8JASTrack = 1;
    }
    if (__init__memPool___46JASPoolAllocObject_MultiThreaded_10JASChannel == 0) {
        __ct__17JASGenericMemPoolFv(memPool___46JASPoolAllocObject_MultiThreaded_10JASChannel);
        __register_global_object(memPool___46JASPoolAllocObject_MultiThreaded_10JASChannel, __dt__38JASMemPool_MultiThreaded_10JASChannelFv, c2);
        __init__memPool___46JASPoolAllocObject_MultiThreaded_10JASChannel = 1;
    }
    if (__init__memPool___37JASPoolAllocObject_15JASPoolObj3_FSA == 0) {
        __ct__17JASGenericMemPoolFv(memPool___37JASPoolAllocObject_15JASPoolObj3_FSA);
        __register_global_object(memPool___37JASPoolAllocObject_15JASPoolObj3_FSA, __dt__29JASMemPool_15JASPoolObj3_FSAFv, c3);
        __init__memPool___37JASPoolAllocObject_15JASPoolObj3_FSA = 1;
    }
    if (__init__memPool___37JASPoolAllocObject_15JASPoolObj4_FSA == 0) {
        __ct__17JASGenericMemPoolFv(memPool___37JASPoolAllocObject_15JASPoolObj4_FSA);
        __register_global_object(memPool___37JASPoolAllocObject_15JASPoolObj4_FSA, __dt__29JASMemPool_15JASPoolObj4_FSAFv, c4);
        __init__memPool___37JASPoolAllocObject_15JASPoolObj4_FSA = 1;
    }
    if (__init__memPool___30JASPoolAllocObject_9JAIStream == 0) {
        __ct__17JASGenericMemPoolFv(memPool___30JASPoolAllocObject_9JAIStream);
        __register_global_object(memPool___30JASPoolAllocObject_9JAIStream, __dt__22JASMemPool_9JAIStreamFv, c5);
        __init__memPool___30JASPoolAllocObject_9JAIStream = 1;
    }
    if (__init__memPool___35JASPoolAllocObject_13JAISoundChild == 0) {
        __ct__17JASGenericMemPoolFv(memPool___35JASPoolAllocObject_13JAISoundChild);
        __register_global_object(memPool___35JASPoolAllocObject_13JAISoundChild, __dt__27JASMemPool_13JAISoundChildFv, c6);
        __init__memPool___35JASPoolAllocObject_13JAISoundChild = 1;
    }
    if (__init__memPool___27JASPoolAllocObject_6JAISeq == 0) {
        __ct__17JASGenericMemPoolFv(memPool___27JASPoolAllocObject_6JAISeq);
        __register_global_object(memPool___27JASPoolAllocObject_6JAISeq, __dt__19JASMemPool_6JAISeqFv, c7);
        __init__memPool___27JASPoolAllocObject_6JAISeq = 1;
    }
    if (__init__memPool___26JASPoolAllocObject_5JAISe == 0) {
        __ct__17JASGenericMemPoolFv(memPool___26JASPoolAllocObject_5JAISe);
        __register_global_object(memPool___26JASPoolAllocObject_5JAISe, __dt__18JASMemPool_5JAISeFv, c8);
        __init__memPool___26JASPoolAllocObject_5JAISe = 1;
    }
}

