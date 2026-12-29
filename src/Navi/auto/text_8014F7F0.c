// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x8014f7f0-0x8014f9d8 (1 functions). split_file divides it into the game's real files.
#include "types.h"

extern "C" u32 aramGetStreamBufferAddress(u32 id, u32* size);
extern "C" void fn_80157A54(int voice, u32 buffer, u32 length);
extern "C" u8 fn_80157A88(int voice);
extern "C" u16 fn_80157A9C(int voice);

struct NaviVirtualSampleInfo {
    u16 sampleId;
    u16 instanceId;
    u8 unk_0x4[8];
};

// One ARAM stream buffer a virtual sample plays from
struct NaviVirtualSampleBuffer {
    u8 state; // 0: free
    u8 unk_0x1;
    u8 sampleType;
    u8 voice;
    u32 last;
    u8 unk_0x8[8];
    NaviVirtualSampleInfo info;
    u8 unk_0x1C[8];
};

struct NaviVirtualSamples {
    u8 bufferCount;
    u32 bufferLength;
    NaviVirtualSampleBuffer buffers[64];
    u8 voices[64]; // the buffer each voice uses, 0xFF: none
    u16 nextInstanceId;
    s32 (*callback)(u8 reason, NaviVirtualSampleInfo* info);
};

extern "C" NaviVirtualSamples lbl_802E2BC0;

#pragma scheduling 603
extern "C" u32 fn_8014F7F0(u8 voice) {
    NaviVirtualSamples* vs = &lbl_802E2BC0;
    NaviVirtualSampleBuffer* entry;
    u8 i;
    u8 buffer;
    u32 slot;
    u16 id;

    for (i = 0, entry = vs->buffers; i < vs->bufferCount; ++i, ++entry) {
        if (entry->state != 0 && entry->voice == voice) {
            entry->state = 0;
            vs->voices[entry->voice] = 0xFF;
        }
    }

    for (buffer = 0, entry = vs->buffers; buffer < vs->bufferCount; ++buffer, ++entry) {
        if (entry->state == 0) {
            vs->buffers[buffer].state = 1;
            vs->buffers[buffer].last = 0;
            goto found;
        }
    }
    buffer = 0xFF;
found:
    slot = buffer;
    vs->voices[voice] = buffer;
    if (slot != 0xFF) {
        fn_80157A54(voice, aramGetStreamBufferAddress(vs->voices[voice], NULL), vs->bufferLength);
        vs->buffers[slot].info.sampleId = fn_80157A9C(voice);

        do {
            id = vs->nextInstanceId++;
            for (i = 0, entry = vs->buffers; i < vs->bufferCount; ++i, ++entry) {
                if (entry->state != 0 && entry->info.instanceId == id) {
                    break;
                }
            }
        } while (i != vs->bufferCount);

        vs->buffers[slot].info.instanceId = id;
        vs->buffers[slot].sampleType = fn_80157A88(voice);
        vs->buffers[slot].voice = voice;
        if (vs->callback != NULL) {
            vs->callback(0, &vs->buffers[slot].info);
            return (vs->buffers[slot].info.instanceId << 8) | (voice & 0xFF);
        }
        fn_80157A54(voice, 0, 0);
    } else {
        fn_80157A54(voice, 0, 0);
    }
    return -1;
}
#pragma scheduling reset
