#ifndef GAME_GBA_WINDOW_H
#define GAME_GBA_WINDOW_H
#include "JSystem/J2D/J2DScreen.h"
#include "Game/PaneState.h"

struct J2DAnmTextureSRTKey;

// The frame drawn on the TV around a player's GBA screen, and the diving countdown.
// Built by fn_8043395C (src/Game/tu_80432638.cpp).
struct GbaWindow {
    void* vtable;
    /* 0x04 */ J2DScreen* mScreen;                    // main_gba_window.blo
    /* 0x08 */ J2DScreen* mSmallScreen;               // main_gba_window_s.blo
    /* 0x0C */ J2DScreen* mDivingScreen;              // main_diving.blo
    /* 0x10 */ J2DAnmTextureSRTKey* mAnimation;       // main_gba_window.btk
    /* 0x14 */ J2DAnmTextureSRTKey* mSmallAnimation;  // main_gba_window_s.btk
    /* 0x18 */ PaneState* mPanes[4];                  // Psp01..Psp04 of mScreen
    /* 0x28 */ PaneState* mSmallPanes[3];             // Psp01, Psp03, Psp04 of mSmallScreen
    /* 0x34 */ PaneState* mDataPane;                  // Ndata02 of mScreen
    /* 0x38 */ u32 unk_0x38;
    /* 0x3C */ PaneState* mDivingPane;                // Ndata00 of mDivingScreen
    /* 0x40 */ u8 unk_0x40[0x50];                     // rest positions and sizes of the panes
    /* 0x90 */ s32 mFrame;                            // frame of mAnimation
    /* 0x94 */ s32 mSmallFrame;                       // frame of mSmallAnimation
    /* 0x98 */ s32 mSecondsShown;                     // number on the diving countdown
    /* 0x9C */ u16 unk_0x9C;
    /* 0x9E */ u16 mMode;                             // mRequestedMode without its 0x8000 bit
    /* 0xA0 */ u16 mRequestedMode;                    // last mode read from the game; 0x8000 asks for the small window
    /* 0xA2 */ u8 mDataPaneLow;                       // 1 in modes 1 to 3: the data pane sits lower
    /* 0xA3 */ u8 mDataPaneWasLow;                    // mDataPaneLow when the pane was last placed
    /* 0xA4 */ u8 mIsSmall;                           // draw mSmallScreen instead of mScreen
    /* 0xA5 */ u8 unk_0xA5;
    /* 0xA6 */ u8 mDivingAlpha[6];                    // initial alpha of the countdown's panes
    /* 0xAC */ u8 mShowDiving;                        // the diving countdown is visible
};
#endif
