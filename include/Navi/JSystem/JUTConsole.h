#ifndef NAVI_JSYSTEM_JUTCONSOLE_H
#define NAVI_JSYSTEM_JUTCONSOLE_H

#include "types.h"

// View of JSystem's text console (JSystem/JUtility/JUTConsole.h) for the Navi
// sources that can't include the JSystem headers yet.

// NaviJUTConsole::output
#define NAVI_JUTCONSOLE_OUTPUT_OSREPORT 1
#define NAVI_JUTCONSOLE_OUTPUT_CONSOLE 2
#define NAVI_JUTCONSOLE_OUTPUT_ALL (NAVI_JUTCONSOLE_OUTPUT_OSREPORT | NAVI_JUTCONSOLE_OUTPUT_CONSOLE)

// Size of the buffer the report and warning functions format into.
#define NAVI_JUTCONSOLE_MESSAGE_SIZE 0x100

// JUTConsole
struct NaviJUTConsole {
    /* 0x00 */ u8 disposer[0x18]; // JKRDisposer
    /* 0x18 */ void* listNode[2]; // JGadget::TLinkListNode
    /* 0x20 */ u32 lineWidth;     // characters per line
    /* 0x24 */ u32 maxLines;
    /* 0x28 */ u8* buf; // each line: attribute, lineWidth characters, NUL
    /* 0x2C */ u8 unk_0x2C[4];
    /* 0x30 */ s32 topLine;   // first line shown
    /* 0x34 */ s32 firstLine; // oldest line kept
    /* 0x38 */ s32 lastLine;  // line being written
    /* 0x3C */ s32 column;    // next character in lastLine
    /* 0x40 */ s32 positionX;
    /* 0x44 */ s32 positionY;
    /* 0x48 */ u32 height; // lines shown
    /* 0x4C */ void* font; // JUTFont
    /* 0x50 */ f32 fontSizeX;
    /* 0x54 */ f32 fontSizeY;
    /* 0x58 */ u32 output; // NAVI_JUTCONSOLE_OUTPUT_*
    /* 0x5C */ u8 unk_0x5C[8];
    /* 0x64 */ s32 tabSize;
    /* 0x68 */ u8 isVisible;
    /* 0x69 */ u8 unk_0x69[3];
}; // size 0x6C

#endif
