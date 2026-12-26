#include "dolphin/os.h"
// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x80158d84-0x80158da4 (1 functions). split_file divides it into the game's real files.

extern "C" BOOL fn_80158D84(void) {
    return OSDisableInterrupts();
}
