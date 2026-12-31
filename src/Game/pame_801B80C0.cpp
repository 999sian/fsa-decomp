// Game TU 801B80C0-801B9730 (PAME). Function bodies adapted from EverydaySimpleDev/FSA-Decomp (CC0).
// Only functions that re-verify byte-exact are included; the rest remain asm.
#include "types.h"
#include "JSystem/JGeometry.h"
#include "Game/ItemBase.h"
#include "Game/Pame.h"
extern void* lbl_804A4808[];
extern void* lbl_8049CC34[];
extern "C" void __dt__5ActorFv(void* this_, int flag);
extern "C" void __dl__FPv(void* this_);

extern "C" void __construct_array(void* ptr, void* ctor, void* dtor, u32 size, u32 n);
extern "C" void* fn_801D0F40(void* this_);
extern void* lbl_804A3B10[];

extern "C" void* fn_801B80C0(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        char* p = (char*)this_;
        *(void**)p = lbl_804A3B10;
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

extern "C" void* fn_801B94C8(void* this_) {
    fn_801D0F40(this_);
    *(void**)this_ = lbl_804A3B10;
    *(s32*)((char*)this_ + 0x2a8) = 0;
    return this_;
}

extern "C" void fn_801B91A8(u8* this_, s32 mode);
extern "C" void Actor_PlaySound(void* this_, s32 id, s32 c);
extern "C" s32 fn_801F2DB4(void* actor, u32 a, u32 b, u32 c);
extern "C" s32 fn_801D22A0(void* obj, s32 a, s32 b);
extern "C" void fn_801CE4BC(void* this_);
extern s32 gLastTouchingPlayer;

static inline u8 pameIsActive(s32 st) {
    u8 r = 0;
    switch (st) {
    case 1:
    case 2:
    case 3:
    case 5:
        r = 1;
        break;
    }
    return r;
}

extern "C" s32 fn_801B87DC(u8* this_) {
    u8 use = 1;
    s32 result = 0;
    s32 st = *(s32*)(this_ + 0x248);
    if (pameIsActive(st)) {
        use = 0;
        if (*(s32*)(this_ + 0x24c) < 10) {
            switch (st) {
            case 1:
            case 5:
                use = 1;
                break;
            }
        }
    }
    if (use) {
        fn_801F2DB4(this_, *(u32*)(this_ + 0x1a0), 'NULL', 0);
    } else {
        result = fn_801F2DB4(this_, 'NULL', 'NULL', 0);
    }
    return result;
}

extern "C" void fn_801B88A4(u8* this_) {
    if (__fabsf(*(f32*)(this_ + 0x44)) >= 0.5f) {
        if (*(u32*)(this_ + 0x230) & 0x2000) {
            Actor_PlaySound(this_, 0x50014, 0);
        } else {
            Actor_PlaySound(this_, 0x50015, 0);
        }
    }
}

extern "C" void fn_801B8908(u8* this_) {
    if (this_[0xd4] == 1) {
        u8 ok = 0;
        if (*(u32*)(this_ + 0x230) & 0x4000) {
            if (*(s32*)(this_ + 0x2a8) == gLastTouchingPlayer) {
                ok = 1;
            }
        } else {
            ok = 1;
        }
        if (ok && *(f32*)(this_ + 0x14) <= 0.0f) {
            switch (*(s32*)(this_ + 0x248)) {
            case 0:
                fn_801B91A8(this_, 1);
                break;
            case 2:
            case 3:
            case 5:
                fn_801B91A8(this_, 4);
                break;
            }
        }
        this_[0xd4] = 0;
    }
}

extern "C" void fn_801B8C08(u8* this_) {
    s32 on = 0;
    if (pameIsActive(*(s32*)(this_ + 0x248))) {
        on = 1;
    }
    fn_801D22A0(this_ + 0x270, on, 2);
    f32 v = 1.0f;
    if (*(s32*)(this_ + 0x248) == 3) {
        v = 2.0f;
    }
    *(f32*)(this_ + 0x2a0) = v;
    fn_801CE4BC(this_);
}

extern "C" void* GetActorPool(void);
extern "C" s32 Actor_Spawn(void* base, u32 fourCC, u32 owner, void* posPtr, s32 flag);
extern "C" void* ActorPool_GetByHandle(void* base, s32 id);
extern "C" void v07__5ActorFv(void* this_);
extern "C" void Actor_GetHitBox(void* this_, void* out);
extern "C" void fn_802397B4(void* in, u32 a, u32 b);
extern "C" u8 Actor_HitOverlappingPlayers(void* this_, u32 a, s32 b, u32 c);
extern "C" void fn_80236074(s32 player, s32 amount, s32 c);

static inline void pameDropRupees(u8* this_) {
    s32 id;
    for (s32 i = 0; i < 2; i++) {
        id = Actor_Spawn(GetActorPool(), 'RUPY', *(u32*)(this_ + 4), this_ + 0xc, 2);
        if (id >= 0) {
            u8* r = (u8*)ActorPool_GetByHandle(GetActorPool(), id);
            if (r != 0) {
                f32 x = 1.5f;
                if (i != 0) {
                    x = -x;
                }
                *(JGeometry::TVec3<f32>*)(r + 0x3c) = JGeometry::TVec3<f32>(x, 0.0f, 4.5f);
            }
        }
    }
}

extern "C" void fn_801B82E8(u8* this_) {
    u32 fl = *(u32*)(this_ + 0x230);
    if ((fl & 0x2000) && (fl & 0x4000)) {
        s32 p = *(s32*)(this_ + 0x10c);
        if (p >= 0 && p < 4 && p == *(s32*)(this_ + 0x2a8)) {
            pameDropRupees(this_);
        }
    }
    v07__5ActorFv(this_);
}

extern "C" u8 fn_801B83F4(u8* this_) {
    u8 hit = 0;
    if (*(f32*)(this_ + 0x68) - *(f32*)(this_ + 0x60) > 0.0f &&
        *(f32*)(this_ + 0x6c) - *(f32*)(this_ + 0x64) > 0.0f) {
        u8 held = 0;
        switch (*(s32*)(this_ + 0x248)) {
        case 1:
            held = 1;
            break;
        case 2:
        case 3:
            held = 1;
            break;
        }
        if (held) {
            u8 buf[0x18];
            Actor_GetHitBox(this_, buf);
            fn_802397B4(buf, *(u32*)(this_ + 4), *(u32*)(this_ + 0x198));
        } else {
            hit = Actor_HitOverlappingPlayers(this_, *(u32*)(this_ + 0x114), -1, 1);
            u8 mask = hit;
            if (mask != 0 && *(s32*)(this_ + 0x248) == 5) {
                for (s32 i = 0; i < 4; i++) {
                    if (mask & (1 << i)) {
                        fn_80236074(i, 100, 0);
                    }
                }
            }
        }
    }
    return hit;
}

extern "C" void fn_801B8700(u8* this_) {
    if (*(s32*)(this_ + 0x248) == 5) {
        pameDropRupees(this_);
    }
}

extern "C" void Actor_DrawSprite(void* this_, void* table, u32 id, void* data, f32 f1, f32 f2, s32 mode);
extern u8 lbl_80469198[];

static inline void pameScaleMtx(f32 m[3][4], f32 x, f32 y, f32 z) {
    m[0][0] = x;
    m[0][1] = 0.0f;
    m[0][2] = 0.0f;
    m[1][0] = 0.0f;
    m[1][1] = y;
    m[1][2] = 0.0f;
    m[2][0] = 0.0f;
    m[2][1] = 0.0f;
    m[2][2] = z;
}

extern "C" void fn_801B8150(u8* this_) {
    DrawRec r;
    f32 m[3][4];
    if (*(u32*)(this_ + 0x230) & 0x2000) {
        m[0][3] = 0.0f;
        m[1][3] = 0.0f;
        m[2][3] = 0.0f;
        pameScaleMtx(m, *(f32*)(this_ + 0x54), *(f32*)(this_ + 0x58), *(f32*)(this_ + 0x5c));
        r.w18 = m;
    }
    if (*(u32*)(this_ + 0x230) & 0x4000) {
        r.ids[8] = *(s32*)(this_ + 0x2a8) + 2;
    }
    Actor_DrawSprite(this_, lbl_80469198, *(u32*)(this_ + 0x280) + 0xbd, &r, 1.0f, 1.0f, 0);
}

extern "C" void ItemBase_Init(void* this_);
extern "C" s32 RandomInt(s32 n);
extern "C" void AnmSeqCtrl_SetSequenceTable(void* obj, void* tbl, u32 n);
extern "C" void AnmSeqCtrl_SetSeq(void* obj, s32 a, s32 b, s32 c);
extern "C" void fn_801D1D60(void* obj);
extern u8 lbl_8053A120[8];

extern "C" void fn_801B9378(u8* this_) {
    ItemBase_Init(this_);
    if (*(u32*)(this_ + 0x90) & 1) {
        *(u32*)(this_ + 0x230) |= 0x2000;
        u32 p = (*(u32*)(this_ + 0x90) >> 1) & 7;
        if (p >= 1 && p <= 4) {
            *(u32*)(this_ + 0x230) |= 0x4000;
            *(s32*)(this_ + 0x2a8) = p - 1;
        }
    }
    if (*(u32*)(this_ + 0x230) & 0x2000) {
        f32 sc = 1.4f;
        *(f32*)(this_ + 0x54) = sc;
        *(f32*)(this_ + 0x58) = sc;
        *(f32*)(this_ + 0x5c) = sc;
        *(f32*)(this_ + 0x60) *= sc;
        *(f32*)(this_ + 0x64) *= sc;
        *(f32*)(this_ + 0x68) *= sc;
        *(f32*)(this_ + 0x6c) *= sc;
        *(f32*)(this_ + 0x80) = *(f32*)(this_ + 0x60);
        *(f32*)(this_ + 0x84) = *(f32*)(this_ + 0x64);
        *(f32*)(this_ + 0x88) = *(f32*)(this_ + 0x68);
        *(f32*)(this_ + 0x8c) = *(f32*)(this_ + 0x6c);
    } else {
        *(s32*)(this_ + 0x108) = 1;
    }
    *(s32*)(this_ + 0x244) = *(s32*)(this_ + 0x108);
    *(u32*)(this_ + 0xb0) = 0x4130b;
    *(s32*)(this_ + 0x248) = 0;
    *(s32*)(this_ + 0x24c) = 0;
    *(s32*)(this_ + 0x250) = RandomInt(0x10) + 0x1e;
    *(f32*)(this_ + 0x254) = 0.35f;
    *(f32*)(this_ + 0x258) = 0.35f;
    AnmSeqCtrl_SetSequenceTable(this_ + 0x270, lbl_8053A120, 2);
    AnmSeqCtrl_SetSeq(this_ + 0x270, 0, 2, 0);
    fn_801D1D60(this_ + 0x270);
}

extern "C" s32 fn_801CF6B8(void* this_);
extern "C" s32 GetOppositeDir(s32 val);
extern "C" void fn_801CEBD0(void* this_);
extern "C" s32 Actor_FindOverlappingPlayer(void* this_, s32 a, s32 b, s32 c, s32 d);
extern "C" s32 fn_801F2FAC(void* this_);
extern "C" f32* GetPlayerPosition(s32 idx);
extern int __float_epsilon[];

extern "C" void fn_801B91A8(u8* this_, s32 mode) {
    switch (mode) {
    case 0:
        *(s32*)(this_ + 0x250) = RandomInt(0x10) + 0x1e;
        *(f32*)(this_ + 0x258) = 0.35f;
        if (*(s32*)(this_ + 0x248) != 4) {
            *(s32*)(this_ + 0x98) = fn_801CF6B8(this_);
        }
        break;
    case 1:
    case 4:
        if (mode == 1) {
            if (*(u32*)(this_ + 0x230) & 0x2000) {
                Actor_PlaySound(this_, 0x50016, 0);
            } else {
                Actor_PlaySound(this_, 0x50017, 0);
            }
        } else {
            if (*(u32*)(this_ + 0x230) & 0x2000) {
                Actor_PlaySound(this_, 0x50021, 0);
            } else {
                Actor_PlaySound(this_, 0x50022, 0);
            }
        }
        *(s32*)(this_ + 0x250) = -1;
        *(s32*)(this_ + 0x98) = GetOppositeDir(*(s32*)(this_ + 0x98));
        *(f32*)(this_ + 0x258) = 0.6f;
        *(f32*)(this_ + 0x254) = 0.6f;
        if (*(u32*)(this_ + 0x230) & 0x2000) {
            *(f32*)(this_ + 0x44) = 2.0f;
        } else {
            *(f32*)(this_ + 0x44) = 3.0f;
        }
        break;
    case 2:
        *(s32*)(this_ + 0x250) = RandomInt(0x65) + 0x190;
        *(f32*)(this_ + 0x258) = 0.0f;
        break;
    case 3:
        *(s32*)(this_ + 0x250) = RandomInt(0xb) + 0x1e;
        *(f32*)(this_ + 0x258) = 0.0f;
        break;
    case 5:
        *(s32*)(this_ + 0x250) = RandomInt(1) + 0x21c;
        *(s32*)(this_ + 0x98) = GetOppositeDir(*(s32*)(this_ + 0x98));
        *(f32*)(this_ + 0x258) = 2.5f;
        *(f32*)(this_ + 0x254) = 2.5f;
        *(f32*)(this_ + 0x44) = 2.0f;
        break;
    }
    *(s32*)(this_ + 0x24c) = 0;
    *(s32*)(this_ + 0x248) = mode;
}


extern "C" s32 fn_801B8518(u8* this_) {
    s32 result = 0;
    u8 use = 1;
    s32 st = *(s32*)(this_ + 0x248);
    if (pameIsActive(st)) {
        use = 0;
        if (*(s32*)(this_ + 0x24c) < 10) {
            switch (st) {
            case 1:
            case 5:
                use = 1;
                break;
            }
        }
    }
    if (use) {
        if (*(u32*)(this_ + 0x230) & 0x2000) {
            fn_801CEBD0(this_);
        } else if (st == 0) {
            s32 pl = Actor_FindOverlappingPlayer(this_, 0, 0, 1, -1);
            if (pl >= 0) {
                fn_801B91A8(this_, 5);
                JGeometry::TVec2<f32> d;
                d.y = *(f32*)(this_ + 0x10) - GetPlayerPosition(pl)[1];
                d.x = *(f32*)(this_ + 0xc) - GetPlayerPosition(pl)[0];
                if (d.squared() <= JGeometry::TUtil<f32>::epsilon()) {
                    *(f32*)(this_ + 0x3c) = 0.0f;
                    *(f32*)(this_ + 0x40) = *(f32*)(this_ + 0x254);
                } else {
                    d.normalize();
                    d.scale(*(f32*)(this_ + 0x254));
                    *(f32*)(this_ + 0x3c) = d.x;
                    *(f32*)(this_ + 0x40) = d.y;
                }
                Actor_PlaySound(this_, 0x4003b, 0);
            }
        }
    } else {
        result = fn_801F2FAC(this_);
    }
    return result;
}

extern "C" void ItemBase_SetVelocityFromDirection(void* this_);
extern const f32 gZnljGravity;

static inline void pameApproach(f32* v, f32 target, s32 n) {
    if ((f32)n < *(f32*)__float_epsilon) {
        *v = target;
    } else {
        *v += (1.0f / (f32)n) * (target - *v);
    }
}

// Maintain horizontal speed during a bounce, then brake as the state timer expires.
extern "C" void PAME_UpdateVelocity(Pame* pame) {
    if (pame->mState == PAME_BOUNCE) {
        pame->mVel.z += gZnljGravity;
        s32 framesLeft = pame->mStateDuration - pame->mStateTimer;
        if (framesLeft > 0 && framesLeft < PAME_BOUNCE_BRAKE_FRAMES) {
            pameApproach(&pame->mVel.x, 0.0f, framesLeft);
            pameApproach(&pame->mVel.y, 0.0f, framesLeft);
        } else {
            JGeometry::TVec3<f32> horizontal(pame->mVel.x, pame->mVel.y, 0.0f);
            if (horizontal.squared() < PAME_MIN_BOUNCE_SPEED_SQ) {
                if (horizontal.isZero()) {
                    pame->mVel.x = 0.0f;
                    pame->mVel.y = PAME_MIN_BOUNCE_SPEED;
                } else {
                    horizontal.normalize();
                    horizontal.scale(PAME_MIN_BOUNCE_SPEED);
                    pame->mVel.x = horizontal.x;
                    pame->mVel.y = horizontal.y;
                }
            }
        }
    } else {
        ItemBase_SetVelocityFromDirection(pame);
    }
}

extern "C" u8 fn_8023AAF8(s32 player, f32* box, u32 owner, f32* out);
extern "C" s32 fn_8023AA18(f32* box, u32 owner, f32* out);
extern "C" s32 fn_801CF720(void* this_, s32 dir);
extern "C" void fn_801CC350(void* in, void* vel);

static inline u8 pameLanded(u8* this_, s32 st) {
    u8 r = 0;
    switch (st) {
    case 1:
    case 4:
        if ((*(s32*)(this_ + 0x24c) > 1 && *(f32*)(this_ + 0x14) <= 0.0f && 0.0f == *(f32*)(this_ + 0x44)) || *(s32*)(this_ + 0x24c) >= 120) {
            r = 1;
        }
        break;
    }
    return r;
}

static inline s32 pameFirstPlayer(u8 mask) {
    s32 r = -1;
    for (s32 i = 0; i < 4; i++) {
        if (mask & (1 << i)) {
            r = i;
            break;
        }
    }
    return r;
}

// Players touching the actor, one bit each.
static inline u8 pameHitMask(const u8* this_) {
    return this_[0x240];
}

static inline f32 pameSq(f32 x) {
    return x * x;
}

struct PameBox {
    PameBox() {}
    void set(f32 x0, f32 y0, f32 x1, f32 y1) {
        v[0] = x0;
        v[1] = y0;
        v[2] = x1;
        v[3] = y1;
    }
    f32 v[4];
};

// Update PAME movement and collision behavior in response to nearby players and walls.
extern "C" void fn_801B8C98(Pame* pame, u8 hitWall) {
    f32 playerCenter[2];
    JGeometry::TVec3<f32> contactNormal;
    PameBox playerBounds;
    s32 player;
    if (pame->mPos.z <= 0.0f) {
        u8 playerInRange = 0;
        player = -1;
        playerBounds.set(pame->mPos.x - (f32)PAME_PLAYER_RANGE, pame->mPos.y - (f32)PAME_PLAYER_RANGE,
                (f32)PAME_PLAYER_RANGE + pame->mPos.x, (f32)PAME_PLAYER_RANGE + pame->mPos.y);
        if (pame->mBehaviorFlags & PAME_FLAG_TARGET_PLAYER) {
            if (fn_8023AAF8(pame->mTargetPlayer, playerBounds.v, pame->mRoom, playerCenter)) {
                player = pame->mTargetPlayer;
            }
        } else {
            player = fn_8023AA18(playerBounds.v, pame->mRoom, playerCenter);
        }
        if (player >= 0) {
            f32 dx = playerCenter[0] - pame->mPos.x;
            f32 dy = playerCenter[1] - pame->mPos.y;
            if (pameSq(dx) + pameSq(dy) <= (f32)(PAME_PLAYER_RANGE * PAME_PLAYER_RANGE)) {
                playerInRange = 1;
            }
        }
        if (playerInRange && pame->mPos.z <= 0.0f) {
            switch (pame->mState) {
            case PAME_ROAM:
                fn_801B91A8((u8*)pame, PAME_JUMP_IN);
                break;
            case PAME_WAIT:
            case PAME_PAUSE:
            case PAME_BOUNCE:
                fn_801B91A8((u8*)pame, PAME_JUMP_OUT);
                break;
            }
        }
    }
    s32 state = pame->mState;
    switch (state) {
    case PAME_ROAM:
        if (hitWall) {
            pame->mMoveDirection = fn_801CF720(pame, pame->mMoveDirection);
            pame->mStateDuration += PAME_WALL_TURN_DELAY;
        } else if (pame->mStateTimer >= pame->mStateDuration) {
            fn_801B91A8((u8*)pame, PAME_ROAM);
        }
        break;
    case PAME_JUMP_IN:
        if (pameLanded((u8*)pame, state)) {
            pame->mVel.z = 0.0f;
            pame->mPos.z = 0.0f;
            fn_801B91A8((u8*)pame, PAME_WAIT);
        }
        break;
    case PAME_WAIT:
        if (pame->mStateTimer >= pame->mStateDuration) {
            fn_801B91A8((u8*)pame, PAME_PAUSE);
        }
        break;
    case PAME_PAUSE:
        if (pame->mStateTimer >= pame->mStateDuration) {
            fn_801B91A8((u8*)pame, PAME_JUMP_OUT);
        }
        break;
    case PAME_JUMP_OUT:
        if (pameLanded((u8*)pame, state)) {
            pame->mVel.z = 0.0f;
            pame->mPos.z = 0.0f;
            fn_801B91A8((u8*)pame, PAME_ROAM);
        }
        break;
    case PAME_BOUNCE:
        if (hitWall) {
            fn_801CC350(&pame->mWallNormal, &pame->mVel);
            Actor_PlaySound(pame, PAME_BOUNCE_SOUND, 0);
        } else {
            u8 hitPlayers = pameHitMask((u8*)pame);
            u8 hitMask = hitPlayers;
            if (hitPlayers != 0) {
                player = pameFirstPlayer(hitMask);
                f32 normalY = pame->mPos.y - GetPlayerPosition(player)[1];
                contactNormal.set(pame->mPos.x - GetPlayerPosition(player)[0], normalY, 0.0f);
                fn_801CC350(&contactNormal, &pame->mVel);
                Actor_PlaySound(pame, PAME_BOUNCE_SOUND, 0);
            }
        }
        if (pame->mStateTimer >= pame->mStateDuration) {
            pame->mVel.z = 0.0f;
            pame->mPos.z = 0.0f;
            pame->mBounceSpeed = 0.0f;
            fn_801B91A8((u8*)pame, PAME_WAIT);
        }
        break;
    }
    switch (pame->mState) {
    case PAME_JUMP_IN:
        pame->mBehaviorFlags |= PAME_FLAG_JUMPING_IN;
        break;
    default:
        pame->mBehaviorFlags &= ~PAME_FLAG_JUMPING_IN;
        break;
    }
    u8 useIdleCollision = 1;
    s32 updatedState = pame->mState;
    if (pameIsActive(updatedState)) {
        useIdleCollision = 0;
        if (pame->mStateTimer < PAME_CONTACT_GRACE_FRAMES) {
            switch (updatedState) {
            case PAME_JUMP_IN:
            case PAME_BOUNCE:
                useIdleCollision = 1;
                break;
            }
        }
    }
    if (useIdleCollision) {
        pame->mCollisionFlags = 0x4130b;
    } else {
        pame->mCollisionFlags = 0x41101;
    }
}

// Initialize the nine shared JAS memory pools once and register their destructors.
#include "JSystem/JAudio/JASFakeMatchFSA.h"
