#ifndef NAVI_D_SAVE_H
#define NAVI_D_SAVE_H

#include "types.h"

// What the symbols that still have placeholder names are:
//   fn_800EFC44   clears the save data and fills in the default rankings
//   fn_800F0C44   copies the save data of the running game to a file's slot in the memory card's contents
//   fn_800F0CB4   the reverse: loads a file
//   fn_800F0D04   fills a file's slot with new save data
//   lbl_802313EC  course number for each entry of the course menu
//   lbl_802B7CA0  the game info, which starts with the NaviSaveData of the running game

#define NAVI_COURSE_NUM 12
// Every course has two rankings.
#define NAVI_RANKING_NUM 2
// Places in a ranking.
#define NAVI_RANKING_PLACE_NUM 10

// What is saved for one file, as far as it is known.
struct NaviSaveData {
    /* 0x000 */ s64 saveTime; // OSGetTime() when it was saved
    /* 0x008 */ u8 unk_0x008[0x40A];
    /* 0x412 */ u16 unk_0x412; // flags
    /* 0x414 */ u16 rankingScores[NAVI_RANKING_NUM][NAVI_COURSE_NUM][NAVI_RANKING_PLACE_NUM]; // best first
    /* 0x5F4 */ u8 rankingNames[NAVI_RANKING_NUM][NAVI_COURSE_NUM][NAVI_RANKING_PLACE_NUM][2];
    /* 0x7D4 */ u8 unk_0x7D4[NAVI_RANKING_NUM][NAVI_COURSE_NUM][NAVI_RANKING_PLACE_NUM];
    /* 0x8C4 */ u8 unk_0x8C4[NAVI_COURSE_NUM][NAVI_RANKING_PLACE_NUM];
    /* 0x93C */ u8 unk_0x93C[0x7C];
}; // size 0x9B8

#endif
