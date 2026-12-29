// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x8014826c-0x80148518 (1 functions). split_file divides it into the game's real files.
#include "types.h"

#pragma scheduling 603
typedef struct StreamInfo {
    u32 handle;
    u8 unk4[4];
    u8 state;
    u8 format;
    u8 unkA[6];
    u32 buffer;
    u8 unk14[0x34];
    u32 voice;
    u8 unk4C[0x11];
    u8 unk5D;
    u8 unk5E[2];
    u32 nextHandle;
} StreamInfo;
extern StreamInfo lbl_802D5CA8[64];
extern "C" void fn_80158D4C(void);
extern "C" void fn_80158D14(void);
extern "C" void fn_801580C4(u32, u32, u32, u8, u32, u32);
extern "C" void fn_80157AB0(u32, u32);

#pragma opt_common_subs off
extern "C" void fn_8014826C(u32 handle, u32 start, u32 length, u32 start2, u32 length2)
{
    StreamInfo* streams = lbl_802D5CA8;
    fn_80158D4C();
    u32 index;
    StreamInfo* stream = streams;
    for (index = 0; index < 64; ++index, ++stream) {
        if (stream->state != 0 && handle == stream->handle) goto found;
    }
    index = 0xffffffff;
found:
    if (index != 0xffffffff) {
        u8* format = &streams[index].format;
        switch (*format) {
        case 0:
            start *= 2;
            length *= 2;
            start2 *= 2;
            length2 *= 2;
            break;
        case 1:
            start = start / 14 * 8;
            length = (length + 13) / 14 * 8;
            start2 = start2 / 14 * 8;
            length2 = (length2 + 13) / 14 * 8;
            break;
        }
        if (length) {
            fn_801580C4(streams[index].buffer, start, length, streams[index].unk5D, 0, 0);
        }
        if (length2) {
            fn_801580C4(streams[index].buffer, start2, length2, streams[index].unk5D, 0, 0);
        }
        if (*format == 1) {
            fn_80157AB0(streams[index].voice, *(u32*)(streams[index].buffer + 0x40000000) >> 24);
        }
    }
    fn_80158D14();
}
