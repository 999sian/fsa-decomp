#ifndef NAVI_D_FILESELECT_H
#define NAVI_D_FILESELECT_H

#include "types.h"
#include "Navi/d_pon.h" // J2DPane

#define NAVI_FILE_NUM 3

// Message shown while a file is to be chosen.
#define NAVI_FILE_SELECT_MSG_SELECT 0x226

// Index of the state function to run, as far as the states are known.
enum NaviFileSelectState {
    NAVI_FILE_SELECT_STATE_OPEN = 0x00,
    NAVI_FILE_SELECT_STATE_COPY_WRITE_WAIT = 0x11, // the copied file is being written to the card
    NAVI_FILE_SELECT_STATE_ERASE_WRITE_WAIT = 0x1F, // the erased file is being written to the card
    NAVI_FILE_SELECT_STATE_ERASE_DONE_WAIT = 0x23, // shows the result until a button is pressed
    NAVI_FILE_SELECT_STATE_ERASE_RETURN = 0x24 // back to choosing a file
};

// Tuning values of the screen, registered with the HIO debug tool.
struct NaviFileSelectHIO {
    /* 0x00 */ void* vtable;
    /* 0x04 */ s8 childNo; // slot in mDoHIO_root, negative when not registered
    /* 0x08 */ s32 useCount; // screens alive
    /* 0x0C */ u8 unk_0x0C[0x1C];
    /* 0x28 */ f32 fileOffsetY[NAVI_FILE_NUM]; // where the files slide in from
    /* 0x34 */ u8 fileSlideFrames;
    /* 0x38 */ f32 unk_0x38;
    /* 0x3C */ f32 unk_0x3C;
    /* 0x40 */ f32 menuOffsetY; // where the menu entries slide in from
    /* 0x44 */ u8 menuSlideFrames;
    /* 0x48 */ f32 unk_0x48;
    /* 0x4C */ u8 textSlideFrames;
    /* 0x50 */ f32 textOffset; // where the text window slides in from
    /* 0x54 */ f32 answerOffsetY; // where the answers slide in from
    /* 0x58 */ u8 messageFadeFrames; // cross-fade of the two message panes
    /* 0x59 */ u8 fileCursorBlinkFrames;
    /* 0x5A */ u8 fileCursorAlphaMax;
    /* 0x5B */ u8 fileCursorAlphaMin;
    /* 0x5C */ u8 menuCursorBlinkFrames;
    /* 0x5D */ u8 menuCursorAlphaMax;
    /* 0x5E */ u8 menuCursorAlphaMin;
    /* 0x5F */ u8 unk_0x5F[3];
    /* 0x62 */ u8 arrowFrames; // how long each picture of the page arrows stays
    /* 0x64 */ f32 pageOffset; // how far the text window slides when the page changes
    /* 0x68 */ u8 messageWaitFrames; // shortest time a message stays
    /* 0x6A */ s16 unk_0x6A; // start value of NaviFileSelect::unk_0x3E0
    /* 0x6C */ f32 unk_0x6C;
    /* 0x70 */ u8 unk_0x70[4];
}; // size 0x74

// The panes of a file's plate while it isn't chosen. The comments give the names of the first file's.
struct NaviFilePlate {
    /* 0x00 */ J2DPane* pane; // p_k1w1
    /* 0x04 */ J2DPane* unk_0x04; // kami1_00
    /* 0x08 */ J2DPane* unk_0x08; // kiroku1
    /* 0x0C */ J2DPane* unk_0x0C; // kami1_0s
};

// The panes of a file's contents. The comments give the names of the first file's.
struct NaviFileInfo {
    /* 0x00 */ J2DPane* pane; // p_k1w2
    /* 0x04 */ J2DPane* unk_0x04[2]; // kami1_01, kami1_02
    /* 0x0C */ J2DPane* facePanes[3]; // face1_1..face1_3
    /* 0x18 */ J2DPane* noDataPane; // no_data1, a text
    /* 0x1C */ J2DPane* timePane; // jikan_1, a text
    /* 0x20 */ J2DPane* datePane; // data_1, a text
    /* 0x24 */ J2DPane* unk_0x24[4]; // always null
    /* 0x34 */ J2DPane* goodsNumPane; // g_num01, a text
    /* 0x38 */ J2DPane* goodsPane; // goods01
    /* 0x3C */ J2DPane* goodsShadowPane; // g_s01
    /* 0x40 */ J2DPane* faceShadowPanes[3]; // f_s1_1..f_s1_3
};

// The screen where a save file is chosen, copied or erased.
struct NaviFileSelect {
    /* 0x000 */ void* vtable;
    /* 0x004 */ void* archive; // JKRArchive with the layout
    /* 0x008 */ void* drawVtable;
    /* 0x00C */ void* screen; // J2DScreen
    /* 0x010 */ void* message; // writes message texts into the text panes
    /* 0x014 */ void* saveData; // copy of the file being looked at
    /* 0x018 */ J2DPane* unk_0x18; // p_bw
    /* 0x01C */ f32 unk_0x1C; // its x
    /* 0x020 */ f32 unk_0x20; // its y
    /* 0x024 */ u8 unk_0x24; // its alpha
    /* 0x028 */ J2DPane* titlePane; // p_titw
    /* 0x02C */ f32 titleX;
    /* 0x030 */ f32 titleY;
    /* 0x034 */ u8 titleAlpha;
    /* 0x038 */ J2DPane* messagePanes[2]; // t_data01, t_data02; cross-faded
    /* 0x040 */ u8 messageAlphas[2];
    /* 0x044 */ char* messageBuffers[2];
    /* 0x04C */ u8 messageSide; // which message pane of the two is shown
    /* 0x050 */ NaviFilePlate plates[NAVI_FILE_NUM];
    /* 0x080 */ f32 plateX[NAVI_FILE_NUM];
    /* 0x08C */ f32 plateY[NAVI_FILE_NUM];
    /* 0x098 */ u8 plateAlphas[NAVI_FILE_NUM];
    /* 0x09B */ u8 unk_0x9B[9];
    /* 0x0A4 */ J2DPane* fileCursorPane; // p_curw2
    /* 0x0A8 */ f32 fileCursorX;
    /* 0x0AC */ f32 fileCursorY;
    /* 0x0B0 */ NaviFileInfo infos[NAVI_FILE_NUM];
    /* 0x194 */ f32 infoX[NAVI_FILE_NUM];
    /* 0x1A0 */ f32 infoY[NAVI_FILE_NUM];
    /* 0x1AC */ u8 infoAlphas[NAVI_FILE_NUM];
    /* 0x1B0 */ char* noDataBuffers[NAVI_FILE_NUM];
    /* 0x1BC */ char* timeBuffers[NAVI_FILE_NUM];
    /* 0x1C8 */ char* dateBuffers[NAVI_FILE_NUM];
    /* 0x1D4 */ char* goodsNumBuffers[NAVI_FILE_NUM];
    /* 0x1E0 */ u8 unk_0x1E0[0x64];
    /* 0x244 */ u8 unk_0x244[0x140];
    /* 0x384 */ J2DPane* menuCursorPane; // p_curw1
    /* 0x388 */ f32 menuCursorX;
    /* 0x38C */ f32 menuCursorY;
    /* 0x390 */ u8 unk_0x390[0x1C];
    /* 0x3AC */ u8 state; // NaviFileSelectState
    /* 0x3AD */ u8 menuItem;
    /* 0x3AE */ u8 menuCursorFrame; // of its blinking
    /* 0x3AF */ u8 menuCursorFadingIn;
    /* 0x3B0 */ u8 file; // under the cursor
    /* 0x3B1 */ u8 fileCursorFrame; // of its blinking
    /* 0x3B2 */ u8 fileCursorFadingIn;
    /* 0x3B3 */ u8 confirmItem;
    /* 0x3B4 */ u8 unk_0x3B4;
    /* 0x3B5 */ u8 copySource;
    /* 0x3B6 */ u8 copyTarget;
    /* 0x3B8 */ J2DPane* leftArrowPane; // p_Lbw
    /* 0x3BC */ J2DPane* leftArrowPanes[2]; // cur4_1, cur4_2; shown in turn
    /* 0x3C4 */ J2DPane* rightArrowPane; // p_Rbw
    /* 0x3C8 */ J2DPane* rightArrowPanes[2]; // cur3_1, cur3_2; shown in turn
    /* 0x3D0 */ u8 arrowTimer;
    /* 0x3D1 */ u8 arrowSide;
    /* 0x3D2 */ u8 unk_0x3D2;
    /* 0x3D3 */ u8 unk_0x3D3;
    /* 0x3D4 */ u8 unk_0x3D4[4];
    /* 0x3D8 */ s16 frame; // of the current state's animation
    /* 0x3DA */ u8 unk_0x3DA;
    /* 0x3DB */ u8 unk_0x3DB;
    /* 0x3DC */ u8 messageTimer; // frames until a message goes away by itself
    /* 0x3DD */ u8 unk_0x3DD[3];
    /* 0x3E0 */ s32 unk_0x3E0;
    /* 0x3E4 */ u8 unk_0x3E4[NAVI_FILE_NUM];
    /* 0x3E7 */ u8 emptyFiles; // bit for each file
    /* 0x3E8 */ u8 brokenFiles; // bit for each file whose checksum is wrong
    /* 0x3E9 */ u8 unk_0x3E9; // bit for each file
    /* 0x3EC */ u8* cardData; // the save's contents, with all files
};

#endif
#ifndef NAVI_D_FILESELECT_H
#define NAVI_D_FILESELECT_H

#include "types.h"
#include "Navi/d_pon.h" // J2DPane

#define NAVI_FILE_SELECT_FILE_NUM 3
#define NAVI_FILE_SELECT_MENU_NUM 4
#define NAVI_FILE_SELECT_ANSWER_NUM 2
#define NAVI_FILE_SELECT_RECORD_NUM 12

// Tuning values of the file select screen, registered with the HIO debug tool.
struct NaviFileSelectHIO {
    /* 0x00 */ void* vtable;
    /* 0x04 */ s8 childNo; // slot in mDoHIO_root, negative when not registered
    /* 0x08 */ s32 useCount; // screens alive
    /* 0x0C */ u8 unk_0x0C[0x1C];
    /* 0x28 */ f32 fileOffsetY[NAVI_FILE_SELECT_FILE_NUM]; // where the files slide in from
    /* 0x34 */ u8 fileSlideFrames;
    /* 0x38 */ f32 unk_0x38;
    /* 0x3C */ f32 unk_0x3C;
    /* 0x40 */ f32 menuOffsetY; // where the menu entries slide in from
    /* 0x44 */ u8 menuSlideFrames;
    /* 0x48 */ f32 unk_0x48;
    /* 0x4C */ u8 textSlideFrames;
    /* 0x50 */ f32 textOffset; // where the text window slides in from
    /* 0x54 */ f32 answerOffsetY; // where the answers slide in from
    /* 0x58 */ u8 messageFadeFrames; // cross-fade of the two message panes
    /* 0x59 */ u8 fileCursorBlinkFrames;
    /* 0x5A */ u8 fileCursorAlphaMax;
    /* 0x5B */ u8 fileCursorAlphaMin;
    /* 0x5C */ u8 menuCursorBlinkFrames;
    /* 0x5D */ u8 menuCursorAlphaMax;
    /* 0x5E */ u8 menuCursorAlphaMin;
    /* 0x5F */ u8 unk_0x5F[3];
    /* 0x62 */ u8 arrowFrames; // how long each picture of the page arrows stays
    /* 0x64 */ f32 pageOffset; // how far the text window slides when the page changes
    /* 0x68 */ u8 messageWaitFrames; // shortest time a message stays
    /* 0x6A */ s16 unk_0x6A;
    /* 0x6C */ f32 unk_0x6C;
    /* 0x70 */ u8 unk_0x70[4];
}; // size 0x74

// One of the three files, opened out.
struct NaviFileSelectFilePanes {
    /* 0x00 */ J2DPane* windowPane; // p_k1w2
    /* 0x04 */ J2DPane* paperPanes[2]; // kami1_01, kami1_02
    /* 0x0C */ J2DPane* facePanes[3]; // face1_1..face1_3
    /* 0x18 */ J2DPane* noDataPane; // no_data1, shown for an empty file
    /* 0x1C */ J2DPane* timePane; // jikan_1
    /* 0x20 */ J2DPane* datePane; // data_1
    /* 0x24 */ J2DPane* unk_0x24[4]; // always NULL
    /* 0x34 */ J2DPane* goodsNumberPane; // g_num01
    /* 0x38 */ J2DPane* goodsPane; // goods01
    /* 0x3C */ J2DPane* goodsShadowPane; // g_s01
    /* 0x40 */ J2DPane* faceShadowPanes[3]; // f_s1_1..f_s1_3
}; // size 0x4C

// The screen that starts, copies and erases files. The comments give the names of the panes.
struct NaviFileSelect {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ void* screen; // J2DScreen
    /* 0x010 */ void* message; // writes message texts into the text panes
    /* 0x014 */ void* unk_0x14;
    /* 0x018 */ J2DPane* messageWindowPane; // p_bw
    /* 0x01C */ f32 messageWindowX;
    /* 0x020 */ f32 messageWindowY;
    /* 0x024 */ u8 messageWindowAlpha;
    /* 0x028 */ J2DPane* titlePane; // p_titw
    /* 0x02C */ f32 titleX;
    /* 0x030 */ f32 titleY;
    /* 0x034 */ u8 titleAlpha;
    /* 0x038 */ J2DPane* messagePanes[2]; // t_data01, t_data02; cross-faded
    /* 0x040 */ u8 messageAlphas[2];
    /* 0x044 */ char* messageBuffers[2];
    /* 0x04C */ u8 messageSide; // which message pane of the two is shown
    /* 0x050 */ J2DPane* tabPanes[NAVI_FILE_SELECT_FILE_NUM][4]; // p_k1w1, kami1_00, kiroku1, kami1_0s, ...
    /* 0x080 */ f32 tabX[NAVI_FILE_SELECT_FILE_NUM];
    /* 0x08C */ f32 tabY[NAVI_FILE_SELECT_FILE_NUM];
    /* 0x098 */ u8 tabAlphas[NAVI_FILE_SELECT_FILE_NUM];
    /* 0x09B */ u8 unk_0x09B[9];
    /* 0x0A4 */ J2DPane* fileCursorPane; // p_curw2
    /* 0x0A8 */ f32 fileCursorX;
    /* 0x0AC */ f32 fileCursorY;
    /* 0x0B0 */ NaviFileSelectFilePanes filePanes[NAVI_FILE_SELECT_FILE_NUM];
    /* 0x194 */ f32 fileX[NAVI_FILE_SELECT_FILE_NUM];
    /* 0x1A0 */ f32 fileY[NAVI_FILE_SELECT_FILE_NUM];
    /* 0x1AC */ u8 fileAlphas[NAVI_FILE_SELECT_FILE_NUM];
    /* 0x1B0 */ char* noDataBuffers[NAVI_FILE_SELECT_FILE_NUM];
    /* 0x1BC */ char* timeBuffers[NAVI_FILE_SELECT_FILE_NUM];
    /* 0x1C8 */ char* dateBuffers[NAVI_FILE_SELECT_FILE_NUM];
    /* 0x1D4 */ char* goodsNumberBuffers[NAVI_FILE_SELECT_FILE_NUM];
    /* 0x1E0 */ u8 unk_0x1E0[0x48];
    /* 0x228 */ u8 copyPlateColors[2][4]; // RGBA8
    /* 0x230 */ u8 erasePlateColors[2][4]; // RGBA8
    /* 0x238 */ u8 unk_0x238[0xC];
    /* 0x244 */ J2DPane* recordWindowPane; // p_rw
    /* 0x248 */ u8 recordWindowAlpha;
    /* 0x24C */ f32 recordWindowX;
    /* 0x250 */ f32 recordWindowY;
    /* 0x254 */ J2DPane* recordFramePanes[NAVI_FILE_SELECT_RECORD_NUM]; // waku01..waku12
    /* 0x284 */ J2DPane* recordNumberPanes[NAVI_FILE_SELECT_RECORD_NUM]; // s_num01..s_num12
    /* 0x2B4 */ char* recordNumberBuffers[NAVI_FILE_SELECT_RECORD_NUM];
    // Start, copy, erase (kesu) and back (modoru): the window, plate shadow, plate and text of each.
    /* 0x2E4 */ J2DPane* menuPanes[NAVI_FILE_SELECT_MENU_NUM][4]; // p_sw, s_platek, s_plate, t_start, ...
    /* 0x324 */ u8 menuAlphas[NAVI_FILE_SELECT_MENU_NUM];
    /* 0x328 */ f32 menuX[NAVI_FILE_SELECT_MENU_NUM];
    /* 0x338 */ f32 menuY[NAVI_FILE_SELECT_MENU_NUM];
    /* 0x348 */ J2DPane* answerPanes[NAVI_FILE_SELECT_ANSWER_NUM][4]; // p_yw, yplatek, y_plate, t_yes_1, p_nw, ...
    /* 0x368 */ u8 answerAlphas[NAVI_FILE_SELECT_ANSWER_NUM];
    /* 0x36C */ f32 answerX[NAVI_FILE_SELECT_ANSWER_NUM];
    /* 0x374 */ f32 answerY[NAVI_FILE_SELECT_ANSWER_NUM];
    /* 0x37C */ f32 answerCursorX; // of menuCursorPane while it's on the answers
    /* 0x380 */ f32 answerCursorY;
    /* 0x384 */ J2DPane* menuCursorPane; // p_curw1
    /* 0x388 */ f32 menuCursorX;
    /* 0x38C */ f32 menuCursorY;
    /* 0x390 */ J2DPane* textWindowPane; // p_tw
    /* 0x394 */ J2DPane* textPane; // txt_3
    /* 0x398 */ u8 textWindowAlpha;
    /* 0x39C */ char* textBuffer;
    /* 0x3A0 */ f32 textWindowX;
    /* 0x3A4 */ f32 textWindowY;
    /* 0x3A8 */ u8 unk_0x3A8[4];
    /* 0x3AC */ u8 state; // index of the state function to run
    /* 0x3AD */ u8 menuNo; // menu entry under the cursor
    /* 0x3AE */ u8 menuCursorFrame; // of its blinking
    /* 0x3AF */ u8 menuCursorFadingIn;
    /* 0x3B0 */ u8 fileNo; // file under the cursor
    /* 0x3B1 */ u8 fileCursorFrame; // of its blinking
    /* 0x3B2 */ u8 fileCursorFadingIn;
    /* 0x3B3 */ u8 answer; // under the cursor: 0 yes, 1 no
    /* 0x3B4 */ u8 copyTarget; // which of the other files is under the cursor
    /* 0x3B5 */ u8 copyFromFileNo;
    /* 0x3B6 */ u8 copyToFileNo;
    /* 0x3B8 */ J2DPane* leftArrowWindowPane; // p_Lbw, visible when there's a page to the left
    /* 0x3BC */ J2DPane* leftArrowPanes[2]; // cur4_1, cur4_2; shown in turn
    /* 0x3C4 */ J2DPane* rightArrowWindowPane; // p_Rbw
    /* 0x3C8 */ J2DPane* rightArrowPanes[2]; // cur3_1, cur3_2; shown in turn
    /* 0x3D0 */ u8 arrowTimer; // frames until the arrows change pictures
    /* 0x3D1 */ u8 arrowPicture; // which of the two pictures is shown
    /* 0x3D2 */ u8 unk_0x3D2;
    /* 0x3D3 */ u8 unk_0x3D3;
    /* 0x3D4 */ u8 unk_0x3D4[4];
    /* 0x3D8 */ s16 frame; // of the current state's animation
    /* 0x3DA */ u8 unk_0x3DA;
    /* 0x3DB */ u8 unk_0x3DB;
    /* 0x3DC */ u8 waitTimer; // frames until the state may go on
    /* 0x3DD */ u8 unk_0x3DD;
    /* 0x3E0 */ s32 unk_0x3E0;
    /* 0x3E4 */ u8 unk_0x3E4[8];
    /* 0x3EC */ u8* cardData; // the save's contents, with all files
};

#endif
