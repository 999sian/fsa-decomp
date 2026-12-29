// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x80148af8-0x80148d3c (1 functions). split_file divides it into the game's real files.
#include "types.h"

#pragma scheduling 603

typedef struct AdpcmStreamInfo {
    s16 coefTab[8][2];
} AdpcmStreamInfo;

typedef struct StreamInfo {
    /* 0x00 */ u32 handle;
    /* 0x04 */ u8 unk_0x04[4];
    /* 0x08 */ u8 state;
    /* 0x09 */ u8 unk_0x09[0x17];
    /* 0x20 */ u16 numCoef;
    /* 0x22 */ u8 unk_0x22[6];
    /* 0x28 */ s16 coefTab[8][2];
    /* 0x48 */ u8 unk_0x48[0x18];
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

#pragma dont_inline on
extern "C" void fn_80148AF8(u32 handle, AdpcmStreamInfo* adpcmInfo)
{
    StreamInfo* streams = lbl_802D5CA8;
    StreamInfo* stream = streams;
    u32 i;
    u32 j;
    u32 index;

    fn_80158D4C();
    for (i = 0; i < 64; ++i, ++stream) {
        if (stream->state != 0 && handle == stream->handle) {
            index = i;
            goto found;
        }
    }
    index = 0xffffffff;
found:
    i = index;
    if (i != 0xffffffff) {
        for (j = 0; j < 8; ++j) {
            streams[i].coefTab[j][0] = adpcmInfo->coefTab[j][0];
            streams[i].coefTab[j][1] = adpcmInfo->coefTab[j][1];
        }
        streams[i].numCoef = 8;
        if (streams[i].nextHandle != 0xffffffff) {
            fn_80148AF8(streams[i].nextHandle, adpcmInfo);
        }
    }
    fn_80158D14();
}
#pragma dont_inline reset
