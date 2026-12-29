// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x8014cf34-0x8014d028 (1 functions). split_file divides it into the game's real files.
#include "types.h"
#include "Navi/musyx_input.h"

extern "C" void macMakeActive(void* self);

// Tells a voice that its key was released. The voice's macro goes on at its key off trap, or runs on if it was waiting
// for a key off. While the sustain pedal is down this is held back until macSetPedalState releases it.
extern "C" void macSetExternalKeyoff(u8* self)
{
    SYNTH_VOICE* svoice = (SYNTH_VOICE*)self;
    u32 trapped;
    VOICE_FLAGS(svoice) |= VOICE_FLAG_KEYOFF;
    if (svoice->addr != 0) {
        if ((VOICE_FLAGS(svoice) & VOICE_FLAG_PEDAL) == 0) {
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
        } else {
            VOICE_FLAGS(svoice) |= VOICE_FLAG_PEDAL_KEYOFF;
        }
    }
}
