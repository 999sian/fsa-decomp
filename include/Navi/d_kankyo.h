#ifndef NAVI_D_KANKYO_H
#define NAVI_D_KANKYO_H

#include "types.h"

// The debug settings (host IO, "HIO") of the environment ("kankyo"). The class names
// come from the game's own RTTI strings.

// Functions and data still under their placeholder names:
//   fn_8004E5F0   dKyHIO_c::dKyHIO_c
//   fn_8004E83C   dKyHIO_c::~dKyHIO_c
//   fn_8004E30C   dKyHIO_kumo_c::dKyHIO_kumo_c
//   fn_8004E7F4   dKyHIO_kumo_c::~dKyHIO_kumo_c
//   fn_8004E3C4   dKyHIO_sea_c::dKyHIO_sea_c
//   fn_8004E7AC   dKyHIO_sea_c::~dKyHIO_sea_c
//   fn_8004E764   dKyHIO_shadow_c::~dKyHIO_shadow_c
//   fn_8004E484   dKyHIO_color_c::dKyHIO_color_c
//   fn_8004E71C   dKyHIO_color_c::~dKyHIO_color_c
//   lbl_8024714C  dKyHIO_c's vtable
//   lbl_80247174  dKyHIO_color_c's vtable
//   lbl_8024719C  dKyHIO_shadow_c's vtable
//   lbl_802471C4  dKyHIO_sea_c's vtable
//   lbl_802471EC  dKyHIO_kumo_c's vtable
//   lbl_80222428  mDoHIO_entry_c's vtable
//   lbl_802BF4C4  the game's dKyHIO_c object
//   fn_8015AB1C   operator delete
//   fn_801E0D40   __destroy_arr

#define NAVI_KY_HIO_COLOR_MAX 2

#define NAVI_KY_HIO_KUMO_COLOR_MAX 10

// Same layout as GXColorS10
struct NaviKyHIO_colorS16 {
    /* 0x0 */ s16 r;
    /* 0x2 */ s16 g;
    /* 0x4 */ s16 b;
    /* 0x6 */ s16 a;
}; // size 0x8

// Clouds ("kumo")
struct NaviKyHIO_kumo {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 unk_0x04[2];
    /* 0x06 */ NaviKyHIO_colorS16 colors[NAVI_KY_HIO_KUMO_COLOR_MAX]; // the constructor sets them to opaque black
    /* 0x56 */ u8 unk_0x56[2];
}; // size 0x58

struct NaviKyHIO_sea {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 unk_0x04[0x5C];
}; // size 0x60

struct NaviKyHIO_shadow {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 unk_0x04[4];
    /* 0x08 */ f32 unk_0x08;
    /* 0x0C */ f32 unk_0x0C;
}; // size 0x10

struct NaviKyHIO_color {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 unk_0x04[0xB0];
}; // size 0xB4

// dKyHIO_c, derived from mDoHIO_entry_c
struct NaviKyHIO {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[4];
    /* 0x008 */ NaviKyHIO_kumo kumo;
    /* 0x060 */ NaviKyHIO_sea sea;
    /* 0x0C0 */ NaviKyHIO_shadow shadow;
    /* 0x0D0 */ NaviKyHIO_color colors[NAVI_KY_HIO_COLOR_MAX];
    /* 0x238 */ u8 unk_0x238[0x50];
}; // size 0x288

#endif
