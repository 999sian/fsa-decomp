#ifndef NAVI_M_DO_DVD_THREAD_H
#define NAVI_M_DO_DVD_THREAD_H

#include "types.h"

// The thread that loads files in the background (m_Do_dvd_thread.cpp). Commands are queued in its list, and the
// caller polls mIsDone. Class and member names are The Wind Waker's; the vtables are plain pointers here.

// JKRArchive::EMountMode
enum NaviArchiveMountMode {
    NAVI_ARCHIVE_MOUNT_MEM = 1,
    NAVI_ARCHIVE_MOUNT_ARAM = 2,
    NAVI_ARCHIVE_MOUNT_DVD = 3,
    NAVI_ARCHIVE_MOUNT_COMP = 4
};

#define NAVI_DVD_ENTRY_NONE (-1) // DVDConvertPathToEntrynum's result for a path that isn't on the disc

// The start of every command.
struct mDoDvdThd_command_c {
    /* 0x00 */ u8 mNode[0xC]; // node_class
    /* 0x0C */ u8 mIsDone;
    /* 0x10 */ void* mVtable;
}; // size 0x14

// Mounts an archive in the given mode.
struct mDoDvdThd_mountXArchive_c : mDoDvdThd_command_c {
    /* 0x14 */ u8 mMountDirection; // 0: from the heap's head, otherwise from its tail
    /* 0x18 */ s32 mEntryNumber;
    /* 0x1C */ void* mArchive;  // JKRArchive, the result
    /* 0x20 */ u32 mMountMode; // NaviArchiveMountMode
}; // size 0x24

// Mounts an archive in memory, in the given heap (mDoDvdThd_mountArchive_c; d_resorce.h has a view of it by that name).
struct mDoDvdThd_mountMemArchive_c : mDoDvdThd_command_c {
    /* 0x14 */ u8 mMountDirection; // 0: from the heap's head, otherwise from its tail
    /* 0x18 */ s32 mEntryNumber;
    /* 0x1C */ void* mArchive; // JKRMemArchive, the result
    /* 0x20 */ u32 mHeap;      // JKRHeap, 0 for the archive heap
}; // size 0x24

// Mounts an archive in ARAM. The class isn't in The Wind Waker: its name is ours. Its vtable is lbl_80204DFC.
struct mDoDvdThd_mountAramArchive_c : mDoDvdThd_command_c {
    /* 0x14 */ u8 mMountDirection; // 0: from the heap's head, otherwise from its tail
    /* 0x18 */ s32 mEntryNumber;
    /* 0x1C */ void* mArchive; // JKRAramArchive to mount; created if it's null
}; // size 0x20 or more

// The SDK's and JSystem's names for the symbols that still have placeholder names:
//   fn_80007AB8  OSPanic (the game's own, from m_Do_printf.cpp)
//   fn_8015A9A8  operator new(size, heap, alignment); a negative alignment allocates from the heap's tail
//   fn_8000F5E4  mDoExt_getCommandHeap
//   JUTAssertion_setWarningMessage_f  JUTAssertion::setWarningMessage_f
//   fn_801BDE1C  OSSendMessage
//   fn_801BE3A0  OSLockMutex
//   fn_801BE47C  OSUnlockMutex
//   fn_801C7904  DVDConvertPathToEntrynum

// The queue shared by the thread and the ones that give it commands.
struct mDoDvdThd_param_c {
    /* 0x00 */ u8 mMessageQueue[0x20]; // OSMessageQueue
    /* 0x20 */ void* mMessageBuffer[1];
    /* 0x24 */ u8 mNodeList[0xC]; // node_list_class
    /* 0x30 */ u8 mMutex[0x18];   // OSMutex
}; // size 0x48

#endif
