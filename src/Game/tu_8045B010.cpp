#include "types.h"
#include "Game/WaveController.h"

extern "C" void PlayMenuSound(void* a, u32 b, s32 c);
extern "C" void fn_80458F04(void* a, u32 b);
extern "C" void Sound_StartBgm(void* a, u32 b, s32 c, s32 d);
extern "C" void* WaveController_StartSoundImpl(WaveController*, JAISoundID, u32);
extern void* gSoundMgr;
extern JAISoundID gSoundCommands[49];

extern "C" void fn_8045B030(WaveController* controller, u8 command, s8 portValue) {
    JAISoundHandle* handle = NULL;
    u32 fullID = gSoundCommands[command];
    JAISoundID id(fullID);
    u8 group = id.mId.mBytes.mGroupId;
    if (id.mId.mBytes.mSectionId == 1) {
        if (fullID == 0x1000002 || fullID == 0x1000023) {
            fn_80458F04(gSoundMgr, fullID);
        } else {
            Sound_StartBgm(gSoundMgr, fullID, 1, 0);
        }
        return;
    }
    if (group == 2 || group == 1) {
        handle = controller->startSound(id);
    } else if (group == 0) {
        PlayMenuSound(gSoundMgr, fullID, -1);
    } else {
        handle = (JAISoundHandle*)WaveController_StartSoundImpl(controller, JAISoundID(fullID), 0);
    }
    if (portValue != 0 && handle != NULL && handle->sound_ != NULL) {
        handle->sound_->getTrack()->writePort(9, portValue);
    }
}
extern "C" void __ct__Q25JMath13TRandom_fast_FUl(void* self, u32 x);
extern u32 sPitchRandom;
extern s8 sPitchRandomReady;
extern f32 sPlayerVoicePitch[];
#include "JSystem/JAudio/Interface/JAISeMgr.h"
static inline f32 randomWavePitch8045(JMath::TRandom_fast_* random, f32 half, f32 width) {
    f32 epsilon = ((f32*)&__float_epsilon)[0];
    f32 value = random->get_ufloat_1();
    value = width * value;
    return 1.0f + (value - half * (1.0f - epsilon));
}
// The group is handled as a signed byte and compared unsigned.
static inline u8 waveGroup(const s8 group) {
    return (u8)group;
}
#pragma push
#pragma opt_common_subs off
// Start a player sound, interrupting eligible voices and adjusting pitch by player or effect group.
JAISoundHandle* PlayerSound::startSound(JAISoundID soundID) {
    u32 rawID;
    u8 group;
    JAISeMgr* seMgr;
    JAISoundHandle* handle;
    JAISoundID playingID;
    seMgr = *(JAISeMgr**)((u8*)gSoundMgr + 0x34);
    group = soundID.mId.mBytes.mGroupId;
    rawID = soundID;

    switch (rawID) {
    case 0x20037:
        startSound(JAISoundID(0x10002));
        break;
    case 0x20036:
        break;
    case 0x2001f:
    case 0x20035:
    case 0x20054:
    case 0x20055:
    case 0x20056:
    case 0x2005f:
        seMgr->stopSoundID(JAISoundID(0x10003));
        break;
    case 0x20029:
        startSound(JAISoundID(VOICE_09));
        break;
    case EFFECT_RESTART:
        seMgr->stopSoundID(JAISoundID(EFFECT_RESTART));
        break;
    case EFFECT_SINGLE_INSTANCE:
        if (getHandleSoundID(JAISoundID(rawID)) != NULL) {
            return NULL;
        }
        break;
    }

    if (waveGroup(group) == GROUP_VOICE) {
        for (s32 i = 0; i < numHandles_; i++) {
            JAISound* sound = handles_[i].sound_;
            if (sound != NULL) {
                playingID = sound->getID();
                if (playingID.mId.mBytes.mGroupId == GROUP_VOICE &&
                    playingID != VOICE_09 && playingID != VOICE_0D) {
                    sound->stop(0);
                    break;
                }
            }
        }
    }

    handle = (JAISoundHandle*)WaveController_StartSoundImpl(this, soundID, 0);
    if (handle == NULL) {
        return NULL;
    }
    if (handle->sound_ == NULL) {
        return handle;
    }
    if (soundID != EFFECT_FIXED_PITCH && soundID != EFFECT_SINGLE_INSTANCE) {
        if (sPitchRandomReady == 0) {
            __ct__Q25JMath13TRandom_fast_FUl(&sPitchRandom, 0);
            sPitchRandomReady = 1;
        }
        s32 player = mPlayer;
        if (player >= 0 && player < 4) {
            if (waveGroup(group) == GROUP_VOICE) {
                handle->sound_->getAuxiliary().movePitch(sPlayerVoicePitch[player], 0);
            } else if (waveGroup(group) == GROUP_EFFECT) {
                handle->sound_->getAuxiliary().movePitch(
                    randomWavePitch8045((JMath::TRandom_fast_*)&sPitchRandom, 0.015f, 0.03f), 0);
            }
        }
    }
    return handle;
}
#pragma pop

PlayerSound::PlayerSound(s8 player, JGeometry::TVec3f* pos, JKRHeap* heap, u8 handles)
    : WaveController(pos, heap, handles), mPlayer(player) {}

#include "JSystem/JAudio/JASFakeMatchFSA.h"

