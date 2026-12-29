#ifndef NAVI_D_REG_H
#define NAVI_D_REG_H

#include "types.h"

// Debug registers: spare numbers the developers could change from the host IO (HIO) tool
// while the game runs. The class names come from the game's own RTTI strings.

// Functions and data still under their placeholder names:
//   fn_8004F6C4   dReg_childHIO_c::dReg_childHIO_c
//   fn_8004F77C   dReg_childHIO_c::~dReg_childHIO_c
//   fn_8004F844   dReg_HIO_c::~dReg_HIO_c
//   fn_8004F7C4   static initializer: constructs the game's dReg_HIO_c object
//   lbl_8024763C  dReg_childHIO_c's vtable
//   lbl_80247684  dReg_HIO_c's vtable
//   lbl_80222428  mDoHIO_entry_c's vtable
//   lbl_802C01B4  the game's dReg_HIO_c object
//   lbl_803001E8  0.0f
//   fn_8015AB1C   operator delete
//   fn_801E0D40   __destroy_arr
//   fn_801E0DB8   __construct_array

#define REG_HIO_CHILD_MAX 5
#define REG_HIO_FLOAT_MAX 30
#define REG_HIO_SHORT_MAX 10

// One bank of registers
struct dReg_childHIO_c {
    /* 0x00 */ void* vtable;
    /* 0x04 */ f32 mFloatRegs[REG_HIO_FLOAT_MAX];
    /* 0x7C */ s16 mShortRegs[REG_HIO_SHORT_MAX];
}; // size 0x90

// Derived from mDoHIO_entry_c
struct dReg_HIO_c {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[4];
    /* 0x008 */ dReg_childHIO_c mChild[REG_HIO_CHILD_MAX];
}; // size 0x2D8

#endif
