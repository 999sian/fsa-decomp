#ifndef NAVI_M_DO_EXT_H
#define NAVI_M_DO_EXT_H

#include "types.h"
#include "Navi/J3DFrameCtrl.h"
#include "Navi/JSystem/JKRHeap.h"

// The game's heaps, from m_Do_ext.cpp. The names come from the file's assert messages and
// from The Wind Waker's version of the file.

// What the symbols that still have placeholder names are:
//   fn_8000F3D0  mDoExt_createGameHeap(heapSize, parentHeap)
//   fn_8000F484  mDoExt_getGameHeap
//   fn_8000F48C  mDoExt_createZeldaHeap(heapSize, parentHeap)
//   fn_8000F53C  mDoExt_createCommandHeap(heapSize, parentHeap)
//   fn_8000F5E4  mDoExt_getCommandHeap
//   fn_8000F5EC  mDoExt_createArchiveHeap(heapSize, parentHeap)
//   lbl_802FEBA0  gameHeap
//   lbl_802FEBA4  zeldaHeap
//   lbl_802FEBA8  commandHeap
//   lbl_802FEBAC  archiveHeap
//   lbl_80203E28  "commandHeap == 0 || heapSize == 0"
//   lbl_80203E08  "zeldaHeap == 0 || heapSize == 0"
//   lbl_80203B9C  "m_Do_ext.cpp"
//   lbl_802FB810  "%s"
//   lbl_802FB814  "Halt"
//   lbl_80203DE8  "gameHeap == 0 || heapSize == 0"
//   lbl_80203E4C  "archiveHeap == 0 || heapSize == 0"
//
// and the functions of other files that it calls:
//   fn_8015AC80  JKRExpHeap::create(size, parent, errorFlag)
//   JUTAssertion_getSDevice  JUTAssertion::getSDevice
//   JUTAssertion_showAssert_f  JUTAssertion::showAssert_f
//   fn_80007AB8  OSPanic

//   fn_801AA6F0  J3DFrameCtrl::update
//
// The animation players:
//   fn_8000D6F4  mDoExt_baseAnm::play
//   lbl_80203BC4  "mFrameCtrl != 0"
//   lbl_802FFB6C  0.0f

// The heaps are NaviJKRExpHeap (Navi/JSystem/JKRHeap.h).

// mDoExt_baseAnm: the base of the material animation players (mDoExt_bpkAnm, btkAnm, brkAnm...).
struct NaviBaseAnm {
    /* 0x0 */ void* vtable;
    /* 0x4 */ NaviJ3DFrameCtrl* frameCtrl;
};

// NaviJ3DFrameCtrl::state: the animation stopped at its end
#define NAVI_J3D_FRAME_STATE_STOPPED 1

// JKRExpHeap's allocation mode, set on the game and archive heaps
#define NAVI_JKR_ALLOC_MODE_1 1

#endif
