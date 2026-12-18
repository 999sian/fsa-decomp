#ifndef GAME_PLAYER_HUD_H
#define GAME_PLAYER_HUD_H

#include "types.h"

class J2DScreen;
class J2DOrthoGraph;
struct PaneState;

enum {
    HUD_PLAYER_COUNT = 4,
    HUD_GBA_ROOM_START = 8,
    HUD_TIMER_DISPLAY_LIMIT = 300
};

struct PlayerHud {
    u8 unk_0x00[4];
    J2DScreen* mMainScreen;
    J2DScreen* mStatusScreens[HUD_PLAYER_COUNT];
    J2DScreen* mRankScreen; // drawn separately from the others; has the players' rank pictures
    u8 unk_0x1C[0x10];
    J2DScreen* mCountdownScreens[HUD_PLAYER_COUNT];
    u8 unk_0x3C[0x10];
    J2DOrthoGraph* mPlayerGraph;
    void* mGbaScreenView; // shows a player's GBA screen on the TV; NULL with fewer than two players
    // Panes that move or fade, named after their tags (player 1's where there is one for each player).
    PaneState* mData13Pane;                    // 'Ndata13'
    PaneState* mNi02Pane;                      // 'Php1ni02'
    PaneState* mIib3Pane;                      // 'Ph1piib3'
    u8 unk_0x60[0xC];
    PaneState* mData16Pane;                    // 'Ndata16'
    PaneState* mData02Pane;                    // 'Ndata02'
    PaneState* mRankPanes[HUD_PLAYER_COUNT];   // 'P11st02', in mRankScreen
    PaneState* mRa02Panes[HUD_PLAYER_COUNT];   // 'Pp1ra02', in mRankScreen
    PaneState* mRa01Panes[HUD_PLAYER_COUNT];   // 'Pp1ra01'
    PaneState* mData01Panes[HUD_PLAYER_COUNT]; // 'Ndata01'
    PaneState* mNoi02Panes[HUD_PLAYER_COUNT];  // 'Pp1noi02'
    PaneState* mIib03Panes[HUD_PLAYER_COUNT];  // 'Pp1iib03'
    PaneState* mData20Panes[HUD_PLAYER_COUNT]; // 'Ndata20'
    PaneState* mData03Panes[HUD_PLAYER_COUNT]; // 'Ndata03'
    u8 unk_0xF4[0xA4];
    s32 mCountStepTimers[HUD_PLAYER_COUNT];
    u8 unk_0x1A8[0x30];
    s32 mStatusCounts[HUD_PLAYER_COUNT];
    s32 mPreviousStatusCounts[HUD_PLAYER_COUNT];
    s32 mStatusCountDetails[HUD_PLAYER_COUNT];
    u8 unk_0x208[0x12];
    s16 mStatusTimers[HUD_PLAYER_COUNT];
    u8 unk_0x222[0x12];
    s16 unk_0x234[HUD_PLAYER_COUNT];
    u8 unk_0x23C[0x55];
    u8 mDrawPlayerOverlays;
    u8 unk_0x292[0x2];
    u8 mCountdownSeconds[HUD_PLAYER_COUNT]; // what each countdown shows; 0: not shown
};

// Pane tags of a countdown screen (lbl_8048DDD0): two digits, each a shadow and a picture.
enum HudCountdownPane {
    HUD_COUNTDOWN_FIRST_DIGIT_SHADOW = 0,  // 'Ptk01'
    HUD_COUNTDOWN_FIRST_DIGIT = 1,         // 'Pt01'
    HUD_COUNTDOWN_SECOND_DIGIT_SHADOW = 2, // 'Ptk02'
    HUD_COUNTDOWN_SECOND_DIGIT = 3         // 'Pt02'
};

enum {
    HUD_FRAMES_PER_SECOND = 60,
    HUD_COUNTDOWN_MAX_SECONDS = 99,
    HUD_TEXTURE_RESOURCE = 0x54494d47 // 'TIMG'
};

#endif
