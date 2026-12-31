#include "Game/PalMenuLayout.h"
#include "types.h"
#include "dolphin/pad.h"
#include "Game/MenuOptionText.h"
#include "JSystem/JUtility/JUTFont.h"
#include "Game/PaneState.h"
#include "JSystem/JGeometry/Box.h"
extern "C" const f32 lbl_80543BE4;
extern "C" const f32 lbl_80543BE8;
extern "C" const f32 lbl_80543BEC;
extern "C" const f32 lbl_80543BDC;
extern "C" const f32 lbl_80543BE0;
extern "C" void rotate__7J2DPaneFff13J2DRotateAxisf(void*,f32,f32,u32,f32);
extern "C" void PaneState_MoveFromCenter(void*,f32,f32);
extern "C" char gGameSharedState[];

struct DtorSlot2 {
	virtual void destroy(s32 freeFlag);
};

static inline void DispatchSlot2(char* slot) {
	DtorSlot2* obj = *(DtorSlot2**)slot;
	if (obj != 0) {
		obj->destroy(1);
	}
	*(void**)slot = 0;
}
extern "C" char lbl_804B16A8[];
extern "C" void __dl__FPv(void* this_);
class J2DGrafContext;
class VtSlots {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2(f32 x, f32 y);
    virtual void s3();
    virtual void s4(f32 width, f32 height);
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual s32 s10();
    virtual void s11();
    virtual void s12();
    virtual void* s13(u64 tag);
};
#include "JSystem/J2D/J2DScreen.h"
#include "JSystem/J2D/J2DPicture.h"

class Unk80434370 {
public:
    unsigned char pad[0x6b];
    unsigned char m_state;
    void state0();
    void state1();
};
typedef void (Unk80434370::*Unk80434370Fn)();
static Unk80434370Fn lbl_804B1690[2] = {
    &Unk80434370::state0,
    &Unk80434370::state1
};

extern "C" char* gGraphicsMgr;
extern "C" const float lbl_80543BC8;
extern "C" const double lbl_80543BD0;
extern "C" void* gMsgMgr;
extern "C" f32 FormatMessageAndMeasure(char*, s32, s32, s32, s32);

extern "C" void* lbl_8053AED8;
extern "C" const float lbl_80543BD8;
extern "C" void Graphics_SetOrthoPort(void*);
extern "C" void fn_80440EE8(void*);
extern "C" u8 PaneState_SlideY(void* obj, s32 type, f32 a, f32 b, s32 c);
extern "C" u32 Pad_IsRepeated(void* pad, s32 mask, s32 a);
extern "C" u32 Pad_IsTriggered(void* pad, s32 mask, s32 a);
extern "C" void* gPadState;
extern "C" void* gSoundMgr;
extern "C" void* gGameContext;
extern "C" u8 gSaveSlots[];
static inline void menuMovePane(PaneState* rec, f32 offset) {
    f32 x=rec->centerX;
    x=x-offset;
    rec->pane->move(x,rec->y);
}
struct MenuOptionRecord {
    u8 field_00[0x7c];
    u8 flag_7C, flag_7D, field_7E, flag_7F;
    u8 field_80[8];
    u8 flag_88, flag_89;
    u8 field_8A[0x3e];
};
extern "C" void PlayMenuSound(void* mgr, u32 p, int v);
extern "C" void OptionMenu_ToggleSelected(char* this_);
extern "C" void OptionMenu_HighlightSelected(char* this_);
extern "C" void fn_80435E20(char* this_);
// Toggle the selected option and refresh its text and centering offset.
extern "C" void OptionMenu_ToggleSelected(char* menuData) {
    MenuOptionText* menu = (MenuOptionText*)menuData;
    f32 textScale;
    textScale = ((J2DTextBox*)menu->screen->search(MENU_OPTION_FIRST_TAG))->mFontSize.x;
    textScale = textScale / (f32)((MenuMessageFontLayout*)gMsgMgr)->font->getCellWidth();
    s16 selectedRow = menu->selectedRow;
    if (selectedRow == 0) {
        if (menu->choices[0] == 1) {
            menu->choices[0] = 0;
            menu->textWidths[0] = FormatMessageAndMeasure(((J2DTextBox*)menu->screen->search(MENU_OPTION_FIRST_TAG))->getStringPtr(), MENU_OPTION_DISABLED, 0, 0, 0);
        } else {
            menu->choices[0] = 1;
            menu->textWidths[0] = FormatMessageAndMeasure(((J2DTextBox*)menu->screen->search(MENU_OPTION_FIRST_TAG))->getStringPtr(), MENU_OPTION_ENABLED, 0, 0, 0);
        }
        menu->textCenterOffset = (menu->screen->search(MENU_OPTION_FIRST_TAG)->getWidth() - menu->textWidths[0] * textScale) / 2.0f;
    } else if (selectedRow == 1) {
        if (menu->hasThirdRow == 0) {
            if (menu->choices[1] == 1) {
                menu->choices[1] = 0;
                menu->textWidths[1] = FormatMessageAndMeasure(((J2DTextBox*)menu->screen->search(MENU_OPTION_SECOND_TAG))->getStringPtr(), MENU_OPTION_DISABLED, 0, 0, 0);
            } else {
                menu->choices[1] = 1;
                menu->textWidths[1] = FormatMessageAndMeasure(((J2DTextBox*)menu->screen->search(MENU_OPTION_SECOND_TAG))->getStringPtr(), MENU_OPTION_ENABLED, 0, 0, 0);
            }
        } else {
            if (menu->choices[1] == 1) {
                menu->choices[1] = 0;
                menu->textWidths[1] = FormatMessageAndMeasure(((J2DTextBox*)menu->screen->search(MENU_OPTION_SECOND_TAG))->getStringPtr(), MENU_OPTION_ALTERNATE_B, 0, 0, 0);
            } else {
                menu->choices[1] = 1;
                menu->textWidths[1] = FormatMessageAndMeasure(((J2DTextBox*)menu->screen->search(MENU_OPTION_SECOND_TAG))->getStringPtr(), MENU_OPTION_ALTERNATE_A, 0, 0, 0);
            }
        }
        menu->textCenterOffset = (menu->screen->search(MENU_OPTION_SECOND_TAG)->getWidth() - menu->textWidths[1] * textScale) / 2.0f;
    } else if (selectedRow == 2) {
        if (menu->hasThirdRow == 1) {
            if (menu->choices[2] == 1) {
                menu->choices[2] = 0;
                menu->textWidths[2] = FormatMessageAndMeasure(((J2DTextBox*)menu->screen->search(MENU_OPTION_THIRD_TAG))->getStringPtr(), MENU_OPTION_DISABLED, 0, 0, 0);
            } else {
                menu->choices[2] = 1;
                menu->textWidths[2] = FormatMessageAndMeasure(((J2DTextBox*)menu->screen->search(MENU_OPTION_THIRD_TAG))->getStringPtr(), MENU_OPTION_ENABLED, 0, 0, 0);
            }
        }
    }
}

extern "C" void OptionMenu_HighlightSelected(char* this_) {
    f32 scale;
    scale = *(f32*)((char*)(*(J2DScreen**)(this_ + 0x4))->search(0x54613031) + 0x11c);
    scale = scale / (f32)((VtSlots*)*(void**)((char*)gMsgMgr + MSG_FONT_OFFSET))->s10();
    switch (*(s16*)(this_ + 0x5a)) {
    case 0: {
        ((J2DTextBox*)(*(J2DScreen**)(this_ + 0x4))->search(0x54613031))->setBlackWhite(JUtility::TColor(100, 20, 0, 0), JUtility::TColor(100, 20, 0, 255));
        ((J2DTextBox*)(*(J2DScreen**)(this_ + 0x4))->search(0x54613032))->setBlackWhite(JUtility::TColor(60, 60, 60, 0), JUtility::TColor(60, 60, 60, 255));
        ((J2DTextBox*)(*(J2DScreen**)(this_ + 0x4))->search(0x54713031))->setBlackWhite(JUtility::TColor(0, 0, 0, 0), JUtility::TColor(0, 0, 0, 255));
        ((J2DTextBox*)(*(J2DScreen**)(this_ + 0x4))->search(0x54713032))->setBlackWhite(JUtility::TColor(60, 60, 60, 0), JUtility::TColor(60, 60, 60, 255));
        ((J2DPicture*)(*(J2DScreen**)(this_ + 0x4))->search(0x507262613031ULL))->setBlackWhite(JUtility::TColor(255, 255, 120, 0), JUtility::TColor(255, 255, 120, 255));
        ((J2DPicture*)(*(J2DScreen**)(this_ + 0x4))->search(0x507262613032ULL))->setBlackWhite(JUtility::TColor(255, 255, 120, 0), JUtility::TColor(255, 255, 120, 255));
        ((J2DPicture*)(*(J2DScreen**)(this_ + 0x4))->search(0x507262613033ULL))->setBlackWhite(JUtility::TColor(0, 0, 0, 0), JUtility::TColor(0, 0, 0, 255));
        ((J2DPicture*)(*(J2DScreen**)(this_ + 0x4))->search(0x507262613034ULL))->setBlackWhite(JUtility::TColor(0, 0, 0, 0), JUtility::TColor(0, 0, 0, 255));
        (*(J2DScreen**)(this_ + 0x4))->search(0x507262613031ULL)->setAlpha(120);
        (*(J2DScreen**)(this_ + 0x4))->search(0x507262613032ULL)->setAlpha(120);
        (*(J2DScreen**)(this_ + 0x4))->search(0x507262613033ULL)->setAlpha(70);
        (*(J2DScreen**)(this_ + 0x4))->search(0x507262613034ULL)->setAlpha(70);
        *(f32*)(this_ + 0x40) = ((*(J2DScreen**)(this_ + 0x4))->search(0x54613031)->getWidth() - *(f32*)(this_ + 0x48) * scale) / 2.0f;
        *(f32*)(this_ + 0x3c) = (*(J2DScreen**)(this_ + 0x4))->search(0x54713031)->getBounds()->i.y - (*(J2DScreen**)(this_ + 0x4))->search(0x54713032)->getBounds()->i.y;
        *(f32*)(this_ + 0x44) = (*(J2DScreen**)(this_ + 0x4))->search(0x54613031)->getBounds()->i.y - (*(J2DScreen**)(this_ + 0x4))->search(0x54613032)->getBounds()->i.y;
        if (*(u8*)(this_ + 0x6c) == 1) {
            ((J2DTextBox*)(*(J2DScreen**)(this_ + 0x4))->search(0x54613033))->setBlackWhite(JUtility::TColor(60, 60, 60, 0), JUtility::TColor(60, 60, 60, 255));
            ((J2DTextBox*)(*(J2DScreen**)(this_ + 0x4))->search(0x54713033))->setBlackWhite(JUtility::TColor(60, 60, 60, 0), JUtility::TColor(60, 60, 60, 255));
            ((J2DPicture*)(*(J2DScreen**)(this_ + 0x4))->search(0x507262613035ULL))->setBlackWhite(JUtility::TColor(0, 0, 0, 0), JUtility::TColor(0, 0, 0, 255));
            ((J2DPicture*)(*(J2DScreen**)(this_ + 0x4))->search(0x507262613036ULL))->setBlackWhite(JUtility::TColor(0, 0, 0, 0), JUtility::TColor(0, 0, 0, 255));
            (*(J2DScreen**)(this_ + 0x4))->search(0x507262613035ULL)->setAlpha(70);
            (*(J2DScreen**)(this_ + 0x4))->search(0x507262613036ULL)->setAlpha(70);
        }
        break;
    }
    case 1: {
        ((J2DTextBox*)(*(J2DScreen**)(this_ + 0x4))->search(0x54613032))->setBlackWhite(JUtility::TColor(100, 20, 0, 0), JUtility::TColor(100, 20, 0, 255));
        ((J2DTextBox*)(*(J2DScreen**)(this_ + 0x4))->search(0x54613031))->setBlackWhite(JUtility::TColor(60, 60, 60, 0), JUtility::TColor(60, 60, 60, 255));
        ((J2DTextBox*)(*(J2DScreen**)(this_ + 0x4))->search(0x54713032))->setBlackWhite(JUtility::TColor(0, 0, 0, 0), JUtility::TColor(0, 0, 0, 255));
        ((J2DTextBox*)(*(J2DScreen**)(this_ + 0x4))->search(0x54713031))->setBlackWhite(JUtility::TColor(60, 60, 60, 0), JUtility::TColor(60, 60, 60, 255));
        ((J2DPicture*)(*(J2DScreen**)(this_ + 0x4))->search(0x507262613033ULL))->setBlackWhite(JUtility::TColor(255, 255, 120, 0), JUtility::TColor(255, 255, 120, 255));
        ((J2DPicture*)(*(J2DScreen**)(this_ + 0x4))->search(0x507262613034ULL))->setBlackWhite(JUtility::TColor(255, 255, 120, 0), JUtility::TColor(255, 255, 120, 255));
        ((J2DPicture*)(*(J2DScreen**)(this_ + 0x4))->search(0x507262613031ULL))->setBlackWhite(JUtility::TColor(0, 0, 0, 0), JUtility::TColor(0, 0, 0, 255));
        ((J2DPicture*)(*(J2DScreen**)(this_ + 0x4))->search(0x507262613032ULL))->setBlackWhite(JUtility::TColor(0, 0, 0, 0), JUtility::TColor(0, 0, 0, 255));
        (*(J2DScreen**)(this_ + 0x4))->search(0x507262613033ULL)->setAlpha(120);
        (*(J2DScreen**)(this_ + 0x4))->search(0x507262613034ULL)->setAlpha(120);
        (*(J2DScreen**)(this_ + 0x4))->search(0x507262613031ULL)->setAlpha(70);
        (*(J2DScreen**)(this_ + 0x4))->search(0x507262613032ULL)->setAlpha(70);
        *(f32*)(this_ + 0x40) = ((*(J2DScreen**)(this_ + 0x4))->search(0x54613032)->getWidth() - *(f32*)(this_ + 0x4c) * scale) / 2.0f;
        *(f32*)(this_ + 0x3c) = 0.0f;
        *(f32*)(this_ + 0x44) = 0.0f;
        if (*(u8*)(this_ + 0x6c) == 1) {
            ((J2DTextBox*)(*(J2DScreen**)(this_ + 0x4))->search(0x54613033))->setBlackWhite(JUtility::TColor(60, 60, 60, 0), JUtility::TColor(60, 60, 60, 255));
            ((J2DTextBox*)(*(J2DScreen**)(this_ + 0x4))->search(0x54713033))->setBlackWhite(JUtility::TColor(60, 60, 60, 0), JUtility::TColor(60, 60, 60, 255));
            ((J2DPicture*)(*(J2DScreen**)(this_ + 0x4))->search(0x507262613035ULL))->setBlackWhite(JUtility::TColor(0, 0, 0, 0), JUtility::TColor(0, 0, 0, 255));
            ((J2DPicture*)(*(J2DScreen**)(this_ + 0x4))->search(0x507262613036ULL))->setBlackWhite(JUtility::TColor(0, 0, 0, 0), JUtility::TColor(0, 0, 0, 255));
            (*(J2DScreen**)(this_ + 0x4))->search(0x507262613035ULL)->setAlpha(70);
            (*(J2DScreen**)(this_ + 0x4))->search(0x507262613036ULL)->setAlpha(70);
        }
        break;
    }
    default:
        if (*(u8*)(this_ + 0x6c) == 1) {
            ((J2DTextBox*)(*(J2DScreen**)(this_ + 0x4))->search(0x54613033))->setBlackWhite(JUtility::TColor(100, 20, 0, 0), JUtility::TColor(100, 20, 0, 255));
            ((J2DTextBox*)(*(J2DScreen**)(this_ + 0x4))->search(0x54613032))->setBlackWhite(JUtility::TColor(60, 60, 60, 0), JUtility::TColor(60, 60, 60, 255));
            ((J2DTextBox*)(*(J2DScreen**)(this_ + 0x4))->search(0x54613031))->setBlackWhite(JUtility::TColor(60, 60, 60, 0), JUtility::TColor(60, 60, 60, 255));
            ((J2DTextBox*)(*(J2DScreen**)(this_ + 0x4))->search(0x54713033))->setBlackWhite(JUtility::TColor(0, 0, 0, 0), JUtility::TColor(0, 0, 0, 255));
            ((J2DTextBox*)(*(J2DScreen**)(this_ + 0x4))->search(0x54713032))->setBlackWhite(JUtility::TColor(60, 60, 60, 0), JUtility::TColor(60, 60, 60, 255));
            ((J2DTextBox*)(*(J2DScreen**)(this_ + 0x4))->search(0x54713031))->setBlackWhite(JUtility::TColor(60, 60, 60, 0), JUtility::TColor(60, 60, 60, 255));
            ((J2DPicture*)(*(J2DScreen**)(this_ + 0x4))->search(0x507262613035ULL))->setBlackWhite(JUtility::TColor(255, 255, 120, 0), JUtility::TColor(255, 255, 120, 255));
            ((J2DPicture*)(*(J2DScreen**)(this_ + 0x4))->search(0x507262613036ULL))->setBlackWhite(JUtility::TColor(255, 255, 120, 0), JUtility::TColor(255, 255, 120, 255));
            ((J2DPicture*)(*(J2DScreen**)(this_ + 0x4))->search(0x507262613033ULL))->setBlackWhite(JUtility::TColor(0, 0, 0, 0), JUtility::TColor(0, 0, 0, 255));
            ((J2DPicture*)(*(J2DScreen**)(this_ + 0x4))->search(0x507262613034ULL))->setBlackWhite(JUtility::TColor(0, 0, 0, 0), JUtility::TColor(0, 0, 0, 255));
            ((J2DPicture*)(*(J2DScreen**)(this_ + 0x4))->search(0x507262613031ULL))->setBlackWhite(JUtility::TColor(0, 0, 0, 0), JUtility::TColor(0, 0, 0, 255));
            ((J2DPicture*)(*(J2DScreen**)(this_ + 0x4))->search(0x507262613032ULL))->setBlackWhite(JUtility::TColor(0, 0, 0, 0), JUtility::TColor(0, 0, 0, 255));
            (*(J2DScreen**)(this_ + 0x4))->search(0x507262613035ULL)->setAlpha(120);
            (*(J2DScreen**)(this_ + 0x4))->search(0x507262613036ULL)->setAlpha(120);
            (*(J2DScreen**)(this_ + 0x4))->search(0x507262613033ULL)->setAlpha(70);
            (*(J2DScreen**)(this_ + 0x4))->search(0x507262613034ULL)->setAlpha(70);
            (*(J2DScreen**)(this_ + 0x4))->search(0x507262613031ULL)->setAlpha(70);
            (*(J2DScreen**)(this_ + 0x4))->search(0x507262613032ULL)->setAlpha(70);
            *(f32*)(this_ + 0x40) = ((*(J2DScreen**)(this_ + 0x4))->search(0x54613033)->getWidth() - *(f32*)(this_ + 0x50) * scale) / 2.0f;
            *(f32*)(this_ + 0x3c) = (*(J2DScreen**)(this_ + 0x4))->search(0x54713033)->getBounds()->i.y - (*(J2DScreen**)(this_ + 0x4))->search(0x54713032)->getBounds()->i.y;
            *(f32*)(this_ + 0x44) = (*(J2DScreen**)(this_ + 0x4))->search(0x54613033)->getBounds()->i.y - (*(J2DScreen**)(this_ + 0x4))->search(0x54613032)->getBounds()->i.y;
        }
        break;
    }
    PaneState_MoveFromCenter(*(void**)(this_ + 0xc), *(f32*)(this_ + 0x40), *(f32*)(this_ + 0x44));
    PaneState_MoveFromCenter(*(void**)(this_ + 0x10), -*(f32*)(this_ + 0x40), *(f32*)(this_ + 0x44));
    *(s16*)(this_ + 0x60) = 0;
}

extern "C" void fn_80435E20(char* this_) {
    if (*(s16*)(this_ + 0x60) == 0) {
        if (--*(s16*)(this_ + 0x5e) > 0) {
            return;
        }
        char* game = (char*)gGameContext;
        union { f32 f; u32 s; } random;
        *(volatile u32*)(game + GAME_RNG_SEED) = *(volatile u32*)(game + GAME_RNG_SEED) * 0x19660d + 0x3c6ef35f;
        random.s = (*(volatile u32*)(game + GAME_RNG_SEED) >> 9) | 0x3f800000;
        *(s16*)(this_ + 0x5e) = (s32)(lbl_80543BDC * (random.f - lbl_80543BE0)) + 10;
        if (*(s16*)(this_ + 0x66) == -6) {
            *(s16*)(this_ + 0x66) = 6;
        } else {
            *(s16*)(this_ + 0x66) = -6;
        }
        {
            char* pane = *(char**)(*(char**)(this_ + 0xc) + 4);
            rotate__7J2DPaneFff13J2DRotateAxisf(pane,
                lbl_80543BC8 * (*(f32*)(pane + 0x28) - *(f32*)(pane + 0x20)),
                lbl_80543BC8 * (*(f32*)(pane + 0x2c) - *(f32*)(pane + 0x24)),
                0x7a, *(s16*)(this_ + 0x62) + *(s16*)(this_ + 0x66));
        }
        {
            char* pane = *(char**)(*(char**)(this_ + 0x10) + 4);
            rotate__7J2DPaneFff13J2DRotateAxisf(pane,
                lbl_80543BC8 * (*(f32*)(pane + 0x28) - *(f32*)(pane + 0x20)),
                lbl_80543BC8 * (*(f32*)(pane + 0x2c) - *(f32*)(pane + 0x24)),
                0x7a, *(s16*)(this_ + 0x64) + *(s16*)(this_ + 0x66));
        }
    } else {
        if (*(s16*)(this_ + 0x60) == 1 || *(s16*)(this_ + 0x60) == -1) {
            *(s16*)(this_ + 0x66) = 0;
            {
                char* pane = *(char**)(*(char**)(this_ + 0xc) + 4);
                rotate__7J2DPaneFff13J2DRotateAxisf(pane,
                    lbl_80543BC8 * (*(f32*)(pane + 0x28) - *(f32*)(pane + 0x20)),
                    lbl_80543BC8 * (*(f32*)(pane + 0x2c) - *(f32*)(pane + 0x24)),
                    0x7a, *(s16*)(this_ + 0x62) + *(s16*)(this_ + 0x66));
            }
            {
                char* pane = *(char**)(*(char**)(this_ + 0x10) + 4);
                rotate__7J2DPaneFff13J2DRotateAxisf(pane,
                    lbl_80543BC8 * (*(f32*)(pane + 0x28) - *(f32*)(pane + 0x20)),
                    lbl_80543BC8 * (*(f32*)(pane + 0x2c) - *(f32*)(pane + 0x24)),
                    0x7a, *(s16*)(this_ + 0x64) + *(s16*)(this_ + 0x66));
            }
        }
        s32 n = *(s16*)(this_ + 0x60);
        if (*(s16*)(this_ + 0x60) < 0) {
            if (*(s16*)(this_ + 0x60) > -5) {
                n = -n;
            } else {
                n = n + 10;
                if (*(s16*)(this_ + 0x60) == -10) {
                    *(s16*)(this_ + 0x60) = 0;
                }
            }
            PaneState_MoveFromCenter(*(void**)(this_ + 0xc), *(f32*)(this_ + 0x40) + lbl_80543BE4 * (f32)(n * n) / lbl_80543BE8, *(f32*)(this_ + 0x44));
            PaneState_MoveFromCenter(*(void**)(this_ + 0x10), -*(f32*)(this_ + 0x40), *(f32*)(this_ + 0x44));
            if (*(s16*)(this_ + 0x60) != 0) {
                --*(s16*)(this_ + 0x60);
            }
        } else if (*(s16*)(this_ + 0x60) > 0) {
            if (*(s16*)(this_ + 0x60) < 5) {
                n = *(s16*)(this_ + 0x60);
            } else {
                n = 10 - n;
                if (*(s16*)(this_ + 0x60) == 10) {
                    *(s16*)(this_ + 0x60) = 0;
                }
            }
            PaneState_MoveFromCenter(*(void**)(this_ + 0xc), *(f32*)(this_ + 0x40), *(f32*)(this_ + 0x44));
            PaneState_MoveFromCenter(*(void**)(this_ + 0x10), -*(f32*)(this_ + 0x40) + lbl_80543BEC * (f32)(n * n) / lbl_80543BE8, *(f32*)(this_ + 0x44));
            if (*(s16*)(this_ + 0x60) != 0) {
                ++*(s16*)(this_ + 0x60);
            }
        }
    }
}

// Option menu input: A/Start saves the choices into the current save slot and
// closes, B closes, up/down moves the selected row, left/right toggles it.
extern "C" void OptionMenu_HandleInput(char* this_) {
    MenuOptionText* menu = (MenuOptionText*)this_;
    if (Pad_IsTriggered(gPadState, PAD_BUTTON_A | PAD_BUTTON_START, menu->padPort) != 0) {
        if (menu->hasThirdRow == 0) {
            if (menu->choices[0]) {
                *(u8*)(gSaveSlots + *(s32*)(gSaveSlots + 0x10) * 0xc8 + 0x7c) = 1;
            } else {
                *(u8*)(gSaveSlots + *(s32*)(gSaveSlots + 0x10) * 0xc8 + 0x7c) = 0;
            }
            if (menu->choices[1]) {
                *(u8*)(gSaveSlots + *(s32*)(gSaveSlots + 0x10) * 0xc8 + 0x88) = 1;
            } else {
                *(u8*)(gSaveSlots + *(s32*)(gSaveSlots + 0x10) * 0xc8 + 0x88) = 0;
            }
        } else {
            if (menu->choices[0]) {
                *(u8*)(gSaveSlots + *(s32*)(gSaveSlots + 0x10) * 0xc8 + 0x7d) = 1;
            } else {
                *(u8*)(gSaveSlots + *(s32*)(gSaveSlots + 0x10) * 0xc8 + 0x7d) = 0;
            }
            if (menu->choices[1]) {
                *(u8*)(gSaveSlots + *(s32*)(gSaveSlots + 0x10) * 0xc8 + 0x7f) = 1;
            } else {
                *(u8*)(gSaveSlots + *(s32*)(gSaveSlots + 0x10) * 0xc8 + 0x7f) = 0;
            }
            if (menu->choices[2]) {
                *(u8*)(gSaveSlots + *(s32*)(gSaveSlots + 0x10) * 0xc8 + 0x89) = 1;
            } else {
                *(u8*)(gSaveSlots + *(s32*)(gSaveSlots + 0x10) * 0xc8 + 0x89) = 0;
            }
        }
        menu->state = 2;
    } else if (Pad_IsTriggered(gPadState, PAD_BUTTON_B, menu->padPort) != 0) {
        menu->state = 2;
    } else if (Pad_IsRepeated(gPadState, PAD_BUTTON_DOWN, menu->padPort) != 0) {
        if (*(u8*)((u8*)gGameContext + 0x7e) != 0) {
            PlayMenuSound(gSoundMgr, 0x26, -1);
            menu->selectedRow += 1;
            if (menu->hasThirdRow == 0) {
                if (menu->selectedRow > 1) {
                    menu->selectedRow = 0;
                }
            } else if (menu->selectedRow > 2) {
                menu->selectedRow = 0;
            }
            OptionMenu_HighlightSelected(this_);
        }
    } else if (Pad_IsRepeated(gPadState, PAD_BUTTON_UP, menu->padPort) != 0) {
        if (*(u8*)((u8*)gGameContext + 0x7e) != 0) {
            PlayMenuSound(gSoundMgr, 0x26, -1);
            menu->selectedRow -= 1;
            if (menu->hasThirdRow == 0) {
                if (menu->selectedRow < 0) {
                    menu->selectedRow = 1;
                }
            } else if (menu->selectedRow < 0) {
                menu->selectedRow = 2;
            }
            OptionMenu_HighlightSelected(this_);
        }
    } else if (Pad_IsRepeated(gPadState, PAD_BUTTON_LEFT, menu->padPort) != 0) {
        PlayMenuSound(gSoundMgr, 0x26, -1);
        menu->slideStep = -1;
        OptionMenu_ToggleSelected(this_);
    } else if (Pad_IsRepeated(gPadState, PAD_BUTTON_RIGHT, menu->padPort) != 0) {
        PlayMenuSound(gSoundMgr, 0x26, -1);
        menu->slideStep = 1;
        OptionMenu_ToggleSelected(this_);
    }
    fn_80435E20(this_);
}

extern "C" void fn_8043651C(u8* self) {
    u8 a = 0;
    u8 b = 0;
    u8 c = 0;
    *(s16*)(self + 0x58) += 1;
    if (*(s16*)(self + 0x58) > 0) {
        a = PaneState_SlideY(*(void**)(self + 0x8), 0x10, -448.0f, 0.0f, 0);
        for (int i = 0; i < 2; i++) {
            PaneState_SlideY(*(void**)(self + 0xc + i * 4), 0x10, -448.0f + *(f32*)(self + 0x44), *(f32*)(self + 0x44), 0);
        }
        PaneState_SlideY(*(void**)(self + 0x14), 0x10, -448.0f, 0.0f, 0);
        PaneState_SlideY(*(void**)(self + 0x18), 0x10, -448.0f, 0.0f, 0);
    }
    if (*(s16*)(self + 0x58) > 0) {
        b = PaneState_SlideY(*(void**)(self + 0x34), 0x14, -200.0f, 0.0f, 0);
    }
    if (*(s16*)(self + 0x58) > 10) {
        c = PaneState_SlideY(*(void**)(self + 0x38), 0x16, -200.0f, 0.0f, 0);
    }
    if (a && b && c) {
        *(u8*)(self + 0x6b) = 1;
    }
}

extern "C" void fn_80436668(char* param_1)
{
    Graphics_SetOrthoPort(gGraphicsMgr);
    (*(J2DScreen**)(param_1 + 4))->draw(lbl_80543BD8, lbl_80543BD8, *(J2DGrafContext**)(gGraphicsMgr + 0x10));
    fn_80440EE8(lbl_8053AED8);
}

#pragma bool off
#pragma opt_propagation off
extern "C" int fn_804366B8(Unk80434370* param_1)
{
    (param_1->*lbl_804B1690[param_1->m_state])();
    int done = param_1->m_state == 2;
    return done;
}
#pragma opt_propagation reset
#pragma bool reset
extern "C" const float lbl_80543BDC;
extern "C" const float lbl_80543BE0;
extern "C" const float lbl_80543BF8;
extern "C" void rotate__7J2DPaneFff13J2DRotateAxisf(void*,f32,f32,u32,f32);
extern "C" void PaneState_MoveFromCenter(void*,f32,f32);
extern "C" const f32 lbl_80543BF0;
extern "C" const f32 lbl_80543BF4;
extern "C" void fn_8043670C(char* this_, s32 flag) {
    f32 width1, width2, half2;
    f32 f29;
    f32 f30;
    f32 f31 = *(f32*)((char*)((VtSlots*)*(void**)(this_ + 0x4))->s13(0x54713031ULL) + 0x11c);
    *(s16*)(this_ + 0x58) = 0;
    *(s16*)(this_ + 0x5a) = 0;
    {
        char* game=(char*)gGameContext;
        union {f32 f;u32 s;} first;
        *(volatile u32*)(game+GAME_RNG_SEED)=*(volatile u32*)(game+GAME_RNG_SEED)*0x19660d+0x3c6ef35f;
        first.s=(*(volatile u32*)(game+GAME_RNG_SEED)>>9)|0x3f800000;
        *(s16*)(this_+0x5c)=(s32)((first.f-lbl_80543BE0)*lbl_80543BDC)+10;
    }
    {
        char* game=(char*)gGameContext;
        union {f32 f;u32 s;} second;
        *(volatile u32*)(game+GAME_RNG_SEED)=*(volatile u32*)(game+GAME_RNG_SEED)*0x19660d+0x3c6ef35f;
        second.s=(*(volatile u32*)(game+GAME_RNG_SEED)>>9)|0x3f800000;
        *(s16*)(this_+0x5e)=(s32)((second.f-lbl_80543BE0)*lbl_80543BDC)+10;
    }
    *(s16*)(this_ + 0x60) = 0;
    *(s16*)(this_ + 0x66) = -6;
    *(u8*)(this_ + 0x6b) = 0;
    *(u8*)(this_ + 0x6c) = (u8)flag;

    {
        char* pane=*(char**)(*(char**)(this_+0xc)+4);
        rotate__7J2DPaneFff13J2DRotateAxisf(pane,lbl_80543BC8*(*(f32*)(pane+0x28)-*(f32*)(pane+0x20)),lbl_80543BC8*(*(f32*)(pane+0x2c)-*(f32*)(pane+0x24)),0x7a,*(s16*)(this_+0x62)+*(s16*)(this_+0x66));
    }
    {
        char* pane=*(char**)(*(char**)(this_+0x10)+4);
        rotate__7J2DPaneFff13J2DRotateAxisf(pane,lbl_80543BC8*(*(f32*)(pane+0x28)-*(f32*)(pane+0x20)),lbl_80543BC8*(*(f32*)(pane+0x2c)-*(f32*)(pane+0x24)),0x7a,*(s16*)(this_+0x64)+*(s16*)(this_+0x66));
    }
    if (*(u8*)(this_+0x6c)==0) {
        f29=FormatMessageAndMeasure(((J2DTextBox*)((VtSlots*)*(void**)(this_+4))->s13(0x54713031ULL))->getStringPtr(),0x129,0,0,0);
        f30=f31/lbl_80543BF8;
        *(u8*)(this_+0x68)=((MenuOptionRecord*)gSaveSlots)[*(s32*)(gSaveSlots+0x10)].flag_7C;
        width1=f29*f30;
        width1+=lbl_80543BF8;
        f31=width1*lbl_80543BC8;
        {
        PaneState* rec=*(PaneState**)(this_+0x1c);
        menuMovePane(rec,f31);
        rec=*(PaneState**)(this_+0x1c);
        rec->pane->resize(width1,rec->height);
    }
        {
        PaneState* rec=*(PaneState**)(this_+0x20);
        rec->pane->move(rec->centerX-f31,rec->y);
        rec=*(PaneState**)(this_+0x20);
        rec->pane->resize(width1,rec->height);
    }
        f29=FormatMessageAndMeasure(((J2DTextBox*)((VtSlots*)*(void**)(this_+4))->s13(0x54713032ULL))->getStringPtr(),0x24d,0,0,0);
        *(u8*)(this_+0x69)=((MenuOptionRecord*)gSaveSlots)[*(s32*)(gSaveSlots+0x10)].flag_88;
        width2=f29*f30;
        width2+=lbl_80543BF8;
        half2=width2*lbl_80543BC8;
        {
        PaneState* rec=*(PaneState**)(this_+0x24);
        rec->pane->move(rec->centerX-half2,rec->y);
        rec=*(PaneState**)(this_+0x24);
        rec->pane->resize(width2,rec->height);
    }
        {
        PaneState* rec=*(PaneState**)(this_+0x28);
        rec->pane->move(rec->centerX-half2,rec->y);
        rec=*(PaneState**)(this_+0x28);
        rec->pane->resize(width2,rec->height);
    }
    } else {
        f29=FormatMessageAndMeasure(((J2DTextBox*)((VtSlots*)*(void**)(this_+4))->s13(0x54713031ULL))->getStringPtr(),0xf8,0,0,0);
        f31/=lbl_80543BF8;
        *(u8*)(this_+0x68)=((MenuOptionRecord*)gSaveSlots)[*(s32*)(gSaveSlots+0x10)].flag_7D;
        width1=f29*f31;
        width1+=lbl_80543BF8;
        f30=width1*lbl_80543BC8;
        {
        PaneState* rec=*(PaneState**)(this_+0x1c);
        menuMovePane(rec,f30);
        rec=*(PaneState**)(this_+0x1c);
        rec->pane->resize(width1,rec->height);
    }
        {
        PaneState* rec=*(PaneState**)(this_+0x20);
        rec->pane->move(rec->centerX-f30,rec->y);
        rec=*(PaneState**)(this_+0x20);
        rec->pane->resize(width1,rec->height);
    }
        f29=FormatMessageAndMeasure(((J2DTextBox*)((VtSlots*)*(void**)(this_+4))->s13(0x54713032ULL))->getStringPtr(),0xf9,0,0,0);
        *(u8*)(this_+0x69)=((MenuOptionRecord*)gSaveSlots)[*(s32*)(gSaveSlots+0x10)].flag_7F;
        width2=f29*f31;
        width2+=lbl_80543BF8;
        f30=width2*lbl_80543BC8;
        {
        PaneState* rec=*(PaneState**)(this_+0x24);
        rec->pane->move(rec->centerX-f30,rec->y);
        rec=*(PaneState**)(this_+0x24);
        rec->pane->resize(width2,rec->height);
    }
        {
        PaneState* rec=*(PaneState**)(this_+0x28);
        rec->pane->move(rec->centerX-f30,rec->y);
        rec=*(PaneState**)(this_+0x28);
        rec->pane->resize(width2,rec->height);
    }
        f29=FormatMessageAndMeasure(((J2DTextBox*)((VtSlots*)*(void**)(this_+4))->s13(0x54713033ULL))->getStringPtr(),0x24d,0,0,0);
        *(u8*)(this_+0x6a)=((MenuOptionRecord*)gSaveSlots)[*(s32*)(gSaveSlots+0x10)].flag_89;
        f31=f29*f31;
        f31+=lbl_80543BF8;
        f30=f31*lbl_80543BC8;
        {
        PaneState* rec=*(PaneState**)(this_+0x2c);
        rec->pane->move(rec->centerX-f30,rec->y);
        rec=*(PaneState**)(this_+0x2c);
        rec->pane->resize(f31,rec->height);
    }
        {
        PaneState* rec=*(PaneState**)(this_+0x30);
        rec->pane->move(rec->centerX-f30,rec->y);
        rec=*(PaneState**)(this_+0x30);
        rec->pane->resize(f31,rec->height);
    }
    }
    if(*(u8*)(this_+0x68)) *(f32*)(this_+0x48)=FormatMessageAndMeasure(((J2DTextBox*)((VtSlots*)*(void**)(this_+4))->s13(0x54613031ULL))->getStringPtr(),0xfc,0,0,0);
    else *(f32*)(this_+0x48)=FormatMessageAndMeasure(((J2DTextBox*)((VtSlots*)*(void**)(this_+4))->s13(0x54613031ULL))->getStringPtr(),0xfd,0,0,0);
    if(*(u8*)(this_+0x6c)==0) {
        if(*(u8*)(this_+0x69)) *(f32*)(this_+0x4c)=FormatMessageAndMeasure(((J2DTextBox*)((VtSlots*)*(void**)(this_+4))->s13(0x54613032ULL))->getStringPtr(),0xfc,0,0,0);
        else *(f32*)(this_+0x4c)=FormatMessageAndMeasure(((J2DTextBox*)((VtSlots*)*(void**)(this_+4))->s13(0x54613032ULL))->getStringPtr(),0xfd,0,0,0);
    } else {
        if(*(u8*)(this_+0x69)) *(f32*)(this_+0x4c)=FormatMessageAndMeasure(((J2DTextBox*)((VtSlots*)*(void**)(this_+4))->s13(0x54613032ULL))->getStringPtr(),0xfe,0,0,0);
        else *(f32*)(this_+0x4c)=FormatMessageAndMeasure(((J2DTextBox*)((VtSlots*)*(void**)(this_+4))->s13(0x54613032ULL))->getStringPtr(),0xff,0,0,0);
        if(*(u8*)(this_+0x6a)) *(f32*)(this_+0x50)=FormatMessageAndMeasure(((J2DTextBox*)((VtSlots*)*(void**)(this_+4))->s13(0x54613033ULL))->getStringPtr(),0xfc,0,0,0);
        else *(f32*)(this_+0x50)=FormatMessageAndMeasure(((J2DTextBox*)((VtSlots*)*(void**)(this_+4))->s13(0x54613033ULL))->getStringPtr(),0xfd,0,0,0);
    }
    OptionMenu_HighlightSelected(this_);
    PaneState_MoveFromCenter(*(void**)(this_+8),lbl_80543BD8,lbl_80543BF0);
    *(s16*)(*(char**)(this_+8)+0x22)=0;
    PaneState_MoveFromCenter(*(void**)(this_+0xc),*(f32*)(this_+0x40),lbl_80543BF0+*(f32*)(this_+0x44));
    PaneState_MoveFromCenter(*(void**)(this_+0x10),-*(f32*)(this_+0x40),lbl_80543BF0+*(f32*)(this_+0x44));
    *(s16*)(*(char**)(this_+0xc)+0x22)=0;
    *(s16*)(*(char**)(this_+0x10)+0x22)=0;
    PaneState_MoveFromCenter(*(void**)(this_+0x14),lbl_80543BD8,lbl_80543BF0);
    *(s16*)(*(char**)(this_+0x14)+0x22)=0;
    PaneState_MoveFromCenter(*(void**)(this_+0x18),lbl_80543BD8,lbl_80543BF0);
    *(s16*)(*(char**)(this_+0x18)+0x22)=0;
    PaneState_MoveFromCenter(*(void**)(this_+0x34),lbl_80543BD8,lbl_80543BF4);
    *(s16*)(*(char**)(this_+0x34)+0x22)=0;
    PaneState_MoveFromCenter(*(void**)(this_+0x38),lbl_80543BD8,lbl_80543BF4);
    *(s16*)(*(char**)(this_+0x38)+0x22)=0;
    if(*((u8*)gGameContext+0x7f)) *(s32*)(this_+0x54)=((u8*)gGameSharedState)[SHARED_FLAG_OFFSET(0x23c)]+1;
    else *(s32*)(this_+0x54)=((u8*)gGameSharedState)[SHARED_FLAG_OFFSET(0x23d)]+2;
}

extern "C" void* fn_8043711C(char* this_, s16 how) {
	s16 h = how;
	char* p = this_;
	if (p != 0) {
		*(void**)p = lbl_804B16A8;

		DispatchSlot2(p + 0x4);
		DispatchSlot2(p + 0x8);
		DispatchSlot2(p + 0xc);
		DispatchSlot2(p + 0x10);
		DispatchSlot2(p + 0x14);
		DispatchSlot2(p + 0x18);
		for (s32 i = 0; i < 6; i++) {
			DtorSlot2* obj = *(DtorSlot2**)(p + 0x1c + i * 4);
			if (obj != 0) {
				if (obj != 0) {
					obj->destroy(1);
				}
				*(DtorSlot2**)(p + 0x1c + i * 4) = 0;
			}
		}
		DispatchSlot2(p + 0x34);
		if (h > 0) {
			__dl__FPv(p);
		}
	}
	return this_;
}

extern "C" char lbl_804AF86C[];
extern "C" char lbl_8048F598[];
extern "C" char gGameSharedState[];
extern "C" void* __nw__FUl(u32 size);
extern "C" void __ct__9J2DScreenFv(void* self);
extern "C" void setPriority__9J2DScreenFPCcUlP10JKRArchive(void* self, const char* name, u32 a, void* archive);
extern "C" void PaneState_Init(void* obj, void* pane);
extern "C" void* GetSharedArchiveResource(u32 tag, const char* name);
extern "C" void fn_80440D78(void* p, void* r);
extern "C" void fn_80440CE4(void* p, void* r);
extern "C" f32 getRotate__7J2DPaneCFv(void* pane);
struct RulePane {
    void* vtable;
    u8 field_04[0x28];
    RulePane() { vtable = lbl_804AF86C; }
};
struct RuleMenu {
    void* vtable;
    J2DScreen* screen;
    RulePane* title;
    RulePane* arrows[2];
    RulePane* data[2];
    RulePane* bars[6];
    RulePane* top;
    void* buttons;
    f32 questionOffset;
    f32 arrowX;
    f32 arrowY;
    f32 textWidth[3];
    s32 pad;
    s16 timer;
    s16 cursor;
    s16 field_5C;
    s16 shakeTimer;
    s16 arrowTimer;
    s16 arrowRotate[2];
    s16 shake;
    u8 option[3];
    u8 state;
    u8 battle;
};
extern "C" RuleMenu* fn_804372C4(RuleMenu* self) {
    self->vtable = lbl_804B16A8;
    self->screen = new J2DScreen;
    if (*((u8*)gGameContext + 0x7f) == 1) {
        self->screen->setPriority("rule.blo", 0x1100000, *(JKRArchive**)(gGameSharedState + SHARED_STATE_OFFSET(0x28)));
    } else {
        self->screen->setPriority("rule_bat.blo", 0x1100000, *(JKRArchive**)(gGameSharedState + SHARED_STATE_OFFSET(0x28)));
    }
    self->title = new RulePane;
    PaneState_Init(self->title, self->screen->search('Popbbk03'));
    self->arrows[0] = new RulePane;
    PaneState_Init(self->arrows[0], self->screen->search('Par01'));
    self->arrows[1] = new RulePane;
    PaneState_Init(self->arrows[1], self->screen->search('Par02'));
    self->data[0] = new RulePane;
    PaneState_Init(self->data[0], self->screen->search('Ndata03'));
    self->data[1] = new RulePane;
    PaneState_Init(self->data[1], self->screen->search('Ndata02'));
    self->bars[0] = new RulePane;
    PaneState_Init(self->bars[0], self->screen->search('Prba01'));
    self->bars[1] = new RulePane;
    PaneState_Init(self->bars[1], self->screen->search('Prba02'));
    self->bars[2] = new RulePane;
    PaneState_Init(self->bars[2], self->screen->search('Prba03'));
    self->bars[3] = new RulePane;
    PaneState_Init(self->bars[3], self->screen->search('Prba04'));
    if (*((u8*)gGameContext + 0x7f) == 1) {
        self->bars[5] = NULL;
        self->bars[4] = NULL;
    } else {
        self->bars[4] = new RulePane;
        PaneState_Init(self->bars[4], self->screen->search('Prba05'));
        self->bars[5] = new RulePane;
        PaneState_Init(self->bars[5], self->screen->search('Prba06'));
    }
    self->top = new RulePane;
    PaneState_Init(self->top, self->screen->search('Ptopbb07'));
    self->buttons = *(void**)((u8*)lbl_8053AED8 + 0x8);
    void* image = GetSharedArchiveResource('TIMG', "kk_kettei_01.bti");
    fn_80440D78(lbl_8053AED8, image);
    fn_80440CE4(lbl_8053AED8, GetSharedArchiveResource('TIMG', "kk_modoru_01.bti"));

    JUTFont* font = *(JUTFont**)((u8*)gMsgMgr + MSG_FONT_OFFSET);
    ((J2DTextBox*)self->screen->search('Ta02'))->setFont(font);
    font = *(JUTFont**)((u8*)gMsgMgr + MSG_FONT_OFFSET);
    ((J2DTextBox*)self->screen->search('Tq02'))->setFont(font);
    font = *(JUTFont**)((u8*)gMsgMgr + MSG_FONT_OFFSET);
    ((J2DTextBox*)self->screen->search('Ta01'))->setFont(font);
    font = *(JUTFont**)((u8*)gMsgMgr + MSG_FONT_OFFSET);
    ((J2DTextBox*)self->screen->search('Tq01'))->setFont(font);
    if (*((u8*)gGameContext + 0x7f) == 0) {
        font = *(JUTFont**)((u8*)gMsgMgr + MSG_FONT_OFFSET);
        ((J2DTextBox*)self->screen->search('Ta03'))->setFont(font);
        font = *(JUTFont**)((u8*)gMsgMgr + MSG_FONT_OFFSET);
        ((J2DTextBox*)self->screen->search('Tq03'))->setFont(font);
    }
    self->arrowRotate[0] = self->screen->search('Par01')->getRotate();
    self->arrowRotate[1] = self->screen->search('Par02')->getRotate();
    self->questionOffset = 0.0f;
    self->arrowX = 0.0f;
    self->arrowY = 0.0f;
    self->timer = 0;
    self->cursor = 0;
    self->field_5C = 0;
    self->shakeTimer = 0;
    self->arrowTimer = 0;
    self->shake = 0;
    self->pad = 0;
    self->textWidth[0] = 0.0f;
    self->option[0] = 0;
    self->textWidth[1] = 0.0f;
    self->option[1] = 0;
    self->textWidth[2] = 0.0f;
    self->option[2] = 0;
    self->state = 0;
    self->battle = 0;
    return self;
}

void __sinit_tu_80434370_cpp(void) {
    // The compiler initializes nine JAS memory pools and registers their destructors.
}

#include "JSystem/JAudio/JASFakeMatchFSA.h"

