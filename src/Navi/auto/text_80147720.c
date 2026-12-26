// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x80147720-0x80147740 (1 functions). split_file divides it into the game's real files.

#include "types.h"

extern "C" int fn_80157FEC(u8 studio, u8* input);

extern "C" int fn_80147720(u8 studio, u8* input)
{
    return fn_80157FEC(studio, input);
}
