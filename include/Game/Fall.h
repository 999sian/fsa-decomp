#ifndef GAME_FALL_H
#define GAME_FALL_H

#include "types.h"

// 'FALL': a hand that drops on a player from above, lifts them and puts them down somewhere else.
// The other kind walks a route over the floor and grabs whoever it meets.
enum FallState {
    FALL_WAIT_ABOVE = 0,   // hidden, until a player comes near
    FALL_DROP = 1,         // coming down over its target
    FALL_DROP_LOW = 2,     // last part of the way down
    FALL_GRAB = 3,         // on the floor, closing
    FALL_LIFT = 4,         // rising with the player
    FALL_RETREAT = 5,      // rising without one
    FALL_CARRY = 6,        // flying to the release point in the same room
    FALL_LEAVE_ROOM = 7,   // rising out of the room with the player
    FALL_ENTER_ROOM = 8,   // coming down with the player in the release room
    FALL_WAIT_ROUTE = 9,   // hidden, until it walks its route again
    FALL_WALK_ROUTE = 10
};

enum FallBehaviorFlags {
    FALL_FLAG_HOLDING_PLAYER = 0x2000,
    FALL_FLAG_RELEASE_AT_ENTRY = 0x4000, // the release point is where the player entered the room
    FALL_FLAG_RELEASE_PENDING = 0x8000
};

enum FallSequence {
    FALL_SEQ_OPEN = 0,
    FALL_SEQ_HOLD = 1,
    FALL_SEQ_GRAB = 2,
    FALL_SEQ_WALK = 4
};

enum {
    FALL_COLLISION_NORMAL = 0x41101,
    FALL_COLLISION_HOLDING = 0x40004
};

// The three legs the hand walks, picked by the spawn parameter.
struct FallRoute {
    /* 0x00 */ s32 mKind;
    /* 0x04 */ s32 mLegDirections[3];
    /* 0x10 */ s32 mLegFrames[3];
    /* 0x1C */ s32 mLeg;
    /* 0x20 */ s32 mDirection;
    /* 0x24 */ s32 mFrame;
};

struct Fall {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mRoom;
    /* 0x008 */ s32 mHomeRoom;
    /* 0x00C */ f32 mPosX;
    /* 0x010 */ f32 mPosY;
    /* 0x014 */ f32 mPosZ;
    /* 0x018 */ u8 unk_0x018[0xC];
    /* 0x024 */ f32 mHomeX;
    /* 0x028 */ f32 mHomeY;
    /* 0x02C */ f32 mHomeZ;
    /* 0x030 */ u8 unk_0x030[0x30];
    /* 0x060 */ f32 mBox0[4];            // left, top, right, bottom; 1, 1, -1, -1 touches nothing
    /* 0x070 */ f32 mBox1[4];
    /* 0x080 */ f32 mBox2[4];
    /* 0x090 */ u32 mSpawnParam;         // bits 0-4 kind, 5-7 route, 8-13 and 16-21 release tile, 24-26 release room
    /* 0x094 */ u8 unk_0x094[0x4];
    /* 0x098 */ s32 mFacing;
    /* 0x09C */ u8 unk_0x09C[0x14];
    /* 0x0B0 */ u32 mCollisionFlags;
    /* 0x0B4 */ u8 unk_0x0B4[0x17C];
    /* 0x230 */ u32 mBehaviorFlags;
    /* 0x234 */ u8 unk_0x234[0x14];
    /* 0x248 */ s32 mState;
    /* 0x24C */ s32 mStateTimer;
    /* 0x250 */ s32 mStateDuration;
    /* 0x254 */ f32 mSpeed;
    /* 0x258 */ f32 mTargetSpeed;
    /* 0x25C */ u8 unk_0x25C[0x14];
    /* 0x270 */ u8 mAnimation[0x38];     // AnmSeqCtrl
    /* 0x2A8 */ s32 mWalksRoute;
    /* 0x2AC */ s32 mReleaseRoom;
    /* 0x2B0 */ f32 mReleaseX;
    /* 0x2B4 */ f32 mReleaseY;
    /* 0x2B8 */ s32 mTargetPlayer;
    /* 0x2BC */ s32 mTargetFrames;       // since it last changed its target
    /* 0x2C0 */ s32 mHoldFrames;         // every 120 of these cost the held player something
    /* 0x2C4 */ s32 mReleasedPlayer;
    /* 0x2C8 */ FallRoute mRoute;
};

#endif
