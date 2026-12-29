#include "types.h"
#include "Navi/d_staffRoll.h"
struct VObj_800A1A64 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};

// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x8011093c-0x80111bac (17 functions). split_file divides it into the game's real files.

extern void* lbl_8028F1BC[];
extern "C" void fn_8015AB1C(void* ptr);
extern char lbl_802B7CA0[];
extern f32 lbl_80301358;
extern "C" void fn_80179CB4(void*, void*, f32, f32);
struct NaviState_8011093C;
typedef void (NaviState_8011093C::*NaviStateFn_8011093C)();
extern NaviStateFn_8011093C lbl_8028F100[];
extern "C" void fn_80060820(f32 a);
extern "C" void fn_8002F308(s32 a);
extern "C" void fn_8002F228(s32 a);
extern "C" s32 fn_8002F2E0(s32 a);
extern "C" s32 StaffRollScreen_fadeFilter(u8* self, s16 a, u8 b, u32 c, u32 d);
extern f32 lbl_8030134C;
extern u8 g_staffRollHIO[];
extern void* JFWDisplay_sManager;
extern u8 lbl_802FF140;
extern f32 lbl_80301340;
extern "C" void fn_80060794(void*, void*, void*, void*);
extern "C" f32 fn_801118D8(u8* self, u8 b, s16 a);
struct Unk802C5B7C {
    u8 pad0[4];
    s8 unk4;
    u8 pad5[3];
    u32 unk8;
};
struct VObj_8011103C {
    virtual void v0();
    virtual void v1();
    virtual void move(f32, f32);
};
struct VObj_80111840A {
    virtual void v0(s32);
};
struct VObj_80111840B {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
};
struct VObj_801116EC {
    virtual void m0();
    virtual void m1(s32 a);
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual void m6();
    virtual void m7(s32 a);
};
extern "C" void NaviMessage_setPicturePanes(void*, u32, u32, s32, s32);
extern "C" void NaviMessage_writeText(void*, u32, s32, u32, s32, s32, s32, s32);
extern f32 lbl_80301344;
extern f32 lbl_80301348;
#pragma push
#pragma use_lmw_stmw off
// Resets the credits to their start: the filter pane on the fade-in's first frame, the first messages
// written into the lines of both pages, and the pages one below the other under their scroll position.
extern "C" void StaffRollScreen_reset(StaffRollScreen* self) {
    self->fadeFrame = 0;
    StaffRollScreen_fadeFilter((u8*)self, self->fadeFrame, ((StaffRollHIO*)g_staffRollHIO)->fadeInFrames, NAVI_PON_CURVE_SQUARE, NAVI_PON_FADE_IN);
    self->lastLineSet = 0;
    self->page = 1;
    self->messageNo = STAFF_ROLL_FIRST_MESSAGE;
    self->lastMessageNo = STAFF_ROLL_LAST_MESSAGE;
    NaviMessage_setPicturePanes(self->message, 0, 0, 0, 0);
    for (int page = 0; page < STAFF_ROLL_PAGE_NUM; page++) {
        for (int line = 0; line < STAFF_ROLL_LINE_NUM; line++) {
            NaviMessage_writeText(self->message, (u32)self->lineBuffers[page][line], 0, (u32)self->linePanes[page][line], 0, self->messageNo, 0, 0);
            self->messageNo++;
        }
    }
    self->pageY[0] = 520.0f;
    self->pageY[1] = 1040.0f;
    self->pagePanes[0]->move(self->pageX[0], self->pageY[0]);
    self->pagePanes[1]->move(self->pageX[1], self->pageY[1]);
}
#pragma pop
extern "C" void fn_80111170(NaviState_8011093C* p) {
    (p->*lbl_8028F100[((u8*)p)[0x118]])();
}

extern "C" void fn_801111A8(u8* self) {
    s32 iVar1;
    if (*(s16*)(self + 0x116) == 0) {
        fn_80060820(lbl_8030134C);
        fn_8002F308(0x1e);
    }
    iVar1 = StaffRollScreen_fadeFilter(self, *(s16*)(self + 0x116), g_staffRollHIO[0xc], 0, 0);
    *(s16*)(self + 0x116) = *(s16*)(self + 0x116) + 1;
    if (iVar1 == 1) {
        *(s16*)(self + 0x116) = 0;
        fn_8002F228(0x27);
        self[0x11c] = g_staffRollHIO[0xd];
        self[0x118] = 1;
    }
}

extern "C" void fn_80111248(u8* self) {
    if (self[0x11c] != 0) {
        self[0x11c]--;
        return;
    }
    self[0x118] = 2;
}

extern "C" f32* fn_80177B10(J2DPane*);
extern f32 lbl_80301350;
extern f32 lbl_80301354;
#pragma push
#pragma use_lmw_stmw off
#pragma fp_contract off
extern "C" void fn_8011126C(StaffRollScreen* self) {
    self->pagePanes[0]->move(self->pageX[0], fn_80177B10(self->pagePanes[0])[1] - ((StaffRollHIO*)g_staffRollHIO)->scrollSpeed);
    self->pagePanes[1]->move(self->pageX[0], fn_80177B10(self->pagePanes[1])[1] - ((StaffRollHIO*)g_staffRollHIO)->scrollSpeed);
    if (self->lastLineSet == 1) {
        f32 y = fn_80177B10(self->staffPane)[1];
        f32 pageY = fn_80177B10(self->pagePanes[self->lastLinePage])[1];
        f32 lineY = fn_80177B10(self->linePanes[self->lastLinePage][self->lastLine])[1];
        J2DPane* line = self->linePanes[self->lastLinePage][self->lastLine];
        f32 height = line->bounds.bottom - line->bounds.top;
        if (lineY + (y + pageY) <= lbl_80301350 - height * lbl_80301354) {
            self->waitTimer = ((StaffRollHIO*)g_staffRollHIO)->endDelay;
            self->state = STAFF_ROLL_STATE_WAIT_STREAM;
        }
    } else if (fn_80177B10(self->pagePanes[self->page])[1] <= lbl_80301358) {
        self->page ^= 1;
        for (int i = 0; i < STAFF_ROLL_LINE_NUM; i++) {
            self->lineBuffers[self->page][i][0] = 0;
        }
        if (self->messageNo <= self->lastMessageNo) {
            for (s32 i = 0; i < STAFF_ROLL_LINE_NUM; i++) {
                NaviMessage_writeText(self->message, (u32)self->lineBuffers[self->page][i], 0, (u32)self->linePanes[self->page][i], 0, self->messageNo, 0, 0);
                self->messageNo++;
                if (self->messageNo > self->lastMessageNo) {
                    self->lastLineSet = 1;
                    self->lastLinePage = self->page;
                    self->lastLine = i;
                    break;
                }
            }
        }
        self->pagePanes[self->page]->move(self->pageX[self->page], lbl_80301344 + fn_80177B10(self->pagePanes[self->page])[0]);
    }
}
#pragma pop

extern "C" void fn_801115C4(u8* self) {
    s32 iVar2;
    void* piVar1;
    u8 b;
    iVar2 = fn_8002F2E0(0x27);
    if (iVar2 != 1) {
        if (self[0x11c] != 0) {
            self[0x11c]--;
        } else {
            self[0x11c] = 0x3c;
            b = self[0x11c];
            piVar1 = *(void**)((u8*)JFWDisplay_sManager + 4);
            if (piVar1 != nullptr) {
                void** vt = *(void***)piVar1;
                ((void (*)(void*, u8))vt[4])(piVar1, b);
            }
            self[0x118] = 4;
        }
    }
}

extern "C" void fn_80111648(u8* p) {
    if (p[0x11c] != 0) {
        p[0x11c]--;
    } else {
        (*(VObj_801116EC**)(p + 0x110))->m7(0xff);
        (*(u8**)(p + 0x14))[0xb0] = 0;
        p[0x11d] = 1;
        lbl_802FF140 = 0;
        p[0x11c] = 0x1e;
        u8 t = p[0x11c];
        VObj_801116EC* obj = *(VObj_801116EC**)((u8*)JFWDisplay_sManager + 4);
        if (obj != 0) {
            obj->m1(t);
        }
        p[0x118] = 5;
    }
}

extern "C" void fn_801116EC(u8* p) {
    if (p[0x11c] != 0) {
        p[0x11c]--;
    } else {
        p[0x11e] = 1;
        p[0x118] = 6;
    }
}

extern "C" void fn_80111718(void)
{
}

extern "C" s32 StaffRollScreen_fadeFilter(u8* self, s16 a, u8 b, u32 c, u32 d) {
    f32 f;
    if (a < 0) {
        return 0;
    }
    if (a > (u8)b) {
        return 1;
    }
    f = fn_801118D8(self, b, a);
    if ((s32)d != 2) {
        if ((s32)d == 1) {
            f = lbl_80301340 - f;
        }
        (*(VObj_801116EC**)(self + 0x110))->m7((int)((float)self[0x114] * f));
    }
    return 0;
}

extern "C" void fn_801117DC(u8* p) {
    if (p[0x11d] == 0) {
        char* base = lbl_802B7CA0 + 0x1424;
        fn_80060794(base, base + 0xb4, base + 0xb8, p + 8);
    } else {
        char* base = lbl_802B7CA0 + 0x1424;
        fn_80060794(base, base + 0x204, base + 0x208, p + 8);
    }
}

extern u8 g_mDoHIO_root[];
extern "C" void mDoHIO_deleteChild(void*, s8);
// Deletes the staff roll's J2DScreen and frees the archive's resources. The last screen alive also takes the
// tuning values off the HIO debug tool.
extern "C" void StaffRollScreen_delete(StaffRollScreen* self) {
    StaffRollJ2DScreen* screen = self->screen;
    if (screen != nullptr) {
        screen->destroy(1);
    }
    self->archive->removeResourceAll();
    s8 childNo = ((StaffRollHIO*)g_staffRollHIO)->childNo;
    if (childNo >= 0) {
        if (--((StaffRollHIO*)g_staffRollHIO)->useCount == 0) {
            mDoHIO_deleteChild(g_mDoHIO_root + 4, childNo);
            ((StaffRollHIO*)g_staffRollHIO)->childNo = -1;
        }
    }
}

extern "C" void fn_80111B00(void* param_1) {
    VObj_800A1A64* obj = *(VObj_800A1A64**)(lbl_802B7CA0 + 0x1394);
    obj->v3();
    f32 c = lbl_80301358;
    fn_80179CB4(*(void**)((char*)param_1 + 4), obj, c, c);
}

extern "C" void* fn_80111B64(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8028F1BC;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}
