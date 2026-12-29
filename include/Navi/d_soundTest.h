#ifndef NAVI_D_SOUNDTEST_H
#define NAVI_D_SOUNDTEST_H

#include "types.h"

// "SOUND TEST", a debug screen that plays any sound or voice script of the game.
//
// What the symbols that still have placeholder names are:
//   fn_80089D2C    draws the page for sounds and voice scripts
//   fn_8008A040    draws the page for lines with a player's initials
//   fn_8008A15C    runs the screen for one frame
//   fn_8008A324    handles the buttons on the first page
//   fn_8008A724    handles the buttons on the second page
//   fn_8008AAD0    loads a voice script's "hokan" values into g_naviVoiceHIO

// A voice script is an array of command words.
#define NAVI_VOICE_SCRIPT_END_BIT 0x08000000   // set in the last word
#define NAVI_VOICE_SCRIPT_COMMAND_MASK 0x01FF0000
#define NAVI_VOICE_SCRIPT_COMMAND_HOKAN 0x01FE0000 // the low half is the "hokan" value

#define NAVI_VOICE_HOKAN_NUM 16

// Voice settings the sound test changes. The names are the ones it shows on the screen.
struct NaviVoiceHIO {
    /* 0x00 */ void* vtable;
    /* 0x04 */ f32 unk_0x04;
    /* 0x08 */ f32 unk_0x08;
    /* 0x0C */ s16 hokan[NAVI_VOICE_HOKAN_NUM]; // "Hokan" (interpolation), one for each such command in the script
    /* 0x2C */ s16 name;                        // "Name"
    /* 0x2E */ u8 unk_0x2E[0xC];
    /* 0x3A */ u8 yuukou; // "Yuukou" (valid): whether these settings are used
};

// NaviSoundTest::page
#define NAVI_SOUND_TEST_PAGE_SOUND 0
#define NAVI_SOUND_TEST_PAGE_INITIALS 1

#define NAVI_SOUND_TEST_SOUND_ROW_NUM 8 // rows of the first page

// NaviSoundTest::mixMode
#define NAVI_SOUND_TEST_MIX_STEREO 0
#define NAVI_SOUND_TEST_MIX_MONO 1
#define NAVI_SOUND_TEST_MIX_PL2 2 // Dolby Pro Logic II

struct NaviSoundTest {
    /* 0x000 */ u8 unk_0x000[0x1C4];
    /* 0x1C4 */ u8 voicePlayer[0x48]; // plays the voice scripts
    /* 0x20C */ int page;
    /* 0x210 */ int cursor; // the selected row
    /* 0x214 */ int rowNum;
    /* 0x218 */ int soundNo;
    /* 0x21C */ int scriptNo; // index in g_naviVoiceScripts
    /* 0x220 */ int soundFrames; // how long the sound is; 1000000 when it loops
    /* 0x224 */ int unk_0x224;
    /* 0x228 */ int channel;
    /* 0x22C */ int hokanNo; // which value of NaviVoiceHIO::hokan is shown
    /* 0x230 */ int mixMode;
    /* 0x234 */ int initial1; // kana indices (Navi/player_initials.h)
    /* 0x238 */ int initial2;
    /* 0x23C */ int lineNo; // in the category
    /* 0x240 */ int lineCategory;
};

#endif
