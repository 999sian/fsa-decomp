#include "dolphin/types.h"
// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x8014a9c4-0x8014ac44 (1 functions). split_file divides it into the game's real files.

extern "C" u8* fn_8014999C(u16);
extern "C" s32 fn_8014F024(s32);
extern "C" void fn_8014F2EC(u8*);
extern "C" u8 lbl_8029466C[];
extern "C" const f32 lbl_8030193C, lbl_80301940;
extern "C" void fn_8014A9C4(u8* p, u32* cmd) {
    u8* data = fn_8014999C(cmd[0] >> 8);
    if (data) {
        s16& pitch = *(s16*)(p + 0x204);
        pitch = (s16)((s8)cmd[1] << 8);
        if (pitch >= 0)
            pitch += ((s16)(s8)(cmd[1] >> 8) << 8) / 100;
        else
            pitch -= ((s16)(s8)(cmd[1] >> 8) << 8) / 100;
        s32 attack = data[0] | data[1] << 8 | data[2] << 16 | data[3] << 24;
        s32 decay = data[4] | data[5] << 8 | data[6] << 16 | data[7] << 24;
        u16 level = *(u16*)(data + 8);
        level = (level >> 8) | (level << 8);
        u16 release = *(u16*)(data + 10);
        release = (release >> 8) | (release << 8);
        s32 timeScale = data[12] | data[13] << 8 | data[14] << 16 | data[15] << 24;
        s32 velocityScale = data[16] | data[17] << 8 | data[18] << 16 | data[19] << 24;
        if (timeScale != 0x80000000)
            attack += (s32)(lbl_8030193C * *(u32*)(p + 0x158) * timeScale);
        if (velocityScale != 0x80000000)
            decay += (s32)(lbl_80301940 * p[0x12f] * velocityScale);
        p[0x1dc] = 1;
        p[0x202] = 0;
        *(s32*)(p + 0x1f0) = fn_8014F024(attack);
        *(s32*)(p + 0x1f4) = fn_8014F024(decay);
        u32 index = level / 4;
        if (index > 0x3ff)
            index = 0x3ff;
        *(s16*)(p + 0x1f8) = 0xc1 - lbl_8029466C[index];
        *(s32*)(p + 0x1fc) = release;
        fn_8014F2EC(p + 0x1dc);
        *(u32*)(p + 0x114) |= 0x200;
    }
}
