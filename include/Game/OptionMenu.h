#ifndef GAME_OPTIONMENU_H
#define GAME_OPTIONMENU_H

#include "types.h"

class J2DScreen;
struct PaneState;

// Pane tags in option.blo.
#define OPTION_PANE_ARROW_LEFT 0x5061723031ULL  // 'Par01'
#define OPTION_PANE_ARROW_RIGHT 0x5061723032ULL // 'Par02'

enum OptionMenuRow {
    OPTION_ROW_SOUND = 0,
    OPTION_ROW_RUMBLE = 1,
};

// The options screen (option.blo): sound mode and rumble.
struct OptionMenu {
    /* 0x00 */ void* mVtable;
    /* 0x04 */ J2DScreen* mScreen;
    /* 0x08 */ PaneState* mBackground;
    /* 0x0C */ PaneState* mCursors[6]; // three animation frames, two panes each
    /* 0x24 */ PaneState* mArrowLeft;
    /* 0x28 */ PaneState* mArrowRight;
    /* 0x2C */ PaneState* mData;
    /* 0x30 */ PaneState* mTop;
    /* 0x34 */ PaneState* mButtonGuide;
    /* 0x38 */ u8 _pad38[0x60 - 0x38];
    /* 0x60 */ f32 mRowSpacing;
    /* 0x64 */ s32 mSelectedRow; // OptionMenuRow
    /* 0x68 */ s16 mOpenTimer;
    /* 0x6A */ s16 mCursorTimer;    // frames until the cursor's next animation frame
    /* 0x6C */ s16 mArrowTimer;     // frames until the arrows tilt the other way
    /* 0x6E */ s16 mArrowNudge;     // 0 idle; -1..-10 left arrow moving, 1..10 right arrow
    /* 0x70 */ s16 mArrowLeftAngle; // angles in the layout, in degrees
    /* 0x72 */ s16 mArrowRightAngle;
    /* 0x74 */ s16 mArrowTilt; // added to both angles: 6, -6, or 0 while nudging
    /* 0x76 */ u8 mIsOpen;
    /* 0x77 */ u8 mSoundMode; // 1 = stereo
    /* 0x78 */ u8 mRumble;    // 1 = on
    /* 0x79 */ u8 _pad79[0x80 - 0x79];
    /* 0x80 */ s32 mResult; // 5 while the menu is in use, 2 once it's closed
};

#endif
