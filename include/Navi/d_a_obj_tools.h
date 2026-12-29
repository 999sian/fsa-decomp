#ifndef NAVI_D_A_OBJ_TOOLS_H
#define NAVI_D_A_OBJ_TOOLS_H

#include "types.h"
#include "sdk/Dolphin/vec.h"

// Tuning values of the daOTls actor, which the developers could change from the host IO (HIO) tool.
// The class names come from the game's own RTTI strings.

// Functions and data still under their placeholder names:
//   fn_80064058   daOTls_HIO_c::daOTls_HIO_c
//   fn_8004F274   daOTls_HIO_c::~daOTls_HIO_c
//   fn_80064030   daOTls_childHIO_c::daOTls_childHIO_c
//   fn_8004F1E4   daOTls_childHIO_c::~daOTls_childHIO_c
//   lbl_80247544  daOTls_HIO_c's vtable
//   lbl_80247404  daOTls_childHIO_c's vtable
//   lbl_801F96C4  the box each kind of object starts with (daOTls_Box[DAOTLS_KIND_NUM])
//   fn_801E0DB8   __construct_array

// How many kinds of object the actor can be.
#define DAOTLS_KIND_NUM 29

// A box around an object, as its two opposite corners.
struct daOTls_Box {
    /* 0x00 */ Vec min;
    /* 0x0C */ Vec max;
}; // size 0x18

// Tuning values of one kind of object
struct daOTls_childHIO_c {
    /* 0x00 */ void* vtable;
    /* 0x04 */ daOTls_Box mBox;
    /* 0x1C */ u8 unk_0x1C[0xC];
    /* 0x28 */ s16 unk_0x28;
    /* 0x2A */ s16 unk_0x2A;
    /* 0x2C */ u8 unk_0x2C;
    /* 0x2D */ u8 unk_0x2D[3];
}; // size 0x30

// Tuning values of every kind of object
struct daOTls_HIO_c {
    /* 0x000 */ void* vtable;
    /* 0x004 */ daOTls_childHIO_c mChild[DAOTLS_KIND_NUM];
}; // size 0x574

#endif
