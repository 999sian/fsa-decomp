#ifndef NAVI_JSYSTEM_JUTGBA_H
#define NAVI_JSYSTEM_JUTGBA_H

#include "types.h"

// JUTGba (JSystem's JUTGba.cpp): one worker thread per controller port talks to the
// Game Boy Advance linked there. A request is sent to the port's thread as a message,
// and a matching "result" function polls for its outcome.
// The field and constant names are descriptive, not JSystem's own.

// What the symbols that still have placeholder names are:
//   lbl_802FF370  the JUTGba manager (NaviJUTGba*)
//   fn_80124B50   the port threads' main loop
//   fn_80124674   request / fn_801246CC result: joy boot
//   fn_80124788   request / fn_801247D0 result: probe, waiting for an answer
//   fn_80124820   request / fn_80124868 result: probe
//   fn_801248B8   request / fn_80124900 result: reset
//   fn_8012495C   request / fn_801249A8 result: read
//   fn_80124A04   request / fn_80124A50 result: write
//   fn_80124AAC   request / fn_80124AF4 result: get status
//   fn_801BDE1C   OSSendMessage
//   fn_801C5B30   SIProbe
//   fn_8013EF14   GBAGetStatus
//   fn_8013F008   GBAReset
//   fn_8013F0A8   GBAGetProcessStatus
//   fn_801400E0   GBAJoyBoot
//   fn_801401F4   GBARead
//   fn_8014034C   GBAWrite

// Messages to a port's thread
enum NaviJUTGbaCommand {
    NAVI_JUTGBA_CMD_JOYBOOT = 1,    // GBAJoyBoot
    NAVI_JUTGBA_CMD_PROBE_WAIT = 2, // SIProbe, retried for a second while nothing answers
    NAVI_JUTGBA_CMD_PROBE = 3,      // SIProbe
    NAVI_JUTGBA_CMD_RESET = 4,      // GBAReset
    NAVI_JUTGBA_CMD_READ = 5,       // GBARead
    NAVI_JUTGBA_CMD_WRITE = 6,      // GBAWrite
    NAVI_JUTGBA_CMD_GET_STATUS = 7, // GBAGetStatus
    NAVI_JUTGBA_CMD_QUIT = 8        // ends the thread
};

// What the result functions return when they have no GBA_* code to give
#define NAVI_JUTGBA_WRONG_COMMAND -1 // the port's current command is a different one
#define NAVI_JUTGBA_BUSY -2          // the command hasn't finished

// GBA_* return codes of the Dolphin SDK (dolphin/gba)
#define NAVI_GBA_READY 0
#define NAVI_GBA_NOT_READY 1
#define NAVI_GBA_JOYBOOT_UNKNOWN_STATE 3

// A joy boot's progress, when it isn't a percentage
#define NAVI_JUTGBA_PROGRESS_NOT_READY 0xFF

struct NaviJUTGbaPort {
    /* 0x00 */ u8 commandQueue[0x20]; // OSMessageQueue
    /* 0x20 */ u32 commandBuffer;     // the queue's only message
    /* 0x24 */ u32 command;           // NaviJUTGbaCommand being run
    /* 0x28 */ s32 chan;
    /* 0x2C */ u32 program; // GBA program to boot
    /* 0x30 */ u32 programLength;
    /* 0x34 */ u32 paletteColor; // of the logo shown while booting
    /* 0x38 */ u32 paletteSpeed;
    /* 0x3C */ u8 done;
    /* 0x40 */ s32 result; // GBA_* code, or SIProbe's
    /* 0x44 */ u8 status;  // the GBA's JOYSTAT
    /* 0x48 */ u32 data;   // buffer to read into or write from
    /* 0x4C */ u32 callback; // void (*)(NaviJUTGbaPort* port, void* callbackArg), run when done
    /* 0x50 */ u32 callbackArg;
    /* 0x54 */ u8 threadBusy;
    /* 0x58 */ s32 unk_0x58; // nonzero: the thread drops its command
}; // size 0x5C

// The command a port's thread is running, on the stack of its main loop
struct NaviJUTGbaRequest {
    /* 0x00 */ NaviJUTGbaPort* port;
    /* 0x04 */ u32 unk_0x04;
    /* 0x08 */ s64 startTime;    // OSTime
    /* 0x10 */ u32 command;      // NaviJUTGbaCommand
    /* 0x14 */ u32 retryCommand; // command to run again, 0 when it's finished
    /* 0x18 */ u32 retryDelay;   // ticks to sleep before that
    /* 0x1C */ s32 received;     // whether a command was already waiting
}; // size 0x20

struct NaviJUTGba {
    /* 0x0000 */ u8 unk_0x0000[0x4C60];
    /* 0x4C60 */ NaviJUTGbaPort ports[4];
};

#endif
