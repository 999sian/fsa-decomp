#ifdef VERSION_G4SP01
#include <dolphin/types.h>

extern s32 lbl_80557798;
extern s32 lbl_8055779C;

extern "C" void fn_80044750(s32* arg0, s32* arg1)
{
    *arg0 = lbl_80557798;
    *arg1 = lbl_8055779C;
}
#endif
