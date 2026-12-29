// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x801490d8-0x80149380 (1 functions). split_file divides it into the game's real files.
#include "types.h"

#pragma scheduling 603

typedef struct StreamInfo {
    /* 0x00 */ u32 handle;
    /* 0x04 */ u8 unk_0x04[4];
    /* 0x08 */ u8 state;
    /* 0x09 */ u8 unk_0x09[0x17];
    /* 0x20 */ u16 numCoef;
    /* 0x22 */ u8 unk_0x22[6];
    /* 0x28 */ s16 coefTab[8][2];
    /* 0x48 */ u32 voice;
    u32 unk_0x4C;
    u32 rate;
    u8 unk_0x54[0xC];
    /* 0x60 */ u32 nextHandle;
} StreamInfo;

extern StreamInfo lbl_802D5CA8[64];
extern "C" void fn_80158D4C(void);
extern "C" void fn_80158D14(void);

static inline u32 getPrivateIndex(u32 handle)
{
    u32 i;
    for (i = 0; i < 64; ++i) {
        if (lbl_802D5CA8[i].state != 0 && handle == lbl_802D5CA8[i].handle) {
            return i;
        }
    }
    return 0xffffffff;
}
extern u32 lbl_802D4A80[];
extern f32 lbl_80301930;
extern "C" u32 fn_8014810C(u32);
extern "C" void fn_80157B28(u32, s32);

#pragma opt_dead_assignments off
#pragma dont_inline on
extern "C" void fn_801490D8(u32 handle, u32 rate)
{
    StreamInfo* streams = lbl_802D5CA8;
    StreamInfo* stream = streams;
    fn_80158D4C();
    u32 index;
    for (index = 0; index < 64; ++index, ++stream) {
        if (stream->state != 0 && handle == stream->handle) goto found;
    }
    index = 0xffffffff;
found:
    if (index != 0xffffffff) {
        u32* rates = &streams[0].rate;
        rates[index * 25] = rate;
        u8* states = &streams[0].state;
        if (states[index * 100] == 2) {
            fn_80157B28(lbl_802D5CA8[index].voice, (s32)(lbl_80301930 * rate / lbl_802D4A80[0]));
        }
        u32* links = &streams[0].nextHandle;
        u32 next = links[index * 25];
        if (next != 0xffffffff) {
            fn_80158D4C();
            index = fn_8014810C(next);
            if (index != 0xffffffff) {
                rates[index * 25] = rate;
                if (states[index * 100] == 2) {
                    fn_80157B28(lbl_802D5CA8[index].voice, (s32)(lbl_80301930 * rate / lbl_802D4A80[0]));
                }
                next = links[index * 25];
                if (next != 0xffffffff) {
                    fn_801490D8(next, rate);
                }
            }
            fn_80158D14();
        }
    }
    fn_80158D14();
}
