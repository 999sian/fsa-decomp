#ifndef GAME_BLZ2_H
#define GAME_BLZ2_H

enum Blz2State {
    BLZ2_WAITING = 0,
    BLZ2_ACTIVE = 2,
};

enum { BLZ2_MAX_CELLS = 16, BLZ2_CELL_SIZE = 16 };

struct Blz2Grid {
    s32 state;
    s32 columns;
    s32 rows;
    s32 mode;
    s32 waitForTrigger;
    s32 timer;
    s32 roomSwitch;
};

enum Blz2Offset {
    BLZ2_ROOM = 4,
    BLZ2_POSITION = 0xc,
    BLZ2_POSITION_Y = 0x10,
    BLZ2_HIT_BOX = 0x60,
    BLZ2_BOX_80 = 0x80,
    BLZ2_SPAWN_PARAM = 0x90,
    BLZ2_STATUS = 0x94,
    BLZ2_HIT_TYPE = 0x114,
    BLZ2_GRID = 0x2f0,
};

#endif
