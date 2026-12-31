#ifndef GAME_REGIONAL_OFFSETS_H
#define GAME_REGIONAL_OFFSETS_H

// Byte offsets for partial views of the game context (gGameContext),
// shared state (gGameSharedState), and sound manager (gSoundMgr).
// Some actor libraries use the numeric VERSION switch exclusively.
#if defined(VERSION_G4SP01) || (defined(VERSION) && VERSION == 2)
enum { GAME_UI_ARCHIVE = 0xa8, GAME_RNG_SEED = 0xb8, GAME_FLAG_FE = 0x102 };
#define GAME_CONTEXT_OFFSET(offset) ((offset) + 4)
// Shared state has an extra word before the archives and another byte
// before the end-of-stage flags. The prefix at +0x04 is unchanged.
#define SHARED_STATE_OFFSET(offset) ((offset) + 4)
#define SHARED_FLAG_OFFSET(offset) ((offset) + 5)
#else
enum { GAME_UI_ARCHIVE = 0xa4, GAME_RNG_SEED = 0xb4, GAME_FLAG_FE = 0xfe };
#define GAME_CONTEXT_OFFSET(offset) (offset)
#define SHARED_STATE_OFFSET(offset) (offset)
#define SHARED_FLAG_OFFSET(offset) (offset)
#endif

enum {
    SHARED_VIDEO_MODE = SHARED_FLAG_OFFSET(0x238),
    SHARED_STAGE = SHARED_STATE_OFFSET(0x118),
    SHARED_STAGE_PART = SHARED_STATE_OFFSET(0x11c),
    SHARED_SCENE_ARCHIVE = SHARED_STATE_OFFSET(0x10),
    SHARED_EFFECT_ARCHIVE = SHARED_STATE_OFFSET(0x14)
};

#if defined(VERSION_G4SJ01)
#define SOUND_OFFSET(offset) ((offset) - 4)
enum { BOOT_SCREEN_STATE = 0x74, STAFF_ROLL_SIZE = 0x10 };
#else
#define SOUND_OFFSET(offset) (offset)
enum { BOOT_SCREEN_STATE = 0x78, STAFF_ROLL_SIZE = 0x18 };
#endif

enum {
    STAFF_ROLL_DRAW_REQUEST = STAFF_ROLL_SIZE - 4,
    SOUND_CURRENT_BGM = SOUND_OFFSET(0x58),
    SOUND_MODE = SOUND_OFFSET(0x60)
};

#endif
