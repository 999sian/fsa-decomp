#include "types.h"
#include "Game/SinitPoolChain.h"
#include "JSystem/JGeometry/Vec.h"
#include "Game/DebugMessage.h"
#include "dolphin/pad.h"
#ifndef dtor_80084580
#define dtor_80084580(p) (::operator delete(p))
#endif

extern "C" void __dt__5ActorFv(void* this_, int flag);
extern "C" u8 fn_802308E0(s32 p);
extern void* lbl_804B1A48[];
extern void* gPadState;
extern u8* gHud;
struct Tu80442Vec3 { f32 x; f32 y; f32 z; };
extern "C" s32 PlayerIndexToPadChannel(s32 i);
extern "C" u32 Pad_GetHeldButtons(void* p, s32 i, u32 mask);
extern "C" u32 Pad_GetTriggeredButtons(void* p, s32 i, u32 mask);
extern "C" void Players_SetGroupHoldMode(s32 p, s32 a);
extern "C" void PlayerMgr_OfferInteraction(s32 a, s32 b, s32 c, s32 d, s32 e);
extern "C" s32 Talk_GetRequestingPlayer(s32 a);
extern "C" u8 Talk_IsFinished(s32 a, s32 b);
extern "C" u8 Msg_TryShowForPlayer(s32 a, s32 b, s32 c, s32 d, void* e, s32 f);
extern "C" void* fn_80442C64(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        *(void**)this_ = lbl_804B1A48;
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            dtor_80084580(this_);
        }
    }
    return this_;
}

#pragma opt_lifetimes off
extern "C" void fn_80442CC4(void* actor) { // Select a message ID with the controller and preview the message.
    s32 playerIndex;
    u8* self = (u8*)actor;
    playerIndex = *(u32*)(self + DEBUG_MESSAGE_SPAWN_PARAM) >> 28;
    switch (*(s32*)(self + DEBUG_MESSAGE_STATE)) {
    case DEBUG_MESSAGE_SELECT:
        if (Pad_GetHeldButtons(gPadState, PlayerIndexToPadChannel(playerIndex), PAD_BUTTON_X) != 0) {
            if (Pad_GetTriggeredButtons(gPadState, PlayerIndexToPadChannel(playerIndex), PAD_BUTTON_A) != 0) {
                gHud[playerIndex + 0x1f0] = 2;
                Players_SetGroupHoldMode(playerIndex, 0);
                *(u8*)(self + DEBUG_MESSAGE_ACTOR_ACTIVE) = 0;
                return;
            }
        }
        if (Pad_GetHeldButtons(gPadState, PlayerIndexToPadChannel(playerIndex), PAD_BUTTON_A) != 0) {
            if (Pad_GetHeldButtons(gPadState, PlayerIndexToPadChannel(playerIndex), PAD_BUTTON_B) != 0) {
                if (Pad_GetTriggeredButtons(gPadState, PlayerIndexToPadChannel(playerIndex), PAD_BUTTON_RIGHT) != 0) {
                    *(s32*)(self + DEBUG_MESSAGE_ID) += 0x64;
                } else if (Pad_GetTriggeredButtons(gPadState, PlayerIndexToPadChannel(playerIndex), PAD_BUTTON_LEFT) != 0) {
                    if (*(u32*)(self + DEBUG_MESSAGE_ID) > 0x64) {
                        *(s32*)(self + DEBUG_MESSAGE_ID) -= 0x64;
                    } else {
                        *(s32*)(self + DEBUG_MESSAGE_ID) = 1;
                    }
                }
            } else {
                if (Pad_GetTriggeredButtons(gPadState, PlayerIndexToPadChannel(playerIndex), PAD_BUTTON_RIGHT) != 0) {
                    *(s32*)(self + DEBUG_MESSAGE_ID) += 0xa;
                } else if (Pad_GetTriggeredButtons(gPadState, PlayerIndexToPadChannel(playerIndex), PAD_BUTTON_LEFT) != 0) {
                    if (*(u32*)(self + DEBUG_MESSAGE_ID) > 0xa) {
                        *(s32*)(self + DEBUG_MESSAGE_ID) -= 0xa;
                    } else {
                        *(s32*)(self + DEBUG_MESSAGE_ID) = 1;
                    }
                }
            }
        } else {
            if (Pad_GetTriggeredButtons(gPadState, PlayerIndexToPadChannel(playerIndex), PAD_BUTTON_RIGHT) != 0) {
                *(s32*)(self + DEBUG_MESSAGE_ID) += 1;
            } else if (Pad_GetTriggeredButtons(gPadState, PlayerIndexToPadChannel(playerIndex), PAD_BUTTON_LEFT) != 0) {
                if (*(u32*)(self + DEBUG_MESSAGE_ID) > 1) {
                    *(s32*)(self + DEBUG_MESSAGE_ID) -= 1;
                } else {
                    *(s32*)(self + DEBUG_MESSAGE_ID) = 1;
                }
            }
        }
        if (Pad_GetHeldButtons(gPadState, PlayerIndexToPadChannel(playerIndex), PAD_TRIGGER_R) != 0) {
            if (Pad_GetHeldButtons(gPadState, PlayerIndexToPadChannel(playerIndex), PAD_TRIGGER_R) != 0) {
                if (Pad_GetTriggeredButtons(gPadState, PlayerIndexToPadChannel(playerIndex), PAD_BUTTON_A) != 0) {
                    *(s32*)(self + DEBUG_MESSAGE_STATE) = DEBUG_MESSAGE_OPEN;
                    Players_SetGroupHoldMode(playerIndex, 0);
                }
            }
        }
        break;
    case DEBUG_MESSAGE_OPEN: {
        PlayerMgr_OfferInteraction(playerIndex, *(s32*)(self + DEBUG_MESSAGE_ACTOR_ROOM), *(s32*)(self + DEBUG_MESSAGE_ACTOR_HANDLE), 0, 0);
        s32 ownerIndex = Talk_GetRequestingPlayer(*(s32*)(self + DEBUG_MESSAGE_ACTOR_HANDLE));
        if (ownerIndex == playerIndex) {
            s32 handle = *(s32*)(self + DEBUG_MESSAGE_ACTOR_HANDLE);
            s32 actorRoom = *(s32*)(self + DEBUG_MESSAGE_ACTOR_ROOM);
            JGeometry::TVec3<f32> position(*(JGeometry::TVec3<f32>*)(self + DEBUG_MESSAGE_POSITION));
            if (Msg_TryShowForPlayer(playerIndex, *(s32*)(self + DEBUG_MESSAGE_ID), handle, actorRoom, &position, 0x10)) {
                *(s32*)(self + DEBUG_MESSAGE_STATE) = DEBUG_MESSAGE_WAIT;
            } else {
                gHud[playerIndex + 0x1f0] = 2;
                *(u8*)(self + DEBUG_MESSAGE_ACTOR_ACTIVE) = 0;
            }
        }
        break;
    }
    case DEBUG_MESSAGE_WAIT:
        PlayerMgr_OfferInteraction(playerIndex, *(s32*)(self + DEBUG_MESSAGE_ACTOR_ROOM), *(s32*)(self + DEBUG_MESSAGE_ACTOR_HANDLE), 0, 0);
        if (Talk_IsFinished(playerIndex, *(s32*)(self + DEBUG_MESSAGE_ACTOR_HANDLE))) {
            gHud[playerIndex + 0x1f0] = 2;
            *(u8*)(self + DEBUG_MESSAGE_ACTOR_ACTIVE) = 0;
        }
        break;
    }
}
#pragma opt_lifetimes reset
extern "C" void fn_80443064(void* this_)
{
    if (fn_802308E0(*(u32*)((u8*)this_ + 0x90) >> 28) == 0) {
        *((u8*)this_ + 0x11c) = 0;
    }
    *(s32*)((u8*)this_ + 0x230) = 0;
    *(s32*)((u8*)this_ + 0x234) = 1;
}
