#ifndef GAME_PLAYER_GALLOP_H
#define GAME_PLAYER_GALLOP_H

// Player fields used in state 0x0B (PLAYER_STATE_0B): for a limited time the player gallops on by itself,
// can be spurred on with B and jumps with A. Most likely the horse that a carrot calls.
enum PlayerGallopOffset {
    GALLOP_PLAYER_INDEX = 0x4,
    GALLOP_POSITION = 0x8,
    GALLOP_Z = 0x10,
    GALLOP_VELOCITY_Z = 0x34c,
    GALLOP_ANIM_TIMER = 0x3fa,
    GALLOP_ANIM_FRAME = 0x3fb,
    GALLOP_PHASE = 0x3fd,         // PlayerGallopPhase
    GALLOP_TIME_LEFT = 0x48c,
    GALLOP_SHOW_MESSAGE = 0x490,  // set: show GALLOP_MESSAGE once the gallop starts
    GALLOP_SPURRED = 0xbba,       // set: this step is twice as quick and the next one starts faster
    GALLOP_SPEED = 0xbbc,
    GALLOP_AUTO_SPUR_TIME = 0xbc0 // spurred on without B while this is above 0
};

enum PlayerGallopPhase {
    GALLOP_PHASE_START = 0,
    GALLOP_PHASE_RUN = 1,
    GALLOP_PHASE_REBOUND = 2 // thrown back by a wall
};

enum PlayerGallopTiming {
    GALLOP_INTRO_FRAME_LENGTH = 7, // frames for each picture when it starts or rebounds
    GALLOP_STEP_LENGTH = 19        // timer steps of one stride
};

enum {
    GALLOP_SPUR_BUTTON = 0x200, // B
    GALLOP_JUMP_BUTTON = 0x100, // A
    GALLOP_MESSAGE = 400
};

#endif
