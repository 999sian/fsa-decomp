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

#endif
