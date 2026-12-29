// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x8006cfd8-0x8006d2d0 (1 functions). split_file divides it into the game's real files.
#include "types.h"
#include "dolphin/mtx.h"

struct ActionEntry {
    u32 data[3];
};

extern u8 lbl_802C2DD8[];
extern u8 lbl_80280218[];
extern f32 lbl_80300444;
extern f32 lbl_80300448;
extern f32 lbl_80300494;
extern "C" void fn_8000CEC4(void);
extern "C" void __register_global_object(void*, void*, void*);

#pragma use_lmw_stmw off
#pragma opt_propagation off
#pragma opt_common_subs off
extern "C" void fn_8006CFD8(void) {
    u8* p = lbl_802C2DD8;
    u8* data = lbl_80280218;
    {
        Vec v;
        v.y = v.x = lbl_80300444;
        v.z = lbl_80300448;
        Vec* scale = (Vec*)(lbl_802C2DD8 + 0x30);
        scale[0] = v;
        __register_global_object(&scale[0], (void*)fn_8000CEC4, p + 0);
    }
    {
        Vec v;
        v.y = v.x = lbl_80300444;
        v.z = lbl_80300448;
        Vec* scale = (Vec*)(lbl_802C2DD8 + 0x30);
        scale[1] = v;
        __register_global_object(&scale[1], (void*)fn_8000CEC4, p + 12);
    }
    {
        Vec v;
        v.y = v.x = lbl_80300494;
        v.z = lbl_80300448;
        Vec* scale = (Vec*)(lbl_802C2DD8 + 0x30);
        scale[2] = v;
        __register_global_object(&scale[2], (void*)fn_8000CEC4, p + 24);
    }
    {
        Vec v;
        v.y = v.x = lbl_80300444;
        v.z = lbl_80300448;
        Vec* scale = (Vec*)(lbl_802C2DD8 + 0x30);
        scale[3] = v;
        __register_global_object(&scale[3], (void*)fn_8000CEC4, p + 36);
    }
    ActionEntry* src0 = (ActionEntry*)(data + 0x1ac);
    ActionEntry* dst0 = (ActionEntry*)(data + 0x200);
    dst0[0] = src0[0];
    dst0[1] = src0[1];
    dst0[2] = src0[2];
    dst0[3] = src0[3];
    dst0[4] = src0[4];
    dst0[5] = src0[5];
    dst0[6] = src0[6];
    ActionEntry* src1 = (ActionEntry*)(data + 0x254);
    ActionEntry* dst1 = (ActionEntry*)(data + 0x2a8);
    dst1[0] = src1[0];
    dst1[1] = src1[1];
    dst1[2] = src1[2];
    dst1[3] = src1[3];
    dst1[4] = src1[4];
    dst1[5] = src1[5];
    dst1[6] = src1[6];
}
