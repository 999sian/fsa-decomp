// GNMA actor. TU 801AAC8C-801AC8EC.
// Functions: draw (TODO), update (slot 3), state handlers (TODO), hit reaction
// (TODO), dtor, init (TODO).
#include "Game/RegionalOffsets.h"
#include "types.h"
#include "JSystem/JParticle/JPAEmitter.h"
#include "Game/ItemBase.h"
#include "Game/HitRect.h"
#include "JSystem/JMath/JMath.h"
#include "JSystem/JGeometry/Vec.h"
#define GAME_ACTOR_USE_SDK_VEC
#include "Game/Actor.h"

extern "C" void __dt__5ActorFv(void* this_, int flag);
extern "C" void __dl__FPv(void* this_);
extern "C" void ReleaseEmitter(void* handle);
extern "C" void fn_80138B7C(void* game);
extern "C" void fn_801AB6A8(char* this_);
extern "C" u8* GetAreaManager(void);
extern "C" void fn_801AAF44(char* this_);
extern void* lbl_804A307C[];
extern char* gGameContext;
extern s32 gGnmaBigCount;
extern void* gGraphicsMgr;
extern void* gSoundMgr;
extern const f32 lbl_8053E794;
extern const f32 lbl_8053E744;
extern u8 sincosTable___5JMath[];
extern const f32 lbl_8053E750;
extern const f32 lbl_8053E754;
extern const f32 lbl_8053E758;
extern const f32 lbl_8053E75C;
extern const f32 lbl_8053E770;
extern const f32 lbl_8053E774;
extern const f32 lbl_8053E778;
extern const f32 lbl_8053E77C;
extern const f32 lbl_8053E760;
extern const f32 lbl_8053E764;
extern const f32 lbl_8053E768;
extern const f32 lbl_8053E76C;
extern const f32 lbl_8053E780;
extern const f32 lbl_8053E784;
extern const f32 lbl_8053E788;
extern const f32 lbl_8053E78C;
extern const f32 lbl_8053E790;
extern const f32 lbl_8053E798;
extern const f32 lbl_8053E7A0;
extern const f32 lbl_8053E7A8;
extern const f32 lbl_8053E7AC;
extern "C" int Actor_FindOverlappingPlayer(void* p, s32 a, s32 b, s32 c, s32 d);
extern "C" void Camera_AddFocusPoint(void* a, void* b);
extern "C" s32 fn_801F3D94(void* p, s32 n);
extern "C" u8 Actor_ResolveTerrainCollision(void* p, void* a, s32 b);
extern "C" u8 fn_801F2DB4(void* p, u32 a, u32 b, s32 c);
extern "C" void ApproachClamped(void* v, f32 a, f32 b, f32 c);
extern "C" void Actor_HitOverlappingPlayers(void* p, s32 a, s32 b, s32 c);
extern "C" void Actor_FindNearestPlayer(void* p, void* h, u16* out, s32* a, void* b, void* c, s32 d, s32 e);
extern "C" void* GetActorPool(void);
extern "C" s32 Actor_CreateByID(void* mgr, u32 id, s32 room, void* pos, s32 a, s32 b, s32 c);
extern "C" void* ActorPool_GetByHandle(void* mgr, s32 idx);
extern "C" s32 ClassifyBamAngleToQuadrant(u16 a);
extern "C" void Sound_StartBgm(void* a, s32 b, s32 c, s32 d);

struct GnmaTimers { u8 pad[0x234]; s32 t[4]; };

#ifndef GNMA_CFG_DEFINED
#define GNMA_CFG_DEFINED
struct GnmaCfg { u8 pad[0x131df]; u8 flags[8]; };
static inline u8 gnma_cfgFlagId(s32 id) {
    u8* cfg = GetAreaManager();
    return cfg[id + 0x131df];
}
#define gnma_cfgFlag(p) gnma_cfgFlagId(*(s32*)((p) + 0x4))
#endif

struct Handles_gnma { u8 pad[0x27c]; void* h[2]; };

// GNMA update (vtable slot 3)
extern "C" void fn_801AAE88(char* this_) {
    switch (*(s32*)(this_ + 0x254)) {
    case 0:
    case 2:
        fn_801AB6A8(this_);
        break;
    case 1:
    case 3:
        fn_801AAF44(this_);
        break;
    }
    for (int i = 0; i < 4; i++) {
        if (((GnmaTimers*)this_)->t[i] > 0) {
            ((GnmaTimers*)this_)->t[i]--;
        }
    }
}

#pragma fp_contract off
static inline f32 gnmaRand01() {
    char* game = gGameContext;
    *(u32*)(game + GAME_RNG_SEED) = *(u32*)(game + GAME_RNG_SEED) * 0x19660d + 0x3c6ef35f;
    union { u32 bits; f32 value; } out;
    out.bits = (*(u32*)(game + GAME_RNG_SEED) >> 9) | 0x3f800000;
    return out.value - lbl_8053E754;
}
static inline s32 gnmaRandWalkTime() {
    char* game = gGameContext;
    *(u32*)(game + GAME_RNG_SEED) = *(u32*)(game + GAME_RNG_SEED) * 0x19660d + 0x3c6ef35f;
    union { u32 bits; f32 value; } out;
    out.bits = (*(u32*)(game + GAME_RNG_SEED) >> 9) | 0x3f800000;
    return (s32)(lbl_8053E780 * (out.value - lbl_8053E754)) + 200;
}
// Starts walking in the direction at +0x260; fewer bodies left means faster.
static inline void gnmaStartWalk(char* p) {
    *(s32*)(p + 0x98) = *(s32*)(p + 0x260);
    f32 speed = lbl_8053E784 + lbl_8053E788 * (f32)(3 - *(s32*)(p + 0x258));
    *(f32*)(p + 0x44) = lbl_8053E744;
    *(f32*)(p + 0x40) = lbl_8053E744;
    *(f32*)(p + 0x3c) = lbl_8053E744;
    switch (*(s32*)(p + 0x98)) {
    case 0:
        *(f32*)(p + 0x264) = speed;
        *(f32*)(p + 0x268) = lbl_8053E744;
        *(f32*)(p + 0x26c) = lbl_8053E744;
        break;
    case 1:
        *(f32*)(p + 0x264) = -speed;
        *(f32*)(p + 0x268) = lbl_8053E744;
        *(f32*)(p + 0x26c) = lbl_8053E744;
        break;
    case 2:
        *(f32*)(p + 0x264) = lbl_8053E744;
        *(f32*)(p + 0x268) = speed;
        *(f32*)(p + 0x26c) = lbl_8053E744;
        break;
    case 3:
        *(f32*)(p + 0x264) = lbl_8053E744;
        *(f32*)(p + 0x268) = -speed;
        *(f32*)(p + 0x26c) = lbl_8053E744;
        break;
    }
    *(s32*)(p + 0x98) = 2;
}
#pragma opt_propagation off
extern "C" void fn_801AAF44(char* p) {
    u8 blocked;
    Camera_AddFocusPoint(*(void**)((u8*)gGraphicsMgr + 0x24), p + 0xc);
    if (fn_801F3D94(p, 1) != 0) {
        Actor_ResolveTerrainCollision(p, 0, 0);
        return;
    }
    if (*(s32*)(p + 0x108) < 1000) {
        ((Actor*)p)->v07();
        *(s32*)(p + 0xb0) = 0;
        return;
    }
    f32 sx, sy, sz;
    sx = *(f32*)(p + 0x3c);
    sy = *(f32*)(p + 0x40);
    sz = *(f32*)(p + 0x44);
    if (fn_801F2DB4(p, 'NULL', 'HBMB', 0)) {
        *(f32*)(p + 0x3c) = sx;
        *(f32*)(p + 0x40) = sy;
        *(f32*)(p + 0x44) = sz;
        *(s32*)(p + 0xd8) = 0;
        *(s32*)(p + 0xdc) = 0;
    }
    ApproachClamped(p + 0x3c, *(f32*)(p + 0x264), lbl_8053E750, lbl_8053E754);
    ApproachClamped(p + 0x40, *(f32*)(p + 0x268), lbl_8053E750, lbl_8053E754);
    *(JGeometry::TVec3<f32>*)(p + 0xc) += *(JGeometry::TVec3<f32>*)(p + 0x3c);
    Actor_HitOverlappingPlayers(p, -100, -1, 1);
    blocked = Actor_ResolveTerrainCollision(p, 0, 0);
    *(f32*)(p + 0x270) = lbl_8053E758;
    *(f32*)(p + 0x274) = lbl_8053E75C;
    *(f32*)(p + 0x278) = lbl_8053E75C;
    *(f32*)(p + 0x60) = lbl_8053E760;
    *(f32*)(p + 0x64) = lbl_8053E764;
    *(f32*)(p + 0x68) = lbl_8053E768;
    *(f32*)(p + 0x6c) = lbl_8053E76C;
    *(f32*)(p + 0x80) = lbl_8053E760;
    *(f32*)(p + 0x84) = lbl_8053E770;
    *(f32*)(p + 0x88) = lbl_8053E768;
    *(f32*)(p + 0x8c) = lbl_8053E774;
    *(f32*)(p + 0x70) = lbl_8053E778;
    *(f32*)(p + 0x74) = lbl_8053E764;
    *(f32*)(p + 0x78) = lbl_8053E77C;
    *(f32*)(p + 0x7c) = lbl_8053E76C;
    switch (*(s32*)(p + 0x230)) {
    case 7:
        Sound_StartBgm(gSoundMgr, 0x1000004, 0, 0);
        *(s32*)(p + 0x230) = 8;
        // fall through
    case 8:
        *(s32*)(p + 0x234) = 0;
        *(s32*)(p + 0x23c) = gnmaRandWalkTime();
        *(s32*)(p + 0x244) = 0;
        gnmaStartWalk(p);
        *(s32*)(p + 0x238) = (s32)(lbl_8053E78C - lbl_8053E790 * (f32)(3 - *(s32*)(p + 0x258)));
        *(s32*)(p + 0x230) = 9;
        // fall through
    case 9:
        if (blocked) {
            *(s32*)(p + 0x260) ^= 1;
            gnmaStartWalk(p);
        }
        if (*(s32*)(p + 0x238) == 0) {
            f32 keepx, keepy, keepz;
            keepx = *(f32*)(p + 0xc);
            // volatile: the original loads y again for the += below.
            keepy = *(volatile f32*)(p + 0x10);
            keepz = *(f32*)(p + 0x14);
            *(f32*)(p + 0x10) += lbl_8053E794;
            s32 n = 1;
            u16 angle = 0;
            Actor_FindNearestPlayer(p, *(void**)(p + 0x198), &angle, 0, 0, 0, 0, 4);
            if (*(s32*)(p + 0x258) == 1) {
                n = 3;
                angle -= 0x2000;
            }
            for (s32 i = 0; i < n; i++) {
                s32 id = Actor_CreateByID(GetActorPool(), 'OKTM', *(s32*)(p + 0x4), p + 0xc, 4, -1, -1);
                if (id >= 0) {
                    char* rock = (char*)ActorPool_GetByHandle(GetActorPool(), id);
                    if (rock != 0) {
                        JGeometry::TVec3f velocity;
                        const std::pair<f32, f32>* sinCos = &JMath::sincosTable_.mTable[(u16)(s16)angle >> 5];
                        velocity.x = lbl_8053E798 * sinCos->first;
                        velocity.y = lbl_8053E798 * sinCos->second;
                        velocity.z = lbl_8053E744;
                        *(JGeometry::TVec3f*)(rock + 0x3c) = velocity;
                        *(s32*)(rock + 0x98) = ClassifyBamAngleToQuadrant(angle);
                        *(s32*)(p + 0x238) = (s32)(lbl_8053E78C - lbl_8053E790 * (f32)(3 - *(s32*)(p + 0x258)));
                    }
                }
                angle += 0x2000;
            }
            *(f32*)(p + 0xc) = keepx;
            *(f32*)(p + 0x10) = keepy;
            *(f32*)(p + 0x14) = keepz;
        }
        if (*(s32*)(p + 0x234) == 0) {
            if (*(s32*)(p + 0x248) == 0) {
                *(s32*)(p + 0x250) = *(s32*)(p + 0x244) + 0x13;
            } else {
                *(s32*)(p + 0x250) = *(s32*)(p + 0x244) + 8;
            }
            *(s32*)(p + 0x234) = 5;
            *(s32*)(p + 0x244) += 1;
            *(s32*)(p + 0x244) &= 3;
        }
        if (*(s32*)(p + 0x23c) == 0) {
            *(f32*)(p + 0x26c) = lbl_8053E744;
            *(f32*)(p + 0x268) = lbl_8053E744;
            *(f32*)(p + 0x264) = lbl_8053E744;
            *(f32*)(p + 0x44) = lbl_8053E744;
            *(f32*)(p + 0x40) = lbl_8053E744;
            *(f32*)(p + 0x3c) = lbl_8053E744;
            if (*(s32*)(p + 0x248) == 0) {
                *(s32*)(p + 0x230) = 10;
            } else {
                *(s32*)(p + 0x230) = 12;
            }
            *(s32*)(p + 0x248) ^= 1;
        }
        break;
    case 10:
        *(s32*)(p + 0x234) = 0;
        *(s32*)(p + 0x244) = 0;
        *(s32*)(p + 0x230) = 11;
        // fall through
    case 11:
        if (*(s32*)(p + 0x234) == 0) {
            *(s32*)(p + 0x234) = 12;
            *(s32*)(p + 0x250) = *(s32*)(p + 0x244) + 0x10;
            *(s32*)(p + 0x244) += 1;
            if (*(s32*)(p + 0x244) > 2) {
                *(u32*)(p + 0xb0) = 0xa040010;
                *(s32*)(p + 0x248) = 1;
                *(s32*)(p + 0x230) = 8;
            }
        }
        break;
    case 12:
        *(u32*)(p + 0xb0) = 0xa040004;
        *(s32*)(p + 0x234) = 0;
        *(s32*)(p + 0x244) = 2;
        *(s32*)(p + 0x230) = 13;
        // fall through
    case 13:
        if (*(s32*)(p + 0x234) == 0) {
            *(s32*)(p + 0x234) = 12;
            *(s32*)(p + 0x250) = *(s32*)(p + 0x244) + 0x10;
            *(s32*)(p + 0x244) -= 1;
            if (*(s32*)(p + 0x244) < 0) {
                *(s32*)(p + 0x248) = 0;
                *(s32*)(p + 0x230) = 8;
            }
        }
        break;
    }
}
#pragma opt_propagation reset
#pragma fp_contract reset
extern "C" u8 Player_HitGroupFromPosition(s32, void*);
extern "C" JPABaseEmitter* SpawnParticleEffect(s32, void*, s32, s32, s32, s32, s32, s32, f32);
extern "C" void UpdateEmitterPosition(void*, void*, s32, s32, s32);
extern "C" void Actor_PlaySound(void*, u32, s32);
extern "C" s32 fn_801F2718(void*, u32);
extern "C" void fn_801EF510(void*);
extern "C" double fabs(double);
extern "C" void fn_801AB6A8(char* p) {
    HitBox box;
    s32 player;
    int i;
    s32 innerRoom;
    JGeometry::TVec2<f32> offset;
    offset.set(*(f32*)(p+0xc),*(f32*)(p+0x10));
    box.set(*(HitBox*)(p+0x60));
    box.addPos(offset);
    if (fn_801F3D94(p,1)) {Actor_ResolveTerrainCollision(p,0,0); return;}
    if (*(s32*)(p+0x108)<1000) {((Actor*)p)->v07(); return;}
    i=*(s32*)(p+4);
    if (((u8*)((char*)GetAreaManager()+0x131df))[i]) {
        *(f32*)(p+0x10)-=*(f32*)(p+0x14);
        *(f32*)(p+0x14)=0.0f;
        *(f32*)(p+0x44)=0.0f;
        *(f32*)(p+0x268)=5.0f;
    }
    ApproachClamped(p+0x3c,*(f32*)(p+0x264),0.3f,1.0f);
    ApproachClamped(p+0x40,*(f32*)(p+0x268),0.3f,1.0f);
    ((JGeometry::TVec3<f32>*)(p+0xc))->add(*(JGeometry::TVec3<f32>*)(p+0x3c));
    if (*(s32*)(p+0x230)!=6) {
        box.i.x=0.5f*(box.i.x-box.f.x)+box.f.x; box.f.y=0.5f*(box.i.y-box.f.y)+box.f.y;
        for(int n=0;n<4;n++) {
            player=Actor_FindOverlappingPlayer(p,0,0,0,n);
            if(player>=0) {
                s32 index;
                u16 angle;
                Actor_FindNearestPlayer(p,*(void**)(p+0x198),&angle,&index,0,0,player,2);
                if(index>=0) {
                    innerRoom=*(s32*)(p+4);
                    if(!gnma_cfgFlagId(innerRoom)) *(s32*)(p+0x98)=index;
                    else if(!(index&2)) *(s32*)(p+0x98)=index;
                    else if(angle<0x8000) *(s32*)(p+0x98)=0;
                    else *(s32*)(p+0x98)=1;
                    *(s32*)(p+0x250)=*(s32*)(p+0x98)<<2;
                    *(f32*)(p+0x3c)=-10.0f*JMASinShort(angle);
                    *(f32*)(p+0x40)=-10.0f*JMACosShort(angle);
                }
                JGeometry::TVec2<f32> pos;
                pos.set(box.i.x,box.f.y);
                if(Player_HitGroupFromPosition(player,&pos)) {
                    SpawnParticleEffect(*(s32*)(p+4),p+0xc,0x117,0,1,0,0,1,1.0f);
                    SpawnParticleEffect(*(s32*)(p+4),p+0xc,0x118,0,1,0,0,1,1.0f);
                    Actor_PlaySound(p,0x400d1,0);
                }
                *(s32*)(p+0x230)=5;
            }
        }
    }
    if(*(s32*)(p+0x23c)==0) {
        Actor_HitOverlappingPlayers(p,-100,-1,1);
        if(!*(void**)(p+0x27c) && !*(void**)(p+0x280)) {
            s32 fire = fn_801F2718(p,'FIRE');
            if(fire<0) fire=fn_801F2718(p,'BLZE');
            if(fire>=0) {
            *(void**)(p+0x27c)=SpawnParticleEffect(*(s32*)(p+4),p+0xc,0xbb,0,-1,0,0,1,1.0f);
            *(void**)(p+0x280)=SpawnParticleEffect(*(s32*)(p+4),p+0xc,0xbc,0,1,0,0,1,1.0f);
            *(s32*)(p+0x23c)=200;
            }
        }
    } else {
        Actor_HitOverlappingPlayers(p,*(s32*)(p+0x114),-1,8);
        UpdateEmitterPosition(*(void**)(p+0x27c),p+0xc,0,-1,1);
        UpdateEmitterPosition(*(void**)(p+0x280),p+0xc,0,1,1);
        if(*(s32*)(p+0x23c)==1) {
            for(int n=0;n<2;++n) {
                if(((Handles_gnma*)p)->h[n]) {
                    ((JPABaseEmitter*)((Handles_gnma*)p)->h[n])->becomeInvalidEmitter();
                    ((Handles_gnma*)p)->h[n]=0;
                }
            }
            *(s32*)(p+0x230)=3;
        }
    }
    fn_801EF510(p);
    JGeometry::TVec3<f32> collision;
    collision.zero();
    u8 hit=Actor_ResolveTerrainCollision(p,&collision,0);
    switch(*(s32*)(p+0x230)) {
    case 0:
        Sound_StartBgm(gSoundMgr,0x1000004,0,0);
        *(s32*)(p+0x230)=1;
    case 1:
        *(f32*)(p+0x44)=0.0f; *(f32*)(p+0x40)=0.0f; *(f32*)(p+0x3c)=0.0f;
switch(*(s32*)(p+0x98)) {
case 0: *(f32*)(p+0x264)=1.0f; *(f32*)(p+0x268)=0.0f; *(f32*)(p+0x26c)=0.0f; break;
case 1: *(f32*)(p+0x264)=-1.0f; *(f32*)(p+0x268)=0.0f; *(f32*)(p+0x26c)=0.0f; break;
case 2: *(f32*)(p+0x264)=0.0f; *(f32*)(p+0x268)=1.0f; *(f32*)(p+0x26c)=0.0f; break;
case 3: *(f32*)(p+0x264)=0.0f; *(f32*)(p+0x268)=-1.0f; *(f32*)(p+0x26c)=0.0f; break;
}
        *(s32*)(p+0x234)=0;
        *(s32*)(p+0x238)=(s32)(100.0f*gnmaRand01())+50;
        *(s32*)(p+0x244)=0;
        *(s32*)(p+0x230)=2;
    case 2:
        if(hit) {
            s32 hitRoom=*(s32*)(p+4);
            u8 turn=0;
            if(!((u8*)((char*)GetAreaManager()+0x131df))[hitRoom]) turn=1;
            else if(collision.y!=lbl_8053E744) {
                if((collision.x>lbl_8053E744 && *(f32*)(p+0x3c)<lbl_8053E744) ||
                   (collision.x<0.0f && *(f32*)(p+0x3c)>0.0f)) turn=1;
            }
            if(turn==1) {
                if(*(s32*)(p+0x238)<5) *(s32*)(p+0x238)=5;
                if(*(s32*)(p+0x240)==0) {
                    s32 turnRoom=*(s32*)(p+4);
                    if(!((u8*)((char*)GetAreaManager()+0x131df))[turnRoom]) {
                        *(s32*)(p+0x98)^=2;
                        if(gnmaRand01()<0.5f) *(s32*)(p+0x98)^=1;
                        box.i.x=*(f32*)(p+0xc); box.f.x=*(f32*)(p+0x10); box.f.y=*(f32*)(p+0x14);
*(f32*)(p+0x44)=0.0f; *(f32*)(p+0x40)=0.0f; *(f32*)(p+0x3c)=0.0f;
switch(*(s32*)(p+0x98)) {
case 0: *(f32*)(p+0x264)=16.0f; *(f32*)(p+0x268)=0.0f; *(f32*)(p+0x26c)=0.0f; break;
case 1: *(f32*)(p+0x264)=-16.0f; *(f32*)(p+0x268)=0.0f; *(f32*)(p+0x26c)=0.0f; break;
case 2: *(f32*)(p+0x264)=0.0f; *(f32*)(p+0x268)=16.0f; *(f32*)(p+0x26c)=0.0f; break;
case 3: *(f32*)(p+0x264)=0.0f; *(f32*)(p+0x268)=-16.0f; *(f32*)(p+0x26c)=0.0f; break;
}
((JGeometry::TVec3<f32>*)(p+0xc))->add(*(JGeometry::TVec3<f32>*)(p+0x264));
if ((u8)Actor_ResolveTerrainCollision(p,0,0)) *(s32*)(p+0x98)^=1;
*(f32*)(p+0xc)=box.i.x; *(f32*)(p+0x10)=box.f.x; *(f32*)(p+0x14)=box.f.y;
                    } else {
                        *(s32*)(p+0x240)=(s32)(30.0f*gnmaRand01())+30;
                        *(s32*)(p+0x98)^=1;
                    }
                    *(s32*)(p+0x234)=0;
                    *(f32*)(p+0x44)=0.0f; *(f32*)(p+0x40)=0.0f; *(f32*)(p+0x3c)=0.0f;
switch(*(s32*)(p+0x98)) {
case 0: *(f32*)(p+0x264)=1.0f; *(f32*)(p+0x268)=0.0f; *(f32*)(p+0x26c)=0.0f; break;
case 1: *(f32*)(p+0x264)=-1.0f; *(f32*)(p+0x268)=0.0f; *(f32*)(p+0x26c)=0.0f; break;
case 2: *(f32*)(p+0x264)=0.0f; *(f32*)(p+0x268)=1.0f; *(f32*)(p+0x26c)=0.0f; break;
case 3: *(f32*)(p+0x264)=0.0f; *(f32*)(p+0x268)=-1.0f; *(f32*)(p+0x26c)=0.0f; break;
}
                }
            }
        }
        if(*(s32*)(p+0x234)==0) {
            *(s32*)(p+0x250)=(*(s32*)(p+0x98)<<2)+*(s32*)(p+0x244);
            *(s32*)(p+0x234)=5;
            ++*(s32*)(p+0x244);
            *(s32*)(p+0x244)&=3;
        }
        if(*(s32*)(p+0x238)!=0) break;
        *(s32*)(p+0x230)=3;
    case 3:
        *(f32*)(p+0x26c)=0.0f; *(f32*)(p+0x268)=0.0f; *(f32*)(p+0x264)=0.0f;
        *(f32*)(p+0x44)=0.0f; *(f32*)(p+0x40)=0.0f; *(f32*)(p+0x3c)=0.0f;
        *(s32*)(p+0x238)=30;
        *(s32*)(p+0x230)=4;
    case 4:
        if(*(s32*)(p+0x238)==0) {
            *(s32*)(p+0x98)=(s32)(4.0f*gnmaRand01());
            *(s32*)(p+0x98)&=3;
            s32 walkRoom=*(s32*)(p+4);
            if(!((u8*)((char*)GetAreaManager()+0x131df))[walkRoom]) {box.i.x=*(f32*)(p+0xc); box.f.x=*(f32*)(p+0x10); box.f.y=*(f32*)(p+0x14);
*(f32*)(p+0x44)=0.0f; *(f32*)(p+0x40)=0.0f; *(f32*)(p+0x3c)=0.0f;
switch(*(s32*)(p+0x98)) {
case 0: *(f32*)(p+0x264)=16.0f; *(f32*)(p+0x268)=0.0f; *(f32*)(p+0x26c)=0.0f; break;
case 1: *(f32*)(p+0x264)=-16.0f; *(f32*)(p+0x268)=0.0f; *(f32*)(p+0x26c)=0.0f; break;
case 2: *(f32*)(p+0x264)=0.0f; *(f32*)(p+0x268)=16.0f; *(f32*)(p+0x26c)=0.0f; break;
case 3: *(f32*)(p+0x264)=0.0f; *(f32*)(p+0x268)=-16.0f; *(f32*)(p+0x26c)=0.0f; break;
}
((JGeometry::TVec3<f32>*)(p+0xc))->add(*(JGeometry::TVec3<f32>*)(p+0x264));
if ((u8)Actor_ResolveTerrainCollision(p,0,0)) *(s32*)(p+0x98)^=1;
*(f32*)(p+0xc)=box.i.x; *(f32*)(p+0x10)=box.f.x; *(f32*)(p+0x14)=box.f.y;}
            else *(s32*)(p+0x98)&=1;
            *(s32*)(p+0x230)=1;
        }
        break;
    case 5:
        *(f32*)(p+0x26c)=0.0f; *(f32*)(p+0x268)=0.0f; *(f32*)(p+0x264)=0.0f;
        *(s32*)(p+0x230)=6;
    case 6:
        if((f32)fabs(*(f32*)(p+0x264)-*(f32*)(p+0x3c))<0.1f &&
           (f32)fabs(*(f32*)(p+0x268)-*(f32*)(p+0x40))<0.1f) *(s32*)(p+0x230)=1;
        break;
    }
}



// GNMA destructor
extern "C" void* fn_801AC324(char* this_, s16 freeFlag) {
    if (this_ != 0) {
        *(void**)this_ = lbl_804A307C;
        for (int i = 0; i < 2; i++) {
            ReleaseEmitter(((Handles_gnma*)this_)->h[i]);
        }
        s32 kind = *(s32*)(this_ + 0x254);
        if (kind == 2 || kind == 3) {
            if (--gGnmaBigCount == 0 && *(s32*)(gGameContext + 0x4c) != 9) {
                fn_80138B7C(gGameContext);
            }
        }
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

extern "C" s32 DirectionToAngle(u16 angle);
extern const f32 lbl_8053E744;
extern const f32 lbl_8053E7B0;

extern "C" void fn_801AC1F4(char* p) {
    if (*(s32*)(p + 0x25c) == *(s32*)(p + 0x108)) {
        return;
    }
    if (*(s32*)(p + 0x258) > 0) {
        (*(s32*)(p + 0x258))--;
    }
    if (*(s32*)(p + 0x258) <= 0) {
        *(u32*)(p + 0xb0) = 0;
    }
    *(s32*)(p + 0x25c) = *(s32*)(p + 0x108);
    s32 mode = *(s32*)(p + 0x254);
    if (mode == 1 || mode == 3) {
        *(f32*)(p + 0x26c) = lbl_8053E744;
        *(f32*)(p + 0x268) = lbl_8053E744;
        *(f32*)(p + 0x264) = lbl_8053E744;
        *(f32*)(p + 0x44) = lbl_8053E744;
        *(f32*)(p + 0x40) = lbl_8053E744;
        *(f32*)(p + 0x3c) = lbl_8053E744;
        *(u32*)(p + 0xb0) = 0x0a040004;
        *(s32*)(p + 0x248) = 1;
        *(s32*)(p + 0x230) = 12;
    } else {
        u16 ang = (u16)*(u32*)(p + 0x98) + 0x8000;
        *(f32*)(p + 0x3c) = lbl_8053E7B0 * JMASSin(DirectionToAngle(ang));
        *(f32*)(p + 0x40) = lbl_8053E7B0 * JMASCos(DirectionToAngle(ang));
        *(s32*)(p + 0x230) = 5;
    }
}

extern "C" void Actor_DrawTexture(void* actor, void* res, DrawRec* rec, s32 n, f32 a, f32 b, f32 c);
extern u32 lbl_804A3020[];
extern const f32 lbl_8053E740;
extern const f32 lbl_8053E748;
extern const f32 lbl_8053E74C;

static inline void tu_setScale(f32 (*mtx)[4], f32 sx, f32 sy) {
    f32 zero = lbl_8053E744;
    mtx[0][0] = sx;
    mtx[0][1] = zero;
    mtx[0][2] = zero;
    mtx[1][0] = zero;
    mtx[1][1] = sy;
    mtx[1][2] = zero;
    mtx[2][0] = zero;
    mtx[2][1] = zero;
    mtx[2][2] = sy;
    mtx[0][3] = zero;
    mtx[1][3] = zero;
    mtx[2][3] = zero;
}

class GnmaResMgr {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void* getRes(u32 type, u32 name);
};

extern "C" void fn_801AAC8C(char* p) {
    DrawRec rec;
    f32 mtx[3][4];
    f32 sx = *(f32*)(p + 0x270);
    if (*(s32*)(p + 0x98) == 0) {
        sx *= lbl_8053E740;
    }
    tu_setScale(mtx, sx, *(f32*)(p + 0x274));
    rec.w18 = mtx;
    s32 n = 4;
    f32 scale = lbl_8053E748;
    s32 mode = *(s32*)(p + 0x254);
    if (mode == 0 || mode == 2) {
        n = 3;
        scale = lbl_8053E74C;
    }
    void* res = (*(GnmaResMgr**)(gGameContext + GAME_UI_ARCHIVE))->getRes('TIMG', lbl_804A3020[*(s32*)(p + 0x250)]);
    Actor_DrawTexture(p, res, &rec, n, lbl_8053E744, scale, lbl_8053E744);
}

extern const f32 lbl_8053E754;

struct GnmaRandom {
    u32 seed;
    u32 get() {
        seed = 0x19660d * seed + 0x3c6ef35f;
        return seed;
    }
    f32 get_ufloat_1() {
        union { f32 f; u32 s; } out;
        out.s = (get() >> 9) | 0x3f800000;
        return out.f - lbl_8053E754;
    }
};

extern "C" u8* GetAreaManager(void);
extern "C" s32 Sound_StopBgm(void* mgr, s32 handle);
extern void* gSoundMgr;
extern const f32 lbl_8053E758;
extern const f32 lbl_8053E75C;
extern const f32 lbl_8053E770;
extern const f32 lbl_8053E774;
extern const f32 lbl_8053E778;
extern const f32 lbl_8053E77C;
extern const f32 lbl_8053E794;
extern const f32 lbl_8053E7B8;
extern const f32 lbl_8053E7C0;
extern const f32 lbl_8053E7C4;
extern const f32 lbl_8053E7C8;

#ifndef GNMA_CFG_DEFINED
#define GNMA_CFG_DEFINED
struct GnmaCfg { u8 pad[0x131df]; u8 flags[8]; };
static inline u8 gnma_cfgFlagId(s32 id) {
    u8* cfg = GetAreaManager();
    return cfg[id + 0x131df];
}
#define gnma_cfgFlag(p) gnma_cfgFlagId(*(s32*)((p) + 0x4))
#endif

enum GnmaKind {
    GNMA_KIND_SMALL_A = 0,
    GNMA_KIND_SMALL_B = 1,
    GNMA_KIND_BIG_A = 2, /* the first big one alive starts music 0x3C */
    GNMA_KIND_BIG_B = 3
};

// GNMA actor fields used by its init (an Actor, 0x230 bytes, comes first).
struct GnmaActor {
    /* 0x000 */ u8 pad0[0x60];
    /* 0x060 */ f32 mHitBox[3][4];  /* x0, y0, x1, y1 */
    /* 0x090 */ u32 mSpawnParam;
    /* 0x094 */ u8 pad94[4];
    /* 0x098 */ s32 mVariant;
    /* 0x09C */ u8 pad9C[0xB0 - 0x9C];
    /* 0x0B0 */ u32 mHitFlags;
    /* 0x0B4 */ u8 padB4[4];
    /* 0x0B8 */ s32 field_B8;
    /* 0x0BC */ s32 field_BC;
    /* 0x0C0 */ s32 field_C0;
    /* 0x0C4 */ u8 padC4[0x108 - 0xC4];
    /* 0x108 */ s32 mPriority;
    /* 0x10C */ u8 pad10C[0x230 - 0x10C];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 mTimers[4];
    /* 0x244 */ s32 field_244;
    /* 0x248 */ s32 field_248;
    /* 0x24C */ s32 field_24C;
    /* 0x250 */ s32 mAnimFrame;
    /* 0x254 */ s32 mKind;          /* GnmaKind, from the spawn parameter */
    /* 0x258 */ s32 field_258;
    /* 0x25C */ s32 mBasePriority;
    /* 0x260 */ s32 field_260;
    /* 0x264 */ f32 field_264[3];
    /* 0x270 */ f32 field_270[3];
    /* 0x27C */ void* mEmitters[2];
};

// GNMA init: sets its hit boxes, clears its state, picks a random variant and sets up the small or big
// kind from the spawn parameter; the first big one alive starts its music.
extern "C" void Gnma_Init(char* this_) {
    GnmaActor* gnma = (GnmaActor*)this_;
    gnma->mHitBox[0][0] = lbl_8053E7B0;
    gnma->mHitBox[0][1] = lbl_8053E7C0;
    gnma->mHitBox[0][2] = lbl_8053E7C4;
    gnma->mHitBox[0][3] = lbl_8053E794;
    gnma->mHitBox[2][0] = lbl_8053E770;
    gnma->mHitBox[2][1] = lbl_8053E7C0;
    gnma->mHitBox[2][2] = lbl_8053E774;
    gnma->mHitBox[2][3] = lbl_8053E794;
    gnma->mHitBox[1][0] = lbl_8053E778;
    gnma->mHitBox[1][1] = lbl_8053E778;
    gnma->mHitBox[1][2] = lbl_8053E77C;
    gnma->mHitBox[1][3] = lbl_8053E77C;
    gnma->mKind = gnma->mSpawnParam & 0xf;
    gnma->field_244 = 0;
    gnma->field_248 = 0;
    gnma->field_24C = 0;
    for (int i = 0; i < 4; i++) {
        gnma->mTimers[i] = 0;
    }
    gnma->mEmitters[0] = 0;
    gnma->mEmitters[1] = 0;
    gnma->field_B8 = 1;
    gnma->mVariant = (s32)(lbl_8053E7B8 * ((GnmaRandom*)(gGameContext + GAME_RNG_SEED))->get_ufloat_1());
    gnma->mVariant &= 3;
    if (gnma_cfgFlag(this_)) {
        gnma->mVariant &= 1;
    }
    gnma->mAnimFrame = (gnma->mVariant << 2) + gnma->field_244;
    gnma->field_264[2] = lbl_8053E744;
    gnma->field_264[1] = lbl_8053E744;
    gnma->field_264[0] = lbl_8053E744;
    gnma->mPriority = 0x3ef;
    gnma->field_258 = 3;
    gnma->field_260 = gnma->mVariant;
    gnma->mHitFlags = 0x0a040010;
    s32 kind = gnma->mKind;
    if (kind == GNMA_KIND_SMALL_A || kind == GNMA_KIND_BIG_A) {
        gnma->field_258 = 2;
        gnma->field_BC = 2;
        gnma->field_270[0] = lbl_8053E754;
        gnma->field_270[1] = lbl_8053E754;
        gnma->field_270[2] = lbl_8053E754;
        if (gnma_cfgFlag(this_)) {
            gnma->mHitBox[2][0] = lbl_8053E7C8;
            gnma->mHitBox[2][1] = lbl_8053E7C0;
            gnma->mHitBox[2][2] = lbl_8053E7B8;
            gnma->mHitBox[2][3] = lbl_8053E794;
        }
        gnma->mState = 1;
        if (gnma->mKind == GNMA_KIND_BIG_A && gGnmaBigCount == 0) {
            Sound_StopBgm(gSoundMgr, 0x3c);
            gGnmaBigCount++;
            gnma->mState = 0;
        }
    } else {
        gnma->field_BC = 3;
        gnma->mPriority = 0x3f2;
        gnma->field_260 = gnma->mVariant & 1;
        gnma->mVariant = 2;
        gnma->mHitFlags = 0x0a040004;
        gnma->field_270[0] = lbl_8053E758;
        gnma->field_270[1] = lbl_8053E75C;
        gnma->field_270[2] = lbl_8053E75C;
        gnma->field_C0 = 3;
        gnma->mVariant &= 1;
        gnma->mAnimFrame = 0x13;
        gnma->mState = 8;
        if (gnma->mKind == GNMA_KIND_BIG_B && gGnmaBigCount == 0) {
            Sound_StopBgm(gSoundMgr, 0x3c);
            gGnmaBigCount++;
            gnma->mState = 7;
        }
    }
    gnma->mBasePriority = gnma->mPriority;
}

// Construct each shared JAS pool once and register its destructor for shutdown.
#include "JSystem/JAudio/JASFakeMatchFSA.h"
