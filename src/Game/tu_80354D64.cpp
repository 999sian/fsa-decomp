#include "Game/RegionalOffsets.h"
#include "Game/ItemBase.h"
#include "JSystem/JMath/Inline.h"
#include "JSystem/JMath/JMath.h"
#include "JSystem/JAudio/JASFakeMatchFSA.h"
#define GAME_ACTOR_USE_SDK_VEC
#include "Game/Actor.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JGeometry/Box.h"
#undef GAME_ACTOR_USE_SDK_VEC
extern const f32 lbl_80542790;
extern const f32 lbl_80542798;
extern const f32 lbl_80542794;
extern "C" s32 fn_80239470(void*,s32,s32);
extern "C" s32 fn_80238A68(s32);
extern "C" s32 fn_8023885C(s32);
extern "C" s32 CountPlayersStandingOn(s32);
extern "C" s32 fn_80238BC4(s32);
extern "C" void fn_80238E08(s32);
extern "C" const f32 mrtaSlideStep[4][2];
extern "C" const f32 mrtaSlideVelocity[4][2];
extern const JGeometry::TVec3f lbl_80472320[];

struct MrtaResMgr {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void* getRes(u32 type, const char* name);
};


extern "C" char __vt__4MRTA[];
extern "C" void ReleaseEmitter(void* p);
extern "C" void __dt__5ActorFv(Actor*, s32);
extern "C" void* SpawnParticleEffect(u32, void*, u16, s32, f32, s32, s32, s32, s32);
extern "C" void Actor_PlaySound(void*, u32, u32);
extern "C" void detach__5ActorFv(void*);
extern "C" u16 getMapCellType(f32* pos);
extern "C" s32 v17__5ActorFiPf(void* this_, s32 room, f32* pos);
extern "C" s32 Actor_IsBlockedAtWithCooldown(void* this_, s32 a, s32 b, void* state);
extern "C" u8 Actor_ResolveTerrainCollision(Actor* a, f32* out, u32 c);
extern "C" u8 Player_CheckAreaByIndex(s32 idx, void* box, s32 a2, s32 a3, f32 f);
extern "C" void* GetPlayerPosition(s32 i);
extern "C" const Vec lbl_804722F0[];
#pragma opt_propagation off
// Whether the log can slide in a direction (ItemBaseMoveDir). It's tried out 24 units further on, and put
// back. If terrain there stops it, it still counts as free unless a player in the log's way would be pushed
// (16 units) into something solid. Leaves the log's velocity at zero.
extern "C" s32 mrtaCanSlide(Actor* this_, u8 dir) {
    f32 stepY;
    JGeometry::TVec3f savedPos;
    JGeometry::TVec3f terrainPush;
    JGeometry::TBox2f box;
    JGeometry::TVec3f playerPos;
    JGeometry::TVec3f playerOffset;
    s32 canSlide = 0;
    s32 i;
    savedPos = *(JGeometry::TVec3f*)&this_->mPos;
    this_->mVel.x = lbl_804722F0[dir].x;
    stepY = lbl_804722F0[dir].y;
    this_->mVel.y = stepY;
    this_->mVel.z = lbl_804722F0[dir].z;
    *(JGeometry::TVec3f*)&this_->mPos += *(JGeometry::TVec3f*)&this_->mVel;
    terrainPush.set(0.0f, 0.0f, 0.0f);
    if (Actor_ResolveTerrainCollision(this_, &terrainPush.x, 0)) {
        // terrain that doesn't push back against the slide is no obstacle
        switch (dir) {
        case ITEMBASE_MOVE_POS_X: if (terrainPush.x >= 0.0f) canSlide = true; break;
        case ITEMBASE_MOVE_NEG_X: if (terrainPush.x <= 0.0f) canSlide = true; break;
        case ITEMBASE_MOVE_POS_Y: if (terrainPush.y >= 0.0f) canSlide = true; break;
        case ITEMBASE_MOVE_NEG_Y: if (terrainPush.y <= 0.0f) canSlide = true; break;
        }
    } else {
        canSlide = true;
    }
    if (!(u8)canSlide) {
        box.set(*(JGeometry::TBox2f*)&this_->field_60);
        box.addPos(*(JGeometry::TVec2f*)&this_->mPos);
        canSlide = true;
        for (i = 0; i < 4; i++) {
            if (Player_CheckAreaByIndex(i, &box, this_->mRoom, 0, 0.0f)) {
                playerPos = *(JGeometry::TVec3f*)GetPlayerPosition(i);
                playerOffset.set(lbl_80472320[dir]);
                playerPos += playerOffset;
                if ((u8)this_->v17(this_->mRoom, &playerPos.x) == 1) { // solid there
                    canSlide = false;
                }
            }
        }
    }
    *(JGeometry::TVec3f*)&this_->mPos = savedPos;
    this_->mVel.x = 0.0f;
    this_->mVel.y = 0.0f;
    this_->mVel.z = 0.0f;
    return canSlide;
}

#pragma opt_propagation reset
struct MrtaPlayerRecord {
    /* 0x00 */ u8 mReleased;
    /* 0x04 */ JGeometry::TVec3f mPos;
    /* 0x10 */ s32 mPlayerState;
};

struct Mrta : public Actor {
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 mPlayerSides[4];  // side each player is standing at, -1 if none
    /* 0x244 */ s32 mSideCounts[4];   // players per side
    /* 0x254 */ s32 mCarriers[4];
    /* 0x264 */ u8 mTouching[4];
    /* 0x268 */ MrtaPlayerRecord mRecords[4];
    /* 0x2B8 */ u8 unk_0x2B8[0x2c0 - 0x2b8];
    /* 0x2C0 */ s32 mAxis;
    /* 0x2C4 */ s32 mSize;
    /* 0x2C8 */ s32 mKind;
    /* 0x2CC */ u8 mMoved;
    /* 0x2D0 */ s32 mSide;
    /* 0x2D4 */ JGeometry::TVec3f mRemaining;
    /* 0x2E0 */ void* mEmitter;

    bool isSlideDone() const { return mRemaining.isZero(); }
};

// Side the block is pulled towards (opposite of the side being touched), -1 if none.
static inline s32 mrtaPullSide(void* this_, void* box) {
    Mrta* p = (Mrta*)this_;
    s32 side;
    if (fn_80239470(box, p->field_04, p->field_198) >= 0 && fn_80238A68(p->field_198) >= 4 &&
        (side = fn_8023885C(p->field_198)) >= 0 && side < 4) {
        if (side == 0) side = 1;
        else if (side == 1) side = 0;
        else if (side == 2) side = 3;
        else if (side == 3) side = 2;
        return side;
    }
    return -1;
}

// Side the block is pushed towards, -1 if none.
static inline s32 mrtaPushSide(void* this_) {
    Mrta* p = (Mrta*)this_;
    s32 side;
    if (CountPlayersStandingOn(p->field_198) >= 4 && (side = fn_80238BC4(p->field_198)) >= 0 && side < 4) {
        return side;
    }
    return -1;
}

/* MRTA block idle update: when not mid-slide, checks whether players are
 * pulling or pushing the block (enough of them on one side), and if the
 * neighbouring cell is free starts a 16-unit slide that way with its sound
 * and dust effect. */
extern "C" void fn_80354FE8(Mrta* this_) {
    JGeometry::TVec3f saved;
    JGeometry::TVec3f offset;
    JGeometry::TBox2f box;
    u16 effect;
    s32 side;
    if (this_->mRemaining.isZero()) {
        if (this_->mMoved == 1) {
            this_->mMoved = 0;
            return;
        }
        box.set(*(JGeometry::TBox2f*)&this_->field_7C.y);
        box.addPos(*(JGeometry::TVec2f*)&this_->mPos);
        s32 pullSide = mrtaPullSide(this_, &box);
        s32 pushSide = mrtaPushSide(this_);
        if (pullSide != -1) side = pullSide;
        else if (pushSide != -1) side = pushSide;
        else return;

        saved = *(JGeometry::TVec3f*)&this_->mPos;
        offset.set(mrtaSlideStep[side][0], mrtaSlideStep[side][1], 0.0f);
        *(JGeometry::TVec3f*)&this_->mPos += offset;
        u8 hit = Actor_ResolveTerrainCollision(this_, 0, 0);
        *(JGeometry::TVec3f*)&this_->mPos = saved;
        if (hit == 1) return;
        if (!(u8)mrtaCanSlide(this_, (u8)side)) return;
        if (pullSide == -1 && pushSide != -1) fn_80238E08(this_->field_198);
        ((JGeometry::TVec3f*)&this_->mVel)->zero();
        ((JGeometry::TVec3f*)&this_->mVel)->set(mrtaSlideVelocity[side][0], mrtaSlideVelocity[side][1], 0.0f);
        Actor_PlaySound(this_, 0x30004, 0);
        this_->mRemaining.set(mrtaSlideStep[side][0], mrtaSlideStep[side][1], 0.0f);
        if (this_->mKind == 0) {
            switch (this_->mAxis) {
            case 0:
                switch (this_->mSize) {
                case 0: effect = 0x327; break;
                case 1: effect = 0x325; break;
                }
                break;
            case 1:
                switch (this_->mSize) {
                case 0: effect = 0x328; break;
                case 1: effect = 0x326; break;
                }
                break;
            }
            if (this_->mEmitter == 0) {
                this_->mEmitter = SpawnParticleEffect(this_->mRoom, &this_->mPos, effect, 0, 1.0f, -2, 0, 0, 1);
            }
        }
    }
}

#pragma opt_common_subs off
extern "C" s32 fn_8035533C(void* this_, s32 param2, f32* param3) {
    u8* p = (u8*)this_;
    if (*(s32*)(p + 0x230) == 0) {
        s32 kind = getMapCellType(param3);
        if (kind == 0x27 || kind == 3) {
            return 0;
        }
        if (kind == 4 || kind == 0x28 || kind == 0x2c) {
            if (((s32)param3[1] & 0xf) >= 8) {
                return 0;
            }
        } else if (kind == 5 || kind == 0x29 || kind == 0x2d) {
            if (((s32)param3[1] & 0xf) < 8) {
                return 0;
            }
        } else if (kind == 6 || kind == 0x2a || kind == 0x2e) {
            if (((s32)param3[0] & 0xf) >= 8) {
                return 0;
            }
        } else if (kind == 7 || kind == 0x2b || kind == 0x2f) {
            if (((s32)param3[0] & 0xf) < 8) {
                return 0;
            }
        }
        return v17__5ActorFiPf(this_, param2, param3);
    }
    return Actor_IsBlockedAtWithCooldown(this_, param2, (s32)param3, p + 0x2b8);
}

extern "C" void fn_803554B8(void* this_)
{
    u8* p = (u8*)this_;
    u16 id0;
    u16 id1;
    u16 id2;

    switch (*(s32*)(p + 0x2c0)) {
    case 0:
        switch (*(s32*)(p + 0x2c4)) {
        case 0:
            id0 = 0xa1;
            id1 = 0xa2;
            id2 = 0xa3;
            break;
        case 1:
            id0 = 0x9b;
            id1 = 0x9c;
            id2 = 0x9d;
            break;
        }
        break;
    case 1:
        switch (*(s32*)(p + 0x2c4)) {
        case 0:
            id0 = 0xa4;
            id1 = 0xa5;
            id2 = 0xa6;
            break;
        case 1:
            id0 = 0x9e;
            id1 = 0x9f;
            id2 = 0xa0;
            break;
        }
        break;
    }
    SpawnParticleEffect(*(u32*)(p + 4), p + 0xc, id0, 1, 1.0f, 0, 0, 0, 1);
    SpawnParticleEffect(*(u32*)(p + 4), p + 0xc, id1, 1, 1.0f, 0, 0, 0, 1);
    SpawnParticleEffect(*(u32*)(p + 4), p + 0xc, id2, 1, 1.0f, 0, 0, 0, 1);
    Actor_PlaySound(this_, 0x30003, 0);
    detach__5ActorFv(this_);
}

extern u8* gGameContext;
extern "C" u8 GetPlayerDrawSubLayer(s32);
extern "C" u8 GetPlayerDrawLayer(s32);
extern "C" void Actor_DrawTexture(void* this_, void* res, void* rec, s32 a, f32 x, f32 y, f32 z);
extern "C" void Actor_DrawSprite(void* this_, const char* name, s32 id, void* rec, s32 a, f32 sx, f32 sy);
/* Draws the MRTA log. Mode 0 (+0x2c8): its TIMG texture (yy_1_1maruta1.bti or maruta2.bti, by variant
   +0x2c4), turned 90 degrees when it lies the other way (+0x2c0), layered with the player carrying it,
   and drawn one unit higher. Mode 1: frame 0x445 of enemy_gc_sob.bin. */
extern "C" void Mrta_Draw(char* this_) {
          char* rodata = (char*)mrtaSlideStep;
    DrawRec rec;
    f32 mtx[3][4];
    JGeometry::TVec3f savedPos;
    const char* texName;

    switch (*(s32*)(this_ + 0x2c8)) {
    case 0:
        rec.b1d = -1;
        rec.b1c = 0;
        switch (*(s32*)(this_ + 0x2c4)) {
        case 0:
            texName = rodata + 0xa0; // "yy_1_1maruta1.bti"
            break;
        case 1:
            texName = rodata + 0xb4; // "yy_1_1maruta2.bti"
            break;
        }
        if (*(u8*)(this_ + 0xc4) == 1) {
            rec.b20 = 0;
            rec.b1d = GetPlayerDrawSubLayer(*(s32*)(this_ + 0xc8)) + 1;
            rec.b1c = GetPlayerDrawLayer(*(s32*)(this_ + 0xc8));
        }
        PSMTXIdentity(mtx);
        if (*(s32*)(this_ + 0x2c0) == 1) {
            f32 c = JMASCos(0x4000);
            f32 s = JMASSin(0x4000);
            mtx[1][1] = 1.0f;
            mtx[0][0] = c;
            mtx[0][2] = s;
            mtx[2][0] = -s;
            mtx[2][2] = c;
            mtx[0][1] = mtx[1][0] = mtx[1][2] = mtx[2][1] = 0.0f;
        }
        rec.w18 = mtx;
        savedPos = *(JGeometry::TVec3f*)(this_ + 0xc);
        *(f32*)(this_ + 0x10) += 1.0f;
        Actor_DrawTexture(this_, (*(MrtaResMgr**)(gGameContext + GAME_UI_ARCHIVE))->getRes('TIMG', texName), &rec, 7, 0.0f, -1.0f, 0.0f);
        *(JGeometry::TVec3f*)(this_ + 0xc) = savedPos;
        break;
    case 1:
        Actor_DrawSprite(this_, rodata + 0xc8, 0x445, &rec, 3, 1.0f, 1.0f); // "enemy_gc_sob.bin"
        break;
    }
}

extern "C" void* Players_RegisterArea(f32* out, s32 room, s32 handle);
extern "C" void* fn_8020D58C();
extern "C" void fn_8020D8C0(void* a, void* box, s32 room, s32 handle);
extern "C" void UpdateEmitterPosition(void* emitter, void* pos, s32 a, s32 b, s32 c);
extern "C" u8 Player_IsEnabled(s32);
extern "C" s32 Player_GetFacingByIndex(s32);
extern "C" u8 fn_8022C004(s32);
extern "C" u8 fn_8023E8F0(s32);
extern "C" u8 fn_8023188C(s32);
extern "C" u8 fn_802319B4(s32, s32);
extern "C" u8 fn_80234D94(s32);
extern "C" s32 GetPlayerFormation(s32);
extern "C" u8 TryPlayerPickUpActor(s32, s32, s32, s32);
extern "C" u8 isSamePlayerGroup(s32,s32);
extern "C" void fn_80230C6C(s32);
extern "C" void Player_AddDisplacement(s32,const JGeometry::TVec3f&);
extern "C" void* GetPlayerPos(s32);
extern "C" s32 GetPlayerRoom(s32);
extern "C" u16 getMapTileId(void*,s32);
extern "C" void* lbl_8053AC98;
extern "C" void fn_802A381C(void*,void*,s32,s32);
extern "C" u8 Actor_GetOverlappingPlayerMask(void*,s32);
extern "C" u8 HitPlayerGroup(s32,s32,void*,s32);
extern "C" u8 fn_801F2B20(void*,s32);
extern const f32 lbl_805427A8;
extern const f32 lbl_805427AC;
extern const f32 lbl_805427B0;

static inline f32 mrtaPlaneDistanceSq(const JGeometry::TVec3f& a, const JGeometry::TVec3f& b) {
    f32 x = a.x - b.x;
    f32 y = a.y - b.y;
    f32 xx = x * x;
    f32 yy = y * y;
    return xx + yy;
}

static inline u8 mrtaInside(const JGeometry::TBox2f& box, f32 x, f32 y) {
    u8 inside = 0;
    if (x >= box.i.x && y >= box.i.y && x < box.f.x && y < box.f.y) inside = 1;
    return inside;
}

#pragma opt_common_subs on
extern "C" void fn_803558A4(Mrta* this_) {
    JGeometry::TVec3f positions[4];
    JGeometry::TBox2f box;
    JGeometry::TVec3f current;
    JGeometry::TVec3f saved;
    s32 carriers;
    JGeometry::TVec3f* next;

    box.set(*(JGeometry::TBox2f*)&this_->field_7C.y);
    box.addPos(*(JGeometry::TVec2f*)&this_->mPos);
    switch (this_->mState) {
    case 0: {
        Players_RegisterArea((f32*)&box, this_->mRoom, this_->field_198);
        s32 handle = this_->field_198;
        s32 room = this_->mRoom;
        u8* map = (u8*)fn_8020D58C();
        fn_8020D8C0(map + 4 + map[0] * 0x784, &box, room, handle);
        fn_80354FE8(this_);
        if (this_->mRemaining.isZero() == false) {
            ((JGeometry::TVec3f*)&this_->mPos)->add(*(JGeometry::TVec3f*)&this_->mVel);
            this_->mRemaining.sub(*(JGeometry::TVec3f*)&this_->mVel);
            if (this_->isSlideDone() == true) {
                ((JGeometry::TVec3f*)&this_->mVel)->zero();
                u8* emitter = (u8*)this_->mEmitter;
                if (emitter) {
                    *(u32*)(emitter + 0xf4) |= 1;
                    *(s32*)(emitter + 0x24) = 1;
                    this_->mEmitter = 0;
                }
                this_->mMoved = 1;
            } else if (this_->mEmitter) {
                UpdateEmitterPosition(this_->mEmitter, &this_->mPos, 0, -2, 1);
            }
        }
        if (this_->mRemaining.isZero() == false || this_->mKind != 0) break;
        this_->mPlayerSides[0] = -1;
        this_->mPlayerSides[1] = -1;
        this_->mPlayerSides[2] = -1;
        this_->mPlayerSides[3] = -1;
        this_->mSideCounts[0] = 0;
        this_->mSideCounts[1] = 0;
        this_->mSideCounts[2] = 0;
        this_->mSideCounts[3] = 0;
        this_->mSide = -1;
        for (s32 i = 0; i < 4; i++) {
            if (Player_IsEnabled(i)) {
                f32* loc = (f32*)GetPlayerPosition(i);
                f32 x = loc[0];
                f32 y = loc[1];
                s32 side = Player_GetFacingByIndex(i);
                x += mrtaSlideStep[side][0];
                y += mrtaSlideStep[side][1];
                this_->mTouching[i] = fn_8022C004(i);
                if (this_->mTouching[i] == 1 && fn_8023E8F0(i) == 1 && fn_8023188C(i) == 1 &&
                    fn_802319B4(i, 17) == 1 && !fn_80234D94(i) && (u8)mrtaInside(box, x, y) == 1) {
                    this_->mPlayerSides[i] = side;
                    this_->mSideCounts[this_->mPlayerSides[i]]++;
                } else {
                    this_->mTouching[i] = 0;
                }
                if (this_->mTouching[i] == 1 && this_->mSide == -1) {
                    if (this_->mAxis == 0) {
                        if (this_->mPlayerSides[i] == 0 || this_->mPlayerSides[i] == 1) break;
                    } else {
                        if (this_->mPlayerSides[i] == 2 || this_->mPlayerSides[i] == 3) break;
                    }
                    if (this_->mSideCounts[this_->mPlayerSides[i]] >= 4) {
                        this_->mSide = this_->mPlayerSides[i];
                    }
                }
            }
        }
        if (this_->mSide == -1) break;
        carriers = 0;
        if (this_->mSideCounts[this_->mSide] >= 4) {
            for (s32 i = 0; i < 4; i++) {
                if (this_->mPlayerSides[i] == this_->mSide && !fn_8023E8F0(i)) {
                    this_->mPlayerSides[i] = -1;
                    this_->mSideCounts[this_->mSide]--;
                }
            }
        }
        if (this_->mSideCounts[this_->mSide] >= 4) {
            for (s32 i = 0; i < 4; i++) {
                this_->mRecords[i].mPos = *(JGeometry::TVec3f*)GetPlayerPosition(i);
                this_->mRecords[i].mPlayerState = GetPlayerFormation(i);
                if (this_->mPlayerSides[i] == this_->mSide && carriers < 4) {
                    if (TryPlayerPickUpActor(i, this_->field_198, 1, 0)) {
                        this_->mCarriers[carriers] = i;
                        carriers++;
                        if (carriers >= 4) {
                            if (this_->v13() > 0) this_->v10(255, 1);
                            this_->mState = 1;
                            this_->field_B8 = 0;
                        }
                    }
                } else {
                    this_->mPlayerSides[i] = -1;
                }
            }
        }
        if (this_->mState == 1) {
            for (s32 i = 0; i < 4; i++) {
                if (isSamePlayerGroup(this_->mCarriers[0], i) == 1 || isSamePlayerGroup(this_->mCarriers[1], i) == 1) {
                    this_->mRecords[i].mReleased = 0;
                }
            }
        }
        break;
    }
    case 1:
        if (this_->field_C4) {
            next = positions;
            for (s32 i = 0; i < 4; i++) {
                if (this_->mPlayerSides[i] == this_->mSide && this_->mRecords[i].mReleased == 0 &&
                    this_->mRecords[i].mPlayerState != GetPlayerFormation(i)) {
                    fn_80230C6C(i);
                    return;
                }
                current = *(JGeometry::TVec3f*)GetPlayerPosition(i);
                saved = this_->mRecords[i].mPos;
                if (!this_->mRecords[i].mReleased) {
                    if (JGeometry::TUtilf::sqrt(mrtaPlaneDistanceSq(current, saved)) > 2.0f) {
                        Player_AddDisplacement(i, saved - current);
                    }
                }
                if (this_->mPlayerSides[i] == this_->mSide) {
                    *next++ = *(JGeometry::TVec3f*)GetPlayerPos(i);
                }
            }
            for (s32 i = 1; i < 4; i++) {
                positions[0] += positions[i];
            }
            positions[0] *= 0.25f;
            if (positions[0].z > 0.0f) {
                ((JGeometry::TVec3f*)&this_->mPos)->set(positions[0]);
                this_->mRoom = GetPlayerRoom(this_->field_C8);
            }
        } else {
            this_->mVel.z += -0.15f;
            ((JGeometry::TVec3f*)&this_->mPos)->add(*(JGeometry::TVec3f*)&this_->mVel);
            if (this_->mPos.z < 0.0f || Actor_ResolveTerrainCollision(this_, 0, 0)) {
                if (this_->mPos.z < 0.0f) {
                    if (getMapTileId(&this_->mPos, this_->mRoom) == 0x90) {
                        fn_802A381C(lbl_8053AC98, &this_->mPos, this_->mRoom, 0x91);
                    } else if (getMapTileId(&this_->mPos, this_->mRoom) == 0x91) {
                        fn_802A381C(lbl_8053AC98, &this_->mPos, this_->mRoom, 0x92);
                    }
                }
                this_->mState = 2;
            } else {
                s32 mask = Actor_GetOverlappingPlayerMask(this_, -1);
                u8 hit = 0;
                if (mask > 0) {
                    for (s32 i = 0; i < 4; i++) {
                        if (this_->mPlayerSides[i] != this_->mSide && (s32)(mask & (1 << i)) > 0 &&
                            !isSamePlayerGroup(this_->mCarriers[0], i) && !isSamePlayerGroup(this_->mCarriers[1], i)) {
                            HitPlayerGroup(i, 0, &this_->mPos, 5);
                            hit = 1;
                        }
                    }
                }
                if (hit == 1 || fn_801F2B20(this_, 0)) this_->mState = 2;
            }
        }
        break;
    case 2:
        this_->v07();
        break;
    }
}
#pragma opt_common_subs off
// MRTA init: decodes the spawn parameter (bit 0: vertical, bit 4: long, bit 8: small square block),
// sets the hit boxes for that shape, and resets the four per-player slots and the slide state.
extern "C" void Mrta_Init(void* this_) {
    u8* p = (u8*)this_;
    *(s32*)(p + 0x2c0) = *(u32*)(p + 0x90) & 1;        // vertical
    *(s32*)(p + 0x2c4) = (*(u32*)(p + 0x90) >> 4) & 1; // long
    *(s32*)(p + 0x2c8) = (*(u32*)(p + 0x90) >> 8) & 1; // small block
    *(s32*)(p + 0x1a4) = 2;
    switch (*(s32*)(p + 0x2c8)) {
    case 0:
        switch (*(s32*)(p + 0x2c0)) {
        case 0: // horizontal
            switch (*(s32*)(p + 0x2c4)) {
            case 0:
                *(f32*)(p + 0x60) = -46.0f;
                *(f32*)(p + 0x64) = -7.0f;
                *(f32*)(p + 0x68) = 46.0f;
                *(f32*)(p + 0x6c) = 7.0f;
                *(f32*)(p + 0x80) = -47.0f;
                *(f32*)(p + 0x84) = -7.0f;
                *(f32*)(p + 0x88) = 47.0f;
                *(f32*)(p + 0x8c) = 7.0f;
                break;
            case 1:
                *(f32*)(p + 0x60) = -46.0f;
                *(f32*)(p + 0x64) = -14.0f;
                *(f32*)(p + 0x68) = 46.0f;
                *(f32*)(p + 0x6c) = 14.0f;
                *(f32*)(p + 0x80) = -47.0f;
                *(f32*)(p + 0x84) = -15.0f;
                *(f32*)(p + 0x88) = 47.0f;
                *(f32*)(p + 0x8c) = 15.0f;
                break;
            }
            break;
        case 1: // vertical
            switch (*(s32*)(p + 0x2c4)) {
            case 0:
                *(f32*)(p + 0x60) = -7.0f;
                *(f32*)(p + 0x64) = -46.0f;
                *(f32*)(p + 0x68) = 7.0f;
                *(f32*)(p + 0x6c) = 46.0f;
                *(f32*)(p + 0x80) = -7.0f;
                *(f32*)(p + 0x84) = -47.0f;
                *(f32*)(p + 0x88) = 7.0f;
                *(f32*)(p + 0x8c) = 47.0f;
                break;
            case 1:
                *(f32*)(p + 0x60) = -14.0f;
                *(f32*)(p + 0x64) = -46.0f;
                *(f32*)(p + 0x68) = 14.0f;
                *(f32*)(p + 0x6c) = 46.0f;
                *(f32*)(p + 0x80) = -15.0f;
                *(f32*)(p + 0x84) = -47.0f;
                *(f32*)(p + 0x88) = 15.0f;
                *(f32*)(p + 0x8c) = 47.0f;
                break;
            }
            break;
        }
        break;
    case 1:
        *(f32*)(p + 0x60) = -15.0f;
        *(f32*)(p + 0x64) = -23.0f;
        *(f32*)(p + 0x68) = 15.0f;
        *(f32*)(p + 0x6c) = 7.0f;
        *(f32*)(p + 0x80) = -15.0f;
        *(f32*)(p + 0x84) = -23.0f;
        *(f32*)(p + 0x88) = 15.0f;
        *(f32*)(p + 0x8c) = 7.0f;
        *(f32*)(p + 0x70) = -15.0f;
        *(f32*)(p + 0x74) = -23.0f;
        *(f32*)(p + 0x78) = 15.0f;
        *(f32*)(p + 0x7c) = 7.0f;
        break;
    }
    // Per-player slots 0..3.
    *(s32*)(p + 0x234) = -1;
    *(u8*)(p + 0x264) = 0;
    *(u8*)(p + 0x268) = 1;
    *(f32*)(p + 0x274) = 0.0f;
    *(f32*)(p + 0x270) = 0.0f;
    *(f32*)(p + 0x26c) = 0.0f;
    *(s32*)(p + 0x278) = 0;
    *(s32*)(p + 0x238) = -1;
    *(u8*)(p + 0x265) = 0;
    *(u8*)(p + 0x27c) = 1;
    *(f32*)(p + 0x288) = 0.0f;
    *(f32*)(p + 0x284) = 0.0f;
    *(f32*)(p + 0x280) = 0.0f;
    *(s32*)(p + 0x28c) = 0;
    *(s32*)(p + 0x23c) = -1;
    *(u8*)(p + 0x266) = 0;
    *(u8*)(p + 0x290) = 1;
    *(f32*)(p + 0x29c) = 0.0f;
    *(f32*)(p + 0x298) = 0.0f;
    *(f32*)(p + 0x294) = 0.0f;
    *(s32*)(p + 0x2a0) = 0;
    *(s32*)(p + 0x240) = -1;
    *(u8*)(p + 0x267) = 0;
    *(u8*)(p + 0x2a4) = 1;
    *(f32*)(p + 0x2b0) = 0.0f;
    *(f32*)(p + 0x2ac) = 0.0f;
    *(f32*)(p + 0x2a8) = 0.0f;
    *(s32*)(p + 0x2b4) = 0;
    *(s32*)(p + 0x254) = -1;
    *(s32*)(p + 0x258) = -1;
    *(s32*)(p + 0x25c) = -1;
    *(s32*)(p + 0x260) = -1;
    *(s32*)(p + 0x244) = 0;
    *(s32*)(p + 0x248) = 0;
    *(s32*)(p + 0x24c) = 0;
    *(s32*)(p + 0x250) = 0;
    *(s32*)(p + 0xb8) = 2;
    // Slide state.
    *(s32*)(p + 0x230) = 0;
    *(s32*)(p + 0x2b8) = 0;
    *(s32*)(p + 0x2bc) = 0;
    *(s32*)(p + 0x2d0) = -1;
    *(f32*)(p + 0x2dc) = 0.0f;
    *(f32*)(p + 0x2d8) = 0.0f;
    *(f32*)(p + 0x2d4) = 0.0f;
    *(u8*)(p + 0x2cc) = 0;
    *(s32*)(p + 0x2e0) = 0;
}

extern "C" Actor* fn_80356514(Actor* p, s16 n) {
    if (p != 0) {
        *(void**)p = __vt__4MRTA;
        void* emitter = *(void**)((char*)p + 0x2e0);
        if (emitter != 0) ReleaseEmitter(emitter);
        __dt__5ActorFv(p, 0);
        s32 v = n;
        if (v > 0) operator delete(p);
    }
    return p;
}
