#ifndef NAVI_MRVSND_H
#define NAVI_MRVSND_H

#include "types.h"
#include "sdk/Dolphin/dvd.h"

// "mrvsnd" (the name in its error messages): Navi Trackers' sound player.

#define SOUND_SOURCE_MAX 0x40
#define SOUND_SOURCE_OWNER_MAX 0x10

// SoundSource::state. The names are the ones the game's debug listing prints.
enum SoundSourceState {
    SOUND_SOURCE_FREE = 0,
    SOUND_SOURCE_READ = 1, // being read from the disc
    SOUND_SOURCE_PEND = 2, // released during the read: freed when it ends
    SOUND_SOURCE_OK = 3,   // loaded
};

// A sound file loaded from the disc, shared by the units that play it.
struct SoundSource {
    /* 0x00 */ u8 state; // SoundSourceState
    /* 0x01 */ u8 ownerCount;
    /* 0x02 */ u8 owners[SOUND_SOURCE_OWNER_MAX]; // units using the source
    /* 0x12 */ u8 isRight; // the file whose name ends in 'r' instead
    /* 0x14 */ s32 soundId;
    /* 0x18 */ void* data;
    /* 0x1C */ u32 dataSize;
    /* 0x20 */ DVDFileInfo fileInfo;
}; // size 0x5C

#define SOUND_ALLOC_MAX 0x100

// One live allocation from the OS heap ("sndAllocList" in the error messages).
struct SoundAlloc {
    /* 0x0 */ void* ptr; // NULL: the entry is free
    /* 0x4 */ s32 size;
    /* 0x8 */ s16 unk_0x8;
    /* 0xA */ u8 unk_0xA;
    /* 0xB */ u8 unk_0xB;
}; // size 0xC

#define MRVSND_TRACK_COUNT 2
#define MRVSND_TRACK_HANDLE_BASE 0x8000 // track n plays under the sound handle 0x8000 + n

// How loud a playing sound is meant to be
enum MrvsndVolumeMode {
    MRVSND_VOLUME_FULL = 1,
    MRVSND_VOLUME_HALF = 2,
    MRVSND_VOLUME_FADE_OUT = 3
};

enum MrvsndTrackState {
    MRVSND_TRACK_STOPPED = 0,
    MRVSND_TRACK_PLAYING = 1,
    MRVSND_TRACK_FADING_OUT = 2
};

struct MrvsndTrack {
    /* 0x0 */ u16 soundId;
    /* 0x2 */ u8 state;      // MrvsndTrackState
    /* 0x3 */ u8 volumeMode; // MrvsndVolumeMode
}; // size 0x4

struct MrvsndTrackWork {
    /* 0x00 */ u32 unk_0x00;
    /* 0x04 */ u32 unk_0x04;
    /* 0x08 */ MrvsndTrack tracks[MRVSND_TRACK_COUNT]; // track 0 is halved while track 1 plays
    /* 0x10 */ u32 unk_0x10;
    /* 0x14 */ s32 unk_0x14;
    /* 0x18 */ u32 unk_0x18;
    /* 0x1C */ u8 unk_0x1C;
}; // size 0x20

#define MRVSND_UNIT_MAX 0x10
#define MRVSND_HANDLE_MIN 1
#define MRVSND_HANDLE_MAX 0xFFFF

enum MrvsndUnitState {
    MRVSND_UNIT_FREE = 0,
    MRVSND_UNIT_LOADING = 1, // waiting for its sound source
    MRVSND_UNIT_PLAYING = 2
};

// One sound being played. The caller picks the handle it's found by.
struct MrvsndUnit {
    /* 0x00 */ s32 soundId;
    /* 0x04 */ s32 unk_0x04;
    /* 0x08 */ u16 handle; // 0: the unit is free
    /* 0x0A */ u16 volume;
    /* 0x0C */ f32 pitch;
    /* 0x10 */ u16 fadeStep;  // volume change per update
    /* 0x12 */ u8 state;      // MrvsndUnitState
    /* 0x13 */ u8 volumeMode; // MrvsndVolumeMode
    /* 0x14 */ u8 pan;        // 0x40: center
    /* 0x15 */ u8 unk_0x15;
    /* 0x16 */ u8 index;
}; // size 0x18

#endif
