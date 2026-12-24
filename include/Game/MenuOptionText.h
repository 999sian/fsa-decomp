#ifndef GAME_MENU_OPTION_TEXT_H
#define GAME_MENU_OPTION_TEXT_H

#include "types.h"

struct J2DScreen;
class JUTFont;

struct MenuOptionText {
    u8 unk_00[0x04];
    J2DScreen* screen;
    u8 unk_08[0x38];
    f32 textCenterOffset;
    f32 unk_44;
    f32 textWidths[3];
    s32 padPort;    // controller that drives the menu
    u8 unk_58[0x02];
    s16 selectedRow;
    u8 unk_5C[0x04];
    s16 slideStep;  // toggle slide animation: <0 left, >0 right, 0 idle
    u8 unk_62[0x06];
    u8 choices[3];
    u8 state;       // 2 = closed
    u8 hasThirdRow;
};

enum MenuOptionTextMessage {
    MENU_OPTION_ENABLED = 0xfc,
    MENU_OPTION_DISABLED = 0xfd,
    MENU_OPTION_ALTERNATE_A = 0xfe,
    MENU_OPTION_ALTERNATE_B = 0xff
};

static const u64 MENU_OPTION_FIRST_TAG = 0x54613031ULL;  // Ta01
static const u64 MENU_OPTION_SECOND_TAG = 0x54613032ULL; // Ta02
static const u64 MENU_OPTION_THIRD_TAG = 0x54613033ULL;  // Ta03

struct MenuMessageFontLayout {
    u8 unk_00[0x154];
    JUTFont* font;
};

#endif
