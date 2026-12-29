#include "JSystem/JGeometry/Vec.h"
#include "Game/SinitPoolChain.h"

typedef JGeometry::TVec3<f32> YasiVec;

// Carryable/throwable object actor (sprites from enemy_both2_sob.bin); same layout as YASI.
struct ThrowableActor {
    /* 0x000 */ void* mVtable;
    /* 0x004 */ s32 mRoomId;
    /* 0x008 */ u32 mField08;
    /* 0x00C */ YasiVec mPos;
    /* 0x018 */ u8 _pad18[0x3C - 0x18];
    /* 0x03C */ YasiVec mVel;
    /* 0x048 */ u8 _pad48[0xC4 - 0x48];
    /* 0x0C4 */ u8 mIsCarried;
    /* 0x0C5 */ u8 _padC5[3];
    /* 0x0C8 */ s32 mCarrierPlayer;
    /* 0x0CC */ u8 _padCC[0x114 - 0xCC];
    /* 0x114 */ s32 mHitType;
    /* 0x118 */ u8 _pad118[0x234 - 0x118];
    /* 0x234 */ u8 mDrawAlpha;
    /* 0x235 */ u8 mLandedSideView; // side-view room: height folded into y once
};

struct YasiDrawKey {
    s32 a, b;
    YasiDrawKey() { a = -1; b = -1; }
};
struct YasiDrawParam {
    u8 map[16];
    YasiDrawKey key;
    s32 c;
    u8 palette;
    u8 color;
    u8 f1e, f1f, f20, f21, f22, f23, f24, f25, f26;
    s32 blend;
    u8 f2c, f2d, f2e;
    s32 g;
    s32 h;
    s32 i;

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
extern const char lbl_8046E058[];
extern "C" s32 GetPlayerDrawSubLayer(s32 holder);
extern "C" s32 GetPlayerDrawLayer(s32 holder);
extern "C" s32 Actor_DrawSobSprite(void* p, const char* name, s32 id, void* param, s32 a, s32 b, s32 c, f32 f1, f32 f2);
extern "C" const f32 lbl_80540EAC;
extern "C" const f32 lbl_80540EA8;
extern "C" void* GetActorPool(void);
extern "C" s32 Actor_CreateByID(void*, u32, u32, void*, u32, s32, s32);
extern "C" u16 getMapCellType(void* pos, s32 room);
extern "C" void SpawnParticleEffect(u32, void*, f32, s32, s32, s32, s32, s32, s32);
extern "C" void Actor_PlaySound(void*, u32, s32);
extern "C" u8 fn_802DE9A0(void);
extern "C" u8 fn_802DEB58(void);

struct Vtable802D0B84 {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual void m6();
    virtual void m7();
};

extern "C" s32 Actor_IsBlockedAtWithCooldown(void* this_, u32 param2, u32 param3, void* statePtr);
extern "C" char lbl_804A93D0[];
extern "C" void __dt__5ActorFv(void* p, int flags);
extern "C" void __dl__FPv(void* p);
extern "C" const f32 lbl_80540EB8;
extern "C" const f32 lbl_80540EBC;
extern "C" const f32 lbl_80540EC0;
extern "C" const f32 lbl_80540EC4;
extern "C" const f32 lbl_80540EB0;
extern "C" const f32 lbl_80540EB4;
extern char* gGameContext;
extern void* lbl_8053AC98;
struct YasiVT {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void breakUp();
};
extern "C" YasiVec* GetPlayerPos(s32 holder);
extern "C" s32 GetPlayerRoom(s32 holder);
extern "C" u8 GetPlayerDrawAlpha(s32 holder);
extern "C" char* GetAreaManager(void);
extern "C" u8 Actor_ResolveTerrainCollision(void* this_, s32 a, s32 b);
extern "C" u16 getMapTileId(YasiVec* pos, u32 room);
extern "C" void fn_802A381C(void* mgr, YasiVec* pos, u32 room, s32 id);
extern "C" u8 Actor_HitOverlappingPlayers(void* this_, s32 a, s32 holder, s32 b);
extern "C" u8 fn_801F2B20(void* this_, s32 a);
extern "C" void* fn_802D0B24(void* p, s16 flags) {
    if (p != 0) {
        *(void**)p = lbl_804A93D0;
        __dt__5ActorFv(p, 0);
        if (flags > 0) {
            __dl__FPv(p);
        }
    }
    return p;
}

extern "C" void fn_802D0B84(Vtable802D0B84* p) {
    p->m7();
}

extern "C" s32 fn_802D0BB0(void* this_, u32 param2, u32 param3) {
    return Actor_IsBlockedAtWithCooldown(this_, param2, param3, (u32*)((char*)this_ + 0x230));
}

// Breaks a thrown object where it lands and deactivates it. Over water it splashes, over a pit it sinks
// (with effects of their own in the stages fn_802DE9A0 and fn_802DEB58 test for), elsewhere it shatters.
// On a GBA screen it also leaves a puff of smoke.
extern "C" void Throwable_Break(char* actor) {
    enum { ROOM = 0x4, POSITION = 0xc, ACTIVE = 0x11c, FIRST_GBA_ROOM = 8 };
    enum { CELL_DEEP_WATER = 0xd, CELL_PIT = 0xe, CELL_SHALLOW_WATER = 0x39 };
    enum {
        EFFECT_SHATTER_A = 0x8c,
        EFFECT_SHATTER_B = 0x8d,
        EFFECT_PIT_A_SPLASH = 0x2a9,
        EFFECT_PIT_A_RIPPLE = 0x2aa,
        EFFECT_WATER_SPLASH = 0x3d0,
        EFFECT_PIT_B_SPLASH = 0x45e,
        EFFECT_PIT_B_RIPPLE = 0x45f
    };
    enum {
        SOUND_SHATTER = 0x30003,
        SOUND_WATER_SPLASH = 0x30022,
        SOUND_PIT_B_SPLASH = 0x5003f,
        SOUND_PIT_A_SPLASH = 0x5005f
    };

    YasiVec smokePos(*(YasiVec*)(actor + POSITION));
    smokePos.z = lbl_80540EA8;
    s32 room = *(s32*)(actor + ROOM);
    if (room >= FIRST_GBA_ROOM) {
        Actor_CreateByID(GetActorPool(), 'KMRI', room, &smokePos, 0, -1, -1);
    }
    if (getMapCellType((YasiVec*)(actor + POSITION), *(u32*)(actor + ROOM)) == CELL_DEEP_WATER || getMapCellType((YasiVec*)(actor + POSITION), *(u32*)(actor + ROOM)) == CELL_SHALLOW_WATER) {
        SpawnParticleEffect(*(u32*)(actor + ROOM), (YasiVec*)(actor + POSITION), lbl_80540EAC, EFFECT_WATER_SPLASH, 0, 1, 0, 0, 1);
        Actor_PlaySound(actor, SOUND_WATER_SPLASH, 0);
    } else if (getMapCellType((YasiVec*)(actor + POSITION), *(u32*)(actor + ROOM)) == CELL_PIT) {
        if (fn_802DE9A0()) {
            SpawnParticleEffect(*(u32*)(actor + ROOM), (YasiVec*)(actor + POSITION), lbl_80540EAC, EFFECT_PIT_A_SPLASH, -1, 1, 0, 0, 1);
            SpawnParticleEffect(*(u32*)(actor + ROOM), (YasiVec*)(actor + POSITION), lbl_80540EAC, EFFECT_PIT_A_RIPPLE, 0, 0, 0, 0, 1);
            Actor_PlaySound(actor, SOUND_PIT_A_SPLASH, 0);
        } else if (fn_802DEB58()) {
            SpawnParticleEffect(*(u32*)(actor + ROOM), (YasiVec*)(actor + POSITION), lbl_80540EAC, EFFECT_PIT_B_SPLASH, -1, 1, 0, 0, 1);
            SpawnParticleEffect(*(u32*)(actor + ROOM), (YasiVec*)(actor + POSITION), lbl_80540EAC, EFFECT_PIT_B_RIPPLE, 0, 0, 0, 0, 1);
            Actor_PlaySound(actor, SOUND_PIT_B_SPLASH, 0);
        }
    } else {
        SpawnParticleEffect(*(u32*)(actor + ROOM), (YasiVec*)(actor + POSITION), lbl_80540EAC, EFFECT_SHATTER_A, 1, 0, 0, 0, 1);
        SpawnParticleEffect(*(u32*)(actor + ROOM), (YasiVec*)(actor + POSITION), lbl_80540EAC, EFFECT_SHATTER_B, 1, 0, 0, 0, 1);
        Actor_PlaySound(actor, SOUND_SHATTER, 0);
    }
    *(u8*)(actor + ACTIVE) = 0;
}

extern "C" void fn_802D0E28(char* p) {
    s32 flag = 7;
    YasiDrawParam param;
    ((u8*)&param.key.a)[3] = *(u8*)(p + 0x234);
    if (*(u8*)(p + 0xc4) != 0) {
        param.f20 = 0;
        flag = -1;
        param.color = GetPlayerDrawSubLayer(*(s32*)(p + 0xc8)) + 1;
        param.palette = GetPlayerDrawLayer(*(s32*)(p + 0xc8));
    }
    Actor_DrawSobSprite(p, lbl_8046E058, 0x29, &param, flag, 0, 1, lbl_80540EAC, lbl_80540EAC);
}

// Update: follow the carrying player, otherwise fly under gravity (along y in side-view rooms)
// and break up on landing or on hitting something.
extern "C" void Throwable_Update(ThrowableActor* p) {
    p->mDrawAlpha = 0xff;
    if (p->mIsCarried != 0) {
        YasiVec* playerPos = GetPlayerPos(p->mCarrierPlayer);
        YasiVec* pos = &p->mPos;
        pos->x = playerPos->x;
        pos->y = playerPos->y;
        pos->z = playerPos->z;
        p->mRoomId = GetPlayerRoom(p->mCarrierPlayer);
        p->mDrawAlpha = GetPlayerDrawAlpha(p->mCarrierPlayer);
        return;
    }
    s32 room = p->mRoomId;
    // Byte 0x131df + room: the room is seen from the side.
    char* roomFlags = (char*)((u32)GetAreaManager() + 0x10000) + room;
    if (*(u8*)(roomFlags + 0x31df) == 0) {
        p->mVel.z += lbl_80540EB0;
        p->mPos += p->mVel;
        s32 hit = p->mHitType;
        if (*(u8*)(gGameContext + 0x7f) != 0) {
            hit = 0;
        }
        if (p->mPos.z < lbl_80540EA8 || Actor_ResolveTerrainCollision(p, 0, 0)) {
            if (p->mPos.z < lbl_80540EA8) {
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
    } else {
        if (p->mLandedSideView == 0) {
            p->mPos.y = p->mPos.y - p->mPos.z;
            p->mPos.z = lbl_80540EA8;
            p->mVel.z = lbl_80540EA8;
            p->mLandedSideView = 1;
        }
        p->mVel.y += lbl_80540EB4;
        p->mPos += p->mVel;
        s32 hit = p->mHitType;
        if (*(u8*)(gGameContext + 0x7f) != 0) {
            hit = 0;
        }
        if (Actor_ResolveTerrainCollision(p, 0, 0)) {
            ((YasiVT*)p)->breakUp();
        } else if (Actor_HitOverlappingPlayers(p, hit, p->mCarrierPlayer, 4) || fn_801F2B20(p, 0)) {
            ((YasiVT*)p)->breakUp();
        }
    }
}

extern "C" void fn_802D1270(char* p) {
    *(f32*)(p + 0x60) = lbl_80540EB8;
    *(f32*)(p + 0x64) = lbl_80540EB8;
    *(f32*)(p + 0x68) = lbl_80540EBC;
    *(f32*)(p + 0x6c) = lbl_80540EBC;
    *(f32*)(p + 0x80) = lbl_80540EC0;
    *(f32*)(p + 0x84) = lbl_80540EC0;
    *(f32*)(p + 0x88) = lbl_80540EC4;
    *(f32*)(p + 0x8c) = lbl_80540EC4;
    *(s32*)(p + 0x230) = 0;
    *(u8*)(p + 0x234) = 0xff;
    *(u8*)(p + 0x235) = 0;
}



