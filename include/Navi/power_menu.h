#ifndef NAVI_POWER_MENU_H
#define NAVI_POWER_MENU_H

#include "types.h"

struct J2DPane;

// Yes/no screen with a message window, a power window, the key guide and a meter.
// Names come from the panes the screen looks up ("p_bw", "p_yw", "p_nw", "p_powerw", "p_keyw", "p_meterw", "p_tinkle").
struct PowerMenu {
    /* 0x00 */ void* vtable;
    /* 0x04 */ void* drawVtable; // the part queued in the draw list
    /* 0x08 */ void* screen;
    /* 0x0C */ void* unk_0x0C;
    /* 0x10 */ void* archive;
    /* 0x14 */ J2DPane* messagePane;
    /* 0x18 */ f32 messageX;
    /* 0x1C */ f32 messageY;
    /* 0x20 */ u8 messageAlpha;
    /* 0x24 */ J2DPane* messageText[2];
    /* 0x2C */ u8 messageTextAlpha[2];
    /* 0x30 */ char* messageString[2];
    /* 0x38 */ u8 messageIndex; // which messageText is shown
    /* 0x3C */ J2DPane* messagePicture[2];
    /* 0x44 */ J2DPane* choicePane[2]; // yes, no
    /* 0x4C */ f32 choiceX[2];
    /* 0x54 */ f32 choiceY[2];
    /* 0x5C */ u8 choiceAlpha[2];
    /* 0x60 */ J2DPane* cursorPane;
    /* 0x64 */ J2DPane* cursorGlow[2];
    /* 0x6C */ J2DPane* cursorPicture[2];
    /* 0x74 */ f32 cursorX;
    /* 0x78 */ f32 cursorY;
    /* 0x7C */ u8 cursorIndex; // 0: yes, 1: no
    /* 0x7D */ u8 blinkTimer;
    /* 0x7E */ u8 blinkReverse;
    /* 0x7F */ u8 unk_0x7F;
    /* 0x80 */ s32 unk_0x80;
    /* 0x84 */ J2DPane* powerPane;
    /* 0x88 */ u8 powerAlpha;
    /* 0x8C */ f32 powerX;
    /* 0x90 */ f32 powerY;
    /* 0x94 */ J2DPane* powerNumber[3];
    /* 0xA0 */ J2DPane* keyPane;
    /* 0xA4 */ u8 keyAlpha;
    /* 0xA8 */ void* keyAnm;
    /* 0xAC */ s32 keyAnmFrame;
    /* 0xB0 */ J2DPane* meterPane;
    /* 0xB4 */ u8 meterAlpha;
    /* 0xB8 */ J2DPane* tinklePane;
    /* 0xBC */ f32 tinkleX;
    /* 0xC0 */ u8 tinkleAlpha;
    /* 0xC1 */ u8 meterLevel; // 0-10
    /* 0xC4 */ void* tinkleAnm;
    /* 0xC8 */ s32 tinkleAnmFrame;
    /* 0xCC */ s16 fadeTimer; // frames since the current open/close animation began
    /* 0xCE */ u8 powerShown; // the power window and meter are up instead of the choices
    /* 0xCF */ u8 state;
    /* 0xD0 */ u8 unk_0xD0;
    /* 0xD2 */ s16 unk_0xD2;
    /* 0xD4 */ u8 waitTimer;
    /* 0xD5 */ u8 nextResult;
    /* 0xD6 */ u8 result;
    /* 0xD7 */ u8 unk_0xD7;
}; // size 0xD8

// Tuning values for PowerMenu's animations (one shared instance).
struct PowerMenuParams {
    /* 0x00 */ void* vtable;
    /* 0x04 */ s8 id;
    /* 0x08 */ s32 useCount;
    /* 0x0C */ f32 messageSlideX;
    /* 0x10 */ u8 messageFrames;
    /* 0x14 */ f32 powerSlideY;
    /* 0x18 */ u8 powerFrames;
    /* 0x19 */ u8 meterFrames;
    /* 0x1C */ f32 choiceSlideY;
    /* 0x20 */ u8 choiceFrames;
    /* 0x21 */ u8 choiceDelay; // frames between one choice and the next
    /* 0x22 */ u8 unk_0x22;
    /* 0x23 */ u8 blinkFrames;
    /* 0x24 */ u8 blinkAlphaMax;
    /* 0x25 */ u8 blinkAlphaMin;
    /* 0x26 */ s16 unk_0x26;
    /* 0x28 */ s16 unk_0x28;
    /* 0x2A */ s16 unk_0x2A;
}; // size 0x2C

// How a slide animation changes the alpha of the panes it moves.
enum PowerMenuFade {
    POWER_MENU_FADE_IN = 0,
    POWER_MENU_FADE_OUT = 1,
    POWER_MENU_FADE_NONE = 2,
};

// PowerMenu::state, the index of the state function to run.
enum PowerMenuState {
    POWER_MENU_STATE_CHOOSE = 0,        // waits for yes or no
    POWER_MENU_STATE_CLOSE_CHOICES = 1, // yes: fades the choices out
    POWER_MENU_STATE_OPEN_POWER = 2,    // slides the power window in
    POWER_MENU_STATE_SET_POWER = 3,     // changes the meter's level
    POWER_MENU_STATE_CLOSE_POWER = 4,   // cancelled: slides the power window out
    POWER_MENU_STATE_OPEN_CHOICES = 5,  // brings the choices back
    POWER_MENU_STATE_FINISH = 6,        // waits, then hands the result over
    POWER_MENU_STATE_CONFIRM = 7,       // yes was picked: waits for the voice
    POWER_MENU_STATE_DONE = 8,          // does nothing
};

// What the symbols that still have placeholder names are:
//   lbl_802C5B44  the PowerMenuParams instance
//   lbl_8028EF1C  the state functions, by PowerMenuState
//   fn_8010EC3C   runs the state function
//   fn_8010EC7C, fn_8010F05C, fn_8010F170, fn_8010F28C, fn_8010F570, fn_8010F614, fn_8010F760, fn_8010F7C8,
//   fn_8010F818   the state functions, in PowerMenuState's order
//   fn_8010EA18   closes the screen: fn_8010EA4C with the choices up, fn_8010EB54 with the power window up
//   fn_8010F81C   moves the cursor to the choice cursorIndex
//   fn_8010F880   restarts the cursor's blinking
//   fn_8010F8F8   blinks the cursor
//   fn_8010F9F8   plays the key guide's and the tinkle's animations
//   fn_8010FD00   moves the tinkle to meterLevel
//   fn_8010FD74   slides and fades the message window
//   fn_8010FEDC   slides and fades the power window
//   fn_8010FFF4   slides and fades one choice
//   fn_8011024C   fades the key guide, the meter and the tinkle
//   fn_801104C0   the rate, from 0 to 1, of an animation at a given frame
// The slide and fade functions return 1 once their time is past the animation's length.

#endif
