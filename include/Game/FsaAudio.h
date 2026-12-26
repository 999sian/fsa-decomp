#ifndef GAME_FSAAUDIO_H
#define GAME_FSAAUDIO_H

#include "JSystem/JAudio/Interface/JAISeMgr.h"
#include "JSystem/JAudio/Interface/JAISeqMgr.h"
#include "JSystem/JAudio/Interface/JAISound.h"
#include "JSystem/JAudio/JAUSectionHeap.h"
#include "JSystem/JAudio/JAUSoundMgr.h"
#include "JSystem/JAudio/JAUSoundObject.h"
#include "JSystem/JAudio/System/JASAudioReseter.h"
#include "types.h"

enum {
    FSA_AUDIO_PLAYER_MAX = 4,

    // FsaAudio::mMusicChangeTimer when no music is waiting to start
    FSA_MUSIC_CHANGE_NONE = -1,

    // Channel argument of PlayMenuSound: play on the shared sound object
    FSA_SOUND_CHANNEL_SHARED = -1,

    // Sound 0x30089 starts after sound 0x3002F was requested on this many frames in a row
    FSA_HELD_SOUND_FRAMES = 45,
    FSA_SOUND_HELD = 0x30089,

    FSA_SOUND_DEFERRED = 0x48, // only plays from the audio update
};

// The game's audio manager (gSoundMgr)
struct FsaAudio {
    /* 0x00 */ u32 mFrameCount;
    /* 0x04 */ u8 mDisabled;    // no music or jingle is started while set
    /* 0x05 */ u8 mPlayerCount; // decides how far the players' sounds are panned
    /* 0x06 */ u8 unk_0x06;
    /* 0x07 */ u8 unk_0x07;
    /* 0x08 */ f32 mListenerPos[3]; // x, z, y
    /* 0x14 */ JAUSoundObject* mSharedSounds;
    /* 0x18 */ JAUSoundObject* mPlayerSounds[FSA_AUDIO_PLAYER_MAX];
    /* 0x28 */ JAUSoundObject* mHeldSound;
    /* 0x2C */ JASAudioReseter* mReseter;
    /* 0x30 */ JAUSoundMgr* mSoundMgr;
    /* 0x34 */ JAISeMgr* mSeMgr;
    /* 0x38 */ JAISeqMgr* mSeqMgr;
    /* 0x3C */ void* mAudience;
    /* 0x40 */ void* mSoundInfo;
    /* 0x44 */ JAUSectionHeap* mSectionHeap;
#if !defined(VERSION_G4SJ01)
    /* 0x48 */ u32 unk_0x48;
#endif
    /* 0x4C */ f32 mMusicVolume;
    /* 0x50 */ f32 mJingleVolume;
    /* 0x54 */ f32 mMusicDuck; // multiplies mMusicVolume; 0 while a jingle plays
    /* 0x58 */ u32 mCurrentMusic;
    /* 0x5C */ u32 mNextMusic;
    /* 0x60 */ u32 mRequestedMusic;
    /* 0x64 */ s32 mMusicChangeTimer; // frames waited since the old music was told to stop
    /* 0x68 */ u8 mMusicActive;
    /* 0x69 */ u8 mMusicMuted;
    /* 0x6A */ u8 mDeferredSoundPending; // FSA_SOUND_DEFERRED plays on the next update
    /* 0x6B */ u8 mSound30001Cooldown;
    /* 0x6C */ u8 mSound0ACooldown;
    /* 0x6D */ u8 mSound03Cooldown; // blocks sounds 3 and 0x42
    /* 0x70 */ u32 mSound400D9Step; // which of the six variations is next
    /* 0x74 */ u8 mSound03Blocked;
    /* 0x75 */ u8 mSoundHeld; // sound 0x3002F was requested this frame
    /* 0x78 */ u32 mSoundHeldFrames;
    /* 0x7C */ u8 mResetting;
    /* 0x80 */ JAISoundHandle mMusic;
    /* 0x84 */ JAISoundHandle mJingle;
    /* 0x88 */ u8 unk_0x88;
    /* 0x89 */ u8 mObjectSoundsBlocked; // until the music ends
    /* 0x8A */ u8 mObjectSoundsPaused;
    /* 0x8B */ u8 mMusicEffect; // slower, lower and quieter music with full reverb
    /* 0x8C */ u8 unk_0x8C;
    /* 0x8D */ u8 mMusicPortValue; // nonzero: write 1 to port 0 of the music's track at its start
    /* 0x8E */ u8 mPaused;
};

#endif
