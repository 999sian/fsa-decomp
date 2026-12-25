// TU 0x80391ce4-0x80394134 (actor SCRE).
// Function bodies adapted from EverydaySimpleDev/FSA-Decomp (CC0), commit 09725c3.
// Remaining functions of this TU are not yet decompiled.
#include "types.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JUtility/TColor.h"
#include "JSystem/JMath/JMath.h"

class RupyNum {
public:
	void add(u8 digit, int p2, f32 scale, JUtility::TColor color);
};
extern "C" RupyNum* lbl_8053AF50;
extern const u8 lbl_80543170[4];
extern const u8 lbl_80543174[4];
extern const u8 lbl_80543178[4];
extern const f32 lbl_80543194;
extern const f32 lbl_80543198;
extern const f32 lbl_8054318C;
extern const f32 lbl_80543190;
extern const f32 lbl_805431B4;
extern "C" void add__7RupyNumFUcifQ28JUtility6TColor(RupyNum*, s32, int, f32, JUtility::TColor);
static inline void screAdd(int n, const JGeometry::TVec3f pos, const JUtility::TColor color) {
    add__7RupyNumFUcifQ28JUtility6TColor(lbl_8053AF50, n, (int)&pos, lbl_8054318C, color);
}

extern "C" void SpawnParticleEffect(u32 id, void* p, f32 f, u32 a, u32 b, u32 c, u32 d, u32 e, u32 g);
extern "C" void PlayMenuSound(void* mgr, u32 p, s32 v);
extern "C" void* GetActorPool(void);
extern "C" s32 Actor_Spawn(void* mgr, u32 tag, u32 id, f32* pos, s32 n);
extern "C" void* ActorPool_GetByHandle(void* mgr, s32 idx);
extern "C" void Actor_CreateByID(void* mgr, u32 name, u32 id, void* pos, u32 a5, s32 a6, s32 a7);
extern "C" JGeometry::TVec3f* GetPlayerPosition(s32);
extern "C" void* gSoundMgr;
extern "C" s32 fn_8023BC38(s32);
extern const u8 lbl_8054317C[4];
extern const u8 lbl_80543180[4];
extern const u8 lbl_80543184[4];
static inline void screRupyInner(int n, const JGeometry::TVec3f pos, const JUtility::TColor& color) {
    add__7RupyNumFUcifQ28JUtility6TColor(lbl_8053AF50, n, (int)&pos, lbl_8054318C, color);
}
static inline void screRupy(int n, const JGeometry::TVec3f pos, const JUtility::TColor color) {
    screRupyInner(n, pos, color);
}
extern const s32 lbl_80475710[10];
extern const f32 lbl_805431A8;
extern const f32 lbl_805431B8;
extern const f32 lbl_805431BC;
extern const f32 lbl_805431C0;

// ---- from src/Game/fn_80391CE4_dtor.cpp ----
extern "C" void __dt__5ActorFv(void* this_, int flag);
extern "C" void __dl__FPv(void* this_);
extern void* lbl_804AF4C0[];

extern "C" void* fn_80391CE4(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        *(void**)this_ = lbl_804AF4C0;
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

#pragma dont_inline reset
extern "C" void fn_80391D44(void* this_) {
    u8* p = (u8*)this_;
    s32 n = fn_8023BC38(*(s32*)(p + 0x238)) / 60 + 1;
    JGeometry::TVec3f pos;
    if (n < 10) {
        pos.x = *(f32*)(p + 0xc);
        pos.y = *(f32*)(p + 0x10);
        pos.z = *(f32*)(p + 0x14);
        if (*(s32*)(p + 4) < 8) {
            u8 b = lbl_80543184[*(s32*)(p + 0x238)];
            u8 g = lbl_80543180[*(s32*)(p + 0x238)];
            u8 r = lbl_8054317C[*(s32*)(p + 0x238)];
            screRupy(n, pos, JUtility::TColor(r, g, b, 0xff));
        }
    } else {
        pos.x = *(f32*)(p + 0xc);
        pos.y = *(f32*)(p + 0x10);
        pos.z = *(f32*)(p + 0x14);
        pos.x -= lbl_80543190;
        if (*(s32*)(p + 4) < 8) {
            u8 b = lbl_80543184[*(s32*)(p + 0x238)];
            u8 r = lbl_8054317C[*(s32*)(p + 0x238)];
            u8 g = lbl_80543180[*(s32*)(p + 0x238)];
            screRupy(1, pos, JUtility::TColor(r, g, b, 0xff));
        }
        pos.x = *(f32*)(p + 0xc);
        pos.y = *(f32*)(p + 0x10);
        pos.z = *(f32*)(p + 0x14);
        pos.x += lbl_80543190;
        if (*(s32*)(p + 4) < 8) {
            u8 b = lbl_80543184[*(s32*)(p + 0x238)];
            u8 r = lbl_8054317C[*(s32*)(p + 0x238)];
            u8 g = lbl_80543180[*(s32*)(p + 0x238)];
            screRupy(0, pos, JUtility::TColor(r, g, b, 0xff));
        }
    }
}
#pragma dont_inline on
extern const f32 lbl_80543188;
extern const f32 lbl_8054319C;
extern const f32 lbl_80543190;
#pragma inline_depth(8)
static inline void screDigitInner(int n, const JGeometry::TVec3f pos, const JUtility::TColor& color) {
    add__7RupyNumFUcifQ28JUtility6TColor(lbl_8053AF50, n, (int)&pos, lbl_80543188, color);
}
static inline void screDigit(int n, const JGeometry::TVec3f pos, const JUtility::TColor color) {
    screDigitInner(n,pos,color);
}
static inline void screDigitPos(u8* p, int n, const JGeometry::TVec3f& pos, f32 alpha) {
    if (*(s32*)(p + 4) < 8) {
        JUtility::TColor color(0xff, 0xd2, 0, (u8)(s32)alpha);
        screDigit(n, pos, color);
    }
}
static inline void screDigitAt(u8* p, int n, f32 alpha) {
    if (*(s32*)(p + 4) < 8) {
        JUtility::TColor color(0xff, 0xd2, 0, (u8)(s32)alpha);
        screDigit(n, *(JGeometry::TVec3f*)(p + 0xc), color);
    }
}
extern "C" void fn_80391F58(void* this_) {
    u8* p = (u8*)this_;
    f32 alpha = lbl_80543194 * (*(s32*)(p + 0x230) / lbl_80543198);
    switch (*(s32*)(p + 0x23c)) {
    case 0:
        screDigitAt(p, 1, alpha);
        break;
    case 1:
        screDigitAt(p, 5, alpha);
        break;
    case 2:
        {JGeometry::TVec3f pos(*(f32*)(p + 0xc) - lbl_8054319C,*(f32*)(p+0x10),*(f32*)(p+0x14));screDigitPos(p,2,pos,alpha);}
        {JGeometry::TVec3f pos(*(f32*)(p + 0xc) + lbl_8054319C,*(f32*)(p+0x10),*(f32*)(p+0x14));screDigitPos(p,0,pos,alpha);}
        break;
    case 3:
        {JGeometry::TVec3f pos(*(f32*)(p + 0xc) - lbl_8054319C,*(f32*)(p+0x10),*(f32*)(p+0x14));screDigitPos(p,5,pos,alpha);}
        {JGeometry::TVec3f pos(*(f32*)(p + 0xc) + lbl_8054319C,*(f32*)(p+0x10),*(f32*)(p+0x14));screDigitPos(p,0,pos,alpha);}
        break;
    case 4:
        {JGeometry::TVec3f pos(*(f32*)(p + 0xc) - lbl_80543190,*(f32*)(p+0x10),*(f32*)(p+0x14));screDigitPos(p,1,pos,alpha);}
        screDigitAt(p, 0, alpha);
        {JGeometry::TVec3f pos(*(f32*)(p + 0xc) + lbl_80543190,*(f32*)(p+0x10),*(f32*)(p+0x14));screDigitPos(p,0,pos,alpha);}
        break;
    case 5:
        {JGeometry::TVec3f pos(*(f32*)(p + 0xc) - lbl_80543190,*(f32*)(p+0x10),*(f32*)(p+0x14));screDigitPos(p,1,pos,alpha);}
        screDigitAt(p, 5, alpha);
        {JGeometry::TVec3f pos(*(f32*)(p + 0xc) + lbl_80543190,*(f32*)(p+0x10),*(f32*)(p+0x14));screDigitPos(p,0,pos,alpha);}
        break;
    case 6:
        {JGeometry::TVec3f pos(*(f32*)(p + 0xc) - lbl_80543190,*(f32*)(p+0x10),*(f32*)(p+0x14));screDigitPos(p,2,pos,alpha);}
        screDigitAt(p, 0, alpha);
        {JGeometry::TVec3f pos(*(f32*)(p + 0xc) + lbl_80543190,*(f32*)(p+0x10),*(f32*)(p+0x14));screDigitPos(p,0,pos,alpha);}
        break;
    case 7:
        {JGeometry::TVec3f pos(*(f32*)(p + 0xc) - lbl_80543190,*(f32*)(p+0x10),*(f32*)(p+0x14));screDigitPos(p,3,pos,alpha);}
        screDigitAt(p, 0, alpha);
        {JGeometry::TVec3f pos(*(f32*)(p + 0xc) + lbl_80543190,*(f32*)(p+0x10),*(f32*)(p+0x14));screDigitPos(p,0,pos,alpha);}
        break;
    case 8:
        {JGeometry::TVec3f pos(*(f32*)(p + 0xc) - lbl_8054319C - lbl_80543190,*(f32*)(p+0x10),*(f32*)(p+0x14));screDigitPos(p,1,pos,alpha);}
        {JGeometry::TVec3f pos(*(f32*)(p + 0xc) - lbl_8054319C,*(f32*)(p+0x10),*(f32*)(p+0x14));screDigitPos(p,0,pos,alpha);}
        {JGeometry::TVec3f pos(*(f32*)(p + 0xc) + lbl_8054319C,*(f32*)(p+0x10),*(f32*)(p+0x14));screDigitPos(p,0,pos,alpha);}
        {JGeometry::TVec3f pos(*(f32*)(p + 0xc) + lbl_8054319C + lbl_80543190,*(f32*)(p+0x10),*(f32*)(p+0x14));screDigitPos(p,0,pos,alpha);}
        break;
    case 9:
        {JGeometry::TVec3f pos(*(f32*)(p + 0xc) - lbl_8054319C - lbl_80543190,*(f32*)(p+0x10),*(f32*)(p+0x14));screDigitPos(p,1,pos,alpha);}
        {JGeometry::TVec3f pos(*(f32*)(p + 0xc) - lbl_8054319C,*(f32*)(p+0x10),*(f32*)(p+0x14));screDigitPos(p,5,pos,alpha);}
        {JGeometry::TVec3f pos(*(f32*)(p + 0xc) + lbl_8054319C,*(f32*)(p+0x10),*(f32*)(p+0x14));screDigitPos(p,0,pos,alpha);}
        {JGeometry::TVec3f pos(*(f32*)(p + 0xc) + lbl_8054319C + lbl_80543190,*(f32*)(p+0x10),*(f32*)(p+0x14));screDigitPos(p,0,pos,alpha);}
        break;
    case 10:
        {JGeometry::TVec3f pos(*(f32*)(p + 0xc) - lbl_8054319C - lbl_80543190,*(f32*)(p+0x10),*(f32*)(p+0x14));screDigitPos(p,2,pos,alpha);}
        {JGeometry::TVec3f pos(*(f32*)(p + 0xc) - lbl_8054319C,*(f32*)(p+0x10),*(f32*)(p+0x14));screDigitPos(p,0,pos,alpha);}
        {JGeometry::TVec3f pos(*(f32*)(p + 0xc) + lbl_8054319C,*(f32*)(p+0x10),*(f32*)(p+0x14));screDigitPos(p,0,pos,alpha);}
        {JGeometry::TVec3f pos(*(f32*)(p + 0xc) + lbl_8054319C + lbl_80543190,*(f32*)(p+0x10),*(f32*)(p+0x14));screDigitPos(p,0,pos,alpha);}
        break;
    case 11:
        {JGeometry::TVec3f pos(*(f32*)(p + 0xc) - lbl_8054319C - lbl_80543190,*(f32*)(p+0x10),*(f32*)(p+0x14));screDigitPos(p,3,pos,alpha);}
        {JGeometry::TVec3f pos(*(f32*)(p + 0xc) - lbl_8054319C,*(f32*)(p+0x10),*(f32*)(p+0x14));screDigitPos(p,0,pos,alpha);}
        {JGeometry::TVec3f pos(*(f32*)(p + 0xc) + lbl_8054319C,*(f32*)(p+0x10),*(f32*)(p+0x14));screDigitPos(p,0,pos,alpha);}
        {JGeometry::TVec3f pos(*(f32*)(p + 0xc) + lbl_8054319C + lbl_80543190,*(f32*)(p+0x10),*(f32*)(p+0x14));screDigitPos(p,0,pos,alpha);}
        break;
    }
}

#pragma dont_inline reset

static inline void screScore(int n, const JGeometry::TVec3f pos, const JUtility::TColor& color) {
    screRupyInner(n, pos, color);
}
static inline void screScoreRGB(int n, const JGeometry::TVec3f pos, u8 r, u8 g, u8 b, u8 a) {
    screRupyInner(n, pos, JUtility::TColor(r, g, b, a));
}
static inline void screScoreFor(int n, const JGeometry::TVec3f pos, s32 player, f32 alpha) {
    u8 b = lbl_80543178[player];
    u8 r = lbl_80543170[player];
    u8 g = lbl_80543174[player];
    screRupyInner(n, pos, JUtility::TColor(r, g, b, (u8)alpha));
}
static inline u8 screRed(s32 player) { return lbl_80543170[player]; }
static inline u8 screGreen(s32 player) { return lbl_80543174[player]; }
static inline u8 screBlue(s32 player) { return lbl_80543178[player]; }
static inline s32 screPlayer(u8* p) { return *(s32*)(p + 0x238); }
static inline void screScoreB(const JGeometry::TVec3f pos, const JUtility::TColor& color, int n) {
    screRupyInner(n, pos, color);
}
static inline void screScoreC(const JUtility::TColor& color, const JGeometry::TVec3f pos, int n) {
    screRupyInner(n, pos, color);
}
static inline void screScoreD(int digit, const JGeometry::TVec3f pos, const JUtility::TColor& color) {
    s32 n = digit;
    RupyNum* num = lbl_8053AF50;
    add__7RupyNumFUcifQ28JUtility6TColor(num, n, (int)&pos, lbl_8054318C, color);
}
static inline void screScoreE(RupyNum* num, int digit, const JGeometry::TVec3f pos, const JUtility::TColor& color) {
    screScoreD(digit, pos, color);
}
#pragma opt_propagation off
extern "C" void fn_80393228(void* this_) {
    u8* p = (u8*)this_;
    f32 alpha = lbl_80543194 * (*(s32*)(p + 0x230) / lbl_80543198);
    if (*(s32*)(p + 0x23c) < 10) {
        if (*(s32*)(p + 4) < 8) {
            u8 b = lbl_80543178[*(s32*)(p + 0x238)];
            u8 r = lbl_80543170[*(s32*)(p + 0x238)];
            u8 g = lbl_80543174[*(s32*)(p + 0x238)];
            screScore(*(s32*)(p + 0x23c), *(JGeometry::TVec3f*)(p + 0xc), JUtility::TColor(r, g, b, (u8)alpha));
        }
    } else if (*(s32*)(p + 0x23c) < 100) {
        if (*(s32*)(p + 4) < 8) {
            u8 b = lbl_80543178[*(s32*)(p + 0x238)];
            int r = lbl_80543170[*(s32*)(p + 0x238)];
            u8 g = lbl_80543174[*(s32*)(p + 0x238)];
            screScore(*(s32*)(p + 0x23c) / 10, JGeometry::TVec3f(*(f32*)(p + 0xc) - lbl_805431B4, *(f32*)(p + 0x10), *(f32*)(p + 0x14)),
                      JUtility::TColor(r, g, b, (u8)alpha));
        }
        alpha = lbl_80543194 * (*(s32*)(p + 0x230) / lbl_80543198);
        if (*(s32*)(p + 4) < 8) {
            u8 b = lbl_80543178[*(s32*)(p + 0x238)];
            u8 r = lbl_80543170[*(s32*)(p + 0x238)];
            u8 g = lbl_80543174[*(s32*)(p + 0x238)];
            screScore(*(s32*)(p + 0x23c) % 10, JGeometry::TVec3f(lbl_805431B4 + *(f32*)(p + 0xc), *(f32*)(p + 0x10), *(f32*)(p + 0x14)),
                      JUtility::TColor(r, g, b, (u8)alpha));
        }
    } else if (*(s32*)(p + 4) < 8) {
        s32 t = *(s32*)(p + 0x238);
        u8 r = lbl_80543170[t];
        u8 b = lbl_80543178[t];
        u8 g = lbl_80543174[t];
        screScore(10, *(JGeometry::TVec3f*)(p + 0xc), JUtility::TColor(r, g, b, (u8)alpha));
    }
}
#pragma opt_propagation reset
// Animate the score marker, then spawn rewards for the player's newly crossed score thresholds.
extern "C" void fn_80393514(void* scoreActor) {
    u8* actor = (u8*)scoreActor;
    if (*(s32*)(actor + 0x230) == 0x5a) {
        f32 particleScales[12] = {0.3f, 0.3f, 0.3f, 0.35f, 0.35f, 0.4f, 0.45f, 0.5f, 0.55f, 0.6f, 0.6f, 0.6f};
        SpawnParticleEffect(*(s32*)(actor + 4), actor + 0xc, particleScales[0], 0xcb, 0, 0, 0, 0, 1);
        SpawnParticleEffect(*(s32*)(actor + 4), actor + 0xc, particleScales[0], 0xcc, 0, 0, 0, 0, 1);
        s32 scoreRank = *(s32*)(actor + 0x23c);
        s32 soundIndex = 9;
        if (scoreRank < 10) {
            soundIndex = scoreRank - 1;
        }
        PlayMenuSound(gSoundMgr, lbl_80475710[soundIndex], -1);
    }
    s16 swayAngle = (*(s32*)(actor + 0x230) % 60) << 10;
    if (*(s32*)(actor + 0x234) == 0) {
        *(f32*)(actor + 0x3c) = lbl_805431A8 * JMASinShort(swayAngle);
        ((JGeometry::TVec3f*)(actor + 0xc))->add(*(JGeometry::TVec3f*)(actor + 0x3c));
    } else {
        *(f32*)(actor + 0x248) += lbl_805431A8 * JMASinShort(swayAngle);
        *(f32*)(actor + 0x24c) -= lbl_805431A8;
        JGeometry::TVec3f* position = (JGeometry::TVec3f*)(actor + 0xc);
        position->x = *(f32*)(actor + 0x248) + GetPlayerPosition(*(s32*)(actor + 0x238))->x;
        position->y = *(f32*)(actor + 0x24c) + GetPlayerPosition(*(s32*)(actor + 0x238))->y;
    }
    if ((*(s32*)(actor + 0x230))-- == 0) {
        JGeometry::TVec3f* playerPosition;
        s32 rewardCount;
        s32 rewardTier;
        s32 rewardIndex;
        s32 rewardHandle;
        s32 currentTier = *(s32*)(actor + 0x240) / 10;
        s32 previousTier = *(s32*)(actor + 0x244) / 10;
        rewardTier = previousTier + 1;
        if (currentTier > previousTier) {
            rewardCount = currentTier - previousTier;
            for (rewardIndex = 0; rewardIndex < rewardCount; rewardTier++, rewardIndex++) {
                rewardHandle = -1;
                switch (rewardTier) {
                case 1:
                case 2: {
                    f32 y = GetPlayerPosition(*(s32*)(actor + 0x238))->y;
                    f32 x = GetPlayerPosition(*(s32*)(actor + 0x238))->x;
                    JGeometry::TVec3f position;
                    position.set(x, y, lbl_805431B8);
                    rewardHandle = Actor_Spawn(GetActorPool(), 'RUPY', *(s32*)(actor + 4), (f32*)&position, 2);
                    break;
                }
                case 3:
                case 4:
                case 5: {
                    f32 y = GetPlayerPosition(*(s32*)(actor + 0x238))->y;
                    f32 x = GetPlayerPosition(*(s32*)(actor + 0x238))->x;
                    JGeometry::TVec3f position;
                    position.set(x, y, lbl_805431B8);
                    rewardHandle = Actor_Spawn(GetActorPool(), 'RUPY', *(s32*)(actor + 4), (f32*)&position, 3);
                    break;
                }
                default: {
                    playerPosition = GetPlayerPosition(*(s32*)(actor + 0x238));
                    Actor_CreateByID(GetActorPool(), 'FARY', *(s32*)(actor + 4), playerPosition, 0, -1, -1);
                    break;
                }
                }
                if (rewardHandle >= 0) {
                    u8* rewardActor = (u8*)ActorPool_GetByHandle(GetActorPool(), rewardHandle);
                    if (rewardActor != 0) {
                        JGeometry::TVec3f rewardVelocity;
                        rewardVelocity.set(lbl_805431BC, lbl_805431BC, lbl_805431C0);
                        *(JGeometry::TVec3f*)(rewardActor + 0x3c) = rewardVelocity;
                    }
                }
            }
        }
        if (*(s32*)(actor + 0x240) >= 15 && *(s32*)(actor + 0x244) < 15) {
            f32 y = GetPlayerPosition(*(s32*)(actor + 0x238))->y;
            f32 x = GetPlayerPosition(*(s32*)(actor + 0x238))->x;
            JGeometry::TVec3f position;
            position.set(x, y, lbl_805431B8);
            rewardHandle = Actor_Spawn(GetActorPool(), 'RUPY', *(s32*)(actor + 4), (f32*)&position, 2);
            if (rewardHandle >= 0) {
                u8* rewardActor = (u8*)ActorPool_GetByHandle(GetActorPool(), rewardHandle);
                if (rewardActor != 0) {
                    JGeometry::TVec3f rewardVelocity;
                    rewardVelocity.set(lbl_805431BC, lbl_805431BC, lbl_805431C0);
                    *(JGeometry::TVec3f*)(rewardActor + 0x3c) = rewardVelocity;
                }
            }
        }
        *(u8*)(actor + 0x11c) = 0;
    }
}

// ---- from src/Game/fn_8039394C.cpp ----
// fn_8039394C - actor@lbl_804AF490: coordinator function. Dispatches
// on this->0x234 (mode): 0/4 -> fn_80393228(this); 1 -> nothing;
// 2 -> fn_80391F58(this); 3/5/6/7 -> if (!fn_80230188(this->0x238))
// fn_80391D44(this).
extern "C" void fn_80393228(void* this_);
extern "C" void fn_80391F58(void* this_);
extern "C" u8 fn_80230188(s32 a);
extern "C" void fn_80391D44(void* this_);

extern "C" void fn_8039394C(void* this_) {
    s32 mode = *(s32*)((char*)this_ + 0x234);
    if (mode == 0 || mode == 4) {
        fn_80393228(this_);
    } else if (mode == 1) {
        // nothing
    } else if (mode == 2) {
        fn_80391F58(this_);
    } else if (mode == 3 || mode == 5 || mode == 6 || mode == 7) {
        if (!fn_80230188(*(s32*)((char*)this_ + 0x238))) {
            fn_80391D44(this_);
        }
    }
}

// ---- fn_803939E0: update
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JMath/JMath.h"
extern "C" JGeometry::TVec3f* GetPlayerPosition(s32);
extern "C" s32 fn_8023BC38(s32);
extern "C" void fn_80393514(void* this_);
extern const f32 lbl_805431A8;
extern const f32 lbl_805431AC;
extern const f32 lbl_805431B0;
extern const f32 lbl_805431C4;

struct SCRE {
    u8 pad00[0xc];
    JGeometry::TVec3f mPos; // 0x0c
    u8 pad18[0x3c - 0x18];
    JGeometry::TVec3f mVel; // 0x3c
    u8 pad48[0x11c - 0x48];
    u8 m11C;
    u8 pad11D[0x230 - 0x11d];
    s32 m230;
    s32 mMode; // 0x234
    s32 mPlayer; // 0x238
};

extern "C" void fn_803939E0(SCRE* this_) {
    s32 mode = this_->mMode;
    if (mode == 0 || mode == 4) {
        fn_80393514(this_);
    } else if (mode == 1) {
        if (this_->m230 >= 0x50) {
            s32 d = 0x5a - this_->m230;
            this_->mVel.y = lbl_805431AC * (lbl_805431B0 - (f32)(d * d / 100));
            this_->mPos.add(this_->mVel);
        }
        if (this_->m230-- == 0) {
            this_->m11C = 0;
        }
    } else if (mode == 2) {
        this_->mVel.x = lbl_805431A8 * JMASinShort((this_->m230 % 60) << 10);
        this_->mPos.add(this_->mVel);
        if (this_->m230-- == 0) {
            this_->m11C = 0;
        }
    } else if (mode == 3 || mode == 5 || mode == 6 || mode == 7) {
        f32 y, z;
        z = GetPlayerPosition(this_->mPlayer)->z;
        y = GetPlayerPosition(this_->mPlayer)->y - lbl_805431C4;
        this_->mPos.set(GetPlayerPosition(this_->mPlayer)->x, y, z);
        if (!fn_80230188(this_->mPlayer) && fn_8023BC38(this_->mPlayer) <= 0) {
            this_->m11C = 0;
        }
    }
}

// ---- SCRE_Init: init
struct SCRE_Save { u8 pad[0x1f4]; u16 arr[4]; };
extern SCRE_Save lbl_80529DEC;
extern u8* lbl_8053AAF8;
extern "C" u8 fn_802DE814(void);
extern "C" void fn_801F0D20(void* this_, s32 id);
extern const f32 lbl_805431BC;
extern const f32 lbl_805431C0;
extern const f32 lbl_805431C8;
extern const f32 lbl_805431CC;

struct SCRE2 {
    u8 pad00[0xc];
    JGeometry::TVec3f mPos; // 0x0c
    u8 pad18[0x3c - 0x18];
    JGeometry::TVec3f mVel; // 0x3c
    u8 pad48[0x90 - 0x48];
    u32 m90;
    u8 pad94[0x11c - 0x94];
    u8 m11C;
    u8 pad11D[0x230 - 0x11d];
    s32 m230;
    s32 mMode;   // 0x234
    s32 mPlayer; // 0x238
    s32 m23C;
    s32 m240;
    s32 m244;
    f32 m248;
    f32 m24C;

    void snapToPlayer() {
        f32 z, y;
        z = GetPlayerPosition(mPlayer)->z;
        y = GetPlayerPosition(mPlayer)->y - lbl_805431C4;
        mPos.set(GetPlayerPosition(mPlayer)->x, y, z);
    }
    void snapToPlayer2() {
        f32 z = GetPlayerPosition(mPlayer)->z;
        f32 y = GetPlayerPosition(mPlayer)->y - lbl_805431C4;
        mPos.x = GetPlayerPosition(mPlayer)->x;
        mPos.y = y;
        mPos.z = z;
    }
};

#pragma opt_propagation off
// Sets the 'SCRE' popup up from its spawn parameter (low 16 bits: value, next 8: player, top 8: mode):
// remembers its offset from the player and the player's counter, then starts the mode's motion and lifetime.
extern "C" void SCRE_Init(SCRE2* arg) {
    s32 mode;
    u16* playerCounters;
    SCRE2* __restrict self = arg;
    arg->m23C = arg->m90 & 0xffff;
    arg->mPlayer = (arg->m90 >> 16) & 0xff;
    arg->mMode = arg->m90 >> 24;
    self->m248 = self->mPos.x - GetPlayerPosition(self->mPlayer)->x;
    self->m24C = self->mPos.y - GetPlayerPosition(self->mPlayer)->y - lbl_805431C8;
    playerCounters = lbl_80529DEC.arr;
    self->m240 = self->m23C;
    self->m244 = playerCounters[self->mPlayer];
    mode = self->mMode;
    if (mode == 0 || mode == 4) {
        if (lbl_8053AAF8[0x7f] == 0 || fn_802DE814()) {
            self->m11C = 0;
        }
        if (self->m23C == 0) {
            self->m11C = 0;
        } else if (self->m23C >= 100) {
            self->m23C = 100;
        }
        if (self->mMode == 0) {
            self->mVel.set(lbl_805431BC, lbl_805431CC, lbl_805431BC);
        } else {
            self->mVel.set(lbl_805431BC, lbl_805431BC, lbl_805431BC);
        }
        self->m230 = 90;
        playerCounters[self->mPlayer] = self->m240;
    } else if (mode == 1) {
        self->mVel.set(lbl_805431BC, lbl_805431C0, lbl_805431BC);
        self->m230 = 90;
        fn_801F0D20(self, 0x41);
    } else if (mode == 2) {
        if (self->m23C >= 12) {
            self->m11C = 0;
        }
        self->mVel.set(lbl_805431BC, lbl_805431CC, lbl_805431BC);
        self->m230 = 90;
    } else if (mode == 3) {
        self->m230 = 599;
        self->snapToPlayer2();
    } else if (mode == 5) {
        self->m230 = 419;
        self->snapToPlayer();
    } else if (mode == 6) {
        self->m230 = 299;
        self->snapToPlayer();
    } else if (mode == 7) {
        self->m230 = 179;
        self->snapToPlayer();
    }
}
#pragma opt_propagation reset
#include "JSystem/JAudio/JASFakeMatchFSA.h"
