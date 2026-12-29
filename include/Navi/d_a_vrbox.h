#ifndef NAVI_D_A_VRBOX_H
#define NAVI_D_A_VRBOX_H

#include "types.h"
#include "Navi/f_op_actor.h"

// The sky box actor of d_a_vrbox.cpp (The Wind Waker's daVrbox_c).
//
// What the symbols that still have placeholder names are:
//   fn_80070D78  the solid heap callback, only calls fn_80070D98
//   fn_80070D98  createHeap: loads the sky's model
//   lbl_802FCA18  "stage", the archive with the sky's model
//   lbl_80280CF8  the file's data, see NaviVrboxData
//   lbl_802FCA20  "%s"
//   lbl_802FCA24  "Halt"
//
// and the functions of other files that it calls (The Wind Waker's names):
//   fn_800639B4  dRes_control_c::getRes(arcName, resName, resInfo, resInfoNum)
//   fn_80011CF4  mDoExt_J3DModel__create(modelData, modelFlag, differedDlistFlag)
//   JUTAssertion_getSDevice  JUTAssertion::getSDevice
//   JUTAssertion_showAssert_f  JUTAssertion::showAssert_f
//   fn_80007AB8  OSPanic
//   lbl_802B7CA0  g_dComIfG_gameInfo

// The start of d_a_vrbox.cpp's data (lbl_80280CF8)
struct NaviVrboxData {
    /* 0x00 */ u8 unk_0x00[0x18];
    /* 0x18 */ char modelName[0xC];      // "vr_sky.bdl"
    /* 0x24 */ char fileName[0x10];      // "d_a_vrbox.cpp"
    /* 0x34 */ char modelDataAssert[0x10]; // "modelData != 0"
}; // size 0x44

struct NaviVrbox : NaviActor {
    /* 0x244 */ u8 unk_0x244[8]; // request_of_phase_process_class
    /* 0x24C */ void* model;     // J3DModel
};

#endif
