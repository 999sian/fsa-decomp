#ifndef GAME_PLAYER_FEET_EFFECTS_H
#define GAME_PLAYER_FEET_EFFECTS_H

/* The sprites drawn over a player's feet by the ground they stand in, and the splash of wading. */

/* Player fields */
enum PlayerFeetOffset {
    FEET_POSITION = 0x8,
    FEET_HEIGHT = 0x10,            /* Z: above 0 the player is off the ground */
    FEET_PREV_POSITION = 0x14,
    FEET_ROOM = 0x3b4,
    FEET_PLAYER_SPRITE = 0x3c4,
    FEET_PLAYER_PREV_SPRITE = 0x3c6,
    FEET_COVER_SPRITE = 0x3c8,     /* on the tiles fn_8022517C looks for; only animated while moving */
    FEET_RIPPLE_SPRITE = 0x3ca,    /* in water; always animated */
    FEET_COVER_HOLD_TIMER = 0x3cc, /* frames the cover keeps its picture after the player stops */
    FEET_COVER_FRAME = 0x3d0,
    FEET_RIPPLE_FRAME = 0x3d4,
    FEET_SPLASH_EMITTER = 0x1384
};

/* Pictures in enemy_both2_sob.bin. Both animations play 0, 1, 2, 1. */
enum {
    FEET_RIPPLE_PICTURE_0 = 0x18f,
    FEET_RIPPLE_PICTURE_1 = 0x190,
    FEET_RIPPLE_PICTURE_2 = 0x191,
    FEET_COVER_PICTURE_0 = 0x195,
    FEET_COVER_PICTURE_1 = 0x196,
    FEET_COVER_PICTURE_2 = 0x197
};

enum {
    FEET_COVER_PICTURE_FRAMES = 4,
    FEET_COVER_CYCLE = 16,
    FEET_COVER_HOLD_FRAMES = 8,
    FEET_RIPPLE_PICTURE_FRAMES = 3,
    FEET_RIPPLE_CYCLE = 12,
    FEET_SPLASH_TILE = 0x39,
    FEET_SPLASH_PARTICLE = 0x4d2
};

/* JPABaseEmitter fields set to let an emitter die out (becomeInvalidEmitter) */
enum {
    FEET_EMITTER_MAX_FRAME = 0x24,
    FEET_EMITTER_FLAGS = 0xf4,
    FEET_EMITTER_STOP_EMITTING = 1
};

#endif
