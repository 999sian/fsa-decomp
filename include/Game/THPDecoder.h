#ifndef GAME_THPDECODER_H
#define GAME_THPDECODER_H

#include "types.h"

// State of the THP video decoder (the SDK's THPDec.c). Each frame is a JPEG image with
// 4:2:0 chroma: one MCU is four 8x8 Y blocks, one U block and one V block.

typedef f32 THPQuantTab[64];

struct THPHuffmanTab {
    u8 quick[32];     // symbol for each 5-bit prefix, 0xff if its code is longer
    u8 increment[32]; // code length for each 5-bit prefix
    u8* Vij;          // symbols in code order
    s32 maxCode[18];  // highest code of each length, -1 if there is none
    s32 valPtr[18];   // what to add to a code of each length to index Vij
    u8 Vij1;
    u8 pad[11];
};

struct THPComponent {
    u8 quantizationTableSelector;
    u8 DCTableSelector;
    u8 ACTableSelector;
    s16 predDC; // DC value of the previous block; blocks store the difference
};

struct THPFileInfo {
    THPQuantTab quantTabs[3];
    THPHuffmanTab huffmanTabs[4]; // DC and AC tables alternate
    THPComponent components[3];   // Y, U, V
    u16 xPixelSize;
    u16 yPixelSize;
    u16 MCUsPerRow;
    u16 decompressedY;
    u8* file;            // read position
    u32 currByte;        // bit buffer: the word being read
    u32 cnt;             // next bit in currByte, from 1; 33 when it's used up
    u8 validHuffmanTabs; // one bit per table
    u8 RST;              // the frame uses restart intervals
    u16 nMCU;            // MCUs per restart interval
    u16 currMCU;         // MCUs left in this one
    u8* dLC[3];          // where the next decoded Y, U and V rows go in main memory
};

#endif
