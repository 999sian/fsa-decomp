#include "Navi/musyx_hardware.h"
#include "Navi/musyx_hardware.h"

// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x801578a4-0x80157a54 (1 functions). split_file divides it into the game's real files.

extern "C" u32 fn_8014F024(s32);
extern u8 lbl_8029466C[];
extern "C" void fn_801578A4(u32 id, u16* env, u8 mode) {
    u32 level;
    switch (mode) {
    case 0:
        lbl_802FF4BC[id].pada1[3] = 0;
        *(u32*)&lbl_802FF4BC[id].pada1[0x17] = env[0];
        *(u32*)&lbl_802FF4BC[id].pada1[0x1b] = env[1];
        level = env[2] << 3;
        if (level > 0x7fff) {
            level = 0x7fff;
        }
        *(u16*)&lbl_802FF4BC[id].pada1[0x1f] = level;
        *(u32*)&lbl_802FF4BC[id].pada1[0x23] = env[3];
        break;
    case 1:
    case 2:
        lbl_802FF4BC[id].pada1[3] = 1;
        lbl_802FF4BC[id].pada1[0x29] = 0;
        if (mode == 1) {
            *(u32*)&lbl_802FF4BC[id].pada1[0x17] = (u16)fn_8014F024(((s32*)env)[0]);
            *(u32*)&lbl_802FF4BC[id].pada1[0x1b] = (u16)fn_8014F024(((s32*)env)[1]);
            level = env[4] >> 2;
            if (level > 0x3ff) {
                level = 0x3ff;
            }
            *(u16*)&lbl_802FF4BC[id].pada1[0x1f] = 193 - lbl_8029466C[level];
        } else {
            *(u32*)&lbl_802FF4BC[id].pada1[0x17] = (u16)((s32*)env)[0];
            *(u32*)&lbl_802FF4BC[id].pada1[0x1b] = (u16)((s32*)env)[1];
            *(u16*)&lbl_802FF4BC[id].pada1[0x1f] = env[4];
        }
        *(u32*)&lbl_802FF4BC[id].pada1[0x23] = env[5];
        break;
    }
    *(u32*)&lbl_802FF4BC[id].pad20[4] |= 0x10;
}
