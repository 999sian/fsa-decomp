#ifndef GAME_BINARYANGLE_H
#define GAME_BINARYANGLE_H

#include "types.h"

extern "C" f32 fn_801544E4(s16 angle);
extern "C" f32 fn_801544FC(s16 angle);
extern "C" s16 fn_8015465C(f32 y, f32 x);

// One turn is 65536 units. MWCC converts through a word before narrowing;
// make that step explicit on hosts where a full turn exceeds the s16 range.
#ifdef __MWERKS__
#define GAME_ANGLE16(angle) ((s16)(angle))
#else
#define GAME_ANGLE16(angle) ((s16)(s32)(angle))
#endif

#endif
