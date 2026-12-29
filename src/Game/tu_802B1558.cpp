#include "types.h"
#include "JSystem/JUtility/JUTXfb.h"
#include "JSystem/JUtility/JUTVideo.h"
#include "Game/SinitPoolChain.h"

extern "C" void fn_8008D8E4(void);
extern "C" void LCDisable(void);
extern "C" OSThread* GXGetCurrentGXThread(void);
extern "C" void GXSetCurrentGXThread(void);
extern "C" BOOL __PADDisableRecalibration(BOOL);
extern "C" void OSResetSystem(int, u32, BOOL);
extern "C" char gSaveCardManager[];


extern "C" char lbl_804A8578[];
extern "C" void* lbl_8053ACA8;
extern "C" u8 lbl_80529DEC[];
extern "C" void __dl__FPv(void*);

extern "C" void fn_802B1558(void) {
    JUTXfb::getManager()->clearIndex();
    fn_8008D8E4();
    VIWaitForRetrace();
    VIWaitForRetrace();
    OSThread* thread = GXGetCurrentGXThread();
    BOOL level = OSDisableInterrupts();
    if (thread != OSGetCurrentThread()) {
        OSCancelThread(thread);
        GXSetCurrentGXThread();
    }
    GXFlush();
    GXAbortFrame();
    GXDrawDone();
    OSRestoreInterrupts(level);
    JUTVideo::destroyManager();
    GXSetDrawDoneCallback(0);
    VISetBlack(TRUE);
    VIFlush();
    VIWaitForRetrace();
    while (*(s32*)(gSaveCardManager + 0x1fcc) != 0) {
        VIWaitForRetrace();
    }
    LCDisable();
}

extern "C" s32 DVDCheckDisk(void);
extern "C" void fn_8008E364(u32);
extern "C" void fn_80139994(void);
extern "C" u8 JUTGamePad_sResetOccurred;
extern "C" u32 lbl_8053A93C;
extern "C" u32 lbl_8053A940;
extern "C" void* lbl_8053AAF0;
extern "C" void* gPadState;
extern "C" u8 lbl_8053ACD4[4];
extern "C" u32 PlayerIndexToPadChannel(s32);
extern "C" u8 fn_8030A308(void*, u32);
struct ResetByte {
    u8 mValue;
    ResetByte& operator=(const ResetByte& other) {
        mValue = other.mValue;
        return *this;
    }
};

// What is kept at 0x80700000 over a reset.
struct ResetData {
    ResetByte mBytes[32];
};

struct ResetGameInfo {
    u8 m000[0x216];
    ResetData mResetData;

    ResetByte& getResetByte(int i) { return mResetData.mBytes[i]; }
};

static inline void markReset(u8* ptr) {
    lbl_80529DEC[0x221] = 1;
    ptr[6] = 1;
}
static inline void saveResetBytes() {
    for (int i = 0; i < 32; ++i) {
        u8& b = lbl_80529DEC[i + 0x216];
        *(u8*)(i - 0x7f900000) = b;
    }
}
#pragma opt_strength_reduction off
#pragma opt_common_subs off
// fn_802B1BE0's body, as fn_802B1610 inlines it.
static inline void resetSystem(int reset, u32 code, u8 forceMenu) {
    __PADDisableRecalibration(0);
    JUTXfb::getManager()->clearIndex();
    fn_8008D8E4();
    VIWaitForRetrace();
    VIWaitForRetrace();
    OSThread* thread = GXGetCurrentGXThread();
    BOOL level = OSDisableInterrupts();
    if (thread != OSGetCurrentThread()) {
        OSCancelThread(thread);
        GXSetCurrentGXThread();
    }
    GXFlush();
    GXAbortFrame();
    GXDrawDone();
    OSRestoreInterrupts(level);
    JUTVideo::destroyManager();
    GXSetDrawDoneCallback(0);
    VISetBlack(TRUE);
    VIFlush();
    VIWaitForRetrace();
    while (*(s32*)(gSaveCardManager + 0x1fcc) != 0) VIWaitForRetrace();
    LCDisable();
    lbl_80529DEC[0x21b] = 0xa5;
    for (int i = 0; i < 32; ++i) {
        ResetByte& b = ((ResetGameInfo*)lbl_80529DEC)->getResetByte(i);
        *(u8*)(i - 0x7f900000) = b.mValue;
    }
    OSResetSystem(reset, code, forceMenu);
    for (;;) VIWaitForRetrace();
}
struct ResetPad {
    void* vtbl;
    u8 m04;
    u8 m05;
    u8 m06;
    u8 m07;

    void setReset() {
        lbl_80529DEC[0x221] = 1;
        m06 = 1;
    }
    void setChannel(int channel) {
        if (channel >= 0 && channel <= 3) {
            lbl_80529DEC[0x222] = channel;
            m07 = channel;
        } else {
            lbl_80529DEC[0x222] = 0xff;
            m07 = 0xff;
        }
    }
    // The four flags are kept both in the game info and in the pad object.
    void setDone() {
        lbl_80529DEC[0x21f] = 1;
        m04 = 1;
    }
    void setAllReady() {
        lbl_80529DEC[0x220] = 1;
        m05 = 1;
    }
    static ResetPad* get() { return (ResetPad*)lbl_8053ACA8; }
};
static inline void setResetPort(ResetPad* pad, u8 channel) {
    int port = channel;
    if (port >= 0 && port <= 3) {
        lbl_80529DEC[0x222] = port;
        pad->m07 = port;
    } else {
        lbl_80529DEC[0x222] = 0xff;
        pad->m07 = 0xff;
    }
}
#pragma opt_common_subs on
#pragma opt_strength_reduction off
extern "C" void fn_802B1610(u8* self, s32 channel) {
    if (lbl_80529DEC[0x21f]) return;
    __PADDisableRecalibration(0);
    if (channel == -1) {
        fn_8008D8E4();
        fn_8008E364(0xf0000000);
    } else {
        if ((s32)lbl_80529DEC[0x221] != 0) {
            JUTGamePad_sResetOccurred = 0;
            lbl_8053A93C = (u32)fn_80139994;
            lbl_8053A940 = 0;
            return;
        }
        ResetPad::get()->setReset();
        setResetPort(ResetPad::get(), channel);
        fn_8008D8E4();
        fn_8008E364(0xf0000000);
    }
    if (!DVDCheckDisk()) {
        resetSystem(1, 0x80000000, 0);
    }
    if (lbl_80529DEC[0x238] != 0xff) {
        lbl_80529DEC[0x223] = 1;
        for (int i = 0; i < 32; ++i) {
            ResetByte& b = ((ResetGameInfo*)lbl_80529DEC)->getResetByte(i);
            *(u8*)(i - 0x7f900000) = b.mValue;
        }
        resetSystem(0, 0, 0);
    }
    if (((u8*)lbl_8053AAF0)[0x78] < 4) lbl_80529DEC[0x224] = 1;
    ResetPad::get()->setDone();
    if (((u8*)lbl_8053AAF0)[0x79]) {
        u8* tbl;
        int active = 0;
        int ready = 0;
        int i = 0;
        for (tbl = lbl_8053ACD4; i < 4; i++, tbl++) {
            if (fn_8030A308(gPadState, PlayerIndexToPadChannel(i)) == 1) {
                active++;
                if (!*tbl) ready++;
            }
        }
        if (active == ready) {
            ((ResetPad*)self)->setAllReady();
        }
    }
    for (int i = 0; i < 32; ++i) {
        ResetByte& b = ((ResetGameInfo*)lbl_80529DEC)->getResetByte(i);
        *(u8*)(i - 0x7f900000) = b.mValue;
    }
}
// Copies the 32-byte reset block to 0x80700000, where it survives the reset.
static inline void copyResetBlock(u8* dst, const u8* src) {
    int i;
    for (i = 0; i < 32; ++i) {
        dst[i] = src[i];
    }
}

static inline void copyResetBytes(u32 dst, u8* src, int size) {
    for (int i = 0; i < size; ++i) {
        *(u8*)(dst + i) = src[i];
    }
}
static inline void saveResetBlock() {
    for (int i = 0; i < 32; ++i) {
        ResetByte& byte = ((ResetGameInfo*)lbl_80529DEC)->getResetByte(i);
        *(u8*)(i - 0x7f900000) = byte.mValue;
    }
}
#pragma opt_lifetimes reset
#pragma opt_strength_reduction off
#pragma opt_common_subs off
extern "C" void fn_802B1BE0(s32 param_1, int reset, u32 code, u8 forceMenu) {
    __PADDisableRecalibration(0);
    JUTXfb::getManager()->clearIndex();
    fn_8008D8E4();
    VIWaitForRetrace();
    VIWaitForRetrace();
    OSThread* thread = GXGetCurrentGXThread();
    BOOL level = OSDisableInterrupts();
    if (thread != OSGetCurrentThread()) {
        OSCancelThread(thread);
        GXSetCurrentGXThread();
    }
    GXFlush();
    GXAbortFrame();
    GXDrawDone();
    OSRestoreInterrupts(level);
    JUTVideo::destroyManager();
    GXSetDrawDoneCallback(0);
    VISetBlack(TRUE);
    VIFlush();
    VIWaitForRetrace();
    while (*(s32*)(gSaveCardManager + 0x1fcc) != 0) VIWaitForRetrace();
    LCDisable();
    lbl_80529DEC[0x21b] = 0xa5;
    for (int i = 0; i < 32; ++i) {
        ResetByte& b = ((ResetGameInfo*)lbl_80529DEC)->getResetByte(i);
        *(u8*)(i - 0x7f900000) = b.mValue;
    }
    OSResetSystem(reset, code, forceMenu);
    for (;;) VIWaitForRetrace();
}
extern "C" u32 fn_802B1D60(void) {
    u32 v = lbl_80529DEC[0x222];
    if (v > 3) {
        v = -1;
    }
    return v;
}

extern "C" u32 fn_802B1D7C(void) {
    return lbl_80529DEC[0x221] != 0;
}

extern "C" void fn_802B1D98(u8* p) {
    lbl_80529DEC[0x221] = 0;
    p[6] = 0;
}

extern "C" u32 fn_802B1DB0(void) {
    return lbl_80529DEC[0x220] != 0;
}

extern "C" u32 fn_802B1DCC(void) {
    return lbl_80529DEC[0x21f] != 0;
}

#pragma opt_lifetimes reset
#pragma opt_dead_code reset
#pragma opt_dead_assignments reset
#pragma opt_strength_reduction off
#pragma opt_common_subs off
extern "C" void fn_802B1DE8(u8* p) {
    lbl_80529DEC[0x21f] = 0;
    lbl_80529DEC[0x220] = 0;
    p[4] = 0;
    p[5] = 0;
    for (int i = 0; i < 32; ++i) {
        ResetByte& b = ((ResetGameInfo*)lbl_80529DEC)->getResetByte(i);
        *(u8*)(i - 0x7f900000) = b.mValue;
    }
}
#pragma opt_common_subs reset
#pragma opt_strength_reduction reset
extern "C" void fn_802B1EB0(void) {
}

extern "C" void* fn_802B1EB4(void* p, s16 n) {
    if (p != 0) {
        *(char**)p = lbl_804A8578;
        if (n > 0) {
            __dl__FPv(p);
        }
    }
    return p;
}

extern "C" void fn_802B1EFC(u8* p) {
    *(char**)p = lbl_804A8578;
    lbl_8053ACA8 = p;
    p[4] = 0;
    p[5] = 0;
    p[6] = 0;
    p[7] = 0xff;
}



