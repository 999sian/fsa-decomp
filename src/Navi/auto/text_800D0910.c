#include "types.h"
#include "Navi/d_com_inf_game.h"
#include "Navi/d_envBlend.h" // NAVI_EVENT_OFFSET
#include "Navi/d_pon.h"

extern "C" void fn_8017A4F8(void* p);
extern "C" void mDoHIO_deleteChild(void* p, s8 flag);
extern f64 lbl_80300F90;

struct PonDigit : J2DPane {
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
    virtual void slot13(void*);
    virtual void slot14(void*);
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

    virtual void* changeTexture(s32, u8);
};
struct PonWaku : PonDigit {
    virtual void slot59();
    virtual void slot60();
    virtual void slot61();
    virtual void slot62();
    virtual void slot63();
    virtual void slot64();
    virtual void slot65();
    struct Color {
        u8 r, g, b, a;
        Color(u8 r, u8 g, u8 b, u8 a) : r(r), g(g), b(b), a(a) {}
    };
    virtual void setColors(Color, Color);
};

struct VObj_800D3274 {
    virtual void v0(s32 mode);
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
};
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

struct VObj_800A1A64 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};

// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x800d0910-0x800d3600 (24 functions). split_file divides it into the game's real files.

#include "Navi/d_anm_player.h"

extern f32 lbl_80300F88;
extern f32 lbl_802FEAB0;
extern f64 lbl_80300FA8;
extern f64 lbl_80300FB0;
extern f64 lbl_80300FB8;

static inline f32 navi_sqrtf(f32 x)
{
    if (x > lbl_80300F88) {
        f64 guess = __frsqrte((f64)x);
        guess = lbl_80300FA8 * guess * (lbl_80300FB0 - guess * guess * x);
        guess = lbl_80300FA8 * guess * (lbl_80300FB0 - guess * guess * x);
        guess = lbl_80300FA8 * guess * (lbl_80300FB0 - guess * guess * x);
        return (f32)(x * guess);
    } else if (x < lbl_80300FB8) {
        return lbl_802FEAB0;
    } else {
        int t;
        u32 bits = *(u32*)&x;
        switch (bits & 0x7f800000) {
        case 0x7f800000:
            t = (bits & 0x007fffff) ? 1 : 2;
            break;
        case 0:
            t = (bits & 0x007fffff) ? 5 : 3;
            break;
        default:
            t = 4;
            break;
        }
        if (t == 1) {
            return lbl_802FEAB0;
        }
        return x;
    }
}

extern "C" s32 NaviPonScreen_movePlayerPane(u8* p, s32 idx, s16 t, u8 max, s32 b, s32 mode, f32 from, f32 to);
extern "C" s32 NaviPonScreen_moveTitlePane(u8* p, s16 a, u8 b, f32 x, f32 y, s32 c, s32 mode);
extern void* lbl_80289490[];
extern "C" void fn_8015AB1C(void* ptr);
extern char lbl_802B7CA0[];
extern f32 lbl_80300F88;
extern "C" void fn_80179CB4(void*, void*, f32, f32);
extern "C" void fn_80060794(void*, void*, void*, void*);
extern "C" void fn_8015FDA8(void*, void*);
extern "C" unsigned char g_naviPonHIO[];
extern char g_mDoHIO_root[];
extern char lbl_802891D8[];
extern s32 lbl_802FEC70;
extern s32 lbl_802FD4E0;
extern s32 lbl_802FD4E4;
extern s32 lbl_802FD4EC;
extern "C" u8 mDoHIO_createChild(void*, void*, void*);
extern "C" void* fn_8015A90C(u32 size);
extern "C" void* J2DScreen_ctor(void* self);
extern "C" void* JUTAssertion_getSDevice(void);
extern "C" void JUTAssertion_showAssert_f(void* a, void* b, s32 c, void* d, void* e, ...);
extern "C" void fn_80007AB8(void* a, s32 b, void* c, ...);
extern "C" void J2DScreen_setPriority(void* a, void* b, s32 c, void* d);
extern "C" void fn_800D0A4C(u8* p);
extern "C" void fn_800D1E44(u8* p);
extern "C" void fn_800D0910(u8* p) {
    char* base = lbl_802891D8;
    register u8* tbl = g_naviPonHIO;
    void* obj;
    s32 v;
    if ((s8)tbl[4] < 0) {
        tbl[4] = mDoHIO_createChild(g_mDoHIO_root + 4, base + 0x140, tbl);
    }
    *(s32*)(g_naviPonHIO + 8) += 1;
    v = lbl_802FEC70;
    *(s32*)(p + 4) = v;
    obj = fn_8015A90C(0x118);
    if (obj != 0) {
        obj = J2DScreen_ctor(obj);
    }
    *(void**)(p + 0xc) = obj;
    if (*(void**)(p + 0xc) == 0) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), base + 0x150, 0x79, &lbl_802FD4E0, base + 0x164);
        fn_80007AB8(base + 0x150, 0x79, &lbl_802FD4E4);
    }
    J2DScreen_setPriority(*(void**)(p + 0xc), &lbl_802FD4EC, 0x100000, *(void**)(p + 4));
    fn_800D0A4C(p);
    fn_800D1E44(p);
    p[0x286] = 0;
    p[0x267] = 0;
    p[0x268] = 0;
    p[0x266] = 0;
    p[0x26c] = 0;
    p[0x265] = 0;
    p[0x283] = 0;
    p[0x284] = 0;
    ((s8*)p)[0x26e] = -1;
    p[0x287] = 0;
    p[0x264] = 0;
}

extern "C" void fn_800D1E44(u8* p) {
    u8* tbl = g_naviPonHIO;
    s32 i;
    p[0x26d] = 0;
    for (i = 0; i < 4; i++) {
        NaviPonScreen_movePlayerPane(p, i, p[0x26d], tbl[0x11], 0, 0, *(f32*)(tbl + 0xc), lbl_80300F88);
    }
    NaviPonScreen_moveTitlePane(p, p[0x26d], g_naviPonHIO[0x12], *(f32*)(g_naviPonHIO + 0x14), lbl_80300F88, 0, 0);
}

struct NaviState_800D1EE8;
typedef void (NaviState_800D1EE8::*NaviStateFn_800D1EE8)();
extern NaviStateFn_800D1EE8 lbl_80289394[];
extern "C" void fn_800D1EE8(NaviState_800D1EE8* p) {
    (p->*lbl_80289394[((u8*)p)[0x264]])();
}

#pragma use_lmw_stmw off
// State function of NAVI_PON_STATE_SLIDE_IN: slides the panes of the players taking part in, one a little after the
// other, and goes on to NAVI_PON_STATE_PLAY once they are all in place.
extern "C" void NaviPonScreen_slideIn(u8* self) {
    NaviPonHIO* hio;
    NaviGameInfo* gameInfo;
    s32 playerDone[NAVI_PON_PLAYER_NUM];
    s32 i;
    NaviPonScreen* pon = (NaviPonScreen*)self;
    gameInfo = (NaviGameInfo*)lbl_802B7CA0;
    hio = (NaviPonHIO*)g_naviPonHIO;
    for (i = 0; i < NAVI_PON_PLAYER_NUM; i++) {
        if (!(gameInfo->playerMask & (1 << (u8)i))) {
            playerDone[i] = TRUE;
        } else {
            playerDone[i] = NaviPonScreen_movePlayerPane(self, i, (s16)(pon->slideFrame - hio->playerDelay * i), hio->playerSlideFrames,
                                                         NAVI_PON_CURVE_SQUARE, NAVI_PON_FADE_IN, hio->playerStartOffsetY, lbl_80300F88);
        }
    }
    pon->slideFrame++;
    if (playerDone[0] == TRUE && playerDone[1] == TRUE && playerDone[2] == TRUE && playerDone[3] == TRUE) {
        pon->slideFrame = 0;
        pon->state = NAVI_PON_STATE_PLAY;
    }
}

extern "C" void NaviPonScreen_beginRound(NaviPonScreen*);
extern "C" int fn_801E41AC(char* buffer, const char* format, ...);
extern "C" s32 fn_800D2F3C(void* screen, void* name);
extern "C" void NaviPonScreen_setSigns(u8*);
extern "C" void NaviPonScreen_showRoundResult(u8*);
extern "C" void NaviPonScreen_revealSigns(u8*);
extern "C" void NaviPonScreen_showMarks(u8*);
extern "C" void NaviPonScreen_animateFlying(u8*);
extern "C" void NaviPonScreen_animateWinner(u8*);
extern "C" void NaviPonScreen_slideTitleIn(u8*);
// State function that runs while the rounds are played: starts what the current game event asks for, then updates the
// signs, the marks and the animations. Goes on to the closing state when the event says so.
extern "C" void NaviPonScreen_play(u8* self) {
    extern u8 lbl_802BB0FC[];
    NaviPonScreen* pon = (NaviPonScreen*)self;
    switch (*(s32*)(lbl_802BB0FC + NAVI_EVENT_OFFSET)) {
    case NAVI_PON_EVENT_BEGIN_ROUND:
        if (!pon->roundBegun) {
            NaviPonScreen_beginRound(pon);
            pon->roundBegun = TRUE;
        }
        break;
    case NAVI_PON_EVENT_SET_SIGNS:
        NaviPonScreen_setSigns(self);
        break;
    case NAVI_PON_EVENT_SHOW_MARKS:
        pon->showMarks = TRUE;
        break;
    case NAVI_PON_EVENT_REVEAL_SIGNS:
        pon->signTimer = 0;
        pon->revealingSigns = TRUE;
        break;
    case NAVI_PON_EVENT_ROUND_RESULT:
        NaviPonScreen_showMarks(self);
        pon->showMarks = FALSE;
        NaviPonScreen_showRoundResult(self);
        pon->roundBegun = FALSE;
        break;
    case NAVI_PON_EVENT_CLOSE_46:
    case NAVI_PON_EVENT_CLOSE_0B:
        pon->state = NAVI_PON_STATE_SLIDE_OUT;
        break;
    }
    NaviPonScreen_revealSigns(self);
    NaviPonScreen_showMarks(self);
    NaviPonScreen_animateWinner(self);
    NaviPonScreen_animateFlying(self);
    NaviPonScreen_slideTitleIn(self);
}

/**
 * State function that closes the screen: slides out and fades the panes of the players taking part, one after the
 * other, and the title if it is shown. Once all of them are gone, tells the owner to move on.
 */
extern "C" void NaviPonScreen_slideOut(u8* self) {
    NaviPonHIO* hio;
    NaviGameInfo* gameInfo;
    s32 playerDone[NAVI_PON_PLAYER_NUM];
    s32 titleDone;
    s32 i;
    NaviPonScreen* pon = (NaviPonScreen*)self;
    gameInfo = (NaviGameInfo*)lbl_802B7CA0;
    hio = (NaviPonHIO*)g_naviPonHIO;
    for (i = 0; i < NAVI_PON_PLAYER_NUM; i++) {
        if (!(gameInfo->playerMask & (1 << (u8)i))) {
            playerDone[i] = TRUE;
        } else {
            playerDone[i] = NaviPonScreen_movePlayerPane(self, i, (s16)(pon->slideFrame - hio->playerDelay * i), hio->playerSlideFrames,
                                                         NAVI_PON_CURVE_SQUARE, NAVI_PON_FADE_OUT, lbl_80300F88, hio->playerStartOffsetY);
        }
    }
    if (pon->titleSlideDone) {
        titleDone = NaviPonScreen_moveTitlePane(self, pon->slideFrame, ((NaviPonHIO*)g_naviPonHIO)->titleSlideFrames, lbl_80300F88,
                                                ((NaviPonHIO*)g_naviPonHIO)->titleStartOffsetX, NAVI_PON_CURVE_SQUARE, NAVI_PON_FADE_OUT);
    } else {
        titleDone = TRUE;
    }
    pon->slideFrame++;
    if (playerDone[0] == TRUE && playerDone[1] == TRUE && playerDone[2] == TRUE && playerDone[3] == TRUE && titleDone == TRUE) {
        pon->slideFrame = 0;
        pon->finished = TRUE;
    }
}

extern "C" void fn_80178998(void*);
extern char lbl_802FD504[8];
extern char lbl_802893B8[];
extern "C" void NaviPonScreen_beginRound(NaviPonScreen* p) {
    int i;
    char name[16];
    ++p->unk_0x26C;
    fn_801E41AC(name, lbl_802FD504, p->unk_0x26C);
    ((PonDigit*)p->numberPane)->changeTexture(fn_800D2F3C(p, name), 0);
    if (p->unk_0x26C == 1) {
        p->titleSliding = 1;
    }
    if (p->linkNo != -1) {
        p->unk_0xA0 = 0;
        ((f32*)p->unk_0x9C)[2] = p->unk_0xA0;
        fn_8017A4F8(p->screen);
        ((PonDigit*)p->wakuPanes[p->linkNo][0])->slot14(0);
        p->linkAnmFrame = 0;
        ((f32*)p->linkAnm)[2] = p->linkAnmFrame;
        fn_80178998(p->linkPanes[p->linkNo]);
        ((PonDigit*)p->linkPanes[p->linkNo])->slot13(0);
        p->linkNo = -1;
    }
    p->playLinkAnm = 0;
    p->revealingSigns = 0;
    p->showMarks = 0;
    p->playFlyingAnm = 0;
    p->flyingAnmFrame = 0;
    ((f32*)p->flyingAnm)[2] = p->flyingAnmFrame;
    fn_8017A4F8(p->screen);
    for (i = 0; i < NAVI_PON_PLAYER_NUM; i++) {
        p->flyingPanes[i]->visible = 0;
        p->hitCounts[i] = 0;
        for (int j = 0; j < 4; j++) {
            p->signPanes[i][j]->visible = 0;
            p->atariPanes[i][j]->visible = 0;
            p->hasSign[i][j] = 0;
            ((PonDigit*)p->jikanPanes[i][j])->changeTexture(fn_800D2F3C(p, lbl_802893B8), 0);
            ((PonWaku*)p->wakuPanes[i][j])->setColors(*(PonWaku::Color*)&p->wakuColors0[i][j], *(PonWaku::Color*)&p->wakuColors1[i][j]);
        }
        for (int j = 0; j < 5; j++) {
            p->batuPanes[i][j]->visible = 0;
        }
    }
}

#pragma use_lmw_stmw reset
extern "C" u8 lbl_802BB0FC[];
extern void* lbl_802892D0[];
extern "C" s32 fn_800D2F3C(void* param_1, void* param_2);
#pragma use_lmw_stmw off
extern "C" void NaviPonScreen_setSigns(u8* p) {
    u8* q;
    u8* col;
    u8* cell;
    s32 j;
    s32 k;
    s32 i;
    p[0x26a] = *(s32*)(lbl_802BB0FC + 0x130);
    p[0x26b] = 0;
    p[0x269] = *(s32*)(lbl_802BB0FC + 0x198);
    col = p;
    cell = p;
    for (k = 0; k < 4; k++) {
        q = col;
        for (i = 0; i < p[0x26a]; i++) {
            q[0x26f] = 1;
            q++;
        }
        q = cell;
        for (j = 0; j < 4; j++) {
            s32 v = fn_800D2F3C(p, lbl_802892D0[p[0x269] * 4 + k]);
            void* obj = *(void**)(q + 0x17c);
            (*(void (**)(void*, s32, s32))(**(u32**)obj + 0x110))(obj, v, 0);
            q += 4;
        }
        col += 4;
        cell += 0x10;
    }
}

extern void* lbl_802FD4D8[2];
extern "C" void fn_800D2948(u8*, int);
extern "C" void NaviPonScreen_showRoundResult(u8* self) {
    int i, j, winner, best;
    NaviPonScreen* p = (NaviPonScreen*)self;
    best = 5000;
    winner = -1;
    for (i = 0; i < 4; i++) {
        if (((NaviGameInfo*)lbl_802B7CA0)->playerMask & (1 << (u8)i)) {
            int missed = 0;
            for (j = 0; j < 4; j++) {
                if (p->signPanes[i][j]->visible && !p->atariPanes[i][j]->visible) {
                    ((PonDigit*)p->signPanes[i][j])->changeTexture(fn_800D2F3C(p, lbl_802FD4D8[p->unk_0x269]), 0);
                    missed = 1;
                }
            }
            if (missed) {
                p->batuPanes[i][0]->visible = 1;
                p->hitCounts[i] = 0xff;
            }
            if (p->hitCounts[i] != 0xff) {
                fn_800D2948(self, i);
                int time = *(s32*)(lbl_802BB0FC + 0x188 + 4*i);
                if (time < best) {
                    best = time;
                    winner = i;
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (((NaviGameInfo*)lbl_802B7CA0)->playerMask & (1 << (u8)i)) {
            if (p->hitCounts[i] == 0xff) {
                ((PonWaku*)p->wakuPanes[i][1])->setColors(PonWaku::Color(100,100,100,255), PonWaku::Color(100,100,100,255));
                ((PonWaku*)p->wakuPanes[i][2])->setColors(PonWaku::Color(100,100,100,255), PonWaku::Color(100,100,100,255));
                ((PonWaku*)p->wakuPanes[i][3])->setColors(PonWaku::Color(100,100,100,255), PonWaku::Color(100,100,100,255));
            } else if (i == winner) {
                p->linkNo = i;
                ((PonWaku*)p->wakuPanes[i][0])->setColors(PonWaku::Color(0,0,0,0), PonWaku::Color(255,98,95,255));
                ((PonDigit*)p->linkPanes[i])->slot13(p->linkAnm);
                ((PonDigit*)p->wakuPanes[i][0])->slot14(p->unk_0x9C);
                p->playLinkAnm = 1;
            }
        }
    }
}

extern "C" int fn_801E41AC(char*, const char*, ...);
extern char lbl_802893C8[];
#pragma use_lmw_stmw off
extern "C" void fn_800D2948(u8* p, int player) {
    char buf[40];
    s32 score = *(s32*)(lbl_802BB0FC + 0x188 + player * 4);
    fn_801E41AC(buf, lbl_802893C8, score / 1000);
    (*(PonDigit**)(p + 0x13c + player * 16))->changeTexture(fn_800D2F3C(p, buf), 0);
    score %= 1000;
    fn_801E41AC(buf, lbl_802893C8, score / 100);
    (*(PonDigit**)(p + 0x140 + player * 16))->changeTexture(fn_800D2F3C(p, buf), 0);
    score %= 100;
    fn_801E41AC(buf, lbl_802893C8, score / 10);
    (*(PonDigit**)(p + 0x144 + player * 16))->changeTexture(fn_800D2F3C(p, buf), 0);
    score %= 10;
    fn_801E41AC(buf, lbl_802893C8, score / 1);
    (*(PonDigit**)(p + 0x148 + player * 16))->changeTexture(fn_800D2F3C(p, buf), 0);
}
#pragma use_lmw_stmw reset

/**
 * While revealingSigns is set, shows the next sign of every player taking part, one each time signTimer runs out. A
 * player with the "flying" result gets a cross and the "flying" pane instead.
 */
extern "C" void NaviPonScreen_revealSigns(u8* self) {
    NaviPonScreen* pon = (NaviPonScreen*)self;
    if (!pon->revealingSigns) return;
    if (pon->signTimer) {
        pon->signTimer--;
        return;
    }
    if (pon->nextSign > pon->roundLength) {
        pon->revealingSigns = FALSE;
        return;
    }
    for (int i = 0; i < NAVI_PON_PLAYER_NUM; i++) {
        if (((NaviGameInfo*)lbl_802B7CA0)->playerMask & (1 << (u8)i)) {
            if (lbl_802BB0FC[NAVI_PON_RESULT_OFFSET + i] & NAVI_PON_RESULT_FLYING) {
                pon->batuPanes[i][0]->visible = TRUE;
                pon->flyingPanes[i]->visible = TRUE;
                pon->playFlyingAnm = TRUE;
                pon->hitCounts[i] = NAVI_PON_HITS_CROSSED;
            } else if (pon->hasSign[i][pon->nextSign]) {
                pon->signPanes[i][pon->nextSign]->visible = TRUE;
            }
        }
    }
    pon->nextSign++;
    pon->signTimer = ((NaviPonHIO*)g_naviPonHIO)->signInterval;
}

/**
 * While showMarks is set, shows how each player taking part has done: a mark for each hit, or the crosses if the
 * player's result says so. Leaves out the players with the "flying" result, whose panes NaviPonScreen_revealSigns shows.
 */
extern "C" void NaviPonScreen_showMarks(u8* self)
{
    NaviPonScreen* pon = (NaviPonScreen*)self;
    if (!pon->showMarks) return;
    for (int i = 0; i < NAVI_PON_PLAYER_NUM; ++i) {
        if (!(((NaviGameInfo*)lbl_802B7CA0)->playerMask & (1 << (u8)i))) continue;
        u8 result = lbl_802BB0FC[NAVI_PON_RESULT_OFFSET + i];
        if (result & NAVI_PON_RESULT_FLYING) continue;
        if ((u8)(result & NAVI_PON_RESULT_CROSSED)) {
            pon->batuPanes[i][0]->visible = TRUE;
            pon->batuPanes[i][pon->roundLength]->visible = TRUE;
            pon->hitCounts[i] = NAVI_PON_HITS_CROSSED;
        } else {
            const int hits = pon->hitCounts[i] = lbl_802BB0FC[NAVI_PON_HITS_OFFSET + i * NAVI_PON_HITS_STRIDE];
            int j = 0;
            while (j < hits) {
                pon->atariPanes[i][j]->visible = TRUE;
                ++j;
            }
        }
    }
}

#pragma use_lmw_stmw reset
extern "C" void NaviPonScreen_animateFlying(u8* p) {
    if (p[0x265] != 0) {
        ((NaviAnmPlayer*)(p + 0x25c))->play();
        fn_8017A4F8(*(void**)(p + 0xc));
    }
}

extern "C" void fn_80178998(void* p);
extern "C" void NaviPonScreen_animateWinner(u8* self) {
    NaviPonScreen* pon = (NaviPonScreen*)self;
    if (pon->playLinkAnm) {
        ((NaviAnmPlayer*)&pon->unk_0x9C)->play();
        fn_8017A4F8(pon->screen);
        ((NaviAnmPlayer*)&pon->linkAnm)->play();
        fn_80178998(pon->linkPanes[pon->linkNo]);
    }
}

extern "C" s32 fn_800D2F3C(void* param_1, void* param_2) {
    fn_8015FDA8(param_2, *(void**)((u8*)param_1 + 4));
}

extern "C" void NaviPonScreen_slideTitleIn(u8* p) {
    if (p[0x283] != 0) {
        u8* tbl = (u8*)g_naviPonHIO;
        s32 r = NaviPonScreen_moveTitlePane(p, p[0x26d], tbl[0x12], *(f32*)(tbl + 0x14), lbl_80300F88, 0, 0);
        p[0x26d]++;
        if (r == 1) {
            p[0x26d] = 0;
            p[0x283] = 0;
            p[0x284] = 1;
        }
    }
}

extern f32 lbl_80300F98;
extern "C" f32 NaviPonScreen_getCurveRate(u8* p, s32 idx, s32 t, s32 b, f32 from, f32 to);
// Puts a player's pane where it is at the given frame of a vertical slide between two offsets from its place in
// the layout, and fades it in or out (NaviPonFade) at the same rate. curve is a NaviPonCurve.
// Returns 1 once the slide is over, 0 while it runs or before it starts (frame < 0).
extern "C" s32 NaviPonScreen_movePlayerPane(u8* self, s32 playerNo, s16 frame, u8 frameNum, s32 curve, s32 fade, f32 startOffsetY, f32 endOffsetY) {
    NaviPonScreen* pon = (NaviPonScreen*)self;
    if (frame < 0) {
        return 0;
    }
    if (frame > frameNum) {
        return 1;
    }
    f32 rate = NaviPonScreen_getCurveRate(self, frameNum, frame, curve, startOffsetY, endOffsetY);
    f32 moved = rate * (endOffsetY - startOffsetY);
    pon->playerPanes[playerNo]->move(pon->playerX[playerNo], pon->playerY[playerNo] + (startOffsetY + moved));
    if (fade != NAVI_PON_FADE_NONE) {
        if (fade == NAVI_PON_FADE_OUT) {
            rate = lbl_80300F98 - rate; // 1.0f - rate
        }
        f32 alpha = pon->playerAlphas[playerNo];
        pon->playerPanes[playerNo]->setAlpha((s32)(alpha * rate));
    }
    return 0;
}

/**
 * Puts the title pane where it is at the given frame of a horizontal slide between two offsets from its place in the
 * layout, and fades it in or out (NaviPonFade) at the same rate. curve is a NaviPonCurve.
 * Returns 1 once the slide is over, 0 while it runs or before it starts (frame < 0).
 */
extern "C" s32 NaviPonScreen_moveTitlePane(u8* self, s16 frame, u8 frameNum, f32 startOffsetX, f32 endOffsetX, s32 curve, s32 fade) {
    NaviPonScreen* pon = (NaviPonScreen*)self;
    if (frame < 0) {
        return 0;
    }
    if (frame > frameNum) {
        return 1;
    }
    f32 rate = NaviPonScreen_getCurveRate(self, frameNum, frame, curve, startOffsetX, endOffsetX);
    f32 moved = rate * (endOffsetX - startOffsetX);
    pon->titlePane->move(pon->titleX + (startOffsetX + moved), pon->titleY);
    if (fade != NAVI_PON_FADE_NONE) {
        if (fade == NAVI_PON_FADE_OUT) {
            rate = lbl_80300F98 - rate; // 1.0f - rate
        }
        pon->titlePane->setAlpha((s32)((f32)pon->titleAlpha * rate));
    }
    return 0;
}

extern "C" void fn_800D3238(u8* p) {
    char* base = lbl_802B7CA0 + 0x1424;
    fn_80060794(base, base + 0x204, base + 0x208, p + 8);
}

extern "C" void fn_800D3274(u8* p) {
    VObj_800D3274* o = *(VObj_800D3274**)(p + 0x134);
    if (o != 0) {
        o->v0(1);
    }
    o = *(VObj_800D3274**)(p + 0xc);
    if (o != 0) {
        o->v0(1);
    }
    o = *(VObj_800D3274**)(p + 0x4);
    o->v7();
    s8 c = ((s8*)g_naviPonHIO)[4];
    if (c >= 0) {
        *(s32*)((u8*)g_naviPonHIO + 8) = *(s32*)((u8*)g_naviPonHIO + 8) - 1;
        if (*(s32*)((u8*)g_naviPonHIO + 8) == 0) {
            mDoHIO_deleteChild((u8*)g_mDoHIO_root + 4, c);
            ((s8*)g_naviPonHIO)[4] = -1;
        }
    }
}

extern char lbl_802F0BC0[];
extern f32 lbl_80300FCC;
extern f32 lbl_80300FC8;
extern f32 lbl_80300FC0;
extern f32 lbl_80300FC4;
extern "C" f32 NaviPonScreen_getCurveRate(u8* p, s32 max, s32 t, s32 b, f32 from, f32 to) {
    if (max <= 0) {
        return lbl_80300F98;
    }
    if (t < 0) {
        t = 0;
    }
    if (t > max) {
        t = max;
    }
    f32 r = (f32)t / (f32)max;
    switch ((u8)b) {
    case 0:
        return navi_sqrtf(r);
    case 1:
        return r * r;
    case 3: {
        f32 v = *(f32*)(lbl_802F0BC0 + (((s32)(lbl_80300FCC * r * 0.5f)) >> 2 & 0x3FF8));
        return v * v;
    }
    case 4:
        return 2.0f * (2.0f * r - 1.0f) - 1.0f;
    case 5: {
        f32 v = *(f32*)(lbl_802F0BC0 + (((s32)(lbl_80300FC8 * r * 0.5f)) >> 2 & 0x3FF8));
        return v * v;
    }
    default:
        return lbl_802FEAB0;
    }
}

extern "C" void fn_800D3554(void* param_1) {
    VObj_800A1A64* obj = *(VObj_800A1A64**)(lbl_802B7CA0 + 0x1394);
    obj->v3();
    f32 c = lbl_80300F88;
    fn_80179CB4(*(void**)((char*)param_1 + 4), obj, c, c);
}

extern "C" void* fn_800D35B8(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80289490;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}
