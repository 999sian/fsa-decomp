// Functions imported from EverydaySimpleDev/FSA-Decomp (CC0).
// TU 801A0710-801A35AC (TENN). Remaining functions are not yet decompiled.
#include "types.h"
#include "std/math.h"
#include "Game/ItemBase.h"
#include "Game/RegionalOffsets.h"
#include "JSystem/JMath/JMath.h"
#include "JSystem/JGeometry/Vec.h"
#define GAME_ACTOR_USE_SDK_VEC
#include "Game/Actor.h"
extern "C" void Camera_AddFocusPoint(void*, void*);
extern "C" Vec* GetPlayerPosition(s32);
extern "C" void* GetActorPool(void);
extern "C" void* ActorPool_GetByHandle(void*, s32);
extern "C" void Actor_PlaySound(void*, s32, s32);
extern "C" void ApproachClamped(f32*, f32, f32, f32);

extern "C" void Actor_DrawSprite(void* this_, const char* name, s32 id, DrawRec* rec, s32 p5, f32 a, f32 b);
extern const char lbl_804684E8[];
static inline void TennSetScale(f32 (*m)[4], f32 x, f32 y, f32 z) {
    m[0][0] = x;
    m[0][1] = 0.0f;
    m[0][2] = 0.0f;
    m[1][0] = 0.0f;
    m[1][1] = y;
    m[1][2] = 0.0f;
    m[2][0] = 0.0f;
    m[2][1] = 0.0f;
    m[2][2] = z;
}
extern const f32 lbl_8053E4F0;
extern const f32 lbl_8053E4F4;
extern const f32 lbl_8053E4F8;
extern const f32 lbl_8053E4FC;
extern const f32 lbl_8053E504;
extern const f32 lbl_8053E53C;
extern const f32 lbl_8053E554;
extern const f32 lbl_8053E594;
extern const f32 lbl_8053E598;
extern const f32 lbl_8053E59C;
extern const f32 lbl_8053E5A0;
extern const f32 lbl_8053E5A4;
extern const f32 lbl_8053E5A8;
extern const f32 lbl_8053E5AC;
extern s32 lbl_804A2B90[];
extern s32 lbl_8053ABC0;
extern u8 lbl_8053ABC4;
extern u8 lbl_8053ABC5;
extern f32 lbl_8053A0F8;
extern const f32 lbl_8053E500;
extern const f32 lbl_8053E538;
extern const f32 lbl_8053E540;
extern const f32 lbl_8053E55C;
extern const f32 lbl_8053E518;
extern const f32 lbl_8053E51C;
extern const f32 lbl_8053E544;
extern const f32 lbl_8053E548;
extern const f32 lbl_8053E54C;
extern const f32 lbl_8053E550;
extern const f32 lbl_8053E558;
extern char* gGameContext;
extern void* gGraphicsMgr;

// from src/Game/fn_801A0710.cpp
extern "C" void Actor_DrawScaledTextureAndUpdateTimer(void* this_);
extern "C" void fn_801A0754(void* this_);

// TENN (vtable lbl_804A2BF4, ctor fn_80201294) cluster, part 1/9.
// draw() dispatcher - calls 2 sub-pieces (fn_801A0754/Actor_DrawScaledTextureAndUpdateTimer).
extern "C" void fn_801A0710(void* this_) {
    s32 state = *(s32*)((char*)this_ + 0x274);
    if (state == 0) {
        goto call0910;
    }
    if (state < 0) {
        goto skip;
    }
    if (state >= 3) {
        goto skip;
    }
    goto call0754;
call0910:
    Actor_DrawScaledTextureAndUpdateTimer(this_);
    goto skip;
call0754:
    fn_801A0754(this_);
skip:
    return;
}

extern "C" void fn_801A0754(void* this_) {
    DrawRec rec;
    f32 m[3][4];

    m[0][3] = 0.0f;
    m[1][3] = 0.0f;
    m[2][3] = 0.0f;
    TennSetScale(m, 1.2f, 1.2f, 1.2f);
    if (*(s32*)((char*)this_ + 0x274) == 2) {
        TennSetScale(m, 2.0f, 2.0f, 2.0f);
    }
    rec.w18 = m;
    rec.w30 = 0x11;
    ((u8*)&rec)[0x13] = (u8)(s32)*(f32*)((char*)this_ + 0x340);
    Actor_DrawSprite(this_, lbl_804684E8, *(s32*)((char*)this_ + 0x264) + 0x2ba, &rec, 0, 1.0f, 1.0f);
}

extern const f32 lbl_8053E508;
extern const f32 lbl_8053E50C;
extern const f64 lbl_8053E510;
extern s32 lbl_8053AF28;
extern const char* lbl_804A2BE4[];
extern "C" void* Archive10_GetResource(u32 type, const char* name);
extern "C" void Actor_DrawTexture(void* this_, void* res, DrawRec* rec, s32 n, f32 a, f32 b, f32 c);
extern "C" void Actor_DrawScaledTextureAndUpdateTimer(void* actor) {
    // Draw at the adjusted height, then split elapsed frames into seconds and hundredths.
    DrawRec draw;
    f32 scale[3][4];
    f32 savedY;
    f32 scaleX;
    f32 scaleY;

    savedY = *(f32*)((char*)actor + 0x10);
    scale[0][3] = 0.0f;
    scale[1][3] = 0.0f;
    scale[2][3] = 0.0f;
    scaleY = *(f32*)((char*)actor + 0x328);
    scaleX = *(f32*)((char*)actor + 0x324);
    scale[0][0] = scaleX;
    scale[0][1] = 0.0f;
    scale[0][2] = 0.0f;
    scale[1][0] = 0.0f;
    scale[1][1] = scaleY;
    scale[1][2] = 0.0f;
    scale[2][0] = 0.0f;
    scale[2][1] = 0.0f;
    scale[2][2] = scaleY;
    draw.w18 = scale;

    *(f32*)((char*)actor + 0x10) = savedY + (*(f32*)((char*)actor + 0x33c) - lbl_8053E500);
    Actor_DrawTexture(actor, Archive10_GetResource(0x54494D47, lbl_804A2BE4[*(s32*)((char*)actor + 0x264)]), &draw, 7, 0.0f, lbl_8053E504, 0.0f);
    *(f32*)((char*)actor + 0x10) = savedY;

    if (*(s32*)((char*)actor + 0x2c4) >= 0) {
        *(s16*)((char*)lbl_8053AF28 + 0x10) = (u8)*(s32*)((char*)actor + 0x26c);
        *(u8*)((char*)lbl_8053AF28 + 0x14) |= 1;
        s32 frames = *(s32*)((char*)actor + 0x2c4);
        f32 partialFrames = frames % 60;
        partialFrames = 100.0f * partialFrames;
        u8 hundredths = partialFrames / 60.0f;
        u8 seconds = frames / 60;
        *(u8*)((char*)lbl_8053AF28 + 0x12) = seconds;
        *(u8*)((char*)lbl_8053AF28 + 0x13) = hundredths;
        *(u8*)((char*)lbl_8053AF28 + 0x14) |= 2;
    }
}

// from src/Game/Tenn_update_801A0B8C.cpp
struct Tenn;
extern "C" void fn_801A17B8(Tenn* p);
extern "C" void fn_801A0F90(void* this_);
extern "C" void fn_801A0BE4(void* this_);

// TENN cluster, part 4/9 (88B). update() dispatcher - routes to 3
// private state handlers (fn_801A0BE4/fn_801A0F90/fn_801A17B8, landed
// alongside).
extern "C" void fn_801A0B8C(void* this_) {
    switch (*(s32*)((char*)this_ + 0x274)) {
        case 0: fn_801A17B8((Tenn*)this_); break;
        case 1: fn_801A0F90(this_); break;
        case 2: fn_801A0BE4(this_); break;
    }
}

// Steers toward the targeted players, then handles landing and deactivation.
extern "C" void fn_801A0BE4(void* actor) {
    char* targetSlot;
    char* ownerSlot;
    s32 playerIndex;
    s32 ownerHandle;
    char* tenn = (char*)actor;
    ((JGeometry::TVec3<f32>*)(tenn+0xc))->add(*(JGeometry::TVec3<f32>*)(tenn+0x3c));
    Camera_AddFocusPoint(*(void**)((char*)gGraphicsMgr+0x24), tenn+0xc);
    switch (*(s32*)(tenn+0x230)) {
    case 0x12:
        ownerHandle = *(s32*)(tenn+0x320);
        if (ownerHandle < 0) {
            *(s32*)(tenn+0x23c) = 50;
            *(f32*)(tenn+0x3c) = lbl_8053E4F0;
            *(f32*)(tenn+0x40) = lbl_8053E518;
            *(f32*)(tenn+0x44) = lbl_8053E51C;
            Actor_PlaySound(tenn,0x3004d,0);
            *(s32*)(tenn+0x230) = 0x13;
            break;
        }
        char* ownerActor = (char*)ActorPool_GetByHandle(GetActorPool(),ownerHandle);
        if (!ownerActor) {
            *(s32*)(tenn+0x23c) = 50;
            *(f32*)(tenn+0x3c) = lbl_8053E4F0;
            *(f32*)(tenn+0x40) = lbl_8053E518;
            *(f32*)(tenn+0x44) = lbl_8053E51C;
            Actor_PlaySound(tenn,0x3004d,0);
            *(s32*)(tenn+0x230) = 0x13;
            break;
        }
        targetSlot = tenn;
        ownerSlot = ownerActor;
        for (playerIndex = 0; playerIndex < 4; playerIndex++, targetSlot += 4, ownerSlot += 4) {
            if (*(s32*)(targetSlot+0x27c) >= 0) {
                f32 dx = *(f32*)(tenn+0xc)-GetPlayerPosition(playerIndex)->x;
                f32 dy = *(f32*)(tenn+0x10)-GetPlayerPosition(playerIndex)->y;
                f32 distance = std::sqrtf(dx*dx+dy*dy);
                if (distance > lbl_8053E500) {
                    f32 angle = JMath::atanTable_.atan2_(-dx,-dy);
                    angle *= lbl_8053E538;
                    s32 tableAngle = (s32)angle;
                    f32* sinCos = (f32*)((char*)JMath::sincosTable_.mTable + (((u16)tableAngle>>2)&0x3ff8));
                    *(f32*)(tenn+0x3c) = lbl_8053E53C * sinCos[0];
                    *(f32*)(tenn+0x40) = lbl_8053E53C * sinCos[1];
                } else {
                    *(s32*)(ownerSlot+0x2ac) = 1;
                    *(s32*)(tenn+0x23c) = 50;
                    *(f32*)(tenn+0x3c) *= lbl_8053E540;
                    *(f32*)(tenn+0x40) *= lbl_8053E540;
                    *(f32*)(tenn+0x44) = lbl_8053E51C;
                    Actor_PlaySound(tenn,0x3004d,0);
                    *(s32*)(tenn+0x230) = 0x13;
                }
            }
        }
        break;
    case 0x13:
        ApproachClamped((f32*)(tenn+0x340),lbl_8053E4F0,lbl_8053E544,lbl_8053E518);
        if (*(f32*)(tenn+0x14) <= lbl_8053E4F0) {
            Actor_PlaySound(tenn,0x3004c,0);
            *(f32*)(tenn+0x14) = lbl_8053E4F0;
            *(f32*)(tenn+0x44) = lbl_8053E51C;
        } else {
            *(f32*)(tenn+0x44) -= lbl_8053E544;
        }
        if (*(s32*)(tenn+0x23c)==0 || *(f32*)(tenn+0x340) < lbl_8053E4FC) tenn[0x11c]=0;
        break;
    }
}

extern "C" void Actor_PlaySound(void*, s32, s32);
extern "C" void ApproachClamped(f32*, f32, f32, f32);
extern "C" u8 Actor_GetOverlappingPlayerMask(void*, s32);
extern "C" s32 GetPlayerLinkTargetIndex(void);
extern "C" u8 Actor_HitOverlappingPlayers(void*, s32, s32, s32);
extern "C" s32 Actor_FindOverlappingPlayer(void*, f32*, u32*, u32, s32);
extern "C" u16 fn_8023CBC0(s32);
extern "C" u8 fn_802353AC(s32);
extern "C" s32 Game_CountActivePlayers(void*);
extern "C" void fn_8023B6CC(s32);
extern "C" void PlayPlayerSoundByIndex(s32, s32);
extern "C" u8 Player_IsEnabled(s32);
extern "C" s32 GetPlayerRoom(s32);
extern "C" u8 Players_GetField_0x454(s32);
extern "C" void Actor_FindNearestPlayer(void*, s32, u16*, s32, s32, s32, s32, s32);
extern "C" void* GetActorPool(void);
extern "C" void* ActorPool_GetByHandle(void*, s32);
extern "C" Vec* GetPlayerPosition(s32);
extern "C" s32 fn_801F2718(void*, u32);
extern "C" void Camera_AddFocusPoint(void*, void*);
extern "C" u8 IsOutsideAreaBounds(void*, f32, s32);
static inline f32 tennSinAt(const f32* table, s16 angle) {
    return table[((u16)angle >> 5) * 2];
}
static inline f32 tennCosAt(const f32* table, s16 angle) {
    return table[((u16)angle >> 5) * 2 + 1];
}

extern "C" void fn_801A0F90(void* this_) {
    s32 landed = 0;
    char* tenn = (char*)this_;
    u16 angle;
    s32 playerCount;
    s32 hitPlayer;
    s32 handle;
    char* owner;
    f32 speed;

    ((JGeometry::TVec3<f32>*)(tenn + 0xc))->add(*(JGeometry::TVec3<f32>*)(tenn + 0x3c));
    Camera_AddFocusPoint(*(void**)((char*)gGraphicsMgr + 0x24), tenn + 0xc);

    switch (*(s32*)(tenn + 0x230)) {
    case 0xe:
        *(s32*)(tenn + 0x230) = 0xf;
    case 0xf:
        if (*(f32*)(tenn + 0x3c) == lbl_8053E4F0 && *(f32*)(tenn + 0x40) == lbl_8053E4F0) {
            if (*(f32*)(tenn + 0x14) <= lbl_8053E4F0) {
                Actor_PlaySound(tenn, 0x3004c, 0);
                *(f32*)(tenn + 0x14) = 0.0f;
                *(f32*)(tenn + 0x44) = lbl_8053E518;
            } else {
                *(f32*)(tenn + 0x44) -= lbl_8053E544;
            }
            break;
        }
        if (*(f32*)(tenn + 0x14) <= 0.0f) {
            Actor_PlaySound(tenn, 0x3004c, 0);
            *(f32*)(tenn + 0x14) = 0.0f;
            *(f32*)(tenn + 0x44) = lbl_8053E51C;
        } else {
            *(f32*)(tenn + 0x44) -= lbl_8053E548;
        }
        ApproachClamped((f32*)(tenn + 0x14), lbl_8053E500, lbl_8053E548, lbl_8053E4F8);
        if (*(s32*)(tenn + 0x23c) != 0) break;
        *(f32*)(tenn + 0x60) = lbl_8053E54C;
        *(f32*)(tenn + 0x64) = lbl_8053E54C;
        *(f32*)(tenn + 0x68) = lbl_8053E550;
        *(f32*)(tenn + 0x6c) = lbl_8053E550;
        {
            u8 hitMask = Actor_GetOverlappingPlayerMask(tenn, -1);
            if (hitMask != 0) {
                hitPlayer = 0;
                for (s32 bits = hitMask; bits > 0; bits >>= 1) {
                    hitPlayer++;
                }
                hitPlayer -= 1;
                if (hitPlayer < 0) hitPlayer = 0;
                if (*(s32*)(tenn + 0x264) == hitPlayer || *(s32*)(tenn + 0x264) == GetPlayerLinkTargetIndex()) {
                    if (Actor_HitOverlappingPlayers(tenn, 0, -1, 1)) {
                        Actor_PlaySound(tenn, 0x3004d, 0);
                        landed = 1;
                        lbl_8053ABC5 = 1;
                        break;
                    }
                }
            }
        }
        *(f32*)(tenn + 0x60) = lbl_8053E554;
        *(f32*)(tenn + 0x64) = lbl_8053E554;
        *(f32*)(tenn + 0x68) = lbl_8053E53C;
        *(f32*)(tenn + 0x6c) = lbl_8053E53C;
        *(s32*)(tenn + 0x278) = Actor_FindOverlappingPlayer(tenn, 0, 0, 1, -1);
        if (*(s32*)(tenn + 0x278) < 0) break;
        if (*(s32*)(tenn + 0x264) != *(s32*)(tenn + 0x278) && *(s32*)(tenn + 0x264) != GetPlayerLinkTargetIndex()) break;
        {
            s32 blocked;
            if (*(s32*)(tenn + 0x278) < 0) {
                blocked = -1;
            } else {
                u16 playerState = fn_8023CBC0(*(s32*)(tenn + 0x278));
                if (playerState >= 0x43 && playerState < 0x6f) {
                    blocked = 1;
                } else {
                    blocked = 0;
                }
            }
            if (blocked != 0) break;
        }
        speed = lbl_8053A0F8;
        if (fn_802353AC(*(s32*)(tenn + 0x264))) speed = speed * lbl_8053E558;
        *(s32*)(tenn + 0x264) += 1;
        playerCount = Game_CountActivePlayers(gGameContext);
        if (*(s32*)(tenn + 0x264) >= playerCount) *(s32*)(tenn + 0x264) = 0;
        *(s32*)(tenn + 0x248) += 1;
        fn_8023B6CC(*(s32*)(tenn + 0x278));
        PlayPlayerSoundByIndex(*(s32*)(tenn + 0x278), 0x2003f);
        playerCount = Game_CountActivePlayers(gGameContext);
        if (*(s32*)(tenn + 0x248) < playerCount) {
            if (Player_IsEnabled(*(s32*)(tenn + 0x264))) {
                s32 room = *(s32*)(tenn + 0x4);
                if (room == GetPlayerRoom(*(s32*)(tenn + 0x264)) && !Players_GetField_0x454(*(s32*)(tenn + 0x264))) {
                    Actor_FindNearestPlayer(tenn, *(s32*)(tenn + 0x198), &angle, 0, 0, 0, *(s32*)(tenn + 0x264), 2);
                    {
                        char* game = gGameContext;
                        u32 randomBits;
                        f32 random;
                        *(u32*)(game + GAME_RNG_SEED) = *(u32*)(game + GAME_RNG_SEED) * 0x19660d + 0x3c6ef35f;
                        randomBits = (*(u32*)(game + GAME_RNG_SEED) >> 9) | 0x3f800000;
                        random = *(f32*)&randomBits - lbl_8053E4FC;
                        if (random < lbl_8053E544) angle -= 0x600;
                        else angle += 0x600;
                    }
                    *(f32*)(tenn + 0x3c) = tennSinAt((const f32*)JMath::sincosTable_.mTable, angle) * speed;
                    *(f32*)(tenn + 0x40) = tennCosAt((const f32*)JMath::sincosTable_.mTable, angle) * speed;
                    *(s32*)(tenn + 0x23c) = 0x1e;
                    handle = *(s32*)(tenn + 0x320);
                    if (handle >= 0) {
                        owner = (char*)ActorPool_GetByHandle(GetActorPool(), handle);
                        if (owner != 0) {
                            *(s32*)(owner + 0x254) += 1;
                            if (*(s32*)(owner + 0x254) > 999) *(s32*)(owner + 0x254) = 999;
                            *(s32*)(owner + 0x26c) += 1;
                            if (*(s32*)(owner + 0x26c) > 999) *(s32*)(owner + 0x26c) = 999;
                            if (*(s32*)(owner + 0x254) > 999) *(s32*)(owner + 0x254) = 999;
                            break;
                        }
                    }
                }
            }
        } else {
            handle = *(s32*)(tenn + 0x320);
            if (handle >= 0) {
                owner = (char*)ActorPool_GetByHandle(GetActorPool(), handle);
                if (owner != 0) {
                    *(s32*)(tenn + 0x248) = 0;
                    *(s32*)(tenn + 0x264) = 4;
                    if (Game_CountActivePlayers(gGameContext) > 1) {
                        *(s32*)(owner + 0x254) += 1;
                        if (*(s32*)(owner + 0x254) > 999) *(s32*)(owner + 0x254) = 999;
                        *(s32*)(owner + 0x26c) += 1;
                        if (*(s32*)(owner + 0x26c) > 999) *(s32*)(owner + 0x26c) = 999;
                    }
                    GetPlayerPosition(0);
                    GetPlayerPosition(0);
                    if (*(s32*)(tenn + 0x278) >= 0) {
                        f32 dx = *(f32*)(owner + 0xc) - *(f32*)(tenn + 0xc);
                        f32 dy = *(f32*)(owner + 0x10) - *(f32*)(tenn + 0x10);
                        f32 direction = JMath::atanTable_.atan2_(dx, dy);
                        direction *= lbl_8053E538;
                        s32 tableAngle = (s32)direction;
                        angle = (u16)tableAngle;
                        *(f32*)(tenn + 0x3c) = lbl_8053A0F8 * tennSinAt((const f32*)JMath::sincosTable_.mTable, tableAngle);
                        *(f32*)(tenn + 0x40) = lbl_8053A0F8 * tennCosAt((const f32*)JMath::sincosTable_.mTable, angle);
                        *(s32*)(tenn + 0x230) = 0x10;
                        break;
                    }
                }
            }
        }
        landed = 1;
        break;
    case 0x10:
        handle = fn_801F2718(tenn, 'TENN');
        if (*(f32*)(tenn + 0x14) <= 0.0f) {
            Actor_PlaySound(tenn, 0x3004c, 0);
            *(f32*)(tenn + 0x14) = 0.0f;
            *(f32*)(tenn + 0x44) = lbl_8053E51C;
        } else {
            *(f32*)(tenn + 0x44) -= lbl_8053E548;
        }
        if (lbl_8053ABC4 != 1) break;
        if (handle < 0) break;
        owner = (char*)ActorPool_GetByHandle(GetActorPool(), handle);
        if (owner == 0) break;
        *(s32*)(owner + 0x258) = 1;
        *(s32*)(tenn + 0x230) = 0xe;
        break;
    case 0x11:
        ApproachClamped((f32*)(tenn + 0x340), 0.0f, lbl_8053E544, lbl_8053E518);
        if (*(f32*)(tenn + 0x14) <= 0.0f) {
            Actor_PlaySound(tenn, 0x3004c, 0);
            *(f32*)(tenn + 0x14) = 0.0f;
            *(f32*)(tenn + 0x44) = lbl_8053E51C;
        } else {
            *(f32*)(tenn + 0x44) -= lbl_8053E544;
        }
        if (*(s32*)(tenn + 0x23c) == 0 || *(f32*)(tenn + 0x340) < lbl_8053E4FC) *(u8*)(tenn + 0x11c) = 0;
        break;
    }

    if (*(s32*)(tenn + 0x230) != 0x11
        && (*(s32*)(tenn + 0x108) == 0 || (u8)landed == 1 || IsOutsideAreaBounds(tenn + 0xc, lbl_8053E55C, *(s32*)(tenn + 0x4)))) {
        *(s32*)(tenn + 0x23c) = 50;
        if (*(s32*)(tenn + 0x108) != 0) {
            handle = *(s32*)(tenn + 0x320);
            if (handle >= 0) {
                owner = (char*)ActorPool_GetByHandle(GetActorPool(), handle);
                if (owner != 0) {
                    *(s32*)(owner + 0x268) = *(s32*)(tenn + 0x264);
                    s32* missCounts = (s32*)(owner + 0x28c);
                    missCounts[*(s32*)(tenn + 0x264)] += 1;
                }
            }
        }
        *(f32*)(tenn + 0x3c) *= lbl_8053E540;
        *(f32*)(tenn + 0x40) *= lbl_8053E540;
        *(f32*)(tenn + 0x44) = lbl_8053E51C;
        Actor_PlaySound(tenn, 0x3004d, 0);
        lbl_8053ABC0 = 1;
        *(s32*)(tenn + 0x230) = 0x11;
    }

    for (s32 i = 0; i < 4; i++) {
        if (*(s32*)(tenn + i * 4 + 0x238) > 0) {
            (*(s32*)(tenn + i * 4 + 0x238))--;
        }
    }
}

extern "C" {
u8 fn_802308E0(s32);
void* SpawnParticleEffect(s32 room, void* pos, s32 kind, s32 a, s32 b, s32 c, s32 d, s32 e, f32 scale);
void SetPlayerPoseAtPosition(s32, void*, s32, s32, s32, s32, s32);
u32 fn_8022C5EC(s32, s32);
s32 PlayerIndexToPadChannel(s32);
u32 Pad_GetTriggeredButtons(void*, s32, s32);
char* GetParticleSystem(void);
void forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(void*, void*);
void Players_SetGroupHoldMode(s32, s32);
void Players_RegisterArea(void* box, s32 room, s32 handle);
void Players_OfferInteractionInArea(void* box, s32 room, s32 handle, s32, s32);
s32 Talk_GetRequestingPlayer(s32);
u8 fn_802300EC(s32);
u8 Msg_OpenMessage(s32, s32, s32, s32, const JGeometry::TVec3<f32>&, s32);
void PlayerMgr_OfferInteraction(s32, s32, s32, s32, s32);
u8 Talk_PollMessageDone(s32);
s32 fn_8037EFB4(s32);
void fn_8038470C(s32, s32);
u8 Talk_IsFinished(s32, s32);
void Players_SetAllHoldMode(s32);
void Actor_PlayJingle(void*, s32);
void Sound_StartBgm(void*, s32, s32, s32);
void fn_8022AF44(void);
void fn_8022AF2C(void);
void Sound_SetBgmTempoMode(void* snd, s32 a);
void fn_80138B7C(void* game);
s32 Actor_CreateByID(void* mgr, u32 kind, s32 room, void* pos, u32 param, s32 a, s32 b);
s32 fn_801F68E0(void*);
void fn_80230C6C(s32);
void fn_8038938C(s32, s32);
u8 Talk_TryEndInteraction(s32, s32);
void fn_801F6884(void*);
s32 Actor_Spawn(void* mgr, u32 kind, s32 room, void* pos, s32 n);
}
extern void* gPadState;
extern void* gSoundMgr;
extern u8 gSaveSlots[];
extern s32 lbl_804A2BD0[];
extern const f32 lbl_8053E560;
extern const f32 lbl_8053E564;
extern const f32 lbl_8053E568;
extern const f32 lbl_8053E56C;
extern const f32 lbl_8053E570;
extern const f32 lbl_8053E574;
extern const f32 lbl_8053E578;
extern const f32 lbl_8053E57C;
extern const f32 lbl_8053E580;
extern const f32 lbl_8053E584;
extern const f32 lbl_8053E588;
extern const f32 lbl_8053E58C;
extern const f32 lbl_8053E590;

struct TennBox {
    f32 x0;
    f32 y0;
    f32 x1;
    f32 y1;
};

struct Tenn {
    void* vtable;
    s32 field_0x4;
    u8 pad8[4];
    f32 field_0xc;
    f32 field_0x10;
    f32 field_0x14;
    u8 pad18[0x48];
    f32 field_0x60;
    f32 field_0x64;
    f32 field_0x68;
    f32 field_0x6c;
    f32 field_0x70;
    f32 field_0x74;
    f32 field_0x78;
    f32 field_0x7c;
    f32 field_0x80;
    f32 field_0x84;
    f32 field_0x88;
    f32 field_0x8c;
    u32 field_0x90;    // spawn parameter
    u8 pad94[4];
    s32 field_0x98;
    u8 pad9C[0x14];
    s32 field_0xb0;
    u8 padB4[0x54];
    s32 field_0x108;   // draw priority
    u8 pad10C[0x8c];
    s32 field_0x198;
    u8 pad19C[0x94];
    s32 field_0x230;
    s32 field_0x234;
    s32 field_0x238;
    s32 field_0x23c;
    s32 field_0x240;
    s32 field_0x244;
    s32 field_0x248;
    s32 field_0x24c;
    s32 field_0x250;
    s32 field_0x254;
    s32 field_0x258;
    s32 field_0x25c;
    s32 field_0x260;
    s32 field_0x264;
    s32 field_0x268;
    s32 field_0x26c;
    u8 field_0x270;
    s32 field_0x274;
    s32 field_0x278;
    s32 ids[4];        // 0x27c
    s32 wins[4];       // 0x28c
    s32 flags[4];      // 0x29c
    s32 counts[4];     // 0x2ac
    u8 steps[4];       // 0x2bc
    s32 field_0x2c0;
    s32 field_0x2c4;
    s32 scores[20];    // 0x2c8
    s32 field_0x318;
    s32 field_0x31c;
    s32 field_0x320;
    f32 field_0x324;
    f32 field_0x328;
    f32 field_0x32c;
    f32 field_0x330;
    f32 field_0x334;
    f32 field_0x338;
    f32 field_0x33c;
    f32 field_0x340;
    void* emitters[4]; // 0x344
};

struct TennBoxWords {
    u32 w[4];
};

#define TENN(o) (p->field_##o)

static inline void tennBounce(Tenn* p) {
    TENN(0x24c) = 1;
    TENN(0x248) = 0;
    TENN(0x238) = 0;
    TENN(0x33c) = lbl_8053E578;
    TENN(0x324) = lbl_8053E57C;
    TENN(0x328) = lbl_8053E580;
    TENN(0x32c) = lbl_8053E584;
}

static inline void tennShakePlayer(Tenn* p, s32 player) {
    if (player >= 0) {
        s32 anim = 0x3c;
        u8 step;
        if (p->emitters[player] == 0) {
            s32 room = TENN(0x4);
            p->emitters[player] = SpawnParticleEffect(room, GetPlayerPosition(player), 0x565, 0, -1, 0, 0, 1, lbl_8053E544);
            PlayPlayerSoundByIndex(player, 0x2002a);
        }
        p->counts[player]++;
        p->steps[player] = (p->counts[player] / 6) % 4;
        step = p->steps[player];
        if (step == 0) {
            anim = 0x3e;
        } else if (step == 1) {
            anim = 0x3d;
        } else if (step == 2) {
            anim = 0x3f;
        }
        SetPlayerPoseAtPosition(player, GetPlayerPosition(player), anim, 0xff, -0x80, -0x80, 1);
    }
}

static inline void tennLaunchBall(Tenn* p, Tenn* o) {
    JGeometry::TVec3<f32> vel;
    u16 ang;
    vel.zero();
    if (o->field_0x264 >= 4) {
        o->field_0x264 = TENN(0x268);
    }
    lbl_8053A0F8 = 0.25f * (f32)TENN(0x254) + 2.0f;
    if (lbl_8053A0F8 > 7.0f) {
        lbl_8053A0F8 = 7.0f;
    }
    Actor_PlaySound(p, 0x40091, 0);
    Actor_FindNearestPlayer(p, TENN(0x198), &ang, 0, 0, 0, o->field_0x264, 2);
    vel.x = lbl_8053A0F8 * JMath::sincosTable_.sinShort(ang);
    vel.y = lbl_8053A0F8 * JMath::sincosTable_.cosShort(ang);
    *(JGeometry::TVec3<f32>*)((char*)o + 0x3c) = vel;
}

static inline u8 tennShowMessage(s32 player, s32 msg, JGeometry::TVec3<f32> pos, s32 room, s32 handle, s32 flags) {
    return Msg_OpenMessage(player, msg, handle, room, pos, flags);
}

static inline void tennServeBall(Tenn* p) {
    TENN(0x33c) = lbl_8053E578;
    TENN(0x24c) = 1;
    TENN(0x248) = 0;
    TENN(0x238) = 0;
    TENN(0x324) = lbl_8053E57C;
    TENN(0x328) = lbl_8053E580;
    TENN(0x32c) = lbl_8053E584;
    if (TENN(0x254) != 0) {
        SpawnParticleEffect(TENN(0x4), &TENN(0xc), 300, 0, 1, 0, 0, 1, TENN(0x324));
    }
}

static inline void tennSaveCount(u8* rec, s32 count) {
    if (*(u16*)(rec + 0x34) < (u16)count) {
        *(u16*)(rec + 0x34) = count;
        fn_8038470C(0, 0x357);
    } else {
        fn_8038470C(0, 0x358);
    }
}

static inline f32 gameRandomUnit(char* game) {
    u32 bits;
    *(u32*)(game + GAME_RNG_SEED) = *(u32*)(game + GAME_RNG_SEED) * 0x19660d + 0x3c6ef35f;
    bits = (*(u32*)(game + GAME_RNG_SEED) >> 9) | 0x3f800000;
    return *(f32*)&bits - 1.0f;
}

static inline f32 gameRandom(char* game) {
    return gameRandomUnit(game);
}

static inline f32 tennRandom(void) {
    return gameRandom(gGameContext);
}

/* Spawns a rupee of the given kind and throws it down in a random direction. */
static inline void tennThrowRupee(Tenn* p, s32 kind, JGeometry::TVec3<f32>& vel) {
    s32 id = Actor_Spawn(GetActorPool(), 'RUPY', TENN(0x4), &TENN(0xc), kind | 0x220000);
    if (id >= 0) {
        char* o = (char*)ActorPool_GetByHandle(GetActorPool(), id);
        if (o != 0) {
            vel.x = 2.0f - 3.0f * tennRandom();
            vel.y = 3.0f - 2.0f * tennRandom();
            vel.z = 5.0f * tennRandom() + 5.0f;
            *(JGeometry::TVec3<f32>*)(o + 0x3c) = vel;
        }
    }
}

static inline void tennFocusCamera(const JGeometry::TVec3<f32>& pos) {
    char* cam = *(char**)((char*)gGraphicsMgr + 0x24);
    if (*(u8*)(cam + 0x7f5) == 0) {
        *(u8*)(cam + 0x7f4) = 1;
        *(s32*)(cam + 0x7f8) = 4;
        *(f32*)(cam + 0x7fc) = pos.x;
        *(f32*)(cam + 0x800) = pos.y;
        *(f32*)(cam + 0x804) = pos.z;
        *(u8*)(cam + 0x7f6) = 0;
    }
}

extern "C" void fn_801A17B8(Tenn* p) {
    s32 i;
    s32 j;
    s32 id;
    JGeometry::TVec3<f32> pos;
    pos = *(const JGeometry::TVec3<f32>*)&TENN(0xc);
    JGeometry::TVec3<f32> pos2;
    pos2.set(*(const JGeometry::TVec3<f32>*)&TENN(0xc));

    ApproachClamped(&TENN(0x33c), 0.0f, 0.3f, 1.0f);
    ApproachClamped(&TENN(0x324), TENN(0x330), 0.2f, 0.1f);
    ApproachClamped(&TENN(0x328), TENN(0x334), 0.2f, 0.1f);

    if (TENN(0x230) == 0xb || TENN(0x230) == 0xc) {
        for (i = 0; i < 4; i++) {
            if (p->ids[i] >= 0 && p->counts[i] != 0) {
                if (p->flags[i] == 0) {
                    if (fn_802308E0(p->ids[i]) != 1) continue;
                    p->flags[i] = 1;
                    for (j = 0; j < 4; j++) {
                        if (i == ((s32 (*)(s32))GetPlayerLinkTargetIndex)(j)) {
                            p->ids[j] = j;
                            p->counts[j] = 1;
                            p->flags[j] = 1;
                        }
                    }
                }
                tennShakePlayer(p, p->ids[i]);
                if (fn_8022C5EC(p->ids[i], 0xf) != 0) {
                    p->counts[i] += 5;
                }
                if (Pad_GetTriggeredButtons(gPadState, PlayerIndexToPadChannel(p->ids[i]), 0x300) != 0) {
                    p->counts[i] += 5;
                }
                if (p->counts[i] >= 0x168) {
                    for (j = 0; j < 4; j++) {
                        if (i == ((s32 (*)(s32))GetPlayerLinkTargetIndex)(j)) {
                            if (p->emitters[j] != 0) {
                                void* manager = *(void**)(GetParticleSystem() + 0xc);
                                forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(manager, p->emitters[j]);
                                p->emitters[j] = 0;
                            }
                            p->ids[j] = -1;
                        }
                    }
                    if (p->emitters[i] != 0) {
                        void* manager = *(void**)(GetParticleSystem() + 0xc);
                        forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(manager, p->emitters[i]);
                        p->emitters[i] = 0;
                    }
                    Players_SetGroupHoldMode(p->ids[i], 0);
                    p->ids[i] = -1;
                }
            }
        }
    }

    pos.y -= lbl_8053E568;
    JGeometry::TVec3<f32> pos3 = *(JGeometry::TVec3<f32>*)&TENN(0xc);
    TennBox box;
    box.x0 = TENN(0x60);
    box.y0 = TENN(0x64);
    box.x1 = TENN(0x68);
    box.y1 = TENN(0x6c);
    box.x0 += TENN(0xc);
    box.y0 += TENN(0x10);
    box.x1 += TENN(0xc);
    box.y1 += TENN(0x10);
    Players_RegisterArea(&box, TENN(0x4), TENN(0x198));
    *(TennBoxWords*)&box = *(TennBoxWords*)&TENN(0x70);
    f32* at = &TENN(0xc);
    box.x0 += TENN(0xc);
    box.y0 += TENN(0x10);
    box.x1 += TENN(0xc);
    box.y1 += TENN(0x10);

    switch (TENN(0x230)) {
    case 0:
        if (TENN(0x244) != 0) break;
        TENN(0x2c0) = Game_CountActivePlayers(gGameContext);
        TENN(0x230) = 1;
    case 1: {
        f32 dist;
        s32 found;
        s32 msg;
        Actor_FindNearestPlayer(p, TENN(0x198), 0, (s32)&found, (s32)&dist, 0, 0, 0);
        if (found < 0) break;
        if (dist > lbl_8053E568) break;
        Players_OfferInteractionInArea(&box, TENN(0x4), TENN(0x198), 1, 0);
        TENN(0x278) = Talk_GetRequestingPlayer(TENN(0x198));
        if (TENN(0x278) < 0) break;
        if (!fn_802300EC(TENN(0x278))) break;
        msg = 0x352;
        if (TENN(0x270) == 1) msg = 0x371;
        if (tennShowMessage(TENN(0x278), msg, pos, TENN(0x4), TENN(0x198), 0x100)) {
            TENN(0x230) = 2;
        }
        break;
    }
    case 2:
        tennFocusCamera(pos3);
        PlayerMgr_OfferInteraction(TENN(0x278), TENN(0x4), TENN(0x198), 0, 0);
        if (Talk_PollMessageDone(TENN(0x278))) {
            switch (fn_8037EFB4(TENN(0x278))) {
            case 0:
                fn_8038470C(TENN(0x278), 0x354);
                TENN(0x230) = 3;
                break;
            case 1:
                fn_8038470C(TENN(0x278), 0x353);
                TENN(0x230) = 0xd;
                break;
            }
        }
        break;
    case 3:
        tennFocusCamera(pos3);
        PlayerMgr_OfferInteraction(TENN(0x278), TENN(0x4), TENN(0x198), 0, 0);
        if (Talk_IsFinished(TENN(0x278), TENN(0x198))) {
            Players_SetAllHoldMode(0);
            TENN(0x2c4) = 0xe10;
            Actor_PlayJingle(p, 0x3a);
            Sound_StartBgm(gSoundMgr, 0x1000007, 1, 0);
            fn_8022AF44();
            TENN(0x230) = 4;
        }
        break;
    case 4: {
        lbl_8053ABC0 = 0;
        lbl_8053ABC4 = 0;
        TENN(0x320) = Actor_CreateByID(GetActorPool(), 'TENN', TENN(0x4), &pos2, 1, -1, -1);
        s32 id = TENN(0x320);
        if (id < 0) break;
        Tenn* o = (Tenn*)ActorPool_GetByHandle(GetActorPool(), id);
        if (o == 0) break;
        o->field_0x320 = TENN(0x198);
        o->field_0x264 = TENN(0x268);
        TENN(0x23c) = 200;
        TENN(0x250) = (s32)(lbl_8053E56C * tennRandom());
        TENN(0x254) = 0;
        TENN(0x258) = 0;
        TENN(0x230) = 5;
        break;
    }
    case 5:
        Camera_AddFocusPoint(*(void**)((char*)gGraphicsMgr + 0x24), at);
        p->scores[TENN(0x318)] = TENN(0x254);
        if (p->scores[TENN(0x318)] > 999) {
            p->scores[TENN(0x318)] = 999;
        }
        TENN(0x2c4)--;
        if (TENN(0x2c4) < 0) {
            TENN(0x2c4) = 0;
        }
        if (TENN(0x2c4) / 60 <= 11 && TENN(0x2c4) % 60 == 0 && TENN(0x2c4) > 60) {
            Actor_PlayJingle(p, 0x3f);
            Sound_SetBgmTempoMode(gSoundMgr, 1);
        }
        if (p->scores[TENN(0x318)] > TENN(0x31c)) {
            TENN(0x31c) = p->scores[TENN(0x318)];
        }
        if (TENN(0x2c4) == 0) {
            if (TENN(0x23c) > 2 || lbl_8053ABC0 == 1) {
                Actor_PlayJingle(p, 0x3b);
                Sound_SetBgmTempoMode(gSoundMgr, 0);
                s32 id = TENN(0x320);
                if (id >= 0) {
                    char* o = (char*)ActorPool_GetByHandle(GetActorPool(), id);
                    if (o != 0) {
                        *(s32*)(o + 0x108) = 0;
                    }
                }
                TENN(0x24c) = 0;
                TENN(0x250) = 0x32;
                if (lbl_8053ABC5 == 1) {
                    TENN(0x250) = 0x78;
                }
                TENN(0x2c4) = -1;
                TENN(0x230) = 6;
                break;
            }
        } else if (lbl_8053ABC0 == 1) {
            TENN(0x318)++;
            if (TENN(0x318) >= 20) {
                TENN(0x318) = 19;
            }
            TENN(0x230) = 4;
            break;
        }
        if (TENN(0x23c) != 0) {
            if (TENN(0x23c) == 1) {
                s32 id = TENN(0x320);
                if (id >= 0) {
                    Tenn* o = (Tenn*)ActorPool_GetByHandle(GetActorPool(), id);
                    if (o != 0) {
                        tennLaunchBall(p, o);
                    }
                }
                tennServeBall(p);
            }
        } else if (TENN(0x258) == 0) {
            f32 dx;
            f32 dy;
            f32 len;
            s32 id = TENN(0x320);
            if (id < 0) break;
            Tenn* o = (Tenn*)ActorPool_GetByHandle(GetActorPool(), id);
            if (o == 0) break;
            dx = o->field_0xc - o->field_0xc;
            dy = o->field_0xc - o->field_0x10;
            len = std::sqrtf(dx * dx + dy * dy);
            if (len > lbl_8053E588) {
                lbl_8053ABC4 = 1;
            }
        } else {
            lbl_8053ABC4 = 0;
            if (TENN(0x2c0) == 1) {
                TENN(0x254)++;
                if (TENN(0x254) >= 999) {
                    TENN(0x254) = 999;
                }
                TENN(0x26c)++;
                if (TENN(0x26c) >= 999) {
                    TENN(0x26c) = 999;
                }
            }
            if (TENN(0x254) >= 999 || TENN(0x26c) >= 999) {
                s32 id = TENN(0x320);
                if (id >= 0) {
                    char* o = (char*)ActorPool_GetByHandle(GetActorPool(), id);
                    if (o != 0) {
                        *(s32*)(o + 0x108) = 0;
                        TENN(0x2c4) = 0;
                    }
                }
            }
            TENN(0x258) = 0;
            TENN(0x23c) = 2;
            Actor_PlaySound(p, 0x40080, 0);
            if (TENN(0x254) < 10) {
                TENN(0x250) ^= 1;
            } else if ((TENN(0x254) & 7) == 0) {
                TENN(0x250) = (TENN(0x254) >> 1) & 1;
            } else {
                TENN(0x250) = (s32)(lbl_8053E56C * tennRandom());
            }
        }
        break;
    case 6:
        Camera_AddFocusPoint(*(void**)((char*)gGraphicsMgr + 0x24), at);
        TENN(0x250)--;
        if (TENN(0x250) <= 0) {
            TENN(0x250) = 0;
            if (fn_801F68E0(GetActorPool()) != 0) {
                for (s32 k = 0; k < 4; k++) {
                    fn_80230C6C(k);
                }
                TENN(0x230) = 7;
            }
        }
        break;
    case 7:
        PlayerMgr_OfferInteraction(0, GetPlayerRoom(0), TENN(0x198), 0, 0);
        if (Talk_GetRequestingPlayer(TENN(0x198)) == 0) {
            tennShowMessage(0, 0x356, pos, TENN(0x4), TENN(0x198), 0x102);
            TENN(0x23c) = 0;
            TENN(0x230) = 8;
        }
        break;
    case 8:
        Camera_AddFocusPoint(*(void**)((char*)gGraphicsMgr + 0x24), at);
        PlayerMgr_OfferInteraction(0, GetPlayerRoom(0), TENN(0x198), 0, 0);
        if (Talk_PollMessageDone(0)) {
            TENN(0x250) = 0;
            fn_80138B7C(gGameContext);
            fn_8022AF2C();
            if (TENN(0x26c) == 0) {
                fn_8038470C(0, 0x35b);
            } else {
                u8* rec;
                fn_8038938C(0, TENN(0x26c));
                tennSaveCount(gSaveSlots + *(s32*)(gSaveSlots + 0x10) * 0xc8, TENN(0x26c));
                rec = gSaveSlots + *(s32*)(gSaveSlots + 0x10) * 0xc8;
                if (*(u16*)(rec + 0x36) < (u16)TENN(0x31c)) {
                    *(u16*)(rec + 0x36) = TENN(0x31c);
                }
            }
            TENN(0x258) = 0;
            TENN(0x25c) = 0;
            TENN(0x230) = 9;
        }
        break;
    case 9:
        Camera_AddFocusPoint(*(void**)((char*)gGraphicsMgr + 0x24), at);
        PlayerMgr_OfferInteraction(0, GetPlayerRoom(0), TENN(0x198), 0, 0);
        if (Talk_PollMessageDone(0) && Talk_TryEndInteraction(0, TENN(0x198))) {
            s32 best;
            s32 wins;
            s32 bestIdx;
            if (TENN(0x26c) == 0) {
                fn_801F6884(GetActorPool());
                TENN(0x270) = 1;
                TENN(0x230) = 0;
                break;
            }
            TENN(0x25c) = TENN(0x31c) * 10;
            if (TENN(0x25c) > 500) {
                TENN(0x25c) = 500;
            }
            s32 k;
            best = -1;
            bestIdx = -1;
            for (k = 0; k < 4; k++) {
                wins = p->wins[k];
                if (wins > 0) {
                    if (best < 0 && wins != 0) {
                        p->ids[k] = k;
                        best = wins;
                        bestIdx = k;
                    } else if (best < wins) {
                        p->ids[k] = k;
                        p->ids[bestIdx] = -1;
                        best = wins;
                        bestIdx = k;
                    }
                }
            }
            for (s32 n = 0; n < 4; n++) {
                if (p->wins[n] > 0 && bestIdx != n && best == p->wins[n]) {
                    p->ids[n] = n;
                }
            }
            if (bestIdx < 0) {
                TENN(0x258) = 1;
                Actor_PlaySound(p, 0x3004d, 0);
                TENN(0x320) = Actor_CreateByID(GetActorPool(), 'TENN', TENN(0x4), &pos2, 2, -1, -1);
                id = TENN(0x320);
                if (id >= 0) {
                    Tenn* o = (Tenn*)ActorPool_GetByHandle(GetActorPool(), id);
                    if (o != 0) {
                        tennBounce(p);
                        o->field_0x264 = 4;
                    }
                }
            } else {
                for (s32 n = 0; n < 4; n++) {
                    if (p->ids[n] >= 0) {
                        TENN(0x320) = Actor_CreateByID(GetActorPool(), 'TENN', TENN(0x4), &pos2, 2, -1, -1);
                        id = TENN(0x320);
                        if (id >= 0) {
                            Tenn* o = (Tenn*)ActorPool_GetByHandle(GetActorPool(), id);
                            if (o != 0) {
                                tennBounce(p);
                                o->field_0x264 = n;
                                o->field_0x320 = TENN(0x198);
                                o->ids[n] = p->ids[n];
                            }
                        }
                    }
                }
            }
            TENN(0x230) = 10;
        }
        break;
    case 10:
        Camera_AddFocusPoint(*(void**)((char*)gGraphicsMgr + 0x24), at);
        if (TENN(0x258) == 0) {
            j = 0;
            for (s32 k = 0; k < 4; k++) {
                if (p->ids[k] >= 0) {
                    j++;
                    if (p->counts[k] != 0) {
                        j--;
                    }
                }
            }
            if (j != 0) break;
        } else {
            pos2.x = TENN(0xc);
            pos2.y = TENN(0x10);
            pos2.z = TENN(0x14);
            pos2.y -= lbl_8053E500;
            TENN(0x23c) = 0x50;
            Actor_PlaySound(p, 0x4000e, 0);
            p->emitters[0] = SpawnParticleEffect(TENN(0x4), &pos2, 0x565, 0, 1, 0, 0, 1, lbl_8053E58C);
        }
        fn_801F6884(GetActorPool());
        s32 kind;
        s32 tries;
        s32 amount;
        tries = 0;
        amount = TENN(0x26c) * 40;
        if (amount > 9999) {
            amount = 9999;
        }
        while (amount > 0 && tries < 200) {
            kind = (s32)(4.5f * tennRandom());
            if (amount >= lbl_804A2BD0[kind]) {
                amount -= lbl_804A2BD0[kind];
                JGeometry::TVec3<f32> vel;
                tennThrowRupee(p, kind, vel);
            }
            tries++;
        }
        ((Actor*)p)->v10(0xff, 1);
        TENN(0x230) = 0xb;
        break;
    case 0xb:
        if (TENN(0x258) != 0 && TENN(0x23c) == 0 && p->emitters[0] != 0) {
            void* manager = *(void**)(GetParticleSystem() + 0xc);
            forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(manager, p->emitters[j]);
            p->emitters[0] = 0;
            TENN(0x258) = 0;
        }
        Players_OfferInteractionInArea(&box, TENN(0x4), TENN(0x198), 1, 0);
        TENN(0x278) = Talk_GetRequestingPlayer(TENN(0x198));
        if (TENN(0x278) < 0) break;
        if (!fn_802300EC(TENN(0x278))) break;
        if (tennShowMessage(TENN(0x278), 0x35c, pos, TENN(0x4), TENN(0x198), 0x100)) {
            TENN(0x230) = 0xc;
        }
        break;
    case 0xc:
        tennFocusCamera(pos3);
        Players_OfferInteractionInArea(&box, TENN(0x4), TENN(0x198), 1, 0);
        if (Talk_IsFinished(TENN(0x278), TENN(0x198))) {
            TENN(0x230) = 0xb;
        }
        break;
    case 0xd:
        tennFocusCamera(pos3);
        Players_OfferInteractionInArea(&box, TENN(0x4), TENN(0x198), 1, 0);
        if (Talk_IsFinished(TENN(0x278), TENN(0x198))) {
            Players_SetAllHoldMode(0);
            TENN(0x230) = 0;
            TENN(0x244) = 100;
        }
        break;
    }

    s32 mode = TENN(0x24c);
    if (TENN(0x238) == 0) {
        s32 idx = (TENN(0x98) << 2) + TENN(0x248);
        switch (mode) {
        case 0:
            TENN(0x264) = lbl_804A2B90[idx];
            break;
        case 1:
            TENN(0x264) = 3;
            TENN(0x24c) = 0;
            TENN(0x238) = 10;
            TENN(0x248) = 3;
            break;
        }
        if ((TENN(0x248) & 1) == 0) {
            TENN(0x238) = 12;
        } else {
            TENN(0x238) = 10;
        }
        TENN(0x248)++;
        TENN(0x248) &= 3;
    }
    if (TENN(0x238) > 0)  TENN(0x238)--;
    if (TENN(0x23c) > 0) TENN(0x23c)--;
    if (TENN(0x240) > 0) TENN(0x240)--;
    if (TENN(0x244) > 0) TENN(0x244)--;
}

extern "C" void __dt__5ActorFv(void* this_, int flag);
extern "C" void __dl__FPv(void* this_);
extern "C" void ReleaseEmitter(void* handle);
extern "C" void fn_8022AF2C(void);
extern "C" void fn_80138B7C(void* game);
extern "C" void Sound_SetBgmTempoMode(void* snd, s32 a);
extern char* gGameContext;
extern void* gGraphicsMgr;
extern void* gSoundMgr;

struct Handles_tenn { u8 pad[0x344]; void* h[4]; };
// TENN destructor
extern void* lbl_804A2BF4[];
extern "C" void* fn_801A2F90(char* this_, s16 freeFlag) {
    if (this_ != 0) {
        *(void**)this_ = lbl_804A2BF4;
        if (*(s32*)(this_ + 0x274) == 0) {
            s32 state = *(s32*)(this_ + 0x230);
            if (state == 5 || state == 6) {
                fn_8022AF2C();
                if (*(s32*)(gGameContext + 0x4c) != 9) {
                    fn_80138B7C(gGameContext);
                    Sound_SetBgmTempoMode(gSoundMgr, 0);
                }
            }
        }
        for (int i = 0; i < 4; i++) {
            ReleaseEmitter(((Handles_tenn*)this_)->h[i]);
        }
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

// TENN init: clears the rally/score state and sets up the actor for its kind
// (spawn parameter & 0xF): 0 = the court/ball controller, 1 and 2 = overlay sprites.
extern "C" void Tenn_Init(char* this_) {
    Tenn* p = (Tenn*)this_;
    TENN(0x248) = 0;
    TENN(0x24c) = 0;
    TENN(0x250) = 0;
    TENN(0x254) = 0;
    TENN(0x258) = 0;
    TENN(0x25c) = 0;
    TENN(0x260) = 0;
    TENN(0x238) = 0;
    TENN(0x23c) = 0;
    TENN(0x240) = 0;
    TENN(0x244) = 0;
    p->scores[0] = 0;
    p->scores[1] = 0;
    p->scores[2] = 0;
    p->scores[3] = 0;
    p->scores[4] = 0;
    p->scores[5] = 0;
    p->scores[6] = 0;
    p->scores[7] = 0;
    p->scores[8] = 0;
    p->scores[9] = 0;
    p->scores[10] = 0;
    p->scores[11] = 0;
    p->scores[12] = 0;
    p->scores[13] = 0;
    p->scores[14] = 0;
    p->scores[15] = 0;
    p->scores[16] = 0;
    p->scores[17] = 0;
    p->scores[18] = 0;
    p->scores[19] = 0;
    p->wins[0] = 0;
    p->ids[0] = -1;
    p->flags[0] = 0;
    p->counts[0] = 0;
    p->steps[0] = 0;
    p->emitters[0] = 0;
    p->wins[1] = 0;
    p->ids[1] = -1;
    p->flags[1] = 0;
    p->counts[1] = 0;
    p->steps[1] = 0;
    p->emitters[1] = 0;
    p->wins[2] = 0;
    p->ids[2] = -1;
    p->flags[2] = 0;
    p->counts[2] = 0;
    p->steps[2] = 0;
    p->emitters[2] = 0;
    p->wins[3] = 0;
    p->ids[3] = -1;
    p->flags[3] = 0;
    p->counts[3] = 0;
    p->steps[3] = 0;
    p->emitters[3] = 0;
    TENN(0x31c) = 0;
    TENN(0x2c4) = -1;
    TENN(0x318) = 0;
    TENN(0x264) = 0;
    TENN(0x268) = 0;
    TENN(0x33c) = lbl_8053E4F0;
    TENN(0x324) = lbl_8053E4FC;
    TENN(0x328) = lbl_8053E4FC;
    TENN(0x32c) = lbl_8053E4FC;
    TENN(0x330) = lbl_8053E4FC;
    TENN(0x334) = lbl_8053E4FC;
    TENN(0x338) = lbl_8053E4FC;
    TENN(0x340) = lbl_8053E594;
    TENN(0x278) = -1;
    TENN(0x2c0) = 0;
    TENN(0x320) = -1;
    TENN(0x26c) = 0;
    TENN(0x270) = 0;
    TENN(0x274) = TENN(0x90) & 0xf;

    switch (TENN(0x274)) {
    case 0:
        if (TENN(0x238) == 0) {
            TENN(0x264) = lbl_804A2B90[((u32)TENN(0x98) << 2) + (u32)TENN(0x248)];
            if ((TENN(0x248) & 1) == 0) {
                TENN(0x238) = 12;
            } else {
                TENN(0x238) = 10;
            }
            TENN(0x248) = TENN(0x248) + 1;
            TENN(0x248) = TENN(0x248) & 3;
        }
        TENN(0xb0) = 0xa040004;
        TENN(0x60) = lbl_8053E598;
        TENN(0x64) = lbl_8053E59C;
        TENN(0x68) = lbl_8053E5A0;
        TENN(0x6c) = lbl_8053E5A4;
        TENN(0x70) = lbl_8053E5A8;
        TENN(0x74) = lbl_8053E554;
        TENN(0x78) = lbl_8053E5AC;
        TENN(0x7c) = lbl_8053E53C;
        TENN(0x98) = 2;
        lbl_8053ABC0 = 0;
        lbl_8053ABC5 = 0;
        lbl_8053ABC4 = 0;
        lbl_8053A0F8 = lbl_8053E4F8;
        u8 skipIntro = ((Actor*)this_)->v11();
        if (skipIntro != 0) {
            TENN(0x230) = 0xb;
        } else {
            TENN(0x230) = 0;
        }
        break;
    case 1:
        TENN(0x108) = 10000;
        TENN(0x60) = lbl_8053E554;
        TENN(0x64) = lbl_8053E554;
        TENN(0x68) = lbl_8053E53C;
        TENN(0x6c) = lbl_8053E53C;
        TENN(0x80) = lbl_8053E504;
        TENN(0x84) = lbl_8053E504;
        TENN(0x88) = lbl_8053E4F8;
        TENN(0x8c) = lbl_8053E4F8;
        TENN(0x230) = 0xe;
        break;
    case 2:
        TENN(0x108) = 10000;
        TENN(0x60) = lbl_8053E554;
        TENN(0x64) = lbl_8053E554;
        TENN(0x68) = lbl_8053E53C;
        TENN(0x6c) = lbl_8053E53C;
        TENN(0x80) = lbl_8053E504;
        TENN(0x84) = lbl_8053E504;
        TENN(0x88) = lbl_8053E4F8;
        TENN(0x8c) = lbl_8053E4F8;
        TENN(0x230) = 0x12;
        break;
    }
}

// The compiler generates __sinit_tenn_cpp to initialize the nine shared JAS pools and register their destructors.
#include "JSystem/JAudio/JASFakeMatchFSA.h"
