// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x80157fec-0x80158020 (1 functions). split_file divides it into the game's real files.

#include "types.h"

extern "C" int salRemoveStudioInput(int studio, int input);
extern "C" u8 dspStudio[];

extern "C" int hwRemoveInput(u8 studio, u8* input)
{
    return salRemoveStudioInput((int)(dspStudio + studio * 0xbc), (int)input);
}
