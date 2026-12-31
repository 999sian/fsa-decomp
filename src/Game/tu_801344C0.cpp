#include "Game/RegionalOffsets.h"
#include "types.h"
#include "JSystem/JAudio/JASFakeMatchFSA.h"
#include "JSystem/JFramework/JFWSystem.h"
#include "JSystem/JFramework/JFWDisplay.h"
#include "JSystem/JUtility/JUTProcBar.h"
#include "dolphin/os.h"
#include "dolphin/dvd.h"
#include "JSystem/JKernel/JKRExpHeap.h"

struct FSAStackObj {
    u8 _00[0xa8];
    u8 _a8;
    u8 _a9[7];
};

extern "C" {
extern u8 gGameSharedState[];
extern const _GXRenderModeObj lbl_8048C1B8;
extern const _GXRenderModeObj lbl_8048C17C;
extern u8 gSaveCardManager[];
extern s32 gDvdErrorChecker;
extern u8* lbl_8053AAF0;
extern u8* gGameContext;
extern void* lbl_8053ACA8;
void OSSetSaveRegion(void*, void*);
u32 OSGetResetCode(void);
u32 OSGetProgressiveMode(void);
void init__9JFWSystemFv(void);
void JUTGamePad_CRumble_setEnabled(u32);
void fn_8008CF54(void*, s32);
void fn_803BA980(void*);
void* fn_8045A080(void*);
void* fn_804009CC(void*);
void fn_80401FEC(s32, void*, s32);
void fn_803B9E2C(void*);
void JUTGamePad_read(void);
u8 fn_802B1DCC(void*);
u8 fn_802B1D7C(void*);
s32 fn_802B1D60(void*);
void* fn_8008E328(s32);
void fn_802B1D98(void*);
s32 fn_80401518(s32*);
void fn_80136828(void*);
void fn_80137300(void*);
void fn_803FF420(void*);
void fn_803FFAA8(void*);
void fn_803FF2C4(void);
void fn_80139300(void);
void fn_80138C9C(void*);
void* create__12JKRSolidHeapFUlP7JKRHeapb(u32, void*, bool);
void* create__10JKRExpHeapFUlP7JKRHeapb(u32, void*, bool);
void* __nw__FUlP7JKRHeapi(u32, void*, s32);
void* __nw__FUl(u32);
void becomeCurrentHeap__7JKRHeapFv(void*);
}

#pragma opt_strength_reduction off
#pragma opt_common_subs off
#pragma opt_strength_reduction off
// Restore reset settings, initialize the game systems, and run the boot and gameplay frame loops.
void main(void)
{
    FSAStackObj pad0;
    FSAStackObj pad1;
    FSAStackObj pad2;
    FSAStackObj pad3;
    int saveByte;
    void* gameHeap;
    bool bootFrameSeen;
    bool resetPadConnected;
    s32 resetPort;

    JFWSystem::CSetUpParam::maxStdHeaps = 1;
    JFWSystem::CSetUpParam::sysHeapSize = 0x200000;
    JFWSystem::CSetUpParam::fifoBufSize = 0x40000;

    for (saveByte = 0; saveByte < 32; ++saveByte) {
        gGameSharedState[0x216 + saveByte] = *(u8*)(0x80700000 + saveByte);
    }

    OSSetSaveRegion((void*)0x80700000, (void*)0x8070001F);

    u8* savedSettings = gGameSharedState;
    if (*(u16*)&savedSettings[0x216] != 0xA759 || *(u16*)&savedSettings[0x218] != 0xDC96) {
        *(u16*)&savedSettings[0x216] = 0xA759;
        *(u16*)&gGameSharedState[0x218] = 0xDC96;
        gGameSharedState[0x21a] = 0;
        gGameSharedState[0x21b] = 0;
        gGameSharedState[0x21c] = 0;
        gGameSharedState[0x21d] = 0;
        gGameSharedState[0x21e] = 0;
        gGameSharedState[0x21f] = 0;
        gGameSharedState[0x220] = 0;
        gGameSharedState[0x221] = 0;
        gGameSharedState[0x222] = 0xff;
        gGameSharedState[0x223] = 0;
        gGameSharedState[0x225] = 0;
        gGameSharedState[0x226] = 0;
    }
    if (OSGetResetCode() == 0) {
        gGameSharedState[0x221] = 0;
        gGameSharedState[0x222] = 0xff;
        gGameSharedState[0x223] = 0;
        gGameSharedState[0x225] = 0;
        gGameSharedState[0x226] = 0;
    }

    if (gGameSharedState[0x226] == 1) {
        if (OSGetProgressiveMode() == 1) {
            JFWSystem::CSetUpParam::renderMode = &lbl_8048C1B8;
        } else {
            JFWSystem::CSetUpParam::renderMode = &lbl_8048C17C;
        }
    } else {
        JFWSystem::CSetUpParam::renderMode = &lbl_8048C17C;
    }

    JFWSystem::init();
    JUTGamePad_CRumble_setEnabled(0xf0000000);
    fn_8008CF54(&pad0, 0);
    fn_8008CF54(&pad1, 1);
    fn_8008CF54(&pad2, 2);
    fn_8008CF54(&pad3, 3);
    pad1._a8 = 0;
    pad2._a8 = 0;
    pad3._a8 = 0;
    JFWDisplay::createManager(0, JKRHeap::sSystemHeap, JUTXfb::EXfbNumber(2), true);
    JFWDisplay::getManager()->clearAllXfb();
    fn_803BA980(gSaveCardManager);
    gameHeap = create__12JKRSolidHeapFUlP7JKRHeapb(0x180000, JKRHeap::sRootHeap, false);
    void* solidHeap = gameHeap;
    gameHeap = create__10JKRExpHeapFUlP7JKRHeapb(0xffffffff, JKRHeap::sRootHeap, false);
    void* audioContext = __nw__FUlP7JKRHeapi(SOUND_OFFSET(0x90), gameHeap, 0);
    if (audioContext != NULL) {
        audioContext = fn_8045A080(audioContext);
    }
    becomeCurrentHeap__7JKRHeapFv(gameHeap);
    *(void**)&gGameSharedState[4] = solidHeap;
    *(void**)&gGameSharedState[8] = gameHeap;
    *(void**)&gGameSharedState[0xc] = audioContext;
    *(u8*)((u8*)JUTProcBar::getManager() + 0x10c) = 0;
    *(u8*)((u8*)JUTProcBar::getManager() + 0x130) = 0;
    void* loaderHeap = create__10JKRExpHeapFUlP7JKRHeapb(0x800, gameHeap, false);
    fn_80401FEC(OSGetThreadPriority(OSGetCurrentThread()) - 1, loaderHeap, 0);
    void* bootScreen = __nw__FUlP7JKRHeapi(BOOT_SCREEN_STATE + 4, gameHeap, 0);
    if (bootScreen != NULL) {
        bootScreen = fn_804009CC(bootScreen);
    }
    lbl_8053AAF0 = (u8*)bootScreen;
    bootFrameSeen = false;

    for (;;) {
        do {
            fn_803B9E2C(gSaveCardManager);
            if (DVDGetDriveStatus() != DVD_STATE_FATAL_ERROR) {
                JUTGamePad_read();
            }
            if (!fn_802B1DCC(lbl_8053ACA8) && fn_802B1D7C(lbl_8053ACA8)) {
                resetPort = fn_802B1D60(lbl_8053ACA8);
                if (resetPort != 0 && resetPort != 1 && resetPort != 2 && resetPort != 3) {
                    resetPort = -1;
                }
                u8* resetPad = (u8*)fn_8008E328(resetPort);
                resetPadConnected = false;
                if (*(s16*)(resetPad + 0x7c) != -1 && resetPad[0x98] != 0) {
                    resetPadConnected = true;
                }
                if (!resetPadConnected) {
                    fn_802B1D98(lbl_8053ACA8);
                }
            }
            if (gGameSharedState[0x251] != 0 && gGameSharedState[0x251] <= 0x5a) {
                gGameSharedState[0x251]++;
            }
        } while (fn_80401518(&gDvdErrorChecker) != 0);

        if (lbl_8053AAF0[BOOT_SCREEN_STATE] >= 4) {
            JFWDisplay::getManager()->beginRender();
            if (gGameSharedState[0x251] == 0) {
                fn_80136828(gGameContext);
            }
            JFWDisplay::getManager()->endRender();
            fn_80137300(gGameContext);
            JFWDisplay::getManager()->endFrame();
        } else {
            JFWDisplay::getManager()->beginRender();
            fn_803FF420(lbl_8053AAF0);
            JFWDisplay::getManager()->endRender();
            fn_803FFAA8(lbl_8053AAF0);
            u8* bootState = lbl_8053AAF0;
            if ((bootState[BOOT_SCREEN_STATE] >= 4) & 1) {
                ((void (*)(void*))fn_803FF2C4)(bootState);
                void* gameContext = __nw__FUl(0x11c);
                if (gameContext != NULL) fn_80139300();
                gGameContext = (u8*)gameContext;
                fn_80138C9C(gameContext);
                JFWDisplay::getManager()->endFrame();
            } else {
                if (!bootFrameSeen) bootFrameSeen = true;
                JFWDisplay::getManager()->endFrame();
            }
        }
    }
}
#pragma opt_strength_reduction reset
#pragma opt_common_subs reset
// JASFakeMatchFSA.h makes MWCC initialize the nine shared audio pools once and register their destructors.
void __sinit_tu_801344C0_cpp(void)
{
}
