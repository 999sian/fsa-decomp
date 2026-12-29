// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x8001757c-0x800175b8 (1 functions). split_file divides it into the game's real files.
#include "types.h"

extern char g_fapGmHIO[];
extern char lbl_802B4880[];
extern "C" void* fapGm_HIO_c_ct(void* p);
extern "C" void fapGm_HIO_c_dt(void* p, s16 param_2);
extern "C" void __register_global_object(void* object, void* destructor, void* regmem);

extern "C" void fn_8001757C(void) {
    __register_global_object(fapGm_HIO_c_ct(g_fapGmHIO), (void*)fapGm_HIO_c_dt, lbl_802B4880);
}
