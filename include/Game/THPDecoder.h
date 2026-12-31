#ifndef GAME_THPDECODER_H
#define GAME_THPDECODER_H

#include "types.h"

// State of the THP video decoder (the SDK's THPDec.c). Each frame is a JPEG image with
// 4:2:0 chroma: one MCU is four 8x8 Y blocks, one U block and one V block.

typedef f32 THPQuantTab[64];

enum THPJpegMarker {
    THP_JPEG_SOF0 = 0xc0,
    THP_JPEG_DHT = 0xc4,
    THP_JPEG_RST7 = 0xd7,
    THP_JPEG_SOI = 0xd8,
    THP_JPEG_SOS = 0xda,
    THP_JPEG_DQT = 0xdb,
    THP_JPEG_DRI = 0xdd,
    THP_JPEG_EXP = 0xdf,
    THP_JPEG_APP0 = 0xe0,
    THP_JPEG_APP15 = 0xef,
    THP_JPEG_COM = 0xfe,
    THP_JPEG_PREFIX = 0xff,
};

enum THPVideoError {
    THP_VIDEO_OK = 0,
    THP_VIDEO_MISSING_MARKER = 3,
    THP_VIDEO_UNSUPPORTED_MARKER = 11,
    THP_VIDEO_NO_INPUT = 25,
    THP_VIDEO_NO_WORK_BUFFER = 26,
    THP_VIDEO_NO_OUTPUT = 27,
    THP_VIDEO_LOCKED_CACHE_DISABLED = 28,
    THP_VIDEO_NOT_INITIALIZED = 29
};

enum { THP_HID2_LCE = 0x10000000 };

enum {
    THP_BIT_BUFFER_EMPTY = 33,
    THP_HUFFMAN_TABLE_COUNT = 4,
    THP_QUICK_BITS = 5,
    THP_QUICK_SIZE = 1 << THP_QUICK_BITS
};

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
