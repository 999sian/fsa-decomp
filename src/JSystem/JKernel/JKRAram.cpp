#include <string.h>

#include <dolphin/ar/ar.h>
#include <dolphin/ar/arq.h>
#include <JSystem/JKernel/JKRAram.h>
#include <JSystem/JKernel/JKRAramPiece.h>
#include <JSystem/JKernel/JKRExpHeap.h>
#include <JSystem/JUtility/JUTDbg.h>

JSUList<JKRAMCommand> JKRAram::sAramCommandList;
JKRAram* JKRAram::sAramObject;
u32 JKRAram::sSZSBufferSize = 0x400;

JKRAram *JKRAram::create(u32 aram_audio_buffer_size, u32 aram_audio_graph_size,
                         s32 streamPriority, s32 decomp_priority, s32 piece_priority)
{
    if (!sAramObject) {
        sAramObject = new (JKRGetSystemHeap(), 0)
            JKRAram(aram_audio_buffer_size, aram_audio_graph_size, piece_priority);
    }

    JKRCreateAramStreamManager(streamPriority);
    JKRCreateDecompManager(decomp_priority);
    sAramObject->resume();
    return sAramObject;
}

OSMessage JKRAram::sMessageBuffer[4] = {
    nullptr,
    nullptr,
    nullptr,
    nullptr,
};

OSMessageQueue JKRAram::sMessageQueue = {0};

JKRAram::JKRAram(u32 bufSize, u32 graphSize, s32 priority) : JKRThread(0x4000, 0x10, priority) {
    u32 aramBase = ARInit(mStackArray, ARRAY_SIZE(mStackArray));
    ARQInit();

    u32 aramSize = ARGetSize();
    JUT_REPORT_MSG("ARAM size = %08x\n", aramSize);
    mAudioMemorySize = bufSize;
    if(graphSize == 0xffffffff) {
        mGraphMemorySize = aramSize - bufSize - aramBase;
        mUserMemorySize = 0;
    }
    else {
        mGraphMemorySize = graphSize;
        mUserMemorySize = (aramSize - (bufSize + graphSize) - aramBase);
    }

    mAudioMemoryPtr = ARAlloc(mAudioMemorySize);
    mGraphMemoryPtr = ARAlloc(mGraphMemorySize);

    if (mUserMemorySize != 0) { // ternary?
        mUserMemoryPtr = ARAlloc(mUserMemorySize);
    } else {        
        mUserMemoryPtr = nullptr;
    }

    JUT_REPORT_MSG("ARAM audio area %08x: %08x\n", mAudioMemoryPtr, mAudioMemorySize);
    JUT_REPORT_MSG("ARAM graph area %08x: %08x\n", mGraphMemoryPtr, mGraphMemorySize);
    JUT_REPORT_MSG("ARAM  user area %08x: %08x\n", mUserMemoryPtr, mUserMemorySize);

    mAramHeap = new (JKRHeap::getSystemHeap(), 0) JKRAramHeap(mGraphMemoryPtr, mGraphMemorySize);
}

JKRAram::~JKRAram() {
    sAramObject = nullptr;
    if (mAramHeap)
        delete mAramHeap;
}

void* JKRAram::run() {
    int result;
    JKRAMCommand* command;
    JKRAramCommand* message;
    OSInitMessageQueue(&sMessageQueue, sMessageBuffer, 4);
    do {
        OSReceiveMessage(&sMessageQueue, (OSMessage*)&message, OS_MESSAGE_BLOCK);
        result = message->_00;
        command = (JKRAMCommand*)message->command;
        delete message;

        switch (result) {
        case 1:
            JKRAramPiece::startDMA(command);
            break;
        }
    } while (true);
}

void JKRAram::checkOkAddress(u8* addr, u32 size, JKRAramBlock* block, u32 param_4) {
    if (!IS_ALIGNED((u32)addr, 0x20) && !IS_ALIGNED(size, 0x20)) {
#line 219
        JUT_PANIC(":::address not 32Byte aligned.");
    }
}

void JKRAram::changeGroupIdIfNeed(u8* data, int groupId) {
    JKRHeap *currentHeap = JKRGetCurrentHeap();
    if (currentHeap->getHeapType() == 'EXPH' && groupId >= 0) {
        JKRExpHeap::CMemBlock *block = (JKRExpHeap::CMemBlock *)(data + -0x10);
        block->newGroupId(groupId);
    }
}

// i really need/figure out better parameter names
JKRAramBlock *JKRAram::mainRamToAram(u8 *src, u32 aramAddress, u32 transferSize, JKRExpandSwitch expandSwitch, u32 bufferSize, JKRHeap *heap, int groupId, u32 *outTransferSize)
{
    // Copy to ARAM, expanding compressed input first and allocating a block if no address was supplied.
    JKRAramBlock *block = nullptr;
    checkOkAddress(src, aramAddress, nullptr, 0);
    if (expandSwitch == EXPAND_SWITCH_DECOMPRESS)
    {
        expandSwitch = (JKRCheckCompressed_noASR(src) == JKRCOMPRESSION_NONE) ? EXPAND_SWITCH_DEFAULT : EXPAND_SWITCH_DECOMPRESS;
    }
    if (expandSwitch == EXPAND_SWITCH_DECOMPRESS)
    {
        u32 expandedSize = JKRDecompExpandSize(src);
        if (bufferSize == 0 || bufferSize > expandedSize)
        {
            bufferSize = ALIGN_NEXT(expandedSize, 32);
        }
        if (aramAddress == 0)
        {
            block = JKRAllocFromAram(bufferSize, JKRAramHeap::AM_Head);
            if (block == nullptr)
                return nullptr;

            block->newGroupID(decideAramGroupId(groupId));
            aramAddress = block->getAddress();
        }
        if (transferSize == 0 || transferSize > expandedSize)
            transferSize = ALIGN_NEXT(expandedSize, 32);

        if (transferSize > bufferSize)
            transferSize = bufferSize;

        void *expandedData = JKRAllocFromHeap(heap, bufferSize, -32);
        if (expandedData == nullptr)
        {
            if (block != nullptr)
            {
                JKRFreeToAram(block);
            }
            block = nullptr;
        }
        else
        {
            JKRDecompress(src, (u8 *)expandedData, bufferSize, 0);
            JKRAramPcs(JKR_MAIN_TO_ARAM, (u32)expandedData, aramAddress, transferSize, block);
            JKRFreeToHeap(heap, expandedData);
            block = block == nullptr ? (JKRAramBlock *)-1 : block;
            if (outTransferSize != nullptr)
            {
                *outTransferSize = transferSize;
            }
        }
    }
    else
    {
        if (bufferSize != 0 && transferSize > bufferSize)
            transferSize = bufferSize;
        if (aramAddress == 0)
        {
            block = JKRAllocFromAram(transferSize, JKRAramHeap::AM_Head);
            block->newGroupID(decideAramGroupId(groupId));
            if (block == nullptr)
                return nullptr;

            aramAddress = block->getAddress();
        }

        JKRAramPcs(JKR_MAIN_TO_ARAM, (u32)src, aramAddress, transferSize, block);
        block = block == nullptr ? (JKRAramBlock *)-1 : block;
        if (outTransferSize != nullptr)
            *outTransferSize = transferSize;
    }
    return block;
}

// Copies size bytes from ARAM to main RAM (allocating the buffer from heap if none is given),
// decompressing Yaz0/Yay0 data when asked; returns the buffer and stores the result size in pSize.
u8 *JKRAram::aramToMainRam(u32 address, u8 *buf, u32 size, JKRExpandSwitch expandSwitch, u32 maxExpandSize, JKRHeap *heap, int id, u32 *pSize)
{
    int compression = JKRCOMPRESSION_NONE;
    if (pSize != nullptr)
        *pSize = 0;

    checkOkAddress(buf, address, nullptr, 0);

    u32 expandSize;
    if (expandSwitch == EXPAND_SWITCH_DECOMPRESS)
    {
        u8 header[64];
        u8 *alignedHeader = (u8 *)ALIGN_NEXT((u32)header, 32);
        JKRAramPcs(1, address, (u32)alignedHeader, sizeof(header) / 2, nullptr);
        compression = JKRCheckCompressed_noASR(alignedHeader);
        expandSize = JKRDecompExpandSize(alignedHeader);
    }

    if (compression == JKRCOMPRESSION_YAZ0)
    {
        if (maxExpandSize != 0 && maxExpandSize < expandSize)
            expandSize = maxExpandSize;

        if (buf == nullptr)
            buf = (u8 *)JKRAllocFromHeap(heap, expandSize, 32);
        if (buf == nullptr)
            return nullptr;
        else
        {
            changeGroupIdIfNeed(buf, id);
            JKRDecompressFromAramToMainRam(address, buf, size, expandSize, 0, pSize);
            return buf;
        }
    }
    else if (compression == JKRCOMPRESSION_YAY0)
    {
        u8 *szpSpace = (u8 *)JKRAllocFromHeap(heap, size, -32);
        if (szpSpace == nullptr)
        {
            return nullptr;
        }
        else
        {
            JKRAramPcs(1, address, (u32)szpSpace, size, nullptr);
            if (maxExpandSize != 0 && maxExpandSize < expandSize)
                expandSize = maxExpandSize;

            if (buf == nullptr)
            {
                buf = (u8 *)JKRAllocFromHeap(heap, expandSize, 32);
            }

            if (buf == nullptr)
            {
                JKRFree(szpSpace);
                return nullptr;
            }
            else
            {
                changeGroupIdIfNeed(buf, id);
                JKRDecompress(szpSpace, buf, expandSize, 0);
                JKRFreeToHeap(heap, szpSpace);
                if (pSize != nullptr)
                {
                    *pSize = expandSize;
                }
                return buf;
            }
        }
    }
    else // not compressed (or ASR)
    {
        if (buf == nullptr)
            buf = (u8 *)JKRAllocFromHeap(heap, size, 32);
        if (buf == nullptr)
        {
            return nullptr;
        }
        else
        {
            changeGroupIdIfNeed(buf, id);
            JKRAramPcs(1, address, (u32)buf, size, nullptr);
            if (pSize != nullptr)
            {
                *pSize = size;
            }
            return buf;
        }
    }
}

static OSMutex decompMutex;

static u8 *szpBuf;
static u8 *szpEnd;
static u8 *refBuf;
static u8 *refEnd;
static u8 *refCurrent;
static u32 srcOffset;
static u32 transLeft;
static u8 *srcLimit;
static u32 srcAddress;
static u32 fileOffset;
static u32 readCount;
static u32 maxDest;
static bool isInitMutex;
static u32 *tsPtr;
static u32 tsArea;

static u8 *firstSrcData();
static u8 *nextSrcData(u8 *current);
static int decompSZS_subroutine(u8 *src, u8 *dest);

// aramSync__7JKRAramFP12JKRAMCommandi is unused but does generate a string
void JKRAram::aramSync(JKRAMCommand *, int) {
    JUT_REPORT_MSG("bad aramSync\n");
}

int JKRDecompressFromAramToMainRam(u32 src, void *dst, u32 srcLength, u32 dstLength, u32 offset, u32 *resourceSize)
{
    BOOL interrupts = OSDisableInterrupts();
    if (isInitMutex == false)
    {
        OSInitMutex(&decompMutex);
        isInitMutex = true;
    }
    OSRestoreInterrupts(interrupts);
    OSLockMutex(&decompMutex);

    u32 szsBufferSize = JKRAram::getSZSBufferSize();
    szpBuf = (u8 *)JKRAllocFromSysHeap(szsBufferSize, 32);
#line 1114
    JUT_ASSERT(szpBuf != 0);

    szpEnd = szpBuf + szsBufferSize;
    if (offset != 0)
    {
        refBuf = (u8 *)JKRAllocFromSysHeap(0x1120, 0);
#line 1123
        JUT_ASSERT(refBuf != 0);
        refEnd = refBuf + 0x1120;
        refCurrent = refBuf;
    }
    else
    {
        refBuf = nullptr;
    }
    srcAddress = src;
    srcOffset = 0;
    transLeft = (srcLength != 0) ? srcLength : -1;
    fileOffset = offset;
    readCount = 0;
    maxDest = dstLength;
    tsPtr = (resourceSize != 0) ? resourceSize : &tsArea;
    *tsPtr = 0;

    decompSZS_subroutine(firstSrcData(), (u8 *)dst);
    JKRFree(szpBuf);
    if (refBuf)
    {
        JKRFree(refBuf);
    }

    DCStoreRangeNoSync(dst, *tsPtr);
    OSUnlockMutex(&decompMutex);

    return 0;
}


/* Decode the requested Yaz0 range from ARAM, keeping skipped bytes in the history buffer. */
int decompSZS_subroutine(u8 *src, u8 *dest)
{
    u8 *destEnd;
    s32 bitsLeft = 0;
    s32 controlByte = 0;
    u32 bytesWritten = 0;

    if (src[0] != 'Y' || src[1] != 'a' || src[2] != 'z' || src[3] != '0')
    {
        return -1;
    }

    SYaz0Header *header = (SYaz0Header *)src;
    destEnd = dest + (header->length - fileOffset);
    if (destEnd > dest + maxDest)
    {
        destEnd = dest + maxDest;
    }

    src += sizeof(SYaz0Header);
    do
    {
        if (bitsLeft == 0)
        {
            if ((src > srcLimit) && transLeft)
            {
                src = nextSrcData(src);
            }
            controlByte = *src;
            bitsLeft = 8;
            src++;
        }
        if (controlByte & 0x80)
        {
            if (fileOffset != 0)
            {
                if (readCount >= fileOffset)
                {
                    *dest = *src;
                    dest++;
                    bytesWritten++;
                    if (dest == destEnd)
                    {
                        break;
                    }
                }
                *(refCurrent++) = *src;
                if (refCurrent == refEnd)
                {
                    refCurrent = refBuf;
                }
                src++;
            }
            else
            {
                *dest = *src;
                dest++;
                src++;
                bytesWritten++;
                if (dest == destEnd)
                {
                    break;
                }
            }
            readCount++;
        }
        else
        {
            u32 distanceMinusOne = src[1] | (src[0] & 0x0f) << 8;
            s32 copyLength = src[0] >> 4;
            src += 2;
            u8 *copySource;
            if (fileOffset != 0)
            {
                copySource = refCurrent - distanceMinusOne - 1;
                if (copySource < refBuf)
                {
                    copySource += refEnd - refBuf;
                }
            }
            else
            {
                copySource = dest - distanceMinusOne - 1;
            }
            if (copyLength == 0)
            {
                copyLength = *src + 0x12;
                src += 1;
            }
            else
            {
                copyLength += 2;
            }
            if (fileOffset != 0)
            {
                do
                {
                    if (readCount >= fileOffset)
                    {
                        *dest = *copySource;
                        dest++;
                        bytesWritten++;
                        if (dest == destEnd)
                        {
                            break;
                        }
                    }
                    *(refCurrent++) = *copySource;
                    if (refCurrent == refEnd)
                    {
                        refCurrent = refBuf;
                    }
                    copySource++;
                    if (copySource == refEnd)
                    {
                        copySource = refBuf;
                    }
                    readCount++;
                    copyLength--;
                } while (copyLength != 0);
            }
            else
            {
                do
                {
                    *dest = *copySource;
                    dest++;
                    bytesWritten++;
                    if (dest == destEnd)
                    {
                        break;
                    }
                    readCount++;
                    copyLength--;
                    copySource++;
                } while (copyLength != 0);
            }
        }
        controlByte <<= 1;
        bitsLeft--;
    } while (dest < destEnd);
    *tsPtr = bytesWritten;
    return 0;
}

static u8 *firstSrcData()
{
    srcLimit = szpEnd - 0x19;
    u8 *buf = szpBuf;
    u32 max = (szpEnd - szpBuf);
    u32 transSize = MIN(transLeft, max);

    JKRAramPcs(1, srcAddress + srcOffset, (u32)buf, ALIGN_NEXT(transSize, 32), nullptr);

    srcOffset += transSize;
    transLeft -= transSize;

    if (transLeft == 0)
    {
        srcLimit = buf + transSize;
    }
    return buf;
}

u8 *nextSrcData(u8 *current)
{
    u8 *dest;
    u32 left = (u32)(szpEnd - current);
    if (IS_NOT_ALIGNED(left, 0x20))
        dest = szpBuf + 0x20 - (left & (0x20 - 1));
    else
        dest = szpBuf;

    memcpy(dest, current, left);
    u32 transSize = (u32)(szpEnd - (dest + left));
    if (transSize > transLeft)
        transSize = transLeft;
#line 1403
    JUT_ASSERT(transSize > 0);

    JKRAramPcs(1, (u32)(srcAddress + srcOffset), ((u32)dest + left), ALIGN_NEXT(transSize, 0x20),
               nullptr);
    srcOffset += transSize;
    transLeft -= transSize;

    if (transLeft == 0)
        srcLimit = (dest + left) + transSize;

    return dest;
}