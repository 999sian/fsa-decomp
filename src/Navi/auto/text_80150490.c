#include "types.h"
// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x80150490-0x8015085c (3 functions). split_file divides it into the game's real files.

extern "C" unsigned char dspStudio[];
extern "C" void salDeactivateStudio(u32 param_1) {
    dspStudio[(u8)param_1 * 0xbc + 0x50] = 0;
}

extern "C" u32 fn_801504B0(u16* param_1, u16* param_2, u16* param_3, u16 param_4, u16* param_5, u16 param_6)
{
    s16 sVar2;

    if (param_4 != *param_3) {
        sVar2 = (s16)param_4 - (s16)*param_3;
        if (sVar2 >= 0x20 && sVar2 < 0xa0) {
            sVar2 = sVar2 >> 5;
            if (sVar2 < 5) {
                param_5[sVar2] |= param_6;
            }
            *param_2 = 1;
            *param_3 += sVar2 << 5;
            return 1;
        }
        if (sVar2 <= -0x20 && sVar2 > -0xa0) {
            sVar2 = -sVar2 >> 5;
            if (sVar2 < 5) {
                param_5[sVar2] |= param_6;
            }
            *param_2 = 0xffff;
            *param_3 -= sVar2 << 5;
            return 1;
        }
        if (param_4 == 0 && sVar2 > -0x20) {
            *param_3 = 0;
            *param_1 = 0;
        }
    }
    *param_2 = 0;
    return 0;
}

#pragma opt_propagation off
extern "C" void fn_801505A4(s32* mix, u8* voice)
{
    voice[0xED] = 0;
    *(u16*)(*(u8**)voice + 0xE) = 0;
    u8* data = *(u8**)voice;
    mix[1] += *(s16*)(data + 0x52);
    mix[1] = mix[1] > 0x7FFFFF ? 0x7FFFFF : (mix[1] < -0x7FFFFF ? -0x7FFFFF : mix[1]);
    mix[2] += *(s16*)(data + 0x58);
    mix[2] = mix[2] > 0x7FFFFF ? 0x7FFFFF : (mix[2] < -0x7FFFFF ? -0x7FFFFF : mix[2]);
    if (*(u16*)(data + 0xC) & 4) {
        mix[3] += *(s16*)(data + 0x5e);
        mix[3] = mix[3] > 0x7FFFFF ? 0x7FFFFF : (mix[3] < -0x7FFFFF ? -0x7FFFFF : mix[3]);
    }
    if (*(u16*)(data + 0xC) & 1) {
        mix[4] += *(s16*)(data + 0x54);
        mix[4] = mix[4] > 0x7FFFFF ? 0x7FFFFF : (mix[4] < -0x7FFFFF ? -0x7FFFFF : mix[4]);
        mix[5] += *(s16*)(data + 0x5a);
        mix[5] = mix[5] > 0x7FFFFF ? 0x7FFFFF : (mix[5] < -0x7FFFFF ? -0x7FFFFF : mix[5]);
        if (*(u16*)(data + 0xC) & 0x14) {
            mix[6] += *(s16*)(data + 0x60);
            mix[6] = mix[6] > 0x7FFFFF ? 0x7FFFFF : (mix[6] < -0x7FFFFF ? -0x7FFFFF : mix[6]);
        }
    }
    if (*(u16*)(data + 0xC) & 0x12) {
        mix[7] += *(s16*)(data + 0x56);
        mix[7] = mix[7] > 0x7FFFFF ? 0x7FFFFF : (mix[7] < -0x7FFFFF ? -0x7FFFFF : mix[7]);
        mix[8] += *(s16*)(data + 0x5c);
        mix[8] = mix[8] > 0x7FFFFF ? 0x7FFFFF : (mix[8] < -0x7FFFFF ? -0x7FFFFF : mix[8]);
        if (*(u16*)(data + 0xC) & 4) {
            mix[9] += *(s16*)(data + 0x62);
            mix[9] = mix[9] > 0x7FFFFF ? 0x7FFFFF : (mix[9] < -0x7FFFFF ? -0x7FFFFF : mix[9]);
        }
    }
}
