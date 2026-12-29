#ifndef NAVI_D_SPEECH_H
#define NAVI_D_SPEECH_H

#include "types.h"
#include "Navi/d_naviMap.h"
#include "Navi/player_initials.h"

// What a navigator says: a single voice clip, or a script that strings clips together. A script is an array of
// words. A word is a clip's number, or a command (0x01000000 and up) that waits, picks a clip that depends on the
// game, etc. A word with 0x08000000 set ends the script.
//
// What the symbols that still have placeholder names are:
//   NaviSpeech_start    starts a clip or a script
//   fn_8002302C    runs the speech for one frame
//   fn_80023468    plays one clip
//   fn_800235F8    runs a script command; returns the clip to play, 0 for none
//   NaviSpeech_loadClips    loads the clips of a script ahead of time
//   fn_80024BC8    unloads them

// Clip numbers are below this, so anything from it on is the address of a script.
#define NAVI_SPEECH_CLIP_NUM 0x152B
// The clips below this are sound effects and the like, not a navigator's voice.
#define NAVI_SPEECH_FIRST_VOICE_CLIP 0x17F

// A script's first word when its clips are to be loaded before it starts.
#define NAVI_SPEECH_CMD_PRELOAD 0x1FF0000

// A player number for NaviSpeech::namePlayer: the name is in NaviSpeech::initials, not a player's.
#define NAVI_SPEECH_NAME_OTHER 4

// Ways to say a player's name.
#define NAVI_NAME_STYLE_NUM 5
#define NAVI_NAME_STYLE_MASK 0xF

// NaviSpeech::state
enum NaviSpeechState {
    NAVI_SPEECH_STATE_NEXT = 0, // goes on to the next word
    NAVI_SPEECH_STATE_PLAYING = 1,
    NAVI_SPEECH_STATE_WAIT = 2, // for waitFrames
    NAVI_SPEECH_STATE_LOAD = 3 // loads the script's clips
};

// NaviSpeech::flags
#define NAVI_SPEECH_FLAG_NAME 1 // the first kana of a name has been said, the second is next
#define NAVI_SPEECH_FLAG_LOAD_ONLY 2 // the script is only gone through for its clips, commands have no effect

// Which rows of the clip tables a navigator uses for the two kana of a name.
struct NaviNameClipRows {
    /* 0x0 */ s32 first;
    /* 0x4 */ s32 second;
};

struct NaviSpeech {
    /* 0x00 */ u32* script; // the current word, NULL for a single clip
    /* 0x04 */ u32* scriptStart;
    /* 0x08 */ s32 clip; // being played
    /* 0x0C */ f32 pitch; // of the sound, 0 for normal
    /* 0x10 */ s32 waitFrames;
    /* 0x14 */ s32 handle; // of the sound
    /* 0x18 */ s32 unk_0x18; // a player for the script's commands
    /* 0x1C */ s32 namePlayer; // whose name is being said, or NAVI_SPEECH_NAME_OTHER
    /* 0x20 */ s32 param; // for the script's commands
    /* 0x24 */ s32 navigator; // who speaks
    /* 0x28 */ u8 state; // NaviSpeechState
    /* 0x29 */ u8 conditions; // words with other bits than these in their top 4 are skipped
    /* 0x2A */ u8 flags;
    /* 0x2B */ u8 nameStyle;
    /* 0x2C */ u8 unk_0x2C;
    /* 0x2D */ u8 unk_0x2D;
    /* 0x2E */ u8 unk_0x2E;
    /* 0x2F */ u8 unk_0x2F;
    /* 0x30 */ s32 framesLeft; // until the next clip starts
    /* 0x34 */ s32 unk_0x34;
    /* 0x38 */ s32 clipTiming; // frames added to the length of the next clip, so that it runs into the one after it
    /* 0x3C */ s32 savedClipTiming; // clipTiming from before the name, for the clip of its second kana
    /* 0x40 */ u8 preloaded; // the script's clips are loaded ahead of time
    /* 0x41 */ u8 handleOffset; // 0 or 1: clips take turns on two sound handles
    /* 0x42 */ u8 clipCount;
    /* 0x43 */ u8 initials[2]; // the kana of the name for NAVI_SPEECH_NAME_OTHER
};

#endif
