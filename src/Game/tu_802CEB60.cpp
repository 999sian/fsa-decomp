#include "types.h"
#define GAME_ACTOR_USE_SDK_VEC
#include "Game/Actor.h"
#include "Game/ItemBase.h"
#include "Game/BreakableDrop.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JAudio/JASFakeMatchFSA.h"

typedef JGeometry::TVec3<f32> YasiVec;
extern "C" f32 sBreakableZero;
extern "C" f32 lbl_80540E58;
extern "C" f32 lbl_80540E5C;
extern "C" s32 Actor_CreateByID(void* base, u32 fourCC, u32 owner, void* posPtr, u32 param, s32 p6, s32 p7);
extern "C" u16 getMapCellType(YasiVec* pos, u32 room);
extern "C" u8 fn_802DE9A0();
extern "C" u8 fn_802DEB58();
extern "C" u8 fn_802DEBF8();
extern "C" s32 RandomInt(s32 range);
extern "C" void Breakable_SpawnDrop(char* p);
extern "C" BOOL Breakable_BurnInBlaze(char* p);
extern "C" void* GetActorPool();
extern "C" void Actor_PlaySound(void* a, u32 code, u32 z);
extern "C" s32 SpawnParticleEffect(u32 id, void* p, f32 f, u32 a, u32 b, u32 c, u32 d, u32 e, u32 g);

void operator delete(void* p);
extern "C" void __dt__5ActorFv(void* this_, int how);
extern "C" void Actor_IsBlockedAtWithCooldown(void* a, void* b, void* c, void* d);
extern "C" char lbl_804A92D0[];

struct Vt802CEBC0 {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual void m6();
    virtual void m7();
};

extern "C" void* fn_802CEB60(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        *(void**)this_ = lbl_804A92D0;
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            operator delete(this_);
        }
    }
    return this_;
}

extern "C" void fn_802CEBC0(Vt802CEBC0* p) {
    p->m7();
}

extern "C" void fn_802CEBEC(void* this_, void* b, void* c) {
    Actor_IsBlockedAtWithCooldown(this_, b, c, (char*)this_ + 0x23c);
}

#if defined(VERSION_G4SP01)
enum { SCATTER_HEART_CHANCE = 30 };
static inline bool isRupeeRoll(s32 roll) { return roll % 4 != 0; }
#else
enum { SCATTER_HEART_CHANCE = 60 };
static inline bool isRupeeRoll(s32 roll) { return (roll & 1) != 0; }
#endif

// Spawns the breakable actor's configured reward, then deactivates it.
extern "C" void Breakable_SpawnDrop(char* actor) {
    BreakableDropActor* drop = (BreakableDropActor*)actor;
    if (drop->dropMode == BREAKABLE_SCATTER_DROPS) {
        if (drop->dropKind == BREAKABLE_DROP_CHANCE_HEART) {
            if (RandomInt(100) < SCATTER_HEART_CHANCE) {
                Actor_CreateByID(GetActorPool(), 'HART', drop->room, &drop->position, 0, -1, -1);
            }
        } else if (drop->variant == BREAKABLE_VARIANT_TWO_HEARTS) {
            f32 firstY = drop->position.y;
            s32 firstOffset = RandomInt(BREAKABLE_DROP_SCATTER_RANGE) - BREAKABLE_DROP_SCATTER_RADIUS;
            f32 firstOffsetX = (f32)firstOffset;
            YasiVec firstHeartPosition(drop->position.x + firstOffsetX, firstY, 0.0f);
            Actor_CreateByID(GetActorPool(), 'HART', drop->room, &firstHeartPosition, 0, -1, -1);
            f32 secondY = drop->position.y;
            s32 secondOffset = RandomInt(BREAKABLE_DROP_SCATTER_RANGE) - BREAKABLE_DROP_SCATTER_RADIUS;
            f32 secondOffsetX = (f32)secondOffset;
            YasiVec secondHeartPosition(drop->position.x + secondOffsetX, secondY, 0.0f);
            Actor_CreateByID(GetActorPool(), 'HART', drop->room, &secondHeartPosition, 0, -1, -1);
        } else if (drop->variant == BREAKABLE_VARIANT_EFFECT) {
            s32 offsetY = RandomInt(BREAKABLE_DROP_SCATTER_RANGE) - BREAKABLE_DROP_SCATTER_RADIUS;
            f32 dy = (f32)offsetY;
            f32 y = drop->position.y + dy;
            s32 offsetX = RandomInt(BREAKABLE_DROP_SCATTER_RANGE) - BREAKABLE_DROP_SCATTER_RADIUS;
            f32 dx = (f32)offsetX;
            YasiVec rupeePosition(drop->position.x + dx, y, 0.0f);
            Actor_CreateByID(GetActorPool(), 'RUPY', drop->room, &rupeePosition, 0x262d01, -1, -1);
        } else {
            s32 offsetY = RandomInt(BREAKABLE_DROP_SCATTER_RANGE) - BREAKABLE_DROP_SCATTER_RADIUS;
            f32 dy = (f32)offsetY;
            f32 y = drop->position.y + dy;
            s32 offsetX = RandomInt(BREAKABLE_DROP_SCATTER_RANGE) - BREAKABLE_DROP_SCATTER_RADIUS;
            f32 dx = (f32)offsetX;
            YasiVec rupeePosition(drop->position.x + dx, y, 0.0f);
            Actor_CreateByID(GetActorPool(), 'RUPY', drop->room, &rupeePosition, 0x262d00, -1, -1);
        }
    } else if (drop->variant != BREAKABLE_VARIANT_EFFECT && !fn_802DEBF8()) {
        if (drop->dropKind < 1) {
            s32 roll = RandomInt(100);
            if (drop->variant == BREAKABLE_VARIANT_STANDARD) {
                if (roll >= 40 && roll <= 60) {
                    if (isRupeeRoll(roll)) {
                        if (drop->position.z > 0.0f) {
                            Actor_CreateByID(GetActorPool(), 'RUPY', drop->room, &drop->position, 0x260a00, -1, -1);
                        } else {
                            Actor_CreateByID(GetActorPool(), 'RUPY', drop->room, &drop->position, 0x260000, -1, -1);
                        }
                    } else {
                        Actor_CreateByID(GetActorPool(), 'HART', drop->room, &drop->position, 0, -1, -1);
                    }
                }
            } else if (roll <= 10) {
                if (isRupeeRoll(roll)) {
                    Actor_CreateByID(GetActorPool(), 'RUPY', drop->room, &drop->position, 0x260000, -1, -1);
                } else {
                    Actor_CreateByID(GetActorPool(), 'HART', drop->room, &drop->position, 0, -1, -1);
                }
            }
        } else if (drop->dropKind == BREAKABLE_DROP_HEART) {
            Actor_CreateByID(GetActorPool(), 'HART', drop->room, &drop->position, 0, -1, -1);
        } else if (drop->dropKind == BREAKABLE_DROP_MTBO) {
            Actor_CreateByID(GetActorPool(), 'MTBO', drop->room, &drop->position, 0, -1, -1);
        } else if (drop->dropKind == BREAKABLE_DROP_TWO_HEARTS) {
            f32 firstY = drop->position.y;
            s32 firstOffset = RandomInt(BREAKABLE_DROP_SCATTER_RANGE) - BREAKABLE_DROP_SCATTER_RADIUS;
            f32 firstOffsetX = (f32)firstOffset;
            YasiVec firstHeartPosition(drop->position.x + firstOffsetX, firstY, 0.0f);
            Actor_CreateByID(GetActorPool(), 'HART', drop->room, &firstHeartPosition, 0, -1, -1);
            f32 secondY = drop->position.y;
            s32 secondOffset = RandomInt(BREAKABLE_DROP_SCATTER_RANGE) - BREAKABLE_DROP_SCATTER_RADIUS;
            f32 secondOffsetX = (f32)secondOffset;
            YasiVec secondHeartPosition(drop->position.x + secondOffsetX, secondY, 0.0f);
            Actor_CreateByID(GetActorPool(), 'HART', drop->room, &secondHeartPosition, 0, -1, -1);
        }
    }
    drop->active = 0;
}

// Breaks the breakable actor: on a GBA screen spawns a KMRI there; on the TV plays the break effect and sound
// for its variant and tile (a splash on water tiles, a pit effect on tiles 0xE) and drops its reward on
// plain ground; then deactivates it.
extern "C" void Breakable_Break(char* p) {
    BreakableDropActor* drop = (BreakableDropActor*)p;
    if ((s32)drop->room >= 8) {
        YasiVec pos(drop->position);
        pos.z = sBreakableZero;
        Actor_CreateByID(GetActorPool(), 'KMRI', drop->room, &pos, 4, -1, -1);
        if (drop->variant == BREAKABLE_VARIANT_STANDARD) {
            Actor_PlaySound(p, 0x30006, 0);
        } else if (drop->variant == 1) {
            Actor_PlaySound(p, 0x5002f, 0);
        }
    } else if (drop->variant == BREAKABLE_VARIANT_STANDARD) {
        if (getMapCellType(&drop->position, drop->room) == 0xd || getMapCellType(&drop->position, drop->room) == 0x39) {
            SpawnParticleEffect(drop->room, &drop->position, lbl_80540E58, 0x3d0, 0, 1, 0, 0, 1);
            Actor_PlaySound(p, 0x30022, 0);
        } else if (getMapCellType(&drop->position, drop->room) == 0xe) {
            if (fn_802DE9A0()) {
                SpawnParticleEffect(drop->room, &drop->position, lbl_80540E58, 0x2a9, -1, 1, 0, 0, 1);
                SpawnParticleEffect(drop->room, &drop->position, lbl_80540E58, 0x2aa, 0, 0, 0, 0, 1);
                Actor_PlaySound(p, 0x5005f, 0);
            } else if (fn_802DEB58()) {
                SpawnParticleEffect(drop->room, &drop->position, lbl_80540E58, 0x45e, -1, 1, 0, 0, 1);
                SpawnParticleEffect(drop->room, &drop->position, lbl_80540E58, 0x45f, 0, 0, 0, 0, 1);
                Actor_PlaySound(p, 0x5003f, 0);
            }
        } else {
            Breakable_BurnInBlaze(p);
            SpawnParticleEffect(drop->room, &drop->position, lbl_80540E5C, 0x357, 0, 0, 0, 0, 1);
            Actor_PlaySound(p, 0x30006, 0);
            drop->dropMode = 2;
            Breakable_SpawnDrop(p);
        }
    } else if (drop->variant == 1) {
        SpawnParticleEffect(drop->room, &drop->position, lbl_80540E5C, 0x358, 0, 0, 0, 0, 1);
        Actor_PlaySound(p, 0x5002f, 0);
        Breakable_SpawnDrop(p);
    }
    drop->active = 0;
}

extern "C" void Actor_DrawSobSprite(void* a, u8* p2, s32 p3, DrawRec* p4, s32 p5, s32 p6, u8 p7, f32 f6, f32 f7);
extern "C" s32 GetPlayerDrawSubLayer(s32 a);
extern "C" s32 GetPlayerDrawLayer(s32 a);
extern "C" u8 lbl_8046DFB8[];
extern "C" f32 lbl_80540E58;
extern "C" void fn_802CF408(char* p) {
    if (*(s32*)(p + 0x238) != 2) {
        s32 n = 7;
        DrawRec rec;
        ((u8*)&rec.w10)[3] = *(u8*)(p + 0x244);
        if (*(u8*)(p + 0xc4) != 0) {
            rec.b20 = 0;
            n = -1;
            rec.b1d = GetPlayerDrawSubLayer(*(s32*)(p + 0xc8)) + 1;
            rec.b1c = GetPlayerDrawLayer(*(s32*)(p + 0xc8));
        }
        Actor_DrawSobSprite(p, lbl_8046DFB8, 0x27, &rec, n, 0, 1, lbl_80540E58, lbl_80540E58);
    }
}

extern "C" void* GetAreaManager();
extern "C" void* GetActorPool();
extern "C" void* ActorPool_GetByHandle(void* mgr, s32 idx);
extern "C" s32 ActorPool_FindNextOfType(void* mgr, u32 code, s32 idx);
void Actor_PlaySound(void* a, u32 code, u32 z);
s32 SpawnParticleEffect(u32 id, void* p, f32 f, u32 a, u32 b, u32 c, u32 d, u32 e, u32 g);
extern f32 lbl_80540E58;

/* Scroll offset of the screen a room is shown on: rooms 0..7 are the TV, 8..15 the GBAs. */
static inline f32* roomOffset(s32 room) {
    char* base = (char*)GetAreaManager();
    if (room < 8) {
        return (f32*)(base + 0xcc);
    }
    return (f32*)(base + 0xdc);
}

extern "C" BOOL Breakable_BurnInBlaze(char* p) {
    f32 x0 = *(f32*)(p + 0x60);
    f32 y0 = *(f32*)(p + 0x64);
    f32 x1 = *(f32*)(p + 0x68);
    f32 y1 = *(f32*)(p + 0x6c);
    x0 += *(f32*)(p + 0xc);
    y0 += *(f32*)(p + 0x10);
    x1 += *(f32*)(p + 0xc);
    y1 += *(f32*)(p + 0x10);
    s32 id;
    s32 prev = -1;
    f32* o;
    char* obj;
    f32 ox0;
    f32 oy0;
    f32 ox1;
    f32 oy1;

    o = roomOffset(*(s32*)(p + 0x4));
    f32 dx = -o[0];
    f32 dy = -o[1];
    x0 += dx;
    y0 += dy;
    x1 += dx;
    y1 += dy;
    for (;;) {
        id = ActorPool_FindNextOfType(GetActorPool(), 0x424c5a32, prev);
        prev = id;
        if (id < 0) {
            return 0;
        }
        if (id == *(s32*)(p + 0x198)) {
            continue;
        }
        obj = (char*)ActorPool_GetByHandle(GetActorPool(), id);
        if (obj == NULL) {
            continue;
        }
        ox0 = *(f32*)(obj + 0x60);
        ox0 += *(f32*)(obj + 0xc);
        oy0 = *(f32*)(obj + 0x64);
        oy0 += *(f32*)(obj + 0x10);
        ox1 = *(f32*)(obj + 0x68);
        ox1 += *(f32*)(obj + 0xc);
        oy1 = *(f32*)(obj + 0x6c);
        oy1 += *(f32*)(obj + 0x10);
        o = roomOffset(*(s32*)(obj + 0x4));
        dx = -o[0];
        dy = -o[1];
        ox0 += dx;
        oy0 += dy;
        ox1 += dx;
        oy1 += dy;
        if (ox0 <= x0) {
            ox0 = x0;
        }
        if (oy0 <= y0) {
            oy0 = y0;
        }
        if (ox1 >= x1) {
            ox1 = x1;
        }
        if (oy1 >= y1) {
            oy1 = y1;
        }
        bool hit = 0;
        if (ox1 >= ox0 && oy1 >= oy0) {
            hit = 1;
        }
        if (hit) {
            Actor_PlaySound(p, 0x3002f, 0);
            SpawnParticleEffect(*(s32*)(p + 0x4), p + 0xc, lbl_80540E58, 0x1a2, 1, 0, 0, 0, 1);
            return 1;
        }
    }
}

extern "C" YasiVec* GetPlayerPos(s32);
extern "C" s32 GetPlayerRoom(s32);
extern "C" u8 GetPlayerDrawAlpha(s32);
extern "C" u8 Actor_ResolveTerrainCollision(void*, s32, s32);
extern "C" u8 Actor_HitOverlappingPlayers(void*, s32, s32, s32);
extern "C" u8 fn_801F2B20(void*, s32);
extern "C" s32 fn_80226AE0(void*, s32);
extern "C" void fn_802D7310(void*, s32, u8);
extern "C" f32 sBreakableGravityZ;
extern "C" f32 sBreakableGravityY;
extern char* gGameContext;
/* Follow the carrier, test for impacts in flight, or clear the area bit when the effect expires. */
extern "C" void BreakableDrop_Update(BreakableDropActor* drop) {
    if (drop->variant != BREAKABLE_VARIANT_EFFECT) {
        drop->drawAlpha = 0xff;
        if (drop->carried != 0) {
            YasiVec* carrierPos = GetPlayerPos(drop->playerIndex);
            YasiVec* pos = &drop->position;
            pos->x = carrierPos->x;
            pos->y = carrierPos->y;
            pos->z = carrierPos->z;
            drop->room = GetPlayerRoom(drop->playerIndex);
            drop->drawAlpha = GetPlayerDrawAlpha(drop->playerIndex);
        } else {
            s32 room = drop->room;
            char* roomFlags = (char*)((u32)GetAreaManager() + 0x10000) + room;
            if (*(u8*)(roomFlags + 0x31df) == 0) {
                drop->velocity.z += sBreakableGravityZ;
                drop->position += drop->velocity;
                s32 hitType = drop->hitType;
                if (*(u8*)(gGameContext + 0x7f)) hitType = 0;
                if (drop->position.z < sBreakableZero || Actor_ResolveTerrainCollision(drop, 0, 0)) {
                    ((Vt802CEBC0*)drop)->m7();
                } else if (Actor_HitOverlappingPlayers(drop, hitType, drop->playerIndex, 1) || fn_801F2B20(drop, 0)) {
                    ((Vt802CEBC0*)drop)->m7();
                }
            } else {
                if (drop->sideViewInitialized == 0) {
                    drop->position.y -= drop->position.z;
                    drop->position.z = 0.0f;
                    drop->velocity.z = 0.0f;
                    drop->sideViewInitialized = 1;
                }
                drop->velocity.y += sBreakableGravityY;
                drop->position += drop->velocity;
                s32 hitType = drop->hitType;
                if (*(u8*)(gGameContext + 0x7f)) hitType = 0;
                if (Actor_ResolveTerrainCollision(drop, 0, 0)) {
                    ((Vt802CEBC0*)drop)->m7();
                } else if (Actor_HitOverlappingPlayers(drop, hitType, drop->playerIndex, 1) || fn_801F2B20(drop, 0)) {
                    ((Vt802CEBC0*)drop)->m7();
                }
            }
        }
    } else {
        --drop->effectTimer;
        if (drop->effectTimer == 0) {
            s32 areaBit = fn_80226AE0(&drop->position, drop->room);
            fn_802D7310(GetAreaManager(), areaBit, 0);
            drop->active = 0;
        }
    }
}

extern "C" void fn_802CFABC(char* p) {
    *(s32*)(p + 0x230) = *(s32*)(p + 0x90) & 0xf;
    *(s32*)(p + 0x234) = (*(s32*)(p + 0x90) >> 0x10) & 0xf;
    *(s32*)(p + 0x238) = (*(s32*)(p + 0x90) >> 0x14) & 0xf;
    *(u8*)(p + 0x244) = 0xff;
    *(f32*)(p + 0x60) = -4.0f;
    *(f32*)(p + 0x64) = -4.0f;
    *(f32*)(p + 0x68) = 4.0f;
    *(f32*)(p + 0x6c) = 4.0f;
    *(f32*)(p + 0x80) = -4.0f;
    *(f32*)(p + 0x84) = -4.0f;
    *(f32*)(p + 0x88) = 4.0f;
    *(f32*)(p + 0x8c) = 4.0f;
    *(s32*)(p + 0x23c) = 0;
    *(u8*)(p + 0x245) = 0;
    if (*(s32*)(p + 0x238) == 2) {
        SpawnParticleEffect(*(s32*)(p + 4), p + 0xc, 1.0f, 0x3d1, 0, 0, 0, 0, 1);
        SpawnParticleEffect(*(s32*)(p + 4), p + 0xc, 1.0f, 0x3d2, 0, 0, 0, 0, 1);
        *(s32*)(p + 0x240) = 0x1e;
    }
}

