#include "Navi/musyx_input.h"
// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x8015627c-0x80156318 (1 functions). split_file divides it into the game's real files.

extern "C" u8 fn_80157100(u8 controller);
extern "C" void fn_8015627C(CTRL_DEST* dest, u8 controller, u32 scale, u8 flags, u32 variable) {
    if (flags == 0) {
        dest->sourceCount = 0;
    }
    if (dest->sourceCount < 4) {
        u8 index = dest->sourceCount++;
        if (variable == 0) {
            controller = fn_80157100(controller);
        } else {
            flags |= 0x10;
        }
        dest->sources[index].controller = controller;
        dest->sources[index].flags = flags;
        dest->sources[index].scale = scale;
    }
}
