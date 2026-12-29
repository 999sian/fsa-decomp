#include "types.h"
// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x80155f70-0x8015627c (3 functions). split_file divides it into the game's real files.

typedef struct InpGlobal {
    u8 dirty[8][16];
    u8 fxDirty[64];
    u8 midiCtrl[8][16][0x86];
    u8 fxMidiCtrl[64][0x86];
} InpGlobal;

extern unsigned char lbl_802EB850[];
extern unsigned char lbl_802EB7D0[];
extern u8 lbl_802E5090[];
#pragma scheduling 603
#pragma peephole off
extern "C" u16 fn_80155F70(u32 ctrl, u8 channel, u8 set) {
    InpGlobal* g = (InpGlobal*)lbl_802E5090;
    if (channel != 0xff) {
        if (set != 0xff) {
            if ((u8)ctrl < 0x40) {
                return (g->midiCtrl[set][channel][(u8)ctrl & 0x1f] << 7) |
                       g->midiCtrl[set][channel][((u8)ctrl & 0x1f) + 0x20];
            } else if ((u8)ctrl < 0x46) {
                return g->midiCtrl[set][channel][(u8)ctrl] < 0x40 ? 0 : 0x3fff;
            } else if ((u8)ctrl >= 0x60 && (u8)ctrl < 0x66) {
                return 0;
            } else if ((u8)(ctrl - 0x80) <= 1) {
                return (g->midiCtrl[set][channel][ctrl & 0xfe] << 7) |
                       g->midiCtrl[set][channel][(ctrl & 0xfe) + 1];
            } else if ((u8)(ctrl - 0x84) <= 1) {
                return (g->midiCtrl[set][channel][ctrl & 0xfe] << 7) |
                       g->midiCtrl[set][channel][(ctrl & 0xfe) + 1];
            } else {
                return (g->midiCtrl[set][channel][(u8)ctrl] << 7) & 0xff80;
            }
        } else {
            if ((u8)ctrl < 0x40) {
                u32 c = (u8)ctrl & 0x1f;
                u32 o = channel * 0x86;
                return (g->fxMidiCtrl[0][o + c] << 7) | g->fxMidiCtrl[0][o + c + 0x20];
            } else if ((u8)ctrl < 0x46) {
                return g->fxMidiCtrl[channel][(u8)ctrl] < 0x40 ? 0 : 0x3fff;
            } else if ((u8)ctrl >= 0x60 && (u8)ctrl < 0x66) {
                return 0;
            } else if ((u8)(ctrl - 0x80) <= 1) {
                return (g->fxMidiCtrl[channel][ctrl & 0xfe] << 7) |
                       g->fxMidiCtrl[channel][(ctrl & 0xfe) + 1];
            } else if ((u8)(ctrl - 0x84) <= 1) {
                return (g->fxMidiCtrl[channel][ctrl & 0xfe] << 7) |
                       g->fxMidiCtrl[channel][(ctrl & 0xfe) + 1];
            } else {
                return (g->fxMidiCtrl[channel][(u8)ctrl] << 7) & 0xff80;
            }
        }
    }
    return 0;
}
#pragma peephole reset
#pragma scheduling reset
extern "C" unsigned char* fn_801561FC(unsigned int param_1, unsigned int param_2)
{
    unsigned char b = param_2;
    return (b != 0xff) ? lbl_802EB7D0 + (b << 4) + (unsigned char)param_1 : lbl_802EB850 + (unsigned char)param_1;
}

extern "C" void fn_80156238(unsigned char param_1, unsigned char param_2)
{
    unsigned char* p;
    if (param_2 != 0xff) {
        p = lbl_802EB7D0 + (param_2 << 4) + param_1;
    } else {
        p = lbl_802EB850 + param_1;
    }
    *p = 2;
}

