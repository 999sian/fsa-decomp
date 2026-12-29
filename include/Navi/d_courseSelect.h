#ifndef NAVI_D_COURSESELECT_H
#define NAVI_D_COURSESELECT_H

#include "types.h"
#include "Navi/d_com_inf_game.h"
#include "Navi/d_pon.h" // J2DPane

// The courses are laid out in a grid; a cell is column + row * NAVI_COURSE_COLUMN_NUM.
#define NAVI_COURSE_COLUMN_NUM 4
#define NAVI_COURSE_ROW_NUM 3
#define NAVI_COURSE_NUM 12

// Low bits of NaviGameInfo::lastCourse, the cell of the course chosen last.
#define NAVI_LAST_COURSE_CELL_MASK 0xF

// Index of the state function to run.
enum NaviCourseSelectState {
    NAVI_COURSE_SELECT_STATE_OPEN,
    NAVI_COURSE_SELECT_STATE_NEW_COURSE_FADE_IN,
    NAVI_COURSE_SELECT_STATE_2,
    NAVI_COURSE_SELECT_STATE_WAIT_PLAYERS,
    NAVI_COURSE_SELECT_STATE_SELECT, // reads the controllers
    NAVI_COURSE_SELECT_STATE_DECIDE_WAIT,
    NAVI_COURSE_SELECT_STATE_FINISH,
    NAVI_COURSE_SELECT_STATE_7,
    NAVI_COURSE_SELECT_STATE_IDLE, // does nothing
    NAVI_COURSE_SELECT_STATE_RESUME,
    NAVI_COURSE_SELECT_STATE_10,
    NAVI_COURSE_SELECT_STATE_11,
    NAVI_COURSE_SELECT_STATE_12,
    NAVI_COURSE_SELECT_STATE_13,
    NAVI_COURSE_SELECT_STATE_14,
    NAVI_COURSE_SELECT_STATE_15,
    NAVI_COURSE_SELECT_STATE_16,
    NAVI_COURSE_SELECT_STATE_17,
    NAVI_COURSE_SELECT_STATE_18,
    NAVI_COURSE_SELECT_STATE_19,
    NAVI_COURSE_SELECT_STATE_20,
    NAVI_COURSE_SELECT_STATE_21
};

// Tuning values of the "corse_select.blo" screen.
struct NaviCourseSelectHIO {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ u8 fadeFrames; // cross-fade to another course; the info takes half of it per side
    /* 0x10 */ f32 selectedScale; // of the course under the cursor
    /* 0x14 */ u8 unk_0x14;
    /* 0x18 */ f32 unk_0x18;
    /* 0x1C */ u8 unk_0x1C;
    /* 0x20 */ f32 unk_0x20;
    /* 0x24 */ u8 unk_0x24;
    /* 0x28 */ f32 unk_0x28;
    /* 0x2C */ f32 infoOffset; // where the info slides out to and in from
    /* 0x30 */ u8 unk_0x30[4];
    /* 0x34 */ u8 newCourseFadeFrames;
    /* 0x36 */ s16 voiceWaitFrames; // on a course before deciding repeats its voice
    /* 0x38 */ u8 unk_0x38[0xC];
    /* 0x44 */ u8 unk_0x44;
    /* 0x45 */ u8 stateWaitFrames;
};

// The screen where the course is chosen, laid out by "corse_select.blo" (d_courseSelect.cpp).
// Things there are two of are cross-faded: one side shows the old course, the other the new one.
struct NaviCourseSelect {
    /* 0x000 */ void* archive; // JKRArchive with the layout and its animations
    /* 0x004 */ void* drawVtable;
    /* 0x008 */ void* screen; // J2DScreen
    /* 0x00C */ void* message; // writes message texts into the text panes
    /* 0x010 */ u8 unk_0x10[0x10];
    /* 0x020 */ J2DPane* titlePane; // p_titw
    /* 0x024 */ u8 titleAlpha;
    /* 0x028 */ f32 titleX;
    /* 0x02C */ f32 titleY;
    /* 0x030 */ J2DPane* cursorPane; // on the courses
    /* 0x034 */ f32 cursorX;
    /* 0x038 */ f32 cursorY;
    /* 0x03C */ J2DPane* menuCursorPane; // on the menu
    /* 0x040 */ f32 menuCursorX;
    /* 0x044 */ f32 menuCursorY;
    /* 0x048 */ J2DPane* unk_0x48; // hidden while there is only one course
    /* 0x04C */ J2DPane* unk_0x4C; // hidden while there is only one course
    /* 0x050 */ u8 menuLast; // last menu item that can be chosen
    /* 0x051 */ u8 openCourseNum;
    /* 0x054 */ u8 unk_0x54[4];
    /* 0x058 */ void* cursorAnm; // J2DAnmBase
    /* 0x05C */ s32 cursorAnmFrame;
    /* 0x060 */ u8 onMenu; // the cursor is on the menu, not on the courses
    /* 0x064 */ J2DPane* namePanes[2];
    /* 0x06C */ u8 unk_0x6C[4];
    /* 0x070 */ char* nameBuffers[2];
    /* 0x078 */ J2DPane* mapPanes[2]; // enlarged map of the course
    /* 0x080 */ u8 unk_0x80[0x34];
    /* 0x0B4 */ J2DPane* unk_0xB4[NAVI_COURSE_NUM]; // colored by whether the course is open
    /* 0x0E4 */ J2DPane* coursePanes[NAVI_COURSE_NUM]; // shown for open courses
    /* 0x114 */ J2DPane* courseSubPanes[NAVI_COURSE_NUM]; // shown and scaled with coursePanes
    /* 0x144 */ J2DPane* lockedPanes[NAVI_COURSE_NUM - 1]; // from cell 1 on
    /* 0x170 */ u8 courseAlphas[NAVI_COURSE_NUM];
    /* 0x17C */ u8 courseSubAlphas[NAVI_COURSE_NUM];
    /* 0x188 */ J2DPane* unk_0x188[2];
    /* 0x190 */ u8 unk_0x190[4];
    /* 0x194 */ char* unk_0x194[2]; // text buffers of unk_0x188
    /* 0x19C */ J2DPane* unk_0x19C; // over a course that was just opened
    /* 0x1A0 */ f32 unk_0x1A0; // its x
    /* 0x1A4 */ f32 unk_0x1A4; // its y
    /* 0x1A8 */ void* unk_0x1A8; // its J2DAnmBase
    /* 0x1AC */ s32 unk_0x1AC; // frame of the animation
    /* 0x1B0 */ J2DPane* unk_0x1B0;
    /* 0x1B4 */ J2DPane* unk_0x1B4; // shown instead of unk_0x1B0
    /* 0x1B8 */ void* unk_0x1B8; // J2DAnmBase of both
    /* 0x1BC */ s32 unk_0x1BC; // frame of the animation
    /* 0x1C0 */ J2DPane* infoPane;
    /* 0x1C4 */ u8 unk_0x1C4[0x1A4];
    /* 0x368 */ u32 unk_0x368[4]; // RGBA8, two colors for each kind of open course
    /* 0x378 */ s32 state; // NaviCourseSelectState
    /* 0x37C */ u8 frame; // of the current state's animation
    /* 0x37D */ u8 mapSide; // which map and name of the two is shown
    /* 0x37E */ u8 mapFading; // cross-fading to the other side
    /* 0x37F */ u8 mapFadeFrame;
    /* 0x380 */ u8 infoFadingIn; // the old info is out, the new one comes in
    /* 0x381 */ u8 infoSide; // which info of the two is shown
    /* 0x382 */ u8 infoFading;
    /* 0x383 */ u8 infoFadeFrame;
    /* 0x384 */ u8 nextInfoHidden; // the course under the cursor isn't open
    /* 0x385 */ u8 infoHidden;
    /* 0x386 */ u8 menuItem;
    /* 0x387 */ u8 column;
    /* 0x388 */ u8 row;
    /* 0x389 */ u8 unk_0x389;
    /* 0x38A */ u8 cursorMoved; // the course's voice was played since the screen opened
    /* 0x38C */ f32 columnWidth;
    /* 0x390 */ f32 rowHeight;
    /* 0x394 */ s32 voiceTimer; // frames since the course's voice
    /* 0x398 */ u8 newCourseOpened;
    /* 0x399 */ u8 unk_0x399;
    /* 0x39A */ u8 restoreCursor; // go back to the last course when the screen is reset
    /* 0x39B */ u8 unk_0x39B;
    /* 0x39C */ u8 unk_0x39C;
    /* 0x39D */ u8 unk_0x39D; // unk_0x39B and unk_0x39C were set when the screen opened
    /* 0x39E */ u8 waitTimer;
    /* 0x39F */ u8 nextResult;
    /* 0x3A0 */ u8 result; // tells the owner what was chosen, 0 for nothing yet
    /* 0x3A1 */ u8 unk_0x3A1;
    /* 0x3A2 */ u8 unk_0x3A2;
    /* 0x3A3 */ u8 unk_0x3A3;
    /* 0x3A4 */ void* emitter; // JPABaseEmitter
}; // size 0x3A8

#endif
#ifndef NAVI_D_COURSESELECT_H
#define NAVI_D_COURSESELECT_H

#include "types.h"
#include "Navi/d_kankyo_wether.h" // NaviJPABaseEmitter

// The course select screen (the game's d_courseSelect.cpp): a 4x3 grid of maps
// laid out in corse_select.blo.

// A JSystem object that is only deleted here.
struct NaviCselObject {
    virtual void destroy(int freeMemory); // 0x08, the destructor
};

// JKRArchive: the virtual functions, in vtable order (JSystem/JKernel/JKRFileLoader.h).
struct NaviCselArchive {
    virtual void destroy();           // 0x08, the destructor
    virtual void unmount();           // 0x0C
    virtual void becomeCurrent();     // 0x10
    virtual void getResource();       // 0x14, by path
    virtual void getTypedResource();  // 0x18, by type and name
    virtual void readResource();      // 0x1C, by path
    virtual void readTypedResource(); // 0x20, by type and name
    virtual void removeResourceAll(); // 0x24
};

struct NaviCourseSelect {
    /* 0x000 */ NaviCselArchive* archive;
    /* 0x004 */ u8 unk_0x004[4];
    /* 0x008 */ NaviCselObject* screen; // J2DScreen, from corse_select.blo
    /* 0x00C */ u8 unk_0x00C[0x4C];
    /* 0x058 */ NaviCselObject* cursorAnm; // J2DAnmBase, moves with cursorAnmFrame
    /* 0x05C */ s32 cursorAnmFrame;
    /* 0x060 */ u8 unk_0x060[0x148];
    /* 0x1A8 */ NaviCselObject* paneAnm; // J2DAnmBase, moves with paneAnmFrame
    /* 0x1AC */ s32 paneAnmFrame;
    /* 0x1B0 */ u8 unk_0x1B0[0x1F4];
    /* 0x3A4 */ NaviJPABaseEmitter* emitter; // may be null
};

#endif
