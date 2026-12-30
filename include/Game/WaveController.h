#ifndef GAME_WAVECONTROLLER_H
#define GAME_WAVECONTROLLER_H

#include "JSystem/JAudio/JAUSoundObject.h"
#include "JSystem/JKernel/JKRDisposer.h"

// JAUSoundObject has its vptr at 0x08; JKRDisposer is the second base at 0x18.
class WaveController : public JAUSoundObject, public JKRDisposer {
public:
    WaveController(JGeometry::TVec3f* pos, JKRHeap* heap, u8 handles);
    virtual bool stopOK(JAISoundHandle& handle);
    virtual JAISoundHandle* startSound(JAISoundID id);
    virtual ~WaveController();

    u8 m30;
    u8 m31;
    JGeometry::TVec3f* mPos;
    JGeometry::TVec3f mPosCopy;
    u8 m44;
    u8 m45;
    f32 m48;
    f32 m4C;
    u8 m50;
    u8 m51;
    u8 m52;
    JAISoundID m54;
    JAISoundID m58;
};

class PlayerSound : public WaveController {
public:
    enum SoundGroup {
        GROUP_VOICE = 1,
        GROUP_EFFECT = 2
    };

    enum SoundID {
        VOICE_09 = 0x10009,
        VOICE_0D = 0x1000D,
        EFFECT_RESTART = 0x20032,
        EFFECT_FIXED_PITCH = 0x20033,
        EFFECT_SINGLE_INSTANCE = 0x20049
    };

    PlayerSound(s8 player, JGeometry::TVec3f* pos, JKRHeap* heap, u8 handles);
    virtual JAISoundHandle* startSound(JAISoundID id);
    virtual ~PlayerSound();

    /* 0x5C */ s8 mPlayer;
};

#endif
