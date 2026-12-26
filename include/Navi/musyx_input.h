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

// Input-related fields of a MusyX voice.
typedef struct SYNTH_VOICE {
    /* 0x000 */ u8 unk_0x0[0x121];
    /* 0x121 */ u8 midiChannel;
    /* 0x122 */ u8 midiSet;
    /* 0x123 */ u8 unk_0x123[0xF1];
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
