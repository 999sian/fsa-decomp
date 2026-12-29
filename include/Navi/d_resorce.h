#ifndef NAVI_D_RESORCE_H
#define NAVI_D_RESORCE_H

#include "types.h"

// Archive resource manager (d_resorce.cpp in The Wind Waker).

// The Wind Waker's names for the symbols that still have placeholder names:
//   fn_80061948  dRes_info_c::dRes_info_c
//   fn_80061968  dRes_info_c::~dRes_info_c
//   fn_80062FE4  dRes_info_c::setRes
//   fn_800636A0  dRes_control_c::syncRes
//   fn_800636F4  dRes_control_c::deleteRes
//   fn_800637F0  dRes_control_c::getResInfo
//   fn_8006387C  dRes_control_c::newResInfo
//   fn_80063AF8  dRes_control_c::syncAllRes
//   fn_8000FA24  mDoExt_destroySolidHeap
//   fn_801E6578  strcmp

class JKRSolidHeap;

// DVD thread command that mounts an archive in the background.
struct mDoDvdThd_mountArchive_c {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ u8 mIsDone;
    /* 0x0D */ u8 unk_0x0D[3];
    /* 0x10 */ virtual void Destroy(int freeMemory); // destructor
};

// Start of JKRArchive's vtable.
struct dRes_archive_c {
    /* 0x08 */ virtual void destructor();
    /* 0x0C */ virtual void unmount();
};

// One loaded (or loading) archive.
struct dRes_info_c {
    /* 0x00 */ char mArchiveName[0xE]; // without ".arc"
    /* 0x0E */ u16 mCount;             // users of the archive; 0 = free entry
    /* 0x10 */ mDoDvdThd_mountArchive_c* mDMCommand; // set until the mount is done
    /* 0x14 */ dRes_archive_c* mArchive;
    /* 0x18 */ void* mHeap;
    /* 0x1C */ JKRSolidHeap* mDataHeap; // holds what is built from the files
    /* 0x20 */ void** mRes;

    dRes_archive_c* getArchive() { return mArchive; }
}; // size 0x24

#define NAVI_RES_CONTROL_INFO_NUM 0x40

// All the archives. The game info holds the only one.
struct dRes_control_c {
    /* 0x000 */ dRes_info_c mObjectInfo[NAVI_RES_CONTROL_INFO_NUM];
    /* 0x900 */ dRes_info_c mStageInfo[NAVI_RES_CONTROL_INFO_NUM];
}; // size 0x1200

#endif
