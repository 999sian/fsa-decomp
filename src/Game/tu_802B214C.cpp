#include "JSystem/JGeometry/Vec.h"
#define Vec ActorVec
#include "Game/Actor.h"
#undef Vec
#include "Game/ItemBase.h"
#include "Game/SinitPoolChain.h"

extern "C" s32 lbl_805409D0[2];
extern "C" const f32 lbl_805409EC;
extern "C" const f32 lbl_805409F0;
extern "C" const f32 lbl_805409F4;
extern "C" const f32 lbl_805409F8;
extern "C" const f32 lbl_805409FC;
extern "C" const f32 lbl_80540A00;
extern "C" const f32 lbl_80540A04;
extern "C" const f32 lbl_80540A08;
extern "C" u8 sincosTable___5JMath[];
extern "C" void ApproachClamped(void* p, f32 target, f32 a, f32 b);
extern "C" u8 Actor_HitOverlappingPlayers(Actor* a, s32 b, s32 c, s32 d);

struct Color4 {
    Color4(u8 r_, u8 g_, u8 b_, u8 a_) { r = r_; g = g_; b = b_; a = a_; }
    u8 r, g, b, a;
};


struct Tu802BVirtual {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10();
    virtual u8 check(); virtual s32 getState();
};

struct VecOp : Vec {
    VecOp& operator+=(const Vec& o)
    {
        x += o.x;
        y += o.y;
        z += o.z;
        return *this;
    }
};

/* SkulActor::mMoveType */
enum SkulMoveType {
    SKUL_MOVE_CIRCLE = 0, /* circles around mHomePos */
    SKUL_MOVE_BOUNCE = 1, /* flies diagonally and bounces off walls */
    SKUL_MOVE_WALL = 2    /* flies to a wall, then follows it */
};

/* Actor 'SKUL': an enemy that circles, bounces or follows walls. */
struct SkulActor {
    /* 0x000 */ u8 _pad0[0xC];
    /* 0x00C */ JGeometry::TVec3<f32> mPos;
    /* 0x018 */ u8 _pad18[0x3C - 0x18];
    /* 0x03C */ JGeometry::TVec3<f32> mVel;
    /* 0x048 */ u8 _pad48[0x230 - 0x48];
    /* 0x230 */ s32 mOnWall;                      /* SKUL_MOVE_WALL: 1 once it has reached a wall */
    /* 0x234 */ JGeometry::TVec3<f32> mHomePos;
    /* 0x240 */ s32 mMoveType;                    /* SkulMoveType */
    /* 0x244 */ s32 mAngle;                       /* SKUL_MOVE_CIRCLE */
    /* 0x248 */ s32 mDirection;                   /* from the actor's parameters, meaning depends on mMoveType */
    /* 0x24C */ s32 mReverse;                     /* SKUL_MOVE_WALL: 1 = the other way along the wall */
    /* 0x250 */ s32 mFrameTimer;
    /* 0x254 */ s32 mTurnCooldown;
    /* 0x258 */ s32 mFrame;                       /* 0-4 */
    /* 0x25C */ s32 mVisible;
    /* 0x260 */ JGeometry::TVec3<f32> mTargetVel;
    /* 0x26C */ f32 mAcceleration;
    /* 0x270 */ JGeometry::TVec3<f32> mWallDir;   /* unit vector towards the wall it follows */
    /* 0x27C */ u8 mBoxedIn;                      /* cleared by fn_802B21AC when it finds a free spot */
};

extern "C" char lbl_804A8588[];
extern "C" const f32 lbl_805409D8; /* 1.0f */
extern "C" const f32 lbl_805409DC; /* 0.0f */
extern "C" const f32 lbl_805409E0; /* -1.0f */
extern "C" const f32 lbl_805409E4; /* 3.0f */
extern "C" void __dt__5ActorFv(Actor*, s32);
extern "C" Actor* fn_802B214C(Actor* param_1, s16 param_2)
{
    if (param_1 != 0) {
        *(void**)param_1 = lbl_804A8588;
        __dt__5ActorFv(param_1, 0);
        if (param_2 > 0) {
            operator delete(param_1);
        }
    }
    return param_1;
}

extern "C" u8 fn_802B21AC(Actor* param_1, int param_2, f32* param_3)
{
    int ret = param_1->Actor::v17(param_2, param_3);
    if ((u8)ret == 0) {
        *((u8*)param_1 + 0x27c) = 0;
    }
    return (u8)ret;
}

extern "C" u8 Actor_ResolveTerrainCollision(Actor* a, Vec* out, u32 c);
/* Moves a skull one step along the wall it follows. mWallDir always points at the wall: it turns at an inner
   corner (wall ahead) and at an outer corner (the wall ended), and stays where it was if it is boxed in. */
extern "C" void fn_802B21EC(Actor* actor)
{
    SkulActor* self = (SkulActor*)actor;
    JGeometry::TVec3<f32>* pos = &self->mPos;
    JGeometry::TVec3<f32>* vel = &self->mVel;
    JGeometry::TVec3<f32>* wallDir = &self->mWallDir;
    JGeometry::TVec3<f32> aheadNormal;
    JGeometry::TVec3<f32> wallNormal;
    u8 hitAhead, hitWall, hitAround;
    aheadNormal.zero();
    wallNormal.zero();
    f32 cornerSteps;
    f32 turn = lbl_805409D8;
    JGeometry::TVec3<f32> startPos(*pos);
    JGeometry::TVec3<f32> startVel(*vel);
    JGeometry::TVec3<f32> startWallDir(*wallDir);

    self->mBoxedIn = 0;
    *pos += *vel;
    hitAhead = Actor_ResolveTerrainCollision(actor, &aheadNormal, 0);
    if (lbl_805409DC != wallDir->x) {
        self->mBoxedIn = 1;
        *pos += *wallDir;
        hitWall = Actor_ResolveTerrainCollision(actor, &wallNormal, 0);
        if (hitAhead == 1 && lbl_805409DC != aheadNormal.y) {
            if (wallDir->x > lbl_805409DC) {
                if (!(vel->y > lbl_805409DC)) {
                    turn = lbl_805409E0;
                }
            } else {
                if (vel->y > lbl_805409DC) {
                    turn = lbl_805409E0;
                }
            }
            cornerSteps = lbl_805409E4;
            vel->x = -vel->y * turn;
            wallDir->y = wallDir->x * turn;
            vel->y = lbl_805409DC;
            wallDir->x = lbl_805409DC;
        } else if (!hitWall || lbl_805409DC == wallNormal.x) {
            if (wallDir->x > lbl_805409DC) {
                if (vel->y > lbl_805409DC) {
                    turn = lbl_805409E0;
                }
            } else {
                if (!(vel->y > lbl_805409DC)) {
                    turn = lbl_805409E0;
                }
            }
            cornerSteps = lbl_805409E4;
            vel->x = -vel->y * turn;
            wallDir->y = wallDir->x * turn;
            vel->y = lbl_805409DC;
            wallDir->x = lbl_805409DC;
            JGeometry::TVec3<f32> cornerPos(*pos);
            JGeometry::TVec3<f32> step(*vel);
            step *= cornerSteps;
            step += *wallDir;
            *pos += step;
            hitAround = Actor_ResolveTerrainCollision(actor, 0, 0);
            if (!hitAround) {
                *pos = startPos;
                *vel = startVel;
                *wallDir = startWallDir;
                *pos += *vel;
            } else {
                *pos = cornerPos;
            }
        }
    } else if (lbl_805409DC != wallDir->y) {
        self->mBoxedIn = 1;
        *pos += *wallDir;
        hitWall = Actor_ResolveTerrainCollision(actor, &wallNormal, 0);
        if (hitAhead == 1 && lbl_805409DC != aheadNormal.x) {
            if (wallDir->y > lbl_805409DC) {
                if (!(vel->x > lbl_805409DC)) {
                    turn = lbl_805409E0;
                }
            } else {
                if (vel->x > lbl_805409DC) {
                    turn = lbl_805409E0;
                }
            }
            cornerSteps = lbl_805409E4;
            vel->y = -vel->x * turn;
            wallDir->x = wallDir->y * turn;
            vel->x = lbl_805409DC;
            wallDir->y = lbl_805409DC;
        } else if (!hitWall || lbl_805409DC == wallNormal.y) {
            if (wallDir->y > lbl_805409DC) {
                if (vel->x > lbl_805409DC) {
                    turn = lbl_805409E0;
                }
            } else {
                if (!(vel->x > lbl_805409DC)) {
                    turn = lbl_805409E0;
                }
            }
            cornerSteps = lbl_805409E4;
            vel->y = -vel->x * turn;
            wallDir->x = wallDir->y * turn;
            vel->x = lbl_805409DC;
            wallDir->y = lbl_805409DC;
            JGeometry::TVec3<f32> cornerPos(*pos);
            JGeometry::TVec3<f32> step(*vel);
            step *= cornerSteps;
            step += *wallDir;
            *pos += step;
            hitAround = Actor_ResolveTerrainCollision(actor, 0, 0);
            if (!hitAround) {
                *pos = startPos;
                *vel = startVel;
                *wallDir = startWallDir;
                *pos += *vel;
            } else {
                *pos = cornerPos;
            }
        }
    }
    if (self->mBoxedIn == 1) {
        *pos = startPos;
        *vel = startVel;
        *wallDir = startWallDir;
    }
}

extern "C" char lbl_8046CA80[];
extern "C" const f32 lbl_805409D8;
extern "C" f32 lbl_805409E8;
extern "C" u8* gGraphicsMgr;
extern "C" void Actor_DrawSprite(Actor* a, const char* tbl, s32 id, void* rec, s32 p5, f32 f1, f32 f2);
extern "C" void LightRenderer_DrawShadow(void* mgr, u32 id, void* pos, Color4 col, f32 radius);
extern "C" void Actor_SyncSpriteToGba(u32 callerID, u32 ownerID, void* pos, s32 effectRef, s32 flag, s32 mode, s32 targetPlayerIdx, s32 kind, s32 stackArg9, s32 stackArg10);
extern "C" void fn_802B2728(Actor* param_1)
{
    if (*(s32*)((u8*)param_1 + 0x25c) != 0) {
        DrawRec rec;
        DrawRec* recp = &rec;
        rec.b1d = 0;
        Actor_DrawSprite(param_1, lbl_8046CA80, *(s32*)((u8*)param_1 + 0x258) + 0x78, NULL, 1, lbl_805409D8, lbl_805409D8);
        u32 room = param_1->field_04;
        Color4 c(0, 0, 0, 0x80);
        LightRenderer_DrawShadow(*(void**)(gGraphicsMgr + 0x2c), room, &param_1->field_0C, c, lbl_805409E8);
        Actor_SyncSpriteToGba(*(u32*)((u8*)param_1 + 0x198), param_1->field_04, &param_1->field_0C, *(s32*)((u8*)param_1 + 0x258) + 0x78, 0, 2, -1, 0, 0, 0);
    }
}

#pragma opt_propagation on
extern "C" void fn_802B28E4(Actor* param_1)
{
    u8* p = (u8*)param_1;
    JGeometry::TVec3<f32>* pos = (JGeometry::TVec3<f32>*)(p + 0xc);
    JGeometry::TVec3<f32>* vel = (JGeometry::TVec3<f32>*)(p + 0x3c);
    JGeometry::TVec3<f32> hit;
    s32 r;
    s32 cnt;

    *(s32*)(p+0x250) -= 1;
    if (*(s32*)(p+0x250) == 0) {
        if (*(s32*)(p+0x240) == 2) {
            s32 st=*(s32*)(p+0x248);
            if (((st==0 || st==3) && *(s32*)(p+0x24c)==0) ||
                ((st==1 || st==2) && *(s32*)(p+0x24c)==1)) {
                *(s32*)(p+0x258) -= 1;
                if (*(s32*)(p+0x258)<0) *(s32*)(p+0x258)=4;
                goto timerReset;
            }
        }
        *(s32*)(p+0x258) += 1;
        if (*(s32*)(p+0x258)>=5) *(s32*)(p+0x258)=0;
timerReset:
        *(s32*)(p+0x250)=4;
    }

    switch (*(s32*)(p + 0x240)) {
    case 0:
        *(s32*)(p + 0x244) += lbl_805409D0[*(s32*)(p + 0x248)];
        *(f32*)(p + 0xc) = lbl_805409EC * *(f32*)(sincosTable___5JMath + (((u16)*(s32*)(p + 0x244) >> 2) & 0x3ff8)) + *(f32*)(p + 0x234);
        *(f32*)(p + 0x10) = lbl_805409EC * *(f32*)(sincosTable___5JMath + (((u16)*(s32*)(p + 0x244) >> 2) & 0x3ff8) + 4) + *(f32*)(p + 0x238);
        *(s32*)(p + 0x25c) = 0;
        r = ((Tu802BVirtual*)param_1)->getState();
        if (r >= 6) {
            p[0x11c] = 0;
        } else {
            r = ((Tu802BVirtual*)param_1)->getState();
            if (r >= 3) {
                *(s32*)(p + 0x25c) = 1;
            }
            r = ((Tu802BVirtual*)param_1)->getState();
            if (r == 3 && (*(u32*)(p + 0x90) & 0xf) == 0) {
                *(s32*)(p + 0x25c) = 0;
            }
        }
        if (*(s32*)(p + 0x254) == 0) {
        if (*(s32*)(p + 0x25c) != 0) {
            *(f32*)(p + 0x60) = lbl_805409F0;
            *(f32*)(p + 0x64) = lbl_805409F0;
            *(f32*)(p + 0x68) = lbl_805409F4;
            *(f32*)(p + 0x6c) = lbl_805409F4;
            if (Actor_HitOverlappingPlayers(param_1, *(s32*)(p + 0x114), -1, 1)) {
                *(s32*)(p + 0x248) ^= 1;
                *(s32*)(p + 0x254) = 0x28;
            }
        }
        } else { *(s32*)(p+0x254)-=1; }
        break;
    case 1:
        ApproachClamped(p + 0x3c, *(f32*)(p + 0x260), lbl_805409F8, *(f32*)(p + 0x26c));
        ApproachClamped(p + 0x40, *(f32*)(p + 0x264), lbl_805409F8, *(f32*)(p + 0x26c));
        ApproachClamped(p + 0x26c, lbl_805409D8, lbl_805409FC, lbl_805409FC);
        *pos += *vel;
        if (Actor_ResolveTerrainCollision(param_1, &hit, 0)) {
            if (hit.x != lbl_805409DC) {
                if (hit.x >= lbl_805409DC) { *(f32*)(p+0x260)=lbl_805409D8; } else { *(f32*)(p+0x260)=lbl_805409E0; }
            }
            if (hit.y != lbl_805409DC) {
                if (hit.y >= lbl_805409DC) { *(f32*)(p+0x264)=lbl_805409D8; } else { *(f32*)(p+0x264)=lbl_805409E0; }
            }
        }
        if (Actor_HitOverlappingPlayers(param_1, *(s32*)(p + 0x114), -1, 1)) {
            if (*(f32*)(p + 0x260) >= lbl_805409DC) { *(f32*)(p+0x260)=lbl_805409E0; } else { *(f32*)(p+0x260)=lbl_805409D8; }
            if (*(f32*)(p + 0x264) >= lbl_805409DC) { *(f32*)(p+0x264)=lbl_805409E0; } else { *(f32*)(p+0x264)=lbl_805409D8; }
        }
        break;
    case 2: {
        JGeometry::TVec3<f32>* desired=(JGeometry::TVec3<f32>*)(p+0x260);
        if (((Tu802BVirtual*)param_1)->check() == 1) {
            desired->zero();
            *desired += *vel;
            ((JGeometry::TVec3<f32>*)(p+0x270))->normalize();
            *(JGeometry::TVec3<f32>*)(p+0x270) *= lbl_805409E0;
            ((JGeometry::TVec3<f32>*)(p+0x270))->z=lbl_805409DC;
            *desired += *(JGeometry::TVec3<f32>*)(p+0x270);
            *(f32*)(p+0x26c)=lbl_80540A08;
            *(s32*)(p+0x240)=1;
        } else {
            switch (*(s32*)(p+0x230)) {
            case 0:
                *pos += *vel;
                if (Actor_ResolveTerrainCollision(param_1, (JGeometry::TVec3<f32>*)(p+0x270), 0)==1) {
                    *(s32*)(p+0x230)=1;
                    ((JGeometry::TVec3<f32>*)(p+0x270))->normalize();
                    *(JGeometry::TVec3<f32>*)(p+0x270) *= lbl_805409E0;
                    ((JGeometry::TVec3<f32>*)(p+0x270))->z=lbl_805409DC;
                    vel->x=vel->y=vel->z=lbl_805409DC;
                    f32 sign=lbl_805409D8;
                    if (*(s32*)(p+0x24c)==1) sign=lbl_805409E0;
                    switch (*(s32*)(p+0x248)) {
                    case 0: case 1: vel->y=sign; break;
                    case 2: case 3: vel->x=sign; break;
                    }
                }
                break;
            case 1:
                fn_802B21EC(param_1);
                Actor_HitOverlappingPlayers(param_1, *(s32*)(p+0x114), -1, 1);
                break;
            }
        }
        break;
    }
    }
}
#pragma opt_propagation reset
extern "C" f32 lbl_80540A0C;
extern "C" f32 lbl_80540A10;
extern "C" f32 lbl_80540A14;
extern "C" const f32 lbl_80540A08;
extern "C" const f32 lbl_805409DC;
extern "C" const f32 lbl_805409E0;
extern "C" const f32 lbl_805409F0;
extern "C" const f32 lbl_805409F4;
extern "C" f32 lbl_805409C8;
extern "C" void fn_802B2F44(Actor* param_1)
{
    u8* p = (u8*)param_1;
    static const f32 tbl[] = {1.0f, -1.0f};

    *(f32*)(p + 0x60) = -7.0f;
    *(f32*)(p + 0x64) = -7.0f;
    *(f32*)(p + 0x68) = 7.0f;
    *(f32*)(p + 0x6c) = 7.0f;
    *(f32*)(p + 0x80) = -7.0f;
    *(f32*)(p + 0x84) = -7.0f;
    *(f32*)(p + 0x88) = 7.0f;
    *(f32*)(p + 0x8c) = 7.0f;
    *(f32*)(p + 0x10) += 12.0f;
    *(f32*)(p + 0x234) = *(f32*)(p + 0xc);
    *(f32*)(p + 0x238) = *(f32*)(p + 0x10);
    *(f32*)(p + 0x23c) = *(f32*)(p + 0x14);
    *(s32*)(p + 0x250) = 4;
    *(s32*)(p + 0x254) = 0;
    *(s32*)(p + 0x258) = 0;
    *(u32*)(p + 0x248) = *(u32*)(p + 0x90) & 0x7f;
    *(u32*)(p + 0x24c) = (*(u32*)(p + 0x90) >> 12) & 0x1f;
    *(u32*)(p + 0x240) = (*(u32*)(p + 0x90) >> 7) & 0x1f;
    if (*(s32*)(p + 0x240) == 0) {
        *(s32*)(p + 0x25c) = 0;
    } else {
        *(s32*)(p + 0x25c) = 1;
    }
    *(f32*)(p + 0x278) = 0.0f;
    *(f32*)(p + 0x274) = 0.0f;
    *(f32*)(p + 0x270) = 0.0f;
    *(u8*)(p + 0x27c) = 1;
    if (*(s32*)(p + 0x240) == 1) {
        *(f32*)(p + 0x260) = tbl[*(s32*)(p + 0x248)];
        *(f32*)(p + 0x264) = 1.0f;
        *(f32*)(p + 0x26c) = 0.75f;
    } else if (*(s32*)(p + 0x240) == 2) {
        *(f32*)(p + 0x60) = -7.0f;
        *(f32*)(p + 0x64) = -7.0f;
        *(f32*)(p + 0x68) = 7.0f;
        *(f32*)(p + 0x6c) = 7.0f;
        *(f32*)(p + 0x80) = -6.0f;
        *(f32*)(p + 0x84) = -6.0f;
        *(f32*)(p + 0x88) = 6.0f;
        *(f32*)(p + 0x8c) = 6.0f;
        switch (*(s32*)(p + 0x248)) {
        case 0:
            *(JGeometry::TVec3f*)(p + 0x3c) = JGeometry::TVec3f(1.0f, 0.0f, 0.0f);
            break;
        case 1:
            *(JGeometry::TVec3f*)(p + 0x3c) = JGeometry::TVec3f(-1.0f, 0.0f, 0.0f);
            break;
        case 2:
            *(JGeometry::TVec3f*)(p + 0x3c) = JGeometry::TVec3f(0.0f, 1.0f, 0.0f);
            break;
        case 3:
            *(JGeometry::TVec3f*)(p + 0x3c) = JGeometry::TVec3f(0.0f, -1.0f, 0.0f);
            break;
        }
    }
    *(s32*)(p + 0x230) = 0;
}

void __sinit_tu_802B214C_cpp(void) {
}

