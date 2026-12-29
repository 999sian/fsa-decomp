#include "Navi/musyx_hardware.h"

struct HardwareSampleInfo {
    u32 data[8];
};

// .text 0x801576a8-0x80157854 (1 functions). split_file divides it into the game's real files.

extern u8 lbl_802FF4E8;
extern "C" void fn_80157BA0(int, u8);
extern "C" void fn_80157BCC(int, u8);
extern "C" void fn_80157BF8(int, u8);
extern "C" void fn_801576A8(int id, u16 sample, const HardwareSampleInfo* info, u32 reset, u32 priority, u32 param, u32 init, u8 flag)
{
    u32 flags = 0;
    for (u8 i = 0; i <= lbl_802FF4E8; i++) {
        u32* slot = (u32*)(&lbl_802FF4BC[id].pad20[4]) + i;
        flags |= *slot & 0x20;
        *slot = 0;
    }
    *(u32*)(&lbl_802FF4BC[id].pad20[4]) = flags;
    lbl_802FF4BC[id].priority = priority;
    *(u32*)(&lbl_802FF4BC[id].pad00[24]) = param;
    *(u32*)(&lbl_802FF4BC[id].padded[3]) = 0;
    lbl_802FF4BC[id].sampleId = sample;
    *(HardwareSampleInfo*)(&lbl_802FF4BC[id].pad72[2]) = *info;
    if (reset) {
        *(&lbl_802FF4BC[id].pada1[3]) = 0;
        *(u32*)(&lbl_802FF4BC[id].pada1[23]) = 0;
        *(u32*)(&lbl_802FF4BC[id].pada1[27]) = 0;
        *(u16*)(&lbl_802FF4BC[id].pada1[31]) = 0x7fff;
        *(u32*)(&lbl_802FF4BC[id].pada1[35]) = 0;
    }
    *(&lbl_802FF4BC[id].pada1[67]) = 0xff;
    *(&lbl_802FF4BC[id].pada1[68]) = 0xff;
    *(&lbl_802FF4BC[id].pada1[69]) = 0xff;
    *(&lbl_802FF4BC[id].pada1[70]) = 0xff;
    if (init) {
        fn_80157BA0(id, 0);
        fn_80157BCC(id, 1);
    }
    fn_80157BF8(id, flag);
}
