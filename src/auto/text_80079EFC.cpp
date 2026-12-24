// Code of main that had no source file yet.
// split_file divides it into the game's real files (file_status shows its range).

#pragma exceptions off
#define JKRFILE_OUT_OF_LINE_DTOR
#include <JSystem/JKernel/JKRArchive.h>

class JKRAram {
public:
    static u32 aramToMainRam(u32, u8*, u32, JKRExpandSwitch, u32, JKRHeap*, int, u32*);
};

inline u8* JKRAramToMainRam(u32 src, u8* const dst, u32 size, JKRExpandSwitch expandSwitch, u32 maxExpandSize, JKRHeap* heap, int id, u32* pSize)
{
    return (u8*)JKRAram::aramToMainRam(src, dst, size, expandSwitch, maxExpandSize, heap, id, pSize);
}

class JUTException {
public:
    static void panic_f(const char*, int, const char*, ...);
};

extern char lbl_8045E0F8[];
extern char lbl_8045E10C[];
extern char lbl_8053B6D0[3];

// Trimmed view of JKRArchive's vtable: slots 0..17 are placeholders, 18/19 are the expand-size virtuals.
class JKRArchiveVirtView {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void setExpandSize(void* entry, u32 size);
    virtual u32 getExpandSize(void* entry);
};

extern void* lbl_80498BB0[];
extern "C" bool JKRAramArchive_open(u8* this_, s32 entryNum);
extern "C" void* __ct__10JKRArchiveFlQ210JKRArchive10EMountMode(void* this_, s32 entryNum, s32 mountMode);
extern "C" void prepend__10JSUPtrListFP10JSUPtrLink(char* list, u8* link);
extern "C" void* fn_8007BC30(void* this_);
extern "C" void* fn_80079EFC(void* this_) {
    fn_8007BC30(this_);
    *(void**)this_ = lbl_80498BB0;
    return this_;
}

extern "C" void* __ct__14JKRAramArchiveFlQ210JKRArchive15EMountDirection(void* this_, s32 entryNum, s32 mountDirection) {
    extern char sVolumeList__13JKRFileLoader[];
    __ct__10JKRArchiveFlQ210JKRArchive10EMountMode(this_, entryNum, 2);
    *(void**)this_ = lbl_80498BB0;
    *(s32*)((u8*)this_ + 0x60) = mountDirection;
    if (JKRAramArchive_open((u8*)this_, entryNum) == 0) {
        return this_;
    }
    *(u32*)((u8*)this_ + 0x2c) = 0x52415243;
    *(u32*)((u8*)this_ + 0x28) = *(u32*)((u8*)this_ + 0x54) + *(u32*)(*(u8**)((u8*)this_ + 0x48) + 0x4);
    prepend__10JSUPtrListFP10JSUPtrLink(sVolumeList__13JKRFileLoader, (u8*)this_ + 0x18);
    *(u8*)((u8*)this_ + 0x30) = 1;
    return this_;
}

extern "C" void free__7JKRHeapFPvP7JKRHeap(void* ptr, void* heap);
extern "C" void remove__10JSUPtrListFP10JSUPtrLink(char* list, u8* link);
extern "C" void __dt__10JKRArchiveFv(void* this_, s32 deleteFlag);
extern "C" void __dl__FPv(void* ptr);
extern "C" void* fn_80079FE8(void* this_, s16 deleteFlag) {
    extern char sVolumeList__13JKRFileLoader[];
    u8* self = (u8*)this_;
    if (self != nullptr) {
        *(void**)self = lbl_80498BB0;
        if (*(u8*)(self + 0x30) == 1) {
            if (*(u8**)(self + 0x44) != nullptr) {
                u8* fileEntry = *(u8**)(self + 0x4c);
                for (u32 i = 0; i < *(u32*)(*(u8**)(self + 0x44) + 0x8); i++) {
                    if (*(void**)(fileEntry + 0x10) != nullptr) {
                        free__7JKRHeapFPvP7JKRHeap(*(void**)(fileEntry + 0x10), *(void**)(self + 0x38));
                    }
                    fileEntry += 0x14;
                }
                free__7JKRHeapFPvP7JKRHeap(*(void**)(self + 0x44), *(void**)(self + 0x38));
                *(void**)(self + 0x44) = nullptr;
            }
            if (*(void**)(self + 0x50) != nullptr) {
                free__7JKRHeapFPvP7JKRHeap(*(void**)(self + 0x50), nullptr);
                *(void**)(self + 0x50) = nullptr;
            }
            if (*(JKRFile**)(self + 0x68) != nullptr) {
                delete *(JKRFile**)(self + 0x68);
            }
            if (*(JKRFile**)(self + 0x64) != nullptr) {
                delete *(JKRFile**)(self + 0x64);
            }
            remove__10JSUPtrListFP10JSUPtrLink(sVolumeList__13JKRFileLoader, self + 0x18);
            *(u8*)(self + 0x30) = 0;
        }
        __dt__10JKRArchiveFv(this_, 0);
        if (deleteFlag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

extern "C" void* __vt__7JKRFile[];
extern "C" void __dt__11JKRDisposerFv(void*, s16);
extern "C" void* __dt__7JKRFileFv(void* this_, s16 deleteFlag) {
    if (this_ != nullptr) {
        *(void**)this_ = __vt__7JKRFile;
        __dt__11JKRDisposerFv(this_, 0);
        if (deleteFlag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

extern "C" bool JKRAramArchive_open(u8* this_, s32 entryNum);
extern "C" void* check_mount_already__10JKRArchiveFlP7JKRHeap(s32 entryNum, void* heap);
extern "C" void prepend__10JSUPtrListFP10JSUPtrLink(char* list, u8* link);
extern "C" void* sCurrentHeap__7JKRHeap;
extern "C" void* sCurrentVolume__13JKRFileLoader;
extern "C" u32 sCurrentDirID__10JKRArchive;
extern "C" char sVolumeList__13JKRFileLoader[];
extern "C" bool fn_8007A198(u8* this_, s32 entryNum, s32 mountDirection) {
    if (entryNum < 0) {
        return 0;
    }
    if (check_mount_already__10JKRArchiveFlP7JKRHeap(entryNum, sCurrentHeap__7JKRHeap) != nullptr) {
        return 0;
    }
    *(u8*)(this_ + 0x30) = 0;
    *(s32*)(this_ + 0x60) = mountDirection;
    *(u8*)(this_ + 0x3c) = 2;
    *(s32*)(this_ + 0x34) = 1;
    *(s32*)(this_ + 0x58) = 2;
    *(void**)(this_ + 0x38) = sCurrentHeap__7JKRHeap;
    *(s32*)(this_ + 0x40) = entryNum;
    if (sCurrentVolume__13JKRFileLoader == nullptr) {
        sCurrentVolume__13JKRFileLoader = this_;
        sCurrentDirID__10JKRArchive = 0;
    }
    if (!JKRAramArchive_open(this_, entryNum)) {
        return 0;
    }
    *(u32*)(this_ + 0x2c) = 0x52415243;
    u8* dirs = *(u8**)(this_ + 0x48);
    *(char**)(this_ + 0x28) = *(char**)(this_ + 0x54) + *(u32*)(dirs + 4);
    prepend__10JSUPtrListFP10JSUPtrLink(sVolumeList__13JKRFileLoader, this_ + 0x18);
    *(u8*)(this_ + 0x30) = 1;
    return 1;
}

extern "C" void fn_8007A298(u8* this_) {
    if (sCurrentVolume__13JKRFileLoader == this_) {
        sCurrentVolume__13JKRFileLoader = nullptr;
    }
    if (*(u8**)(this_ + 0x44) != nullptr) {
        u8* fileEntry = *(u8**)(this_ + 0x4c);
        for (u32 i = 0; i < *(u32*)(*(u8**)(this_ + 0x44) + 0x8); i++) {
            if (*(void**)(fileEntry + 0x10) != nullptr) {
                free__7JKRHeapFPvP7JKRHeap(*(void**)(fileEntry + 0x10), *(void**)(this_ + 0x38));
            }
            fileEntry += 0x14;
        }
        free__7JKRHeapFPvP7JKRHeap(*(void**)(this_ + 0x44), *(void**)(this_ + 0x38));
        *(void**)(this_ + 0x44) = nullptr;
    }
    if (*(JKRFile**)(this_ + 0x68) != nullptr) {
        delete *(JKRFile**)(this_ + 0x68);
    }
    if (*(JKRFile**)(this_ + 0x64) != nullptr) {
        delete *(JKRFile**)(this_ + 0x64);
    }
    remove__10JSUPtrListFP10JSUPtrLink(sVolumeList__13JKRFileLoader, this_ + 0x18);
    *(u8*)(this_ + 0x30) = 0;
}

extern "C" void* __nw__FUlP7JKRHeapi(u32 size, void* heap, s32 align);
extern "C" void* __ct__10JKRDvdFileFl(void* this_, s32 entryNum);
extern "C" void* sSystemHeap__7JKRHeap;
extern "C" void* sAramObject__7JKRAram;
extern "C" void* alloc__7JKRHeapFUli(void* this_, u32 size, s32 align);
extern "C" void free__7JKRHeapFPv(void* this_, void* ptr);
extern "C" void* alloc__11JKRAramHeapFUlQ211JKRAramHeap10EAllocMode(void* this_, u32 size, s32 mode);
extern "C" void DCInvalidateRange(void* ptr, u32 size);
extern "C" void loadToMainRAM__12JKRDvdRipperFlPUc15JKRExpandSwitchUlP7JKRHeapQ212JKRDvdRipper15EAllocDirectionUlPiPUl(s32 entryNum, u8* dst, s32 expandSwitch, u32 length, JKRHeap* heap, s32 allocDirection, u32 srcOffset, s32* compression, u32* pSize);
extern "C" void loadToAram__16JKRDvdAramRipperFlUl15JKRExpandSwitchUlUlPUl(s32 entryNum, u32 aramAddr, s32 expandSwitch, u32 srcLength, u32 length, u32* pSize);
extern "C" s32 abs(s32 value);
extern "C" void* memset(void* dst, s32 value, u32 size);
// JKRAramArchive::open(entryNum): opens the RARC on disc, loads its header and info block
// (nodes, file entries, string table) into the archive's heap, allocates the expanded-size
// table when any file is compressed, and streams the file data into ARAM. Fields:
// 0x38 mHeap, 0x3C mIsMounted, 0x44 mArcInfoBlock, 0x48 mNodes, 0x4C mFiles,
// 0x50 mExpandedSize, 0x54 mStringTable, 0x5C mCompression, 0x60 mMountDirection,
// 0x64 mAramBlock, 0x68 mDvdFile.
extern "C" bool JKRAramArchive_open(u8* this_, s32 entryNum) {
    s32 alignment;
    u8* header;
    u8* fileEntry;
    u8 compressedFiles;
    u8 fileFlags;
    u32 infoSize;
    void* dvdFile;

    *(void**)(this_ + 0x44) = nullptr;
    *(void**)(this_ + 0x48) = nullptr;
    *(void**)(this_ + 0x4c) = nullptr;
    *(void**)(this_ + 0x54) = nullptr;
    *(void**)(this_ + 0x64) = nullptr;

    dvdFile = __nw__FUlP7JKRHeapi(sizeof(JKRDvdFile), sSystemHeap__7JKRHeap, *(s32*)(this_ + 0x60) == 1 ? 4 : -4);
    if (dvdFile != nullptr) {
        dvdFile = __ct__10JKRDvdFileFl(dvdFile, entryNum);
    }
    *(void**)(this_ + 0x68) = dvdFile;
    if (*(void**)(this_ + 0x68) == nullptr) {
        *(u8*)(this_ + 0x3c) = 0;
        return 0;
    }

    // the 0x20-byte RARC header
    header = (u8*)alloc__7JKRHeapFUli(sSystemHeap__7JKRHeap, 0x20, -0x20);
    if (header == nullptr) {
        *(u8*)(this_ + 0x3c) = 0;
        goto cleanup;
    }
    loadToMainRAM__12JKRDvdRipperFlPUc15JKRExpandSwitchUlP7JKRHeapQ212JKRDvdRipper15EAllocDirectionUlPiPUl(entryNum, header, 1, 0x20, nullptr, 1, 0, (s32*)(this_ + 0x5c), nullptr);
    DCInvalidateRange(header, 0x20);

    // the info block, right after the header
    alignment = -0x20;
    if (*(s32*)(this_ + 0x60) == 1) {
        alignment = 0x20;
    }
    infoSize = (*(u32*)(header + 0xc) + 0x1f) & ~0x1f;
    *(void**)(this_ + 0x44) = JKRHeap::alloc(infoSize, alignment, *(JKRHeap**)(this_ + 0x38));
    if (*(void**)(this_ + 0x44) == nullptr) {
        *(u8*)(this_ + 0x3c) = 0;
        goto cleanup;
    }
    loadToMainRAM__12JKRDvdRipperFlPUc15JKRExpandSwitchUlP7JKRHeapQ212JKRDvdRipper15EAllocDirectionUlPiPUl(entryNum, *(u8**)(this_ + 0x44), 1, infoSize, nullptr, 1, 0x20, nullptr, nullptr);
    DCInvalidateRange(*(void**)(this_ + 0x44), infoSize);

    *(u8**)(this_ + 0x48) = *(u8**)(this_ + 0x44) + *(u32*)(*(u8**)(this_ + 0x44) + 4);
    *(u8**)(this_ + 0x4c) = *(u8**)(this_ + 0x44) + *(u32*)(*(u8**)(this_ + 0x44) + 0xc);
    *(u8**)(this_ + 0x54) = *(u8**)(this_ + 0x44) + *(u32*)(*(u8**)(this_ + 0x44) + 0x14);
    *(void**)(this_ + 0x50) = nullptr;

    // any file both a real file (bit 0) and compressed (bit 2)?
    compressedFiles = 0;
    fileEntry = *(u8**)(this_ + 0x4c);
    for (u32 i = 0, fileCount = *(u32*)(*(u8**)(this_ + 0x44) + 8); i < fileCount; i++) {
        fileFlags = *(u32*)(fileEntry + 4) >> 24;
        if (fileFlags & 1) {
            compressedFiles |= fileFlags & 4;
        }
        fileEntry += 0x14;
    }
    if (compressedFiles != 0) {
        s32 expandAlign = abs(alignment);
        *(void**)(this_ + 0x50) = JKRHeap::alloc(*(u32*)(*(u8**)(this_ + 0x44) + 8) << 2, expandAlign, *(JKRHeap**)(this_ + 0x38));
        if (*(void**)(this_ + 0x50) == nullptr) {
            free__7JKRHeapFPvP7JKRHeap(*(void**)(this_ + 0x44), nullptr);
            *(u8*)(this_ + 0x3c) = 0;
            goto cleanup;
        }
        memset(*(void**)(this_ + 0x50), 0, *(u32*)(*(u8**)(this_ + 0x44) + 8) << 2);
    }

    // the file data goes to ARAM
    {
        u32 aramSize = (*(u32*)(header + 0x10) + 0x1f) & ~0x1f;
        *(void**)(this_ + 0x64) = alloc__11JKRAramHeapFUlQ211JKRAramHeap10EAllocMode(*(void**)((u8*)sAramObject__7JKRAram + 0x94), aramSize, *(s32*)(this_ + 0x60) == 1 ? 0 : 1);
    }
    if (*(void**)(this_ + 0x64) == nullptr) {
        if (*(void**)(this_ + 0x44) != nullptr) {
            free__7JKRHeapFPvP7JKRHeap(*(void**)(this_ + 0x44), nullptr);
        }
        if (*(void**)(this_ + 0x50) != nullptr) {
            free__7JKRHeapFPvP7JKRHeap(*(void**)(this_ + 0x50), nullptr);
        }
        *(u8*)(this_ + 0x3c) = 0;
    } else {
        loadToAram__16JKRDvdAramRipperFlUl15JKRExpandSwitchUlUlPUl(entryNum, *(u32*)(*(u8**)(this_ + 0x64) + 0x14), 1, *(u32*)(header + 8) + *(u32*)(header + 0xc), 0, nullptr);
    }

cleanup:
    if (header != nullptr) {
        free__7JKRHeapFPv(sSystemHeap__7JKRHeap, header);
    }
    if (*(u8*)(this_ + 0x3c) == 0) {
        if (*(JKRFile**)(this_ + 0x68) != nullptr) {
            delete *(JKRFile**)(this_ + 0x68);
        }
        return 0;
    }
    return 1;
}

extern "C" void* fn_8007A6CC(u8* this_, u8* entry, u32* pSize) {
    u32 sizeptr;
    u8* data;
    if (pSize == nullptr) {
        pSize = &sizeptr;
    }
    u32 flag = *(u32*)(entry + 0x4);
    int compression;
    if ((flag >> 24 & 4) == 0) {
        compression = 0;
    } else if (flag >> 24 & 0x80) {
        compression = 2;
    } else {
        compression = 1;
    }

    if (*(void**)(entry + 0x10) == nullptr) {
        u8* block = *(u8**)(this_ + 0x64);
        u32 size = JKRAramArchive::fetchResource_subroutine(*(u32*)(entry + 0x8) + *(u32*)(block + 0x14), *(u32*)(entry + 0xc), *(JKRHeap**)(this_ + 0x38), compression, &data);
        *pSize = size;
        if (size == 0) {
            return nullptr;
        }
        *(void**)(entry + 0x10) = data;
        if (compression == 2) {
            ((JKRArchiveVirtView*)this_)->setExpandSize(entry, *pSize);
        }
    } else if (compression == 2) {
        *pSize = ((JKRArchiveVirtView*)this_)->getExpandSize(entry);
    } else {
        *pSize = *(u32*)(entry + 0xc);
    }
    return *(void**)(entry + 0x10);
}

extern "C" void* fn_8007A7F0(JKRAramArchive* this_, void* data, u32 compressedSize, JKRArchive::SDIFileEntry* fileEntry, u32* pSize) {
    u32 fileSize = fileEntry->mSize;
    if (fileSize > compressedSize) {
        fileSize = compressedSize;
    }
    u32 flag = fileEntry->mFlag;
    int compression;
    if ((flag >> 24 & 4) == 0) compression = 0;
    else if (flag >> 24 & 0x80) compression = 2;
    else compression = 1;
    if (fileEntry->mData == nullptr) {
        u8* block = *(u8**)((u8*)this_ + 0x64);
        fileSize = JKRAramArchive::fetchResource_subroutine(fileEntry->mDataOffset + *(u32*)(block + 0x14), fileSize, (u8*)data, compressedSize & ~0x1f, compression);
    } else {
        if (compression == 2) {
            u32 expandSize = this_->getExpandSize(fileEntry);
            if (expandSize != 0) fileSize = expandSize;
        }
        if (fileSize > compressedSize) fileSize = compressedSize;
        JKRHeap::copyMemory(data, fileEntry->mData, fileSize);
    }
    if (pSize != nullptr) *pSize = fileSize;
    return data;
}

u32 JKRAramArchive::fetchResource_subroutine(u32 aramAddr, u32 length, u8* dst, u32 dstLength, int compression)
{
    u32 result;
    u32 size = (length + 0x1f) & ~0x1f;
    u32 alignedDstLength = dstLength & ~0x1f;

    switch (compression) {
    case 0:
        if (size > alignedDstLength) {
            size = alignedDstLength;
        }
        JKRAram::aramToMainRam(aramAddr, dst, size, EXPAND_SWITCH_DEFAULT, alignedDstLength, NULL, -1, &result);
        return result;
    case 1:
    case 2:
        JKRAram::aramToMainRam(aramAddr, dst, size, EXPAND_SWITCH_DECOMPRESS, alignedDstLength, NULL, -1, &result);
        return result;
    default:
        JUTException::panic_f(lbl_8045E0F8, 0x28f, lbl_8053B6D0, lbl_8045E10C);
        return 0;
    }
}

u32 JKRAramArchive::fetchResource_subroutine(u32 aramAddr, u32 length, JKRHeap* heap, int compression, u8** pBuf)
{
    u32 result;
    u32 expandSize;
    u8* buf;
    u32 size = (length + 0x1f) & ~0x1f;

    switch (compression) {
    case 0: {
        u8* data = (u8*)JKRAllocFromHeap(heap, size, 0x20);
        JKRAramToMainRam(aramAddr, data, size, EXPAND_SWITCH_DEFAULT, size, NULL, -1, NULL);
        *pBuf = data;
        return length;
    }
    case 1:
    case 2:
        u8 header[64];
        buf = (u8*)(((u32)header + 0x1f) & ~0x1f);
        JKRAramToMainRam(aramAddr, buf, 0x20, EXPAND_SWITCH_DEFAULT, 0, NULL, -1, NULL);
        expandSize = (buf[4] << 0x18) | (buf[5] << 0x10) | (buf[6] << 8) | buf[7];
        length = (expandSize + 0x1f) & ~0x1f;
        buf = (u8*)JKRAllocFromHeap(heap, length, 0x20);
        JKRAramToMainRam(aramAddr, buf, size, EXPAND_SWITCH_DECOMPRESS, length, heap, -1, &result);
        *pBuf = buf;
        return result;
    default:
        JUTException::panic_f(lbl_8045E0F8, 0x2c9, lbl_8053B6D0, lbl_8045E10C);
        return 0;
    }
}

extern "C" void* findPtrResource__10JKRArchiveCFPCv(void* this_, const void* resource);
extern "C" u32 fn_8007AAF8(const void* this_, const void* resource) {
    if (*(const u32*)((const u8*)this_ + 0x50) == 0) {
        return ((JKRArchive*)this_)->getResSize(resource);
    }
    JKRArchive::SDIFileEntry* fileEntry = ((JKRArchive*)this_)->findPtrResource(resource);
    if (fileEntry == nullptr) {
        return 0xffffffff;
    }
    if ((fileEntry->mFlag >> 24 & 4) == 0) {
        return ((JKRArchive*)this_)->getResSize(resource);
    }
    u32 expandSize = ((JKRArchive*)this_)->getExpandSize(fileEntry);
    if (expandSize != 0) {
        return expandSize;
    }
    u8 buf[64];
    u8* bufPtr = (u8*)(((u32)buf + 31) & ~31);
    u8* block = *(u8**)((u8*)this_ + 0x64);
    JKRAram::aramToMainRam(fileEntry->mDataOffset + *(u32*)(block + 0x14), bufPtr, 0x20, EXPAND_SWITCH_DEFAULT, 0, nullptr, -1, nullptr);
    expandSize = (bufPtr[4] << 24) | (bufPtr[5] << 16) | (bufPtr[6] << 8) | bufPtr[7];
    ((JKRArchive*)this_)->setExpandSize(fileEntry, expandSize);
    return expandSize;
}

