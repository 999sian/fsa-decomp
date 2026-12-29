#include "types.h"

struct NaviVoiceLink {
    u8 prev;
    u8 next;
    u16 state;
};
extern NaviVoiceLink lbl_802E1C00[];
extern u8 lbl_802D4A80[0x211];
// .text 0x8014e5ac-0x8014e8dc (1 functions). split_file divides it into the game's real files.

extern s16 lbl_802FF474;
extern s8 lbl_802FF476;
extern s8 lbl_802FF477;
extern s8 lbl_802FF478;
extern s8 lbl_802FF479;
extern "C" void fn_8014E5AC(void) {
    u32 count = lbl_802D4A80[0x210];
    u32 i;
    for (i = 0; i < count; i++) {
        lbl_802E1C00[0x3b0+i].prev = i-1;
        lbl_802E1C00[0x3b0+i].next = i+1;
        lbl_802E1C00[0x3b0+i].state = 1;
    }
    lbl_802E1C00[0x3b0].prev = 0xff;
    lbl_802E1C00[0x3b0+count-1].next = 0xff;
    lbl_802FF479 = 0;
    lbl_802FF478 = count-1;
    for (i = 0; i < count; i++)
        lbl_802E1C00[0x230+i].state = 0;
    for (i = 0; i < 16; i++)
        for (u32 j = 0; j < 16; j++)
            ((u8*)lbl_802E1C00)[0x9c0+i*16+j] = 0xff;
    lbl_802FF477 = 0;
    lbl_802FF474 = -1;
    lbl_802FF476 = 0;
}
#pragma opt_propagation reset
