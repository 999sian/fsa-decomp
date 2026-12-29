#ifndef NAVI_JSYSTEM_J2DPICTURE_H
#define NAVI_JSYSTEM_J2DPICTURE_H

#include "types.h"
#include "Navi/JSystem/J2DMatBlock.h" // NaviJ2DTevBlock, NaviJUTTexture
#include "Navi/JSystem/J2DScreen.h"   // NaviJ2DMaterial

// View of JSystem's J2DPictureEx (JSystem/J2D/J2DPicture.h) for the Navi sources
// that can't include the JSystem headers yet.

// JSystem's names for the symbols that still have placeholder names:
//   fn_80184FA8   J2DPictureEx::~J2DPictureEx
//   lbl_80299244  J2DPictureEx's vtable
//   fn_80185E08   J2DPictureEx::remove(JUTTexture*)
//   fn_801855F8   J2DPictureEx::insert(const ResTIMG*, JUTPalette*, u8, f32)
//   fn_80185724   J2DPictureEx::insert(JUTTexture*, u8, f32)
//   fn_801857C8   J2DPictureEx::insertCommon(u8, f32)
//   fn_80185B00   J2DPictureEx::isInsert(u8) const

// J2DPictureEx: a picture pane drawn with a J2DMaterial.
// JSystem overloads many of the virtual functions; here each has its own name.
// Only the ones with parameters are described so far; JSystem/J2D/J2DPicture.h has the others'.
struct NaviJ2DPictureEx {
    virtual void destroy();                // 0x08, ~J2DPictureEx
    virtual void getTypeID();              // 0x0C
    virtual void move();                   // 0x10
    virtual void add();                    // 0x14
    virtual void resize(f32 x, f32 y);     // 0x18
    virtual void setCullBack();            // 0x1C, setCullBack(bool)
    virtual void setCullMode();            // 0x20, setCullBack(GXCullMode)
    virtual void setAlpha();               // 0x24
    virtual void setConnectParent();       // 0x28
    virtual void calcMtx();                // 0x2C
    virtual void update();                 // 0x30
    virtual void drawSelf();               // 0x34, drawSelf(f32, f32)
    virtual void drawSelfMtx();            // 0x38, drawSelf(f32, f32, Mtx*)
    virtual void search();                 // 0x3C
    virtual void searchUserInfo();         // 0x40
    virtual void makeMatrix();             // 0x44, makeMatrix(f32, f32)
    virtual void makeMatrixOffset();       // 0x48, makeMatrix(f32, f32, f32, f32)
    virtual void isUsedImage();            // 0x4C, isUsed(const ResTIMG*)
    virtual void isUsedFont();             // 0x50, isUsed(const ResFONT*)
    virtual void clearAnmTransform();      // 0x54
    virtual void rewriteAlpha();           // 0x58
    virtual void setAnimation();           // 0x5C, setAnimation(J2DAnmBase*)
    virtual void setAnimationTransform();  // 0x60, setAnimation(J2DAnmTransform*)
    virtual void setAnimationColor();      // 0x64, setAnimation(J2DAnmColor*)
    virtual void setAnimationTexPattern(); // 0x68, setAnimation(J2DAnmTexPattern*)
    virtual void setAnimationTextureSRT(); // 0x6C, setAnimation(J2DAnmTextureSRTKey*)
    virtual void setAnimationTevReg();     // 0x70, setAnimation(J2DAnmTevRegKey*)
    virtual void setAnimationVisibility(); // 0x74, setAnimation(J2DAnmVisibilityFull*)
    virtual void setAnimationVtxColor();   // 0x78, setAnimation(J2DAnmVtxColor*)
    virtual void animationTransform();     // 0x7C
    virtual void setVisibileAnimation();   // 0x80
    virtual void setAnimationVF();         // 0x84
    virtual void setVtxColorAnimation();   // 0x88
    virtual void setAnimationVC();         // 0x8C
    virtual void animationPane();          // 0x90
    virtual void initiate();               // 0x94
    virtual void prepareTexture();         // 0x98
    virtual void appendImage();            // 0x9C, append(const ResTIMG*, f32)
    virtual void appendImagePalette();     // 0xA0, append(const ResTIMG*, JUTPalette*, f32)
    virtual void appendFile();             // 0xA4, append(const char*, f32)
    virtual void appendFilePalette();      // 0xA8, append(const char*, JUTPalette*, f32)
    virtual void appendTexture();          // 0xAC, append(JUTTexture*, f32)
    virtual void prependImage();           // 0xB0, prepend(const ResTIMG*, f32)
    virtual void prependImagePalette();    // 0xB4, prepend(const ResTIMG*, JUTPalette*, f32)
    virtual void prependFile();            // 0xB8, prepend(const char*, f32)
    virtual void prependFilePalette();     // 0xBC, prepend(const char*, JUTPalette*, f32)
    virtual void prependTexture();         // 0xC0, prepend(JUTTexture*, f32)
    virtual void insertImage();            // 0xC4, insert(const ResTIMG*, u8, f32)
    virtual void insertImagePalette();     // 0xC8, insert(const ResTIMG*, JUTPalette*, u8, f32)
    virtual void insertFile();             // 0xCC, insert(const char*, u8, f32)
    virtual void insertFilePalette();      // 0xD0, insert(const char*, JUTPalette*, u8, f32)
    virtual void insertTexture();          // 0xD4, insert(JUTTexture*, u8, f32)
    virtual BOOL removeAt(u8 index);       // 0xD8, remove(u8)
    virtual BOOL removeLast();             // 0xDC, remove()
    virtual BOOL removeTexture(NaviJUTTexture* texture); // 0xE0, remove(JUTTexture*)
    virtual void drawSimple();             // 0xE4
    virtual void drawIndexed();            // 0xE8
    virtual void drawSized();              // 0xEC
    virtual void drawOutSimple();          // 0xF0
    virtual void drawOutSized();           // 0xF4
    virtual void drawOutBox();             // 0xF8
    virtual void loadMap();                // 0xFC
    virtual void load();                   // 0x100
    virtual void setBlendRatio();          // 0x104
    virtual void setBlendColorRatio();     // 0x108
    virtual void setBlendAlphaRatio();     // 0x10C
    virtual void* changeTexture(const void* img, u8 id); // 0x110, changeTexture(const ResTIMG*, u8)

    void scale(f32 sx, f32 sy) {
        scaleX = sx;
        scaleY = sy;
        calcMtx();
    }

    /* 0x004 */ u8 unk_0x004[0xC8];
    /* 0x0CC */ f32 scaleX;
    /* 0x0D0 */ f32 scaleY;
    /* 0x0D4 */ u8 unk_0x0D4[0x94]; // the rest of J2DPane and J2DPicture
    /* 0x168 */ NaviJ2DMaterial* material;
};

#endif
