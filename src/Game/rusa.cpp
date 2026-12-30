// TU 0x80210d90-0x80212ac0 (actor RUSA).
// Function bodies from EverydaySimpleDev/FSA-Decomp (CC0), commit 09725c3.
#include "types.h"
#include "Game/Rusa.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JMath/JMath.h"

// ---- fn_80212760_dtor.cpp ----
extern "C" void* RusaRegistry_GetOrInit();
extern "C" void RusaRegistry_Unregister(void* registry, s32 id);
extern "C" void __dt__5ActorFv(void* this_, int flag);
#ifndef dtor_80084580
#define dtor_80084580(p) (::operator delete(p))
#endif
extern void* lbl_804A6270[];
extern void* lbl_804A4808[];
extern void* lbl_8049CC34[];



extern const f32 lbl_8053FAFC;
extern const f32 lbl_8053FB00;
extern const f32 lbl_8053FAF8;
extern const f32 sRusaMoveSpeed;
extern void* lbl_804A6270[];
extern "C" void fn_801D0F40(char* p);
extern "C" void fn_800FE3EC(char* a, u8 b, JGeometry::TVec3f pos, void* c);


extern "C" void Rusa_UpdateMovement(char* p);



extern const f32 lbl_8053FB20;
extern "C" void* GetActorPool(void);
extern "C" s32 fn_801F76F0(void* mgr, u32 id, void* owner, void* pos, s32 arg);
extern "C" char* ActorPool_GetByHandle(void* mgr, s32 id);
extern "C" void* GetAreaManager(void);
extern "C" void setRoomSwitch(void* cr, s32 id, s32 on, s32 v);
extern "C" void Actor_DetachFromArea(char* p);
extern "C" void fn_80212ECC(char* p);



extern "C" void fn_801CE0A4(char* p);
extern "C" char* fn_801902C0(void);
extern "C" void Actor_PlaySound(char* p, u32 a, s32 b);

static inline u8 Rusa_IsActive(char* p) {
    u8 r = 0;
    if (*(s32*)(p + 0x248) != 0 && 0.0f != *(f32*)(p + 0x54) && 0.0f != *(f32*)(p + 0x398)) {
        r = 1;
    }
    return r;
}


extern const f32 lbl_8053FB04;


extern "C" u8 isRoomSwitchSet(void* cr, s32 id);
extern "C" s32 Actor_FindPlayerInRange(char* p, void* pos, f32 r);

static inline void Rusa_Finish(char* p) {
    switch (*(s32*)(p + 0x248)) {
    case 1: {
        s32 id = *(s32*)(p + 0x388);
        if (id >= 0) {
            char* a = ActorPool_GetByHandle(GetActorPool(), id);
            if (a != 0) {
                fn_80212ECC(a);
            }
        }
        s32 sw = *(s32*)(p + 0x2b8);
        if (sw != 0) {
            setRoomSwitch(GetAreaManager(), sw, 1, 0xff);
        }
        break;
    }
    case 6: {
        s32 sw = *(s32*)(p + 0x2b8);
        if (sw != 0) {
            setRoomSwitch(GetAreaManager(), sw, 0, 0xff);
        }
        break;
    }
    }
    s32 id = *(s32*)(p + 0x388);
    if (id >= 0) {
        char* a = ActorPool_GetByHandle(GetActorPool(), id);
        if (a != 0) {
            *(u32*)(a + 0x230) |= 0x4000;
        }
    }
    *(s32*)(p + 0x24c) = 0;
    *(s32*)(p + 0x248) = 6;
}


extern const f32 lbl_8053FB08;
extern "C" void RailRing_CalcVelocity(char* a, JGeometry::TVec3f pos, f32 s, void* vel, s32 b, s32 c, s32 d);
extern "C" u8 Actor_CanTargetPlayer(char* p, s32 i);
extern "C" JGeometry::TVec3f* GetPlayerPosition(s32 idx);
extern "C" void Actor_CalcStepToTarget(char* p, s32 id, JGeometry::TVec2<f32>* out, f32 s);

static inline u8 Rusa_Contains(char* p, const JGeometry::TVec3f* v) {
    u8 r = 0;
    if (v->z <= 0.0f && *(s32*)(p + 0x248) != 0) {
        f32 rad = lbl_8053FAFC * (lbl_8053FB00 * *(f32*)(p + 0x54));
        f32 dx = v->x - *(f32*)(p + 0xc);
        f32 dy = v->y - *(f32*)(p + 0x10);
        f32 dx2 = dx * dx;
        f32 dy2 = dy * dy;
        f32 r2 = rad * rad;
        if (dx2 + dy2 <= r2) {
            r = 1;
        }
    }
    return r;
}

static inline u8 Rusa_AnyPlayerContains(char* p) {
    u8 found = 0;
    for (s32 i = 0; i < 4; i++) {
        if (Actor_CanTargetPlayer(p, i) && Rusa_Contains(p, GetPlayerPosition(i))) {
            found = 1;
            break;
        }
    }
    return found;
}


extern "C" s32 fn_802373EC(s32 i);
extern "C" s32 fn_8023725C(s32 i);
extern "C" u8 Player_IsInState39ByIndex(s32 i);
extern "C" void Player_AddDisplacement(s32 i, JGeometry::TVec3f* v);
extern "C" void ReleasePlayerHeld(s32 i);
extern "C" void PlayPlayerSoundByIndex(s32 i, u32 flag);


extern const f32 lbl_8053FB10;
extern const f32 lbl_8053FB24;
extern const f32 lbl_8053FB28;
extern const f32 lbl_8053FB2C;
extern const f32 lbl_8053FB30;
extern const f32 lbl_8053FB34;
extern const f32 lbl_8053FB38;
extern const f32 lbl_8053FB3C;
extern const f32 lbl_8053FB40;
extern const f32 lbl_8053FB44;
extern "C" void ItemBase_Init(char* p);
extern "C" s32 Actor_CreateByID(void* mgr, u32 id, s32 room, void* pos, s32 param, s32 a, s32 b);
extern "C" void fn_80212F5C(char* a);
extern "C" void* fn_80212AC0(void);
extern "C" void RusaRegistry_Register(void* registry, s32 id);

static inline s32 rusaClamp(s32 v, s32 hi) {
    if (v > hi) {
        return hi;
    }
    if (v < 0) {
        return 0;
    }
    return v;
}


extern const f64 lbl_8053FB18;
extern "C" void fn_80212F14(char* a);
extern "C" void detach__5ActorFv(char* p);

static inline void Rusa_Exit(char* p) {
    s32 v;
    switch (*(s32*)(p + 0x248)) {
    case 1:
        v = *(s32*)(p + 0x388);
        if (v >= 0) {
            char* a = ActorPool_GetByHandle(GetActorPool(), v);
            if (a != 0) {
                fn_80212ECC(a);
            }
        }
        v = *(s32*)(p + 0x2b8);
        if (v != 0) {
            setRoomSwitch(GetAreaManager(), v, 1, 0xff);
        }
        break;
    case 6:
        v = *(s32*)(p + 0x2b8);
        if (v != 0) {
            setRoomSwitch(GetAreaManager(), v, 0, 0xff);
        }
        break;
    }
}

static inline u8 Rusa_CanStart(char* p) {
    s32 sw;
    u8 go = 0;
    switch (*(s32*)(p + 0x2ac)) {
    case 1:
    case 4:
        if (Actor_FindPlayerInRange(p, p + 0xc, *(f32*)(p + 0x39c)) >= 0) {
            go = 1;
        }
        break;
    case 2:
    case 3:
        sw = *(s32*)(p + 0x2b0);
        if (sw != 0 && isRoomSwitchSet(GetAreaManager(), sw)) {
            go = 1;
        }
        break;
    }
    return go;
}

static inline void Rusa_SetScale(char* p, f32 s) {
    *(f32*)(p + 0x54) = s;
    *(f32*)(p + 0x58) = s;
    *(f32*)(p + 0x5c) = s;
}

static inline void Rusa_Approach(f32* v, f32 target, s32 remain) {
    f32 n = remain;
    if (n < FLT_EPSILON) {
        *v = target;
    } else {
        *v += (1.0f / n) * (target - *v);
    }
}



extern "C" void fn_80210D90(char* p) {
    *(u32*)(p + 0x230) |= 0x20000;
    Actor_DetachFromArea(p);
    switch (*(s32*)(p + 0x248)) {
    case 1: {
        s32 id = *(s32*)(p + 0x388);
        if (id >= 0) {
            char* a = ActorPool_GetByHandle(GetActorPool(), id);
            if (a != 0) {
                fn_80212ECC(a);
            }
        }
        s32 sw = *(s32*)(p + 0x2b8);
        if (sw != 0) {
            setRoomSwitch(GetAreaManager(), sw, 1, 0xff);
        }
        break;
    }
    case 6: {
        s32 sw = *(s32*)(p + 0x2b8);
        if (sw != 0) {
            setRoomSwitch(GetAreaManager(), sw, 0, 0xff);
        }
        break;
    }
    }
    s32 id = *(s32*)(p + 0x388);
    if (id >= 0) {
        char* a = ActorPool_GetByHandle(GetActorPool(), id);
        if (a != 0) {
            *(u32*)(a + 0x230) |= 0x4000;
        }
    }
    *(s32*)(p + 0x24c) = 0;
    *(s32*)(p + 0x248) = 6;
}

// near-match: register allocation differs
#pragma optimization_level 3
#pragma gen_fsel on
extern "C" void Rusa_CalcPush(char* __restrict p, const JGeometry::TVec3f* v, JGeometry::TVec3f* out) {
    out->set(0.0f, 0.0f, 0.0f);
    if (v->z <= 0.0f && *(s32*)(p + 0x248) != 0) {
        f32 rad = 0.9f * (16.0f * *(f32*)(p + 0x54));
        if (rad > 2.0f) {
            f32 dx = v->x - *(f32*)(p + 0xc);
            f32 dy = v->y - *(f32*)(p + 0x10);
            f32 dx2 = dx * dx;
            f32 dy2 = dy * dy;
            f32 d = JMAFastSqrt(dx2 + dy2);
            if (2.0f < d && d <= rad) {
                out->sub(*(JGeometry::TVec3f*)(p + 0xc), *v);
                out->z = 0.0f;
                out->normalize();
                f32 limit = *(f32*)(p + 0x3a4);
                f32 s = d - 2.0f - limit;
                if (s >= 0.0f) {
                    s = limit;
                } else {
                    s = d - 2.0f;
                }
                out->scale(s);
            }
        }
    }
}
#pragma gen_fsel off
#pragma optimization_level reset
extern "C" BOOL fn_80211000(char* p, const f32* v) {
    BOOL r = FALSE;
    if (v[2] <= 0.0f && *(s32*)(p + 0x248) != 0) {
        f32 rad = lbl_8053FAFC * (lbl_8053FB00 * *(f32*)(p + 0x54));
        f32 dx = v[0] - *(f32*)(p + 0xc);
        f32 dy = v[1] - *(f32*)(p + 0x10);
        f32 dx2 = dx * dx;
        f32 dy2 = dy * dy;
        f32 r2 = rad * rad;
        if (dx2 + dy2 <= r2) {
            r = TRUE;
        }
    }
    return r;
}

extern "C" void fn_80211078(char* p) {
    f32 z = 0.0f;
    *(f32*)(p + 0x3c) = z;
    *(f32*)(p + 0x40) = z;
    *(f32*)(p + 0x44) = z;
    Rusa_UpdateMovement(p);
}

// Follow the rail or pursue a player, moving the linked actor by the same amount.
extern "C" void Rusa_UpdateMovement(char* actor) {
    RusaMovement* rusa = (RusaMovement*)actor;
    if (!(rusa->mFlags & RusaMovement::MoveEnabled)) {
        return;
    }
    if (rusa->field_248 == 0) {
        return;
    }
    if (rusa->mFollowRail != 0) {
        RailRing_CalcVelocity(rusa->mRailData, rusa->mPos, sRusaMoveSpeed, &rusa->mVelocity, 0, 0, RusaMovement::MaxRailTurn);
    } else {
        if (Rusa_AnyPlayerContains(actor)) {
            rusa->mTargetPlayer = -1;
            rusa->mRetargetTimer = 0;
            return;
        }
        if (rusa->mRetargetTimer != 0) {
            rusa->mRetargetTimer--;
        }
        s32 player = Actor_FindPlayerInRange(actor, &rusa->mPos, 0.0f);
        s32 current = rusa->mTargetPlayer;
        if (player != current) {
            if (player < 0) {
                rusa->mTargetPlayer = -1;
                rusa->mRetargetTimer = 0;
            } else if (current < 0) {
                rusa->mTargetPlayer = player;
                rusa->mRetargetTimer = RusaMovement::RetargetDelay;
            } else if (rusa->mRetargetTimer == 0) {
                rusa->mTargetPlayer = player;
                rusa->mRetargetTimer = RusaMovement::RetargetDelay;
            }
        }
        if (rusa->mTargetPlayer >= 0) {
            JGeometry::TVec2<f32> velocity;
            Actor_CalcStepToTarget(actor, rusa->mTargetPlayer, &velocity, sRusaMoveSpeed);
            rusa->mVelocity.x = velocity.x;
            rusa->mVelocity.y = velocity.y;
        }
    }
    if (rusa->mLinkedActorHandle >= 0 && rusa->mVelocity.isZero() == false) {
        RusaMovement* linked = (RusaMovement*)ActorPool_GetByHandle(GetActorPool(), rusa->mLinkedActorHandle);
        if (linked != 0) {
            linked->mPos = linked->mPos + rusa->mVelocity;
        }
    }
}

extern "C" void fn_80211354(char* p) {
    fn_801CE0A4(p);
    if (Rusa_IsActive(p)) {
        f32 a, b, c;
        c = *(f32*)(p + 0x3a8);
        b = *(f32*)(p + 0x398);
        a = *(f32*)(p + 0x54);
        char* m = fn_801902C0();
        s32 n = *(s32*)(m + 0x4a8);
        if (n < 10) {
            f32* e = (f32*)(m + n * 0x24 + 0x340);
            e[0] = *(f32*)(p + 0xc);
            e[1] = *(f32*)(p + 0x10);
            e[2] = *(f32*)(p + 0x14);
            e[3] = a;
            e[4] = b;
            e[5] = c;
            *(s32*)(m + 0x4a8) = *(s32*)(m + 0x4a8) + 1;
        }
    }
    if (Rusa_IsActive(p)) {
        Actor_PlaySound(p, 0x30073, 0);
    }
}

extern "C" void Rusa_PushPlayers(char* p);
extern "C" void fn_80211C94(char* p);

// near-match (98.5%): r29/r30 swapped for the state-exit temps
extern "C" void fn_8021148C(char* p) {
    Rusa_PushPlayers(p);
    fn_80211C94(p);
    switch (*(s32*)(p + 0x248)) {
    case 0:
        if (Rusa_CanStart(p)) {
            Rusa_Exit(p);
            *(s32*)(p + 0x3ac) = -1;
            *(u8*)(p + 0x3b0) = 0;
            if (*(u32*)(p + 0x230) & 0x4000) {
                Rusa_SetScale(p, *(f32*)(p + 0x394));
            } else {
                Rusa_SetScale(p, *(f32*)(p + 0x390));
            }
            s32 id = *(s32*)(p + 0x388);
            if (id >= 0) {
                char* a = ActorPool_GetByHandle(GetActorPool(), id);
                if (a != 0) {
                    fn_80212F14(a);
                }
            }
            *(s32*)(p + 0x24c) = 0;
            *(s32*)(p + 0x248) = 1;
        }
        break;
    case 1:
        if (*(s32*)(p + 0x24c) >= 60) {
            if (*(u32*)(p + 0x230) & 0x4000) {
                Rusa_Exit(p);
                *(s32*)(p + 0x24c) = 0;
                *(s32*)(p + 0x248) = 5;
            } else {
                Rusa_Exit(p);
                *(s32*)(p + 0x24c) = 0;
                *(s32*)(p + 0x248) = 3;
            }
        } else {
            Rusa_Approach((f32*)(p + 0x398), 1.0f, 60 - *(s32*)(p + 0x24c));
        }
        break;
    case 2:
        if (*(s32*)(p + 0x24c) >= 60) {
            Rusa_Exit(p);
            *(s32*)(p + 0x24c) = 0;
            *(s32*)(p + 0x248) = 3;
        } else {
            Rusa_Approach((f32*)(p + 0x54), *(f32*)(p + 0x390), 60 - *(s32*)(p + 0x24c));
            *(f32*)(p + 0x58) = *(f32*)(p + 0x54);
            *(f32*)(p + 0x5c) = *(f32*)(p + 0x54);
        }
        break;
    case 3:
        if (!(*(u32*)(p + 0x230) & 0x10000) && *(s32*)(p + 0x24c) >= 180) {
            Rusa_Exit(p);
            *(s32*)(p + 0x24c) = 0;
            *(s32*)(p + 0x248) = 4;
        }
        break;
    case 4:
        if (*(s32*)(p + 0x24c) >= 60) {
            Rusa_Exit(p);
            *(s32*)(p + 0x24c) = 0;
            *(s32*)(p + 0x248) = 5;
        } else {
            Rusa_Approach((f32*)(p + 0x54), *(f32*)(p + 0x394), 60 - *(s32*)(p + 0x24c));
            *(f32*)(p + 0x58) = *(f32*)(p + 0x54);
            *(f32*)(p + 0x5c) = *(f32*)(p + 0x54);
        }
        break;
    case 5:
        if (!(*(u32*)(p + 0x230) & 0x10000) && *(s32*)(p + 0x24c) >= 180) {
            Rusa_Exit(p);
            *(s32*)(p + 0x24c) = 0;
            *(s32*)(p + 0x248) = 2;
        }
        break;
    case 6:
        if (*(s32*)(p + 0x24c) >= 30) {
            Rusa_Exit(p);
            *(s32*)(p + 0x3ac) = -1;
            *(u8*)(p + 0x3b0) = 0;
            *(s32*)(p + 0x24c) = 0;
            *(s32*)(p + 0x248) = 0;
            if (*(u32*)(p + 0x230) & 0x20000) {
                s32 sw = *(s32*)(p + 0x2b4);
                if (sw != 0) {
                    setRoomSwitch(GetAreaManager(), sw, 1, 0xff);
                }
                detach__5ActorFv(p);
            }
        } else {
            Rusa_Approach((f32*)(p + 0x398), 0.0f, 30 - *(s32*)(p + 0x24c));
        }
        break;
    }
}

extern "C" void fn_80211C94(char* p) {
    switch (*(s32*)(p + 0x248)) {
    case 2:
    case 3:
    case 4:
    case 5:
        if (*(s32*)(p + 0x2ac) == 3) {
            s32 sw = *(s32*)(p + 0x2b0);
            if (sw != 0 && !isRoomSwitchSet(GetAreaManager(), sw)) {
                Rusa_Finish(p);
                break;
            }
        }
        if (*(s32*)(p + 0x2ac) == 4) {
            if (Actor_FindPlayerInRange(p, p + 0xc, *(f32*)(p + 0x3a0)) < 0) {
                Rusa_Finish(p);
            }
        }
        break;
    }
}

// near-match (~97%): fsel result gets an extra frsp; float regs differ
#pragma optimization_level 3
#pragma gen_fsel on
// Pulls every enabled player standing inside the active RUSA's radius toward
// its centre (in the XY plane), capped by the pull limit at 0x3A4, and makes them drop what they hold.
extern "C" void Rusa_PushPlayers(char* __restrict rusa) {
    if (*(s32*)(rusa + 0x248) == 0) {
        return;
    }
    for (s32 player = 0; player < 4; player++) {
        if (Actor_CanTargetPlayer(rusa, player) && Rusa_Contains(rusa, GetPlayerPosition(player))) {
            if (fn_802373EC(player) == 1 && fn_8023725C(player) == 2 && Player_IsInState39ByIndex(player)) {
                continue;
            }
            const JGeometry::TVec3f* pos = GetPlayerPosition(player);
            JGeometry::TVec3f pull;
            pull.set(0.0f, 0.0f, 0.0f);
            if (pos->z <= 0.0f && *(s32*)(rusa + 0x248) != 0) {
                f32 radius = 0.9f * (16.0f * *(f32*)(rusa + 0x54));
                if (radius > 2.0f) {
                    f32 dx = pos->x - *(f32*)(rusa + 0xc);
                    f32 dy = pos->y - *(f32*)(rusa + 0x10);
                    f32 dx2 = dx * dx;
                    f32 dy2 = dy * dy;
                    f32 dist = JMAFastSqrt(dx2 + dy2);
                    if (2.0f < dist && dist <= radius) {
                        pull.sub(*(JGeometry::TVec3f*)(rusa + 0xc), *pos);
                        pull.z = 0.0f;
                        pull.normalize();
                        f32 limit = *(f32*)(rusa + 0x3a4);
                        f32 strength = dist - 2.0f - limit;
                        if (strength >= 0.0f) {
                            strength = limit;
                        } else {
                            strength = dist - 2.0f;
                        }
                        pull.scale(strength);
                    }
                }
            }
            Player_AddDisplacement(player, &pull);
            ReleasePlayerHeld(player);
            PlayPlayerSoundByIndex(player, 0x20045);
        }
    }
}
#pragma optimization_level reset
extern "C" void fn_80212170(char* p) {
    if ((*(u32*)(p + 0x230) & 0x8000) && *(u8*)(p + 0x2bc) != 0) {
        fn_800FE3EC(p + 0x2c0, *(u8*)(p + 0x2bc), *(JGeometry::TVec3f*)(p + 0xc), *(void**)(p + 0x4));
    }
}

extern "C" void fn_802121C8(char* p) {
    if (!(*(u32*)(p + 0x230) & 0x2000)) {
        *(s32*)(p + 0x38c) = fn_801F76F0(GetActorPool(), 'WARP', *(void**)(p + 0x4), p + 0xc, -1);
        s32 id = *(s32*)(p + 0x38c);
        if (id >= 0) {
            char* a = ActorPool_GetByHandle(GetActorPool(), id);
            if (a == 0) {
                *(s32*)(p + 0x38c) = -1;
            } else {
                f32 dx = *(f32*)(a + 0xc) - *(f32*)(p + 0xc);
                f32 dy = *(f32*)(a + 0x10) - *(f32*)(p + 0x10);
                f32 dx2 = dx * dx;
                f32 dy2 = dy * dy;
                if (dx2 + dy2 > lbl_8053FB20) {
                    *(s32*)(p + 0x38c) = -1;
                }
            }
        }
    }
}

// Initializes RUSA from its spawn parameters, creates its optional ARIJ actor, and registers the active instance.
extern "C" void fn_80212288(char* rusa) {
    ItemBase_Init(rusa);
    *(s32*)(rusa + 0x2a8) = rusaClamp(*(u32*)(rusa + 0x90) & 7, 2);
    switch (*(s32*)(rusa + 0x2a8)) {
    case 0:
        *(f32*)(rusa + 0x390) = sRusaMoveSpeed;
        *(f32*)(rusa + 0x394) = lbl_8053FB04;
        break;
    case 1:
        *(f32*)(rusa + 0x390) = lbl_8053FB10;
        *(f32*)(rusa + 0x394) = lbl_8053FB24;
        break;
    case 2:
        *(f32*)(rusa + 0x390) = lbl_8053FB28;
        *(f32*)(rusa + 0x394) = lbl_8053FB2C;
        break;
    }
    if ((*(u32*)(rusa + 0x90) >> 3) & 1) {
        *(u32*)(rusa + 0x230) |= 0x4000;
    }
    if ((*(u32*)(rusa + 0x90) >> 4) & 1) {
        *(u32*)(rusa + 0x230) |= 0x2000;
    }
    *(u8*)(rusa + 0x2bc) = (*(u32*)(rusa + 0x90) >> 5) & 7;
    *(s32*)(rusa + 0x2ac) = rusaClamp((*(u32*)(rusa + 0x90) >> 8) & 0xf, 4);
    switch ((*(u32*)(rusa + 0x90) >> 12) & 3) {
    case 0:
        *(f32*)(rusa + 0x3a4) = lbl_8053FB30;
        *(f32*)(rusa + 0x3a8) = lbl_8053FB34;
        break;
    case 1:
        *(f32*)(rusa + 0x3a4) = lbl_8053FB38;
        *(f32*)(rusa + 0x3a8) = lbl_8053FB3C;
        break;
    default:
        *(f32*)(rusa + 0x3a4) = lbl_8053FB10;
        *(f32*)(rusa + 0x3a8) = sRusaMoveSpeed;
        break;
    }
    if ((*(u32*)(rusa + 0x90) >> 25) & 1) {
        *(u32*)(rusa + 0x230) |= 0x10000;
    }
    if ((*(u32*)(rusa + 0x90) >> 26) & 1) {
        *(u32*)(rusa + 0x230) |= 0x8000;
    }
    *(s32*)(rusa + 0x2b8) = (*(u32*)(rusa + 0x90) >> 15) & 0x1f;
    *(s32*)(rusa + 0x2b4) = (*(u32*)(rusa + 0x90) >> 20) & 0x1f;
    *(s32*)(rusa + 0x2b0) = *(u32*)(rusa + 0x90) >> 27;
    *(f32*)(rusa + 0x60) = sRusaMoveSpeed;
    *(f32*)(rusa + 0x64) = sRusaMoveSpeed;
    *(f32*)(rusa + 0x68) = lbl_8053FB40;
    *(f32*)(rusa + 0x6c) = lbl_8053FB40;
    *(f32*)(rusa + 0x70) = *(f32*)(rusa + 0x60);
    *(f32*)(rusa + 0x74) = *(f32*)(rusa + 0x64);
    *(f32*)(rusa + 0x78) = *(f32*)(rusa + 0x68);
    *(f32*)(rusa + 0x7c) = *(f32*)(rusa + 0x6c);
    *(f32*)(rusa + 0x80) = sRusaMoveSpeed;
    *(f32*)(rusa + 0x84) = sRusaMoveSpeed;
    *(f32*)(rusa + 0x88) = lbl_8053FB40;
    *(f32*)(rusa + 0x8c) = lbl_8053FB40;
    *(s32*)(rusa + 0xb0) = 0;
    *(s32*)(rusa + 0x98) = 2;
    *(u32*)(rusa + 0x230) |= 0x380;
    *(s32*)(rusa + 0x108) = 1000;
    *(s32*)(rusa + 0x244) = *(s32*)(rusa + 0x108);
    *(u8*)(rusa + 0x194) = 1;
    if (*(s32*)(rusa + 0x2ac) == 0) {
        if (*(u32*)(rusa + 0x230) & 0x4000) {
            *(s32*)(rusa + 0x248) = 5;
            f32 initialScale = *(f32*)(rusa + 0x394);
            *(f32*)(rusa + 0x54) = initialScale;
            *(f32*)(rusa + 0x58) = initialScale;
            *(f32*)(rusa + 0x5c) = initialScale;
        } else {
            *(s32*)(rusa + 0x248) = 3;
            f32 initialScale = *(f32*)(rusa + 0x390);
            *(f32*)(rusa + 0x54) = initialScale;
            *(f32*)(rusa + 0x58) = initialScale;
            *(f32*)(rusa + 0x5c) = initialScale;
        }
        s32 switchId = *(s32*)(rusa + 0x2b8);
        if (switchId != 0) {
            setRoomSwitch(GetAreaManager(), switchId, 1, 0xff);
        }
        *(f32*)(rusa + 0x398) = sRusaMoveSpeed;
    } else {
        *(s32*)(rusa + 0x248) = 0;
        *(f32*)(rusa + 0x54) = 0.0f;
        *(f32*)(rusa + 0x58) = 0.0f;
        *(f32*)(rusa + 0x5c) = 0.0f;
    }
    *(s32*)(rusa + 0x24c) = 0;
    *(s32*)(rusa + 0x250) = -1;
    *(f32*)(rusa + 0x254) = 0.0f;
    *(f32*)(rusa + 0x258) = 0.0f;
    if (*(u32*)(rusa + 0x230) & 0x2000) {
        *(s32*)(rusa + 0x388) = Actor_CreateByID(GetActorPool(), 'ARIJ', *(s32*)(rusa + 0x4), rusa + 0xc, *(s32*)(rusa + 0x198), -1, -1);
        char* linkedActor = ActorPool_GetByHandle(GetActorPool(), *(s32*)(rusa + 0x388));
        if (linkedActor != 0) {
            switch (*(s32*)(rusa + 0x2ac)) {
            case 0: {
                s32 actorHandle = *(s32*)(rusa + 0x388);
                if (actorHandle >= 0) {
                    char* spawnedActor = ActorPool_GetByHandle(GetActorPool(), actorHandle);
                    if (spawnedActor != 0) {
                        fn_80212ECC(spawnedActor);
                    }
                }
                break;
            }
            case 3:
                fn_80212F5C(linkedActor);
                break;
            }
        }
    }
    if (*(s32*)(rusa + 0x2ac) == 4) {
        if (*(u32*)(rusa + 0x230) & 0x4000) {
            *(f32*)(rusa + 0x39c) = lbl_8053FB00 * *(f32*)(rusa + 0x394);
        } else {
            *(f32*)(rusa + 0x39c) = lbl_8053FB00 * *(f32*)(rusa + 0x390);
        }
        *(f32*)(rusa + 0x39c) -= lbl_8053FB00;
        if (*(f32*)(rusa + 0x39c) < 0.1f) {
            *(f32*)(rusa + 0x39c) = 0.1f;
        }
        *(f32*)(rusa + 0x3a0) = lbl_8053FB00 * *(f32*)(rusa + 0x394) + lbl_8053FB00;
    } else {
        *(f32*)(rusa + 0x39c) = lbl_8053FB00 * *(f32*)(rusa + 0x394);
        *(f32*)(rusa + 0x3a0) = 0.0f;
    }
    RusaRegistry_Register(fn_80212AC0(), *(s32*)(rusa + 0x198));
    if (Rusa_IsActive(rusa)) {
        f32 scale, extent, range;
        range = *(f32*)(rusa + 0x3a8);
        extent = *(f32*)(rusa + 0x398);
        scale = *(f32*)(rusa + 0x54);
        char* registry = fn_801902C0();
        s32 entryCount = *(s32*)(registry + 0x4a8);
        if (entryCount < 10) {
            f32* entry = (f32*)(registry + entryCount * 0x24 + 0x340);
            entry[0] = *(f32*)(rusa + 0xc);
            entry[1] = *(f32*)(rusa + 0x10);
            entry[2] = *(f32*)(rusa + 0x14);
            entry[3] = scale;
            entry[4] = extent;
            entry[5] = range;
            *(s32*)(registry + 0x4a8) = *(s32*)(registry + 0x4a8) + 1;
        }
    }
}

extern "C" void* fn_80212760(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        char* p = (char*)this_;
        *(void**)p = lbl_804A6270;
        void* registry = RusaRegistry_GetOrInit();
        RusaRegistry_Unregister(registry, *(s32*)(p + 0x198));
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
            dtor_80084580(this_);
        }
    }
    return this_;
}

extern "C" char* fn_80212800(char* p) {
    fn_801D0F40(p);
    *(void**)p = lbl_804A6270;
    *(s32*)(p + 0x2a8) = 0;
    *(s32*)(p + 0x2ac) = 0;
    *(s32*)(p + 0x2b0) = 0;
    *(s32*)(p + 0x2b4) = 0;
    *(s32*)(p + 0x2b8) = 0;
    *(u8*)(p + 0x2bc) = 0;
    *(s32*)(p + 0x388) = -1;
    *(s32*)(p + 0x38c) = -1;
    *(f32*)(p + 0x390) = 0.0f;
    *(f32*)(p + 0x394) = 0.0f;
    *(f32*)(p + 0x398) = 0.0f;
    *(f32*)(p + 0x39c) = 0.0f;
    *(f32*)(p + 0x3a0) = 0.0f;
    *(f32*)(p + 0x3a4) = 0.0f;
    *(f32*)(p + 0x3a8) = sRusaMoveSpeed;
    *(s32*)(p + 0x3ac) = -1;
    *(u8*)(p + 0x3b0) = 0;
    *(u8*)(p + 0x2c2) = 0;
    *(u8*)(p + 0x2c3) = 0;
    *(u8*)(p + 0x2c1) = 0;
    return p;
}

#include "JSystem/JAudio/JASFakeMatchFSA.h"
