#include "types.h"
// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x80158b3c-0x80158b68 (1 functions). split_file divides it into the game's real files.

extern u8 lbl_802FF53C;
extern u32 lbl_802FF51C;
extern "C" int fn_80158B3C(void)
{
    u8 m = (lbl_802FF53C + 2) % 4;
    return lbl_802FF51C + m * 0x280;
}
