#ifndef NAVI_JSYSTEM_J3DMODEL_H
#define NAVI_JSYSTEM_J3DMODEL_H

#include "types.h"
#include "Navi/JSystem/vec.h"

// Views of JSystem's 3D models (JSystem/J3D) for the Navi sources that can't
// include the JSystem headers yet.

struct NaviJUTNameTab; // Navi/JSystem/J2DScreen.h

struct NaviJ3DGXColorS10 {
    /* 0x0 */ s16 r, g, b, a;
};

// J3DTevBlock (JSystem/J3D/J3DTevBlock.h): interface of a material's TEV settings.
// Only the virtual functions up to the last one used are declared; the ones that
// aren't used yet are named after their vtable offset.
struct NaviJ3DTevBlock {
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void setTevColorPtr(u32 index, const NaviJ3DGXColorS10* color); // 0x60
    virtual void setTevColor(u32 index, NaviJ3DGXColorS10 color);           // 0x64
    virtual NaviJ3DGXColorS10* getTevColor(u32 index);                      // 0x68
};

// JSystem's names for the symbols that still have placeholder names:
//   fn_8015A90C   operator new(size)
//   fn_8015AA60   operator new[](size, alignment)
//   fn_80194350   J3DShapePacket::calcDifferedBufferSize
//   fn_801945C4   J3DShapePacket::newDifferedDisplayList
//   fn_80194830   J3DShapePacket::drawFast
//   fn_8018FA7C   J3DGDSetVtxAttrFmtv
//   fn_8019662C   J3DShape::makeVtxArrayCmd
//   fn_80196928   J3DShape::makeVcdVatCmd
//   fn_801969C8   J3DShape::loadPreDrawSetting
//   fn_801A9930   J3DModel::lock
//   fn_801A9A60   J3DModel::unlock
//   fn_801A9E44   J3DModel::diff
//   lbl_802FF6D8  sInterruptFlag, a static of J3DShape::makeVcdVatCmd
//   lbl_802FF6DC  the guard of sInterruptFlag: TRUE once it is initialized
//   lbl_802FF6E0  J3DShape::sOldVcdVatCmd, the vertex format display list loaded last

struct _GXVtxDescList;    // dolphin/gx/GXStruct.h
struct _GXVtxAttrFmtList; // dolphin/gx/GXStruct.h

// J3DVertexData (JSystem/J3D/J3DVertexData.h): the vertex arrays of a model
struct NaviJ3DVertexData {
    /* 0x00 */ u8 unk_0x0[0x14];
    /* 0x14 */ _GXVtxAttrFmtList* vtxAttrFmtList;
    /* 0x18 */ void* vtxPosArray;
    /* 0x1C */ void* vtxNrmArray;
    /* 0x20 */ void* vtxNBTArray;
    /* 0x24 */ void* vtxColorArray[2];
    /* 0x2C */ void* vtxTexCoordArray[8];
    /* 0x4C */ u8 vtxPosFrac;
    /* 0x50 */ u32 vtxPosType; // GXCompType
    /* 0x54 */ u8 vtxNrmFrac;
    /* 0x58 */ u32 vtxNrmType; // GXCompType
};

// J3DShape (JSystem/J3D/J3DShape.h)
struct NaviJ3DShape {
    /* 0x00 */ u8 unk_0x0[8];
    /* 0x08 */ u16 index; // in the model's shapes and shape packets
    /* 0x0A */ u16 mtxGroupNum;
    /* 0x0C */ u32 flags;
    /* 0x10 */ f32 radius;
    /* 0x14 */ f32 min[3]; // bounding box
    /* 0x20 */ f32 max[3];
    /* 0x2C */ u8* vcdVatCmd;    // vertex format display list, NAVI_J3D_VCD_VAT_DL_SIZE bytes
    /* 0x30 */ _GXVtxDescList* vtxDesc; // which attributes the vertices have
    /* 0x34 */ u8 hasNBT;        // TRUE: the normals come with binormals and tangents
    /* 0x38 */ void** shapeMtx;  // J3DShapeMtx, one per matrix group
    /* 0x3C */ void** shapeDraw; // J3DShapeDraw, one per matrix group
    /* 0x40 */ u32 currentMtx[2]; // J3DCurrentMtx: values of the matrix index registers
    /* 0x48 */ u8 hasPNMTXIdx;   // TRUE: each vertex has its own position matrix index
    /* 0x4C */ NaviJ3DVertexData* vertexData;
    /* 0x50 */ void* drawMtxData; // J3DDrawMtxData
    /* 0x54 */ u8* scaleFlagArray;
    /* 0x58 */ void* drawMtx;
    /* 0x5C */ void* nrmMtx;
    /* 0x60 */ u32* currentViewNo;
};

// Size of NaviJ3DShape::vcdVatCmd (J3DShape::kVcdVatDLSize)
#define NAVI_J3D_VCD_VAT_DL_SIZE 0xC0

// J3DErrType: what the functions that allocate return
#define NAVI_J3D_ERR_SUCCESS 0
#define NAVI_J3D_ERR_OUT_OF_MEMORY 4

// J3DDisplayListObj (JSystem/J3D/J3DDisplayListObj.h): a double buffered GX display list
struct NaviJ3DDisplayListObj {
    /* 0x0 */ void* buffers[2]; // [0] is drawn; swapped before writing a new list
    /* 0x8 */ u32 size;         // of the list in the buffer
    /* 0xC */ u32 capacity;     // of each buffer, a multiple of 32
}; // size 0x10

struct NaviJ3DModel;

// J3DShapePacket (JSystem/J3D/J3DPacket.h)
struct NaviJ3DShapePacket {
    /* 0x00 */ u8 unk_0x0[0x20];
    /* 0x20 */ NaviJ3DDisplayListObj* displayList;
    /* 0x24 */ u8 unk_0x24[4];
    /* 0x28 */ NaviJ3DShape* shape;
    /* 0x2C */ u8 unk_0x2C[4];
    /* 0x30 */ f32 (*baseMtx)[4]; // 3x4 matrix the shape's own matrices are multiplied by
    /* 0x34 */ u32 diffFlag; // which material settings the display list can change
    /* 0x38 */ NaviJ3DModel* model;
}; // size 0x3C

// J3DMaterial (JSystem/J3D/J3DMaterial.h)
struct NaviJ3DMaterial {
    /* 0x00 */ void* vtable;
    /* 0x04 */ NaviJ3DMaterial* next; // next material of the same joint
    /* 0x08 */ NaviJ3DShape* shape;
    /* 0x0C */ u8 unk_0xC[0x14];
    /* 0x20 */ u32 diffFlag; // the same for materials that can share a display list
    /* 0x24 */ u8 unk_0x24[8];
    /* 0x2C */ NaviJ3DTevBlock* tevBlock;
    /* 0x30 */ u8 unk_0x30[8];
    /* 0x38 */ NaviJ3DMaterial* origMaterial; // the unique material this one was made from
    /* 0x3C */ void* materialAnm; // J3DMaterialAnm; an address from 0xC0000000 up isn't one
    /* 0x40 */ u8 unk_0x40[0xC];

    void* getMaterialAnm() const {
        if ((u32)materialAnm < 0xC0000000) {
            return materialAnm;
        } else {
            return NULL;
        }
    }
};

// J3DTransformInfo (JSystem/J3D/J3DTypes.h)
struct NaviJ3DTransformInfo {
    /* 0x00 */ NaviVec scale;
    /* 0x0C */ s16 rotation[3]; // x, y, z; 0x10000 is a full turn
    /* 0x14 */ NaviVec translation;
}; // size 0x20

// J3DJoint (JSystem/J3D/J3DJoint.h): a node of a model's skeleton
struct NaviJ3DJoint {
    /* 0x00 */ u32 callBackUserData;
    /* 0x04 */ void* callBack; // J3DJointCallBack
    /* 0x08 */ u32 unk_0x8;
    /* 0x0C */ NaviJ3DJoint* child;
    /* 0x10 */ NaviJ3DJoint* younger; // next joint with the same parent
    /* 0x14 */ u16 jointNo;
    /* 0x16 */ u8 kind; // high nibble: matrix type
    /* 0x17 */ u8 scaleCompensate; // TRUE: ignore the parent's scale
    /* 0x18 */ NaviJ3DTransformInfo transformInfo;
    /* 0x38 */ f32 radius; // of the bounding sphere
    /* 0x3C */ NaviVec min; // bounding box
    /* 0x48 */ NaviVec max;
    /* 0x54 */ void* mtxCalc; // J3DMtxCalc
    /* 0x58 */ NaviJ3DMaterial* mesh; // first material of the joint
}; // size 0x5C

// J3DMaterialTable (JSystem/J3D/J3DMaterialAttach.h)
struct NaviJ3DMaterialTable {
    /* 0x0 */ void* vtable;
    /* 0x4 */ u16 materialNum;
    /* 0x6 */ u16 uniqueMatNum;
    /* 0x8 */ NaviJ3DMaterial** materials;
    /* 0xC */ NaviJUTNameTab* materialNames;
    /* 0x10 */ NaviJ3DMaterial* uniqueMaterials; // array of uniqueMatNum, or NULL
    /* 0x14 */ u8 unk_0x14[8];
    /* 0x1C */ u16 locked; // TRUE: the materials' display lists can't be changed
    /* 0x1E */ u8 unk_0x1E[2];
}; // size 0x20

// NaviJ3DModelData::modelDataType: loaded from a file with ready-made display lists (.bdl)
#define NAVI_J3D_MODEL_DATA_BDL 1

// J3DModelData (JSystem/J3D/J3DModelData.h)
struct NaviJ3DModelData {
    /* 0x00 */ u8 unk_0x0[0x1C];
    /* 0x1C */ u32 modelDataType;
    /* 0x20 */ u8 unk_0x20[8];
    /* 0x28 */ NaviJ3DJoint** joints;
    /* 0x2C */ u8 unk_0x2C[0x10];
    /* 0x3C */ f32 (*invJointMtx)[3][4]; // inverse bind matrix of each joint
    /* 0x40 */ u8 unk_0x40[0x18];
    /* 0x58 */ NaviJ3DMaterialTable materialTable;
    /* 0x78 */ u8 unk_0x78[8];
    /* 0x80 */ NaviJ3DShape** shapes;
};

// J3DModel (JSystem/J3D/J3DModel.h)
struct NaviJ3DModel {
    virtual void update();         // 0x08
    virtual void entry();          // 0x0C
    virtual void calc();           // 0x10
    virtual void calcMaterial();   // 0x14
    virtual void calcDiffTexMtx(); // 0x18
    virtual void viewCalc();       // 0x1C

    /* 0x04 */ NaviJ3DModelData* modelData;
    /* 0x08 */ u8 unk_0x8[0xBC];
    /* 0xC4 */ NaviJ3DShapePacket* shapePackets; // one per shape
};

#endif
