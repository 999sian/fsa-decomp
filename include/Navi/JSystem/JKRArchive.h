#ifndef NAVI_JSYSTEM_JKRARCHIVE_H
#define NAVI_JSYSTEM_JKRARCHIVE_H

#include "types.h"

// Plain-struct views of JSystem's archive classes (JSystem/JKernel/JKRArchive.h),
// for the Navi sources that don't use the classes themselves yet.

// JSystem's names for the symbols that still have placeholder names:
//   JKRHeap_sSystemHeap  JKRHeap::sSystemHeap
//   JKRHeap_sCurrentHeap  JKRHeap::sCurrentHeap
//   JKRFileLoader_sVolumeList  JKRFileLoader::sVolumeList (every mounted archive)
//   JKRFileLoader_sCurrentVolume  JKRFileLoader::sCurrentVolume
//   JKRArchive_sCurrentDirID  JKRArchive::sCurrentDirID
//   JKRArchive_check_mount_already   JKRArchive::check_mount_already
//   JKRAramArchive_mountFixed   JKRAramArchive::mountFixed
//   JKRAramArchive_open   JKRAramArchive::open
//   JSUPtrList_prepend   JSUPtrList::prepend

#define NAVI_JKR_VOLUME_TYPE_RARC 0x52415243 // 'RARC'

// Where a mounted archive's files are kept.
enum NaviJKRMountMode {
    NAVI_JKR_MOUNT_MEM = 1,
    NAVI_JKR_MOUNT_ARAM = 2,
    NAVI_JKR_MOUNT_DVD = 3,
    NAVI_JKR_MOUNT_COMP = 4
};

// Which end of the heap an archive's memory is taken from.
enum NaviJKRMountDirection {
    NAVI_JKR_MOUNT_DIRECTION_HEAD = 1,
    NAVI_JKR_MOUNT_DIRECTION_TAIL = 2
};

struct NaviJKRArcDataInfo {
    /* 0x00 */ u32 numDirectories;
    /* 0x04 */ u32 directoryOffset;
    /* 0x08 */ u32 numFileEntries;
    /* 0x0C */ u32 fileEntryOffset;
    /* 0x10 */ u32 stringTableLength;
    /* 0x14 */ u32 stringTableOffset;
};

struct NaviJKRDirectory {
    /* 0x0 */ u32 type;
    /* 0x4 */ u32 nameOffset; // in the string table
    /* 0x8 */ u16 nameHash;
    /* 0xA */ u16 numEntries;
    /* 0xC */ u32 firstEntry;
};

struct NaviJKRFileEntry {
    /* 0x00 */ u16 fileId;
    /* 0x02 */ u16 nameHash;
    /* 0x04 */ u32 flagsAndNameOffset; // flags in the top byte
    /* 0x08 */ u32 dataOffset;
    /* 0x0C */ u32 size;
    /* 0x10 */ void* data;
};

struct NaviJKRArchive {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 disposerLink[0x14];
    /* 0x18 */ u8 volumeLink[0x10]; // JSUPtrLink in the volume list
    /* 0x28 */ const char* volumeName;
    /* 0x2C */ u32 volumeType;
    /* 0x30 */ u8 isMounted;
    /* 0x34 */ s32 mountCount;
    /* 0x38 */ void* heap;
    /* 0x3C */ u8 mountMode; // NaviJKRMountMode
    /* 0x40 */ s32 entryNum; // DVD entry number of the archive file
    /* 0x44 */ NaviJKRArcDataInfo* arcInfo;
    /* 0x48 */ NaviJKRDirectory* directories;
    /* 0x4C */ NaviJKRFileEntry* fileEntries;
    /* 0x50 */ u32* expandSizes;
    /* 0x54 */ const char* stringTable;
    /* 0x58 */ s32 unk_0x58;
};

struct NaviJKRAramArchive : NaviJKRArchive {
    /* 0x5C */ s32 compression;
    /* 0x60 */ s32 mountDirection; // NaviJKRMountDirection
    /* 0x64 */ void* aramBlock;
    /* 0x68 */ void* dvdFile;
};

// An archive whose files stay on the disc and are read when they're asked for.
struct NaviJKRDvdArchive : NaviJKRArchive {
    /* 0x5C */ s32 compression;
    /* 0x60 */ s32 mountDirection; // NaviJKRMountDirection
    /* 0x64 */ s32 dataOffset;     // where the files' data starts in the archive file
    /* 0x68 */ void* dvdFile;
};

// A compressed archive: its files are split between main memory, ARAM and the disc.
// fn_801636F8 is its constructor, fn_801638F8 its open(), lbl_80298158 its vtable.
struct NaviJKRCompArchive : NaviJKRArchive {
    /* 0x5C */ s32 compression;
    /* 0x60 */ s32 mountDirection; // NaviJKRMountDirection
    /* 0x64 */ u8* memData;        // the files' data kept in main memory, right after arcInfo
    /* 0x68 */ void* aramBlock;    // the files' data kept in ARAM, if there is any
    /* 0x6C */ s32 dataOffset;     // where the files' data starts in the archive file
    /* 0x70 */ void* dvdFile;
    /* 0x74 */ u32 memDataSize;
    /* 0x78 */ u32 aramDataSize;
    /* 0x7C */ u32 unk_0x7C;
};

// An archive kept whole in main memory.
struct NaviJKRMemArchive : NaviJKRArchive {
    /* 0x5C */ s32 compression;
    /* 0x60 */ s32 mountDirection; // NaviJKRMountDirection
    /* 0x64 */ void* arcHeader;    // the loaded RARC file
    /* 0x68 */ u8* archiveData;    // the files' data, inside the loaded file
    /* 0x6C */ u8 isOpen;          // the archive owns arcHeader and frees it
};

#endif
