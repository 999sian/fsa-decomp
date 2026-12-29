#ifndef GAME_OIWA_H
#define GAME_OIWA_H

#include "Game/Actor.h"

enum OiwaKind {
    OIWA_BOUNCING = 0,
    OIWA_FALLING = 1,
    OIWA_FRAGMENT = 2,
    OIWA_KIND_3 = 3,
    OIWA_BOUNCING_ALT = 4,
    OIWA_SPINNING = 5
};

struct Oiwa {
    Actor actor;
    u8 kind;
    u8 frameTimer;
    s8 unk_232;
    u8 unk_233[5];
    s32 unk_238;
    s32 frame;
    union { s32 state; s32 textureIndex; };
    union { s32 timer; s32 spinAngle; };
    union { s32 fadeTimer; s32 spinSpeed; };
    s32 unk_24C;
    s32 unk_250;
    Vec drawOffset;
};

#endif
#ifndef GAME_OIWA_H
#define GAME_OIWA_H

#include "Game/Actor.h"

enum OiwaKind {
    OIWA_BOUNCING = 0,
    OIWA_FALLING = 1,
    OIWA_FRAGMENT = 2,
    OIWA_KIND_3 = 3,
    OIWA_BOUNCING_ALT = 4,
    OIWA_SPINNING = 5
};

struct Oiwa {
    Actor actor;
    u8 kind;
    u8 frameTimer;
    s8 unk_232;
    u8 unk_233[5];
    s32 unk_238;
    s32 frame;
    union { s32 state; s32 textureIndex; };
    union { s32 timer; s32 spinAngle; };
    union { s32 fadeTimer; s32 spinSpeed; };
    s32 unk_24C;
    s32 unk_250;
    Vec drawOffset;
};

#endif
