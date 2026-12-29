#ifndef _GAME_GAMECONTEXT_H
#define _GAME_GAMECONTEXT_H

#include "types.h"

class JKRHeap;
struct TuOwnedObject;
struct TuVtable7;

struct GameContext {
    /* 0x00 */ void* vtable;
    /* 0x04 */ TuOwnedObject* unk_0x04;
    /* 0x08 */ TuOwnedObject* unk_0x08;
    /* 0x0c */ TuOwnedObject* unk_0x0c;
    /* 0x10 */ TuOwnedObject* unk_0x10;
    u8 pad_0x14[0x4];
    /* 0x18 */ TuOwnedObject* messageMgr;
    /* 0x1c */ TuOwnedObject* unk_0x1c;
    /* 0x20 */ TuOwnedObject* unk_0x20;
    /* 0x24 */ TuOwnedObject* unk_0x24;
    /* 0x28 */ TuOwnedObject* unk_0x28;
    /* 0x2c */ TuOwnedObject* unk_0x2c;
    /* 0x30 */ TuOwnedObject* unk_0x30;
    /* 0x34 */ TuOwnedObject* unk_0x34;
    /* 0x38 */ TuOwnedObject* unk_0x38;
    /* 0x3c */ TuOwnedObject* unk_0x3c;
    /* 0x40 */ TuOwnedObject* unk_0x40;
    u8 pad_0x44[0x3b];
    /* 0x7f */ u8 unk_0x7f;
    u8 pad_0x80[2];
    /* 0x82 */ u8 activePlayerMask;
    u8 pad_0x83[0x15];
    /* 0x98 */ JKRHeap* gameHeap;
#if defined(VERSION_G4SP01)
    JKRHeap* palHeap;
#endif
    /* 0x9c */ JKRHeap* resourceHeap;
    /* 0xa0 */ void* soundState;
    /* 0xa4 */ TuVtable7* uiArchive;
    /* 0xa8 */ TuVtable7* unk_0xa8;
    u8 pad_0xac[0x8];
    /* 0xb4 */ u32 rngSeed;
    /* 0xb8 */ TuOwnedObject* unk_0xb8;
    /* 0xbc */ TuOwnedObject* unk_0xbc;
    /* 0xc0 */ TuOwnedObject* unk_0xc0;
    /* 0xc4 */ TuOwnedObject* unk_0xc4;
    u8 pad_0xc8[0x3c];
    /* 0x104 */ void* unk_0x104;
    /* 0x108 */ s32 unk_0x108;
    /* 0x10c */ s32 unk_0x10c;
};

#endif
