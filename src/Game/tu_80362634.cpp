

#include "types.h"
extern "C" u32 lbl_804ADB60[];


extern "C" f32 lbl_80542B80;
extern "C" f32 lbl_80542B84;
// Animation and behaviour tables (.rodata 0x80474320-0x80474A5C). They are file-local:
// fn_80365B5C reaches them through one pooled base address.
static const s32 lbl_80474320[76] = {
    0x3ac, 0x3b0, 0x3a8, 0x3a4, 0x39c, 0x3a0, 0x398, 0x394, 0x3c0, 0x3ba, 0x3b4, 0x3c6,
    0x436, 0x438, 0x434, 0x432, 0x484, 0x486, 0x482, 0x480, 0x490, 0x492, 0x48e, 0x48c,
    0x49c, 0x49e, 0x49a, 0x498, 0x4aa, 0x4ac, 0x4a8, 0x4a6, 0x4bc, 0x4be, 0x4ba, 0x4b8,
    0x4ca, 0x4cc, 0x4c8, 0x4c6, 0x4d8, 0x4da, 0x4d6, 0x4d4, 0x4e6, 0x4e8, 0x4e4, 0x4e2,
    0x4f4, 0x4f6, 0x4f2, 0x4f0, 0x502, 0x504, 0x500, 0x4fe, 0x50e, 0x510, 0x50c, 0x50a,
    0x51a, 0x51c, 0x518, 0x516, 0x528, 0x52a, 0x526, 0x524, 0x534, 0x536, 0x532, 0x530,
    0x382, 0x384, 0x380, 0x37e,
};
static const s32 lbl_80474450[42] = {
    20, 2, 20, 2, 12, 2, 15, 0, 15, 0, 15, 0, 15, 0, 15, 0, 15, 0, 15, 0, 15, 0,
    15, 0, 15, 0, 15, 0, 15, 0, 15, 0, 15, 0, 20, 0, 20, 0, 20, 0, 15, 2,
};
static const f32 lbl_804744F8[5] = {80.0f, 80.0f, 224.0f, 80.0f, 80.0f};
static const f32 lbl_8047450C[5] = {112.0f, 80.0f, 160.0f, 80.0f, 112.0f};
static const f32 lbl_80474520[5] = {144.0f, 80.0f, 96.0f, 80.0f, 144.0f};
static const f32 lbl_80474534[5] = {176.0f, 80.0f, 32.0f, 80.0f, 176.0f};
static const s32 lbl_80474548[20] = {
    0x353, 0x356, 0x350, 0x34d, 0x388, 0x38b, 0x385, 0x382, 0x361, 0x364,
    0x35e, 0x35b, 0x36f, 0x372, 0x36c, 0x369, 0x34b, 0x388, 0x359, 0x367,
};
static const s32 lbl_80474598[4] = {6, 9, 3, 0};
static const s32 lbl_804745A8[4] = {0x38e, 0x391, 0x38b, 0x388};
static const s32 lbl_804745B8[125] = {
    0x3c0, 0x3ba, 0x3b4, 0x3c6, 0x2c4, 0x2c6, 0x2c2, 0x2c0, 0x100, 0x102, 0xfe, 0xfc,
    0xf0, 0xf2, 0xee, 0xec, 0xf8, 0xfa, 0xf6, 0xf4, 0xd3, 0xdb, 0xcb, 0xc3,
    0x386, 0x347, 0x3ce, 0x3d0, 0x37a, 0x37c, 0x37f, 0x3c8, 0x3ca, 0x3cc, 0x3d2, 0x3d4,
    0x3d7, 0x3da, 0x398, 0x3fa, 0x34a, 0x3f9, 0x3fb, 0x2d6, 0x2d8, 0x2d4, 0x2d2, 0x2ea,
    0x2ec, 0x2e8, 0x2e6, 0x87, 0x8b, 0x83, 0x7f, 0x77, 0x7b, 0x73, 0x6f, 0x53,
    0x56, 0x50, 0x4d, 0x436, 0x438, 0x434, 0x432, 0x478, 0x47c, 0x484, 0x486, 0x482,
    0x480, 0x490, 0x492, 0x48e, 0x48c, 0x49c, 0x49e, 0x49a, 0x498, 0x4aa, 0x4ac, 0x4a8,
    0x4a6, 0x4bc, 0x4be, 0x4ba, 0x4b8, 0x4ca, 0x4cc, 0x4c8, 0x4c6, 0x4d8, 0x4da, 0x4d6,
    0x4d4, 0x4e6, 0x4e8, 0x4e4, 0x4e2, 0x4f4, 0x4f6, 0x4f2, 0x4f0, 0x502, 0x504, 0x500,
    0x4fe, 0x50e, 0x510, 0x50c, 0x50a, 0x51a, 0x51c, 0x518, 0x516, 0x528, 0x52a, 0x526,
    0x524, 0x534, 0x536, 0x532, 0x530,
};
static const s32 lbl_804747AC[25] = {
    0x120, 0x122, 0x125, 0x124, 0x126, 0x128, 0x12b, 0x12a, 0x12c, 0x132, 0x138, 0x13a, 0x146,
    0x148, 0x14a, 0x14c, 0x152, 0x154, 0x130, 0x475, 0x382, 0x384, 0x380, 0x37e, 0x537,
};
static const s8 lbl_80474810[12] = {8, 8, 8, 8, 8, 8, 8, 8, -1, 0, 0, 0};
static const s8 lbl_8047481C[24] = {5, 5, 5, 5, 5, 5, 5, 5, 10, 15, 15, 5, 5, 5, 5, 5, 5, 5, 5, 10, 15, 15, -1, 0};
static const s8 lbl_80474834[12] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 0, 0, 0};
static const s8 lbl_80474840[24] = {0, 1, 0, 1, 0, 1, 0, 1, 0, 3, 2, 4, 5, 4, 5, 4, 5, 4, 5, 4, 3, 2, 0, 0};
static const s32 lbl_80474858[4] = {0x3bf, 0x3c2, 0x3bc, 0x3b9};
static const s8 lbl_80474868[0x80] = {
    0, 0, 0, 0, 13, 13, 13, 13, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 2, 2, 2, 2, 1, 3, 4, 4, 8, 5, 5, 8,
    6, 6, 8, 7, 7, 9, 10, 10, 10, 10, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 11, 11, 11, 11, 11, 11, 11, 11, 12, 12, 12, 12, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0,
};
static const s8 lbl_804748E8[0x2c] = {
    8, 8, 10, 10, 8, 8, 10, 10, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 0, 8, 8, 8, 8, 8, 0, 0, 0, 3, 2, 8, 4,
    2, 4, 2, 4, 2, 22, 1, 2, 4, 2, 0, 0,
};
static const s8 lbl_80474914[0x80] = {
    0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 2, 2, 2, 2, 1, 3, 1, 1, 1, 3, 3, 1,
    3, 3, 1, 3, 3, 4, 5, 5, 5, 5, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 6, 6, 6, 6, 6, 6, 6, 6, 7, 7, 7, 7, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0,
};
static const s8 lbl_80474994[0x1c] = {
    1, 1, 5, 5, 1, 1, 5, 5, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 0, 1, 1, 1, 1, 1, 0, 0, 0,
};
static const s8 lbl_804749B0[0x80] = {
    2, 2, 2, 2, 2, 2, 2, 2, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 2, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};
static const s8 lbl_80474A30[0x1c] = {
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 0, 2, 2, 2, 2, 0, 0, 0, 0,
};
static const f32 lbl_80474A4C[4] = {0.9f, 1.0f, 0.8f, 0.7f};
extern "C" const s32 lbl_80474BC4[];
#include "JSystem/JGeometry/Vec.h"
extern "C" const s32 lbl_80474A5C[];
#include "JSystem/JMath/JMath.h"
#include "Game/ItemBase.h"
#define GAME_ACTOR_USE_SDK_VEC
#include "Game/Actor.h"
#include "Game/Etc.h"

struct Anim80363880 {
    char pad[0x268];
    s32 frame;
    s32 animation;
    s8* durations;
    s8* frames;
};

struct ActorList80362634 {
    u32 pad[2];
    char* actors[0x400];
    s32 count;
    char* getActor(const s32& index) { return actors[index]; }
    s32 getCount() const { return count; }
};

extern "C" void Actor_DrawSprite(void* this_, const char* name, s32 id, s32 a, s32 b, f32 s0, f32 s1);
extern "C" const char lbl_80474BFC[];
extern "C" const f32 sEtcOne;

extern "C" void* GetParticleSystem(void);
extern "C" void* GetActorPool(void);
extern "C" u8 Actor_ResolveTerrainCollision(void* this_, s32 a, s32 b);
extern "C" const s32 lbl_80474B58[];
extern "C" const s32 lbl_80474B68[];
extern "C" f32 lbl_80542B28;
extern "C" f32 lbl_80542B50;
extern "C" f32 lbl_80542B58;
extern "C" f32 lbl_80542BBC;
extern "C" f32 lbl_80542BC0;
extern "C" void forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(void* mgr, void* emitter);
extern "C" void* Archive10_GetResource(u32 type, const char* name);
extern "C" void Sprite_DrawTexture(void* mgr, void* pos, void* tex, void* prm);
extern "C" void* gGraphicsMgr;
extern "C" const char lbl_80474C10[];
extern "C" const s32 lbl_80474B88[];
extern "C" const s32 lbl_80474BA0[];
extern "C" const s32 lbl_80474320[];
extern "C" f32 sEtcNegativeOne;
extern "C" f32 lbl_80542B60;
extern "C" f32 lbl_80542B64;
extern "C" f32 lbl_80542B68;
extern "C" f32 lbl_80542B6C;
extern "C" f32 lbl_80542B70;
extern "C" void* SpawnParticleEffect(u32 id, void* pos, f32 scale, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
extern "C" void* getInstance__10ScreenFadeFv(void);
extern "C" void fn_80119958(void);
extern "C" s32 PlayerIndexToPadChannel(s32);
extern "C" u32 Pad_GetTriggeredButtons(void*, s32, u32);
extern void* gPadState;
extern void* gGameContext;
extern "C" void fn_8013670C(void*, s32);
extern "C" const u16 lbl_80542AF0[4];
extern "C" f32 lbl_80542AF8;
extern "C" f32 lbl_80542AFC;
extern "C" f32 lbl_80542B00;
extern "C" f32 lbl_80542B04;
extern "C" f32 lbl_80542B08;

struct EtcEmitters {
    u8 unk_0x0[0x304];
    void* mEmitterA;       // 0x304
    void* mEmitterB;       // 0x308
    void* mRoomEmitters[4]; // 0x30C
};

static inline void fn_80362C44_deleteEmitter(void*& emitter) {
    if (emitter != NULL) {
        void* mgr = *(void**)((char*)GetParticleSystem() + 0xc);
        forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(mgr, emitter);
        emitter = NULL;
    }
}

typedef void* (*CreateEffectFunc)(u32 room, void* pos, u32 id, s32 a, s32 b, s32 c, s32 d, s32 e, f32 scale);

// Replaces each of the room's four looping emitters with its ending effect.
static inline void fn_80362C44_endRoomEmitters(EtcEmitters* self, void* pos) {
    for (int i = 0; i < 4; i++) {
        ((CreateEffectFunc)SpawnParticleEffect)(0, pos, lbl_80542AF0[i], 0, 0, 0, 0, 1, 1.0f);
        fn_80362C44_deleteEmitter(self->mRoomEmitters[i]);
    }
}

static u32 fn_80362C44_findPlayer() {
    for (s32 i = 0; i < 4; i++) {
        u32 found = Pad_GetTriggeredButtons(gPadState, PlayerIndexToPadChannel(i), 0x100);
        if (found != 0) {
            return found;
        }
    }
    return 0;
}

struct Unk80365AB8 {
    void fn_803653EC();
    void fn_80365274();
    void fn_80365220();
    void fn_8036509C();
    void fn_80364F60();
    void fn_80364D0C();
    void Etc_UpdatePathAnimation();
    void fn_80364900();
    void fn_803645B4();
    void Etc_SpawnFallingRupee();
    void fn_80363FFC_walkAroundCircle();
    void fn_80363F7C();
    void fn_80363880();
    void fn_80363664();
    void Etc_WanderAroundHome();
    void fn_8036335C();
    void fn_80362C44();
    void fn_80364F00();
    void fn_80362B74();
    void Etc_DrawSprite();
    void fn_80362B14();
    void Etc_DrawFlippingSprite();
};
typedef void (Unk80365AB8::*Unk80365AB8Func)();

// Update handlers, indexed by the kind at +0x234.
Unk80365AB8Func lbl_804ADC38[18] = {
    &Unk80365AB8::fn_803653EC,
    &Unk80365AB8::fn_80365274,
    &Unk80365AB8::fn_80365220,
    &Unk80365AB8::fn_8036509C,
    &Unk80365AB8::fn_80364F60,
    &Unk80365AB8::fn_80364D0C,
    &Unk80365AB8::Etc_UpdatePathAnimation,
    &Unk80365AB8::fn_80364900,
    &Unk80365AB8::fn_803645B4,
    &Unk80365AB8::Etc_SpawnFallingRupee,
    &Unk80365AB8::fn_80363FFC_walkAroundCircle,
    &Unk80365AB8::fn_80363F7C,
    &Unk80365AB8::fn_80363880,
    &Unk80365AB8::fn_80363664,
    &Unk80365AB8::Etc_WanderAroundHome,
    &Unk80365AB8::fn_8036335C,
    &Unk80365AB8::fn_80362C44,
    &Unk80365AB8::fn_80364F00,
};

// Draw handlers, indexed by the same kind.
Unk80365AB8Func lbl_804ADDE8[18] = {
    &Unk80365AB8::fn_80362B74,
    &Unk80365AB8::Etc_DrawSprite,
    &Unk80365AB8::fn_80362B14,
    &Unk80365AB8::Etc_DrawSprite,
    &Unk80365AB8::Etc_DrawSprite,
    &Unk80365AB8::Etc_DrawSprite,
    &Unk80365AB8::Etc_DrawSprite,
    &Unk80365AB8::Etc_DrawFlippingSprite,
    &Unk80365AB8::Etc_DrawSprite,
    &Unk80365AB8::Etc_DrawSprite,
    &Unk80365AB8::Etc_DrawSprite,
    &Unk80365AB8::Etc_DrawSprite,
    &Unk80365AB8::Etc_DrawSprite,
    &Unk80365AB8::Etc_DrawSprite,
    &Unk80365AB8::Etc_DrawSprite,
    &Unk80365AB8::Etc_DrawSprite,
    &Unk80365AB8::Etc_DrawSprite,
    &Unk80365AB8::Etc_DrawSprite,
};

extern "C" const s8 lbl_80542A80[];
extern "C" const s8 lbl_80542A84[];
extern "C" const s8 lbl_80542A88[];
extern "C" const s8 lbl_80542A90[];
extern "C" const s8 lbl_80542A94[];
extern "C" const s8 lbl_80542A9C[];
extern "C" const s8 lbl_80542AA0[];
extern "C" const s8 lbl_80542AA8[];
extern "C" const s8 lbl_80542AAC[];
extern "C" const s8 lbl_80542AB0[];
extern "C" const s8 lbl_80542AB4[];
extern "C" const s8 lbl_80542ABC[];
extern "C" const s8 lbl_80542AC0[];
extern "C" const s8 lbl_80542AC4[];
extern "C" const s8 lbl_80542ACC[];
extern "C" u8 lbl_80542AC8[4];

// Bounce heights of kind 6, by variant.
static const f32* sBounceTables[4] = {
    lbl_804744F8, lbl_8047450C, lbl_80474520, lbl_80474534,
};

// Frame durations and frame numbers of the looping animations.
static const s8* sAnimDurations[14] = {
    lbl_80542A80, lbl_80542A84, lbl_80474810, lbl_80542A88, lbl_80542A90, lbl_80542A94, lbl_80542A9C,
    lbl_80542AA0, lbl_80542AA8, lbl_8047481C, lbl_80542AAC, lbl_80542AB0, lbl_80542AB4, lbl_80542ABC,
};
static const s8* sAnimFrames[8] = {
    lbl_80542AC0, lbl_80542AC4, lbl_80474834, (const s8*)lbl_80542AC8, lbl_80474840, lbl_80542ACC,
};

// Velocities by the direction at +0x23c.
static JGeometry::TVec3<f32> sWalkVelocities[4] = {
    JGeometry::TVec3<f32>(0.0f, 1.3f, 0.0f),
    JGeometry::TVec3<f32>(0.0f, -1.3f, 0.0f),
    JGeometry::TVec3<f32>(-1.3f, 0.0f, 0.0f),
    JGeometry::TVec3<f32>(1.3f, 0.0f, 0.0f),
};
static JGeometry::TVec3<f32> sSlowVelocities[4] = {
    JGeometry::TVec3<f32>(0.0f, 0.3f, 0.0f),
    JGeometry::TVec3<f32>(0.0f, -0.3f, 0.0f),
    JGeometry::TVec3<f32>(-0.3f, 0.0f, 0.0f),
    JGeometry::TVec3<f32>(0.3f, 0.0f, 0.0f),
};
static JGeometry::TVec3<f32> sUnitVelocities[4] = {
    JGeometry::TVec3<f32>(0.0f, 1.0f, 0.0f),
    JGeometry::TVec3<f32>(0.0f, -1.0f, 0.0f),
    JGeometry::TVec3<f32>(-1.0f, 0.0f, 0.0f),
    JGeometry::TVec3<f32>(1.0f, 0.0f, 0.0f),
};
extern "C" f32 lbl_80542BD4;
extern "C" f32 sEtcZero;
extern "C" f32 lbl_80542BC4;
extern "C" f32 lbl_80542B8C;
extern "C" f32 lbl_80542BC8;
extern "C" f32 lbl_80542B54;
extern "C" const f32 lbl_80542B20;
extern "C" f32 lbl_80542B24;
extern "C" f32 lbl_80542B28;
extern "C" f32 lbl_80542B2C;
extern "C" f32 lbl_80542B30;
extern "C" f32 lbl_80542B34;
extern "C" f32 lbl_80542B38;
extern "C" f32 lbl_80542B3C;
extern "C" f32 lbl_80542B40;
extern "C" f32 lbl_80542B44;
extern "C" f32 lbl_80542B48;
extern "C" const f32 lbl_80542B4C;
extern "C" f32 lbl_80542BB4;
extern "C" f32 lbl_80542BB8;
extern "C" void* GetActorPool(void);
extern "C" s32 RandomInt(s32 n);
extern "C" s32 Actor_CreateByID(void* mgr, u32 name, u32 id, f32* pos, u32 arg5, s32 arg6, s32 arg7);



static bool fn_80364340_isBadPos(Vec* p, Vec& v1);

static inline bool fn_80365B5C_isBadPos(Vec* p) {
    Vec check;
    return fn_80364340_isBadPos(p, check);
}

static bool fn_80364340_isBadPos(Vec* p, Vec& v1) {
    f32 y;
    f32 x = p->x;
    if (x < lbl_80542B20 || x > lbl_80542B24) {
        return true;
    }
    y = p->y;
    if (y < lbl_80542B28 || y > lbl_80542B2C) {
        return true;
    }
    if (x + y < lbl_80542B30) {
        return true;
    }
    if (x > lbl_80542B34 && y < lbl_80542B38) {
        return true;
    }
    v1.x = lbl_80542B3C;
    v1.y = lbl_80542B38;
    v1.z = sEtcZero;
    if (PSVECDistance(p, &v1) < lbl_80542B40) {
        return true;
    }
    v1.x = lbl_80542B44;
    v1.y = lbl_80542B48;
    v1.z = sEtcZero;
    if (PSVECDistance(p, &v1) < lbl_80542B40) {
        return true;
    }
    return false;
}


extern "C" const s32 lbl_80474A98[];
extern "C" const s32 lbl_80474AD8[];
extern "C" const s32 lbl_80474858[];
extern "C" u8 lbl_80542AD8[8];
extern "C" u8 lbl_80542AC8[4];
extern "C" f32 lbl_80542B88;
extern "C" f32 lbl_80542B90;

static void fn_80363880_reset(char* self) {
    *(s32*)(self + 0x24c) = -1;
    f32 zero = 0.0f;
    *(f32*)(self + 0x44) = zero;
    *(f32*)(self + 0x40) = zero;
    *(f32*)(self + 0x3c) = zero;
    *(s32*)(self + 0x264) = 1;
    *(s32*)(self + 0x268) = 0;
    *(s32*)(self + 0x248) = 0x20;
}

static s32 fn_80363880_quadrant(u16 a) {
    if (a >= 0x2000 && a < 0x6000) {
        return 0;
    }
    if (a >= 0x6000 && a < 0xa000) {
        return 2;
    }
    if (a >= 0xa000 && a < 0xe000) {
        return 1;
    }
    return 3;
}

static void fn_80363880_aim(char* self, f32 dy, f32 dx, const f32 speed) {
    f32 angle = JMath::atanTable_.atan2_(dy, dx);
    f32 value = speed;
    *(s16*)(self + 0x240) = (s16)(s32)(angle * lbl_80542B50);
    *(f32*)(self + 0x3c) = value * JMath::sincosTable_.mTable[(u16)*(s16*)(self + 0x240) >> 5].second;
    *(f32*)(self + 0x40) = value * JMath::sincosTable_.mTable[(u16)*(s16*)(self + 0x240) >> 5].first;
}

static void fn_80363880_setQuadrant(char* self) {
    f32 ang = JMath::atanTable_.atan2_(*(f32*)(self + 0x40), *(f32*)(self + 0x3c));
    u16 a = (u16)(s32)(ang * lbl_80542B50);
    if (a >= 0x2000 && a < 0x6000) *(s32*)(self + 0x23c) = 0;
    else if (a >= 0x6000 && a < 0xa000) *(s32*)(self + 0x23c) = 2;
    else if (a >= 0xa000 && a < 0xe000) *(s32*)(self + 0x23c) = 1;
    else *(s32*)(self + 0x23c) = 3;
    *(s32*)(self + 0x26c) = lbl_80474858[*(s32*)(self + 0x23c)];
}

extern "C" void fn_80362634(char* self) {
    if (*(void**)(self + 0x300) != NULL) {
        void* mgr = *(void**)((char*)GetParticleSystem() + 0xc);
        forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(mgr, *(void**)(self + 0x300));
        *(void**)(self + 0x300) = NULL;
    }
}

#pragma opt_propagation off
// Default draw handler for EETC (ending/credits NPC) actors. Configures sprite
// layering, Z-compare, translucency, and optional horizontal flip, then draws
// the current frame from the actor's selected enemy SOB sprite bank.
extern "C" void Etc_DrawSprite(char* self) {
    enum {
        OFF_KIND = 0x234,
        OFF_SUBTYPE = 0x238,
        OFF_SPRITE_BANK = 0x258,
        OFF_ANIM_FRAME = 0x264,
        OFF_BASE_FRAME = 0x26c,
        OFF_FLIP_X = 0x278,
        RODATA_ENEMY_GC_SOB = 0x8b4,    // "enemy_gc_sob.bin"
        RODATA_ENEMY_BOTH_SOB = 0x8c8,  // "enemy_both_sob.bin"
        RODATA_ENEMY_BOTH2_SOB = 0x8dc, // "enemy_both2_sob.bin"
        SHADOW_SPRITE = 7,
        TRANSLUCENT_ALPHA = 0x66
    };
    const char* rodataBase = (const char*)lbl_80474320;
    DrawRec drawRec;
    f32 flipMtx[12];

    drawRec.b1f = 0;

    if (*(s32*)(self + OFF_KIND) == 0x10 || *(s32*)(self + OFF_KIND) == 8) {
        drawRec.mSubLayer = 1;
    }
    if (*(s32*)(self + OFF_KIND) == 4) {
        if (*(s32*)(self + OFF_SUBTYPE) == 0x1d || *(s32*)(self + OFF_SUBTYPE) == 0x1e) {
            drawRec.b26 = 0;
        }
        if (*(s32*)(self + OFF_SUBTYPE) >= 0x26 && *(s32*)(self + OFF_SUBTYPE) <= 0x29) {
            *((u8*)&drawRec.w10 + 3) = TRANSLUCENT_ALPHA;
        }
    }
    if (*(u8*)(self + OFF_FLIP_X) == 1) {
        f32 one;
        f32 negOne;
        f32 zero;
        zero = sEtcZero;
        one = sEtcOne;
        negOne = sEtcNegativeOne;
        flipMtx[3] = zero;  flipMtx[7] = zero;  flipMtx[11] = zero;
        flipMtx[0] = negOne; flipMtx[1] = zero;  flipMtx[2] = zero;
        flipMtx[4] = zero;  flipMtx[5] = one;   flipMtx[6] = zero;
        flipMtx[8] = zero;  flipMtx[9] = zero;  flipMtx[10] = one;
        drawRec.mMatrix = flipMtx;
    }
    if (*(s32*)(self + OFF_SPRITE_BANK) == 0) {
        Actor_DrawSprite(self, rodataBase + RODATA_ENEMY_GC_SOB, *(s32*)(self + OFF_BASE_FRAME) + *(s32*)(self + OFF_ANIM_FRAME), (s32)&drawRec, SHADOW_SPRITE, sEtcOne, sEtcOne);
    } else if (*(s32*)(self + OFF_SPRITE_BANK) == 1) {
        Actor_DrawSprite(self, rodataBase + RODATA_ENEMY_BOTH_SOB, *(s32*)(self + OFF_BASE_FRAME) + *(s32*)(self + OFF_ANIM_FRAME), (s32)&drawRec, SHADOW_SPRITE, sEtcOne, sEtcOne);
    } else if (*(s32*)(self + OFF_SPRITE_BANK) == 2) {
        Actor_DrawSprite(self, rodataBase + RODATA_ENEMY_BOTH2_SOB, *(s32*)(self + OFF_BASE_FRAME) + *(s32*)(self + OFF_ANIM_FRAME), (s32)&drawRec, SHADOW_SPRITE, sEtcOne, sEtcOne);
    }
}
#pragma opt_propagation reset
extern "C" f32 sEtcFlipYOffsets[];
extern "C" const char sEtcEnemySpriteFiles[];
extern "C" void Actor_DrawShadow(s32 idx, f32* pos, u8* p3, u32 mask, u8* p5, u32 p6, u8* p7);
#pragma opt_propagation off
// Flip and offset the last three frames, then draw the shadow at the original position.
extern "C" void Etc_DrawFlippingSprite(char* self) {
    EtcSpriteActor* actor = (EtcSpriteActor*)self;
    JGeometry::TVec3<f32> savedPos = *(JGeometry::TVec3<f32>*)&actor->mPos;
    Mtx shadowMtx;
    DrawRec draw;
    Mtx flipMtx;

    if ((actor->mFrame & EtcSpriteActor::FrameMask) >= EtcSpriteActor::FirstFlipFrame) {
        f32 one;
        f32 zero;
        one = sEtcOne;
        zero = sEtcZero;
        flipMtx[0][3] = zero; flipMtx[1][3] = zero; flipMtx[2][3] = zero;
        flipMtx[0][0] = one;  flipMtx[0][1] = zero; flipMtx[0][2] = zero;
        flipMtx[1][0] = zero; flipMtx[1][1] = one;  flipMtx[1][2] = zero;
        flipMtx[2][0] = zero; flipMtx[2][1] = zero; flipMtx[2][2] = sEtcNegativeOne;
        draw.mMatrix = flipMtx;
        actor->mPos.y -= sEtcFlipYOffsets[(actor->mFrame & EtcSpriteActor::FrameMask) - EtcSpriteActor::FirstFlipFrame];
    }
    Actor_DrawSprite(self, sEtcEnemySpriteFiles, actor->mAnimation + actor->mSpriteOffset,
                     (s32)&draw, -1, sEtcOne, sEtcOne);
    *(JGeometry::TVec3<f32>*)&actor->mPos = savedPos;

    shadowMtx[0][0] = sEtcOne; shadowMtx[0][1] = sEtcZero; shadowMtx[0][2] = sEtcZero;
    shadowMtx[1][0] = sEtcZero; shadowMtx[1][1] = sEtcOne; shadowMtx[1][2] = sEtcZero;
    shadowMtx[2][0] = sEtcZero; shadowMtx[2][1] = sEtcZero; shadowMtx[2][2] = sEtcOne;
    draw.mMatrix = shadowMtx;
    s32 spriteId = actor->mAnimation + actor->mSpriteOffset;
    if (actor->field_138 == 0) {
        Actor_DrawShadow(actor->mRoom, (f32*)&actor->mPos, (u8*)&draw, 7,
                         (u8*)sEtcEnemySpriteFiles, spriteId, 0);
    }
}
#pragma opt_propagation reset
extern "C" void fn_80362B14(char* self) {
    void* tex = Archive10_GetResource(0x54494d47, lbl_80474C10);
    if (*(s32*)(self + 4) < 8) {
        Sprite_DrawTexture(*(void**)((char*)gGraphicsMgr + 0x20), self + 0xc, tex, NULL);
    }
}

extern "C" void fn_80362B74(char* self) {
    Vec saved;
    s32 i;
    Actor_DrawSprite(self, lbl_80474BFC, *(s32*)(self + 0x26c) + *(s32*)(self + 0x264), 0, 7, 1.0f, 1.0f);
    JGeometry::setTVec3f((f32*)(self + 0xc), (f32*)&saved);
    for (i = 0; i < 3; i++) {
        JGeometry::setTVec3f((f32*)(self + 0x27c + i * 0xc), (f32*)(self + 0xc));
        Actor_DrawSprite(self, lbl_80474BFC, *(s32*)(self + 0x2e8 + i * 4) + *(s32*)(self + 0x264), 0, 7, 1.0f, 1.0f);
    }
    JGeometry::setTVec3f((f32*)&saved, (f32*)(self + 0xc));
}

extern "C" void fn_80362C44(char* self) {
    JGeometry::TVec3<f32> pos = *(JGeometry::TVec3<f32>*)(self + 0xc);
    BOOL handled = FALSE;
    switch (*(u32*)(self + 0x238)) {
    case 0:
        if (*(s32*)(self + 0x248) == 0) {
            *(s32*)(self + 0x26c) = 0x9b;
            *(s32*)(self + 0x25c) = *(s32*)(self + 0x260);
            *(f32*)(self + 0x3c) = 0.6f;
            *(f32*)(self + 0x40) = 0.0f;
            *(f32*)(self + 0x44) = 0.0f;
            *(f32*)(self + 0x2f8) = 0.0f;
            (*(s32*)(self + 0x238))++;
        }
        break;
    case 1:
        ((JGeometry::TVec3<f32>*)(self + 0xc))->add(*(JGeometry::TVec3<f32>*)(self + 0x3c));
        if (*(s32*)(self + 0x25c) == 0) {
            *(s32*)(self + 0x25c) = *(s32*)(self + 0x260);
            (*(s32*)(self + 0x264))++;
            *(s32*)(self + 0x264) &= 7;
        }
        *(f32*)(self + 0x2f8) += *(f32*)(self + 0x3c);
        if (*(f32*)(self + 0x2f8) >= 160.0f) {
            (*(s32*)(self + 0x238))++;
            *(f32*)(self + 0x3c) = 0.0f;
            *(f32*)(self + 0x40) = -0.6f;
            *(f32*)(self + 0x44) = 0.0f;
            *(s32*)(self + 0x26c) = 0xb3;
            *(f32*)(self + 0x2f8) = 0.0f;
        }
        break;
    case 2:
        ((JGeometry::TVec3<f32>*)(self + 0xc))->add(*(JGeometry::TVec3<f32>*)(self + 0x3c));
        if (*(s32*)(self + 0x25c) == 0) {
            *(s32*)(self + 0x25c) = *(s32*)(self + 0x260);
            (*(s32*)(self + 0x264))++;
            *(s32*)(self + 0x264) &= 7;
        }
        *(f32*)(self + 0x2f8) += JMAAbs(*(f32*)(self + 0x40));
        if (*(f32*)(self + 0x2f8) >= 160.0f) {
            (*(s32*)(self + 0x238))++;
            *(f32*)(self + 0x44) = 0.0f;
            *(f32*)(self + 0x40) = 0.0f;
            *(f32*)(self + 0x3c) = 0.0f;
            *(s32*)(self + 0x264) = 0;
            *(s32*)(self + 0x248) = 0x3c;
        }
        break;
    case 3:
        if (*(s32*)(self + 0x248) == 0) {
            *(s32*)(self + 0x248) = 0x5c;
            *(u8*)(*(char**)(self + 0x2fc) + 0x294) = 1;
            (*(s32*)(self + 0x238))++;
        }
        break;
    case 4:
        if (*(s32*)(self + 0x248) != 0) {
            if (*(s32*)(self + 0x248) >= 0x3c) {
                pos.y -= (f32)(0x20 - (*(s32*)(self + 0x248) - 0x3c));
            } else {
                pos.y -= 32.0f;
            }
            if (*(s32*)(self + 0x248) == 1) {
                *(f32*)(self + 0x3c) = 0.0f;
                *(f32*)(self + 0x40) = -0.4f;
                *(f32*)(self + 0x44) = 0.0f;
                *(s32*)(self + 0x26c) = 0xb3;
                *(f32*)(self + 0x2f8) = 0.0f;
            }
            break;
        }
        ((JGeometry::TVec3<f32>*)(self + 0xc))->add(*(JGeometry::TVec3<f32>*)(self + 0x3c));
        if (*(s32*)(self + 0x25c) == 0) {
            *(s32*)(self + 0x25c) = *(s32*)(self + 0x260);
            (*(s32*)(self + 0x264))++;
            *(s32*)(self + 0x264) &= 7;
        }
        handled = TRUE;
        *(f32*)(self + 0x2f8) += JMAAbs(*(f32*)(self + 0x40));
        if (*(f32*)(self + 0x2f8) >= 80.0f) {
            JGeometry::TVec3<f32> v;
            *(s32*)(self + 0x248) = 0x12c;
            *(f32*)(self + 0x250) = *(u8*)(*(char**)((char*)gGraphicsMgr + 0x2c) + 0xc);
            *(f32*)(self + 0x254) = *(f32*)(self + 0x250) / *(s32*)(self + 0x248);
            v.set(512.0f * (s32)(*(f32*)(self + 0xc) / 512.0f) + 256.0f,
                  384.0f * (s32)(*(f32*)(self + 0x10) / 384.0f) + 192.0f, 0.0f);
            fn_80362C44_endRoomEmitters((EtcEmitters*)self, &v);
            v.z = 0.0f;
            v.y = 0.0f;
            v.x = 0.0f;
            SpawnParticleEffect(0, &v, 1.0f, 0x55a, 0, 0, 0, 0, 1);
            SpawnParticleEffect(0, &v, 1.0f, 0x55b, 0, 0, 0, 0, 1);
            SpawnParticleEffect(0, &v, 1.0f, 0x55c, 0, 0, 0, 0, 1);
            SpawnParticleEffect(0, &v, 1.0f, 0x55d, 0, 0, 0, 0, 1);
            SpawnParticleEffect(0, &v, 1.0f, 0x55e, 0, 0, 0, 0, 1);
            *(void**)(self + 0x304) = SpawnParticleEffect(0, &v, 1.0f, 0x558, 0, 0, 0, 0, 1);
            *(void**)(self + 0x308) = SpawnParticleEffect(0, &v, 1.0f, 0x559, 0, 0, 0, 0, 1);
            (*(s32*)(self + 0x238))++;
        }
        break;
    case 5:
        handled = TRUE;
        if (*(f32*)(self + 0x250) > 0.0f) {
            *(f32*)(self + 0x250) -= *(f32*)(self + 0x254);
            if (*(f32*)(self + 0x250) <= 0.0f) {
                *(f32*)(self + 0x250) = 0.0f;
                *(f32*)(self + 0x254) = 0.0f;
            }
        }
        *(u8*)(*(char**)((char*)gGraphicsMgr + 0x2c) + 0xc) = (s32)*(f32*)(self + 0x250);
        if (*(s32*)(self + 0x248) == 0) {
            getInstance__10ScreenFadeFv();
            fn_80119958();
            *(u8*)(*(char**)((char*)gGraphicsMgr + 0x2c) + 0xc) = 0;
            (*(s32*)(self + 0x238))++;
            *(s32*)(self + 0x244) = 0;
            *(s32*)(self + 0x248) = 0x1f4;
        }
        break;
    case 6:
        (*(s32*)(self + 0x244))++;
        *(u8*)(*(char**)((char*)gGraphicsMgr + 0x2c) + 0xc) = 0;
        if (*(s32*)(self + 0x248) == 0) {
            handled = TRUE;
            if (fn_80362C44_findPlayer() != 0) {
                (*(s32*)(self + 0x238))++;
            }
        }
        break;
    case 7:
        *(u8*)(*(char**)((char*)gGraphicsMgr + 0x2c) + 0xc) = 0;
        handled = TRUE;
        forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(*(void**)((char*)GetParticleSystem() + 0xc), *(void**)(self + 0x304));
        forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(*(void**)((char*)GetParticleSystem() + 0xc), *(void**)(self + 0x308));
        fn_8013670C(gGameContext, 1);
        (*(s32*)(self + 0x238))++;
        break;
    default:
        *(u8*)(*(char**)((char*)gGraphicsMgr + 0x2c) + 0xc) = 0;
        handled = TRUE;
        break;
    }
    if (!handled) {
        *(JGeometry::TVec3<f32>*)(*(char**)(self + 0x2fc) + 0xc) = pos;
    }
}

extern "C" void fn_8036335C(void) {
}

// Random walk of a wandering 'etc' sprite: each time the move timer (0x248) runs out it
// either stops for 32 frames or turns 22.5 degrees and walks for 64 frames; when it gets
// too far from its home position (0x27c) it turns back toward it. While moving it picks
// the sprite set for its facing (0x23c) and steps the 4-frame walk animation.
extern "C" void Etc_WanderAroundHome(char* self) {
    if (*(s32*)(self + 0x248) == 0) {
        s32 choice = RandomInt(3);
        if (choice == 0) {
            f32 zero = sEtcZero;
            *(f32*)(self + 0x44) = zero;
            *(f32*)(self + 0x40) = zero;
            *(f32*)(self + 0x3c) = zero;
            *(s32*)(self + 0x264) = 0;
            *(s32*)(self + 0x268) = 0;
            *(s32*)(self + 0x248) = 0x20;
        } else {
            if (JMathInlineVEC::PSVECSquareMag((Vec*)(self + 0x3c)) <= lbl_80542B6C * *(f32*)__float_epsilon) {
                // Standing still: start off in a random direction.
                *(s16*)(self + 0x240) = RandomInt(0x10000);
            } else if (choice == 1) {
                *(s16*)(self + 0x240) += 0x1000;
            } else {
                *(s16*)(self + 0x240) -= 0x1000;
            }
            f32 speed = 0.3f;
            *(f32*)(self + 0x3c) = speed * JMath::sincosTable_.mTable[(u16)*(s16*)(self + 0x240) >> 5].second;
            *(f32*)(self + 0x40) = speed * JMath::sincosTable_.mTable[(u16)*(s16*)(self + 0x240) >> 5].first;
            *(s32*)(self + 0x248) = 0x40;
        }
    }
    if (PSVECDistance((Vec*)(self + 0xc), (Vec*)(self + 0x27c)) >= lbl_80542B84) {
        // Too far from home: head back.
        *(s32*)(self + 0x248) = 0x80;
        f32 heading = JMath::atanTable_.atan2_(*(f32*)(self + 0x280) - *(f32*)(self + 0x10), *(f32*)(self + 0x27c) - *(f32*)(self + 0xc));
        f32 speed = 0.3f;
        heading *= lbl_80542B50;
        *(s16*)(self + 0x240) = (s32)heading;
        *(f32*)(self + 0x3c) = speed * JMath::sincosTable_.mTable[(u16)*(s16*)(self + 0x240) >> 5].second;
        *(f32*)(self + 0x40) = speed * JMath::sincosTable_.mTable[(u16)*(s16*)(self + 0x240) >> 5].first;
    }
    if (!(JMathInlineVEC::PSVECSquareMag((Vec*)(self + 0x3c)) <= lbl_80542B6C * *(f32*)__float_epsilon)) {
        f32 heading = JMath::atanTable_.atan2_(*(f32*)(self + 0x40), *(f32*)(self + 0x3c));
        heading *= lbl_80542B50;
        u16 angle = (s32)heading;
        if (angle >= 0x2000 && angle < 0x6000) *(s32*)(self + 0x23c) = 0;
        else if (angle >= 0x6000 && angle < 0xa000) *(s32*)(self + 0x23c) = 2;
        else if (angle >= 0xa000 && angle < 0xe000) *(s32*)(self + 0x23c) = 1;
        else *(s32*)(self + 0x23c) = 3;
        *(s32*)(self + 0x26c) = lbl_804745A8[*(s32*)(self + 0x23c)];
        if (*(s32*)(self + 0x25c) == 0) {
            *(s32*)(self + 0x25c) = *(s32*)(self + 0x260);
            *(s32*)(self + 0x268) += 1;
            if (*(s32*)(self + 0x268) >= 4) *(s32*)(self + 0x268) = 0;
            *(s32*)(self + 0x264) = lbl_80474BC4[*(s32*)(self + 0x268)];
        }
        JMathInlineVEC::PSVECAdd((Vec*)(self + 0xc), (Vec*)(self + 0x3c), (Vec*)(self + 0xc));
    }
}

extern "C" f32 lbl_8050C088[];
extern "C" const s32 lbl_804745B8[];
extern "C" f32 lbl_80542B6C;
extern "C" int __float_epsilon[];
extern "C" void fn_80363664(char* self) {
    if (*(s32*)(self + 0x248) == 0) {
        if (JMathInlineVEC::PSVECSquareMag((Vec*)(self + 0x3c)) <= lbl_80542B6C * *(f32*)__float_epsilon) {
            s32 prev = *(s32*)(self + 0x26c);
            do {
                *(s32*)(self + 0x23c) = RandomInt(4);
                f32* v = &sUnitVelocities[*(s32*)(self + 0x23c)].x;
                *(f32*)(self + 0x3c) = v[0];
                *(f32*)(self + 0x40) = v[1];
                *(f32*)(self + 0x44) = v[2];
                *(s32*)(self + 0x248) = RandomInt(0x14) + 0x1e;
                *(s32*)(self + 0x26c) = lbl_804745B8[*(s32*)(self + 0x23c) + 0x14];
            } while (*(s32*)(self + 0x26c) == prev);
        } else {
            f32 zero = sEtcZero;
            *(f32*)(self + 0x44) = zero;
            *(f32*)(self + 0x40) = zero;
            *(f32*)(self + 0x3c) = zero;
            *(s32*)(self + 0x248) = RandomInt(0xa) + 0xf;
            *(s32*)(self + 0x264) = 0;
        }
    }
    if (JMathInlineVEC::PSVECSquareMag((Vec*)(self + 0x3c)) <= lbl_80542B6C * *(f32*)__float_epsilon) {
        return;
    }
    if (Actor_ResolveTerrainCollision(self, 0, 0)) {
        f32 zero = sEtcZero;
        *(f32*)(self + 0x44) = zero;
        *(f32*)(self + 0x40) = zero;
        *(f32*)(self + 0x3c) = zero;
        *(s32*)(self + 0x248) = RandomInt(0xa) + 0xf;
        *(s32*)(self + 0x264) = 0;
        return;
    }
    JMathInlineVEC::PSVECAdd((Vec*)(self + 0xc), (Vec*)(self + 0x3c), (Vec*)(self + 0xc));
    if (*(s32*)(self + 0x25c) != 0) {
        return;
    }
    *(s32*)(self + 0x268) += 1;
    if (*(s8*)(*(s8**)(self + 0x270) + *(s32*)(self + 0x268)) < 0) {
        *(s32*)(self + 0x268) = 0;
    }
    *(s32*)(self + 0x25c) = *(s8*)(*(s8**)(self + 0x270) + *(s32*)(self + 0x268));
    *(s32*)(self + 0x264) = *(s8*)(*(s8**)(self + 0x274) + *(s32*)(self + 0x268));
}

static inline void fn_80363880_findTarget(char* p) {
    char* item;
    s32 count = ((ActorList80362634*)GetActorPool())->count;
    for (s32 i = 0; i < count; i++) {
        item = ((ActorList80362634*)GetActorPool())->actors[i];
        if (item == NULL || *(int*)(item + 0x1a0) != 0x454f574c || *(u8*)(item + 0x11c) != 1 || *(int*)(item + 0x278) != 0) continue;
        if (!(PSVECDistance((Vec*)(p + 0xc), (Vec*)(item + 0xc)) < lbl_80542B4C)) break;
        *(int*)(p + 0x24c) = i;
        JGeometry::TVec3<f32> tgt(*(JGeometry::TVec3<f32>*)(item + 0xc));
        fn_80363880_aim(p, *(f32*)(item + 0x10) - *(f32*)(p + 0x10), *(f32*)(item + 0xc) - *(f32*)(p + 0xc), 0.8f);
        fn_80363880_setQuadrant(p);
        *(u8**)(p + 0x270) = lbl_80542AD8;
        *(u8**)(p + 0x274) = lbl_80542AC8;
        *(int*)(p + 0x25c) = *(s8*)*(u8**)(p + 0x270);
        *(int*)(p + 0x264) = *(s8*)*(u8**)(p + 0x274);
        *(int*)(p + 0x258) = 0;
        break;
    }
}

// Points the direction at +0x23c towards the owl at index +0x24c, if it is close enough.
static inline void fn_80365B5C_faceOwl(char* self) {
    s32 index = *(s32*)(self + 0x24c);
    char* owl = ((char**)((char*)GetActorPool() + 8))[index];
    if (owl == NULL) {
        *(s32*)(self + 0x24c) = -1;
    } else if (PSVECDistance((Vec*)(self + 0xc), (Vec*)(owl + 0xc)) >= 80.0f) {
        *(s32*)(self + 0x23c) = 0;
    } else {
        f32 angle = JMath::atanTable_.atan2_(*(f32*)(owl + 0x10) - *(f32*)(self + 0x10), *(f32*)(owl + 0xc) - *(f32*)(self + 0xc));
        *(s16*)(self + 0x240) = (s16)(angle * lbl_80542B50);
        u16 ang = *(s16*)(self + 0x240);
        if (ang >= 0x2000 && ang < 0x6000) *(s32*)(self + 0x23c) = 0;
        else if (ang >= 0x6000 && ang < 0xa000) *(s32*)(self + 0x23c) = 2;
        else if (ang >= 0xa000 && ang < 0xe000) *(s32*)(self + 0x23c) = 1;
        else *(s32*)(self + 0x23c) = 3;
    }
}

// Creates a random rupee at the actor's position.
static inline void fn_80365B5C_spawnRupee(char* self) {
    u32 type = RandomInt(8) | 0x30000;
    Actor_CreateByID(GetActorPool(), 0x52555059, *(u32*)(self + 0x4), (f32*)(self + 0xc), type, -1, -1);
}

#pragma opt_strength_reduction on
extern "C" void fn_80363880(char* p) {
    char* item;
    int state = *(int*)(p + 0x24c);
    if (state >= 0) {
        item = (char*)((void**)((char*)GetActorPool() + 8))[state];
        if (item != NULL) {
            JGeometry::TVec3<f32> tgt(*(JGeometry::TVec3<f32>*)(item + 0xc));
            if (PSVECDistance((Vec*)(p + 0xc), &tgt) >= lbl_80542B4C) {
                fn_80363880_reset(p);
            } else {
                tgt.z = 0.0f;
                if (PSVECDistance((Vec*)(p + 0xc), &tgt) >= lbl_80542B88) {
                    fn_80363880_aim(p, tgt.y - *(f32*)(p + 0x10), tgt.x - *(f32*)(p + 0xc), 0.5f);
                }
                fn_80363880_setQuadrant(p);
            }
        } else {
            fn_80363880_reset(p);
        }
    } else {
        fn_80363880_findTarget(p);
        if (*(int*)(p + 0x24c) < 0) {
            if (*(int*)(p + 0x248) == 0) {
                int r = RandomInt(3);
                if (r == 0) {
                    fn_80363880_reset(p);
                } else {
                    if (((JGeometry::TVec3<f32>*)(p + 0x3c))->isZero()) {
                        *(s16*)(p + 0x240) = RandomInt(0x10000);
                    } else if (r == 1) {
                        *(s16*)(p + 0x240) += 0x1000;
                    } else {
                        *(s16*)(p + 0x240) -= 0x1000;
                    }
                    *(f32*)(p + 0x3c) = 0.5f * JMath::sincosTable_.mTable[(u16)*(s16*)(p + 0x240) >> 5].second;
                    *(f32*)(p + 0x40) = 0.5f * JMath::sincosTable_.mTable[(u16)*(s16*)(p + 0x240) >> 5].first;
                    *(int*)(p + 0x248) = 0x40;
                }
            }
            if (PSVECDistance((Vec*)(p + 0xc), (Vec*)(p + 0x27c)) >= lbl_80542B90) {
                *(int*)(p + 0x248) = 0x80;
                fn_80363880_aim(p, *(f32*)(p + 0x280) - *(f32*)(p + 0x10), *(f32*)(p + 0x27c) - *(f32*)(p + 0xc), 0.5f);
            }
        }
    }
    if (!(((JGeometry::TVec3<f32>*)(p + 0x3c))->isZero())) {
        fn_80363880_setQuadrant(p);
        ((JGeometry::TVec3<f32>*)(p + 0xc))->add(*(JGeometry::TVec3<f32>*)(p + 0x3c));
        if (*(int*)(p + 0x25c) == 0) {
            ++*(int*)(p + 0x268);
            if (((Anim80363880*)p)->durations[((Anim80363880*)p)->frame] < 0) *(int*)(p + 0x268) = 0;
            *(int*)(p + 0x25c) = ((Anim80363880*)p)->durations[((Anim80363880*)p)->frame];
            *(int*)(p + 0x264) = ((Anim80363880*)p)->frames[((Anim80363880*)p)->frame];
        }
    }
}
extern "C" void fn_80363F7C(char* self) {
    if (*(s32*)(self + 0x25c) == 0) {
        *(s32*)(self + 0x268) = *(s32*)(self + 0x268) + 1;
        if (*(s32*)(self + 0x268) >= 6) {
            *(s32*)(self + 0x268) = 0;
        }
        *(s32*)(self + 0x25c) = lbl_80474B88[*(s32*)(self + 0x268)];
        *(s32*)(self + 0x264) = lbl_80474BA0[*(s32*)(self + 0x268)];
    }
    ((JGeometry::TVec3<f32>*)(self + 0xc))->add(*(JGeometry::TVec3<f32>*)(self + 0x3c));
}

extern "C" u32 MapData_GetTile(void* obj, u32 room, u32 flags);
extern "C" const s32 lbl_80474598[];
extern "C" const f32 lbl_8050C028[];
extern "C" f32 lbl_80542B94;
extern "C" f32 lbl_80542B98;
extern "C" f32 lbl_80542B9C;
extern "C" f32 lbl_80542BA0;
extern "C" f32 lbl_80542BA4;
extern "C" f32 lbl_80542BA8;
extern "C" f32 lbl_80542BAC;
extern "C" f32 lbl_80542BB0;
extern "C" f32 __fres(f32);
#pragma opt_propagation off
// Walks the actor around the circle centred at (1808, 3296) at 1.3 units a frame, hopping (z velocity 3, gravity
// 0.125) when the tile 24 units ahead is tile 0x1a8; once the turn ends (angle 0xe000) it faces direction 0 again.
// Below the circle's centre line it just keeps direction 0's velocity. Then steps its animation sequence.
extern "C" void fn_80363FFC_walkAroundCircle(char* self) {
    int angle;
    Vec centre;
    int aheadX;
    int aheadY;

    // the point 24 units ahead in the direction of travel
    if (0.0f == *(f32*)(self + 0x3c)) {
        aheadX = (s32)*(f32*)(self + 0xc);
        if (*(f32*)(self + 0x40) < 0.0f) {
            aheadY = (s32)(*(f32*)(self + 0x10) - lbl_80542B94);
        } else {
            aheadY = (s32)(lbl_80542B94 + *(f32*)(self + 0x10));
        }
    } else {
        aheadY = (s32)*(f32*)(self + 0x10);
        if (*(f32*)(self + 0x3c) < 0.0f) {
            aheadX = (s32)(*(f32*)(self + 0xc) - lbl_80542B94);
        } else {
            aheadX = (s32)(lbl_80542B94 + *(f32*)(self + 0xc));
        }
    }

    if (0.0f == *(volatile f32*)(self + 0x44) && 0.0f == *(f32*)(self + 0x14)) {
        // on the ground: hop if the cell ahead is tile 0x1a8
        *(u16*)(self + 0x27a) = MapData_GetTile(*(void**)((char*)gGraphicsMgr + 0x20), *(u32*)(self + 4), ((((u32)aheadY & 0x100) << 1) | ((u32)aheadX & 0x100) | ((u32)aheadY & 0xf0) | ((u32)aheadX >> 4 & 0xf))) & 0x3ff;
        if (*(u16*)(self + 0x27a) == 0x1a8) {
            *(s32*)(self + 0x264) = 0;
            *(f32*)(self + 0x44) = 3.0f;
        }
    } else {
        // in the air: fall until it lands
        if (*(f32*)(self + 0x14) > 0.0f) {
            *(f32*)(self + 0x44) = *(f32*)(self + 0x44) - lbl_80542B9C;
        } else {
            *(f32*)(self + 0x14) = 0.0f;
            *(f32*)(self + 0x44) = 0.0f;
        }
        *(s32*)(self + 0x264) = 0;
        *(s32*)(self + 0x25c) = 1;
    }

    centre.x = lbl_80542BA0;
    centre.y = lbl_80542BA4;
    centre.z = 0.0f;
    if (*(f32*)(self + 0xc) >= lbl_80542BA0) {
        if (*(f32*)(self + 0x10) < lbl_80542BA4) {
            f32 radius;
            f32 radians = JMath::atanTable_.atan2_(*(f32*)(self + 0x10) - lbl_80542BA4, *(f32*)(self + 0xc) - lbl_80542BA0);
            radians *= lbl_80542B50;
            s32 current = (s32)radians;
            radius = PSVECDistance((Vec*)(self + 0xc), &centre);
            f32 invCircumference = __fres(lbl_80542BA8 * radius);
            angle = current + (s32)(lbl_80542BAC * (invCircumference * lbl_80542BB0));
            u16 a = angle;
            *(f32*)(self + 0xc) = radius * JMath::sincosTable_.mTable[a >> 5].second + centre.x;
            *(f32*)(self + 0x10) = radius * JMath::sincosTable_.mTable[a >> 5].first + centre.y;
            if ((u16)angle >= 0xe000) {
                *(s32*)(self + 0x23c) = 0;
                if (*(s32*)(self + 0x238) == 0) {
                    *(s32*)(self + 0x26c) = 0x32f;
                } else {
                    *(s32*)(self + 0x26c) = 0x33b;
                }
                *(s32*)(self + 0x26c) += lbl_80474598[*(s32*)(self + 0x23c)];
            }
            *(f32*)(self + 0x44) = 0.0f;
            *(f32*)(self + 0x40) = 0.0f;
            *(f32*)(self + 0x3c) = 0.0f;
        } else {
            *(volatile f32*)(self + 0x3c) = sWalkVelocities[0].x;
            *(volatile f32*)(self + 0x40) = ((volatile f32*)sWalkVelocities)[1];
            *(volatile f32*)(self + 0x44) = ((volatile f32*)sWalkVelocities)[2];
        }
    }
    JMathInlineVEC::PSVECAdd((Vec*)(self + 0xc), (Vec*)(self + 0x3c), (Vec*)(self + 0xc));

    // next animation step: the durations at +0x270 end with a negative byte
    if (*(s32*)(self + 0x25c) == 0) {
        *(s32*)(self + 0x268) += 1;
        if ((s8)(*(u8**)(self + 0x270))[*(s32*)(self + 0x268)] < 0) {
            *(s32*)(self + 0x268) = 0;
        }
        *(s32*)(self + 0x25c) = (s8)(*(u8**)(self + 0x270))[*(s32*)(self + 0x268)];
        *(s32*)(self + 0x264) = (s8)(*(u8**)(self + 0x274))[*(s32*)(self + 0x268)];
    }
}
#pragma opt_propagation reset
// EETC kind 9 update: when the spawn timer reaches 0, picks a random offset in [-190..189, -140..239]
// around the spawner; if the point is inside the valid arena bounds, resets the timer to 60..109 frames
// and spawns a falling 'RUPY' (Force Gem) 100 units above that point (otherwise retries next frame).
extern "C" void Etc_SpawnFallingRupee(char* self) {
    struct RupeeSpawnerActor {
        /* 0x000 */ u8 pad0[0x4];
        /* 0x004 */ u32 room;
        /* 0x008 */ u8 pad8[0x4];
        /* 0x00c */ JGeometry::TVec3<f32> pos;
        /* 0x018 */ u8 pad18[0x248 - 0x18];
        /* 0x248 */ s32 spawnTimer;
    };
    enum {
        SPAWN_RANGE_XY = 0x17c,      // 380 units across X and Y
        SPAWN_DELAY_RANDOM = 50,
        SPAWN_DELAY_MIN = 60,
        RUPEE_KIND_COUNT = 8,
        RUPEE_SPAWN_FLAGS = 0x250000
    };
    RupeeSpawnerActor* spawner = (RupeeSpawnerActor*)self;
    if (spawner->spawnTimer == 0) {
        JGeometry::TVec3<f32> offset;
        JGeometry::TVec3<f32> savedPos = spawner->pos;
        JGeometry::TVec3<f32> spawnPos;
        Vec checkPoint;
        JGeometry::TVec3<f32> candidatePos;
        offset.x = (f32)RandomInt(SPAWN_RANGE_XY) - lbl_80542BB4; // -190.0f
        offset.y = (f32)RandomInt(SPAWN_RANGE_XY) - lbl_80542BB8; // -140.0f
        offset.z = sEtcZero;                                  // 0.0f
        spawner->pos.add(offset);
        if (fn_80364340_isBadPos((Vec*)&spawner->pos, checkPoint)) {
            spawner->pos = savedPos;
            return;
        }
        spawner->spawnTimer = RandomInt(SPAWN_DELAY_RANDOM) + SPAWN_DELAY_MIN;
        offset.z = lbl_80542B4C; // 100.0f drop height
        spawner->pos = savedPos;
        u32 rupeeParam = RandomInt(RUPEE_KIND_COUNT) | RUPEE_SPAWN_FLAGS;
        candidatePos = spawner->pos;
        candidatePos.add(offset);
        spawnPos = candidatePos;
        Actor_CreateByID(GetActorPool(), 'RUPY', spawner->room, (f32*)&spawnPos, rupeeParam, -1, -1);
    }
}

#pragma opt_lifetimes off
/* Rupee chasing: when idle, removes the rupee it reached last time and looks for a 'RUPY' on
 * its plane within range, then flies at it over 40 frames facing one of four directions;
 * while flying it gives up when the rupee is gone, it arrives, or its timer runs out. */
extern "C" void fn_803645B4(char* self) {
    s32 targetIdx;
    s32 count;
    s32 off;
    s32 i;
    JGeometry::TVec3<f32> target;
    if (*(s32*)(self + 0x248) != 0 && *(s32*)(self + 0x238) == 0) {
        return;
    }
    if (*(s32*)(self + 0x238) == 0) {
        off = *(s32*)(self + 0x24c);
        if (off >= 0) {
            ActorList80362634* __restrict list = (ActorList80362634*)GetActorPool();
            char* reached = list->actors[off];
            if (reached != NULL) {
                *(u8*)(reached + 0x11c) = 0;
            }
        }
        count = *(s32*)((char*)GetActorPool() + 0x1008);
        i = 0;
        off = 0;
        for (; i < count; off += 4, i++) {
            char* rupee = *(char**)((char*)GetActorPool() + off + 8);
            if (rupee != NULL && *(u32*)(rupee + 0x1a0) == 'RUPY') {
                target = *(JGeometry::TVec3<f32>*)(rupee + 0xc);
                target.y += lbl_80542BBC;
                if (sEtcZero == target.z) {
                    if (PSVECDistance((Vec*)(self + 0xc), (Vec*)&target) < lbl_80542B58 &&
                        PSVECDistance((Vec*)(self + 0xc), &target) > lbl_80542BC0) {
                        *(s32*)(self + 0x238) = 1;
                        *(f32*)(self + 0x3c) = (target.x - *(f32*)(self + 0xc)) / 40.0f;
                        *(f32*)(self + 0x40) = (target.y - *(f32*)(self + 0x10)) / 40.0f;
                        *(s32*)(self + 0x24c) = i;
                        *(s32*)(self + 0x264) = 0;
                        *(s32*)(self + 0x268) = 0;
                        *(s32*)(self + 0x25c) = 3;
                        f32 angle = JMath::atanTable_.atan2_(*(f32*)(self + 0x40), *(f32*)(self + 0x3c));
                        angle *= lbl_80542B50;
                        u16 heading = (s32)angle;
                        if (heading >= 0x2000 && heading < 0x6000) {
                            *(s32*)(self + 0x23c) = 0;
                        } else if (heading >= 0x6000 && heading < 0xa000) {
                            *(s32*)(self + 0x23c) = 2;
                        } else if (heading >= 0xa000 && heading < 0xe000) {
                            *(s32*)(self + 0x23c) = 1;
                        } else {
                            *(s32*)(self + 0x23c) = 3;
                        }
                        *(s32*)(self + 0x26c) = lbl_80474B58[*(s32*)(self + 0x23c)];
                        *(s32*)(self + 0x248) = 0x3c;
                        return;
                    }
                }
            }
        }
    } else {
        JMathInlineVEC::PSVECAdd((Vec*)(self + 0xc), (Vec*)(self + 0x3c), (Vec*)(self + 0xc));
        Actor_ResolveTerrainCollision(self, 0, 0);
        targetIdx = *(s32*)(self + 0x24c);
        ActorList80362634* __restrict list = (ActorList80362634*)GetActorPool();
        char* rupee = list->actors[targetIdx];
        if (rupee == NULL) {
            *(s32*)(self + 0x24c) = -1;
            *(s32*)(self + 0x238) = 0;
            *(s32*)(self + 0x264) = 0;
            *(s32*)(self + 0x268) = 0;
            return;
        }
        if (*(s32*)(self + 0x25c) == 0) {
            *(s32*)(self + 0x264) = *(s32*)(self + 0x264) + 1;
            if (*(s32*)(self + 0x264) >= 8) {
                *(s32*)(self + 0x264) = 0;
            }
            *(s32*)(self + 0x25c) = lbl_80474B68[*(s32*)(self + 0x264)];
        }
        target = *(JGeometry::TVec3<f32>*)(rupee + 0xc);
        target.y += lbl_80542BBC;
        if (PSVECDistance((Vec*)(self + 0xc), &target) < lbl_80542BBC) {
            *(s32*)(self + 0x238) = 0;
            *(s32*)(self + 0x248) = 0x1e;
            *(s32*)(self + 0x264) = 0;
            return;
        }
        if (*(s32*)(self + 0x248) == 0) {
            *(s32*)(self + 0x238) = 0;
            *(s32*)(self + 0x248) = 0xa;
            *(s32*)(self + 0x264) = 0;
        }
    }
}
#pragma opt_lifetimes reset
extern "C" void fn_80364900(char* self) {
    if (*(s32*)(self + 0x238) == 0) {
        ((JGeometry::TVec3<f32>*)(self + 0xc))->add(*(JGeometry::TVec3<f32>*)(self + 0x3c));
        if (*(s32*)(self + 0x25c) != 0) {
            return;
        }
        *(s32*)(self + 0x268) += 1;
        if (*(s32*)(self + 0x268) >= 0x10) {
            *(s32*)(self + 0x238) = 1;
            *(s32*)(self + 0x264) = 0;
            *(s32*)(self + 0x268) = 0;
            *(s32*)(self + 0x26c) = 0x2b1;
            *(f32*)(self + 0x44) = 5.0f;
            *(f32*)(self + 0x3c) = 0.0f;
            return;
        }
        *(s32*)(self + 0x25c) = lbl_80474A98[*(s32*)(self + 0x268)];
        if (*(f32*)(self + 0x3c) < 0.0f) {
            *(s32*)(self + 0x264) = lbl_80474AD8[*(s32*)(self + 0x268) + 16];
        } else {
            *(s32*)(self + 0x264) = lbl_80474AD8[*(s32*)(self + 0x268)];
        }
        return;
    }
    *(f32*)(self + 0x44) -= 0.5f;
    ((JGeometry::TVec3<f32>*)(self + 0xc))->add(*(JGeometry::TVec3<f32>*)(self + 0x3c));
    if (*(f32*)(self + 0x14) < 0.0f) {
        *(s32*)(self + 0x238) = 0;
        *(f32*)(self + 0x14) = 0.0f;
        *(f32*)(self + 0x44) = 0.0f;
        *(s32*)(self + 0x26c) = 0x38e;
        *(s32*)(self + 0x25c) = 4;
        if (*(s32*)(self + 0x23c) == 3) {
            *(s32*)(self + 0x23c) = 2;
            *(f32*)(self + 0x3c) = -0.8f;
            *(s32*)(self + 0x264) = 5;
            *(s32*)(self + 0x25c) = 4;
        } else {
            *(s32*)(self + 0x23c) = 3;
            *(f32*)(self + 0x3c) = 0.8f;
            *(s32*)(self + 0x26c) = 0x38e;
            *(s32*)(self + 0x264) = 0;
        }
    }
}

#pragma opt_propagation off
extern "C" void Etc_UpdatePathAnimation(char* self) {
    // Follow the segment lengths, changing sprites at each turn and idling at the end.
    struct PathActor {
        char pad00[0xc];
        Vec pos;
        char pad18[0x3c - 0x18];
        Vec velocity;
        char pad48[0x238 - 0x48];
        s32 variant;
        s32 segment;
        char pad240[8];
        s32 state;
        char pad24C[0x10];
        s32 frameTimer;
        s32 idleDelay;
        s32 spriteOffset;
        s32 frame;
        s32 spriteBase;
        char pad270[0x2f4 - 0x270];
        f32* length;
        f32 distance;
    };
    PathActor* actor = (PathActor*)self;
    char* tables = (char*)lbl_80474320;
    if (actor->state == 0) {
        f32 speed = PSVECMag(&actor->velocity);
        JMathInlineVEC::PSVECAdd(&actor->pos, &actor->velocity, &actor->pos);
        actor->distance += speed;
        if (actor->length != 0) {
            if (actor->distance >= *actor->length) {
                f32 zero = sEtcZero;
                actor->distance = zero;
                actor->length++;
                actor->segment += 1;
                if (actor->segment == 1) {
                    const s32* __restrict sprites = (const s32*)(tables + 0x228);
                    actor->velocity.x = zero;
                    actor->velocity.y = -1.0f * speed;
                    actor->velocity.z = zero;
                    actor->spriteBase = sprites[actor->variant * 4 + 1];
                } else if (actor->segment == 2) {
                    const s32* __restrict sprites = (const s32*)(tables + 0x228);
                    actor->velocity.x = speed;
                    actor->velocity.y = zero;
                    actor->velocity.z = zero;
                    actor->spriteBase = sprites[actor->variant * 4 + 3];
                } else if (actor->segment == 3) {
                    const s32* __restrict sprites = (const s32*)(tables + 0x228);
                    actor->velocity.x = zero;
                    actor->velocity.y = speed;
                    actor->velocity.z = zero;
                    actor->spriteBase = sprites[actor->variant * 4];
                } else if (actor->segment == 4) {
                    const s32* __restrict sprites = (const s32*)(tables + 0x228);
                    actor->velocity.x = speed;
                    actor->velocity.y = zero;
                    actor->velocity.z = zero;
                    actor->spriteBase = sprites[actor->variant * 4 + 3];
                } else {
                    const s32* __restrict sprites = (const s32*)(tables + 0x228);
                    actor->spriteBase = sprites[actor->variant + 16];
                    actor->idleDelay = 0xf;
                    actor->frameTimer = 0xf;
                    if (actor->variant == 1) {
                        actor->spriteOffset = 1;
                    } else {
                        actor->spriteOffset = 0;
                    }
                    f32 stop = sEtcZero;
                    actor->velocity.z = stop;
                    actor->velocity.y = stop;
                    actor->velocity.x = stop;
                    actor->length = 0;
                }
            }
            if (actor->frameTimer != 0) {
                return;
            }
            actor->frame += 1;
            if (actor->frame >= 4) {
                actor->frame = 0;
            }
            if (actor->variant == 1) {
                const s32* __restrict durations = (const s32*)(tables + 0x758);
                actor->frameTimer = durations[actor->frame];
            } else {
                const s32* __restrict durations = (const s32*)(tables + 0x768);
                actor->frameTimer = durations[actor->frame];
            }
            const s32* __restrict frames = (const s32*)(tables + 0x748);
            actor->spriteOffset = frames[actor->frame];
        } else {
            if (actor->variant != 1 && actor->frameTimer == 0) {
                actor->frameTimer = actor->idleDelay;
                actor->spriteOffset ^= 1;
            }
        }
    }
}
#pragma opt_propagation reset
extern "C" void* GetActorPool(void);
extern "C" f32 lbl_80542B50;
extern "C" f32 lbl_80542B58;
extern "C" const s32 lbl_80474320[];
extern "C" const s32 lbl_80474450[];
#pragma opt_lifetimes off
extern "C" void fn_80364D0C(char* self) {
    s32 n;
    char* p;
    s32 k;
    s32 i;
    k = *(s32*)(self + 0x24c);
    if (k < 0) {
        n = *(s32*)((char*)GetActorPool() + 0x1008);
        i = 0;
        k = 0;
        for (; i < n; k += 4, i++) {
            char* q = *(char**)((char*)GetActorPool() + k + 8);
            if (q != NULL && *(u32*)(q + 0x1a0) == 0x454f574c) {
                *(s32*)(self + 0x24c) = i;
                break;
            }
        }
    } else {
        n = *(s32*)(self + 0x23c);
        p = ((char**)((char*)GetActorPool() + 8))[k];
        if (p == NULL) {
            *(s32*)(self + 0x24c) = -1;
        } else {
            if (PSVECDistance((Vec*)(self + 0xc), (Vec*)(p + 0xc)) >= lbl_80542B58) {
                *(s32*)(self + 0x23c) = 0;
            } else {
                f32 angle = JMath::atanTable_.atan2_(*(f32*)(p + 0x10) - *(f32*)(self + 0x10),
                                                     *(f32*)(p + 0xc) - *(f32*)(self + 0xc));
                *(s16*)(self + 0x240) = (s16)(angle * lbl_80542B50);
                u16 u = *(s16*)(self + 0x240);
                if (u >= 0x2000 && u < 0x6000) {
                    *(s32*)(self + 0x23c) = 0;
                } else if (u >= 0x6000 && u < 0xa000) {
                    *(s32*)(self + 0x23c) = 2;
                } else if (u >= 0xa000 && u < 0xe000) {
                    *(s32*)(self + 0x23c) = 1;
                } else {
                    *(s32*)(self + 0x23c) = 3;
                }
            }
        }
        if (*(s32*)(self + 0x23c) != n) {
            *(s32*)(self + 0x26c) = lbl_80474320[*(s32*)(self + 0x23c) + *(s32*)(self + 0x238) * 4];
            *(s32*)(self + 0x25c) = *(s32*)((char*)lbl_80474450 + *(s32*)(self + 0x238) * 8);
        }
    }
    if (*(s32*)(self + 0x25c) == 0) {
        *(s32*)(self + 0x25c) = *(s32*)(self + 0x260);
        *(u32*)(self + 0x264) ^= 1;
    }
}
#pragma opt_lifetimes reset
extern "C" void fn_80364F00(char* this_) {
    if (*(s32*)(this_ + 0x25c) != 0) {
        return;
    }
    *(s32*)(this_ + 0x268) += 1;
    if (*(char*)(*(char**)(this_ + 0x270) + *(s32*)(this_ + 0x268)) < 0) {
        *(s32*)(this_ + 0x268) = 0;
    }
    *(s32*)(this_ + 0x25c) = *(char*)(*(char**)(this_ + 0x270) + *(s32*)(this_ + 0x268));
    *(s32*)(this_ + 0x264) = *(char*)(*(char**)(this_ + 0x274) + *(s32*)(this_ + 0x268));
}

extern "C" f32 lbl_80542BCC;
extern "C" f32 lbl_80542BD0;
extern "C" f32 sEtcZero;
extern "C" s32 RandomInt(s32 n);
extern "C" void fn_80364F60(char* this_) {
  if (*(s32*)(this_ + 0x238) != 5) {
    s32 prev = *(s32*)(this_ + 0x264);
    if (*(s32*)(this_ + 0x25c) == 0) {
      *(s32*)(this_ + 0x268) += 1;
      if (*(char*)(*(char**)(this_ + 0x270) + *(s32*)(this_ + 0x268)) < 0) {
        *(s32*)(this_ + 0x268) = 0;
      }
      *(s32*)(this_ + 0x25c) = *(char*)(*(char**)(this_ + 0x270) + *(s32*)(this_ + 0x268));
      *(s32*)(this_ + 0x264) = *(char*)(*(char**)(this_ + 0x274) + *(s32*)(this_ + 0x268));
    }
    s32 cur = *(s32*)(this_ + 0x264);
    if (prev != cur && *(s32*)(this_ + 0x238) >= 4 && *(s32*)(this_ + 0x238) <= 7 && cur == 0) {
      *(s32*)(this_ + 0x25c) += RandomInt(5) * 6;
    }
    if (*(s32*)(this_ + 0x238) == 0x1d || *(s32*)(this_ + 0x238) == 0x1e) {
      if (*(s32*)(this_ + 0x268) == 2) {
        if (*(s32*)(this_ + 0x25c) == 0xc) {
          *(f32*)(this_ + 0x44) = lbl_80542BCC;
        } else {
          *(f32*)(this_ + 0x44) = *(f32*)(this_ + 0x44) - lbl_80542BD0;
        }
        *(f32*)(this_ + 0x14) = *(f32*)(this_ + 0x14) + *(f32*)(this_ + 0x44);
      } else {
        f32 zero = sEtcZero;
        *(f32*)(this_ + 0x14) = zero;
        *(f32*)(this_ + 0x44) = zero;
      }
    }
  }
}

extern "C" void* SpawnParticleEffect(u32 id, void* pos, f32 scale, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);

extern "C" void fn_8036509C(char* self) {
    if (*(s32*)(self + 0x248) != 0) {
        if (*(s32*)(self + 0x248) <= 0xe) {
            if (*(s32*)(self + 0x248) == 0xe) {
                char* p = *(char**)(self + 0x300);
                if (p != NULL) {
                    *(u32*)(p + 0xf4) |= 1;
                    *(s32*)(p + 0x24) = 1;
                    *(void**)(self + 0x300) = NULL;
                }
                *(s32*)(self + 0x258) = 0;
                *(s32*)(self + 0x264) = 0xb;
                SpawnParticleEffect(*(u32*)(self + 4), self + 0xc, 1.0f, 0x15b, 0, 1, 0, 0, 1);
                SpawnParticleEffect(*(u32*)(self + 4), self + 0xc, 1.0f, 0x15c, -1, 0, 0, 0, 1);
            } else if (*(s32*)(self + 0x248) == 0xa) {
                *(s32*)(self + 0x264) = 0xa;
            } else if (*(s32*)(self + 0x248) == 8) {
                *(s32*)(self + 0x264) = 9;
            } else if (*(s32*)(self + 0x248) == 6) {
                *(s32*)(self + 0x264) = 8;
            } else if (*(s32*)(self + 0x248) == 4) {
                *(s32*)(self + 0x264) = 2;
            } else if (*(s32*)(self + 0x248) == 2) {
                *(s32*)(self + 0x264) = 1;
            }
        }
        if (*(s32*)(self + 0x248) == 1) {
            *(s32*)(self + 0x25c) = RandomInt(9);
            *(s32*)(self + 0x264) = 0;
        }
    } else {
        if (*(s32*)(self + 0x25c) == 0) {
            *(s32*)(self + 0x25c) = 8;
            *(s32*)(self + 0x264) = *(s32*)(self + 0x264) + 1;
            if (*(s32*)(self + 0x264) >= 4) {
                *(s32*)(self + 0x264) = 0;
            }
        }
    }
}

extern "C" void fn_80365220(char* this_) {
    if (*(s32*)(this_ + 0x248) == 0) {
        *(s32*)(this_ + 0x248) = 0x40;
        *(s32*)(this_ + 0x238) += 1;
    }
    if (!(*(u32*)(this_ + 0x238) & 1)) {
        *(f32*)(this_ + 0x10) += lbl_80542BD4;
    } else {
        *(f32*)(this_ + 0x10) -= lbl_80542BD4;
    }
}

extern "C" const s32 lbl_80474BC4[];
extern "C" f32 lbl_80542BD8;
extern "C" void fn_80365274(char* this_) {
    ((JGeometry::TVec3<f32>*)(this_ + 0xc))->add(*(JGeometry::TVec3<f32>*)(this_ + 0x3c));
    s32 state = *(s32*)(this_ + 0x238);
    switch (state) {
    case 0:
    case 2:
        if (*(s32*)(this_ + 0x25c) == 0) {
            *(s32*)(this_ + 0x25c) = *(s32*)(this_ + 0x260);
            *(s32*)(this_ + 0x268) += 1;
            if (*(s32*)(this_ + 0x268) >= 4) {
                *(s32*)(this_ + 0x268) = 0;
            }
            *(s32*)(this_ + 0x264) = lbl_80474BC4[*(s32*)(this_ + 0x268)];
        }
        if (*(s32*)(this_ + 0x248) == 0) {
            *(s32*)(this_ + 0x248) = 0xc6;
            f32 zero = 0.0f;
            *(f32*)(this_ + 0x44) = zero;
            *(f32*)(this_ + 0x40) = zero;
            *(f32*)(this_ + 0x3c) = zero;
            *(s32*)(this_ + 0x26c) = 0x3ac;
            *(s32*)(this_ + 0x264) = 0;
            if (*(s32*)(this_ + 0x238) == 2) {
                *(u8*)(this_ + 0x11c) = 0;
            } else {
                *(s32*)(this_ + 0x238) = *(s32*)(this_ + 0x238) + 1;
            }
        }
        break;
    case 1: {
        s32 timer = *(s32*)(this_ + 0x248);
        if (timer == 0x8a) {
            *(s32*)(this_ + 0x26c) = 0x3a4;
        } else if (timer == 0x72) {
            *(s32*)(this_ + 0x26c) = 0x3a8;
        } else if (timer == 0x5a) {
            *(s32*)(this_ + 0x26c) = 0x3a4;
        } else if (timer == 0) {
            *(s32*)(this_ + 0x238) = state + 1;
            *(s32*)(this_ + 0x26c) = 0x3b1;
            *(s32*)(this_ + 0x264) = 0;
            *(JGeometry::TVec3<f32>*)(this_ + 0x3c) = JGeometry::TVec3<f32>(0.0f, -0.25f, 0.0f);
            *(s32*)(this_ + 0x248) = 0x64;
        }
        break;
    }
    }
}

extern "C" void fn_803653EC(char* self) {
    s32 timer;
    if (*(s32*)(self + 0x238) < 0) {
        if (*(s32*)(self + 0x248) >= 0x80) {
            if (*(s32*)(self + 0x25c) == 0) {
                *(s32*)(self + 0x25c) = *(s32*)(self + 0x260);
                *(s32*)(self + 0x268) += 1;
                if (*(s32*)(self + 0x268) >= 4) {
                    *(s32*)(self + 0x268) = 0;
                }
                *(s32*)(self + 0x264) = lbl_80474BC4[*(s32*)(self + 0x268)];
            }
            JMathInlineVEC::PSVECAdd((Vec*)(self + 0xc), (Vec*)(self + 0x3c), (Vec*)(self + 0xc));
            JMathInlineVEC::PSVECAdd((Vec*)(self + 0x27c), (Vec*)(self + 0x3c), (Vec*)(self + 0x27c));
            JMathInlineVEC::PSVECAdd((Vec*)(self + 0x288), (Vec*)(self + 0x3c), (Vec*)(self + 0x288));
            JMathInlineVEC::PSVECAdd((Vec*)(self + 0x294), (Vec*)(self + 0x3c), (Vec*)(self + 0x294));
            timer = *(s32*)(self + 0x248);
            if (timer == 0x80) {
                *(f32*)(self + 0x44) = 0.0f;
                *(f32*)(self + 0x40) = 0.0f;
                *(f32*)(self + 0x3c) = 0.0f;
                *(s32*)(self + 0x26c) = 0x388;
                *(s32*)(self + 0x264) = 0;
            }
            return;
        } else if (*(s32*)(self + 0x248) == 0) {
            *(s32*)(self + 0x238) = 0;
        } else {
            return;
        }
    }

    if (*(s32*)(self + 0x25c) == 0) {
        *(s32*)(self + 0x25c) = *(s32*)(self + 0x260);
        *(s32*)(self + 0x268) += 1;
        if (*(s32*)(self + 0x268) >= 4) {
            *(s32*)(self + 0x268) = 0;
        }
        *(s32*)(self + 0x264) = lbl_80474BC4[*(s32*)(self + 0x268)];
    }
    if (*(s32*)(self + 0x248) == 0) {
        *(s32*)(self + 0x248) = 0x80;
        switch (*(s32*)(self + 0x238) & 3) {
        case 0: {
            *(s32*)(self + 0x26c) = 913;
            static JGeometry::TVec3<f32> lbl_8050C0B8[3] = {
                JGeometry::TVec3<f32>(-16.0f, 16.0f, 0.0f),
                JGeometry::TVec3<f32>(16.0f, 16.0f, 0.0f),
                JGeometry::TVec3<f32>(0.0f, 32.0f, 0.0f),
            };
            for (s32 i = 0; i < 3; i++) {
                *(JGeometry::TVec3<f32>*)(self + 0x2a0 + i * 12) = *(JGeometry::TVec3<f32>*)(self + 12) + lbl_8050C0B8[i];
                *(JGeometry::TVec3<f32>*)(self + 0x2c4 + i * 12) = JGeometry::TVec3<f32>(
                    (*(f32*)(self + 0x2a0 + i * 12) - *(f32*)(self + 0x27c + i * 12)) / 10.0f,
                    (*(f32*)(self + 0x2a4 + i * 12) - *(f32*)(self + 0x280 + i * 12)) / 10.0f, 0.0f);
                *(s32*)(self + 0x2e8 + i * 4) = lbl_80474A5C[i];
            }
            break;
        }
        case 1: {
            *(s32*)(self + 0x26c) = 904;
            for (s32 i = 0; i < 3; i++) {
                *(JGeometry::TVec3<f32>*)(self + 0x2a0 + i * 12) = *(JGeometry::TVec3<f32>*)(self + 12) + JGeometry::TVec3<f32>(16.0f * i + 16.0f, 0.0f, 0.0f);
                *(JGeometry::TVec3<f32>*)(self + 0x2c4 + i * 12) = JGeometry::TVec3<f32>(
                    (*(f32*)(self + 0x2a0 + i * 12) - *(f32*)(self + 0x27c + i * 12)) / 10.0f,
                    (*(f32*)(self + 0x2a4 + i * 12) - *(f32*)(self + 0x280 + i * 12)) / 10.0f, 0.0f);
                *(s32*)(self + 0x2e8 + i * 4) = 904;
            }
            break;
        }
        case 2: {
            *(s32*)(self + 0x26c) = 910;
            for (s32 i = 0; i < 3; i++) {
                *(JGeometry::TVec3<f32>*)(self + 0x2a0 + i * 12) = *(JGeometry::TVec3<f32>*)(self + 12) + JGeometry::TVec3<f32>(0.0f, 16.0f * i + 16.0f, 0.0f);
                *(JGeometry::TVec3<f32>*)(self + 0x2c4 + i * 12) = JGeometry::TVec3<f32>(
                    (*(f32*)(self + 0x2a0 + i * 12) - *(f32*)(self + 0x27c + i * 12)) / 10.0f,
                    (*(f32*)(self + 0x2a4 + i * 12) - *(f32*)(self + 0x280 + i * 12)) / 10.0f, 0.0f);
                *(s32*)(self + 0x2e8 + i * 4) = 910;
            }
            break;
        }
        case 3: {
            *(s32*)(self + 0x26c) = 913;
            static JGeometry::TVec3<f32> lbl_8050C0DC[3] = {
                JGeometry::TVec3<f32>(16.0f, 0.0f, 0.0f),
                JGeometry::TVec3<f32>(0.0f, 16.0f, 0.0f),
                JGeometry::TVec3<f32>(16.0f, 16.0f, 0.0f),
            };
            for (s32 i = 0; i < 3; i++) {
                *(JGeometry::TVec3<f32>*)(self + 0x2a0 + i * 12) = *(JGeometry::TVec3<f32>*)(self + 12) + lbl_8050C0DC[i];
                *(JGeometry::TVec3<f32>*)(self + 0x2c4 + i * 12) = JGeometry::TVec3<f32>(
                    (*(f32*)(self + 0x2a0 + i * 12) - *(f32*)(self + 0x27c + i * 12)) / 10.0f,
                    (*(f32*)(self + 0x2a4 + i * 12) - *(f32*)(self + 0x280 + i * 12)) / 10.0f, 0.0f);
                *(s32*)(self + 0x2e8 + i * 4) = 913;
            }
            break;
        }
        }
        ++*(s32*)(self + 0x238);
    } else {
        *(JGeometry::TVec3<f32>*)(self + 636) += *(JGeometry::TVec3<f32>*)(self + 708);
        *(JGeometry::TVec3<f32>*)(self + 648) += *(JGeometry::TVec3<f32>*)(self + 720);
        *(JGeometry::TVec3<f32>*)(self + 660) += *(JGeometry::TVec3<f32>*)(self + 732);
        if (*(s32*)(self + 0x248) == 0x76) {
            *(JGeometry::TVec3<f32>*)(self + 636) = *(JGeometry::TVec3<f32>*)(self + 672);
            *(f32*)(self + 716) = 0.0f;
            *(f32*)(self + 712) = 0.0f;
            *(f32*)(self + 708) = 0.0f;
            *(JGeometry::TVec3<f32>*)(self + 648) = *(JGeometry::TVec3<f32>*)(self + 684);
            *(f32*)(self + 728) = 0.0f;
            *(f32*)(self + 724) = 0.0f;
            *(f32*)(self + 720) = 0.0f;
            *(JGeometry::TVec3<f32>*)(self + 660) = *(JGeometry::TVec3<f32>*)(self + 696);
            *(f32*)(self + 740) = 0.0f;
            *(f32*)(self + 736) = 0.0f;
            *(f32*)(self + 732) = 0.0f;
        }
    }
}

extern "C" void fn_80365AB8(Unk80365AB8* self) {
    (self->*lbl_804ADDE8[*(s32*)((u8*)self + 0x234)])();
}

extern "C" void fn_80365AF0(Unk80365AB8* self) {
    if (*(s8*)((u8*)self + 0x230) == 0) {
        if (*(s32*)((u8*)self + 0x248) != 0) {
            *(s32*)((u8*)self + 0x248) -= 1;
        }
        if (*(s32*)((u8*)self + 0x25c) != 0) {
            *(s32*)((u8*)self + 0x25c) -= 1;
        }
        (self->*lbl_804ADC38[*(s32*)((u8*)self + 0x234)])();
    }
}

extern "C" s8 lbl_80542AE0[8];
extern "C" s8 lbl_80542A78[4];
extern "C" s8 lbl_80542A7C[4];
extern "C" u16 lbl_80542AE8[4];
extern "C" f32 lbl_80542BE4;
extern "C" f32 lbl_80542BE8;
extern "C" f32 lbl_80542BEC;
extern "C" f32 lbl_80542BF0;
extern "C" f32 lbl_80542BF4;
extern "C" f32 lbl_80542BF8;
extern "C" f32 lbl_80542BFC;

static inline s32 fn_80365B5C_getActorCount() {
    return ((ActorList80362634*)GetActorPool())->count;
}

// Kind 5: forgets the owl and the direction; returns how many actors there are to search.
static inline s32 fn_80365B5C_resetOwl(char* self) {
    *(s32*)(self + 0x24c) = -1;
    s32 count = ((ActorList80362634*)GetActorPool())->count;
    *(s32*)(self + 0x23c) = 0;
    return count;
}

static inline char* fn_80365B5C_getActor(s32 index) {
    return ((char**)((char*)GetActorPool() + 8))[index];
}

static inline JGeometry::TVec3<f32> fn_80365B5C_offsetPos(char* self, const JGeometry::TVec3<f32>& offset) {
    return *(JGeometry::TVec3<f32>*)(self + 0xc) + offset;
}

// Kind 12: remembers the home position and looks for a target.
static inline void fn_80365B5C_initTarget(char* self) {
    *(s32*)(self + 0x24c) = -1;
    *(JGeometry::TVec3<f32>*)(self + 0x27c) = *(JGeometry::TVec3<f32>*)(self + 0xc);
    fn_80363880_findTarget(self);
    *(s32*)(self + 0x23c) = 0;
}

static inline void fn_80365B5C_faceTarget(char* self, char* obj) {
    fn_80363880_aim(self, *(f32*)(obj + 0x10) - *(f32*)(self + 0x10), *(f32*)(obj + 0xc) - *(f32*)(self + 0xc), 0.5f);
    f32 radians = JMath::atanTable_.atan2_(*(f32*)(self + 0x40), *(f32*)(self + 0x3c));
    u16 ang = (s32)(radians * lbl_80542B50);
    if (ang >= 0x2000 && ang < 0x6000) *(s32*)(self + 0x23c) = 0;
    else if (ang >= 0x6000 && ang < 0xa000) *(s32*)(self + 0x23c) = 2;
    else if (ang >= 0xa000 && ang < 0xe000) *(s32*)(self + 0x23c) = 1;
    else *(s32*)(self + 0x23c) = 3;
}

// Remembers the first active owl of the actor pool at +0x2fc.
static inline s32 fn_80365B5C_findActiveOwl(char* self) {
    s32 i;
    s32 count = fn_80365B5C_getActorCount();
    for (i = 0; i < count; i++) {
        char* obj = ((ActorList80362634*)GetActorPool())->actors[i];
        if (obj != NULL && *(u32*)(obj + 0x1a0) == 0x454f574c && *(u8*)(obj + 0x11c) == 1) {
            *(char**)(self + 0x2fc) = obj;
            break;
        }
    }
    return i;
}

extern "C" f32 lbl_80542BE0;
#pragma opt_common_subs off
#pragma opt_common_subs off
extern "C" void fn_80365B5C(char* self){
s32 i;

*(s32*)(self+0x234)=((Actor*)self)->field_90&0x1f;
*(s32*)(self+0x238)=(((Actor*)self)->field_90>>5)&0x7f;
*(s32*)(self+0x23c)=(((Actor*)self)->field_90>>12)&3;
*(u8*)(self+0x230)=(((Actor*)self)->field_90>>14)&0x3f;
*(s32*)(self+0x248)=0;
*(s32*)(self+0x24c)=-1;
*(s32*)(self+0x25c)=0;
*(s32*)(self+0x260)=0;
*(s32*)(self+0x264)=0;
*(s32*)(self+0x268)=0;
*(s32*)(self+0x26c)=0;
*(s32*)(self+0x270)=0;
*(s32*)(self+0x274)=0;
*(u8*)(self+0x278)=0;
*(char**)(self+0x300)=0;
*(char**)(self+0x304)=0;
*(char**)(self+0x308)=0;
*(char**)(self+0x30c)=0;
*(char**)(self+0x310)=0;
*(char**)(self+0x314)=0;
*(char**)(self+0x318)=0;
s32 kind=*(s32*)(self+0x234);switch(kind){
case 0:
*(s32*)(self+0x248)=0xd0;*(s32*)(self+0x238)=-1;*(s32*)(self+0x258)=2;*(s32*)(self+0x26c)=0x38b;*(s32*)(self+0x260)=8;*(s32*)(self+0x25c)=8;
*(f32*)(self+0x3c)=-0.75f;*(f32*)(self+0x40)=0.0f;*(f32*)(self+0x44)=0.0f;
for(i=0;i<3;i++){
*(JGeometry::TVec3<f32>*)(self+0x2a0+i*12)=fn_80365B5C_offsetPos(self,JGeometry::TVec3<f32>(16.0f*i+20.0f,0.0f,0.0f));*(JGeometry::TVec3<f32>*)(self+0x27c+i*12)=*(JGeometry::TVec3<f32>*)(self+0x2a0+i*12);
((JGeometry::TVec3<f32>*)(self+0x2c4+i*12))->z=0.0f;((JGeometry::TVec3<f32>*)(self+0x2c4+i*12))->y=0.0f;((JGeometry::TVec3<f32>*)(self+0x2c4+i*12))->x=0.0f;
*(s32*)(self+0x2e8+i*4)=0x38b;
}break;
case 1:*(s32*)(self+0x238)=0;*(s32*)(self+0x258)=2;*(s32*)(self+0x26c)=0x3ad;*(s32*)(self+0x260)=8;*(s32*)(self+0x25c)=8;*(s32*)(self+0x248)=100;*(f32*)(self+0x40)=0.25f;break;
case 3:*(s32*)(self+0x238)=0;*(s32*)(self+0x258)=3;*(s32*)(self+0x26c)=0xd5;*(s32*)(self+0x248)=0x86;*(s32*)(self+0x260)=8;*(char**)(self+0x300)=(char*)SpawnParticleEffect(((Actor*)self)->field_04,self+0xc,1.0f,0x555,-1,0,0,0,1);break;
case 4:case 17:
if(kind==4){
*(s32*)(self+0x26c)=lbl_804745B8[*(s32*)(self+0x238)];
*(char**)(self+0x270)=(char*)sAnimDurations[lbl_80474868[*(s32*)(self+0x238)]];
*(char**)(self+0x274)=(char*)sAnimFrames[lbl_80474914[*(s32*)(self+0x238)]];
if(*(s32*)(self+0x238)==29||*(s32*)(self+0x238)==30){*(s32*)(self+0x25c)=**(s8**)(self+0x270);*(s32*)(self+0x264)=**(s8**)(self+0x274);}
else{*(s32*)(self+0x268)=RandomInt(lbl_80542AE0[lbl_80474914[*(s32*)(self+0x238)]]);
*(s32*)(self+0x25c)=RandomInt((*(s8**)(self+0x270))[*(s32*)(self+0x268)]+1);
*(s32*)(self+0x264)=(*(s8**)(self+0x274))[*(s32*)(self+0x268)];}
if(((Actor*)self)->field_90&0x80000000) *(s32*)(self+0x258)=3;else *(s32*)(self+0x258)=lbl_804749B0[*(s32*)(self+0x238)];
if(*(s32*)(self+0x238)>=4 && *(s32*)(self+0x238)<=7) *(s32*)(self+0x25c)=RandomInt(50);
if(*(s32*)(self+0x238)==4) *(bool*)(self+0x278)=RandomInt(2)!=0;
}else{
*(s32*)(self+0x26c)=lbl_804747AC[*(s32*)(self+0x238)];
*(char**)(self+0x270)=(char*)sAnimDurations[lbl_804748E8[*(s32*)(self+0x238)]];
*(char**)(self+0x274)=(char*)sAnimFrames[lbl_80474994[*(s32*)(self+0x238)]];
*(s32*)(self+0x268)=RandomInt(lbl_80542AE0[lbl_80474994[*(s32*)(self+0x238)]]);
*(s32*)(self+0x25c)=RandomInt((*(s8**)(self+0x270))[*(s32*)(self+0x268)]+1);
*(s32*)(self+0x264)=(*(s8**)(self+0x274))[*(s32*)(self+0x268)];
if(((Actor*)self)->field_90&0x80000000) *(s32*)(self+0x258)=3;else *(s32*)(self+0x258)=lbl_80474A30[*(s32*)(self+0x238)];
}break;
case 5:{
s32 count=fn_80365B5C_resetOwl(self);
for(i=0;i<count;i++){char* obj=((ActorList80362634*)GetActorPool())->actors[i];
if(obj && *(u32*)(obj+0x1a0)==0x454f574c){
*(s32*)(self+0x24c)=i;
fn_80365B5C_faceOwl(self);
*(s32*)(self+0x26c)=lbl_80474320[*(s32*)(self+0x238)*4+*(s32*)(self+0x23c)];s32 rate=lbl_80474450[*(s32*)(self+0x238)*2];*(s32*)(self+0x260)=rate;*(s32*)(self+0x25c)=rate;*(s32*)(self+0x258)=lbl_80474450[*(s32*)(self+0x238)*2+1];break;
}}
*(s32*)(self+0x26c)=lbl_80474320[*(s32*)(self+0x238)*4+*(s32*)(self+0x23c)];s32 rate=lbl_80474450[*(s32*)(self+0x238)*2];*(s32*)(self+0x260)=rate;*(s32*)(self+0x25c)=rate;*(s32*)(self+0x258)=lbl_80474450[*(s32*)(self+0x238)*2+1];break;}
case 6:
*(s32*)(self+0x23c)=0;*(f32*)(self+0x3c)=lbl_80474A4C[*(s32*)(self+0x238)];*(f32*)(self+0x40)=0.0f;*(f32*)(self+0x44)=0.0f;*(s32*)(self+0x248)=32;
*(char**)(self+0x2f4)=(char*)sBounceTables[*(s32*)(self+0x238)];*(f32*)(self+0x2f8)=0.0f;*(s32*)(self+0x26c)=lbl_80474548[*(s32*)(self+0x238)*4+3];*(s32*)(self+0x264)=1;*(s32*)(self+0x258)=0;break;
case 7:
*(f32*)(self+0x44)=0.0f;*(f32*)(self+0x40)=0.0f;*(f32*)(self+0x3c)=0.0f;
if((*(s32*)(self+0x238)&1)==0){*(f32*)(self+0x3c)=0.800000011920929f;*(s32*)(self+0x264)=0;*(s32*)(self+0x23c)=3;}else{*(f32*)(self+0x3c)=-0.800000011920929f;*(s32*)(self+0x264)=5;*(s32*)(self+0x23c)=2;}
*(s32*)(self+0x238)=0;*(s32*)(self+0x26c)=0x38e;*(s32*)(self+0x25c)=4;*(s32*)(self+0x258)=0;break;
case 8:*(s32*)(self+0x238)=0;*(s32*)(self+0x26c)=0x3a9;*(s32*)(self+0x258)=0;*(f32*)(self+0x80)=-8.0f;*(f32*)(self+0x84)=-8.0f;*(f32*)(self+0x88)=8.0f;*(f32*)(self+0x8c)=8.0f;break;
case 9:{
*(s32*)(self+0x238)=0;*(s32*)(self+0x258)=3;*(s32*)(self+0x248)=RandomInt(60);JGeometry::TVec3<f32> offset;JGeometry::TVec3<f32> saved(*(JGeometry::TVec3<f32>*)(self+0xc));
*(f32*)(self+0x80)=-4.0f;*(f32*)(self+0x84)=-4.0f;*(f32*)(self+0x88)=4.0f;*(f32*)(self+0x8c)=4.0f;
for(i=0;i<60;i++){
offset.x=(f32)RandomInt(0x17c)-190.0f;offset.y=(f32)RandomInt(0x118)-140.0f;offset.z=0.0f;
(*(JGeometry::TVec3<f32>*)(self+0xc)).add(offset);
if(fn_80365B5C_isBadPos((Vec*)(self+0xc))){*(JGeometry::TVec3<f32>*)(self+0xc)=saved;i--;}else{
fn_80365B5C_spawnRupee(self);*(JGeometry::TVec3<f32>*)(self+0xc)=saved;}
}break;}
case 10:{
*(s32*)(self+0x23c)=3;if(*(s32*)(self+0x238)==0) *(s32*)(self+0x26c)=0x32f;else *(s32*)(self+0x26c)=0x33b;
*(s32*)(self+0x26c)+=lbl_80474598[*(s32*)(self+0x23c)];*(char**)(self+0x270)=(char*)lbl_80542A78;*(char**)(self+0x274)=(char*)lbl_80542A7C;*(s32*)(self+0x25c)=**(s8**)(self+0x270);*(s32*)(self+0x264)=**(s8**)(self+0x274);*(s32*)(self+0x258)=0;
{f32* v=&sWalkVelocities[*(s32*)(self+0x23c)].x;*(f32*)(self+0x3c)=v[0];*(f32*)(self+0x40)=v[1];*(f32*)(self+0x44)=v[2];}break;}
case 11:*(s32*)(self+0x238)=0;*(s32*)(self+0x26c)=0x375;*(s32*)(self+0x25c)=7;*(s32*)(self+0x258)=0;*(f32*)(self+0x3c)=0.0f;*(f32*)(self+0x40)=0.5f;*(f32*)(self+0x44)=0.0f;break;
case 12:{
fn_80365B5C_initTarget(self);
s32 idx=*(s32*)(self+0x24c);
if(idx>=0){char* obj=fn_80365B5C_getActor(idx);if(obj){Vec* tp=(Vec*)(obj+0xc);JGeometry::TVec3<f32> target(*(JGeometry::TVec3<f32>*)tp);
if(PSVECDistance((Vec*)(self+0xc),tp)>=60.0f){
*(s32*)(self+0x24c)=-1;*(f32*)(self+0x44)=0.0f;*(f32*)(self+0x40)=0.0f;*(f32*)(self+0x3c)=0.0f;*(s32*)(self+0x264)=1;*(s32*)(self+0x268)=0;
}else{fn_80365B5C_faceTarget(self,obj);}
}}
*(s32*)(self+0x26c)=lbl_80474858[*(s32*)(self+0x23c)];*(char**)(self+0x270)=(char*)lbl_80542AD8;*(char**)(self+0x274)=(char*)lbl_80542AC8;*(s32*)(self+0x25c)=**(s8**)(self+0x270);*(s32*)(self+0x264)=**(s8**)(self+0x274);*(s32*)(self+0x268)=0;*(s32*)(self+0x258)=0;break;}
case 13:{
*(s32*)(self+0x23c)=RandomInt(5);if(*(s32*)(self+0x23c)==4){*(s32*)(self+0x23c)=RandomInt(4);*(f32*)(self+0x44)=0.0f;*(f32*)(self+0x40)=0.0f;*(f32*)(self+0x3c)=0.0f;}else{
{const f32* v=&lbl_8050C088[*(s32*)(self+0x23c)*3];*(f32*)(self+0x3c)=v[0];*(f32*)(self+0x40)=v[1];*(f32*)(self+0x44)=v[2];}}
*(s32*)(self+0x26c)=lbl_804745B8[*(s32*)(self+0x23c)+20];*(char**)(self+0x270)=(char*)lbl_80474810;*(char**)(self+0x274)=(char*)lbl_80474834;*(s32*)(self+0x25c)=**(s8**)(self+0x270);*(s32*)(self+0x264)=**(s8**)(self+0x274);*(s32*)(self+0x268)=0;*(s32*)(self+0x258)=1;
*(s32*)(self+0x248)=RandomInt(20)+30;*(f32*)(self+0x80)=-8.0f;*(f32*)(self+0x84)=-8.0f;*(f32*)(self+0x88)=8.0f;*(f32*)(self+0x8c)=8.0f;break;}
case 14:{
*(JGeometry::TVec3<f32>*)(self+0x27c)=*(JGeometry::TVec3<f32>*)(self+0xc);*(s16*)(self+0x240)=RandomInt(0x10000);
*(f32*)(self+0x3c)=0.30000001192092896f*JMACosShort(*(s16*)(self+0x240));*(f32*)(self+0x40)=0.30000001192092896f*JMASinShort(*(s16*)(self+0x240));
f32 radians=JMath::atanTable_.atan2_(*(f32*)(self+0x40),*(f32*)(self+0x3c));u16 ang=(s32)(radians*lbl_80542B50);if(ang>=0x2000 && ang<0x6000) *(s32*)(self+0x23c)=0;else if(ang>=0x6000 && ang<0xa000) *(s32*)(self+0x23c)=2;else if(ang>=0xa000 && ang<0xe000) *(s32*)(self+0x23c)=1;else *(s32*)(self+0x23c)=3;*(s32*)(self+0x248)=RandomInt(20)+64;*(s32*)(self+0x26c)=lbl_804745A8[*(s32*)(self+0x23c)];*(s32*)(self+0x260)=12;*(s32*)(self+0x25c)=12;*(s32*)(self+0x258)=2;break;}
case 16:{
*(f32*)(self+0xc)-=48.0f;*(s32*)(self+0x238)=0;*(f32*)(self+0x44)=0.0f;*(f32*)(self+0x40)=0.0f;*(f32*)(self+0x3c)=0.0f;
*(s32*)(self+0x26c)=0xa3;*(s32*)(self+0x248)=240;*(s32*)(self+0x260)=7;*(s32*)(self+0x258)=2;
JGeometry::TVec3<f32> pos(512.0f*(s32)(*(f32*)(self+0xc)/512.0f)+256.0f,384.0f*(s32)(*(f32*)(self+0x10)/384.0f)+192.0f,0.0f);
for(i=0;i<4;i++){const u16& id=lbl_80542AE8[i];*(void**)(self+0x30c+i*4)=((void*(*)(u32,void*,u16,s32,s32,s32,s32,s32,f32))SpawnParticleEffect)(((Actor*)self)->field_04,(f32*)&pos.x,id,0,0,0,0,1,1.0f);}
fn_80365B5C_findActiveOwl(self);break;}
}
}
#pragma opt_common_subs reset
extern "C" char lbl_804ADF28[];
extern "C" void __dt__5ActorFv(void* this_, s32 flag);
extern "C" void __dl__FPv(void*);
extern "C" char __vt__4EETC[];
extern "C" void* fn_80366D44(void* this_, short how) {
    if (this_) {
        *(void**)this_ = __vt__4EETC;
        if (*(s32*)((char*)this_ + 0x234) == 3) {
            if (*(void**)((char*)this_ + 0x300)) {
                void* base = GetParticleSystem();
                void* mgr = *(void**)((char*)base + 0xc);
                forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(mgr, *(void**)((char*)this_ + 0x300));
                *(void**)((char*)this_ + 0x300) = 0;
            }
        }
        if (*(s32*)((char*)this_ + 0x234) == 0x10) {
            if (*(void**)((char*)this_ + 0x304)) {
                void* base = GetParticleSystem();
                void* mgr = *(void**)((char*)base + 0xc);
                forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(mgr, *(void**)((char*)this_ + 0x304));
                *(void**)((char*)this_ + 0x304) = 0;
            }
            if (*(void**)((char*)this_ + 0x308)) {
                void* base = GetParticleSystem();
                void* mgr = *(void**)((char*)base + 0xc);
                forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(mgr, *(void**)((char*)this_ + 0x308));
                *(void**)((char*)this_ + 0x308) = 0;
            }
            char* p = (char*)this_;
            int i = 0;
            do {
                if (*(void**)(p + 0x30c)) {
                    void* base = GetParticleSystem();
                    void* mgr = *(void**)((char*)base + 0xc);
                    forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(mgr, *(void**)(p + 0x30c));
                    *(void**)(p + 0x30c) = 0;
                }
                i++;
                p += 4;
            } while (i < 4);
        }
        __dt__5ActorFv(this_, 0);
        if (how > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

#include "JSystem/JAudio/JASFakeMatchFSA.h"
