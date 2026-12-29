#ifndef NAVI_PLAYER_INITIALS_H
#define NAVI_PLAYER_INITIALS_H

#include "types.h"

// Players sign with two kana. Each is stored as an index into a 71-entry table of
// Shift-JIS strings (hiragana: lbl_80206200, katakana: lbl_8020631C); any index past
// the end means "not entered" and shows as a full-width space (lbl_802FBCB4).
#define NAVI_KANA_NUM 0x47

enum NaviKanaType {
    NAVI_KANA_HIRAGANA = 0,
    NAVI_KANA_KATAKANA = 1, // any non-zero value
};

// Offsets in the game info block (lbl_802BB0FC).
#define NAVI_PLAYER_STRIDE 0x4c       // size of one player's record
#define NAVI_PLAYER_INITIAL_1 0x1e8   // u8, player 0's first kana index
#define NAVI_PLAYER_INITIAL_2 0x1e9   // u8, player 0's second kana index

#endif
