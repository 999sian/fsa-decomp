// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x8015816c-0x80158190 (1 functions). split_file divides it into the game's real files.

#include "types.h"

extern "C" u32 fn_801588FC(u32 id, u32* size);
extern "C" u32 fn_8015816C(u32 id)
{
    return fn_801588FC(id, NULL);
}
