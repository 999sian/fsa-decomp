// Functions imported from EverydaySimpleDev/FSA-Decomp (CC0).
// TU 801AC8EC-801AE9C4 (DDGO). Remaining functions are not yet decompiled.
#include "types.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JParticle/JPAEmitter.h"
#define GAME_ACTOR_USE_SDK_VEC
#include "Game/Actor.h"
#include "Game/ItemBase.h"

extern void* lbl_8053AAF8;
#include "JSystem/JMath/JMath.h"
extern void* lbl_8053AB10;
extern void* lbl_8053AF80;
extern f32 lbl_804A3108[];
extern u16 lbl_8053A110[4];
extern f32 lbl_8053E7D0, lbl_8053E7D8, lbl_8053E7E8, lbl_8053E7EC, lbl_8053E7F0, lbl_8053E7F4;
extern f32 lbl_8053E7F8, lbl_8053E7FC, lbl_8053E800, lbl_8053E804, lbl_8053E808, lbl_8053E80C;
extern f32 lbl_8053E810, lbl_8053E814, lbl_8053E818, lbl_8053E81C, lbl_8053E820, lbl_8053E824;
extern "C" void fn_8030C210(void*, void*);
extern "C" void fn_801F71A4(f32*, f32, f32, f32);
extern "C" void fn_801F3D94(void*, s32);
extern "C" void fn_801EF510(void*);
extern "C" u8 fn_801F2618(void*, s32, s32);
extern "C" s32 fn_801F285C(void*, s32, s32, s32, s32);
extern "C" u8 fn_80237948(s32, f32*);
extern "C" void fn_80458FF0(void*, u32, s32, s32);
extern "C" void fn_801EEC98(void*, s32, s32, s32*, s32, s32, s32, s32);
extern "C" s32 fn_801F2718(void*, u32);
extern "C" s32 ClassifyBamAngleToQuadrant(u16);
extern "C" void fn_80134DE4(void*, s32, s32);
// Where a bomb sits in front of the mouth, per direction (normal and big Dodongo).
static f32 sBombOffset[4][2] = {{20.0f, 0.0f}, {-20.0f, 0.0f}, {0.0f, 20.0f}, {0.0f, -26.0f}};
static f32 sBigBombOffset[4][2] = {{36.0f, 8.0f}, {-36.0f, 8.0f}, {0.0f, 28.0f}, {0.0f, -28.0f}};
static f32 sBodyBox[4][4] = {
    {-16.0f, -10.0f, 16.0f, 10.0f},
    {-16.0f, -10.0f, 16.0f, 10.0f},
    {-10.0f, -14.0f, 10.0f, 14.0f},
    {-10.0f, -18.0f, 10.0f, 14.0f},
};
static f32 sMouthBox[4][4] = {
    {8.0f, -12.0f, 32.0f, 10.0f},
    {-32.0f, -12.0f, -8.0f, 10.0f},
    {-10.0f, 8.0f, 10.0f, 32.0f},
    {-10.0f, -36.0f, 10.0f, -12.0f},
};
static inline void DdgoSetSpeed(char* t, f32 speed) {
    *(f32*)(t+0x44)=0.0f; *(f32*)(t+0x40)=0.0f; *(f32*)(t+0x3c)=0.0f;
    switch (*(s32*)(t+0x98)) {
    case 0: *(f32*)(t+0x268)=speed; *(f32*)(t+0x26c)=0.0f; *(f32*)(t+0x270)=0.0f; break;
    case 1: *(f32*)(t+0x268)=-speed; *(f32*)(t+0x26c)=0.0f; *(f32*)(t+0x270)=0.0f; break;
    case 2: *(f32*)(t+0x268)=0.0f; *(f32*)(t+0x26c)=speed; *(f32*)(t+0x270)=0.0f; break;
    case 3: *(f32*)(t+0x268)=0.0f; *(f32*)(t+0x26c)=-speed; *(f32*)(t+0x270)=0.0f; break;
    }
}
static inline f32 DdgoRandomF() {
    u32* seed=(u32*)((char*)lbl_8053AAF8+0xb4);
    *seed=*seed*0x19660d+0x3c6ef35f;
    u32 bits=(*seed>>9)|0x3f800000;
    return *(f32*)&bits-1.0f;
}
static inline void DdgoHalt(char* t) {
    *(f32*)(t+0x270)=0.0f; *(f32*)(t+0x26c)=0.0f; *(f32*)(t+0x268)=0.0f;
    *(f32*)(t+0x44)=0.0f; *(f32*)(t+0x40)=0.0f; *(f32*)(t+0x3c)=0.0f;
}
static inline void DdgoSetBox(char* t, f32 (*boxes)[4], f32 scale) {
    s32 dir=*(s32*)(t+0x98);
    ((JGeometry::TBox2<f32>*)(t+0x60))->set(scale*boxes[dir][0], scale*boxes[dir][1],
                                            scale*boxes[dir][2], scale*boxes[dir][3]);
}
static inline void DdgoChangeState(char* t, s32 state) {
    if (*(s32*)(t+0x290) != state) {
        *(s32*)(t+0x290)=state;
        *(u8*)(t+0x298)=0;
        *(s32*)(t+0x238)=0;
        *(s32*)(t+0x24c)=0;
        switch (*(s32*)(t+0x290)) {
        case 0: *(s32*)(t+0x28c)=0; break;
        case 1: *(s32*)(t+0x28c)=12; *(s32*)(t+0x258)=*(s32*)(t+0x28c); break;
        case 2: *(s32*)(t+0x28c)=24; break;
        case 3: *(s32*)(t+0x28c)=32; break;
        case 4: *(s32*)(t+0x28c)=36; break;
        }
    }
}
static inline void DdgoSetVelocity(char* t, const f32& a, const f32& b) {
    f32 zero=lbl_8053E7D8;
    *(f32*)(t+0x44)=zero; *(f32*)(t+0x40)=zero; *(f32*)(t+0x3c)=zero;
    switch (*(s32*)(t+0x98)) {
    case 0: *(f32*)(t+0x268)=a; *(f32*)(t+0x26c)=zero; *(f32*)(t+0x270)=zero; break;
    case 1: *(f32*)(t+0x268)=b; *(f32*)(t+0x26c)=zero; *(f32*)(t+0x270)=zero; break;
    case 2: *(f32*)(t+0x268)=zero; *(f32*)(t+0x26c)=a; *(f32*)(t+0x270)=zero; break;
    case 3: *(f32*)(t+0x268)=zero; *(f32*)(t+0x26c)=b; *(f32*)(t+0x270)=zero; break;
    }
}
static inline void DdgoStop(char* t) {
    f32 zero=lbl_8053E7D8;
    *(f32*)(t+0x270)=zero; *(f32*)(t+0x26c)=zero; *(f32*)(t+0x268)=zero;
    *(f32*)(t+0x44)=zero; *(f32*)(t+0x40)=zero; *(f32*)(t+0x3c)=zero;
}
static inline s32 DdgoOldDirection(char* t) {
    s32 dir=3;
    s32 frame=*(s32*)(t+0x258);
    if (frame<3) dir=0;
    if (frame>=3 && frame<=5) dir=1;
    if (frame>=6 && frame<=8) dir=2;
    return dir;
}
static inline f32 DdgoRandom() {
    const f32 one = lbl_8053E7D0;
    u32* seed=(u32*)((char*)lbl_8053AAF8+0xb4);
    *seed=*seed*0x19660d+0x3c6ef35f;
    u32 bits=(*seed>>9)|0x3f800000;
    return *(f32*)&bits-one;
}
static inline void DdgoIndexedBox(char* t, f32* boxes, s32 index, f32 scale) {
    f32* box=boxes+index*4;
    f32 l=box[0], top=box[1], b=box[3], r=box[2];
    l=scale*l; top=scale*top; b=scale*b;
    *(f32*)(t+0x60)=l; *(f32*)(t+0x64)=top;
    *(f32*)(t+0x68)=scale*r; *(f32*)(t+0x6c)=b;
}
static inline void DdgoBox(char* t, f32* box, f32 scale) {
    f32 l=box[0], top=box[1], b=box[3], r=box[2];
    l=scale*l; top=scale*top; b=scale*b;
    *(f32*)(t+0x60)=l; *(f32*)(t+0x64)=top;
    *(f32*)(t+0x68)=scale*r; *(f32*)(t+0x6c)=b;
}

// from src/Game/Ddgo_ApplyState_801AE5AC.cpp
// DDGO cluster, part 8/8. Private helper shared by update() state
// handler #2 and setParams. Gated by ->0x238 (a busy/sub-state timer):
// while it's nonzero this is a no-op. Otherwise it dispatches on the
// ->0x290 state field and computes a movement/animation accumulator
// (->0x258) from a per-state speed formula, advancing a step counter
// (->0x24c) and eventually flagging completion via ->0x298. Uses
// fn_801F0E34 (settings-gated event) to fire audio/visual cues at
// specific step counts.
extern "C" void fn_801F0E34(void* this_, int code, int arg2);

struct Ddgo {
    u8 pad0[0x98];
    s32 speed;       // 0x98
    u8 pad1[0x238 - 0x9c];
    s32 subState;    // 0x238
    u8 pad2[0x24c - 0x23c];
    s32 counter;     // 0x24c
    u8 pad3[0x258 - 0x250];
    s32 accum;       // 0x258
    u8 pad4[0x28c - 0x25c];
    s32 base;        // 0x28c
    s32 state;       // 0x290
    u8 pad5[0x298 - 0x294];
    u8 flag;         // 0x298
};

extern "C" void fn_801AE5AC(void* this_) {
    Ddgo* t = (Ddgo*)this_;

    if (t->subState != 0) {
        return;
    }

    switch (t->state) {
    case 0:
        t->subState = 6;
        t->accum = t->base;
        t->accum = t->counter + t->speed * 3 + t->accum;
        t->counter = t->counter + 1;
        if (t->counter > 2) {
            t->counter = 0;
            fn_801F0E34(this_, 0x50029, 0);
        }
        break;

    case 1:
        t->subState = 9;
        t->accum = t->base;
        t->accum = t->counter + t->speed * 3 + t->accum;
        if (t->counter == 0) {
            fn_801F0E34(this_, 0x5002a, 0);
        }
        t->counter = t->counter + 1;
        if (t->counter > 2) {
            t->counter = 2;
            t->flag = 1;
        }
        break;

    case 2:
        t->subState = 9;
        t->accum = t->base;
        t->accum = t->counter + t->speed * 2 + t->accum;
        t->counter = t->counter + 1;
        if (t->counter > 1) {
            t->counter = 1;
            t->flag = 1;
        }
        break;

    case 3:
        t->accum = t->base;
        t->accum = t->accum + t->speed;
        break;

    case 4:
        if (t->counter > 2) {
            t->counter = 3;
            t->flag = 1;
            break;
        }
        t->accum = t->base;
        t->accum = t->accum + t->counter;
        t->subState = 0xa;
        t->counter = t->counter + 1;
        break;

    default:
        break;
    }
}

extern "C" void fn_801AC930(void* this_);

// DDGO update (vtable slot 3)
extern "C" void fn_801AC8EC(char* this_) {
    switch (*(s32*)(this_ + 0x234)) {
    case 0:
    case 2:
        fn_801AC930(this_);
        break;
    case 1:
        break;
    }
}

extern "C" void* fn_804032E8(u32 type, const char* name);
extern "C" void fn_801EFD34(void* this_, void* res, void* rec, s32 n, f32 a, f32 b, f32 c);
extern const char* lbl_804A3208[];
extern void* lbl_8053AAF8;

class DdgoResMgr {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void* getRes(u32 type, const char* name);
};

static inline void DdgoSetScale(f32 (*mtx)[4], f32 sx, f32 sy) {
    mtx[0][0] = sx;
    mtx[0][1] = 0.0f;
    mtx[0][2] = 0.0f;
    mtx[1][0] = 0.0f;
    mtx[1][1] = sy;
    mtx[1][2] = 0.0f;
    mtx[2][0] = 0.0f;
    mtx[2][1] = 0.0f;
    mtx[2][2] = sy;
    mtx[0][3] = 0.0f;
    mtx[1][3] = 0.0f;
    mtx[2][3] = 0.0f;
}

extern "C" void fn_801AC930(void* this_) {
    char* t = (char*)this_;
    DrawRec rec;
    f32 mtx[3][4];
    f32 flip = 1.0f;
    s32 frame = *(s32*)(t + 0x258);
    void* res;

    if (*(u32*)(t + 0x244) & 2) {
        return;
    }
    if ((u32)frame <= 2 || (u32)(frame - 12) <= 2 || (u32)(frame - 24) <= 1 || frame == 32) {
        flip = -1.0f;
    }
    DdgoSetScale(mtx, *(f32*)(t + 0x274) * flip, *(f32*)(t + 0x278));
    rec.w18 = mtx;
    if (*(s32*)(t + 0x294) == 1) {
        frame += 0x24;
        res = fn_804032E8('TIMG', lbl_804A3208[frame]);
    } else {
        res = (*(DdgoResMgr**)((char*)lbl_8053AAF8 + 0xa4))->getRes('TIMG', lbl_804A3208[frame]);
    }
    fn_801EFD34(this_, res, &rec, 7, 0.0f, -2.0f, 0.0f);
}

extern "C" void __dt__5ActorFv(void* this_, int flag);
extern "C" void __dl__FPv(void* this_);
extern "C" void fn_801EE434(void* handle);
extern "C" void* GetActorPool(void);
extern "C" char* ActorPool_GetByHandle(void* mgr, s32 handle);
extern s32 lbl_8053ABE0;

static inline char* DdgoFindActor(s32 id) { return ActorPool_GetByHandle(GetActorPool(), id); }

struct Handles_ddgo { u8 pad[0x29c]; void* h[2]; };
// DDGO destructor
extern void* lbl_804A3334[];
extern "C" void* fn_801ACC14(char* this_, s16 freeFlag) {
    if (this_ != 0) {
        *(void**)this_ = lbl_804A3334;
        s32 h;
        for (int i = 0; i < 2; i++) {
            fn_801EE434(((Handles_ddgo*)this_)->h[i]);
        }
        h = *(s32*)(this_ + 0x260);
        if (h >= 0) {
            char* c = ActorPool_GetByHandle(GetActorPool(), h);
            if (c != 0) {
                *(s32*)(this_ + 0x260) = -1;
                *(s32*)(c + 0x108) = 0;
            }
        }
        if (*(s32*)(this_ + 0x234) == 2) {
            lbl_8053ABE0--;
        }
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

extern "C" void* SpawnParticleEffect(u32 id, void* pos, f32 scale, u32 a, u32 b, u32 c, u32 d, u32 e, u32 g);
extern "C" void UpdateEmitterPosition(void* em, void* pos, s32 a, s32 b, s32 c);
extern "C" u8 fn_801F2B7C(void* this_, s32 a, s32 b, s32 c);
extern "C" u8 fn_801F2B20(void* this_, u32 v);
extern "C" u16 fn_8022461C(f32* p, s32 room);
extern "C" u8 fn_8022517C(f32* p, s32 room);
extern "C" s32 Actor_CreateByID(void* mgr, u32 name, u32 id, f32* pos, u32 arg5, s32 arg6, s32 arg7);
void JPAGetXYZRotateMtx(s16, s16, s16, f32 (*)[4]);
extern s32 lbl_804689C0[];
extern f32 lbl_804A31C8[][4];
extern f32 lbl_8053E7D0;
extern f32 lbl_8053E7E0;
extern f32 lbl_8053E7E4;
// Breathes fire: the flame is a DDGO of its own that stays in front of the mouth.
static inline void DdgoSpawnFlame(char* t, f32* pos) {
    *(s32*)(t+0x260)=Actor_CreateByID(GetActorPool(),'DDGO',*(u32*)(t+4),pos,(*(s32*)(t+0x294)<<4)|1,-1,-1);
    s32 handle=*(s32*)(t+0x260);
    if (handle<0) return;
    char* flame=ActorPool_GetByHandle(GetActorPool(),handle);
    if (!flame) { *(s32*)(t+0x260)=-1; return; }
    *(s32*)(t+0x240)=120;
    *(s32*)(flame+0x98)=*(s32*)(t+0x98);
}
// Swallows a bomb that touches the open mouth.
static inline void DdgoCatchBomb(char* t) {
    *(s32*)(t+0x264)=fn_801F2718(t,'HBMB');
    s32 handle=*(s32*)(t+0x264);
    if (handle<0) return;
    char* bomb=ActorPool_GetByHandle(GetActorPool(),handle);
    if (!bomb || *(u16*)(bomb+0x94)) return;
    if (*(s32*)(t+0x294)==1 && *(u32*)(bomb+0x90)!=8 && *(u32*)(bomb+0x90)!=9) return;
    s32 side=ClassifyBamAngleToQuadrant((s32)(JMath::atanTable_.atan2_(*(f32*)(bomb+0xc)-*(f32*)(t+0xc),*(f32*)(bomb+0x10)-*(f32*)(t+0x10))*10430.378f));
    if (side==*(s32*)(t+0x98)) {
        *(u8*)(bomb+0x280)=1; *(s32*)(t+0x230)=6;
    }
}
static inline void DdgoReleaseFlame(char* t) {
    s32 handle=*(s32*)(t+0x260);
    if (handle>=0) {
        char* flame=ActorPool_GetByHandle(GetActorPool(),handle);
        if (flame) { *(s32*)(t+0x260)=-1; *(s32*)(flame+0x108)=0; }
    }
}
// Pulls the caught bomb into the mouth while shrinking it.
static inline void DdgoPullBomb(char* t, f32* p, f32* q) {
    s32 handle=*(s32*)(t+0x264);
    if (handle>=0) {
        char* bomb=ActorPool_GetByHandle(GetActorPool(),handle);
        if (bomb && !*(u16*)(bomb+0x94)) {
            f32 size=*(f32*)(bomb+0x274);
            q[0]=*(f32*)(bomb+0xc);q[1]=*(f32*)(bomb+0x10);q[2]=*(f32*)(bomb+0x14);
            p[0]=*(f32*)(t+0xc);p[1]=*(f32*)(t+0x10);p[2]=*(f32*)(t+0x14);
            f32 scale=1.0f;
            if (*(s32*)(t+0x294)==1) scale=1.5f;
            p[0]+=scale*sBombOffset[*(s32*)(t+0x98)][0];
            p[1]+=scale*sBombOffset[*(s32*)(t+0x98)][1];
            if (!(*(u32*)(t+0x98)&2)) p[1]+=12.0f*scale;
            fn_801F71A4(&q[0],p[0],0.3f,2.0f);
            fn_801F71A4(&q[1],p[1],0.3f,2.0f);
            fn_801F71A4(&size,0.0f,0.5f,0.5f);
            *(JGeometry::TVec3f*)(bomb+0xc)=*(JGeometry::TVec3f*)q;
            *(f32*)(bomb+0x274)=size;
        }
    }
}
static inline void DdgoDropBomb(char* t, s32 param) {
    s32 handle=Actor_CreateByID(GetActorPool(),'HBMB',*(u32*)(t+4),(f32*)(t+0xc),param,-1,-1);
    if (handle>=0) {
        char* bomb=ActorPool_GetByHandle(GetActorPool(),handle);
        if (bomb) {
            if (*(s32*)(t+0x294)!=1) *(f32*)(bomb+0x27c)=1.5f;
            else *(f32*)(bomb+0x27c)=2.5f;
        }
    }
}
#pragma opt_propagation on
#pragma opt_lifetimes off
extern "C" void fn_801ACCF0(char* t) {
    s32 j;
    s32 i;
    f32 stepY;
    f32 stepX;
    f32 scale = 1.0f;
    f32 p[3];

    if (*(s32*)(t + 0x294) == 1) {
        scale = lbl_8053E7E0;
    }
    switch (*(s32*)(t + 0x230)) {
    case 0xc:
        *(void**)(t + 0x29c) = SpawnParticleEffect(*(u32*)(t + 4), t + 0xc, scale, 0x1ac, 1, 1, 0, 0, 1);
        if (*(void**)(t + 0x29c) == 0) {
            return;
        }
        *(s32*)(t + 0x238) = 8;
        *(s32*)(t + 0x230) = 0xd;
    case 0xd:
        if (*(void**)(t + 0x29c) != 0) {
            s32 rot = 0;
            if (*(s32*)(t + 0x98) == 2) {
                rot = 0x4000;
            }
            UpdateEmitterPosition(*(void**)(t + 0x29c), t + 0xc, 1, 1, 1);
            rot = (s16)rot;
            JPAGetXYZRotateMtx(rot, lbl_804689C0[*(s32*)(t + 0x98)], -0x8000, (*(JPABaseEmitter**)(t + 0x29c))->mGlobalRot);
            fn_801F0E34(t, 0x30011, 0);
        }

        if (*(s32*)(t + 0x238) == 0) {
            s32 dir = *(s32*)(t + 0x98);
            ((JGeometry::TBox2<f32>*)(t + 0x60))->set(scale * lbl_804A31C8[dir][0], scale * lbl_804A31C8[dir][1],
                                                      scale * lbl_804A31C8[dir][2], scale * lbl_804A31C8[dir][3]);
            fn_801F2B7C(t, *(s32*)(t + 0x114), -1, 9);
            fn_801F2B20(t, 5);
            *(JGeometry::TVec3f*)p = *(JGeometry::TVec3f*)(t+0xc);

            if (*(s32*)(t + 0x254) == 0) {
                f32 eighth;
                f32 width;
                f32 minx;
                eighth = 0.125f;
                *(s32*)(t + 0x254) = 1;
                width = *(f32*)(t+0x68)-(minx=*(f32*)(t+0x60));
                stepX = width * eighth;
                f32 height=*(f32*)(t+0x6c)-*(f32*)(t+0x64);
                stepY=height*eighth;
                p[0] = *(f32*)(t + 0xc) + minx;
                for (i = 0; i < 8; i++) {
                    p[1] = *(f32*)(t + 0x10) + *(f32*)(t + 0x64);
                    for (j = 0; j < 8; j++) {
                        if ((s32)fn_8022461C(p, *(s32*)(t + 4)) == 0x21 || fn_8022517C(p, *(s32*)(t + 4)) == 1) {
                            Actor_CreateByID(GetActorPool(), 0x424c5a45, *(u32*)(t + 4), p, 0xE0C0, -1, -1);
                        }
                        p[1] += stepY;
                    }
                    p[0] += stepX;
                }
            }
        }

        if (*(s32*)(t + 0x108) > 0) {
            return;
        }
        for (int n = 0; n < 2; n++) {
            if (((Handles_ddgo*)t)->h[n] != 0) {
                ((JPABaseEmitter*)((Handles_ddgo*)t)->h[n])->becomeInvalidEmitter();
                ((Handles_ddgo*)t)->h[n] = 0;
            }
        }
        *(u8*)(t + 0x11c) = 0;
        break;
    default:
        break;
    }
}
#pragma opt_propagation on
extern "C" void fn_801ACFF4(void* this_) {
    char* t=(char*)this_;
    f32 left;
    f32 top;
    f32 right;
    f32 bottom;
    f32 x, y;
    y=*(f32*)(t+0x10); x=*(f32*)(t+0xc);
    left=*(f32*)(t+0x60);top=*(f32*)(t+0x64);right=*(f32*)(t+0x68);bottom=*(f32*)(t+0x6c);
    f32 p[3], q[3];
    fn_8030C210(*(void**)((char*)lbl_8053AB10+0x24),t+0xc);
    left+=x; top+=y; right+=x; bottom+=y;
    f32 bodyScale=1.0f;
    if (*(s32*)(t+0x294)==1) bodyScale=1.75f;
    DdgoSetBox(t,sBodyBox,bodyScale);
    *(JGeometry::TBox2<f32>*)(t+0x80)=*(JGeometry::TBox2<f32>*)(t+0x60);
    fn_801F71A4((f32*)(t+0x3c),*(f32*)(t+0x268),0.3f,1.0f);
    fn_801F71A4((f32*)(t+0x40),*(f32*)(t+0x26c),0.3f,1.0f);
    fn_801F71A4((f32*)(t+0x274),*(f32*)(t+0x280),0.1f,0.1f);
    fn_801F3D94(t,0);
    *(f32*)(t+0x278)=*(f32*)(t+0x274);
    ((JGeometry::TVec3f*)(t+0xc))->add(*(JGeometry::TVec3f*)(t+0x3c));
    if (*(s32*)(t+0x244)==0 && (*(s32*)(t+0x230)==2 || *(s32*)(t+0x230)==5))
        fn_801F2B7C(t,-100,-1,1);
    fn_801EF510(t);
    u8 hit=fn_801F2618(t,0,0);
    y=0.5f*(left-right)+right;
    x=0.5f*(top-bottom)+bottom;
    for (s32 i=0;i<4;i++) {
        s32 id=fn_801F285C(t,0,0,0,i);
        if (id>=0) {
            f32 pt[2]; pt[0]=y;pt[1]=x;
            if (fn_80237948(id,pt)) {
                SpawnParticleEffect(*(u32*)(t+4),t+0xc,1.0f,0x117,0,1,0,0,1);
                SpawnParticleEffect(*(u32*)(t+4),t+0xc,1.0f,0x118,0,1,0,0,1);
                fn_801F0E34(t,0x400d1,0);
            }
        }
    }
    switch (*(s32*)(t+0x230)) {
    case 0:
        fn_80458FF0(lbl_8053AF80,0x1000004,0,0);
        *(s32*)(t+0x230)=1;
    case 1:
        DdgoSetSpeed(t,0.7f);
        *(s32*)(t+0x23c)=(s32)(50.0f*DdgoRandomF())+50;
        *(s32*)(t+0xbc)=3;
        if (*(s32*)(t+0x294)==1) *(s32*)(t+0xbc)=4;
        if (*(s32*)(t+0x244)==0 && (*(s32*)(t+0x250)=*(s32*)(t+0x250)+1, *(s32*)(t+0x250)>3) && DdgoRandomF()<0.5f) {
            s32 out=-1;
            s32 dir=*(s32*)(t+0x98);
            *(s32*)(t+0x250)=0;
            if (*(s32*)(t+0x294)==1) {
                s32 frame=*(s32*)(t+0x258);
                dir=3; if(frame<3)dir=0;
                if(frame>=3 && frame<=5)dir=1;
                if(frame>=6 && frame<=8)dir=2;
            }
            fn_801EEC98(t,*(s32*)(t+0x198),0,&out,0,0,0,0);
            if(out>=0) { *(s32*)(t+0x98)=out; *(s32*)(t+0x238)=2; }
            if (*(s32*)(t+0x294)==0 || *(s32*)(t+0x98)!=3) *(s32*)(t+0x230)=4;
            else { *(s32*)(t+0x230)=10; break; }
            if (*(s32*)(t+0x294)==1 &&
                ((dir==1 && *(s32*)(t+0x98)==0) || (dir==0 && *(s32*)(t+0x98)==1))) {
                DdgoChangeState(t,4); *(s32*)(t+0x230)=3;
            } else if(DdgoRandomF()<0.2f) *(s32*)(t+0x230)=10;
            break;
        }
        DdgoChangeState(t,0); *(s32*)(t+0x230)=2;
    case 2:
        if (!hit && *(s32*)(t+0x23c)!=0) break;
        *(s32*)(t+0x98)^=2;
        if(DdgoRandomF()<0.5f) *(s32*)(t+0x98)^=1;
        p[0]=*(f32*)(t+0xc); p[1]=*(f32*)(t+0x10);p[2]=*(f32*)(t+0x14);
        DdgoSetSpeed(t,16.0f);
        ((JGeometry::TVec3f*)(t+0xc))->add(*(JGeometry::TVec3f*)(t+0x268));
        if(fn_801F2618(t,0,0)) *(s32*)(t+0x98)^=1;
        *(f32*)(t+0xc)=p[0];*(f32*)(t+0x10)=p[1];*(f32*)(t+0x14)=p[2];
        if (*(s32*)(t+0x294)==1) {
            s32 dir=DdgoOldDirection(t);
            if ((dir==1 && *(s32*)(t+0x98)==0) || (dir==0 && *(s32*)(t+0x98)==1)) {
                DdgoChangeState(t,4); *(s32*)(t+0x230)=3;break;
            }
        }
        *(s32*)(t+0x238)=2;
        DdgoSetSpeed(t,0.7f);
        *(s32*)(t+0x230)=1;break;
    case 3:
        DdgoHalt(t);
        if (!*(u8*)(t+0x298)) break;
        *(s32*)(t+0x230)=4;
    case 4:
        DdgoHalt(t); DdgoChangeState(t,1);
        if(!*(u8*)(t+0x298)) break;
        *(s32*)(t+0x23c)=120;*(s32*)(t+0x230)=5;
    case 5:
        if(*(s32*)(t+0x23c)!=0) {
            if(*(s32*)(t+0x23c)==1) {
                p[0]=*(f32*)(t+0xc);p[1]=*(f32*)(t+0x10);p[2]=*(f32*)(t+0x14);
                if(*(s32*)(t+0x294)==1) {
                    p[0]+=sBigBombOffset[*(s32*)(t+0x98)][0];
                    p[1]+=sBigBombOffset[*(s32*)(t+0x98)][1];
                } else {
                    p[0]+=sBombOffset[*(s32*)(t+0x98)][0];
                    p[1]+=sBombOffset[*(s32*)(t+0x98)][1];
                }
                *(s32*)(t+0x260)=Actor_CreateByID(GetActorPool(),'DDGO',*(u32*)(t+4),p,(*(s32*)(t+0x294)<<4)|1,-1,-1);
                s32 handle=*(s32*)(t+0x260);
                if(handle<0) break;
                char* other=ActorPool_GetByHandle(GetActorPool(),handle);
                if(!other) {*(s32*)(t+0x260)=-1;break;}
                *(s32*)(t+0x240)=120;
                *(s32*)(other+0x98)=*(s32*)(t+0x98);
                break;
            }
            f32 scale=1.0f;
            if(*(s32*)(t+0x294)==1)scale=1.2f;
            DdgoSetBox(t,sMouthBox,scale);
            *(s32*)(t+0x264)=fn_801F2718(t,'HBMB');
            s32 handle=*(s32*)(t+0x264);
            if(handle<0)break;
            char* other=ActorPool_GetByHandle(GetActorPool(),handle);
            if(!other || *(u16*)(other+0x94))break;
            if(*(s32*)(t+0x294)==1 && *(u32*)(other+0x90)!=8 && *(u32*)(other+0x90)!=9)break;
            if(ClassifyBamAngleToQuadrant((u16)(s32)(JMath::atanTable_.atan2_(*(f32*)(other+0xc)-*(f32*)(t+0xc),*(f32*)(other+0x10)-*(f32*)(t+0x10))*10430.379f))==*(s32*)(t+0x98)) {
                *(u8*)(other+0x280)=1;*(s32*)(t+0x230)=6;
            }
            break;
        }
        if(*(s32*)(t+0x240)==10) {
            s32 handle=*(s32*)(t+0x260);
            if(handle>=0) {
                char* other=ActorPool_GetByHandle(GetActorPool(),handle);
                if(other){*(s32*)(t+0x260)=-1;*(s32*)(other+0x108)=0;}
            }
        }
        if(*(s32*)(t+0x240)==0) {*(s32*)(t+0x250)=0;*(s32*)(t+0x230)=8;}
        break;
    case 6: {
        DdgoChangeState(t,2);
        s32 handle=*(s32*)(t+0x264);
        if(handle>=0) {
            char* other=ActorPool_GetByHandle(GetActorPool(),handle);
            if(other && !*(u16*)(other+0x94)) {
                f32 size=*(f32*)(other+0x274);
                q[0]=*(f32*)(other+0xc);q[1]=*(f32*)(other+0x10);q[2]=*(f32*)(other+0x14);
                p[0]=*(f32*)(t+0xc);p[1]=*(f32*)(t+0x10);p[2]=*(f32*)(t+0x14);
                f32 scale=1.0f;
                if(*(s32*)(t+0x294)==1) scale=1.5f;
                p[0]+=scale*sBombOffset[*(s32*)(t+0x98)][0];
                p[1]+=scale*sBombOffset[*(s32*)(t+0x98)][1];
                if(!(*(u32*)(t+0x98)&2))p[1]+=12.0f*scale;
                fn_801F71A4(&q[0],p[0],0.3f,2.0f);
                fn_801F71A4(&q[1],p[1],0.3f,2.0f);
                fn_801F71A4(&size,0.0f,0.5f,0.5f);
                *(JGeometry::TVec3f*)(other+0xc)=*(JGeometry::TVec3f*)q;
                *(f32*)(other+0x274)=size;
            }
        }
        if(!*(u8*)(t+0x298))break;
        s32 eaten=*(s32*)(t+0x264);
        if(eaten>=0) {
            char* other=ActorPool_GetByHandle(GetActorPool(),eaten);
            if(other && !*(u16*)(other+0x94))*(u8*)(other+0x11c)=0;
        }
        fn_801F0E34(t,0x5002b,0);
        *(s32*)(t+0x23c)=60;*(s32*)(t+0x230)=7;
    }
    case 7:
        if(*(s32*)(t+0x23c)==1) {
            *(f32*)(t+0x274)=2.0f;*(f32*)(t+0x278)=2.0f;*(f32*)(t+0x27c)=2.0f;
            DdgoChangeState(t,3);
            *(s32*)(t+0x25c)-=1;
            if(*(s32*)(t+0x25c)<=0) {
                s32 param=7;
                if(*(s32*)(t+0x294)==1)param=13;
                s32 handle=Actor_CreateByID(GetActorPool(),'HBMB',*(u32*)(t+4),(f32*)(t+0xc),param,-1,-1);
                if(handle>=0) {
                    char* other=ActorPool_GetByHandle(GetActorPool(),handle);
                    if(other) {
                        if(*(s32*)(t+0x294)!=1) *(f32*)(other+0x27c)=1.5f;
                        else *(f32*)(other+0x27c)=2.5f;
                    }
                }
                fn_80134DE4(lbl_8053AAF8,1,0);
            } else fn_801F0E34(t,0x40005,0);
        }
        if(*(s32*)(t+0x23c)==0) {
            f32 scale=1.0f;
            if(*(s32*)(t+0x294)==1)scale=2.0f;
            if(*(f32*)(t+0x274)<1.1f) {
                SpawnParticleEffect(*(u32*)(t+4),t+0xc,scale,lbl_8053A110[*(s32*)(t+0x98)],0,0,0,0,1);
                if(*(s32*)(t+0x25c)>0) {
                    *(s32*)(t+0x250)=0;*(s32*)(t+0x23c)=63;*(s32*)(t+0x230)=11;
                } else ((Actor*)t)->v07();
            }
        }
        break;
    case 8:
        DdgoChangeState(t,2);*(s32*)(t+0x230)=9;
    case 9:
        if(*(u8*)(t+0x298)) {*(s32*)(t+0x250)=0;*(s32*)(t+0x230)=1;} break;
    case 10:
        DdgoHalt(t);*(s32*)(t+0x23c)=30;DdgoChangeState(t,0);
        fn_801AE5AC(t);*(s32*)(t+0x230)=11;
    case 11:
        if(*(s32*)(t+0x23c)==0) {
            if(*(s32*)(t+0x290)!=0)*(s32*)(t+0x244)=100;
            *(s32*)(t+0x230)=1;
        }
        break;
    }
    if(*(s32*)(t+0x230)!=11)fn_801AE5AC(t);
}
extern "C" void fn_801AE5AC(void* this_);
extern void* lbl_8053AF80;
extern "C" void fn_80458F9C(void* a, u32 b);
extern "C" void fn_801AE32C(void* this_) {
    char* t = (char*)this_;
    u32* seed;
    u32 bits;
    f32 r;

    *(f32*)(t + 0x60) = -8.0f;
    *(f32*)(t + 0x64) = -8.0f;
    *(f32*)(t + 0x68) = 8.0f;
    *(f32*)(t + 0x6c) = 8.0f;
    *(f32*)(t + 0x80) = -8.0f;
    *(f32*)(t + 0x84) = -8.0f;
    *(f32*)(t + 0x88) = 8.0f;
    *(f32*)(t + 0x8c) = 8.0f;
    *(s32*)(t + 0x234) = *(u32*)(t + 0x90) & 0xf;
    *(s32*)(t + 0x294) = (*(u32*)(t + 0x90) >> 4) & 0xf;
    *(s32*)(t + 0x24c) = 0;
    *(s32*)(t + 0x250) = 0;
    *(s32*)(t + 0x254) = 0;
    *(s32*)(t + 0x238) = 0;
    *(s32*)(t + 0x23c) = 0;
    *(s32*)(t + 0x240) = 0;
    *(s32*)(t + 0x244) = 0;
    *(s32*)(t + 0x248) = 0;
    *(s32*)(t + 0x29c) = 0;
    *(s32*)(t + 0x2a0) = 0;
    *(f32*)(t + 0x274) = 1.0f;
    *(f32*)(t + 0x278) = 1.0f;
    *(f32*)(t + 0x27c) = 1.0f;
    *(f32*)(t + 0x280) = 1.0f;
    *(f32*)(t + 0x284) = 1.0f;
    *(f32*)(t + 0x288) = 1.0f;
    *(s32*)(t + 0x264) = -1;
    *(s32*)(t + 0x28c) = 0;
    *(s32*)(t + 0x290) = -1;
    *(s32*)(t + 0x260) = -1;
    *(u8*)(t + 0x298) = 0;

    seed = (u32*)((u8*)lbl_8053AAF8 + 0xb4);
    *seed = *seed * 0x19660d + 0x3c6ef35f;
    bits = (*seed >> 9) | 0x3f800000;
    r = *(f32*)&bits;
    *(s32*)(t + 0x98) = (s32)(4.0f * (r - 1.0f));
    *(s32*)(t + 0x98) = *(s32*)(t + 0x98) & 3;

    if (*(s32*)(t + 0x290) != 0) {
        *(s32*)(t + 0x290) = 0;
        *(u8*)(t + 0x298) = 0;
        *(s32*)(t + 0x238) = 0;
        *(s32*)(t + 0x24c) = 0;
        switch (*(s32*)(t + 0x290)) {
        case 0:
            *(s32*)(t + 0x28c) = 0;
            break;
        case 1:
            *(s32*)(t + 0x28c) = 0xc;
            *(s32*)(t + 0x258) = *(s32*)(t + 0x28c);
            break;
        case 2:
            *(s32*)(t + 0x28c) = 0x18;
            break;
        case 3:
            *(s32*)(t + 0x28c) = 0x20;
            break;
        case 4:
            *(s32*)(t + 0x28c) = 0x24;
            break;
        }
    }

    fn_801AE5AC(this_);
    *(f32*)(t + 0x270) = 0.0f;
    *(f32*)(t + 0x26c) = 0.0f;
    *(f32*)(t + 0x268) = 0.0f;
    *(f32*)(t + 0x44) = 0.0f;
    *(f32*)(t + 0x40) = 0.0f;
    *(f32*)(t + 0x3c) = 0.0f;
    *(s32*)(t + 0x108) = 10000;
    *(s32*)(t + 0x25c) = 3;

    if (*(s32*)(t + 0x234) == 0 || *(s32*)(t + 0x234) == 2) {
        *(s32*)(t + 0xb8) = 1;
        *(s32*)(t + 0xb0) = 0xa040004;
    }

    switch (*(s32*)(t + 0x234)) {
    case 0:
        *(s32*)(t + 0x230) = 1;
        break;
    case 1:
        *(s32*)(t + 0x230) = 0xc;
        break;
    case 2:
        if (lbl_8053ABE0 == 0) {
            fn_80458F9C(lbl_8053AF80, 0x3c);
            *(s32*)(t + 0x230) = 0;
            lbl_8053ABE0++;
        } else {
            *(s32*)(t + 0x230) = 1;
        }
        break;
    }
}


extern "C" void fn_801ACFF4(void* this_);
extern "C" void fn_801ACCF0(char* this_);
struct DdgoTimers { u8 pad[0x238]; s32 t[5]; };

// DDGO update
extern "C" void fn_801ACB50(char* this_) {
    switch (*(s32*)(this_ + 0x234)) {
    case 0:
    case 2:
        fn_801ACFF4(this_);
        break;
    case 1:
        fn_801ACCF0(this_);
        break;
    }
    for (int i = 0; i < 5; i++) {
        if (((DdgoTimers*)this_)->t[i] > 0) {
            ((DdgoTimers*)this_)->t[i]--;
        }
    }
}

#include "JSystem/JAudio/JASFakeMatchFSA.h"
#include "JSystem/JGeometry/Box.h"
