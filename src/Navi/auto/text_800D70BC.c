#include "dolphin/types.h"
// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x800d70bc-0x800d73fc (1 functions). split_file divides it into the game's real files.

extern "C" void __register_global_object(void*, void (*)(void*), void*);
extern "C" void fn_800D7074(void*);
extern u8 lbl_802894A0[];
extern u8 lbl_80289AD0[];
extern u8 lbl_802C5790[];
extern u8 lbl_802C579C[];
extern f32 lbl_80300FD0;
extern f32 lbl_80300FD4;
#pragma opt_lifetimes off
#pragma opt_propagation off
#pragma use_lmw_stmw off
extern "C" void fn_800D70BC() {
    u8* p = lbl_802C579C;
    *(u8**)p = lbl_80289AD0;
    *(s8*)(p + 4) = -1;
    *(int*)(p + 8) = 0;
    p[0xC] = 0xA;
    *(f32*)(p + 0x10) = (f32) lbl_80300FD0;
    p[0x14] = 0xA;
    *(f32*)(p + 0x18) = (f32) lbl_80300FD4;
    p[0x1C] = 6;
    p[0x1D] = 0x1E;
    p[0x1E] = 0x1E;
    p[0x1F] = 0x20;
    p[0x20] = 0xE;
    p[0x22] = 0x3C;
    p[0x21] = 0x1E;
    p[0x23] = 0x14;
    p[0x24] = 0x3C;
    __register_global_object(p, fn_800D7074, lbl_802C5790);
    u8* base = lbl_802894A0;
    class Entry;
    typedef void (Entry::*Method)();
    u8* table = base + 0x444;
    ((Method*)table)[0] = *(Method*)(base + 0x384);
    ((Method*)table)[1] = *(Method*)(base + 0x390);
    ((Method*)table)[2] = *(Method*)(base + 0x39c);
    ((Method*)table)[3] = *(Method*)(base + 0x3a8);
    ((Method*)table)[4] = *(Method*)(base + 0x3b4);
    ((Method*)table)[5] = *(Method*)(base + 0x3c0);
    ((Method*)table)[6] = *(Method*)(base + 0x3cc);
    ((Method*)table)[7] = *(Method*)(base + 0x3d8);
    ((Method*)table)[8] = *(Method*)(base + 0x3e4);
    ((Method*)table)[9] = *(Method*)(base + 0x3f0);
    ((Method*)table)[10] = *(Method*)(base + 0x3fc);
    ((Method*)table)[11] = *(Method*)(base + 0x408);
    ((Method*)table)[12] = *(Method*)(base + 0x414);
    ((Method*)table)[13] = *(Method*)(base + 0x420);
    ((Method*)table)[14] = *(Method*)(base + 0x42c);
    ((Method*)table)[15] = *(Method*)(base + 0x438);
    table = base + 0x534;
    ((Method*)table)[0] = *(Method*)(base + 0x504);
    ((Method*)table)[1] = *(Method*)(base + 0x510);
    ((Method*)table)[2] = *(Method*)(base + 0x51c);
    ((Method*)table)[3] = *(Method*)(base + 0x528);
}
#pragma use_lmw_stmw reset
#pragma opt_propagation reset
#pragma opt_lifetimes reset
