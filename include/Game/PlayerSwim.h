#ifndef GAME_PLAYER_SWIM_H
#define GAME_PLAYER_SWIM_H

// Player fields used while swimming
enum PlayerSwimOffset {
    SWIM_POSITION = 0x8,
    SWIM_X = 0x8,
    SWIM_Y = 0xc,
    SWIM_Z = 0x10,
    SWIM_VELOCITY = 0x344,
    SWIM_VELOCITY_X = 0x344,
    SWIM_VELOCITY_Y = 0x348,
    SWIM_VELOCITY_Z = 0x34c,
    SWIM_FACING = 0x3e8,       // index into the direction tables
    SWIM_STROKE_FRAME = 0x3ff, // 0 when no stroke is being made
    SWIM_SINK_SPEED = 0x410,   // added to Y every frame in the side view
};

enum PlayerSwimTiming {
    SWIM_STROKE_PUSH_FRAME = 10, // the stroke starts to speed the player up
    SWIM_STROKE_GLIDE_FRAME = 16, // from here on the player slows down again
    SWIM_STROKE_LAST_FRAME = 33,
};

enum {
    SWIM_HOLD_STILL_BUTTON = 0x40, // L
    SWIM_STROKE_SOUND = 0x20039,

    // fn_802486A0: the formation in which only one Link of the group is moved at a time
    SWIM_FORMATION_SINGLE = 4,
};

#endif
