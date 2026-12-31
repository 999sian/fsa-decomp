#include "Game/PalActorLayout.h"

#if defined(VERSION_G4SP01)
extern const f32 lbl_8055CCA4;
extern "C" f32 fn_801F4650(void* actor, f32 step) {
    if (PAL_ACTOR_50HZ()) {
        return lbl_8055CCA4 * step;
    }
    return step;
}
#endif
