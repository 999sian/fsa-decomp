#ifndef NAVI_MUSYX_STUDIO_H
#define NAVI_MUSYX_STUDIO_H

#include "types.h"

// MusyX's studios: each mixes voices and other studios' outputs, with two auxiliary effect buses (A and B).
// Struct and member names are MusyX's where the code shows what they are.

#define SAL_MAX_STUDIO_INPUTS 7

// What the game passes to connect one studio's output to another studio.
typedef struct SND_STUDIO_INPUT {
    /* 0x0 */ u8 vol;
    /* 0x1 */ u8 volA; // to auxiliary bus A
    /* 0x2 */ u8 volB; // to auxiliary bus B
    /* 0x3 */ u8 srcStudio;
} SND_STUDIO_INPUT;

// A connected input; the volumes are widened to 16 bits.
typedef struct DSPinput {
    /* 0x0 */ u8 studio;
    /* 0x2 */ u16 vol;
    /* 0x4 */ u16 volA;
    /* 0x6 */ u16 volB;
    /* 0x8 */ SND_STUDIO_INPUT* desc; // identifies the input when it's removed
} DSPinput; // size 0xC

typedef struct DSPstudioinfo {
    /* 0x00 */ u8 unk_0x00[0x48];
    /* 0x48 */ void* voiceRoot; // list of the voices playing in the studio
    /* 0x4C */ void* unk_0x4C;
    /* 0x50 */ u8 state; // 0 when the studio is off
    /* 0x51 */ u8 isMaster; // mixed into the final output
    /* 0x52 */ u8 numInputs;
    /* 0x54 */ u32 type; // SND_STUDIO_TYPE
    /* 0x58 */ DSPinput in[SAL_MAX_STUDIO_INPUTS];
    /* 0xAC */ void* auxAHandler;
    /* 0xB0 */ void* auxBHandler;
    /* 0xB4 */ void* auxAUser; // passed to auxAHandler
    /* 0xB8 */ void* auxBUser; // passed to auxBHandler
} DSPstudioinfo; // size 0xBC

extern "C" DSPstudioinfo dspStudio[];

// Clears the studio's buffers, voices, inputs and auxiliary handlers, and turns it on.
extern "C" void salActivateStudio(u8 studio, u32 isMaster, u32 type);

// Both return 1 on success, 0 when there is no room for the input or it isn't there.
extern "C" int salAddStudioInput(DSPstudioinfo* studio, SND_STUDIO_INPUT* desc);
extern "C" int salRemoveStudioInput(DSPstudioinfo* studio, SND_STUDIO_INPUT* desc);
extern "C" int hwAddInput(u8 studio, SND_STUDIO_INPUT* desc);

#endif
