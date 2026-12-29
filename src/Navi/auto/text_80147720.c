// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x80147720-0x80147740 (1 functions). split_file divides it into the game's real files.

#include "types.h"
#include "Navi/musyx_studio.h"

extern "C" int hwRemoveInput(u8 studio, SND_STUDIO_INPUT* desc);

// Disconnects an input that synthAddStudioInput connected to the studio. `desc` must be the same pointer.
// Returns 1 on success, 0 if the input isn't there.
extern "C" int synthRemoveStudioInput(u8 studio, SND_STUDIO_INPUT* desc)
{
    return hwRemoveInput(studio, desc);
}
