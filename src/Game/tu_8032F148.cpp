#include "Game/RegionalOffsets.h"
#include "Game/ItemBase.h"
#include "JSystem/JMath/JMath.h"
#include "std/math.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JAudio/JASFakeMatchFSA.h"
#include "JSystem/JGeometry/Box.h"
#include "Game/Cucco.h"

extern "C" void* GetAreaManager(void);
extern "C" s32 GetPlayerRoom(s32 idx);
extern "C" void ReleaseEmitter(void* handle);
extern "C" void __dt__5ActorFv(void* this_, int how);
extern "C" void __dl__FPv(void* p);
extern void* lbl_804AB8C0[];

extern "C" void* GetActorPool(void);
extern "C" int ActorPool_FindNextOfType(void* mgr, unsigned int code, int idx);
extern "C" void* ActorPool_GetByHandle(void* mgr, int idx);
extern "C" unsigned char IsOutsideAreaBounds(void* pos, int idx, float margin);
extern const float lbl_80541EEC;
extern "C" int SpawnParticleEffect(int, char*, float, int, int, int, int, int, int);
extern "C" void UpdateEmitterPosition(void*, void*, int, int, int);
extern const float lbl_80541EBC;
static inline f32 enemyRandUnit(u32* seed) {
    union { f32 f; u32 s; } out;
    *seed = *seed * 0x19660d + 0x3c6ef35f;
    out.s = (*seed >> 9) | 0x3f800000;
    return out.f - lbl_80541EBC;
}

struct RoomMgr131DF { u8 flag(u32 i) { return mFlags[i]; } u8 pad[0x131df]; u8 mFlags[1]; };
extern float lbl_80541E98;
extern const float lbl_80541E9C;
extern const float lbl_80541EBC;
extern const float lbl_80541ECC;
extern const float lbl_80541EE4;
extern const float lbl_80541EFC;
extern float lbl_80541F10;
extern "C" u8 Player_IsEnabled(s32);
extern "C" u8 Player_IsGrabbed(s32);
extern "C" u8 fn_8022F478(s32);
extern "C" u8 fn_80236B50(s32);
extern "C" u8 Players_GetResolvedField_0xce8(s32);
extern "C" void* GetPlayerPosition(s32);
extern "C" s32 ClassifyBamAngleToQuadrant(u16 angle);
extern const f32 lbl_80541EB8;
static inline s16 enemyAngle(f32 y, f32 x) {
    f32 angle = JMath::atanTable_.atan2_(y, x);
    return angle * lbl_80541EB8;
}
// Virtual interface of the actor, up to the slot this file calls.
struct EnemyVirt {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual u8 v11();
};

// True when the actor is outside its room by more than `margin`.
static inline u8 enemyIsOutside(char* this_, f32 margin) {
    typedef u8 (*OutsideCheck)(void* pos, f32 margin, s32 room);
    return ((OutsideCheck)IsOutsideAreaBounds)(this_ + 0xc, margin, *(s32*)(this_ + 4));
}

// True when the given player stands in `room`.
static inline bool enemyPlayerInRoom(s32 room, s32 player) {
    return room == GetPlayerRoom(player);
}

/* Points player `player` toward actor `handle`: when the actor is in the player's room (or the player is
   on the TV and the actor in room 8, offset by the screen box), returns the angle, its quadrant, the
   distance and the player index; otherwise (or if the player can't act) the quadrant and index are -1. */
extern "C" void fn_8032F148(void* unused, s32 handle, u16* outAngle, s32* outQuadrant, f32* outDist, s32* outPlayer, s32 player) {
    s32 actorRoom;
    char* actor = (char*)ActorPool_GetByHandle(GetActorPool(), handle);
    f32 dist = lbl_80541E98;
    u32 angle16 = 0;
    s32 result = -1;
    s32 mode;
    f32 dx;
    f32 dy;
    f32 len;

    if (actor == 0) {
        if (outQuadrant != 0) *outQuadrant = -1;
        if (outPlayer != 0) *outPlayer = -1;
        return;
    }
    /* 0: unreachable, 1: same room, 2: player on TV, actor in room 8 */
    mode = 0;
    if (GetPlayerRoom(player) < 8 && *(s32*)(actor + 4) == 8) {
        mode = 2;
    } else {
        actorRoom = *(s32*)(actor + 4);
        if (actorRoom == GetPlayerRoom(player)) {
            mode = 1;
        }
    }
    if (Player_IsEnabled(player) && !Player_IsGrabbed(player) && mode != 0 && !fn_8022F478(player) && !fn_80236B50(player) && !Players_GetResolvedField_0xce8(player)) {
        if (mode == 1) {
            dx = *(f32*)(actor + 0xc) - ((f32*)GetPlayerPosition(player))[0];
            dy = *(f32*)(actor + 0x10) - ((f32*)GetPlayerPosition(player))[1];
        } else {
            JGeometry::TBox2<f32> screen;
            s32 playerRoom = GetPlayerRoom(player);
            char* mgr = (char*)GetAreaManager();
            const JGeometry::TBox2<f32>* box;
            if (playerRoom < 8) box = (JGeometry::TBox2<f32>*)(mgr + 0xcc);
            else box = (JGeometry::TBox2<f32>*)(mgr + 0xdc);
            screen = *box;
            dx = *(f32*)(actor + 0xc) - (((f32*)GetPlayerPosition(player))[0] - ((f32*)&screen)[0]);
            dy = *(f32*)(actor + 0x10) - (((f32*)GetPlayerPosition(player))[1] - ((f32*)&screen)[1]);
        }
        len = std::sqrtf(dx * dx + dy * dy);
        dist = len;
        f32 angle = JMath::atanTable_.atan2_(-dx, -dy);
        angle *= lbl_80541EB8;
        angle16 = (u32)(s32)angle & 0xffff;
        result = player;
    }
    if (result < 0) {
        if (outQuadrant != 0) *outQuadrant = -1;
        if (outPlayer != 0) *outPlayer = -1;
    } else {
        if (outAngle != 0) *outAngle = angle16;
        if (outQuadrant != 0) *outQuadrant = ClassifyBamAngleToQuadrant((u16)angle16);
        if (outDist != 0) *outDist = dist;
        if (outPlayer != 0) *outPlayer = result;
    }
}

// Draws the actor sprite with its current tint and frame and updates the corresponding GBA sprite.
extern "C" void fn_8032F4A8(char* actor) {
    extern unsigned char* gGameContext;
    extern unsigned char lbl_80471A78[];
    extern unsigned short getMapCellType(void* a, int b);
    extern int GetPlayerDrawSubLayer(int a);
    extern int GetPlayerDrawLayer(int a);
    extern void Actor_DrawSprite(char* a, void* p2, int p3, void* p4, int p5, float f6, float f7);
    extern void Actor_SyncSpriteToGba(void* h, int room, void* pos, int idx, int a, int b, int c, int d, int e, int f);

    if (*(unsigned char*)(actor + 0x2a7) != 1 && *(unsigned char*)(actor + 0x288) != 0) {
        DrawRec drawOptions;
        int spriteKind = 0;
        int shadowOptions = 7;
        int tintIndex = 0;

        if (lbl_80541E9C == *(float*)(actor + 0x14) && (int)getMapCellType(actor + 0xc, *(int*)(actor + 4)) == 0x39) {
            shadowOptions = 0;
        }
        drawOptions.b20 = 0;
        if (*(unsigned char*)(actor + 0x2a8) == 1) {
            int playerIndex = *(int*)(actor + 0x25c);
            if (playerIndex >= 0 && playerIndex <= 3) {
                tintIndex = playerIndex + 1;
            }
        }
        switch (tintIndex) {
        case 1:
            ((u8*)&drawOptions)[0x15] = 0x14;
            ((u8*)&drawOptions)[0x10] = 0xc8;
            ((u8*)&drawOptions)[0x12] = 0x96;
            break;
        case 2:
            ((u8*)&drawOptions)[0x14] = 0x14;
            ((u8*)&drawOptions)[0x11] = 0xc8;
            ((u8*)&drawOptions)[0x12] = 0xaa;
            break;
        case 3:
            ((u8*)&drawOptions)[0x16] = 0x14;
            ((u8*)&drawOptions)[0x10] = 0xb4;
            ((u8*)&drawOptions)[0x11] = 0xc8;
            break;
        case 4:
            ((u8*)&drawOptions)[0x14] = 0x14;
            ((u8*)&drawOptions)[0x16] = 0x14;
            ((u8*)&drawOptions)[0x11] = 0xc3;
            break;
        }
        if (*(int*)(actor + 0x230) == 3) {
            drawOptions.b1d = 1;
            drawOptions.b1c = 1;
            if (*(int*)(actor + 0x290) != 0 && (*(unsigned int*)(actor + 0x26c) & 8) == 0) {
                drawOptions.ids[0xb] = 9;
            }
        } else {
            if (*(int*)(actor + 0x290) != 0 && *(int*)(actor + 0x290) != 6) {
                drawOptions.ids[0xb] = 9;
            }
            if (*(int*)(actor + 0x23c) != 0) {
                drawOptions.w30 = 0x11;
            }
        }
        if (*(unsigned char*)(actor + 0xc4) != 0) {
            shadowOptions = -1;
            ((u8*)&drawOptions)[0x13] = *(unsigned char*)(actor + 0x288);
            drawOptions.b1d = GetPlayerDrawSubLayer(*(int*)(actor + 0xc8)) + 1;
            drawOptions.b1c = GetPlayerDrawLayer(*(int*)(actor + 0xc8));
            spriteKind = 1;
        }
        if (*(int*)(actor + 0x230) == 10) {
            if (gGameContext[0x7f] == 1) {
                drawOptions.b1d = GetPlayerDrawSubLayer(*(int*)(actor + 0x25c)) + 1;
                drawOptions.b1c = GetPlayerDrawLayer(*(int*)(actor + 0x25c));
                if (*(int*)(actor + 0x290) != 2) {
                    Actor_DrawSprite(actor, lbl_80471A78, *(int*)(actor + 0x264) + 0x11, &drawOptions, -1, lbl_80541EBC, lbl_80541EBC);
                    Actor_SyncSpriteToGba(*(void**)(actor + 0x198), *(int*)(actor + 4), actor + 0xc, 0x11, 0, 2, -1, 1, 0, 0);
                } else {
                    Actor_DrawSprite(actor, lbl_80471A78, *(int*)(actor + 0x264) + 0x1d, &drawOptions, -1, lbl_80541EBC, lbl_80541EBC);
                    Actor_SyncSpriteToGba(*(void**)(actor + 0x198), *(int*)(actor + 4), actor + 0xc, 0x1d, 0, 2, -1, 1, 0, 0);
                }
            }
        } else {
            int animationState = *(int*)(actor + 0x290);
            if (animationState == 2 || ((animationState == 0 || animationState == 6 || animationState == 1) && *(unsigned char*)(actor + 0x2a1) == 1)) {
                Actor_DrawSprite(actor, lbl_80471A78, *(int*)(actor + 0x264) + 0x2c7, &drawOptions, shadowOptions, lbl_80541EBC, lbl_80541EBC);
                Actor_SyncSpriteToGba(*(void**)(actor + 0x198), *(int*)(actor + 4), actor + 0xc, *(int*)(actor + 0x264) + 0x2c7, 0, 2, -1, spriteKind, 0, 0);
            } else {
                Actor_DrawSprite(actor, lbl_80471A78, *(int*)(actor + 0x264) + 0x2af, &drawOptions, shadowOptions, lbl_80541EBC, lbl_80541EBC);
                Actor_SyncSpriteToGba(*(void**)(actor + 0x198), *(int*)(actor + 4), actor + 0xc, *(int*)(actor + 0x264) + 0x2af, 0, 2, -1, spriteKind, 0, 0);
            }
        }
    }
}

extern "C" void fn_803319B8(char* this_);
extern "C" void fn_80331B40(char* this_);
extern "C" void fn_80331C24(char* this_);
extern "C" void fn_80331D38(char* this_);
extern "C" void fn_80331E6C(char* this_);
extern "C" unsigned char fn_80332378(char* this_);
extern "C" void fn_803324A8(char* this_);
extern "C" void fn_80332A60(char* this_);
extern "C" void fn_8032F96C(char* this_) {
    extern unsigned char* gGameContext;
    extern void* gHud;
    extern const float lbl_80541EC0;
    extern const float lbl_80541EC4;
    extern const float lbl_80541EC8;
    extern const float lbl_80541ED0;
    extern const float lbl_80541ED4;
    extern float lbl_80541ED8;
    extern const float lbl_80541EDC;
    extern float lbl_80541EE0;
    extern float lbl_80541EE8;
    extern const float lbl_80541EF0;
    extern const float lbl_80541EF4;
    extern const float lbl_80541EF8;
    extern const double lbl_80541F00;
    extern const float lbl_80541F08;
    extern unsigned char TryPlayerPickUpActor(int idx, int a0, unsigned char a1, unsigned char a2);
    extern u8 Actor_HitOverlappingPlayers(char* a, s32 b, s32 c, s32 d);
    extern void ApproachClamped(void* p, f32 a, f32 b, f32 c);
    extern f32 fn_80154378(f32 x);
    extern int Actor_FindNearestPlayer(char* a, void* h, u16* ang, s32* quad, f32* dist, s32* who, int g, int i);
    extern void Hud_ShowMessage(void* mgr, s32 id, s32 arg, s32 flag);
    extern void fn_8043D874(void* mgr, s32 player, s32 n, s32 flag);
    extern void* Actor_CreateByID(void* mgr, u32 name, s32 room, void* pos, u32 arg, s32 a, s32 b);
    extern u8 IsPlayerLinked(s32 i);
    extern s32 GetPlayerLinkTargetIndex(s32 i);
    extern s32 GetLinkedOrOwnPlayerIndex(s32 i);
    extern s32 Player_GetFacingByIndex(s32 i);
    extern u16 DirectionToAngle(u16 dir);
    extern u8 isSamePlayerGroup(s32 i, s32 j);
    extern s32 Players_GetForceGems(s32 i);
    extern s32 fn_80237774(s32 i);
    extern void fn_802362C4(s32 i, s32 n);
    extern void fn_80236554(s32 i, s32 n, s32 c);
    extern void fn_80230EB8(s32 i, s32 n);
    extern void HitPlayerGroup(s32 i, s32 n, void* pos, s32 c);
    extern void fn_801F714C(void* cur, u16 target, s32 a, s32 step);
    extern u8 Actor_GetOverlappingPlayerMask(char* a, s32 i);
    extern f32* GetPlayerPos(s32 i);
    extern u8 GetPlayerDrawAlpha(s32 i);
    extern u8 fn_8022D75C(s32 i);
    extern s32 GetPlayerFormation(s32 i);
    extern void Actor_PlaySound(char* a, u32 b, u32 c);
    extern void detach__5ActorFv(char* a);

    JGeometry::TVec3<f32>* pos = (JGeometry::TVec3<f32>*)(this_ + 0xc);
    JGeometry::TVec3<f32>* vel = (JGeometry::TVec3<f32>*)(this_ + 0x3c);
    JGeometry::TVec3<f32>* acc = (JGeometry::TVec3<f32>*)(this_ + 0x2b8);
    JGeometry::TVec3<f32>* home = (JGeometry::TVec3<f32>*)(this_ + 0x2d0);
    f32 dist;
    s32 quad;
    s32 who;
    u16 ang;
    s32 hit;
    s32 bestA;
    s32 bestB;
    s32 n;

    if (*(s32*)(this_ + 0x230) == 2) {
        if (TryPlayerPickUpActor(*(s32*)(this_ + 0x25c), *(s32*)(this_ + 0x198), 0, 0) == 1) {
            *(s32*)(this_ + 0x230) = 3;
        }
        return;
    }
    if (*(u8*)(this_ + 0x2a7) == 1) {
        if (((EnemyVirt*)this_)->v11() == 1) {
            *(u8*)(this_ + 0x2a7) = 0;
        }
        return;
    }

    quad = -1;
    hit = 0;
    dist = lbl_80541E9C;
    bestA = -1;
    bestB = -1;
    ang = 0;
    who = -1;

    *(s32*)(this_ + 0x26c) += 1;
    *(s32*)(this_ + 0x108) = 1000;
    char* e = *(char**)(this_ + 0x2f4);
    if (e != 0) {
        *(u32*)(e + 0xf4) |= 1;
        *(s32*)(e + 0x24) = 1;
        *(s32*)(this_ + 0x2f4) = 0;
    }
    if (*(s32*)(this_ + 0x290) == 0 || *(s32*)(this_ + 0x290) == 6) {
        fn_80332A60(this_);
        if (*(u8*)(this_ + 0xc4) == 0) {
            fn_803324A8(this_);
        }
    }
    ApproachClamped(this_ + 0x3c, *(f32*)(this_ + 0x2b8), lbl_80541EC0, lbl_80541EBC);
    ApproachClamped(this_ + 0x40, *(f32*)(this_ + 0x2bc), lbl_80541EC0, lbl_80541EBC);
    ApproachClamped(this_ + 0x44, *(f32*)(this_ + 0x2c0), lbl_80541EC4, lbl_80541EBC);
    pos->add(*vel);

    u8 landed = 0;
    if (*(u8*)(this_ + 0xc4) == 0 && (*(s32*)(this_ + 0x290) == 0 || *(s32*)(this_ + 0x290) == 6)) {
        landed = fn_80332378(this_);
        fn_80331E6C(this_);
        fn_80331D38(this_);
    }
    fn_80331C24(this_);
    fn_80331B40(this_);

    switch (*(s32*)(this_ + 0x230)) {
    case 0:
        if (*(s32*)(this_ + 0x23c) != 0) {
            if (*(s32*)(this_ + 0x23c) < 10 && Actor_HitOverlappingPlayers(this_, *(s32*)(this_ + 0x114), -1, 5)) {
                if (lbl_80541E9C != vel->x) {
                    acc->y = lbl_80541EC8;
                    acc->z = lbl_80541ECC;
                } else if (lbl_80541E9C != vel->y) {
                    if ((s32)(lbl_80541ED0 * enemyRandUnit((u32*)(gGameContext + GAME_RNG_SEED))) != 0) {
                        acc->x = lbl_80541ECC;
                    } else {
                        acc->x = lbl_80541EC8;
                    }
                    acc->z = lbl_80541ECC;
                }
                *(JGeometry::TVec3<f32>*)(this_ + 0x2c4) = *acc;
                acc->x = acc->y = acc->z = lbl_80541E9C;
                vel->x = vel->y = vel->z = lbl_80541E9C;
                home->set(*pos);
                *(s32*)(this_ + 0x23c) = 0x14;
                if (*(s32*)(this_ + 0x290) != 6) {
                    *(s32*)(this_ + 0x290) = 0xffff;
                    *(s32*)(this_ + 0x230) = 0xb;
                } else {
                    *(s32*)(this_ + 0x23c) = 0;
                }
            } else if (landed) {
                *(s32*)(this_ + 0x23c) = 0;
                home->set(*pos);
                acc->x = lbl_80541E9C;
                acc->y = lbl_80541E9C;
                acc->z = lbl_80541E9C;
                *(u8*)(this_ + 0x2a5) = 1;
            }
        } else {
            if (*(s32*)(this_ + 0x238) == 0) {
                *(s32*)(this_ + 0x238) = (s32)(lbl_80541ED4 * enemyRandUnit((u32*)(gGameContext + GAME_RNG_SEED))) + 0x32;
                *(s32*)(this_ + 0x258) += 1;
                *(s32*)(this_ + 0x258) &= 1;
                acc->x = lbl_80541E9C;
                acc->y = lbl_80541E9C;
                acc->z = lbl_80541E9C;
                if (*(u8*)(this_ + 0x2a5) == 0) {
                    home->set(*pos);
                    *(u8*)(this_ + 0x2a5) = 1;
                }
                if (*(s32*)(this_ + 0x258) == 0) {
                    f32 dx = pos->x - home->x;
                    f32 dy = pos->y - home->y;
                    if (fn_80154378(dx * dx + dy * dy) > lbl_80541ED8 && *(s32*)(this_ + 0x290) == 0) {
                        ang = enemyAngle(-dx, -dy);
                    } else {
                        ang = (s32)(lbl_80541EDC * enemyRandUnit((u32*)(gGameContext + GAME_RNG_SEED)));
                    }
                    f32 speed = lbl_80541EBC;
                    if (*(u8*)(this_ + 0x2a3) == 1) {
                        speed = lbl_80541ED0;
                    }
                    s32 room = *(s32*)(this_ + 4);
                    if (((RoomMgr131DF*)GetAreaManager())->flag(room) == 0 || lbl_80541E9C == *(f32*)(this_ + 0x2b4)) {
                        acc->x = speed * JMath::sincosTable_.sinShort(ang);
                        acc->y = speed * JMath::sincosTable_.cosShort(ang);
                    } else {
                        acc->x = speed * JMath::sincosTable_.sinShort(ang);
                    }
                    if (acc->x >= lbl_80541E9C) {
                        *(s32*)(this_ + 0x98) = 0;
                    } else {
                        *(s32*)(this_ + 0x98) = 1;
                    }
                }
            }
            if (pos->z > lbl_80541E9C) {
                vel->z -= lbl_80541EBC;
            }
            if (pos->z <= 0.0f) {
                pos->z = 0.0f;
                home->set(*pos);
                *(s32*)(this_ + 0xb8) = 2;
                fn_803319B8(this_);
                if (*(s32*)(this_ + 0x258) == 0) {
                    vel->z = lbl_80541ECC;
                }
            }
            s32 room = *(s32*)(this_ + 4);
            if (((RoomMgr131DF*)GetAreaManager())->flag(room) == 1) {
                if (*(s32*)(this_ + 0x23c) <= 0) {
                    acc->y += *(f32*)(this_ + 0x2b4);
                }
                if (lbl_80541E9C == *(f32*)(this_ + 0x2b4)) {
                    *(u8*)(this_ + 0x2a9) = 0;
                } else {
                    *(u8*)(this_ + 0x2a9) = 1;
                }
                *(f32*)(this_ + 0x2b4) = lbl_80541EC0;
                *(s32*)(this_ + 0xb8) = 2;
            }
        }
        break;
    case 1:
        if (*(s32*)(this_ + 0x240) == 0) {
            if (*(s32*)(this_ + 0x268) <= 0 && *(s32*)(this_ + 0x290) != 6) {
                Actor_FindNearestPlayer(this_, *(void**)(this_ + 0x198), &ang, 0, 0, 0, 0, *(s32*)(this_ + 0x28c));
                *(s32*)(this_ + 0x240) = 10;
                acc->x = lbl_80541EC8 * JMath::sincosTable_.sinShort(ang);
                acc->y = lbl_80541EC8 * JMath::sincosTable_.cosShort(ang);
                acc->z = lbl_80541EC0;
                if (acc->x >= lbl_80541E9C) {
                    *(s32*)(this_ + 0x98) = 0;
                } else {
                    *(s32*)(this_ + 0x98) = 1;
                }
                *(s32*)(this_ + 0x230) = 7;
                *(s32*)(this_ + 0x290) = 1;
            } else {
                *(f32*)(this_ + 0x2b0) = lbl_80541E9C;
                *(s32*)(this_ + 0x268) = 10;
                *(s32*)(this_ + 0x230) = 0;
                fn_803319B8(this_);
                home->set(*pos);
            }
        } else {
            if (*(s32*)(this_ + 0x238) == 0) {
                f32 d = lbl_80541E9C;
                *(s32*)(this_ + 0x238) = 2;
                Actor_FindNearestPlayer(this_, *(void**)(this_ + 0x198), &ang, &quad, &d, 0, 0, 0);
                if (quad < 0 || *(s32*)(this_ + 0x174) > 0 || d > lbl_80541EE0) {
                    ang = enemyAngle(-(pos->x - home->x), -(pos->y - home->y));
                }
                ang += 0x8000;
                if (landed == 1) {
                    s32 dir;
                    if (*(s32*)(this_ + 0x2ac) == 0) {
                        if (enemyRandUnit((u32*)(gGameContext + GAME_RNG_SEED)) > lbl_80541EE4) {
                            dir = 1;
                        } else {
                            dir = -1;
                        }
                    } else {
                        dir = *(s32*)(this_ + 0x2ac);
                        if (*(f32*)(this_ + 0x2b0) >= d) {
                            dir = -dir;
                        }
                    }
                    if (dir == 1) {
                        ang += 0x2000;
                        *(s32*)(this_ + 0x2ac) = 1;
                    } else {
                        ang -= 0x2000;
                        *(s32*)(this_ + 0x2ac) = -1;
                    }
                    *(f32*)(this_ + 0x2b0) = d;
                    *(s32*)(this_ + 0x238) = 3;
                } else {
                    *(f32*)(this_ + 0x2b0) = lbl_80541E9C;
                }
                f32 speed = lbl_80541ED0;
                if (*(u8*)(this_ + 0x2a3) == 1) {
                    speed = lbl_80541EE8;
                }
                s32 room = *(s32*)(this_ + 4);
                if (((RoomMgr131DF*)GetAreaManager())->flag(room) == 0 || lbl_80541E9C == *(f32*)(this_ + 0x2b4)) {
                    acc->x = speed * JMath::sincosTable_.sinShort(ang);
                    acc->y = speed * JMath::sincosTable_.cosShort(ang);
                } else {
                    acc->x = speed * JMath::sincosTable_.sinShort(ang);
                }
            }
            if (*(s32*)(this_ + 0x250) <= 0) {
                if (acc->x >= lbl_80541E9C) {
                    *(s32*)(this_ + 0x98) = 0;
                } else {
                    *(s32*)(this_ + 0x98) = 1;
                }
                *(s32*)(this_ + 0x250) = 10;
            }
            if (*(s32*)(this_ + 0x268) <= 0 && *(s32*)(this_ + 0x240) % 2 == 1) {
                if (*(u8*)(this_ + 0x2a0) == 1) {
                    Hud_ShowMessage(gHud, 0x1b6, 0, 0);
                    *(u8*)(this_ + 0x2a0) = 0;
                }
                char* m = (char*)GetAreaManager();
                JGeometry::TVec3<f32> p;
                p.z = lbl_80541EEC;
                u8* game = gGameContext;
                switch ((s32)(lbl_80541EF0 * enemyRandUnit((u32*)(game + GAME_RNG_SEED)))) {
                case 0:
                    game = gGameContext;
                    p.x = *(f32*)(m + 0xcc) - lbl_80541EEC;
                    p.y = (lbl_80541EF4 * (*(f32*)(m + 0xd8) - *(f32*)(m + 0xd0)) + *(f32*)(m + 0xd0)) *
                          enemyRandUnit((u32*)(game + GAME_RNG_SEED));
                    break;
                case 1:
                    game = gGameContext;
                    p.x = lbl_80541EEC + *(f32*)(m + 0xd4);
                    p.y = (lbl_80541EF4 * (*(f32*)(m + 0xd8) - *(f32*)(m + 0xd0)) + *(f32*)(m + 0xd0)) *
                          enemyRandUnit((u32*)(game + GAME_RNG_SEED));
                    break;
                case 2:
                    game = gGameContext;
                    p.y = *(f32*)(m + 0xd0) - lbl_80541EEC;
                    p.x = (lbl_80541EF4 * (*(f32*)(m + 0xd4) - *(f32*)(m + 0xcc)) + *(f32*)(m + 0xcc)) *
                          enemyRandUnit((u32*)(game + GAME_RNG_SEED));
                    break;
                case 3:
                    game = gGameContext;
                    p.y = lbl_80541EEC + *(f32*)(m + 0xd8);
                    p.x = (lbl_80541EF4 * (*(f32*)(m + 0xd4) - *(f32*)(m + 0xcc)) + *(f32*)(m + 0xcc)) *
                          enemyRandUnit((u32*)(game + GAME_RNG_SEED));
                    break;
                }
                Actor_CreateByID(GetActorPool(), 'NIWA', 0, &p, (*(u8*)(this_ + 0x2a1) << 12) | 1, -1, -1);
            }
            s32 room = *(s32*)(this_ + 4);
            if (((RoomMgr131DF*)GetAreaManager())->flag(room) == 1) {
                acc->y += *(f32*)(this_ + 0x2b4);
                if (lbl_80541E9C == *(f32*)(this_ + 0x2b4)) {
                    *(u8*)(this_ + 0x2a9) = 0;
                } else {
                    *(u8*)(this_ + 0x2a9) = 1;
                }
                *(f32*)(this_ + 0x2b4) = lbl_80541EC0;
            }
        }
        break;
    case 2:
        break;
    case 3:
        if (*(u8*)(this_ + 0xc4) == 0) {
            switch (*(s32*)(this_ + 0x290)) {
            case 0:
            case 4:
            case 6:
            default: {
                *(s32*)(this_ + 0x23c) = 0x12;
                acc->set(*vel);
                s32 room = *(s32*)(this_ + 4);
                if (((RoomMgr131DF*)GetAreaManager())->flag(room) == 1) {
                    pos->y -= pos->z;
                    pos->z = lbl_80541E9C;
                    acc->y -= acc->z;
                    acc->z = lbl_80541E9C;
                    vel->y -= vel->z;
                    vel->z = lbl_80541E9C;
                }
                if (IsPlayerLinked(*(s32*)(this_ + 0x25c)) == 1) {
                    *(s32*)(this_ + 0x25c) = GetPlayerLinkTargetIndex(*(s32*)(this_ + 0x25c));
                }
                *(s32*)(this_ + 0x230) = 0;
                break;
            }
            case 2:
            case 3:
            case 8:
                *(s32*)(this_ + 0x238) = 0;
                *(s32*)(this_ + 0x240) = 1000;
                *(u16*)(this_ + 0x29c) = DirectionToAngle(Player_GetFacingByIndex(*(s32*)(this_ + 0x25c)));
                *(u16*)(this_ + 0x29e) = *(u16*)(this_ + 0x29c);
                if (*(s32*)(this_ + 0x290) == 2) {
                    *(s32*)(this_ + 0x230) = 4;
                } else if (*(s32*)(this_ + 0x290) == 8) {
                    *(s32*)(this_ + 0x230) = 5;
                } else {
                    *(u16*)(this_ + 0x94) = 0xffff;
                    for (s32 i = 0; i < 4; i++) {
                        if (i != *(s32*)(this_ + 0x25c) && Player_IsEnabled(i)) {
                            if (*(u16*)(this_ + 0x94) == 0xffff) {
                                *(u16*)(this_ + 0x94) = i;
                            } else {
                                Actor_CreateByID(GetActorPool(), 'NIWA', *(s32*)(this_ + 4), this_ + 0xc,
                                                 (*(s32*)(this_ + 0x25c) << 8) | (i << 4) | 4, -1, -1);
                            }
                        }
                    }
                    *(s32*)(this_ + 0x230) = 6;
                }
                break;
            }
        } else {
            if (*(u8*)(this_ + 0x2a8) == 0) {
                *(s32*)(this_ + 0x25c) = *(s32*)(this_ + 0xc8);
            }
            *(s32*)(this_ + 0x98) = Player_GetFacingByIndex(*(s32*)(this_ + 0xc8));
            pos->set(*(JGeometry::TVec3<f32>*)GetPlayerPos(*(s32*)(this_ + 0xc8)));
            *(s32*)(this_ + 4) = GetPlayerRoom(*(s32*)(this_ + 0xc8));
            *(u8*)(this_ + 0x288) = GetPlayerDrawAlpha(*(s32*)(this_ + 0xc8));
        }
        break;
    case 4:
    case 5:
        if (*(s32*)(this_ + 0x238) == 0) {
            *(u16*)(this_ + 0x94) = 0xffff;
            for (s32 i = 0; i < 4; i++) {
                if (Player_IsEnabled(i) && i != *(s32*)(this_ + 0x25c) && !isSamePlayerGroup(i, *(s32*)(this_ + 0x25c)) &&
                    !IsPlayerLinked(i) && (u8)((gGameContext[0x82] & (u8)(1 << i)) != 0) == 1 &&
                    (*(s32*)(this_ + 4) == GetPlayerRoom(i) || GetPlayerRoom(i) < 8) && !fn_80236B50(i)) {
                    if (gGameContext[0x7f] == 1) {
                        if (bestA < Players_GetForceGems(i)) {
                            bestA = Players_GetForceGems(i);
                            *(u16*)(this_ + 0x94) = i;
                        }
                    } else {
                        if (bestB < fn_80237774(i)) {
                            bestB = fn_80237774(i);
                            *(u16*)(this_ + 0x94) = i;
                        }
                    }
                }
            }
            if (*(u16*)(this_ + 0x94) <= 3) {
                if (*(s32*)(this_ + 0x25c) != GetPlayerLinkTargetIndex(*(u16*)(this_ + 0x94))) {
                    fn_8032F148(this_, *(s32*)(this_ + 0x198), (u16*)(this_ + 0x29e), &quad, &dist, &who,
                                *(u16*)(this_ + 0x94));
                }
                if (who != *(u16*)(this_ + 0x94)) {
                    if (*(s32*)(this_ + 0x25c) == GetLinkedOrOwnPlayerIndex(*(u16*)(this_ + 0x94)) || *(s32*)(this_ + 8) < 8 ||
                        (GetPlayerRoom(*(u16*)(this_ + 0x94)) >= 8 &&
                         !enemyPlayerInRoom(*(s32*)(this_ + 8), *(u16*)(this_ + 0x94)))) {
                        quad = -1;
                    } else {
                        *(u16*)(this_ + 0x29e) = enemyAngle(-pos->x, -pos->y);
                        quad = -1;
                        dist = lbl_80541EF8;
                    }
                }
            } else {
                *(u16*)(this_ + 0x29e) = enemyAngle(-pos->x, -pos->y);
                quad = -1;
                dist = lbl_80541EF8;
            }
            if (*(s32*)(this_ + 0x230) == 4) {
                *(s32*)(this_ + 0x298) = 300;
            } else {
                *(s32*)(this_ + 0x298) = 100;
            }
        }
    case 6:
        if (*(u16*)(this_ + 0x94) <= 3 && *(s32*)(this_ + 0x230) == 6 && *(s32*)(this_ + 0x238) == 0) {
            if (!IsPlayerLinked(*(u16*)(this_ + 0x94)) && !isSamePlayerGroup(*(u16*)(this_ + 0x94), *(s32*)(this_ + 0x25c))) {
                fn_8032F148(this_, *(s32*)(this_ + 0x198), (u16*)(this_ + 0x29e), &quad, &dist, &who,
                            *(u16*)(this_ + 0x94));
            }
            *(s32*)(this_ + 0x298) = 100;
            if (who != *(u16*)(this_ + 0x94)) {
                if (*(s32*)(this_ + 0x25c) == GetPlayerLinkTargetIndex(*(u16*)(this_ + 0x94)) || *(s32*)(this_ + 8) < 8 ||
                    (GetPlayerRoom(*(u16*)(this_ + 0x94)) >= 8 &&
                     !enemyPlayerInRoom(*(s32*)(this_ + 8), *(u16*)(this_ + 0x94)))) {
                    quad = -1;
                } else {
                    *(u16*)(this_ + 0x29e) = enemyAngle(-pos->x, -pos->y);
                    quad = -1;
                    dist = lbl_80541EF8;
                }
            }
        }
        if (enemyIsOutside(this_, lbl_80541E9C)) {
            if (*(u16*)(this_ + 0x94) <= 3) {
                if (!enemyPlayerInRoom(*(s32*)(this_ + 4), *(u16*)(this_ + 0x94))) {
                    if (GetPlayerRoom(*(u16*)(this_ + 0x94)) < 8) {
                        *(s32*)(this_ + 4) = GetPlayerRoom(*(u16*)(this_ + 0x94));
                        s32 q = GetPlayerRoom(*(u16*)(this_ + 0x94));
                        char* m = (char*)GetAreaManager();
                        f32* box;
                        if (q < 8) box = (f32*)(m + 0xcc);
                        else box = (f32*)(m + 0xdc);
                        pos->x = box[0];
                        pos->y = box[1];
                        vel->x = vel->y = vel->z = lbl_80541E9C;
                        *(s32*)(this_ + 0x238) = 1;
                        *(u16*)(this_ + 0x29c) = 0;
                        *(u16*)(this_ + 0x29e) = 0;
                    } else {
                        *(u8*)(this_ + 0x11c) = 0;
                    }
                }
            } else {
                *(u8*)(this_ + 0x11c) = 0;
            }
        }
        if (*(s32*)(this_ + 0x238) == 0) {
            if (quad >= 0 && *(u16*)(this_ + 0x94) <= 3 &&
                enemyPlayerInRoom(*(s32*)(this_ + 4), *(u16*)(this_ + 0x94))) {
                fn_801F714C(this_ + 0x29c, *(u16*)(this_ + 0x29e), 1, 0x1000);
            }
            *(s32*)(this_ + 0x238) = (s32)(lbl_80541EFC * enemyRandUnit((u32*)(gGameContext + GAME_RNG_SEED))) + 2;
        }
        *(s32*)(this_ + 0x23c) = 10000;
        acc->x = lbl_80541ECC * JMath::sincosTable_.sinShort(*(u16*)(this_ + 0x29c));
        acc->y = lbl_80541ECC * JMath::sincosTable_.cosShort(*(u16*)(this_ + 0x29c));
        if (acc->x >= lbl_80541E9C) {
            *(s32*)(this_ + 0x98) = 0;
        } else {
            *(s32*)(this_ + 0x98) = 1;
        }
        if (quad >= 0 && *(u16*)(this_ + 0x94) <= 3) {
            u8 mask = Actor_GetOverlappingPlayerMask(this_, *(s32*)(this_ + 0x25c));
            s32 found = -1;
            if (mask != 0) {
                for (s32 i = 0; i < 4; i++) {
                    if (mask & (1 << i)) {
                        s32 k = i;
                        if (IsPlayerLinked(i) == 1) {
                            k = GetPlayerLinkTargetIndex(i);
                        }
                        if (*(u16*)(this_ + 0x94) == k) {
                            if (*(s32*)(this_ + 0x290) == 2 || *(s32*)(this_ + 0x290) == 8) {
                                found = i;
                                break;
                            }
                            if (*(u16*)(this_ + 0x94) == k) {
                                found = i;
                                break;
                            }
                        }
                    }
                }
                if (found >= 0) {
                    if (gGameContext[0x7f] == 1) {
                        n = Players_GetForceGems(found);
                        if (n > *(s32*)(this_ + 0x298)) {
                            fn_802362C4(found, -*(s32*)(this_ + 0x298));
                        } else {
                            fn_802362C4(found, -n);
                            *(s32*)(this_ + 0x298) = n;
                        }
                    } else {
                        *(s32*)(this_ + 0x298) = fn_80237774(found);
                        if (*(s32*)(this_ + 0x290) == 2) {
                            if (*(s32*)(this_ + 0x298) >= 4) {
                                *(s32*)(this_ + 0x298) = 4;
                            }
                        } else {
                            if (*(s32*)(this_ + 0x298) >= 2) {
                                *(s32*)(this_ + 0x298) = 2;
                            }
                        }
                    }
                    if (gGameContext[0x7f] == 0) {
                        if (*(s32*)(this_ + 0x290) == 2) {
                            HitPlayerGroup(found, 4, this_ + 0xc, 1);
                        } else {
                            HitPlayerGroup(found, 2, this_ + 0xc, 1);
                        }
                    } else {
                        Actor_HitOverlappingPlayers(this_, 0, -1, 1);
                    }
                    hit = 1;
                }
            }
        }
        if (hit != 0 && *(s32*)(this_ + 0x298) != 0) {
            *(s32*)(this_ + 0x244) = 0x32;
            *(s32*)(this_ + 0x230) = 9;
            *(s32*)(this_ + 0x238) = 1;
        } else if (*(s32*)(this_ + 0x240) == 0 || hit != 0) {
            *(s32*)(this_ + 0x230) = 8;
        }
        break;
    case 7: {
        s32 a = *(s32*)(this_ + 0x114);
        if (*(u8*)(this_ + 0x2a6) == 1) {
            a = 1;
        }
        Actor_HitOverlappingPlayers(this_, a, -1, 5);
    }
    case 8:
        if (*(s32*)(this_ + 0x290) == 0xffff) {
            acc->z += lbl_80541F00;
        }
        if (enemyIsOutside(this_, lbl_80541EEC) || landed) {
            *(u8*)(this_ + 0x11c) = 0;
        }
        break;
    case 9:
        if (*(s32*)(this_ + 0x238) == 0) {
            if (enemyPlayerInRoom(*(s32*)(this_ + 4), *(s32*)(this_ + 0x25c)) && Player_IsEnabled(*(s32*)(this_ + 0x25c)) &&
                !Player_IsGrabbed(*(s32*)(this_ + 0x25c)) && !fn_80236B50(*(s32*)(this_ + 0x25c)) &&
                !Players_GetResolvedField_0xce8(*(s32*)(this_ + 0x25c))) {
                f32 dx = pos->x - ((f32*)GetPlayerPosition(*(s32*)(this_ + 0x25c)))[0];
                f32 dy = pos->y - ((f32*)GetPlayerPosition(*(s32*)(this_ + 0x25c)))[1];
                dist = fn_80154378(dx * dx + dy * dy);
                *(u16*)(this_ + 0x29e) = enemyAngle(-dx, -dy);
                who = *(s32*)(this_ + 0x25c);
                quad = ClassifyBamAngleToQuadrant(*(u16*)(this_ + 0x29e));
            } else {
                quad = -1;
            }
            *(s32*)(this_ + 0x238) = (s32)(lbl_80541EFC * enemyRandUnit((u32*)(gGameContext + GAME_RNG_SEED))) + 2;
            if (who != *(s32*)(this_ + 0x25c)) {
                *(u16*)(this_ + 0x29e) = enemyAngle(-pos->x, -pos->y);
                quad = 1;
                dist = lbl_80541EF8;
            }
        }
        if (enemyIsOutside(this_, lbl_80541E9C)) {
            if (!enemyPlayerInRoom(*(s32*)(this_ + 4), *(s32*)(this_ + 0x25c))) {
                *(s32*)(this_ + 4) = GetPlayerRoom(*(s32*)(this_ + 0x25c));
                s32 q = GetPlayerRoom(*(s32*)(this_ + 0x25c));
                char* m = (char*)GetAreaManager();
                f32* box;
                if (q < 8) box = (f32*)(m + 0xcc);
                else box = (f32*)(m + 0xdc);
                pos->x = box[0];
                pos->y = box[1];
                vel->x = vel->y = vel->z = lbl_80541E9C;
                *(s32*)(this_ + 0x238) = 1;
                *(u16*)(this_ + 0x29c) = 0;
                *(u16*)(this_ + 0x29e) = 0;
            } else if (fn_80236B50(*(s32*)(this_ + 0x25c)) == 1) {
                *(u8*)(this_ + 0x11c) = 0;
            }
        }
        if (quad >= 0) {
            fn_801F714C(this_ + 0x29c, *(u16*)(this_ + 0x29e), 1, 0x1000);
        }
        *(s32*)(this_ + 0x23c) = 10000;
        if (*(s32*)(this_ + 0x244) == 0) {
            acc->x = lbl_80541ECC * JMath::sincosTable_.sinShort(*(u16*)(this_ + 0x29c));
            acc->y = lbl_80541ECC * JMath::sincosTable_.cosShort(*(u16*)(this_ + 0x29c));
        } else {
            acc->x = lbl_80541E9C;
            acc->y = lbl_80541E9C;
        }
        if (acc->x >= lbl_80541E9C) {
            *(s32*)(this_ + 0x98) = 0;
        } else {
            *(s32*)(this_ + 0x98) = 1;
        }
        if (quad >= 0 && dist <= lbl_80541EEC) {
            if (gGameContext[0x7f] == 1) {
                n = *(s32*)(this_ + 0x298);
                if (n < 100) {
                    fn_802362C4(GetLinkedOrOwnPlayerIndex(*(s32*)(this_ + 0x25c)), n);
                } else {
                    fn_8043D874(gHud, GetLinkedOrOwnPlayerIndex(*(s32*)(this_ + 0x25c)), n, 0);
                }
            } else {
                fn_80236554(*(s32*)(this_ + 0x25c), *(s32*)(this_ + 0x298), 0);
                fn_80230EB8(*(s32*)(this_ + 0x25c), 9);
            }
            hit = 1;
        }
        if (hit != 0) {
            *(s32*)(this_ + 0x230) = 10;
            *(s32*)(this_ + 0x248) = 0x1e;
        }
        break;
    case 10:
        vel->x = vel->y = vel->z = lbl_80541E9C;
        pos->z = lbl_80541E9C;
        if (Player_IsEnabled(*(s32*)(this_ + 0x25c))) {
            pos->x = ((f32*)GetPlayerPosition(*(s32*)(this_ + 0x25c)))[0];
            pos->y = ((f32*)GetPlayerPosition(*(s32*)(this_ + 0x25c)))[1] - lbl_80541F08;
        }
        if (*(s32*)(this_ + 0x248) == 0) {
            detach__5ActorFv(this_);
        }
        break;
    case 11:
        if (*(s32*)(this_ + 0x23c) <= 0) {
            *acc = *(JGeometry::TVec3<f32>*)(this_ + 0x2c4);
            *(s32*)(this_ + 0x230) = 8;
        }
        break;
    }

    if (*(s32*)(this_ + 0x234) == 0 && *(s32*)(this_ + 0x258) == 0) {
        *(s32*)(this_ + 0x234) = 8;
        if (*(s32*)(this_ + 0x230) != 0) {
            *(s32*)(this_ + 0x234) = 4;
        }
        *(s32*)(this_ + 0x254) += 1;
        *(s32*)(this_ + 0x254) &= 3;
        fn_803319B8(this_);
    }
    if (*(s32*)(this_ + 0x230) != 0 && *(s32*)(this_ + 0x230) != 1 && *(s32*)(this_ + 0x24c) == 0) {
        Actor_PlaySound(this_, 0x40001, 0);
        u8 ok = 0;
        if (*(u8*)(this_ + 0xc4) == 0) {
            ok = 1;
        } else {
            s32 k = *(s32*)(this_ + 0xc8);
            if (IsPlayerLinked(*(s32*)(this_ + 0xc8)) == 1) {
                k = GetPlayerLinkTargetIndex(*(s32*)(this_ + 0xc8));
            }
            if (!fn_8022D75C(k)) {
                ok = 1;
            } else if (GetPlayerFormation(*(s32*)(this_ + 0xc8)) == 4 && fn_8022F478(*(s32*)(this_ + 0xc8)) == 1) {
                ok = 1;
            }
        }
        if (ok == 1) {
            if (*(s32*)(this_ + 0x290) == 2 || *(u8*)(this_ + 0x2a1) == 1) {
                SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0xc, lbl_80541EBC, 0xd2, 0, 0, 0, 0, 1);
            } else {
                SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0xc, lbl_80541EBC, 0x348, 0, 0, 0, 0, 1);
            }
        }
        *(s32*)(this_ + 0x24c) = 0x1e;
    }
    if (*(s32*)(this_ + 0x234) > 0) { *(s32*)(this_ + 0x234) -= 1; }
    if (*(s32*)(this_ + 0x238) > 0) *(s32*)(this_ + 0x238) -= 1;
    if (*(s32*)(this_ + 0x23c) > 0) *(s32*)(this_ + 0x23c) -= 1;
    if (*(s32*)(this_ + 0x240) > 0) *(s32*)(this_ + 0x240) -= 1;
    if (*(s32*)(this_ + 0x244) > 0) *(s32*)(this_ + 0x244) -= 1;
    if (*(s32*)(this_ + 0x248) > 0) *(s32*)(this_ + 0x248) -= 1;
    if (*(s32*)(this_ + 0x24c) > 0) *(s32*)(this_ + 0x24c) -= 1;
    if (*(s32*)(this_ + 0x250) > 0) *(s32*)(this_ + 0x250) -= 1;
}

extern "C" u8* fn_8020D58C();
extern "C" u8 fn_8020D6AC(void*, int, void*, int, int);
extern "C" u16 getMapTileId(void*, int);
extern "C" u16 getMapCellType(void*, int);
extern const f32 lbl_80541F0C;
/* Movement check: returns TRUE if `pos` on `room` is blocked for this actor
 * (another actor's hit box, a solid object, walls and the edge cells whose
 * blocking half depends on where in the 16-unit cell `pos` lies). While
 * airborne over cell types 0x10-0x17 it starts a 300-frame pass-through
 * cooldown (0x270). */
extern "C" BOOL fn_80331664(char* self, int room, f32* pos) {
    int owner = *(int*)(self+0x198);
    u8* hitWorld = fn_8020D58C();
    if (fn_8020D6AC(hitWorld + hitWorld[1]*0x784 + 4, room, pos, owner, 0) == 1) return 1;
    if (IsOutsideAreaBounds(pos, room, lbl_80541F0C)) return 1;
    int tileId = getMapTileId(pos, room);
    if (tileId == 0x19c || tileId == 0x19d) return 1;
    int cellType = getMapCellType(pos, room);
    if (cellType == 0x20 && *(f32*)(self+0x14) > lbl_80541EFC) return 0;
    if (((u32)(cellType-0x10) <= 6 || cellType == 0x17) && *(f32*)(self+0x14) > lbl_80541EFC) {
        *(int*)(self+0x270) = 300;
        return 0;
    }
    if (cellType == 0) {
        *(f32*)(self+0x2b4) = lbl_80541E9C;
        return 0;
    }
    u8 blocked = 0;
    if (cellType == 3 && tileId != 0xc) {
        blocked = 0;
    } else if (cellType != 0x27 && cellType != 2 && cellType != 0x39 &&
        (cellType != 0x28 || (int)pos[1] % 16 <= 4) &&
        (cellType != 0x29 || (int)pos[1] % 16 >= 12) &&
        (cellType != 0x2c || (int)pos[1] % 16 <= 4) &&
        (cellType != 0x2d || (int)pos[1] % 16 >= 12) &&
        (cellType != 0x2a || (int)pos[0] % 16 <= 4) &&
        (cellType != 0x2b || (int)pos[0] % 16 >= 12) &&
        (cellType != 0x2e || (int)pos[0] % 16 <= 4) &&
        (cellType != 0x2f || (int)pos[0] % 16 >= 12)) {
        blocked = 1;
    }
    if (*(int*)(self+0x270) > 0) {
        if (blocked == 1) --*(int*)(self+0x270);
        return 0;
    }
    return blocked;
}

extern "C" void fn_803319B8(char* this_) {
    extern unsigned char* gGameContext;
    extern int Actor_PlaySound(void* this_, unsigned int id, int c);
    extern const float lbl_80541EBC;
    int table[4] = {0, 1, 0, 1};
    *(int*)(this_ + 0x264) = table[*(int*)(this_ + 0x254)] + ((*(int*)(this_ + 0x98) & 1) << 1);
    if (*(int*)(this_ + 0x230) == 9) {
        if (gGameContext[0x7f] == 1) {
            *(int*)(this_ + 0x264) += 4;
        } else {
            *(int*)(this_ + 0x264) += 8;
        }
    } else if (*(unsigned char*)(this_ + 0x2a3) == 1 && *(unsigned char*)(this_ + 0x2a8) == 0 &&
               (*(float*)(this_ + 0x14) > lbl_80541EFC || *(int*)(this_ + 0x230) == 1)) {
        if (*(int*)(this_ + 0x254) == 0) {
            if (*(int*)(this_ + 0x98) & 1) {
                *(int*)(this_ + 0x264) = 0xd;
            } else {
                *(int*)(this_ + 0x264) = 0xc;
            }
            Actor_PlaySound(this_, 0x40001, 0);
        }
        if ((*(int*)(this_ + 0x254) & 1) == 0) {
            if (*(unsigned char*)(this_ + 0x2a1) == 0) {
                SpawnParticleEffect(*(int*)(this_ + 4), this_ + 0xc, lbl_80541EBC, 0x348, 0, 0, 0, 0, 1);
            } else {
                SpawnParticleEffect(*(int*)(this_ + 4), this_ + 0xc, lbl_80541EBC, 0xd2, 0, 0, 0, 0, 1);
            }
        }
    }
}

extern "C" void fn_80331B40(char* this_) {
    if (*(unsigned char*)(this_ + 0x2a3) == 1) {
        if (*(int*)(this_ + 0x230) == 1) {
            void* h = *(void**)(this_ + 0x2fc);
            if (h == 0) {
                *(int*)(this_ + 0x2fc) = SpawnParticleEffect(*(int*)(this_ + 4), this_ + 0xc, lbl_80541EBC, 0x116, 0, 3, 0, 0, 1);
            } else {
                UpdateEmitterPosition(h, this_ + 0xc, 0, 3, 1);
            }
        } else {
            void* h = *(void**)(this_ + 0x2fc);
            if (h != 0) {
                *(unsigned int*)((char*)h + 0xf4) |= 1;
                *(int*)((char*)h + 0x24) = 1;
                *(int*)(this_ + 0x2fc) = 0;
            }
            h = *(void**)(this_ + 0x300);
            if (h != 0) {
                *(unsigned int*)((char*)h + 0xf4) |= 1;
                *(int*)((char*)h + 0x24) = 1;
                *(int*)(this_ + 0x300) = 0;
            }
        }
    }
}

extern "C" void fn_80331C24(char* this_) {
    extern unsigned short getMapCellType(void* a, int b);
    extern int Actor_PlaySound(void* this_, unsigned int id, int c);
    extern float lbl_80541EE8;
    if (*(int*)(this_ + 0x290) == 0 || *(int*)(this_ + 0x290) == 6) {
        int code = getMapCellType(this_ + 0xc, *(int*)(this_ + 4));
        if (code == 0x39 &&
            ((*(int*)(this_ + 0x230) == 0 && *(int*)(this_ + 0x258) == 0) || *(int*)(this_ + 0x230) == 1) &&
            *(float*)(this_ + 0x14) < lbl_80541EE8) {
            Actor_PlaySound(this_, 0x4007f, 0);
            void* h = *(void**)(this_ + 0x2f8);
            if (h == 0) {
                *(int*)(this_ + 0x2f8) = SpawnParticleEffect(*(int*)(this_ + 4), this_ + 0xc, lbl_80541EBC, 0x4d2, 0, 3, 0, 0, 1);
            } else {
                UpdateEmitterPosition(h, this_ + 0xc, 0, 3, 1);
            }
        } else {
            void* h = *(void**)(this_ + 0x2f8);
            if (h != 0) {
                *(unsigned int*)((char*)h + 0xf4) |= 1;
                *(int*)((char*)h + 0x24) = 1;
                *(int*)(this_ + 0x2f8) = 0;
            }
        }
    }
}

extern "C" void fn_80331D38(char* this_) {
    extern unsigned char Player_IsEnabled(int idx);
    extern unsigned char fn_80239C00(int idx, void* box, int a2);
    extern unsigned char TryPlayerPickUpActor(int idx, int a0, unsigned char a1, unsigned char a2);
    float limit = lbl_80541EFC;
    float cur = *(float*)(this_ + 0x14);
    if (cur < limit && *(int*)(this_ + 0x268) > 0) {
        float box[4];
        int i = 0;
        box[0] = *(float*)(this_ + 0x60);
        box[1] = *(float*)(this_ + 0x64);
        box[2] = *(float*)(this_ + 0x68);
        box[3] = *(float*)(this_ + 0x6c);
        box[0] += *(float*)(this_ + 0xc);
        box[1] += *(float*)(this_ + 0x10);
        box[2] += *(float*)(this_ + 0xc);
        box[3] += *(float*)(this_ + 0x10);
        do {
            if (Player_IsEnabled(i) && fn_80239C00(i, box, *(int*)(this_ + 4)) &&
                TryPlayerPickUpActor(i, *(int*)(this_ + 0x198), 1, 0)) {
                float zero = lbl_80541E9C;
                *(float*)(this_ + 0x14) = zero;
                *(int*)(this_ + 0x258) = 0;
                *(int*)(this_ + 0x238) = 0;
                *(int*)(this_ + 0x240) = 0;
                *(float*)(this_ + 0x2b8) = zero;
                *(float*)(this_ + 0x2bc) = zero;
                *(float*)(this_ + 0x2c0) = zero;
                *(float*)(this_ + 0x3c) = zero;
                *(float*)(this_ + 0x40) = zero;
                *(float*)(this_ + 0x44) = zero;
                *(int*)(this_ + 0x25c) = *(int*)(this_ + 0xc8);
                *(int*)(this_ + 0xb8) = 2;
                *(int*)(this_ + 0x230) = 3;
                return;
            }
            i++;
        } while (i < 4);
    }
}


static inline f32 enemyDistance(const f32* a, const f32* b) {
    f32 dx = a[0] - b[0];
    f32 dy = a[1] - b[1];
    f32 x2 = dx * dx;
    f32 y2 = dy * dy;
    f32 dist = x2 + y2;
    dist = JGeometry::TUtil<f32>::sqrt(dist);
    return dist;
}
static inline u8 enemyRoomFlag(s32 room) { return ((RoomMgr131DF*)GetAreaManager())->flag(room); }

struct ActorPool80331 {
    char* get(s32 i) { return mList[i]; }
    u8 pad[8];
    char* mList[0x400];
    s32 mCount; // 0x1008
};
static inline s32 enemyWarpRoom(char* o) {
    s32 v = (*(s32*)(o + 0x90) >> 24) & 7;
    return v == 0 ? v : v + 7;
}

// Moves the enemy through a nearby warp entrance and delays reentry until it moves away.
extern "C" void fn_80331E6C(char* enemy) {
    if (*(u8*)(enemy + 0x2a4) == 1) {
        s32 actorCount;
        char* entrance;
        s32 slotOffset;
        s32 warpHandle = -1;
        s32 circleHandle = -1;
        s32 actorIndex;
        if (*(s32*)(enemy + 0x230) == 3) {
            return;
        }
        actorCount = ((ActorPool80331*)GetActorPool())->mCount;
        for (actorIndex = 0, slotOffset = 0; actorIndex < actorCount; slotOffset += 4, actorIndex++) {
            entrance = *(char**)((char*)GetActorPool() + slotOffset + 8);
            if (entrance != 0 && (*(u32*)(entrance + 0x1a0) == 'WARP' || *(u32*)(entrance + 0x1a0) == 'CIRC') &&
                *(s32*)(enemy + 4) == *(s32*)(entrance + 4) &&
                enemyDistance((f32*)(entrance + 0xc), (f32*)(enemy + 0xc)) < lbl_80541F10) {
                if (*(u32*)(entrance + 0x1a0) == 'WARP') {
                    if (((ItemBase*)entrance)->v13() == 0 || ((ItemBase*)entrance)->v11() == 1) {
                        warpHandle = *(s32*)(entrance + 0x198);
                        break;
                    }
                } else if (*(u8*)(entrance + 0x262) == 1) {
                    circleHandle = *(s32*)(entrance + 0x198);
                    break;
                }
            }
        }
        if (warpHandle < 0 && circleHandle < 0) {
            return;
        }
        JGeometry::TVec3<f32> destination;
        s32 destinationRoom = 0;
        s32 entranceKind = 0;
        destination.zero();
        if (warpHandle >= 0) {
            entrance = (char*)ActorPool_GetByHandle(GetActorPool(), warpHandle);
            if (entrance == 0) {
                return;
            }
            destination = *(JGeometry::TVec3<f32>*)(entrance + 0x238);
            if (enemyRoomFlag(*(s32*)(enemy + 4)) == 0) {
                destination.z = *(f32*)(enemy + 0x14);
            }
            destinationRoom = enemyWarpRoom(entrance);
            entranceKind = *(s32*)(entrance + 0x90) & 0x7f;
        } else if (circleHandle > 0) {
            entrance = (char*)ActorPool_GetByHandle(GetActorPool(), circleHandle);
            if (entrance == 0) {
                return;
            }
            destination = *(JGeometry::TVec3<f32>*)(entrance + 0x268);
            if (enemyRoomFlag(*(s32*)(enemy + 4)) == 0) {
                destination.z = *(f32*)(enemy + 0x14);
            }
            destinationRoom = enemyWarpRoom(entrance);
            entranceKind = 6;
        }

        // Only warpHandle when moving into the entrance.
        if (entranceKind == 6 || entranceKind == 0x14 || entranceKind == 4 || entranceKind == 0x20 || entranceKind == 0x24) {
            if (*(f32*)(enemy + 0x14) >= lbl_80541EFC) {
                return;
            }
        } else if (((entranceKind == 0 || entranceKind == 3 || entranceKind == 0x15 || entranceKind == 0x23) && *(f32*)(enemy + 0x40) >= lbl_80541E9C) ||
                   ((entranceKind == 1 || entranceKind == 2) && *(f32*)(enemy + 0x40) <= lbl_80541E9C) ||
                   (entranceKind == 0x17 && *(f32*)(enemy + 0x3c) <= lbl_80541E9C) ||
                   (entranceKind == 0x18 && *(f32*)(enemy + 0x3c) >= lbl_80541E9C)) {
            return;
        }

        *(JGeometry::TVec3<f32>*)(enemy + 0xc) = destination;
        *(s32*)(enemy + 4) = destinationRoom;
        *(s32*)(enemy + 0x284) = 0x14;
        *(JGeometry::TVec3<f32>*)(enemy + 0x2e8) = destination;
        *(JGeometry::TVec3<f32>*)(enemy + 0x2d0) = destination;
        *(u8*)(enemy + 0x2a4) = 0;
        *(u8*)(enemy + 0x2a5) = 0;
        f32 speed = PSVECMag((Vec*)(enemy + 0x2b8));
        if (speed < lbl_80541EBC) {
            speed = lbl_80541EBC;
        } else if (speed > lbl_80541ECC) {
            speed = lbl_80541ECC;
        }
        f32 exitSpeed = speed * lbl_80541EE4;
        if (entranceKind != 6 && entranceKind != 0x14) {
            *(f32*)(enemy + 0x44) = lbl_80541E9C;
            *(f32*)(enemy + 0x40) = lbl_80541E9C;
            *(f32*)(enemy + 0x3c) = lbl_80541E9C;
            *(f32*)(enemy + 0x2c0) = lbl_80541E9C;
            *(f32*)(enemy + 0x2bc) = lbl_80541E9C;
            *(f32*)(enemy + 0x2b8) = lbl_80541E9C;
            *(s32*)(enemy + 0x238) = 0x14;
            *(s32*)(enemy + 0x258) = 0;
        }
        switch (entranceKind) {
        case 0:
        case 3:
            *(f32*)(enemy + 0x40) = -exitSpeed;
            *(f32*)(enemy + 0x2bc) = -speed;
            break;
        case 1:
        case 2:
            *(f32*)(enemy + 0x40) = exitSpeed;
            *(f32*)(enemy + 0x2bc) = speed;
            break;
        case 0x17:
            *(f32*)(enemy + 0x3c) = exitSpeed;
            *(f32*)(enemy + 0x2b8) = speed;
            break;
        case 0x18:
            *(f32*)(enemy + 0x3c) = -exitSpeed;
            *(f32*)(enemy + 0x2b8) = -speed;
            break;
        }
        if (*(s32*)(enemy + 0x23c) > 0) {
            *(s32*)(enemy + 0x23c) = 0x14;
        }
    } else {
        *(s32*)(enemy + 0x284) -= 1;
        if (*(s32*)(enemy + 0x284) <= 0 &&
            enemyDistance((f32*)(enemy + 0x2e8), (f32*)(enemy + 0xc)) > lbl_80541F10) {
            *(u8*)(enemy + 0x2a4) = 1;
        }
    }
}

extern "C" unsigned char Actor_ResolveTerrainCollision(char* a, float* out, unsigned int c);
extern "C" int fn_801F11B4(char* a);
extern "C" void* GetAreaManager(void);
#pragma opt_propagation off
extern "C" unsigned char fn_80332378(char* this_) {
    unsigned char r;
    char* p = this_;
    float v[3];
    v[0] = v[1] = v[2] = lbl_80541E9C;
    r = Actor_ResolveTerrainCollision(this_, v, 0);
    if (r == 1) {
        fn_801F11B4(p);
        int id = *(int*)(p + 4);
        if (*(unsigned char*)((int)GetAreaManager() + 0x10000 + id + 0x31df) == 1) {
            float vy = v[1];
            if (vy < lbl_80541E9C) {
                *(float*)(p + 0x2bc) = lbl_80541E9C;
            }
        }
    } else {
        int n = *(int*)(p + 0x270);
        if (n > 0) {
            if (n != *(int*)(p + 0x274)) {
                *(int*)(p + 0x274) = n;
                *(int*)(p + 0x278) = 5;
            } else {
                *(int*)(p + 0x278) = *(int*)(p + 0x278) - 1;
                if (*(int*)(p + 0x278) <= 0) {
                    *(int*)(p + 0x270) = 0;
                    *(int*)(p + 0x274) = 0;
                }
            }
        }
        int id = *(int*)(p + 4);
        if (*(unsigned char*)((int)GetAreaManager() + 0x10000 + id + 0x31df) == 1 && *(unsigned char*)(p + 0x2a9) == 1 &&
            lbl_80541E9C == *(float*)(p + 0x2b4)) {
            *(float*)(p + 0x40) = lbl_80541E9C;
            *(float*)(p + 0x2bc) = lbl_80541E9C;
        }
    }
    return r;
}
#pragma opt_propagation reset
// Start fleeing near a player and pick a new direction if the Cucco stops moving.
extern "C" void fn_803324A8(char* actor) {
    extern unsigned char* gGameContext;
    extern const float lbl_80541EBC;
    extern const float lbl_80541ED0;
    extern float lbl_80541ED8;
    extern float lbl_80541EE0;
    extern float lbl_80541EE8;
    extern const float lbl_80541F14;
    extern const float lbl_80541F18;
    extern float lbl_80541F1C;
    extern float lbl_80541F20;
    extern const float lbl_80541F24;
    extern int Actor_FindNearestPlayer(char* actor, s32 handle, u16* angle, int* quadrant, f32* distance, int, int, int);
    extern void Actor_PlaySound(char* actor, u32 code, u32 c);
    extern s32 SpawnParticleEffect(u32 room, void* pos, f32 scale, u32 effect, u32, u32, u32, u32, u32);
    extern unsigned char* GetAreaManager(void);

    Cucco* cucco = (Cucco*)actor;
    f32 distance = 0.0f;
    int quadrant = -1;
    u16 angle = 0;

    if (*(s32*)(actor + 0x290) == 6 && cucco->state == 0 && cucco->position.z < lbl_80541EFC &&
    cucco->hitCooldown <= 0) {
        Actor_FindNearestPlayer(actor, cucco->handle, 0, &quadrant, &distance, 0, 0, 0);
        if (distance < lbl_80541ED8 && quadrant >= 0) {
            if (cucco->longFlee == 1) {
                cucco->fleeTimer = (s32)(enemyRandUnit((u32*)(gGameContext + GAME_RNG_SEED)) * lbl_80541F14) + 0xc8;
            } else {
                cucco->fleeTimer = (s32)(enemyRandUnit((u32*)(gGameContext + GAME_RNG_SEED)) * lbl_80541F18) + 0x64;
            }
            if (cucco->variant == 0) {
                SpawnParticleEffect(cucco->room, &cucco->position, lbl_80541EBC, 0x348, 0, 0, 0, 0, 1);
            } else {
                SpawnParticleEffect(cucco->room, &cucco->position, lbl_80541EBC, 0xd2, 0, 0, 0, 0, 1);
            }
            Actor_PlaySound(actor, 0x40001, 0);
            cucco->turnTimer = 0;
            cucco->turnPhase = 0;
            cucco->position.z = lbl_80541E9C;
            cucco->velocity.z = lbl_80541E9C;
            *(JGeometry::TVec3<f32>*)(actor + 0x2dc) = cucco->position;
            *(s32*)(actor + 0x294) = cucco->room;
            cucco->state = 1;
        } else {
            *(s32*)(actor + 0x280) = 0;
        }
    }

    if (*(s32*)(actor + 0x290) == 6 && cucco->state == 1) {
        *(s32*)(actor + 0x280) += 1;
        if (cucco->fleeTimer % 4 == 0) {
            if (*(s32*)(actor + 0x290) == 6) {
                f32 dx2;
                f32 dy2;
                f32 dx = cucco->position.x - *(f32*)(actor + 0x2dc);
                f32 dy = cucco->position.y - *(f32*)(actor + 0x2e0);
                dx2 = dx * dx;
                dy2 = dy * dy;
                f32 distanceSq = dx2 + dy2;
                *(s32*)(actor + 0x294) = cucco->room;
                *(JGeometry::TVec3<f32>*)(actor + 0x2dc) = cucco->position;
                if (*(s32*)(actor + 0x294) != cucco->room || !(distanceSq < lbl_80541F1C)) {
                    *(s32*)(actor + 0x280) = 0;
                    return;
                }
            }
        }
        if ((cucco->fast == 1 && *(s32*)(actor + 0x280) >= 10) || (cucco->fast == 0 && *(s32*)(actor + 0x280) >= 45)) {
            Actor_FindNearestPlayer(actor, cucco->handle, &angle, &quadrant, &distance, 0, 0, 0);
            if (quadrant >= 0 && ((cucco->fast == 0 && distance < lbl_80541EE0) ||
            (cucco->fast == 1 && distance < lbl_80541F20))) {
                cucco->turnTimer = 0x32;
                if (cucco->longFlee == 1) {
                    cucco->fleeTimer = (s32)(enemyRandUnit((u32*)(gGameContext + GAME_RNG_SEED)) * lbl_80541F14) + 0xc8;
                } else {
                    cucco->fleeTimer = (s32)(enemyRandUnit((u32*)(gGameContext + GAME_RNG_SEED)) * lbl_80541F18) + 0x64;
                }
                if (cucco->variant == 0) {
                    SpawnParticleEffect(cucco->room, &cucco->position, lbl_80541EBC, 0x348, 0, 0, 0, 0, 1);
                } else {
                    SpawnParticleEffect(cucco->room, &cucco->position, lbl_80541EBC, 0xd2, 0, 0, 0, 0, 1);
                }
                Actor_PlaySound(actor, 0x40001, 0);

                f32 speed = lbl_80541ED0;
                if (cucco->fast == 1) {
                    speed = lbl_80541EE8;
                }
                s32 room = cucco->room;
                if (((RoomMgr131DF*)GetAreaManager())->flag(room) == 0 || *(f32*)(actor + 0x2b4) == 0.0f) {
                    f32 bias = lbl_80541EBC;
                    f32 scale = lbl_80541ED0;
                    f32 spread = lbl_80541F24;
                    angle = (u16)(angle + (s32)(spread * (scale * enemyRandUnit((u32*)(gGameContext + GAME_RNG_SEED)) - bias)));
                    cucco->fleeVelocity.x = speed * JMath::sincosTable_.sinShort(angle);
                    cucco->fleeVelocity.y = speed * JMath::sincosTable_.cosShort(angle);
                } else {
                    cucco->fleeVelocity.x = speed * JMath::sincosTable_.sinShort(angle);

                }
            }
            *(s32*)(actor + 0x280) = 0;
        }
    }
}

extern "C" s32 fn_801F3D94(char* self, s32 n);
extern "C" s32 fn_801F82CC(void* mgr, char* a, u8 c, f32 f);
extern "C" void Actor_GetHitBoxCenter(char* a, f32* out);
extern "C" u8 Actor_ApplyHit(char* a, u32 x, void* p, u32 d, u32 buf, u32 i);
extern "C" u32 fn_801F2DB4(char* a, u32 b, u32 c, void* buf);
extern "C" u8 fn_801F2FAC(char* a);
extern "C" void Actor_PlaySound(char* a, u32 code, u32 z);
extern "C" s32 fn_801A4D1C(s32 h, void* p, void* q);
extern "C" s32 fn_801A6108(s32 h, void* p, void* q);
extern "C" s32 fn_801A4F5C(s32 h, void* p, void* q);
extern "C" s32 fn_801A46FC(s32 h, void* p, void* q);
extern float lbl_80541F28;

// Hits the actor with a nearby flame; true when the hit was taken.
static inline u8 enemyHitByFlame(char* p) {
    char* flame;
    s32 idx;
    u8 hit = 0;
    idx = fn_801F82CC(GetActorPool(), p, *(u8*)(p + 0x195), lbl_80541F28);
    if (idx >= 0 && idx != *(s32*)(p + 0x198)) {
        flame = (char*)ActorPool_GetByHandle(GetActorPool(), idx);
        u8 isFlame = 0;
        if (flame == 0) return isFlame;
        if (*(u32*)(flame + 0x1a0) == 'FLME') isFlame = 1;
        if (isFlame) {
            JGeometry::TVec3<f32> v;
            v.zero();
            Actor_GetHitBoxCenter(flame, &v.x);
            v -= *(JGeometry::TVec3<f32>*)(flame + 0x3c);
            hit = Actor_ApplyHit(p, *(u32*)(flame + 0x118), &v, 0, *(u32*)(flame + 0x168), *(u32*)(flame + 0x110));
        }
        if (hit) *(u8*)(flame + 0x164) = 1;
    }
    return hit;
}

// Count hits toward a Cucco swarm and choose how the bird flees after contact.
extern "C" void fn_80332A60(char* actor) {
    extern unsigned char* gGameContext;
    extern const f32 lbl_80541ED0;
    extern float lbl_80541F14, lbl_80541F18, lbl_80541EE8;
    CuccoHit hit;
    Cucco* cucco = (Cucco*)actor;
    JGeometry::TVec2<f32> position;
    JGeometry::TBox2<f32> hitBox;
    if (fn_801F3D94(actor, 1) == 0 && cucco->hitCooldown <= 0 && cucco->field_C4 == 0) {
        cucco->hitMask = 0x41302;
        if (cucco->hitsUntilSwarm > 0) {
            hit = CUCCO_HIT_NONE;
            hitBox.i.x = cucco->left;
            hitBox.i.y = cucco->top;
            hitBox.f.x = cucco->right;
            hitBox.f.y = cucco->bottom;
            position.x = cucco->position.x;
            position.y = cucco->position.y;
            hitBox.addPos(position);

            if (enemyHitByFlame(actor)) hit = CUCCO_HIT_FLAME;
            else if ((u8)fn_801F2DB4(actor, 'NULL', 'FLME', 0) || fn_801F2FAC(actor) ||
                     fn_801A4D1C(cucco->handle, &hitBox, &position) != 0 ||
                     fn_801A6108(cucco->handle, &hitBox, &position) != 0 ||
                     fn_801A4F5C(cucco->handle, &hitBox, &position) != 0 ||
                     fn_801A46FC(cucco->handle, &hitBox, &position) != 0) hit = CUCCO_HIT_NORMAL;
            if (hit > CUCCO_HIT_NONE) {
                if (cucco->longFlee == 1)
                    cucco->fleeTimer = (s32)(200.0f*enemyRandUnit((u32*)(gGameContext+GAME_RNG_SEED)))+200;
                else
                    cucco->fleeTimer = (s32)(100.0f*enemyRandUnit((u32*)(gGameContext+GAME_RNG_SEED)))+100;
                if (*(s32*)((char*)GetAreaManager()+4) != 1 || *(s32*)((char*)GetAreaManager()+8) != 2)
                    cucco->hitsUntilSwarm -= 1;
                if (cucco->variant == 0)
                    SpawnParticleEffect(cucco->room, (char*)&cucco->position, lbl_80541EBC, 0x348, 0, 0, 0, 0, 1);
                else
                    SpawnParticleEffect(cucco->room, (char*)&cucco->position, lbl_80541EBC, 0xd2, 0, 0, 0, 0, 1);
                Actor_PlaySound(actor, 0x40001, 0);
                if (cucco->hitsUntilSwarm == 0)
                    cucco->fleeTimer = (s32)(200.0f*enemyRandUnit((u32*)(gGameContext+GAME_RNG_SEED)))+200;
                if (hit == CUCCO_HIT_NORMAL || cucco->hitsUntilSwarm == 0) {
                    cucco->turnTimer = 0;
                    cucco->turnPhase = 0;
                    cucco->position.z = 0.0f;
                    cucco->velocity.z = 0.0f;
                    if (cucco->velocity.length() > 4.0f) {
                        cucco->velocity.normalize();
                        cucco->velocity.scale(4.0f);
                    }
                } else {
                    cucco->turnTimer = cucco->fleeTimer;
                    cucco->turnPhase = 0;
                    cucco->position.z = 0.0f;
                    cucco->velocity.z = 0.0f;
                    cucco->fleeVelocity = cucco->velocity;
                    cucco->fleeVelocity.normalize();
                    f32 speed = lbl_80541ED0;
                    if (cucco->fast == 1) speed = lbl_80541EE8;
                    cucco->fleeVelocity.scale(speed);
                }
                cucco->state = 1;
            }
        }
        cucco->hitMask = 0x1000;
    }
}

#pragma opt_propagation off
extern "C" void fn_80333078(char* this_) {
    int h;
    int idx = -1;
    if (*(int*)(this_ + 0x16c) != -1) {
        for (;;) {
            h = ActorPool_FindNextOfType(GetActorPool(), 0x4e495741, idx);
            idx = h;
            if (h < 0) break;
            char* obj = (char*)ActorPool_GetByHandle(GetActorPool(), h);
            if (obj == 0) continue;
            if (*(int*)(obj + 0x198) == *(int*)(this_ + 0x198)) continue;
            if (*(int*)(obj + 0x16c) != *(int*)(this_ + 0x16c)) continue;
            float margin = lbl_80541EEC;
            void* pos = obj + 0xc;
            int room = *(int*)(obj + 4);
            unsigned char result = IsOutsideAreaBounds(pos, room, margin);
            if (result && *(unsigned char*)(obj + 0xc4) != 1) continue;
            *(unsigned char*)(this_ + 0x11c) = 0;
            break;
        }
    }
}
#pragma opt_propagation reset
extern "C" void fn_80333148(char* actor) {
    // Initialize the enemy from its spawn flags and aim variant 1 toward a player or the center of the bounds.
    extern unsigned char* gGameContext;
    extern char* GetAreaManager(void);
    extern int Game_CountActivePlayers(unsigned char*);
    extern int Actor_FindNearestPlayer(char*, void*, u16*, int, int, s32*, int, int);
    extern void Players_SetGroupHoldMode(int, int);
    extern unsigned char TryPlayerPickUpActor(s32, s32, s32, s32);

    struct EnemyVirtuals {
        virtual void s00();
        virtual void s01();
        virtual void s02();
        virtual void s03();
        virtual void s04();
        virtual void s05();
        virtual void s06();
        virtual void s07();
        virtual void s08();
        virtual void s09();
        virtual void s10();
        virtual u8 s11();
        virtual void s12();
        virtual void s13();
    };

    s32 targetPlayer;
    u16 heading = 0;
    char* enemy = actor;

    *(f32*)(actor + 0x60) = -7.0f;
    *(f32*)(actor + 0x64) = -7.0f;
    *(f32*)(actor + 0x68) = 7.0f;
    *(f32*)(actor + 0x6c) = 7.0f;
    *(f32*)(actor + 0x80) = -7.0f;
    *(f32*)(actor + 0x84) = -7.0f;
    *(f32*)(actor + 0x88) = 7.0f;
    *(f32*)(actor + 0x8c) = 7.0f;
    *(s32*)(actor + 0x254) = 0;
    *(s32*)(actor + 0x258) = 0;
    *(s32*)(actor + 0x25c) = 0;
    *(s32*)(actor + 0x260) = 0;
    *(s32*)(actor + 0x234) = 0;
    *(s32*)(actor + 0x238) = 0;
    *(s32*)(actor + 0x23c) = 0;
    *(s32*)(actor + 0x240) = 0;
    *(s32*)(actor + 0x244) = 0;
    *(s32*)(actor + 0x248) = 0;
    *(s32*)(actor + 0x24c) = 0;
    *(s32*)(actor + 0x250) = 0;
    *(u16*)(actor + 0x94) = (*(u32*)(actor + 0x90) >> 4) & 0xf;
    *(s32*)(actor + 0x25c) = (*(u32*)(actor + 0x90) >> 8) & 3;
    actor[0x2a1] = (*(u32*)(actor + 0x90) >> 12) & 1;
    actor[0x2a2] = (*(u32*)(actor + 0x90) >> 13) & 1;
    actor[0x2a3] = (*(u32*)(actor + 0x90) >> 15) & 1;
    actor[0x2a7] = (*(u32*)(actor + 0x90) >> 14) & 1;
    actor[0x2a8] = 0;
    if (((EnemyVirtuals*)actor)->s11() == 1) {
        enemy[0x2a7] = 0;
    }
    enemy[0x2a4] = 1;
    enemy[0x2a5] = 1;
    *(s32*)(enemy + 0x290) = *(u32*)(enemy + 0x90) & 0xf;
    *(f32*)(enemy + 0x2d0) = *(f32*)(enemy + 0xc);
    *(f32*)(enemy + 0x2d4) = *(f32*)(enemy + 0x10);
    *(f32*)(enemy + 0x2d8) = *(f32*)(enemy + 0x14);
    *(s32*)(enemy + 0x108) = 1000;
    *(s32*)(enemy + 0x264) = 0;
    *(s32*)(enemy + 0x26c) = 0;
    {
        unsigned char* game = gGameContext;
        *(u32*)(game + GAME_RNG_SEED) = *(u32*)(game + GAME_RNG_SEED) * 0x19660d + 0x3c6ef35f;
        {
            u32 randomBits = (*(u32*)(game + GAME_RNG_SEED) >> 9) | 0x3f800000;
            *(s16*)(enemy + 0x29c) = 65536.0f * (*(f32*)&randomBits - 1.0f);
        }
    }
    *(s16*)(enemy + 0x29e) = 0;
    *(u8*)(enemy + 0x288) = 0xff;
    *(f32*)(enemy + 0x2b0) = 0.0f;
    *(s32*)(enemy + 0x2ac) = 0;
    *(s32*)(enemy + 0x298) = 0;
    *(s32*)(enemy + 0x270) = 0;
    *(s32*)(enemy + 0x274) = 0;
    *(s32*)(enemy + 0x278) = 0;
    *(s32*)(enemy + 0x27c) = 50;
    *(s32*)(enemy + 0x280) = 0;
    *(JGeometry::TVec3<f32>*)(enemy + 0x2dc) = *(JGeometry::TVec3<f32>*)(enemy + 0xc);
    *(s32*)(enemy + 0x294) = *(s32*)(enemy + 4);
    *(s32*)(enemy + 0x268) = 10;
    *(s32*)(enemy + 0x2f4) = 0;
    *(s32*)(enemy + 0x2f8) = 0;
    *(s32*)(enemy + 0x2fc) = 0;
    *(s32*)(enemy + 0x300) = 0;
    enemy[0x2a0] = 1;
    enemy[0x2a9] = 1;
    *(f32*)(enemy + 0x2b4) = 0.3f;
    *(s32*)(enemy + 0x28c) = 1;
    if (gGameContext[0x7f] == 0) {
        *(s32*)(enemy + 0x28c) = 4;
        s32 playersLeft = Game_CountActivePlayers(gGameContext);
        s32 playerShift = 0;
        for (; playersLeft > 0; playersLeft--) {
            if (((gGameContext[0x83] >> playerShift) & 3U) == 2) {
                enemy[0x2a0] = 0;
                break;
            }
            playerShift += 2;
        }
    }
    *(u8*)(enemy + 0x2a6) = 0;
    *(f32*)(enemy + 0x2b8) = 0.0f;
    *(f32*)(enemy + 0x2bc) = 0.0f;
    *(f32*)(enemy + 0x2c0) = 0.0f;
    *(f32*)(enemy + 0x3c) = 0.0f;
    *(f32*)(enemy + 0x40) = 0.0f;
    *(f32*)(enemy + 0x44) = 0.0f;
    *(f32*)(enemy + 0x2cc) = 0.0f;
    *(f32*)(enemy + 0x2c8) = 0.0f;
    *(f32*)(enemy + 0x2c4) = 0.0f;
    *(f32*)(enemy + 0x184) = 20.0f;
    *(s32*)(enemy + 0x284) = 0;
    *(JGeometry::TVec3<f32>*)(enemy + 0x2e8) = *(JGeometry::TVec3<f32>*)(enemy + 0xc);

    switch (*(s32*)(enemy + 0x290)) {
    default:
        *(s32*)(enemy + 0x230) = 0;
        *(s32*)(enemy + 0xb8) = 2;
        break;
    case 2:
    case 3:
    case 8:
        *(s32*)(enemy + 0x230) = 3;
        break;
    case 1:
        Actor_FindNearestPlayer(enemy, *(void**)(enemy + 0x198), &heading, 0, 0, &targetPlayer, 0, *(s32*)(enemy + 0x28c));
        *(s32*)(enemy + 0x240) = 10;
        if (targetPlayer == -1) {
            char* bounds = GetAreaManager();
            f32 dx = 0.5f * (*(f32*)(bounds + 0xcc) - *(f32*)(bounds + 0xd4)) + *(f32*)(bounds + 0xd4) - *(f32*)(enemy + 0xc);
            f32 dy = 0.5f * (*(f32*)(bounds + 0xd0) - *(f32*)(bounds + 0xd8)) + *(f32*)(bounds + 0xd8) - *(f32*)(enemy + 0x10);
            heading = enemyAngle(dx, dy);
        }
        *(f32*)(enemy + 0x2b8) = 3.0f * JMath::sincosTable_.sinShort(heading);
        *(f32*)(enemy + 0x2bc) = 3.0f * JMath::sincosTable_.cosShort(heading);
        if (*(f32*)(enemy + 0x2b8) >= 0.0f) *(s32*)(enemy + 0x98) = 0;
        else *(s32*)(enemy + 0x98) = 1;
        enemy[0x2a6] = 1;
        *(s32*)(enemy + 0x230) = 7;
        break;
    case 4:
        *(s32*)(enemy + 0x290) = 1;
        *(s32*)(enemy + 0x240) = 1000;
        *(s32*)(enemy + 0x230) = 6;
        break;
    case 5:
        *(s32*)(enemy + 0xb8) = 2;
        *(s32*)(enemy + 0x290) = 0;
        Players_SetGroupHoldMode(*(s32*)(enemy + 0x25c), 0);
        if (TryPlayerPickUpActor(*(s32*)(enemy + 0x25c), *(s32*)(enemy + 0x198), 0, 0) == 1) {
            *(s32*)(enemy + 0x230) = 3;
        } else {
            *(s32*)(enemy + 0x230) = 2;
        }
        break;
    case 6:
    case 7:
        *(s32*)(enemy + 0x230) = 0;
        *(s32*)(enemy + 0xb8) = 2;
        if (*(s32*)(enemy + 0x290) == 7) {
            *(s32*)(enemy + 0x290) = 6;
            *(s32*)(enemy + 0x230) = 1;
            if (*(u8*)(enemy + 0x2a2) == 1) {
                unsigned char* game = gGameContext;
                *(u32*)(game + GAME_RNG_SEED) = *(u32*)(game + GAME_RNG_SEED) * 0x19660d + 0x3c6ef35f;
                u32 randomBits = (*(u32*)(game + GAME_RNG_SEED) >> 9) | 0x3f800000;
                *(s32*)(enemy + 0x240) = (s32)(200.0f * (*(f32*)&randomBits - 1.0f)) + 0xc8;
            } else {
                unsigned char* game = gGameContext;
                *(u32*)(game + GAME_RNG_SEED) = *(u32*)(game + GAME_RNG_SEED) * 0x19660d + 0x3c6ef35f;
                u32 randomBits = (*(u32*)(game + GAME_RNG_SEED) >> 9) | 0x3f800000;
                *(s32*)(enemy + 0x240) = (s32)(100.0f * (*(f32*)&randomBits - 1.0f)) + 0x64;
            }
        }
        break;
    }
}

extern "C" void* fn_803336B0(char* this_, short how) {
    if (this_) {
        *(void**)this_ = lbl_804AB8C0;
        ReleaseEmitter(*(void**)(this_ + 0x2f4));
        ReleaseEmitter(*(void**)(this_ + 0x2f8));
        ReleaseEmitter(*(void**)(this_ + 0x2fc));
        ReleaseEmitter(*(void**)(this_ + 0x300));
        __dt__5ActorFv(this_, 0);
        if (how > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}


