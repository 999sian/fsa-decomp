#include "types.h"
// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x80135cf8-0x80135f7c (1 functions). split_file divides it into the game's real files.

extern "C" void* __register_global_object(void* object, void* destructor, void* regmem);
extern "C" void fn_801360EC(void);
extern "C" void fn_80136090(void);
extern "C" void fn_80136034(void);
extern "C" void fn_80135FD8(void);
extern "C" void fn_80135F7C(void);
extern "C" void fn_80133510(void);
extern char lbl_80292694[];
extern char lbl_802928F0[];
extern char lbl_80292878[];
extern char lbl_80292800[];
extern char lbl_80292788[];
extern char lbl_8029270C[];
extern void* lbl_802FF378;

struct Target_80135CF8;
typedef void (Target_80135CF8::*Method_80135CF8)();

struct ObjBase_80135CF8 {
    void* vtable;
};

struct Obj_80135CF8 : public ObjBase_80135CF8 {
    Obj_80135CF8* construct(void* vt, const Method_80135CF8& m) {
        vtable = lbl_80292694;
        vtable = vt;
        method = m;
        return this;
    }

    Method_80135CF8 method;
};

extern Method_80135CF8 lbl_802914B8[8];

static u8 sRegmem0_80135CF8[0xc];
static u8 sObj0_80135CF8[sizeof(Obj_80135CF8)];
static u8 sRegmem1_80135CF8[0xc];
static u8 sObj1_80135CF8[sizeof(Obj_80135CF8)];
static u8 sRegmem2_80135CF8[0xc];
static u8 sObj2_80135CF8[sizeof(Obj_80135CF8)];
static u8 sRegmem3_80135CF8[0xc];
static u8 sObj3_80135CF8[sizeof(Obj_80135CF8)];
static u8 sRegmem4_80135CF8[0xc];
static u8 sObj4_80135CF8[sizeof(Obj_80135CF8)];
static u8 sRegmem5_80135CF8[0xc];
static u8 sObj5_80135CF8[sizeof(Obj_80135CF8)];
static u8 sRegmem6_80135CF8[0xc];
static u8 sObj6_80135CF8[sizeof(Obj_80135CF8)];
static u8 sRegmem7_80135CF8[0xc];
static u8 sObj7_80135CF8[sizeof(Obj_80135CF8)];
static u8 sRegmem8_80135CF8[0xc];

extern "C" void fn_80135CF8(void) {
    Method_80135CF8* methods = (Method_80135CF8*)&lbl_802914B8;
    __register_global_object(((Obj_80135CF8*)sObj0_80135CF8)->construct(lbl_802928F0, methods[0]), (void*)fn_801360EC, sRegmem0_80135CF8);
    __register_global_object(((Obj_80135CF8*)sObj1_80135CF8)->construct(lbl_802928F0, methods[1]), (void*)fn_801360EC, sRegmem1_80135CF8);
    __register_global_object(((Obj_80135CF8*)sObj2_80135CF8)->construct(lbl_80292878, methods[2]), (void*)fn_80136090, sRegmem2_80135CF8);
    __register_global_object(((Obj_80135CF8*)sObj3_80135CF8)->construct(lbl_80292878, methods[3]), (void*)fn_80136090, sRegmem3_80135CF8);
    __register_global_object(((Obj_80135CF8*)sObj4_80135CF8)->construct(lbl_80292800, methods[4]), (void*)fn_80136034, sRegmem4_80135CF8);
    __register_global_object(((Obj_80135CF8*)sObj5_80135CF8)->construct(lbl_80292788, methods[5]), (void*)fn_80135FD8, sRegmem5_80135CF8);
    __register_global_object(((Obj_80135CF8*)sObj6_80135CF8)->construct(lbl_8029270C, methods[6]), (void*)fn_80135F7C, sRegmem6_80135CF8);
    __register_global_object(((Obj_80135CF8*)sObj7_80135CF8)->construct(lbl_8029270C, methods[7]), (void*)fn_80135F7C, sRegmem7_80135CF8);

    lbl_802FF378 = lbl_80292694;
    lbl_802FF378 = (char*)methods + 0x11cc;
    __register_global_object(&lbl_802FF378, (void*)fn_80133510, sRegmem8_80135CF8);
}

__declspec(section ".ctors") void (*lbl_801F0CF4)(void) = fn_80135CF8;
