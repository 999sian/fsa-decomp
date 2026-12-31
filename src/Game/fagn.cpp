// Functions imported from EverydaySimpleDev/FSA-Decomp (CC0).
// TU 80184040-80184D64 (FAGN).
#pragma auto_inline off
#include "Game/RegionalOffsets.h"
#include "types.h"
#include "JSystem/JGeometry/Vec.h"

// from src/Game/fn_80184040_dtor.cpp
extern "C" void __dt__5ActorFv(void* this_, int flag);
extern "C" void __dl__FPv(void* this_);
extern "C" {
void* fn_80184040(void* this_, s16 freeFlag);
void fn_801840A0(char* this_);
void fn_801840E0(char* this_);
void fn_80184A14(void* this_);
void fn_80184A50(char* this_);
void v02__5ActorFv();
void v05__5ActorFv();
void v07__5ActorFv();
void v08__5ActorFv();
void v09__5ActorFv();
void v10__5ActorFUlUl();
void v11__5ActorFv();
void v12__5ActorFv();
void v13__5ActorFv();
void v14__5ActorFv();
void v15__5ActorFv();
void v16__5ActorFv();
void v17__5ActorFiPf();
void v18__5ActorFiPf();
}

s32 lbl_804A1808[] = {
    0, 1, 0, 2,
    3, 4, 3, 5,
    6, 7, 8, 7,
    10, 9, 11, 9,
};
s32 lbl_804A1848[] = {
    4, 9, 4, 9,
    4, 9, 4, 9,
    9, 4, 9, 4,
    9, 4, 9, 4,
};

void* lbl_804A1888[] = {
    0,
    0,
    (void*)fn_80184040,
    (void*)fn_80184A50,
    (void*)v02__5ActorFv,
    (void*)fn_801840E0,
    (void*)fn_80184A14,
    (void*)v05__5ActorFv,
    (void*)fn_801840A0,
    (void*)v07__5ActorFv,
    (void*)v08__5ActorFv,
    (void*)v09__5ActorFv,
    (void*)v10__5ActorFUlUl,
    (void*)v11__5ActorFv,
    (void*)v12__5ActorFv,
    (void*)v13__5ActorFv,
    (void*)v14__5ActorFv,
    (void*)v15__5ActorFv,
    (void*)v16__5ActorFv,
    (void*)v17__5ActorFiPf,
    (void*)v18__5ActorFiPf,
};

extern "C" void* fn_80184040(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        *(void**)this_ = lbl_804A1888;
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

// from src/Game/fn_80184A14.cpp
extern "C" void* fn_80212AC0(void);
extern "C" void fn_80212AF0(void* registry, void* posPtr);
extern "C" void v04__5ActorFv(void* this_);

// fn_80184A14(this) - sibling of fn_8018316C (see that file's banner
// and project_fsa_80212af0_callers_closed.md) - a third class's
// vtable-slot-0x18 override doing the identical "repel from RUSA
// zones, then chain to the generic slot-0x18 default" pattern.

extern "C" void Actor_DrawSprite(void* actor, const char* file, s32 idx, f32 sx, f32 sy, s32 a, s32 b);

// FAGN draw (vtable slot 6)
extern "C" void fn_801840A0(char* this_) {
    Actor_DrawSprite(this_, "enemy_gc_sob.bin", *(s32*)(this_ + 0x24c) + 0x145, 1.0f, 1.0f, 0, 7);
}

struct FagnRandom {
    u32 seed;
    f32 get_ufloat_1() {
        union { f32 f; u32 s; } out;
        seed = seed * 0x19660d + 0x3c6ef35f;
        out.s = (seed >> 9) | 0x3f800000;
        return out.f - 1.0f;
    }
};
struct FagnGame { u8 pad[GAME_RNG_SEED]; FagnRandom rnd; };
extern FagnGame* gGameContext;

extern "C" s32 fn_801F3D94(void* self, s32 a);
extern "C" u8 fn_801F305C(void* self);
extern "C" u8 Actor_ResolveTerrainCollision(void* self, void* a, u8 b);
extern "C" void ApproachClamped(f32* v, f32 target, f32 rate, f32 step);
extern "C" u8 Actor_HitOverlappingPlayers(void* self, s32 a, s32 holder, s32 b);
extern "C" void Actor_FindNearestPlayer(void* self, s32 room, s16* ang, s32* dir, f32* dist, s32* player, s32 b, s32 c);
struct FagnPoint { f32 x, y; };
extern "C" u16 Map_GetTerrainAtPosition(FagnPoint* pos, s32 room);
extern "C" JGeometry::TVec3f* GetPlayerPosition(s32 idx);
extern "C" u8 Actor_SweepTerrainCollision(void* self, s32 room, void* pos, void* target, void* box, s32 a, s32 b, s32 c);
extern "C" void Actor_PlaySound(void* self, u32 se, s32 b);

static inline void fagnFall(char* this_) {
    *(s32*)(this_ + 0xbc) = 2;
    if (*(f32*)(this_ + 0x14) > 0.0f) {
        *(f32*)(this_ + 0x44) -= 1.0f;
    } else {
        *(f32*)(this_ + 0x14) = 0.0f;
        *(f32*)(this_ + 0x44) = 0.0f;
    }
    Actor_ResolveTerrainCollision(this_, 0, 0);
}

static inline void fagnSetDir(char* this_, f32 a, f32 b) {
    switch (*(s32*)(this_ + 0x98)) {
    case 0:
        *(f32*)(this_ + 0x258) = a;
        *(f32*)(this_ + 0x25c) = 0.0f;
        *(f32*)(this_ + 0x260) = 0.0f;
        break;
    case 1:
        *(f32*)(this_ + 0x258) = b;
        *(f32*)(this_ + 0x25c) = 0.0f;
        *(f32*)(this_ + 0x260) = 0.0f;
        break;
    case 2:
        *(f32*)(this_ + 0x258) = 0.0f;
        *(f32*)(this_ + 0x25c) = a;
        *(f32*)(this_ + 0x260) = 0.0f;
        break;
    case 3:
        *(f32*)(this_ + 0x258) = 0.0f;
        *(f32*)(this_ + 0x25c) = b;
        *(f32*)(this_ + 0x260) = 0.0f;
        break;
    }
}

static inline f32 fagnAbs(f32 x) { return __fabs(x); }

// FAGN update (vtable slot 3).
extern "C" void fn_801840E0(char* this_) {
    f32 px, py, bx0, by0, bx1, by1;
    bx0 = *(f32*)(this_ + 0x80);
    by0 = *(f32*)(this_ + 0x84);
    bx1 = *(f32*)(this_ + 0x88);
    by1 = *(f32*)(this_ + 0x8c);
    py = *(f32*)(this_ + 0x10);
    px = *(f32*)(this_ + 0xc);
    s16 ang = 0;
    f32 dist = 0.0f;
    s32 player = -1;
    s32 dir = -1;
    if (fn_801F3D94(this_, 1) != 0) {
        fagnFall(this_);
        return;
    }
    if (fn_801F305C(this_)) {
        fagnFall(this_);
        return;
    }
    ApproachClamped((f32*)(this_ + 0x3c), *(f32*)(this_ + 0x258), 0.1f, *(f32*)(this_ + 0x250));
    ApproachClamped((f32*)(this_ + 0x40), *(f32*)(this_ + 0x25c), 0.1f, *(f32*)(this_ + 0x250));
    ((JGeometry::TVec3f*)(this_ + 0xc))->add(*(JGeometry::TVec3f*)(this_ + 0x3c));
    fn_80212AF0(fn_80212AC0(), this_ + 0xc);
    Actor_HitOverlappingPlayers(this_, -100, -1, 1);
    Actor_FindNearestPlayer(this_, *(s32*)(this_ + 0x198), &ang, &dir, &dist, &player, 0, 0);
    u8 hitWall = Actor_ResolveTerrainCollision(this_, 0, 0);
    bx0 += px;
    bx1 += px;
    by0 += py;
    by1 += py;
    FagnPoint c;
    c.x = 0.5f * (bx0 - bx1) + bx1;
    c.y = 0.5f * (by0 - by1) + by1;
    u16 ground = Map_GetTerrainAtPosition(&c, *(s32*)(this_ + 0x4));
    *(f32*)(this_ + 0x250) = 1.0f;
    if (ground == 0x50) {
        *(f32*)(this_ + 0x250) = 0.01f;
    }
    switch (*(s32*)(this_ + 0x230)) {
    case 0:
        *(s32*)(this_ + 0x234) = 0;
        *(s32*)(this_ + 0x240) = 0;
        *(s32*)(this_ + 0xbc) = 2;
        *(s32*)(this_ + 0x230) = 1;
        // fallthrough
    case 1: {
        if (*(s32*)(this_ + 0x23c) == 0 && *(s32*)(this_ + 0x98) == dir
            && ((!(*(s32*)(this_ + 0x98) & 2) && fagnAbs(GetPlayerPosition(player)->y - *(f32*)(this_ + 0x10)) < 24.0f)
                || ((*(s32*)(this_ + 0x98) & 2) && fagnAbs(GetPlayerPosition(player)->x - *(f32*)(this_ + 0xc)) < 24.0f))) {
            if (!Actor_SweepTerrainCollision(this_, *(s32*)(this_ + 0x4), this_ + 0xc, GetPlayerPosition(player), this_ + 0x80, 0, 0, 0)) {
                *(s32*)(this_ + 0x230) = 2;
                break;
            }
        }
        if (hitWall || *(s32*)(this_ + 0x238) == 0) {
            u8 turn = hitWall;
            if (hitWall || ground != 0x50) {
                *(f32*)(this_ + 0x44) = 0.0f;
                *(f32*)(this_ + 0x40) = 0.0f;
                *(f32*)(this_ + 0x3c) = 0.0f;
            }
            FagnGame* randomGame0 = gGameContext;
            union { f32 f; u32 s; } random0;
            randomGame0->rnd.seed = randomGame0->rnd.seed * 0x19660d + 0x3c6ef35f;
            random0.s = (randomGame0->rnd.seed >> 9) | 0x3f800000;
            *(s32*)(this_ + 0x238) = (s32)(100.0f * (random0.f - 1.0f)) + 50;
            if (!hitWall) {
                FagnGame* randomGame1 = gGameContext;
                union { f32 f; u32 s; } random1;
                randomGame1->rnd.seed = randomGame1->rnd.seed * 0x19660d + 0x3c6ef35f;
                random1.s = (randomGame1->rnd.seed >> 9) | 0x3f800000;
                if ((random1.f - 1.0f) < 0.7f) {
                    if (dir != -1) {
                        if (*(s32*)(this_ + 0x98) == dir) {
                            break;
                        }
                        *(s32*)(this_ + 0x98) = dir;
                    }
                } else {
                    turn = 1;
                    *(s32*)(this_ + 0x234) = 8;
                }
            }
            if (turn) {
                if (!(*(s32*)(this_ + 0x98) & 2)) {
                    FagnGame* randomGame2 = gGameContext;
                    union { f32 f; u32 s; } random2;
                    randomGame2->rnd.seed = randomGame2->rnd.seed * 0x19660d + 0x3c6ef35f;
                    random2.s = (randomGame2->rnd.seed >> 9) | 0x3f800000;
                    if ((random2.f - 1.0f) < 0.5f) {
                        *(s32*)(this_ + 0x98) = 2;
                    } else {
                        *(s32*)(this_ + 0x98) = 3;
                    }
                } else {
                    FagnGame* randomGame3 = gGameContext;
                    union { f32 f; u32 s; } random3;
                    randomGame3->rnd.seed = randomGame3->rnd.seed * 0x19660d + 0x3c6ef35f;
                    random3.s = (randomGame3->rnd.seed >> 9) | 0x3f800000;
                    if ((random3.f - 1.0f) < 0.5f) {
                        *(s32*)(this_ + 0x98) = 0;
                    } else {
                        *(s32*)(this_ + 0x98) = 1;
                    }
                }
            }
        }
        fagnSetDir(this_, 0.7f, -0.7f);
        if (*(s32*)(this_ + 0x234) == 0) {
            int d = *(s32*)(this_ + 0x98);
            int frame = *(s32*)(this_ + 0x240);
            *(s32*)(this_ + 0x24c) = lbl_804A1808[(d << 2) + frame];
            d = *(s32*)(this_ + 0x98);
            frame = *(s32*)(this_ + 0x240);
            *(s32*)(this_ + 0x234) = lbl_804A1848[(d << 2) + frame];
            *(s32*)(this_ + 0x240) += 1;
            *(s32*)(this_ + 0x240) &= 3;
        }
        break;
    }
    case 2: {
        *(f32*)(this_ + 0x44) = 0.0f;
        *(f32*)(this_ + 0x40) = 0.0f;
        *(f32*)(this_ + 0x3c) = 0.0f;
        *(f32*)(this_ + 0x260) = 0.0f;
        *(f32*)(this_ + 0x25c) = 0.0f;
        *(f32*)(this_ + 0x258) = 0.0f;
        *(s32*)(this_ + 0x234) = 0;
        *(s32*)(this_ + 0x240) = 0;
        *(s32*)(this_ + 0x24c) = *(s32*)(this_ + 0x98) + 12;
        Actor_PlaySound(this_, 0x400ab, 0);
        *(f32*)(this_ + 0x254) = 5.0f;
        if (ground != 0x50) {
            *(f32*)(this_ + 0x254) = 3.0f;
        }
        switch (*(s32*)(this_ + 0x98)) {
        case 0:
            *(f32*)(this_ + 0x258) = *(f32*)(this_ + 0x254);
            *(f32*)(this_ + 0x25c) = 0.0f;
            *(f32*)(this_ + 0x260) = 0.0f;
            *(f32*)(this_ + 0x3c) = 0.3f * *(f32*)(this_ + 0x254);
            *(f32*)(this_ + 0x40) = 0.0f;
            *(f32*)(this_ + 0x44) = 5.0f;
            break;
        case 1:
            *(f32*)(this_ + 0x258) = -*(f32*)(this_ + 0x254);
            *(f32*)(this_ + 0x25c) = 0.0f;
            *(f32*)(this_ + 0x260) = 0.0f;
            *(f32*)(this_ + 0x3c) = -(0.3f * *(f32*)(this_ + 0x254));
            *(f32*)(this_ + 0x40) = 0.0f;
            *(f32*)(this_ + 0x44) = 5.0f;
            break;
        case 2: {
            f32 zero;
            f32 sp = *(f32*)(this_ + 0x254);
            zero = 0.0f;
            *(f32*)(this_ + 0x258) = zero;
            *(f32*)(this_ + 0x25c) = sp;
            *(f32*)(this_ + 0x260) = zero;
            f32 velocity = 0.3f * *(f32*)(this_ + 0x254);
            *(f32*)(this_ + 0x3c) = zero;
            *(f32*)(this_ + 0x40) = velocity;
            *(f32*)(this_ + 0x44) = 5.0f;
            break;
        }
        case 3: {
            f32 zero;
            f32 sp = -*(f32*)(this_ + 0x254);
            zero = 0.0f;
            *(f32*)(this_ + 0x258) = zero;
            *(f32*)(this_ + 0x25c) = sp;
            *(f32*)(this_ + 0x260) = zero;
            f32 velocity = -(0.3f * *(f32*)(this_ + 0x254));
            *(f32*)(this_ + 0x3c) = zero;
            *(f32*)(this_ + 0x40) = velocity;
            *(f32*)(this_ + 0x44) = 5.0f;
            break;
        }
        }
        *(s32*)(this_ + 0xbc) = 3;
        *(s32*)(this_ + 0x230) = 3;
        break;
    }
    case 3: {
        f32 rate = 0.05f;
        if (ground != 0x50) {
            rate = 0.1f;
        }
        if (*(f32*)(this_ + 0x14) > 0.0f) {
            *(f32*)(this_ + 0x44) -= 1.0f;
        }
        ApproachClamped((f32*)(this_ + 0x258), 0.0f, 0.1f, rate);
        ApproachClamped((f32*)(this_ + 0x25c), 0.0f, 0.1f, rate);
        if (*(f32*)(this_ + 0x14) <= 0.0f) {
            *(f32*)(this_ + 0x44) = 0.0f;
            if (hitWall
                || (fagnAbs(*(f32*)(this_ + 0x3c)) < 0.1f && *(f32*)(this_ + 0x258) < 0.1f
                    && fagnAbs(*(f32*)(this_ + 0x40)) < 0.1f && *(f32*)(this_ + 0x25c) < 0.1f)) {
                *(f32*)(this_ + 0x44) = 0.0f;
                *(f32*)(this_ + 0x40) = 0.0f;
                *(f32*)(this_ + 0x3c) = 0.0f;
                FagnGame* randomGame4 = gGameContext;
                union { f32 f; u32 s; } random4;
                randomGame4->rnd.seed = randomGame4->rnd.seed * 0x19660d + 0x3c6ef35f;
                random4.s = (randomGame4->rnd.seed >> 9) | 0x3f800000;
                *(s32*)(this_ + 0x23c) = (s32)(100.0f * (random4.f - 1.0f)) + 50;
                *(s32*)(this_ + 0x230) = 0;
            }
        }
        break;
    }
    }
    for (s32 i = 0; i < 3; i++) {
        s32* t = (s32*)(this_ + i * 4);
        if (t[0x234 / 4] > 0) {
            t[0x234 / 4]--;
        }
    }
}

extern "C" void fn_80184A14(void* this_) {
    void* registry = fn_80212AC0();
    fn_80212AF0(registry, (char*)this_ + 0xc);
    v04__5ActorFv(this_);
}

// FAGN init (vtable slot 1)
extern "C" void fn_80184A50(char* this_) {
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
    FagnGame* g = gGameContext;
    *(s32*)(this_ + 0x98) = (s32)(3.99f * g->rnd.get_ufloat_1());
    *(s32*)(this_ + 0x24c) = *(s32*)(this_ + 0x98) * 4;
    *(f32*)(this_ + 0x260) = 0.0f;
    *(f32*)(this_ + 0x25c) = 0.0f;
    *(f32*)(this_ + 0x258) = 0.0f;
    *(f32*)(this_ + 0x44) = 0.0f;
    *(f32*)(this_ + 0x40) = 0.0f;
    *(f32*)(this_ + 0x3c) = 0.0f;
    *(u32*)(this_ + 0xb0) = 0x11101;
    *(s32*)(this_ + 0xb8) = 1;
    *(u8*)(this_ + 0x195) = 1;
    *(f32*)(this_ + 0x254) = 0.0f;
    *(f32*)(this_ + 0x250) = 1.0f;
    *(s32*)(this_ + 0x230) = 0;
}

// __sinit_fagn_cpp initializes the nine shared JAS pools and registers their destructors.
#include "JSystem/JAudio/JASFakeMatchFSA.h"
