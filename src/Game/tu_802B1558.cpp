#include "types.h"
#include "JSystem/JUtility/JUTXfb.h"
#include "JSystem/JUtility/JUTVideo.h"
#include "Game/SinitPoolChain.h"

extern "C" void JUTGamePad_disableRumbleAndRecalibrate(void);
extern "C" void LCDisable(void);
extern "C" OSThread* GXGetCurrentGXThread(void);
extern "C" void GXSetCurrentGXThread(void);
extern "C" BOOL __PADDisableRecalibration(BOOL);
extern "C" void OSResetSystem(int, u32, BOOL);
extern "C" char gSaveCardManager[];


extern "C" char lbl_804A8578[];
extern "C" void* lbl_8053ACA8;
extern "C" u8 gGameSharedState[];
extern "C" void __dl__FPv(void*);

extern "C" void fn_802B1558(void) {
    JUTXfb::getManager()->clearIndex();
    JUTGamePad_disableRumbleAndRecalibrate();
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
extern "C" void JUTGamePad_CRumble_setEnabled(u32);
extern "C" void Game_ResetCallback(void);
extern "C" u8 JUTGamePad_sResetOccurred;
extern "C" u32 JUTGamePad_sResetCallback;
extern "C" u32 lbl_8053A940;
extern "C" void* lbl_8053AAF0;
extern "C" void* gPadState;
extern "C" u8 lbl_8053ACD4[4];
extern "C" u32 PlayerIndexToPadChannel(s32);
extern "C" u8 Pad_IsGbaActive(void*, u32);
#include "Game/ResetData.h"
#include "Game/PalActorLayout.h"

static inline void markReset(u8* ptr) {
    gGameSharedState[RESET_REQUESTED_OFFSET] = 1;
    ptr[6] = 1;
}
static inline void saveResetBytes() {
    for (int i = 0; i < 32; ++i) {
        u8& b = gGameSharedState[i + RESET_DATA_OFFSET];
        *(u8*)(i - 0x7f900000) = b;
    }
}
#pragma opt_strength_reduction off
#pragma opt_common_subs off
// fn_802B1BE0's body, as ResetPad_HandleReset inlines it.
static inline void resetSystem(int reset, u32 code, u8 forceMenu) {
    __PADDisableRecalibration(0);
    JUTXfb::getManager()->clearIndex();
    JUTGamePad_disableRumbleAndRecalibrate();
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
    gGameSharedState[SHARED_STATE_OFFSET(0x21b)] = 0xa5;
    for (int i = 0; i < 32; ++i) {
        ResetByte& b = ((ResetGameInfo*)gGameSharedState)->getResetByte(i);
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
        gGameSharedState[RESET_REQUESTED_OFFSET] = 1;
        m06 = 1;
    }
    void setChannel(int channel) {
        if (channel >= 0 && channel <= 3) {
            gGameSharedState[SHARED_STATE_OFFSET(0x222)] = channel;
            m07 = channel;
        } else {
            gGameSharedState[SHARED_STATE_OFFSET(0x222)] = 0xff;
            m07 = 0xff;
        }
    }
    // The four flags are kept both in the game info and in the pad object.
    void setDone() {
        gGameSharedState[RESET_DONE_OFFSET] = 1;
        m04 = 1;
    }
    void setAllReady() {
        gGameSharedState[SHARED_STATE_OFFSET(0x220)] = 1;
        m05 = 1;
    }
    static ResetPad* get() { return (ResetPad*)lbl_8053ACA8; }
};
static inline void setResetPort(ResetPad* pad, u8 channel) {
    int port = channel;
    if (port >= 0 && port <= 3) {
        gGameSharedState[SHARED_STATE_OFFSET(0x222)] = port;
        pad->m07 = port;
    } else {
        gGameSharedState[SHARED_STATE_OFFSET(0x222)] = 0xff;
        pad->m07 = 0xff;
    }
}
#pragma opt_common_subs on
#pragma opt_strength_reduction off
extern "C" void ResetPad_HandleReset(ResetPad* pad, s32 channel) {
    // Process a reset request, check activePlayers GBA players, and preserve the reset data across reboot.
    if (gGameSharedState[RESET_DONE_OFFSET]) return;
    __PADDisableRecalibration(0);
    if (channel == RESET_NO_CHANNEL) {
        JUTGamePad_disableRumbleAndRecalibrate();
        JUTGamePad_CRumble_setEnabled(RESET_ALL_PADS);
    } else {
        if ((s32)gGameSharedState[RESET_REQUESTED_OFFSET] != 0) {
            JUTGamePad_sResetOccurred = 0;
            JUTGamePad_sResetCallback = (u32)Game_ResetCallback;
            lbl_8053A940 = 0;
            return;
        }
        ResetPad::get()->setReset();
        setResetPort(ResetPad::get(), channel);
        JUTGamePad_disableRumbleAndRecalibrate();
        JUTGamePad_CRumble_setEnabled(RESET_ALL_PADS);
    }
    if (!DVDCheckDisk()) {
        resetSystem(1, 0x80000000, 0);
    }
#if defined(VERSION_G4SP01)
    if (fn_801365A8() == 1) {
        if (gGameSharedState[SHARED_VIDEO_MODE] != 0xff) {
            gGameSharedState[SHARED_STATE_OFFSET(0x223)] = 1;
            for (int i = 0; i < RESET_DATA_SIZE; ++i) {
                ResetByte& resetByte = ((ResetGameInfo*)gGameSharedState)->getResetByte(i);
                *(u8*)(i + RESET_DATA_ADDRESS) = resetByte.mValue;
            }
            resetSystem(0, 0, 0);
        }
    } else
#endif
    if (gGameSharedState[SHARED_STATE_OFFSET(0x238)] != 0xff) {
        gGameSharedState[SHARED_STATE_OFFSET(0x223)] = 1;
        for (int i = 0; i < RESET_DATA_SIZE; ++i) {
            ResetByte& resetByte = ((ResetGameInfo*)gGameSharedState)->getResetByte(i);
            *(u8*)(i + RESET_DATA_ADDRESS) = resetByte.mValue;
        }
        resetSystem(0, 0, 0);
    }
    if (((u8*)lbl_8053AAF0)[BOOT_SCREEN_STATE] < 4) gGameSharedState[SHARED_STATE_OFFSET(0x224)] = 1;
    ResetPad::get()->setDone();
#if defined(VERSION_G4SP01)
    if (((s8*)lbl_8053AAF0)[BOOT_SCREEN_STATE + 1]) {
#else
    if (((u8*)lbl_8053AAF0)[BOOT_SCREEN_STATE + 1]) {
#endif
        u8* playerFlag;
        int activePlayers = 0;
        int readyPlayers = 0;
        int player = 0;
        for (playerFlag = lbl_8053ACD4; player < 4; player++, playerFlag++) {
            if (Pad_IsGbaActive(gPadState, PlayerIndexToPadChannel(player)) == 1) {
                activePlayers++;
                if (!*playerFlag) readyPlayers++;
            }
        }
        if (activePlayers == readyPlayers) {
            pad->setAllReady();
        }
    }
    for (int i = 0; i < RESET_DATA_SIZE; ++i) {
        ResetByte& resetByte = ((ResetGameInfo*)gGameSharedState)->getResetByte(i);
        *(u8*)(i + RESET_DATA_ADDRESS) = resetByte.mValue;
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
        ResetByte& byte = ((ResetGameInfo*)gGameSharedState)->getResetByte(i);
        *(u8*)(i - 0x7f900000) = byte.mValue;
    }
}
#pragma opt_lifetimes reset
#pragma opt_strength_reduction off
#pragma opt_common_subs off
extern "C" void fn_802B1BE0(s32 param_1, int reset, u32 code, u8 forceMenu) {
    __PADDisableRecalibration(0);
    JUTXfb::getManager()->clearIndex();
    JUTGamePad_disableRumbleAndRecalibrate();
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
    gGameSharedState[SHARED_STATE_OFFSET(0x21b)] = 0xa5;
    for (int i = 0; i < 32; ++i) {
        ResetByte& b = ((ResetGameInfo*)gGameSharedState)->getResetByte(i);
        *(u8*)(i - 0x7f900000) = b.mValue;
    }
    OSResetSystem(reset, code, forceMenu);
    for (;;) VIWaitForRetrace();
}
extern "C" u32 fn_802B1D60(void) {
    u32 v = gGameSharedState[SHARED_STATE_OFFSET(0x222)];
    if (v > 3) {
        v = -1;
    }
    return v;
}

extern "C" u32 fn_802B1D7C(void) {
    return gGameSharedState[RESET_REQUESTED_OFFSET] != 0;
}

extern "C" void fn_802B1D98(u8* p) {
    gGameSharedState[RESET_REQUESTED_OFFSET] = 0;
    p[6] = 0;
}

extern "C" u32 fn_802B1DB0(void) {
    return gGameSharedState[SHARED_STATE_OFFSET(0x220)] != 0;
}

extern "C" u8 fn_802B1DCC(void*) {
    return gGameSharedState[RESET_DONE_OFFSET] != 0;
}

#pragma opt_lifetimes reset
#pragma opt_dead_code reset
#pragma opt_dead_assignments reset
#pragma opt_strength_reduction off
#pragma opt_common_subs off
extern "C" void fn_802B1DE8(u8* p) {
    gGameSharedState[RESET_DONE_OFFSET] = 0;
    gGameSharedState[SHARED_STATE_OFFSET(0x220)] = 0;
    p[4] = 0;
    p[5] = 0;
    for (int i = 0; i < 32; ++i) {
        ResetByte& b = ((ResetGameInfo*)gGameSharedState)->getResetByte(i);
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



