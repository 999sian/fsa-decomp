#ifndef GAME_MESSAGE_POP_H
#define GAME_MESSAGE_POP_H

#include "types.h"

/* The part of the message window that makes its button icon fade in and bounce. There are two layouts
 * of the window, each with its own rest position, size and opacity for the icon; the timer is shared. */

/* Layout used while bit 0x40 of the message's flags is set. */
struct MsgPop {
    u8 pad0[0x108];
    f32 x;                    // 0x108
    f32 y;                    // 0x10c
    f32 w;                    // 0x110
    f32 h;                    // 0x114
    u8 pad118[0x194 - 0x118];
    s16 timer;                // 0x194
    s16 fadeTimer;            // 0x196
    u8 pad198[0x1a4 - 0x198];
    u8 alpha;                 // 0x1a4
    u8 childAlpha[4];         // 0x1a5
};

/* Layout used for all other messages. */
struct MsgPop2 {
    u8 pad0[0xf8];
    f32 x;                    // 0xf8
    f32 y;                    // 0xfc
    f32 w;                    // 0x100
    f32 h;                    // 0x104
    u8 pad108[0x194 - 0x108];
    s16 timer;                // 0x194
    u8 pad196[0x1a3 - 0x196];
    u8 alpha;                 // 0x1a3
};

enum {
    MSG_POP_FADE_IN_FRAMES = 10,
    MSG_POP_DURATIONS = 0x286, /* s16[5] in the menu settings (gMenuSettings): frames of each step of the bounce */
};

#endif
