#ifndef GAME_STAGE_MENU_SETTINGS_H
#define GAME_STAGE_MENU_SETTINGS_H

#include "types.h"

/* The part of the menu settings that times how the stage select's map lets go of a finished world:
 * the stage marker flies up out of the picture, then the four players rise and fade out after it.
 * Starts are values of the marker's timer, lengths are in frames. */
struct WorldDepartSettings {
    s16 holdMarker;          // 0x0, 1: the marker's timer is kept below 6, so nothing ever leaves
    s16 markerX;             // 0x2
    s16 markerY;             // 0x4
    s16 markerRiseStart;     // 0x6
    s16 markerRiseFrames;    // 0x8
    s16 playersRiseStart;    // 0xa
    s16 playersRiseFrames;   // 0xc
    s16 arrivalWaitFrames;   // 0xe, how long the marker hovers once it has arrived at a new world
    s16 repeat;              // 0x10, 1: start over instead of going back to the list of worlds
    s16 playersFadeStart;    // 0x12
    s16 playersFadeFrames;   // 0x14
};

enum { MENU_SETTINGS_WORLD_DEPART = 0x2bc };

#endif
