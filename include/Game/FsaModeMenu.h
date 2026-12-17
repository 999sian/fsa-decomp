#ifndef GAME_FSA_MODE_MENU_H
#define GAME_FSA_MODE_MENU_H

#include "types.h"

struct PaneState;

struct FsaModeMenuContext {
    u8 unk_0x00[0x14];
    PaneState* backdropPanes[7];
    PaneState* promptPane;
    PaneState* choicePanes[2];
    u8 unk_0x3c[8];
    PaneState* choiceOverlayPanes[2];
    u8 unk_0x4c[4];
    PaneState* footerPanes[2];
    PaneState* cursorPane;
    u8 unk_0x5c[8];
    u8* animation;
    s32 nextScreen;
    f32 choiceCenterY[2];
    u8 unk_0x74[8];
    f32 transitionProgress;
    s32 selectedAction;
    s32 transitionState;
    s32 cursorMoveFrame;
    s32 cursorBlinkFrame;
    u8 unk_0x90[0xc];
    s16 paneTransitionFrame;
    u8 selectedMode;
    u8 unk_0x9f;
    u8 inputDelay;
};

enum {
    FSA_MODE_MENU_CURSOR_MOVE_FRAMES = 10,
    FSA_MODE_MENU_CURSOR_BLINK_FRAMES = 60,
    FSA_MODE_MENU_CURSOR_BLINK_HALF_PERIOD = 30,
    FSA_MODE_MENU_PANE_RESET = 4,
    FSA_MODE_MENU_THIRD_MODE_TRANSITION = 7,
    FSA_MODE_MENU_SAVED_MODE_OFFSET = 0x23a
};

#endif
