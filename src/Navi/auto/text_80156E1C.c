#include "types.h"
#include "dolphin/types.h"
// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x80156e1c-0x80157170 (2 functions). split_file divides it into the game's real files.

extern "C" u8 inpAuxA[];
extern "C" u8 lbl_802D53A4[];
extern "C" u32 lbl_802EB5D0[];
extern "C" void fn_80156E1C(u8* voice) {
    if (voice) {
        voice[0x218] = 7;
        voice[0x219] = 0;
        *(u32*)(voice + 0x21C) = 0x10000;
        voice[0x220] = 0xB;
        voice[0x221] = 2;
        *(u32*)(voice + 0x224) = 0x10000;
        voice[0x23A] = 2;
        voice[0x23C] = 0xA;
        voice[0x23D] = 0;
        *(u32*)(voice + 0x240) = 0x10000;
        voice[0x25E] = 1;
        voice[0x260] = 0x83;
        voice[0x261] = 0;
        *(u32*)(voice + 0x264) = 0x10000;
        voice[0x282] = 1;
        voice[0x284] = 0x80;
        voice[0x285] = 0;
        *(u32*)(voice + 0x288) = 0x10000;
        voice[0x2A6] = 1;
        voice[0x2CC] = 1;
        voice[0x2CD] = 0;
        *(u32*)(voice + 0x2D0) = 0x10000;
        voice[0x2EE] = 1;
        voice[0x2F0] = 0x40;
        voice[0x2F1] = 0;
        *(u32*)(voice + 0x2F4) = 0x10000;
        voice[0x312] = 1;
        voice[0x314] = 0x41;
        voice[0x315] = 0;
        *(u32*)(voice + 0x318) = 0x10000;
        voice[0x336] = 1;
        voice[0x35A] = 0;
        voice[0x35C] = 0x5B;
        voice[0x35D] = 0;
        *(u32*)(voice + 0x360) = 0x10000;
        voice[0x37E] = 1;
        voice[0x3A2] = 0;
        voice[0x3A4] = 0x5D;
        voice[0x3A5] = 0;
        *(u32*)(voice + 0x3A8) = 0x10000;
        voice[0x3C6] = 1;
        voice[0x2A8] = 0x84;
        voice[0x2A9] = 0;
        *(u32*)(voice + 0x2AC) = 0x10000;
        voice[0x2CA] = 1;
        voice[0x3EA] = 0;
        *(u32*)(voice + 0x214) = 0x1FFF;
        voice[0x1D4] = 0;
        voice[0x1D5] = 0;
        voice[0xA8] = 0;
    } else {
        inpAuxA[0 * 36 + 34] = 0;
        lbl_802D53A4[0 * 36 + 34] = 0;
        inpAuxA[1 * 36 + 34] = 0;
        lbl_802D53A4[1 * 36 + 34] = 0;
        inpAuxA[2 * 36 + 34] = 0;
        lbl_802D53A4[2 * 36 + 34] = 0;
        inpAuxA[3 * 36 + 34] = 0;
        lbl_802D53A4[3 * 36 + 34] = 0;
        inpAuxA[4 * 36 + 34] = 0;
        lbl_802D53A4[4 * 36 + 34] = 0;
        inpAuxA[5 * 36 + 34] = 0;
        lbl_802D53A4[5 * 36 + 34] = 0;
        inpAuxA[6 * 36 + 34] = 0;
        lbl_802D53A4[6 * 36 + 34] = 0;
        inpAuxA[7 * 36 + 34] = 0;
        lbl_802D53A4[7 * 36 + 34] = 0;
        inpAuxA[8 * 36 + 34] = 0;
        lbl_802D53A4[8 * 36 + 34] = 0;
        inpAuxA[9 * 36 + 34] = 0;
        lbl_802D53A4[9 * 36 + 34] = 0;
        inpAuxA[10 * 36 + 34] = 0;
        lbl_802D53A4[10 * 36 + 34] = 0;
        inpAuxA[11 * 36 + 34] = 0;
        lbl_802D53A4[11 * 36 + 34] = 0;
        inpAuxA[12 * 36 + 34] = 0;
        lbl_802D53A4[12 * 36 + 34] = 0;
        inpAuxA[13 * 36 + 34] = 0;
        lbl_802D53A4[13 * 36 + 34] = 0;
        inpAuxA[14 * 36 + 34] = 0;
        lbl_802D53A4[14 * 36 + 34] = 0;
        inpAuxA[15 * 36 + 34] = 0;
        lbl_802D53A4[15 * 36 + 34] = 0;
        inpAuxA[16 * 36 + 34] = 0;
        lbl_802D53A4[16 * 36 + 34] = 0;
        inpAuxA[17 * 36 + 34] = 0;
        lbl_802D53A4[17 * 36 + 34] = 0;
        inpAuxA[18 * 36 + 34] = 0;
        lbl_802D53A4[18 * 36 + 34] = 0;
        inpAuxA[19 * 36 + 34] = 0;
        lbl_802D53A4[19 * 36 + 34] = 0;
        inpAuxA[20 * 36 + 34] = 0;
        lbl_802D53A4[20 * 36 + 34] = 0;
        inpAuxA[21 * 36 + 34] = 0;
        lbl_802D53A4[21 * 36 + 34] = 0;
        inpAuxA[22 * 36 + 34] = 0;
        lbl_802D53A4[22 * 36 + 34] = 0;
        inpAuxA[23 * 36 + 34] = 0;
        lbl_802D53A4[23 * 36 + 34] = 0;
        inpAuxA[24 * 36 + 34] = 0;
        lbl_802D53A4[24 * 36 + 34] = 0;
        inpAuxA[25 * 36 + 34] = 0;
        lbl_802D53A4[25 * 36 + 34] = 0;
        inpAuxA[26 * 36 + 34] = 0;
        lbl_802D53A4[26 * 36 + 34] = 0;
        inpAuxA[27 * 36 + 34] = 0;
        lbl_802D53A4[27 * 36 + 34] = 0;
        inpAuxA[28 * 36 + 34] = 0;
        lbl_802D53A4[28 * 36 + 34] = 0;
        inpAuxA[29 * 36 + 34] = 0;
        lbl_802D53A4[29 * 36 + 34] = 0;
        inpAuxA[30 * 36 + 34] = 0;
        lbl_802D53A4[30 * 36 + 34] = 0;
        inpAuxA[31 * 36 + 34] = 0;
        lbl_802D53A4[31 * 36 + 34] = 0;
        u32* dst = lbl_802EB5D0;
        for (u8 i = 0; i < 8; ++i) {
            for (int j = 0; j < 16; ++j) {
                dst[j] = 0xFF;
            }
            dst += 16;
        }
    }
}

extern "C" u8 fn_80157100(u8 param_1) {
    switch (param_1) {
    case 0x80:
        return 0x80;
    case 0x81:
        return 0x82;
    case 0x82:
        return 0xa0;
    case 0x83:
        return 0xa1;
    case 0x84:
        return 0x83;
    case 0x85:
        return 0x84;
    case 0x86:
        return 0xa2;
    case 0x87:
        return 0xa3;
    case 0x88:
        return 0xa4;
    default:
        return param_1;
    }
}
