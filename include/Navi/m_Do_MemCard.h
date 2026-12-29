#ifndef NAVI_M_DO_MEMCARD_H
#define NAVI_M_DO_MEMCARD_H

#include "types.h"
#include "dolphin/os/OSMutex.h"

// The memory card thread (The Wind Waker's m_Do/m_Do_MemCard.h).

// The Wind Waker's and the SDK's names for the symbols that still have placeholder names:
//   fn_80015D8C   mDoMemCd_Ctrl_c::ThdInit
//   fn_80015E2C   mDoMemCd_Ctrl_c::main
//   fn_800168D0   mDoMemCd_main
//   lbl_802A3560  MemCardStack
//   lbl_802A4560  MemCardThread
//   fn_801BE368   OSInitMutex
//   fn_801BE670   OSInitCond
//   fn_801C027C   OSGetCurrentThread
//   fn_801C0884   OSCreateThread
//   fn_801C0EEC   OSResumeThread
//   fn_801C1594   OSGetThreadPriority
//   fn_801D2BDC   CARDInit
//   fn_801D7F2C   CARDGetStatus
//   fn_801D81B4   CARDSetStatus

#define NAVI_MEMCARD_DATA_SIZE 0x1FA4
#define NAVI_MEMCARD_STACK_SIZE 0x1000
#define NAVI_MEMCARD_FILE_SIZE 0x6000 // of the save file: its header and two copies of the data

// Where the save file's header keeps what the console's memory card screen shows.
#define NAVI_MEMCARD_BANNER_OFFSET 0x0000 // C8 banner and its palette, then the icon's
#define NAVI_MEMCARD_ICON_OFFSET 0x0E00
#define NAVI_MEMCARD_COMMENT_OFFSET 0x1C00 // the game's title, then a line about the file

// What the memory card thread is asked to do next.
enum NaviMemCardCommand {
    NAVI_MEMCARD_COMMAND_NONE,
    NAVI_MEMCARD_COMMAND_RESTORE, // read the save file
    NAVI_MEMCARD_COMMAND_STORE, // write the save file
    NAVI_MEMCARD_COMMAND_FORMAT,
    NAVI_MEMCARD_COMMAND_ATTACH, // mount and check the card
    NAVI_MEMCARD_COMMAND_DETACH // unmount it
};

// What the memory card thread found, or the last command it finished.
enum NaviMemCardState {
    NAVI_MEMCARD_STATE_NO_CARD,
    NAVI_MEMCARD_STATE_READY, // the card has a save file
    NAVI_MEMCARD_STATE_NO_FILE,
    NAVI_MEMCARD_STATE_RESTORED,
    NAVI_MEMCARD_STATE_STORED,
    NAVI_MEMCARD_STATE_FORMATTED,
    NAVI_MEMCARD_STATE_WRONG_ENCODING, // formatted for another region
    NAVI_MEMCARD_STATE_BROKEN, // CARDCheck failed
    NAVI_MEMCARD_STATE_NO_SPACE, // too few free blocks
    NAVI_MEMCARD_STATE_NO_ENTRY, // too many files
    NAVI_MEMCARD_STATE_WRONG_DEVICE, // not a memory card
    NAVI_MEMCARD_STATE_WRONG_SECTOR_SIZE,
    NAVI_MEMCARD_STATE_IO_ERROR,
    NAVI_MEMCARD_STATE_UNK_13
};

// The same, as the manager reports it to the game.
enum NaviMemCardStatus {
    NAVI_MEMCARD_STATUS_NO_CARD = 0,
    NAVI_MEMCARD_STATUS_NO_FILE = 1,
    NAVI_MEMCARD_STATUS_READY = 2,
    NAVI_MEMCARD_STATUS_RESTORED = 3,
    NAVI_MEMCARD_STATUS_STORED = 4,
    NAVI_MEMCARD_STATUS_FORMATTED = 5,
    NAVI_MEMCARD_STATUS_BROKEN = 6,
    NAVI_MEMCARD_STATUS_WRONG_ENCODING = 7,
    NAVI_MEMCARD_STATUS_IO_ERROR = 8,
    NAVI_MEMCARD_STATUS_WRONG_DEVICE = 9,
    NAVI_MEMCARD_STATUS_WRONG_SECTOR_SIZE = 10,
    NAVI_MEMCARD_STATUS_NO_SPACE = 11,
    NAVI_MEMCARD_STATUS_NO_ENTRY = 12,
    NAVI_MEMCARD_STATUS_BUSY = 14 // the memory card thread is at work
};

// Result of asking whether a command is finished.
enum NaviMemCardSync {
    NAVI_MEMCARD_SYNC_WAIT,
    NAVI_MEMCARD_SYNC_DONE,
    NAVI_MEMCARD_SYNC_ERROR
};

// What has happened to the card in the slot.
enum NaviMemCardProbe {
    NAVI_MEMCARD_PROBE_INSERTED = 0,
    NAVI_MEMCARD_PROBE_REMOVED = 1,
    NAVI_MEMCARD_PROBE_NONE = 2,
    NAVI_MEMCARD_PROBE_RESET = 3 // the console is being reset
};

// Whether a mounted card without a save file has room for one.
enum NaviMemCardSpace {
    NAVI_MEMCARD_SPACE_OK,
    NAVI_MEMCARD_SPACE_NO_SPACE, // too few free blocks
    NAVI_MEMCARD_SPACE_NO_ENTRY, // too many files
    NAVI_MEMCARD_SPACE_ERROR // the state is already set from the CARD error
};

#define NAVI_MEMCARD_SECTOR_SIZE 0x2000

// The memory card manager: a thread of its own runs the commands the game leaves here.
struct mDoMemCd_Ctrl_c {
    /* 0x0000 */ u8 data[NAVI_MEMCARD_DATA_SIZE]; // contents of the save file
    /* 0x1FA4 */ u8 cardSlot;
    /* 0x1FA5 */ u8 unk_0x1FA5;
    /* 0x1FA6 */ u8 probeStat; // NaviMemCardProbe; screens set it back to NONE once they have seen it
    /* 0x1FA8 */ s32 command; // NaviMemCardCommand
    /* 0x1FAC */ s32 state; // NaviMemCardState
    /* 0x1FB0 */ OSMutex mutex; // guards all of this
    /* 0x1FC8 */ OSCond cond; // wakes the thread up for a command
    /* 0x1FD0 */ s32 cardSerialNo[2]; // CARDGetSerialNo's, of the card the save file was read from
};

#endif
