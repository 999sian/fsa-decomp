// TU 0x8037b374-0x8037d784 (actor JIJI).
// Function bodies adapted from EverydaySimpleDev/FSA-Decomp (CC0), commit 09725c3.
// Remaining functions of this TU are not yet decompiled.
#include "Game/RegionalOffsets.h"
#include "types.h"

struct JijiBlock {
    u8 raw[0x288];
};
extern "C" u8 lbl_804AE9C0[];

// ---- from src/Game/Jiji_ctor_8037CE00.cpp ----
// fn_8037CE00 - "JIJI" real constructor. Identical shape to FTGL/TWTG -
// see Ftgl_ctor_80317C38.cpp for the full technique writeup. Base Actor
// ctor + own vtable install, allocates a 0x1c-byte resource handle and
// resets it via ResetResourceHandleRecord if allocation succeeded,
// storing the handle (or null) at +0x274.



struct Actor {
    Actor();
    ~Actor();
};

extern "C" void ResetResourceHandleRecord(void* h);

class ResourceHandle {
public:
    ResourceHandle() { ResetResourceHandleRecord(this); }
    ~ResourceHandle();
private:
    unsigned char pad[0x1c];
};

extern "C" void* lbl_804AEED0[];

class Jiji : public Actor {
public:
    Jiji();

    // Animation handlers, one per character variant (see lbl_804AEC48).
    void fn_8037B3A8();
    void fn_8037B3E0();
    void fn_8037B488();
    void fn_8037B4D0();
    void fn_8037B554();
    void fn_8037B5B4();
    void fn_8037B5FC();
    void fn_8037B634();
    void fn_8037B67C();
    void fn_8037B6C4();
    void fn_8037B70C();
    void fn_8037B744();
    void fn_8037B78C();
    void fn_8037B7BC();
    void fn_8037B7EC();
};

Jiji::Jiji() : Actor() {
    *(void**)this = lbl_804AEED0;
    ResourceHandle* h = new ResourceHandle();
    *(ResourceHandle**)((char*)this + 0x274) = h;
}

typedef void (Jiji::*JijiAction)();
// Animation handler of each variant (+0x258). Being member-function pointers, they are
// copied into place at startup by the file's compiler-generated static initializer.
JijiAction lbl_804AEC48[54] = {
    &Jiji::fn_8037B7BC, &Jiji::fn_8037B6C4, &Jiji::fn_8037B78C, &Jiji::fn_8037B7BC,
    &Jiji::fn_8037B67C, &Jiji::fn_8037B7BC, &Jiji::fn_8037B634, &Jiji::fn_8037B78C,
    &Jiji::fn_8037B5FC, &Jiji::fn_8037B7BC, &Jiji::fn_8037B5B4, &Jiji::fn_8037B7BC,
    &Jiji::fn_8037B744, &Jiji::fn_8037B554, &Jiji::fn_8037B7EC, &Jiji::fn_8037B744,
    &Jiji::fn_8037B7BC, &Jiji::fn_8037B7BC, &Jiji::fn_8037B7BC, &Jiji::fn_8037B7BC,
    &Jiji::fn_8037B7BC, &Jiji::fn_8037B7BC, &Jiji::fn_8037B7BC, &Jiji::fn_8037B67C,
    &Jiji::fn_8037B7BC, &Jiji::fn_8037B634, &Jiji::fn_8037B4D0, &Jiji::fn_8037B488,
    &Jiji::fn_8037B3E0, &Jiji::fn_8037B7BC, &Jiji::fn_8037B7BC, &Jiji::fn_8037B7BC,
    &Jiji::fn_8037B70C, &Jiji::fn_8037B70C, &Jiji::fn_8037B3A8, &Jiji::fn_8037B7EC,
    &Jiji::fn_8037B7EC, &Jiji::fn_8037B7EC, &Jiji::fn_8037B7EC, &Jiji::fn_8037B7EC,
    &Jiji::fn_8037B7EC, &Jiji::fn_8037B7EC, &Jiji::fn_8037B7BC, &Jiji::fn_8037B7BC,
    &Jiji::fn_8037B7BC, &Jiji::fn_8037B7BC, &Jiji::fn_8037B7BC, &Jiji::fn_8037B7BC,
    &Jiji::fn_8037B7BC, &Jiji::fn_8037B7BC, &Jiji::fn_8037B7BC, &Jiji::fn_8037B7BC,
    &Jiji::fn_8037B7BC, &Jiji::fn_8037B7BC,
};
// ---- JIJI small state helpers (0x8037B374-0x8037B7EC) ----
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JMath/JMath.h"

struct JijiRandom {
    u32 seed;
    f32 get_ufloat_1() {
        union { f32 f; u32 s; } out;
        seed = seed * 0x19660d + 0x3c6ef35f;
        out.s = (seed >> 9) | 0x3f800000;
        return out.f - 1.0f;
    }
};
struct JijiGame { u8 pad[GAME_RNG_SEED]; JijiRandom rnd; };
extern JijiGame* gGameContext;

struct JijiWork {
    u8 pad0[0xc];
    JGeometry::TVec3<f32> pos;
    u8 pad18[0x234 - 0x18];
    s32 m234;
    u32 m238;
    u32 m23C;
    u8 pad240[0x248 - 0x240];
    s32 m248;
    u8 pad24C[0x273 - 0x24C];
    u8 m273;
};

extern u8 lbl_8053A1D0[4];
extern u8 lbl_8053A1D4[4];
extern u8 lbl_8053A1D8[2];
extern u8 lbl_8053A1DC[4];
extern u8 lbl_8053A1E0[4];
extern u8 lbl_8053A1E4[4];
extern u8 lbl_8053A1E8[4];
extern u8 lbl_8053A1EC[4];
extern u8 lbl_8053A1F0[4];
extern u8 lbl_8053A1F4[2];
extern u8 lbl_8053A1F8[4];
extern u8 lbl_8053A1FC[4];
extern u8 lbl_8053A200[4];
extern u8 lbl_8053A204[2][4];
extern u8 lbl_8053A20C[2];

extern "C" void Jiji_SetPositionAndDirection(JijiWork* w, const JGeometry::TVec3<f32>* pos, s32 n) {
    w->pos = *pos;
    w->m248 = n / 3;
    w->m273 = 1;
}

extern "C" void fn_8037B3A8__4JijiFv(JijiWork* w) {
    if (w->m234 <= 0) {
        w->m238 = w->m238 + 1;
        w->m238 = w->m238 & 1;
        w->m234 = lbl_8053A20C[w->m238];
    }
}

extern "C" void fn_8037B3E0__4JijiFv(JijiWork* w) {
    if (w->m248 < 3) {
        if (w->m234 == 10) {
            w->m238 = 1;
        } else if (w->m234 <= 0) {
            w->m234 = (s32)(50.0f * gGameContext->rnd.get_ufloat_1()) + 40;
            w->m238 = 0;
        }
    } else {
        w->m234 = 0;
        w->m238 = 0;
    }
}

extern "C" void fn_8037B488__4JijiFv(JijiWork* w) {
    if (w->m234 == 25) {
        w->m238 = 1;
    } else if (w->m234 == 10) {
        w->m238 = 2;
    } else if (w->m234 <= 0) {
        w->m234 = 30;
        w->m238 = 0;
    }
}

extern "C" void fn_8037B4D0__4JijiFv(JijiWork* w) {
    if (w->m234 == 35) {
        w->m238 = 1;
    } else if (w->m234 == 20) {
        w->m238 = 2;
    } else if (w->m234 == 18) {
        w->m238 = 0;
    } else if (w->m234 == 17) {
        w->m238 = 1;
    } else if (w->m234 == 2) {
        w->m238 = 2;
    } else if (w->m234 <= 0) {
        w->m238 = 0;
        w->m234 = 55;
    }
}

#define JIJI_CYCLE4(name, a, b)                  \
    extern "C" void name(JijiWork* w) {          \
        if (w->m234 <= 0) {                      \
            w->m23C = w->m23C + 1;               \
            w->m23C = w->m23C & 3;               \
            w->m234 = a[w->m23C];                \
            w->m238 = b[w->m23C];                \
        }                                        \
    }
#define JIJI_CYCLE2(name, a)                     \
    extern "C" void name(JijiWork* w) {          \
        if (w->m234 <= 0) {                      \
            w->m238 = w->m238 + 1;               \
            w->m238 = w->m238 & 1;               \
            w->m234 = a[w->m238];                \
        }                                        \
    }

extern "C" void fn_8037B554__4JijiFv(JijiWork* w) {
    if (w->m234 <= 0) {
        w->m23C = w->m23C + 1;
        w->m23C = w->m23C & 3;
        w->m234 = lbl_8053A200[w->m23C];
        w->m238 = lbl_8053A204[w->m248 / 2][w->m23C];
    }
}

JIJI_CYCLE4(fn_8037B5B4__4JijiFv, lbl_8053A1F8, lbl_8053A1FC)
JIJI_CYCLE2(fn_8037B5FC__4JijiFv, lbl_8053A1F4)
JIJI_CYCLE4(fn_8037B634__4JijiFv, lbl_8053A1EC, lbl_8053A1F0)
JIJI_CYCLE4(fn_8037B67C__4JijiFv, lbl_8053A1E4, lbl_8053A1E8)
JIJI_CYCLE4(fn_8037B6C4__4JijiFv, lbl_8053A1DC, lbl_8053A1E0)
JIJI_CYCLE2(fn_8037B70C__4JijiFv, lbl_8053A1D8)
JIJI_CYCLE4(fn_8037B744__4JijiFv, lbl_8053A1D0, lbl_8053A1D4)

extern "C" void fn_8037B78C__4JijiFv(JijiWork* w) {
    if (w->m234 <= 0) {
        w->m234 = w->m23C;
        w->m238 = w->m238 + 1;
        w->m238 = w->m238 & 7;
    }
}

extern "C" void fn_8037B7BC__4JijiFv(JijiWork* w) {
    if (w->m234 <= 0) {
        w->m234 = w->m23C;
        w->m238 = w->m238 + 1;
        w->m238 = w->m238 & 1;
    }
}

extern "C" void fn_8037B7EC__4JijiFv(JijiWork* w) {
    w->m238 = 0;
}

#include "Game/AnimEffectRec.h"
extern "C" void ReleaseEmitter(void* h);


extern "C" void __dt__13AnimEffectRecFv(void* p, int flag);
extern "C" void __dt__5ActorFv(void* this_, int flag);
extern "C" void __dl__FPv(void* p);

extern "C" void* fn_8037CD78(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        *(void**)this_ = lbl_804AEED0;
        if (*(AnimEffectRec**)((char*)this_ + 0x274) != 0) {
            __dt__13AnimEffectRecFv(*(AnimEffectRec**)((char*)this_ + 0x274), 1);
        }
        if (*(void**)((char*)this_ + 0x278) != 0) {
            ReleaseEmitter(*(void**)((char*)this_ + 0x278));
        }
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

#include "Game/ItemBase.h"
struct JijiTable {
    u8 pad0[0xd8];
    s32 frames[11][4];
    char res0[0x14];
    char res1[0x14];
    char res2[0x18];
};
extern const JijiTable lbl_804753C0;

// First sprite and bank of each kind.
static const u16 sJijiAnims[54][2] = {
    { 0x386, 2 }, { 0x1ab, 2 }, { 0x09b, 2 }, { 0x3a4, 2 }, { 0x388, 2 }, { 0x394, 2 },
    { 0x3b4, 2 }, { 0x0d5, 0 }, { 0x232, 2 }, { 0x234, 2 }, { 0x236, 2 }, { 0x259, 2 },
    { 0x25f, 2 }, { 0x24f, 2 }, { 0x0c3, 1 }, { 0x218, 2 }, { 0x26b, 2 }, { 0x2b1, 0 },
    { 0x2b6, 0 }, { 0x2b4, 0 }, { 0x2b8, 0 }, { 0x000, 3 }, { 0x07f, 1 }, { 0x04d, 1 },
    { 0x06f, 1 }, { 0x059, 1 }, { 0x30f, 2 }, { 0x2bd, 2 }, { 0x2c0, 2 }, { 0x0ec, 1 },
    { 0x0f4, 1 }, { 0x0fc, 1 }, { 0x2d2, 0 }, { 0x2e6, 0 }, { 0x37e, 2 }, { 0x0c0, 2 },
    { 0x17f, 0 }, { 0x199, 0 }, { 0x1b3, 0 }, { 0x1cd, 0 }, { 0x1e7, 0 }, { 0x201, 0 },
    { 0x315, 2 }, { 0x148, 1 }, { 0x14c, 1 }, { 0x14a, 1 }, { 0x152, 1 }, { 0x154, 1 },
    { 0x146, 1 }, { 0x138, 1 }, { 0x4e2, 0 }, { 0x4f0, 0 }, { 0x4fe, 0 }, { 0x50a, 0 },
};
// First frame of each direction.
static const s32 sJijiFrames[11][4] = {
    { 0, 0, 0, 0 }, { 1, 1, 1, 1 }, { 0, 2, 4, 6 }, { 0, 3, 6, 9 },
    { 0, 4, 8, 12 }, { 0, 6, 12, 17 }, { 0, 8, 16, 24 }, { 0, 2, 4, 0 },
    { 0, 2, 4, 7 }, { 19, 20, 21, 38 }, { 6, 7, 8, 9 },
};

static inline s32 jijiFrame(u8* p) { return *(s32*)(p + 0x238) + sJijiFrames[*(s32*)(p + 0x264)][*(s32*)(p + 0x248)]; }
extern "C" void Actor_DrawSprite(void* actor, const char* res, u32 id, DrawRec* rec, s32 p5, f32 a, f32 b);
extern "C" void Actor_PlaySound(void* actor, u32 msg, s32 arg);
extern "C" void Actor_SyncSpriteToGba(void*, s32, void*, s32, s32, s32, s32, s32, s32, s32);
extern "C" void fn_80307AC8(void* obj, u32 id, void* pos, u32 kind, u32 a, u32 b, s32 c);

extern f32 lbl_80543054;
struct JijiUpdateActor {
    virtual void v00(); virtual void v01(); virtual void v02();
    virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08();
    virtual void v09(); virtual void v10(s32,s32); virtual void v11();
    virtual void v12(s32,s32);
};

#include "JSystem/JGeometry/Box.h"
static inline void jijiExpandBox(JGeometry::TBox2<f32>* dst,f32* src,f32 v) {
    dst->set(src[0]-v,src[1]-v,v+src[2],v+src[3]);
}
static inline void jijiBoxTranslate(JGeometry::TBox2<f32>* b,u8* p) {
    b->addPos(*(JGeometry::TVec2<f32>*)(p+0xc));
}

extern f32 lbl_8054304C;
extern "C" void Actor_GetNearestPlayerDir(void*, JGeometry::TVec3<f32>*, f32*, s32);

extern "C" void Players_RegisterArea(void*, s32, s32);
extern "C" u8 fn_80303750(s32);
extern "C" u8 fn_8022C8EC(s32);
extern "C" u8 fn_8022B160();
extern "C" void Players_OfferInteractionInArea(void*,s32,s32,s32,s32);
extern "C" s32 FindPlayerInBox(void*,s32,s32,f32);
extern "C" s32 Talk_GetRequestingPlayer(s32);
extern "C" s32 fn_8037E54C(s32);
extern "C" f32* GetPlayerPosition(s32);
extern "C" u8 fn_802300EC(s32);
extern "C" u8 Msg_TryShowForPlayer(s32,s32,s32,s32,const JGeometry::TVec3<f32>&,s32);
extern "C" void fn_8022FF8C(s32,void*,s32,s32,s32,s32);
extern "C" u8 Talk_IsFinished(s32,s32);
extern "C" void* SpawnParticleEffect(s32,void*,s32,s32,s32,s32,s32,s32,f32);
extern "C" void ScreenEffects_Start(void*,s32,void*,s32);
extern "C" void* GetAreaManager();
extern "C" void AreaManager_ShakeRoom(void*,s32,s32,f32,f32);
extern "C" void* GetParticleSystem();
extern "C" void forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(void*,void*);
extern u8* gGraphicsMgr;
extern u8 gGameSharedState[];
extern u8 gMenuSettings[];
extern JijiAction lbl_804AEC48[];
static inline void jijiFace(u8* p,s32 player) {
    if (*(s32*)(p+0x24c)) {
        --*(s32*)(p+0x24c);
    } else {
        *(s32*)(p+0x24c)=20;
        JGeometry::TVec3<f32> dir;
        f32 dist;
        Actor_GetNearestPlayerDir(p,&dir,&dist,player);
        if(dist<100.0f) {
            f32 rad=JMAAtan2Radian(-dir.x,-dir.y);
            u16 ang=(u16)(s32)(rad*lbl_8054304C);
            if(ang<0x2000 || ang>=0xe000) *(s32*)(p+0x248)=3;
            else if(ang>=0x2000 && ang<0x6000) *(s32*)(p+0x248)=1;
            else if(ang>=0x6000 && ang<=0xa000) *(s32*)(p+0x248)=2;
            else *(s32*)(p+0x248)=0;
        } else *(s32*)(p+0x248)=2;
    }
}
static inline void jijiExpand(f32* dst,f32* src,f32 v) {
    dst[3]=v+src[3];
    dst[2]=v+src[2];
    dst[1]=src[1]-v;
    dst[0]=src[0]-v;
}
static inline void jijiBoxPos(f32* b,u8* p) {
    b[0]+=*(f32*)(p+0xc);
    b[2]+=*(f32*)(p+0xc);
    b[1]+=*(f32*)(p+0x10);
    b[3]+=*(f32*)(p+0x10);
}

#include "Game/JijiDrawState.h"
// Draw Jiji in the active sprite bank, sync the GBA sprite, and play animation sounds.
extern "C" void fn_8037B7F8(JijiDrawState* actor) {
    if (actor->mState == 5 && actor->mAnimEffect != 0) {
        u32 soundId = fn_80316E74(actor->mAnimEffect, *(s32*)((u8*)actor + 0x244));
        if (soundId != 0xffffffff) {
            Actor_PlaySound(actor, soundId, 0);
        }
    }
    if (actor->mState == 4) {
        return;
    }
    if (actor->mVariant == 0x15) {
        return;
    }
    if (actor->mVariant == 0x11 && actor->mState == 2) {
        Actor_DrawSprite(actor, "enemy_gc_sob.bin", 0x2b1, 0, 7, 1.0f, 1.0f);
    } else if (actor->mVariant == 0x12 || actor->mVariant == 0x13 || actor->mVariant == 0x14) {
        DrawRec draw;
        ((u8*)&draw.w10)[3] = actor->unk_270;
        Actor_DrawSprite(actor, "enemy_gc_sob.bin",
                    actor->mFirstSprite + actor->mFrame + sJijiFrames[actor->mFrameLayout][actor->mFacing],
                    &draw, 7, 1.0f, 1.0f);
    } else if (actor->mVariant == 0x23 && actor->mAnimEffect != 0 &&
               fn_80316E34(actor->mAnimEffect) >= 0) {
        Actor_DrawSprite(actor, "enemy_both2_sob.bin", actor->mFirstSprite + fn_80316E34(actor->mAnimEffect), 0, 7, 1.0f, 1.0f);
        Actor_SyncSpriteToGba(actor->mRoomSpriteHandle, actor->mRoom, &actor->mPos,
                    actor->mFirstSprite + fn_80316E34(actor->mAnimEffect), 0, 2, -1, 0, 0, 0);
    } else if (actor->mSpriteBank == 0) {
        Actor_DrawSprite(actor, "enemy_gc_sob.bin",
                    actor->mFirstSprite + actor->mFrame + sJijiFrames[actor->mFrameLayout][actor->mFacing],
                    0, -1, 1.0f, 1.0f);
    } else if (actor->mSpriteBank == 1) {
        Actor_DrawSprite(actor, "enemy_both_sob.bin",
                    actor->mFirstSprite + actor->mFrame + sJijiFrames[actor->mFrameLayout][actor->mFacing],
                    0, 7, 1.0f, 1.0f);
        fn_80307AC8(actor->mRoomSpriteHandle, actor->mRoom, &actor->mPos,
                    actor->mFirstSprite + actor->mFrame + sJijiFrames[actor->mFrameLayout][actor->mFacing],
                    0, 0, -1);
    } else {
        Actor_DrawSprite(actor, "enemy_both2_sob.bin",
                    actor->mFirstSprite + actor->mFrame + sJijiFrames[actor->mFrameLayout][actor->mFacing],
                    0, 7, 1.0f, 1.0f);
        Actor_SyncSpriteToGba(actor->mRoomSpriteHandle, actor->mRoom, &actor->mPos,
                    actor->mFirstSprite + actor->mFrame + sJijiFrames[actor->mFrameLayout][actor->mFacing],
                    0, 2, -1, 0, 0, 0);
    }
}

extern "C" void fn_8037BC30(u8* p) {
    s32 ready=0;
    s32 active=0;
    JGeometry::TBox2<f32> box;
    JGeometry::TBox2<f32> range;
    JGeometry::TVec3<f32> pos4,pos6,posCall,posAnim;
    box.set(*(JGeometry::TBox2<f32>*)(p+0x60));
    jijiBoxTranslate(&box,p);
    if(*(s32*)(p+0x230)!=3 && *(s32*)(p+0x230)!=4)
        Players_RegisterArea(&box,*(s32*)(p+4),*(s32*)(p+0x198));
    if(*(s32*)(p+0x258)==4 && *(u8*)(p+0x273)==1) {
        *(u8*)(p+0x273)=0;
        --*(s32*)(p+0x234);
        (((Jiji*)p)->*lbl_804AEC48[*(s32*)(p+0x258)])();
        return;
    }
    if(*(u8*)(p+0x272)==1) {
        if(*(s32*)(p+0x268)==1) jijiExpandBox(&range,(f32*)(p+0x60),16.0f);
        else if(*(s32*)(p+0x268)==2) {range.set(*(JGeometry::TBox2<f32>*)(p+0x60));}
        else if(*(s32*)(p+0x268)==3) jijiExpandBox(&range,(f32*)(p+0x60),40.0f);
    } else {
        if(*(s32*)(p+0x268)==1) jijiExpandBox(&range,(f32*)(p+0x60),28.0f);
        else if(*(s32*)(p+0x268)==2) jijiExpandBox(&range,(f32*)(p+0x60),12.0f);
        else if(*(s32*)(p+0x268)==3) jijiExpandBox(&range,(f32*)(p+0x60),48.0f);
    }
    jijiBoxTranslate(&range,p);
    if(*(s32*)(p+0x230)==2) {
        *(JGeometry::TVec3<f32>*)(p+0xc)+=*(JGeometry::TVec3<f32>*)(p+0x3c);
        *(f32*)(p+0x44)-=0.2f;
    }
    switch(*(s32*)(p+0x230)) {
    case 0:
        if(*(s32*)(p+4)<8) *(s32*)(p+0x230)=1;
        else *(s32*)(p+0x230)=3;
        if(*(s32*)(p+0x258)==18 || *(s32*)(p+0x258)==19 || *(s32*)(p+0x258)==20)
            *(void**)(p+0x278)=SpawnParticleEffect(*(s32*)(p+4),p+0xc,0x1fe,0,0,0,0,1,1.0f);
        break;
    case 3:
        for(s32 i=0;i<4;i++) {
            if((u8)((*((u8*)gGameContext+0x82)&(u8)(1<<i))!=0)==1) {
                active++;
                if(!fn_80303750(i) || !fn_8022C8EC(i)) ready++;
            }
        }
        if(ready==active) *(s32*)(p+0x230)=1;
        break;
    case 4:
        if(*(s32*)(p+4)<8) {
            pos4.set(*(JGeometry::TVec3<f32>*)(p+0xc));
            pos4.y+=32.0f;
            pos4.z+=16.0f;
            SpawnParticleEffect(*(s32*)(p+4),&pos4,0x17d,1,0,0,0,1,1.0f);
            ScreenEffects_Start(*(void**)(gGraphicsMgr+0x30),*(s32*)(p+4),&pos4,3);
        }
        *(s32*)(p+0x230)=1;
        break;
    case 1:
        jijiFace(p,0);
        if(fn_8022B160()) break;
        if(*(s32*)(p+0x268)==0)
            Players_OfferInteractionInArea(&box,*(s32*)(p+4),*(s32*)(p+0x198),1,0);
        else if(*(u8*)(p+0x272)==1)
            Players_OfferInteractionInArea(&range,*(s32*)(p+4),*(s32*)(p+0x198),0,0);
        else {
            if(FindPlayerInBox(&range,*(s32*)(p+4),0,500.0f)==-1) *(u8*)(p+0x272)=1;
            break;
        }
        *(s32*)(p+0x244)=Talk_GetRequestingPlayer(*(s32*)(p+0x198));
        if(*(s32*)(gGameSharedState+SHARED_STAGE)>=8 && *(s32*)(gGameSharedState+SHARED_STAGE_PART)==0)
            *(s32*)(p+0x250)=fn_8037E54C(*(s32*)(p+0x244));
        else if(*(u8*)(gMenuSettings+4)) *(s32*)(p+0x250)=*(s16*)(gMenuSettings+6);
        if(*(s32*)(p+0x244)<0) break;
        if(GetPlayerPosition(*(s32*)(p+0x244))[2]!=0.0f) break;
        if(!fn_802300EC(*(s32*)(p+0x244))) break;
        {s32 handle=*(s32*)(p+0x198);s32 room=*(s32*)(p+4);posCall=*(JGeometry::TVec3<f32>*)(p+0xc);
        if(!Msg_TryShowForPlayer(*(s32*)(p+0x244),*(s32*)(p+0x250),handle,room,posCall,16)) break;}
        *(s32*)(p+0x24c)=0;
        jijiFace(p,*(s32*)(p+0x244)+1);
        *(s32*)(p+0x230)=5;
        *(s32*)(p+0x240)=0;
        if(*(s32*)(p+0x258)==18 || *(s32*)(p+0x258)==19 || *(s32*)(p+0x258)==20) Actor_PlaySound(p,0x60001,0);
        break;
    case 2:
        if(*(f32*)(p+0x14)<=0.0f) {
            *(f32*)(p+0x14)=0.0f;
            *(f32*)(p+0x44)=0.0f;
            *(f32*)(p+0x40)=0.0f;
            *(f32*)(p+0x3c)=0.0f;
            *(s32*)(p+0x230)=1;
            SpawnParticleEffect(*(s32*)(p+4),p+0xc,0x3cf,0,-1,0,0,1,1.5f);
            AreaManager_ShakeRoom(GetAreaManager(),*(s32*)(p+4),0,4.0f,0.0f);
        }
        break;
    case 5:
        if(*(s32*)(p+0x268)==0) fn_8022FF8C(*(s32*)(p+0x244),&box,*(s32*)(p+4),*(s32*)(p+0x198),1,0);
        else fn_8022FF8C(*(s32*)(p+0x244),&range,*(s32*)(p+4),*(s32*)(p+0x198),0,0);
        if(!Talk_IsFinished(*(s32*)(p+0x244),*(s32*)(p+0x198))) break;
        *(s32*)(p+0x240)=0;
        *(s32*)(p+0x244)=-1;
        ((JijiUpdateActor*)p)->v10(255,1);
        if(*(s32*)(p+0x268)!=0) {*(u8*)(p+0x272)=0; *(s32*)(p+0x268)=0;}
        if(*(s32*)(p+0x254)) *(s32*)(p+0x230)=6;
        else *(s32*)(p+0x230)=1;
        if(*(AnimEffectRec**)(p+0x274)) { s32 room=*(s32*)(p+4); posAnim=*(JGeometry::TVec3<f32>*)(p+0xc); fn_80316E50(*(AnimEffectRec**)(p+0x274),room,posAnim); }
        break;
    case 6:
        ++*(s32*)(p+0x240);
        if(*(s32*)(p+0x240)<150) break;
        if(*(s32*)(p+4)<8) {
            pos6.set(*(JGeometry::TVec3<f32>*)(p+0xc));
            pos6.y+=32.0f; pos6.z+=16.0f;
            SpawnParticleEffect(*(s32*)(p+4),&pos6,0x17d,1,0,0,0,1,1.0f);
            ScreenEffects_Start(*(void**)(gGraphicsMgr+0x30),*(s32*)(p+4),p+0xc,3);
        }
        if(*(void**)(p+0x278)) {
            void* mgr=*(void**)((u8*)GetParticleSystem()+0xc);
            forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(mgr,*(void**)(p+0x278));
            *(void**)(p+0x278)=0;
        }
        Actor_PlaySound(p,0x40017,0);
        *(u8*)(p+0x11c)=0;
        break;
    }
    if(*(s32*)(p+0x258)==18 || *(s32*)(p+0x258)==19 || *(s32*)(p+0x258)==20) {
        f32 dist;
        Actor_GetNearestPlayerDir(p,0,&dist,0);
        if(*(s32*)(p+0x230)==5) {
            *(u8*)(p+0x270)+=2;
            if(*(u8*)(p+0x270)>=200) *(u8*)(p+0x270)=200;
            *(s32*)(p+0x26c)=0;
        } else if(dist<48.0f) {
            if((*(s32*)(p+0x26c)&1)==0) {
                *(u8*)(p+0x270)+=2;
                if(*(u8*)(p+0x270)>=200) ++*(s32*)(p+0x26c);
            } else {
                --*(u8*)(p+0x270);
                if(*(s32*)(p+0x26c)<6) {if(*(u8*)(p+0x270)<=80) ++*(s32*)(p+0x26c);}
                else if(*(u8*)(p+0x270)<=40) ++*(s32*)(p+0x26c);
            }
            if(*(s32*)(p+0x26c)>=8) *(s32*)(p+0x26c)=0;
        } else {
            if(*(u8*)(p+0x270)>2) *(u8*)(p+0x270)-=2;
            else *(u8*)(p+0x270)=0;
            *(s32*)(p+0x26c)=0;
        }
    }
    --*(s32*)(p+0x234);
    (((Jiji*)p)->*lbl_804AEC48[*(s32*)(p+0x258)])();
}

#pragma opt_propagation reset
struct JijiAnimEntry { u16 a, b; };
extern "C" void Actor_GetNearestPlayerDir(void* this_, JGeometry::TVec3<f32>* dir, f32* dist, s32 p);

extern f32 lbl_8054304C;


// Set Jiji actor bounds and animation from the spawn parameters and face a nearby player.
extern "C" void fn_8037C788(u8* jiji) {
    s32& frameInterval = *(s32*)(jiji + 0x234);
    s32& frameIndex = *(s32*)(jiji + 0x238);
    s32& facing = *(s32*)(jiji + 0x248);
    s32& frameSet = *(s32*)(jiji + 0x264);
    s32& frameTimer = *(s32*)(jiji + 0x23c);
    s32& turnTimer = *(s32*)(jiji + 0x24c);
    f32 playerDistance;
    JGeometry::TVec3<f32> spawnPos;
    JGeometry::TVec3<f32> playerDirection;
    *(s32*)(jiji + 0x230) = 0;
    *(u32*)(jiji + 0x250) = (*(u32*)(jiji + 0x90) & 0xfff) + 0x12b;
    *(u32*)(jiji + 0x254) = (*(u32*)(jiji + 0x90) >> 24) & 1;
    *(u32*)(jiji + 0x258) = (*(u32*)(jiji + 0x90) >> 16) & 0xff;
    *(u8*)(jiji + 0x271) = (*(u32*)(jiji + 0x90) >> 25) & 1;
    *(u32*)(jiji + 0x268) = (*(u32*)(jiji + 0x90) >> 12) & 3;
    *(u8*)(jiji + 0x272) = 1;
    *(s32*)(jiji + 0x26c) = 0;
    *(u8*)(jiji + 0x270) = 0;
    if (*(u8*)(jiji + 0x271) == 1) {
        *(s32*)(jiji + 0x230) = 2;
    }
    if (*(s32*)(jiji + 0x258) > 54) {
        *(s32*)(jiji + 0x258) = 0;
    }
    s32 variant = *(s32*)(jiji + 0x258);
    if (variant == 6 || variant == 11 || variant == 16 || variant == 25) {
        *(f32*)(jiji + 0x60) = -16.0f;
        *(f32*)(jiji + 0x64) = -16.0f;
        *(f32*)(jiji + 0x68) = 16.0f;
        *(f32*)(jiji + 0x6c) = 8.0f;
    } else {
        *(f32*)(jiji + 0x60) = -8.0f;
        *(f32*)(jiji + 0x64) = -8.0f;
        *(f32*)(jiji + 0x68) = 8.0f;
        *(f32*)(jiji + 0x6c) = 8.0f;
    }
    *(f32*)(jiji + 0x3c) = 0.0f;
    *(f32*)(jiji + 0x40) = 0.0f;
    *(f32*)(jiji + 0x44) = 0.0f;
    if (*(u8*)(jiji + 0x271) == 1) {
        *(f32*)(jiji + 0x44) = 4.0f;
    }
    *(s32*)(jiji + 0x108) = 1;
    frameIndex = 0;
    *(s32*)(jiji + 0x240) = 0;
    facing = 2;
    turnTimer = 0;
    if (turnTimer != 0) {
        turnTimer = turnTimer - 1;
    } else {
        turnTimer = 20;
        Actor_GetNearestPlayerDir(jiji, &playerDirection, &playerDistance, 0);
        if (playerDistance < 100.0f) {
            f32 radians = JMAAtan2Radian(-playerDirection.x, -playerDirection.y);
            u16 facingAngle = (u16)(s32)(radians * lbl_8054304C);
            if (facingAngle < 0x2000 || facingAngle >= 0xe000) {
                facing = 3;
            } else if (facingAngle >= 0x2000 && facingAngle < 0x6000) {
                facing = 1;
            } else if (facingAngle >= 0x6000 && facingAngle <= 0xa000) {
                facing = 2;
            } else {
                facing = 0;
            }
        } else {
            facing = 2;
        }
    }
    *(s32*)(jiji + 0x244) = -1;
    *(u32*)(jiji + 0x25c) = ((const JijiAnimEntry*)&lbl_804753C0)[*(s32*)(jiji + 0x258)].a;
    *(u32*)(jiji + 0x260) = ((const JijiAnimEntry*)&lbl_804753C0)[*(s32*)(jiji + 0x258)].b;
    *(u8*)(jiji + 0x273) = 0;
    switch (*(u32*)(jiji + 0x258)) {
    case 1:
        frameInterval = 20;
        frameTimer = 0;
        frameSet = 0;
        break;
    case 2:
        frameTimer = 3;
        frameInterval = 3;
        frameSet = 6;
        break;
    case 3:
    case 22:
        frameTimer = 15;
        frameInterval = 15;
        frameSet = 4;
        break;
    case 4:
    case 23:
        frameInterval = 10;
        frameTimer = 0;
        frameSet = 3;
        break;
    case 5:
    case 24:
        frameTimer = 20;
        frameInterval = 20;
        frameSet = 4;
        break;
    case 6:
    case 25:
        frameInterval = 12;
        frameTimer = 0;
        frameSet = 5;
        break;
    case 7:
        frameTimer = 6;
        frameInterval = 6;
        frameSet = 0;
        break;
    case 8:
        frameInterval = 15;
        frameTimer = 0;
        frameSet = 0;
        break;
    case 9:
        frameTimer = 10;
        frameInterval = 10;
        frameSet = 0;
        break;
    case 10:
        frameInterval = 10;
        frameTimer = 0;
        frameSet = 3;
        break;
    case 11:
        frameTimer = 20;
        frameInterval = 20;
        frameSet = 7;
        break;
    case 12:
        frameInterval = 7;
        frameTimer = 0;
        frameSet = 3;
        break;
    case 13:
        frameInterval = 12;
        frameTimer = 0;
        frameSet = 8;
        break;
    case 14:
        frameInterval = 0;
        frameTimer = 0;
        frameSet = 6;
        break;
    case 15:
        frameInterval = 7;
        frameTimer = 0;
        frameSet = 3;
        break;
    case 16:
        frameTimer = 15;
        frameInterval = 15;
        frameSet = 0;
        break;
    case 17:
        frameTimer = 15;
        frameInterval = 15;
        frameSet = 1;
        break;
    case 18:
        frameTimer = 15;
        frameInterval = 15;
        frameSet = 0;
        break;
    case 19:
        frameTimer = 15;
        frameInterval = 15;
        frameSet = 0;
        break;
    case 20:
        frameTimer = 15;
        frameInterval = 15;
        frameSet = 0;
        break;
    case 21:
        frameInterval = 0;
        frameTimer = 0;
        frameSet = 0;
        break;
    case 26:
        frameInterval = 55;
        frameTimer = 0;
        frameSet = 0;
        break;
    case 27:
        frameInterval = 40;
        frameTimer = 0;
        frameSet = 0;
        break;
    case 28:
        frameInterval = 90;
        frameTimer = 0;
        frameSet = 2;
        break;
    case 29:
    case 30:
        frameTimer = 20;
        frameInterval = 20;
        frameSet = 2;
        break;
    case 31:
        frameTimer = 20;
        frameInterval = 20;
        frameSet = 2;
        break;
    case 32:
    case 33:
        frameInterval = 20;
        frameTimer = 0;
        frameSet = 2;
        break;
    case 34:
        frameSet = 2;
        frameInterval = 60;
        frameTimer = 0;
        break;
    case 35:
        frameInterval = 0;
        frameTimer = 0;
        frameSet = 9;
        break;
    case 36:
    case 37:
    case 38:
    case 39:
    case 40:
    case 41:
        frameTimer = 0;
        frameInterval = 0;
        frameSet = 10;
        break;
    case 42:
        frameTimer = 40;
        frameInterval = 40;
        frameSet = 0;
        break;
    case 43:
        frameTimer = 18;
        frameInterval = 18;
        frameSet = 0;
        break;
    case 44:
    case 45:
    case 46:
    case 47:
        frameTimer = 16;
        frameInterval = 16;
        frameSet = 0;
        break;
    case 48:
        frameTimer = 10;
        frameInterval = 10;
        frameSet = 0;
        break;
    case 49:
        frameTimer = 20;
        frameInterval = 20;
        frameSet = 0;
        break;
    case 50:
    case 51:
    case 52:
    case 53:
        frameTimer = 16;
        frameInterval = 16;
        frameSet = 2;
        break;
    default:
        frameTimer = 20;
        frameInterval = 20;
        frameSet = 0;
        break;
    }
    if (*(AnimEffectRec**)(jiji + 0x274) != 0) {
        s32 room = *(s32*)(jiji + 4);
        spawnPos = *(JGeometry::TVec3<f32>*)(jiji + 0xc);
        fn_80316E50(*(AnimEffectRec**)(jiji + 0x274), room, spawnPos);
    }
    *(s32*)(jiji + 0x278) = 0;
}


#include "JSystem/JAudio/JASFakeMatchFSA.h"
