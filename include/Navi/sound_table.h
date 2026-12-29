#ifndef NAVI_SOUND_TABLE_H
#define NAVI_SOUND_TABLE_H

#include "types.h"

// The game's table of sound files, indexed by sound number. Entry 0 is unused.

// What the symbols that still have placeholder names are:
//   lbl_8026D4BC  the table, an array of NaviSoundInfo
//   fn_80058D70   is there a sound with this number?
//   fn_80058DB8   is this sound stereo?
//   lbl_802FC724  "_l.", what the end of a stereo sound's file name is compared with
//   fn_801E6840   strlen
//   fn_801E6510   strncmp

#define NAVI_SOUND_MAX 0x152a // last sound number

// NaviSoundInfo::type is 1 to 3 for an entry that has a sound.
#define NAVI_SOUND_TYPE_NONE 0
#define NAVI_SOUND_TYPE_NUM  4

// A stereo sound is two files, "<name>_l.dsp" and "<name>_r.dsp"; the table names the left one.
#define NAVI_SOUND_STEREO_SUFFIX_LEN 6 // "_l.dsp"

struct NaviSoundInfo {
	/* 0x0 */ u8 type;
	/* 0x1 */ u8 unk_0x1;
	/* 0x2 */ u8 unk_0x2;
	/* 0x3 */ u8 unk_0x3;
	/* 0x4 */ s32 unk_0x4; // 1000000 is a special value
	/* 0x8 */ const char* fileName;
}; // size 0xC

#endif
