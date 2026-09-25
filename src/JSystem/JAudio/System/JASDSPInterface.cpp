#include "JSystem/JAudio/DSP.h"
#include "JSystem/JAudio/System/JASCalc.h"
#include "JSystem/JAudio/System/JASCriticalSection.h"
#include "JSystem/JAudio/System/JASDsp.h"
#include "JSystem/JAudio/System/JASHeap.h"
#include "JSystem/JAudio/System/JASWaveInfo.h"

#include "JSystem/JUtility/JUTAssert.h"
#include "dolphin/dsp.h"
#include "dolphin/os/OSCache.h"
#include "dolphin/types.h"
#include "macros.h"

u32 JASWaveInfo::one = 1;

namespace JASDsp {
static TChannel *CH_BUF;
static Fxline *FX_BUF;
static f32 sDSPVolume;

static u16 SEND_TABLE[12] = {
    0x0D00, 0x0D60, 0x0DC0, 0x0E20, 
    0x0E80, 0x0EE0, 0x0CA0, 0x0F40, 
    0x0FA0, 0x0B00, 0x09A0, 0x0000,
};

static const u8 DSPADPCM_FILTER[64] ALIGN(32) = {
#include "JASDSPInterface/DSPADPCM_FILTER.inc"
};

static const u32 DSPRES_FILTER[320] ALIGN(32) = {
#include "JASDSPInterface/DSPRES_FILTER.inc"
};

void boot(DSPCallback cb) {
    static bool first = true;
    if (first) {
        DspBoot(cb);
        first = false;
    }
}

void releaseHalt(u32 msg) {
    DSPReleaseHalt2(msg);
}

void finishWork(u16 p1) {
    DspFinishWork(p1);
}

void syncFrame(u32 p1, u32 p2, u32 p3) {
    DsyncFrame2(p1, p2, p3);
}

void setDSPMixerLevel(f32 dsp_level) {
    sDSPVolume = dsp_level;
    dsp_level *= 4.0f;
#line 269
    JUT_ASSERT((0.0 <= dsp_level) && (dsp_level <= 8.0));
    DsetMixerLevel(dsp_level);
}

f32 getDSPMixerLevel() {
    return sDSPVolume;
}

TChannel *getDSPHandle(int index) {
    return &CH_BUF[index];
}

TChannel *getDSPHandleNc(int) {
    // UNUSED
}

void setFilterTable(s16 *dst, s16 *src, u32 n) {
    for (int  i = 0; i < n; i++) {
        *dst++ = *src++;
    }
}

void flushBuffer() {
    DCFlushRange(CH_BUF, sizeof(TChannel) * 0x40);
    DCFlushRange(FX_BUF, sizeof(Fxline) * 4);
}

void flushChannelAll() {
    // UNUSED
}

void cacheChannelAll() {
    // UNUSED
}

void invalChannelAll() {
    DCInvalidateRange(CH_BUF, sizeof(TChannel) * 0x40);
}

void initBuffer() {
#line 345
    CH_BUF = new(JASDram, 0x20) TChannel[0x40];
    JUT_ASSERT(CH_BUF);
    FX_BUF = new(JASDram, 0x20) Fxline[4];
    JUT_ASSERT(FX_BUF);
    JASCalc::bzero(CH_BUF, sizeof(TChannel) * 0x40);
    JASCalc::bzero(FX_BUF, sizeof(Fxline) * 4);
    for (u8 i = 0; i < 4; i++) {
        setFXLine(i, NULL, NULL);
    }
    DsetupTable(0x40, u32(CH_BUF), u32(&DSPRES_FILTER), u32(&DSPADPCM_FILTER), u32(FX_BUF));
    flushBuffer();
}

Fxline &getFXHandle(u8) {
    // UNUSED
}

Fxline &getFXHandleNc(u8) {
    // UNUSED
}

bool setFXLine(u8 p1, s16 *buffer, FxlineConfig_ *config) {
    Fxline *fxLine = FX_BUF + p1;
    JAS_CS_START
    fxLine->_00 = 0;
    if (config != NULL) {
        fxLine->_0A = config->_04;
        fxLine->_08 = SEND_TABLE[config->_02];
        fxLine->_0E = config->_08;
        fxLine->_0C = SEND_TABLE[config->_06];
        fxLine->_02 = config->mBufCount;
        setFilterTable(fxLine->mFilterTable, config->mFilterTable, 8);
    }
    if (buffer != NULL && config != NULL) {
        u32 bufsize = config->mBufCount * 0xa0;
        fxLine->_04 = buffer;
        JASCalc::bzero(buffer, bufsize);
#line 412
        JUT_ASSERT((reinterpret_cast<u32>(buffer) & 0x1f) == 0);
        JUT_ASSERT((bufsize & 0x1f) == 0)
        DCFlushRange(buffer, bufsize);
    } else if (config == NULL || buffer != NULL) {
        fxLine->_04 = buffer;
    }

    if (fxLine->_04 != NULL) {
        fxLine->_00 = config->_00;
    } else {
        fxLine->_00 = 0;
    }
    DCFlushRange(fxLine, sizeof(Fxline));
    JAS_CS_END
    return 1;
}

void changeFXLineParam(u8, u8, u32) {
    // UNUSED
}

void TChannel::init() {
    mPauseFlag = 0;
    mIsFinished = 0;
    mForcedStop = 0;
    mIsActive = 0;
    _58 = 0;
    _68 = 0;
    initFilter();
}

void TChannel::playStart() {
    _10C = 0;
    _60 = 0;
    _08 = 1;
    _66 = 0;

    for (int i = 0; i < 4l; i++) {
        _78[i] = 0;
        _A8[i] = 0;
    }

    for (int i = 0; i < 0x14l; i++) {
        _80[i] = 0;
    }
    mIsActive = 1;
}

void TChannel::playStop() {
    mIsActive = 0;
}

void TChannel::replyFinishRequest() {
    mIsFinished = 0;
    mIsActive = 0;
}

void TChannel::forceStop() {
    mForcedStop = 1;
}

bool TChannel::isActive() const {
    return mIsActive != 0;
}

bool TChannel::isFinish() const {
    return mIsFinished != 0;
}

u16 TChannel::getBlockCounter() const {
    // UNUSED
}

u16 TChannel::getRemainSamples() const {
    // UNUSED
}

void TChannel::setWaveInfo(const JASWaveInfo &waveInfo, u32 p2, u32 p3) {
    _118 = p2;
    static const u8 COMP_BLOCKSAMPLES[8] = {0x10, 0x10, 0x01, 0x01, 0x01, 0x10, 0x10, 0x01};
    _64 = COMP_BLOCKSAMPLES[waveInfo._00];
    static const u8 COMP_BLOCKBYTES[8] = {0x09, 0x05, 0x08, 0x10, 0x01, 0x01, 0x01, 0x01};
    _100 = COMP_BLOCKBYTES[waveInfo._00];
    _68 = 0;
    if (_100 >= 4) {
        _11C = waveInfo._1c;
        _102 = waveInfo._10;
        if (_102) {
            if (p3 == 1) {
                p3 = waveInfo._14;
            }
            _110 = waveInfo._14;
            _114 = waveInfo._18;
            _104 = waveInfo._20;
            _106 = waveInfo._22;
        } else {
            _114 = _11C;
        }
        if (p3 && _114 > p3) {
            switch (waveInfo._00) {
            case 0:
            case 1:
                _68 = p3;
                _118 += p3 * _100 >> 4;
                _110 -= p3;
                _114 -= p3;
                break;
            case 2:
            case 3:
                _68 = p3;
                break;
            }
        }
        for (int i = 0; i < 0x10l; i++) {
            _B0[i] = 0;
        }
    }
}

void TChannel::setOscInfo(u32 p1) {
    _118 = 0;
    _64 = 0x10;
    _100 = p1;
}

void TChannel::initAutoMixer() {
    if (_58) {
        _54 = _56;
    }
    else {
        _54 = 0;
        _58 = 1;
    }
}

void TChannel::setAutoMixer(u16 p1, u8 p2, u8 p3, u8 p4, u8 p5) {
    _50 = (p2 << 8) | p3;
    _52 = (p4 << 8) | (p4 << 1); // should've been p5 i guess?
    _56 = p1;
    _58 = 1;
}

void TChannel::updateAMVolume(u16) {
    // UNUSED
}

void TChannel::updateAMPan(u8, u8) {
    // UNUSED
}

void TChannel::updateAMFX(u8) {

}

void TChannel::setPitch(u16 pitch) {
    if (pitch >= 0x7fff) {
        pitch = 0x7fff;
    }
    mPitch = pitch;
}

void TChannel::setMixerInitDelayMax(u8) {
    // UNUSED
}

void TChannel::setMixerInitVolume(u8 index, s16 p2) {
    Mixer *mixer = &_10[index];
    mixer->_04 = p2;
    mixer->_02 = p2;
    mixer->_06 = 0;
}

void TChannel::setMixerInitDelaySamples(u8, u8) {
    // UNUSED
}

void TChannel::setMixerDelaySamples(u8, u8) {
    // UNUSED
}

void TChannel::setMixerVolume(u8 index, s16 p2) {
    if (mForcedStop == 0) {
        Mixer *mixer = &_10[index];
        mixer->_02 = p2;
        mixer->_06 &= 0xff;
    }   
}

void TChannel::setPauseFlag(u8 flag) {
    mPauseFlag = flag;
}

void TChannel::flush() {
    DCFlushRange(this, sizeof(TChannel));
}

void TChannel::initFilter() {
    for (int i = 0; i < 8; i++) {
        mFir8FilterParam[i] = 0;
    }
    mFir8FilterParam[0] = 0x7fff;
    for (int i = 0; i < 8; i++) {
        mIirFilterParam[i] = 0;
    }
    mIirFilterParam[0] = 0x7fff;
    mIirFilterParam[4] = 0; // clueless
}

void TChannel::setFilterMode(u16 mode) {
    u8 r30 = mode & 0x20;
    u8 r31 = mode & 0x1f;
    if (r30) {
        if (r31 > 0x14) {
            r31 = 0x14;
        }
    } else {
        if (r31 > 0x18) {
            r31 = 0x18;
        }
    }
    mFilterMode = r30 + r31;    
}

void TChannel::setIIRFilterParam(s16 *src) {
    setFilterTable(mIirFilterParam, src, 8);
}

void TChannel::setFIR8FilterParam(s16 *src) {
    setFilterTable(mFir8FilterParam, src, 8);
}

void TChannel::setDistFilter(s16 filter) {
    mIirFilterParam[4] = filter;
}

void TChannel::setBusConnect(u8 idx, u8 tableIdx) {
    Mixer *mixer = &_10[idx];
    static u16 const connect_table[12] = {
        0x0000, 0x0D00, 0x0D60, 0x0DC0, 
        0x0E20, 0x0E80, 0x0EE0, 0x0CA0, 
        0x0F40, 0x0FA0, 0x0B00, 0x09A0,
    };
    mixer->busConnect = connect_table[tableIdx];
}
}

u16 DSP_CreateMap2(u32 p1) {
    u16 ret = 0;
    JASDsp::TChannel *channel = &JASDsp::CH_BUF[p1 << 4];
    for (int i = 0; i < 16; i++) {
        ret <<= 1;
        if (channel->isActive()) {
            ret |= 1;
        }
        channel++;
    }
    return ret;
}

void DSP_CreateMap() {
    // UNUSED
}
