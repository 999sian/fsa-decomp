// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x8015816c-0x80158190 (1 functions). split_file divides it into the game's real files.

#include "types.h"

extern "C" u32 aramGetStreamBufferAddress(u32 id, u32* size);
// Returns the ARAM address of a stream buffer, from the handle aramAllocateStreamBuffer gave for it.
// Part of MusyX, the sound library.
extern "C" u32 hwGetStreamPlayBuffer(u32 streamHandle)
{
    return aramGetStreamBufferAddress(streamHandle, NULL);
}
