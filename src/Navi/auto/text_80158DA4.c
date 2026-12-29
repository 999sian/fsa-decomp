#include "dolphin/os.h"
// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x80158da4-0x80158dc4 (1 functions). split_file divides it into the game's real files.

// MusyX: ends an interrupt critical section by unconditionally re-enabling interrupts.
// Returns whether interrupts were enabled before the call.
extern "C" BOOL hwIRQLeaveCritical(void)
{
	return OSEnableInterrupts();
}
