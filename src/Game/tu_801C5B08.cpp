#include "Game/RegionalOffsets.h"
#include "types.h"
// Initialize the nine shared JAS pools once and register their destructors.
#include "Game/SinitPoolChain.h"
#include "Game/Slk2.h"
#include "JSystem/JMath/JMath.h"

#include "JSystem/JGeometry/Vec.h"

struct Unk801C5B08 {
    u8 unk_00[0x4];
    s32 field_04;
    u8 unk_08[0x4];
    f32 field_0C;
    f32 field_10;
    f32 field_14;
    u8 unk_18[0x230 - 0x18];
    u32 field_230;
    u8 unk_234[0x248 - 0x234];
    s32 field_248;
    s32 field_24C;
    u8 unk_250[0x338 - 0x250];
    s32 field_338;
    s16 field_33C;
    u8 unk_33E[0x358 - 0x33E];
    u8 field_358[0x524 - 0x358];
    u32 field_524;
    u8 unk_528[0x590 - 0x528];
    s32 field_590;
    u8 unk_594[0x597 - 0x594];
    u8 field_597;
    u8 field_598;
    u8 field_599;
    u8 field_59A;
    u8 unk_59B[0x5AC - 0x59B];
    f32 field_5AC;
};
extern "C" s16 Actor_AngleToPlayerRecord(void* p, s32 idx);
extern "C" u8 fn_801CC9F8(void* p, s32 idx);
extern "C" u8* GetAreaManager(void);
extern "C" u8 fn_801C5340(void);
extern "C" void fn_801C5EBC(u8* this_, s32 state, u8 flag);
extern "C" void Slk2_SetState(void* p, s32 state);
extern "C" s32 Actor_FindPlayerInRange(void* p, void* pos, f32 radius);
extern "C" void fn_801C6260(void* p);
extern "C" u8 fn_801D0DD4(void* p);
extern "C" s32 RandomInt(s32 n);
extern "C" void* GetCurrentSlotPtr(void* p);
// Returns the position by value; declared here with its result pointer spelled out.
extern "C" void Rail_GetNodePos(JGeometry::TVec3f* out, void* slot, s32 room);
extern "C" u8 Rail_HasNeighborWithDifferentId(void* slot, s32 room);
extern "C" s32 fn_801D02E0(void* p, void* pos);
extern void* gGameContext;
extern const f32 lbl_8053EE68;
extern const f32 lbl_8053EE6C;
extern const f32 lbl_8053EE70;
extern const f32 lbl_8053EE74;
extern const f32 lbl_8053EE78;
extern const f32 lbl_8053EE7C;
extern const f32 lbl_8053EE80;

struct TuRandom {
    u32 seed;
    u32 get() {
        seed = (seed * 0x19660d) + 0x3c6ef35f;
        return seed;
    }
    f32 get_ufloat_1() {
        union {
            f32 f;
            u32 s;
        } out;
        out.s = (this->get() >> 9) | 0x3f800000;
        return out.f - lbl_8053EE68;
    }
};

static inline f32 tuRandStored(u32& bits) {
    u8* rng = (u8*)gGameContext;
    *(u32*)(rng + GAME_RNG_SEED) = *(u32*)(rng + GAME_RNG_SEED) * 0x19660d + 0x3c6ef35f;
    bits = (*(u32*)(rng + GAME_RNG_SEED) >> 9) | 0x3f800000;
    return *(f32*)&bits - lbl_8053EE68;
}

static inline f32 tuRand01() {
    u8* g = (u8*)gGameContext;
    *(u32*)(g + GAME_RNG_SEED) = *(u32*)(g + GAME_RNG_SEED) * 0x19660d + 0x3c6ef35f;
    u32 bits = (*(u32*)(g + GAME_RNG_SEED) >> 9) | 0x3f800000;
    return *(f32*)&bits - lbl_8053EE68;
}
extern "C" s32 fn_800FE2E4(void* slot, const JGeometry::TVec3f& pos, s32 room);
#pragma opt_lifetimes off
#pragma opt_propagation off
// Choose Shadow Link's next combat action from the nearest player, room, and rail position.
extern "C" void fn_801C5B08(Slk2* shadowLink, u8 updateFlag) {
    if (fn_801C5340() != 0) {
        shadowLink->mFlags |= 0x2000000;
        Slk2_SetState(shadowLink, 0x1e);
    } else {
        u8 takeRailAction;
        s32 targetPlayer;
        s32 nearestPlayer = Actor_FindPlayerInRange(shadowLink, &shadowLink->mPosX, shadowLink->mSightRadius);
        if (nearestPlayer < 0) {
            if (((TuRandom*)((u8*)gGameContext + GAME_RNG_SEED))->get_ufloat_1() < lbl_8053EE6C) {
                Slk2_SetState(shadowLink, 0xf);
            } else {
                Slk2_SetState(shadowLink, 0x11);
            }
        } else {
            targetPlayer = nearestPlayer;
            shadowLink->mTargetPlayer = targetPlayer;
            fn_801C6260(shadowLink);
            if (shadowLink->mState == 0x1b) {
                u8 railIndex;
                s32 roomIndex;
                if (shadowLink->mEvadeCooldown == 0 && shadowLink->mStateTimer >= 0xf0 && fn_801D0DD4(shadowLink) != 0 &&
                    (shadowLink->mAbilities & SLK2_NO_EVADE) == 0) {
                    roomIndex = shadowLink->mRoom;
                    u8* roomData = GetAreaManager();
                    if (roomData[0x10000 + roomIndex + 0x31df] != 0 && fn_801CC9F8(&shadowLink->mPosX, shadowLink->mRoom) == 0) {
                        if (((TuRandom*)((u8*)gGameContext + GAME_RNG_SEED))->get_ufloat_1() < lbl_8053EE70) {
                            shadowLink->mMoveAngle = SLK2_ANGLE_RIGHT;
                        } else {
                            shadowLink->mMoveAngle = SLK2_ANGLE_LEFT;
                        }
                    } else {
                        shadowLink->mMoveAngle = Actor_AngleToPlayerRecord(shadowLink, targetPlayer);
                        s32 angleJitter = RandomInt(0x4001) - 0x2000;
                        shadowLink->mMoveAngle += angleJitter;
                    }
                    Slk2_SetState(shadowLink, SLK2_STATE_EVADE_HOP);
                    shadowLink->mEvadeCooldown = 0xb4;
                } else {
                    takeRailAction = 0;
                    if (shadowLink->field_599 == 0) {
                        u8 savedRailCursor = ((u8*)GetCurrentSlotPtr(shadowLink->mRail))[3];
                        JGeometry::TVec3f railPosition;
                        JGeometry::TVec3f position(*(JGeometry::TVec3f*)&shadowLink->mPosX);
                        railIndex = fn_800FE2E4(GetCurrentSlotPtr(shadowLink->mRail), position, shadowLink->mRoom);
                        u8* slot = (u8*)GetCurrentSlotPtr(shadowLink->mRail);
                        if (savedRailCursor < slot[2]) {
                            slot[3] = savedRailCursor;
                        }
                        Rail_GetNodePos(&railPosition, GetCurrentSlotPtr(shadowLink->mRail), railIndex);
                        JGeometry::TVec3f railPoint(railPosition);
                        f32 dx = railPoint.x - shadowLink->mPosX;
                        f32 dy = railPoint.y - shadowLink->mPosY;
                        f32 dx2 = dx * dx;
                        f32 dy2 = dy * dy;
                        if (dx2 + dy2 <= lbl_8053EE74) {
                            if (Rail_HasNeighborWithDifferentId(GetCurrentSlotPtr(shadowLink->mRail), railIndex)) {
                                takeRailAction = 1;
                            } else {
                                s16 railAngle;
                                railAngle = fn_801D02E0(shadowLink, &railPoint);
                                if (lbl_8053EE78 * JMAAbs((f32)(s16)(shadowLink->mMoveAngle - railAngle)) <= lbl_8053EE7C) {
                                    if (((TuRandom*)((u8*)gGameContext + GAME_RNG_SEED))->get_ufloat_1() < lbl_8053EE80) {
                                        takeRailAction = 1;
                                    }
                                }
                            }
                        }
                    }
                    if (takeRailAction) {
                        shadowLink->mFlags |= 0x200000;
                        Slk2_SetState(shadowLink, 0x11);
                        shadowLink->mFlags &= ~0x200000;
                        shadowLink->field_598 = 0x78;
                    } else {
                        fn_801C5EBC((u8*)shadowLink, targetPlayer, updateFlag);
                    }
                }
            }
        }
    }
}
#pragma opt_propagation reset
extern "C" void fn_801C5EBC(u8* this_, s32 targetPlayer, u8 flag) {
    // Steers Shadow Link while he keeps his distance: every 20 to 40 frames he picks a new heading, mostly away from
    // the target player. With flag set he turns at once instead.
    extern u8* GetAreaManager(void);
    extern u8 fn_801CC9F8(void*, s32);
    extern void fn_801D11FC(void*);
    extern s32 RandomInt(s32);
    extern u8 ItemBase_TestRoomSegment(void*, void*, void*, s32);
    extern void ApproachAngleS16(void*, s32, s32);
    extern void* gGameContext;
    extern int __float_epsilon[];
    extern const f32 lbl_8053EE90;
    extern const f32 lbl_8053EE94;
    struct TuGame { u8 pad[GAME_RNG_SEED]; TuRandom rnd; };

    Slk2* self = (Slk2*)this_;
    s32 room = self->mRoom;
    // Byte 0x131df + room: the room is seen from the side.
    u8 isSideView = *(u8*)((u32)GetAreaManager() + 0x10000 + room + 0x31df);
    if (flag != 0) {
        self->mTurnTimer = 0;
        if (isSideView != 0 && fn_801CC9F8(&self->mPosX, self->mRoom) == 0) {
            switch (self->mDirection) {
            case SLK2_DIR_RIGHT:
                self->mMoveAngle = SLK2_ANGLE_LEFT;
                break;
            case SLK2_DIR_LEFT:
                self->mMoveAngle = SLK2_ANGLE_RIGHT;
                break;
            default:
                if (((TuGame*)gGameContext)->rnd.get_ufloat_1() < lbl_8053EE70) {
                    self->mMoveAngle = SLK2_ANGLE_RIGHT;
                } else {
                    self->mMoveAngle = SLK2_ANGLE_LEFT;
                }
                break;
            }
        } else {
            fn_801D11FC(this_);
        }
    } else {
        self->mTurnTimer = self->mTurnTimer + 1;
        if (self->mTurnTimer >= self->mTurnInterval) {
            self->mTurnTimer = 0;
            self->mTurnInterval = RandomInt(21) + 20;
            f32* targetPos = (f32*)(this_ + targetPlayer * 0xc + 0x1ac); // self->mPlayerPos[targetPlayer]
            if (isSideView != 0 && fn_801CC9F8(&self->mPosX, self->mRoom) == 0) {
                // Keep going left or right while something stands between him and the target (ItemBase_TestRoomSegment).
                if (lbl_8053EE78 * JMAAbs((f32)(s16)(self->mMoveAngle - SLK2_ANGLE_LEFT)) < lbl_8053EE80 &&
                    ItemBase_TestRoomSegment(this_, &self->mPosX, targetPos, self->mRoom) == 1) {
                    self->mMoveAngle = SLK2_ANGLE_LEFT;
                } else if (lbl_8053EE78 * JMAAbs((f32)(s16)(self->mMoveAngle - SLK2_ANGLE_RIGHT)) < lbl_8053EE80 &&
                           ItemBase_TestRoomSegment(this_, &self->mPosX, targetPos, self->mRoom) == 1) {
                    self->mMoveAngle = SLK2_ANGLE_RIGHT;
                } else if (((TuGame*)gGameContext)->rnd.get_ufloat_1() < lbl_8053EE7C) {
                    TuGame* game = (TuGame*)gGameContext;
                    if (game->rnd.get_ufloat_1() < lbl_8053EE70) {
                        self->mMoveAngle = SLK2_ANGLE_RIGHT;
                    } else {
                        self->mMoveAngle = SLK2_ANGLE_LEFT;
                    }
                } else {
                    if (self->mPosX < targetPos[0]) {
                        self->mMoveAngle = SLK2_ANGLE_LEFT;
                    } else {
                        self->mMoveAngle = SLK2_ANGLE_RIGHT;
                    }
                }
            } else {
                // Turn gradually away from the target, give or take an eighth of a turn.
                f32 dy = self->mPosY - targetPos[1];
                f32 dx = self->mPosX - targetPos[0];
                s16 awayAngle = self->mMoveAngle;
                if (!(dx * dx + dy * dy <= lbl_8053EE90 * *(f32*)__float_epsilon)) {
                    f32 radians = JMath::atanTable_.atan2_(dx, dy);
                    awayAngle = radians * lbl_8053EE94;
                }
                s32 spread = RandomInt(0x4001) - 0x2000;
                awayAngle += spread;
                ApproachAngleS16(&self->mMoveAngle, awayAngle, 0xaaa);
            }
        }
    }
}

extern "C" f32 Enemy_PlayerDistSqXY(void* p, s32 state, void* pos);
extern "C" u8 fn_801D183C(void* p, f32 f);
extern "C" u8 fn_801CAED4(void* p, s32 state);
extern "C" u8 fn_801CFCF0(void* p, s32 arg);
extern f32 lbl_8053EDF4;
extern f32 lbl_8053EE98;
extern f32 lbl_8053EE9C;
extern const f32 lbl_8053EEA0;
extern const f32 lbl_8053EEA4;
extern const f32 lbl_8053EEA8;
#pragma opt_lifetimes on
// Picks Shadow Link's next move while a target player is near. He closes in on a visible target within 30
// units; within 50 units he may hop away (in side-view rooms only left or right, usually away from the
// player), start a spin attack or close in. Too far away or nothing chosen: the state stays as it is.
extern "C" void fn_801C6260(void* p) {
    u32 hopRoll, spinRoll, movingSpinRoll, hopLeftRoll, hopRightRoll, randomSideRoll, sideRoll;
    Slk2* self = (Slk2*)p;
    f32 distanceSq = Enemy_PlayerDistSqXY(p, self->mTargetPlayer, &self->mPosX);
    u8 canSeeTarget = fn_801D183C(p, 64.0f);
    // False when he has the colour of a player other than the target.
    bool targetCanFightHim = fn_801CAED4(p, self->mTargetPlayer) == 0;
    if (self->mAttackCooldown == 0 && canSeeTarget && (u8)targetCanFightHim && (self->mAbilities & SLK2_CAN_SPIN) &&
        distanceSq <= 30.0f * 30.0f) {
        Slk2_SetState(p, SLK2_STATE_CLOSE_IN);
        return;
    }
    if (!(distanceSq <= 50.0f * 50.0f)) {
        return;
    }
    // fn_801D0DD4: is he standing on the ground?
    if (self->mEvadeCooldown == 0 && fn_801D0DD4(p) && !(self->mAbilities & SLK2_NO_EVADE)) {
        if (!(u8)targetCanFightHim || tuRandStored(hopRoll) < 0.5f) {
            s32 target = self->mTargetPlayer;
            u32 room = self->mRoom;
            u8 (*roomManager)[0x10000] = (u8 (*)[0x10000])GetAreaManager();
            // Byte 0x131df + room: the room is seen from the side.
            if (roomManager[1][room + 0x31df] != 0 && fn_801CC9F8(&self->mPosX, self->mRoom) == 0) {
                f32* targetPos = (f32*)((u8*)self + target * 0xc + 0x1ac);
                f32 angleDiff;
                angleDiff = (f32)(s16)(self->mMoveAngle - SLK2_ANGLE_LEFT);
                // Already moving left and the way is free?
                if (1.0f / 32768.0f * JMAAbs(angleDiff) < 0.05f && !fn_801CFCF0(p, SLK2_DIR_LEFT)) {
                    if (self->mPosX < targetPos[0]) {
                        self->mMoveAngle = SLK2_ANGLE_LEFT;
                    } else {
                        if (tuRandStored(hopLeftRoll) < 0.7f) { self->mMoveAngle = SLK2_ANGLE_LEFT; } else { self->mMoveAngle = SLK2_ANGLE_RIGHT; }
                    }
                } else {
                    angleDiff = (f32)(s16)(self->mMoveAngle - SLK2_ANGLE_RIGHT);
                    // The same for moving right.
                    if (1.0f / 32768.0f * JMAAbs(angleDiff) < 0.05f && !fn_801CFCF0(p, SLK2_DIR_RIGHT)) {
                        if (self->mPosX > targetPos[0]) {
                            self->mMoveAngle = SLK2_ANGLE_RIGHT;
                        } else {
                            if (tuRandStored(hopRightRoll) < 0.7f) { self->mMoveAngle = SLK2_ANGLE_RIGHT; } else { self->mMoveAngle = SLK2_ANGLE_LEFT; }
                        }
                    } else {
                        if (tuRandStored(randomSideRoll) < 0.3f) {
                            if (tuRandStored(sideRoll) < 0.5f) { self->mMoveAngle = SLK2_ANGLE_RIGHT; } else { self->mMoveAngle = SLK2_ANGLE_LEFT; }
                        } else {
                            if (self->mPosX < targetPos[0]) { self->mMoveAngle = SLK2_ANGLE_LEFT; } else { self->mMoveAngle = SLK2_ANGLE_RIGHT; }
                        }
                    }
                }
            } else {
                // Turn around, give or take an eighth of a turn.
                self->mMoveAngle -= SLK2_ANGLE_HALF_TURN;
                s32 spread = RandomInt(0x4001) - 0x2000;
                self->mMoveAngle += spread;
            }
            Slk2_SetState(p, SLK2_STATE_EVADE_HOP);
            return;
        }
    }
    if (self->mAttackCooldown == 0 && (u8)targetCanFightHim) {
        if (self->mAbilities & SLK2_CAN_SPIN) {
            if (tuRandStored(spinRoll) < 0.2f) {
                if (self->mAbilities & SLK2_CAN_MOVING_SPIN) {
                    if (tuRandStored(movingSpinRoll) < 0.67f) {
                        Slk2_SetState(p, SLK2_STATE_MOVING_SPIN);
                    } else {
                        Slk2_SetState(p, SLK2_STATE_SPIN_ATTACK);
                    }
                } else {
                    Slk2_SetState(p, SLK2_STATE_SPIN_ATTACK);
                }
                return;
            }
        }
        if (canSeeTarget && (self->mAbilities & SLK2_CAN_CLOSE_IN)) {
            Slk2_SetState(p, SLK2_STATE_CLOSE_IN);
        }
    }
}
#pragma opt_lifetimes reset
extern "C" void fn_801C6784(void* p) {
    Unk801C5B08* self = (Unk801C5B08*)p;
    s32 off = self->field_04;
    u8* base = GetAreaManager();
    if (base[0x10000 + off + 0x31df] != 0 && fn_801CC9F8(&self->field_0C, self->field_04) == 0) {
        if (self->field_0C < *(f32*)((char*)p + self->field_590 * 12 + 0x1ac)) {
            self->field_33C = 0x4000;
        } else {
            self->field_33C = -0x4000;
        }
    } else {
        self->field_33C = Actor_AngleToPlayerRecord(p, self->field_590);
    }
}
