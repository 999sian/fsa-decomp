// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x8015814c-0x8015816c (1 functions). split_file divides it into the game's real files.

#include "types.h"

extern "C" int aramAllocateStreamBuffer(u32 size);
// Reserves a stream buffer of `size` bytes (rounded up to 32) in ARAM. Returns its handle, 0xFF if there is no
// room. Part of MusyX, the sound library.
extern "C" int hwInitStream(u32 size)
{
    return aramAllocateStreamBuffer(size);
}
