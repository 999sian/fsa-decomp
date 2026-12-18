#ifndef GAME_PLAYER_WARP_H
#define GAME_PLAYER_WARP_H

// Player fields used while a player is moved from one room to another.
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
    WARP_ROOM_VIEW = 0xbec,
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
    WARP_STATE_AFTER_DEPARTURE = 0x25,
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

#endif
