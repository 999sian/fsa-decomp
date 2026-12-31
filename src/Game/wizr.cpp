// Functions imported from EverydaySimpleDev/FSA-Decomp (CC0).
// TU 801769D8-80179150 (WIZR). Remaining functions are not yet decompiled.
#include "Game/RegionalOffsets.h"
#include "types.h"
#include "Game/ItemBase.h"
#define GAME_ACTOR_USE_SDK_VEC
#include "Game/Actor.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JMath/JMath.h"
#include "JSystem/JParticle/JPAMath.h"

// from src/Game/fn_80178D24.cpp
extern "C" void* GetActorPool();
extern "C" void* ActorPool_GetByHandle(void* base, s32 id);

extern "C" void fn_80178D24(void* this_) {
    char* p = (char*)this_;
    u16 kind = *(u16*)(p + 0x94);
    if (kind == 0 || (u16)(kind - 4) <= 1 || (u16)(kind - 1) <= 1 || kind == 3) {
        s32 id = *(s32*)(p + 0x268);
        if (id >= 0) {
            void* base = GetActorPool();
            void* found = ActorPool_GetByHandle(base, id);
            if (found != 0) {
                *(s32*)(p + 0x268) = -1;
                *(s32*)((char*)found + 0x108) = 0;
            }
        }
    }
    *(s32*)(p + 0x238) = 0;
    *(char*)(p + 0x2e4) = 0;
    *(s32*)(p + 0x244) = 0;
    *(s32*)(p + 0x230) = 8;
}

// from src/Game/fn_80178DD0_dtor.cpp
extern "C" void __dt__5ActorFv(void* this_, int flag);
extern "C" void __dl__FPv(void* this_);
extern "C" void ReleaseEmitter(void* handle);
extern "C" void* GetActorPool(void);
extern "C" void* ActorPool_GetByHandle(void* table, s32 index);
extern void* lbl_804A0EDC[];

extern "C" void* fn_80178DD0(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        *(void**)this_ = lbl_804A0EDC;
        char* p = (char*)this_;
        ReleaseEmitter(*(void**)(p + 0x300));
        ReleaseEmitter(*(void**)(p + 0x304));
        ReleaseEmitter(*(void**)(p + 0x308));
        u16 state = *(u16*)(p + 0x94);
        if (state == 0 || (u16)(state - 4) <= 1 || (u16)(state - 1) <= 1 || state == 3) {
            s32 idx = *(s32*)(p + 0x268);
            if (idx >= 0) {
                void* table = GetActorPool();
                void* found = ActorPool_GetByHandle(table, idx);
                if (found != 0) {
                    *(s32*)(p + 0x268) = -1;
                    *(s32*)((char*)found + 0x108) = 0;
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

// Small (inline-style) accessors. The original calls these out of line.
#pragma dont_inline on
extern "C" void fn_80178EB8(char* this_, const f32* src) {
    f32* dst = (f32*)(this_ + 0xa4);
    dst[0] = src[0]; dst[1] = src[1]; dst[2] = src[2];
}
extern "C" void fn_80178ED4(s16* v, s32 x, s32 y, s32 z) { v[0] = x; v[1] = y; v[2] = z; }
extern "C" void fn_80178EE4(char* this_, const f32* src) {
    f32* dst = (f32*)(this_ + 0x18);
    dst[0] = src[0]; dst[1] = src[1]; dst[2] = src[2];
}
extern "C" f32* fn_80178F00(f32* v, f32 x, f32 y, f32 z) { v[0] = x; v[1] = y; v[2] = z; return v; }
extern "C" void fn_80178F10(f32* dst, const f32* src) { dst[0] = src[0]; dst[1] = src[1]; dst[2] = src[2]; }
#pragma dont_inline reset

extern "C" void Actor_DrawSprite(void* actor, void* res, u32 id, DrawRec* rec, s32 p5, f32 a, f32 b);
extern u8 lbl_80466854[];
extern const f32 lbl_8053DBB0;

extern "C" void fn_801769D8(char* p) {
    u16 kind = *(u16*)(p + 0x94);
    if (kind == 0x14 || (u16)(kind - 0x15) <= 2 || kind == 0x1e || kind == 0x1f) {
        return;
    }
    if (*(s32*)(p + 0x230) != 1 && *(s32*)(p + 0x230) != 0) {
        DrawRec rec;
        kind = *(u16*)(p + 0x94);
        if (kind == 10 || kind == 11) {
            return;
        }
        ((u8*)&rec.w10)[3] = (s32)*(f32*)(p + 0x2d0);
        if (*(u8*)(p + 0x234) == 1) {
            rec.w30 = 0x11;
        }
        Actor_DrawSprite(p, lbl_80466854, *(s32*)(p + 0x260) + 0xe9, &rec, 0, lbl_8053DBB0, lbl_8053DBB0);
    }
}

extern const f32 lbl_8053DBB4;
extern const f32 lbl_8053DBB8;
extern const f32 lbl_8053DBC4;
extern const f32 lbl_8053DBDC;
extern const f32 lbl_8053DBE8;
extern const f32 lbl_8053DBEC;
extern const f32 lbl_8053DBF4;
extern "C" s32 SpawnParticleEffect(s32 room, void* pos, f32 scale, s32 id, s32 a, s32 b, s32 c, s32 d, s32 e);

struct WizrHitDesc { s32 w[7]; };

static s32 wizrCastAnims[20] = { 0, 1, 2, 3, 2, 4, 5, 6, 7, 6, 8, 9, 10, 11, 10, 12, 13, 14, 15, 14 };
static s32 wizrCastTimes[5] = { 2, 1, 20, 20, 10 };
static s32 wizrData64[18] = { 16, 17, 18, 19, 16, 17, 18, 19, 20, 2, 3, 3, 4, 4, 5, 6, 7, 10 };
static s32 wizrAppearAnims[16] = { 20, 2, 1, 0, 20, 6, 5, 4, 20, 10, 9, 8, 20, 14, 13, 12 };
static s32 wizrDataEC[4] = { 2, 1, 1, 10 };
static s32 wizrVanishAnims[16] = { 0, 1, 2, 20, 4, 5, 6, 20, 8, 9, 10, 20, 12, 13, 14, 20 };
static s32 wizrVanishTimes[4] = { 10, 1, 1, 2 };
static s32 wizrGoneAnims[4] = { 16, 17, 18, 19 };
static s32 wizrFacingAngles[4] = { 0x4000, 0xc000, 0x8000, 0 };
static s32 wizrRupeeValues[8] = { 1, 5, 20, 50, 100, 150, 200, 300 };

static inline s32 wizrKind(char* this_) { return *(u16*)(this_ + 0x94); }

static inline void wizrKillEmitter(char* emitter) {
    *(u32*)(emitter + 0xf4) |= 1;
    *(s32*)(emitter + 0x24) = 1;
}

static inline void wizrKillEmitters(char* this_) {
    if (*(char**)(this_ + 0x300) != 0) {
        wizrKillEmitter(*(char**)(this_ + 0x300));
    }
    if (*(char**)(this_ + 0x304) != 0) {
        wizrKillEmitter(*(char**)(this_ + 0x304));
    }
}

extern "C" void Camera_AddFocusPoint(void* a, void* pos);
extern "C" s32 fn_801F3D94(char* a, s32 b);
extern "C" u8 Actor_ResolveTerrainCollision(char* a, s32 b, s32 c);
extern "C" u8 fn_801F2DB4(char* a, u32 b, u32 c, void* buf);
extern "C" u8 fn_801F2FAC(char* a);
extern "C" void* GetAreaManager(void);
extern "C" void setRoomSwitch(void* mgr, s32 id, s32 b, s32 c);
extern "C" s32 Actor_Spawn(void* mgr, u32 tag, s32 room, void* pos, u32 param);
extern "C" f32 fn_80154744(void);
extern "C" void ApproachClamped(void* p, f32 a, f32 b, f32 c);
extern "C" u8 Actor_HitOverlappingPlayers(char* a, s32 b, s32 c, s32 d);
extern "C" int Actor_FindNearestPlayer(char* a, void* h, u16* ang, s32* quad, f32* dist, s32* who, int g, int i);
extern "C" void fn_80154590(void* box, f32 a, f32 b, f32 c, f32 d);
extern "C" void* GetPlayerPosition(s32 player);
extern "C" void Actor_PlaySound(char* a, u32 b, u32 c);
extern char* gGraphicsMgr;
extern s32 lbl_80466838[7];
extern s32 lbl_804A0D50[];
extern const f32 lbl_8053DBBC;
extern const f32 lbl_8053DBC0;
extern const f32 lbl_8053DBC8;
extern const f32 lbl_8053DBCC;
extern const f32 lbl_8053DBD0;
extern const f32 lbl_8053DBD4;
extern const f32 lbl_8053DBD8;
extern "C" s32 Actor_CreateByID(void* mgr, u32 name, s32 room, void* pos, u32 arg, s32 a, s32 b);
extern "C" s32 ClassifyBamAngleToQuadrant(u16 angle);
extern "C" void UpdateEmitterPosition(void* emitter, void* pos, int a, int b, int c);
extern "C" s32 DirectionToAngle(s32 dir);
extern "C" f32 fn_80154378(f32 x);
extern "C" s32 Players_GetForceGems(s32 player);
extern "C" void fn_802362C4(s32 player, s32 n);
extern "C" u8 Player_IsEnabled(s32 player);
extern "C" u8 Players_GetField_0x454(s32 player);
extern "C" u8 Player_IsGrabbed(s32 player);
extern "C" u8 fn_80236B50(s32 player);
extern "C" u8 Players_GetResolvedField_0xce8(s32 player);
extern "C" s32 GetPlayerLinkTargetIndex(s32 player);
extern "C" s32 GetPlayerRoom(s32 player);
extern "C" u8 IsOutsideAreaBounds(void* pos, f32 margin, s32 room);
extern const f32 lbl_8053DBE0;
extern const f32 lbl_8053DBE4;
extern const f32 lbl_8053DBF0;
extern const f32 lbl_8053DBF8;
extern const f32 lbl_8053DBFC;
extern const f32 lbl_8053DC00;
extern const f32 lbl_8053DC04;
extern const f32 lbl_8053DC08;
extern const f32 lbl_8053DC0C;
static inline void wizrSetBox(char* this_, f32 x, f32 y) { fn_80154590(this_ + 0x80, x, x, y, y); }

static inline u8 wizrIsOutside(char* this_, void* pos, f32 margin) {
    return IsOutsideAreaBounds(pos, margin, *(s32*)(this_ + 4));
}

static inline bool wizrPlayerInRoom(s32 room, s32 player) { return room == GetPlayerRoom(player); }

static inline char* wizrFindActor(s32 id) { return (char*)ActorPool_GetByHandle(GetActorPool(), id); }

static inline s32 wizrCreateActor(char* this_, u32 name, void* pos, u32 arg) {
    return Actor_CreateByID(GetActorPool(), name, *(s32*)(this_ + 4), pos, arg, -1, -1);
}

static inline void wizrSetEmitterRotation(char* emitter, const s16* rot) {
    JPAGetXYZRotateMtx(rot[0], rot[1], rot[2], (f32(*)[4])(emitter + 0x68));
}

#pragma opt_lifetimes off
extern "C" void fn_80176B88(char* this_) {
    s32 quad = 0;
    s32 who = 0;
    u16 ang = 0;
    f32 dist = lbl_8053DBB4;
    Vec pos;
    JGeometry::TVec3<f32> vel;
    s32 newId;
    s32 hp;
    s32 partner;
    s32 id;
    u32 type;

    if (*(u8*)(this_ + 0x2e5) == 1 && (*(u32*)(this_ + 0x90) >> 27) != 0) {
        if ((u8)((Actor*)this_)->v11() == 0) {
            return;
        }
        *(u8*)(this_ + 0x1a8) = 1;
        *(u8*)(this_ + 0x2e5) = 0;
    }
    u16 kind = *(u16*)(this_ + 0x94);
    if (kind == 0 || (u16)(kind - 4) <= 1 || (u16)(kind - 1) <= 1 || kind == 3) {
        Camera_AddFocusPoint(*(void**)(gGraphicsMgr + 0x24), this_ + 0xc);
    }
    if (fn_801F3D94(this_, 1) != 0) {
        *(s32*)(this_ + 0xb0) = 0;
        Actor_ResolveTerrainCollision(this_, 0, 0);
        return;
    }
    if (*(u8*)(this_ + 0x2e4) == 1) {
        WizrHitDesc desc;
        u8 hit;
        hp = *(s32*)(this_ + 0x108);
        desc = *(WizrHitDesc*)lbl_80466838;
        hit = 0;
        if (fn_801F2DB4(this_, 'NULL', 'NULL', &desc)) {
            if (hp != *(s32*)(this_ + 0x108)) {
                hit = 1;
            } else {
                *(s32*)(this_ + 0xd8) = 0;
                *(s32*)(this_ + 0xdc) = 0;
            }
        }
        if (hit == 1 || fn_801F2FAC(this_)) {
            *(s32*)(this_ + 0x238) = 0;
            *(u8*)(this_ + 0x2e4) = 0;
            *(s32*)(this_ + 0x244) = 0;
            *(s32*)(this_ + 0x230) = 8;
            Actor_ResolveTerrainCollision(this_, 0, 0);
            partner = *(s32*)(this_ + 0x268);
            if (partner >= 0) {
                char* other = (char*)ActorPool_GetByHandle(GetActorPool(), partner);
                if (other != 0) {
                    *(s32*)(other + 0x108) = 0;
                }
                *(s32*)(this_ + 0x268) = -1;
            }
            if (*(s32*)(this_ + 0x108) > 0) {
                return;
            }
            if (*(u16*)(this_ + 0x94) == 1) {
                s32 i;
                for (i = 0; i < 0x14; i++) {
                    id = *(s32*)(this_ + 0x270 + i * 4);
                    if (id >= 0) {
                        char* other = (char*)ActorPool_GetByHandle(GetActorPool(), id);
                        if (other != 0) {
                            *(s32*)(this_ + 0x270 + i * 4) = -1;
                            *(u16*)(other + 0x94) = 1;
                        }
                    }
                }
            }
            id = *(s32*)(this_ + 0x2c8);
            if (id != 0) {
                setRoomSwitch(GetAreaManager(), id, 1, 0xff);
            }
            if (*(u16*)(this_ + 0x94) == 3) {
                s32 n = 0;
                s32 type = 7;
                s32 left;
                while ((left = *(s32*)(this_ + 0x2c4)) > 0 && n < 100 && type >= 0) {
                    if (left >= wizrRupeeValues[type]) {
                        *(s32*)(this_ + 0x2c4) -= wizrRupeeValues[type];
                        newId = Actor_Spawn(GetActorPool(), 'RUPY', *(s32*)(this_ + 4), this_ + 0xc, type | 0x220000);
                        if (newId >= 0) {
                            char* other = (char*)ActorPool_GetByHandle(GetActorPool(), newId);
                            if (other != 0) {
                                JGeometry::TVec3<f32> v;
                                v.x = lbl_8053DBB8 - fn_80154744() * lbl_8053DBBC;
                                v.y = lbl_8053DBB8 - fn_80154744() * lbl_8053DBBC;
                                v.z = fn_80154744() * lbl_8053DBC4 + lbl_8053DBC0;
                                *(JGeometry::TVec3<f32>*)(other + 0x3c) = v;
                            }
                        }
                    } else {
                        type--;
                    }
                    n++;
                }
            }
            return;
        }
    }
    {
        u16 kind = *(u16*)(this_ + 0x94);
        if (kind != 10 && kind != 11 && kind != 0x16 && kind != 0x17 && kind != 0x1f) {
            ApproachClamped(this_ + 0x3c, *(f32*)(this_ + 0x2e8), lbl_8053DBC8, lbl_8053DBB0);
            ApproachClamped(this_ + 0x40, *(f32*)(this_ + 0x2ec), lbl_8053DBC8, lbl_8053DBB0);
            ApproachClamped(this_ + 0x2d0, *(f32*)(this_ + 0x2d4), lbl_8053DBCC, *(f32*)(this_ + 0x2d8));
        }
    }
    ((JGeometry::TVec3<f32>*)(this_ + 0xc))->add(*(JGeometry::TVec3<f32>*)(this_ + 0x3c));
    if (*(u8*)(this_ + 0x2e4) == 1 || *(u16*)(this_ + 0x94) == 10 || *(u16*)(this_ + 0x94) == 11) {
        Actor_HitOverlappingPlayers(this_, -100, -1, 1);
    }
    if (*(u16*)(this_ + 0x94) == 3) {
        Actor_ResolveTerrainCollision(this_, 0, 0);
    }
    if (*(s32*)(this_ + 0x238) > 0) (*(s32*)(this_ + 0x238))--;
    if (*(s32*)(this_ + 0x23c) > 0) (*(s32*)(this_ + 0x23c))--;
    if (*(s32*)(this_ + 0x240) > 0) (*(s32*)(this_ + 0x240))--;
    if (*(s32*)(this_ + 0x244) > 0) (*(s32*)(this_ + 0x244))--;
    if (*(s32*)(this_ + 0x248) > 0) (*(s32*)(this_ + 0x248))--;

    JGeometry::TVec3<f32> drop;

    switch (*(s32*)(this_ + 0x230)) {
    case 0:
        *(s32*)(this_ + 0x24c) = 0;
        *(s32*)(this_ + 0x238) = 0;
        switch (*(u16*)(this_ + 0x94)) {
        case 0:
            *(s32*)(this_ + 0x23c) = (s32)(fn_80154744() * lbl_8053DBD0) + 0x1e;
            break;
        case 4:
        case 5:
            *(s32*)(this_ + 0x23c) = (s32)(fn_80154744() * lbl_8053DBD4) + 0x32;
            break;
        default:
            *(s32*)(this_ + 0x23c) = (s32)(fn_80154744() * lbl_8053DBD8) + 0x64;
            break;
        }
        *(f32*)(this_ + 0x2d4) = lbl_8053DBB4;
        *(f32*)(this_ + 0x2d8) = lbl_8053DBC0;
        *(s32*)(this_ + 0xb0) = 0;
        *(s32*)(this_ + 0x230) = 1;
    case 1:
        if (*(s32*)(this_ + 0x23c) == 0x1e) {
            Actor_FindNearestPlayer(this_, *(void**)(this_ + 0x198), 0, &quad, 0, &who, 0, 1);
            wizrSetBox(this_, -2.0f, 2.0f);
            fn_80178F10(&pos.x, (f32*)(this_ + 0xc));
            if (who >= 0) {
                s32 i;
                for (i = 0; i < 4; i++) {
                    f32 s;
                    f32 r;
                    fn_80178F10((f32*)(this_ + 0xc), (f32*)GetPlayerPosition(who));
                    s = JMASSin(*(s32*)(this_ + 0x250) << 14);
                    r = fn_80154744() * 64.0f + 64.0f;
                    *(f32*)(this_ + 0xc) += r * s;
                    *(f32*)(this_ + 0x10) += (fn_80154744() * 64.0f + 64.0f) * JMASCos(*(s32*)(this_ + 0x250) << 14);
                    *(f32*)(this_ + 0x14) = lbl_8053DBB4;
                    *(s32*)(this_ + 0x250) = (s32)(fn_80154744() * lbl_8053DBE4) + *(s32*)(this_ + 0x250) + 1;
                    *(s32*)(this_ + 0x250) &= 3;
                    if (!Actor_ResolveTerrainCollision(this_, 0, 0)) {
                        Actor_FindNearestPlayer(this_, *(void**)(this_ + 0x198), 0, &quad, 0, 0, 0, 1);
                        if (quad != -1) {
                            *(s32*)(this_ + 0x98) = quad;
                        }
                        SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0xc, lbl_8053DBB0, 0x50a, 0, 1, 0, 0, 1);
                        SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0xc, lbl_8053DBB0, 0x50b, 0, 1, 0, 0, 1);
                        Actor_PlaySound(this_, 0x40077, 0);
                        wizrSetBox(this_, -8.0f, 8.0f);
                        return;
                    }
                }
            }
            wizrSetBox(this_, -8.0f, 8.0f);
            *(s32*)(this_ + 0x23c) = 0x1f;
            fn_80178F10((f32*)(this_ + 0xc), &pos.x);
        }
        if (*(s32*)(this_ + 0x23c) == 0) {
            *(s32*)(this_ + 0x260) = wizrAppearAnims[(*(s32*)(this_ + 0x98) << 2) + *(s32*)(this_ + 0x24c)];
            *(f32*)(this_ + 0x2d0) = lbl_8053DBF0;
            *(f32*)(this_ + 0x2d4) = lbl_8053DBF0;
            *(f32*)(this_ + 0x2d8) = lbl_8053DBC4;
            *(s32*)(this_ + 0x230) = 6;
            *(s32*)(this_ + 0x23c) = 10;
            *(s32*)(this_ + 0x238) = 0x28;
        }
        break;
    case 6:
        *(s32*)(this_ + 0xb0) = 2;
        *(u8*)(this_ + 0x2e4) = 1;
        *(s32*)(this_ + 0x24c) = 0;
        *(s32*)(this_ + 0x254) = 0;
        *(s32*)(this_ + 0x258) = 0;
        *(s32*)(this_ + 0x230) = 7;
    case 7:
        Actor_ResolveTerrainCollision(this_, 0, 0);
        if (*(u16*)(this_ + 0x94) == 1 || *(u16*)(this_ + 0x94) == 2 || *(u16*)(this_ + 0x94) == 3) {
            if (*(s32*)(this_ + 0x24c) <= 3) {
                s32 mode = 1;
                if (*(u16*)(this_ + 0x94) == 3) {
                    mode = 0;
                }
                Actor_FindNearestPlayer(this_, *(void**)(this_ + 0x198), &ang, &quad, &dist, &who, 0, mode);
                if (*(u16*)(this_ + 0x94) != 3) {
                    s32 i;
                    for (i = 0; i < 0x14; i++) {
                        id = *(s32*)(this_ + 0x270 + i * 4);
                        if (id >= 0) {
                            if (ActorPool_GetByHandle(GetActorPool(), id) == 0) {
                                *(s32*)(this_ + 0x270 + i * 4) = -1;
                                if (*(s32*)(this_ + 0x264) > 0) {
                                    (*(s32*)(this_ + 0x264))--;
                                }
                            } else {
                                quad = -1;
                            }
                        }
                    }
                }
                if (quad >= 0) {
                    *(s32*)(this_ + 0x98) = quad;
                }
                if (*(u16*)(this_ + 0x94) == 3) {
                    if (*(s32*)(this_ + 0x248) == 0) {
                        (*(s32*)(this_ + 0x2c4))--;
                        if (*(s32*)(this_ + 0x2c4) < 0) {
                            *(s32*)(this_ + 0x2c4) = 0;
                        }
                        *(s32*)(this_ + 0x248) = 8;
                    }
                    if (dist < 64.0f) {
                        *(u8*)(this_ + 0x234) = 1;
                        ang += 0x8000;
                        *(f32*)(this_ + 0x2e8) = lbl_8053DBF4 * JMASSin(ang);
                        *(f32*)(this_ + 0x2ec) = lbl_8053DBF4 * JMASCos(ang);
                    } else {
                        *(u8*)(this_ + 0x234) = 0;
                        *(f32*)(this_ + 0x2f0) = lbl_8053DBB4;
                        *(f32*)(this_ + 0x2ec) = lbl_8053DBB4;
                        *(f32*)(this_ + 0x2e8) = lbl_8053DBB4;
                    }
                }
            } else {
                *(u8*)(this_ + 0x234) = 0;
                *(f32*)(this_ + 0x2f0) = lbl_8053DBB4;
                *(f32*)(this_ + 0x2ec) = lbl_8053DBB4;
                *(f32*)(this_ + 0x2e8) = lbl_8053DBB4;
            }
        }
        if (*(s32*)(this_ + 0x24c) == 3 && *(u16*)(this_ + 0x94) == 3) {
            *(s32*)(this_ + 0x238) = 0x14;
            if (quad >= 0) {
                if (Players_GetForceGems(who) > 0) {
                    if (dist < lbl_8053DBF8) {
                        (*(s32*)(this_ + 0x254))++;
                        if (*(s32*)(this_ + 0x254) > 0x1e) {
                            id = *(s32*)(this_ + 0x268);
                            if (id >= 0) {
                                char* other = (char*)ActorPool_GetByHandle(GetActorPool(), id);
                                if (other != 0) {
                                    *(s32*)(this_ + 0x268) = -1;
                                    *(s32*)(other + 0x108) = 0;
                                }
                                *(s32*)(this_ + 0x238) = 0;
                            }
                        }
                    } else {
                        *(s32*)(this_ + 0x254) = 0;
                    }
                } else {
                    (*(s32*)(this_ + 0x258))++;
                    if (*(s32*)(this_ + 0x258) > 0x78) {
                        char* other = (char*)ActorPool_GetByHandle(GetActorPool(), *(s32*)(this_ + 0x268));
                        if (other != 0) {
                            *(s32*)(this_ + 0x268) = -1;
                            *(s32*)(other + 0x108) = 0;
                        }
                        *(s32*)(this_ + 0x238) = 0;
                    }
                }
            } else {
                *(s32*)(this_ + 0x238) = 0;
            }
        }
        if (*(s32*)(this_ + 0x238) == 0) {
            *(s32*)(this_ + 0x238) = wizrCastTimes[*(s32*)(this_ + 0x24c)];
            (*(s32*)(this_ + 0x24c))++;
            if (*(s32*)(this_ + 0x24c) == 3) {
                s32 k;
                s32 param2;
                s32 param;
                k = *(u16*)(this_ + 0x94);
                param = 10;
                param2 = 0x15;
                if (k == 1 || k == 2) {
                    s32 i;
                    for (i = 0; i < 0x14; i++) {
                        id = *(s32*)(this_ + 0x270 + i * 4);
                        if (id >= 0) {
                            if (ActorPool_GetByHandle(GetActorPool(), id) == 0) {
                                *(s32*)(this_ + 0x270 + i * 4) = -1;
                                if (*(s32*)(this_ + 0x264) > 0) {
                                    (*(s32*)(this_ + 0x264))--;
                                }
                            } else {
                                k = 0;
                                break;
                            }
                        }
                    }
                }
                switch (k) {
                case 5:
                    newId = Actor_CreateByID(GetActorPool(), 'BOIB', *(s32*)(this_ + 4), this_ + 0xc, 0, -1, -1);
                    if (newId >= 0) {
                        char* other = (char*)ActorPool_GetByHandle(GetActorPool(), newId);
                        Actor_PlaySound(this_, 0x30035, 0);
                        if (other != 0) {
                            vel.x = lbl_8053DBFC * JMASSin(DirectionToAngle(*(s32*)(this_ + 0x98)));
                            vel.y = lbl_8053DBFC * JMASCos(DirectionToAngle(*(s32*)(this_ + 0x98)));
                            vel.z = lbl_8053DBB4;
                            *(JGeometry::TVec3<f32>*)(other + 0x3c) = vel;
                            *(s32*)(other + 0x98) = *(s32*)(this_ + 0x98);
                        }
                        *(s32*)(this_ + 0x244) = 0x3c;
                        *(s32*)(this_ + 0x230) = 8;
                    }
                    break;
                case 4:
                    param = 0xb;
                case 0:
                    newId = Actor_CreateByID(GetActorPool(), 'WIZR', *(s32*)(this_ + 4), this_ + 0xc, param, -1, -1);
                    if (newId >= 0) {
                        char* other = (char*)ActorPool_GetByHandle(GetActorPool(), newId);
                        if (other != 0) {
                            vel.x = lbl_8053DBFC * JMASSin(DirectionToAngle(*(s32*)(this_ + 0x98)));
                            vel.y = lbl_8053DBFC * JMASCos(DirectionToAngle(*(s32*)(this_ + 0x98)));
                            vel.z = lbl_8053DBB4;
                            *(JGeometry::TVec3<f32>*)(other + 0x3c) = vel;
                            *(s32*)(other + 0x98) = *(s32*)(this_ + 0x98);
                        }
                        Actor_PlaySound(this_, 0x40079, 0);
                        *(s32*)(this_ + 0x244) = 0x3c;
                        *(s32*)(this_ + 0x230) = 8;
                    }
                    break;
                case 1:
                case 2:
                    Actor_PlaySound(this_, 0x40078, 0);
                case 3:
                    fn_80178F10(&pos.x, (f32*)(this_ + 0xc));
                    pos.z = 24.0f;
                    if (k == 1) {
                        pos.z -= lbl_8053DBBC;
                        param2 = 0x14;
                    }
                    if (k == 3) {
                        param2 = 0x1e;
                    } else {
                        *(s32*)(this_ + 0x238) += 10;
                    }
                    *(s32*)(this_ + 0x268) = Actor_CreateByID(GetActorPool(), 'WIZR', *(s32*)(this_ + 4), &pos, param2, -1, -1);
                    if (*(s32*)(this_ + 0x268) >= 0) {
                        char* other;
                        if (*(s32*)(this_ + 0x270) < 0) {
                            *(s32*)(this_ + 0x270) = *(s32*)(this_ + 0x268);
                        }
                        other = (char*)ActorPool_GetByHandle(GetActorPool(), *(s32*)(this_ + 0x268));
                        if (other != 0) {
                            *(s32*)(other + 0x238) = *(s32*)(this_ + 0x238);
                            *(s32*)(other + 0x26c) = *(s32*)(this_ + 0x198);
                        }
                    }
                    break;
                }
            }
            if (*(u16*)(this_ + 0x94) != 3 && *(s32*)(this_ + 0x24c) == 4) {
                Actor_PlaySound(this_, 0x40079, 0);
            }
            if (*(s32*)(this_ + 0x24c) > 4) {
                if (*(u16*)(this_ + 0x94) == 3) {
                    char* other = (char*)ActorPool_GetByHandle(GetActorPool(), *(s32*)(this_ + 0x268));
                    if (other != 0) {
                        *(s32*)(this_ + 0x268) = -1;
                        *(s32*)(other + 0x108) = 0;
                    }
                }
                *(s32*)(this_ + 0x244) = 0x3c;
                *(s32*)(this_ + 0x230) = 8;
                break;
            }
        }
        if (*(s32*)(this_ + 0x23c) == 0) {
            *(s32*)(this_ + 0x260) = wizrCastAnims[*(s32*)(this_ + 0x24c) + *(s32*)(this_ + 0x98) * 5];
        }
        break;
    case 8:
        *(f32*)(this_ + 0x2f0) = lbl_8053DBB4;
        *(f32*)(this_ + 0x2ec) = lbl_8053DBB4;
        *(f32*)(this_ + 0x2e8) = lbl_8053DBB4;
        *(f32*)(this_ + 0x44) = lbl_8053DBB4;
        *(f32*)(this_ + 0x40) = lbl_8053DBB4;
        *(f32*)(this_ + 0x3c) = lbl_8053DBB4;
        if (*(s32*)(this_ + 0x244) != 0) {
            break;
        }
        *(s32*)(this_ + 0x24c) = 0;
        *(s32*)(this_ + 0x230) = 9;
    case 9:
        if (*(s32*)(this_ + 0x238) == 0) {
            s32 anim = (*(s32*)(this_ + 0x98) << 2) + *(s32*)(this_ + 0x24c);
            *(u8*)(this_ + 0x2e4) = 0;
            *(s32*)(this_ + 0xb0) = 0;
            *(s32*)(this_ + 0x260) = wizrVanishAnims[anim];
            *(s32*)(this_ + 0x238) = wizrVanishTimes[*(s32*)(this_ + 0x24c)];
            (*(s32*)(this_ + 0x24c))++;
            *(f32*)(this_ + 0x2d4) = lbl_8053DBB4;
            *(f32*)(this_ + 0x2d8) = lbl_8053DBC0;
            if (*(s32*)(this_ + 0x24c) > 3) {
                *(s32*)(this_ + 0x230) = 10;
            }
        }
        break;
    case 10:
        *(s32*)(this_ + 0x24c) = 0;
        *(s32*)(this_ + 0x230) = 0xb;
    case 11:
        if (*(s32*)(this_ + 0x238) == 0) {
            *(s32*)(this_ + 0x238) = 3;
            *(s32*)(this_ + 0x260) = wizrGoneAnims[*(s32*)(this_ + 0x24c)];
            (*(s32*)(this_ + 0x24c))++;
            if (*(s32*)(this_ + 0x24c) > 3) {
                *(s32*)(this_ + 0x230) = 0;
            }
        }
        break;
    case 12: {
        u8 hit;
        if (*(char**)(this_ + 0x300) == 0) {
            switch (*(u16*)(this_ + 0x94)) {
            case 10:
                *(s32*)(this_ + 0x300) = SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0xc, lbl_8053DBB0, 0x50c, 1, 1, 0, 0, 1);
                break;
            case 11:
                *(s32*)(this_ + 0x300) = SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0xc, lbl_8053DBB0, 0x19b, 1, 1, 0, 0, 1);
                *(s32*)(this_ + 0x304) = SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0xc, lbl_8053DBB0, 0x19b, 1, 1, 0, 0, 1);
                break;
            }
            if (*(char**)(this_ + 0x300) != 0) {
                if (wizrKind(this_) == 10) {
                    switch (*(s32*)(this_ + 0x98)) {
                    case 0: {
                        f32 dir[3];
                        fn_80178EE4(*(char**)(this_ + 0x300), fn_80178F00(dir, lbl_8053DBB0, lbl_8053DBB4, lbl_8053DBB4));
                        break;
                    }
                    case 1: {
                        f32 dir[3];
                        fn_80178EE4(*(char**)(this_ + 0x300), fn_80178F00(dir, lbl_8053DC04, lbl_8053DBB4, lbl_8053DBB4));
                        break;
                    }
                    case 2: {
                        f32 dir[3];
                        fn_80178EE4(*(char**)(this_ + 0x300), fn_80178F00(dir, lbl_8053DBB4, lbl_8053DBB4, lbl_8053DBB0));
                        break;
                    }
                    case 3: {
                        f32 dir[3];
                        fn_80178EE4(*(char**)(this_ + 0x300), fn_80178F00(dir, lbl_8053DBB4, lbl_8053DBB4, lbl_8053DC04));
                        break;
                    }
                    }
                } else {
                    s16 rot[3];
                    fn_80178ED4(rot, 0, wizrFacingAngles[*(s32*)(this_ + 0x98)], 0);
                    wizrSetEmitterRotation(*(char**)(this_ + 0x300), rot);
                }
            }
            if (wizrKind(this_) == 11 && *(char**)(this_ + 0x304) != 0) {
                s16 rot[3];
                fn_80178ED4(rot, 0, wizrFacingAngles[*(s32*)(this_ + 0x98)], 0);
                wizrSetEmitterRotation(*(char**)(this_ + 0x304), rot);
            }
        } else {
            UpdateEmitterPosition(*(char**)(this_ + 0x300), this_ + 0xc, 1, 1, 1);
            if (wizrKind(this_) == 11) {
                UpdateEmitterPosition(*(char**)(this_ + 0x304), this_ + 0xc, 1, 1, 1);
                if (*(s32*)(this_ + 0x238) == 0) {
                    fn_80178F10(&pos.x, (f32*)(this_ + 0xc));
                    if ((*(s32*)(this_ + 0x98) & 2) == 0) {
                        pos.y += lbl_8053DBEC;
                    }
                    Actor_CreateByID(GetActorPool(), 'BLZE', *(s32*)(this_ + 4), &pos, 0xe0c0, -1, -1);
                    *(s32*)(this_ + 0x238) = 5;
                }
            }
        }
        hit = Actor_ResolveTerrainCollision(this_, 0, 0);
        if (*(s32*)(this_ + 0x240) == 0 ||
            (*(s32*)(this_ + 0x23c) == 0 && wizrIsOutside(this_, this_ + 0xc, lbl_8053DBB4)) || hit) {
            *(u8*)(this_ + 0x11c) = 0;
            if (wizrKind(this_) == 11) {
                SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0xc, lbl_8053DBB0, 0x19d, 1, 1, 0, 0, 1);
            }
            wizrKillEmitters(this_);
        }
        break;
    }
    case 13:
        if (*(s32*)(this_ + 0x108) == 0) {
            wizrKillEmitters(this_);
            SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0xc, *(f32*)(this_ + 0x2dc), 0x509, 0, 1, 0, 0, 1);
            *(u8*)(this_ + 0x11c) = 0;
            break;
        }
        if (*(s32*)(this_ + 0x238) != 0) {
            break;
        }
        Actor_FindNearestPlayer(this_, *(void**)(this_ + 0x198), &ang, &quad, 0, &who, 0, 1);
        if (who >= 0) {
            *(f32*)(this_ + 0x2e8) = lbl_8053DBB8 * JMASSin(ang);
            *(f32*)(this_ + 0x2ec) = lbl_8053DBB8 * JMASCos(ang);
            *(s32*)(this_ + 0x24c) = who;
            *(s32*)(this_ + 0x230) = 0xe;
        } else {
            wizrKillEmitters(this_);
            SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0xc, *(f32*)(this_ + 0x2dc), 0x509, 0, 1, 0, 0, 1);
            *(u8*)(this_ + 0x11c) = 0;
        }
        break;
    case 14:
        Actor_FindNearestPlayer(this_, *(void**)(this_ + 0x198), &ang, &quad, &dist, &who, *(s32*)(this_ + 0x24c), 2);
        if (*(char**)(this_ + 0x300) != 0) {
            fn_80178EB8(*(char**)(this_ + 0x300), (f32*)(this_ + 0xc));
        }
        if (*(char**)(this_ + 0x304) != 0) {
            fn_80178EB8(*(char**)(this_ + 0x304), (f32*)(this_ + 0xc));
        }
        if (who < 0) {
            wizrKillEmitters(this_);
            SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0xc, *(f32*)(this_ + 0x2dc), 0x509, 0, 1, 0, 0, 1);
            *(u8*)(this_ + 0x11c) = 0;
            break;
        }
        if (quad != -1) {
            *(f32*)(this_ + 0x2e8) = lbl_8053DBB8 * JMASSin(ang);
            *(f32*)(this_ + 0x2ec) = lbl_8053DBB8 * JMASCos(ang);
        }
        if (dist < lbl_8053DBBC) {
            s32 count;
            s32 i;
            *(f32*)(this_ + 0x2f0) = lbl_8053DBB4;
            *(f32*)(this_ + 0x2ec) = lbl_8053DBB4;
            *(f32*)(this_ + 0x2e8) = lbl_8053DBB4;
            *(f32*)(this_ + 0x44) = lbl_8053DBB4;
            *(f32*)(this_ + 0x40) = lbl_8053DBB4;
            *(f32*)(this_ + 0x3c) = lbl_8053DBB4;
            *(s32*)(this_ + 0x24c) = 0;
            *(s32*)(this_ + 0x250) = 0;
            count = 4;
            type = 0x16;
            if (*(u16*)(this_ + 0x94) == 0x15) {
                type = 0x17;
                count = 0x14;
            }
            for (i = 0; i < count; i++) {
                *(s32*)(this_ + 0x268) = Actor_CreateByID(GetActorPool(), 'WIZR', *(s32*)(this_ + 4), this_ + 0xc, type, -1, -1);
                id = *(s32*)(this_ + 0x268);
                if (id >= 0) {
                    char* other = wizrFindActor(id);
                    if (other != 0) {
                        *(u16*)(other + 0x2cc) = i * (u16)(0x10000 / count);
                        *(s32*)(other + 0x26c) = *(s32*)(this_ + 0x26c);
                    }
                }
            }
            wizrKillEmitters(this_);
            SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0xc, *(f32*)(this_ + 0x2dc), 0x509, 0, 1, 0, 0, 1);
            if (type == 0x16) {
                id = *(s32*)(this_ + 0x26c);
                if (id >= 0) {
                    char* other = wizrFindActor(id);
                    if (other != 0) {
                        (*(s32*)(other + 0x25c))++;
                    }
                }
            }
            *(u8*)(this_ + 0x11c) = 0;
        }
        break;
    case 15: {
        s32 i;
        fn_80178F10((f32*)(this_ + 0xc), (f32*)(this_ + 0x2f4));
        *(f32*)(this_ + 0xc) += *(f32*)(this_ + 0x2e0) * JMASSin(*(u16*)(this_ + 0x2cc));
        *(f32*)(this_ + 0x10) += *(f32*)(this_ + 0x2e0) * JMASCos(*(u16*)(this_ + 0x2cc));
        if (*(char**)(this_ + 0x300) != 0) {
            fn_80178EB8(*(char**)(this_ + 0x300), (f32*)(this_ + 0xc));
        }
        if (*(char**)(this_ + 0x304) != 0) {
            fn_80178EB8(*(char**)(this_ + 0x304), (f32*)(this_ + 0xc));
        }
        *(f32*)(this_ + 0x2e0) += lbl_8053DBB8;
        *(u16*)(this_ + 0x2cc) += 0x500;
        if (*(s32*)(this_ + 0x238) != 0) {
            break;
        }
        fn_80178F10(&pos.x, (f32*)(this_ + 0xc));
        for (i = 0; i < 4; i++) {
            if (!Actor_ResolveTerrainCollision(this_, 0, 0) && !wizrIsOutside(this_, &pos, lbl_8053DBB4)) {
                u32 tag = 'POPO';
                s32 param = 1;
                if (*(u16*)(this_ + 0x94) == 0x16) {
                    tag = 'STAL';
                    param = 5;
                } else if (*(u16*)(this_ + 0x94) == 0x1f) {
                    tag = 'POOH';
                    param = 0;
                }
                *(s32*)(this_ + 0x268) = Actor_CreateByID(GetActorPool(), tag, *(s32*)(this_ + 4), &pos, param, -1, -1);
                if (*(s32*)(this_ + 0x268) >= 0) {
                    wizrKillEmitters(this_);
                    SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0xc, *(f32*)(this_ + 0x2dc), 0x509, 0, 1, 0, 0, 1);
                    if (*(u16*)(this_ + 0x94) == 0x16) {
                        char* other = (char*)ActorPool_GetByHandle(GetActorPool(), *(s32*)(this_ + 0x268));
                        if (other != 0) {
                            drop.x = drop.y = drop.z = lbl_8053DBB4;
                            drop.z = lbl_8053DC08;
                            *(JGeometry::TVec3<f32>*)(other + 0x3c) = drop;
                        }
                    }
                    id = *(s32*)(this_ + 0x26c);
                    if (id >= 0) {
                        char* other = wizrFindActor(id);
                        if (other != 0) {
                            ((s32*)(other + 0x270))[*(s32*)(other + 0x264)] = *(s32*)(this_ + 0x268);
                            (*(s32*)(other + 0x264))++;
                        }
                        break;
                    }
                }
            }
            fn_80178F10(&pos.x, (f32*)(this_ + 0xc));
            pos.x += 24.0f * JMASSin((i + 1) << 14);
            pos.y += 24.0f * JMASCos((i + 1) << 14);
        }
        *(u8*)(this_ + 0x11c) = 0;
        break;
    }
    case 16:
        if (*(s32*)(this_ + 0x108) != 0) {
            s32 nearest;
            s32 p;
            Actor_PlaySound(this_, 0x4007c, 0);
            id = *(s32*)(this_ + 0x26c);
            if (id >= 0) {
                char* other = wizrFindActor(id);
                if (other != 0) {
                    fn_80178F10((f32*)(this_ + 0xc), (f32*)(other + 0xc));
                    *(f32*)(this_ + 0x10) -= 24.0f;
                    if (*(char**)(this_ + 0x300) != 0) {
                        UpdateEmitterPosition(*(char**)(this_ + 0x300), this_ + 0xc, 1, 1, 1);
                    }
                    if (*(char**)(this_ + 0x304) != 0) {
                        UpdateEmitterPosition(*(char**)(this_ + 0x304), this_ + 0xc, 1, 1, 1);
                    }
                }
            }
            if (*(s32*)(this_ + 0x23c) != 0) {
                break;
            }
            who = -1;
            dist = lbl_8053DC04;
            quad = -1;
            nearest = 0;
            for (p = 0; p < 4; p++) {
                if (Player_IsEnabled(p) && !Players_GetField_0x454(p) && !Player_IsGrabbed(p) && wizrPlayerInRoom(*(s32*)(this_ + 4), p) &&
                    !fn_80236B50(p) && !Players_GetResolvedField_0xce8(p)) {
                    f32 dx = *(f32*)(this_ + 0xc) - ((f32*)GetPlayerPosition(p))[0];
                    f32 dy = *(f32*)(this_ + 0x10) - ((f32*)GetPlayerPosition(p))[1];
                    if (lbl_8053DC04 == dist || dist > fn_80154378(dx * dx + dy * dy)) {
                        f32 angle;
                        dist = fn_80154378(dx * dx + dy * dy);
                        angle = JMAAtan2Radian(-dx, -dy);
                        ClassifyBamAngleToQuadrant((s32)(angle * lbl_8053DC0C));
                        nearest = p;
                        if (GetPlayerLinkTargetIndex(p) < 0) {
                            who = p;
                        } else {
                            who = GetPlayerLinkTargetIndex(p);
                        }
                    }
                }
            }
            if (quad != -1) {
                *(s32*)(this_ + 0x98) = quad;
            }
            if (who >= 0 && Players_GetForceGems(who) > 0) {
                fn_802362C4(who, -1);
                newId = wizrCreateActor(this_, 'RUPY', GetPlayerPosition(nearest), 0x1b0000);
                if (newId >= 0) {
                    char* other = (char*)ActorPool_GetByHandle(GetActorPool(), newId);
                    if (other != 0) {
                        *(s32*)(other + 0x26c) = *(s32*)(this_ + 0x198);
                    }
                }
                (*(s32*)(this_ + 0x254))++;
                *(s32*)(this_ + 0x254) &= 0x3f;
                if (*(s32*)(this_ + 0x254) == 0) {
                    Actor_PlaySound(this_, 0x4007d, 0);
                }
            }
            *(s32*)(this_ + 0x23c) = 2;
        } else {
            wizrKillEmitters(this_);
            *(u8*)(this_ + 0x11c) = 0;
        }
        break;
    }
}
#pragma opt_lifetimes reset
extern "C" s32 SpawnParticleEffect(s32 room, void* pos, f32 scale, s32 id, s32 a, s32 b, s32 c, s32 d, s32 e);
extern const f32 lbl_8053DBE8;
extern const f32 lbl_8053DBEC;
extern const f32 lbl_8053DBB4;
extern const f32 lbl_8053DBC4;
extern const f32 lbl_8053DC10;
extern const f32 lbl_8053DC14;
extern const f32 lbl_8053DC18;
extern const f32 lbl_8053DBDC;
extern const f32 lbl_8053DBB8;
extern const f32 lbl_8053DBF4;
extern void* gGameContext;
// Initialize the wizard's state, bounds, and particle emitters from its spawn parameters.
extern "C" void fn_801788B4(char* wizard) {
    u32 spawnParams = *(u32*)(wizard + 0x90);
    *(s32*)(wizard + 0x2c8) = (spawnParams >> 22) & 0x1f;
    *(u16*)(wizard + 0x94) = (u8)*(u32*)(wizard + 0x90);
    *(f32*)(wizard + 0x60) = lbl_8053DBE8;
    *(f32*)(wizard + 0x64) = lbl_8053DBE8;
    *(f32*)(wizard + 0x68) = lbl_8053DBEC;
    *(f32*)(wizard + 0x6c) = lbl_8053DBEC;
    *(f32*)(wizard + 0x80) = lbl_8053DBE8;
    *(f32*)(wizard + 0x84) = lbl_8053DBE8;
    *(f32*)(wizard + 0x88) = lbl_8053DBEC;
    *(f32*)(wizard + 0x8c) = lbl_8053DBEC;
    *(s32*)(wizard + 0x24c) = 0;
    *(s32*)(wizard + 0x250) = 0;
    *(s32*)(wizard + 0x254) = 0;
    *(s32*)(wizard + 0x258) = 0;
    *(s32*)(wizard + 0x25c) = 0;
    *(s32*)(wizard + 0x238) = 0;
    *(s32*)(wizard + 0x23c) = 0;
    *(s32*)(wizard + 0x240) = 0;
    *(s32*)(wizard + 0x244) = 0;
    *(s32*)(wizard + 0x248) = 0;
    *(s32*)(wizard + 0x270) = -1;
    *(s32*)(wizard + 0x274) = -1;
    *(s32*)(wizard + 0x278) = -1;
    *(s32*)(wizard + 0x27c) = -1;
    *(s32*)(wizard + 0x280) = -1;
    *(s32*)(wizard + 0x284) = -1;
    *(s32*)(wizard + 0x288) = -1;
    *(s32*)(wizard + 0x28c) = -1;
    *(s32*)(wizard + 0x290) = -1;
    *(s32*)(wizard + 0x294) = -1;
    *(s32*)(wizard + 0x298) = -1;
    *(s32*)(wizard + 0x29c) = -1;
    *(s32*)(wizard + 0x2a0) = -1;
    *(s32*)(wizard + 0x2a4) = -1;
    *(s32*)(wizard + 0x2a8) = -1;
    *(s32*)(wizard + 0x2ac) = -1;
    *(s32*)(wizard + 0x2b0) = -1;
    *(s32*)(wizard + 0x2b4) = -1;
    *(s32*)(wizard + 0x2b8) = -1;
    *(s32*)(wizard + 0x2bc) = -1;
    *(s32*)(wizard + 0x300) = 0;
    *(s32*)(wizard + 0x304) = 0;
    *(s32*)(wizard + 0x308) = 0;
    *(s32*)(wizard + 0x260) = 0;
    *(u8*)(wizard + 0x2e4) = 0;
    *(f32*)(wizard + 0x2d0) = lbl_8053DBB4;
    *(f32*)(wizard + 0x2d4) = lbl_8053DBB4;
    *(f32*)(wizard + 0x2d8) = lbl_8053DBC4;
    *(s32*)(wizard + 0x268) = -1;
    *(s32*)(wizard + 0x26c) = -1;
    *(f32*)(wizard + 0x2e0) = lbl_8053DBB4;
    *(u16*)(wizard + 0x2cc) = 0;
    *(s32*)(wizard + 0x264) = 0;
    *(u8*)(wizard + 0x234) = 0;
    *(s32*)(wizard + 0x2c0) = 0;
    *(s32*)(wizard + 0x2c4) = 0xc8;
    *(f32*)(wizard + 0x2dc) = lbl_8053DBB0;
    *(f32*)(wizard + 0x2f0) = lbl_8053DBB4;
    *(f32*)(wizard + 0x2ec) = lbl_8053DBB4;
    *(f32*)(wizard + 0x2e8) = lbl_8053DBB4;
    *(f32*)(wizard + 0x44) = lbl_8053DBB4;
    *(f32*)(wizard + 0x40) = lbl_8053DBB4;
    *(f32*)(wizard + 0x3c) = lbl_8053DBB4;
    *(f32*)(wizard + 0x2f4) = *(f32*)(wizard + 0xc);
    *(f32*)(wizard + 0x2f8) = *(f32*)(wizard + 0x10);
    *(f32*)(wizard + 0x2fc) = *(f32*)(wizard + 0x14);
    *(u8*)(wizard + 0x2e5) = 0;

    switch (*(u16*)(wizard + 0x94)) {
    case 0:
    default: {
        char* game = (char*)gGameContext;
        *(u32*)(game + GAME_RNG_SEED) = *(u32*)(game + GAME_RNG_SEED) * 0x19660d + 0x3c6ef35f;
        u32 randomFloatBits = (*(u32*)(game + GAME_RNG_SEED) >> 9) | 0x3f800000;
        *(s32*)(wizard + 0x250) = (s32)(lbl_8053DC10 * (*(f32*)&randomFloatBits - lbl_8053DBB0));
        *(s32*)(wizard + 0x250) &= 3;
        if ((*(u32*)(wizard + 0x90) >> 27) != 0 && (u8)((Actor*)wizard)->v11() == 0) {
            *(u8*)(wizard + 0x1a8) = 0;
            *(u8*)(wizard + 0x2e5) = 1;
        }
        *(s32*)(wizard + 0x230) = 0;
        break;
    }
    case 10:
    case 11:
        *(u8*)(wizard + 0x1a8) = 0;
        *(f32*)(wizard + 0x60) = lbl_8053DC14;
        *(f32*)(wizard + 0x64) = lbl_8053DC14;
        *(f32*)(wizard + 0x68) = lbl_8053DC18;
        *(f32*)(wizard + 0x6c) = lbl_8053DC18;
        *(f32*)(wizard + 0x80) = lbl_8053DBDC;
        *(f32*)(wizard + 0x84) = lbl_8053DBDC;
        *(f32*)(wizard + 0x88) = lbl_8053DBB8;
        *(f32*)(wizard + 0x8c) = lbl_8053DBB8;
        *(s32*)(wizard + 0x108) = 0x2710;
        *(s32*)(wizard + 0x238) = 10;
        *(s32*)(wizard + 0x23c) = 10;
        *(s32*)(wizard + 0x240) = 0xc8;
        *(f32*)(wizard + 0x14) = lbl_8053DBEC;
        *(s32*)(wizard + 0x230) = 0xc;
        break;
    case 20:
        *(f32*)(wizard + 0x2dc) = lbl_8053DBF4;
    case 21:
        *(s32*)(wizard + 0x300) = SpawnParticleEffect(*(s32*)(wizard + 0x4), wizard + 0xc, *(f32*)(wizard + 0x2dc), 0x506, 0, 1, 0, 0, 1);
        *(s32*)(wizard + 0x304) = SpawnParticleEffect(*(s32*)(wizard + 0x4), wizard + 0xc, *(f32*)(wizard + 0x2dc), 0x507, 0, 1, 0, 0, 1);
        SpawnParticleEffect(*(s32*)(wizard + 0x4), wizard + 0xc, lbl_8053DBB0, 0x508, 0, 1, 0, 0, 1);
        *(u8*)(wizard + 0x1a8) = 0;
        *(s32*)(wizard + 0x238) = 10;
        *(s32*)(wizard + 0x108) = 0x2710;
        *(s32*)(wizard + 0x230) = 0xd;
        break;
    case 22:
        *(f32*)(wizard + 0x2dc) = lbl_8053DBF4;
    case 23:
        *(s32*)(wizard + 0x300) = SpawnParticleEffect(*(s32*)(wizard + 0x4), wizard + 0xc, *(f32*)(wizard + 0x2dc), 0x506, 0, 1, 0, 0, 1);
        *(s32*)(wizard + 0x304) = SpawnParticleEffect(*(s32*)(wizard + 0x4), wizard + 0xc, *(f32*)(wizard + 0x2dc), 0x507, 0, 1, 0, 0, 1);
        SpawnParticleEffect(*(s32*)(wizard + 0x4), wizard + 0xc, lbl_8053DBB0, 0x508, 0, 1, 0, 0, 1);
        *(u8*)(wizard + 0x1a8) = 0;
        *(s32*)(wizard + 0x238) = 0x1e;
        *(s32*)(wizard + 0x108) = 0x2710;
        *(s32*)(wizard + 0x230) = 0xf;
        break;
    case 30:
    case 31:
        *(s32*)(wizard + 0x300) = SpawnParticleEffect(*(s32*)(wizard + 0x4), wizard + 0xc, *(f32*)(wizard + 0x2dc), 0x50d, 1, 1, 0, 0, 1);
        *(s32*)(wizard + 0x304) = SpawnParticleEffect(*(s32*)(wizard + 0x4), wizard + 0xc, *(f32*)(wizard + 0x2dc), 0x50e, 1, 1, 0, 0, 1);
        *(u8*)(wizard + 0x1a8) = 0;
        *(s32*)(wizard + 0x23c) = 0x28;
        *(s32*)(wizard + 0x108) = 0x2710;
        *(s32*)(wizard + 0x230) = 0x10;
        break;
    }
}

// MWCC emits a startup routine here to initialize each shared JAS pool once and register its destructor.
// Construct the nine shared JAudio pools once and register their destructors.
#include "JSystem/JAudio/JASFakeMatchFSA.h"
