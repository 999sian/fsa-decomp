#include "types.h"
#include "Navi/m_Do_hostIO.h"
// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x8001267c-0x80012804 (4 functions). split_file divides it into the game's real files.

extern void* lbl_802049BC[];

extern "C" void fn_8015AB1C(void* ptr);
extern "C" void* fn_8001267C(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_802049BC;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void fn_800126C4(void) {}

extern char mDoHIO_msgAlreadyRegistered[];
extern char mDoHIO_msgNoFreeEntry[];
extern char mDoHIO_msgAlreadyDeleted[];
extern "C" void OSReport_Error(const char* fmt, ...);
extern "C" char* strncpy(char* dst, const char* src, unsigned long size);
// Registers object with the host IO under name, in the first free slot.
// Returns the slot, or -1 when the object is already registered or the table is full.
extern "C" s32 mDoHIO_createChild(mDoHIO_subRoot_c* self, const void* name, u32 object) {
    s32 i;
    for (i = 0; i < HIO_CHILD_MAX; i++) {
        if (self->children[i].object == object) {
            OSReport_Error(mDoHIO_msgAlreadyRegistered);
            return -1;
        }
    }
    for (i = 0; i < HIO_CHILD_MAX; i++) {
        if (self->children[i].object == 0) {
            strncpy((char*)self->children[i].name, (const char*)name, HIO_CHILD_NAME_SIZE);
            self->children[i].object = object;
            return (s8)i;
        }
    }
    OSReport_Error(mDoHIO_msgNoFreeEntry);
    return -1;
}

// Frees slot childNo, reporting an error when nothing is registered there. Negative slots are ignored.
extern "C" void mDoHIO_deleteChild(mDoHIO_subRoot_c* self, s8 childNo) {
    if (childNo >= 0) {
        if (self->children[childNo].object == 0) {
            OSReport_Error(mDoHIO_msgAlreadyDeleted, &self->children[childNo]);
        } else {
            self->children[childNo].object = 0;
        }
    }
}

