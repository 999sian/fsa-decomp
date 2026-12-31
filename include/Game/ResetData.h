#ifndef GAME_RESET_DATA_H
#define GAME_RESET_DATA_H

#include "types.h"
#include "Game/RegionalOffsets.h"

enum {
    RESET_DATA_SIZE = 32,
    RESET_DATA_ADDRESS = 0x80700000,
    RESET_DATA_OFFSET = SHARED_STATE_OFFSET(0x216),
    RESET_DONE_OFFSET = SHARED_STATE_OFFSET(0x21f),
    RESET_REQUESTED_OFFSET = SHARED_STATE_OFFSET(0x221),
    RESET_NO_CHANNEL = -1,
    RESET_ALL_PADS = 0xF0000000
};

struct ResetByte {
    u8 mValue;
    ResetByte& operator=(const ResetByte& other) {
        mValue = other.mValue;
        return *this;
    }
};

// What is kept at 0x80700000 over a reset.
struct ResetData {
    ResetByte mBytes[RESET_DATA_SIZE];
};

struct ResetGameInfo {
    u8 m000[RESET_DATA_OFFSET];
    ResetData mResetData;

    ResetByte& getResetByte(int i) { return mResetData.mBytes[i]; }
};

#endif
