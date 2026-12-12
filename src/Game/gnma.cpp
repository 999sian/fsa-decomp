// GNMA actor. TU 801AAC8C-801AC8EC.
// Functions: draw (TODO), update (slot 3), state handlers (TODO), hit reaction
// (TODO), dtor, init (TODO).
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
extern "C" void fn_801EE434(void* handle);
extern "C" void fn_80138B7C(void* game);
extern "C" void fn_801AB6A8(char* this_);
extern "C" u8* fn_802D6A9C(void);
extern "C" void fn_801AAF44(char* this_);
extern void* lbl_804A307C[];
extern char* lbl_8053AAF8;
extern s32 lbl_8053ABD8;
extern void* lbl_8053AB10;
extern void* lbl_8053AF80;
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
extern "C" int fn_801F285C(void* p, s32 a, s32 b, s32 c, s32 d);
extern "C" void fn_8030C210(void* a, void* b);
extern "C" s32 fn_801F3D94(void* p, s32 n);
extern "C" u32 fn_801F2618(void* p, void* a, s32 b);
extern "C" u8 fn_801F2DB4(void* p, u32 a, u32 b, s32 c);
extern "C" void fn_801F71A4(void* v, f32 a, f32 b, f32 c);
extern "C" void fn_801F2B7C(void* p, s32 a, s32 b, s32 c);
extern "C" void fn_801EEC98(void* p, void* h, u16* out, s32* a, void* b, void* c, s32 d, s32 e);
extern "C" void* fn_801F856C(void);
extern "C" s32 Actor_CreateByID(void* mgr, u32 id, s32 room, void* pos, s32 a, s32 b, s32 c);
extern "C" void* fn_801F666C(void* mgr, s32 idx);
extern "C" s32 ClassifyBamAngleToQuadrant(u16 a);
extern "C" void fn_80458FF0(void* a, s32 b, s32 c, s32 d);

struct GnmaTimers { u8 pad[0x234]; s32 t[4]; };

#ifndef GNMA_CFG_DEFINED
#define GNMA_CFG_DEFINED
struct GnmaCfg { u8 pad[0x131df]; u8 flags[8]; };
static inline u8 gnma_cfgFlagId(s32 id) {
    u8* cfg = fn_802D6A9C();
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
    char* game = lbl_8053AAF8;
    *(u32*)(game + 0xb4) = *(u32*)(game + 0xb4) * 0x19660d + 0x3c6ef35f;
    union { u32 bits; f32 value; } out;
    out.bits = (*(u32*)(game + 0xb4) >> 9) | 0x3f800000;
    return out.value - lbl_8053E754;
}
static inline f32 gnmaSinShort(s16 angle) {
    return *(f32*)(sincosTable___5JMath + (((u16)angle >> 5) << 3));
}
static inline f32 gnmaCosShort(s16 angle) {
    return *(f32*)(sincosTable___5JMath + (((u16)angle >> 5) << 3) + 4);
}
// Starts walking in the direction at +0x260; fewer bodies left means faster.
static inline void gnmaStartWalk(char* p) {
    *(s32*)(p + 0x98) = *(s32*)(p + 0x260);
    *(f32*)(p + 0x44) = lbl_8053E744;
    *(f32*)(p + 0x40) = lbl_8053E744;
    *(f32*)(p + 0x3c) = lbl_8053E744;
    f32 speed = lbl_8053E784 + lbl_8053E788 * (f32)(3 - *(s32*)(p + 0x258));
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
extern "C" void fn_801AAF44(char* p) {
    fn_8030C210(*(void**)((u8*)lbl_8053AB10 + 0x24), p + 0xc);
    if (fn_801F3D94(p, 1) != 0) {
        fn_801F2618(p, 0, 0);
        return;
    }
    if (*(s32*)(p + 0x108) < 1000) {
        ((Actor*)p)->v07();
        *(s32*)(p + 0xb0) = 0;
        return;
    }
    f32 sz, sy, sx;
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
    fn_801F71A4(p + 0x3c, *(f32*)(p + 0x264), lbl_8053E750, lbl_8053E754);
    fn_801F71A4(p + 0x40, *(f32*)(p + 0x268), lbl_8053E750, lbl_8053E754);
    *(JGeometry::TVec3<f32>*)(p + 0xc) += *(JGeometry::TVec3<f32>*)(p + 0x3c);
    fn_801F2B7C(p, -100, -1, 1);
    u32 r31 = fn_801F2618(p, 0, 0);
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
    case 7: {
        fn_80458FF0(lbl_8053AF80, 0x1000004, 0, 0);
        *(s32*)(p + 0x230) = 8;
    }
    // fall through
    case 8: {
        *(s32*)(p + 0x234) = 0;
        *(u32*)(lbl_8053AAF8 + 0xb4) = 0x19660d * *(u32*)(lbl_8053AAF8 + 0xb4) + 0x3c6ef35f;
        union { f32 f; u32 s; } out;
        out.s = (*(u32*)(lbl_8053AAF8 + 0xb4) >> 9) | 0x3f800000;
        *(s32*)(p + 0x23c) = (s32)(lbl_8053E780 * (out.f - lbl_8053E754)) + 0xc8;
        *(s32*)(p + 0x244) = 0;
        *(s32*)(p + 0x98) = *(s32*)(p + 0x260);
        *(f32*)(p + 0x44) = lbl_8053E744;
        *(f32*)(p + 0x40) = lbl_8053E744;
        *(f32*)(p + 0x3c) = lbl_8053E744;
        f32 a = lbl_8053E784 + lbl_8053E788 * (f32)(3 - *(s32*)(p + 0x258));
        switch (*(s32*)(p + 0x98)) {
        case 0:
            *(f32*)(p + 0x264) = a;
            *(f32*)(p + 0x268) = lbl_8053E744;
            *(f32*)(p + 0x26c) = lbl_8053E744;
            break;
        case 1:
            *(f32*)(p + 0x264) = -a;
            *(f32*)(p + 0x268) = lbl_8053E744;
            *(f32*)(p + 0x26c) = lbl_8053E744;
            break;
        case 2:
            *(f32*)(p + 0x264) = lbl_8053E744;
            *(f32*)(p + 0x268) = a;
            *(f32*)(p + 0x26c) = lbl_8053E744;
            break;
        case 3:
            *(f32*)(p + 0x264) = lbl_8053E744;
            *(f32*)(p + 0x268) = -a;
            *(f32*)(p + 0x26c) = lbl_8053E744;
            break;
        }
        *(s32*)(p + 0x98) = 2;
        *(s32*)(p + 0x238) = (s32)(lbl_8053E78C - lbl_8053E790 * (f32)(3 - *(s32*)(p + 0x258)));
        *(s32*)(p + 0x230) = 9;
    }
    // fall through
    case 9: {
        if (r31 & 0xff) {
            *(s32*)(p + 0x260) ^= 1;
            *(s32*)(p + 0x98) = *(s32*)(p + 0x260);
            *(f32*)(p + 0x44) = lbl_8053E744;
            *(f32*)(p + 0x40) = lbl_8053E744;
            *(f32*)(p + 0x3c) = lbl_8053E744;
            f32 b = lbl_8053E784 + lbl_8053E788 * (f32)(3 - *(s32*)(p + 0x258));
            switch (*(s32*)(p + 0x98)) {
            case 0:
                *(f32*)(p + 0x264) = b;
                *(f32*)(p + 0x268) = lbl_8053E744;
                *(f32*)(p + 0x26c) = lbl_8053E744;
                break;
            case 1:
                *(f32*)(p + 0x264) = -b;
                *(f32*)(p + 0x268) = lbl_8053E744;
                *(f32*)(p + 0x26c) = lbl_8053E744;
                break;
            case 2:
                *(f32*)(p + 0x264) = lbl_8053E744;
                *(f32*)(p + 0x268) = b;
                *(f32*)(p + 0x26c) = lbl_8053E744;
                break;
            case 3:
                *(f32*)(p + 0x264) = lbl_8053E744;
                *(f32*)(p + 0x268) = -b;
                *(f32*)(p + 0x26c) = lbl_8053E744;
                break;
            }
            *(s32*)(p + 0x98) = 2;
        }
        if (*(s32*)(p + 0x238) == 0) {
            f32 keepz, oldy, keepx;
            keepx = *(f32*)(p + 0xc);
            oldy = *(f32*)(p + 0x10);
            keepz = *(f32*)(p + 0x14);
            *(f32*)(p + 0x10) += lbl_8053E794;
            u16 angle = 0;
            s32 n = 1;
            s32 key = 0;
            fn_801EEC98(p, *(void**)(p + 0x198), &angle, 0, 0, 0, 0, 4);
            if (*(s32*)(p + 0x258) == 1) {
                angle -= 0x2000;
                n = 3;
                key = 0x4f4b544d;
            }
            for (s32 i = 0; i < n; i++) {
                s32 id = Actor_CreateByID(fn_801F856C(), 0x4f4b544d, *(s32*)(p + 0x4), p + 0xc, 4, -1, -1);
                if (id >= 0) {
                    char* na = (char*)fn_801F666C(fn_801F856C(), id);
                    if (na != 0) {
                        f32* tab = (f32*)((char*)sincosTable___5JMath + (((u32)angle >> 2) & 0x3ff8));
                        JGeometry::TVec3f velocity;
                        velocity.set(lbl_8053E798 * tab[0], lbl_8053E798 * tab[1], lbl_8053E744);
                        *(JGeometry::TVec3f*)(na + 0x3c) = velocity;
                        *(s32*)(na + 0x98) = ClassifyBamAngleToQuadrant(angle);
                        *(s32*)(p + 0x238) = (s32)(lbl_8053E78C - lbl_8053E790 * (f32)(3 - *(s32*)(p + 0x258)));
                    }
                }
                angle += 0x2000;
            }
            *(f32*)(p + 0xc) = keepx;
            *(f32*)(p + 0x10) = oldy;
            *(f32*)(p + 0x14) = keepz;
        }
        if (*(s32*)(p + 0x234) == 0) {
            if (*(s32*)(p + 0x248) == 0) {
                *(s32*)(p + 0x250) = *(s32*)(p + 0x244) + 0x13;
            } else {
                *(s32*)(p + 0x250) = *(s32*)(p + 0x244) + 8;
            }
            *(s32*)(p + 0x234) = 5;
            *(s32*)(p + 0x244) = (*(s32*)(p + 0x244) + 1) & 3;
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
    } break;
    case 10:
        *(s32*)(p + 0x234) = 0;
        *(s32*)(p + 0x244) = 0;
        *(s32*)(p + 0x230) = 11;
        // fall through
    case 11:
        if (*(s32*)(p + 0x234) == 0) {
            *(s32*)(p + 0x234) = 12;
            *(s32*)(p + 0x250) = *(s32*)(p + 0x244) + 0x10;
            *(s32*)(p + 0x244) = *(s32*)(p + 0x244) + 1;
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
            *(s32*)(p + 0x244) = *(s32*)(p + 0x244) - 1;
            if (*(s32*)(p + 0x244) >= 0) {
                break;
            }
            *(s32*)(p + 0x248) = 0;
            *(s32*)(p + 0x230) = 8;
        }
        break;
    }
}
#pragma fp_contract reset
extern "C" u8 fn_802379E4(s32, void*);
extern "C" JPABaseEmitter* fn_8013CC50(s32, void*, s32, s32, s32, s32, s32, s32, f32);
extern "C" void fn_8013CB44(void*, void*, s32, s32, s32);
extern "C" void fn_801F0E34(void*, u32, s32);
extern "C" s32 fn_801F2718(void*, u32);
extern "C" void fn_801EF510(void*);
extern "C" double fabs(double);
extern "C" void fn_801AB6A8(char* p) {
    HitBox box;
    int i;
    int player;
    s32 innerRoom;
    s32 room;
    JGeometry::TVec2<f32> offset;
    offset.set(*(f32*)(p+0xc),*(f32*)(p+0x10));
    box.set(*(HitBox*)(p+0x60));
    box.addPos(offset);
    if (fn_801F3D94(p,1)) {fn_801F2618(p,0,0); return;}
    if (*(s32*)(p+0x108)<1000) {((Actor*)p)->v07(); return;}
    i=*(s32*)(p+4);
    if (((u8*)((char*)fn_802D6A9C()+0x131df))[i]) {
        *(f32*)(p+0x10)-=*(f32*)(p+0x14);
        *(f32*)(p+0x14)=0.0f;
        *(f32*)(p+0x44)=0.0f;
        *(f32*)(p+0x268)=5.0f;
    }
    fn_801F71A4(p+0x3c,*(f32*)(p+0x264),0.3f,1.0f);
    fn_801F71A4(p+0x40,*(f32*)(p+0x268),0.3f,1.0f);
    ((JGeometry::TVec3<f32>*)(p+0xc))->add(*(JGeometry::TVec3<f32>*)(p+0x3c));
    if (*(s32*)(p+0x230)!=6) {
        box.i.x=0.5f*(box.i.x-box.f.x)+box.f.x; box.f.y=0.5f*(box.i.y-box.f.y)+box.f.y;
        for(i=0;i<4;i++) {
            if((player=fn_801F285C(p,0,0,0,i))>=0) {
                s32 index;
                u16 angle;
                fn_801EEC98(p,*(void**)(p+0x198),&angle,&index,0,0,player,2);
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
                if(fn_802379E4(player,&pos)) {
                    fn_8013CC50(*(s32*)(p+4),p+0xc,0x117,0,1,0,0,1,1.0f);
                    fn_8013CC50(*(s32*)(p+4),p+0xc,0x118,0,1,0,0,1,1.0f);
                    fn_801F0E34(p,0x400d1,0);
                }
                *(s32*)(p+0x230)=5;
            }
        }
    }
    if(*(s32*)(p+0x23c)==0) {
        fn_801F2B7C(p,-100,-1,1);
        if(!*(void**)(p+0x27c) && !*(void**)(p+0x280)) {
            s32 fire = fn_801F2718(p,'FIRE');
            if(fire<0) fire=fn_801F2718(p,'BLZE');
            if(fire>=0) {
            *(void**)(p+0x27c)=fn_8013CC50(*(s32*)(p+4),p+0xc,0xbb,0,-1,0,0,1,1.0f);
            *(void**)(p+0x280)=fn_8013CC50(*(s32*)(p+4),p+0xc,0xbc,0,1,0,0,1,1.0f);
            *(s32*)(p+0x23c)=200;
            }
        }
    } else {
        fn_801F2B7C(p,*(s32*)(p+0x114),-1,8);
        fn_8013CB44(*(void**)(p+0x27c),p+0xc,0,-1,1);
        fn_8013CB44(*(void**)(p+0x280),p+0xc,0,1,1);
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
    u32 hit=fn_801F2618(p,&collision,0);
    switch(*(s32*)(p+0x230)) {
    case 0:
        fn_80458FF0(lbl_8053AF80,0x1000004,0,0);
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
        if((u8)hit) {
            innerRoom=*(s32*)(p+4);
            u32 turn=0;
            if(!((u8*)((char*)fn_802D6A9C()+0x131df))[innerRoom]) turn=1;
            else if(collision.y!=lbl_8053E744) {
                if((collision.x>0.0f && *(f32*)(p+0x3c)<0.0f) ||
                   (collision.x<0.0f && *(f32*)(p+0x3c)>0.0f)) turn=1;
            }
            if((u8)turn==1) {
                if(*(s32*)(p+0x238)<5) *(s32*)(p+0x238)=5;
                if(*(s32*)(p+0x240)==0) {
                    innerRoom=*(s32*)(p+4);
                    if(!((u8*)((char*)fn_802D6A9C()+0x131df))[innerRoom]) {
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
if ((u8)fn_801F2618(p,0,0)) *(s32*)(p+0x98)^=1;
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
            innerRoom=*(s32*)(p+4);
            if(!((u8*)((char*)fn_802D6A9C()+0x131df))[innerRoom]) {box.i.x=*(f32*)(p+0xc); box.f.x=*(f32*)(p+0x10); box.f.y=*(f32*)(p+0x14);
*(f32*)(p+0x44)=0.0f; *(f32*)(p+0x40)=0.0f; *(f32*)(p+0x3c)=0.0f;
switch(*(s32*)(p+0x98)) {
case 0: *(f32*)(p+0x264)=16.0f; *(f32*)(p+0x268)=0.0f; *(f32*)(p+0x26c)=0.0f; break;
case 1: *(f32*)(p+0x264)=-16.0f; *(f32*)(p+0x268)=0.0f; *(f32*)(p+0x26c)=0.0f; break;
case 2: *(f32*)(p+0x264)=0.0f; *(f32*)(p+0x268)=16.0f; *(f32*)(p+0x26c)=0.0f; break;
case 3: *(f32*)(p+0x264)=0.0f; *(f32*)(p+0x268)=-16.0f; *(f32*)(p+0x26c)=0.0f; break;
}
((JGeometry::TVec3<f32>*)(p+0xc))->add(*(JGeometry::TVec3<f32>*)(p+0x264));
if ((u8)fn_801F2618(p,0,0)) *(s32*)(p+0x98)^=1;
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
            fn_801EE434(((Handles_gnma*)this_)->h[i]);
        }
        s32 kind = *(s32*)(this_ + 0x254);
        if (kind == 2 || kind == 3) {
            if (--lbl_8053ABD8 == 0 && *(s32*)(lbl_8053AAF8 + 0x4c) != 9) {
                fn_80138B7C(lbl_8053AAF8);
            }
        }
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

extern "C" s32 fn_801F6874(u16 angle);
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
        *(f32*)(p + 0x3c) = lbl_8053E7B0 * JMASSin(fn_801F6874(ang));
        *(f32*)(p + 0x40) = lbl_8053E7B0 * JMASCos(fn_801F6874(ang));
        *(s32*)(p + 0x230) = 5;
    }
}

extern "C" void fn_801EFD34(void* actor, void* res, DrawRec* rec, s32 n, f32 a, f32 b, f32 c);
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
    void* res = (*(GnmaResMgr**)(lbl_8053AAF8 + 0xa4))->getRes('TIMG', lbl_804A3020[*(s32*)(p + 0x250)]);
    fn_801EFD34(p, res, &rec, n, lbl_8053E744, scale, lbl_8053E744);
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

extern "C" u8* fn_802D6A9C(void);
extern "C" s32 fn_80458F9C(void* mgr, s32 handle);
extern void* lbl_8053AF80;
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
    u8* cfg = fn_802D6A9C();
    return cfg[id + 0x131df];
}
#define gnma_cfgFlag(p) gnma_cfgFlagId(*(s32*)((p) + 0x4))
#endif

extern "C" void fn_801AC3F0(char* p) {
    *(f32*)(p + 0x60) = lbl_8053E7B0;
    *(f32*)(p + 0x64) = lbl_8053E7C0;
    *(f32*)(p + 0x68) = lbl_8053E7C4;
    *(f32*)(p + 0x6c) = lbl_8053E794;
    *(f32*)(p + 0x80) = lbl_8053E770;
    *(f32*)(p + 0x84) = lbl_8053E7C0;
    *(f32*)(p + 0x88) = lbl_8053E774;
    *(f32*)(p + 0x8c) = lbl_8053E794;
    *(f32*)(p + 0x70) = lbl_8053E778;
    *(f32*)(p + 0x74) = lbl_8053E778;
    *(f32*)(p + 0x78) = lbl_8053E77C;
    *(f32*)(p + 0x7c) = lbl_8053E77C;
    *(s32*)(p + 0x254) = *(u32*)(p + 0x90) & 0xf;
    *(s32*)(p + 0x244) = 0;
    *(s32*)(p + 0x248) = 0;
    *(s32*)(p + 0x24c) = 0;
    for (int i = 0; i < 4; i++) {
        ((GnmaTimers*)p)->t[i] = 0;
    }
    *(s32*)(p + 0x27c) = 0;
    *(s32*)(p + 0x280) = 0;
    *(s32*)(p + 0xb8) = 1;
    *(s32*)(p + 0x98) = (s32)(lbl_8053E7B8 * ((GnmaRandom*)(lbl_8053AAF8 + 0xb4))->get_ufloat_1());
    *(s32*)(p + 0x98) &= 3;
    if (gnma_cfgFlag(p)) {
        *(s32*)(p + 0x98) &= 1;
    }
    *(s32*)(p + 0x250) = (*(s32*)(p + 0x98) << 2) + *(s32*)(p + 0x244);
    *(f32*)(p + 0x26c) = lbl_8053E744;
    *(f32*)(p + 0x268) = lbl_8053E744;
    *(f32*)(p + 0x264) = lbl_8053E744;
    *(s32*)(p + 0x108) = 0x3ef;
    *(s32*)(p + 0x258) = 3;
    *(s32*)(p + 0x260) = *(s32*)(p + 0x98);
    *(u32*)(p + 0xb0) = 0x0a040010;
    s32 mode = *(s32*)(p + 0x254);
    if (mode == 0 || mode == 2) {
        *(s32*)(p + 0x258) = 2;
        *(s32*)(p + 0xbc) = 2;
        *(f32*)(p + 0x270) = lbl_8053E754;
        *(f32*)(p + 0x274) = lbl_8053E754;
        *(f32*)(p + 0x278) = lbl_8053E754;
        if (gnma_cfgFlag(p)) {
            *(f32*)(p + 0x80) = lbl_8053E7C8;
            *(f32*)(p + 0x84) = lbl_8053E7C0;
            *(f32*)(p + 0x88) = lbl_8053E7B8;
            *(f32*)(p + 0x8c) = lbl_8053E794;
        }
        *(s32*)(p + 0x230) = 1;
        if (*(s32*)(p + 0x254) == 2 && lbl_8053ABD8 == 0) {
            fn_80458F9C(lbl_8053AF80, 0x3c);
            lbl_8053ABD8++;
            *(s32*)(p + 0x230) = 0;
        }
    } else {
        *(s32*)(p + 0xbc) = 3;
        *(s32*)(p + 0x108) = 0x3f2;
        *(s32*)(p + 0x260) = *(s32*)(p + 0x98) & 1;
        *(s32*)(p + 0x98) = 2;
        *(u32*)(p + 0xb0) = 0x0a040004;
        *(f32*)(p + 0x270) = lbl_8053E758;
        *(f32*)(p + 0x274) = lbl_8053E75C;
        *(f32*)(p + 0x278) = lbl_8053E75C;
        *(s32*)(p + 0xc0) = 3;
        *(s32*)(p + 0x98) &= 1;
        *(s32*)(p + 0x250) = 0x13;
        *(s32*)(p + 0x230) = 8;
        if (*(s32*)(p + 0x254) == 3 && lbl_8053ABD8 == 0) {
            fn_80458F9C(lbl_8053AF80, 0x3c);
            lbl_8053ABD8++;
            *(s32*)(p + 0x230) = 7;
        }
    }
    *(s32*)(p + 0x25c) = *(s32*)(p + 0x108);
}

#include "JSystem/JAudio/JASFakeMatchFSA.h"
