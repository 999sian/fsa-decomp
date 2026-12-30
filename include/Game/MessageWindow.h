#ifndef GAME_MESSAGE_WINDOW_H
#define GAME_MESSAGE_WINDOW_H

struct MessageWindowPrefix {
    unsigned char unk_00[0x24];
    unsigned char state;
};

enum MessageWindowState {
    MESSAGE_WINDOW_IDLE = 0,
    MESSAGE_WINDOW_COMPANION = 9,
    MESSAGE_WINDOW_START = 1,
    MESSAGE_WINDOW_WAITING = 5,
    MESSAGE_WINDOW_START_POSITIONED = 6,
    MESSAGE_WINDOW_WAITING_POSITIONED = 8,
};

enum PositionedMessageFlags {
    POSITIONED_MESSAGE_IMMEDIATE_MASK = 0x11F,
    POSITIONED_MESSAGE_SILENT = 0x40,
    POSITIONED_MESSAGE_FLAG_200 = 0x200,
    POSITIONED_MESSAGE_FLAG_400 = 0x400,
    POSITIONED_MESSAGE_WINDOW_FLAG_2000 = 0x2000,
    POSITIONED_MESSAGE_REQUEST_FLAG_4000 = 0x4000,
};

enum GbaMessageRequestFlags {
    GBA_MESSAGE_IMMEDIATE_MASK = 0x91F,
    GBA_MESSAGE_REQUEST_FLAG_2 = 0x2,            // opens without holding the players in place
    GBA_MESSAGE_REQUEST_PLAYERS_FREE = 0x4,      // the same, remembered as GBA_MESSAGE_WINDOW_PLAYERS_FREE
    GBA_MESSAGE_REQUEST_FLAG_8 = 0x8,
    GBA_MESSAGE_REQUEST_FLAG_10 = 0x10,
    GBA_MESSAGE_REQUEST_KEEP_HOLD = 0x80,        // closing the message does not let the players go
    GBA_MESSAGE_REQUEST_FLAG_100 = 0x100,        // the other players may press A for it too
    GBA_MESSAGE_REQUEST_NO_ACTOR = 0x1000,       // nobody in the game world is being talked to
    TALK_MESSAGE_IMMEDIATE_MASK = 0x19F,         // any of these opens a talk message without an A press
};

enum GbaMessageWindowFlags {
    GBA_MESSAGE_WINDOW_DEFAULT = 0x1,
    GBA_MESSAGE_WINDOW_KEEP_HOLD = 0x4,
    GBA_MESSAGE_WINDOW_PLAYERS_FREE = 0x8,
    GBA_MESSAGE_WINDOW_FLAG_10 = 0x10,
    GBA_MESSAGE_WINDOW_FLAG_20 = 0x20,
    GBA_MESSAGE_WINDOW_FLAG_80 = 0x80,           // from GBA_MESSAGE_REQUEST_FLAG_2
    GBA_MESSAGE_WINDOW_FLAG_100 = 0x100,
    GBA_MESSAGE_WINDOW_NO_ACTOR = 0x800,
};

#endif
