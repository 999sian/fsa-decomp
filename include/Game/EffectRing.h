#ifndef GAME_EFFECT_RING_H
#define GAME_EFFECT_RING_H

#include "JSystem/JParticle/JPAEmitter.h"

struct EffectRing {
    enum { EmitterCount = 7, RotationStep = 0x16A, AngleSpacing = 0x1F70 };

    f32 x, y, z;
    s32 _0C;
    s32 _10;
    u8 unk_14[0x20];
    JPABaseEmitter* emitters[EmitterCount];
    JPABaseEmitter* extraEmitter;
    f32 alpha;
    f32 targetAlpha;
    u8 stopping;
    s16 angle;
};

#endif
