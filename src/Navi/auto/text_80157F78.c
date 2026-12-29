// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x80157f78-0x80157f98 (1 functions). split_file divides it into the game's real files.

#include "Navi/musyx_studio.h"

// Resets `studio` and turns it on. `type` is a SND_STUDIO_TYPE.
extern "C" void hwActivateStudio(u8 studio, u32 isMaster, u32 type)
{
    salActivateStudio(studio, isMaster, type);
}
