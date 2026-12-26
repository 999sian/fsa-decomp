// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x80157fec-0x80158020 (1 functions). split_file divides it into the game's real files.

#include "types.h"

extern "C" int fn_80153568(int studio, int input);
extern "C" u8 lbl_802E3B10[];

extern "C" int fn_80157FEC(u8 studio, u8* input)
{
    return fn_80153568((int)(lbl_802E3B10 + studio * 0xbc), (int)input);
}
