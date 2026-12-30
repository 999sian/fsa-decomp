#include "Game/FsaSoundInfo.h"
#include "JSystem/JAudio/Interface/JAISe.h"
#include "JSystem/JAudio/Interface/JAISeq.h"


inline void FsaSoundInfo::getSoundInfo(JAISoundID soundID, JAISound* sound) const {
    const u8* data = (const u8*)mSoundTable->getData(soundID);
    u8 typeID = mSoundTable->getTypeID(soundID);
    if (data != NULL) {
        switch (typeID) {
        case 0x10:
            sound->params_.mProperty._0 = data[2] / 127.0f;
            break;
        case 0x12:
            sound->params_.mProperty._0 = data[2] / 127.0f;
            break;
        case 0x11:
            sound->params_.mProperty._0 = data[2] / 127.0f;
            break;
        }
    }
}

FsaSoundInfo::~FsaSoundInfo() {}

s32 FsaSoundInfo::getStreamFileEntry(JAISoundID) {
    return -1;
}

void FsaSoundInfo::getStreamInfo(JAISoundID, JAIStream*) const {}

void FsaSoundInfo::getSeqInfo(JAISoundID soundID, JAISeq* seq) const {
    getSoundInfo(soundID, seq);
}

#pragma opt_lifetimes reset
void FsaSoundInfo::getSeInfo(JAISoundID soundID, JAISe* se) const {
    getSoundInfo(soundID, se);
}

u32 FsaSoundInfo::getPriority(JAISoundID soundID) const {
    const JAUSoundTableItem* data = mSoundTable->getData(soundID);
    u8 typeID = mSoundTable->getTypeID(soundID);
    if (data != NULL) {
        switch (typeID) {
        case 0x10:
            return 0xff - data->_1;
        case 0x12:
            return 0xff - data->_1;
        case 0x11:
            return 0xff - data->_1;
        }
    }
    return 0;
}

#pragma opt_lifetimes off
bool FsaSoundInfo::hasPriorityFlags(JAISoundID soundID) const {
    const JAUSoundTableItem* data = mSoundTable->getData(soundID);
    u8 typeID = mSoundTable->getTypeID(soundID);
    if (data != NULL) {
        if (typeID & 0x10) {
            return (data->mPriority >> 2) != 0;
        }
        if (typeID & 0x12) {
            return (data->mPriority >> 2) != 0;
        }
    }
    return 0;
}

#pragma opt_lifetimes reset
u32 FsaSoundInfo::getSwBit(JAISoundID soundID) const {
    const JAUSoundTableItem* data = mSoundTable->getData(soundID);
    u8 typeID = mSoundTable->getTypeID(soundID);
    if (data != NULL) {
        switch (typeID) {
        case 0x11:
            return data->mSwBit;
        case 0x10:
            return data->mSwBit;
        default:
            break;
        }
    }
    return -1;
}

#pragma opt_propagation reset
u8 FsaSoundInfo::getTypeID(JAISoundID soundID) const {
    const JAUSoundTableItem* data = mSoundTable->getData(soundID);
    u8 typeID = mSoundTable->getTypeID(soundID);
    if (data != NULL) {
        switch (typeID) {
        case 0x11: return data->_8;
        }
    }
    return 0xff;
}

#pragma opt_lifetimes off
u16 FsaSoundInfo::getAudibleSw(JAISoundID soundID) const {
    const JAUSoundTableItem* data = mSoundTable->getData(soundID);
    u8 typeID = mSoundTable->getTypeID(soundID);
    if (data != NULL) {
        switch (typeID) {
        case 0x10: {
            u16 result = 0xf0;
            u32 flags = getSwBit(soundID);
            if ((flags & 1) == 0) {
                result = 0x8f0;
            }
            if ((flags & 2) == 0) {
                result += 0x400;
            }
            if ((flags & 4) == 0) {
                result += 0x200;
            }
            if ((flags & 0x20) != 0) {
                result += 0x100;
            }
            if ((flags & 0x800000) != 0) {
                result += 1;
            }
            if (soundID.mId.mBytes.mGroupId == 6) {
                result &= 0xff7f;
            }
            return result;
        }
        }
    }
    return 0xffff;
}

#pragma opt_lifetimes reset
int FsaSoundInfo::getCategory(JAISoundID soundID) const {
    if (soundID.mId.mBytes.mSectionId == 1) {
        return getTypeID(soundID) - 1;
    }
    return soundID.mId.mBytes.mGroupId;
}

u32 FsaSoundInfo::getSoundType(JAISoundID soundID) const {
    switch (soundID.mId.mBytes.mSectionId) {
    case 0:
        return 0;
    case 1:
        return 1;
    default:
        return -1;
    }
}

#pragma opt_lifetimes off
u16 FsaSoundInfo::getBgmSeqResourceID(JAISoundID soundID) const {
    const JAUSoundTableItem* data = mSoundTable->getData(soundID);
    u8 typeID = mSoundTable->getTypeID(soundID);
    if (data != NULL) {
        switch (typeID) {
        case 0x11: return data->mSeqResourceID;
        }
    }
    return 0xffff;
}
#pragma opt_lifetimes reset

#include "Game/SinitPoolChain.h"
