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

extern char lbl_802049C8[];
extern char lbl_80204A10[];
extern char lbl_80204A4C[];
extern "C" void fn_800074C0(const char* fmt, ...);
extern "C" char* strncpy(char* dst, const char* src, unsigned long size);
extern "C" s32 fn_800126C8(mDoHIO_subRoot_c* self, const void* src, void* key) {
    s32 i;
    for (i = 0; i < HIO_CHILD_MAX; i++) {
        if (self->children[i].object == key) {
            fn_800074C0(lbl_802049C8);
            return -1;
        }
    }
    for (i = 0; i < HIO_CHILD_MAX; i++) {
        if (self->children[i].object == 0) {
            strncpy((char*)self->children[i].name, (const char*)src, HIO_CHILD_NAME_SIZE);
            self->children[i].object = key;
            return (s8)i;
        }
    }
    fn_800074C0(lbl_80204A10);
    return -1;
}

extern "C" void mDoHIO_deleteChild(mDoHIO_subRoot_c* self, s8 idx) {
    if (idx >= 0) {
        if (self->children[idx].object == 0) {
            fn_800074C0(lbl_80204A4C, &self->children[idx]);
        } else {
            self->children[idx].object = 0;
        }
    }
}

