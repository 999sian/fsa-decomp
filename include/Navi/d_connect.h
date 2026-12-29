#ifndef NAVI_D_CONNECT_H
#define NAVI_D_CONNECT_H

#include "types.h"
#include "Navi/d_pon.h" // J2DPane

// What to do with a pane's alpha while it slides.
enum NaviConnectFade {
    NAVI_CONNECT_FADE_IN,
    NAVI_CONNECT_FADE_OUT,
    NAVI_CONNECT_FADE_NONE
};

// Steps of the screen, in the order of its state functions.
enum NaviConnectState {
    NAVI_CONNECT_STATE_OPEN,
    NAVI_CONNECT_STATE_WAIT, // for the players' buttons
    NAVI_CONNECT_STATE_CLOSE,
    NAVI_CONNECT_STATE_REOPEN, // goes straight back to waiting
    NAVI_CONNECT_STATE_RESET_VOICE, // the voice line finishes before the fade-out
    NAVI_CONNECT_STATE_RESET_FADE,
    NAVI_CONNECT_STATE_RESET,
    NAVI_CONNECT_STATE_END
};

// Tuning values of the "connect.blo" screen, registered with the HIO debug tool.
struct NaviConnectHIO {
    /* 0x00 */ void* vtable;
    /* 0x04 */ s8 childNo; // slot in mDoHIO_root, negative when not registered
    /* 0x08 */ s32 useCount; // screens alive
    /* 0x0C */ u8 scrollSlideFrames;
    /* 0x10 */ f32 scrollOffsetY; // where the scroll slides in from and out to
    /* 0x14 */ u8 slideDelay; // frames between the two slides
    /* 0x15 */ u8 paperSlideFrames;
    /* 0x18 */ f32 paperOffsetX; // where the paper slides in from and out to
}; // size 0x1C

// The connection check screen laid out by "connect.blo": it shows how to connect the GBAs.
// The comments give the names of the panes. Each group of panes moves with its first one.
struct NaviConnectScreen {
    /* 0x000 */ void* vtable;
    /* 0x004 */ void* archive; // JKRArchive with the layout and its animation
    /* 0x008 */ void* drawVtable;
    /* 0x00C */ void* screen; // J2DScreen
    /* 0x010 */ void* message; // writes message texts into the text panes
    /* 0x014 */ void* unk_0x14; // set by the owner; holds a pane shown while waiting
    /* 0x018 */ J2DPane* paperPane; // kami13
    /* 0x01C */ f32 paperX;
    /* 0x020 */ f32 paperY;
    /* 0x024 */ u8 paperAlpha;
    /* 0x028 */ J2DPane* scrollPanes[11]; // maki_k03..maki_k00, maki04..maki00, mode_fk, mode_f
    /* 0x054 */ f32 scrollX;
    /* 0x058 */ f32 scrollY;
    /* 0x05C */ u8 scrollAlphas[11];
    /* 0x068 */ J2DPane* titlePanes[7]; // s_kami04..s_kami00, stitle_f, stitlefk
    /* 0x084 */ f32 titleX;
    /* 0x088 */ f32 titleY;
    /* 0x08C */ u8 titleAlphas[7];
    /* 0x094 */ J2DPane* cubePanes[5]; // con_sita, cube_c_k, cube_con, x, k_txt
    /* 0x0A8 */ f32 cubeX;
    /* 0x0AC */ f32 cubeY;
    /* 0x0B0 */ u8 cubeAlphas[5];
    /* 0x0B8 */ J2DPane* cablePanes[10]; // cube2, cube1, cable4_2, cable4_1..cable1_2, cable1_1
    /* 0x0E0 */ J2DPane* gbaPanes[4][5]; // agb_04k, agb_04, light_04, lump_04, ok_04, agb_03k, ...
    /* 0x130 */ f32 cableX;
    /* 0x134 */ f32 cableY;
    /* 0x138 */ u8 cableAlphas[30]; // of cablePanes, then gbaPanes
    /* 0x158 */ void* connectAnm; // J2DAnmBase
    /* 0x15C */ s32 connectAnmFrame;
    /* 0x160 */ J2DPane* connectPanes[9]; // null00, cable4_3..cable1_3, connect4..connect1
    /* 0x184 */ f32 connectX;
    /* 0x188 */ f32 connectY;
    /* 0x18C */ u8 connectAlphas[9];
    /* 0x196 */ u16 slideFrame; // of the slide in or out, shared by paper and scroll
    /* 0x198 */ u8 waitTimer;
    /* 0x199 */ u8 unk_0x199; // hides the pane of unk_0x14
    /* 0x19A */ u8 state; // NaviConnectState, index of the state function to run
    /* 0x19B */ u8 result; // for the owner: 1 when closed, 2 when cancelled
    /* 0x19C */ u8 event; // for the owner, cleared every frame: 2 when ready for input
};

#endif
