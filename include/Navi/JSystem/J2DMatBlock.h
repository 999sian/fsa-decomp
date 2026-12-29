#ifndef NAVI_JSYSTEM_J2DMATBLOCK_H
#define NAVI_JSYSTEM_J2DMATBLOCK_H

#include "types.h"

// Plain-struct views of the TEV settings of JSystem's 2D materials
// (JSystem/J2D/J2DMatBlock.h, JSystem/JUtility/JUTTexture.h) for the Navi sources
// that can't include the JSystem headers yet.

// JSystem's names for the symbols that still have placeholder names:
//   fn_8016C34C   J2DTevBlock2::~J2DTevBlock2
//   lbl_80298980  J2DTevBlock2's vtable
//   fn_8016CF64   J2DTevBlock2::removeTexture
//   fn_8016D038   J2DTevBlock2::setFont(ResFONT*)
//   fn_80119904   JUTResFont::JUTResFont(const ResFONT*, JKRHeap*)
//   fn_8016D24C   J2DTevBlock2::shiftDeleteFlag
//   lbl_80298B14  J2DTevBlock's vtable
//   fn_8016E7A0   J2DTevBlock4::setFont(ResFONT*)
//   fn_80119904   JUTResFont::JUTResFont(const ResFONT*, JKRHeap*)
//   fn_8016EE94   J2DTevBlock8::~J2DTevBlock8
//   lbl_802987D0  J2DTevBlock8's vtable
//   fn_8016FD58   J2DTevBlock8::setTexture(u32, JUTTexture*)
//   fn_80170148   J2DTevBlock8::setPalette
//   fn_80118F5C   JUTTexture::attachPalette
//   fn_80119240   JUTPalette::storeTLUT
//   fn_8015A90C   operator new
//   fn_801706E4   J2DTevBlock16::~J2DTevBlock16
//   lbl_802986F8  J2DTevBlock16's vtable
//   fn_80171640   J2DTevBlock16::setTexture(u32, JUTTexture*)
//   fn_80171900   J2DTevBlock16::setFont(ResFONT*)
//   fn_80118BD0   JUTTexture::~JUTTexture
//   fn_8015AB1C   operator delete
//   fn_8015AB40   operator delete[]
//   fn_80171FEC   J2DIndBlockFull::setGX
//   fn_801698EC   J2DIndTexMtx::load
//   fn_8016991C   J2DIndTexCoordScale::load
//   fn_8016994C   J2DIndTexOrder::load
//   fn_801DE24C   GXSetNumIndStages
//   fn_801DDEA4   GXSetIndTexMtx
//   fn_801DE01C   GXSetIndTexCoordScale
//   fn_801DE160   GXSetIndTexOrder

// JUTTexture::flags
#define NAVI_JUT_TEXTURE_OWNS_IMAGE 0x1   // the image was allocated for a capture
#define NAVI_JUT_TEXTURE_OWNS_PALETTE 0x2 // the embedded palette was allocated by the texture

// JUTTexture
struct NaviJUTTexture {
    /* 0x00 */ u8 texObj[0x20]; // GXTexObj
    /* 0x20 */ void* texInfo;   // ResTIMG
    /* 0x24 */ void* texData;
    /* 0x28 */ void* embPalette;    // JUTPalette
    /* 0x2C */ void* activePalette; // JUTPalette
    /* 0x30 */ u8 wrapS;
    /* 0x31 */ u8 wrapT;
    /* 0x32 */ u8 minFilter;
    /* 0x33 */ u8 magFilter;
    /* 0x34 */ u16 minLOD;
    /* 0x36 */ u16 maxLOD;
    /* 0x38 */ s16 lodBias;
    /* 0x3A */ u8 tlut;
    /* 0x3B */ u8 flags; // NAVI_JUT_TEXTURE_*
    /* 0x3C */ void* image;
}; // size 0x40

// JUTFont: only its destructor, the first virtual function.
struct NaviJUTFont {
    virtual void destroy(s32 freeMemory); // 0x08, ~JUTFont
};

// sizeof(JUTResFont), the JUTFont made from a font resource (ResFONT).
#define NAVI_JUT_RES_FONT_SIZE 0x70

// ownedFlags of the TEV blocks: bit i is set when the block owns textures[i].
// Blocks with up to 4 textures keep the font's flag in the same byte.
#define NAVI_J2D_OWNS_TEXTURE(i) (1 << (i))
#define NAVI_J2D_OWNS_FONT 0x80

// A texNo with no texture.
#define NAVI_J2D_TEX_NO_NONE 0xFFFF

struct NaviJUTPalette;

// J2DTevBlock: the virtual functions all the TEV blocks share. Cast a block to it to call one.
// Only the ones with parameters are described so far; JSystem/J2D/J2DMatBlock.h has the others'.
struct NaviJ2DTevBlock {
    virtual void initialize();            // 0x08
    virtual void setGX();                 // 0x0C
    virtual void loadTexture();           // 0x10
    virtual void getType();               // 0x14
    virtual void getMaxStage();           // 0x18
    virtual void setTexNo();              // 0x1C
    virtual void getTexNo();              // 0x20
    virtual void setFontNo();             // 0x24
    virtual void getFontNo();             // 0x28
    virtual void setTevOrder();           // 0x2C
    virtual void getTevOrder();           // 0x30
    virtual void setTevColor();           // 0x34
    virtual void getTevColor();           // 0x38
    virtual void setTevKColor();          // 0x3C
    virtual void getTevKColor();          // 0x40
    virtual void setTevKColorSel(u32 stage, u8 sel); // 0x44, sel: GXTevKColorSel
    virtual void getTevKColorSel();       // 0x48
    virtual void setTevKAlphaSel(u32 stage, u8 sel); // 0x4C, sel: GXTevKAlphaSel
    virtual void getTevKAlphaSel();       // 0x50
    virtual void setTevStageNum();        // 0x54
    virtual void getTevStageNum();        // 0x58
    virtual void setTevStage();           // 0x5C
    virtual void getTevStage();           // 0x60
    virtual void setTevSwapModeInfo();    // 0x64
    virtual void setTevSwapModeTable();   // 0x68
    virtual void getTevSwapModeTable();   // 0x6C
    virtual void setIndTevStage();        // 0x70
    virtual void getIndTevStage();        // 0x74
    virtual void insertTextureImage();    // 0x78, insertTexture(u32, const ResTIMG*)
    // 0x7C, insertTexture(u32, const ResTIMG*, JUTPalette*)
    virtual bool insertTexturePalette(u32 index, const void* image, NaviJUTPalette* palette);
    virtual bool insertTexture(u32 index, NaviJUTTexture* texture); // 0x80, insertTexture(u32, JUTTexture*)
    virtual void setTextureImage();       // 0x84, setTexture(u32, const ResTIMG*)
    virtual void setTexture();            // 0x88, setTexture(u32, JUTTexture*)
    virtual void removeTexture();         // 0x8C
    virtual void setFontResource();       // 0x90, setFont(ResFONT*)
    virtual void setFont();               // 0x94, setFont(JUTFont*)
    virtual void setPalette();            // 0x98
    virtual void prepareTexture();        // 0x9C
    virtual NaviJUTTexture* getTexture(u32 index); // 0xA0
    virtual void getPalette();            // 0xA4
    virtual void getFont();               // 0xA8
    // Moves the ownership bits of the textures from index on: up a place when a texture
    // was inserted there, down a place when one was removed.
    virtual void shiftDeleteFlag(u8 index, bool inserted); // 0xAC
};

// J2DTevBlock1: TEV settings of a material with a single stage.
struct NaviJ2DTevBlock1 {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u16 texNo[1];
    /* 0x06 */ u16 fontNo;
    /* 0x08 */ u8 tevOrder[1][4];
    /* 0x0C */ s16 tevColor[4][4];
    /* 0x2C */ u8 tevStage[1][8];
    /* 0x34 */ u32 tevKColor[4];
    /* 0x44 */ u8 tevKColorSel[1];
    /* 0x45 */ u8 tevKAlphaSel[1];
    /* 0x46 */ u8 tevSwapModeTable[4];
    /* 0x4C */ u32 indTevStage[1];
    /* 0x50 */ NaviJUTTexture* textures[1];
    /* 0x54 */ NaviJUTPalette* palettes[1];
    /* 0x58 */ NaviJUTFont* font;
    /* 0x5C */ u8 ownedFlags; // mUndeleteFlag in JSystem
}; // size 0x60

// J2DTevBlock2: TEV settings of a material with up to two stages.
struct NaviJ2DTevBlock2 {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u16 texNo[2];
    /* 0x08 */ u16 fontNo;
    /* 0x0A */ u8 tevOrder[2][4];
    /* 0x12 */ s16 tevColor[4][4];
    /* 0x32 */ u8 tevStageNum;
    /* 0x33 */ u8 tevStage[2][8];
    /* 0x44 */ u32 tevKColor[4];
    /* 0x54 */ u8 tevKColorSel[2];
    /* 0x56 */ u8 tevKAlphaSel[2];
    /* 0x58 */ u8 tevSwapModeTable[4];
    /* 0x5C */ u32 indTevStage[2];
    /* 0x64 */ NaviJUTTexture* textures[2];
    /* 0x6C */ void* palettes[2]; // JUTPalette
    /* 0x74 */ NaviJUTFont* font;
    /* 0x78 */ u8 ownedFlags; // mUndeleteFlag in JSystem
}; // size 0x7C

// JUTPalette
struct NaviJUTPalette {
    /* 0x00 */ u8 tlutObj[0xC]; // GXTlutObj
    /* 0x0C */ u8 tlutName;     // GXTlut
    /* 0x0D */ u8 format;       // GXTlutFmt
    /* 0x10 */ void* colorTable;
    /* 0x14 */ u16 numColors;
    /* 0x16 */ u8 transparency;
}; // size 0x18

// J2DTevBlock4: TEV settings of a material with up to four stages.
struct NaviJ2DTevBlock4 {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u16 texNo[4];
    /* 0x0C */ u16 fontNo;
    /* 0x0E */ u8 tevOrder[4][4];
    /* 0x1E */ s16 tevColor[4][4];
    /* 0x3E */ u8 tevStageNum;
    /* 0x3F */ u8 tevStage[4][8];
    /* 0x60 */ u32 tevKColor[4];
    /* 0x70 */ u8 tevKColorSel[4];
    /* 0x74 */ u8 tevKAlphaSel[4];
    /* 0x78 */ u8 tevSwapModeTable[4];
    /* 0x7C */ u32 indTevStage[4];
    /* 0x8C */ NaviJUTTexture* textures[4];
    /* 0x9C */ NaviJUTPalette* palettes[4];
    /* 0xAC */ NaviJUTFont* font;
    /* 0xB0 */ u8 ownedFlags; // mUndeleteFlag in JSystem
}; // size 0xB4

// J2DTevBlock8: TEV settings of a material with up to eight stages.
struct NaviJ2DTevBlock8 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u16 texNo[8];
    /* 0x014 */ u16 fontNo;
    /* 0x016 */ u8 tevOrder[8][4];
    /* 0x036 */ s16 tevColor[4][4];
    /* 0x056 */ u8 tevStageNum;
    /* 0x057 */ u8 tevStage[8][8];
    /* 0x098 */ u32 tevKColor[4];
    /* 0x0A8 */ u8 tevKColorSel[8];
    /* 0x0B0 */ u8 tevKAlphaSel[8];
    /* 0x0B8 */ u8 tevSwapModeTable[4];
    /* 0x0BC */ u32 indTevStage[8];
    /* 0x0DC */ NaviJUTTexture* textures[8];
    /* 0x0FC */ NaviJUTPalette* palettes[8];
    /* 0x11C */ NaviJUTFont* font;
    /* 0x120 */ u8 ownedFlags; // mUndeleteFlag in JSystem
    /* 0x121 */ u8 ownsFont;   // mFontUndeleteFlag in JSystem
}; // size 0x124

// J2DTevBlock16: TEV settings of a material with up to sixteen stages (and eight textures).
struct NaviJ2DTevBlock16 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u16 texNo[8];
    /* 0x014 */ u16 fontNo;
    /* 0x016 */ u8 tevOrder[16][4];
    /* 0x056 */ s16 tevColor[4][4];
    /* 0x076 */ u8 tevStageNum;
    /* 0x077 */ u8 tevStage[16][8];
    /* 0x0F8 */ u32 tevKColor[4];
    /* 0x108 */ u8 tevKColorSel[16];
    /* 0x118 */ u8 tevKAlphaSel[16];
    /* 0x128 */ u8 tevSwapModeTable[4];
    /* 0x12C */ u32 indTevStage[16];
    /* 0x16C */ NaviJUTTexture* textures[8];
    /* 0x18C */ NaviJUTPalette* palettes[8];
    /* 0x1AC */ NaviJUTFont* font;
    /* 0x1B0 */ u8 ownedFlags; // mUndeleteFlag in JSystem
    /* 0x1B1 */ u8 ownsFont;   // mFontUndeleteFlag in JSystem
}; // size 0x1B4

// J2DIndTexOrder: the texture an indirect stage samples.
struct NaviJ2DIndTexOrder {
    /* 0x0 */ u8 texCoordID; // GXTexCoordID
    /* 0x1 */ u8 texMapID;   // GXTexMapID
};

// J2DIndTexMtx
struct NaviJ2DIndTexMtx {
    /* 0x00 */ f32 mtx[2][3];
    /* 0x18 */ s8 scaleExp; // the matrix is scaled by 2^scaleExp
}; // size 0x1C

// J2DIndTexCoordScale: how much an indirect stage's coordinates are scaled down.
struct NaviJ2DIndTexCoordScale {
    /* 0x0 */ u8 scaleS; // GXIndTexScale
    /* 0x1 */ u8 scaleT; // GXIndTexScale
};

// J2DIndBlockFull: the indirect texture settings of a material.
struct NaviJ2DIndBlockFull {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 texStageNum;
    /* 0x05 */ NaviJ2DIndTexOrder texOrders[4];
    /* 0x10 */ NaviJ2DIndTexMtx texMtxs[3];
    /* 0x64 */ NaviJ2DIndTexCoordScale texCoordScales[4];
}; // size 0x6C

#endif
