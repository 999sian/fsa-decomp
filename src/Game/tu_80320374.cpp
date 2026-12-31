#include "Game/RegionalOffsets.h"
#include "types.h"
#define GAME_ACTOR_USE_SDK_VEC
#include "Game/Actor.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JGeometry/Box.h"
#define I6(p,o) (*(s32*)((char*)(p)+(o)))
#define F6(p,o) (*(f32*)((char*)(p)+(o)))
#define B6(p,o) (*(u8*)((char*)(p)+(o)))
#define H6(p,o) (*(u16*)((char*)(p)+(o)))
#define V6(p,o) (*(JGeometry::TVec3<f32>*)((char*)(p)+(o)))

#include "Game/TlwpDrawParam.h"

extern "C" const f32 lbl_80541B3C;
extern "C" const f32 lbl_80541B40;
extern "C" const f32 lbl_80541B44;
extern "C" u8 Actor_GetOverlappingPlayerMask(char* p, s32 mode);
extern "C" void* GetPlayerPosition(s32 i);
extern "C" s32 Player_GetFacingByIndex(s32 i);
extern "C" u8 Actor_ResolveTerrainCollision(char* p, s32 a, s32 b);

extern "C" const f32 lbl_80541AE0;
extern "C" void* lbl_804AB308[];
extern "C" const f32 lbl_80541ADC;
extern "C" const f32 lbl_80541AE4;
extern "C" s32 getMapCellType(f32* pos);
extern "C" u16 getMapTileId(f32* pos, s32 p2);
extern "C" u8 fn_802DEB58(void);
extern "C" u8 fn_802DE9A0(void);
extern "C" void* GetAreaManager(void);
struct Tu320RoomMgr { u8 flag(u32 i) { return mFlags[i]; } u8 isSet(s32 i) const { return mFlags[i] != 0; } u8 pad[0x131df]; u8 mFlags[1]; };
extern "C" s32 SpawnParticleEffect(u32 id, void* p, f32 f, s32 a, s32 b, s32 c, s32 d, s32 e, s32 g);
extern "C" void detach__5ActorFv(void* this_);
extern "C" void ReleaseEmitter(void*);
extern "C" void __dt__5ActorFv(void*, short);
extern "C" s32 Actor_PlaySound(void* a, u32 code, u32 z);
extern "C" s32 Players_GetForceGems(s32 idx);
extern "C" s32 fn_80237774(s32 idx);
extern "C" u8 Player_IsEnabled(s32 idx);
extern "C" s32 GetPlayerRoom(s32 idx);
extern "C" u8 Players_GetField_0x454(s32 idx);
extern "C" const f32 lbl_80541AD8;
extern "C" const f32 lbl_80541AE8;
extern "C" const f32 lbl_80541B2C;
extern "C" const f32 lbl_80541B48;
extern "C" const f32 lbl_80541B4C;
extern "C" char* gGameContext;
extern "C" const f32 lbl_80541AEC;
extern "C" const f32 lbl_80541B38;
extern "C" s32 lbl_80471760[];
extern "C" s32 sRouletteSlotPrizes[][7];

extern "C" void PSMTXIdentity(f32 (*)[4]);
extern "C" s32 GetPlayerDrawSubLayer(void*);
extern "C" s32 GetPlayerDrawLayer(void*);
extern "C" u8 fn_802DE814();
extern "C" s32 Game_CountActivePlayers(void*);
extern "C" s32 GetLinkedOrOwnPlayerIndex(s32);
extern "C" s32 fn_80237810(s32);
extern "C" s32 fn_802D7948(void*);
extern "C" void fn_8023EE28(s32 player);
extern "C" u8 lbl_8047182C[];
extern "C" void Actor_DrawSprite(void*, void*, s32, void*, s32, f32, f32);
extern "C" void Actor_SyncSpriteToGba(s32, s32, void*, s32, s32, s32, s32, s32, s32, s32);
extern "C" void* GetActorPool(void);
extern "C" s32 Actor_CreateByID(void* mgr, u32 name, u32 id, f32* pos, u32 arg5, s32 arg6, s32 arg7);
extern "C" void* ActorPool_GetByHandle(void*,s32);
extern "C" const f32 lbl_80541AF0;
extern "C" const f32 lbl_80541AF4;
extern "C" const f32 lbl_80541AF8;
static inline u8 dropRoomFlag320374(s32 room) { return ((u8*)GetAreaManager())[room+0x131df]; }
static inline char* droppedActor320374(s32 id) { return (char*)ActorPool_GetByHandle(GetActorPool(),id); }
static inline void dropDiagonal320374(JGeometry::TVec3f& velocity, const f32 y, const f32 z) {
    const f32 factor = lbl_80541AF8;
    velocity.set(factor * -y, factor * y, z);
}
static inline f32 deathRandom320374() {
    char* random = gGameContext;
    u32 bits;
    *(u32*)(random+GAME_RNG_SEED)=*(u32*)(random+GAME_RNG_SEED)*0x19660d+0x3c6ef35f;
    bits=(*(u32*)(random+GAME_RNG_SEED)>>9)|0x3f800000;
    return *(f32*)&bits-lbl_80541AEC;
}
#pragma opt_lifetimes off
#pragma opt_common_subs on
#pragma opt_propagation on
// The PAL version leaves nothing behind when an actor of state 3 would have dropped a kind 2 item.
#if defined(VERSION_G4SP01)
#define DEATH_PAL_NO_DROP(p) \
    if (H6(p, 0x94) == 3) {  \
        detach__5ActorFv(p); \
        return;              \
    }
#else
#define DEATH_PAL_NO_DROP(p)
#endif

extern "C" void fn_80320374(char* p) {
    s32 t;
    s32 id;
    s32 room;
    u16 st;
    JGeometry::TVec3f smoke;
    JGeometry::TVec3f savedVelocity;
    JGeometry::TVec3f seedVelocity;
    JGeometry::TVec3f chickenPos;
    JGeometry::TVec3f rightVelocity;
    JGeometry::TVec3f leftVelocity;
    JGeometry::TVec3f bombPos;
    JGeometry::TVec3f bombVel1;
    JGeometry::TVec3f bombVel2;
    JGeometry::TVec3f bombVel3;
    JGeometry::TVec3f bombVel4;
    JGeometry::TVec3f specialPos;
    s32 kind;
    char* item;
    void* mgr;

    t = ((u16 (*)(f32*, s32))getMapCellType)((f32*)(p + 0xc), *(s32*)(p + 4));
    if (t == 3 && *(f32*)(p + 0x14) < lbl_80541AD8) {
        *(f32*)(p + 0x2b8) = lbl_80541ADC + (f32)((s16)*(f32*)(p + 0xc) & 0xfff0);
        *(f32*)(p + 0x2bc) = lbl_80541ADC + (f32)((s16)*(f32*)(p + 0x10) & 0xfff0);
        *(s32*)(p + 0x2a8) = 1;
        *(f32*)(p + 0x14) = lbl_80541AE0;
        *(f32*)(p + 0x3c) = lbl_80541AE0;
        *(f32*)(p + 0x40) = lbl_80541AE0;
        *(f32*)(p + 0x44) = lbl_80541AE0;
        return;
    }
    if (t == 0xe && *(f32*)(p + 0x14) < lbl_80541AD8) {
        fn_802DEB58();
        if (fn_802DE9A0() != 0) {
            Actor_PlaySound(p, 0x5005f, 0);
        } else {
            *(f32*)(p + 0x2b8) = lbl_80541ADC + (f32)((s16)*(f32*)(p + 0xc) & 0xfff0);
            *(f32*)(p + 0x2bc) = lbl_80541ADC + (f32)((s16)*(f32*)(p + 0x10) & 0xfff0);
            *(s32*)(p + 0x2a8) = 1;
            *(u8*)(p + 0x2ac) = 1;
            *(f32*)(p + 0x14) = lbl_80541AE0;
            *(f32*)(p + 0x3c) = lbl_80541AE0;
            *(f32*)(p + 0x40) = lbl_80541AE0;
            *(f32*)(p + 0x44) = lbl_80541AE0;
            return;
        }
        SpawnParticleEffect(*(u32*)(p + 4), p + 0xc, lbl_80541AE4, 0x2a9, -1, 1, 0, 0, 1);
        SpawnParticleEffect(*(u32*)(p + 4), p + 0xc, lbl_80541AE4, 0x2aa, 0, 0, 0, 0, 1);
        detach__5ActorFv(p);
        return;
    }
    if (t == 0xd || t == 0x3b) {
    if ((t == 0xd && *(f32*)(p + 0x14) < lbl_80541AD8) || t == 0x3b) {
        SpawnParticleEffect(*(u32*)(p + 4), p + 0xc, lbl_80541AE4, 0x3d0, 0, 1, 0, 0, 1);
        detach__5ActorFv(p);
        return;
    }
    }
    if (*(s32*)(p + 4) >= 8) {
        smoke=V6(p,0xc);
        smoke.z=lbl_80541AE0;
        Actor_CreateByID(GetActorPool(), 'KMRI', *(s32*)(p+4), &smoke.x, 0, -1, -1);
    } else {
        SpawnParticleEffect(*(u32*)(p + 4), p + 0xc, lbl_80541AE8, 0x564, 2, 0, 0, 0, 1);
        SpawnParticleEffect(*(u32*)(p + 4), p + 0xc, lbl_80541AEC, 0x503, 1, 0, 0, 0, 1);
    }
    Actor_PlaySound(p, 0x30003, 0);
    switch (*(u16*)(p+0x94)) {
    case 0:
    case 1:
    case 3:
    t = *(s32*)(p + 0x264);
    kind = t;
    if (t < 2) {
        kind = *(s32*)(p + 0x294);
    }
    if (*(u8*)(gGameContext + 0x7f) == 1) {
        if (*(u8*)(gGameContext + 0x7e) == 1) {
            if (kind == 8) {
                if (fn_802DE814() == 0 && *(u8*)(p + 0x2ad) == 1) kind = 3;
            } else if (kind == 4) {
                if (fn_802DE814() == 0 && Game_CountActivePlayers(gGameContext) == 2) kind = 3;
            }
        }
        if (kind == 7) {
            if (fn_802DE814() == 1 || fn_80237810(GetLinkedOrOwnPlayerIndex(*(s32*)(p + 0x23c))) != 16) kind = 6;
        }
        if (kind == 2) {
            if (fn_802D7948(GetAreaManager()) != 0 || *(s32*)(p + 4) >= 8) {
                DEATH_PAL_NO_DROP(p)
                kind = 6;
            }
        }
    }

    switch (kind) {
    case 0:
    case 1:
    default:
        break;
    case 2:
        id=Actor_CreateByID(GetActorPool(),'NNJN',*(s32*)(p+4),(f32*)(p+0xc),1,-1,-1);
        if (id>=0) {
            item=(char*)ActorPool_GetByHandle(GetActorPool(),id);
            if (item!=0) {
                seedVelocity.set(0.0f,0.0f,lbl_80541AE4*deathRandom320374());
                V6(item,0x3c)=seedVelocity;
            }
        }
        break;
    case 4: {
        id=((I6(p,0x23c)&3)<<8)+3;
        chickenPos.set(F6(p,0xc),F6(p,0x10)-F6(p,0x14),lbl_80541AE0);
        Actor_CreateByID(GetActorPool(),'NIWA',*(s32*)(p+4),&chickenPos.x,id,-1,-1);
        break;
    }
    case 6:
        Actor_CreateByID(GetActorPool(),'RUPY',*(s32*)(p+4),(f32*)(p+0xc),0x260002,-1,-1);
        break;
    case 5: {
        struct RoomMgrRef : Tu320RoomMgr {
            u8 isSetRef(const s32& i) const { return mFlags[i] != 0; }
        };
        id=Actor_CreateByID(GetActorPool(),'BMTY',*(s32*)(p+4),(f32*)(p+0xc),1,-1,-1);
        room=*(s32*)(p+4);
        if (((RoomMgrRef*)GetAreaManager())->isSetRef(room)) {
            if (id>=0) {
                item=(char*)ActorPool_GetByHandle(GetActorPool(),id);
                if (item!=0) {
                    if (lbl_80541AE0 == F6(p,0x3c)) {
                        if (deathRandom320374()>lbl_80541AE8) {
                            rightVelocity.set(lbl_80541AF0,lbl_80541AE0,lbl_80541AE0);
                            V6(item,0x3c)=rightVelocity;
                        } else {
                            leftVelocity.set(lbl_80541AF4,lbl_80541AE0,lbl_80541AE0);
                            V6(item,0x3c)=leftVelocity;
                        }
                    } else V6(item,0x3c)=V6(p,0x3c);
                }
            }
        } else {
            if (id>=0) {
                item=(char*)ActorPool_GetByHandle(GetActorPool(),id);
                if (item!=0) V6(item,0x3c)=V6(p,0x3c);
            }
            if (0.0f == F6(p,0x3c)) {
                bombPos.set(F6(p,0xc),F6(p,0x10),0.0f);
                kind=Actor_CreateByID(GetActorPool(),'BMTY',*(s32*)(p+4),&bombPos.x,2,-1,-1);
                if (kind>=0) {
                    item=(char*)ActorPool_GetByHandle(GetActorPool(),kind);
                    if (item!=0) {
                        f32 x=0.7f*F6(p,0x40);
                        bombVel1.set(x,x,F6(p,0x44));
                        V6(item,0x3c)=bombVel1;
                    }
                }
                kind=Actor_CreateByID(GetActorPool(),'BMTY',*(s32*)(p+4),(f32*)(p+0xc),2,-1,-1);
                if (kind>=0) {
                    item=(char*)ActorPool_GetByHandle(GetActorPool(),kind);
                    if (item!=0) {
                        bombVel2.set(0.7f*-F6(p,0x40),0.7f*F6(p,0x40),F6(p,0x44));
                        V6(item,0x3c)=bombVel2;
                    }
                }
            } else if (0.0f == F6(p,0x40)) {
                kind=Actor_CreateByID(GetActorPool(),'BMTY',*(s32*)(p+4),(f32*)(p+0xc),2,-1,-1);
                if (kind>=0) {
                    item=(char*)ActorPool_GetByHandle(GetActorPool(),kind);
                    if (item!=0) {
                        f32 x=0.7f*F6(p,0x3c);
                        bombVel3.set(x,x,F6(p,0x44));
                        V6(item,0x3c)=bombVel3;
                    }
                }
                kind=Actor_CreateByID(GetActorPool(),'BMTY',*(s32*)(p+4),(f32*)(p+0xc),2,-1,-1);
                if (kind>=0) {
                    item=(char*)ActorPool_GetByHandle(GetActorPool(),kind);
                    if (item!=0) {
                        bombVel4.set(0.7f*F6(p,0x3c),0.7f*-F6(p,0x3c),F6(p,0x44));
                        V6(item,0x3c)=bombVel4;
                    }
                }
            }
        }
        break;
    }
    case 7:
        Actor_CreateByID(GetActorPool(),'BHRT',*(s32*)(p+4),(f32*)(p+0xc),0,-1,-1);
        break;
    case 3:
    case 8:
        if (kind==3) kind=((I6(p,0x23c)&3)<<8)+0x32;
        else kind=((I6(p,0x23c)&3)<<8)+0x38;
        specialPos.set(F6(p,0xc),F6(p,0x10)-F6(p,0x14),lbl_80541AE0);
        kind=Actor_CreateByID(GetActorPool(),'NIWA',*(s32*)(p+4),&specialPos.x,kind,-1,-1);
        if (kind>=0) {
            item=(char*)ActorPool_GetByHandle(GetActorPool(),kind);
            if (item!=0) {
                savedVelocity=V6(p,0x3c);
                F6(p,0x44)=lbl_80541AE0;
                V6(item,0x3c)=V6(p,0x3c);
            }
        }
        break;
    }
    break;
    case 2:
        F6(p,0x14)=lbl_80541AE0;
        Actor_CreateByID(GetActorPool(),'LSTI',*(s32*)(p+4),(f32*)(p+0xc),I6(p,0x294)|0x180|((I6(p,0x298)&3)<<22),-1,-1);
        break;
    default:
        break;
    }
    detach__5ActorFv(p);
}
#pragma opt_common_subs reset
#pragma opt_propagation reset
#pragma opt_lifetimes reset
static inline f32 ItemRandom321200() {
    char* rng=gGameContext;
    u32 bits;
    *(u32*)(rng+GAME_RNG_SEED)=*(u32*)(rng+GAME_RNG_SEED)*0x19660d+0x3c6ef35f;
    bits=(*(u32*)(rng+GAME_RNG_SEED)>>9)|0x3f800000;
    return *(f32*)&bits-lbl_80541AEC;
}

// What the item roulette holds. 0 and 1 are the two pictures it alternates until somebody takes it.
enum RouletteItem {
    ROULETTE_ITEM_CARROT = 2,        // 'NNJN'
    ROULETTE_ITEM_NIWA_0x32 = 3,     // 'NIWA' (cucco) with parameter 0x32
    ROULETTE_ITEM_NIWA = 4,          // 'NIWA' with parameter 3
    ROULETTE_ITEM_BMTY = 5,          // one to three 'BMTY'
    ROULETTE_ITEM_RUPEE = 6,         // 'RUPY'
    ROULETTE_ITEM_HEART = 7,         // 'BHRT'
    ROULETTE_ITEM_NIWA_0x38 = 8      // 'NIWA' with parameter 0x38
};

// RouletteActor::mState, as far as it's understood.
enum RouletteState {
    ROULETTE_STATE_LYING = 0,        // waiting to be touched
    ROULETTE_STATE_SPINNING = 2,
    ROULETTE_STATE_CHOSEN = 4,       // stopped at an item
    ROULETTE_STATE_LIFTING = 5,      // a player is picking it up
    ROULETTE_STATE_LIFTED = 6,
    ROULETTE_STATE_HIDDEN = 7        // until a player comes near
};

// Roulette that turns into the item it stops at when it's thrown.
struct RouletteActor : public Actor {
    /* 0x230 */ s32 mState;          // RouletteState
    /* 0x234 */ f32 mScale;          // shrinks while it falls into a hole
    /* 0x238 */ f32 mAngle;
    /* 0x23C */ s32 mOwner;          // the player who took it
    /* 0x240 */ u8 pad240[0x248 - 0x240];
    /* 0x248 */ s32 mPictureTimer;   // frames until the next picture
    /* 0x24C */ u8 pad24C[0x264 - 0x24c];
    /* 0x264 */ s32 mShownItem;      // RouletteItem
    /* 0x268 */ u8 pad268[0x278 - 0x268];
    /* 0x278 */ s32 mLifetime;       // frames until it disappears
    /* 0x27C */ u8 pad27C[0x28c - 0x27c];
    /* 0x28C */ u8 mAlpha;
    /* 0x290 */ s32 field_290;
    /* 0x294 */ s32 mChosenItem;     // RouletteItem
    /* 0x298 */ s32 field_298;
    /* 0x29C */ s32 mTouchingPlayer; // -1: none
    /* 0x2A0 */ s32 field_2A0;
    /* 0x2A4 */ u8 pad2A4[0x2a8 - 0x2a4];
    /* 0x2A8 */ s32 mFalling;        // 1 while it falls into a hole
    /* 0x2AC */ u8 field_2AC;
    /* 0x2AD */ u8 mOwnerFarBehind;  // its owner trails the best player by 500 or more
    /* 0x2B0 */ s32 mHidingPlace;    // from the spawn parameter, 0: not hidden
};

static inline f32 tu320Sin(f32 x) { return sin(x); }
static inline f32 tu320Cos(f32 x) { return cos(x); }
static inline void tu320RotMtx(f32 m[3][4], f32 ax, f32& ay, f32 az, f32& s) {
    f32 cx;
    f32 sx = tu320Sin(ax);
    f32 sy = tu320Sin(ay);
    f32 sz = tu320Sin(az);
    cx = tu320Cos(ax);
    f32 cy = tu320Cos(ay);
    f32 cz = tu320Cos(az);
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



/*
 * Draws the item roulette with the picture of the item it shows, on the TV or the player's GBA screen. It
 * blinks when it's about to disappear and while its carrier holds the chosen item, shrinks when it falls into
 * a hole, and takes the colour of the player holding it. Some items are swapped for others first, by the same
 * rules fn_80320374 uses to create them.
 */
extern "C" void fn_80320D18(RouletteActor* this_) {
    if (this_->mState == ROULETTE_STATE_LYING && this_->mLifetime <= 180) {
        if ((this_->mLifetime & 2) == 0) return;
    }
    if (this_->field_94 == 0 && this_->mState == ROULETTE_STATE_CHOSEN && this_->field_C4 == 1) {
        if (this_->mPictureTimer % 30 >= 15) return;
    }
    if (this_->mHidingPlace >= 6) return;
    if (this_->mAlpha != 0) {
        s32 alpha;
        s32 usePlayerColor;
        usePlayerColor = 0;
        alpha = -1;
        TlwpDrawParam param;
        f32 mtx[3][4];
        ((u8*)&param.key)[3] = this_->mAlpha;
        param.f2d = 1;
        param.color = 1;
        param.palette = 1;
        if (this_->mFalling == 1) {
            PSMTXIdentity(mtx);
            f32 angle = this_->mAngle;
            f32 scale = this_->mScale;
            tu320RotMtx(mtx, lbl_80541AE0, angle, lbl_80541AE0, scale);
            param.c = mtx;
            param.color = 0;
            param.palette = 0;
            alpha = -1;
        }
        // field_C4: a player carries it, field_C8: which one
        if (this_->field_C4 != 0) {
            param.f20 = 0;
            param.color = GetPlayerDrawSubLayer((void*)this_->field_C8) + 1;
            param.palette = GetPlayerDrawLayer((void*)this_->field_C8);
            usePlayerColor = 1;
        } else if (this_->mState == ROULETTE_STATE_LIFTING || this_->mState == ROULETTE_STATE_LIFTED) {
            param.f20 = 0;
            param.color = GetPlayerDrawSubLayer((void*)this_->mTouchingPlayer) + 1;
            param.palette = GetPlayerDrawLayer((void*)this_->mTouchingPlayer);
            usePlayerColor = 1;
        }
        s32 picture = this_->mShownItem;
        if (*(u8*)(gGameContext + 0x7f) == 1) {
            if (*(u8*)(gGameContext + 0x7e) == 1) {
                if (picture == ROULETTE_ITEM_NIWA_0x38) {
                    if (fn_802DE814() == 0 && this_->mOwnerFarBehind == 1) picture = ROULETTE_ITEM_NIWA_0x32;
                } else if (picture == ROULETTE_ITEM_NIWA) {
                    if (fn_802DE814() == 0 && Game_CountActivePlayers(gGameContext) == 2) picture = ROULETTE_ITEM_NIWA_0x32;
                }
            }
            if (picture == ROULETTE_ITEM_HEART) {
                if (fn_802DE814() == 1 || fn_80237810(GetLinkedOrOwnPlayerIndex(this_->mOwner)) != 16) picture = ROULETTE_ITEM_RUPEE;
            }
            if (picture == ROULETTE_ITEM_CARROT) {
                if (fn_802D7948(GetAreaManager()) != 0 || (s32)this_->mRoom >= 8) picture = ROULETTE_ITEM_RUPEE;
            }
        }
        // The pictures of these three aren't in the items' order.
        if (picture == ROULETTE_ITEM_CARROT) picture = 8;
        else if (picture == ROULETTE_ITEM_NIWA_0x38) picture = 4;
        else if (picture == ROULETTE_ITEM_NIWA) picture = 10;
        Actor_DrawSprite(this_, lbl_8047182C, picture + 0x90, &param, alpha, lbl_80541AEC, lbl_80541AEC);
        Actor_SyncSpriteToGba(this_->field_198, this_->mRoom, &this_->mPos, picture + 0x90, 0, 2, -1, usePlayerColor, 0, 0);
    }
}

extern "C" u8 TryPlayerPickUpActor(s32,s32,u8,u8);
extern "C" void Roulette_StartSpin(char*);
extern "C" void Roulette_PushOutOfPlayers(char*);
extern "C" void fn_80322BC4(char*);
extern "C" void ApproachClamped(f32*,f32,f32,f32);
extern "C" u8 fn_80239C00(s32,void*,s32);
extern "C" u8 fn_8023ED8C(s32);
extern "C" u8 fn_8023EBB8(s32);
extern "C" u8 fn_802308E0(s32);
extern "C" s32 SetPlayerPoseAtPosition(s32,void*,s32,s32,s32,s32,s32);
extern "C" void Actor_DetachFromArea(char*);
extern "C" void* GetPlayerPos(s32);
extern "C" s32 GetPlayerDrawAlpha(s32);
extern "C" void* gHud;
extern "C" void Hud_ShowMessage(void*,s32,s32,s32);
extern "C" const f32 lbl_80541B08,lbl_80541B0C,lbl_80541B10,lbl_80541B14,lbl_80541B18,lbl_80541B1C;
extern "C" void Roulette_UpdateSpin(char*);
extern "C" void fn_8038BD08(s32,s32,s32,void*,s32);
extern "C" void fn_80230F44(s32,s32);
extern "C" u8 Talk_TryFinish(s32);
extern "C" void* ActorPool_GetByHandle(void*,s32);
extern "C" void Players_SetGroupHoldMode(s32,s32);
extern "C" u8 PlayerMgr_HasAnyStatusFlagSet(s32);
extern "C" void* fn_8023A478(s32);
extern "C" s32 fn_8023A240(s32);
extern "C" const f32 lbl_80541B20,lbl_80541B24,lbl_80541B28,lbl_80541B30,lbl_80541B34;
#pragma opt_common_subs off
#pragma opt_loop_invariants off
extern "C" void fn_80321200(char* p) {
    if (I6(p,0x230)==1 || I6(p,0x230)==3) {
        if (TryPlayerPickUpActor(I6(p,0x23c),I6(p,0x198),0,0)==1) {
            if (I6(p,0x230)==1) Roulette_StartSpin(p);
            else I6(p,0x230)=4;
        }
        return;
    }
#if defined(VERSION_G4SP01)
    if (H6(p,0x94) == 3 && (fn_802D7948(GetAreaManager()) != 0 || I6(p,4) >= 8)) {
        fn_8023EE28(I6(p,0x23c));
        detach__5ActorFv(p);
        return;
    }
#endif
    V6(p,0xc)+=V6(p,0x3c);
    if (I6(p,0x2a8)>0) {
        ApproachClamped(&F6(p,0xc),F6(p,0x2b8),lbl_80541AD8,lbl_80541AEC);
        ApproachClamped(&F6(p,0x10),F6(p,0x2bc),lbl_80541AD8,lbl_80541AEC);
        F6(p,0x238)+=lbl_80541AD8;
        F6(p,0x234)-=lbl_80541B08;
        if (F6(p,0x234)<lbl_80541AD8) detach__5ActorFv(p);
        return;
    }
    switch(I6(p,0x230)) {
    case 0:case 8:
        {
            s32 room=I6(p,4);
            char* manager=(char*)GetAreaManager();
            if (((u8*)(manager+0x131df))[room]==0) {
                if (F6(p,0x14)>lbl_80541AE0) {
                    if (I6(p,0x27c)==0) {Actor_PlaySound(p,0x30048,0);I6(p,0x27c)=1;}
                    F6(p,0x44)-=lbl_80541AD8;
                } else if (F6(p,0x14)<lbl_80541AE0) {
                    if (B6(p,0x2a4)==0) {
                        I6(p,0x230)=0;
                        Actor_ResolveTerrainCollision(p,0,0);
                        if (I6(p,0x2a8)>0 || B6(p,0x2ac)==1) return;
                        Actor_PlaySound(p,0x30049,0);
                        SpawnParticleEffect(I6(p,4),p+0xc,lbl_80541B0C,0x3cf,0,-1,0,0,1);
                        B6(p,0x2a4)=1;
                        F6(p,0x44)=lbl_80541AE8*ItemRandom321200()+lbl_80541AE8;
                        F6(p,0x3c)=lbl_80541AE8-ItemRandom321200();
                        F6(p,0x40)=lbl_80541AE8-ItemRandom321200();
                    } else {
                        B6(p,0x2a4)=0;
                        F6(p,0x14)=lbl_80541AE0;
                        F6(p,0x3c)=F6(p,0x40)=F6(p,0x44)=lbl_80541AE0;
                    }
                }
                if (I6(p,0x230)!=0) break;
                Actor_ResolveTerrainCollision(p,0,0);
            } else {
                JGeometry::TVec3<f32> movement;
                movement.zero();
                ((u8(*)(char*,void*,s32))Actor_ResolveTerrainCollision)(p,&movement,0);
                if (lbl_80541AE0==movement.y) {
                    if (I6(p,0x27c)==0) {Actor_PlaySound(p,0x30048,0);I6(p,0x27c)=1;}
                    if (B6(p,0x2a5)==1) {B6(p,0x2a4)=0;B6(p,0x2a5)=0;}
                    F6(p,0x40)+=lbl_80541B10;
                } else if (B6(p,0x2a4)==0) {
                    Actor_PlaySound(p,0x30049,0);
                    SpawnParticleEffect(I6(p,4),p+0xc,lbl_80541B0C,0x3cf,0,-1,0,0,1);
                    B6(p,0x2a4)=1;
                    F6(p,0x3c)=lbl_80541AE8-ItemRandom321200();
                    F6(p,0x40)=lbl_80541B14-ItemRandom321200();
                } else {
                    B6(p,0x2a5)=1;
                    F6(p,0x3c)=F6(p,0x40)=F6(p,0x44)=lbl_80541AE0;
                    F6(p,0x40)=lbl_80541AEC;
                }
            }
            JGeometry::TBox2<f32> box;
            f32 y=F6(p,0x10),x=F6(p,0xc);
            box.i.x=F6(p,0x60);box.i.y=F6(p,0x64);box.f.x=F6(p,0x68);box.f.y=F6(p,0x6c);
            box.addPos(x,y);
            I6(p,0x29c)=-1;
            if (I6(p,0x2a8)==0) {
                Roulette_PushOutOfPlayers(p);
                for (s32 i=0;i<4;i++) {
                    if (fn_80239C00(i,&box,I6(p,4))==1 && F6(GetPlayerPosition(i),8)<=lbl_80541AE0) {
                        I6(p,0x29c)=i;break;
                    }
                }
            }
            if (I6(p,0x29c)>=0 && !fn_8023ED8C(I6(p,0x29c)) && !fn_8023EBB8(I6(p,0x29c))) {
                F6(p,0x234)=lbl_80541AEC;
                I6(p,0xb0)=0;
                if (B6(gGameContext,0x7f)==1) {
                    if (fn_802308E0(I6(p,0x29c))==1) {
                        I6(p,0x23c)=I6(p,0x29c);
                        JGeometry::TVec3<f32> playerPos(*(Vec*)GetPlayerPosition(I6(p,0x29c)));
                        JGeometry::TVec3<f32> target;
                        target.set(playerPos.x,playerPos.y-lbl_80541B18,playerPos.z);
                        SetPlayerPoseAtPosition(I6(p,0x29c),&playerPos,0xed,255,-128,-128,1);
                        V6(p,0xc)=target;
                        I6(p,0x258)=90;I6(p,0x25c)=10;
                        F6(p,0x3c)=F6(p,0x40)=F6(p,0x44)=lbl_80541AE0;
                        I6(p,0x230)=5;
                        Actor_DetachFromArea(p);
                    }
                } else if (TryPlayerPickUpActor(I6(p,0x29c),I6(p,0x198),1,0)==1) {
                    I6(p,0x23c)=I6(p,0x29c);
                    if (H6(p,0x94)==0) {
                        Roulette_StartSpin(p);
                        if (I6(p,4)>=8 && B6(gGameContext,0x7e)==1)
                            Hud_ShowMessage(gHud,0x1a1,I6(p,0x29c),0);
                    } else if (H6(p,0x94)==2) fn_80322BC4(p);
                }
            }
            if (B6(gGameContext,0x7f)==0) {
                I6(p,0x278)--;
                if (I6(p,0x278)<=0) detach__5ActorFv(p);
            }
        }
        break;
    case 2: {

            s32 room=I6(p,4);
            char* manager=(char*)GetAreaManager();
            if (((u8*)(manager+0x131df))[room]==0) {
                if (B6(p,0xc4)) {
                    V6(p,0xc).set(*(JGeometry::TVec3<f32>*)GetPlayerPos(I6(p,0xc8)));
                    I6(p,4)=GetPlayerRoom(I6(p,0xc8));
                    
                    B6(p,0x28c)=GetPlayerDrawAlpha(I6(p,0xc8));
                } else {
                    F6(p,0x44)+=lbl_80541B1C;
                    V6(p,0xc)+=V6(p,0x3c);
                    if (F6(p,0x14)<lbl_80541AE0 || Actor_ResolveTerrainCollision(p,0,0)) ((Actor*)p)->v07();
                }
            } else {
                if (B6(p,0xc4)) {
                    V6(p,0xc).set(*(JGeometry::TVec3<f32>*)GetPlayerPos(I6(p,0xc8)));
                    I6(p,4)=GetPlayerRoom(I6(p,0xc8));
                    B6(p,0x28c)=GetPlayerDrawAlpha(I6(p,0xc8));
                } else {
                    if(I6(p,0x26c)==0) {
                        F6(p,0x40)-=F6(p,0x44);
                        F6(p,0x10)-=F6(p,0x14);
                        F6(p,0x14)=lbl_80541AE0;F6(p,0x44)=lbl_80541AE0;I6(p,0x26c)=1;
                    }
                    if(I6(p,0x26c)==1) F6(p,0x40)+=lbl_80541B10;
                    V6(p,0xc)+=V6(p,0x3c);
                    if(Actor_ResolveTerrainCollision(p,0,0)) ((Actor*)p)->v07();
                }
            }

        if(I6(p,0x24c)<=0 && I6(p,0x294)==I6(p,0x264) && I6(p,0x248)<=1) {I6(p,0x248)=90;I6(p,0x230)=4;}
        break;
    }
    case 3:I6(p,0x230)=4;break;
    case 4: {

            s32 room=I6(p,4);
            char* manager=(char*)GetAreaManager();
            if (((u8*)(manager+0x131df))[room]==0) {
                if (B6(p,0xc4)) {
                    V6(p,0xc).set(*(JGeometry::TVec3<f32>*)GetPlayerPos(I6(p,0xc8)));
                    I6(p,4)=GetPlayerRoom(I6(p,0xc8));
                    I6(p,0x290)=(Player_GetFacingByIndex(I6(p,0xc8))&1)<<1;
                    B6(p,0x28c)=GetPlayerDrawAlpha(I6(p,0xc8));
                } else {
                    F6(p,0x44)+=lbl_80541B1C;
                    V6(p,0xc)+=V6(p,0x3c);
                    if (F6(p,0x14)<lbl_80541AE0 || Actor_ResolveTerrainCollision(p,0,0)) ((Actor*)p)->v07();
                }
            } else {
                if (B6(p,0xc4)) {
                    V6(p,0xc).set(*(JGeometry::TVec3<f32>*)GetPlayerPos(I6(p,0xc8)));
                    I6(p,4)=GetPlayerRoom(I6(p,0xc8));
                    B6(p,0x28c)=GetPlayerDrawAlpha(I6(p,0xc8));
                } else {
                    if(I6(p,0x26c)==0) {
                        F6(p,0x40)-=F6(p,0x44);
                        F6(p,0x10)-=F6(p,0x14);
                        F6(p,0x14)=lbl_80541AE0;F6(p,0x44)=lbl_80541AE0;I6(p,0x26c)=1;
                    }
                    if(I6(p,0x26c)==1) F6(p,0x40)+=lbl_80541B10;
                    V6(p,0xc)+=V6(p,0x3c);
                    if(Actor_ResolveTerrainCollision(p,0,0)) ((Actor*)p)->v07();
                }
            }

        if(I6(p,0x248)%30==29) Actor_PlaySound(p,0x3006e,0);
        break;
    }
    case 5: {
        JGeometry::TVec3<f32> playerPos(*(Vec*)GetPlayerPosition(I6(p,0x29c)));
        I6(p,0x258)--;
        if(I6(p,0x258)<=0) {
            if(B6(gGameContext,0x7e)==1) {
                s32 room=I6(p,4);
                if(room>=8 && B6(gGameContext,0x7e)==1) Hud_ShowMessage(gHud,0x1a1,I6(p,0x29c),0);
                else {
                    JGeometry::TVec3<f32> pos=V6(p,0xc);
                    fn_8038BD08(I6(p,0x29c),0xd3,room,&pos,1);
                }
            } else {
                s32 room=I6(p,4);
                JGeometry::TVec3<f32> pos=V6(p,0xc);
                fn_8038BD08(I6(p,0x29c),0xd3,room,&pos,1);
            }
            I6(p,0x230)=6;
        } else {
            I6(p,0x25c)--;
            if(I6(p,0x25c)<=0) {
                I6(p,0x270)++;
                if(I6(p,0x270)==1) {
                    F6(p,0x10)=playerPos.y-lbl_80541B20;I6(p,0x25c)=4;
                    fn_80230F44(GetLinkedOrOwnPlayerIndex(I6(p,0x29c)),0x1000002);
                } else if(I6(p,0x270)<=3) {
                    I6(p,0x270)=3;F6(p,0x10)=playerPos.y-lbl_80541B24;I6(p,0x25c)=200;
                    I6(p,0x2c8)=SpawnParticleEffect(I6(p,4),p+0xc,lbl_80541B28,0x562,0,1,0,0,1);
                    I6(p,0x2c4)=SpawnParticleEffect(I6(p,4),p+0xc,lbl_80541B2C,0x563,0,1,0,0,1);
                }
                SetPlayerPoseAtPosition(I6(p,0x29c),&playerPos,I6(p,0x270)+0xed,255,-128,-128,1);
            }
        }
        break;
    }
    case 6: {
        if(Talk_TryFinish(I6(p,0x29c))) {
            s32 id=I6(p,0x2a0);
            if(id>=0) {
                char* obj=(char*)ActorPool_GetByHandle(GetActorPool(),id);
                if(obj) B6(obj,0x11c)=0;
                I6(p,0x2a0)=-1;
            }
            Players_SetGroupHoldMode(I6(p,0x29c),0);
            if(TryPlayerPickUpActor(I6(p,0x29c),I6(p,0x198),0,0)) {
                char* emitter=*(char**)(p+0x2c4);
                if(emitter) {I6(emitter,0xf4)|=1;I6(emitter,0x24)=1;I6(p,0x2c4)=0;}
                emitter=*(char**)(p+0x2c8);
                if(emitter) {I6(emitter,0xf4)|=1;I6(emitter,0x24)=1;I6(p,0x2c8)=0;}
                I6(p,0x23c)=I6(p,0x29c);
                if(H6(p,0x94)==0) Roulette_StartSpin(p);
                else if(H6(p,0x94)==2) fn_80322BC4(p);
            }
        } else if(I6(p,0x2a0)<0) {
            I6(p,0x2a0)=Actor_CreateByID(GetActorPool(),0x50454646,I6(p,4),(f32*)(p+0xc),(I6(p,0x29c)&3)|0x24,-1,-1);
        }
        break;
    }
    case 7: {
        s32 room;
        s32 i;
        for(i=0;i<4;i++) {
            if(PlayerMgr_HasAnyStatusFlagSet(i)==1) {
                room=I6(p,4);
                if(room==GetPlayerRoom(i)) {
                    JGeometry::TVec3<f32>* pos=(JGeometry::TVec3<f32>*)fn_8023A478(i);
                    f32 dx=pos->x-F6(p,0xc),dy=pos->y-F6(p,0x10);
                    f32 xx=dx*dx; f32 yy=dy*dy;
                    if(!(xx+yy>lbl_80541B30)) {
                        s32 dir=-1;
                        s32 kind=I6(p,0x2b0);
                        switch(kind) {
                        case 1:case 6:dir=fn_8023A240(kind)^1;break;
                        case 2:case 3:case 4:case 5:dir=kind-2;break;
                        case 7:case 8:case 9:case 10:dir=kind-7;break;
                        }
                        switch(dir) {
                        case 0:{JGeometry::TVec3<f32> v(lbl_80541AE4,lbl_80541AE0,lbl_80541AE4);V6(p,0x3c)=v;break;}
                        case 1:{JGeometry::TVec3<f32> v(lbl_80541B34,lbl_80541AE0,lbl_80541AE4);V6(p,0x3c)=v;break;}
                        case 2:{JGeometry::TVec3<f32> v(lbl_80541AE0,lbl_80541AE4,lbl_80541AE4);V6(p,0x3c)=v;break;}
                        case 3:{JGeometry::TVec3<f32> v(lbl_80541AE0,lbl_80541B34,lbl_80541AE4);V6(p,0x3c)=v;break;}
                        default:{JGeometry::TVec3<f32> v(lbl_80541AE0,lbl_80541AE0,lbl_80541AE4);V6(p,0x3c)=v;break;}
                        }
                        I6(p,0x2b0)=0;I6(p,0xb0)=0x2100a;I6(p,0x230)=8;return;
                    }
                }
            }
        }
        break;
    }
    }
    Roulette_UpdateSpin(p);
}
#pragma opt_common_subs reset
#pragma opt_loop_invariants reset
extern "C" void fn_803221F4(char* p) {
    *(f32*)(p + 0x44) = lbl_80541AE0;
    *(f32*)(p + 0x40) = lbl_80541AE0;
    *(f32*)(p + 0x3c) = lbl_80541AE0;
    if (*(s32*)(p + 0x278) <= 0xb4) {
        *(s32*)(p + 0x278) = 0xb6;
    }
}

// Handles special tiles for the actor and reports whether it can enter the queried position.
extern "C" s32 fn_8032221C(char* actor, s32 room, f32* queryPosition) {
    s32 secondEffect;
    s32 firstEffect;
    s32 tileKind;
    f32 tileCenterX;
    f32 tileCenterY;
    int lookupRoom = room;

    tileKind = ((u16 (*)(f32*, s32))getMapCellType)(queryPosition, room);
    getMapTileId(queryPosition, room);
    if ((u32)(tileKind - 0x10) <= 6 || tileKind == 0x17) {
        *(s32*)(actor + 0x274) = 1;
        return 0;
    }
    if (*(s32*)(actor + 0x2a8) == 0 && tileKind == 3) {
        if (*(f32*)(actor + 0x14) < lbl_80541AD8) {
            tileCenterX = lbl_80541ADC + (f32)((s32)queryPosition[0] & 0xfff0);
            tileCenterY = lbl_80541ADC + (f32)((s32)queryPosition[1] & 0xfff0);
            *(f32*)(actor + 0x2b8) = tileCenterX;
            *(f32*)(actor + 0x2bc) = tileCenterY;
            *(s32*)(actor + 0x2a8) = 1;
            *(f32*)(actor + 0x14) = lbl_80541AE0;
            *(f32*)(actor + 0x3c) = lbl_80541AE0;
            *(f32*)(actor + 0x40) = lbl_80541AE0;
            *(f32*)(actor + 0x44) = lbl_80541AE0;
        }
        return 0;
    }
    if (tileKind == 0xe && *(u8*)(actor + 0x2ac) == 0) {
        if (*(f32*)(actor + 0x14) < lbl_80541AD8) {
            if (fn_802DEB58() != 0) {
                firstEffect = 0x45e;
                secondEffect = 0x45f;
            } else {
                if (fn_802DE9A0() != 0) {
                    firstEffect = 0x2a9;
                    secondEffect = 0x2aa;
                    Actor_PlaySound(actor, 0x5005f, 0);
                } else {
                    if (*(f32*)(actor + 0x14) < lbl_80541AD8) {
                        tileCenterX = lbl_80541ADC + (f32)((s32)queryPosition[0] & 0xfff0);
                        tileCenterY = lbl_80541ADC + (f32)((s32)queryPosition[1] & 0xfff0);
                        *(f32*)(actor + 0x2b8) = tileCenterX;
                        *(f32*)(actor + 0x2bc) = tileCenterY;
                        *(s32*)(actor + 0x2a8) = 1;
                        *(u8*)(actor + 0x2ac) = 1;
                        *(f32*)(actor + 0x14) = lbl_80541AE0;
                        *(f32*)(actor + 0x3c) = lbl_80541AE0;
                        *(f32*)(actor + 0x40) = lbl_80541AE0;
                        *(f32*)(actor + 0x44) = lbl_80541AE0;
                    }
                    return 0;
                }
            }
            SpawnParticleEffect(*(u32*)(actor + 4), actor + 0xc, lbl_80541AE4, firstEffect, -1, 1, 0, 0, 1);
            SpawnParticleEffect(*(u32*)(actor + 4), actor + 0xc, lbl_80541AE4, secondEffect, 0, 0, 0, 0, 1);
            *(u8*)(actor + 0x2ac) = 1;
            detach__5ActorFv(actor);
        }
        return 0;
    }
    if ((tileKind == 0xd || tileKind == 0x3b) && *(u8*)(actor + 0x2ac) == 0) {
        if (*(f32*)(actor + 0x14) < lbl_80541AD8) {
            SpawnParticleEffect(*(u32*)(actor + 4), actor + 0xc, lbl_80541AE4, 0x3d0, 0, 1, 0, 0, 1);
            detach__5ActorFv(actor);
            *(u8*)(actor + 0x2ac) = 1;
        }
        return 0;
    }
    if (tileKind != 0 && tileKind != 3 && tileKind != 0xe && tileKind != 0xd && tileKind != 0x3b && tileKind != 4 && tileKind != 5 && tileKind != 6 && tileKind != 7 && tileKind != 2 && tileKind != 0x50 && tileKind != 0xc &&
#if defined(VERSION_G4SP01)
        tileKind != 0x23 &&
#endif
        tileKind != 0x27 && tileKind != 0x28 && tileKind != 0x29 && tileKind != 0x2a && tileKind != 0x2b && tileKind != 0x2c && tileKind != 0x2d && tileKind != 0x2e && tileKind != 0x2f && tileKind != 0x20 && tileKind != 0x39 && tileKind != 0x3a && tileKind != 0x4c && tileKind != 0x4d && tileKind != 0x4e && tileKind != 0x4f) {
        if (getMapTileId(queryPosition, lookupRoom) == 0x3a || getMapTileId(queryPosition, lookupRoom) == 0x3d) {
            *(s32*)(actor + 0x274) = 0;
            return 0;
        }
        if (tileKind == 0x25) {
            if (*(s32*)(actor + 0x274) == 0 && *(u8*)((char*)GetAreaManager() + 0x171) == 0) {
                return 1;
            }
            return 0;
        }
        if (tileKind == 0x26) {
            if (*(s32*)(actor + 0x274) == 0 && *(u8*)((char*)GetAreaManager() + 0x171) == 1) {
                return 1;
            }
            return 0;
        }
        if (*(s32*)(actor + 0x274) == 0 && (tileKind != 0x22 || *(u8*)((char*)GetAreaManager() + 0x170) == 1)) {
            return 1;
        }
    }
    return 0;
}

// Advance the roulette box's icon animation and spin state. In idle/pickup/non-roulette states
// toggles the display icon every 10 frames; in state 2 waits out the pre-spin delay, rolls 40..46
// spin steps to land on `targetSlot`, then ticks through the 7 prize slots while slowing down
// over the final 7 steps using lbl_80471760 ({5, 10, 15, 20, 25, 30, 35, 40, 45} frames).
extern "C" void Roulette_UpdateSpin(char* actor) {
    struct RouletteActor {
        /* 0x000 */ u8 pad0[0x94];
        /* 0x094 */ u16 variant;         // 2 = mystery box (always blinks)
        /* 0x096 */ u8 pad96[0x230 - 0x96];
        /* 0x230 */ s32 state;
        /* 0x234 */ u8 pad234[0x248 - 0x234];
        /* 0x248 */ s32 stepTimer;
        /* 0x24c */ s32 remainingSteps;
        /* 0x250 */ u8 pad250[0x260 - 0x250];
        /* 0x260 */ s32 preSpinDelay;
        /* 0x264 */ s32 displayIcon;
        /* 0x268 */ s32 currentSlot;
        /* 0x26c */ u8 pad26c[0x288 - 0x26c];
        /* 0x288 */ s32 prizeTable;
        /* 0x28c */ u8 pad28c[0x2a6 - 0x28c];
        /* 0x2a6 */ u8 waitingToSpin;
        /* 0x2a7 */ u8 pad2a7[0x2b4 - 0x2a7];
        /* 0x2b4 */ s32 targetSlot;
    };
    enum {
        ROULETTE_STATE_IDLE = 0,
        ROULETTE_STATE_SPINNING = 2,
        ROULETTE_STATE_PICKUP_FIRST = 5,
        ROULETTE_VARIANT_MYSTERY = 2,
        ROULETTE_SLOT_COUNT = 7,
        ROULETTE_BLINK_INTERVAL = 10,
        ROULETTE_FAST_STEP_INTERVAL = 5,
        ROULETTE_MIN_SPIN_STEPS = 40,
        ROULETTE_SLOWDOWN_STEPS = 7,
        SFX_ROULETTE_TICK = 0x3006a
    };
    RouletteActor* roulette = (RouletteActor*)actor;
    s32 state = roulette->state;
    if (state == ROULETTE_STATE_IDLE || (u32)(state - ROULETTE_STATE_PICKUP_FIRST) <= 3 || roulette->variant == ROULETTE_VARIANT_MYSTERY) {
        if (roulette->stepTimer <= 0) {
            roulette->displayIcon ^= 1;
            roulette->stepTimer = ROULETTE_BLINK_INTERVAL;
        }
    } else if (state == ROULETTE_STATE_SPINNING) {
        if (roulette->waitingToSpin == 1) {
            if (roulette->preSpinDelay > 0) {
                if (roulette->stepTimer <= 0) {
                    roulette->displayIcon ^= 1;
                    roulette->stepTimer = ROULETTE_BLINK_INTERVAL;
                }
                roulette->preSpinDelay -= 1;
            } else {
                u32 floatBits;
                char* rng = gGameContext;
                *(u32*)(rng + GAME_RNG_SEED) = *(u32*)(rng + GAME_RNG_SEED) * 0x19660d + 0x3c6ef35f;
                floatBits = (*(u32*)(rng + GAME_RNG_SEED) >> 9) | 0x3f800000;
                roulette->remainingSteps = (s32)(lbl_80541B38 * (*(f32*)&floatBits - lbl_80541AEC)) + ROULETTE_MIN_SPIN_STEPS;
                roulette->currentSlot = roulette->targetSlot - roulette->remainingSteps % ROULETTE_SLOT_COUNT;
                if (roulette->currentSlot < 0) {
                    roulette->currentSlot += ROULETTE_SLOT_COUNT;
                }
                roulette->displayIcon = sRouletteSlotPrizes[roulette->prizeTable][roulette->currentSlot];
                roulette->stepTimer = ROULETTE_FAST_STEP_INTERVAL;
                roulette->waitingToSpin = 0;
            }
        } else if (roulette->stepTimer <= 0) {
            if (roulette->remainingSteps > ROULETTE_SLOWDOWN_STEPS) {
                roulette->stepTimer = ROULETTE_FAST_STEP_INTERVAL;
            } else {
                if (roulette->remainingSteps < 0) {
                    roulette->remainingSteps = 0;
                }
                roulette->stepTimer = lbl_80471760[ROULETTE_SLOWDOWN_STEPS - roulette->remainingSteps];
            }
            roulette->currentSlot += 1;
            roulette->currentSlot = roulette->currentSlot % ROULETTE_SLOT_COUNT;
            roulette->displayIcon = sRouletteSlotPrizes[roulette->prizeTable][roulette->currentSlot];
            Actor_PlaySound(actor, SFX_ROULETTE_TICK, 0);
            roulette->remainingSteps -= 1;
        }
    }
    if (roulette->stepTimer >= 0) {
        roulette->stepTimer -= 1;
    }
}

// Pushes the roulette out from under every player overlapping it, by half the distance still missing
// to 15 px, along the axis the player faces (never vertically in a room seen from the side). If that
// ends inside terrain the move is undone. A smaller hit box (6 instead of 8 px) is used meanwhile.
extern "C" void Roulette_PushOutOfPlayers(char* p) {
    enum { FACING_RIGHT, FACING_LEFT, FACING_DOWN, FACING_UP, PUSH_DISTANCE = 15, SIDE_VIEW_FLAGS = 0x131df };
    Actor* roulette = (Actor*)p;
    s32 room;
    roulette->mHitBoxMinX = lbl_80541B3C;
    roulette->mHitBoxMinY = lbl_80541B3C;
    roulette->mHitBoxMaxX = lbl_80541B40;
    roulette->mHitBoxMaxY = lbl_80541B40;
    JGeometry::TVec3<f32> oldPos(*(JGeometry::TVec3<f32>*)&roulette->mPos);
    u8 playerMask = Actor_GetOverlappingPlayerMask(p, -1);
    if (playerMask) {
        u8 playerBit = 1;
        for (s32 i = 0; i < 4; i++, playerBit <<= 1) {
            if (playerMask & playerBit) {
                JGeometry::TVec3<f32> playerPos(*(JGeometry::TVec3<f32>*)GetPlayerPosition(i));
                s32 distX = (f32)__fabs(roulette->mPos.x - playerPos.x);
                s32 distY = (f32)__fabs(roulette->mPos.y - playerPos.y);
                s32 facing = Player_GetFacingByIndex(i);
                if ((distX >= 0 && distX <= PUSH_DISTANCE && facing == FACING_RIGHT) || facing == FACING_LEFT) {
                    if (roulette->mPos.x > playerPos.x) {
                        roulette->mPos.x += (f32)((PUSH_DISTANCE - distX) >> 1);
                    } else {
                        roulette->mPos.x -= (f32)((PUSH_DISTANCE - distX) >> 1);
                    }
                }
                room = roulette->mRoom;
                u8* areaManager = (u8*)GetAreaManager();
                if (areaManager[room + SIDE_VIEW_FLAGS] == 0) {
                    if ((distY >= 0 && distY <= PUSH_DISTANCE && facing == FACING_UP) || facing == FACING_DOWN) {
                        if (roulette->mPos.y > playerPos.y) {
                            roulette->mPos.y += (f32)((PUSH_DISTANCE - distY) >> 1);
                        } else {
                            roulette->mPos.y -= (f32)((PUSH_DISTANCE - distY) >> 1);
                        }
                    }
                }
            }
        }
    }
    if (Actor_ResolveTerrainCollision(p, 0, 0) == 1) {
        *(JGeometry::TVec3<f32>*)&roulette->mPos = oldPos;
    }
    roulette->mHitBoxMinX = lbl_80541B44;
    roulette->mHitBoxMinY = lbl_80541B44;
    roulette->mHitBoxMaxX = lbl_80541ADC;
    roulette->mHitBoxMaxY = lbl_80541ADC;
}

extern "C" void fn_80322BC4(char* p) {
    f32 chance;
    s32 count = 0;
    s32 n = 0;
    s32 a;
    s32 i;
    s32 buf[10];
    u32 flags;

    if (*(u8*)(gGameContext + 0x7e) == 0) {
        count = 4;
    } else if (*(u8*)(gGameContext + 0x7f) == 1) {
        a = Players_GetForceGems(*(s32*)(p + 0x23c));
        for (i = 0; i < 4; i++) {
            if (Player_IsEnabled(i) == 1 && *(s32*)(p + 4) == GetPlayerRoom(i) && !Players_GetField_0x454(i) && a < Players_GetForceGems(i)) {
                count++;
            }
        }
    } else {
        a = fn_80237774(*(s32*)(p + 0x23c));
        for (i = 0; i < 4; i++) {
            if (Player_IsEnabled(i) && *(s32*)(p + 4) == GetPlayerRoom(i) && !Players_GetField_0x454(i) && a < fn_80237774(i)) {
                count++;
            }
        }
    }

    flags = *(u32*)(p + 0x90);
    if ((flags >> 18) & 1) {
        buf[0] = 10;
        n = 1;
    }
    if ((flags >> 19) & 1) {
        buf[n++] = 3;
    }
    if ((flags >> 20) & 1) {
        buf[n++] = 4;
    }
    if ((flags >> 21) & 1) {
        buf[n++] = 8;
    }
    if ((flags >> 22) & 1) {
        buf[n++] = 6;
    }
    if ((flags >> 23) & 1) {
        buf[n++] = 5;
    }
    if ((flags >> 24) & 1) {
        buf[n++] = 7;
    }
    if ((flags >> 25) & 1) {
        buf[n++] = 1;
    }
    if ((flags >> 26) & 1) {
        buf[n++] = 9;
    }
    if ((flags >> 4) & 1) {
        buf[n++] = 2;
    }

    {
        u32 bits;
        char* rng = gGameContext;

        *(u32*)(rng + GAME_RNG_SEED) = *(u32*)(rng + GAME_RNG_SEED) * 0x19660d + 0x3c6ef35f;
        bits = (*(u32*)(rng + GAME_RNG_SEED) >> 9) | 0x3f800000;
        *(s32*)(p + 0x294) = buf[(s32)((f32)n * (*(f32*)&bits - lbl_80541AEC)) % n];
    }

    if (*(s32*)(p + 0x294) != 2) {
        switch (count) {
        case 0:
            chance = lbl_80541B48;
            break;
        case 1:
            chance = lbl_80541B2C;
            break;
        case 2:
            chance = lbl_80541B4C;
            break;
        case 3:
            chance = lbl_80541AD8;
            break;
        case 4:
            chance = lbl_80541AE8;
            break;
        }
        {
            u32 bits;
            char* rng = gGameContext;

            *(u32*)(rng + GAME_RNG_SEED) = *(u32*)(rng + GAME_RNG_SEED) * 0x19660d + 0x3c6ef35f;
            bits = (*(u32*)(rng + GAME_RNG_SEED) >> 9) | 0x3f800000;
            if (*(f32*)&bits - lbl_80541AEC >= chance) {
                *(s32*)(p + 0x298) = 2;
            }
        }
    }
    *(s32*)(p + 0x230) = 4;
}

extern "C" s32 Players_GetForceGems(s32 i);
extern "C" u8 IsPlayerLinked(s32 i);
// Starts a roulette spin. Picks the prize table (+0x288) from the spinning
// player's (+0x23c) standing against the other unlinked players (1 leader,
// 2 middle, 3 last, 4 no ranking, 5 fixed/forced, +0x2ad set when 500+ behind),
// rolls the winning slot (+0x2b4, 0-6) unless it is forced (+0x284 >= 2), and
// sets the number of steps (+0x24c) and starting slot (+0x268) of the spin.
extern "C" void Roulette_StartSpin(char* self) {
    s32 best;
    s32 worst;
    s32 mine;
    s32 i;
    char* game;

    if (*(s32*)(self + 0x284) == 0) {
        game = gGameContext;
        if (*(u8*)(game + 0x7e) == 0) {
            *(s32*)(self + 0x288) = 0;
        } else if (*(u8*)(game + 0x7f) == 1) {
            mine = best = worst = Players_GetForceGems(*(s32*)(self + 0x23c));
            for (i = 0; i < 4; i++) {
                if (IsPlayerLinked(i) == 0) {
                    if (best < Players_GetForceGems(i)) {
                        best = Players_GetForceGems(i);
                    }
                    if (worst > Players_GetForceGems(i)) {
                        worst = Players_GetForceGems(i);
                    }
                }
            }
            if (best == mine) {
                *(s32*)(self + 0x288) = 1;
            } else if (worst == mine) {
                *(s32*)(self + 0x288) = 3;
                if (best - mine >= 500) {
                    *(u8*)(self + 0x2ad) = 1;
                }
            } else {
                *(s32*)(self + 0x288) = 2;
                if (best - mine >= 500) {
                    *(u8*)(self + 0x2ad) = 1;
                }
            }
        } else {
            *(s32*)(self + 0x288) = 4;
        }
    } else if (*(s32*)(self + 0x284) == 1) {
        *(s32*)(self + 0x288) = 5;
    } else {
        *(s32*)(self + 0x288) = 5;
    }
    *(s32*)(self + 0x230) = 2;
    if (*(s32*)(self + 0x284) == 0) {
        u32 bits;
        game = gGameContext;
        *(u32*)(game + GAME_RNG_SEED) = *(u32*)(game + GAME_RNG_SEED) * 0x19660d + 0x3c6ef35f;
        bits = (*(u32*)(game + GAME_RNG_SEED) >> 9) | 0x3f800000;
        *(s32*)(self + 0x2b4) = (s32)(lbl_80541B38 * (*(f32*)&bits - lbl_80541AEC)) % 7;
    } else if (*(s32*)(self + 0x284) == 1) {
        u32 bits;
        game = gGameContext;
        *(u32*)(game + GAME_RNG_SEED) = *(u32*)(game + GAME_RNG_SEED) * 0x19660d + 0x3c6ef35f;
        bits = (*(u32*)(game + GAME_RNG_SEED) >> 9) | 0x3f800000;
        *(s32*)(self + 0x2b4) = (s32)(lbl_80541B38 * (*(f32*)&bits - lbl_80541AEC)) % 7;
    } else {
        *(s32*)(self + 0x2b4) = *(s32*)(self + 0x284);
    }
    *(s32*)(self + 0x294) = sRouletteSlotPrizes[*(s32*)(self + 0x288)][*(s32*)(self + 0x2b4)];
    game = gGameContext;
    if (*(u8*)(game + 0x7f) == 0) {
        *(s32*)(self + 0x260) = 0x14;
    } else {
        u32 bits;
        *(u32*)(game + GAME_RNG_SEED) = *(u32*)(game + GAME_RNG_SEED) * 0x19660d + 0x3c6ef35f;
        bits = (*(u32*)(game + GAME_RNG_SEED) >> 9) | 0x3f800000;
        *(s32*)(self + 0x24c) = (s32)(lbl_80541B38 * (*(f32*)&bits - lbl_80541AEC)) + 0x28;
        *(s32*)(self + 0x268) = *(s32*)(self + 0x2b4) - *(s32*)(self + 0x24c) % 7;
        if (*(s32*)(self + 0x268) < 0) {
            *(s32*)(self + 0x268) += 7;
        }
        *(s32*)(self + 0x264) = sRouletteSlotPrizes[*(s32*)(self + 0x288)][*(s32*)(self + 0x268)];
        *(s32*)(self + 0x248) = 5;
        *(u8*)(self + 0x2a6) = 0;
    }
}

extern "C" const f32 lbl_80541B20;
extern "C" const f32 lbl_80541B50;
extern "C" const f32 lbl_80541B54;
extern "C" const f32 lbl_80541AEC;
extern "C" const f32 lbl_80541B38;
extern "C" s32 lbl_80471760[];
extern "C" s32 sRouletteSlotPrizes[][7];
extern "C" char* gGameContext;
extern "C" void* GetAreaManager(void);
extern "C" void AreaManager_ShakeRoom(void* a, void* b, s32 c, f32 d, f32 e);
extern "C" u8 Actor_HitOverlappingPlayers(void* p, s32 a, s32 b, s32 c);
extern "C" void fn_80236074(s32 a, s32 b, s32 c);
extern "C" s32 SpawnParticleEffect(u32 id, void* p, f32 f, s32 a, s32 b, s32 c, s32 d, s32 e, s32 g);
extern "C" s32 Actor_PlaySound(void* a, u32 code, u32 z);
extern "C" void fn_803232B8(char* p) {
    *(f32*)(p + 0x14) = lbl_80541AE0;
    *(s32*)(p + 0xb0) = 0;
    *(f32*)(p + 0x60) = lbl_80541B50;
    *(f32*)(p + 0x64) = lbl_80541B50;
    *(f32*)(p + 0x68) = lbl_80541B20;
    *(f32*)(p + 0x6c) = lbl_80541B20;
    AreaManager_ShakeRoom(GetAreaManager(), *(void**)(p + 4), 0, lbl_80541B54, lbl_80541AE0);
    s32 flags;
    if (*(u8*)(gGameContext + 0x7f) == 0) {
        flags = Actor_HitOverlappingPlayers(p, 2, -1, 1);
    } else {
        flags = Actor_HitOverlappingPlayers(p, 0, -1, 1);
    }
    if (flags > 0) {
        s32 i = 0;
        do {
            if ((flags >> i) & 1) {
                fn_80236074(i, 100, 1);
            }
            i++;
        } while (i < 4);
    }
    SpawnParticleEffect(*(u32*)(p + 4), p + 0xc, lbl_80541AEC, 0x59, 1, 1, 0, 0, 1);
    SpawnParticleEffect(*(u32*)(p + 4), p + 0xc, lbl_80541AEC, 0x5a, 1, 1, 0, 0, 1);
    SpawnParticleEffect(*(u32*)(p + 4), p + 0xc, lbl_80541AEC, 0x5b, 1, 1, 0, 0, 1);
    Actor_PlaySound(p, 0x30001, 0);
}

extern "C" const f32 lbl_80541B3C;
extern "C" const f32 lbl_80541B40;
extern "C" const f32 lbl_80541B44;
extern "C" const f32 lbl_80541B58;
extern "C" const f32 lbl_80541B5C;
extern "C" const f32 lbl_80541B60;
extern "C" const f32 lbl_80541B64;
extern "C" const f32 lbl_80541ADC;
extern "C" u8 TryPlayerPickUpActor(s32 index, s32 a0, u8 a1, u8 a2);
extern "C" void Roulette_StartSpin(char* p);
// Roulette init: reads its kind (bits 0-3), forced slot (bits 8-11), owner (bits 16-17) and hiding
// place (bits 12-15) from the spawn parameter, resets its state and hit boxes, and starts it lying,
// spinning, holding its chosen item or hidden. In a room seen from the side its height goes into y.
extern "C" void Roulette_Init(char* p) {
    RouletteActor* roulette = (RouletteActor*)p;
    roulette->field_94 = roulette->field_90 & 0xf;
    *(s32*)(p + 0x284) = (roulette->field_90 >> 8) & 0xf;
    roulette->mOwner = (roulette->field_90 >> 16) & 3;
    roulette->field_290 = 0;
    *(s32*)(p + 0x2c4) = 0;
    *(s32*)(p + 0x2c8) = 0;
    *(s32*)(p + 0x240) = 0;
    *(s32*)(p + 0x244) = 0;
    *(s32*)(p + 0x280) = 0;
    roulette->mChosenItem = 0;
    *(s32*)(p + 0x288) = 0;
    roulette->field_298 = 1;
    *(u8*)(p + 0x2a4) = 0;
    *(u8*)(p + 0x2a5) = 0;
    *(u8*)(p + 0x2a6) = 1;
    roulette->mOwnerFarBehind = 0;
    *(s32*)(p + 0x2b4) = 0;
    roulette->mPictureTimer = 0;
    *(s32*)(p + 0x24c) = 0;
    *(s32*)(p + 0x250) = 0;
    *(s32*)(p + 0x254) = 0;
    *(s32*)(p + 0x258) = 0;
    *(s32*)(p + 0x25c) = 0;
    *(s32*)(p + 0x260) = 0;
    roulette->mShownItem = 0;
    *(s32*)(p + 0x268) = 0;
    *(s32*)(p + 0x26c) = 0;
    *(s32*)(p + 0x270) = 0;
    *(s32*)(p + 0x274) = 0;
    roulette->mLifetime = 900;
    *(s32*)(p + 0x27c) = 0;
    roulette->mScale = lbl_80541AEC;
    roulette->mAngle = lbl_80541AE0;
    roulette->mAlpha = 0xff;
    roulette->mTouchingPlayer = -1;
    *(f32*)(p + 0x80) = lbl_80541B58;
    *(f32*)(p + 0x84) = lbl_80541B3C;
    *(f32*)(p + 0x88) = lbl_80541B54;
    *(f32*)(p + 0x8c) = lbl_80541B40;
    *(f32*)(p + 0x60) = lbl_80541B44;
    *(f32*)(p + 0x64) = lbl_80541B44;
    *(f32*)(p + 0x68) = lbl_80541ADC;
    *(f32*)(p + 0x6c) = lbl_80541ADC;
    *(f32*)(p + 0x70) = lbl_80541B5C;
    *(f32*)(p + 0x74) = lbl_80541B60;
    *(f32*)(p + 0x78) = lbl_80541B64;
    *(f32*)(p + 0x7c) = lbl_80541ADC;
    roulette->mFalling = 0;
    roulette->field_2AC = 0;
    *(f32*)(p + 0x2c0) = lbl_80541AE0;
    *(f32*)(p + 0x2bc) = lbl_80541AE0;
    *(f32*)(p + 0x2b8) = lbl_80541AE0;
    roulette->field_2A0 = -1;

    switch (roulette->field_94) {
    case 0:
    case 2:
        roulette->mPictureTimer = 10;
        *(s32*)(p + 0xb0) = 0x2100a;
        roulette->mState = ROULETTE_STATE_LYING;
        break;
    case 1:
        *(s32*)(p + 0xb0) = 0;
        if (TryPlayerPickUpActor(roulette->mOwner, roulette->field_198, 0, 0) == 1) {
            Roulette_StartSpin(p);
        } else {
            roulette->mState = 1;
        }
        break;
    case 3:
        *(s32*)(p + 0xb0) = 0;
        roulette->mChosenItem = 2;
        roulette->mShownItem = 2;
        if (TryPlayerPickUpActor(roulette->mOwner, roulette->field_198, 0, 0) == 1) {
            roulette->mState = ROULETTE_STATE_CHOSEN;
        } else {
            roulette->mState = 3;
        }
        break;
    }

    s32 room = *(s32*)(p + 4);
    u8* areaManager = (u8*)GetAreaManager();
    // Byte 0x131df + room: the room is seen from the side.
    if (*(areaManager + 0x10000 + room + 0x31df) == 1) {
        *(f32*)(p + 0x10) = *(f32*)(p + 0x10) - *(f32*)(p + 0x14);
        *(f32*)(p + 0x14) = lbl_80541AE0;
        *(f32*)(p + 0x40) = *(f32*)(p + 0x40) - *(f32*)(p + 0x44);
        *(f32*)(p + 0x44) = lbl_80541AE0;
    }
    roulette->mHidingPlace = (roulette->field_90 >> 12) & 0xf;
    if (roulette->mHidingPlace != 0) {
        *(s32*)(p + 0xb0) = 0;
        roulette->mState = ROULETTE_STATE_HIDDEN;
    }
    if (roulette->mState == ROULETTE_STATE_LYING) {
        if ((u8)((Actor*)p)->v17(*(s32*)(p + 4), (f32*)(p + 0xc)) == 1) {
            roulette->field_11C = 0;
        }
    }
}

extern "C" void** fn_80323708(void** p, short del) {
    if (p != 0) {
        *p = lbl_804AB308;
        ReleaseEmitter(*(void**)((char*)p + 0x2c4));
        ReleaseEmitter(*(void**)((char*)p + 0x2c8));
        __dt__5ActorFv(p, 0);
        if (del > 0) {
            operator delete(p);
        }
    }
    return p;
}

extern "C" void __ct__17JASGenericMemPoolFv(void*);
extern "C" void __register_global_object(void*, void (*)(void*), void*);
extern "C" void __dt__50JASMemPool_MultiThreaded_Q28JASTrack11TChannelMgrFv(void*);
extern "C" void __dt__35JASMemPool_MultiThreaded_8JASTrackFv(void*);
extern "C" void __dt__38JASMemPool_MultiThreaded_10JASChannelFv(void*);
extern "C" void __dt__29JASMemPool_15JASPoolObj3_FSAFv(void*);
extern "C" void __dt__29JASMemPool_15JASPoolObj4_FSAFv(void*);
extern "C" void __dt__22JASMemPool_9JAIStreamFv(void*);
extern "C" void __dt__27JASMemPool_13JAISoundChildFv(void*);
extern "C" void __dt__19JASMemPool_6JAISeqFv(void*);
extern "C" void __dt__18JASMemPool_5JAISeFv(void*);
extern "C" char memPool___58JASPoolAllocObject_MultiThreaded_Q28JASTrack11TChannelMgr[];
extern "C" char __init__memPool___58JASPoolAllocObject_MultiThreaded_Q28JASTrack11TChannelMgr;
extern "C" char memPool___43JASPoolAllocObject_MultiThreaded_8JASTrack[];
extern "C" char __init__memPool___43JASPoolAllocObject_MultiThreaded_8JASTrack;
extern "C" char memPool___46JASPoolAllocObject_MultiThreaded_10JASChannel[];
extern "C" char __init__memPool___46JASPoolAllocObject_MultiThreaded_10JASChannel;
extern "C" char memPool___37JASPoolAllocObject_15JASPoolObj3_FSA[];
extern "C" char __init__memPool___37JASPoolAllocObject_15JASPoolObj3_FSA;
extern "C" char memPool___37JASPoolAllocObject_15JASPoolObj4_FSA[];
extern "C" char __init__memPool___37JASPoolAllocObject_15JASPoolObj4_FSA;
extern "C" char memPool___30JASPoolAllocObject_9JAIStream[];
extern "C" char __init__memPool___30JASPoolAllocObject_9JAIStream;
extern "C" char memPool___35JASPoolAllocObject_13JAISoundChild[];
extern "C" char __init__memPool___35JASPoolAllocObject_13JAISoundChild;
extern "C" char memPool___27JASPoolAllocObject_6JAISeq[];
extern "C" char __init__memPool___27JASPoolAllocObject_6JAISeq;
extern "C" char memPool___26JASPoolAllocObject_5JAISe[];
extern "C" char __init__memPool___26JASPoolAllocObject_5JAISe;
extern "C" void fn_8032377C(void) {
    static u32 c0[3], c1[3], c2[3], c3[3], c4[3], c5[3], c6[3], c7[3], c8[3];
    if (__init__memPool___58JASPoolAllocObject_MultiThreaded_Q28JASTrack11TChannelMgr == 0) {
        __ct__17JASGenericMemPoolFv(memPool___58JASPoolAllocObject_MultiThreaded_Q28JASTrack11TChannelMgr);
        __register_global_object(memPool___58JASPoolAllocObject_MultiThreaded_Q28JASTrack11TChannelMgr, __dt__50JASMemPool_MultiThreaded_Q28JASTrack11TChannelMgrFv, c0);
        __init__memPool___58JASPoolAllocObject_MultiThreaded_Q28JASTrack11TChannelMgr = 1;
    }
    if (__init__memPool___43JASPoolAllocObject_MultiThreaded_8JASTrack == 0) {
        __ct__17JASGenericMemPoolFv(memPool___43JASPoolAllocObject_MultiThreaded_8JASTrack);
        __register_global_object(memPool___43JASPoolAllocObject_MultiThreaded_8JASTrack, __dt__35JASMemPool_MultiThreaded_8JASTrackFv, c1);
        __init__memPool___43JASPoolAllocObject_MultiThreaded_8JASTrack = 1;
    }
    if (__init__memPool___46JASPoolAllocObject_MultiThreaded_10JASChannel == 0) {
        __ct__17JASGenericMemPoolFv(memPool___46JASPoolAllocObject_MultiThreaded_10JASChannel);
        __register_global_object(memPool___46JASPoolAllocObject_MultiThreaded_10JASChannel, __dt__38JASMemPool_MultiThreaded_10JASChannelFv, c2);
        __init__memPool___46JASPoolAllocObject_MultiThreaded_10JASChannel = 1;
    }
    if (__init__memPool___37JASPoolAllocObject_15JASPoolObj3_FSA == 0) {
        __ct__17JASGenericMemPoolFv(memPool___37JASPoolAllocObject_15JASPoolObj3_FSA);
        __register_global_object(memPool___37JASPoolAllocObject_15JASPoolObj3_FSA, __dt__29JASMemPool_15JASPoolObj3_FSAFv, c3);
        __init__memPool___37JASPoolAllocObject_15JASPoolObj3_FSA = 1;
    }
    if (__init__memPool___37JASPoolAllocObject_15JASPoolObj4_FSA == 0) {
        __ct__17JASGenericMemPoolFv(memPool___37JASPoolAllocObject_15JASPoolObj4_FSA);
        __register_global_object(memPool___37JASPoolAllocObject_15JASPoolObj4_FSA, __dt__29JASMemPool_15JASPoolObj4_FSAFv, c4);
        __init__memPool___37JASPoolAllocObject_15JASPoolObj4_FSA = 1;
    }
    if (__init__memPool___30JASPoolAllocObject_9JAIStream == 0) {
        __ct__17JASGenericMemPoolFv(memPool___30JASPoolAllocObject_9JAIStream);
        __register_global_object(memPool___30JASPoolAllocObject_9JAIStream, __dt__22JASMemPool_9JAIStreamFv, c5);
        __init__memPool___30JASPoolAllocObject_9JAIStream = 1;
    }
    if (__init__memPool___35JASPoolAllocObject_13JAISoundChild == 0) {
        __ct__17JASGenericMemPoolFv(memPool___35JASPoolAllocObject_13JAISoundChild);
        __register_global_object(memPool___35JASPoolAllocObject_13JAISoundChild, __dt__27JASMemPool_13JAISoundChildFv, c6);
        __init__memPool___35JASPoolAllocObject_13JAISoundChild = 1;
    }
    if (__init__memPool___27JASPoolAllocObject_6JAISeq == 0) {
        __ct__17JASGenericMemPoolFv(memPool___27JASPoolAllocObject_6JAISeq);
        __register_global_object(memPool___27JASPoolAllocObject_6JAISeq, __dt__19JASMemPool_6JAISeqFv, c7);
        __init__memPool___27JASPoolAllocObject_6JAISeq = 1;
    }
    if (__init__memPool___26JASPoolAllocObject_5JAISe == 0) {
        __ct__17JASGenericMemPoolFv(memPool___26JASPoolAllocObject_5JAISe);
        __register_global_object(memPool___26JASPoolAllocObject_5JAISe, __dt__18JASMemPool_5JAISeFv, c8);
        __init__memPool___26JASPoolAllocObject_5JAISe = 1;
    }
}

