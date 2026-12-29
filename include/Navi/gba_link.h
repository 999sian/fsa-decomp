#ifndef NAVI_GBA_LINK_H
#define NAVI_GBA_LINK_H

#include "types.h"

// The link with the Game Boy Advance on one controller port. Its commands go through JUTGba
// (Navi/JSystem/JUTGba.h); each one's callback checks the result and requests the next.
// The names are descriptive, not the game's own.
//
// Making a link: probe the port, reset the GBA, wait until it has sent its game code, read and
// compare that, wait until the GBA is ready to receive, write the game code back, and check that
// the GBA took it. A step that fails goes back to probing.
//
// What the symbols that still have placeholder names are:
//   fn_80013DA0   sets a link up for a port
//   fn_80013C14   JUTGba callback of a probe, calls fn_80013F24
//   fn_80013C38   JUTGba callback of the reset, calls fn_80013FC0
//   fn_80013C5C   JUTGba callback of the wait for the GBA's game code, calls fn_8001404C
//   fn_80013C80   JUTGba callback of the game code's read, calls fn_800140D0
//   fn_80013CA4   JUTGba callback of the wait until the GBA can receive, calls fn_80014160
//   fn_80013CC8   JUTGba callback of the game code's write, calls fn_800141EC
//   fn_80013CEC   JUTGba callback of the last status check, calls fn_80014260
//   fn_80014390   disconnects: forgets the link and picks a new idLink
//   fn_8001533C   changes the state: (link, new state, argument for the state functions)
//   fn_80015408   the state that probes the port
//   lbl_80204EA4, lbl_80204EB0, lbl_80204EBC   that state, one copy for each use
//   lbl_802FB958  the game code, "G4SJ"

// The GBA's JOYSTAT (the SDK's GBA_JSTAT_*)
#define NAVI_GBA_JSTAT_SEND 0x08 // the GBA has sent data that wasn't read yet
#define NAVI_GBA_JSTAT_PSF0 0x10 // general purpose flags, set by the GBA's program
#define NAVI_GBA_JSTAT_PSF1 0x20

// What SIProbe returns for a GBA (the SDK's SI_GBA)
#define NAVI_SI_GBA 0x40000

struct NaviGbaLink;

// A state of the link. It's called with step 0 when it begins and with -1 when it's left.
typedef s32 (NaviGbaLink::*NaviGbaLinkState)(s32);

struct NaviGbaLink {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ u8 linkedOnce; // a link was made since the last disconnection
    /* 0x21 */ u8 unk_0x21[3];
    /* 0x24 */ u32 idChan : 2; // same as chan
    /* 0x24 */ u32 idLink : 15; // random, a new one after each disconnection
    /* 0x24 */ u32 idSession : 15; // random, chosen once
    /* 0x28 */ u32 sendData; // word written to the GBA
    /* 0x2C */ u32 recvData; // word read from the GBA
    /* 0x30 */ u8 unk_0x30[0x20];
    /* 0x50 */ u8 chan; // controller port
    /* 0x51 */ u8 enabled; // the GBA has its program; without it the link does nothing
    /* 0x52 */ u8 started; // the state functions run
    /* 0x53 */ u8 phase;   // set by the states when they begin: 0 probing, 1 waiting, 2 linked;
                           // NAVI_GBA_PHASE_ACTIVE once the player counts as connected
    /* 0x54 */ u8 relinked; // the link was made again without a disconnection in between
    /* 0x55 */ u8 stopped;  // data transfers end: too many errors, or the disc drive needs attention
    /* 0x56 */ u8 transferRetries;
    /* 0x57 */ u8 unk_0x57;
    /* 0x58 */ u8 resetRetries;
    /* 0x59 */ u8 unk_0x59[5];
    /* 0x5E */ u8 probeRetries;
    /* 0x5F */ u8 unk_0x5F;
    /* 0x60 */ u8 unk_0x60[4];
    /* 0x64 */ NaviGbaLinkState state;
    /* 0x70 */ u8 sendState[0xC];    // pointer to member function that prepares sendData
    /* 0x7C */ u8 receiveState[0xC]; // pointer to member function that handles recvData
    /* 0x88 */ s16 stateTimers[4];   // cleared when the state changes
    /* 0x90 */ f32 unk_0x90;         // cleared when the state changes
    /* 0x94 */ u8 unk_0x94[0x14];
    /* 0xA8 */ s8 stateStep; // 0: beginning, -1: being left
    /* 0xA9 */ s8 sendStep;
    /* 0xAA */ s8 receiveStep;
    /* 0xAB */ u8 unk_0xAB;
};

#define NAVI_GBA_PHASE_ACTIVE 3

struct NaviGbaCom;
typedef BOOL (NaviGbaCom::*NaviGbaComStateFunc)(int);

// One player's GBA in the communication system, which has four of them at 0x40. Besides the link's own
// states it has two state functions: one that runs while the link is active, one that sends the GBA its program.
// Their steps are 0 on the first call and -1 on the last one, before another function takes over.
struct NaviGbaCom : NaviGbaLink {
    /* 0xAC */ NaviGbaComStateFunc activeState;
    /* 0xB8 */ NaviGbaComStateFunc bootState;
    /* 0xC4 */ u32 bootFlags;     // 2: a program was sent before
    /* 0xC8 */ s16 bootTimers[4]; // cleared when bootState changes; the first one is the time left to boot
    /* 0xD0 */ s8 activeStep;
    /* 0xD1 */ s8 bootStep;
    /* 0xD2 */ u8 bootStatus;     // 0 waiting, 1 probing, 2 sending the program, 3 sent
}; // size 0xD4

#define NAVI_COM_GBA_NUM 4
#define NAVI_COM_FILE_NUM 12
#define NAVI_COM_COURSE_FILE_FIRST 3 // the files from here on are the course's (/tetora/res/Gba/RULE0/C_<course>/)

// The communication system: the four players' GBAs and the files that are sent to them.
struct NaviCom {
    /* 0x000 */ u8 unk_0x000[0x10];
    /* 0x010 */ void* loadRequests[NAVI_COM_FILE_NUM]; // cleared once the file is loaded
    /* 0x040 */ NaviGbaCom gba[NAVI_COM_GBA_NUM];
    /* 0x390 */ u32 activeMask;                        // bit for each GBA whose link is active
    /* 0x394 */ void* files[NAVI_COM_FILE_NUM];        // the first one is the GBA's program
    /* 0x3C4 */ u32 fileSizes[NAVI_COM_FILE_NUM];
    /* 0x3F4 */ u8 unk_0x3F4[0x10];
};

#endif
