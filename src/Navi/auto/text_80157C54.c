#include "dolphin/types.h"
// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x80157c54-0x80157f24 (1 functions). split_file divides it into the game's real files.

extern "C" void fn_8015374C(int, float*, u32, int, int, int, float, float, float);
extern "C" u8 dspStudio[];
extern "C" u16 lbl_80202118[];
extern "C" u8* lbl_802FF4BC;
extern "C" float lbl_80301A28, lbl_80301A2C;
#pragma opt_common_subs off
extern "C" void fn_80157C54(int index, int mode, u32 pan, int flags, float a, float b, float c) {
    float levels[9];
    u8* voice = lbl_802FF4BC + index * 0xF4;
    if (a >= lbl_80301A28) a = lbl_80301A28;
    if (b >= lbl_80301A28) b = lbl_80301A28;
    if (c >= lbl_80301A28) c = lbl_80301A28;
    fn_8015374C(mode, levels, pan, flags, (*(u32*)(voice + 0xF0) & 0x80000000) != 0,
                *(u32*)(dspStudio + voice[0xEF] * 0xBC + 0x54) == 1, a, b, c);
    u16* out = (u16*)(voice + 0x4C);
    {
        u16 left = (u16)(lbl_80301A2C * levels[0]);
        u16 right = (u16)(lbl_80301A2C * levels[1]);
        u16 surround = (u16)(lbl_80301A2C * levels[2]);
        if (voice[0xE5] == 0xFF || out[0] != left || out[1] != right || out[2] != surround) {
            out[0] = left;
            out[1] = right;
            out[2] = surround;
            *(u32*)(voice + 0x24) |= 1;
            voice[0xE5] = 0;
        }
    }
    {
        u16 left = (u16)(lbl_80301A2C * levels[3]);
        u16 right = (u16)(lbl_80301A2C * levels[4]);
        u16 surround = (u16)(lbl_80301A2C * levels[5]);
        if (voice[0xE6] == 0xFF || out[3] != left || out[4] != right || out[5] != surround) {
            out[3] = left;
            out[4] = right;
            out[5] = surround;
            *(u32*)(voice + 0x24) |= 2;
            voice[0xE6] = 0;
        }
    }
    {
        u16 left = (u16)(lbl_80301A2C * levels[6]);
        u16 right = (u16)(lbl_80301A2C * levels[7]);
        u16 surround = (u16)(lbl_80301A2C * levels[8]);
        if (voice[0xE7] == 0xFF || out[6] != left || out[7] != right || out[8] != surround) {
            out[6] = left;
            out[7] = right;
            out[8] = surround;
            *(u32*)(voice + 0x24) |= 4;
            voice[0xE7] = 0;
        }
    }
    if (*(u32*)(voice + 0xF0) & 0x80000000) {
        u16* value = &lbl_80202118[(pan >> 16) & 255];
        *(u16*)(voice + 0xD0) = *value;
        *(u16*)(voice + 0xD2) = 32 - *value;
        *(u32*)(voice + 0x24) |= 0x200;
    }
}
