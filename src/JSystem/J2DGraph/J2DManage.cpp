#include "types.h"
#include "string.h"
#include "JSystem/J2D/J2DManage.h"
#include "JSystem/JUtility/JUTResource.h"

void* J2DDataManage::get(const char* name)
{
    for (J2DDataLink* elem = mHead; elem; elem = elem->mNext) {
        if (!strcmp(elem->mName, name)) {
            return elem->mValue;
        }
    }
    return nullptr;
}

/**
 * Reads a resource reference from the stream and returns the data registered under its name, or null if the
 * name is empty or nothing goes by it. A reference is its type (JUTResReference::ResType, ignored here), the
 * length of its name, then the name, not terminated.
 */
void* J2DDataManage::get(JSUInputStream* stream)
{
    stream->skip(1); // the type

    u8 nameLen = stream->readU8();

    if (nameLen == 0) {
        return nullptr;
    } else {
        char name[0x101];
        stream->read(&name, nameLen);
        name[nameLen] = 0;
        return get(name);
    }
}

s8* J2DResReference::getResReference(u16 idx) const
{
    if ((mCount <= idx) || (idx == 0xFFFF)) {
        return nullptr;
    }

    return (((s8*)this) + mOffsets[idx]);
}

/**
 * Returns the name of the resource that reference idx is for, without the directories if it's a full path.
 * It's empty if there is no such reference. The name is in a static buffer that the next call overwrites.
 * A reference is its type (JUTResReference::ResType), the length of its name, then the name, not terminated.
 */
char* J2DResReference::getName(u16 idx) const
{
    static char p_name[0x101];

    s8* ref = getResReference(idx);

    if (ref == nullptr) {
        p_name[0] = 0;
        return p_name;
    }

    switch (ref[0]) {
    case JUTResReference::RESTYPE_Archive:
    case JUTResReference::RESTYPE_File:
        for (int i = 0; i < ref[1]; i++) {
            p_name[i] = ref[2 + i];
        }
        p_name[ref[1]] = 0;
        break;
    case JUTResReference::RESTYPE_Path: {
        // Go back from the last character to the last slash.
        int refIdx = ref[1] + 1;
        while (refIdx >= 2) {
            if (ref[refIdx] == '\\' || ref[refIdx] == '/') {
                break;
            }
            refIdx--;
        }

        int nameIdx = 0;
        refIdx++;
        while (refIdx < ref[1] + 2) {
            p_name[nameIdx] = ref[refIdx];
            nameIdx++;
            refIdx++;
        }

        p_name[nameIdx] = 0;
        break;
    }
    default:
        p_name[0] = 0;
    }

    return p_name;
}
