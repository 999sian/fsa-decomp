// TU 0x803a60e4-0x803a85e4.
// Function bodies adapted from EverydaySimpleDev/FSA-Decomp (CC0), commit 09725c3.
// Remaining functions of this TU are not yet decompiled.
#include "types.h"
#include "JSystem/JFramework/JFWDisplay.h"
#include "JSystem/J2D/J2DScreen.h"
#include "Game/OptionMenu.h"
#include "Game/PaneState.h"
#include "Game/RegionalOffsets.h"

extern void* gGameContext;
extern "C" void PaneState_MoveFromCenter(void* a, f32 b, f32 c);
extern f32 lbl_8054335C;
extern f32 lbl_80543360;
extern f32 lbl_80543364;
extern char lbl_80476168[];
extern void* lbl_804AF86C[];
extern void* gMsgMgr;
#pragma pool_data on
const char optionLayoutData[12] = "option.blo";
const char optionConfirmTexture[20] = "kk_kettei_01.bti";
const char optionBackTexture[24] = "kk_modoru_01.bti";
#pragma pool_data reset
static inline void optionSetFont(J2DScreen* screen,u64 key,JUTFont* font) {
    ((J2DTextBox*)screen->search(key))->setFont(font);
}
extern void* lbl_8053AED8;
extern "C" void* GetSharedArchiveResource(u32 a, char* b);
extern "C" void fn_80440D78(void* a, void* b);
extern "C" void fn_80440CE4(void* a, void* b);
extern "C" void PaneState_Init(void* a, void* b);
extern "C" void* __nw__FUl(u32 size);
extern "C" void FormatMessageAndMeasure(char* a, s32 b, int c, int d, int e);
static inline void fn_803A7898_child(char* p, s32 off, u64 key) {
    void* obj = __nw__FUl(0x2c);
    if (obj != 0) {
        *(void**)obj = lbl_804AF86C;
    }
    *(void**)(p + off) = obj;
    J2DPane* found = (*(J2DScreen**)(p + 0x4))->search(key);
    PaneState_Init(*(void**)(p + off), found);
}

// ---- from src/Game/Dtor_lbl804AF860_803A7708.cpp ----
// fn_803A7708 - actor@lbl_804AF860's destructor. Calls getTotalFreeSize__7JKRHeapFv on
// a manager sub-object (gGameSharedState->0x8), then releases 8 embedded
// sub-objects (this->0x4/0x8, a 6-element array at this->0xc-0x20,
// then this->0x24/0x28/0x2c/0x30) via own vtable slot 0 (byte offset
// 0x8), clearing each afterward. Zeroes the global lbl_8053AD90, then
// conditionally forwards to __dl__FPv. See
// [[reference_fsa_virtual_dispatch_codegen_trick]] for why the
// releases go through a real `virtual` member rather than a manual
// cast.
extern "C" void getTotalFreeSize__7JKRHeapFv(void* p);
extern "C" void __dl__FPv(void* this_);
extern void* lbl_804AF860[];
extern u8 gGameSharedState[];
extern char* lbl_8053AD90;

struct Slot0 {
    virtual void slot0(s32 arg);
};

extern "C" void* fn_803A7708(void* this_, s16 flag) {
    if (this_ != 0) {
        *(void**)this_ = lbl_804AF860;
        void* mgr = *(void**)((u8*)gGameSharedState + 0x8);
        getTotalFreeSize__7JKRHeapFv(mgr);
        void* p;
        p = *(void**)((char*)this_ + 0x4);
        if (p != 0) { ((Slot0*)p)->slot0(1); }
        *(void**)((char*)this_ + 0x4) = 0;
        p = *(void**)((char*)this_ + 0x8);
        if (p != 0) { ((Slot0*)p)->slot0(1); }
        *(void**)((char*)this_ + 0x8) = 0;
        for (s32 i = 0; i < 6; i++) {
            void* q = *(void**)((char*)this_ + 0xc + 4 * i);
            if (q != 0) { ((Slot0*)q)->slot0(1); }
            *(void**)((char*)this_ + 0xc + 4 * i) = 0;
        }
        p = *(void**)((char*)this_ + 0x24);
        if (p != 0) { ((Slot0*)p)->slot0(1); }
        *(void**)((char*)this_ + 0x24) = 0;
        p = *(void**)((char*)this_ + 0x28);
        if (p != 0) { ((Slot0*)p)->slot0(1); }
        *(void**)((char*)this_ + 0x28) = 0;
        p = *(void**)((char*)this_ + 0x2c);
        if (p != 0) { ((Slot0*)p)->slot0(1); }
        *(void**)((char*)this_ + 0x2c) = 0;
        p = *(void**)((char*)this_ + 0x30);
        if (p != 0) { ((Slot0*)p)->slot0(1); }
        *(void**)((char*)this_ + 0x30) = 0;
        lbl_8053AD90 = 0;
        if (flag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

extern "C" char* fn_803A7898(char* p) {
    *(void**)p = lbl_804AF860;
    getTotalFreeSize__7JKRHeapFv(*(void**)((u8*)gGameSharedState + 0x8));
    J2DScreen* scr = new J2DScreen();
    *(J2DScreen**)(p + 0x4) = scr;
    (*(J2DScreen**)(p + 4))->setPriority(optionLayoutData, 0x1100000, *(JKRArchive**)((u8*)gGameSharedState + 0x2c));
    fn_803A7898_child(p, 0x8, 0x506f7062626b3033ULL);
    fn_803A7898_child(p, 0xc, 0x506f6375723031ULL);
    fn_803A7898_child(p, 0x10, 0x506f6375723032ULL);
    fn_803A7898_child(p, 0x14, 0x506f6375723033ULL);
    fn_803A7898_child(p, 0x18, 0x506f6375723034ULL);
    fn_803A7898_child(p, 0x1c, 0x506f6375723035ULL);
    fn_803A7898_child(p, 0x20, 0x506f6375723036ULL);
    fn_803A7898_child(p, 0x24, 0x5061723031ULL);
    fn_803A7898_child(p, 0x28, 0x5061723032ULL);
    fn_803A7898_child(p, 0x2c, 0x4e646174613033ULL);
    fn_803A7898_child(p, 0x30, 0x50746f7062623037ULL);
    *(void**)(p + 0x34) = *(void**)((u8*)lbl_8053AED8 + 0x8);
    void* confirmTexture=GetSharedArchiveResource(0x54494d47, (char*)optionConfirmTexture);
    fn_80440D78(lbl_8053AED8,confirmTexture);
    fn_80440CE4(lbl_8053AED8, GetSharedArchiveResource(0x54494d47, (char*)optionBackTexture));
    optionSetFont(*(J2DScreen**)(p+4),0x5473693031ULL,*(JUTFont**)((u8*)gMsgMgr+0x154));
    optionSetFont(*(J2DScreen**)(p+4),0x5473693032ULL,*(JUTFont**)((u8*)gMsgMgr+0x154));
    optionSetFont(*(J2DScreen**)(p+4),0x54736f3031ULL,*(JUTFont**)((u8*)gMsgMgr+0x154));
    optionSetFont(*(J2DScreen**)(p+4),0x54736f3032ULL,*(JUTFont**)((u8*)gMsgMgr+0x154));
    FormatMessageAndMeasure(((J2DTextBox*)(*(J2DScreen**)(p + 0x4))->search(0x54736f3031ULL))->getStringPtr(), 0x97, 0, 0, 0);
    FormatMessageAndMeasure(((J2DTextBox*)(*(J2DScreen**)(p + 0x4))->search(0x5473693031ULL))->getStringPtr(), 0x37, 0, 0, 0);
    (*(J2DScreen**)(p + 4))->search(0x506f6375723031ULL)->show();
    (*(J2DScreen**)(p + 4))->search(0x506f6375723032ULL)->show();
    (*(J2DScreen**)(p + 4))->search(0x506f6375723033ULL)->hide();
    (*(J2DScreen**)(p + 4))->search(0x506f6375723034ULL)->hide();
    (*(J2DScreen**)(p + 4))->search(0x506f6375723035ULL)->hide();
    (*(J2DScreen**)(p + 4))->search(0x506f6375723036ULL)->hide();
    *(s16*)(p + 0x70) = (s32)(*(J2DScreen**)(p + 0x4))->search(0x5061723031ULL)->getRotate();
    *(s16*)(p + 0x72) = (s32)(*(J2DScreen**)(p + 0x4))->search(0x5061723032ULL)->getRotate();
    f32 h1 = *(f32*)((u8*)(*(J2DScreen**)(p + 0x4))->search(0x54736f3031ULL)->getBounds() + 4);
    f32 h2 = *(f32*)((u8*)(*(J2DScreen**)(p + 0x4))->search(0x5473693031ULL)->getBounds() + 4);
    *(f32*)(p + 0x60) = h2 - h1;
    *(s32*)(p + 0x64) = 0;
    *(s16*)(p + 0x68) = 0;
    *(s16*)(p + 0x74) = -6;
    *(u8*)(p + 0x77) = gGameSharedState[0x245];
    *(u8*)(p + 0x78) = gGameSharedState[0x246];
    if (*(u8*)(p + 0x77) == 1) {
        FormatMessageAndMeasure(((J2DTextBox*)(*(J2DScreen**)(p + 0x4))->search(0x54736f3032ULL))->getStringPtr(), 0x98, 0, 0, 0);
    } else {
        FormatMessageAndMeasure(((J2DTextBox*)(*(J2DScreen**)(p + 0x4))->search(0x54736f3032ULL))->getStringPtr(), 0x99, 0, 0, 0);
    }

    if (*(u8*)(p+0x78)==1) {
        FormatMessageAndMeasure(((J2DTextBox*)(*(J2DScreen**)(p+4))->search(0x5473693032ULL))->getStringPtr(),0x38,0,0,0);
    } else {
        FormatMessageAndMeasure(((J2DTextBox*)(*(J2DScreen**)(p+4))->search(0x5473693032ULL))->getStringPtr(),0x39,0,0,0);
    }
    f32 h=(*(J2DScreen**)(p+4))->search(0x5061723031ULL)->getHeight();
    J2DPane* w=(*(J2DScreen**)(p+4))->search(0x5061723031ULL);
    (*(J2DScreen**)(p+4))->search(0x5061723031ULL)->rotate(0.5f*w->getWidth(),0.5f*h,J2DROTATE_Z,*(s16*)(p+0x70)+*(s16*)(p+0x74));
    h=(*(J2DScreen**)(p+4))->search(0x5061723032ULL)->getHeight();
    w=(*(J2DScreen**)(p+4))->search(0x5061723032ULL);
    (*(J2DScreen**)(p+4))->search(0x5061723032ULL)->rotate(0.5f*w->getWidth(),0.5f*h,J2DROTATE_Z,*(s16*)(p+0x72)+*(s16*)(p+0x74));
    {
        u8* game=(u8*)gGameContext;
        *(u32*)(game+0xb4)=*(u32*)(game+0xb4)*0x19660d+0x3c6ef35f;
        u32 bits=(*(u32*)(game+0xb4)>>9)|0x3f800000;
        *(s16*)(p+0x6a)=(s32)(11.0f*(*(f32*)&bits-1.0f))+10;
    }
    {
        u8* game=(u8*)gGameContext;
        *(u32*)(game+0xb4)=*(u32*)(game+0xb4)*0x19660d+0x3c6ef35f;
        u32 bits=(*(u32*)(game+0xb4)>>9)|0x3f800000;
        *(s16*)(p+0x6c)=(s32)(11.0f*(*(f32*)&bits-1.0f))+10;
    }
    *(s16*)(p+0x6e)=0;
    p[0x79]=0;
    p[0x7a]=10;
    ((u8*)p)[0x7b]=0xff;
    ((u8*)p)[0x7c]=0xc0;
    lbl_8053AD90=p;
    return p;
}

// Animates the left and right arrows of the options menu. While idle they tilt
// back and forth at random intervals; after a left or right press they straighten
// and the one on that side slides 5 units outwards and back over 10 frames.
extern "C" void fn_803A60E4(char* this_) {
    OptionMenu* menu = (OptionMenu*)this_;
    s16 nudge = menu->mArrowNudge;
    if (nudge == 0) {
        if (--menu->mArrowTimer > 0) {
            return;
        }
        // Next tilt in 10 to 20 frames.
        u8* game = (u8*)gGameContext;
        *(u32*)(game + GAME_RNG_SEED) = *(u32*)(game + GAME_RNG_SEED) * 0x19660d + 0x3c6ef35f;
        u32 randomBits = (*(u32*)(game + GAME_RNG_SEED) >> 9) | 0x3f800000;
        menu->mArrowTimer = (s32)(11.0f * (*(f32*)&randomBits - 1.0f)) + 10;
        if (menu->mArrowTilt == -6) {
            menu->mArrowTilt = 6;
        } else {
            menu->mArrowTilt = -6;
        }
        f32 height = menu->mScreen->search(OPTION_PANE_ARROW_LEFT)->getHeight();
        J2DPane* arrow = menu->mScreen->search(OPTION_PANE_ARROW_LEFT);
        menu->mScreen->search(OPTION_PANE_ARROW_LEFT)->rotate(0.5f * arrow->getWidth(), 0.5f * height, J2DROTATE_Z, menu->mArrowLeftAngle + menu->mArrowTilt);
        height = menu->mScreen->search(OPTION_PANE_ARROW_RIGHT)->getHeight();
        arrow = menu->mScreen->search(OPTION_PANE_ARROW_RIGHT);
        menu->mScreen->search(OPTION_PANE_ARROW_RIGHT)->rotate(0.5f * arrow->getWidth(), 0.5f * height, J2DROTATE_Z, menu->mArrowRightAngle + menu->mArrowTilt);
    } else {
        if (nudge == 1 || nudge == -1) {
            menu->mArrowTilt = 0;
            f32 height = menu->mScreen->search(OPTION_PANE_ARROW_LEFT)->getHeight();
            J2DPane* arrow = menu->mScreen->search(OPTION_PANE_ARROW_LEFT);
            menu->mScreen->search(OPTION_PANE_ARROW_LEFT)->rotate(0.5f * arrow->getWidth(), 0.5f * height, J2DROTATE_Z, menu->mArrowLeftAngle + menu->mArrowTilt);
            height = menu->mScreen->search(OPTION_PANE_ARROW_RIGHT)->getHeight();
            arrow = menu->mScreen->search(OPTION_PANE_ARROW_RIGHT);
            menu->mScreen->search(OPTION_PANE_ARROW_RIGHT)->rotate(0.5f * arrow->getWidth(), 0.5f * height, J2DROTATE_Z, menu->mArrowRightAngle + menu->mArrowTilt);
        }
        nudge = menu->mArrowNudge;
        if (nudge < 0) {
            s32 step;
            if (nudge > -5) {
                step = -nudge;
            } else {
                step = nudge + 10;
                if (nudge == -10) {
                    menu->mArrowNudge = 0;
                }
            }
            PaneState_MoveFromCenter(menu->mArrowLeft, -5.0f * (f32)(step * step) / 25.0f, menu->mRowSpacing * (f32)menu->mSelectedRow);
            if (menu->mArrowNudge != 0) {
                --menu->mArrowNudge;
            }
        } else if (nudge > 0) {
            s32 step;
            if (nudge < 5) {
                step = nudge;
            } else {
                step = 10 - nudge;
                if (nudge == 10) {
                    menu->mArrowNudge = 0;
                }
            }
            PaneState_MoveFromCenter(menu->mArrowRight, 5.0f * (f32)(step * step) / 25.0f, menu->mRowSpacing * (f32)menu->mSelectedRow);
            if (menu->mArrowNudge != 0) {
                ++menu->mArrowNudge;
            }
        }
    }
}

extern "C" s32 fn_803A65EC() {
    if (lbl_8053AD90 != 0) {
        return *(s32*)(lbl_8053AD90 + 0x80);
    }
    return 5;
}

extern f32 lbl_80543370;
extern f32 lbl_80543374;
extern "C" bool PaneState_SlideY(void* a, s32 b, s32 c, f32 d, f32 e);
extern "C" u32 Pad_IsTriggered(void* pad, u32 mask, s32 b);
extern "C" u32 Pad_IsRepeated(void* pad, u32 mask, s32 b);
extern "C" void PlayMenuSound(void* snd, s32 id, s32 b);
extern "C" void fn_804594E4(void* snd, s32 mode);
extern "C" void OSSetSoundMode(u32 mode);
extern "C" void* PlayerIndexToPadChannel(s32 a);
extern "C" u8 fn_8030A388(void* pad, void* b);
extern "C" void fn_80134CC0(void* game, s32 a);
extern void* gPadState;
extern void* gSoundMgr;
static inline void optionMoveCursors(char* p) {
    s32 i;
    for (i = 0; i < 6; i++) {
        PaneState_MoveFromCenter(*(void**)(p + 0xc + i * 4), lbl_80543370, *(f32*)(p + 0x60) * (f32)*(s32*)(p + 0x64));
    }
    *(s16*)(p + 0x6e) = 0;
    for (i = 0; i < 2; i++) {
        PaneState_MoveFromCenter(*(void**)(p + 0x24 + i * 4), lbl_80543370, *(f32*)(p + 0x60) * (f32)*(s32*)(p + 0x64));
    }
}
extern "C" void fn_803A6608(char* p) {
    *(s32*)(p + 0x80) = 5;
    if (*(u8*)(p + 0x76) == 0) {
        bool doneA = false;
        bool doneB = false;
        bool doneC = false;
        *(s16*)(p + 0x68) = *(s16*)(p + 0x68) + 1;
        if (*(s16*)(p + 0x68) > 0) {
            doneA = PaneState_SlideY(*(void**)(p + 0x8), 0x16, 0, lbl_80543374, lbl_80543370);
            for (s32 i = 0; i < 6; i++) {
                PaneState_SlideY(*(void**)(p + 0xc + i * 4), 0x16, 0, lbl_80543374, lbl_80543370);
            }
            for (s32 i = 0; i < 2; i++) {
                PaneState_SlideY(*(void**)(p + 0x24 + i * 4), 0x16, 0, lbl_80543374, lbl_80543370);
            }
            PaneState_SlideY(*(void**)(p + 0x2c), 0x16, 0, lbl_80543374, lbl_80543370);
        }
        if (*(s16*)(p + 0x68) > 0) {
            doneB = PaneState_SlideY(*(void**)(p + 0x30), 0x1a, 0, lbl_80543374, lbl_80543370);
        }
        if (*(s16*)(p + 0x68) > 10) {
            doneC = PaneState_SlideY(*(void**)(p + 0x34), 0x16, 0, lbl_80543374, lbl_80543370);
        }
        if (doneA && doneB && doneC) {
            *(u8*)(p + 0x76) = 1;
        }
        return;
    }
    if (Pad_IsTriggered(gPadState, 0x1100, 1)) {
        gGameSharedState[0x245] = *(u8*)(p + 0x77);
        gGameSharedState[0x246] = *(u8*)(p + 0x78);
        *(s32*)(p + 0x80) = 2;
        PlayMenuSound(gSoundMgr, 0xb, -1);
    } else if (Pad_IsTriggered(gPadState, 0x200, 1)) {
        if (gGameSharedState[0x245] == 1) {
            fn_804594E4(gSoundMgr, 1);
            OSSetSoundMode(1);
        } else {
            fn_804594E4(gSoundMgr, 0);
            OSSetSoundMode(0);
        }
        *(s32*)(p + 0x80) = 2;
        PlayMenuSound(gSoundMgr, 0xc, -1);
    } else if (Pad_IsRepeated(gPadState, 4, 1)) {
        PlayMenuSound(gSoundMgr, 0x26, -1);
        *(s32*)(p + 0x64) = *(s32*)(p + 0x64) + 1;
        if (*(s32*)(p + 0x64) > 1) {
            *(s32*)(p + 0x64) = 0;
        }
        optionMoveCursors(p);
    } else if (Pad_IsRepeated(gPadState, 8, 1)) {
        PlayMenuSound(gSoundMgr, 0x26, -1);
        *(s32*)(p + 0x64) = *(s32*)(p + 0x64) - 1;
        if (*(s32*)(p + 0x64) < 0) {
            *(s32*)(p + 0x64) = 1;
        }
        optionMoveCursors(p);
    } else if (Pad_IsRepeated(gPadState, 1, 1)) {
        PlayMenuSound(gSoundMgr, 0x26, -1);
        *(s16*)(p + 0x6e) = -1;
        if (*(s32*)(p + 0x64) == 0) {
            if (*(u8*)(p + 0x77) == 1) {
                *(u8*)(p + 0x77) = 0;
                FormatMessageAndMeasure(((J2DTextBox*)(*(J2DScreen**)(p + 0x4))->search(0x54736f3032ULL))->getStringPtr(), 0x99, 0, 0, 0);
                fn_804594E4(gSoundMgr, 0);
                PlayMenuSound(gSoundMgr, 0x43, -1);
                OSSetSoundMode(0);
            } else {
                *(u8*)(p + 0x77) = 1;
                FormatMessageAndMeasure(((J2DTextBox*)(*(J2DScreen**)(p + 0x4))->search(0x54736f3032ULL))->getStringPtr(), 0x98, 0, 0, 0);
                fn_804594E4(gSoundMgr, 1);
                PlayMenuSound(gSoundMgr, 0x43, -1);
                OSSetSoundMode(1);
            }
        } else {
            if (*(u8*)(p + 0x78) == 1) {
                *(u8*)(p + 0x78) = 0;
                FormatMessageAndMeasure(((J2DTextBox*)(*(J2DScreen**)(p + 0x4))->search(0x5473693032ULL))->getStringPtr(), 0x39, 0, 0, 0);
                if (fn_8030A388(gPadState, PlayerIndexToPadChannel(0))) {
                    fn_80134CC0(gGameContext, 0);
                }
            } else {
                *(u8*)(p + 0x78) = 1;
                FormatMessageAndMeasure(((J2DTextBox*)(*(J2DScreen**)(p + 0x4))->search(0x5473693032ULL))->getStringPtr(), 0x38, 0, 0, 0);
                if (fn_8030A388(gPadState, PlayerIndexToPadChannel(0))) {
                    fn_80134CC0(gGameContext, 0x1e);
                }
            }
        }
    } else if (Pad_IsRepeated(gPadState, 2, 1)) {
        PlayMenuSound(gSoundMgr, 0x26, -1);
        *(s16*)(p + 0x6e) = 1;
        if (*(s32*)(p + 0x64) == 0) {
            if (*(u8*)(p + 0x77) == 1) {
                *(u8*)(p + 0x77) = 0;
                FormatMessageAndMeasure(((J2DTextBox*)(*(J2DScreen**)(p + 0x4))->search(0x54736f3032ULL))->getStringPtr(), 0x99, 0, 0, 0);
                fn_804594E4(gSoundMgr, 0);
                PlayMenuSound(gSoundMgr, 0x43, -1);
                OSSetSoundMode(0);
            } else {
                *(u8*)(p + 0x77) = 1;
                FormatMessageAndMeasure(((J2DTextBox*)(*(J2DScreen**)(p + 0x4))->search(0x54736f3032ULL))->getStringPtr(), 0x98, 0, 0, 0);
                fn_804594E4(gSoundMgr, 1);
                PlayMenuSound(gSoundMgr, 0x43, -1);
                OSSetSoundMode(1);
            }
        } else {
            if (*(u8*)(p + 0x78) == 1) {
                *(u8*)(p + 0x78) = 0;
                FormatMessageAndMeasure(((J2DTextBox*)(*(J2DScreen**)(p + 0x4))->search(0x5473693032ULL))->getStringPtr(), 0x39, 0, 0, 0);
                if (fn_8030A388(gPadState, PlayerIndexToPadChannel(0))) {
                    fn_80134CC0(gGameContext, 0);
                }
            } else {
                *(u8*)(p + 0x78) = 1;
                FormatMessageAndMeasure(((J2DTextBox*)(*(J2DScreen**)(p + 0x4))->search(0x5473693032ULL))->getStringPtr(), 0x38, 0, 0, 0);
                if (fn_8030A388(gPadState, PlayerIndexToPadChannel(0))) {
                    fn_80134CC0(gGameContext, 0x1e);
                }
            }
        }
    }
    if (--*(s16*)(p + 0x6a) <= 0) {
        u8* game = (u8*)gGameContext;
        *(u32*)(game + 0xb4) = *(u32*)(game + 0xb4) * 0x19660d + 0x3c6ef35f;
        u32 bits = (*(u32*)(game + 0xb4) >> 9) | 0x3f800000;
        *(s16*)(p + 0x6a) = (s32)(11.0f * (*(f32*)&bits - 1.0f)) + 10;
        if ((*(J2DScreen**)(p + 0x4))->search(0x506f6375723031ULL)->isVisible()) {
            (*(J2DScreen**)(p + 0x4))->search(0x506f6375723031ULL)->hide();
            (*(J2DScreen**)(p + 0x4))->search(0x506f6375723032ULL)->hide();
            (*(J2DScreen**)(p + 0x4))->search(0x506f6375723033ULL)->show();
            (*(J2DScreen**)(p + 0x4))->search(0x506f6375723034ULL)->show();
            (*(J2DScreen**)(p + 0x4))->search(0x506f6375723035ULL)->hide();
            (*(J2DScreen**)(p + 0x4))->search(0x506f6375723036ULL)->hide();
        } else if ((*(J2DScreen**)(p + 0x4))->search(0x506f6375723033ULL)->isVisible()) {
            (*(J2DScreen**)(p + 0x4))->search(0x506f6375723031ULL)->hide();
            (*(J2DScreen**)(p + 0x4))->search(0x506f6375723032ULL)->hide();
            (*(J2DScreen**)(p + 0x4))->search(0x506f6375723033ULL)->hide();
            (*(J2DScreen**)(p + 0x4))->search(0x506f6375723034ULL)->hide();
            (*(J2DScreen**)(p + 0x4))->search(0x506f6375723035ULL)->show();
            (*(J2DScreen**)(p + 0x4))->search(0x506f6375723036ULL)->show();
        } else {
            (*(J2DScreen**)(p + 0x4))->search(0x506f6375723031ULL)->show();
            (*(J2DScreen**)(p + 0x4))->search(0x506f6375723032ULL)->show();
            (*(J2DScreen**)(p + 0x4))->search(0x506f6375723033ULL)->hide();
            (*(J2DScreen**)(p + 0x4))->search(0x506f6375723034ULL)->hide();
            (*(J2DScreen**)(p + 0x4))->search(0x506f6375723035ULL)->hide();
            (*(J2DScreen**)(p + 0x4))->search(0x506f6375723036ULL)->hide();
        }
    }
    fn_803A60E4(p);
}

extern "C" void PaneState_MoveFromCenter(void* a, f32 b, f32 c);
extern "C" void FormatMessageAndMeasure(char* a, s32 b, int c, int d, int e);
extern void* gGameContext;
static inline f32 tuRandFloat() {
    u8* g = (u8*)gGameContext;
    *(u32*)(g + 0xb4) = *(u32*)(g + 0xb4) * 0x19660d + 0x3c6ef35f;
    u32 bits = (*(u32*)(g + 0xb4) >> 9) | 0x3f800000;
    return *(f32*)&bits - 1.0f;
}
extern "C" void Graphics_SetOrthoPort(void* obj);
extern "C" void fn_80440EE8(void* obj);
struct Game8053AB10 { u8 pad[0x10]; J2DGrafContext* graf; };
extern Game8053AB10* gGraphicsMgr;
extern void* lbl_8053AED8;

extern "C" void fn_803A71F0(char* p) {
    JFWDisplay::getManager()->setClearColor(JUtility::TColor(0, 0, 0, 0));
    Graphics_SetOrthoPort(gGraphicsMgr);
    (*(J2DScreen**)(p + 0x4))->draw(0.0f, 0.0f, gGraphicsMgr->graf);
    fn_80440EE8(lbl_8053AED8);
}

// Prepares the options menu to slide in with the saved sound and rumble settings.
extern "C" void fn_803A7280(OptionMenu* menu) {
    menu->mSelectedRow = OPTION_ROW_SOUND;
    menu->mOpenTimer = 0;
    menu->mIsOpen = 0;
    PaneState_MoveFromCenter(menu->mBackground, 0.0f, -448.0f);
    menu->mBackground->field22 = 0;
    for (s32 i = 0; i < 6; i++) {
        PaneState_MoveFromCenter(menu->mCursors[i], 0.0f, -448.0f);
        menu->mCursors[i]->field22 = 0;
    }
    for (s32 i = 0; i < 2; i++) {
        PaneState_MoveFromCenter(*(void**)((char*)menu + 0x24 + i * 4), 0.0f, -448.0f);
        *(u16*)(*(char**)((char*)menu + 0x24 + i * 4) + 0x22) = 0;
    }
    PaneState_MoveFromCenter(menu->mData, 0.0f, -448.0f);
    menu->mData->field22 = 0;
    PaneState_MoveFromCenter(menu->mTop, 0.0f, -448.0f);
    menu->mTop->field22 = 0;
    PaneState_MoveFromCenter(menu->mButtonGuide, 0.0f, -448.0f);
    menu->mButtonGuide->field22 = 0;

    menu->mSoundMode = gGameSharedState[0x245];
    menu->mRumble = gGameSharedState[0x246];
    if (menu->mSoundMode == 1) {
        FormatMessageAndMeasure(((J2DTextBox*)menu->mScreen->search(0x54736f3032ULL))->getStringPtr(), 0x98, 0, 0, 0);
    } else {
        FormatMessageAndMeasure(((J2DTextBox*)menu->mScreen->search(0x54736f3032ULL))->getStringPtr(), 0x99, 0, 0, 0);
    }
    if (menu->mRumble == 1) {
        FormatMessageAndMeasure(((J2DTextBox*)menu->mScreen->search(0x5473693032ULL))->getStringPtr(), 0x38, 0, 0, 0);
    } else {
        FormatMessageAndMeasure(((J2DTextBox*)menu->mScreen->search(0x5473693032ULL))->getStringPtr(), 0x39, 0, 0, 0);
    }

    f32 arrowHeight = menu->mScreen->search(OPTION_PANE_ARROW_LEFT)->getHeight();
    J2DPane* arrowForWidth = menu->mScreen->search(OPTION_PANE_ARROW_LEFT);
    menu->mScreen->search(OPTION_PANE_ARROW_LEFT)->rotate(0.5f * arrowForWidth->getWidth(), 0.5f * arrowHeight, J2DROTATE_Z, menu->mArrowLeftAngle + menu->mArrowTilt);
    arrowHeight = menu->mScreen->search(OPTION_PANE_ARROW_RIGHT)->getHeight();
    arrowForWidth = menu->mScreen->search(OPTION_PANE_ARROW_RIGHT);
    menu->mScreen->search(OPTION_PANE_ARROW_RIGHT)->rotate(0.5f * arrowForWidth->getWidth(), 0.5f * arrowHeight, J2DROTATE_Z, menu->mArrowRightAngle + menu->mArrowTilt);

    menu->mCursorTimer = (s32)(11.0f * tuRandFloat()) + 10;
    menu->mArrowTimer = (s32)(11.0f * tuRandFloat()) + 10;
    menu->mArrowNudge = 0;
    *(u8*)((char*)menu + 0x79) = 0;
    *(u8*)((char*)menu + 0x7a) = 10;
    *(u8*)((char*)menu + 0x7b) = 0xff;
    *(u8*)((char*)menu + 0x7c) = 0xc0;
    menu->mResult = 5;
}

extern void* lbl_804AF86C[];

extern "C" void* fn_803A8378(void* this_, s16 flag) {
    if (this_ != 0) {
        *(void**)this_ = lbl_804AF86C;
        if (flag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

#include "JSystem/JAudio/JASFakeMatchFSA.h"
