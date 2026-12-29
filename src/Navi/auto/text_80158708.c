// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x80158708-0x80158728 (1 functions). split_file divides it into the game's real files.

#include "types.h"

extern "C" u32 fn_801CF6FC(void);
// Returns the ARAM address of MusyX's block of silence, which is at the start of the user area
// (fn_801CF6FC is the SDK's ARGetBaseAddress).
extern "C" u32 aramGetZeroBuffer(void) {
    return fn_801CF6FC();
}
