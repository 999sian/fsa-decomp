#include "types.h"
// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x8014f078-0x8014f2ec (1 functions). split_file divides it into the game's real files.

// An ADSR volume envelope
struct NaviAdsrInfo {
    u8 mode;  // 0: linear, 1: DLS
    u8 state; // 0: start, 1: attack, 2: decay, 3: sustain, 4: release
    u32 count;
    s32 currentVolume; // 16.16
    s32 currentIndex;  // 16.16
    s32 currentDelta;  // 16.16
    u32 attackTime;
    u32 decayTime;
    u16 sustain;
    u32 releaseTime;
    u8 unk_0x24[2];
    u8 attackMode;
};
extern u16 lbl_802944E8[];
#pragma scheduling 603
#pragma optimization_level 1
#pragma peephole off
extern "C" s32 fn_8014F078(NaviAdsrInfo* adsr) {
    s32 done = 0;
    s32 index;
    u16* volume;
    s32 full;
    switch (adsr->mode) {
    case 0:
        switch (adsr->state) {
        case 0:
            if ((adsr->count = adsr->attackTime) != 0) {
                adsr->state = 1;
                adsr->currentVolume = 0;
                adsr->currentDelta = 0x7FFF0000 / adsr->attackTime;
                break;
            }
        case 1:
            if ((adsr->count = adsr->decayTime) != 0) {
                adsr->state = 2;
                full = 0x7FFF0000;
                adsr->currentVolume = full;
                adsr->currentDelta = -((full - (adsr->sustain << 16)) / adsr->decayTime);
                break;
            }
        case 2:
            if (adsr->sustain != 0) {
                adsr->state = 3;
                adsr->currentVolume = adsr->sustain << 16;
                adsr->currentDelta = 0;
                break;
            }
        case 4:
            adsr->currentVolume = 0;
            done = 1;
            break;
        }
        break;
    case 1:
        switch (adsr->state) {
        case 0:
            if ((adsr->count = adsr->attackTime) != 0) {
                adsr->state = 1;
                if (adsr->attackMode == 0) {
                    adsr->currentVolume = 0;
                    adsr->currentDelta = 0x7FFF0000 / adsr->count;
                } else {
                    adsr->currentVolume = adsr->currentIndex = 0;
                    adsr->currentDelta = (193 << 16) / adsr->count;
                }
                break;
            }
        case 1:
            adsr->count = (adsr->decayTime * ((u32)((193 - adsr->sustain) << 16) / 193)) >> 16;
            if (adsr->count != 0) {
                adsr->state = 2;
                adsr->currentVolume = 0x7FFF0000;
                adsr->currentIndex = 193 << 16;
                adsr->currentDelta = -(((193 - adsr->sustain) << 16) / adsr->count);
                break;
            }
        case 2:
            if (adsr->sustain != 0) {
                adsr->state = 3;
                adsr->currentIndex = adsr->sustain << 16;
                index = 193 - ((adsr->currentIndex + 0x8000) >> 16);
                if (index < 0) {
                    index = 0;
                }
                volume = &lbl_802944E8[index];
                adsr->currentVolume = *volume << 16;
                adsr->currentDelta = 0;
                break;
            }
        case 4:
            adsr->currentVolume = 0;
            done = 1;
            break;
        }
        break;
    }
    return done;
}
#pragma peephole reset
#pragma opt_propagation reset
#pragma scheduling reset
