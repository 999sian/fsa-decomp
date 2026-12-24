#define GAME_ACTOR_USE_SDK_VEC
#include "Game/Actor.h"
#include "JSystem/JGeometry/Box.h"

extern "C" void fn_80230498(s32, const JGeometry::TVec3f&, s32, s32, s32, s32, s32);
extern "C" char lbl_804AE230[];
extern "C" void __dt__5ActorFv(Actor*, s32);
extern "C" u8* lbl_8053AAF8;
extern "C" u8* lbl_8053AB10;
extern "C" f32 lbl_80542CE4;
extern "C" f32 lbl_80542CD8;
extern "C" f32 lbl_80542CDC;
extern "C" f32 lbl_80542CE0;
extern "C" f32 lbl_80542CE8;
extern "C" f32 lbl_80542CEC;
extern "C" f32 lbl_80542CF0;
extern "C" f32 lbl_80542CF4;
extern "C" f32 lbl_80542CF8;
extern "C" f32 lbl_80542CFC;
extern "C" f32 lbl_80542D00;
extern "C" void fn_8036CBBC(Actor*);
extern "C" s32 fn_80239470(void*, u32, void*);
extern "C" void fn_80239914(void*, u32, void*);
extern "C" void* GetPlayerPosition(s32);
extern "C" void fn_8023DFF4(s32, const JGeometry::TVec3f&);
extern "C" u8 fn_8023077C(void);
extern "C" void fn_801F0E34(Actor*, s32, s32);
extern "C" void* GetActorPool(void);
extern "C" void* ActorPool_GetByHandle(void*, s32);
extern "C" const char lbl_80474EAC[];
extern "C" void fn_802F86CC(void*, void*, void*, s32, s32, f32, f32);
extern "C" void fn_803075AC(void*, s32, void*, s32, s32, s32, s32, s32, s32, s32);

class SobResMgr {
public:
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void* vf18(u32 type, const char* name);
};
extern "C" Actor* fn_8036CB5C(Actor* p, s16 n) {
    if (p) {
        *(void**)p = lbl_804AE230;
        __dt__5ActorFv(p, 0);
        if (n > 0) operator delete(p);
    }
    return p;
}

extern "C" u8 fn_80230534(s32);
extern "C" void fn_80230FD0(s32, s32);
extern "C" s32 lbl_80474E70[];
extern "C" void fn_8036CBBC(Actor* this_) {
    u8* p = (u8*)this_;
    JGeometry::TVec3f pos;
    JGeometry::TVec3f hold;
    JGeometry::TVec3f next;
    s32 i;
    if (*(s32*)(p+0x25c) >= 0) {
        if (*(s32*)(p+0x25c) < 4) {
            if (fn_8023077C()) {
                *(s32*)(p+0x25c) = 4;
                *(s32*)(p+0x258) = 50;
                *(s32*)(p+0x260) = 0;
                for (i=0;i<4;i++) {
                    pos = *(JGeometry::TVec3f*)GetPlayerPosition(i);
                    fn_80230498(i,pos+JGeometry::TVec3f(0.0f,7.0f,0.0f),0x2e2,0xff,-0x80,-0x80,1);
                }
            }
        } else if (*(s32*)(p+0x260)==0 && *(s32*)(p+0x258)>30) {
            for (i=0;i<4;i++) {
                hold = *(JGeometry::TVec3f*)GetPlayerPosition(i);
                fn_80230498(i,hold,0x2e2,0xff,-0x80,-0x80,1);
            }
        } else if (*(s32*)(p+0x260)<13) {
            if (*(s32*)(p+0x258)==0) {
                ++*(s32*)(p+0x260);
                *(s32*)(p+0x258) = lbl_80474E70[*(s32*)(p+0x260)];
                for(i=0;i<4;i++) {
                    next = *(JGeometry::TVec3f*)GetPlayerPosition(i);
                    fn_80230498(i,next,*(s32*)(p+0x260)+0xdb,0xff,-0x80,-0x80,1);
                    if (*(s32*)(p+0x260)==1) fn_80230FD0(i,0x10001);
                }
                if (*(s32*)(p+0x260)==13) *(s32*)(p+0x258)=25;
            }
        } else if (*(s32*)(p+0x258)==0) {
            if (fn_80230534(0)) *(s32*)(p+0x25c)=-1;
        } else if (*(s32*)(p+0x258)==15) {
            this_->v10(0xff,1);
        }
    }
}

extern "C" void fn_8036CE58(Actor* this_) {
    u8* p = (u8*)this_;
    s32 id = *(s32*)(p + 0x24c) + 0x147;
    if (*(s32*)(p + 4) < 8) {
        SobResMgr* mgr = *(SobResMgr**)(lbl_8053AAF8 + 0xa4);
        void* res = mgr->vf18('SOB ', lbl_80474EAC);
        fn_802F86CC(*(void**)(lbl_8053AB10 + 0x20), p + 0x24, res, id, 0, lbl_80542CE4, lbl_80542CE4);
    }
    fn_803075AC(*(void**)(p + 0x198), *(s32*)(p + 4), p + 0x24, *(s32*)(p + 0x24c) + 0x147, 0, 1, -1, 0, 0, 0);
}


struct Psw2Group {
    u8 pad[0x234];
    s32 ids[3]; // 0x234
};
struct Psw2 : Actor {
    bool isGroupReady() {
        s32 i;
        if ((field_90 >> 4) & 3) return false;
        for (i = 0; i < 3; i++) {
            char* member = (char*)ActorPool_GetByHandle(GetActorPool(), ((Psw2Group*)this)->ids[i]);
            if (*(f32*)(member + 0x254) < 8.0f) return false;
        }
        for (i = 0; i < 3; i++) {
            char* member = (char*)ActorPool_GetByHandle(GetActorPool(), ((Psw2Group*)this)->ids[i]);
            *(u8*)(member + 0x250) = 1;
        }
        return true;
    }
};

#pragma opt_propagation on
#pragma opt_common_subs off
// Moves the pressure switch under a player and activates it when its group is ready.
extern "C" void fn_8036CF1C(Actor* pressureSwitch) {
    u8* actorBytes = (u8*)pressureSwitch;
    JGeometry::TBox2f contactBox = *(JGeometry::TBox2f*)(actorBytes + 0x60);
    JGeometry::TVec3f effectPos;
    JGeometry::TVec3f triggeringPlayerPos;
    contactBox.addPos(*(JGeometry::TVec2f*)(actorBytes + 0xc));
    pressureSwitch->mVel.x = 0.0f;
    pressureSwitch->mVel.y = 0.0f;
    pressureSwitch->mVel.z = 0.0f;
    if (*(s32*)(actorBytes + 0x258) > 0) --*(s32*)(actorBytes + 0x258);
    fn_8036CBBC(pressureSwitch);
    s32 playerIndex = fn_80239470(&contactBox, pressureSwitch->mRoom, *(void**)(actorBytes + 0x198));
    if (playerIndex >= 0) {
        fn_80239914(&contactBox, pressureSwitch->mRoom, *(void**)(actorBytes + 0x198));
        f32 horizontalOffset = pressureSwitch->mPos.x - ((JGeometry::TVec3f*)GetPlayerPosition(playerIndex))->x;
        if (__fabsf(horizontalOffset) >= 2.0f) {
            JGeometry::TVec3f recenterOffset(horizontalOffset, 0.0f, 0.0f);
            fn_8023DFF4(playerIndex, recenterOffset);
        }
        if (*(u8*)(actorBytes + 0x250) != 0) {
            *(f32*)(actorBytes + 0x254) = 8.0f;
            pressureSwitch->mPos.y = pressureSwitch->field_24.y + *(f32*)(actorBytes + 0x254);
        } else if (*(f32*)(actorBytes + 0x254) >= 4.0f) {
            *(f32*)(actorBytes + 0x254) += 0.1f;
            if (*(f32*)(actorBytes + 0x254) >= 8.0f) {
                *(f32*)(actorBytes + 0x254) = 8.0f;
                if (((Psw2*)pressureSwitch)->isGroupReady() == true) {
                    *(u8*)(actorBytes + 0x250) = 1;
                    fn_801F0E34(pressureSwitch, 0x3004b, 0);
                    pressureSwitch->mPos.y = pressureSwitch->field_24.y + *(f32*)(actorBytes + 0x254);
                    pressureSwitch->mVel.x = 0.0f;
                    pressureSwitch->mVel.y = 4.0f;
                    pressureSwitch->mVel.z = 0.0f;
                    if (fn_8023077C()) {
                        *(s32*)(actorBytes + 0x258) = 50;
                        *(s32*)(actorBytes + 0x25c) = 4;
                        *(s32*)(actorBytes + 0x260) = 0;
                        for (s32 effectPlayer = 0; effectPlayer < 4; effectPlayer++) {
                            effectPos = *(JGeometry::TVec3f*)GetPlayerPosition(effectPlayer);
                            fn_80230498(effectPlayer, effectPos + JGeometry::TVec3f(0.0f, 7.0f, 0.0f), 0x2e2, 0xff, -0x80, -0x80, 1);
                        }
                    } else *(s32*)(actorBytes + 0x25c) = 0;
                }
            } else pressureSwitch->mPos.y = 4.0f + pressureSwitch->field_24.y;
        } else {
            if (*(f32*)(actorBytes + 0x254) <= 0.0f) {
                *(JGeometry::TVec3f*)(actorBytes + 0x240) = *(JGeometry::TVec3f*)(actorBytes + 0xc);
                *(f32*)(actorBytes + 0x244) += 16.0f;
                triggeringPlayerPos = *(JGeometry::TVec3f*)GetPlayerPosition(playerIndex);
                fn_8023DFF4(playerIndex, *(JGeometry::TVec3f*)(actorBytes + 0x240) - triggeringPlayerPos);
            }
            *(f32*)(actorBytes + 0x254) += 0.25f;
            pressureSwitch->mVel.x = 0.0f;
            pressureSwitch->mVel.y = 0.25f;
            pressureSwitch->mVel.z = 0.0f;
            pressureSwitch->mPos.y = pressureSwitch->field_24.y + *(f32*)(actorBytes + 0x254);
        }
    } else {
        if (*(u8*)(actorBytes + 0x250) != 0) {
            *(f32*)(actorBytes + 0x254) = 8.0f;
            pressureSwitch->mPos.y = pressureSwitch->field_24.y + *(f32*)(actorBytes + 0x254);
        } else {
            *(f32*)(actorBytes + 0x254) -= 0.25f;
            if (*(f32*)(actorBytes + 0x254) < 0.0f) *(f32*)(actorBytes + 0x254) = 0.0f;
            pressureSwitch->mVel.x = 0.0f;
            pressureSwitch->mVel.y = -0.25f;
            pressureSwitch->mVel.z = 0.0f;
            pressureSwitch->mPos.y = pressureSwitch->field_24.y + *(f32*)(actorBytes + 0x254);
        }
    }
    if (*(f32*)(actorBytes + 0x254) < 1.0f) *(s32*)(actorBytes + 0x24c) = 0;
    else if (*(f32*)(actorBytes + 0x254) < 3.0f) *(s32*)(actorBytes + 0x24c) = 1;
    else if (*(f32*)(actorBytes + 0x254) < 8.0f) *(s32*)(actorBytes + 0x24c) = 2;
    else *(s32*)(actorBytes + 0x24c) = 4;
}
#pragma opt_common_subs reset
extern "C" f32 lbl_80542CD8;
extern "C" f32 lbl_80542CE0;
extern "C" f32 lbl_80542CF4;
extern "C" f32 lbl_80542D04;
extern "C" void* GetActorPool(void);
extern "C" void* ActorPool_GetByHandle(void* reg, s32 id);
extern "C" s32 Actor_CreateByID(void* reg, s32 type, s32 parent, const JGeometry::TVec3f& pos, u32 flags, s32 a, s32 b);
// The first switch of a group creates the other three to its right.
inline void psw2CreateGroup(u8* p) {
    s32 i;
    if (((*(u32*)(p + 0x90) >> 4) & 3) == 0) {
        for (i = 0; i < 3; i++) {
            *(s32*)(p + 0x234 + i * 4) = -1;
            u32 param = (*(u32*)(p + 0x90) & 0xF800000F) | ((i + 1) << 4);
            *(s32*)(p + 0x234 + i * 4) = Actor_CreateByID(GetActorPool(), 'PSW2', *(s32*)(p + 4),
                *(JGeometry::TVec3f*)(p + 0xC) + JGeometry::TVec3f(16.0f * (i + 1), 0.0f, 0.0f), param, -1, -1);
            s32 id = *(s32*)(p + 0x234 + i * 4);
            if (id >= 0) {
                u8* o = (u8*)ActorPool_GetByHandle(GetActorPool(), id);
                *(s32*)(o + 0x230) = *(s32*)(p + 0x198);
            } else {
                ((Actor*)p)->detach();
            }
        }
    }
}
extern "C" void fn_8036D3D8(Actor* this_) {
    u8* p = (u8*)this_;
    s32 i;
    u32 h;

    if (((*(u32*)(p + 0x90) >> 4) & 3) == 0) {
        f32 cf = lbl_80542CF4;
        for (i = 0; i < 3; i++) {
            JGeometry::TVec3f pos;
            *(s32*)(p + 0x234 + i * 4) = -1;
            h = (*(u32*)(p + 0x90) & 0xF800000F) | ((i + 1) << 4);
            JGeometry::TVec3f off(cf * (f32)(i + 1), 0.0f, 0.0f);
            JGeometry::TVec3f tmp(*(JGeometry::TVec3f*)(p + 0xC));
            pos = tmp += off;
            *(s32*)(p + 0x234 + i * 4) = Actor_CreateByID(GetActorPool(), 0x50535732, *(s32*)(p + 4), pos, h, -1, -1);
            h = *(s32*)(p + 0x234 + i * 4);
            if ((s32)h >= 0) {
                u8* o = (u8*)ActorPool_GetByHandle(GetActorPool(), h);
                *(s32*)(o + 0x230) = *(s32*)(p + 0x198);
            } else {
                ((Actor*)p)->detach();
            }
        }
    }

    *(f32*)(p + 0x60) = -8.0f;
    *(f32*)(p + 0x64) = -8.0f;
    *(f32*)(p + 0x68) = 8.0f;
    *(f32*)(p + 0x6c) = 8.0f;
    *(f32*)(p + 0x80) = 0.0f;
    *(f32*)(p + 0x84) = 0.0f;
    *(f32*)(p + 0x88) = 0.0f;
    *(f32*)(p + 0x8c) = 0.0f;
    *(s32*)(p + 0x108) = 0;
    *(s32*)(p + 0x24c) = 0;
    *(u8*)(p + 0x250) = ((Actor*)p)->v11();
    if (*(u8*)(p + 0x250) != 0) {
        *(f32*)(p + 0x254) = 8.0f;
        *(f32*)(p + 0x10) = *(f32*)(p + 0x28) + *(f32*)(p + 0x254);
    } else {
        *(f32*)(p + 0x254) = 0.0f;
    }
    *(f32*)(p + 0x3c) = 0.0f;
    *(f32*)(p + 0x40) = 0.0f;
    *(f32*)(p + 0x44) = 0.0f;
    *(s32*)(p + 0x258) = 0;
    *(s32*)(p + 0x25c) = -1;
    *(s32*)(p + 0x260) = 0;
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
extern "C" void fn_8036D5D4(void) {
    static u32 c0[3], c1[3], c2[3], c3[3], c4[3], c5[3], c6[3], c7[3], c8[3];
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

