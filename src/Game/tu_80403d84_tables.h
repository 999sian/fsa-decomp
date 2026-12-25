#ifndef TU_80403D84_TABLES_H
#define TU_80403D84_TABLES_H
// This file's .rodata tables (0x8048C1F8 on), in the original's order.
static const u32 sStageTitles[8] = {0x120, 0x121, 0x122, 0x123, 0x124, 0x125, 0x126, 0x127};
static const u32 sStageTexts[8] = {0x244, 0x245, 0x246, 0x247, 0x248, 0x249, 0x24a, 0x24b};
static const u32 sLevelTexts0[8] = {0, 4, 8, 12, 16, 20, 24, 28};
static const u32 sLevelTexts1[8] = {1, 5, 9, 14, 17, 21, 25, 29};
static const u32 sLevelTexts2[8] = {2, 6, 10, 13, 18, 22, 26, 30};
static const u32 sLevelTexts3[8] = {3, 7, 11, 15, 19, 23, 27, 31};
// 'Pwarea01'..'Pwarea08'
static const u64 sAreaNames[8] = {
	0x5077617265613031ULL, 0x5077617265613032ULL, 0x5077617265613033ULL, 0x5077617265613034ULL,
	0x5077617265613035ULL, 0x5077617265613036ULL, 0x5077617265613037ULL, 0x5077617265613038ULL,
};
// 'Ppoint01'..'Ppoint64'
static const u64 sPointNames[32][2] = {
	{0x50706f696e743031ULL, 0x50706f696e743032ULL}, {0x50706f696e743033ULL, 0x50706f696e743034ULL},
	{0x50706f696e743035ULL, 0x50706f696e743036ULL}, {0x50706f696e743037ULL, 0x50706f696e743038ULL},
	{0x50706f696e743039ULL, 0x50706f696e743130ULL}, {0x50706f696e743131ULL, 0x50706f696e743132ULL},
	{0x50706f696e743133ULL, 0x50706f696e743134ULL}, {0x50706f696e743135ULL, 0x50706f696e743136ULL},
	{0x50706f696e743137ULL, 0x50706f696e743138ULL}, {0x50706f696e743139ULL, 0x50706f696e743230ULL},
	{0x50706f696e743231ULL, 0x50706f696e743232ULL}, {0x50706f696e743233ULL, 0x50706f696e743234ULL},
	{0x50706f696e743235ULL, 0x50706f696e743236ULL}, {0x50706f696e743237ULL, 0x50706f696e743238ULL},
	{0x50706f696e743239ULL, 0x50706f696e743330ULL}, {0x50706f696e743331ULL, 0x50706f696e743332ULL},
	{0x50706f696e743333ULL, 0x50706f696e743334ULL}, {0x50706f696e743335ULL, 0x50706f696e743336ULL},
	{0x50706f696e743337ULL, 0x50706f696e743338ULL}, {0x50706f696e743339ULL, 0x50706f696e743430ULL},
	{0x50706f696e743431ULL, 0x50706f696e743432ULL}, {0x50706f696e743433ULL, 0x50706f696e743434ULL},
	{0x50706f696e743435ULL, 0x50706f696e743436ULL}, {0x50706f696e743437ULL, 0x50706f696e743438ULL},
	{0x50706f696e743439ULL, 0x50706f696e743530ULL}, {0x50706f696e743531ULL, 0x50706f696e743532ULL},
	{0x50706f696e743533ULL, 0x50706f696e743534ULL}, {0x50706f696e743535ULL, 0x50706f696e743536ULL},
	{0x50706f696e743537ULL, 0x50706f696e743538ULL}, {0x50706f696e743539ULL, 0x50706f696e743630ULL},
	{0x50706f696e743631ULL, 0x50706f696e743632ULL}, {0x50706f696e743633ULL, 0x50706f696e743634ULL},
};
// 'Ndata11'..'Ndata18'
static const u64 sDataNames[8] = {
	0x4e646174613131ULL, 0x4e646174613132ULL, 0x4e646174613133ULL, 0x4e646174613134ULL,
	0x4e646174613135ULL, 0x4e646174613136ULL, 0x4e646174613137ULL, 0x4e646174613138ULL,
};
// 'Ptink01'..'Ptink08'
static const u64 sTinkNames[8] = {
	0x5074696e6b3031ULL, 0x5074696e6b3032ULL, 0x5074696e6b3033ULL, 0x5074696e6b3034ULL,
	0x5074696e6b3035ULL, 0x5074696e6b3036ULL, 0x5074696e6b3037ULL, 0x5074696e6b3038ULL,
};
// 'Ttlv11', 'Ttlv12', 'Ptlvb11', 'Ptlvbk11', 'Ptlvb12', 'Ptlvbk12', 'Ptlvb13', 'Ptlvb14', 'Ptlvb15', 'Ptlvbk13', 'Ptlvbk14'
static const u64 sTitleNames[11] = {
	0x54746c763131ULL, 0x54746c763132ULL, 0x50746c76623131ULL, 0x50746c76626b3131ULL,
	0x50746c76623132ULL, 0x50746c76626b3132ULL, 0x50746c76623133ULL, 0x50746c76623134ULL,
	0x50746c76623135ULL, 0x50746c76626b3133ULL, 0x50746c76626b3134ULL,
};
// 'Penback', 'Psky', 'Pclo04', 'Pclo03', 'Pclo02', 'Pmapca', 'Pmaptou', 'Pclo01', 'Penback1'
static const u64 sBackNames[9] = {
	0x50656e6261636bULL, 0x50736b79ULL, 0x50636c6f3034ULL, 0x50636c6f3033ULL, 0x50636c6f3032ULL,
	0x506d61706361ULL, 0x506d6170746f75ULL, 0x50636c6f3031ULL, 0x50656e6261636b31ULL,
};
// The cursor's arrows, two frames each: 'Plicu01', 'Plicu02', 'Plicu07', 'Plicu08', 'Plicu03'..'Plicu06'
static const u64 sArrowNames[4][2] = {
	{0x506c6963753031ULL, 0x506c6963753032ULL},
	{0x506c6963753037ULL, 0x506c6963753038ULL},
	{0x506c6963753033ULL, 0x506c6963753034ULL},
	{0x506c6963753035ULL, 0x506c6963753036ULL},
};
// 'Plv1b02', 'Plv1b01', 'Tlv01'..
static const u64 sLevelNames[8][3] = {
	{0x506c7631623032ULL, 0x506c7631623031ULL, 0x546c763031ULL},
	{0x506c7632623032ULL, 0x506c7632623031ULL, 0x546c763032ULL},
	{0x506c7633623032ULL, 0x506c7633623031ULL, 0x546c763033ULL},
	{0x506c7634623032ULL, 0x506c7634623031ULL, 0x546c763034ULL},
	{0x506c7635623032ULL, 0x506c7635623031ULL, 0x546c763035ULL},
	{0x506c7636623032ULL, 0x506c7636623031ULL, 0x546c763036ULL},
	{0x506c7637623032ULL, 0x506c7637623031ULL, 0x546c763037ULL},
	{0x506c7638623032ULL, 0x506c7638623031ULL, 0x546c763038ULL},
};
// 'Pbsk01', 'Pdot03'..'Pdot01', 'Pbsbb05'..'Pbsbb01', 'Pbsb05'..'Pbsb01', 'Pbs01'
static const u64 sBaseNames[15] = {
	0x5062736b3031ULL, 0x50646f743033ULL, 0x50646f743032ULL, 0x50646f743031ULL, 0x50627362623035ULL,
	0x50627362623034ULL, 0x50627362623033ULL, 0x50627362623032ULL, 0x50627362623031ULL, 0x506273623035ULL,
	0x506273623034ULL, 0x506273623033ULL, 0x506273623032ULL, 0x506273623031ULL, 0x5062733031ULL,
};
// 'Ppl01'..'Ppl24'
static const u64 sPlaceNames[8][3] = {
	{0x50706c3031ULL, 0x50706c3032ULL, 0x50706c3033ULL}, {0x50706c3034ULL, 0x50706c3035ULL, 0x50706c3036ULL},
	{0x50706c3037ULL, 0x50706c3038ULL, 0x50706c3039ULL}, {0x50706c3130ULL, 0x50706c3131ULL, 0x50706c3132ULL},
	{0x50706c3133ULL, 0x50706c3134ULL, 0x50706c3135ULL}, {0x50706c3136ULL, 0x50706c3137ULL, 0x50706c3138ULL},
	{0x50706c3139ULL, 0x50706c3230ULL, 0x50706c3231ULL}, {0x50706c3232ULL, 0x50706c3233ULL, 0x50706c3234ULL},
};
static const f32 sMapSizes[7] = {1034.0f, 1277.0f, 1277.0f, 1034.0f, 1216.0f, 1277.0f, 1034.0f};
static const s16 sMapX[8] = {-138, -346, 22, -103, 303, 365, 56, 0};
static const s16 sMapY[8] = {29, -266, 235, -137, 10, -268, -130, 0};
static const s32 sLevelSlots[8][3] = {
	{0, 1, 3}, {0, 1, 3}, {0, 1, 3}, {0, 1, 3}, {0, 1, 3}, {0, 1, 3}, {0, 1, 3}, {0, 2, 3},
};
static const s32 sBonusPoints[8] = {2, 6, 10, 14, 18, 22, 26, 29};
// Which arrow leads to the next and the previous level, with all levels open and before that.
static const u8 sNextArrowsAll[8][3] = {
	{3, 3, 3}, {0, 1, 0}, {1, 1, 1}, {0, 0, 3}, {1, 1, 2}, {0, 1, 0}, {0, 0, 0}, {1, 1, 0},
};
static const u8 sPrevArrowsAll[8][3] = {
	{1, 1, 1}, {2, 3, 2}, {3, 3, 3}, {2, 2, 1}, {3, 3, 0}, {2, 3, 2}, {2, 2, 2}, {3, 3, 2},
};
static const u8 sNextArrows[8][2] = {{3, 3}, {0, 0}, {1, 1}, {0, 3}, {1, 2}, {0, 1}, {0, 0}, {1, 0}};
static const u8 sPrevArrows[8][2] = {{1, 1}, {2, 2}, {3, 3}, {2, 1}, {3, 0}, {2, 3}, {2, 2}, {3, 2}};
static const s16 sCursorPos[32][2] = {
	{482, 184}, {371, 243}, {296, 272}, {164, 335}, {235, 332}, {281, 265}, {388, 268}, {373, 161},
	{155, 314}, {260, 243}, {381, 160}, {435, 156}, {318, 348}, {352, 273}, {325, 182}, {200, 175},
	{179, 207}, {267, 146}, {365, 207}, {295, 316}, {178, 315}, {206, 239}, {312, 284}, {347, 210},
	{308, 346}, {300, 257}, {250, 197}, {224, 152}, {179, 302}, {261, 252}, {372, 310}, {412, 229},
};
static const s16 sPanePos[8][2] = {
	{161, 238}, {354, 90}, {435, 90}, {196, 105}, {295, 250}, {352, 125}, {224, 92}, {417, 129},
};
static const char sRupyNumNames[10][20] = {
	"kk_rupyNum_00.bti", "kk_rupyNum_01.bti", "kk_rupyNum_02.bti", "kk_rupyNum_03.bti", "kk_rupyNum_04.bti",
	"kk_rupyNum_05.bti", "kk_rupyNum_06.bti", "kk_rupyNum_07.bti", "kk_rupyNum_08.bti", "kk_rupyNum_09.bti",
};
// 'P34', 'P33', 'P32', 'P31', 'P73', 'P53', 'P52', 'P51', 'P43', 'P23', 'P62', 'P72', 'P71', 'P42', 'P41', 'P61', 'P22', 'P21'
static const u64 sPieceNames[18] = {
	0x503334ULL, 0x503333ULL, 0x503332ULL, 0x503331ULL, 0x503733ULL, 0x503533ULL, 0x503532ULL, 0x503531ULL, 0x503433ULL,
	0x503233ULL, 0x503632ULL, 0x503732ULL, 0x503731ULL, 0x503432ULL, 0x503431ULL, 0x503631ULL, 0x503232ULL, 0x503231ULL,
};
static const s32 sWalkFrames[4] = {0, 1, 2, 1};
static const s32 sStyleFrames[6] = {470, 488, 464, 494, 482, 476};
static const u8 sStyleColors[6][3] = {
	{0x2d, 0x78, 0xff}, {0xc8, 0xa0, 0x28}, {0x4b, 0xff, 0x2d}, {0x1e, 0xa0, 0xbe}, {0xff, 0x41, 0x37}, {0xdc, 0x1e, 0xdc},
};
static const s32 sCursorFrames[30] = {
	0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 3, 3, 3, 3, 4, 4, 4, 4, 5, 5, 5, 5, 6, 6, 6, 6,
};
static const s32 sWaitFrames[4] = {0x3c, 0x3e, 0x3d, 0x3f};
// String constants that follow the tables in this file's rodata.
static const char sPlayerSob[16] = "player_sob.bin";
static const char sEnemyBoth2Sob[20] = "enemy_both2_sob.bin";
static const char sEnemyGcSob[20] = "enemy_gc_sob.bin";
static const char sPictureFormat[16] = "w0%d_0%d.bti";
// Shift-JIS: contiguous free size and total free size of the heap.
static const char sHeapCheckText[64] =
	"***** heap check\x81\x40\x98\x41\x91\xb1\x8b\xf3\x82\xab\x97\x65\x97\xca\x81\x40%fK \x8e\x63\x82\xe8\x8b\xf3\x82\xab\x97\x65\x97\xca\x81\x40%fK *****\n";
static const char sAreaScreen[16] = "map_area.blo";
static const char sTenScreen[12] = "map_ten.blo";
static const char sMessageScreen[24] = "main_message_window.blo";
static const char sFirstPicture[12] = "w01_01.bti";
static const char sStickPicture[20] = "kk_mStick_02.bti";
static const char sDecidePicture[20] = "kk_kettei_01.bti";
static const char sBackPicture[20] = "kk_modoru_01.bti";
// Shift-JIS: the memory was not freed.
static const char sHeapLeakText[48] =
	"\x1b[31m\x83\x81\x83\x82\x83\x8a\x82\xaa\x89\xf0\x95\xfa\x82\xb3\x82\xea\x82\xc4\x82\xa2\x82\xdc\x82\xb9\x82\xf1(GAME) %8d \x1b[m\n";
#endif
