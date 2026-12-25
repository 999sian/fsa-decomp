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
};

struct Tu80343Pool {
    u8 pad[8];
    Actor* actors[0x400];
    s32 count;
};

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
#pragma opt_common_subs off
#pragma opt_loop_invariants off
#pragma opt_common_subs off
#pragma opt_loop_invariants off
extern "C" void fn_80343D90(char* p) {
    JGeometry::TVec3<f32> delta;
    delta.x=delta.y=delta.z=lbl_80542350;
    if(I7(p,0x230)==0) goto states;
    if(I7(p,0x230)!=6 && I7(p,0x230)!=1) {
        if(fn_801F3D94(p,1)==0) {
            bool hit=false;
            s32 id=fn_801F2718(p,0x48424d42);
            if(id>=0) {
                char* obj=(char*)ActorPool_GetByHandle(GetActorPool(),id);
                if(obj && H7(obj,0x94)!=0) {
                    JGeometry::TVec3<f32> pos=V7(p,0xc);
                    pos-=V7(obj,0x3c);
                    I7(p,0x274)=1;hit=true;
                    fn_801F37AC(p,I7(obj,0x118),&pos,3,I7(obj,0x168),I7(obj,0x110));
                }
            }
            if(!hit) {
                id=fn_801F82CC(GetActorPool(),p,B7(p,0x195),lbl_8054235C);
                if(id>=0) {
                    char* obj=(char*)ActorPool_GetByHandle(GetActorPool(),id);
                    if(obj && I7(obj,0x168)==5) {
                        JGeometry::TVec3<f32> pos=V7(p,0xc);
                        pos-=V7(obj,0x3c);
                        I7(p,0x274)=2;hit=true;
                        fn_801F37AC(p,I7(obj,0x118),&pos,3,I7(obj,0x168),I7(obj,0x110));
                    }
                }
            }
            if(!hit) {
                s32 player=fn_801F285C(p,0,0,1,-1);
                if(player>=0) {
                    I7(p,0x24c)=player;I7(p,0x238)=10;I7(p,0x108)=1;
                    delta.x=F7(p,0x2a4)-F7(GetPlayerPosition(I7(p,0x24c)),0);
                    delta.y=F7(p,0x2a8)-F7(GetPlayerPosition(I7(p,0x24c)),4);
                    {f32 angle=JMath::atanTable_.atan2_(delta.x,delta.y);H7(p,0x2a2)=(s16)(angle*lbl_80542360);}
                    H7(p,0x294)=H7(p,0x2a2);
                    F7(p,0x34c)=lbl_80542364*JMath::sincosTable_.sinShort(H7(p,0x294));
                    F7(p,0x350)=lbl_80542364*JMath::sincosTable_.cosShort(H7(p,0x294));
                    V7(p,0x2f8)=V7(p,0x34c);
                    I7(p,0x230)=4;
                }
            }
        } else {
            V7(p,0x2a4)=V7(p,0xc);
            if(I7(p,0x108)<=0) {Actor_PlaySound(p,0x4007e,0);return;}
        }
    }
    {
        Actor_PlaySound(p,0x4007e,0);
        ApproachClamped(&F7(p,0x2f8),F7(p,0x34c),lbl_80542354,lbl_80542368);
        ApproachClamped(&F7(p,0x2fc),F7(p,0x350),lbl_80542354,lbl_80542368);
        V7(p,0x2a4)+=V7(p,0x2f8);
        for(s32 i=1;i<7;i++) {
            char* segment=p+i*12;
            ApproachClamped(&F7(segment,0x2f8),F7(segment,0x34c),lbl_80542354,lbl_80542368);
            ApproachClamped(&F7(segment,0x2fc),F7(segment,0x350),lbl_80542354,lbl_80542368);
            V7(segment,0x2a4)+=V7(segment,0x2f8);
        }
        fn_801F714C(&H7(p,0x294),H7(p,0x2a2),4,0x400);
        V7(p,0xc)=V7(p,0x2a4);
        if(I7(p,0x230)!=4 && (u32)(I7(p,0x230)-5)>1 && fn_801F2B7C(p,1,-1,1)) {
            I7(p,0x250)++;
            if(I7(p,0x250)>=5) {
                lbl_8053AAF8->rnd.get_ufloat_1();
                F7(p,0x34c)=lbl_80542364*JMath::sincosTable_.sinShort(H7(p,0x2a2));
                F7(p,0x350)=lbl_80542364*JMath::sincosTable_.cosShort(H7(p,0x2a2));
                for(s32 i=1;i<7;i++){F7(p,0x34c+i*12)=lbl_80542350;F7(p,0x350+i*12)=lbl_80542350;}
                I7(p,0x230)=6;return;
            } else {
                I7(p,0x238)=120;
                F7(p,0x2f8)=F7(p,0x2fc)=F7(p,0x300)=lbl_80542350;
                F7(p,0x34c)=F7(p,0x350)=F7(p,0x354)=lbl_80542350;
                I7(p,0x24c)=-1;I7(p,0x244)=I7(p,0x24c);I7(p,0x230)=5;
            }
        }
    }
states:
    switch(I7(p,0x230)) {
    case 0:
        switch(I7(p,0x270)) {
        case 0:
            for(s32 i=0;i<4;i++) {
                if(fn_8023A51C(i)) {
                    delta.x=F7(GetPlayerPosition(i),0)-F7(p,0xc);
                    f32 dy=delta.y=F7(GetPlayerPosition(i),4)-F7(p,0x10);
                    f32 xx=delta.x*delta.x;f32 yy=dy*dy;
                    if(!(xx+yy>lbl_8054236C)) {
                        I7(p,0x238)=60;
                        {
                            int j;
                            char* segment=p+12;char* angles=p+2;
                            for(j=1;j<7;j++) {
                                V7(segment,0x2f8)=V7(p,0x2f8);
                                H7(angles,0x294)=(j<<16)/6;
                                F7(segment,0x2f8)+=lbl_80542370*JMath::sincosTable_.sinShort(H7(angles,0x294));
                                F7(segment,0x2fc)+=lbl_80542370*JMath::sincosTable_.cosShort(H7(angles,0x294));
                                segment+=12;angles+=2;
                            }
                        }
                        I7(p,0x230)=1;return;
                    }
                }
            } break;
        case 1:
            for(s32 i=0;i<4;i++) {
                delta.x=F7(GetPlayerPosition(i),0)-F7(p,0xc);
                f32 dy=delta.y=F7(GetPlayerPosition(i),4)-F7(p,0x10);
                    f32 xx=delta.x*delta.x;f32 yy=dy*dy;
                if(!(xx+yy>lbl_80542374)) {
                    I7(p,0x238)=120;
                    {
                            int j;
                            char* segment=p+12;char* angles=p+2;
                            for(j=1;j<7;j++) {
                                V7(segment,0x2f8)=V7(p,0x2f8);
                                H7(angles,0x294)=(j<<16)/6;
                                F7(segment,0x2f8)+=lbl_80542370*JMath::sincosTable_.sinShort(H7(angles,0x294));
                                F7(segment,0x2fc)+=lbl_80542370*JMath::sincosTable_.cosShort(H7(angles,0x294));
                                segment+=12;angles+=2;
                            }
                        }
                    I7(p,0x230)=1;return;
                }
            } break;
        }
        break;
    case 1:
        if(I7(p,0x238)<=0) {I7(p,0x238)=30;I7(p,0x230)=2;return;}
        break;
    case 2:case 3:
        if(I7(p,0x238)<=0) {
            f32 closest=lbl_80542378;
            int i;
            s32 id=-1;
            s32 count;
            char* obj;
            s32 offset;
            count=I7(GetActorPool(),0x1008);
            for(offset=0,i=offset;i<count;offset+=4,i++) {
                obj=*(char**)((char*)GetActorPool()+8+offset);
                if(obj && (u32)I7(obj,0x1a0)==0x48424d42 && B7(obj,0x11c)==1 && (u32)I7(obj,0x90)!=1 && (u32)I7(obj,0x90)!=2 && (u32)I7(obj,0x90)!=4) {
                    f32 distance=PSVECDistance((Vec*)(p+0xc),(Vec*)(obj+0xc));
                    if(distance<closest) {id=I7(obj,0x198);closest=distance;}
                }
            }
            I7(p,0x248)=id;
            id=I7(p,0x248);
            if(id>=0) {
                char* obj=(char*)ActorPool_GetByHandle(GetActorPool(),id);
                if(obj) {
                    JGeometry::TVec3<f32> pos=V7(obj,0xc);
                    delta.x=pos.x-F7(p,0xc);
                    delta.y=pos.y-F7(p,0x10);
        {
            s32 i;
            char* angles=p+2;
            char* segment=p+12;
            char* speeds=p+4;
            for(i=1;i<7;i++) {
                if(I7(p,0x238)%10==0) {
                    H7(angles,0x294)=(s16)(lbl_8054237C*lbl_8053AAF8->rnd.get_ufloat_1());
                    f32 x,y;
                    if(I7(p,0x230)==5 || (I7(p,0x248)>=0 && I7(p,0x244)<0)) {
                        x=-F7(segment,0x2a4);y=-F7(segment,0x2a8);
                    } else {
                        const std::pair<f32,f32>* trig=&JMath::sincosTable_.mTable[(u32)(u16)H7(angles,0x294)>>5];
                        f32 negY=-F7(segment,0x2a8);
                        x=-F7(segment,0x2a4);
                        x+=trig->first*lbl_80542380;
                        y=trig->second*lbl_80542380+negY;
                    }
                    {f32 angle=JMath::atanTable_.atan2_(x,y);H7(angles,0x294)=(s16)(angle*lbl_80542360);}
                }
                F7(segment,0x34c)=F7(speeds,0x278)*JMath::sincosTable_.sinShort(H7(angles,0x294));
                F7(segment,0x350)=F7(speeds,0x278)*JMath::sincosTable_.cosShort(H7(angles,0x294));
                angles+=2;speeds+=4;segment+=12;
            }
        }

                    if(PSVECMag(&delta)>lbl_80542384) {
                        {f32 angle=JMath::atanTable_.atan2_(delta.x,delta.y);H7(p,0x2a2)=(s16)(angle*lbl_80542360);}
                        F7(p,0x34c)=lbl_80542364*JMath::sincosTable_.sinShort(H7(p,0x294));
                        F7(p,0x350)=lbl_80542364*JMath::sincosTable_.cosShort(H7(p,0x294));
                        I7(p,0x238)=5;
                    } else {
                        delta*=lbl_80542388;
                        V7(p,0x34c)=delta;
                        I7(p,0x238)=10;
                    }
                    if(pos.x>F7(p,0x2a4)) I7(p,0x254)=0;else I7(p,0x254)=2;
                    char* segment=p+12;char* frames=p+4;
                    for(s32 j=1;j<7;j++) {
                        if(pos.x>F7(segment,0x2a4)) I7(frames,0x254)=0;else I7(frames,0x254)=2;
                        segment+=12;frames+=4;
                    }
                }
            } else {
                if(I7(p,0x230)==2) Actor_FindNearestPlayer(p,I7(p,0x198),0,0,0,(s32*)(p+0x244),0,0);
                else Actor_FindNearestPlayer(p,I7(p,0x198),0,0,0,(s32*)(p+0x244),I7(p,0x24c),2);
                if(I7(p,0x244)>=0) {
                    delta.x=F7(GetPlayerPosition(I7(p,0x244)),0)-F7(p,0xc);
                    delta.y=F7(GetPlayerPosition(I7(p,0x244)),4)-F7(p,0x10);
                    {f32 angle=JMath::atanTable_.atan2_(delta.x,delta.y);H7(p,0x2a2)=(s16)(angle*lbl_80542360);}
                }
        {
            char* angles=p+2;
            char* segment=p+12;
            char* speeds=p+4;
            for(s32 i=1;i<7;i++) {
                if(I7(p,0x238)%10==0) {
                    H7(angles,0x294)=(s16)(lbl_8054237C*lbl_8053AAF8->rnd.get_ufloat_1());
                    f32 x,y;
                    if(I7(p,0x230)==5 || (I7(p,0x248)>=0 && I7(p,0x244)<0)) {
                        x=-F7(segment,0x2a4);y=-F7(segment,0x2a8);
                    } else {
                        const std::pair<f32,f32>* trig=&JMath::sincosTable_.mTable[(u32)(u16)H7(angles,0x294)>>5];
                        f32 negY=-F7(segment,0x2a8);
                        x=-F7(segment,0x2a4);
                        x+=trig->first*lbl_80542380;
                        y=trig->second*lbl_80542380+negY;
                    }
                    {f32 angle=JMath::atanTable_.atan2_(x,y);H7(angles,0x294)=(s16)(angle*lbl_80542360);}
                }
                F7(segment,0x34c)=F7(speeds,0x278)*JMath::sincosTable_.sinShort(H7(angles,0x294));
                F7(segment,0x350)=F7(speeds,0x278)*JMath::sincosTable_.cosShort(H7(angles,0x294));
                angles+=2;speeds+=4;segment+=12;
            }
        }

            }
        }
        if(I7(p,0x248)<0) {
            if(I7(p,0x244)>=0) {
                F7(p,0x34c)=lbl_80542364*JMath::sincosTable_.sinShort(H7(p,0x294));
                F7(p,0x350)=lbl_80542364*JMath::sincosTable_.cosShort(H7(p,0x294));
                if(F7(GetPlayerPosition(I7(p,0x244)),0)>F7(p,0x2a4)) I7(p,0x254)=0;else I7(p,0x254)=2;
                char* segment=p+12;char* frames=p+4;
                for(s32 i=1;i<7;i++) {
                    if(F7(GetPlayerPosition(I7(p,0x244)),0)>F7(segment,0x2a4)) I7(frames,0x254)=0;else I7(frames,0x254)=2;
                    segment+=12;frames+=4;
                }
            } else {F7(p,0x34c)=lbl_80542350;F7(p,0x350)=lbl_80542350;}
            if(I7(p,0x230)==3 && I7(p,0x244)!=I7(p,0x24c)) {
                I7(p,0x230)=2;I7(p,0x238)=1;I7(p,0x24c)=-1;I7(p,0x244)=I7(p,0x24c);
            }
        }
        if(I7(p,0x238)<=0) I7(p,0x238)=10;
        break;
    case 5:
        if(I7(p,0x238)<=0) {I7(p,0x238)=0;I7(p,0x230)=2;return;}
        {
            char* angles=p+2;
            char* segment=p+12;
            char* speeds=p+4;
            for(s32 i=1;i<7;i++) {
                if(I7(p,0x238)%10==0) {
                    H7(angles,0x294)=(s16)(lbl_8054237C*lbl_8053AAF8->rnd.get_ufloat_1());
                    f32 x,y;
                    if(I7(p,0x230)==5 || (I7(p,0x248)>=0 && I7(p,0x244)<0)) {
                        x=-F7(segment,0x2a4);y=-F7(segment,0x2a8);
                    } else {
                        const std::pair<f32,f32>* trig=&JMath::sincosTable_.mTable[(u32)(u16)H7(angles,0x294)>>5];
                        f32 negY=-F7(segment,0x2a8);
                        x=-F7(segment,0x2a4);
                        x+=trig->first*lbl_80542380;
                        y=trig->second*lbl_80542380+negY;
                    }
                    {f32 angle=JMath::atanTable_.atan2_(x,y);H7(angles,0x294)=(s16)(angle*lbl_80542360);}
                }
                F7(segment,0x34c)=F7(speeds,0x278)*JMath::sincosTable_.sinShort(H7(angles,0x294));
                F7(segment,0x350)=F7(speeds,0x278)*JMath::sincosTable_.cosShort(H7(angles,0x294));
                angles+=2;speeds+=4;segment+=12;
            }
        }

        break;
    case 4:
        if(I7(p,0x238)<=0) {I7(p,0x238)=0;I7(p,0x230)=3;return;}
        {
            char* angles=p+2;
            char* segment=p+12;
            char* speeds=p+4;
            for(s32 i=1;i<7;i++) {
                if(I7(p,0x238)%10==0) {
                    H7(angles,0x294)=(s16)(lbl_8054237C*lbl_8053AAF8->rnd.get_ufloat_1());
                    f32 x,y;
                    if(I7(p,0x230)==5 || (I7(p,0x248)>=0 && I7(p,0x244)<0)) {
                        x=-F7(segment,0x2a4);y=-F7(segment,0x2a8);
                    } else {
                        const std::pair<f32,f32>* trig=&JMath::sincosTable_.mTable[(u32)(u16)H7(angles,0x294)>>5];
                        f32 negY=-F7(segment,0x2a8);
                        x=-F7(segment,0x2a4);
                        x+=trig->first*lbl_80542380;
                        y=trig->second*lbl_80542380+negY;
                    }
                    {f32 angle=JMath::atanTable_.atan2_(x,y);H7(angles,0x294)=(s16)(angle*lbl_80542360);}
                }
                F7(segment,0x34c)=F7(speeds,0x278)*JMath::sincosTable_.sinShort(H7(angles,0x294));
                F7(segment,0x350)=F7(speeds,0x278)*JMath::sincosTable_.cosShort(H7(angles,0x294));
                angles+=2;speeds+=4;segment+=12;
            }
        }

        break;
    case 6:
        if(fn_801F6758(p+0xc,lbl_80542384,I7(p,4))) {
            bool all=true;
            for(s32 i=1;i<7;i++) {
                if(!fn_801F6758(p+0x2a4+i*12,lbl_80542384,I7(p,4))) {all=false;break;}
            }
            if(all) B7(p,0x11c)=0;
        }
        break;
    }
    I7(p,0x23c)--;
    if(I7(p,0x23c)<=0) {
        I7(p,0x240)++;
        I7(p,0x240)&=1;
        I7(p,0x23c)=2;
    }
    if(I7(p,0x238)>0) I7(p,0x238)--;
}
#pragma opt_common_subs reset
#pragma opt_loop_invariants reset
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

