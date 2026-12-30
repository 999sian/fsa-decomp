#ifndef GAME_FSASOUNDINFO_H
#define GAME_FSASOUNDINFO_H

#include "JSystem/JAudio/Interface/JAIStreamDataMgr.h"
#include "JSystem/JAudio/JAUAudience.h"
#include "JSystem/JAudio/JAUSoundTable.h"

// The audio manager registers the JAUSoundInfo base at +4, not the JAISoundInfo at +0.
class FsaSoundInfo : public JAISoundInfo, public JAUSoundInfo, public JAIStreamDataMgr {
public:
    FsaSoundInfo() : JAISoundInfo(true), JAUSoundInfo(true), mSoundTable(NULL) {}
    virtual u32 getSoundType(JAISoundID) const;
    virtual int getCategory(JAISoundID) const;
    virtual u32 getPriority(JAISoundID) const;
    virtual void getSeInfo(JAISoundID, JAISe*) const;
    virtual void getSeqInfo(JAISoundID, JAISeq*) const;
    virtual void getStreamInfo(JAISoundID, JAIStream*) const;
    virtual ~FsaSoundInfo();
    virtual u16 getAudibleSw(JAISoundID) const;
    virtual u16 getBgmSeqResourceID(JAISoundID) const;
    virtual u8 getTypeID(JAISoundID) const;
    virtual u32 getSwBit(JAISoundID) const;
    virtual bool hasPriorityFlags(JAISoundID) const;
    virtual s32 getStreamFileEntry(JAISoundID);

    void getSoundInfo(JAISoundID, JAISound*) const;
    /* 0x0C */ JAUSoundTable* mSoundTable;
};

#endif
