#ifndef NAVI_JSYSTEM_JUTFONT_H
#define NAVI_JSYSTEM_JUTFONT_H

#include "types.h"

// Views of JSystem's font classes (JSystem/JUtility/JUTFont.h, JUTDbPrint.h) for
// the Navi sources that can't include the JSystem headers yet.

// JUTFont: the virtual functions, in vtable order.
struct NaviJUTFont {
    virtual void destroy(void);                          // 0x08, ~JUTFont
    virtual void setGX(void);                            // 0x0C
    virtual void setGXColors(void);                      // 0x10, setGX(TColor, TColor)
    virtual void drawChar_scale(void);                   // 0x14
    virtual void getLeading(void);                       // 0x18
    virtual void getAscent(void);                        // 0x1C
    virtual void getDescent(void);                       // 0x20
    virtual u32 getHeight(void);                         // 0x24
    virtual u32 getWidth(void);                          // 0x28
    virtual void getWidthEntry(s32 code, void* width);   // 0x2C
    virtual void getCellWidth(void);                     // 0x30
    virtual void getCellHeight(void);                    // 0x34
    virtual void getFontType(void);                      // 0x38
    virtual void getResFont(void);                       // 0x3C
    virtual void isLeadByte(void);                       // 0x40
    virtual void loadImage(s32 code, void* texMapID);    // 0x44, JUTResFont only
};

// JSystem's names for the symbols that still have placeholder names:
//   lbl_802FF2B0  JUTDbPrint::sDebugPrint
//   JKRHeap_sCurrentHeap  JKRHeap::sCurrentHeap
//   fn_8011AB78   JUTDbPrint::start
//   fn_8011AC24   JUTDbPrint::changeFont
//   fn_8015A90C   operator new

// JUTDbPrint: queues debug text and draws it at the end of the frame.
struct NaviJUTDbPrint {
    /* 0x00 */ void* list; // JUTDbPrintList: the queued strings
    /* 0x04 */ NaviJUTFont* font;
    /* 0x08 */ u8 color[4]; // RGBA
    /* 0x0C */ u8 visible;
    /* 0x10 */ void* heap; // JKRHeap
};

#endif
