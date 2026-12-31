// Game TU 801B0A00-801B27DC (ZLD3). Function bodies adapted from EverydaySimpleDev/FSA-Decomp (CC0).
// Only functions that re-verify byte-exact are included; the rest remain asm.
#include "types.h"
#include "JSystem/JGeometry/Vec.h"

extern "C" s32 lbl_804A35A0[3];
extern "C" void ReleaseEmitter(void* handle);
extern "C" void __dt__5ActorFv(void* this_, int how);
extern "C" void __dl__FPv(void* this_);
extern "C" void* GetAreaManager(void);
extern "C" void fn_802D7440(void* unused, u8 flag);
extern void* __vt__4ZLD3[];

extern "C" void Actor_DrawSprite(void* this_, const char* name, s32 idx, s32 a, s32 b, f32 x, f32 y);
extern const char lbl_804690C8[];

// ZLD3 draw
extern "C" void fn_801B0A00(u8* this_) {
    s32 id = 0x9B;
    if (*(s32*)(this_ + 0x90) == 0) {
        if (*(s32*)(this_ + 0x250) == 2 || *(s32*)(this_ + 0x250) == 3) {
            id = 0x274;
        }
        Actor_DrawSprite(this_, lbl_804690C8, id + *(s32*)(this_ + 0x24C), 0, 7, 1.0f, 1.0f);
    }
}

struct ZLD3_Vec;
extern "C" u8 Player_IsEnabled(s32 player);
extern "C" s32 GetPlayerRoom(s32 player);
extern "C" ZLD3_Vec* GetPlayerPosition(s32 player);
extern "C" void SetPlayerPoseAtPosition(s32 i, void* p, s32 a, s32 b, s32 c, s32 d, s32 e);
extern "C" void ApproachClamped(f32* p, f32 a, f32 b, f32 c);
extern "C" void fn_80230BF4(s32 player, s32 a);
extern "C" void fn_801B2000(u8* this_, s32 mode, f32 depth);
extern "C" void fn_801B2138(void* thisObj, s32 param);
extern char* gSoundMgr;
extern "C" void setRoomSwitch(void* mgr, s32 a, s32 b, s32 c);
extern "C" void* getInstance__10ScreenFadeFv(void);
extern "C" void fn_80119998(void* p, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g);
extern u8* gGraphicsMgr;

struct ZLD3_Rect {
    f32 x0, y0, x1, y1;
};

static inline ZLD3_Rect* ZLD3_getRoomRect(u8* mgr, s32 room) {
    if (room < 8) {
        return (ZLD3_Rect*)(mgr + 0xCC);
    }
    return (ZLD3_Rect*)(mgr + 0xDC);
}

static inline void ZLD3_setCamZoom() {
    u8* p = *(u8**)(gGraphicsMgr + 0x30);
    if (p[0x284] == 0) {
        p[0x284] = 1;
        *(f32*)(p + 0x28C) = 0.05f;
    }
}

static inline void ZLD3_setCamTarget(const JGeometry::TVec3f& pos) {
    u8* cam = *(u8**)(gGraphicsMgr + 0x24);
    if (cam[0x7F5] == 0) {
        cam[0x7F4] = 1;
        *(s32*)(cam + 0x7F8) = 4;
        ((JGeometry::TVec3f*)(cam + 0x7FC))->set(pos);
        cam[0x7F6] = 0;
    }
}

static inline void ZLD3_setCamRect(const ZLD3_Rect& rect) {
    u8* cam = *(u8**)(gGraphicsMgr + 0x24);
    if (cam[0x7F5] == 0) {
        cam[0x7F4] = 1;
        *(s32*)(cam + 0x7F8) = 5;
        *(f32*)(cam + 0x808) = rect.x0;
        *(f32*)(cam + 0x80C) = rect.y0;
        *(f32*)(cam + 0x810) = rect.x1;
        *(f32*)(cam + 0x814) = rect.y1;
        cam[0x7F6] = 0;
    }
}

static inline void ZLD3_setCamLock(const JGeometry::TVec3f& pos) {
    u8* cam = *(u8**)(gGraphicsMgr + 0x24);
    if (cam[0x840] == 0) {
        cam[0x840] = 1;
        *(f32*)(cam + 0x844) = *(f32*)(cam + 0x84C) = pos.x;
        *(f32*)(cam + 0x848) = *(f32*)(cam + 0x850) = pos.y;
        *(f32*)(cam + 0x854) = 1.0f;
        *(f32*)(cam + 0x1D4) = -1.0f;
        *(f32*)(cam + 0x1D8) = -1.0f;
    }
}

extern "C" void AreaManager_ShakeRoom(void* mgr, s32 room, s32 a, f32 x, f32 y);
extern "C" void* GetActorPool(void);
extern "C" s32 fn_801F68E0(void* p);
extern "C" void fn_801F6884(void* p);
extern "C" void Actor_PlaySound(void* this_, s32 id, s32 a);
extern "C" void* SpawnParticleEffect(s32 room, void* pos, s32 id, s32 a, s32 b, s32 c, s32 d, s32 e, f32 scale);
extern "C" void UpdateEmitterPosition(void* h, void* pos, s32 a, s32 b, s32 c);
extern "C" void Sound_StartBgm(void* mgr, s32 id, s32 a, s32 b);
extern "C" void PlayerMgr_OfferInteraction(s32 a, s32 room, s32 handle, s32 b, s32 c);
extern "C" u8 Msg_OpenMessage(s32 a, s32 id, s32 handle, s32 room, const JGeometry::TVec3f& pos, s32 flags);
extern "C" u8 Talk_IsFinished(s32 a, s32 handle);

static inline u8 ZLD3_startMessage(s32 id, s32 room, s32 handle, const JGeometry::TVec3f& pos) {
    return Msg_OpenMessage(0, id, handle, room, JGeometry::TVec3f(pos), 0x4102);
}
extern "C" void AreaManager_SetDestination(void* mgr, s32 a, s32 b);
extern "C" void fn_802DBD60(void* mgr);
extern "C" void fn_801B0A68(u8* this_) {
    ZLD3_Rect rect = *ZLD3_getRoomRect((u8*)GetAreaManager(), *(s32*)(this_ + 4));
    JGeometry::TVec3f pos;
    s32 i;
    s32 room;
    JGeometry::TVec3f* mPos = (JGeometry::TVec3f*)(this_ + 0xC);
    JGeometry::TVec3f* home = (JGeometry::TVec3f*)(this_ + 0x264);
    s32 state = *(s32*)(this_ + 0x230);

    if (state != 0 && state != 1 && state != 2 && state != 3 && state != 4 && state != 5) {
        AreaManager_ShakeRoom(GetAreaManager(), *(s32*)(this_ + 4), 0, 1.0f, 0.0f);
        pos.set(*mPos);
        mPos->zero();
        mPos->set(pos);
    }

    if (*(s32*)(this_ + 0x230) == 8 || *(s32*)(this_ + 0x230) == 9 || *(s32*)(this_ + 0x230) == 10) {
        pos.set(*mPos);
        pos.y -= 8.0f;
        ZLD3_setCamTarget(pos);
        ZLD3_setCamZoom();
    }

    switch (*(s32*)(this_ + 0x230)) {
    case 0:
        if (fn_801F68E0(GetActorPool()) == 0) {
            break;
        }
        for (i = 0; i < 4; i++) {
            if (Player_IsEnabled(i)) {
                room = *(s32*)(this_ + 4);
                if (room == GetPlayerRoom(i)) {
                    pos.set(*(JGeometry::TVec3f*)GetPlayerPosition(i));
                    pos.x = 16.0f * i + 4840.0f;
                    SetPlayerPoseAtPosition(i, &pos, 0x3E, 0xFF, -0x80, -0x80, 1);
                    *(f32*)(this_ + 0x268) = ((JGeometry::TVec3f*)GetPlayerPosition(i))->y;
                    fn_80230BF4(i, 2);
                }
            }
        }
        *(s32*)(this_ + 0x250) = 2;
        *(s32*)(this_ + 0x244) = 0;
        *(s32*)(this_ + 0x230) = 1;
        break;
    case 1:
        fn_801B2000(this_, 0, 32.0f);
        *(s32*)(this_ + 0x244) += 1;
        if (*(s32*)(this_ + 0x244) < 0x3C) {
            break;
        }
        *(s32*)(this_ + 0x244) = 0x3D;
        ZLD3_setCamRect(rect);
        fn_801B2000(this_, 1, 128.0f);
        if (*(u8*)(this_ + 0x258) == 0) {
            break;
        }
        *(u8*)(this_ + 0x258) = 0;
        *(s32*)(this_ + 0x244) = 0;
        *(s32*)(this_ + 0x230) = 2;
    case 2:
        fn_801B2000(this_, 1, 32.0f);
        *(s32*)(this_ + 0x244) += 1;
        if (*(s32*)(this_ + 0x244) == 0x1E) {
            pos.set(*mPos);
            pos.y -= 16.0f;
            Actor_PlaySound(this_, 0x400B5, 0);
            SpawnParticleEffect(*(s32*)(this_ + 4), &pos, 0x33B, 0, 1, 0, 0, 1, 1.0f);
            Sound_StartBgm(gSoundMgr, 0x100000F, 0, 0);
            *(s32*)(this_ + 0x250) = 3;
        }
        pos.set(*mPos);
        pos.y -= 8.0f;
        ZLD3_setCamTarget(pos);
        ZLD3_setCamZoom();
        if (*(u8*)(this_ + 0x258) == 0) {
            break;
        }
        fn_801B2000(this_, 0, 32.0f);
        if (*(s32*)(this_ + 0x244) < 0x1E) {
            break;
        }
        *(s32*)(this_ + 0x244) = 0;
        *(s32*)(this_ + 0x230) = 3;
    case 3:
        pos.set(*mPos);
        pos.y -= 8.0f;
        ZLD3_setCamLock(pos);
        ZLD3_setCamZoom();
        if (*(u8*)(this_ + 0x259) == 0) {
            break;
        }
        *(s32*)(this_ + 0x244) += 1;
        if (*(s32*)(this_ + 0x244) < 0x3C) {
            break;
        }
        *(s32*)(this_ + 0x244) = 0x3C;
        pos.x = pos.z = pos.y = 0.0f;
        pos.y = -10.0f;
        PlayerMgr_OfferInteraction(0, *(s32*)(this_ + 4), *(s32*)(this_ + 0x198), 0, 0);
        if (ZLD3_startMessage(0x2D6, *(s32*)(this_ + 4), *(s32*)(this_ + 0x198), pos)) {
            *(s32*)(this_ + 0x230) = 4;
        }
        break;
    case 4:
        pos.set(*mPos);
        pos.y -= 8.0f;
        ZLD3_setCamLock(pos);
        ZLD3_setCamZoom();
        PlayerMgr_OfferInteraction(0, *(s32*)(this_ + 4), *(s32*)(this_ + 0x198), 0, 0);
        if (!Talk_IsFinished(0, *(s32*)(this_ + 0x198))) {
            break;
        }
        *(s32*)(this_ + 0x244) = 0;
        *(s32*)(this_ + 0x230) = 5;
    case 5:
        *(s32*)(this_ + 0x244) += 1;
        if (*(s32*)(this_ + 0x244) < 0x3C) {
            pos.set(*mPos);
            pos.y -= 8.0f;
            ZLD3_setCamLock(pos);
            ZLD3_setCamZoom();
            break;
        }
        *(s32*)(this_ + 0x244) = 0;
        Actor_PlaySound(this_, 0x400B5, 0);
        SpawnParticleEffect(*(s32*)(this_ + 4), &pos, 0x33B, 0, 1, 0, 0, 1, 1.0f);
        setRoomSwitch(GetAreaManager(), 1, 1, 0xFF);
        *(s32*)(this_ + 0x230) = 6;
    case 6:
        *(s32*)(this_ + 0x244) += 1;
        if (*(s32*)(this_ + 0x244) < 0x78) {
            pos.set(*mPos);
            pos.y -= 8.0f;
            ZLD3_setCamLock(pos);
            ZLD3_setCamZoom();
            break;
        }
        Sound_StartBgm(gSoundMgr, 0x1000022, 0, 0);
        *(s32*)(this_ + 0x244) = 0;
        *(s32*)(this_ + 0x230) = 7;
    case 7:
        pos.set(*home);
        ZLD3_setCamTarget(pos);
        ZLD3_setCamZoom();
        *(s32*)(this_ + 0x244) += 1;
        if (*(s32*)(this_ + 0x244) < 0x12C) {
            break;
        }
        *(s32*)(this_ + 0x244) = 0;
        *(s32*)(this_ + 0x230) = 8;
    case 8:
        *(s32*)(this_ + 0x244) += 1;
        if (*(s32*)(this_ + 0x244) < 0x78) {
            break;
        }
        *(s32*)(this_ + 0x244) = 0x78;
        pos.x = pos.z = pos.y = 0.0f;
        pos.y = -10.0f;
        PlayerMgr_OfferInteraction(0, *(s32*)(this_ + 4), *(s32*)(this_ + 0x198), 0, 0);
        if (ZLD3_startMessage(0x2D7, *(s32*)(this_ + 4), *(s32*)(this_ + 0x198), pos)) {
            *(s32*)(this_ + 0x244) = 0;
            *(s32*)(this_ + 0x230) = 9;
        }
        break;
    case 9:
        PlayerMgr_OfferInteraction(0, *(s32*)(this_ + 4), *(s32*)(this_ + 0x198), 0, 0);
        if (!Talk_IsFinished(0, *(s32*)(this_ + 0x198))) {
            break;
        }
        *(s32*)(this_ + 0x230) = 10;
    case 10:
        *(s32*)(this_ + 0x244) += 1;
        if (*(s32*)(this_ + 0x244) < 0x3C) {
            break;
        }
        *(s32*)(this_ + 0x244) = 0;
        ((JGeometry::TVec3f*)(this_ + 0x270))->set(*mPos);
        *(s32*)(this_ + 0x250) = 4;
        *(s32*)(this_ + 0x230) = 11;
        break;
    case 11:
        pos.set(*(JGeometry::TVec3f*)(this_ + 0x270));
        pos.y -= 8.0f;
        ZLD3_setCamTarget(pos);
        ZLD3_setCamZoom();
        if (*(u8*)(this_ + 0x259) == 0) {
            break;
        }
        *(s32*)(this_ + 0x250) = 1;
        *(s32*)(this_ + 0x244) = 0;
        *(u8*)(this_ + 0x258) = 0;
        *(s32*)(this_ + 0x230) = 12;
    case 12:
        fn_801B2000(this_, 1, 32.0f);
        ApproachClamped((f32*)(this_ + 0x10), 16.0f + *(f32*)(this_ + 0x10), 0.3f, 1.0f);
        *(s32*)(this_ + 0x244) += 1;
        if (*(s32*)(this_ + 0x244) < 0xF0) {
            pos.set(*(JGeometry::TVec3f*)(this_ + 0x270));
            pos.y -= 8.0f;
            ZLD3_setCamTarget(pos);
            ZLD3_setCamZoom();
            break;
        }
        *(s32*)(this_ + 0x244) = 0;
        *(s32*)(this_ + 0x230) = 13;
    case 13:
        pos.set(*home);
        ZLD3_setCamTarget(pos);
        ZLD3_setCamZoom();
        *(s32*)(this_ + 0x244) += 1;
        if (*(s32*)(this_ + 0x244) < 0x78) {
            break;
        }
        fn_80119998(getInstance__10ScreenFadeFv(), 0x64, 0, 1, 0, 0, 0x65, 0);
        setRoomSwitch(GetAreaManager(), 0x10, 1, 0xFF);
        *(s32*)(this_ + 0x244) = 0x64;
        *(s32*)(this_ + 0x230) = 14;
    case 14:
        pos.set(*home);
        ZLD3_setCamTarget(pos);
        ZLD3_setCamZoom();
        *(s32*)(this_ + 0x244) -= 1;
        if (*(s32*)(this_ + 0x244) >= 0) {
            break;
        }
        AreaManager_SetDestination(GetAreaManager(), 8, 0);
        fn_802DBD60(GetAreaManager());
        *(u8*)(this_ + 0x11C) = 0;
        break;
    case 15:
        if (fn_801F68E0(GetActorPool()) == 0) {
            break;
        }
        *(s32*)(this_ + 0x230) = 16;
    case 16:
        pos.set(*home);
        pos.y += 100.0f;
        ZLD3_setCamLock(pos);
        ZLD3_setCamZoom();
        *(s32*)(this_ + 0x234) = 200;
        *(s32*)(this_ + 0x230) = 17;
    case 17:
        pos.set(*home);
        pos.y += 100.0f;
        ZLD3_setCamLock(pos);
        ZLD3_setCamZoom();
        if (*(s32*)(this_ + 0x234) != 0) {
            break;
        }
        pos.x = pos.z = pos.y = 0.0f;
        pos.y = -10.0f;
        PlayerMgr_OfferInteraction(0, *(s32*)(this_ + 4), *(s32*)(this_ + 0x198), 0, 0);
        if (ZLD3_startMessage(0x2E1, *(s32*)(this_ + 4), *(s32*)(this_ + 0x198), pos)) {
            *(s32*)(this_ + 0x230) = 18;
        }
        break;
    case 18:
        pos.set(*home);
        pos.y += 100.0f;
        ZLD3_setCamLock(pos);
        ZLD3_setCamZoom();
        PlayerMgr_OfferInteraction(0, *(s32*)(this_ + 4), *(s32*)(this_ + 0x198), 0, 0);
        if (!Talk_IsFinished(0, *(s32*)(this_ + 0x198))) {
            break;
        }
        fn_80119998(getInstance__10ScreenFadeFv(), 0x32, 0, 1, 0, 0, 0x33, 0);
        *(s32*)(this_ + 0x234) = 100;
        *(s32*)(this_ + 0x230) = 19;
    case 19:
        pos.set(*home);
        pos.y += 100.0f;
        ZLD3_setCamLock(pos);
        ZLD3_setCamZoom();
        if (*(s32*)(this_ + 0x234) != 0) {
            break;
        }
        AreaManager_SetDestination(GetAreaManager(), 9, 0);
        fn_802DBD60(GetAreaManager());
        *(u8*)(this_ + 0x11C) = 0;
        break;
    case 20:
        if (fn_801F68E0(GetActorPool()) == 0) {
            break;
        }
        *(f32*)(this_ + 0x268) = ((JGeometry::TVec3f*)GetPlayerPosition(0))->y;
        *(s32*)(this_ + 0x234) = 150;
        *(s32*)(this_ + 0x230) = 21;
    case 21:
        ZLD3_setCamLock(*home);
        ZLD3_setCamZoom();
        if (*(s32*)(this_ + 0x234) != 0) {
            break;
        }
        ((JGeometry::TVec3f*)(this_ + 0x27C))->set(*home);
        *(f32*)(this_ + 0x280) += 24.0f;
        *(f32*)(this_ + 0x25C) = 1.0f;
        if (*(void**)(this_ + 0x2B8) == 0) {
            *(void**)(this_ + 0x2B8) = SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0x27C, 0x224, 0, 0, 0, 0, 1, 0.1f);
        }
        if (*(void**)(this_ + 0x2BC) == 0) {
            *(void**)(this_ + 0x2BC) = SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0x27C, 0x225, 0, 0, 0, 0, 1, 0.1f);
        }
        if (*(void**)(this_ + 0x2B8) == 0 || *(void**)(this_ + 0x2BC) == 0) {
            break;
        }
        pos.set(*mPos);
        mPos->set(*(JGeometry::TVec3f*)(this_ + 0x27C));
        Actor_PlaySound(this_, 0x400BA, 0);
        mPos->set(pos);
        *(s32*)(this_ + 0x230) = 22;
    case 22: {
        ZLD3_setCamLock(*home);
        ZLD3_setCamZoom();
        *(s32*)(this_ + 0x244) += 1;
        pos.set(*mPos);
        mPos->set(*(JGeometry::TVec3f*)(this_ + 0x27C));
        Actor_PlaySound(this_, 0x30058, 0);
        mPos->set(pos);
        for (i = 0; i < 2; i++) {
            if (*(u8**)(this_ + 0x2B8 + i * 4) != 0) {
                UpdateEmitterPosition(*(u8**)(this_ + 0x2B8 + i * 4), this_ + 0x27C, 0, 0, 1);
                f32 scale = *(f32*)(this_ + 0x25C);
                u8* h = *(u8**)(this_ + 0x2B8 + i * 4);
                *(f32*)(h + 0x98) = scale;
                *(f32*)(h + 0x9C) = scale;
                *(f32*)(h + 0xA0) = scale;
                *(f32*)(h + 0xB0) = scale;
                *(f32*)(h + 0xB4) = scale;
            }
        }
        *(s32*)(this_ + 0x244) += 1;
        f32 ty = 500.0f + *(f32*)(this_ + 0x268);
        ApproachClamped((f32*)(this_ + 0x27C), *(f32*)(this_ + 0x264) - 500.0f, 0.1f, 0.7f);
        ApproachClamped((f32*)(this_ + 0x280), ty, 0.1f, 0.7f);
        if (*(s32*)(this_ + 0x244) < 0x2BC) {
            break;
        }
        fn_80119998(getInstance__10ScreenFadeFv(), 0x64, 0, 1, 0, 0, 0x65, 0);
        *(s32*)(this_ + 0x238) = 200;
        *(s32*)(this_ + 0x244) = 0;
        *(s32*)(this_ + 0x230) = 23;
    }
    case 23:
        if (*(s32*)(this_ + 0x238) == 0) {
            fn_801F6884(GetActorPool());
            Sound_StartBgm(gSoundMgr, 0x1000022, 0, 0);
            AreaManager_SetDestination(GetAreaManager(), 9, 2);
            fn_802DBD60(GetAreaManager());
            *(u8*)(this_ + 0x11C) = 0;
        } else {
            ZLD3_setCamLock(*home);
            ZLD3_setCamZoom();
        }
        break;
    }

    fn_801B2138(this_, *(s32*)(this_ + 0x250));
    if (*(s32*)(this_ + 0x234) > 0) {
        *(s32*)(this_ + 0x234) -= 1;
    }
    if (*(s32*)(this_ + 0x238) > 0) {
        *(s32*)(this_ + 0x238) -= 1;
    }
    if (*(s32*)(this_ + 0x23C) > 0) {
        *(s32*)(this_ + 0x23C) -= 1;
    }
}

struct ZLD3_Vec {
    f32 x, y, z;
};
extern "C" u8 Player_IsEnabled(s32 player);
extern "C" s32 GetPlayerRoom(s32 player);
extern "C" ZLD3_Vec* GetPlayerPosition(s32 player);
extern "C" void SetPlayerPoseAtPosition(s32 i, void* p, s32 a, s32 b, s32 c, s32 d, s32 e);
extern "C" void ApproachClamped(f32* p, f32 a, f32 b, f32 c);
extern "C" void fn_80230BF4(s32 player, s32 a);
extern "C" void fn_802303FC(s32 player, void* pos, s32 a);

extern "C" void fn_801B2000(u8* this_, s32 mode, f32 depth) {
    s32 room; u8* q; s32 i;
    f32 y = *(f32*)(this_ + 0x10);
    y -= depth;
    for (i = 0, q = this_; i < 4; i++, q += 0xC) {
        if (Player_IsEnabled(i)) {
            room = *(s32*)(this_ + 4);
            if (room == GetPlayerRoom(i)) {
                ZLD3_Vec* v = GetPlayerPosition(i);
                *(f32*)(q + 0x288) = v->x;
                *(f32*)(q + 0x28C) = v->y;
                *(f32*)(q + 0x290) = v->z;
                if (mode == 0) {
                    if (*(u8*)(this_ + 0x258) == 1) {
                        *(f32*)(q + 0x28C) = y;
                    }
                    SetPlayerPoseAtPosition(i, q + 0x288, 0x3E, 0xFF, -0x80, -0x80, 1);
                } else {
                    ApproachClamped((f32*)(q + 0x28C), y, 0.3f, 1.0f);
                    fn_80230BF4(i, 2);
                    fn_802303FC(i, q + 0x288, 0xFF);
                    if ((f32)__fabs(GetPlayerPosition(i)->y - y) < 1.0f) {
                        *(u8*)(this_ + 0x258) = 1;
                    }
                }
            }
        }
    }
}

extern "C" void fn_801B2138(void* thisObj, s32 param) {
	char* p = (char*)thisObj;
	if (*(s32*)(p + 0x254) != param) {
		*(s32*)(p + 0x254) = param;
		*(u8*)(p + 0x259) = 0;
		*(s32*)(p + 0x234) = 0;
		*(s32*)(p + 0x240) = 0;
	}
	if (*(s32*)(p + 0x234) != 0) {
		return;
	}
	switch (*(s32*)(p + 0x250)) {
	case 0:
		*(s32*)(p + 0x24c) = *(s32*)(p + 0x98) << 3;
		return;
	case 1:
		*(s32*)(p + 0x24c) = (*(s32*)(p + 0x98) << 3) + *(s32*)(p + 0x240);
		*(s32*)(p + 0x234) = 5;
		*(s32*)(p + 0x240) = *(s32*)(p + 0x240) + 1;
		*(s32*)(p + 0x240) = *(s32*)(p + 0x240) & 0x7;
		return;
	case 2:
		*(s32*)(p + 0x24c) = 2;
		return;
	case 3:
		*(s32*)(p + 0x24c) = lbl_804A35A0[*(s32*)(p + 0x240)];
		*(s32*)(p + 0x234) = 8;
		if (*(s32*)(p + 0x240) == 0) {
			*(s32*)(p + 0x234) = 0x28;
		}
		*(s32*)(p + 0x240) = *(s32*)(p + 0x240) + 1;
		if (*(s32*)(p + 0x240) > 2) {
			*(s32*)(p + 0x240) = 0;
			*(s32*)(p + 0x250) = 4;
			*(s32*)(p + 0x254) = *(s32*)(p + 0x250);
		}
		return;
	case 4:
		switch (*(s32*)(p + 0x98)) {
		case 0:
			*(s32*)(p + 0x98) = 2;
			break;
		case 1:
			*(s32*)(p + 0x98) = 3;
			break;
		case 2:
			*(s32*)(p + 0x98) = 1;
			break;
		case 3:
			*(s32*)(p + 0x98) = 0;
			break;
		default:
			break;
		}
		*(s32*)(p + 0x240) = *(s32*)(p + 0x240) + 1;
		*(s32*)(p + 0x234) = 5;
		if (*(s32*)(p + 0x240) >= 2) {
			*(s32*)(p + 0x240) = 0;
			*(u8*)(p + 0x259) = 1;
			*(s32*)(p + 0x250) = 0;
			*(s32*)(p + 0x254) = *(s32*)(p + 0x250);
		}
		*(s32*)(p + 0x24c) = *(s32*)(p + 0x98) << 3;
		return;
	default:
		return;
	}
}

extern char* gSoundMgr;
extern "C" s32 Sound_StopBgm(void* mgr, s32 id);
extern "C" u8 isRoomSwitchSet(void* mgr, s32 id);
extern "C" void setRoomSwitch(void* mgr, s32 a, s32 b, s32 c);
extern "C" void* getInstance__10ScreenFadeFv(void);
extern "C" void fn_80119998(void* p, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g);

static inline void ZLD3_copyPos(u8* this_, u32 off) {
    *(f32*)(this_ + off) = *(f32*)(this_ + 0xC);
    *(f32*)(this_ + off + 4) = *(f32*)(this_ + 0x10);
    *(f32*)(this_ + off + 8) = *(f32*)(this_ + 0x14);
}

extern "C" void* fn_801B22F4(void* this_, short how) {
    if (this_) {
        *(void**)this_ = __vt__4ZLD3;
        char* p = (char*)this_;
        int i = 0;
        do {
            void* h = *(void**)(p + 0x2b8);
            ReleaseEmitter(h);
            i++;
            p += 4;
        } while (i < 2);
        fn_802D7440(GetAreaManager(), 1);
        __dt__5ActorFv(this_, 0);
        if (how > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

// ZLD3 init (vtable slot 1)
extern "C" void fn_801B2394(u8* this_) {
    *(f32*)(this_ + 0x60) = -8.0f;
    *(f32*)(this_ + 0x64) = -8.0f;
    *(f32*)(this_ + 0x68) = 8.0f;
    *(f32*)(this_ + 0x6C) = 8.0f;
    *(f32*)(this_ + 0x80) = -8.0f;
    *(f32*)(this_ + 0x84) = -8.0f;
    *(f32*)(this_ + 0x88) = 8.0f;
    *(f32*)(this_ + 0x8C) = 8.0f;
    *(s32*)(this_ + 0x240) = 0;
    *(s32*)(this_ + 0x244) = 0;
    *(s32*)(this_ + 0x248) = 0;
    *(s32*)(this_ + 0x234) = 0;
    *(s32*)(this_ + 0x238) = 0;
    *(s32*)(this_ + 0x23C) = 0;
    *(s32*)(this_ + 0x250) = 0;
    *(s32*)(this_ + 0x254) = -1;
    Sound_StopBgm(gSoundMgr, 0x3C);
    *(s32*)(this_ + 0x98) = 2;
    fn_801B2138(this_, *(s32*)(this_ + 0x250));
    ZLD3_copyPos(this_, 0x264);
    ZLD3_copyPos(this_, 0x270);
    ZLD3_copyPos(this_, 0x27C);
    *(u8*)(this_ + 0x258) = 0;
    *(u8*)(this_ + 0x259) = 0;
    ZLD3_copyPos(this_, 0x288);
    ZLD3_copyPos(this_, 0x294);
    ZLD3_copyPos(this_, 0x2A0);
    ZLD3_copyPos(this_, 0x2AC);
    *(void**)(this_ + 0x2B8) = 0;
    *(void**)(this_ + 0x2BC) = 0;
    *(f32*)(this_ + 0x25C) = 0.0f;
    *(f32*)(this_ + 0x260) = 0.0f;
    fn_802D7440(GetAreaManager(), 0);
    s32 bgm = 0xC8;
    switch (*(s32*)(this_ + 0x90)) {
    case 0:
        if (!isRoomSwitchSet(GetAreaManager(), 0x10)) {
            *(s32*)(this_ + 0x230) = 0;
        } else {
            *(s32*)(this_ + 0x90) = 2;
            setRoomSwitch(GetAreaManager(), 1, 1, 0xFF);
            *(s32*)(this_ + 0x230) = 0x14;
        }
        break;
    case 1:
        *(s32*)(this_ + 0x230) = 0xF;
        bgm = 0x64;
        break;
    }
    if (*(u8*)(this_ + 0x11C) == 1 && *(u32*)(this_ + 0x90) != 2) {
        fn_80119998(getInstance__10ScreenFadeFv(), bgm, 0, 0, 0, 0, 0, 0);
    }
}

// The compiler emits __sinit_zld3_801B0A00_cpp to initialize the nine shared JAS pools and register their destructors.
#include "JSystem/JAudio/JASFakeMatchFSA.h"
