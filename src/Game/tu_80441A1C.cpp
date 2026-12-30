#include "Game/PalMenuLayout.h"
#include "types.h"
#include "Game/PaneState.h"
struct MenuAnimParams80441 {
    u8 pad[0x8c];
    s16 appearFrames;
    s16 slideFrames;
    s16 slideDistance;
    s16 leaveFrames;
    s16 fadeFrames;
};

struct Menu80441A1C {
    u8 pad[8];
    PaneState* alphaPane;
    PaneState* movePane;
    s32 result;
    s32 player;
    s32 state;
    s32 timer;
};
#include "JSystem/J2D/J2DPane.h"
#include "JSystem/JAudio/JASFakeMatchFSA.h"
static inline void setPaneFrame(PaneState* pane, s32 frame) { pane->alphaFrame = frame; }
static inline void stepPaneFrame(PaneState* pane, s32 step) { pane->alphaFrame += step; }
static inline s32 getPaneFrame(const PaneState* pane) { return pane->alphaFrame; }
static inline void capPaneFrameTo(PaneState* pane, const s16& limit) {
    if (pane->alphaFrame > limit) pane->alphaFrame = limit;
}
static inline void countDown(s16* frame) {
    if ((s16)*frame > 0) *frame -= 1;
}
static inline void countUp(s16* frame) { *frame += 1; }
static inline s32 addHold(s32 frames) {
    frames += 2;
    return frames;
}
static inline void capFrame(s16* frame, const s16* limit) {
    if (*frame > *limit) *frame = *limit;
}
static inline void capPaneFrame(PaneState* pane, s32 limit) {
    if (pane->alphaFrame > limit) pane->alphaFrame = limit;
}

struct Slot0 {
    virtual void slot0(s32 arg);
};


extern "C" void __dl__FPv(void*);
extern "C" u8 lbl_804B19F0[];
extern "C" u32 lbl_8053AEE0;

struct fn_80442368_Obj {
    virtual void Release(int);
};

extern "C" void Graphics_SetOrthoPort(void* p);
extern "C" void draw__9J2DScreenFffPC14J2DGrafContext(void* screen, f32 x, f32 y, void* ctx);
extern "C" void* gGraphicsMgr;
extern "C" f32 lbl_80543D40;
extern "C" f32 lbl_80543D44;
extern "C" f32 lbl_80543D48;
extern "C" f32 lbl_80543D4C;
extern "C" f64 lbl_80543D50;
extern "C" f64 lbl_80543D58;
extern "C" u8 lbl_804AF86C[];
extern "C" u8 gMenuSettings[];
#define sAnimParams (*(MenuAnimParams80441*)gMenuSettings)

// Jumps to the closing animation: no pane starts further out than it can fade.
static inline void startLeave(Menu80441A1C* menu) {
    s32 alphaFrame = menu->alphaPane->alphaFrame;
    if (alphaFrame > sAnimParams.fadeFrames) {
        menu->alphaPane->alphaFrame = sAnimParams.fadeFrames;
    }
    s32 moveFrame = menu->movePane->alphaFrame;
    if (moveFrame > sAnimParams.leaveFrames + sAnimParams.fadeFrames) {
        menu->movePane->alphaFrame = sAnimParams.leaveFrames + sAnimParams.fadeFrames;
    }
    menu->state = 0xb;
}
// Adds the two frames a pane holds before it starts moving.
static inline void addHoldTo(s32* frames) {
    *frames += 2;
}
// Frame at which the move pane has finished sliding in.
static inline s32 getSlideEnd() {
    s32 end = sAnimParams.appearFrames + sAnimParams.slideFrames;
    return end + 2;
}
extern "C" void* gGameContext;
extern "C" void* gPadState;
extern "C" void* gSoundMgr;
extern "C" u8 fn_8030A258(void*, s32);
extern "C" u8 fn_8030A388(void*, s32);
extern "C" s32 PlayerIndexToPadChannel(s32);
extern "C" u8 AnimTable_IsField0xdcLessThan3(void*, s32);
extern "C" u8 AnimTable_IsField0xe0LessThan3(void*, s32);
extern "C" void* Pad_IsTriggered(void*, s32, s32);
extern "C" void Sound_StopBgm(void*, s32);
extern "C" void Sound_Resume(void*);
struct Unk80441A1CVt {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual void m6();
    virtual void m7(s32);
    virtual void m8();
    virtual void m9(s32);
};
extern "C" u8 lbl_8048FAF0[];
extern "C" u8 gGameSharedState[];
extern "C" void* gMsgMgr;
extern "C" void* __nw__FUl(unsigned long size);
extern "C" void __ct__9J2DScreenFv(void* self);
extern "C" void setPriority__9J2DScreenFPCcUlP10JKRArchive(void* pane, const char* name, unsigned long id, void* archive);
extern "C" void PaneState_Init(void* a, void* b);
extern "C" void PaneState_MoveFromCenter(void* a, f32 b, f32 c);
static inline void stepMoveEaseInPane(PaneState* pane, s32 t, Menu80441A1C* menu) {
    if (pane->alphaFrame < t) {
        pane->alphaFrame += 1;
        PaneState_MoveFromCenter(menu->movePane, 0.0f, ((f32)(menu->movePane->alphaFrame * menu->movePane->alphaFrame) / (f32)(t * t)) * (480.0f + (f32)sAnimParams.slideDistance) + -480.0f);
    }
}
struct J2DScreenVt {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual void m6();
    virtual void m7();
    virtual void m8();
    virtual void m9();
    virtual void m10();
    virtual void m11();
    virtual void m12();
    virtual void* m13(s32, s32, u32);
};
struct J2DScreenSearchVt {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual void m6();
    virtual void m7();
    virtual void m8();
    virtual void m9();
    virtual void m10();
    virtual void m11();
    virtual void m12();
    virtual void* search(u64);
};
struct J2DScreenObjVt {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual void m6();
    virtual void m7();
    virtual void m8();
    virtual void m9();
    virtual void m10();
    virtual void m11();
    virtual void m12();
    virtual void m13();
    virtual void m14();
    virtual void m15();
    virtual void m16();
    virtual void m17();
    virtual void m18();
    virtual void m19();
    virtual void m20();
    virtual void m21();
    virtual void m22();
    virtual void m23();
    virtual void m24();
    virtual void m25();
    virtual void m26();
    virtual void m27();
    virtual void m28();
    virtual void m29();
    virtual void m30();
    virtual void m31();
    virtual void m32();
    virtual void m33();
    virtual void m34();
    virtual void m35();
    virtual void m36();
    virtual void m37(void*);
};
struct Unk80442254Vt {
    virtual void m0() = 0;
    virtual void m1() = 0;
    virtual void m2() = 0;
    virtual void m3() = 0;
    virtual void m4() = 0;
    virtual void m5() = 0;
    virtual void m6() = 0;
    virtual void m7(s32) = 0;
    virtual void m8() = 0;
    virtual void m9() = 0;
    virtual void m10() = 0;
    virtual void m11() = 0;
    virtual void m12() = 0;
    virtual void* m13(s32, s32, u32, s32) = 0;
};
// Same screen object, with m13's tag taken as one u64 ('Twt01').
struct Unk80442254Vt2 {
    virtual void m0() = 0;
    virtual void m1() = 0;
    virtual void m2() = 0;
    virtual void m3() = 0;
    virtual void m4() = 0;
    virtual void m5() = 0;
    virtual void m6() = 0;
    virtual void m7(s32) = 0;
    virtual void m8() = 0;
    virtual void m9() = 0;
    virtual void m10() = 0;
    virtual void m11() = 0;
    virtual void m12() = 0;
    virtual void* m13(s32, u64, s32) = 0;
};
static inline const char* openMenuText(Menu80441A1C* menu, s32 result, s32 idx, s32 zero) {
    menu->movePane->field22 = zero;
    menu->result = result;
    menu->player = idx;
    menu->state = 1;
    menu->timer = zero;
    return ((J2DTextBox*)(*(Unk80442254Vt2**)((u8*)menu + 0x4))->m13(idx, 0x5477743031LL, zero))->getStringPtr();
}

static inline const char* openMenuTextR(Menu80441A1C* menu, s32 result, s32 idx, const s32& zero) {
    menu->movePane->field22 = zero;
    menu->result = result;
    menu->player = idx;
    menu->state = 1;
    menu->timer = zero;
    return ((J2DTextBox*)(*(Unk80442254Vt2**)((u8*)menu + 0x4))->m13(idx, 0x5477743031LL, zero))->getStringPtr();
}

extern "C" s32 fn_80441A1C(Menu80441A1C* menu) {
    u32 f = ((s32)((u8*)gGameContext)[0x83] >> (menu->player << 1)) & 3;
    if (f == 1) {
        if (fn_8030A258(gPadState, PlayerIndexToPadChannel(menu->player))) {
            startLeave(menu);
        }
    } else if (f == 2) {
        if (fn_8030A388(gPadState, PlayerIndexToPadChannel(menu->player))) {
            startLeave(menu);
        }
    }
    switch (menu->state) {
    case 1: {
        u32 f = ((s32)((u8*)gGameContext)[0x83] >> (menu->player << 1)) & 3;
        if (f == 2) {
            if (!AnimTable_IsField0xdcLessThan3(gPadState, PlayerIndexToPadChannel(menu->player))) {
                break;
            }
        }
        menu->timer++;
        if (menu->alphaPane->alphaFrame < sAnimParams.appearFrames + 2) {
            menu->alphaPane->alphaFrame++;
            s32 frame = menu->alphaPane->alphaFrame;
            s32 end = sAnimParams.appearFrames + 2;
            f32 ratio = (f32)(frame * frame) / (f32)(end * end);
            J2DPane* obj = menu->alphaPane->pane;
            obj->setAlpha(ratio * (f32)menu->alphaPane->alpha);
        }
        if (menu->timer >= 0x78) {
            menu->timer = 0;
            menu->state = 2;
        }
        break;
    }
    case 2: {
        menu->timer++;
        s16& frame = menu->movePane->alphaFrame;
        s32 t = sAnimParams.appearFrames + 2;
        int current = frame;
        if (current < t) {
            menu->movePane->alphaFrame++;
            int square = t * t;
            PaneState_MoveFromCenter(menu->movePane, 0.0f, ((f32)(menu->movePane->alphaFrame * menu->movePane->alphaFrame) / (f32)square) * (480.0f + (f32)sAnimParams.slideDistance) + -480.0f);
        }
        if (menu->movePane->alphaFrame >= t) {
            menu->state = 3;
        }
        break;
    }
    case 3: {
        menu->timer++;
        s32 t = sAnimParams.appearFrames + 2 + sAnimParams.slideFrames;
        s16 f = menu->movePane->alphaFrame;
        if (f < t) {
            menu->movePane->alphaFrame = f + 1;
            PaneState_MoveFromCenter(menu->movePane, 0.0f, (f32)sAnimParams.slideDistance * ((f32)((t - menu->movePane->alphaFrame) * (t - menu->movePane->alphaFrame)) / (f32)(sAnimParams.slideFrames * sAnimParams.slideFrames)));
        }
        if (menu->movePane->alphaFrame >= t) {
            menu->state = 4;
        }
        break;
    }
    case 4:
        menu->timer += 1;
        if (menu->timer >= 0xb4) {
            menu->timer = 0;
            menu->state = 5;
        }
        break;
    case 5:
        menu->timer += 1;
        if (menu->timer >= 0xb4) {
            capPaneFrame(menu->movePane, 0xa);
            menu->state = 0xd;
        }
        break;
    case 6: {
        if (Pad_IsTriggered(gPadState, 0x1300, -1)) {
            capPaneFrame(menu->movePane, 0xa);
            menu->state = 0xd;
            break;
        }
        s32 sh;
        s32 cnt1;
        s32 cnt2;
        s32 i;
        cnt1 = 0;
        cnt2 = 0;
        i = 0;
        sh = 0;
        for (; i < 4; i++, sh += 2) {
            if (((u32)((s32)((u8*)gGameContext)[0x83] >> sh) & 3) != 0) {
                cnt1++;
                if (((u32)((s32)((u8*)gGameContext)[0x83] >> sh) & 3) == 1) {
                    if (!AnimTable_IsField0xdcLessThan3(gPadState, PlayerIndexToPadChannel(i))) {
                        cnt2++;
                    }
                }
                if (((u32)((s32)((u8*)gGameContext)[0x83] >> sh) & 3) == 2) {
                    if (!AnimTable_IsField0xe0LessThan3(gPadState, PlayerIndexToPadChannel(i))) {
                        cnt2++;
                    }
                }
            }
        }
        if (cnt1 != cnt2) {
            break;
        }
        menu->timer = 0;
        menu->state = 5;
        break;
    }
    case 11: {
        s32 sum = sAnimParams.leaveFrames + sAnimParams.fadeFrames;
        if (menu->alphaPane->alphaFrame > 0 && menu->alphaPane->alphaFrame >= menu->movePane->alphaFrame) {
            menu->alphaPane->alphaFrame -= 1;
            f32 ratio = ((f32)(menu->alphaPane->alphaFrame * menu->alphaPane->alphaFrame) / (f32)(sAnimParams.fadeFrames * sAnimParams.fadeFrames));
            J2DPane* obj = menu->alphaPane->pane;
            obj->setAlpha(ratio * (f32)menu->alphaPane->alpha);
        }
        s16 frame = menu->movePane->alphaFrame;
        if (frame > 0) {
            menu->movePane->alphaFrame = frame - 1;
        }
        if (menu->movePane->alphaFrame > sAnimParams.fadeFrames) {
            s32 d = sum - menu->movePane->alphaFrame;
            PaneState_MoveFromCenter(menu->movePane, 0.0f, (f32)sAnimParams.slideDistance * ((f32)(d * d) / (f32)(sAnimParams.leaveFrames * sAnimParams.leaveFrames)));
        } else if (menu->movePane->alphaFrame > 0) {
            PaneState_MoveFromCenter(menu->movePane, 0.0f, ((f32)(menu->movePane->alphaFrame * menu->movePane->alphaFrame) / (f32)(sAnimParams.fadeFrames * sAnimParams.fadeFrames)) * (480.0f + (f32)sAnimParams.slideDistance) + -480.0f);
        } else {
            PaneState_MoveFromCenter(menu->movePane, 0.0f, -480.0f);
        }
        if (menu->alphaPane->alphaFrame > 0) {
            break;
        }
        if (menu->movePane->alphaFrame > 0) {
            break;
        }
        return menu->result;
    }
    case 13: {
        if ((s16)menu->movePane->alphaFrame > 0) {
            menu->movePane->alphaFrame -= 1;
            PaneState_MoveFromCenter(menu->movePane, 0.0f, 480.0f * ((f32)((10 - (s32)menu->movePane->alphaFrame) * (10 - (int)menu->movePane->alphaFrame)) / 100.0f));
        }
        if (menu->movePane->alphaFrame > 0) {
            break;
        }
        Sound_StopBgm(gSoundMgr, 0);
        Sound_Resume(gSoundMgr);
        return 1;
    }
    }
    return 0x16;
}

extern "C" void fn_80442200(void* this_) {
    Graphics_SetOrthoPort(gGraphicsMgr);
    if (*(int*)((char*)this_ + 0x18) != 0) {
        draw__9J2DScreenFffPC14J2DGrafContext(*(void**)((char*)this_ + 0x4), lbl_80543D40, lbl_80543D40, ((void**)gGraphicsMgr)[4]);
    }
}

extern "C" void PaneState_MoveFromCenter(void*, f32, f32);
extern "C" void FormatMessageAndMeasure(const char*, u32, u32, u32, u32);
extern "C" void* gGameContext;
extern "C" f32 lbl_80543D44;
#pragma push
#pragma opt_propagation off
extern "C" void fn_80442254(Menu80441A1C* menu, s32 result, s32 player) {
    ((Unk80442254Vt*)menu->alphaPane->pane)->m7(0);
    menu->alphaPane->alphaFrame = 0;
    PaneState_MoveFromCenter(menu->movePane, 0.0f, -480.0f);
    menu->movePane->field22 = 0;
    menu->result = result;
    menu->player = player - 1;
    menu->state = 1;
    menu->timer = 0;
    const char* text = ((J2DTextBox*)(*(J2DPane**)((u8*)menu + 4))->search(0x5477743031ULL))->getStringPtr();
    s32 idx = menu->player;
    u32 f = ((s32)((u8*)gGameContext)[0x83] >> (idx << 1)) & 3;
    if (f == 1) {
        FormatMessageAndMeasure(text, 0x3b, idx + 1, 0, 0);
    } else if (f == 2) {
        FormatMessageAndMeasure(text, 0x3a, idx + 1, 0, 0);
    }
}
#pragma pop
extern "C" void* fn_80442368(void* this_, s16 flag) {
    if (this_ != 0) {
        *(void**)this_ = lbl_804B19F0;
        void* p1 = *(void**)((char*)this_ + 0x4);
        if (p1 != 0) {
            ((Slot0*)p1)->slot0(1);
        }
        *(void**)((char*)this_ + 0x4) = 0;
        void* p2 = *(void**)((char*)this_ + 0x8);
        if (p2 != 0) {
            ((Slot0*)p2)->slot0(1);
        }
        *(void**)((char*)this_ + 0x8) = 0;
        void* p3 = *(void**)((char*)this_ + 0xc);
        if (p3 != 0) {
            ((Slot0*)p3)->slot0(1);
        }
        *(void**)((char*)this_ + 0xc) = 0;
        lbl_8053AEE0 = 0;
        if (flag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

extern "C" void* fn_8044243C(void* this_) {
    void* screen;
    void* obj;
    u8* self = (u8*)this_;
    *(void**)self = (void*)lbl_804B19F0;
    lbl_8053AEE0 = (u32)self;

    screen = __nw__FUl(0x118);
    if (screen != 0) {
        __ct__9J2DScreenFv(screen);
    }
    *(void**)(self + 4) = screen;
    setPriority__9J2DScreenFPCcUlP10JKRArchive(*(void**)(self + 4), (const char*)lbl_8048FAF0, 0x1100000, *(void**)(gGameSharedState + SHARED_STATE_OFFSET(0x20)));

    void* res = *(void**)((char*)gMsgMgr + MSG_FONT_OFFSET);
    ((J2DScreenObjVt*)((J2DScreenSearchVt*)*(void**)(self + 4))->search(0x5477743031LL))->m37(res);

    obj = __nw__FUl(0x2c);
    if (obj != 0) {
        *(void**)obj = (void*)lbl_804AF86C;
    }
    *(void**)(self + 8) = obj;
    PaneState_Init(*(void**)(self + 8), ((J2DScreenSearchVt*)*(void**)(self + 4))->search(0x5077626c6b3031LL));

    obj = __nw__FUl(0x2c);
    if (obj != 0) {
        *(void**)obj = (void*)lbl_804AF86C;
    }
    *(void**)(self + 12) = obj;
    PaneState_Init(*(void**)(self + 12), ((J2DScreenSearchVt*)*(void**)(self + 4))->search(0x4e64617461673031LL));

    ((Unk80442254Vt*)*(void**)(*(char**)(self + 8) + 4))->m7(0);
    *(u16*)(*(char**)(self + 8) + 0x26) = 0;
    PaneState_MoveFromCenter(*(void**)(self + 12), 0.0f, -480.0f);
    *(u16*)(*(char**)(self + 12) + 0x22) = 0;
    *(s32*)(self + 0x10) = 0x16;
    *(s32*)(self + 0x14) = 0;
    *(s32*)(self + 0x18) = 0;
    *(s32*)(self + 0x1c) = 0;
    return this_;
}


