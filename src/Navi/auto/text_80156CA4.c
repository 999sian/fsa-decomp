#include "Navi/musyx_input.h"

extern CTRL_DEST inpAuxA[][4];
extern u32 inpAuxADirtyMasks[4];

// Returns the value of one of the four inputs of a studio's auxiliary bus A effect. It's worked out again
// only when one of the MIDI controllers that feed it has changed on this channel.
u16 inpGetAuxA(u8 studio, u8 input, u8 midiChannel, u8 midiSet)
{
    return getAuxInput(inpAuxA, inpAuxADirtyMasks, studio, input, midiChannel, midiSet);
}
