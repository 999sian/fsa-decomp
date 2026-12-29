#include "Navi/musyx_input.h"

struct MSTEP {
    u32 para[2];
};

typedef union ADSR_INFO {
    struct {
        u16 atime;
        u16 dtime;
        u16 slevel;
        u16 rtime;
    } linear;
    struct {
        s32 atime;
        s32 dtime;
        u16 slevel;
        u16 rtime;
    } dls;
} ADSR_INFO;

// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x8014a76c-0x8014a9c4 (1 functions). split_file divides it into the game's real files.

extern "C" u8* fn_8014999C(u16 id);
extern "C" void fn_801578A4(u32 id, ADSR_INFO* env, u8 mode);
extern "C" f32 lbl_80294A6C[];
#pragma scheduling 603
extern "C" void fn_8014A76C(SYNTH_VOICE* voice, MSTEP* step) {
    u8* data;

    data = fn_8014999C((u16)(step->para[0] >> 8));
    if (data != NULL) {
        if ((step->para[0] >> 24) == 0) {
            ADSR_INFO env;
            u16* adsr = (u16*)data;
            env.linear.atime = (adsr[0] >> 8) | (adsr[0] << 8);
            env.linear.dtime = (adsr[1] >> 8) | (adsr[1] << 8);
            env.linear.slevel = (adsr[2] >> 8) | (adsr[2] << 8);
            env.linear.rtime = (adsr[3] >> 8) | (adsr[3] << 8);
            fn_801578A4(voice->id & 0xff, &env, 0);
        } else {
            ADSR_INFO env;
            u16 slevel;
            u16 rtime;
            s32 vel2attack;
            s32 key2decay;
            f32 level;

            env.dls.atime = data[0] | (data[1] << 8) | (data[2] << 16) | (data[3] << 24);
            env.dls.dtime = data[4] | (data[5] << 8) | (data[6] << 16) | (data[7] << 24);
            slevel = ((u16*)data)[4];
            slevel = (slevel >> 8) | (slevel << 8);
            env.dls.slevel = (u16)(4096.0f * lbl_80294A6C[(u32)slevel >> 5]);
            rtime = ((u16*)data)[5];
            env.dls.rtime = (rtime >> 8) | (rtime << 8);
            vel2attack = data[12] | (data[13] << 8) | (data[14] << 16) | (data[15] << 24);
            key2decay = data[16] | (data[17] << 8) | (data[18] << 16) | (data[19] << 24);

            if (vel2attack != (s32)0x80000000) {
                env.dls.atime += (s32)((1.0f / (128.0f * 65536.0f)) * *(u32*)voice->unk_0x158 * vel2attack);
            }
            if (key2decay != (s32)0x80000000) {
                env.dls.dtime += (s32)((1.0f / 128.0f) * voice->unk_0x12F[0] * key2decay);
            }
            fn_801578A4(voice->id & 0xff, &env, 1);
        }
        VOICE_FLAGS(voice) |= 0x100ULL;
    }
}
#pragma scheduling reset
