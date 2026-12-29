// TU 0x80329468-0x8032ab80 (actor GNLD).
// Function bodies from EverydaySimpleDev/FSA-Decomp (CC0), commit 09725c3.
#include "Game/esd/types.h"
#include "Game/RegionalOffsets.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JMath/JMath.h"

// ---- Gold_dtor_8032A8E0.cpp ----
extern "C" void ReleaseEmitter(void* handle);
extern "C" void __dt__5ActorFv(void* this_, int how);
extern "C" void dtor_80084580(void* this_);
extern void* lbl_804AB660[];

// GOLD cluster, part 5/6. Destructor - culls 3 handles (this+0x24c/0x250/
// 0x254) via the confirmed ReleaseEmitter, then the shared base dtor
// __dt__5ActorFv plus a conditional second-base dtor dtor_80084580.
extern "C" void* Gold_dtor(void* this_, short how) {
    if (this_) {
        *(void**)this_ = lbl_804AB660;
        ReleaseEmitter(*(void**)((char*)this_ + 0x24c));
        ReleaseEmitter(*(void**)((char*)this_ + 0x250));
        ReleaseEmitter(*(void**)((char*)this_ + 0x254));
        __dt__5ActorFv(this_, 0);
        if (how > 0) {
            dtor_80084580(this_);
        }
    }
    return this_;
}

struct GnldVBase {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10(u32, u32);
    virtual u8 v11();
};

extern "C" void detach__5ActorFv(void* this_);
extern const f32 lbl_80541D10;
extern const f32 lbl_80541D14;
extern const f32 lbl_80541D18;
extern const f32 lbl_80541D7C;

extern "C" void fn_8032A7B8(char* this_) {
    *(s32*)(this_ + 0x24c) = 0;
    *(s32*)(this_ + 0x250) = 0;
    *(s32*)(this_ + 0x254) = 0;
    *(s32*)(this_ + 0x238) = *(u32*)(this_ + 0x90) & 0xffff;
    *(s32*)(this_ + 0x234) = 0;
    *(f32*)(this_ + 0x244) = lbl_80541D10;
    *(f32*)(this_ + 0x248) = lbl_80541D18;
    *(s32*)(this_ + 0x240) = 0xb;
    *(s32*)(this_ + 0x23c) = (*(u32*)(this_ + 0x90) >> 20) & 0xf;
    switch ((*(u32*)(this_ + 0x90) >> 16) & 0xf) {
    default:
    case 0:
    case 5:
    case 6:
        *(s32*)(this_ + 0x230) = 0;
        break;
    case 1:
        *(s32*)(this_ + 0x230) = 1;
        break;
    case 2: {
        *(s32*)(this_ + 0x238) = 0;
        f32 b = lbl_80541D14;
        f32 a = lbl_80541D7C;
        *(f32*)(this_ + 0x60) = a;
        *(f32*)(this_ + 0x64) = a;
        *(f32*)(this_ + 0x68) = b;
        *(f32*)(this_ + 0x6c) = b;
        *(s32*)(this_ + 0x230) = 3;
        break;
    }
    case 3:
        *(s32*)(this_ + 0x230) = 4;
        break;
    case 4:
    case 7:
        *(s32*)(this_ + 0x230) = 5;
        break;
    }
    s32 st = *(s32*)(this_ + 0x230);
    if ((st == 1 || st == 3 || st == 4) && ((GnldVBase*)this_)->v11()) {
        detach__5ActorFv(this_);
    }
}

struct GnldDrawKey {
    s32 a, b;
    GnldDrawKey() { a = -1; b = -1; }
};

struct GnldDrawParam {
    u8 map[16];      // 0x00
    GnldDrawKey key; // 0x10
    void* mtx;       // 0x18
    u8 palette;      // 0x1c
    u8 color;        // 0x1d
    u8 f1e, f1f, f20, f21, f22, f23, f24, f25, f26;
    s32 blend;       // 0x28
    u8 f2c, f2d, f2e;
    s32 g;           // 0x30
    s32 h;           // 0x34
    s32 i;           // 0x38

    GnldDrawParam() {
        for (u8 n = 0; n < 16; n++) {
            map[n] = n;
        }
        key.a = -1;
        key.b = 0;
        mtx = 0;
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

class GnldResMgr {
public:
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void* vf18(u32 type, const char* name);
};

extern "C" void PSMTXIdentity(f32 m[3][4]);
extern "C" void Map_DrawSpriteFrame(void*, void*, void*, s32, f32, f32, GnldDrawParam*);
extern u8* gGameContext;
extern u8* gGraphicsMgr;
extern const char lbl_80471930[];

extern "C" void fn_80329468(char* this_) {
    if (*(s32*)(this_ + 0x230) == 3) {
        GnldDrawParam param; f32 m[3][4]; f32 z; f32 sc;
        PSMTXIdentity(m);
        sc = *(f32*)(this_ + 0x248);
        z = lbl_80541D10;
        m[0][0] = sc;
        m[0][1] = z;
        m[0][2] = z;
        m[1][0] = z;
        m[1][1] = sc;
        m[1][2] = z;
        m[2][0] = z;
        m[2][1] = z;
        m[2][2] = sc;
        param.mtx = m;
        f32 x = lbl_80541D14 + *(f32*)(this_ + 0xc);
        f32 y = lbl_80541D14 + *(f32*)(this_ + 0x10);
        f32 z0 = *(f32*)(this_ + 0x14);
        f32 pos[3];
        pos[0] = x;
        pos[1] = y;
        pos[2] = z0;
        if (*(s32*)(this_ + 4) < 8) {
            void* res = (*(GnldResMgr**)(gGameContext + GAME_UI_ARCHIVE))->vf18(0x534f4220, lbl_80471930);
            Map_DrawSpriteFrame(*(void**)(gGraphicsMgr + 0x20), pos, res, 0x2a, lbl_80541D18, lbl_80541D18, &param);
        }
    }
}

struct GnldRandom {
    u32 seed;
    f32 get_ufloat_1() {
        union { f32 f; u32 s; } out;
        seed = seed * 0x19660d + 0x3c6ef35f;
        out.s = (seed >> 9) | 0x3f800000;
        return out.f - lbl_80541D18;
    }
};


extern "C" void* GetActorPool(void);
extern "C" char* ActorPool_GetByHandle(void*,s32);
extern "C" s32 Actor_Spawn(void*,u32,s32,void*,u32);
extern "C" void fn_8032A4FC(s32,s32,u8);
extern "C" void* GetAreaManager();
extern "C" void PlayMenuSound(void*,s32,s32);
extern "C" void* SpawnParticleEffect(s32,void*,s32,s32,s32,s32,s32,s32,f32);
extern "C" void ApproachClamped(f32*,f32,f32,f32);
extern "C" s32 fn_801F3D94(void*,s32);
extern "C" u8 fn_801F305C(void*);
extern "C" void Actor_FindNearestPlayer(void*,s32,s16*,s32*,f32*,s32*,s32,s32);
extern void* gSoundMgr;
extern const s32 lbl_804AB630[];
extern const f32 lbl_80541D1C;
extern const f32 lbl_80541D20;
extern const f32 lbl_80541D24;
extern const f32 lbl_80541D28;
extern const f32 lbl_80541D2C;
extern const f32 lbl_80541D30;
extern const f32 lbl_80541D34;
extern const f32 lbl_80541D38;
extern const f32 lbl_80541D3C;
extern const f32 lbl_80541D40;
extern const f32 lbl_80541D44;
extern const f32 lbl_80541D48;
extern const f32 lbl_80541D4C;
extern const f32 lbl_80541D50;
extern const f32 lbl_80541D54;

extern "C" u32 DirectionToAngle(void*);

struct GnldRandomGame {
    u8 pad00[GAME_RNG_SEED];
    JMARandFast mRandom;

    f32 randf() { return mRandom.get_ufloat_1(); }
};
#define gGnldGame ((GnldRandomGame*)gGameContext)

// The same view of the game object, drawing through this file's own generator.
struct GnldSpawnGame {
    u8 pad00[GAME_RNG_SEED];
    GnldRandom mRandom;

    f32 randf() { return mRandom.get_ufloat_1(); }
};
#define gGnldSpawnGame ((GnldSpawnGame*)gGameContext)

// Brings an actor to a stop.
static inline void gnldClearVelocity(JGeometry::TVec3<f32>* velocity) {
    f32 zero = lbl_80541D10;
    velocity->x = zero;
    velocity->y = zero;
    velocity->z = zero;
}

// Whether the actor's room is a side-view one, where things fall down the screen.
static inline u8 gnldIsSideView(u8* p) {
    u32 room = *(u32*)(p + 4);
    u8* manager = (u8*)GetAreaManager();
    return manager[room + 0x131df];
}

// Highest reward tier (from `tier` down) whose cost still fits in `remaining`.
static inline s32 gnldPickTier(const s32* costs, s32 tier, s32 remaining) {
    for (s32 i = tier; i > 0; i--) {
        if (remaining >= costs[i]) {
            return i;
        }
    }
    return 0;
}

#pragma opt_lifetimes off
extern "C" void fn_80329640(u8* this_) {
 u8* p=this_;
 s32 n,id,heading,mode;
 u32 room;
 s32 a;
 f32 zero;
 JGeometry::TVec3<f32> motion;
 JGeometry::TVec3<f32> fx1,probe,fx4;
 JGeometry::TVec3<f32> v0,vPlane,vCircle,vSide,v5;
 u16 angle;
 switch((*(s32*)(p+0x230))){
 case 0:{
   heading=DirectionToAngle((void*)(*(s32*)(p+0x98)));
   zero=0.0f;
   motion.x=motion.y=motion.z=zero;
   s32 remaining;
   const s32* costs = lbl_804AB630;
   for(n=0;n<100 && (remaining=*(s32*)(p+0x238))>0;n++){
     (*(s32*)(p+0x240))=gnldPickTier(costs,(*(s32*)(p+0x240)),remaining);
     u32 kind=(u32)((f32)((*(s32*)(p+0x240))+1)*gGnldGame->randf());
     s32 left=*(s32*)(p+0x238);
     if(left<20){
       if(left>5 && kind==2)kind=1;
       else kind=0;
     }
     s32 cost=costs[kind];
     if(left<cost)continue;
     *(s32*)(p+0x238)-=cost;
     id=Actor_Spawn(GetActorPool(),0x52555059,(*(s32*)(p+4)),p+0xc,kind);
     if(id<0)continue;
     u8* obj=(u8*)ActorPool_GetByHandle(GetActorPool(),id);
     if(!obj)continue;
     mode=((*(u32*)(p+0x90))>>16)&15;
     if(mode==0){
       room=*(u32*)(p+4);
       u8* manager=(u8*)GetAreaManager();
       if(manager[room+0x131df]==0){
         v0.set((1.0f+0.5f*(f32)*(s32*)(p+0x23c))*(1.0f-2.0f*gGnldGame->randf()),
                (1.0f+0.5f*(f32)*(s32*)(p+0x23c))*(1.0f-2.0f*gGnldGame->randf()),
                (1.0f+0.5f*(f32)*(s32*)(p+0x23c))*(2.0f+2.0f*gGnldGame->randf()));
         *(JGeometry::TVec3<f32>*)(obj+0x3c)=v0;
       }else{
         vPlane.set((1.0f+0.5f*(f32)*(s32*)(p+0x23c))*(1.0f-2.0f*gGnldGame->randf()),
                    (1.0f+0.5f*(f32)*(s32*)(p+0x23c))*-(2.0f+2.0f*gGnldGame->randf()),0.0f);
         *(JGeometry::TVec3<f32>*)(obj+0x3c)=vPlane;
       }
     }else if(mode==6){
       room=*(u32*)(p+4);
       u8* manager=(u8*)GetAreaManager();
       if(manager[room+0x131df]==0){
         s16 a=(s16)(lbl_80541D24*gGnldGame->randf());
         f32 radius=0.7f+0.3f*gGnldGame->randf();
         vCircle.set((1.0f+0.5f*(f32)*(s32*)(p+0x23c))*(radius*JMASSin(a)),
                     (1.0f+0.5f*(f32)*(s32*)(p+0x23c))*(radius*JMASCos(a)),
                     (1.0f+0.5f*(f32)*(s32*)(p+0x23c))*(2.0f+2.0f*gGnldGame->randf()));
         *(JGeometry::TVec3<f32>*)(obj+0x3c)=vCircle;
       }else{
         s32 side=(s32)(2.0f*gGnldGame->randf());
         s32 sign=(side==1)-(side==0);
         vSide.set((1.0f+0.5f*(f32)*(s32*)(p+0x23c))*((f32)sign*(0.8f+0.7f*gGnldGame->randf())),
                   (1.0f+0.5f*(f32)*(s32*)(p+0x23c))*-(2.0f+2.0f*gGnldGame->randf()),0.0f);
         *(JGeometry::TVec3<f32>*)(obj+0x3c)=vSide;
       }
     }else{
       a=(s32)((f32)(u16)heading+(lbl_80541D34-16384.0f*gGnldGame->randf()));
       motion.x=(1.0f+0.5f*(f32)*(s32*)(p+0x23c))*(1.0f+gGnldGame->randf());
       motion.x*=JMASSin(a);
       motion.y=(1.0f+0.5f*(f32)*(s32*)(p+0x23c))*(1.0f+gGnldGame->randf());
       motion.y*=JMASCos(a);
       motion.z=3.0f+(3.0f*gGnldGame->randf())*(1.0f+0.25f*(f32)*(s32*)(p+0x23c));
       *(JGeometry::TVec3<f32>*)(obj+0x3c)=motion;
     }
   }
   detach__5ActorFv(p);break;}
 case 1:
   if(((GnldVBase*)p)->v11() && (*(s32*)(p+0x234))==0){
     fx1=(*(JGeometry::TVec3<f32>*)(p+0xc));fx1.x+=8.0f;fx1.y+=12.0f;(*(s32*)(p+0x234))=200;
     PlayMenuSound(gSoundMgr,0x1d,-1);
     *(void**)(p+588)=SpawnParticleEffect((*(s32*)(p+4)),&fx1,981,1,1,0,0,1,1.0f);
     *(void**)(p+592)=SpawnParticleEffect((*(s32*)(p+4)),&fx1,982,1,1,0,0,1,1.0f);
     *(void**)(p+596)=SpawnParticleEffect((*(s32*)(p+4)),&fx1,983,1,1,0,0,1,1.0f);
   }
   if((*(s32*)(p+0x234))>0 && ((*(s32*)(p+0x234))&7)==0)fn_8032A4FC((*(s32*)(p+0x198)),0,0);
   if((*(s32*)(p+0x234))!=0){(*(s32*)(p+0x234))--;if((*(s32*)(p+0x234))<=0){(*(f32*)(p+0x244))=255.0f;(*(s32*)(p+0x230))=2;}}
   break;
 case 2:
   ApproachClamped((f32*)(p+0x244),0.0f,0.5f,10.0f);
   if((*(f32*)(p+0x244))<1.0f){
     {u8* effect=*(u8**)(p+588);if(effect){*(u32*)(effect+0xf4)|=1;*(s32*)(effect+0x24)=1;}}
     {u8* effect=*(u8**)(p+592);if(effect){*(u32*)(effect+0xf4)|=1;*(s32*)(effect+0x24)=1;}}
     {u8* effect=*(u8**)(p+596);if(effect){*(u32*)(effect+0xf4)|=1;*(s32*)(effect+0x24)=1;}}
     detach__5ActorFv(p);
   }break;
 case 3:{
   (*(s32*)(p+0x108))=1000;
   if((*(s32*)(p+0x234))!=0){
     (*(s32*)(p+0x234))--;
     if((*(s32*)(p+0x234))<=0){
       u8* effect=*(u8**)(p+0x24c);
       if(effect){*(u32*)(effect+0xf4)|=1;*(s32*)(effect+0x24)=1;}
       detach__5ActorFv(p);break;
     }
   }
   ApproachClamped((f32*)(p+0x248),1.0f,0.2f,0.4f);
   if(fn_801F3D94(p,1)!=0){
     (*(JGeometry::TVec3<f32>*)(p+0x3c)).setAll(0.0f);
     if((*(s32*)(p+0xe4))!=1 || (*(s32*)(p+0xe8))==0)break;
   }
   if(!((*(s32*)(p+0xe4))==1 && (*(s32*)(p+0xe8))>0) && !fn_801F305C(p))break;
   probe=(*(JGeometry::TVec3<f32>*)(p+0xc));
   probe.x+=8.0f;probe.y+=12.0f;angle=0;
   (*(s32*)(p+0xd8))=20;(*(s32*)(p+0xdc))=20;
   gnldClearVelocity((JGeometry::TVec3<f32>*)(p+0x3c));(*(f32*)(p+0x248))=2.0f;
   if((*(s32*)(p+0x238))==0){
     (*(s32*)(p+0x238))++;(*(s32*)(p+0x234))=500;
     ((GnldVBase*)p)->v10(0xff,1);
   }
   probe=(*(JGeometry::TVec3<f32>*)(p+0xc));(*(f32*)(p+0xc))+=8.0f;(*(f32*)(p+0x10))+=8.0f;
   Actor_FindNearestPlayer(p,(*(s32*)(p+0x198)),(s16*)&angle,0,0,0,0,0);
   (*(JGeometry::TVec3<f32>*)(p+0xc))=probe;
   fn_8032A4FC((*(s32*)(p+0x198)),(u16)(angle+0x8000),1);
   break;}
 case 4:
   if((*(s32*)(p+0x234))==0){
     fx4=(*(JGeometry::TVec3<f32>*)(p+0xc));fx4.x+=8.0f;fx4.y+=12.0f;(*(s32*)(p+0x234))=200;
     PlayMenuSound(gSoundMgr,0x1d,-1);
     *(void**)(p+588)=SpawnParticleEffect((*(s32*)(p+4)),&fx4,981,1,1,0,0,1,1.0f);
     *(void**)(p+592)=SpawnParticleEffect((*(s32*)(p+4)),&fx4,982,1,1,0,0,1,1.0f);
     *(void**)(p+596)=SpawnParticleEffect((*(s32*)(p+4)),&fx4,983,1,1,0,0,1,1.0f);
   }
   if((*(s32*)(p+0x234))>0 && ((*(s32*)(p+0x234))&7)==0)fn_8032A4FC((*(s32*)(p+0x198)),0,0);
   if((*(s32*)(p+0x234))!=0){(*(s32*)(p+0x234))--;if((*(s32*)(p+0x234))<=0){(*(f32*)(p+0x244))=255.0f;(*(s32*)(p+0x230))=2;}}
   break;
 case 5:{
   (*(s32*)(p+0x238))%=12;
   s32 rupee=Actor_Spawn(GetActorPool(),0x52555059,(*(s32*)(p+4)),p+0xc,(*(s32*)(p+0x238)));
   if(rupee>=0){
     u8* obj=(u8*)ActorPool_GetByHandle(GetActorPool(),rupee);
     if(obj){
       v5.set(lbl_80541D18-2.0f*gGnldSpawnGame->randf(),lbl_80541D18-2.0f*gGnldSpawnGame->randf(),2.0f+2.0f*gGnldSpawnGame->randf());
       *(JGeometry::TVec3<f32>*)(obj+0x3c)=v5;
     }
   }
   detach__5ActorFv(p);break;}
 }
}
#pragma opt_lifetimes reset
extern "C" void* GetActorPool(void);
extern "C" char* ActorPool_GetByHandle(void* mgr, s32 id);
extern "C" s32 Actor_Spawn(void* mgr, u32 type, s32 room, void* pos, u32 param);
extern const f32 lbl_80541D20;
extern const f32 lbl_80541D3C;
extern const f32 lbl_80541D44;
extern const f64 lbl_80541D68;
extern const f32 lbl_80541D70;
extern const f32 lbl_80541D74;
extern const f32 lbl_80541D78;

#define GNLD_RND (((GnldRandom*)(gGameContext + GAME_RNG_SEED))->get_ufloat_1())

union GnldRandomFloat {
    f32 f;
    u32 u;
};

struct GnldGame {
    u8 pad[GAME_RNG_SEED];
    u32 seed;
};

// Random velocity for a dropped rupee: any direction, always upwards.
static inline void GnldScatter(JGeometry::TVec3<f32>& vel) {
    GnldRandomFloat ux;
    GnldRandomFloat uy;
    GnldRandomFloat uz;
    GnldGame* gx;
    GnldGame* gy;
    GnldGame* gz;
    f32 one;
    f32 spread;
    f32 speed;
    f32 x;
    f32 y;
    f32 randX;
    f32 randY;
    f32 randZ;
    f32 height;
    f32 z;
    gz = (GnldGame*)gGameContext;
    gz->seed = gz->seed * 0x19660d + 0x3c6ef35f;
    uz.u = (gz->seed >> 9) | 0x3f800000;
    one = lbl_80541D18;
    spread = lbl_80541D78;
    speed = lbl_80541D20;
    height = lbl_80541D3C;
    randZ = uz.f;
    randZ -= one;
    z = height * randZ + height;
    gy = (GnldGame*)gGameContext;
    gy->seed = gy->seed * 0x19660d + 0x3c6ef35f;
    uy.u = (gy->seed >> 9) | 0x3f800000;
    randY = uy.f;
    randY -= one;
    y = speed - spread * randY;
    gx = (GnldGame*)gGameContext;
    gx->seed = gx->seed * 0x19660d + 0x3c6ef35f;
    ux.u = (gx->seed >> 9) | 0x3f800000;
    randX = ux.f;
    randX -= one;
    x = speed - spread * randX;
    vel.x = x;
    vel.y = y;
    vel.z = z;
}

// Random velocity for a dropped rupee: thrown roughly towards ang.
static inline void GnldThrow(JGeometry::TVec3<f32>& vel, s32& ang) {
    GnldRandomFloat uz;
    GnldRandomFloat ua;
    GnldGame* ga;
    GnldGame* gz;
    f32 one;
    f32 spread;
    f32 randZ;
    f32 speed;
    f32 randA;
    f32 sn;
    f32 x;
    f32 bias;
    f32 turn;
    f32 cs;
    f32 y;
    f32 height;
    f32 z;
    ga = (GnldGame*)gGameContext;
    ga->seed = ga->seed * 0x19660d + 0x3c6ef35f;
    ua.u = (ga->seed >> 9) | 0x3f800000;
    one = lbl_80541D18;
    spread = lbl_80541D74;
    bias = lbl_80541D70;
    randA = ua.f;
    randA -= one;
    turn = bias - spread * randA;
    ang += (s32)turn;
    gz = (GnldGame*)gGameContext;
    gz->seed = gz->seed * 0x19660d + 0x3c6ef35f;
    uz.u = (gz->seed >> 9) | 0x3f800000;
    speed = lbl_80541D20;
    randZ = uz.f;
    randZ -= one;
    z = lbl_80541D3C * randZ + lbl_80541D3C;
    cs = JMASCos(ang);
    y = speed * cs;
    sn = JMASSin(ang);
    x = speed * sn;
    vel.x = x;
    vel.y = y;
    vel.z = z;
}

#pragma opt_propagation off
#pragma opt_common_subs off
// Spawns a rupee just above the actor with the given handle, with a random value, and gives it
// a velocity: thrown towards angle `ang` when `thrown` is set, otherwise scattered randomly.
extern "C" void fn_8032A4FC(s32 handle, s32 ang, u8 thrown) {
    char* source; char* rupee; f32 rand;
    source = ActorPool_GetByHandle(GetActorPool(), handle);
    if (source != 0) {
        JGeometry::TVec3<f32> pos = *(JGeometry::TVec3<f32>*)(source + 0xc);
        rand = GNLD_RND;
        pos.z = lbl_80541D10;
        pos.x += lbl_80541D14;
        pos.y += lbl_80541D44;
        handle = Actor_Spawn(GetActorPool(), 'RUPY', *(s32*)(source + 0x4), &pos, (u32)(lbl_80541D68 * rand));
        if (handle >= 0) {
            rupee = ActorPool_GetByHandle(GetActorPool(), handle);
            if (rupee != 0) {
                if (thrown) {
                    JGeometry::TVec3<f32> vel;
                    GnldThrow(vel, ang);
                    *(JGeometry::TVec3<f32>*)(rupee + 0x3c) = vel;
                } else {
                    JGeometry::TVec3<f32> vel;
                    GnldScatter(vel);
                    *(JGeometry::TVec3<f32>*)(rupee + 0x3c) = vel;
                }
            }
        }
    }
}
#pragma opt_common_subs reset
#pragma opt_propagation reset
// Shared JAudio pool __sinit (docs/game/sinit_pools.md). Drop the ESD
// macros/typedefs that clash with the JSystem headers first.
#undef ALIGN_NEXT
#undef ALIGN_PREV
#undef ARRAY_SIZE
#undef ASM
#undef ATTRIBUTE_ALIGN
#undef IS_ALIGNED
#undef IS_NOT_ALIGNED
#undef MACROS_H
#undef MAX
#undef MIN
#undef NULL
#define NULL 0
#define unknown jsys_unknown
#include "JSystem/JAudio/JASFakeMatchFSA.h"
