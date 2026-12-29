#ifndef NAVI_M_DO_HOSTIO_H
#define NAVI_M_DO_HOSTIO_H

#include "types.h"

// What the names in m_Do_hostIO stand for:
//   mDoHIO_createChild   mDoHIO_subRoot_c::createChild
//   mDoHIO_deleteChild   mDoHIO_subRoot_c::deleteChild
//   g_mDoHIO_root  mDoHIO_root
//   mDoHIO_msgAlreadyRegistered  message: this host IO is already registered
//   mDoHIO_msgNoFreeEntry  message: no free host IO entry, can't register
//   mDoHIO_msgAlreadyDeleted  message: this host IO is already deleted

#define HIO_CHILD_MAX 0x40
#define HIO_CHILD_NAME_SIZE 0x18

// One object registered with the host IO (HIO) debug tool.
struct mDoHIO_child_c {
    /* 0x00 */ u8 name[HIO_CHILD_NAME_SIZE];
    /* 0x18 */ u32 unk_0x18;
    /* 0x1C */ u32 object; // address of the registered object, 0 when the slot is free
}; // size 0x20

// The table of registered objects, at offset 4 of mDoHIO_root.
struct mDoHIO_subRoot_c {
    /* 0x000 */ u32 vtable;
    /* 0x004 */ mDoHIO_child_c children[HIO_CHILD_MAX];
}; // size 0x804

#endif
