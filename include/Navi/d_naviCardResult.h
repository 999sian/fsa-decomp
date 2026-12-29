#ifndef NAVI_D_NAVICARDRESULT_H
#define NAVI_D_NAVICARDRESULT_H

#include "types.h"
#include "Navi/d_pon.h" // J2DPane

#define NAVI_CARD_RESULT_CARD_NUM 12

// Which of the four layouts is drawn.
enum NaviCardResultLayout {
    NAVI_CARD_RESULT_LAYOUT_NONE,
    NAVI_CARD_RESULT_LAYOUT_CARD, // navi_card.blo
    NAVI_CARD_RESULT_LAYOUT_GET, // get.blo
    NAVI_CARD_RESULT_LAYOUT_MEDAL, // medal.blo
    NAVI_CARD_RESULT_LAYOUT_ENDING // ending.blo
};

// What to do with a pane's alpha while it slides.
enum NaviCardResultFade {
    NAVI_CARD_RESULT_FADE_IN,
    NAVI_CARD_RESULT_FADE_OUT,
    NAVI_CARD_RESULT_FADE_NONE
};

// Index of the state function to run, as far as the states are known.
enum NaviCardResultState {
    NAVI_CARD_RESULT_STATE_CARD_OPEN = 0x00,
    NAVI_CARD_RESULT_STATE_CARD_FADE_IN = 0x01,
    NAVI_CARD_RESULT_STATE_CARD_REVEAL = 0x02, // the new cards appear one by one
    NAVI_CARD_RESULT_STATE_CARD_CLOSE = 0x05,
    NAVI_CARD_RESULT_STATE_GET_OPEN = 0x06,
    NAVI_CARD_RESULT_STATE_GET_MESSAGE_FADE = 0x07,
    NAVI_CARD_RESULT_STATE_GET_WAIT_REQUEST = 0x08, // until flag 0x4000 is set at 0x108 of lbl_802BB0FC
    NAVI_CARD_RESULT_STATE_GET_CLOSE = 0x0A,
    NAVI_CARD_RESULT_STATE_MEDAL_OPEN = 0x0B,
    NAVI_CARD_RESULT_STATE_MEDAL_CLOSE = 0x0F,
    NAVI_CARD_RESULT_STATE_ENDING_OPEN = 0x10,
    NAVI_CARD_RESULT_STATE_ENDING_CLOSE = 0x16,
    NAVI_CARD_RESULT_STATE_END = 0x17 // does nothing
};

// Set in the flags at 0x108 of lbl_802BB0FC when a layout has closed.
#define NAVI_CARD_RESULT_CARD_CLOSED 0x1000

// Set in the flags at 0x10C of lbl_802BB0FC when a layout has closed.
#define NAVI_CARD_RESULT_MEDAL_CLOSED 1
#define NAVI_CARD_RESULT_ENDING_CLOSED 2

// Tuning values of the screen, registered with the HIO debug tool.
struct NaviCardResultHIO {
    /* 0x00 */ void* vtable;
    /* 0x04 */ s8 childNo; // slot in mDoHIO_root, negative when not registered
    /* 0x08 */ s32 useCount; // screens alive
    /* 0x0C */ f32 cardOffsetY; // where the card and the ending slide in from and out to
    /* 0x10 */ f32 windowOffset; // the same for the get (Y) and medal (X) windows
    /* 0x14 */ u8 slideFrames;
    /* 0x15 */ u8 fadeFrames;
    /* 0x16 */ u8 unk_0x16[2];
    /* 0x18 */ u8 openDelay; // the waits between the states
    /* 0x19 */ u8 fadeInDelay;
    /* 0x1A */ u8 cardRevealDelay; // before each new card appears
    /* 0x1B */ u8 unk_0x1B[3];
    /* 0x1E */ u8 unk_0x1E;
    /* 0x1F */ u8 unk_0x1F;
    /* 0x20 */ u8 unk_0x20[4];
}; // size 0x24

// The Navi Card screens after a course (d_naviCardResult.cpp). The comments give the names of the panes.
struct NaviCardResult {
    /* 0x000 */ void* vtable;
    /* 0x004 */ void* archive; // JKRArchive with the layouts
    /* 0x008 */ void* cardDrawVtable;
    /* 0x00C */ void* cardScreen; // J2DScreen, "navi_card.blo"
    /* 0x010 */ void* getDrawVtable;
    /* 0x014 */ void* getScreen; // J2DScreen, "get.blo"
    /* 0x018 */ void* medalDrawVtable;
    /* 0x01C */ void* medalScreen; // J2DScreen, "medal.blo"
    /* 0x020 */ void* endingDrawVtable;
    /* 0x024 */ void* endingScreen; // J2DScreen, "ending.blo"
    /* 0x028 */ void* message; // writes message texts into the text panes
    // navi_card.blo
    /* 0x02C */ J2DPane* cardWindowPane; // p_bw
    /* 0x030 */ f32 cardWindowX;
    /* 0x034 */ f32 cardWindowY;
    /* 0x038 */ u8 cardWindowAlpha;
    /* 0x03C */ J2DPane* cardTextPane; // p_txtw
    /* 0x040 */ f32 cardTextX;
    /* 0x044 */ f32 cardTextY;
    /* 0x048 */ u8 cardTextAlpha;
    /* 0x04C */ J2DPane* cardMessagePanes[2]; // cross-faded
    /* 0x054 */ u8 cardMessageAlphas[2];
    /* 0x056 */ u8 cardMessageSide; // which message pane of the two is shown
    /* 0x058 */ char* cardMessageBuffers[2];
    /* 0x060 */ J2DPane* cardsPane; // p_cardw
    /* 0x064 */ u8 cardsAlpha;
    /* 0x068 */ J2DPane* unk_0x068[NAVI_CARD_RESULT_CARD_NUM]; // shown for the cards the player has
    /* 0x098 */ J2DPane* cardPanes[NAVI_CARD_RESULT_CARD_NUM]; // card01..card12
    /* 0x0C8 */ J2DPane* cardKPanes[NAVI_CARD_RESULT_CARD_NUM]; // card01k..card12k
    /* 0x0F8 */ f32 unk_0x0F8[NAVI_CARD_RESULT_CARD_NUM]; // X of the panes at 0x068
    /* 0x128 */ f32 unk_0x128[NAVI_CARD_RESULT_CARD_NUM]; // Y of the panes at 0x068
    // get.blo
    /* 0x158 */ J2DPane* getWindowPane; // p_bw
    /* 0x15C */ f32 getWindowX;
    /* 0x160 */ f32 getWindowY;
    /* 0x164 */ u8 getWindowAlpha;
    /* 0x168 */ J2DPane* getTextPane; // p_txt1w
    /* 0x16C */ f32 getTextX;
    /* 0x170 */ f32 getTextY;
    /* 0x174 */ u8 getTextAlpha;
    /* 0x178 */ J2DPane* getMessagePanes[2]; // txt_1, txt_2; cross-faded
    /* 0x180 */ u8 getMessageAlphas[2];
    /* 0x182 */ u8 getMessageSide; // which message pane of the two is shown
    /* 0x184 */ char* getMessageBuffers[2];
    /* 0x18C */ J2DPane* getPicturePane; // pic_txt1
    /* 0x190 */ J2DPane* naviPane; // p_naviw
    /* 0x194 */ J2DPane* facePane; // face01
    /* 0x198 */ u8 naviAlpha;
    /* 0x19C */ J2DPane* getPane; // get01
    /* 0x1A0 */ J2DPane* getKPane; // getk01
    /* 0x1A4 */ J2DPane* gonzoPane; // p_gonzow
    /* 0x1A8 */ u8 gonzoAlpha;
    // medal.blo
    /* 0x1AC */ J2DPane* medalWindowPane; // p_bw
    /* 0x1B0 */ f32 medalWindowX;
    /* 0x1B4 */ f32 medalWindowY;
    /* 0x1B8 */ u8 medalWindowAlpha;
    /* 0x1BC */ J2DPane* medalMessagePane; // txt_1
    /* 0x1C0 */ char* medalMessageBuffer;
    /* 0x1C4 */ J2DPane* flagPanes[3]; // p_flagD, p_flagG, p_flagK
    /* 0x1D0 */ void* medalAnm; // J2DAnmBase, "medal.btk"
    /* 0x1D4 */ s32 medalAnmFrame;
    /* 0x1D8 */ u8 playMedalAnm;
    /* 0x1D9 */ u8 unk_0x1D9[0xB];
    // ending.blo
    /* 0x1E4 */ J2DPane* endingBasePane; // base
    /* 0x1E8 */ u8 endingBaseAlpha;
    /* 0x1EC */ J2DPane* endingWindowPane; // p_bw
    /* 0x1F0 */ u8 endingWindowAlpha;
    /* 0x1F4 */ f32 endingWindowX;
    /* 0x1F8 */ f32 endingWindowY;
    /* 0x1FC */ J2DPane* endingMedalWindowPane; // p_medalw
    /* 0x200 */ J2DPane* endingMedalPane; // medal
    /* 0x204 */ J2DPane* classPanes[2]; // class1, class1k
    /* 0x20C */ J2DPane* endingTextPane; // txt01

    /* 0x210 */ u8 newCardNum; // how many of the current card the player has just got
    /* 0x211 */ u8 revealedCardNum; // how many of those have appeared so far
    /* 0x212 */ u8 state; // NaviCardResultState
    /* 0x213 */ u8 layout; // NaviCardResultLayout, the one being drawn
    /* 0x214 */ u16 unk_0x214;
    /* 0x218 */ u32 unk_0x218; // flags to set once get.blo has closed
    /* 0x21C */ u8 unk_0x21C;
    /* 0x21D */ u8 unk_0x21D;
    /* 0x21E */ s16 frame; // of the current state's animation
    /* 0x220 */ u16 waitTimer; // frames until the state may go on
    /* 0x222 */ u8 unk_0x222;
    /* 0x223 */ u8 unk_0x223;
    /* 0x224 */ void* cardEmitters[NAVI_CARD_RESULT_CARD_NUM]; // JPABaseEmitter
    /* 0x254 */ void* unk_0x254[2]; // JPABaseEmitter
    /* 0x25C */ void* unk_0x25C[2]; // JPABaseEmitter
    /* 0x264 */ u8 unk_0x264;
};

#endif
