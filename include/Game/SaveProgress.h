#ifndef GAME_SAVE_PROGRESS_H
#define GAME_SAVE_PROGRESS_H

enum { SAVE_LAST_WORLD = 7 };

// Bit indices within each world's four bits in the save slot.
enum WorldClearBit {
    WORLD_CLEAR_FIRST = 0,
    WORLD_CLEAR_MIDDLE = 1,
    WORLD_CLEAR_LAST_WORLD_MIDDLE = 2,
    WORLD_CLEAR_FINAL = 3,
};

#endif
