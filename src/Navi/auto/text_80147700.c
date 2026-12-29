// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x80147700-0x80147720 (1 functions). split_file divides it into the game's real files.

#include "Navi/musyx_studio.h"

// Connects the output of the studio described by `desc` to `studio`. Returns 0 if that one has no free input.
extern "C" int synthAddStudioInput(u8 studio, SND_STUDIO_INPUT* desc)
{
    return hwAddInput(studio, desc);
}
