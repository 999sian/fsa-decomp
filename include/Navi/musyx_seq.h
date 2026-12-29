#ifndef NAVI_MUSYX_SEQ_H
#define NAVI_MUSYX_SEQ_H

#include "types.h"

// Sequencer of MusyX, the sound library. Names follow the library's where they are known.

#define SEQ_MAX_NOTES 256
#define SEQ_MAX_INSTANCES 8
#define SEQ_MAX_SECTIONS 16

#define SEQ_ID_ERROR 0xffffffff
// Set in a sequence id that stands for the song a running cross fade is about to start.
#define SEQ_ID_CROSSFADE 0x80000000
#define SEQ_ID_MASK 0x7fffffff

// SND_CROSSFADE::flags
#define SND_CROSSFADE_PAUSENEW 0x08   // start the new song paused
#define SND_CROSSFADE_TRACKMUTE 0x10  // trackMute2 is valid
#define SND_CROSSFADE_SPEED 0x20      // speed2 is valid

// SEQ_INSTANCE::state
enum SEQ_STATE {
    SEQ_STATE_ACTIVE = 1,
    SEQ_STATE_PAUSED = 2
};

// A sounding note, waiting for its key off.
struct SEQ_NOTE {
    /* 0x00 */ SEQ_NOTE* next;
    /* 0x04 */ SEQ_NOTE* prev;
    /* 0x08 */ u8 unk_0x8[0xC];
};  // Size: 0x14

// Cross fade from one song ("1") to another ("2").
struct SND_CROSSFADE {
    /* 0x00 */ u8 unk_0x0[0x20];
    /* 0x20 */ u32 trackMute2[2];
    /* 0x28 */ u16 speed2;
    /* 0x2A */ u8 flags;
};  // Size: 0x2C

// A track's next event. Each track has one, linked into its section's list while it waits to be played.
struct SEQ_EVENT {
    /* 0x00 */ SEQ_EVENT* next;
    /* 0x04 */ SEQ_EVENT* prev;
    /* 0x08 */ u32 time;
    /* 0x0C */ u8 unk_0xC[8];
    /* 0x14 */ u8 type;
    /* 0x15 */ u8 trackId;
    /* 0x16 */ u8 unk_0x16[2];
};  // Size: 0x18

// Tracks that share a tempo and loop together.
struct SEQ_SECTION {
    /* 0x00 */ u8 unk_0x0[0x1C];
    /* 0x1C */ SEQ_EVENT* globalEventRoot;  // the tracks' next events, earliest first
    /* 0x20 */ u8 unk_0x20[0x12];
    /* 0x32 */ u16 speed;
    /* 0x34 */ u8 unk_0x34[4];
};  // Size: 0x38

// A song being played.
struct SEQ_INSTANCE {
    /* 0x0000 */ SEQ_INSTANCE* next;
    /* 0x0004 */ SEQ_INSTANCE* prev;
    /* 0x0008 */ u8 state;  // SEQ_STATE
    /* 0x0009 */ u8 index;  // in SEQ_DATA::instance
    /* 0x000A */ u8 unk_0xA[2];
    /* 0x000C */ u32 publicId;
    /* 0x0010 */ u8 unk_0x10[0x10C];
    /* 0x011C */ u32 trackMute[2];  // one bit per track
    /* 0x0124 */ u8 unk_0x124[0xD48];
    /* 0x0E6C */ SEQ_NOTE* noteUsed;
    /* 0x0E70 */ u8 unk_0xE70[0x40];
    /* 0x0EB0 */ SND_CROSSFADE syncCrossInfo;
    /* 0x0EDC */ u8 unk_0xEDC[8];
    /* 0x0EE4 */ SEQ_EVENT event[SEQ_MAX_TRACKS];
    /* 0x14E4 */ u8* trackSectionTab;  // each track's section; NULL when all are in section 0
    /* 0x14E8 */ SEQ_SECTION section[SEQ_MAX_SECTIONS];
};  // Size: 0x1868

// The notes and the instances lie next to each other; some functions reach both from the notes' address.
struct SEQ_DATA {
    /* 0x0000 */ SEQ_NOTE note[SEQ_MAX_NOTES];
    /* 0x1400 */ SEQ_INSTANCE instance[SEQ_MAX_INSTANCES];
};

#endif
