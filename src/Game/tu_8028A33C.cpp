#include "Game/RegionalOffsets.h"
#include "JSystem/JGeometry/Vec.h"
#define Vec ActorVec
#include "Game/Actor.h"


extern "C" char lbl_804A7908[];
extern "C" void __dt__5ActorFv(Actor*, s32);
extern "C" u8* gGameContext;
extern "C" u8* gGraphicsMgr;
extern "C" f32 lbl_80540490;
extern "C" const char lbl_8046C0E8[];
extern "C" void Map_DrawSpriteFrame(void*, void*, void*, s32, s32, f32, f32);
extern "C" void Actor_SyncSpriteToGba(void*, s32, void*, s32, s32, s32, s32, s32, s32, s32);
extern "C" char lbl_804CFF68[];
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

class SobResMgr {
public:
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void* vf18(u32 type, const char* name);
};
extern "C" Actor* fn_8028A33C(Actor* p, s16 n) {
    if (p) {
        *(void**)p = lbl_804A7908;
        __dt__5ActorFv(p, 0);
        if (n > 0) operator delete(p);
    }
    return p;
}

extern "C" void fn_8028A39C(Actor* this_) {
    u8* p = (u8*)this_;
    s32 id = *(s32*)(p + 0x23c) + 0x147;
    if (*(s32*)(p + 4) < 8) {
        SobResMgr* mgr = *(SobResMgr**)(gGameContext + GAME_UI_ARCHIVE);
        void* res = mgr->vf18('SOB ', lbl_8046C0E8);
        Map_DrawSpriteFrame(*(void**)(gGraphicsMgr + 0x20), p + 0x24, res, id, 0, lbl_80540490, lbl_80540490);
    }
    Actor_SyncSpriteToGba(*(void**)(p + 0x198), *(s32*)(p + 4), p + 0x24, *(s32*)(p + 0x23c) + 0x147, 0, 1, -1, 0, 0, 0);
}

/* 'PESW': a switch one player grabs and pulls down. It slides back when let go, unless pulled all the way. */
struct PeswActor : Actor {
    /* 0x230 */ JGeometry::TVec3f mStandPos; /* where the pulling player is moved to, 16 below the switch */
    /* 0x23C */ s32 mFrame;                  /* sprite frame: 0, 1, 2 while it's pulled, 4 when it's all out */
    /* 0x240 */ u8 mPressed;                 /* 1 once pulled all the way; it never slides back */
    /* 0x244 */ f32 mDepth;                  /* how far it's pulled, 0 to 8 */
    /* 0x248 */ s32 mHoldTimer;              /* frames left before the held player is released */
    /* 0x24C */ s32 mHeldPlayer;             /* player whose control the switch took, -1 none */
};

/* First player grabbing the actor `handle`, with the point 16 units in front of them in the box; -1 none. */
extern "C" s32 fn_80239470(void* box, s32 room, s32 handle);
/* Gives every player the box as one of the areas actor `handle` takes up. */
extern "C" void Players_RegisterArea(void* box, s32 room, s32 handle);
extern "C" Vec* GetPlayerPosition(s32 idx);
/* Adds v to the push a player receives this frame. */
extern "C" void Player_AddDisplacement(s32 idx, Vec* v);
/* Scripted control of a player: release it, ask if it can be taken, take it, set its position and frame. */
extern "C" u8 fn_80230224(s32 idx, s32 b);
extern "C" u8 fn_802300EC(s32 idx);
extern "C" void fn_80230AD4(s32 idx);
extern "C" void SetPlayerPoseAtPosition(s32 idx, Vec* pos, s32 frame, s32 a, s32 b, s32 c, s32 d);
/* Plays a sound effect at an actor. */
extern "C" void Actor_PlaySound(void* this_, s32 id, s32 c);
// PESW update (v03): the switch comes out while a player grabs it and slides back when they let go, until it's
// pulled all the way. Then it stays out, activates (v10), and holds the player in a pose for 30 frames.
extern "C" void fn_8028A460(PeswActor* this_) {
    f32 box[4];
    JGeometry::TVec3f posePos;
    JGeometry::TVec3f playerPos;
    JGeometry::TVec3f push;
    Vec* pos;
    s32 player;
    f32 depth;
    f32 offsetX;
    PeswActor* p = this_;

    box[0] = p->field_60;
    box[1] = p->field_64;
    box[2] = p->field_68;
    box[3] = p->field_6C;
    box[0] += p->mPos.x;
    box[1] += p->mPos.y;
    box[2] += p->mPos.x;
    box[3] += p->mPos.y;
    p->mVel.x = 0.0f;
    p->mVel.y = 0.0f;
    p->mVel.z = 0.0f;

    if (p->mHoldTimer > 0) {
        p->mHoldTimer -= 1;
    }
    if (p->mHeldPlayer >= 0) {
        if (p->mHoldTimer == 0) {
            if (fn_80230224(p->mHeldPlayer, 0)) {
                p->mHeldPlayer = -1;
            }
        } else {
            posePos = p->mStandPos;
            posePos.y += 8.0f;
            // The timer starts at 30, so only the last pose is ever shown.
            if (p->mHoldTimer >= 0x70) {
                SetPlayerPoseAtPosition(p->mHeldPlayer, (Vec*)&posePos, 0x2e2, 0xff, -0x80, -0x80, 1);
            } else if (p->mHoldTimer >= 0x68) {
                SetPlayerPoseAtPosition(p->mHeldPlayer, (Vec*)&posePos, 0x2e3, 0xff, -0x80, -0x80, 1);
            } else {
                SetPlayerPoseAtPosition(p->mHeldPlayer, (Vec*)&posePos, 0x2e4, 0xff, -0x80, -0x80, 1);
            }
        }
    }

    player = fn_80239470(box, p->mRoom, p->field_198);
    if (player >= 0) {
        Players_RegisterArea(box, p->mRoom, p->field_198);
        // Keep the player centered on the switch.
        pos = GetPlayerPosition(player);
        offsetX = pos->x;
        offsetX = p->mPos.x - offsetX;
        if (__fabsf(offsetX) >= 2.0f) {
            push.x = offsetX;
            push.y = 0.0f;
            push.z = 0.0f;
            Player_AddDisplacement(player, (Vec*)&push);
        }
        if (p->mPressed != 0) {
            p->mDepth = 8.0f;
            p->mPos.y = p->field_24.y + p->mDepth;
        } else {
            depth = p->mDepth;
            if (depth >= 4.0f) {
                // Halfway out it resists: the pull builds up slowly, then it comes out all at once.
                f32 newDepth = 0.1f;
                newDepth = depth + newDepth;
                p->mDepth = newDepth;
                if (p->mDepth >= 8.0f) {
                    p->mDepth = 8.0f;
                    p->mPressed = 1;
                    Actor_PlaySound(p, 0x3004b, 0);
                    p->v10(0xff, 1);
                    p->mPos.y = p->field_24.y + p->mDepth;
                    p->mVel.x = 0.0f;
                    p->mVel.y = 4.0f;
                    p->mVel.z = 0.0f;
                    if (fn_802300EC(player)) {
                        fn_80230AD4(player);
                        p->mHoldTimer = 30;
                        p->mHeldPlayer = player;
                    }
                } else {
                    p->mPos.y = 4.0f + p->field_24.y;
                }
            } else {
                if (depth <= 0.0f) {
                    p->mStandPos = *(JGeometry::TVec3f*)&p->mPos;
                    p->mStandPos.y += 16.0f;
                    playerPos = *(JGeometry::TVec3f*)GetPlayerPosition(player);
                    Player_AddDisplacement(player, (Vec*)&(p->mStandPos - playerPos));
                }
                p->mDepth += 0.25f;
                p->mVel.x = 0.0f;
                p->mVel.y = 0.25f;
                p->mVel.z = 0.0f;
                p->mPos.y = p->field_24.y + p->mDepth;
            }
        }
    } else {
        if (p->mPressed != 0) {
            p->mDepth = 8.0f;
            p->mPos.y = p->field_24.y + p->mDepth;
        } else {
            p->mDepth -= 0.25f;
            if (p->mDepth < 0.0f) {
                p->mDepth = 0.0f;
            }
            p->mVel.x = 0.0f;
            p->mVel.y = -0.25f;
            p->mVel.z = 0.0f;
            p->mPos.y = p->field_24.y + p->mDepth;
        }
    }

    depth = p->mDepth;
    if (depth < 1.0f) {
        p->mFrame = 0;
    } else if (depth < 3.0f) {
        p->mFrame = 1;
    } else if (depth < 8.0f) {
        p->mFrame = 2;
    } else {
        p->mFrame = 4;
    }
}

extern "C" f32 lbl_805404B8;
extern "C" f32 lbl_80540498;
extern "C" f32 lbl_80540494;
extern "C" void fn_8028A894(Actor* p) {
    p->field_60 = -8.0f;
    p->field_64 = -8.0f;
    p->field_68 = 8.0f;
    p->field_6C = 8.0f;
    p->field_7C.y = 0.0f;
    p->field_7C.z = 0.0f;
    p->field_88 = 0.0f;
    p->field_8C = 0.0f;
    p->field_108 = 0;
    *(s32*)((u8*)p + 0x23c) = 0;
    *(u8*)((u8*)p + 0x240) = p->v11();
    if (*(u8*)((u8*)p + 0x240)) {
        *(f32*)((u8*)p + 0x244) = 8.0f;
        p->field_0C.y = p->field_24.y + *(f32*)((u8*)p + 0x244);
    } else {
        *(f32*)((u8*)p + 0x244) = 0.0f;
    }
    p->field_3C.x = 0.0f;
    p->field_3C.y = 0.0f;
    p->field_3C.z = 0.0f;
    *(s32*)((u8*)p + 0x248) = 0;
    *(s32*)((u8*)p + 0x24c) = -1;
}


#include "JSystem/JAudio/JASFakeMatchFSA.h"
