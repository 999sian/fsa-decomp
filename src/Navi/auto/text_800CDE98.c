#include "types.h"
#include "Navi/d_event_quiz.h"
struct VObj_800A1A64 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};

struct VObj_800D02D8 {
    virtual void v0();
    virtual void v1();
    virtual void SetPos(f32 x, f32 y);
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void SetAlpha(s32 a);
};
struct Picture_800CFB90 : VObj_800D02D8 {
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void setTransform(void*); virtual void setColorAnm(void*);
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63();
    virtual void v64(); virtual void v65();
    virtual void changeTexture(void*, u8);
    u8 pad[0xac];
    u8 visible;
};
struct QuizPicture : Picture_800CFB90 {
    virtual void v67(); virtual void v68(); virtual void v69();
    virtual void v70(); virtual void v71(); virtual void v72(); virtual void v73();
    struct Color { u32 rgba; };
    virtual void setColors(Color, Color);
};
struct QuizFontSize { f32 width, height; };
static inline void setQuizFontSize(J2DPane* pane, QuizFontSize size, f32 minimum) {
    QuizFontSize* font = (QuizFontSize*)((u8*)pane + 0x11c);
    f32 width = size.width;
    f32 height = size.height;
    font->width = width > minimum ? width : minimum;
    font->height = height > minimum ? height : minimum;
}
extern "C" void* fn_800D0544(void*, void*);
extern "C" void fn_8017A4F8(void*);
extern f32 lbl_80300F48;
extern f64 lbl_80300F58;
extern "C" f32 NaviQuizScreen_getCurveRate(u8* p, s32 idx, s32 t, s32 b, f32 from, f32 to);

struct VObjLerp {
    virtual void v0();
    virtual void v1();
    virtual void v4(f32, f32);
    virtual void v3();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v9(s32);
    virtual void v8();
    virtual void v10();
};

// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x800cde98-0x800d0844 (21 functions). split_file divides it into the game's real files.

struct VObjDel {
    virtual void v0(s32 a);
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
};

extern void* lbl_802891CC[];
extern "C" void fn_8015AB1C(void* ptr);
extern char lbl_802B7CA0[];
extern f32 lbl_80300F38;
extern "C" void fn_80179CB4(void*, void*, f32, f32);
extern "C" void fn_80060794(void*, void*, void*, void*);
extern "C" s32 NaviQuizScreen_moveTitlePane(u8* p, s16 a, u8 b, f32 x, f32 y, s32 c, s32 mode);
extern "C" s32 NaviQuizScreen_movePlayerPane(u8* p, s32 idx, s16 t, u8 max, s32 b, s32 mode, f32 from, f32 to);
extern "C" unsigned char g_naviQuizHIO[];
class NaviState_800CF138;
extern "C" void (NaviState_800CF138::*lbl_802890C8[])();
extern u8 g_mDoHIO_root[];
extern char lbl_80288B18[];
extern s32 g_naviQuizArchive;
extern char g_naviQuizHIOName[8];
extern char lbl_802FD498[4];
extern char lbl_802FD49C[4];
extern "C" u8 mDoHIO_createChild(void*, void*, void*);
extern "C" void* fn_8015A90C(u32 size);
extern "C" void* J2DScreen_ctor(void* self);
extern "C" void* JUTAssertion_getSDevice(void);
extern "C" void JUTAssertion_showAssert_f(void*, void*, s32, void*, void*, ...);
extern "C" void fn_80007AB8(void*, s32, void*, ...);
extern "C" void J2DScreen_setPriority(void*, void*, s32, void*);
extern "C" void NaviQuizScreen_initPanes(u8* p);
extern "C" void NaviQuizScreen_resetSlide(u8* p);
extern u8 lbl_802BB0FC[];
extern "C" void fn_80178998(void*);
extern "C" void fn_800CFB90(u8*);
extern "C" void fn_800D0050(u8*);
extern "C" void fn_800D0140(u8*);
// Sets up the quiz event's screen: registers its tuning values with the HIO debug tool, creates the layout
// from quiz.blo, looks up its panes and puts them where they slide in from.
extern "C" void NaviQuizScreen_create(u8* self) {
    NaviQuizScreen* quiz = (NaviQuizScreen*)self;
    NaviQuizData* data = (NaviQuizData*)lbl_80288B18;
    register NaviQuizHIO* hio = (NaviQuizHIO*)g_naviQuizHIO;
    void* screen;
    if (hio->childNo < 0) {
        hio->childNo = mDoHIO_createChild(g_mDoHIO_root + 4, g_naviQuizHIOName, hio);
    }
    ((NaviQuizHIO*)g_naviQuizHIO)->useCount += 1;
    quiz->archive = (void*)g_naviQuizArchive;
    screen = fn_8015A90C(NAVI_QUIZ_J2D_SCREEN_SIZE);
    if (screen != 0) {
        screen = J2DScreen_ctor(screen);
    }
    quiz->screen = screen;
    if (quiz->screen == 0) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), data->fileName, 0x123, lbl_802FD498, data->screenAssert);
        fn_80007AB8(data->fileName, 0x123, lbl_802FD49C);
    }
    J2DScreen_setPriority(quiz->screen, data->layoutName, NAVI_QUIZ_SCREEN_FLAGS, quiz->archive);
    NaviQuizScreen_initPanes(self);
    NaviQuizScreen_resetSlide(self);
    quiz->finished = FALSE;
    quiz->playPictureAnm = FALSE;
    quiz->unk_0x28A = 0xff;
    quiz->unk_0x287 = 0;
    quiz->titleSliding = FALSE;
    quiz->titleSlideDone = FALSE;
    quiz->state = NAVI_QUIZ_STATE_SLIDE_IN;
    quiz->answerNo = NAVI_QUIZ_NO_ANSWER;
    quiz->unk_0x286 = 0;
    quiz->flags = 0;
}

extern "C" void NaviQuizScreen_resetSlide(u8* p) {
    u8* tbl = g_naviQuizHIO;
    s32 i;
    p[0x28b] = 0;
    for (i = 0; i < 4; i++) {
        NaviQuizScreen_movePlayerPane(p, i, p[0x28b], tbl[0x11], 0, 0, *(f32*)(tbl + 0xc), lbl_80300F38);
    }
    NaviQuizScreen_moveTitlePane(p, p[0x28b], g_naviQuizHIO[0x12], *(f32*)(g_naviQuizHIO + 0x14), lbl_80300F38, 0, 0);
}

extern "C" void fn_800CF138(u8* p) {
    (((NaviState_800CF138*)p)->*lbl_802890C8[p[0x284]])();
}

extern "C" void fn_800CF170(u8* p) {
    u8* tbl = g_naviQuizHIO;
    s32 res[4];
    s32 i;
    for (i = 0; i < 4; i++) {
        res[i] = NaviQuizScreen_movePlayerPane(p, i, p[0x28b] - tbl[0x10] * i, tbl[0x11], 0, 0, *(f32*)(tbl + 0xc), lbl_80300F38);
    }
    p[0x28b]++;
    if (res[0] == 1 && res[1] == 1 && res[2] == 1 && res[3] == 1) {
        p[0x28b] = 0;
        p[0x284] = 1;
    }
}

extern "C" void fn_800CF4C8(u8*);
extern "C" void fn_800CF7CC(u8*);
extern "C" void fn_800CFC94(u8*);
extern "C" void fn_800CF254(u8* p) {
    s32 state = *(s32*)(lbl_802BB0FC + 0xf4);
    if (state == 0x48) goto start;
    if (state < 0x48) {
        if (state == 0x46) goto reset;
        if (state >= 0x46) goto prepare;
        if (state == 0xb) goto reset;
        goto update;
    }
    if (state == 0x4a) goto finish;
    if (state < 0x4a) goto play;
    goto update;
prepare:
    fn_800CF4C8(p);
    goto update;
start:
    if (!(p[0x28e] & 1)) {
        p[0x28e] |= 1;
        fn_800CF7CC(p);
    }
    goto update;
play:
    fn_800CFB90(p);
    p[0x288] = 1;
    goto update;
finish:
    fn_800CFC94(p);
    goto update;
reset:
    p[0x284] = 2;
update:
    fn_800D0050(p);
    if (p[0x288] && (*(Picture_800CFB90**)(p + 0x74))->visible) {
        s32& frame = *(s32*)(p + 0x260);
        u8*& anim = *(u8**)(p + 0x254);
        frame++;
        if (*(s16*)(anim + 6) <= frame) {
            frame = *(s16*)(anim + 6);
            p[0x288] = 0;
        }
        *(f32*)(anim + 8) = frame;
        fn_80178998(*(void**)(p + 0x74));
        fn_80178998(*(void**)(p + 0x90));
        fn_80178998(*(void**)(p + 0xac));
        fn_80178998(*(void**)(p + 0xc8));
    }
    fn_800D0140(p);
}

// NAVI_QUIZ_STATE_SLIDE_OUT: slides the player panes, one after the other, and the title (if it had slid in)
// back out while they fade. Once all have left, tells the owner that the screen is finished.
extern "C" void NaviQuizScreen_slideOut(u8* self) {
    NaviQuizScreen* quiz = (NaviQuizScreen*)self;
    NaviQuizHIO* hio = (NaviQuizHIO*)g_naviQuizHIO;
    s32 playerDone[NAVI_QUIZ_PLAYER_NUM];
    s32 titleDone;
    // lbl_80300F38 is 0.0f: the panes start from their place in the layout
    for (s32 i = 0; i < NAVI_QUIZ_PLAYER_NUM; i++) {
        playerDone[i] = NaviQuizScreen_movePlayerPane(self, i, quiz->slideFrame - hio->playerDelay * i, hio->playerSlideFrames,
                                                      NAVI_PON_CURVE_SQUARE, NAVI_PON_FADE_OUT, lbl_80300F38, hio->playerStartOffsetY);
    }
    if (quiz->titleSlideDone) {
        titleDone = NaviQuizScreen_moveTitlePane(self, quiz->slideFrame, ((NaviQuizHIO*)g_naviQuizHIO)->titleSlideFrames, lbl_80300F38,
                                                 ((NaviQuizHIO*)g_naviQuizHIO)->titleStartOffsetX, NAVI_PON_CURVE_SQUARE, NAVI_PON_FADE_OUT);
    } else {
        titleDone = TRUE;
    }
    quiz->slideFrame++;
    if (playerDone[0] == TRUE && playerDone[1] == TRUE && playerDone[2] == TRUE && playerDone[3] == TRUE && titleDone == TRUE) {
        quiz->slideFrame = 0;
        quiz->finished = TRUE;
    }
}

extern "C" f32* fn_80177B10(void*);
extern "C" int fn_801E41AC(char*, const char*, ...);
extern char lbl_802FD4A8[8];
#pragma use_lmw_stmw off
extern "C" void fn_800CF4C8(u8* self) {
    int j, i;
    char name[16];
    ((NaviQuizScreen*)self)->flags = 0;
    fn_801E41AC(name, lbl_802FD4A8, *(s32*)(lbl_802BB0FC+0x12c)+1);
    NaviQuizScreen* p = (NaviQuizScreen*)self;
    ((Picture_800CFB90*)p->numberPane)->changeTexture(fn_800D0544(p, name), 0);
    if (!p->titleSlideDone) p->titleSliding = 1;
    p->unk_0x286 = 0;
    p->playAnswerAnm = 0;
    p->playPictureAnm = 0;
    p->pictureAnmFrame = 0;
    for (i=0; i<4; i++) p->answers[i].picture->visible = 0;
    if (p->answerNo != NAVI_QUIZ_NO_ANSWER) {
        p->answerColorAnmFrame = 0;
        ((f32*)p->answerColorAnm)[2] = p->answerColorAnmFrame;
        fn_8017A4F8(p->screen);
        ((Picture_800CFB90*)p->answers[p->answerNo].waku[0])->setColorAnm(0);
        p->linkAnmFrame = 0;
        ((f32*)p->linkAnm)[2] = p->linkAnmFrame;
        fn_80178998(p->linkPanes[p->answerNo][0]);
        ((Picture_800CFB90*)p->linkPanes[p->answerNo][0])->setTransform(0);
        f32 zero = lbl_80300F38;
        for (i=0; i<4; i++) {
            *p->answerTexts[i] = 0;
            setQuizFontSize(p->answers[i].text, *(QuizFontSize*)&p->fontWidth, zero);
            for (j=0; j<3; j++) {
                f32 y = fn_80177B10(p->rupeePanes[i][j])[1];
                p->rupeePanes[i][j]->move(p->rupeeX[i][j], y);
                p->rupeePanes[i][j]->visible = 0;
            }
            for (int k=0; k<4; k++) {
                p->linkPanes[i][k]->visible = 0;
                p->batuPanes[i][k]->visible = 0;
            }
            for (j=0; j<5; j++) {
                ((QuizPicture*)p->answers[i].waku[j])->setColors(*(QuizPicture::Color*)&p->blackColors[i][j], *(QuizPicture::Color*)&p->whiteColors[i][j]);
            }
        }
    }
}
#pragma use_lmw_stmw reset

extern "C" void* fn_800D0544(void*, void*);
extern "C" s32 fn_80021994(void*);
extern u8 lbl_802BB0FC[];
extern char lbl_802890EC[];
extern char* lbl_80288FD0[];
#pragma use_lmw_stmw off
extern "C" void fn_800CFB90(u8* p) {
    int i, j;
    u8 id;
    void* tex;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            id = lbl_802BB0FC[0x170 + i * 4 + j];
            if (id != 0xff) {
                Picture_800CFB90*& pane = *(Picture_800CFB90**)(p + i * 16 + j * 4 + 0xcc);
                if (id == fn_80021994(lbl_802BB0FC)) {
                    tex = fn_800D0544(p, lbl_802890EC);
                    pane->changeTexture(tex, 0);
                } else {
                    tex = fn_800D0544(p, lbl_80288FD0[id]);
                    pane->changeTexture(tex, 0);
                }
                pane->visible = 1;
            }
        }
    }
}
#pragma use_lmw_stmw reset
extern "C" void fn_8017A4F8(void*);
extern "C" void fn_80178998(void*);
extern "C" void fn_800D0050(u8* p) {
    u8* t;
    if (p[0x264] != 0) {
        *(s32*)(p + 0x258) = *(s32*)(p + 0x258) + 1;
        t = *(u8**)(p + 0x24c);
        if (*(s16*)(t + 6) <= *(s32*)(p + 0x258)) {
            *(s32*)(p + 0x258) -= *(s16*)(t + 6);
        }
        *(f32*)(*(u8**)(p + 0x24c) + 8) = (f32)*(s32*)(p + 0x258);
        fn_8017A4F8(*(void**)(p + 0xc));
        *(s32*)(p + 0x25c) = *(s32*)(p + 0x25c) + 1;
        t = *(u8**)(p + 0x250);
        if (*(s16*)(t + 6) <= *(s32*)(p + 0x25c)) {
            *(s32*)(p + 0x25c) -= *(s16*)(t + 6);
        }
        *(f32*)(*(u8**)(p + 0x250) + 8) = (f32)*(s32*)(p + 0x25c);
        fn_80178998(*(void**)(p + (p[0x285] << 4) + 0xcc));
    }
}

extern "C" void fn_800D0140(u8* p) {
    if (p[0x28c] != 0) {
        u8* tbl = g_naviQuizHIO;
        s32 r = NaviQuizScreen_moveTitlePane(p, p[0x28b], tbl[0x12], *(f32*)(tbl + 0x14), lbl_80300F38, 0, 0);
        p[0x28b]++;
        if (r == 1) {
            p[0x28b] = 0;
            p[0x28c] = 0;
            p[0x28d] = 1;
        }
    }
}

// Puts the title's pane where it is at the given frame of a horizontal slide between two offsets from its place in
// the layout, and fades it in or out (NaviPonFade) at the same rate. curve is a NaviPonCurve.
// Returns 1 once the slide is over, 0 while it runs or before it starts (frame < 0).
extern "C" s32 NaviQuizScreen_moveTitlePane(u8* self, s16 frame, u8 frameNum, f32 startOffsetX, f32 endOffsetX, s32 curve, s32 fade) {
    NaviQuizScreen* quiz = (NaviQuizScreen*)self;
    if (frame < 0) {
        return 0;
    }
    if (frame > frameNum) {
        return 1;
    }
    f32 rate = NaviQuizScreen_getCurveRate(self, frameNum, frame, curve, startOffsetX, endOffsetX);
    f32 moved = rate * (endOffsetX - startOffsetX);
    quiz->titlePane->move(quiz->titleX + (startOffsetX + moved), quiz->titleY);
    if (fade != NAVI_PON_FADE_NONE) {
        if (fade == NAVI_PON_FADE_OUT) {
            rate = lbl_80300F48 - rate; // 1.0f - rate
        }
        quiz->titlePane->setAlpha((s32)((f32)quiz->titleAlpha * rate));
    }
    return 0;
}

// Puts a player's pane where it is at the given frame of a vertical slide between two offsets from its place in
// the layout, and fades it in or out (NaviPonFade) at the same rate. curve is a NaviPonCurve.
// Returns 1 once the slide is over, 0 while it runs or before it starts (frame < 0).
extern "C" s32 NaviQuizScreen_movePlayerPane(u8* self, s32 playerNo, s16 frame, u8 frameNum, s32 curve, s32 fade, f32 startOffsetY, f32 endOffsetY) {
    NaviQuizScreen* quiz = (NaviQuizScreen*)self;
    if (frame < 0) {
        return 0;
    }
    if (frame > frameNum) {
        return 1;
    }
    f32 rate = NaviQuizScreen_getCurveRate(self, frameNum, frame, curve, startOffsetY, endOffsetY);
    f32 moved = rate * (endOffsetY - startOffsetY);
    quiz->playerPanes[playerNo]->move(quiz->playerX[playerNo], quiz->playerY[playerNo] + (startOffsetY + moved));
    if (fade != NAVI_PON_FADE_NONE) {
        if (fade == NAVI_PON_FADE_OUT) {
            rate = lbl_80300F48 - rate; // 1.0f - rate
        }
        f32 alpha = quiz->playerAlphas[playerNo];
        quiz->playerPanes[playerNo]->setAlpha((s32)(alpha * rate));
    }
    return 0;
}

extern "C" void fn_800D0410(u8* p) {
    char* base = lbl_802B7CA0 + 0x1424;
    fn_80060794(base, base + 0x204, base + 0x208, p + 8);
}

extern "C" void mDoHIO_deleteChild(void* p, s8 child);
extern unsigned char g_mDoHIO_root[];
extern "C" void fn_800D044C(u8* p) {
    VObjDel* o;
    o = *(VObjDel**)(p + 0x24c);
    if (o != nullptr) {
        o->v0(1);
    }
    o = *(VObjDel**)(p + 0x250);
    if (o != nullptr) {
        o->v0(1);
    }
    o = *(VObjDel**)(p + 0x254);
    if (o != nullptr) {
        o->v0(1);
    }
    o = *(VObjDel**)(p + 0xc);
    if (o != nullptr) {
        o->v0(1);
    }
    (*(VObjDel**)(p + 4))->v7();
    s8* tbl = (s8*)g_naviQuizHIO;
    s8 child = tbl[4];
    if (child >= 0) {
        s32 n = *(s32*)(tbl + 8) - 1;
        *(s32*)(tbl + 8) = n;
        if (n == 0) {
            mDoHIO_deleteChild(g_mDoHIO_root + 4, child);
            tbl[4] = -1;
        }
    }
}

extern "C" void* fn_8015FDA8(void*, void*);
extern "C" void* fn_800D0544(void* param_1, void* param_2) {
    return fn_8015FDA8(param_2, *(void**)((u8*)param_1 + 4));
}

extern "C" void fn_800D0798(void* param_1) {
    VObj_800A1A64* obj = *(VObj_800A1A64**)(lbl_802B7CA0 + 0x1394);
    obj->v3();
    f32 c = lbl_80300F38;
    fn_80179CB4(*(void**)((char*)param_1 + 4), obj, c, c);
}

extern "C" void* fn_800D07FC(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_802891CC;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}
