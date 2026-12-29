#ifndef NAVI_D_EVENT_QUIZ_H
#define NAVI_D_EVENT_QUIZ_H

#include "types.h"
#include "Navi/d_pon.h" // J2DPane, NaviPonFade, NaviPonCurve

#define NAVI_QUIZ_PLAYER_NUM 4
#define NAVI_QUIZ_ANSWER_NUM 4
#define NAVI_QUIZ_NO_ANSWER 0xFF      // NaviQuizScreen::answerNo before the answer is shown
#define NAVI_QUIZ_J2D_SCREEN_SIZE 0x118 // sizeof(J2DScreen)
#define NAVI_QUIZ_SCREEN_FLAGS 0x100000 // J2DScreen::setPriority's flags for quiz.blo

// NaviQuizScreen::state
enum NaviQuizState {
    NAVI_QUIZ_STATE_SLIDE_IN,
    NAVI_QUIZ_STATE_MAIN,
    NAVI_QUIZ_STATE_SLIDE_OUT
};

// Tuning values of the "quiz.blo" screen, registered with the HIO debug tool.
struct NaviQuizHIO {
    /* 0x00 */ void* vtable;
    /* 0x04 */ s8 childNo;             // slot in mDoHIO_root, negative when not registered
    /* 0x08 */ s32 useCount;           // screens alive
    /* 0x0C */ f32 playerStartOffsetY; // where the player panes slide in from
    /* 0x10 */ u8 playerDelay;         // frames between one player pane and the next
    /* 0x11 */ u8 playerSlideFrames;
    /* 0x12 */ u8 titleSlideFrames;
    /* 0x14 */ f32 titleStartOffsetX;  // where the title pane slides in from
};

// The strings of d_event_quiz.cpp, with the data before them that the compiler addresses from the same base.
struct NaviQuizData {
    /* 0x000 */ u8 unk_0x000[0x528];
    /* 0x528 */ char fileName[0x14];     // "d_event_quiz.cpp"
    /* 0x53C */ char screenAssert[0x14]; // "dequiz.screen != 0"
    /* 0x550 */ char layoutName[0xC];    // "quiz.blo"
    /* 0x55C */ char bpkName[0xC];       // "quiz.bpk"
    /* 0x568 */ char bpkAssert[0xC];     // "bpk != 0"
    /* 0x574 */ char bckName[0xC];       // "quiz.bck"
    /* 0x580 */ char bck2Name[0xC];      // "quiz_02.bck"
};

// The panes of one of the four answers.
struct NaviQuizAnswerPanes {
    /* 0x00 */ J2DPane* waku[4]; // frame: waku1_4, waku1_3, waku1_2, waku1_1
    /* 0x10 */ J2DPane* number;  // bango01
    /* 0x14 */ J2DPane* text;    // mojiq01
    /* 0x18 */ J2DPane* picture; // pictq01
}; // size 0x1C

// The quiz event's screen laid out by "quiz.blo" (d_event_quiz.cpp). The comments give the names of the panes.
struct NaviQuizScreen {
    /* 0x000 */ void* vtable;
    /* 0x004 */ void* archive; // JKRArchive with the layout and its animations
    /* 0x008 */ void* drawVtable;
    /* 0x00C */ void* screen; // J2DScreen
    /* 0x010 */ void* messageFont; // set by the owner; its font (+0x34) is given to the text panes
    /* 0x014 */ J2DPane* titlePane; // p_titlew
    /* 0x018 */ u8 titleAlpha;
    /* 0x01C */ f32 titleX;
    /* 0x020 */ f32 titleY;
    /* 0x024 */ J2DPane* numberPane; // number01, the question's number
    /* 0x028 */ J2DPane* playerPanes[NAVI_QUIZ_PLAYER_NUM]; // p_1pw..p_4pw
    /* 0x038 */ u8 playerAlphas[NAVI_QUIZ_PLAYER_NUM];
    /* 0x03C */ f32 playerX[NAVI_QUIZ_PLAYER_NUM];
    /* 0x04C */ f32 playerY[NAVI_QUIZ_PLAYER_NUM];
    /* 0x05C */ NaviQuizAnswerPanes answers[NAVI_QUIZ_ANSWER_NUM];
    /* 0x0CC */ J2DPane* linkPanes[NAVI_QUIZ_ANSWER_NUM][NAVI_QUIZ_PLAYER_NUM]; // link1_1..link4_4
    /* 0x10C */ J2DPane* batuPanes[NAVI_QUIZ_ANSWER_NUM][NAVI_QUIZ_PLAYER_NUM]; // batu1_1..batu4_4, the crosses
    /* 0x14C */ J2DPane* rupeePanes[NAVI_QUIZ_ANSWER_NUM][3]; // rq1_1..rq4_3, for answers given in rupees
    /* 0x17C */ f32 rupeeX[NAVI_QUIZ_ANSWER_NUM][3];
    /* 0x1AC */ u32 blackColors[NAVI_QUIZ_ANSWER_NUM][5]; // RGBA8, of waku and number
    /* 0x1FC */ u32 whiteColors[NAVI_QUIZ_ANSWER_NUM][5]; // RGBA8
    /* 0x24C */ void* answerColorAnm; // quiz.bpk, colors the right answer's frame
    /* 0x250 */ void* linkAnm;        // quiz.bck, moves the Link who got it right
    /* 0x254 */ void* pictureAnm;     // quiz_02.bck
    /* 0x258 */ s32 answerColorAnmFrame;
    /* 0x25C */ s32 linkAnmFrame;
    /* 0x260 */ s32 pictureAnmFrame;
    /* 0x264 */ u8 playAnswerAnm;
    /* 0x268 */ f32 fontWidth;  // of the answers' text
    /* 0x26C */ f32 fontHeight;
    /* 0x270 */ f32 answerWidth;
    /* 0x274 */ char* answerTexts[NAVI_QUIZ_ANSWER_NUM]; // the text panes' buffers
    /* 0x284 */ u8 state;    // NaviQuizState
    /* 0x285 */ u8 answerNo; // the right answer, NAVI_QUIZ_NO_ANSWER before it is shown
    /* 0x286 */ u8 unk_0x286;
    /* 0x287 */ u8 unk_0x287;
    /* 0x288 */ u8 playPictureAnm;
    /* 0x289 */ u8 unk_0x289;
    /* 0x28A */ u8 unk_0x28A;
    /* 0x28B */ u8 slideFrame; // frame of the slide, shared by title and players
    /* 0x28C */ u8 titleSliding;
    /* 0x28D */ u8 titleSlideDone;
    /* 0x28E */ u8 flags; // bit 0: the answers of this question are set
    /* 0x28F */ u8 unk_0x28F; // set by the owner
    /* 0x290 */ u8 finished;  // tells the owner to move on
}; // size 0x294

#endif
