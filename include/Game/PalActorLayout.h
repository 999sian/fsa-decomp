#ifndef GAME_PAL_ACTOR_LAYOUT_H
#define GAME_PAL_ACTOR_LAYOUT_H

#include "types.h"

#if defined(VERSION_G4SP01)
// At 50 Hz the renderer advances particles an extra tick every fifth frame.
enum { GRAPHICS_EXTRA_PARTICLE_TICK = 0x3a, GRAPHICS_FRAME_COUNTER = 0x3b };
extern "C" s32 fn_801365A8(void);
extern "C" u32 OSGetEuRgb60Mode(void);
extern "C" s32 fn_801F46A8(void* actor, s32 frames);
extern "C" f32 fn_801F4650(void* actor, f32 step);
#define PAL_ACTOR_50HZ() (fn_801365A8() == 1 && OSGetEuRgb60Mode() != 1)
// MWCC stops inlining even identity wrappers in the large formation update.
#define actorFrames(actor, frames) fn_801F46A8((actor), (frames))
#define actorStep(actor, step) fn_801F4650((actor), (step))
#else
#define actorFrames(actor, frames) (frames)
#define actorStep(actor, step) (step)
#endif

#endif
