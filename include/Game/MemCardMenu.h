#ifndef GAME_MEM_CARD_MENU_H
#define GAME_MEM_CARD_MENU_H

#include "types.h"

enum {
#if defined(VERSION_G4SJ01)
    MC_MENU_SIZE = 0x2160,
    MC_ENTRIES_OFFSET = 0x1a0,
#else
    MC_MENU_SIZE = 0x2180,
    MC_ENTRIES_OFFSET = 0x1c0,
#endif
    MC_STATE_OFFSET = MC_MENU_SIZE - 0x14,
    MC_SLOT_PANE_COUNT = 8,
    MC_PAD_LEFT = 1,
    MC_PAD_RIGHT = 2,
    MC_PAD_A = 0x100,
    MC_SOUND_MOVE = 0x26,
    MC_SOUND_ACCEPT = 0xB,
    MC_SOUND_CANCEL = 0xC,
    MC_STATE_EXIT_ANIMATION = 4,
    MC_EXIT_CANCEL = 0x19,
    MC_EXIT_ACCEPT = 0x1A,
    MC_MESSAGE_YES = 0x11E,
    MC_MESSAGE_NO = 0x11F
};

struct MemCardEntranceTiming {
    s16 fadeStart;
    s16 fadeDuration;
    s16 slideStart;
    s16 slideDuration;
    s16 entryStart;
    s16 entryDuration;
    s16 pairStart;
    s16 pairDuration;
    s16 pairStagger;
    s16 unk_DA;
    s16 unk_DC;
    s16 frameStart;
    s16 frameDuration;
    s16 settleDuration;
};

struct SaveTextLayout {
    f32 x[2];
    f32 y[2];
    f32 width[2];
    f32 unk_70[2];
};

#endif
