#ifndef _GAME_GRAPHICSMGR_H
#define _GAME_GRAPHICSMGR_H

#include "types.h"

struct J2DOrthoGraph;
struct J2DPicture;
struct J2DPrint;
struct J3DDrawBuffer;
struct JKRSolidHeap;
struct JUTTexture;

// The game's drawing singleton (lbl_8053AB10), built by fn_8013BFEC.
struct GraphicsMgr {
    /* 0x00 */ void* vtable;
    /* 0x04 */ JKRSolidHeap* drawBufferHeap;
    /* 0x08 */ J3DDrawBuffer* opaqueBuffer;
    /* 0x0C */ J3DDrawBuffer* translucentBuffer;
    /* 0x10 */ J2DOrthoGraph* screenGraph;   // always the whole frame buffer
    /* 0x14 */ J2DOrthoGraph* viewportGraph; // placed on the camera's viewport every frame
    /* 0x18 */ J2DPrint* print;
    /* 0x1C */ J2DPicture* picture;
    /* 0x20 */ void* unk_0x20;
    /* 0x24 */ void* camera; // view matrix at +0x4, viewport box at +0x144
    /* 0x28 */ void* particleRenderer;
    /* 0x2C */ void* unk_0x2C;
    /* 0x30 */ void* screenEffects; // ScreenEffects, tu_8015F454.cpp
    /* 0x34 */ JUTTexture* screenTexture; // RGB565, the size of the frame buffer
    /* 0x38 */ u8 unk_0x38;
    /* 0x39 */ u8 unk_0x39;
};

#endif
