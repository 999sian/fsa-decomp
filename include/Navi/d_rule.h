#ifndef NAVI_D_RULE_H
#define NAVI_D_RULE_H

#include "types.h"
#include "Navi/d_pon.h" // J2DPane, NaviPonFade, NaviPonCurve

#define RULE_CHARA_NUM 5

// Tuning values of the rule screen (dRule_HIO_c), registered with the HIO debug tool.
struct RuleHIO {
    /* 0x00 */ void* vtable;
    /* 0x04 */ s8 childNo; // slot in mDoHIO_root, negative when not registered
    /* 0x08 */ s32 useCount; // screens alive
    /* 0x0C */ u8 backSlideFrames;
    /* 0x10 */ f32 backOffsetX; // where the back pane slides in from and out to
    /* 0x14 */ u8 titleSlideFrames;
    /* 0x18 */ f32 titleOffsetY; // where the title pane slides in from and out to
    /* 0x1C */ u8 slideDelay; // frames between one pane's slide and the other's
    /* 0x20 */ u8 unk_0x20;
};

// The rule explanation screen. The comments give the names of the panes.
struct RuleScreen {
    /* 0x000 */ void* vtable;
    /* 0x004 */ void* drawVtable;
    /* 0x008 */ void* screen; // J2DScreen
    /* 0x00C */ void* message; // writes message texts into the text panes
    /* 0x010 */ void* archive; // JKRArchive with the layout and its animations
    /* 0x014 */ u8 unk_0x14[0x10];
    /* 0x024 */ J2DPane* titlePane; // p_titw
    /* 0x028 */ f32 titleX;
    /* 0x02C */ f32 titleY;
    /* 0x030 */ u8 titleAlpha;
    /* 0x034 */ J2DPane* titleTextPanes[2]; // title01, title02
    /* 0x03C */ char* titleBuffers[2];
    /* 0x044 */ J2DPane* backPane; // p_bw
    /* 0x048 */ u8 backAlpha;
    /* 0x04C */ f32 backX;
    /* 0x050 */ f32 backY;
    /* 0x054 */ J2DPane* textPanes[2]; // setumei, setumei2
    /* 0x05C */ u8 textAlphas[2];
    /* 0x05E */ u8 textSide; // which text pane of the two is shown
    /* 0x060 */ char* textBuffers[2];
    /* 0x068 */ J2DPane* maskPane; // kamimask
    /* 0x06C */ u8 maskAlpha;
    /* 0x070 */ J2DPane* textPicturePanes[2][2]; // pic_txt1..pic_txt4, two for each text pane
    /* 0x080 */ J2DPane* charaPane; // p_charaw
    /* 0x084 */ u8 charaAlpha;
    /* 0x088 */ f32 charaX;
    /* 0x08C */ f32 charaY;
    /* 0x090 */ J2DPane* facePanes[RULE_CHARA_NUM]; // face01..face05
    /* 0x0A4 */ J2DPane* namePanes[RULE_CHARA_NUM]; // name01..name05
    /* 0x0B8 */ char* nameBuffers[RULE_CHARA_NUM];
    /* 0x0CC */ J2DPane* text3Pane; // setumei3
    /* 0x0D0 */ J2DPane* cursorPane; // p_curw
    /* 0x0D4 */ f32 cursorX;
    /* 0x0D8 */ f32 cursorY;
    /* 0x0DC */ u8 unk_0xDC[4];
    /* 0x0E0 */ J2DPane* cursorPartPanes[4]; // cur1_1..cur1_4
    /* 0x0F0 */ void* cursorAnm; // J2DAnmBase
    /* 0x0F4 */ s32 cursorAnmFrame;
    /* 0x0F8 */ u8 cursorAnmPlaying;
    /* 0x0F9 */ u8 unk_0xF9[0x37];
    /* 0x130 */ u8 state;
    /* 0x131 */ u8 unk_0x131[3];
    /* 0x134 */ s16 slideFrame; // frame of the slide or fade under way, shared by all panes
    /* 0x136 */ u8 unk_0x136;
    /* 0x137 */ u8 unk_0x137; // index into the state functions lbl_802899D4
    /* 0x138 */ u8 waitTimer;
};

#endif
