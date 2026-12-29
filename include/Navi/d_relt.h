#ifndef NAVI_D_RELT_H
#define NAVI_D_RELT_H

#include "types.h"
#include "Navi/d_pon.h" // J2DPane

// Particle shown over the twinkling pane.
#define NAVI_RELT_TWINKLE_PARTICLE 0x14
// Particle shown over the sparkling window.
#define NAVI_RELT_SPARKLE_PARTICLE 0x10

// Sound effects.
#define NAVI_RELT_SE_SLIDE_IN 0x9A
#define NAVI_RELT_SE_SLIDE_OUT 0x9C
#define NAVI_RELT_SE_SPARKLE 0xB7
// Played for the place reached in the ranking.
#define NAVI_RELT_SE_RANK_6_7 0xE3
#define NAVI_RELT_SE_RANK_8_10 0xE4
#define NAVI_RELT_SE_RANK_1 0xE5
#define NAVI_RELT_SE_RANK_2_3 0xE6
#define NAVI_RELT_SE_RANK_4_5 0xE7
#define NAVI_RELT_SE_RANK_NONE 0xED // not in the ranking

// What to do with a pane's alpha while it slides.
enum NaviReltFade {
    NAVI_RELT_FADE_IN,
    NAVI_RELT_FADE_OUT,
    NAVI_RELT_FADE_NONE
};

// Index of the state function to run, as far as the states are known.
enum NaviReltState {
    NAVI_RELT_STATE_NONE = 0x00, // waits for the owner to start something
    NAVI_RELT_STATE_SPARKLE_WAIT = 0x0E, // the sparkling window sparkles for a while
    NAVI_RELT_STATE_TARGET_COUNT_VOICE = 0x1D // the navigator comments on the number of targets
};

// Number of targets in the whole game.
#define NAVI_RELT_TARGET_MAX 100

// What the symbols that still have placeholder names are:
//   fn_800E46F4   state: the number of targets slides in
//   fn_800E47B4   state NAVI_RELT_STATE_TARGET_COUNT_VOICE
//   fn_800ECFD0   slides targetCountPane for one frame (frame, frames, NaviPonCurve, NaviReltFade, from, to);
//                 returns 1 once the slide is over
//   fn_800E5084   state: the sparkling window slides in
//   fn_800E513C   state NAVI_RELT_STATE_SPARKLE_WAIT
//   fn_800E51D0   state: the sparkling window slides out
//   fn_800E53A0   creates the particle over sparklePane
//   fn_800ED0E8   fn_800ECFD0 for sparkleWindowPane
//   fn_800EA4BC   plays the sound effect for the place reached in the ranking
//   fn_8002F358   plays a sound effect (number, offset added to the sound's value from NaviAudio_getSeHandle)
//   lbl_802C57D4  the screen's NaviReltHIO
//   lbl_802BB0FC  the NaviPlayInfo (Navi/d_naviMap.h)
//   lbl_80301058  0.0f

// Set in the flags at 0x100 of lbl_802BB0FC when the screen is done with a step.
#define NAVI_RELT_DONE_SCORE_CLOSE 0x20 // the score window and board have slid out

// Tuning values of the screen, registered with the HIO debug tool.
struct NaviReltHIO {
    /* 0x00 */ void* vtable;
    /* 0x04 */ s8 childNo; // slot in mDoHIO_root, negative when not registered
    /* 0x08 */ s32 useCount; // screens alive
    /* 0x0C */ f32 windowOffset; // where the windows slide in from and out to
    /* 0x10 */ u8 windowSlideFrames;
    /* 0x14 */ f32 unk_0x14;
    /* 0x18 */ u8 targetCountSlideFrames;
    /* 0x1C */ f32 unk_0x1C;
    /* 0x20 */ f32 targetCountOffset; // the same for the number of targets
    /* 0x24 */ f32 sparkleWindowOffset; // the same for the sparkling window
    /* 0x28 */ u8 sparkleWindowSlideFrames;
    /* 0x2C */ f32 unk_0x2C;
    /* 0x30 */ u8 unk_0x30;
    /* 0x34 */ f32 scoreBoardOffset; // the same for the score board
    /* 0x38 */ u8 scoreBoardSlideFrames;
    /* 0x3C */ f32 unk_0x3C;
    /* 0x40 */ u8 unk_0x40[0x4E];
    /* 0x8E */ s16 sparkleFrames; // how long the sparkling window sparkles
    /* 0x90 */ u8 unk_0x90[3];
    /* 0x93 */ u8 targetCountVoiceDelay; // frames around the voice line about the number of targets
    /* 0x94 */ u8 unk_0x94[8];
}; // size 0x9C

// The results screen, as far as it is known. "dRelt" is the game's own name (RTTI: dRelt_HIO_c).
// The comments give the names of the panes.
struct NaviReltScreen {
    /* 0x000 */ void* vtable;
    /* 0x004 */ void* archive; // JKRArchive with the layouts
    /* 0x008 */ void* unk_0x008;
    /* 0x00C */ void* scoreBoardScreen; // J2DScreen
    /* 0x010 */ u8 unk_0x010[0xC];
    /* 0x01C */ void* unk_0x1C; // J2DScreen with the twinkling pane
    /* 0x020 */ u8 unk_0x020[0xC];
    /* 0x02C */ void* scoreScreen; // J2DScreen
    /* 0x030 */ u8 unk_0x030[0x24];
    /* 0x054 */ J2DPane* scoreBoardPane; // p_score6, in scoreBoardScreen
    /* 0x058 */ f32 scoreBoardX;
    /* 0x05C */ f32 scoreBoardY;
    /* 0x060 */ u8 scoreBoardAlpha;
    /* 0x064 */ u8 unk_0x064[0x94];
    /* 0x0F8 */ J2DPane* scoreWindowPane; // p_bw, in scoreScreen
    /* 0x0FC */ f32 scoreWindowX;
    /* 0x100 */ f32 scoreWindowY;
    /* 0x104 */ u8 scoreWindowAlpha;
    /* 0x108 */ u8 unk_0x108[0x214];
    /* 0x31C */ J2DPane* tgetWindowPane; // p_tgetw, in scoreScreen
    /* 0x320 */ f32 tgetWindowX;
    /* 0x324 */ f32 tgetWindowY;
    /* 0x328 */ u8 tgetWindowAlpha;
    /* 0x329 */ u8 unk_0x329[7];
    /* 0x330 */ void* iconAnm; // J2DAnmBase of the key, com and tri panes
    /* 0x334 */ s32 iconAnmFrame;
    /* 0x338 */ void* unk_0x338; // J2DAnmBase
    /* 0x33C */ s32 unk_0x33C; // its frame
    /* 0x340 */ u8 unk_0x340; // 1 while it plays
    /* 0x341 */ u8 playIconAnm;
    /* 0x342 */ u8 unk_0x342[0x42];
    /* 0x384 */ J2DPane* sparkleWindowPane; // the window around sparklePane, in the screen at 0x014
    /* 0x388 */ u8 sparkleWindowAlpha;
    /* 0x38C */ f32 sparkleWindowX;
    /* 0x390 */ f32 sparkleWindowY;
    /* 0x394 */ u8 unk_0x394[0x10];
    /* 0x3A4 */ J2DPane* sparklePane; // where the particle appears once the window is in
    /* 0x3A8 */ u8 unk_0x3A8[4];
    /* 0x3AC */ void* sparkleAnm; // J2DAnmBase
    /* 0x3B0 */ s32 sparkleAnmFrame;
    /* 0x3B4 */ u8 unk_0x3B4[8];
    /* 0x3BC */ u8 sparkleOn; // the animation and particle are running
    /* 0x3BD */ u8 unk_0x3BD[0x1D7];
    /* 0x594 */ J2DPane* targetCountPane; // how many targets were collected
    /* 0x598 */ J2DPane* targetCountTensPane;
    /* 0x59C */ J2DPane* targetCountOnesPane;
    /* 0x5A0 */ J2DPane* twinklePane; // shown instead of the digits once every target is collected
    /* 0x5A4 */ J2DPane* unk_0x5A4; // shown along with twinklePane
    /* 0x5A8 */ u8 targetCountAlpha;
    /* 0x5AC */ f32 twinkleX; // position of targetCountPane; added to twinklePane's bounds
    /* 0x5B0 */ f32 twinkleY;
    /* 0x5B4 */ u8 unk_0x5B4[0x20];
    /* 0x5D4 */ void* twinkleAnm; // J2DAnmBase
    /* 0x5D8 */ s32 twinkleAnmFrame;
    /* 0x5DC */ u8 twinkleOn;
    /* 0x5DD */ u8 twinkleStarted; // the particles of this round were created
    /* 0x5DE */ u16 twinkleWait;   // frames until the next round
    /* 0x5E0 */ u8 unk_0x5E0[0x48A];
    /* 0xA6A */ s8 rank; // place reached in the ranking, from 0; 10 and up when not in it
    /* 0xA6B */ u8 unk_0xA6B[0xB];
    /* 0xA76 */ u8 state; // NaviReltState
    /* 0xA77 */ u8 nextState; // for the states that wait
    /* 0xA78 */ u8 unk_0xA78[0x24];
    /* 0xA9C */ u16 waitTimer; // frames until the state may go on
    /* 0xA9E */ u8 unk_0xA9E[0x74];
    /* 0xB12 */ s16 frame; // of the current state's slide
    /* 0xB14 */ u8 unk_0xB14[0x20];
    /* 0xB34 */ int twinkleEmitter; // JPABaseEmitter*, 0 for none
    /* 0xB38 */ int sparkleEmitter; // the same
};

#endif
