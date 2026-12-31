#include "Game/RegionalOffsets.h"
#include "types.h"
struct MenuTables8044 {
    u64 picture[3];
    u64 window[3];
    u8 pad30[0x138];
    u64 hide168[7];
    u64 alpha1a0[7];
    u64 alpha1d8[7];
    u64 hide210[7];
    u64 show248[4];
    u64 alpha268[4];
    u64 alpha288[4];
    u8 pad2a8[0x140];
    u16 particle3e8[8];
    u16 particle3f8[8];
};
struct MenuTag8044 {
    u64 id;
};
struct MenuTagTables8044 {
    MenuTag8044 picture[3];
    MenuTag8044 window[3];
    u8 pad30[0x138];
    MenuTag8044 hide168[7];
    MenuTag8044 alpha1a0[7];
    MenuTag8044 alpha1d8[7];
    MenuTag8044 hide210[7];
    MenuTag8044 show248[4];
    MenuTag8044 alpha268[4];
    MenuTag8044 alpha288[4];
    u8 pad2a8[0x140];
    u16 particle3e8[8];
    u16 particle3f8[8];
};
struct MenuParticles8044 {
    u8 pad[0x6c];
    void* first[7];
    void* second[7];
};
#include "JSystem/J2D/J2DPane.h"
#include "JSystem/J2D/J2DScreen.h"
static inline J2DPane* MenuSearch8044(J2DPane* screen, const u64* tags, s32 index) {
    return screen->search(tags[index]);
}
#include "JSystem/J2D/J2DPicture.h"
#include "JSystem/JParticle/JPAEmitter.h"
#include "dolphin/os/OSFastCast.h"

// lbl_80490FC8: the tags of the pause menu's panes.
static const u64 sMenuPictureTags[3] = { 'Pcntn01', 'Psc01', 'Psg01' };
static const u64 sMenuWindowTags[3] = { 'Wcntn01', 'Wsc01', 'Wsg01' };
static const u64 sMenuShadowTags[3] = { 'Pcntnk01', 'Psck01', 'Psgk01' };
static const u64 sPsTags[6] = { 'Ps01', 'Ps02', 'Ps03', 'Ps04', 'Ps05', 'Ps06' };
static const u64 sPskTags[6] = { 'Psk01', 'Psk02', 'Psk03', 'Psk04', 'Psk05', 'Psk06' };
static const u64 sPrsTags[6] = { 'Prs01', 'Prs02', 'Prs03', 'Prs04', 'Prs05', 'Prs06' };
static const u64 sPrskTags[6] = { 'Prsk01', 'Prsk02', 'Prsk03', 'Prsk04', 'Prsk05', 'Prsk06' };
static const u64 sPtsTags[6] = { 'Pts01', 'Pts02', 'Pts03', 'Pts04', 'Pts05', 'Pts06' };
static const u64 sPtskTags[6] = { 'Ptsk01', 'Ptsk02', 'Ptsk03', 'Ptsk04', 'Ptsk05', 'Ptsk06' };
static const u64 sPadhuTags[7] = { 'Padhu12', 'Padhu22', 'Padhu32', 'Padhu42', 'Padhu52', 'Padhu62', 'Padhu72' };
static const u64 sPadvw1Tags[7] = { 'Padvw11', 'Padvw21', 'Padvw31', 'Padvw41', 'Padvw51', 'Padvw61', 'Padvw71' };
static const u64 sPadvw2Tags[7] = { 'Padvw12', 'Padvw22', 'Padvw32', 'Padvw42', 'Padvw52', 'Padvw62', 'Padvw72' };
static const u64 sPhuTags[7] = { 'Phu01', 'Phu02', 'Phu03', 'Phu04', 'Phu05', 'Phu06', 'Phu07' };
static const u64 sPj2Tags[4] = { 'Pjb02', 'Pjg02', 'Pjr02', 'Pjp02' };
static const u64 sPj1Tags[4] = { 'Pjb01', 'Pjg01', 'Pjr01', 'Pjp01' };
static const u64 sPj3Tags[4] = { 'Pjb03', 'Pjg03', 'Pjr03', 'Pjp03' };
static const u64 sMenuHideTags[15] = {
    'Ndata01', 'Pswb01', 'Ndata09', 'Ndata07', 'Ndata04', 'Ndata06', 'Ndatal01', 'Psw02',
    'Pfab01', 'Ndata08', 'Ndata03', 'Ndataj02', 'Ndataj01', 'Ndatat01', 'Ndata02',
};
// lbl_804B1D30: the textures of the rupee counter's digits.
static const char* sRupyNumNames[10] = {
    "kk_rupyNum_00.bti", "kk_rupyNum_01.bti", "kk_rupyNum_02.bti", "kk_rupyNum_03.bti", "kk_rupyNum_04.bti",
    "kk_rupyNum_05.bti", "kk_rupyNum_06.bti", "kk_rupyNum_07.bti", "kk_rupyNum_08.bti", "kk_rupyNum_09.bti",
};
// The menu's particles, one for each of the seven items.
static const u16 sItemParticlesA[7] = { 0xdc, 0xe6, 0xe0, 0xde, 0xe4, 0xe2, 0xe8 };
static const u16 sItemParticlesB[7] = { 0xdd, 0xe7, 0xe1, 0xdf, 0xe5, 0xe3, 0xe9 };
static const u16 sSelectParticlesA[7] = { 0x1e8, 0x1f7, 0x1ee, 0x1eb, 0x1f4, 0x1f1, 0x1fa };
static const u16 sSelectParticlesB[7] = { 0x1e9, 0x1f8, 0x1ef, 0x1ec, 0x1f5, 0x1f2, 0x1fb };
static const u16 sSelectParticlesC[7] = { 0x1ea, 0x1f9, 0x1f0, 0x1ed, 0x1f6, 0x1f3, 0x1fc };


extern "C" void fn_804316EC(void*);
extern void* gMsgWindow;
extern void* gCollectMenu;
extern void* gSoundMgr;
extern void* sCollectMenuVtbl[];
extern "C" void Sound_Resume(void* a);
extern "C" void __dl__FPv(void* p);
extern f32 lbl_80543DF8;
extern f32 lbl_80543DFC;
extern "C" void PaneState_MoveFromCenter(void*, f32, f32);
struct UlPane {
    virtual void v08();
    virtual void v0c();
    virtual void move(f32, f32);
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void setAlpha(u32);
    virtual void v28();
    virtual void v2c();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual UlPane* find(u64 tag);
};
struct Deletable {
    virtual void del(s32 flag);
};

extern "C" void* GetParticleSystem(void);
extern "C" void forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(void* mgr, void* emitter);
struct MenuEmitters8044 {
    u8 pad[0x6c];
    JPABaseEmitter* a[7];
    JPABaseEmitter* b[7];
    JPABaseEmitter* c[3];
    JPABaseEmitter* d[2][2];
    JPABaseEmitter* e[3];
};

// The loops of fn_8044C7F0, inlined at the top of the destructor CollectMenu_Destroy
static inline void MenuClearEmitters8044(u8* self) {
    for (int i = 0; i < 7; i++) {
        if (*(JPABaseEmitter**)(self + 0x6c + i * 4) != NULL) {
            (*(JPABaseEmitter**)(self + 0x6c + i * 4))->becomeInvalidEmitter();
            *(JPABaseEmitter**)(self + 0x6c + i * 4) = NULL;
        }
        if (*(JPABaseEmitter**)(self + 0x88 + i * 4) != NULL) {
            (*(JPABaseEmitter**)(self + 0x88 + i * 4))->becomeInvalidEmitter();
            *(JPABaseEmitter**)(self + 0x88 + i * 4) = NULL;
        }
    }
    for (int i = 0; i < 4; i++) {
        if (*(JPABaseEmitter**)(self + 0xb0 + i * 4) != NULL) {
            (*(JPABaseEmitter**)(self + 0xb0 + i * 4))->becomeInvalidEmitter();
            *(JPABaseEmitter**)(self + 0xb0 + i * 4) = NULL;
        }
    }
    for (int i = 0; i < 3; i++) {
        if (*(JPABaseEmitter**)(self + 0xa4 + i * 4) != NULL) {
            JPAEmitterManager* mgr = *(JPAEmitterManager**)((u8*)GetParticleSystem() + 0xc);
            mgr->forceDeleteEmitter(*(JPABaseEmitter**)(self + 0xa4 + i * 4));
            *(JPABaseEmitter**)(self + 0xa4 + i * 4) = NULL;
        }
        if (*(JPABaseEmitter**)(self + 0xc0 + i * 4) != NULL) {
            JPAEmitterManager* mgr = *(JPAEmitterManager**)((u8*)GetParticleSystem() + 0xc);
            mgr->forceDeleteEmitter(*(JPABaseEmitter**)(self + 0xc0 + i * 4));
            *(JPABaseEmitter**)(self + 0xc0 + i * 4) = NULL;
        }
    }
}

extern "C" void fn_8044C7F0(u8* self) {
    struct Emitters {
        u8 pad[0x6c];
        JPABaseEmitter* a[7];
        JPABaseEmitter* b[7];
        JPABaseEmitter* c[3];
        JPABaseEmitter* d[4];
        JPABaseEmitter* e[3];
    };
    Emitters* t = (Emitters*)self;
    for (int i = 0; i < 7; i++) {
        if (t->a[i] != NULL) {
            t->a[i]->becomeInvalidEmitter();
            t->a[i] = NULL;
        }
        if (t->b[i] != NULL) {
            t->b[i]->becomeInvalidEmitter();
            t->b[i] = NULL;
        }
    }
    for (int i = 0; i < 4; i++) {
        if (t->d[i] != NULL) {
            t->d[i]->becomeInvalidEmitter();
            t->d[i] = NULL;
        }
    }
    for (int i = 0; i < 3; i++) {
        if (t->c[i] != NULL) {
            JPAEmitterManager* mgr = *(JPAEmitterManager**)((u8*)GetParticleSystem() + 0xc);
            mgr->forceDeleteEmitter(t->c[i]);
            t->c[i] = NULL;
        }
        if (t->e[i] != NULL) {
            JPAEmitterManager* mgr = *(JPAEmitterManager**)((u8*)GetParticleSystem() + 0xc);
            mgr->forceDeleteEmitter(t->e[i]);
            t->e[i] = NULL;
        }
    }
}

extern "C" void fn_8044C968(u8* self) {
    u8* p = self;
    s32 i;
    for (i = 0; i < 3; i++) {
        PaneState_MoveFromCenter(*(void**)(p + 0x48), lbl_80543DF8, lbl_80543DFC);
        PaneState_MoveFromCenter(*(void**)(p + 0x60), lbl_80543DF8, lbl_80543DFC);
        *(s16*)(*(u8**)(p + 0x48) + 0x20) = 0;
        *(s16*)(*(u8**)(p + 0x60) + 0x20) = 0;
        (*(UlPane**)(*(u8**)(p + 0x48) + 4))->setAlpha(0);
        *(s16*)(*(u8**)(p + 0x48) + 0x26) = 0;
        (*(UlPane**)(*(u8**)(p + 0x54) + 4))->setAlpha(0);
        *(s16*)(*(u8**)(p + 0x54) + 0x26) = 0;
        (*(UlPane**)(*(u8**)(p + 0x60) + 4))->setAlpha(0);
        *(s16*)(*(u8**)(p + 0x60) + 0x26) = 0;
        p += 4;
    }
    (*(UlPane**)(self + 4))->find(0x5063756c3031ULL)
        ->move(lbl_80543DF8 + *(f32*)(self + 0x114),
               *(f32*)(self + 0x118) + ((f32*)(self + 0x108))[*(s16*)(self + 0xf8)]);
    (*(UlPane**)(self + 4))->find(0x5063756c3031ULL)->setAlpha(0);
    *(s16*)(self + 0x132) = 0;
    *(s16*)(self + 0xfe) = 0;
    *(s16*)(self + 0xfa) = 2;
}

extern "C" void fn_80134D20(u8*, s32);
extern u8* gGameContext;
extern "C" MenuTables8044 lbl_80490FC8;
extern "C" void* SpawnParticleEffect(void*, f32*, u16, s32, s32, s32, s32, s32, f32);
extern f32 lbl_80543E00;
extern f32 lbl_80543E04;
extern "C" u8 fn_8044CB00(u8* p) { return p[0x140]; }

#pragma opt_strength_reduction off
extern "C" void fn_8044CB08(u8* self, s32 index) {
    const u64* picture;
    const u64* window;
    s32 i;
    J2DPane* pane;
    if (index < 0) {
        return;
    }
    if (index > 6) {
        return;
    }
    fn_80134D20(gGameContext, 0);
    self[0x140] = 1;
    self[0x137] = 2;
    *(s16*)(self + 0x134) = 0;
    self[0x138] = index;
    picture = sMenuPictureTags;
    window = sMenuWindowTags;
    for (i = 0; i < 3; i++, picture++, window++) {
        ((J2DPicture*)(*(J2DPane**)(self + 4))->search(*picture))->setBlackWhite(JUtility::TColor(0, 0, 0, self[0x157]), JUtility::TColor(100, 100, 100, self[0x15f]));
        ((J2DWindow*)(*(J2DPane**)(self + 4))->search(*window))->setBlackWhite(JUtility::TColor(80, 80, 80, self[0x147]), JUtility::TColor(80, 80, 80, self[0x14f]));
        ((J2DWindow*)(*(J2DPane**)(self + 4))->search(*window))->setContentsColor(JUtility::TColor(150, 150, 150, self[0x167]), JUtility::TColor(150, 150, 150, self[0x16b]), JUtility::TColor(150, 150, 150, self[0x16f]), JUtility::TColor(150, 150, 150, self[0x173]));
        (*(J2DPane**)(self + 4))->search(*window)->setAlpha(200);
    }
    (*(J2DPane**)(self + 4))->search(sPadhuTags[self[0x138]])->hide();
    (*(J2DPane**)(self + 4))->search(sPhuTags[self[0x138]])->hide();
    (*(J2DPane**)(self + 4))->search(sPadvw1Tags[self[0x138]])->setAlpha(0);
    (*(J2DPane**)(self + 4))->search(sPadvw2Tags[self[0x138]])->setAlpha(0);
    if (((void**)(self + 0x6c))[self[0x138]] == NULL) {
        f32 height;
        f32 y;
        f32 width;
        f32 pos[3];
        pane = (*(J2DPane**)(self + 4))->search(sPhuTags[self[0x138]]);
        height = pane->mBounds.f.y - pane->mBounds.i.y;
        y = (*(J2DPane**)(self + 4))->search('Ndata06')->getBounds()->i.y +
            (*(J2DPane**)(self + 4))->search(sPhuTags[self[0x138]])->getBounds()->i.y +
            height * lbl_80543E00;
        pane = (*(J2DPane**)(self + 4))->search(sPhuTags[self[0x138]]);
        width = pane->mBounds.f.x - pane->mBounds.i.x;
        pos[0] = (*(J2DPane**)(self + 4))->search('Ndata06')->getBounds()->i.x +
                 (*(J2DPane**)(self + 4))->search(sPhuTags[self[0x138]])->getBounds()->i.x +
                 width * lbl_80543E00;
        pos[1] = y;
        pos[2] = lbl_80543DFC;
        ((void**)(self + 0x6c))[self[0x138]] = SpawnParticleEffect(0, pos, sItemParticlesA[self[0x138]], 0, 0, 0, 0, 1, lbl_80543E04);
    }
    if (((void**)(self + 0x88))[self[0x138]] == NULL) {
        f32 height;
        f32 width;
        f32 y;
        f32 pos[3];
        pane = (*(J2DPane**)(self + 4))->search(sPhuTags[self[0x138]]);
        height = pane->mBounds.f.y - pane->mBounds.i.y;
        y = (*(J2DPane**)(self + 4))->search('Ndata06')->getBounds()->i.y +
            (*(J2DPane**)(self + 4))->search(sPhuTags[self[0x138]])->getBounds()->i.y +
            height * lbl_80543E00;
        pane = (*(J2DPane**)(self + 4))->search(sPhuTags[self[0x138]]);
        width = pane->mBounds.f.x - pane->mBounds.i.x;
        pos[0] = (*(J2DPane**)(self + 4))->search('Ndata06')->getBounds()->i.x +
                 (*(J2DPane**)(self + 4))->search(sPhuTags[self[0x138]])->getBounds()->i.x +
                 width * lbl_80543E00;
        pos[1] = y;
        pos[2] = lbl_80543DFC;
        ((void**)(self + 0x88))[self[0x138]] = SpawnParticleEffect(0, pos, sItemParticlesB[self[0x138]], 0, 0, 0, 0, 1, lbl_80543E04);
    }
    *(u32*)(((u8**)(self + 0x6c))[self[0x138]] + 0xf4) |= 1;
    *(u32*)(((u8**)(self + 0x6c))[self[0x138]] + 0xf4) |= 2;
    *(u32*)(((u8**)(self + 0x6c))[self[0x138]] + 0xf4) |= 4;
    *(u32*)(((u8**)(self + 0x88))[self[0x138]] + 0xf4) |= 1;
    *(u32*)(((u8**)(self + 0x88))[self[0x138]] + 0xf4) |= 2;
    *(u32*)(((u8**)(self + 0x88))[self[0x138]] + 0xf4) |= 4;
    (*(J2DPane**)(self + 4))->search('Pcul01')->hide();
}
#pragma opt_strength_reduction reset
extern "C" u8 fn_8044D290(u8* p) { return p[0x140]; }

extern "C" void fn_80134D20(u8*, s32);
extern u8* gGameContext;
extern "C" MenuTables8044 lbl_80490FC8;
extern "C" void* SpawnParticleEffect(void*, f32*, u16, s32, s32, s32, s32, s32, f32);
extern f32 lbl_80543E00;
extern f32 lbl_80543E04;
extern "C" const u16 lbl_80543DD8[4];
#pragma opt_strength_reduction off
#pragma opt_common_subs reset
#pragma opt_propagation reset
#pragma peephole reset
// Prepare the player pane transition and create its particle emitter if needed.
extern "C" void fn_8044D298(u8* menu, int playerIndex) {
    const u64* pictureTag;
    const u64* windowTag;
    s32 panelIndex;
    J2DPane* playerPane;
    f32 height;
    f32 width;
    if (playerIndex < 0) {
        return;
    }
    if (playerIndex > 3) {
        return;
    }
    fn_80134D20(gGameContext, 0);
    menu[0x140] = 1;
    menu[0x137] = 1;
    *(s16*)(menu + 0x134) = 0;
    menu[0x138] = playerIndex;
    pictureTag = sMenuPictureTags;
    windowTag = sMenuWindowTags;
    for (panelIndex = 0; panelIndex < 3; panelIndex++, pictureTag++, windowTag++) {
        ((J2DPicture*)(*(J2DPane**)(menu + 4))->search(*pictureTag))->setBlackWhite(
            JUtility::TColor(0, 0, 0, menu[0x157]),
            JUtility::TColor(100, 100, 100, menu[0x15f]));
        ((J2DWindow*)(*(J2DPane**)(menu + 4))->search(*windowTag))->setBlackWhite(
            JUtility::TColor(80, 80, 80, menu[0x147]),
            JUtility::TColor(80, 80, 80, menu[0x14f]));
        ((J2DWindow*)(*(J2DPane**)(menu + 4))->search(*windowTag))->setContentsColor(
            JUtility::TColor(150, 150, 150, menu[0x167]),
            JUtility::TColor(150, 150, 150, menu[0x16b]),
            JUtility::TColor(150, 150, 150, menu[0x16f]),
            JUtility::TColor(150, 150, 150, menu[0x173]));
        (*(J2DPane**)(menu + 4))->search(*windowTag)->setAlpha(200);
    }
    (*(J2DPane**)(menu + 4))->search(sPj2Tags[menu[0x138]])->show();
    (*(J2DPane**)(menu + 4))->search(sPj2Tags[menu[0x138]])->setAlpha(0);
    (*(J2DPane**)(menu + 4))->search(sPj1Tags[menu[0x138]])->setAlpha(0);
    (*(J2DPane**)(menu + 4))->search(sPj3Tags[menu[0x138]])->setAlpha(0);
    if (((void**)(menu + 0xb0))[menu[0x138]] == NULL) {
        f32 effectPosition[3];
        playerPane = (*(J2DPane**)(menu + 4))->search(sPj1Tags[menu[0x138]]);
        height = playerPane->mBounds.f.y - playerPane->mBounds.i.y;
        height = (*(J2DPane**)(menu + 4))->search(sPj1Tags[menu[0x138]])->getBounds()->i.y +
                 ((*(J2DPane**)(menu + 4))->search('Ndataj01')->getBounds()->i.y +
                  (*(J2DPane**)(menu + 4))->search(sPj2Tags[menu[0x138]])->getBounds()->i.y) +
                 height * lbl_80543E00;
        playerPane = (*(J2DPane**)(menu + 4))->search(sPj1Tags[menu[0x138]]);
        width = playerPane->mBounds.f.x - playerPane->mBounds.i.x;
        effectPosition[0] = (*(J2DPane**)(menu + 4))->search(sPj1Tags[menu[0x138]])->getBounds()->i.x +
                 ((*(J2DPane**)(menu + 4))->search('Ndataj01')->getBounds()->i.x +
                  (*(J2DPane**)(menu + 4))->search(sPj2Tags[menu[0x138]])->getBounds()->i.x) +
                 width * lbl_80543E00;
        effectPosition[1] = height;
        effectPosition[2] = lbl_80543DFC;
        ((void**)(menu + 0xb0))[menu[0x138]] = SpawnParticleEffect(0, effectPosition, lbl_80543DD8[menu[0x138]], 0, 0, 0, 0, 1, lbl_80543E04);
    }
    ((JPABaseEmitter**)(menu + 0xb0))[menu[0x138]]->mFlags |= JPAEMIT_StopEmitting;
    ((JPABaseEmitter**)(menu + 0xb0))[menu[0x138]]->mFlags |= JPAEMIT_StopCalc;
    ((JPABaseEmitter**)(menu + 0xb0))[menu[0x138]]->mFlags |= JPAEMIT_StopDraw;
    (*(J2DPane**)(menu + 4))->search('Pcul01')->hide();
}

#pragma opt_strength_reduction reset
#pragma opt_common_subs reset
#pragma opt_propagation reset
#pragma peephole reset
extern "C" u32 GetSharedArchiveResource(u32, void*);
extern "C" char gGameSharedState[];
static inline void MenuSetContentsColor8044(J2DWindow* window, const J2DWindow::TContentsColor& color) {
    window->setContentsColor(color.mColorA, color.mColorB, color.mColorC, color.mColorD);
}
// Shows `value` on the five digits of the rupee counter, without leading zeros.
static inline void MenuSetRupyNum8044(u8* self, s32 value) {
    s32 div = 10000;
    bool first = true;
    for (s32 i = 0; i < 6; i++) {
        (*(J2DPane**)(self + 4))->search(sPrsTags[i])->hide();
        (*(J2DPane**)(self + 4))->search(sPrskTags[i])->hide();
    }
    for (s32 i = 0; i < 5; i++) {
        s32 digit = value / div;
        value %= div;
        div /= 10;
        if (first && digit == 0 && i < 4) {
            continue;
        }
        if (first) {
            first = false;
        }
        u32 img = GetSharedArchiveResource('TIMG', (void*)sRupyNumNames[digit]);
        ((J2DPicture*)(*(J2DPane**)(self + 4))->search(sPrsTags[i]))->changeTexture((const ResTIMG*)img, 0);
        ((J2DPicture*)(*(J2DPane**)(self + 4))->search(sPrskTags[i]))->changeTexture((const ResTIMG*)img, 0);
        (*(J2DPane**)(self + 4))->search(sPrsTags[i])->show();
        (*(J2DPane**)(self + 4))->search(sPrskTags[i])->show();
    }
}
extern "C" u8* GetAreaManager(void);
// Rupees still missing from the 2000 of a full counter.
static inline s32 MenuRestRupy8044(u8* self) {
    s32 rest = 2000 - *(s32*)(self + 0x11c);
    if (rest < 0) {
        rest = 0;
    }
    return rest;
}

#pragma dont_inline on
extern "C" u8 gSaveSlots[];
extern "C" void* lbl_804B1D30[];
extern "C" u8 gMenuSettings[];
extern "C" const u16 lbl_80543DE0[4];
extern "C" const u16 lbl_80543DE8[4];
extern "C" const u16 lbl_80543DF0[4];
extern "C" s32 fn_80236100(s32);
extern "C" s32 Game_CountActivePlayers(u8*);
extern "C" s32 fn_80237060(s32);
extern "C" u8 fn_802DE814(void);
extern f32 lbl_80543E08;
extern "C" void fn_8044D894(u8* self) {
    s32 sel;

    for (int i = 0; i < 3; i++) {
        if (i == *(s16*)(self + 0xf8)) {
            ((J2DPicture*)(*(J2DPane**)(self + 4))->search(sMenuPictureTags[i]))->setBlackWhite(*(JUtility::TColor*)(self + 0x154), *(JUtility::TColor*)(self + 0x15c));
            ((J2DWindow*)(*(J2DPane**)(self + 4))->search(sMenuWindowTags[i]))->setBlackWhite(*(JUtility::TColor*)(self + 0x144), *(JUtility::TColor*)(self + 0x14c));
            J2DWindow::TContentsColor color = *(J2DWindow::TContentsColor*)(self + 0x164);
            MenuSetContentsColor8044((J2DWindow*)(*(J2DPane**)(self + 4))->search(sMenuWindowTags[i]), color);
            (*(J2DPane**)(self + 4))->search(sMenuWindowTags[i])->setAlpha(255);
        } else {
            ((J2DPicture*)(*(J2DPane**)(self + 4))->search(sMenuPictureTags[i]))->setBlackWhite(*(JUtility::TColor*)(self + 0x158), *(JUtility::TColor*)(self + 0x160));
            ((J2DWindow*)(*(J2DPane**)(self + 4))->search(sMenuWindowTags[i]))->setBlackWhite(*(JUtility::TColor*)(self + 0x148), *(JUtility::TColor*)(self + 0x150));
            J2DWindow::TContentsColor color = *(J2DWindow::TContentsColor*)(self + 0x174);
            MenuSetContentsColor8044((J2DWindow*)(*(J2DPane**)(self + 4))->search(sMenuWindowTags[i]), color);
            (*(J2DPane**)(self + 4))->search(sMenuWindowTags[i])->setAlpha(200);
        }
    }

    s32 count = 0;
    for (int i = 0; i < 8; i++) {
        bool set = (GetAreaManager()[0x131f8] & (u8)(1 << i)) != 0;
        if (set) {
            count++;
        }
    }

    if (gSaveSlots[*(s32*)(gSaveSlots + 0x10) * 0xc8 + 0x87] & 1) {
        s32 tens;
        s32 ones;
        const ResTIMG* img;
        (*(J2DPane**)(*(u8**)(self + 0x2c) + 4))->show();
        (*(J2DPane**)(*(u8**)(self + 0x30) + 4))->show();
        tens = *(u8*)(gGameSharedState + SHARED_FLAG_OFFSET(0x24f)) / 10;
        ones = *(u8*)(gGameSharedState + SHARED_FLAG_OFFSET(0x24f)) % 10;
        img = (const ResTIMG*)GetSharedArchiveResource('TIMG', (void*)sRupyNumNames[tens]);
        ((J2DPicture*)(*(J2DPane**)(self + 4))->search('Pfsk01'))->changeTexture(img, 0);
        ((J2DPicture*)(*(J2DPane**)(self + 4))->search('Pfs01'))->changeTexture(img, 0);
        img = (const ResTIMG*)GetSharedArchiveResource('TIMG', (void*)sRupyNumNames[ones]);
        ((J2DPicture*)(*(J2DPane**)(self + 4))->search('Pfsk02'))->changeTexture(img, 0);
        ((J2DPicture*)(*(J2DPane**)(self + 4))->search('Pfs02'))->changeTexture(img, 0);
    } else {
        (*(J2DPane**)(*(u8**)(self + 0x2c) + 4))->hide();
        (*(J2DPane**)(*(u8**)(self + 0x30) + 4))->hide();
    }

    MenuClearEmitters8044(self);

    sel = -1;
    if (*(s32*)(gGameSharedState + SHARED_STAGE) < 7 && *(s32*)(gGameSharedState + SHARED_STAGE_PART) == 3) {
        sel = *(s32*)(gGameSharedState + SHARED_STAGE);
    } else {
        s16 v = *(s16*)(gMenuSettings + 0x2ec);
        if (v > 0 && v <= 7) {
            sel = v - 1;
        }
    }
    if (sel >= 0) {
        if (((MenuEmitters8044*)self)->c[0] == NULL) {
            f32 height;
            f32 y;
            f32 width;
            f32 pos[3];
            J2DPane* pane = (*(J2DPane**)(self + 4))->search(sPhuTags[sel]);
            height = pane->mBounds.f.y - pane->mBounds.i.y;
            y = (*(J2DPane**)(self + 4))->search('Ndata06')->getBounds()->i.y +
                (*(J2DPane**)(self + 4))->search(sPhuTags[sel])->getBounds()->i.y + height * lbl_80543E00;
            pane = (*(J2DPane**)(self + 4))->search(sPhuTags[sel]);
            width = pane->mBounds.f.x - pane->mBounds.i.x;
            pos[0] = (*(J2DPane**)(self + 4))->search('Ndata06')->getBounds()->i.x +
                     (*(J2DPane**)(self + 4))->search(sPhuTags[sel])->getBounds()->i.x + width * lbl_80543E00;
            pos[1] = y;
            pos[2] = lbl_80543DFC;
            ((MenuEmitters8044*)self)->c[0] = (JPABaseEmitter*)SpawnParticleEffect(0, pos, sSelectParticlesA[sel], 0, 0, 0, 0, 1, lbl_80543E04);
            *(u32*)((u8*)((MenuEmitters8044*)self)->c[0] + 0xf4) |= 0x40;
            *(u32*)((u8*)((MenuEmitters8044*)self)->c[0] + 0xf4) |= 1;
            *(u32*)((u8*)((MenuEmitters8044*)self)->c[0] + 0xf4) |= 2;
            *(u32*)((u8*)((MenuEmitters8044*)self)->c[0] + 0xf4) |= 4;
        }
        if (((MenuEmitters8044*)self)->c[1] == NULL) {
            f32 height;
            f32 width;
            f32 y;
            f32 pos[3];
            J2DPane* pane = (*(J2DPane**)(self + 4))->search(sPhuTags[sel]);
            height = pane->mBounds.f.y - pane->mBounds.i.y;
            y = (*(J2DPane**)(self + 4))->search('Ndata06')->getBounds()->i.y +
                (*(J2DPane**)(self + 4))->search(sPhuTags[sel])->getBounds()->i.y + height * lbl_80543E00;
            pane = (*(J2DPane**)(self + 4))->search(sPhuTags[sel]);
            width = pane->mBounds.f.x - pane->mBounds.i.x;
            pos[0] = (*(J2DPane**)(self + 4))->search('Ndata06')->getBounds()->i.x +
                     (*(J2DPane**)(self + 4))->search(sPhuTags[sel])->getBounds()->i.x + width * lbl_80543E00;
            pos[1] = y;
            pos[2] = lbl_80543DFC;
            ((MenuEmitters8044*)self)->c[1] = (JPABaseEmitter*)SpawnParticleEffect(0, pos, sSelectParticlesB[sel], 0, 0, 0, 0, 1, lbl_80543E04);
            *(u32*)((u8*)((MenuEmitters8044*)self)->c[1] + 0xf4) |= 0x40;
            *(u32*)((u8*)((MenuEmitters8044*)self)->c[1] + 0xf4) |= 1;
            *(u32*)((u8*)((MenuEmitters8044*)self)->c[1] + 0xf4) |= 2;
            *(u32*)((u8*)((MenuEmitters8044*)self)->c[1] + 0xf4) |= 4;
        }
        if (((MenuEmitters8044*)self)->c[2] == NULL) {
            f32 height;
            f32 width;
            f32 y;
            f32 pos[3];
            J2DPane* pane = (*(J2DPane**)(self + 4))->search(sPhuTags[sel]);
            height = pane->mBounds.f.y - pane->mBounds.i.y;
            y = (*(J2DPane**)(self + 4))->search('Ndata06')->getBounds()->i.y +
                (*(J2DPane**)(self + 4))->search(sPhuTags[sel])->getBounds()->i.y + height * lbl_80543E00;
            pane = (*(J2DPane**)(self + 4))->search(sPhuTags[sel]);
            width = pane->mBounds.f.x - pane->mBounds.i.x;
            pos[0] = (*(J2DPane**)(self + 4))->search('Ndata06')->getBounds()->i.x +
                     (*(J2DPane**)(self + 4))->search(sPhuTags[sel])->getBounds()->i.x + width * lbl_80543E00;
            pos[1] = y;
            pos[2] = lbl_80543DFC;
            ((MenuEmitters8044*)self)->c[2] = (JPABaseEmitter*)SpawnParticleEffect(0, pos, sSelectParticlesC[sel], 0, 0, 0, 0, 1, lbl_80543E04);
            *(u32*)((u8*)((MenuEmitters8044*)self)->c[2] + 0xf4) |= 0x40;
            *(u32*)((u8*)((MenuEmitters8044*)self)->c[2] + 0xf4) |= 1;
            *(u32*)((u8*)((MenuEmitters8044*)self)->c[2] + 0xf4) |= 2;
            *(u32*)((u8*)((MenuEmitters8044*)self)->c[2] + 0xf4) |= 4;
        }
    }

    sel = -1;
    if (*(s32*)(gGameSharedState + SHARED_STAGE) == 3 && *(s32*)(gGameSharedState + SHARED_STAGE_PART) == 0) {
        sel = 0;
    } else if (*(s32*)(gGameSharedState + SHARED_STAGE) == 4 && *(s32*)(gGameSharedState + SHARED_STAGE_PART) == 1) {
        sel = 1;
    } else if (*(s32*)(gGameSharedState + SHARED_STAGE) == 5 && *(s32*)(gGameSharedState + SHARED_STAGE_PART) == 0) {
        sel = 2;
    } else if (*(s32*)(gGameSharedState + SHARED_STAGE) == 6 && *(s32*)(gGameSharedState + SHARED_STAGE_PART) == 0) {
        sel = 3;
    } else {
        s16 v = *(s16*)(gMenuSettings + 0x2ec);
        if (v >= 8) {
            sel = v - 8;
        }
    }
    if (sel >= 0) {
        if (((MenuEmitters8044*)self)->e[0] == NULL) {
            f32 height;
            f32 width;
            f32 y;
            f32 pos[3];
            J2DPane* pane = (*(J2DPane**)(self + 4))->search(sPj1Tags[sel]);
            height = pane->mBounds.f.y - pane->mBounds.i.y;
            y = (*(J2DPane**)(self + 4))->search(sPj1Tags[sel])->getBounds()->i.y +
                ((*(J2DPane**)(self + 4))->search('Ndataj01')->getBounds()->i.y +
                 (*(J2DPane**)(self + 4))->search(sPj2Tags[sel])->getBounds()->i.y) + height * lbl_80543E00;
            pane = (*(J2DPane**)(self + 4))->search(sPj1Tags[sel]);
            width = pane->mBounds.f.x - pane->mBounds.i.x;
            pos[0] = (*(J2DPane**)(self + 4))->search(sPj1Tags[sel])->getBounds()->i.x +
                     ((*(J2DPane**)(self + 4))->search('Ndataj01')->getBounds()->i.x +
                      (*(J2DPane**)(self + 4))->search(sPj2Tags[sel])->getBounds()->i.x) + width * lbl_80543E00;
            pos[1] = y;
            pos[2] = lbl_80543DFC;
            ((MenuEmitters8044*)self)->e[0] = (JPABaseEmitter*)SpawnParticleEffect(0, pos, lbl_80543DE0[sel], 0, 0, 0, 0, 1, lbl_80543E04);
            *(u32*)((u8*)((MenuEmitters8044*)self)->e[0] + 0xf4) |= 0x40;
            *(u32*)((u8*)((MenuEmitters8044*)self)->e[0] + 0xf4) |= 1;
            *(u32*)((u8*)((MenuEmitters8044*)self)->e[0] + 0xf4) |= 2;
            *(u32*)((u8*)((MenuEmitters8044*)self)->e[0] + 0xf4) |= 4;
        }
        if (((MenuEmitters8044*)self)->e[1] == NULL) {
            f32 height;
            f32 width;
            f32 y;
            f32 pos[3];
            J2DPane* pane = (*(J2DPane**)(self + 4))->search(sPj1Tags[sel]);
            height = pane->mBounds.f.y - pane->mBounds.i.y;
            y = (*(J2DPane**)(self + 4))->search(sPj1Tags[sel])->getBounds()->i.y +
                ((*(J2DPane**)(self + 4))->search('Ndataj01')->getBounds()->i.y +
                 (*(J2DPane**)(self + 4))->search(sPj2Tags[sel])->getBounds()->i.y) + height * lbl_80543E00;
            pane = (*(J2DPane**)(self + 4))->search(sPj1Tags[sel]);
            width = pane->mBounds.f.x - pane->mBounds.i.x;
            pos[0] = (*(J2DPane**)(self + 4))->search(sPj1Tags[sel])->getBounds()->i.x +
                     ((*(J2DPane**)(self + 4))->search('Ndataj01')->getBounds()->i.x +
                      (*(J2DPane**)(self + 4))->search(sPj2Tags[sel])->getBounds()->i.x) + width * lbl_80543E00;
            pos[1] = y;
            pos[2] = lbl_80543DFC;
            ((MenuEmitters8044*)self)->e[1] = (JPABaseEmitter*)SpawnParticleEffect(0, pos, lbl_80543DE8[sel], 0, 0, 0, 0, 1, lbl_80543E04);
            *(u32*)((u8*)((MenuEmitters8044*)self)->e[1] + 0xf4) |= 0x40;
            *(u32*)((u8*)((MenuEmitters8044*)self)->e[1] + 0xf4) |= 1;
            *(u32*)((u8*)((MenuEmitters8044*)self)->e[1] + 0xf4) |= 2;
            *(u32*)((u8*)((MenuEmitters8044*)self)->e[1] + 0xf4) |= 4;
        }
        if (((MenuEmitters8044*)self)->e[2] == NULL) {
            f32 height;
            f32 width;
            f32 y;
            f32 pos[3];
            J2DPane* pane = (*(J2DPane**)(self + 4))->search(sPj1Tags[sel]);
            height = pane->mBounds.f.y - pane->mBounds.i.y;
            y = (*(J2DPane**)(self + 4))->search(sPj1Tags[sel])->getBounds()->i.y +
                ((*(J2DPane**)(self + 4))->search('Ndataj01')->getBounds()->i.y +
                 (*(J2DPane**)(self + 4))->search(sPj2Tags[sel])->getBounds()->i.y) + height * lbl_80543E00;
            pane = (*(J2DPane**)(self + 4))->search(sPj1Tags[sel]);
            width = pane->mBounds.f.x - pane->mBounds.i.x;
            pos[0] = (*(J2DPane**)(self + 4))->search(sPj1Tags[sel])->getBounds()->i.x +
                     ((*(J2DPane**)(self + 4))->search('Ndataj01')->getBounds()->i.x +
                      (*(J2DPane**)(self + 4))->search(sPj2Tags[sel])->getBounds()->i.x) + width * lbl_80543E00;
            pos[1] = y;
            pos[2] = lbl_80543DFC;
            ((MenuEmitters8044*)self)->e[2] = (JPABaseEmitter*)SpawnParticleEffect(0, pos, lbl_80543DF0[sel], 0, 0, 0, 0, 1, lbl_80543E04);
            *(u32*)((u8*)((MenuEmitters8044*)self)->e[2] + 0xf4) |= 0x40;
            *(u32*)((u8*)((MenuEmitters8044*)self)->e[2] + 0xf4) |= 1;
            *(u32*)((u8*)((MenuEmitters8044*)self)->e[2] + 0xf4) |= 2;
            *(u32*)((u8*)((MenuEmitters8044*)self)->e[2] + 0xf4) |= 4;
        }
    }

    for (int i = 0; i < 7; i++) {
        if (i < count) {
            (*(J2DPane**)(self + 4))->search(sPadhuTags[i])->hide();
            (*(J2DPane**)(self + 4))->search(sPhuTags[i])->hide();
            if (*(JPABaseEmitter**)(self + 0x6c + i * 4) == NULL) {
                f32 height;
                f32 width;
                f32 y;
                f32 pos[3];
                J2DPane* pane = (*(J2DPane**)(self + 4))->search(sPhuTags[i]);
                height = pane->mBounds.f.y - pane->mBounds.i.y;
                y = (*(J2DPane**)(self + 4))->search('Ndata06')->getBounds()->i.y +
                    (*(J2DPane**)(self + 4))->search(sPhuTags[i])->getBounds()->i.y + height * lbl_80543E00;
                pane = (*(J2DPane**)(self + 4))->search(sPhuTags[i]);
                width = pane->mBounds.f.x - pane->mBounds.i.x;
                pos[0] = (*(J2DPane**)(self + 4))->search('Ndata06')->getBounds()->i.x +
                         (*(J2DPane**)(self + 4))->search(sPhuTags[i])->getBounds()->i.x + width * lbl_80543E00;
                pos[1] = y;
                pos[2] = lbl_80543DFC;
                *(JPABaseEmitter**)(self + 0x6c + i * 4) = (JPABaseEmitter*)SpawnParticleEffect(0, pos, sItemParticlesA[i], 0, 0, 0, 0, 1, lbl_80543E04);
            }
            if (*(JPABaseEmitter**)(self + 0x88 + i * 4) == NULL) {
                f32 height;
                f32 width;
                f32 y;
                f32 pos[3];
                J2DPane* pane = (*(J2DPane**)(self + 4))->search(sPhuTags[i]);
                height = pane->mBounds.f.y - pane->mBounds.i.y;
                y = (*(J2DPane**)(self + 4))->search('Ndata06')->getBounds()->i.y +
                    (*(J2DPane**)(self + 4))->search(sPhuTags[i])->getBounds()->i.y + height * lbl_80543E00;
                pane = (*(J2DPane**)(self + 4))->search(sPhuTags[i]);
                width = pane->mBounds.f.x - pane->mBounds.i.x;
                pos[0] = (*(J2DPane**)(self + 4))->search('Ndata06')->getBounds()->i.x +
                         (*(J2DPane**)(self + 4))->search(sPhuTags[i])->getBounds()->i.x + width * lbl_80543E00;
                pos[1] = y;
                pos[2] = lbl_80543DFC;
                *(JPABaseEmitter**)(self + 0x88 + i * 4) = (JPABaseEmitter*)SpawnParticleEffect(0, pos, sItemParticlesB[i], 0, 0, 0, 0, 1, lbl_80543E04);
            }
        } else {
            (*(J2DPane**)(self + 4))->search(sPadhuTags[i])->show();
            (*(J2DPane**)(self + 4))->search(sPhuTags[i])->show();
        }
    }

    for (int i = 0; i < 4; i++) {
        bool set = (GetAreaManager()[0x131f7] & (u8)(1 << i)) != 0;
        if (set) {
            (*(J2DPane**)(self + 4))->search(sPj2Tags[i])->show();
            if (*(JPABaseEmitter**)(self + 0xb0 + i * 4) == NULL) {
                f32 height;
                f32 width;
                f32 y;
                f32 pos[3];
                J2DPane* pane = (*(J2DPane**)(self + 4))->search(sPj1Tags[i]);
                height = pane->mBounds.f.y - pane->mBounds.i.y;
                y = (*(J2DPane**)(self + 4))->search(sPj1Tags[i])->getBounds()->i.y +
                    ((*(J2DPane**)(self + 4))->search('Ndataj01')->getBounds()->i.y +
                     (*(J2DPane**)(self + 4))->search(sPj2Tags[i])->getBounds()->i.y) + height * lbl_80543E00;
                pane = (*(J2DPane**)(self + 4))->search(sPj1Tags[i]);
                width = pane->mBounds.f.x - pane->mBounds.i.x;
                pos[0] = (*(J2DPane**)(self + 4))->search(sPj1Tags[i])->getBounds()->i.x +
                         ((*(J2DPane**)(self + 4))->search('Ndataj01')->getBounds()->i.x +
                          (*(J2DPane**)(self + 4))->search(sPj2Tags[i])->getBounds()->i.x) + width * lbl_80543E00;
                pos[1] = y;
                pos[2] = lbl_80543DFC;
                *(JPABaseEmitter**)(self + 0xb0 + i * 4) = (JPABaseEmitter*)SpawnParticleEffect(0, pos, lbl_80543DD8[i], 0, 0, 0, 0, 1, lbl_80543E04);
            }
        } else {
            (*(J2DPane**)(self + 4))->search(sPj2Tags[i])->hide();
        }
    }

    *(s32*)(self + 0x11c) = 0;
    for (int i = 0; i < Game_CountActivePlayers(gGameContext); i++) {
        *(s32*)(self + 0x11c) += fn_80236100(i);
    }

    if (fn_80237060(0) == 2) {
        MenuSetRupyNum8044(self, 0);
        (*(J2DPane**)(*(u8**)(self + 0x24) + 4))->show();
        (*(J2DPane**)(*(u8**)(self + 0x34) + 4))->hide();
        *(s32*)(self + 0x12c) = *(s16*)(*(u8**)(self + 0xf4) + 6);
        *(f32*)(*(u8**)(self + 0xf4) + 8) = *(s32*)(self + 0x12c);
        self[0x13e] = 1;
        *(f32*)(*(u8**)(self + 0xd0) + 8) = 1.0f;
        (*(J2DPane**)(self + 4))->search('Pswbli')->setAlpha(30);
    } else {
        MenuSetRupyNum8044(self, MenuRestRupy8044(self));
        (*(J2DPane**)(*(u8**)(self + 0x24) + 4))->hide();
        if (fn_802DE814()) {
            (*(J2DPane**)(*(u8**)(self + 0x34) + 4))->hide();
            *(s32*)(self + 0x12c) = 0;
        } else {
            (*(J2DPane**)(*(u8**)(self + 0x34) + 4))->show();
            *(s32*)(self + 0x12c) = (f32)*(s32*)(self + 0x11c) * (f32)*(s16*)(*(u8**)(self + 0xf4) + 6) / 2000.0f;
        }
        *(f32*)(*(u8**)(self + 0xf4) + 8) = *(s32*)(self + 0x12c);
        self[0x13e] = 1;
        *(f32*)(*(u8**)(self + 0xd0) + 8) = 0.0f;
        (*(J2DPane**)(self + 4))->search('Pswbli')->setAlpha(0);
    }

    *(s32*)(self + 0x124) = 0;
    *(f32*)(*(u8**)(self + 0xd8) + 8) = *(s32*)(self + 0x124);
    *(f32*)(*(u8**)(self + 0xdc) + 8) = *(s32*)(self + 0x124);
    *(f32*)(*(u8**)(self + 0xe0) + 8) = *(s32*)(self + 0x124);
    *(f32*)(*(u8**)(self + 0xe4) + 8) = *(s32*)(self + 0x124);
    (*(J2DPane**)(self + 4))->search('Pcul01')->show();
}

#pragma dont_inline reset
extern "C" u8 PaneState_SlideY(void*, s16, u8, f32, f32);
extern "C" u8 fn_80402B10(void*, s16, u8, f32, f32);
extern "C" void PaneState_FadeAlpha(void*, s16, u8, u8);
extern "C" u32 Pad_IsRepeated(void*, s32, s32);
extern "C" u32 Pad_IsTriggered(void*, s32, s32);
extern "C" void PlayMenuSound(void*, s32, s32);
extern "C" void Sound_StopBgm(void*, s32);
extern "C" s32 fn_8019CE40(s32, s32);
extern "C" void fn_80431900(void*, s32, s32, u8*);
extern "C" s32 fn_804317AC(void*);
extern "C" s32 fn_80431740(void*);
extern "C" void fn_80431174(void*, u8);
extern "C" void MsgWindow_ResetTimer(void*);
extern "C" void fn_8013665C(u8*, s32, s32);
extern "C" void fn_80178EB8(void*, void*);
extern "C" void* fn_80453874(void*, f32, f32, f32);
struct EmitPos_8044F680 {
    f32 x, y, z;
    EmitPos_8044F680(f32 a, f32 b, f32 c) { fn_80453874(this, a, b, c); }
};
static inline void* emitPos_8044F680(const EmitPos_8044F680& p) { return (void*)&p; }
extern "C" void fn_80453884(J2DWindow* window, const JUtility::TColor* colors);
extern "C" u8 fn_80453848(u8* p);
extern void* gPadState;
extern f32 lbl_80543E18;
extern f32 lbl_80543E1C;
extern f32 lbl_80543E20;
extern f32 lbl_80543E24;
extern f32 lbl_80543E28;
extern f32 lbl_80543E2C;
extern f32 lbl_80543E30;
extern f32 lbl_80543E34;
extern f32 lbl_80543E38;
extern f32 lbl_80543E3C;
extern "C" void* fn_8044F664(void) {
    if (gCollectMenu != 0) {
        return *(void**)((char*)gCollectMenu + 0x184);
    }
    return (void*)9;
}

// The colours of a window's four corners, copied as plain words.
struct MenuColors8044 {
    u32 color[4];
};
// One of the menu's fifteen moving parts.
struct MenuPart8044 {
    u8 pad[0x28];
    u8 alpha;
};
// A gauge's animation: its length and its current frame.
struct MenuGauge8044 {
    u8 pad[6];
    s16 length;
    f32 frame;
};
struct MenuLines8044 {
    u8 pad0[8];
    MenuPart8044* back;
    u8 pad1[0xd8 - 0xc];
    MenuGauge8044* gauge[4];
    u8 pad2[0x108 - 0xe8];
    f32 y[3];
};
// The menu's tuning values.
struct MenuHio8044 {
    u8 pad0[0x8c];
    s16 hideTime;
    u8 pad1[0x94 - 0x8e];
    s16 closeTime;
    u8 pad2[0x2ea - 0x96];
    s16 jewelWait;
};

extern "C" u32 fn_8044F680(u8* self)
{
    u8 done;
    s16 delay;
    s32 speed;
    s16 step;
    f32 x, height, width, jewelHeight, jewelWidth;
    *(s32*)(self + 0x184) = 9;
    delay = *(s16*)(gMenuSettings + 0x238);
    done = 0;
    speed = *(s16*)(gMenuSettings + 0x23c);
    step = *(s16*)(gMenuSettings + 0x23a);
    if (*(s16*)(self + 0xfa) == 2 || *(s16*)(self + 0xfa) == 3) {
        if (self[0x137] == 0) {
            if (*(s16*)(self + 0xfe) == 0) {
                PaneState_MoveFromCenter(*(void**)(self + 0x44), lbl_80543DFC, lbl_80543DFC);
            }
            (*(s16*)(self + 0xfe))++;
            if (*(s16*)(self + 0xfe) >= delay) {
                for (int i = 0; i < 3; i++) {
                    if (*(s16*)(self + 0xfe) >= delay + i * step) {
                        if (i == 2) {
                            done = fn_80402B10(*(void**)(self + 0x48 + i * 4), speed, 0, lbl_80543DF8, lbl_80543DFC);
                        } else {
                            fn_80402B10(*(void**)(self + 0x48 + i * 4), speed, 0, lbl_80543DF8, lbl_80543DFC);
                        }
                        fn_80402B10(*(void**)(self + 0x60 + i * 4), speed, 0, lbl_80543DF8, lbl_80543DFC);
                        PaneState_FadeAlpha(*(void**)(self + 0x48 + i * 4), speed, 0, *(u8*)(*(u8**)(self + 0x48 + i * 4) + 0x28));
                        PaneState_FadeAlpha(*(void**)(self + 0x54 + i * 4), speed, 0, *(u8*)(*(u8**)(self + 0x54 + i * 4) + 0x28));
                        PaneState_FadeAlpha(*(void**)(self + 0x60 + i * 4), speed, 0, *(u8*)(*(u8**)(self + 0x60 + i * 4) + 0x28));
                        if (i == *(s16*)(self + 0xf8)) {
                            x = (*(J2DPane**)(*(u8**)(self + 0x48 + i * 4) + 4))->getBounds()->i.x;
                            (*(UlPane**)(self + 4))->find('Pcul01')
                                ->move(*(f32*)(self + 0x114) + (x - *(f32*)(*(u8**)(self + 0x48 + i * 4) + 8)),
                                       *(f32*)(self + 0x118) + *(f32*)(self + 0x108 + *(s16*)(self + 0xf8) * 4));
                        }
                    }
                }
            }
        } else {
            for (int i = 0; i < 3; i++) {
                PaneState_MoveFromCenter(*(void**)(self + 0x48 + i * 4), lbl_80543DFC, lbl_80543DFC);
                PaneState_MoveFromCenter(*(void**)(self + 0x60 + i * 4), lbl_80543DFC, lbl_80543DFC);
                (*(UlPane**)(*(u8**)(self + 0x48 + i * 4) + 4))->setAlpha(*(u8*)(*(u8**)(self + 0x48 + i * 4) + 0x28));
                (*(UlPane**)(*(u8**)(self + 0x54 + i * 4) + 4))->setAlpha(*(u8*)(*(u8**)(self + 0x54 + i * 4) + 0x28));
                (*(UlPane**)(*(u8**)(self + 0x60 + i * 4) + 4))->setAlpha(*(u8*)(*(u8**)(self + 0x60 + i * 4) + 0x28));
            }
            (*(UlPane**)(self + 4))->find('Pcul01')
                ->move(*(f32*)(self + 0x114),
                       *(f32*)(self + 0x118) + ((f32*)(self + 0x108))[*(s16*)(self + 0xf8)]);
            done = 1;
        }
    }

    switch (*(s16*)(self + 0xfa)) {
    case 2:
        if (self[0x137] == 0) {
            PaneState_FadeAlpha(*(void**)(self + 8), 0x10, 0, *(u8*)(*(u8**)(self + 8) + 0x28));
            u8 ok = PaneState_SlideY(*(void**)(self + 0xc), 0x10, 0, lbl_80543E18, *(s16*)(gMenuSettings + 0x90));
            for (int i = 1; i < 15; i++) {
                if (i != 14) {
                    PaneState_SlideY(*(void**)(self + 0xc + i * 4), 0x10, 0, lbl_80543E18, *(s16*)(gMenuSettings + 0x90));
                }
            }
            if (ok) {
                *(s16*)(*(u8**)(self + 0xc) + 0x22) = 0;
                *(s16*)(*(u8**)(self + 0x10) + 0x22) = 0;
                *(s16*)(*(u8**)(self + 0x14) + 0x22) = 0;
                *(s16*)(*(u8**)(self + 0x18) + 0x22) = 0;
                *(s16*)(*(u8**)(self + 0x1c) + 0x22) = 0;
                *(s16*)(*(u8**)(self + 0x20) + 0x22) = 0;
                *(s16*)(*(u8**)(self + 0x24) + 0x22) = 0;
                *(s16*)(*(u8**)(self + 0x28) + 0x22) = 0;
                *(s16*)(*(u8**)(self + 0x2c) + 0x22) = 0;
                *(s16*)(*(u8**)(self + 0x30) + 0x22) = 0;
                *(s16*)(*(u8**)(self + 0x34) + 0x22) = 0;
                *(s16*)(*(u8**)(self + 0x38) + 0x22) = 0;
                *(s16*)(*(u8**)(self + 0x3c) + 0x22) = 0;
                *(s16*)(*(u8**)(self + 0x40) + 0x22) = 0;
                *(s16*)(*(u8**)(self + 0x44) + 0x22) = 0;
                *(s16*)(self + 0xfa) = 3;
            }
        } else {
            PaneState_FadeAlpha(*(void**)(self + 8), *(s16*)(gMenuSettings + 0x8c), 0, *(volatile u8*)(*(u8**)(self + 8) + 0x28));
            u8 ok = PaneState_SlideY(*(void**)(self + 0xc), *(s16*)(gMenuSettings + 0x8c), 0, lbl_80543E18, lbl_80543DFC);
            for (int i = 1; i < 15; i++) {
                PaneState_SlideY(*(void**)(self + 0xc + i * 4), *(s16*)(gMenuSettings + 0x8c), 0, lbl_80543E18, lbl_80543DFC);
            }
            if (ok) {
                *(s16*)(*(u8**)(self + 0xc) + 0x22) = 0;
                *(s16*)(*(u8**)(self + 0x10) + 0x22) = 0;
                *(s16*)(*(u8**)(self + 0x14) + 0x22) = 0;
                *(s16*)(*(u8**)(self + 0x18) + 0x22) = 0;
                *(s16*)(*(u8**)(self + 0x1c) + 0x22) = 0;
                *(s16*)(*(u8**)(self + 0x20) + 0x22) = 0;
                *(s16*)(*(u8**)(self + 0x24) + 0x22) = 0;
                *(s16*)(*(u8**)(self + 0x28) + 0x22) = 0;
                *(s16*)(*(u8**)(self + 0x2c) + 0x22) = 0;
                *(s16*)(*(u8**)(self + 0x30) + 0x22) = 0;
                *(s16*)(*(u8**)(self + 0x34) + 0x22) = 0;
                *(s16*)(*(u8**)(self + 0x38) + 0x22) = 0;
                *(s16*)(*(u8**)(self + 0x3c) + 0x22) = 0;
                *(s16*)(*(u8**)(self + 0x40) + 0x22) = 0;
                *(s16*)(*(u8**)(self + 0x44) + 0x22) = 0;
                if (self[0x137] == 1) {
                    *(s16*)(self + 0xfa) = 14;
                } else {
                    *(s16*)(self + 0xfa) = 15;
                }
            }
        }
        break;
    case 3: {
        u8 ok = PaneState_SlideY(*(void**)(self + 0xc), *(s16*)(gMenuSettings + 0x8e), 2, *(s16*)(gMenuSettings + 0x90), lbl_80543DFC);
        for (int i = 1; i < 15; i++) {
            if (i != 14 || self[0x137] != 0) {
                PaneState_SlideY(*(void**)(self + 0xc + i * 4), *(s16*)(gMenuSettings + 0x8e), 2, *(s16*)(gMenuSettings + 0x90), lbl_80543DFC);
            }
        }
        if (ok) {
            switch (self[0x137]) {
            case 1:
                *(s16*)(self + 0xfa) = 14;
                break;
            case 2:
                *(s16*)(self + 0xfa) = 15;
                break;
            default:
                if (done) {
                    *(s16*)(self + 0xfa) = 5;
                }
                break;
            }
        }
        break;
    }
    case 5: {
        f32 f;
        if (*(s16*)(self + 0xfc) != 0) {
            (*(s16*)(self + 0xfc))++;
            if (*(s16*)(self + 0xfc) > 10) {
                *(s16*)(self + 0xfc) = 0;
            }
        }
        if (*(s16*)(self + 0xf8) > 0 && Pad_IsRepeated(gPadState, 8, -1)) {
            (*(s16*)(self + 0xf8))--;
            *(s16*)(self + 0xfc) = 1;
            *(s16*)(self + 0x132) = 30;
            for (int i = 0; i < 3; i++) {
                if (i == *(s16*)(self + 0xf8)) {
                    ((J2DPicture*)(*(J2DPane**)(self + 4))->search(sMenuPictureTags[i]))->setBlackWhite(*(JUtility::TColor*)(self + 0x154), *(JUtility::TColor*)(self + 0x15c));
                    ((J2DWindow*)(*(J2DPane**)(self + 4))->search(sMenuWindowTags[i]))->setBlackWhite(*(JUtility::TColor*)(self + 0x144), *(JUtility::TColor*)(self + 0x14c));
                    ((void (*)(J2DWindow*, J2DWindow::TContentsColor))fn_80453884)((J2DWindow*)(*(J2DPane**)(self + 4))->search(sMenuWindowTags[i]), *(J2DWindow::TContentsColor*)(self + 0x164));
                    (*(J2DPane**)(self + 4))->search(sMenuWindowTags[i])->setAlpha(255);
                } else {
                    ((J2DPicture*)(*(J2DPane**)(self + 4))->search(sMenuPictureTags[i]))->setBlackWhite(*(JUtility::TColor*)(self + 0x158), *(JUtility::TColor*)(self + 0x160));
                    ((J2DWindow*)(*(J2DPane**)(self + 4))->search(sMenuWindowTags[i]))->setBlackWhite(*(JUtility::TColor*)(self + 0x148), *(JUtility::TColor*)(self + 0x150));
                    ((void (*)(J2DWindow*, J2DWindow::TContentsColor))fn_80453884)((J2DWindow*)(*(J2DPane**)(self + 4))->search(sMenuWindowTags[i]), *(J2DWindow::TContentsColor*)(self + 0x174));
                    (*(J2DPane**)(self + 4))->search(sMenuWindowTags[i])->setAlpha(200);
                }
            }
            PlayMenuSound(gSoundMgr, 0, -1);
        } else if (*(s16*)(self + 0xf8) < 2 && Pad_IsRepeated(gPadState, 4, -1)) {
            (*(s16*)(self + 0xf8))++;
            *(s16*)(self + 0xfc) = 1;
            *(s16*)(self + 0x132) = 30;
            for (int i = 0; i < 3; i++) {
                if (i == *(s16*)(self + 0xf8)) {
                    ((J2DPicture*)(*(J2DPane**)(self + 4))->search(sMenuPictureTags[i]))->setBlackWhite(*(JUtility::TColor*)(self + 0x154), *(JUtility::TColor*)(self + 0x15c));
                    ((J2DWindow*)(*(J2DPane**)(self + 4))->search(sMenuWindowTags[i]))->setBlackWhite(*(JUtility::TColor*)(self + 0x144), *(JUtility::TColor*)(self + 0x14c));
                    ((void (*)(J2DWindow*, J2DWindow::TContentsColor))fn_80453884)((J2DWindow*)(*(J2DPane**)(self + 4))->search(sMenuWindowTags[i]), *(J2DWindow::TContentsColor*)(self + 0x164));
                    (*(J2DPane**)(self + 4))->search(sMenuWindowTags[i])->setAlpha(255);
                } else {
                    ((J2DPicture*)(*(J2DPane**)(self + 4))->search(sMenuPictureTags[i]))->setBlackWhite(*(JUtility::TColor*)(self + 0x158), *(JUtility::TColor*)(self + 0x160));
                    ((J2DWindow*)(*(J2DPane**)(self + 4))->search(sMenuWindowTags[i]))->setBlackWhite(*(JUtility::TColor*)(self + 0x148), *(JUtility::TColor*)(self + 0x150));
                    ((void (*)(J2DWindow*, J2DWindow::TContentsColor))fn_80453884)((J2DWindow*)(*(J2DPane**)(self + 4))->search(sMenuWindowTags[i]), *(J2DWindow::TContentsColor*)(self + 0x174));
                    (*(J2DPane**)(self + 4))->search(sMenuWindowTags[i])->setAlpha(200);
                }
            }
            PlayMenuSound(gSoundMgr, 0, -1);
        } else if (Pad_IsTriggered(gPadState, 0x1100, -1)) {
            if (*(s16*)(self + 0xf8) == 0) {
                *(s16*)(self + 0xfa) = 10;
            } else {
                *(s16*)(self + 0xfa) = 10;
            }
            *(s16*)(self + 0xfc) = 1;
            *(s16*)(self + 0x132) = 30;
            PlayMenuSound(gSoundMgr, 11, -1);
        } else if (Pad_IsTriggered(gPadState, 0x200, -1)) {
            *(s16*)(self + 0xf8) = 0;
            for (int i = 0; i < 3; i++) {
                if (i == *(s16*)(self + 0xf8)) {
                    ((J2DPicture*)(*(J2DPane**)(self + 4))->search(sMenuPictureTags[i]))->setBlackWhite(*(JUtility::TColor*)(self + 0x154), *(JUtility::TColor*)(self + 0x15c));
                    ((J2DWindow*)(*(J2DPane**)(self + 4))->search(sMenuWindowTags[i]))->setBlackWhite(*(JUtility::TColor*)(self + 0x144), *(JUtility::TColor*)(self + 0x14c));
                    ((void (*)(J2DWindow*, J2DWindow::TContentsColor))fn_80453884)((J2DWindow*)(*(J2DPane**)(self + 4))->search(sMenuWindowTags[i]), *(J2DWindow::TContentsColor*)(self + 0x164));
                    (*(J2DPane**)(self + 4))->search(sMenuWindowTags[i])->setAlpha(255);
                } else {
                    ((J2DPicture*)(*(J2DPane**)(self + 4))->search(sMenuPictureTags[i]))->setBlackWhite(*(JUtility::TColor*)(self + 0x158), *(JUtility::TColor*)(self + 0x160));
                    ((J2DWindow*)(*(J2DPane**)(self + 4))->search(sMenuWindowTags[i]))->setBlackWhite(*(JUtility::TColor*)(self + 0x148), *(JUtility::TColor*)(self + 0x150));
                    ((void (*)(J2DWindow*, J2DWindow::TContentsColor))fn_80453884)((J2DWindow*)(*(J2DPane**)(self + 4))->search(sMenuWindowTags[i]), *(J2DWindow::TContentsColor*)(self + 0x174));
                    (*(J2DPane**)(self + 4))->search(sMenuWindowTags[i])->setAlpha(200);
                }
            }
            *(s16*)(self + 0xfa) = 10;
            *(s16*)(self + 0xfc) = 1;
            *(s16*)(self + 0x132) = 30;
            PlayMenuSound(gSoundMgr, 11, -1);
        }
        s16 t = *(s16*)(self + 0xfc);
        s32 v = t < 5 ? t : 10 - t;
        f = lbl_80543E1C * (f32)(v * v) / lbl_80543E20;
        (*(UlPane**)(self + 4))->find('Pcul01')
            ->move(*(f32*)(self + 0x114), f + (*(f32*)(self + 0x118) + ((f32*)(self + 0x108))[*(s16*)(self + 0xf8)]));
        for (int i = 0; i < 3; i++) {
            if (i == *(s16*)(self + 0xf8)) {
                PaneState_MoveFromCenter(*(void**)(self + 0x48 + i * 4), lbl_80543DFC, f);
                PaneState_MoveFromCenter(*(void**)(self + 0x54 + i * 4), lbl_80543DFC, f);
            } else {
                PaneState_MoveFromCenter(*(void**)(self + 0x48 + i * 4), lbl_80543DFC, lbl_80543DFC);
                PaneState_MoveFromCenter(*(void**)(self + 0x54 + i * 4), lbl_80543DFC, lbl_80543DFC);
            }
        }
        break;
    }
    case 15: {
        (*(s16*)(self + 0x134))++;
        s16 t = *(s16*)(self + 0x134);
        if (t < 0xac) {
            if (t == 1) {
                (*(J2DPane**)(self + 4))->search(sPadvw1Tags[self[0x138]])->setAlpha(0);
                (*(J2DPane**)(self + 4))->search(sPadvw2Tags[self[0x138]])->setAlpha(0);
            } else if (t == 10) {
                *(u32*)(*(u8**)(self + 0xa4) + 0xf4) &= ~1;
                *(u32*)(*(u8**)(self + 0xa4) + 0xf4) &= ~2;
                *(u32*)(*(u8**)(self + 0xa4) + 0xf4) &= ~4;
                *(u32*)(*(u8**)(self + 0xa8) + 0xf4) &= ~1;
                *(u32*)(*(u8**)(self + 0xa8) + 0xf4) &= ~2;
                *(u32*)(*(u8**)(self + 0xa8) + 0xf4) &= ~4;
                *(u32*)(*(u8**)(self + 0xac) + 0xf4) &= ~1;
                *(u32*)(*(u8**)(self + 0xac) + 0xf4) &= ~2;
                *(u32*)(*(u8**)(self + 0xac) + 0xf4) &= ~4;
                PlayMenuSound(gSoundMgr, 0x5e, -1);
                if (fn_8019CE40(6, 3) == 0 && self[0x138] == 6) {
                    PlayMenuSound(gSoundMgr, 0x60, -1);
                }
            }
        } else if (t == 0xac) {
            *(u32*)(((u8**)(self + 0x6c))[self[0x138]] + 0xf4) &= ~1;
            *(u32*)(((u8**)(self + 0x6c))[self[0x138]] + 0xf4) &= ~2;
            *(u32*)(((u8**)(self + 0x6c))[self[0x138]] + 0xf4) &= ~4;
            *(u32*)(((u8**)(self + 0x88))[self[0x138]] + 0xf4) &= ~1;
            *(u32*)(((u8**)(self + 0x88))[self[0x138]] + 0xf4) &= ~2;
            *(u32*)(((u8**)(self + 0x88))[self[0x138]] + 0xf4) &= ~4;
            (*(J2DPane**)(self + 4))->search(sPadvw1Tags[self[0x138]])->setAlpha(self[0x139]);
            (*(J2DPane**)(self + 4))->search(sPadvw2Tags[self[0x138]])->setAlpha(self[0x13a]);
        } else if (t == *(s16*)(gMenuSettings + 0x2e8) + 0xac) {
            GetAreaManager()[0x131f8] |= (u8)(1 << self[0x138]);
            *(s16*)(self + 0xfa) = 12;
            *(s16*)(*(u8**)(self + 8) + 0x26) = 0;
        }
        break;
    }
    case 14: {
        (*(s16*)(self + 0x134))++;
        s16 t = *(s16*)(self + 0x134);
        if (t < 20) {
            if (t == 10) {
                *(u32*)(*(u8**)(self + 0xc0) + 0xf4) &= ~1;
                *(u32*)(*(u8**)(self + 0xc0) + 0xf4) &= ~2;
                *(u32*)(*(u8**)(self + 0xc0) + 0xf4) &= ~4;
                *(u32*)(*(u8**)(self + 0xc4) + 0xf4) &= ~1;
                *(u32*)(*(u8**)(self + 0xc4) + 0xf4) &= ~2;
                *(u32*)(*(u8**)(self + 0xc4) + 0xf4) &= ~4;
                *(u32*)(*(u8**)(self + 0xc8) + 0xf4) &= ~1;
                *(u32*)(*(u8**)(self + 0xc8) + 0xf4) &= ~2;
                *(u32*)(*(u8**)(self + 0xc8) + 0xf4) &= ~4;
                PlayMenuSound(gSoundMgr, 0x5d, -1);
                if (fn_8019CE40(6, 0) == 0 && self[0x138] == 3) {
                    PlayMenuSound(gSoundMgr, 0x5f, -1);
                }
            }
            (*(J2DPane**)(self + 4))->search(sPj2Tags[self[0x138]])->setAlpha(0);
            (*(J2DPane**)(self + 4))->search(sPj1Tags[self[0x138]])->setAlpha(0);
            (*(J2DPane**)(self + 4))->search(sPj3Tags[self[0x138]])->setAlpha(0);
        } else {
            if (t == 20) {
                (*(J2DPane**)(self + 4))->search(sPj2Tags[self[0x138]])->setAlpha(self[0x13b]);
                (*(J2DPane**)(self + 4))->search(sPj1Tags[self[0x138]])->setAlpha(self[0x13c]);
                (*(J2DPane**)(self + 4))->search(sPj3Tags[self[0x138]])->setAlpha(self[0x13d]);
            }
            if (*(s16*)(self + 0x134) > 0x50) {
                if (*(s32*)(self + 0x124) < *(s16*)(((u8**)(self + 0xd8))[self[0x138]] + 6) * 2 - 1) {
                    (*(s32*)(self + 0x124))++;
                    s16 duration;
                    s32 frame;
                    u8* p = self;
                    u8* anim;
                    for (int i = 0; i < 4; p += 4, ++i) {
                        if (i == self[0x138]) {
                            anim = *(u8**)(p + 0xd8);
                            duration = *(volatile s16*)(anim + 6);
                            frame = *(s32*)(self + 0x124);
                            *(f32*)(anim + 8) = frame % duration;
                        } else {
                            *(f32*)(*(u8**)(p + 0xd8) + 8) = lbl_80543DFC;
                        }
                    }
                }
                s32 end;
                s32 len;
                u8* slot = self + (u32)self[0x138] * 4;
                s32 timer = *(s16*)(self + 0x134);
                len = *(s16*)(*(u8**)(slot + 0xd8) + 6) * 2;
                end = len + *(volatile s16*)(gMenuSettings + 0x2ea);
                if (timer == end + 0x50) {
                    GetAreaManager()[0x131f7] |= (u8)(1 << self[0x138]);
                    *(s16*)(self + 0xfa) = 12;
                    *(s16*)(*(u8**)(self + 8) + 0x26) = 0;
                } else if (timer == len + 0x50) {
                    *(u32*)(*(u8**)(slot + 0xb0) + 0xf4) &= ~1;
                    *(u32*)(((u8**)(self + 0xb0))[self[0x138]] + 0xf4) &= ~2;
                    *(u32*)(((u8**)(self + 0xb0))[self[0x138]] + 0xf4) &= ~4;
                }
            }
        }
        break;
    }
    case 10: {
        f32 f;
        (*(s16*)(self + 0xfc))++;
        s16 t = *(s16*)(self + 0xfc);
        s32 v;
        if (t < 5) {
            v = t;
        } else if (t < 10) {
            v = 10 - t;
        } else {
            v = 0;
        }
        f = lbl_80543E1C * (f32)(v * v) / lbl_80543E20;
        (*(UlPane**)(self + 4))->find('Pcul01')
            ->move(*(f32*)(self + 0x114), f + (*(f32*)(self + 0x118) + ((f32*)(self + 0x108))[*(s16*)(self + 0xf8)]));
        for (int i = 0; i < 3; i++) {
            if (i == *(s16*)(self + 0xf8)) {
                PaneState_MoveFromCenter(*(void**)(self + 0x48 + i * 4), lbl_80543DFC, f);
                PaneState_MoveFromCenter(*(void**)(self + 0x54 + i * 4), lbl_80543DFC, f);
            } else {
                PaneState_MoveFromCenter(*(void**)(self + 0x48 + i * 4), lbl_80543DFC, lbl_80543DFC);
                PaneState_MoveFromCenter(*(void**)(self + 0x54 + i * 4), lbl_80543DFC, lbl_80543DFC);
            }
        }
        if (*(s16*)(self + 0xfc) >= 15) {
            if (*(s16*)(self + 0xf8) == 0) {
                *(s16*)(self + 0xfa) = 11;
                *(s16*)(*(u8**)(self + 8) + 0x26) = 0;
            } else {
                *(s16*)(self + 0xfa) = 7;
                fn_80431900(gMsgWindow, 0x10a, 0, self + 0x136);
            }
            *(s16*)(self + 0xfc) = 0;
            *(s16*)(*(u8**)(self + 0xc) + 0x22) = 0;
            *(s16*)(*(u8**)(self + 0x10) + 0x22) = 0;
            *(s16*)(*(u8**)(self + 0x14) + 0x22) = 0;
            *(s16*)(*(u8**)(self + 0x18) + 0x22) = 0;
            *(s16*)(*(u8**)(self + 0x1c) + 0x22) = 0;
            *(s16*)(*(u8**)(self + 0x20) + 0x22) = 0;
            *(s16*)(*(u8**)(self + 0x24) + 0x22) = 0;
            *(s16*)(*(u8**)(self + 0x28) + 0x22) = 0;
            *(s16*)(*(u8**)(self + 0x2c) + 0x22) = 0;
            *(s16*)(*(u8**)(self + 0x30) + 0x22) = 0;
            *(s16*)(*(u8**)(self + 0x34) + 0x22) = 0;
            *(s16*)(*(u8**)(self + 0x38) + 0x22) = 0;
            *(s16*)(*(u8**)(self + 0x3c) + 0x22) = 0;
            *(s16*)(*(u8**)(self + 0x40) + 0x22) = 0;
            *(s16*)(*(u8**)(self + 0x44) + 0x22) = 0;
        }
        break;
    }
    case 11: {
        u8 ok = PaneState_SlideY(*(void**)(self + 0xc), 5, 2, lbl_80543DFC, *(s16*)(gMenuSettings + 0x90));
        for (int i = 1; i < 15; i++) {
            PaneState_SlideY(*(void**)(self + 0xc + i * 4), 5, 2, lbl_80543DFC, *(s16*)(gMenuSettings + 0x90));
        }
        if (ok) {
            *(s16*)(*(u8**)(self + 0xc) + 0x22) = 0;
            *(s16*)(*(u8**)(self + 0x10) + 0x22) = 0;
            *(s16*)(*(u8**)(self + 0x14) + 0x22) = 0;
            *(s16*)(*(u8**)(self + 0x18) + 0x22) = 0;
            *(s16*)(*(u8**)(self + 0x1c) + 0x22) = 0;
            *(s16*)(*(u8**)(self + 0x20) + 0x22) = 0;
            *(s16*)(*(u8**)(self + 0x24) + 0x22) = 0;
            *(s16*)(*(u8**)(self + 0x28) + 0x22) = 0;
            *(s16*)(*(u8**)(self + 0x2c) + 0x22) = 0;
            *(s16*)(*(u8**)(self + 0x30) + 0x22) = 0;
            *(s16*)(*(u8**)(self + 0x34) + 0x22) = 0;
            *(s16*)(*(u8**)(self + 0x38) + 0x22) = 0;
            *(s16*)(*(u8**)(self + 0x3c) + 0x22) = 0;
            *(s16*)(*(u8**)(self + 0x40) + 0x22) = 0;
            *(s16*)(*(u8**)(self + 0x44) + 0x22) = 0;
            *(s16*)(self + 0xfa) = 12;
        }
        break;
    }
    case 12: {
        u8 ok;
        if (self[0x137] == 0) {
            PaneState_FadeAlpha(*(void**)(self + 8), 10, *(u8*)(*(u8**)(self + 8) + 0x28), 0);
            ok = PaneState_SlideY(*(void**)(self + 0xc), 10, 0, *(s16*)(gMenuSettings + 0x90), lbl_80543E18);
            for (int i = 1; i < 15; i++) {
                PaneState_SlideY(*(void**)(self + 0xc + i * 4), 10, 0, *(s16*)(gMenuSettings + 0x90), lbl_80543E18);
            }
        } else {
            PaneState_FadeAlpha(*(void**)(self + 8), *(s16*)(gMenuSettings + 0x94), *(volatile u8*)(*(u8**)(self + 8) + 0x28), 0);
            ok = PaneState_SlideY(*(void**)(self + 0xc), *(s16*)(gMenuSettings + 0x94), 0, lbl_80543DFC, lbl_80543E18);
            for (int i = 1; i < 15; i++) {
                PaneState_SlideY(*(void**)(self + 0xc + i * 4), *(s16*)(gMenuSettings + 0x94), 0, lbl_80543DFC, lbl_80543E18);
            }
        }
        if (ok) {
            fn_8044C7F0(self);
            fn_8044C968(self);
            for (int i = 0; i < 15; i++) {
                PaneState_MoveFromCenter(*(void**)(self + 0xc + i * 4), lbl_80543DFC, lbl_80543E18);
                *(s16*)(*(u8**)(self + 0xc + i * 4) + 0x22) = 0;
            }
            *(s32*)(self + 0x184) = 7;
            self[0x140] = 0;
            if (self[0x137] == 0) {
                PlayMenuSound(gSoundMgr, 2, -1);
                Sound_Resume(gSoundMgr);
            }
            self[0x137] = 0;
        }
        break;
    }
    case 13: {
        u8 ok = PaneState_SlideY(*(void**)(self + 0xc), 10, 0, lbl_80543DFC, lbl_80543E24);
        for (int i = 1; i < 15; i++) {
            PaneState_SlideY(*(void**)(self + 0xc + i * 4), 10, 0, lbl_80543DFC, lbl_80543E24);
        }
        if (ok) {
            *(s16*)(self + 0xfa) = 7;
            fn_80431900(gMsgWindow, 0x10a, 0, self + 0x136);
        }
        break;
    }
    case 7:
        if (fn_804317AC(gMsgWindow)) {
            *(s16*)(self + 0xfa) = 8;
        }
        break;
    case 8:
        if (Pad_IsRepeated(gPadState, 2, -1)) {
            if (self[0x136] == 0) {
                self[0x136] = 1;
                PlayMenuSound(gSoundMgr, 0, -1);
            }
        } else if (Pad_IsRepeated(gPadState, 1, -1)) {
            if (self[0x136] == 1) {
                self[0x136] = 0;
                PlayMenuSound(gSoundMgr, 0, -1);
            }
        } else if (Pad_IsTriggered(gPadState, 0x1100, -1)) {
            *(s16*)(self + 0xfa) = 9;
            if (self[0x136] == 1) {
                PlayMenuSound(gSoundMgr, 11, -1);
            }
        } else if (Pad_IsTriggered(gPadState, 0x200, -1)) {
            self[0x136] = 1;
            *(s16*)(self + 0xfa) = 9;
            if (self[0x136] == 1) {
                PlayMenuSound(gSoundMgr, 11, -1);
            }
        }
        fn_80431174(gMsgWindow, self[0x136]);
        break;
    case 9: {
        u8 ok;
        if (self[0x136] == 0) {
            ok = PaneState_SlideY(*(void**)(self + 0xc), 10, 0, lbl_80543DFC, lbl_80543E24);
            for (int i = 1; i < 15; i++) {
                PaneState_SlideY(*(void**)(self + 0xc + i * 4), 10, 0, lbl_80543DFC, lbl_80543E24);
            }
        } else {
            ok = 1;
        }
        if (ok && fn_80431740(gMsgWindow)) {
            if (self[0x136] == 0) {
                if (*(s16*)(self + 0xf8) == 1) {
                    PlayMenuSound(gSoundMgr, 12, -1);
                    Sound_StopBgm(gSoundMgr, 0);
                    Sound_Resume(gSoundMgr);
                    if (*(u8*)(gGameContext + 0x7f) != 0 && (
                        (*(s32*)(gGameSharedState + SHARED_STAGE) == 0 && *(s32*)(gGameSharedState + SHARED_STAGE_PART) == 2) ||
                        (*(s32*)(gGameSharedState + SHARED_STAGE) == 1 && *(s32*)(gGameSharedState + SHARED_STAGE_PART) == 2) ||
                        (*(s32*)(gGameSharedState + SHARED_STAGE) == 2 && *(s32*)(gGameSharedState + SHARED_STAGE_PART) == 2) ||
                        (*(s32*)(gGameSharedState + SHARED_STAGE) == 3 && *(s32*)(gGameSharedState + SHARED_STAGE_PART) == 2) ||
                        (*(s32*)(gGameSharedState + SHARED_STAGE) == 4 && *(s32*)(gGameSharedState + SHARED_STAGE_PART) == 2) ||
                        (*(s32*)(gGameSharedState + SHARED_STAGE) == 5 && *(s32*)(gGameSharedState + SHARED_STAGE_PART) == 2) ||
                        (*(s32*)(gGameSharedState + SHARED_STAGE) == 6 && *(s32*)(gGameSharedState + SHARED_STAGE_PART) == 2) ||
                        (*(s32*)(gGameSharedState + SHARED_STAGE) == 7 && *(s32*)(gGameSharedState + SHARED_STAGE_PART) == 1))) {
                        fn_8044C7F0(self);
                        *(s32*)(self + 0x184) = 7;
                        self[0x137] = 0;
                        self[0x140] = 0;
                        fn_8013665C(gGameContext, 10, 2);
                    } else {
                        *(s32*)(self + 0x184) = 6;
                        if (*(u8*)(gGameContext + 0x7f) != 0) {
                            if (*(s32*)(gGameSharedState + SHARED_STAGE) == 10 && *(s32*)(gGameSharedState + SHARED_STAGE_PART) == 2) {
                                *(s32*)(gGameSharedState + SHARED_STAGE) = *(s32*)(gGameSharedState + SHARED_STATE_OFFSET(0x120));
                                *(s32*)(gGameSharedState + SHARED_STAGE_PART) = *(s32*)(gGameSharedState + SHARED_STATE_OFFSET(0x124));
                            }
                            *(u8*)(gGameSharedState + SHARED_STATE_OFFSET(0x237)) = 7;
                        }
                    }
                } else {
                    *(s32*)(self + 0x184) = 2;
                    PlayMenuSound(gSoundMgr, 12, -1);
                    Sound_StopBgm(gSoundMgr, 0);
                    Sound_Resume(gSoundMgr);
                }
            } else {
                *(s16*)(self + 0xfc) = 0;
                *(s16*)(self + 0xfa) = 5;
                *(s16*)(self + 0xf8) = 0;
                for (int i = 0; i < 3; i++) {
                    if (i == *(s16*)(self + 0xf8)) {
                        ((J2DPicture*)(*(J2DPane**)(self + 4))->search(sMenuPictureTags[i]))->setBlackWhite(*(JUtility::TColor*)(self + 0x154), *(JUtility::TColor*)(self + 0x15c));
                        ((J2DWindow*)(*(J2DPane**)(self + 4))->search(sMenuWindowTags[i]))->setBlackWhite(*(JUtility::TColor*)(self + 0x144), *(JUtility::TColor*)(self + 0x14c));
                        ((void (*)(J2DWindow*, J2DWindow::TContentsColor))fn_80453884)((J2DWindow*)(*(J2DPane**)(self + 4))->search(sMenuWindowTags[i]), *(J2DWindow::TContentsColor*)(self + 0x164));
                        (*(J2DPane**)(self + 4))->search(sMenuWindowTags[i])->setAlpha(255);
                    } else {
                        ((J2DPicture*)(*(J2DPane**)(self + 4))->search(sMenuPictureTags[i]))->setBlackWhite(*(JUtility::TColor*)(self + 0x158), *(JUtility::TColor*)(self + 0x160));
                        ((J2DWindow*)(*(J2DPane**)(self + 4))->search(sMenuWindowTags[i]))->setBlackWhite(*(JUtility::TColor*)(self + 0x148), *(JUtility::TColor*)(self + 0x150));
                        ((void (*)(J2DWindow*, J2DWindow::TContentsColor))fn_80453884)((J2DWindow*)(*(J2DPane**)(self + 4))->search(sMenuWindowTags[i]), *(J2DWindow::TContentsColor*)(self + 0x174));
                        (*(J2DPane**)(self + 4))->search(sMenuWindowTags[i])->setAlpha(200);
                    }
                }
            }
            MsgWindow_ResetTimer(gMsgWindow);
        }
        break;
    }
    }

    if (fn_80237060(0) == 2) {
        f32 f;
        (*(s16*)(self + 0x130))++;
        if (*(s16*)(self + 0x130) >= 100) {
            *(s16*)(self + 0x130) = 0;
        }
        if (*(s16*)(self + 0x130) < 50) {
            f = (f32)*(s16*)(self + 0x130) / lbl_80543E28;
        } else {
            f = (lbl_80543E2C - (f32)*(s16*)(self + 0x130)) / lbl_80543E28;
        }
        (*(UlPane**)(self + 4))->find('Pswbli')->setAlpha((s32)(lbl_80543E34 * f + lbl_80543E30));
    }
    if (*(s16*)(self + 0xfa) != 2 && *(s16*)(self + 0xfa) != 3) {
        (*(s16*)(self + 0x132))++;
        if (*(s16*)(self + 0x132) >= 60) {
            *(s16*)(self + 0x132) = 0;
        }
        f32 f;
        s16 t = *(s16*)(self + 0x132);
        if (t < 30) {
            f = (f32)(t * t) / lbl_80543E38;
        } else {
            f = lbl_80543E04 - ((f32)t - lbl_80543E30) * ((f32)t - lbl_80543E30) / lbl_80543E38;
        }
        (*(UlPane**)(self + 4))->find('Pcul01')->setAlpha((s32)(lbl_80543E3C * f));
    }

    (*(s32*)(self + 0x128))++;
    if (*(s32*)(self + 0x128) >= *(s16*)(*(u8**)(self + 0xec) + 6)) {
        *(s32*)(self + 0x128) = 0;
    }
    *(f32*)(*(u8**)(self + 0xec) + 8) = *(s32*)(self + 0x128);
    (*(J2DScreen**)(self + 4))->animation();
    if (self[0x13e] == 1) {
        self[0x13e] = 0;
    }

    for (int i = 0; i < 3; i++) {
        if (*(void**)(self + 0xa4 + i * 4) != NULL) {
            J2DPane* pane = (*(J2DPane**)(self + 4))->search(sPhuTags[self[0x138]]);
            height = pane->mBounds.f.y - pane->mBounds.i.y;
            pane = (*(J2DPane**)(self + 4))->search(sPhuTags[self[0x138]]);
            width = pane->mBounds.f.x - pane->mBounds.i.x;
            fn_80178EB8(*(void**)(self + 0xa4 + i * 4),
                        (void*)&(const EmitPos_8044F680&)(EmitPos_8044F680(
                                    (*(J2DPane**)(self + 4))->search('Ndata06')->getBounds()->i.x +
                                        (*(J2DPane**)(self + 4))->search(sPhuTags[self[0x138]])->getBounds()->i.x + width * lbl_80543E00,
                                    (*(J2DPane**)(self + 4))->search('Ndata06')->getBounds()->i.y +
                                        (*(J2DPane**)(self + 4))->search(sPhuTags[self[0x138]])->getBounds()->i.y + height * lbl_80543E00,
                                    lbl_80543DFC)));
        }
        if (*(void**)(self + 0xc0 + i * 4) != NULL) {
            J2DPane* pane = (*(J2DPane**)(self + 4))->search(sPj1Tags[self[0x138]]);
            jewelHeight = pane->mBounds.f.y - pane->mBounds.i.y;
            pane = (*(J2DPane**)(self + 4))->search(sPj1Tags[self[0x138]]);
            jewelWidth = pane->mBounds.f.x - pane->mBounds.i.x;
            fn_80178EB8(*(void**)(self + 0xc0 + i * 4),
                        (void*)&(const EmitPos_8044F680&)(EmitPos_8044F680(
                                    (*(J2DPane**)(self + 4))->search(sPj1Tags[self[0x138]])->getBounds()->i.x +
                                        ((*(J2DPane**)(self + 4))->search('Ndataj01')->getBounds()->i.x +
                                         (*(J2DPane**)(self + 4))->search(sPj2Tags[self[0x138]])->getBounds()->i.x) + jewelWidth * lbl_80543E00,
                                    (*(J2DPane**)(self + 4))->search(sPj1Tags[self[0x138]])->getBounds()->i.y +
                                        ((*(J2DPane**)(self + 4))->search('Ndataj01')->getBounds()->i.y +
                                         (*(J2DPane**)(self + 4))->search(sPj2Tags[self[0x138]])->getBounds()->i.y) + jewelHeight * lbl_80543E00,
                                    lbl_80543DFC)));
        }
    }

    for (int i = 0; i < 7; i++) {
        if (*(void**)(self + 0x88 + i * 4) != NULL) {
            f32 height;
            f32 width;
            u8 pos[12];
            J2DPane* pane = (*(J2DPane**)(self + 4))->search(sPhuTags[i]);
            height = pane->mBounds.f.y - pane->mBounds.i.y;
            pane = (*(J2DPane**)(self + 4))->search(sPhuTags[i]);
            width = pane->mBounds.f.x - pane->mBounds.i.x;
            fn_80178EB8(*(void**)(self + 0x88 + i * 4),
                        (void*)&(const EmitPos_8044F680&)(EmitPos_8044F680(
                                    (*(J2DPane**)(self + 4))->search('Ndata06')->getBounds()->i.x +
                                        (*(J2DPane**)(self + 4))->search(sPhuTags[i])->getBounds()->i.x + width * lbl_80543E00,
                                    (*(J2DPane**)(self + 4))->search('Ndata06')->getBounds()->i.y +
                                        (*(J2DPane**)(self + 4))->search(sPhuTags[i])->getBounds()->i.y + height * lbl_80543E00,
                                    lbl_80543DFC)));
            *(*(u8**)(self + 0x88 + i * 4) + 0xbb) = (*(J2DPane**)(self + 4))->search(sPadvw1Tags[i])->mAlpha;
        }
        if (*(void**)(self + 0x6c + i * 4) != NULL) {
            f32 height;
            f32 width;
            u8 pos[12];
            J2DPane* pane = (*(J2DPane**)(self + 4))->search(sPhuTags[i]);
            height = pane->mBounds.f.y - pane->mBounds.i.y;
            pane = (*(J2DPane**)(self + 4))->search(sPhuTags[i]);
            width = pane->mBounds.f.x - pane->mBounds.i.x;
            fn_80178EB8(*(void**)(self + 0x6c + i * 4),
                        (void*)&(const EmitPos_8044F680&)(EmitPos_8044F680(
                                    (*(J2DPane**)(self + 4))->search('Ndata06')->getBounds()->i.x +
                                        (*(J2DPane**)(self + 4))->search(sPhuTags[i])->getBounds()->i.x + width * lbl_80543E00,
                                    (*(J2DPane**)(self + 4))->search('Ndata06')->getBounds()->i.y +
                                        (*(J2DPane**)(self + 4))->search(sPhuTags[i])->getBounds()->i.y + height * lbl_80543E00,
                                    lbl_80543DFC)));
            *(*(u8**)(self + 0x6c + i * 4) + 0xbb) = (*(J2DPane**)(self + 4))->search(sPadvw1Tags[i])->mAlpha;
        }
    }

    for (int i = 0; i < 4; i++) {
        if (*(void**)(self + 0xb0 + i * 4) != NULL) {
            f32 height;
            f32 width;
            u8 pos[12];
            J2DPane* pane = (*(J2DPane**)(self + 4))->search(sPj1Tags[i]);
            height = pane->mBounds.f.y - pane->mBounds.i.y;
            pane = (*(J2DPane**)(self + 4))->search(sPj1Tags[i]);
            width = pane->mBounds.f.x - pane->mBounds.i.x;
            fn_80178EB8(*(void**)(self + 0xb0 + i * 4),
                        (void*)&(const EmitPos_8044F680&)(EmitPos_8044F680(
                                    (*(J2DPane**)(self + 4))->search(sPj1Tags[i])->getBounds()->i.x +
                                        ((*(J2DPane**)(self + 4))->search('Ndataj01')->getBounds()->i.x +
                                         (*(J2DPane**)(self + 4))->search(sPj2Tags[i])->getBounds()->i.x) + width * lbl_80543E00,
                                    (*(J2DPane**)(self + 4))->search(sPj1Tags[i])->getBounds()->i.y +
                                        ((*(J2DPane**)(self + 4))->search('Ndataj01')->getBounds()->i.y +
                                         (*(J2DPane**)(self + 4))->search(sPj2Tags[i])->getBounds()->i.y) + height * lbl_80543E00,
                                    lbl_80543DFC)));
            *(*(u8**)(self + 0xb0 + i * 4) + 0xbb) = (*(J2DPane**)(self + 4))->search(sPj1Tags[i])->mAlpha;
        }
    }

    for (int i = 0; i < 3; i++) {
        if (*(u8**)(self + 0xa4 + i * 4) != NULL && fn_80453848(*(u8**)(self + 0xa4 + i * 4))) {
            JPAEmitterManager* mgr = *(JPAEmitterManager**)((u8*)GetParticleSystem() + 0xc);
            mgr->forceDeleteEmitter(*(JPABaseEmitter**)(self + 0xa4 + i * 4));
            *(void**)(self + 0xa4 + i * 4) = NULL;
        }
        if (*(u8**)(self + 0xc0 + i * 4) != NULL && fn_80453848(*(u8**)(self + 0xc0 + i * 4))) {
            JPAEmitterManager* mgr = *(JPAEmitterManager**)((u8*)GetParticleSystem() + 0xc);
            mgr->forceDeleteEmitter(*(JPABaseEmitter**)(self + 0xc0 + i * 4));
            *(void**)(self + 0xc0 + i * 4) = NULL;
        }
    }
    return 0;
}

extern "C" void fn_804522C8(u8* p) {
    if (*(s16*)(p + 0xfa) == 7 || *(s16*)(p + 0xfa) == 8 || *(s16*)(p + 0xfa) == 9) {
        fn_804316EC(gMsgWindow);
    }
}

extern "C" void Graphics_SetOrthoPort(void*);
extern u8* gGraphicsMgr;
extern f32 lbl_80543DFC;
struct J2DGrafContext;
extern "C" void draw__9J2DScreenFffPC14J2DGrafContext(J2DScreen*, f32, f32, const J2DGrafContext*);
extern "C" void fn_80452308(void* self_) {
    u8* self = (u8*)self_;
    Graphics_SetOrthoPort(gGraphicsMgr);
    f32 f = lbl_80543DFC;
    draw__9J2DScreenFffPC14J2DGrafContext(*(J2DScreen**)(self + 4), f, f, *(const J2DGrafContext**)(gGraphicsMgr + 0x10));
}

extern "C" void MsgWindow_ResetOffscreen(void*);
extern "C" u32 GetSharedArchiveResource(u32, void*);
extern "C" u32 UI_GetArchive4CResource(u32, const void*);
extern "C" void fn_8044D894(u8*);
extern "C" char gGameSharedState[];
extern "C" char lbl_80491400[];
extern "C" char lbl_80491414[];
extern "C" u8* gGameContext;
extern f32 lbl_80543E18;
#pragma auto_inline off
// Reset the menu panes, choose the background texture, and enter menu state 9.
extern "C" void fn_80452350(u8* menu) {
	u8* paneSlot;
	int option;
	MsgWindow_ResetOffscreen(gMsgWindow);
	*(s16*)(menu + 0xfe) = *(s16*)(menu + 0xf8) = option = 0;
	paneSlot = menu;
	do {
		PaneState_MoveFromCenter(*(void**)(paneSlot + 0x48), lbl_80543DF8, lbl_80543DFC);
		PaneState_MoveFromCenter(*(void**)(paneSlot + 0x60), lbl_80543DF8, lbl_80543DFC);
		*(s16*)(*(u8**)(paneSlot + 0x48) + 0x20) = 0;
		*(s16*)(*(u8**)(paneSlot + 0x60) + 0x20) = 0;
		(*(UlPane**)(*(u8**)(paneSlot + 0x48) + 4))->setAlpha(0);
		*(s16*)(*(u8**)(paneSlot + 0x48) + 0x26) = 0;
		(*(UlPane**)(*(u8**)(paneSlot + 0x54) + 4))->setAlpha(0);
		*(s16*)(*(u8**)(paneSlot + 0x54) + 0x26) = 0;
		(*(UlPane**)(*(u8**)(paneSlot + 0x60) + 4))->setAlpha(0);
		*(s16*)(*(u8**)(paneSlot + 0x60) + 0x26) = 0;
		paneSlot += 4;
		option++;
	} while (option < 3);
	(*(UlPane**)(menu + 4))->find(0x5063756c3031ULL)
		->move(lbl_80543DF8 + *(f32*)(menu + 0x114),
		       *(f32*)(menu + 0x118) + ((f32*)(menu + 0x108))[*(s16*)(menu + 0xf8)]);
	(*(UlPane**)(menu + 4))->find(0x5063756c3031ULL)->setAlpha(0);
	*(s16*)(menu + 0x132) = 0;
	*(s16*)(menu + 0xfe) = 0;
	*(s16*)(menu + 0xfa) = 2;
	*(s16*)(menu + 0xfc) = 0;
	(*(UlPane**)(*(u8**)(menu + 8) + 4))->setAlpha(0);
	*(s16*)(*(u8**)(menu + 8) + 0x26) = 0;
	paneSlot = menu;
	for (int paneIndex = 0; paneIndex < 0xf; paneIndex++) {
		PaneState_MoveFromCenter(*(void**)(paneSlot + 0xc), lbl_80543DFC, lbl_80543E18);
		*(s16*)(*(u8**)(paneSlot + 0xc) + 0x22) = 0;
		paneSlot += 4;
	}
	if (*(u8*)(gGameContext + 0x7f) != 0 && (
		(*(s32*)(gGameSharedState + SHARED_STAGE) == 0 && *(s32*)(gGameSharedState + SHARED_STAGE_PART) == 2) ||
		(*(s32*)(gGameSharedState + SHARED_STAGE) == 1 && *(s32*)(gGameSharedState + SHARED_STAGE_PART) == 2) ||
		(*(s32*)(gGameSharedState + SHARED_STAGE) == 2 && *(s32*)(gGameSharedState + SHARED_STAGE_PART) == 2) ||
		(*(s32*)(gGameSharedState + SHARED_STAGE) == 3 && *(s32*)(gGameSharedState + SHARED_STAGE_PART) == 2) ||
		(*(s32*)(gGameSharedState + SHARED_STAGE) == 4 && *(s32*)(gGameSharedState + SHARED_STAGE_PART) == 2) ||
		(*(s32*)(gGameSharedState + SHARED_STAGE) == 5 && *(s32*)(gGameSharedState + SHARED_STAGE_PART) == 2) ||
		(*(s32*)(gGameSharedState + SHARED_STAGE) == 6 && *(s32*)(gGameSharedState + SHARED_STAGE_PART) == 2) ||
		(*(s32*)(gGameSharedState + SHARED_STAGE) == 7 && *(s32*)(gGameSharedState + SHARED_STAGE_PART) == 1))) {
		u32 textureResource = GetSharedArchiveResource(0x54494d47, (void*)"kk_pYback_01.bti");
		((J2DPicture*)(*(UlPane**)(menu + 4))->find(0x5073633031ULL))->changeTexture((const ResTIMG*)textureResource, 0);
	} else {
		u32 textureResource = UI_GetArchive4CResource(0x54494d47, "kk_pCselect_01.bti");
		((J2DPicture*)(*(UlPane**)(menu + 4))->find(0x5073633031ULL))->changeTexture((const ResTIMG*)textureResource, 0);
	}
	fn_8044D894(menu);
	*(s32*)(menu + 0x184) = 9;
}
#pragma auto_inline reset
// Collection menu ("collect.blo") destructor: resumes the game's sounds, kills
// its particle emitters, deletes its screen, animations and panes, and clears
// gCollectMenu.
extern "C" void* CollectMenu_Destroy(u8* self, s16 deleting) {
    if (self != NULL) {
        *(void***)(self) = sCollectMenuVtbl;
        Sound_Resume(gSoundMgr);
        MenuClearEmitters8044(self);
        // J2DScreen
        if (*(Deletable**)(self + 0x4) != NULL) {
            (*(Deletable**)(self + 0x4))->del(1);
        }
        *(void**)(self + 0x4) = NULL;
        // collect.btk animations, one per player
        for (int player = 0; player < 4; player++) {
            if (*(Deletable**)(self + 0xd8 + player * 4) != NULL) {
                (*(Deletable**)(self + 0xd8 + player * 4))->del(1);
            }
            *(void**)(self + 0xd8 + player * 4) = NULL;
        }
        if (*(Deletable**)(self + 0xec) != NULL) {
            (*(Deletable**)(self + 0xec))->del(1);
        }
        *(void**)(self + 0xec) = NULL;
        if (*(Deletable**)(self + 0xf4) != NULL) {
            (*(Deletable**)(self + 0xf4))->del(1);
        }
        *(void**)(self + 0xf4) = NULL;
        if (*(Deletable**)(self + 0xd0) != NULL) {
            (*(Deletable**)(self + 0xd0))->del(1);
        }
        *(void**)(self + 0xd0) = NULL;
        if (*(Deletable**)(self + 0x8) != NULL) {
            (*(Deletable**)(self + 0x8))->del(1);
        }
        *(void**)(self + 0x8) = NULL;
        for (int i = 0; i < 15; i++) {
            if (*(Deletable**)(self + 0xc + i * 4) != NULL) {
                (*(Deletable**)(self + 0xc + i * 4))->del(1);
            }
            *(void**)(self + 0xc + i * 4) = NULL;
        }
        for (int i = 0; i < 3; i++) {
            if (*(Deletable**)(self + 0x48 + i * 4) != NULL) {
                (*(Deletable**)(self + 0x48 + i * 4))->del(1);
            }
            *(void**)(self + 0x48 + i * 4) = NULL;
            if (*(Deletable**)(self + 0x54 + i * 4) != NULL) {
                (*(Deletable**)(self + 0x54 + i * 4))->del(1);
            }
            *(void**)(self + 0x54 + i * 4) = NULL;
            if (*(Deletable**)(self + 0x60 + i * 4) != NULL) {
                (*(Deletable**)(self + 0x60 + i * 4))->del(1);
            }
            *(void**)(self + 0x60 + i * 4) = NULL;
        }
        gCollectMenu = NULL;
        if (deleting > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
extern "C" void __construct_array(void*, void*, void*, u32, u32);
extern "C" void __ct__Q28JUtility6TColorFv(void*);
extern "C" void fn_80453830(void*);
extern "C" void* lbl_804AF86C[];
struct MenuRes8044 {
    void* vt;
    u8* data;
    u8 pad[0x24];
    MenuRes8044() { vt = lbl_804AF86C; }
};
static inline void MenuSetContents8044(J2DWindow* window, J2DWindow::TContentsColor color) {
    window->setContentsColor(color.mColorA, color.mColorB, color.mColorC, color.mColorD);
}
struct MenuAnm8044 {
    virtual void v08();
    virtual void searchUpdateMaterialID(J2DScreen*);
};
extern "C" void PaneState_Init(void*, void*);
extern "C" MenuAnm8044* load__20J2DAnmLoaderDataBaseFPCv(const void* p);
#pragma opt_loop_invariants off
extern "C" u8* CollectMenu_Create(u8* self) {
    *(void**)self = sCollectMenuVtbl;
    __construct_array(self + 0x144, __ct__Q28JUtility6TColorFv, 0, 4, 2);
    __construct_array(self + 0x14c, __ct__Q28JUtility6TColorFv, 0, 4, 2);
    __construct_array(self + 0x154, __ct__Q28JUtility6TColorFv, 0, 4, 2);
    __construct_array(self + 0x15c, __ct__Q28JUtility6TColorFv, 0, 4, 2);
    __construct_array(self + 0x164, fn_80453830, 0, 0x10, 2);
    gCollectMenu = self;
    *(J2DScreen**)(self + 4) = new J2DScreen;
    (*(J2DScreen**)(self + 4))->setPriority("collect.blo", 0x1100000, *(JKRArchive**)(gGameSharedState + SHARED_STATE_OFFSET(0x4c)));
    OSInitFastCast();
    for (int i = 0; i < 4; i++) {
        *(u32*)(self + 0xd4) = UI_GetArchive4CResource('SCRN', "collect.btk");
        *(MenuAnm8044**)(self + 0xd8 + i * 4) = load__20J2DAnmLoaderDataBaseFPCv(*(void**)(self + 0xd4));
        (*(MenuAnm8044**)(self + 0xd8 + i * 4))->searchUpdateMaterialID(*(J2DScreen**)(self + 4));
        (*(J2DScreen**)(self + 4))->search(sPj3Tags[i])->setAnimation((J2DAnmTextureSRTKey*)*(MenuAnm8044**)(self + 0xd8 + i * 4));
    }
    *(u32*)(self + 0x124) = 0;
    *(u32*)(self + 0xe8) = UI_GetArchive4CResource('SCRN', "collect_02.btk");
    *(MenuAnm8044**)(self + 0xec) = load__20J2DAnmLoaderDataBaseFPCv(*(void**)(self + 0xe8));
    (*(MenuAnm8044**)(self + 0xec))->searchUpdateMaterialID(*(J2DScreen**)(self + 4));
    (*(J2DScreen**)(self + 4))->search('Ppo01')->setAnimation((J2DAnmTextureSRTKey*)*(MenuAnm8044**)(self + 0xec));
    *(u32*)(self + 0x128) = 0;
    *(u32*)(self + 0xf0) = UI_GetArchive4CResource('SCRN', "collect_03.btk");
    *(MenuAnm8044**)(self + 0xf4) = load__20J2DAnmLoaderDataBaseFPCv(*(void**)(self + 0xf0));
    (*(MenuAnm8044**)(self + 0xf4))->searchUpdateMaterialID(*(J2DScreen**)(self + 4));
    (*(J2DScreen**)(self + 4))->search('Ppo02')->setAnimation((J2DAnmTextureSRTKey*)*(MenuAnm8044**)(self + 0xf4));
    *(u32*)(self + 0x12c) = 0;
    self[0x13e] = 0;
    *(u32*)(self + 0xcc) = UI_GetArchive4CResource('SCRN', "collect.brk");
    *(MenuAnm8044**)(self + 0xd0) = load__20J2DAnmLoaderDataBaseFPCv(*(void**)(self + 0xcc));
    (*(J2DScreen**)(self + 4))->setAnimation((J2DAnmTevRegKey*)*(MenuAnm8044**)(self + 0xd0));
    *(s16*)(self + 0x130) = 0;
    *(s16*)(self + 0x132) = 0;
    *(f32*)(self + 0x114) = (*(J2DScreen**)(self + 4))->search('Pcul01')->getBounds()->i.x;
    *(f32*)(self + 0x118) = (*(J2DScreen**)(self + 4))->search('Pcul01')->getBounds()->i.y;
    for (int i = 0; i < 3; i++) {
        f32 base = (*(J2DScreen**)(self + 4))->search(sMenuPictureTags[0])->getBounds()->i.y;
        *(f32*)(self + 0x108 + i * 4) = (*(J2DScreen**)(self + 4))->search(sMenuPictureTags[i])->getBounds()->i.y - base;
    }
    self[0x13b] = (*(J2DScreen**)(self + 4))->search(sPj2Tags[0])->mAlpha;
    self[0x13c] = (*(J2DScreen**)(self + 4))->search(sPj1Tags[0])->mAlpha;
    self[0x13d] = (*(J2DScreen**)(self + 4))->search(sPj3Tags[0])->mAlpha;
    self[0x139] = (*(J2DScreen**)(self + 4))->search(sPadvw1Tags[0])->mAlpha;
    self[0x13a] = (*(J2DScreen**)(self + 4))->search(sPadvw2Tags[0])->mAlpha;
    for (int i = 0; i < 7; i++) {
        (*(J2DScreen**)(self + 4))->search(sPadvw1Tags[i])->hide();
        (*(J2DScreen**)(self + 4))->search(sPadvw2Tags[i])->hide();
    }
    for (int i = 0; i < 2; i++) {
        *(JUtility::TColor*)(self + 0x154 + i * 4) = ((J2DPicture*)(*(J2DScreen**)(self + 4))->search(sMenuPictureTags[i]))->getBlack();
        *(JUtility::TColor*)(self + 0x15c + i * 4) = ((J2DPicture*)(*(J2DScreen**)(self + 4))->search(sMenuPictureTags[i]))->getWhite();
        *(JUtility::TColor*)(self + 0x144 + i * 4) = ((J2DWindow*)(*(J2DScreen**)(self + 4))->search(sMenuWindowTags[i]))->getBlack();
        *(JUtility::TColor*)(self + 0x14c + i * 4) = ((J2DWindow*)(*(J2DScreen**)(self + 4))->search(sMenuWindowTags[i]))->getWhite();
        ((J2DWindow*)(*(J2DScreen**)(self + 4))->search(sMenuWindowTags[i]))->getContentsColor(*(J2DWindow::TContentsColor*)(self + 0x164 + i * 16));
        self[0x15f + i * 4] = 0xff;
        self[0x157 + i * 4] = 0;
        self[0x14f + i * 4] = 0xff;
        self[0x147 + i * 4] = 0xff;
    }
    self[0x173] = 0xff; self[0x16f] = 0xff; self[0x16b] = 0xff; self[0x167] = 0xff;
    self[0x183] = 0xc8; self[0x17f] = 0xc8; self[0x17b] = 0xc8; self[0x177] = 0xc8;
    ((JUtility::TColor*)(self + 0x15c))->set(0xa7, 0x4c, 0x2a, self[0x15f]);
    ((JUtility::TColor*)(self + 0x154))->set(0x27, 0x10, 0x00, self[0x157]);
    ((JUtility::TColor*)(self + 0x160))->set(0xff, 0xed, 0xa0, self[0x163]);
    ((JUtility::TColor*)(self + 0x158))->set(0x00, 0x00, 0x00, self[0x15b]);
    ((JUtility::TColor*)(self + 0x14c))->set(0x7f, 0x51, 0x18, self[0x14f]);
    self[0x144] = 0x7f; self[0x145] = 0x51; self[0x146] = 0x18;
    self[0x150] = 0x7f; self[0x151] = 0x51; self[0x152] = 0x18;
    self[0x148] = 0x7f; self[0x149] = 0x51; self[0x14a] = 0x18;
    ((JUtility::TColor*)(self + 0x164))->set(0xc0, 0x91, 0x4c, self[0x167]);
    ((JUtility::TColor*)(self + 0x168))->set(0xc0, 0x91, 0x4c, self[0x16b]);
    ((JUtility::TColor*)(self + 0x16c))->set(0xe6, 0xe1, 0x87, self[0x16f]);
    ((JUtility::TColor*)(self + 0x170))->set(0xe6, 0xe1, 0x87, self[0x173]);
    ((JUtility::TColor*)(self + 0x174))->set(0xa9, 0x80, 0x46, self[0x177]);
    ((JUtility::TColor*)(self + 0x178))->set(0xa9, 0x80, 0x46, self[0x17b]);
    ((JUtility::TColor*)(self + 0x17c))->set(0xa9, 0x80, 0x46, self[0x17f]);
    ((JUtility::TColor*)(self + 0x180))->set(0xa9, 0x80, 0x46, self[0x183]);
    (*(J2DScreen**)(self + 4))->search(sMenuWindowTags[1])->setAlpha(0xff);
    *(MenuRes8044**)(self + 8) = new MenuRes8044;
    PaneState_Init(*(void**)(self + 8), (*(J2DScreen**)(self + 4))->search('Pblack'));
    for (int i = 0; i < 15; i++) {
        *(MenuRes8044**)(self + 0xc + i * 4) = new MenuRes8044;
        PaneState_Init(*(MenuRes8044**)(self + 0xc + i * 4), (*(J2DScreen**)(self + 4))->search(sMenuHideTags[i]));
    }
    for (int i = 0; i < 3; i++) {
        *(MenuRes8044**)(self + 0x48 + i * 4) = new MenuRes8044;
        PaneState_Init(*(MenuRes8044**)(self + 0x48 + i * 4), (*(J2DScreen**)(self + 4))->search(sMenuPictureTags[i]));
        *(MenuRes8044**)(self + 0x54 + i * 4) = new MenuRes8044;
        PaneState_Init(*(MenuRes8044**)(self + 0x54 + i * 4), (*(J2DScreen**)(self + 4))->search(sMenuWindowTags[i]));
        *(MenuRes8044**)(self + 0x60 + i * 4) = new MenuRes8044;
        PaneState_Init(*(MenuRes8044**)(self + 0x60 + i * 4), (*(J2DScreen**)(self + 4))->search(sMenuShadowTags[i]));
    }
    *(s16*)(self + 0xf8) = 0;
    *(s16*)(self + 0xfe) = 0;
    *(s16*)(self + 0xfa) = 2;
    *(s16*)(self + 0xfc) = 0;
    (*(UlPane**)(*(u8**)(self + 8) + 4))->setAlpha(0);
    *(s16*)(*(u8**)(self + 8) + 0x26) = 0;
    for (int i = 0; i < 15; i++) {
        PaneState_MoveFromCenter(*(void**)(self + 0xc + i * 4), lbl_80543DFC, lbl_80543E18);
        *(s16*)(*(u8**)(self + 0xc + i * 4) + 0x22) = 0;
    }
    for (int i = 0; i < 3; i++) {
        if (i == *(s16*)(self + 0xf8)) {
            ((J2DPicture*)(*(J2DScreen**)(self + 4))->search(sMenuPictureTags[i]))->setBlackWhite(*(JUtility::TColor*)(self + 0x154), *(JUtility::TColor*)(self + 0x15c));
            ((J2DWindow*)(*(J2DScreen**)(self + 4))->search(sMenuWindowTags[i]))->setBlackWhite(*(JUtility::TColor*)(self + 0x144), *(JUtility::TColor*)(self + 0x14c));
            MenuSetContents8044((J2DWindow*)(*(J2DScreen**)(self + 4))->search(sMenuWindowTags[i]), *(J2DWindow::TContentsColor*)(self + 0x164));
            (*(J2DScreen**)(self + 4))->search(sMenuWindowTags[i])->setAlpha(0xff);
        } else {
            ((J2DPicture*)(*(J2DScreen**)(self + 4))->search(sMenuPictureTags[i]))->setBlackWhite(*(JUtility::TColor*)(self + 0x158), *(JUtility::TColor*)(self + 0x160));
            ((J2DWindow*)(*(J2DScreen**)(self + 4))->search(sMenuWindowTags[i]))->setBlackWhite(*(JUtility::TColor*)(self + 0x148), *(JUtility::TColor*)(self + 0x150));
            MenuSetContents8044((J2DWindow*)(*(J2DScreen**)(self + 4))->search(sMenuWindowTags[i]), *(J2DWindow::TContentsColor*)(self + 0x174));
            (*(J2DScreen**)(self + 4))->search(sMenuWindowTags[i])->setAlpha(0xc8);
        }
    }
    self[0x136] = 0;
    self[0x13f] = 1;
    self[0x140] = 0;
    *(u32*)(self + 0x120) = 0;
    self[0x137] = 0;
    *(s16*)(self + 0x134) = 0;
    self[0x138] = 0;
    MenuEmitters8044* t = (MenuEmitters8044*)self;
    for (int i = 0; i < 7; i++) {
        t->a[i] = NULL;
        t->b[i] = NULL;
    }
    for (int i = 0; i < 2; i++) {
        t->d[i][0] = NULL;
        t->d[i][1] = NULL;
    }
    for (int i = 0; i < 3; i++) {
        t->c[i] = NULL;
        t->e[i] = NULL;
    }
    return self;
}
#pragma opt_loop_invariants reset
extern "C" void fn_80453830(void* thisPtr) {
	s32* p = (s32*)thisPtr;
	p[0] = -1;
	p[1] = -1;
	p[2] = -1;
	p[3] = -1;
}

extern "C" u8 fn_80453848(u8* p) {
    u8 dead = 0;
    if ((*(u32*)(p + 0xf4) & 8) && *(s32*)(p + 0xd0) + *(s32*)(p + 0xdc) == 0) {
        dead = 1;
    }
    return dead;
}

extern "C" void* fn_80453874(void* thisObj, f32 x, f32 y, f32 z) {
	*(f32*)((char*)thisObj + 0x0) = x;
	*(f32*)((char*)thisObj + 0x4) = y;
	*(f32*)((char*)thisObj + 0x8) = z;
	return thisObj;
}

#if defined(VERSION_G4SP01)
extern "C" f32 fn_8044B808(const J2DPane* pane) {
    return pane->getHeight();
}
#endif

extern "C" void fn_80453884(J2DWindow* window, const JUtility::TColor* colors) {
    window->setContentsColor(colors[0], colors[1], colors[2], colors[3]);
}

#include "JSystem/JAudio/JASFakeMatchFSA.h"

