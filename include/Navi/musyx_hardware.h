#ifndef NAVI_MUSYX_HARDWARE_H
#define NAVI_MUSYX_HARDWARE_H

#include "types.h"

// DSP-side voice, separate from the 0x404-byte synth voice.
typedef struct HardwareVoice {
    u8 pad00[0x1c];
    u32 priority;
    u8 pad20[0x70 - 0x20];
    u16 sampleId;
    u8 pad72[0x90 - 0x72];
    u8 sampleType;
    u8 pad91[3];
    u32 loopBuffer;
    u32 loopLength;
    u8 virtualSampleState;
    u8 pad9d[3];
    u8 loopPS;
    u8 pada1[0xec - 0xa1];
    u8 active;
    u8 padded[7];
} HardwareVoice; // Size: 0xf4

typedef struct MemoryHooks {
    void* (*allocate)(u32 size);
    void (*release)(void* ptr);
} MemoryHooks;

extern HardwareVoice* lbl_802FF4BC;
extern MemoryHooks lbl_802FF4EC;

#endif
