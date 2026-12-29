#include "JSystem/JMath/JMath.h"
// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x801ba678-0x801ba834 (1 functions). split_file divides it into the game's real files.

extern "C" void fn_801E0DB8(void* array, void* ctor, void* dtor, u32 size, u32 count);
extern "C" f64 fn_801E9E10(f64 x);
extern "C" f64 fn_801E98A8(f64 x);
extern "C" f64 fn_801E9524(f64 x);
extern "C" f64 fn_801E9F60(f64 x);
extern "C" void fn_801BA834(f32* pair);

struct NaviSinCosTable {
    void init() {
        for (int i = 0; i < 2048; i++) {
            mTable[i][0] = fn_801E9E10(((f64)i * JMath::TAngleConstant_<f32>::RADIAN_DEG360()) / 2048.0);
            mTable[i][1] = fn_801E98A8(((f64)i * JMath::TAngleConstant_<f32>::RADIAN_DEG360()) / 2048.0);
        }
    }

    f32 mTable[2048][2];
};

struct NaviAtanTable {
    void init() {
        for (int i = 0; i < (u32)1024; i++) {
            mTable[i] = fn_801E9524(i / 1024.0);
        }
        mTable[0] = 0.0f;
        mTable2[0] = JMath::TAngleConstant_<f32>::RADIAN_DEG180() / 4;
    }

    f32 mTable[1024];
    f32 mTable2[8];
};

struct NaviAsinAcosTable {
    void init() {
        for (int i = 0; i < 1024; i++) {
            mTable[i] = fn_801E9F60(i / 1024.0);
        }
        mTable[0] = 0.0f;
        mTable2[0] = JMath::TAngleConstant_<f32>::RADIAN_DEG180() / 4;
    }

    f32 mTable[1024];
    f32 mTable2[8];
};

static NaviSinCosTable lbl_802F0BC0;   // JMath::sincosTable_
static NaviAtanTable lbl_802F4BC0;     // JMath::atanTable_
static NaviAsinAcosTable lbl_802F5BE0; // JMath::asinAcosTable_

extern "C" void fn_801BA678(void) {
    fn_801E0DB8(lbl_802F0BC0.mTable, (void*)fn_801BA834, NULL, 8, 2048);
    lbl_802F0BC0.init();
    lbl_802F4BC0.init();
    lbl_802F5BE0.init();
}

__declspec(section ".ctors") void (*lbl_801F0D3C)(void) = fn_801BA678;
