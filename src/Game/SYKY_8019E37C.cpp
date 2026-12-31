#include "Game/RegionalOffsets.h"
#include "types.h"
#define GAME_ACTOR_USE_SDK_VEC
#include "Game/Actor.h"
#include "Game/ItemBase.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JMath/JMath.h"
#include "JSystem/JGeometry/Box.h"
#include "JSystem/JMath/Inline.h"
#include "Game/TlwpDrawParam.h"
#include "Game/Syky.h"
extern "C" u8 IsPlayerLinked(s32);
extern "C" void fn_802372F8(s32,s32,s32);
extern "C" void Sound_SetBgmTempoMode(void*,s32);
extern "C" void fn_80138B7C(void*);
extern "C" void fn_8022B17C();

struct SykyVec {
    f32 x, y, z;
    SykyVec& operator+=(const SykyVec& o) {
        x += o.x;
        y += o.y;
        z += o.z;
        return *this;
    }
};

struct SykySavedPlayers {
    u8 pad[0x26c];
    s32 movement[4];
    s32 mode[4];
};
struct SykyAfState {
    u8 pad[0x28];
    u8 arr[4];
    u8 flags;
    void setCount(s32 idx, u8 v) { arr[idx] = v; }
};
extern "C" void PlayMenuSound(void*, s32, s32);
extern const f32 lbl_8053E4A4;
extern const f32 lbl_8053E4A8;
extern void* gSoundMgr;
extern "C" void Actor_DrawSobSprite(void* p, f32 a, f32 b, const char* s, s32 x, s32 y, s32 z, s32 w, s32 v);
extern "C" u8 fn_8022F478(s32 i);
extern "C" s32 GetLinkedOrOwnPlayerIndex(u32 p);
extern "C" void Syky_DrawRotatedSprite(u8* p);
extern "C" void fn_8019E7A4(u8* p);
extern "C" void Actor_DrawSprite(void* this_, const char* name, s32 id, DrawRec* rec, s32 p5, f32 a, f32 b);
extern const f32 lbl_8053E464;
extern const char lbl_80468494[];
// Arrows fired by each player. Retail keeps this at the start of the TU's .bss (before the
// __sinit chain records), as a static would; arrw.cpp references it cross-TU, so the unit
// can't link while static (a plain global is a common symbol under -common on).
static s32 gShotCounts[4];
extern u8 lbl_8053ABB8[4];
struct SykyVT { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual u8 v11(); virtual u8 v12(); };
extern void* lbl_8053AF10;
extern const f32 lbl_8053E460;
extern const f32 lbl_8053E46C;
extern const f32 lbl_8053E474;
extern const f32 lbl_8053E48C;
extern const f32 lbl_8053E490;
extern const f32 lbl_8053E494;
extern const f32 lbl_8053E498;
extern const f32 lbl_8053E49C;
extern const f32 lbl_8053E4A0;
extern "C" void ApproachClamped(void* p, f32 a, f32 b, f32 c);
extern const f32 lbl_8053E4AC;
extern const f32 lbl_8053E4B0;
extern const f32 lbl_8053E4B4;
extern const f32 lbl_8053E4B8;
extern void* gHud;
extern "C" s32 fn_801A6108(s32 handle, JGeometry::TBox2<f32>* box, JGeometry::TVec2<f32>* ofs);
extern "C" void* GetActorPool(void);
extern "C" s32 Actor_CreateByID(void* mgr, u32 name, s32 room, void* pos, s32 flags, s32 c, s32 d);
extern "C" s32 FindPlayerArrowTouchingBox(JGeometry::TBox2<f32>* box, s32 room, JGeometry::TVec2<f32>* out);
extern "C" void fn_8043D874(void* mgr, s32 idx, s32 id, s32 flag);
extern "C" void Actor_PlayJingle(void* this_, s32 a);
extern "C" void fn_8019F3AC(u8* p);
extern "C" void fn_8019EE74(u8* p);
extern "C" void fn_8019EC04(u8* p);
extern const f32 lbl_8053E470;
extern const f32 lbl_8053E478;
extern const f32 lbl_8053E47C;
extern const f32 lbl_8053E480;
extern const f32 lbl_8053E484;
extern const f32 lbl_8053E488;
extern void* gGameContext;
extern const f32 lbl_8053E468;
extern void* gGraphicsMgr;
extern "C" void Map_DrawSpriteFrame(void* this_, Vec* pos, s32 a, s32 id, f32 x, f32 y, DrawRec* rec);
struct SykyResMgr { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual s32 get(u32 type, const char* name); };

/* 0x19660d/0x3c6ef35f LCG at gGameContext+0xB4, mantissa read as [0,1) */
static inline f32 sykyRand01() {
    u32* s = (u32*)((u8*)gGameContext + GAME_RNG_SEED);
    *s = 0x19660du * *s + 0x3c6ef35fu;
    u32 a = (*s >> 9) | 0x3f800000u;
    return *(f32*)&a - lbl_8053E460;
}
static inline f32 sykyRandFrom(void* __restrict game, int multiplier = 0x19660d) {
    unsigned int* base = (unsigned int*)game;
    base[GAME_RNG_SEED / 4] = base[GAME_RNG_SEED / 4] * multiplier + 0x3c6ef35f;
    u32 bits = (base[GAME_RNG_SEED / 4] >> 9) | 0x3f800000;
    return *(f32*)&bits - lbl_8053E460;
}
extern const char lbl_80468480[];
static inline f32 sykySin(f32 x) { return sin(x); }
static inline f32 sykyCos(f32 x) { return cos(x); }
static inline void sykyRotMtx(f32 m[3][4], f32 ax, f32& ay, f32 az, f32& s) {
    f32 cx;
    f32 sx = sykySin(ax);
    f32 sy = sykySin(ay);
    f32 sz = sykySin(az);
    cx = sykyCos(ax);
    f32 cy = sykyCos(ay);
    f32 cz = sykyCos(az);
    f32 cc = cx * cz;
    f32 ss = sx * sy;
    f32 cs = cx * sz;
    m[0][0] = s * (cy * cz);
    m[1][0] = s * (cy * sz);
    m[2][0] = s * -sy;
    m[0][1] = s * (ss * cz - cs);
    m[1][1] = s * (ss * sz + cc);
    m[2][1] = s * (sx * cy);
    m[0][2] = s * (cc * sy + sx * sz);
    m[1][2] = s * (cs * sy - sx * cz);
    m[2][2] = s * (cx * cy);
}
extern "C" void fn_8019E37C(u8* p) {
    switch (*(s32*)(p + 0x268)) {
    case 0: {
        s32 i;
        Actor_DrawSobSprite(p, lbl_8053E460, lbl_8053E460, lbl_80468480, *(s32*)(p + 0x264) + 0x1ab, 0, 0, 0, 0);
        if (p[0x28c] != 0) {
            for (i = 0; i < 4; i++) {
                if (!fn_8022F478(i)) {
                    s32 idx = GetLinkedOrOwnPlayerIndex(i);
                    ((SykyAfState*)lbl_8053AF10)->flags |= (u8)(1 << idx);
                    ((SykyAfState*)lbl_8053AF10)->setCount(idx, 10 - gShotCounts[idx]);
                }
            }
        }
        break;
    }
    case 1:
    case 2:
    case 4:
        Syky_DrawRotatedSprite(p);
        break;
    case 3:
        fn_8019E7A4(p);
        break;
    }
}
/* Draws the actor's 'SOB ' sprite on the TV, rotated about Y by the angle at +0x294
 * and scaled by +0x290, with alpha +0x298; the sprite set depends on the mode at +0x268. */
extern "C" void Syky_DrawRotatedSprite(u8* self) {
    DrawRec rec;
    f32 mtx[3][4];
    f32 zero = 0.0f;
    mtx[0][3] = zero;
    mtx[1][3] = zero;
    mtx[2][3] = zero;
    s32 frameBase = 0;
    f32 angle = *(f32*)(self + 0x294) / lbl_8053E468;
    f32 scale = *(f32*)(self + 0x290);
    sykyRotMtx(mtx, zero, angle, zero, scale);
    rec.mMatrix = mtx;
    switch (*(s32*)(self + 0x268)) {
    case 4:
        rec.w30 = 0x11;
        frameBase = 0xd;
        break;
    case 2:
        frameBase = 9;
        break;
    case 1:
        frameBase = 0x1d;
        break;
    case 3:
        break;
    }
    /* alpha byte of the colour word */
    ((u8*)&rec.w10)[3] = (u8)*(f32*)(self + 0x298);
    s32 frame = frameBase + *(s32*)(self + 0x264);
    if (*(s32*)(self + 4) < 8) {
        s32 sprite = (*(SykyResMgr**)((u8*)gGameContext + GAME_UI_ARCHIVE))->get('SOB ', lbl_80468480);
        Map_DrawSpriteFrame(*(void**)((u8*)gGraphicsMgr + 0x20), (Vec*)(self + 0xc), sprite, frame, lbl_8053E460, lbl_8053E460, &rec);
    }
}

extern "C" void fn_8019E7A4(u8* p) {
    DrawRec rec;
    f32 vec[4][3];
    f32 zero = lbl_8053E464;
    vec[1][0] = zero;
    vec[2][1] = zero;
    vec[3][2] = zero;
    f32 s = *(f32*)(p + 0x290);
    vec[0][0] = s;
    vec[0][1] = zero;
    vec[0][2] = zero;
    vec[1][1] = zero;
    vec[1][2] = s;
    vec[2][0] = zero;
    vec[2][2] = zero;
    vec[3][0] = zero;
    vec[3][1] = s;
    rec.w18 = vec;
    Actor_DrawSprite(p, lbl_80468494, *(s32*)(p + 0x264) + 8, &rec, 0, lbl_8053E460, lbl_8053E460);
}

#pragma opt_common_subs off
// SYKY update: dispatches on the actor's kind; kind 4 is a piece of debris that drifts, spins, bounces on the ground and fades out.
extern "C" void fn_8019E910(u8* actor) {
    switch (*(s32*)(actor + 0x268)) {
    case 0:
        fn_8019F3AC(actor);
        break;
    case 1:
    case 2:
        fn_8019EE74(actor);
        break;
    case 3:
        fn_8019EC04(actor);
        break;
    case 4:
        // ease the velocity toward the drift target, then move
        ApproachClamped(actor + 0x3c, *(f32*)(actor + 0x2a0), lbl_8053E46C, lbl_8053E460);
        ApproachClamped(actor + 0x40, *(f32*)(actor + 0x2a4), lbl_8053E46C, lbl_8053E460);
        JMathInlineVEC::PSVECAdd((Vec*)(actor + 0xc), (Vec*)(actor + 0x3c), (Vec*)(actor + 0xc));
        // spin direction alternates with the handle's low bit
        if (!(*(s32*)(actor + 0x198) & 1)) {
            *(f32*)(actor + 0x294) += lbl_8053E470;
        } else {
            *(f32*)(actor + 0x294) -= lbl_8053E470;
        }
        switch (*(s32*)(actor + 0x230)) {
        case SYKY_DEBRIS_LAUNCH:
            *(f32*)(actor + 0x2a0) = lbl_8053E474 - lbl_8053E478 * sykyRandFrom(gGameContext);
            *(f32*)(actor + 0x2a4) = lbl_8053E474 - lbl_8053E478 * sykyRandFrom(gGameContext);
            *(f32*)(actor + 0x44) = lbl_8053E47C + lbl_8053E480 * sykyRandFrom(gGameContext);
            *(f32*)(actor + 0x290) = lbl_8053E484 + lbl_8053E46C * sykyRandFrom(gGameContext);
            *(s32*)(actor + 0x230) = SYKY_DEBRIS_RISE;
            break;
        case SYKY_DEBRIS_RISE:
            *(f32*)(actor + 0x44) -= lbl_8053E460; // gravity
            if (*(f32*)(actor + 0x14) <= lbl_8053E464) {
                *(f32*)(actor + 0x14) = lbl_8053E464;
                *(f32*)(actor + 0x44) = lbl_8053E474 + lbl_8053E488 * sykyRandFrom(gGameContext);
                *(s32*)(actor + 0x230) = SYKY_DEBRIS_FALL;
            }
            break;
        case SYKY_DEBRIS_FALL:
            *(f32*)(actor + 0x44) -= lbl_8053E460; // gravity
            if (*(f32*)(actor + 0x14) <= lbl_8053E464) {
                *(f32*)(actor + 0x14) = lbl_8053E464;
                *(u8*)(actor + 0x11c) = 0; // deactivate
            }
            break;
        }
        ApproachClamped(actor + 0x298, lbl_8053E460, lbl_8053E46C, lbl_8053E480);
        if (*(f32*)(actor + 0x298) < lbl_8053E460) {
            *(u8*)(actor + 0x11c) = 0; // deactivate
        }
        break;
    }
}
#pragma opt_common_subs reset
extern "C" void fn_8019EC04(u8* p) {
    ApproachClamped(p + 0x3c, *(f32*)(p + 0x2a0), lbl_8053E46C, lbl_8053E460);
    ApproachClamped(p + 0x40, *(f32*)(p + 0x2a4), lbl_8053E46C, lbl_8053E460);
    *(s32*)(p + 0x108) = 10000;
    JMathInlineVEC::PSVECAdd((Vec*)(p + 0xc), (Vec*)(p + 0x3c), (Vec*)(p + 0xc));
    if (*(s32*)(p + 0x98) == 0) {
        if (*(f32*)(p + 0xc) > lbl_8053E48C) {
            p[0x11c] = 0;
        }
    } else {
        if (*(f32*)(p + 0xc) < lbl_8053E490) {
            p[0x11c] = 0;
        }
    }
    switch (*(s32*)(p + 0x230)) {
    case 14:
        *(f32*)(p + 0x2a0) = lbl_8053E494;
        if (*(s32*)(p + 0x98) != 0) {
            *(f32*)(p + 0x2a0) = lbl_8053E498;
        }
        *(f32*)(p + 0x29c) = *(f32*)(p + 0x10);
        if (*(s32*)(p + 0x238) == 0) {
            *(s32*)(p + 0x238) = 4;
            *(s32*)(p + 0x264) += 1;
            *(s32*)(p + 0x264) &= 1;
        }
        break;
    case 15:
        ApproachClamped(p + 0x290, lbl_8053E460, lbl_8053E49C, lbl_8053E4A0);
        ApproachClamped(p + 0x10, *(f32*)(p + 0x29c), lbl_8053E46C, lbl_8053E474);
        if (*(s32*)(p + 0x238) == 0) {
            *(s32*)(p + 0x238) = 2;
            *(s32*)(p + 0x264) += 1;
            *(s32*)(p + 0x264) &= 1;
        }
        if ((f32)__fabs(*(f32*)(p + 0x10) - *(f32*)(p + 0x29c)) < lbl_8053E4A0) {
            *(f32*)(p + 0x290) = lbl_8053E460;
            *(s32*)(p + 0x230) = 0xe;
        }
        break;
    }
    for (int i = 0; i < 4; i++) {
        if (*(s32*)(p + 0x238 + i * 4) > 0) {
            *(s32*)(p + 0x238 + i * 4) -= 1;
        }
    }
}

extern "C" void fn_8019EE04(u8* p) {
    if (*(s32*)(p + 0x268) == 3 && *(s32*)(p + 0x230) != 0xf) {
        *(f32*)(p + 0x290) = lbl_8053E4A4;
        *(f32*)(p + 0x10) -= lbl_8053E4A8;
        PlayMenuSound(gSoundMgr, 6, -1);
        *(s32*)(p + 0x230) = 0xf;
    }
}

// Move the flying arrow, award points on contact, and spawn extra arrows for a splitting hit.
extern "C" void fn_8019EE74(u8* actor) {
    int randomMultiplier;
    u32 splitActorId;
    u8* arrow = actor;
    s32 splitIndex;
    JGeometry::TBox2<f32> hitBox;
    JGeometry::TVec2<f32> contactPosition;
    hitBox.set(*(JGeometry::TBox2<f32>*)(arrow + 0x60));
    contactPosition.set(*(f32*)(arrow + 0xc), *(f32*)(arrow + 0x10));
    hitBox.addPos(*(JGeometry::TVec2<f32>*)(arrow + 0xc));
    ApproachClamped(arrow + 0x3c, *(f32*)(arrow + 0x2a0), lbl_8053E46C, lbl_8053E460);
    ApproachClamped(arrow + 0x40, *(f32*)(arrow + 0x2a4), lbl_8053E46C, lbl_8053E460);
    JMathInlineVEC::PSVECAdd((Vec*)(arrow + 0xc), (Vec*)(arrow + 0x3c), (Vec*)(arrow + 0xc));
    switch (*(s32*)(arrow + 0x230)) {
    case SYKY_FLIGHT_START:
        *(s32*)(arrow + 0x238) = (s32)(lbl_8053E4AC * sykyRandFrom(gGameContext)) + SYKY_FLIGHT_CYCLE_MIN_FRAMES;
        *(s32*)(arrow + 0x23c) = (s32)(lbl_8053E4B0 * sykyRandFrom(gGameContext)) + SYKY_FLIGHT_TURN_MIN_FRAMES;
        *(f32*)(arrow + 0x2a0) = lbl_8053E494;
        if (*(s32*)(arrow + 0x98) != 0) {
            *(f32*)(arrow + 0x2a0) = lbl_8053E498;
        }
        *(s32*)(arrow + 0x230) = SYKY_FLIGHT_ACTIVE;
        /* fallthrough */
    case SYKY_FLIGHT_ACTIVE:
        *(s32*)(arrow + 0xb0) = 3;
        if (*(s32*)(arrow + 0x240) == 1) {
            *(u8*)(arrow + 0x11c) = 0;
            break;
        }
        if (*(s32*)(arrow + 0x240) == 0 && fn_801A6108(*(s32*)(arrow + 0x198), &hitBox, &contactPosition)) {
            *(s32*)(arrow + 0xb0) = 7;
            *(s32*)(arrow + 0x248) = FindPlayerArrowTouchingBox(&hitBox, *(s32*)(arrow + 0x4), &contactPosition);
            if (*(s32*)(arrow + 0x268) == 1) {
                fn_8043D874(gHud, *(s32*)(arrow + 0x248), 0x12c, 0);
                randomMultiplier = 0x19660d;
                splitActorId = SYKY_ACTOR_ID;
                for (splitIndex = 0; splitIndex < SYKY_SPLIT_ARROW_COUNT; splitIndex++) {
                    Vec spawnPosition;
                    spawnPosition.x = *(f32*)(arrow + 0xc);
                    spawnPosition.y = *(f32*)(arrow + 0x10);
                    spawnPosition.z = *(f32*)(arrow + 0x14);
                    spawnPosition.x = spawnPosition.x + (lbl_8053E4B4 - lbl_8053E4A8 * sykyRandFrom(gGameContext, randomMultiplier));
                    spawnPosition.y = spawnPosition.y + (lbl_8053E4B4 - lbl_8053E4A8 * sykyRandFrom(gGameContext, randomMultiplier));
                    Actor_CreateByID(GetActorPool(), splitActorId, *(s32*)(arrow + 0x4), &spawnPosition, 4, -1, -1);
                }
            } else {
                fn_8043D874(gHud, *(s32*)(arrow + 0x248), 0x14, 0);
            }
            *(s32*)(arrow + 0x240) = 2;
            Actor_PlayJingle(arrow, 4);
            return;
        }
        if (*(s32*)(arrow + 0x268) == 1 && *(s32*)(arrow + 0x23c) != 0) {
            if (*(s32*)(arrow + 0x23c) == 1) {
                if (sykyRandFrom(gGameContext) < lbl_8053E4B8) {
                    *(s32*)(arrow + 0x98) ^= 1;
                    *(f32*)(arrow + 0x2a0) = lbl_8053E494;
                    if (*(s32*)(arrow + 0x98) != 0) {
                        *(f32*)(arrow + 0x2a0) = lbl_8053E498;
                    }
                }
            }
        } else {
            if (*(s32*)(arrow + 0x98) == 0) {
                if (*(f32*)(arrow + 0xc) > lbl_8053E48C) {
                    *(u8*)(arrow + 0x11c) = 0;
                }
            } else {
                if (*(f32*)(arrow + 0xc) < lbl_8053E490) {
                    *(u8*)(arrow + 0x11c) = 0;
                }
            }
        }
        break;
    }
    if (*(s32*)(arrow + 0x238) == 0) {
        *(s32*)(arrow + 0x264) += 1;
        *(s32*)(arrow + 0x264) &= 3;
        if (*(s32*)(arrow + 0x264) == 0) {
            *(s32*)(arrow + 0x238) = (s32)(lbl_8053E4AC * sykyRandFrom(gGameContext)) + SYKY_FLIGHT_CYCLE_MIN_FRAMES;
        } else {
            *(s32*)(arrow + 0x238) = 2;
        }
    }
    if (*(s32*)(arrow + 0x238) > 0) {
        *(s32*)(arrow + 0x238) -= 1;
    }
    if (*(s32*)(arrow + 0x23c) > 0) {
        *(s32*)(arrow + 0x23c) -= 1;
    }
    if (*(s32*)(arrow + 0x240) > 0) {
        *(s32*)(arrow + 0x240) -= 1;
    }
    if (*(s32*)(arrow + 0x244) > 0) {
        *(s32*)(arrow + 0x244) -= 1;
    }
}

extern "C" void Players_RegisterArea(void*,s32,s32);
extern "C" s32 GetPlayerRoom(s32);
extern "C" void Players_OfferInteractionInArea(void*,s32,s32,s32,s32);
extern "C" s32 Talk_GetRequestingPlayer(s32);
extern "C" u8 fn_802300EC(s32);
extern "C" u8 Msg_OpenMessage(s32,s32,s32,s32,void*,s32);
extern "C" void Actor_GetNearestTargetablePlayerDir(void*,void*,f32*,s32);
extern "C" u8 Talk_PollMessageDone(s32);
extern "C" s32 fn_8037EFB4(s32);
extern "C" void fn_8038470C(s32,s32);
extern "C" u8 Talk_IsFinished(s32,s32);
extern "C" void Players_SetAllHoldMode(s32);
extern "C" void Sound_StartBgm(void*,s32,s32,s32);
extern "C" void fn_8022B194();
extern "C" u8 Player_IsEnabled(s32);
extern "C" void* GetAreaManager();
extern "C" s32 fn_802373EC(s32);
extern "C" s32 fn_8023725C(s32);
extern "C" s32 fn_801F68E0(void*);
extern "C" void fn_80230C6C(s32);
extern "C" u8* ActorPool_GetByHandle(void*,s32);
extern "C" void PlayerMgr_OfferInteraction(s32,s32,s32,s32,s32);
extern "C" u8 Talk_TryEndInteraction(s32,s32);
extern "C" void fn_801F6884(void*);
extern const s32 lbl_804A2B08[];
extern const f32 lbl_8053E4BC;
extern const f32 lbl_8053E4C4;
static inline u16 sykyFacingAngle(const f32 x, const f32 y) {
    f32 radians=JMath::atanTable_.atan2_(x,y);
    return (u16)(s32)(radians*lbl_8053E4C4);
}
/* Remembers each player's movement and mode, then switches them to the archery ones. */
static inline void sykySavePlayers(SykySavedPlayers* saved) {
    for (int i = 0; i < 4; i++) {
        saved->movement[i] = fn_802373EC(i);
        saved->mode[i] = fn_8023725C(i);
        fn_802372F8(i, 4, 1);
    }
}
static inline void sykyRestorePlayers(SykySavedPlayers* saved) {
    for (int i = 0; i < 4; i++) {
        if (!IsPlayerLinked(i)) {
            fn_802372F8(i, saved->movement[i], saved->mode[i]);
        }
    }
}
static inline bool sykySharesPlayerRoom(u8* p, int player) {
    s32 room = *(s32*)(p + 4);
    return room == GetPlayerRoom(player);
}
/* Creates a flying target of the given kind, facing `direction`. */
static inline void sykySpawnTarget(void* pos, s32 kind, int direction) {
    int id = Actor_CreateByID(GetActorPool(), 0x53594B59, 0, pos, kind, -1, -1);
    if (id >= 0) {
        u8* target = ActorPool_GetByHandle(GetActorPool(), id);
        if (target) {
            *(s32*)(target + 0x98) = direction;
        }
    }
}

extern const f32 lbl_8053E4BC;
extern const f32 lbl_8053E4C0;
extern const f32 lbl_8053E4C4;
extern const f32 lbl_8053E4C8;
extern const f32 lbl_8053E4CC;
extern const f32 lbl_8053E4D0;
extern const f32 lbl_8053E4D4;
extern const f32 lbl_8053E4D8;
extern const f32 lbl_8053E4DC;
#pragma opt_common_subs off
extern "C" void fn_8019F3AC(u8* p) {
 JGeometry::TVec3<f32> marker,spawn,saved;
 JGeometry::TBox2<f32> box,camera;
 JGeometry::TVec3<f32> copy0,copy1,copy4,copy6;
 JGeometry::TVec3<f32> dir0,dir1,dir2,dir6;
 f32 dist0,dist1,dist2,dist6;
 int direction,i,count;
 marker=(*(JGeometry::TVec3<f32>*)(p+0xc));
 spawn.set(*(JGeometry::TVec3<f32>*)(p+0xc));
 marker.y-=lbl_8053E4BC;
 saved=(*(JGeometry::TVec3<f32>*)(p+0xc));
 box.set(*(JGeometry::TBox2<f32>*)(p+0x60));
 box.addPos(*(JGeometry::TVec2<f32>*)&spawn);
 Players_RegisterArea(&box,(*(s32*)(p+4)),(*(s32*)(p+0x198)));
 box=*(JGeometry::TBox2<f32>*)(p+0x70);
 box.addPos(*(JGeometry::TVec2<f32>*)(p+0xc));
 switch((*(s32*)(p+0x230))){
 case 0:{
   count=0;
   for(i=0;i<4;i++)if(!sykySharesPlayerRoom(p,i)){count=1;break;}
   if(count){
     Players_OfferInteractionInArea(&box,(*(s32*)(p+4)),(*(s32*)(p+0x198)),1,0);
     (*(s32*)(p+0x250))=Talk_GetRequestingPlayer((*(s32*)(p+0x198)));
     if((*(s32*)(p+0x250))<0 || !fn_802300EC((*(s32*)(p+0x250))))break;
     s32 handle=(*(s32*)(p+0x198));s32 room=(*(s32*)(p+4));copy0=marker;
     if(!Msg_OpenMessage((*(s32*)(p+0x250)),0x342,handle,room,&copy0,0))break;
     Actor_GetNearestTargetablePlayerDir(p,&dir0,&dist0,(*(s32*)(p+0x250))+1);
     if(dist0<lbl_8053E4C0){
  u16 a=sykyFacingAngle(-dir0.x,-dir0.y);
  if(a<0x2000 || a>=0xe000)(*(s32*)(p+0x98))=3;
  else if(a>=0x2000 && a<0x6000)(*(s32*)(p+0x98))=1;
  else if(a>=0x6000 && a<=0xa000)(*(s32*)(p+0x98))=2;
  else (*(s32*)(p+0x98))=0;
}
     (*(s32*)(p+0x230))=8;
   }else{
     Players_OfferInteractionInArea(&box,(*(s32*)(p+4)),(*(s32*)(p+0x198)),1,0);
     (*(s32*)(p+0x250))=Talk_GetRequestingPlayer((*(s32*)(p+0x198)));
     if((*(s32*)(p+0x250))<0)break;
     s32 handle=(*(s32*)(p+0x198));s32 room=(*(s32*)(p+4));copy1=marker;
     if(!Msg_OpenMessage((*(s32*)(p+0x250)),0x334,handle,room,&copy1,0))break;
     Actor_GetNearestTargetablePlayerDir(p,&dir1,&dist1,(*(s32*)(p+0x250))+1);
     if(dist1<lbl_8053E4C0){
  u16 a=sykyFacingAngle(-dir1.x,-dir1.y);
  if(a<0x2000 || a>=0xe000)(*(s32*)(p+0x98))=3;
  else if(a>=0x2000 && a<0x6000)(*(s32*)(p+0x98))=1;
  else if(a>=0x6000 && a<=0xa000)(*(s32*)(p+0x98))=2;
  else (*(s32*)(p+0x98))=0;
}
     (*(s32*)(p+0x230))=1;
   }
 }break;
 case 1:
   Players_OfferInteractionInArea(&box,(*(s32*)(p+4)),(*(s32*)(p+0x198)),1,0);
   if(Talk_PollMessageDone((*(s32*)(p+0x250)))){
     switch(fn_8037EFB4((*(s32*)(p+0x250)))){
       case 0:fn_8038470C((*(s32*)(p+0x250)),0x335);(*(s32*)(p+0x230))=2;break;
       case 1:fn_8038470C((*(s32*)(p+0x250)),0x336);(*(s32*)(p+0x230))=8;break;
     }
   }break;
 case 2:
   Players_OfferInteractionInArea(&box,(*(s32*)(p+4)),(*(s32*)(p+0x198)),1,0);
   if(Talk_IsFinished((*(s32*)(p+0x250)),(*(s32*)(p+0x198)))){
     Players_SetAllHoldMode(0);Actor_PlayJingle(p,0x3a);
     Sound_StartBgm(gSoundMgr,0x1000007,1,0);fn_8022B194();
     (*(s32*)(p+0x98))=2;(*(s32*)(p+0x24c))=0;(*(s32*)(p+0x250))=0;(*(s32*)(p+0x254))=0;(*(s32*)(p+0x258))=0;(*(s32*)(p+0x25c))=0;(*(s32*)(p+0x260))=0;
     (*(s32*)(p+0x23c))=120;(*(s32*)(p+0x240))=0;(*(s32*)(p+0x244))=0;
     Actor_GetNearestTargetablePlayerDir(p,&dir2,&dist2,2);
     if(dist2<lbl_8053E4C0){
  u16 a=sykyFacingAngle(-dir2.x,-dir2.y);
  if(a<0x2000 || a>=0xe000)(*(s32*)(p+0x98))=3;
  else if(a>=0x2000 && a<0x6000)(*(s32*)(p+0x98))=1;
  else if(a>=0x6000 && a<=0xa000)(*(s32*)(p+0x98))=2;
  else (*(s32*)(p+0x98))=0;
}
     (*(u8*)(p+0x28c))=1;(*(s32*)(p+0x230))=3;
   }break;
 case 3:{
   spawn.set(*(JGeometry::TVec3<f32>*)(p+0xc));
   (*(f32*)(p+0xc))=lbl_8053E4C8;(*(f32*)(p+0x10))=lbl_8053E4CC;
   box=*(JGeometry::TBox2<f32>*)(p+0x70);box.addPos(*(JGeometry::TVec2<f32>*)(p+0xc));
   Players_RegisterArea(&box,(*(s32*)(p+4)),(*(s32*)(p+0x198)));
   (*(JGeometry::TVec3<f32>*)(p+0xc)).set(spawn);
   for(i=0,count=0;i<4;i++)if(Player_IsEnabled(i) && GetPlayerRoom(i)<8)count=1;
   if(!count){
     u8* mgr=(u8*)GetAreaManager();
     camera=*(JGeometry::TBox2<f32>*)(mgr+0xcc);
     u8* c=*(u8**)((u8*)gGraphicsMgr+0x24);
     if(c[0x7f5]==0){
       c[0x7f4]=1;*(s32*)(c+0x7f8)=5;
       *(f32*)(c+0x808)=camera.i.x;*(f32*)(c+0x80c)=camera.i.y;
       *(f32*)(c+0x810)=camera.f.x;*(f32*)(c+0x814)=camera.f.y;
       c[0x7f6]=0;
     }
     if((*(s32*)(p+0x260))==0){
       sykySavePlayers((SykySavedPlayers*)p);
       (*(s32*)(p+0x260))=1;
     }
   }
   for(i=0,count=0;i<4;i++){
     if(gShotCounts[GetLinkedOrOwnPlayerIndex(i)]>=10)lbl_8053ABB8[i]=1;
     if(lbl_8053ABB8[i]==1 || IsPlayerLinked(i))count++;
   }
   if(count>=4){
     (*(s32*)(p+0x25c))++;
     if((*(s32*)(p+0x25c))>70){
       (*(s32*)(p+0x2ac))=-1;
       if(!fn_801F68E0(GetActorPool()))break;
       for(int i=0;i<4;i++)fn_80230C6C(i);
       Actor_PlayJingle(p,0x3b);Sound_SetBgmTempoMode(gSoundMgr,0);
       (*(s32*)(p+0x98))=2;(*(s32*)(p+0x24c))=0;(*(s32*)(p+0x250))=0;(*(s32*)(p+0x254))=0;(*(s32*)(p+0x258))=0;(*(s32*)(p+0x25c))=0;
       (*(s32*)(p+0x23c))=0;(*(s32*)(p+0x240))=0;(*(s32*)(p+0x244))=0;(*(u8*)(p+0x28c))=0;(*(s32*)(p+0x230))=4;break;
     }
   }
   if((*(s32*)(p+0x258))==0){
     for(i=0,count=0;i<4;i++)if(gShotCounts[i]>=5||IsPlayerLinked(i))count++;
     if(count>=4){Actor_PlayJingle(p,0x3f);Sound_SetBgmTempoMode(gSoundMgr,1);(*(s32*)(p+0x258))=1;}
   }
   if((*(s32*)(p+0x23c))==0){
     if(sykyRand01()<lbl_8053E484){spawn.x=lbl_8053E48C;direction=1;}
     else{spawn.x=lbl_8053E490;direction=0;}
     spawn.y=lbl_8053E4D0;
     sykySpawnTarget(&spawn,1,direction);
     (*(s32*)(p+0x23c))=120;
   }
   if((*(s32*)(p+0x240))==0){
     spawn.x=lbl_8053E48C;spawn.y=lbl_8053E4D4;
     sykySpawnTarget(&spawn,2,1);
     (*(s32*)(p+0x240))=60;(*(s32*)(p+0x250))++;
     if((*(s32*)(p+0x250))>=3){(*(s32*)(p+0x250))=0;(*(s32*)(p+0x240))=(s32)(lbl_8053E4D8*sykyRand01())+90;}
   }
   if((*(s32*)(p+0x244))==0){
     spawn.x=lbl_8053E490;spawn.y=lbl_8053E4DC;
     sykySpawnTarget(&spawn,3,0);
     (*(s32*)(p+0x244))=100;(*(s32*)(p+0x254))++;
     if((*(s32*)(p+0x254))>=3)(*(s32*)(p+0x254))=0;
   }
 }break;
 case 4:
   (*(s32*)(p+0x24c))++;
   if((*(s32*)(p+0x24c))>50){
     (*(s32*)(p+0x24c))=51;
     if((*(s32*)(p+0x2ac))<0){for(int i=0;i<4;i++)if(!fn_8022F478(i)){(*(s32*)(p+0x2ac))=i;break;}}
     PlayerMgr_OfferInteraction((*(s32*)(p+0x2ac)),GetPlayerRoom((*(s32*)(p+0x2ac))),(*(s32*)(p+0x198)),0,0);
     if((*(s32*)(p+0x2ac))==Talk_GetRequestingPlayer((*(s32*)(p+0x198)))){
       s32 player=(*(s32*)(p+0x2ac));s32 handle=(*(s32*)(p+0x198));s32 room=(*(s32*)(p+4));copy4=marker;
       Msg_OpenMessage(player,0x337,handle,room,&copy4,2);(*(s32*)(p+0x230))=5;
     }
   }break;
 case 5:
   PlayerMgr_OfferInteraction((*(s32*)(p+0x2ac)),GetPlayerRoom((*(s32*)(p+0x2ac))),(*(s32*)(p+0x198)),0,0);
   if(Talk_PollMessageDone((*(s32*)(p+0x2ac))) && Talk_TryEndInteraction((*(s32*)(p+0x2ac)),(*(s32*)(p+0x198)))){
     fn_801F6884(GetActorPool());
     sykyRestorePlayers((SykySavedPlayers*)p);
     fn_80138B7C(gGameContext);((Actor*)p)->v10(0xff,1);fn_8022B17C();(*(s32*)(p+0x230))=6;
   }break;
 case 6:{
   Players_OfferInteractionInArea(&box,(*(s32*)(p+4)),(*(s32*)(p+0x198)),1,0);
   (*(s32*)(p+0x250))=Talk_GetRequestingPlayer((*(s32*)(p+0x198)));
   if((*(s32*)(p+0x250))<0 || !fn_802300EC((*(s32*)(p+0x250))))break;
   s32 handle=(*(s32*)(p+0x198));s32 room=(*(s32*)(p+4));copy6=marker;
   if(!Msg_OpenMessage((*(s32*)(p+0x250)),0x338,handle,room,&copy6,0))break;
   Actor_GetNearestTargetablePlayerDir(p,&dir6,&dist6,(*(s32*)(p+0x250))+1);
   if(dist6<lbl_8053E4C0){
  u16 a=sykyFacingAngle(-dir6.x,-dir6.y);
  if(a<0x2000 || a>=0xe000)(*(s32*)(p+0x98))=3;
  else if(a>=0x2000 && a<0x6000)(*(s32*)(p+0x98))=1;
  else if(a>=0x6000 && a<=0xa000)(*(s32*)(p+0x98))=2;
  else (*(s32*)(p+0x98))=0;
}
   (*(s32*)(p+0x230))=7;
 }break;
 case 7:
   Players_OfferInteractionInArea(&box,(*(s32*)(p+4)),(*(s32*)(p+0x198)),1,0);
   if(Talk_IsFinished((*(s32*)(p+0x250)),(*(s32*)(p+0x198)))){(*(s32*)(p+0x98))=2;(*(s32*)(p+0x230))=6;}break;
 case 8:
   Players_OfferInteractionInArea(&box,(*(s32*)(p+4)),(*(s32*)(p+0x198)),1,0);
   if(Talk_IsFinished((*(s32*)(p+0x250)),(*(s32*)(p+0x198))))(*(s32*)(p+0x230))=0;break;
 }
 for(int i=0;i<4;i++)if(((s32*)(p+0x238))[i]>0)((s32*)(p+0x238))[i]--;
 if((*(s32*)(p+0x238))==0){
   (*(s32*)(p+0x264))=lbl_804A2B08[(*(s32*)(p+0x248))];(*(s32*)(p+0x238))=15;(*(s32*)(p+0x248))++;(*(s32*)(p+0x248))&=3;
 }
}
#pragma opt_common_subs reset
extern "C" void __dt__5ActorFv(void* this_, s16 freeFlag);
extern "C" void __dl__FPv(void* p);
extern "C" void fn_8022B17C(void);
extern "C" void fn_80138B7C(void* p);
extern "C" void Sound_SetBgmTempoMode(void* p, s32 x);
extern "C" u8 IsPlayerLinked(s32 i);
extern "C" void fn_802372F8(s32 i, s32 a, s32 b);
extern void* lbl_804A2B18[];
extern void* gGameContext;
extern "C" void* fn_801A024C(u8* this_, s16 freeFlag) {
    s32 i;
    u8* cur;
    if (this_ != 0) {
        *(void**)this_ = lbl_804A2B18;
        if (*(s32*)(this_ + 0x268) == 0) {
            s32 state = *(s32*)(this_ + 0x230);
            if (state == 3 || state == 4) {
                fn_8022B17C();
                if (*(s32*)((u8*)gGameContext + 0x4c) != 9) {
                    fn_80138B7C(gGameContext);
                    Sound_SetBgmTempoMode(gSoundMgr, 0);
                }
                for (i = 0, cur = this_; i < 4; i++, cur += 4) {
                    if (IsPlayerLinked(i) == 0) {
                        fn_802372F8(i, *(s32*)(cur + 0x26c), *(s32*)(cur + 0x27c));
                    }
                }
            }
        }
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

extern const f32 lbl_8053E4E0;
extern const f32 lbl_8053E4B4;
extern const f32 lbl_8053E4E4;
extern const f32 lbl_8053E47C;
extern const f32 lbl_8053E4E8;
extern "C" void fn_801A033C(u8* p) {
    *(f32*)(p + 0x60) = lbl_8053E4E0;
    *(f32*)(p + 0x64) = lbl_8053E4E0;
    *(f32*)(p + 0x68) = lbl_8053E4B4;
    *(f32*)(p + 0x6c) = lbl_8053E4B4;
    *(f32*)(p + 0x80) = lbl_8053E4E0;
    *(f32*)(p + 0x84) = lbl_8053E4E0;
    *(f32*)(p + 0x88) = lbl_8053E4B4;
    *(f32*)(p + 0x8c) = lbl_8053E4B4;
    *(f32*)(p + 0x70) = lbl_8053E4E4;
    *(f32*)(p + 0x74) = lbl_8053E4E4;
    *(f32*)(p + 0x78) = lbl_8053E47C;
    *(f32*)(p + 0x7c) = lbl_8053E47C;
    *(s32*)(p + 0x248) = 0;
    *(s32*)(p + 0x24c) = 0;
    *(s32*)(p + 0x250) = 0;
    *(s32*)(p + 0x254) = 0;
    *(s32*)(p + 0x258) = 0;
    *(s32*)(p + 0x25c) = 0;
    *(s32*)(p + 0x260) = 0;
    *(s32*)(p + 0x238) = 0;
    *(s32*)(p + 0x23c) = 0;
    *(s32*)(p + 0x240) = 0;
    *(s32*)(p + 0x244) = 0;
    *(s32*)(p + 0x98) = 2;
    *(s32*)(p + 0x264) = 0;
    *(f32*)(p + 0x290) = lbl_8053E460;
    *(f32*)(p + 0x294) = lbl_8053E464;
    *(f32*)(p + 0x298) = lbl_8053E4E8;
    p[0x28c] = 0;
    *(f32*)(p + 0x2a8) = lbl_8053E464;
    *(f32*)(p + 0x2a4) = lbl_8053E464;
    *(f32*)(p + 0x2a0) = lbl_8053E464;
    *(f32*)(p + 0x44) = lbl_8053E464;
    *(f32*)(p + 0x40) = lbl_8053E464;
    *(f32*)(p + 0x3c) = lbl_8053E464;
    *(f32*)(p + 0x29c) = *(f32*)(p + 0x10);
    *(s32*)(p + 0x268) = *(u32*)(p + 0x90) & 0xf;
    switch (*(s32*)(p + 0x268)) {
    case 0:
        lbl_8053ABB8[0] = 0;
        gShotCounts[0] = 0;
        lbl_8053ABB8[1] = 0;
        gShotCounts[1] = 0;
        lbl_8053ABB8[2] = 0;
        gShotCounts[2] = 0;
        lbl_8053ABB8[3] = 0;
        gShotCounts[3] = 0;
        *(s32*)(p + 0xb0) = 0xa040004;
        if (((SykyVT*)p)->v11()) {
            *(s32*)(p + 0x230) = 6;
        } else {
            *(s32*)(p + 0x230) = 0;
        }
        break;
    case 1:
    case 2:
        *(s32*)(p + 0x230) = 9;
        break;
    case 3:
        *(s32*)(p + 0x108) = 10000;
        *(s32*)(p + 0xb0) = 0xf;
        *(s32*)(p + 0x230) = 0xe;
        break;
    case 4:
        *(s32*)(p + 0x230) = 0xb;
        break;
    }
}

#include "JSystem/JAudio/JASFakeMatchFSA.h"


