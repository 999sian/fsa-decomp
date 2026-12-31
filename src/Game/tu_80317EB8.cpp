#define GAME_ACTOR_USE_SDK_VEC
#include "Game/Actor.h"
#include "Game/Snpc.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JGeometry/Box.h"
#include "string.h"
struct Tu80317Rect { f32 x0, y0, x1, y1; };
struct Tu80317Vec2 { f32 x, y; };
struct Tu80317Vec3 { Tu80317Vec2 xy; f32 z; };


extern "C" void* GetActorPool(void);
extern "C" void* ActorPool_GetByHandle(void*, s32);
extern "C" s32 Actor_CreateByID(void*, u32, s32, char*, u32, s32, s32);
extern "C" void* lbl_804AAFB8[];
extern "C" s32 sSnpcSwitchAnimFrames[];
extern "C" s32 sSnpcLinkedA_AnimNextActive[];
extern "C" s32 sSnpcLinkedA_AnimNextIdle[];
extern "C" s32 sSnpcLinkedB_AnimNextActive[];
extern "C" s32 sSnpcLinkedB_AnimNextIdle[];
extern "C" u8 lbl_8053A1B0[2];
extern "C" f64 __psq_l(void* ptr, s32 offset, s32 w, s32 i);
extern "C" void __psq_st(f64 v, void* ptr, s32 offset, s32 w, s32 i);
extern "C" void Players_RegisterArea(void*, s32, s32);
extern "C" void Players_OfferInteractionInArea(void*, s32, s32, s32, s32);
extern "C" s32 Talk_GetRequestingPlayer(s32);
extern "C" u8 fn_802300EC(void);
extern "C" void fn_8022FF8C(s32, void*, s32, s32, s32, s32);
extern "C" u8 Talk_IsFinished(s32, s32);
extern "C" u8 Msg_OpenMessage(s32, s32, s32, s32, void*, s32);
extern "C" s32 GetAreaManager(void);
extern "C" u8 AreaManager_IsSwitchSet(s32, s32);
extern "C" u8 isRoomSwitchSet(s32, s32);
extern "C" u8 Msg_TryShowForPlayer(s32, s32, s32, s32, void*, s32);
extern "C" s32 GetPlayerRoom(s32 player = 0);
extern "C" void Actor_GetNearestPlayerDir(void* this_, void* p, f32* len, s32 p4);
struct Tu80317WordPair {
    u32 first, second;
    void set(u32 b, u32 a) { first = a; second = b; }
    void setOrdered(const u32 a, const u32 b) { first = a; second = b; }
    void setFrom(const Tu80317WordPair& src) {
        u32 a = src.first;
        u32 b = src.second;
        second = b;
        first = a;
    }
};
// Opens the SNPC's message for player idx; if it opened, the SNPC is now talking to them.
static inline u8 activate80317F18(u8* self, s32 idx) {
    s32 slot = *(s32*)(self + 0x244);
    s32 room = *(s32*)(self + 0x198);
    s32 area = *(s32*)(self + 4);
    JGeometry::TVec3<f32> pos = *(JGeometry::TVec3<f32>*)(self + 0xc);
    if (Msg_OpenMessage(idx, slot, room, area, &pos, 0x10)) {
        *(s32*)(self + 0x234) = idx;
        *(s32*)(self + 0x230) = 1;
        return 1;
    }
    return 0;
}
static inline u8 activate803193B4(u8* self, s32 actor) {
    s32 slot = *(s32*)(self + 0x244);
    s32 room = *(s32*)(self + 0x198);
    s32 area = *(s32*)(self + 4);
    JGeometry::TVec3<f32> pos = *(JGeometry::TVec3<f32>*)(self + 0xc);
    if (Msg_TryShowForPlayer(actor, slot, room, area, &pos, 0x10)) {
        *(s32*)(self + 0x234) = actor;
        *(s32*)(self + 0x230) = 1;
        return 1;
    }
    return 0;
}
static inline void setSnpcState(s32 idx, s32 state) {
    if (idx >= 0) {
        u8* p = (u8*)ActorPool_GetByHandle(GetActorPool(), idx);
        if (p != 0 && *(u32*)(p + 0x1a0) == 'SNPC') {
            if (*(u32*)(p + 0x238) == 6 || *(u32*)(p + 0x238) == 7 || *(u32*)(p + 0x238) == 0 || *(u32*)(p + 0x238) == 8) {
                *(s32*)(p + 0x264) = state;
            }
        }
    }
}
extern "C" void __dt__5ActorFv(void* p, int how);
extern "C" Actor* fn_80317EB8(Actor* param_1, s16 param_2)
{
    if (param_1 != 0) {
        *(void**)param_1 = lbl_804AAFB8;
        __dt__5ActorFv(param_1, 0);
        if (param_2 > 0) {
            operator delete(param_1);
        }
    }
    return param_1;
}

// MWCC emits the deferred state handlers in reverse definition order.
#pragma defer_codegen on
extern "C" s32 fn_802373EC(s32);
extern "C" void Actor_Deactivate(Actor* a);
extern "C" void fn_80319658(Actor* this_)
{
    u8* self = (u8*)this_;
    Tu80317Rect rect;

    if (*(s32*)(self + 0x264) == 2) {
        rect.x0 = *(f32*)(self + 0x248);
        rect.y0 = *(f32*)(self + 0x24c);
        rect.x1 = *(f32*)(self + 0x250);
        rect.y1 = *(f32*)(self + 0x254);
        rect.x0 += *(f32*)(self + 0xc);
        rect.y0 += *(f32*)(self + 0x10);
        rect.x1 += *(f32*)(self + 0xc);
        rect.y1 += *(f32*)(self + 0x10);
        if (*(s32*)(self + 0x230) != 1) {
            Players_OfferInteractionInArea(&rect, *(s32*)(self + 4), *(s32*)(self + 0x198), 0, 0);
            s32 slot = Talk_GetRequestingPlayer(*(s32*)(self + 0x198));
            if (slot >= 0 && fn_802300EC() && fn_802373EC(slot) == 6) {
                u8 ok = activate803193B4(self, slot);
                if (ok) {
                    setSnpcState(*(s32*)(self + 0x258), 3);
                }
            }
        } else {
            fn_8022FF8C(*(s32*)(self + 0x234), &rect, *(s32*)(self + 4), *(s32*)(self + 0x198), 1, 0);
            if (Talk_IsFinished(*(s32*)(self + 0x234), *(s32*)(self + 0x198))) {
                setSnpcState(*(s32*)(self + 0x258), 2);
                Actor_Deactivate(this_);
            }
        }
    }
}

#pragma opt_strength_reduction off
#pragma opt_propagation off
/*
 * Talk trigger update: registers the actor's hit box, offers a talk to
 * players inside its talk box (0x248), and when a talk starts or ends sets
 * the linked 'SNPC' actor's state (3 = talking, 2 = done). Also toggles a
 * blink flag every 40 frames.
 */
extern "C" void fn_803193B4(Actor* this_)
{
    u8* self = (u8*)this_;
    Tu80317Rect rect;
    s32 talker;
    s32 npcHandle;
    u32 npcType;
    u8 ok;
    u8* npc;

    rect = *(Tu80317Rect*)(self + 0x60);
    rect.x0 += *(f32*)(self + 0xc);
    rect.y0 += *(f32*)(self + 0x10);
    rect.x1 += *(f32*)(self + 0xc);
    rect.y1 += *(f32*)(self + 0x10);
    Players_RegisterArea(&rect, *(s32*)(self + 0x4), *(s32*)(self + 0x198));
    if (*(s32*)(self + 0x264) == 2) {
        /* copy the talk box as raw words */
        s32 y0Bits;
        s32 x0Bits;
        x0Bits = *(s32*)(self + 0x248);
        y0Bits = *(s32*)(self + 0x24c);
        *(s32*)&rect.x0 = x0Bits;
        *(s32*)&rect.y0 = y0Bits;
        s32 y1Bits;
        s32 x1Bits;
        x1Bits = *(s32*)(self + 0x250);
        y1Bits = *(s32*)(self + 0x254);
        *(s32*)&rect.x1 = x1Bits;
        *(s32*)&rect.y1 = y1Bits;
        rect.x0 += *(f32*)(self + 0xc);
        rect.y0 += *(f32*)(self + 0x10);
        rect.x1 += *(f32*)(self + 0xc);
        rect.y1 += *(f32*)(self + 0x10);
        if (*(s32*)(self + 0x230) == 1) {
            goto talking;
        }
        Players_OfferInteractionInArea(&rect, *(s32*)(self + 0x4), *(s32*)(self + 0x198), 1, 0);
        talker = Talk_GetRequestingPlayer(*(s32*)(self + 0x198));
        if (talker < 0) {
            goto tail;
        }
        if (!fn_802300EC()) {
            goto tail;
        }
        ok = activate803193B4(self, talker);
        if (!ok) {
            goto tail;
        }

        npcHandle = *(s32*)(self + 0x258);
        if (npcHandle < 0) {
            goto tail;
        }
        npc = (u8*)ActorPool_GetByHandle(GetActorPool(), npcHandle);
        if (npc == 0) {
            goto tail;
        }
        if (*(s32*)(npc + 0x1a0) != 0x534E5043) { /* 'SNPC' */
            goto tail;
        }
        npcType = *(u32*)(npc + 0x238);
        if (npcType == 6) goto startTalk;
        if (npcType == 7) goto startTalk;
        if (npcType == 0) goto startTalk;
        if (npcType != 8) goto tail;
    startTalk:
        *(s32*)(npc + 0x264) = 3;
        goto tail;

    talking:
        fn_8022FF8C(*(s32*)(self + 0x234), &rect, *(s32*)(self + 0x4), *(s32*)(self + 0x198), 1, 0);
        if (!Talk_IsFinished(*(s32*)(self + 0x234), *(s32*)(self + 0x198))) {
            goto tail;
        }
        *(s32*)(self + 0x234) = -1;
        *(s32*)(self + 0x230) = 0;
        npcHandle = *(s32*)(self + 0x258);
        if (npcHandle < 0) {
            goto tail;
        }
        npc = (u8*)ActorPool_GetByHandle(GetActorPool(), npcHandle);
        if (npc == 0) {
            goto tail;
        }
        if (*(s32*)(npc + 0x1a0) != 0x534E5043) { /* 'SNPC' */
            goto tail;
        }
        npcType = *(u32*)(npc + 0x238);
        if (npcType == 6) goto endTalk;
        if (npcType == 7) goto endTalk;
        if (npcType == 0) goto endTalk;
        if (npcType != 8) goto tail;
    endTalk:
        *(s32*)(npc + 0x264) = 2;
    }

tail:
    *(s32*)(self + 0x260) = *(s32*)(self + 0x260) + 1;
    if (*(s32*)(self + 0x260) >= 0x28) {
        *(s32*)(self + 0x260) = 0;
        *(s32*)(self + 0x25c) = *(s32*)(self + 0x25c) ^ 1;
    }
}
#pragma opt_propagation reset
#pragma opt_strength_reduction reset

extern "C" void Actor_GetNearestPlayerDir(void* this_, void* p, f32* len, s32 p4);
// Update of SNPC behavior 1: talks when a player asks to. With draw type 1, every 20 frames it turns
// to the nearest player (or the one talking) when within 80 units, and picks the frame for that facing.
extern "C" void Snpc_UpdateTalkAndTurn(Actor* self)
{
    JGeometry::TBox2f box;
    JGeometry::TVec3f pos;
    JGeometry::TVec3f toPlayer;
    f32 distance;
    s32 player;
    u32 angle;

    Snpc* npc = (Snpc*)self;
    // Its body, then the area to talk to it from.
    box.set(*(JGeometry::TBox2f*)&npc->field_60);
    box.addPos(*(JGeometry::TVec2<f32>*)&npc->mPos);
    Players_RegisterArea(&box, npc->mRoom, npc->field_198);
    box = *(JGeometry::TBox2f*)npc->mTalkBox;
    box.addPos(*(JGeometry::TVec2<f32>*)&npc->mPos);

    if (npc->mTalkState != SNPC_TALKING) {
        Players_OfferInteractionInArea(&box, npc->mRoom, npc->field_198, 1, 0);
        player = Talk_GetRequestingPlayer(npc->field_198);
        if (player >= 0 && fn_802300EC()) {
            s32 messageId = npc->mMessageId;
            s32 handle = npc->field_198;
            s32 room = npc->mRoom;
            pos = *(JGeometry::TVec3f*)&npc->mPos;
            if (Msg_TryShowForPlayer(player, messageId, handle, room, &pos, 0x10)) {
                npc->mTalkingPlayer = player;
                npc->mTalkState = SNPC_TALKING;
            }
        }
    } else {
        fn_8022FF8C(npc->mTalkingPlayer, &box, npc->mRoom, npc->field_198, 1, 0);
        if (Talk_IsFinished(npc->mTalkingPlayer, npc->field_198)) {
            npc->mTalkingPlayer = -1;
            npc->mTalkState = SNPC_IDLE;
        }
    }

    if (npc->mDrawType == 1) {
        if (npc->mTurnTimer <= 0) {
            npc->mTurnTimer = SNPC_TURN_INTERVAL;
            s32 room;
            s32 playerRoom;
            if (npc->mTalkingPlayer < 0 || ((room = npc->mRoom), ((playerRoom = GetPlayerRoom(npc->mTalkingPlayer)), playerRoom != room))) {
                Actor_GetNearestPlayerDir(self, &toPlayer, &distance, 0);
            } else {
                Actor_GetNearestPlayerDir(self, &toPlayer, &distance, npc->mTalkingPlayer + 1);
            }
            if (distance < 80.0f) {
                f32 radians = JMath::atanTable_.atan2_(-toPlayer.x, -toPlayer.y);
                radians *= 10430.378f; // radians to s16 angle
                angle = (s32)radians & 0xffff;
                if (angle < 0x2000 || angle >= 0xe000) {
                    npc->mFacing = SNPC_FACE_UP;
                } else if (angle >= 0x2000 && angle < 0x6000) {
                    npc->mFacing = SNPC_FACE_LEFT;
                } else if (angle >= 0x6000 && angle <= 0xa000) {
                    npc->mFacing = SNPC_FACE_DOWN;
                } else {
                    npc->mFacing = SNPC_FACE_RIGHT;
                }
            } else {
                npc->mFacing = SNPC_FACE_DOWN;
            }
        } else {
            npc->mTurnTimer -= 1;
        }
        *(s32*)&npc->mAnimFrame = npc->mFacing << 3;
    }
}

// Update of SNPC behavior 2: talks while the scene's flag 2 is clear (hides otherwise). Draw type 1
// just blinks every 8 frames; others blink on the lbl_8053A1B0 timings and, every 20 frames, turn to
// the nearest player (or the one talking) when within 80 units.
extern "C" void fn_80318D74(char* p) {
    Snpc* npc = (Snpc*)p;
    JGeometry::TBox2f box;
    JGeometry::TVec3f pos;
    JGeometry::TVec3f toPlayer;
    f32 distance;
    s32 player;
    s32 room;
    u32 angle;

    // Its body, then the area to talk to it from.
    box.set(*(JGeometry::TBox2f*)&npc->field_60);
    box.addPos(*(JGeometry::TVec2<f32>*)&npc->mPos);
    Players_RegisterArea(&box, npc->mRoom, npc->field_198);
    box = *(JGeometry::TBox2f*)npc->mTalkBox;
    box.addPos(*(JGeometry::TVec2<f32>*)&npc->mPos);
    if (npc->mTalkState != SNPC_TALKING) {
        if (AreaManager_IsSwitchSet(GetAreaManager(), 2) == 1) {
            npc->field_11C = 0;
            return;
        }
        Players_OfferInteractionInArea(&box, npc->mRoom, npc->field_198, 1, 0);
        player = Talk_GetRequestingPlayer(npc->field_198);  // who is trying to talk to this actor
        if (player >= 0 && fn_802300EC()) {
            s32 messageId = npc->mMessageId;
            s32 handle = npc->field_198;
            s32 area = npc->mRoom;
            pos = *(JGeometry::TVec3f*)&npc->mPos;
            if (Msg_TryShowForPlayer(player, messageId, handle, area, &pos, 0x10)) {
                npc->mTalkingPlayer = player;
                npc->mTalkState = SNPC_TALKING;
            }
        }
    } else {
        fn_8022FF8C(npc->mTalkingPlayer, &box, npc->mRoom, npc->field_198, 1, 0);
        if (Talk_IsFinished(npc->mTalkingPlayer, npc->field_198)) {  // the message is over
            npc->mTalkingPlayer = -1;
            npc->mTalkState = SNPC_IDLE;
        }
    }
    if (npc->mDrawType == 1) {
        npc->mAnimTimer += 1;
        if (npc->mAnimTimer >= 8) {
            npc->mAnimTimer = 0;
            *(s32*)&npc->mAnimFrame ^= 1;
        }
    } else {
        npc->mAnimTimer -= 1;
        if (npc->mAnimTimer <= 0) {
            *(s32*)&npc->mAnimFrame ^= 1;
            npc->mAnimTimer = lbl_8053A1B0[*(s32*)&npc->mAnimFrame & 1];
        }
        if (npc->mTurnTimer <= 0) {
            npc->mTurnTimer = SNPC_TURN_INTERVAL;
            player = npc->mTalkingPlayer;
            if (player < 0) goto nearest;
            room = npc->mRoom;
            s32 playerRoom = GetPlayerRoom(player);
            if (playerRoom == room) goto talker;
        nearest:
            Actor_GetNearestPlayerDir(p, &toPlayer, &distance, 0);  // the nearest of all players
            goto looked;
        talker:
            Actor_GetNearestPlayerDir(p, &toPlayer, &distance, npc->mTalkingPlayer + 1);
        looked:;
            if (distance < 80.0f) {
                f32 radians = JMath::atanTable_.atan2_(-toPlayer.x, -toPlayer.y);
                radians *= 10430.378f;  // radians to s16 angle
                angle = (s32)radians & 0xffff;
                if (angle < 0x2000 || angle >= 0xe000) {
                    npc->mFacing = SNPC_FACE_UP;
                } else if (angle >= 0x2000 && angle < 0x6000) {
                    npc->mFacing = SNPC_FACE_LEFT;
                } else if (angle >= 0x6000 && angle <= 0xa000) {
                    npc->mFacing = SNPC_FACE_DOWN;
                } else {
                    npc->mFacing = SNPC_FACE_RIGHT;
                }
            } else {
                npc->mFacing = SNPC_FACE_DOWN;
            }
        } else {
            npc->mTurnTimer -= 1;
        }
        *(s32*)&npc->mAnimFrame = (*(s32*)&npc->mAnimFrame & 1) + npc->mFacing * 2;
    }
}

extern "C" void Players_RegisterArea(void*, s32, s32);
extern "C" void Players_OfferInteractionInArea(void*, s32, s32, s32, s32);
extern "C" s32 Talk_GetRequestingPlayer(s32);
extern "C" u8 fn_802300EC(void);
extern "C" u8 Msg_TryShowForPlayer(s32, s32, s32, s32, void*, s32);
extern "C" void fn_8022FF8C(s32, void*, s32, s32, s32, s32);
extern "C" u8 Talk_IsFinished(s32, s32);
extern "C" f64 __psq_l(void* ptr, s32 offset, s32 w, s32 i);
extern "C" void __psq_st(f64 v, void* ptr, s32 offset, s32 w, s32 i);
extern "C" void fn_80318B84(Actor* this_)
{
    char* p = (char*)this_;
    JGeometry::TBox2f rect;
    JGeometry::TVec3f vec;
    s32 id;
    rect.set(*(JGeometry::TBox2f*)(p + 0x60));
    rect.addPos(*(JGeometry::TVec2<f32>*)(p + 0xc));
    Players_RegisterArea(&rect, *(s32*)(p + 4), *(s32*)(p + 0x198));
    rect = *(JGeometry::TBox2f*)(p + 0x248);
    rect.addPos(*(JGeometry::TVec2<f32>*)(p + 0xc));
    if (*(s32*)(p + 0x230) != 1) {
        Players_OfferInteractionInArea(&rect, *(s32*)(p + 4), *(s32*)(p + 0x198), 1, 0);
        id = Talk_GetRequestingPlayer(*(s32*)(p + 0x198));
        if (id >= 0 && fn_802300EC()) {
            s32 kind = *(s32*)(p + 0x244);
            s32 handle = *(s32*)(p + 0x198);
            s32 area = *(s32*)(p + 4);
            vec = *(JGeometry::TVec3f*)(p + 0xc);
            if (Msg_TryShowForPlayer(id, kind, handle, area, &vec, 0x10)) {
                *(s32*)(p + 0x234) = id;
                *(s32*)(p + 0x230) = 1;
            }
        }
    } else {
        fn_8022FF8C(*(s32*)(p + 0x234), &rect, *(s32*)(p + 4), *(s32*)(p + 0x198), 1, 0);
        if (Talk_IsFinished(*(s32*)(p + 0x234), *(s32*)(p + 0x198))) {
            *(s32*)(p + 0x234) = -1;
            *(s32*)(p + 0x230) = 0;
        }
    }
    *(s32*)(p + 0x260) += 1;
    if ((*(s32*)(p + 0x25c) == 0 && *(s32*)(p + 0x260) >= 0x10) ||
        (*(s32*)(p + 0x25c) == 1 && *(s32*)(p + 0x260) >= 0x32)) {
        *(s32*)(p + 0x260) = 0;
        *(s32*)(p + 0x25c) ^= 1;
    }
}

// Update of SNPC behavior 4: faces down with a two-frame animation, and turns to the nearest player when
// talked to. It can't be talked to from above; what it says depends on the room's flag 1. Once the message
// is over it faces down again.
extern "C" void fn_803187F4(Actor* this_)
{
    Snpc* npc = (Snpc*)this_;
    JGeometry::TBox2f box;
    JGeometry::TVec3<f32> toPlayer;
    f32 distance;
    s32 player;
    s32 room, playerRoom;

    // Its body, then the area to talk to it from.
    box.set(*(JGeometry::TBox2f*)&npc->field_60);
    box.addPos(*(JGeometry::TVec2<f32>*)&npc->mPos);
    Players_RegisterArea(&box, npc->mRoom, npc->field_198);
    box = *(JGeometry::TBox2f*)npc->mTalkBox;
    box.addPos(*(JGeometry::TVec2<f32>*)&npc->mPos);

    if (npc->mTalkState != SNPC_TALKING)
    {
        if (npc->mTurnTimer <= 0)
        {
            npc->mTurnTimer = SNPC_TURN_INTERVAL;
            if (npc->mTalkingPlayer < 0 || (room = npc->mRoom, playerRoom = GetPlayerRoom(npc->mTalkingPlayer), playerRoom != room))
            {
                Actor_GetNearestPlayerDir(this_, &toPlayer, &distance, 0); // the nearest of all players
            }
            else
            {
                Actor_GetNearestPlayerDir(this_, &toPlayer, &distance, npc->mTalkingPlayer + 1);
            }
            if (distance < 80.0f) {
                f32 angleFloat = JMath::atanTable_.atan2_(-toPlayer.x, -toPlayer.y);
                angleFloat *= 10430.378f; // radians to s16 angle
                u16 angle = (s32)angleFloat;
                if (angle < 0x2000 || angle >= 0xe000) npc->mFacing = SNPC_FACE_UP;
                else if (angle >= 0x2000 && angle < 0x6000) npc->mFacing = SNPC_FACE_LEFT;
                else if (angle >= 0x6000 && angle <= 0xa000) npc->mFacing = SNPC_FACE_DOWN;
                else npc->mFacing = SNPC_FACE_RIGHT;
            } else {
                npc->mFacing = SNPC_FACE_DOWN;
            }
        }
        else
        {
            npc->mTurnTimer = npc->mTurnTimer - 1;
        }
        if (npc->mFacing != SNPC_FACE_UP)
        {
            Players_OfferInteractionInArea(&box, npc->mRoom, npc->field_198, 1, 0);
            player = Talk_GetRequestingPlayer(npc->field_198); // who is trying to talk to this actor
            if (player >= 0 && fn_802300EC()) {
                if (AreaManager_IsSwitchSet(GetAreaManager(), 1) == 1) npc->mMessageId = 0x578;
                else npc->mMessageId = 0x577;
                if (activate80317F18((u8*)npc, player)) {
                    npc->mAnimFrame &= 1;
                    npc->mAnimFrame |= npc->mFacing << 1;
                }
            }
        }
        if (npc->mTalkState == SNPC_IDLE)
        {
            npc->mFacing = SNPC_FACE_DOWN;
            npc->mTurnTimer = 0;
        }
    }
    else
    {
        fn_8022FF8C(npc->mTalkingPlayer, &box, npc->mRoom, npc->field_198, 1, 0);
        if (Talk_IsFinished(npc->mTalkingPlayer, npc->field_198)) // the message is over
        {
            npc->mTalkingPlayer = -1;
            npc->mTalkState = SNPC_IDLE;
            npc->mFacing = SNPC_FACE_DOWN;
            npc->mTurnTimer = 0;
            npc->mAnimFrame = npc->mAnimFrame & 1;
            npc->mAnimFrame = npc->mAnimFrame + (SNPC_FACE_DOWN << 1);
        }
    }

    npc->mAnimTimer = npc->mAnimTimer + 1;
    if (npc->mAnimTimer >= 24)
    {
        npc->mAnimTimer = 0;
        npc->mAnimFrame = npc->mAnimFrame ^ 1;
    }
}

// Update of SNPC behavior 5: registers body and talk areas, opens its message for a requesting
// player, and toggles animation on area switch 2 — cycling the 6-step ping-pong sequence
// (frames 2..5, every 10 frames) while switch 2 is off, or alternating frames 0..1 every 16 frames
// while switch 2 is on.
extern "C" void Snpc_UpdateSwitchAnimTalk(Actor* this_)
{
    enum {
        SWITCH_ID = 2,
        IDLE_FRAME_LIMIT = 2,
        IDLE_FRAME_DELAY = 0x10,
        ACTIVE_FRAME_DELAY = 0xa,
        ACTIVE_STEP_COUNT = 6
    };

    Snpc* npc = (Snpc*)this_;
    JGeometry::TBox2f area;
    s32 player;

    area.set(*(JGeometry::TBox2f*)&npc->field_60);
    area.addPos(*(JGeometry::TVec2<f32>*)&npc->mPos);
    Players_RegisterArea(&area, npc->mRoom, npc->field_198);
    area = *(JGeometry::TBox2f*)npc->mTalkBox;
    area.addPos(*(JGeometry::TVec2<f32>*)&npc->mPos);

    if (npc->mTalkState != SNPC_TALKING) {
        Players_OfferInteractionInArea(&area, npc->mRoom, npc->field_198, 1, 0);
        player = Talk_GetRequestingPlayer(npc->field_198);
        if (player >= 0 && fn_802300EC()) {
            activate80317F18((u8*)npc, player);
        }
    } else {
        fn_8022FF8C(npc->mTalkingPlayer, &area, npc->mRoom, npc->field_198, 1, 0);
        if (Talk_IsFinished(npc->mTalkingPlayer, npc->field_198)) {
            npc->mTalkingPlayer = -1;
            npc->mTalkState = SNPC_IDLE;
        }
    }

    npc->mAnimTimer = npc->mAnimTimer + 1;
    if (((s32)npc->mAnimFrame < IDLE_FRAME_LIMIT && npc->mAnimTimer >= IDLE_FRAME_DELAY) ||
        ((s32)npc->mAnimFrame >= IDLE_FRAME_LIMIT && npc->mAnimTimer >= ACTIVE_FRAME_DELAY)) {
        npc->mAnimTimer = 0;
        if (AreaManager_IsSwitchSet(GetAreaManager(), SWITCH_ID) == 0) {
            npc->mFacing = npc->mFacing + 1;
            if (npc->mFacing >= ACTIVE_STEP_COUNT) {
                npc->mFacing = 0;
            }
            npc->mAnimFrame = sSnpcSwitchAnimFrames[npc->mFacing];
        } else {
            npc->mAnimFrame = npc->mAnimFrame + 1;
            npc->mAnimFrame = npc->mAnimFrame & 1;
        }
    }
}

// Talk state of the first of two linked NPCs: while talking is allowed (room switch 0x1f set, or
// unset and this NPC was made active), offers a talk area and opens its message for a player who
// asks; when the talk ends, hands over to the partner SNPC (+0x258). Also steps the idle
// animation (+0x25c) through its next-frame table on a timer (+0x260).
extern "C" void Snpc_UpdateLinkedTalkA(Actor* this_) {
    u8* npc = (u8*)this_;
    JGeometry::TBox2f area;
    s32 player;

    area.set(*(JGeometry::TBox2f*)(npc + 0x60));
    area.addPos(*(JGeometry::TVec2<f32>*)(npc + 0xc));
    Players_RegisterArea(&area, *(s32*)(npc + 4), *(s32*)(npc + 0x198));

    if ((isRoomSwitchSet(GetAreaManager(), 0x1f) == 0 && *(s32*)(npc + 0x264) == 2) || isRoomSwitchSet(GetAreaManager(), 0x1f) == 1) {
        area = *(JGeometry::TBox2f*)(npc + 0x248);
        area.addPos(*(JGeometry::TVec2<f32>*)(npc + 0xc));

        if (*(s32*)(npc + 0x230) != 1) {
            Players_OfferInteractionInArea(&area, *(s32*)(npc + 4), *(s32*)(npc + 0x198), 1, 0);
            player = Talk_GetRequestingPlayer(*(s32*)(npc + 0x198));
            if (player >= 0 && fn_802300EC()) {
                if (activate80317F18(npc, player)) {
                    if (isRoomSwitchSet(GetAreaManager(), 0x1f) == 0) {
                        setSnpcState(*(s32*)(npc + 0x258), 3);
                    }
                }
            }
        } else {
            fn_8022FF8C(*(s32*)(npc + 0x234), &area, *(s32*)(npc + 4), *(s32*)(npc + 0x198), 1, 0);
            if (Talk_IsFinished(*(s32*)(npc + 0x234), *(s32*)(npc + 0x198))) {
                *(s32*)(npc + 0x234) = -1;
                *(s32*)(npc + 0x230) = 0;
                if (isRoomSwitchSet(GetAreaManager(), 0x1e) == 0) {
                    setSnpcState(*(s32*)(npc + 0x258), 2);
                }
            }
        }
    }

    *(s32*)(npc + 0x260) = *(s32*)(npc + 0x260) - 1;
    if (*(s32*)(npc + 0x260) <= 0) {
        if (*(s32*)(npc + 0x264) == 2) {
            *(s32*)(npc + 0x25c) = sSnpcLinkedA_AnimNextActive[*(s32*)(npc + 0x25c)];
        } else {
            *(s32*)(npc + 0x25c) = sSnpcLinkedA_AnimNextIdle[*(s32*)(npc + 0x25c)];
        }
        if (*(s32*)(npc + 0x25c) == 2 || *(s32*)(npc + 0x25c) == 5) {
            *(s32*)(npc + 0x260) = 8;
        } else {
            *(s32*)(npc + 0x260) = 10;
        }
    }
}

#pragma opt_strength_reduction off
#pragma opt_propagation off
// Talk state of the second of two linked NPCs, the mirror of Snpc_UpdateLinkedTalkA: while talking is allowed
// (room switch 0x1e set, or unset and this NPC was made active), offers a talk area and opens its message for a
// player who asks; when the talk ends, hands over to the partner SNPC. Also steps the animation on a timer.
extern "C" void Snpc_UpdateLinkedTalkB(Actor* this_)
{
    Snpc* npc = (Snpc*)this_;
    Tu80317Rect area;
    Tu80317Vec3 unused;
    s32 player;
    u8 opened;

    area = *(Tu80317Rect*)&npc->field_60;
    area.x0 += npc->mPos.x;
    area.y0 += npc->mPos.y;
    area.x1 += npc->mPos.x;
    area.y1 += npc->mPos.y;
    Players_RegisterArea(&area, npc->mRoom, npc->field_198);

    if ((isRoomSwitchSet(GetAreaManager(), 0x1e) == 0 && npc->mFacing == 2) || isRoomSwitchSet(GetAreaManager(), 0x1e) == 1) {
        const Tu80317WordPair* __restrict talkBox = (Tu80317WordPair*)npc->mTalkBox;
        ((Tu80317WordPair*)&area)->set(talkBox[0].second, talkBox[0].first);
        ((Tu80317WordPair*)&area + 1)->set(talkBox[1].second, talkBox[1].first);
        area.x0 += npc->mPos.x;
        area.y0 += npc->mPos.y;
        area.x1 += npc->mPos.x;
        area.y1 += npc->mPos.y;

        if (npc->mTalkState != SNPC_TALKING) {
            Players_OfferInteractionInArea(&area, npc->mRoom, npc->field_198, 1, 0);
            player = Talk_GetRequestingPlayer(npc->field_198);
            if (player >= 0 && fn_802300EC()) {
                opened = activate80317F18((u8*)npc, player);
                if (opened) {
                    if (isRoomSwitchSet(GetAreaManager(), 0x1e) == 0) {
                        player = npc->mPartner;
                        if (player >= 0) {
                            u8* partner = (u8*)ActorPool_GetByHandle(GetActorPool(), player);
                            if (partner != 0 && *(u32*)(partner + 0x1a0) == 'SNPC') {
                                u32 behavior = *(u32*)(partner + 0x238);
                                if (behavior == 6) goto activate1;
                            if (behavior == 7) goto activate1;
                            if (behavior == 0) goto activate1;
                            if (behavior != 8) goto after1;
                        activate1:
                            *(s32*)(partner + 0x264) = 3;
                        after1:;
                            }
                        }
                    }
                }
            }
        } else {
            fn_8022FF8C(npc->mTalkingPlayer, &area, npc->mRoom, npc->field_198, 1, 0);
            if (Talk_IsFinished(npc->mTalkingPlayer, npc->field_198)) {
                npc->mTalkingPlayer = -1;
                npc->mTalkState = SNPC_IDLE;
                if (isRoomSwitchSet(GetAreaManager(), 0x1f) == 0) {
                    player = npc->mPartner;
                    if (player >= 0) {
                        u8* partner = (u8*)ActorPool_GetByHandle(GetActorPool(), player);
                        if (partner != 0 && *(u32*)(partner + 0x1a0) == 'SNPC') {
                            u32 behavior = *(u32*)(partner + 0x238);
                            if (behavior == 6) goto activate2;
                            if (behavior == 7) goto activate2;
                            if (behavior == 0) goto activate2;
                            if (behavior != 8) goto after2;
                        activate2:
                            *(s32*)(partner + 0x264) = 2;
                        after2:;
                        }
                    }
                }
            }
        }
    }

    npc->mAnimTimer = npc->mAnimTimer - 1;
    if (npc->mAnimTimer <= 0) {
        if (npc->mFacing == 2) {
            npc->mAnimFrame = sSnpcLinkedB_AnimNextActive[npc->mAnimFrame];
        } else {
            npc->mAnimFrame = sSnpcLinkedB_AnimNextIdle[npc->mAnimFrame];
        }
        if ((s32)npc->mAnimFrame < 4) {
            npc->mAnimTimer = 0x14;
        } else {
            npc->mAnimTimer = 8;
        }
    }
}
#pragma opt_propagation reset
#pragma opt_strength_reduction reset
#pragma defer_codegen reset
struct StateMethodData80317 { s32 adjustment; s32 offset; void* function; };
typedef void (Actor::*StateMethod80317)();
union StateMethodConstant80317 { StateMethodData80317 raw; StateMethod80317 method; };
StateMethodConstant80317 lbl_804AAE68 = {{0, -1, (void*)fn_80319658}};
StateMethodConstant80317 stateMethod80317_1 = {{0, -1, (void*)Snpc_UpdateTalkAndTurn}};
StateMethodConstant80317 stateMethod80317_2 = {{0, -1, (void*)fn_80318D74}};
StateMethodConstant80317 stateMethod80317_3 = {{0, -1, (void*)fn_80318B84}};
StateMethodConstant80317 stateMethod80317_4 = {{0, -1, (void*)fn_803187F4}};
StateMethodConstant80317 stateMethod80317_5 = {{0, -1, (void*)Snpc_UpdateSwitchAnimTalk}};
StateMethodConstant80317 stateMethod80317_6 = {{0, -1, (void*)Snpc_UpdateLinkedTalkA}};
StateMethodConstant80317 stateMethod80317_7 = {{0, -1, (void*)Snpc_UpdateLinkedTalkB}};
StateMethodConstant80317 stateMethod80317_8 = {{0, -1, (void*)fn_803193B4}};
StateMethod80317 lbl_804AAED4[9] = {lbl_804AAE68.method, stateMethod80317_1.method, stateMethod80317_2.method, stateMethod80317_3.method, stateMethod80317_4.method, stateMethod80317_5.method, stateMethod80317_6.method, stateMethod80317_7.method, stateMethod80317_8.method};

extern "C" {
s32 sSnpcSwitchAnimFrames[] = {2, 3, 4, 5, 4, 3};
s32 sSnpcLinkedA_AnimNextActive[] = {1, 0, 0, 5, 5, 0};
s32 sSnpcLinkedA_AnimNextIdle[] = {2, 2, 3, 4, 3, 3};
s32 sSnpcLinkedB_AnimNextActive[] = {1, 0, 5, 5, 0, 0};
s32 sSnpcLinkedB_AnimNextIdle[] = {4, 4, 3, 2, 2, 2};
u8 lbl_8053A1B0[] = {60, 10};

Actor* fn_80317EB8(Actor*, s16);
void fn_80319870(Actor*);
void fn_803199AC(u32*);
void fn_80319A58(char*);
void fn_80319B4C(Actor*);
void v04__5ActorFv();
void v05__5ActorFv();
void v07__5ActorFv();
void v08__5ActorFv();
void v09__5ActorFv();
void v10__5ActorFUlUl();
void v11__5ActorFv();
void v12__5ActorFv();
void v13__5ActorFv();
void v14__5ActorFv();
void v15__5ActorFv();
void v16__5ActorFv();
void v17__5ActorFiPf();
void v18__5ActorFiPf();
void* lbl_804AAFB8[] = {
    0, 0, (void*)fn_80317EB8, (void*)fn_80319B4C, (void*)fn_80319A58,
    (void*)fn_803199AC, (void*)v04__5ActorFv, (void*)v05__5ActorFv,
    (void*)fn_80319870, (void*)v07__5ActorFv, (void*)v08__5ActorFv,
    (void*)v09__5ActorFv, (void*)v10__5ActorFUlUl, (void*)v11__5ActorFv,
    (void*)v12__5ActorFv, (void*)v13__5ActorFv, (void*)v14__5ActorFv,
    (void*)v15__5ActorFv, (void*)v16__5ActorFv, (void*)v17__5ActorFiPf,
    (void*)v18__5ActorFiPf,
};
}
extern "C" void Actor_DrawSprite(void*, char*, s32, s32, s32, f32, f32);
static const f32 snpcScale = 1.0f;

#pragma pool_data on
static const char enemyBothSprite[] = "enemy_both_sob.bin";
static const char enemyBoth2Sprite[] = "enemy_both2_sob.bin";
static const char enemyGcSprite[] = "enemy_gc_sob.bin";
#pragma pool_data reset

extern "C" void fn_80319870(Actor* this_)
{
    extern void fn_80307AC8(void*, s32, void*, s32, s32, s32, s32);
    extern void Actor_SyncSpriteToGba(void*, s32, void*, s32, s32, s32, s32, s32, s32, s32);

    if (*((u8*)this_ + 0x270) != 0) {
        switch (*(s32*)((u8*)this_ + 0x23c) & 3) {
        case 1:
            Actor_DrawSprite(this_, (char*)enemyBothSprite, *(s32*)((u8*)this_ + 0x26c) + *(s32*)((u8*)this_ + 0x25c), 0, 7, snpcScale, snpcScale);
            fn_80307AC8(*(void**)((u8*)this_ + 0x198), *(s32*)((u8*)this_ + 4), (u8*)this_ + 0xc, *(s32*)((u8*)this_ + 0x26c) + *(s32*)((u8*)this_ + 0x25c), 0, 0, -1);
            break;
        case 2:
            Actor_DrawSprite(this_, (char*)enemyBoth2Sprite, *(s32*)((u8*)this_ + 0x26c) + *(s32*)((u8*)this_ + 0x25c), 0, 7, snpcScale, snpcScale);
            Actor_SyncSpriteToGba(*(void**)((u8*)this_ + 0x198), *(s32*)((u8*)this_ + 4), (u8*)this_ + 0xc, *(s32*)((u8*)this_ + 0x26c) + *(s32*)((u8*)this_ + 0x25c), 0, 2, -1, 0, 0, 0);
            break;
        case 3:
            Actor_DrawSprite(this_, (char*)enemyGcSprite, *(s32*)((u8*)this_ + 0x26c) + *(s32*)((u8*)this_ + 0x25c), 0, 7, snpcScale, snpcScale);
            break;
        }
    }
}

extern "C" void fn_803199AC(u32* param_1)
{
    u32 state;
    int cVar1;
    if (param_1[0x90] != 0) {
        cVar1 = ((Actor*)param_1)->v11();
        state = param_1[0x90];
        if ((state == 1 && (u8)cVar1 == 1) || (state == 2 && (u8)cVar1 == 0)) {
            *(u8*)(param_1 + 0x9c) = 0;
        } else {
            *(u8*)(param_1 + 0x9c) = 1;
        }
    }
    if (*(u8*)(param_1 + 0x9c) == 1) {
        (((Actor*)param_1)->*lbl_804AAED4[param_1[0x8e]])();
    }
}

#pragma opt_propagation off
extern "C" void fn_80319A58(char* param_1) {
    s32 count;
    char* actor;
    s32 off;
    s32 owner;
    u32 flags;
    s32 id;
    s32 i;
    if (*(u32*)(param_1 + 0x238) == 0) {
        count = *(s32*)((char*)GetActorPool() + 0x1008);
        i = 0;
        off = 0;
        for (; i < count; i++) {
            actor = *(char**)((char*)GetActorPool() + off + 8);
            if (actor != 0 && *(s32*)(actor + 0x1a0) == 0x4a494a49) {
                if (*(s32*)(actor + 4) == (owner = *(s32*)(param_1 + 4))) {
                    flags = *(u32*)(actor + 0x90);
                    if (((flags >> 16) & 0xff) == 0x2a) {
                        *(s32*)(param_1 + 0x258) = Actor_CreateByID(GetActorPool(), 0x534e5043, owner, actor + 0xc, (flags & 0xfff) | 0x90000, -1, -1);
                        id = *(s32*)(param_1 + 0x258);
                        if (id < 0) return;
                        char* obj = (char*)ActorPool_GetByHandle(GetActorPool(), id);
                        *(s32*)(obj + 0x258) = *(s32*)(param_1 + 0x198);
                        actor[0x11c] = 0;
                        return;
                    }
                }
            }
            off += 4;
        }
    }
}
#pragma opt_propagation reset
#pragma opt_propagation off
// Configures the actor from its spawn parameters, including its bounds and optional companion NPC.
extern "C" void fn_80319B4C(Actor* actor)
{
    u8* actorBytes = (u8*)actor;
    JGeometry::TVec3f npcSpawnPos;
    s32 npcHandle;
    u8* npcBytes;
    int actorCondition;
    u32 requiredCondition;

    *(s32*)(actorBytes + 0x230) = 0;
    *(s32*)(actorBytes + 0x234) = -1;
    *(s32*)(actorBytes + 0x244) = (*(u32*)(actorBytes + 0x90) & 0xfff) + 299;
    *(s32*)(actorBytes + 0x258) = -1;
    *(s32*)(actorBytes + 0x25c) = 0;
    *(s32*)(actorBytes + 0x260) = 0;
    *(s32*)(actorBytes + 0x264) = 2;
    *(s32*)(actorBytes + 0x268) = 0;

    switch ((*(u32*)(actorBytes + 0x90) >> 16) & 0xf) {
    case 0:
        *(s32*)(actorBytes + 0x238) = 0;
        *(s32*)(actorBytes + 0x23c) = 0;
        *(s32*)(actorBytes + 0x26c) = 0;
        break;
    case 1:
        *(s32*)(actorBytes + 0x238) = 1;
        *(s32*)(actorBytes + 0x23c) = 2;
        *(s32*)(actorBytes + 0x26c) = 0x2f;
        break;
    case 2:
        *(s32*)(actorBytes + 0x238) = 1;
        *(s32*)(actorBytes + 0x23c) = 1;
        *(s32*)(actorBytes + 0x26c) = 0xc3;
        break;
    case 3:
        *(s32*)(actorBytes + 0x238) = 2;
        *(s32*)(actorBytes + 0x23c) = 1;
        *(s32*)(actorBytes + 0x26c) = 0x12e;
        if (AreaManager_IsSwitchSet(GetAreaManager(), 2) == 1) {
            *(u8*)(actorBytes + 0x11c) = 0;
        }
        break;
    case 4:
        *(s32*)(actorBytes + 0x238) = 3;
        *(s32*)(actorBytes + 0x23c) = 1;
        *(s32*)(actorBytes + 0x26c) = 0x130;
        break;
    case 5:
        *(s32*)(actorBytes + 0x238) = 4;
        *(s32*)(actorBytes + 0x23c) = 3;
        *(s32*)(actorBytes + 0x26c) = 0x530;
        *(s32*)(actorBytes + 0x25c) = *(s32*)(actorBytes + 0x25c) | (*(s32*)(actorBytes + 0x264) << 1);
        break;
    case 6:
        *(s32*)(actorBytes + 0x238) = 5;
        *(s32*)(actorBytes + 0x23c) = 1;
        *(s32*)(actorBytes + 0x26c) = 0x132;
        *(s32*)(actorBytes + 0x244) = 0x580;
        *(s32*)(actorBytes + 0x264) = 0;
        break;
    case 7:
        npcSpawnPos = *(JGeometry::TVec3f*)(actorBytes + 0xc);
        npcSpawnPos.x += 48.0f;
        *(s32*)(actorBytes + 0x258) = Actor_CreateByID(GetActorPool(), 'SNPC', *(s32*)(actorBytes + 4), (char*)&npcSpawnPos, 0x80000, -1, -1);
        npcHandle = *(s32*)(actorBytes + 0x258);
        if (npcHandle >= 0) {
            npcBytes = (u8*)ActorPool_GetByHandle(GetActorPool(), npcHandle);
            *(s32*)(npcBytes + 0x258) = *(s32*)(actorBytes + 0x198);
        }
        *(s32*)(actorBytes + 0x238) = 6;
        *(s32*)(actorBytes + 0x23c) = 1;
        *(s32*)(actorBytes + 0x26c) = 0x126;
        *(s32*)(actorBytes + 0x244) = 0x591;
        *(s32*)(actorBytes + 0x260) = 10;
        if (isRoomSwitchSet(GetAreaManager(), 0x1f) == 1) {
            *(s32*)(actorBytes + 0x264) = 3;
        }
        break;
    case 8:
        *(s32*)(actorBytes + 0x238) = 7;
        *(s32*)(actorBytes + 0x23c) = 1;
        *(s32*)(actorBytes + 0x26c) = 0x120;
        *(s32*)(actorBytes + 0x244) = 0x58e;
        *(s32*)(actorBytes + 0x260) = 20;
        if (isRoomSwitchSet(GetAreaManager(), 0x1e) == 1) {
            *(s32*)(actorBytes + 0x264) = 3;
        }
        break;
#if defined(VERSION_G4SE01)
    case 9:
#else
    case 10:
#endif
        *(s32*)(actorBytes + 0x238) = 8;
        *(s32*)(actorBytes + 0x23c) = 2;
        *(s32*)(actorBytes + 0x26c) = 0x315;
        break;
#if defined(VERSION_G4SE01)
    case 10:
#else
    case 9:
#endif
        *(s32*)(actorBytes + 0x238) = 2;
        *(s32*)(actorBytes + 0x23c) = 2;
        *(s32*)(actorBytes + 0x26c) = 0x37e;
        *(s32*)(actorBytes + 0x260) = 0x3c;
        if (AreaManager_IsSwitchSet(GetAreaManager(), 2) == 1) {
            *(u8*)(actorBytes + 0x11c) = 0;
        }
        break;
    }

    if (*(u32*)(actorBytes + 0x238) == 0) {
        *(f32*)(actorBytes + 0x248) = -10.0f;
        *(f32*)(actorBytes + 0x24c) = -2.0f;
        *(f32*)(actorBytes + 0x250) = 16.0f;
        *(f32*)(actorBytes + 0x254) = 18.0f;
    } else {
        *(f32*)(actorBytes + 0x248) = -8.0f;
        *(f32*)(actorBytes + 0x24c) = -8.0f;
        *(f32*)(actorBytes + 0x250) = 8.0f;
        *(f32*)(actorBytes + 0x254) = 8.0f;
        const Tu80317WordPair* __restrict bounds=(Tu80317WordPair*)(actorBytes+0x248);
        u32 minYBits;
        u32 minXBits;
        minXBits=bounds[0].first;
        minYBits=bounds[0].second;
        *(u32*)(actorBytes+0x60)=minXBits;
        *(u32*)(actorBytes+0x64)=minYBits;
        u32 maxYBits;
        u32 maxXBits;
        maxXBits=bounds[1].first;
        maxYBits=bounds[1].second;
        *(u32*)(actorBytes+0x68)=maxXBits;
        *(u32*)(actorBytes+0x6c)=maxYBits;
    }

    if ((*(u32*)(actorBytes + 0x90) >> 27) != 0) {
        *(u32*)(actorBytes + 0x240) = (*(u32*)(actorBytes + 0x90) >> 24) & 3;
        actorCondition = actor->v11();
        requiredCondition=*(u32*)(actorBytes+0x240);
        if ((requiredCondition == 1 && (u8)actorCondition == 1) || (requiredCondition == 2 && (u8)actorCondition == 0)) {
            *(u8*)(actorBytes + 0x270) = 0;
        } else {
            *(u8*)(actorBytes + 0x270) = 1;
        }
    } else {
        *(u32*)(actorBytes + 0x240) = 0;
        *(u8*)(actorBytes + 0x270) = 1;
    }
}
#pragma opt_propagation reset



#include "JSystem/JAudio/JASFakeMatchFSA.h"
