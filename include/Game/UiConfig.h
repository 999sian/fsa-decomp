#ifndef GAME_UICONFIG_H
#define GAME_UICONFIG_H

#include "types.h"

/*
 * Tunable values of the 2D screens: message windows, menus and the title
 * screen. There is one, at 0x8050DB0C, filled in by its constructor
 * (__ct__9T37ConfigFv in src/Game/tu_8037e54c.cpp). Times are in frames.
 * Fields named unk_0x.. have no known use yet.
 */
struct UiConfig {
    /* 0x000 */ void* mVtable;
    /* 0x004 */ u8 mOverrideJijiMessage;    /* 'JIJI' says mJijiMessageId */
    /* 0x005 */ u8 unk_0x05;
    /* 0x006 */ s16 mJijiMessageId;
    /* 0x008 */ f32 unk_0x08;
    /* 0x00C */ u8 pad_0x0C[0x30 - 0x0C];
    /* 0x030 */ f32 unk_0x30;
    /* 0x034 */ f32 unk_0x34;
    /* 0x038 */ f32 mBigMessageScale;       /* window scale of messages with flag 0x40 */
    /* 0x03C */ f32 mMessageOffsetY;
    /* 0x040 */ f32 unk_0x40;
    /* 0x044 */ f32 unk_0x44;
    /* 0x048 */ f32 unk_0x48;
    /* 0x04C */ s16 mMessageCharFadeTime;   /* fade-in of the text being written */
    /* 0x04E */ s16 unk_0x4E[19];
    /* 0x074 */ s16 unk_0x74[12];
    /* 0x08C */ s16 mScreenTimes[21][10];   /* menu screens: when their parts appear, and for how long */
    /* 0x230 */ s16 unk_0x230[42];
    /* 0x284 */ s16 mChoiceBlinkTime;
    /* 0x286 */ s16 mArrowBounceTimes[5];   /* the steps of the message arrow's stretching */
    /* 0x290 */ s16 unk_0x290[6];
    /* 0x29C */ s16 mTitlePulseTime;        /* title screen text: fading out, and again in */
    /* 0x29E */ s16 mTitlePulseHoldTime;
    /* 0x2A0 */ s16 mTitlePulseMinAlpha;
    /* 0x2A2 */ s16 unk_0x2A2[38];
    /* 0x2EE */ s16 mMessageIconSpaces;     /* spaces a button icon takes in a message */
    /* 0x2F0 */ s16 unk_0x2F0[5];
    /* 0x2FA */ u8 unk_0x2FA;
    /* 0x2FB */ u8 unk_0x2FB;
    /* 0x2FC */ u8 pad_0x2FC[0x304 - 0x2FC];
    /* 0x304 */ u8 mMessageShadowWhite[3];  /* RGB, for J2DTextBox::setBlackWhite */
    /* 0x307 */ u8 mMessageShadowBlack[3];
    /* 0x30A */ u8 unk_0x30A[4];
    /* 0x30E */ u8 pad_0x30E[2];
};

#endif
