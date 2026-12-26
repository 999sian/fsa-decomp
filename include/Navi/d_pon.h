#ifndef NAVI_D_PON_H
#define NAVI_D_PON_H

#include "types.h"

#define NAVI_PON_PLAYER_NUM 4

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
    /* 0x18 */ u8 unk_0x18;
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
    /* 0x17C */ void* unk_0x17C[NAVI_PON_PLAYER_NUM][4];
    /* 0x1BC */ void* atariPanes[NAVI_PON_PLAYER_NUM][4]; // atari1_1..atari4_4
    /* 0x1FC */ void* batuPanes[NAVI_PON_PLAYER_NUM][5]; // batu1_1..batu4_5
    /* 0x24C */ void* flyingPanes[NAVI_PON_PLAYER_NUM]; // flying1..flying4
    /* 0x25C */ void* flyingAnm; // J2DAnmBase
    /* 0x260 */ s32 flyingAnmFrame;
    /* 0x264 */ u8 state; // index of the state function to run
    /* 0x265 */ u8 playFlyingAnm;
    /* 0x266 */ u8 playLinkAnm;
    /* 0x267 */ u8 unk_0x267;
    /* 0x268 */ u8 unk_0x268;
    /* 0x269 */ u8 unk_0x269;
    /* 0x26A */ u8 unk_0x26A;
    /* 0x26B */ u8 unk_0x26B;
    /* 0x26C */ u8 unk_0x26C;
    /* 0x26D */ u8 slideFrame; // frame of the slide-in, shared by title and players
    /* 0x26E */ s8 linkNo; // link pane to animate, -1 for none
    /* 0x26F */ u8 unk_0x26F[NAVI_PON_PLAYER_NUM][4];
    /* 0x27F */ u8 unk_0x27F[4];
    /* 0x283 */ u8 titleSliding;
    /* 0x284 */ u8 titleSlideDone;
    /* 0x285 */ u8 unk_0x285;
    /* 0x286 */ u8 finished; // tells the owner to move on
    /* 0x287 */ u8 unk_0x287;
}; // size 0x288

#endif
