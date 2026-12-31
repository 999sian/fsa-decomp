#ifndef GAME_TZOK_H
#define GAME_TZOK_H

#include "types.h"

struct TzokArea {
    u8 pad00[4];
    s32 room;
    u8 pad08[0x234 - 8];
    s32 requiredCount;
    s32 thiefCount;
    s32 switchId;
    f32 bounds[4];
};

struct TzokThief {
    u8 pad00[4];
    s32 room;
    u8 pad08[4];
    f32 position[3];
    u8 pad18[0x3c - 0x18];
    f32 velocity[3];
    u8 pad48[0x60 - 0x48];
    f32 hitBoxMinX;
    f32 hitBoxMinY;
    f32 hitBoxMaxX;
    f32 hitBoxMaxY;
    f32 damageBoxMinX;
    f32 damageBoxMinY;
    f32 damageBoxMaxX;
    f32 damageBoxMaxY;
    u8 pad80[0x94 - 0x80];
    s16 inCountingArea;
    u8 pad96[0xc4 - 0x96];
    u8 isHeld;
    u8 padc5[0xd8 - 0xc5];
    s32 hitTimer;
    u8 paddc[0x110 - 0xdc];
    s32 unk110;
    u8 pad114[0x198 - 0x114];
    s32 handle;
    u8 pad19c[0x230 - 0x19c];
    u32 flags;
    u8 pad234[0x248 - 0x234];
    s32 state;
    s32 stateFrames;
    u8 pad250[4];
    f32 speed;
    f32 targetSpeed;
    u8 pad25c[0x2a8 - 0x25c];
    s32 unk2a8;
    u8 pad2ac[0x338 - 0x2ac];
    s32 targetPlayer;
    s16 heading;
    u8 pad33e[2];
    s32 targetItem;
    u32 stolenRupees;
    u8 itemCooldown;
    u8 playerCooldown;
    u8 pad34a[6];
    s32 variant;
    s32 switchId;
    void* emitter;
    u8 knockback[0xc];
};

enum TzokState {
    TZOK_IDLE,
    TZOK_CHASE_ITEM,
    TZOK_CHASE_PLAYER,
    TZOK_HIT,
    TZOK_FALL,
    TZOK_WAIT,
    TZOK_FLEE,
    TZOK_RECOVER,
    TZOK_START_WANDER,
    TZOK_WANDER
};

enum {
    TZOK_CHASE_FLAG = 0x1000,
    TZOK_TARGET_COOLDOWN = 30,
    TZOK_KNOCKBACK_FRAMES = 24,
    TZOK_TURN_TIMER_OFFSET = 0x368,
    TZOK_WANDER_OFFSET = 0x374
};

struct TzokVariantParams {
    f32 moveSpeed;
    f32 chaseSpeed;
    s32 hitAction;
    s32 unk0c;
    f32 unk10;
};

enum {
    TZOK_RUPEE_1 = 0,
    TZOK_RUPEE_5,
    TZOK_RUPEE_20,
    TZOK_RUPEE_50
};

#endif
