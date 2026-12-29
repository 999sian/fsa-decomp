#include "types.h"
#include "Navi/d_event_bingo.h"
#include "JSystem/JUtility/TColor.h"
struct VObj_800CC1C4 {
    virtual void v0();
    virtual void v1();
    virtual void SetPos(f32 x, f32 y);
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void SetAlpha(s32 a);
};

struct VObj_800CD6FC {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
};

struct VObj_800CDA38 {
    virtual void v0(s32 a);
};

struct Unk_800CDA38 {
    u8 pad[4];
    s8 unk4;
    s32 unk8;
};

extern u8 g_mDoHIO_root[];
extern "C" void mDoHIO_deleteChild(void*, s8 = 0);

struct BingoPicture : J2DPane {
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual void slot25();
    virtual void slot26();
    virtual void slot27();
    virtual void slot28();
    virtual void slot29();
    virtual void slot30();
    virtual void slot31();
    virtual void slot32();
    virtual void slot33();
    virtual void slot34();
    virtual void slot35();
    virtual void slot36();
    virtual void slot37();
    virtual void slot38();
    virtual void slot39();
    virtual void slot40();
    virtual void slot41();
    virtual void slot42();
    virtual void slot43();
    virtual void slot44();
    virtual void slot45();
    virtual void slot46();
    virtual void slot47();
    virtual void slot48();
    virtual void slot49();
    virtual void slot50();
    virtual void slot51();
    virtual void slot52();
    virtual void slot53();
    virtual void slot54();
    virtual void slot55();
    virtual void slot56();
    virtual void* changeTexture(void* img, u8 id);
    virtual void slot58();
    virtual void slot59();
    virtual void slot60();
    virtual void slot61();
    virtual void slot62();
    virtual void slot63();
    virtual bool setWhite(JUtility::TColor color);
};

struct VObj_800A1A64 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};

// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x800cc7b4-0x800cddd0 (18 functions). split_file divides it into the game's real files.

extern void* lbl_80288B0C[];
extern "C" void fn_8015AB1C(void* ptr);
extern char lbl_802B7CA0[];
extern f32 lbl_80300EF0;
extern "C" void fn_80179CB4(void*, void*, f32, f32);
extern "C" void fn_80060794(void*, void*, void*, void*);
extern f32 lbl_80300EE4;
extern "C" f32 NaviBingoScreen_getCurveRate(void* self, s32 n, s32 i, s32 curve);
extern u8 lbl_802BB0FC[];
extern u8 lbl_80288A50[];
extern u8 g_naviBingoHIO[];
extern "C" void fn_801E10DC(u8* self, s32 n);
extern "C" void fn_800CD444(u8* self);
extern "C" void fn_800CD6FC(u8* self);
extern "C" void fn_800CD3C4(u8* self);
typedef s32 BingoCurveArg; // NaviBingoCurve
extern "C" s32 NaviBingoScreen_moveTitlePane(u8* self, s16 frame, u8 frameNum, BingoCurveArg curve, s32 fade, f32 startOffsetX, f32 endOffsetX);
extern "C" s32 NaviBingoScreen_moveBoardPane(u8* self, s16 frame, u8 frameNum, BingoCurveArg curve, s32 fade, f32 startOffsetY, f32 endOffsetY);
extern char lbl_802889F0[];
extern char g_naviBingoHIOName[8], lbl_802FD458[4], lbl_802FD45C[4];
extern void* g_naviBingoArchive;
extern "C" s8 mDoHIO_createChild(void*, char*, void*);
extern "C" void* __nw__FUl(u32);
extern "C" void OSPanic(const char*, int, const char*, ...);
extern "C" void* J2DScreen_ctor(void*);
extern "C" void* JUTAssertion_getSDevice();
extern "C" void JUTAssertion_showAssert_f(void*, char*, int, char*, ...);
extern "C" void J2DScreen_setPriority(void*, char*, u32, void*);
extern "C" void NaviBingoScreen_initPanes(u8*);
extern "C" void NaviBingoScreen_reset(u8*);
// Sets up the bingo event's screen: registers its tuning values with the HIO debug tool if no other screen has,
// loads "bingo.blo" from the bingo archive, looks up its panes and puts everything in its starting state.
extern "C" void NaviBingoScreen_create(u8* self) {
    static char file[] = "d_event_bingo.cpp";
    static char check[] = "debingo.screen != 0";
    static char layout[] = "bingo.blo";
    NaviBingoScreen* bingo = (NaviBingoScreen*)self;
    NaviBingoHIO* hio = (NaviBingoHIO*)g_naviBingoHIO;
    if (hio->childNo < 0) {
        hio->childNo = mDoHIO_createChild(g_mDoHIO_root + 4, g_naviBingoHIOName, hio);
    }
    ((NaviBingoHIO*)g_naviBingoHIO)->useCount++;
    bingo->archive = g_naviBingoArchive;
    void* screen = __nw__FUl(NAVI_BINGO_J2D_SCREEN_SIZE);
    if (screen) screen = J2DScreen_ctor(screen);
    bingo->screen = screen;
    if (!bingo->screen) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), file, 102, lbl_802FD458, check);
        OSPanic(file, 102, lbl_802FD45C);
    }
    J2DScreen_setPriority(bingo->screen, layout, NAVI_BINGO_SCREEN_FLAGS, bingo->archive);
    NaviBingoScreen_initPanes(self);
    NaviBingoScreen_reset(self);
}

extern "C" void NaviBingoScreen_reset(u8* self) {
    f32 scale = lbl_80300EF0;
    u8* tbl = g_naviBingoHIO;
    self[0x96] = 0;
    self[0x97] = 0;
    self[0x98] = 0;
    self[0x99] = 0;
    self[0x9f] = 0;
    *(s16*)(self + 0x9c) = 0;
    self[0x9e] = 0;
    self[0x8b] = 0;
    self[0x9a] = 0;
    self[0x9b] = 0;
    NaviBingoScreen_moveTitlePane(self, *(s16*)(self + 0x9c), tbl[0x18], 0, 0, *(f32*)(tbl + 0x1c), scale);
}

extern "C" void fn_800CCFEC(u8* self) {
    u8* obj = lbl_802BB0FC;
    if (*(s32*)(obj + 0xf4) == 0x46 || *(s32*)(obj + 0xf4) == 0xb) {
        self[0x9e] = 1;
    }
    fn_801E10DC(self, self[0x9e] * 0xc);
    fn_800CD3C4(self);
    fn_800CD6FC(self);
    fn_800CD444(self);
}

extern char lbl_802FD46C[8];
extern u8 lbl_802FEE50;
extern "C" int fn_801E41AC(char*, const char*, ...);
extern "C" void fn_8002F3F8(s32, s32, s32);
extern "C" void* fn_800CDAD0(void*, void*);
extern "C" void fn_800CD6E0(u8*);
extern "C" void fn_800CD070(NaviBingoScreen* self) {
    char buf[64];
    char* strings = lbl_802889F0;
    u8* playInfo = lbl_802BB0FC;
    u8 count = *(u32*)(playInfo + 0x118);

    if (count > self->unk_0x97 && lbl_802FEE50 != 0) {
        lbl_802FEE50 = 0;
        u8 item = playInfo[0x11c + self->unk_0x97];
        if (self->unk_0x96 <= 7) {
            self->cellPanes[self->unk_0x96]->visible = 1;
            self->cellKPanes[self->unk_0x96]->visible = 1;
            fn_801E41AC(buf, strings + 0x78, item);
            ((BingoPicture*)self->cellPanes[self->unk_0x96])->changeTexture(fn_800CDAD0(self, buf), 0);
            fn_8002F3F8(0x71, 0, self->unk_0x96 * 12 + 16);
            self->unk_0x96++;
        }
        if (self->unk_0x96 == 7) {
            fn_800CD6E0((u8*)self);
            self->markerPane->visible = 1;
        }
        self->unk_0x97++;
    }

    if (count > self->unk_0x99) {
        if (self->unk_0x98 <= 7) {
            self->unk_0x98++;
            if (self->unk_0x98 >= 3) {
                fn_801E41AC(buf, lbl_802FD46C, self->unk_0x98);
                ((BingoPicture*)self->numberPane)->changeTexture(fn_800CDAD0(self, buf), 0);
            }
            if (self->unk_0x98 == 3) {
                self->titleOpening = 1;
            }
            if (self->unk_0x98 == 6) {
                ((BingoPicture*)self->starPanes[self->starSide ^ 1])->changeTexture(fn_800CDAD0(self, strings + 0x8c), 0);
                self->nextPrizeColor[0] = 0xff;
                self->nextPrizeColor[1] = 0xff;
                self->nextPrizeColor[2] = 0x64;
                self->nextPrizeColor[3] = 0xff;
                self->prizeFading = 1;
            }
            if (self->unk_0x98 == 8) {
                ((BingoPicture*)self->starPanes[self->starSide ^ 1])->changeTexture(fn_800CDAD0(self, strings + 0xa0), 0);
                self->nextPrizeColor[0] = 0x64;
                self->nextPrizeColor[1] = 0x96;
                self->nextPrizeColor[2] = 0xff;
                self->nextPrizeColor[3] = 0xff;
                self->prizeFading = 1;
            }
        }
        self->unk_0x99++;
    }
}

extern "C" void fn_800CD304(u8* self) {
    s32 iVar1;
    s32 iVar2;

    if (self[0x9b] != 0) {
        u8* tbl = g_naviBingoHIO;
        iVar1 = NaviBingoScreen_moveTitlePane(self, *(s16*)(self + 0x9c), tbl[0x18], 0, 1, lbl_80300EF0, *(f32*)(tbl + 0x1c));
    } else {
        iVar1 = 1;
    }
    {
        u8* tbl = g_naviBingoHIO;
        iVar2 = NaviBingoScreen_moveBoardPane(self, *(s16*)(self + 0x9c), tbl[0x18], 0, 1, lbl_80300EF0, *(f32*)(tbl + 0x20));
    }
    *(s16*)(self + 0x9c) = *(s16*)(self + 0x9c) + 1;
    if (iVar1 == 1 && iVar2 == 1) {
        *(s16*)(self + 0x9c) = 0;
        self[0x9f] = 1;
    }
}

extern "C" void fn_800CD3C4(u8* self) {
    s32 iVar1;

    if (self[0x9a] != 0) {
        u8* tbl = g_naviBingoHIO;
        iVar1 = NaviBingoScreen_moveTitlePane(self, *(s16*)(self + 0x9c), tbl[0x18], 0, 0, *(f32*)(tbl + 0x1c), lbl_80300EF0);
        *(s16*)(self + 0x9c) = *(s16*)(self + 0x9c) + 1;
        if (iVar1 == 1) {
            *(s16*)(self + 0x9c) = 0;
            self[0x9a] = 0;
            self[0x9b] = 1;
        }
    }
}

#pragma push
#pragma fp_contract off
extern "C" void fn_800CD444(u8* p) {
    NaviBingoScreen* self = (NaviBingoScreen*)p;
    if (self->prizeFading) {
        NaviBingoHIO* hio = (NaviBingoHIO*)g_naviBingoHIO;
        JUtility::TColor color;
        f32 t = NaviBingoScreen_getCurveRate(self, hio->prizeFadeFrames, self->frame, 0);
        color.r = (f32)self->prizeColor[0] - t * ((f32)self->prizeColor[0] - (f32)self->nextPrizeColor[0]);
        color.g = (f32)self->prizeColor[1] - t * ((f32)self->prizeColor[1] - (f32)self->nextPrizeColor[1]);
        color.b = (f32)self->prizeColor[2] - t * ((f32)self->prizeColor[2] - (f32)self->nextPrizeColor[2]);
        color.a = self->prizeColor[3];
        ((BingoPicture*)self->prizePane)->setWhite(color);
        self->starPanes[self->starSide]->setAlpha(self->starAlphas[self->starSide] * (1.0f - t));
        self->starPanes[self->starSide ^ 1]->setAlpha(self->starAlphas[self->starSide ^ 1] * t);
        self->frame++;
        if (self->frame > hio->prizeFadeFrames) {
            self->starSide ^= 1;
            self->frame = 0;
            self->prizeFading = 0;
            self->prizeColor[0] = self->nextPrizeColor[0];
            self->prizeColor[1] = self->nextPrizeColor[1];
            self->prizeColor[2] = self->nextPrizeColor[2];
            self->prizeColor[3] = self->nextPrizeColor[3];
        }
    }
}
#pragma pop

extern "C" void fn_800CD6E0(u8* self) {
    u8* tbl = g_naviBingoHIO;
    self[0x94] = tbl[0xc];
    self[0x95] = 1;
}

extern "C" void fn_800CD6FC(u8* self) {
    u8* p = g_naviBingoHIO;
    if (*(u8*)(*(u8**)(self + 0x64) + 0xb0) != 0) {
        f32 t = ((f32 (*)(void*, s32, u8, s32))NaviBingoScreen_getCurveRate)(self, p[0xc], self[0x94], 2);
        if (self[0x95] == 0) {
            t = lbl_80300EE4 - t;
        }
        VObj_800CD6FC* obj = *(VObj_800CD6FC**)(self + 0x64);
        f32 a = *(f32*)(g_naviBingoHIO + 0x14);
        f32 d = *(f32*)(g_naviBingoHIO + 0x10) - a;
        d = t * d;
        f32 v = a + d;
        *(f32*)((u8*)obj + 0xcc) = v;
        *(f32*)((u8*)obj + 0xd0) = v;
        obj->v9();
        if (self[0x94] == 0) {
            self[0x94] = p[0xc];
            self[0x95] ^= 1;
        } else {
            self[0x94] -= 1;
        }
    }
}

/**
 * Puts the board's pane where it is at the given frame of a vertical slide between two offsets from its place in the
 * layout, and fades it in or out (NaviBingoFade) at the same rate.
 * curve is a NaviBingoCurve: getCurveRate takes it as its fourth argument, from the register it is already in.
 * Returns 1 once the slide is over, 0 while it runs or before it starts (frame < 0).
 */
extern "C" s32 NaviBingoScreen_moveBoardPane(u8* self, s16 frame, u8 frameNum, BingoCurveArg curve, s32 fade, f32 startOffsetY, f32 endOffsetY) {
    NaviBingoScreen* bingo = (NaviBingoScreen*)self;
    if (frame < 0) {
        return 0;
    }
    if (frame > frameNum) {
        return 1;
    }
    f32 rate = NaviBingoScreen_getCurveRate(self, frameNum, frame, curve);
    f32 moved = rate * (endOffsetY - startOffsetY);
    bingo->boardPane->move(bingo->boardX, bingo->boardY + (startOffsetY + moved));
    if (fade != NAVI_BINGO_FADE_NONE) {
        if (fade == NAVI_BINGO_FADE_OUT) {
            rate = lbl_80300EE4 - rate; // 1.0f - rate
        }
        bingo->boardPane->setAlpha((s32)((f32)bingo->boardAlpha * rate));
    }
    return 0;
}

/**
 * Puts the title pane where it is at the given frame of a horizontal slide between two offsets from its place in the
 * layout, and fades it in or out (NaviBingoFade) at the same rate.
 * curve is a NaviBingoCurve: getCurveRate takes it as its fourth argument, from the register it is already in.
 * Returns 1 once the slide is over, 0 while it runs or before it starts (frame < 0).
 */
extern "C" s32 NaviBingoScreen_moveTitlePane(u8* self, s16 frame, u8 frameNum, BingoCurveArg curve, s32 fade, f32 startOffsetX, f32 endOffsetX) {
    NaviBingoScreen* bingo = (NaviBingoScreen*)self;
    if (frame < 0) {
        return 0;
    }
    if (frame > frameNum) {
        return 1;
    }
    f32 rate = NaviBingoScreen_getCurveRate(self, frameNum, frame, curve);
    f32 moved = rate * (endOffsetX - startOffsetX);
    bingo->titlePane->move(bingo->titleX + (startOffsetX + moved), bingo->titleY);
    if (fade != NAVI_BINGO_FADE_NONE) {
        if (fade == NAVI_BINGO_FADE_OUT) {
            rate = lbl_80300EE4 - rate; // 1.0f - rate
        }
        bingo->titlePane->setAlpha((s32)((f32)bingo->titleAlpha * rate));
    }
    return 0;
}

extern "C" void fn_800CD9FC(u8* p) {
    char* base = lbl_802B7CA0 + 0x1424;
    fn_80060794(base, base + 0x204, base + 0x208, p + 8);
}

extern "C" void fn_800CDA38(u8* p) {
    VObj_800CDA38* a = *(VObj_800CDA38**)(p + 0xc);
    if (a != nullptr) {
        a->v0(1);
    }
    (*(VObj_800CD6FC**)(p + 4))->v7();
    Unk_800CDA38* g = (Unk_800CDA38*)g_naviBingoHIO;
    s8 idx = g->unk4;
    if (idx >= 0) {
        if (--g->unk8 == 0) {
            mDoHIO_deleteChild(g_mDoHIO_root + 4, idx);
            g->unk4 = -1;
        }
    }
}

extern "C" void* fn_8015FDA8(void*, void*);
extern "C" void* fn_800CDAD0(void* param_1, void* param_2) {
    return fn_8015FDA8(param_2, *(void**)((u8*)param_1 + 4));
}

extern "C" void fn_800CDD24(void* param_1) {
    VObj_800A1A64* obj = *(VObj_800A1A64**)(lbl_802B7CA0 + 0x1394);
    obj->v3();
    f32 c = lbl_80300EF0;
    fn_80179CB4(*(void**)((char*)param_1 + 4), obj, c, c);
}

extern "C" void* fn_800CDD88(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80288B0C;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}
