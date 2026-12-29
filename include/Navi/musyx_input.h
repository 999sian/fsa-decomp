#ifndef NAVI_MUSYX_INPUT_H
#define NAVI_MUSYX_INPUT_H

#include "types.h"

// Voice input slots double as bit indices in the dirty mask.
typedef enum VoiceInput {
    INPUT_VOLUME,
    INPUT_PANNING,
    INPUT_SURROUND,
    INPUT_PITCH_BEND,
    INPUT_DOPPLER,
    INPUT_MODULATION,
    INPUT_PEDAL,
    INPUT_PORTAMENTO,
    INPUT_PRE_AUX_A,
    INPUT_REVERB,
    INPUT_PRE_AUX_B,
    INPUT_POST_AUX_B,
    INPUT_TREMOLO,
    INPUT_COUNT
} VoiceInput;

typedef struct CTRL_SOURCE {
    /* 0x00 */ u8 controller;
    /* 0x01 */ u8 flags;
    /* 0x04 */ u32 scale;
} CTRL_SOURCE;

typedef struct CTRL_DEST {
    /* 0x00 */ CTRL_SOURCE sources[4];
    /* 0x20 */ u16 value;
    /* 0x22 */ u8 sourceCount;
} CTRL_DEST; // Size: 0x24

struct MSTEP; // a step of a sound macro

// SYNTH_VOICE::macState
typedef enum MAC_STATE {
    MAC_STATE_RUNNABLE,
    MAC_STATE_YIELDED,
    MAC_STATE_STOPPED
} MAC_STATE;

// Events a voice's macro can set a trap for: the macro goes on somewhere else when one happens.
typedef enum MAC_TRAP {
    MAC_TRAP_KEYOFF,
    MAC_TRAP_SAMPLE_END,
    MAC_TRAP_MESSAGE,
    MAC_TRAP_COUNT
} MAC_TRAP;

// SYNTH_VOICE::cFlags. It is a u64 that isn't aligned to 8 bytes: use VOICE_FLAGS for all of it.
#define VOICE_FLAGS(voice) (*(u64*)(voice)->cFlags)
#define VOICE_FLAG_WAIT_KEYOFF 0x4ULL // the macro waits for a key off
#define VOICE_FLAG_KEYOFF 0x8ULL
#define VOICE_FLAG_WAIT_SAMPLE_END 0x40000ULL // the macro waits for the end of the sample
#define VOICE_FLAG_PEDAL 0x10000000000ULL // the sustain pedal is down
#define VOICE_FLAG_PEDAL_KEYOFF 0x40000000000ULL // a key off is held back until the pedal is released

// A MusyX voice, as far as it is known.
typedef struct SYNTH_VOICE {
    /* 0x000 */ u8 unk_0x000[0x34];
    /* 0x034 */ struct MSTEP* addr; // start of the macro, NULL for none
    /* 0x038 */ struct MSTEP* curAddr; // its next step
    /* 0x03C */ struct SYNTH_VOICE* nextMacActive;
    /* 0x040 */ struct SYNTH_VOICE* prevMacActive;
    /* 0x044 */ struct SYNTH_VOICE* nextTimeQueueMacro;
    /* 0x048 */ struct SYNTH_VOICE* prevTimeQueueMacro;
    /* 0x04C */ s32 macState; // MAC_STATE
    /* 0x050 */ struct MSTEP* trapEventAddr[MAC_TRAP_COUNT]; // where to go on, NULL when there is no trap
    /* 0x05C */ struct MSTEP* trapEventCurAddr[MAC_TRAP_COUNT];
    /* 0x068 */ u8 trapEventAny; // whether any trap is set
    /* 0x069 */ u8 unk_0x069[0x8B];
    /* 0x0F4 */ u32 id; // the low byte is the voice's index
    /* 0x0F8 */ u8 unk_0x0F8[0x14];
    /* 0x10C */ u8 priority;
    /* 0x110 */ u32 age;
    /* 0x114 */ u32 cFlags[2]; // high word first
    /* 0x11C */ u8 unk_0x11C[5];
    /* 0x121 */ u8 midiChannel;
    /* 0x122 */ u8 midiSet;
    /* 0x123 */ u8 unk_0x123;
    /* 0x124 */ u32 sampleInfo; // the sample's key << 24 | its rate
    /* 0x128 */ u32 playFrequency; // -1 for none
    /* 0x12C */ u16 curNote;
    /* 0x12E */ s8 curDetune; // cents
    /* 0x12F */ u8 unk_0x12F[0x25];
    /* 0x154 */ u32 volume; // 16.16
    /* 0x158 */ u8 unk_0x158[0x3B];
    /* 0x193 */ u8 unk_0x193;
    /* 0x194 */ u8 unk_0x194[0x80];
    /* 0x214 */ u32 dirtyInputs;
    /* 0x218 */ CTRL_DEST inputs[INPUT_COUNT];
} SYNTH_VOICE;

extern u16 fn_801564BC(SYNTH_VOICE* voice, CTRL_DEST* dest, u8 channel, u8 set);

static inline u16 getVoiceInput(SYNTH_VOICE* voice, VoiceInput input)
{
    u32 mask = 1u << input;
    if (!(voice->dirtyInputs & mask)) {
        return voice->inputs[input].value;
    }
    voice->dirtyInputs &= ~mask;
    return fn_801564BC(voice, &voice->inputs[input], voice->midiChannel, voice->midiSet);
}

extern u32 lbl_802EB5D0[][16];

static inline u16 getAuxInput(CTRL_DEST inputs[][4], const u32* masks, u8 studio, u8 input,
                              u8 channel, u8 set)
{
    u32 mask = masks[input];
    u32 changed = !!(mask & lbl_802EB5D0[set][channel]);
    if (changed) {
        lbl_802EB5D0[set][channel] &= ~mask;
    }
    if (!changed) {
        return inputs[studio][input].value;
    }
    return fn_801564BC(NULL, &inputs[studio][input], channel, set);
}

#endif
