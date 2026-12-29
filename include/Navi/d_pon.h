#ifndef NAVI_D_PON_H
#define NAVI_D_PON_H

#include "types.h"

#define NAVI_PON_PLAYER_NUM 4

// NaviPonScreen::hitCounts of a player whose panes show crosses instead of hits
#define NAVI_PON_HITS_CROSSED 0xff

// Where the players' results are in lbl_802BB0FC.
#define NAVI_PON_HITS_OFFSET 0x13C // u8, the first byte of a record for each player
#define NAVI_PON_HITS_STRIDE 12
#define NAVI_PON_RESULT_OFFSET 0x16C // u8 of flags for each player

// Those flags. What sets each of them isn't known yet.
#define NAVI_PON_RESULT_FLYING 0x10 // gets a cross and the "flying" pane, probably for a false start
#define NAVI_PON_RESULT_CROSSED 0xA0 // either bit: gets crosses instead of hits

// NaviPonScreen::state: index into the state functions.
enum NaviPonState {
    NAVI_PON_STATE_SLIDE_IN,
    NAVI_PON_STATE_PLAY,
    NAVI_PON_STATE_SLIDE_OUT
};

// The game events (at NAVI_EVENT_OFFSET of lbl_802BB0FC, see Navi/d_envBlend.h) the screen reacts to.
enum NaviPonEvent {
    NAVI_PON_EVENT_CLOSE_0B = 0x0B,
    NAVI_PON_EVENT_CLOSE_46 = 0x46,
    NAVI_PON_EVENT_BEGIN_ROUND = 0x47,
    NAVI_PON_EVENT_SET_SIGNS = 0x48,
    NAVI_PON_EVENT_SHOW_MARKS = 0x4B,
    NAVI_PON_EVENT_REVEAL_SIGNS = 0x4E,
    NAVI_PON_EVENT_ROUND_RESULT = 0xBE
};

// What to do with a pane's alpha while it slides.
enum NaviPonFade {
    NAVI_PON_FADE_IN,
    NAVI_PON_FADE_OUT,
    NAVI_PON_FADE_NONE
};

// How a slide's rate follows its time t, which goes from 0 to 1.
enum NaviPonCurve {
    NAVI_PON_CURVE_SQUARE, // t * t
    NAVI_PON_CURVE_SQRT,
    NAVI_PON_CURVE_LINEAR,
    NAVI_PON_CURVE_3, // 2 * (2 * t - 1) - 1
    NAVI_PON_CURVE_4, // square of the sine table over 0x8000 * t
    NAVI_PON_CURVE_5 // the same over 0xFFFF * t
};

// JGeometry::TBox2f, as plain floats.
struct NaviBox {
    /* 0x00 */ f32 left;
    /* 0x04 */ f32 top;
    /* 0x08 */ f32 right;
    /* 0x0C */ f32 bottom;
};

// J2DPane, as far as the screens use it.
class J2DPane {
public:
    /* 0x08 */ virtual ~J2DPane();
    /* 0x0C */ virtual u16 getTypeID();
    /* 0x10 */ virtual void move(f32 x, f32 y);
    /* 0x14 */ virtual void add(f32 x, f32 y);
    /* 0x18 */ virtual void resize(f32 width, f32 height);
    /* 0x1C */ virtual void vfunc_1C();
    /* 0x20 */ virtual void vfunc_20();
    /* 0x24 */ virtual void setAlpha(s32 alpha);
    /* 0x28 */ virtual void vfunc_28();
    /* 0x2C */ virtual void calcMtx();

    /* 0x04 */ u8 unk_0x04[0x1C];
    /* 0x20 */ NaviBox bounds; // relative to the parent pane
    /* 0x30 */ u8 unk_0x30[0x80];
    /* 0xB0 */ u8 visible;
    /* 0xB1 */ u8 unk_0xB1;
    /* 0xB2 */ u8 alpha;
    /* 0xB3 */ u8 unk_0xB3[0x19];
    /* 0xCC */ f32 scaleX;
    /* 0xD0 */ f32 scaleY;
};

// Tuning values of the "pon.blo" screen, registered with the HIO debug tool.
struct NaviPonHIO {
    /* 0x00 */ void* vtable;
    /* 0x04 */ s8 childNo; // slot in mDoHIO_root, negative when not registered
    /* 0x08 */ s32 useCount; // screens alive
    /* 0x0C */ f32 playerStartOffsetY; // where the player panes slide in from
    /* 0x10 */ u8 playerDelay; // frames between one player pane and the next
    /* 0x11 */ u8 playerSlideFrames;
    /* 0x12 */ u8 titleSlideFrames;
    /* 0x14 */ f32 titleStartOffsetX; // where the title pane slides in from
    /* 0x18 */ u8 signInterval; // frames between one sign and the next
};

// The four-player screen laid out by "pon.blo". The comments give the names of the panes.
struct NaviPonScreen {
    /* 0x000 */ void* vtable;
    /* 0x004 */ void* archive; // JKRArchive with the layout and its animations
    /* 0x008 */ void* drawVtable;
    /* 0x00C */ void* screen; // J2DScreen
    /* 0x010 */ void* unk_0x10; // set by the owner
    /* 0x014 */ J2DPane* titlePane; // p_titlew
    /* 0x018 */ u8 titleAlpha;
    /* 0x01C */ f32 titleX;
    /* 0x020 */ f32 titleY;
    /* 0x024 */ void* numberPane; // number01
    /* 0x028 */ J2DPane* playerPanes[NAVI_PON_PLAYER_NUM]; // p_1w..p_4w
    /* 0x038 */ u8 playerAlphas[NAVI_PON_PLAYER_NUM];
    /* 0x03C */ f32 playerX[NAVI_PON_PLAYER_NUM];
    /* 0x04C */ f32 playerY[NAVI_PON_PLAYER_NUM];
    /* 0x05C */ void* wakuPanes[NAVI_PON_PLAYER_NUM][4]; // waku1_4, waku1_1..waku1_3, ...
    /* 0x09C */ void* unk_0x9C; // J2DAnmBase
    /* 0x0A0 */ s32 unk_0xA0; // its frame
    /* 0x0A4 */ u32 wakuColors0[NAVI_PON_PLAYER_NUM][4]; // RGBA8
    /* 0x0E4 */ u32 wakuColors1[NAVI_PON_PLAYER_NUM][4]; // RGBA8
    /* 0x124 */ void* linkPanes[NAVI_PON_PLAYER_NUM]; // link1..link4
    /* 0x134 */ void* linkAnm; // J2DAnmBase
    /* 0x138 */ s32 linkAnmFrame;
    /* 0x13C */ void* jikanPanes[NAVI_PON_PLAYER_NUM][4]; // jikan1_1, jikan1_3..jikan1_5, ...
    /* 0x17C */ J2DPane* signPanes[NAVI_PON_PLAYER_NUM][4];
    /* 0x1BC */ J2DPane* atariPanes[NAVI_PON_PLAYER_NUM][4]; // atari1_1..atari4_4, the hits
    /* 0x1FC */ J2DPane* batuPanes[NAVI_PON_PLAYER_NUM][5]; // batu1_1..batu4_5, the crosses: [0] is always shown, with [roundLength]
    /* 0x24C */ J2DPane* flyingPanes[NAVI_PON_PLAYER_NUM]; // flying1..flying4
    /* 0x25C */ void* flyingAnm; // J2DAnmBase
    /* 0x260 */ s32 flyingAnmFrame;
    /* 0x264 */ u8 state; // index of the state function to run
    /* 0x265 */ u8 playFlyingAnm;
    /* 0x266 */ u8 playLinkAnm;
    /* 0x267 */ u8 revealingSigns; // the players' signs are appearing one after the other
    /* 0x268 */ u8 showMarks; // the players' hits and crosses are being shown
    /* 0x269 */ u8 unk_0x269;
    /* 0x26A */ u8 roundLength; // copy of the s32 at 0x130 of lbl_802BB0FC, at most 4
    /* 0x26B */ u8 nextSign; // which of each player's signs appears next
    /* 0x26C */ u8 unk_0x26C;
    /* 0x26D */ u8 slideFrame; // frame of the slide-in, shared by title and players
    /* 0x26E */ s8 linkNo; // link pane to animate, -1 for none
    /* 0x26F */ u8 hasSign[NAVI_PON_PLAYER_NUM][4]; // set for the first roundLength signs
    /* 0x27F */ u8 hitCounts[NAVI_PON_PLAYER_NUM]; // NAVI_PON_HITS_CROSSED for a player who got the crosses
    /* 0x283 */ u8 titleSliding;
    /* 0x284 */ u8 titleSlideDone;
    /* 0x285 */ u8 signTimer; // frames until the next sign appears
    /* 0x286 */ u8 finished; // tells the owner to move on
    /* 0x287 */ u8 roundBegun; // the screen has been reset for the round
}; // size 0x288

#endif
