#include "Game/RegionalOffsets.h"
#include "types.h"
#include "JSystem/J2D/J2DScreen.h"
#include "JSystem/J2D/J2DPicture.h"
#include "JSystem/JAudio/JASFakeMatchFSA.h"


extern "C" void* lbl_8053AF48;
extern "C" void* gGraphicsMgr;
extern "C" void* gMsgWindow;
extern "C" void Graphics_SetOrthoPort(void* a);
extern "C" void fn_804316EC(void* a);
extern "C" void draw__9J2DScreenFffPC14J2DGrafContext(void* self, f32 x, f32 y, void* ctx);
extern "C" void* lbl_804B1DA8[];
extern "C" void* gSoundMgr;
extern "C" void Sound_Resume(void* a);
extern "C" void __dl__FPv(void* p);

struct Slot0 {
    virtual void slot0(s32 arg);
};

struct T80454DEC {
    void* vtable;
    J2DScreen* screen;
    void* backdrop;
    void* panel;
    void* entries[3];
    s16 selected;
    s16 state;
    s16 field20;
    f32 left[3];
    f32 top[3];
    f32 right[3];
    f32 bottom[3];
    u8 field54;
    u8 field55;
};

struct T80454CD8 {
    u8 pad0[0x10];
    Slot0* a[3];
};
extern "C" s32 fn_80453AF8(void) {
    if (lbl_8053AF48 != 0) {
        return *(s32*)((u8*)lbl_8053AF48 + 0x58);
    }
    return 9;
}

extern "C" const f32 gContinueMenuZero;
extern "C" const f32 gContinueMenuHiddenY;
extern "C" const u32 gContinueMenuChoiceTags[];
extern "C" void PaneState_MoveFromCenter(void* p, f32 x, f32 y);
extern "C" u8 gMenuSettings[];
extern "C" void* gPadState;
extern "C" const f32 lbl_80543E48;
extern "C" const f32 lbl_80543E4C;
extern "C" const f32 lbl_80543E50;
extern "C" void PaneState_FadeAlpha(void*, s32, s32, s32);
extern "C" u8 PaneState_SlideY(void*, s32, s32, f32, f32);
extern "C" u32 Pad_IsRepeated(void*, s32, s32);
extern "C" u32 Pad_IsTriggered(void*, s32, s32);
extern "C" void PlayMenuSound(void*, s32, s32);
extern "C" void Sound_StopBgm(void*, s32);
extern "C" void MsgWindow_Open(void*, s32, s32, u8*);
extern "C" void fn_80431174(void*, u8);
extern "C" s32 fn_80431740(void*);
extern "C" s32 fn_804317AC(void*);
extern "C" void MsgWindow_ResetTimer(void*);
static inline void MenuUpdateColors8045(T80454DEC* self) {
    for (int i = 0; i < 3; i++) {
        if (i == self->selected) {
            ((J2DPicture*)self->screen->search(((u64*)gContinueMenuChoiceTags)[i]))->setWhite(JUtility::TColor(255, 237, 160, 255));
            ((J2DPicture*)self->screen->search(((u64*)gContinueMenuChoiceTags)[i]))->setBlack(JUtility::TColor(39, 16, 0, 0));
        } else {
            ((J2DPicture*)self->screen->search(((u64*)gContinueMenuChoiceTags)[i]))->setWhite(JUtility::TColor(167, 76, 42, 255));
            ((J2DPicture*)self->screen->search(((u64*)gContinueMenuChoiceTags)[i]))->setBlack(JUtility::TColor(0, 0, 0, 0));
        }
    }
}
static inline void MenuLayout8045(T80454DEC* self, f32 off) {
    self->screen->search(0x506b656e633031ULL)->move(self->left[self->selected], self->top[self->selected] + off);
    self->screen->search(0x506b656e633032ULL)->move(self->right[self->selected], self->bottom[self->selected] + off);
    for (int i = 0; i < 3; i++) {
        if (i == self->selected) {
            PaneState_MoveFromCenter(self->entries[i], gContinueMenuZero, off);
        } else {
            PaneState_MoveFromCenter(self->entries[i], gContinueMenuZero, gContinueMenuZero);
        }
    }
}
#pragma opt_lifetimes on
extern "C" s32 fn_80453B14(T80454DEC* self) {
    s32 i, j;
    s32 v;
    f32 off;
    *(s32*)((u8*)self + 0x58) = 9;
    switch (self->state) {
    case 2: {
        u8* backdrop = (u8*)self->backdrop;
        u8 alpha = *(volatile u8*)(backdrop + 0x28);
        PaneState_FadeAlpha(backdrop, *(volatile s16*)(gMenuSettings + 0x8c), 0, alpha);
        if (PaneState_SlideY(self->panel, *(s16*)(gMenuSettings + 0x8c), 0, gContinueMenuHiddenY, (f32)*(s16*)(gMenuSettings + 0x90))) {
            *(s16*)((u8*)self->panel + 0x22) = 0;
            self->state = 3;
        }
        break;
    }
    case 3:
        if (PaneState_SlideY(self->panel, *(s16*)(gMenuSettings + 0x8e), 2, (f32)*(s16*)(gMenuSettings + 0x90), gContinueMenuZero)) {
            self->state = 5;
        }
        break;
    case 5:
        if (self->field20 != 0) {
            (self->field20)++;
            if (self->field20 > 10) {
                self->field20 = 0;
            }
        }
        if (self->selected > 0 && Pad_IsRepeated(gPadState, 8, -1)) {
            self->selected--;
            self->field20 = 1;
            {
                for (j = 0; j < 3; ++j) {
                    const u64* tag = (const u64*)gContinueMenuChoiceTags + j;
                    if (j == self->selected) {
                        ((J2DPicture*)self->screen->search(*tag))->setWhite(JUtility::TColor(255, 237, 160, 255));
                        ((J2DPicture*)self->screen->search(*tag))->setBlack(JUtility::TColor(39, 16, 0, 0));
                    } else {
                        ((J2DPicture*)self->screen->search(*tag))->setWhite(JUtility::TColor(167, 76, 42, 255));
                        ((J2DPicture*)self->screen->search(*tag))->setBlack(JUtility::TColor(0, 0, 0, 0));
                    }
                }
            }
            PlayMenuSound(gSoundMgr, 0, -1);
        } else if (self->selected < 2 && Pad_IsRepeated(gPadState, 4, -1)) {
            self->selected++;
            self->field20 = 1;
            {
                for (j = 0; j < 3; ++j) {
                    const u64* tag = (const u64*)gContinueMenuChoiceTags + j;
                    if (j == self->selected) {
                        ((J2DPicture*)self->screen->search(*tag))->setWhite(JUtility::TColor(255, 237, 160, 255));
                        ((J2DPicture*)self->screen->search(*tag))->setBlack(JUtility::TColor(39, 16, 0, 0));
                    } else {
                        ((J2DPicture*)self->screen->search(*tag))->setWhite(JUtility::TColor(167, 76, 42, 255));
                        ((J2DPicture*)self->screen->search(*tag))->setBlack(JUtility::TColor(0, 0, 0, 0));
                    }
                }
            }
            PlayMenuSound(gSoundMgr, 0, -1);
        } else if (Pad_IsTriggered(gPadState, 0x1100, -1)) {
            if (self->selected == 0) {
                self->state = 0xa;
            } else {
                self->state = 0xa;
            }
            self->field20 = 1;
            PlayMenuSound(gSoundMgr, 0xb, -1);
        } else if (Pad_IsTriggered(gPadState, 0x200, -1)) {
            self->selected = 0;
            {
                for (s32 j = 0; j < 3; ++j) {
                    const u64* tag = (const u64*)gContinueMenuChoiceTags + j;
                    if (j == self->selected) {
                        ((J2DPicture*)self->screen->search(*tag))->setWhite(JUtility::TColor(255, 237, 160, 255));
                        ((J2DPicture*)self->screen->search(*tag))->setBlack(JUtility::TColor(39, 16, 0, 0));
                    } else {
                        ((J2DPicture*)self->screen->search(*tag))->setWhite(JUtility::TColor(167, 76, 42, 255));
                        ((J2DPicture*)self->screen->search(*tag))->setBlack(JUtility::TColor(0, 0, 0, 0));
                    }
                }
            }
            self->state = 0xa;
            self->field20 = 1;
            PlayMenuSound(gSoundMgr, 0xb, -1);
        }
        {
            s16 t = self->field20;
            v = 10 - t;
            if (t < 5) v = t;
        }
        off = lbl_80543E48 * (f32)(v * v) / lbl_80543E4C;
        self->screen->search(0x506b656e633031ULL)->move(self->left[self->selected], self->top[self->selected] + off);
        self->screen->search(0x506b656e633032ULL)->move(self->right[self->selected], self->bottom[self->selected] + off);
        for (s32 i = 0; i < 3; i++) {
            if (i == self->selected) {
                PaneState_MoveFromCenter(self->entries[i], 0.0f, off);
            } else {
                PaneState_MoveFromCenter(self->entries[i], 0.0f, 0.0f);
            }
        }
        break;
    case 0xa:
        (self->field20)++;
        {
            if (self->field20 < 5) {
                v = self->field20;
            } else if (self->field20 < 10) {
                v = 10 - self->field20;
            } else {
                v = 0;
            }
        }
        off = lbl_80543E48 * (f32)(v * v) / lbl_80543E4C;
        self->screen->search(0x506b656e633031ULL)->move(self->left[self->selected], self->top[self->selected] + off);
        self->screen->search(0x506b656e633032ULL)->move(self->right[self->selected], self->bottom[self->selected] + off);
        for (s32 i = 0; i < 3; i++) {
            if (i == self->selected) {
                PaneState_MoveFromCenter(self->entries[i], 0.0f, off);
            } else {
                PaneState_MoveFromCenter(self->entries[i], 0.0f, 0.0f);
            }
        }
        if (self->field20 >= 0xf) {
            if (self->selected == 0) {
                self->state = 0xb;
                *(s16*)((u8*)self->backdrop + 0x26) = 0;
            } else {
                self->state = 0xd;
            }
            self->field20 = 0;
            *(s16*)((u8*)self->panel + 0x22) = 0;
        }
        break;
    case 0xb:
        if (PaneState_SlideY(self->panel, *(s16*)(gMenuSettings + 0x92), 2, gContinueMenuZero, (f32)*(s16*)(gMenuSettings + 0x90))) {
            *(s16*)((u8*)self->panel + 0x22) = 0;
            self->state = 0xc;
        }
        break;
    case 0xc:
        {
            u8 alpha = *(volatile u8*)((u8*)self->backdrop + 0x28);
            PaneState_FadeAlpha(self->backdrop, *(volatile s16*)(gMenuSettings + 0x94), alpha, 0);
        }
        if (PaneState_SlideY(self->panel, *(s16*)(gMenuSettings + 0x94), 0, (f32)*(s16*)(gMenuSettings + 0x90), gContinueMenuHiddenY)) {
            self->state = 2;
            PaneState_MoveFromCenter(self->panel, gContinueMenuZero, gContinueMenuHiddenY);
            *(s16*)((u8*)self->panel + 0x22) = 0;
            *(s32*)(((u8*)self) + 0x58) = 7;
            PlayMenuSound(gSoundMgr, 2, -1);
            Sound_Resume(gSoundMgr);
        }
        break;
    case 0xd:
        if (PaneState_SlideY(self->panel, 0xa, 0, gContinueMenuZero, lbl_80543E50)) {
            self->state = 7;
            MsgWindow_Open(gMsgWindow, 0x10a, 0, ((u8*)self) + 0x55);
        }
        break;
    case 7:
        if (fn_804317AC(gMsgWindow) != 0) {
            self->state = 8;
        }
        break;
    case 8:
        if (Pad_IsRepeated(gPadState, 2, -1)) {
            if (((u8*)self)[0x55] == 0) {
                ((u8*)self)[0x55] = 1;
                PlayMenuSound(gSoundMgr, 0, -1);
            }
        } else if (Pad_IsRepeated(gPadState, 1, -1)) {
            if (((u8*)self)[0x55] == 1) {
                ((u8*)self)[0x55] = 0;
                PlayMenuSound(gSoundMgr, 0, -1);
            }
        } else if (Pad_IsTriggered(gPadState, 0x1100, -1)) {
            self->state = 9;
            if (((u8*)self)[0x55] == 1) {
                PlayMenuSound(gSoundMgr, 0xb, -1);
            }
        } else if (Pad_IsTriggered(gPadState, 0x200, -1)) {
            ((u8*)self)[0x55] = 1;
            self->state = 9;
            if (((u8*)self)[0x55] == 1) {
                PlayMenuSound(gSoundMgr, 0xb, -1);
            }
        }
        fn_80431174(gMsgWindow, ((u8*)self)[0x55]);
        break;
    case 9:
        if (fn_80431740(gMsgWindow) == 0) {
            break;
        }
        if (((u8*)self)[0x55] == 0) {
            if (self->selected == 1) {
                PlayMenuSound(gSoundMgr, 0xc, -1);
                Sound_StopBgm(gSoundMgr, 0);
                Sound_Resume(gSoundMgr);
                *(s32*)(((u8*)self) + 0x58) = 6;
            } else {
                *(s32*)(((u8*)self) + 0x58) = 2;
                PlayMenuSound(gSoundMgr, 0xc, -1);
                Sound_StopBgm(gSoundMgr, 0);
                Sound_Resume(gSoundMgr);
            }
        } else {
            self->state = 2;
            self->field20 = 0;
            PaneState_MoveFromCenter(self->panel, gContinueMenuZero, gContinueMenuHiddenY);
            *(s16*)((u8*)self->panel + 0x22) = 0;
            self->selected = 0;
            {
                i = 0;
                do {
                    const u64* tag = (const u64*)gContinueMenuChoiceTags + i;
                    if (i == self->selected) {
                        ((J2DPicture*)self->screen->search(*tag))->setWhite(JUtility::TColor(255, 237, 160, 255));
                        ((J2DPicture*)self->screen->search(*tag))->setBlack(JUtility::TColor(39, 16, 0, 0));
                    } else {
                        ((J2DPicture*)self->screen->search(*tag))->setWhite(JUtility::TColor(167, 76, 42, 255));
                        ((J2DPicture*)self->screen->search(*tag))->setBlack(JUtility::TColor(0, 0, 0, 0));
                    }
                } while (++i < 3);
            }
            self->screen->search(0x506b656e633031ULL)->move(self->left[self->selected], self->top[self->selected]);
            self->screen->search(0x506b656e633032ULL)->move(self->right[self->selected], self->bottom[self->selected]);
        }
        MsgWindow_ResetTimer(gMsgWindow);
        break;
    }
    return 0;
}
#pragma opt_lifetimes off
extern "C" void fn_80454A00(u8* p) {
    Graphics_SetOrthoPort(gGraphicsMgr);
    draw__9J2DScreenFffPC14J2DGrafContext(*(void**)(p + 4), 0.0f, 0.0f, *(void**)((u8*)gGraphicsMgr + 0x10));
    if (*(s16*)(p + 0x1e) == 7 || *(s16*)(p + 0x1e) == 8 || *(s16*)(p + 0x1e) == 9) {
        fn_804316EC(gMsgWindow);
    }
}

extern "C" void MsgWindow_ResetOffscreen(void* a);
extern "C" void PaneState_MoveFromCenter(void* a, f32 x, f32 y);
extern "C" u32 UI_GetArchive4CResource(u32 a, void* b);
extern "C" u8 gContinueMenuSelectTextureName[];
extern "C" const u32 gContinueMenuChoiceTags[];
extern "C" void PaneState_MoveFromCenter(void* p, f32 x, f32 y);
extern "C" void ContinueMenu_Reset(void* menuStorage) {
    // Hide the menu for its opening animation and highlight the first choice.
    T80454DEC* menu = (T80454DEC*)menuStorage;
    MsgWindow_ResetOffscreen(gMsgWindow);
    menu->selected = 0;
    menu->state = 2;
    menu->field20 = 0;
    (*(J2DPane**)((u8*)menu->backdrop + 0x4))->setAlpha(0);
    *(s16*)((u8*)menu->backdrop + 0x26) = 0;
    PaneState_MoveFromCenter(menu->panel, gContinueMenuZero, gContinueMenuHiddenY);
    *(s16*)((u8*)menu->panel + 0x22) = 0;
    const ResTIMG* selectionTexture = (const ResTIMG*)UI_GetArchive4CResource('TIMG', gContinueMenuSelectTextureName);
    ((J2DPicture*)menu->screen->search('Psc01'))->changeTexture(selectionTexture, 0);
    for (s32 choice = 0; choice < 3; choice++) {
        if (choice == menu->selected) {
            ((J2DPicture*)menu->screen->search(((u64*)gContinueMenuChoiceTags)[choice]))->setWhite(JUtility::TColor(255, 237, 160, 255));
            ((J2DPicture*)menu->screen->search(((u64*)gContinueMenuChoiceTags)[choice]))->setBlack(JUtility::TColor(39, 16, 0, 0));
        } else {
            ((J2DPicture*)menu->screen->search(((u64*)gContinueMenuChoiceTags)[choice]))->setWhite(JUtility::TColor(167, 76, 42, 255));
            ((J2DPicture*)menu->screen->search(((u64*)gContinueMenuChoiceTags)[choice]))->setBlack(JUtility::TColor(0, 0, 0, 0));
        }
    }
    *(s32*)((u8*)menuStorage + 0x58) = 9;
}

extern "C" void* fn_80454CD8(void* this_, s16 flag) {
    if (this_ != 0) {
        *(void**)this_ = lbl_804B1DA8;
        Sound_Resume(gSoundMgr);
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
        T80454CD8* o = (T80454CD8*)this_;
        for (int i = 0; i < 3; i++) {
            if (o->a[i] != 0) {
                o->a[i]->slot0(1);
            }
            o->a[i] = 0;
        }
        lbl_8053AF48 = 0;
        if (flag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

extern "C" u8 gGameSharedState[];
extern "C" void* lbl_804AF86C[];
struct T80454DEC_Entry {
    void* vtable;
    u8 fields[0x28];
    T80454DEC_Entry() { vtable = lbl_804AF86C; }
};
extern "C" void PaneState_Init(void* a, void* b);
extern "C" void* __nw__FUl(u32 size);
extern "C" void* getBounds__7J2DPaneFv(void* self);
extern "C" void setPriority__9J2DScreenFPCcUlP10JKRArchive(void* self, const char* name, u32 pri, void* archive);
extern "C" void __ct__9J2DScreenFv(void* self);
extern "C" char lbl_8049149C[];
extern "C" const f32 gContinueMenuZero;
extern "C" const f32 gContinueMenuHiddenY;
// Load the pause menu, initialize its panes, and highlight the default selection.
extern "C" u8* fn_80454DEC(u8* menuStorage) {
    typedef void* (*Search)(void*, u64);
    typedef void (*SetColor)(void*, void*);
    typedef void (*SetAlpha)(void*, u8);
    int colorIndex;
    int entryIndex;
    void* paneState;
    T80454DEC* menu = (T80454DEC*)menuStorage;
    *(void**)menuStorage = lbl_804B1DA8;
    lbl_8053AF48 = menuStorage;
    menu->screen = new J2DScreen;
    setPriority__9J2DScreenFPCcUlP10JKRArchive(menu->screen, lbl_8049149C, 0x1100000, *(void**)(gGameSharedState+SHARED_STATE_OFFSET(0x4c)));
    menu->left[0] = *(f32*)((u8*)getBounds__7J2DPaneFv(menu->screen->search(0x506b656e633031ULL)) + 0);
    menu->top[0] = *(f32*)((u8*)getBounds__7J2DPaneFv(menu->screen->search(0x506b656e633031ULL)) + 4);
    menu->right[0] = *(f32*)((u8*)getBounds__7J2DPaneFv(menu->screen->search(0x506b656e633032ULL)) + 0);
    menu->bottom[0] = *(f32*)((u8*)getBounds__7J2DPaneFv(menu->screen->search(0x506b656e633032ULL)) + 4);
    f32 leftInset = *(f32*)((u8*)getBounds__7J2DPaneFv(menu->screen->search(*(u64*)gContinueMenuChoiceTags)) + 0) - menu->left[0];
    f32 rightInset = menu->right[0] - *(f32*)((u8*)getBounds__7J2DPaneFv(menu->screen->search(*(u64*)gContinueMenuChoiceTags)) + 8);
    menu->left[1] = *(f32*)((u8*)getBounds__7J2DPaneFv(menu->screen->search(((u64*)gContinueMenuChoiceTags)[1])) + 0) - leftInset;
    menu->top[1] = *(f32*)((u8*)getBounds__7J2DPaneFv(menu->screen->search(((u64*)gContinueMenuChoiceTags)[1])) + 4);
    menu->right[1] = rightInset + *(f32*)((u8*)getBounds__7J2DPaneFv(menu->screen->search(((u64*)gContinueMenuChoiceTags)[1])) + 8);
    menu->bottom[1] = *(f32*)((u8*)getBounds__7J2DPaneFv(menu->screen->search(((u64*)gContinueMenuChoiceTags)[1])) + 4);
    menu->left[2] = *(f32*)((u8*)getBounds__7J2DPaneFv(menu->screen->search(((u64*)gContinueMenuChoiceTags)[2])) + 0) - leftInset;
    menu->top[2] = *(f32*)((u8*)getBounds__7J2DPaneFv(menu->screen->search(((u64*)gContinueMenuChoiceTags)[2])) + 4);
    menu->right[2] = rightInset + *(f32*)((u8*)getBounds__7J2DPaneFv(menu->screen->search(((u64*)gContinueMenuChoiceTags)[2])) + 8);
    menu->bottom[2] = *(f32*)((u8*)getBounds__7J2DPaneFv(menu->screen->search(((u64*)gContinueMenuChoiceTags)[2])) + 4);
    paneState = __nw__FUl(0x2c);
    if (paneState) *(void**)paneState = lbl_804AF86C;
    menu->backdrop = paneState;
    PaneState_Init(menu->backdrop, menu->screen->search(0x50626c61636bULL));
    paneState = __nw__FUl(0x2c);
    if (paneState) *(void**)paneState = lbl_804AF86C;
    menu->panel = paneState;
    PaneState_Init(menu->panel, menu->screen->search(0x4e646174613031ULL));
    for (entryIndex = 0; entryIndex < 3; entryIndex++) {
        paneState = new T80454DEC_Entry;
        menu->entries[entryIndex] = paneState;
        PaneState_Init(menu->entries[entryIndex], menu->screen->search(((u64*)gContinueMenuChoiceTags)[entryIndex]));
    }
    menu->selected = 0;
    menu->state = 2;
    menu->field20 = 0;
    void* backdropPane = *(void**)((u8*)menu->backdrop+4);
    ((J2DPane*)backdropPane)->setAlpha(0);
    *(s16*)((u8*)menu->backdrop+0x26) = 0;
    PaneState_MoveFromCenter(menu->panel, gContinueMenuZero, gContinueMenuHiddenY);
    *(s16*)((u8*)menu->panel+0x22) = 0;
    for (colorIndex = 0; colorIndex < 3; colorIndex++) {
        if (colorIndex == menu->selected) {
            ((J2DPicture*)menu->screen->search(((u64*)gContinueMenuChoiceTags)[colorIndex]))->setWhite(JUtility::TColor(255, 237, 160, 255));
            ((J2DPicture*)menu->screen->search(((u64*)gContinueMenuChoiceTags)[colorIndex]))->setBlack(JUtility::TColor(39, 16, 0, 0));
        } else {
            ((J2DPicture*)menu->screen->search(((u64*)gContinueMenuChoiceTags)[colorIndex]))->setWhite(JUtility::TColor(167, 76, 42, 255));
            ((J2DPicture*)menu->screen->search(((u64*)gContinueMenuChoiceTags)[colorIndex]))->setBlack(JUtility::TColor(0, 0, 0, 0));
        }
    }
    menu->field55 = 0;
    menu->field54 = 1;
    return menuStorage;
}



