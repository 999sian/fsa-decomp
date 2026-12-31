#include <dolphin/os.h>
#include "JSystem/JUtility/JUTDirectFile.h"

int JUTDirectFile::fetch32byte()
{
    mToRead = mLength - ALIGN_PREV(mPos, DVD_MIN_TRANSFER_SIZE);

    if (mToRead > JUTDF_BUFSIZE)
    {
        mToRead = JUTDF_BUFSIZE;
    }
    int interrupts = OSEnableInterrupts();
    int readRes = DVDReadAsync(&mFileInfo, mSectorStart, ALIGN_NEXT(mToRead, DVD_MIN_TRANSFER_SIZE),
                               ALIGN_PREV(mPos, DVD_MIN_TRANSFER_SIZE), nullptr);
    OSRestoreInterrupts(interrupts);
    if (!readRes)
    {
        return -1;
    }
    else
    {
        interrupts = OSEnableInterrupts();
        while (DVDGetCommandBlockStatus(&mFileInfo.cb))
        {
            ;
        }
        OSRestoreInterrupts(interrupts);
        return mToRead;
    }
}

JUTDirectFile::JUTDirectFile()
{
    mLength = 0;
    mPos = 0;
    mToRead = 0;
    mSectorStart = (u8 *)ALIGN_NEXT((u32)mBuffer, DVD_MIN_TRANSFER_SIZE);
    mIsOpen = false;
}

JUTDirectFile::~JUTDirectFile() { mIsOpen = false; }

bool JUTDirectFile::fopen(const char *filename)
{
    if (!filename)
    {
        return false;
    }

    int interrupts = OSEnableInterrupts();
    int dvdRes = DVDOpen(const_cast<char *>(filename), &mFileInfo);
    OSRestoreInterrupts(interrupts);

    if (!dvdRes)
    {
        mIsOpen = false;
        return false;
    }

    int interrupts2 = OSEnableInterrupts();
    mLength = mFileInfo.length;
    OSRestoreInterrupts(interrupts2);

    mPos = 0;
    mIsOpen = true;
    return true;
}

void JUTDirectFile::fclose()
{
    if (mIsOpen)
    {
        int interrupts = OSEnableInterrupts();
        DVDClose(&mFileInfo);
        OSRestoreInterrupts(interrupts);
        mIsOpen = false;
    }
}
// Read up to capacity - 1 bytes across DVD sectors, including the first newline if encountered.
int JUTDirectFile::fgets(void *destination, int capacity)
{
    if (!mIsOpen)
    {
        return -1;
    }

    if (capacity == 0)
    {
        return 0;
    }

    if (capacity == 1)
    {
        return 1;
    }

    if (!destination)
    {
        return -1;
    }

    if (mPos >= mLength)
    {
        return -1;
    }

    int maxBytes;
    u8 *out = (u8 *)destination;
    maxBytes = capacity - 1;
    int bytesRead = 0;

    while (mPos < mLength)
    {
        if (mToRead == 0 && fetch32byte() < 0)
        {
            return -1;
        }

        u32 sectorOffset = mPos & (JUTDF_BUFSIZE - 1);
        u32 chunkSize = (mToRead - sectorOffset);
        if (bytesRead + chunkSize > maxBytes)
        {
            chunkSize = capacity - bytesRead - 1;
        }

        BOOL foundNewline = FALSE;
        for (int i = 0; i < chunkSize; i++)
        {
            u8 byte = mSectorStart[sectorOffset++];
            *out++ = byte;

            if (byte == '\n')
            {
                chunkSize = i + 1;
                foundNewline = TRUE;
                break;
            }
        }

        if (sectorOffset >= JUTDF_BUFSIZE)
        {
            mToRead = 0;
        }

        if (foundNewline == TRUE)
        {
            bytesRead += chunkSize;
            *out = '\0';
            mPos += chunkSize;
            break;
        }

        bytesRead += chunkSize;
        mPos += chunkSize;

        if (bytesRead >= maxBytes)
        {
            *out = '\0';
            break;
        }
    }

    if (mPos >= mLength)
    {
        *out = '\0';
    }

    return bytesRead;
}
