#include "Navi/musyx_input.h"

extern CTRL_DEST lbl_802D53A4[][4];
extern u32 lbl_80294EC0[4];

u16 fn_80156D60(u8 studio, u8 input, u8 channel, u8 set)
{
    return getAuxInput(lbl_802D53A4, lbl_80294EC0, studio, input, channel, set);
}
