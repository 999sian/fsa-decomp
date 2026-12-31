// Game TU 801BB618-801BD108 (FALL). Function bodies adapted from EverydaySimpleDev/FSA-Decomp (CC0).
// Only functions that re-verify byte-exact are included; the rest remain asm.
#include "types.h"
#include "JSystem/JGeometry/Vec.h"
#include "Game/Fall.h"

extern "C" void __dt__5ActorFv(void* this_, int flag);
extern "C" void __dl__FPv(void* this_);
extern "C" u8 Player_ReleaseGrab(s32 id);
extern void* lbl_804A3E44[];
extern void* lbl_804A4808[];
extern void* lbl_8049CC34[];

extern "C" void* fn_801BCC40(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        char* p = (char*)this_;
        *(void**)p = lbl_804A3E44;
        if (*(u32*)(p + 0x230) & 0x8000) {
            s32 id = *(s32*)(p + 0x2c4);
            if (id >= 0) {
                Player_ReleaseGrab(id);
            }
        }
        if (this_ != 0) {
            *(void**)p = lbl_804A4808;
            if (p + 0x270 != 0) {
                if (p + 0x294 != 0) {
                    *(void**)(p + 0x294) = lbl_8049CC34;
                }
            }
            __dt__5ActorFv(this_, 0);
        }
        if (freeFlag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

extern "C" void Camera_AddFocusPoint(void* obj, void* pos);
extern "C" char* GetAreaManager(void);
extern "C" void fn_801CEA60(void* this_);
extern "C" void fn_801CE9F8(void* this_);
extern "C" u8 Player_IsGrabbed(s32 id);
extern "C" void Actor_CalcStepToTarget(void* this_, s32 id, f32* out, f32 speed);
extern "C" void Actor_CalcStepToPos(void* this_, f32* target, f32* out, f32 speed);
extern "C" void ItemBase_SetVelocityFromDirection(void* this_);
extern "C" void* fn_801D0F40(void* this_);
extern void* gGraphicsMgr;
extern const f32 lbl_8053EC08;
extern const f32 lbl_8053EC0C;
extern const f32 lbl_8053EC14;
extern const f32 lbl_8053EC18;
extern const f32 lbl_8053EC1C;
extern const f32 lbl_8053EC20;
extern const f32 lbl_8053EC24;

extern "C" void fn_801BB7F4(char* this_) {
    switch (*(s32*)(this_ + 0x248)) {
    case 2:
    case 3:
    case 4:
    case 6:
    case 7:
    case 8:
        Camera_AddFocusPoint(*(void**)((char*)gGraphicsMgr + 0x24), this_ + 0xc);
        break;
    }
}

extern "C" void fn_801BB844(char* this_) {
    struct TndrG { u8 pad[0x131df]; u8 arr[4]; };
    s32 room = *(s32*)(this_ + 0x4);
    TndrG* g = (TndrG*)GetAreaManager();
    if (g->arr[room] == 0 && *(f32*)(this_ + 0x14) > lbl_8053EC14) {
        fn_801CEA60(this_);
    } else {
        fn_801CE9F8(this_);
    }
}

extern "C" void fn_801BB8B4(char* this_) {
    if (*(s32*)(this_ + 0x2b8) >= 0 && Player_IsGrabbed(*(s32*)(this_ + 0x2b8))) {
        if (!Player_ReleaseGrab(*(s32*)(this_ + 0x2b8))) {
            *(u32*)(this_ + 0x230) |= 0x8000;
            *(s32*)(this_ + 0x2c4) = *(s32*)(this_ + 0x2b8);
        }
        *(s32*)(this_ + 0x2b8) = -1;
    }
}

extern "C" void fn_801BB920(char* this_) {
    f32 z = lbl_8053EC0C;
    *(f32*)(this_ + 0x3c) = z;
    *(f32*)(this_ + 0x40) = z;
    *(f32*)(this_ + 0x44) = z;
    switch (*(s32*)(this_ + 0x248)) {
    case 1:
    case 2: {
        *(f32*)(this_ + 0x44) = lbl_8053EC18;
        s32 id = *(s32*)(this_ + 0x2b8);
        if (id >= 0) {
            f32 v[2];
            Actor_CalcStepToTarget(this_, id, v, lbl_8053EC08);
            *(f32*)(this_ + 0x3c) = v[0];
            *(f32*)(this_ + 0x40) = v[1];
        }
        break;
    }
    case 4:
        *(f32*)(this_ + 0x44) = lbl_8053EC1C;
        break;
    case 5:
        *(f32*)(this_ + 0x44) = lbl_8053EC20;
        break;
    case 6: {
        f32 v[2];
        Actor_CalcStepToPos(this_, (f32*)(this_ + 0x2b0), v, lbl_8053EC20);
        *(f32*)(this_ + 0x3c) = v[0];
        *(f32*)(this_ + 0x40) = v[1];
        break;
    }
    case 7:
        *(f32*)(this_ + 0x44) = lbl_8053EC1C;
        break;
    case 8:
        *(f32*)(this_ + 0x44) = lbl_8053EC24;
        break;
    case 10:
        ItemBase_SetVelocityFromDirection(this_);
        break;
    }
}

extern "C" void* fn_801BCCF0(char* this_) {
    fn_801D0F40(this_);
    *(void**)this_ = lbl_804A3E44;
    *(s32*)(this_ + 0x2a8) = 0;
    *(s32*)(this_ + 0x2ac) = 0;
    *(f32*)(this_ + 0x2b0) = lbl_8053EC0C;
    *(f32*)(this_ + 0x2b4) = lbl_8053EC0C;
    *(s32*)(this_ + 0x2b8) = -1;
    *(s32*)(this_ + 0x2bc) = 0;
    *(s32*)(this_ + 0x2c0) = 0;
    *(s32*)(this_ + 0x2c4) = -1;
    *(s32*)(this_ + 0x2c8) = 8;
    *(s32*)(this_ + 0x2e4) = 0;
    *(s32*)(this_ + 0x2e8) = 2;
    *(s32*)(this_ + 0x2ec) = 0;
    return this_;
}

struct FallDrawKey {
    s32 a, b;
    FallDrawKey() { a = -1; b = -1; }
};

struct FallDrawParam {
    u8 map[16];      // 0x00
    FallDrawKey key; // 0x10
    s32 c;           // 0x18
    u8 palette;      // 0x1c
    u8 color;        // 0x1d
    u8 f1e, f1f, f20, f21, f22, f23, f24, f25, f26;
    s32 blend;       // 0x28
    u8 f2c, f2d, f2e;
    s32 g;           // 0x30
    s32 h;           // 0x34
    s32 i;           // 0x38

    FallDrawParam() {
        for (u8 n = 0; n < 16; n++) {
            map[n] = n;
        }
        key.a = -1;
        key.b = 0;
        c = 0;
        palette = 0;
        color = 0;
        f1e = 0;
        f1f = 1;
        f20 = 1;
        f21 = 0;
        f22 = 0;
        f23 = 0;
        f24 = 0;
        f25 = 0;
        f26 = 1;
        blend = 3;
        f2c = 1;
        f2d = 0;
        f2e = 0;
        g = -1;
        h = 0;
        i = 2;
    }
};

extern "C" void Actor_DrawSobSprite(void* this_, const char* name, s32 id, FallDrawParam* param, s32 a, s32 b, s32 c, f32 s0, f32 s1);
extern const char lbl_804693C4[];
extern const f32 lbl_8053EC00;
extern const f32 lbl_8053EC04;
extern const f32 lbl_8053EC10;

static inline f32 fallClamp(f32 v, f32 lo, f32 hi) {
    if (v > hi) {
        return hi;
    }
    if (v < lo) {
        return lo;
    }
    return v;
}

static inline u8 fallAlpha(char* this_) {
    u8 alpha;
    switch (*(s32*)(this_ + 0x248)) {
    case 0:
    case 9:
        alpha = 0;
        break;
    case 7:
    case 8:
        alpha = 0xff;
        break;
    default: {
                    f32 delta;
            f32 t;
            f32 limit;
            delta = *(f32*)(this_ + 0x14);
            limit = lbl_8053EC00;
            t = lbl_8053EC04;
            delta -= limit;
            limit = lbl_8053EC08;
            t = delta * t;
            if (t > limit) {
                t = limit;
            } else if (t < lbl_8053EC0C) {
                t = lbl_8053EC0C;
            }
            alpha = lbl_8053EC10 * t;
        break;
    }
    }
    return alpha;
}

extern "C" void fn_801BB618(char* this_) {
    switch (*(s32*)(this_ + 0x248)) {
    case 0:
    case 9:
        return;
    }
    FallDrawParam param;
    u8 alpha;
    switch (*(s32*)(this_ + 0x248)) {
    case 0:
    case 9:
        alpha = 0;
        break;
    case 7:
    case 8:
        alpha = 0xff;
        break;
    default: {
        f32 d = *(f32*)(this_ + 0x14) - lbl_8053EC00;
        f32 t = d * lbl_8053EC04;
        if (t > lbl_8053EC08) {
            t = *(f32*)&lbl_8053EC08;
        } else if (t < lbl_8053EC0C) {
            t = lbl_8053EC0C;
        }
        alpha = (u8)(lbl_8053EC10 * t);
        break;
    }
    }
    ((u8*)&param.key.a)[3] = alpha;
    f32 s = *(f32*)&lbl_8053EC08;
    Actor_DrawSobSprite(this_, lbl_804693C4, *(s32*)(this_ + 0x280) + 0x8a, &param, 0x407, 0, 0, s, lbl_8053EC08);
}

// Picks the route from the spawn parameter: a short leg, a long one, and a short one back.
extern "C" void FallRoute_Init(FallRoute* route, u32 spawnParam) {
    route->mKind = (spawnParam >> 5) & 7;
    switch (route->mKind) {
    case 0:
        route->mLegDirections[0] = 3;
        route->mLegDirections[1] = 0;
        route->mLegDirections[2] = 2;
        break;
    case 1:
        route->mLegDirections[0] = 3;
        route->mLegDirections[1] = 1;
        route->mLegDirections[2] = 2;
        break;
    case 2:
        route->mLegDirections[0] = 1;
        route->mLegDirections[1] = 3;
        route->mLegDirections[2] = 0;
        break;
    case 3:
        route->mLegDirections[0] = 1;
        route->mLegDirections[1] = 2;
        route->mLegDirections[2] = 0;
        break;
    case 4:
        route->mLegDirections[0] = 2;
        route->mLegDirections[1] = 0;
        route->mLegDirections[2] = 3;
        break;
    case 5:
        route->mLegDirections[0] = 2;
        route->mLegDirections[1] = 1;
        route->mLegDirections[2] = 3;
        break;
    case 6:
        route->mLegDirections[0] = 0;
        route->mLegDirections[1] = 3;
        route->mLegDirections[2] = 1;
        break;
    case 7:
        route->mLegDirections[0] = 0;
        route->mLegDirections[1] = 2;
        route->mLegDirections[2] = 1;
        break;
    }
    switch (route->mKind) {
    case 0:
    case 1:
    case 4:
    case 5:
        route->mLegFrames[1] = 480;
        break;
    default:
        route->mLegFrames[1] = 240;
        break;
    }
    route->mLegFrames[2] = 40;
    route->mLegFrames[0] = 40;
    route->mLeg = 0;
    route->mDirection = route->mLegDirections[route->mLeg];
    route->mFrame = 0;
}

extern "C" void ItemBase_Init(void* this_);
extern "C" s32 RandomInt(s32 range);
extern "C" void AnmSeqCtrl_SetSequenceTable(void* p, void* tbl, s32 n);
extern "C" void AnmSeqCtrl_SetSeq(void* p, s32 a, s32 b, s32 c);
extern u8 sFallSequences[];
extern const f32 lbl_8053EC3C;
extern const f32 lbl_8053EC68;

static inline u8 fallIsMoving(char* this_) {
    u8 r = FALSE;
    switch (*(s32*)(this_ + 0x248)) {
    case 4:
    case 6:
    case 7:
    case 8:
        r = TRUE;
        break;
    }
    return r;
}

// Sets up the hand from its spawn parameter: whether it waits above or walks a route, and the room and spot
// where it puts players down. It starts hidden, for a random time, with hit boxes that touch nothing.
extern "C" void Fall_Init(Fall* fall) {
    ItemBase_Init(fall);
    u32 kind = fall->mSpawnParam & 0x1f;
    if (kind >= 2) {
        fall->mBehaviorFlags |= FALL_FLAG_RELEASE_AT_ENTRY;
    }
    fall->mWalksRoute = kind & 1;
    FallRoute_Init(&fall->mRoute, fall->mSpawnParam);
    if (fall->mBehaviorFlags & FALL_FLAG_RELEASE_AT_ENTRY) {
        fall->mReleaseRoom = fall->mRoom;
    } else {
        // 0: the main room; 1 to 7: rooms 8 to 14
        fall->mReleaseRoom = (fall->mSpawnParam >> 24) & 7;
        if (fall->mReleaseRoom != 0) {
            fall->mReleaseRoom += 7;
        }
    }
    if (!(fall->mBehaviorFlags & FALL_FLAG_RELEASE_AT_ENTRY)) {
        f32 halfTile, originX, originY;
        originY = originX = lbl_8053EC0C;
        s32 room = fall->mReleaseRoom;
        if (room == 0) {
            char* areaManager = GetAreaManager();
            f32* bounds;
            if (room < 8) {
                bounds = (f32*)(areaManager + 0xcc);
            } else {
                bounds = (f32*)(areaManager + 0xdc);
            }
            originX = bounds[0];
            originY = bounds[1];
        }
        halfTile = lbl_8053EC3C;
        // Tiles are 16 units wide, but the parameter counts in steps of 8.
        u32 offsetX = (fall->mSpawnParam >> 13) & 0x1f8;
        u32 offsetY = (fall->mSpawnParam >> 5) & 0x1f8;
        f32 x = (f32)offsetX + originX;
        f32 y = (f32)offsetY + originY;
        fall->mReleaseX = halfTile + x;
        fall->mReleaseY = halfTile + y;
    }
    f32 farEdge = lbl_8053EC68;
    f32 nearEdge = lbl_8053EC08;
    fall->mBox0[0] = nearEdge;
    fall->mBox0[1] = nearEdge;
    fall->mBox0[2] = farEdge;
    fall->mBox0[3] = farEdge;
    fall->mBox1[0] = fall->mBox0[0];
    fall->mBox1[1] = fall->mBox0[1];
    fall->mBox1[2] = fall->mBox0[2];
    fall->mBox1[3] = fall->mBox0[3];
    fall->mBox2[0] = nearEdge;
    fall->mBox2[1] = nearEdge;
    fall->mBox2[2] = farEdge;
    fall->mBox2[3] = farEdge;
    fall->mFacing = 2;
    fall->mBehaviorFlags |= 0x100;
    *((u8*)fall + 0x194) = 1;
    if (fall->mWalksRoute == 0) {
        fall->mState = FALL_WAIT_ABOVE;
        fall->mStateDuration = RandomInt(121) + 60;
        fall->mPosZ = lbl_8053EC00;
    } else {
        fall->mState = FALL_WAIT_ROUTE;
        fall->mStateDuration = RandomInt(181) + 180;
    }
    fall->mStateTimer = 0;
    fall->mSpeed = lbl_8053EC0C;
    fall->mTargetSpeed = lbl_8053EC0C;
    AnmSeqCtrl_SetSequenceTable(fall->mAnimation, sFallSequences, 5);
    AnmSeqCtrl_SetSeq(fall->mAnimation, FALL_SEQ_OPEN, 0, 0);
    if (fallIsMoving((char*)fall)) {
        fall->mCollisionFlags = FALL_COLLISION_HOLDING;
    } else {
        fall->mCollisionFlags = FALL_COLLISION_NORMAL;
    }
}

struct FallSound {
    u8 pad[0x4c];
    f32 volume;
};
extern "C" FallSound* fn_801F1184(void* this_);
extern "C" void Actor_PlaySound(void* this_, s32 p1, s32 p2);
extern "C" s32 Actor_FindPlayerInRange(void* this_, void* pos, f32 r);

extern "C" f32* GetPlayerPosition(s32 id);
extern "C" void Player_AddDisplacement(s32 id, void* v);
extern "C" s32 Players_GetForceGems(s32 id);
extern "C" void fn_80236074(s32 id, s32 n, s32 f);
extern const f32 lbl_8053EC30;
extern const f32 lbl_8053EC58;

static inline u8 fallIsFalling(char* this_) {
    u8 r = FALSE;
    switch (*(s32*)(this_ + 0x248)) {
    case 6:
    case 7:
    case 8:
        r = TRUE;
        break;
    }
    return r;
}

struct FallVec {
    f32 x, y, z;
    FallVec(f32 x_, f32 y_, f32 z_) { x = x_; y = y_; z = z_; }
};

extern "C" void Fall_SetState(char* this_, s32 state);

// Per-frame work before the state handler: the drop sound, following the nearest player while
// dropping (retreating when none is left), keeping the held player under the hand, taking 20 of
// the held player's count every 120 frames, and clearing a pending release once it went through.
extern "C" void Fall_UpdateTarget(char* this_) {
    Fall* fall = (Fall*)this_;
    switch (fall->mState) {
    case FALL_DROP:
    case FALL_DROP_LOW: {
        u8 alpha = fallAlpha(this_);
        FallSound* sound = fn_801F1184(this_);
        sound->volume = alpha / lbl_8053EC10;
        Actor_PlaySound(this_, 0x400a3, 0);
        break;
    }
    }
    switch (fall->mState) {
    case FALL_DROP:
    case FALL_DROP_LOW: {
        fall->mTargetFrames++;
        s32 nearest = Actor_FindPlayerInRange(this_, &fall->mPosX, lbl_8053EC0C);
        if (nearest != fall->mTargetPlayer) {
            if (nearest < 0) {
                if (fall->mState != FALL_DROP || fall->mStateTimer >= 60) {
                    Fall_SetState(this_, FALL_RETREAT);
                }
            } else if (fall->mTargetFrames >= 45) {
                fall->mTargetPlayer = nearest;
                fall->mTargetFrames = 0;
            }
        }
        break;
    }
    }
    if (fallIsMoving(this_)) {
        if (!Player_IsGrabbed(fall->mTargetPlayer)) {
            Fall_SetState(this_, FALL_RETREAT);
        } else {
            f32 y;
            f32 z;
            f32 scale;
            f32 playerX;
            z = fall->mPosZ - GetPlayerPosition(fall->mTargetPlayer)[2] - lbl_8053EC30;
            y = fall->mPosY - GetPlayerPosition(fall->mTargetPlayer)[1];
            playerX = GetPlayerPosition(fall->mTargetPlayer)[0];
            scale = lbl_8053EC58;
            FallVec offset(fall->mPosX - playerX, y, z);
            offset.x *= scale;
            offset.y *= scale;
            Player_AddDisplacement(fall->mTargetPlayer, &offset);
        }
    }
    if (fallIsFalling(this_)) {
        fall->mHoldFrames++;
        if (fall->mHoldFrames >= 120) {
            if (Players_GetForceGems(fall->mTargetPlayer) >= 20) {
                fn_80236074(fall->mTargetPlayer, 20, 1);
            }
            fall->mHoldFrames = 0;
        }
    }
    if ((fall->mBehaviorFlags & FALL_FLAG_RELEASE_PENDING) && Player_ReleaseGrab(fall->mReleasedPlayer)) {
        fall->mBehaviorFlags &= ~FALL_FLAG_RELEASE_PENDING;
        fall->mReleasedPlayer = -1;
    }
}

extern "C" f32* fn_8023E604(s32 id);
extern "C" void fn_801D22A0(void* p, s32 a, s32 b);
extern const f32 lbl_8053EC44;
extern const f32 lbl_8053EC48;
extern const f32 lbl_8053EC4C;
extern const f32 lbl_8053EC6C;

static inline void fallSetBoxIdle(char* this_) {
    f32 lo = lbl_8053EC08;
    f32 hi = lbl_8053EC68;
    *(f32*)(this_ + 0x60) = lo;
    *(f32*)(this_ + 0x64) = lo;
    *(f32*)(this_ + 0x68) = hi;
    *(f32*)(this_ + 0x6c) = hi;
    *(f32*)(this_ + 0x70) = *(f32*)(this_ + 0x60);
    *(f32*)(this_ + 0x74) = *(f32*)(this_ + 0x64);
    *(f32*)(this_ + 0x78) = *(f32*)(this_ + 0x68);
    *(f32*)(this_ + 0x7c) = *(f32*)(this_ + 0x6c);
}

static inline void fallSetPos(char* this_, f32 x, f32 y, f32 z) {
    *(f32*)(this_ + 0xc) = x;
    *(f32*)(this_ + 0x10) = y;
    *(f32*)(this_ + 0x14) = z;
}

static inline void fallSetBoxHold(char* this_) {
    *(f32*)(this_ + 0x60) = lbl_8053EC44;
    *(f32*)(this_ + 0x64) = lbl_8053EC48;
    *(f32*)(this_ + 0x68) = lbl_8053EC4C;
    *(f32*)(this_ + 0x6c) = lbl_8053EC3C;
    *(f32*)(this_ + 0x70) = *(f32*)(this_ + 0x60);
    *(f32*)(this_ + 0x74) = *(f32*)(this_ + 0x64);
    *(f32*)(this_ + 0x78) = *(f32*)(this_ + 0x68);
    *(f32*)(this_ + 0x7c) = *(f32*)(this_ + 0x6c);
}

// Enters a state: sets the hit boxes, animation and timers it needs, and how the hand collides.
extern "C" void Fall_SetState(char* this_, s32 state) {
    Fall* fall = (Fall*)this_;
    switch (state) {
    case FALL_WAIT_ABOVE:
        fall->mBehaviorFlags &= ~FALL_FLAG_HOLDING_PLAYER;
        fall->mTargetPlayer = -1;
        fall->mTargetFrames = 0;
        fallSetBoxIdle(this_);
        fall->mFacing = 2;
        fall->mStateDuration = RandomInt(121) + 60;
        fallSetPos(this_, fall->mHomeX, fall->mHomeY, lbl_8053EC00);
        fall->mRoom = fall->mHomeRoom;
        break;
    case FALL_DROP:
        fall->mTargetFrames = 0;
        fallSetBoxHold(this_);
        AnmSeqCtrl_SetSeq(fall->mAnimation, FALL_SEQ_OPEN, 0, 0);
        if (fall->mState != FALL_RETREAT) {
            fallSetPos(this_, fall->mHomeX, fall->mHomeY, lbl_8053EC00);
            fall->mRoom = fall->mHomeRoom;
        }
        break;
    case FALL_GRAB:
        fall->mTargetFrames = 0;
        fallSetBoxHold(this_);
        AnmSeqCtrl_SetSeq(fall->mAnimation, FALL_SEQ_GRAB, 0, 0);
        break;
    case FALL_LIFT:
    case FALL_CARRY:
    case FALL_LEAVE_ROOM:
    case FALL_ENTER_ROOM:
        fall->mBehaviorFlags |= FALL_FLAG_HOLDING_PLAYER;
        fall->mTargetFrames = 0;
        fallSetBoxHold(this_);
        AnmSeqCtrl_SetSeq(fall->mAnimation, FALL_SEQ_HOLD, 0, 0);
        if (state == FALL_LIFT && (fall->mBehaviorFlags & FALL_FLAG_RELEASE_AT_ENTRY)) {
            f32* entryPosition = fn_8023E604(fall->mTargetPlayer);
            fall->mReleaseX = entryPosition[0];
            fall->mReleaseY = entryPosition[1];
        }
        break;
    case FALL_RETREAT:
        fall->mTargetPlayer = -1;
        fall->mTargetFrames = 0;
        fallSetBoxHold(this_);
        AnmSeqCtrl_SetSeq(fall->mAnimation, FALL_SEQ_OPEN, 0, 0);
        break;
    case FALL_WAIT_ROUTE:
        fall->mBehaviorFlags &= ~FALL_FLAG_HOLDING_PLAYER;
        fall->mTargetPlayer = -1;
        fall->mTargetFrames = 0;
        fallSetBoxIdle(this_);
        fall->mFacing = 2;
        fall->mStateDuration = RandomInt(181) + 180;
        fall->mSpeed = lbl_8053EC0C;
        fall->mTargetSpeed = lbl_8053EC0C;
        fall->mPosX = fall->mHomeX;
        fall->mPosY = fall->mHomeY;
        fall->mPosZ = fall->mHomeZ;
        fall->mRoom = fall->mHomeRoom;
        break;
    case FALL_WALK_ROUTE:
        fall->mBehaviorFlags &= ~FALL_FLAG_HOLDING_PLAYER;
        fall->mTargetPlayer = -1;
        fall->mTargetFrames = 0;
        fallSetBoxHold(this_);
        fall->mSpeed = lbl_8053EC6C;
        fall->mTargetSpeed = lbl_8053EC6C;
        fall->mRoute.mLeg = 0;
        fall->mRoute.mDirection = fall->mRoute.mLegDirections[fall->mRoute.mLeg];
        fall->mRoute.mFrame = 0;
        fn_801D22A0(fall->mAnimation, FALL_SEQ_WALK, 2);
        break;
    }
    fall->mStateTimer = 0;
    fall->mState = state;
    if (!fallIsFalling(this_)) {
        fall->mHoldFrames = 0;
    }
    if (fallIsMoving(this_)) {
        fall->mCollisionFlags = FALL_COLLISION_HOLDING;
    } else {
        fall->mCollisionFlags = FALL_COLLISION_NORMAL;
    }
}

extern "C" u8 Actor_IsPlayerInRange(void* this_, s32 player, void* pos, f32 r);
extern "C" void* GetActorPool(void);
extern "C" s32 Actor_CreateByID(void* mgr, u32 id, s32 owner, void* pos, u32 param, s32 a, s32 b);
extern "C" u8 AnmSeqCtrl_IsEndStop(void* p);
extern "C" u8 IsGbaRoom(s32 room);
extern "C" u8 fn_801CD1D0(s32 id);
extern "C" u8 Actor_GetOverlappingPlayerMask(void* this_, s32 a);
extern "C" u8 fn_8022DE10(s32 id, s32 a);
extern "C" void fn_802316C8(s32 id, s32 room, JGeometry::TVec3<f32> pos);
extern const f32 lbl_8053EC28;
extern const f32 lbl_8053EC2C;
extern const f32 lbl_8053EC34;
extern const f32 lbl_8053EC38;
extern const f32 lbl_8053EC40;
extern const f32 lbl_8053EC50;
extern const f32 lbl_8053EC54;

static inline u8 fallLost(char* this_) {
    u8 r = !Actor_IsPlayerInRange(this_, *(s32*)(this_ + 0x2b8), this_ + 0x24, lbl_8053EC2C);
    return r;
}

static inline u8 fallTryGrab(char* this_, const s32* player = 0) {
    u8 grabbed = FALSE;
    s32 st = *(s32*)(this_ + 0x248);
    if (st == 10 || (st == 3 && *(s32*)(this_ + 0x280) == 1)) {
    s32 id = player ? *player : *(s32*)(this_ + 0x2b8);
    if (id >= 0 && !Player_IsGrabbed(id) &&
        (IsGbaRoom(*(s32*)(this_ + 0x4)) || !IsGbaRoom(*(s32*)(this_ + 0x2ac)) || !fn_801CD1D0(*(s32*)(this_ + 0x2b8)))) {
        *(f32*)(this_ + 0x60) = lbl_8053EC34;
        *(f32*)(this_ + 0x64) = lbl_8053EC38;
        *(f32*)(this_ + 0x68) = lbl_8053EC3C;
        *(f32*)(this_ + 0x6c) = lbl_8053EC40;
        if (Actor_GetOverlappingPlayerMask(this_, -1) & (1 << *(s32*)(this_ + 0x2b8))) {
            grabbed = TRUE;
        }
        fallSetBoxHold(this_);
    }
    }
    return grabbed;
}

static inline void fallRelease(char* this_) {
    if (!Player_ReleaseGrab(*(s32*)(this_ + 0x2b8))) {
        *(u32*)(this_ + 0x230) |= 0x8000;
        *(s32*)(this_ + 0x2c4) = *(s32*)(this_ + 0x2b8);
    }
}

static inline u8 fallAdvanceRoute(char* this_) {
    Fall* fall = (Fall*)this_;
    u8 done = FALSE;
    if (fall->mRoute.mLeg > 2) {
        done = TRUE;
    } else {
        fall->mRoute.mFrame++;
        if (fall->mRoute.mFrame >= fall->mRoute.mLegFrames[fall->mRoute.mLeg]) {
            fall->mRoute.mLeg++;
            if (fall->mRoute.mLeg > 2) {
                done = TRUE;
            } else {
                fall->mRoute.mDirection = fall->mRoute.mLegDirections[fall->mRoute.mLeg];
                fall->mRoute.mFrame = done;
            }
        }
    }
    return done;
}

static inline void fallMovePlayer(char* p) {
    JGeometry::TVec3<f32> v(*(f32*)(p+0xc), *(f32*)(p+0x10), *(f32*)(p+0x14)-10.0f);
    fn_802316C8(*(s32*)(p+0x2b8), *(s32*)(p+0x2ac), v);
}
extern "C" void fn_801BBA0C(char* this_) {
    Fall_UpdateTarget(this_);
    switch (*(s32*)(this_ + 0x248)) {
    case 0:
        if (*(s32*)(this_ + 0x24c) >= *(s32*)(this_ + 0x250) && !(*(u32*)(this_ + 0x230) & 0x2000)) {
            s32 p = Actor_FindPlayerInRange(this_, this_ + 0x24, lbl_8053EC28);
            if (p >= 0) {
                *(s32*)(this_ + 0x2b8) = p;
                Fall_SetState(this_, 1);
            }
        }
        break;
    case 1:
        if (*(s32*)(this_ + 0x24c) >= 0x3c && fallLost(this_)) {
            Fall_SetState(this_, 5);
        } else if (*(f32*)(this_ + 0x14) <= lbl_8053EC28) {
            Fall_SetState(this_, 2);
        } else if (*(s32*)(this_ + 0x24c) >= 0x10) {
            switch (*(s32*)(this_ + 0x278)) {
            case 0: {
                u8 a;
                switch (*(s32*)(this_ + 0x248)) {
                case 0: case 9: a = 0; break;
                case 7: case 8: a = 255; break;
                default: {
                    f32 t = (*(f32*)(this_+0x14) - 100.0f) * lbl_8053EC04;
                    if (t > 1.0f) t = 1.0f;
                    else if (t < 0.0f) t = 0.0f;
                    a = 255.0f * t;
                    break;
                }
                }
                if (a >= 150 && a <= 200) {
                    AnmSeqCtrl_SetSeq(this_ + 0x270, 3, 0, 0);
                }
                break;
            }
            case 3:
                if (AnmSeqCtrl_IsEndStop(this_ + 0x270)) {
                    AnmSeqCtrl_SetSeq(this_ + 0x270, 0, 0, 0);
                }
                break;
            }
        }
        break;
    case 2:
        if (fallLost(this_)) {
            Fall_SetState(this_, 5);
        } else if (*(f32*)(this_ + 0x14) <= 10.0f) {
            *(f32*)(this_ + 0x14) = 10.0f;
            Fall_SetState(this_, 3);
        } else if (*(s32*)(this_ + 0x278) == 3 && AnmSeqCtrl_IsEndStop(this_ + 0x270)) {
            AnmSeqCtrl_SetSeq(this_ + 0x270, 0, 0, 0);
        }
        break;
    case 3:
        if (fallTryGrab(this_)) {
            if (fn_8022DE10(*(s32*)(this_ + 0x2b8), 0)) {
                Fall_SetState(this_, 4);
            } else if (*(s32*)(this_ + 0x24c) > 1 && AnmSeqCtrl_IsEndStop(this_ + 0x270)) {
                Fall_SetState(this_, 5);
            }
        } else if (*(s32*)(this_ + 0x24c) > 1 && AnmSeqCtrl_IsEndStop(this_ + 0x270)) {
            Fall_SetState(this_, 5);
        }
        break;
    case 4:
        if (*(f32*)(this_ + 0x14) >= 30.0f) {
            if (*(s32*)(this_ + 0x2ac) != *(s32*)(this_ + 0x4)) {
                Fall_SetState(this_, 7);
            } else {
                *(f32*)(this_ + 0x14) = 30.0f;
                Fall_SetState(this_, 6);
            }
        }
        break;
    case 5: {
        s32 p = Actor_FindPlayerInRange(this_, this_ + 0x24, lbl_8053EC28);
        if (*(s32*)(this_ + 0x24c) >= 100 && !(*(u32*)(this_ + 0x230) & 0x2000) && p >= 0) {
            *(s32*)(this_ + 0x2b8) = p;
            Fall_SetState(this_, 1);
        } else if (*(f32*)(this_ + 0x14) >= 100.0f) {
            if (*(s32*)(this_ + 0x2a8) == 0) {
                Fall_SetState(this_, 0);
            } else {
                Fall_SetState(this_, 9);
            }
        }
        break;
    }
    case 6:
        if (__fabsf(*(f32*)(this_ + 0x2b0) - *(f32*)(this_ + 0xc)) < lbl_8053EC54 &&
            __fabsf(*(f32*)(this_ + 0x2b4) - *(f32*)(this_ + 0x10)) < lbl_8053EC54) {
            fallRelease(this_);
            Fall_SetState(this_, 5);
        }
        break;
    case 7:
        if (*(f32*)(this_ + 0x14) >= 100.0f) {
            *(f32*)(this_ + 0x14) = 100.0f;
            *(s32*)(this_ + 0x4) = *(s32*)(this_ + 0x2ac);
            *(f32*)(this_ + 0xc) = *(f32*)(this_ + 0x2b0);
            *(f32*)(this_ + 0x10) = *(f32*)(this_ + 0x2b4);
            fallMovePlayer(this_);
            Fall_SetState(this_, 8);
        }
        break;
    case 8:
        if (*(f32*)(this_ + 0x14) <= 30.0f) {
            *(f32*)(this_ + 0x14) = 30.0f;
            fallRelease(this_);
            Fall_SetState(this_, 5);
        }
        break;
    case 9:
        if (*(s32*)(this_ + 0x24c) >= *(s32*)(this_ + 0x250)) {
            Actor_CreateByID(GetActorPool(), 0x4b4d5249, *(s32*)(this_ + 0x4), this_ + 0xc, 3, -1, -1);
            Fall_SetState(this_, 10);
        }
        break;
    case 10: {
        u8 done = fallAdvanceRoute(this_);
        if (done) {
            Actor_CreateByID(GetActorPool(), 0x4b4d5249, *(s32*)(this_ + 0x4), this_ + 0xc, 3, -1, -1);
            Fall_SetState(this_, 9);
        } else {
            *(s32*)(this_ + 0x98) = *(s32*)(this_ + 0x2e8);
            *(s32*)(this_ + 0x2b8) = Actor_FindPlayerInRange(this_, this_ + 0xc, lbl_8053EC28);
            s32 player = *(s32*)(this_ + 0x2b8);
            if (player >= 0 && fallTryGrab(this_, &player) && fn_8022DE10(*(s32*)(this_ + 0x2b8), 0)) {
                *(s32*)(this_ + 0x98) = 2;
                Fall_SetState(this_, 4);
            }
        }
        break;
    }
    }
}

// MWCC emits __sinit_fall_801BB618_cpp here. Each of the nine shared JAS pools
// has a guard so only the first initializer constructs it and registers its destructor.
#include "JSystem/JAudio/JASFakeMatchFSA.h"
