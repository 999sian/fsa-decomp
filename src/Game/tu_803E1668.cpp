#include "Game/WaveController.h"
#include "Game/PalSceneLayout.h"
#include "types.h"
#include "Game/FsaMenuAction.h"
#include "dolphin/pad.h"
#include "JSystem/J2D/J2DPane.h"
extern const f32 lbl_805436E8;
extern const f32 lbl_805436EC;

extern const f32 lbl_80543664;
extern const f32 lbl_805436A8;
extern const f32 lbl_805436AC;
extern const f32 lbl_805436F0;
extern const f32 lbl_805436F4;
extern const f32 lbl_80543668;
extern const f32 lbl_8054368C;
extern const f32 lbl_805436F8;
extern const f32 lbl_805436C0;
extern const f32 lbl_805436B0;
extern const f32 lbl_805436C4;
extern const f32 lbl_80543694;
extern const f32 lbl_805436FC;
extern const f32 lbl_80543698;
extern const f32 lbl_805436B4;
extern const f32 lbl_80543668;
extern const f32 lbl_805436BC;
extern const f32 lbl_805436C8;
extern const f64 lbl_80543678;
extern const f64 lbl_80543670;
extern const f32 lbl_8054369C;
extern const f32 lbl_805436A0;
extern const f32 lbl_805436A4;
extern const f32 lbl_80543680;
extern "C" u8 gSaveSlots[];
static inline f32 MenuSlideExit803E(s32 elapsed, const f32 magnitude, const f32 multiplier) {
    f32 square=(f32)(elapsed*elapsed);
    return magnitude*(square*multiplier);
}
static inline f32 MenuSquare803E(s32 n) { return n * n; }

// Fades the panes named by tags to their saved alphas times rate.
static inline void MenuFadePanes803E(u8* p, u64* tags, u8* alphas, s32 n, f32 rate) {
	for (s32 i = 0; i < n; i++) {
		f32 alpha = alphas[i];
		(*(J2DPane**)(p + 0xc))->search(tags[i])->setAlpha((u8)(alpha * rate));
	}
}

// The same for the panes of the screen at 0x4.
static inline void MenuFadeFilePanes803E(u8* p, u64* tags, u8* alphas, s32 n, f32 rate) {
	for (s32 i = 0; i < n; i++) {
		f32 alpha = alphas[i];
		(*(J2DPane**)(p + 4))->search(tags[i])->setAlpha((u8)(alpha * rate));
	}
}

// The same for the panes of the screen at 0x8.
static inline void MenuFadeLinkPanes803E(u8* p, const u64* tags, const u8* alphas, s32 n, f32 rate) {
	for (s32 i = 0; i < n; i++) {
		f32 alpha = alphas[i];
		(*(J2DPane**)(p + 8))->search(tags[i])->setAlpha((u8)(alpha * rate));
	}
}
static inline u64* MenuSpriteTags803E(u8* base, s32 row) { return (u64*)(base + 0xf20) + row * 4; }
static inline int MenuFadeAlpha803E(u8 alpha, const f32 factor) { return (f32)alpha * factor; }
static inline void MenuSetSlide803E(u8* entry, f32 value) { *(f32*)(entry + 0x120) = value; }
static inline f32 MenuGetSlide803E(u8* entry) { return *(f32*)(entry + 0x120); }
static inline f32 MenuAlpha803E(s32 elapsed) {
    return (f32)(elapsed * elapsed) / 900.0f;
}
static inline f32 MenuEnterSlide803E(const f32 magnitude, const f32 denominator, const s32 remaining) {
    f32 square = (f32)(remaining * remaining);
    return magnitude * (square / denominator);
}
static inline f32 MenuSlide803E(s32 remaining, const f32 magnitude, const f32 denominator) {
    f32 square=(f32)(remaining*remaining);
    return magnitude*(square/denominator);
}

class Screen803E4650 {
public:
    virtual void v08(); virtual void v0C();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C();
    virtual void v30(); virtual void v34(); virtual void v38();
    virtual class Pane803E4650* v3C(s32 a, s32 b);
};
class Pane803E4650 {
public:
    virtual void v08(); virtual void v0C();
    virtual void v10(f32 x, f32 y);
    virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20();
    virtual void setAlpha(s32 a);
};
class Screen803EDBF0 {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0C();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C();
    virtual void v30(); virtual void v34(); virtual void v38();
    virtual class Pane803E4650* v3C(s32 a, s32 b, s32 c);
};
extern "C" const u8 lbl_80477970[];
// The pane tags of the screen at 0xc, in lbl_80477970.
struct MenuTagTable803E {
    u8 unk_0x0[0x650];
    u64 titleTags[17];
    u64 slotTags[3][5];
    u64 panelTags[26];
};
// The menu's slides and saved alphas for those panes.
struct MenuSlotState803E {
    u8 unk_0x0[0x184];
    f32 slotSlide[3];
    u8 unk_0x190[0x322 - 0x190];
    u8 titleAlphas[17];
    u8 slotAlphas[3][5];
    u8 panelAlphas[26];
};
static inline void MenuRowAlpha803E(u8* p, s32 id, u8* base, const f32 factor) {
    u8* alpha = p + id * 6;
    u64* names = (u64*)(base + 0x140);
    names += id * 6;
    for (int i = 0; i < 6; i++, alpha++, names++) {
        J2DPane* pane = (*(J2DPane**)(p + 4))->search(*names);
        f32 value = alpha[0x280];
        value *= factor;
        ((Pane803E4650*)pane)->setAlpha((int)value);
    }
}

extern "C" f32* getBounds__7J2DPaneFv(void* this_);
extern "C" void draw__9J2DScreenFffPC14J2DGrafContext(void* this_, f32 x, f32 y, void* ctx);
extern "C" void fn_80440EE8(void* p);
extern "C" void PaneState_MoveFromCenter(void* p, f32 a, f32 b);
extern "C" void* gGraphicsMgr;
extern "C" void* lbl_8053AED8;

extern "C" void* fn_804031C4(u32 type, void* name);
extern "C" void FormatMessageAndMeasure(char* s, s32 a, s32 b, s32 c, s32 d);
extern "C" char* getStringPtr__10J2DTextBoxCFv(void* this_);

class J2DGrafContext;
#include "JSystem/J2D/J2DPicture.h"
struct Tu803E1668Obj {
    u8 _00[0x120];
    union { f32 slide[4]; f32 slideX; };
    u8 _130[0x8c];
    s32 selection;
    u8 _1c0[0x94];
    s16 timer;
    u8 _256[0x19];
    u8 panelAlpha[17];
    u8 rowAlpha[4][6];
    u8 itemAlpha[29];
    u8 miscAlpha[22];
    u8 frameAlpha[11];
    u8 headAlpha[6];
    u8 bodyAlpha[34];
    u8 playerAlpha[4][9];
    u8 ruleAlpha[17];
    u8 ruleRowAlpha[3][5];
    u8 rulePartAlpha[26];
};
static inline void MenuSetPaneAlphas803E(u8* p, const u64* tags, const u8* alphas, s32 n, f32 rate) {
    for (s32 i = 0; i < n; i++) {
        f32 alpha = alphas[i];
        (*(J2DPane**)(p + 4))->search(tags[i])->setAlpha((u8)(alpha * rate));
    }
}
static inline void MenuSetRowAlphas803E(u8* p, s32 row, const u64* tags, const f32 rate) {
    Tu803E1668Obj* menu = (Tu803E1668Obj*)p;
    s32 first = 0;
    first += row * 6;
    tags += row * 6;
    for (s32 i = 0; i < 6; i++, tags++) {
        J2DPane* pane = (*(J2DPane**)(p + 4))->search(*tags);
        u8 alpha = menu->rowAlpha[0][first + i];
        pane->setAlpha((u8)(alpha * rate));
    }
}
// Pane tags of each menu part, in the order of their saved alphas (the pieces of lbl_80477970
// at +0x000, +0x040, +0x0b8, +0x140, +0x200 and +0x2e8).
extern const f32 sMenuPartPos[16] = {
    50.0f, 206.0f, 50.0f, 206.0f, 60.0f, 60.0f, 132.0f, 132.0f,
    87.0f, 464.0f, 87.0f, 464.0f, 159.0f, 159.0f, 327.0f, 327.0f,
};
extern const s32 sMenuPartIds[30] = {
    0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 3, 3, 3, 3, 4, 4, 4, 4, 5, 5, 5, 5, 6, 6, 6, 6,
};
static const u64 sPanelTags[17] = {
    'Pmadbb07', 'Pmadbb06', 'Pmadbb05', 'Pmadbb04', 'Pmadbb03', 'Pmadbb02', 'Pmadbb01', 'Pmadb05', 'Pmadb04',
    'Pmadb03', 'Pmadb02', 'Pmadb01', 'Pmad02', 'Pmad01', 'Phy03', 'Phy02', 'Phy01',
};
static const u64 sRowTags[4][6] = {
    { 'Pnop01', 'Pnop02', 'Pnopb01', 'Pnopb02', 'Pnopb03', 'Pnopb04' },
    { 'Pnop03', 'Pnop04', 'Pnopb05', 'Pnopb06', 'Pnopb07', 'Pnopb08' },
    { 'Pnop05', 'Pnop06', 'Pnopb09', 'Pnopb10', 'Pnopb11', 'Pnopb12' },
    { 'Pnop07', 'Pnop08', 'Pnopb13', 'Pnopb14', 'Pnopb15', 'Pnopb16' },
};
static const u64 sItemTags[29] = {
    'Plibl01', 'Plibl02', 'Plibl03', 'Plibl04', 'Plw01', 'Plw02', 'Plw03', 'Plw04', 'Plw05', 'Plw06',
    'Plw07', 'Plw08', 'Plw09', 'Plw10', 'Plw11', 'Plw12', 'Plili01', 'Plili02', 'Plili03', 'Plili04',
    'Plib01', 'Plib02', 'Plib03', 'Plib04', 'Plib05', 'Plibk01', 'Plibk02', 'Plibk02', 'Plibk03',
};
static const u64 sPlayerItemTags[22] = {
    'P1pli01', 'P1pli02', 'P1pli03', 'P1pli04', 'P2pli01', 'P2pli02', 'P2pli03', 'P2pli04',
    'P3pli01', 'P3pli02', 'P3pli03', 'P3pli04', 'P3pli05', 'P3pli06',
    'P4pli01', 'P4pli02', 'P4pli03', 'P4pli04', 'P4pli05', 'P4pli06', 'P4pli07', 'P4pli08',
};
static const u64 sFrameTags[11] = {
    'Ttkg01', 'Ttkg02', 'Ptkgb01', 'Ptkgbk01', 'Ptkgb02', 'Ptkgbk02',
    'Ptkgb03', 'Ptkgb04', 'Ptkgb05', 'Ptkgbk03', 'Ptkgbk04',
};
static const u64 sHeadTags[6] = {
    'Tten01', 'Tten02', 'Ptgba01', 'Ptgba02', 'Ptn01', 'Ptn02',
};
static const u64 sBodyTags[34] = {
    'Pcgps01', 'Pcgp01', 'Pcgba01', 'Pcgbak01',
    'Pcgps02', 'Pcgp02', 'Pcgba02', 'Pcgbak02',
    'Pcgps03', 'Pcgp03', 'Pcgba03', 'Pcgbak03',
    'Pcgps04', 'Pcgp04', 'Pcgba04', 'Pcgbak04',
    'Pcc01', 'Pccaa01', 'Pcc02', 'Pccaa02', 'Pcc03', 'Pccaa03', 'Pcc04', 'Pccaa04',
    'Pcca01', 'Pcca02', 'Pcca03', 'Pcca04', 'Pcca05', 'Pcca06', 'Pcca07', 'Pcca08',
    'Pccu01', 'Pccuk01',
};
static const u64 sPlayerTags[4][9] = {
    { 'Ppln01', 'Pplli01', 'Ppllb01', 'Ppllb02', 'Ppllb03', 'Ppllb04', 'Ppllb05', 'Ppllbk01', 'Ppllbk02' },
    { 'Ppln02', 'Pplli02', 'Ppllb11', 'Ppllb12', 'Ppllb13', 'Ppllb14', 'Ppllb15', 'Ppllbk11', 'Ppllbk12' },
    { 'Ppln03', 'Pplli03', 'Ppllb21', 'Ppllb22', 'Ppllb23', 'Ppllb24', 'Ppllb25', 'Ppllbk21', 'Ppllbk22' },
    { 'Ppln04', 'Pplli04', 'Ppllb31', 'Ppllb32', 'Ppllb33', 'Ppllb34', 'Ppllb35', 'Ppllbk31', 'Ppllbk32' },
};
extern const u64 sRuleTitleTags[17] = {
    'Pmadbb07', 'Pmadbb06', 'Pmadbb05', 'Pmadbb04', 'Pmadbb03', 'Pmadbb02', 'Pmadbb01', 'Pmadb05', 'Pmadb04',
    'Pmadb03', 'Pmadb02', 'Pmadb01', 'Pmad02', 'Pmad01', 'Phy03', 'Phy02', 'Phy01',
};
extern const u64 sRuleRowTags[3][5] = {
    { 'Tsta01', 'Pstab01', 'Pstab02', 'Pstab03', 'Pstab04' },
    { 'Than01', 'Phanb01', 'Phanb02', 'Phanb03', 'Phanb04' },
    { 'Trule01', 'Prub01', 'Prub02', 'Prub03', 'Prub04' },
};
static const u64 sRulePartTags[26] = {
    'Pcon01', 'Pcon02', 'Pgba01', 'Pgba02', 'Pnop01', 'Pnop02',
    'Plwa01', 'Plwa02', 'Plwa03', 'Plwa04', 'Plwa05', 'Plwa06', 'Plwa07', 'Plwa08', 'Plwa09', 'Plwa10',
    'Plibk01', 'Plibk02', 'Plibk03', 'Plibk04', 'Plibk11', 'Plibk12', 'Plibk05',
    'Plibkk01', 'Plibkk02', 'Plibkk03',
};
extern const u64 sSlotTags803E[88] = {
    'Pplli01', 'Pplli02', 'Pplli03', 'Pplli04',
    'Pcgbak01', 'Pcgbak02', 'Pcgbak03', 'Pcgbak04',
    'Pcgba01', 'Pcgba02', 'Pcgba03', 'Pcgba04',
    'Pcgp01', 'Pcgp02', 'Pcgp03', 'Pcgp04',
    'Pcgps01', 'Pcgps02', 'Pcgps03', 'Pcgps04',
    'Ppln01', 'Ppln02', 'Ppln03', 'Ppln04',
    'Pcc01', 'Pccaa01', 'Pcca01', 'Pcca02',
    'Pcc02', 'Pccaa02', 'Pcca03', 'Pcca04',
    'Pcc03', 'Pccaa03', 'Pcca05', 'Pcca06',
    'Pcc04', 'Pccaa04', 'Pcca07', 'Pcca08',
    'Par01', 'Par02', 'Par03', 'Par04',
    'Ndatay01', 'Ndatay02', 'Ndatay03', 'Ndatay04',
    'Pbcur01', 'Pbcur02', 'Pbcur03', 'Pbcur04',
    'Pscur01', 'Pscur02', 'Pscur03', 'Pscur04',
    'Paccur02', 'Paccur04', 'Paccur06', 'Paccur08',
    'Paccur01', 'Paccur03', 'Paccur05', 'Paccur07',
    'P1s03', 'P2s03', 'P3s03', 'P4s03',
    'P1sk03', 'P2sk03', 'P3sk03', 'P4sk03',
    'P1s02', 'P2s02', 'P3s02', 'P4s02',
    'P1sk02', 'P2sk02', 'P3sk02', 'P4sk02',
    'P1s01', 'P2s01', 'P3s01', 'P4s01',
    'P1sk01', 'P2sk01', 'P3sk01', 'P4sk01',
};
extern const char sRupyNumNames803E[10][20] = {
    "kk_rupyNum_00.bti", "kk_rupyNum_01.bti", "kk_rupyNum_02.bti", "kk_rupyNum_03.bti", "kk_rupyNum_04.bti",
    "kk_rupyNum_05.bti", "kk_rupyNum_06.bti", "kk_rupyNum_07.bti", "kk_rupyNum_08.bti", "kk_rupyNum_09.bti",
};
extern const u64 sLifeAndIconTags803E[111] = {
    'Pp1lf01', 'Pp1lf02', 'Pp1lf03', 'Pp1lf04', 'Pp1lf05', 'Pp1lf06',
    'Pp2lf01', 'Pp2lf02', 'Pp2lf03', 'Pp2lf04', 'Pp2lf05', 'Pp2lf06',
    'Pp3lf01', 'Pp3lf02', 'Pp3lf03', 'Pp3lf04', 'Pp3lf05', 'Pp3lf06',
    'Pp4lf01', 'Pp4lf02', 'Pp4lf03', 'Pp4lf04', 'Pp4lf05', 'Pp4lf06',
    'Pp1lfk01', 'Pp1lfk02', 'Pp1lfk03', 'Pp1lfk04', 'Pp1lfk05', 'Pp1lfk06',
    'Pp2lfk01', 'Pp2lfk02', 'Pp2lfk03', 'Pp2lfk04', 'Pp2lfk05', 'Pp2lfk06',
    'Pp3lfk01', 'Pp3lfk02', 'Pp3lfk03', 'Pp3lfk04', 'Pp3lfk05', 'Pp3lfk06',
    'Pp4lfk01', 'Pp4lfk02', 'Pp4lfk03', 'Pp4lfk04', 'Pp4lfk05', 'Pp4lfk06',
    'Pp1lf09', 'Pp1lf10', 'Pp1lf11', 'Pp1lf12', 'Pp1lf13', 'Pp1lf14',
    'Pp2lf09', 'Pp2lf10', 'Pp2lf11', 'Pp2lf12', 'Pp2lf13', 'Pp2lf14',
    'Pp3lf09', 'Pp3lf10', 'Pp3lf11', 'Pp3lf12', 'Pp3lf13', 'Pp3lf14',
    'Pp4lf09', 'Pp4lf10', 'Pp4lf11', 'Pp4lf12', 'Pp4lf13', 'Pp4lf14',
    'Pp1lfk09', 'Pp1lfk10', 'Pp1lfk11', 'Pp1lfk12', 'Pp1lfk13', 'Pp1lfk14',
    'Pp2lfk09', 'Pp2lfk10', 'Pp2lfk11', 'Pp2lfk12', 'Pp2lfk13', 'Pp2lfk14',
    'Pp3lfk09', 'Pp3lfk10', 'Pp3lfk11', 'Pp3lfk12', 'Pp3lfk13', 'Pp3lfk14',
    'Pp4lfk09', 'Pp4lfk10', 'Pp4lfk11', 'Pp4lfk12', 'Pp4lfk13', 'Pp4lfk14',
    'Pnopb04', 'Pnopb08', 'Pnopb12', 'Pnopb16',
    'Plibl01', 'Plibl02', 'Plibl03', 'Plibl04',
    'Plili01', 'Plili02', 'Plili03', 'Plili04',
    'Pblk01', 'Pblk02', 'Pblk03',
};
static const u64 sLinkSpriteTags[4][4] = {
    { 'P1pli01', 0, 0, 0 },
    { 'P2pli01', 'P2pli02', 0, 0 },
    { 'P3pli01', 'P3pli02', 'P3pli03', 0 },
    { 'P4pli01', 'P4pli02', 'P4pli03', 'P4pli04' },
};
typedef void (Tu803E1668Obj::*Tu803E1668Fn)();
struct T803ED83C;
typedef void (T803ED83C::*PMF803ED83C)();
extern PMF803ED83C sPlayerJoinMenuEntryHandlers[];
extern "C" void* gPadState;
extern "C" u8 gGameSharedState[];
extern "C" u8 __vt__13Menu_803EE254[];
class T803EDF94Late : public FsaMenuActionBase {
public:
    virtual void v00(); virtual void v04(); virtual void v08();
    virtual void v0c(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1c(); virtual void v20();
    virtual void v24(); virtual void v30(s32);
};
class T803EDF94Obj {
public:
    virtual void v08(s32 a);
};
extern "C" u32 Pad_IsTriggered(void* a, s32 b, s32 c);
extern "C" u32 Pad_IsRepeated(void* a, s32 b, s32 c);


extern void* gSoundMgr;
extern "C" u8* gGameContext;
extern "C" void* gPadState;
extern "C" s32 PlayerIndexToPadChannel(s32 i);
extern "C" u8 Pad_IsGbaActive(void* a, s32 b);
extern "C" int fn_804366B8(void* p);
extern "C" void fn_80436668(void* p);
extern "C" void PlayMenuSound(void* mgr, s32 id, s32 a);
extern void* gMsgWindow;
extern "C" void fn_8043670C(void* p, s32 a);
extern "C" void MsgWindow_Open(void* mgr, s32 id, u8 v, s32 a);
extern "C" u8 PaneState_SlideY(void* p, s32 id, f32 a, f32 b, s32 c);
#include "Game/ItemBase.h"
extern "C" u8* sManager__8JUTVideo;
extern const f32 lbl_80543650,lbl_80543654,lbl_80543658,lbl_8054365C,lbl_80543660,lbl_8054366C;
class MenuResource803E {
public:
    virtual void v08(); virtual void v0c(); virtual void v10(); virtual void v14();
    virtual void* get(u32, const void*);
};
extern "C" void Map_DrawSpriteFrame(void* a, s32 b, s32 c, s32 d, s32 e, s32 f);
static inline void MenuDrawLink803E(const JGeometry::TVec3f& pos, s32 id, DrawRec& rec) {
    void* res = (*(MenuResource803E**)(gGameContext + GAME_UI_ARCHIVE))->get(0x534F4220, "player_sob.bin");
    ((void(*)(void*,const JGeometry::TVec3f*,void*,s32,DrawRec*,f32,f32))Map_DrawSpriteFrame)(
        *(void**)((u8*)gGraphicsMgr + 0x20), &pos, res, id, &rec, 1.0f, 1.0f);
}
extern "C" void fn_803E1668(u8* p) {
    JGeometry::TVec3f pos;
    s32 col;
    f32 ratio = (f32)(*(J2DPane**)(p + 0xc))->search(sRulePartTags[0])->getAlpha() / (f32)p[0x342];
    if (*(s32*)(p + 0x220) < 0x64) {
        f32 alpha = lbl_80543650 * ratio;
        for (s32 i = 0; i < 4; i++) {
            if (sLinkSpriteTags[*(s32*)(p + 0x1bc)][i] == 0) {
                continue;
            }
            DrawRec rec;
            rec.b26 = 0;
            ((u8*)&rec)[0x13] = alpha;
            J2DPane* r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags[*(s32*)(p + 0x1bc)][i]);
            f32 span = *(f32*)((u8*)r + 0x28) - *(f32*)((u8*)r + 0x20);
            r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags[*(s32*)(p + 0x1bc)][i]);
            pos.x = (lbl_80543654 * (span * lbl_80543658 + *(f32*)((u8*)r + 0x30))) /
                    (f32)(s32)*(u16*)(*(u8**)(sManager__8JUTVideo + 4) + 4);
            r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags[*(s32*)(p + 0x1bc)][i]);
            span = *(f32*)((u8*)r + 0x2c) - *(f32*)((u8*)r + 0x24);
            r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags[*(s32*)(p + 0x1bc)][i]);
            pos.y = (lbl_8054365C * (lbl_80543660 + (span * lbl_80543658 + *(f32*)((u8*)r + 0x34)))) /
                    (f32)(s32)*(u16*)(*(u8**)(sManager__8JUTVideo + 4) + 6);
            pos.z = lbl_80543664;
            rec.ids[7] = i + 12;
            MenuDrawLink803E(pos, sMenuPartIds[*(s32*)(p + 0x220) % 30] + 0x10, rec);
        }
    } else if (*(s32*)(p + 0x220) < 0x70) {
        f32 alpha = lbl_80543650 * ratio;
        for (s32 i = 3; i >= 0; i--) {
            DrawRec rec;
            rec.b26 = 0;
            ((u8*)&rec)[0x13] = alpha;
            f32 x0, x1;
            switch (*(s32*)(p + 0x1bc)) {
            case 0: {
                J2DPane* r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags[*(s32*)(p + 0x1bc)][0]);
                f32 span = *(f32*)((u8*)r + 0x28) - *(f32*)((u8*)r + 0x20);
                r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags[*(s32*)(p + 0x1bc)][0]);
                x0 = span * lbl_80543658 + *(f32*)((u8*)r + 0x30);
                r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags[3][i]);
                span = *(f32*)((u8*)r + 0x28) - *(f32*)((u8*)r + 0x20);
                r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags[3][i]);
                x1 = span * lbl_80543658 + *(f32*)((u8*)r + 0x30);
                break;
            }
            case 1: {
                col = i % 2;
                J2DPane* r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags[*(s32*)(p + 0x1bc)][col]);
                f32 span = *(f32*)((u8*)r + 0x28) - *(f32*)((u8*)r + 0x20);
                r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags[*(s32*)(p + 0x1bc)][col]);
                x0 = span * lbl_80543658 + *(f32*)((u8*)r + 0x30);
                r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags[3][i / 2 + col * 2]);
                span = *(f32*)((u8*)r + 0x28) - *(f32*)((u8*)r + 0x20);
                r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags[3][i / 2 + col * 2]);
                x1 = span * lbl_80543658 + *(f32*)((u8*)r + 0x30);
                break;
            }
            case 2: {
                if (i != 3) {
                    J2DPane* r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags[*(s32*)(p + 0x1bc)][i]);
                    f32 span = *(f32*)((u8*)r + 0x28) - *(f32*)((u8*)r + 0x20);
                    r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags[*(s32*)(p + 0x1bc)][i]);
                    x0 = span * lbl_80543658 + *(f32*)((u8*)r + 0x30);
                    r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags[3][i]);
                    span = *(f32*)((u8*)r + 0x28) - *(f32*)((u8*)r + 0x20);
                    r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags[3][i]);
                    x1 = span * lbl_80543658 + *(f32*)((u8*)r + 0x30);
                } else {
                    J2DPane* r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags[*(s32*)(p + 0x1bc)][2]);
                    f32 span = *(f32*)((u8*)r + 0x28) - *(f32*)((u8*)r + 0x20);
                    r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags[*(s32*)(p + 0x1bc)][2]);
                    x0 = span * lbl_80543658 + *(f32*)((u8*)r + 0x30);
                    r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags[3][i]);
                    span = *(f32*)((u8*)r + 0x28) - *(f32*)((u8*)r + 0x20);
                    r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags[3][i]);
                    x1 = span * lbl_80543658 + *(f32*)((u8*)r + 0x30);
                }
                break;
            }
            }
            pos.x = (lbl_80543654 * ((x1 - x0) * ((f32)(*(s32*)(p + 0x220) - 0x64) / lbl_8054366C) + x0)) /
                    (f32)(s32)*(u16*)(*(u8**)(sManager__8JUTVideo + 4) + 4);
            J2DPane* r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags[3][i]);
            f32 span = *(f32*)((u8*)r + 0x2c) - *(f32*)((u8*)r + 0x24);
            r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags[3][i]);
            pos.y = (lbl_8054365C * (lbl_80543660 + (span * lbl_80543658 + *(f32*)((u8*)r + 0x34)))) /
                    (f32)(s32)*(u16*)(*(u8**)(sManager__8JUTVideo + 4) + 6);
            pos.z = lbl_80543664;
            rec.ids[7] = i + 12;
            MenuDrawLink803E(pos, 0x10, rec);
        }
    } else if (*(s32*)(p + 0x220) < 0xd4) {
        f32 alpha = lbl_80543650 * ratio;
        for (s32 i = 0; i < 4; i++) {
            DrawRec rec;
            rec.b26 = 0;
            ((u8*)&rec)[0x13] = alpha;
            J2DPane* r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags[3][i]);
            f32 span = *(f32*)((u8*)r + 0x28) - *(f32*)((u8*)r + 0x20);
            r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags[3][i]);
            pos.x = (lbl_80543654 * (span * lbl_80543658 + *(f32*)((u8*)r + 0x30))) /
                    (f32)(s32)*(u16*)(*(u8**)(sManager__8JUTVideo + 4) + 4);
            r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags[3][i]);
            f32 spanY = *(f32*)((u8*)r + 0x2c) - *(f32*)((u8*)r + 0x24);
            r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags[3][i]);
            pos.y = (lbl_8054365C * (lbl_80543660 + (spanY * lbl_80543658 + *(f32*)((u8*)r + 0x34)))) /
                    (f32)(s32)*(u16*)(*(u8**)(sManager__8JUTVideo + 4) + 6);
            pos.z = lbl_80543664;
            if (*(s32*)(p + 0x1bc) == 1) {
                rec.ids[7] = 12 + (i / 2) + (i % 2) * 2;
            } else {
                rec.ids[7] = i + 12;
            }
            MenuDrawLink803E(pos, sMenuPartIds[*(s32*)(p + 0x220) % 30] + 0x10, rec);
        }
    } else {
        f32 alpha = lbl_80543650 * ratio;
        for (s32 i = 3; i >= 0; i--) {
            DrawRec rec;
            rec.b26 = 0;
            ((u8*)&rec)[0x13] = alpha;
            f32 x1, x0;
            switch (*(s32*)(p + 0x1bc)) {
            case 0: {
                J2DPane* r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags[3][i]);
                f32 s0 = *(f32*)((u8*)r + 0x28) - *(f32*)((u8*)r + 0x20);
                r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags[3][i]);
                x0 = s0 * lbl_80543658 + *(f32*)((u8*)r + 0x30);
                r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags[*(s32*)(p + 0x1bc)][0]);
                f32 s1 = *(f32*)((u8*)r + 0x28) - *(f32*)((u8*)r + 0x20);
                r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags[*(s32*)(p + 0x1bc)][0]);
                x1 = s1 * lbl_80543658 + *(f32*)((u8*)r + 0x30);
                break;
            }
            case 1: {
                s32 col4 = i % 2;
                J2DPane* r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags[3][i / 2 + col4 * 2]);
                f32 s0 = *(f32*)((u8*)r + 0x28) - *(f32*)((u8*)r + 0x20);
                r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags[3][i / 2 + col4 * 2]);
                x0 = s0 * lbl_80543658 + *(f32*)((u8*)r + 0x30);
                r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags[*(s32*)(p + 0x1bc)][col4]);
                f32 s1 = *(f32*)((u8*)r + 0x28) - *(f32*)((u8*)r + 0x20);
                r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags[*(s32*)(p + 0x1bc)][col4]);
                x1 = s1 * lbl_80543658 + *(f32*)((u8*)r + 0x30);
                break;
            }
            case 2: {
                if (i != 3) {
                    J2DPane* r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags[3][i]);
                    f32 s0 = *(f32*)((u8*)r + 0x28) - *(f32*)((u8*)r + 0x20);
                    r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags[3][i]);
                    x0 = s0 * lbl_80543658 + *(f32*)((u8*)r + 0x30);
                    r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags[*(s32*)(p + 0x1bc)][i]);
                    f32 s1 = *(f32*)((u8*)r + 0x28) - *(f32*)((u8*)r + 0x20);
                    r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags[*(s32*)(p + 0x1bc)][i]);
                    x1 = s1 * lbl_80543658 + *(f32*)((u8*)r + 0x30);
                } else {
                    J2DPane* r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags[3][i]);
                    f32 s0 = *(f32*)((u8*)r + 0x28) - *(f32*)((u8*)r + 0x20);
                    r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags[3][i]);
                    x0 = s0 * lbl_80543658 + *(f32*)((u8*)r + 0x30);
                    r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags[*(s32*)(p + 0x1bc)][2]);
                    f32 s1 = *(f32*)((u8*)r + 0x28) - *(f32*)((u8*)r + 0x20);
                    r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags[*(s32*)(p + 0x1bc)][2]);
                    x1 = s1 * lbl_80543658 + *(f32*)((u8*)r + 0x30);
                }
                break;
            }
            }
            pos.x = (lbl_80543654 * ((x1 - x0) * ((f32)(*(s32*)(p + 0x220) - 0xd4) / lbl_8054366C) + x0)) /
                    (f32)(s32)*(u16*)(*(u8**)(sManager__8JUTVideo + 4) + 4);
            J2DPane* r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags[3][i]);
            f32 span = *(f32*)((u8*)r + 0x2c) - *(f32*)((u8*)r + 0x24);
            r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags[3][i]);
            pos.y = (lbl_8054365C * (lbl_80543660 + (span * lbl_80543658 + *(f32*)((u8*)r + 0x34)))) /
                    (f32)(s32)*(u16*)(*(u8**)(sManager__8JUTVideo + 4) + 6);
            pos.z = lbl_80543664;
            rec.ids[7] = i + 12;
            MenuDrawLink803E(pos, 0x10, rec);
        }
    }
}
extern "C" s32 fn_80403414(s32);
extern "C" s32 fn_804033D4(s32);
extern "C" s32 fn_8040336C(s32);
extern "C" s32 fn_80403070(s32);
extern "C" s32 fn_8040305C(s32);
extern "C" void* GetSharedArchiveResource(u32, const char*);
extern const char* lbl_804B0AD8[];
extern const s16 lbl_80543648[4];
extern const f32 lbl_80543690;
static inline ResTIMG* MenuDigit803E(s32 n) { return (ResTIMG*)GetSharedArchiveResource('TIMG', lbl_804B0AD8[n]); }
extern "C" void fn_803E29C8(u8* param_1) {
    fn_8043670C(*(void**)(param_1 + 0x5c), 0);
    *(s32*)(param_1 + 0x1d8) = *(s32*)(param_1 + 0x1d4);
    *(s32*)(param_1 + 0x1d4) = 0xe;
}

extern "C" void fn_803E2A0C(u8* param_1) {
    *(s32*)(param_1 + 0x1d8) = *(s32*)(param_1 + 0x1d4);
    *(s32*)(param_1 + 0x1d4) = 0xd;
}

static inline void MenuCursorAt803E(u8* p, s32 i, u8* q, const u64* a, const u64* b, const u64* c) {
    if (i <= *(s32*)(p + 0x1bc)) {
        if (*(s32*)(q + 0x1c0) < 3) {
            (*(J2DPane**)(p + 0x10))->search(*a)->hide();
            (*(J2DPane**)(p + 0x10))->search(*b)->show();
            (*(J2DPane**)(p + 0x10))->search(*c)->hide();
        } else if (*(s32*)(q + 0x1c0) == 3) {
            (*(J2DPane**)(p + 0x10))->search(*a)->hide();
            (*(J2DPane**)(p + 0x10))->search(*b)->show();
            (*(J2DPane**)(p + 0x10))->search(*c)->show();
        } else {
            (*(J2DPane**)(p + 0x10))->search(*a)->show();
            (*(J2DPane**)(p + 0x10))->search(*b)->hide();
            (*(J2DPane**)(p + 0x10))->search(*c)->hide();
        }
    } else {
        (*(J2DPane**)(p + 0x10))->search(*a)->hide();
        (*(J2DPane**)(p + 0x10))->search(*b)->hide();
        (*(J2DPane**)(p + 0x10))->search(*c)->hide();
    }
    s32 state = *(s32*)(q + 0x1c0);
    if (state <= 3) {
        f32 x = (*(J2DPane**)(p + 0x10))->search(*b)->getBounds()->i.x;
        (*(J2DPane**)(p + 0x10))->search(*b)->move(x, lbl_80543648[state]);
    }
}

static inline void MenuDigitPair803E(u8* p, const u64* a, const u64* b, ResTIMG* img) {
    ((J2DPicture*)(*(J2DPane**)(p + 0x10))->search(*a))->changeTexture(img, 0);
    ((J2DPicture*)(*(J2DPane**)(p + 0x10))->search(*b))->changeTexture(img, 0);
}

extern "C" void fn_803E2A20(u8* this_) {
    s32 rank;
    s32 m;
    const u64* ra;
    const u64* rb;
    const u64* rc;
    const u64* rd;
    s32 n;
    const u64* group;
    u8* q;
    const u64* hundredsA;
    const u64* hundredsB;
    const u64* tensA;
    const u64* tensB;
    const u64* onesA;
    const u64* onesB;
    const u64* c;
    u8* p = this_;
    u8* base = (u8*)lbl_80477970;
    const u64* tagC = (const u64*)(base + 0x9e0);
    const u64* rowA;
    const u64* rowB;
    const u64* rowC;
    const u64* rowD;
    s32 i;
    u8* row;
    const u64* tagA;
    const u64* tagB;
    u8* r;
    s32 j;

    for (i = 0, group = (const u64*)(base + 0xf08), q = this_, hundredsA = (const u64*)(base + 0xaa0),
        hundredsB = (const u64*)(base + 0xac0), tensA = (const u64*)(base + 0xa60), tensB = (const u64*)(base + 0xa80),
        onesA = (const u64*)(base + 0xa20), onesB = (const u64*)(base + 0xa40), c = (const u64*)(base + 0x9e0),
        rowA = (const u64*)(base + 0xba8), rowB = (const u64*)(base + 0xc68), rowC = (const u64*)(base + 0xd28),
        rowD = (const u64*)(base + 0xde8);
         i < 4; i++, group++, q += 4, hundredsA++, hundredsB++, tensA++, tensB++, onesA++, onesB++, c++, rowA += 6,
        rowB += 6, rowC += 6, rowD += 6) {
        if (i >= 1) {
            if (i > *(s32*)(p + 0x1bc)) {
                (*(J2DPane**)(p + 0x10))->search(group[-1])->show();
            } else {
                (*(J2DPane**)(p + 0x10))->search(group[-1])->hide();
            }
        }
        *(s32*)(q + 0x1f0) = fn_80403414(i);
        *(s32*)(q + 0x200) = fn_804033D4(i);
        *(s32*)(q + 0x210) = fn_8040336C(i);
        n = fn_80403070(*(s32*)(q + 0x1f0));
        MenuDigitPair803E(p, hundredsA, hundredsB, (ResTIMG*)MenuDigit803E(n / 100));
        MenuDigitPair803E(p, tensA, tensB, (ResTIMG*)MenuDigit803E((n % 100) / 10));
        MenuDigitPair803E(p, onesA, onesB, (ResTIMG*)MenuDigit803E(n % 10));
        rank = fn_8040305C(*(s32*)(q + 0x200)) - 1;
        for (m = 0, ra = rowA, rb = rowB, rc = rowC, rd = rowD; m < 6; m++, ra++, rb++, rc++, rd++) {
            if (m < rank) {
                (*(J2DPane**)(p + 0x10))->search(*ra)->show();
                (*(J2DPane**)(p + 0x10))->search(*rb)->show();
                (*(J2DPane**)(p + 0x10))->search(*rc)->hide();
                (*(J2DPane**)(p + 0x10))->search(*rd)->hide();
            } else if (m == rank) {
                (*(J2DPane**)(p + 0x10))->search(*ra)->hide();
                (*(J2DPane**)(p + 0x10))->search(*rb)->hide();
                (*(J2DPane**)(p + 0x10))->search(*rc)->show();
                (*(J2DPane**)(p + 0x10))->search(*rd)->show();
            } else {
                (*(J2DPane**)(p + 0x10))->search(*ra)->hide();
                (*(J2DPane**)(p + 0x10))->search(*rb)->hide();
                (*(J2DPane**)(p + 0x10))->search(*rc)->hide();
                (*(J2DPane**)(p + 0x10))->search(*rd)->hide();
            }
        }
        (*(J2DPane**)(p + 0x10))->search(*c)->hide();
    }
    PaneState_MoveFromCenter(*(void**)(p + 0x64), lbl_80543664, lbl_8054368C);
    *(s16*)(*(u8**)(p + 0x64) + 0x22) = 0;
    for (j = 0, row = p, r = p, tagA = (const u64*)(base + 0x9a0), tagB = (const u64*)(base + 0x9c0); j < 4;
         j++, row += 4, tagA++, tagB++, tagC++, r += 2) {
        if (j <= *(s32*)(p + 0x1bc)) {
            PaneState_MoveFromCenter(*(void**)(row + 0x68), lbl_80543664, lbl_80543690);
            *(s16*)(*(u8**)(row + 0x68) + 0x22) = 0;
        }
        if (j <= *(s32*)(p + 0x1bc)) {
            *(s32*)(row + 0x1c0) = 3;
        } else {
            *(s32*)(row + 0x1c0) = 4;
        }
        *(s32*)(row + 0x1e0) = 0x1e;
        MenuCursorAt803E(p, j, row, tagA, tagB, tagC);
        *(s16*)(r + 0x254) = 0;
        *(s32*)(row + 0x1e0) = 0;
    }
    PaneState_MoveFromCenter(*(void**)(p + 0x78), lbl_80543664, lbl_8054368C);
    *(s16*)(*(u8**)(p + 0x78) + 0x22) = 0;
    *(s16*)(p + 0x260) = 0;
    *(s32*)(p + 0x1d8) = *(s32*)(p + 0x1d4);
    *(s32*)(p + 0x1d4) = 12;
}

#pragma opt_propagation off
// Apply the selected player and controller settings and start the options exit animation.
extern "C" void PlayerJoinMenu_BeginOptionsExit(u8* self) {
    FsaPlayerJoinMenu* menu = (FsaPlayerJoinMenu*)self;
    s32 controllerShift = 0;
    s32 player;

    menu->mMoveFrames[0] = controllerShift;
    menu->mBlinkFrames[0] = FSA_JOIN_EXIT_BLINK_FRAMES;
    if (menu->mRequestedPlayersMinusOne == 0) {
        if (menu->mSelectedOption == 1) {
            gGameContext[FSA_JOIN_CONTEXT_PLAYER_FLAGS] |= 0x10;
            gGameContext[FSA_JOIN_CONTEXT_PLAYER_FLAGS] &= ~0x20;
            gGameContext[FSA_JOIN_CONTEXT_PLAYER_FLAGS] &= ~0x40;
            gGameContext[FSA_JOIN_CONTEXT_PLAYER_FLAGS] &= 0x7f;
            gGameContext[FSA_JOIN_CONTEXT_PLAYER_FLAGS] |= 0x1;
            gGameContext[FSA_JOIN_CONTEXT_PLAYER_FLAGS] &= ~0x2;
            gGameContext[FSA_JOIN_CONTEXT_PLAYER_FLAGS] &= ~0x4;
            gGameContext[FSA_JOIN_CONTEXT_PLAYER_FLAGS] &= ~0x8;

            if (Pad_IsGbaActive(gPadState, PlayerIndexToPadChannel(0)) != 0) {
                u8* context = gGameContext;
                context[FSA_JOIN_CONTEXT_CONTROLLERS] &= ~FSA_JOIN_CONTROLLER_MASK;
                context[FSA_JOIN_CONTEXT_CONTROLLERS] |= FSA_JOIN_CONTROLLER_GBA;
            } else {
                u8* context = gGameContext;
                context[FSA_JOIN_CONTEXT_CONTROLLERS] &= ~FSA_JOIN_CONTROLLER_MASK;
                context[FSA_JOIN_CONTEXT_CONTROLLERS] |= FSA_JOIN_CONTROLLER_PAD;
            }
            gGameContext[FSA_JOIN_CONTEXT_CONTROLLERS] &= ~0xc;
            gGameContext[FSA_JOIN_CONTEXT_CONTROLLERS] &= ~0x30;
            gGameContext[FSA_JOIN_CONTEXT_CONTROLLERS] &= 0x3f;
        }
    } else if (menu->mSelectedOption == 0) {
        for (player = 0; player < 4; player++) {
            if (player < menu->mRequestedPlayersMinusOne + 1) {
                gGameContext[FSA_JOIN_CONTEXT_PLAYER_FLAGS] |= (u8)(1 << player);
                u8* context = gGameContext;
                context[FSA_JOIN_CONTEXT_CONTROLLERS] &= ~(u8)(FSA_JOIN_CONTROLLER_MASK << controllerShift);
                context[FSA_JOIN_CONTEXT_CONTROLLERS] |= (u8)(FSA_JOIN_CONTROLLER_GBA << controllerShift);
            } else {
                gGameContext[FSA_JOIN_CONTEXT_PLAYER_FLAGS] &= ~(u8)(1 << player);
                gGameContext[FSA_JOIN_CONTEXT_CONTROLLERS] &= ~(u8)(FSA_JOIN_CONTROLLER_MASK << controllerShift);
            }
            controllerShift += FSA_JOIN_CONTROLLER_BITS;
        }
    }

    menu->mPreviousState = menu->mState;
    menu->mState = FSA_JOIN_MENU_STATE_OPTIONS_EXITING;
}
#pragma opt_propagation reset
extern "C" void fn_803E3548(u8* param_1) {
    *(s16*)(param_1 + 0x254) = 0;
    *(s32*)(param_1 + 0x1d8) = *(s32*)(param_1 + 0x1d4);
    *(s32*)(param_1 + 0x1d4) = 10;
}

class Picture803E3CB0 {
public:
    virtual void p00(); virtual void p01(); virtual void p02(); virtual void p03();
    virtual void p04(); virtual void p05(); virtual void p06(); virtual void p07();
    virtual void p08(); virtual void p09(); virtual void p10(); virtual void p11();
    virtual void p12(); virtual void p13(); virtual void p14(); virtual void p15();
    virtual void p16(); virtual void p17(); virtual void p18(); virtual void p19();
    virtual void p20(); virtual void p21(); virtual void p22(); virtual void p23();
    virtual void p24(); virtual void p25(); virtual void p26(); virtual void p27();
    virtual void p28(); virtual void p29(); virtual void p30(); virtual void p31();
    virtual void p32(); virtual void p33(); virtual void p34(); virtual void p35();
    virtual void p36(); virtual void p37(); virtual void p38(); virtual void p39();
    virtual void p40(); virtual void p41(); virtual void p42(); virtual void p43();
    virtual void p44(); virtual void p45(); virtual void p46(); virtual void p47();
    virtual void p48(); virtual void p49(); virtual void p50(); virtual void p51();
    virtual void p52(); virtual void p53(); virtual void p54(); virtual void p55();
    virtual void p56(); virtual void p57(); virtual void p58(); virtual void p59();
    virtual void p60(); virtual void p61(); virtual void p62(); virtual void p63();
    virtual void p64(); virtual void p65();
    virtual void* changeTexture(void* img, u8 id);
};
extern "C" void fn_803E3564(u8* p) {
    u8* base = (u8*)lbl_80477970;
    char* a;
    char* b;
    char* c;
    Pane803E4650* pane;

    a = getStringPtr__10J2DTextBoxCFv((Pane803E4650*)((J2DPane*)*(void**)(p + 0xc))->search(((u64)0x5468 << 32) | 0x616e3031));
    b = getStringPtr__10J2DTextBoxCFv((Pane803E4650*)((J2DPane*)*(void**)(p + 0xc))->search(((u64)0x5473 << 32) | 0x74613031));
    c = getStringPtr__10J2DTextBoxCFv((Pane803E4650*)((J2DPane*)*(void**)(p + 0xc))->search(((u64)0x547275 << 32) | 0x6c653031));
    if (*(s32*)(p + 0x1bc) == 0) {
        if (Pad_IsGbaActive(gPadState, PlayerIndexToPadChannel(0)) != 0) {
            pane = (Pane803E4650*)((J2DPane*)*(void**)(p + 0xc))->search(((u64)0x5067 << 32) | 0x62613032);
            ((u8*)pane)[0xb0] = 0;
            pane = (Pane803E4650*)((J2DPane*)*(void**)(p + 0xc))->search(((u64)0x5063 << 32) | 0x6f6e3032);
            ((u8*)pane)[0xb0] = 1;
        } else {
            pane = (Pane803E4650*)((J2DPane*)*(void**)(p + 0xc))->search(((u64)0x5067 << 32) | 0x62613032);
            ((u8*)pane)[0xb0] = 1;
            pane = (Pane803E4650*)((J2DPane*)*(void**)(p + 0xc))->search(((u64)0x5063 << 32) | 0x6f6e3032);
            ((u8*)pane)[0xb0] = 0;
        }
        FormatMessageAndMeasure(b, 0x11b, 0, 0, 0);
        FormatMessageAndMeasure(a, 0x11b, 0, 0, 0);
        FormatMessageAndMeasure(c, 0xf7, 0, 0, 0);
        void* g = fn_804031C4(0x54494d47, base + 0xfd8);
        pane = (Pane803E4650*)((J2DPane*)*(void**)(p + 0xc))->search(((u64)0x506e << 32) | 0x6f703032);
        ((Picture803E3CB0*)pane)->changeTexture(g, 0);
        pane = (Pane803E4650*)((J2DPane*)*(void**)(p + 0xc))->search(((u64)0x506e << 32) | 0x6f703031);
        ((Picture803E3CB0*)pane)->changeTexture(g, 0);
        pane = (Pane803E4650*)((J2DPane*)*(void**)(p + 0xc))->search(((u64)0x507374 << 32) | 0x61623034);
        ((u8*)pane)[0xb0] = 0;
    } else {
        FormatMessageAndMeasure(b, 0x11b, 0, 0, 0);
        FormatMessageAndMeasure(a, 0xac, 0, 0, 0);
        FormatMessageAndMeasure(c, 0xf7, 0, 0, 0);
        pane = (Pane803E4650*)((J2DPane*)*(void**)(p + 0xc))->search(((u64)0x5067 << 32) | 0x62613032);
        ((u8*)pane)[0xb0] = 0;
        pane = (Pane803E4650*)((J2DPane*)*(void**)(p + 0xc))->search(((u64)0x5063 << 32) | 0x6f6e3032);
        ((u8*)pane)[0xb0] = 1;
        if (*(s32*)(p + 0x1bc) == 1) {
            void* g = fn_804031C4(0x54494d47, base + 0xfec);
            pane = (Pane803E4650*)((J2DPane*)*(void**)(p + 0xc))->search(((u64)0x506e << 32) | 0x6f703032);
            ((Picture803E3CB0*)pane)->changeTexture(g, 0);
            pane = (Pane803E4650*)((J2DPane*)*(void**)(p + 0xc))->search(((u64)0x506e << 32) | 0x6f703031);
            ((Picture803E3CB0*)pane)->changeTexture(g, 0);
        } else if (*(s32*)(p + 0x1bc) == 2) {
            void* g = fn_804031C4(0x54494d47, base + 0x1000);
            pane = (Pane803E4650*)((J2DPane*)*(void**)(p + 0xc))->search(((u64)0x506e << 32) | 0x6f703032);
            ((Picture803E3CB0*)pane)->changeTexture(g, 0);
            pane = (Pane803E4650*)((J2DPane*)*(void**)(p + 0xc))->search(((u64)0x506e << 32) | 0x6f703031);
            ((Picture803E3CB0*)pane)->changeTexture(g, 0);
        } else {
            void* g = fn_804031C4(0x54494d47, base + 0x1014);
            pane = (Pane803E4650*)((J2DPane*)*(void**)(p + 0xc))->search(((u64)0x506e << 32) | 0x6f703032);
            ((Picture803E3CB0*)pane)->changeTexture(g, 0);
            pane = (Pane803E4650*)((J2DPane*)*(void**)(p + 0xc))->search(((u64)0x506e << 32) | 0x6f703031);
            ((Picture803E3CB0*)pane)->changeTexture(g, 0);
        }
        pane = (Pane803E4650*)((J2DPane*)*(void**)(p + 0xc))->search(((u64)0x507374 << 32) | 0x61623034);
        ((u8*)pane)[0xb0] = 1;
    }
    *(f32*)(p + 0x164) = -200.0f;
    *(f32*)(p + 0x168) = -200.0f;
    *(f32*)(p + 0x184) = 300.0f;
    *(f32*)(p + 0x188) = 300.0f;
    *(f32*)(p + 0x18c) = 300.0f;
    *(f32*)(p + 0x198) = -450.0f;
    pane = (Pane803E4650*)((J2DPane*)*(void**)(p + 0xc))->search(((u64)0x506d6164 << 32) | 0x62623037);
    pane->v10(*(f32*)(p + 0x15c), *(f32*)(p + 0x160) + *(f32*)(p + 0x164));
    PaneState_MoveFromCenter(*(void**)(p + 0x78), 0.0f, *(f32*)(p + 0x168));
    pane = (Pane803E4650*)((J2DPane*)*(void**)(p + 0xc))->search(((u64)0x507374 << 32) | 0x61623034);
    pane->v10(*(f32*)(p + 0x16c) + *(f32*)(p + 0x184), *(f32*)(p + 0x178));
    pane = (Pane803E4650*)((J2DPane*)*(void**)(p + 0xc))->search(((u64)0x506861 << 32) | 0x6e623034);
    pane->v10(*(f32*)(p + 0x170) + *(f32*)(p + 0x188), *(f32*)(p + 0x17c));
    pane = (Pane803E4650*)((J2DPane*)*(void**)(p + 0xc))->search(((u64)0x5072 << 32) | 0x75623034);
    pane->v10(*(f32*)(p + 0x174) + *(f32*)(p + 0x18c), *(f32*)(p + 0x180));
    pane = (Pane803E4650*)((J2DPane*)*(void**)(p + 0xc))->search(((u64)0x506c6962 << 32) | 0x6b6b3033);
    pane->v10(*(f32*)(p + 0x190) + *(f32*)(p + 0x198), *(f32*)(p + 0x194));
    *(s32*)(p + 0x220) = 0;
    *(s32*)(p + 0x1e0) = 0;
    *(s16*)(p + 0x254) = 0;
    *(s32*)(p + 0x1d8) = *(s32*)(p + 0x1d4);
    *(s32*)(p + 0x1d4) = 9;
}

extern "C" void fn_803E3C00(u8* param_1) {
    s32 n = *(s32*)(param_1 + 0x1bc);
    if (n == 0) {
        MsgWindow_Open(gMsgWindow, 0xa9, (u8)(n + 1), 0);
    } else {
        MsgWindow_Open(gMsgWindow, 0xc4, (u8)(n + 1), 0);
    }
    param_1[0x26c] = 0;
    *(s32*)(param_1 + 0x1d8) = *(s32*)(param_1 + 0x1d4);
    *(s32*)(param_1 + 0x1d4) = 8;
}

extern "C" void fn_803E3C80(u8* param_1) {
    *(s32*)(param_1 + 0x1d8) = *(s32*)(param_1 + 0x1d4);
    *(s32*)(param_1 + 0x1d4) = 7;
}

extern "C" void fn_803E3C94(u8* param_1) {
    *(s16*)(param_1 + 0x254) = 0;
    *(s32*)(param_1 + 0x1d8) = *(s32*)(param_1 + 0x1d4);
    *(s32*)(param_1 + 0x1d4) = 6;
}

extern "C" void* fn_804031C4(u32 type, void* name);
extern "C" void FormatMessageAndMeasure(char* s, s32 a, s32 b, s32 c, s32 d);
extern "C" char* getStringPtr__10J2DTextBoxCFv(void* this_);

// Picture pane view: changeTexture(img, id) at vtable 0x110.
extern "C" void PlayerJoinMenu_BeginWaitForPlayers(u8* p) {
    u8* base = (u8*)lbl_80477970;
    u8 v;
    u64* b;
    u64* tA;
    u64* tB;
    u64* tC;
    u8* q;
    if (*(s32*)(p + 0x1bc) == 1) {
        void* g = fn_804031C4(0x54494d47, base + 0xfec);
        ((Picture803E3CB0*)(*(J2DPane**)(p + 8))->search(0x50746e3032ULL))->changeTexture(g, 0);
        ((Picture803E3CB0*)(*(J2DPane**)(p + 8))->search(0x50746e3031ULL))->changeTexture(g, 0);
    } else if (*(s32*)(p + 0x1bc) == 2) {
        void* g = fn_804031C4(0x54494d47, base + 0x1000);
        ((Picture803E3CB0*)(*(J2DPane**)(p + 8))->search(0x50746e3032ULL))->changeTexture(g, 0);
        ((Picture803E3CB0*)(*(J2DPane**)(p + 8))->search(0x50746e3031ULL))->changeTexture(g, 0);
    } else {
        void* g = fn_804031C4(0x54494d47, base + 0x1014);
        ((Picture803E3CB0*)(*(J2DPane**)(p + 8))->search(0x50746e3032ULL))->changeTexture(g, 0);
        ((Picture803E3CB0*)(*(J2DPane**)(p + 8))->search(0x50746e3031ULL))->changeTexture(g, 0);
    }
    {
        char* s1 = getStringPtr__10J2DTextBoxCFv((*(J2DPane**)(p + 8))->search(0x54746b673031ULL));
        char* s2 = getStringPtr__10J2DTextBoxCFv((*(J2DPane**)(p + 8))->search(0x54746b673032ULL));
        FORMAT_PANE_STRING(s1, (*(J2DPane**)(p + 8))->search(0x54746b673031ULL), 0x3e);
        FORMAT_PANE_STRING(s2, (*(J2DPane**)(p + 8))->search(0x54746b673032ULL), 0x3e);
    }
    *(f32*)(p + 0xa0) = -300.0f;
    (*(J2DPane**)(p + 8))->search(0x4e646174613033ULL)->move(*(f32*)(p + 0x98), *(f32*)(p + 0x9c) + *(f32*)(p + 0xa0));
    *(f32*)(p + 0xac) = -100.0f;
    (*(J2DPane**)(p + 8))->search(0x4e646174613035ULL)->move(*(f32*)(p + 0xa4), *(f32*)(p + 0xa8) + *(f32*)(p + 0xac));
    *(f32*)(p + 0xb8) = -200.0f;
    (*(J2DPane**)(p + 8))->search(0x4e646174613036ULL)->move(*(f32*)(p + 0xb0), *(f32*)(p + 0xb4) + *(f32*)(p + 0xb8));
    *(f32*)(p + 0xbc) = -200.0f;
    PaneState_MoveFromCenter(*(void**)(p + 0x78), 0.0f, *(f32*)(p + 0xbc));
    *(f32*)(p + 0xe0) = 200.0f;
    (*(J2DPane**)(p + 8))->search(0x50706c6c626b3032ULL)->move(*(f32*)(p + 0xc0), *(f32*)(p + 0xd0) + *(f32*)(p + 0xe0));
    *(f32*)(p + 0xe4) = 200.0f;
    (*(J2DPane**)(p + 8))->search(0x50706c6c626b3132ULL)->move(*(f32*)(p + 0xc4), *(f32*)(p + 0xd4) + *(f32*)(p + 0xe4));
    *(f32*)(p + 0xe8) = 200.0f;
    (*(J2DPane**)(p + 8))->search(0x50706c6c626b3232ULL)->move(*(f32*)(p + 0xc8), *(f32*)(p + 0xd8) + *(f32*)(p + 0xe8));
    *(f32*)(p + 0xec) = 200.0f;
    (*(J2DPane**)(p + 8))->search(0x50706c6c626b3332ULL)->move(*(f32*)(p + 0xcc), *(f32*)(p + 0xdc) + *(f32*)(p + 0xec));
    q = p;
    tA = (u64*)(base + 0x840);
    tB = (u64*)(base + 0x8e0);
    tC = (u64*)(base + 0x8c0);
    for (s32 i = 0; i < 4; i++) {
        if (i <= *(s32*)(p + 0x1bc)) {
            J2DPane* o = (*(J2DPane**)(p + 8))->search(*tA);
            v = 1;
            b = tB + 2;
            ((u8*)o)[0xb0] = v;
            for (s32 j = 2; j < 4; j++) {
                ((u8*)(*(J2DPane**)(p + 8))->search(*b))[0xb0] = v;
                b++;
            }
            (*(J2DPane**)(p + 8))->search(*tC)->setAlpha(0xff);
            *(s32*)(q + 0x230) = *(s16*)(*(u8**)(q + 0x38) + 6);
            *(s32*)(q + 0x240) = *(s16*)(*(u8**)(q + 0x48) + 6);
        } else {
            J2DPane* o = (*(J2DPane**)(p + 8))->search(*tA);
            v = 0;
            b = tB + 2;
            ((u8*)o)[0xb0] = v;
            for (s32 j = 2; j < 4; j++) {
                ((u8*)(*(J2DPane**)(p + 8))->search(*b))[0xb0] = v;
                b++;
            }
            (*(J2DPane**)(p + 8))->search(*tC)->setAlpha(0x80);
            *(s32*)(q + 0x230) = 0;
            *(s32*)(q + 0x240) = 0;
        }
        tA++;
        tB += 4;
        tC++;
        q += 4;
    }
    *(s16*)(p + 0x254) = 0;
    *(s16*)(p + 0x25e) = 0;
    *(s16*)(p + 0x25c) = 0;
    p[0x26b] = 0;
    *(s16*)(p + 0x250) = -1;
    *(s16*)(p + 0x252) = -1;
    *(s16*)(p + 0x262) = 0;
    *(s32*)(p + 0x220) = 0;
    *(s32*)(p + 0x224) = 0;
    *(s32*)(p + 0x228) = 0;
    *(s32*)(p + 0x22c) = 0;
    *(s32*)(p + 0x1d8) = *(s32*)(p + 0x1d4);
    *(s32*)(p + 0x1d4) = 5;
}

extern "C" void fn_803E4308(u8* param_1) {
    *(s32*)(param_1 + 0x220) = 0;
    *(s16*)(param_1 + 0x254) = 0;
    *(s32*)(param_1 + 0x1e0) = 5;
    *(s32*)(param_1 + 0x1d8) = *(s32*)(param_1 + 0x1d4);
    *(s32*)(param_1 + 0x1d4) = 4;
}

extern "C" void fn_803E4330(u8* param_1) {
    *(s32*)(param_1 + 0x1d8) = *(s32*)(param_1 + 0x1d4);
    *(s32*)(param_1 + 0x1d4) = 3;
}

extern "C" void PaneState_MoveFromCenter(void* p, f32 a, f32 b);
// Moves the player count screen's title, header, choices and data panes to their start offsets, clears
// the first player's timers and switches the join menu to its count-screen entering state.
extern "C" void PlayerJoinMenu_BeginCountEntry(u8* self) {
    FsaPlayerJoinMenu* menu = (FsaPlayerJoinMenu*)self;

    menu->mCountTitleOffsetY = lbl_805436A8;
    menu->mCountScreen->search('Pmadbb07')->move(menu->mCountTitleX, menu->mCountTitleY + menu->mCountTitleOffsetY);
    menu->mCountHeaderOffsetY = lbl_8054368C;
    PaneState_MoveFromCenter(menu->mHeaderPane, lbl_80543664, menu->mCountHeaderOffsetY);
    menu->mCountOffsetX[0] = lbl_805436AC;
    menu->mCountScreen->search('Pnopb04')->move(menu->mCountX[0] + menu->mCountOffsetX[0], menu->mCountY[0]);
    menu->mCountOffsetX[1] = lbl_805436AC;
    menu->mCountScreen->search('Pnopb08')->move(menu->mCountX[1] + menu->mCountOffsetX[1], menu->mCountY[1]);
    menu->mCountOffsetX[2] = lbl_805436AC;
    menu->mCountScreen->search('Pnopb12')->move(menu->mCountX[2] + menu->mCountOffsetX[2], menu->mCountY[2]);
    menu->mCountOffsetX[3] = lbl_805436AC;
    menu->mCountScreen->search('Pnopb16')->move(menu->mCountX[3] + menu->mCountOffsetX[3], menu->mCountY[3]);
    menu->mCountData2OffsetX = lbl_805436B0;
    menu->mCountScreen->search('Ndata02')->move(menu->mCountData2X + menu->mCountData2OffsetX, menu->mCountData2Y);
    menu->mCountData57OffsetX = lbl_805436B0;
    menu->mCountScreen->search('Ndata05')->move(menu->mCountData5X + menu->mCountData57OffsetX, menu->mCountData5Y);
    menu->mCountScreen->search('Ndata07')->move(menu->mCountData7X + menu->mCountData57OffsetX, menu->mCountData7Y);
    menu->mPlayerEntryFrames[0] = 0;
    menu->mBlinkFrames[0] = 0;
    menu->mMoveFrames[0] = 0;
    menu->mPreviousState = menu->mState;
    menu->mState = FSA_JOIN_MENU_STATE_COUNT_ENTERING;
}

extern "C" void fn_803E45FC(u8* param_1) {
    *(s32*)(param_1 + 0x1d8) = *(s32*)(param_1 + 0x1d4);
    *(s32*)(param_1 + 0x1d4) = 1;
}

extern "C" void fn_803E4610(u8* param_1) {
    *(s32*)(param_1 + 0x1e0) = 0;
    *(s16*)(param_1 + 0x254) = 0;
    *(s32*)(param_1 + 0x1d8) = *(s32*)(param_1 + 0x1d4);
    *(s32*)(param_1 + 0x1d4) = 0;
}

extern "C" void fn_803E462C(u8* param_1) {
    fn_80436668(*(void**)(param_1 + 0x5c));
}

#pragma opt_common_subs reset
#pragma opt_propagation off
// Draws the four-slot J2D screen: each slot's panes fade in and out over a 60-frame cycle
// (t rises with the square of the frame up to 30, then falls), the highlighted pane bobs
// on a 10-frame cycle, then the screen is drawn and the frame is finished.
extern "C" void fn_803E4650(u8* p) {
    u8* slot;
    u64* frameTag = (u64*)(lbl_80477970 + 0x9c0);
    u64* cursorTag = (u64*)(lbl_80477970 + 0x9e0);
    u64* labelTag = (u64*)(lbl_80477970 + 0xa00);
    u8* bobSlot;
    s32 i;
    s32 bob;
    s32 frame;
    f32 t;
    f32 off;
    f32 square;
    J2DPane* pane;
    i = 0;
    slot = p;
    bobSlot = p;
    for (; i < 4; i++, slot += 4, frameTag++, cursorTag++, labelTag++, bobSlot += 2) {

    frame = *(s32*)(slot + 0x1e0);
    if (frame < 30) {
        square = frame * frame;
        t = square / 900.0f;
    } else {
        frame -= 30;
        f32 one = 1.0f;
        square = frame * frame;
        t = one - square / 900.0f;
    }
        if (i <= *(s32*)(p + 0x1bc)) {
            if (*(s32*)(slot + 0x1c0) < 4) {
                pane = (*(J2DPane**)(p + 0x10))->search(*frameTag);
                ((Pane803E4650*)pane)->setAlpha((s32)(160.0f * t));
            }
            if (*(s32*)(slot + 0x1c0) == 3) {
                pane = (*(J2DPane**)(p + 0x10))->search(*cursorTag);
                ((Pane803E4650*)pane)->setAlpha((s32)(t * (f32)p[0x26a]));
                pane = (*(J2DPane**)(p + 0x10))->search(*labelTag);
                ((Pane803E4650*)pane)->setAlpha((s32)(t * (f32)p[0x26a]));
            }
        }
            if (*(s32*)(p + 0x1d4) != 0xc) {
                bob = *(s16*)(bobSlot + 0x254);
                bob = bob < 5 ? bob : 10 - bob;
                off = (5.0f * (f32)(bob * bob)) / 25.0f;
                pane = (*(J2DPane**)(p + 0x10))->search(*cursorTag);
                t = getBounds__7J2DPaneFv(pane)[0];
                pane = (*(J2DPane**)(p + 0x10))->search(*cursorTag);
                pane->move(t, *(f32*)(p + 0x1b0) + off);
                if (*(s32*)(slot + 0x1c0) >= 3) {
                    PaneState_MoveFromCenter(*(void**)(slot + 0x68), 0.0f, off);
                }
            }
    }
    draw__9J2DScreenFffPC14J2DGrafContext(*(void**)(p + 0x10), 0.0f, 0.0f, *(void**)((u8*)gGraphicsMgr + 0x10));
    fn_80440EE8(lbl_8053AED8);
}
#pragma opt_propagation reset
extern const f32 lbl_80543654;
extern const f32 lbl_8054365C;
extern "C" void fn_8013B414(void*, void*, s32);
#pragma auto_inline off
extern "C" void fn_803E4940(u8* p) {
    s32 state = *(s32*)(p + 0x1d4);
    f32 f2;
    f32 alpha;
    f32 off;
    f32 t;
    s32 n;
    if (state != 11) {
        if (*(s32*)(p + 0x1e0) < 0x1e) {
            f2 = MenuSquare803E(*(s32*)(p + 0x1e0)) / lbl_805436B4;
        } else {
            f2 = lbl_80543668 - MenuSquare803E(*(s32*)(p + 0x1e0) - 0x1e) / lbl_805436B4;
        }
        alpha = f2 * (f32)*(u8*)(p + 0x269);
    } else if (*(s32*)(p + 0x1dc) == 2) {
        alpha = lbl_80543664;
    } else {
        if (*(s32*)(p + 0x1e0) < 0xf) {
            f2 = MenuSquare803E(*(s32*)(p + 0x1e0)) / lbl_805436C4;
        } else {
            f2 = lbl_80543668 - MenuSquare803E(*(s32*)(p + 0x1e0) - 0xf) / lbl_805436C4;
        }
        alpha = lbl_805436C8 * f2;
    }
    if (state == 0 || state == 10 || (state == 11 && *(s32*)(p + 0x1dc) != 2 && *(s16*)(p + 0x254) <= 10)) {
        n = *(s16*)(p + 0x254);
        if (n < 5) {
            n = *(s16*)(p + 0x254);
        } else {
            n = 10 - n;
        }
    } else {
        n = 0;
    }
    off = lbl_805436BC * MenuSquare803E(n) / lbl_805436C0;
    if (*(s32*)(p + 0x1b8) == 0) {
        t = (*(J2DPane**)(p + 0xc))->search(0x0050737461623034ULL)->getBounds()->i.x;
        (*(J2DPane**)(p + 0xc))->search(0x0050737461623034ULL)->move(t, *(f32*)(p + 0x150) + off);
        t = (*(J2DPane**)(p + 0xc))->search(0x005068616e623034ULL)->getBounds()->i.x;
        (*(J2DPane**)(p + 0xc))->search(0x005068616e623034ULL)->move(t, *(f32*)(p + 0x154));
        t = (*(J2DPane**)(p + 0xc))->search(0x0000507275623034ULL)->getBounds()->i.x;
        (*(J2DPane**)(p + 0xc))->search(0x0000507275623034ULL)->move(t, *(f32*)(p + 0x158));
        t = (*(J2DPane**)(p + 0xc))->search(0x50736375726f3032ULL)->getBounds()->i.x;
        (*(J2DPane**)(p + 0xc))->search(0x50736375726f3032ULL)->move(t, *(f32*)(p + 0x1a8) + off);
    } else if (*(s32*)(p + 0x1b8) == 1) {
        t = (*(J2DPane**)(p + 0xc))->search(0x0050737461623034ULL)->getBounds()->i.x;
        (*(J2DPane**)(p + 0xc))->search(0x0050737461623034ULL)->move(t, *(f32*)(p + 0x150));
        t = (*(J2DPane**)(p + 0xc))->search(0x005068616e623034ULL)->getBounds()->i.x;
        (*(J2DPane**)(p + 0xc))->search(0x005068616e623034ULL)->move(t, *(f32*)(p + 0x154) + off);
        t = (*(J2DPane**)(p + 0xc))->search(0x0000507275623034ULL)->getBounds()->i.x;
        (*(J2DPane**)(p + 0xc))->search(0x0000507275623034ULL)->move(t, *(f32*)(p + 0x158));
        t = (*(J2DPane**)(p + 0xc))->search(0x0050737461623034ULL)->getBounds()->i.y;
        off = (*(f32*)(p + 0x1a8) + (*(J2DPane**)(p + 0xc))->search(0x005068616e623034ULL)->getBounds()->i.y) - t;
        t = (*(J2DPane**)(p + 0xc))->search(0x50736375726f3032ULL)->getBounds()->i.x;
        (*(J2DPane**)(p + 0xc))->search(0x50736375726f3032ULL)->move(t, off);
    } else {
        t = (*(J2DPane**)(p + 0xc))->search(0x0050737461623034ULL)->getBounds()->i.x;
        (*(J2DPane**)(p + 0xc))->search(0x0050737461623034ULL)->move(t, *(f32*)(p + 0x150));
        t = (*(J2DPane**)(p + 0xc))->search(0x005068616e623034ULL)->getBounds()->i.x;
        (*(J2DPane**)(p + 0xc))->search(0x005068616e623034ULL)->move(t, *(f32*)(p + 0x154));
        t = (*(J2DPane**)(p + 0xc))->search(0x0000507275623034ULL)->getBounds()->i.x;
        (*(J2DPane**)(p + 0xc))->search(0x0000507275623034ULL)->move(t, *(f32*)(p + 0x158) + off);
        t = (*(J2DPane**)(p + 0xc))->search(0x0050737461623034ULL)->getBounds()->i.y;
        t = (*(f32*)(p + 0x1a8) + (*(J2DPane**)(p + 0xc))->search(0x0000507275623034ULL)->getBounds()->i.y) - t;
        off = (*(J2DPane**)(p + 0xc))->search(0x50736375726f3032ULL)->getBounds()->i.x;
        (*(J2DPane**)(p + 0xc))->search(0x50736375726f3032ULL)->move(off, t);
    }
    (*(J2DPane**)(p + 0xc))->search(0x50736375726f3031ULL)->setAlpha((u8)alpha);
    (*(J2DPane**)(p + 0xc))->search(0x50736375726f3032ULL)->setAlpha((u8)alpha);
    draw__9J2DScreenFffPC14J2DGrafContext(*(void**)(p + 0xc), lbl_80543664, lbl_80543664, ((void**)gGraphicsMgr)[4]);
    {
        f32 box[4];
        box[0] = lbl_80543664;
        box[1] = lbl_80543664;
        box[2] = lbl_80543654;
        box[3] = lbl_8054365C;
        fn_8013B414(gGraphicsMgr, box, 1);
    }
    fn_803E1668(p);
    fn_80440EE8(lbl_8053AED8);
}
#pragma auto_inline reset
extern const f32 lbl_805436CC;
extern const f32 lbl_80543690;
extern const f32 lbl_805436D4;
extern const f32 lbl_805436D0;
#include "Game/ItemBase.h"
#include "JSystem/J2D/J2DAnimation.h"
#include "dolphin/os/OSFastCast.h"
extern "C" u8 fn_8030A388(void*, s32);
extern "C" void Graphics_SetOrthoPort(void*);
extern "C" void fn_804316EC(void*);
extern "C" u8* sManager__8JUTVideo;
extern const f32 lbl_80543650, lbl_80543658, lbl_80543660, lbl_805436D8, lbl_805436DC, lbl_805436E0;
static inline u8 MenuEnabled803E(s32 i) { return (gGameContext[0x82] & (u8)(1 << (i + 4))) != 0; }
static inline s16 MenuNext803E(s16 old, s32 count) {
    s16 next = old;
    for (s32 i = 0; i < count; i++) {
        next++;
        if (next >= count) next = 0;
        if (!(gGameContext[0x82] & (u8)(1 << (next + 4)))) return next;
        if (next == old) return -1;
    }
    return -1;
}
static inline void MenuRestore803E(u8* p, const u64* a, const u64* b, const u64* c) {
    ((Pane803E4650*)(*(J2DPane**)(p + 8))->search(*a))->setAlpha(p[0x265]);
    ((Pane803E4650*)(*(J2DPane**)(p + 8))->search(*b))->setAlpha(p[0x266]);
    ((Pane803E4650*)(*(J2DPane**)(p + 8))->search(*c))->setAlpha(p[0x267]);
}

static inline void MenuSprite803E(JGeometry::TVec3f& pos, s32 id, DrawRec& rec, const u8* base=lbl_80477970) {
    void* res = (*(MenuResource803E**)(gGameContext + GAME_UI_ARCHIVE))->get('SOB ', base + 0xfa0);
    ((void(*)(void*,const JGeometry::TVec3f*,void*,s32,DrawRec*,f32,f32))Map_DrawSpriteFrame)(((void**)gGraphicsMgr)[8], &pos, res, id, &rec, 1.0f, 1.0f);
}

struct MenuFrameValue803E {s32 frame;};
struct MenuFrame803E {u8 _00[0x230];MenuFrameValue803E frame230[4];MenuFrameValue803E frame240[4];};

static inline void MenuMove803E(J2DPane* screen,u64 tag,f32 x,f32 y) { screen->search(tag)->move(x,y); }

#pragma opt_common_subs off
#pragma opt_propagation off
#pragma opt_lifetimes off
extern "C" void fn_803E51C4(void* param_1) {
    u8* p=(u8*)param_1;
    f32 size;
    JGeometry::TVec3f pos;
    JGeometry::TBox2f box;
    const u8* base=(const u8*)lbl_80477970;
    {
    u8* q=p;
    const u64* a=(u64*)(base+0x8a0);
    const u64* b=(u64*)(base+0x840);
    const u64* c=(u64*)(base+0x860);
    const u64* d=(u64*)(base+0x880);
    s32 mask;
    s32 i;
    for(i=0;i<4;i++,q+=4,a++,b++,c++,d++) {
        mask=1<<(i+4);
        if(MenuEnabled803E(i)&1) {
            s32 v=*(s32*)(q+0x220);
            s32 alpha;
            if(v==0) {p[0x26b]&=~(1<<i);alpha=0;}
            else if(v<36) alpha=150.0f*((f32)(v*v)/1296.0f);
            else {
                if(*(s16*)(p+0x25e)==0) p[0x26b]|=1<<i;
                if(p[0x26b]&(1<<i)) {
                    s16 t=*(s16*)(p+0x25e);
                    if(t<50) alpha=105.0f*((f32)(t*t)/2500.0f)+150.0f;
                    else {s32 n=50-(t-50);f32 pulse=(f32)(n*n)/2500.0f;alpha=105.0f*pulse+150.0f;}
                } else alpha=150;
            }
            ((Pane803E4650*)(*(J2DPane**)(p+8))->search(*a))->setAlpha(alpha);
            if(p[0x26b]&mask) {p[0x26b]&=~mask;MenuRestore803E(p,b,c,d);}
        } else {
            ((Pane803E4650*)(*(J2DPane**)(p+8))->search(*a))->setAlpha(0);
            if(fn_8030A388(gPadState,PlayerIndexToPadChannel(i))) {
                if(!(p[0x26b]&mask)&&*(s16*)(p+0x25c)==50) p[0x26b]|=mask;
                if(p[0x26b]&mask) {
                    s16 t=*(s16*)(p+0x25c);
                    f32 rate;
                    if(t<50) rate=(f32)(t*t)/2500.0f;
                    else {s32 n=50-(t-50);f32 pulse=(f32)(n*n)/2500.0f;rate=pulse;}
                    ((Pane803E4650*)(*(J2DPane**)(p+8))->search(*b))->setAlpha((f32)p[0x265]*rate);
                    ((Pane803E4650*)(*(J2DPane**)(p+8))->search(*c))->setAlpha((f32)p[0x266]*rate);
                    ((Pane803E4650*)(*(J2DPane**)(p+8))->search(*d))->setAlpha((f32)p[0x267]*rate);
                }
            } else if(p[0x26b]&mask) {p[0x26b]&=~mask;MenuRestore803E(p,b,c,d);}
        }
    }
    }
    draw__9J2DScreenFffPC14J2DGrafContext(*(void**)(p+8),0.0f,0.0f,((void**)gGraphicsMgr)[4]);
    if(*(s32*)(p+0x1d4)!=5) {
        if(*(s32*)(p+0x230)==0&&*(s32*)(p+0x234)==0&&*(s32*)(p+0x238)==0&&*(s32*)(p+0x23c)==0) {
            *(s16*)(p+0x250)=MenuNext803E(*(s16*)(p+0x250),*(s32*)(p+0x1bc)+1);
            if(*(s16*)(p+0x250)!=-1) (*(s32(*)[4])(p+0x230))[*(s16*)(p+0x250)]++;
        }
        if(*(s32*)(p+0x240)==0&&*(s32*)(p+0x244)==0&&*(s32*)(p+0x248)==0&&*(s32*)(p+0x24c)==0) {
            *(s16*)(p+0x252)=MenuNext803E(*(s16*)(p+0x252),*(s32*)(p+0x1bc)+1);
            if(*(s16*)(p+0x252)!=-1) (*(s32(*)[4])(p+0x240))[*(s16*)(p+0x252)]++;
        }
    }
    {
    u8* q=p;
    const u64* a=(u64*)(base+0x960);
    const u64* b=(u64*)(base+0x980);
    const u64* c=(u64*)(base+0x8e0);
    s32 i;
    for(i=0;i<*(s32*)(p+0x1bc)+1;q+=4,a++,b++,c+=4,i++) {

        if(*(s32*)(q+0x230)!=0) {
            ++*(s32*)(q+0x230);
            if(*(s32*)(q+0x230)>=*(s16*)(*(u8**)(q+0x38)+6)) *(s32*)(q+0x230)=0;
            *(f32*)(*(u8**)(q+0x38)+8)=(f32)*(s32*)(q+0x230);
            (*(J2DPane**)(q+0x18))->search(0x4e554c4c5f303031ULL)->animationTransform();
            if(i==*(s16*)(p+0x250) && *(s32*)(q+0x230)==*(s16*)(*(u8**)(q+0x38)+6)-10) {
                s16 old=*(s16*)(p+0x250);
                s16 next=MenuNext803E(old,*(s32*)(p+0x1bc)+1);
                if(next!=-1 && old!=next) {
                    *(s16*)(p+0x250)=next;
                    u8* r=p+next*4;
                    ((MenuFrame803E*)r)->frame230[0].frame++;
                    *(f32*)(*(u8**)(q+0x38)+8)=(f32)*(s32*)(r+0x230);
                    (*(J2DPane**)(r+0x18))->search(0x4e554c4c5f303031ULL)->animationTransform();
                }
            }
        }

        if(*(s32*)(q+0x240)!=0) {
            ++*(s32*)(q+0x240);
            if(*(s32*)(q+0x240)>=*(s16*)(*(u8**)(q+0x48)+6)) *(s32*)(q+0x240)=0;
            *(f32*)(*(u8**)(q+0x48)+8)=(f32)*(s32*)(q+0x240);
            (*(J2DPane**)(q+0x28))->search(0x4e64617461793030ULL)->animationTransform();
            if(i==*(s16*)(p+0x252) && *(s32*)(q+0x240)==*(s16*)(*(u8**)(q+0x48)+6)-10) {
                s16 old=*(s16*)(p+0x252);
                s16 next=MenuNext803E(old,*(s32*)(p+0x1bc)+1);
                if(next!=-1 && old!=next) {
                    *(s16*)(p+0x252)=next;
                    u8* r=p+next*4;
                    ((MenuFrame803E*)r)->frame240[0].frame++;
                    *(f32*)(*(u8**)(q+0x48)+8)=(f32)*(s32*)(r+0x240);
                    (*(J2DPane**)(r+0x28))->search(0x4e64617461793030ULL)->animationTransform();
                }
            }
        }

        size=(*(J2DPane**)(q+0x18))->search(0x4e554c4c5f303031ULL)->getWidth();
        J2DPane* pane=(*(J2DPane**)(p+8))->search(*a);
        f32 origin=(*(J2DPane**)(p+8))->search(0x4e554c4c5f303031ULL)->getBounds()->i.x+(*(J2DPane**)(p+8))->search(*a)->getBounds()->i.x;
        f32 x=origin+(pane->getWidth()-size)/2.0f;
        size=(*(J2DPane**)(q+0x18))->search(0x4e554c4c5f303031ULL)->getHeight();
        pane=(*(J2DPane**)(p+8))->search(*a);
        origin=(*(J2DPane**)(p+8))->search(0x4e554c4c5f303031ULL)->getBounds()->i.y+(*(J2DPane**)(p+8))->search(*a)->getBounds()->i.y;
        f32 y=origin+(pane->getHeight()-size)/2.0f;
        (*(J2DPane**)(q+0x18))->search(0x4e554c4c5f303031ULL)->move(x,y);
        x=(*(J2DPane**)(p+8))->search(0x004e646174613033ULL)->getBounds()->i.x+(*(J2DPane**)(p+8))->search(*b)->getBounds()->i.x;
        y=((*(J2DPane**)(p+8))->search(c[1])->getBounds()->i.y
            +((*(J2DPane**)(p+8))->search(0x004e646174613033ULL)->getBounds()->i.y+(*(J2DPane**)(p+8))->search(*b)->getBounds()->i.y))
            -(*(J2DPane**)(q+0x28))->search(0x0050636361613030ULL)->getBounds()->i.y;
        (*(J2DPane**)(q+0x28))->search(0x4e64617461793030ULL)->move(x,y);
        draw__9J2DScreenFffPC14J2DGrafContext(*(void**)(q+0x28),0.0f,0.0f,((void**)gGraphicsMgr)[4]);
        if(*(s32*)(p+0x1d4)!=5 && !(gGameContext[0x82]&(u8)(1<<(i+4))))
            draw__9J2DScreenFffPC14J2DGrafContext(*(void**)(q+0x18),0.0f,0.0f,((void**)gGraphicsMgr)[4]);
    }
    }
    box.set(0.0f,0.0f,224.0f,168.0f);
    fn_8013B414(gGraphicsMgr,&box,1);
    u8* row=p;
    const u64* a=(u64*)(base+0x820);
    const u64* b=(u64*)(base+0x530);
    u8* q=p;
    s32 i;
    for(i=0;i<4;i++,a++,b+=9,row+=9,q+=4) {
        DrawRec rec;
        rec.b26=0;
        J2DPane* pane=(*(J2DPane**)(p+8))->search(*a);
        size=pane->getWidth();
        pane=(*(J2DPane**)(p+8))->search(*a);
        pos.x=224.0f*(size/2.0f+*(f32*)((u8*)pane+0x30))/(f32)(s32)*(u16*)(*(u8**)(sManager__8JUTVideo+4)+4);
        pane=(*(J2DPane**)(p+8))->search(*a);
        size=pane->getHeight();
        pane=(*(J2DPane**)(p+8))->search(*a);
        pos.y=168.0f*(8.0f+(size/2.0f+*(f32*)((u8*)pane+0x34)))/(f32)(s32)*(u16*)(*(u8**)(sManager__8JUTVideo+4)+6);
        pos.z=0.0f;
        rec.ids[7]=i+12;
        u8 alpha=((u8*)(*(J2DPane**)(p+8))->search(*b))[0xb2];
        f32 ratio=(f32)alpha/(f32)row[0x2fe];
        if(!(gGameContext[0x82]&(u8)(1<<(i+4)))||*(s32*)(q+0x220)==0) {
            if(i>*(s32*)(p+0x1bc)) {
                ((u8*)&rec.w10)[0]=0x80;((u8*)&rec.w10)[1]=0x80;((u8*)&rec.w10)[2]=0x80;
                ((u8*)&rec.w10)[3]=(u8)(128.0f*ratio);
            } else ((u8*)&rec.w10)[3]=(u8)(255.0f*ratio);
            MenuSprite803E(pos,0x10,rec,base);
        } else {
            s32 v=*(s32*)(q+0x220);
            ((u8*)&rec.w10)[3]=(u8)(255.0f*ratio);
            if(v<=10) MenuSprite803E(pos,0xdb,rec,base);
            else if(v<=36) MenuSprite803E(pos,(v-10)/2+0xdb,rec,base);
            else if(v<100) MenuSprite803E(pos,0xe8,rec,base);
            else {
                const u8* sequence;
                s32 frame = v * 4;
                sequence = base + 0x40;
                s32 offset = frame - 100 * 4;
                MenuSprite803E(pos, *(const s32*)(sequence + offset) + 0x10, rec, base);
            }
        }
    }
    Graphics_SetOrthoPort(gGraphicsMgr);
    if(*(s32*)(p+0x1d4)==8) fn_804316EC(gMsgWindow);
    fn_80440EE8(lbl_8053AED8);
}
#pragma opt_common_subs reset
#pragma opt_propagation reset
#pragma opt_lifetimes reset
extern const f32 lbl_805436E4;
extern "C" void fn_803E64A0(u8* menu)
{
    // Animate the selected menu row and cursor, then draw the menu and overlay.
    const u64 cursorBaseTag = 0x50736375726f3031ULL;
    const u64 cursorHighlightTag = 0x50736375726f3032ULL;
    s32 state = *(s32*)(menu + 0x1d4);
    u8* layoutData = (u8*)lbl_80477970;
    u8* rowData;
    f32 paneY;
    f32 paneX;
    f32 highlightOffsetY;
    f32 rowAlpha;
    f32 cursorAlpha;
    f32 fadeProgress;
    if (state != 4) {
        if (*(s32*)(menu + 0x1e0) < 0x1e) {
            fadeProgress = MenuSquare803E(*(s32*)(menu + 0x1e0)) / lbl_805436B4;
        } else {
            fadeProgress = lbl_80543668 - MenuSquare803E(*(s32*)(menu + 0x1e0) - 0x1e) / lbl_805436B4;
        }
        cursorAlpha = fadeProgress * (f32)*(u8*)(menu + 0x268);
    } else {
        if (*(s32*)(menu + 0x1e0) < 0xf) {
            fadeProgress = MenuSquare803E(*(s32*)(menu + 0x1e0)) / lbl_805436C4;
        } else {
            fadeProgress = MenuSquare803E(*(s32*)(menu + 0x1e0) - 0xf) / lbl_805436C4;
        }
        cursorAlpha = lbl_805436C8 * fadeProgress;
    }
    s32 pulseFrame;
    if (state == 3 || (state == 4 && *(s16*)(menu + 0x254) <= 10)) {
        pulseFrame = *(s16*)(menu + 0x254);
        if (pulseFrame < 5) {
            pulseFrame = *(s16*)(menu + 0x254);
        } else {
            pulseFrame = 10 - pulseFrame;
        }
    } else {
        pulseFrame = 0;
    }
    rowAlpha = lbl_805436E4 * fadeProgress;
    highlightOffsetY = lbl_805436BC * MenuSquare803E(pulseFrame) / lbl_805436C0;
    rowData = menu;
    const u64* rowTags = (const u64*)(layoutData + 0xea8);
    const u64* normalTags = (const u64*)(layoutData + 0xec8);
    const u64* highlightTags = (const u64*)(layoutData + 0xee8);
    for (s32 rowIndex = 0; rowIndex < 4; rowIndex++, rowData += 4, rowTags++, normalTags++, highlightTags++) {
        if (rowIndex == *(s32*)(menu + 0x1bc)) {
            paneX = ((J2DPane*)*(void**)(menu + 4))->search(*rowTags)->getBounds()->i.x;
            ((J2DPane*)*(void**)(menu + 4))->search(*rowTags)->move(paneX, *(f32*)(rowData + 0x110) + highlightOffsetY);
            if (rowIndex == 0) {
                paneY = ((J2DPane*)*(void**)(menu + 4))->search(cursorHighlightTag)->getBounds()->i.x;
                ((J2DPane*)*(void**)(menu + 4))->search(cursorHighlightTag)->move(paneY, *(f32*)(menu + 0x1a0) + highlightOffsetY);
            } else {
                paneY = ((J2DPane*)*(void**)(menu + 4))->search(*(u64*)(layoutData + 0xea8))->getBounds()->i.y;
                paneY = (*(f32*)(menu + 0x1a0) + ((J2DPane*)*(void**)(menu + 4))->search(*rowTags)->getBounds()->i.y) - paneY;
                paneX = ((J2DPane*)*(void**)(menu + 4))->search(cursorHighlightTag)->getBounds()->i.x;
                ((J2DPane*)*(void**)(menu + 4))->search(cursorHighlightTag)->move(paneX, paneY);
            }
            ((J2DPane*)*(void**)(menu + 4))->search(*normalTags)->hide();
            ((J2DPane*)*(void**)(menu + 4))->search(*highlightTags)->show();
            ((J2DPane*)*(void**)(menu + 4))->search(*highlightTags)->setAlpha((u8)rowAlpha);
        } else {
            paneX = ((J2DPane*)*(void**)(menu + 4))->search(*rowTags)->getBounds()->i.x;
            ((J2DPane*)*(void**)(menu + 4))->search(*rowTags)->move(paneX, *(f32*)(rowData + 0x110));
            ((J2DPane*)*(void**)(menu + 4))->search(*normalTags)->show();
            ((J2DPane*)*(void**)(menu + 4))->search(*highlightTags)->hide();
        }
    }
    ((J2DPane*)*(void**)(menu + 4))->search(cursorBaseTag)->setAlpha((u8)cursorAlpha);
    ((J2DPane*)*(void**)(menu + 4))->search(cursorHighlightTag)->setAlpha((u8)cursorAlpha);
    draw__9J2DScreenFffPC14J2DGrafContext(*(void**)(menu + 4), lbl_80543664, lbl_80543664, ((void**)gGraphicsMgr)[4]);
    fn_80440EE8(lbl_8053AED8);
}

#pragma opt_common_subs reset
#pragma opt_loop_invariants reset
#pragma opt_propagation reset
extern "C" void fn_803E6A28(void) {}

extern "C" void fn_803E6A2C(u8* param_1) {
    if (fn_804366B8(*(void**)(param_1 + 0x5c)) != 0) {
        if (param_1[0x26e] == 0) {
            *(s32*)(param_1 + 0x1dc) = 9;
            param_1[0x26e] = 1;
        }
        if (*(s32*)(param_1 + 0x1bc) == 0) {
            *(s32*)(param_1 + 0x1b8) = 1;
        } else {
            *(s32*)(param_1 + 0x1b8) = 0;
        }
        PlayMenuSound(gSoundMgr, 0xb, -1);
    }
}

extern "C" u32 Pad_GetTriggeredButtons(void*, s32, s32);
extern "C" u32 fn_80309D48(void*, s32, s32);
extern "C" void fn_804034D4(s32, s32);
extern "C" void fn_80403494(s32, s32);
extern "C" void fn_80403454(s32, s32);


#define MENU_ALL_READY_803E(p) \
    (*(s32*)((p) + 0x1c0) == 4 && *(s32*)((p) + 0x1c4) == 4 && *(s32*)((p) + 0x1c8) == 4 && \
     *(s32*)((p) + 0x1cc) == 4)

extern "C" void fn_803E6AB0(u8* this_) {
    s32 rank;
    s32 m;
    s32 j;
    const u64* ra;
    const u64* rb;
    const u64* rc;
    const u64* rd;
    s32 n;
    u8* r;
    u8* q;
    const u64* a;
    const u64* b;
    const u64* c;
    const u64* hundredsA;
    const u64* hundredsB;
    const u64* tensA;
    const u64* tensB;
    const u64* onesA;
    const u64* onesB;
    u8* p = this_;
    u8* base = (u8*)lbl_80477970;
    const u64* tagA = (const u64*)(base + 0x9a0);
    const u64* tagB = (const u64*)(base + 0x9c0);
    const u64* tagC = (const u64*)(base + 0x9e0);
    const u64* rowA;
    const u64* rowB;
    const u64* rowC;
    const u64* rowD;
    s32 i;

    for (i = 0, r = this_, q = this_, a = (const u64*)(base + 0x9a0), b = (const u64*)(base + 0x9c0),
        c = (const u64*)(base + 0x9e0), hundredsA = (const u64*)(base + 0xaa0), hundredsB = (const u64*)(base + 0xac0),
        tensA = (const u64*)(base + 0xa60), tensB = (const u64*)(base + 0xa80), onesA = (const u64*)(base + 0xa20),
        onesB = (const u64*)(base + 0xa40), rowA = (const u64*)(base + 0xba8), rowB = (const u64*)(base + 0xc68),
        rowC = (const u64*)(base + 0xd28), rowD = (const u64*)(base + 0xde8);
         i < 4; i++, r += 2, q += 4, hundredsA++, a++, b++, hundredsB++, c++, onesA++, onesB++, tensA++, tensB++,
        rowA += 6, rowB += 6, rowC += 6, rowD += 6) {
        s32 t = *(s16*)(r + 0x254);
        if (t != 0) {
            *(s16*)(r + 0x254) = t + 1;
            if (*(s16*)(r + 0x254) >= 10) {
                *(s16*)(r + 0x254) = 0;
            }
        }
        if (i <= *(s32*)(p + 0x1bc)) {
            if (Pad_GetTriggeredButtons(gPadState, PlayerIndexToPadChannel(i), 0x1000)) {
                if (MENU_ALL_READY_803E(p)) {
                    *(s32*)(p + 0x1b8) = 0;
                    for (s32 k = 0; k < 4; k++) {
                        if (k <= *(s32*)(p + 0x1bc)) {
                            *(s16*)(p + 0x254 + k * 2) = 1;
                        }
                    }
                    if (p[0x26e] == 0) {
                        *(s32*)(p + 0x1dc) = 9;
                        p[0x26e] = 1;
                    }
                } else {
                    for (j = 0; j < 4; j++, tagA++, tagB++, tagC++) {
                        if (*(s32*)(p + 0x1c0 + j * 4) != 4) {
                            fn_804034D4(j, *(s32*)(p + 0x1f0 + j * 4));
                            fn_80403494(j, *(s32*)(p + 0x200 + j * 4));
                            fn_80403454(j, *(s32*)(p + 0x210 + j * 4));
                            *(s32*)(p + 0x1c0 + j * 4) = 4;
                            *(s16*)(p + 0x254 + j * 2) = 1;
                            *(s32*)(p + 0x1e0 + j * 4) = 0x1e;
                            MenuCursorAt803E(p, j, p + j * 4, tagA, tagB, tagC);
                        }
                    }
                }
                PlayMenuSound(gSoundMgr, 0xb, -1);
                return;
            }
            if (Pad_GetTriggeredButtons(gPadState, PlayerIndexToPadChannel(i), 0x100)) {
                if (MENU_ALL_READY_803E(p)) {
                    *(s32*)(p + 0x1b8) = 0;
                    for (s32 k = 0; k < 4; k++) {
                        if (k <= *(s32*)(p + 0x1bc)) {
                            *(s16*)(p + 0x254 + k * 2) = 1;
                        }
                    }
                    if (p[0x26e] == 0) {
                        *(s32*)(p + 0x1dc) = 9;
                        p[0x26e] = 1;
                    }
                    PlayMenuSound(gSoundMgr, 0xb, -1);
                } else if (*(s32*)(q + 0x1c0) == 3) {
                    fn_804034D4(i, *(s32*)(q + 0x1f0));
                    fn_80403494(i, *(s32*)(q + 0x200));
                    fn_80403454(i, *(s32*)(q + 0x210));
                    *(s32*)(q + 0x1c0) = 4;
                    *(s16*)(r + 0x254) = 1;
                    *(s32*)(q + 0x1e0) = 0x1e;
                    MenuCursorAt803E(p, i, q, a, b, c);
                    PlayMenuSound(gSoundMgr, 0xb, -1);
                    if (MENU_ALL_READY_803E(p)) {
                        *(s32*)(p + 0x1b8) = 0;
                        for (s32 k = 0; k < 4; k++) {
                            if (k <= *(s32*)(p + 0x1bc)) {
                                *(s16*)(p + 0x254 + k * 2) = 1;
                            }
                        }
                        if (p[0x26e] == 0) {
                            *(s32*)(p + 0x1dc) = 9;
                            p[0x26e] = 1;
                        }
                        return;
                    }
                } else if (*(s32*)(q + 0x1c0) < 3) {
                    switch (*(s32*)(q + 0x1c0)) {
                    case 0:
                        *(s32*)(q + 0x1f0) = *(s32*)(q + 0x1f0) + 1;
                        if (*(s32*)(q + 0x1f0) > 3) {
                            *(s32*)(q + 0x1f0) = 0;
                        }
                        n = fn_80403070(*(s32*)(q + 0x1f0));
                        MenuDigitPair803E(p, hundredsA, hundredsB, (ResTIMG*)MenuDigit803E(n / 100));
                        MenuDigitPair803E(p, tensA, tensB, (ResTIMG*)MenuDigit803E((n % 100) / 10));
                        MenuDigitPair803E(p, onesA, onesB, (ResTIMG*)MenuDigit803E(n % 10));
                        PlayMenuSound(gSoundMgr, 0x26, -1);
                        break;
                    case 1:
                        *(s32*)(q + 0x200) = *(s32*)(q + 0x200) + 1;
                        if (*(s32*)(q + 0x200) > 2) {
                            *(s32*)(q + 0x200) = 0;
                        }
                        rank = fn_8040305C(*(s32*)(q + 0x200)) - 1;
                        for (m = 0, ra = rowA, rb = rowB, rc = rowC, rd = rowD; m < 6; m++, ra++, rb++, rc++, rd++) {
                            if (m < rank) {
                                (*(J2DPane**)(p + 0x10))->search(*ra)->show();
                                (*(J2DPane**)(p + 0x10))->search(*rb)->show();
                                (*(J2DPane**)(p + 0x10))->search(*rc)->hide();
                                (*(J2DPane**)(p + 0x10))->search(*rd)->hide();
                            } else if (m == rank) {
                                (*(J2DPane**)(p + 0x10))->search(*ra)->hide();
                                (*(J2DPane**)(p + 0x10))->search(*rb)->hide();
                                (*(J2DPane**)(p + 0x10))->search(*rc)->show();
                                (*(J2DPane**)(p + 0x10))->search(*rd)->show();
                            } else {
                                (*(J2DPane**)(p + 0x10))->search(*ra)->hide();
                                (*(J2DPane**)(p + 0x10))->search(*rb)->hide();
                                (*(J2DPane**)(p + 0x10))->search(*rc)->hide();
                                (*(J2DPane**)(p + 0x10))->search(*rd)->hide();
                            }
                        }
                        PlayMenuSound(gSoundMgr, 0x26, -1);
                        break;
                    case 2:
                        *(s32*)(q + 0x210) = *(s32*)(q + 0x210) + 1;
                        if (*(s32*)(q + 0x210) > 2) {
                            *(s32*)(q + 0x210) = 0;
                        }
                        PlayMenuSound(gSoundMgr, 0x26, -1);
                        break;
                    }
                }
            } else if (Pad_GetTriggeredButtons(gPadState, PlayerIndexToPadChannel(i), 0x200)) {
                PlayMenuSound(gSoundMgr, 0xc, -1);
                if (*(s32*)(q + 0x1c0) == 4) {
                    *(s32*)(q + 0x1c0) = 3;
                    *(s32*)(q + 0x1e0) = 0x1e;
                    MenuCursorAt803E(p, i, q, a, b, c);
                } else {
                    for (s32 k = 0; k < 4; k++) {
                        if (k <= *(s32*)(p + 0x1bc) && *(s32*)(p + 0x1c0 + k * 4) == 4) {
                            *(s16*)(p + 0x254 + k * 2) = 1;
                        }
                    }
                    if (p[0x26e] == 0) {
                        *(s32*)(p + 0x1dc) = 9;
                        p[0x26e] = 1;
                    }
                    return;
                }
            } else if (fn_80309D48(gPadState, PlayerIndexToPadChannel(i), 8)) {
                if (*(s32*)(q + 0x1c0) > 0 && *(s32*)(q + 0x1c0) <= 3) {
                    *(s32*)(q + 0x1c0) = *(s32*)(q + 0x1c0) - 1;
                    if (*(s32*)(q + 0x1c0) == 2) {
                        *(s32*)(q + 0x1c0) = *(s32*)(q + 0x1c0) - 1;
                    }
                    *(s32*)(q + 0x1e0) = 0x1e;
                    MenuCursorAt803E(p, i, q, a, b, c);
                    PlayMenuSound(gSoundMgr, 0x26, -1);
                }
            } else if (fn_80309D48(gPadState, PlayerIndexToPadChannel(i), 4)) {
                if (*(s32*)(q + 0x1c0) >= 0 && *(s32*)(q + 0x1c0) < 3) {
                    *(s32*)(q + 0x1c0) = *(s32*)(q + 0x1c0) + 1;
                    if (*(s32*)(q + 0x1c0) == 2) {
                        *(s32*)(q + 0x1c0) = *(s32*)(q + 0x1c0) + 1;
                    }
                    *(s32*)(q + 0x1e0) = 0x1e;
                    MenuCursorAt803E(p, i, q, a, b, c);
                    if (*(s32*)(q + 0x1c0) == 3) {
                        *(s16*)(r + 0x254) = 1;
                    }
                    PlayMenuSound(gSoundMgr, 0x26, -1);
                }
            }
        }
        *(s32*)(q + 0x1e0) = *(s32*)(q + 0x1e0) + 1;
        if (*(s32*)(q + 0x1e0) >= 0x3c) {
            *(s32*)(q + 0x1e0) = 0;
        }
    }
}

extern "C" void fn_803E8210(u8* p) {
    s32 t;
    u8* q;
    u8 a;
    u8 b;
    u8 c;
    s32 i;

    a = 0;
    b = 0;
    c = 0;
    *(s16*)(p + 0x260) = *(s16*)(p + 0x260) + 1;
    if (*(s16*)(p + 0x260) > 0) {
        a = PaneState_SlideY(*(void**)(p + 0x64), 0x16, -200.0f, 0.0f, 0);
    }
    if (*(s16*)(p + 0x260) > 0x10) {
        b = PaneState_SlideY(*(void**)(p + 0x78), 0x18, -200.0f, 0.0f, 0);
    }
    q = p;
    i = 0;
    t = 4;
    for (; i < 4; i++, q += 4) {
        if (i <= *(s32*)(p + 0x1bc) && *(s16*)(p + 0x260) > t) {
            c = PaneState_SlideY(*(void**)(q + 0x68), 0x12, 150.0f, 0.0f, 0);
        }
        t += 5;
    }
    if (a != 0 && b != 0 && c != 0) {
        *(s32*)(p + 0x1d8) = *(s32*)(p + 0x1d4);
        *(s32*)(p + 0x1d4) = 0xd;
    }
}

#pragma opt_common_subs reset
#pragma opt_lifetimes off
extern "C" void fn_803E831C(u8* p) {
    u8* base = (u8*)lbl_80477970;
    f32 fade;
    f32 rate;
    f32 x;
    u64* tags;
    s32 k;

    if (*(s32*)(p + 0x1bc) != 3) {
        if (*(s32*)(p + 0x220) < 0x64) {
            *(s32*)(p + 0x220) = 0;
        } else if (*(s32*)(p + 0x220) < 0x70) {
            *(s32*)(p + 0x220) = *(s32*)(p + 0x220) + 1;
        } else if (*(s32*)(p + 0x220) < 0xd4) {
            *(s32*)(p + 0x220) = 0x70;
        } else {
            *(s32*)(p + 0x220) = *(s32*)(p + 0x220) + 1;
            if (*(s32*)(p + 0x220) >= 0xe0) {
                *(s32*)(p + 0x220) = 0;
            }
        }
    }

    (*(s16*)(p + 0x254))++;
    s32 titleTime = *(s16*)(p + 0x254);
    if (titleTime > 20) {
        if (titleTime < 28) {
            rate = MenuSquare803E(titleTime - 20) / 64.0f;
            *(f32*)(p + 0x164) = -200.0f * rate;
            fade = (f32)(8 - (*(s16*)(p + 0x254) - 20)) / 8.0f;
            if (fade < 0.0f) fade = 0.0f;
            else if (fade > 1.0f) fade = 1.0f;
            MenuFadePanes803E(p, (u64*)(base + 0x650), p + 0x322, 17, fade);
        } else {
            *(f32*)(p + 0x164) = -200.0f;
            MenuFadePanes803E(p, (u64*)(base + 0x650), p + 0x322, 17, 0.0f);
        }
    }
    s32 tabTime = *(s16*)(p + 0x254);
    if (tabTime > 0) {
        if (tabTime < 10) {
            x = MenuSquare803E(tabTime) / 100.0f;
            *(f32*)(p + 0x168) = -200.0f * x;
        } else {
            *(f32*)(p + 0x168) = -200.0f;
        }
    }
    s16 others[2];
    s16* row = others;
    s16* other = row;
    for (s32 i = 0; i < 3; i++) {
        if (i != *(s32*)(p + 0x1b8)) {
            *other++ = i;
        }
    }
    if (*(s32*)(p + 0x1dc) == 2) {
        tags = (u64*)(base + 0x6d8);
        for (k = 0; k < 3; k++, tags += 5) {
            s32 rowTime = *(s16*)(p + 0x254);
            if (rowTime > (int)k * 10) {
                if (rowTime < k * 10 + 10) {
                    *(f32*)(p + 0x184 + k * 4) = MenuSlide803E(rowTime - (int)k * 10, 300.0f, 100.0f);
                    fade = (f32)(10 - (*(s16*)(p + 0x254) - k * 30)) / 10.0f;
                    if (fade < 0.0f) fade = 0.0f;
                    else if (fade > 1.0f) fade = 1.0f;
                    MenuFadePanes803E(p, tags, p + 0x333 + k * 5, 5, fade);
                } else {
                    *(f32*)(p + 0x184 + k * 4) = 300.0f;
                    MenuFadePanes803E(p, tags, p + 0x333 + k * 5, 5, 0.0f);
                }
            }
        }
    } else {
        s32 n;
        for (k = n = 0; k < 2; k++, ++row, n++) {
            u8* alphas;
            int start = (int)k * 10;
            s32 end = k * 10 + 10;
            int delay = (int)n * 30;
            s32 rowTime = *(s16*)(p + 0x254);
            if (rowTime > start) {
                if (rowTime < end) {
                    *(f32*)(p + 0x184 + *row * 4) = MenuSlide803E(rowTime - start, 300.0f, 100.0f);
                    s32 slot = *row;
                    fade = (f32)(10 - (*(s16*)(p + 0x254) - delay)) / 10.0f;
                    if (fade < 0.0f) fade = 0.0f;
                    else if (fade > 1.0f) fade = 1.0f;
                    alphas = p + slot * 5;
                    u64* tags = (u64*)(base + 0x6d8);
                    tags += slot * 5;
                    for (s32 i = 0; i < 5; i++, alphas++, tags++) {
                        f32 alpha = alphas[0x333];
                        (*(J2DPane**)(p + 0xc))->search(*tags)->setAlpha((u8)(alpha * fade));
                    }
                } else {
                    s32 slot = *row;
                    *(f32*)(p + 0x184 + slot * 4) = 300.0f;
                    f32 hidden = 0.0f;
                    alphas = p + slot * 5;
                    tags = (u64*)(base + 0x6d8);
                    tags += slot * 5;
                    struct HiddenPanes {
                        static inline void run(u8* p, u8*& alphas, u64*& tags, f32 hidden) {
                            for (s32 i = 0; i < 5; i++, alphas++, tags++) {
                                f32 alpha = alphas[0x333];
                                (*(J2DPane**)(p + 0xc))->search(*tags)->setAlpha((u8)(alpha * hidden));
                            }
                        }
                    };
                    HiddenPanes::run(p, alphas, tags, hidden);
                }
            }
        }
        s32 rowTime = *(s16*)(p + 0x254);
        if (rowTime > 15) {
            if (rowTime < 23) {
                rate = MenuSquare803E(rowTime - 15) / 64.0f;
                ((f32*)(p + 0x184))[*(s32*)(p + 0x1b8)] = 300.0f * rate;
                s32 slot = *(s32*)(p + 0x1b8);
                fade = (f32)(8 - (*(s16*)(p + 0x254) - 15)) / 8.0f;
                if (fade < 0.0f) fade = 0.0f;
                else if (fade > 1.0f) fade = 1.0f;
                u8* alphas = p + slot * 5;
                u64* tags = (u64*)(base + 0x6d8);
                tags += slot * 5;
                for (s32 i = 0; i < 5; i++, alphas++, tags++) {
                    f32 alpha = alphas[0x333];
                    (*(J2DPane**)(p + 0xc))->search(*tags)->setAlpha((u8)(alpha * fade));
                }
            } else {
                ((f32*)(p + 0x184))[*(s32*)(p + 0x1b8)] = 300.0f;
                s32 slot = *(s32*)(p + 0x1b8);
                f32 hidden = 0.0f;
                u8* alphas = p + slot * 5;
                u64* tags = (u64*)(base + 0x6d8);
                tags += slot * 5;
                for (s32 i = 0; i < 5; i++, alphas++, tags++) {
                    f32 alpha = alphas[0x333];
                    (*(J2DPane**)(p + 0xc))->search(*tags)->setAlpha((u8)(alpha * hidden));
                }
            }
        }
    }
    s32 time = *(s16*)(p + 0x254);
    if (time > 15) {
        if (time < 23) {
            rate = MenuSquare803E(time - 15) / 64.0f;
            *(f32*)(p + 0x198) = -450.0f * rate;
            fade = (f32)(8 - (*(s16*)(p + 0x254) - 15)) / 8.0f;
            if (fade < 0.0f) fade = 0.0f;
            else if (fade > 1.0f) fade = 1.0f;
            MenuFadePanes803E(p, (u64*)(base + 0x750), p + 0x342, 26, fade);
        } else {
            *(f32*)(p + 0x198) = -450.0f;
            MenuFadePanes803E(p, (u64*)(base + 0x750), p + 0x342, 26, 0.0f);
        }
    }
    if (*(s16*)(p + 0x254) >= 48) {
        if (*(s32*)(p + 0x1dc) == 2) {
            *(s32*)(p + 0x360) = 6;
        } else if (*(s32*)(p + 0x1bc) == 0) {
            if (*(s32*)(p + 0x1b8) == 1) {
                *(s32*)(p + 0x360) = 6;
            } else if (*(s32*)(p + 0x1b8) == 1) {
                if (p[0x26e] == 0) {
                    *(s32*)(p + 0x1dc) = 1;
                    p[0x26e] = 1;
                }
            } else if (p[0x26e] == 0) {
                *(s32*)(p + 0x1dc) = 14;
                p[0x26e] = 1;
            }
        } else {
            if (*(s32*)(p + 0x1b8) == 0) {
                *(s32*)(p + 0x360) = 6;
            } else if (*(s32*)(p + 0x1b8) == 1) {
                if (p[0x26e] == 0) {
                    *(s32*)(p + 0x1dc) = 12;
                    p[0x26e] = 1;
                }
            } else if (p[0x26e] == 0) {
                *(s32*)(p + 0x1dc) = 14;
                p[0x26e] = 1;
            }
        }
        *(s16*)(p + 0x254) = 0;
    }
    *(s32*)(p + 0x1e0) = *(s32*)(p + 0x1e0) + 1;
    if (*(s32*)(p + 0x1e0) >= 30) {
        *(s32*)(p + 0x1e0) = 0;
    }
    (*(J2DPane**)(p + 0xc))->search(0x506d616462623037ULL)->move(*(f32*)(p + 0x15c), *(f32*)(p + 0x160) + *(f32*)(p + 0x164));
    PaneState_MoveFromCenter(*(void**)(p + 0x78), 0.0f, *(f32*)(p + 0x168));
    J2DPane* pane = (*(J2DPane**)(p + 0xc))->search(0x50737461623034ULL);
    x = *(f32*)(p + 0x16c) + *(f32*)(p + 0x184);
    pane->move(x, *(f32*)(p + 0x178));
    pane = (*(J2DPane**)(p + 0xc))->search(0x5068616e623034ULL);
    x = *(f32*)(p + 0x170) + *(f32*)(p + 0x188);
    pane->move(x, *(f32*)(p + 0x17c));
    pane = (*(J2DPane**)(p + 0xc))->search(0x507275623034ULL);
    x = *(f32*)(p + 0x174) + *(f32*)(p + 0x18c);
    pane->move(x, *(f32*)(p + 0x180));
    pane = (*(J2DPane**)(p + 0xc))->search(0x506c69626b6b3033ULL);
    x = *(f32*)(p + 0x190) + *(f32*)(p + 0x198);
    pane->move(x, *(f32*)(p + 0x194));
    fade = getBounds__7J2DPaneFv((*(J2DPane**)(p + 0xc))->search(0x50736375726f3032ULL))[1];
    pane = (*(J2DPane**)(p + 0xc))->search(0x50736375726f3032ULL);
    x = *(f32*)(p + 0x1a4) + ((f32*)(p + 0x184))[*(s32*)(p + 0x1b8)];
    pane->move(x, fade);
}
#pragma opt_lifetimes reset

// Handle option selection or return to the join screen if the player count changes.
extern "C" void PlayerJoinMenu_UpdateOptions(FsaPlayerJoinMenu* menu) {
    s32 playersMinusOne;
    s32 moveFrame = menu->mMoveFrames[0];
    if (moveFrame != 0) {
        menu->mMoveFrames[0] = moveFrame + 1;
        if (menu->mMoveFrames[0] > FSA_JOIN_MOVE_FRAMES) {
            menu->mMoveFrames[0] = 0;
        }
    }
    menu->mPlayerEntryFrames[0] = menu->mPlayerEntryFrames[0] + 1;
    if (menu->mPlayerEntryFrames[0] >= FSA_JOIN_ENTRY_FRAMES) {
        menu->mPlayerEntryFrames[0] = 0;
    }
    playersMinusOne = menu->mRequestedPlayersMinusOne;
    if (menu->mJoinedPlayers != playersMinusOne + 1 && playersMinusOne > 0) {
        menu->mJoinPromptPhase = 0xff;
        (((T803ED83C*)menu)->*sPlayerJoinMenuEntryHandlers[FSA_JOIN_MENU_STATE_WAIT_FOR_PLAYERS])();
    } else {
        if (Pad_IsTriggered(gPadState, PAD_BUTTON_A | PAD_BUTTON_START, gGameSharedState[SHARED_FLAG_OFFSET(FSA_JOIN_PAD_INDEX_OFFSET)] + 1) != 0) {
            if (menu->mSelectedOption < FSA_JOIN_OPTION_COUNT) {
                menu->mNextState = FSA_JOIN_MENU_STATE_DONE;
                PlayerJoinMenu_BeginOptionsExit((u8*)menu);
            }
            PlayMenuSound(gSoundMgr, FSA_LINK_SOUND_CONFIRM, -1);
        } else if (Pad_IsTriggered(gPadState, PAD_BUTTON_B, gGameSharedState[SHARED_FLAG_OFFSET(FSA_JOIN_PAD_INDEX_OFFSET)] + 1) != 0) {
            menu->mNextState = FSA_JOIN_MENU_STATE_COUNT_ENTERING;
            (((T803ED83C*)menu)->*sPlayerJoinMenuEntryHandlers[FSA_JOIN_MENU_STATE_OPTIONS_EXITING])();
            PlayMenuSound(gSoundMgr, FSA_LINK_SOUND_CANCEL, -1);
        } else if (Pad_IsRepeated(gPadState, PAD_BUTTON_DOWN, gGameSharedState[SHARED_FLAG_OFFSET(FSA_JOIN_PAD_INDEX_OFFSET)] + 1) != 0) {
            menu->mSelectedOption = menu->mSelectedOption + 1;
            if (menu->mSelectedOption >= FSA_JOIN_OPTION_COUNT) {
                menu->mSelectedOption = 0;
            }
            menu->mMoveFrames[0] = 1;
            menu->mBlinkFrames[0] = FSA_JOIN_BLINK_FRAMES / 2;
            PlayMenuSound(gSoundMgr, FSA_JOIN_SOUND_MOVE, -1);
        } else if (Pad_IsRepeated(gPadState, PAD_BUTTON_UP, gGameSharedState[SHARED_FLAG_OFFSET(FSA_JOIN_PAD_INDEX_OFFSET)] + 1) != 0) {
            menu->mSelectedOption = menu->mSelectedOption - 1;
            if (menu->mSelectedOption < 0) {
                menu->mSelectedOption = FSA_JOIN_OPTION_COUNT - 1;
            }
            menu->mMoveFrames[0] = 1;
            menu->mBlinkFrames[0] = FSA_JOIN_BLINK_FRAMES / 2;
            PlayMenuSound(gSoundMgr, FSA_JOIN_SOUND_MOVE, -1);
        }
    }
    menu->mBlinkFrames[0] = menu->mBlinkFrames[0] + 1;
    if (menu->mBlinkFrames[0] >= FSA_JOIN_BLINK_FRAMES) {
        menu->mBlinkFrames[0] = 0;
    }
}

#pragma opt_propagation reset
#pragma opt_common_subs reset
#pragma opt_lifetimes off
extern "C" void fn_803E926C(u8* p) {
    u8* base = (u8*)lbl_80477970;
    f32 fade;
    f32 rate;
    f32 x;
    (*(s16*)(p + 0x254))++;
    s32 titleTime = *(s16*)(p + 0x254);
    if (titleTime > 0) {
        if (titleTime < 25) {
            rate = MenuSquare803E(25 - titleTime) / 625.0f;
            *(f32*)(p + 0x164) = -200.0f * rate;
            fade = (f32)*(s16*)(p + 0x254) / 25.0f;
            if (fade < 0.0f) fade = 0.0f;
            else if (fade > 1.0f) fade = 1.0f;
            MenuFadePanes803E(p, (u64*)(base + 0x650), p + 0x322, 17, fade);
        } else {
            *(f32*)(p + 0x164) = 0.0f;
            MenuFadePanes803E(p, (u64*)(base + 0x650), p + 0x322, 17, 1.0f);
        }
    }
    s32 tabTime = *(s16*)(p + 0x254);
    if (tabTime > 25) {
        if (tabTime < 45) {
            x = MenuSquare803E(20 - (tabTime - 25)) / 400.0f;
            *(f32*)(p + 0x168) = -200.0f * x;
        } else {
            *(f32*)(p + 0x168) = 0.0f;
        }
    }
    for (s32 k = 0; k < 3; k++) {
        s32 rowTime = *(s16*)(p + 0x254);
        if (rowTime > (int)k * 10) {
            if (rowTime < k * 10 + 15) {
                rate = MenuSquare803E(15 - (rowTime - k * 10)) / 225.0f;
                *(f32*)(p + 0x184 + k * 4) = 300.0f * rate;
                fade = (f32)(*(s16*)(p + 0x254) - k * 10) / 15.0f;
                if (fade < 0.0f) fade = 0.0f;
                else if (fade > 1.0f) fade = 1.0f;
                MenuFadePanes803E(p, (u64*)(base + 0x6d8) + k * 5, p + 0x333 + k * 5, 5, fade);
            } else {
                *(f32*)(p + 0x184 + k * 4) = 0.0f;
                MenuFadePanes803E(p, (u64*)(base + 0x6d8) + k * 5, p + 0x333 + k * 5, 5, 1.0f);
            }
        }
    }
    s32 time = *(s16*)(p + 0x254);
    if (time > 0) {
        if (time < 15) {
            rate = MenuSquare803E(15 - time) / 225.0f;
            *(f32*)(p + 0x198) = -450.0f * rate;
            fade = (f32)*(s16*)(p + 0x254) / 15.0f;
            if (fade < 0.0f) fade = 0.0f;
            else if (fade > 1.0f) fade = 1.0f;
            MenuFadePanes803E(p, (u64*)(base + 0x750), p + 0x342, 26, fade);
        } else {
            *(f32*)(p + 0x198) = 0.0f;
            MenuFadePanes803E(p, (u64*)(base + 0x750), p + 0x342, 26, 1.0f);
        }
    }
    if (*(s16*)(p + 0x254) >= 75) {
        *(s16*)(p + 0x254) = 0;
        if (*(s32*)(p + 0x1bc) == 0) {
            *(s32*)(p + 0x1e0) = 0;
            *(s16*)(p + 0x254) = 0;
            *(s32*)(p + 0x1d8) = *(s32*)(p + 0x1d4);
            *(s32*)(p + 0x1d4) = 0;
        } else {
            *(s16*)(p + 0x254) = 0;
            *(s32*)(p + 0x1d8) = *(s32*)(p + 0x1d4);
            *(s32*)(p + 0x1d4) = 10;
        }
    }
    (*(J2DPane**)(p + 0xc))->search(0x506d616462623037ULL)->move(*(f32*)(p + 0x15c), *(f32*)(p + 0x160) + *(f32*)(p + 0x164));
    PaneState_MoveFromCenter(*(void**)(p + 0x78), 0.0f, *(f32*)(p + 0x168));
    J2DPane* pane = (*(J2DPane**)(p + 0xc))->search(0x50737461623034ULL);
    x = *(f32*)(p + 0x16c) + *(f32*)(p + 0x184);
    pane->move(x, *(f32*)(p + 0x178));
    pane = (*(J2DPane**)(p + 0xc))->search(0x5068616e623034ULL);
    x = *(f32*)(p + 0x170) + *(f32*)(p + 0x188);
    pane->move(x, *(f32*)(p + 0x17c));
    pane = (*(J2DPane**)(p + 0xc))->search(0x507275623034ULL);
    x = *(f32*)(p + 0x174) + *(f32*)(p + 0x18c);
    pane->move(x, *(f32*)(p + 0x180));
    pane = (*(J2DPane**)(p + 0xc))->search(0x506c69626b6b3033ULL);
    x = *(f32*)(p + 0x190) + *(f32*)(p + 0x198);
    pane->move(x, *(f32*)(p + 0x194));
    fade = getBounds__7J2DPaneFv((*(J2DPane**)(p + 0xc))->search(0x50736375726f3032ULL))[1];
    (*(J2DPane**)(p + 0xc))->search(0x50736375726f3032ULL)->move(*(f32*)(p + 0x1a4), fade);
}
#pragma opt_lifetimes reset
extern "C" s32 fn_804317AC(void*);
extern "C" s32 fn_80431740(void*);
extern "C" void SpawnParticleEffect(s32, f32*, s32, s32, s32, s32, s32, s32, f32);
extern "C" u8* sManager__8JUTVideo;
extern "C" const u64 lbl_80478190[];
extern const f32 lbl_80543658;
extern const f32 lbl_80543660;
extern const f32 lbl_80543664;
extern const f32 lbl_80543668;
extern const f32 lbl_805436D8;
extern const f32 lbl_805436DC;
extern const f32 lbl_80543700;
extern const f32 lbl_80543704;
// Advances the join prompt and animates the player entries.
extern "C" void fn_803E9A20(FsaPlayerJoinMenu* menu) {
    s32 player;
    f32 paneSpan;
    J2DPane* playerPane;
    u32 entryAction;
    u32 joinedAction;
    JGeometry::TVec3f firstEffectPos;
    JGeometry::TVec3f secondEffectPos;

    switch (menu->mJoinPromptPhase) {
    case FSA_JOIN_PROMPT_ENTERING:
        if (fn_804317AC(gMsgWindow)) {
            menu->mJoinPromptPhase = FSA_JOIN_PROMPT_WAITING;
        }
        break;
    case FSA_JOIN_PROMPT_LEAVING:
        if (fn_80431740(gMsgWindow)) {
            menu->mJoinPromptPhase = FSA_JOIN_PROMPT_ENTERING;
            menu->mPreviousState = menu->mState;
            menu->mState = 7;
        }
        break;
    case FSA_JOIN_PROMPT_WAITING:
    default:
        if (menu->mJoinedPlayers == menu->mRequestedPlayersMinusOne + 1) {
            menu->mJoinPromptPhase = FSA_JOIN_PROMPT_LEAVING;
            PlayMenuSound(gSoundMgr, 0xb, -1);
        } else if ((gGameContext[0x82] & 0x10) && Pad_IsGbaActive(gPadState, PlayerIndexToPadChannel(0))) {
            if (Pad_IsTriggered(gPadState, 0x1100, gGameSharedState[SHARED_FLAG_OFFSET(0x23c)] + 1)) {
                menu->mJoinPromptPhase = FSA_JOIN_PROMPT_LEAVING;
                PlayMenuSound(gSoundMgr, 0xb, -1);
            } else if (Pad_IsTriggered(gPadState, 0x200, gGameSharedState[SHARED_FLAG_OFFSET(0x23c)] + 1)) {
                menu->mJoinPromptPhase = FSA_JOIN_PROMPT_LEAVING;
                PlayMenuSound(gSoundMgr, 0xc, -1);
            }
        } else if (Pad_IsTriggered(gPadState, 0x1300, gGameSharedState[SHARED_FLAG_OFFSET(0x23c)] + 1)) {
            menu->mJoinPromptPhase = FSA_JOIN_PROMPT_LEAVING;
            PlayMenuSound(gSoundMgr, 0xb, -1);
        }
        break;
    }

    menu->mCycleFrame25E += 1;
    if (menu->mCycleFrame25E >= 100) {
        menu->mCycleFrame25E = 0;
    }
    menu->mCycleFrame25C += 1;
    if (menu->mCycleFrame25C >= 100) {
        menu->mCycleFrame25C = 0;
    }

    for (player = 0; player < 4; player++) {
        if (gGameContext[0x82] & (u8)(1 << (player + 4))) {
            menu->mPlayerEntryFrames[player] += 1;
            if (menu->mPlayerEntryFrames[player] >= 0x82) {
                menu->mPlayerEntryFrames[player] = 0x64;
            }
            if (menu->mPlayerEntryFrames[player] == 0xb) {
                ((u8*)menu->mPlayerActions[player])[0x44] = 0;
                ((u8*)menu->mPlayerActions[player])[0x45] = 0;
                entryAction = 0x10001;
                menu->mPlayerActions[player]->setAction(&entryAction);
            } else if (menu->mPlayerEntryFrames[player] == 0x24) {
                playerPane = menu->mScreen->search(lbl_80478190[player]);
                paneSpan = playerPane->mBounds.f.x - playerPane->mBounds.i.x;
                playerPane = menu->mScreen->search(lbl_80478190[player]);
                menu->mJoinEffectPos[0] = (lbl_805436D8 * (paneSpan * lbl_80543658 + playerPane->mGlobalBounds.i.x)) /
                                    (f32)(s32)*(u16*)(*(u8**)(sManager__8JUTVideo + 4) + 4);
                playerPane = menu->mScreen->search(lbl_80478190[player]);
                paneSpan = playerPane->mBounds.f.y - playerPane->mBounds.i.y;
                playerPane = menu->mScreen->search(lbl_80478190[player]);
                menu->mJoinEffectPos[1] = (lbl_805436DC * (lbl_80543660 + (paneSpan * lbl_80543658 + playerPane->mGlobalBounds.i.y))) /
                                    (f32)(s32)*(u16*)(*(u8**)(sManager__8JUTVideo + 4) + 6);
                menu->mJoinEffectPos[2] = lbl_80543664;
                ((u8*)menu->mPlayerActions[player])[0x44] = 0;
                ((u8*)menu->mPlayerActions[player])[0x45] = 0;
                joinedAction = 0x2000E;
                menu->mPlayerActions[player]->setAction(&joinedAction);
                firstEffectPos.set(lbl_80543704 + menu->mJoinEffectPos[0], menu->mJoinEffectPos[1] - lbl_80543700, menu->mJoinEffectPos[2]);
                SpawnParticleEffect(0, &firstEffectPos.x, 0xcb, 1, 0, 0, 0, 1, lbl_80543668);
                secondEffectPos.set(lbl_80543704 + menu->mJoinEffectPos[0], menu->mJoinEffectPos[1] - lbl_80543700, menu->mJoinEffectPos[2]);
                SpawnParticleEffect(0, &secondEffectPos.x, 0xcc, 1, 0, 0, 0, 1, lbl_80543668);
            }
        } else {
            menu->mPlayerEntryFrames[player] = 0;
        }
    }
}

extern "C" s32 fn_80403414(s32 a);
extern "C" s32 fn_804033D4(s32 a);
extern "C" s32 fn_8040336C(s32 a);
extern "C" void SpawnParticleEffect(s32 a, f32* v, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, f32 h);
// Handles confirm and cancel input and animates the active player entries.
extern "C" void fn_803E9EE8(u8* menu) {
    s32 player;
    f32 paneSpan;
    void* playerPane;
    u32 entryAction;
    u32 joinedAction;
    JGeometry::TVec3f firstEffectPos;
    JGeometry::TVec3f secondEffectPos;

    if (menu[0x26c] == 0xff) {
        if (*(s32*)(menu + 0x1bc) == 0) {
            MsgWindow_Open(gMsgWindow, 0xa9, (u8)(*(s32*)(menu + 0x1bc) + 1), 0);
        } else {
            MsgWindow_Open(gMsgWindow, 0xc4, (u8)(*(s32*)(menu + 0x1bc) + 1), 0);
        }
        menu[0x26c] = 0;
        *(s32*)(menu + 0x1d8) = *(s32*)(menu + 0x1d4);
        *(s32*)(menu + 0x1d4) = 8;
    } else if (Pad_IsTriggered(gPadState, 0x1100, gGameSharedState[SHARED_FLAG_OFFSET(0x23c)] + 1)) {
        if (*(s32*)(menu + 0x1d0) == *(s32*)(menu + 0x1bc) + 1) {
            *(s32*)(menu + 0x1b8) = 0;
            for (player = 0; player < 4; player++) {
                *(s32*)(menu + player * 4 + 0x1f0) = fn_80403414(player);
                *(s32*)(menu + player * 4 + 0x200) = fn_804033D4(player);
                *(s32*)(menu + player * 4 + 0x210) = fn_8040336C(player);
                *(s32*)(menu + player * 4 + 0x1c0) = 0;
            }
            *(s16*)(menu + 0x254) = 0;
            *(s32*)(menu + 0x1d8) = *(s32*)(menu + 0x1d4);
            *(s32*)(menu + 0x1d4) = 6;
        } else {
            if (*(s32*)(menu + 0x1bc) == 0) {
                MsgWindow_Open(gMsgWindow, 0xa9, (u8)(*(s32*)(menu + 0x1bc) + 1), 0);
            } else {
                MsgWindow_Open(gMsgWindow, 0xc4, (u8)(*(s32*)(menu + 0x1bc) + 1), 0);
            }
            menu[0x26c] = 0;
            *(s32*)(menu + 0x1d8) = *(s32*)(menu + 0x1d4);
            *(s32*)(menu + 0x1d4) = 8;
        }
        PlayMenuSound(gSoundMgr, 0xb, -1);
    } else if (Pad_IsTriggered(gPadState, 0x200, gGameSharedState[SHARED_FLAG_OFFSET(0x23c)] + 1)) {
        (((T803ED83C*)menu)->*sPlayerJoinMenuEntryHandlers[2])();
        PlayMenuSound(gSoundMgr, 0xc, -1);
    }

    *(s32*)(menu + 0x1e0) += 1;
    if (*(s32*)(menu + 0x1e0) >= 0x3c) {
        *(s32*)(menu + 0x1e0) = 0;
    }
    *(s16*)(menu + 0x25e) += 1;
    if (*(s16*)(menu + 0x25e) >= 100) {
        *(s16*)(menu + 0x25e) = 0;
    }
    *(s16*)(menu + 0x25c) += 1;
    if (*(s16*)(menu + 0x25c) >= 100) {
        *(s16*)(menu + 0x25c) = 0;
    }

    for (player = 0; player < 4; player++) {
        if (gGameContext[0x82] & (u8)(1 << (player + 4))) {
            *(s32*)(menu + player * 4 + 0x220) += 1;
            if (*(s32*)(menu + player * 4 + 0x220) >= 0x82) {
                *(s32*)(menu + player * 4 + 0x220) = 0x64;
            }
            if (*(s32*)(menu + player * 4 + 0x220) == 0xb) {
                ((u8*)*(void**)(menu + player * 4 + 0x7c))[0x44] = 0;
                ((u8*)*(void**)(menu + player * 4 + 0x7c))[0x45] = 0;
                entryAction = 0x10001;
                (*(FsaMenuAction**)(menu + player * 4 + 0x7c))->setAction(&entryAction);
            } else if (*(s32*)(menu + player * 4 + 0x220) == 0x24) {
                playerPane = (*(J2DPane**)(menu + 8))->search(lbl_80478190[player]);
                paneSpan = *(f32*)((u8*)playerPane + 0x28) - *(f32*)((u8*)playerPane + 0x20);
                playerPane = (*(J2DPane**)(menu + 8))->search(lbl_80478190[player]);
                *(f32*)(menu + 0x8c) = (lbl_805436D8 * (paneSpan * lbl_80543658 + *(f32*)((u8*)playerPane + 0x30))) /
                                    (f32)(s32)*(u16*)(*(u8**)(sManager__8JUTVideo + 4) + 4);
                playerPane = (*(J2DPane**)(menu + 8))->search(lbl_80478190[player]);
                paneSpan = *(f32*)((u8*)playerPane + 0x2c) - *(f32*)((u8*)playerPane + 0x24);
                playerPane = (*(J2DPane**)(menu + 8))->search(lbl_80478190[player]);
                *(f32*)(menu + 0x90) = (lbl_805436DC * (lbl_80543660 + (paneSpan * lbl_80543658 + *(f32*)((u8*)playerPane + 0x34)))) /
                                    (f32)(s32)*(u16*)(*(u8**)(sManager__8JUTVideo + 4) + 6);
                *(f32*)(menu + 0x94) = lbl_80543664;
                ((u8*)*(void**)(menu + player * 4 + 0x7c))[0x44] = 0;
                ((u8*)*(void**)(menu + player * 4 + 0x7c))[0x45] = 0;
                joinedAction = 0x2000E;
                (*(FsaMenuAction**)(menu + player * 4 + 0x7c))->setAction(&joinedAction);
                firstEffectPos.set(lbl_80543704 + *(f32*)(menu + 0x8c), *(f32*)(menu + 0x90) - lbl_80543700, *(f32*)(menu + 0x94));
                SpawnParticleEffect(0, &firstEffectPos.x, 0xcb, 1, 0, 0, 0, 1, lbl_80543668);
                secondEffectPos.set(lbl_80543704 + *(f32*)(menu + 0x8c), *(f32*)(menu + 0x90) - lbl_80543700, *(f32*)(menu + 0x94));
                SpawnParticleEffect(0, &secondEffectPos.x, 0xcc, 1, 0, 0, 0, 1, lbl_80543668);
            }
        } else {
            *(s32*)(menu + player * 4 + 0x220) = 0;
        }
    }
}

extern const f32 lbl_8054369C;
extern const f32 lbl_805436E8;
extern "C" void fn_803EA3F8(u8* p) {
    Tu803E1668Obj* menu = (Tu803E1668Obj*)p;
    f32 t;
    s32 frame;
    *(s16*)(p + 0x254) += 1;
    frame = *(s16*)(p + 0x254);
    if (frame > 0) {
        if (frame < 8) {
            *(f32*)(p + 0xa0) = MenuSlide803E(frame, lbl_8054369C, 64.0f);
            *(f32*)(p + 0xac) = MenuSlide803E(*(s16*)(p + 0x254), lbl_805436A0, 64.0f);
            t = (f32)(8 - *(s16*)(p + 0x254)) / 8.0f;
            if (t < 0.0f) t = 0.0f;
            else if (t > 1.0f) t = 1.0f;
            MenuFadeLinkPanes803E(p, sBodyTags, menu->bodyAlpha, 34, t);
            t = (f32)(8 - *(s16*)(p + 0x254)) / 8.0f;
            if (t < 0.0f) t = 0.0f;
            else if (t > 1.0f) t = 1.0f;
            MenuFadeLinkPanes803E(p, sFrameTags, menu->frameAlpha, 11, t);
        } else {
            *(f32*)(p + 0xa0) = lbl_8054369C;
            *(f32*)(p + 0xac) = lbl_805436A0;
            MenuFadeLinkPanes803E(p, sBodyTags, menu->bodyAlpha, 34, 0.0f);
            MenuFadeLinkPanes803E(p, sFrameTags, menu->frameAlpha, 11, 0.0f);
        }
    }
    frame = *(s16*)(p + 0x254);
    if (frame > 0) {
        if (frame < 8) {
            *(f32*)(p + 0xb8) = MenuSlide803E(frame, lbl_8054368C, 64.0f);
            *(f32*)(p + 0xbc) = MenuSlide803E(*(s16*)(p + 0x254), lbl_8054368C, 64.0f);
            t = (f32)(8 - *(s16*)(p + 0x254)) / 8.0f;
            if (t < 0.0f) t = 0.0f;
            else if (t > 1.0f) t = 1.0f;
            MenuFadeLinkPanes803E(p, sHeadTags, menu->headAlpha, 6, t);
        } else {
            *(f32*)(p + 0xb8) = lbl_8054368C;
            *(f32*)(p + 0xbc) = lbl_8054368C;
            MenuFadeLinkPanes803E(p, sHeadTags, menu->headAlpha, 6, 0.0f);
        }
    }
    for (s32 k = 0; k < 4; k++) {
        if (*(s16*)(p + 0x254) > (int)k * 5) {
            if (*(s16*)(p + 0x254) < k * 5 + 8) {
                s32 idx = 3 - k;
                *(f32*)(p + 0xe0 + idx * 4) = MenuSlide803E(*(s16*)(p + 0x254) - k * 5, lbl_805436A4, 64.0f);
                t = (f32)(8 - (*(s16*)(p + 0x254) - k * 5)) / 8.0f;
                if (t < 0.0f) t = 0.0f;
                else if (t > 1.0f) t = 1.0f;
                MenuFadeLinkPanes803E(p, sPlayerTags[idx], menu->playerAlpha[idx], 9, t);
            } else {
                s32 idx = 3 - k;
                *(f32*)(p + 0xe0 + idx * 4) = lbl_805436A4;
                MenuFadeLinkPanes803E(p, sPlayerTags[idx], menu->playerAlpha[idx], 9, 0.0f);
            }
        }
    }
    if (*(s16*)(p + 0x254) >= 23) {
        for (s32 i = 0; i < 4; i++) {
            if (i < *(s32*)(p + 0x1bc) + 1) {
                gGameContext[0x82] |= (u8)(1 << i);
                u8* q = gGameContext;
                q[0x83] &= ~(u8)(3 << (i * 2));
                q[0x83] |= (u8)(1 << (i * 2));
            } else {
                gGameContext[0x82] &= ~(u8)(1 << i);
                gGameContext[0x83] &= ~(u8)(3 << (i * 2));
            }
        }
        if (*(s32*)(p + 0x1d0) == *(s32*)(p + 0x1bc) + 1) {
            *(s32*)(p + 0x1d8) = *(s32*)(p + 0x1d4);
            *(s32*)(p + 0x1d4) = 0xf;
            if (*(s32*)(p + 0x1bc) == 2 && *(s32*)(gGameSharedState + SHARED_STATE_OFFSET(0x64)) == -1) {
                u8* g = gGameContext;
                *(u32*)(g + GAME_RNG_SEED) = *(u32*)(g + GAME_RNG_SEED) * 0x19660d + 0x3c6ef35f;
                u32 bits = (*(u32*)(g + GAME_RNG_SEED) >> 9) | 0x3f800000;
                f32 r = *(f32*)&bits;
                s32 v = (s32)(lbl_80543680 * (r - lbl_80543668));
                if (v >= 3) v = 2;
                *(s32*)(gGameSharedState + SHARED_STATE_OFFSET(0x64)) = v;
            }
            u8* rec = gSaveSlots + *(s32*)(gSaveSlots + 0x10) * 0xc8;
            if (rec[0x85] & 1) {
                gGameSharedState[SHARED_STATE_OFFSET(0x237)] = 5;
                *(s32*)(p + 0x360) = 6;
            } else {
                *(s32*)(gGameSharedState + SHARED_STAGE) = 8;
                *(s32*)(gGameSharedState + SHARED_STAGE_PART) = 3;
                *(s32*)(p + 0x360) = 7;
                gGameSharedState[SHARED_FLAG_OFFSET(0x242)] = 0;
            }
            gGameSharedState[SHARED_FLAG_OFFSET(0x23e)] = 0;
        } else {
            PlayerJoinMenu_BeginWaitForPlayers(p);
        }
        *(s16*)(p + 0x254) = 0;
    }
    (*(J2DPane**)(p + 8))->search(0x4e646174613033ULL)->move(*(f32*)(p + 0x98), *(f32*)(p + 0x9c) + *(f32*)(p + 0xa0));
    (*(J2DPane**)(p + 8))->search(0x4e646174613035ULL)->move(*(f32*)(p + 0xa4), *(f32*)(p + 0xa8) + *(f32*)(p + 0xac));
    (*(J2DPane**)(p + 8))->search(0x4e646174613036ULL)->move(*(f32*)(p + 0xb0), *(f32*)(p + 0xb4) + *(f32*)(p + 0xb8));
    PaneState_MoveFromCenter(*(void**)(p + 0x78), lbl_80543664, *(f32*)(p + 0xbc));
    (*(J2DPane**)(p + 8))->search(0x50706c6c626b3032ULL)->move(*(f32*)(p + 0xc0), *(f32*)(p + 0xd0) + *(f32*)(p + 0xe0));
    (*(J2DPane**)(p + 8))->search(0x50706c6c626b3132ULL)->move(*(f32*)(p + 0xc4), *(f32*)(p + 0xd4) + *(f32*)(p + 0xe4));
    (*(J2DPane**)(p + 8))->search(0x50706c6c626b3232ULL)->move(*(f32*)(p + 0xc8), *(f32*)(p + 0xd8) + *(f32*)(p + 0xe8));
    (*(J2DPane**)(p + 8))->search(0x50706c6c626b3332ULL)->move(*(f32*)(p + 0xcc), *(f32*)(p + 0xdc) + *(f32*)(p + 0xec));
}

extern const f32 lbl_805436A0;
extern const f32 lbl_805436A4;
extern const f32 lbl_80543708;
#pragma opt_common_subs off
extern "C" void fn_803EAEC8(u8* p) {
    u8* base = (u8*)lbl_80477970;
    f32 fade;
    s32 d;
    f32 span;
    void* r;
    u32 t1;
    u32 t2;
    JGeometry::TVec3f v1;
    JGeometry::TVec3f v2;

    (*(s16*)(p + 0x254))++;
    if (*(s16*)(p + 0x254) > 0) {
        if (*(s16*)(p + 0x254) < 25) {
            d = 25 - *(s16*)(p + 0x254);
            fade = (f32)(d * d) / lbl_805436F8;
            *(f32*)(p + 0xa0) = lbl_8054369C * fade;
            d = 25 - *(s16*)(p + 0x254);
            fade = (f32)(d * d) / lbl_805436F8;
            *(f32*)(p + 0xac) = lbl_805436A0 * fade;
            fade = (f32)*(s16*)(p + 0x254) / lbl_805436C0;
            if (fade < lbl_80543664) fade = lbl_80543664;
            else if (fade > lbl_80543668) fade = lbl_80543668;
            MenuFadeLinkPanes803E(p, (u64*)(base + 0x420), p + 0x2dc, 34, fade);
            fade = (f32)*(s16*)(p + 0x254) / lbl_805436C0;
            if (fade < lbl_80543664) fade = lbl_80543664;
            else if (fade > lbl_80543668) fade = lbl_80543668;
            MenuFadeLinkPanes803E(p, (u64*)(base + 0x398), p + 0x2cb, 11, fade);
        } else {
            *(f32*)(p + 0xa0) = *(f32*)(p + 0xac) = lbl_80543664;
            MenuFadeLinkPanes803E(p, (u64*)(base + 0x420), p + 0x2dc, 34, lbl_80543668);
            MenuFadeLinkPanes803E(p, (u64*)(base + 0x398), p + 0x2cb, 11, lbl_80543668);
        }
    }
    if (*(s16*)(p + 0x254) > 25) {
        if (*(s16*)(p + 0x254) < 45) {
            d = 20 - (*(s16*)(p + 0x254) - 25);
            fade = (f32)(d * d) / lbl_805436B0;
            *(f32*)(p + 0xb8) = lbl_8054368C * fade;
            d = 20 - (*(s16*)(p + 0x254) - 25);
            fade = (f32)(d * d) / lbl_805436B0;
            *(f32*)(p + 0xbc) = lbl_8054368C * fade;
            fade = (f32)(*(s16*)(p + 0x254) - 25) / lbl_80543708;
            if (fade < lbl_80543664) fade = lbl_80543664;
            else if (fade > lbl_80543668) fade = lbl_80543668;
            MenuFadeLinkPanes803E(p, (u64*)(base + 0x3f0), p + 0x2d6, 6, fade);
        } else {
            *(f32*)(p + 0xb8) = *(f32*)(p + 0xbc) = lbl_80543664;
            MenuFadeLinkPanes803E(p, (u64*)(base + 0x3f0), p + 0x2d6, 6, lbl_80543668);
        }
    }
    for (s32 k = 0; k < 4; k++) {
        if (*(s16*)(p + 0x254) > (int)k * 5) {
            if (*(s16*)(p + 0x254) < k * 5 + 15) {
                d = 15 - (*(s16*)(p + 0x254) - k * 5);
                fade = (f32)(d * d) / lbl_805436C4;
                *(f32*)(p + 0xe0 + k * 4) = lbl_805436A4 * fade;
                fade = (f32)(*(s16*)(p + 0x254) - k * 5) / lbl_805436FC;
                if (fade < lbl_80543664) fade = lbl_80543664;
                else if (fade > lbl_80543668) fade = lbl_80543668;
                MenuFadeLinkPanes803E(p, (u64*)(base + 0x530) + k * 9, p + 0x2fe + k * 9, 9, fade);
            } else {
                *(f32*)(p + 0xe0 + k * 4) = lbl_80543664;
                MenuFadeLinkPanes803E(p, (u64*)(base + 0x530) + k * 9, p + 0x2fe + k * 9, 9, lbl_80543668);
            }
        }
    }

    *(s16*)(p + 0x25e) += 1;
    if (*(s16*)(p + 0x25e) >= 100) {
        *(s16*)(p + 0x25e) = 0;
    }

    const u64* tags = (const u64*)(base + 0x820);
    for (s32 player = 0; player < 4; player++) {
        if ((gGameContext[0x82] & (u8)(1 << (player + 4))) && lbl_80543664 == *(f32*)(p + player * 4 + 0xe0)) {
            *(s32*)(p + player * 4 + 0x220) += 1;
            if (*(s32*)(p + player * 4 + 0x220) >= 0x82) {
                *(s32*)(p + player * 4 + 0x220) = 0x64;
            }
            if (*(s32*)(p + player * 4 + 0x220) == 0xb) {
                ((u8*)*(void**)(p + player * 4 + 0x7c))[0x44] = 0;
                ((u8*)*(void**)(p + player * 4 + 0x7c))[0x45] = 0;
                t1 = 0x10001;
                (*(FsaMenuAction**)(p + player * 4 + 0x7c))->setAction(&t1);
            } else if (*(s32*)(p + player * 4 + 0x220) == 0x24) {
                r = (*(J2DPane**)(p + 8))->search(tags[player]);
                span = *(f32*)((u8*)r + 0x28) - *(f32*)((u8*)r + 0x20);
                r = (*(J2DPane**)(p + 8))->search(tags[player]);
                *(f32*)(p + 0x8c) = (lbl_805436D8 * (span * lbl_80543658 + *(f32*)((u8*)r + 0x30))) /
                                    (f32)(s32)*(u16*)(*(u8**)(sManager__8JUTVideo + 4) + 4);
                r = (*(J2DPane**)(p + 8))->search(tags[player]);
                span = *(f32*)((u8*)r + 0x2c) - *(f32*)((u8*)r + 0x24);
                r = (*(J2DPane**)(p + 8))->search(tags[player]);
                *(f32*)(p + 0x90) = (lbl_805436DC * (lbl_80543660 + (span * lbl_80543658 + *(f32*)((u8*)r + 0x34)))) /
                                    (f32)(s32)*(u16*)(*(u8**)(sManager__8JUTVideo + 4) + 6);
                *(f32*)(p + 0x94) = lbl_80543664;
                ((u8*)*(void**)(p + player * 4 + 0x7c))[0x44] = 0;
                ((u8*)*(void**)(p + player * 4 + 0x7c))[0x45] = 0;
                t2 = 0x2000E;
                (*(FsaMenuAction**)(p + player * 4 + 0x7c))->setAction(&t2);
                v1.set(lbl_80543704 + *(f32*)(p + 0x8c), *(f32*)(p + 0x90) - lbl_80543700, *(f32*)(p + 0x94));
                SpawnParticleEffect(0, &v1.x, 0xcb, 1, 0, 0, 0, 1, lbl_80543668);
                v2.set(lbl_80543704 + *(f32*)(p + 0x8c), *(f32*)(p + 0x90) - lbl_80543700, *(f32*)(p + 0x94));
                SpawnParticleEffect(0, &v2.x, 0xcc, 1, 0, 0, 0, 1, lbl_80543668);
            }
        } else {
            *(s32*)(p + player * 4 + 0x220) = 0;
        }
    }

    if (*(s16*)(p + 0x254) >= 75) {
        *(s16*)(p + 0x254) = 0;
        *(s32*)(p + 0x1d8) = *(s32*)(p + 0x1d4);
        *(s32*)(p + 0x1d4) = 7;
    }
    (*(J2DPane**)(p + 8))->search(0x4e646174613033ULL)->move(*(f32*)(p + 0x98), *(f32*)(p + 0x9c) + *(f32*)(p + 0xa0));
    (*(J2DPane**)(p + 8))->search(0x4e646174613035ULL)->move(*(f32*)(p + 0xa4), *(f32*)(p + 0xa8) + *(f32*)(p + 0xac));
    (*(J2DPane**)(p + 8))->search(0x4e646174613036ULL)->move(*(f32*)(p + 0xb0), *(f32*)(p + 0xb4) + *(f32*)(p + 0xb8));
    PaneState_MoveFromCenter(*(void**)(p + 0x78), lbl_80543664, *(f32*)(p + 0xbc));
    (*(J2DPane**)(p + 8))->search(0x50706c6c626b3032ULL)->move(*(f32*)(p + 0xc0), *(f32*)(p + 0xd0) + *(f32*)(p + 0xe0));
    (*(J2DPane**)(p + 8))->search(0x50706c6c626b3132ULL)->move(*(f32*)(p + 0xc4), *(f32*)(p + 0xd4) + *(f32*)(p + 0xe4));
    (*(J2DPane**)(p + 8))->search(0x50706c6c626b3232ULL)->move(*(f32*)(p + 0xc8), *(f32*)(p + 0xd8) + *(f32*)(p + 0xe8));
    (*(J2DPane**)(p + 8))->search(0x50706c6c626b3332ULL)->move(*(f32*)(p + 0xcc), *(f32*)(p + 0xdc) + *(f32*)(p + 0xec));
}
#pragma opt_common_subs reset
extern "C" void fn_80402E08(void*, f32, f32);
#pragma opt_common_subs on
#pragma opt_lifetimes off
extern "C" void fn_803EBAA8(u8* p) {
    Tu803E1668Obj* menu = (Tu803E1668Obj*)p;
    struct Hidden {
        static inline void slideRow(u8* p, s32* other, const s32 start, const s32 stop, const s32 offset, const f32 hidden) {
            Tu803E1668Obj* menu = (Tu803E1668Obj*)p;
            s32 cursor;
            s32 rowTime = menu->timer;
            if (rowTime > start) {
                if (rowTime < stop) {
                    menu->slide[*other] = lbl_805436AC * (MenuSquare803E(rowTime - offset) / 64.0f);
                    s32 row = *other;
                    f32 rate = (f32)(8 - (menu->timer - offset)) / 8.0f;
                    if (rate < 0.0f) rate = 0.0f;
                    else if (rate > 1.0f) rate = 1.0f;
                    for (cursor = 0; cursor < 6; cursor++) {
                        f32 alpha = menu->rowAlpha[row][cursor];
                        (*(J2DPane**)(p + 4))->search(sRowTags[row][cursor])->setAlpha((u8)(alpha * rate));
                    }
                } else {
                    menu->slide[*other] = lbl_805436AC;
                    s32 row = *other;
                    s32 first = 0;
                    first += row * 6;
                    cursor = (s32)sRowTags[row];
                    for (s32 i = 0; i < 6; i++, cursor += 8) {
                        f32 alpha = menu->rowAlpha[0][first + i];
                        (*(J2DPane**)(p + 4))->search(*(u64*)cursor)->setAlpha((u8)(alpha * hidden));
                    }
                }
            }
        }
    };
    struct Delay { s32 frames; };
    Delay start;
    Delay stop;
    Delay offset;
    s32 others[3];
    s32* other = others;
    s32* dest = other;
    f32 rate;

    for (s32 n = 0; n < 4; n++) {
        if (n != menu->selection) {
            *dest++ = n;
        }
    }

    menu->timer++;
    s32 time = menu->timer;
    if (time > 20) {
        if (time < 28) {
            *(f32*)(p + 0xf8) = lbl_805436A8 * (MenuSquare803E(time - 20) / 64.0f);
            rate = (f32)(8 - (menu->timer - 20)) / 8.0f;
            if (rate < 0.0f) rate = 0.0f;
            else if (rate > 1.0f) rate = 1.0f;
            MenuSetPaneAlphas803E(p, sPanelTags, menu->panelAlpha, 17, rate);
        } else {
            *(f32*)(p + 0xf8) = lbl_805436A8;
            MenuSetPaneAlphas803E(p, sPanelTags, menu->panelAlpha, 17, 0.0f);
        }
    }

    s32 tabTime = menu->timer;
    if (tabTime > 0) {
        if (tabTime < 8) {
            *(f32*)(p + 0xfc) = lbl_8054368C * (MenuSquare803E(tabTime) / 64.0f);
        } else {
            *(f32*)(p + 0xfc) = lbl_8054368C;
        }
    }

    start.frames = 0;
    stop = start;
    s32 k = 0;
    offset = start;
    stop.frames = 8;
    for (; k < 3; k++, start.frames += 5, stop.frames += 5, offset.frames += 5, other++) {
        Hidden::slideRow(p, other, start.frames, stop.frames, offset.frames, 0.0f);
    }

    time = menu->timer;
    if (time > 15) {
        if (time < 23) {
            menu->slide[menu->selection] = lbl_805436AC * (MenuSquare803E(time - 15) / 64.0f);
            s32 row = menu->selection;
            rate = (f32)(8 - (menu->timer - 15)) / 8.0f;
            if (rate < 0.0f) rate = 0.0f;
            else if (rate > 1.0f) rate = 1.0f;
            MenuSetPaneAlphas803E(p, sRowTags[row], menu->rowAlpha[row], 6, rate);
        } else {
            menu->slide[menu->selection] = lbl_805436AC;
            s32 row = menu->selection;
            MenuSetPaneAlphas803E(p, sRowTags[row], menu->rowAlpha[row], 6, 0.0f);
        }
    }

    time = menu->timer;
    if (time > 15) {
        if (time < 23) {
            *(f32*)(p + 0x138) = *(f32*)(p + 0x14c) = lbl_805436B0 * (MenuSquare803E(time - 15) / 64.0f);
            rate = (f32)(8 - (menu->timer - 15)) / 8.0f;
            if (rate < 0.0f) rate = 0.0f;
            else if (rate > 1.0f) rate = 1.0f;
            MenuSetPaneAlphas803E(p, sItemTags, menu->itemAlpha, 29, rate);
            MenuSetPaneAlphas803E(p, sPlayerItemTags, menu->miscAlpha, 22, rate);
        } else {
            *(f32*)(p + 0x138) = *(f32*)(p + 0x14c) = lbl_805436B0;
            MenuSetPaneAlphas803E(p, sItemTags, menu->itemAlpha, 29, 0.0f);
            MenuSetPaneAlphas803E(p, sPlayerItemTags, menu->miscAlpha, 22, 0.0f);
        }
    }

    if (menu->timer >= 28) {
        if (*(s32*)(p + 0x1dc) == 15) {
            s32 selection = menu->selection;
            if (*(s32*)(p + 0x1d0) == selection + 1 || selection == 0) {
                *(s32*)(p + 0x1d8) = *(s32*)(p + 0x1d4);
                *(s32*)(p + 0x1d4) = 15;
                if (menu->selection == 2 && *(s32*)(gGameSharedState + SHARED_STATE_OFFSET(0x64)) == -1) {
                    u8* game = gGameContext;
                    *(u32*)(game + GAME_RNG_SEED) = *(u32*)(game + GAME_RNG_SEED) * 0x19660d + 0x3c6ef35f;
                    u32 bits = (*(u32*)(game + GAME_RNG_SEED) >> 9) | 0x3f800000;
                    s32 choice = (s32)(lbl_80543680 * (*(f32*)&bits - 1.0f));
                    if (choice >= 3) {
                        choice = 2;
                    }
                    *(s32*)(gGameSharedState + SHARED_STATE_OFFSET(0x64)) = choice;
                }
                u8* record = gSaveSlots + *(s32*)(gSaveSlots + 0x10) * 0xc8;
                if (record[0x85] & 1) {
                    gGameSharedState[SHARED_STATE_OFFSET(0x237)] = 5;
                    *(s32*)(p + 0x360) = 6;
                } else {
                    *(s32*)(gGameSharedState + SHARED_STAGE) = 8;
                    *(s32*)(gGameSharedState + SHARED_STAGE_PART) = 3;
                    *(s32*)(p + 0x360) = 7;
                    gGameSharedState[SHARED_FLAG_OFFSET(0x242)] = 0;
                }
                gGameSharedState[SHARED_FLAG_OFFSET(0x23e)] = 0;
            } else {
                PlayerJoinMenu_BeginWaitForPlayers(p);
            }
        } else if (menu->selection == 0) {
            (((T803ED83C*)p)->*sPlayerJoinMenuEntryHandlers[9])();
        } else {
            p[0x26c] = 0;
            (((T803ED83C*)p)->*sPlayerJoinMenuEntryHandlers[5])();
        }
    }

    if (menu->timer >= 53) {
        menu->timer = 0;
    }
    ++*(s32*)(p + 0x1e0);
    if (*(s32*)(p + 0x1e0) >= 30) {
        *(s32*)(p + 0x1e0) = 0;
    }

    (*(J2DPane**)(p + 4))->search(0x506d616462623037ULL)->move(*(f32*)(p + 0xf0), *(f32*)(p + 0xf4) + *(f32*)(p + 0xf8));
    PaneState_MoveFromCenter(*(void**)(p + 0x78), 0.0f, *(f32*)(p + 0xfc));
    (*(J2DPane**)(p + 4))->search(0x00506e6f70623034ULL)->move(*(f32*)(p + 0x100) + menu->slide[0], *(f32*)(p + 0x110));
    (*(J2DPane**)(p + 4))->search(0x00506e6f70623038ULL)->move(*(f32*)(p + 0x104) + menu->slide[1], *(f32*)(p + 0x114));
    (*(J2DPane**)(p + 4))->search(0x00506e6f70623132ULL)->move(*(f32*)(p + 0x108) + menu->slide[2], *(f32*)(p + 0x118));
    (*(J2DPane**)(p + 4))->search(0x00506e6f70623136ULL)->move(*(f32*)(p + 0x10c) + menu->slide[3], *(f32*)(p + 0x11c));
    (*(J2DPane**)(p + 4))->search(0x004e646174613032ULL)->move(*(f32*)(p + 0x130) + *(f32*)(p + 0x138), *(f32*)(p + 0x134));
    (*(J2DPane**)(p + 4))->search(0x004e646174613035ULL)->move(*(f32*)(p + 0x13c) + *(f32*)(p + 0x14c), *(f32*)(p + 0x140));
    (*(J2DPane**)(p + 4))->search(0x004e646174613037ULL)->move(*(f32*)(p + 0x144) + *(f32*)(p + 0x14c), *(f32*)(p + 0x148));
    rate = (*(J2DPane**)(p + 4))->search(0x50736375726f3032ULL)->getBounds()->i.y;
    (*(J2DPane**)(p + 4))->search(0x50736375726f3032ULL)->move(*(f32*)(p + 0x19c) + menu->slide[menu->selection], rate);
}
#pragma opt_lifetimes reset
#pragma opt_common_subs reset
extern "C" void fn_80403680(void* p);
// Handles player-count selection and configures the controller slots when confirmed.
extern "C" void fn_803EC804(u8* menu) {
    s32 slotModeShift;
    s32 slot;
    if (*(s16*)(menu + 0x254) != 0) {
        *(s16*)(menu + 0x254) += 1;
        if (*(s16*)(menu + 0x254) > 10) {
            *(s16*)(menu + 0x254) = 0;
        }
    }
    *(s32*)(menu + 0x220) += 1;
    if (*(s32*)(menu + 0x220) >= 0x1e) {
        *(s32*)(menu + 0x220) = 0;
    }
    if (Pad_IsTriggered(gPadState, 0x1100, 1) != 0) {
        if (*(s32*)(menu + 0x1bc) == 0) {
            *(s32*)(menu + 0x1b8) = 1;
            gGameContext[0x7e] = 0;
            gGameContext[0x82] |= 0x10;
            gGameContext[0x82] &= ~0x20;
            gGameContext[0x82] &= ~0x40;
            gGameContext[0x82] &= 0x7f;
            gGameContext[0x82] |= 0x1;
            gGameContext[0x82] &= ~0x2;
            gGameContext[0x82] &= ~0x4;
            gGameContext[0x82] &= ~0x8;
            if (Pad_IsGbaActive(gPadState, PlayerIndexToPadChannel(0)) != 0) {
                u8* controllerConfig = gGameContext;
                controllerConfig[0x83] &= ~0x3;
                controllerConfig[0x83] |= 0x1;
            } else {
                u8* controllerConfig = gGameContext;
                controllerConfig[0x83] &= ~0x3;
                controllerConfig[0x83] |= 0x2;
            }
            gGameContext[0x83] &= ~0xc;
            gGameContext[0x83] &= ~0x30;
            gGameContext[0x83] &= 0x3f;
            *(s32*)(menu + 0x1dc) = 0xf;
            *(s32*)(menu + 0x220) = 0;
            *(s16*)(menu + 0x254) = 0;
            *(s32*)(menu + 0x1e0) = 5;
            *(s32*)(menu + 0x1d8) = *(s32*)(menu + 0x1d4);
            *(s32*)(menu + 0x1d4) = 4;
        } else {
            *(s32*)(menu + 0x1b8) = slotModeShift = 0;
            gGameContext[0x7e] = 1;
            if (*(s32*)(menu + 0x1d0) == *(s32*)(menu + 0x1bc) + 1) {
                for (slot = 0; slot < 4; slot++) {
                    if (slot < *(s32*)(menu + 0x1bc) + 1) {
                        gGameContext[0x82] |= (u8)(1 << slot);
                        u8* controllerConfig = gGameContext;
                        controllerConfig[0x83] &= ~(u8)(3 << slotModeShift);
                        controllerConfig[0x83] |= (u8)(1 << slotModeShift);
                    } else {
                        gGameContext[0x82] &= ~(u8)(1 << slot);
                        gGameContext[0x83] &= ~(u8)(3 << slotModeShift);
                    }
                    slotModeShift += 2;
                }
                *(s32*)(menu + 0x1dc) = 0xf;
            }
            *(s32*)(menu + 0x220) = 0;
            *(s16*)(menu + 0x254) = 0;
            *(s32*)(menu + 0x1e0) = 5;
            *(s32*)(menu + 0x1d8) = *(s32*)(menu + 0x1d4);
            *(s32*)(menu + 0x1d4) = 4;
            if (*(s32*)(menu + 0x1bc) != gGameSharedState[SHARED_FLAG_OFFSET(0x23c)]) {
                *(s32*)(gGameSharedState + SHARED_STATE_OFFSET(0x130)) = 0;
                *(s32*)(gGameSharedState + SHARED_STATE_OFFSET(0x134)) = 0;
                *(s32*)(gGameSharedState + SHARED_STATE_OFFSET(0x138)) = 0;
                *(s32*)(gGameSharedState + SHARED_STATE_OFFSET(0x13c)) = 0;
                *(s32*)(gGameSharedState + SHARED_STATE_OFFSET(0x64)) = -1;
            }
        }
        if (*(s32*)(menu + 0x1bc) != gGameSharedState[SHARED_FLAG_OFFSET(0x23c)]) {
            fn_80403680(gGameSharedState);
        }
        gGameSharedState[SHARED_FLAG_OFFSET(0x23c)] = *(s32*)(menu + 0x1bc);
        PlayMenuSound(gSoundMgr, 0xb, -1);
    } else if (Pad_IsTriggered(gPadState, 0x200, 1) != 0) {
        *(s32*)(menu + 0x360) = 2;
        PlayMenuSound(gSoundMgr, 0xc, -1);
    } else if (Pad_IsRepeated(gPadState, 4, 1) != 0) {
        *(s32*)(menu + 0x1bc) += 1;
        if (*(s32*)(menu + 0x1bc) >= 4) {
            *(s32*)(menu + 0x1bc) = 0;
        }
        *(s16*)(menu + 0x254) = 1;
        *(s32*)(menu + 0x1e0) = 0x1e;
        PlayMenuSound(gSoundMgr, 0x26, -1);
    } else if (Pad_IsRepeated(gPadState, 8, 1) != 0) {
        *(s32*)(menu + 0x1bc) -= 1;
        if (*(s32*)(menu + 0x1bc) < 0) {
            *(s32*)(menu + 0x1bc) = 3;
        }
        *(s16*)(menu + 0x254) = 1;
        *(s32*)(menu + 0x1e0) = 0x1e;
        PlayMenuSound(gSoundMgr, 0x26, -1);
    }
    *(s32*)(menu + 0x1e0) += 1;
    if (*(s32*)(menu + 0x1e0) >= 0x3c) {
        *(s32*)(menu + 0x1e0) = 0;
    }
}

#pragma opt_propagation reset
#pragma opt_common_subs on
#pragma opt_lifetimes off
extern "C" void fn_803ECC64(u8* self) {
    u8* base = (u8*)lbl_80477970;
    f32 fade;
    f32 rate;
    f32 x;
    (*(s16*)(self + 0x254))++;
    s32 titleTime = *(s16*)(self + 0x254);
    if (titleTime > 0) {
        if (titleTime < 25) {
            rate = MenuSquare803E(25 - titleTime) / 625.0f;
            *(f32*)(self + 0xf8) = -150.0f * rate;
            fade = (f32)*(s16*)(self + 0x254) / 25.0f;
            if (fade < 0.0f) fade = 0.0f;
            else if (fade > 1.0f) fade = 1.0f;
            MenuFadeFilePanes803E(self, (u64*)(base + 0xb8), self + 0x26f, 17, fade);
        } else {
            *(f32*)(self + 0xf8) = 0.0f;
            MenuFadeFilePanes803E(self, (u64*)(base + 0xb8), self + 0x26f, 17, 1.0f);
        }
    }
    s32 tabTime = *(s16*)(self + 0x254);
    if (tabTime > 25) {
        if (tabTime < 45) {
            x = MenuSquare803E(20 - (tabTime - 25)) / 400.0f;
            *(f32*)(self + 0xfc) = -200.0f * x;
        } else {
            *(f32*)(self + 0xfc) = 0.0f;
        }
    }
    for (s32 k = 0; k < 4; k++) {
        s32 rowTime = *(s16*)(self + 0x254);
        if (rowTime > (int)k * 5) {
            if (rowTime < k * 5 + 10) {
                rate = MenuSquare803E(10 - (rowTime - k * 5)) / 100.0f;
                *(f32*)(self + 0x120 + k * 4) = -350.0f * rate;
                fade = (f32)(*(s16*)(self + 0x254) - k * 5) / 10.0f;
                if (fade < 0.0f) fade = 0.0f;
                else if (fade > 1.0f) fade = 1.0f;
                MenuFadeFilePanes803E(self, (u64*)(base + 0x140) + k * 6, self + 0x280 + k * 6, 6, fade);
            } else {
                *(f32*)(self + 0x120 + k * 4) = 0.0f;
                MenuFadeFilePanes803E(self, (u64*)(base + 0x140) + k * 6, self + 0x280 + k * 6, 6, 1.0f);
            }
        }
    }
    s32 time = *(s16*)(self + 0x254);
    if (time > 0) {
        if (time < 15) {
            rate = MenuSquare803E(15 - time) / 225.0f;
            *(f32*)(self + 0x138) = *(f32*)(self + 0x14c) = 400.0f * rate;
            fade = (f32)*(s16*)(self + 0x254) / 15.0f;
            if (fade < 0.0f) fade = 0.0f;
            else if (fade > 1.0f) fade = 1.0f;
            MenuFadeFilePanes803E(self, (u64*)(base + 0x200), self + 0x298, 29, fade);
            MenuFadeFilePanes803E(self, (u64*)(base + 0x2e8), self + 0x2b5, 22, fade);
        } else {
            *(f32*)(self + 0x138) = *(f32*)(self + 0x14c) = 0.0f;
            MenuFadeFilePanes803E(self, (u64*)(base + 0x200), self + 0x298, 29, 1.0f);
            MenuFadeFilePanes803E(self, (u64*)(base + 0x2e8), self + 0x2b5, 22, 1.0f);
        }
    }
    if (*(s16*)(self + 0x254) >= 75) {
        *(s16*)(self + 0x254) = 0;
        *(s32*)(self + 0x1d8) = *(s32*)(self + 0x1d4);
        *(s32*)(self + 0x1d4) = 3;
    }
    (*(J2DPane**)(self + 4))->search(0x506d616462623037ULL)->move(*(f32*)(self + 0xf0), *(f32*)(self + 0xf4) + *(f32*)(self + 0xf8));
    PaneState_MoveFromCenter(*(void**)(self + 0x78), 0.0f, *(f32*)(self + 0xfc));
    J2DPane* pane = (*(J2DPane**)(self + 4))->search(0x00506e6f70623034ULL);
    x = *(f32*)(self + 0x100) + *(f32*)(self + 0x120);
    pane->move(x, *(f32*)(self + 0x110));
    pane = (*(J2DPane**)(self + 4))->search(0x00506e6f70623038ULL);
    x = *(f32*)(self + 0x104) + *(f32*)(self + 0x124);
    pane->move(x, *(f32*)(self + 0x114));
    pane = (*(J2DPane**)(self + 4))->search(0x00506e6f70623132ULL);
    x = *(f32*)(self + 0x108) + *(f32*)(self + 0x128);
    pane->move(x, *(f32*)(self + 0x118));
    pane = (*(J2DPane**)(self + 4))->search(0x00506e6f70623136ULL);
    x = *(f32*)(self + 0x10c) + *(f32*)(self + 0x12c);
    pane->move(x, *(f32*)(self + 0x11c));
    pane = (*(J2DPane**)(self + 4))->search(0x004e646174613032ULL);
    x = *(f32*)(self + 0x130) + *(f32*)(self + 0x138);
    pane->move(x, *(f32*)(self + 0x134));
    pane = (*(J2DPane**)(self + 4))->search(0x004e646174613035ULL);
    x = *(f32*)(self + 0x13c) + *(f32*)(self + 0x14c);
    pane->move(x, *(f32*)(self + 0x140));
    pane = (*(J2DPane**)(self + 4))->search(0x004e646174613037ULL);
    x = *(f32*)(self + 0x144) + *(f32*)(self + 0x14c);
    pane->move(x, *(f32*)(self + 0x148));
    fade = (*(J2DPane**)(self + 4))->search(0x50736375726f3032ULL)->getBounds()->i.y;
    (*(J2DPane**)(self + 4))->search(0x50736375726f3032ULL)->move(*(f32*)(self + 0x19c), fade);
}
#pragma opt_lifetimes reset
extern "C" void fn_803ED5B4(u8* param_1) {
    if (param_1[0x26e] == 0) {
        *(s32*)(param_1 + 0x1dc) = 9;
        param_1[0x26e] = 1;
    }
    *(s32*)(param_1 + 0x1b8) = 1;
    PlayMenuSound(gSoundMgr, 0xb, -1);
}

// Toggle between options 1 and 2, returning to player entry if the group changes.
extern "C" void PlayerJoinMenu_UpdateTwoOptions(FsaPlayerJoinMenu* menu) {
    s32 playersMinusOne;
    if (menu->mMoveFrames[0] != 0) {
        menu->mMoveFrames[0] += 1;
        if (menu->mMoveFrames[0] > FSA_JOIN_MOVE_FRAMES) {
            menu->mMoveFrames[0] = 0;
        }
    }
    menu->mPlayerEntryFrames[0] += 1;
    if (menu->mPlayerEntryFrames[0] >= FSA_JOIN_ENTRY_FRAMES) {
        menu->mPlayerEntryFrames[0] = 0;
    }
    playersMinusOne = menu->mRequestedPlayersMinusOne;
    if (menu->mJoinedPlayers != playersMinusOne + 1 && playersMinusOne > 0) {
        menu->mJoinPromptPhase = 0xff;
        (((T803ED83C*)menu)->*sPlayerJoinMenuEntryHandlers[FSA_JOIN_MENU_STATE_WAIT_FOR_PLAYERS])();
    } else {
        u8* shared = gGameSharedState;
        if (Pad_IsTriggered(gPadState, PAD_BUTTON_A | PAD_BUTTON_START, shared[SHARED_FLAG_OFFSET(FSA_JOIN_PAD_INDEX_OFFSET)] + 1) != 0) {
            if (menu->mSelectedOption < FSA_JOIN_OPTION_COUNT) {
                menu->mNextState = FSA_JOIN_MENU_STATE_DONE;
                PlayerJoinMenu_BeginOptionsExit((u8*)menu);
            }
            PlayMenuSound(gSoundMgr, FSA_LINK_SOUND_CONFIRM, -1);
        } else if (Pad_IsTriggered(gPadState, PAD_BUTTON_B, shared[SHARED_FLAG_OFFSET(FSA_JOIN_PAD_INDEX_OFFSET)] + 1) != 0) {
            menu->mNextState = FSA_JOIN_MENU_STATE_COUNT_ENTERING;
            (((T803ED83C*)menu)->*sPlayerJoinMenuEntryHandlers[FSA_JOIN_MENU_STATE_OPTIONS_EXITING])();
            PlayMenuSound(gSoundMgr, FSA_LINK_SOUND_CANCEL, -1);
        } else if (Pad_IsRepeated(gPadState, PAD_BUTTON_DOWN, shared[SHARED_FLAG_OFFSET(FSA_JOIN_PAD_INDEX_OFFSET)] + 1) != 0) {
            if (menu->mSelectedOption == 1) {
                menu->mSelectedOption = 2;
            } else {
                menu->mSelectedOption = 1;
            }
            menu->mMoveFrames[0] = 1;
            menu->mBlinkFrames[0] = FSA_JOIN_BLINK_FRAMES / 2;
            PlayMenuSound(gSoundMgr, FSA_JOIN_SOUND_MOVE, -1);
        } else if (Pad_IsRepeated(gPadState, PAD_BUTTON_UP, shared[SHARED_FLAG_OFFSET(FSA_JOIN_PAD_INDEX_OFFSET)] + 1) != 0) {
            if (menu->mSelectedOption == 1) {
                menu->mSelectedOption = 2;
            } else {
                menu->mSelectedOption = 1;
            }
            menu->mMoveFrames[0] = 1;
            menu->mBlinkFrames[0] = FSA_JOIN_BLINK_FRAMES / 2;
            PlayMenuSound(gSoundMgr, FSA_JOIN_SOUND_MOVE, -1);
        }
    }
    menu->mBlinkFrames[0] += 1;
    if (menu->mBlinkFrames[0] >= FSA_JOIN_BLINK_FRAMES) {
        menu->mBlinkFrames[0] = 0;
    }
}

extern "C" void SoundSource_UpdatePositionAndTimers(void* p);
extern "C" s32 PlayerIndexToPadChannel(s32 i);
extern "C" u8 Pad_IsGbaActive(void* a, s32 b);
extern "C" u8 fn_8030A3B0(void* a, s32 b);
extern "C" void* gPadState;
extern "C" u8* gGameContext;
struct T803ED83C;
typedef void (T803ED83C::*PMF803ED83C)();
extern PMF803ED83C lbl_804B08BC[];
extern "C" void Graphics_SetOrthoPort(void* p);
extern "C" void* gGraphicsMgr;
extern "C" void* lbl_8053AED8;
extern "C" void* GetSharedArchiveResource(u32 tag, const char* name);
extern "C" void fn_80440D78(void* p, void* r);
extern "C" void fn_80440CE4(void* p, void* r);
class Pane803EDA2C {
public:
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1C(); virtual void v20();
    virtual void setAlpha(u8 a);
    virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34();
    virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44();
    virtual void v48(); virtual void v4C(); virtual void v50(); virtual void v54();
    virtual void v58(); virtual void v5C(); virtual void v60(); virtual void v64();
    virtual void v68(); virtual void v6C(); virtual void v70(); virtual void v74();
    virtual void v78(); virtual void v7C(); virtual void v80(); virtual void v84();
    virtual void v88(); virtual void v8C(); virtual void v90(); virtual void v94();
    virtual void v98(); virtual void v9C(); virtual void vA0(); virtual void vA4();
    virtual void vA8(); virtual void vAC(); virtual void vB0(); virtual void vB4();
    virtual void vB8(); virtual void vBC(); virtual void vC0(); virtual void vC4();
    virtual void vC8(); virtual void vCC(); virtual void vD0(); virtual void vD4();
    virtual void vD8(); virtual void vDC(); virtual void vE0(); virtual void vE4();
    virtual void vE8();
    virtual void vEC(s32 a, f32 x, f32 y, s32 b, s32 c, f32 w, f32 h);
};
extern PMF803ED83C lbl_804B0A24[];
extern PMF803ED83C sPlayerJoinMenuEntryHandlers[];
extern "C" const char lbl_80478920[];
extern "C" const char lbl_80478934[];
extern "C" void fn_803ED83C(u8* p) {
    s32 i;

    *(s32*)(p + 0x1d0) = 0;
    if (*(s32*)(p + 0x1bc) == 0) {
        if (fn_8030A3B0(gPadState, PlayerIndexToPadChannel(0))) {
            gGameContext[0x82] |= 0x10;
            *(s32*)(p + 0x1d0) += 1;
        } else {
            gGameContext[0x82] &= ~0x10;
        }
        gGameContext[0x82] &= ~0x20;
        gGameContext[0x82] &= ~0x40;
        gGameContext[0x82] &= ~0x80;
    } else {
        for (i = 0; i < 4; i++) {
            if (i <= *(s32*)(p + 0x1bc)) {
                if (Pad_IsGbaActive(gPadState, PlayerIndexToPadChannel(i))) {
                    gGameContext[0x82] |= (u8)(1 << (i + 4));
                    *(s32*)(p + 0x1d0) += 1;
                } else {
                    gGameContext[0x82] &= ~(u8)(1 << (i + 4));
                }
            } else {
                gGameContext[0x82] &= ~(u8)(1 << (i + 4));
            }
        }
    }
    if (p[0x26e] == 0 || *(s32*)(p + 0x1d4) == 6) {
        if (*(s32*)(p + 0x1d4) != 0xf) {
            (((T803ED83C*)p)->*lbl_804B08BC[*(s32*)(p + 0x1d4)])();
        } else {
            (((T803ED83C*)p)->*lbl_804B08BC[*(s32*)(p + 0x1d8)])();
        }
        for (i = 0; i < 4; i++, p += 4) {
            SoundSource_UpdatePositionAndTimers(*(void**)(p + 0x7c));
        }
    }
}

extern "C" void fn_803EDA2C(u8* p) {
    Graphics_SetOrthoPort(gGraphicsMgr);
    (*(J2DScreen**)(p + 0x14))->draw(0.0f, 0.0f, *(const J2DGrafContext**)((u8*)gGraphicsMgr + 0x10));
    if (*(s32*)(p + 0x1d4) != 0xf) {
        (((T803ED83C*)p)->*lbl_804B0A24[*(s32*)(p + 0x1d4)])();
    } else {
        (((T803ED83C*)p)->*lbl_804B0A24[*(s32*)(p + 0x1d8)])();
    }
    if (p[0x26e] != 0) {
        switch (p[0x26e]) {
        case 1:
            if (p[0x26d] >= 0xf5) {
                if (*(s32*)(p + 0x1dc) == 9) {
                    fn_80440D78(lbl_8053AED8, GetSharedArchiveResource(0x54494d47, lbl_80478920));
                    fn_80440CE4(lbl_8053AED8, GetSharedArchiveResource(0x54494d47, lbl_80478934));
                }
                p[0x26d] = 0xff;
                p[0x26e] = 2;
                (((T803ED83C*)p)->*sPlayerJoinMenuEntryHandlers[*(s32*)(p + 0x1dc)])();
            } else {
                p[0x26d] += 10;
            }
            break;
        case 2:
            if (p[0x26d] <= 10) {
                p[0x26d] = 0;
                p[0x26e] = 0;
            } else {
                p[0x26d] -= 10;
            }
            break;
        }
        Graphics_SetOrthoPort(gGraphicsMgr);
        (*(Pane803EDA2C**)(p + 0x60))->setAlpha(p[0x26d]);
        (*(Pane803EDA2C**)(p + 0x60))->vEC(0, 0.0f, 0.0f, 0, 0, 800.0f, 640.0f);
    }
}

extern "C" void MsgWindow_ResetOffscreen(void* p);
extern "C" u8 fn_8030A388(void* a, s32 b);
extern "C" void fn_803E3564(u8* p);
extern "C" void fn_803EDBF0(u8* self, u8 entry) {
    // Opens the player join menu, either on its options or on the player count screen. For the latter it presets the
    // count from the connected controllers and puts every pane off screen, ready to slide in.
    FsaPlayerJoinMenu* menu = (FsaPlayerJoinMenu*)self;
    s32 player;

    MsgWindow_ResetOffscreen(gMsgWindow); // hides the menu cursor
    switch (entry) {
    case FSA_JOIN_MENU_ENTRY_OPTIONS:
        menu->mState = FSA_JOIN_MENU_STATE_OPTIONS;
        fn_803E3564(self);
        break;
    case FSA_JOIN_MENU_ENTRY_OPTIONS_ENTERING:
        menu->mState = FSA_JOIN_MENU_STATE_OPTIONS_ENTERING;
        fn_803E3564(self);
        break;
    default:
        if (fn_8030A388(gPadState, PlayerIndexToPadChannel(0)) != 0) {
            menu->mRequestedPlayersMinusOne = 0;
        } else {
            // Count the Game Boy Advances connected in a row from the first port.
            if (Pad_IsGbaActive(gPadState, PlayerIndexToPadChannel(0)) != 0) {
                menu->mRequestedPlayersMinusOne = 0;
                player = 1;
                do {
                    if (Pad_IsGbaActive(gPadState, PlayerIndexToPadChannel(player)) == 0) {
                        break;
                    }
                    player++;
                    menu->mRequestedPlayersMinusOne += 1;
                } while (player < 4);
            }
        }
        menu->mState = FSA_JOIN_MENU_STATE_COUNT_ENTERING;
        menu->mCountTitleOffsetY = lbl_805436A8;
        menu->mCountScreen->search('Pmadbb07')->move(menu->mCountTitleX, menu->mCountTitleY + menu->mCountTitleOffsetY);
        menu->mCountHeaderOffsetY = lbl_8054368C;
        PaneState_MoveFromCenter(menu->mHeaderPane, lbl_80543664, menu->mCountHeaderOffsetY);
        menu->mCountOffsetX[0] = lbl_805436AC;
        menu->mCountScreen->search('Pnopb04')->move(menu->mCountX[0] + menu->mCountOffsetX[0], menu->mCountY[0]);
        menu->mCountOffsetX[1] = lbl_805436AC;
        menu->mCountScreen->search('Pnopb08')->move(menu->mCountX[1] + menu->mCountOffsetX[1], menu->mCountY[1]);
        menu->mCountOffsetX[2] = lbl_805436AC;
        menu->mCountScreen->search('Pnopb12')->move(menu->mCountX[2] + menu->mCountOffsetX[2], menu->mCountY[2]);
        menu->mCountOffsetX[3] = lbl_805436AC;
        menu->mCountScreen->search('Pnopb16')->move(menu->mCountX[3] + menu->mCountOffsetX[3], menu->mCountY[3]);
        menu->mCountData2OffsetX = lbl_805436B0;
        menu->mCountScreen->search('Ndata02')->move(menu->mCountData2X + menu->mCountData2OffsetX, menu->mCountData2Y);
        menu->mCountData57OffsetX = lbl_805436B0;
        menu->mCountScreen->search('Ndata05')->move(menu->mCountData5X + menu->mCountData57OffsetX, menu->mCountData5Y);
        menu->mCountScreen->search('Ndata07')->move(menu->mCountData7X + menu->mCountData57OffsetX, menu->mCountData7Y);
        menu->mPlayerEntryFrames[0] = 0;
        menu->mBlinkFrames[0] = 0;
        menu->mMoveFrames[0] = 0;
        menu->mPreviousState = menu->mState;
        menu->mState = FSA_JOIN_MENU_STATE_COUNT_ENTERING;
        break;
    }
    menu->mResult = FSA_JOIN_MENU_RESULT_NONE;
}

// Destroys the TV menu: deletes its J2D screens (main screens, the per-player screens and their
// animations, the extra panes) and the four per-player menu actions, then frees itself if asked.
extern "C" void* __dt__13Menu_803EE254Fv(u8* self, s16 shouldDelete) {
    int player;
    u8* slot;

    if (self != 0) {
        *(void**)self = __vt__13Menu_803EE254;
        if (*(void**)(self + 0x4) != 0) {
            ((T803EDF94Obj*)*(void**)(self + 0x4))->v08(1);
        }
        *(void**)(self + 0x4) = 0;
        if (*(void**)(self + 0x8) != 0) {
            ((T803EDF94Obj*)*(void**)(self + 0x8))->v08(1);
        }
        *(void**)(self + 0x8) = 0;
        if (*(void**)(self + 0xc) != 0) {
            ((T803EDF94Obj*)*(void**)(self + 0xc))->v08(1);
        }
        *(void**)(self + 0xc) = 0;
        if (*(void**)(self + 0x10) != 0) {
            ((T803EDF94Obj*)*(void**)(self + 0x10))->v08(1);
        }
        *(void**)(self + 0x10) = 0;
        if (*(void**)(self + 0x14) != 0) {
            ((T803EDF94Obj*)*(void**)(self + 0x14))->v08(1);
        }
        *(void**)(self + 0x14) = 0;

        // Per-player screens and their animations.
        slot = self;
        for (player = 0; player < 4; player++, slot += 4) {
            if (*(void**)(slot + 0x18) != 0) {
                ((T803EDF94Obj*)*(void**)(slot + 0x18))->v08(1);
            }
            *(void**)(slot + 0x18) = 0;
            if (*(void**)(slot + 0x38) != 0) {
                ((T803EDF94Obj*)*(void**)(slot + 0x38))->v08(1);
            }
            *(void**)(slot + 0x38) = 0;
            if (*(void**)(slot + 0x28) != 0) {
                ((T803EDF94Obj*)*(void**)(slot + 0x28))->v08(1);
            }
            *(void**)(slot + 0x28) = 0;
            if (*(void**)(slot + 0x48) != 0) {
                ((T803EDF94Obj*)*(void**)(slot + 0x48))->v08(1);
            }
            *(void**)(slot + 0x48) = 0;
        }

        if (*(void**)(self + 0x64) != 0) {
            ((T803EDF94Obj*)*(void**)(self + 0x64))->v08(1);
        }
        *(void**)(self + 0x64) = 0;

        slot = self;
        for (int i = 0; i < 4; i++, slot += 4) {
            if (*(void**)(slot + 0x68) != 0) {
                ((T803EDF94Obj*)*(void**)(slot + 0x68))->v08(1);
            }
            *(void**)(slot + 0x68) = 0;
        }

        if (*(void**)(self + 0x5c) != 0) {
            ((T803EDF94Obj*)*(void**)(self + 0x5c))->v08(1);
        }
        *(void**)(self + 0x5c) = 0;
        if (*(void**)(self + 0x60) != 0) {
            ((T803EDF94Obj*)*(void**)(self + 0x60))->v08(1);
        }
        *(void**)(self + 0x60) = 0;

        // Per-player menu actions.
        slot = self;
        for (int i = 0; i < 4; i++, slot += 4) {
            if (*(void**)(slot + 0x7c) != 0) {
                ((T803EDF94Late*)*(void**)(slot + 0x7c))->v30(1);
            }
            *(void**)(slot + 0x7c) = 0;
        }

        if (shouldDelete > 0) {
            delete self;
        }
    }
    return self;
}

extern "C" u8* gMsgMgr;
static inline JUTFont* MenuFont803E() { return *(JUTFont**)(gMsgMgr + MSG_MGR_FONT); }
#define MENU_PANE_803EE(off, tag) ((*(J2DPane**)(self + (off)))->search(tag))
#define MENU_BOUNDS_803EE(off, tag) getBounds__7J2DPaneFv(MENU_PANE_803EE(off, tag))
extern "C" void* load__20J2DAnmLoaderDataBaseFPCv(const void* data);
extern "C" u8* gMsgMgr;
extern "C" u8 lbl_804AF86C[];
extern "C" void PaneState_Init(void* self, void* pane);
extern "C" void fn_804372C4(void* self);
// Sets the panes of one part to their saved alphas (at offset) times factor.
static inline void MenuFadePart803E(u8* p, s32 screen, const u64*& names, s32 offset, s32 n, const f32 factor) {
    for (int i = 0; i < n; i++, names++) {
        J2DPane* pane = (*(J2DPane**)(p + screen))->search(*names);
        ((Pane803E4650*)pane)->setAlpha(MenuFadeAlpha803E(p[offset + i], factor));
    }
}
#pragma push
#pragma opt_loop_invariants off
extern "C" void* __ct__13Menu_803EE254Fv(u8* self) {
    struct FadeRow {
        // The same as MenuFadePart803E for one row of a part. The unused read of the saved
        // alpha keeps its address computed before the pane's tag, as the original does.
        static inline void applyAt(u8* p, s32 screen, const u64* names, const u8* row, s32 offset, s32 n, f32 factor) {
            for (s32 j = 0; j < n; j++) {
                const u8* alpha = row + j;
                J2DPane* pane = (*(J2DPane**)(p + screen))->search(names[j]);
                u8 saved = alpha[offset];
                ((Pane803E4650*)pane)->setAlpha(MenuFadeAlpha803E(alpha[offset], factor));
            }
        }
    };
    struct MenuAction803EE {
        u8 data[0x70];
        MenuAction803EE() { fn_804372C4(this); }
    };
    u8* base = (u8*)lbl_80477970;
    *(void**)self = __vt__13Menu_803EE254;
    *(s32*)(self + 0x1b4) = 0;
    *(s32*)(self + 0x1bc) = *(u8*)(gGameSharedState + SHARED_FLAG_OFFSET(0x23c));
    if (*(s32*)(self + 0x1bc) == 0) {
        *(s32*)(self + 0x1b8) = 1;
    } else {
        *(s32*)(self + 0x1b8) = 0;
    }
    *(s32*)(self + 0x1d0) = 0;
    *(u8*)(self + 0x264) = 0;
    *(u8*)(self + 0x26b) = 0;
    *(u8*)(self + 0x26c) = 0;
    *(s32*)(self + 0x1d8) = 2;
    *(s32*)(self + 0x1d4) = 2;
    *(s32*)(self + 0x1dc) = 0;
    for (int i = 0; i < 4; i++) {
        *(s32*)(self + 0x1e0 + i * 4) = 0;
        *(s32*)(self + 0x1f0 + i * 4) = fn_80403414(i);
        *(s32*)(self + 0x200 + i * 4) = fn_804033D4(i);
        *(s32*)(self + 0x210 + i * 4) = fn_8040336C(i);
        *(s32*)(self + 0x220 + i * 4) = 0;
        *(s32*)(self + 0x1c0 + i * 4) = 0;
        *(s16*)(self + 0x254 + i * 2) = 0;
    }
    *(s16*)(self + 0x25e) = 0;
    *(s16*)(self + 0x25c) = 0;
    *(u8*)(self + 0x26e) = 0;
    *(u8*)(self + 0x26d) = 0;
    *(s16*)(self + 0x260) = 0;
    *(s32*)(self + 0x360) = 4;

    *(J2DScreen**)(self + 4) = new J2DScreen;
    (*(J2DScreen**)(self + 4))->setPriority((char*)base + 0x1028, 0x1100000, *(JKRArchive**)(gGameSharedState + SHARED_STATE_OFFSET(0x28)));
    *(J2DScreen**)(self + 8) = new J2DScreen;
    (*(J2DScreen**)(self + 8))->setPriority((char*)base + 0x103c, 0x1100000, *(JKRArchive**)(gGameSharedState + SHARED_STATE_OFFSET(0x28)));
    *(J2DScreen**)(self + 0xc) = new J2DScreen;
    (*(J2DScreen**)(self + 0xc))->setPriority((char*)base + 0x104c, 0x1100000, *(JKRArchive**)(gGameSharedState + SHARED_STATE_OFFSET(0x28)));
    *(J2DScreen**)(self + 0x10) = new J2DScreen;
    (*(J2DScreen**)(self + 0x10))->setPriority((char*)base + 0x1060, 0x1100000, *(JKRArchive**)(gGameSharedState + SHARED_STATE_OFFSET(0x28)));
    *(J2DScreen**)(self + 0x14) = new J2DScreen;
    (*(J2DScreen**)(self + 0x14))->setPriority((char*)base + 0x1070, 0x1100000, *(JKRArchive**)(gGameSharedState + SHARED_STATE_OFFSET(0x28)));
    for (int i = 0; i < 4; i++) {
        *(J2DScreen**)(self + 0x18 + i * 4) = new J2DScreen;
        (*(J2DScreen**)(self + 0x18 + i * 4))->setPriority((char*)base + 0x1080, 0x1100000, *(JKRArchive**)(gGameSharedState + SHARED_STATE_OFFSET(0x28)));
        *(J2DScreen**)(self + 0x28 + i * 4) = new J2DScreen;
        (*(J2DScreen**)(self + 0x28 + i * 4))->setPriority((char*)base + 0x1098, 0x1100000, *(JKRArchive**)(gGameSharedState + SHARED_STATE_OFFSET(0x28)));
    }

    OSInitFastCast();

    void* resource = fn_804031C4('SCRN', base + 0x10b0);
    void* dataAnm = fn_804031C4('SCRN', base + 0x10c8);
    const u64* playerNames = (u64*)(base + 0x960);
    for (int i = 0; i < 4; i++) {
        *(void**)(self + 0x38 + i * 4) = load__20J2DAnmLoaderDataBaseFPCv(resource);
        *(void**)(self + 0x48 + i * 4) = load__20J2DAnmLoaderDataBaseFPCv(dataAnm);
        (*(J2DPane**)(self + 0x18 + i * 4))->search(0x4e554c4c5f303031ULL)->setAnimation(*(J2DAnmTransform**)(self + 0x38 + i * 4));
        (*(J2DPane**)(self + 0x28 + i * 4))->search(0x4e64617461793030ULL)->setAnimation(*(J2DAnmTransform**)(self + 0x48 + i * 4));
        MENU_PANE_803EE(8, playerNames[i])->hide();
        *(s32*)(self + 0x230 + i * 4) = 0;
        *(s32*)(self + 0x240 + i * 4) = 0;
    }
    *(s16*)(self + 0x250) = -1;
    *(s16*)(self + 0x252) = -1;

    Tu803E1668Obj* obj = (Tu803E1668Obj*)self;
    const u64* panelNames = (u64*)(base + 0xb8);
    for (int i = 0; i < 17; i++) {
        obj->panelAlpha[i] = *((u8*)MENU_PANE_803EE(4, panelNames[i]) + 0xb2);
    }
    const u64 (*rowNames)[6] = (const u64 (*)[6])(base + 0x140);
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 6; j++) {
            obj->rowAlpha[i][j] = *((u8*)MENU_PANE_803EE(4, rowNames[i][j]) + 0xb2);
        }
    }
    const u64* itemNames = (u64*)(base + 0x200);
    for (int i = 0; i < 29; i++) {
        obj->itemAlpha[i] = *((u8*)MENU_PANE_803EE(4, itemNames[i]) + 0xb2);
    }
    const u64* miscNames = (u64*)(base + 0x2e8);
    for (int i = 0; i < 22; i++) {
        obj->miscAlpha[i] = *((u8*)MENU_PANE_803EE(4, miscNames[i]) + 0xb2);
    }
    MenuFadePart803E(self, 4, panelNames, 0x26f, 17, lbl_80543664);
    for (int i = 0; i < 4; i++, rowNames++) {
        FadeRow::applyAt(self, 4, *rowNames, self + i * 6, 0x280, 6, lbl_80543664);
    }
    MenuFadePart803E(self, 4, itemNames, 0x298, 29, lbl_80543664);
    MenuFadePart803E(self, 4, miscNames, 0x2b5, 22, lbl_80543664);

    *(u8*)(self + 0x268) = 0x9c;
    *(f32*)(self + 0x19c) = MENU_BOUNDS_803EE(4, 0x50736375726f3032ULL)[0];
    *(f32*)(self + 0x1a0) = MENU_BOUNDS_803EE(4, 0x50736375726f3032ULL)[1];
    *(f32*)(self + 0xf0) = MENU_BOUNDS_803EE(4, 0x506d616462623037ULL)[0];
    *(f32*)(self + 0xf4) = MENU_BOUNDS_803EE(4, 0x506d616462623037ULL)[1];
    *(f32*)(self + 0xf8) = lbl_80543664;
    *(f32*)(self + 0xfc) = lbl_80543664;
    *(f32*)(self + 0x100) = MENU_BOUNDS_803EE(4, 0x00506e6f70623034ULL)[0];
    *(f32*)(self + 0x110) = MENU_BOUNDS_803EE(4, 0x00506e6f70623034ULL)[1];
    *(f32*)(self + 0x120) = lbl_80543664;
    *(f32*)(self + 0x104) = MENU_BOUNDS_803EE(4, 0x00506e6f70623038ULL)[0];
    *(f32*)(self + 0x114) = MENU_BOUNDS_803EE(4, 0x00506e6f70623038ULL)[1];
    *(f32*)(self + 0x124) = lbl_80543664;
    *(f32*)(self + 0x108) = MENU_BOUNDS_803EE(4, 0x00506e6f70623132ULL)[0];
    *(f32*)(self + 0x118) = MENU_BOUNDS_803EE(4, 0x00506e6f70623132ULL)[1];
    *(f32*)(self + 0x128) = lbl_80543664;
    *(f32*)(self + 0x10c) = MENU_BOUNDS_803EE(4, 0x00506e6f70623136ULL)[0];
    *(f32*)(self + 0x11c) = MENU_BOUNDS_803EE(4, 0x00506e6f70623136ULL)[1];
    *(f32*)(self + 0x12c) = lbl_80543664;
    *(f32*)(self + 0x130) = MENU_BOUNDS_803EE(4, 0x004e646174613032ULL)[0];
    *(f32*)(self + 0x134) = MENU_BOUNDS_803EE(4, 0x004e646174613032ULL)[1];
    *(f32*)(self + 0x138) = lbl_80543664;
    *(f32*)(self + 0x13c) = MENU_BOUNDS_803EE(4, 0x004e646174613035ULL)[0];
    *(f32*)(self + 0x140) = MENU_BOUNDS_803EE(4, 0x004e646174613035ULL)[1];
    *(f32*)(self + 0x144) = MENU_BOUNDS_803EE(4, 0x004e646174613037ULL)[0];
    *(f32*)(self + 0x148) = MENU_BOUNDS_803EE(4, 0x004e646174613037ULL)[1];
    *(f32*)(self + 0x14c) = lbl_80543664;

    const u64* slotNames = (u64*)(base + 0x820);
    const u64 (*slotParts)[4] = (const u64 (*)[4])(base + 0x8e0);
    for (int i = 0; i < 4; i++) {
        MENU_PANE_803EE(8, slotNames[i])->hide();
        for (int j = 0; j < 2; j++) {
            MENU_PANE_803EE(8, slotParts[i][j])->hide();
        }
    }
    const u64* frameNames = (u64*)(base + 0x398);
    for (int i = 0; i < 11; i++) {
        obj->frameAlpha[i] = *((u8*)MENU_PANE_803EE(8, frameNames[i]) + 0xb2);
    }
    const u64* headNames = (u64*)(base + 0x3f0);
    for (int i = 0; i < 6; i++) {
        obj->headAlpha[i] = *((u8*)MENU_PANE_803EE(8, headNames[i]) + 0xb2);
    }
    const u64* bodyNames = (u64*)(base + 0x420);
    for (int i = 0; i < 34; i++) {
        obj->bodyAlpha[i] = *((u8*)MENU_PANE_803EE(8, bodyNames[i]) + 0xb2);
    }
    const u64 (*playerRows)[9] = (const u64 (*)[9])(base + 0x530);
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 9; j++) {
            obj->playerAlpha[i][j] = *((u8*)MENU_PANE_803EE(8, playerRows[i][j]) + 0xb2);
        }
    }
    self[0x265] = *((u8*)MENU_PANE_803EE(8, ((const u64 (*)[4])(base + 0x840))[0][0]) + 0xb2);
    self[0x266] = *((u8*)MENU_PANE_803EE(8, ((const u64 (*)[4])(base + 0x840))[1][0]) + 0xb2);
    self[0x267] = *((u8*)MENU_PANE_803EE(8, ((const u64 (*)[4])(base + 0x840))[2][0]) + 0xb2);
    MenuFadePart803E(self, 8, frameNames, 0x2cb, 11, lbl_80543664);
    MenuFadePart803E(self, 8, headNames, 0x2d6, 6, lbl_80543664);
    MenuFadePart803E(self, 8, bodyNames, 0x2dc, 34, lbl_80543664);
    for (int i = 0; i < 4; i++, playerRows++) {
        FadeRow::applyAt(self, 8, *playerRows, self + i * 9, 0x2fe, 9, lbl_80543664);
    }
    ((J2DTextBox*)MENU_PANE_803EE(8, 0x5474656e3032ULL))->setFont(MenuFont803E());
    ((J2DTextBox*)MENU_PANE_803EE(8, 0x5474656e3031ULL))->setFont(MenuFont803E());
    ((J2DTextBox*)MENU_PANE_803EE(8, 0x54746b673032ULL))->setFont(MenuFont803E());
    ((J2DTextBox*)MENU_PANE_803EE(8, 0x54746b673031ULL))->setFont(MenuFont803E());
    FORMAT_PANE_MESSAGE(MENU_PANE_803EE(8, 0x5474656e3032ULL), 0xa6);
    FORMAT_PANE_MESSAGE(MENU_PANE_803EE(8, 0x5474656e3031ULL), 0xa6);
    *(f32*)(self + 0x98) = MENU_BOUNDS_803EE(8, 0x004e646174613033ULL)[0];
    *(f32*)(self + 0x9c) = MENU_BOUNDS_803EE(8, 0x004e646174613033ULL)[1];
    *(f32*)(self + 0xa0) = lbl_80543664;
    *(f32*)(self + 0xa4) = MENU_BOUNDS_803EE(8, 0x004e646174613035ULL)[0];
    *(f32*)(self + 0xa8) = MENU_BOUNDS_803EE(8, 0x004e646174613035ULL)[1];
    *(f32*)(self + 0xac) = lbl_80543664;
    *(f32*)(self + 0xb0) = MENU_BOUNDS_803EE(8, 0x004e646174613036ULL)[0];
    *(f32*)(self + 0xb4) = MENU_BOUNDS_803EE(8, 0x004e646174613036ULL)[1];
    *(f32*)(self + 0xb8) = lbl_80543664;
    *(f32*)(self + 0xbc) = lbl_80543664;
    *(f32*)(self + 0xc0) = MENU_BOUNDS_803EE(8, 0x50706c6c626b3032ULL)[0];
    *(f32*)(self + 0xd0) = MENU_BOUNDS_803EE(8, 0x50706c6c626b3032ULL)[1];
    *(f32*)(self + 0xe0) = lbl_80543664;
    *(f32*)(self + 0xc4) = MENU_BOUNDS_803EE(8, 0x50706c6c626b3132ULL)[0];
    *(f32*)(self + 0xd4) = MENU_BOUNDS_803EE(8, 0x50706c6c626b3132ULL)[1];
    *(f32*)(self + 0xe4) = lbl_80543664;
    *(f32*)(self + 0xc8) = MENU_BOUNDS_803EE(8, 0x50706c6c626b3232ULL)[0];
    *(f32*)(self + 0xd8) = MENU_BOUNDS_803EE(8, 0x50706c6c626b3232ULL)[1];
    *(f32*)(self + 0xe8) = lbl_80543664;
    *(f32*)(self + 0xcc) = MENU_BOUNDS_803EE(8, 0x50706c6c626b3332ULL)[0];
    *(f32*)(self + 0xdc) = MENU_BOUNDS_803EE(8, 0x50706c6c626b3332ULL)[1];
    *(f32*)(self + 0xec) = lbl_80543664;

    const u64* ruleNames = (u64*)(base + 0x650);
    for (int i = 0; i < 17; i++) {
        obj->ruleAlpha[i] = *((u8*)MENU_PANE_803EE(0xc, ruleNames[i]) + 0xb2);
    }
    const u64 (*ruleRows)[5] = (const u64 (*)[5])(base + 0x6d8);
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 5; j++) {
            obj->ruleRowAlpha[i][j] = *((u8*)MENU_PANE_803EE(0xc, ruleRows[i][j]) + 0xb2);
        }
    }
    const u64* ruleParts = (u64*)(base + 0x750);
    for (int i = 0; i < 26; i++) {
        obj->rulePartAlpha[i] = *((u8*)MENU_PANE_803EE(0xc, ruleParts[i]) + 0xb2);
    }
    MenuFadePart803E(self, 0xc, ruleNames, 0x322, 17, lbl_80543664);
    for (int i = 0; i < 3; i++, ruleRows++) {
        FadeRow::applyAt(self, 0xc, *ruleRows, self + i * 5, 0x333, 5, lbl_80543664);
    }
    MenuFadePart803E(self, 0xc, ruleParts, 0x342, 26, lbl_80543664);
    *(f32*)(self + 0x15c) = MENU_BOUNDS_803EE(0xc, 0x506d616462623037ULL)[0];
    *(f32*)(self + 0x160) = MENU_BOUNDS_803EE(0xc, 0x506d616462623037ULL)[1];
    *(f32*)(self + 0x164) = lbl_80543664;
    *(f32*)(self + 0xbc) = lbl_80543664;
    *(f32*)(self + 0x16c) = MENU_BOUNDS_803EE(0xc, 0x0050737461623034ULL)[0];
    *(f32*)(self + 0x178) = MENU_BOUNDS_803EE(0xc, 0x0050737461623034ULL)[1];
    *(f32*)(self + 0x184) = lbl_80543664;
    *(f32*)(self + 0x170) = MENU_BOUNDS_803EE(0xc, 0x005068616e623034ULL)[0];
    *(f32*)(self + 0x17c) = MENU_BOUNDS_803EE(0xc, 0x005068616e623034ULL)[1];
    *(f32*)(self + 0x188) = lbl_80543664;
    *(f32*)(self + 0x174) = MENU_BOUNDS_803EE(0xc, 0x507275623034ULL)[0];
    *(f32*)(self + 0x180) = MENU_BOUNDS_803EE(0xc, 0x507275623034ULL)[1];
    *(f32*)(self + 0x18c) = lbl_80543664;
    *(f32*)(self + 0x190) = MENU_BOUNDS_803EE(0xc, 0x506c69626b6b3033ULL)[0];
    *(f32*)(self + 0x194) = MENU_BOUNDS_803EE(0xc, 0x506c69626b6b3033ULL)[1];
    *(f32*)(self + 0x198) = lbl_80543664;
    *(u8*)(self + 0x269) = 0x9c;
    *(f32*)(self + 0x1a4) = MENU_BOUNDS_803EE(0xc, 0x50736375726f3032ULL)[0];
    *(f32*)(self + 0x1a8) = MENU_BOUNDS_803EE(0xc, 0x50736375726f3032ULL)[1];
    *(f32*)(self + 0x150) = MENU_BOUNDS_803EE(0xc, 0x0050737461623034ULL)[1];
    *(f32*)(self + 0x154) = MENU_BOUNDS_803EE(0xc, 0x005068616e623034ULL)[1];
    *(f32*)(self + 0x158) = MENU_BOUNDS_803EE(0xc, 0x507275623034ULL)[1];
    ((J2DTextBox*)MENU_PANE_803EE(0xc, 0x005472756c653031ULL))->setFont(MenuFont803E());
    ((J2DTextBox*)MENU_PANE_803EE(0xc, 0x5468616e3031ULL))->setFont(MenuFont803E());
    ((J2DTextBox*)MENU_PANE_803EE(0xc, 0x547374613031ULL))->setFont(MenuFont803E());
    MENU_PANE_803EE(0xc, 0x005031706c693031ULL)->hide();
    MENU_PANE_803EE(0xc, 0x005032706c693031ULL)->hide();
    MENU_PANE_803EE(0xc, 0x005032706c693032ULL)->hide();
    MENU_PANE_803EE(0xc, 0x005033706c693031ULL)->hide();
    MENU_PANE_803EE(0xc, 0x005033706c693032ULL)->hide();
    MENU_PANE_803EE(0xc, 0x005033706c693033ULL)->hide();
    MENU_PANE_803EE(0xc, 0x005034706c693031ULL)->hide();
    MENU_PANE_803EE(0xc, 0x005034706c693032ULL)->hide();
    MENU_PANE_803EE(0xc, 0x005034706c693033ULL)->hide();
    MENU_PANE_803EE(0xc, 0x005034706c693034ULL)->hide();

    MENU_PANE_803EE(0x10, 0x4e64617461623031ULL)->hide();
    ((J2DTextBox*)MENU_PANE_803EE(0x10, 0x547374723031ULL))->setFont(MenuFont803E());
    ((J2DTextBox*)MENU_PANE_803EE(0x10, 0x547374723032ULL))->setFont(MenuFont803E());
    ((J2DTextBox*)MENU_PANE_803EE(0x10, 0x547374723033ULL))->setFont(MenuFont803E());
    ((J2DTextBox*)MENU_PANE_803EE(0x10, 0x547374723034ULL))->setFont(MenuFont803E());
    FORMAT_PANE_MESSAGE(MENU_PANE_803EE(0x10, 0x547374723031ULL), 0xf5);
    FORMAT_PANE_MESSAGE(MENU_PANE_803EE(0x10, 0x547374723032ULL), 0xf5);
    FORMAT_PANE_MESSAGE(MENU_PANE_803EE(0x10, 0x547374723033ULL), 0xf5);
    FORMAT_PANE_MESSAGE(MENU_PANE_803EE(0x10, 0x547374723034ULL), 0xf5);
    *(u8*)(self + 0x26a) = 0x9c;
    *(f32*)(self + 0x1ac) = MENU_BOUNDS_803EE(0x10, 0x5061636375723032ULL)[0];
    *(f32*)(self + 0x1b0) = MENU_BOUNDS_803EE(0x10, 0x5061636375723032ULL)[1];

    void* mover;
    mover = operator new(0x2c);
    if (mover != 0) {
        *(void**)mover = lbl_804AF86C;
    }
    *(void**)(self + 0x64) = mover;
    PaneState_Init(*(void**)(self + 0x64), MENU_PANE_803EE(0x10, 0x5074686162623037ULL));
    mover = operator new(0x2c);
    if (mover != 0) {
        *(void**)mover = lbl_804AF86C;
    }
    *(void**)(self + 0x68) = mover;
    PaneState_Init(*(void**)(self + 0x68), MENU_PANE_803EE(0x10, 0x0050737472623134ULL));
    mover = operator new(0x2c);
    if (mover != 0) {
        *(void**)mover = lbl_804AF86C;
    }
    *(void**)(self + 0x6c) = mover;
    PaneState_Init(*(void**)(self + 0x6c), MENU_PANE_803EE(0x10, 0x0050737472623234ULL));
    mover = operator new(0x2c);
    if (mover != 0) {
        *(void**)mover = lbl_804AF86C;
    }
    *(void**)(self + 0x70) = mover;
    PaneState_Init(*(void**)(self + 0x70), MENU_PANE_803EE(0x10, 0x0050737472623334ULL));
    mover = operator new(0x2c);
    if (mover != 0) {
        *(void**)mover = lbl_804AF86C;
    }
    *(void**)(self + 0x74) = mover;
    PaneState_Init(*(void**)(self + 0x74), MENU_PANE_803EE(0x10, 0x0050737472623434ULL));

    *(void**)(self + 0x78) = *(void**)((u8*)lbl_8053AED8 + 8);
    void* image = GetSharedArchiveResource('TIMG', (char*)base + 0xfb0);
    fn_80440D78(lbl_8053AED8, image);
    fn_80440CE4(lbl_8053AED8, GetSharedArchiveResource('TIMG', (char*)base + 0xfc4));

    *(MenuAction803EE**)(self + 0x5c) = new MenuAction803EE;
    resource = GetSharedArchiveResource('TIMG', (char*)base + 0x10e0);
    *(J2DPicture**)(self + 0x60) = new J2DPicture((ResTIMG*)resource);
    (*(J2DPicture**)(self + 0x60))->setBlackWhite(JUtility::TColor(0x000000ff), JUtility::TColor(0x00000000));
    for (int i = 0; i < 4; i++) {
        *(PlayerSound**)(self + 0x7c + i * 4) = new PlayerSound((s8)i, 0, 0, 8);
    }
    return self;
}
#pragma pop
#pragma opt_propagation reset
#pragma opt_lifetimes reset

extern "C" u32 lbl_804B06A0[];
struct T803ED83C {
    void fn_803E4610();
    void fn_803E45FC();
    void PlayerJoinMenu_BeginCountEntry();
    void fn_803E4330();
    void fn_803E4308();
    void PlayerJoinMenu_BeginWaitForPlayers();
    void fn_803E3C94();
    void fn_803E3C80();
    void fn_803E3C00();
    void fn_803E3564();
    void fn_803E3548();
    void PlayerJoinMenu_BeginOptionsExit();
    void fn_803E2A20();
    void fn_803E2A0C();
    void fn_803E29C8();
    void PlayerJoinMenu_UpdateTwoOptions();
    void fn_803ED5B4();
    void fn_803ECC64();
    void fn_803EC804();
    void fn_803EBAA8();
    void fn_803EAEC8();
    void fn_803EA3F8();
    void fn_803E9EE8();
    void fn_803E9A20();
    void fn_803E926C();
    void PlayerJoinMenu_UpdateOptions();
    void fn_803E831C();
    void fn_803E8210();
    void fn_803E6AB0();
    void fn_803E6A2C();
    void fn_803E4940();
    void fn_803E6A28();
    void fn_803E64A0();
    void fn_803E51C4();
    void fn_803E4650();
    void fn_803E462C();
};

PMF803ED83C sPlayerJoinMenuEntryHandlers[15] = {
    &T803ED83C::fn_803E4610,
    &T803ED83C::fn_803E45FC,
    &T803ED83C::PlayerJoinMenu_BeginCountEntry,
    &T803ED83C::fn_803E4330,
    &T803ED83C::fn_803E4308,
    &T803ED83C::PlayerJoinMenu_BeginWaitForPlayers,
    &T803ED83C::fn_803E3C94,
    &T803ED83C::fn_803E3C80,
    &T803ED83C::fn_803E3C00,
    &T803ED83C::fn_803E3564,
    &T803ED83C::fn_803E3548,
    &T803ED83C::PlayerJoinMenu_BeginOptionsExit,
    &T803ED83C::fn_803E2A20,
    &T803ED83C::fn_803E2A0C,
    &T803ED83C::fn_803E29C8,
};

PMF803ED83C lbl_804B08BC[15] = {
    &T803ED83C::PlayerJoinMenu_UpdateTwoOptions,
    &T803ED83C::fn_803ED5B4,
    &T803ED83C::fn_803ECC64,
    &T803ED83C::fn_803EC804,
    &T803ED83C::fn_803EBAA8,
    &T803ED83C::fn_803EAEC8,
    &T803ED83C::fn_803EA3F8,
    &T803ED83C::fn_803E9EE8,
    &T803ED83C::fn_803E9A20,
    &T803ED83C::fn_803E926C,
    &T803ED83C::PlayerJoinMenu_UpdateOptions,
    &T803ED83C::fn_803E831C,
    &T803ED83C::fn_803E8210,
    &T803ED83C::fn_803E6AB0,
    &T803ED83C::fn_803E6A2C,
};

PMF803ED83C lbl_804B0A24[15] = {
    &T803ED83C::fn_803E4940,
    &T803ED83C::fn_803E6A28,
    &T803ED83C::fn_803E64A0,
    &T803ED83C::fn_803E64A0,
    &T803ED83C::fn_803E64A0,
    &T803ED83C::fn_803E51C4,
    &T803ED83C::fn_803E51C4,
    &T803ED83C::fn_803E51C4,
    &T803ED83C::fn_803E51C4,
    &T803ED83C::fn_803E4940,
    &T803ED83C::fn_803E4940,
    &T803ED83C::fn_803E4940,
    &T803ED83C::fn_803E4650,
    &T803ED83C::fn_803E4650,
    &T803ED83C::fn_803E462C,
};

#pragma opt_propagation on
#include "JSystem/JAudio/JASFakeMatchFSA.h"
