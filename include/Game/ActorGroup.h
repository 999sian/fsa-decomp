#ifndef GAME_ACTOR_GROUP_H
#define GAME_ACTOR_GROUP_H

#include "types.h"
#include "Game/Actor.h"

enum { ACTOR_GROUP_SIZE = 4 };

/* One member of a group, and the hit it took. The hit is kept here until the group knows
 * whether all its members were hit together. */
struct ActorGroupMember {
    /* 0x00 */ s32 mHandle;       /* actor handle, -1: none */
    /* 0x04 */ u8 mIsHit;
    /* 0x08 */ s32 mHitPlayer;    /* player who hit it, -1: none */
    /* 0x0C */ s32 mHitType;      /* passed on to Actor_ApplyHit, like the next two */
    /* 0x10 */ f32 mHitVector[3];
    /* 0x1C */ s32 mHitParam;
    /* 0x20 */ u8 mIsGone;
};

/* Base of SLMN (four slimes, FOSL) and BRMN (four birds, FOBR): an invisible actor that leads
 * four others, and rewards the players for hitting all of them at about the same time. */
struct ActorGroup : public Actor {
    /* 0x230 */ u8 unk_230[0x2A8 - sizeof(Actor)];
    /* 0x2A8 */ u8 mAllHitTogether;
    /* 0x2A9 */ u8 mRupeeMask;    /* bit n: member n leaves a rupee */
    /* 0x2AA */ u8 mHitWindow;    /* frames left to hit the other members */
    /* 0x2AC */ s32 mAxis;        /* line the members form: 0 horizontal, 1 vertical */
    /* 0x2B0 */ ActorGroupMember mMembers[ACTOR_GROUP_SIZE];
};

#endif
