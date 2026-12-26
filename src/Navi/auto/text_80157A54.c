#include "Navi/musyx_hardware.h"
// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x80157a54-0x80157ac4 (5 functions). split_file divides it into the game's real files.

void fn_80157A54(int idx, u32 buffer, u32 length)
{
    lbl_802FF4BC[idx].loopBuffer = buffer;
    lbl_802FF4BC[idx].loopLength = length;
}

u8 fn_80157A74(int idx)
{
    return lbl_802FF4BC[idx].virtualSampleState;
}

u8 fn_80157A88(int idx)
{
    return lbl_802FF4BC[idx].sampleType;
}

u16 fn_80157A9C(int idx)
{
    return lbl_802FF4BC[idx].sampleId;
}

void fn_80157AB0(int idx, u8 v)
{
    lbl_802FF4BC[idx].loopPS = v;
}
