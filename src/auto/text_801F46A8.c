#include "Game/PalActorLayout.h"

extern "C" s32 fn_801F46A8(void* actor, s32 frames)
{
#if defined(VERSION_G4SP01)
    if (PAL_ACTOR_50HZ()) {
        return frames * 5 / 6;
    }
#endif
    return frames;
}
