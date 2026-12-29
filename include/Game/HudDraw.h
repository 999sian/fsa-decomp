#ifndef GAME_HUD_DRAW_H
#define GAME_HUD_DRAW_H

#include "types.h"

class J2DScreen;
class J2DPicture;

struct HudDrawLayout {
    u8 pad_000[0xc];
    J2DScreen* dataScreen;
    J2DPicture* picture;
    u8 pad_014[0x110 - 0x14];
    f32 dataX, dataY;
    u8 pad_118[0x1c0 - 0x118];
    f32 pictureX, pictureY, pictureWidth, pictureHeight;
    u8 pad_1d0[0x254 - 0x1d0];
    u8 drawPicture;
    u8 pad_255[2];
    u8 showData;
    u8 pad_258[0x290 - 0x258];
    void* playerHud;
    void* alternateHud;
    u32 field_298;
    void* panel_29c;
    void* panel_2a0;
    void* panel_2a4;
    void* counterHud;
    void* panel_2ac;
    void* panel_2b0;
    void* panel_2b4;
    void* prologueText;
    void* rupeeNumber;
};

#endif
