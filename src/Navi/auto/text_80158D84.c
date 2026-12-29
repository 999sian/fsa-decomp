#include "dolphin/os.h"
// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x80158d84-0x80158da4 (1 functions). split_file divides it into the game's real files.

// Turns interrupts off until hwIRQLeaveCritical. Unlike fn_80158D4C it doesn't count nested calls: the first
// hwIRQLeaveCritical turns them on again. Returns whether they were on. Part of MusyX, the sound library.
extern "C" BOOL hwIRQEnterCritical(void) {
    return OSDisableInterrupts();
}
