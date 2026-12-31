#define GAME_ACTOR_USE_SDK_VEC
#include "Game/Actor.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JAudio/JASFakeMatchFSA.h"
#include "JSystem/JGeometry/Box.h"


extern "C" char lbl_804ACBF0[];
extern "C" void __dt__5ActorFv(Actor*, s32);
extern "C" Actor* fn_8035280C(Actor* param_1, s16 param_2)
{
    if (param_1 != 0) {
        *(void**)param_1 = lbl_804ACBF0;
        __dt__5ActorFv(param_1, 0);
        if (param_2 > 0) {
            operator delete(param_1);
        }
    }
    return param_1;
}

extern "C" void fn_8035286C(void)
{
    return;
}

extern "C" char* gGraphicsMgr;
extern "C" char* gGameContext;
extern "C" void* GetActorPool(void);
extern "C" void* ActorPool_GetByHandle(void* mgr, s32 idx);
extern "C" s32 Actor_CreateByID(void* mgr, u32 name, u32 id, f32* pos, u32 arg5, s32 arg6, s32 arg7);
#include "JSystem/JMath/JMath.h"
#define I(p,o) (*(s32*)((char*)(p)+(o)))
#define U(p,o) (*(u32*)((char*)(p)+(o)))
#define F(p,o) (*(f32*)((char*)(p)+(o)))
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define V(p,o) (*(JGeometry::TVec3<f32>*)((char*)(p)+(o)))
extern "C" void* lbl_8053AD70;
extern "C" void* gHud;
extern "C" void fn_80134FC4(void*,s32);
extern "C" void fn_80134FBC(void*,s32);
extern "C" void fn_8037AE00(void*);
extern "C" void fn_8037AE30(void*);
extern "C" void fn_8030C380(void*,void*);
extern "C" void Actor_PlaySound(void*,s32,s32);
extern "C" s32 ActorPool_FindFirstOfType(void*,u32);
extern "C" void Hud_ShowMessage(void*,s32,s32,s32);
extern "C" void fn_8043D874(void*,s32,s32,s32);
extern "C" u8 IsPlayerLinked(s32);
extern "C" void* GetAreaManager();
extern "C" void fn_8013A884(u32*);
#include "Game/RegionalOffsets.h"
struct TurtleGame {
    u8 pad00[GAME_RNG_SEED];
    JMARandFast mRandom;

    f32 randf() { return mRandom.get_ufloat_1(); }
};
#define gTurtleGame ((TurtleGame*)gGameContext)
extern "C" u32 __cvt_fp2unsigned(f64);

// Spawns the 'TUTL' actors one after another while the screen is tinted, then
// fades the tint back and removes itself.
struct TutlSpawner : public Actor {
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 mTimer;
    /* 0x238 */ s32 mSpawnCount;
    /* 0x23C */ u32 mStartColor; // RGBA
    /* 0x240 */ u32 mEndColor;   // RGBA
    /* 0x244 */ f32 mRed;
    /* 0x248 */ f32 mGreen;
    /* 0x24C */ f32 mBlue;
    /* 0x250 */ f32 mAlpha;
    /* 0x254 */ f32 mRedStep;
    /* 0x258 */ f32 mGreenStep;
    /* 0x25C */ f32 mBlueStep;
    /* 0x260 */ f32 mSlope;
    /* 0x264 */ f32 mPathHeight;
    /* 0x268 */ f32 mAreaHeight;
    /* 0x26C */ f32 mAreaLeft;
    /* 0x270 */ f32 mAreaTop;
    /* 0x274 */ f32 mAreaRight;
    /* 0x278 */ f32 mAreaBottom;
    /* 0x27C */ JGeometry::TVec3<f32> mPathEnd;
    /* 0x288 */ JGeometry::TVec3<f32> mPathStart;
};

// Removes the rupees, fairies and other pickups that nobody has collected yet.
static inline void detachIdlePickups()
{
    s32 offset;
    s32 count=I(GetActorPool(),0x1008);
    s32 i=0;
    offset=i;
    for(;i<count;offset+=4,i++) {
        Actor* actor=*(Actor**)((char*)GetActorPool()+offset+8);
        if(actor) {
            u32 kind=actor->mActorId;
            if(kind=='RUPY') {
                s32 state=I(actor,0x230);
                if(state==0 || (u32)(state-15)<=1 || (u32)(state-1)<=1 || state==9 || state==13) actor->detach();
            } else if(kind=='ESRY') {
                s32 state=I(actor,0x230);
                if(state==0 || (u32)(state-3)<=1 || state==10) actor->detach();
            } else if(kind=='HNRY') {
                if((I(actor,0x230)==0 || I(actor,0x230)==3 || I(actor,0x230)==4) && !B(actor,0x281)) actor->detach();
            } else if(kind=='WDRY') actor->detach();
            else if(kind=='BRRY' && I(actor,0x230)==0) actor->detach();
        }
    }
}

extern "C" void fn_80352870(TutlSpawner* self)
{
    if (self->mState != 0 && self->mState != 7) {
        char* sub = *(char**)(gGraphicsMgr + 0x30);
        if (B(sub,0x284) == 0) {
            B(sub,0x284) = 1;
            F(sub,0x28c) = 0.05f;
        }
        B(*(char**)(gGraphicsMgr+0x20),0x216)=1;
        B(*(char**)(gGraphicsMgr+0x24),0x17d)=1;
    }
    switch(self->mState) {
    case 0:
        fn_80134FC4(gGameContext,1);
        fn_8037AE00(lbl_8053AD70);
        fn_80134FBC(gGameContext,1);
        fn_8030C380(*(void**)(gGraphicsMgr+0x24),&self->mPathEnd);
        self->mPathHeight=self->mPathStart.y-self->mPathEnd.y;
        self->mAreaHeight=self->mAreaBottom-self->mAreaTop;
        self->mSlope=self->mPathHeight/self->mAreaHeight;
        self->mTimer=30;
        self->mState=1;
        break;
    case 1:
        if(self->mTimer<=0) {
            JGeometry::TVec3<f32> pos;
            pos.set(32.0f+self->mPathStart.x,(self->mPathEnd.y+self->mPathStart.y)/2.0f+32.0f,32.0f);
            s32 id=Actor_CreateByID(GetActorPool(),'TUTL',0,(f32*)&pos,0x40,-1,-1);
            if(id>=0) {
                char* actor=(char*)ActorPool_GetByHandle(GetActorPool(),id);
                if(actor) {
                    JGeometry::TVec3<f32> velocity(-2.0f,0.0f,0.0f);
                    V(actor,0x3c)=velocity;
                    self->mTimer=150;
                    V(actor,0x254)=self->mPathEnd;
                    V(actor,0x260)=self->mPathStart;
                    self->mState=3;
                }
            }
            self->mRed=0.6f*(f32)(self->mStartColor>>24);
            self->mGreen=0.6f*(f32)((self->mStartColor>>16)&255);
            self->mBlue=0.6f*(f32)((self->mStartColor>>8)&255);
        } else {
            self->mRed+=self->mRedStep;
            self->mGreen+=self->mGreenStep;
            self->mBlue+=self->mBlueStep;
        }
        break;
    case 3:
        if(self->mTimer<=0) {
            u32 param=(__cvt_fp2unsigned(8.0f*gTurtleGame->randf())<<4)|1;
            JGeometry::TVec3<f32> pos;
            pos.set(32.0f+self->mPathStart.x,(self->mPathEnd.y+self->mPathStart.y)/2.0f+54.0f,32.0f);
            s32 id=Actor_CreateByID(GetActorPool(),'TUTL',0,(f32*)&pos,param,-1,-1);
            if(id>=0) {
                char* actor=(char*)ActorPool_GetByHandle(GetActorPool(),id);
                if(actor) {
                    JGeometry::TVec3<f32> velocity(-2.2f,-0.2f,0.0f);
                    V(actor,0x3c)=velocity;
                    self->mTimer=15;
                    V(actor,0x254)=self->mPathEnd;
                    V(actor,0x260)=self->mPathStart;
                    self->mState=4;
                }
            }
        }
        break;
    case 4:
        if(self->mTimer<=0) {
            u32 param=(__cvt_fp2unsigned(8.0f*gTurtleGame->randf())<<4)|2;
            JGeometry::TVec3<f32> pos;
            pos.set(32.0f+self->mPathStart.x,(self->mPathEnd.y+self->mPathStart.y)/2.0f+8.0f,32.0f);
            s32 id=Actor_CreateByID(GetActorPool(),'TUTL',0,(f32*)&pos,param,-1,-1);
            if(id>=0) {
                char* actor=(char*)ActorPool_GetByHandle(GetActorPool(),id);
                if(actor) {
                    JGeometry::TVec3<f32> velocity(-2.3f,0.3f,0.0f);
                    V(actor,0x3c)=velocity;
                    self->mTimer=45;
                    V(actor,0x254)=self->mPathEnd;
                    V(actor,0x260)=self->mPathStart;
                    self->mState=2;
                }
            }
        }
        break;
    case 2:
        if(self->mTimer<=0) {
            self->mTimer=150;
            self->mState=5;
            detachIdlePickups();
        }
        break;
    case 5: {
        if(self->mTimer<=0) {
            self->mTimer=250;
            self->mState=6;
        }
        u32 param=3;
        if(gTurtleGame->randf()>0.8f) param=((u32)(8.0f*gTurtleGame->randf())<<4)|3;
        else param|=0x80;
        JGeometry::TVec3<f32> pos;
        pos.set(32.0f+self->mPathStart.x,64.0f+self->mAreaTop+(s32)((self->mAreaBottom-self->mAreaTop-48.0f)*gTurtleGame->randf()),32.0f);
        s32 id=Actor_CreateByID(GetActorPool(),'TUTL',0,(f32*)&pos,param|0x100,-1,-1);
        self->mSpawnCount++;
        if(id>=0) {
            char* actor=(char*)ActorPool_GetByHandle(GetActorPool(),id);
            if(actor) {
                struct Roll {
                    static inline f32 next(JMARandFast& random) {
                        union { f32 f; u32 s; } out;
                        out.s = (random.get() >> 9) | 0x3f800000;
                        f32 value = out.f;
                        value -= 1.0f;
                        return value;
                    }
                    static inline f32 get(TurtleGame* game) { return next(game->mRandom); }
                };
                JGeometry::TVec3<f32> velocity(-2.5f - Roll::get(gTurtleGame), 0.5f * Roll::get(gTurtleGame) - 0.25f, 0.0f);
                V(actor,0x3c)=velocity;
                V(actor,0x254)=self->mPathEnd;
                V(actor,0x260)=self->mPathStart;
            }
        }
        break;
    }
    case 6:
        if(ActorPool_FindFirstOfType(GetActorPool(),'TUTL')<0) {
            Actor_PlaySound(self,0x5001b,0);
            fn_80134FC4(gGameContext,0);
            fn_8037AE30(lbl_8053AD70);
            Hud_ShowMessage(gHud,0x148,0,0);
            for(s32 i=0;i<4;i++) {
                u8 enabled=(B(gGameContext,0x82)&(u8)(1<<i))!=0;
                if(enabled==1 && !IsPlayerLinked(i))
                    fn_8043D874(gHud,i,-300,1);
            }
            fn_80134FBC(gGameContext,0);
            self->mTimer=60;
            self->mState=7;
            self->mRedStep=((f32)(self->mEndColor>>24)-self->mRed)/60.0f;
            self->mGreenStep=((f32)((self->mEndColor>>16)&255)-self->mGreen)/60.0f;
            self->mBlueStep=((f32)((self->mEndColor>>8)&255)-self->mBlue)/60.0f;
        }
        break;
    case 7:
        if(self->mTimer<=0) {
            if(I(GetAreaManager(),4)!=5 || I(GetAreaManager(),8)!=0) {
                u32 color=self->mEndColor;
                fn_8013A884(&color);
            }
            self->detach();
            return;
        }
        self->mRed+=self->mRedStep;
        self->mGreen+=self->mGreenStep;
        self->mBlue+=self->mBlueStep;
        break;
    }
    if(I(GetAreaManager(),4)!=5 || I(GetAreaManager(),8)!=0) {
        u32 color=((s32)self->mRed<<24)|((s32)self->mGreen<<16)|((s32)self->mBlue<<8)|(s32)self->mAlpha;
        fn_8013A884(&color);
    }
    if(self->mTimer>0) self->mTimer--;
}
extern "C" void* GetAreaManager(void);
extern "C" void Graphics_GetPackedColor(u32* out);
#pragma peephole reset
#pragma opt_propagation reset
#pragma scheduling reset
#pragma exceptions reset
#pragma use_lmw_stmw reset
extern "C" void fn_8035335C(void* this_) {
    char* p = (char*)this_;
    char* mgr;
    u32 buf;
    *(u32*)(p + 0x234) = 0;
    *(u32*)(p + 0x238) = 0;
    mgr = (char*)GetAreaManager();
    *(JGeometry::TBox2f*)(p + 0x26c) = *(JGeometry::TBox2f*)(mgr + 0xcc);
    *(u32*)(p + 0x230) = 0;
    Graphics_GetPackedColor(&buf);
    *(u32*)(p + 0x23c) = buf;
    *(u32*)(p + 0x240) = *(u32*)(p + 0x23c);
    *(f32*)(p + 0x244) = (u8)(*(u32*)(p + 0x23c) >> 24);
    *(f32*)(p + 0x248) = (u8)(*(u32*)(p + 0x23c) >> 16);
    *(f32*)(p + 0x24c) = (u8)(*(u32*)(p + 0x23c) >> 8);
    *(f32*)(p + 0x250) = (u8)*(u32*)(p + 0x23c);
    *(f32*)(p + 0x254) = -(0.4f * *(f32*)(p + 0x244)) / 30.0f;
    *(f32*)(p + 0x258) = -(0.4f * *(f32*)(p + 0x248)) / 30.0f;
    *(f32*)(p + 0x25c) = -(0.4f * *(f32*)(p + 0x24c)) / 30.0f;
    *(f32*)(p + 0x264) = 0.0f;
    *(f32*)(p + 0x268) = 0.0f;
    *(f32*)(p + 0x260) = 0.0f;
}

