#define GAME_ACTOR_USE_SDK_VEC
#include "Game/Actor.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JMath/JMath.h"
#define I7(p,o) (*(s32*)((char*)(p)+(o)))
#define F7(p,o) (*(f32*)((char*)(p)+(o)))
#define B7(p,o) (*(u8*)((char*)(p)+(o)))
#define H7(p,o) (*(u16*)((char*)(p)+(o)))
#define V7(p,o) (*(JGeometry::TVec3<f32>*)((char*)(p)+(o)))
#include "Game/ItemBase.h"

extern "C" const f32 lbl_80542358;
struct Tu80343Random {
    u32 seed;
    f32 get_ufloat_1() {
        union {
            f32 f;
            u32 s;
        } out;
        seed = seed * 0x19660d + 0x3c6ef35f;
        out.s = (seed >> 9) | 0x3f800000;
        return out.f - lbl_80542358;
    }
};
struct Tu80343Game {
    u8 pad[0xb4];
    Tu80343Random rnd;
};
extern Tu80343Game* lbl_8053AAF8;

struct Tu80343Vec3 {
    f32 x, y, z;
};


extern "C" char __vt__4BEEE[];
extern "C" void __dt__5ActorFv(Actor*, s32);
extern "C" void* GetActorPool(void);
extern "C" s32 Actor_Spawn(void* mgr, u32 kind, s32 room, void* pos, s32 n);
extern "C" void v07__5ActorFv(void* this_);
extern "C" Actor* fn_80343A70(Actor* p, s16 n) {
    if (p) {
        *(void**)p = __vt__4BEEE;
        __dt__5ActorFv(p, 0);
        if (n > 0) operator delete(p);
    }
    return p;
}

extern "C" void fn_80343AD0(char* this_) {
    u32 n;
    s32 t = *(s32*)(this_ + 0x274);
    if (t == 1) {
        n = 3;
    } else if (t == 2) {
        n = 1;
    }
    Actor_Spawn(GetActorPool(), 'RUPY', *(s32*)(this_ + 4), this_ + 0xc, n | 0x261e00);
    v07__5ActorFv(this_);
}

extern "C" const f32 lbl_80542350;
extern "C" const f32 lbl_80542354;
extern "C" const f32 lbl_80542358;
extern "C" char lbl_80471FE0[];
extern "C" void Actor_DrawSprite(void* this_, const char* tbl, s32 id, DrawRec* rec, s32 p5, f32 a, f32 b);
extern "C" void fn_80343B48(char* this_) {
    DrawRec rec;
    rec.b1d = -1;
    rec.b1c = 1;
    if (I7(this_, 0x274) == 2) {
        rec.b20 = 0;
    }
    if (I7(this_, 0x230) != 0) {
        for (s32 i = 0; i < 7; i++) {
            if (i > 0) {
                V7(this_, 0xc) = V7(this_ + i * 12, 0x2a4) + V7(this_, 0x2a4);
            }
            if (F7(this_, 0x14) <= 0.0f) {
                F7(this_, 0x14) = lbl_80542354;
            }
            Actor_DrawSprite(this_, lbl_80471FE0, 0x1cc + I7(this_, 0x240) + I7(this_, 0x254), &rec, 1, 1.0f, 1.0f);
        }
        V7(this_, 0xc) = V7(this_, 0x2a4);
        if (I7(this_, 0x274) == 2 && F7(this_, 0x14) <= 0.0f) {
            F7(this_, 0x14) = lbl_80542354;
        }
    }
}

extern "C" s32 fn_801F3D94(void*,s32);
extern "C" s32 fn_801F2718(void*,u32);
extern "C" void* ActorPool_GetByHandle(void*,s32);
extern "C" void fn_801F37AC(void*,u32,void*,s32,s32,s32);
extern "C" s32 fn_801F82CC(void*,void*,u8,f32);
extern "C" s32 fn_801F285C(void*,s32,s32,s32,s32);
extern "C" void* GetPlayerPosition(s32);
extern "C" s32 Actor_PlaySound(void*,u32,s32);
extern "C" void ApproachClamped(f32*,f32,f32,f32);
extern "C" void fn_801F714C(u16*,u16,s32,s32);
extern "C" u8 fn_801F2B7C(void*,s32,s32,s32);
extern "C" u8 fn_8023A51C(s32);
extern "C" const f32 lbl_8054235C,lbl_80542360,lbl_80542364,lbl_80542368,lbl_8054236C,lbl_80542370,lbl_80542374;
extern "C" const f32 lbl_80542378,lbl_8054237C,lbl_80542380,lbl_80542384,lbl_80542388;
extern "C" u8 fn_801F6758(void*,f32,s32);
extern "C" void Actor_FindNearestPlayer(void*,s32,s32,s32,s32,s32*,s32,s32);

/* A swarm: segment 0 is the hive's centre, segments 1..6 are offsets from it. */
struct BEEE : public Actor {
    enum { SEGMENT_NUM = 7 };

    /* 0x230 */ s32 mState;
    /* 0x234 */ u8 field_234;
    /* 0x238 */ s32 mTimer;
    /* 0x23C */ s32 mAnimTimer;
    /* 0x240 */ s32 mAnimFrame;
    /* 0x244 */ s32 mTargetPlayer;
    /* 0x248 */ s32 mTargetBomb;
    /* 0x24C */ s32 mTouchedPlayer;
    /* 0x250 */ s32 mBounceCount;
    /* 0x254 */ s32 mFacing[SEGMENT_NUM];
    /* 0x270 */ s32 mType;
    /* 0x274 */ s32 mDefeatedBy;
    /* 0x278 */ f32 mSpeed[SEGMENT_NUM];
    /* 0x294 */ u16 mAngle[SEGMENT_NUM];
    /* 0x2A2 */ u16 mTargetAngle;
    /* 0x2A4 */ JGeometry::TVec3<f32> mSegPos[SEGMENT_NUM];
    /* 0x2F8 */ JGeometry::TVec3<f32> mSegVel[SEGMENT_NUM];
    /* 0x34C */ JGeometry::TVec3<f32> mSegTargetVel[SEGMENT_NUM];

    inline void scatter();
    inline void steer();
    inline s32 findNearestBomb();
};

struct Tu80343Pool {
    u8 pad[8];
    Actor* actors[0x400];
    s32 count;
};

static inline s32 findNearestBomb(Actor* p, s32 i) {
    f32 closest = 1024.0f;
    s32 id = -1;
    s32 count = ((Tu80343Pool*)GetActorPool())->count;
    for (i = 0; i < count; i++) {
        Actor* obj = ((Tu80343Pool*)GetActorPool())->actors[i];
        if (obj && obj->mActorId == 'HBMB' && obj->field_11C == 1 && obj->field_90 != 1 && obj->field_90 != 2
            && obj->field_90 != 4) {
            f32 distance = PSVECDistance(&p->mPos, &obj->mPos);
            if (distance < closest) {
                id = obj->field_198;
                closest = distance;
            }
        }
    }
    return id;
}
inline s32 BEEE::findNearestBomb() {
    Actor* obj;
    s32 count;
    s32 id;
    s32 i;
    f32 closest = 1024.0f;
    id = -1;
    count = ((Tu80343Pool*)GetActorPool())->count;
    for (i = 0; i < count; i++) {
        obj = ((Tu80343Pool*)GetActorPool())->actors[i];
        if (obj && obj->mActorId == 'HBMB' && obj->field_11C == 1 && obj->field_90 != 1 && obj->field_90 != 2
            && obj->field_90 != 4) {
            f32 distance = PSVECDistance(&mPos, &obj->mPos);
            if (distance < closest) {
                id = obj->field_198;
                closest = distance;
            }
        }
    }
    return id;
}
static inline f32 distanceTo(const Actor* a, const Actor* b) { return PSVECDistance(&a->mPos, &b->mPos); }
static inline s32 findNearestBomb3(Actor* p) {
    Actor* obj;
    s32 count;
    s32 id;
    s32 i;
    f32 closest = 1024.0f;
    id = -1;
    count = ((Tu80343Pool*)GetActorPool())->count;
    for (i = 0; i < count; i++) {
        obj = ((Tu80343Pool*)GetActorPool())->actors[i];
        if (obj && obj->mActorId == 'HBMB' && obj->field_11C == 1 && obj->field_90 != 1 && obj->field_90 != 2
            && obj->field_90 != 4) {
            f32 distance = distanceTo(p, obj);
            if (distance < closest) {
                id = obj->field_198;
                closest = distance;
            }
        }
    }
    return id;
}
static inline s32 findNearestBomb4(const Vec* pos) {
    Actor* obj;
    s32 count;
    s32 id;
    s32 i;
    f32 closest = 1024.0f;
    id = -1;
    count = ((Tu80343Pool*)GetActorPool())->count;
    for (i = 0; i < count; i++) {
        obj = ((Tu80343Pool*)GetActorPool())->actors[i];
        if (obj && obj->mActorId == 'HBMB' && obj->field_11C == 1 && obj->field_90 != 1 && obj->field_90 != 2
            && obj->field_90 != 4) {
            f32 distance = PSVECDistance(pos, &obj->mPos);
            if (distance < closest) {
                id = obj->field_198;
                closest = distance;
            }
        }
    }
    return id;
}
static inline f32 square(f32 v) { return v * v; }
static inline f32 squaredLength(f32 x, f32 y) { return square(x) + square(y); }
static inline s16 vecToAngle(f32 x, f32 y) {
    f32 angle = JMath::atanTable_.atan2_(x, y);
    angle *= 10430.378f;
    return angle;
}

inline void BEEE::scatter() {
    for (s32 i = 1; i < SEGMENT_NUM; i++) {
        mSegVel[i] = mSegVel[0];
        mAngle[i] = (i << 16) / 6;
        mSegVel[i].x += 3.0f * JMath::sincosTable_.sinShort(mAngle[i]);
        mSegVel[i].y += 3.0f * JMath::sincosTable_.cosShort(mAngle[i]);
    }
}

inline void BEEE::steer() {
    for (s32 i = 1; i < SEGMENT_NUM; i++) {
        if (mTimer % 10 == 0) {
            mAngle[i] = (s16)(65536.0f * lbl_8053AAF8->rnd.get_ufloat_1());
            f32 x, y;
            if (mState == 5 || (mTargetBomb >= 0 && mTargetPlayer < 0)) {
                x = -mSegPos[i].x;
                y = -mSegPos[i].y;
            } else {
                x = -mSegPos[i].x + 12.0f * JMath::sincosTable_.sinShort(mAngle[i]);
                y = -mSegPos[i].y + 12.0f * JMath::sincosTable_.cosShort(mAngle[i]);
            }
            mAngle[i] = vecToAngle(x, y);
        }
        mSegTargetVel[i].x = mSpeed[i] * JMath::sincosTable_.sinShort(mAngle[i]);
        mSegTargetVel[i].y = mSpeed[i] * JMath::sincosTable_.cosShort(mAngle[i]);
    }
}
extern "C" void fn_80343D90(BEEE* p) {
    JGeometry::TVec3<f32> delta;
    delta.x = delta.y = delta.z = 0.0f;
    if (p->mState != 0) {
        if (p->mState != 6 && p->mState != 1) {
            if (fn_801F3D94(p, 1) == 0) {
                bool hit = false;
                s32 id = fn_801F2718(p, 'HBMB');
                if (id >= 0) {
                    Actor* obj = (Actor*)ActorPool_GetByHandle(GetActorPool(), id);
                    if (obj && obj->field_94 != 0) {
                        JGeometry::TVec3<f32> pos = V7(p, 0xc);
                        pos -= V7(obj, 0x3c);
                        p->mDefeatedBy = 1;
                        hit = true;
                        fn_801F37AC(p, obj->field_118, &pos, 3, obj->field_168, obj->field_110);
                    }
                }
                if (!hit) {
                    id = fn_801F82CC(GetActorPool(), p, p->field_195, 32.0f);
                    if (id >= 0) {
                        Actor* obj = (Actor*)ActorPool_GetByHandle(GetActorPool(), id);
                        if (obj && (s32)obj->field_168 == 5) {
                            JGeometry::TVec3<f32> pos = V7(p, 0xc);
                            pos -= V7(obj, 0x3c);
                            p->mDefeatedBy = 2;
                            hit = true;
                            fn_801F37AC(p, obj->field_118, &pos, 3, obj->field_168, obj->field_110);
                        }
                    }
                }
                if (!hit) {
                    s32 player = fn_801F285C(p, 0, 0, 1, -1);
                    if (player >= 0) {
                        p->mTouchedPlayer = player;
                        p->mTimer = 10;
                        p->mHealth = 1;
                        delta.x = p->mSegPos[0].x - ((Vec*)GetPlayerPosition(p->mTouchedPlayer))->x;
                        delta.y = p->mSegPos[0].y - ((Vec*)GetPlayerPosition(p->mTouchedPlayer))->y;
                        p->mTargetAngle = vecToAngle(delta.x, delta.y);
                        p->mAngle[0] = p->mTargetAngle;
                        p->mSegTargetVel[0].x = 2.0f * JMath::sincosTable_.sinShort(p->mAngle[0]);
                        p->mSegTargetVel[0].y = 2.0f * JMath::sincosTable_.cosShort(p->mAngle[0]);
                        p->mSegVel[0] = p->mSegTargetVel[0];
                        p->mState = 4;
                    }
                }
            } else {
                p->mSegPos[0] = V7(p, 0xc);
                if ((s32)p->mHealth <= 0) {
                    Actor_PlaySound(p, 0x4007e, 0);
                    return;
                }
            }
        }
        Actor_PlaySound(p, 0x4007e, 0);
        ApproachClamped(&p->mSegVel[0].x, p->mSegTargetVel[0].x, 0.1f, 0.3f);
        ApproachClamped(&p->mSegVel[0].y, p->mSegTargetVel[0].y, 0.1f, 0.3f);
        p->mSegPos[0] += p->mSegVel[0];
        for (s32 i = 1; i < BEEE::SEGMENT_NUM; i++) {
            ApproachClamped(&p->mSegVel[i].x, p->mSegTargetVel[i].x, 0.1f, 0.3f);
            ApproachClamped(&p->mSegVel[i].y, p->mSegTargetVel[i].y, 0.1f, 0.3f);
            p->mSegPos[i] += p->mSegVel[i];
        }
        fn_801F714C(&p->mAngle[0], p->mTargetAngle, 4, 0x400);
        V7(p, 0xc) = p->mSegPos[0];
        if (p->mState != 4 && (u32)(p->mState - 5) > 1 && fn_801F2B7C(p, 1, -1, 1)) {
            p->mBounceCount++;
            if (p->mBounceCount >= 5) {
                lbl_8053AAF8->rnd.get_ufloat_1();
                p->mSegTargetVel[0].x = 2.0f * JMath::sincosTable_.sinShort(p->mTargetAngle);
                p->mSegTargetVel[0].y = 2.0f * JMath::sincosTable_.cosShort(p->mTargetAngle);
                for (s32 i = 1; i < BEEE::SEGMENT_NUM; i++) {
                    p->mSegTargetVel[i].x = 0.0f;
                    p->mSegTargetVel[i].y = 0.0f;
                }
                p->mState = 6;
                return;
            }
            p->mTimer = 120;
            p->mSegVel[0].x = p->mSegVel[0].y = p->mSegVel[0].z = 0.0f;
            p->mSegTargetVel[0].x = p->mSegTargetVel[0].y = p->mSegTargetVel[0].z = 0.0f;
            p->mTouchedPlayer = -1;
            p->mTargetPlayer = p->mTouchedPlayer;
            p->mState = 5;
        }
    }
    switch (p->mState) {
    case 0:
        switch (p->mType) {
        case 0:
            for (s32 i = 0; i < 4; i++) {
                if (fn_8023A51C(i)) {
                    delta.x = ((Vec*)GetPlayerPosition(i))->x - p->mPos.x;
                    delta.y = ((Vec*)GetPlayerPosition(i))->y - p->mPos.y;
                    if (!(squaredLength(delta.x, delta.y) > 6400.0f)) {
                        p->mTimer = 60;
                        p->scatter();
                        p->mState = 1;
                        return;
                    }
                }
            }
            break;
        case 1:
            for (s32 i = 0; i < 4; i++) {
                delta.x = ((Vec*)GetPlayerPosition(i))->x - p->mPos.x;
                delta.y = ((Vec*)GetPlayerPosition(i))->y - p->mPos.y;
                if (!(squaredLength(delta.x, delta.y) > 4096.0f)) {
                    p->mTimer = 120;
                    p->scatter();
                    p->mState = 1;
                    return;
                }
            }
            break;
        }
        break;
    case 1:
        if (p->mTimer <= 0) {
            p->mTimer = 30;
            p->mState = 2;
            return;
        }
        break;
    case 2:
    case 3:
        if (p->mTimer <= 0) {
            p->mTargetBomb = findNearestBomb(p, 0);
            s32 bomb = p->mTargetBomb;
            if (bomb >= 0) {
                Actor* obj = (Actor*)ActorPool_GetByHandle(GetActorPool(), bomb);
                if (obj) {
                    JGeometry::TVec3<f32> pos = V7(obj, 0xc);
                    delta.x = pos.x - p->mPos.x;
                    delta.y = pos.y - p->mPos.y;
                    p->steer();
                    if (PSVECMag(&delta) > 16.0f) {
                        p->mTargetAngle = vecToAngle(delta.x, delta.y);
                        p->mSegTargetVel[0].x = 2.0f * JMath::sincosTable_.sinShort(p->mAngle[0]);
                        p->mSegTargetVel[0].y = 2.0f * JMath::sincosTable_.cosShort(p->mAngle[0]);
                        p->mTimer = 5;
                    } else {
                        delta *= 0.125f;
                        p->mSegTargetVel[0] = delta;
                        p->mTimer = 10;
                    }
                    if (pos.x > p->mSegPos[0].x) {
                        p->mFacing[0] = 0;
                    } else {
                        p->mFacing[0] = 2;
                    }
                    for (s32 i = 1; i < BEEE::SEGMENT_NUM; i++) {
                        if (pos.x > p->mSegPos[i].x) {
                            p->mFacing[i] = 0;
                        } else {
                            p->mFacing[i] = 2;
                        }
                    }
                }
            } else {
                if (p->mState == 2) {
                    Actor_FindNearestPlayer(p, p->field_198, 0, 0, 0, &p->mTargetPlayer, 0, 0);
                } else {
                    Actor_FindNearestPlayer(p, p->field_198, 0, 0, 0, &p->mTargetPlayer, p->mTouchedPlayer, 2);
                }
                if (p->mTargetPlayer >= 0) {
                    delta.x = ((Vec*)GetPlayerPosition(p->mTargetPlayer))->x - p->mPos.x;
                    delta.y = ((Vec*)GetPlayerPosition(p->mTargetPlayer))->y - p->mPos.y;
                    p->mTargetAngle = vecToAngle(delta.x, delta.y);
                }
                p->steer();
            }
        }
        if (p->mTargetBomb < 0) {
            if (p->mTargetPlayer >= 0) {
                p->mSegTargetVel[0].x = 2.0f * JMath::sincosTable_.sinShort(p->mAngle[0]);
                p->mSegTargetVel[0].y = 2.0f * JMath::sincosTable_.cosShort(p->mAngle[0]);
                if (((Vec*)GetPlayerPosition(p->mTargetPlayer))->x > p->mSegPos[0].x) {
                    p->mFacing[0] = 0;
                } else {
                    p->mFacing[0] = 2;
                }
                for (s32 i = 1; i < BEEE::SEGMENT_NUM; i++) {
                    if (((Vec*)GetPlayerPosition(p->mTargetPlayer))->x > p->mSegPos[i].x) {
                        p->mFacing[i] = 0;
                    } else {
                        p->mFacing[i] = 2;
                    }
                }
            } else {
                p->mSegTargetVel[0].x = 0.0f;
                p->mSegTargetVel[0].y = 0.0f;
            }
            if (p->mState == 3 && p->mTargetPlayer != p->mTouchedPlayer) {
                p->mState = 2;
                p->mTimer = 1;
                p->mTouchedPlayer = -1;
                p->mTargetPlayer = p->mTouchedPlayer;
            }
        }
        if (p->mTimer <= 0) {
            p->mTimer = 10;
        }
        break;
    case 5:
        if (p->mTimer <= 0) {
            p->mTimer = 0;
            p->mState = 2;
            return;
        }
        p->steer();
        break;
    case 4:
        if (p->mTimer <= 0) {
            p->mTimer = 0;
            p->mState = 3;
            return;
        }
        p->steer();
        break;
    case 6:
        if (fn_801F6758(&p->mPos, 16.0f, p->mRoom)) {
            bool all = true;
            for (s32 i = 1; i < BEEE::SEGMENT_NUM; i++) {
                if (!fn_801F6758(&p->mSegPos[i], 16.0f, p->mRoom)) {
                    all = false;
                    break;
                }
            }
            if (all) {
                p->field_11C = 0;
            }
        }
        break;
    }
    p->mAnimTimer--;
    if (p->mAnimTimer <= 0) {
        p->mAnimFrame++;
        p->mAnimFrame &= 1;
        p->mAnimTimer = 2;
    }
    if (p->mTimer > 0) {
        p->mTimer--;
    }
}
extern "C" const f32 lbl_8054238C;
extern "C" const f32 lbl_80542390;
extern "C" const f32 lbl_80542394;
extern "C" const f32 lbl_80542398;
extern "C" void fn_803450AC(char* this_) {
    s32 n;
    char* a;
    char* b;
    char* c;

    I7(this_, 0x270) = I7(this_, 0x90) & 1;
    I7(this_, 0x108) = 1;
    a = this_;
    b = this_;
    c = this_;
    for (n = 7; n != 0; n--) {
        F7(a, 0x2a4) = F7(a, 0x2a8) = F7(a, 0x2ac) = lbl_80542350;
        F7(a, 0x2f8) = F7(a, 0x2fc) = F7(a, 0x300) = lbl_80542350;
        F7(a, 0x34c) = F7(a, 0x350) = F7(a, 0x354) = lbl_80542350;
        a += 0xc;
        F7(b, 0x278) = lbl_80542364 + lbl_8053AAF8->rnd.get_ufloat_1();
        I7(b, 0x254) = 0;
        b += 4;
        H7(c, 0x294) = 0;
        c += 2;
    }
    F7(this_, 0x278) = lbl_8054238C + lbl_80542390 * lbl_8053AAF8->rnd.get_ufloat_1();
    V7(this_, 0x2a4) = V7(this_, 0xc);
    I7(this_, 0x238) = 0;
    I7(this_, 0x23c) = 0;
    I7(this_, 0x240) = 0;
    I7(this_, 0x244) = -1;
    I7(this_, 0x24c) = -1;
    I7(this_, 0x250) = 0;
    H7(this_, 0x2a2) = 0;
    I7(this_, 0x248) = -1;
    I7(this_, 0x274) = 0;
    B7(this_, 0x234) = 0;
    F7(this_, 0x60) = lbl_80542394;
    F7(this_, 0x64) = lbl_80542394;
    F7(this_, 0x68) = lbl_80542398;
    F7(this_, 0x6c) = lbl_80542398;
    I7(this_, 0x230) = 0;
    B7(this_, 0x194) = 1;
}

#include "JSystem/JAudio/JASFakeMatchFSA.h"

