#ifndef NAVI_M_DO_HOSTIO_H
#define NAVI_M_DO_HOSTIO_H

#include "types.h"

#define HIO_CHILD_MAX 0x40
#define HIO_CHILD_NAME_SIZE 0x18

// One object registered with the host IO (HIO) debug tool.
struct mDoHIO_child_c {
    /* 0x00 */ u8 name[HIO_CHILD_NAME_SIZE];
    /* 0x18 */ u32 unk_0x18;
    /* 0x1C */ void* object; // NULL when the slot is free
}; // size 0x20

// The table of registered objects, at offset 4 of mDoHIO_root.
struct mDoHIO_subRoot_c {
    /* 0x000 */ void* vtable;
    /* 0x004 */ mDoHIO_child_c children[HIO_CHILD_MAX];
}; // size 0x804

struct mDoHIO_root_c {
    /* 0x000 */ void* vtable;
    /* 0x004 */ mDoHIO_subRoot_c subRoot;
    /* 0x808 */ u32 unk_0x808;
}; // size 0x80C

extern "C" mDoHIO_root_c g_mDoHIO_root;
extern "C" s32 fn_800126C8(mDoHIO_subRoot_c* self, const void* name, void* object);
extern "C" void mDoHIO_deleteChild(mDoHIO_subRoot_c* self, s8 idx);

#endif
