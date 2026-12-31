#include "Game/PalMenuLayout.h"
#include "types.h"
#include <JSystem/J2D/J2DScreen.h>
#include <JSystem/JKernel/JKRArchive.h>
#include <JSystem/JUtility/JUTFont.h>

extern "C" void* lbl_804B1B60[];

struct MsgInfoEntry_80443B0C {
    s32 offset;
    u32 attr;
};

// INF1 block of a message file; the text block follows it.
struct MsgInfoBlock_80443B0C {
    u32 magic;
    s32 size;
    u32 pad[2];
    MsgInfoEntry_80443B0C entries[1];
};


extern "C" void __dl__FPv(void* p);
extern const f32 lbl_80543D78;
extern const f32 lbl_80543D70;
extern const f32 lbl_80543D74;
extern "C" void Graphics_SetOrthoPort(void*);
extern "C" void PaneState_FadeAlpha(void*, s32, s32, u8);
extern void* gGraphicsMgr;
extern const f32 lbl_80543D7C;
extern "C" u8 PaneState_SlideY(void*, s32, s32, f32, f32);
extern void* gGameContext;

static inline f32 Tu80443B0C_randf() {
    u8* rng = (u8*)gGameContext;
    u32 bits;
    *(u32*)(rng + GAME_RNG_SEED) = *(u32*)(rng + GAME_RNG_SEED) * 0x19660d + 0x3c6ef35f;
    bits = (*(u32*)(rng + GAME_RNG_SEED) >> 9) | 0x3f800000;
    return *(f32*)&bits;
}
extern void* gMsgMgr;
extern char lbl_8048FBD0[];
extern "C" s8* getStringPtr__10J2DTextBoxCFv(void* self);
extern "C" void PaneState_MoveFromCenter(void* state, f32 x, f32 y);
extern "C" u32 Pad_IsTriggered(void* pad, s32 mask, s32 a);
extern "C" void PlayMenuSound(void* mgr, u32 p, s32 v);
extern void* gSoundMgr;
extern void* gPadState;
// Loads message `messageIndex` from the BMG text file ("gc_four_swords_text_e.bmg")
// in the message archive (gGameContext + 0xa8), copies it into `dst` (preserving
// Shift-JIS lead/trail byte pairs via JUTFont::isLeadByte), and expands BMG 0x1a
// group-3 numeric tag escapes (0/3 or 0/4) to the decimal digits of `number`.
extern "C" void ConfirmMenu_FormatMessage(void* unused, s8* dst, s32 messageIndex, s32 number) {
    enum {
        BMG_WILDCARD_TYPE = 0x3f3f3f3f, // '????'
        BMG_HEADER_SIZE = 0x20,
        BMG_DAT1_HEADER_SIZE = 8,
        BMG_ESCAPE_CHAR = 0x1a,
        BMG_GROUP_NUMBER = 3,
        BMG_TAG_NUM_A = 3,
        BMG_TAG_NUM_B = 4
    };
    u8* bmgFile = (u8*)(*(JKRArchive**)((u8*)gGameContext + GAME_CONTEXT_OFFSET(0xa8)))->getResource(BMG_WILDCARD_TYPE, lbl_8048FBD0);
    MsgInfoBlock_80443B0C* inf1 = (MsgInfoBlock_80443B0C*)(bmgFile + BMG_HEADER_SIZE);
    s8* text = (s8*)inf1 + inf1->size + inf1->entries[messageIndex].offset + BMG_DAT1_HEADER_SIZE;
    s32 readPos = 0;
    s32 writePos = 0;
    s8 ch;
    while ((ch = text[readPos]) != 0) {
        s8* cur = &text[readPos];
        if (ch == BMG_ESCAPE_CHAR) {
            if (cur[2] == BMG_GROUP_NUMBER && ((cur[3] == 0 && cur[4] == BMG_TAG_NUM_A) || (cur[3] == 0 && cur[4] == BMG_TAG_NUM_B))) {
                s32 remainder = number;
                s32 digit;
                if (number >= 10000) {
                    digit = remainder / 10000;
                    remainder %= 10000;
                    dst[writePos++] = digit + '0';
                }
                if (number >= 1000) {
                    digit = remainder / 1000;
                    remainder %= 1000;
                    dst[writePos++] = digit + '0';
                }
                if (number >= 100) {
                    digit = remainder / 100;
                    remainder %= 100;
                    dst[writePos++] = digit + '0';
                }
                if (number >= 10) {
                    digit = remainder / 10;
                    remainder %= 10;
                    dst[writePos++] = digit + '0';
                }
                dst[writePos++] = remainder + '0';
            }
            readPos += cur[1];
        } else {
            dst[writePos] = ch;
            readPos++;
            writePos++;
            if ((*(JUTFont**)((u8*)gMsgMgr + MSG_FONT_OFFSET))->isLeadByte(*cur & 0xff)) {
                dst[writePos++] = text[readPos++];
            }
        }
    }
    dst[writePos] = ch;
}

// The confirmation menu; byte 0x4d is its state, an index into lbl_804B1B30.
struct T804446A4 {
    void fn_80443D5C();
    void fn_80443DAC();
    void fn_80444590();
    void fn_804445E0();
};

void T804446A4::fn_80443D5C() {
    u8* p = (u8*)this;
    if (PaneState_SlideY(*(void**)(p + 8), 10, 0, lbl_80543D78, lbl_80543D7C)) {
        p[0x4d] = 4;
    }
}

extern "C" void fn_80443DAC__9T804446A4Fv(u8* this_) {
    s32 i;
    if (Pad_IsTriggered(gPadState, 4, -1) != 0) {
        if (this_[0x4c] == 0) {
            this_[0x4c] = 1;
            ((J2DTextBox*)(*(J2DScreen**)(this_ + 4))->search(0x546d6d3033ULL))->setBlackWhite(*(JUtility::TColor*)(this_ + 0x38), *(JUtility::TColor*)(this_ + 0x3c));
            ((J2DTextBox*)(*(J2DScreen**)(this_ + 4))->search(0x546d6d3035ULL))->setBlackWhite(*(JUtility::TColor*)(this_ + 0x30), *(JUtility::TColor*)(this_ + 0x34));
            for (i = 0; i < 6; i++) {
                PaneState_MoveFromCenter(*(void**)(this_ + 0x10 + i * 4), 0.0f, 0.0f);
            }
            for (i = 0; i < 2; i++) {
                PaneState_MoveFromCenter(*(void**)(this_ + 0x28 + i * 4), 0.0f, 0.0f);
            }
            PlayMenuSound(gSoundMgr, 0, -1);
        }
    } else if (Pad_IsTriggered(gPadState, 8, -1) != 0) {
        if (this_[0x4c] == 1) {
            this_[0x4c] = 0;
            ((J2DTextBox*)(*(J2DScreen**)(this_ + 4))->search(0x546d6d3033ULL))->setBlackWhite(*(JUtility::TColor*)(this_ + 0x30), *(JUtility::TColor*)(this_ + 0x34));
            ((J2DTextBox*)(*(J2DScreen**)(this_ + 4))->search(0x546d6d3035ULL))->setBlackWhite(*(JUtility::TColor*)(this_ + 0x38), *(JUtility::TColor*)(this_ + 0x3c));
            for (i = 0; i < 6; i++) {
                PaneState_MoveFromCenter(*(void**)(this_ + 0x10 + i * 4), 0.0f, *(f32*)(this_ + 0x40));
            }
            for (i = 0; i < 2; i++) {
                PaneState_MoveFromCenter(*(void**)(this_ + 0x28 + i * 4), 0.0f, *(f32*)(this_ + 0x40));
            }
            PlayMenuSound(gSoundMgr, 0, -1);
        }
    } else if (Pad_IsTriggered(gPadState, 0x1100, -1) != 0) {
        *(u16*)(*(u8**)(this_ + 0x8) + 0x22) = 0;
        this_[0x4d] = 3;
        if (this_[0x4c] == 0) {
            PlayMenuSound(gSoundMgr, 0xb, -1);
        } else {
            PlayMenuSound(gSoundMgr, 0xc, -1);
        }
    } else if (Pad_IsTriggered(gPadState, 0x200, -1) != 0) {
        this_[0x4c] = 1;
        ((J2DTextBox*)(*(J2DScreen**)(this_ + 4))->search(0x546d6d3033ULL))->setBlackWhite(*(JUtility::TColor*)(this_ + 0x38), *(JUtility::TColor*)(this_ + 0x3c));
        ((J2DTextBox*)(*(J2DScreen**)(this_ + 4))->search(0x546d6d3035ULL))->setBlackWhite(*(JUtility::TColor*)(this_ + 0x30), *(JUtility::TColor*)(this_ + 0x34));
        for (i = 0; i < 6; i++) {
            PaneState_MoveFromCenter(*(void**)(this_ + 0x10 + i * 4), 0.0f, 0.0f);
        }
        for (i = 0; i < 2; i++) {
            PaneState_MoveFromCenter(*(void**)(this_ + 0x28 + i * 4), 0.0f, 0.0f);
        }
        *(u16*)(*(u8**)(this_ + 0x8) + 0x22) = 0;
        this_[0x4d] = 3;
        PlayMenuSound(gSoundMgr, 0xc, -1);
    }
    if (--*(s32*)(this_ + 0x48) <= 0) {
        *(s32*)(this_ + 0x48) = (s32)(lbl_80543D70 * (Tu80443B0C_randf() - lbl_80543D74)) + 10;
        if ((*(J2DScreen**)(this_ + 4))->search(0x506f6375723031ULL)->isVisible()) {
            (*(J2DScreen**)(this_ + 4))->search(0x506f6375723031ULL)->hide();
            (*(J2DScreen**)(this_ + 4))->search(0x506f6375723032ULL)->hide();
            (*(J2DScreen**)(this_ + 4))->search(0x506f6375723033ULL)->show();
            (*(J2DScreen**)(this_ + 4))->search(0x506f6375723034ULL)->show();
            (*(J2DScreen**)(this_ + 4))->search(0x506f6375723035ULL)->hide();
            (*(J2DScreen**)(this_ + 4))->search(0x506f6375723036ULL)->hide();
        } else if ((*(J2DScreen**)(this_ + 4))->search(0x506f6375723033ULL)->isVisible()) {
            (*(J2DScreen**)(this_ + 4))->search(0x506f6375723031ULL)->hide();
            (*(J2DScreen**)(this_ + 4))->search(0x506f6375723032ULL)->hide();
            (*(J2DScreen**)(this_ + 4))->search(0x506f6375723033ULL)->hide();
            (*(J2DScreen**)(this_ + 4))->search(0x506f6375723034ULL)->hide();
            (*(J2DScreen**)(this_ + 4))->search(0x506f6375723035ULL)->show();
            (*(J2DScreen**)(this_ + 4))->search(0x506f6375723036ULL)->show();
        } else {
            (*(J2DScreen**)(this_ + 4))->search(0x506f6375723031ULL)->show();
            (*(J2DScreen**)(this_ + 4))->search(0x506f6375723032ULL)->show();
            (*(J2DScreen**)(this_ + 4))->search(0x506f6375723033ULL)->hide();
            (*(J2DScreen**)(this_ + 4))->search(0x506f6375723034ULL)->hide();
            (*(J2DScreen**)(this_ + 4))->search(0x506f6375723035ULL)->hide();
            (*(J2DScreen**)(this_ + 4))->search(0x506f6375723036ULL)->hide();
        }
    }
}

extern const f32 lbl_80543D80;
extern const f32 sConfirmMenuHiddenY;
void T804446A4::fn_80444590() {
    u8* p = (u8*)this;
    if (PaneState_SlideY(*(void**)(p + 8), 5, 0, lbl_80543D80, lbl_80543D78)) {
        p[0x4d] = 2;
    }
}

void T804446A4::fn_804445E0() {
    u8* p = (u8*)this;
    u8* obj = *(u8**)(p + 0xc);
    PaneState_FadeAlpha(obj, 0x10, 0, obj[0x28]);
    if (PaneState_SlideY(*(void**)(p + 8), 0x10, 0, sConfirmMenuHiddenY, lbl_80543D80)) {
        *(s16*)(*(u8**)(p + 8) + 0x22) = 0;
        p[0x4d] = 1;
    }
}

extern "C" void fn_80444650(void* this_) {
    char* p = (char*)this_;
    if (*(u8*)(p + 0x4d) != 4) {
        Graphics_SetOrthoPort(gGraphicsMgr);
        ((J2DScreen*)*(void**)(p + 0x4))->draw(lbl_80543D78, lbl_80543D78, (const J2DGrafContext*)((void**)gGraphicsMgr)[4]);
    }
}

struct T804446A4;
struct Slot0 {
    virtual void slot0(s32 arg);
};

struct T80444A24 {
    u8 pad0[0x10];
    Slot0* a[6];
    Slot0* b[2];
};

typedef void (T804446A4::*PMF804446A4)();
PMF804446A4 lbl_804B1B30[4] = {
    &T804446A4::fn_804445E0,
    &T804446A4::fn_80444590,
    &T804446A4::fn_80443DAC,
    &T804446A4::fn_80443D5C,
};
extern "C" bool ConfirmMenu_Update(T804446A4* this_) {
    u8 state = *(u8*)((char*)this_ + 0x4d);
    if (state != 4) {
        (this_->*lbl_804B1B30[state])();
        return false;
    }
    return true;
}

// Opens the confirmation menu for `number`: fills text boxes Tmm01-Tmm06 with messages
// 0x241-0x243 showing it, moves the window off screen (state 0 slides it in), selects the
// first choice (Tmm03 highlighted, Tmm05 not) and restarts the blinking cursor's timer.
extern "C" void ConfirmMenu_Open(u8* menu, s32 number)
{
    s32 i;
    *(s32*)(menu + 0x44) = number;

    ConfirmMenu_FormatMessage(menu, (s8*)((J2DTextBox*)(*(J2DScreen**)(menu + 4))->search('Tmm01'))->getStringPtr(), 0x241, number);
    ConfirmMenu_FormatMessage(menu, (s8*)((J2DTextBox*)(*(J2DScreen**)(menu + 4))->search('Tmm02'))->getStringPtr(), 0x241, number);
    ConfirmMenu_FormatMessage(menu, (s8*)((J2DTextBox*)(*(J2DScreen**)(menu + 4))->search('Tmm03'))->getStringPtr(), 0x242, number);
    ConfirmMenu_FormatMessage(menu, (s8*)((J2DTextBox*)(*(J2DScreen**)(menu + 4))->search('Tmm04'))->getStringPtr(), 0x242, number);
    ConfirmMenu_FormatMessage(menu, (s8*)((J2DTextBox*)(*(J2DScreen**)(menu + 4))->search('Tmm05'))->getStringPtr(), 0x243, number);
    ConfirmMenu_FormatMessage(menu, (s8*)((J2DTextBox*)(*(J2DScreen**)(menu + 4))->search('Tmm06'))->getStringPtr(), 0x243, number);

    PaneState_MoveFromCenter(*(void**)(menu + 8), lbl_80543D78, sConfirmMenuHiddenY);
    *(u16*)(*(u8**)(menu + 8) + 0x22) = 0;
    (*(J2DPane**)(*(u8**)(menu + 0xc) + 4))->setAlpha(0);
    *(u16*)(*(u8**)(menu + 0xc) + 0x26) = 0;
    *(u8*)(*(u8**)(*(u8**)(menu + 0x10) + 4) + 0xb0) = 1;
    *(u8*)(*(u8**)(*(u8**)(menu + 0x14) + 4) + 0xb0) = 1;

    *(s32*)(menu + 0x48) = (s32)(11.0f * (Tu80443B0C_randf() - 1.0f)) + 10; // 10-20 frames
    menu[0x4c] = 0; // selected choice

    ((J2DTextBox*)(*(J2DScreen**)(menu + 4))->search('Tmm03'))->setBlackWhite(*(JUtility::TColor*)(menu + 0x30), *(JUtility::TColor*)(menu + 0x34));
    ((J2DTextBox*)(*(J2DScreen**)(menu + 4))->search('Tmm05'))->setBlackWhite(*(JUtility::TColor*)(menu + 0x38), *(JUtility::TColor*)(menu + 0x3c));
    for (i = 0; i < 6; i++) {
        PaneState_MoveFromCenter(*(void**)(menu + 0x10 + i * 4), lbl_80543D78, *(f32*)(menu + 0x40));
    }
    for (i = 0; i < 2; i++) {
        PaneState_MoveFromCenter(*(void**)(menu + 0x28 + i * 4), lbl_80543D78, *(f32*)(menu + 0x40));
    }
    menu[0x4d] = 0; // state: slide in
}

extern "C" void* fn_80444A24(T80444A24* this_, s16 flag) {
    if (this_ != 0) {
        *(void**)this_ = lbl_804B1B60;
        void* p1 = *(void**)((u8*)this_ + 0x4);
        if (p1 != 0) {
            ((Slot0*)p1)->slot0(1);
        }
        *(void**)((u8*)this_ + 0x4) = 0;
        void* p2 = *(void**)((u8*)this_ + 0x8);
        if (p2 != 0) {
            ((Slot0*)p2)->slot0(1);
        }
        *(void**)((u8*)this_ + 0x8) = 0;
        void* p3 = *(void**)((u8*)this_ + 0xc);
        if (p3 != 0) {
            ((Slot0*)p3)->slot0(1);
        }
        *(void**)((u8*)this_ + 0xc) = 0;
        for (int i = 0; i < 6; i++) {
            if (this_->a[i] != 0) {
                this_->a[i]->slot0(1);
            }
            this_->a[i] = 0;
        }
        for (int i = 0; i < 2; i++) {
            if (this_->b[i] != 0) {
                this_->b[i]->slot0(1);
            }
            this_->b[i] = 0;
        }
        if (flag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

extern "C" void* __nw__FUl(u32 size);
extern "C" void PaneState_Init(void* a, void* b);
extern u8 gGameSharedState[];
extern "C" const char lbl_8048FBEC[];
extern "C" void* lbl_804AF86C[];
extern const f32 lbl_80543D70;
extern const f32 lbl_80543D74;
struct MenuPane80444B68 {
    MenuPane80444B68() { vtable = lbl_804AF86C; }
    MenuPane80444B68(MenuPane80444B68** slot, J2DScreen** screen, u64 tag, bool move) {
        vtable = lbl_804AF86C;
        *slot = this;
        PaneState_Init(*slot, (*screen)->search(tag));
        if (move) PaneState_MoveFromCenter(*slot, lbl_80543D78, sConfirmMenuHiddenY);
    }
    void init() { vtable = lbl_804AF86C; }
    void* vtable;
    J2DPane* pane;
    u8 pad[0x24];
};
struct Menu80444B68 {
    void* vtable;
    J2DScreen* screen;
    MenuPane80444B68* panes[10];
    JUtility::TColor colors[4];
    f32 delta;
    s32 number;
    s32 timer;
    u8 flag;
    u8 state;
};
extern "C" void* fn_80444B68(void* this_) {
    u8* self = (u8*)this_;
    Menu80444B68* menu = (Menu80444B68*)this_;
    void* p;
    void* font;
    void* tb;
    f32 base;
    u32 bits;

    *(void**)self = lbl_804B1B60;
    *(s32*)(self + 0x30) = -1;
    *(s32*)(self + 0x34) = -1;
    *(s32*)(self + 0x38) = -1;
    *(s32*)(self + 0x3c) = -1;

    *(J2DScreen**)(self + 4) = new J2DScreen;
    menu->screen->setPriority(lbl_8048FBEC, 0x1100000, *(JKRArchive**)(gGameSharedState + SHARED_STATE_OFFSET(0x34)));

    p = new MenuPane80444B68;
    menu->panes[0] = (MenuPane80444B68*)p;
    PaneState_Init(menu->panes[0], menu->screen->search(0x004e646174613031ULL));
    PaneState_MoveFromCenter(*(void**)(self + 8), lbl_80543D78, sConfirmMenuHiddenY);
    *(u16*)(*(u8**)(self + 8) + 0x22) = 0;

    p = new MenuPane80444B68;
    menu->panes[1] = (MenuPane80444B68*)p;
    PaneState_Init(menu->panes[1], menu->screen->search(0x000050626c61636bULL));
    tb = *(void**)(*(u8**)(self + 0xc) + 4);
    ((J2DPane*)tb)->setAlpha(0);
    *(u16*)(*(u8**)(self + 0xc) + 0x26) = 0;

    p = new MenuPane80444B68;
    menu->panes[2] = (MenuPane80444B68*)p;
    PaneState_Init(menu->panes[2], menu->screen->search(0x00506f6375723031ULL));
    p = new MenuPane80444B68;
    menu->panes[3] = (MenuPane80444B68*)p;
    PaneState_Init(menu->panes[3], menu->screen->search(0x00506f6375723032ULL));
    p = new MenuPane80444B68;
    menu->panes[4] = (MenuPane80444B68*)p;
    PaneState_Init(menu->panes[4], menu->screen->search(0x00506f6375723033ULL));
    p = new MenuPane80444B68;
    menu->panes[5] = (MenuPane80444B68*)p;
    PaneState_Init(menu->panes[5], menu->screen->search(0x00506f6375723034ULL));
    p = new MenuPane80444B68;
    menu->panes[6] = (MenuPane80444B68*)p;
    PaneState_Init(menu->panes[6], menu->screen->search(0x00506f6375723035ULL));
    p = new MenuPane80444B68;
    menu->panes[7] = (MenuPane80444B68*)p;
    PaneState_Init(menu->panes[7], menu->screen->search(0x00506f6375723036ULL));
    p = new MenuPane80444B68;
    menu->panes[8] = (MenuPane80444B68*)p;
    PaneState_Init(menu->panes[8], menu->screen->search(0x0050746375723032ULL));
    p = new MenuPane80444B68;
    menu->panes[9] = (MenuPane80444B68*)p;
    PaneState_Init(menu->panes[9], menu->screen->search(0x0050746375723034ULL));

    *(u8*)(*(u8**)(*(u8**)(self + 0x10) + 4) + 0xb0) = 0;
    *(u8*)(*(u8**)(*(u8**)(self + 0x14) + 4) + 0xb0) = 0;
    *(u8*)(*(u8**)(*(u8**)(self + 0x18) + 4) + 0xb0) = 0;
    *(u8*)(*(u8**)(*(u8**)(self + 0x1c) + 4) + 0xb0) = 0;
    *(u8*)(*(u8**)(*(u8**)(self + 0x20) + 4) + 0xb0) = 0;
    *(u8*)(*(u8**)(*(u8**)(self + 0x24) + 4) + 0xb0) = 0;

    font = *(void**)((u8*)gMsgMgr + MSG_FONT_OFFSET);
    menu->colors[0] = ((J2DTextBox*)menu->screen->search(0x000000546d6d3035ULL))->getBlack();

    font = *(void**)((u8*)gMsgMgr + MSG_FONT_OFFSET);
    menu->colors[1] = ((J2DTextBox*)menu->screen->search(0x000000546d6d3035ULL))->getWhite();

    font = *(void**)((u8*)gMsgMgr + MSG_FONT_OFFSET);
    menu->colors[2] = ((J2DTextBox*)menu->screen->search(0x000000546d6d3033ULL))->getBlack();

    font = *(void**)((u8*)gMsgMgr + MSG_FONT_OFFSET);
    menu->colors[3] = ((J2DTextBox*)menu->screen->search(0x000000546d6d3033ULL))->getWhite();

    font = *(void**)((u8*)gMsgMgr + MSG_FONT_OFFSET);
    tb = menu->screen->search(0x000000546d6d3031ULL);
    ((J2DTextBox*)tb)->setFont((JUTFont*)font);
    font = *(void**)((u8*)gMsgMgr + MSG_FONT_OFFSET);
    tb = menu->screen->search(0x000000546d6d3032ULL);
    ((J2DTextBox*)tb)->setFont((JUTFont*)font);
    font = *(void**)((u8*)gMsgMgr + MSG_FONT_OFFSET);
    tb = menu->screen->search(0x000000546d6d3033ULL);
    ((J2DTextBox*)tb)->setFont((JUTFont*)font);
    font = *(void**)((u8*)gMsgMgr + MSG_FONT_OFFSET);
    tb = menu->screen->search(0x000000546d6d3034ULL);
    ((J2DTextBox*)tb)->setFont((JUTFont*)font);
    font = *(void**)((u8*)gMsgMgr + MSG_FONT_OFFSET);
    tb = menu->screen->search(0x000000546d6d3035ULL);
    ((J2DTextBox*)tb)->setFont((JUTFont*)font);
    font = *(void**)((u8*)gMsgMgr + MSG_FONT_OFFSET);
    tb = menu->screen->search(0x000000546d6d3036ULL);
    ((J2DTextBox*)tb)->setFont((JUTFont*)font);

    font = *(void**)((u8*)gMsgMgr + MSG_FONT_OFFSET);
    tb = menu->screen->search(0x000000546d6d3035ULL);
    base = *(f32*)((u8*)((J2DPane*)tb)->getBounds() + 4);
    font = *(void**)((u8*)gMsgMgr + MSG_FONT_OFFSET);
    tb = menu->screen->search(0x000000546d6d3033ULL);
    *(f32*)(self + 0x40) = *(f32*)((u8*)((J2DPane*)tb)->getBounds() + 4) - base;
    *(s32*)(self + 0x44) = 0;

    *(s32*)(self + 0x48) = (s32)(lbl_80543D70 * (Tu80443B0C_randf() - lbl_80543D74)) + 10;
    self[0x4c] = 0;
    self[0x4d] = 0;
    return this_;
}

// Emits this TU's __sinit (__sinit_tu_80443B0C_cpp): the guarded construction
// of JAudio's shared JASMemPool singletons, written by the compiler.
#include "JSystem/JAudio/JASFakeMatchFSA.h"
