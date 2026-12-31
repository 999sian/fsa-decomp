// Functions imported from EverydaySimpleDev/FSA-Decomp (CC0).
// TU 801AE9C4-801AFB38 (OKAM). Remaining functions are not yet decompiled.
#include "Game/RegionalOffsets.h"
#include "types.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JGeometry/Box.h"

// from src/Game/fn_801AE9C4_dtor.cpp
extern "C" void __dt__5ActorFv(void* this_, int flag);
extern "C" void __dl__FPv(void* this_);
extern void* lbl_804A3448[];

extern "C" void* fn_801AE9C4(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        *(void**)this_ = lbl_804A3448;
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

// OKAM: change animation state
extern "C" void fn_801AF7D0(char* this_, s32 state) {
    s32 cur = *(s32*)(this_ + 0x258);
    if (cur == state) {
        return;
    }
    if ((cur == 2 && state == 1) || (cur == 6 && state == 5)) {
        return;
    }
    *(s32*)(this_ + 0x258) = state;
    *(u8*)(this_ + 0x25c) = 0;
    *(s32*)(this_ + 0x234) = 0;
    *(s32*)(this_ + 0x240) = 0;
    switch (*(s32*)(this_ + 0x258)) {
    case 0:
        *(s32*)(this_ + 0x254) = 0;
        break;
    case 1:
        *(s32*)(this_ + 0x254) = 4;
        if (*(f32*)(this_ + 0x260) > 0.0f) {
            *(f32*)(this_ + 0x278) = 16.0f;
        } else {
            *(f32*)(this_ + 0x278) = -16.0f;
        }
        break;
    case 2:
        *(f32*)(this_ + 0x280) = 0.0f;
        *(f32*)(this_ + 0x27c) = 0.0f;
        *(f32*)(this_ + 0x278) = 0.0f;
        *(s32*)(this_ + 0x254) = 0x18;
        break;
    case 3:
        *(s32*)(this_ + 0x254) = 8;
        break;
    case 4:
        *(s32*)(this_ + 0x254) = 0xc;
        break;
    case 5:
        *(s32*)(this_ + 0x254) = 0x10;
        if (*(f32*)(this_ + 0x264) > 0.0f) {
            *(f32*)(this_ + 0x27c) = 16.0f;
        } else {
            *(f32*)(this_ + 0x27c) = -16.0f;
        }
        break;
    case 6:
        *(f32*)(this_ + 0x280) = 0.0f;
        *(f32*)(this_ + 0x27c) = 0.0f;
        *(f32*)(this_ + 0x278) = 0.0f;
        *(s32*)(this_ + 0x254) = 0x1b;
        break;
    case 7:
        *(s32*)(this_ + 0x254) = 0x14;
        break;
    }
    *(s32*)(this_ + 0x24c) = *(s32*)(this_ + 0x254);
    *(s32*)(this_ + 0x24c) = *(s32*)(this_ + 0x24c) + *(s32*)(this_ + 0x240);
}

// OKAM: advance animation frame
extern "C" void fn_801AF678(char* this_) {
    if (*(s32*)(this_ + 0x234) != 0) {
        return;
    }
    *(s32*)(this_ + 0x24c) = *(s32*)(this_ + 0x254);
    *(s32*)(this_ + 0x24c) = *(s32*)(this_ + 0x24c) + *(s32*)(this_ + 0x240);
    *(s32*)(this_ + 0x234) = 5;
    switch (*(s32*)(this_ + 0x258)) {
    case 0:
    case 2:
    case 4:
    case 6:
        (*(s32*)(this_ + 0x240))++;
        *(s32*)(this_ + 0x240) &= 3;
        break;
    case 1:
        (*(s32*)(this_ + 0x240))++;
        *(s32*)(this_ + 0x240) &= 3;
        if (*(s32*)(this_ + 0x240) == 0) {
            fn_801AF7D0(this_, 2);
            *(u8*)(this_ + 0x25c) = 1;
        }
        break;
    case 3:
        (*(s32*)(this_ + 0x240))++;
        if (*(s32*)(this_ + 0x240) > 2) {
            fn_801AF7D0(this_, 0);
            *(u8*)(this_ + 0x25c) = 1;
        }
        break;
    case 5:
        (*(s32*)(this_ + 0x240))++;
        *(s32*)(this_ + 0x240) &= 3;
        if (*(s32*)(this_ + 0x240) == 0) {
            fn_801AF7D0(this_, 6);
            *(u8*)(this_ + 0x25c) = 1;
        }
        break;
    case 7:
        (*(s32*)(this_ + 0x240))++;
        if (*(s32*)(this_ + 0x240) > 2) {
            fn_801AF7D0(this_, 4);
            *(u8*)(this_ + 0x25c) = 1;
        }
        break;
    }
}

extern void* gGameContext;
extern "C" s32 Game_CountActivePlayers(void* game);
extern "C" void* GetActorPool(void);
extern "C" s32 Actor_CreateByID(void* mgr, u32 id, u32 arg, void* pos, u32 arg2, s32 a, s32 b);
extern u32 lbl_804A33B8[];
extern u32 lbl_804A33C4[];

// OKAM init (vtable slot 1). In multiplayer with a variant > 2 it spawns a
// replacement actor (OKTA / PEAC / STAL table) instead.
extern "C" void fn_801AF05C(char* this_) {
    *(f32*)(this_ + 0x60) = -8.0f;
    *(f32*)(this_ + 0x64) = -8.0f;
    *(f32*)(this_ + 0x68) = 8.0f;
    *(f32*)(this_ + 0x6c) = 8.0f;
    *(f32*)(this_ + 0x80) = -8.0f;
    *(f32*)(this_ + 0x84) = -8.0f;
    *(f32*)(this_ + 0x88) = 8.0f;
    *(f32*)(this_ + 0x8c) = 8.0f;
    *(s32*)(this_ + 0x240) = 0;
    *(s32*)(this_ + 0x244) = 0;
    *(s32*)(this_ + 0x248) = 0;
    *(s32*)(this_ + 0x234) = 0;
    *(s32*)(this_ + 0x238) = 0;
    *(s32*)(this_ + 0x23c) = 0;
    if (Game_CountActivePlayers(gGameContext) <= 1) {
        s32 i = (*(u32*)(this_ + 0x90) >> 8) & 0xf;
        if (i > 2) {
            i = 0;
        }
        u32 id;
        u32 arg;
        arg = lbl_804A33C4[i];
        id = lbl_804A33B8[i];
        if (Actor_CreateByID(GetActorPool(), id, *(u32*)(this_ + 4), this_ + 0xc, arg, -1, -1) >= 0) {
            *(u8*)(this_ + 0x11c) = 0;
        }
        return;
    }
    *(f32*)(this_ + 0x274) = 0.0f;
    *(f32*)(this_ + 0x270) = 0.0f;
    *(f32*)(this_ + 0x26c) = 0.0f;
    *(f32*)(this_ + 0x280) = 0.0f;
    *(f32*)(this_ + 0x27c) = 0.0f;
    *(f32*)(this_ + 0x278) = 0.0f;
    *(s32*)(this_ + 0x254) = 0;
    *(s32*)(this_ + 0x258) = -1;
    *(u8*)(this_ + 0x25c) = 0;
    *(u32*)(this_ + 0x250) = *(u32*)(this_ + 0x90) & 1;
    if (*(s32*)(this_ + 0x250) == 0) {
        *(s32*)(this_ + 0x98) = 0;
        fn_801AF7D0(this_, 0);
    } else {
        *(s32*)(this_ + 0x98) = 2;
        fn_801AF7D0(this_, 4);
    }
    *(f32*)(this_ + 0x268) = 0.0f;
    *(f32*)(this_ + 0x264) = 0.0f;
    *(f32*)(this_ + 0x260) = 0.0f;
    *(f32*)(this_ + 0x44) = 0.0f;
    *(f32*)(this_ + 0x40) = 0.0f;
    *(f32*)(this_ + 0x3c) = 0.0f;
    *(u32*)(this_ + 0xb0) = 0xa042004;
    *(s32*)(this_ + 0x230) = 0;
}

#include "Game/Okam.h"

struct OkamBox {
    u32 w[4];
};

static inline void okamSetBoxD(char* this_, f32 l, f32 t, f32 r, f32 b) {
    *(f32*)(this_ + 0x60) = l;
    *(f32*)(this_ + 0x64) = t;
    *(f32*)(this_ + 0x68) = r;
    *(f32*)(this_ + 0x6c) = b;
}

extern "C" s32 Actor_FindOverlappingPlayer(char* this_, s32 a, s32 b, s32 c, s32 d);
extern "C" void Actor_HitOverlappingPlayers(char* this_, s32 a, s32 b, s32 c);
extern "C" void Actor_FindNearestPlayer(char* this_, s32 handle, s32 a, s32* out, s32 b, s32 c, s32 d, s32 e);
extern "C" u8 fn_801F305C(char* this_);
extern "C" u8 Actor_ResolveTerrainCollision(char* this_, s32 a, s32 b);
extern "C" u8 fn_80237948(s32 idx, f32* pos);
extern "C" void SpawnParticleEffect(s32 handle, void* pos, f32 scale, s32 id, s32 a, s32 b, s32 c, s32 d, s32 e);
extern "C" void Actor_PlaySound(char* this_, s32 a, s32 b);
// Set the state-dependent hitbox, resolve contact, and play effects for confirmed hits.
extern "C" void fn_801AF1EC(char* okam) {
    s32 contactQuadrant = -1;
    s32 contactPlayer = -1;
    s32 playerIndex;
    f32 hitCenter[2];
    s32 collisionState;

    for (playerIndex = 0; playerIndex < 4; playerIndex++) {
        if (contactPlayer < 0) {
            contactPlayer = Actor_FindOverlappingPlayer(okam, 0, 0, 1, playerIndex);
        }
    }
    collisionState = ((OkamCollisionStateFields*)okam)->state;
    switch (collisionState) {
    case OKAM_HORIZONTAL_REST:
    case OKAM_VERTICAL_REST:
        if (collisionState == OKAM_HORIZONTAL_REST) {
            okamSetBoxD(okam, -16.0f + ((OkamCollisionStateFields*)okam)->offsetX, -7.0f + ((OkamCollisionStateFields*)okam)->offsetY,
                        16.0f + ((OkamCollisionStateFields*)okam)->offsetX, 7.0f + ((OkamCollisionStateFields*)okam)->offsetY);
        } else {
            okamSetBoxD(okam, -7.0f + ((OkamCollisionStateFields*)okam)->offsetX, -18.0f + ((OkamCollisionStateFields*)okam)->offsetY,
                        7.0f + ((OkamCollisionStateFields*)okam)->offsetX, 18.0f + ((OkamCollisionStateFields*)okam)->offsetY);
        }
        *(OkamBox*)(okam + 0x80) = *(OkamBox*)(okam + 0x60);
        Actor_HitOverlappingPlayers(okam, -100, -1, 1);
        break;
    case OKAM_HORIZONTAL_CONTACT_CHECK:
        okamSetBoxD(okam, -6.0f + ((OkamCollisionStateFields*)okam)->offsetX, -6.0f + ((OkamCollisionStateFields*)okam)->offsetY,
                    6.0f + ((OkamCollisionStateFields*)okam)->offsetX, 6.0f + ((OkamCollisionStateFields*)okam)->offsetY);
        if (contactPlayer >= 0) {
            Actor_FindNearestPlayer(okam, *(s32*)(okam + 0x198), 0, &contactQuadrant, 0, 0, contactPlayer, 2);
            if (contactQuadrant >= 0 && (contactQuadrant & 2) && fn_801F305C(okam)) {
                Actor_ResolveTerrainCollision(okam, 0, 0);
                return;
            }
        }
        // Fall through to the extended hitbox when the contact check does not move OKAM.
    case OKAM_HORIZONTAL_EXTENDED:
        okamSetBoxD(okam, -28.0f + ((OkamCollisionStateFields*)okam)->offsetX, -7.0f + ((OkamCollisionStateFields*)okam)->offsetY,
                    28.0f + ((OkamCollisionStateFields*)okam)->offsetX, 7.0f + ((OkamCollisionStateFields*)okam)->offsetY);
        *(OkamBox*)(okam + 0x80) = *(OkamBox*)(okam + 0x60);
        Actor_HitOverlappingPlayers(okam, -100, -1, 1);
        break;
    case OKAM_VERTICAL_CONTACT_CHECK:
        okamSetBoxD(okam, -6.0f + ((OkamCollisionStateFields*)okam)->offsetX, -6.0f + ((OkamCollisionStateFields*)okam)->offsetY,
                    6.0f + ((OkamCollisionStateFields*)okam)->offsetX, 6.0f + ((OkamCollisionStateFields*)okam)->offsetY);
        if (contactPlayer >= 0) {
            Actor_FindNearestPlayer(okam, *(s32*)(okam + 0x198), 0, &contactQuadrant, 0, 0, contactPlayer, 2);
            if (contactQuadrant >= 0 && !(contactQuadrant & 2) && fn_801F305C(okam)) {
                Actor_ResolveTerrainCollision(okam, 0, 0);
                return;
            }
        }
        // Fall through to the extended hitbox.
    case OKAM_VERTICAL_EXTENDED:
        okamSetBoxD(okam, -7.0f + ((OkamCollisionStateFields*)okam)->offsetX, -28.0f + ((OkamCollisionStateFields*)okam)->offsetY,
                    7.0f + ((OkamCollisionStateFields*)okam)->offsetX, 28.0f + ((OkamCollisionStateFields*)okam)->offsetY);
        *(OkamBox*)(okam + 0x80) = *(OkamBox*)(okam + 0x60);
        Actor_HitOverlappingPlayers(okam, -100, -1, 1);
        break;
    }

    f32 left = *(f32*)(okam + 0x60);
    f32 top = *(f32*)(okam + 0x64);
    f32 right = *(f32*)(okam + 0x68);
    f32 bottom = *(f32*)(okam + 0x6c);
    f32 actorX = *(f32*)(okam + 0xc);
    f32 actorY = *(f32*)(okam + 0x10);
    for (playerIndex = 0; playerIndex < 4; playerIndex++) {
        s32 hitPlayer = Actor_FindOverlappingPlayer(okam, 0, 0, 0, playerIndex);
        if (hitPlayer >= 0) {
            left += actorX;
            right += actorX;
            top += actorY;
            bottom += actorY;
            hitCenter[0] = 0.5f * (left - right) + right;
            hitCenter[1] = 0.5f * (top - bottom) + bottom;
            if (fn_80237948(hitPlayer, hitCenter)) {
                SpawnParticleEffect(*(s32*)(okam + 0x4), okam + 0xc, 1.0f, 0x117, 0, 1, 0, 0, 1);
                SpawnParticleEffect(*(s32*)(okam + 0x4), okam + 0xc, 1.0f, 0x118, 0, 1, 0, 0, 1);
                Actor_PlaySound(okam, 0x400d1, 0);
            }
        }
    }
}
#pragma opt_common_subs reset
static inline double okamAbs(double x) { return __fabs(x); }

struct OkamDrawParam {
    OkamDrawParam() : m40(-1), m44(-1) {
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

struct OkamResMgr {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void* getRes(u32 type, const char* name);
};

struct OkamGame {
    u8 pad0[GAME_UI_ARCHIVE];
    OkamResMgr* mRes;
};

extern const char* lbl_804A33D0[];
extern "C" void Actor_DrawTexture(void* self, void* tex, f32 sx, f32 sy, f32 z, OkamDrawParam* prm, s32 a);

extern "C" void fn_801AEA24(u8* self) {
    OkamDrawParam prm;
    prm.reset();
    void* tex = ((OkamGame*)gGameContext)->mRes->getRes('TIMG', lbl_804A33D0[*(s32*)(self + 0x24c)]);
    Actor_DrawTexture(self, tex, *(f32*)(self + 0x26c), *(f32*)(self + 0x270), 0.0f, &prm, -1);
}

extern "C" s32 fn_801F3D94(char* this_, s32 a);
extern "C" void ApproachClamped(f32* v, f32 target, f32 step, f32 limit);
extern "C" u8 Player_IsEnabled(s32 i);
extern "C" s32 GetPlayerRoom(s32 i);
extern "C" u8 fn_80235580(s32 i);
extern "C" u8 fn_8022F478(s32 i);
extern "C" u8 Players_GetField_0x454(s32 i);
extern "C" u8 Player_IsGrabbed(s32 i);
extern "C" f32* GetPlayerPosition(s32 i);
extern "C" u8 Actor_SweepTerrainCollision(char* this_, s32 room, f32* pos, f32* other, f32* box, f32* a, f32* b, s32 c);
// Move Okam, check for nearby players, and advance its attack and recovery states.
extern "C" void fn_801AEB8C(char* okam) {
    f32 lastClearPosition[3];
    f32 collisionOffset[3];
    s32 room;
    s32 playerIndex;

    if (fn_801F3D94(okam, 1)) {
        Actor_ResolveTerrainCollision(okam, 0, 0);
        return;
    }
    ApproachClamped((f32*)(okam + 0x3c), *(f32*)(okam + 0x260), 0.3f, 1.0f);
    ApproachClamped((f32*)(okam + 0x40), *(f32*)(okam + 0x264), 0.3f, 1.0f);
    ApproachClamped((f32*)(okam + 0x26c), *(f32*)(okam + 0x278), 0.5f, 1.0f);
    ApproachClamped((f32*)(okam + 0x270), *(f32*)(okam + 0x27c), 0.5f, 1.0f);
    *(JGeometry::TVec3f*)(okam + 0xc) += *(JGeometry::TVec3f*)(okam + 0x3c);
    fn_801AF1EC(okam);
    u8 hitWall = Actor_ResolveTerrainCollision(okam, 0, 0);
    switch (*(s32*)(okam + 0x230)) {
    case 0:
        *(s32*)(okam + 0x244) = -1;
        *(f32*)(okam + 0x268) = 0.0f;
        *(f32*)(okam + 0x264) = 0.0f;
        *(f32*)(okam + 0x260) = 0.0f;
        *(f32*)(okam + 0x44) = 0.0f;
        *(f32*)(okam + 0x40) = 0.0f;
        *(f32*)(okam + 0x3c) = 0.0f;
        *(s32*)(okam + 0x238) = 0;
        *(s32*)(okam + 0x230) = 1;
    case 1:
        if (hitWall) {
            if (*(s32*)(okam + 0x244) != 0 && *(s32*)(okam + 0x258) != 0 && *(s32*)(okam + 0x258) != 4) {
                *(s32*)(okam + 0x230) = 2;
            }
            *(f32*)(okam + 0x260) *= -1.0f;
            *(f32*)(okam + 0x264) *= -1.0f;
            *(f32*)(okam + 0x3c) *= -1.0f;
            *(f32*)(okam + 0x40) *= -1.0f;
            break;
        }
        for (playerIndex = 0; playerIndex < 4; playerIndex++) {
            if (Player_IsEnabled(playerIndex)) {
                room = *(s32*)(okam + 4);
                if (room == GetPlayerRoom(playerIndex) && !fn_80235580(playerIndex) && !fn_8022F478(playerIndex) && !Players_GetField_0x454(playerIndex) && !Player_IsGrabbed(playerIndex)) {
                    f32 distanceX = okamAbs(*(f32*)(okam + 0xc) - GetPlayerPosition(playerIndex)[0]);
                    f32 distanceY = okamAbs(*(f32*)(okam + 0x10) - GetPlayerPosition(playerIndex)[1]);
                    s32 vertical = *(u32*)(okam + 0x98) & 2;
                    if (((!vertical && distanceY < 16.0f) || (vertical && distanceX < 16.0f)) &&
                        !Actor_SweepTerrainCollision(okam, *(s32*)(okam + 4), (f32*)(okam + 0xc), GetPlayerPosition(playerIndex), (f32*)(okam + 0x70), lastClearPosition, collisionOffset, 0) &&
                        (*(s32*)(okam + 0x244) < 0 || *(s32*)(okam + 0x244) == playerIndex)) {
                        if (*(s32*)(okam + 0x238) == 0) {
                            *(s32*)(okam + 0x244) = playerIndex;
                            Actor_PlaySound(okam, 0x400d3, 0);
                            if (*(s32*)(okam + 0x250) == 0) {
                                if (GetPlayerPosition(playerIndex)[0] > *(f32*)(okam + 0xc)) {
                                    *(f32*)(okam + 0x260) = 0.7f;
                                } else {
                                    *(f32*)(okam + 0x260) = -0.7f;
                                }
                            } else {
                                if (GetPlayerPosition(playerIndex)[1] > *(f32*)(okam + 0x10)) {
                                    *(f32*)(okam + 0x264) = 0.7f;
                                } else {
                                    *(f32*)(okam + 0x264) = -0.7f;
                                }
                            }
                            if (*(s32*)(okam + 0x250) == 0) {
                                fn_801AF7D0(okam, 1);
                            } else {
                                fn_801AF7D0(okam, 5);
                            }
                            u32* seed = (u32*)((char*)gGameContext + GAME_RNG_SEED);
                            *seed = *seed * 0x19660d + 0x3c6ef35f;
                            union { f32 f; u32 u; } randomBits;
                            randomBits.u = (*seed >> 9) | 0x3f800000;
                            *(s32*)(okam + 0x238) = (s32)(50.0f * (randomBits.f - 1.0f)) + 0x32;
                        }
                        break;
                    }
                }
            }
            if (*(s32*)(okam + 0x244) == playerIndex) {
                if (*(s32*)(okam + 0x258) == 0 || *(s32*)(okam + 0x258) == 4) {
                    *(s32*)(okam + 0x230) = 0;
                } else {
                    *(s32*)(okam + 0x230) = 2;
                }
                break;
            }
        }
        break;
    case 2:
        if (*(s32*)(okam + 0x250) == 0) {
            fn_801AF7D0(okam, 3);
        } else {
            fn_801AF7D0(okam, 7);
        }
        *(f32*)(okam + 0x268) = 0.0f;
        *(f32*)(okam + 0x264) = 0.0f;
        *(f32*)(okam + 0x260) = 0.0f;
        *(f32*)(okam + 0x44) = 0.0f;
        *(f32*)(okam + 0x40) = 0.0f;
        *(f32*)(okam + 0x3c) = 0.0f;
        *(s32*)(okam + 0x230) = 3;
    case 3:
        if (*(u8*)(okam + 0x25c) == 1) {
            *(s32*)(okam + 0x230) = 0;
        }
        break;
    }
    fn_801AF678(okam);
    char* timerCursor = okam;
    for (s32 timerIndex = 0; timerIndex < 3; timerIndex++) {
        if (*(s32*)(timerCursor + 0x234) > 0) {
            *(s32*)(timerCursor + 0x234) = *(s32*)(timerCursor + 0x234) - 1;
        }
        timerCursor += 4;
    }
}

// The compiler generates __sinit_okam_cpp to initialize the nine shared JAS pools and register their destructors.
#include "JSystem/JAudio/JASFakeMatchFSA.h"
