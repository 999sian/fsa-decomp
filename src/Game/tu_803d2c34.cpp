// TU 0x803d2c34-0x803d6434.
// Function bodies adapted from EverydaySimpleDev/FSA-Decomp (CC0), commit 09725c3.
// Remaining functions of this TU are not yet decompiled.
#include "Game/PalSceneLayout.h"
#include "types.h"
#include "Game/MemCardMenu.h"

#include <string.h>
#include "JSystem/J2D/J2DScreen.h"
#include "JSystem/JKernel/JKRArchive.h"
#include "JSystem/J2D/J2DPicture.h"
#include <dolphin/os.h>

struct SaveEntry {
    OSTime time;       // 0x00
    u32 f8;            // 0x08
    u8 padc[0x65 - 0xc];
    u8 flags;          // 0x65
    u8 pad66[0xc8 - 0x66];
};

struct SaveData {
    u8 pad0[0x8];
    u64 id;            // 0x08
    s32 idx;           // 0x10
    u8 pad14[0xc];
    SaveEntry entries[3]; // 0x20
    u8 pad278[8];
    u8 extra[0x1d4c];  // 0x280
};

struct SaveMgr {
    u8 pad0[0x1ff4];
    u8 chan;
    u8 state;
    u8 pad1ff6[2];
    u64 id;
};

struct MCAnim {
    u8 pad0[0x8];
    f32 f8;
    u8 padc[0x22 - 0xc];
    s16 f22;
};

struct MCVis {
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void set(int v);
};

struct MCBounds {
    u8 pad0[0x20];
    f32 x0;
    f32 y0;
    f32 x1;
    f32 y1;
};

extern void* lbl_804AF86C[];

struct MCAlpha {
    MCAlpha() { *(void**)this = lbl_804AF86C; }
    u8 pad0[0x4];
    MCVis* vis;
    u8 pad8[0x18 - 0x8];
    f32 f18;
    f32 f1c;
    u8 pad20[0x24 - 0x20];
    s16 f24;
    s16 f26;
    u8 f28;
};

struct MCPane {
    u8 pad0[0xb0];
    u8 visible;
};

struct MCPaneHolder {
    u8 pad0[0x4];
    MCPane* pane;
    u8 pad8[0x28 - 0x8];
    u8 f28;
};

struct MemCardMenu;
typedef void (MemCardMenu::*MCStateFn)();
extern MemCardMenu* gMemCardMenu;

static inline f32 mcW(MCAlpha* a) {
    MCBounds* b = (MCBounds*)a->vis;
    return b->x1 - b->x0;
}
static inline f32 mcH(MCAlpha* a) {
    MCBounds* b = (MCBounds*)a->vis;
    return b->y1 - b->y0;
}

static inline f32 mcMutableWidth(MCAlpha* a) {
    MCBounds* b=(MCBounds*)a->vis;
    f32 width=b->x1;
    width-=b->x0;
    return width;
}

struct MemCardMenu {
    u8 pad0[0x4];
    J2DScreen* screen;
    J2DPicture* f08;
    J2DTextBox* f0c;
    J2DTextBox* f10;
    MCAlpha* f14;
    MCAnim* f18;
    MCAnim* f1c[2];
    MCAnim* f24;
    MCPaneHolder* f28;
    MCAlpha* slotPanes[MC_SLOT_PANE_COUNT];
    MCAnim* f4c;
    u32 f50;
    u32 f54;
#if !defined(VERSION_G4SJ01)
    SaveTextLayout saveText;
#endif
    s32 f78;
    s32 f7c;
    s16 f80;
    s16 f82;
    s16 f84;
    s16 f86;
    char f88[0x1b4 - 0x88];
    u8 f1b4;
    u8 pad1b5[0x1c0 - 0x1b5];
    SaveEntry entries[3]; // 0x1c0
    u8 pad418[8];
    u8 work[0x1d4c];      // 0x420
    u8 f216c;
    u8 f216d;
    u8 f216e;
    u8 f216f;
    u8 f2170;
    u8 f2171;
    u8 pad2172;
    u8 f2173;
    u8 f2174;
    u8 f2175;
    u8 f2176;
    u8 f2177;

    void fn_803D4770();
    void fn_803D4484();
    void fn_803D4298();
    void fn_803D4068();
    void fn_803D3EC8();
    void fn_803D3D50();
    void fn_803D3C90();
    void fn_803D3B38();
    void fn_803D39C8();
    void fn_803D3928();
    void fn_803D3898();
    void fn_803D373C();
    void fn_803D35F0();
    void fn_803D35C4();
    void fn_803D3460();
    void fn_803D335C();
    void fn_803D3214();
    void fn_803D3180();
    void fn_803D3108();
    void fn_803D3060();
    void fn_803D2FFC();
    void fn_803D2E10();
    void fn_803D2C9C();
    void fn_803D2C34();
};

// The compiler emits this state-handler table initialization in __sinit_tu_803d2c34_cpp,
// before the JAudio pool registrations from JASFakeMatchFSA.h.
static MCStateFn lbl_804B0168[24] = {
    &MemCardMenu::fn_803D4770,
    &MemCardMenu::fn_803D4484,
    &MemCardMenu::fn_803D4298,
    &MemCardMenu::fn_803D4068,
    &MemCardMenu::fn_803D3EC8,
    &MemCardMenu::fn_803D3D50,
    &MemCardMenu::fn_803D3C90,
    &MemCardMenu::fn_803D3B38,
    &MemCardMenu::fn_803D39C8,
    &MemCardMenu::fn_803D3928,
    &MemCardMenu::fn_803D3898,
    &MemCardMenu::fn_803D373C,
    &MemCardMenu::fn_803D35F0,
    &MemCardMenu::fn_803D35C4,
    &MemCardMenu::fn_803D3460,
    &MemCardMenu::fn_803D335C,
    &MemCardMenu::fn_803D3214,
    &MemCardMenu::fn_803D3180,
    &MemCardMenu::fn_803D3108,
    &MemCardMenu::fn_803D3060,
    &MemCardMenu::fn_803D2FFC,
    &MemCardMenu::fn_803D2E10,
    &MemCardMenu::fn_803D2C9C,
    &MemCardMenu::fn_803D2C34,
};


extern SaveData gSaveSlots;
extern SaveMgr gSaveCardManager;
extern u8 gGameSharedState[];
extern void* gPadState;
extern void* gSoundMgr;

extern "C" {
void* Pad_IsTriggered(void*, s32, s32);
void PlayMenuSound(void*, s32, s32);
s32 fn_803B9A94(SaveMgr*, void*, u32, void*, u32, s32);
s32 fn_803B9BDC(SaveMgr*);
void Graphics_SetOrthoPort(void*);
void fn_804316EC(void*);
void fn_80440EE8(void*);
extern void* lbl_8053AED8;
extern struct MCGrc { u8 pad[0x10]; const J2DGrafContext* ctx; }* gGraphicsMgr;
BOOL MsgWindow_Open(void*, s32, s32, u8*);
void FormatChoiceMessage(char* dst, u32 id, s32 a, char* yes, char* no);
void fn_8037EB0C(f32* a, f32* b, f32* c, f32* d, u8* e);
void MsgWindow_ResetOffscreen(void*);
void PaneState_MoveFromCenter(void* p, f32 x, f32 y);
void PaneState_ScaleFromCenter(void* p, f32 x, f32 y);
void fn_80431174(void*, u8);
BOOL fn_804317AC(void*);
BOOL fn_80431740(void*);
u8 fn_802B1DCC(void*);
extern void* lbl_8053ACA8;
u8 PaneState_SlideY(void* p, int a, f32 x, f32 y, int b);
u8 PaneState_FadeAlpha(void* p, int a, int b, int c);
u8 PaneState_ScaleCentered(void* p, int a, f32 x, f32 y);
extern u8 gMenuSettings[];
void MsgWindow_ResetTimer(void*);
extern void* gMsgWindow;
u32 SaveCard_GetStatus(SaveMgr*, s32);
void fn_803B9B8C(SaveMgr*);
s32 fn_803B9C5C(SaveMgr*);
void fn_803B9DDC(SaveMgr*);
void fn_803B9CCC(SaveMgr*, void*, u32, s32);
void SaveSlot_IsChecksumValid(SaveEntry*);
void fn_803BACF8(SaveEntry*, u8);
void fn_803B93E8(SaveData*, SaveEntry*, void*, s32);
void fn_803B9D54(SaveMgr*, void*, u32, void*, u32, s32);
s32 CARDGetSerialNo(s32 chan, u64* serial);
extern u8* gGameContext;

static inline void stampSave() {
gSaveSlots.entries[gSaveSlots.idx].time = OSGetTime();
if (!(gSaveSlots.entries[gSaveSlots.idx].flags & 1)) {
gSaveSlots.entries[gSaveSlots.idx].flags |= 1;
}
if (gSaveSlots.entries[gSaveSlots.idx].f8 & 1) {
gSaveSlots.entries[gSaveSlots.idx].flags |= 2;
}
}

void MemCardMenu::fn_803D2C34() {
    MemCardMenu* self = this;
    if (Pad_IsTriggered(gPadState, 0x1300, -1)) {
        self->f54 = 0;
        self->f216c = 5;
        self->f2175 = 1;
        PlayMenuSound(gSoundMgr, 0xb, -1);
    }
}

void MemCardMenu::fn_803D2C9C() {
    MemCardMenu* self = this;
    s32 r = fn_803B9A94(&gSaveCardManager, self->entries, 0x258, self->work, 0x1d4c, 0);
    if (r == 0) {
    } else if (r == 1) {
        if (gSaveSlots.id == gSaveCardManager.id) {
            SaveSlot_IsChecksumValid(&self->entries[gSaveSlots.idx]);
            gSaveSlots.entries[gSaveSlots.idx].time = OSGetTime();
            u8* e = (u8*)&gSaveSlots + gSaveSlots.idx * 0xc8;
            if (!(e[0x85] & 1)) {
                e[0x85] |= 1;
            }
            if (((SaveEntry*)((u8*)&gSaveSlots + gSaveSlots.idx * 0xc8 + 0x20))->f8 & 1) {
                e = (u8*)&gSaveSlots + gSaveSlots.idx * 0xc8;
                e[0x85] |= 2;
            }
            self->f54 = 0x7e;
            self->f2177 = 0;
            self->f216d = 0x12;
            self->f216e = 1;
            gGameSharedState[SHARED_FLAG_OFFSET(0x24c)] = 1;
        } else {
            self->f54 = 0x7c;
            self->f2177 = 0;
            self->f216d = 6;
        }
    } else if (r == 2) {
        self->f216c = 5;
        self->f2175 = 1;
    }
}

void MemCardMenu::fn_803D2E10() {
    MemCardMenu* self = this;
    if (Pad_IsTriggered(gPadState, 1, -1)) {
        if (self->f2170 != 0) {
            self->f2170--;
            self->f2171 = self->f2170;
            self->f82 = 1;
            PlayMenuSound(gSoundMgr, 0x26, -1);
        }
    } else if (Pad_IsTriggered(gPadState, 2, -1)) {
        if (self->f2170 < 1) {
            self->f2170++;
            self->f2171 = self->f2170;
            self->f82 = 1;
            PlayMenuSound(gSoundMgr, 0x26, -1);
        }
    } else if (Pad_IsTriggered(gPadState, 0x100, -1)) {
        self->f2171 = self->f2170;
        if (self->f2170 == 0) {
            memcpy(self->work, gSaveSlots.extra, 0x1d4c);
            gSaveSlots.entries[gSaveSlots.idx].time = OSGetTime();
            u8* e = (u8*)&gSaveSlots + gSaveSlots.idx * 0xc8;
            if (!(e[0x85] & 1)) {
                e[0x85] |= 1;
            }
            e = (u8*)&gSaveSlots + gSaveSlots.idx * 0xc8;
            if (*(u32*)(e + 0x28) & 1) {
                e[0x85] |= 2;
            }
            self->f54 = 0x7e;
            self->f2177 = 0;
            self->f216d = 0x12;
            self->f216e = 1;
            gGameSharedState[SHARED_FLAG_OFFSET(0x24c)] = 1;
            PlayMenuSound(gSoundMgr, 0xb, -1);
        } else {
            self->f2170 = 0;
            self->f54 = 0x7b;
            self->f2177 = 0;
            self->f216d = 2;
            PlayMenuSound(gSoundMgr, 0xc, -1);
        }
        self->f82 = 1;
    }
}

void MemCardMenu::fn_803D2FFC() {
    MemCardMenu* self = this;
    if (self->f7c > 0) {
        self->f7c--;
    }
    if (self->f7c == 0) {
        if (gGameSharedState[SHARED_FLAG_OFFSET(0x24d)]) {
            self->f216d = 0x19;
            self->f216c = 4;
        } else {
            self->f54 = 0x82;
            self->f2177 = 0;
            self->f216d = 3;
        }
    }
}

void MemCardMenu::fn_803D3060() {
    MemCardMenu* self = this;
    s32 r = fn_803B9BDC(&gSaveCardManager);
    if (r == 1) {
        self->f54 = 0x80;
        self->f2177 = 0;
        self->f216d = 0x14;
        self->f216e = 0;
        gGameSharedState[SHARED_FLAG_OFFSET(0x24c)] = 0;
        self->f1b4 = 1;
        self->f7c = 0x5a;
    } else if (r == 2) {
        self->f54 = 0x7f;
        self->f2177 = 0;
        self->f216d = 0x17;
        self->f216e = 0;
        gGameSharedState[SHARED_FLAG_OFFSET(0x24c)] = 0;
    }
}

void MemCardMenu::fn_803D3108() {
    MemCardMenu* self = this;
    memcpy(self->entries, gSaveSlots.entries, 0x258);
    fn_803BACF8(self->entries, gSaveSlots.idx);
    fn_803B9CCC(&gSaveCardManager, self->entries, 0x258, 0);
    self->f216c = 0x13;
}

void MemCardMenu::fn_803D3180() {
    MemCardMenu* self = this;
    if (self->f7c > 0) {
        self->f7c--;
    }
    if (Pad_IsTriggered(gPadState, 0x1300, -1) || self->f7c == 0) {
        self->f7c = -1;
        self->f2170 = 0;
        self->f54 = 0x7b;
        self->f2177 = 0;
        self->f216d = 2;
        PlayMenuSound(gSoundMgr, 0xb, -1);
    }
}

void MemCardMenu::fn_803D3214() {
    MemCardMenu* self = this;
    s32 r = fn_803B9BDC(&gSaveCardManager);
    if (r == 1) {
        self->f54 = 0x7a;
        self->f2177 = 0;
        gGameContext[GAME_CONTEXT_OFFSET(0xff)] = 1;
        gSaveSlots.entries[gSaveSlots.idx].time = OSGetTime();
        u8* e = (u8*)&gSaveSlots + gSaveSlots.idx * 0xc8;
        if (!(e[0x85] & 1)) {
            e[0x85] |= 1;
        }
        if (((SaveEntry*)((u8*)&gSaveSlots + gSaveSlots.idx * 0xc8 + 0x20))->f8 & 1) {
            e = (u8*)&gSaveSlots + gSaveSlots.idx * 0xc8;
            e[0x85] |= 2;
        }
        u64 serial;
        CARDGetSerialNo(gSaveCardManager.chan, &serial);
        gSaveSlots.id = serial;
        self->f216d = 0x11;
        self->f216e = 0;
        gGameSharedState[SHARED_FLAG_OFFSET(0x24c)] = 0;
        self->f7c = 0x5a;
    } else if (r == 2) {
        self->f54 = 0x79;
        self->f2177 = 0;
        self->f216d = 0x17;
        self->f216e = 0;
        gGameSharedState[SHARED_FLAG_OFFSET(0x24c)] = 0;
    }
}

void MemCardMenu::fn_803D335C() {
    MemCardMenu* self = this;
    fn_803B93E8(&gSaveSlots, self->entries, self->work, 0);
    fn_803BACF8(self->entries, 0);
    fn_803B93E8(&gSaveSlots, self->entries, self->work, 1);
    fn_803BACF8(self->entries, 1);
    fn_803B93E8(&gSaveSlots, self->entries, self->work, 2);
    fn_803BACF8(self->entries, 2);
    fn_803B9D54(&gSaveCardManager, self->entries, 0x258, self->work, 0x1d4c, 0);
    for (s32 i = 0; i < 3; i++) {
        if (i != gSaveSlots.idx) {
            memcpy(&gSaveSlots.entries[i], (u8*)self + MC_ENTRIES_OFFSET + i * sizeof(SaveEntry), sizeof(SaveEntry));
        }
    }
    self->f216c = 0x10;
}

void MemCardMenu::fn_803D3460() {
    MemCardMenu* self = this;
    if (Pad_IsTriggered(gPadState, 1, -1)) {
        if (self->f2170 != 0) {
            self->f2170--;
            self->f2171 = self->f2170;
            self->f82 = 1;
            PlayMenuSound(gSoundMgr, 0x26, -1);
        }
    } else if (Pad_IsTriggered(gPadState, 2, -1)) {
        if (self->f2170 < 1) {
            self->f2170++;
            self->f2171 = self->f2170;
            self->f82 = 1;
            PlayMenuSound(gSoundMgr, 0x26, -1);
        }
    } else if (Pad_IsTriggered(gPadState, 0x100, -1)) {
        self->f2171 = self->f2170;
        if (self->f2170 == 0) {
            self->f54 = 0x78;
            self->f2177 = 0;
            self->f216d = 0xf;
            self->f216e = 1;
            gGameSharedState[SHARED_FLAG_OFFSET(0x24c)] = 1;
            PlayMenuSound(gSoundMgr, 0xb, -1);
        } else {
            self->f54 = 0x77;
            self->f2177 = 0;
            self->f216d = 6;
            PlayMenuSound(gSoundMgr, 0xc, -1);
        }
        self->f82 = 1;
    }
}


void MemCardMenu::fn_803D4298() {
    MemCardMenu* self = this;
    if (Pad_IsTriggered(gPadState, 1, -1)) {
        if (self->f2170 != 0) {
            self->f2170--;
            self->f2171 = self->f2170;
            self->f82 = 1;
            PlayMenuSound(gSoundMgr, 0x26, -1);
        }
    } else if (Pad_IsTriggered(gPadState, 2, -1)) {
        if (self->f2170 < 1) {
            self->f2170++;
            self->f2171 = self->f2170;
            self->f82 = 1;
            PlayMenuSound(gSoundMgr, 0x26, -1);
        }
    } else if (Pad_IsTriggered(gPadState, 0x100, -1)) {
        self->f2175 = 0;
        self->f2171 = self->f2170;
        if (self->f2170 == 0) {
            self->f216c = 5;
            PlayMenuSound(gSoundMgr, 0xb, -1);
        } else {
            self->f1b4 = 1;
            if (gGameSharedState[SHARED_FLAG_OFFSET(0x24d)]) {
                self->f18->f22 = 0;
                self->f1c[0]->f22 = 0;
                self->f1c[1]->f22 = 0;
                self->f24->f22 = 0;
                if (self->f2176) {
                    self->f4c->f22 = 0;
                }
                self->f28->pane->visible = 0;
                self->f84 = 0;
                self->f216f = 2;
                self->f2171 = self->f2170;
                if (self->f2174) {
                    MsgWindow_ResetTimer(gMsgWindow);
                    self->f2173 = 0;
                }
                self->f216d = 0x19;
                self->f216c = 4;
            } else {
                self->f2170 = 0;
                self->f54 = 0x82;
                self->f2177 = 0;
                self->f216d = 3;
            }
            PlayMenuSound(gSoundMgr, 0xc, -1);
        }
        self->f82 = 1;
    }
}

extern const f32 lbl_805434F4;
void MemCardMenu_AlignSlotFrame(MemCardMenu* menu) {
    // Keep the corner and edge panes aligned as the slot frame changes size.
    f32 topLeftWidth = mcW(menu->slotPanes[0]);
    f32 topLeftBaseWidth = menu->slotPanes[0]->f18;
    PaneState_MoveFromCenter(menu->slotPanes[0], -(0.5f * (topLeftWidth - topLeftBaseWidth)), -(0.5f * (mcH(menu->slotPanes[0]) - menu->slotPanes[0]->f1c)));
    {
        MCAlpha* topRight = menu->slotPanes[1];
        f32 baseWidth = topRight->f18;
        f32 halfWidthDelta = mcMutableWidth(topRight) - baseWidth;
        f32 halfHeightDelta = mcH(topRight) - topRight->f1c;
        halfHeightDelta = lbl_805434F4 * halfHeightDelta;
        halfWidthDelta = lbl_805434F4 * halfWidthDelta;
        PaneState_MoveFromCenter(topRight, halfWidthDelta, -halfHeightDelta);
    }
    PaneState_MoveFromCenter(menu->slotPanes[2], -(lbl_805434F4 * (mcMutableWidth(menu->slotPanes[2]) - menu->slotPanes[2]->f18)), lbl_805434F4 * (mcH(menu->slotPanes[2]) - menu->slotPanes[2]->f1c));
    PaneState_MoveFromCenter(menu->slotPanes[3], 0.5f * (mcW(menu->slotPanes[3]) - menu->slotPanes[3]->f18), 0.5f * (mcH(menu->slotPanes[3]) - menu->slotPanes[3]->f1c));
    if (topLeftWidth / topLeftBaseWidth < 1.0f) {
        PaneState_ScaleFromCenter(menu->slotPanes[4], (2.0f * (menu->slotPanes[0]->f18 - mcW(menu->slotPanes[0])) + menu->slotPanes[4]->f18) / menu->slotPanes[4]->f18, menu->slotPanes[4]->f1c);
        PaneState_MoveFromCenter(menu->slotPanes[4], 0.0f, 0.0f);
        PaneState_ScaleFromCenter(menu->slotPanes[5], (2.0f * (menu->slotPanes[1]->f18 - mcW(menu->slotPanes[1])) + menu->slotPanes[5]->f18) / menu->slotPanes[5]->f18, menu->slotPanes[5]->f1c);
        PaneState_MoveFromCenter(menu->slotPanes[5], 0.0f, 0.0f);
        PaneState_ScaleFromCenter(menu->slotPanes[6], (mcW(menu->slotPanes[0]) + mcW(menu->slotPanes[1])) / menu->slotPanes[6]->f18, (2.0f * (menu->slotPanes[2]->f1c - mcH(menu->slotPanes[2])) + menu->slotPanes[6]->f1c) / menu->slotPanes[6]->f1c);
        PaneState_MoveFromCenter(menu->slotPanes[6], 0.0f, 0.0f);
        PaneState_ScaleFromCenter(menu->slotPanes[7], (mcW(menu->slotPanes[2]) + mcW(menu->slotPanes[3])) / menu->slotPanes[7]->f18, (2.0f * (menu->slotPanes[3]->f1c - mcH(menu->slotPanes[3])) + menu->slotPanes[7]->f1c) / menu->slotPanes[7]->f1c);
        PaneState_MoveFromCenter(menu->slotPanes[7], 0.0f, 0.0f);
    } else {
        PaneState_MoveFromCenter(menu->slotPanes[4], -(f32)(0.5f * (mcW(menu->slotPanes[4]) - menu->slotPanes[4]->f18) + (mcW(menu->slotPanes[0]) - menu->slotPanes[0]->f18)), 0.0f);
        PaneState_MoveFromCenter(menu->slotPanes[5], 0.5f * (mcW(menu->slotPanes[5]) - menu->slotPanes[5]->f18) + (mcW(menu->slotPanes[1]) - menu->slotPanes[1]->f18), 0.0f);
        PaneState_MoveFromCenter(menu->slotPanes[6], 0.0f, -(f32)(0.5f * (mcH(menu->slotPanes[6]) - menu->slotPanes[6]->f1c) + (mcH(menu->slotPanes[2]) - menu->slotPanes[2]->f1c)));
        PaneState_MoveFromCenter(menu->slotPanes[7], 0.0f, 0.5f * (mcH(menu->slotPanes[7]) - menu->slotPanes[7]->f1c) + (mcH(menu->slotPanes[3]) - menu->slotPanes[3]->f1c));
    }
}

// Shows a newly requested menu message (f54 = requested id, f50 = shown id).
// Error/notice ids open the popup message window; the rest are formatted into the
// menu's text box, with "Yes"/"No" choice labels filled in for question messages.
// A popup still open (f2174 == 1) is closed first and the message shown next frame.
void MemCardMenu_UpdateMessage(MemCardMenu* menu) {
    if (menu->f54 != menu->f50 && menu->f54 != 0) {
        if (menu->f2174 == 0) {
            menu->f50 = menu->f54;
            u32 msgId = menu->f50;
            if (msgId == 0x6b || msgId - 0x6c <= 2 || msgId - 0x70 <= 1 || msgId == 0x77 || msgId == 0x7c) {
                MsgWindow_Open(gMsgWindow, msgId, 0, NULL);
                menu->f2173 = 0;
                menu->f2174 = 2;
                if (menu->f216f != 0) {
                    menu->f1c[0]->f22 = 0;
                    menu->f1c[1]->f22 = 0;
                    menu->f216f = 2;
                }
                strcpy(menu->f10->getStringPtr(), "");
            } else {
                char* yesText = ((J2DTextBox*)menu->screen->search('Tyes01'))->getStringPtr();
                FormatChoiceMessage(menu->f88, menu->f50, 0, yesText, ((J2DTextBox*)menu->screen->search('Tno01'))->getStringPtr());
                msgId = menu->f50;
                if (msgId == 0x6f || msgId == 0x72 || msgId == 0x76 || msgId == 0x7b || msgId == 0x7d || msgId == 0x82 || msgId == 0x86 || msgId == 0x87) {
                    f32 x0, x1, y0, y1;
                    fn_8037EB0C(&x0, &y0, &x1, &y1, &menu->f2170);
                    if (menu->f216f != 3) {
                        menu->f1c[0]->f22 = 0;
                        menu->f1c[1]->f22 = 0;
                        menu->f216f = 1;
                    }
                    // Cut the "Yes" label at the first full-width space (Shift-JIS 0x8140).
                    for (s32 i = 0; yesText[i] != 0; i++) {
                        if ((u8)yesText[i] == 0x81 && (u8)yesText[i + 1] == 0x40) {
                            yesText[i] = 0;
                            break;
                        }
                    }
                    strcpy(menu->f10->getStringPtr(), menu->f88);
                } else {
                    if (menu->f216f != 0) {
                        menu->f1c[0]->f22 = 0;
                        menu->f1c[1]->f22 = 0;
                        menu->f216f = 2;
                    }
                    strcpy(menu->f10->getStringPtr(), menu->f88);
                }
            }
            if (menu->f2177) {
                menu->f84 = 0;
                strcpy(menu->f0c->getStringPtr(), menu->f88);
                menu->f216c = 0;
            } else {
                menu->f54 = menu->f50;
                menu->f86 = 0;
                menu->f216c = 1;
            }
            menu->f0c->setAlpha(0xff);
            menu->f10->setAlpha(0);
        } else if (menu->f2174 == 1) {
            menu->f2174 = 3;
        }
    }
}

void fn_803D5090(MemCardMenu* self) {
    if (self->f2174 == 1) {
        fn_80431174(gMsgWindow, self->f2170);
    }
    if (self->f216c != 0 && self->f216c != 2 && self->f216c != 1 && self->f216c != 3) {
        if (gSaveCardManager.state == 0 || gSaveCardManager.state == 1) {
            if (!fn_802B1DCC(lbl_8053ACA8) && !self->f216e && !self->f1b4) {
                self->f216c = 5;
                self->f2175 = 1;
            }
        }
    }
    if (self->f216c < 0x18) {
        (gMemCardMenu->*lbl_804B0168[self->f216c])();
    }
    MemCardMenu_UpdateMessage(self);
    gSaveCardManager.state = 2;
    if (self->f2174 == 2) {
        if (self->f2173 > 0x48) {
            self->f2173 = 0x50;
        } else {
            self->f2173 += 8;
        }
        if (fn_804317AC(gMsgWindow)) {
            self->f2173 = 0x50;
            self->f2174 = 1;
        }
    } else if (self->f2174 == 3) {
        if (self->f2173 < 8) {
            self->f2173 = 0;
        } else {
            self->f2173 -= 8;
        }
        if (fn_80431740(gMsgWindow)) {
            self->f2173 = 0;
            self->f2174 = 0;
        }
    }
}

#pragma opt_propagation off
// Draws the memory card menu. While choosing a slot (step 3) the cursor blinks on a
// 60-frame cycle and bounces for 10 frames after a move, following the selected slot;
// then the screen, the fade picture (when fading) and the overlays are drawn.
void MemCardMenu_Draw(MemCardMenu* self) {
    f32 square;
    Graphics_SetOrthoPort(gGraphicsMgr);
    if (self->f216f == 3) {
        f32 bounce = 0.0f;
        f32 alpha;
        if (self->f82 > 0) {
            if (self->f82 == 1) self->f80 = 30;
            s32 t = self->f82 < 5 ? self->f82 : 10 - self->f82;
            bounce = 5.0f * (f32)(t * t) / 25.0f;
            if (self->f82 < 10) self->f82++; else self->f82 = 0;
        }
        self->f80++;
        if (self->f80 >= 60) self->f80 = 0;
        if (self->f80 < 30) {
            square = self->f80 * self->f80;
            f32 curve = square / 900.0f;
            alpha = curve * (f32)self->f28->f28;
        } else {
            s32 t = self->f80 - 30;
            f32 one = 1.0f;
            square = t * t;
            f32 curve = one - square / 900.0f;
            alpha = curve * (f32)self->f28->f28;
        }
        ((J2DPane*)self->f28->pane)->setAlpha((u8)alpha);
        self->screen->search('Paccur01')->setAlpha((u8)alpha);
        if (self->f2171 == 0) {
            PaneState_MoveFromCenter(self->f28, 0.0f, bounce);
            PaneState_MoveFromCenter(self->f1c[0], 0.0f, bounce);
            PaneState_MoveFromCenter(self->f1c[1], 0.0f, 0.0f);
        } else {
            PaneState_MoveFromCenter(self->f28, self->f1c[1]->f8 - self->f1c[0]->f8, bounce);
            PaneState_MoveFromCenter(self->f1c[0], 0.0f, 0.0f);
            PaneState_MoveFromCenter(self->f1c[1], 0.0f, bounce);
        }
        // the cursor follows a new selection once its bounce is over
        if (0.0f == bounce && self->f2171 != self->f2170) self->f2171 = self->f2170;
    }
    self->screen->draw(0.0f, 0.0f, gGraphicsMgr->ctx);
    if (self->f2174) {
        self->f08->setAlpha(self->f2173);
        self->f08->draw(-1.0f, -1.0f, 611.0f, 451.0f, false, false, false);
        fn_804316EC(gMsgWindow);
    }
    if (self->f2176) fn_80440EE8(lbl_8053AED8);
}
#pragma opt_propagation reset
void fn_803D5554(MemCardMenu* self) {
    MsgWindow_ResetOffscreen(gMsgWindow);
    self->f54 = 0;
    self->f50 = 0;
    self->f216e = 0;
    self->f78 = 0;
    self->f88[0] = 0;
    self->f2170 = 0;
    self->f2171 = 0;
    self->f7c = -1;
    self->f84 = 0;
    self->f216f = 0;
    self->f80 = 0;
    self->f82 = 0;
    self->f86 = 0;
    self->f2174 = 0;
    self->f2173 = 0;
    self->f2177 = 0;
    self->f2175 = 0;
    self->f1b4 = 0;
    self->f2170 = 0;
    self->f54 = 0x7b;
    self->f2177 = 1;
    self->f216c = 2;
    self->f14->vis->set(0);
    self->f14->f26 = 0;
    PaneState_MoveFromCenter(self->f18, 0.0f, -480.0f);
    self->f18->f22 = 0;
    for (s32 i = 0; i < 2; i++) {
        PaneState_MoveFromCenter(self->f1c[i], 0.0f, 200.0f);
        self->f1c[i]->f22 = 0;
    }
    PaneState_MoveFromCenter(self->f24, 0.0f, -250.0f);
    self->f24->f22 = 0;
    self->f28->pane->visible = 0;
    for (s32 i = 0; i < 8; i++) {
        PaneState_ScaleFromCenter(self->slotPanes[i], 2.0f, 2.0f);
        self->slotPanes[i]->f24 = 0;
        self->slotPanes[i]->vis->set(0);
        self->slotPanes[i]->f26 = 0;
    }
    MemCardMenu_AlignSlotFrame(self);
    gGameSharedState[SHARED_FLAG_OFFSET(0x243)] = 0;
}

// Animate the menu entrance and reveal the cursor once all panes settle.
void MemCardMenu::fn_803D4770() {
    int frameStart;
    int pairStart;
    int pairDuration;
    int pairStagger;
    int frameDuration;
    u8 fadeDone;
    u8 slideDone;
    u8 entryDone;
    u8 pairDone;
    u8 frameDone;
    int slideDuration;
    int entryStart;
    int entryDuration;
    int slideStart;
    int settleDuration;
    MemCardMenu* self = this;
    fadeDone = 0;
    slideDone = 0;
    entryDone = 0;
    pairDone = 0;
    frameDone = 0;
    const MemCardEntranceTiming* timing = (const MemCardEntranceTiming*)(gMenuSettings + 0xc8);
    int fadeStart = timing->fadeStart;
    int fadeDuration = timing->fadeDuration;
    slideStart = timing->slideStart;
    slideDuration = timing->slideDuration;
    entryStart = timing->entryStart;
    entryDuration = timing->entryDuration;
    settleDuration = timing->settleDuration;
    pairStart = timing->pairStart;
    pairDuration = timing->pairDuration;
    pairStagger = timing->pairStagger;
    frameStart = timing->frameStart;
    frameDuration = timing->frameDuration;
    self->f84++;
    int currentFrame = self->f84;
    if (currentFrame > fadeStart) {
        u8 alphaDone = PaneState_FadeAlpha(self->f14, fadeDuration, 0, self->f14->f28);
        fadeDone = alphaDone;
    }
    if (self->f84 > slideStart) {
        slideDone = PaneState_SlideY(self->f24, slideDuration, -250.0f, 0.0f, 0);
        if (self->f2176) {
            PaneState_SlideY(self->f4c, slideDuration, -200.0f, 0.0f, 0);
        }
    }
    if (self->f84 > entryStart + entryDuration) {
        entryDone = PaneState_SlideY(self->f18, settleDuration, 26.0f, 0.0f, 0);
    } else if (self->f84 > entryStart) {
        PaneState_SlideY(self->f18, entryDuration, -480.0f, 26.0f, 0);
    }
    for (int i = 0; i < 2; i++) {
        if (self->f84 > pairStart + i * pairStagger) {
            pairDone = PaneState_SlideY(self->f1c[i], pairDuration, 200.0f, 0.0f, 0);
        }
    }
    if (self->f84 > frameStart) {
        for (int j = 0; j < MC_SLOT_PANE_COUNT; j++) {
            frameDone = PaneState_ScaleCentered(self->slotPanes[j], frameDuration, 2.0f, 1.0f);
            PaneState_FadeAlpha(self->slotPanes[j], frameDuration, 0, self->slotPanes[j]->f28);
        }
        MemCardMenu_AlignSlotFrame(self);
    }
    if (fadeDone && slideDone && entryDone && pairDone && frameDone) {
        self->f216f = 3;
        self->f80 = 0x1e;
        self->f28->pane->visible = 1;
        self->f216c = self->f216d;
    }
}

// Animates a message change: slides the two panels in or out (staggered), cross-fades the old and
// new text boxes, and once everything has finished copies the new text in and returns to the next state.
void MemCardMenu::fn_803D4484() {
    int fadeStart = *(s16*)(gMenuSettings + 0xe4);
    int fadeLength = *(s16*)(gMenuSettings + 0xe6);
    int slideDelay = *(s16*)(gMenuSettings + 0xe8);
    int slideLength = *(s16*)(gMenuSettings + 0xea);
    int slideStagger = *(s16*)(gMenuSettings + 0xec);
    MemCardMenu* self = this;
    u8 done[3];
    done[2] = 0;
    self->f86++;
    done[1] = 0;
    done[0] = 0;
    if (self->f216f == 1) {
        for (s32 i = 0; i < 2; i++) {
            if (self->f86 > slideDelay + i * slideStagger) {
                done[i] = PaneState_SlideY(self->f1c[i], slideLength, 200.0f, 0.0f, 0);
            }
        }
        if (done[0] && done[1]) {
            self->f216f = 3;
            self->f80 = 0x1e;
            self->f28->pane->visible = 1;
        }
    } else if (self->f216f == 2) {
        for (s32 i = 0; i < 2; i++) {
            if (self->f86 > slideDelay + i * slideStagger) {
                done[i] = PaneState_SlideY(self->f1c[i], slideLength, 0.0f, 200.0f, 0);
            }
        }
        if (self->f86 > slideDelay + 1) {
            self->f28->pane->visible = 0;
        }
        if (done[0] && done[1]) {
            self->f216f = 0;
        }
    } else {
        done[1] = 1;
        done[0] = 1;
    }
    if (self->f86 > fadeStart) {
        f32 progress = (f32)(self->f86 - fadeStart) / (f32)fadeLength;
        self->f0c->setAlpha((u8)(255.0f * (1.0f - progress)));
        self->f10->setAlpha((u8)(255.0f * progress));
        if (self->f86 >= fadeLength + fadeStart) {
            done[2] = 1;
        }
    }
    if (done[0] && done[1] && done[2]) {
        if ((u32)self->f54 == 0x80) {
            PlayMenuSound(gSoundMgr, 0x5b, -1);
        }
        strcpy(self->f0c->getStringPtr(), self->f88);
        self->f0c->setAlpha(0xff);
        self->f10->setAlpha(0);
        self->f216c = self->f216d;
    }
}

void MemCardMenu::fn_803D35C4() {
    OSResetSystem(1, 1, 1);
}

void MemCardMenu::fn_803D35F0() {
    MemCardMenu* self = this;
    if (Pad_IsTriggered(gPadState, 1, -1)) {
        if (self->f2170 != 0) {
            self->f2170--;
            self->f2171 = self->f2170;
            self->f82 = 1;
            PlayMenuSound(gSoundMgr, 0x26, -1);
        }
    } else if (Pad_IsTriggered(gPadState, 2, -1)) {
        if (self->f2170 < 1) {
            self->f2170++;
            self->f2171 = self->f2170;
            self->f82 = 1;
            PlayMenuSound(gSoundMgr, 0x26, -1);
        }
    } else if (Pad_IsTriggered(gPadState, 0x100, -1)) {
        self->f2171 = self->f2170;
        if (self->f2170 == 0) {
            self->f54 = 0;
            self->f216c = 0xd;
            PlayMenuSound(gSoundMgr, 0xb, -1);
        } else {
            self->f2170 = 0;
            self->f54 = 0x7b;
            self->f2177 = 0;
            self->f216d = 2;
            PlayMenuSound(gSoundMgr, 0xc, -1);
        }
        self->f82 = 1;
    }
}

void MemCardMenu::fn_803D373C() {
    MemCardMenu* self = this;
    if (Pad_IsTriggered(gPadState, 1, -1)) {
        if (self->f2170 != 0) {
            self->f2170--;
            self->f2171 = self->f2170;
            self->f82 = 1;
            PlayMenuSound(gSoundMgr, 0x26, -1);
        }
    } else if (Pad_IsTriggered(gPadState, 2, -1)) {
        if (self->f2170 < 1) {
            self->f2170++;
            self->f2171 = self->f2170;
            self->f82 = 1;
            PlayMenuSound(gSoundMgr, 0x26, -1);
        }
    } else if (Pad_IsTriggered(gPadState, 0x100, -1)) {
        self->f2171 = self->f2170;
        if (self->f2170 == 0) {
            self->f2170 = 1;
            self->f54 = 0x87;
            self->f2177 = 0;
            self->f216d = 0xc;
            PlayMenuSound(gSoundMgr, 0xb, -1);
        } else {
            self->f2170 = 0;
            self->f54 = 0x7b;
            self->f2177 = 0;
            self->f216d = 2;
            PlayMenuSound(gSoundMgr, 0xc, -1);
        }
        self->f82 = 1;
    }
}

void MemCardMenu::fn_803D3898() {
    MemCardMenu* self = this;
    if (self->f7c > 0) {
        self->f7c--;
    }
    if (Pad_IsTriggered(gPadState, 0x1300, -1) || self->f7c == 0) {
        self->f7c = -1;
        self->f54 = 0;
        self->f216c = 5;
        self->f2175 = 1;
        PlayMenuSound(gSoundMgr, 0xb, -1);
    }
}

void MemCardMenu::fn_803D3928() {
    MemCardMenu* self = this;
    s32 r = fn_803B9C5C(&gSaveCardManager);
    if (r == 1) {
        self->f54 = 0x74;
        self->f2177 = 0;
        self->f216d = 0xa;
        self->f216e = 0;
        gGameSharedState[SHARED_FLAG_OFFSET(0x24c)] = 0;
        self->f7c = 0x5a;
    } else if (r == 2) {
        self->f54 = 0x75;
        self->f2177 = 0;
        self->f216d = 0x17;
        self->f216e = 0;
        gGameSharedState[SHARED_FLAG_OFFSET(0x24c)] = 0;
    }
}

void MemCardMenu::fn_803D39C8() {
    MemCardMenu* self = this;
    if (Pad_IsTriggered(gPadState, 1, -1)) {
        if (self->f2170 != 0) {
            self->f2170--;
            self->f2171 = self->f2170;
            self->f82 = 1;
            PlayMenuSound(gSoundMgr, 0x26, -1);
        }
    } else if (Pad_IsTriggered(gPadState, 2, -1)) {
        if (self->f2170 < 1) {
            self->f2170++;
            self->f2171 = self->f2170;
            self->f82 = 1;
            PlayMenuSound(gSoundMgr, 0x26, -1);
        }
    } else if (Pad_IsTriggered(gPadState, 0x100, -1)) {
        self->f2171 = self->f2170;
        if (self->f2170 == 0) {
            self->f54 = 0x73;
            self->f2177 = 0;
            self->f216d = 9;
            fn_803B9DDC(&gSaveCardManager);
            self->f216e = 1;
            gGameSharedState[SHARED_FLAG_OFFSET(0x24c)] = 1;
            PlayMenuSound(gSoundMgr, 0xb, -1);
        } else {
            self->f54 = 0x71;
            self->f2177 = 0;
            self->f216d = 6;
            PlayMenuSound(gSoundMgr, 0xc, -1);
        }
        self->f82 = 1;
    }
}

void MemCardMenu::fn_803D3B38() {
    MemCardMenu* self = this;
    if (Pad_IsTriggered(gPadState, 1, -1)) {
        if (self->f2170 != 0) {
            self->f2170--;
            self->f2171 = self->f2170;
            self->f82 = 1;
            PlayMenuSound(gSoundMgr, 0x26, -1);
        }
    } else if (Pad_IsTriggered(gPadState, 2, -1)) {
        if (self->f2170 < 1) {
            self->f2170++;
            self->f2171 = self->f2170;
            self->f82 = 1;
            PlayMenuSound(gSoundMgr, 0x26, -1);
        }
    } else if (Pad_IsTriggered(gPadState, 0x100, -1)) {
        self->f2171 = self->f2170;
        if (self->f2170 == 0) {
            self->f2170 = 1;
            self->f54 = 0x72;
            self->f2177 = 0;
            self->f216d = 8;
            PlayMenuSound(gSoundMgr, 0xb, -1);
        } else {
            self->f54 = 0x71;
            self->f2177 = 0;
            self->f216d = 6;
            PlayMenuSound(gSoundMgr, 0xc, -1);
        }
        self->f82 = 1;
    }
}

void MemCardMenu::fn_803D3C90() {
    MemCardMenu* self = this;
    if (Pad_IsTriggered(gPadState, 0x1300, -1)) {
        if (self->f50 == 0x70) {
            self->f54 = 0x85;
            self->f2177 = 0;
            self->f216d = self->f216c;
        } else if (self->f50 == 0x85) {
            self->f2170 = 1;
            self->f54 = 0x86;
            self->f2177 = 0;
            self->f216d = 0xb;
        } else {
            self->f2170 = 0;
            self->f54 = 0x7b;
            self->f2177 = 0;
            self->f216d = 2;
        }
        PlayMenuSound(gSoundMgr, 0xb, -1);
    }
}

void MemCardMenu::fn_803D3D50() {
    MemCardMenu* self = this;
    switch (SaveCard_GetStatus(&gSaveCardManager, 0)) {
    case 0:
        self->f54 = 0x6b;
        self->f2177 = 0;
        self->f216d = 6;
        break;
    case 8:
        self->f54 = 0x6c;
        self->f2177 = 0;
        self->f216d = 6;
        break;
    case 9:
        self->f54 = 0x6d;
        self->f2177 = 0;
        self->f216d = 6;
        break;
    case 10:
        self->f54 = 0x6e;
        self->f2177 = 0;
        self->f216d = 6;
        break;
    case 6:
    case 7:
        self->f2170 = 1;
        self->f54 = 0x6f;
        self->f2177 = 0;
        self->f216d = 7;
        break;
    case 11:
    case 12:
        self->f54 = 0x70;
        self->f2177 = 0;
        self->f216d = 6;
        break;
    case 2:
        if (self->f2175) {
            self->f2170 = 0;
            self->f54 = 0x7b;
            self->f2177 = 0;
            self->f216d = 2;
        } else {
            fn_803B9B8C(&gSaveCardManager);
            self->f216c = 0x16;
        }
        break;
    case 1:
        self->f2170 = 1;
        self->f54 = 0x76;
        self->f2177 = 0;
        self->f216d = 14;
        break;
    default:
        self->f54 = 0;
        break;
    }
}

void MemCardMenu::fn_803D3EC8() {
    int t1;
    int t2;
    int t3;
    int t4;
    int t5;
    int t6;
    u8 a;
    u8 b;
    u8 c;
    MemCardMenu* self = this;
    a = 0;
    b = 0;
    c = 0;
    int t0 = *(s16*)(gMenuSettings + 0xee);
    t1 = *(s16*)(gMenuSettings + 0xf0);
    t2 = *(s16*)(gMenuSettings + 0xf2);
    t3 = *(s16*)(gMenuSettings + 0xf4);
    t4 = *(s16*)(gMenuSettings + 0xf6);
    t5 = *(s16*)(gMenuSettings + 0xf8);
    t6 = *(s16*)(gMenuSettings + 0xfa);
    self->f84++;
    if (self->f84 > t0) {
        a = PaneState_SlideY(self->f24, t1, 0.0f, 480.0f, 0);
        if (self->f2176) {
            PaneState_SlideY(self->f4c, t1, 0.0f, -200.0f, 0);
        }
        PaneState_FadeAlpha(self->f14, t1, self->f14->f28, 0);
        for (int i = 0; i < 8; i++) {
            PaneState_ScaleCentered(self->slotPanes[i], t1, 1.0f, 2.0f);
            PaneState_FadeAlpha(self->slotPanes[i], t1, self->slotPanes[i]->f28, 0);
        }
        MemCardMenu_AlignSlotFrame(self);
    }
    if (self->f84 > t2) {
        b = PaneState_SlideY(self->f18, t3, 0.0f, 480.0f, 0);
    }
    for (int i = 0; i < 2; i++) {
        if (self->f84 > t4 + i * t6) {
            c = PaneState_SlideY(self->f1c[i], t5, 0.0f, 200.0f, 0);
        }
    }
    if (a && b && c) {
        self->f216c = self->f216d;
    }
}

// Handle left/right selection and start the exit animation when A confirms the choice.
void MemCardMenu::fn_803D4068() {
    MemCardMenu* menu = this;
    if (Pad_IsTriggered(gPadState, MC_PAD_LEFT, -1)) {
        if (menu->f2170 != 0) {
            menu->f2170--;
            menu->f2171 = menu->f2170;
            menu->f82 = 1;
            PlayMenuSound(gSoundMgr, MC_SOUND_MOVE, -1);
        }
    } else if (Pad_IsTriggered(gPadState, MC_PAD_RIGHT, -1)) {
        if (menu->f2170 < 1) {
            menu->f2170++;
            menu->f2171 = menu->f2170;
            menu->f82 = 1;
            PlayMenuSound(gSoundMgr, MC_SOUND_MOVE, -1);
        }
    } else if (Pad_IsTriggered(gPadState, MC_PAD_A, -1)) {
        menu->f18->f22 = 0;
        menu->f1c[0]->f22 = 0;
        menu->f1c[1]->f22 = 0;
        menu->f14->f26 = 0;
        for (s32 paneIndex = 0; paneIndex < MC_SLOT_PANE_COUNT; paneIndex++) {
            menu->slotPanes[paneIndex]->f24 = 0;
            menu->slotPanes[paneIndex]->f26 = 0;
        }
        menu->f24->f22 = 0;
        if (menu->f2176) {
            menu->f4c->f22 = 0;
        }
        menu->f28->pane->visible = 0;
        menu->f84 = 0;
        menu->f216f = 2;
        menu->f2171 = menu->f2170;
        if (menu->f2174) {
            MsgWindow_ResetTimer(gMsgWindow);
            menu->f2173 = 0;
        }
        if (menu->f2170 == 0) {
            menu->f216d = MC_EXIT_ACCEPT;
            PlayMenuSound(gSoundMgr, MC_SOUND_ACCEPT, -1);
        } else {
            menu->f216d = MC_EXIT_CANCEL;
            PlayMenuSound(gSoundMgr, MC_SOUND_CANCEL, -1);
        }
        menu->f216c = MC_STATE_EXIT_ANIMATION;
        menu->f82 = 1;
    }
}


}

// ---- from src/Game/fn_803D5710.cpp ----
// vtable slot 2 (byte offset 8) - see [[reference_fsa_virtual_dispatch_codegen_trick]].
struct DtorSlot2 {
	virtual void destroy(s32 freeFlag);
};

extern "C" void getTotalFreeSize__7JKRHeapFv(void* p);
extern "C" void __dl__FPv(void* this_);
extern void* gMemCardMenuVtable[];
extern u8 gGameSharedState[];

static inline void DispatchSlot2(char* slot) {
	DtorSlot2* obj = *(DtorSlot2**)slot;
	if (obj != 0) {
		obj->destroy(1);
	}
	*(void**)slot = 0;
}

// fn_803D5710 - actor@gMemCardMenuVtable: destructor (0x1D0). Standard
// DESTROYBASE template: manager-notify (getTotalFreeSize__7JKRHeapFv on
// gGameSharedState->0x8) first, then owned-sub-object teardown: singles at
// 0x4/0x8/0x14, a single+2-element-array pair (0x18 then 0x1c-0x20), a
// single (0x24), then another single+8-element-array pair (0x28 then
// 0x2c-0x48), finished by the standard "> 0 means also deallocate"
// conditional chain to __dl__FPv.
extern "C" void* fn_803D5710(void* this_, s16 how) {
	if (this_ != 0) {
		*(void**)this_ = gMemCardMenuVtable;
		void* mgr = *(void**)(gGameSharedState + 0x8);
		getTotalFreeSize__7JKRHeapFv(mgr);

		char* t = (char*)this_;

		DispatchSlot2(t + 0x4);
		DispatchSlot2(t + 0x8);
		DispatchSlot2(t + 0x14);

		DispatchSlot2(t + 0x18);
		for (s32 i = 0; i < 2; i++) {
			DispatchSlot2(t + 0x1c + i * 4);
		}

		DispatchSlot2(t + 0x24);

		DispatchSlot2(t + 0x28);
		for (s32 j = 0; j < 8; j++) {
			DispatchSlot2(t + 0x2c + j * 4);
		}

		gMemCardMenu = 0;
		if (how > 0) {
			__dl__FPv(this_);
		}
	}
	return this_;
}

extern "C" void* GetSharedArchiveResource(u32 type, const char* name);
extern "C" void PaneState_Init(void* obj, void* pane);
extern "C" void PaneState_MoveFromCenter(void* a, f32 x, f32 y);
extern "C" void fn_80440BF4(void* a, s32 b);
extern "C" void fn_80440C6C(void* a, s32 b);
extern "C" void FormatMessageAndMeasure(char* a, s32 b, s32 c, s32 d, s32 e);
extern void setPriority__9J2DScreenFPCcUlP10JKRArchive(void* self, const char* name, u32 flags, void* archive);
extern const f32 lbl_805434C0;
extern f32 lbl_805434C8;
static const u64 sSlotTags[8] = {
    'Psl01', 'Psl02', 'Psl03', 'Psl04', 'Psl05', 'Psl06', 'Psl07', 'Psl08',
};
extern u8 lbl_80476F20[];
extern void* gMsgMgr;
extern void* lbl_804AF86C[];
typedef void* (*VtSearch)(void*, u32, u32, u32);
extern "C" void* __nw__FUl(u32 size);
extern "C" MemCardMenu* MemCardMenu_Init(MemCardMenu* menu, JKRArchive* archive, u8 resetSharedPane) {
	// Load the save screen and cache the text bounds and pane states used by its animations.
	*(void**)menu = gMemCardMenuVtable;
	getTotalFreeSize__7JKRHeapFv(*(void**)(gGameSharedState + 0x8));
	gMemCardMenu = menu;
	menu->f2176 = resetSharedPane;
	menu->f54 = 0;
	menu->f50 = 0;
	menu->f216e = 0;
	menu->f78 = 0;
	menu->f216d = 2;
	menu->f216c = 2;
	menu->f88[0] = 0;
	menu->f2170 = 0;
	menu->f2171 = 0;
	memset(menu->entries, 0, sizeof(menu->entries));
	memset(menu->work, 0, sizeof(menu->work));
	menu->f7c = -1;
	menu->f84 = 0;
	menu->f216f = 0;
	menu->f2174 = 0;
	menu->f2173 = 0;
	menu->f2177 = 0;
	menu->f2175 = 0;
	menu->f1b4 = 0;

	menu->screen = new J2DScreen();
	menu->screen->setPriority("save.blo", 0x1100000, archive);
	((J2DPane*)menu->screen->search('Paccur02'))->setAlpha(0x9c);
#if defined(VERSION_G4SP01)
	void* blackTexture = (*(JKRArchive**)(gGameContext + GAME_UI_ARCHIVE))->getResource('TIMG', "kk_black.bti");
#else
	void* blackTexture = GetSharedArchiveResource('TIMG', "kk_black.bti");
#endif
	menu->f08 = new J2DPicture((const ResTIMG*)blackTexture);
	menu->f08->setBlackWhite(JUtility::TColor(0xff), JUtility::TColor(0));
	menu->f0c = (J2DTextBox*)menu->screen->search('Tsave01');
	menu->f10 = (J2DTextBox*)menu->screen->search('Tsave02');
#if !defined(VERSION_G4SJ01)
	menu->saveText.x[0] = menu->f0c->getBounds()->i.x;
	menu->saveText.x[1] = menu->f10->getBounds()->i.x;
	menu->saveText.y[0] = menu->f0c->getBounds()->i.y;
	menu->saveText.y[1] = menu->f10->getBounds()->i.y;
	menu->saveText.width[0] = ((MCBounds*)menu->f0c)->x1 - ((MCBounds*)menu->f0c)->x0;
	menu->saveText.width[1] = ((MCBounds*)menu->f10)->x1 - ((MCBounds*)menu->f10)->x0;
	menu->saveText.unk_70[1] = lbl_805434C0;
	menu->saveText.unk_70[0] = lbl_805434C0;
#endif
	menu->f0c->setFont(*(JUTFont**)((u8*)gMsgMgr + MSG_MGR_FONT));
	menu->f10->setFont(*(JUTFont**)((u8*)gMsgMgr + MSG_MGR_FONT));

	JUTFont* font = *(JUTFont**)((u8*)gMsgMgr + MSG_MGR_FONT);
	((J2DTextBox*)menu->screen->search('Tno01'))->setFont(font);
	font = *(JUTFont**)((u8*)gMsgMgr + MSG_MGR_FONT);
	((J2DTextBox*)menu->screen->search('Tyes01'))->setFont(font);
	FORMAT_PANE_MESSAGE(menu->screen->search('Tyes01'), MC_MESSAGE_YES);
	FORMAT_PANE_MESSAGE(menu->screen->search('Tno01'), MC_MESSAGE_NO);

	menu->f14 = new MCAlpha;
	PaneState_Init(menu->f14, menu->screen->search('Psaback'));
	menu->f18 = (MCAnim*)new MCAlpha;
	PaneState_Init(menu->f18, menu->screen->search('Psabbk03'));
	menu->f1c[0] = (MCAnim*)new MCAlpha;
	PaneState_Init(menu->f1c[0], menu->screen->search('Pyesb04'));
	menu->f1c[1] = (MCAnim*)new MCAlpha;
	PaneState_Init(menu->f1c[1], menu->screen->search('Pnob04'));
	menu->f24 = (MCAnim*)new MCAlpha;
	PaneState_Init(menu->f24, menu->screen->search('Ptopbb07'));
	menu->f28 = (MCPaneHolder*)new MCAlpha;
	PaneState_Init(menu->f28, menu->screen->search('Paccur02'));

	for (int slot = 0; slot < MC_SLOT_PANE_COUNT; slot++) {
		menu->slotPanes[slot] = new MCAlpha;
		PaneState_Init(menu->slotPanes[slot], menu->screen->search(sSlotTags[slot]));
	}

	menu->f4c = (MCAnim*)*(void**)((u8*)lbl_8053AED8 + 8);
	if (menu->f2176 != 0) {
		fn_80440C6C(lbl_8053AED8, 0);
		fn_80440BF4(lbl_8053AED8, 0);
		PaneState_MoveFromCenter(menu->f4c, lbl_805434C0, lbl_805434C8);
		menu->f4c->f22 = 0;
	}
	menu->f80 = 0;
	menu->f82 = 0;
	menu->f86 = 0;
	return menu;
}

#include "JSystem/JAudio/JASFakeMatchFSA.h"
