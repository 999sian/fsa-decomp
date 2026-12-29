#ifndef NAVI_M_DO_RESET_H
#define NAVI_M_DO_RESET_H

#include "types.h"

// Resetting the console (The Wind Waker's m_Do/m_Do_Reset.h).

// The Wind Waker's, JSystem's and the SDK's names for the symbols that still have placeholder names:
//   fn_800129BC   mDoRst_reset
//   fn_80013B48   mDoDvdErr_ThdCleanup
//   fn_8011B978   JUTGamePad::clearForReset
//   fn_801200F0   JUTVideo::destroyManager
//   fn_80120640   JUTXfb::clearIndex
//   lbl_802FF340  JUTXfb::sManager
//   fn_801C027C   OSGetCurrentThread
//   fn_801CBA20   VIWaitForRetrace
//   fn_801CC710   VIFlush
//   fn_801CC8B4   VISetBlack
//   fn_801D9EB4   GXSetCurrentGXThread
//   fn_801D9F00   GXGetCurrentGXThread
//   fn_801DAFF4   GXFlush
//   fn_801DB1BC   GXAbortFrame
//   fn_801DB478   GXDrawDone
//   fn_801DB70C   GXSetDrawDoneCallback
//   fn_801BEC7C   OSSetSaveRegion
//   fn_801BEC88   OSGetSaveRegion

// What the other symbols a reset uses are:
//   fn_8004F8C8   reads the data kept across a reset from the save region into lbl_802C0490
//   fn_8004F9D8   writes it back to the save region
//   lbl_802C0490  the data kept across a reset (0x20 bytes)

// Set in the data kept across a reset when the game itself resets the console.
#define NAVI_RESET_DATA_MARK_OFFSET 5
#define NAVI_RESET_DATA_MARK 0xa5

#endif
