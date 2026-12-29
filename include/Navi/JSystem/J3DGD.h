#ifndef NAVI_JSYSTEM_J3DGD_H
#define NAVI_JSYSTEM_J3DGD_H

#include "types.h"

// GD display list object (GDCurrentDL in dolphin/gd.h).
struct NaviGDLObj {
    /* 0x0 */ u8* start;
    /* 0x4 */ u32 length;
    /* 0x8 */ u8* ptr; // next byte to write
    /* 0xC */ u8* top; // end of the buffer
};

// First byte of a GX FIFO command.
#define NAVI_GX_CMD_LOAD_XF_REG 0x10
#define NAVI_GX_CMD_LOAD_BP_REG 0x61

// XF register addresses.
#define NAVI_XF_REG_MATERIAL0 0x100C

extern "C" void fn_801E012C(void); // GDOverflowed: calls the overflow callback

// GD's names for the other functions that still have placeholder names:
//   fn_801DFFF0   GDInitGDLObj(list, start, length)
//   fn_801E0008   GDFlushCurrToMem: writes the current list back from the data cache
//   fn_801E0034   GDPadCurr32: fills the current list with GX_NOP up to a multiple of 32
//   fn_801E015C   GDSetVtxDescv(vtxDescList)

// __GDCurrentDL (formerly lbl_802FFA80) is the display list being written. It is declared
// inside each helper because older code in the Navi sources may declare it differently.
inline void NaviGDOverflowCheck(u32 size) {
    extern NaviGDLObj* __GDCurrentDL;
    if (__GDCurrentDL->ptr + size > __GDCurrentDL->top) {
        fn_801E012C();
    }
}

inline void NaviGDWrite_u8(u8 data) {
    extern NaviGDLObj* __GDCurrentDL;
    *__GDCurrentDL->ptr++ = data;
}

inline void NaviGDWrite_u16(u16 data) {
    NaviGDWrite_u8((data >> 8) & 0xff);
    NaviGDWrite_u8(data & 0xff);
}

inline void NaviGDWrite_u32(u32 data) {
    NaviGDWrite_u8((data >> 24) & 0xff);
    NaviGDWrite_u8((data >> 16) & 0xff);
    NaviGDWrite_u8((data >> 8) & 0xff);
    NaviGDWrite_u8(data & 0xff);
}

inline void NaviGDWrite_f32(f32 data) {
    union {
        f32 f;
        u32 u;
    } fid;
    fid.f = data;
    NaviGDWrite_u32(fid.u);
}

// Header of a command that loads `count` consecutive XF registers from `reg`.
inline void NaviGDWriteXFCmdHdr(u16 reg, u8 count) {
    NaviGDWrite_u8(NAVI_GX_CMD_LOAD_XF_REG);
    NaviGDWrite_u16(count - 1);
    NaviGDWrite_u16(reg);
}

inline void NaviGDWriteXFCmd(u16 reg, u32 val) {
    NaviGDWrite_u8(NAVI_GX_CMD_LOAD_XF_REG);
    NaviGDWrite_u16(0);
    NaviGDWrite_u16(reg);
    NaviGDWrite_u32(val);
}

inline u16 NaviGDLightID2Index(u32 id) {
    u16 lightIdx = (31 - __cntlzw(id));
    if (lightIdx > 7) {
        lightIdx = 0;
    }
    return lightIdx;
}

inline u16 NaviGDLightID2Offset(u32 id) {
    return NaviGDLightID2Index(id) * 0x10;
}

// Loads one BP register; the top byte of `cmd` is the register number.
inline void NaviGDWriteBPCmd(u32 cmd) {
    NaviGDWrite_u8(NAVI_GX_CMD_LOAD_BP_REG);
    NaviGDWrite_u32(cmd);
}

// J3DTevStage (JSystem/J3D/J3DTypes.h): two ready-made BP commands, one for the
// colour combiner and one for the alpha combiner of a TEV stage.
struct NaviJ3DTevStage {
    /* 0x0 */ u8 colorReg; // BP register number
    /* 0x1 */ u8 colorOp;
    /* 0x2 */ u8 colorAB;
    /* 0x3 */ u8 colorCD;
    /* 0x4 */ u8 alphaReg; // BP register number
    /* 0x5 */ u8 alphaOp;
    /* 0x6 */ u8 alphaAB;
    /* 0x7 */ u8 swapMode; // also holds the end of the alpha inputs
};

// J3DTevOrder (JSystem/J3D/J3DTypes.h)
struct NaviJ3DTevOrder {
    /* 0x0 */ u8 texCoordId;
    /* 0x1 */ u8 texMapId;
    /* 0x2 */ u8 channelId;
    /* 0x3 */ u8 unk_0x3;
};

// J3DTevBlock1 (JSystem/J3D/J3DTevBlock.h): TEV settings of a one-stage material.
struct NaviJ3DTevBlock1 {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u32 texNoOffset;
    /* 0x08 */ u16 texNo[1]; // 0xFFFF: no texture
    /* 0x0A */ NaviJ3DTevOrder tevOrders[1];
    /* 0x0E */ NaviJ3DTevStage tevStages[1];
    /* 0x18 */ u32 indTevStages[1]; // BP command without its register number
};

// First fields of J3DTevBlock2 (JSystem/J3D/J3DTevBlock.h): TEV settings of a
// two-stage material.
struct NaviJ3DTevBlock2 {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u32 texNoOffset;
    /* 0x08 */ u16 texNo[2]; // 0xFFFF: no texture
    /* 0x0C */ NaviJ3DTevOrder tevOrders[2];
};

// J3DTexCoordScaleInfo (JSystem/J3D/J3DTypes.h): size and wrap mode of the texture
// loaded in one texture map. lbl_802EE5D4 is J3DSys::sTexCoordScaleTable[8].
struct NaviJ3DTexCoordScaleInfo {
    /* 0x0 */ u16 scaleS; // texture width
    /* 0x2 */ u16 scaleT; // texture height
    /* 0x4 */ u16 wrapS;  // GXTexWrapMode
    /* 0x6 */ u16 wrapT;  // GXTexWrapMode
};

#define NAVI_J3D_NO_TEXTURE 0xFFFF

// J3D's names for the texture number functions (J3DTevs.cpp) that still have
// placeholder names. A material's display list can hold texture numbers in place of
// the commands that load the textures:
//   fn_801A602C   isTexNoReg(cmd): is the command at cmd a texture number?
//   fn_801A6050   getTexNoReg(cmd): that texture number
//   fn_801A605C   loadTexNo(texMap, texNo): writes the commands that load the texture
//
// J3DTevBlock.h's indexToPtr, one copy per class. It replaces those texture numbers
// with the commands (fn_801BC250 is DCStoreRange):
//   fn_801A37C4   J3DTevBlock16::indexToPtr
//   fn_801A3C0C   J3DTevBlock4::indexToPtr
//   fn_801A404C   J3DTevBlock2::indexToPtr
//   fn_801A448C   J3DTevBlock1::indexToPtr
//   fn_801A4708   J3DTevBlockPatched::indexToPtr

// First fields of J3DTevBlock4 (JSystem/J3D/J3DTevBlock.h): TEV settings of a
// material with up to four stages.
struct NaviJ3DTevBlock4 {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u32 texNoOffset; // of the texture commands in the material's display list
    /* 0x08 */ u16 texNo[4];    // NAVI_J3D_NO_TEXTURE: no texture
};

// First fields shared by J3DTevBlock16 and J3DTevBlockPatched
// (JSystem/J3D/J3DTevBlock.h), the TEV settings that use up to eight textures.
struct NaviJ3DTevBlock8Tex {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u32 texNoOffset; // of the texture commands in the material's display list
    /* 0x08 */ u16 texNo[8];    // NAVI_J3D_NO_TEXTURE: no texture
};

// ResTIMG (JSystem/ResTIMG.h): header of a texture.
struct NaviResTIMG {
    /* 0x00 */ u8 textureFormat;
    /* 0x01 */ u8 transparency;
    /* 0x02 */ u16 width;
    /* 0x04 */ u16 height;
    /* 0x06 */ u8 wrapS;
    /* 0x07 */ u8 wrapT;
    /* 0x08 */ u8 indexTexture; // 1: the texture has a palette
    /* 0x09 */ u8 paletteFormat;
    /* 0x0A */ u16 paletteEntryCount;
    /* 0x0C */ u32 paletteOffset;
    /* 0x10 */ u8 unk_0x10[0x10];
};

// J3DTexture (JSystem/J3D/J3DTexture.h): the textures of a model.
struct NaviJ3DTexture {
    /* 0x0 */ u16 num;
    /* 0x2 */ u16 unk_0x2;
    /* 0x4 */ NaviResTIMG* res;
};

// Part of J3DSys (JSystem/J3D/J3DSys.h). g_j3dSys is j3dSys.
struct NaviJ3DModel;       // Navi/JSystem/J3DModel.h
struct NaviJ3DShapePacket; // Navi/JSystem/J3DModel.h

struct NaviJ3DSys {
    /* 0x000 */ f32 viewMtx[3][4];
    /* 0x030 */ u8 unk_0x30[8];
    /* 0x038 */ NaviJ3DModel* model; // being drawn
    /* 0x03C */ u8 unk_0x3C[4];
    /* 0x040 */ NaviJ3DShapePacket* shapePacket; // being drawn
    /* 0x044 */ u8 unk_0x44[0x14];
    /* 0x058 */ NaviJ3DTexture* texture; // textures of the model being drawn
    /* 0x05C */ u8 unk_0x5C[0xA8];
    /* 0x104 */ f32 (*modelDrawMtx)[3][4]; // the model's draw matrices
    /* 0x108 */ u8 unk_0x108[0x14];
}; // size 0x11C

// Bytes of display list used to load one texture: four BP commands of five bytes,
// and seven more when it has a palette.
#define NAVI_J3D_TEXTURE_DL_SIZE 0x14
#define NAVI_J3D_PALETTE_DL_SIZE 0x23

struct NaviJ3DGXColor {
    /* 0x0 */ u8 r, g, b, a;
};

// J3DColorBlock (JSystem/J3D/J3DColorBlock.h): interface of a material's colour settings.
// Only the virtual functions up to the last one used are declared.
struct NaviJ3DColorBlock {
    virtual void load();
    virtual void reset(NaviJ3DColorBlock* other);
    virtual void patch();
    virtual void patchMatColor();
    virtual void patchLight();
    virtual void diff(u32 flags);
    virtual void diffMatColor();
    virtual void diffLight();
    virtual u32 countDLSize();
    virtual u32 getType();
    virtual void setMatColorPtr(u32 index, const NaviJ3DGXColor* color);
    virtual void setMatColor(u32 index, NaviJ3DGXColor color);
    virtual NaviJ3DGXColor* getMatColor(u32 index);
    virtual void setAmbColorPtr(u32 index, const NaviJ3DGXColor* color);
    virtual void setAmbColor(u32 index, NaviJ3DGXColor color);
    virtual NaviJ3DGXColor* getAmbColor(u32 index);
    virtual void setColorChanNum(u8 num);
    virtual void setColorChanNumPtr(const u8* num);
    virtual u8 getColorChanNum();
    virtual void setColorChan(u32 index, const u16& chan);
    virtual void setColorChanPtr(u32 index, const u16* chan);
    virtual u16* getColorChan(u32 index);
};

// Fields of J3DColorBlockLightOff (JSystem/J3D/J3DColorBlock.h), for unlit materials.
struct NaviJ3DColorBlockLightOff {
    /* 0x00 */ void* vtable;
    /* 0x04 */ NaviJ3DGXColor matColors[2];
    /* 0x0C */ u8 colorChanNum;
    /* 0x0D */ u8 unk_0xD;
    /* 0x0E */ u16 colorChans[4]; // J3DColorChan: packed GX channel control
};

struct NaviJ3DVec {
    /* 0x0 */ f32 x, y, z;
};

// J3DLightObj (JSystem/J3D/J3DTevs.h): settings of one GX light.
struct NaviJ3DLightObj {
    /* 0x00 */ NaviJ3DVec position;
    /* 0x0C */ NaviJ3DVec direction;
    /* 0x18 */ NaviJ3DGXColor color;
    /* 0x1C */ NaviJ3DVec cosAtten;  // angle attenuation: constant, linear, quadratic
    /* 0x28 */ NaviJ3DVec distAtten; // distance attenuation: constant, linear, quadratic
};

// Bytes of display list used to load one light.
#define NAVI_J3D_LIGHT_DL_SIZE 0x48

// Write one setting of a light to the display list. `lightId` is a GXLightID (1 << index).
extern "C" void fn_8018F6A4(u32 lightId, f32 x, f32 y, f32 z);                             // J3DGDSetLightPos
extern "C" void fn_8018F27C(u32 lightId, f32 a0, f32 a1, f32 a2, f32 k0, f32 k1, f32 k2); // J3DGDSetLightAttn
extern "C" void fn_8018F594(u32 lightId, NaviJ3DGXColor color);                            // J3DGDSetLightColor
extern "C" void fn_8018F890(u32 lightId, f32 x, f32 y, f32 z);                             // J3DGDSetLightDir

// J3DFogInfo (JSystem/J3D/J3DPE.h)
struct NaviJ3DFogInfo {
    /* 0x00 */ u8 type;      // GXFogType
    /* 0x01 */ u8 adjEnable; // range adjustment: corrects the fog towards the screen's sides
    /* 0x02 */ u16 center;   // screen x the range adjustment is centred on
    /* 0x04 */ f32 startZ;
    /* 0x08 */ f32 endZ;
    /* 0x0C */ f32 nearZ;
    /* 0x10 */ f32 farZ;
    /* 0x14 */ u32 color; // NaviJ3DGXColor, copied as one word
    /* 0x18 */ u16 adjTable[10];
}; // size 0x2C

// J3DPEBlockFull (JSystem/J3D/J3DPE.h): pixel engine settings of a material with fog.
//   fn_801A146C  J3DPEBlockFull::patch
//   fn_801A151C  J3DPEBlockFull::diffFog
struct NaviJ3DPEBlockFull {
    /* 0x00 */ void* vtable;
    /* 0x04 */ NaviJ3DFogInfo fog;
    /* 0x30 */ u8 alphaComp[4]; // J3DAlphaComp
    /* 0x34 */ u8 blend[4];     // J3DBlend
    /* 0x38 */ u16 zMode;       // J3DZMode
    /* 0x3A */ u8 zCompLoc;
    /* 0x3B */ u8 dither;
    /* 0x3C */ u32 fogOffset; // of the fog commands in the material's display list
}; // size 0x40

// J3DTexCoord (JSystem/J3D/J3DTypes.h): how one texture coordinate is generated.
struct NaviJ3DTexCoord {
    /* 0x0 */ u8 texGenType; // GXTexGenType
    /* 0x1 */ u8 texGenSrc;  // GXTexGenSrc
    /* 0x2 */ u8 texGenMtx;  // GXTexMtx
    /* 0x3 */ u8 unk_0x3[3];
};

// texGenMtx of a coordinate that uses no texture matrix (GX_IDENTITY).
#define NAVI_GX_IDENTITY 0x3C

// Fields of J3DTexGenBlockPatched (JSystem/J3D/J3DTexGenBlock.h), shared by
// J3DTexGenBlock4 and J3DTexGenBlockBasic: texture coordinate settings of a material.
struct NaviJ3DTexGenBlock {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u32 texGenNum;
    /* 0x08 */ NaviJ3DTexCoord texCoords[8];
    /* 0x38 */ void* texMtx[8];     // J3DTexMtx*, NULL: no matrix
    /* 0x58 */ u32 texMtxOffset;    // of the matrix commands in the material's display list
};

// Bytes of display list used to load the fog: eleven BP commands of five bytes.
#define NAVI_J3D_FOG_DL_SIZE 0x37

#endif
