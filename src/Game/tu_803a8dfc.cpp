// TU 0x803a8dfc-0x803b7dcc.
// Function bodies adapted from EverydaySimpleDev/FSA-Decomp (CC0), commit 09725c3.
// Remaining functions of this TU are not yet decompiled.
#include "Game/PalSceneLayout.h"
#include "types.h"

#include "JSystem/J2D/J2DScreen.h"
#include "JSystem/J2D/J2DPicture.h"
#include "JSystem/JKernel/JKRHeap.h"
#include "JSystem/JParticle/JPAEmitter.h"
#include "JSystem/JUtility/JUTVideo.h"
#include "Game/ItemBase.h"
#include "Game/IntroReady.h"

// Pane names of the intro menu (lbl_80476208, lbl_80476270, lbl_804762D0).
static const u64 sIntroTitleTags[13] = {
    'Tmmt01', 'Tmmt02', 'Pmmw01', 'Pmmw02', 'Pmmw03', 'Pmmw04', 'Pmmw05',
    'Pmmw06', 'Pmmw07', 'Pmmw08', 'Pmmw09', 'Pmmwk01', 'Pmmwk02',
};
static const u64 sIntroPanelTags[4][3] = {
    { 'P1agb01', 'P1agbb01', 'P1agbb02' },
    { 'P2agb01', 'P2agbb01', 'P2agbb02' },
    { 'P3agb01', 'P3agbb01', 'P3agbb02' },
    { 'P4agb01', 'P4agbb01', 'P4agbb02' },
};
static const u64 sIntroOkTags[4][2] = {
    { 'P1ok01', 'P1ok02' },
    { 'P2ok01', 'P2ok02' },
    { 'P3ok01', 'P3ok02' },
    { 'P4ok01', 'P4ok02' },
};

// Animations of the result menu's players (this TU's .data, 0x804AF888): the frame shown at each
// step and the time the step ends, -1 for the last one.
static s32 sWinnerFrames[17] = { // lbl_804AF888
    -1, 2, 1, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13,
};
static s32 sWinnerTimes[17] = {  // lbl_804AF8CC
    22, 24, 26, 28, 30, 32, 34, 36, 38, 40, 42, 44, 46, 48, 56, 58, -1,
};
static s32 sPlayerFrames[14] = { // lbl_804AF910
    0, 1, 2, 3, 0, 1, 2, 3, 0, 1, 2, 3, 4, 6,
};
static s32 sPlayerTimes[14] = {  // lbl_804AF948
    6, 12, 18, 24, 30, 36, 42, 48, 54, 60, 66, 72, 76, -1,
};
static const char* sPlayerTextures[4] = { // lbl_804AF980
    "P1.bti", "P2.bti", "P3.bti", "P4.bti",
};
static const char* sRankTextures[4] = {   // 0x804AF990
    "kk_1st_01.bti", "kk_2nd_01.bti", "kk_3rd_01.bti", "kk_4th_01.bti",
};

extern "C" int snprintf(char* s, unsigned long n, const char* fmt, ...);
extern "C" void fn_8013B414(void* a, f32* b, s32 c);
extern const char lbl_805433C0;
extern const char lbl_805433C4;
extern char lbl_8047641C[];
extern "C" void Map_DrawSpriteFrame(void* mgr, void* pos, void* res, s32 id, DrawRec* rec, f32 sx, f32 sy);

struct SprMgr_803A8F5C {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void* v18(s32 kind, char* name);
};

struct VPane_803A8F5C {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void setAlpha(u8 a);
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4C();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5C();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6C();
    virtual void v70();
    virtual void v74();
    virtual void v78();
    virtual void v7C();
    virtual void v80();
    virtual void v84();
    virtual void v88();
    virtual void v8C();
    virtual void v90();
    virtual void v94();
    virtual void v98();
    virtual void v9C();
    virtual void vA0();
    virtual void vA4();
    virtual void vA8();
    virtual void vAC();
    virtual void vB0();
    virtual void vB4();
    virtual void vB8();
    virtual void vBC();
    virtual void vC0();
    virtual void vC4();
    virtual void vC8();
    virtual void vCC();
    virtual void vD0();
    virtual void vD4();
    virtual void vD8();
    virtual void vDC();
    virtual void vE0();
    virtual void vE4();
    virtual void vE8();
    virtual void drawRect(s32 a, s32 b, s32 c, f32 x, f32 y, f32 w, f32 h);
};
extern const f32 lbl_805433D8;
extern const f32 lbl_805433DC;

struct MsgRandom {
    u32 seed;
    f32 get_ufloat_1() {
        union { f32 f; u32 s; } out;
        seed = seed * 0x19660d + 0x3c6ef35f;
        out.s = (seed >> 9) | 0x3f800000;
        return out.f - 1.0f;
    }
};
struct MsgGame {
    u8 pad[GAME_RNG_SEED];
    MsgRandom rnd;
};
extern MsgGame* gGameContext;

extern "C" void __dl__FPv(void* p);

struct VObj_803A8DFC {
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void setAlpha(u8 a);
};

extern "C" s32 fn_8037EFB4(s32 idx);
extern "C" void Graphics_SetOrthoPort(void* p);
extern void* gGraphicsMgr;
// .sdata2 constants of this TU (0.0f, 800.0f, 640.0f); referenced by label until
// the whole TU's literal pool can be emitted in order.
extern const f32 lbl_805433C8;
extern const f32 lbl_805433D8;
extern const f32 lbl_805433DC;
extern s32 lbl_804AF888[];

extern "C" f32* getBounds__7J2DPaneFv(void* this_);
extern "C" s32 Talk_TryFinish(s32 idx);
extern "C" void PlayMenuSound(void* obj, s32 id, s32 v);
extern void* gSoundMgr;
extern u8 gMenuSettings[];
extern u8 gSaveSlots[];
extern void* gPadState;
extern void* sManager__8JUTVideo;
extern const f32 lbl_805433E8;
extern const f32 lbl_805433CC;
extern const f32 lbl_805433D4;
extern const f32 lbl_805433D0;
extern const f32 lbl_805433FC;
extern const f32 lbl_80543400;
extern const f32 lbl_805433EC;
extern const f32 lbl_805433F0;
extern const f32 lbl_805433F4;
extern const f32 lbl_805433F8;

struct VPane_803B14F8 {
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0C();
    virtual void move(f32 x, f32 y);
};

struct VScreen_803B14F8 {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual VPane_803B14F8* v3C(s32 a, s32 b);
};

extern const f32 lbl_80543424;
extern "C" u8 fn_80389BF0(s32 i, s32 id);

struct Pane_803B1B60 {
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0C();
    virtual void move(f32 x, f32 y);
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24(s32 a);
};

struct PaneVt_803B38E8 {
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34();
    virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44();
    virtual void v48(); virtual void v4C(); virtual void v50(); virtual void v54();
    virtual void v58(); virtual void v5C(); virtual void v60(); virtual void v64();
    virtual void v68(); virtual void v6C(); virtual void v70(); virtual void v74();
    virtual void v78(); virtual void v7C(); virtual void v80(); virtual void v84();
    virtual void v88(); virtual void v8C(); virtual void v90(); virtual void v94();
    virtual void v98(); virtual void v9C(s32 a);
};
extern void* gMsgMgr;

struct Scr_803B1B60 {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual Pane_803B1B60* v3C(u64 name);
};

struct MsgSinkObj2 {
    u32 m0;
    u32 m4;
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void send(void* msg);
};

struct FVec3 {
    FVec3() {}
    FVec3(f32 ax, f32 ay, f32 az) { x = ax; y = ay; z = az; }
    f32 x, y, z;
};

struct Menu_803B2FB0;
extern "C" void fn_803B2FB0(Menu_803B2FB0*);
extern "C" u32 Pad_GetTriggeredButtons(void*, s32, s32);
extern "C" u32 Pad_IsTriggered(void*, s32, s32);
extern "C" s32 PlayerIndexToPadChannel(s32);
extern "C" void fn_803B236C(void*);
extern "C" void* GetParticleSystem(void);
extern "C" void* SpawnParticleEffect(u32, FVec3*, u32, u32, u32, u32, u32, u32, f32);

// Maps another player's index to a compact slot excluding `self`.
extern "C" s32 fn_803A8DFC(void* this_, s32 self) {
    s32 r = 0;
    switch (self) {
    case 0:
        switch (fn_8037EFB4(self)) {
        case 0: r = 1; break;
        case 1: r = 2; break;
        case 2: r = 3; break;
        }
        break;
    case 1:
        switch (fn_8037EFB4(self)) {
        case 0: r = 0; break;
        case 1: r = 2; break;
        case 2: r = 3; break;
        }
        break;
    case 2:
        switch (fn_8037EFB4(self)) {
        case 0: r = 0; break;
        case 1: r = 1; break;
        case 2: r = 3; break;
        }
        break;
    case 3:
        switch (fn_8037EFB4(self)) {
        case 0: r = 0; break;
        case 1: r = 1; break;
        case 2: r = 2; break;
        }
        break;
    }
    return r;
}

extern "C" void fn_803A8F5C(char* p) {
    char* q;
    char* pos;
    s32 i;
    s32 a;
    u8 shown;
    u8 neg;
    s32 d;
    void* res;
    s32 j;
    Graphics_SetOrthoPort(gGraphicsMgr);
    if (*(u8*)(p + 0x4c0) >= 2) {
        q = p;
        for (i = 0; i < *(s32*)(p + 0x454); i++) {
            a = *(s32*)(q + 0x3e0);
            shown = 0;
            neg = 0;
            if (a < 0) {
                a *= -1;
                neg = 1;
            }
            *(u8*)(*(char**)(q + 0xa8) + 0xb0) = 0;
            *(u8*)(*(char**)(q + 0xf8) + 0xb0) = 0;
            d = (a % 10000) / 1000;
            if (d != 0) {
                *(u8*)(*(char**)(q + 0xb8) + 0xb0) = 1;
                *(u8*)(*(char**)(q + 0x108) + 0xb0) = 1;
                snprintf(((J2DTextBox*)*(char**)(q + 0xb8))->getStringPtr(), 2, &lbl_805433C0, d);
                snprintf(((J2DTextBox*)*(char**)(q + 0x108))->getStringPtr(), 2, &lbl_805433C0, d);
                if (neg) {
                    *(u8*)(*(char**)(q + 0xa8) + 0xb0) = 1;
                    *(u8*)(*(char**)(q + 0xf8) + 0xb0) = 1;
                    snprintf(((J2DTextBox*)*(char**)(q + 0xa8))->getStringPtr(), 2, &lbl_805433C4);
                    snprintf(((J2DTextBox*)*(char**)(q + 0xf8))->getStringPtr(), 2, &lbl_805433C4);
                }
                shown = 1;
            } else {
                *(u8*)(*(char**)(q + 0xb8) + 0xb0) = 0;
                *(u8*)(*(char**)(q + 0x108) + 0xb0) = 0;
            }
            d = (a % 1000) / 100;
            if (d != 0 || shown) {
                *(u8*)(*(char**)(q + 0xc8) + 0xb0) = 1;
                *(u8*)(*(char**)(q + 0x118) + 0xb0) = 1;
                snprintf(((J2DTextBox*)*(char**)(q + 0xc8))->getStringPtr(), 2, &lbl_805433C0, d);
                snprintf(((J2DTextBox*)*(char**)(q + 0x118))->getStringPtr(), 2, &lbl_805433C0, d);
                if (!shown) {
                    if (neg) {
                        *(u8*)(*(char**)(q + 0xb8) + 0xb0) = 1;
                        *(u8*)(*(char**)(q + 0x108) + 0xb0) = 1;
                        snprintf(((J2DTextBox*)*(char**)(q + 0xb8))->getStringPtr(), 2, &lbl_805433C4);
                        snprintf(((J2DTextBox*)*(char**)(q + 0x108))->getStringPtr(), 2, &lbl_805433C4);
                    }
                    shown = 1;
                }
            } else {
                *(u8*)(*(char**)(q + 0xc8) + 0xb0) = 0;
                *(u8*)(*(char**)(q + 0x118) + 0xb0) = 0;
            }
            d = (a % 100) / 10;
            if (d != 0 || shown) {
                *(u8*)(*(char**)(q + 0xd8) + 0xb0) = 1;
                *(u8*)(*(char**)(q + 0x128) + 0xb0) = 1;
                snprintf(((J2DTextBox*)*(char**)(q + 0xd8))->getStringPtr(), 2, &lbl_805433C0, d);
                snprintf(((J2DTextBox*)*(char**)(q + 0x128))->getStringPtr(), 2, &lbl_805433C0, d);
                if (!shown) {
                    if (neg) {
                        *(u8*)(*(char**)(q + 0xc8) + 0xb0) = 1;
                        *(u8*)(*(char**)(q + 0x118) + 0xb0) = 1;
                        snprintf(((J2DTextBox*)*(char**)(q + 0xc8))->getStringPtr(), 2, &lbl_805433C4);
                        snprintf(((J2DTextBox*)*(char**)(q + 0x118))->getStringPtr(), 2, &lbl_805433C4);
                    }
                    shown = 1;
                }
            } else {
                *(u8*)(*(char**)(q + 0xd8) + 0xb0) = 0;
                *(u8*)(*(char**)(q + 0x128) + 0xb0) = 0;
            }
            d = a % 10;
            snprintf(((J2DTextBox*)*(char**)(q + 0xe8))->getStringPtr(), 2, &lbl_805433C0, d);
            snprintf(((J2DTextBox*)*(char**)(q + 0x138))->getStringPtr(), 2, &lbl_805433C0, d);
            if (!shown && neg) {
                *(u8*)(*(char**)(q + 0xd8) + 0xb0) = 1;
                *(u8*)(*(char**)(q + 0x128) + 0xb0) = 1;
                snprintf(((J2DTextBox*)*(char**)(q + 0xd8))->getStringPtr(), 2, &lbl_805433C4);
                snprintf(((J2DTextBox*)*(char**)(q + 0x128))->getStringPtr(), 2, &lbl_805433C4);
            }
            q += 4;
        }
    }
    ((J2DScreen**)(p + 4))[*(s32*)(p + 0x450)]->draw(lbl_805433C8, lbl_805433C8, *(const J2DGrafContext**)((char*)gGraphicsMgr + 0x10));
    {
        f32 box[4];
        box[0] = lbl_805433C8;
        box[1] = lbl_805433C8;
        box[2] = lbl_805433CC;
        box[3] = lbl_805433D0;
        fn_8013B414(gGraphicsMgr, box, 1);
    }
    pos = p;
    q = p;
    for (j = 0; j < *(s32*)(p + 0x454); j++) {
        DrawRec rec;
        rec.ids[7] = (u8)(j + 12);
        rec.b26 = 1;
        if (*(u8*)(p + 0x4c0) >= 3) {
            rec.b1d = 0xff;
            rec.b1c = 0xff;
        }
        d = *(s32*)(pos + 0x3c0);
        res = ((SprMgr_803A8F5C*)*(void**)((char*)gGameContext + GAME_UI_ARCHIVE))->v18(0x534f4220, lbl_8047641C);
        Map_DrawSpriteFrame(*(void**)((char*)gGraphicsMgr + 0x20), q + 0x2f0, res, d, &rec, 1.0f, 1.0f);
        if (*(u8*)(p + 0x4db) & ((1 << j) & 0xff)) {
            DrawRec rec2;
            if (*(u8*)(p + 0x4db) & ((1 << (j + 4)) & 0xff)) {
                ((u8*)&rec2.w10)[3] = *(u8*)(p + 0x4dd);
            } else {
                ((u8*)&rec2.w10)[3] = *(u8*)(p + 0x4dc);
            }
            rec2.ids[7] = 7;
            rec2.b26 = 1;
            if (*(u8*)(p + 0x4c0) >= 3) {
                rec2.b1d = 0xff;
                rec2.b1c = 0xff;
            }
            d = *(s32*)(pos + 0x3c0);
            res = ((SprMgr_803A8F5C*)*(void**)((char*)gGameContext + GAME_UI_ARCHIVE))->v18(0x534f4220, lbl_8047641C);
            Map_DrawSpriteFrame(*(void**)((char*)gGraphicsMgr + 0x20), q + 0x2f0, res, d, &rec2, 1.0f, 1.0f);
        }
        pos += 4;
        q += 12;
    }
    Graphics_SetOrthoPort(gGraphicsMgr);
    ((J2DScreen**)(p + 0x10))[*(s32*)(p + 0x450)]->draw(lbl_805433C8, lbl_805433C8, *(const J2DGrafContext**)((char*)gGraphicsMgr + 0x10));
    ((J2DScreen*)*(void**)(p + 0x20))->draw(lbl_805433C8, lbl_805433C8, *(const J2DGrafContext**)((char*)gGraphicsMgr + 0x10));
    if (*(u8*)(p + 0x4c0) == 3 || *(u8*)(p + 0x4c0) == 4) {
        *((u8*)gGraphicsMgr + 0x20) = 1;
        *((u8*)gGraphicsMgr + 0x21) = 4;
    }
    (*(VPane_803A8F5C**)(p + 0x170))->setAlpha(*(u8*)(p + 0x4c2));
    (*(VPane_803A8F5C**)(p + 0x170))->drawRect(0, 0, 0, lbl_805433C8, lbl_805433C8, lbl_805433D8, lbl_805433DC);
}

extern "C" void fn_803A97A0(void* this_) {
    char* p = (char*)this_;
    Graphics_SetOrthoPort(gGraphicsMgr);
    if (*(u8*)(p + 0x4c0) >= 2) {
        (*(VObj_803A8DFC**)(p + 0x16c))->setAlpha(0xff - *(u8*)(p + 0x4c2));
    } else {
        (*(VObj_803A8DFC**)(p + 0x16c))->setAlpha(0);
    }
    (*(J2DScreen**)(p + 0x1c))->draw(lbl_805433C8, lbl_805433C8, *(const J2DGrafContext**)((char*)gGraphicsMgr + 0x10));
}

extern u8 gGameSharedState[];
extern const f32 lbl_80543404;
extern const f32 lbl_80543408;
extern const f32 lbl_8054342C;
extern const f32 lbl_80543428;
extern const f32 lbl_80543430;
extern const f64 lbl_805433E0;
extern const f64 lbl_805433B8;
extern "C" s32 Talk_TryFinish(s32 i);
extern "C" void PlayMenuSound(void* a, s32 b, s32 c);
extern u8 lbl_80476270[];
extern void* gSoundMgr;
extern void* lbl_8053AD68;
extern "C" void fn_80128C58(u8 a);
extern "C" void fn_8013A884(void* color);
struct Menu_Intro;
extern "C" void Menu_AnimateIntroPanes(Menu_Intro* ip);
extern "C" void Menu_UpdateFirstBarInput(Menu_Intro* p);
extern "C" void Menu_UpdateSecondBarInput(Menu_Intro* p);

struct AnmFrame {
    u8 pad0[6];
    s16 maxFrame;
    f32 frame;
};

struct EffHandle {
    u8 pad0[0x24];
    s32 m24;
    u8 pad28[0xf4 - 0x28];
    u32 flags;
};

struct Menu_Main {
    u8 pad0[4];
    J2DScreen* screens[8];      // 0x04
    AnmFrame* anms[8];          // 0x24
    u8 pad44[0x1b8 - 0x44];
    EffHandle* handles[4];      // 0x1b8
    EffHandle* emitters[30];
    u8 pad240[4];
    FVec3 position;
    FVec3 positions[10];
    s32 countdown[10];           // 0x2c8
    u8 pad2f0[0x440 - 0x2f0];
    s32 timer;                  // 0x440
    u8 pad444[0x44c - 0x444];
    s32 frame;                  // 0x44c
    s32 cur;                    // 0x450
    u8 pad454[0x4c0 - 0x454];
    u8 mode;                    // 0x4c0
    u8 m4c1;
    u8 alpha;                   // 0x4c2
};

struct Menu_Intro {
    u8 pad0[0x10];
    J2DScreen* screens[4];      // 0x10
    u8 pad20[0x70 - 0x20];
    J2DPane* pane70;            // 0x70
    u8 pad74[0xa4 - 0x74];
    J2DPane* paneA4;            // 0xa4
    u8 padA8[0x158 - 0xa8];
    J2DPane* bars[4];           // 0x158
    J2DPane* barRoot;           // 0x168
    u8 pad16C[0x174 - 0x16c];
    MsgSinkObj2* sinks[4];      // 0x174
    MsgSinkObj2* sink184;       // 0x184
    EffHandle* eff188[4];       // 0x188
    EffHandle* eff198[4];       // 0x198
    u8 pad1A8[0x1b8 - 0x1a8];
    EffHandle* handles[4];      // 0x1b8
    JPABaseEmitter* emitters[30]; // 0x1c8
    u8 pad240[4];
    FVec3 position;             // 0x244
    FVec3 positions[10];        // 0x250
    s32 countdown[10];          // 0x2c8
    FVec3 barPos[4];            // 0x2f0
    s32 m320[4];                // 0x320
    u8 pad330[0x340 - 0x330];
    s32 m340[4];                // 0x340
    s32 m350[4];                // 0x350
    s32 m360[4];                // 0x360
    s32 m370[4];                // 0x370
    s32 m380[4];                // 0x380
    u8 pad390[0x3a0 - 0x390];
    s32 m3a0[4];                // 0x3a0
    s32 m3b0[4];                // 0x3b0
    s32 m3c0[4];                // 0x3c0
    s32 m3d0[4];                // 0x3d0
    s32 total[4];               // 0x3e0
    f32 y3f0;                   // 0x3f0
    f32 y3f4;                   // 0x3f4
    u8 pad3F8[0x40c - 0x3f8];
    f32 y40c;                   // 0x40c
    u8 pad410[0x41c - 0x410];
    f32 y41c;                   // 0x41c
    f32 y420;                   // 0x420
    f32 y424;                   // 0x424
    u8 pad428[0x434 - 0x428];
    s32 m434;                   // 0x434
    s32 m438;                   // 0x438
    u8 pad43C[0x440 - 0x43c];
    s32 timer;                  // 0x440
    s32 m444;                   // 0x444
    u8 pad448[0x450 - 0x448];
    s32 cur;                    // 0x450
    s32 count;                  // 0x454
    u8 pad458[0x460 - 0x458];
    s16 m460[4];                // 0x460
    u8 pad468[0x4ac - 0x468];
    u8 order[4];                // 0x4ac
    u8 pad4B0[0x4b8 - 0x4b0];
    u8 selected[4];             // 0x4b8
    u8 ready[4];                // 0x4bc
    u8 mode;                    // 0x4c0
    u8 m4c1;
    u8 m4c2;
    u8 pad4c3[0x4c8 - 0x4c3];
    u8 m4c8;
    u8 alphaTitle[13];          // 0x4c9
    u8 alpha3[3];               // 0x4d6
    u8 alpha[2];                // 0x4d9
    u8 m4db;
    u8 m4dc;
    u8 m4dd;
};

extern "C" void Menu_UpdateMain(Menu_Main* menu) {
    // Advance the menu fades and input states while looping the active screen animation.
    switch (menu->mode) {
    case 0:
        menu->timer--;
        if (menu->timer == 0) {
            menu->mode = 1;
        }
        break;
    case 1:
        menu->alpha += 2;
        if (menu->alpha >= 0xfe) {
            menu->alpha = 0xff;
            menu->mode = 2;
            menu->m4c1 = 1;
            *(u8*)(*(u8**)((u8*)gGraphicsMgr + 0x20) + 0x235c) = 0;
            *(u8*)(*(u8**)((u8*)gGraphicsMgr + 0x20) + 0x235d) = 0;
            *(u8*)(*(u8**)((u8*)gGraphicsMgr + 0x20) + 0x235e) = 0;
            *(u8*)(*(u8**)((u8*)gGraphicsMgr + 0x20) + 0x235f) = 0;
            fn_80128C58(0xff);
            u32 transparentWhite = 0xffffff00;
            fn_8013A884(&transparentWhite);
        }
        break;
    case 2:
        Menu_AnimateIntroPanes((Menu_Intro*)menu);
        break;
    case 3:
        Menu_UpdateFirstBarInput((Menu_Intro*)menu);
        break;
    case 4:
        Menu_UpdateSecondBarInput((Menu_Intro*)menu);
        break;
    case 6:
        if (menu->alpha >= 0xf5) {
            menu->alpha = 0xff;
            if (gGameSharedState[SHARED_FLAG_OFFSET(0x24d)] == 1) {
                menu->mode = 5;
                for (s32 slot = 0; slot < 4; slot++) {
                    EffHandle* emitter = menu->handles[slot];
                    if (emitter != 0) {
                        emitter->flags |= JPAEMIT_StopEmitting;
                        emitter->m24 = 1;
                        menu->handles[slot] = 0;
                    }
                }
            } else {
                menu->mode = 9;
            }
        } else {
            menu->alpha += 10;
        }
        break;
    case 5:
        if (menu->alpha <= 10) {
            menu->alpha = 0;
            *(u8*)((u8*)lbl_8053AD68 + 0x1d) = 1;
        } else {
            menu->alpha -= 10;
        }
        break;
    }
    menu->frame++;
    if (menu->frame >= menu->anms[menu->cur]->maxFrame) {
        menu->frame = 0;
    }
    menu->anms[menu->cur]->frame = menu->frame;
    menu->screens[menu->cur]->animation();
}

static inline void IntroUpdateBars(Menu_Intro* p) {
    f32 width;
    for (s32 i = 0; i < p->count; i++) {
        p->total[i] = p->m320[i] + p->m340[i] + p->m350[i] + p->m360[i] + p->m370[i] - p->m380[i] + p->m3a0[i] + p->m3b0[i];
        if (p->total[i] < -5000) p->total[i] = -5000;
        f32 dy;
        if (p->total[i] < -500) {
            f32 ratio = -75000.0f / (f32)p->m434;
            f32 height = (f32)*(s16*)(gMenuSettings + 0x2b0);
            dy = ratio * height / 3000.0f;
        } else if (p->total[i] > 3000) {
            f32 ratio = 450000.0f / (f32)p->m434;
            f32 height = (f32)*(s16*)(gMenuSettings + 0x2b0);
            dy = ratio * height / 3000.0f;
        } else {
            dy = (f32)*(s16*)(gMenuSettings + 0x2b0) * (150.0f * (f32)p->total[i] / (f32)p->m434) / 3000.0f;
        }
        f32 x = p->bars[i]->getBounds()->i.x;
        p->bars[i]->move(x, p->y3f0 - dy);
        if (p->total[i] > 9999) p->total[i] = 9999;
        width = p->bars[i]->mBounds.f.x - p->bars[i]->mBounds.i.x;
        p->barPos[i].x = 256.0f * (p->barRoot->getBounds()->i.x + p->bars[i]->getBounds()->i.x + width / 2.0f) / (f32)(s32)JUTVideo::getManager()->getFbWidth();
        p->barPos[i].y = 192.0f * (p->barRoot->getBounds()->i.y + p->bars[i]->getBounds()->f.y - 526.0f - 18.0f) / (f32)(s32)JUTVideo::getManager()->getEfbHeight();
        p->barPos[i].z = 0.0f;
    }
}

extern "C" void Menu_UpdateSecondBarInput(Menu_Intro* p) {
    if (p->m4c8 != 0xff) {
        s32 n = 0;
        p->m444--;
        if (p->m444 == 0) {
            for (s32 i = 0; i < p->count; i++) {
                if (i == p->order[n]) {
                    if (p->handles[i] == 0) {
                        J2DPane* pane = p->bars[i];
                        FVec3 pos((pane->mBounds.f.x - pane->mBounds.i.x) / 2.0f + pane->mGlobalBounds.i.x, 0.0f, 0.0f);
                        p->handles[i] = (EffHandle*)SpawnParticleEffect(0, &pos, 0x241, 0, 0, 0, 0, 1, 1.0f);
                    }
                    if (p->m4c8 > n) {
                        n++;
                    }
                }
            }
            p->m444 = 240;
        }
    }
    for (s32 i = 0; i < p->count; i++) {
        if (p->m3d0[i] != 0) {
            p->m3d0[i]++;
            if (p->m3d0[i] < 8) {
                p->m3c0[i] = 0xc4;
            } else if (p->m3d0[i] < 16) {
                p->m3c0[i] = 0xc3;
            } else if (p->m3d0[i] < 24) {
                p->m3c0[i] = 0xc4;
            } else {
                p->m3c0[i] = 0xc3;
                p->m3d0[i] = 0;
            }
        } else if (p->m3c0[i] == 0xc3) {
            if (Pad_GetTriggeredButtons(gPadState, PlayerIndexToPadChannel(i), 0x100)) {
                p->m3d0[i]++;
                p->m3c0[i] = 0xc4;
                u32 msg = 0x20032;
                p->sinks[p->order[i]]->send(&msg);
            }
        }
    }
    IntroUpdateBars(p);
    fn_803B2FB0((Menu_803B2FB0*)p);
    if (p->m4c8 != 0xff) {
        fn_803B236C(p);
        for (s32 i = 0; i < 10; i++) {
            if (p->countdown[i] >= 0) {
                p->countdown[i]--;
                if (p->countdown[i] <= -1) {
                    p->position.x = p->positions[i].x;
                    p->position.y = p->positions[i].y;
                    p->position.z = p->positions[i].z;
                    p->countdown[i] = -1;
                    u32 msg = 0x3002a;
                    p->sink184->send(&msg);
                    break;
                }
            }
        }
    }
    if (Pad_IsTriggered(gPadState, 0x1100, -1)) {
        u8* game = gSaveSlots;
        u8* entry = game + *(s32*)(game + 0x10) * 0xc8;
        *(s32*)(entry + 0x30) = p->m320[0] + p->m320[1] + p->m320[2] + p->m320[3] + *(s32*)(entry + 0x30);
        entry = game + *(s32*)(game + 0x10) * 0xc8;
        if (*(s32*)(entry + 0x30) > 99999) {
            *(s32*)(entry + 0x30) = 99999;
        }
        entry = gSaveSlots + *(s32*)(gSaveSlots + 0x10) * 0xc8;
        if (*(s32*)(entry + 0x30) < -99999) {
            *(s32*)(entry + 0x30) = -99999;
        }
        p->mode = 6;
        PlayMenuSound(gSoundMgr, 0xb, -1);
        for (s32 i = 0; i < 30; i++) {
            if (p->emitters[i] != 0) {
                JPAEmitterManager* mgr = *(JPAEmitterManager**)((u8*)GetParticleSystem() + 0xc);
                mgr->forceDeleteEmitter(p->emitters[i]);
                p->emitters[i] = 0;
            }
        }
    } else {
        for (s32 i = 0; i < 30; i++) {
            JPABaseEmitter* e = p->emitters[i];
            if (e != 0 && e->isEnableDeleteEmitter()) {
                JPAEmitterManager* mgr = *(JPAEmitterManager**)((u8*)GetParticleSystem() + 0xc);
                mgr->forceDeleteEmitter(p->emitters[i]);
                p->emitters[i] = 0;
            }
        }
    }
}

extern const u64 lbl_80476310[][2];
extern "C" void* fn_80403104(u32,const char*);
// Results screen. m4c1: state (index of the per-frame handler); m4c3/m4c5: player
// animation step and its frame count, m4c4/m4c6: the same for the winner animation
// (sWinnerTimes = lbl_804AF8CC); ids[0..m4c8]: the winning players, m4c8 0xff: none.
struct Menu_Join {
    u8 pad0[0x174];
    MsgSinkObj2* sinks[4];      // 0x174
    u8 pad184[0x244 - 0x184];
    FVec3 pos;                  // 0x244
    u8 pad250[0x2f0 - 0x250];
    FVec3 icons[4];             // 0x2f0
    s32 a320[4];                // 0x320
    s32 a330[4];
    s32 a340[4];
    s32 a350[4];
    s32 a360[4];
    s32 a370[4];
    s32 a380[4];
    s32 a390[4];
    s32 a3a0[4];
    s32 a3b0[4];
    s32 state[4];               // 0x3c0
    u8 pad3d0[0x440 - 0x3d0];
    s32 timer;                  // 0x440
    u8 pad444[0x454 - 0x444];
    s32 count;                  // 0x454
    u8 pad458[0x4ac - 0x458];
    u8 ids[4];                  // 0x4ac
    u8 pad4b0[0x4c1 - 0x4b0];
    u8 m4c1;
    u8 m4c2;
    u8 m4c3;
    u8 m4c4;
    u8 m4c5;
    u8 m4c6;
    u8 m4c7;
    u8 m4c8;
};

// Left edge of a pane.
static inline f32 GetPaneX(void* pane) { return getBounds__7J2DPaneFv(pane)[0]; }

// Starts one of the menu's effects at a position on the screen.
static inline void* SpawnMenuEffect(const FVec3& pos, u32 kind, u32 group) {
    return SpawnParticleEffect(0, (FVec3*)&pos, kind, group, 0, 0, 0, 1, 1.0f);
}

extern "C" void fn_803AB494(char* p) {
    s32 step = *(u8*)(p + 0x4c3);
    s32 k = 0;
    if (sPlayerTimes[step] != -1) {
        if (*(u8*)(p + 0x4c5) >= sPlayerTimes[step]) {
            *(u8*)(p + 0x4c3) = step + 1;
        }
        *(u8*)(p + 0x4c5) = *(u8*)(p + 0x4c5) + 1;
    }
    step = *(u8*)(p + 0x4c4);
    if (sWinnerTimes[step] != -1) {
        if (*(u8*)(p + 0x4c6) >= sWinnerTimes[step]) {
            *(u8*)(p + 0x4c4) = step + 1;
        }
        *(u8*)(p + 0x4c6) = *(u8*)(p + 0x4c6) + 1;
    }
    for (s32 i = 0; i < *(s32*)(p + 0x454); i++) {
        if (*(u8*)(p + 0x4c8) != 0xff) {
            if (i == *(u8*)(p + 0x4ac + k)) {
                s32 v = sWinnerFrames[*(u8*)(p + 0x4c4)];
                if (v == -1) {
                    *(s32*)(p + 0x3c0 + i * 4) = 0x3e;
                } else {
                    *(s32*)(p + 0x3c0 + i * 4) = v + 0xdb;
                }
                if (*(u8*)(p + 0x4c8) > k) {
                    k++;
                }
            } else {
                *(s32*)(p + 0x3c0 + i * 4) = sPlayerFrames[*(u8*)(p + 0x4c3)] + 0xbd;
            }
        } else {
            *(s32*)(p + 0x3c0 + i * 4) = sPlayerFrames[*(u8*)(p + 0x4c3)] + 0xbd;
        }
    }
    if (sPlayerTimes[*(u8*)(p + 0x4c3)] == -1 && sWinnerTimes[*(u8*)(p + 0x4c4)] == -1) {
        if (*(u8*)(p + 0x4c8) != 0xff) {
            s32 rank[4];
            s32 tot[4];
            s32 done[4];
            s32 mx;
            s32 n;
            s32 winner;
            s32 r = 0;
            for (s32 i = 0; i < *(s32*)(p + 0x454); i++) {
                rank[i] = 0;
                done[i] = 0;
                tot[i] = *(s32*)(p+0x320+i*4) + *(s32*)(p+0x340+i*4) + *(s32*)(p+0x350+i*4) + *(s32*)(p+0x360+i*4) + *(s32*)(p+0x370+i*4) - *(s32*)(p+0x380+i*4) + *(s32*)(p+0x3a0+i*4) + *(s32*)(p+0x3b0+i*4);
                if (tot[i] < -5000) {
                    tot[i] = -5000;
                }
            }
            do {
                mx = -5001;
                for (s32 i = 0; i < *(s32*)(p + 0x454); i++) {
                    if (done[i] == 0 && mx < tot[i]) {
                        mx = tot[i];
                    }
                }
                n = 0;
                for (s32 i = 0; i < *(s32*)(p + 0x454); i++) {
                    if (done[i] == 0 && tot[i] == mx) {
                        rank[i] = r;
                        n++;
                        done[i] = 1;
                    }
                }
                r += n;
            } while (r < *(s32*)(p + 0x454));

            for (s32 i = 0; i < *(s32*)(p + 0x454); i++) {
                if (rank[i] == 0) {
                    (*(J2DPane**)(p + 0x50 + i * 4))->show();
                } else {
                    (*(J2DPane**)(p + 0x60 + i * 4))->show();
                }
                (*(J2DPane**)(p + 0x30 + i * 4))->show();
                f32 y = (f32)*(s16*)(gMenuSettings + 0x2ae) + (365.0f + (*(J2DPane**)(p + 0x158 + i * 4))->getBounds()->i.y);
                if (rank[i] != 0) {
                    y += 15.0f;
                }
                (*(J2DPane**)(p + 0x30 + i * 4))->move(GetPaneX(*(void**)(p + 0x30 + i * 4)), y);
                (*(J2DScreen**)(p + 0x10 + *(s32*)(p + 0x450) * 4))->search(lbl_80476310[i][0])->move(
                    (f32)(f64)(*(J2DScreen**)(p + 0x10 + *(s32*)(p + 0x450) * 4))->search(lbl_80476310[i][0])->getBounds()->i.x,
                    y + *(f32*)(p + 0x42c));
                (*(J2DScreen**)(p + 0x10 + *(s32*)(p + 0x450) * 4))->search(lbl_80476310[i][1])->move(
                    (f32)(f64)(*(J2DScreen**)(p + 0x10 + *(s32*)(p + 0x450) * 4))->search(lbl_80476310[i][1])->getBounds()->i.x,
                    y + *(f32*)(p + 0x430));
                ResTIMG* image = (ResTIMG*)fn_80403104('TIMG', sRankTextures[rank[i]]);
                (*(J2DPicture**)(p + 0x30 + i * 4))->changeTexture(image, 0);
                (*(J2DPicture**)(p + 0x40 + i * 4))->changeTexture(image, 0);
                (*(J2DPicture**)(p + 0x40 + i * 4))->setCornerColor(*(J2DPicture::TCornerColor*)(p + 0x46c + rank[i] * 16));
            }
            winner = 0;
            for (s32 i = 0; i < *(s32*)(p + 0x454); i++) {
                if (i == *(u8*)(p + 0x4ac + winner)) {
                    SpawnMenuEffect(FVec3(7.0f+*(f32*)(p+0x2f0+i*12),*(f32*)(p+0x2f4+i*12)-27.0f,*(f32*)(p+0x2f8+i*12)), 0xcb, 1);
                    SpawnMenuEffect(FVec3(7.0f+*(f32*)(p+0x2f0+i*12),*(f32*)(p+0x2f4+i*12)-27.0f,*(f32*)(p+0x2f8+i*12)), 0xcc, 1);
                    if (!*(void**)(p + 0x1b8 + i * 4)) {
                        J2DPane* pane = *(J2DPane**)(p + 0x158 + i * 4);
                        *(void**)(p + 0x1b8 + i * 4) = SpawnMenuEffect(
                            FVec3(pane->mGlobalBounds.i.x+pane->mBounds.getWidth() / 2,0.0f,0.0f), 0x241, 0);
                    }
                    if (*(u8*)(p + 0x4c8) > winner) {
                        winner++;
                    }
                }
            }
            *(s32*)(p + 0x444) = 240;
        }
        {
            s32 mode = *(s32*)(gGameSharedState + SHARED_STAGE);
            s32 stage = *(s32*)(gGameSharedState + SHARED_STAGE_PART);
            mode = mode < 8 ? mode : 0;
            stage = stage < 4 ? stage : 0;
            if (mode >= 0 && mode <= 7 && stage >= 0 && stage <= 3) {
                u8* entry = gSaveSlots + *(s32*)(gSaveSlots + 0x10) * 200;
                *(u32*)(entry + 0x28) |= 1 << (mode * 4 + stage);
            }
        }
        *(u8*)(p + 0x4c0) = 4;
        *(u8*)(p + 0x4c1) = 0x22;
        *(s32*)(p + 0x440) = 60;
        if (*(u8*)(p + 0x4c8) != 255) {
            for (s32 j = 0; j < *(u8*)(p + 0x4c8) + 1; j++) {
                u32 message = 0x10008;
                (*(MsgSinkObj2**)(p + 0x174 + *(u8*)(p + 0x4ac + j) * 4))->send(&message);
            }
        }
    }
}

// ---- from src/Game/CountdownBlink_803AF604.cpp ----
extern "C" void PlayMenuSound(void* p1, s32 p2, s32 p3);
extern "C" void fn_803B35F8(void* this_, u32 flag);

extern void* gSoundMgr;

extern void* gPadState;
extern "C" u32 Pad_IsTriggered(void* p, s32 a, s32 b);


extern s32 lbl_804AF888[];
extern s32 lbl_804AF8CC[];
extern "C" void* SpawnParticleEffect(u32 id, FVec3* pos, u32 kind, u32 a, u32 b, u32 c, u32 d, u32 e, f32 scale);

static inline BOOL updateJoin(Menu_Join* p) {
    for (s32 i = 0; i < p->m4c8 + 1; i++) {
        s32 v = lbl_804AF888[p->m4c4];
        if (v == -1) {
            p->state[i] = 0x3e;
        } else {
            p->state[p->ids[i]] = v + 0xdb;
        }
    }
    if (lbl_804AF8CC[p->m4c4] == -1) {
        for (s32 k = 0; k < p->m4c8 + 1; k++) {
            FVec3 a(7.0f + p->icons[p->ids[k]].x, p->icons[p->ids[k]].y - 27.0f, p->icons[p->ids[k]].z);
            SpawnParticleEffect(0, &a, 0xcb, 1, 0, 0, 0, 1, 1.0f);
            FVec3 b(7.0f + p->icons[p->ids[k]].x, p->icons[p->ids[k]].y - 27.0f, p->icons[p->ids[k]].z);
            SpawnParticleEffect(0, &b, 0xcc, 1, 0, 0, 0, 1, 1.0f);
            p->pos = p->icons[p->ids[k]];
            u32 msg = 0x2000e;
            p->sinks[p->ids[k]]->send(&msg);
        }
        return TRUE;
    }
    return FALSE;
}

// Advance the results animation, then collect every player tied for the highest positive score.
extern "C" void fn_803AC154(Menu_Join* menu) {
    enum { NO_WINNER = 0xff, RESULTS_DELAY_FRAMES = 150 };

    BOOL animationFinished = FALSE;
    if (menu->m4c8 != NO_WINNER) {
        s32 frameLimit = lbl_804AF8CC[menu->m4c4];
        if (frameLimit != -1) {
            if (menu->m4c6 >= frameLimit) {
                menu->m4c4++;
            }
            menu->m4c6++;
        }
        if (updateJoin(menu)) {
            animationFinished = TRUE;
        }
    }
    if (menu->m4c8 == NO_WINNER || animationFinished) {
        s32 highestScore = 0;
        s32 totalScores[4];
        s32 score;
        menu->m4c8 = NO_WINNER;
        for (s32 player = 0; player < menu->count; player++) {
            totalScores[player] = menu->a320[player] + menu->a340[player] + menu->a350[player] + menu->a360[player] + menu->a370[player] - menu->a380[player] + menu->a3a0[player] + menu->a3b0[player];
        }
        for (s32 candidate = 0; candidate < menu->count; candidate++) {
            score = totalScores[candidate];
            if (highestScore < score) {
                menu->m4c8 = 0;
                highestScore = score;
                menu->ids[menu->m4c8] = candidate;
            } else if (highestScore > 0 && highestScore == score) {
                menu->m4c8++;
                menu->ids[menu->m4c8] = candidate;
            }
        }
        menu->timer = RESULTS_DELAY_FRAMES;
        menu->m4c1 = 0x1f;
    }
}

struct Menu_Slide {
    u8 pad0[0x70];
    J2DPane* panes[0xd];        // 0x70
    u8 padA4[0x320 - 0xa4];
    s32 disp[4];                // 0x320
    u8 pad330[0x3c0 - 0x330];
    s32 state[4];               // 0x3c0
    u8 pad3d0[0x3f4 - 0x3d0];
    f32 ys[10];                 // 0x3f4
    u8 pad41c[0x440 - 0x41c];
    s32 timer;                  // 0x440
    u8 pad444[0x450 - 0x444];
    s32 cur;                    // 0x450
    s32 count;                  // 0x454
    u8 pad458[0x4ac - 0x458];
    u8 ids[4];                  // 0x4ac
    u8 pad4b0[0x4c1 - 0x4b0];
    u8 m4c1;
    u8 m4c2;
    u8 m4c3;
    u8 m4c4;
    u8 m4c5;
    u8 m4c6;
    u8 m4c7;
    u8 m4c8;
};

#define PANE(off) (p->panes[((off) - 0x70) / 4])
#define PY(off) (p->ys[((off) - 0x3f4) / 4])
#define MOVE_TO(off, yoff, extra) { f32 x = PANE(off)->getBounds()->i.x; PANE(off)->move(x, PY(yoff) extra); }

struct GameResult {
    u8 pad0[SHARED_STAGE];
    s32 mode;                   // 0x118
    s32 sub;                    // 0x11c
    u8 pad120[0x130 - 0x120];
    s32 wins[4];                // 0x130
    u8 pad140[0x1fc - 0x140];
    u8 winner[8][3];            // 0x1fc
    u8 pad214[SHARED_FLAG_OFFSET(0x243) - SHARED_STATE_OFFSET(0x214)];
    u8 winMask;                 // 0x243

    void setWinner(s32 m, s32 k, u8 v) {
        if (m >= 0 && m < 8 && k >= 0 && k < 3) {
            winner[m][k] = v;
        }
    }
};

static inline void GameResult_setWinner(s32 m, s32 k, u8 v) {
    if (m >= 0 && m < 8 && k >= 0 && k < 3) {
        GameResult* g = (GameResult*)gGameSharedState;
        g->winner[m][k] = v;
    }
}

extern const char* lbl_804AF980[];
extern "C" void* fn_80403104(u32 type, const char* name);

extern "C" void fn_803ABCEC(Menu_Slide* p) {
    /* Slide in the winner or tie banner, then record the result when the timer expires. */
    p->timer--;
    s32 framesLeft = p->timer;
    if (framesLeft == 0) {
        p->timer = 0x96;
        p->m4c3 = 0;
        p->m4c4 = 0;
        p->m4c5 = 0;
        p->m4c6 = 0;
        s32 winnerIndex = 0;
        for (s32 i = 0; i < p->count; i++) {
            if (p->m4c8 != 0xff) {
                if (i == p->ids[winnerIndex]) {
                    p->state[i] = 0x3e;
                    if (p->m4c8 > winnerIndex) {
                        winnerIndex++;
                    }
                } else {
                    p->state[i] = 0xbd;
                }
            } else {
                p->state[i] = 0xbd;
            }
        }
        GameResult* result = (GameResult*)gGameSharedState;
        s32 mode = result->mode;
        s32 subMode = result->sub;
        s32 winnerRecordIndex = subMode;
        switch (mode) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            if (subMode == 3) {
                winnerRecordIndex = 2;
            }
            break;
        case 7:
            if (subMode == 2) {
                winnerRecordIndex = 1;
            }
            if (winnerRecordIndex == 3) {
                winnerRecordIndex = 2;
            }
            break;
        }
        if (p->m4c8 == 0) {
            GameResult* winnerResult = (GameResult*)gGameSharedState;
            winnerResult->wins[p->ids[0]]++;
            winnerResult->winMask = 0;
            winnerResult->winMask = 1 << p->ids[0];
            winnerResult->setWinner(result->mode, winnerRecordIndex, p->ids[0]);
            if (p->m4c8 != 0xff) {
                PlayMenuSound(gSoundMgr, 0x11, -1);
            }
        } else {
            GameResult_setWinner(mode, subMode, 0xff);
            PlayMenuSound(gSoundMgr, 0x2b, -1);
        }
        PlayMenuSound(gSoundMgr, 0x2c, -1);
        p->m4c1 = 0x21;
    } else if (framesLeft >= 0x8a) {
        f32 slideOffset = -150.0f * ((f32)(12 - (framesLeft - 0x8a)) / 12.0f);
        MOVE_TO(0x70, 0x3f4, + slideOffset);
        if (p->timer == 0x8a) {
            PANE(0x70)->hide();
            if (p->m4c8 == 0) {
                ResTIMG* portrait = (ResTIMG*)fn_80403104('TIMG', lbl_804AF980[p->ids[0]]);
                ((J2DPicture*)PANE(0x7c))->changeTexture(portrait, 0);
                ((J2DPicture*)PANE(0x80))->changeTexture(portrait, 0);
                PANE(0x78)->show();
                MOVE_TO(0x78, 0x414, + slideOffset);
                PANE(0x7c)->show();
                PANE(0x80)->show();
            } else {
                PANE(0x74)->show();
                MOVE_TO(0x74, 0x418, + slideOffset);
            }
        }
    } else if (framesLeft >= 0x80) {
        f32 slideOffset = -150.0f * ((f32)(framesLeft - 0x80) / 12.0f);
        if (p->m4c8 == 0) {
            MOVE_TO(0x78, 0x414, + slideOffset);
        } else {
            MOVE_TO(0x74, 0x418, + slideOffset);
        }
        if (p->timer == 0x80) {
            MOVE_TO(0x70, 0x3f4, );
        }
    }
}

// The results screen as its score count-up sees it.
struct Menu_Score {
    u8 pad0[0x158];
    J2DPane* rects[4];          // 0x158: score panes
    u8 pad168[0x1a8 - 0x168];
    EffHandle* effs[4];         // 0x1a8: sparkle while a score counts up
    u8 pad1b8[0x320 - 0x1b8];
    s32 disp[4];                // 0x320: score shown, steps toward the real one
    u8 pad330[0x3c0 - 0x330];
    s32 state[4];               // 0x3c0: per-player animation state
    u8 pad3d0[0x438 - 0x3d0];
    s32 doneCount;              // 0x438: scores settled as of last frame
    u8 pad43c[0x454 - 0x43c];
    s32 count;                  // 0x454: players
    u8 pad458[0x4ac - 0x458];
    u8 ids[4];                  // 0x4ac: winning players
    u8 pad4b0[0x4c1 - 0x4b0];
    u8 m4c1;                    // state (index of the per-frame handler)
    u8 pad4c2[0x4c8 - 0x4c2];
    u8 m4c8;                    // index of the last winner in ids, 0xff: none
};

struct GameInfo {
    u8 pad0[SHARED_STATE_OFFSET(0x150)];
    s32 score[4];               // 0x150
    s32 m160[4];                // 0x160
    u8 pad170[0x190 - 0x170];
    s32 m190[4];                // 0x190
};

// One frame of the results screen's score count: each shown score steps by 2 toward the
// player's real score (with a sparkle while it rises). When all have settled, picks the
// players with the top score as winners, starts their animation and plays the fanfare.
extern "C" void ResultsMenu_CountUpScores(Menu_Score* menu) {
    s32 settled = 0;
    s32 bestScore = -999999;
    s32 winner = 0;
    s32 i;
    for (i = 0; i < menu->count; i++) {
        if (menu->disp[i] < ((GameInfo*)gGameSharedState)->score[i]) {
            if (menu->effs[i] == 0) {
                FVec3 effectPos(menu->rects[i]->mGlobalBounds.i.x + menu->rects[i]->mBounds.getWidth() / 2, 0.0f, 0.0f);
                menu->effs[i] = (EffHandle*)SpawnParticleEffect(0, &effectPos, 0x3dd, 0, 0, 0, 0, 1, 1.0f);
            }
            menu->disp[i] += 2;
            if (menu->disp[i] >= ((GameInfo*)gGameSharedState)->score[i]) {
                EffHandle* effect = menu->effs[i];
                if (effect != 0) {
                    effect->flags |= 1;
                    effect->m24 = 1;
                    menu->effs[i] = 0;
                }
                menu->disp[i] = ((GameInfo*)gGameSharedState)->score[i];
                settled++;
            }
        } else if (menu->disp[i] > ((GameInfo*)gGameSharedState)->score[i]) {
            menu->disp[i] -= 2;
            if (menu->disp[i] <= ((GameInfo*)gGameSharedState)->score[i]) {
                menu->disp[i] = ((GameInfo*)gGameSharedState)->score[i];
                settled++;
            }
        } else {
            settled++;
        }
    }
    if (settled >= menu->count) {
        for (s32 player = 0; player < menu->count; player++) {
            s32 score = ((GameInfo*)gGameSharedState)->score[player];
            if (bestScore < score) {
                menu->m4c8 = 0;
                bestScore = score;
                menu->ids[menu->m4c8] = player;
            } else if (bestScore == score) {
                menu->m4c8++;
                menu->ids[menu->m4c8] = player;
            }
        }
        for (i = 0; i < menu->count; i++) {
            if (menu->m4c8 != 0xff && i == menu->ids[winner]) {
                menu->state[i] = 0x3e;
                if (menu->m4c8 > winner) {
                    winner++;
                }
            }
        }
        if (menu->m4c8 != 0xff) {
            PlayMenuSound(gSoundMgr, 0xf, -1);
            PlayMenuSound(gSoundMgr, 0x2a, -1);
        } else {
            PlayMenuSound(gSoundMgr, 0x2d, -1);
        }
        menu->doneCount = 0;
        menu->m4c1 = 0x1e;
    } else {
        if (settled != menu->doneCount) {
            menu->doneCount = settled;
            PlayMenuSound(gSoundMgr, 0x10, -1);
        }
        PlayMenuSound(gSoundMgr, 0xe, -1);
    }
}

// Slides the current results panes out and the next pane in, with A to skip the transition.
extern "C" void fn_803AC998(Menu_Slide* p) {
    p->timer--;
    if (Pad_IsTriggered(gPadState, 0x100, -1) != 0) {
        if (p->timer >= 60) {
            if (p->cur < 2) {
                PANE(0x98)->hide();
                MOVE_TO(0x98, 0x408, );
            } else {
                if (PANE(0x94)->isVisible()) {
                    PANE(0x94)->hide();
                    MOVE_TO(0x94, 0x400, );
                }
                if (PANE(0xa0)->isVisible()) {
                    PANE(0xa0)->hide();
                    MOVE_TO(0xa0, 0x410, );
                }
            }
            PANE(0xa4)->show();
            MOVE_TO(0xa4, 0x40c, );
            PlayMenuSound(gSoundMgr, 0x2c, -1);
        }
        p->timer = 0;
    }
    s32 framesRemaining = p->timer;
    if (framesRemaining == 0) {
        p->timer = 150;
        p->m4c1 = 0x1d;
    } else if (framesRemaining >= 138) {
        f32 slideOffset = -150.0f * ((f32)(12 - (framesRemaining - 138)) / 12.0f);
        if (p->cur < 2) {
            MOVE_TO(0x98, 0x408, + slideOffset);
        } else {
            if (PANE(0x94)->isVisible()) {
                MOVE_TO(0x94, 0x400, + slideOffset);
            }
            if (PANE(0xa0)->isVisible()) {
                MOVE_TO(0xa0, 0x410, + slideOffset);
            }
        }
        if (p->timer == 138) {
            if (p->cur < 2) {
                PANE(0x98)->hide();
            } else {
                if (PANE(0x94)->isVisible()) {
                    PANE(0x94)->hide();
                }
                if (PANE(0xa0)->isVisible()) {
                    PANE(0xa0)->hide();
                }
            }
            PANE(0xa4)->show();
            MOVE_TO(0xa4, 0x40c, + slideOffset);
        }
    } else if (framesRemaining >= 128) {
        f32 paneX = PANE(0xa4)->getBounds()->i.x;
        f32 slideOffset = -150.0f * ((f32)(framesRemaining - 128) / 12.0f);
        PANE(0xa4)->move(paneX, PY(0x40c) + slideOffset);
        if (p->timer == 128) {
            if (p->cur < 2) {
                MOVE_TO(0x98, 0x408, );
            } else {
                if (PANE(0x94)->isVisible()) {
                    MOVE_TO(0x94, 0x400, );
                }
                if (PANE(0xa0)->isVisible()) {
                    MOVE_TO(0xa0, 0x410, );
                }
            }
            PlayMenuSound(gSoundMgr, 0x2c, -1);
        }
    }
}

struct Menu_Hits {
    u8 pad0[0x3a0];
    s32 disp[4];                // 0x3a0
    s32 disp2[4];               // 0x3b0
    s32 state[4];               // 0x3c0
    u8 pad3d0[0x438 - 0x3d0];
    s32 doneCount;              // 0x438
    u8 pad43c[0x440 - 0x43c];
    s32 timer;                  // 0x440
    u8 pad444[0x454 - 0x444];
    s32 count;                  // 0x454
    u8 pad458[0x4ac - 0x458];
    u8 ids[4];                  // 0x4ac
    u8 pad4b0[0x4b8 - 0x4b0];
    u8 hits[4];                 // 0x4b8
    u8 hits2[4];                // 0x4bc
};

struct Menu_HitsF {
    u8 pad0[0x4c1];
    u8 m4c1;
    u8 pad4c2[0x4c8 - 0x4c2];
    u8 m4c8;
    u8 pad4c9[0x4db - 0x4c9];
    u8 m4db;
};

// Counts hits per player, animates the penalties, and marks the players tied for the highest penalty.
extern "C" void fn_803ACDA4(Menu_Hits* menu) {
    Menu_HitsF* results = (Menu_HitsF*)menu;
    s32 finishedPlayers = 0;
    s32 highlightIndex = 0;
    s32 highestPenalty = 0;
    u8 hitsReceived[4];
    s32 penalty[4];
    for (s32 player = 0; player < menu->count; player++) {
        hitsReceived[player] = 0;
    }
    for (s32 player = 0; player < menu->count; player++) {
        hitsReceived[menu->hits2[player]]++;
    }
    for (s32 player = 0; player < menu->count; player++) {
        if (hitsReceived[player] == 3) {
            penalty[player] = 500;
        } else if (hitsReceived[player] == 2) {
            penalty[player] = 300;
        } else if (hitsReceived[player] == 1) {
            penalty[player] = 100;
        } else {
            penalty[player] = 0;
        }
    }
    for (s32 player = 0; player < menu->count; player++) {
        if (menu->disp2[player] < penalty[player]) {
            menu->disp2[player] += 2;
        }
        if (menu->disp2[player] >= penalty[player]) {
            menu->disp2[player] = penalty[player];
            finishedPlayers++;
        }
    }
    if (finishedPlayers >= menu->count) {
        for (s32 player = 0; player < menu->count; player++) {
            if (highestPenalty < penalty[player]) {
                results->m4c8 = 0;
                highestPenalty = penalty[player];
                menu->ids[results->m4c8] = player;
            } else if (highestPenalty > 0 && highestPenalty == penalty[player]) {
                results->m4c8++;
                menu->ids[results->m4c8] = player;
            }
        }
        for (s32 player = 0; player < menu->count; player++) {
            if (results->m4c8 != 0xff && player == menu->ids[highlightIndex]) {
                menu->state[player] = 0x3e;
                results->m4db |= (u8)(1 << (player + 4));
                if (results->m4c8 > highlightIndex) {
                    highlightIndex++;
                }
            }
        }
        if (results->m4c8 != 0xff) {
            PlayMenuSound(gSoundMgr, 0xf, -1);
            PlayMenuSound(gSoundMgr, 0x2a, -1);
        } else {
            PlayMenuSound(gSoundMgr, 0x2d, -1);
        }
        if (menu->count == 3) {
            if (results->m4c8 == 0) {
                *(s32*)(gGameSharedState + SHARED_STATE_OFFSET(0x64)) = menu->ids[0];
            } else {
                s32 randomPlayer = (s32)(3.0f * gGameContext->rnd.get_ufloat_1());
                if (randomPlayer >= 3) {
                    randomPlayer = 2;
                }
                *(s32*)(gGameSharedState + SHARED_STATE_OFFSET(0x64)) = randomPlayer;
            }
        }
        menu->doneCount = 0;
        menu->timer = 0x96;
        results->m4c1 = 0x1b;
    } else {
        if (finishedPlayers != menu->doneCount) {
            menu->doneCount = finishedPlayers;
            PlayMenuSound(gSoundMgr, 0x10, -1);
        }
        PlayMenuSound(gSoundMgr, 0xe, -1);
    }
}

// Results intro step 0x19: counts the timer down while the first banner (pane 0x9C) slides 150 units up and out and
// the second (pane 0x98) slides back in, with a sound at each swap. Pressing A (0x100) skips it. At 0 the timer
// restarts at 150, every row goes to state 0x3E and the intro moves on to step 0x1A.
extern "C" void IntroSwapBanner(Menu_Slide* p) {
    p->timer--;
    if (Pad_IsTriggered(gPadState, 0x100, -1) != 0) {
        if (p->timer >= 60) {
            PANE(0x9c)->hide();
            { f32 x = PANE(0x9c)->getBounds()->i.x; PANE(0x9c)->move(x, PY(0x404)); }
            PANE(0x98)->show();
            { f32 x = PANE(0x98)->getBounds()->i.x; PANE(0x98)->move(x, PY(0x408)); }
            PlayMenuSound(gSoundMgr, 0x2c, -1);
        }
        p->timer = 0;
    }
    s32 timer = p->timer;
    if (timer == 0) {
        p->timer = 150;
        p->m4c4 = 0;
        p->m4c6 = 0;
        for (s32 row = 0; row < p->count; row++) {
            p->state[row] = 0x3e;
        }
        p->m4c1 = 0x1a;
    } else if (timer >= 138) {
        f32 slide = -150.0f * ((f32)(12 - (timer - 138)) / 12.0f);
        { f32 x = PANE(0x9c)->getBounds()->i.x; PANE(0x9c)->move(x, PY(0x404) + slide); }
        if (p->timer == 138) {
            PANE(0x9c)->hide();
            PANE(0x98)->show();
            { f32 x = PANE(0x98)->getBounds()->i.x; PANE(0x98)->move(x, PY(0x408) + slide); }
        }
    } else if (timer >= 128) {
        f32 x = PANE(0x98)->getBounds()->i.x;
        f32 slide = -150.0f * ((f32)(timer - 128) / 12.0f);
        PANE(0x98)->move(x, PY(0x408) + slide);
        if (p->timer == 128) {
            { f32 x = PANE(0x9c)->getBounds()->i.x; PANE(0x9c)->move(x, PY(0x404)); }
            PlayMenuSound(gSoundMgr, 0x2c, -1);
        }
    }
}

extern "C" void fn_803AD4B0(Menu_Hits* menu) {
    // Animate hit penalties, then highlight every player tied for the largest penalty.
    Menu_HitsF* results = (Menu_HitsF*)menu;
    s32 finishedPlayers = 0;
    s32 highlightIndex = 0;
    s32 worstPenalty = 0;
    u8 hitsReceived[4];
    s32 penalty[4];
    for (s32 player = 0; player < menu->count; player++) {
        hitsReceived[player] = 0;
    }
    for (s32 player = 0; player < menu->count; player++) {
        hitsReceived[menu->hits[player]]++;
    }
    for (s32 player = 0; player < menu->count; player++) {
        if (hitsReceived[player] == 3) {
            penalty[player] = -500;
        } else if (hitsReceived[player] == 2) {
            penalty[player] = -300;
        } else if (hitsReceived[player] == 1) {
            penalty[player] = -100;
        } else {
            penalty[player] = 0;
        }
    }
    for (s32 player = 0; player < menu->count; player++) {
        if (menu->disp[player] > penalty[player]) {
            menu->disp[player] -= 2;
        }
        if (menu->disp[player] <= penalty[player]) {
            menu->disp[player] = penalty[player];
            finishedPlayers++;
        }
    }
    if (finishedPlayers >= menu->count) {
        for (s32 candidate = 0; candidate < menu->count; candidate++) {
            if (worstPenalty > penalty[candidate]) {
                results->m4c8 = 0;
                worstPenalty = penalty[candidate];
                menu->ids[results->m4c8] = candidate;
            } else if (worstPenalty < 0 && worstPenalty == penalty[candidate]) {
                results->m4c8++;
                menu->ids[results->m4c8] = candidate;
            }
        }
        for (s32 player = 0; player < menu->count; player++) {
            if (results->m4c8 != 0xff && player == menu->ids[highlightIndex]) {
                menu->state[player] = 0x3e;
                results->m4db |= (u8)(1 << player);
                if (results->m4c8 > highlightIndex) {
                    highlightIndex++;
                }
            }
        }
        if (results->m4c8 != 0xff) {
            PlayMenuSound(gSoundMgr, 0xf, -1);
            PlayMenuSound(gSoundMgr, 0x2a, -1);
        } else {
            PlayMenuSound(gSoundMgr, 0x2d, -1);
        }
        menu->doneCount = 0;
        menu->timer = 0x96;
        results->m4c1 = 0x18;
    } else {
        if (finishedPlayers != menu->doneCount) {
            menu->doneCount = finishedPlayers;
            PlayMenuSound(gSoundMgr, 0x10, -1);
        }
        PlayMenuSound(gSoundMgr, 0xe, -1);
    }
}

// Counts down the slide animation that swaps the 0x94/0xa0 panes for the 0x9c pane: the old panes slide
// 150 px up over 12 frames, the new one slides back down over the next 12; pressing A (0x100) skips ahead.
// When the timer runs out, the menu entries are reset and the menu moves to state 0x17.
extern "C" void fn_803AD894(Menu_Slide* p) {
    p->timer--;
    if (Pad_IsTriggered(gPadState, 0x100, -1) != 0) {
        if (p->timer >= 0x3c) {
            if (PANE(0x94)->isVisible()) {
                PANE(0x94)->hide();
                MOVE_TO(0x94, 0x400, );
            }
            if (PANE(0xa0)->isVisible()) {
                PANE(0xa0)->hide();
                MOVE_TO(0xa0, 0x410, );
            }
            PANE(0x9c)->show();
            MOVE_TO(0x9c, 0x404, );
            PlayMenuSound(gSoundMgr, 0x2c, -1);
        }
        p->timer = 0;
    }
    s32 frame = p->timer;
    if (frame == 0) {
        p->timer = 0x96;
        p->m4c4 = 0;
        p->m4c6 = 0;
        for (s32 entry = 0; entry < p->count; entry++) {
            p->state[entry] = 0x3e;
        }
        p->m4c1 = 0x17;
    } else if (frame >= 0x8a) {
        f32 slideY = -150.0f * ((f32)(12 - (frame - 0x8a)) / 12.0f);
        if (PANE(0x94)->isVisible()) {
            MOVE_TO(0x94, 0x400, + slideY);
        }
        if (PANE(0xa0)->isVisible()) {
            MOVE_TO(0xa0, 0x410, + slideY);
        }
        if (p->timer == 0x8a) {
            if (PANE(0x94)->isVisible()) {
                PANE(0x94)->hide();
            }
            if (PANE(0xa0)->isVisible()) {
                PANE(0xa0)->hide();
            }
            PANE(0x9c)->show();
            MOVE_TO(0x9c, 0x404, + slideY);
        }
    } else if (frame >= 0x80) {
        f32 paneX = PANE(0x9c)->getBounds()->i.x;
        f32 slideY = -150.0f * ((f32)(frame - 0x80) / 12.0f);
        PANE(0x9c)->move(paneX, PY(0x404) + slideY);
        if (p->timer == 0x80) {
            if (PANE(0x94)->isVisible()) {
                MOVE_TO(0x94, 0x400, );
            }
            if (PANE(0xa0)->isVisible()) {
                MOVE_TO(0xa0, 0x410, );
            }
            PlayMenuSound(gSoundMgr, 0x2c, -1);
        }
    }
}

// Results intro step: counts the timer down while banner pane 0x94 slides 150 units up and out and pane 0xA0
// slides back in its place, with a sound when it lands. Pressing A (0x100) skips it. At 0 the timer restarts at
// 150, every row goes to state 0x3E and the intro moves on to step 0x15.
extern "C" void IntroSwapBannerToA0(Menu_Slide* p) {
    p->timer--;
    if (Pad_IsTriggered(gPadState, 0x100, -1) != 0) {
        if (p->timer >= 60) {
            PANE(0x94)->hide();
            PANE(0xa0)->show();
            MOVE_TO(0x94, 0x400, );
            MOVE_TO(0xa0, 0x410, );
            PlayMenuSound(gSoundMgr, 0x2c, -1);
        }
        p->timer = 0;
    }
    s32 timer = p->timer;
    if (timer == 0) {
        p->timer = 150;
        p->m4c4 = 0;
        p->m4c6 = 0;
        for (s32 row = 0; row < p->count; row++) {
            p->state[row] = 0x3e;
        }
        p->m4c1 = 0x15;
    } else if (timer >= 138) {
        f32 slide = -150.0f * ((f32)(12 - (timer - 138)) / 12.0f);
        MOVE_TO(0x94, 0x400, + slide);
        if (p->timer == 138) {
            PANE(0x94)->hide();
            PANE(0xa0)->show();
            MOVE_TO(0xa0, 0x410, + slide);
        }
    } else if (timer >= 128) {
        f32 paneX = PANE(0xa0)->getBounds()->i.x;
        f32 slide = -150.0f * ((f32)(timer - 128) / 12.0f);
        PANE(0xa0)->move(paneX, PY(0x410) + slide);
        if (p->timer == 128) {
            MOVE_TO(0xa0, 0x410, );
            PlayMenuSound(gSoundMgr, 0x2c, -1);
        }
    }
}

struct Menu_Coin {
    u8 pad0[0x174];
    MsgSinkObj2* sinks[4];      // 0x174
    u8 pad184[0x380 - 0x184];
    s32 disp[4];                // 0x380
    u8 pad390[0x3c0 - 0x390];
    s32 state[4];               // 0x3c0
    u8 pad3d0[0x438 - 0x3d0];
    s32 doneCount;              // 0x438
    u8 pad43c[0x440 - 0x43c];
    s32 timer;                  // 0x440
    u8 pad444[0x448 - 0x444];
    s32 phase;                  // 0x448
    u8 pad44c[0x450 - 0x44c];
    s32 cur;                    // 0x450
    s32 count;                  // 0x454
    u8 pad458[0x4ac - 0x458];
    u8 ids[4];                  // 0x4ac
    u8 pad4b0[0x4c1 - 0x4b0];
    u8 m4c1;
    u8 m4c2;
    u8 m4c3;
    u8 m4c4;
    u8 m4c5;
    u8 m4c6;
    u8 m4c7;
    u8 m4c8;
};

struct GameCoins {
    u8 pad0[SHARED_STATE_OFFSET(0x170)];
    s32 coins[4];               // 0x170
};

extern s32 lbl_804AF948[];
extern s32 lbl_804AF910[];
extern "C" s32 Game_CountActivePlayers(void* game);
extern "C" void* fn_80403414(s32 idx);
extern "C" s32 fn_80403070(void* p);

extern "C" void fn_803ADE9C(Menu_Coin* coinMenu) {
    /* Count each displayed coin total up to its target and animate the players still counting. */
    s32 playersAtTarget = 0;
    coinMenu->timer--;
    if (coinMenu->timer == 0x78) {
        s32 target[4];
        coinMenu->m4c8 = 0xff;
        coinMenu->phase = 0;
        coinMenu->m4c3 = 0;
        coinMenu->m4c5 = 0;
        for (s32 i = 0; i < coinMenu->count; i++) {
            target[i] = ((GameCoins*)gGameSharedState)->coins[i] * 100;
        }
        for (s32 i = 0; i < coinMenu->count; i++) {
            if (coinMenu->disp[i] < target[i]) {
                coinMenu->disp[i] += 100;
                if (coinMenu->m4c8 == 0xff) {
                    coinMenu->m4c8 = 0;
                } else {
                    coinMenu->m4c8++;
                }
                coinMenu->ids[coinMenu->m4c8] = i;
                u32 message = 0x10004;
                coinMenu->sinks[i]->send(&message);
            } else {
                coinMenu->disp[i] = target[i];
                playersAtTarget++;
            }
        }
        if (playersAtTarget >= coinMenu->count) {
            coinMenu->doneCount++;
            coinMenu->timer = 1;
        } else {
            PlayMenuSound(gSoundMgr, 0x22, -1);
        }
    } else if (coinMenu->timer == 0) {
        for (s32 i = 0; i < coinMenu->count; i++) {
            coinMenu->state[i] = 0x3e;
        }
        if (coinMenu->doneCount != 0) {
            coinMenu->m4c8 = 0xff;
            coinMenu->doneCount = 0;
            coinMenu->timer = 0x96;
            u8 hasBonus = 0;
            for (s32 i = 0; i < Game_CountActivePlayers(gGameContext); i++) {
                if (fn_80403070(fn_80403414(i)) > 0) {
                    hasBonus = 1;
                }
            }
            if (hasBonus) {
                coinMenu->m4c1 = 0x14;
            } else if (coinMenu->cur < 2) {
                coinMenu->m4c1 = 0x16;
            } else {
                coinMenu->m4c1 = 0x1c;
            }
            u8 allCountsZero = 1;
            for (s32 i = 0; i < coinMenu->count; i++) {
                if (coinMenu->disp[i] != 0) {
                    allCountsZero = 0;
                    break;
                }
            }
            if (allCountsZero) {
                PlayMenuSound(gSoundMgr, 0x2a, -1);
            }
        } else {
            coinMenu->timer = 0x96;
            PlayMenuSound(gSoundMgr, 0x2d, -1);
        }
    }
    if (coinMenu->m4c8 != 0xff) {
        if (coinMenu->phase == 0) {
            coinMenu->m4c5++;
            if (coinMenu->m4c5 <= 10) {
                for (s32 i = 0; i < coinMenu->m4c8 + 1; i++) {
                    coinMenu->state[coinMenu->ids[i]] = 0xaf;
                }
            } else {
                coinMenu->phase = 1;
                coinMenu->m4c5 = 0;
            }
        } else if (coinMenu->phase == 1) {
            s32 frameEnd = lbl_804AF948[coinMenu->m4c3];
            if (frameEnd != -1) {
                if (coinMenu->m4c5 >= frameEnd) {
                    coinMenu->m4c3++;
                }
                coinMenu->m4c5++;
            }
            for (s32 i = 0; i < coinMenu->m4c8 + 1; i++) {
                coinMenu->state[coinMenu->ids[i]] = lbl_804AF910[coinMenu->m4c3] + 0xbd;
            }
            if (lbl_804AF948[coinMenu->m4c3] == -1) {
                coinMenu->phase = 2;
            }
        }
    }
}

// Results intro step: counts the timer down while banner pane 0x90 slides 150 units up and out and pane 0x94
// slides back in its place, with a sound at each swap. Pressing A (0x100) skips it. At 0 the timer restarts at
// 150, every row goes to state 0x3E and the intro moves on to step 0x13.
extern "C" void IntroSwapBannerTo94(Menu_Slide* p) {
    p->timer--;
    if (Pad_IsTriggered(gPadState, 0x100, -1) != 0) {
        if (p->timer >= 60) {
            PANE(0x90)->hide();
            MOVE_TO(0x90, 0x3fc, );
            PANE(0x94)->show();
            MOVE_TO(0x94, 0x400, );
            PlayMenuSound(gSoundMgr, 0x2c, -1);
        }
        p->timer = 0;
    }
    s32 timer = p->timer;
    if (timer == 0) {
        p->timer = 150;
        p->m4c4 = 0;
        p->m4c6 = 0;
        for (s32 row = 0; row < p->count; row++) {
            p->state[row] = 0x3e;
        }
        p->m4c1 = 0x13;
    } else if (timer >= 138) {
        f32 slide = -150.0f * ((f32)(12 - (timer - 138)) / 12.0f);
        MOVE_TO(0x90, 0x3fc, + slide);
        if (p->timer == 138) {
            PANE(0x90)->hide();
            PANE(0x94)->show();
            MOVE_TO(0x94, 0x400, + slide);
        }
    } else if (timer >= 128) {
        f32 paneX = PANE(0x94)->getBounds()->i.x;
        f32 slide = -150.0f * ((f32)(timer - 128) / 12.0f);
        PANE(0x94)->move(paneX, PY(0x400) + slide);
        if (p->timer == 128) {
            MOVE_TO(0x90, 0x3fc, );
            PlayMenuSound(gSoundMgr, 0x2c, -1);
        }
    }
}

// Menu_AnimateIntroPanes calls these handlers; the original has it before them, so it never inlined them.
#pragma auto_inline off
// Results state 0x11: steps the animation of the players who came first in the last ranking and moves on
// to state 0x12 when it ends, or at once with no winner.
extern "C" void Results_UpdateRankWinnerAnim(Menu_Join* menu) {
    enum { NO_WINNER = 0xff, NEXT_STATE = 0x12 };

    BOOL animationFinished = FALSE;
    if (menu->m4c8 != NO_WINNER) {
        s32 frameLimit = lbl_804AF8CC[menu->m4c4];
        if (frameLimit != -1) {
            if (menu->m4c6 >= frameLimit) {
                menu->m4c4++;
            }
            menu->m4c6++;
        }
        if (updateJoin(menu)) {
            animationFinished = TRUE;
        }
    }
    if (menu->m4c8 == NO_WINNER || animationFinished) {
        menu->m4c8 = NO_WINNER;
        menu->m4c1 = NEXT_STATE;
    }
}


struct Menu_Rank {
    u8 pad0[0x330];
    s32 target[4];              // 0x330
    s32 disp340[4];             // 0x340
    s32 disp350[4];             // 0x350
    s32 disp[4];                // 0x360
    u8 pad370[0x390 - 0x370];
    s32 src390[4];              // 0x390
    s32 disp3a0[4];             // 0x3a0
    u8 pad3b0[0x3c0 - 0x3b0];
    s32 state[4];               // 0x3c0
    u8 pad3d0[0x438 - 0x3d0];
    s32 doneCount;              // 0x438
    u8 pad43c[0x440 - 0x43c];
    s32 timer;                  // 0x440
    u8 pad444[0x450 - 0x444];
    s32 cur;                    // 0x450, selects the table of points per rank
    s32 count;                  // 0x454, number of players
    u8 pad458[0x4ac - 0x458];
    u8 ids[4];                  // 0x4ac, the players tied for first place
    u8 pad4b0[0x4c1 - 0x4b0];
    u8 m4c1;                    // step of the results sequence, see Menu_AnimateIntroPanes
    u8 pad4c2[0x4c8 - 0x4c2];
    u8 m4c8;                    // index of the last entry in ids, or MENU_RANK_NO_WINNER
};

enum {
    MENU_RANK_NO_WINNER = 0xff,
    MENU_RANK_WINNER_STATE = 0x3e,
    MENU_RANK_POINTS_PER_FRAME = 2,
    MENU_RANK_STEP_0x160_WINNERS = 0x11, // the step after fn_803AE810
};

// Points for first place, second place and so on
static const s32 lbl_804763C0[4] = {300, 150, 50, 0};
static const s32 lbl_804763D0[3] = {300, 150, 0};
static const s32 lbl_80543388[2] = {150, 0};

// Ranks the players by their values at 0x160 of the game info, counts their points up to what the
// rank is worth, then marks everyone tied for first place.
extern "C" void fn_803AE810(Menu_Rank* rankMenu) {
    s32 playersAtTarget = 0;
    s32 winnerIndex = 0;
    u8 hasResults = 0;
    s32 winningScore = 0;
    for (s32 i = 0; i < rankMenu->count; i++) {
        if (((GameInfo*)gGameSharedState)->m160[i] != 0) {
            hasResults = 1;
            break;
        }
    }
    if (hasResults) {
        s32 results[4];
        s32 ranked[4];
        s32 playersRanked = 0;
        for (s32 i = 0; i < rankMenu->count; i++) {
            ranked[i] = 0;
            results[i] = ((GameInfo*)gGameSharedState)->m160[i];
        }
        while (true) {
            s32 highestUnranked = -1;
            for (s32 i = 0; i < rankMenu->count; i++) {
                if (ranked[i] == 0 && highestUnranked < results[i]) {
                    highestUnranked = results[i];
                }
            }
            s32 playersTied = 0;
            for (s32 i = 0; i < rankMenu->count; i++) {
                if (ranked[i] == 0 && highestUnranked == results[i]) {
                    if (results[i] == 0) {
                        rankMenu->target[i] = 0;
                    } else {
                        switch (rankMenu->cur) {
                        case 0:
                            rankMenu->target[i] = lbl_804763C0[playersRanked];
                            break;
                        case 1:
                            rankMenu->target[i] = lbl_804763D0[playersRanked];
                            break;
                        case 2:
                            rankMenu->target[i] = lbl_80543388[playersRanked];
                            break;
                        }
                    }
                    ranked[i] = 1;
                    playersTied++;
                }
            }
            playersRanked += playersTied;
            if (playersRanked >= rankMenu->count) {
                break;
            }
        }
    } else {
        for (s32 i = 0; i < rankMenu->count; i++) {
            rankMenu->target[i] = 0;
        }
    }
    for (s32 i = 0; i < rankMenu->count; i++) {
        if (rankMenu->disp[i] < rankMenu->target[i]) {
            rankMenu->disp[i] += MENU_RANK_POINTS_PER_FRAME;
        }
        if (rankMenu->disp[i] >= rankMenu->target[i]) {
            rankMenu->disp[i] = rankMenu->target[i];
            playersAtTarget++;
        }
    }
    if (playersAtTarget >= rankMenu->count) {
        s32 targetScore;
        for (s32 j = 0; j < rankMenu->count; j++) {
            targetScore = rankMenu->target[j];
            if (winningScore < targetScore) {
                rankMenu->m4c8 = 0;
                winningScore = targetScore;
                rankMenu->ids[rankMenu->m4c8] = j;
            } else if (winningScore > 0 && winningScore == targetScore) {
                rankMenu->m4c8++;
                rankMenu->ids[rankMenu->m4c8] = j;
            }
        }
        for (s32 i = 0; i < rankMenu->count; i++) {
            if (rankMenu->m4c8 != MENU_RANK_NO_WINNER && i == rankMenu->ids[winnerIndex]) {
                rankMenu->state[i] = MENU_RANK_WINNER_STATE;
                if (rankMenu->m4c8 > winnerIndex) {
                    winnerIndex++;
                }
            }
        }
        if (rankMenu->m4c8 != MENU_RANK_NO_WINNER) {
            PlayMenuSound(gSoundMgr, 0xf, -1);
            PlayMenuSound(gSoundMgr, 0x2a, -1);
        } else {
            PlayMenuSound(gSoundMgr, 0x2d, -1);
        }
        rankMenu->doneCount = 0;
        rankMenu->m4c1 = MENU_RANK_STEP_0x160_WINNERS;
    } else {
        if (playersAtTarget != rankMenu->doneCount) {
            rankMenu->doneCount = playersAtTarget;
            PlayMenuSound(gSoundMgr, 0x10, -1);
        }
        PlayMenuSound(gSoundMgr, 0xe, -1);
    }
}

// Results intro step: counts the timer down while banner pane 0x8C slides 150 units up and out and pane 0x90
// slides back in its place, with a sound when it lands. Pressing A (0x100) skips it. At 0 the timer restarts at
// 150, every row goes to state 0x3E and the intro moves on to step 0x10.
extern "C" void IntroSwapBannerTo90(Menu_Slide* p) {
    p->timer--;
    if (Pad_IsTriggered(gPadState, 0x100, -1) != 0) {
        if (p->timer >= 60) {
            PANE(0x8c)->hide();
            PANE(0x90)->show();
            MOVE_TO(0x8c, 0x3f8, );
            MOVE_TO(0x90, 0x3fc, );
            PlayMenuSound(gSoundMgr, 0x2c, -1);
        }
        p->timer = 0;
    }
    s32 timer = p->timer;
    if (timer == 0) {
        p->timer = 150;
        p->m4c4 = 0;
        p->m4c6 = 0;
        for (s32 row = 0; row < p->count; row++) {
            p->state[row] = 0x3e;
        }
        p->m4c1 = 0x10;
    } else if (timer >= 138) {
        f32 slide = -150.0f * ((f32)(12 - (timer - 138)) / 12.0f);
        MOVE_TO(0x8c, 0x3f8, + slide);
        if (p->timer == 138) {
            PANE(0x8c)->hide();
            PANE(0x90)->show();
            MOVE_TO(0x90, 0x3fc, + slide);
        }
    } else if (timer >= 128) {
        f32 paneX = PANE(0x90)->getBounds()->i.x;
        f32 slide = -150.0f * ((f32)(timer - 128) / 12.0f);
        PANE(0x90)->move(paneX, PY(0x3fc) + slide);
        if (p->timer == 128) {
            MOVE_TO(0x90, 0x3fc, );
            PlayMenuSound(gSoundMgr, 0x2c, -1);
        }
    }
}

// Results state 0x0E: steps the winners' animation and moves on to state 0x0F
// when it ends; with no winner, waits out the timer, plays sound 0x2D and moves on.
extern "C" void Results_UpdateWinnerAnim(Menu_Join* menu) {
    enum { NO_WINNER = 0xff, NEXT_STATE = 0xf, RESULTS_DELAY_FRAMES = 150 };

    BOOL animationFinished = FALSE;
    if (menu->m4c8 != NO_WINNER) {
        s32 frameLimit = lbl_804AF8CC[menu->m4c4];
        if (frameLimit != -1) {
            if (menu->m4c6 >= frameLimit) {
                menu->m4c4++;
            }
            menu->m4c6++;
        }
        if (updateJoin(menu)) {
            animationFinished = TRUE;
        }
        if (animationFinished) {
            menu->m4c8 = NO_WINNER;
            menu->m4c1 = NEXT_STATE;
        }
    } else {
        menu->timer--;
        if (menu->timer == 0) {
            PlayMenuSound(gSoundMgr, 0x2d, -1);
            menu->timer = RESULTS_DELAY_FRAMES;
            menu->m4c1 = NEXT_STATE;
        }
    }
}

// NONMATCHING (99.8%): r6/r7 swap in the ranking loop.
static const s32 lbl_804763A4[4] = {300, 150, 50, 0};
static const s32 lbl_804763B4[3] = {300, 150, 0};
static const s32 lbl_80543380[2] = {150, 0};

// Awards points by rank, animates the totals, and marks the players tied for first place.
extern "C" void fn_803AF1B0(Menu_Rank* rankMenu) {
    s32 playersAtTarget = 0;
    s32 winnerIndex = 0;
    u8 hasResults = 0;
    s32 winningScore = 0;
    for (s32 player = 0; player < rankMenu->count; player++) {
        if (rankMenu->src390[player] != 0) {
            hasResults = 1;
            break;
        }
    }
    if (hasResults) {
        s32 scores[4];
        s32 ranked[4];
        s32 playersRanked = 0;
        for (s32 player = 0; player < rankMenu->count; player++) {
            ranked[player] = 0;
            scores[player] = rankMenu->src390[player];
        }
        while (true) {
            s32 nextScore = -1;
            for (s32 player = 0; player < rankMenu->count; player++) {
                if (ranked[player] == 0 && nextScore < scores[player]) {
                    nextScore = scores[player];
                }
            }
            s32 playersTied = 0;
            for (s32 player = 0; player < rankMenu->count; player++) {
                if (ranked[player] == 0 && nextScore == scores[player]) {
                    if (scores[player] == 0) {
                        rankMenu->target[player] = 0;
                    } else {
                        switch (rankMenu->cur) {
                        case 0:
                            rankMenu->target[player] = lbl_804763A4[playersRanked];
                            break;
                        case 1:
                            rankMenu->target[player] = lbl_804763B4[playersRanked];
                            break;
                        case 2:
                            rankMenu->target[player] = lbl_80543380[playersRanked];
                            break;
                        }
                    }
                    ranked[player] = 1;
                    playersTied++;
                }
            }
            playersRanked += playersTied;
            if (playersRanked >= rankMenu->count) {
                break;
            }
        }
    } else {
        for (s32 player = 0; player < rankMenu->count; player++) {
            rankMenu->target[player] = 0;
        }
    }
    for (s32 player = 0; player < rankMenu->count; player++) {
        if (rankMenu->disp350[player] < rankMenu->target[player]) {
            rankMenu->disp350[player] += MENU_RANK_POINTS_PER_FRAME;
        }
        if (rankMenu->disp350[player] >= rankMenu->target[player]) {
            rankMenu->disp350[player] = rankMenu->target[player];
            playersAtTarget++;
        }
    }
    if (playersAtTarget >= rankMenu->count) {
        s32 targetScore;
        for (s32 player = 0; player < rankMenu->count; player++) {
            targetScore = rankMenu->target[player];
            if (winningScore < targetScore) {
                rankMenu->m4c8 = 0;
                winningScore = targetScore;
                rankMenu->ids[rankMenu->m4c8] = player;
            } else if (winningScore > 0 && winningScore == targetScore) {
                rankMenu->m4c8++;
                rankMenu->ids[rankMenu->m4c8] = player;
            }
        }
        for (s32 player = 0; player < rankMenu->count; player++) {
            if (rankMenu->m4c8 != MENU_RANK_NO_WINNER && player == rankMenu->ids[winnerIndex]) {
                rankMenu->state[player] = MENU_RANK_WINNER_STATE;
                if (rankMenu->m4c8 > winnerIndex) {
                    winnerIndex++;
                }
            }
        }
        if (rankMenu->m4c8 != MENU_RANK_NO_WINNER) {
            PlayMenuSound(gSoundMgr, 0xf, -1);
            PlayMenuSound(gSoundMgr, 0x2a, -1);
        } else {
            rankMenu->timer = 0x3c;
        }
        rankMenu->doneCount = 0;
        rankMenu->m4c1 = 0xe;
    } else {
        if (playersAtTarget != rankMenu->doneCount) {
            rankMenu->doneCount = playersAtTarget;
            PlayMenuSound(gSoundMgr, 0x10, -1);
        }
        PlayMenuSound(gSoundMgr, 0xe, -1);
    }
}

extern "C" void Menu_SpinRoulette(void* this_) {
    char* t = (char*)this_;
    s32 v = *(s32*)(t + 0x440) - 1;
    *(s32*)(t + 0x440) = v;
    v = *(s32*)(t + 0x440);

    if (v > 10) {
        if (v > 0xb4) {
            if (v % 2 == 0) {
                u8 c = *(u8*)(t + 0x4c7);
                *(u8*)(t + 0x4c7) = c + 1;
                PlayMenuSound(gSoundMgr, 0x20, -1);
            }
        } else if (v > 0x78) {
            if (v % 3 == 0) {
                u8 c = *(u8*)(t + 0x4c7);
                *(u8*)(t + 0x4c7) = c + 1;
                PlayMenuSound(gSoundMgr, 0x20, -1);
            }
        } else if (v > 0x3c) {
            if (v % 4 == 0) {
                u8 c = *(u8*)(t + 0x4c7);
                *(u8*)(t + 0x4c7) = c + 1;
                PlayMenuSound(gSoundMgr, 0x20, -1);
            }
        } else {
            if (v % 5 == 0) {
                u8 c = *(u8*)(t + 0x4c7);
                *(u8*)(t + 0x4c7) = c + 1;
                PlayMenuSound(gSoundMgr, 0x20, -1);
            }
        }
    } else {
        if (v == 10) {
            PlayMenuSound(gSoundMgr, 0x21, -1);
        }
    }

    if (*(u8*)(t + 0x4c7) >= 9) {
        *(u8*)(t + 0x4c7) = 0;
    }

    if (*(s32*)(t + 0x440) == 0) {
        u8 flagArg = *(u8*)(t + 0x4c7);
        fn_803B35F8(this_, flagArg);
        *(s32*)(t + 0x440) = 0x96;
        *(u8*)(t + 0x4c1) = 0xd;
    }
}


#pragma opt_lifetimes off
// Menu state 0xB: the banner pane (0x8c) slides down from 150 units above its place over 12 frames,
// then the sound plays at frame 0x80. A skips it. When the timer runs out, the roulette spin (state 0xC)
// is set up with a random length of 150 + (sum of the players' scores % 9) + 0..99 frames.
extern "C" void Menu_ShowRouletteBanner(Menu_Slide* p) {
    p->timer--;
    if (Pad_IsTriggered(gPadState, 0x100, -1) != 0) {
        if (p->timer >= 0x3c) {
            PANE(0x8c)->hide();
            { f32 x = PANE(0x8c)->getBounds()->i.x; PANE(0x8c)->move(x, PY(0x3f8)); }
            PlayMenuSound(gSoundMgr, 0x2c, -1);
        }
        p->timer = 0;
    }
    s32 frame = p->timer;
    if (frame == 0) {
        s32 scoreSum = 0;
        for (s32 i = 0; i < p->count; i++) {
            scoreSum += p->disp[i];
        }
        union { f32 f; u32 bits; } random;
        MsgGame* game = gGameContext;
        game->rnd.seed = game->rnd.seed * 0x19660d + 0x3c6ef35f;
        random.bits = (game->rnd.seed >> 9) | 0x3f800000;
        p->timer = 0x96 + scoreSum % 9 + (s32)(100.0f * (random.f - 1.0f));
        p->m4c4 = 0;
        p->m4c6 = 0;
        for (s32 i = 0; i < p->count; i++) {
            p->state[i] = 0x3e;
        }
        p->m4c1 = 0xc;
    } else if (frame >= 0x8a) {
        f32 slideOffset = -150.0f * ((f32)(12 - (frame - 0x8a)) / 12.0f);
        { f32 x = PANE(0x8c)->getBounds()->i.x; PANE(0x8c)->move(x, PY(0x3f8) + slideOffset); }
        if (p->timer == 0x8a) {
            PANE(0x8c)->hide();
        }
    } else if (frame >= 0x80) {
        if (frame == 0x80) {
            { f32 x = PANE(0x8c)->getBounds()->i.x; PANE(0x8c)->move(x, PY(0x3f8)); }
            PlayMenuSound(gSoundMgr, 0x2c, -1);
        }
    }
}
#pragma opt_lifetimes reset
// Results state 0x0A: steps the winners' animation using lbl_804AF8CC frame thresholds and advances to state 0x0F once finished or when there is no winner.
extern "C" void Results_UpdateFirstWinnerAnim(Menu_Join* menu) {
    enum { NO_WINNER = 0xff, NEXT_STATE = 0xf };

    BOOL animationFinished = FALSE;
    if (menu->m4c8 != NO_WINNER) {
        s32 frameLimit = lbl_804AF8CC[menu->m4c4];
        if (frameLimit != -1) {
            if (menu->m4c6 >= frameLimit) {
                menu->m4c4++;
            }
            menu->m4c6++;
        }
        if (updateJoin(menu)) {
            animationFinished = TRUE;
        }
    }
    if (menu->m4c8 == NO_WINNER || animationFinished) {
        menu->m4c8 = NO_WINNER;
        menu->m4c1 = NEXT_STATE;
    }
}
#pragma auto_inline reset

static const s32 lbl_80476388[4] = {300, 150, 50, 0};
static const s32 lbl_80476398[3] = {300, 150, 0};
static const s32 lbl_80543378[2] = {150, 0};

extern "C" void fn_803AFCF0(Menu_Rank* rankMenu) {
    /* Assign scores by rank, count up to those scores, and highlight the winners. */
    s32 playersAtTarget = 0;
    s32 winnerIndex = 0;
    u8 hasResults = 0;
    s32 winningScore = 0;
    for (s32 i = 0; i < rankMenu->count; i++) {
        if (((GameInfo*)gGameSharedState)->m190[i] != 0) {
            hasResults = 1;
            break;
        }
    }
    if (hasResults) {
        s32 results[4];
        s32 ranked[4];
        s32 playersRanked = 0;
        for (s32 i = 0; i < rankMenu->count; i++) {
            ranked[i] = 0;
            results[i] = ((GameInfo*)gGameSharedState)->m190[i];
        }
        while (true) {
            s32 highestUnranked = -1;
            for (s32 i = 0; i < rankMenu->count; i++) {
                if (ranked[i] == 0 && highestUnranked < results[i]) {
                    highestUnranked = results[i];
                }
            }
            s32 playersTied = 0;
            for (s32 i = 0; i < rankMenu->count; i++) {
                if (ranked[i] == 0 && highestUnranked == results[i]) {
                    if (results[i] == 0) {
                        rankMenu->target[i] = 0;
                    } else {
                        switch (rankMenu->cur) {
                        case 0:
                            rankMenu->target[i] = lbl_80476388[playersRanked];
                            break;
                        case 1:
                            rankMenu->target[i] = lbl_80476398[playersRanked];
                            break;
                        case 2:
                            rankMenu->target[i] = lbl_80543378[playersRanked];
                            break;
                        }
                    }
                    ranked[i] = 1;
                    playersTied++;
                }
            }
            playersRanked += playersTied;
            if (playersRanked >= rankMenu->count) {
                break;
            }
        }
    } else {
        for (s32 i = 0; i < rankMenu->count; i++) {
            rankMenu->target[i] = 0;
        }
    }
    for (s32 i = 0; i < rankMenu->count; i++) {
        if (rankMenu->disp340[i] < rankMenu->target[i]) {
            rankMenu->disp340[i] += 2;
        }
        if (rankMenu->disp340[i] >= rankMenu->target[i]) {
            rankMenu->disp340[i] = rankMenu->target[i];
            playersAtTarget++;
        }
    }
    if (playersAtTarget >= rankMenu->count) {
        s32 targetScore;
        for (s32 j = 0; j < rankMenu->count; j++) {
            targetScore = rankMenu->target[j];
            if (winningScore < targetScore) {
                rankMenu->m4c8 = 0;
                winningScore = targetScore;
                rankMenu->ids[rankMenu->m4c8] = j;
            } else if (winningScore > 0 && winningScore == targetScore) {
                rankMenu->m4c8++;
                rankMenu->ids[rankMenu->m4c8] = j;
            }
        }
        for (s32 i = 0; i < rankMenu->count; i++) {
            if (rankMenu->m4c8 != 0xff && i == rankMenu->ids[winnerIndex]) {
                rankMenu->state[i] = 0x3e;
                if (rankMenu->m4c8 > winnerIndex) {
                    winnerIndex++;
                }
            }
        }
        if (rankMenu->m4c8 != 0xff) {
            PlayMenuSound(gSoundMgr, 0xf, -1);
            PlayMenuSound(gSoundMgr, 0x2a, -1);
        } else {
            PlayMenuSound(gSoundMgr, 0x2d, -1);
        }
        rankMenu->doneCount = 0;
        rankMenu->m4c1 = 0xa;
    } else {
        if (playersAtTarget != rankMenu->doneCount) {
            rankMenu->doneCount = playersAtTarget;
            PlayMenuSound(gSoundMgr, 0x10, -1);
        }
        PlayMenuSound(gSoundMgr, 0xe, -1);
    }
}

// Results intro step: counts the timer down while banner pane 0x70 slides 150 units up and out and pane 0x8C
// slides back in its place, with a sound at each swap. Pressing A (0x100) skips it. At 0 the timer restarts at
// 150, every row goes to state 0x3E and the intro moves on to step 9.
extern "C" void IntroSwapBannerTo8C(Menu_Slide* p) {
    p->timer--;
    if (Pad_IsTriggered(gPadState, 0x100, -1) != 0) {
        if (p->timer >= 60) {
            PANE(0x70)->hide();
            PANE(0x8c)->show();
            MOVE_TO(0x70, 0x3f4, );
            MOVE_TO(0x8c, 0x3f8, );
            PlayMenuSound(gSoundMgr, 0x2c, -1);
        }
        p->timer = 0;
    }
    s32 timer = p->timer;
    if (timer == 0) {
        p->timer = 150;
        p->m4c4 = 0;
        p->m4c6 = 0;
        for (s32 row = 0; row < p->count; row++) {
            p->state[row] = 0x3e;
        }
        p->m4c1 = 9;
    } else if (timer >= 138) {
        f32 slide = -150.0f * ((f32)(12 - (timer - 138)) / 12.0f);
        MOVE_TO(0x70, 0x3f4, + slide);
        if (p->timer == 138) {
            PANE(0x70)->hide();
            PANE(0x8c)->show();
            MOVE_TO(0x8c, 0x3f8, + slide);
        }
    } else if (timer >= 128) {
        f32 paneX = PANE(0x8c)->getBounds()->i.x;
        f32 slide = -150.0f * ((f32)(timer - 128) / 12.0f);
        PANE(0x8c)->move(paneX, PY(0x3f8) + slide);
        if (p->timer == 128) {
            MOVE_TO(0x70, 0x3f4, );
            PlayMenuSound(gSoundMgr, 0x2c, -1);
        }
    }
}


// ---- from src/Game/InvalidateFourFields.cpp ----
// fn_803B7B90 - trailing tiny helper (0x18), closes out the whole actor cluster
extern "C" {

void fn_803B7B90(void* thisPtr) {
	s32* p = (s32*)thisPtr;
	p[0] = -1;
	p[1] = -1;
	p[2] = -1;
	p[3] = -1;
}

}

struct MsgSink {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void send(void* msg);
};
struct MsgSinkHolder {
    u32 m0;
    u32 m4;
    MsgSink* sink() { return (MsgSink*)this; }
};
struct MsgSinkObj : MsgSinkHolder {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void send(void* msg);
};

extern "C" s32 PlayerIndexToPadChannel(s32 a);
extern "C" u32 Pad_GetHeldButtons(void* p, s32 a, s32 b);
extern "C" void ScreenEffects_Start(void* p, s32 a, void* b, s32 c);

struct TagPair {
    u64 tag[2];
};

struct IntroTags {
    u64 title[13];
    u64 p3[4][3];
    u64 p2[4][2];
};

static inline void IntroAppear(Menu_Intro* p, const u64* tags, f32 factor) {
    if (p->cur < 2) {
        for (s32 k=0;k<2;k++) {
            p->screens[p->cur]->search(tags[k])->setAlpha((u8)(p->alpha[k]*factor));
        }
    }
}

static inline void IntroFade(Menu_Intro* p, const u64* tags, const s32 count, const s32 elapsed, const s32 duration, const u32 alphaOffset) {
    if (p->cur < 2) {
        for (s32 k = 0; k < count; k++) {
            p->screens[p->cur]->search(tags[k])->setAlpha((u8)(((u8*)p)[alphaOffset + k] * (1.0f - (f32)elapsed / (f32)duration)));
        }
    }
}

static inline u8 IntroScaleAlpha(const u8 alpha, const f32 factor) {
    return (f32)alpha * factor;
}

static inline void IntroApplyAlpha(Menu_Intro* p, const u64* tags, const u8* alpha, const s32 count, f32 factor) {
    if (p->cur < 2) {
        for (s32 k = 0; k < count; k++) {
            p->screens[p->cur]->search(tags[k])->setAlpha(IntroScaleAlpha(alpha[k], factor));
        }
    }
}

static inline f32 IntroPanelY(Menu_Intro* p, const f32 offset) {
    return p->y420 - 40.0f + offset;
}

// Same as IntroApplyAlpha, with a factor that isn't copied
static inline void IntroSetAlphasC(Menu_Intro* p, const u64* tags, const u8* alpha, const s32 count, const f32 factor) {
    if (p->cur < 2) {
        for (s32 k = 0; k < count; k++) {
            p->screens[p->cur]->search(tags[k])->setAlpha(IntroScaleAlpha(alpha[k], factor));
        }
    }
}

extern TagPair lbl_804762D0[];
extern u8 gMenuSettings[];
extern "C" u8 fn_80389BF0(s32 idx, s32 id);

extern const u8 lbl_80476208[];

// Slide the title up and stagger the player panels downward as the intro fades out.
extern "C" void fn_803B03E8(Menu_Intro* intro) {
    s32 titleStart = *(s16*)(gMenuSettings + 0x260);
    s32 titleDuration = *(s16*)(gMenuSettings + 0x262);
    s32 panelStart = *(s16*)(gMenuSettings + 0x264);
    s32 panelDuration = *(s16*)(gMenuSettings + 0x266);
    s32 panelDelay = *(s16*)(gMenuSettings + 0x268);
    s32 endFrame = panelDuration + panelStart + panelDelay * (intro->count - 1);
    if (endFrame < titleDuration + titleStart) {
        endFrame = titleDuration + titleStart;
    }
    intro->timer++;
    if (intro->timer > titleStart && intro->timer <= titleDuration + titleStart) {
        s32 elapsed = intro->timer - titleStart;
        f32 x = intro->screens[intro->cur]->search('Pmmwk02')->getBounds()->i.x;
        f32 offsetY = 200.0f * ((f32)(elapsed * elapsed) / (f32)(titleDuration * titleDuration));
        intro->screens[intro->cur]->search('Pmmwk02')->move(x, intro->y41c - offsetY);
        if (intro->cur < 2) {
            for (s32 part = 0; part < 13; part++) {
                intro->screens[intro->cur]->search(sIntroTitleTags[part])->setAlpha((u8)(intro->alphaTitle[part] * (1.0f - (f32)elapsed / (f32)titleDuration)));
            }
        }
    }
    if (intro->timer > panelStart && intro->timer <= panelDuration + panelStart + panelDelay * (intro->count - 1)) {
        for (s32 player = 0; player < intro->count; player++) {
            if (intro->timer >= panelStart + panelDelay * player) {
                s32 elapsed = intro->timer - (panelStart + panelDelay * player);
                f32 offsetY = 200.0f * ((f32)(elapsed * elapsed) / (f32)(panelDuration * panelDuration));
                f32 x = intro->screens[intro->cur]->search(sIntroPanelTags[player][2])->getBounds()->i.x;
                intro->screens[intro->cur]->search(sIntroPanelTags[player][2])->move(x, intro->y420 + offsetY);
                x = intro->screens[intro->cur]->search(sIntroOkTags[player][1])->getBounds()->i.x;
                intro->screens[intro->cur]->search(sIntroOkTags[player][1])->move(x, intro->y424 + offsetY);
                IntroFade(intro, sIntroPanelTags[player], 3, elapsed, panelDuration, 0x4d6);
                IntroFade(intro, sIntroOkTags[player], 2, elapsed, panelDuration, 0x4d9);
            }
        }
    }
    if (endFrame <= intro->timer) {
        intro->m4c2 = 0;
        intro->timer = 0x96;
        intro->m4c1 = 8;
    }
}

#pragma opt_lifetimes off
#pragma fp_contract off
extern "C" void fn_803B0978(Menu_Intro* p) {
    s32 end;
    s32 firstSq;
    s32 secondSq;
    s32 done;
    s32 first;
    s32 dist;
    s32 period;
    dist = *(s16*)(gMenuSettings + 0x256);
    first = *(s16*)(gMenuSettings + 0x252);
    s32 second = *(s16*)(gMenuSettings + 0x254);
    period = *(s16*)(gMenuSettings + 0x258);
    firstSq = first * first;
    secondSq = second * second;
    end = first + second;
    f32 span = lbl_80543428 + (f32)dist;
    done = 0;
    for (s32 i = 0; i < p->count; i++) {
        if (p->ready[i] == 0xff && (u8)Talk_TryFinish(i) != 0) {
            p->m460[i] = 0;
            f32 x = p->screens[p->cur]->search(sIntroPanelTags[i][2])->getBounds()->i.x;
            p->screens[p->cur]->search(sIntroPanelTags[i][2])->move(x, p->y420);
            p->ready[i] = fn_803A8DFC(p, i);
            PlayMenuSound(gSoundMgr, 0xb, -1);
        }
        if (p->ready[i] != 0xff) {
            if (p->m460[i] < end) {
                p->m460[i]++;
                if (p->m460[i] <= first) {
                    s32 t = p->m460[i];
                    f32 a = (f32)(t*t) / (f32)firstSq;
                    f32 x = p->screens[p->cur]->search(sIntroOkTags[i][1])->getBounds()->i.x;
                    p->screens[p->cur]->search(sIntroOkTags[i][1])->move(x, (p->y424 - lbl_80543428) + span*a);
                    x = p->screens[p->cur]->search(sIntroPanelTags[i][2])->getBounds()->i.x;
                    p->screens[p->cur]->search(sIntroPanelTags[i][2])->move(x, p->y420 + (f32)dist*a);
                    a = (f32)p->m460[i] / (f32)first;
                    IntroAppear(p, sIntroOkTags[i], a);
                } else if (p->m460[i] <= end) {
                    s32 t = end - p->m460[i];
                    f32 off = (f32)dist * ((f32)(t*t) / (f32)secondSq);
                    f32 x = p->screens[p->cur]->search(sIntroOkTags[i][1])->getBounds()->i.x;
                    p->screens[p->cur]->search(sIntroOkTags[i][1])->move(x, p->y424 + off);
                    x = p->screens[p->cur]->search(sIntroPanelTags[i][2])->getBounds()->i.x;
                    p->screens[p->cur]->search(sIntroPanelTags[i][2])->move(x, p->y420 + off);
                }
            }
            if (p->m460[i] == end) done++;
        } else {
            if (p->m460[i] < period) p->m460[i]++;
            else p->m460[i] = 0;
            f32 step = lbl_80543430/(f32)period;
            f32 elapsed = p->m460[i];
            f32 off = lbl_8054342C * JMASinShort((s16)(step*elapsed));
            f32 x = p->screens[p->cur]->search(sIntroPanelTags[i][2])->getBounds()->i.x;
            p->screens[p->cur]->search(sIntroPanelTags[i][2])->move(x, p->y420 + off);
        }
    }
    if (done == p->count) {
        p->timer = 0;
        for (s32 i = 0; i < p->count; i++) {
            p->m460[i] = 0;
        }
        p->m4c1 = 7;
    }
}
#pragma fp_contract reset
#pragma opt_lifetimes reset
#pragma opt_lifetimes off
// Bounce and fade the player ready panels, then start their messages before advancing the intro.
extern "C" void fn_803B0FD4(Menu_Intro* intro) {
    s32 animationEnd;
    s32 riseFrames;
    s32 fallFrames;
    s32 riseDistance;
    s32 fallFrame;
    f32 fallX;
    f32 riseOrOpacity;
    f32 riseX;
    intro->timer++;
    riseFrames = *(s16*)(gMenuSettings + INTRO_READY_RISE_FRAMES_OFFSET);
    fallFrames = *(s16*)(gMenuSettings + INTRO_READY_FALL_FRAMES_OFFSET);
    riseDistance = *(s16*)(gMenuSettings + INTRO_READY_RISE_DISTANCE_OFFSET);
    animationEnd = riseFrames + fallFrames;
    if (intro->timer <= animationEnd) {
        if (intro->timer <= riseFrames) {
            riseOrOpacity = (f32)riseDistance * ((f32)(intro->timer * intro->timer) / (f32)(riseFrames * riseFrames));
            for (s32 player = 0; player < intro->count; player++) {
                riseX = intro->screens[intro->cur]->search(lbl_804762D0[player].tag[1])->getBounds()->i.x;
                intro->screens[intro->cur]->search(lbl_804762D0[player].tag[1])->move(riseX, intro->y424 + riseOrOpacity);
            }
        } else if (intro->timer <= animationEnd) {
            fallFrame = intro->timer - riseFrames;
            f32 fallDistance = ((f32)riseDistance + 40.0f) * ((f32)(fallFrame * fallFrame) / (f32)(fallFrames * fallFrames));
            for (s32 player = 0; player < intro->count; player++) {
                fallX = intro->screens[intro->cur]->search(lbl_804762D0[player].tag[1])->getBounds()->i.x;
                intro->screens[intro->cur]->search(lbl_804762D0[player].tag[1])->move(fallX, (intro->y424 + (f32)riseDistance) - fallDistance);
                riseOrOpacity = 1.0f - (f32)(intro->timer - riseFrames) / (f32)fallFrames;
                IntroAppear(intro, lbl_804762D0[player].tag, riseOrOpacity);
            }
        }
    }
    if (intro->timer >= animationEnd) {
        if (intro->cur == 1) {
            if (intro->ready[0] == INTRO_READY_PENDING && fn_80389BF0(0, 0x103)) {
                intro->ready[0] = INTRO_READY_STARTED;
            }
            if (intro->ready[1] == INTRO_READY_PENDING && fn_80389BF0(1, 0x104)) {
                intro->ready[1] = INTRO_READY_STARTED;
            }
            if (intro->ready[2] == INTRO_READY_PENDING && fn_80389BF0(2, 0x105)) {
                intro->ready[2] = INTRO_READY_STARTED;
            }
            intro->ready[3] = INTRO_READY_STARTED;
        } else {
            if (intro->ready[0] == INTRO_READY_PENDING && fn_80389BF0(0, 0xde)) {
                intro->ready[0] = INTRO_READY_STARTED;
            }
            if (intro->ready[1] == INTRO_READY_PENDING && fn_80389BF0(1, 0xdf)) {
                intro->ready[1] = INTRO_READY_STARTED;
            }
            if (intro->ready[2] == INTRO_READY_PENDING && fn_80389BF0(2, 0xe0)) {
                intro->ready[2] = INTRO_READY_STARTED;
            }
            if (intro->ready[3] == INTRO_READY_PENDING && fn_80389BF0(3, 0xe1)) {
                intro->ready[3] = INTRO_READY_STARTED;
            }
        }
        if (intro->ready[0] == INTRO_READY_STARTED && intro->ready[1] == INTRO_READY_STARTED && intro->ready[2] == INTRO_READY_STARTED && intro->ready[3] == INTRO_READY_STARTED) {
            for (s32 player = 0; player < intro->count; player++) {
                intro->ready[player] = INTRO_READY_PENDING;
                intro->m460[player] = 0;
            }
            intro->m4c1 = INTRO_READY_NEXT_STATE;
        }
    }
}
#pragma fp_contract off
extern "C" void fn_803B14F8(Menu_Intro* p) {
    s32 end;
    s32 firstSq;
    s32 secondSq;
    s32 done;
    s32 first;
    s32 dist;
    s32 period;
    dist = *(s16*)(gMenuSettings + 0x256);
    first = *(s16*)(gMenuSettings + 0x252);
    s32 second = *(s16*)(gMenuSettings + 0x254);
    period = *(s16*)(gMenuSettings + 0x258);
    firstSq = first * first;
    secondSq = second * second;
    end = first + second;
    f32 span = lbl_80543428 + (f32)dist;
    done = 0;
    for (s32 i = 0; i < p->count; i++) {
        if (p->selected[i] == 0xff && (u8)Talk_TryFinish(i) != 0) {
            p->m460[i] = 0;
            f32 x = p->screens[p->cur]->search(sIntroPanelTags[i][2])->getBounds()->i.x;
            p->screens[p->cur]->search(sIntroPanelTags[i][2])->move(x, p->y420);
            p->selected[i] = fn_803A8DFC(p, i);
            PlayMenuSound(gSoundMgr, 0xb, -1);
        }
        if (p->selected[i] != 0xff) {
            if (p->m460[i] < end) {
                p->m460[i]++;
                if (p->m460[i] <= first) {
                    s32 t = p->m460[i];
                    f32 a = (f32)(t*t) / (f32)firstSq;
                    f32 x = p->screens[p->cur]->search(sIntroOkTags[i][1])->getBounds()->i.x;
                    p->screens[p->cur]->search(sIntroOkTags[i][1])->move(x, (p->y424 - lbl_80543428) + span*a);
                    x = p->screens[p->cur]->search(sIntroPanelTags[i][2])->getBounds()->i.x;
                    p->screens[p->cur]->search(sIntroPanelTags[i][2])->move(x, p->y420 + (f32)dist*a);
                    a = (f32)p->m460[i] / (f32)first;
                    IntroAppear(p, sIntroOkTags[i], a);
                } else if (p->m460[i] <= end) {
                    s32 t = end - p->m460[i];
                    f32 off = (f32)dist * ((f32)(t*t) / (f32)secondSq);
                    f32 x = p->screens[p->cur]->search(sIntroOkTags[i][1])->getBounds()->i.x;
                    p->screens[p->cur]->search(sIntroOkTags[i][1])->move(x, p->y424 + off);
                    x = p->screens[p->cur]->search(sIntroPanelTags[i][2])->getBounds()->i.x;
                    p->screens[p->cur]->search(sIntroPanelTags[i][2])->move(x, p->y420 + off);
                }
            }
            if (p->m460[i] == end) done++;
        } else {
            if (p->m460[i] < period) p->m460[i]++;
            else p->m460[i] = 0;
            f32 step = lbl_80543430/(f32)period;
            f32 elapsed = p->m460[i];
            f32 off = lbl_8054342C * JMASinShort((s16)(step*elapsed));
            f32 x = p->screens[p->cur]->search(sIntroPanelTags[i][2])->getBounds()->i.x;
            p->screens[p->cur]->search(sIntroPanelTags[i][2])->move(x, p->y420 + off);
        }
    }
    if (done == p->count) {
        p->timer = 0;
        for (s32 i = 0; i < p->count; i++) {
            p->ready[i] = 0xff;
            p->m460[i] = 0;
        }
        p->m4c1 = 4;
    }
}

extern "C" void fn_803B1B60(Menu_Intro* p) {
    s32 start1;
    s32 start2;
    s32 a;
    s32 t;
    s32 b;
    s32 c;
    s32 start1b;
    s32 end2;
    s32 e;
    s32 f;
    s32 g;
    s32 start2b;
    f32 value;
    if (p->timer > 0) {
        p->timer--;
    }
    t = p->timer;
    a = *(s16*)(gMenuSettings + 0x244);
    s32 d = *(s16*)(gMenuSettings + 0x24a);
    b = *(s16*)(gMenuSettings + 0x246);
    c = *(s16*)(gMenuSettings + 0x248);
    e = *(s16*)(gMenuSettings + 0x24c);
    f = *(s16*)(gMenuSettings + 0x24e);
    g = *(s16*)(gMenuSettings + 0x250);
    start1 = 0x96 - a;
    end2 = 0x96 - d;
    start2 = end2 - a;
    start1b = start1 - b;
    start2b = start2 - b;

    if (t == 0) {
        if (p->cur == 1) {
            if (p->selected[0] == 0xff && fn_80389BF0(0, 0x106)) {
                p->selected[0] = 1;
            }
            if (p->selected[1] == 0xff && fn_80389BF0(1, 0x107)) {
                p->selected[1] = 1;
            }
            if (p->selected[2] == 0xff && fn_80389BF0(2, 0x108)) {
                p->selected[2] = 1;
            }
            p->selected[3] = 1;
        } else {
            if (p->selected[0] == 0xff && fn_80389BF0(0, 0xe2)) {
                p->selected[0] = 1;
            }
            if (p->selected[1] == 0xff && fn_80389BF0(1, 0xe3)) {
                p->selected[1] = 1;
            }
            if (p->selected[2] == 0xff && fn_80389BF0(2, 0xe4)) {
                p->selected[2] = 1;
            }
            if (p->selected[3] == 0xff && fn_80389BF0(3, 0xe5)) {
                p->selected[3] = 1;
            }
        }
        if (p->selected[0] == 1 && p->selected[1] == 1 && p->selected[2] == 1 && p->selected[0] == 1) {
            for (s32 i = 0; i < p->count; i++) {
                p->selected[i] = 0xff;
                p->m460[i] = 0;
            }
            p->timer = 0x96;
            p->m4c1 = 3;
        }
    } else {
        if (t >= start1) {
            f32 x = p->screens[p->cur]->search('Pmmwk02')->getBounds()->i.x;
            p->screens[p->cur]->search('Pmmwk02')->move(x, (p->y41c - 200.0f) + (200.0f + (f32)c) * (1.0f - (f32)((t - start1) * (t - start1)) / (f32)(a * a)));
            value = 1.0f - (f32)(p->timer - start1) / (f32)a;
            IntroSetAlphasC(p, sIntroTitleTags, p->alphaTitle, 13, value);
        } else if (t >= start1b) {
            f32 x = p->screens[p->cur]->search('Pmmwk02')->getBounds()->i.x;
            p->screens[p->cur]->search('Pmmwk02')->move(x, p->y41c + (f32)c * ((f32)((t - start1b) * (t - start1b)) / (f32)(b * b)));
        }
        if (p->timer <= end2) {
            if (p->timer >= start2) {
                f32 x;
                f32 fade;
                s32 dt = p->timer - start2;
                f32 off = (40.0f + (f32)g) * (1.0f - (f32)(dt * dt) / (f32)(e * e));
                for (s32 i = 0; i < p->count; i++) {
                    x = p->screens[p->cur]->search(sIntroPanelTags[i][2])->getBounds()->i.x;
                    p->screens[p->cur]->search(sIntroPanelTags[i][2])->move(x, IntroPanelY(p, off));
                    fade = 1.0f - (f32)(p->timer - start2) / (f32)e;
                    IntroApplyAlpha(p, sIntroPanelTags[i], p->alpha3, 3, fade);
                }
            } else if (p->timer >= start2b) {
                s32 dt = p->timer - start2b;
                f32 off = (f32)g * ((f32)(dt * dt) / (f32)(f * f));
                for (s32 i = 0; i < p->count; i++) {
                    value = p->screens[p->cur]->search(sIntroPanelTags[i][2])->getBounds()->i.x;
                    p->screens[p->cur]->search(sIntroPanelTags[i][2])->move(value, p->y420 + off);
                }
            }
        }
    }
}
#pragma fp_contract reset
#pragma opt_lifetimes reset
extern const f32 lbl_80476368[];
extern const f32 lbl_80476378[];
extern const f32 lbl_80543434;
extern const f32 lbl_80543438;
extern const f32 lbl_8054343C;
static inline s32 findMenuEmitter(const void* self) {
    for(s32 i=0;i<30;++i) if(((Menu_Main*)self)->emitters[i]==0) return i;
    return -1;
}
static inline void spawnMenuEmitter(void* self,u32 kind,f32 scale) {
    s32 slot=findMenuEmitter((const Menu_Main*)self);
    if(slot!=-1) {
        FVec3 pos(lbl_8054343C+((Menu_Main*)self)->position.x,lbl_8054343C+((Menu_Main*)self)->position.y,lbl_805433C8);
        ((Menu_Main*)self)->emitters[slot]=(EffHandle*)SpawnParticleEffect(0,&pos,kind,0,0,0,0,1,scale);
        ((Menu_Main*)self)->emitters[slot]->flags |= 0x40;
    }
}
#pragma opt_common_subs off
extern "C" void fn_803B236C(void* this_) {
    Menu_Main* menu=(Menu_Main*)this_;
    u8* self=(u8*)menu;
    s32 arr[4];
    if(*(s16*)(self+0x458)<=0) {
        s32 cnt=0;
        if(self[0x4c8]!=0) {
            s32* out=arr;
            s32 n=self[0x4c8]+1;
            for(s32 k=0;k<n;k++) {
                if(k!=*(s16*)(self+0x45c)) { *out++=k;cnt++; }
            }
            s32 idx=(s32)((f32)cnt*gGameContext->rnd.get_ufloat_1());
            *(s16*)(self+0x45c)=self[0x4ac+arr[idx]];
        } else *(s16*)(self+0x45c)=self[0x4ac];
        cnt=0;
        s32* out=arr;
        for(s32 k=0;k<4;k++) {
            if(k!=*(s16*)(self+0x45e)) { *out++=k;cnt++; }
        }
        s32 idx=(s32)((f32)cnt*gGameContext->rnd.get_ufloat_1());
        *(s16*)(self+0x45e)=arr[idx];
        *(f32*)(self+0x244)=lbl_80543434*gGameContext->rnd.get_ufloat_1()+lbl_80476368[*(s16*)(self+0x45e)];
        *(f32*)(self+0x248)=lbl_80543434*gGameContext->rnd.get_ufloat_1()+lbl_80476378[*(s16*)(self+0x45e)];
        f32 scale=lbl_805433E8*gGameContext->rnd.get_ufloat_1()+lbl_80543438;
        { s32 slot=findMenuEmitter(menu);
    if(slot!=-1) {
        FVec3 pos(lbl_8054343C+menu->position.x,lbl_8054343C+menu->position.y,lbl_805433C8);
        menu->emitters[slot]=(EffHandle*)SpawnParticleEffect(0,&pos,0x56c,0,0,0,0,1,scale);
        menu->emitters[slot]->flags|=0x40;
    }
}
        switch(*(s16*)(self+0x45c)) {
        case 0: { s32 slot=findMenuEmitter(menu);
    if(slot!=-1) {
        FVec3 pos(lbl_8054343C+menu->position.x,lbl_8054343C+menu->position.y,lbl_805433C8);
        menu->emitters[slot]=(EffHandle*)SpawnParticleEffect(0,&pos,0x56e,0,0,0,0,1,scale);
        menu->emitters[slot]->flags|=0x40;
    }
}break;
        case 1: { s32 slot=findMenuEmitter(menu);
    if(slot!=-1) {
        FVec3 pos(lbl_8054343C+menu->position.x,lbl_8054343C+menu->position.y,lbl_805433C8);
        menu->emitters[slot]=(EffHandle*)SpawnParticleEffect(0,&pos,0x570,0,0,0,0,1,scale);
        menu->emitters[slot]->flags|=0x40;
    }
}break;
        case 2: { s32 slot=findMenuEmitter(menu);
    if(slot!=-1) {
        FVec3 pos(lbl_8054343C+menu->position.x,lbl_8054343C+menu->position.y,lbl_805433C8);
        menu->emitters[slot]=(EffHandle*)SpawnParticleEffect(0,&pos,0x56d,0,0,0,0,1,scale);
        menu->emitters[slot]->flags|=0x40;
    }
}break;
        case 3: { s32 slot=findMenuEmitter(menu);
    if(slot!=-1) {
        FVec3 pos(lbl_8054343C+menu->position.x,lbl_8054343C+menu->position.y,lbl_805433C8);
        menu->emitters[slot]=(EffHandle*)SpawnParticleEffect(0,&pos,0x56f,0,0,0,0,1,scale);
        menu->emitters[slot]->flags|=0x40;
    }
}break;
        default:{ s32 slot=findMenuEmitter(menu);
    if(slot!=-1) {
        FVec3 pos(lbl_8054343C+menu->position.x,lbl_8054343C+menu->position.y,lbl_805433C8);
        menu->emitters[slot]=(EffHandle*)SpawnParticleEffect(0,&pos,0x571,0,0,0,0,1,scale);
        menu->emitters[slot]->flags|=0x40;
    }
}break;
        }
        u32 msg=0x30029;
        (*(MsgSinkObj2**)(self+0x184))->send(&msg);
        for(s32 i=0;i<10;i++) {
            if(menu->countdown[i]==-1) {
                menu->positions[i].x=menu->position.x;
                menu->positions[i].y=menu->position.y;
                menu->positions[i].z=menu->position.z;
                menu->countdown[i]=0x3a;
                break;
            }
        }
        if(*(s16*)(self+0x45a)<=0) {
            *(s16*)(self+0x458)=*(s16*)(gMenuSettings+0x50);
            *(s16*)(self+0x45a)=(gGameContext->rnd.get_ufloat_1()*(f32)*(s16*)(gMenuSettings+0x52));
        } else {
            *(s16*)(self+0x458)=20;
            (*(s16*)(self+0x45a))--;
        }
    } else (*(s16*)(self+0x458))--;
}
#pragma opt_common_subs reset
struct PFlag {
    u8 v;
};

struct Menu_803B2FB0 {
    u8 pad0[0x174];
    MsgSinkObj* sinks[4];       // 0x174
    u8 pad184[0x2f0 - 0x184];
    u8 icons[4][0xc];           // 0x2f0
    u8 pad320[0x3c0 - 0x320];
    s32 state[4];               // 0x3c0
    u8 pad3d0[0x454 - 0x3d0];
    s32 count;                  // 0x454
    u8 pad458[0x4b0 - 0x458];
    PFlag flags[4];             // 0x4b0
    u8 order[4];                // 0x4b4
};

extern "C" void fn_803B2FB0(Menu_803B2FB0* p) {
    s32 i;
    for (i = 0; i < p->count; i++) {
        if (Pad_GetHeldButtons(gPadState, PlayerIndexToPadChannel(i), 0x40) != 0) {
            if (!((p->flags[i].v >> 1) & 1)) {
                u8 cnt = 0;
                for (s32 k = 0; k < p->count; k++) {
                    if (p->order[k] != 0xff) {
                        cnt++;
                    }
                }
                p->order[cnt] = i;
                PlayMenuSound(gSoundMgr, 0x1e, -1);
                p->flags[i].v |= 2;
                if (p->state[i] == 0xe7) {
                    u32 msg = 0x10008;
                    p->sinks[i]->send(&msg);
                }
            }
        } else if ((p->flags[i].v >> 1) & 1) {
            for (s32 j = 0; j < p->count; j++) {
                if (p->order[j] == (u8)i) {
                    if (j < p->count - 1) {
                        for (s32 k = j; k < p->count - 1; k++) {
                            p->order[k] = p->order[k + 1];
                        }
                    }
                    p->order[p->count - 1] = 0xff;
                }
            }
            p->flags[i].v &= ~2;
        }
    }
    for (s32 k = 0; k < p->count; k++) {
        if (p->order[k] != 0xff) {
            ScreenEffects_Start(*(void**)((u8*)gGraphicsMgr + 0x30), 0, p->icons[p->order[k]], 5);
        }
    }
}

struct VPane_803B31AC {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void setAlpha(u8 a);
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4C();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5C();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6C();
    virtual void v70();
    virtual void v74();
    virtual void v78();
    virtual void v7C();
    virtual void v80();
    virtual void v84();
    virtual void v88();
    virtual void v8C();
    virtual void v90();
    virtual void v94();
    virtual void v98();
    virtual void v9C();
    virtual void vA0();
    virtual void vA4();
    virtual void vA8();
    virtual void vAC();
    virtual void vB0();
    virtual void vB4();
    virtual void vB8();
    virtual void vBC();
    virtual void vC0();
    virtual void vC4();
    virtual void vC8();
    virtual void vCC();
    virtual void vD0();
    virtual void vD4();
    virtual void vD8();
    virtual void vDC();
    virtual void vE0();
    virtual void vE4();
    virtual void vE8();
    virtual void drawRect(s32 a, s32 b, s32 c, f32 x, f32 y, f32 w, f32 h);
};

extern u8 gGameSharedState[];

extern "C" void fn_803B31AC(void* this_) {
    char* p = (char*)this_;
    s32 mode = *(s32*)(gGameSharedState + SHARED_STAGE);
    if ((mode == 0 && *(s32*)(gGameSharedState + SHARED_STAGE_PART) == 2)
        || (mode == 1 && *(s32*)(gGameSharedState + SHARED_STAGE_PART) == 2)
        || (mode == 2 && *(s32*)(gGameSharedState + SHARED_STAGE_PART) == 2)
        || (mode == 3 && *(s32*)(gGameSharedState + SHARED_STAGE_PART) == 2)
        || (mode == 4 && *(s32*)(gGameSharedState + SHARED_STAGE_PART) == 2)
        || (mode == 5 && *(s32*)(gGameSharedState + SHARED_STAGE_PART) == 2)
        || (mode == 6 && *(s32*)(gGameSharedState + SHARED_STAGE_PART) == 2)
        || (mode == 7 && *(s32*)(gGameSharedState + SHARED_STAGE_PART) == 1)
        || (mode == 8 && *(s32*)(gGameSharedState + SHARED_STAGE_PART) == 3)
        || (mode == 10 && *(s32*)(gGameSharedState + SHARED_STAGE_PART) == 2)
        || *(u8*)(gGameSharedState + SHARED_STATE_OFFSET(0x237)) == 8) {
        return;
    }
    Graphics_SetOrthoPort(gGraphicsMgr);
    (*(VPane_803B31AC**)(p + 0x170))->setAlpha(*(u8*)(p + 0x4c2));
    (*(VPane_803B31AC**)(p + 0x170))->drawRect(0, 0, 0, lbl_805433C8, lbl_805433C8, lbl_805433D8, lbl_805433DC);
}

// Does nothing: for each of the eight kinds it loops over the entries counted at +0x454 with an empty body
// (the retail build compiled out whatever these loops did).
extern "C" void fn_803B3358(void* self, u32 kind) {
    switch (kind) {
    case 0:
        for (s32 i = 0; i < *(s32*)((u8*)self + 0x454); i++) {
        }
        break;
    case 1:
        for (s32 i = 0; i < *(s32*)((u8*)self + 0x454); i++) {
        }
        break;
    case 2:
        for (s32 i = 0; i < *(s32*)((u8*)self + 0x454); i++) {
        }
        break;
    case 3:
        for (s32 i = 0; i < *(s32*)((u8*)self + 0x454); i++) {
        }
        break;
    case 4:
        for (s32 i = 0; i < *(s32*)((u8*)self + 0x454); i++) {
        }
        break;
    case 5:
        for (s32 i = 0; i < *(s32*)((u8*)self + 0x454); i++) {
        }
        break;
    case 6:
        for (s32 i = 0; i < *(s32*)((u8*)self + 0x454); i++) {
        }
        break;
    case 7:
        for (s32 i = 0; i < *(s32*)((u8*)self + 0x454); i++) {
        }
        break;
    }
}

// Leftover per-kind loops over the object's entry list. The loop bodies were removed in
// retail (most likely debug output), so the function does nothing but count up.
extern "C" void fn_803B35F8(void* this_, u32 kind) {
    u8* self = (u8*)this_;
    switch (kind) {
    case 0:
        for (s32 i = 0; i < *(s32*)(self + 0x454); i++) {
        }
        break;
    case 1:
        for (s32 i = 0; i < *(s32*)(self + 0x454); i++) {
        }
        break;
    case 2:
        for (s32 i = 0; i < *(s32*)(self + 0x454); i++) {
        }
        break;
    case 3:
        for (s32 i = 0; i < *(s32*)(self + 0x454); i++) {
        }
        break;
    case 4:
        for (s32 i = 0; i < *(s32*)(self + 0x454); i++) {
        }
        break;
    case 5:
        for (s32 i = 0; i < *(s32*)(self + 0x454); i++) {
        }
        break;
    case 6:
        for (s32 i = 0; i < *(s32*)(self + 0x454); i++) {
        }
        break;
    case 7:
        for (s32 i = 0; i < *(s32*)(self + 0x454); i++) {
        }
        break;
    case 8:
        for (s32 i = 0; i < *(s32*)(self + 0x454); i++) {
        }
        break;
    }
}

extern "C" void fn_803B38E8(u8* p) {
    f32 f31;
    u8* src;
    u8* dst;
    int i;

    *(void**)(p + 0x30) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x00005072616e3132ULL);
    *(void**)(p + 0x34) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x00005072616e3232ULL);
    f31 = getBounds__7J2DPaneFv(*(void**)(p + 0x30))[1];
    *(f32*)(p + 0x42c) = getBounds__7J2DPaneFv(((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x4e64617461723031ULL))[1] - f31;
    f31 = getBounds__7J2DPaneFv(*(void**)(p + 0x30))[1];
    *(f32*)(p + 0x430) = getBounds__7J2DPaneFv(((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x4e64617461723231ULL))[1] - f31;
    *(void**)(p + 0x40) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x00005072616e3131ULL);
    *(void**)(p + 0x44) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x00005072616e3231ULL);
    for (i = 0; i < 2; i++) {
        src = *(u8**)(p + 0x40 + i * 4);
        dst = p + 0x46c + i * 16;
        dst[0] = src[0x150];
        dst[1] = src[0x151];
        dst[2] = src[0x152];
        dst[3] = src[0x153];
        dst[4] = src[0x154];
        dst[5] = src[0x155];
        dst[6] = src[0x156];
        dst[7] = src[0x157];
        dst[8] = src[0x158];
        dst[9] = src[0x159];
        dst[10] = src[0x15a];
        dst[11] = src[0x15b];
        dst[12] = src[0x15c];
        dst[13] = src[0x15d];
        dst[14] = src[0x15e];
        dst[15] = src[0x15f];
    }
    *(void**)(p + 0x50) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x4e64617461723031ULL);
    *(void**)(p + 0x54) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x4e64617461723132ULL);
    *(void**)(p + 0x60) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x4e64617461723231ULL);
    *(void**)(p + 0x64) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x4e64617461723232ULL);
    *(void**)(p + 0xa8) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f72653131ULL);
    *(void**)(p + 0xb8) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f72653132ULL);
    *(void**)(p + 0xc8) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f72653133ULL);
    *(void**)(p + 0xd8) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f72653134ULL);
    *(void**)(p + 0xe8) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f72653135ULL);
    *(void**)(p + 0xf8) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f726b3131ULL);
    *(void**)(p + 0x108) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f726b3132ULL);
    *(void**)(p + 0x118) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f726b3133ULL);
    *(void**)(p + 0x128) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f726b3134ULL);
    *(void**)(p + 0x138) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f726b3135ULL);
    *(void**)(p + 0xac) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f72653231ULL);
    *(void**)(p + 0xbc) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f72653232ULL);
    *(void**)(p + 0xcc) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f72653233ULL);
    *(void**)(p + 0xdc) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f72653234ULL);
    *(void**)(p + 0xec) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f72653235ULL);
    *(void**)(p + 0xfc) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f726b3231ULL);
    *(void**)(p + 0x10c) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f726b3232ULL);
    *(void**)(p + 0x11c) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f726b3233ULL);
    *(void**)(p + 0x12c) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f726b3234ULL);
    *(void**)(p + 0x13c) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f726b3235ULL);
    *(void**)(p + 0x148) = ((Scr_803B1B60**)(p + 4))[*(s32*)(p + 0x450)]->v3C(0x00506c7465737431ULL);
    *(void**)(p + 0x14c) = ((Scr_803B1B60**)(p + 4))[*(s32*)(p + 0x450)]->v3C(0x00506c7477737432ULL);
    *(void**)(p + 0x158) = ((Scr_803B1B60**)(p + 4))[*(s32*)(p + 0x450)]->v3C(0x0050727073743031ULL);
    *(void**)(p + 0x15c) = ((Scr_803B1B60**)(p + 4))[*(s32*)(p + 0x450)]->v3C(0x0050727073743032ULL);
    *(void**)(p + 0x168) = ((Scr_803B1B60**)(p + 4))[*(s32*)(p + 0x450)]->v3C(0x004e646174613035ULL);
    *(void**)(p + 0x16c) = ((Scr_803B1B60*)*(void**)(p + 0x1c))->v3C(0x005072736c746267ULL);
    for (i = 0; i < 2; i++) {
        u8* q = p + i * 4;
        ((PaneVt_803B38E8*)*(void**)(q + 0xa8))->v9C(*(s32*)((u8*)gMsgMgr + MSG_MGR_FONT));
        ((PaneVt_803B38E8*)*(void**)(q + 0xb8))->v9C(*(s32*)((u8*)gMsgMgr + MSG_MGR_FONT));
        ((PaneVt_803B38E8*)*(void**)(q + 0xc8))->v9C(*(s32*)((u8*)gMsgMgr + MSG_MGR_FONT));
        ((PaneVt_803B38E8*)*(void**)(q + 0xd8))->v9C(*(s32*)((u8*)gMsgMgr + MSG_MGR_FONT));
        ((PaneVt_803B38E8*)*(void**)(q + 0xe8))->v9C(*(s32*)((u8*)gMsgMgr + MSG_MGR_FONT));
        ((PaneVt_803B38E8*)*(void**)(q + 0xf8))->v9C(*(s32*)((u8*)gMsgMgr + MSG_MGR_FONT));
        ((PaneVt_803B38E8*)*(void**)(q + 0x108))->v9C(*(s32*)((u8*)gMsgMgr + MSG_MGR_FONT));
        ((PaneVt_803B38E8*)*(void**)(q + 0x118))->v9C(*(s32*)((u8*)gMsgMgr + MSG_MGR_FONT));
        ((PaneVt_803B38E8*)*(void**)(q + 0x128))->v9C(*(s32*)((u8*)gMsgMgr + MSG_MGR_FONT));
        ((PaneVt_803B38E8*)*(void**)(q + 0x138))->v9C(*(s32*)((u8*)gMsgMgr + MSG_MGR_FONT));
        ((u8*)*(void**)(q + 0xa8))[0xb0] = 0;
        ((u8*)*(void**)(q + 0xb8))[0xb0] = 0;
        ((u8*)*(void**)(q + 0xc8))[0xb0] = 0;
        ((u8*)*(void**)(q + 0xd8))[0xb0] = 0;
        ((u8*)*(void**)(q + 0xf8))[0xb0] = 0;
        ((u8*)*(void**)(q + 0x108))[0xb0] = 0;
        ((u8*)*(void**)(q + 0x118))[0xb0] = 0;
        ((u8*)*(void**)(q + 0x128))[0xb0] = 0;
        ((u8*)*(void**)(q + 0x30))[0xb0] = 0;
        ((u8*)*(void**)(q + 0x50))[0xb0] = 0;
        ((u8*)*(void**)(q + 0x60))[0xb0] = 0;
        ((u8*)*(void**)(q + 0x148))[0xb0] = 0;
    }
}

extern "C" void FormatMessageAndMeasure(char* a, s32 b, int c, int d, int e);

extern "C" void fn_803B42C0(u8* p) {
    Menu_Intro* m;
    f32 f31;
    u8* src;
    u8* dst;
    int i;

    *(void**)(p + 0x30) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x00005072616e3132ULL);
    *(void**)(p + 0x34) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x00005072616e3232ULL);
    *(void**)(p + 0x38) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x00005072616e3332ULL);
    f31 = getBounds__7J2DPaneFv(*(void**)(p + 0x30))[1];
    *(f32*)(p + 0x42c) = getBounds__7J2DPaneFv(((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x4e64617461723031ULL))[1] - f31;
    f31 = getBounds__7J2DPaneFv(*(void**)(p + 0x30))[1];
    *(f32*)(p + 0x430) = getBounds__7J2DPaneFv(((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x4e64617461723231ULL))[1] - f31;
    *(void**)(p + 0x40) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x00005072616e3131ULL);
    *(void**)(p + 0x44) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x00005072616e3231ULL);
    *(void**)(p + 0x48) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x00005072616e3331ULL);
    for (i = 0; i < 3; i++) {
        src = *(u8**)(p + 0x40 + i * 4);
        dst = p + 0x46c + i * 16;
        dst[0] = src[0x150];
        dst[1] = src[0x151];
        dst[2] = src[0x152];
        dst[3] = src[0x153];
        dst[4] = src[0x154];
        dst[5] = src[0x155];
        dst[6] = src[0x156];
        dst[7] = src[0x157];
        dst[8] = src[0x158];
        dst[9] = src[0x159];
        dst[10] = src[0x15a];
        dst[11] = src[0x15b];
        dst[12] = src[0x15c];
        dst[13] = src[0x15d];
        dst[14] = src[0x15e];
        dst[15] = src[0x15f];
    }
    *(void**)(p + 0x50) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x4e64617461723031ULL);
    *(void**)(p + 0x54) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x4e64617461723132ULL);
    *(void**)(p + 0x58) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x4e64617461723133ULL);
    *(void**)(p + 0x60) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x4e64617461723231ULL);
    *(void**)(p + 0x64) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x4e64617461723232ULL);
    *(void**)(p + 0x68) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x4e64617461723233ULL);
    *(void**)(p + 0xa8) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f72653131ULL);
    *(void**)(p + 0xb8) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f72653132ULL);
    *(void**)(p + 0xc8) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f72653133ULL);
    *(void**)(p + 0xd8) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f72653134ULL);
    *(void**)(p + 0xe8) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f72653135ULL);
    *(void**)(p + 0xf8) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f726b3131ULL);
    *(void**)(p + 0x108) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f726b3132ULL);
    *(void**)(p + 0x118) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f726b3133ULL);
    *(void**)(p + 0x128) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f726b3134ULL);
    *(void**)(p + 0x138) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f726b3135ULL);
    *(void**)(p + 0xac) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f72653231ULL);
    *(void**)(p + 0xbc) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f72653232ULL);
    *(void**)(p + 0xcc) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f72653233ULL);
    *(void**)(p + 0xdc) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f72653234ULL);
    *(void**)(p + 0xec) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f72653235ULL);
    *(void**)(p + 0xfc) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f726b3231ULL);
    *(void**)(p + 0x10c) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f726b3232ULL);
    *(void**)(p + 0x11c) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f726b3233ULL);
    *(void**)(p + 0x12c) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f726b3234ULL);
    *(void**)(p + 0x13c) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f726b3235ULL);
    *(void**)(p + 0xb0) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f72653331ULL);
    *(void**)(p + 0xc0) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f72653332ULL);
    *(void**)(p + 0xd0) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f72653333ULL);
    *(void**)(p + 0xe0) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f72653334ULL);
    *(void**)(p + 0xf0) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f72653335ULL);
    *(void**)(p + 0x100) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f726b3331ULL);
    *(void**)(p + 0x110) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f726b3332ULL);
    *(void**)(p + 0x120) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f726b3333ULL);
    *(void**)(p + 0x130) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f726b3334ULL);
    *(void**)(p + 0x140) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f726b3335ULL);
    *(void**)(p + 0x148) = ((Scr_803B1B60**)(p + 4))[*(s32*)(p + 0x450)]->v3C(0x00506c7465737431ULL);
    *(void**)(p + 0x14c) = ((Scr_803B1B60**)(p + 4))[*(s32*)(p + 0x450)]->v3C(0x00506c7477737432ULL);
    *(void**)(p + 0x150) = ((Scr_803B1B60**)(p + 4))[*(s32*)(p + 0x450)]->v3C(0x00506c7465737433ULL);
    *(void**)(p + 0x158) = ((Scr_803B1B60**)(p + 4))[*(s32*)(p + 0x450)]->v3C(0x0050727073743031ULL);
    *(void**)(p + 0x15c) = ((Scr_803B1B60**)(p + 4))[*(s32*)(p + 0x450)]->v3C(0x0050727073743032ULL);
    *(void**)(p + 0x160) = ((Scr_803B1B60**)(p + 4))[*(s32*)(p + 0x450)]->v3C(0x0050727073743033ULL);
    *(void**)(p + 0x168) = ((Scr_803B1B60**)(p + 4))[*(s32*)(p + 0x450)]->v3C(0x004e646174613035ULL);
    *(void**)(p + 0x16c) = ((Scr_803B1B60*)*(void**)(p + 0x1c))->v3C(0x005072736c746267ULL);
    for (i = 0; i < 3; i++) {
        u8* q = p + i * 4;
        ((PaneVt_803B38E8*)*(void**)(q + 0xa8))->v9C(*(s32*)((u8*)gMsgMgr + MSG_MGR_FONT));
        ((PaneVt_803B38E8*)*(void**)(q + 0xb8))->v9C(*(s32*)((u8*)gMsgMgr + MSG_MGR_FONT));
        ((PaneVt_803B38E8*)*(void**)(q + 0xc8))->v9C(*(s32*)((u8*)gMsgMgr + MSG_MGR_FONT));
        ((PaneVt_803B38E8*)*(void**)(q + 0xd8))->v9C(*(s32*)((u8*)gMsgMgr + MSG_MGR_FONT));
        ((PaneVt_803B38E8*)*(void**)(q + 0xe8))->v9C(*(s32*)((u8*)gMsgMgr + MSG_MGR_FONT));
        ((PaneVt_803B38E8*)*(void**)(q + 0xf8))->v9C(*(s32*)((u8*)gMsgMgr + MSG_MGR_FONT));
        ((PaneVt_803B38E8*)*(void**)(q + 0x108))->v9C(*(s32*)((u8*)gMsgMgr + MSG_MGR_FONT));
        ((PaneVt_803B38E8*)*(void**)(q + 0x118))->v9C(*(s32*)((u8*)gMsgMgr + MSG_MGR_FONT));
        ((PaneVt_803B38E8*)*(void**)(q + 0x128))->v9C(*(s32*)((u8*)gMsgMgr + MSG_MGR_FONT));
        ((PaneVt_803B38E8*)*(void**)(q + 0x138))->v9C(*(s32*)((u8*)gMsgMgr + MSG_MGR_FONT));
        ((u8*)*(void**)(q + 0xa8))[0xb0] = 0;
        ((u8*)*(void**)(q + 0xb8))[0xb0] = 0;
        ((u8*)*(void**)(q + 0xc8))[0xb0] = 0;
        ((u8*)*(void**)(q + 0xd8))[0xb0] = 0;
        ((u8*)*(void**)(q + 0xf8))[0xb0] = 0;
        ((u8*)*(void**)(q + 0x108))[0xb0] = 0;
        ((u8*)*(void**)(q + 0x118))[0xb0] = 0;
        ((u8*)*(void**)(q + 0x128))[0xb0] = 0;
        ((u8*)*(void**)(q + 0x30))[0xb0] = 0;
        ((u8*)*(void**)(q + 0x50))[0xb0] = 0;
        ((u8*)*(void**)(q + 0x60))[0xb0] = 0;
        ((u8*)*(void**)(q + 0x148))[0xb0] = 0;
    }
    {
        s32 font = *(s32*)((u8*)gMsgMgr + MSG_MGR_FONT);
        ((PaneVt_803B38E8*)((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x0000546d6d743032ULL))->v9C(font);
    }
    {
        s32 font = *(s32*)((u8*)gMsgMgr + MSG_MGR_FONT);
        ((PaneVt_803B38E8*)((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x0000546d6d743031ULL))->v9C(font);
    }
    FORMAT_PANE_MESSAGE(((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x0000546d6d743032ULL), 0xdd);
    FORMAT_PANE_MESSAGE(((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x0000546d6d743031ULL), 0xdd);
    m = (Menu_Intro*)p;
    for (i = 0; i < 13; i++) {
        m->alphaTitle[i] = m->screens[m->cur]->search(sIntroTitleTags[i])->getAlpha();
    }
    m->y41c = m->screens[m->cur]->search(0x00506d6d776b3032ULL)->getBounds()->i.y;
    for (i = 0; i < 3; i++) {
        m->alpha3[i] = m->screens[m->cur]->search(sIntroPanelTags[0][i])->getAlpha();
    }
    m->y420 = m->screens[m->cur]->search(0x5031616762623032ULL)->getBounds()->i.y;
    for (i = 0; i < 2; i++) {
        m->alpha[i] = m->screens[m->cur]->search(sIntroOkTags[0][i])->getAlpha();
    }
    m->y424 = m->screens[m->cur]->search(0x000050316f6b3032ULL)->getBounds()->i.y;
    *(f32*)(p + 0x428) = m->screens[m->cur]->search(0x0050316167623031ULL)->getBounds()->i.y;
    m->screens[m->cur]->search(0x004e646174613032ULL)->hide();
    m->screens[m->cur]->search(0x004e646174613031ULL)->hide();
    m->screens[m->cur]->search(0x00506d6d776b3032ULL)->hide();
}

extern "C" void fn_803B5378(u8* p) {
    Menu_Intro* m;
    f32 f31;
    u8* src;
    u8* dst;
    int i;

    *(void**)(p + 0x30) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x00005072616e3132ULL);
    *(void**)(p + 0x34) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x00005072616e3232ULL);
    *(void**)(p + 0x38) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x00005072616e3332ULL);
    *(void**)(p + 0x3c) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x00005072616e3432ULL);
    f31 = getBounds__7J2DPaneFv(*(void**)(p + 0x30))[1];
    *(f32*)(p + 0x42c) = getBounds__7J2DPaneFv(((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x4e64617461723031ULL))[1] - f31;
    f31 = getBounds__7J2DPaneFv(*(void**)(p + 0x30))[1];
    *(f32*)(p + 0x430) = getBounds__7J2DPaneFv(((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x4e64617461723231ULL))[1] - f31;
    *(void**)(p + 0x40) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x00005072616e3131ULL);
    *(void**)(p + 0x44) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x00005072616e3231ULL);
    *(void**)(p + 0x48) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x00005072616e3331ULL);
    *(void**)(p + 0x4c) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x00005072616e3431ULL);
    for (i = 0; i < 4; i++) {
        src = *(u8**)(p + 0x40 + i * 4);
        dst = p + 0x46c + i * 16;
        dst[0] = src[0x150];
        dst[1] = src[0x151];
        dst[2] = src[0x152];
        dst[3] = src[0x153];
        dst[4] = src[0x154];
        dst[5] = src[0x155];
        dst[6] = src[0x156];
        dst[7] = src[0x157];
        dst[8] = src[0x158];
        dst[9] = src[0x159];
        dst[10] = src[0x15a];
        dst[11] = src[0x15b];
        dst[12] = src[0x15c];
        dst[13] = src[0x15d];
        dst[14] = src[0x15e];
        dst[15] = src[0x15f];
    }
    *(void**)(p + 0x50) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x4e64617461723031ULL);
    *(void**)(p + 0x54) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x4e64617461723132ULL);
    *(void**)(p + 0x58) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x4e64617461723133ULL);
    *(void**)(p + 0x5c) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x4e64617461723134ULL);
    *(void**)(p + 0x60) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x4e64617461723231ULL);
    *(void**)(p + 0x64) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x4e64617461723232ULL);
    *(void**)(p + 0x68) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x4e64617461723233ULL);
    *(void**)(p + 0x6c) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x4e64617461723234ULL);
    *(void**)(p + 0xa8) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f72653131ULL);
    *(void**)(p + 0xb8) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f72653132ULL);
    *(void**)(p + 0xc8) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f72653133ULL);
    *(void**)(p + 0xd8) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f72653134ULL);
    *(void**)(p + 0xe8) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f72653135ULL);
    *(void**)(p + 0xf8) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f726b3131ULL);
    *(void**)(p + 0x108) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f726b3132ULL);
    *(void**)(p + 0x118) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f726b3133ULL);
    *(void**)(p + 0x128) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f726b3134ULL);
    *(void**)(p + 0x138) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f726b3135ULL);
    *(void**)(p + 0xac) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f72653231ULL);
    *(void**)(p + 0xbc) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f72653232ULL);
    *(void**)(p + 0xcc) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f72653233ULL);
    *(void**)(p + 0xdc) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f72653234ULL);
    *(void**)(p + 0xec) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f72653235ULL);
    *(void**)(p + 0xfc) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f726b3231ULL);
    *(void**)(p + 0x10c) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f726b3232ULL);
    *(void**)(p + 0x11c) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f726b3233ULL);
    *(void**)(p + 0x12c) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f726b3234ULL);
    *(void**)(p + 0x13c) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f726b3235ULL);
    *(void**)(p + 0xb0) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f72653331ULL);
    *(void**)(p + 0xc0) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f72653332ULL);
    *(void**)(p + 0xd0) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f72653333ULL);
    *(void**)(p + 0xe0) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f72653334ULL);
    *(void**)(p + 0xf0) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f72653335ULL);
    *(void**)(p + 0x100) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f726b3331ULL);
    *(void**)(p + 0x110) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f726b3332ULL);
    *(void**)(p + 0x120) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f726b3333ULL);
    *(void**)(p + 0x130) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f726b3334ULL);
    *(void**)(p + 0x140) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f726b3335ULL);
    *(void**)(p + 0xb4) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f72653431ULL);
    *(void**)(p + 0xc4) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f72653432ULL);
    *(void**)(p + 0xd4) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f72653433ULL);
    *(void**)(p + 0xe4) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f72653434ULL);
    *(void**)(p + 0xf4) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f72653435ULL);
    *(void**)(p + 0x104) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f726b3431ULL);
    *(void**)(p + 0x114) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f726b3432ULL);
    *(void**)(p + 0x124) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f726b3433ULL);
    *(void**)(p + 0x134) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f726b3434ULL);
    *(void**)(p + 0x144) = ((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x5473636f726b3435ULL);
    *(void**)(p + 0x148) = ((Scr_803B1B60**)(p + 4))[*(s32*)(p + 0x450)]->v3C(0x00506c7465737431ULL);
    *(void**)(p + 0x14c) = ((Scr_803B1B60**)(p + 4))[*(s32*)(p + 0x450)]->v3C(0x00506c7477737432ULL);
    *(void**)(p + 0x150) = ((Scr_803B1B60**)(p + 4))[*(s32*)(p + 0x450)]->v3C(0x00506c7465737433ULL);
    *(void**)(p + 0x154) = ((Scr_803B1B60**)(p + 4))[*(s32*)(p + 0x450)]->v3C(0x00506c7465737434ULL);
    *(void**)(p + 0x158) = ((Scr_803B1B60**)(p + 4))[*(s32*)(p + 0x450)]->v3C(0x0050727073743031ULL);
    *(void**)(p + 0x15c) = ((Scr_803B1B60**)(p + 4))[*(s32*)(p + 0x450)]->v3C(0x0050727073743032ULL);
    *(void**)(p + 0x160) = ((Scr_803B1B60**)(p + 4))[*(s32*)(p + 0x450)]->v3C(0x0050727073743033ULL);
    *(void**)(p + 0x164) = ((Scr_803B1B60**)(p + 4))[*(s32*)(p + 0x450)]->v3C(0x0050727073743034ULL);
    *(void**)(p + 0x168) = ((Scr_803B1B60**)(p + 4))[*(s32*)(p + 0x450)]->v3C(0x004e646174613035ULL);
    *(void**)(p + 0x16c) = ((Scr_803B1B60*)*(void**)(p + 0x1c))->v3C(0x005072736c746267ULL);
    for (i = 0; i < 4; i++) {
        u8* q = p + i * 4;
        ((PaneVt_803B38E8*)*(void**)(q + 0xa8))->v9C(*(s32*)((u8*)gMsgMgr + MSG_MGR_FONT));
        ((PaneVt_803B38E8*)*(void**)(q + 0xb8))->v9C(*(s32*)((u8*)gMsgMgr + MSG_MGR_FONT));
        ((PaneVt_803B38E8*)*(void**)(q + 0xc8))->v9C(*(s32*)((u8*)gMsgMgr + MSG_MGR_FONT));
        ((PaneVt_803B38E8*)*(void**)(q + 0xd8))->v9C(*(s32*)((u8*)gMsgMgr + MSG_MGR_FONT));
        ((PaneVt_803B38E8*)*(void**)(q + 0xe8))->v9C(*(s32*)((u8*)gMsgMgr + MSG_MGR_FONT));
        ((PaneVt_803B38E8*)*(void**)(q + 0xf8))->v9C(*(s32*)((u8*)gMsgMgr + MSG_MGR_FONT));
        ((PaneVt_803B38E8*)*(void**)(q + 0x108))->v9C(*(s32*)((u8*)gMsgMgr + MSG_MGR_FONT));
        ((PaneVt_803B38E8*)*(void**)(q + 0x118))->v9C(*(s32*)((u8*)gMsgMgr + MSG_MGR_FONT));
        ((PaneVt_803B38E8*)*(void**)(q + 0x128))->v9C(*(s32*)((u8*)gMsgMgr + MSG_MGR_FONT));
        ((PaneVt_803B38E8*)*(void**)(q + 0x138))->v9C(*(s32*)((u8*)gMsgMgr + MSG_MGR_FONT));
        ((u8*)*(void**)(q + 0xa8))[0xb0] = 0;
        ((u8*)*(void**)(q + 0xb8))[0xb0] = 0;
        ((u8*)*(void**)(q + 0xc8))[0xb0] = 0;
        ((u8*)*(void**)(q + 0xd8))[0xb0] = 0;
        ((u8*)*(void**)(q + 0xf8))[0xb0] = 0;
        ((u8*)*(void**)(q + 0x108))[0xb0] = 0;
        ((u8*)*(void**)(q + 0x118))[0xb0] = 0;
        ((u8*)*(void**)(q + 0x128))[0xb0] = 0;
        ((u8*)*(void**)(q + 0x30))[0xb0] = 0;
        ((u8*)*(void**)(q + 0x50))[0xb0] = 0;
        ((u8*)*(void**)(q + 0x60))[0xb0] = 0;
        ((u8*)*(void**)(q + 0x148))[0xb0] = 0;
    }
    {
        s32 font = *(s32*)((u8*)gMsgMgr + MSG_MGR_FONT);
        ((PaneVt_803B38E8*)((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x0000546d6d743032ULL))->v9C(font);
    }
    {
        s32 font = *(s32*)((u8*)gMsgMgr + MSG_MGR_FONT);
        ((PaneVt_803B38E8*)((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x0000546d6d743031ULL))->v9C(font);
    }
    FORMAT_PANE_MESSAGE(((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x0000546d6d743032ULL), 0xdd);
    FORMAT_PANE_MESSAGE(((Scr_803B1B60**)(p + 0x10))[*(s32*)(p + 0x450)]->v3C(0x0000546d6d743031ULL), 0xdd);
    m = (Menu_Intro*)p;
    for (i = 0; i < 13; i++) {
        m->alphaTitle[i] = m->screens[m->cur]->search(sIntroTitleTags[i])->getAlpha();
    }
    m->y41c = m->screens[m->cur]->search(0x00506d6d776b3032ULL)->getBounds()->i.y;
    for (i = 0; i < 3; i++) {
        m->alpha3[i] = m->screens[m->cur]->search(sIntroPanelTags[0][i])->getAlpha();
    }
    m->y420 = m->screens[m->cur]->search(0x5031616762623032ULL)->getBounds()->i.y;
    for (i = 0; i < 2; i++) {
        m->alpha[i] = m->screens[m->cur]->search(sIntroOkTags[0][i])->getAlpha();
    }
    m->y424 = m->screens[m->cur]->search(0x000050316f6b3032ULL)->getBounds()->i.y;
    *(f32*)(p + 0x428) = m->screens[m->cur]->search(0x0050316167623031ULL)->getBounds()->i.y;
    m->screens[m->cur]->search(0x004e646174613032ULL)->hide();
    m->screens[m->cur]->search(0x004e646174613031ULL)->hide();
    m->screens[m->cur]->search(0x00506d6d776b3032ULL)->hide();
}

extern "C" void Sound_StopBgm(void* mgr, s32 handle);
extern "C" void Sound_StartBgm(void* mgr, u32 id, s32 a, s32 b);
extern void* sManager__8JUTVideo;
#pragma opt_propagation off
// Select the ranking layout for the active players and reset the results display.
extern "C" void fn_803B6768(u8* screen) {
    s32 playerCount = 0;
    for (s32 player = 0; player < 4; player++) {
        if (gGameContext->pad[0x82] & (u8)(1 << player)) playerCount++;
    }
    switch (playerCount) {
    case 2:
        *(s32*)(screen + 0x450) = 2;
        *(s32*)(screen + 0x454) = 2;
        fn_803B38E8(screen);
        break;
    case 3:
        *(s32*)(screen + 0x450) = 1;
        *(s32*)(screen + 0x454) = 3;
        fn_803B42C0(screen);
        break;
    default:
        *(s32*)(screen + 0x450) = 0;
        *(s32*)(screen + 0x454) = 4;
        fn_803B5378(screen);
        break;
    }
    {
        f32 x = *(f32*)(*(J2DPane**)(screen + 0x70))->getBounds();
        (*(J2DPane**)(screen + 0x70))->move(x, *(f32*)(screen + 0x3f4));
    }
    {
        f32 x = *(f32*)(*(J2DPane**)(screen + 0x8c))->getBounds();
        (*(J2DPane**)(screen + 0x8c))->move(x, *(f32*)(screen + 0x3f8));
    }
    {
        f32 x = *(f32*)(*(J2DPane**)(screen + 0x94))->getBounds();
        (*(J2DPane**)(screen + 0x94))->move(x, *(f32*)(screen + 0x400));
    }
    {
        f32 x = *(f32*)(*(J2DPane**)(screen + 0x90))->getBounds();
        (*(J2DPane**)(screen + 0x90))->move(x, *(f32*)(screen + 0x3fc));
    }
    *(u8*)(screen + 0x4c2) = 0;
    *(s32*)(screen + 0x440) = 1;
    *(s32*)(screen + 0x444) = 0;
    *(s32*)(screen + 0x448) = 0;
    *(s32*)(screen + 0x44c) = 0;
    *(s32*)(screen + 0x43c) = 0;
    *(s32*)(screen + 0x438) = 0;
    *(s16*)(screen + 0x458) = 0;
    *(s16*)(screen + 0x45a) = 0;
    *(s16*)(screen + 0x45c) = -1;
    *(s16*)(screen + 0x45e) = -1;
    *(u8*)(screen + 0x4db) = 0;
    *(u8*)(screen + 0x4dc) = 0;
    *(u8*)(screen + 0x4dd) = 0xff;
    s32* playerWords = (s32*)screen;
    s16* playerShorts = (s16*)screen;
    u8* playerRecords = screen;
    s32 i = 0;
    for (; i < 4; i++, playerWords++, playerShorts++, playerRecords += 12) {
        *(s32*)((u8*)playerWords + 0x320) = 0;
        *(s32*)((u8*)playerWords + 0x350) = 0;
        *(s32*)((u8*)playerWords + 0x340) = 0;
        *(s32*)((u8*)playerWords + 0x350) = 0;
        *(s32*)((u8*)playerWords + 0x360) = 0;
        *(s32*)((u8*)playerWords + 0x370) = 0;
        *(s32*)((u8*)playerWords + 0x380) = 0;
        *(s32*)((u8*)playerWords + 0x390) = 0;
        *(s32*)((u8*)playerWords + 0x3a0) = 0;
        *(s32*)((u8*)playerWords + 0x3b0) = 0;
        *(u8*)(screen + 0x4ac + i) = 0;
        *(s32*)((u8*)playerWords + 0x3c0) = 0x3e;
        *(s32*)((u8*)playerWords + 0x3d0) = 0;
        *(s32*)((u8*)playerWords + 0x3e0) = 0;
        *(u8*)(screen + 0x4b0 + i) = 0;
        *(u8*)(screen + 0x4b4 + i) = 0xff;
        *(u8*)(screen + 0x4b8 + i) = 0xff;
        *(u8*)(screen + 0x4bc + i) = 0xff;
        *(s16*)((u8*)playerShorts + 0x460) = 0;
        if (((u8*)gGameContext)[0x82] & (u8)(1 << i)) {
            J2DPane* pane = *(J2DPane**)((u8*)playerWords + 0x158);
            f32 x0;
            f32 width = *(f32*)((u8*)pane + 0x28) - *(f32*)((u8*)pane + 0x20);
            s32 texW = *(u16*)(*(u8**)((u8*)sManager__8JUTVideo + 4) + 4);
            x0 = *(f32*)pane->getBounds();
            f32 cx = *(f32*)(*(J2DPane**)(screen + 0x168))->getBounds();
            cx += x0;
            f32 scale = lbl_805433CC;
            f32 center = width * lbl_805433E8 + cx;
            *(f32*)(playerRecords + 0x2f0) = scale * center / (f32)texW;

            s32 texH = *(u16*)(*(u8**)((u8*)sManager__8JUTVideo + 4) + 6);
            pane = *(J2DPane**)((u8*)playerWords + 0x158);
            f32 by = ((f32*)(*(J2DPane**)(screen + 0x168))->getBounds())[1];
            f32 h = *(f32*)((u8*)pane + 0x2c) - *(f32*)((u8*)pane + 0x24);
            const f32 scaleY = lbl_805433D0;
            const f32 b = lbl_80543400;
            const f32 a = lbl_805433FC;
            f32 total;
            f32 y = by + h;
            total = *(f32*)(screen + 0x3f0) + y;
            f32 yy = total - a;
            total = yy - b;
            *(f32*)(playerRecords + 0x2f4) = scaleY * total / (f32)texH;
            *(f32*)(playerRecords + 0x2f8) = lbl_805433C8;
        }
    }
    *(u8*)(screen + 0x4c3) = 0;
    *(u8*)(screen + 0x4c4) = 0;
    *(u8*)(screen + 0x4c5) = 0;
    *(u8*)(screen + 0x4c6) = 0;
    *(u8*)(screen + 0x4c8) = 0xff;
    *(u8*)(screen + 0x4c7) = 0;
    *(s32*)(screen + 0x434) = 0x4b0;
    s32 mode = *(s32*)(gGameSharedState + SHARED_STAGE);
    if ((mode == 0 && *(s32*)(gGameSharedState + SHARED_STAGE_PART) == 2)
        || (mode == 1 && *(s32*)(gGameSharedState + SHARED_STAGE_PART) == 2)
        || (mode == 2 && *(s32*)(gGameSharedState + SHARED_STAGE_PART) == 2)
        || (mode == 3 && *(s32*)(gGameSharedState + SHARED_STAGE_PART) == 2)
        || (mode == 4 && *(s32*)(gGameSharedState + SHARED_STAGE_PART) == 2)
        || (mode == 5 && *(s32*)(gGameSharedState + SHARED_STAGE_PART) == 2)
        || (mode == 6 && *(s32*)(gGameSharedState + SHARED_STAGE_PART) == 2)
        || (mode == 7 && *(s32*)(gGameSharedState + SHARED_STAGE_PART) == 1)
        || (mode == 10 && *(s32*)(gGameSharedState + SHARED_STAGE_PART) == 2)
        || *(u8*)(gGameSharedState + SHARED_STATE_OFFSET(0x237)) == 8) {
        *(u8*)(screen + 0x4c0) = 5;
    } else {
        *(u8*)(screen + 0x4c0) = 2;
    }
    *(u8*)(screen + 0x4c1) = 1;
    *(s32*)(screen + 0x440) = 0x80;
    if (*(s32*)(gGameSharedState + SHARED_STAGE) == 7 && *(s32*)(gGameSharedState + SHARED_STAGE_PART) == 3) {
        Sound_StopBgm(gSoundMgr, 0x3c);
    } else if (*(u8*)(screen + 0x4c0) == 5) {
        Sound_StartBgm(gSoundMgr, 0x100002f, 0, 0);
    } else {
        Sound_StartBgm(gSoundMgr, 0x1000005, 1, 0);
    }
    *(u8*)(*(u8**)((u8*)gGraphicsMgr + 0x20) + 0x235c) = 0;
    *(u8*)(*(u8**)((u8*)gGraphicsMgr + 0x20) + 0x235d) = 0;
    *(u8*)(*(u8**)((u8*)gGraphicsMgr + 0x20) + 0x235e) = 0;
    *(u8*)(*(u8**)((u8*)gGraphicsMgr + 0x20) + 0x235f) = 0;
    fn_80128C58(0xff);
    u32 fadeColor = -0x100;
    fn_8013A884(&fadeColor);
}
#pragma opt_propagation reset
struct DelObj {
    virtual ~DelObj();
};

struct DelObj8 {
    u32 m0;
    u32 m4;
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual ~DelObj8();
};

struct Menu_Dtor {
    void* vt;
    DelObj* scr04[3];           // 0x04
    DelObj* scr10[3];           // 0x10
    DelObj* m1c;                // 0x1c
    DelObj* m20;                // 0x20
    DelObj* m24[3];             // 0x24
    u8 pad30[0x170 - 0x30];
    DelObj* m170;               // 0x170
    DelObj8* sinks[4];          // 0x174
    DelObj8* m184;              // 0x184
    EffHandle* e188[4];         // 0x188
    EffHandle* e198[4];         // 0x198
    EffHandle* e1a8[4];         // 0x1a8
    EffHandle* e1b8[4];         // 0x1b8
    JPABaseEmitter* emitters[30]; // 0x1c8
};

extern void* __vt_MenuMain[];
extern void* gMenuMain;
extern "C" void* GetParticleSystem(void);

static inline void killEmitter(JPABaseEmitter*& e) {
    if (e != 0) {
        JPAEmitterManager* m = *(JPAEmitterManager**)((u8*)GetParticleSystem() + 0xc); m->forceDeleteEmitter(e);
        e = 0;
    }
}

// Menu_Main destructor: deletes its 30 particle emitters, stops the 4x4 effect emitters (they finish
// their current frame), deletes its screens and the other objects it owns, and clears gMenuMain.
extern "C" Menu_Dtor* MenuMain_Destroy(Menu_Dtor* menu, s16 freeFlag) {
    if (menu != 0) {
        menu->vt = __vt_MenuMain;
        for (s32 i = 0; i < 30; i++) {
            killEmitter(menu->emitters[i]);
        }
        for (s32 i = 0; i < 4; i++) {
            {
                EffHandle* emitter = menu->e1a8[i];
                if (emitter != 0) {
                    emitter->flags |= 1; // stop emitting
                    emitter->m24 = 1;    // max frame
                    menu->e1a8[i] = 0;
                }
            }
            {
                EffHandle* emitter = menu->e188[i];
                if (emitter != 0) {
                    emitter->flags |= 1;
                    emitter->m24 = 1;
                    menu->e188[i] = 0;
                }
            }
            {
                EffHandle* emitter = menu->e198[i];
                if (emitter != 0) {
                    emitter->flags |= 1;
                    emitter->m24 = 1;
                    menu->e198[i] = 0;
                }
            }
            {
                EffHandle* emitter = menu->e1b8[i];
                if (emitter != 0) {
                    emitter->flags |= 1;
                    emitter->m24 = 1;
                    menu->e1b8[i] = 0;
                }
            }
        }
        (*(JKRHeap**)(gGameSharedState + 8))->getTotalFreeSize(); // left over from a debug report
        for (s32 i = 0; i < 3; i++) {
            delete menu->scr04[i];
            menu->scr04[i] = 0;
            delete menu->scr10[i];
            menu->scr10[i] = 0;
        }
        delete menu->m20;
        menu->m20 = 0;
        delete menu->m1c;
        menu->m1c = 0;
        for (s32 i = 0; i < 3; i++) {
            delete menu->m24[i];
            menu->m24[i] = 0;
        }
        delete menu->m170;
        menu->m170 = 0;
        for (s32 i = 0; i < 4; i++) {
            delete menu->sinks[i];
            menu->sinks[i] = 0;
        }
        delete menu->m184;
        menu->m184 = 0;
        gMenuMain = 0;
        if (freeFlag > 0) {
            __dl__FPv(menu);
        }
    }
    return menu;
}

extern "C" void __construct_array(void* p, void* ctor, void* dtor, s32 size, s32 count);
extern "C" void __ct__Q29JGeometry8TVec3_f_Fv(void);
extern "C" void OSReport(const char*, ...);
class WaveController {
public:
    WaveController(s32, s32, s32);
private:
    u8 field_00[0x5c];
};
static inline void MsgReportFontSize(const char* format, const J2DPane* pane) {
    OSReport(format, *(const u16*)((const u8*)pane + 0x132));
}
extern void fn_803B7B90(void* thisPtr);
static inline void CreateScreen(J2DScreen** slot, const char* name) {
    *slot = new J2DScreen();
    (*slot)->setPriority(name, 0x1100000, (JKRArchive*)((void**)lbl_8053AD68)[6]);
}
extern "C" void __mtspr(u32,u32);
extern "C" void OSReport(const char*,...);
extern "C" void* load__20J2DAnmLoaderDataBaseFPCv(const void*);
extern "C" void* GetSharedArchiveResource(u32,const char*);
extern "C" void fn_8045B46C(void*,s8,s32,s32,s32);
extern "C" void __ct__14WaveControllerFlll(void*,s32,s32,s32);
extern "C" void* fn_803B6FD8(u8* p) {
 const char* base=(const char*)lbl_80476208;
 f32 height;
 void* obj; J2DPicture* picture;
    *(void**)p = __vt_MenuMain;
    __construct_array(p + 0x250, (void*)__ct__Q29JGeometry8TVec3_f_Fv, 0, 0xc, 0xa);
    __construct_array(p + 0x2f0, (void*)__ct__Q29JGeometry8TVec3_f_Fv, 0, 0xc, 4);
    __construct_array(p + 0x46c, (void*)fn_803B7B90, 0, 0x10, 4);
    ((JKRHeap*)*(void**)(gGameSharedState + 8))->getTotalFreeSize();
    gMenuMain = p;
    *(s32*)(p + 0x1c8) = 0;
    *(s32*)(p + 0x1cc) = 0;
    *(s32*)(p + 0x1d0) = 0;
    *(s32*)(p + 0x1d4) = 0;
    *(s32*)(p + 0x1d8) = 0;
    *(s32*)(p + 0x1dc) = 0;
    *(s32*)(p + 0x1e0) = 0;
    *(s32*)(p + 0x1e4) = 0;
    *(s32*)(p + 0x1e8) = 0;
    *(s32*)(p + 0x1ec) = 0;
    *(s32*)(p + 0x1f0) = 0;
    *(s32*)(p + 0x1f4) = 0;
    *(s32*)(p + 0x1f8) = 0;
    *(s32*)(p + 0x1fc) = 0;
    *(s32*)(p + 0x200) = 0;
    *(s32*)(p + 0x204) = 0;
    *(s32*)(p + 0x208) = 0;
    *(s32*)(p + 0x20c) = 0;
    *(s32*)(p + 0x210) = 0;
    *(s32*)(p + 0x214) = 0;
    *(s32*)(p + 0x218) = 0;
    *(s32*)(p + 0x21c) = 0;
    *(s32*)(p + 0x220) = 0;
    *(s32*)(p + 0x224) = 0;
    *(s32*)(p + 0x228) = 0;
    *(s32*)(p + 0x22c) = 0;
    *(s32*)(p + 0x230) = 0;
    *(s32*)(p + 0x234) = 0;
    *(s32*)(p + 0x238) = 0;
    *(s32*)(p + 0x23c) = 0;
    *(s32*)(p + 0x188) = 0;
    *(s32*)(p + 0x198) = 0;
    *(s32*)(p + 0x1a8) = 0;
    *(s32*)(p + 0x1b8) = 0;
    *(s32*)(p + 0x18c) = 0;
    *(s32*)(p + 0x19c) = 0;
    *(s32*)(p + 0x1ac) = 0;
    *(s32*)(p + 0x1bc) = 0;
    *(s32*)(p + 0x190) = 0;
    *(s32*)(p + 0x1a0) = 0;
    *(s32*)(p + 0x1b0) = 0;
    *(s32*)(p + 0x1c0) = 0;
    *(s32*)(p + 0x194) = 0;
    *(s32*)(p + 0x1a4) = 0;
    *(s32*)(p + 0x1b4) = 0;
    *(s32*)(p + 0x1c4) = 0;
CreateScreen((J2DScreen**)(p+0x4),base+0x224);
CreateScreen((J2DScreen**)(p+0x10),base+0x234);
MsgReportFontSize(base+0x248,(*(J2DScreen**)(p+0x10))->search(0x0000546d6d743031ULL));
MsgReportFontSize(base+0x258,(*(J2DScreen**)(p+0x10))->search(0x0000546d6d743032ULL));
CreateScreen((J2DScreen**)(p+0x1c),base+0x268);
CreateScreen((J2DScreen**)(p+0x8),base+0x278);
CreateScreen((J2DScreen**)(p+0x14),base+0x288);
MsgReportFontSize(base+0x248,(*(J2DScreen**)(p+0x14))->search(0x0000546d6d743031ULL));
MsgReportFontSize(base+0x258,(*(J2DScreen**)(p+0x14))->search(0x0000546d6d743032ULL));
CreateScreen((J2DScreen**)(p+0xc),base+0x29c);
CreateScreen((J2DScreen**)(p+0x18),base+0x2ac);
CreateScreen((J2DScreen**)(p+0x20),base+0x2c0);
OSInitFastCast();
*(void**)(p+0x24)=load__20J2DAnmLoaderDataBaseFPCv(fn_80403104('SCRN',base+0x2d4)); (*(J2DScreen**)(p+4))->setAnimation(*(J2DAnmTextureSRTKey**)(p+0x24));
*(void**)(p+0x28)=load__20J2DAnmLoaderDataBaseFPCv(fn_80403104('SCRN',base+0x2e4)); (*(J2DScreen**)(p+8))->setAnimation(*(J2DAnmTextureSRTKey**)(p+0x28));
*(void**)(p+0x2c)=load__20J2DAnmLoaderDataBaseFPCv(fn_80403104('SCRN',base+0x2f4)); (*(J2DScreen**)(p+12))->setAnimation(*(J2DAnmTextureSRTKey**)(p+0x2c));
ResTIMG* image=(ResTIMG*)GetSharedArchiveResource('TIMG',base+0x304);
picture=new J2DPicture(image); *(J2DPicture**)(p+0x170)=picture;
(*(J2DPicture**)(p+0x170))->setBlackWhite(JUtility::TColor(255),JUtility::TColor(0));
obj=(*(J2DScreen**)(p+4))->search(0x00506c7465737434ULL);height=*(f32*)((u8*)obj+0x2c)-*(f32*)((u8*)obj+0x24);
*(f32*)(p+0x3f0)=height*lbl_805433E8+((getBounds__7J2DPaneFv((*(J2DScreen**)(p+4))->search(0x0050727073743034ULL))[1]+(getBounds__7J2DPaneFv((*(J2DScreen**)(p+4))->search(0x004e646174613034ULL))[1]+getBounds__7J2DPaneFv((*(J2DScreen**)(p+4))->search(0x00506c7465737434ULL))[1]))-(getBounds__7J2DPaneFv((*(J2DScreen**)(p+4))->search(0x004e646174613035ULL))[1]+getBounds__7J2DPaneFv((*(J2DScreen**)(p+4))->search(0x0050727073743034ULL))[1]));
*(f32*)(p+1012)=getBounds__7J2DPaneFv((*(J2DScreen**)(p+0x20))->search(0x5074746c626b3035ULL))[1];
*(f32*)(p+1016)=getBounds__7J2DPaneFv((*(J2DScreen**)(p+0x20))->search(0x50656d6273623036ULL))[1];
*(f32*)(p+1020)=getBounds__7J2DPaneFv((*(J2DScreen**)(p+0x20))->search(0x0050726d68623036ULL))[1];
*(f32*)(p+1024)=getBounds__7J2DPaneFv((*(J2DScreen**)(p+0x20))->search(0x506c6c6f73623036ULL))[1];
*(f32*)(p+1044)=getBounds__7J2DPaneFv((*(J2DScreen**)(p+0x20))->search(0x5077696e626b3035ULL))[1];
*(f32*)(p+1048)=getBounds__7J2DPaneFv((*(J2DScreen**)(p+0x20))->search(0x50647277626b3035ULL))[1];
*(f32*)(p+1032)=getBounds__7J2DPaneFv((*(J2DScreen**)(p+0x20))->search(0x00506c68626b3032ULL))[1];
*(f32*)(p+1028)=getBounds__7J2DPaneFv((*(J2DScreen**)(p+0x20))->search(0x00506468626b3032ULL))[1];
*(f32*)(p+1036)=getBounds__7J2DPaneFv((*(J2DScreen**)(p+0x20))->search(0x0050666f626b3032ULL))[1];
*(f32*)(p+1040)=getBounds__7J2DPaneFv((*(J2DScreen**)(p+0x20))->search(0x00506861626b3032ULL))[1];
*(J2DPane**)(p+112)=(*(J2DScreen**)(p+0x20))->search(0x5074746c626b3035ULL);
*(J2DPane**)(p+116)=(*(J2DScreen**)(p+0x20))->search(0x50647277626b3035ULL);
*(J2DPane**)(p+120)=(*(J2DScreen**)(p+0x20))->search(0x5077696e626b3035ULL);
*(J2DPane**)(p+124)=(*(J2DScreen**)(p+0x20))->search(0x000050776e723031ULL);
*(J2DPane**)(p+128)=(*(J2DScreen**)(p+0x20))->search(0x000050776e723032ULL);
*(J2DPane**)(p+140)=(*(J2DScreen**)(p+0x20))->search(0x50656d6273623036ULL);
*(J2DPane**)(p+144)=(*(J2DScreen**)(p+0x20))->search(0x0050726d68623036ULL);
*(J2DPane**)(p+148)=(*(J2DScreen**)(p+0x20))->search(0x506c6c6f73623036ULL);
*(J2DPane**)(p+152)=(*(J2DScreen**)(p+0x20))->search(0x00506c68626b3032ULL);
*(J2DPane**)(p+156)=(*(J2DScreen**)(p+0x20))->search(0x00506468626b3032ULL);
*(J2DPane**)(p+160)=(*(J2DScreen**)(p+0x20))->search(0x00506861626b3032ULL);
*(J2DPane**)(p+164)=(*(J2DScreen**)(p+0x20))->search(0x0050666f626b3032ULL);
(*(u8**)(p+112))[0xb0]=1;
(*(u8**)(p+116))[0xb0]=0;
(*(u8**)(p+120))[0xb0]=0;
(*(u8**)(p+124))[0xb0]=0;
(*(u8**)(p+128))[0xb0]=0;
(*(u8**)(p+140))[0xb0]=0;
(*(u8**)(p+144))[0xb0]=0;
(*(u8**)(p+148))[0xb0]=0;
(*(u8**)(p+152))[0xb0]=0;
(*(u8**)(p+156))[0xb0]=0;
(*(u8**)(p+164))[0xb0]=0;
(*(u8**)(p+160))[0xb0]=0;
*(f32*)(p+0x244)=lbl_805433C8;*(f32*)(p+0x248)=lbl_805433C8;*(f32*)(p+0x24c)=lbl_805433C8;
struct Cursor {
    u8 pad0[0x60];
    inline Cursor(s8 index, s32 a, s32 b, s32 c) { fn_8045B46C(this, index, a, b, c); }
};
{u8* row=p; s32 i; for(i=0;i<4;i++,row+=4) *(Cursor**)(row+0x174)=new Cursor(i,0,0,8);}
*(WaveController**)(p+0x184)=new WaveController((s32)(p+0x244),0,8);
((JGeometry::TVec3f*)(p+0x250))[0].set(lbl_805433C8,lbl_805433C8,lbl_805433C8);*(s32*)(p+712)=-1;
((JGeometry::TVec3f*)(p+0x250))[1].set(lbl_805433C8,lbl_805433C8,lbl_805433C8);*(s32*)(p+716)=-1;
((JGeometry::TVec3f*)(p+0x250))[2].set(lbl_805433C8,lbl_805433C8,lbl_805433C8);*(s32*)(p+720)=-1;
((JGeometry::TVec3f*)(p+0x250))[3].set(lbl_805433C8,lbl_805433C8,lbl_805433C8);*(s32*)(p+724)=-1;
((JGeometry::TVec3f*)(p+0x250))[4].set(lbl_805433C8,lbl_805433C8,lbl_805433C8);*(s32*)(p+728)=-1;
((JGeometry::TVec3f*)(p+0x250))[5].set(lbl_805433C8,lbl_805433C8,lbl_805433C8);*(s32*)(p+732)=-1;
((JGeometry::TVec3f*)(p+0x250))[6].set(lbl_805433C8,lbl_805433C8,lbl_805433C8);*(s32*)(p+736)=-1;
((JGeometry::TVec3f*)(p+0x250))[7].set(lbl_805433C8,lbl_805433C8,lbl_805433C8);*(s32*)(p+740)=-1;
((JGeometry::TVec3f*)(p+0x250))[8].set(lbl_805433C8,lbl_805433C8,lbl_805433C8);*(s32*)(p+744)=-1;
((JGeometry::TVec3f*)(p+0x250))[9].set(lbl_805433C8,lbl_805433C8,lbl_805433C8);*(s32*)(p+748)=-1;
if(*(s32*)(gGameSharedState+SHARED_STAGE)==9 && *(s32*)(gGameSharedState+SHARED_STAGE_PART)==3){*(s32*)(gGameSharedState+SHARED_STAGE)=7;*(s32*)(gGameSharedState+SHARED_STAGE_PART)=3;}
return p;
}
#pragma opt_common_subs reset
#pragma opt_propagation reset
#include "JSystem/JAudio/JASFakeMatchFSA.h"
#include "JSystem/JMath/JMath.h"
#include "dolphin/os/OSFastCast.h"
extern const f32 lbl_805433CC, lbl_805433D0, lbl_805433D4, lbl_805433E8, lbl_805433EC, lbl_805433F0, lbl_805433F4, lbl_805433F8, lbl_805433FC, lbl_80543400;
extern u8 gSaveSlots[];
extern "C" u32 Pad_GetTriggeredButtons(void*, s32, s32);
extern "C" void fn_803B236C(void*);
extern "C" void Menu_UpdateFirstBarInput(Menu_Intro* p) {
    if (p->m4c8 != 0xff) {
        s32 n = 0;
        p->m444--;
        if (p->m444 == 0) {
            for (s32 i = 0; i < p->count; i++) {
                if (i == p->order[n]) {
                    if (p->handles[i] == 0) {
                        J2DPane* pane = p->bars[i];
                        FVec3 pos((pane->mBounds.f.x - pane->mBounds.i.x) / 2.0f + pane->mGlobalBounds.i.x, 0.0f, 0.0f);
                        p->handles[i] = (EffHandle*)SpawnParticleEffect(0, &pos, 0x241, 0, 0, 0, 0, 1, 1.0f);
                    }
                    if (p->m4c8 > n) {
                        n++;
                    }
                }
            }
            p->m444 = 240;
        }
    }
    for (s32 i = 0; i < p->count; i++) {
        if (p->m3d0[i] != 0) {
            p->m3d0[i]++;
            if (p->m3d0[i] < 8) {
                p->m3c0[i] = 0xc4;
            } else if (p->m3d0[i] < 16) {
                p->m3c0[i] = 0xc3;
            } else if (p->m3d0[i] < 24) {
                p->m3c0[i] = 0xc4;
            } else {
                p->m3c0[i] = 0xc3;
                p->m3d0[i] = 0;
            }
        } else if (p->m3c0[i] == 0xc3) {
            if (Pad_GetTriggeredButtons(gPadState, PlayerIndexToPadChannel(i), 0x100)) {
                p->m3d0[i]++;
                p->m3c0[i] = 0xc4;
                u32 msg = 0x20032;
                p->sinks[p->order[i]]->send(&msg);
            }
        }
    }
    IntroUpdateBars(p);
    fn_803B2FB0((Menu_803B2FB0*)p);
    if (p->m4c8 != 0xff) {
        fn_803B236C(p);
        for (s32 i = 0; i < 10; i++) {
            if (p->countdown[i] >= 0) {
                p->countdown[i]--;
                if (p->countdown[i] <= -1) {
                    p->position.x = p->positions[i].x;
                    p->position.y = p->positions[i].y;
                    p->position.z = p->positions[i].z;
                    p->countdown[i] = -1;
                    u32 msg = 0x3002a;
                    p->sink184->send(&msg);
                    break;
                }
            }
        }
    }
    if (Pad_IsTriggered(gPadState, 0x1100, -1)) {
        u8* game = gSaveSlots;
        u8* entry = game + *(s32*)(game + 0x10) * 0xc8;
        *(s32*)(entry + 0x30) = p->m320[0] + p->m320[1] + p->m320[2] + p->m320[3] + *(s32*)(entry + 0x30);
        entry = game + *(s32*)(game + 0x10) * 0xc8;
        if (*(s32*)(entry + 0x30) > 99999) {
            *(s32*)(entry + 0x30) = 99999;
        }
        entry = gSaveSlots + *(s32*)(gSaveSlots + 0x10) * 0xc8;
        if (*(s32*)(entry + 0x30) < -99999) {
            *(s32*)(entry + 0x30) = -99999;
        }
        p->mode = 4;
        PlayMenuSound(gSoundMgr, 0xb, -1);
    }
    for (s32 i = 0; i < 30; i++) {
        JPABaseEmitter* e = p->emitters[i];
        if (e != 0 && e->isEnableDeleteEmitter()) {
            JPAEmitterManager* mgr = *(JPAEmitterManager**)((u8*)GetParticleSystem() + 0xc);
            mgr->forceDeleteEmitter(p->emitters[i]);
            p->emitters[i] = 0;
        }
    }
}

extern const u16 lbl_80543390[4];

static inline void IntroShowAlpha(Menu_Intro* p, const u64* tags, const s32 count, const u32 alphaOffset, f32 factor) {
    if (p->cur < 2) {
        for (s32 k = 0; k < count; k++) {
            p->screens[p->cur]->search(tags[k])->setAlpha(IntroScaleAlpha(((u8*)p)[alphaOffset + k], factor));
        }
    }
}

static inline void IntroStopEffect(EffHandle* h) {
    h->flags |= 1;
    h->m24 = 1;
}

static inline void IntroStart(Menu_Intro* p) {
    p->timer--;
    if (p->timer == 0) {
        p->timer = 150;
        if (p->cur < 2) {
            p->screens[p->cur]->search('Ndata01')->show();
            p->screens[p->cur]->search('Ndata02')->show();
            p->screens[p->cur]->search('Pmmwk02')->show();
            IntroShowAlpha(p, sIntroTitleTags, 13, 0x4c9, 0.0f);
            for (s32 i = 0; i < p->count; i++) {
                IntroShowAlpha(p, sIntroPanelTags[i], 3, 0x4d6, 0.0f);
                IntroShowAlpha(p, sIntroOkTags[i], 2, 0x4d9, 0.0f);
                p->selected[i] = 0xff;
                p->m460[i] = 0;
            }
            p->m4c1 = 2;
        } else {
            p->m4c1 = 8;
        }
    }
}

static inline void IntroCountUp(Menu_Intro* p) {
    s32 n = 0;
    for (s32 i = 0; i < p->count; i++) {
        if (p->m370[i] < fn_80403070(fn_80403414(i))) {
            p->m370[i] += 2;
        }
        if (p->m370[i] >= fn_80403070(fn_80403414(i))) {
            p->m370[i] = fn_80403070(fn_80403414(i));
            n++;
        }
    }
    if (n >= p->count) {
        p->m4c8 = 0xff;
        p->m438 = 0;
        p->timer = 150;
        PlayMenuSound(gSoundMgr, 0xf, -1);
        p->m438 = 0;
        if (p->cur < 2) {
            p->m4c1 = 0x16;
        } else {
            p->m4c1 = 0x1c;
        }
    } else {
        if (n != p->m438) {
            p->m438 = n;
            PlayMenuSound(gSoundMgr, 0x10, -1);
        }
        PlayMenuSound(gSoundMgr, 0xe, -1);
    }
}

static inline void IntroFadeIn(Menu_Intro* p) {
    p->timer--;
    if (p->m4dc < 0xfe) {
        p->m4dc += 2;
    } else {
        p->m4dc = 0xff;
    }
    if (p->timer == 0) {
        p->timer = 150;
        p->m4c1 = 0x19;
    }
}

static inline void IntroFadeOut(Menu_Intro* p) {
    p->timer--;
    if (p->m4dd > 1) {
        p->m4dd -= 2;
    } else {
        p->m4dd = 0;
    }
    if (p->timer == 0x95) {
        for (s32 i = 0; i < p->count; i++) {
            if (p->m4db & (u8)(1 << (i + 4))) {
                if (p->eff188[i] == 0) {
                    p->eff188[i] = (EffHandle*)SpawnParticleEffect(0, &p->barPos[i], lbl_80543390[i], 0, -1, 0, 0, 1, 1.0f);
                }
                if (p->eff198[i] == 0) {
                    p->eff198[i] = (EffHandle*)SpawnParticleEffect(0, &p->barPos[i], 0x475, 0, -1, 0, 0, 1, 1.0f);
                }
            }
        }
    }
    if (p->timer == 0) {
        for (s32 i = 0; i < p->count; i++) {
            if (p->eff188[i] != 0) {
                IntroStopEffect(p->eff188[i]);
                p->eff188[i] = 0;
            }
            if (p->eff198[i] != 0) {
                IntroStopEffect(p->eff198[i]);
                p->eff198[i] = 0;
            }
            p->timer = 150;
            p->m4c1 = 0x1c;
        }
    }
}

#pragma push
extern "C" void Menu_AnimateIntroPanes(Menu_Intro* p) {
    switch (p->m4c1) {
    case 0x00:
    case 0x05:
        break;
    case 0x01:
        IntroStart(p);
        break;
    case 0x02:
        fn_803B1B60(p);
        break;
    case 0x03:
        fn_803B14F8(p);
        break;
    case 0x04:
        fn_803B0FD4(p);
        break;
    case 0x06:
        fn_803B0978(p);
        break;
    case 0x07:
        fn_803B03E8(p);
        break;
    case 0x08:
        IntroSwapBannerTo8C((Menu_Slide*)p);
        break;
    case 0x09:
        fn_803AFCF0((Menu_Rank*)p);
        break;
    case 0x0A:
        Results_UpdateFirstWinnerAnim((Menu_Join*)p);
        break;
    case 0x0B:
        Menu_ShowRouletteBanner((Menu_Slide*)p);
        break;
    case 0x0C:
        Menu_SpinRoulette(p);
        break;
    case 0x0D:
        fn_803AF1B0((Menu_Rank*)p);
        break;
    case 0x0E:
        Results_UpdateWinnerAnim((Menu_Join*)p);
        break;
    case 0x0F:
        IntroSwapBannerTo90((Menu_Slide*)p);
        break;
    case 0x10:
        fn_803AE810((Menu_Rank*)p);
        break;
    case 0x11:
        Results_UpdateRankWinnerAnim((Menu_Join*)p);
        break;
    case 0x12:
        IntroSwapBannerTo94((Menu_Slide*)p);
        break;
    case 0x13:
        fn_803ADE9C((Menu_Coin*)p);
        break;
    case 0x14:
        IntroSwapBannerToA0((Menu_Slide*)p);
        break;
    case 0x15:
        IntroCountUp(p);
        break;
    case 0x16:
        fn_803AD894((Menu_Slide*)p);
        break;
    case 0x17:
        fn_803AD4B0((Menu_Hits*)p);
        break;
    case 0x18:
        IntroFadeIn(p);
        break;
    case 0x19:
        IntroSwapBanner((Menu_Slide*)p);
        break;
    case 0x1A:
        fn_803ACDA4((Menu_Hits*)p);
        break;
    case 0x1B:
        IntroFadeOut(p);
        break;
    case 0x1C:
        fn_803AC998((Menu_Slide*)p);
        break;
    case 0x1D:
        ResultsMenu_CountUpScores((Menu_Score*)p);
        break;
    case 0x1E:
        fn_803AC154((Menu_Join*)p);
        break;
    case 0x1F: {
        p->timer--;
        s32 t = p->timer;
        if (t == 0) {
            p->timer = 150;
            PlayMenuSound(gSoundMgr, 0x2c, -1);
            p->timer = 150;
            p->m4c1 = 0x20;
        } else if (t >= 0x8a) {
            f32 off = -150.0f * ((f32)(12 - (t - 0x8a)) / 12.0f);
            { f32 x = p->paneA4->getBounds()->i.x; p->paneA4->move(x, p->y40c + off); }
            if (p->timer == 0x8a) {
                p->paneA4->hide();
                p->pane70->show();
                { f32 x = p->pane70->getBounds()->i.x; p->pane70->move(x, p->y3f4 + off); }
            }
        } else if (t >= 0x80) {
            f32 x = p->pane70->getBounds()->i.x;
            f32 off = -150.0f * ((f32)(t - 0x80) / 12.0f);
            p->pane70->move(x, p->y3f4 + off);
            if (p->timer == 0x80) {
                { f32 x = p->pane70->getBounds()->i.x; p->paneA4->move(x, p->y3f4); }
            }
        }
        break;
    }
    case 0x20:
        fn_803ABCEC((Menu_Slide*)p);
        break;
    case 0x21:
        fn_803AB494((char*)p);
        break;
    }
    for (s32 i = 0; i < p->count; i++) {
        p->total[i] = p->m320[i] + p->m340[i] + p->m350[i] + p->m360[i] + p->m370[i] - p->m380[i] + p->m3a0[i] + p->m3b0[i];
        if (p->total[i] < -5000) p->total[i] = -5000;
        f32 dy;
        if (p->total[i] < -500) {
            f32 ratio = -75000.0f / (f32)p->m434;
            f32 height = (f32)*(s16*)(gMenuSettings + 0x2b0);
            dy = ratio * height / 3000.0f;
        } else if (p->total[i] > 3000) {
            f32 ratio = 450000.0f / (f32)p->m434;
            f32 height = (f32)*(s16*)(gMenuSettings + 0x2b0);
            dy = ratio * height / 3000.0f;
        } else {
            dy = (f32)*(s16*)(gMenuSettings + 0x2b0) * (150.0f * (f32)p->total[i] / (f32)p->m434) / 3000.0f;
        }
        f32 x = p->bars[i]->getBounds()->i.x;
        p->bars[i]->move(x, p->y3f0 - dy);
        if (p->total[i] > 9999) p->total[i] = 9999;
        f32 width = p->bars[i]->mBounds.f.x - p->bars[i]->mBounds.i.x;
        p->barPos[i].x = 256.0f * (p->barRoot->getBounds()->i.x + p->bars[i]->getBounds()->i.x + width / 2.0f) / (f32)(s32)JUTVideo::getManager()->getFbWidth();
        p->barPos[i].y = 192.0f * (p->barRoot->getBounds()->i.y + p->bars[i]->getBounds()->f.y - 526.0f - 18.0f) / (f32)(s32)JUTVideo::getManager()->getEfbHeight();
        p->barPos[i].z = 0.0f;
    }
    fn_803B2FB0((Menu_803B2FB0*)p);
}
#pragma pop
