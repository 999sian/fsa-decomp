// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x80157f98-0x80157fb8 (1 functions). split_file divides it into the game's real files.

#include "types.h"

extern "C" void salDeactivateStudio(u32 studio);
// Switches a studio off (DSPstudioinfo::state = 0). Only the low byte of `studio` is used.
extern "C" void hwDeactivateStudio(u32 studio)
{
    salDeactivateStudio(studio);
}
