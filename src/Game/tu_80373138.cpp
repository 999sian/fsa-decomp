#include "Game/RegionalOffsets.h"
#include "Game/SinitPoolChain.h"
#include "JSystem/JGeometry/Vec.h"
#define Vec ActorVec
#include "Game/Actor.h"
#include "Game/SinitPoolChain.h"
#include "JSystem/JKernel/JKRArchive.h"
#include "JSystem/JAudio/JASFakeMatchFSA.h"


extern "C" char lbl_804AE574[];
extern "C" void __dt__5ActorFv(Actor*, s32);
extern "C" const f32 lbl_80542E50;
extern "C" const f32 lbl_80542E54;
extern "C" s32 sPswbPoseDurations[];
extern "C" u8 Players_TryHoldAll(void);
extern "C" u8 Players_SetAllHoldMode(s32 i);
extern "C" Vec* GetPlayerPosition(s32 i);
extern "C" void SetPlayerPoseAtPosition(s32 i, Vec* pos, s32 a, s32 b, s32 c, s32 d, s32 e);
extern "C" void PlayPlayerSoundByIndex(s32 i, s32 id);
extern "C" Actor* fn_80373138(Actor* this_, s16 del) {
    if (this_ != 0) {
        *(void**)this_ = lbl_804AE574;
        __dt__5ActorFv(this_, 0);
        if (del > 0) {
            operator delete(this_);
        }
    }
    return this_;
}

/* 'PSWB': a wide switch that all four players have to pull at once ("4hippari_switch" in its textures). They
 * grab it, or each other in a chain, and pull the same way. */
struct PswbActor : Actor {
    /* 0x230 */ JGeometry::TVec3<f32> mStandPos; /* 16 below the switch, where it was when the pull began */
    /* 0x23C */ s32 mFrame;                      /* 0-4, the further it's pulled; picks the texture */
    /* 0x240 */ u8 mPulledOut;                   /* 1 once pulled all the way; it never slides back */
    /* 0x244 */ f32 mPull;                       /* how far it's pulled, 0 to 14 */
    /* 0x248 */ s32 mPoseTimer;                  /* frames left of this step of the players' poses */
    /* 0x24C */ s32 mPoseState;                  /* -1 none, 0 waiting to take the players' control, 4 posing them */
    /* 0x250 */ s32 mPoseStep;                   /* 0-13, see Pswb_UpdatePlayerPoses */
    /* 0x254 */ u8 mActivated;                   /* 1 once the poses have been started */
};

// Pose all four players after the pull and activate the switch during the final pose.
extern "C" void Pswb_UpdatePlayerPoses(Actor* actor) {
    PswbActor* sw = (PswbActor*)actor;
    s32 player;
    s32 state = sw->mPoseState;
    if (state < 0) {
        return;
    }
    if (state < 4) {
        if (!Players_TryHoldAll()) {
            return;
        }
        sw->mPoseState = 4;
        sw->mPoseTimer = 50;
        sw->mPoseStep = 0;
        for (player = 0; player < 4; player++) {
            Vec* playerPos = GetPlayerPosition(player);
            JGeometry::TVec3<f32> pos = *(JGeometry::TVec3<f32>*)playerPos;
            SetPlayerPoseAtPosition(player, (Vec*)&(pos + JGeometry::TVec3<f32>(lbl_80542E50, lbl_80542E54, lbl_80542E50)), 0x2e2, 0xff, -0x80, -0x80, 1);
        }
        return;
    }
    if (sw->mPoseStep == 0 && sw->mPoseTimer > 30) {
        for (player = 0; player < 4; player++) {
            Vec* playerPos = GetPlayerPosition(player);
            JGeometry::TVec3<f32> pos = *(JGeometry::TVec3<f32>*)playerPos;
            SetPlayerPoseAtPosition(player, (Vec*)&pos, 0x2e2, 0xff, -0x80, -0x80, 1);
        }
        return;
    }
    if (sw->mPoseStep < 13) {
        if (sw->mPoseTimer == 0) {
            sw->mPoseStep += 1;
            sw->mPoseTimer = sPswbPoseDurations[sw->mPoseStep];
            for (player = 0; player < 4; player++) {
                Vec* playerPos = GetPlayerPosition(player);
                JGeometry::TVec3<f32> pos = *(JGeometry::TVec3<f32>*)playerPos;
                SetPlayerPoseAtPosition(player, (Vec*)&pos, sw->mPoseStep + 0xdb, 0xff, -0x80, -0x80, 1);
                if (sw->mPoseStep == 1) {
                    PlayPlayerSoundByIndex(player, 0x10001);
                }
            }
            if (sw->mPoseStep == 13) {
                sw->mPoseTimer = 25;
            }
        }
    } else {
        if (sw->mPoseTimer == 0) {
            if (Players_SetAllHoldMode(0)) {
                sw->mPoseState = -1;
            }
        } else if (sw->mPoseTimer == 15) {
            actor->v10(0xff, 1);
        }
    }
}

extern "C" char lbl_804AE560[];
extern "C" u8* gGameContext;
extern "C" u8* gGraphicsMgr;
extern "C" void Sprite_DrawTexture(u8*, u8*, u32, s32);
extern "C" void fn_80373434(u8* this_) {
    JKRArchive* obj = *(JKRArchive**)(gGameContext + GAME_UI_ARCHIVE);
    const char* val = ((const char**)lbl_804AE560)[*(s32*)(this_ + 0x23c)];
    void* r = obj->getResource('TIMG', val);
    if (*(s32*)(this_ + 4) < 8) {
        Sprite_DrawTexture(*(u8**)(gGraphicsMgr + 0x20), this_ + 0xc, (u32)r, 0);
    }
}

/* First player grabbing the actor `handle`, with the point 16 units in front of them in the box; -1 none. */
extern "C" s32 fn_80239470(f32* box, s32 room, s32 handle);
/* How many players are pulling the actor `handle`, or 0 if they don't all face the same way. */
extern "C" s32 fn_80238A68(s32 handle);
/* Gives every player the box as one of the areas actor `handle` takes up. */
extern "C" void Players_RegisterArea(f32* box, s32 room, s32 handle);
/* Plays a sound effect at an actor. */
extern "C" void Actor_PlaySound(Actor* this_, s32 id, s32 arg);
/* How far down the box is moved for each mFrame: 0, 0, 5, 8, 11. */
extern "C" f32 lbl_80474F98[];
#pragma opt_lifetimes off
// PSWB update (v03): the switch comes out while all four players pull it and slides back otherwise, until it's
// pulled all the way. Then it stays out and takes the players' control to pose them; Pswb_UpdatePlayerPoses runs the
// poses and activates the switch (v10) near their end.
extern "C" void fn_803734B4(PswbActor* this_) {
    PswbActor* p = this_;
    f32 box[4];
    s32 pullers;
    s32 i;

    p->mVel.x = 0.0f;
    p->mVel.y = 0.0f;
    p->mVel.z = 0.0f;
    if (p->mPoseTimer > 0) {
        p->mPoseTimer -= 1;
    }
    Pswb_UpdatePlayerPoses(this_);

    pullers = 0;
    box[0] = -32.0f;
    box[1] = -8.0f;
    box[2] = 32.0f;
    box[3] = 8.0f;
    box[0] += p->mPos.x;
    box[1] += p->mPos.y;
    box[2] += p->mPos.x;
    box[3] += p->mPos.y;
    if (fn_80239470(box, p->mRoom, p->field_198) >= 0) {
        pullers = fn_80238A68(p->field_198);
        if (pullers > 4) {
            pullers = 4;
        }
    }

    // The area it takes up, moved down as it comes out.
    if (p->mPull >= 3.0f) {
        box[0] = p->field_60;
        box[1] = p->field_64;
        box[2] = p->field_68;
        box[3] = p->field_6C;
    } else {
        box[0] = p->field_70.x;
        box[1] = p->field_70.y;
        box[2] = p->field_70.z;
        box[3] = p->field_7C.x;
    }
    box[0] += p->mPos.x;
    box[1] += p->mPos.y;
    box[2] += p->mPos.x;
    box[3] += p->mPos.y;
    f32 zero = 0.0f;
    f32 offsetY = lbl_80474F98[p->mFrame];
    box[0] += zero;
    box[1] += offsetY;
    box[2] += zero;
    box[3] += offsetY;

    if (pullers == 4) {
        Players_RegisterArea(box, p->mRoom, p->field_198);
        if (p->mPulledOut != 0) {
            p->mPull = 14.0f;
        } else if (p->mPull >= 11.0f) {
            p->mPull += 0.05f;
            if (p->mPull >= 14.0f) {
                p->mPull = 14.0f;
                if (p->mActivated == 0) {
                    p->mPulledOut = 1;
                    Actor_PlaySound(this_, 0x3004b, 0);
                    p->mActivated = 1;
                    if (Players_TryHoldAll()) {
                        p->mPoseTimer = 50;
                        p->mPoseState = 4;
                        p->mPoseStep = 0;
                        for (i = 0; i < 4; i++) {
                            JGeometry::TVec3<f32> playerPos = *(JGeometry::TVec3<f32>*)GetPlayerPosition(i);
                            SetPlayerPoseAtPosition(i, (ActorVec*)&static_cast<const JGeometry::TVec3<f32>&>(playerPos + JGeometry::TVec3<f32>(0.0f, 7.0f, 0.0f)), 0x2e2, 0xff, -0x80, -0x80, 1);
                        }
                    } else {
                        p->mPoseState = 0;
                    }
                }
            }
        } else {
            if (p->mPull <= 0.0f) {
                p->mStandPos = *(JGeometry::TVec3<f32>*)&p->mPos;
                p->mStandPos.y += 16.0f;
            }
            // It resists at first, and again near the end (above).
            if (p->mPull < 3.0f) {
                p->mPull += 0.05f;
            } else {
                p->mPull += 0.125f;
            }
        }
    } else if (p->mPulledOut != 0) {
        p->mPull = 14.0f;
    } else {
        p->mPull -= 0.25f;
        if (p->mPull < zero) {
            p->mPull = zero;
        }
    }

    if (p->mPull < 3.0f) {
        p->mFrame = 0;
    } else if (p->mPull < 8.0f) {
        p->mFrame = 1;
    } else if (p->mPull < 11.0f) {
        p->mFrame = 2;
    } else if (p->mPull < 14.0f) {
        p->mFrame = 3;
    } else {
        p->mFrame = 4;
    }
}
#pragma opt_lifetimes reset
extern "C" const f32 lbl_80542E50;
extern "C" const f32 lbl_80542E58;
extern "C" const f32 lbl_80542E5C;
extern "C" const f32 lbl_80542E60;
extern "C" const f32 lbl_80542E64;
extern "C" const f32 lbl_80542E6C;
extern "C" const f32 lbl_80542E84;
extern "C" void fn_803738DC(Actor* this_) {
    this_->field_60 = lbl_80542E58;
    this_->field_64 = lbl_80542E5C;
    this_->field_68 = lbl_80542E60;
    this_->field_6C = lbl_80542E64;
    this_->field_70.x = lbl_80542E58;
    this_->field_70.y = lbl_80542E5C;
    this_->field_70.z = lbl_80542E60;
    this_->field_7C.x = lbl_80542E84;
    this_->field_7C.y = lbl_80542E50;
    this_->field_7C.z = lbl_80542E50;
    this_->field_88 = lbl_80542E50;
    this_->field_8C = lbl_80542E50;
    this_->field_108 = 0;
    *(s32*)((u8*)this_ + 0x23c) = 0;
    *(u8*)((u8*)this_ + 0x240) = *(u8*)((u8*)this_ + 0x254) = this_->v11();
    if (*(u8*)((u8*)this_ + 0x240)) {
        *(f32*)((u8*)this_ + 0x244) = lbl_80542E6C;
    } else {
        *(f32*)((u8*)this_ + 0x244) = lbl_80542E50;
    }
    this_->field_3C.x = lbl_80542E50;
    this_->field_3C.y = lbl_80542E50;
    this_->field_3C.z = lbl_80542E50;
    *(s32*)((u8*)this_ + 0x248) = 0;
    *(s32*)((u8*)this_ + 0x24c) = -1;
    *(s32*)((u8*)this_ + 0x250) = 0;
}


