// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x8015765c-0x801576a8 (5 functions). split_file divides it into the game's real files.

#include "Navi/musyx_hardware.h"

extern u8 lbl_802FF4E8;
extern void* lbl_802FF4C0;
void fn_8015765C(u8 param_1) {
    lbl_802FF4E8 = param_1;
}

u8 fn_80157664(void) {
    return lbl_802FF4E8;
}

int fn_8015766C(int i) {
    return lbl_802FF4BC[i].active != 0;
}

void fn_8015768C(void* p) {
    lbl_802FF4C0 = p;
}

void fn_80157694(int i, int v) {
    lbl_802FF4BC[i].priority = v;
}

