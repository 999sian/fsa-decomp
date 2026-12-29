#ifndef GAME_MESSAGE_WINDOW_STATE_H
#define GAME_MESSAGE_WINDOW_STATE_H

#include "types.h"

namespace JMessage { struct TControl; }

struct Tu80390818_Sub14 {
#if defined(VERSION_G4SJ01)
    u8 pad0[0x274];
#else
    u8 pad0[0x2D0];
#endif
    s32 m2D0;
};

struct Tu80390818_Sub {
    u8 pad0[0x8];
    JMessage::TControl* m08;
    u8 pad0C[0x4];
    union { void* m10; void* messageProcessor; };
    Tu80390818_Sub14* m14;
    u8 pad18[0x98 - 0x18];
    f32 m98[3];
    f32 mA4[3];
    u8 padB0[0x148 - 0xB0];
    s32 m148;
    u32 m14C;
    u32 m150;
    u8 pad154[0x168 - 0x154];
    union { s32 m168; s32 selectedChoice; };
    u8 pad16C[0x174 - 0x16C];
    s32 m174;
    s32 m178;
    s32 m17C;
    union { s32 m180[4]; s32 linkedActors[4]; }; // actor handles per player, -1 when none
    s16 m190;
    s16 m192;
    u8 pad194[0x19E - 0x194];
    u8 m19E;
    u8 m19F;
    u8 pad1A0[0x1A2 - 0x1A0];
    u8 m1A2;
    u8 pad1A3[0x1AA - 0x1A3];
    union { u8 m1AA; u8 useGba; };
    union { u8 m1AB; u8 renderedText; };
    u8 pad1AC[0x3AE - 0x1AC];
    union { u8 m3AE; u8 nextState; };
    union { u8 m3AF; u8 messageResult; };
    u8 pad3B0[1];
    u8 m3B1;
    u8 m3B2[1];
};

struct Tu80390818 {
    u8 pad0[0x8];
    s32 m08;
    union { u8* m0C; u8* textCursor; };
    s32 m10;
    s32 m14;
    union { s32 m18; s32 playerIndex; };
    u8 pad1C[0x20 - 0x1C];
    union { s32 m20; s32 messageCode; };
    union { u8 m24; u8 state; };
    union { u8 m25; u8 previousState; };
    u16 m26;
    union { u16 m28; u16 flags; };
    u8 pad2A[0x2C - 0x2A];
    union { s32 m2C; s32 selectedChoice; };
    union { s32 m30; s32 speakerHandle; };
    s32 m34;
    s32 m38;
    s16 m3C;
    s16 m3E;
    union { u8 m40; u8 messageResult; };
    u8 m41;
    u8 m42;
    union { u8 m43; u8 textReadCount; };
    union { u8 m44; u8 windowType; };
    u8 pad45[0x48 - 0x45];
    union { Tu80390818_Sub* m48; Tu80390818_Sub* tvWindow; };
    union { Tu80390818_Sub* m4C; Tu80390818_Sub* gbaWindow; };
    union { f32 m50; f32 positionX; };
    f32 m54;
    f32 m58;
};

enum MessageWindowState {
    MESSAGE_WINDOW_IDLE,
    MESSAGE_WINDOW_GBA_OPEN,
    MESSAGE_WINDOW_GBA_PREPARE,
    MESSAGE_WINDOW_GBA_READ_TEXT,
    MESSAGE_WINDOW_GBA_WAIT,
    MESSAGE_WINDOW_GBA_ACTIVE,
    MESSAGE_WINDOW_TV_OPEN,
    MESSAGE_WINDOW_TV_PREPARE,
    MESSAGE_WINDOW_TV_ACTIVE
};

enum {
    MESSAGE_WINDOW_TV_VISIBLE = 0x2,
    MESSAGE_WINDOW_USE_CONFIGURED_SCALE = 0x40,
    MESSAGE_WINDOW_LAYOUT_1_SHIFT = 9,
    MESSAGE_WINDOW_LAYOUT_2 = 0x400
};

#endif
