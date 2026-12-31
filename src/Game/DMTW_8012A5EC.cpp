#include "Game/RegionalOffsets.h"
#include "types.h"

extern s32 gGameContext;
extern s32 gGraphicsMgr;
extern "C" void AreaManager_SetDestination(s32, s32, s32);
extern "C" void GameContext_RequestStateChange(s32, s32, s32);
extern "C" void GetDemoState(void);
extern "C" void DemoState_ResumeClock(void);
extern "C" s32 GetAreaManager(void);
extern "C" s32 getInstance__10ScreenFadeFv(void);
extern "C" void fn_80119468(s32, s32, s32);
extern "C" u8 Talk_PollMessageDone(s32);
extern "C" void Talk_TryFinish(s32);
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JUtility/JUTVideo.h"

enum {
#if defined(VERSION_G4SP01)
    DMTW_PLAYER_POS = 0x3bc,
#else
    DMTW_PLAYER_POS = 0x3b8,
#endif
    DMTW_BASE_FRAME = DMTW_PLAYER_POS + 0x30,
    DMTW_FRAME = DMTW_BASE_FRAME + 4,
    DMTW_FRAME_TIMER = DMTW_BASE_FRAME + 8,
    DMTW_SCREEN_Y = DMTW_BASE_FRAME + 0xc,
    DMTW_CENTER_X = DMTW_BASE_FRAME + 0x10,
    DMTW_SHAKE_X = DMTW_BASE_FRAME + 0x14,
    DMTW_SHAKE_Y = DMTW_BASE_FRAME + 0x18,
    DMTW_SKIPPED = DMTW_BASE_FRAME + 0x1c
};

extern "C" void* GetParticleSystem(void);

class DMTW {
public:
    void fn_8012C334();
    void fn_8012C170();
    void fn_8012C030();
    void fn_8012BE2C();
    void fn_8012BC40();
    void fn_8012B218();
    void fn_8012B0D8();
    void fn_8012B02C();
    void fn_8012AA84();
    void fn_8012A9A0();
    void fn_8012A8C0();
};
typedef void (DMTW::*DMTWStateFn)();

DMTWStateFn lbl_8049E6EC[11] = {
    &DMTW::fn_8012C334,
    &DMTW::fn_8012C170,
    &DMTW::fn_8012C030,
    &DMTW::fn_8012BE2C,
    &DMTW::fn_8012BC40,
    &DMTW::fn_8012B218,
    &DMTW::fn_8012B0D8,
    &DMTW::fn_8012B02C,
    &DMTW::fn_8012AA84,
    &DMTW::fn_8012A9A0,
    &DMTW::fn_8012A8C0,
};

extern "C" u8 fn_8012A5EC(void*);
extern "C" void* SpawnParticleEffect(u32 room, void* pos, f32 scale, s32 id, s32 a, s32 b, s32 c, s32 d, s32 e);
extern "C" void PlayerMgr_OfferInteraction(int, int, int, u8, u8);
extern "C" u8 fn_8038BD08(s32, s32, u32, JGeometry::TVec3<f32>*, s32);
extern "C" void GetDemoState();
extern "C" void DemoState_PauseClock();
extern "C" void DemoState_ResumeClock();
extern "C" u8 Talk_PollMessageDone(s32);
extern "C" void Talk_TryFinish(s32);
extern s32 lbl_804650C8[];
extern const u8 lbl_8053CB60[4];
extern "C" void Actor_PlaySound(void* self, u32 id, s32 flag);
extern "C" f32 lbl_8053CB90;
extern "C" void Players_RegisterArea(void*, u32, u32);
// Steps the view position (+0x238..) and half-height (+0x248) toward the target for the current
// phase (+0x230), hands the resulting view rectangle to the global camera object, and returns
// whether the camera has reached the view position (distance < 0.1).
extern "C" u8 fn_8012A5EC(void* this_)
{
    u8* p = (u8*)this_;
    register f32 centerY;
    f32 bottom;
    f32 halfHeight;
    f32 centerX;
    f32 limit;
    Vec cameraPos;
    f32 top;
    u8* camera;

    switch (*(s32*)(p + 0x230)) {
    case 0:
    case 1:
    case 3:
    case 5:
    case 7:
    case 9:
        *(f32*)(p + 0x23c) = 384.0f + *(f32*)(p + DMTW_SCREEN_Y) - 102.0f;
        *(f32*)(p + 0x248) = 130.0f;
        break;
    case 2:
        limit = 260.0f + *(f32*)(p + DMTW_SCREEN_Y);
        if (*(f32*)(p + 0x23c) > limit) {
            *(f32*)(p + 0x23c) = *(f32*)(p + 0x23c) - *(f32*)(p + 0x244);
        } else {
            *(f32*)(p + 0x23c) = limit;
        }
        if (*(f32*)(p + 0x248) > 85.0f) {
            *(f32*)(p + 0x248) = *(f32*)(p + 0x248) - *(f32*)(p + 0x24c);
        } else {
            *(f32*)(p + 0x248) = 85.0f;
        }
        break;
    case 4:
        limit = 279.0f + *(f32*)(p + DMTW_SCREEN_Y);
        if (*(f32*)(p + 0x23c) < limit) {
            *(f32*)(p + 0x23c) = *(f32*)(p + 0x23c) - *(f32*)(p + 0x244);
        } else {
            *(f32*)(p + 0x23c) = limit;
        }
        if (*(f32*)(p + 0x248) < 105.0f) {
            *(f32*)(p + 0x248) = *(f32*)(p + 0x248) - *(f32*)(p + 0x24c);
        } else {
            *(f32*)(p + 0x248) = 105.0f;
        }
        break;
    case 6:
        limit = 260.0f + *(f32*)(p + DMTW_SCREEN_Y);
        if (*(f32*)(p + 0x23c) > limit) {
            *(f32*)(p + 0x23c) = *(f32*)(p + 0x23c) - *(f32*)(p + 0x244);
        } else {
            *(f32*)(p + 0x23c) = limit;
        }
        if (*(f32*)(p + 0x248) > 85.0f) {
            *(f32*)(p + 0x248) = *(f32*)(p + 0x248) - *(f32*)(p + 0x24c);
        } else {
            *(f32*)(p + 0x248) = 85.0f;
        }
        break;
    case 8:
        limit = 154.0f + *(f32*)(p + DMTW_SCREEN_Y);
        if (*(f32*)(p + 0x23c) > limit) {
            *(f32*)(p + 0x23c) = *(f32*)(p + 0x23c) - *(f32*)(p + 0x244);
        } else {
            *(f32*)(p + 0x23c) = limit;
        }
        if (*(f32*)(p + 0x248) < 186.0f) {
            *(f32*)(p + 0x248) = *(f32*)(p + 0x248) - *(f32*)(p + 0x24c);
        } else {
            *(f32*)(p + 0x248) = 186.0f;
        }
        break;
    }

    centerX = *(f32*)(p + 0x238) + *(f32*)(p + DMTW_SHAKE_X);
    centerY = *(f32*)(p + 0x23c) + *(f32*)(p + DMTW_SHAKE_Y);
    halfHeight = *(f32*)(p + 0x248);
    camera = *(u8**)((u8*)gGraphicsMgr + 0x24);
    camera[0x179] = 1;
    top = centerY - halfHeight;
    bottom = halfHeight + centerY;
    if (!(*(f32*)(p + DMTW_SHAKE_X) == 0.0f && *(f32*)(p + DMTW_SHAKE_Y) == 0.0f && *(s32*)(p + 0x230) != 0 && *(s32*)(p + 0x230) != 1)) {
        camera = *(u8**)((u8*)gGraphicsMgr + 0x24);
        if (camera[0x840] == 0) {
            camera[0x840] = 1;
            *(f32*)(camera + 0x844) = centerX;
            *(f32*)(camera + 0x848) = top;
            *(f32*)(camera + 0x84c) = centerX;
            *(f32*)(camera + 0x850) = bottom;
            *(f32*)(camera + 0x854) = 1.0f;
            *(f32*)(camera + 0x1d4) = -1.0f;
            *(f32*)(camera + 0x1d8) = -1.0f;
        }
    } else {
        camera = *(u8**)((u8*)gGraphicsMgr + 0x24);
        if (camera[0x7f5] == 0) {
            camera[0x7f4] = 1;
            *(s32*)(camera + 0x7f8) = 5;
            *(f32*)(camera + 0x808) = centerX;
            *(f32*)(camera + 0x80c) = top;
            *(f32*)(camera + 0x810) = centerX;
            *(f32*)(camera + 0x814) = bottom;
            camera[0x7f6] = 0;
        }
    }

    camera = *(u8**)((u8*)gGraphicsMgr + 0x24);
    cameraPos.x = -*(f32*)(camera + 0x10);
    cameraPos.y = -*(f32*)(camera + 0x20);
    cameraPos.z = 0.0f;
    return PSVECDistance((Vec*)(p + 0x238), &cameraPos) < 0.1f;
}

extern "C" void fn_8012A8C0__4DMTWFv(char* this_) {
    struct Vec2 {
        f32 x, y;
    };
    struct Box {
        Vec2 min, max;
    };
    char* p = this_;
    s32 i = 0;
    Box box;
    Box orig;
    box.min.x = *(f32*)(this_ + 0x60);
    orig.min.x = box.min.x;
    box.min.y = *(f32*)(this_ + 0x64);
    orig.min.y = box.min.y;
    box.max.x = *(f32*)(this_ + 0x68);
    orig.max.x = box.max.x;
    box.max.y = *(f32*)(this_ + 0x6c);
    orig.max.y = box.max.y;
    do {
        box.min.x += *(f32*)(p + 0x25c);
        box.min.y += *(f32*)(p + 0x260);
        box.max.x += *(f32*)(p + 0x25c);
        box.max.y += *(f32*)(p + 0x260);
        Players_RegisterArea(&box, *(u32*)(this_ + 4), *(u32*)(this_ + 0x198));
        box = orig;
        i++;
        p += 0xc;
    } while (i < 6);
}

extern "C" void fn_8012A9A0__4DMTWFv(char* this_) {
    fn_8012A5EC(this_);
    if (*(u8*)(this_ + DMTW_SKIPPED) == 0) {
        PlayerMgr_OfferInteraction(0, *(s32*)(this_ + 4), *(s32*)(this_ + 0x198), 1, 0);
        if (Talk_PollMessageDone(0)) {
            Talk_TryFinish(0);
            *(s32*)(this_ + 0x250) = 0x28;
            this_[DMTW_SKIPPED] = 1;
        }
    } else if (*(s32*)(this_ + 0x250) == 0) {
        GetDemoState();
        DemoState_ResumeClock();
        char* mgr = *(char**)(gGraphicsMgr + 0x24);
        mgr[0x17a] = 1;
        mgr[0x179] = 0;
        AreaManager_SetDestination(GetAreaManager(), 0, 0);
        GameContext_RequestStateChange(gGameContext, 0xd, 0);
        fn_80119468(getInstance__10ScreenFadeFv(), 0, 1);
        *(s32*)(this_ + 0x230) += 1;
    }
}

extern "C" s32 RandomInt(s32);
extern "C" void fn_80134DE4(s32, s32, s32);
extern "C" void setRoomSwitch(s32, s32, s32, s32);
extern "C" u8* sManager__8JUTVideo;
extern "C" void fn_8012AA84__4DMTWFv(u8* actor)
{
    // Advance the final cutscene's messages, camera, animation, and particle effects.
    JGeometry::TVec3<f32> messagePosition;
    JGeometry::TVec3<f32> messageAnchor;
    JGeometry::TVec3<f32> fourthEffectPosition;
    JGeometry::TVec3<f32> thirdEffectPosition;
    JGeometry::TVec3<f32> secondEffectPosition;
    JGeometry::TVec3<f32> firstEffectPosition;
    u8* camera;
    f32 cameraHalfHeight;
    f32 cameraCenterY;
    f32 cameraMinY;
    f32 cameraMaxY;
    f32 cameraX;

    if (*(s32*)(actor + 0x250) >= 0x514) {
        if (*(s32*)(actor + 0x250) == 0x514) {
            f32 effectY = 192.0f + *(f32*)(actor + DMTW_SCREEN_Y);
            firstEffectPosition.x = *(f32*)(actor + DMTW_CENTER_X);
            firstEffectPosition.y = effectY;
            firstEffectPosition.z = 0.0f;
            SpawnParticleEffect(*(u32*)(actor + 4), &firstEffectPosition, lbl_8053CB90, 0x460, 0, -1, 0, 0, 1);
            effectY = 192.0f + *(f32*)(actor + DMTW_SCREEN_Y);
            secondEffectPosition.x = *(f32*)(actor + DMTW_CENTER_X);
            secondEffectPosition.y = effectY;
            secondEffectPosition.z = 0.0f;
            SpawnParticleEffect(*(u32*)(actor + 4), &secondEffectPosition, lbl_8053CB90, 0x46f, 0, 0, 0, 0, 1);
            effectY = 192.0f + *(f32*)(actor + DMTW_SCREEN_Y);
            thirdEffectPosition.x = *(f32*)(actor + DMTW_CENTER_X);
            thirdEffectPosition.y = effectY;
            thirdEffectPosition.z = 0.0f;
            SpawnParticleEffect(*(u32*)(actor + 4), &thirdEffectPosition, lbl_8053CB90, 0x470, 0, 1, 0, 0, 1);
            effectY = 192.0f + *(f32*)(actor + DMTW_SCREEN_Y);
            fourthEffectPosition.x = *(f32*)(actor + DMTW_CENTER_X);
            fourthEffectPosition.y = effectY;
            fourthEffectPosition.z = 0.0f;
            SpawnParticleEffect(*(u32*)(actor + 4), &fourthEffectPosition, lbl_8053CB90, 0x46e, 0, 1, 0, 0, 1);
            SpawnParticleEffect(*(u32*)(actor + 4), (void*)(actor + 0x238), lbl_8053CB90, 0x471, 0, 0, 0, 0, 1);
            SpawnParticleEffect(*(u32*)(actor + 4), (void*)(actor + 0x238), lbl_8053CB90, 0x472, 0, 0, 0, 0, 1);
            Actor_PlaySound(actor, 0x50063, 0);
            *(s32*)(actor + 0x2c0) = 0;
        } else if (*(s32*)(actor + 0x250) == 0x51d) {
            *(s32*)(actor + 0x2c0) = 0xb;
        }
        fn_8012A5EC(actor);
        return;
    }

    if (*(s32*)(actor + 0x250) > 0x190) {
        if (*(s32*)(actor + 0x250) >= 0x2da) {
            if (*(s32*)(actor + 0x2bc) == 0) {
                *(s32*)(actor + 0x2c0) += 1;
                if (*(s32*)(actor + 0x2c0) >= 6)
                    *(s32*)(actor + 0x2c0) = 0;
                *(s32*)(actor + 0x2bc) = 9;
            }
            if (*(s32*)(actor + 0x250) == 0x2da) {
                *(s32*)(actor + 0x2c0) = 0xe;
                *(s32*)(actor + 0x2bc) = 9;
                Actor_PlaySound(actor, 0x50064, 0);
            }
        } else {
            if (*(s32*)(actor + 0x2bc) == 0) {
                *(s32*)(actor + 0x2c0) += 1;
                if (*(s32*)(actor + 0x2c0) >= 0x14)
                    *(s32*)(actor + 0x2c0) = 0xe;
                *(s32*)(actor + 0x2bc) = 9;
            }
            f64 shakeAmplitude = 20.0 - (f64)(*(s32*)(actor + 0x250) - 0x190) / 16.5;
            *(f32*)(actor + DMTW_SHAKE_X) = (f32)RandomInt((s32)shakeAmplitude);
            *(f32*)(actor + DMTW_SHAKE_Y) = (f32)RandomInt((s32)shakeAmplitude);
            fn_80134DE4(gGameContext, 3, 0);
        }
        fn_8012A5EC(actor);
        return;
    } else {
        if (*(s32*)(actor + 0x250) > 0x84) {
            if (*(s32*)(actor + 0x2bc) == 0) {
                *(s32*)(actor + 0x2c0) += 1;
                if (*(s32*)(actor + 0x2c0) >= 0x14)
                    *(s32*)(actor + 0x2c0) = 0xe;
                *(s32*)(actor + 0x2bc) = 9;
            }
        } else if (*(s32*)(actor + 0x250) > 0x7b) {
            *(s32*)(actor + 0x2c0) = 0x14;
            *(s32*)(actor + 0x2bc) = 0;
        } else if (*(s32*)(actor + 0x250) > 0x3f) {
            *(s32*)(actor + 0x2c0) = 0x18;
            *(s32*)(actor + 0x2bc) = 0;
        } else if (*(s32*)(actor + 0x250) > 0x3c) {
            *(s32*)(actor + 0x2c0) = 0x19;
            *(s32*)(actor + 0x2bc) = 0;
        } else {
            *(s32*)(actor + 0x2c0) = 8;
            *(s32*)(actor + 0x2bc) = 0;
        }
    }

    if (*(s32*)(actor + 0x250) == 0x190) {
        *(f32*)(actor + DMTW_SHAKE_Y) = 0.0f;
        *(f32*)(actor + DMTW_SHAKE_X) = 0.0f;
        setRoomSwitch(GetAreaManager(), 1, 1, 0xff);
        *(s32*)(actor + 0x2c0) = 0x13;
        *(s32*)(actor + 0x2bc) = 4;
    } else if (*(s32*)(actor + 0x250) == 0x1e) {
        *(f32*)(actor + 0x248) = 130.0f;
        *(f32*)(actor + 0x23c) = 384.0f + *(f32*)(actor + DMTW_SCREEN_Y) - 102.0f;
    } else if (*(s32*)(actor + 0x250) == 0) {
        messagePosition.set((f32)(s32)JUTVideo::getManager()->getFbWidth() / 2.0f,
                (f32)(s32)JUTVideo::getManager()->getEfbHeight() / 2.0f, 0.0f);
        messagePosition.y += -16.0f;
        PlayerMgr_OfferInteraction(0, *(s32*)(actor + 4), *(s32*)(actor + 0x198), 1, 0);
        u32 room = *(u32*)(actor + 4);
        messageAnchor = messagePosition;
        if (!fn_8038BD08((s32)0, lbl_804650C8[*(s32*)(actor + 0x254)], room, &messageAnchor, (s32)0x22)) {
            return;
        }
        *(s32*)(actor + 0x254) += 1;
        GetDemoState();
        DemoState_PauseClock();
        *(s32*)(actor + 0x230) += 1;
    }
    cameraCenterY = *(f32*)(actor + 0x23c);
    cameraHalfHeight = *(f32*)(actor + 0x248);
    cameraX = *(f32*)(actor + 0x238);
    cameraMaxY = cameraCenterY + cameraHalfHeight;
    cameraMinY = cameraCenterY - cameraHalfHeight;
    camera = *(u8**)((u8*)gGraphicsMgr + 0x24);
    camera[0x179] = 1;
    camera = *(u8**)((u8*)gGraphicsMgr + 0x24);
    if (camera[0x840] == 0) {
        camera[0x840] = 1;
        *(f32*)(camera + 0x844) = cameraX;
        *(f32*)(camera + 0x848) = cameraMinY;
        *(f32*)(camera + 0x84c) = cameraX;
        *(f32*)(camera + 0x850) = cameraMaxY;
        *(f32*)(camera + 0x854) = 1.0f;
        *(f32*)(camera + 0x1d4) = -1.0f;
        *(f32*)(camera + 0x1d8) = -1.0f;
    }
}

extern "C" void fn_8012B02C__4DMTWFv(char* this_) {
    fn_8012A5EC(this_);
    PlayerMgr_OfferInteraction(0, *(s32*)(this_ + 4), *(s32*)(this_ + 0x198), 1, 0);
    if (Talk_PollMessageDone(0)) {
        Talk_TryFinish(0);
        GetDemoState();
        DemoState_ResumeClock();
        *(s32*)(this_ + 0x250) = 0x604;
        ++*(s32*)(this_ + 0x230);
        *(f32*)(this_ + 0x244) = (*(f32*)(this_ + 0x23c) - (154.0f + *(f32*)(this_ + DMTW_SCREEN_Y))) / 270.0f;
        *(f32*)(this_ + 0x24c) = (*(f32*)(this_ + 0x248) - 186.0f) / 270.0f;
    }
}

extern "C" f32 lbl_8053CB9C;
extern "C" f32 lbl_8053CBC4;
extern "C" f32 lbl_8053CBC8;
extern "C" f32 lbl_8053CBCC;
extern "C" f32 lbl_8053CBD0;
extern "C" f32 lbl_8053CBD4;
extern "C" f32 lbl_8053CBD8;
extern "C" f32 lbl_8053CBDC;
extern "C" f32 lbl_8053CBE0;
extern "C" f32 lbl_8053CBE4;
extern "C" f32 lbl_8053CBE8;
extern "C" f32 lbl_8053CB8C;
extern "C" void UpdateEmitterPosition(void*, void*, s32, s32, s32);
extern "C" void fn_80119998(s32, s32, s32, s32, s32, s32, s32, s32);
extern "C" void fn_8012B0D8__4DMTWFv(char* this_) {
    u8 result = fn_8012A5EC(this_);
    if (*(f32*)(this_ + 0x23c) == 260.0f + *(f32*)(this_ + DMTW_SCREEN_Y) &&
        85.0f == *(f32*)(this_ + 0x248) && result == 1) {
        JGeometry::TVec3<f32> pos(
            (f32)(s32)JUTVideo::getManager()->getFbWidth() / 2.0f,
            (f32)(s32)JUTVideo::getManager()->getEfbHeight() / 2.0f,
            0.0f);
        pos.y += -16.0f;
        PlayerMgr_OfferInteraction(0, *(s32*)(this_ + 4), *(s32*)(this_ + 0x198), 1, 0);
        u32 owner = *(u32*)(this_ + 4);
        JGeometry::TVec3<f32> copy(pos);
        if (fn_8038BD08(0, lbl_804650C8[*(s32*)(this_ + 0x254)], owner, &copy, 0x22)) {
            ++*(s32*)(this_ + 0x254);
            GetDemoState();
            DemoState_PauseClock();
            ++*(s32*)(this_ + 0x230);
        }
    }
}

struct DmtwParts {
    u8 pad[0x2C8];
    JGeometry::TVec3<f32> pos[4];
    JGeometry::TVec3<f32> vel[4];
    void* emitters[3][4];
    void* rings[3][4];
    void* smoke[3][4];
};
static inline void* dmtwSpawn(u32 room, const JGeometry::TVec3<f32>& pos, s32 id, s32 a, s32 b, s32 c, s32 d, s32 e, f32 scale) {
    return SpawnParticleEffect(room, (void*)&pos, scale, id, a, b, c, d, e);
}
static inline void dmtwSpawnRings(char* p) {
    char* records; u16 id1; u16 id2; u16 id0; s32 i;
    records=p; i=0; id0=0x461; id1=0x462; id2=0x463;
    for (;i<4;i++,id0+=3,records+=4,id1+=3,id2+=3) {
        *(void**)(records+0x388)=dmtwSpawn(*(u32*)(p+4),JGeometry::TVec3<f32>(*(f32*)(p+DMTW_CENTER_X),192.0f+*(f32*)(p+DMTW_SCREEN_Y),0.0f),id0,1,2,0,0,1,1.0f);
        *(void**)(records+0x398)=dmtwSpawn(*(u32*)(p+4),JGeometry::TVec3<f32>(*(f32*)(p+DMTW_CENTER_X),192.0f+*(f32*)(p+DMTW_SCREEN_Y),0.0f),id1,1,2,0,0,1,1.0f);
        *(void**)(records+0x3a8)=dmtwSpawn(*(u32*)(p+4),JGeometry::TVec3<f32>(*(f32*)(p+DMTW_CENTER_X),192.0f+*(f32*)(p+DMTW_SCREEN_Y),0.0f),id2,1,2,0,0,1,1.0f);
    }
}
static inline u8 dmtwDialog(u32 owner, s32 message, JGeometry::TVec3<f32> pos) {
    return fn_8038BD08(0, message, owner, (JGeometry::TVec3<f32>*)&pos, 0x22);
}
#pragma opt_common_subs on
#pragma opt_lifetimes off
extern "C" void fn_8012B218__4DMTWFv(char* this_) {
    struct R {
        static inline void spawn3(char* p, char* records, u16 id0, u16 id1, u16 id2) {
            *(void**)(records+0x388)=dmtwSpawn(*(u32*)(p+4),JGeometry::TVec3<f32>(*(f32*)(p+DMTW_CENTER_X),192.0f+*(f32*)(p+DMTW_SCREEN_Y),0.0f),id0,1,2,0,0,1,1.0f);
            *(void**)(records+0x398)=dmtwSpawn(*(u32*)(p+4),JGeometry::TVec3<f32>(*(f32*)(p+DMTW_CENTER_X),192.0f+*(f32*)(p+DMTW_SCREEN_Y),0.0f),id1,1,2,0,0,1,1.0f);
            *(void**)(records+0x3a8)=dmtwSpawn(*(u32*)(p+4),JGeometry::TVec3<f32>(*(f32*)(p+DMTW_CENTER_X),192.0f+*(f32*)(p+DMTW_SCREEN_Y),0.0f),id2,1,2,0,0,1,1.0f);
        }
    };
    s32 i;
    s32 player;
    u16 c3_id0;
    char* c3_positions;
    char* c3_records;
    u16 c3_id1;
    char* p = this_;
    static JGeometry::TVec3<f32> lbl_804BD7C0[4] = {
        JGeometry::TVec3<f32>(-113.0f,382.0f,50.0f),
        JGeometry::TVec3<f32>(109.0f,300.0f,50.0f),
        JGeometry::TVec3<f32>(126.0f,382.0f,50.0f),
        JGeometry::TVec3<f32>(-99.0f,300.0f,50.0f),
    };
    fn_8012A5EC(p);
    switch (*(s32*)(p+0x234)) {
    case 0:
        *(JGeometry::TVec3<f32>*)(p+0x2c8) += *(JGeometry::TVec3<f32>*)(p+0x2f8);
        *(JGeometry::TVec3<f32>*)(p+0x2d4) += *(JGeometry::TVec3<f32>*)(p+0x304);
        *(JGeometry::TVec3<f32>*)(p+0x2e0) += *(JGeometry::TVec3<f32>*)(p+0x310);
        *(JGeometry::TVec3<f32>*)(p+0x2ec) += *(JGeometry::TVec3<f32>*)(p+0x31c);
        if (*(f32*)(p+0x2D0)>=50.0f) {
            ++*(s32*)(p+0x234); *(s32*)(p+0x250)=60;
        }
        break;
    case 1:
        if (*(s32*)(p+0x250)==0) {
            ++*(s32*)(p+0x234);
            DmtwParts* q=(DmtwParts*)p;
            JGeometry::TVec3<f32>* table=lbl_804BD7C0;
            for (i=0;i<4;i++, q=(DmtwParts*)((char*)q+12),table++) {
                f32 y=*(f32*)(p+0x3F4)+table[0].y;
                f32 x=*(f32*)(p+0x3F8)+table[0].x;
                q->vel[0]=JGeometry::TVec3<f32>(
                    (x-q->pos[0].x)/40.0f,
                    (y-q->pos[0].y)/40.0f,0.0f);
            }
            *(s32*)(p+0x250)=40;
        }
        break;
    case 2:
        *(JGeometry::TVec3<f32>*)(p+0x2c8) += *(JGeometry::TVec3<f32>*)(p+0x2f8);
        *(JGeometry::TVec3<f32>*)(p+0x2d4) += *(JGeometry::TVec3<f32>*)(p+0x304);
        *(JGeometry::TVec3<f32>*)(p+0x2e0) += *(JGeometry::TVec3<f32>*)(p+0x310);
        *(JGeometry::TVec3<f32>*)(p+0x2ec) += *(JGeometry::TVec3<f32>*)(p+0x31c);
        if (*(s32*)(p+0x250)==0) {
            for (i=0;i<4;i++) {
                ((DmtwParts*)p)->vel[i].zero();
                ((DmtwParts*)p)->vel[i].z=-0.2f;
                ((DmtwParts*)p)->pos[i]=lbl_804BD7C0[i]+JGeometry::TVec3<f32>(*(f32*)(p+0x3F8),*(f32*)(p+0x3F4),0.0f);
            }
            ++*(s32*)(p+0x234); *(s32*)(p+0x250)=60;
        }
        break;
    case 3:
        if (*(s32*)(p+0x250)==0) {
            *(JGeometry::TVec3<f32>*)(p+0x2c8) += *(JGeometry::TVec3<f32>*)(p+0x2f8);
            *(JGeometry::TVec3<f32>*)(p+0x2d4) += *(JGeometry::TVec3<f32>*)(p+0x304);
            *(JGeometry::TVec3<f32>*)(p+0x2e0) += *(JGeometry::TVec3<f32>*)(p+0x310);
            *(JGeometry::TVec3<f32>*)(p+0x2ec) += *(JGeometry::TVec3<f32>*)(p+0x31c);
            if (*(f32*)(p+0x2D0)<=32.0f) {
                ++*(s32*)(p+0x234); *(s32*)(p+0x250)=390;
                i=0;
                char* q=p;
                for (;i<4;q+=4,++i) {
                    {u8* e=*(u8**)(q+0x328); if (e) {*(u32*)(e+0xF4)|=0x100;*(u8**)(q+0x328)=0;}}
                    {u8* e=*(u8**)(q+0x338); if (e) {*(u32*)(e+0xF4)|=0x100;*(u8**)(q+0x338)=0;}}
                    {u8* e=*(u8**)(q+0x348); if (e) {*(u32*)(e+0xF4)|=0x100;*(u8**)(q+0x348)=0;}}
                }
                {
                    u16 id2;
                    c3_positions=p; c3_records=p; player=0; c3_id0=0x3B4; c3_id1=0x3B5; id2=0x3B6;
                    for (;player<4;player++,c3_id0+=3,c3_positions+=12,c3_records+=4,c3_id1+=3,id2+=3) {
                        *(void**)(c3_records+0x358)=SpawnParticleEffect(*(u32*)(p+4),c3_positions+0x2C8,1.0f,c3_id0,0,0,0,0,1);
                        *(void**)(c3_records+0x368)=SpawnParticleEffect(*(u32*)(p+4),c3_positions+0x2C8,1.0f,c3_id1,0,0,0,0,1);
                        *(void**)(c3_records+0x378)=SpawnParticleEffect(*(u32*)(p+4),c3_positions+0x2C8,1.0f,id2,0,0,0,0,1);
                    }
                }
            }
        }
        break;
    case 4:
        if (*(s32*)(p+0x250)==360) {
            fn_80119998(getInstance__10ScreenFadeFv(),150,0,2,0,1,150,0);
        } else if (*(s32*)(p+0x250)==210) {
            {
                s32 j=0;
                char* q=p;
                for (;j<4;q+=4,++j) {
                    {u8* e=*(u8**)(q+0x358); if (e) {*(u32*)(e+0xF4)|=0x100;*(u8**)(q+0x358)=0;}}
                    {u8* e=*(u8**)(q+0x368); if (e) {*(u32*)(e+0xF4)|=0x100;*(u8**)(q+0x368)=0;}}
                    {u8* e=*(u8**)(q+0x378); if (e) {*(u32*)(e+0xF4)|=0x100;*(u8**)(q+0x378)=0;}}
                }
            }
            {
                u16 id0; char* records; u16 id1; u16 id2;
                records=p; player=0; id0=0x461; id1=0x462; id2=0x463;
                for (;player<4;player++,id0+=3,records+=4,id1+=3,id2+=3) {
                    R::spawn3(p, records, id0, id1, id2);
                }
            }
        } else if (*(s32*)(p+0x250)==30) {
            *(s32*)(p+0x2C0)=10;
        } else if (*(s32*)(p+0x250)==0) {
            *(s32*)(p+0x2C0)=10;
            *(s32*)(p+0x234)=0;
            JGeometry::TVec3<f32> pos(
                (f32)(s32)JUTVideo::getManager()->getFbWidth()/2.0f,
                (f32)(s32)JUTVideo::getManager()->getEfbHeight()/2.0f,0.0f);
            pos.y+=-16.0f;
            PlayerMgr_OfferInteraction(0,*(s32*)(p+4),*(s32*)(p+0x198),1,0);
            u32 owner=*(u32*)(p+4);
            if (!dmtwDialog(owner,lbl_804650C8[*(s32*)(p+0x254)],JGeometry::TVec3<f32>(pos))) return;
            ++*(s32*)(p+0x254);
            GetDemoState();
            DemoState_PauseClock();
            *(s32*)(p+0x230)+=2;
        }
        break;
    }
    char* records=p;
    char* positions=p;
    for (player=0;player<4;player++,records+=4,positions+=12) {
        if (*(void**)(records+0x328))
            UpdateEmitterPosition(*(void**)(records+0x328),positions+0x2C8,0,0,1);
        if (*(void**)(records+0x338))
            UpdateEmitterPosition(*(void**)(records+0x338),positions+0x2C8,0,0,1);
        if (*(void**)(records+0x348))
            UpdateEmitterPosition(*(void**)(records+0x348),positions+0x2C8,0,0,1);
    }
}
#pragma opt_lifetimes reset
#pragma opt_common_subs reset
extern "C" void* SpawnParticleEffect(u32 room, void* pos, f32 scale, s32 id, s32 a, s32 b, s32 c, s32 d, s32 e);
extern const u8 lbl_8053CB64[4];
extern f32 lbl_8053CB8C;
extern f32 lbl_8053CBB0;
extern "C" void fn_8012BC40__4DMTWFv(char* this_) {
    u8 result = fn_8012A5EC(this_);
    if (*(f32*)(this_ + 0x23c) == 279.0f + *(f32*)(this_ + DMTW_SCREEN_Y) && 105.0f == *(f32*)(this_ + 0x248) && result == 1) {
        for (s32 i = 0; i < 4; i++) {
            *(JGeometry::TVec3<f32>*)(this_ + 0x2c8 + i * 12) = *(JGeometry::TVec3<f32>*)(this_ + DMTW_PLAYER_POS + lbl_8053CB64[i] * 12);
            *(f32*)(this_ + 0x2f8 + i * 12) = 0.0f;
            *(f32*)(this_ + 0x2fc + i * 12) = 0.0f;
            *(f32*)(this_ + 0x300 + i * 12) = 0.5f;
        }
        {
            s32 player; u16 id0; char* positions; char* records; u16 id1; u16 id2;
            positions = this_; records = this_; player = 0; id0 = 0x3c0; id1 = 0x3c1; id2 = 0x3c2;
            for (; player < 4; player++, id0 += 3, positions += 12, records += 4, id1 += 3, id2 += 3) {
                *(void**)(records + 0x328) = SpawnParticleEffect(*(u32*)(this_ + 4), positions + 0x2c8, 1.0f, id0, 0, 0, 0, 0, 1);
                *(void**)(records + 0x338) = SpawnParticleEffect(*(u32*)(this_ + 4), positions + 0x2c8, 1.0f, id1, 0, 0, 0, 0, 1);
                *(void**)(records + 0x348) = SpawnParticleEffect(*(u32*)(this_ + 4), positions + 0x2c8, 1.0f, id2, 0, 0, 0, 0, 1);
            }
        }
        *(s32*)(this_ + 0x230) = *(s32*)(this_ + 0x230) + 1;
        *(s32*)(this_ + 0x234) = 0;
    }
}

extern "C" void fn_8012BE2C__4DMTWFv(char* this_) {
    fn_8012A5EC(this_);
    PlayerMgr_OfferInteraction(0, *(s32*)(this_ + 4), *(s32*)(this_ + 0x198), 1, 0);
    if (Talk_PollMessageDone(0)) {
        Talk_TryFinish(0);
        GetDemoState();
        DemoState_ResumeClock();
        *(s32*)(this_ + 0x230) += 2;
        for (s32 i = 0; i < 4; i++) {
            *(JGeometry::TVec3<f32>*)(this_ + 0x2c8 + i * 12) = *(JGeometry::TVec3<f32>*)(this_ + DMTW_PLAYER_POS + lbl_8053CB60[i] * 12);
            *(f32*)(this_ + 0x2f8 + i * 12) = 0.0f;
            *(f32*)(this_ + 0x2fc + i * 12) = 0.0f;
            *(f32*)(this_ + 0x300 + i * 12) = 0.5f;
        }
        {
            s32 player; u16 id0; char* positions; char* records; u16 id1; u16 id2;
            positions = this_; records = this_; player = 0; id0 = 0x3c0; id1 = 0x3c1; id2 = 0x3c2;
            for (; player < 4; player++, id0 += 3, positions += 12, records += 4, id1 += 3, id2 += 3) {
                *(void**)(records + 0x328) = SpawnParticleEffect(*(u32*)(this_ + 4), positions + 0x2c8, 1.0f, id0, 0, 0, 0, 0, 1);
                *(void**)(records + 0x338) = SpawnParticleEffect(*(u32*)(this_ + 4), positions + 0x2c8, 1.0f, id1, 0, 0, 0, 0, 1);
                *(void**)(records + 0x348) = SpawnParticleEffect(*(u32*)(this_ + 4), positions + 0x2c8, 1.0f, id2, 0, 0, 0, 0, 1);
            }
        }
        *(s32*)(this_ + 0x234) = 0;
        Actor_PlaySound(this_, 0x50062, 0);
    }
}

extern "C" void fn_8012C030__4DMTWFv(char* this_) {
    u8 result = fn_8012A5EC(this_);
    if (*(f32*)(this_ + 0x23c) == 260.0f + *(f32*)(this_ + DMTW_SCREEN_Y) &&
        85.0f == *(f32*)(this_ + 0x248) && result == 1) {
        JGeometry::TVec3<f32> pos(
            (f32)(s32)JUTVideo::getManager()->getFbWidth() / 2.0f,
            (f32)(s32)JUTVideo::getManager()->getEfbHeight() / 2.0f,
            0.0f);
        pos.y += -16.0f;
        PlayerMgr_OfferInteraction(0, *(s32*)(this_ + 4), *(s32*)(this_ + 0x198), 1, 0);
        u32 owner = *(u32*)(this_ + 4);
        JGeometry::TVec3<f32> copy(pos);
        if (fn_8038BD08(0, lbl_804650C8[*(s32*)(this_ + 0x254)], owner, &copy, 0x22)) {
            ++*(s32*)(this_ + 0x254);
            GetDemoState();
            DemoState_PauseClock();
            ++*(s32*)(this_ + 0x230);
        }
    }
}

extern "C" f32 lbl_8053CBEC;
extern "C" f32 lbl_8053CBB0;
extern "C" void fn_8012C170__4DMTWFv(char* this_) {
    f32 pos;
    f32 step;
    if (*(s32*)(this_ + 0x250) == 1) {
        fn_80119468(getInstance__10ScreenFadeFv(), 0, 0);
    }
    pos = *(f32*)(this_ + DMTW_PLAYER_POS + 4);
    f32 threshold = lbl_8053CBEC + *(f32*)(this_ + DMTW_SCREEN_Y);
    if (pos >= threshold) {
        step = lbl_8053CBB0;
        *(f32*)(this_ + DMTW_PLAYER_POS + 4) = pos - step;
        *(f32*)(this_ + DMTW_PLAYER_POS + 0x10) = *(f32*)(this_ + DMTW_PLAYER_POS + 0x10) - step;
        *(f32*)(this_ + DMTW_PLAYER_POS + 0x1c) = *(f32*)(this_ + DMTW_PLAYER_POS + 0x1c) - step;
        *(f32*)(this_ + DMTW_PLAYER_POS + 0x28) = *(f32*)(this_ + DMTW_PLAYER_POS + 0x28) - step;
        if (*(s32*)(this_ + DMTW_FRAME_TIMER) == 0) {
            *(s32*)(this_ + DMTW_FRAME_TIMER) = 6;
            *(s32*)(this_ + DMTW_FRAME) += 1;
            if (*(s32*)(this_ + DMTW_FRAME) >= 8) {
                *(s32*)(this_ + DMTW_FRAME) = 0;
            }
        }
        fn_8012A5EC(this_);
        return;
    }
    *(f32*)(this_ + DMTW_PLAYER_POS + 4) = threshold;
    *(s32*)(this_ + DMTW_FRAME) = 0;
    fn_8012A5EC(this_);
    JGeometry::TVec3<f32> pos2(
        (f32)(s32)JUTVideo::getManager()->getFbWidth() / 2.0f,
        (f32)(s32)JUTVideo::getManager()->getEfbHeight() / 2.0f,
        0.0f);
    pos2.y += -16.0f;
    PlayerMgr_OfferInteraction(0, *(s32*)(this_ + 4), *(s32*)(this_ + 0x198), 1, 0);
    u32 owner = *(u32*)(this_ + 4);
    JGeometry::TVec3<f32> copy(pos2);
    if (fn_8038BD08(0, lbl_804650C8[*(s32*)(this_ + 0x254)], owner, &copy, 0x22)) {
        ++*(s32*)(this_ + 0x254);
        GetDemoState();
        DemoState_PauseClock();
        *(s32*)(this_ + 0x230) += 2;
    }
}

extern "C" f32 lbl_8053CB68;
extern "C" f32 lbl_8053CB8C;
extern "C" f32 lbl_8053CBF0;
extern "C" f32 lbl_8053CBF4;
extern "C" s32 Players_GetField_0x454(s32 idx);
extern "C" u8 fn_802300EC(s32 idx);
extern "C" void fn_8023EE28(s32 idx);
extern "C" void Players_TryHoldAll(void);
extern "C" void SetPlayerPoseAtPosition(s32 idx, void* vec, s32 a, s32 b, s32 c, s32 d, s32 e);
extern "C" void fn_8012C334__4DMTWFv(char* this_) {
    s32 i;
    for (i = 0; i < 4; i++) {
        if ((u8)Players_GetField_0x454(i) != 0) {
            return;
        }
        if (fn_802300EC(i) == 0) {
            return;
        }
    }
    static JGeometry::TVec3<f32> startPos[4] = {
        JGeometry::TVec3<f32>(*(f32*)(this_ + DMTW_CENTER_X) - 48.0f, 48.0f + (384.0f + *(f32*)(this_ + DMTW_SCREEN_Y)), 0.0f),
        JGeometry::TVec3<f32>(*(f32*)(this_ + DMTW_CENTER_X) - 16.0f, 48.0f + (384.0f + *(f32*)(this_ + DMTW_SCREEN_Y)), 0.0f),
        JGeometry::TVec3<f32>(16.0f + *(f32*)(this_ + DMTW_CENTER_X), 48.0f + (384.0f + *(f32*)(this_ + DMTW_SCREEN_Y)), 0.0f),
        JGeometry::TVec3<f32>(48.0f + *(f32*)(this_ + DMTW_CENTER_X), 48.0f + (384.0f + *(f32*)(this_ + DMTW_SCREEN_Y)), 0.0f),
    };
    for (i = 0; i < 4; i++) {
        *(JGeometry::TVec3<f32>*)(this_ + DMTW_PLAYER_POS + i * 0xc) = startPos[i];
        fn_8023EE28(i);
    }
    Players_TryHoldAll();
    *(s32*)(this_ + DMTW_BASE_FRAME) = 0x18;
    *(s32*)(this_ + DMTW_FRAME) = 0;
    *(s32*)(this_ + DMTW_FRAME_TIMER) = 6;
    for (i = 0; i < 4; i++) {
        SetPlayerPoseAtPosition(i, this_ + DMTW_PLAYER_POS + i * 0xc, *(s32*)(this_ + DMTW_BASE_FRAME) + *(s32*)(this_ + DMTW_FRAME), 0xff, -0x80, -0x80, 1);
    }
    *(s32*)(this_ + 0x230) += 1;
    fn_8012A5EC(this_);
}

extern void* __vt__4DMTW[];
extern "C" void __dt__5ActorFv(void* this_, s32 flag);
extern "C" void __dl__FPv(void* this_);
extern "C" void* fn_8012C4F8(char* this_, s16 freeFlag) {
    if (this_ != NULL) {
        *(void**)this_ = __vt__4DMTW;
        s32 i = 0;
        char* q = this_;
        for (; i < 4; q += 4, ++i) {
            {u8* e=*(u8**)(q+0x388); if (e) {*(u32*)(e+0xF4)|=0x100;*(u8**)(q+0x388)=0;}}
            {u8* e=*(u8**)(q+0x398); if (e) {*(u32*)(e+0xF4)|=0x100;*(u8**)(q+0x398)=0;}}
            {u8* e=*(u8**)(q+0x3a8); if (e) {*(u32*)(e+0xF4)|=0x100;*(u8**)(q+0x3a8)=0;}}
        }
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

extern "C" void Actor_DrawSprite(void* this_, const char* name, s32 id, s32 a, s32 b, f32 s0, f32 s1);
extern "C" const char lbl_804650E0[];
extern "C" f32 lbl_8053CB90;
extern "C" s32 Players_GetField_0x454(s32);
extern "C" void SetPlayerPoseAtPosition(s32, void*, s32, s32, s32, s32, s32);
extern "C" void fn_8012C638(char* this_) {
    Vec saved;
    s32 i;
    s32 j;

    JGeometry::setTVec3f((f32*)(this_ + 0xc), (f32*)&saved);
    for (i = 0; i < 6; i++) {
        JGeometry::setTVec3f((f32*)(this_ + 0x25c + i * 0xc), (f32*)(this_ + 0xc));
        Actor_DrawSprite(this_, lbl_804650E0, *(s32*)(this_ + 0x2a4 + i * 4) + *(s32*)(this_ + 0x2c0), 0, 7, 1.0f, 1.0f);
    }
    if (*(s32*)(this_ + 0x230) > 0) {
        for (j = 0; j < 4; j++) {
            if ((u8)Players_GetField_0x454(j)) {
                SetPlayerPoseAtPosition(j, this_ + DMTW_PLAYER_POS + j * 0xc, *(s32*)(this_ + DMTW_BASE_FRAME) + *(s32*)(this_ + DMTW_FRAME), 0xff, -0x80, -0x80, 1);
            }
        }
    }
    JGeometry::setTVec3f((f32*)&saved, (f32*)(this_ + 0xc));
}

extern s32 gSoundMgr;
extern s32 gPadState;
extern "C" f32 lbl_8053CBF8;
extern "C" char gGameSharedState[];
extern "C" char gSaveSlots[];
extern "C" void Sound_StartBgm(s32, s32, s32, s32);
extern "C" s32 Pad_IsTriggered(s32, s32, s32);
extern "C" void fn_80387494(s32);
extern "C" void fn_80119958(void);
extern "C" void fn_8012C73C(char* this_) {
    if (*(s32*)(this_ + 0x258) != 0) {
        *(s32*)(this_ + 0x258) -= 1;
    } else if (*(u32*)(gSoundMgr + SOUND_CURRENT_BGM) != 0x100001c) {
        Sound_StartBgm(gSoundMgr, 0x100001c, 0, 0);
    }
    if (*(s32*)(this_ + DMTW_FRAME_TIMER) != 0) {
        *(s32*)(this_ + DMTW_FRAME_TIMER) -= 1;
    }
    if (*(s32*)(this_ + 0x2bc) != 0) {
        *(s32*)(this_ + 0x2bc) -= 1;
    }
    if (*(s32*)(this_ + 0x250) != 0) {
        *(s32*)(this_ + 0x250) -= 1;
    }
    u8* p = *(u8**)(gGraphicsMgr + 0x30);
    if (p[0x284] == 0) {
        p[0x284] = 1;
        *(f32*)(p + 0x28c) = 0.05f;
    }
    (*(u8**)(gGraphicsMgr + 0x24))[0x17c] = 1;
    BOOL unlocked;
    s32 a = *(s32*)(gGameSharedState + SHARED_STAGE);
    s32 b = *(s32*)(gGameSharedState + SHARED_STAGE_PART);
    if (a < 0 || a > 7) {
        unlocked = FALSE;
    } else if (b < 0 || b > 3) {
        unlocked = FALSE;
    } else {
        unlocked = ((1 << (b + a * 4)) & *(u32*)(gSaveSlots + *(s32*)(gSaveSlots + 0x10) * 0xc8 + 0x28)) != 0;
    }
    if (unlocked && *(s32*)(this_ + 0x230) >= 3 && *(s32*)(this_ + 0x230) <= 9) {
        *(u8*)(gGameContext + 0x85) = 2;
        if ((u32)Pad_IsTriggered(gPadState, 0x1000, -1) != 0) {
            this_[DMTW_SKIPPED] = 1;
            fn_80387494(0);
            getInstance__10ScreenFadeFv();
            fn_80119958();
            *(s32*)(this_ + 0x230) = 9;
            *(s32*)(this_ + 0x250) = 0;
        }
    }
    (((DMTW*)this_)->*lbl_8049E6EC[*(s32*)(this_ + 0x230)])();
}

extern "C" void fn_8012C910(void* this_) {}

extern s32 lbl_8053AD70;
extern s16 lbl_804650D4[];
extern s32 lbl_804650B0[];
extern u8 sincosTable___5JMath[];
extern f32 lbl_8053CB68;
extern f32 lbl_8053CB6C;
extern f32 lbl_8053CB70;
extern f32 lbl_8053CB90;
extern f32 lbl_8053CB94;
extern f32 lbl_8053CBFC;
extern f32 lbl_8053CC00;
extern f32 lbl_8053CC04;
extern f32 lbl_8053CC08;
extern f32 lbl_8053CC0C;
extern f32 lbl_8053CC10;
extern f32 lbl_8053CC14;
extern f32 lbl_8053CC18;
extern "C" void fn_8037AE00(s32);
extern "C" s32 Sound_StopBgm(s32 mgr, s32 handle);
extern "C" void fn_80119998(s32, s32, s32, s32, s32, s32, s32, s32);

static inline void clearDmtwEffects(char* p) {
    *(u8*)(p + DMTW_SKIPPED) = 0;
    for (s32 i = 0; i < 4; i++) {
        for (s32 j = 0; j < 3; j++) {
            *(s32*)(p + 0x388 + j * 16 + i * 4) = 0;
        }
    }
}

static inline void initDmtwCamera(f32 x, f32 lo, f32 hi) {
    *(u8*)(*(char**)(gGraphicsMgr + 0x24) + 0x179) = 1;
    char* p = *(char**)(gGraphicsMgr + 0x24);
    if (*(u8*)(p + 0x840) == 0) {
        *(u8*)(p + 0x840) = 1;
        *(f32*)(p + 0x844) = x;
        *(f32*)(p + 0x848) = lo;
        *(f32*)(p + 0x84c) = x;
        *(f32*)(p + 0x850) = hi;
        *(f32*)(p + 0x854) = lbl_8053CB90;
        *(f32*)(p + 0x1d4) = lbl_8053CB94;
        *(f32*)(p + 0x1d8) = lbl_8053CB94;
    }
}

// Sets up the DMTW scene: snaps the actor to its 512x384 screen, places the six orbiting parts,
// fades out the BGM and the screen, clears the effects and locks the camera to the scene's bounds.
extern "C" void DMTW_InitScene(char* this_) {
    f32 centerX;
    f32 radius;
    f32 centerY;
    f32 top;
    f32 bottom;
    u8* camera;

    fn_8037AE00(lbl_8053AD70);
    *(f32*)(this_ + DMTW_SCREEN_Y) = 384.0f * (f32)(s32)(*(f32*)(this_ + 0x10) / 384.0f);
    *(f32*)(this_ + DMTW_CENTER_X) = 512.0f * (f32)(s32)(*(f32*)(this_ + 0xc) / 512.0f) + 256.0f;
    *(f32*)(this_ + 0xc) = *(f32*)(this_ + DMTW_CENTER_X);
    *(f32*)(this_ + 0x10) = 250.0f + *(f32*)(this_ + DMTW_SCREEN_Y);
    *(s32*)(this_ + 0x230) = 0;
    *(s32*)(this_ + 0x234) = 0;
    *(f32*)(this_ + 0x248) = 130.0f;
    *(s32*)(this_ + 0x250) = 0;
    *(s32*)(this_ + 0x254) = 0;
    ((JGeometry::TVec3f*)(this_ + 0x238))->set(*(f32*)(this_ + DMTW_CENTER_X), 384.0f + *(f32*)(this_ + DMTW_SCREEN_Y) - 102.0f, 0.0f);
    *(f32*)(this_ + DMTW_SHAKE_Y) = 0.0f;
    *(f32*)(this_ + DMTW_SHAKE_X) = 0.0f;
    for (s32 i = 0; i < 6; i++) {
        f32 sn = JMASSin(lbl_804650D4[i]);
        f32 cs = JMASCos(lbl_804650D4[i]);
        JGeometry::TVec3f& partPos = *(JGeometry::TVec3f*)(this_ + 0x25c + i * 12);
        s32 kind = lbl_804650B0[i];
        partPos = *(JGeometry::TVec3f*)(this_ + 0xc) + JGeometry::TVec3f(55.0f * cs, 35.0f * sn, 0.0f);
        *(s32*)(this_ + 0x2a4 + i * 4) = kind;
    }
    *(s32*)(this_ + 0x2bc) = 0;
    *(s32*)(this_ + 0x2c0) = 8;
    *(s32*)(this_ + 0x2c4) = 0;
    *(f32*)(this_ + 0x60) = -8.0f;
    *(f32*)(this_ + 0x64) = -8.0f;
    *(f32*)(this_ + 0x68) = 8.0f;
    *(f32*)(this_ + 0x6c) = 8.0f;
    u32 bgm = *(u32*)(gSoundMgr + SOUND_CURRENT_BGM);
    if (bgm != 0x100001c) {
        Sound_StopBgm(gSoundMgr, 0x3c);
        *(s32*)(this_ + 0x258) = 0x3c;
    }
    clearDmtwEffects(this_);
    fn_80119998(getInstance__10ScreenFadeFv(), 0x96, 0, 0, 0, 0, 0x6e, 0);
    *(s32*)(this_ + 0x250) = 0x3c;
    centerX = *(f32*)(this_ + 0x238);
    centerY = *(f32*)(this_ + 0x23c);
    radius = *(f32*)(this_ + 0x248);
    top = centerY - radius;
    bottom = centerY + radius;
    camera = *(u8**)((u8*)gGraphicsMgr + 0x24);
    camera[0x179] = 1;
    camera = *(u8**)((u8*)gGraphicsMgr + 0x24);
    if (camera[0x840] == 0) {
        camera[0x840] = 1;
        *(f32*)(camera + 0x844) = centerX;
        *(f32*)(camera + 0x848) = top;
        *(f32*)(camera + 0x84c) = centerX;
        *(f32*)(camera + 0x850) = bottom;
        *(f32*)(camera + 0x854) = 1.0f;
        *(f32*)(camera + 0x1d4) = -1.0f;
        *(f32*)(camera + 0x1d8) = -1.0f;
    }
#if defined(VERSION_G4SP01)
    *(void**)(this_ + 0x3b8) = 0;
    *(void**)(this_ + 0x3b8) = GetParticleSystem();
#endif
}
#include "JSystem/JAudio/JASFakeMatchFSA.h"
#include "JSystem/JMath/JMath.h"
