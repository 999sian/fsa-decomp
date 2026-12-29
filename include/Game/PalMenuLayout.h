#ifndef GAME_PAL_MENU_LAYOUT_H
#define GAME_PAL_MENU_LAYOUT_H

#include "Game/PalSceneLayout.h"

enum { MENU_NUMBER_CAPACITY = 10, MENU_NUMBER_BLANK = 0xff, MENU_NUMBER_MAX_LEVEL = 5 };

#if defined(VERSION_G4SP01)
enum { MSG_FONT_OFFSET = MSG_MGR_FONT, LEVEL_TEXT_SIZE = 40, BATTLE_STAGE_TEXT_SIZE = 45 };
#define FORMAT_MENU_TEXT(dst, id, capacity) fn_80372A10((char*)(dst), id, capacity, 0, 0, 0)
#else
enum { MSG_FONT_OFFSET = MSG_MGR_FONT, LEVEL_TEXT_SIZE = 30, BATTLE_STAGE_TEXT_SIZE = 30 };
#define FORMAT_MENU_TEXT(dst, id, capacity) FormatMessageAndMeasure(dst, id, 0, 0, 0)
#endif

enum {
    HUD_HEALTH = SHARED_STATE_OFFSET(0xd8),
    HUD_FORCE_GEMS = SHARED_STATE_OFFSET(0xe8),
    HUD_COUNT_108 = SHARED_STATE_OFFSET(0x108)
};

#endif
