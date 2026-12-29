// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x8014a280-0x8014a45c (1 functions). split_file divides it into the game's real files.
#include "Navi/musyx_input.h"

// A step of a sound macro: the command and its parameters.
struct MSTEP {
    u32 para[2];
};

struct HardwareSampleInfo {
    /* 0x00 */ u32 info; // key << 24 | rate
    /* 0x04 */ u32 unk_0x04[2];
    /* 0x0C */ u32 offset;
    /* 0x10 */ u32 length;
    /* 0x14 */ u32 unk_0x14[3];
};

#define VOICE_FLAG_SAMPLE_STARTED 0x20ULL

extern HardwareSampleInfo lbl_802E1BE0; // the sample being started

extern "C" s32 fn_80149864(u16 id, HardwareSampleInfo* info);
extern "C" void fn_801576A8(int id, u16 sample, const HardwareSampleInfo* info, u32 reset, u32 priority, u32 param, u32 init, u8 flag);
extern "C" void fn_8014A5DC(SYNTH_VOICE* voice);
extern "C" void fn_80145D0C(void* voice);

#pragma scheduling 603
extern "C" void fn_8014A280(SYNTH_VOICE* voice, MSTEP* step) {
    HardwareSampleInfo* info = (HardwareSampleInfo*)&lbl_802E1BE0;
    u16 sample = step->para[0] >> 8;
    u32 reset;
    u32 init;

    if (fn_80149864(sample, info) == 0) {
        switch ((u8)(step->para[0] >> 24)) {
        case 0:
            info->offset = step->para[1];
            break;
        case 1:
            info->offset = (u8)(0x7f - (voice->volume >> 16)) * step->para[1] / 0x7f;
            break;
        case 2:
            info->offset = (u8)(voice->volume >> 16) * step->para[1] / 0x7f;
            break;
        default:
            info->offset = 0;
            break;
        }

        if (info->offset >= info->length) {
            info->offset = info->length - 1;
        }

        reset = (VOICE_FLAGS(voice) & 0x100ULL) == 0;
        init = (VOICE_FLAGS(voice) & 0x80000000000ULL) == 0;
        fn_801576A8(voice->id & 0xff, sample, info, reset, (voice->priority << 24) | (voice->age >> 15),
                    voice->id, init, voice->unk_0x193);

        voice->sampleInfo = info->info;
        if (voice->playFrequency != 0xffffffff) {
            fn_8014A5DC(voice);
        }
        VOICE_FLAGS(voice) |= VOICE_FLAG_SAMPLE_STARTED;
        fn_80145D0C(voice);
    }
}
#pragma scheduling reset
