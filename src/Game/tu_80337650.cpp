#define GAME_ACTOR_USE_SDK_VEC
#include "Game/RegionalOffsets.h"
#include "Game/Actor.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JGeometry/Box.h"
#include "JSystem/JMath/JMath.h"
extern "C" u8 IsOutsideAreaBounds(void* pos, u32 room, f32 r);
extern "C" void Players_RegisterArea(f32* box, u32 room, s32 id);
extern "C" u8 fn_8023A30C(void);
extern "C" void Players_OfferInteractionInArea(f32* box, u32 room, s32 id, s32 a, s32 b);
extern "C" s32 Talk_GetRequestingPlayer(s32 id);
extern "C" f32* GetPlayerPosition(s32 i);
extern "C" u8 fn_802300EC(s32 i);
extern "C" u8 Msg_TryShowForPlayer(s32 i, s32 a, s32 id, u32 room, JGeometry::TVec3<f32>* pos, s32 b);
static inline u8 TryLand(s32 i, s32 a, s32 id, u32 room, const JGeometry::TVec3<f32>& pos) {
    return Msg_TryShowForPlayer(i, a, id, room, (JGeometry::TVec3<f32>*)&pos, 0);
}
static inline u8 TryLandAt(s32 i, s32 a, s32 id, u32 room, JGeometry::TVec3<f32> pos) {
    return Msg_TryShowForPlayer(i, a, id, room, &pos, 0);
}
// Per-kind animation table at lbl_80471BB8 (0x10 bytes per kind).
struct AnimKindTbl {
    s32* idle;
    s32* move;
    s32* a08;
    s32* a0c;
};

enum AnimKindState {
    ANIM_KIND_STATE_IDLE_HOME = 0,
    ANIM_KIND_STATE_IDLE_TARGET = 1,
    ANIM_KIND_STATE_HIDDEN = 2,
    ANIM_KIND_STATE_JUMP_TO_TARGET = 3,
    ANIM_KIND_STATE_TALKING = 4,
    ANIM_KIND_STATE_RETURN_HOME = 5
};

enum AnimKindFacing {
    ANIM_KIND_FACING_RIGHT = 0,
    ANIM_KIND_FACING_LEFT = 1,
    ANIM_KIND_FACING_DOWN = 2,
    ANIM_KIND_FACING_UP = 3
};

struct AnimKindActor {
    /* 0x000 */ u8 actorBase[0x230];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 mAnimTimer;
    /* 0x238 */ s32 mAnimFrame;
    /* 0x23C */ s32 mReturnDuration;
    /* 0x240 */ s32 mReturnTimer;
    /* 0x244 */ s32 mFacingTimer;
    /* 0x248 */ s32 mFacing;
    /* 0x24C */ s32 mTalkPlayer;
    /* 0x250 */ s32 mKind;
    /* 0x254 */ s32 mAtHome;
    /* 0x258 */ s32 mTargetTileX;
    /* 0x25C */ s32 mTargetTileY;
};
extern char lbl_80471BB8[];
static inline AnimKindTbl* GetAnimKind(s32 kind) { return (AnimKindTbl*)(lbl_80471BB8 + (kind << 4)); }
static inline JGeometry::TVec3<f32> JumpVel(const f32* target, const f32* pos, f32 time, f32 vz) {
    return JGeometry::TVec3<f32>((target[0] - pos[0]) / time, (target[1] - pos[1]) / time, vz);
}
static inline s32 AnimMoveFirst(s32 kind) {
    const AnimKindTbl* __restrict base = (const AnimKindTbl*)lbl_80471BB8;
    return *base[kind].move;
}
static inline s32 AnimIdleFirst(s32 kind) {
    const AnimKindTbl* __restrict base = (const AnimKindTbl*)lbl_80471BB8;
    return *base[kind].idle;
}
extern "C" void* GetAreaManager(void);
extern "C" u8 fn_802DCD0C(void* mgr);
extern "C" void AreaManager_ShakeRoom(void* mgr, u32 room, s32 a, f32 x, f32 y);
extern "C" u8 Talk_IsFinished(s32 i, s32 id);
extern "C" void AnimKind_UpdateFacing(u8* this_);
extern "C" void AnimKind_AdvanceFrame(u8* this_);
extern const f32 lbl_80542068;
extern const f32 lbl_8054206C;
extern const f32 lbl_80542070;
extern const f32 lbl_80542074;
extern const f32 lbl_80542078;

extern char lbl_80471BB8[];
extern u8* gGameContext;
extern f32 lbl_80542058;
extern f32 lbl_8054205C;


extern "C" char lbl_804AC010[];
extern "C" void __dt__5ActorFv(Actor*, s32);
extern "C" void Actor_GetNearestPlayerDir(void* this_, void* p, f32* len, s32 p4);
extern f32 lbl_80542060;
extern f32 lbl_80542064;
extern "C" Actor* fn_80337650(Actor* p, s16 n) {
    if (p) {
        *(void**)p = lbl_804AC010;
        __dt__5ActorFv(p, 0);
        if (n > 0) {
            operator delete(p);
        }
    }
    return p;
}

#pragma opt_propagation off
// Counts down the current animation frame (0x234); when it runs out, steps to the next frame
// (0x238) of the kind's (0x250) idle or move cycle, depending on the state (0x230), and takes that
// frame's length from the table. The first frame of a cycle gets a random extra length.
extern "C" void AnimKind_AdvanceFrame(u8* this_) {
    *(s32*)(this_ + 0x234) = *(s32*)(this_ + 0x234) - 1;
    if (*(s32*)(this_ + 0x234) > 0) {
        return;
    }
    *(s32*)(this_ + 0x238) = *(s32*)(this_ + 0x238) + 1;
    switch (*(s32*)(this_ + 0x250)) {
    case 0:
    case 1:
    case 5:
    case 6:
    case 7:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14: {
        s32 state = *(s32*)(this_ + 0x230);
        if (state == 0) goto idle1;
        if (state == 1) goto idle1;
        if (state == 3) goto idle1;
        if (state != 4) goto moving1;
        idle1: {
            *(s32*)(this_ + 0x238) = *(s32*)(this_ + 0x238) & 1;
            *(s32*)(this_ + 0x234) = ((s32*)*(char**)(lbl_80471BB8 + *(s32*)(this_ + 0x250) * 16))[*(s32*)(this_ + 0x238)];
            break;
        }
        moving1:
        if (state == 5) {
            s32 kind;
            const AnimKindTbl* __restrict table;
            *(s32*)(this_ + 0x238) = *(s32*)(this_ + 0x238) & 3;
            kind = *(s32*)(this_ + 0x250);
            table = (const AnimKindTbl*)lbl_80471BB8;
            *(s32*)(this_ + 0x234) = table[kind].move[*(s32*)(this_ + 0x238)];
        }
        break;
    }
    case 2:
    case 3: {
        s32 state = *(s32*)(this_ + 0x230);
        if (state == 0) goto idle2;
        if (state == 1) goto idle2;
        if (state == 3) goto idle2;
        if (state != 4) goto moving2;
        idle2: {
            *(s32*)(this_ + 0x238) = *(s32*)(this_ + 0x238) & 3;
            *(s32*)(this_ + 0x234) = ((s32*)*(char**)(lbl_80471BB8 + *(s32*)(this_ + 0x250) * 16))[*(s32*)(this_ + 0x238)];
            break;
        }
        moving2:
        if (state == 5) {
            s32 kind;
            const AnimKindTbl* __restrict table;
            *(s32*)(this_ + 0x238) = *(s32*)(this_ + 0x238) & 3;
            kind = *(s32*)(this_ + 0x250);
            table = (const AnimKindTbl*)lbl_80471BB8;
            *(s32*)(this_ + 0x234) = table[kind].move[*(s32*)(this_ + 0x238)];
        }
        break;
    }
    case 4: {
        s32 state = *(s32*)(this_ + 0x230);
        if (state == 0) goto idle3;
        if (state == 1) goto idle3;
        if (state == 3) goto idle3;
        if (state != 4) goto moving3;
        idle3: {
            *(s32*)(this_ + 0x238) = *(s32*)(this_ + 0x238) & 1;
            *(s32*)(this_ + 0x234) = ((s32*)*(char**)(lbl_80471BB8 + *(s32*)(this_ + 0x250) * 16))[*(s32*)(this_ + 0x238)];
            break;
        }
        moving3:
        if (state == 5) {
            if (*(s32*)(this_ + 0x248) < 2) {
                *(s32*)(this_ + 0x238) = *(s32*)(this_ + 0x238) & 1;
                *(s32*)(this_ + 0x234) = ((s32*)*(char**)(lbl_80471BB8 + *(s32*)(this_ + 0x250) * 16))[*(s32*)(this_ + 0x238)];
            } else {
                s32 kind;
                const AnimKindTbl* __restrict table;
                *(s32*)(this_ + 0x238) = *(s32*)(this_ + 0x238) & 3;
                kind = *(s32*)(this_ + 0x250);
                table = (const AnimKindTbl*)lbl_80471BB8;
                *(s32*)(this_ + 0x234) = table[kind].move[*(s32*)(this_ + 0x238)];
            }
        }
        break;
    }
    case 8:
    case 9:
    case 15: {
        s32 state = *(s32*)(this_ + 0x230);
        if (state == 0) goto idle4;
        if (state == 1) goto idle4;
        if (state == 3) goto idle4;
        if (state != 4) goto moving4;
        idle4: {
            *(s32*)(this_ + 0x238) = *(s32*)(this_ + 0x238) & 1;
            *(s32*)(this_ + 0x234) = ((s32*)*(char**)(lbl_80471BB8 + *(s32*)(this_ + 0x250) * 16))[*(s32*)(this_ + 0x238)];
            break;
        }
        moving4:
        if (state == 5) {
            s32 kind;
            const AnimKindTbl* __restrict table;
            *(s32*)(this_ + 0x238) = *(s32*)(this_ + 0x238) & 1;
            kind = *(s32*)(this_ + 0x250);
            table = (const AnimKindTbl*)lbl_80471BB8;
            *(s32*)(this_ + 0x234) = table[kind].move[*(s32*)(this_ + 0x238)];
        }
        break;
    }
    }

    if (*(s32*)(this_ + 0x238) == 0) {
        f32 one;
        f32 random;
        f32 range;
        one = lbl_8054205C;
        range = lbl_80542058;
        // linear congruential step; the top 23 bits become a float in [1, 2)
        u32* seed = (u32*)(gGameContext + GAME_RNG_SEED);
        *seed = *seed * 0x19660du + 0x3c6ef35fu;
        u32 bits = (*seed >> 9) | 0x3f800000u;
        random = *(f32*)&bits;
        *(s32*)(this_ + 0x234) += (s32)(range * (random - one));
    }
}
#pragma opt_propagation reset
// Picks the way the actor faces. Standing or talking, it turns to the nearest player every 20 frames
// (up when nobody is near); jumping to its target it faces the target, returning home the opposite way.
// Kinds 5, 6 and 14 always face right; kinds 7-13 and 15 only face left or right.
extern "C" void AnimKind_UpdateFacing(u8* this_) {
    s32 prevFacing = ((AnimKindActor*)this_)->mFacing;
    s32 tileX;
    s32 tileY;
    s32 kind = ((AnimKindActor*)this_)->mKind;
    AnimKindActor* actor = (AnimKindActor*)this_;

    switch (kind) {
    case 5:
    case 6:
    case 14:
        actor->mFacing = ANIM_KIND_FACING_RIGHT;
        return;
    }

    switch (actor->mState) {
    case ANIM_KIND_STATE_IDLE_HOME:
    case ANIM_KIND_STATE_IDLE_TARGET:
    case ANIM_KIND_STATE_TALKING: {
        s32 timer = actor->mFacingTimer;
        f32 playerDir[3];
        f32 playerDist;

        if (timer != 0) {
            actor->mFacingTimer = timer - 1;
            return;
        }
        actor->mFacingTimer = 20;
        Actor_GetNearestPlayerDir(actor, playerDir, &playerDist, 0);
        if (playerDist < lbl_80542060) {
            // 0 is up, 0x4000 is left
            f32 radians = JMath::atanTable_.atan2_(-playerDir[0], -playerDir[1]);
            u16 angle = (s32)(radians * lbl_80542064);
            if (angle < 0x2000 || angle >= 0xe000) {
                actor->mFacing = ANIM_KIND_FACING_UP;
            } else if (angle >= 0x2000 && angle < 0x6000) {
                actor->mFacing = ANIM_KIND_FACING_LEFT;
            } else if (angle >= 0x6000 && angle <= 0xa000) {
                actor->mFacing = ANIM_KIND_FACING_DOWN;
            } else {
                actor->mFacing = ANIM_KIND_FACING_RIGHT;
            }
        } else {
            actor->mFacing = ANIM_KIND_FACING_UP;
        }
        break;
    }
    case ANIM_KIND_STATE_JUMP_TO_TARGET:
    case ANIM_KIND_STATE_RETURN_HOME: {
        tileX = actor->mTargetTileX;
        tileY = actor->mTargetTileY;
        s32 tileXSq = tileX * tileX;
        s32 tileYSq = tileY * tileY;

        switch (kind) {
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 15:
            if (tileX > 0) {
                actor->mFacing = ANIM_KIND_FACING_RIGHT;
            } else {
                actor->mFacing = ANIM_KIND_FACING_LEFT;
            }
            break;
        case 14:
        default:
            if (tileXSq == 0 && tileYSq == 0) {
                actor->mFacing = ANIM_KIND_FACING_DOWN;
            } else if (tileXSq > tileYSq) {
                if (tileX > 0) {
                    actor->mFacing = ANIM_KIND_FACING_RIGHT;
                } else {
                    actor->mFacing = ANIM_KIND_FACING_LEFT;
                }
            } else {
                if (tileY > 0) {
                    actor->mFacing = ANIM_KIND_FACING_DOWN;
                } else {
                    actor->mFacing = ANIM_KIND_FACING_UP;
                }
            }
            break;
        }
        if (actor->mState == ANIM_KIND_STATE_RETURN_HOME) {
            actor->mFacing ^= 1; // right <-> left, down <-> up
        }
        break;
    }
    }

    // Kind 4 has separate sideways and vertical walk cycles: restart when switching between them.
    if (actor->mKind == 4) {
        s32 facing = actor->mFacing;
        if ((facing >= ANIM_KIND_FACING_DOWN && prevFacing < ANIM_KIND_FACING_DOWN) ||
            (facing < ANIM_KIND_FACING_DOWN && prevFacing >= ANIM_KIND_FACING_DOWN)) {
            actor->mAnimFrame = 0;
            actor->mAnimTimer = 20;
        }
    }
}

extern char lbl_80471BB8[];
extern f32 lbl_8054205C;
struct AnimSub {
    s32 kind;
    s32 ofs;
};
struct AnimData {
    AnimKindTbl kinds[16];
    AnimSub subs[16];
    char name180[0x14];
    char name194[0x14];
};
extern s32 lbl_804ABB40[], lbl_804ABB50[], lbl_804ABB60[], lbl_804ABBA0[];
extern s32 lbl_804ABBE0[], lbl_804ABBF0[], lbl_804ABC00[], lbl_804ABC40[];
extern s32 sHeavyBlockFrameDurations[], lbl_804ABC90[], lbl_804ABCA0[], lbl_804ABCE0[];
extern s32 lbl_804ABD20[], lbl_804ABD30[], lbl_804ABD40[], lbl_804ABD80[];
extern s32 lbl_804ABDC0[], lbl_804ABDD0[];
extern s32 lbl_804ABE10[], lbl_804ABE20[], lbl_804ABE30[], lbl_804ABE70[];
extern s32 lbl_804ABEB0[], lbl_804ABEC0[], lbl_804ABED0[], lbl_804ABF10[];
extern s32 lbl_804ABF50[], lbl_804ABF60[];
extern s32 lbl_804ABF70[], lbl_804ABF80[], lbl_804ABF90[], lbl_804ABFD0[];
static const AnimKindTbl sAnimKinds[16] = {
    {lbl_804ABB40, lbl_804ABB50, lbl_804ABB60, lbl_804ABBA0},
    {lbl_804ABBE0, lbl_804ABBF0, lbl_804ABC00, lbl_804ABC40},
    {sHeavyBlockFrameDurations, lbl_804ABC90, lbl_804ABCA0, lbl_804ABCE0},
    {lbl_804ABDC0, lbl_804ABDC0, lbl_804ABDD0, lbl_804ABDD0},
    {lbl_804ABD20, lbl_804ABD30, lbl_804ABD40, lbl_804ABD80},
    {lbl_804ABF70, lbl_804ABF80, lbl_804ABF90, lbl_804ABFD0},
    {lbl_804ABF70, lbl_804ABF80, lbl_804ABF90, lbl_804ABFD0},
    {lbl_804ABE10, lbl_804ABE20, lbl_804ABE30, lbl_804ABE70},
    {lbl_804ABEB0, lbl_804ABEC0, lbl_804ABED0, lbl_804ABF10},
    {lbl_804ABEB0, lbl_804ABEC0, lbl_804ABED0, lbl_804ABF10},
    {lbl_804ABEB0, lbl_804ABEC0, lbl_804ABED0, lbl_804ABE70},
    {lbl_804ABEB0, lbl_804ABEC0, lbl_804ABED0, lbl_804ABE70},
    {lbl_804ABEB0, lbl_804ABEC0, lbl_804ABED0, lbl_804ABE70},
    {lbl_804ABEB0, lbl_804ABE20, lbl_804ABED0, lbl_804ABE70},
    {lbl_804ABF70, lbl_804ABF80, lbl_804ABF90, lbl_804ABFD0},
    {lbl_804ABF50, lbl_804ABF60, lbl_804ABED0, lbl_804ABF10},
};
static const AnimSub sAnimSubs[16] = {
    {2, 0x3a4}, {2, 0x394}, {2, 0x3b4}, {2, 0x388}, {0, 0x432}, {0, 0x478}, {0, 0x47c}, {0, 0x4a6},
    {0, 0x480}, {0, 0x48c}, {0, 0x498}, {0, 0x4b8}, {0, 0x4c6}, {0, 0x4d4}, {0, 0x4b4}, {0, 0x524},
};
extern "C" void Actor_DrawSprite(void* this_, void* p, s32 id, u32 p4, s32 p5, f32 a, f32 b);
extern "C" void Actor_SyncSpriteToGba(void*, s32, void*, s32, s32, s32, s32, s32, s32, s32);
extern "C" void fn_80337C88(char* this_) {
    s32 val;
    s32 state = *(s32*)(this_ + 0x230);
    if (state != 2) {
        s32 idx = *(s32*)(this_ + 0x250);
        s32 mode = 0;
        const char* name = sAnimSubs[idx].kind == 2 ? "enemy_both2_sob.bin" : "enemy_gc_sob.bin";
        if (state == 0 || state == 3 || state == 4 || state == 1) {
            val = sAnimSubs[idx].ofs +
                  ((s32(*)[4])sAnimKinds[idx].a08)[*(s32*)(this_ + 0x248)][*(s32*)(this_ + 0x238)];
        } else {
            val = sAnimSubs[idx].ofs +
                  ((s32(*)[4])sAnimKinds[idx].a0c)[*(s32*)(this_ + 0x248)][*(s32*)(this_ + 0x238)];
        }
        if (idx == 2) {
            mode = 3;
        }
        Actor_DrawSprite(this_, (void*)name, val, 0, mode, lbl_8054205C, lbl_8054205C);
        switch (*(s32*)(this_ + 0x250)) {
        case 0:
        case 1:
        case 2:
        case 3:
            Actor_SyncSpriteToGba(*(void**)(this_ + 0x198), *(s32*)(this_ + 4), this_ + 0xc, val, 0, 2, -1, 0, 0, 0);
            break;
        }
    }
}

extern "C" void fn_80337DEC(u8* this_) {
    typedef JGeometry::TVec3<f32> V3;
    JGeometry::TBox2<f32> box = *(JGeometry::TBox2<f32>*)(this_ + 0x60);
    box.i.x -= 2.0f;
    box.f.x += 2.0f;
    if (*(s32*)(this_ + 0x254) == 1 &&
        (*(s32*)(this_ + 0x230) == 0 || *(s32*)(this_ + 0x230) == 4 || *(s32*)(this_ + 0x230) == 1)) {
        box.addPos(*(JGeometry::TVec2<f32>*)(this_ + 0x26c));
    } else {
        box.addPos(*(JGeometry::TVec2<f32>*)(this_ + 0xc));
    }
    if (*(s32*)(this_ + 0x230) != 2) {
        Players_RegisterArea((f32*)&box, *(u32*)(this_ + 4), *(s32*)(this_ + 0x198));
    }
    ((V3*)(this_ + 0xc))->add(*(V3*)(this_ + 0x3c));

    switch (*(s32*)(this_ + 0x230)) {
    case 0:
        if (*(u8*)(this_ + 0x268) == 0 && fn_8023A30C()) {
            *(V3*)(this_ + 0x3c) = JumpVel((f32*)(this_ + 0x278), (f32*)(this_ + 0xc), 40.0f, 4.0f);
            *(f32*)(this_ + 0x260) = 0.2f;
            *(s32*)(this_ + 0x230) = 3;
        } else {
            Players_OfferInteractionInArea((f32*)&box, *(u32*)(this_ + 4), *(s32*)(this_ + 0x198), 1, 0);
            *(s32*)(this_ + 0x24c) = Talk_GetRequestingPlayer(*(s32*)(this_ + 0x198));
            if (*(s32*)(this_ + 0x24c) >= 0 && 0.0f == GetPlayerPosition(*(s32*)(this_ + 0x24c))[2] &&
                fn_802300EC(*(s32*)(this_ + 0x24c))) {
                s32 id = *(s32*)(this_ + 0x198);
                u32 room = *(u32*)(this_ + 4);
                V3 pos = *(V3*)(this_ + 0xc);
                if (Msg_TryShowForPlayer(*(s32*)(this_ + 0x24c), *(s32*)(this_ + 0x264), id, room, &pos, 0)) {
                    *(s32*)(this_ + 0x230) = 4;
                }
            }
        }
        break;
    case 1:
        Players_OfferInteractionInArea((f32*)&box, *(u32*)(this_ + 4), *(s32*)(this_ + 0x198), 1, 0);
        *(s32*)(this_ + 0x24c) = Talk_GetRequestingPlayer(*(s32*)(this_ + 0x198));
        if (*(s32*)(this_ + 0x24c) >= 0) {
            if (0.0f != GetPlayerPosition(*(s32*)(this_ + 0x24c))[2]) {
                break;
            }
            if (!fn_802300EC(*(s32*)(this_ + 0x24c))) {
                break;
            }
            s32 id = *(s32*)(this_ + 0x198);
            u32 room = *(u32*)(this_ + 4);
            V3 pos = *(V3*)(this_ + 0xc);
            if (Msg_TryShowForPlayer(*(s32*)(this_ + 0x24c), *(s32*)(this_ + 0x264), id, room, &pos, 0)) {
                *(s32*)(this_ + 0x230) = 4;
                break;
            }
        }
    case 2:
        if ((u8)((Actor*)this_)->v11() == 1 && !fn_802DCD0C(GetAreaManager())) {
            *(s32*)(this_ + 0x254) = 1;
            *(s32*)(this_ + 0x23c) = ((*(u32*)(this_ + 0x90) >> 16) & 3) * 0x46 + 0x1e;
            *(V3*)(this_ + 0xc) = *(V3*)(this_ + 0x278);
            V3 v((*(f32*)(this_ + 0x24) - *(f32*)(this_ + 0xc)) / (f32)*(s32*)(this_ + 0x23c),
                 (*(f32*)(this_ + 0x28) - *(f32*)(this_ + 0x10)) / (f32)*(s32*)(this_ + 0x23c), 0.0f);
            *(V3*)(this_ + 0x3c) = v;
            *(s32*)(this_ + 0x240) = *(s32*)(this_ + 0x23c);
            *(s32*)(this_ + 0x230) = 5;
            *(s32*)(this_ + 0x238) = 0;
            switch (*(s32*)(this_ + 0x250)) {
            case 4:
                if (*(s32*)(this_ + 0x248) >= 2) {
                    *(s32*)(this_ + 0x234) = AnimMoveFirst(*(s32*)(this_ + 0x250));
                } else {
                    *(s32*)(this_ + 0x234) = AnimIdleFirst(*(s32*)(this_ + 0x250));
                }
                break;
            default:
                *(s32*)(this_ + 0x234) = AnimMoveFirst(*(s32*)(this_ + 0x250));
                break;
            }
        }
        break;
    case 3:
        if (*(f32*)(this_ + 0x14) > 0.0f) {
            *(f32*)(this_ + 0x44) = *(f32*)(this_ + 0x44) - *(f32*)(this_ + 0x260);
        } else if (*(f32*)(this_ + 0x14) <= 0.0f && *(f32*)(this_ + 0x44) < 0.0f) {
            *(f32*)(this_ + 0x14) = 0.0f;
            *(s32*)(this_ + 0x23c) = ((*(u32*)(this_ + 0x90) >> 16) & 3) * 0x46 + 0x1e;
            *(V3*)(this_ + 0xc) = *(V3*)(this_ + 0x278);
            V3 v((*(f32*)(this_ + 0x24) - *(f32*)(this_ + 0xc)) / (f32)*(s32*)(this_ + 0x23c),
                 (*(f32*)(this_ + 0x28) - *(f32*)(this_ + 0x10)) / (f32)*(s32*)(this_ + 0x23c), 0.0f);
            *(V3*)(this_ + 0x3c) = v;
            *(s32*)(this_ + 0x240) = *(s32*)(this_ + 0x23c);
            *(s32*)(this_ + 0x230) = 5;
            *(s32*)(this_ + 0x238) = 0;
            switch (*(s32*)(this_ + 0x250)) {
            case 2:
                AreaManager_ShakeRoom(GetAreaManager(), *(u32*)(this_ + 4), 0, 4.0f, 0.0f);
                *(s32*)(this_ + 0x234) = AnimMoveFirst(*(s32*)(this_ + 0x250));
                break;
            case 4:
                if (*(s32*)(this_ + 0x248) >= 2) {
                    *(s32*)(this_ + 0x234) = AnimMoveFirst(*(s32*)(this_ + 0x250));
                } else {
                    *(s32*)(this_ + 0x234) = AnimIdleFirst(*(s32*)(this_ + 0x250));
                }
                break;
            case 3:
            default:
                *(s32*)(this_ + 0x234) = AnimMoveFirst(*(s32*)(this_ + 0x250));
                break;
            }
        }
        break;
    case 5:
        if (*(u8*)(this_ + 0x268) == 0 && fn_8023A30C()) {
            *(V3*)(this_ + 0x3c) = JumpVel((f32*)(this_ + 0x278), (f32*)(this_ + 0xc), 40.0f, 4.0f);
            *(f32*)(this_ + 0x260) = 0.2f;
            *(s32*)(this_ + 0x240) = 0;
            *(s32*)(this_ + 0x230) = 3;
            *(s32*)(this_ + 0x238) = 0;
            *(s32*)(this_ + 0x234) = AnimMoveFirst(*(s32*)(this_ + 0x250));
        } else if (*(s32*)(this_ + 0x240) <= 0 ||
                   (*(f32*)(this_ + 0xc) == *(f32*)(this_ + 0x24) && *(f32*)(this_ + 0x10) == *(f32*)(this_ + 0x28))) {
            *(V3*)(this_ + 0xc) = *(V3*)(this_ + 0x24);
            *(f32*)(this_ + 0x44) = 0.0f;
            *(f32*)(this_ + 0x40) = 0.0f;
            *(f32*)(this_ + 0x3c) = 0.0f;
            *(s32*)(this_ + 0x230) = 0;
            *(s32*)(this_ + 0x238) = 0;
            *(s32*)(this_ + 0x234) = AnimIdleFirst(*(s32*)(this_ + 0x250));
        }
        break;
    case 4:
        Players_OfferInteractionInArea((f32*)&box, *(u32*)(this_ + 4), *(s32*)(this_ + 0x198), 1, 0);
        if (Talk_IsFinished(*(s32*)(this_ + 0x24c), *(s32*)(this_ + 0x198))) {
            if (*(s32*)(this_ + 0x254) == 1) {
                *(s32*)(this_ + 0x230) = 0;
            } else {
                *(s32*)(this_ + 0x230) = 1;
            }
        }
        break;
    }
    AnimKind_UpdateFacing(this_);
    AnimKind_AdvanceFrame(this_);
    if (*(s32*)(this_ + 0x240) > 0) {
        *(s32*)(this_ + 0x240) = *(s32*)(this_ + 0x240) - 1;
    }
}

/* Init: resets motion and timers, jitters the spawn position by -3..+3 px on x and y with the
 * game's LCG, decodes the spawn parameter (target offset in 16 px tiles at +0x278, kind at
 * +0x250, message id at +0x264, start-at-target flag at +0x268) and sets the hit boxes by kind. */
extern "C" void fn_80338570(u8* self) {
    union {
        f32 f;
        u32 bits;
    } rnd;
    u8* globals;
    *(s32*)(self + 0x230) = 0;
    *(s32*)(self + 0xb0) = 0;
    *(f32*)(self + 0x3c) = 0.0f;
    *(f32*)(self + 0x40) = 0.0f;
    *(f32*)(self + 0x44) = 0.0f;
    *(s32*)(self + 0x108) = 10000;
    *(s32*)(self + 0x23c) = 0;
    *(JGeometry::TVec3f*)(self + 0x26c) = *(JGeometry::TVec3f*)(self + 0x24);
    globals = gGameContext;
    *(u32*)(globals + GAME_RNG_SEED) = *(u32*)(globals + GAME_RNG_SEED) * 0x19660d + 0x3c6ef35f;
    rnd.bits = (*(u32*)(globals + GAME_RNG_SEED) >> 9) | 0x3f800000;
    *(f32*)(self + 0xc) = *(f32*)(self + 0xc) + (f32)((s32)(7.0f * (rnd.f - 1.0f)) - 3);
    globals = gGameContext;
    *(u32*)(globals + GAME_RNG_SEED) = *(u32*)(globals + GAME_RNG_SEED) * 0x19660d + 0x3c6ef35f;
    rnd.bits = (*(u32*)(globals + GAME_RNG_SEED) >> 9) | 0x3f800000;
    *(f32*)(self + 0x10) = *(f32*)(self + 0x10) + (f32)((s32)(7.0f * (rnd.f - 1.0f)) - 3);
    *(JGeometry::TVec3f*)(self + 0x24) = *(JGeometry::TVec3f*)(self + 0xc);
    *(s32*)(self + 0x238) = 0;
    *(s32*)(self + 0x234) = 0;
    *(s32*)(self + 0x244) = 0;
    *(s32*)(self + 0x248) = 3;
    /* x tile offset: 3 bits of magnitude plus a sign bit */
    *(s32*)(self + 0x258) = (*(u32*)(self + 0x90) >> 22) & 7;
    if ((*(u32*)(self + 0x90) >> 25) & 1) {
        *(s32*)(self + 0x258) = -*(s32*)(self + 0x258);
    }
    *(f32*)(self + 0x278) = *(f32*)(self + 0x24) + 16.0f * (f32)*(s32*)(self + 0x258);
    /* y tile offset, same encoding */
    *(s32*)(self + 0x25c) = (*(u32*)(self + 0x90) >> 18) & 7;
    if ((*(u32*)(self + 0x90) >> 21) & 1) {
        *(s32*)(self + 0x25c) = -*(s32*)(self + 0x25c);
    }
    *(f32*)(self + 0x27c) = *(f32*)(self + 0x28) + 16.0f * (f32)*(s32*)(self + 0x25c);
    *(f32*)(self + 0x280) = 0.0f;
    *(s32*)(self + 0x24c) = -1;
    *(s32*)(self + 0x264) = (*(u32*)(self + 0x90) & 0xfff) + 0x12b;
    *(s32*)(self + 0x250) = (*(u32*)(self + 0x90) >> 12) & 0xf;
    *(s32*)(self + 0x240) = 0;
    *(f32*)(self + 0x260) = 0.0f;
    *(s32*)(self + 0x254) = 1;
    *(u8*)(self + 0x268) = (*(u32*)(self + 0x90) >> 26) & 1;
    if (*(u8*)(self + 0x268) == 1) {
        *(s32*)(self + 0x230) = 2;
        *(s32*)(self + 0x254) = 0;
        if (IsOutsideAreaBounds(self + 0x278, *(u32*)(self + 4), 0.0f) == 0) {
            *(s32*)(self + 0x230) = 1;
            *(JGeometry::TVec3f*)(self + 0xc) = *(JGeometry::TVec3f*)(self + 0x278);
        }
    }
    AnimKind_UpdateFacing(self);
    switch (*(s32*)(self + 0x250)) {
    case 2:
        *(f32*)(self + 0x80) = -16.0f;
        *(f32*)(self + 0x84) = -16.0f;
        *(f32*)(self + 0x88) = 16.0f;
        *(f32*)(self + 0x8c) = 8.0f;
        *(f32*)(self + 0x60) = -16.0f;
        *(f32*)(self + 0x64) = -16.0f;
        *(f32*)(self + 0x68) = 16.0f;
        *(f32*)(self + 0x6c) = 8.0f;
        *(s32*)(self + 0x234) = ((s32*)*(char**)(lbl_80471BB8 + *(s32*)(self + 0x250) * 16))[0];
        break;
    default:
        *(f32*)(self + 0x80) = -8.0f;
        *(f32*)(self + 0x84) = -8.0f;
        *(f32*)(self + 0x88) = 8.0f;
        *(f32*)(self + 0x8c) = 8.0f;
        *(f32*)(self + 0x60) = -8.0f;
        *(f32*)(self + 0x64) = -8.0f;
        *(f32*)(self + 0x68) = 8.0f;
        *(f32*)(self + 0x6c) = 8.0f;
        *(s32*)(self + 0x234) = ((s32*)*(char**)(lbl_80471BB8 + *(s32*)(self + 0x250) * 16))[0];
    }

    *(u8*)(self + 0x194) = 1;
}

#include "Game/SinitPoolChain.h"

