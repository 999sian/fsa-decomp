#ifndef NAVI_D_GBA_CHECK_H
#define NAVI_D_GBA_CHECK_H

#include "types.h"

// The GBA connection check screen of d_gbaCheck.cpp. The file's name and "mGba.screen" come from its
// assert messages; the other names are descriptive.
//
// What the symbols that still have placeholder names are:
//   fn_8010CD28  screenSet: creates the screen from gba.blo
//   fn_8010CDD8  loads the screen's animations and attaches them to its panes
//   fn_8010CF1C  advances the animations by a frame
//   fn_8010CFE0  queues mGba in a display list
//   fn_8010D01C  deletes the screen and its animations
//   fn_8010D0E0  mGba's draw
//   fn_8010D144  mGba's destructor
//   lbl_802FEC60  the archive with the gba.* files
//   lbl_8028EB08  "d_gbaCheck.cpp"
//   lbl_8028EB18  "mGba.screen != 0"
//   lbl_8028EB2C  "bpk != 0"
//   lbl_802FDBD0  "%s"
//   lbl_802FDBD4  "Halt"
//   lbl_802FDBDC  "gba.blo", the screen's layout
//   lbl_802FDBE4  "gba.bck", its transform animation
//   lbl_802FDBEC  "gba.bpk", its color animation
//
// and the functions of other files that it calls:
//   fn_8015A90C  operator new
//   J2DScreen_ctor  J2DScreen::J2DScreen
//   J2DScreen_setPriority  J2DScreen::setPriority(resName, flags, archive)
//   fn_8015FDA8  JKRArchive::getGlbResource(resName, archive)
//   fn_8018A8E0  J2DAnmLoaderDataBase::load
//   JUTAssertion_getSDevice  JUTAssertion::getSDevice
//   JUTAssertion_showAssert_f  JUTAssertion::showAssert_f
//   fn_80007AB8  OSPanic

#define NAVI_J2D_SCREEN_SIZE 0x118            // sizeof(J2DScreen)
#define NAVI_GBA_CHECK_SCREEN_FLAGS 0x100000  // setPriority's flags for gba.blo

// The check screen's entry in the 2D display list
struct NaviGbaCheckDraw {
    /* 0x0 */ void* vtable;
    /* 0x4 */ void* screen; // J2DScreen
}; // size 0x8

struct NaviGbaCheck {
    /* 0x00 */ u8 unk_0x00[4];
    /* 0x04 */ NaviGbaCheckDraw mGba;
    /* 0x0C */ void* archive;        // JKRArchive
    /* 0x10 */ void* gbaPane;        // pane 'p_gbaw', moved by transformAnm
    /* 0x14 */ void* arrowPane;      // pane 'yajirusi' (arrow), colored by colorAnm
    /* 0x18 */ void* colorAnm;       // gba.bpk
    /* 0x1C */ void* transformAnm;   // gba.bck
    /* 0x20 */ s32 colorFrame;
    /* 0x24 */ s32 transformFrame;
}; // size 0x28

#endif
