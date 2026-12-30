// TU 0x802df458-0x802dfce8 — Actor 'YASI' (Carryable / Breakable Pot/Jar Object).
#include "Game/esd/types.h"

extern "C" void __dt__5ActorFv(void* this_, int flag);
extern void* lbl_804A9968[];

#undef ALIGN_NEXT
#undef ALIGN_PREV
#undef ARRAY_SIZE
#undef ASM
#undef ATTRIBUTE_ALIGN
#undef IS_ALIGNED
#undef IS_NOT_ALIGNED
#undef MACROS_H
#undef MAX
#undef MIN
#undef NULL
#define NULL 0
#ifndef unknown
#define unknown jsys_unknown
#endif
#include "Game/Yasi.h"

extern "C" void* fn_802DF458(YasiActor* this_, s16 freeFlag) {
    if (this_ != 0) {
        this_->mVtable = lbl_804A9968;
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            operator delete(this_);
        }
    }
    return this_;
}

struct ActorSlot9 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void slot9();
};

extern "C" void fn_802DF4B8(void* this_) {
    ((ActorSlot9*)this_)->slot9();
}

extern "C" s32 Actor_IsBlockedAtWithCooldown(void* this_, u32 param2, u32 param3, void* statePtr);

extern "C" s32 Yasi_CanBeActiveHere(YasiActor* this_, u32 param2, u32 param3) {
    return Actor_IsBlockedAtWithCooldown(this_, param2, param3, &this_->mState);
}

extern const f32 sYasiGroundZ;
extern const f32 sYasiUnitScale;
extern const f32 lbl_80541170;
extern "C" void* GetActorPool();
extern "C" s32 Actor_CreateByID(void* base, u32 fourCC, u32 owner, void* posPtr, u32 param, s32 p6, s32 p7);
extern "C" u16 getMapCellType(YasiVec* pos, u32 room);
extern "C" void SpawnParticleEffect(u32 room, YasiVec* pos, f32 scale, s32 id, s32 a, s32 b, s32 c, s32 d, s32 e);
extern "C" void Actor_PlaySound(void* this_, s32 p1, s32 p2);
extern "C" u8 fn_802DE9A0();
extern "C" u8 fn_802DEB58();

// Play terrain-specific break effects and deactivate the actor.
extern "C" void Yasi_Break(YasiActor* actor) {
    if (actor->mRoomId >= YASI_FIRST_GBA_ROOM) {
        YasiVec smokePos(actor->mPos);
        smokePos.z = sYasiGroundZ;
        Actor_CreateByID(GetActorPool(), YASI_SMOKE_ACTOR_ID, actor->mRoomId, &smokePos, 0, -1, -1);
    }
    if (getMapCellType(&actor->mPos, actor->mRoomId) == YASI_CELL_DEEP_WATER ||
        getMapCellType(&actor->mPos, actor->mRoomId) == YASI_CELL_SHALLOW_WATER) {
        SpawnParticleEffect(actor->mRoomId, &actor->mPos, sYasiUnitScale, YASI_EFFECT_WATER_SPLASH, 0, 1, 0, 0, 1);
        Actor_PlaySound(actor, YASI_SOUND_WATER_SPLASH, 0);
    } else if (getMapCellType(&actor->mPos, actor->mRoomId) == YASI_CELL_PIT) {
        if (fn_802DE9A0()) {
            SpawnParticleEffect(actor->mRoomId, &actor->mPos, sYasiUnitScale, YASI_EFFECT_PIT_A_SPLASH, -1, 1, 0, 0, 1);
            SpawnParticleEffect(actor->mRoomId, &actor->mPos, sYasiUnitScale, YASI_EFFECT_PIT_A_RIPPLE, 0, 0, 0, 0, 1);
            Actor_PlaySound(actor, YASI_SOUND_PIT_A_SPLASH, 0);
        } else if (fn_802DEB58()) {
            SpawnParticleEffect(actor->mRoomId, &actor->mPos, sYasiUnitScale, YASI_EFFECT_PIT_B_SPLASH, -1, 1, 0, 0, 1);
            SpawnParticleEffect(actor->mRoomId, &actor->mPos, sYasiUnitScale, YASI_EFFECT_PIT_B_RIPPLE, 0, 0, 0, 0, 1);
            Actor_PlaySound(actor, YASI_SOUND_PIT_B_SPLASH, 0);
        }
    } else {
        SpawnParticleEffect(actor->mRoomId, &actor->mPos, sYasiUnitScale, YASI_EFFECT_SHATTER_A, 1, 0, 0, 0, 1);
        SpawnParticleEffect(actor->mRoomId, &actor->mPos, sYasiUnitScale, YASI_EFFECT_SHATTER_B, 1, 0, 0, 0, 1);
        Actor_PlaySound(actor, YASI_SOUND_BREAK, 0);
    }
    actor->mActiveFlag = 0;
}

struct YasiDrawKey {
    s32 a, b;
    YasiDrawKey() { a = -1; b = -1; }
};
struct YasiDrawParam {
    u8 map[16];      // 0x00
    YasiDrawKey key; // 0x10
    s32 c;           // 0x18
    u8 palette;      // 0x1c
    u8 color;        // 0x1d
    u8 f1e, f1f, f20, f21, f22, f23, f24, f25, f26;
    s32 blend;       // 0x28
    u8 f2c, f2d, f2e;
    s32 g;           // 0x30
    s32 h;           // 0x34
    s32 i;           // 0x38

    YasiDrawParam() {
        for (u8 n = 0; n < 16; n++) {
            map[n] = n;
        }
        key.a = -1;
        key.b = 0;
        c = 0;
        palette = 0;
        color = 0;
        f1e = 0;
        f1f = 1;
        f20 = 1;
        f21 = 0;
        f22 = 0;
        f23 = 0;
        f24 = 0;
        f25 = 0;
        f26 = 1;
        blend = 3;
        f2c = 1;
        f2d = 0;
        f2e = 0;
        g = -1;
        h = 0;
        i = 2;
    }
};
extern const char lbl_8046E998[];
extern "C" s32 GetPlayerDrawSubLayer(s32 holder);
extern "C" u8 GetPlayerDrawLayer(s32 holder);
extern "C" void Actor_DrawSobSprite(void* this_, const char* name, s32 id, YasiDrawParam* param, s32 a, s32 b, s32 c, f32 s0, f32 s1);

// YASI draw (vtable slot 6)
extern "C" void fn_802DF754(YasiActor* p) {
    YasiDrawParam param;
    ((u8*)&param.key.a)[3] = p->mDrawAlpha;
    if (p->mIsCarried != 0) {
        param.f20 = 0;
        param.color = GetPlayerDrawSubLayer(p->mCarrierPlayer) + 1;
        param.palette = GetPlayerDrawLayer(p->mCarrierPlayer);
    }
    Actor_DrawSobSprite(p, lbl_8046E998, 0x1ae, &param, 7, 0, 1, sYasiUnitScale, sYasiUnitScale);
}

struct YasiVT {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void breakUp();
};
extern char* gGameContext;
extern void* lbl_8053AC98;
extern "C" YasiVec* GetPlayerPos(s32 holder);
extern "C" s32 GetPlayerRoom(s32 holder);
extern "C" u8 GetPlayerDrawAlpha(s32 holder);
extern "C" u8 Actor_ResolveTerrainCollision(void* this_, s32 a, s32 b);
extern "C" u16 getMapTileId(YasiVec* pos, u32 room);
extern "C" void fn_802A381C(void* mgr, YasiVec* pos, u32 room, s32 id);
extern "C" u8 Actor_HitOverlappingPlayers(void* this_, s32 a, s32 holder, s32 b);
extern "C" u8 fn_801F2B20(void* this_, s32 a);

// YASI update (vtable slot 3)
extern "C" void fn_802DF8C8(YasiActor* p) {
    p->mDrawAlpha = 0xff;
    if (p->mIsCarried != 0) {
        YasiVec* h = GetPlayerPos(p->mCarrierPlayer);
        p->mPos.x = h->x;
        p->mPos.y = h->y;
        p->mPos.z = h->z;
        p->mRoomId = GetPlayerRoom(p->mCarrierPlayer);
        p->mDrawAlpha = GetPlayerDrawAlpha(p->mCarrierPlayer);
        return;
    }
    p->mVel.z += lbl_80541170;
    p->mPos += p->mVel;
    s32 hit = p->mHitType;
    if (*(u8*)(gGameContext + 0x7f) != 0) {
        hit = 0;
    }
    if (p->mPos.z < sYasiGroundZ || Actor_ResolveTerrainCollision(p, 0, 0)) {
        if (p->mPos.z < sYasiGroundZ) {
            if (getMapTileId(&p->mPos, p->mRoomId) == 0x90) {
                fn_802A381C(lbl_8053AC98, &p->mPos, p->mRoomId, 0x91);
            } else if (getMapTileId(&p->mPos, p->mRoomId) == 0x91) {
                fn_802A381C(lbl_8053AC98, &p->mPos, p->mRoomId, 0x92);
            }
        }
        ((YasiVT*)p)->breakUp();
    } else if (Actor_HitOverlappingPlayers(p, hit, p->mCarrierPlayer, 4) || fn_801F2B20(p, 0)) {
        ((YasiVT*)p)->breakUp();
    }
}

extern const f32 lbl_80541174;
extern const f32 lbl_80541178;
extern const f32 lbl_8054117C;
extern const f32 lbl_80541180;

// YASI init (vtable slot 1)
extern "C" void fn_802DFA80(YasiActor* p) {
    p->mBounds60[0] = lbl_80541174;
    p->mBounds60[1] = lbl_80541174;
    p->mBounds60[2] = lbl_80541178;
    p->mBounds60[3] = lbl_80541178;
    p->mBounds80[0] = lbl_8054117C;
    p->mBounds80[1] = lbl_8054117C;
    p->mBounds80[2] = lbl_80541180;
    p->mBounds80[3] = lbl_80541180;
    p->mState = 0;
    p->mDrawAlpha = 0xff;
}

#undef ALIGN_NEXT
#undef ALIGN_PREV
#undef ARRAY_SIZE
#undef ASM
#undef ATTRIBUTE_ALIGN
#undef IS_ALIGNED
#undef IS_NOT_ALIGNED
#undef MACROS_H
#undef MAX
#undef MIN
#undef NULL
#define NULL 0
#define unknown jsys_unknown
#include "JSystem/JAudio/JASFakeMatchFSA.h"
