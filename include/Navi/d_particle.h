#ifndef NAVI_D_PARTICLE_H
#define NAVI_D_PARTICLE_H

#include "types.h"

#define NAVI_PA_ALPHA_OPAQUE 0xFF

extern void* g_dPa_control; // the particle manager, null while there is none

// dPa_control_c::set: creates an emitter for the particle `userId` at `pos` and returns it (0 on failure).
// Pointers that are 0 keep the particle's own values.
extern "C" int dPa_control_set(void* control, s32 groupId, s32 userId, void* pos, void* angle, void* scale, s32 alpha,
                               s32 callback, s32 primColor, s32 envColor, s32 scale2D);

#endif
