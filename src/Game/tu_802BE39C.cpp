// TU 0x802BE39C-0x802BE8F8.
#include "types.h"

void operator delete(void* p);
extern "C" void __dt__5ActorFv(void* this_, int how);

extern void* lbl_804A8B20[];
extern "C" void* fn_802BE39C(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        *(void**)this_ = lbl_804A8B20;
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            operator delete(this_);
        }
    }
    return this_;
}

extern "C" void fn_802BE3FC(void) {}

#include "Game/Actor.h"

extern "C" u8* GetAreaManager(void);
extern "C" u8 isRoomSwitchSet(void* mgr, u32 id);
extern "C" u8 AreaManager_IsActorClearFlagSet(void* mgr, u32 id);
extern "C" void fn_80134DE4(void* game, s32 code, s32 param);
extern "C" void AreaManager_ShakeRoom(void* mgr, s32 room, s32 a, f32 x, f32 y);
extern "C" void Actor_DeactivateAndSetClearFlag(void* this_);
extern void* gGameContext;

// After the trigger switch turns on, shake the room if requested and set or toggle the output on expiry.
extern "C" void TimedSwitchActor_Update(TimedSwitchActor* actor) {
    switch (actor->state) {
    case TimedSwitchActor::Waiting:
        if (isRoomSwitchSet(GetAreaManager(), actor->triggerSwitch)) {
            actor->state = TimedSwitchActor::Counting;
            if (actor->mode >= TimedSwitchActor::WeakShake && actor->mode <= TimedSwitchActor::DecreaseShake && !AreaManager_IsActorClearFlagSet(GetAreaManager(), actor->field_16C)) {
                fn_80134DE4(gGameContext, 10, actor->period);
            }
        }
        break;
    case TimedSwitchActor::Counting:
        if (!AreaManager_IsActorClearFlagSet(GetAreaManager(), actor->field_16C)) {
            if (actor->mode >= TimedSwitchActor::WeakShake && actor->mode <= TimedSwitchActor::DecreaseShake) {
                AreaManager_ShakeRoom(GetAreaManager(), actor->mRoom, 0, actor->shakeStrength, 0.0f);
                actor->stepTimer--;
                if (actor->stepTimer == 0) {
                    actor->stepTimer = actor->stepInterval;
                    if (actor->mode == TimedSwitchActor::IncreaseShake) {
                        actor->shakeStrength += 1.0f;
                        if (actor->shakeStrength >= 5.0f) {
                            actor->shakeStrength = 5.0f;
                        }
                    } else if (actor->mode == TimedSwitchActor::DecreaseShake) {
                        actor->shakeStrength -= 1.0f;
                        if (actor->shakeStrength <= 1.0f) {
                            actor->shakeStrength = 1.0f;
                        }
                    }
                }
            }
            actor->timer--;
        } else {
            actor->timer = 0;
        }
        if (actor->timer == 0) {
            if (actor->mode == TimedSwitchActor::Toggle) {
                actor->timer = actor->period;
                actor->outputState ^= 1;
                if (actor->outputState != 0) {
                    actor->v10(0xff, 1);
                } else {
                    actor->v10(0xff, 0);
                }
            } else {
                actor->v10(0xff, 1);
                actor->state = TimedSwitchActor::Finished;
            }
        }
        break;
    case TimedSwitchActor::Finished:
        Actor_DeactivateAndSetClearFlag(actor);
        break;
    }
}

static const f32 lbl_8046D448[6] = {0.0f, 2.0f, 4.0f, 5.0f, 1.0f, 5.0f};

extern "C" void fn_802BE628(TimedSwitchActor* actor) {
    u32 p = actor->field_90;
    actor->period = p & 0x3ffff;
    actor->mode = (actor->field_90 >> 19) & 7;
    actor->triggerSwitch = (actor->field_90 >> 22) & 0x1f;
    actor->unk_254 = (actor->field_90 >> 18) & 1;
    actor->outputState = 0;
    actor->timer = actor->period;
    actor->shakeStrength = lbl_8046D448[actor->mode];
    actor->stepTimer = 1;
    actor->stepInterval = 1;
    if (actor->mode == TimedSwitchActor::IncreaseShake || actor->mode == TimedSwitchActor::DecreaseShake) {
        actor->stepTimer = actor->timer / 5;
        actor->stepInterval = actor->stepTimer;
    }
    actor->state = TimedSwitchActor::Waiting;
}

#include "JSystem/JAudio/JASFakeMatchFSA.h"

static u8 lbl_804D2BD4[0x94];
