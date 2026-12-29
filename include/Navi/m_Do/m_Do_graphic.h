#ifndef NAVI_M_DO_M_DO_GRAPHIC_H
#define NAVI_M_DO_M_DO_GRAPHIC_H

#include "types.h"

// The Wind Waker's names (m_Do/m_Do_graphic.h) for the symbols that still have placeholder names:
//   fn_800082C8   mDoGph_gInf_c::create
//   fn_80008504   mDoGph_gInf_c::createHeap
//   lbl_802FB79C  mDoGph_gInf_c::mHeap
//   lbl_802FEB38  mDoGph_gInf_c::mCurrentHeap (index into mHeap)
//   fn_8000A208   the capture's draw sync callback (its assert message, lbl_8020383C, has its name)
//   fn_8000A2BC   the handler of the capture's timeout alarm
//   lbl_8029F8B0  the capture's timeout alarm (OSAlarm)
//   lbl_802FEB42  the capture's current step (NAVI_CAPTURE_STEP_...)
//   lbl_802FEB5C  the draw sync callback to put back after the capture
//   lbl_802037D8  "m_Do_graphic.cpp", the file name its asserts print
//   lbl_8020383C  the message of the assert on the draw sync callback the capture replaces
//   lbl_802FB790  "%s", the format of its assert messages
//   lbl_802FB794  "Halt", OSPanic's message after a failed assert
//
// and for the library functions m_Do_graphic.cpp calls:
//   JKRHeap_sCurrentHeap  JKRHeap::sCurrentHeap
//   fn_8015C788   JKRExpHeap::create(size, parent, errorFlag)
//   JUTAssertion_getSDevice   JUTAssertion::getSDevice
//   JUTAssertion_showAssert_f   JUTAssertion::showAssert_f
//   fn_80007AB8   OSPanic (the game's own, from m_Do_printf.cpp)
//   fn_801BB7E0   OSCancelAlarm
//   fn_801DB640   GXSetDrawSyncCallback (returns the previous callback)

#define NAVI_GRAPHIC_HEAP_SIZE 0x10000 // each of the two heaps in mHeap

// m_Do_graphic.cpp's strings, as offsets from lbl_802037C0
#define NAVI_GRAPHIC_STR_FILE 0x18  // "m_Do_graphic.cpp"
#define NAVI_GRAPHIC_STR_HEAP0 0x3C // "mHeap[0] != 0"
#define NAVI_GRAPHIC_STR_HEAP1 0x4C // "mHeap[1] != 0"
#define NAVI_GRAPHIC_STR_OLDCB 0x7C // the assert on the draw sync callback the capture replaces
#define NAVI_GRAPHIC_STR_CAPTURE_TIMEOUT 0xA0 // "capture timeout\n", in Japanese (Shift-JIS)

// Steps of the screen capture (lbl_802FEB42)
#define NAVI_CAPTURE_STEP_WAIT_DRAW_SYNC 2 // waiting for the GPU's draw sync; the next step follows it

#endif
