#ifndef GAME_PLAYER_PUSH_H
#define GAME_PLAYER_PUSH_H

// Player fields used while it pushes a wall, a block or another player.
enum PlayerPushOffset {
    PUSH_PLAYER_MAP_COLLISION = 0xbf0, // its map collision, which counts the frames
    PUSH_PLAYER_LINK_TARGET = 0xd60,   // the player it's linked to, or -1
};

// Fields of the player's map collision (see PlayerMapCollision_UpdateWallPush).
enum PlayerMapCollisionPushOffset {
    PUSH_COLLISION_WALL_TIMER = 0xa0,
    PUSH_COLLISION_RELEASE_TIMER = 0xa4,
};

// Frames against a wall before the player counts as pushing it.
enum PlayerPushTiming {
    PUSH_FRAMES_LINKED = 18,
    PUSH_FRAMES_UNLINKED = 20,
};

enum PlayerPushMoveOffset {
    PUSH_PLAYER_POSITION = 0x8,
    PUSH_PLAYER_ROOM = 0x3b4,
    PUSH_PLAYER_FACING = 0x3dc,
    PUSH_PLAYER_ANIMATION_TIMER = 0x3f8,
    PUSH_PLAYER_ANIMATION_FRAME = 0x3f9,
};

// Fields of the actor being pushed.
enum PushedActorOffset {
    PUSHED_ACTOR_POSITION = 0xc,
    PUSHED_ACTOR_PREVIOUS_POSITION = 0x18,
    PUSHED_ACTOR_VELOCITY = 0x3c,
};

enum PlayerPushState {
    PUSH_STATE_NONE = 0x0,
    PUSH_STATE_PUSH = 0xd,       // against something that isn't moving
    PUSH_STATE_PUSH_MOVE = 0xe,  // moving along with what is pushed
    PUSH_STATE_GRAB = 0x1a,      // holding on to it with R
};

// The animation has two halves of eight frames, each shown for eight ticks.
enum PlayerPushAnimation {
    PUSH_ANIMATION_LENGTH = 0x80,
    PUSH_ANIMATION_HALF = 0x40,
    PUSH_ANIMATION_SOUND_TICK = 0x10,
    PUSH_ANIMATION_FRAMES = 8,
    PUSH_ANIMATION_FRAME_TICKS = 8,
    PUSH_SOUND = 0x10012,
};


#endif
