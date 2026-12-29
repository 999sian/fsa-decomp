#ifndef NAVI_D_EVENT_BINGO_H
#define NAVI_D_EVENT_BINGO_H

#include "types.h"
#include "Navi/d_pon.h" // J2DPane

#define NAVI_BINGO_CELL_NUM 8

// What to do with a pane's alpha while it slides.
enum NaviBingoFade {
    NAVI_BINGO_FADE_IN,
    NAVI_BINGO_FADE_OUT,
    NAVI_BINGO_FADE_NONE
};

// How a movement's rate follows its time t, which goes from 0 to 1.
enum NaviBingoCurve {
    NAVI_BINGO_CURVE_SQUARE, // t * t
    NAVI_BINGO_CURVE_SQRT,
    NAVI_BINGO_CURVE_LINEAR,
    NAVI_BINGO_CURVE_3, // 2 * (2 * t - 1) - 1
    NAVI_BINGO_CURVE_4, // square of the sine table over 0x8000 * t
    NAVI_BINGO_CURVE_5 // the same over 0xFFFF * t
};

// Tuning values of the "bingo.blo" screen, registered with the HIO debug tool.
struct NaviBingoHIO {
    /* 0x00 */ void* vtable;
    /* 0x04 */ s8 childNo; // slot in mDoHIO_root, negative when not registered
    /* 0x08 */ s32 useCount; // screens alive
    /* 0x0C */ u8 pulseFrames; // from one end of the marker's pulse to the other
    /* 0x10 */ f32 pulseScaleMax;
    /* 0x14 */ f32 pulseScaleMin;
    /* 0x18 */ u8 slideFrames; // shared by the title and the board
    /* 0x1C */ f32 titleOffsetX; // where the title slides in from and out to
    /* 0x20 */ f32 boardOffsetY; // where the board slides out to
    /* 0x24 */ u8 prizeFadeFrames; // of the cross-fade to another prize
};

// The bingo event's screen laid out by "bingo.blo". The comments give the names of the panes.
struct NaviBingoScreen {
    /* 0x00 */ void* vtable;
    /* 0x04 */ void* archive; // JKRArchive with the layout
    /* 0x08 */ void* drawVtable;
    /* 0x0C */ void* screen; // J2DScreen
    /* 0x10 */ void* unk_0x10; // set by the owner
    /* 0x14 */ J2DPane* boardPane; // p_bingow
    /* 0x18 */ u8 boardAlpha;
    /* 0x1C */ f32 boardX;
    /* 0x20 */ f32 boardY;
    /* 0x24 */ J2DPane* cellPanes[NAVI_BINGO_CELL_NUM]; // bingo_00..bingo_07
    /* 0x44 */ J2DPane* cellKPanes[NAVI_BINGO_CELL_NUM]; // bingo_k0..bingo_k7
    /* 0x64 */ J2DPane* markerPane; // l_b1, pulses while visible
    /* 0x68 */ J2DPane* titlePane; // p_titlew
    /* 0x6C */ u8 titleAlpha;
    /* 0x70 */ f32 titleX;
    /* 0x74 */ f32 titleY;
    /* 0x78 */ J2DPane* numberPane; // bingo_n
    /* 0x7C */ J2DPane* prizePane; // shohin
    /* 0x80 */ J2DPane* starPanes[2]; // star_n, star_n2
    /* 0x88 */ u8 starAlphas[2];
    /* 0x8A */ u8 starSide; // which star pane of the two is shown
    /* 0x8B */ u8 prizeFading; // cross-fading to the other side
    /* 0x8C */ u8 prizeColor[4]; // RGBA8
    /* 0x90 */ u8 nextPrizeColor[4]; // RGBA8, what the cross-fade ends with
    /* 0x94 */ u8 pulseTimer; // frames left until the pulse turns
    /* 0x95 */ u8 pulseShrinking;
    /* 0x96 */ u8 unk_0x96;
    /* 0x97 */ u8 unk_0x97;
    /* 0x98 */ u8 unk_0x98;
    /* 0x99 */ u8 unk_0x99;
    /* 0x9A */ u8 titleOpening; // the title is sliding in
    /* 0x9B */ u8 titleShown;
    /* 0x9C */ s16 frame; // of the current slide or cross-fade
    /* 0x9E */ u8 state; // index of the state function to run
    /* 0x9F */ u8 finished; // tells the owner to move on
}; // size 0xA0

#define NAVI_BINGO_J2D_SCREEN_SIZE 0x118 // of a J2DScreen
#define NAVI_BINGO_SCREEN_FLAGS 0x100000 // for J2DScreen_setPriority

#endif
