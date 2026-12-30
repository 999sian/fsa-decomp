#define GAME_ACTOR_USE_SDK_VEC
#include "Game/Actor.h"
#include "Game/Carrot.h"
#include "JSystem/JMath/Inline.h"
#include "JSystem/JGeometry/Vec.h"
#include "Game/ItemBase.h"
extern "C" char sCarrotSobName[];

extern "C" void SpawnParticleEffect(s32, void*, f32, s32, s32, s32, s32, s32, s32);
extern "C" const f32 lbl_80542438;
extern "C" const f32 lbl_8054243C;
extern "C" const f32 lbl_80542440;
extern "C" const f32 lbl_80542444;
extern "C" u16 getMapTileId(void* pos, s32 room);
extern "C" const f32 lbl_80542448;
extern "C" const f32 lbl_8054244C;
extern "C" const f32 lbl_80542450;
extern "C" const f32 lbl_80542454;
extern "C" const f32 lbl_80542458;


extern "C" char lbl_804AC6B0[];
extern "C" void __dt__5ActorFv(Actor*, s32);
extern "C" Actor* fn_80346E24(Actor* p, s16 n) {
    if (p) {
        *(void**)p = lbl_804AC6B0;
        __dt__5ActorFv(p, 0);
        if (n > 0) operator delete(p);
    }
    return p;
}

extern "C" double sin(double);
extern "C" double cos(double);
static inline f32 drawSin(f32 x) { return sin(x); }
static inline f32 drawCos(f32 x) { return cos(x); }
static inline void setDrawRotation(Mtx m, f32& angle, f32& scale) {
    f32 cx;
    f32 sx=drawSin(lbl_80542438);
    f32 sy=drawSin(angle);
    f32 sz=drawSin(lbl_80542438);
    cx=drawCos(lbl_80542438);
    f32 cy=drawCos(angle);
    f32 cz=drawCos(lbl_80542438);
    f32 cxcz=cx*cz;
    f32 sxsy=sx*sy;
    f32 cxsz=cx*sz;
    m[0][0]=scale*(cy*cz);
    m[1][0]=scale*(cy*sz);
    m[2][0]=scale*(-sy);
    m[0][1]=scale*(sxsy*cz-cxsz);
    m[1][1]=scale*(sxsy*sz+cxcz);
    m[2][1]=scale*(sx*cy);
    m[0][2]=scale*(cxcz*sy+sx*sz);
    m[1][2]=scale*(cxsz*sy-sx*cz);
    m[2][2]=scale*(cx*cy);
}

extern "C" void Actor_DrawSprite(Actor* a, void* p2, s32 idx, u8* ids, s32 p5, f32 f6, f32 f7);
extern "C" void Actor_SyncSpriteToGba(void* h, s32 room, void* pos, s32 id, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
// Draws the carrot sprite (enemy_both2_sob.bin, frame 0x2aa) rotated by its angle and scaled, on the
// TV and the GBA; it blinks while its lifetime is short and is hidden once collected and shown.
extern "C" void Carrot_Draw(Actor* this_) {
    Carrot* carrot = (Carrot*)this_;
    if (carrot->state == Carrot::Collected && carrot->displayTimer == 0) return;
    DrawRec rec;
    Mtx mtx;
    s32 mode = 7;
    rec.b2d = 1;
    PSMTXIdentity(mtx);
    f32 angle = carrot->angle;
    f32 scale = carrot->scale;
    setDrawRotation(mtx, angle, scale);
    rec.w18 = mtx;
    s32 state = carrot->state;
    if (state == Carrot::Shrinking) mode = -1;
    if (state == Carrot::Available || state == Carrot::Shrinking || state == Carrot::Collected) {
        if (carrot->lifetime < 0x100 && (carrot->lifetime & 2)) return;
        if (state == Carrot::Collected) rec.b1d = 3;
        Actor_DrawSprite(this_, sCarrotSobName, 0x2aa, rec.ids, mode, lbl_8054243C, lbl_8054243C);
        Actor_SyncSpriteToGba(*(void**)((u8*)carrot + 0x198), *(s32*)((u8*)carrot + 4), (u8*)carrot + 0xc, 0x2aa, 0, 2, -1, 0, 0, 0);
    }
}

extern "C" u8* gGameContext;
extern "C" s32 GetAreaManager(void);
extern "C" BOOL Actor_ResolveTerrainCollision(void* p, s32 a, s32 b);
extern "C" BOOL fn_80233DA4(s32 id);
extern "C" BOOL Player_CheckAreaByIndex(s32 id, f32 t, f32* box, s32 room, s32 c);
extern "C" Vec* GetPlayerPosition(s32 id);
extern "C" s32 GetPlayerFormation(s32 id);
extern "C" BOOL fn_8022F478(s32 id);
extern "C" BOOL IsPlayerLinked(s32 id);

static inline BOOL IsPlayerBitSet(s32 id) {
    return (gGameContext[0x82] & (u8)(1 << id)) != 0;
}

static inline void OffsetBox(f32* box, f32 x, f32 y) {
    box[0] += x;
    box[1] += y;
    box[2] += x;
    box[3] += y;
}
extern "C" BOOL fn_80235580(s32 id);
extern "C" BOOL Player_IsBeingCarried(s32 id);
extern "C" s32 GetPlayerLinkTargetIndex(s32 id);
extern "C" BOOL fn_8023EBB8(s32 id);
extern "C" void fn_80230C6C(s32 id);
extern "C" BOOL TryStartPlayerTimedState(s32 id);
extern "C" void PlayPlayerSoundByIndex(s32 id, s32 v);
extern "C" BOOL Player_IsEnabled(s32 id);
extern "C" s32 GetActorPool(void);
extern "C" void ApproachClamped(f32* v, f32 cur, f32 target, f32 step);
extern "C" void Actor_CreateByID(s32 mgr, s32 name, s32 room, f32* pos, s32 a, s32 b, s32 c);
extern "C" void detach__5ActorFv(Actor* p);
extern "C" void Carrot_Update(Carrot* self) {
    // Move the carrot, handle pickup and respawn launched carrots at their original position.
    s32 i;
    Carrot* carrot = self;
    u8 skipLinkTarget;
    f32 pickupBox[4];
    Vec smokePos;
    bool canCollect;

    switch (carrot->state) {
    case Carrot::Available:
        i = *(s32*)((u8*)carrot + 4);
        if (*(u8*)(GetAreaManager() + 0x131df + i) != 0) {
            carrot->field_0C.z = lbl_80542438;
            carrot->field_3C.z = lbl_80542438;
            carrot->field_3C.y += lbl_80542440;
            JMathInlineVEC::PSVECAdd(&carrot->field_0C, &carrot->field_3C, &carrot->field_0C);
            if ((u8)Actor_ResolveTerrainCollision(carrot, 0, 0) == 1) {
                carrot->field_3C.x = -carrot->field_3C.x;
                if (carrot->field_3C.y <= lbl_8054243C) {
                    carrot->field_3C.z = lbl_80542438;
                    carrot->field_3C.y = lbl_80542438;
                    carrot->field_3C.x = lbl_80542438;
                } else {
                    carrot->field_3C.y = -(carrot->field_3C.y * lbl_80542444);
                }
            }
        } else {
            if (0.0f != carrot->field_0C.z || 0.0f != carrot->field_3C.z) {
                carrot->field_3C.z -= lbl_80542440;
                if (carrot->field_0C.z <= 0.0f) {
                    carrot->field_0C.z = 0.0f;
                    carrot->field_3C.z = 0.0f;
                    carrot->field_3C.y = 0.0f;
                    carrot->field_3C.x = 0.0f;
                }
            }
            JMathInlineVEC::PSVECAdd(&carrot->field_0C, &carrot->field_3C, &carrot->field_0C);
            if ((u8)Actor_ResolveTerrainCollision(carrot, 0, 0) == 1) {
                carrot->field_3C.x = -carrot->field_3C.x;
                carrot->field_3C.y = -carrot->field_3C.y;
            }
        }
        for (i = 0; i < 4; i++) {
            pickupBox[0] = carrot->field_60;
            pickupBox[1] = carrot->field_64;
            pickupBox[2] = carrot->field_68;
            pickupBox[3] = carrot->field_6C;
            OffsetBox(pickupBox, carrot->field_0C.x, carrot->field_0C.y);
            if ((u8)fn_80233DA4(i) == 1) {
                pickupBox[3] += lbl_80542448;
            }
            s32 room = *(volatile s32*)((u8*)carrot + 4);
            if ((u8)Player_CheckAreaByIndex(i, lbl_80542438, pickupBox, room, 0) == 1) {
                if (GetPlayerPosition(i)->z <= lbl_80542438) {
                    carrot->player = i;
                    break;
                }
            }
        }
        canCollect = 0;
        skipLinkTarget = 0;
        if (carrot->player >= 0) {
            if (GetPlayerFormation(carrot->player) == 4) {
                if (!(u8)fn_8022F478(carrot->player)) {
                    canCollect = 1;
                    skipLinkTarget = 1;
                }
            } else if ((u8)IsPlayerBitSet(carrot->player) || (u8)IsPlayerLinked(carrot->player)) {
                canCollect = 1;
            }
            if (!canCollect) {
                carrot->player = -1;
            }
        }
        if (canCollect == 1 && !(u8)fn_80235580(carrot->player) && !(u8)Player_IsBeingCarried(carrot->player)) {
            carrot->lifetime = 720;
            if (!skipLinkTarget && (u8)IsPlayerLinked(carrot->player)) {
                carrot->player = GetPlayerLinkTargetIndex(carrot->player);
            }
            if ((u8)fn_8023EBB8(carrot->player) == 1) {
                fn_80230C6C(carrot->player);
            }
            u8 extendedPickup = 0;
            if ((u8)fn_80233DA4(carrot->player) == 1) {
                extendedPickup = 1;
            }
            if ((u8)TryStartPlayerTimedState(carrot->player) == 1) {
                carrot->field_B0 = 0;
                if (extendedPickup == 1) {
                    PlayPlayerSoundByIndex(carrot->player, 0x20049);
                }
                if (carrot->launchMode != 0) {
                    carrot->state = Carrot::Collected;
                    carrot->respawnTimer = Carrot::RespawnDelay;
                    carrot->displayTimer = Carrot::DisplayTime;
                    carrot->field_60 = lbl_80542438;
                    carrot->field_64 = lbl_80542438;
                    carrot->field_68 = lbl_80542438;
                    carrot->field_6C = lbl_80542438;
                    carrot->field_7C.y = lbl_80542438;
                    carrot->field_7C.z = lbl_80542438;
                    carrot->field_88 = lbl_80542438;
                    carrot->field_8C = lbl_80542438;
                    JGeometry::setTVec3f((f32*)&carrot->field_0C, (f32*)&carrot->respawnPos);
                } else if (carrot->keepAttached == 0) {
                    detach__5ActorFv((Actor*)carrot);
                } else {
                    carrot->field_11C = 0;
                }
                break;
            }
        }
        if (carrot->expires == 1) {
            carrot->lifetime -= 1;
        }
        break;
    case Carrot::WaitingForTile:
        if (carrot->initialTile != getMapTileId(&carrot->field_0C, *(s32*)((u8*)carrot + 4))) {
            carrot->state = Carrot::Available;
            carrot->field_3C.z = lbl_8054244C;
        }
        break;
    case Carrot::Shrinking:
        ApproachClamped((f32*)&carrot->field_0C, carrot->shrinkTarget.x, lbl_80542450, lbl_8054243C);
        ApproachClamped(&carrot->field_0C.y, carrot->shrinkTarget.y, lbl_80542450, lbl_8054243C);
        carrot->angle += lbl_80542450;
        carrot->scale -= lbl_80542454;
        if (carrot->scale < lbl_80542450) {
            detach__5ActorFv((Actor*)carrot);
        }
        break;
    case Carrot::Collected:
        if ((u8)Player_IsEnabled(carrot->player)) {
            JGeometry::setTVec3f((f32*)GetPlayerPosition(carrot->player), (f32*)&carrot->field_0C);
            carrot->field_0C.y -= lbl_80542458;
        }
        if (carrot->respawnTimer != 0) {
            carrot->respawnTimer -= 1;
            if (carrot->respawnTimer == 0) {
                Actor_CreateByID(GetActorPool(), Carrot::ActorID, *(s32*)((u8*)carrot + 4), (f32*)&carrot->respawnPos, carrot->field_90, carrot->field_16C, -1);
            } else if (carrot->respawnTimer == 4) {
                if (*(s32*)((u8*)carrot + 4) >= 8) {
                    JGeometry::setTVec3f((f32*)&carrot->respawnPos, (f32*)&smokePos);
                    smokePos.z = lbl_80542438;
                    Actor_CreateByID(GetActorPool(), Carrot::SmokeID, *(s32*)((u8*)carrot + 4), (f32*)&smokePos, 3, -1, -1);
                } else {
                    SpawnParticleEffect(*(s32*)((u8*)carrot + 4), &carrot->respawnPos, lbl_8054243C, 0x503, 1, 0, 0, 0, 1);
                }
            }
        }
        if (carrot->displayTimer != 0) {
            carrot->displayTimer -= 1;
            if (carrot->displayTimer == 0) {
                carrot->field_11C = 0;
            }
        }
        break;
    }
    if (carrot->lifetime <= 0) {
        carrot->field_11C = 0;
    }
}

extern "C" s32 getMapCellType(s32);
extern "C" void SpawnParticleEffect(s32, void*, f32, s32, s32, s32, s32, s32, s32);
extern "C" void Actor_PlaySound(Actor*, s32, s32);
extern "C" u8 fn_802DE9A0(void);
extern "C" u8 fn_802DEB58(void);
extern "C" s32 v17__5ActorFiPf(Actor*, s32, f32*);
extern "C" const f32 lbl_8054245C;
// Carrot's override of Actor::v17 (may it stand on the map cell at pos?): a carrot that lands in a pit
// (cell 3, or cell 0xe when neither special floor check holds) shrinks into the centre of its 16x16 tile; on cells
// 0xd/0x3a and the splashing kind of cell 0xe it vanishes with an effect. Returns 0 for the cells it handles.
extern "C" s32 Carrot_CheckMapCell(Actor* this_, s32 room, s32 pos) {
    Carrot* carrot = (Carrot*)this_;
    s32 type = (u16)getMapCellType(pos);
    if ((u32)(type - 0x4c) <= 2 || type == 0x4f) {
        return 0;
    } else if (type == 3) {
        if (carrot->field_0C.z <= 0.0f) {
            carrot->shrinkTarget.x = 8.0f + (f32)((u16)(s32)carrot->field_0C.x & ~0xf);
            carrot->shrinkTarget.y = 8.0f + (f32)((u16)(s32)carrot->field_0C.y & ~0xf);
            carrot->lifetime = 0x400;
            carrot->state = Carrot::Shrinking;
            carrot->field_3C.x = 0.0f;
            carrot->field_3C.y = 0.0f;
            carrot->field_3C.z = 0.0f;
        }
        return 0;
    } else if (type == 0xd || type == 0x3a) {
        if (carrot->field_0C.z <= 0.0f) {
            SpawnParticleEffect(*(s32*)((u8*)carrot + 0x4), &carrot->field_0C, 1.0f, 0x3d0, 0, 1, 0, 0, 1);
            Actor_PlaySound(this_, 0x30022, 0);
            carrot->field_11C = 0;
        }
        return 0;
    } else if (type == 0xe) {
        if (carrot->field_0C.z <= 0.0f) {
            if (fn_802DE9A0()) {
                SpawnParticleEffect(*(s32*)((u8*)carrot + 0x4), &carrot->field_0C, 1.0f, 0x2a9, -1, 1, 0, 0, 1);
                SpawnParticleEffect(*(s32*)((u8*)carrot + 0x4), &carrot->field_0C, 1.0f, 0x2aa, -1, 0, 0, 0, 1);
                Actor_PlaySound(this_, 0x5005f, 0);
                carrot->field_11C = 0;
            } else if (fn_802DEB58()) {
                SpawnParticleEffect(*(s32*)((u8*)carrot + 0x4), &carrot->field_0C, 1.0f, 0x45e, -1, 1, 0, 0, 1);
                SpawnParticleEffect(*(s32*)((u8*)carrot + 0x4), &carrot->field_0C, 1.0f, 0x45f, 0, 0, 0, 0, 1);
                Actor_PlaySound(this_, 0x5003f, 0);
            } else {
                carrot->shrinkTarget.x = 8.0f + (f32)((u16)(s32)carrot->field_0C.x & ~0xf);
                carrot->shrinkTarget.y = 8.0f + (f32)((u16)(s32)carrot->field_0C.y & ~0xf);
                carrot->lifetime = 0x400;
                carrot->state = Carrot::Shrinking;
                carrot->field_3C.x = 0.0f;
                carrot->field_3C.y = 0.0f;
                carrot->field_3C.z = 0.0f;
            }
        }
        return 0;
    } else if (type == 0x39) {
        return 0;
    }
    return v17__5ActorFiPf(this_, room, (f32*)pos);
}

extern "C" u16 getMapTileId(void* pos, s32 room);
extern "C" Vec lbl_80472010[];
extern "C" void fn_80347B20(Actor* this_) {
    u8* p = (u8*)this_;
    *(f32*)(p + 0x60) = -4.0f;
    *(f32*)(p + 0x64) = -4.0f;
    *(f32*)(p + 0x68) = 4.0f;
    *(f32*)(p + 0x6c) = 4.0f;
    *(f32*)(p + 0x80) = -4.0f;
    *(f32*)(p + 0x84) = -4.0f;
    *(f32*)(p + 0x88) = 4.0f;
    *(f32*)(p + 0x8c) = 4.0f;
    *(u32*)(p + 0x108) = 8;
    *(u16*)(p + 0x264) = 0;
    *(f32*)(p + 0x26c) = 1.0f;
    *(f32*)(p + 0x268) = 0.0f;
    *(f32*)(p + 0x23c) = 0.0f;
    *(f32*)(p + 0x238) = 0.0f;
    *(f32*)(p + 0x234) = 0.0f;
    *(u8*)(p + 0x270) = (this_->field_90 >> 8) & 1;
    *(u32*)(p + 0x24c) = 0x400;
    if (((this_->field_90 >> 4) & 1) == 1) {
        *(u32*)(p + 0x230) = 1;
        *(u16*)(p + 0x264) = getMapTileId(p + 0xc, *(u32*)(p + 0x4));
        *(u32*)(p + 0xb0) = 0;
    } else {
        *(u32*)(p + 0x230) = 0;
        *(u32*)(p + 0xb0) = 0x20000;
    }
    *(s32*)(p + 0x254) = (this_->field_90 >> 27) & 3;
    if (*(s32*)(p + 0x254) != 0) {
        *(s32*)(p + 0x258) = (this_->field_90 >> 22) & 3;
        f32* v = (f32*)&lbl_80472010[*(s32*)(p + 0x258) | ((*(s32*)(p + 0x254) - 1) << 2)];
        f32* d = (f32*)(p + 0x3c);
        f32 t;
        f32 u;
        t = v[0];
        u = v[1];
        d[0] = t;
        t = v[2];
        d[1] = u;
        d[2] = t;
    }
    *(s32*)(p + 0x250) = -1;
    *(u8*)(p + 0x271) = this_->field_90 & 1;
    *(u32*)(p + 0x25c) = 0;
}

#include "Game/SinitPoolChain.h"

