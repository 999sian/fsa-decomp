#define GAME_ACTOR_USE_SDK_VEC
#include "Game/RegionalOffsets.h"
#include "Game/Hnry.h"
#include "Game/ItemBase.h"
#include "JSystem/JGeometry/Vec.h"


struct JMathSinCos {
    f32 sin;
    f32 cos;
};
extern "C" const JMathSinCos sincosTable___5JMath[];
extern "C" void* gGameContext;
struct ActorRoomModes;
extern "C" ActorRoomModes* GetAreaManager(void);
extern "C" char lbl_804AB098[];
extern "C" void __dt__5ActorFv(Actor*, s32);
extern "C" Actor* fn_8031A210(Actor* p, s16 n) {
    if (p) {
        *(void**)p = lbl_804AB098;
        __dt__5ActorFv(p, 0);
        if (n > 0) {
            operator delete(p);
        }
    }
    return p;
}

extern "C" void PSMTXIdentity(f32 (*)[4]);
extern "C" s32 GetPlayerDrawSubLayer(s32);
extern "C" s32 GetPlayerDrawLayer(s32);
extern "C" void Actor_DrawSprite(void*, void*, s32, DrawRec*, s32, f32, f32);
extern "C" void Actor_DrawShadow(s32, void*, DrawRec*, s32, void*, s32, s32);
extern "C" void Actor_SyncSpriteToGba(void*, s32, void*, s32, s32, s32, s32, s32, s32, s32);
extern "C" s32 lbl_804AB038[];
extern "C" char lbl_804716C8[];
static const u16 sHnryEffect0[8] = {0x34e, 0x34e, 0x34e, 0x34e, 0x34e, 0x351, 0x351, 0x354};
static const u16 sHnryEffect1[8] = {0x34f, 0x34f, 0x34f, 0x34f, 0x34f, 0x352, 0x352, 0x355};
static const u16 sHnryEffect2[8] = {0x350, 0x350, 0x350, 0x350, 0x350, 0x353, 0x353, 0x356};
static const s32 sHnryFrames[4] = {60, 62, 64, 66};
static const s32 sHnryHeldFrames[4] = {60, 62, 64, 66};
extern "C" const f32 lbl_80541948, lbl_80541934, lbl_80541930, lbl_80541920;
// Draws HNRY's current sprite and queues the matching GBA sprite.
extern "C" void fn_8031A270(Actor* actor) {
    Hnry* self = static_cast<Hnry*>(actor);
    if (self->mHideUntilSpawn == 1) {
        return;
    }
    if (self->mState == Hnry::STATE_SPAWN_EFFECT || self->mState == Hnry::STATE_SPAWN_DELAY) {
        return;
    }

    DrawRec draw;
    s32 spriteVariant;
    if (self->mVariant == Hnry::VARIANT_CYCLING) {
        if (self->mVariantCycle < 3) {
            spriteVariant = 0;
        } else {
            spriteVariant = 3;
        }
    } else {
        spriteVariant = self->mVariant;
    }
    draw.b20 = 0;
    draw.b2d = 1;
    if (self->unk_0x284 == 0) {
        draw.b1c = 1;
        draw.b1d = 1;
    } else {
        draw.b1c = 0;
        draw.b1d = 3;
    }
    if (self->mState == Hnry::STATE_COLLECTED || self->mState == Hnry::STATE_PICKUP_ANIMATION) {
        draw.b2d = 1;
        draw.b1f = 0;
        spriteVariant += Hnry::PICKUP_SPRITE_OFFSET;
        if (self->mCollectingPlayer >= 0 && self->mCollectingPlayer <= 3) {
            draw.b1d = GetPlayerDrawSubLayer(self->mCollectingPlayer) + 1;
            draw.b1c = GetPlayerDrawLayer(self->mCollectingPlayer);
        }
        Actor_DrawSprite(actor, lbl_804716C8, self->mSpriteFrame + lbl_804AB038[spriteVariant], &draw, -1, 1.0f, 1.0f);
        Actor_SyncSpriteToGba((void*)actor->field_198, (s32)actor->mRoom, &actor->mPos, self->mSpriteFrame + lbl_804AB038[spriteVariant], 0, 2, -1, 1, 0, 0);
    } else {
        JGeometry::TVec3<f32> originalPosition = *(JGeometry::TVec3f*)&actor->mPos;
        *(JGeometry::TVec3f*)&actor->mPos += self->mDrawOffset;
        actor->mPos.z += self->mHeightOffset;
        f32 scale = lbl_80541948 + lbl_80541934 * self->mHeightOffset / lbl_80541930;
        f32 scaleMatrix[3][4];
        PSMTXIdentity(scaleMatrix);
        scaleMatrix[0][0] = scale;
        scaleMatrix[0][1] = lbl_80541920;
        scaleMatrix[0][2] = lbl_80541920;
        scaleMatrix[1][0] = lbl_80541920;
        scaleMatrix[1][1] = scale;
        scaleMatrix[1][2] = lbl_80541920;
        scaleMatrix[2][0] = lbl_80541920;
        scaleMatrix[2][1] = lbl_80541920;
        scaleMatrix[2][2] = scale;
        draw.w18 = scaleMatrix;
        if (self->unk_0x274 == 1) {
            Actor_DrawSprite(actor, lbl_804716C8, self->mSpriteFrame + lbl_804AB038[spriteVariant], &draw, -1, 1.0f, 1.0f);
            draw.b1d = -1;
            draw.b1c = 0;
            s32 spriteId = self->mSpriteFrame + lbl_804AB038[spriteVariant];
            if (actor->field_138 == 0) {
                Actor_DrawShadow((s32)actor->mRoom, &actor->mPos, &draw, 7, lbl_804716C8, spriteId, 0);
            }
        } else {
            Actor_DrawSprite(actor, lbl_804716C8, self->mSpriteFrame + lbl_804AB038[spriteVariant], &draw, 7, 1.0f, 1.0f);
        }
        Actor_SyncSpriteToGba((void*)actor->field_198, (s32)actor->mRoom, &actor->mPos, self->mSpriteFrame + lbl_804AB038[spriteVariant], 0, 2, -1, 0, 0, 0);
        *(JGeometry::TVec3f*)&actor->mPos = originalPosition;
    }
}

#include "JSystem/JGeometry/Box.h"
extern "C" void* GetActorPool();
extern "C" void SpawnParticleEffect(s32=0,void* =0,f32=1,s32=0,s32=0,s32=0,s32=0,s32=0,s32=1);
extern "C" void Actor_PlayJingle(Actor*, s32);
extern "C" void Actor_PlaySound(void*,s32,s32);
extern "C" void ApproachClamped(void*, f32, f32, f32);
extern "C" s32 FindPlayerInBox(void*,s32,s32,f32);
extern "C" u8 Actor_ResolveTerrainCollision(void*,s32,s32);
extern "C" void* Actor_CreateByID(void* =0,u32=0,s32=0,void* =0,s32=0,s32=-1,s32=-1);
extern "C" JGeometry::TVec3f* GetPlayerPosition(s32);
extern "C" u8 fn_80230188(s32);
extern "C" u8 Player_IsBeingCarried(s32);
extern "C" u8 fn_8023B9CC(s32,void*,s32,void*,s32);
extern "C" u8 fn_8023B848(s32,void*,s32,void*);
extern "C" u8 fn_80234C5C(s32);
extern "C" u8 fn_8022B7C4(s32);
extern "C" u8 fn_80234ECC(s32);
extern "C" u8 fn_8023ED8C(s32);
extern "C" u8 fn_8023EBB8(s32);
extern "C" u8 fn_80233DA4(s32);
extern "C" u8 fn_802308E0(s32);
extern "C" u8 fn_80233E40(s32);
extern "C" void SetPlayerPoseAtPosition(s32,void*,s32,s32,s32,s32,s32);
extern "C" u8 IsPlayerLinked(s32);
extern "C" s32 GetPlayerLinkTargetIndex(s32);
extern "C" u8 AreaManager_IsSwitchSet(void*,s32);
extern "C" void AreaManager_SetSwitch(void*,s32,s32);
extern "C" void Hud_ShowMessage(void*,s32,s32,s32);
extern "C" void fn_8043D874(void*,s32,s32,s32);
extern "C" void PlayPlayerSoundByIndex(s32,s32);
extern "C" void fn_802362C4(s32,s32);
extern "C" s32 GetPlayerRoom(s32);
extern "C" u8 Player_IsEnabled(s32);
extern "C" void Actor_DetachFromArea(void*);
extern "C" void Camera_AddFocusPoint(void*,void*);
extern "C" u8 fn_80233D20(s32);
extern "C" s32 ActorPool_FindNextOfType(void*,u32,s32);
extern "C" u8* ActorPool_GetByHandle(void*,s32);
extern "C" void Actor_GetNearestPlayerDir(void*,void*,void*,s32);
extern "C" void* gHud;
extern "C" u8* gGraphicsMgr;
extern "C" s32 lbl_804AB078[];
static const f32 lbl_80541924=0.5f,lbl_80541928=3.0f,lbl_8054192C=48.0f,lbl_80541938=4.0f,lbl_8054193C=0.05f,lbl_80541940=0.2f,lbl_80541944=256.0f,lbl_8054194C=0.1f,lbl_80541950=10.0f,lbl_80541954=12.0f,lbl_80541958=16.0f,lbl_8054195C=0.8f,lbl_80541960=-0.8f,lbl_80541964=50.0f,lbl_80541968=49.7f,lbl_8054196C=-0.5f,lbl_80541970=32.0f,lbl_80541974=248.0f,lbl_80541978=0.0078125f,lbl_8054197C=2.0f,lbl_80541980=24.0f,lbl_80541984=0.15f;
struct ActorRoomModes {
    u8 pad_0x0[0x131df];
    u8 mode[16];
};

inline u8 actorRoomMode(u32 room) {
    ActorRoomModes* g = GetAreaManager();
    return g->mode[room];
}

inline f32 actorRandomUnit() {
    union { u32 bits; f32 value; } out;
    u32* seed = (u32*)((char*)gGameContext + GAME_RNG_SEED);
    *seed = *seed * 0x19660d + 0x3c6ef35f;
    out.bits = (*seed >> 9) | 0x3f800000;
    return out.value - 1.0f;
}

extern "C" f32 PSVECDistance(const Vec*, const Vec*);
// Hands the item to the player who touched it.
static inline void hnryCollect(u8* self, s32 player) {
    *(s32*)(self + 0x26c) = player;
    *(s32*)(self + 0x230) = Hnry::STATE_COLLECTED;
    *(s32*)(self + 0xb0) = 0;
}
extern "C" void fn_8031A6A4(char* actor) {
    s32 id;
    s32 msgPlayer;
    char* self = actor;
    u8 hit;
    s32 room;
    if (((Hnry*)self)->mHideUntilSpawn == 1) {
        if((u8)((Actor*)self)->v11()==1) {
            room=(*(s32*)(self+0x4));
            if(room>=8) Actor_CreateByID(GetActorPool(),0x4b4d5249,room,self+0xc,3,-1,-1);
            else SpawnParticleEffect(room,self+0xc,lbl_80541948,0x503,1,0,0,0,1);
            Actor_PlayJingle((Actor*)self,0x42);
            (*(u8*)(self+0x281))=0;
        }
        return;
    }
    hit=0;
    JGeometry::TVec2f old2((*(f32*)(self+0xc)),(*(f32*)(self+0x10)));
    if((*(u16*)(self+0x94))==0) { (*(u8*)(self+0x17c))=0; (*(s32*)(self+0x174))=50; }
    if((*(s32*)(self+0x230))==0) {
        ApproachClamped(self+0x3c,(*(f32*)(self+0x28c)),lbl_80541934,lbl_80541948);
        ApproachClamped(self+0x40,(*(f32*)(self+0x290)),lbl_80541934,lbl_80541948);
        ApproachClamped(self+0x44,(*(f32*)(self+0x294)),lbl_80541934,lbl_80541948);
    }
    if((*(s32*)(self+0x230))!=1 && (*(s32*)(self+0x230))!=2) (*(JGeometry::TVec3f*)(self+0xc)).add((*(JGeometry::TVec3f*)(self+0x3c)));
    if((*(s32*)(self+0x230))!=5 && (*(s32*)(self+0x230))!=6) {
        struct Bob {
            static inline void run(char* self) {
                f32 range=lbl_80541944;
                (*(s32*)(self+0x27c)) += (s32)(range*actorRandomUnit())+0x200;
                ApproachClamped(self+0x2b8,lbl_80541928*sincosTable___5JMath[(u16)(*(s32*)(self+0x27c))>>5].sin+lbl_80541928,lbl_8054194C,lbl_80541940);
            }
        };
        Bob::run(self);
    }
    JGeometry::TBox2f box;
    box.set((*(JGeometry::TBox2f*)(self+0x60)));
    box.addPos(old2);
    if((*(s32*)(self+0x230))==0) {
        JGeometry::TVec3f save((*(JGeometry::TVec3f*)(self+0xc)));
        (*(f32*)(self+0x10))-=(*(f32*)(self+0x248));
        (*(f32*)(self+0x10))-=(*(f32*)(self+0x14));
        s32 player=FindPlayerInBox(&box,(*(s32*)(self+0x4)),0,(*(f32*)(self+0x14)));
        if(actorRoomMode((*(s32*)(self+0x4)))!=0) hit=Actor_ResolveTerrainCollision((Actor*)self,0,0);
        if(player<0) {
            for(s32 i=0;i<4;i++) {
                if(fn_80230188(i) || Player_IsBeingCarried(i)) continue;
                if(fn_8023B9CC(i,&box,(*(s32*)(self+0x4)),&old2,1)==1 || fn_8023B848(i,&box,(*(s32*)(self+0x4)),&old2)==1) {
                    player=i; break;
                }
            }
        }
        if(player>=0 && !fn_80234C5C(player) && !fn_8022B7C4(player) && !fn_80230188(player) && !Player_IsBeingCarried(player)) {
            if((*(u16*)(self+0x94))==5) {
                if(actorRoomMode((*(s32*)(self+0x4)))!=0) hnryCollect((u8*)self,player);
                else if((*(f32*)(self+0x14))-GetPlayerPosition(player)->z<=lbl_80541930) hnryCollect((u8*)self,player);
            } else if((*(s32*)(self+0x274))==0) {
                if(actorRoomMode((*(s32*)(self+0x4)))!=0 || GetPlayerPosition(player)->z>lbl_80541950 || fn_80234ECC(player)) {
                    hnryCollect((u8*)self,player);
                }
            } else if(actorRoomMode((*(s32*)(self+0x4)))!=0 || fn_8023ED8C(player) || fn_8023EBB8(player) || fn_80233DA4(player) ||
                      (*(s32*)(self+0x270))==5 || (*(s32*)(self+0x270))==6 || (s32)(*(s32*)(self+0x270))==7) {
                goto pickup;
            } else if(fn_802308E0(player)==1) {
                if((*(s32*)(self+0x270))==4 && (*(s32*)(self+0x278))<3) (*(s32*)(self+0x270))=0;
                else if((*(s32*)(self+0x270))==4 && (*(s32*)(self+0x278))==3) (*(s32*)(self+0x270))=3;
                JGeometry::TVec3f playerPos(*GetPlayerPosition(player));
                JGeometry::TVec3f spawn(playerPos.x, playerPos.y-lbl_80541954, playerPos.z);
                if(fn_80233E40(player)) SetPlayerPoseAtPosition(player,&playerPos,0x336,255,-128,-128,1);
                else SetPlayerPoseAtPosition(player,&playerPos,0xed,255,-128,-128,1);
                msgPlayer=player;
                if(IsPlayerLinked(player)==1) msgPlayer=GetPlayerLinkTargetIndex(player);
                if(*(s32*)((u8*)GetAreaManager()+4)==0 && *(s32*)((u8*)GetAreaManager()+8)==0 && !AreaManager_IsSwitchSet(GetAreaManager(),0)) {
                    Hud_ShowMessage(gHud,0x13f,msgPlayer,0);
                    AreaManager_SetSwitch(GetAreaManager(),0,1);
                }
                Actor_CreateByID(GetActorPool(),0x494d5550,(*(s32*)(self+0x4)),&spawn,(*(s32*)(self+0x270))+0xa00000+(player<<24)+(player<<26)+4,-1,-1);
                ((Actor*)self)->detach();
                return;
            }
            goto afterPickup;
        pickup:
            hnryCollect((u8*)self,player);
        afterPickup: ;
        }
        if((*(s32*)(self+0x230))==0) {
            for(s32 i=0;i<4;i++) {
                if(fn_80233D20(i)==1) {
                    JGeometry::TVec3f a(*GetPlayerPosition(i));
                    JGeometry::TVec3f b((*(JGeometry::TVec3f*)(self+0xc)));
                    a.y-=a.z; a.z=0.0f;
                    b.y-=b.z; b.z=0.0f;
                    if(PSVECDistance(&a,&b)<lbl_80541958) {
                        hnryCollect((u8*)self,i); break;
                    }
                }
            }
        }
        (*(JGeometry::TVec3f*)(self+0xc))=save;
    }
    switch((*(s32*)(self+0x230))) {
    case 0:
        if((*(u8*)(self+0x286))==1) {
            struct B {
                static inline void run(char* self, s32& id) {
                    id=-1;
                    bool near=false;
                    for(;;) {
                        id=ActorPool_FindNextOfType(GetActorPool(),0x424f4d45,id);
                        if(id<0) break;
                        u8* other=ActorPool_GetByHandle(GetActorPool(),id);
                        if(!other) continue;
                        JGeometry::TVec2f delta;
                        delta.y = *(f32*)(self+0x10);
                        delta.y -= *(f32*)(self+0x14);
                        delta.x = *(f32*)(self+0xc);
                        delta.x -= *(f32*)(other+0xc);
                        delta.y -= *(f32*)(other+0x10);
                        f32 xx = delta.x * delta.x, yy = delta.y * delta.y;
                        f32 sum = xx + yy;
                        f32 len = JGeometry::TUtilf::sqrt(sum);
                        if(len<lbl_8054192C) { near=true;break; }
                    }
                    JGeometry::TVec3f toPlayer;
                    f32 distance;
                    if(!near) Actor_GetNearestPlayerDir((Actor*)self,&toPlayer,&distance,0);
                    if(near==true || distance<lbl_8054192C)
                        ApproachClamped(self+0x248,lbl_80541930,lbl_80541934,lbl_80541938);
                    else ApproachClamped(self+0x248,0.0f,lbl_8054193C,lbl_80541940);
                }
            };
            B::run(self, id);
        }
        (*(s32*)(self+0x260))+=(s32)(lbl_80541944*actorRandomUnit())+0x200;
        switch((int)(*(u16*)(self+0x94))) {
        case 1: case 2: case 6: case 7:
            switch((*(s32*)(self+0x98))) {
            case 0: (*(JGeometry::TVec3f*)(self+0x28c)).set(lbl_8054195C,0.0f,0.0f);break;
            case 1: (*(JGeometry::TVec3f*)(self+0x28c)).set(lbl_80541960,0.0f,0.0f);break;
            case 2: (*(JGeometry::TVec3f*)(self+0x28c)).set(0.0f,lbl_8054195C,0.0f);break;
            case 3: (*(JGeometry::TVec3f*)(self+0x28c)).set(0.0f,lbl_80541960,0.0f);break;
            }
            if((*(u16*)(self+0x94))==1 || (*(u16*)(self+0x94))==2) {
                if((*(s32*)(self+0x250))==0) { (*(s32*)(self+0x250))=200; (*(s32*)(self+0x98))^=1; }
            } else {
                if((*(s32*)(self+0x250))==100) (*(s32*)(self+0x98))^=1;
                else if((*(s32*)(self+0x250))==0) (*(s32*)(self+0x250))=200;
            }
            break;
        case 3: case 4:
            (*(s32*)(self+0x264))+=(*(s32*)(self+0x268));
            (*(f32*)(self+0xc))=(*(f32*)(self+0x238))*sincosTable___5JMath[(u16)(*(s32*)(self+0x264))>>5].sin+(*(f32*)(self+0x298));
            (*(f32*)(self+0x10))=(*(f32*)(self+0x238))*sincosTable___5JMath[(u16)(*(s32*)(self+0x264))>>5].cos+(*(f32*)(self+0x29c));
            break;
        case 5: {
            u8 mode=actorRoomMode((*(s32*)(self+0x4)));
            bool wall=false;
            if(mode!=0 && hit==1) wall=true;
            bool high=false;
            if((*(f32*)(self+0x14))>lbl_80541964 && (*(s32*)(self+0x98))==1) high=true;
            s32 timer=(*(s32*)(self+0x250));
            if(timer==0 || (*(u8*)(self+0x280))!=mode || wall || high) {
                if(timer==0 || wall || high) {
                    if(high) (*(f32*)(self+0x14))=lbl_80541968;
                    (*(s32*)(self+0x250))=500; (*(s32*)(self+0x98))^=1;
                }
                if(mode!=0) {
                    switch((*(s32*)(self+0x98))) {
                    case 0: (*(JGeometry::TVec3f*)(self+0x28c)).set(0.0f,lbl_80541924,0.0f);break;
                    case 1: (*(JGeometry::TVec3f*)(self+0x28c)).set(0.0f,lbl_8054196C,0.0f);break;
                    }
                } else {
                    switch((*(s32*)(self+0x98))) {
                    case 0: (*(JGeometry::TVec3f*)(self+0x28c)).set(0.0f,0.0f,lbl_8054196C);break;
                    case 1: (*(JGeometry::TVec3f*)(self+0x28c)).set(0.0f,0.0f,lbl_80541924);break;
                    }
                }
                if((*(u8*)(self+0x280))!=mode) {
                    if(mode!=0) { (*(f32*)(self+0x40))=-(*(f32*)(self+0x44)); (*(f32*)(self+0x44))=0.0f; (*(f32*)(self+0x14))=0.0f; }
                    else { (*(f32*)(self+0x44))=-(*(f32*)(self+0x40)); (*(f32*)(self+0x40))=0.0f; (*(f32*)(self+0x14))=0.0f; }
                    (*(u8*)(self+0x280))=mode;
                }
            }
            break;
        }
        }
        break;
    case 1:
        Actor_PlaySound((Actor*)self,0x5006d,0);
        SpawnParticleEffect((*(s32*)(self+0x4)),self+0xc,lbl_80541948,sHnryEffect0[(*(s32*)(self+0x270))],0,0,0,0,1);
        SpawnParticleEffect((*(s32*)(self+0x4)),self+0xc,lbl_80541948,sHnryEffect1[(*(s32*)(self+0x270))],0,0,0,0,1);
        SpawnParticleEffect((*(s32*)(self+0x4)),self+0xc,lbl_80541948,sHnryEffect2[(*(s32*)(self+0x270))],0,0,0,0,1);
        (*(s32*)(self+0x258))=10; (*(s32*)(self+0x230))=2;
    case 2:
        if((*(s32*)(self+0x258))<=0) (*(s32*)(self+0x230))=(*(s32*)(self+0x234));
        break;
    case 3: {
        (*(f32*)(self+0x3c))=(*(f32*)(self+0x2a4))-(*(f32*)(self+0xc));
        (*(f32*)(self+0x40))=(*(f32*)(self+0x2a8))-(*(f32*)(self+0x10));
        f32 xx=(*(f32*)(self+0x3c))*(*(f32*)(self+0x3c)), yy=(*(f32*)(self+0x40))*(*(f32*)(self+0x40));
        f32 len=JGeometry::TUtilf::sqrt(xx+yy);
        (*(JGeometry::TVec3f*)(self+0x3c)).normalize();
        (*(f32*)(self+0x44))=lbl_80541974/len;
        (*(f32*)(self+0x244))=((*(f32*)(self+0x44))*(*(f32*)(self+0x44)))/128.0f;
        (*(JGeometry::TVec3f*)(self+0xc)).add((*(JGeometry::TVec3f*)(self+0x3c)));
        (*(s32*)(self+0x230))=4;
    }
    case 4: {
        (*(f32*)(self+0x44))-=(*(f32*)(self+0x244));
        f32 dx=(*(f32*)(self+0xc))-(*(f32*)(self+0x2a4)),dy=(*(f32*)(self+0x10))-(*(f32*)(self+0x2a8));
        f32 xx=dx*dx,yy=dy*dy;
        f32 len=JGeometry::TUtilf::sqrt(xx+yy);
        if(len<lbl_8054197C) {
            (*(f32*)(self+0xc))=(*(f32*)(self+0x2a4)); (*(f32*)(self+0x10))=(*(f32*)(self+0x2a8)); (*(s32*)(self+0x274))=1; (*(s32*)(self+0x230))=0;
        }
        break;
    }
    case 5:
        if((*(s32*)(self+0x270))==4 && (*(s32*)(self+0x278))<3) (*(s32*)(self+0x270))=0;
        else if((*(s32*)(self+0x270))==4 && (*(s32*)(self+0x278))==3) (*(s32*)(self+0x270))=3;
        s32 player=(*(s32*)(self+0x26c));
        if(IsPlayerLinked((*(s32*)(self+0x26c)))==1) player=GetPlayerLinkTargetIndex((*(s32*)(self+0x26c)));
        if(*(s32*)((u8*)GetAreaManager()+4)==0 && *(s32*)((u8*)GetAreaManager()+8)==0 && !AreaManager_IsSwitchSet(GetAreaManager(),0)) {
            Hud_ShowMessage(gHud,0x13f,player,0);
            AreaManager_SetSwitch(GetAreaManager(),0,1);
        }
        if((*(s32*)(self+0x270))!=5 && (*(s32*)(self+0x270))!=6 && (*(s32*)(self+0x270))!=7) fn_8043D874(gHud,player,lbl_804AB078[(*(s32*)(self+0x270))],0);
        else { PlayPlayerSoundByIndex(player,0x20011); fn_802362C4(player,lbl_804AB078[(*(s32*)(self+0x270))]); }
        if(GetPlayerRoom((*(s32*)(self+0x26c)))>=8 && *((u8*)gGameContext+0x7e)==1 && (*(s32*)(self+0x270))<4)
            Hud_ShowMessage(gHud,0x194-(*(s32*)(self+0x270)),player,0);
        (*(JGeometry::TVec3f*)(self+0x3c)).zero(); (*(f32*)(self+0x14))=0.0f;
        (*(s32*)(self+0x25c))=0; (*(s32*)(self+0x24c))=50; (*(s32*)(self+0x250))=30; (*(f32*)(self+0x44))=lbl_80541928; (*(s32*)(self+0x230))=6;
        Actor_DetachFromArea((Actor*)self);
    case 6:
        (*(JGeometry::TVec3f*)(self+0x3c)).zero();
        if(Player_IsEnabled((*(s32*)(self+0x26c)))) {
            (*(f32*)(self+0x14))=GetPlayerPosition((*(s32*)(self+0x26c)))->z;
            (*(f32*)(self+0xc))=GetPlayerPosition((*(s32*)(self+0x26c)))->x;
            (*(f32*)(self+0x10))=GetPlayerPosition((*(s32*)(self+0x26c)))->y-lbl_80541980;
        }
        if((*(s32*)(self+0x250))==0) { ((Actor*)self)->v10(255,1); ((Actor*)self)->detach(); }
        break;
    }
    if((*(JGeometry::TVec3f*)(self+0x3c)).squared()>lbl_8054193C) {
        int effect;
        if((*(s32*)(self+0x270))==7) effect=0x347;
        else if((*(s32*)(self+0x270))==5 || (*(s32*)(self+0x270))==6) effect=0x346;
        else effect=0x345;
        SpawnParticleEffect((*(s32*)(self+0x4)),self+0xc,lbl_80541984,effect,0,0,0,0,1);
    }
    ++(*(s32*)(self+0x24c));
    if((*(s32*)(self+0x230))==6) {
        if((*(s32*)(self+0x24c))>sHnryHeldFrames[(*(s32*)(self+0x25c))]) ++(*(s32*)(self+0x25c));
        if((*(s32*)(self+0x25c))>=4) { (*(s32*)(self+0x25c))=0; (*(s32*)(self+0x24c))=0; }
    } else {
        if((*(s32*)(self+0x24c))>sHnryFrames[(*(s32*)(self+0x25c))]) ++(*(s32*)(self+0x25c));
        if((*(s32*)(self+0x25c))>=4) {
            (*(s32*)(self+0x25c))=0; (*(s32*)(self+0x24c))=0;
            if((*(s32*)(self+0x270))==4) { ++(*(s32*)(self+0x278)); (*(s32*)(self+0x278)) &= 3; }
        }
    }
    if((*(s32*)(self+0x4))<8 && (*(u16*)(self+0x94))==8 && (*(u8*)(self+0x282))==0) {
        JGeometry::TVec3f pos((*(f32*)(self+0xc)),(*(f32*)(self+0x10))-(*(f32*)(self+0x14)),0.0f);
        Camera_AddFocusPoint(*(void**)(gGraphicsMgr+0x24),&pos);
    }
    s32* timers = (s32*)(actor + 0x250);
    if (timers[0] > 0) --timers[0];
    if (timers[1] > 0) --timers[1];
    if (timers[2] > 0) --timers[2];
}
// Initializes HNRY from its spawn parameters, including its movement, collision bounds, and starting state.
extern "C" void fn_8031B994(Actor* actor) {
    char* randomState;
    u32 rawSeed;
    u32 randomFloatBits;
    for (s32 pass = 0; pass < 1; pass++) {
        actor->field_94 = (actor->field_90 >> 16) & 0xff;
        *(s32*)((char*)actor + 0x270) = actor->field_90 & 7;
        *(s32*)((char*)actor + 0x274) = (actor->field_90 >> 12) & 1;
        *(u8*)((char*)actor + 0x284) = (actor->field_90 >> 14) & 1;
        *(u8*)((char*)actor + 0x286) = (actor->field_90 >> 10) & 1;
        *(u8*)((char*)actor + 0x282) = (actor->field_90 >> 25) & 1;
        *(u8*)((char*)actor + 0x283) = (actor->field_90 >> 26) & 1;
        *(s32*)((char*)actor + 0x25c) = 0;
        *(s32*)((char*)actor + 0x260) = 0;
        *(s32*)((char*)actor + 0x264) = 0;
        *(s32*)((char*)actor + 0x268) = 0;
        *(s32*)((char*)actor + 0x24c) = 0;
        *(s32*)((char*)actor + 0x250) = 0;
        *(s32*)((char*)actor + 0x254) = 0;
        *(s32*)((char*)actor + 0x258) = 0;
        *(u16*)((char*)actor + 0x288) = 0;
        *(s32*)((char*)actor + 0x108) = 10000;
        *(s32*)((char*)actor + 0x26c) = -1;
        *(s32*)((char*)actor + 0x98) = 0;
        *(f32*)((char*)actor + 0x298) = actor->mPos.x;
        *(f32*)((char*)actor + 0x29c) = actor->mPos.y;
        *(f32*)((char*)actor + 0x2a0) = actor->mPos.z;
        *(f32*)((char*)actor + 0x2ac) = 0.0f;
        *(f32*)((char*)actor + 0x2a8) = 0.0f;
        *(f32*)((char*)actor + 0x2a4) = 0.0f;
        *(s32*)((char*)actor + 0x268) = 100;
        *(s32*)((char*)actor + 0x278) = 0;
        *(f32*)((char*)actor + 0x23c) = 1.0f;
        *(f32*)((char*)actor + 0x240) = 0.0f;
        *(f32*)((char*)actor + 0x244) = 0.0f;
        *(f32*)((char*)actor + 0x248) = 0.0f;
        *(u8*)((char*)actor + 0x280) = 0;
        *(u8*)((char*)actor + 0x281) = (actor->field_90 >> 24) & 1;
        *(u8*)((char*)actor + 0x285) = (actor->field_90 >> 8) & 1;
        *(f32*)((char*)actor + 0x238) = 30.0f;
        *(f32*)((char*)actor + 0x2b8) = 0.0f;
        *(f32*)((char*)actor + 0x2b4) = 0.0f;
        *(f32*)((char*)actor + 0x2b0) = 0.0f;
        {
            randomState = (char*)gGameContext;
            u32 nextSeed = *(u32*)(randomState + GAME_RNG_SEED) * 0x19660d + 0x3c6ef35f;
            *(u32*)(randomState + GAME_RNG_SEED) = nextSeed;
        }
    }
    rawSeed = *(u32*)(randomState + GAME_RNG_SEED);
    randomFloatBits = (rawSeed >> 9) | 0x3f800000;
    *(s32*)((char*)actor + 0x27c) = (s32)(65536.0f * (*(f32*)&randomFloatBits - 1.0f));
    *(s32*)((char*)actor + 0x230) = 0;
    *(s32*)((char*)actor + 0x234) = *(s32*)((char*)actor + 0x230);
    {
        char* randomState = (char*)gGameContext;
        u32 nextSeed = *(u32*)(randomState + GAME_RNG_SEED) * 0x19660d + 0x3c6ef35f;
        *(u32*)(randomState + GAME_RNG_SEED) = nextSeed;
        u32 randomFloatBits = (*(u32*)(randomState + GAME_RNG_SEED) >> 9) | 0x3f800000;
        *(s32*)((char*)actor + 0x264) = (s32)(65535.0f * (*(f32*)&randomFloatBits - 1.0f));
    }
    actor->mPos.z = 24.0f;
    if (*(s32*)((char*)actor + 0x274) != 0) {
        actor->mPos.z = 8.0f;
        *(s32*)((char*)actor + 0xb0) = 0x20000;
    }
    {
        u32 room = actor->mRoom;
        if (actorRoomMode(room) != 0) {
            actor->mPos.y = actor->mPos.y - actor->mPos.z;
            actor->mPos.z = 0.0f;
            *(s32*)((char*)actor + 0xb0) = 0x20000;
        }
    }
    switch (actor->field_94) {
    case 0:
        *(u8*)((char*)actor + 0x17c) = 0;
        *(s32*)((char*)actor + 0x174) = 50;
        break;
    case 1:
    case 6:
        *(s32*)((char*)actor + 0x98) = 2;
        {
            char* randomState = (char*)gGameContext;
            u32 nextSeed = *(u32*)(randomState + GAME_RNG_SEED) * 0x19660d + 0x3c6ef35f;
            *(u32*)(randomState + GAME_RNG_SEED) = nextSeed;
            u32 randomFloatBits = (*(u32*)(randomState + GAME_RNG_SEED) >> 9) | 0x3f800000;
            *(s32*)((char*)actor + 0x98) |= (s32)(1.99f * (*(f32*)&randomFloatBits - 1.0f));
        }
        break;
    case 2:
    case 7:
        {
            char* randomState = (char*)gGameContext;
            u32 nextSeed = *(u32*)(randomState + GAME_RNG_SEED) * 0x19660d + 0x3c6ef35f;
            *(u32*)(randomState + GAME_RNG_SEED) = nextSeed;
            u32 randomFloatBits = (*(u32*)(randomState + GAME_RNG_SEED) >> 9) | 0x3f800000;
            *(s32*)((char*)actor + 0x98) |= (s32)(1.99f * (*(f32*)&randomFloatBits - 1.0f));
        }
        break;
    case 3:
        *(s32*)((char*)actor + 0x268) = -100;
        /* fallthrough */
    case 4:
        actor->mPos.x = *(f32*)((char*)actor + 0x238) * sincosTable___5JMath[(u16)*(s32*)((char*)actor + 0x264) >> 5].sin + *(f32*)((char*)actor + 0x298);
        actor->mPos.y = *(f32*)((char*)actor + 0x238) * sincosTable___5JMath[(u16)*(s32*)((char*)actor + 0x264) >> 5].cos + *(f32*)((char*)actor + 0x29c);
        break;
    case 5:
        *(s32*)((char*)actor + 0x180) = 60;
        break;
    case 8:
        *(s32*)((char*)actor + 0x230) = 3;
        actor->mPos.z = 0.0f;
        break;
    }
    *(f32*)((char*)actor + 0x28c) = 0.0f;
    *(f32*)((char*)actor + 0x290) = 0.0f;
    *(f32*)((char*)actor + 0x294) = 0.0f;
    actor->mVel.x = 0.0f;
    actor->mVel.y = 0.0f;
    actor->mVel.z = 0.0f;
    *(f32*)((char*)actor + 0x80) = -7.0f;
    *(f32*)((char*)actor + 0x84) = -4.0f;
    *(f32*)((char*)actor + 0x88) = 7.0f;
    *(f32*)((char*)actor + 0x8c) = 4.0f;
    if (actor->field_94 == 5 || *(s32*)((char*)actor + 0x274) != 0) {
        *(f32*)((char*)actor + 0x60) = -7.0f;
        *(f32*)((char*)actor + 0x64) = -23.0f;
        *(f32*)((char*)actor + 0x68) = 7.0f;
        *(f32*)((char*)actor + 0x6c) = 7.0f;
    } else {
        *(f32*)((char*)actor + 0x60) = -8.0f;
        *(f32*)((char*)actor + 0x64) = -32.0f;
        *(f32*)((char*)actor + 0x68) = 8.0f;
        *(f32*)((char*)actor + 0x6c) = 16.0f;
    }
    if (*((u8*)gGameContext + 0x7f) == 0) {
        actor->detach();
    } else if (*(u8*)((char*)actor + 0x283) == 1 && *((u8*)gGameContext + 0x7e) == 0) {
        actor->detach();
    } else if (*(u8*)((char*)actor + 0x285) == 1) {
        *(s32*)((char*)actor + 0x234) = *(s32*)((char*)actor + 0x230);
        *(s32*)((char*)actor + 0x230) = 1;
    }
}

extern "C" char memPool___58JASPoolAllocObject_MultiThreaded_Q28JASTrack11TChannelMgr[];
extern "C" void __dt__50JASMemPool_MultiThreaded_Q28JASTrack11TChannelMgrFv(void*);
extern "C" char __init__memPool___58JASPoolAllocObject_MultiThreaded_Q28JASTrack11TChannelMgr;
extern "C" char memPool___43JASPoolAllocObject_MultiThreaded_8JASTrack[];
extern "C" void __dt__35JASMemPool_MultiThreaded_8JASTrackFv(void*);
extern "C" char __init__memPool___43JASPoolAllocObject_MultiThreaded_8JASTrack;
extern "C" char memPool___46JASPoolAllocObject_MultiThreaded_10JASChannel[];
extern "C" void __dt__38JASMemPool_MultiThreaded_10JASChannelFv(void*);
extern "C" char __init__memPool___46JASPoolAllocObject_MultiThreaded_10JASChannel;
extern "C" char memPool___37JASPoolAllocObject_15JASPoolObj3_FSA[];
extern "C" void __dt__29JASMemPool_15JASPoolObj3_FSAFv(void*);
extern "C" char __init__memPool___37JASPoolAllocObject_15JASPoolObj3_FSA;
extern "C" char memPool___37JASPoolAllocObject_15JASPoolObj4_FSA[];
extern "C" void __dt__29JASMemPool_15JASPoolObj4_FSAFv(void*);
extern "C" char __init__memPool___37JASPoolAllocObject_15JASPoolObj4_FSA;
extern "C" char memPool___30JASPoolAllocObject_9JAIStream[];
extern "C" void __dt__22JASMemPool_9JAIStreamFv(void*);
extern "C" char __init__memPool___30JASPoolAllocObject_9JAIStream;
extern "C" char memPool___35JASPoolAllocObject_13JAISoundChild[];
extern "C" void __dt__27JASMemPool_13JAISoundChildFv(void*);
extern "C" char __init__memPool___35JASPoolAllocObject_13JAISoundChild;
extern "C" char memPool___27JASPoolAllocObject_6JAISeq[];
extern "C" void __dt__19JASMemPool_6JAISeqFv(void*);
extern "C" char __init__memPool___27JASPoolAllocObject_6JAISeq;
extern "C" char memPool___26JASPoolAllocObject_5JAISe[];
extern "C" void __dt__18JASMemPool_5JAISeFv(void*);
extern "C" char __init__memPool___26JASPoolAllocObject_5JAISe;
extern "C" void __ct__17JASGenericMemPoolFv(void*);
extern "C" void __register_global_object(void*, void (*)(void*), void*);
extern "C" void fn_8031BE2C(void)
{
    static u32 c0[3];
    static u32 c1[3];
    static u32 c2[3];
    static u32 c3[3];
    static u32 c4[3];
    static u32 c5[3];
    static u32 c6[3];
    static u32 c7[3];
    static u32 c8[3];
    if (__init__memPool___58JASPoolAllocObject_MultiThreaded_Q28JASTrack11TChannelMgr == 0) {
        __ct__17JASGenericMemPoolFv(memPool___58JASPoolAllocObject_MultiThreaded_Q28JASTrack11TChannelMgr);
        __register_global_object(memPool___58JASPoolAllocObject_MultiThreaded_Q28JASTrack11TChannelMgr, __dt__50JASMemPool_MultiThreaded_Q28JASTrack11TChannelMgrFv, c0);
        __init__memPool___58JASPoolAllocObject_MultiThreaded_Q28JASTrack11TChannelMgr = 1;
    }
    if (__init__memPool___43JASPoolAllocObject_MultiThreaded_8JASTrack == 0) {
        __ct__17JASGenericMemPoolFv(memPool___43JASPoolAllocObject_MultiThreaded_8JASTrack);
        __register_global_object(memPool___43JASPoolAllocObject_MultiThreaded_8JASTrack, __dt__35JASMemPool_MultiThreaded_8JASTrackFv, c1);
        __init__memPool___43JASPoolAllocObject_MultiThreaded_8JASTrack = 1;
    }
    if (__init__memPool___46JASPoolAllocObject_MultiThreaded_10JASChannel == 0) {
        __ct__17JASGenericMemPoolFv(memPool___46JASPoolAllocObject_MultiThreaded_10JASChannel);
        __register_global_object(memPool___46JASPoolAllocObject_MultiThreaded_10JASChannel, __dt__38JASMemPool_MultiThreaded_10JASChannelFv, c2);
        __init__memPool___46JASPoolAllocObject_MultiThreaded_10JASChannel = 1;
    }
    if (__init__memPool___37JASPoolAllocObject_15JASPoolObj3_FSA == 0) {
        __ct__17JASGenericMemPoolFv(memPool___37JASPoolAllocObject_15JASPoolObj3_FSA);
        __register_global_object(memPool___37JASPoolAllocObject_15JASPoolObj3_FSA, __dt__29JASMemPool_15JASPoolObj3_FSAFv, c3);
        __init__memPool___37JASPoolAllocObject_15JASPoolObj3_FSA = 1;
    }
    if (__init__memPool___37JASPoolAllocObject_15JASPoolObj4_FSA == 0) {
        __ct__17JASGenericMemPoolFv(memPool___37JASPoolAllocObject_15JASPoolObj4_FSA);
        __register_global_object(memPool___37JASPoolAllocObject_15JASPoolObj4_FSA, __dt__29JASMemPool_15JASPoolObj4_FSAFv, c4);
        __init__memPool___37JASPoolAllocObject_15JASPoolObj4_FSA = 1;
    }
    if (__init__memPool___30JASPoolAllocObject_9JAIStream == 0) {
        __ct__17JASGenericMemPoolFv(memPool___30JASPoolAllocObject_9JAIStream);
        __register_global_object(memPool___30JASPoolAllocObject_9JAIStream, __dt__22JASMemPool_9JAIStreamFv, c5);
        __init__memPool___30JASPoolAllocObject_9JAIStream = 1;
    }
    if (__init__memPool___35JASPoolAllocObject_13JAISoundChild == 0) {
        __ct__17JASGenericMemPoolFv(memPool___35JASPoolAllocObject_13JAISoundChild);
        __register_global_object(memPool___35JASPoolAllocObject_13JAISoundChild, __dt__27JASMemPool_13JAISoundChildFv, c6);
        __init__memPool___35JASPoolAllocObject_13JAISoundChild = 1;
    }
    if (__init__memPool___27JASPoolAllocObject_6JAISeq == 0) {
        __ct__17JASGenericMemPoolFv(memPool___27JASPoolAllocObject_6JAISeq);
        __register_global_object(memPool___27JASPoolAllocObject_6JAISeq, __dt__19JASMemPool_6JAISeqFv, c7);
        __init__memPool___27JASPoolAllocObject_6JAISeq = 1;
    }
    if (__init__memPool___26JASPoolAllocObject_5JAISe == 0) {
        __ct__17JASGenericMemPoolFv(memPool___26JASPoolAllocObject_5JAISe);
        __register_global_object(memPool___26JASPoolAllocObject_5JAISe, __dt__18JASMemPool_5JAISeFv, c8);
        __init__memPool___26JASPoolAllocObject_5JAISe = 1;
    }
}

