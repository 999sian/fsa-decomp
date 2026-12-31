#ifndef GAME_PLAYER_WARP_H
#define GAME_PLAYER_WARP_H

// Player fields used while a player is moved from one room to another.
enum PlayerCarryOffset {
    CARRY_ACTOR_HANDLE = 0xd68,
    CARRY_PLAYER_INDEX = 0xd70,
    CARRY_TV_ORIGIN = 0xcc,
    CARRY_GBA_ORIGIN = 0xdc,
    CARRY_FIRST_GBA_ROOM = 8
};

enum PlayerCannonOffset {
    PLAYER_CANNON_HANDLE = 0xd8c,
    PLAYER_CANNON_FIRE_REQUEST = 0xd90
};

enum PlayerCannonState {
    PLAYER_STATE_IN_CANNON = 0x4c,
    PLAYER_STATE_LAUNCHED = 0x4d
};

enum PlayerWarpOffset {
    WARP_PLAYER_INDEX = 0x4,
    WARP_POSITION = 0x8,
    WARP_POSITION_X = 0x8,
    WARP_POSITION_Y = 0xc,
    WARP_POSITION_Z = 0x10,
    WARP_CARRY_POSITION_X = 0x2f4, // where a carried actor is held
    WARP_CARRY_POSITION_Y = 0x2f8,
    WARP_CARRY_POSITION_Z = 0x2fc,
    WARP_ROOM = 0x3b4,
    WARP_FRAMES = 0x3fc,
    WARP_ANIMATION_PHASE = 0x3fd,
    WARP_TV_FALLBACK_POSITION = 0x2c4, // used when the destination can't be stood on
    WARP_MOVED = 0x3fb,
    WARP_ROOM_VIEW = 0xbec,
    WARP_GBA_FALLBACK_POSITION = 0xcbc,
    WARP_LAST_TV_POSITION = 0xcb0,
    WARP_SOURCE_POSITION = 0xcc8,
    WARP_DESTINATION_POSITION = 0xcd4,
    WARP_SOURCE_ROOM = 0xce0,
    WARP_DESTINATION_ROOM = 0xce4,
    WARP_KIND = 0xcf4,
    WARP_RETURN_ROOM = 0xd28, // the room fn_8028FC2C sends the player back to
    WARP_STATE_LOCKED = 0x124d,
};

enum PlayerWarpConstant {
    WARP_TV_ROOM_COUNT = 8, // rooms 0-7 are on the TV, 8 and up on a GBA
    WARP_KIND_NO_EFFECT_1E = 0x1e,
    WARP_KIND_NO_EFFECT_1F = 0x1f,
    WARP_KIND_SEND_BACK = 0x27,
    WARP_MOVE_FRAME = 0x3a, // the frame the player is put in the destination room
    WARP_STATE_MOVE = 0x1f,
    WARP_STATE_AFTER_DEPARTURE = 0x25,
};

enum PlayerWarpSpinOffset {
    WARP_VELOCITY = 0x344,
    WARP_VELOCITY_Z = 0x34c,
    WARP_FACING = 0x3dc,
    WARP_DIRECTION = 0x3e8,
    WARP_LAND_IN_STATE_3E = 0xcf0,
};

enum PlayerWarpSpinConstant {
    WARP_SPIN_START_FRAME = 60,
    WARP_SPIN_EFFECT = 0x17d,
    WARP_SPIN_EFFECT_SOUND = 0x20020,
    WARP_SPIN_SOUND_A = 0x2002f,
    WARP_SPIN_SOUND_B = 0x20021,
};

enum PlayerWarpArrivalTiming {
    WARP_ARRIVE_EFFECT_FRAME = 60,
    WARP_ARRIVE_RESUME_FRAME = 171,
};

enum PlayerWarpArrivalEffect {
    WARP_EFFECT_ARRIVE_PLAYER2_A = 0x13d,
    WARP_EFFECT_ARRIVE_PLAYER2_B = 0x13e,
    WARP_EFFECT_ARRIVE_PLAYER2_C = 0x13f,
    WARP_EFFECT_ARRIVE_PLAYER0_A = 0x140,
    WARP_EFFECT_ARRIVE_PLAYER0_B = 0x141,
    WARP_EFFECT_ARRIVE_PLAYER0_C = 0x142,
    WARP_EFFECT_ARRIVE_END = 0x143,
    WARP_EFFECT_ARRIVE_PLAYER3_A = 0x144,
    WARP_EFFECT_ARRIVE_PLAYER3_B = 0x145,
    WARP_EFFECT_ARRIVE_PLAYER3_C = 0x146,
    WARP_EFFECT_ARRIVE_PLAYER1_A = 0x147,
    WARP_EFFECT_ARRIVE_PLAYER1_B = 0x148,
    WARP_EFFECT_ARRIVE_PLAYER1_C = 0x149,
    WARP_EFFECT_ARRIVE_START = 0x545,
};

enum PlayerWarpDepartureTiming {
    WARP_DEPART_VANISH_FRAME = 60,
    WARP_DEPART_MOVE_FRAME = 118,
};

// Particles of the departure. Each player has a set of its own; the last one of a set depends on
// the level returned by fn_80241544.
enum PlayerWarpDepartureEffect {
    WARP_EFFECT_PLAYER2_A = 0x14a,
    WARP_EFFECT_PLAYER2_B = 0x14b,
    WARP_EFFECT_PLAYER2_LOW_LEVEL = 0x14c,
    WARP_EFFECT_PLAYER2_HIGH_LEVEL = 0x14d,
    WARP_EFFECT_PLAYER0_A = 0x14e,
    WARP_EFFECT_PLAYER0_B = 0x14f,
    WARP_EFFECT_PLAYER0_LOW_LEVEL = 0x150,
    WARP_EFFECT_PLAYER0_HIGH_LEVEL = 0x151,
    WARP_EFFECT_DEPART_END = 0x152,
    WARP_EFFECT_PLAYER3_A = 0x153,
    WARP_EFFECT_PLAYER3_B = 0x154,
    WARP_EFFECT_PLAYER3_LOW_LEVEL = 0x155,
    WARP_EFFECT_PLAYER3_HIGH_LEVEL = 0x156,
    WARP_EFFECT_PLAYER1_A = 0x157,
    WARP_EFFECT_PLAYER1_B = 0x158,
    WARP_EFFECT_PLAYER1_LOW_LEVEL = 0x159,
    WARP_EFFECT_PLAYER1_HIGH_LEVEL = 0x15a,
    WARP_EFFECT_DEPART_START = 0x546,
};

#include "types.h"

enum PlayerAreaTransitionOffset {
    TRANSITION_PLAYER_INDEX = 0x4,
    TRANSITION_X = 0x8,
    TRANSITION_Y = 0xc,
    TRANSITION_Z = 0x10,
    TRANSITION_PREVIOUS_X = 0x2c,
    TRANSITION_PREVIOUS_Y = 0x30,
    TRANSITION_PREVIOUS_Z = 0x34,
    TRANSITION_START_X = 0x398,
    TRANSITION_START_Y = 0x39c,
    TRANSITION_START_Z = 0x3a0,
    TRANSITION_END_X = 0x3a4,
    TRANSITION_END_Y = 0x3a8,
    TRANSITION_END_Z = 0x3ac,
    TRANSITION_ROOM = 0x3b4,
    TRANSITION_FIELD_454 = 0x454,
    TRANSITION_LINK_TARGET = 0xd60,
    TRANSITION_TRAIL_LOCKED = 0x1216,
};

enum AreaBoundsOffset {
    AREA_BOUNDS_MIN_X = 0xcc,
    AREA_BOUNDS_MIN_Y = 0xd0,
    AREA_BOUNDS_MAX_X = 0xd4,
    AREA_BOUNDS_MAX_Y = 0xd8,
};

enum {
    PLAYER_STATE_AREA_TRANSITION = 0x1b,
    TRANSITION_FORMATION = 5,
};

static const f32 AREA_TRANSITION_INSET = 56.0f;

// The player object, seen through the fields its area transition uses.
struct PlayerAreaTransition {
    /* 0x0000 */ u8 pad_0000[0x4];
    /* 0x0004 */ s32 mPlayerIndex;
    /* 0x0008 */ f32 mPos[3];
    /* 0x0014 */ u8 pad_0014[0x3DC - 0x14];
    /* 0x03DC */ s32 mFacing;         // PlayerFacing
    /* 0x03E0 */ u8 pad_03E0[0x3E8 - 0x3E0];
    /* 0x03E8 */ s32 mDirection;      // PlayerDirection
    /* 0x03EC */ u8 pad_03EC[0x3F8 - 0x3EC];
    /* 0x03F8 */ u8 mAnimTimer;
    /* 0x03F9 */ u8 mAnimFrame;
    /* 0x03FA */ u8 pad_03FA[0x3FD - 0x3FA];
    /* 0x03FD */ u8 mMoveKind;        // PlayerAreaTransitionMove
    /* 0x03FE */ u8 mFrames;          // since the transition started
    /* 0x03FF */ u8 pad_03FF[0x43F - 0x3FF];
    /* 0x043F */ u8 mFalling;         // falling down a side view; goes on in the new area
    /* 0x0440 */ u8 mFallingOffArea;  // no floor was found above the bottom of the area
    /* 0x0441 */ u8 pad_0441[0x124D - 0x441];
    /* 0x124D */ u8 mStateLocked;
};

// Values of the player's facing (0x3dc).
enum PlayerFireOffset {
    FIRE_PLAYER_INDEX = 0x4,
    FIRE_PLAYER_POS = 0x8,
    FIRE_FACING_OFFSET = 0x344,
    FIRE_PLAYER_ROOM = 0x3b4,
    FIRE_PLAYER_FACING = 0x3dc,
    FIRE_ACTOR_INDEX = 0xb28,
    FIRE_EMITTER = 0x132c,
    FIRE_CALLBACK = 0x1330,
    FIRE_SECOND_EMITTER = 0x135c,
};

enum PlayerFacing {
    PLAYER_FACING_RIGHT = 0,
    PLAYER_FACING_LEFT = 1,
    PLAYER_FACING_DOWN = 2,
    PLAYER_FACING_UP = 3,
};

// Values of the player's 8-way direction (0x3e8): the four PlayerFacing values, then the diagonals.
enum PlayerDirection {
    PLAYER_DIR_RIGHT = 0,
    PLAYER_DIR_LEFT = 1,
    PLAYER_DIR_DOWN = 2,
    PLAYER_DIR_UP = 3,
    PLAYER_DIR_DOWN_RIGHT = 4,
    PLAYER_DIR_DOWN_LEFT = 5,
    PLAYER_DIR_UP_RIGHT = 6,
    PLAYER_DIR_UP_LEFT = 7,
};

// States a player can go back to once it has walked into the new area.
enum PlayerAreaTransitionNextState {
    PLAYER_STATE_NORMAL = 0x0,
    PLAYER_STATE_0B = 0xb, // moves fast, for a limited time
    PLAYER_STATE_CARRY = 0x12,
    PLAYER_STATE_SWIM = 0x4a,
    PLAYER_STATE_SWIM_SIDE_VIEW = 0x4b,
};

// PlayerAreaTransition::mMoveKind: how the player was moving when it left the old area.
enum PlayerAreaTransitionMove {
    TRANSITION_MOVE_WALK = 0,
    TRANSITION_MOVE_SWIM = 1,
    TRANSITION_MOVE_SWIM_SIDE_VIEW = 2,
    TRANSITION_MOVE_STATE_0B = 3,
};

enum {
    TRANSITION_MAX_WAIT_FRAMES = 40, // after this the player keeps walking even inside the view
    TRANSITION_WALK_FRAMES = 16,
    TRANSITION_SWIM_FRAMES = 24,
    TRANSITION_STATE_0B_FRAMES = 19,
    TRANSITION_FALL_SOUND_1 = 0x1000d,
    TRANSITION_FALL_SOUND_2 = 0x2003e,
};

#endif
