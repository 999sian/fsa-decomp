#ifndef NAVI_JSYSTEM_JSUSTREAM_H
#define NAVI_JSYSTEM_JSUSTREAM_H

#include "types.h"

// Views of JSystem's file and stream classes (JSystem/JKernel/JKRFile.h,
// JSystem/JSupport/JSUStream.h) for the Navi sources that can't include the
// JSystem headers yet.

// JSystem's names for the symbols that still have placeholder names:
//   fn_80167460   JSUMemoryInputStream::readData
//   fn_80167554   JSUMemoryInputStream::getLength
//   fn_8016755C   JSUMemoryInputStream::getPosition
//   fn_80167564   JSUMemoryInputStream::~JSUMemoryInputStream
//   lbl_80298440  JSUMemoryInputStream's vtable
//   fn_80167618   JSUFileInputStream::readData
//   fn_801676F8   JSUFileInputStream::seekPos
//   fn_80167810   JSUFileInputStream::getPosition

// JSUStreamSeekFrom
enum NaviJSUStreamSeekFrom {
    NAVI_JSU_SEEK_SET = 0, // from the start
    NAVI_JSU_SEEK_CUR = 1, // from the current position
    NAVI_JSU_SEEK_END = 2  // back from the end
};

// JKRFile: the virtual functions, in vtable order.
struct NaviJKRFile {
    virtual void destroy(void);                                       // 0x08, ~JKRFile
    virtual void open(const char* fileName);                          // 0x0C
    virtual void close(void);                                         // 0x10
    virtual s32 readData(void* buffer, s32 length, u32 offset);       // 0x14
    virtual s32 writeData(const void* buffer, s32 length, u32 offset); // 0x18
    virtual u32 getFileSize(void);                                    // 0x1C

    /* 0x04 */ u8 disposerLink[0x14];
    /* 0x18 */ u8 isOpen;
};

// JSUFileInputStream: reads a JKRFile from start to end.
struct NaviJSUFileInputStream {
    /* 0x0 */ void* vtable;
    /* 0x4 */ u8 state; // JSUIosBase::EIoState flags
    /* 0x8 */ NaviJKRFile* file;
    /* 0xC */ u32 position;
}; // size 0x10

#endif
