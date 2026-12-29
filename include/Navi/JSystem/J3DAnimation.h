#ifndef NAVI_JSYSTEM_J3DANIMATION_H
#define NAVI_JSYSTEM_J3DANIMATION_H

#include "types.h"
#include "Navi/JSystem/J2DScreen.h" // NaviJUTNameTab
#include "Navi/JSystem/J3DModel.h"

// Views of JSystem's 3D animations (JSystem/J3D/J3DAnm*.h) for the Navi sources
// that can't include the JSystem headers yet.

// Material ID of an animation entry whose material isn't in the model.
#define NAVI_J3D_MATERIAL_ID_NONE 0xFFFF

// J3DAnmBase
struct NaviJ3DAnmBase {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 attribute; // loop mode
    /* 0x05 */ u8 unk_0x5;
    /* 0x06 */ s16 totalFrameCount;
    /* 0x08 */ f32 currentFrame;
}; // size 0xC

// JSystem's names for the symbols that still have placeholder names:
//   fn_8011935C   JUTNameTab::JUTNameTab
//   fn_80119414   JUTNameTab::getIndex
//   fn_801194B4   JUTNameTab::getName
//   fn_801AC4DC   J3DAnmColor::searchUpdateMaterialID(J3DMaterialTable*)
//   fn_801ACC40   J3DAnmTexPattern::getTexNo
//   fn_801ACD84   J3DAnmTexPattern::searchUpdateMaterialID(J3DMaterialTable*)
//   fn_801ACE2C   J3DAnmTexPattern::searchUpdateMaterialID(J3DModelData*)
//   lbl_8029B2C4  J3DAnmTexPattern's vtable

// J3DAnmColor: animates the colors of materials.
struct NaviJ3DAnmColor : NaviJ3DAnmBase {
    u16 getUpdateMaterialNum() const { return updateMaterialNum; }

    /* 0x0C */ u16 unk_0xC[4];
    /* 0x14 */ u16 updateMaterialNum; // length of updateMaterialID
    /* 0x18 */ u16* updateMaterialID;
    /* 0x1C */ NaviJUTNameTab nameTab; // names of the animated materials
}; // size 0x2C

// J3DAnmTexPattern: changes the textures of materials.
struct NaviJ3DAnmTexPattern : NaviJ3DAnmBase {
    /* 0x0C */ u16* texNos;
    /* 0x10 */ void* anmTable; // J3DAnmTexPatternFullTable
    /* 0x14 */ u16 unk_0x14;
    /* 0x16 */ u16 updateMaterialNum; // length of updateMaterialID
    /* 0x18 */ u16* updateMaterialID;
    /* 0x1C */ NaviJUTNameTab nameTab; // names of the animated materials
}; // size 0x2C

// Which texture matrix of its material an animation entry drives; 0xFF: none
struct NaviJ3DTexMtxID {
    u8 getIndex() const { return index; }

    /* 0x0 */ u8 index;
}; // size 0x1

// J3DAnmTextureSRTKey: animates the texture matrices of materials.
struct NaviJ3DAnmTextureSRTKey : NaviJ3DAnmBase {
    u16 getUpdateMaterialNum() const { return trackNum / 3; }
    u16 getUpdateMaterialID(u16 i) const { return updateMaterialID[i]; }

    /* 0x0C */ u8 unk_0xC[8];
    /* 0x14 */ u16 trackNum; // three per animated texture matrix
    /* 0x16 */ u8 unk_0x16[0x12];
    /* 0x28 */ NaviJ3DTexMtxID* updateTexMtxID;
    /* 0x2C */ u16* updateMaterialID;
};

// J3DTevColorAnm / J3DTevKColorAnm: which entry of an animation drives a TEV register of a material
struct NaviJ3DTevColorAnm {
    NaviJ3DTevColorAnm() {}
    NaviJ3DTevColorAnm(u16 index, void* anm) : index(index), enabled(1), anm(anm) {}

    /* 0x0 */ u16 index;
    /* 0x2 */ u16 enabled;
    /* 0x4 */ void* anm; // J3DAnmTevRegKey
}; // size 0x8

// J3DAnmCRegKeyTable / J3DAnmKRegKeyTable: the keys of one animated TEV register
struct NaviJ3DAnmRegKeyTable {
    u8 getColorId() const { return colorId; }

    /* 0x00 */ u16 tables[4][3]; // J3DAnmKeyTableBase of r, g, b, a
    /* 0x18 */ u8 colorId;       // which register
    /* 0x1A */ u16 unk_0x1A;
}; // size 0x1C

// J3DAnmTevRegKey: animates the TEV color (C) and constant color (K) registers of materials.
struct NaviJ3DAnmTevRegKey : NaviJ3DAnmBase {
    u16 getCRegUpdateMaterialNum() const { return cRegUpdateMaterialNum; }
    u16 getKRegUpdateMaterialNum() const { return kRegUpdateMaterialNum; }

    /* 0x0C */ u16 cRegUpdateMaterialNum;
    /* 0x0E */ u16 kRegUpdateMaterialNum;
    /* 0x10 */ u8 unk_0x10[0x10];
    /* 0x20 */ u16* cRegUpdateMaterialID;
    /* 0x24 */ NaviJUTNameTab cRegNameTab;
    /* 0x34 */ u16* kRegUpdateMaterialID;
    /* 0x38 */ NaviJUTNameTab kRegNameTab;
    /* 0x48 */ NaviJ3DAnmRegKeyTable* cRegKeyTable;
    /* 0x4C */ NaviJ3DAnmRegKeyTable* kRegKeyTable;
};

#endif
