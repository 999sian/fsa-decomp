#include "types.h"
#include "Navi/musyx_input.h"

extern "C" void macMakeActive(void* self);
// Tells a voice that the sustain pedal went down (`state` isn't 0) or up. A key off that came while the pedal was
// down takes effect now: the voice's macro goes on at its key off trap, or runs on if it was waiting for a key off.
extern "C" void macSetPedalState(u8* self, u32 state)
{
    SYNTH_VOICE* svoice = (SYNTH_VOICE*)self;
    u32 trapped;
    if (state != 0) {
        svoice->cFlags[0] |= (u32)(VOICE_FLAG_PEDAL >> 32);
        return;
    }
    if (svoice->addr != 0) {
        if ((VOICE_FLAGS(svoice) & VOICE_FLAG_PEDAL_KEYOFF) != 0) {
            if (svoice->trapEventAny != 0 && svoice->trapEventAddr[MAC_TRAP_KEYOFF] != 0) {
                svoice->curAddr = svoice->trapEventCurAddr[MAC_TRAP_KEYOFF];
                svoice->addr = svoice->trapEventAddr[MAC_TRAP_KEYOFF];
                svoice->trapEventAddr[MAC_TRAP_KEYOFF] = 0;
                macMakeActive(svoice);
                trapped = 1;
            } else {
                trapped = 0;
            }
            if (!trapped) {
                if ((VOICE_FLAGS(svoice) & VOICE_FLAG_WAIT_KEYOFF) != 0) {
                    macMakeActive(svoice);
                }
            }
        }
    }
    VOICE_FLAGS(svoice) &= ~(VOICE_FLAG_PEDAL | VOICE_FLAG_PEDAL_KEYOFF);
}
