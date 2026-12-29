#ifndef NAVI_D_COM_INF_GAME_H
#define NAVI_D_COM_INF_GAME_H

#include "types.h"
#include "Navi/d_drawlist.h"
#include "Navi/d_resorce.h"

#define NAVI_WINDOW_MAX 1
#define NAVI_CAMERA_MAX 1

// dDlst_window_c: a view of the 3D scene on the screen.
struct NaviWindow {
    /* 0x00 */ u8 unk_0x00[0x28];
    /* 0x28 */ s8 cameraID; // index into NaviPlayInfo::cameraInfo
    /* 0x29 */ u8 unk_0x29[3];
}; // size 0x2C

// dComIfG_camera_info_class
struct NaviCameraInfo {
    /* 0x00 */ void* camera; // camera_class*
    /* 0x04 */ u8 unk_0x04[0x30];
}; // size 0x34

// dComIfG_play_c: the state of the running scene.
struct NaviPlayInfo {
    /* 0x00 */ u8 unk_0x00[0x10];
    /* 0x10 */ NaviWindow window[NAVI_WINDOW_MAX];
    /* 0x3C */ u8 unk_0x3C[0x20];
    /* 0x5C */ NaviCameraInfo cameraInfo[NAVI_CAMERA_MAX];
    /* 0x90 */ u8 windowNum; // 0 while there is no camera
    /* 0x91 */ u8 unk_0x91[0xB];
}; // size 0x9C

// The global game info (dComIfG_inf_c), as far as it is known.
struct NaviGameInfo {
    /* 0x0000 */ u8 unk_0x0000[0xC];
    /* 0x000C */ u16 openCourses; // bit for each course number
    /* 0x000E */ u8 unk_0x000E[0x3E6];
    /* 0x03F4 */ u32 unk_0x03F4; // flags
    /* 0x03F8 */ u8 unk_0x03F8[4];
    /* 0x03FC */ u8 lastCourse;
    /* 0x03FD */ u8 unk_0x03FD[0xF73];
    /* 0x1370 */ u8 saveFile; // index of the file being played
    /* 0x1371 */ u8 unk_0x1371;
    /* 0x1372 */ u8 noCard; // playing without a save on the memory card
    /* 0x1373 */ u8 unk_0x1373[0x15];
    /* 0x1388 */ NaviPlayInfo play;
    /* 0x1424 */ NaviDrawList drawList;
    /* 0x21DC */ u8 unk_0x21DC[0x24];
    /* 0x2200 */ dRes_control_c resControl;
    /* 0x3400 */ u8 unk_0x3400[0x40];
    /* 0x3440 */ u32 playerMask; // bit for each player taking part
    /* 0x3444 */ u32 activePlayerMask; // the players whose answers are waited for
    /* 0x3448 */ u32 startPlayerMask; // copy of playerMask taken when the round is set up
    /* 0x344C */ u8 resetStarted; // the game is ending for a reset of the console
};

#endif
