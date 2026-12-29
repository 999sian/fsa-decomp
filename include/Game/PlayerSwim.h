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
    SWIM_ROOM = 0x3b4,
    SWIM_SPRITE_FACING = 0x3dc, // PlayerFacing
    SWIM_FACING = 0x3e8,       // index into the direction tables
    SWIM_ANIM_TIMER = 0x3f8,
    SWIM_ANIM_FRAME = 0x3f9,
    SWIM_STROKE_FRAME = 0x3ff, // 0 when no stroke is being made
    SWIM_BUBBLE_METER = 0x402, // fills at random; a bubble comes out when it is full
    SWIM_SINK_SPEED = 0x410,   // added to Y every frame in the side view
    SWIM_NO_CONTROL = 0x454,
    SWIM_TIME_LEFT = 0xbe4,    // frames until a player with limited time is sent out of the water
    SWIM_TIME_LIMITED = 0xbe8,
    SWIM_CARRIED_BY_LINK = 0x1215, // set: the player just takes over the position of its link target
};

enum PlayerSwimTiming {
    SWIM_STROKE_PUSH_FRAME = 10, // the stroke starts to speed the player up
    SWIM_STROKE_GLIDE_FRAME = 16, // from here on the player slows down again
    SWIM_STROKE_LAST_FRAME = 33,
    SWIM_ANIM_CYCLE = 24,         // frames of the paddling animation, 6 for each of its 4 pictures
    SWIM_BUBBLE_METER_FULL = 50,
};

enum {
    SWIM_HOLD_STILL_BUTTON = 0x40, // L
    SWIM_FACE_FRONT_BUTTON = 0x200, // B: in the side view he looks at the camera while it is held
    SWIM_STROKE_SOUND = 0x20039,
    SWIM_BUBBLE_ACTOR = 0x50454646, // 'PEFF'
    PLAYER_STATE_NO_HEALTH = 0x33,

    // Player_GetFormation: the formation in which only one Link of the group is moved at a time
    SWIM_FORMATION_SINGLE = 4,
};

#endif
