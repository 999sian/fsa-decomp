#ifndef GAME_PLAYER_EFFECTS_H
#define GAME_PLAYER_EFFECTS_H

#include "types.h"
#include "JSystem/JGeometry/Vec.h"

// The player object, seen through the particle emitters it keeps alive. NULL: not playing.
// Emitters whose use isn't known are named by offset; the comments give the effect IDs they play.
// A callback block goes to SpawnParticleEffect along with the emitter it follows.
struct PlayerEffects {
    /* 0x0000 */ u8 pad0[0x1250];
    /* 0x1250 */ void* mSoundSources[2];
    /* 0x1258 */ JGeometry::TVec3<f32> mSoundPos;
    /* 0x1264 */ s32 mWarningTimer;
    /* 0x1268 */ JGeometry::TVec3<f32> mAdjustedSoundPos;
    /* 0x1274 */ void* mEmitter1274; // 0xCB, at mEffectPos
    /* 0x1278 */ u8 mCallback1278[0x14];
    /* 0x128C */ void* mEmitter128C; // 0xCC, at mEffectPos
    /* 0x1290 */ u8 mCallback1290[0x14];
    /* 0x12A4 */ JGeometry::TVec3<f32> mEffectPos;
    /* 0x12B0 */ void* mEmitter12B0; // 0x26F
    /* 0x12B4 */ void* mEmitter12B4; // 0x270-0x273, at mEffectPos
    /* 0x12B8 */ void* mEmitter12B8; // 0x266-0x269
    /* 0x12BC */ void* mEmitter12BC; // 0x26A
    /* 0x12C0 */ s32 mPeffActor;     // handle of a 'PEFF' actor, or -1
    /* 0x12C4 */ void* mEmitter12C4; // 0x1AB
    /* 0x12C8 */ void* mEmitter12C8; // 0x54A
    /* 0x12CC */ void* mEmitter12CC; // 0xCB, at mSecondEffectPos
    /* 0x12D0 */ u8 mCallback12D0[0x14];
    /* 0x12E4 */ void* mEmitter12E4; // 0xCC, at mSecondEffectPos
    /* 0x12E8 */ u8 mCallback12E8[0x14];
    /* 0x12FC */ JGeometry::TVec3<f32> mSecondEffectPos;
    /* 0x1308 */ void* mEmitter1308; // 0x565
    /* 0x130C */ u8 mCallback130C[0x20];
    /* 0x132C */ void* mEmitter132C; // 0x242-0x245
    /* 0x1330 */ u8 mCallback1330[0x20];
    /* 0x1350 */ void* mEmitter1350; // 0x28A
    /* 0x1354 */ void* mEmitter1354; // 0x3D3
    /* 0x1358 */ void* mEmitter1358; // 0x3D4
    /* 0x135C */ void* mEmitter135C; // 0x246-0x249
    /* 0x1360 */ void* mEmitter1360;
    /* 0x1364 */ void* mEmitter1364;
    /* 0x1368 */ void* mEmitter1368;
    /* 0x136C */ void* mEmitter136C; // 0x3D3
    /* 0x1370 */ void* mEmitter1370; // 0x3D4
    /* 0x1374 */ void* mEmitter1374; // 0x24E, 0x24F, 0x3D3
    /* 0x1378 */ void* mEmitter1378; // 0x250, 0x251, 0x3D4
    /* 0x137C */ void* mEmitter137C; // 0x285
    /* 0x1380 */ void* mEmitter1380; // 0x286
    /* 0x1384 */ void* mEmitter1384;
    /* 0x1388 */ void* mFormationEmitter; // 0x35E-0x361, one for each formation
    /* 0x138C */ void* mEmitter138C;
    /* 0x1390 */ void* mEmitter1390;
    /* 0x1394 */ void* mEmitter1394;
};

#endif
