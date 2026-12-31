#ifndef GAME_FSA_MODE_MENU_H
#define GAME_FSA_MODE_MENU_H

#include "types.h"

#include "Game/PaneState.h"
class J2DScreen;

struct FsaModeMenuContext {
    u8 unk_0x00[4];
    J2DScreen* cursorScreen;
    J2DScreen* screen;
    u8 unk_0x0c[8];
    PaneState* backdropPanes[7];
    PaneState* promptPane;
    PaneState* choicePanes[2];
    u8 unk_0x3c[4];
    PaneState* pane40;
    PaneState* choiceOverlayPanes[2];
    u8 unk_0x4c[4];
    PaneState* footerPanes[2];
    PaneState* cursorPane;
    PaneState* pane5c;
    u8 unk_0x60[4];
    u8* animation;
    s32 nextScreen;
    f32 choiceCenterY[2];
    u8 unk_0x74[4];
    f32 unk_0x78;
    f32 transitionProgress;
    s32 selectedAction;
    s32 transitionState;
    s32 cursorMoveFrame;
    s32 cursorBlinkFrame;
    s32 unk_0x90;
    u8 unk_0x94[4];
    s16 unk_0x98;
    s16 unk_0x9a;
    s16 paneTransitionFrame;
    u8 selectedMode;
    u8 unk_0x9f;
    u8 inputDelay;
    u8 unk_0xa1;
    u8 cursorAlpha;
};

enum {
    FSA_MODE_MENU_CURSOR_MOVE_FRAMES = 10,
    FSA_MODE_MENU_CURSOR_BLINK_FRAMES = 60,
    FSA_MODE_MENU_CURSOR_BLINK_HALF_PERIOD = 30,
    FSA_MODE_MENU_PANE_RESET = 4,
    FSA_MODE_MENU_THIRD_MODE_TRANSITION = 7,
    FSA_MODE_MENU_SAVED_MODE_OFFSET = 0x23a
};

enum {
    FSA_MODE_MENU_HIDE_OUTGOING = 1,
    FSA_MODE_MENU_HIDE_INCOMING = 2
};

static const u64 FSA_MODE_MENU_PIM_01 = 0x50696d3031ULL;
static const u64 FSA_MODE_MENU_PIM_02 = 0x50696d3032ULL;
static const u64 FSA_MODE_MENU_PIM_11 = 0x50696d3131ULL;
static const u64 FSA_MODE_MENU_PIM_12 = 0x50696d3132ULL;

#endif
