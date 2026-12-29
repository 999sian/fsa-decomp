// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x8004eaec-0x8004eca8 (1 functions). split_file divides it into the game's real files.
#include "types.h"
#include "Navi/d_a_stamp.h"

extern "C" NaviStampHIO g_naviStampHIO;
extern char lbl_802BF778[]; // g_naviStampHIO's entry in the list of global objects to destroy
extern void* lbl_80222428[];
extern void* lbl_802472CC[];
extern const Vec lbl_801F9AD8[4];
extern const f32 lbl_803001A8; // 0.5f
extern const f32 lbl_803001AC; // 1.0f
extern const f32 lbl_803001B0; // 0.0f
extern const f32 lbl_803001B4; // 10.0f
extern const f32 lbl_803001B8; // 4.0f
extern const f32 lbl_803001BC; // 0.25f
extern const f32 lbl_803001C0; // 5.0f

extern "C" void fn_80011688(void);
extern "C" void fn_8000CEC4(void);
extern "C" void* fn_8004EA68(void* hio, s16 freeMemory);
extern "C" void fn_801E0DB8(void* array, void* ctor, void* dtor, u32 size, u32 count);
extern "C" void __register_global_object(void* object, void* destructor, void* regmem);

extern "C" void fn_8004EAEC(void) {
    NaviStampHIO* hio = (NaviStampHIO*)&g_naviStampHIO;

    hio->vtable = lbl_80222428;
    hio->vtable = lbl_802472CC;
    fn_801E0DB8(hio->unk_0x2c, (void*)fn_80011688, (void*)fn_8000CEC4, sizeof(Vec), 4);
    hio->unk_0x04 = -1;
    hio->unk_0x08 = 0;
    hio->unk_0x7d = 0;
    hio->unk_0x7a = 30;
    hio->unk_0x68 = lbl_803001A8;
    hio->modelOffsetZ = lbl_803001AC;
    hio->unk_0x0c.x = lbl_803001B0;
    hio->unk_0x0c.y = lbl_803001B0;
    hio->unk_0x0c.z = lbl_803001B0;
    hio->unk_0x18.x = lbl_803001A8;
    hio->unk_0x18.y = lbl_803001A8;
    hio->unk_0x18.z = lbl_803001A8;
    hio->unk_0x24 = 0x1000;
    hio->unk_0x26 = 0x1000;
    hio->unk_0x28 = 0;
    hio->unk_0x5c = lbl_803001B4;
    hio->unk_0x60 = lbl_803001B8;
    hio->unk_0x64 = lbl_803001BC;
    hio->unk_0x7c = 0;
    hio->unk_0x2c[0].x = lbl_801F9AD8[0].x;
    hio->unk_0x2c[0].y = lbl_801F9AD8[0].y;
    hio->unk_0x2c[0].z = lbl_801F9AD8[0].z;
    hio->unk_0x2c[1].x = lbl_801F9AD8[1].x;
    hio->unk_0x2c[1].y = lbl_801F9AD8[1].y;
    hio->unk_0x2c[1].z = lbl_801F9AD8[1].z;
    hio->unk_0x2c[2].x = lbl_801F9AD8[2].x;
    hio->unk_0x2c[2].y = lbl_801F9AD8[2].y;
    hio->unk_0x2c[2].z = lbl_801F9AD8[2].z;
    hio->unk_0x2c[3].x = lbl_801F9AD8[3].x;
    hio->unk_0x2c[3].y = lbl_801F9AD8[3].y;
    hio->unk_0x2c[3].z = lbl_801F9AD8[3].z;
    hio->jumpSpeed = lbl_803001C0;
    hio->jumpGravity = lbl_803001A8;
    hio->jumpTurnSpeed = 0x1000;
    __register_global_object(hio, (void*)fn_8004EA68, lbl_802BF778);
}

__declspec(section ".ctors") void (*lbl_801F0C34)(void) = fn_8004EAEC;
