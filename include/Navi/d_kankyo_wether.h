#ifndef NAVI_D_KANKYO_WETHER_H
#define NAVI_D_KANKYO_WETHER_H

#include "types.h"

// The weather effects of the environment ("kankyo"), named after The Wind Waker's
// d_kankyo_wether and the fields of its dScnKy_env_light_c.

// The Wind Waker's and JSystem's names for the symbols that still have placeholder
// names (those marked * are descriptive, not the original's). rename_symbol refuses a
// name that is written here, so take a line out before renaming its symbol:
//   fn_8004AE48   dKyw_wether_delete
//   fn_80040120   deletes the sun and lens flare packets *
//   fn_80040410   deletes the wave packet *
//   fn_800404E8   deletes the cloud packet *
//   fn_800405C0   deletes the wind lines *
//   fn_80042638   drawVrkumo
//   fn_80045AB8   drawWave
//   fn_80130974   JPABaseEmitter::deleteAllParticle
//   lbl_802BF0E8  the sun, NaviKankyoSun *
//   lbl_802BF0F4  the clouds, NaviKankyoVrkumo *
//   lbl_802BF104  the waves, NaviKankyoWave *
//   lbl_802BF128  the wind lines, NaviKankyoWindline *

#define NAVI_WINDLINE_EFF_MAX 30

// JPABaseEmitter::mFlags
#define NAVI_JPA_EMITTER_STOP_CREATE 1 // no new particles

// JPABaseEmitter: a particle emitter.
struct NaviJPABaseEmitter {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ u32 maxFrame; // lifetime in frames, 0 for endless
    /* 0x28 */ u8 unk_0x28[0x40];
    /* 0x68 */ f32 globalRot[3][4];
    /* 0x98 */ f32 globalScale[3];
    /* 0xA4 */ f32 globalTrans[3];
    /* 0xB0 */ u8 unk_0xB0[0x44];
    /* 0xF4 */ u32 flags; // NAVI_JPA_EMITTER_*
};

// WIND_EFF: one line of wind.
struct NaviWindlineEff {
    /* 0x00 */ NaviJPABaseEmitter* emitter;
    /* 0x04 */ u8 unk_0x04[0x30];
};

struct NaviKankyoSun {
    /* 0x0 */ u8 initialized;
    /* 0x4 */ void* sunPacket;  // dKankyo_sun_Packet
    /* 0x8 */ void* lenzPacket; // dKankyo_sunlenz_Packet, the lens flare
};

// Clouds
struct NaviKankyoVrkumo {
    /* 0x0 */ u8 initialized;
    /* 0x4 */ s32 count;
    /* 0x8 */ u8 unk_0x8[4];
    /* 0xC */ void* packet; // dKankyo_vrkumo_Packet
};

// Waves on the sea
struct NaviKankyoWave {
    /* 0x0 */ u8 initialized;
    /* 0x4 */ u8 unk_0x4[4];
    /* 0x8 */ void* packet; // dKankyo_wave_Packet
};

struct NaviKankyoWindline {
    /* 0x0 */ u8 initialized;
    /* 0x4 */ u8 unk_0x4[4];
    /* 0x8 */ NaviWindlineEff* effects; // [NAVI_WINDLINE_EFF_MAX]
};

#endif
