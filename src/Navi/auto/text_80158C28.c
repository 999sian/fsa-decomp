#include "types.h"
#include <dolphin/dsp.h>
// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x80158c28-0x80158c9c (1 functions). split_file divides it into the game's real files.

extern "C" u32 fn_80158C9C(void);
extern "C" void fn_80150958(void* p, u32 v);
extern "C" void PPCSync(void);
extern u32 lbl_802FF4A8;
extern u32 lbl_802FF520;
extern u16 lbl_802FF4A4;
extern "C" void fn_80158C28(void* param_1) {
    u32 v;
    fn_80150958(param_1, fn_80158C9C());
    v = lbl_802FF4A8;
    lbl_802FF520 = 0;
    PPCSync();
    DSPSendMailToDSP(lbl_802FF4A4 | 0xbabe0000);
    while (DSPCheckMailToDSP() != 0) {}
    DSPSendMailToDSP(v);
    while (DSPCheckMailToDSP() != 0) {}
}
