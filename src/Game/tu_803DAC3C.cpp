

#include "Game/PalSceneLayout.h"
#include "types.h"
#include "dolphin/pad.h"
#include "Game/FsaModeMenu.h"
#include "dolphin/dvd/dvd.h"
#include "dolphin/dvd/dvdfs.h"
#include "JSystem/J2D/J2DScreen.h"
#include "JSystem/JKernel/JKRArchive.h"
#include "JSystem/J2D/J2DPicture.h"

struct FsaVirtObj {
    virtual void v0(void);
    virtual void v1(void);
    virtual void v2(void);
    virtual void v3(void);
    virtual void v4(void);
    virtual void v5(void);
    virtual void v6(void);
    virtual void set9(s32);
    virtual void v10(void);
    virtual void v11(void);
    virtual void v12(void);
    virtual void v13(void);
    virtual void v14(void);
    virtual void v15(void);
    virtual void v16(void);
    virtual void v17(void);
    virtual void v18(void);
    virtual void v19(void);
    virtual void v20(void);
    virtual void v21(void);
    virtual void v22(void);
    virtual void v23(void);
    virtual void v24(void);
    virtual void v25(void);
    virtual void v26(void);
    virtual void v27(void);
    virtual void v28(void);
    virtual void v29(void);
    virtual void v30(void);
    virtual void v31(void);
    virtual void v32(void);
    virtual void v33(void);
    virtual void v34(void);
    virtual void v35(void);
    virtual void v36(void);
    virtual void v37(void);
    virtual void v38(void);
    virtual void v39(void);
    virtual void v40(void);
    virtual void v41(void);
    virtual void v42(void);
    virtual void v43(void);
    virtual void v44(void);
    virtual void v45(void);
    virtual void v46(void);
    virtual void v47(void);
    virtual void v48(void);
    virtual void v49(void);
    virtual void v50(void);
    virtual void v51(void);
    virtual void v52(void);
    virtual void v53(void);
    virtual void v54(void);
    virtual void v55(void);
    virtual void v56(void);
    virtual void v57(void);
    virtual void v58(void);
    virtual void set59(s32, s32, s32, f32, f32, f32, f32);
};

struct FsaDisposable {
    virtual void del(s32);
    virtual void v3(void);
};

extern "C" {
extern void* gFsaModeMenu;
extern const float lbl_8054360C;
extern const float lbl_80543610;
extern const float sFsaMenuZero;
extern const float lbl_80543608;
extern const float sFsaMenuOne;
extern const float sFsaMenuBlinkHalfPeriodSquared;
extern const float sFsaMenuBounceHeight;
extern const float sFsaMenuBounceHalfPeriodSquared;
extern const float lbl_80543614;
extern const float lbl_8054361C;
extern const float lbl_8054362C;
extern const float lbl_80543618;
extern const float lbl_80543620;
extern const float lbl_80543624;
extern const float lbl_80543630;
extern u64 lbl_804774C8[];
extern void* lbl_8053AED8;
u8 fn_80402B10(void*, s32, f32, s32, f32);
u8 PaneState_SlideY(void*, s32, f32, s32, f32);
void fn_80440E0C(void*, f32);
void PaneState_MoveFromCenter(void*, f32, f32);
extern s32 gSoundMgr;
extern char lbl_80477898[];
extern void* lbl_8053ACA8;
extern u8 gGameSharedState[];
extern u8 gMenuSettings[];
u8 fn_80457F80(s32, u32*, s32);
void OSSetSaveRegion(void*, void*);
void OSSetBootDol(u32);
BOOL __PADDisableRecalibration(BOOL);
void fn_802B1558(void*);
void fn_803DAC58(void*, s32, f32);
}

extern "C" int fn_803DAC3C(void)
{
    if (gFsaModeMenu != 0) {
        return *(int*)((u8*)gFsaModeMenu + 0x68);
    }
    return 2;
}

extern "C" const f32 lbl_805435D8;
extern "C" void fn_803DAC58(void* self_, s32 mode, f32 scale)
{
    u8* self = (u8*)self_;
    switch (mode) {
    case 0:
        ((J2DPicture*)(*(J2DScreen**)(self + 0x4))->search('Pscurh01'))->setBlackWhite(JUtility::TColor(255, 255, 120, 0), JUtility::TColor(255, 255, 120, 255));
        ((J2DPicture*)(*(J2DScreen**)(self + 0x4))->search('Pscurh02'))->setBlackWhite(JUtility::TColor(255, 255, 120, 0), JUtility::TColor(255, 255, 120, 255));
        ((J2DPicture*)(*(J2DScreen**)(self + 0x4))->search('Pscurh03'))->setBlackWhite(JUtility::TColor(255, 255, 120, 0), JUtility::TColor(255, 255, 120, 255));
        ((J2DPicture*)(*(J2DScreen**)(self + 0x4))->search('Pscurh04'))->setBlackWhite(JUtility::TColor(255, 255, 120, 0), JUtility::TColor(255, 255, 120, 255));
        ((J2DPicture*)(*(J2DScreen**)(self + 0x4))->search('Pscurh05'))->setBlackWhite(JUtility::TColor(255, 255, 120, 0), JUtility::TColor(255, 255, 120, 255));
        ((J2DPicture*)(*(J2DScreen**)(self + 0x4))->search('Pscurs01'))->setBlackWhite(JUtility::TColor(0, 0, 0, 0), JUtility::TColor(0, 0, 0, 255));
        ((J2DPicture*)(*(J2DScreen**)(self + 0x4))->search('Pscurs02'))->setBlackWhite(JUtility::TColor(0, 0, 0, 0), JUtility::TColor(0, 0, 0, 255));
        ((J2DPicture*)(*(J2DScreen**)(self + 0x4))->search('Pscurs03'))->setBlackWhite(JUtility::TColor(0, 0, 0, 0), JUtility::TColor(0, 0, 0, 255));
        ((J2DPicture*)(*(J2DScreen**)(self + 0x4))->search('Pscurs04'))->setBlackWhite(JUtility::TColor(0, 0, 0, 0), JUtility::TColor(0, 0, 0, 255));
        ((J2DPicture*)(*(J2DScreen**)(self + 0x4))->search('Pscurs05'))->setBlackWhite(JUtility::TColor(0, 0, 0, 0), JUtility::TColor(0, 0, 0, 255));
        (*(J2DScreen**)(self + 0x4))->search('Pscurh05')->setAlpha((u8)(scale = lbl_805435D8 * scale));
        (*(J2DScreen**)(self + 0x4))->search('Pscurh04')->setAlpha((u8)scale);
        (*(J2DScreen**)(self + 0x4))->search('Pscurh03')->setAlpha((u8)scale);
        (*(J2DScreen**)(self + 0x4))->search('Pscurh02')->setAlpha((u8)scale);
        (*(J2DScreen**)(self + 0x4))->search('Pscurh01')->setAlpha((u8)scale);
        (*(J2DScreen**)(self + 0x4))->search('Pscurs05')->setAlpha(100);
        (*(J2DScreen**)(self + 0x4))->search('Pscurs04')->setAlpha(100);
        (*(J2DScreen**)(self + 0x4))->search('Pscurs03')->setAlpha(100);
        (*(J2DScreen**)(self + 0x4))->search('Pscurs02')->setAlpha(100);
        (*(J2DScreen**)(self + 0x4))->search('Pscurs01')->setAlpha(100);
        ((J2DPicture*)(*(J2DScreen**)(self + 0x4))->search('Pmad01'))->setBlackWhite(JUtility::TColor(0, 0, 0, 0), JUtility::TColor(255, 210, 0, 255));
        ((J2DPicture*)(*(J2DScreen**)(self + 0x4))->search('Pmba01'))->setBlackWhite(JUtility::TColor(0, 0, 0, 0), JUtility::TColor(130, 170, 0, 255));
        break;
    case 1:
        ((J2DPicture*)(*(J2DScreen**)(self + 0x4))->search('Pscurh01'))->setBlackWhite(JUtility::TColor(0, 0, 0, 0), JUtility::TColor(0, 0, 0, 255));
        ((J2DPicture*)(*(J2DScreen**)(self + 0x4))->search('Pscurh02'))->setBlackWhite(JUtility::TColor(0, 0, 0, 0), JUtility::TColor(0, 0, 0, 255));
        ((J2DPicture*)(*(J2DScreen**)(self + 0x4))->search('Pscurh03'))->setBlackWhite(JUtility::TColor(0, 0, 0, 0), JUtility::TColor(0, 0, 0, 255));
        ((J2DPicture*)(*(J2DScreen**)(self + 0x4))->search('Pscurh04'))->setBlackWhite(JUtility::TColor(0, 0, 0, 0), JUtility::TColor(0, 0, 0, 255));
        ((J2DPicture*)(*(J2DScreen**)(self + 0x4))->search('Pscurh05'))->setBlackWhite(JUtility::TColor(0, 0, 0, 0), JUtility::TColor(0, 0, 0, 255));
        ((J2DPicture*)(*(J2DScreen**)(self + 0x4))->search('Pscurs01'))->setBlackWhite(JUtility::TColor(255, 255, 120, 0), JUtility::TColor(255, 255, 120, 255));
        ((J2DPicture*)(*(J2DScreen**)(self + 0x4))->search('Pscurs02'))->setBlackWhite(JUtility::TColor(255, 255, 120, 0), JUtility::TColor(255, 255, 120, 255));
        ((J2DPicture*)(*(J2DScreen**)(self + 0x4))->search('Pscurs03'))->setBlackWhite(JUtility::TColor(255, 255, 120, 0), JUtility::TColor(255, 255, 120, 255));
        ((J2DPicture*)(*(J2DScreen**)(self + 0x4))->search('Pscurs04'))->setBlackWhite(JUtility::TColor(255, 255, 120, 0), JUtility::TColor(255, 255, 120, 255));
        ((J2DPicture*)(*(J2DScreen**)(self + 0x4))->search('Pscurs05'))->setBlackWhite(JUtility::TColor(255, 255, 120, 0), JUtility::TColor(255, 255, 120, 255));
        (*(J2DScreen**)(self + 0x4))->search('Pscurh05')->setAlpha(100);
        (*(J2DScreen**)(self + 0x4))->search('Pscurh04')->setAlpha(100);
        (*(J2DScreen**)(self + 0x4))->search('Pscurh03')->setAlpha(100);
        (*(J2DScreen**)(self + 0x4))->search('Pscurh02')->setAlpha(100);
        (*(J2DScreen**)(self + 0x4))->search('Pscurh01')->setAlpha(100);
        (*(J2DScreen**)(self + 0x4))->search('Pscurs05')->setAlpha((u8)(scale = lbl_805435D8 * scale));
        (*(J2DScreen**)(self + 0x4))->search('Pscurs04')->setAlpha((u8)scale);
        (*(J2DScreen**)(self + 0x4))->search('Pscurs03')->setAlpha((u8)scale);
        (*(J2DScreen**)(self + 0x4))->search('Pscurs02')->setAlpha((u8)scale);
        (*(J2DScreen**)(self + 0x4))->search('Pscurs01')->setAlpha((u8)scale);
        ((J2DPicture*)(*(J2DScreen**)(self + 0x4))->search('Pmad01'))->setBlackWhite(JUtility::TColor(0, 0, 0, 0), JUtility::TColor(130, 170, 0, 255));
        ((J2DPicture*)(*(J2DScreen**)(self + 0x4))->search('Pmba01'))->setBlackWhite(JUtility::TColor(0, 0, 0, 0), JUtility::TColor(255, 210, 0, 255));
        break;
    case 2:
        ((J2DPicture*)(*(J2DScreen**)(self + 0x4))->search('Pscurh01'))->setBlackWhite(JUtility::TColor(0, 0, 0, 0), JUtility::TColor(0, 0, 0, 255));
        ((J2DPicture*)(*(J2DScreen**)(self + 0x4))->search('Pscurh02'))->setBlackWhite(JUtility::TColor(0, 0, 0, 0), JUtility::TColor(0, 0, 0, 255));
        ((J2DPicture*)(*(J2DScreen**)(self + 0x4))->search('Pscurh03'))->setBlackWhite(JUtility::TColor(0, 0, 0, 0), JUtility::TColor(0, 0, 0, 255));
        ((J2DPicture*)(*(J2DScreen**)(self + 0x4))->search('Pscurh04'))->setBlackWhite(JUtility::TColor(0, 0, 0, 0), JUtility::TColor(0, 0, 0, 255));
        ((J2DPicture*)(*(J2DScreen**)(self + 0x4))->search('Pscurh05'))->setBlackWhite(JUtility::TColor(0, 0, 0, 0), JUtility::TColor(0, 0, 0, 255));
        ((J2DPicture*)(*(J2DScreen**)(self + 0x4))->search('Pscurs01'))->setBlackWhite(JUtility::TColor(0, 0, 0, 0), JUtility::TColor(0, 0, 0, 255));
        ((J2DPicture*)(*(J2DScreen**)(self + 0x4))->search('Pscurs02'))->setBlackWhite(JUtility::TColor(0, 0, 0, 0), JUtility::TColor(0, 0, 0, 255));
        ((J2DPicture*)(*(J2DScreen**)(self + 0x4))->search('Pscurs03'))->setBlackWhite(JUtility::TColor(0, 0, 0, 0), JUtility::TColor(0, 0, 0, 255));
        ((J2DPicture*)(*(J2DScreen**)(self + 0x4))->search('Pscurs04'))->setBlackWhite(JUtility::TColor(0, 0, 0, 0), JUtility::TColor(0, 0, 0, 255));
        ((J2DPicture*)(*(J2DScreen**)(self + 0x4))->search('Pscurs05'))->setBlackWhite(JUtility::TColor(0, 0, 0, 0), JUtility::TColor(0, 0, 0, 255));
        (*(J2DScreen**)(self + 0x4))->search('Pscurh05')->setAlpha(100);
        (*(J2DScreen**)(self + 0x4))->search('Pscurh04')->setAlpha(100);
        (*(J2DScreen**)(self + 0x4))->search('Pscurh03')->setAlpha(100);
        (*(J2DScreen**)(self + 0x4))->search('Pscurh02')->setAlpha(100);
        (*(J2DScreen**)(self + 0x4))->search('Pscurh01')->setAlpha(100);
        (*(J2DScreen**)(self + 0x4))->search('Pscurs05')->setAlpha(100);
        (*(J2DScreen**)(self + 0x4))->search('Pscurs04')->setAlpha(100);
        (*(J2DScreen**)(self + 0x4))->search('Pscurs03')->setAlpha(100);
        (*(J2DScreen**)(self + 0x4))->search('Pscurs02')->setAlpha(100);
        (*(J2DScreen**)(self + 0x4))->search('Pscurs01')->setAlpha(100);
        ((J2DPicture*)(*(J2DScreen**)(self + 0x4))->search('Pmad01'))->setBlackWhite(JUtility::TColor(0, 0, 0, 0), JUtility::TColor(130, 170, 0, 255));
        ((J2DPicture*)(*(J2DScreen**)(self + 0x4))->search('Pmba01'))->setBlackWhite(JUtility::TColor(0, 0, 0, 0), JUtility::TColor(130, 170, 0, 255));
        break;
    default:
        ((J2DPicture*)(*(J2DScreen**)(self + 0x4))->search('Pscurh01'))->setBlackWhite(JUtility::TColor(0, 0, 0, 0), JUtility::TColor(0, 0, 0, 255));
        ((J2DPicture*)(*(J2DScreen**)(self + 0x4))->search('Pscurh02'))->setBlackWhite(JUtility::TColor(0, 0, 0, 0), JUtility::TColor(0, 0, 0, 255));
        ((J2DPicture*)(*(J2DScreen**)(self + 0x4))->search('Pscurh03'))->setBlackWhite(JUtility::TColor(0, 0, 0, 0), JUtility::TColor(0, 0, 0, 255));
        ((J2DPicture*)(*(J2DScreen**)(self + 0x4))->search('Pscurh04'))->setBlackWhite(JUtility::TColor(0, 0, 0, 0), JUtility::TColor(0, 0, 0, 255));
        ((J2DPicture*)(*(J2DScreen**)(self + 0x4))->search('Pscurh05'))->setBlackWhite(JUtility::TColor(0, 0, 0, 0), JUtility::TColor(0, 0, 0, 255));
        ((J2DPicture*)(*(J2DScreen**)(self + 0x4))->search('Pscurs01'))->setBlackWhite(JUtility::TColor(0, 0, 0, 0), JUtility::TColor(0, 0, 0, 255));
        ((J2DPicture*)(*(J2DScreen**)(self + 0x4))->search('Pscurs02'))->setBlackWhite(JUtility::TColor(0, 0, 0, 0), JUtility::TColor(0, 0, 0, 255));
        ((J2DPicture*)(*(J2DScreen**)(self + 0x4))->search('Pscurs03'))->setBlackWhite(JUtility::TColor(0, 0, 0, 0), JUtility::TColor(0, 0, 0, 255));
        ((J2DPicture*)(*(J2DScreen**)(self + 0x4))->search('Pscurs04'))->setBlackWhite(JUtility::TColor(0, 0, 0, 0), JUtility::TColor(0, 0, 0, 255));
        ((J2DPicture*)(*(J2DScreen**)(self + 0x4))->search('Pscurs05'))->setBlackWhite(JUtility::TColor(0, 0, 0, 0), JUtility::TColor(0, 0, 0, 255));
        (*(J2DScreen**)(self + 0x4))->search('Pscurh05')->setAlpha(100);
        (*(J2DScreen**)(self + 0x4))->search('Pscurh04')->setAlpha(100);
        (*(J2DScreen**)(self + 0x4))->search('Pscurh03')->setAlpha(100);
        (*(J2DScreen**)(self + 0x4))->search('Pscurh02')->setAlpha(100);
        (*(J2DScreen**)(self + 0x4))->search('Pscurh01')->setAlpha(100);
        (*(J2DScreen**)(self + 0x4))->search('Pscurs05')->setAlpha(100);
        (*(J2DScreen**)(self + 0x4))->search('Pscurs04')->setAlpha(100);
        (*(J2DScreen**)(self + 0x4))->search('Pscurs03')->setAlpha(100);
        (*(J2DScreen**)(self + 0x4))->search('Pscurs02')->setAlpha(100);
        (*(J2DScreen**)(self + 0x4))->search('Pscurs01')->setAlpha(100);
        ((J2DPicture*)(*(J2DScreen**)(self + 0x4))->search('Pmad01'))->setBlackWhite(JUtility::TColor(0, 0, 0, 0), JUtility::TColor(130, 170, 0, 255));
        ((J2DPicture*)(*(J2DScreen**)(self + 0x4))->search('Pmba01'))->setBlackWhite(JUtility::TColor(0, 0, 0, 0), JUtility::TColor(130, 170, 0, 255));
        (*(J2DScreen**)(self + 0x4))->search('Pscuro02')->setAlpha((u8)((f32)self[0xa2] * scale));
        (*(J2DScreen**)(self + 0x4))->search('Pscuro01')->setAlpha((u8)((f32)self[0xa2] * scale));
        break;
    }
}

// Crossfade the incoming and outgoing mode panes using their saved alpha values.
extern "C" void fn_803DCCA4(u8* menu)
{
    f32 alphaScale;
    if (*(s32*)(menu + 0x90) != 0) {
        *(s32*)(menu + 0x90) = *(s32*)(menu + 0x90) + 1;
        alphaScale = (f32)*(s32*)(menu + 0x90) / (f32)*(s16*)(gMenuSettings + 0x12e);
        if (*(s32*)(menu + 0x90) >= *(s16*)(gMenuSettings + 0x12e)) {
            *(s32*)(menu + 0x90) = 0;
        }
        if (menu[0x9e] != 0 && menu[0x9f] != 0) {
            (*(J2DScreen**)(menu + 0x8))->search(FSA_MODE_MENU_PIM_01)->setAlpha(0);
            (*(J2DScreen**)(menu + 0x8))->search(FSA_MODE_MENU_PIM_02)->setAlpha(0);
        }
        if (menu[0x9e] != 1 && menu[0x9f] != 1) {
            (*(J2DScreen**)(menu + 0x8))->search(FSA_MODE_MENU_PIM_11)->setAlpha(0);
            (*(J2DScreen**)(menu + 0x8))->search(FSA_MODE_MENU_PIM_12)->setAlpha(0);
        }
        if (*(s32*)(menu + 0x84) != FSA_MODE_MENU_HIDE_INCOMING) {
            switch (menu[0x9e]) {
            case 0:
                (*(J2DScreen**)(menu + 0x8))->search(FSA_MODE_MENU_PIM_01)->setAlpha((u8)(menu[0x11a] * alphaScale));
                (*(J2DScreen**)(menu + 0x8))->search(FSA_MODE_MENU_PIM_02)->setAlpha((u8)(menu[0x11b] * alphaScale));
                break;
            case 1:
                (*(J2DScreen**)(menu + 0x8))->search(FSA_MODE_MENU_PIM_11)->setAlpha((u8)(menu[0x11c] * alphaScale));
                (*(J2DScreen**)(menu + 0x8))->search(FSA_MODE_MENU_PIM_12)->setAlpha((u8)(menu[0x11d] * alphaScale));
                break;
            case 2:
                break;
            }
        }
        alphaScale = sFsaMenuOne - alphaScale;
        if (*(s32*)(menu + 0x84) != FSA_MODE_MENU_HIDE_OUTGOING || menu[0x9e] != menu[0x9f]) {
            switch (menu[0x9f]) {
            case 0:
                (*(J2DScreen**)(menu + 0x8))->search(FSA_MODE_MENU_PIM_01)->setAlpha((u8)(menu[0x11a] * alphaScale));
                (*(J2DScreen**)(menu + 0x8))->search(FSA_MODE_MENU_PIM_02)->setAlpha((u8)(menu[0x11b] * alphaScale));
                break;
            case 1:
                (*(J2DScreen**)(menu + 0x8))->search(FSA_MODE_MENU_PIM_11)->setAlpha((u8)(menu[0x11c] * alphaScale));
                (*(J2DScreen**)(menu + 0x8))->search(FSA_MODE_MENU_PIM_12)->setAlpha((u8)(menu[0x11d] * alphaScale));
                break;
            case 2:
                break;
            }
        }
    }
}

extern "C" void fn_803DD19C(void)
{
}

extern "C" void fn_803DD1A0(void)
{
}

// Bounce the selected footer and its cursor while both cursor images pulse.
extern "C" void FsaMenu_AnimateFooterCursor(FsaModeMenuContext* menu) {
    f32 alphaScale;
    s32 blinkFrame = menu->cursorBlinkFrame;
    if (blinkFrame < FSA_MODE_MENU_CURSOR_BLINK_HALF_PERIOD) {
        alphaScale = (f32)(blinkFrame * blinkFrame) / sFsaMenuBlinkHalfPeriodSquared;
    } else {
        s32 fadeFrame = blinkFrame - FSA_MODE_MENU_CURSOR_BLINK_HALF_PERIOD;
        alphaScale = sFsaMenuOne - (f32)(fadeFrame * fadeFrame) / sFsaMenuBlinkHalfPeriodSquared;
    }

    s32 bounceFrame;
    s32 moveFrame = menu->cursorMoveFrame;
    if (moveFrame < FSA_MODE_MENU_CURSOR_MOVE_FRAMES / 2) {
        bounceFrame = moveFrame;
    } else {
        bounceFrame = FSA_MODE_MENU_CURSOR_MOVE_FRAMES - moveFrame;
    }
    f32 offsetY = sFsaMenuBounceHeight * (f32)(bounceFrame * bounceFrame) / sFsaMenuBounceHalfPeriodSquared;
    if (menu->selectedAction == 0) {
        PaneState_MoveFromCenter(menu->footerPanes[0], sFsaMenuZero, offsetY);
        PaneState_MoveFromCenter(menu->footerPanes[1], sFsaMenuZero, sFsaMenuZero);
        PaneState_MoveFromCenter(menu->cursorPane, sFsaMenuZero, offsetY);
    } else {
        PaneState_MoveFromCenter(menu->footerPanes[0], sFsaMenuZero, sFsaMenuZero);
        PaneState_MoveFromCenter(menu->footerPanes[1], sFsaMenuZero, offsetY);
        PaneState_MoveFromCenter(menu->cursorPane, menu->footerPanes[1]->x - menu->footerPanes[0]->x, offsetY);
    }

    J2DPane* pane = menu->cursorScreen->search('Paccur01');
    pane->setAlpha((u8)((f32)menu->cursorAlpha * alphaScale));
    pane = menu->cursorScreen->search('Paccur02');
    pane->setAlpha((u8)((f32)menu->cursorAlpha * alphaScale));
}

extern "C" void fn_803DD3DC(void)
{
}

extern "C" void fn_803DD3E0(u8* self)
{
    f32 f31;
    if (self[0x9e] == 3 || *(s32*)(self + 0x84) != 1) {
        s32 v = *(s32*)(self + 0x8c);
        if (v < 30) {
            f31 = (f32)(v * v) / sFsaMenuBlinkHalfPeriodSquared;
        } else {
            s32 t = v - 30;
            f31 = sFsaMenuOne - (f32)(t * t) / sFsaMenuBlinkHalfPeriodSquared;
        }
    } else {
        s32 v = *(s32*)(self + 0x8c);
        if (v < 60) {
            f31 = (f32)(v * v) / lbl_80543608;
        } else {
            s32 t = v - 60;
            f31 = sFsaMenuOne - (f32)(t * t) / lbl_80543608;
        }
    }
    s32 d;
    s32 w = *(s32*)(self + 0x88);
    if (w < 5) {
        d = w;
    } else {
        d = 10 - w;
    }
    f32 f30 = sFsaMenuBounceHeight * (f32)(d * d) / sFsaMenuBounceHalfPeriodSquared;
    switch (self[0x9e]) {
    case 0:
        PaneState_MoveFromCenter(*(void**)(self + 0x34), sFsaMenuZero, f30);
        PaneState_MoveFromCenter(*(void**)(self + 0x38), sFsaMenuZero, sFsaMenuZero);
        PaneState_MoveFromCenter(*(void**)(self + 0x30), sFsaMenuZero, sFsaMenuZero);
        PaneState_MoveFromCenter(*(void**)(self + 0x44), sFsaMenuZero, f30);
        PaneState_MoveFromCenter(*(void**)(self + 0x48), sFsaMenuZero, sFsaMenuZero);
        fn_803DAC58(self, self[0x9e], f31);
        *(u8*)(*(u8**)(*(u8**)(self + 0x40) + 4) + 0xb0) = 0;
        break;
    case 1:
        PaneState_MoveFromCenter(*(void**)(self + 0x34), sFsaMenuZero, sFsaMenuZero);
        PaneState_MoveFromCenter(*(void**)(self + 0x38), sFsaMenuZero, f30);
        PaneState_MoveFromCenter(*(void**)(self + 0x30), sFsaMenuZero, sFsaMenuZero);
        PaneState_MoveFromCenter(*(void**)(self + 0x44), sFsaMenuZero, sFsaMenuZero);
        PaneState_MoveFromCenter(*(void**)(self + 0x48), sFsaMenuZero, f30);
        fn_803DAC58(self, self[0x9e], f31);
        *(u8*)(*(u8**)(*(u8**)(self + 0x40) + 4) + 0xb0) = 0;
        break;
    case 2:
        PaneState_MoveFromCenter(*(void**)(self + 0x34), sFsaMenuZero, sFsaMenuZero);
        PaneState_MoveFromCenter(*(void**)(self + 0x38), sFsaMenuZero, sFsaMenuZero);
        PaneState_MoveFromCenter(*(void**)(self + 0x30), sFsaMenuZero, sFsaMenuZero);
        PaneState_MoveFromCenter(*(void**)(self + 0x44), sFsaMenuZero, sFsaMenuZero);
        PaneState_MoveFromCenter(*(void**)(self + 0x48), sFsaMenuZero, sFsaMenuZero);
        fn_803DAC58(self, self[0x9e], f31);
        *(u8*)(*(u8**)(*(u8**)(self + 0x40) + 4) + 0xb0) = 0;
        break;
    default:
        PaneState_MoveFromCenter(*(void**)(self + 0x34), sFsaMenuZero, sFsaMenuZero);
        PaneState_MoveFromCenter(*(void**)(self + 0x38), sFsaMenuZero, sFsaMenuZero);
        PaneState_MoveFromCenter(*(void**)(self + 0x44), sFsaMenuZero, sFsaMenuZero);
        PaneState_MoveFromCenter(*(void**)(self + 0x48), sFsaMenuZero, sFsaMenuZero);
        PaneState_MoveFromCenter(*(void**)(self + 0x30), sFsaMenuZero, f30);
        PaneState_MoveFromCenter(*(void**)(self + 0x40), sFsaMenuZero, f30);
        fn_803DAC58(self, self[0x9e], f31);
        *(u8*)(*(u8**)(*(u8**)(self + 0x40) + 4) + 0xb0) = 1;
        break;
    }
}

extern "C" void fn_803DD760(void)
{
}

// The 32 bytes of the shared state that survive a restart, kept at 0x80700000.
struct FsaRestartState {
    /* 0x000 */ u8 m000[0x216];
    /* 0x216 */ u8 mResetData[32];

    u8 getResetByte(int i) const { return mResetData[i]; }
};
static inline void setRestartByte(int i, u8 value) {
    *(u8*)(0x80700000 + i) = value;
}
#pragma opt_strength_reduction off
#pragma opt_common_subs off
extern "C" void fn_803DD764(void* self_) {
    u8* self = (u8*)self_;
    DVDFileInfo fileInfo;
    u32 arg;
    f32& fade = *(f32*)(self + 0x7c);
    fade += 10.0f;
    if (fade >= 255.0f) {
        fade = 255.0f;
        arg = 0xb;
        if (fn_80457F80(gSoundMgr, &arg, -2)) {
            s16& countdown = *(s16*)(self + 0x98);
            if (--countdown <= 0 && DVDOpen(lbl_80477898, &fileInfo) == 1) {
                struct ResetByte {
                    u8 mValue;
                    ResetByte& operator=(const ResetByte& other) {
                        mValue = other.mValue;
                        return *this;
                    }
                };
                struct ResetData {
                    ResetByte mBytes[32];
                };
                struct ResetGameInfo {
                    u8 m000[0x216];
                    ResetData mResetData;
                    ResetByte& getResetByte(int i) { return mResetData.mBytes[i]; }
                };
                for (int i = 0; i < 32; ++i) {
                    ResetByte& b = ((ResetGameInfo*)gGameSharedState)->getResetByte(i);
                    *(u8*)(i - 0x7f900000) = b.mValue;
                }
                OSSetSaveRegion((void*)0x80700000, (void*)0x8070001f);
                __PADDisableRecalibration(1);
                fn_802B1558(lbl_8053ACA8);
                OSSetBootDol(fileInfo.startAddr);
                OSResetSystem(0, 0, 0);
            }
        }
    }
}
#pragma opt_common_subs reset
#pragma opt_strength_reduction reset
extern "C" void fn_803DD8E8(void* self_)
{
    u8* self = (u8*)self_;
    *(f32*)(self + 0x78) += 10.0f;
    if (*(f32*)(self + 0x78) >= 255.0f) {
        *(f32*)(self + 0x78) = 255.0f;
        *(f32*)(self + 0x7c) = 0.0f;
        s32 v = *(s16*)(self + 0x9a) + 1;
        *(s16*)(self + 0x9a) = v;
        if ((s16)v > 100) {
            *(int*)(self + 0x84) = 7;
        }
    }
}

#pragma opt_propagation off
extern "C" void fn_803DD93C(void* self_)
{
    u8* self = (u8*)self_;
    *(f32*)(self + 0x7c) += 10.0f;
    if (*(f32*)(self + 0x7c) >= 255.0f) {
        *(f32*)(self + 0x7c) = 255.0f;
        *(int*)(self + 0x84) = 6;
    }
}
#pragma opt_propagation reset
// Panes of each menu part, in the order of their saved alphas (self + 0xa3 and on).
// These are the pieces of lbl_804774C8 (+0x000, +0x190, +0x1c0, +0x248, +0x2e8, +0x368, +0x390).
// Only its first 0x200 bytes are transcribed: every tag after 'Pmadb05' is still 0 here
// and must be read from the game before this file can be linked.
static const u64 sWindowPaneTags[50] = {
    'Pmov01', 'Pexbk02', 'Pexbk01', 'Pexb07', 'Pexb06', 'Pexb05', 'Pexb04', 'Pexb03', 'Pexb02', 'Pexb01',
    'Pmf06', 'Pmf05', 'Pmf04', 'Pmf03', 'Pmf02', 'Pmf01', 'Wgbco01', 'Pogb02', 'Pogb01', 'Tagb02',
    'Tagb01', 'Wnop01', 'Tnop02', 'Tnop01', 'Pexpb09', 'Pexpb08', 'Pexpb07', 'Pexpb06', 'Pexpb05', 'Pexpb04',
    'Pexpb03', 'Pexpb02', 'Pexpb01', 'Texp01', 'Wnop02', 'Pcon04', 'Pcon03', 'Pgba04', 'Pgba03', 'Psls04',
    'Psls03', 'Tnop04', 'Tnop03', 'Wgbco02', 'Pogb03', 'Pogb04', 'Tagb03', 'Tagb04', 'Tnop05', 'Tnop06',
};
static const u64 sModePaneTags[6] = {
    'Pmopb04', 'Pmopb03', 'Pmopb02', 'Pmopb01', 'Pmop02', 'Pmop01',
};
static const u64 sAdventurePaneTags[17] = {
    'Pmadbb07', 'Pmadbb06', 'Pmadbb05', 'Pmadbb04', 'Pmadbb03', 'Pmadbb02',
    'Pmadbb01', 'Pmadb05', 'Pmadb04', 'Pmadb03', 'Pmadb02', 'Pmadb01',
    'Pmad02', 'Pmad01', 'Phy03', 'Phy02', 'Phy01',
};
static const u64 sBattlePaneTags[20] = {
    'Pmbabb07', 'Pmbabb06', 'Pmbabb05', 'Pmbabb04', 'Pmbabb03', 'Pmbabb02',
    'Pmbabb01', 'Pmbab05', 'Pmbab04', 'Pmbab03', 'Pmbab02', 'Pmbab01',
    'Pmbam02', 'Pmbam01', 'Pmbalk02', 'Pmbal02', 'Pmbalk01', 'Pmbal01',
    'Pmba02', 'Pmba01',
};
static const u64 sUnusedPaneTags[16] = {
    'Pmnvbb07', 'Pmnvbb06', 'Pmnvbb05', 'Pmnvbb04', 'Pmnvbb03', 'Pmnvbb02',
    'Pmnvbb01', 'Pmnvb05', 'Pmnvb04', 'Pmnvb03', 'Pmnvb02', 'Pmnvb01',
    'Pmnv02', 'Pmnv01', 'Pmte02', 'Pmte01',
};
static const u64 sStartPaneTags[5] = {
    'Pstrb04', 'Pstrb03', 'Pstrb02', 'Pstrb01', 'Tstr01',
};
static const u64 sBackPaneTags[5] = {
    'Pbacb04', 'Pbacb03', 'Pbacb02', 'Pbacb01', 'Tbac01',
};
// lbl_80477880 / lbl_8047788C / lbl_80477898: the message ids shown for each mode, and the
// executable the menu restarts into. fn_803DFF40's file names follow them in the pool.
static const s32 sModeHelpMessageIds[3] = { 0x34, 0x35, 0x36 };
static const s32 sModeTitleMessageIds[3] = { 0xf3, 0xf4, 0xf3 };
static const char sBootDolPath[] = "/DOL/framework.dol";

// Layout of lbl_804774C8: the pane tags of each menu part.
struct FsaPaneTagTable {
    /* 0x000 */ u64 window[50];
    /* 0x190 */ u64 mode[6];
    /* 0x1C0 */ u64 adventure[17];
    /* 0x248 */ u64 battle[20];
    /* 0x2E8 */ u64 unused[16];
    /* 0x368 */ u64 start[5];
    /* 0x390 */ u64 back[5];
};
static inline void otherMenuIndices(s32* out, const u8* selected) {
    for (s32 i = 0; i < 2; i++) {
        if (*selected != i) *out++ = i;
    }
}
static inline void animateMenuPaneRow(u8* self) {
    u8* cur = self + 4;
    for (s32 i = 1; i < 7; i++, cur += 4) {
        fn_80402B10(*(void**)(cur + 0x14), 0x14, sFsaMenuZero, 0, lbl_80543614);
    }
}
#pragma opt_lifetimes off
extern "C" void fn_803DD970(u8* self)
{
    s32 start;
    void** row;
    u8 ok1;
    u8 ok2;
    s32 j;
    s32 windowIndex;
    s32 startIndex;
    s32 backIndex;
    const u64* windowTag;
    s32 i;
    s32 modeIndex;
    const u64* startTag;
    const u64* backTag;
    const u64* tag;
    const u64* modeTag;
    f32 windowFade;
    void* obj;
    void* startObj;
    void* backObj;
    s32 sel[2];

    s16 frame = *(s16*)(self + 0x9c);
    s32 n = 0;
    *(s16*)(self + 0x9c) = frame + 1;
    s32* out = &sel[n];
    ok1 = 0;
    ok2 = 0;
    for (; n < 2; n++) {
        if (self[0x9e] != n) *out++ = n;
    }
    if (*(s16*)(self + 0x9c) > 0) {
        ok1 = fn_80402B10(*(void**)(self + 0x14), 0x14, sFsaMenuZero, 0, lbl_80543614);
        s32 m;
        u8* cur = self + 4;
        for (m = 1; m < 7; m++, cur += 4) {
            fn_80402B10(*(void**)(cur + 0x14), 0x14, sFsaMenuZero, 0, lbl_80543614);
        }
        s32 t = *(s16*)(self + 0x9c);
        if (t > 20) {
            t = 20;
        }
        windowFade = 1.0f - (f32)(t * t) / lbl_80543618;
        windowTag = sWindowPaneTags;
        for (windowIndex = 0; windowIndex < 50; windowIndex++, windowTag++) {
            if (windowIndex == 0) {
                obj = *(void**)(self + 0x8);
                obj = ((J2DScreen*)obj)->search(*windowTag);
                ((J2DPane*)obj)->setAlpha((u8)(windowFade * (f32)self[0xa3 + windowIndex]));
            } else {
                obj = *(void**)(self + 0x4);
                obj = ((J2DScreen*)obj)->search(*windowTag);
                ((J2DPane*)obj)->setAlpha((u8)(windowFade * (f32)self[0xa3 + windowIndex]));
            }
        }
    }
    row = (void**)self;
    for (j = 0, start = 10; j < 2; j++, start += 5, row++) {
        if (*(s16*)(self + 0x9c) > start) {
            PaneState_SlideY(*(void**)((u8*)row + 0x50), 0x14, sFsaMenuZero, 0, lbl_8054361C);
            s32 t = *(s16*)(self + 0x9c) - start;
            if (t > 20) {
                t = 20;
            }
            f32 phase = (f32)(t * t) / lbl_80543618;
            if (j == 0) {
                f32 fade = sFsaMenuOne - phase;
                startTag = sStartPaneTags;
                for (startIndex = 0; startIndex < 5; startIndex++, startTag++) {
                    startObj = *(void**)(self + 0x4);
                    startObj = ((J2DScreen*)startObj)->search(*startTag);
                    ((J2DPane*)startObj)->setAlpha((u8)(fade * (f32)self[0x110 + startIndex]));
                }
            } else {
                f32 fade = sFsaMenuOne - phase;
                backTag = sBackPaneTags;
                for (backIndex = 0; backIndex < 5; backIndex++, backTag++) {
                    backObj = *(void**)(self + 0x4);
                    backObj = ((J2DScreen*)backObj)->search(*backTag);
                    ((J2DPane*)backObj)->setAlpha((u8)(fade * (f32)self[0x115 + backIndex]));
                }
            }
        }
    }
    if (*(s16*)(self + 0x9c) > 0) {
        PaneState_SlideY(*(void**)(self + 0x34 + self[0x9e] * 4), 0x14, lbl_80543620 - *(f32*)(self + 0x6c + self[0x9e] * 4), 0, sFsaMenuZero);
        PaneState_SlideY(*(void**)(self + 0x44 + self[0x9e] * 4), 0x14, lbl_80543620 - *(f32*)(self + 0x6c + self[0x9e] * 4), 0, sFsaMenuZero);
    }
    for (s32 n = 0; n < 1; n++) {
        if (*(s16*)(self + 0x9c) > n * 5 + 5) {
            ok1 = fn_80402B10(*(void**)(self + 0x34 + sel[n] * 4), 0x14, lbl_80543614, 0, sFsaMenuZero);
            fn_80402B10(*(void**)(self + 0x44 + sel[n] * 4), 0x14, lbl_80543614, 0, sFsaMenuZero);
            s32 t = *(s16*)(self + 0x9c) - (n * 5 + 5);
            if (t > 20) {
                t = 20;
            }
            f32 fade = (f32)(t * t) / lbl_80543618;
            switch (sel[n]) {
            case 0:
                tag = sAdventurePaneTags;
                for (i = 0; i < 17; i++, tag++) {
                    obj = *(void**)(self + 0x4);
                    obj = ((J2DScreen*)obj)->search(*tag);
                    ((J2DPane*)obj)->setAlpha((u8)(fade * (f32)self[0xdb + i]));
                }
                break;
            case 1:
                tag = sBattlePaneTags;
                for (i = 0; i < 20; i++, tag++) {
                    obj = *(void**)(self + 0x4);
                    obj = ((J2DScreen*)obj)->search(*tag);
                    ((J2DPane*)obj)->setAlpha((u8)(fade * (f32)self[0xec + i]));
                }
                break;
            }
        }
    }
    if (*(s16*)(self + 0x9c) > 15) {
        ok2 = PaneState_SlideY(*(void**)(self + 0x30), 0xf, lbl_8054361C, 0, sFsaMenuZero);
        s32 t = *(s16*)(self + 0x9c) - 15;
        if (t > 15) {
            t = 15;
        }
        f32 fade = (f32)(t * t) / lbl_80543624;
        modeTag = sModePaneTags;
        for (modeIndex = 0; modeIndex < 6; modeIndex++, modeTag++) {
            obj = *(void**)(self + 0x4);
            obj = ((J2DScreen*)obj)->search(*modeTag);
            ((J2DPane*)obj)->setAlpha((u8)(fade * (f32)self[0xd5 + modeIndex]));
        }
    }
    if (ok1 && ok2) {
        *(u8*)(*(u8**)(*(u8**)(self + 0x14) + 4) + 0xb0) = 0;
        *(u8*)(*(u8**)(*(u8**)(self + 0x18) + 4) + 0xb0) = 0;
        *(u8*)(*(u8**)(*(u8**)(self + 0x1c) + 4) + 0xb0) = 0;
        *(u8*)(*(u8**)(*(u8**)(self + 0x20) + 4) + 0xb0) = 0;
        *(u8*)(*(u8**)(*(u8**)(self + 0x24) + 4) + 0xb0) = 0;
        *(u8*)(*(u8**)(*(u8**)(self + 0x28) + 4) + 0xb0) = 0;
        *(u8*)(*(u8**)(*(u8**)(self + 0x2c) + 4) + 0xb0) = 0;
        *(u8*)(*(u8**)(*(u8**)(self + 0x50) + 4) + 0xb0) = 0;
        *(u8*)(*(u8**)(*(u8**)(self + 0x54) + 4) + 0xb0) = 0;
        *(s32*)(self + 0x80) = 0;
        *(s32*)(self + 0x88) = 0;
        *(s32*)(self + 0x8c) = 0;
        *(s32*)(self + 0x84) = 1;
        *(s32*)(self + 0x90) = 1;
    }
}
#pragma opt_lifetimes reset
extern "C" s32 gPadState;
extern "C" s32 gGameContext;
extern "C" s32 gSoundMgr;
extern "C" u8 gGameSharedState[];
extern "C" const f32 lbl_80543620;
extern "C" const f32 lbl_8054361C;
extern "C" s32 Pad_IsTriggered(s32 a, s32 b, s32 c);
extern "C" s32 Pad_IsRepeated(s32 a, s32 b, s32 c);
extern "C" void PlayMenuSound(s32 a, s32 b, s32 c);
extern "C" void Sound_StopBgm(s32 a, s32 b);
extern "C" void PaneState_MoveFromCenter(void* a, f32 b, f32 c);
// Handle mode confirmation and cancellation, updating the choice panes and cursor timers.
extern "C" void fn_803DE05C(FsaModeMenuContext* menu) {
    if (menu->cursorMoveFrame != 0) {
        menu->cursorMoveFrame += 1;
        if (menu->cursorMoveFrame > FSA_MODE_MENU_CURSOR_MOVE_FRAMES) {
            menu->cursorMoveFrame = 0;
        }
    }
    if (menu->selectedMode == 2) {
        s32 animationFrame = ((s32 (*)(void*))(*(void**)(menu->animation + 0x18)))(menu->animation);
        s32 animationBoundary = ((s32 (*)(s32))(*(void**)(menu->animation + 0x10)))(animationFrame);
        if ((u32)(animationFrame - animationBoundary) <= 1) {
            menu->cursorBlinkFrame = 0;
            return;
        }
    }
    if ((u32)Pad_IsTriggered(gPadState, PAD_BUTTON_A | PAD_BUTTON_START, 1) != 0) {
        menu->inputDelay = 3;
        if (menu->selectedAction == 0) {
            if (menu->selectedMode == 0) {
                ((u8*)gGameContext)[0x7f] = 1;
                menu->nextScreen = 3;
            } else if (menu->selectedMode == 1) {
                ((u8*)gGameContext)[0x7f] = 0;
                menu->nextScreen = 3;
            } else if (menu->selectedMode == 2) {
                menu->transitionProgress = sFsaMenuZero;
                menu->transitionState = FSA_MODE_MENU_THIRD_MODE_TRANSITION;
                Sound_StopBgm(gSoundMgr, 0x3c);
            }
            u8* savedSettings = gGameSharedState;
            savedSettings[SHARED_FLAG_OFFSET(FSA_MODE_MENU_SAVED_MODE_OFFSET)] = menu->selectedMode;
            PlayMenuSound(gSoundMgr, 0xb, -1);
        } else {
            menu->paneTransitionFrame = 0;

            for (s32 paneIndex = 0; paneIndex < 2; paneIndex++) {
                *(u8*)(*(u8**)((u8*)menu->choicePanes[paneIndex] + 4) + 0xb0) = 1;
                *(u8*)(*(u8**)((u8*)menu->choiceOverlayPanes[paneIndex] + 4) + 0xb0) = 1;
                if (paneIndex == menu->selectedMode) {
                    PaneState_MoveFromCenter(menu->choicePanes[paneIndex], sFsaMenuZero, lbl_80543620 - menu->choiceCenterY[paneIndex]);
                    PaneState_MoveFromCenter(menu->choiceOverlayPanes[paneIndex], sFsaMenuZero, lbl_80543620 - menu->choiceCenterY[paneIndex]);
                } else {
                    PaneState_MoveFromCenter(menu->choicePanes[paneIndex], lbl_80543614, sFsaMenuZero);
                    PaneState_MoveFromCenter(menu->choiceOverlayPanes[paneIndex], lbl_80543614, sFsaMenuZero);
                }
                *(s16*)((u8*)menu->choicePanes[paneIndex] + 0x20) = 0;
                *(s16*)((u8*)menu->choicePanes[paneIndex] + 0x22) = 0;
                *(s16*)((u8*)menu->choiceOverlayPanes[paneIndex] + 0x20) = 0;
                *(s16*)((u8*)menu->choiceOverlayPanes[paneIndex] + 0x22) = 0;
            }
            *(u8*)(*(u8**)((u8*)menu->promptPane + 4) + 0xb0) = 1;
            PaneState_MoveFromCenter(menu->promptPane, sFsaMenuZero, lbl_8054361C);
            *(s16*)((u8*)menu->promptPane + 0x22) = 0;

            for (s32 paneIndex = 0; paneIndex < 7; paneIndex++) {
                f32 zero = *(volatile f32*)&sFsaMenuZero;
            PaneState_MoveFromCenter(menu->backdropPanes[paneIndex], zero, zero);
                *(s16*)((u8*)menu->backdropPanes[paneIndex] + 0x20) = 0;
            }

            for (s32 paneIndex = 0; paneIndex < 2; paneIndex++) {
                f32 zero = *(volatile f32*)&sFsaMenuZero;
            PaneState_MoveFromCenter(menu->footerPanes[paneIndex], zero, zero);
                *(s16*)((u8*)menu->footerPanes[paneIndex] + 0x22) = 0;
            }
            *(u8*)(*(u8**)((u8*)menu->cursorPane + 4) + 0xb0) = 0;
            menu->transitionState = FSA_MODE_MENU_PANE_RESET;
            PlayMenuSound(gSoundMgr, 0xc, -1);
        }
    } else if ((u32)Pad_IsTriggered(gPadState, PAD_BUTTON_B, 1) != 0) {
        menu->paneTransitionFrame = 0;
        menu->inputDelay = 3;

        for (s32 paneIndex = 0; paneIndex < 2; paneIndex++) {
            *(u8*)(*(u8**)((u8*)menu->choicePanes[paneIndex] + 4) + 0xb0) = 1;
            *(u8*)(*(u8**)((u8*)menu->choiceOverlayPanes[paneIndex] + 4) + 0xb0) = 1;
            if (paneIndex == menu->selectedMode) {
                PaneState_MoveFromCenter(menu->choicePanes[paneIndex], sFsaMenuZero, lbl_80543620 - menu->choiceCenterY[paneIndex]);
                PaneState_MoveFromCenter(menu->choiceOverlayPanes[paneIndex], sFsaMenuZero, lbl_80543620 - menu->choiceCenterY[paneIndex]);
            } else {
                PaneState_MoveFromCenter(menu->choicePanes[paneIndex], lbl_80543614, sFsaMenuZero);
                PaneState_MoveFromCenter(menu->choiceOverlayPanes[paneIndex], lbl_80543614, sFsaMenuZero);
            }
            *(s16*)((u8*)menu->choicePanes[paneIndex] + 0x20) = 0;
            *(s16*)((u8*)menu->choicePanes[paneIndex] + 0x22) = 0;
            *(s16*)((u8*)menu->choiceOverlayPanes[paneIndex] + 0x20) = 0;
            *(s16*)((u8*)menu->choiceOverlayPanes[paneIndex] + 0x22) = 0;
        }
        *(u8*)(*(u8**)((u8*)menu->promptPane + 4) + 0xb0) = 1;
        PaneState_MoveFromCenter(menu->promptPane, sFsaMenuZero, lbl_8054361C);
        *(s16*)((u8*)menu->promptPane + 0x22) = 0;

        for (s32 paneIndex = 0; paneIndex < 7; paneIndex++) {
            f32 zero = *(volatile f32*)&sFsaMenuZero;
            PaneState_MoveFromCenter(menu->backdropPanes[paneIndex], zero, zero);
            *(s16*)((u8*)menu->backdropPanes[paneIndex] + 0x20) = 0;
        }

        for (s32 paneIndex = 0; paneIndex < 2; paneIndex++) {
            f32 zero = *(volatile f32*)&sFsaMenuZero;
            PaneState_MoveFromCenter(menu->footerPanes[paneIndex], zero, zero);
            *(s16*)((u8*)menu->footerPanes[paneIndex] + 0x22) = 0;
        }
        *(u8*)(*(u8**)((u8*)menu->cursorPane + 4) + 0xb0) = 0;
        menu->transitionState = FSA_MODE_MENU_PANE_RESET;
        PlayMenuSound(gSoundMgr, 0xc, -1);
    } else if ((u32)Pad_IsRepeated(gPadState, 2, 1) != 0) {
        if (menu->selectedAction == 0) {
            menu->selectedAction = 1;
            menu->cursorMoveFrame = 1;
            menu->cursorBlinkFrame = FSA_MODE_MENU_CURSOR_BLINK_HALF_PERIOD;
            PlayMenuSound(gSoundMgr, 0x26, -1);
        }
    } else if ((u32)Pad_IsRepeated(gPadState, 1, 1) != 0) {
        if (menu->selectedAction == 1) {
            menu->selectedAction = 0;
            menu->cursorMoveFrame = 1;
            menu->cursorBlinkFrame = FSA_MODE_MENU_CURSOR_BLINK_HALF_PERIOD;
            PlayMenuSound(gSoundMgr, 0x26, -1);
        }
    }
    menu->cursorBlinkFrame += 1;
    if (menu->cursorBlinkFrame >= FSA_MODE_MENU_CURSOR_BLINK_FRAMES) {
        menu->cursorBlinkFrame = 0;
    }
}

extern const float lbl_80543628;
extern const float lbl_805435E0;


#pragma opt_lifetimes off
extern "C" void fn_803DE58C(u8* self)
{
    u8 ok1;
    u8 ok2;
    s32 i;
    s32 j;
    s32 k;
    const u64* adventureTag;
    const u64* battleTag;
    const u64* modeTag;
    const u64* windowTag;
    const u64* rowTag;
    void* obj;
    s32 sel[2];

    s16 frame = *(s16*)(self + 0x9c);
    s32 n = 0;
    *(s16*)(self + 0x9c) = frame + 1;
    s32* q = &sel[n];
    ok1 = 0;
    ok2 = 0;
    for (; n < 2; n++) {
        if (self[0x9e] != n) *q++ = n;
    }
    for (s32 n = 0; n < 1; n++) {
        if (*(s16*)(self + 0x9c) > n) {
            fn_80402B10(*(void**)(self + 0x34 + sel[n] * 4), 8, sFsaMenuZero, 0, lbl_80543614);
            fn_80402B10(*(void**)(self + 0x44 + sel[n] * 4), 8, sFsaMenuZero, 0, lbl_80543614);
            s32 c = *(s16*)(self + 0x9c);
            if (c > 8) {
                c = 8;
            }
            f32 rate = (f32)(c * c);
            rate *= lbl_80543628;
            switch (sel[n]) {
            case 0: {
                f32 fade = sFsaMenuOne - rate;
                adventureTag = sAdventurePaneTags;
                for (i = 0; i < 17; i++, adventureTag++) {
                    (*(J2DScreen**)(self + 4))->search(*adventureTag)->setAlpha((u8)(fade * (f32)self[0xdb + i]));
                }
                break;
            }
            case 1: {
                f32 fade = sFsaMenuOne - rate;
                battleTag = sBattlePaneTags;
                for (i = 0; i < 20; i++, battleTag++) {
                    (*(J2DScreen**)(self + 4))->search(*battleTag)->setAlpha((u8)(fade * (f32)self[0xec + i]));
                }
                break;
            }
            }
        }
    }
    if (*(s16*)(self + 0x9c) > 0) {
        PaneState_SlideY(*(void**)(self + 0x34 + self[0x9e] * 4), 0x14, sFsaMenuZero, 0, lbl_80543620 - *(f32*)(self + 0x6c + self[0x9e] * 4));
        PaneState_SlideY(*(void**)(self + 0x44 + self[0x9e] * 4), 0x14, sFsaMenuZero, 0, lbl_80543620 - *(f32*)(self + 0x6c + self[0x9e] * 4));
    }
    if (*(s16*)(self + 0x9c) > 0) {
        PaneState_SlideY(*(void**)(self + 0x30), 0xf, sFsaMenuZero, 0, lbl_8054361C);
        s32 c = *(s16*)(self + 0x9c);
        if (c > 15) {
            c = 15;
        }
        f32 fade = sFsaMenuOne - (f32)(c * c) / lbl_80543624;
        modeTag = sModePaneTags;
        for (i = 0; i < 6; i++, modeTag++) {
            (*(J2DScreen**)(self + 4))->search(*modeTag)->setAlpha((u8)(fade * (f32)self[0xd5 + i]));
        }
    }
    if (*(s16*)(self + 0x9c) > 0) {
        ok1 = fn_80402B10(*(void**)(self + 0x14), 0x14, lbl_80543614, 0, sFsaMenuZero);
        s32 n;
        u8* p = self + 4;
        for (n = 1; n < 7; n++, p += 4) {
            fn_80402B10(*(void**)(p + 0x14), 0x14, lbl_80543614, 0, sFsaMenuZero);
        }
        s32 c = *(s16*)(self + 0x9c);
        if (c > 20) {
            c = 20;
        }
        f32 fade = (f32)(c * c) / lbl_80543618;
        windowTag = sWindowPaneTags;
        for (j = 0; j < 50; j++, windowTag++) {
            if (j == 0) {
                (*(J2DScreen**)(self + 8))->search(*windowTag)->setAlpha((u8)(fade * (f32)self[0xa3 + j]));
            } else {
                (*(J2DScreen**)(self + 4))->search(*windowTag)->setAlpha((u8)(fade * (f32)self[0xa3 + j]));
            }
        }
    }
    for (i = 0; i < 2; i++) {
        if (*(s16*)(self + 0x9c) > i * 5) {
            ok2 = PaneState_SlideY(*(void**)(self + 0x50 + i * 4), 0x14, lbl_8054361C, 0, sFsaMenuZero);
            s32 c = *(s16*)(self + 0x9c) - i * 5;
            if (c > 20) {
                c = 20;
            }
            f32 fade = (f32)(c * c) / lbl_80543618;
            if (i == 0) {
                rowTag = sStartPaneTags;
                for (k = 0; k < 5; k++, rowTag++) {
                    obj = *(void**)(self + 4);
                    obj = ((J2DScreen*)obj)->search(*rowTag);
                    ((J2DPane*)obj)->setAlpha((u8)(fade * (f32)self[0x110 + k]));
                }
            } else {
                rowTag = sBackPaneTags;
                for (k = 0; k < 5; k++, rowTag++) {
                    obj = *(void**)(self + 4);
                    obj = ((J2DScreen*)obj)->search(*rowTag);
                    ((J2DPane*)obj)->setAlpha((u8)(fade * (f32)self[0x115 + k]));
                }
            }
        }
    }
    if (ok1 && ok2) {
        *(u8*)(*(u8**)(*(u8**)(self + 0x34 + sel[0] * 4) + 4) + 0xb0) = 0;
        *(u8*)(*(u8**)(*(u8**)(self + 0x44 + sel[0] * 4) + 4) + 0xb0) = 0;
        *(u8*)(*(u8**)(*(u8**)(self + 0x30) + 4) + 0xb0) = 0;
        *(u8*)(*(u8**)(*(u8**)(self + 0x58) + 4) + 0xb0) = 1;
        *(s32*)(self + 0x80) = 0;
        *(s32*)(self + 0x88) = 0;
        *(s32*)(self + 0x8c) = 0;
        self[0xa0] = 1;
        *(s32*)(self + 0x84) = 3;
    }
}
#pragma opt_lifetimes reset
extern "C" void FormatMessageAndMeasure(char* a, char* b, s32 c, s32 d, s32 e);
extern "C" char* lbl_8047788C[];
extern "C" char* lbl_80477880[];

struct FsaMenuPane {
    /* 0x0 */ u32 m0;
    /* 0x4 */ J2DPane* pane;
};

struct FsaMenuPanes {
    /* 0x00 */ u8 m0[0x44];
    /* 0x44 */ FsaMenuPane* cursor[2];
    /* 0x4c */ u8 m4c[0x52];
    /* 0x9e */ u8 selected;
};

typedef void* (*FsaFindPaneFn)(void*, u32, u32, u32);
extern "C" void fn_803DEC44(u8* self)
{
    f32 k;
    f32 k2;
    if (*(s32*)(self + 0x88) != 0) {
        *(s32*)(self + 0x88) += 1;
        if (*(s32*)(self + 0x88) > 10) {
            *(s32*)(self + 0x88) = 0;
        }
    }
    if ((u32)Pad_IsTriggered(gPadState, 0x1100, 1) != 0) {
        if (self[0x9e] == 3) {
            self[0x9f] = self[0x9e];
            *(s32*)(self + 0x68) = 5;
        } else {
            *(s16*)(self + 0x9c) = 0;
            for (s32 i = 0; i < 2; i++) {
                k = *(volatile f32*)&sFsaMenuZero;
                PaneState_MoveFromCenter(*(void**)(self + 0x34 + i * 4), k, k);
                *(s16*)(*(u8**)(self + 0x34 + i * 4) + 0x20) = 0;
                *(s16*)(*(u8**)(self + 0x34 + i * 4) + 0x22) = 0;
                k = *(volatile f32*)&sFsaMenuZero;
                PaneState_MoveFromCenter(*(void**)(self + 0x44 + i * 4), k, k);
                *(s16*)(*(u8**)(self + 0x44 + i * 4) + 0x20) = 0;
                *(s16*)(*(u8**)(self + 0x44 + i * 4) + 0x22) = 0;
            }
            k = *(volatile f32*)&sFsaMenuZero;
            PaneState_MoveFromCenter(*(void**)(self + 0x30), k, k);
            *(s16*)(*(u8**)(self + 0x30) + 0x22) = 0;
            *(u8*)(*(u8**)(*(u8**)(self + 0x40) + 4) + 0xb0) = 0;
            for (s32 i = 0; i < 7; i++) {
                k = *(volatile f32*)&lbl_80543614;
                k2 = *(volatile f32*)&sFsaMenuZero;
                *(u8*)(*(u8**)(*(u8**)(self + 0x14 + i * 4) + 4) + 0xb0) = 1;
                PaneState_MoveFromCenter(*(void**)(self + 0x14 + i * 4), k, k2);
                *(s16*)(*(u8**)(self + 0x14 + i * 4) + 0x20) = 0;
            }
            for (s32 i = 0; i < 2; i++) {
                *(u8*)(*(u8**)(*(u8**)(self + 0x50 + i * 4) + 4) + 0xb0) = 1;
                k = *(volatile f32*)&sFsaMenuZero;
                PaneState_MoveFromCenter(*(void**)(self + 0x50 + i * 4), k, lbl_8054361C);
                *(s16*)(*(u8**)(self + 0x50 + i * 4) + 0x22) = 0;
            }
            switch (self[0x9e]) {
            case 0:
                (*(J2DScreen**)(self + 4))->search(0x576762636f3031ULL)->hide();
                (*(J2DScreen**)(self + 4))->search(0x576e6f703031ULL)->hide();
                (*(J2DScreen**)(self + 4))->search(0x576e6f703032ULL)->show();
                (*(J2DScreen**)(self + 4))->search(0x576762636f3032ULL)->show();
                break;
            case 1:
                (*(J2DScreen**)(self + 4))->search(0x576762636f3031ULL)->show();
                (*(J2DScreen**)(self + 4))->search(0x576e6f703031ULL)->show();
                (*(J2DScreen**)(self + 4))->search(0x576e6f703032ULL)->hide();
                (*(J2DScreen**)(self + 4))->search(0x576762636f3032ULL)->hide();
                break;
            default:
                (*(J2DScreen**)(self + 4))->search(0x576762636f3031ULL)->show();
                (*(J2DScreen**)(self + 4))->search(0x576e6f703031ULL)->show();
                (*(J2DScreen**)(self + 4))->search(0x576e6f703032ULL)->hide();
                (*(J2DScreen**)(self + 4))->search(0x576762636f3032ULL)->hide();
                break;
            }
            FormatMessageAndMeasure(((J2DTextBox*)(*(J2DScreen**)(self + 4))->search(0x546e6f703031ULL))->getStringPtr(), lbl_8047788C[self[0x9e]], 0, 0, 0);
            FormatMessageAndMeasure(((J2DTextBox*)(*(J2DScreen**)(self + 4))->search(0x546e6f703032ULL))->getStringPtr(), lbl_8047788C[self[0x9e]], 0, 0, 0);
            FormatMessageAndMeasure(((J2DTextBox*)(*(J2DScreen**)(self + 4))->search(0x546578703031ULL))->getStringPtr(), lbl_80477880[self[0x9e]], 0, 0, 0);
            FsaMenuPanes* panes = (FsaMenuPanes*)self;
            panes->cursor[panes->selected]->pane->hide();
            *(s32*)(self + 0x84) = 2;
            self[0x9f] = self[0x9e];
            *(s32*)(self + 0x90) = 1;
        }
        PlayMenuSound(gSoundMgr, 0xb, -1);
    } else if ((u32)Pad_IsTriggered(gPadState, 0x200, 1) != 0) {
        *(s32*)(self + 0x68) = 1;
        PlayMenuSound(gSoundMgr, 0xc, -1);
    } else if ((u32)Pad_IsRepeated(gPadState, 4, 1) != 0) {
        self[0x9f] = self[0x9e];
        if (self[0x9e] < 3) {
            self[0x9e] = self[0x9e] + 1;
            if (self[0x9e] == 2) {
                self[0x9e] = 3;
            }
        } else {
            self[0x9e] = 0;
        }
        *(s32*)(self + 0x88) = 1;
        if (self[0x9e] == 3) {
            *(s32*)(self + 0x8c) = 0x1e;
        } else {
            *(s32*)(self + 0x8c) = 0x3c;
        }
        *(s32*)(self + 0x90) = 1;
        PlayMenuSound(gSoundMgr, 0x26, -1);
    } else if ((u32)Pad_IsRepeated(gPadState, 8, 1) != 0) {
        self[0x9f] = self[0x9e];
        if (self[0x9e] != 0) {
            self[0x9e] = self[0x9e] - 1;
            if (self[0x9e] == 2) {
                self[0x9e] = 1;
            }
        } else {
            self[0x9e] = 3;
        }
        *(s32*)(self + 0x88) = 1;
        if (self[0x9e] == 3) {
            *(s32*)(self + 0x8c) = 0x1e;
        } else {
            *(s32*)(self + 0x8c) = 0x3c;
        }
        *(s32*)(self + 0x90) = 1;
        PlayMenuSound(gSoundMgr, 0x26, -1);
    }
    *(s32*)(self + 0x8c) = *(s32*)(self + 0x8c) + 1;
    if (self[0x9e] == 3) {
        if (*(s32*)(self + 0x8c) >= 0x3c) {
            *(s32*)(self + 0x8c) = 0;
        }
    } else if (*(s32*)(self + 0x8c) >= 0x78) {
        *(s32*)(self + 0x8c) = 0;
    }
}

// Opening state (0) of the menu: slides the panels in and fades the pane groups up from
// alpha 0 to their stored alphas on a quadratic curve; once every slide has finished it
// switches to state 1.
extern "C" void FsaMenu_UpdateOpening(u8* self) {
    u64* paneTags = lbl_804774C8;
    s32 delay;
    u8* panel = self;
    u8 panelsDone = 0;
    u8 headerDone = 0;
    u8 footerDone = 0;
    s32 i;
    s32 t;
    f32 fade;

    *(s16*)(self + 0x9c) += 1;  // frame counter
    for (i = 0, delay = 0; i < 2; i++, delay += 3, panel += 4) {
        if (*(s16*)(self + 0x9c) > delay) {
            panelsDone = fn_80402B10(*(void**)(panel + 0x34), 0x14, lbl_80543614, 0, sFsaMenuZero);
            fn_80402B10(*(void**)(panel + 0x44), 0x14, lbl_80543614, 0, sFsaMenuZero);
            t = *(s16*)(self + 0x9c) - delay;
            if (t > 20) {
                t = 20;
            }
            fade = (f32)(t * t) / lbl_80543618;
            switch (i) {
            case 0: {
                s32 j0;
                u64* tag0 = paneTags + 56;
                for (j0 = 0; j0 < 17; j0++, tag0++) {
                    J2DPane* pane = ((J2DScreen*)*(void**)(self + 0x4))->search(*tag0);
                    pane->setAlpha((u8)(fade * (f32)self[0xdb + j0]));
                }
                break;
            }
            case 1: {
                u64* tag1 = paneTags + 73;
                s32 j1;
                for (j1 = 0; j1 < 20; j1++, tag1++) {
                    J2DPane* pane = ((J2DScreen*)*(void**)(self + 0x4))->search(*tag1);
                    pane->setAlpha((u8)(fade * (f32)self[0xec + j1]));
                }
                break;
            }
            }
        }
    }
    if (*(s16*)(self + 0x9c) > 15) {
        u64* tag2;
        s32 j2;
        headerDone = PaneState_SlideY(*(void**)(self + 0x30), 0xf, lbl_8054361C, 0, sFsaMenuZero);
        t = *(s16*)(self + 0x9c) - 15;
        if (t > 15) {
            t = 15;
        }
        fade = (f32)(t * t) / lbl_80543624;
        tag2 = paneTags + 50;
        for (j2 = 0; j2 < 6; j2++, tag2++) {
            J2DPane* pane = ((J2DScreen*)*(void**)(self + 0x4))->search(*tag2);
            pane->setAlpha((u8)(fade * (f32)self[0xd5 + j2]));
        }
    }
    if (*(s16*)(self + 0x9c) > 20) {
        footerDone = PaneState_SlideY(*(void**)(self + 0x5c), 0x19, lbl_8054362C, 0, sFsaMenuZero);
        t = *(s16*)(self + 0x9c) - 20;
        if (t > 25) {
            t = 25;
        }
        fn_80440E0C(lbl_8053AED8, (f32)(t * t) / lbl_80543630);
    }
    if (panelsDone && headerDone && footerDone) {
        *(s32*)(self + 0x8c) = 0;
        *(s32*)(self + 0x84) = 1;  // next state
        *(s32*)(self + 0x90) = 1;
    }
}
extern void* gGraphicsMgr;
extern void* lbl_8053AED8;
struct FsaMenu {
    void fn_803DD19C();
    void fn_803DD1A0();
    void FsaMenu_AnimateFooterCursor();
    void fn_803DD3DC();
    void fn_803DD3E0();
    void fn_803DD760();
    void fn_803DD764();
    void fn_803DD8E8();
    void fn_803DD93C();
    void fn_803DD970();
    void fn_803DE05C();
    void fn_803DE58C();
    void fn_803DEC44();
    void FsaMenu_UpdateOpening();
};
typedef void (FsaMenu::*FsaMenuStateFn)();

// Update handlers, indexed by the state at +0x84.
FsaMenuStateFn lbl_804B0568[8] = {
    &FsaMenu::FsaMenu_UpdateOpening,
    &FsaMenu::fn_803DEC44,
    &FsaMenu::fn_803DE58C,
    &FsaMenu::fn_803DE05C,
    &FsaMenu::fn_803DD970,
    &FsaMenu::fn_803DD93C,
    &FsaMenu::fn_803DD8E8,
    &FsaMenu::fn_803DD764,
};

// Draw handlers, indexed by the same state.
FsaMenuStateFn lbl_804B0628[8] = {
    &FsaMenu::fn_803DD760,
    &FsaMenu::fn_803DD3E0,
    &FsaMenu::fn_803DD3DC,
    &FsaMenu::FsaMenu_AnimateFooterCursor,
    &FsaMenu::fn_803DD1A0,
    &FsaMenu::fn_803DD19C,
    &FsaMenu::fn_803DD19C,
    &FsaMenu::fn_803DD19C,
};
extern "C" void Graphics_SetOrthoPort(void*);
extern "C" void fn_80427D2C(void*, s32, s32, s32, s32);
extern "C" void fn_80440EE8(void*);
extern const float lbl_80543634;
extern const float lbl_80543638;

class SeqVoice {
public:
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0C();
    virtual BOOL isPlaying();
    virtual void fadeOut(f32);
};

extern "C" void Sound_StartBgm(void*, u32, s32, s32);
extern "C" void Sound_SetMenuBgmLayer(void*, u32, s32);
void fn_803DCCA4(u8*);
extern "C" int fn_80427DB4(SeqVoice*, u8);
extern "C" void fn_80427D94(SeqVoice*);
extern "C" int fn_80427D60(SeqVoice*);
extern "C" bool fn_804286A0(void);
extern "C" u8 fn_802B1DCC(void*);
extern "C" void fn_803DF624(u8* self) {
    (((FsaMenu*)gFsaModeMenu)->*(lbl_804B0628[*(s32*)(self + 0x84)]))();
    Graphics_SetOrthoPort(gGraphicsMgr);
    ((J2DScreen*)*(void**)(self + 0x8))->draw(sFsaMenuZero, sFsaMenuZero, *(J2DGrafContext**)((u8*)gGraphicsMgr + 0x10));
    if (self[0xa0] == 2) {
        fn_80427D2C(*(void**)(self + 0x64), 0x32, 0x9f, -0x164, -0x11b);
    }
    Graphics_SetOrthoPort(gGraphicsMgr);
    ((J2DScreen*)*(void**)(self + 0x4))->draw(sFsaMenuZero, sFsaMenuZero, *(J2DGrafContext**)((u8*)gGraphicsMgr + 0x10));
    fn_80440EE8(lbl_8053AED8);
    if (*(s32*)(self + 0x84) == 5) {
        FsaVirtObj* obj = *(FsaVirtObj**)(self + 0x10);
        obj->set9((s32)*(f32*)(self + 0x7c));
        obj = *(FsaVirtObj**)(self + 0x10);
        obj->set59(0, 0, 0, sFsaMenuZero, sFsaMenuZero, lbl_80543634, lbl_80543638);
    } else if (*(s32*)(self + 0x84) == 6) {
        FsaVirtObj* obj = *(FsaVirtObj**)(self + 0x10);
        obj->set59(0, 0, 0, sFsaMenuZero, sFsaMenuZero, lbl_80543634, lbl_80543638);
    } else if (*(s32*)(self + 0x84) == 7) {
        FsaVirtObj* obj = *(FsaVirtObj**)(self + 0x10);
        obj->set9((s32)*(f32*)(self + 0x7c));
        obj = *(FsaVirtObj**)(self + 0x10);
        obj->set59(0, 0, 0, sFsaMenuZero, sFsaMenuZero, lbl_80543634, lbl_80543638);
    }
    if (*(s32*)(self + 0x94) != 0) {
        u8* base = gGameSharedState;
        if (*(s32*)(base + SHARED_STATE_OFFSET(0x1a0)) > 0) {
            *(s32*)(base + SHARED_STATE_OFFSET(0x1a0)) -= 1;
        } else {
            *(s32*)(base + SHARED_STATE_OFFSET(0x1a0)) = 0;
        }
        *(s32*)(self + 0x94) = *(s32*)(base + SHARED_STATE_OFFSET(0x1a0));
    }
}

extern "C" void fn_803DF810(u8* self) {
    if (*(s32*)(self + 0x94) == 0 && *(s32*)(self + 0x84) != 7) {
        Sound_StartBgm((void*)gSoundMgr, 0x100001a, 0, 0);
        Sound_SetMenuBgmLayer((void*)gSoundMgr, 0x100001a, 0);
        gGameSharedState[SHARED_FLAG_OFFSET(0x248)] = 0;
    }
    (((FsaMenu*)gFsaModeMenu)->*(lbl_804B0568[*(s32*)(self + 0x84)]))();
    fn_803DCCA4(self);
    if (self[0xa0] == 1) {
        if (fn_80427DB4(*(SeqVoice**)(self + 0x64), self[0x9e]) != 0) {
            self[0xa1] = 0;
            self[0xa0] = 2;
        } else {
            fn_80427D94(*(SeqVoice**)(self + 0x64));
        }
    } else if (self[0xa0] == 2) {
        int r = fn_80427D60(*(SeqVoice**)(self + 0x64));
        if (fn_804286A0() && self[0xa1] == 0) {
            SeqVoice* v = *(SeqVoice**)(self + 0x64);
            (*(void (**)(SeqVoice*, f32))((u8*)v + 0x14))(v, sFsaMenuZero);
            self[0xa1] = 1;
        }
        if (*(s32*)(self + 0x68) != 2 || fn_802B1DCC(lbl_8053ACA8)) {
            fn_80427D94(*(SeqVoice**)(self + 0x64));
            self[0xa0] = 0;
        } else {
            SeqVoice* v = *(SeqVoice**)(self + 0x64);
            if ((*(u32 (**)(SeqVoice*))((u8*)v + 0x10))(v) == 0 || r == 0) {
                fn_80427D94(*(SeqVoice**)(self + 0x64));
                if (fn_80427DB4(*(SeqVoice**)(self + 0x64), self[0x9e]) != 0) {
                    self[0xa1] = 0;
                } else {
                    fn_80427D94(*(SeqVoice**)(self + 0x64));
                    self[0xa0] = 1;
                }
            }
        }
    } else if (self[0xa0] == 3) {
        fn_80427D94(*(SeqVoice**)(self + 0x64));
        self[0xa0] = 0;
    }
}

#pragma opt_propagation off
extern "C" void FsaModeMenu_ResetChoices(u8* self) {
    // Position the choices and prompt offscreen and clear the previous selection graphics.
    u8* choice;
    s32 i;

    ((FsaModeMenuContext*)self)->cursorMoveFrame = 0;
    ((FsaModeMenuContext*)self)->cursorBlinkFrame = 0;
    ((FsaModeMenuContext*)self)->unk_0x90 = 0;
    ((FsaModeMenuContext*)self)->paneTransitionFrame = 0;
    ((FsaModeMenuContext*)self)->transitionProgress = sFsaMenuZero;
    ((FsaModeMenuContext*)self)->unk_0x78 = sFsaMenuZero;
    ((FsaModeMenuContext*)self)->unk_0x9a = 0;
    ((FsaModeMenuContext*)self)->unk_0x98 = 60;
    ((FsaModeMenuContext*)self)->unk_0xa1 = 0;
    for (i = 0, choice = self; i < 2; i++, choice += 4) {
        ((FsaModeMenuContext*)choice)->choicePanes[0]->pane->show();
        PaneState_MoveFromCenter(((FsaModeMenuContext*)choice)->choicePanes[0], lbl_80543614, sFsaMenuZero);
        ((FsaModeMenuContext*)choice)->choicePanes[0]->field20 = 0;
        ((FsaModeMenuContext*)choice)->choiceOverlayPanes[0]->pane->show();
        PaneState_MoveFromCenter(((FsaModeMenuContext*)choice)->choiceOverlayPanes[0], lbl_80543614, sFsaMenuZero);
        ((FsaModeMenuContext*)choice)->choiceOverlayPanes[0]->field20 = 0;
    }
    ((FsaModeMenuContext*)self)->promptPane->pane->show();
    PaneState_MoveFromCenter(((FsaModeMenuContext*)self)->promptPane, sFsaMenuZero, lbl_8054361C);
    ((FsaModeMenuContext*)self)->promptPane->field22 = 0;
    PaneState_MoveFromCenter(((FsaModeMenuContext*)self)->pane5c, sFsaMenuZero, lbl_8054362C);
    ((FsaModeMenuContext*)self)->pane5c->field22 = 0;
    ((FsaModeMenuContext*)self)->pane40->pane->hide();
    ((FsaModeMenuContext*)self)->backdropPanes[0]->pane->hide();
    ((FsaModeMenuContext*)self)->backdropPanes[1]->pane->hide();
    ((FsaModeMenuContext*)self)->backdropPanes[2]->pane->hide();
    ((FsaModeMenuContext*)self)->backdropPanes[3]->pane->hide();
    ((FsaModeMenuContext*)self)->backdropPanes[4]->pane->hide();
    ((FsaModeMenuContext*)self)->backdropPanes[5]->pane->hide();
    ((FsaModeMenuContext*)self)->backdropPanes[6]->pane->hide();
    ((FsaModeMenuContext*)self)->footerPanes[0]->pane->hide();
    ((FsaModeMenuContext*)self)->footerPanes[1]->pane->hide();
    ((FsaModeMenuContext*)self)->cursorPane->pane->hide();
    ((FsaModeMenuContext*)self)->screen->search(FSA_MODE_MENU_PIM_01)->setAlpha(0);
    ((FsaModeMenuContext*)self)->screen->search(FSA_MODE_MENU_PIM_02)->setAlpha(0);
    ((FsaModeMenuContext*)self)->screen->search(FSA_MODE_MENU_PIM_11)->setAlpha(0);
    ((FsaModeMenuContext*)self)->screen->search(FSA_MODE_MENU_PIM_12)->setAlpha(0);
    ((FsaModeMenuContext*)self)->transitionState = 0;
    ((FsaModeMenuContext*)self)->nextScreen = 2;
}
#pragma opt_propagation reset
extern "C" u8 __vt_FsaModeMenu[];
extern "C" void getTotalFreeSize__7JKRHeapFv(void*);
extern "C" char lbl_804AF86C[];
extern "C" void PaneState_Init(void*, void*);
struct FsaPaneKeys {
    u64 keys[50];
};
static inline void fn_803DFF40_child(u8* self, s32 off, s32 scrOff, u64 key) {
    void* obj = operator new(0x2c);
    if (obj != 0) {
        *(void**)obj = lbl_804AF86C;
    }
    *(void**)(self + off) = obj;
    PaneState_Init(*(void**)(self + off), (*(J2DScreen**)(self + scrOff))->search(key));
}
static inline void fn_803DFF40_windowAlphas(u8* self, u64* tags) {
    s32 i;
    for (i = 0; i < 50; i++) {
        if (i == 0) {
            self[0xa3 + i] = (*(J2DScreen**)(self + 0x8))->search(tags[i])->getAlpha();
        } else {
            self[0xa3 + i] = (*(J2DScreen**)(self + 0x4))->search(tags[i])->getAlpha();
        }
    }
}
extern "C" void __dl__FPv(void*);
// Mode-select menu destructor: stops its voice if one is playing, deletes its two helpers (+0x60,
// +0x64), its two screens, its pane states and its picture, resets the shared object at
// gGameSharedState + SHARED_STATE_OFFSET(0x2c) and clears gFsaModeMenu.
extern "C" void* FsaModeMenu_Destroy(u8* menu, s16 freeFlag) {
    void* obj;
    s32 i;

    if (menu != 0) {
        *(void**)menu = __vt_FsaModeMenu;
        getTotalFreeSize__7JKRHeapFv(*(void**)(gGameSharedState + 8)); // left over from a debug report
        if (menu[0xa0] == 2) { // voice playing
            fn_80427D94(*(SeqVoice**)(menu + 0x64));
            menu[0xa0] = 0;
        }
        obj = *(void**)(menu + 0x60);
        if (obj != 0) {
            ((FsaDisposable*)obj)->del(1);
        }
        *(void**)(menu + 0x60) = 0;
        obj = *(void**)(menu + 0x64); // the voice
        if (obj != 0) {
            ((FsaDisposable*)obj)->del(1);
        }
        *(void**)(menu + 0x64) = 0;
        obj = *(void**)(menu + 0x4); // screens
        if (obj != 0) {
            ((FsaDisposable*)obj)->del(1);
        }
        *(void**)(menu + 0x4) = 0;
        obj = *(void**)(menu + 0x8);
        if (obj != 0) {
            ((FsaDisposable*)obj)->del(1);
        }
        *(void**)(menu + 0x8) = 0;
        for (int pane = 0; pane < 7; pane++) { // backdrop panes
            obj = *(void**)(menu + 0x14 + pane * 4);
            if (obj != 0) {
                ((FsaDisposable*)obj)->del(1);
            }
            *(void**)(menu + 0x14 + pane * 4) = 0;
        }
        obj = *(void**)(menu + 0x30); // prompt pane
        if (obj != 0) {
            ((FsaDisposable*)obj)->del(1);
        }
        *(void**)(menu + 0x30) = 0;
        for (int pane = 0; pane < 2; pane++) { // choice panes
            obj = *(void**)(menu + 0x34 + pane * 4);
            if (obj != 0) {
                ((FsaDisposable*)obj)->del(1);
            }
            *(void**)(menu + 0x34 + pane * 4) = 0;
        }
        obj = *(void**)(menu + 0x40);
        if (obj != 0) {
            ((FsaDisposable*)obj)->del(1);
        }
        *(void**)(menu + 0x40) = 0;
        for (int pane = 0; pane < 2; pane++) { // choice overlay panes
            obj = *(void**)(menu + 0x44 + pane * 4);
            if (obj != 0) {
                ((FsaDisposable*)obj)->del(1);
            }
            *(void**)(menu + 0x44 + pane * 4) = 0;
        }
        for (int pane = 0; pane < 2; pane++) { // footer panes
            obj = *(void**)(menu + 0x50 + pane * 4);
            if (obj != 0) {
                ((FsaDisposable*)obj)->del(1);
            }
            *(void**)(menu + 0x50 + pane * 4) = 0;
        }
        obj = *(void**)(menu + 0x58); // cursor pane
        if (obj != 0) {
            ((FsaDisposable*)obj)->del(1);
        }
        *(void**)(menu + 0x58) = 0;
        obj = *(void**)(menu + 0x10); // picture
        if (obj != 0) {
            ((FsaDisposable*)obj)->del(1);
        }
        *(void**)(menu + 0x10) = 0;
        obj = *(void**)(gGameSharedState + SHARED_STATE_OFFSET(0x2c));
        ((FsaDisposable*)obj)->v3();
        gFsaModeMenu = 0;
        if (freeFlag > 0) {
            __dl__FPv(menu);
        }
    }
    return menu;
}

extern "C" void fn_80158B3C(void*);
extern "C" void SpriteMgr_Reset(void*);
extern "C" void SpriteMgr_LoadSch(void*, void*, s32, s32, s32, s32);
extern "C" void SpriteMgr_LoadScl(void*, void*, s32, s32, s32, s32, s32);
extern "C" void fn_803A7898(void*);
extern "C" void* fn_80428030(void*);
extern "C" void* GetSharedArchiveResource(u32, const char*);
extern "C" void fn_80440D78(void*, void*);
extern "C" void fn_80440CE4(void*, void*);
extern "C" char* strcpy(char*, const char*);
extern "C" u8* gMsgMgr;
extern "C" const char lbl_8054363C[4];
extern "C" void* fn_803DFF40(u8* self) {
    void* tmp;
    f32 a;
    f32 b;
    s32 i;
    const u64* p;
    *(void**)self = __vt_FsaModeMenu;
    getTotalFreeSize__7JKRHeapFv(*(void**)(gGameSharedState + 8));
    fn_80158B3C(*(void**)((u8*)gGraphicsMgr + 0x2c));
    if (gGameSharedState[SHARED_FLAG_OFFSET(0x242)] == 0) {
        gGameSharedState[SHARED_FLAG_OFFSET(0x242)] = 1;
        SpriteMgr_Reset(*(void**)((u8*)gGraphicsMgr + 0x20));
        void* res = (*(JKRArchive**)((u8*)gGameContext + GAME_UI_ARCHIVE))->getResource(0x53434820, "gb_ch_obj_base_sch.szs");
        SpriteMgr_LoadSch(*(void**)((u8*)gGraphicsMgr + 0x20), res, 0, 0, 0, 0);
        res = (*(JKRArchive**)((u8*)gGameContext + GAME_UI_ARCHIVE))->getResource(0x53434820, "gb_ch_obj_tr_schE.szs");
        SpriteMgr_LoadSch(*(void**)((u8*)gGraphicsMgr + 0x20), res, 0, 0, 0x7000, 0);
        res = (*(JKRArchive**)((u8*)gGameContext + GAME_UI_ARCHIVE))->getResource(0x53434c20, "cu_cl_obj_base_scl.szs");
        SpriteMgr_LoadScl(*(void**)((u8*)gGraphicsMgr + 0x20), res, 0, 0, 0, 0, 0);
        res = (*(JKRArchive**)((u8*)gGameContext + GAME_UI_ARCHIVE))->getResource(0x53434820, "player_sch.szs");
        SpriteMgr_LoadSch(*(void**)((u8*)gGraphicsMgr + 0x20), res, 0, 2, 0x4000, 0);
        res = (*(JKRArchive**)((u8*)gGameContext + GAME_UI_ARCHIVE))->getResource(0x53434c20, "cu_cl_obj_base_scl.szs");
        SpriteMgr_LoadScl(*(void**)((u8*)gGraphicsMgr + 0x20), res, 0, 2, 0, 0, 0);
        res = (*(JKRArchive**)((u8*)gGameContext + GAME_UI_ARCHIVE))->getResource(0x53434820, "gals_sch.szs");
        SpriteMgr_LoadSch(*(void**)((u8*)gGraphicsMgr + 0x20), res, 0, 3, 0, 0);
        res = (*(JKRArchive**)((u8*)gGameContext + GAME_UI_ARCHIVE))->getResource(0x53434c20, "cu_cl_obj_base_scl.szs");
        SpriteMgr_LoadScl(*(void**)((u8*)gGraphicsMgr + 0x20), res, 0, 3, 0, 0, 0);
        *(u8*)(*(u8**)((u8*)gGraphicsMgr + 0x20) + 0x2364) = 1;
    }
    {
        void* q = operator new(0x84);
        if (q != 0) {
            fn_803A7898(q);
        }
        *(void**)(self + 0x60) = q;
    }
    {
        void* q = operator new(0x1c);
        if (q != 0) {
            fn_80428030(q);
        }
        *(void**)(self + 0x64) = q;
    }
    *(J2DScreen**)(self + 0x4) = new J2DScreen();
    u8* tbl = gGameSharedState;
    (*(J2DScreen**)(self + 0x4))->setPriority("gamemode.blo", 0x1100000, *(JKRArchive**)(tbl + SHARED_STATE_OFFSET(0x2c)));
    *(J2DScreen**)(self + 0x8) = new J2DScreen();
    (*(J2DScreen**)(self + 0x8))->setPriority("gamemode_movie.blo", 0x1100000, *(JKRArchive**)(tbl + SHARED_STATE_OFFSET(0x2c)));
    fn_803DFF40_child(self, 0x14, 0x8, 0x506d6f763031ULL);
    fn_803DFF40_child(self, 0x18, 0x4, 0x4e646174613038ULL);
    fn_803DFF40_child(self, 0x1c, 0x4, 0x576762636f3031ULL);
    fn_803DFF40_child(self, 0x20, 0x4, 0x576e6f703031ULL);
    fn_803DFF40_child(self, 0x24, 0x4, 0x50657870623039ULL);
    fn_803DFF40_child(self, 0x28, 0x4, 0x576e6f703032ULL);
    fn_803DFF40_child(self, 0x2c, 0x4, 0x576762636f3032ULL);
    fn_803DFF40_child(self, 0x30, 0x4, 0x4e646174613035ULL);
    fn_803DFF40_child(self, 0x34, 0x4, 0x4e646174613032ULL);
    fn_803DFF40_child(self, 0x38, 0x4, 0x4e646174613033ULL);
    fn_803DFF40_child(self, 0x40, 0x4, 0x50736375726f3032ULL);
    fn_803DFF40_child(self, 0x44, 0x4, 0x5073637572683035ULL);
    b = sFsaMenuOne + (*(J2DScreen**)(self + 0x4))->search(0x5073637572733035ULL)->getBounds()->i.y;
    a = (*(J2DScreen**)(self + 0x4))->search(0x5073637572733035ULL)->getBounds()->i.x;
    (*(J2DScreen**)(self + 0x4))->search(0x5073637572733035ULL)->move(a, b);
    fn_803DFF40_child(self, 0x48, 0x4, 0x5073637572733035ULL);
    fn_803DFF40_child(self, 0x50, 0x4, 0x50737472623034ULL);
    fn_803DFF40_child(self, 0x54, 0x4, 0x50626163623034ULL);
    fn_803DFF40_child(self, 0x58, 0x4, 0x5061636375723032ULL);
    *(void**)(self + 0x5c) = *(void**)((u8*)lbl_8053AED8 + 0x8);
    tmp = GetSharedArchiveResource(0x54494d47, "kk_kettei_01.bti");
    fn_80440D78(lbl_8053AED8, tmp);
    fn_80440CE4(lbl_8053AED8, GetSharedArchiveResource(0x54494d47, "kk_modoru_01.bti"));
    tmp = GetSharedArchiveResource(0x54494d47, "kk_black.bti");
    *(J2DPicture**)(self + 0x10) = new J2DPicture((const ResTIMG*)tmp);
    (*(J2DPicture**)(self + 0x10))->setBlackWhite(JUtility::TColor((u32)0xff), JUtility::TColor((u32)0));
    self[0xa2] = 0x9c;
    { JUTFont* f = *(JUTFont**)(gMsgMgr + MSG_MGR_FONT); ((J2DTextBox*)(*(J2DScreen**)(self + 0x4))->search(0x546167623031ULL))->setFont(f); }
    { JUTFont* f = *(JUTFont**)(gMsgMgr + MSG_MGR_FONT); ((J2DTextBox*)(*(J2DScreen**)(self + 0x4))->search(0x546167623032ULL))->setFont(f); }
    { JUTFont* f = *(JUTFont**)(gMsgMgr + MSG_MGR_FONT); ((J2DTextBox*)(*(J2DScreen**)(self + 0x4))->search(0x546167623033ULL))->setFont(f); }
    { JUTFont* f = *(JUTFont**)(gMsgMgr + MSG_MGR_FONT); ((J2DTextBox*)(*(J2DScreen**)(self + 0x4))->search(0x546167623034ULL))->setFont(f); }
    { JUTFont* f = *(JUTFont**)(gMsgMgr + MSG_MGR_FONT); ((J2DTextBox*)(*(J2DScreen**)(self + 0x4))->search(0x546e6f703031ULL))->setFont(f); }
    { JUTFont* f = *(JUTFont**)(gMsgMgr + MSG_MGR_FONT); ((J2DTextBox*)(*(J2DScreen**)(self + 0x4))->search(0x546e6f703032ULL))->setFont(f); }
    { JUTFont* f = *(JUTFont**)(gMsgMgr + MSG_MGR_FONT); ((J2DTextBox*)(*(J2DScreen**)(self + 0x4))->search(0x546e6f703033ULL))->setFont(f); }
    { JUTFont* f = *(JUTFont**)(gMsgMgr + MSG_MGR_FONT); ((J2DTextBox*)(*(J2DScreen**)(self + 0x4))->search(0x546e6f703034ULL))->setFont(f); }
    { JUTFont* f = *(JUTFont**)(gMsgMgr + MSG_MGR_FONT); ((J2DTextBox*)(*(J2DScreen**)(self + 0x4))->search(0x546e6f703035ULL))->setFont(f); }
    { JUTFont* f = *(JUTFont**)(gMsgMgr + MSG_MGR_FONT); ((J2DTextBox*)(*(J2DScreen**)(self + 0x4))->search(0x546e6f703036ULL))->setFont(f); }
    { JUTFont* f = *(JUTFont**)(gMsgMgr + MSG_MGR_FONT); ((J2DTextBox*)(*(J2DScreen**)(self + 0x4))->search(0x546578703031ULL))->setFont(f); }
    { JUTFont* f = *(JUTFont**)(gMsgMgr + MSG_MGR_FONT); ((J2DTextBox*)(*(J2DScreen**)(self + 0x4))->search(0x546261633031ULL))->setFont(f); }
    { JUTFont* f = *(JUTFont**)(gMsgMgr + MSG_MGR_FONT); ((J2DTextBox*)(*(J2DScreen**)(self + 0x4))->search(0x547374723031ULL))->setFont(f); }
    FormatMessageAndMeasure(((J2DTextBox*)(*(J2DScreen**)(self + 0x4))->search(0x547374723031ULL))->getStringPtr(), (char*)0x118, 0, 0, 0);
    FormatMessageAndMeasure(((J2DTextBox*)(*(J2DScreen**)(self + 0x4))->search(0x546261633031ULL))->getStringPtr(), (char*)0x11b, 0, 0, 0);
    FormatMessageAndMeasure(((J2DTextBox*)(*(J2DScreen**)(self + 0x4))->search(0x546e6f703033ULL))->getStringPtr(), (char*)0x93, 0, 0, 0);
    FormatMessageAndMeasure(((J2DTextBox*)(*(J2DScreen**)(self + 0x4))->search(0x546e6f703034ULL))->getStringPtr(), (char*)0x93, 0, 0, 0);
    FormatMessageAndMeasure(((J2DTextBox*)(*(J2DScreen**)(self + 0x4))->search(0x546e6f703035ULL))->getStringPtr(), (char*)0xf4, 0, 0, 0);
    FormatMessageAndMeasure(((J2DTextBox*)(*(J2DScreen**)(self + 0x4))->search(0x546e6f703036ULL))->getStringPtr(), (char*)0xf4, 0, 0, 0);
    strcpy(((J2DTextBox*)(*(J2DScreen**)(self + 0x4))->search(0x546167623031ULL))->getStringPtr(), lbl_8054363C);
    strcpy(((J2DTextBox*)(*(J2DScreen**)(self + 0x4))->search(0x546167623032ULL))->getStringPtr(), lbl_8054363C);
    strcpy(((J2DTextBox*)(*(J2DScreen**)(self + 0x4))->search(0x546167623033ULL))->getStringPtr(), lbl_8054363C);
    strcpy(((J2DTextBox*)(*(J2DScreen**)(self + 0x4))->search(0x546167623034ULL))->getStringPtr(), lbl_8054363C);
    *(f32*)(self + 0x6c) = (*(J2DScreen**)(self + 0x4))->search(0x506d616462623031ULL)->getBounds()->i.y +
                           ((*(J2DScreen**)(self + 0x4))->search(0x4e646174613032ULL)->getBounds()->i.y +
                            (*(J2DScreen**)(self + 0x4))->search(0x506d616462623037ULL)->getBounds()->i.y);
    *(f32*)(self + 0x70) = (*(J2DScreen**)(self + 0x4))->search(0x506d626162623031ULL)->getBounds()->i.y +
                           ((*(J2DScreen**)(self + 0x4))->search(0x4e646174613033ULL)->getBounds()->i.y +
                            (*(J2DScreen**)(self + 0x4))->search(0x506d626162623037ULL)->getBounds()->i.y);
    self[0x11a] = (*(J2DScreen**)(self + 0x8))->search(0x50696d3031ULL)->getAlpha();
    self[0x11b] = (*(J2DScreen**)(self + 0x8))->search(0x50696d3032ULL)->getAlpha();
    self[0x11c] = (*(J2DScreen**)(self + 0x8))->search(0x50696d3131ULL)->getAlpha();
    self[0x11d] = (*(J2DScreen**)(self + 0x8))->search(0x50696d3132ULL)->getAlpha();
    *(u8*)(*(u8**)(*(u8**)(self + 0x14) + 4) + 0xb0) = 0;
    *(u8*)(*(u8**)(*(u8**)(self + 0x18) + 4) + 0xb0) = 0;
    *(u8*)(*(u8**)(*(u8**)(self + 0x1c) + 4) + 0xb0) = 0;
    *(u8*)(*(u8**)(*(u8**)(self + 0x20) + 4) + 0xb0) = 0;
    *(u8*)(*(u8**)(*(u8**)(self + 0x24) + 4) + 0xb0) = 0;
    *(u8*)(*(u8**)(*(u8**)(self + 0x28) + 4) + 0xb0) = 0;
    *(u8*)(*(u8**)(*(u8**)(self + 0x2c) + 4) + 0xb0) = 0;
    *(u8*)(*(u8**)(*(u8**)(self + 0x50) + 4) + 0xb0) = 0;
    *(u8*)(*(u8**)(*(u8**)(self + 0x54) + 4) + 0xb0) = 0;
    *(u8*)(*(u8**)(*(u8**)(self + 0x58) + 4) + 0xb0) = 0;
    *(s32*)(self + 0x84) = 0;
    self[0x9e] = gGameSharedState[SHARED_FLAG_OFFSET(0x23a)];
    self[0x9f] = self[0x9e];
    *(s32*)(self + 0x80) = 0;
    *(s32*)(self + 0x88) = 0;
    *(f32*)(self + 0x7c) = sFsaMenuZero;
    *(f32*)(self + 0x78) = sFsaMenuZero;
    *(s16*)(self + 0x9a) = 0;
    *(s16*)(self + 0x98) = 0x3c;
    self[0xa0] = 0;
    self[0xa1] = 0;
    p = sWindowPaneTags;
    for (i = 0; i < 50; i++) {
        if (i == 0) {
            self[0xa3 + i] = (*(J2DScreen**)(self + 0x8))->search(p[i])->getAlpha();
        } else {
            self[0xa3 + i] = (*(J2DScreen**)(self + 0x4))->search(p[i])->getAlpha();
        }
    }
    p = sModePaneTags;
    for (i = 0; i < 6; i++) {
        self[0xd5 + i] = (*(J2DScreen**)(self + 0x4))->search(p[i])->getAlpha();
    }
    p = sAdventurePaneTags;
    for (i = 0; i < 17; i++) {
        self[0xdb + i] = (*(J2DScreen**)(self + 0x4))->search(p[i])->getAlpha();
    }
    p = sBattlePaneTags;
    for (i = 0; i < 20; i++) {
        self[0xec + i] = (*(J2DScreen**)(self + 0x4))->search(p[i])->getAlpha();
    }
    p = sStartPaneTags;
    for (i = 0; i < 5; i++) {
        self[0x110 + i] = (*(J2DScreen**)(self + 0x4))->search(p[i])->getAlpha();
    }
    p = sBackPaneTags;
    for (i = 0; i < 5; i++) {
        self[0x115 + i] = (*(J2DScreen**)(self + 0x4))->search(p[i])->getAlpha();
    }
    *(s32*)(self + 0x94) = 1;
    fn_803DAC58(self, self[0x9e], sFsaMenuZero);
    gFsaModeMenu = self;
    return self;
}

#include "JSystem/JAudio/JASFakeMatchFSA.h"
