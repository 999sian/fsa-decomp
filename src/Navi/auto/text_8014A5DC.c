// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x8014a5dc-0x8014a76c (1 functions). split_file divides it into the game's real files.
#include "dolphin/types.h"

struct NaviPitchState {
    /* 0x000 */ u8 field_0x0[0x124];
    /* 0x124 */ u32 mBaseKeyRate;   // key << 24 | sample rate
    /* 0x128 */ u32 mTargetRate;    // sample rate in the low 24 bits
    /* 0x12C */ u16 mNote;
    /* 0x12E */ s8 mCents;
};

// Frequency ratio of each semitone of an octave, 4.12 fixed point.
extern "C" u16 lbl_80293CA0[13];

#pragma scheduling 603
extern "C" void fn_8014A5DC(NaviPitchState* state) {
    int octave;
    int note;
    u32 ratio;
    u32 target = state->mTargetRate & 0xFFFFFF;
    u32 base = state->mBaseKeyRate & 0xFFFFFF;
    u16* table = lbl_80293CA0;

    if (base == target) {
        state->mNote = state->mBaseKeyRate >> 24;
        state->mCents = 0;
    } else if (base < target) {
        ratio = (target << 12) / base;
        for (octave = 0; octave < 11; octave++) {
            if ((ratio >> 12) < (1 << (octave + 1))) {
                break;
            }
        }
        ratio /= (1 << octave);
        note = 11;
        while (true) {
            if (ratio > table[note]) {
                break;
            }
            note--;
        }
        int shift = octave * 12 + note;
        state->mNote = (state->mBaseKeyRate >> 24) + shift;
        state->mCents = (ratio - table[note]) * 100 / (table[note + 1] - table[note]);
    } else {
        ratio = (base << 12) / target;
        for (octave = 0; octave < 11; octave++) {
            if ((ratio >> 12) < (1 << (octave + 1))) {
                break;
            }
        }
        ratio /= (1 << octave);
        note = 11;
        while (true) {
            if (ratio > table[note]) {
                break;
            }
            note--;
        }
        int shift = note + octave * 12;
        int key = state->mBaseKeyRate >> 24;
        if (shift > key) {
            state->mCents = 0;
            state->mNote = 0;
        } else {
            state->mNote = key - shift;
            state->mCents = (table[note] - ratio) * 100 / (table[note + 1] - table[note]);
        }
    }
}
#pragma scheduling reset
