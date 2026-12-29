#ifndef NAVI_D_MATERIAL_H
#define NAVI_D_MATERIAL_H

#include "types.h"

// Material animation. The class names come from the game's RTTI strings; the entries are JSystem's (J3DMaterialAnm.h).

// One animated property of a material: which animation drives it, and which entry of that animation.
struct NaviMaterialAnmEntry {
    /* 0x0 */ u16 index;
    /* 0x2 */ u16 enabled;
    /* 0x4 */ void* anm; // J3DAnmColor, J3DAnmTextureSRTKey or J3DAnmTevRegKey
}; // size 0x8

// J3DTexNoAnm: the same, with a virtual calc.
struct NaviTexNoAnmEntry {
    /* 0x0 */ void* vtable;
    /* 0x4 */ u16 index;
    /* 0x6 */ u16 enabled;
    /* 0x8 */ void* anm; // J3DAnmTexPattern
}; // size 0xC

// J3DMaterialAnm
struct NaviJ3DMaterialAnm {
    /* 0x00 */ void* vtable;
    /* 0x04 */ NaviMaterialAnmEntry matColorAnm[2];
    /* 0x14 */ NaviMaterialAnmEntry texMtxAnm[8];
    /* 0x54 */ NaviTexNoAnmEntry texNoAnm[8];
    /* 0xB4 */ NaviMaterialAnmEntry tevColorAnm[4];
    /* 0xD4 */ NaviMaterialAnmEntry tevKColorAnm[4];
}; // size 0xF4

// dMat_MaterialAnm: a J3DMaterialAnm that can also call a function on the material each time it is calculated.
struct NaviMaterialAnm : NaviJ3DMaterialAnm {
    /* 0xF4 */ void (*callback)(NaviMaterialAnm* materialAnm, void* material);
}; // size 0xF8

#endif
