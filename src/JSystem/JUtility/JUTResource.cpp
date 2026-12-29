#include <string.h>
#include "JSystem/JUtility/JUTResource.h"
#include "JSystem/JSupport/JSUStream.h"
#include "JSystem/JKernel/JKRArchive.h"


void *JUTResReference::getResource(JSUInputStream *stream, u32 resType, JKRArchive *archive)
{
    stream->read(&mType, 1);
    stream->read(&mNameLength, 1);
    stream->read(&mName, mNameLength);

    if (mType == RESTYPE_Archive || mType == RESTYPE_File || mType == RESTYPE_Path)
    {
        mName[mNameLength] = 0;
    }

    return getResource(resType, archive);
}

void *JUTResReference::getResource(const void *data, u32 resType, JKRArchive *archive)
{
    setInfo(((u8 *)data)[0], ((u8 *)data)[1]);

    if (mNameLength != 0)
    {
        memcpy(&mName, &((u8 *)data)[2], mNameLength);
    }

    if (mType == RESTYPE_Archive || mType == RESTYPE_File || mType == RESTYPE_Path)
    {
        mName[mNameLength] = 0;
    }

    return getResource(resType, archive);
}

void *JUTResReference::getResource(u32 resType, JKRArchive *archive)
{
    void *res = nullptr;
    switch (mType)
    {
    case RESTYPE_Unk1:
        break;
    case RESTYPE_Archive:
        res = JKRArchive::getGlbResource(resType, mName, archive);
        break;
    case RESTYPE_File:
        res = JKRFileLoader::getGlbResource(mName, archive);
        break;
    case RESTYPE_Path:
        res = JKRFileLoader::getGlbResource(mName);
        break;
    }

    return res;
}