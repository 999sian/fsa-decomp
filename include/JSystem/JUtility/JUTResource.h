#ifndef _JSYSTEM_JUT_JUTRESOURCE_H
#define _JSYSTEM_JUT_JUTRESOURCE_H

#include "types.h"

struct JSUInputStream;
struct JKRArchive;

struct JUTResReference
{
    enum ResType
    {
        RESTYPE_Null = 0,
        RESTYPE_Unk1 = 1,    // loads nothing
        RESTYPE_Archive = 2, // a resource's type and name, looked up in the archives
        RESTYPE_File = 3,    // a path, looked up in the given archive or file loader
        RESTYPE_Path = 4,    // a full path, looked up in all the mounted volumes
    };

    JUTResReference() { mType = 0; }

    void *getResource(JSUInputStream *, u32, JKRArchive *);
    void *getResource(void const *, u32, JKRArchive *);
    void *getResource(u32, JKRArchive *);

    inline void setInfo(const u8 &type, const u8 &len)
    {
        mType = type;
        mNameLength = len;
    }

    u8 mType;          // _00, see ResType enum
    u8 mNameLength;    // _01
    char mName[0x100]; // _02
};

#endif