// LPLK_800F6820: .text 0x800F6820-0x800F7FCC (actor LPLK)
// Function bodies adapted from EverydaySimpleDev/FSA-Decomp (CC0).
#include "Game/RegionalOffsets.h"
#include "types.h"
#define GAME_ACTOR_USE_SDK_VEC
#include "Game/Actor.h"
#include "Game/ItemBase.h"
#include "JSystem/JGeometry/Vec.h"

// ---- from Game/fn_800F7C4C_dtor.cpp

extern "C" void __dt__5ActorFv(void* this_, int flag);
#ifndef dtor_80084580
#define dtor_80084580(p) (::operator delete(p))
#endif
extern "C" s32 Player_IsGrabbed(s32 player);
extern "C" void Player_ReleaseGrab(s32 player);
extern void* lbl_8049C578[];

extern "C" void* fn_800F7C4C(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        *(void**)this_ = lbl_8049C578;
        char* p = (char*)this_;
        s32 player = *(s32*)(p + 0x238);
        if ((u8)Player_IsGrabbed(player) != 0) {
            player = *(s32*)(p + 0x238);
            Player_ReleaseGrab(player);
        }
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            dtor_80084580(this_);
        }
    }
    return this_;
}

struct LplkVirt {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual u8 v11();
    virtual void v12(); virtual s32 v13();
};
extern const f32 lbl_8053BF98;
extern const f32 lbl_8053BF68;
extern const f32 lbl_8053BF48;
extern const f32 lbl_8053BF9C;

extern "C" void fn_800F7CC8(char* this_) {
    *(f32*)(this_ + 0x60) = lbl_8053BF98;
    *(f32*)(this_ + 0x64) = lbl_8053BF98;
    *(f32*)(this_ + 0x68) = lbl_8053BF68;
    *(f32*)(this_ + 0x6c) = lbl_8053BF68;
    *(f32*)(this_ + 0x80) = lbl_8053BF98;
    *(f32*)(this_ + 0x84) = lbl_8053BF98;
    *(f32*)(this_ + 0x88) = lbl_8053BF68;
    *(f32*)(this_ + 0x8c) = lbl_8053BF68;
    *(u8*)(this_ + 0x235) = 0;
    *(s32*)(this_ + 0x240) = 0;
    *(s32*)(this_ + 0x230) = 0;
    *(s32*)(this_ + 0x244) = 0;
    *(u8*)(this_ + 0x234) = *(u32*)(this_ + 0x90) & 0xf;
    *(u8*)(this_ + 0x23c) = 1;
    *(s32*)(this_ + 0x238) = 0;
    *(f32*)(this_ + 0x264) = lbl_8053BF48;
    *(f32*)(this_ + 0x260) = lbl_8053BF48;
    if (*(u32*)(this_ + 0x90) & 0x100) {
        *(s32*)(this_ + 0x230) = 1;
    }
    if (((LplkVirt*)this_)->v13() != 0) {
        *(s32*)(this_ + 0x230) = 4;
    }
    if (*(u32*)(this_ + 0x90) & 0x400) {
        *(u8*)(this_ + 0x23c) = 0;
        *(f32*)(this_ + 0x14) = lbl_8053BF9C;
    }
    *(s32*)(this_ + 0x24c) = 0;
}

extern const f32 lbl_8053BF30;
struct LplkRandom {
    u32 seed;
    u32 getBits() {
        seed = seed * 0x19660d + 0x3c6ef35f;
        return seed;
    }
    f32 get() {
        union { f32 f; u32 s; } out;
        out.s = (getBits() >> 9) | 0x3f800000;
        return out.f - lbl_8053BF30;
    }
};
struct LplkGame { u8 pad[GAME_RNG_SEED]; LplkRandom rnd; };
extern LplkGame* gGameContext;
static inline void LplkApplyGravity(u8* self, f32 gravity) {
    *(f32*)(self+0x44) -= gravity;
}
static inline s32 LplkRupeeKind(u8* item) {
    u16 type = *(u16*)(item+0x94);
    s32 kind = -1;
    if (type == 0 || type == 3) kind = *(u32*)(item+0x90)&255;
    return kind;
}
static inline f32 LplkRand() {
    u32 multiplier = 0x19660d;
    LplkGame* game = gGameContext;
    union {f32 f; u32 u;} value;
    game->rnd.seed = game->rnd.seed * multiplier + 0x3c6ef35f;
    value.u = (game->rnd.seed >> 9) | 0x3f800000;
    return value.f - lbl_8053BF30;
}
extern const f32 lbl_8053BF34;
extern const f32 lbl_8053BF38;
extern const u16 sLplkKindEffect[4];
extern "C" void Area_TvToGbaPos(void* src, void* dst);
extern "C" void* GetActorPool(void);
extern "C" s32 Actor_Spawn(void* base, u32 fourCC, s32 room, void* pos, s32 kind);
extern "C" char* ActorPool_GetByHandle(void* base, s32 id);
extern "C" void* SpawnParticleEffect(u32 id, void* pos, u32 kind, u32 a, s32 b, u32 c, u32 d, u32 e, f32 scale);
extern "C" void v07__5ActorFv(void* this_);

union LplkRandomFloat { f32 f; u32 u; };

// Random velocity for a dropped rupee: spread sideways, always upwards.
static inline void LplkScatter(JGeometry::TVec3<f32>& vel) {
    LplkRandomFloat ux;
    LplkRandomFloat uy;
    LplkRandomFloat uz;
    LplkGame* gx;
    LplkGame* gy;
    LplkGame* gz;
    f32 one;
    f32 half;
    f32 randZ;
    f32 randY;
    f32 randX;
    f32 x;
    f32 y;
    f32 z;
    gz = gGameContext;
    gz->rnd.seed = gz->rnd.seed * 0x19660d + 0x3c6ef35f;
    uz.u = (gz->rnd.seed >> 9) | 0x3f800000;
    one = lbl_8053BF30;
    half = lbl_8053BF34;
    z = lbl_8053BF38;
    randZ = uz.f;
    randZ -= one;
    z = z * randZ + z;
    gy = gGameContext;
    gy->rnd.seed = gy->rnd.seed * 0x19660d + 0x3c6ef35f;
    uy.u = (gy->rnd.seed >> 9) | 0x3f800000;
    randY = uy.f;
    randY -= one;
    y = half - randY;
    gx = gGameContext;
    gx->rnd.seed = gx->rnd.seed * 0x19660d + 0x3c6ef35f;
    ux.u = (gx->rnd.seed >> 9) | 0x3f800000;
    randX = ux.f;
    randX -= one;
    x = half - randX;
    vel.x = x;
    vel.y = y;
    vel.z = z;
}

#pragma opt_propagation off
/* LPLK dies: lets go of the player it holds, drops the rupees it stole (+0x244) as RUPY actors
   scattered upwards (bigger rupees, and in the GBA world, when spawn flag 0x1000 is set), plays its
   effect and is removed. */
extern "C" void Lplk_Die(char* this_) {
    s32 kind;
    int room;
    JGeometry::TVec3<f32> pos;
    BOOL inGba;
    kind = *(s32*)(this_ + 0x4);
    if ((u8)Player_IsGrabbed(*(s32*)(this_ + 0x238)) != 0) {
        Player_ReleaseGrab(*(s32*)(this_ + 0x238));
    }
    if (*(u32*)(this_ + 0x90) & 0x1000) {
        inGba = TRUE;
        Area_TvToGbaPos(this_ + 0xc, &pos);
        kind = 8;
    } else {
        inGba = FALSE;
        pos.x = *(f32*)(this_ + 0xc);
        pos.y = *(f32*)(this_ + 0x10);
        pos.z = *(f32*)(this_ + 0x14);
    }
    room = kind;
    while (*(s32*)(this_ + 0x244) > 0) {
        if (inGba == 0) {
            if (*(s32*)(this_ + 0x244) >= 200) {
                kind = 3;
                *(s32*)(this_ + 0x244) -= 50;
            } else if (*(s32*)(this_ + 0x244) >= 80) {
                kind = 2;
                *(s32*)(this_ + 0x244) -= 20;
            } else if (*(s32*)(this_ + 0x244) >= 20) {
                kind = 1;
                *(s32*)(this_ + 0x244) -= 5;
            } else {
                kind = 0;
                *(s32*)(this_ + 0x244) -= 1;
            }
        } else {
            if (*(s32*)(this_ + 0x244) >= 200) {
                kind = 4;
                *(s32*)(this_ + 0x244) -= 100;
            } else if (*(s32*)(this_ + 0x244) >= 50) {
                kind = 3;
                *(s32*)(this_ + 0x244) -= 50;
            } else {
                kind = 2;
                *(s32*)(this_ + 0x244) -= 20;
            }
        }
        s32 rupeeId = Actor_Spawn(GetActorPool(), 'RUPY', room, &pos, kind);
        if (rupeeId >= 0) {
            char* rupee = ActorPool_GetByHandle(GetActorPool(), rupeeId);
            if (rupee != 0) {
                JGeometry::TVec3<f32> vel;
                LplkScatter(vel);
                *(JGeometry::TVec3<f32>*)(rupee + 0x3c) = vel;
            }
        }
    }
    SpawnParticleEffect(*(s32*)(this_ + 0x4), this_ + 0xc, sLplkKindEffect[*(u8*)(this_ + 0x234)], 0, 0, 0, 0, 1, lbl_8053BF30);
    *(s32*)(this_ + 0x18c) = 0;
    v07__5ActorFv(this_);
}
#pragma opt_propagation reset
extern "C" void Actor_DrawSobSprite(char* this_, void* anim, s32 idx, u8* tbl, s32 frame, s32 a, s32 b, f32 x, f32 y);
extern const f32 lbl_8053BF3C;
extern u8 sLplkEnemyBoth2SobFile[];
extern u8 sLplkEnemyGcSobFile[];
// First animation frame of each rupee kind (lbl_8049C518): lying, pulled out of the ground, flying.
static s32 sLplkGroundFrame[4] = {0x11, 0x15, 0x19, 0x1d};
static s32 sLplkPullFrame[4] = {0x285, 0x293, 0x28c, 0x29a};
static s32 sLplkFlyFrame[4] = {0x2a1, 0x2a9, 0x2a5, 0x2ad};
#pragma opt_propagation off
/* Draws the LPLK rupee sprite for its state: lying in the ground (0), flying with its offset added to the position (2),
   hidden (4), or being pulled, stretched sideways by up to 1.3x as the rupee count at +0x244 grows. */
extern "C" void Lplk_Draw(char* this_) {
    DrawRec rec;
    f32 scaleMtx[3][4];
    switch (*(s32*)(this_ + 0x230)) {
    case 0:
        Actor_DrawSobSprite(this_, sLplkEnemyBoth2SobFile, *(u8*)(this_ + 0x235) + sLplkGroundFrame[*(u8*)(this_ + 0x234)], rec.ids, 0, 0, 0, 1.0f, 1.0f);
        break;
    case 2:
        *(f32*)(this_ + 0xc) += *(f32*)(this_ + 0x260);
        *(f32*)(this_ + 0x10) += *(f32*)(this_ + 0x264);
        Actor_DrawSobSprite(this_, sLplkEnemyGcSobFile, *(u8*)(this_ + 0x235) + sLplkFlyFrame[*(u8*)(this_ + 0x234)], rec.ids, 7, 0, 0, 1.0f, 1.0f);
        *(f32*)(this_ + 0xc) -= *(f32*)(this_ + 0x260);
        *(f32*)(this_ + 0x10) -= *(f32*)(this_ + 0x264);
        break;
    case 4:
        break;
    default: {
        f32 scale = 1.0f + 0.3f * ((f32)*(s32*)(this_ + 0x244) / 600.0f);
        if (scale > 1.3f) {
            scale = 1.3f;
        }
        scaleMtx[0][3] = 0.0f;
        scaleMtx[1][3] = 0.0f;
        scaleMtx[2][3] = 0.0f;
        scaleMtx[0][0] = scale;
        scaleMtx[0][1] = 0.0f;
        scaleMtx[0][2] = 0.0f;
        scaleMtx[1][0] = 0.0f;
        scaleMtx[1][1] = 1.0f;
        scaleMtx[1][2] = 0.0f;
        scaleMtx[2][0] = 0.0f;
        scaleMtx[2][1] = 0.0f;
        scaleMtx[2][2] = scale;
        rec.w18 = scaleMtx;
        Actor_DrawSobSprite(this_, sLplkEnemyGcSobFile, *(u8*)(this_ + 0x235) + sLplkPullFrame[*(u8*)(this_ + 0x234)], rec.ids, 7, 0, 0, 1.0f, 1.0f);
        break;
    }
    }
}
#pragma opt_propagation reset
extern "C" void detach__5ActorFv(void*);
extern "C" void Actor_FindNearestPlayer(void*,s32,u16*,s32*,f32*,s32*,s32,s32);
extern "C" void Actor_PlaySound(void*,s32,s32);
extern "C" s32 fn_801F3D94(void*,s32);
extern "C" u8 fn_801F305C(void*);
extern "C" Vec* GetPlayerPosition(s32);
extern "C" u8 fn_8022DE10(s32,s32);
extern "C" s32 fn_801F778C(void*,u32,void*,f32*);
extern "C" u8 IsPlayerLinked(s32);
extern "C" s32 GetPlayerLinkTargetIndex(s32);
extern "C" s32 Players_GetForceGems(s32);
extern "C" void fn_802362C4(s32,s32);
extern "C" void* Actor_CreateByID(void*,u32,s32,void*,s32,s32,s32);
extern "C" void Player_AddDisplacement(s32,void*);
extern "C" void HitPlayerGroup(s32,s32,void*,s32);
extern "C" u32 fn_8022C5EC(s32,s32);
extern "C" void Actor_HitOverlappingPlayers(void*,s32,s32,s32);
extern "C" void Actor_ResolveTerrainCollision(void*,s32,s32);
extern const u8 lbl_80539E78[8];
extern const s32 lbl_8049C558[];
extern const s32 lbl_8049C548[];
extern const f32 lbl_8053BF58;
extern const f32 lbl_8053BF5C;
extern const f32 lbl_8053BF60;
extern const f32 lbl_8053BF64;
extern const f32 lbl_8053BF6C;
extern const f32 lbl_8053BF70;
extern const f32 lbl_8053BF74;
extern const f32 lbl_8053BF78;
extern const f32 lbl_8053BF7C;
extern const f32 lbl_8053BF80;
extern const f32 lbl_8053BF84;
extern const f32 lbl_8053BF88;
extern const f32 lbl_8053BF8C;
extern const f32 lbl_8053BF90;
extern const f32 lbl_8053BF94;
extern const u8 lbl_80539E78[8];
extern "C" void fn_800F6D80(u8* self){
JGeometry::TVec3<f32> pos;
JGeometry::TVec2<f32> pos2;
f32 dist;
s32 quad,target;
f32 rupeeDist;
u16 angle;
s32 id,priority,player,amount;
bool grounded;
f32 absY,absX,oldV;
f32 vertical,gravity,zero,dy,py;
f32 px,speed,height;
s32 kind;
angle=0;dist=0.0f;quad=0;target=-1;
Actor_FindNearestPlayer(self,(*(s32*)(self+0x198)),&angle,&quad,&dist,&target,0,0);
++(*(s32*)(self+0x24c));
switch((*(s32*)(self+0x230))){
case 4:if(((LplkVirt*)self)->v11()){(*(s32*)(self+0x230))=0;}break;
case 0:
grounded=false;zero=0.0f;vertical=(*(f32*)(self+0x44))-lbl_8053BF3C;(*(f32*)(self+0x44))=vertical;
if((*(f32*)(self+0x14))<zero){
if(self[0x23c]==0){
Actor_PlaySound(self,0x3000a,0);(*(f32*)(self+0x14))=0.0f;
(*(f32*)(self+0x44))=(lbl_8053BF30-lbl_8053BF58*LplkRand())+lbl_8053BF58;
(*(f32*)(self+0x3c))=lbl_8053BF34-LplkRand();
(*(f32*)(self+0x40))=lbl_8053BF34-LplkRand();
self[0x23c]=1;
}else{(*(f32*)(self+0x44))=0.0f;(*(f32*)(self+0x40))=0.0f;(*(f32*)(self+0x3c))=0.0f;grounded=true;}}
*(JGeometry::TVec3<f32>*)(self+0xc)+=*(JGeometry::TVec3<f32>*)(self+0x3c);
--(*(s32*)(self+0x240));
if((*(s32*)(self+0x240))<=0){++self[0x235];self[0x235]&=3;if(self[0x235]==0){(*(s32*)(self+0x240))=(s32)(lbl_8053BF5C*LplkRand())+60;}else (*(s32*)(self+0x240))=2;}
if(target!=-1 && dist<lbl_8053BF60 && grounded==true){
(*(s32*)(self+0x230))=1;(*(s32*)(self+0x240))=0;
SpawnParticleEffect((*(s32*)(self+0x4)),self+0xc,0x3dc,0,0,0,0,1,lbl_8053BF30);
SpawnParticleEffect((*(s32*)(self+0x4)),self+0xc,sLplkKindEffect[self[0x234]],0,0,0,0,1,lbl_8053BF30);
Actor_PlaySound(self,0x50023,0);}break;
case 1:
*(u32*)(self+0xb0)=0x11101;
if(fn_801F3D94(self,1)!=0)break;if(fn_801F305C(self))break;
++(*(s32*)(self+0x240));if((*(s32*)(self+0x230))==2){self[0x235]=lbl_80539E78[(*(s32*)(self+0x240))/2];if(self[0x235]==255){self[0x235]=0;(*(s32*)(self+0x240))=0;}}else if((*(s32*)(self+0x230))==3){if((*(s32*)(self+0x240))==6){++self[0x235];if(self[0x235]==7)--self[0x235];(*(s32*)(self+0x240))=0;}}else{if((*(s32*)(self+0x240))==6){++self[0x235];if(self[0x235]==7)self[0x235]=0;(*(s32*)(self+0x240))=0;}}
if(target!=-1 && dist<lbl_8053BF64 && !(u8)Player_IsGrabbed(target)){
*(u16*)(self+0x23e)=angle;
absX=__fabsf((*(f32*)(self+0xc))-GetPlayerPosition(target)->x);
dy=GetPlayerPosition(target)->y;absY=(*(f32*)(self+0x10));absY-=dy;absY=__fabsf(absY);
if(absX<lbl_8053BF68 && absY<lbl_8053BF68 && (u8)fn_8022DE10(target,1)==1){
(*(s32*)(self+0x230))=2;(*(s32*)(self+0x238))=target;(*(s32*)(self+0x250))=0;(*(s32*)(self+0x248))=0;(*(s32*)(self+0x240))=0;self[0x235]=0;}
}else{
id=fn_801F778C(GetActorPool(),'RUPY',self+0xc,&rupeeDist);
if(id!=-1){
pos=*(JGeometry::TVec3<f32>*)(ActorPool_GetByHandle(GetActorPool(),id)+0xc);
f32 ang=JMAAtan2Radian(pos.x-(*(f32*)(self+0xc)),pos.y-(*(f32*)(self+0x10)));ang*=lbl_8053BF6C;*(s16*)(self+0x23e)=ang;
if(rupeeDist<lbl_8053BF70){
u8* item=(u8*)ActorPool_GetByHandle(GetActorPool(),id);
kind=LplkRupeeKind(item);
if(kind!=-1){
(*(s32*)(self+0x244))+=lbl_8049C558[kind];
item=(u8*)ActorPool_GetByHandle(GetActorPool(),id);
s32 st=*(s32*)(item+0x230);
if(st==0 || (u32)(st-15)<=1 || (u32)(st-1)<=1 || st==9 || st==13)detach__5ActorFv(item);
}}}else if(((*(s32*)(self+0x24c))&15)==0){*(s16*)(self+0x23e)+=(s32)(lbl_8053BF74*LplkRand())-0x4000;}}
(*(f32*)(self+0xc))+=lbl_8053BF3C*JMASSin(*(s16*)(self+0x23e));
(*(f32*)(self+0x10))+=lbl_8053BF3C*JMASCos(*(s16*)(self+0x23e));break;
case 2:
player=(*(s32*)(self+0x238));if(IsPlayerLinked((*(s32*)(self+0x238))))player=GetPlayerLinkTargetIndex((*(s32*)(self+0x238)));
priority=(*(s32*)(self+0x108));
if(fn_801F305C(self)){
(*(s32*)(self+0x248))+=priority-(*(s32*)(self+0x108));(*(s32*)(self+0x108))=priority;
if(Players_GetForceGems(player)>20){fn_802362C4(player,-20);Actor_CreateByID(GetActorPool(),'GOLD',(*(s32*)(self+0x4)),self+0xc,20,-1,-1);}
if((*(s32*)(self+0x248))>20)Player_ReleaseGrab((*(s32*)(self+0x238)));}
fn_801F3D94(self,1);
++(*(s32*)(self+0x240));if((*(s32*)(self+0x230))==2){self[0x235]=lbl_80539E78[(*(s32*)(self+0x240))/2];if(self[0x235]==255){self[0x235]=0;(*(s32*)(self+0x240))=0;}}else if((*(s32*)(self+0x230))==3){if((*(s32*)(self+0x240))==6){++self[0x235];if(self[0x235]==7)--self[0x235];(*(s32*)(self+0x240))=0;}}else{if((*(s32*)(self+0x240))==6){++self[0x235];if(self[0x235]==7)self[0x235]=0;(*(s32*)(self+0x240))=0;}}
(*(f32*)(self+0x254))=(*(f32*)(self+0xc))-GetPlayerPosition((*(s32*)(self+0x238)))->x;(*(f32*)(self+0x258))=(*(f32*)(self+0x10))-GetPlayerPosition((*(s32*)(self+0x238)))->y;(*(f32*)(self+0x25c))=(*(f32*)(self+0x14))-GetPlayerPosition((*(s32*)(self+0x238)))->z;
Player_AddDisplacement((*(s32*)(self+0x238)),self+0x254);
amount=lbl_8049C548[self[0x234]];
if(((*(s32*)(self+0x24c))&31)==0 && Players_GetForceGems(player)-amount>0){fn_802362C4(player,-amount);(*(s32*)(self+0x244))+=amount;}
if(!(u8)Player_IsGrabbed((*(s32*)(self+0x238)))){
(*(s32*)(self+0x230))=3;(*(s32*)(self+0x240))=0;pos2.x=(*(f32*)(self+0xc));pos2.y=(*(f32*)(self+0x10));HitPlayerGroup((*(s32*)(self+0x238)),0,&pos2,1);}
if(target!=-1){(*(f32*)(self+0x254))=(*(f32*)(self+0xc))-GetPlayerPosition(target)->x;(*(f32*)(self+0x258))=(*(f32*)(self+0x10))-GetPlayerPosition(target)->y;(*(f32*)(self+0x25c))=(*(f32*)(self+0x14))-GetPlayerPosition(target)->z;((JGeometry::TVec3<f32>*)(self+0x254))->normalize();}
speed=lbl_8053BF7C;px=(*(f32*)(self+0x254));px=speed*px+(*(f32*)(self+0xc));(*(f32*)(self+0xc))=px;py=(*(f32*)(self+0x258));py=speed*py+(*(f32*)(self+0x10));(*(f32*)(self+0x10))=py;
zero=0.0f;vertical=(*(f32*)(self+0x44))-lbl_8053BF80;(*(f32*)(self+0x44))=vertical;height=(*(f32*)(self+0x14))+(*(f32*)(self+0x44));(*(f32*)(self+0x14))=height;
if((*(f32*)(self+0x14))<=0.0f){(*(f32*)(self+0x14))=0.0f;(*(f32*)(self+0x44))=lbl_8053BF58;Actor_PlaySound(self,0x50024,0);if(Players_GetForceGems(player)>5){fn_802362C4(player,-5);Actor_CreateByID(GetActorPool(),'GOLD',(*(s32*)(self+0x4)),self+0xc,5,-1,-1);}}
(*(f32*)(self+0x264))=0.0f;(*(f32*)(self+0x260))=0.0f;
if(fn_8022C5EC((*(s32*)(self+0x238)),8))(*(f32*)(self+0x264))=lbl_8053BF84;
else if(fn_8022C5EC((*(s32*)(self+0x238)),4))(*(f32*)(self+0x264))=lbl_8053BF88;
else if(fn_8022C5EC((*(s32*)(self+0x238)),1))(*(f32*)(self+0x260))=lbl_8053BF84;
else if(fn_8022C5EC((*(s32*)(self+0x238)),2))(*(f32*)(self+0x260))=lbl_8053BF88;
break;
case 3:
oldV=(*(f32*)(self+0x44));
if(fn_801F3D94(self,1)!=0 || fn_801F305C(self)){(*(f32*)(self+0x44))=oldV;}
else{
Actor_HitOverlappingPlayers(self,-100,-1,1);
++(*(s32*)(self+0x240));if((*(s32*)(self+0x230))==2){self[0x235]=lbl_80539E78[(*(s32*)(self+0x240))/2];if(self[0x235]==255){self[0x235]=0;(*(s32*)(self+0x240))=0;}}else if((*(s32*)(self+0x230))==3){if((*(s32*)(self+0x240))==6){++self[0x235];if(self[0x235]==7)--self[0x235];(*(s32*)(self+0x240))=0;}}else{if((*(s32*)(self+0x240))==6){++self[0x235];if(self[0x235]==7)self[0x235]=0;(*(s32*)(self+0x240))=0;}}
if(self[0x235]!=0){
if(0.0f==(*(f32*)(self+0x14)) && self[0x235]!=0){
(*(f32*)(self+0x44))=lbl_8053BF8C;Actor_PlaySound(self,0x50025,0);
if((s32)(lbl_8053BF38*LplkRand())<1){
(*(f32*)(self+0x254))=lbl_8053BF58-LplkRand();(*(f32*)(self+0x258))=lbl_8053BF58-LplkRand();
}else{(*(f32*)(self+0x254))=(*(f32*)(self+0xc))-GetPlayerPosition((*(s32*)(self+0x238)))->x;(*(f32*)(self+0x258))=(*(f32*)(self+0x10))-GetPlayerPosition((*(s32*)(self+0x238)))->y;}
(*(f32*)(self+0x25c))=lbl_8053BF90;((JGeometry::TVec3<f32>*)(self+0x254))->normalize();}
(*(f32*)(self+0xc))+=lbl_8053BF94*(*(f32*)(self+0x254));(*(f32*)(self+0x10))+=lbl_8053BF94*(*(f32*)(self+0x258));
}}
zero=0.0f;vertical=(*(f32*)(self+0x44))-lbl_8053BF80;(*(f32*)(self+0x44))=vertical;height=(*(f32*)(self+0x14))+(*(f32*)(self+0x44));(*(f32*)(self+0x14))=height;
if((*(f32*)(self+0x14))<=0.0f){(*(f32*)(self+0x14))=0.0f;(*(f32*)(self+0x44))=0.0f;self[0x235]=0;}break;
}
Actor_ResolveTerrainCollision(self,0,0);
}

// MWCC emits __sinit_LPLK_800F6820_cpp here to initialize the nine shared JAS pools
// and register their destructors once across all translation units.
#include "JSystem/JAudio/JASFakeMatchFSA.h"
