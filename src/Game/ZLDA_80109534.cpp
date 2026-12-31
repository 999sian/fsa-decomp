#include "types.h"
#define GAME_ACTOR_USE_SDK_VEC
#include "Game/Actor.h"
#include "Game/SinitPoolChain.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JMath/JMath.h"
#include "JSystem/JGeometry/Box.h"
#include "Game/ZLDA.h"

extern u8 lbl_8053AA81;
extern const u16 lbl_804642B0[];
extern const f32 lbl_8053C404;
extern const f32 sZldaOne;
static inline f32 zeldaScaledSpeed(const f32 distance) {
    return distance / lbl_8053C404;
}
static inline void zeldaMotionRate(f32* rate, const f32 distance) {
    *rate = distance / lbl_8053C404;
    if (*rate >= sZldaOne) *rate = sZldaOne;
}
static inline u8 zeldaPrepareBox(u8* p, JGeometry::TBox2<f32>& rect, u8 flag) {
    p[0x339] = flag;
    rect.set(*(JGeometry::TBox2<f32>*)(p + 0x60));
    rect.addPos(*(JGeometry::TVec2<f32>*)(p + 0xc));
    if (*(s32*)(p + 0x328) >= 8 || *(s32*)(p + 0x328) <= 4) flag = 0;
    else if (p[0x2f8] != 0) flag = 0;
    return flag;
}
static inline u8 zeldaGroundTile(u16 tile) {
    for (int i = 0; i < 8; i++) {
        if (tile == lbl_804642B0[i]) return 1;
    }
    return 0;
}

extern "C" void* GetActorPool();
extern const f32 lbl_8053C3E4;
extern "C" void AnmSeqCtrl_SetSeq(u8*, s32, s32, s32);
extern "C" void AnmSeqCtrl_SetFrame(u8*, f32);
extern "C" void* GetAreaManager();
extern "C" void fn_802D7704(void*, s32, u8, s32);
extern "C" s32 Player_GetFacingByIndex(s32);
extern "C" void fn_80230AD4(s32);
extern "C" void fn_80230224(s32, s32);
extern "C" void fn_8023764C(s32, s32);
extern "C" void PlayMenuSound(void*, s32, s8);
extern "C" void Players_SetAllHoldMode(s32);
extern "C" void Players_TryHoldAll();
extern "C" void fn_800FE3EC(void*, s32, void*, s32);
extern "C" void SpawnParticleEffect(s32, void*, s32, s32, s32, s32, s32, s32, f32);
extern "C" void* gSoundMgr;
extern "C" u8* gGameContext;
extern "C" u8 lbl_8053AA80;
extern "C" s32 ActorPool_FindFirstOfType(void*, u32);
extern "C" void* ActorPool_GetByHandle(void*, s32);
extern "C" void Actor_GetHitBox(void*, f32*);
extern int __float_epsilon[];
extern const f32 lbl_8053C3E0;
extern const f32 lbl_8053C3EC;
extern const f32 lbl_8053C3F0;
extern const f32 lbl_8053C400;
extern const f32 lbl_8053C410;
extern const f32 lbl_8053C414;
extern const f32 lbl_8053C418;
extern const f32 lbl_8053C3FC;
extern const f32 sZldaMaxAlpha;
extern const f32 lbl_8053C420;
extern const f32 lbl_8053C424;
extern const f32 sZldaOne;
extern "C" const char sZldaEnemyBoth2SobPath[];
extern "C" void v06__5ActorFv(void* self);
extern "C" void Actor_DrawSobSprite(void* self, const char* p, s32 a, void* tbl, s32 b, s32 c, s32 d, f32 e, f32 f);
extern "C" s32 Actor_CreateByID(void* mgr, u32 name, u32 id, void* pos, u32 arg5, s32 arg6, s32 arg7);
struct ZldaDrawParam {
    ZldaDrawParam() : m40(-1), m44(-1) {
        for (u8 i = 0; i < 16; i++) {
            mIdx[i] = i;
        }
    }
    void reset() {
        m40 = -1;
        m44 = 0;
        mMtx = NULL;
        m4C = 0;
        m4D = 0;
        m4E = 0;
        m4F = 1;
        m50 = 1;
        m51 = 0;
        m52 = 0;
        m53 = 0;
        m54 = 0;
        m55 = 0;
        m56 = 1;
        m58 = 3;
        m5C = 1;
        m5D = 0;
        m5E = 0;
        m60 = -1;
        m64 = 0;
        m68 = 2;
    }
    u8 mIdx[16];
    s32 m40;
    s32 m44;
    f32 (*mMtx)[4];
    u8 m4C, m4D, m4E, m4F, m50, m51, m52, m53, m54, m55, m56;
    s32 m58;
    u8 m5C, m5D, m5E;
    s32 m60;
    s32 m64;
    s32 m68;
};
extern "C" void fn_80109534(u8* this_) {
    if (*(s32*)(this_ + 0x310) < 0) {
        s32 id = Actor_CreateByID(GetActorPool(), 0x4C494D54, *(u32*)(this_ + 4), this_ + 0xC, 0, -1, -1);
        *(s32*)(this_ + 0x310) = id;
        if (*(s32*)(this_ + 0x310) < 0) {
            return;
        }
    }
    u8* o = (u8*)ActorPool_GetByHandle(GetActorPool(), *(s32*)(this_ + 0x310));
    if (o == 0) {
        *(s32*)(this_ + 0x310) = -1;
    } else {
        if (*(u8*)(this_ + 0x2f8) != 0 || *(s32*)(this_ + 0x328) == 0xc) {
            *(u8*)(o + 0x11d) = 1;
        } else {
            *(u8*)(o + 0x11d) = 0;
        }
        switch (*(s32*)(this_ + 0x328)) {
        case 0xc:
            if (*(s32*)(this_ + 0x358) < 8) {
                s32 v = *(s32*)(this_ + 0x108) + 2;
                *(s32*)(o + 0x250) = *(s32*)(this_ + 0x198);
                *(f32*)(o + 0x254) = lbl_8053C3FC;
                *(s32*)(o + 0x24c) = v;
            } else if (*(s32*)(this_ + 0x358) < 0xc) {
                s32 v = *(s32*)(this_ + 0x108);
                *(s32*)(o + 0x250) = *(s32*)(this_ + 0x198);
                *(f32*)(o + 0x254) = lbl_8053C3FC;
                *(s32*)(o + 0x24c) = v;
            } else {
                *(u8*)(o + 0x11d) = 0;
            }
            break;
        default: {
            s32 v = *(s32*)(this_ + 0x108);
            if (v != 0) {
                if (v == 4) {
                    *(s32*)(o + 0x250) = *(s32*)(this_ + 0x198);
                    *(f32*)(o + 0x254) = lbl_8053C3FC;
                    *(s32*)(o + 0x24c) = v;
                } else if (*(s32*)(this_ + 0x30c) < 0x2d && *(u8*)(this_ + 0x2f8) != 0) {
                    *(s32*)(o + 0x250) = *(s32*)(this_ + 0x198);
                    *(f32*)(o + 0x254) = lbl_8053C3FC;
                    *(s32*)(o + 0x24c) = v + 2;
                } else {
                    *(s32*)(o + 0x250) = *(s32*)(this_ + 0x198);
                    *(f32*)(o + 0x254) = lbl_8053C3FC;
                    *(s32*)(o + 0x24c) = v;
                }
            }
            break;
        }
        }
    }
}

// Enter Zelda's next state, applying its animation, effects, and actor changes.
extern "C" s32 fn_801096C8(u8* zelda, u32 nextState) {
    Actor* actor = (Actor*)zelda;
    JGeometry::TVec3<f32> spawnPosition;
    JGeometry::TVec3<f32> effectPosition;
    JGeometry::TVec3<f32> departureEffectPosition;
    JGeometry::TVec3<f32> arrivalEffectPosition;
    s32 actorHandle;
    *(u32*)(zelda + 0x32c) = *(u32*)(zelda + 0x328);
    *(u32*)(zelda + 0x328) = nextState;
    zelda[0x338] = 0;
    switch (nextState) {
    case 0: return 0;
    case 1:
        zelda[0x338] = 1;
        AnmSeqCtrl_SetSeq(zelda + 0x33c, 7, 2, 0);
        break;
    case 5: {
        actorHandle = actor->field_16C;
        if (actorHandle != -1) fn_802D7704(GetAreaManager(), actorHandle, actor->field_1A8, (s32)actor->mRoom);
        AnmSeqCtrl_SetSeq(zelda + 0x33c, 2, 2, 0);
        break;
    }
    case 6:
        AnmSeqCtrl_SetSeq(zelda + 0x33c, 2, 2, 0);
        break;
    case 7: {
        departureEffectPosition = *(JGeometry::TVec3<f32>*)(zelda + 0xc);
        departureEffectPosition.y += lbl_8053C3E4;
        SpawnParticleEffect((s32)actor->mRoom, &departureEffectPosition, 0x33a, 0, 0, 0, 0, 1, sZldaOne);
        AnmSeqCtrl_SetSeq(zelda + 0x33c, 9, 0, 0);
        break;
    }
    case 8: {
        arrivalEffectPosition = *(JGeometry::TVec3<f32>*)(zelda + 0xc);
        arrivalEffectPosition.y += lbl_8053C3E4;
        SpawnParticleEffect((s32)actor->mRoom, &arrivalEffectPosition, 0x33a, 0, 0, 0, 0, 1, sZldaOne);
        AnmSeqCtrl_SetSeq(zelda + 0x33c, 2, 2, 0);
        break;
    }
    case 9:
        AnmSeqCtrl_SetSeq(zelda + 0x33c, Player_GetFacingByIndex(*(s32*)(zelda + 0x300)), 2, 0);
        break;
    case 10:
        AnmSeqCtrl_SetSeq(zelda + 0x33c, Player_GetFacingByIndex(*(s32*)(zelda + 0x300)), 2, 0);
        break;
    case 11:
        AnmSeqCtrl_SetSeq(zelda + 0x33c, *(s32*)(zelda + 0x98) + 10, 0, 0);
        zelda[0x2f8] = 1;
        break;
    case 12:
        AnmSeqCtrl_SetSeq(zelda + 0x33c, 4, 0, 0);
        PlayMenuSound(gSoundMgr, 10, (s8)*(s32*)(zelda + 0x300));
        for (s32 playerIndex = 0; playerIndex < 4; ++playerIndex) fn_80230AD4(playerIndex);
        break;
    case 13: {
        for (s32 playerIndex = 0; playerIndex < 4; ++playerIndex) {
            fn_80230224(playerIndex, 0);
            if (gGameContext[0x82] & (u8)(1 << playerIndex)) fn_8023764C(playerIndex, 0);
        }
        actorHandle = *(s32*)(zelda + 0x310);
        if (actorHandle >= 0) {
            u8* limiter = (u8*)ActorPool_GetByHandle(GetActorPool(), actorHandle);
            if (limiter && *(u32*)(limiter + 0x1a0) == 'LIMT') limiter[0x11c] = 0;
        }
        *(s32*)(zelda + 0x308) = 0;
        *(s32*)(zelda + 0x310) = -1;
        return 1;
    }
    case 14:
        AnmSeqCtrl_SetSeq(zelda + 0x33c, 2, 2, 0);
        lbl_8053AA80 = 0;
        actor->mHealth = 4;
        zelda[0x2f8] = 1;
        *(s32*)(zelda + 0x30c) = 0;
        *(s32*)(zelda + 0x310) = Actor_CreateByID(GetActorPool(), 'LIMT', actor->mRoom, zelda + 0xc, 0, -1, -1);
        break;
    case 15: {
        if (*(s32*)(zelda + 0x2fc) > 0 && *(s32*)(zelda + 0x320) == 0) {
            spawnPosition = *(JGeometry::TVec3<f32>*)(zelda + 0xc);
            fn_800FE3EC(zelda + 0x230, *(s32*)(zelda + 0x2fc), &spawnPosition, (s32)actor->mRoom);
        }
        Players_TryHoldAll();
        effectPosition = *(JGeometry::TVec3<f32>*)(zelda + 0xc);
        effectPosition.y += lbl_8053C3E4;
        SpawnParticleEffect((s32)actor->mRoom, &effectPosition, 0x33a, 0, 0, 0, 0, 1, sZldaOne);
        break;
    }
    case 16:
        Players_SetAllHoldMode(0);
        AnmSeqCtrl_SetSeq(zelda + 0x33c, 7, 2, 0);
        zelda[0x338] = 1;
        *(s32*)(zelda + 0x318) = 0;
        break;
    case 17:
        zelda[0x338] = 1;
        break;
    default: return 0;
    }
    AnmSeqCtrl_SetFrame(zelda + 0x33c, lbl_8053C3E0);
    return 1;
}

extern "C" s32 ZLDA_GetPushFromCIRC(char* self, f32* push) {
    // Compute a push away from CIRC when its expanded hit box overlaps Zelda.
    push[2] = 0.0f;
    push[1] = 0.0f;
    push[0] = 0.0f;
    s32 circHandle = ActorPool_FindFirstOfType(GetActorPool(), 0x43495243);
    if (circHandle < 0) return 0;
    char* circ = (char*)ActorPool_GetByHandle(GetActorPool(), circHandle);
    if (circ == 0) return 0;
    if (*(u8*)(circ + 0x11c) == 0) return 0;
    if (*(s32*)(self + 4) != *(s32*)(circ + 4)) return 0;
    JGeometry::TBox2<f32> box;
    JGeometry::TBox2<f32> circBox;
    Actor_GetHitBox(self, (f32*)&box);
    Actor_GetHitBox(circ, (f32*)&circBox);
    circBox.i.add(JGeometry::TVec2<f32>(-16.0f, -16.0f));
    circBox.f.add(JGeometry::TVec2<f32>(16.0f, 16.0f));
    JGeometry::TBox2<f32> overlap(box);
    if (overlap.intersect(circBox)) {
        JGeometry::TVec3<f32> circPos;
        circPos = *(JGeometry::TVec3<f32>*)(circ + 0xc);
        f32 dx = *(f32*)(self + 0xc) - circPos.x;
        f32 dy = *(f32*)(self + 0x10) - circPos.y;
        push[0] = dx;
        push[1] = dy;
        push[2] = 0.0f;
        ((JGeometry::TVec3<f32>*)push)->normalize();
        ((JGeometry::TVec3<f32>*)push)->scale(lbl_8053C418);
        return 1;
    }
    return 0;
}

static inline f32 sinDegree(f32 x) {
    if (x < 0.0f) {
        return -JMath::sincosTable_.mTable[(s32)(-(2048.0f / 360.0f) * x) & 2047].first;
    }
    return JMath::sincosTable_.mTable[(s32)((2048.0f / 360.0f) * x) & 2047].first;
}

// Draw Zelda's current animation frame, pulsing the sprite alpha while she flashes.
extern "C" void ZLDA_Draw(ZldaSpriteState* zelda) {
    v06__5ActorFv(zelda);
    ZldaDrawParam params;
    params.reset();
    if (zelda->flashing != 0) {
        f32 phase = (f32)(zelda->flashTimer * 60);
        ((u8*)&params.m40)[3] = (u8)(s32)(sZldaMaxAlpha * sinDegree(phase));
    }
    if (zelda->variant == 0) {
        Actor_DrawSobSprite(zelda, sZldaEnemyBoth2SobPath, zelda->frame + ZLDA_SPRITE_BASE,
                            &params, ZLDA_DRAW_FLAGS, 0, 0, sZldaOne, sZldaOne);
    } else {
        Actor_DrawSobSprite(zelda, sZldaEnemyBoth2SobPath, zelda->frame + ZLDA_ALT_SPRITE_BASE,
                            &params, ZLDA_DRAW_FLAGS, 0, 0, sZldaOne, sZldaOne);
    }
}

extern "C" void v03__5ActorFv(void* self);
extern "C" s32 fn_801F26CC(void*,const void*);
extern "C" void Players_OfferInteractionInArea(void*,s32,s32,s32,s32);
extern "C" s32 Talk_GetRequestingPlayer(s32);
extern "C" u32 fn_8022C5EC(s32,u32);
extern "C" u8 Msg_OpenMessage(s32,s32,s32,s32,void*,s32);
extern "C" void PlayerMgr_OfferInteraction(s32,s32,s32,s32,s32);
extern "C" void Actor_FindNearestPlayer(void*,s32,void*,s32*,f32*,s32*,s32,s32);
extern "C" u8 IsPlayerLinked(s32);
extern "C" void fn_8022FF8C(s32,void*,s32,s32,s32,s32);
extern "C" u8 Talk_IsFinished(s32,s32);
extern "C" void Camera_AddFocusPoint(void*,void*);
extern "C" u8 fn_8022D75C(s32);
extern "C" s32 fn_8023E10C(s32);
extern "C" s32 GetPlayerRoom(s32);
extern "C" u8 fn_802DCD0C(void*);
extern "C" void ApproachByStep(f32*,f32,f32);
extern "C" void* GetPlayerPosition(s32);
extern "C" u8 fn_801D208C(void*);
extern "C" void fn_801D1C18(void*);
extern "C" s32 RailRing_CalcVelocity(void*,void*,void*,s32*,s16*,s32,f32);
extern "C" s32 ClassifyBamAngleToQuadrant(u16);
extern "C" void Players_RegisterArea(void*,s32,s32);
extern "C" u32 fn_8022C52C(s32,u32);
extern "C" u16 getMapCellType(void*,s32);
extern "C" void Actor_ResolveTerrainCollision(void*,void*,s32);
extern "C" u8* gGraphicsMgr;
extern const char lbl_80464204[];
extern const u16 lbl_804642B0[];
extern const f32 lbl_8053C430;
extern const f32 lbl_8053C434;
extern const f32 lbl_8053C438;
extern const f32 lbl_8053C404;
extern const f32 lbl_8053C408;
extern const f32 lbl_8053C40C;
extern const f32 lbl_8053C3F4;
extern const f32 lbl_8053C3F8;
#pragma opt_common_subs off
extern "C" void fn_80109FA4(u8* p) {
 JGeometry::TBox2<f32> rect;
 JGeometry::TVec3<f32> probe;
 JGeometry::TVec3<f32> push;
 JGeometry::TVec3<f32> create;
 JGeometry::TVec3<f32> interact;
 JGeometry::TVec3<f32> interact16;
 JGeometry::TVec3<f32> interact5;
 JGeometry::TBox2<f32> rect5;
 JGeometry::TVec3<f32> pos4;
 JGeometry::TVec3<f32> pos9;
 JGeometry::TVec3<f32> pos10;
 JGeometry::TVec3<f32> railPos;
 JGeometry::TVec3<f32> railVel;
 f32 distance1;
 s32 unk1, anim1;
 f32 distance2;
 s32 unk2, anim2, room, face;
 u16 angle2;
 s16 angle;
 s32 player;
 u8 canHit;
 v03__5ActorFv(p);
 (*(f32*)(p+0x330))=sZldaOne;
 canHit=zeldaPrepareBox(p,rect,1);
 if(canHit && fn_801F26CC(p,lbl_80464204)>=0) {
   (*(s32*)(p+0x108))-=2;
   if((*(s32*)(p+0x108))>0) fn_801096C8(p,11);
 }
 if((*(s32*)(p+0x328))>=5 && (*(s32*)(p+0x328))<=7){
   rect5.set(*(JGeometry::TBox2<f32>*)(p+0x60));rect5.addPos(*(JGeometry::TVec2<f32>*)(p+0xc));
   Players_OfferInteractionInArea(&rect5,(*(s32*)(p+4)),(*(s32*)(p+0x198)),0,0);
   player=Talk_GetRequestingPlayer((*(s32*)(p+0x198)));
   if(player<0) player=-1;
   else if(!(gGameContext[0x82]&(u8)(1<<player))) player=-1;
   else if(!fn_8022C5EC(player,0x120)) player=-1;
   else {s32 handleinteract5=*(s32*)(p+0x198); s32 roominteract5=*(s32*)(p+4);interact5=(*(JGeometry::TVec3<f32>*)(p+0xc));if(!Msg_OpenMessage(player,0x170,handleinteract5,roominteract5,&interact5,0x20)) player=-1;}
   if(player>=0){(*(s32*)(p+0x304))=player;fn_801096C8(p,3);}
 }
 if((*(u8*)(p+0x2f8))){
   (*(s32*)(p+0x30c))++;
   if((*(s32*)(p+0x30c))>=300){(*(u8*)(p+0x2f8))=0;(*(s32*)(p+0x30c))=0;}
 }
 switch((*(s32*)(p+0x328))){
 case 0:
   if((*(s32*)(p+0x2fc))>0 && (*(s32*)(p+0x320))==1){create=(*(JGeometry::TVec3<f32>*)(p+0xc));fn_800FE3EC(p+0x230,(*(s32*)(p+0x2fc)),&create,(*(s32*)(p+4)));}
   fn_801096C8(p,1);break;
 case 1:
   if(lbl_8053AA81){
      if((*(s32*)(p+0x328))==1){
        PlayerMgr_OfferInteraction(0,(*(s32*)(p+4)),(*(s32*)(p+0x198)),0,0);
        if(Talk_GetRequestingPlayer((*(s32*)(p+0x198)))>=0){
          s32 handlepos4=*(s32*)(p+0x198); s32 roompos4=*(s32*)(p+4);pos4=(*(JGeometry::TVec3<f32>*)(p+0xc));
          if(Msg_OpenMessage(0,0x170,handlepos4,roompos4,&pos4,0x28)){lbl_8053AA81=0;fn_801096C8(p,4);}
        }
      }
   }else{
     Actor_FindNearestPlayer(p,(*(s32*)(p+0x198)),&face,&anim1,&distance1,&unk1,0,1);
     if(anim1>=0 && !(distance1>lbl_8053C430)){
       switch((*(s32*)(p+0x328))){case 1:
         if(anim1>=0 && anim1+5!=(*(s32*)(p+0x344))){AnmSeqCtrl_SetSeq(p+0x33c,anim1+5,2,0);AnmSeqCtrl_SetFrame(p+0x33c,lbl_8053C3E0);}
         break;default:break;
       }
     }
     switch((*(s32*)(p+0x320))){
     case 0:
       Players_OfferInteractionInArea(&rect,(*(s32*)(p+4)),(*(s32*)(p+0x198)),1,0);
       player=Talk_GetRequestingPlayer((*(s32*)(p+0x198)));
       if(player>=0 && !IsPlayerLinked(player)){
         s32 handleinteract=*(s32*)(p+0x198); s32 roominteract=*(s32*)(p+4);interact=(*(JGeometry::TVec3<f32>*)(p+0xc));
         if(Msg_OpenMessage(player,0x230,handleinteract,roominteract,&interact,0x28)){(*(s32*)(p+0x300))=player;fn_801096C8(p,2);}
       }break;
     case 1:break;
     }
   }break;
 case 2:
   fn_8022FF8C((*(s32*)(p+0x300)),&rect,(*(s32*)(p+4)),(*(s32*)(p+0x198)),1,0);
   if(Talk_IsFinished((*(s32*)(p+0x300)),(*(s32*)(p+0x198)))) fn_801096C8(p,5);
   break;
 case 3:
   fn_8022FF8C((*(s32*)(p+0x304)),&rect,(*(s32*)(p+4)),(*(s32*)(p+0x198)),1,0);
   if(Talk_IsFinished((*(s32*)(p+0x304)),(*(s32*)(p+0x198)))) fn_801096C8(p,(*(s32*)(p+0x32c)));
   break;
 case 4:{
   Camera_AddFocusPoint(*(void**)(gGraphicsMgr+0x24),p+0xc);
   u8* c=*(u8**)(gGraphicsMgr+0x24);
   if(!c[0x840]){
     c[0x840]=1;*(f32*)(c+0x844)=*(f32*)(c+0x84c)=(*(f32*)(p+0xc));*(f32*)(c+0x848)=*(f32*)(c+0x850)=(*(f32*)(p+0x10));
     *(f32*)(c+0x854)=lbl_8053C434;*(f32*)(c+0x1d4)=lbl_8053C438;*(f32*)(c+0x1d8)=lbl_8053C438;
   }
   PlayerMgr_OfferInteraction(0,(*(s32*)(p+4)),(*(s32*)(p+0x198)),0,0);
   if(Talk_IsFinished(0,(*(s32*)(p+0x198)))){lbl_8053AA81=0;fn_801096C8(p,1);}
 }break;
 case 5:{
   if((*(s32*)(p+0x300))<0){fn_801096C8(p,1);break;}
   if((u8)((Actor*)p)->v11()){fn_801096C8(p,15);break;}
   player=(*(s32*)(p+0x300));
   if(player<0) break;
   if(fn_802DCD0C(GetAreaManager())){fn_801096C8(p,9);break;}
   if(fn_8022D75C(player)){
      if(fn_8023E10C(player)==8){fn_801096C8(p,7);break;}
      (*(s32*)(p+4))=GetPlayerRoom(player);(*(u8*)(p+0x339))=0;fn_801096C8(p,10);break;
   }
   angle2=0;anim2=0;unk2=0;distance2=lbl_8053C3E0;
   Actor_FindNearestPlayer(p,(*(s32*)(p+0x198)),&angle2,&anim2,&distance2,&unk2,player,2);
   if(distance2>=lbl_8053C400) ApproachByStep((f32*)(p+0x334),lbl_8053C404,lbl_8053C408);
   else ApproachByStep((f32*)(p+0x334),lbl_8053C3E0,lbl_8053C40C);
   (*(f32*)(p+0x3c))=(*(f32*)(p+0x334))*JMath::sincosTable_.sinShort(angle2);
   (*(f32*)(p+0x40))=(*(f32*)(p+0x334))*JMath::sincosTable_.cosShort(angle2);
   (*(JGeometry::TVec3<f32>*)(p+0xc)).add((*(JGeometry::TVec3<f32>*)(p+0x3c)));
   (*(f32*)(p+0x330))=zeldaScaledSpeed(PSVECMag((Vec*)(p+0x3c)));
 if((*(f32*)(p+0x330))>=sZldaOne) (*(f32*)(p+0x330))=sZldaOne;
   if(anim2>=0 && anim2!=(*(s32*)(p+0x344))){AnmSeqCtrl_SetSeq(p+0x33c,anim2,2,0);AnmSeqCtrl_SetFrame(p+0x33c,lbl_8053C3E0);}
   break;}
 case 7:
   if((*(s32*)(p+0x300))<0) fn_801096C8(p,1);
   if(!fn_8022D75C((*(s32*)(p+0x300))) && (*(s32*)(p+4))==GetPlayerRoom((*(s32*)(p+0x300)))) fn_801096C8(p,8);
   break;
 case 8:
   if((*(s32*)(p+0x300))<0) fn_801096C8(p,1);
   (*(s32*)(p+0x314))++;if((*(s32*)(p+0x314))>=15){(*(s32*)(p+0x314))=0;fn_801096C8(p,5);}break;
 case 9:
   if((*(s32*)(p+0x300))>=0){
     (*(u8*)(p+0x339))=0;pos9=*(JGeometry::TVec3<f32>*)GetPlayerPosition((*(s32*)(p+0x300)));(*(s32*)(p+0x98))=Player_GetFacingByIndex((*(s32*)(p+0x300)));
     switch((*(s32*)(p+0x98))){case 0:pos9.x-=lbl_8053C3EC;break;case 1:pos9.x+=lbl_8053C3EC;break;case 2:pos9.y-=lbl_8053C3EC;break;case 3:pos9.y+=lbl_8053C3EC;break;}
     (*(f32*)(p+0x330))=lbl_8053C3F0;
     ApproachByStep((f32*)(p+0xc),pos9.x,lbl_8053C3F8);ApproachByStep((f32*)(p+0x10),pos9.y,lbl_8053C3F8);
   }
   if(!fn_802DCD0C(GetAreaManager())) fn_801096C8(p,5);break;
 case 10:
   (*(s32*)(p+4))=GetPlayerRoom((*(s32*)(p+0x300)));
   if((*(s32*)(p+0x300))>=0){
     (*(u8*)(p+0x339))=0;pos10=*(JGeometry::TVec3<f32>*)GetPlayerPosition((*(s32*)(p+0x300)));(*(s32*)(p+0x98))=Player_GetFacingByIndex((*(s32*)(p+0x300)));
     switch((*(s32*)(p+0x98))){case 0:pos10.x-=lbl_8053C3EC;break;case 1:pos10.x+=lbl_8053C3EC;break;case 2:pos10.y-=lbl_8053C3EC;break;case 3:pos10.y+=lbl_8053C3EC;break;}
     (*(f32*)(p+0x330))=lbl_8053C3F0;
     player=fn_8023E10C((*(s32*)(p+0x300)));
     s32 actual=GetPlayerRoom((*(s32*)(p+0x300)));
     if(actual==player) (*(JGeometry::TVec3<f32>*)(p+0xc)).set(pos10);
     else{ApproachByStep((f32*)(p+0xc),pos10.x,lbl_8053C3F4);ApproachByStep((f32*)(p+0x10),pos10.y,lbl_8053C3F4);}
   }
   if(!fn_8022D75C((*(s32*)(p+0x300)))) fn_801096C8(p,5);break;
 case 11:if(fn_801D208C(p+0x33c)) fn_801096C8(p,(*(s32*)(p+0x32c)));break;
 case 12:if(fn_801D208C(p+0x33c)){(*(s32*)(p+0x308))++;if((*(s32*)(p+0x308))>=90) fn_801096C8(p,13);}break;
 case 13:fn_801D1C18(p+0x33c);if(lbl_8053AA80)fn_801096C8(p,14);break;
 case 14:if((*(s32*)(p+0x300))<0)fn_801096C8(p,1);else fn_801096C8(p,5);break;
 case 15:{
   (*(s32*)(p+0x318))++;
   if((*(s32*)(p+0x318))<15){
     u8 done;
     if((*(s32*)(p+0x2fc))<=0) done=1;
     else {
       angle=0;railVel.setAll(lbl_8053C3E0);room=(*(s32*)(p+4));railPos=(*(JGeometry::TVec3<f32>*)(p+0xc));
       if(RailRing_CalcVelocity(p+0x230,&railPos,&railVel,&room,&angle,0x200,sZldaOne)==3) done=1;
       else{
         (*(JGeometry::TVec3<f32>*)(p+0x3c)).set(railVel);(*(JGeometry::TVec3<f32>*)(p+0xc)).add((*(JGeometry::TVec3<f32>*)(p+0x3c)));
         s32 q=ClassifyBamAngleToQuadrant((u16)angle);
         if(q>=0 && q!=(*(s32*)(p+0x344))){AnmSeqCtrl_SetSeq(p+0x33c,q,2,0);AnmSeqCtrl_SetFrame(p+0x33c,lbl_8053C3E0);}
         done=0;
       }
     }
     if(done)fn_801096C8(p,16);
   }
 }break;
 case 16:{
   Players_OfferInteractionInArea(&rect,(*(s32*)(p+4)),(*(s32*)(p+0x198)),1,0);
   (*(s32*)(p+0x31c))=Talk_GetRequestingPlayer((*(s32*)(p+0x198)));
   if((*(s32*)(p+0x31c))>=0 && (gGameContext[0x82]&(u8)(1<<(*(s32*)(p+0x31c))))){
     s32 handleinteract16=*(s32*)(p+0x198); s32 roominteract16=*(s32*)(p+4);interact16=(*(JGeometry::TVec3<f32>*)(p+0xc));
     if(Msg_OpenMessage((*(s32*)(p+0x31c)),0x16e,handleinteract16,roominteract16,&interact16,0x28))fn_801096C8(p,17);
   }break;}
 case 17:
   fn_8022FF8C((*(s32*)(p+0x31c)),&rect,(*(s32*)(p+4)),(*(s32*)(p+0x198)),1,0);
   if(Talk_IsFinished((*(s32*)(p+0x31c)),(*(s32*)(p+0x198))))fn_801096C8(p,16);break;
 }
 if((*(u8*)(p+0x338)))Players_RegisterArea(&rect,(*(s32*)(p+4)),(*(s32*)(p+0x198)));
 if((*(u8*)(p+0x339)) && !fn_8022C52C((*(s32*)(p+0x300)),0x400)){
   u16 tile=getMapCellType(p+0xc,(*(s32*)(p+4)));
   u8 found=zeldaGroundTile(tile);
   if(!found)Actor_ResolveTerrainCollision(p,&probe,0);
 }
 push.setAll(lbl_8053C3E0);
 if((u8)ZLDA_GetPushFromCIRC((char*)p,(f32*)&push))(*(JGeometry::TVec3<f32>*)(p+0xc)).add(push);
 (*(f32*)(p+0x36c))=(*(f32*)(p+0x330));fn_801D1C18(p+0x33c);fn_80109534(p);
 Camera_AddFocusPoint(*(void**)(gGraphicsMgr+0x24),p+0xc);
 if((*(s32*)(p+0x108))==0 && (*(s32*)(p+0x328))<12 && !(*(u8*)(p+0x2f8)))fn_801096C8(p,12);
}
#pragma opt_common_subs reset
extern "C" void v01__5ActorFv(void* this_);
extern "C" void AnmSeqCtrl_SetSequenceTable(u8* a, const char* b, s32 c);
extern "C" void AnmSeqCtrl_SetSeq(u8* a, s32 b, s32 c, s32 d);
extern "C" void AnmSeqCtrl_SetFrame(u8* a, f32 b);
extern "C" void* GetAreaManager(void);
extern "C" void fn_802D7440(void* a, s32 b);
extern "C" void* GetActorPool(void);
extern "C" s32 Actor_CreateByID(void* mgr, u32 name, u32 id, void* pos, u32 arg5, s32 arg6, s32 arg7);
extern "C" const char lbl_8049CEA8[];
extern "C" const char lbl_8049CE70[];
extern "C" const f32 lbl_8053C3E0;
extern "C" const f32 lbl_8053C43C;
extern "C" const f32 lbl_8053C440;
extern "C" void fn_8010AE10(u8* this_) {
    v01__5ActorFv(this_);
    *(s32*)(this_ + 0x320) = *(s32*)(this_ + 0x90) & 0x1f;
    *(s32*)(this_ + 0x324) = (*(s32*)(this_ + 0x90) >> 4) & 0x1f;
    *(s32*)(this_ + 0x2fc) = (*(s32*)(this_ + 0x90) >> 8) & 0xff;
    *(f32*)(this_ + 0x60) = lbl_8053C43C;
    *(f32*)(this_ + 0x64) = lbl_8053C43C;
    *(f32*)(this_ + 0x68) = lbl_8053C440;
    *(f32*)(this_ + 0x6C) = lbl_8053C440;
    *(f32*)(this_ + 0x70) = lbl_8053C43C;
    *(f32*)(this_ + 0x74) = lbl_8053C43C;
    *(f32*)(this_ + 0x78) = lbl_8053C440;
    *(f32*)(this_ + 0x7C) = lbl_8053C440;
    *(f32*)(this_ + 0x80) = lbl_8053C43C;
    *(f32*)(this_ + 0x84) = lbl_8053C43C;
    *(f32*)(this_ + 0x88) = lbl_8053C440;
    *(f32*)(this_ + 0x8C) = lbl_8053C440;
    *(s32*)(this_ + 0x108) = 4;
    *(s32*)(this_ + 0xB8) = 2;
    *(u8*)(this_ + 0x11E) = 1;
    if (*(s32*)(this_ + 0x320) == 0) {
        AnmSeqCtrl_SetSequenceTable(this_ + 0x33C, lbl_8049CEA8, 0xe);
    } else {
        AnmSeqCtrl_SetSequenceTable(this_ + 0x33C, lbl_8049CE70, 0xe);
    }
    AnmSeqCtrl_SetSeq(this_ + 0x33C, 2, 2, 0);
    AnmSeqCtrl_SetFrame(this_ + 0x33C, lbl_8053C3E0);
    fn_802D7440(GetAreaManager(), 0);
    s32 id = Actor_CreateByID(GetActorPool(), 0x4C494D54, *(u32*)(this_ + 4), this_ + 0xC, 0, -1, -1);
    *(s32*)(this_ + 0x310) = id;
}

extern "C" void __dt__5ActorFv(void* this_, int flag);
extern "C" void __dl__FPv(void* p);
extern "C" void __ct__5ActorFv(void* this_);
extern "C" void fn_801D267C(void* anim);
extern void* lbl_8049CEE0[];
extern void* lbl_8049CC34[];
extern u8 lbl_8053AA81;
extern const f32 sZldaOne;
extern "C" void* fn_8010AF3C(u8* self, s16 deleting) {
    if (self) {
        *(void***)(self) = lbl_8049CEE0;
        lbl_8053AA81 = 0;
        if (self + 0x33c) {
            if (self + 0x360) {
                *(void***)(self + 0x360) = lbl_8049CC34;
            }
        }
        __dt__5ActorFv(self, 0);
        if (deleting > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

extern "C" void* fn_8010AFC4(u8* self) {
    __ct__5ActorFv(self);
    *(void***)(self) = lbl_8049CEE0;
    *(u8*)(self + 0x2f8) = 0;
    *(s32*)(self + 0x2fc) = 0;
    *(s32*)(self + 0x300) = -1;
    *(s32*)(self + 0x304) = -1;
    *(s32*)(self + 0x308) = 0;
    *(s32*)(self + 0x30c) = 0;
    *(s32*)(self + 0x310) = -1;
    *(s32*)(self + 0x314) = 0;
    *(s32*)(self + 0x31c) = -1;
    *(s32*)(self + 0x320) = 0;
    *(s32*)(self + 0x324) = 0;
    *(s32*)(self + 0x328) = 0;
    *(s32*)(self + 0x32c) = 0;
    *(f32*)(self + 0x330) = sZldaOne;
    *(f32*)(self + 0x334) = lbl_8053C3E0;
    *(u8*)(self + 0x338) = 1;
    *(u8*)(self + 0x339) = 1;
    fn_801D267C(self + 0x33c);
    return self;
}

