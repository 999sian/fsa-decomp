#ifndef NAVI_JSYSTEM_J2DWINDOW_H
#define NAVI_JSYSTEM_J2DWINDOW_H

#include "types.h"
#include "Navi/JSystem/J2DMatBlock.h" // NaviJUTTexture, NaviJUTPalette

// Plain-struct view of JSystem's J2DWindow (JSystem/J2D/J2DWindow.h) for the Navi
// sources that can't include the JSystem headers yet.

// JSystem's names for the symbols that still have placeholder names:
//   fn_8017A970   J2DWindow::J2DWindow()
//   fn_8017AA68   J2DWindow::J2DWindow(J2DPane*, JSURandomInputStream*, JKRArchive*)
//   fn_8017B07C   J2DWindow::private_initiate, reads the window from the stream
//   fn_8017B7E4   J2DWindow::~J2DWindow
//   fn_8017C0A8   J2DWindow::setContentsColor(TColor, TColor, TColor, TColor)
//   lbl_80298DF0  J2DWindow's vtable
//   fn_80176550   J2DPane::J2DPane()
//   fn_80176FE8   J2DPane::~J2DPane

// J2DWindow: a pane drawn as a frame of four corner textures around its contents.
struct NaviJ2DWindow {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0xFC];       // the rest of J2DPane
    /* 0x100 */ NaviJUTTexture* frameTextures[4];
    /* 0x110 */ NaviJUTTexture* contentsTexture; // optional
    /* 0x114 */ f32 contentsBox[4];       // left, top, right, bottom
    /* 0x124 */ NaviJUTPalette* palette;
    /* 0x128 */ u32 contentsColors[4];    // RGBA, one per corner of the contents
    /* 0x138 */ u32 white;                // RGBA
    /* 0x13C */ u32 black;                // RGBA
    /* 0x140 */ u8 unk_0x140[4];
    /* 0x144 */ u8 unk_0x144;             // read from the layout file
}; // size 0x148

#endif
