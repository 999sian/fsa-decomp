#ifndef NAVI_JSYSTEM_J2DSCREEN_H
#define NAVI_JSYSTEM_J2DSCREEN_H

#include "types.h"

// Views of JSystem's 2D classes (JSystem/J2D/J2DScreen.h, J2DMaterial.h,
// J2DAnimation.h) for the Navi sources that can't include the JSystem headers yet.

struct NaviJ2DTevBlock; // Navi/JSystem/J2DMatBlock.h

// J2DMaterial
struct NaviJ2DMaterial {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ u16 index; // compared with the animations' material IDs
    /* 0x0E */ u8 unk_0x0E[0x1A];
    /* 0x28 */ u32 texGenNum; // first field of its J2DTexGenBlock; one per texture
    /* 0x2C */ u8 unk_0x2C[0x44];
    /* 0x70 */ NaviJ2DTevBlock* tevBlock;
    /* 0x74 */ u8 unk_0x74[0x10];
    /* 0x84 */ void* anmPointer; // J2DMaterialAnmPointer, allocated when first animated
}; // size 0x88

// JUTNameTab: a table of names, looked up by index or by name.
struct NaviJUTNameTab {
    /* 0x00 */ void* vtable;
    /* 0x04 */ void* nameTable; // ResNTAB
    /* 0x08 */ const char* strData;
    /* 0x0C */ u16 nameNum;
}; // size 0x10

// J2DScreen: the fields after its J2DPane base.
struct NaviJ2DScreen {
    /* 0x000 */ u8 pane[0x100]; // J2DPane
    /* 0x100 */ u8 isScissor;
    /* 0x102 */ u16 materialCount;
    /* 0x104 */ NaviJ2DMaterial* materials;
    /* 0x108 */ void* texRes;  // J2DResReference
    /* 0x10C */ void* fontRes; // J2DResReference
    /* 0x110 */ NaviJUTNameTab* nameTab; // the materials' names
};

// Material ID of an animation entry whose material isn't in the screen.
#define NAVI_J2D_MATERIAL_ID_NONE 0xFFFF

// J2DAnmBase: the virtual functions, in vtable order.
struct NaviJ2DAnmBase {
    virtual void destroy(void);                                 // 0x08, ~J2DAnmBase
    virtual void searchUpdateMaterialID(NaviJ2DScreen* screen); // 0x0C

    /* 0x04 */ u8 attribute;
    /* 0x06 */ s16 totalFrameCount;
    /* 0x08 */ f32 currentFrame;
    /* 0x0C */ s32 kind; // J2DAnmKind
};

// J2DAnmTevRegKey: animates the TEV color (C) and konst (K) registers.
struct NaviJ2DAnmTevRegKey : NaviJ2DAnmBase {
    /* 0x10 */ u16 cRegUpdateMaterialNum; // length of cRegUpdateMaterialID
    /* 0x12 */ u16 kRegUpdateMaterialNum; // length of kRegUpdateMaterialID
    /* 0x14 */ u8 unk_0x14[0x10];
    /* 0x24 */ u16* cRegUpdateMaterialID;
    /* 0x28 */ u8 cRegNameTab[0x10]; // JUTNameTab
    /* 0x38 */ u16* kRegUpdateMaterialID;
    /* 0x3C */ u8 kRegNameTab[0x10]; // JUTNameTab
    /* 0x4C */ void* cRegKeyTable;   // J3DAnmCRegKeyTable
    /* 0x50 */ void* kRegKeyTable;   // J3DAnmKRegKeyTable
};

#endif
