// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x80157fb8-0x80157fec (1 functions). split_file divides it into the game's real files.

#include "types.h"

extern "C" int fn_801534C0(int studio, u8* input);
extern "C" u8 lbl_802E3B10[];

extern "C" int fn_80157FB8(u8 studio, u8* input)
{
    return fn_801534C0((int)(lbl_802E3B10 + studio * 0xbc), input);
}
