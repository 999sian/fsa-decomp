#include "Game/WaveController.h"
#include "Game/PalSceneLayout.h"
#include "types.h"
#include "dolphin/pad.h"
#include "Game/FsaMenuAction.h"
#include "Game/ItemBase.h"
#include "JSystem/J2D/J2DPane.h"
#include "JSystem/J2D/J2DPicture.h"
#include "JSystem/J2D/J2DScreen.h"

struct Tu803FResMgr {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void* vf18(u32 type, const void* name);
};

struct Tu803FVObj {
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9(s32 a);
    virtual void v10();
    virtual void v11(s32 a);
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15(s32 a, s32 b, s32 c);
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59(s32 a, s32 b, s32 c, f32 d, f32 e, f32 f, f32 g);
};

extern "C" void Map_DrawSpriteFrame(void* mgr, void* pos, void* res, s32 id, DrawRec* rec, f32 sx, f32 sy);
extern const f32 lbl_80543718;
extern const f32 lbl_8054371C;
extern const f32 lbl_80543724;
extern const f32 lbl_80543734;


extern "C" void* gPadState;
extern "C" void* Pad_IsTriggered(void* a, s32 b, s32 c);
extern "C" void* Pad_IsRepeated(void* a, s32 b, s32 c);
extern "C" void fn_80403680(void* p);
extern "C" u8* sManager__8JUTVideo;
extern "C" const u64 lbl_80479238[];
extern "C" s32 fn_80403414(s32 a);
extern "C" s32 fn_804033D4(s32 a);
extern "C" s32 fn_8040336C(s32 a);
extern "C" void SpawnParticleEffect(s32 a, f32* v, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, f32 h);
extern const f32 lbl_80543720;
extern const f32 lbl_80543728;
extern const f32 lbl_80543730;
extern const f32 lbl_805437A0;
extern const f32 lbl_805437A4;
extern const f32 lbl_805437C8;
extern const f32 lbl_805437CC;
extern "C" u8 gGameSharedState[];

extern "C" void fn_8043670C(void* p, s32 a);
extern "C" void MsgWindow_Open(void* p, s32 a, u8 b, s32 c);
extern void* gMsgWindow;
extern void* gSoundMgr;
extern "C" void fn_80436668(void* p);
extern "C" s32 fn_804366B8(void* p);
extern "C" void PlayMenuSound(void* p, s32 a, s32 b);
extern "C" u8* gGameContext;
extern const f32 lbl_8054372C;
extern const f32 lbl_80543768;
extern const f32 lbl_80543770;
extern const f32 lbl_80543774;
extern const f32 lbl_80543778;
extern "C" void PaneState_MoveFromCenter(void* p, f32 a, f32 b);
extern const f32 lbl_80543730;
extern const f64 lbl_80543738;
extern const f64 lbl_80543740;
static inline f32 MenuSquare803F(s32 n) { return n * n; }
// How far a part has slid out: `magnitude` once `elapsed` reaches the end of its movement.
static inline f32 MenuSlideExit803F(s32 elapsed, const f32 magnitude, const f32 multiplier) {
    f32 square = (f32)(elapsed * elapsed);
    return magnitude * (square * multiplier);
}
static inline f32 MenuSlide803F(s32 elapsed, const f32 magnitude, const f32 denominator) {
    f32 square = (f32)(elapsed * elapsed);
    return magnitude * (square / denominator);
}
// The Japanese link screen has four more header panes, eight more body panes,
// and two extra four-player tables between the Link and GBA tags.
#if defined(VERSION_G4SJ01)
enum { MENU_HEAD_COUNT = 10, MENU_BODY_COUNT = 42, MENU_BODY_TAGS = 0x3e0 };
#define MENU_PLAYER_OFFSET(offset) ((offset) + 0x60)
#define MENU_SLOT_OFFSET(offset) ((offset) + 0xa0)
#else
enum { MENU_HEAD_COUNT = 6, MENU_BODY_COUNT = 34, MENU_BODY_TAGS = 0x3c0 };
#define MENU_PLAYER_OFFSET(offset) (offset)
#define MENU_SLOT_OFFSET(offset) (offset)
#endif
#define MENU_SLOT_TAGS(base, offset) ((const u64*)((base) + MENU_SLOT_OFFSET(offset)))

// Sets the five panes of one option row to their own alpha times `rate`.
static inline void MenuFadeRow803F(u8* p, s32 row, u8* base, const f32 rate) {
    s32 i;
    s32 first = row * 5;
    u8* alpha = p + first;
    u64* tag = (u64*)(base + MENU_PLAYER_OFFSET(0x690));
    tag += row * 5;
    for (i = 0; i < 5; i++, alpha++, tag++) {
        J2DPane* pane = (*(J2DPane**)(p + 0xc))->search(*tag);
        f32 value = alpha[0x326];
        value *= rate;
        ((Tu803FVObj*)pane)->v9((s32)value);
    }
}
static inline s32 MenuDelayIndex803F(const s32 index) { return index * 5; }
static inline f32 MenuSelectionOffset803F(const u8* p) { return *(const f32*)(p + 0x130); }
extern const f32 lbl_80543784;
extern const f32 lbl_80543788;
extern const f32 lbl_8054378C;
extern const f32 lbl_8054377C;
extern const f32 lbl_80543790;
extern const f32 lbl_805437AC;
extern const f32 lbl_80543764;
extern const f32 lbl_8054376C;
extern "C" void fn_80440EE8(void* p);
extern "C" const f32 lbl_80478A60[];
extern void* lbl_8053AED8;
extern void* gGraphicsMgr;
extern "C" void draw__9J2DScreenFffPC14J2DGrafContext(void*, f32, f32, void*);
struct T803FC46C {
    u8 pad0[0x4];
    J2DPane* screen;
    u8 pad8[0xec - 0x8];
    f32 cursorX;
    u8 padF0[0x108 - 0xf0];
    f32 titleX;
    f32 titleY;
    f32 titleMotion;
    f32 tabMotion;
    f32 rowX[4];
    f32 rowY[2];
    f32 rowMotion[3];
    f32 data2X;
    f32 data2Y;
    f32 data2Motion;
    f32 data5X;
    f32 data5Y;
    f32 data7X;
    f32 data7Y;
    f32 data5Motion;
    u8 pad15C[0x184 - 0x15c];
    f32 groupMotion[3];
    u8 pad190[0x1ac - 0x190];
    s32 selection;
    u8 pad1B0[0x240 - 0x1b0];
    s16 timer;
    u8 pad242[0x25f - 0x242];
    u8 titleAlpha[20];
    u8 rowAlpha[3][6];
    u8 data2Alpha[24];
    u8 data5Alpha[18];

    void fn_803F1C18();
    void fn_803F1C5C();
    void fn_803F1C70();
    void fn_803F2580();
    void fn_803F2660();
    void fn_803F267C();
    void fn_803F2AEC();
    void fn_803F2B48();
    void fn_803F2B5C();
    void fn_803F2B78();
    void fn_803F32E8();
    void fn_803F3310();
    void DataMenu_ResetPanePositions();
    void fn_803F358C();
    void fn_803F35B0();
    void fn_803F38A4();
    void fn_803F4120();
    void fn_803F5410();
};
typedef void (T803FC46C::*PMF803FC46C)();
extern PMF803FC46C lbl_804B0BDC[];

struct MenuTagData803F {
    u8 pad[MENU_SLOT_OFFSET(0xec0)];
    u64 tags[3][4];
};

// This file's constant tables (lbl_80478A60).
extern const f32 sPanePositions803F[16] = {
    50.0f, 206.0f, 50.0f, 206.0f, 60.0f, 60.0f, 132.0f, 132.0f,
    87.0f, 464.0f, 87.0f, 464.0f, 159.0f, 159.0f, 327.0f, 327.0f,
};
extern const s32 sPaneGroups803F[30] = {
    0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 3,
    3, 3, 3, 4, 4, 4, 4, 5, 5, 5, 5, 6, 6, 6, 6,
};
static const u64 sTitleTags803F[20] = {
    'Pmbabb07', 'Pmbabb06', 'Pmbabb05', 'Pmbabb04', 'Pmbabb03', 'Pmbabb02', 'Pmbabb01', 'Pmbab05', 'Pmbab04',
    'Pmbab03', 'Pmbab02', 'Pmbab01', 'Pmbam02', 'Pmbam01', 'Pmbalk02', 'Pmbal02', 'Pmbalk01', 'Pmbal01',
    'Pmba02', 'Pmba01',
};
static const u64 sRowTags803F[3][6] = {
    { 'Pnop03', 'Pnop04', 'Pnopb05', 'Pnopb06', 'Pnopb07', 'Pnopb08' },
    { 'Pnop05', 'Pnop06', 'Pnopb09', 'Pnopb10', 'Pnopb11', 'Pnopb12' },
    { 'Pnop07', 'Pnop08', 'Pnopb13', 'Pnopb14', 'Pnopb15', 'Pnopb16' },
};
static const u64 sData2Tags803F[24] = {
    'Plibl02', 'Plibl03', 'Plibl04', 'Plw01', 'Plw02', 'Plw03', 'Plw04', 'Plw05', 'Plw06',
    'Plw07', 'Plw08', 'Plw09', 'Plw10', 'Plili02', 'Plili03', 'Plili04',
    'Plib01', 'Plib02', 'Plib03', 'Plib04', 'Plib05', 'Plibk01', 'Plibk02', 'Plibk03',
};
static const u64 sData5Tags803F[18] = {
    'P2pli01', 'P2pli02', 'P2pli03', 'P2pli04', 'P3pli01', 'P3pli02', 'P3pli03', 'P3pli04', 'P3pli05', 'P3pli06',
    'P4pli01', 'P4pli02', 'P4pli03', 'P4pli04', 'P4pli05', 'P4pli06', 'P4pli07', 'P4pli08',
};
static const u64 sFrameTags803F[11] = {
    'Ttkg01', 'Ttkg02', 'Ptkgb01', 'Ptkgbk01', 'Ptkgb02', 'Ptkgbk02',
    'Ptkgb03', 'Ptkgb04', 'Ptkgb05', 'Ptkgbk03', 'Ptkgbk04',
};
static const u64 sHeadTags803F[MENU_HEAD_COUNT] = {
    'Tten01', 'Tten02',
#if defined(VERSION_G4SJ01)
    'Ptcon04', 'Ptcon03', 'Ptgba04', 'Ptgba03',
#endif
    'Ptgba01', 'Ptgba02', 'Ptn01', 'Ptn02',
};
static const u64 sBodyTags803F[MENU_BODY_COUNT] = {
#if defined(VERSION_G4SJ01)
    'Pccon01', 'Pcconk01', 'Pccon02', 'Pcconk02', 'Pccon03', 'Pcconk03', 'Pccon04', 'Pcconk04',
#endif
    'Pcgps01', 'Pcgp01', 'Pcgba01', 'Pcgbak01',
    'Pcgps02', 'Pcgp02', 'Pcgba02', 'Pcgbak02',
    'Pcgps03', 'Pcgp03', 'Pcgba03', 'Pcgbak03',
    'Pcgps04', 'Pcgp04', 'Pcgba04', 'Pcgbak04',
    'Pcc01', 'Pccaa01', 'Pcc02', 'Pccaa02', 'Pcc03', 'Pccaa03', 'Pcc04', 'Pccaa04',
    'Pcca01', 'Pcca02', 'Pcca03', 'Pcca04', 'Pcca05', 'Pcca06', 'Pcca07', 'Pcca08',
    'Pccu01', 'Pccuk01',
};
static const u64 sPlayerTags803F[4][9] = {
    { 'Ppln01', 'Pplli01', 'Ppllb01', 'Ppllb02', 'Ppllb03', 'Ppllb04', 'Ppllb05', 'Ppllbk01', 'Ppllbk02' },
    { 'Ppln02', 'Pplli02', 'Ppllb11', 'Ppllb12', 'Ppllb13', 'Ppllb14', 'Ppllb15', 'Ppllbk11', 'Ppllbk12' },
    { 'Ppln03', 'Pplli03', 'Ppllb21', 'Ppllb22', 'Ppllb23', 'Ppllb24', 'Ppllb25', 'Ppllbk21', 'Ppllbk22' },
    { 'Ppln04', 'Pplli04', 'Ppllb31', 'Ppllb32', 'Ppllb33', 'Ppllb34', 'Ppllb35', 'Ppllbk31', 'Ppllbk32' },
};
extern const u64 sRuleTitleTags803F[20] = {
    'Pmbabb07', 'Pmbabb06', 'Pmbabb05', 'Pmbabb04', 'Pmbabb03', 'Pmbabb02', 'Pmbabb01', 'Pmbab05', 'Pmbab04',
    'Pmbab03', 'Pmbab02', 'Pmbab01', 'Pmbam02', 'Pmbam01', 'Pmbalk02', 'Pmbal02', 'Pmbalk01', 'Pmbal01',
    'Pmba02', 'Pmba01',
};
extern const u64 sRuleRowTags803F[3][5] = {
    { 'Tsta01', 'Pstab01', 'Pstab02', 'Pstab03', 'Pstab04' },
    { 'Than01', 'Phanb01', 'Phanb02', 'Phanb03', 'Phanb04' },
    { 'Trule01', 'Prub01', 'Prub02', 'Prub03', 'Prub04' },
};
static const u64 sRulePartTags803F[26] = {
    'Pcon01', 'Pcon02', 'Pgba01', 'Pgba02', 'Pnop01', 'Pnop02',
    'Plwa01', 'Plwa02', 'Plwa03', 'Plwa04', 'Plwa05', 'Plwa06', 'Plwa07', 'Plwa08', 'Plwa09', 'Plwa10',
    'Plibk01', 'Plibk02', 'Plibk03', 'Plibk04', 'Plibk11', 'Plibk12', 'Plibk05',
    'Plibkk01', 'Plibkk02', 'Plibkk03',
};
extern const u64 sSlotLinkTags803F[4] = { 'Pplli01', 'Pplli02', 'Pplli03', 'Pplli04' };
#if defined(VERSION_G4SJ01)
extern const u64 sSlotControllerTags803F[4] = { 'Pccon01', 'Pccon02', 'Pccon03', 'Pccon04' };
extern const u64 sSlotControllerShadeTags803F[4] = { 'Pcconk01', 'Pcconk02', 'Pcconk03', 'Pcconk04' };
#endif
extern const u64 sSlotGbaShadeTags803F[4] = { 'Pcgbak01', 'Pcgbak02', 'Pcgbak03', 'Pcgbak04' };
extern const u64 sSlotGbaTags803F[4] = { 'Pcgba01', 'Pcgba02', 'Pcgba03', 'Pcgba04' };
extern const u64 sSlotPadTags803F[4] = { 'Pcgp01', 'Pcgp02', 'Pcgp03', 'Pcgp04' };
extern const u64 sSlotPadShadeTags803F[4] = { 'Pcgps01', 'Pcgps02', 'Pcgps03', 'Pcgps04' };
extern const u64 sSlotNumberTags803F[4] = { 'Ppln01', 'Ppln02', 'Ppln03', 'Ppln04' };
extern const u64 sSlotCursorTags803F[4][4] = {
    { 'Pcc01', 'Pccaa01', 'Pcca01', 'Pcca02' },
    { 'Pcc02', 'Pccaa02', 'Pcca03', 'Pcca04' },
    { 'Pcc03', 'Pccaa03', 'Pcca05', 'Pcca06' },
    { 'Pcc04', 'Pccaa04', 'Pcca07', 'Pcca08' },
};
extern const u64 sSlotArrowTags803F[4] = { 'Par01', 'Par02', 'Par03', 'Par04' };
extern const u64 sSlotDataTags803F[4] = { 'Ndatay01', 'Ndatay02', 'Ndatay03', 'Ndatay04' };
extern const u64 sSlotTags803F[40] = {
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
extern const char sRupyNumNames803F[10][20] = {
    "kk_rupyNum_00.bti", "kk_rupyNum_01.bti", "kk_rupyNum_02.bti", "kk_rupyNum_03.bti", "kk_rupyNum_04.bti",
    "kk_rupyNum_05.bti", "kk_rupyNum_06.bti", "kk_rupyNum_07.bti", "kk_rupyNum_08.bti", "kk_rupyNum_09.bti",
};
extern const u64 sLifeAndIconTags803F[108] = {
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
    'Pnopb08', 'Pnopb12', 'Pnopb16',
    'Plibl02', 'Plibl03', 'Plibl04',
    'Plili02', 'Plili03', 'Plili04',
    'Pblk01', 'Pblk02', 'Pblk03',
};
static const u64 sLinkSpriteTags803F[3][4] = {
    { 'P2pli01', 'P2pli02', 0, 0 },
    { 'P3pli01', 'P3pli02', 'P3pli03', 0 },
    { 'P4pli01', 'P4pli02', 'P4pli03', 'P4pli04' },
};
static inline void MenuDrawLink803F(JGeometry::TVec3f& pos, s32 id, DrawRec& rec) {
    void* res = (*(Tu803FResMgr**)(gGameContext + GAME_UI_ARCHIVE))->vf18(0x534F4220, "player_sob.bin");
    Map_DrawSpriteFrame(*(void**)((u8*)gGraphicsMgr + 0x20), &pos, res, id, &rec, 1.0f, 1.0f);
}

extern "C" void fn_803F0A54(u8* p) {
    JGeometry::TVec3f pos;
    s32 col;
    f32 ratio = (f32)(*(J2DPane**)(p + 0xc))->search(sRulePartTags803F[0])->getAlpha() / (f32)p[0x335];
    if (*(s32*)(p + 0x210) < 0x64) {
        f32 alpha = lbl_80543718 * ratio;
        for (s32 i = 0; i < 4; i++) {
            if (sLinkSpriteTags803F[*(s32*)(p + 0x1ac)][i] == 0) {
                continue;
            }
            DrawRec rec;
            rec.b26 = 0;
            ((u8*)&rec)[0x13] = alpha;
            J2DPane* r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags803F[*(s32*)(p + 0x1ac)][i]);
            f32 span = *(f32*)((u8*)r + 0x28) - *(f32*)((u8*)r + 0x20);
            r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags803F[*(s32*)(p + 0x1ac)][i]);
            pos.x = (lbl_8054371C * (span * lbl_80543720 + *(f32*)((u8*)r + 0x30))) /
                    (f32)(s32)*(u16*)(*(u8**)(sManager__8JUTVideo + 4) + 4);
            r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags803F[*(s32*)(p + 0x1ac)][i]);
            span = *(f32*)((u8*)r + 0x2c) - *(f32*)((u8*)r + 0x24);
            r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags803F[*(s32*)(p + 0x1ac)][i]);
            pos.y = (lbl_80543724 * (lbl_80543728 + (span * lbl_80543720 + *(f32*)((u8*)r + 0x34)))) /
                    (f32)(s32)*(u16*)(*(u8**)(sManager__8JUTVideo + 4) + 6);
            pos.z = lbl_8054372C;
            rec.ids[7] = i + 12;
            MenuDrawLink803F(pos, sPaneGroups803F[*(s32*)(p + 0x210) % 30] + 0x10, rec);
        }
    } else if (*(s32*)(p + 0x210) < 0x70) {
        f32 alpha = lbl_80543718 * ratio;
        for (s32 i = 3; i >= 0; i--) {
            DrawRec rec;
            rec.b26 = 0;
            ((u8*)&rec)[0x13] = alpha;
            f32 x0, x1;
            switch (*(s32*)(p + 0x1ac)) {
            case 0: {
                col = i % 2;
                J2DPane* r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags803F[*(s32*)(p + 0x1ac)][col]);
                f32 span = *(f32*)((u8*)r + 0x28) - *(f32*)((u8*)r + 0x20);
                r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags803F[*(s32*)(p + 0x1ac)][col]);
                x0 = span * lbl_80543720 + *(f32*)((u8*)r + 0x30);
                r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags803F[2][i / 2 + col * 2]);
                span = *(f32*)((u8*)r + 0x28) - *(f32*)((u8*)r + 0x20);
                r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags803F[2][i / 2 + col * 2]);
                x1 = span * lbl_80543720 + *(f32*)((u8*)r + 0x30);
                break;
            }
            case 1: {
                if (i != 3) {
                    J2DPane* r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags803F[*(s32*)(p + 0x1ac)][i]);
                    f32 span = *(f32*)((u8*)r + 0x28) - *(f32*)((u8*)r + 0x20);
                    r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags803F[*(s32*)(p + 0x1ac)][i]);
                    x0 = span * lbl_80543720 + *(f32*)((u8*)r + 0x30);
                    r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags803F[2][i]);
                    span = *(f32*)((u8*)r + 0x28) - *(f32*)((u8*)r + 0x20);
                    r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags803F[2][i]);
                    x1 = span * lbl_80543720 + *(f32*)((u8*)r + 0x30);
                } else {
                    J2DPane* r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags803F[*(s32*)(p + 0x1ac)][2]);
                    f32 span = *(f32*)((u8*)r + 0x28) - *(f32*)((u8*)r + 0x20);
                    r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags803F[*(s32*)(p + 0x1ac)][2]);
                    x0 = span * lbl_80543720 + *(f32*)((u8*)r + 0x30);
                    r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags803F[2][i]);
                    span = *(f32*)((u8*)r + 0x28) - *(f32*)((u8*)r + 0x20);
                    r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags803F[2][i]);
                    x1 = span * lbl_80543720 + *(f32*)((u8*)r + 0x30);
                }
                break;
            }
            }
            pos.x = (lbl_8054371C * ((x1 - x0) * ((f32)(*(s32*)(p + 0x210) - 0x64) / lbl_80543734) + x0)) /
                    (f32)(s32)*(u16*)(*(u8**)(sManager__8JUTVideo + 4) + 4);
            J2DPane* r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags803F[2][i]);
            f32 span = *(f32*)((u8*)r + 0x2c) - *(f32*)((u8*)r + 0x24);
            r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags803F[2][i]);
            pos.y = (lbl_80543724 * (lbl_80543728 + (span * lbl_80543720 + *(f32*)((u8*)r + 0x34)))) /
                    (f32)(s32)*(u16*)(*(u8**)(sManager__8JUTVideo + 4) + 6);
            pos.z = lbl_8054372C;
            rec.ids[7] = i + 12;
            MenuDrawLink803F(pos, 0x10, rec);
        }
    } else if (*(s32*)(p + 0x210) < 0xd4) {
        f32 alpha = lbl_80543718 * ratio;
        for (s32 i = 0; i < 4; i++) {
            DrawRec rec;
            rec.b26 = 0;
            ((u8*)&rec)[0x13] = alpha;
            J2DPane* r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags803F[2][i]);
            f32 span = *(f32*)((u8*)r + 0x28) - *(f32*)((u8*)r + 0x20);
            r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags803F[2][i]);
            pos.x = (lbl_8054371C * (span * lbl_80543720 + *(f32*)((u8*)r + 0x30))) /
                    (f32)(s32)*(u16*)(*(u8**)(sManager__8JUTVideo + 4) + 4);
            r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags803F[2][i]);
            f32 spanY = *(f32*)((u8*)r + 0x2c) - *(f32*)((u8*)r + 0x24);
            r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags803F[2][i]);
            pos.y = (lbl_80543724 * (lbl_80543728 + (spanY * lbl_80543720 + *(f32*)((u8*)r + 0x34)))) /
                    (f32)(s32)*(u16*)(*(u8**)(sManager__8JUTVideo + 4) + 6);
            pos.z = lbl_8054372C;
            if (*(s32*)(p + 0x1ac) == 0) {
                rec.ids[7] = 12 + (i / 2) + (i % 2) * 2;
            } else {
                rec.ids[7] = i + 12;
            }
            MenuDrawLink803F(pos, sPaneGroups803F[*(s32*)(p + 0x210) % 30] + 0x10, rec);
        }
    } else {
        f32 alpha = lbl_80543718 * ratio;
        for (s32 i = 3; i >= 0; i--) {
            DrawRec rec;
            rec.b26 = 0;
            ((u8*)&rec)[0x13] = alpha;
            f32 x1, x0;
            switch (*(s32*)(p + 0x1ac)) {
            case 0: {
                s32 col4 = i % 2;
                J2DPane* r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags803F[2][i / 2 + col4 * 2]);
                f32 s0 = *(f32*)((u8*)r + 0x28) - *(f32*)((u8*)r + 0x20);
                r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags803F[2][i / 2 + col4 * 2]);
                x0 = s0 * lbl_80543720 + *(f32*)((u8*)r + 0x30);
                r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags803F[*(s32*)(p + 0x1ac)][col4]);
                f32 s1 = *(f32*)((u8*)r + 0x28) - *(f32*)((u8*)r + 0x20);
                r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags803F[*(s32*)(p + 0x1ac)][col4]);
                x1 = s1 * lbl_80543720 + *(f32*)((u8*)r + 0x30);
                break;
            }
            case 1: {
                if (i != 3) {
                    J2DPane* r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags803F[2][i]);
                    f32 s0 = *(f32*)((u8*)r + 0x28) - *(f32*)((u8*)r + 0x20);
                    r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags803F[2][i]);
                    x0 = s0 * lbl_80543720 + *(f32*)((u8*)r + 0x30);
                    r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags803F[*(s32*)(p + 0x1ac)][i]);
                    f32 s1 = *(f32*)((u8*)r + 0x28) - *(f32*)((u8*)r + 0x20);
                    r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags803F[*(s32*)(p + 0x1ac)][i]);
                    x1 = s1 * lbl_80543720 + *(f32*)((u8*)r + 0x30);
                } else {
                    J2DPane* r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags803F[2][i]);
                    f32 s0 = *(f32*)((u8*)r + 0x28) - *(f32*)((u8*)r + 0x20);
                    r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags803F[2][i]);
                    x0 = s0 * lbl_80543720 + *(f32*)((u8*)r + 0x30);
                    r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags803F[*(s32*)(p + 0x1ac)][2]);
                    f32 s1 = *(f32*)((u8*)r + 0x28) - *(f32*)((u8*)r + 0x20);
                    r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags803F[*(s32*)(p + 0x1ac)][2]);
                    x1 = s1 * lbl_80543720 + *(f32*)((u8*)r + 0x30);
                }
                break;
            }
            }
            pos.x = (lbl_8054371C * ((x1 - x0) * ((f32)(*(s32*)(p + 0x210) - 0xd4) / lbl_80543734) + x0)) /
                    (f32)(s32)*(u16*)(*(u8**)(sManager__8JUTVideo + 4) + 4);
            J2DPane* r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags803F[2][i]);
            f32 span = *(f32*)((u8*)r + 0x2c) - *(f32*)((u8*)r + 0x24);
            r = (*(J2DPane**)(p + 0xc))->search(sLinkSpriteTags803F[2][i]);
            pos.y = (lbl_80543724 * (lbl_80543728 + (span * lbl_80543720 + *(f32*)((u8*)r + 0x34)))) /
                    (f32)(s32)*(u16*)(*(u8**)(sManager__8JUTVideo + 4) + 6);
            pos.z = lbl_8054372C;
            rec.ids[7] = i + 12;
            MenuDrawLink803F(pos, 0x10, rec);
        }
    }
}

extern "C" void fn_803F1C18(u8* p) {
    fn_8043670C(*(void**)(p + 0x58), 1);
    *(s32*)(p + 0x1c8) = *(s32*)(p + 0x1c4);
    *(s32*)(p + 0x1c4) = 0xc;
}

extern "C" void fn_803F1C5C(u8* p) {
    *(s32*)(p + 0x1c8) = *(s32*)(p + 0x1c4);
    *(s32*)(p + 0x1c4) = 0xb;
}

extern "C" s32 fn_80403070(s32 a);
extern "C" s32 fn_8040305C(s32 a);
extern "C" ResTIMG* GetSharedArchiveResource(u32, const void*);
extern const char* lbl_804B0EE8[];
extern const s16 lbl_80543710[4];
extern const f32 lbl_80543754;
extern const f32 lbl_80543758;
static inline void MenuCursorAt803F(u8* p, s32 i, u8* q, const u64* a, const u64* b, const u64* c) {
    if (i <= *(s32*)(p + 0x1ac) + 1) {
        if (*(s32*)(q + 0x1b0) < 3) {
            (*(J2DPane**)(p + 0x10))->search(*a)->hide();
            (*(J2DPane**)(p + 0x10))->search(*b)->show();
            (*(J2DPane**)(p + 0x10))->search(*c)->hide();
        } else if (*(s32*)(q + 0x1b0) == 3) {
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
    s32 state = *(s32*)(q + 0x1b0);
    if (state <= 3) {
        f32 x = (*(J2DPane**)(p + 0x10))->search(*b)->getBounds()->i.x;
        (*(J2DPane**)(p + 0x10))->search(*b)->move(x, lbl_80543710[state]);
    }
}

static inline void MenuDigit803F(u8* p, const u64* a, const u64* b, ResTIMG* img) {
    ((J2DPicture*)(*(J2DPane**)(p + 0x10))->search(*a))->changeTexture(img, 0);
    ((J2DPicture*)(*(J2DPane**)(p + 0x10))->search(*b))->changeTexture(img, 0);
}

extern "C" void fn_803F1C70(u8* this_) {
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
    u8* base = (u8*)lbl_80478A60;
    const u64* tagC = MENU_SLOT_TAGS(base, 0x998);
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

    for (i = 0, group = MENU_SLOT_TAGS(base, 0xea8), q = this_, hundredsA = MENU_SLOT_TAGS(base, 0xa58),
        hundredsB = MENU_SLOT_TAGS(base, 0xa78), tensA = MENU_SLOT_TAGS(base, 0xa18), tensB = MENU_SLOT_TAGS(base, 0xa38),
        onesA = MENU_SLOT_TAGS(base, 0x9d8), onesB = MENU_SLOT_TAGS(base, 0x9f8), c = MENU_SLOT_TAGS(base, 0x998),
        rowA = MENU_SLOT_TAGS(base, 0xb60), rowB = MENU_SLOT_TAGS(base, 0xc20), rowC = MENU_SLOT_TAGS(base, 0xce0),
        rowD = MENU_SLOT_TAGS(base, 0xda0);
         i < 4; i++, group++, q += 4, hundredsA++, hundredsB++, tensA++, tensB++, onesA++, onesB++, c++, rowA += 6,
        rowB += 6, rowC += 6, rowD += 6) {
        if (i >= 1) {
            if (i > *(s32*)(p + 0x1ac) + 1) {
                (*(J2DPane**)(p + 0x10))->search(group[-1])->show();
            } else {
                (*(J2DPane**)(p + 0x10))->search(group[-1])->hide();
            }
        }
        *(s32*)(q + 0x1e0) = fn_80403414(i);
        *(s32*)(q + 0x1f0) = fn_804033D4(i);
        *(s32*)(q + 0x200) = fn_8040336C(i);
        n = fn_80403070(*(s32*)(q + 0x1e0));
        MenuDigit803F(p, hundredsA, hundredsB, GetSharedArchiveResource(0x54494d47, lbl_804B0EE8[n / 100]));
        MenuDigit803F(p, tensA, tensB, GetSharedArchiveResource(0x54494d47, lbl_804B0EE8[(n % 100) / 10]));
        MenuDigit803F(p, onesA, onesB, GetSharedArchiveResource(0x54494d47, lbl_804B0EE8[n % 10]));
        rank = fn_8040305C(*(s32*)(q + 0x1f0)) - 1;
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
    PaneState_MoveFromCenter(*(void**)(p + 0x60), lbl_8054372C, lbl_80543754);
    *(s16*)(*(u8**)(p + 0x60) + 0x22) = 0;
    for (j = 0, row = p, r = p, tagA = MENU_SLOT_TAGS(base, 0x958), tagB = MENU_SLOT_TAGS(base, 0x978); j < 4;
         j++, row += 4, tagA++, tagB++, tagC++, r += 2) {
        if (j <= *(s32*)(p + 0x1ac) + 1) {
            PaneState_MoveFromCenter(*(void**)(row + 0x64), lbl_8054372C, lbl_80543758);
            *(s16*)(*(u8**)(row + 0x64) + 0x22) = 0;
        }
        if (j <= *(s32*)(p + 0x1ac) + 1) {
            *(s32*)(row + 0x1b0) = 3;
        } else {
            *(s32*)(row + 0x1b0) = 4;
        }
        *(s32*)(row + 0x1d0) = 0x1e;
        MenuCursorAt803F(p, j, row, tagA, tagB, tagC);
        *(s16*)(r + 0x240) = 0;
        *(s32*)(row + 0x1d0) = 0;
    }
    PaneState_MoveFromCenter(*(void**)(p + 0x74), lbl_8054372C, lbl_80543754);
    *(s16*)(*(u8**)(p + 0x74) + 0x22) = 0;
    *(s16*)(p + 0x24c) = 0;
    *(s32*)(p + 0x1c8) = *(s32*)(p + 0x1c4);
    *(s32*)(p + 0x1c4) = 10;
}

extern "C" void fn_803F2580(u8* p) {
    s32 j;
    s32 i;
    s32 k;
    u8* b;

    *(s16*)(p + 0x240) = j = 0;
    *(s32*)(p + 0x1d0) = 5;
    if (*(s32*)(p + 0x1a8) == 0) {
        i = 0;
        for (k = 0; k < 4; k++) {
            if (i < *(s32*)(p + 0x1ac) + 2) {
                gGameContext[0x82] |= (u8)(1 << i);
                b = gGameContext;
                b[0x83] &= ~(u8)(3 << j);
                b[0x83] |= (u8)(1 << j);
            } else {
                gGameContext[0x82] &= ~(u8)(1 << i);
                gGameContext[0x83] &= ~(u8)(3 << j);
            }
            j += 2;
            i++;
        }
    }
    *(s32*)(p + 0x1c8) = *(s32*)(p + 0x1c4);
    *(s32*)(p + 0x1c4) = 9;
}

static inline void tu803F_setAlphas(u8* p, u64* tags, u8* alphas, s32 n, f32 a) {
    for (s32 i = 0; i < n; i++) {
        f32 v = alphas[i];
        (*(J2DPane**)(p + 0xc))->search(tags[i])->setAlpha((u8)(v * a));
    }
}

// Same as tu803F_setAlphas, for the panes of the screen at +8.
static inline void tu803F_setLinkAlphas(u8* p, u64* tags, u8* alphas, s32 n, f32 a) {
    for (s32 i = 0; i < n; i++) {
        f32 v = alphas[i];
        (*(J2DPane**)(p + 8))->search(tags[i])->setAlpha((u8)(v * a));
    }
}

static inline f32 tu803F_ease(s32 d, f32 div) {
    return (f32)(d * d) / div;
}

static inline f32 tu803F_getPaneY(u8* p, u64 tag) {
    return (*(J2DPane**)(p + 0xc))->search(tag)->getBounds()->i.y;
}

// Slides a group in (its offset eases from `scale` to 0) while fading its panes up.
static inline void tu803F_fade(u8* p, s32 start, s32 len, f32* out, f32 scale, f32 div, f32 adiv, u64* tags, u8* alphas, s32 n) {
    if (*(s16*)(p + 0x240) > start) {
        if (*(s16*)(p + 0x240) < start + len) {
            f32 rate = tu803F_ease(len - (*(s16*)(p + 0x240) - start), div);
            *out = scale * rate;
            f32 a = (f32)(*(s16*)(p + 0x240) - start) / adiv;
            if (a < 0.0f) {
                a = 0.0f;
            } else if (a > 1.0f) {
                a = 1.0f;
            }
            tu803F_setAlphas(p, tags, alphas, n, a);
        } else {
            *out = 0.0f;
            tu803F_setAlphas(p, tags, alphas, n, 1.0f);
        }
    }
}

extern "C" void fn_803F2660(u8* p) {
    *(s16*)(p + 0x240) = 0;
    *(s32*)(p + 0x1c8) = *(s32*)(p + 0x1c4);
    *(s32*)(p + 0x1c4) = 8;
}

extern "C" void* getStringPtr__10J2DTextBoxCFv(void* p);
extern "C" void FormatMessageAndMeasure(void* p, s32 a, s32 b, s32 c, s32 d);
extern "C" void* fn_804031C4(s32 a, void* b);
extern const f32 lbl_80543754;
extern const f32 lbl_8054375C;
extern const f32 lbl_80543760;
// Enters the state that slides in the start, handicap and rules options: fills in their texts and the
// number of players, and puts every part off screen where its movement begins.
extern "C" void fn_803F267C(u8* self) {
    FsaPlayerLinkMenu* menu = (FsaPlayerLinkMenu*)self;
    u8* base;
    void* handicapText;
    void* startText;
    void* rulesText;
    J2DPane* pane;

    base = (u8*)lbl_80478A60;
    handicapText = getStringPtr__10J2DTextBoxCFv(menu->mOptionScreen->search('Than01'));
    startText = getStringPtr__10J2DTextBoxCFv(menu->mOptionScreen->search('Tsta01'));
    rulesText = getStringPtr__10J2DTextBoxCFv(menu->mOptionScreen->search('Trule01'));
    FormatMessageAndMeasure(startText, FSA_MESSAGE_START, 0, 0, 0);
    FormatMessageAndMeasure(handicapText, FSA_MESSAGE_HANDICAP, 0, 0, 0);
    FormatMessageAndMeasure(rulesText, FSA_MESSAGE_RULES, 0, 0, 0);

    if (menu->mPlayerCountChoice == 0) {
        const ResTIMG* image = (const ResTIMG*)fn_804031C4('TIMG', base + MENU_SLOT_OFFSET(FSA_PLAYER_COUNT_IMAGE_2));
        pane = menu->mOptionScreen->search('Pnop02');
        ((J2DPicture*)pane)->changeTexture(image, 0);
        pane = menu->mOptionScreen->search('Pnop01');
        ((J2DPicture*)pane)->changeTexture(image, 0);
    } else if (menu->mPlayerCountChoice == 1) {
        const ResTIMG* image = (const ResTIMG*)fn_804031C4('TIMG', base + MENU_SLOT_OFFSET(FSA_PLAYER_COUNT_IMAGE_3));
        pane = menu->mOptionScreen->search('Pnop02');
        ((J2DPicture*)pane)->changeTexture(image, 0);
        pane = menu->mOptionScreen->search('Pnop01');
        ((J2DPicture*)pane)->changeTexture(image, 0);
    } else {
        const ResTIMG* image = (const ResTIMG*)fn_804031C4('TIMG', base + MENU_SLOT_OFFSET(FSA_PLAYER_COUNT_IMAGE_4));
        pane = menu->mOptionScreen->search('Pnop02');
        ((J2DPicture*)pane)->changeTexture(image, 0);
        pane = menu->mOptionScreen->search('Pnop01');
        ((J2DPicture*)pane)->changeTexture(image, 0);
    }

    menu->mTitleOffsetY = lbl_80543754;
    menu->mHeaderOffsetY = lbl_80543754;
    menu->mOptionOffsetX[0] = lbl_8054375C;
    menu->mOptionOffsetX[1] = lbl_8054375C;
    menu->mOptionOffsetX[2] = lbl_8054375C;
    menu->mPlayerCountOffsetX = lbl_80543760;

    pane = menu->mOptionScreen->search('Pmbabb07');
    pane->move(menu->mTitleX, menu->mTitleY + menu->mTitleOffsetY);
    PaneState_MoveFromCenter(menu->mHeaderPane, lbl_8054372C, menu->mHeaderOffsetY);

    pane = menu->mOptionScreen->search('Pstab04');
    pane->move(menu->mOptionX[0] + menu->mOptionOffsetX[0], menu->mOptionY[0]);

    pane = menu->mOptionScreen->search('Phanb04');
    pane->move(menu->mOptionX[1] + menu->mOptionOffsetX[1], menu->mOptionY[1]);

    pane = menu->mOptionScreen->search('Prub04');
    pane->move(menu->mOptionX[2] + menu->mOptionOffsetX[2], menu->mOptionY[2]);

    pane = menu->mOptionScreen->search('Plibkk03');
    pane->move(menu->mPlayerCountX + menu->mPlayerCountOffsetX, menu->mPlayerCountY);

    menu->mBlinkFrames[0] = 0;
    menu->mMoveFrames[0] = 0;
    menu->mPlayerLinkFrames[0] = 0;
    menu->mPreviousState = menu->mState;
    menu->mState = FSA_LINK_MENU_STATE_OPTIONS_ENTERING;
}

extern "C" void fn_803F2AEC(u8* p) {
    MsgWindow_Open(gMsgWindow, 0xc4, (u8)(*(s32*)(p + 0x1ac) + 2), 0);
    *(u8*)(p + 0x25c) = 0;
    *(s32*)(p + 0x1c8) = *(s32*)(p + 0x1c4);
    *(s32*)(p + 0x1c4) = 6;
}

extern "C" void fn_803F2B48(u8* p) {
    *(s32*)(p + 0x1c8) = *(s32*)(p + 0x1c4);
    *(s32*)(p + 0x1c4) = 5;
}

extern "C" void fn_803F2B5C(u8* p) {
    *(s16*)(p + 0x240) = 0;
    *(s32*)(p + 0x1c8) = *(s32*)(p + 0x1c4);
    *(s32*)(p + 0x1c4) = 4;
}

#pragma opt_propagation off
extern "C" void fn_803F2B78(u8* p) {
    u8* base = (u8*)lbl_80478A60;
    const u64* b;
    u8 v;
#if defined(VERSION_G4SJ01)
    const u64* controller;
    const u64* controllerShade;
#endif
    const u64* tA;
    const u64* tB;
    const u64* tC;
    const u64* tD;
    const u64* tE;
    const u64* tF;
    const u64* tG;
    u8* q;
    if (*(s32*)(p + 0x1ac) == 0) {
        void* g = fn_804031C4(0x54494d47, base + MENU_SLOT_OFFSET(FSA_PLAYER_COUNT_IMAGE_2));
        ((J2DPicture*)(*(J2DPane**)(p + 8))->search(0x50746e3032ULL))->changeTexture((const ResTIMG*)g, 0);
        ((J2DPicture*)(*(J2DPane**)(p + 8))->search(0x50746e3031ULL))->changeTexture((const ResTIMG*)g, 0);
    } else if (*(s32*)(p + 0x1ac) == 1) {
        void* g = fn_804031C4(0x54494d47, base + MENU_SLOT_OFFSET(FSA_PLAYER_COUNT_IMAGE_3));
        ((J2DPicture*)(*(J2DPane**)(p + 8))->search(0x50746e3032ULL))->changeTexture((const ResTIMG*)g, 0);
        ((J2DPicture*)(*(J2DPane**)(p + 8))->search(0x50746e3031ULL))->changeTexture((const ResTIMG*)g, 0);
    } else {
        void* g = fn_804031C4(0x54494d47, base + MENU_SLOT_OFFSET(FSA_PLAYER_COUNT_IMAGE_4));
        ((J2DPicture*)(*(J2DPane**)(p + 8))->search(0x50746e3032ULL))->changeTexture((const ResTIMG*)g, 0);
        ((J2DPicture*)(*(J2DPane**)(p + 8))->search(0x50746e3031ULL))->changeTexture((const ResTIMG*)g, 0);
    }
    {
        char* s1 = (char*)getStringPtr__10J2DTextBoxCFv((*(J2DPane**)(p + 8))->search(0x54746b673031ULL));
        char* s2 = (char*)getStringPtr__10J2DTextBoxCFv((*(J2DPane**)(p + 8))->search(0x54746b673032ULL));
        FORMAT_PANE_STRING(s1, (*(J2DPane**)(p + 8))->search(0x54746b673031ULL), 0x3f);
        FORMAT_PANE_STRING(s2, (*(J2DPane**)(p + 8))->search(0x54746b673032ULL), 0x3f);
    }
    *(f32*)(p + 0x9c) = lbl_80543764;
    (*(J2DPane**)(p + 8))->search(0x4e646174613033ULL)->move(*(f32*)(p + 0x94), *(f32*)(p + 0x98) + *(f32*)(p + 0x9c));
    *(f32*)(p + 0xa8) = lbl_80543768;
    (*(J2DPane**)(p + 8))->search(0x4e646174613035ULL)->move(*(f32*)(p + 0xa0), *(f32*)(p + 0xa4) + *(f32*)(p + 0xa8));
    *(f32*)(p + 0xb4) = lbl_80543754;
    (*(J2DPane**)(p + 8))->search(0x4e646174613036ULL)->move(*(f32*)(p + 0xac), *(f32*)(p + 0xb0) + *(f32*)(p + 0xb4));
    *(f32*)(p + 0xb8) = lbl_80543754;
    PaneState_MoveFromCenter(*(void**)(p + 0x74), lbl_8054372C, *(f32*)(p + 0xb8));
    *(f32*)(p + 0xdc) = lbl_8054376C;
    (*(J2DPane**)(p + 8))->search(0x50706c6c626b3032ULL)->move(*(f32*)(p + 0xbc), *(f32*)(p + 0xcc) + *(f32*)(p + 0xdc));
    *(f32*)(p + 0xe0) = lbl_8054376C;
    (*(J2DPane**)(p + 8))->search(0x50706c6c626b3132ULL)->move(*(f32*)(p + 0xc0), *(f32*)(p + 0xd0) + *(f32*)(p + 0xe0));
    *(f32*)(p + 0xe4) = lbl_8054376C;
    (*(J2DPane**)(p + 8))->search(0x50706c6c626b3232ULL)->move(*(f32*)(p + 0xc4), *(f32*)(p + 0xd4) + *(f32*)(p + 0xe4));
    *(f32*)(p + 0xe8) = lbl_8054376C;
    (*(J2DPane**)(p + 8))->search(0x50706c6c626b3332ULL)->move(*(f32*)(p + 0xc8), *(f32*)(p + 0xd8) + *(f32*)(p + 0xe8));

    q = p;
#if defined(VERSION_G4SJ01)
    controller = (const u64*)(base + 0x858);
    controllerShade = (const u64*)(base + 0x878);
#endif
    tA = MENU_SLOT_TAGS(base, 0x7f8);
    tB = MENU_SLOT_TAGS(base, 0x818);
    tC = MENU_SLOT_TAGS(base, 0x838);
    tD = MENU_SLOT_TAGS(base, 0x858);
    tE = MENU_SLOT_TAGS(base, 0x898);
    tF = MENU_SLOT_TAGS(base, 0x878);
    tG = MENU_SLOT_TAGS(base, 0x918);
    for (s32 i = 0; i < 4; i++) {
#if defined(VERSION_G4SJ01)
        (*(J2DPane**)(p + 8))->search(*controller)->hide();
        (*(J2DPane**)(p + 8))->search(*controllerShade)->hide();
#endif
        if (i <= *(s32*)(p + 0x1ac) + 1) {
            (*(J2DPane**)(p + 8))->search(*tA)->show();
            (*(J2DPane**)(p + 8))->search(*tB)->show();
            (*(J2DPane**)(p + 8))->search(*tC)->show();
            J2DPane* o = (*(J2DPane**)(p + 8))->search(*tD);
            v = 1;
            b = tE + 2;
            ((u8*)o)[0xb0] = v;
            for (s32 j = 2; j < 4; j++) {
                ((u8*)(*(J2DPane**)(p + 8))->search(*b))[0xb0] = v;
                b++;
            }
            (*(J2DPane**)(p + 8))->search(*tF)->setAlpha(0xff);
            *(s32*)(q + 0x220) = *(s16*)(*(u8**)(q + 0x38) + 6);
            *(s32*)(q + 0x230) = *(s16*)(*(u8**)(q + 0x48) + 6);
        } else {
            (*(J2DPane**)(p + 8))->search(*tA)->hide();
            (*(J2DPane**)(p + 8))->search(*tB)->hide();
            (*(J2DPane**)(p + 8))->search(*tC)->hide();
            J2DPane* o = (*(J2DPane**)(p + 8))->search(*tD);
            v = 0;
            b = tE + 2;
            ((u8*)o)[0xb0] = v;
            for (s32 j = 2; j < 4; j++) {
                ((u8*)(*(J2DPane**)(p + 8))->search(*b))[0xb0] = v;
                b++;
            }
            (*(J2DPane**)(p + 8))->search(*tF)->setAlpha(0x80);
            *(s32*)(q + 0x220) = 0;
            *(s32*)(q + 0x230) = 0;
        }
        (*(J2DPane**)(p + 8))->search(*tG)->hide();
#if defined(VERSION_G4SJ01)
        controller++;
        controllerShade++;
#endif
        tA++;
        tB++;
        tC++;
        tD++;
        tE += 4;
        tF++;
        q += 4;
        tG++;
    }

    *(s16*)(p + 0x240) = 0;
    *(s16*)(p + 0x248) = 0;
    *(s16*)(p + 0x24a) = 0;
    *(u8*)(p + 0x25b) = 0;
    *(s16*)(p + 0x24e) = -1;
    *(s16*)(p + 0x250) = -1;
    *(s32*)(p + 0x210) = 0;
    *(s32*)(p + 0x214) = 0;
    *(s32*)(p + 0x218) = 0;
    *(s32*)(p + 0x21c) = 0;
    *(s32*)(p + 0x1c8) = *(s32*)(p + 0x1c4);
    *(s32*)(p + 0x1c4) = 3;
}
#pragma opt_propagation on
extern "C" void fn_803F32E8(u8* p) {
    *(s32*)(p + 0x210) = 0;
    *(s16*)(p + 0x240) = 0;
    *(s32*)(p + 0x1d0) = 5;
    *(s32*)(p + 0x1c8) = *(s32*)(p + 0x1c4);
    *(s32*)(p + 0x1c4) = 2;
}

extern "C" void fn_803F3310(u8* p) {
    *(s32*)(p + 0x1c8) = *(s32*)(p + 0x1c4);
    *(s32*)(p + 0x1c4) = 1;
}

// Reset the menu panes to their starting offsets and save the previous state.
extern "C" void DataMenu_ResetPanePositions(u8* menu) {
    *(f32*)(menu + 0x110) = lbl_80543770;
    (*(J2DPane**)(menu + 4))->search('Pmbabb07')->move(
        *(f32*)(menu + 0x108), *(f32*)(menu + 0x10c) + *(f32*)(menu + 0x110));
    *(f32*)(menu + 0x114) = lbl_80543768;
    PaneState_MoveFromCenter(*(void**)(menu + 0x74), lbl_8054372C, *(f32*)(menu + 0x114));
    *(f32*)(menu + 0x130) = lbl_80543774;
    (*(J2DPane**)(menu + 4))->search('Pnopb08')->move(
        *(f32*)(menu + 0x118) + *(f32*)(menu + 0x130), *(f32*)(menu + 0x124));
    *(f32*)(menu + 0x134) = lbl_80543774;
    (*(J2DPane**)(menu + 4))->search('Pnopb12')->move(
        *(f32*)(menu + 0x11c) + *(f32*)(menu + 0x134), *(f32*)(menu + 0x128));
    *(f32*)(menu + 0x138) = lbl_80543774;
    (*(J2DPane**)(menu + 4))->search('Pnopb16')->move(
        *(f32*)(menu + 0x120) + *(f32*)(menu + 0x138), *(f32*)(menu + 0x12c));
    *(f32*)(menu + 0x144) = lbl_80543778;
    (*(J2DPane**)(menu + 4))->search('Ndata02')->move(
        *(f32*)(menu + 0x13c) + *(f32*)(menu + 0x144), *(f32*)(menu + 0x140));
    *(f32*)(menu + 0x158) = lbl_80543778;
    (*(J2DPane**)(menu + 4))->search('Ndata05')->move(
        *(f32*)(menu + 0x148) + *(f32*)(menu + 0x158), *(f32*)(menu + 0x14c));
    (*(J2DPane**)(menu + 4))->search('Ndata07')->move(
        *(f32*)(menu + 0x150) + *(f32*)(menu + 0x158), *(f32*)(menu + 0x154));
    *(s32*)(menu + 0x210) = 0;
    *(s32*)(menu + 0x1d0) = 0;
    *(s16*)(menu + 0x240) = 0;
    *(s32*)(menu + 0x1c8) = *(s32*)(menu + 0x1c4);
    *(s32*)(menu + 0x1c4) = 0;
}

extern "C" void fn_803F358C(u8* p) {
    fn_80436668(*(void**)(p + 0x58));
}

extern const f32 lbl_80543780;
extern "C" void* getBounds__7J2DPaneFv(void* p);
#pragma opt_propagation off
/* Draw handler for menu states 10-11: for each of the four player rows, pulses the row's
   panes' alpha (a 60-frame ease in/out), bounces the row's label, then draws the screen. */
extern "C" void fn_803F35B0(u8* menu) {
    u8* row;
    u64* labelTag = (u64*)((u8*)lbl_80478A60 + MENU_SLOT_OFFSET(0x978));
    u64* nameTag = (u64*)((u8*)lbl_80478A60 + MENU_SLOT_OFFSET(0x998));
    u64* iconTag = (u64*)((u8*)lbl_80478A60 + MENU_SLOT_OFFSET(0x9b8));
    u8* bounceTimer;
    s32 i;
    s32 k;
    s32 frame;
    f32 fade;
    f32 bounce;
    f32 square;
    J2DPane* pane;
    i = 0;
    row = menu;
    bounceTimer = menu;
    for (; i < 4; i++, row += 4, labelTag++, nameTag++, iconTag++, bounceTimer += 2) {

    frame = *(s32*)(row + 0x1d0);
    if (frame < 30) {
        square = frame * frame;
        fade = square / 900.0f;
    } else {
        frame -= 30;
        f32 one = 1.0f;
        square = frame * frame;
        fade = one - square / 900.0f;
    }
        if (i <= *(s32*)(menu + 0x1ac) + 1) {
            if (*(s32*)(row + 0x1b0) < 4) {
                pane = (*(J2DPane**)(menu + 0x10))->search(*labelTag);
                ((Tu803FVObj*)pane)->v9((s32)(160.0f * fade)); /* alpha */
            }
            if (*(s32*)(row + 0x1b0) == 3) {
                pane = (*(J2DPane**)(menu + 0x10))->search(*nameTag);
                ((Tu803FVObj*)pane)->v9((s32)(fade * (f32)menu[0x25a]));
                pane = (*(J2DPane**)(menu + 0x10))->search(*iconTag);
                ((Tu803FVObj*)pane)->v9((s32)(fade * (f32)menu[0x25a]));
            }
        }
            if (*(s32*)(menu + 0x1c4) != 0xa) {
                /* a 10-frame hop, highest (5 units) halfway */
                k = *(s16*)(bounceTimer + 0x240);
                k = k < 5 ? k : 10 - k;
                bounce = (5.0f * (f32)(k * k)) / 25.0f;
                pane = (*(J2DPane**)(menu + 0x10))->search(*nameTag);
                fade = ((f32*)getBounds__7J2DPaneFv(pane))[0];
                pane = (*(J2DPane**)(menu + 0x10))->search(*nameTag);
                pane->move(fade, *(f32*)(menu + 0x1a0) + bounce);
                if (*(s32*)(row + 0x1b0) >= 3) {
                    PaneState_MoveFromCenter(*(void**)(row + 0x64), 0.0f, bounce);
                }
            }
    }
    draw__9J2DScreenFffPC14J2DGrafContext(*(void**)(menu + 0x10), 0.0f, 0.0f, *(void**)((u8*)gGraphicsMgr + 0x10));
    fn_80440EE8(lbl_8053AED8);
}
#pragma opt_propagation reset
extern "C" void fn_8013B414(void* p, f32* box, s32 n);
extern "C" void fn_803F38A4(u8* p) {
    s32 state = *(s32*)(p + 0x1c4);
    f32 f2;
    f32 alpha;
    f32 off;
    f32 t;
    s32 n;
    if (state != 9) {
        if (*(s32*)(p + 0x1d0) < 0x1e) {
            f2 = MenuSquare803F(*(s32*)(p + 0x1d0)) / lbl_8054377C;
        } else {
            f2 = lbl_80543730 - MenuSquare803F(*(s32*)(p + 0x1d0) - 0x1e) / lbl_8054377C;
        }
        alpha = f2 * (f32)*(u8*)(p + 0x259);
    } else if (*(s32*)(p + 0x1cc) == 0) {
        alpha = lbl_8054372C;
    } else {
        if (*(s32*)(p + 0x1d0) < 0xf) {
            f2 = MenuSquare803F(*(s32*)(p + 0x1d0)) / lbl_8054378C;
        } else {
            f2 = lbl_80543730 - MenuSquare803F(*(s32*)(p + 0x1d0) - 0xf) / lbl_8054378C;
        }
        alpha = lbl_80543790 * f2;
    }
    if (state == 8 || (state == 9 && *(s32*)(p + 0x1cc) != 0 && *(s16*)(p + 0x240) <= 10)) {
        n = *(s16*)(p + 0x240);
        if (n < 5) {
            n = *(s16*)(p + 0x240);
        } else {
            n = 10 - n;
        }
    } else {
        n = 0;
    }
    off = lbl_80543784 * MenuSquare803F(n) / lbl_80543788;
    if (*(s32*)(p + 0x1a8) == 0) {
        t = (*(J2DPane**)(p + 0xc))->search(0x0050737461623034ULL)->getBounds()->i.x;
        (*(J2DPane**)(p + 0xc))->search(0x0050737461623034ULL)->move(t, *(f32*)(p + 0xfc) + off);
        t = (*(J2DPane**)(p + 0xc))->search(0x005068616e623034ULL)->getBounds()->i.x;
        (*(J2DPane**)(p + 0xc))->search(0x005068616e623034ULL)->move(t, *(f32*)(p + 0x100));
        t = (*(J2DPane**)(p + 0xc))->search(0x0000507275623034ULL)->getBounds()->i.x;
        (*(J2DPane**)(p + 0xc))->search(0x0000507275623034ULL)->move(t, *(f32*)(p + 0x104));
        t = (*(J2DPane**)(p + 0xc))->search(0x50736375726f3032ULL)->getBounds()->i.x;
        (*(J2DPane**)(p + 0xc))->search(0x50736375726f3032ULL)->move(t, *(f32*)(p + 0xf8) + off);
    } else if (*(s32*)(p + 0x1a8) == 1) {
        t = (*(J2DPane**)(p + 0xc))->search(0x0050737461623034ULL)->getBounds()->i.x;
        (*(J2DPane**)(p + 0xc))->search(0x0050737461623034ULL)->move(t, *(f32*)(p + 0xfc));
        t = (*(J2DPane**)(p + 0xc))->search(0x005068616e623034ULL)->getBounds()->i.x;
        (*(J2DPane**)(p + 0xc))->search(0x005068616e623034ULL)->move(t, *(f32*)(p + 0x100) + off);
        t = (*(J2DPane**)(p + 0xc))->search(0x0000507275623034ULL)->getBounds()->i.x;
        (*(J2DPane**)(p + 0xc))->search(0x0000507275623034ULL)->move(t, *(f32*)(p + 0x104));
        t = (*(J2DPane**)(p + 0xc))->search(0x0050737461623034ULL)->getBounds()->i.y;
        off = (*(f32*)(p + 0xf8) + (*(J2DPane**)(p + 0xc))->search(0x005068616e623034ULL)->getBounds()->i.y) - t;
        t = (*(J2DPane**)(p + 0xc))->search(0x50736375726f3032ULL)->getBounds()->i.x;
        (*(J2DPane**)(p + 0xc))->search(0x50736375726f3032ULL)->move(t, off);
    } else {
        t = (*(J2DPane**)(p + 0xc))->search(0x0050737461623034ULL)->getBounds()->i.x;
        (*(J2DPane**)(p + 0xc))->search(0x0050737461623034ULL)->move(t, *(f32*)(p + 0xfc));
        t = (*(J2DPane**)(p + 0xc))->search(0x005068616e623034ULL)->getBounds()->i.x;
        (*(J2DPane**)(p + 0xc))->search(0x005068616e623034ULL)->move(t, *(f32*)(p + 0x100));
        t = (*(J2DPane**)(p + 0xc))->search(0x0000507275623034ULL)->getBounds()->i.x;
        (*(J2DPane**)(p + 0xc))->search(0x0000507275623034ULL)->move(t, *(f32*)(p + 0x104) + off);
        t = (*(J2DPane**)(p + 0xc))->search(0x0050737461623034ULL)->getBounds()->i.y;
        t = (*(f32*)(p + 0xf8) + (*(J2DPane**)(p + 0xc))->search(0x0000507275623034ULL)->getBounds()->i.y) - t;
        off = (*(J2DPane**)(p + 0xc))->search(0x50736375726f3032ULL)->getBounds()->i.x;
        (*(J2DPane**)(p + 0xc))->search(0x50736375726f3032ULL)->move(off, t);
    }
    (*(J2DPane**)(p + 0xc))->search(0x50736375726f3031ULL)->setAlpha((u8)alpha);
    (*(J2DPane**)(p + 0xc))->search(0x50736375726f3032ULL)->setAlpha((u8)alpha);
    draw__9J2DScreenFffPC14J2DGrafContext(*(void**)(p + 0xc), lbl_8054372C, lbl_8054372C, ((void**)gGraphicsMgr)[4]);
    {
        f32 box[4];
        box[0] = lbl_8054372C;
        box[1] = lbl_8054372C;
        box[2] = lbl_8054371C;
        box[3] = lbl_80543724;
        fn_8013B414(gGraphicsMgr, box, 1);
    }
    fn_803F0A54(p);
    fn_80440EE8(lbl_8053AED8);
}

extern "C" u8 fn_8030A388(void*,s32);
extern "C" s32 PlayerIndexToPadChannel(s32);
extern "C" void Graphics_SetOrthoPort(void*);
extern "C" void fn_804316EC(void*);
extern const f32 lbl_80543758,lbl_80543794,lbl_80543798,lbl_8054379C,lbl_805437A8;
static inline u8 MenuEnabled803F(s32 i) { return (gGameContext[0x82] & (u8)(1 << (i + 4))) != 0; }
static inline s16 MenuNext803F(s16 old,s32 count) {
    s16 next=old;
    for(s32 i=0;i<=count;i++) {
        next++;
        if(next>count)next=0;
        if(!(gGameContext[0x82]&(u8)(1<<(next+4))))return next;
        if(next==old)return -1;
    }
    return -1;
}
static inline void MenuRestore803F(u8* p,const u64* a,const u64* b,const u64* c) {
    ((Tu803FVObj*)(*(J2DPane**)(p+8))->search(*a))->v9(p[0x253]);
    ((Tu803FVObj*)(*(J2DPane**)(p+8))->search(*b))->v9(p[0x254]);
    ((Tu803FVObj*)(*(J2DPane**)(p+8))->search(*c))->v9(p[0x255]);
}
struct MenuFrameValue803F {s32 frame;};
struct MenuCounters803F {u8 _00[0x220];s32 frame220;u8 _224[0xc];s32 frame230;};
struct MenuFrame803F {u8 _00[0x220];MenuFrameValue803F frame220[4];MenuFrameValue803F frame230[4];};
static inline void MenuMove803F(J2DPane* screen,u64 tag,f32 x,f32 y) {screen->search(tag)->move(x,y);}

#pragma opt_common_subs off
#pragma opt_propagation off
#pragma opt_lifetimes off
extern "C" void fn_803F4120(void* param_1) {
    u8* p=(u8*)param_1;
    JGeometry::TVec3f pos;
    JGeometry::TBox2f box;
    {
    u8* q=p;
    const u64* a=sSlotPadShadeTags803F;
    const u64* b=sSlotGbaShadeTags803F;
    const u64* c=sSlotGbaTags803F;
    const u64* d=sSlotPadTags803F;
    s32 mask;
    s32 i;
    for(i=0;i<4;i++,q+=4,a++,b++,c++,d++) {
        mask=1<<(i+4);
        if(MenuEnabled803F(i)&1) {
            s32 v=*(s32*)(q+0x210);
            s32 alpha;
            if(v==0) {p[0x25b]&=~(1<<i);alpha=0;}
            else if(v<36) alpha=150.0f*((f32)(v*v)/1296.0f);
            else {
                if(*(s16*)(p+0x248)==0) p[0x25b]|=1<<i;
                if(p[0x25b]&(1<<i)) {
                    s16 t=*(s16*)(p+0x248);
                    if(t<50) alpha=105.0f*((f32)(t*t)/2500.0f)+150.0f;
                    else {s32 n=50-(t-50);f32 rate=(f32)(n*n)/2500.0f;alpha=105.0f*rate+150.0f;}
                } else alpha=150;
            }
            ((Tu803FVObj*)(*(J2DPane**)(p+8))->search(*a))->v9(alpha);
            if(p[0x25b]&mask) {p[0x25b]&=~mask;MenuRestore803F(p,b,c,d);}
        } else {
            ((Tu803FVObj*)(*(J2DPane**)(p+8))->search(*a))->v9(0);
            if(fn_8030A388(gPadState,PlayerIndexToPadChannel(i))) {
                if(!(p[0x25b]&mask)&&*(s16*)(p+0x24a)==50) p[0x25b]|=mask;
                if(p[0x25b]&mask) {
                    s16 t=*(s16*)(p+0x24a);
                    f32 fade;
                    if(t<50) fade=(f32)(t*t)/2500.0f;
                    else {s32 n=50-(t-50);f32 rate=(f32)(n*n)/2500.0f;fade=rate;}
                    ((Tu803FVObj*)(*(J2DPane**)(p+8))->search(*b))->v9((f32)p[0x253]*fade);
                    ((Tu803FVObj*)(*(J2DPane**)(p+8))->search(*c))->v9((f32)p[0x254]*fade);
                    ((Tu803FVObj*)(*(J2DPane**)(p+8))->search(*d))->v9((f32)p[0x255]*fade);
                }
            } else if(p[0x25b]&mask) {p[0x25b]&=~mask;MenuRestore803F(p,b,c,d);}
        }
    }
    }
    draw__9J2DScreenFffPC14J2DGrafContext(*(void**)(p+8),0.0f,0.0f,((void**)gGraphicsMgr)[4]);
    if(*(s32*)(p+0x1c4)!=3) {
        if(*(s32*)(p+0x220)==0&&*(s32*)(p+0x224)==0&&*(s32*)(p+0x228)==0&&*(s32*)(p+0x22c)==0) {
            *(s16*)(p+0x24e)=MenuNext803F(*(s16*)(p+0x24e),*(s32*)(p+0x1ac)+1);
            if(*(s16*)(p+0x24e)!=-1) (*(s32(*)[4])(p+0x220))[*(s16*)(p+0x24e)]++;
        }
        if(*(s32*)(p+0x230)==0&&*(s32*)(p+0x234)==0&&*(s32*)(p+0x238)==0&&*(s32*)(p+0x23c)==0) {
            *(s16*)(p+0x250)=MenuNext803F(*(s16*)(p+0x250),*(s32*)(p+0x1ac)+1);
            if(*(s16*)(p+0x250)!=-1) (*(s32(*)[4])(p+0x230))[*(s16*)(p+0x250)]++;
        }
    }
    {
    u8* q=p;
    const u64* a=sSlotArrowTags803F;
    const u64* b=sSlotDataTags803F;
    const u64* c=sSlotCursorTags803F[0];
    s32 i;
    for(i=0;i<=*(s32*)(p+0x1ac)+1;q+=4,a++,b++,c+=4,i++) {

        if(*(s32*)(q+0x220)!=0) {
            ++*(s32*)(q+0x220);
            if(*(s32*)(q+0x220)>=*(s16*)(*(u8**)(q+0x38)+6)) *(s32*)(q+0x220)=0;
            *(f32*)(*(u8**)(q+0x38)+8)=(f32)*(s32*)(q+0x220);
            (*(J2DPane**)(q+0x18))->search(0x4e554c4c5f303031ULL)->animationTransform();
            if(i==*(s16*)(p+0x24e) && *(s32*)(q+0x220)==*(s16*)(*(u8**)(q+0x38)+6)-10) {
                s16 old=*(s16*)(p+0x24e);
                s16 next=MenuNext803F(old,*(s32*)(p+0x1ac)+1);
                if(next!=-1 && old!=next) {
                    *(s16*)(p+0x24e)=next;
                    u8* r=p+next*4;
                    ((MenuFrame803F*)r)->frame220[0].frame++;
                    *(f32*)(*(u8**)(q+0x38)+8)=(f32)*(s32*)(r+0x220);
                    (*(J2DPane**)(r+0x18))->search(0x4e554c4c5f303031ULL)->animationTransform();
                }
            }
        }

        if(*(s32*)(q+0x230)!=0) {
            ++*(s32*)(q+0x230);
            if(*(s32*)(q+0x230)>=*(s16*)(*(u8**)(q+0x48)+6)) *(s32*)(q+0x230)=0;
            *(f32*)(*(u8**)(q+0x48)+8)=(f32)*(s32*)(q+0x230);
            (*(J2DPane**)(q+0x28))->search(0x4e64617461793030ULL)->animationTransform();
            if(i==*(s16*)(p+0x250) && *(s32*)(q+0x230)==*(s16*)(*(u8**)(q+0x48)+6)-10) {
                s16 old=*(s16*)(p+0x250);
                s16 next=MenuNext803F(old,*(s32*)(p+0x1ac)+1);
                if(next!=-1 && old!=next) {
                    *(s16*)(p+0x250)=next;
                    u8* r=p+next*4;
                    ((MenuFrame803F*)r)->frame230[0].frame++;
                    *(f32*)(*(u8**)(q+0x48)+8)=(f32)*(s32*)(r+0x230);
                    (*(J2DPane**)(r+0x28))->search(0x4e64617461793030ULL)->animationTransform();
                }
            }
        }


        f32 size=(*(J2DPane**)(q+0x18))->search(0x4e554c4c5f303031ULL)->getWidth();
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
        if(*(s32*)(p+0x1c4)!=3 && !(gGameContext[0x82]&(u8)(1<<(i+4))))
            draw__9J2DScreenFffPC14J2DGrafContext(*(void**)(q+0x18),0.0f,0.0f,((void**)gGraphicsMgr)[4]);
    }
    }
    box.set(0.0f,0.0f,224.0f,168.0f);
    fn_8013B414(gGraphicsMgr,&box.i.x,1);
    u8* row=p;
    const u64* a=sSlotLinkTags803F;
    const u64* b=sPlayerTags803F[0];
    u8* q=p;
    s32 i;
    for(i=0;i<4;i++,a++,b+=9,row+=9,q+=4) {
        DrawRec rec;
        rec.ids[7]=i+12;
        rec.b26=0;
        J2DPane* pane=(*(J2DPane**)(p+8))->search(*a);
        f32 paneSize=pane->getWidth();
        pane=(*(J2DPane**)(p+8))->search(*a);
        pos.x=224.0f*(paneSize/2.0f+*(f32*)((u8*)pane+0x30))/(f32)(s32)*(u16*)(*(u8**)(sManager__8JUTVideo+4)+4);
        pane=(*(J2DPane**)(p+8))->search(*a);
        paneSize=pane->getHeight();
        pane=(*(J2DPane**)(p+8))->search(*a);
        pos.y=168.0f*(8.0f+(paneSize/2.0f+*(f32*)((u8*)pane+0x34)))/(f32)(s32)*(u16*)(*(u8**)(sManager__8JUTVideo+4)+6);
        pos.z=0.0f;
        u8 alpha=((u8*)(*(J2DPane**)(p+8))->search(*b))[0xb2];
        f32 ratio=(f32)alpha/(f32)row[0x2ee];
        if(!(gGameContext[0x82]&(u8)(1<<(i+4)))||*(s32*)(q+0x210)==0) {
            if(i>*(s32*)(p+0x1ac)+1) {
                ((u8*)&rec.w10)[0]=0x80;((u8*)&rec.w10)[1]=0x80;((u8*)&rec.w10)[2]=0x80;
                ((u8*)&rec.w10)[3]=(u8)(128.0f*ratio);
            } else ((u8*)&rec.w10)[3]=(u8)(255.0f*ratio);
            MenuDrawLink803F(pos,0x10,rec);
        } else {
            s32 v=*(s32*)(q+0x210);
            ((u8*)&rec.w10)[3]=(u8)(255.0f*ratio);
            if(v<=10) MenuDrawLink803F(pos,0xdb,rec);
            else if(v<=36) MenuDrawLink803F(pos,(v-10)/2+0xdb,rec);
            else if(v<100) MenuDrawLink803F(pos,0xe8,rec);
            else MenuDrawLink803F(pos,sPaneGroups803F[v-100]+0x10,rec);
        }
    }
    Graphics_SetOrthoPort(gGraphicsMgr);
    if(*(s32*)(p+0x1c4)==6) fn_804316EC(gMsgWindow);
    fn_80440EE8(lbl_8053AED8);
}
#pragma opt_lifetimes reset
#pragma opt_propagation reset
#pragma opt_common_subs reset
// Draw the menu with a bouncing selection and pulsing cursor and label.
extern "C" void fn_803F5410(u8* menu) {
    s32 state = *(s32*)(menu + 0x1c4);
    u8* tagTable = (u8*)lbl_80478A60;
    u8* rowData;
    f32 paneX;
    f32 cursorPosition;
    f32 bounceY;
    f32 nameAlpha;
    f32 cursorAlpha;
    f32 pulse;
    if (state != 2) {
        if (*(s32*)(menu + 0x1d0) < 0x1e) {
            pulse = MenuSquare803F(*(s32*)(menu + 0x1d0)) / lbl_8054377C;
        } else {
            pulse = lbl_80543730 - MenuSquare803F(*(s32*)(menu + 0x1d0) - 0x1e) / lbl_8054377C;
        }
        cursorAlpha = pulse * (f32)*(u8*)(menu + 0x258);
    } else {
        if (*(s32*)(menu + 0x1d0) < 0xf) {
            pulse = MenuSquare803F(*(s32*)(menu + 0x1d0)) / lbl_8054378C;
        } else {
            pulse = lbl_80543730 - MenuSquare803F(*(s32*)(menu + 0x1d0) - 0xf) / lbl_8054378C;
        }
        cursorAlpha = lbl_80543790 * pulse;
    }
    s32 bounceFrame;
    if (state == 1 || (state == 2 && *(s16*)(menu + 0x240) <= 10)) {
        bounceFrame = *(s16*)(menu + 0x240);
        if (bounceFrame < 5) { bounceFrame = *(s16*)(menu + 0x240); } else { bounceFrame = 10 - bounceFrame; }
    } else {
        bounceFrame = 0;
    }
    nameAlpha = lbl_805437AC * pulse;
    bounceY = lbl_80543784 * MenuSquare803F(bounceFrame) / lbl_80543788;
    rowData = menu;
    const u64* rowTags = MENU_SLOT_TAGS(tagTable, 0xe60);
    const u64* normalTags = MENU_SLOT_TAGS(tagTable, 0xe78);
    const u64* selectedTags = MENU_SLOT_TAGS(tagTable, 0xe90);
    for (s32 i = 0; i < 3; i++, rowData += 4, rowTags++, normalTags++, selectedTags++) {
        if (i == *(s32*)(menu + 0x1ac)) {
            paneX = ((J2DPane*)*(void**)(menu + 4))->search(*rowTags)->getBounds()->i.x;
            ((J2DPane*)*(void**)(menu + 4))->search(*rowTags)->move(paneX, *(f32*)(rowData + 0x124) + bounceY);
            if (i == 0) {
                cursorPosition = ((J2DPane*)*(void**)(menu + 4))->search(0x50736375726f3032ULL)->getBounds()->i.x;
                ((J2DPane*)*(void**)(menu + 4))->search(0x50736375726f3032ULL)->move(cursorPosition, *(f32*)(menu + 0xf0) + bounceY);
            } else {
                cursorPosition = ((J2DPane*)*(void**)(menu + 4))->search(*MENU_SLOT_TAGS(tagTable, 0xe60))->getBounds()->i.y;
                f32 selectedY = ((J2DPane*)*(void**)(menu + 4))->search(*rowTags)->getBounds()->i.y;
                cursorPosition = (*(f32*)(menu + 0xf0) + selectedY) - cursorPosition;
                paneX = ((J2DPane*)*(void**)(menu + 4))->search(0x50736375726f3032ULL)->getBounds()->i.x;
                ((J2DPane*)*(void**)(menu + 4))->search(0x50736375726f3032ULL)->move(paneX, cursorPosition);
            }
            ((J2DPane*)*(void**)(menu + 4))->search(*normalTags)->hide();
            ((J2DPane*)*(void**)(menu + 4))->search(*selectedTags)->show();
            ((J2DPane*)*(void**)(menu + 4))->search(*selectedTags)->setAlpha((u8)nameAlpha);
        } else {
            paneX = ((J2DPane*)*(void**)(menu + 4))->search(*rowTags)->getBounds()->i.x;
            ((J2DPane*)*(void**)(menu + 4))->search(*rowTags)->move(paneX, *(f32*)(rowData + 0x124));
            ((J2DPane*)*(void**)(menu + 4))->search(*normalTags)->show();
            ((J2DPane*)*(void**)(menu + 4))->search(*selectedTags)->hide();
        }
    }
    ((J2DPane*)*(void**)(menu + 4))->search(0x50736375726f3031ULL)->setAlpha((u8)cursorAlpha);
    ((J2DPane*)*(void**)(menu + 4))->search(0x50736375726f3032ULL)->setAlpha((u8)cursorAlpha);
    draw__9J2DScreenFffPC14J2DGrafContext(*(void**)(menu + 4), lbl_8054372C, lbl_8054372C, ((void**)gGraphicsMgr)[4]);
    fn_80440EE8(lbl_8053AED8);
}
#pragma opt_lifetimes reset
extern "C" void fn_803F59A0(u8* p) {
    if (fn_804366B8(*(void**)(p + 0x58))) {
        if (p[0x25e] == 0) {
            *(s32*)(p + 0x1cc) = 7;
            p[0x25e] = 1;
        }
        *(s32*)(p + 0x1a8) = 0;
        PlayMenuSound(gSoundMgr, 0xb, -1);
    }
}

extern "C" u32 Pad_GetTriggeredButtons(void*, s32, s32);
extern "C" u32 fn_80309D48(void*, s32, s32);
extern "C" void fn_804034D4(s32, s32);
extern "C" void fn_80403494(s32, s32);
extern "C" void fn_80403454(s32, s32);


#define MENU_ALL_READY_803F(p) \
    (*(s32*)((p) + 0x1b0) == 4 && *(s32*)((p) + 0x1b4) == 4 && *(s32*)((p) + 0x1b8) == 4 && \
     *(s32*)((p) + 0x1bc) == 4)

extern "C" void fn_803F5A0C(u8* this_) {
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
    const u64* x58;
    const u64* x78;
    const u64* x18;
    const u64* x38;
    const u64* d8;
    const u64* f8;
    u8* p = this_;
    u8* base = (u8*)lbl_80478A60;
    const u64* tagA = MENU_SLOT_TAGS(base, 0x958);
    const u64* tagB = MENU_SLOT_TAGS(base, 0x978);
    const u64* tagC = MENU_SLOT_TAGS(base, 0x998);
    const u64* rowA;
    const u64* rowB;
    const u64* rowC;
    const u64* rowD;
    s32 i;

    for (i = 0, r = this_, q = this_, a = MENU_SLOT_TAGS(base, 0x958), b = MENU_SLOT_TAGS(base, 0x978),
        c = MENU_SLOT_TAGS(base, 0x998), x58 = MENU_SLOT_TAGS(base, 0xa58), x78 = MENU_SLOT_TAGS(base, 0xa78),
        x18 = MENU_SLOT_TAGS(base, 0xa18), x38 = MENU_SLOT_TAGS(base, 0xa38), d8 = MENU_SLOT_TAGS(base, 0x9d8),
        f8 = MENU_SLOT_TAGS(base, 0x9f8), rowA = MENU_SLOT_TAGS(base, 0xb60), rowB = MENU_SLOT_TAGS(base, 0xc20),
        rowC = MENU_SLOT_TAGS(base, 0xce0), rowD = MENU_SLOT_TAGS(base, 0xda0);
         i < 4; i++, r += 2, q += 4, x58++, a++, b++, x78++, c++, d8++, f8++, x18++, x38++, rowA += 6, rowB += 6,
        rowC += 6, rowD += 6) {
        s32 t = *(s16*)(r + 0x240);
        if (t != 0) {
            *(s16*)(r + 0x240) = t + 1;
            if (*(s16*)(r + 0x240) >= 10) {
                *(s16*)(r + 0x240) = 0;
            }
        }
        if (i <= *(s32*)(p + 0x1ac) + 1) {
            if (Pad_GetTriggeredButtons(gPadState, PlayerIndexToPadChannel(i), 0x1000)) {
                if (MENU_ALL_READY_803F(p)) {
                    *(s32*)(p + 0x1a8) = 0;
                    for (s32 k = 0; k < 4; k++) {
                        if (k <= *(s32*)(p + 0x1ac)) {
                            *(s16*)(p + 0x240 + k * 2) = 1;
                        }
                    }
                    if (p[0x25e] == 0) {
                        *(s32*)(p + 0x1cc) = 7;
                        p[0x25e] = 1;
                    }
                } else {
                    for (j = 0; j < 4; j++, tagA++, tagB++, tagC++) {
                        if (*(s32*)(p + 0x1b0 + j * 4) != 4) {
                            fn_804034D4(j, *(s32*)(p + 0x1e0 + j * 4));
                            fn_80403494(j, *(s32*)(p + 0x1f0 + j * 4));
                            fn_80403454(j, *(s32*)(p + 0x200 + j * 4));
                            *(s32*)(p + 0x1b0 + j * 4) = 4;
                            *(s16*)(p + 0x240 + j * 2) = 1;
                            *(s32*)(p + 0x1d0 + j * 4) = 0x1e;
                            MenuCursorAt803F(p, j, p + j * 4, tagA, tagB, tagC);
                        }
                    }
                }
                PlayMenuSound(gSoundMgr, 0xb, -1);
                return;
            }
            if (Pad_GetTriggeredButtons(gPadState, PlayerIndexToPadChannel(i), 0x100)) {
                if (MENU_ALL_READY_803F(p)) {
                    *(s32*)(p + 0x1a8) = 0;
                    for (s32 k = 0; k < 4; k++) {
                        if (k <= *(s32*)(p + 0x1ac)) {
                            *(s16*)(p + 0x240 + k * 2) = 1;
                        }
                    }
                    if (p[0x25e] == 0) {
                        *(s32*)(p + 0x1cc) = 7;
                        p[0x25e] = 1;
                    }
                    PlayMenuSound(gSoundMgr, 0xb, -1);
                } else if (*(s32*)(q + 0x1b0) == 3) {
                    fn_804034D4(i, *(s32*)(q + 0x1e0));
                    fn_80403494(i, *(s32*)(q + 0x1f0));
                    fn_80403454(i, *(s32*)(q + 0x200));
                    *(s32*)(q + 0x1b0) = 4;
                    *(s16*)(r + 0x240) = 1;
                    *(s32*)(q + 0x1d0) = 0x1e;
                    MenuCursorAt803F(p, i, q, a, b, c);
                    PlayMenuSound(gSoundMgr, 0xb, -1);
                    if (MENU_ALL_READY_803F(p)) {
                        *(s32*)(p + 0x1a8) = 0;
                        for (s32 k = 0; k < 4; k++) {
                            if (k <= *(s32*)(p + 0x1ac) + 1) {
                                *(s16*)(p + 0x240 + k * 2) = 1;
                            }
                        }
                        if (p[0x25e] == 0) {
                            *(s32*)(p + 0x1cc) = 7;
                            p[0x25e] = 1;
                        }
                        return;
                    }
                } else if (*(s32*)(q + 0x1b0) < 3) {
                    switch (*(s32*)(q + 0x1b0)) {
                    case 0:
                        *(s32*)(q + 0x1e0) = *(s32*)(q + 0x1e0) + 1;
                        if (*(s32*)(q + 0x1e0) > 3) {
                            *(s32*)(q + 0x1e0) = 0;
                        }
                        n = fn_80403070(*(s32*)(q + 0x1e0));
                        MenuDigit803F(p, x58, x78, GetSharedArchiveResource(0x54494d47, lbl_804B0EE8[n / 100]));
                        MenuDigit803F(p, x18, x38, GetSharedArchiveResource(0x54494d47, lbl_804B0EE8[(n % 100) / 10]));
                        MenuDigit803F(p, d8, f8, GetSharedArchiveResource(0x54494d47, lbl_804B0EE8[n % 10]));
                        PlayMenuSound(gSoundMgr, 0x26, -1);
                        break;
                    case 1:
                        *(s32*)(q + 0x1f0) = *(s32*)(q + 0x1f0) + 1;
                        if (*(s32*)(q + 0x1f0) > 2) {
                            *(s32*)(q + 0x1f0) = 0;
                        }
                        rank = fn_8040305C(*(s32*)(q + 0x1f0)) - 1;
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
                        *(s32*)(q + 0x200) = *(s32*)(q + 0x200) + 1;
                        if (*(s32*)(q + 0x200) > 2) {
                            *(s32*)(q + 0x200) = 0;
                        }
                        PlayMenuSound(gSoundMgr, 0x26, -1);
                        break;
                    }
                }
            } else if (Pad_GetTriggeredButtons(gPadState, PlayerIndexToPadChannel(i), 0x200)) {
                PlayMenuSound(gSoundMgr, 0xc, -1);
                if (*(s32*)(q + 0x1b0) == 4) {
                    *(s32*)(q + 0x1b0) = 3;
                    *(s32*)(q + 0x1d0) = 0x1e;
                    MenuCursorAt803F(p, i, q, a, b, c);
                } else {
                    for (s32 k = 0; k < 4; k++) {
                        if (k <= *(s32*)(p + 0x1ac) && *(s32*)(p + 0x1b0 + k * 4) == 4) {
                            *(s16*)(p + 0x240 + k * 2) = 1;
                        }
                    }
                    if (p[0x25e] == 0) {
                        *(s32*)(p + 0x1cc) = 7;
                        p[0x25e] = 1;
                    }
                    return;
                }
            } else if (fn_80309D48(gPadState, PlayerIndexToPadChannel(i), 8)) {
                if (*(s32*)(q + 0x1b0) == 3) {
                    *(s32*)(q + 0x1b0) = 1;
                    *(s32*)(q + 0x1d0) = 0x1e;
                    MenuCursorAt803F(p, i, q, a, b, c);
                    PlayMenuSound(gSoundMgr, 0x26, -1);
                }
            } else if (fn_80309D48(gPadState, PlayerIndexToPadChannel(i), 4)) {
                if (*(s32*)(q + 0x1b0) == 1) {
                    *(s32*)(q + 0x1b0) = 3;
                    *(s32*)(q + 0x1d0) = 0x1e;
                    MenuCursorAt803F(p, i, q, a, b, c);
                    if (*(s32*)(q + 0x1b0) == 3) {
                        *(s16*)(r + 0x240) = 1;
                    }
                    PlayMenuSound(gSoundMgr, 0x26, -1);
                }
            }
        }
        *(s32*)(q + 0x1d0) = *(s32*)(q + 0x1d0) + 1;
        if (*(s32*)(q + 0x1d0) >= 0x3c) {
            *(s32*)(q + 0x1d0) = 0;
        }
    }
}

extern "C" u8 PaneState_SlideY(void* p, s32 a, f32 x, f32 y, s32 b);
extern "C" void fn_803F715C(u8* p) {
    s32 t;
    u8* q;
    u8 a;
    u8 b;
    u8 c;
    s32 i;

    a = 0;
    b = 0;
    c = 0;
    *(s16*)(p + 0x24c) = *(s16*)(p + 0x24c) + 1;
    if (*(s16*)(p + 0x24c) > 0) {
        a = PaneState_SlideY(*(void**)(p + 0x60), 0x16, -200.0f, 0.0f, 0);
    }
    if (*(s16*)(p + 0x24c) > 0x10) {
        b = PaneState_SlideY(*(void**)(p + 0x74), 0x18, -200.0f, 0.0f, 0);
    }
    q = p;
    i = 0;
    t = 4;
    for (; i < 4; i++, q += 4) {
        if (i <= *(s32*)(p + 0x1ac) + 1 && *(s16*)(p + 0x24c) > t) {
            c = PaneState_SlideY(*(void**)(q + 0x64), 0x12, 150.0f, 0.0f, 0);
        }
        t += 5;
    }
    if (a != 0 && b != 0 && c != 0) {
        *(s32*)(p + 0x1c8) = *(s32*)(p + 0x1c4);
        *(s32*)(p + 0x1c4) = 0xb;
    }
}

extern const f32 lbl_805437B0;
extern const f32 lbl_805437B4;
extern const f32 lbl_805437B8;
extern const f32 lbl_805437BC;
extern const f32 lbl_80543748;
#pragma opt_common_subs on
#pragma opt_propagation on
#pragma opt_lifetimes off
extern "C" void fn_803F726C(u8* p) {
    u8* base = (u8*)lbl_80478A60;
    f32 fade;
    f32 rate;
    f32 x;
    u64* tags;
    s32 k;

    if (*(s32*)(p + 0x1ac) != 2) {
        if (*(s32*)(p + 0x210) < 100) {
            *(s32*)(p + 0x210) = 0;
        } else if (*(s32*)(p + 0x210) < 112) {
            *(s32*)(p + 0x210) = *(s32*)(p + 0x210) + 1;
        } else if (*(s32*)(p + 0x210) < 212) {
            *(s32*)(p + 0x210) = 112;
        } else {
            *(s32*)(p + 0x210) = *(s32*)(p + 0x210) + 1;
            if (*(s32*)(p + 0x210) >= 224) {
                *(s32*)(p + 0x210) = 0;
            }
        }
    }

    (*(s16*)(p + 0x240))++;
    s32 titleTime = *(s16*)(p + 0x240);
    if (titleTime > 20) {
        if (titleTime < 28) {
            rate = MenuSquare803F(titleTime - 20) / 64.0f;
            *(f32*)(p + 0x164) = -200.0f * rate;
            fade = (f32)(8 - (*(s16*)(p + 0x240) - 20)) / 8.0f;
            if (fade < 0.0f) fade = 0.0f;
            else if (fade > 1.0f) fade = 1.0f;
            tu803F_setAlphas(p, (u64*)(base + MENU_PLAYER_OFFSET(0x5f0)), p + 0x312, 20, fade);
        } else {
            *(f32*)(p + 0x164) = -200.0f;
            tu803F_setAlphas(p, (u64*)(base + MENU_PLAYER_OFFSET(0x5f0)), p + 0x312, 20, 0.0f);
        }
    }
    s32 tabTime = *(s16*)(p + 0x240);
    if (tabTime > 0) {
        if (tabTime < 10) {
            x = MenuSquare803F(tabTime) / 100.0f;
            *(f32*)(p + 0x168) = -200.0f * x;
        } else {
            *(f32*)(p + 0x168) = -200.0f;
        }
    }
    s16 others[2];
    s16* row = others;
    s16* other = row;
    for (s32 i = 0; i < 3; i++) {
        if (i != *(s32*)(p + 0x1a8)) {
            *other++ = i;
        }
    }
    if (*(s32*)(p + 0x1cc) == 0) {
        tags = (u64*)(base + MENU_PLAYER_OFFSET(0x690));
        for (k = 0; k < 3; k++, tags += 5) {
            s32 rowTime = *(s16*)(p + 0x240);
            if (rowTime > (int)k * 10) {
                if (rowTime < k * 10 + 10) {
                    *(f32*)(p + 0x184 + k * 4) = MenuSlide803F(rowTime - (int)k * 10, 300.0f, 100.0f);
                    fade = (f32)(10 - (*(s16*)(p + 0x240) - k * 30)) / 10.0f;
                    if (fade < 0.0f) fade = 0.0f;
                    else if (fade > 1.0f) fade = 1.0f;
                    tu803F_setAlphas(p, tags, p + 0x326 + k * 5, 5, fade);
                } else {
                    *(f32*)(p + 0x184 + k * 4) = 300.0f;
                    tu803F_setAlphas(p, tags, p + 0x326 + k * 5, 5, 0.0f);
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
            s32 rowTime = *(s16*)(p + 0x240);
            if (rowTime > start) {
                if (rowTime < end) {
                    *(f32*)(p + 0x184 + *row * 4) = MenuSlide803F(rowTime - start, 300.0f, 100.0f);
                    s32 slot = *row;
                    fade = (f32)(10 - (*(s16*)(p + 0x240) - delay)) / 10.0f;
                    if (fade < 0.0f) fade = 0.0f;
                    else if (fade > 1.0f) fade = 1.0f;
                    alphas = p + slot * 5;
                    u64* tags = (u64*)(base + MENU_PLAYER_OFFSET(0x690));
                    tags += slot * 5;
                    for (s32 i = 0; i < 5; i++, alphas++, tags++) {
                        f32 alpha = alphas[0x326];
                        (*(J2DPane**)(p + 0xc))->search(*tags)->setAlpha((u8)(alpha * fade));
                    }
                } else {
                    s32 slot = *row;
                    *(f32*)(p + 0x184 + slot * 4) = 300.0f;
                    s32 i;
                    f32 hidden = 0.0f;
                    alphas = p + slot * 5;
                    tags = (u64*)(base + MENU_PLAYER_OFFSET(0x690));
                    tags += slot * 5;
                    struct H {
                        static inline void run(u8* p, u8*& a, u64*& t, f32 h) {
                            for (s32 i = 0; i < 5; i++, a++, t++) {
                                f32 alpha = a[0x326];
                                (*(J2DPane**)(p + 0xc))->search(*t)->setAlpha((u8)(alpha * h));
                            }
                        }
                    };
                    H::run(p, alphas, tags, hidden);
                }
            }
        }
        s32 rowTime = *(s16*)(p + 0x240);
        if (rowTime > 15) {
            if (rowTime < 23) {
                rate = MenuSquare803F(rowTime - 15) / 64.0f;
                ((f32*)(p + 0x184))[*(s32*)(p + 0x1a8)] = 300.0f * rate;
                s32 slot = *(s32*)(p + 0x1a8);
                fade = (f32)(8 - (*(s16*)(p + 0x240) - 15)) / 8.0f;
                if (fade < 0.0f) fade = 0.0f;
                else if (fade > 1.0f) fade = 1.0f;
                u8* alphas = p + slot * 5;
                u64* tags = (u64*)(base + MENU_PLAYER_OFFSET(0x690));
                tags += slot * 5;
                for (s32 i = 0; i < 5; i++, alphas++, tags++) {
                    f32 alpha = alphas[0x326];
                    (*(J2DPane**)(p + 0xc))->search(*tags)->setAlpha((u8)(alpha * fade));
                }
            } else {
                ((f32*)(p + 0x184))[*(s32*)(p + 0x1a8)] = 300.0f;
                s32 slot = *(s32*)(p + 0x1a8);
                f32 hidden = 0.0f;
                u8* alphas = p + slot * 5;
                u64* tags = (u64*)(base + MENU_PLAYER_OFFSET(0x690));
                tags += slot * 5;
                for (s32 i = 0; i < 5; i++, alphas++, tags++) {
                    f32 alpha = alphas[0x326];
                    (*(J2DPane**)(p + 0xc))->search(*tags)->setAlpha((u8)(alpha * hidden));
                }
            }
        }
    }
    s32 time = *(s16*)(p + 0x240);
    if (time > 15) {
        if (time < 23) {
            rate = MenuSquare803F(time - 15) / 64.0f;
            *(f32*)(p + 0x198) = -450.0f * rate;
            fade = (f32)(8 - (*(s16*)(p + 0x240) - 15)) / 8.0f;
            if (fade < 0.0f) fade = 0.0f;
            else if (fade > 1.0f) fade = 1.0f;
            tu803F_setAlphas(p, (u64*)(base + MENU_PLAYER_OFFSET(0x708)), p + 0x335, 26, fade);
        } else {
            *(f32*)(p + 0x198) = -450.0f;
            tu803F_setAlphas(p, (u64*)(base + MENU_PLAYER_OFFSET(0x708)), p + 0x335, 26, 0.0f);
        }
    }
    if (*(s16*)(p + 0x240) >= 48) {
        if (*(s32*)(p + 0x1cc) == 0) {
            *(s32*)(p + 0x1c8) = *(s32*)(p + 0x1c4);
            *(s32*)(p + 0x1c4) = 13;
            *(s32*)(p + 0x350) = 6;
            u8* data = gGameSharedState;
            data[SHARED_FLAG_OFFSET(0x23e)] = 0;
            if (*(s32*)(p + 0x1ac) == 1 && *(s32*)(data + SHARED_STATE_OFFSET(0x64)) == -1) {
                union { u32 bits; f32 value; } random;
                u8* game = gGameContext;
                *(u32*)(game + GAME_RNG_SEED) = *(u32*)(game + GAME_RNG_SEED) * 0x19660d + 0x3c6ef35f;
                random.bits = (*(u32*)(game + GAME_RNG_SEED) >> 9) | 0x3f800000;
                s32 choice = (s32)(3.0f * (random.value - 1.0f));
                if (choice >= 3) choice = 2;
                *(s32*)(data + SHARED_STATE_OFFSET(0x64)) = choice;
            }
        } else if (*(s32*)(p + 0x1a8) == 0) {
            *(s32*)(p + 0x1c8) = *(s32*)(p + 0x1c4);
            *(s32*)(p + 0x1c4) = 13;
            *(s32*)(p + 0x350) = 6;
            u8* data = gGameSharedState;
            data[SHARED_FLAG_OFFSET(0x23e)] = 0;
            if (*(s32*)(p + 0x1ac) == 1 && *(s32*)(data + SHARED_STATE_OFFSET(0x64)) == -1) {
                union { u32 bits; f32 value; } random;
                u8* game = gGameContext;
                *(u32*)(game + GAME_RNG_SEED) = *(u32*)(game + GAME_RNG_SEED) * 0x19660d + 0x3c6ef35f;
                random.bits = (*(u32*)(game + GAME_RNG_SEED) >> 9) | 0x3f800000;
                s32 choice = (s32)(3.0f * (random.value - 1.0f));
                if (choice >= 3) choice = 2;
                *(s32*)(data + SHARED_STATE_OFFSET(0x64)) = choice;
            }
        } else if (*(s32*)(p + 0x1a8) == 1) {
            if (p[0x25e] == 0) {
                *(s32*)(p + 0x1cc) = 10;
                p[0x25e] = 1;
            }
        } else if (p[0x25e] == 0) {
            *(s32*)(p + 0x1cc) = 12;
            p[0x25e] = 1;
        }
        *(s16*)(p + 0x240) = 0;
    }
    ++*(s32*)(p + 0x1d0);
    if (*(s32*)(p + 0x1d0) >= 30) *(s32*)(p + 0x1d0) = 0;
    J2DPane* pane = (*(J2DPane**)(p + 0xc))->search(0x506d626162623037ULL);
    pane->move(*(f32*)(p + 0x15c), *(f32*)(p + 0x160) + *(f32*)(p + 0x164));
    PaneState_MoveFromCenter(*(void**)(p + 0x74), 0.0f, *(f32*)(p + 0x168));
    pane = (*(J2DPane**)(p + 0xc))->search(0x0050737461623034ULL);
    pane->move(*(f32*)(p + 0x16c) + *(f32*)(p + 0x184), *(f32*)(p + 0x178));
    pane = (*(J2DPane**)(p + 0xc))->search(0x005068616e623034ULL);
    pane->move(*(f32*)(p + 0x170) + *(f32*)(p + 0x188), *(f32*)(p + 0x17c));
    pane = (*(J2DPane**)(p + 0xc))->search(0x0000507275623034ULL);
    pane->move(*(f32*)(p + 0x174) + *(f32*)(p + 0x18c), *(f32*)(p + 0x180));
    pane = (*(J2DPane**)(p + 0xc))->search(0x506c69626b6b3033ULL);
    pane->move(*(f32*)(p + 0x190) + *(f32*)(p + 0x198), *(f32*)(p + 0x194));
    fade = (*(J2DPane**)(p + 0xc))->search(0x50736375726f3032ULL)->getBounds()->i.y;
    pane = (*(J2DPane**)(p + 0xc))->search(0x50736375726f3032ULL);
    pane->move(*(f32*)(p + 0xf4) + ((f32*)(p + 0x184))[*(s32*)(p + 0x1a8)], fade);
}
#pragma opt_lifetimes reset
#pragma opt_common_subs reset
#pragma fp_contract reset
// fn_803F2580's body, with the player index cleared first.
static inline void ResetPlayerSelection(u8* p) {
    s32 j;
    s32 i;
    s32 k;
    u8* b;

    *(s16*)(p + 0x240) = i = 0;
    *(s32*)(p + 0x1d0) = 5;
    if (*(s32*)(p + 0x1a8) == 0) {
        j = 0;
        for (k = 0; k < 4; k++) {
            if (i < *(s32*)(p + 0x1ac) + 2) {
                gGameContext[0x82] |= (u8)(1 << i);
                b = gGameContext;
                b[0x83] &= ~(u8)(3 << j);
                b[0x83] |= (u8)(1 << j);
            } else {
                gGameContext[0x82] &= ~(u8)(1 << i);
                gGameContext[0x83] &= ~(u8)(3 << j);
            }
            j += 2;
            i++;
        }
    }
    *(s32*)(p + 0x1c8) = *(s32*)(p + 0x1c4);
    *(s32*)(p + 0x1c4) = 9;
}

// Input for the three-option mode menu: bails out to the "connect controllers" handler
// when fewer GBAs are connected than players chosen; otherwise A/START confirms the
// highlighted option, B goes back, and up/down move the cursor (0x1a8) with wraparound.
// Also steps the cursor-bounce (0x240) and blink (0x210, 0x1d0) timers.
extern "C" void ModeMenu_HandleInput(u8* p) {
    s32 bounce = *(s16*)(p + 0x240);

    if (bounce != 0) {
        *(s16*)(p + 0x240) = bounce + 1;
        if (*(s16*)(p + 0x240) > 10) {
            *(s16*)(p + 0x240) = 0;
        }
    }
    *(s32*)(p + 0x210) = *(s32*)(p + 0x210) + 1;
    if (*(s32*)(p + 0x210) >= 30) {
        *(s32*)(p + 0x210) = 0;
    }
    if (*(s32*)(p + 0x1c0) != *(s32*)(p + 0x1ac) + 2) {
        *(u8*)(p + 0x25c) = 0xff;
        (((T803FC46C*)p)->*lbl_804B0BDC[3])();
    } else {
        u8* save = gGameSharedState;
        if (Pad_IsTriggered(gPadState, PAD_BUTTON_A | PAD_BUTTON_START, save[SHARED_FLAG_OFFSET(0x23d)] + 2) != 0) {
            if (*(s32*)(p + 0x1a8) < 3) {
                *(s32*)(p + 0x1cc) = 13;
                ResetPlayerSelection(p);
            }
            PlayMenuSound(gSoundMgr, 0xb, -1);
        } else if (Pad_IsTriggered(gPadState, PAD_BUTTON_B, save[SHARED_FLAG_OFFSET(0x23d)] + 2) != 0) {
            *(s32*)(p + 0x1cc) = 0;
            (((T803FC46C*)p)->*lbl_804B0BDC[9])();
            PlayMenuSound(gSoundMgr, 0xc, -1);
        } else if (Pad_IsRepeated(gPadState, PAD_BUTTON_DOWN, save[SHARED_FLAG_OFFSET(0x23d)] + 2) != 0) {
            *(s32*)(p + 0x1a8) = *(s32*)(p + 0x1a8) + 1;
            if (*(s32*)(p + 0x1a8) >= 3) {
                *(s32*)(p + 0x1a8) = 0;
            }
            *(s16*)(p + 0x240) = 1;
            *(s32*)(p + 0x1d0) = 30;
            PlayMenuSound(gSoundMgr, 0x26, -1);
        } else if (Pad_IsRepeated(gPadState, PAD_BUTTON_UP, save[SHARED_FLAG_OFFSET(0x23d)] + 2) != 0) {
            *(s32*)(p + 0x1a8) = *(s32*)(p + 0x1a8) - 1;
            if (*(s32*)(p + 0x1a8) < 0) {
                *(s32*)(p + 0x1a8) = 2;
            }
            *(s16*)(p + 0x240) = 1;
            *(s32*)(p + 0x1d0) = 30;
            PlayMenuSound(gSoundMgr, 0x26, -1);
        }
    }
    *(s32*)(p + 0x1d0) = *(s32*)(p + 0x1d0) + 1;
    if (*(s32*)(p + 0x1d0) >= 60) {
        *(s32*)(p + 0x1d0) = 0;
    }
}
#pragma opt_propagation reset
#pragma opt_lifetimes reset
extern const f32 lbl_805437B8;
extern const f32 lbl_805437BC;
extern const f32 lbl_805437C0;
extern const f32 lbl_805437C4;
#pragma opt_lifetimes off
extern "C" void fn_803F8354(u8* p) {
    u8* base = (u8*)lbl_80478A60;
    f32 fade;
    f32 rate;
    f32 x;
    (*(s16*)(p + 0x240))++;
    s32 titleTime = *(s16*)(p + 0x240);
    if (titleTime > 0) {
        if (titleTime < 25) {
            rate = MenuSquare803F(25 - titleTime) / 625.0f;
            *(f32*)(p + 0x164) = -200.0f * rate;
            fade = (f32)*(s16*)(p + 0x240) / 25.0f;
            if (fade < 0.0f) fade = 0.0f;
            else if (fade > 1.0f) fade = 1.0f;
            tu803F_setAlphas(p, (u64*)(base + MENU_PLAYER_OFFSET(0x5f0)), p + 0x312, 20, fade);
        } else {
            *(f32*)(p + 0x164) = 0.0f;
            tu803F_setAlphas(p, (u64*)(base + MENU_PLAYER_OFFSET(0x5f0)), p + 0x312, 20, 1.0f);
        }
    }
    s32 tabTime = *(s16*)(p + 0x240);
    if (tabTime > 25) {
        if (tabTime < 45) {
            x = MenuSquare803F(20 - (tabTime - 25)) / 400.0f;
            *(f32*)(p + 0x168) = -200.0f * x;
        } else {
            *(f32*)(p + 0x168) = 0.0f;
        }
    }
    for (s32 k = 0; k < 3; k++) {
        s32 rowTime = *(s16*)(p + 0x240);
        if (rowTime > (int)k * 10) {
            if (rowTime < k * 10 + 15) {
                rate = MenuSquare803F(15 - (rowTime - k * 10)) / 225.0f;
                *(f32*)(p + 0x184 + k * 4) = 300.0f * rate;
                fade = (f32)(*(s16*)(p + 0x240) - k * 10) / 15.0f;
                if (fade < 0.0f) fade = 0.0f;
                else if (fade > 1.0f) fade = 1.0f;
                tu803F_setAlphas(p, (u64*)(base + MENU_PLAYER_OFFSET(0x690)) + k * 5, p + 0x326 + k * 5, 5, fade);
            } else {
                *(f32*)(p + 0x184 + k * 4) = 0.0f;
                tu803F_setAlphas(p, (u64*)(base + MENU_PLAYER_OFFSET(0x690)) + k * 5, p + 0x326 + k * 5, 5, 1.0f);
            }
        }
    }
    s32 time = *(s16*)(p + 0x240);
    if (time > 0) {
        if (time < 15) {
            rate = MenuSquare803F(15 - time) / 225.0f;
            *(f32*)(p + 0x198) = -450.0f * rate;
            fade = (f32)*(s16*)(p + 0x240) / 15.0f;
            if (fade < 0.0f) fade = 0.0f;
            else if (fade > 1.0f) fade = 1.0f;
            tu803F_setAlphas(p, (u64*)(base + MENU_PLAYER_OFFSET(0x708)), p + 0x335, 26, fade);
        } else {
            *(f32*)(p + 0x198) = 0.0f;
            tu803F_setAlphas(p, (u64*)(base + MENU_PLAYER_OFFSET(0x708)), p + 0x335, 26, 1.0f);
        }
    }
    if (*(s16*)(p + 0x240) >= 75) {
        *(s16*)(p + 0x240) = 0;
        fn_803F2660(p);
    }
    (*(J2DPane**)(p + 0xc))->search(0x506d626162623037ULL)->move(*(f32*)(p + 0x15c), *(f32*)(p + 0x160) + *(f32*)(p + 0x164));
    PaneState_MoveFromCenter(*(void**)(p + 0x74), 0.0f, *(f32*)(p + 0x168));
    J2DPane* pane = (*(J2DPane**)(p + 0xc))->search(0x0050737461623034ULL);
    x = *(f32*)(p + 0x16c) + *(f32*)(p + 0x184);
    pane->move(x, *(f32*)(p + 0x178));
    pane = (*(J2DPane**)(p + 0xc))->search(0x005068616e623034ULL);
    x = *(f32*)(p + 0x170) + *(f32*)(p + 0x188);
    pane->move(x, *(f32*)(p + 0x17c));
    pane = (*(J2DPane**)(p + 0xc))->search(0x0000507275623034ULL);
    x = *(f32*)(p + 0x174) + *(f32*)(p + 0x18c);
    pane->move(x, *(f32*)(p + 0x180));
    pane = (*(J2DPane**)(p + 0xc))->search(0x506c69626b6b3033ULL);
    x = *(f32*)(p + 0x190) + *(f32*)(p + 0x198);
    pane->move(x, *(f32*)(p + 0x194));
    fade = (*(J2DPane**)(p + 0xc))->search(0x50736375726f3032ULL)->getBounds()->i.y;
    (*(J2DPane**)(p + 0xc))->search(0x50736375726f3032ULL)->move(*(f32*)(p + 0xf4), fade);
}
#pragma opt_lifetimes reset
// Handles confirmation and cancellation for this menu state and animates the connected player panes.
extern "C" void fn_803F8AE4(u8* menu) {
    s32 player;
    f32 paneExtent;
    void* playerPane;
    u32 introAction;
    u32 effectAction;
    JGeometry::TVec3f firstEffectPos;
    JGeometry::TVec3f secondEffectPos;

    if (menu[0x25c] == 0xff) {
        MsgWindow_Open(gMsgWindow, 0xc4, (u8)(*(s32*)(menu + 0x1ac) + 2), 0);
        menu[0x25c] = 0;
        *(s32*)(menu + 0x1c8) = *(s32*)(menu + 0x1c4);
        *(s32*)(menu + 0x1c4) = 6;
    } else if (Pad_IsTriggered(gPadState, 0x1100, gGameSharedState[SHARED_FLAG_OFFSET(0x23d)] + 2)) {
        if (*(s32*)(menu + 0x1c0) == *(s32*)(menu + 0x1ac) + 2) {
            *(s32*)(menu + 0x1a8) = 0;
            for (player = 0; player < 4; player++) {
                *(s32*)(menu + player * 4 + 0x1e0) = fn_80403414(player);
                *(s32*)(menu + player * 4 + 0x1f0) = fn_804033D4(player);
                *(s32*)(menu + player * 4 + 0x200) = fn_8040336C(player);
            }
            *(s32*)(menu + 0x1b0) = 1;
            *(s32*)(menu + 0x1b4) = 1;
            *(s32*)(menu + 0x1b8) = 1;
            *(s32*)(menu + 0x1bc) = 1;
            *(s16*)(menu + 0x240) = 0;
            *(s32*)(menu + 0x1c8) = *(s32*)(menu + 0x1c4);
            *(s32*)(menu + 0x1c4) = 4;
            PlayMenuSound(gSoundMgr, 0xb, -1);
        } else {
            MsgWindow_Open(gMsgWindow, 0xc4, (u8)(*(s32*)(menu + 0x1ac) + 2), 0);
            menu[0x25c] = 0;
            *(s32*)(menu + 0x1c8) = *(s32*)(menu + 0x1c4);
            *(s32*)(menu + 0x1c4) = 6;
        }
    } else if (Pad_IsTriggered(gPadState, 0x200, gGameSharedState[SHARED_FLAG_OFFSET(0x23d)] + 2)) {
        (((T803FC46C*)menu)->*lbl_804B0BDC[0])();
        PlayMenuSound(gSoundMgr, 0xc, -1);
    }

    *(s32*)(menu + 0x1d0) += 1;
    if (*(s32*)(menu + 0x1d0) >= 0x3c) {
        *(s32*)(menu + 0x1d0) = 0;
    }
    *(s16*)(menu + 0x248) += 1;
    if (*(s16*)(menu + 0x248) >= 100) {
        *(s16*)(menu + 0x248) = 0;
    }
    *(s16*)(menu + 0x24a) += 1;
    if (*(s16*)(menu + 0x24a) >= 100) {
        *(s16*)(menu + 0x24a) = 0;
    }

    for (player = 0; player < 4; player++) {
        if (gGameContext[0x82] & (u8)(1 << (player + 4))) {
            *(s32*)(menu + player * 4 + 0x210) += 1;
            if (*(s32*)(menu + player * 4 + 0x210) >= 0x82) {
                *(s32*)(menu + player * 4 + 0x210) = 0x64;
            }
            if (*(s32*)(menu + player * 4 + 0x210) == 0xb) {
                ((u8*)*(void**)(menu + player * 4 + 0x78))[0x44] = 0;
                ((u8*)*(void**)(menu + player * 4 + 0x78))[0x45] = 0;
                introAction = 0x10001;
                (*(FsaMenuAction**)(menu + player * 4 + 0x78))->setAction(&introAction);
            } else if (*(s32*)(menu + player * 4 + 0x210) == 0x24) {
                playerPane = (*(J2DPane**)(menu + 8))->search(lbl_80479238[player]);
                paneExtent = *(f32*)((u8*)playerPane + 0x28) - *(f32*)((u8*)playerPane + 0x20);
                playerPane = (*(J2DPane**)(menu + 8))->search(lbl_80479238[player]);
                *(f32*)(menu + 0x88) = (lbl_805437A0 * (paneExtent * lbl_80543720 + *(f32*)((u8*)playerPane + 0x30))) /
                                    (f32)(s32)*(u16*)(*(u8**)(sManager__8JUTVideo + 4) + 4);
                playerPane = (*(J2DPane**)(menu + 8))->search(lbl_80479238[player]);
                paneExtent = *(f32*)((u8*)playerPane + 0x2c) - *(f32*)((u8*)playerPane + 0x24);
                playerPane = (*(J2DPane**)(menu + 8))->search(lbl_80479238[player]);
                *(f32*)(menu + 0x8c) = (lbl_805437A4 * (lbl_80543728 + (paneExtent * lbl_80543720 + *(f32*)((u8*)playerPane + 0x34)))) /
                                    (f32)(s32)*(u16*)(*(u8**)(sManager__8JUTVideo + 4) + 6);
                *(f32*)(menu + 0x90) = lbl_8054372C;
                ((u8*)*(void**)(menu + player * 4 + 0x78))[0x44] = 0;
                ((u8*)*(void**)(menu + player * 4 + 0x78))[0x45] = 0;
                effectAction = 0x2000E;
                (*(FsaMenuAction**)(menu + player * 4 + 0x78))->setAction(&effectAction);
                firstEffectPos.set(lbl_805437CC + *(f32*)(menu + 0x88), *(f32*)(menu + 0x8c) - lbl_805437C8, *(f32*)(menu + 0x90));
                SpawnParticleEffect(0, &firstEffectPos.x, 0xcb, 1, 0, 0, 0, 1, lbl_80543730);
                secondEffectPos.set(lbl_805437CC + *(f32*)(menu + 0x88), *(f32*)(menu + 0x8c) - lbl_805437C8, *(f32*)(menu + 0x90));
                SpawnParticleEffect(0, &secondEffectPos.x, 0xcc, 1, 0, 0, 0, 1, lbl_80543730);
            }
        } else {
            *(s32*)(menu + player * 4 + 0x210) = 0;
        }
    }
}

extern "C" s32 fn_804317AC(void* p);
extern "C" s32 fn_80431740(void* p);
extern "C" void SpawnParticleEffect(s32 a, f32* v, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, f32 h);
extern "C" u8* sManager__8JUTVideo;
extern "C" const u64 lbl_80479238[];
extern const f32 lbl_80543720;
extern const f32 lbl_80543728;
extern const f32 lbl_80543730;
extern const f32 lbl_805437A4;
extern const f32 lbl_805437C8;
extern const f32 lbl_805437CC;
extern const f32 lbl_805437A0;
// Waits, with a message on screen, until enough Game Boy Advances are connected or the player gives up,
// and plays the joining animation of each player whose GBA has just been connected.
extern "C" void fn_803F8FBC(FsaPlayerLinkMenu* menu) {
    s32 player;
    f32 paneSpan;
    J2DPane* playerPane;
    u32 introAction;
    u32 effectAction;
    JGeometry::TVec3f firstEffectPos;
    JGeometry::TVec3f secondEffectPos;

    switch (menu->mMessagePhase) {
    case FSA_LINK_MESSAGE_ENTERING:
        if (fn_804317AC(gMsgWindow)) {
            menu->mMessagePhase = FSA_LINK_MESSAGE_WAITING;
        }
        break;
    case FSA_LINK_MESSAGE_LEAVING:
        if (fn_80431740(gMsgWindow)) {
            menu->mMessagePhase = FSA_LINK_MESSAGE_ENTERING;
            menu->mPreviousState = menu->mState;
            menu->mState = FSA_LINK_MENU_STATE_WAIT_FOR_PLAYERS;
        }
        break;
    case FSA_LINK_MESSAGE_LEAVING_MENU:
        if (fn_80431740(gMsgWindow)) {
            menu->mMessagePhase = FSA_LINK_MESSAGE_ENTERING;
            menu->mResult = 2;
        }
        break;
    default:
        if (menu->mLinkedPlayers == menu->mPlayerCountChoice + 2) {
            menu->mMessagePhase = FSA_LINK_MESSAGE_LEAVING;
            PlayMenuSound(gSoundMgr, FSA_LINK_SOUND_CONFIRM, -1);
        } else {
            // A or Start, then B
            if (Pad_IsTriggered(gPadState, 0x1100, gGameSharedState[SHARED_FLAG_OFFSET(0x23d)] + 2)) {
                menu->mMessagePhase = FSA_LINK_MESSAGE_LEAVING;
                PlayMenuSound(gSoundMgr, FSA_LINK_SOUND_CONFIRM, -1);
            } else if (Pad_IsTriggered(gPadState, 0x200, gGameSharedState[SHARED_FLAG_OFFSET(0x23d)] + 2)) {
                menu->mMessagePhase = FSA_LINK_MESSAGE_LEAVING;
                PlayMenuSound(gSoundMgr, FSA_LINK_SOUND_CANCEL, -1);
            }
        }
        break;
    }

    menu->mCycleFrame248 += 1;
    if (menu->mCycleFrame248 >= FSA_LINK_CYCLE_FRAMES) {
        menu->mCycleFrame248 = 0;
    }
    menu->mCycleFrame24A += 1;
    if (menu->mCycleFrame24A >= FSA_LINK_CYCLE_FRAMES) {
        menu->mCycleFrame24A = 0;
    }

    for (player = 0; player < 4; player++) {
        if (gGameContext[0x82] & (u8)(1 << (player + 4))) {
            menu->mPlayerLinkFrames[player] += 1;
            if (menu->mPlayerLinkFrames[player] >= FSA_LINK_LOOP_END_FRAME) {
                menu->mPlayerLinkFrames[player] = FSA_LINK_LOOP_START_FRAME;
            }
            if (menu->mPlayerLinkFrames[player] == FSA_LINK_INTRO_FRAME) {
                ((u8*)menu->mPlayerActions[player])[0x44] = 0;
                ((u8*)menu->mPlayerActions[player])[0x45] = 0;
                introAction = FSA_LINK_INTRO_ACTION;
                menu->mPlayerActions[player]->setAction(&introAction);
            } else if (menu->mPlayerLinkFrames[player] == FSA_LINK_EFFECT_FRAME) {
                // the middle of the player's pane, in frame buffer pixels
                playerPane = menu->mScreen->search(lbl_80479238[player]);
                paneSpan = playerPane->mBounds.f.x - playerPane->mBounds.i.x;
                playerPane = menu->mScreen->search(lbl_80479238[player]);
                menu->mLinkEffectPos[0] = (lbl_805437A0 * (paneSpan * lbl_80543720 + playerPane->mGlobalBounds.i.x)) /
                                          (f32)(s32)*(u16*)(*(u8**)(sManager__8JUTVideo + 4) + 4);
                playerPane = menu->mScreen->search(lbl_80479238[player]);
                paneSpan = playerPane->mBounds.f.y - playerPane->mBounds.i.y;
                playerPane = menu->mScreen->search(lbl_80479238[player]);
                menu->mLinkEffectPos[1] = (lbl_805437A4 * (lbl_80543728 + (paneSpan * lbl_80543720 + playerPane->mGlobalBounds.i.y))) /
                                          (f32)(s32)*(u16*)(*(u8**)(sManager__8JUTVideo + 4) + 6);
                menu->mLinkEffectPos[2] = lbl_8054372C;
                ((u8*)menu->mPlayerActions[player])[0x44] = 0;
                ((u8*)menu->mPlayerActions[player])[0x45] = 0;
                effectAction = FSA_LINK_EFFECT_ACTION;
                menu->mPlayerActions[player]->setAction(&effectAction);
                firstEffectPos.set(lbl_805437CC + menu->mLinkEffectPos[0], menu->mLinkEffectPos[1] - lbl_805437C8, menu->mLinkEffectPos[2]);
                SpawnParticleEffect(0, &firstEffectPos.x, FSA_LINK_EFFECT_A, 1, 0, 0, 0, 1, lbl_80543730);
                secondEffectPos.set(lbl_805437CC + menu->mLinkEffectPos[0], menu->mLinkEffectPos[1] - lbl_805437C8, menu->mLinkEffectPos[2]);
                SpawnParticleEffect(0, &secondEffectPos.x, FSA_LINK_EFFECT_B, 1, 0, 0, 0, 1, lbl_80543730);
            }
        } else {
            menu->mPlayerLinkFrames[player] = 0;
        }
    }
}

extern const f32 lbl_805437B0;
extern const f32 lbl_805437B4;
extern const f32 lbl_80543748;
static inline void tu803F_fadeLinkPanes(u8* p, const u64* tags, const u8* alphas, s32 n, f32 rate) {
    for (s32 i = 0; i < n; i++) {
        f32 alpha = alphas[i];
        (*(J2DPane**)(p + 8))->search(tags[i])->setAlpha((u8)(alpha * rate));
    }
}
// The saved alphas of the menu's link panes.
struct MenuLinkAlphas803F {
    u8 unk_0x0[0x2af];
    u8 frameAlpha[11];
    u8 headAlpha[10];
    u8 bodyAlpha[42];
    u8 playerAlpha[4][9];
};
static inline f32 tu803F_slide(s32 remaining, const f32 magnitude, const f32 denominator) {
    f32 square = (f32)(remaining * remaining);
    return magnitude * (square / denominator);
}
static inline void fadePanes803F(u8* p, const u64* tags, s32 n, s32 ofs, f32 fade) {
    for (s32 i = 0; i < n; i++, tags++) {
        J2DPane* pane = (*(J2DPane**)(p + 8))->search(tags[0]);
        f32 alpha = p[ofs + i];
        alpha *= fade;
        pane->setAlpha((u8)alpha);
    }
}


#pragma opt_common_subs on
extern "C" void fn_803F943C(u8* p) {
    MenuLinkAlphas803F* menu = (MenuLinkAlphas803F*)p;
    f32 fade;
    s32 frame;
    *(s16*)(p + 0x240) += 1;
    frame = *(s16*)(p + 0x240);
    if (frame > 0) {
        if (frame < 8) {
            *(f32*)(p + 0x9c) = tu803F_slide(frame, lbl_80543764, 64.0f);
            *(f32*)(p + 0xa8) = tu803F_slide(*(s16*)(p + 0x240), lbl_80543768, 64.0f);
            fade = (f32)(8 - *(s16*)(p + 0x240)) / 8.0f;
            if (fade < 0.0f) fade = 0.0f;
            else if (fade > 1.0f) fade = 1.0f;
            tu803F_fadeLinkPanes(p, sBodyTags803F, menu->bodyAlpha, MENU_BODY_COUNT, fade);
            fade = (f32)(8 - *(s16*)(p + 0x240)) / 8.0f;
            if (fade < 0.0f) fade = 0.0f;
            else if (fade > 1.0f) fade = 1.0f;
            tu803F_fadeLinkPanes(p, sFrameTags803F, menu->frameAlpha, 11, fade);
        } else {
            *(f32*)(p + 0x9c) = lbl_80543764;
            *(f32*)(p + 0xa8) = lbl_80543768;
            tu803F_fadeLinkPanes(p, sBodyTags803F, menu->bodyAlpha, MENU_BODY_COUNT, 0.0f);
            tu803F_fadeLinkPanes(p, sFrameTags803F, menu->frameAlpha, 11, 0.0f);
        }
    }
    frame = *(s16*)(p + 0x240);
    if (frame > 0) {
        if (frame < 8) {
            *(f32*)(p + 0xb4) = tu803F_slide(frame, lbl_80543754, 64.0f);
            *(f32*)(p + 0xb8) = tu803F_slide(*(s16*)(p + 0x240), lbl_80543754, 64.0f);
            fade = (f32)(8 - *(s16*)(p + 0x240)) / 8.0f;
            if (fade < 0.0f) fade = 0.0f;
            else if (fade > 1.0f) fade = 1.0f;
            tu803F_fadeLinkPanes(p, sHeadTags803F, menu->headAlpha, MENU_HEAD_COUNT, fade);
        } else {
            *(f32*)(p + 0xb4) = lbl_80543754;
            *(f32*)(p + 0xb8) = lbl_80543754;
            tu803F_fadeLinkPanes(p, sHeadTags803F, menu->headAlpha, MENU_HEAD_COUNT, 0.0f);
        }
    }
    for (s32 k = 0; k < 4; k++) {
        if (*(s16*)(p + 0x240) > (int)k * 5) {
            if (*(s16*)(p + 0x240) < k * 5 + 8) {
                s32 idx = 3 - k;
                *(f32*)(p + 0xdc + idx * 4) = tu803F_slide(*(s16*)(p + 0x240) - k * 5, lbl_8054376C, 64.0f);
                fade = (f32)(8 - (*(s16*)(p + 0x240) - k * 5)) / 8.0f;
                if (fade < 0.0f) fade = 0.0f;
                else if (fade > 1.0f) fade = 1.0f;
                tu803F_fadeLinkPanes(p, sPlayerTags803F[idx], menu->playerAlpha[idx], 9, fade);
            } else {
                s32 idx = 3 - k;
                *(f32*)(p + 0xdc + idx * 4) = lbl_8054376C;
                tu803F_fadeLinkPanes(p, sPlayerTags803F[idx], menu->playerAlpha[idx], 9, 0.0f);
            }
        }
    }
    if (*(s16*)(p + 0x240) >= 23) {
        for (s32 i = 0; i < 4; i++) {
            if (i < *(s32*)(p + 0x1ac) + 2) {
                gGameContext[0x82] |= (u8)(1 << i);
                u8* game = gGameContext;
                game[0x83] &= ~(u8)(3 << (i * 2));
                game[0x83] |= (u8)(1 << (i * 2));
            } else {
                gGameContext[0x82] &= ~(u8)(1 << i);
                gGameContext[0x83] &= ~(u8)(3 << (i * 2));
            }
        }
        if (*(s32*)(p + 0x1c0) == *(s32*)(p + 0x1ac) + 2) {
            *(s32*)(p + 0x1c8) = *(s32*)(p + 0x1c4);
            *(s32*)(p + 0x1c4) = 13;
            *(s32*)(p + 0x350) = 6;
            gGameSharedState[SHARED_FLAG_OFFSET(0x23e)] = 0;
            if (*(s32*)(p + 0x1ac) == 1 && *(s32*)(gGameSharedState + SHARED_STATE_OFFSET(0x64)) == -1) {
                u8* game = gGameContext;
                *(u32*)(game + GAME_RNG_SEED) = *(u32*)(game + GAME_RNG_SEED) * 0x19660d + 0x3c6ef35f;
                u32 bits = (*(u32*)(game + GAME_RNG_SEED) >> 9) | 0x3f800000;
                f32 r = *(f32*)&bits;
                s32 choice = (s32)(lbl_80543748 * (r - lbl_80543730));
                if (choice >= 3) choice = 2;
                *(s32*)(gGameSharedState + SHARED_STATE_OFFSET(0x64)) = choice;
            }
        } else {
            fn_803F2B78(p);
        }
        *(s16*)(p + 0x240) = 0;
    }
    (*(J2DPane**)(p + 8))->search(0x4e646174613033ULL)->move(*(f32*)(p + 0x94), *(f32*)(p + 0x98) + *(f32*)(p + 0x9c));
    (*(J2DPane**)(p + 8))->search(0x4e646174613035ULL)->move(*(f32*)(p + 0xa0), *(f32*)(p + 0xa4) + *(f32*)(p + 0xa8));
    (*(J2DPane**)(p + 8))->search(0x4e646174613036ULL)->move(*(f32*)(p + 0xac), *(f32*)(p + 0xb0) + *(f32*)(p + 0xb4));
    PaneState_MoveFromCenter(*(void**)(p + 0x74), lbl_8054372C, *(f32*)(p + 0xb8));
    (*(J2DPane**)(p + 8))->search(0x50706c6c626b3032ULL)->move(*(f32*)(p + 0xbc), *(f32*)(p + 0xcc) + *(f32*)(p + 0xdc));
    (*(J2DPane**)(p + 8))->search(0x50706c6c626b3132ULL)->move(*(f32*)(p + 0xc0), *(f32*)(p + 0xd0) + *(f32*)(p + 0xe0));
    (*(J2DPane**)(p + 8))->search(0x50706c6c626b3232ULL)->move(*(f32*)(p + 0xc4), *(f32*)(p + 0xd4) + *(f32*)(p + 0xe4));
    (*(J2DPane**)(p + 8))->search(0x50706c6c626b3332ULL)->move(*(f32*)(p + 0xc8), *(f32*)(p + 0xd8) + *(f32*)(p + 0xe8));
}
#pragma opt_common_subs off
extern const f32 lbl_805437D0;
extern "C" void fn_803F9EA8(u8* p) {
    u8* base = (u8*)lbl_80478A60;
    f32 fade;
    s32 d;
    f32 span;
    void* r;
    u32 t1;
    u32 t2;
    JGeometry::TVec3f v1;
    JGeometry::TVec3f v2;

    (*(s16*)(p + 0x240))++;
    if (*(s16*)(p + 0x240) > 0) {
        if (*(s16*)(p + 0x240) < 25) {
            d = 25 - *(s16*)(p + 0x240);
            fade = (f32)(d * d) / 625.0f;
            *(f32*)(p + 0x9c) = -300.0f * fade;
            d = 25 - *(s16*)(p + 0x240);
            fade = (f32)(d * d) / 625.0f;
            *(f32*)(p + 0xa8) = -100.0f * fade;
            fade = (f32)*(s16*)(p + 0x240) / 25.0f;
            if (fade < 0.0f) fade = 0.0f;
            else if (fade > 1.0f) fade = 1.0f;
            tu803F_setLinkAlphas(p, (u64*)(base + MENU_BODY_TAGS), p + 0x2c4, MENU_BODY_COUNT, fade);
            fade = (f32)*(s16*)(p + 0x240) / 25.0f;
            if (fade < 0.0f) fade = 0.0f;
            else if (fade > 1.0f) fade = 1.0f;
            tu803F_setLinkAlphas(p, (u64*)(base + 0x338), p + 0x2af, 11, fade);
        } else {
            *(f32*)(p + 0x9c) = *(f32*)(p + 0xa8) = 0.0f;
            tu803F_setLinkAlphas(p, (u64*)(base + MENU_BODY_TAGS), p + 0x2c4, MENU_BODY_COUNT, 1.0f);
            tu803F_setLinkAlphas(p, (u64*)(base + 0x338), p + 0x2af, 11, 1.0f);
        }
    }
    if (*(s16*)(p + 0x240) > 25) {
        if (*(s16*)(p + 0x240) < 45) {
            d = 20 - (*(s16*)(p + 0x240) - 25);
            fade = (f32)(d * d) / 400.0f;
            *(f32*)(p + 0xb4) = -200.0f * fade;
            d = 20 - (*(s16*)(p + 0x240) - 25);
            fade = (f32)(d * d) / 400.0f;
            *(f32*)(p + 0xb8) = -200.0f * fade;
            fade = (f32)(*(s16*)(p + 0x240) - 25) / 20.0f;
            if (fade < 0.0f) fade = 0.0f;
            else if (fade > 1.0f) fade = 1.0f;
            tu803F_setLinkAlphas(p, (u64*)(base + 0x390), p + 0x2ba, MENU_HEAD_COUNT, fade);
        } else {
            *(f32*)(p + 0xb4) = *(f32*)(p + 0xb8) = 0.0f;
            tu803F_setLinkAlphas(p, (u64*)(base + 0x390), p + 0x2ba, MENU_HEAD_COUNT, 1.0f);
        }
    }
    for (s32 k = 0; k < 4; k++) {
        if (*(s16*)(p + 0x240) > (int)k * 5) {
            if (*(s16*)(p + 0x240) < k * 5 + 15) {
                d = 15 - (*(s16*)(p + 0x240) - k * 5);
                fade = (f32)(d * d) / 225.0f;
                *(f32*)(p + 0xdc + k * 4) = 200.0f * fade;
                fade = (f32)(*(s16*)(p + 0x240) - k * 5) / 15.0f;
                if (fade < 0.0f) fade = 0.0f;
                else if (fade > 1.0f) fade = 1.0f;
                tu803F_setLinkAlphas(p, (u64*)(base + MENU_PLAYER_OFFSET(0x4d0)) + k * 9, p + 0x2ee + k * 9, 9, fade);
            } else {
                *(f32*)(p + 0xdc + k * 4) = 0.0f;
                tu803F_setLinkAlphas(p, (u64*)(base + MENU_PLAYER_OFFSET(0x4d0)) + k * 9, p + 0x2ee + k * 9, 9, 1.0f);
            }
        }
    }

    *(s16*)(p + 0x248) += 1;
    if (*(s16*)(p + 0x248) >= 100) {
        *(s16*)(p + 0x248) = 0;
    }

    const u64* tags = (const u64*)(base + MENU_PLAYER_OFFSET(0x7d8));
    for (s32 player = 0; player < 4; player++) {
        if ((gGameContext[0x82] & (u8)(1 << (player + 4))) && 0.0f == *(f32*)(p + player * 4 + 0xdc)) {
            *(s32*)(p + player * 4 + 0x210) += 1;
            if (*(s32*)(p + player * 4 + 0x210) >= 0x82) {
                *(s32*)(p + player * 4 + 0x210) = 0x64;
            }
            if (*(s32*)(p + player * 4 + 0x210) == 0xb) {
                ((u8*)*(void**)(p + player * 4 + 0x78))[0x44] = 0;
                ((u8*)*(void**)(p + player * 4 + 0x78))[0x45] = 0;
                t1 = 0x10001;
                (*(FsaMenuAction**)(p + player * 4 + 0x78))->setAction(&t1);
            } else if (*(s32*)(p + player * 4 + 0x210) == 0x24) {
                r = (*(J2DPane**)(p + 8))->search(tags[player]);
                span = *(f32*)((u8*)r + 0x28) - *(f32*)((u8*)r + 0x20);
                r = (*(J2DPane**)(p + 8))->search(tags[player]);
                *(f32*)(p + 0x88) = (lbl_805437A0 * (span * lbl_80543720 + *(f32*)((u8*)r + 0x30))) /
                                    (f32)(s32)*(u16*)(*(u8**)(sManager__8JUTVideo + 4) + 4);
                r = (*(J2DPane**)(p + 8))->search(tags[player]);
                span = *(f32*)((u8*)r + 0x2c) - *(f32*)((u8*)r + 0x24);
                r = (*(J2DPane**)(p + 8))->search(tags[player]);
                *(f32*)(p + 0x8c) = (lbl_805437A4 * (lbl_80543728 + (span * lbl_80543720 + *(f32*)((u8*)r + 0x34)))) /
                                    (f32)(s32)*(u16*)(*(u8**)(sManager__8JUTVideo + 4) + 6);
                *(f32*)(p + 0x90) = lbl_8054372C;
                ((u8*)*(void**)(p + player * 4 + 0x78))[0x44] = 0;
                ((u8*)*(void**)(p + player * 4 + 0x78))[0x45] = 0;
                t2 = 0x2000E;
                (*(FsaMenuAction**)(p + player * 4 + 0x78))->setAction(&t2);
                v1.set(lbl_805437CC + *(f32*)(p + 0x88), *(f32*)(p + 0x8c) - lbl_805437C8, *(f32*)(p + 0x90));
                SpawnParticleEffect(0, &v1.x, 0xcb, 1, 0, 0, 0, 1, lbl_80543730);
                v2.set(lbl_805437CC + *(f32*)(p + 0x88), *(f32*)(p + 0x8c) - lbl_805437C8, *(f32*)(p + 0x90));
                SpawnParticleEffect(0, &v2.x, 0xcc, 1, 0, 0, 0, 1, lbl_80543730);
            }
        } else {
            *(s32*)(p + player * 4 + 0x210) = 0;
        }
    }

    if (*(s16*)(p + 0x240) >= 75) {
        *(s16*)(p + 0x240) = 0;
        *(s32*)(p + 0x1c8) = *(s32*)(p + 0x1c4);
        *(s32*)(p + 0x1c4) = 5;
    }
    (*(J2DPane**)(p + 8))->search(0x4e646174613033ULL)->move(*(f32*)(p + 0x94), *(f32*)(p + 0x98) + *(f32*)(p + 0x9c));
    (*(J2DPane**)(p + 8))->search(0x4e646174613035ULL)->move(*(f32*)(p + 0xa0), *(f32*)(p + 0xa4) + *(f32*)(p + 0xa8));
    (*(J2DPane**)(p + 8))->search(0x4e646174613036ULL)->move(*(f32*)(p + 0xac), *(f32*)(p + 0xb0) + *(f32*)(p + 0xb4));
    PaneState_MoveFromCenter(*(void**)(p + 0x74), 0.0f, *(f32*)(p + 0xb8));
    (*(J2DPane**)(p + 8))->search(0x50706c6c626b3032ULL)->move(*(f32*)(p + 0xbc), *(f32*)(p + 0xcc) + *(f32*)(p + 0xdc));
    (*(J2DPane**)(p + 8))->search(0x50706c6c626b3132ULL)->move(*(f32*)(p + 0xc0), *(f32*)(p + 0xd0) + *(f32*)(p + 0xe0));
    (*(J2DPane**)(p + 8))->search(0x50706c6c626b3232ULL)->move(*(f32*)(p + 0xc4), *(f32*)(p + 0xd4) + *(f32*)(p + 0xe4));
    (*(J2DPane**)(p + 8))->search(0x50706c6c626b3332ULL)->move(*(f32*)(p + 0xc8), *(f32*)(p + 0xd8) + *(f32*)(p + 0xe8));
}
static inline void tu803F_setPaneAlphas(T803FC46C* menu, const u64* tags, const u8* alphas, s32 n, f32 rate) {
    for (s32 i = 0; i < n; i++) {
        f32 alpha = alphas[i];
        menu->screen->search(tags[i])->setAlpha((u8)(alpha * rate));
    }
}

static inline void tu803F_setRowAlphas(T803FC46C* menu, s32 row, u8* base, const f32 rate) {
    u64* tags = (u64*)(base + 0x158);
    s32 first = 0;
    first += row * 6;
    tags += row * 6;
    for (s32 i = 0; i < 6; i++, tags++) {
        f32 alpha = menu->rowAlpha[0][first + i];
        menu->screen->search(*tags)->setAlpha((u8)(alpha * rate));
    }
}

static inline void tu803F_setTitleAlpha(T803FC46C* menu, f32 rate) {
    for (s32 i = 0; i < 20; i++) {
        f32 alpha = menu->titleAlpha[i];
        menu->screen->search(sTitleTags803F[i])->setAlpha((u8)(alpha * rate));
    }
}
static inline void tu803F_setRowAlpha(T803FC46C* menu, s32 row, const u64* tags, const f32 rate) {
    s32 first = 0;
    first += row * 6;
    tags += row * 6;
    for (s32 i = 0; i < 6; i++, tags++) {
        f32 alpha = menu->rowAlpha[0][first + i];
        menu->screen->search(*tags)->setAlpha((u8)(alpha * rate));
    }
}
// Same as tu803F_setRowAlpha; the tag address is walked in the caller's variable.
static inline void tu803F_setRowAlphaAt(T803FC46C* menu, s32 row, s32& cursor, const f32 rate) {
    s32 first = 0;
    first += row * 6;
    cursor = (s32)sRowTags803F[row];
    for (s32 i = 0; i < 6; i++, cursor += 8) {
        f32 alpha = menu->rowAlpha[0][first + i];
        menu->screen->search(*(u64*)cursor)->setAlpha((u8)(alpha * rate));
    }
}
static inline void tu803F_setDataAlpha(T803FC46C* menu, f32 rate) {
    for (s32 i = 0; i < 24; i++) {
        f32 alpha = menu->data2Alpha[i];
        menu->screen->search(sData2Tags803F[i])->setAlpha((u8)(alpha * rate));
    }
    for (s32 i = 0; i < 18; i++) {
        f32 alpha = menu->data5Alpha[i];
        menu->screen->search(sData5Tags803F[i])->setAlpha((u8)(alpha * rate));
    }
}
static inline void tu803F_fadeRow(T803FC46C* menu, s32 row, f32 rate, J2DPane*& pane) {
    for (s32 i = 0; i < 6; i++) {
        pane = menu->screen->search(sRowTags803F[row][i]);
        u8 alpha = menu->rowAlpha[row][i];
        pane->setAlpha((u8)(alpha * rate));
    }
}
#pragma opt_common_subs on
#pragma opt_lifetimes off
extern "C" void fn_803FAA88(T803FC46C* menu) {
    struct Hidden {
        static inline void slideRow(T803FC46C* menu, s32* other, const s32 start, const s32 stop, const s32 delay, const f32 hidden) {
            s32 cursor;
            s32 rowTime = menu->timer;
            if (rowTime > start) {
                if (rowTime < stop) {
                    menu->rowMotion[*other] = lbl_80543774 * (MenuSquare803F(rowTime - delay) / 64.0f);
                    s32 row = *other;
                    f32 rate = (f32)(8 - (menu->timer - delay)) / 8.0f;
                    if (rate < 0.0f) rate = 0.0f;
                    else if (rate > 1.0f) rate = 1.0f;
                    for (cursor = 0; cursor < 6; cursor++) {
                        f32 alpha = menu->rowAlpha[row][cursor];
                        menu->screen->search(sRowTags803F[row][cursor])->setAlpha((u8)(alpha * rate));
                    }
                } else {
                    menu->rowMotion[*other] = lbl_80543774;
                    s32 row = *other;
    s32 first = 0;
                first += row * 6;
                cursor = (s32)sRowTags803F[row];
                for (s32 i = 0; i < 6; i++, cursor += 8) {
                    f32 alpha = menu->rowAlpha[0][first + i];
                    menu->screen->search(*(u64*)cursor)->setAlpha((u8)(alpha * hidden));
                }
                }
            }
        }
    };
    struct Delay { s32 frames; };
    Delay start, stop, offset;
    s32 others[3];
    s32* other = others;
    s32* dest = other;
    f32 rate;

    for (s32 n = 0; n < 3; n++) {
        if (n != menu->selection) {
            *dest++ = n;
        }
    }

    menu->timer++;
    s32 time = menu->timer;
    if (time > 20) {
        if (time < 28) {
            menu->titleMotion = lbl_80543770 * (MenuSquare803F(time - 20) / 64.0f);
            rate = (f32)(8 - (menu->timer - 20)) / 8.0f;
            if (rate < 0.0f) rate = 0.0f;
            else if (rate > 1.0f) rate = 1.0f;
            tu803F_setPaneAlphas(menu, sTitleTags803F, menu->titleAlpha, 20, rate);
        } else {
            menu->titleMotion = lbl_80543770;
            tu803F_setPaneAlphas(menu, sTitleTags803F, menu->titleAlpha, 20, 0.0f);
        }
    }

    s32 tabTime = menu->timer;
    if (tabTime > 0) {
        if (tabTime < 8) {
            menu->tabMotion = lbl_80543768 * (MenuSquare803F(tabTime) / 64.0f);
        } else {
            menu->tabMotion = lbl_80543768;
        }
    }

    s32 k;
    start.frames = 0;
    stop = start;
    k = 0;
    offset = start;
    stop.frames = 8;
    for (; k < 2; k++, start.frames += 5, stop.frames += 5, offset.frames += 5, other++) {
        Hidden::slideRow(menu, other, start.frames, stop.frames, offset.frames, 0.0f);
    }

    time = menu->timer;
    if (time > 15) {
        if (time < 23) {
            menu->rowMotion[menu->selection] = lbl_80543774 * (MenuSquare803F(time - 15) / 64.0f);
            s32 row = menu->selection;
            rate = (f32)(8 - (menu->timer - 15)) / 8.0f;
            if (rate < 0.0f) rate = 0.0f;
            else if (rate > 1.0f) rate = 1.0f;
            tu803F_setRowAlpha(menu, row, sRowTags803F[0], rate);
        } else {
            menu->rowMotion[menu->selection] = lbl_80543774;
            tu803F_setRowAlpha(menu, menu->selection, sRowTags803F[0], 0.0f);
        }
    }

    time = menu->timer;
    if (time > 15) {
        if (time < 23) {
            menu->data2Motion = menu->data5Motion = lbl_80543778 * (MenuSquare803F(time - 15) / 64.0f);
            rate = (f32)(8 - (menu->timer - 15)) / 8.0f;
            if (rate < 0.0f) rate = 0.0f;
            else if (rate > 1.0f) rate = 1.0f;
            tu803F_setPaneAlphas(menu, sData2Tags803F, menu->data2Alpha, 24, rate);
            tu803F_setPaneAlphas(menu, sData5Tags803F, menu->data5Alpha, 18, rate);
        } else {
            menu->data2Motion = menu->data5Motion = lbl_80543778;
            tu803F_setPaneAlphas(menu, sData2Tags803F, menu->data2Alpha, 24, 0.0f);
            tu803F_setPaneAlphas(menu, sData5Tags803F, menu->data5Alpha, 18, 0.0f);
        }
    }

    if (menu->timer >= 28) {
        if (*(s32*)((u8*)menu + 0x1cc) == 13) {
            if (*(s32*)((u8*)menu + 0x1c0) == menu->selection + 2) {
                *(s32*)((u8*)menu + 0x1c8) = *(s32*)((u8*)menu + 0x1c4);
                *(s32*)((u8*)menu + 0x1c4) = 13;
                *(s32*)((u8*)menu + 0x350) = 6;
                gGameSharedState[SHARED_FLAG_OFFSET(0x23e)] = 0;
                if (menu->selection == 1 && *(s32*)(gGameSharedState + SHARED_STATE_OFFSET(0x64)) == -1) {
                    u8* game = gGameContext;
                    *(u32*)(game + GAME_RNG_SEED) = *(u32*)(game + GAME_RNG_SEED) * 0x19660d + 0x3c6ef35f;
                    u32 bits = (*(u32*)(game + GAME_RNG_SEED) >> 9) | 0x3f800000;
                    s32 choice = (s32)(lbl_80543748 * (*(f32*)&bits - 1.0f));
                    if (choice >= 3) {
                        choice = 2;
                    }
                    *(s32*)(gGameSharedState + SHARED_STATE_OFFSET(0x64)) = choice;
                }
            } else {
                fn_803F2B78((u8*)menu);
            }
        } else {
            ((u8*)menu)[0x25c] = 0;
            (menu->*lbl_804B0BDC[3])();
        }
    }

    if (menu->timer >= 53) {
        menu->timer = 0;
    }
    ++*(s32*)((u8*)menu + 0x1d0);
    if (*(s32*)((u8*)menu + 0x1d0) >= 30) {
        *(s32*)((u8*)menu + 0x1d0) = 0;
    }

    menu->screen->search(0x506d626162623037ULL)->move(menu->titleX, menu->titleY + menu->titleMotion);
    PaneState_MoveFromCenter(*(void**)((u8*)menu + 0x74), 0.0f, menu->tabMotion);
    menu->screen->search(0x506e6f70623038ULL)->move(menu->rowX[0] + menu->rowMotion[0], menu->rowY[0]);
    menu->screen->search(0x506e6f70623132ULL)->move(menu->rowX[1] + menu->rowMotion[1], menu->rowY[1]);
    menu->screen->search(0x506e6f70623136ULL)->move(menu->rowX[2] + menu->rowMotion[2], menu->rowY[2]);
    menu->screen->search(0x4e646174613032ULL)->move(menu->data2X + menu->data2Motion, menu->data2Y);
    menu->screen->search(0x4e646174613035ULL)->move(menu->data5X + menu->data5Motion, menu->data5Y);
    menu->screen->search(0x4e646174613037ULL)->move(menu->data7X + menu->data5Motion, menu->data7Y);
    rate = menu->screen->search(0x50736375726f3032ULL)->getBounds()->i.y;
    menu->screen->search(0x50736375726f3032ULL)->move(menu->cursorX + menu->rowMotion[menu->selection], rate);
}
#pragma opt_lifetimes reset
#pragma opt_common_subs off
// Player-count menu input (option 0..2 = 2..4 players). A/Start confirms: if the number of
// connected players matches, it enables those players' bits in the global flags (2 bits per
// player in byte 0x83), and it resets the saved state when the choice changed. B backs out;
// D-pad down/up cycles the option.
extern "C" void fn_803FB6F4(u8* p) {
    s32 shift;
    s32 player;
    u8* cfg;

    if (*(s16*)(p + 0x240) != 0) {
        *(s16*)(p + 0x240) += 1;
        if (*(s16*)(p + 0x240) > 10) {
            *(s16*)(p + 0x240) = 0;
        }
    }
    *(s32*)(p + 0x210) += 1;
    if (*(s32*)(p + 0x210) >= 0x1e) {
        *(s32*)(p + 0x210) = 0;
    }
    if (Pad_IsTriggered(gPadState, PAD_BUTTON_A | PAD_BUTTON_START, 1) != 0) {
        *(s32*)(p + 0x1a8) = shift = 0;
        gGameContext[0x7e] = 1;
        if (*(s32*)(p + 0x1c0) == *(s32*)(p + 0x1ac) + 2) {
            for (player = 0; player < 4; player++) {
                if (player < *(s32*)(p + 0x1ac) + 2) {
                    gGameContext[0x82] |= (u8)(1 << player);
                    u8* flags = gGameContext;
                    flags[0x83] &= ~(u8)(3 << shift);
                    flags[0x83] |= (u8)(1 << shift);
                } else {
                    gGameContext[0x82] &= ~(u8)(1 << player);
                    gGameContext[0x83] &= ~(u8)(3 << shift);
                }
                shift += 2;
            }
            *(s32*)(p + 0x1cc) = 0xd;
        }
        *(s32*)(p + 0x210) = 0;
        *(s16*)(p + 0x240) = 0;
        *(s32*)(p + 0x1d0) = 5;
        *(s32*)(p + 0x1c8) = *(s32*)(p + 0x1c4);
        *(s32*)(p + 0x1c4) = 2;
        cfg = gGameSharedState;
        if (*(s32*)(p + 0x1ac) != cfg[SHARED_FLAG_OFFSET(0x23d)]) {
            *(s32*)(cfg + SHARED_STATE_OFFSET(0x140)) = 0;
            *(s32*)(cfg + SHARED_STATE_OFFSET(0x144)) = 0;
            *(s32*)(cfg + SHARED_STATE_OFFSET(0x148)) = 0;
            *(s32*)(cfg + SHARED_STATE_OFFSET(0x14c)) = 0;
            *(s32*)(cfg + SHARED_STATE_OFFSET(0x64)) = -1;
            fn_80403680(cfg);
        }
        cfg[SHARED_FLAG_OFFSET(0x23d)] = *(s32*)(p + 0x1ac);
        PlayMenuSound(gSoundMgr, 0xb, -1);
    } else if (Pad_IsTriggered(gPadState, PAD_BUTTON_B, 1) != 0) {
        *(s32*)(p + 0x350) = 2;
        PlayMenuSound(gSoundMgr, 0xc, -1);
    } else if (Pad_IsRepeated(gPadState, PAD_BUTTON_DOWN, 1) != 0) {
        *(s32*)(p + 0x1ac) += 1;
        if (*(s32*)(p + 0x1ac) >= 3) {
            *(s32*)(p + 0x1ac) = 0;
        }
        *(s16*)(p + 0x240) = 1;
        *(s32*)(p + 0x1d0) = 0x1e;
        PlayMenuSound(gSoundMgr, 0x26, -1);
    } else if (Pad_IsRepeated(gPadState, PAD_BUTTON_UP, 1) != 0) {
        *(s32*)(p + 0x1ac) -= 1;
        if (*(s32*)(p + 0x1ac) < 0) {
            *(s32*)(p + 0x1ac) = 2;
        }
        *(s16*)(p + 0x240) = 1;
        *(s32*)(p + 0x1d0) = 0x1e;
        PlayMenuSound(gSoundMgr, 0x26, -1);
    }
    *(s32*)(p + 0x1d0) += 1;
    if (*(s32*)(p + 0x1d0) >= 0x3c) {
        *(s32*)(p + 0x1d0) = 0;
    }
}
#pragma opt_common_subs on
#pragma opt_lifetimes off
extern "C" void fn_803FB9E4(T803FC46C* menu) {
    u8* base = (u8*)lbl_80478A60;
    f32 fade;
    f32 rate;
    f32 x;
    menu->timer++;
    s32 titleTime = menu->timer;
    if (titleTime > 0) {
        if (titleTime < 25) {
            rate = MenuSquare803F(25 - titleTime) / 625.0f;
            menu->titleMotion = lbl_80543770 * rate;
            fade = (f32)menu->timer / 25.0f;
            if (fade < 0.0f) fade = 0.0f;
            else if (fade > 1.0f) fade = 1.0f;
            tu803F_setPaneAlphas(menu, (u64*)(base + 0xb8), menu->titleAlpha, 20, fade);
        } else {
            menu->titleMotion = 0.0f;
            tu803F_setPaneAlphas(menu, (u64*)(base + 0xb8), menu->titleAlpha, 20, 1.0f);
        }
    }
    s32 tabTime = menu->timer;
    if (tabTime > 25) {
        if (tabTime < 45) {
            x = MenuSquare803F(20 - (tabTime - 25)) / 400.0f;
            menu->tabMotion = lbl_80543768 * x;
        } else {
            menu->tabMotion = 0.0f;
        }
    }
    for (s32 k = 0; k < 3; k++) {
        s32 rowTime = menu->timer;
        if (rowTime > (int)k * 5) {
            if (rowTime < k * 5 + 10) {
                rate = MenuSquare803F(10 - (rowTime - k * 5)) / 100.0f;
                menu->rowMotion[k] = lbl_80543774 * rate;
                fade = (f32)(menu->timer - k * 5) / 10.0f;
                if (fade < 0.0f) fade = 0.0f;
                else if (fade > 1.0f) fade = 1.0f;
                tu803F_setPaneAlphas(menu, (u64*)(base + 0x158) + k * 6, (u8*)menu + 0x273 + k * 6, 6, fade);
            } else {
                menu->rowMotion[k] = 0.0f;
                tu803F_setPaneAlphas(menu, (u64*)(base + 0x158) + k * 6, (u8*)menu + 0x273 + k * 6, 6, 1.0f);
            }
        }
    }
    s32 time = menu->timer;
    if (time > 0) {
        if (time < 15) {
            rate = MenuSquare803F(15 - time) / 225.0f;
            menu->data2Motion = menu->data5Motion = lbl_80543778 * rate;
            fade = (f32)menu->timer / 15.0f;
            if (fade < 0.0f) fade = 0.0f;
            else if (fade > 1.0f) fade = 1.0f;
            tu803F_setPaneAlphas(menu, (u64*)(base + 0x1e8), menu->data2Alpha, 24, fade);
            tu803F_setPaneAlphas(menu, (u64*)(base + 0x2a8), menu->data5Alpha, 18, fade);
        } else {
            menu->data2Motion = menu->data5Motion = 0.0f;
            tu803F_setPaneAlphas(menu, (u64*)(base + 0x1e8), menu->data2Alpha, 24, 1.0f);
            tu803F_setPaneAlphas(menu, (u64*)(base + 0x2a8), menu->data5Alpha, 18, 1.0f);
        }
    }
    if (menu->timer >= 75) {
        menu->timer = 0;
        *(s32*)((u8*)menu + 0x1c8) = *(s32*)((u8*)menu + 0x1c4);
        *(s32*)((u8*)menu + 0x1c4) = 1;
    }
    menu->screen->search(0x506d626162623037ULL)->move(menu->titleX, menu->titleY + menu->titleMotion);
    PaneState_MoveFromCenter(*(void**)((u8*)menu + 0x74), 0.0f, menu->tabMotion);
    J2DPane* pane = menu->screen->search(0x00506e6f70623038ULL);
    x = menu->rowX[0] + menu->rowMotion[0];
    pane->move(x, menu->rowY[0]);
    pane = menu->screen->search(0x00506e6f70623132ULL);
    x = menu->rowX[1] + menu->rowMotion[1];
    pane->move(x, menu->rowY[1]);
    pane = menu->screen->search(0x00506e6f70623136ULL);
    x = menu->rowX[2] + menu->rowMotion[2];
    pane->move(x, menu->rowY[2]);
    pane = menu->screen->search(0x004e646174613032ULL);
    x = menu->data2X + menu->data2Motion;
    pane->move(x, menu->data2Y);
    pane = menu->screen->search(0x004e646174613035ULL);
    x = menu->data5X + menu->data5Motion;
    pane->move(x, menu->data5Y);
    pane = menu->screen->search(0x004e646174613037ULL);
    x = menu->data7X + menu->data5Motion;
    pane->move(x, menu->data7Y);
    fade = menu->screen->search(0x50736375726f3032ULL)->getBounds()->i.y;
    menu->screen->search(0x50736375726f3032ULL)->move(menu->cursorX + menu->rowMotion[menu->selection], fade);
}
#pragma opt_lifetimes reset
#pragma opt_common_subs off

#pragma opt_common_subs reset
extern "C" void SoundSource_UpdatePositionAndTimers(void* p);
extern "C" s32 PlayerIndexToPadChannel(s32 i);
extern "C" u8 Pad_IsGbaActive(void* a, s32 b);
extern "C" void* gPadState;
struct T803FC304;
typedef void (T803FC304::*PMF803FC304)();
extern PMF803FC304 lbl_804B0D14[];
extern "C" void fn_803FC304(u8* p) {
    s32 i;

    *(s32*)(p + 0x1c0) = 0;
    for (i = 0; i < 4; i++) {
        if (i <= *(s32*)(p + 0x1ac) + 1) {
            if (Pad_IsGbaActive(gPadState, PlayerIndexToPadChannel(i))) {
                gGameContext[0x82] |= (u8)(1 << (i + 4));
                *(s32*)(p + 0x1c0) += 1;
            } else {
                gGameContext[0x82] &= ~(u8)(1 << (i + 4));
            }
        } else {
            gGameContext[0x82] &= ~(u8)(1 << (i + 4));
        }
    }
    if (p[0x25e] == 0 || *(s32*)(p + 0x1c4) == 4) {
        if (*(s32*)(p + 0x1c4) != 0xd) {
            (((T803FC304*)p)->*lbl_804B0D14[*(s32*)(p + 0x1c4)])();
        } else {
            (((T803FC304*)p)->*lbl_804B0D14[*(s32*)(p + 0x1c8)])();
        }
        for (i = 0; i < 4; i++, p += 4) {
            SoundSource_UpdatePositionAndTimers(*(void**)(p + 0x78));
        }
    }
}

extern "C" void Graphics_SetOrthoPort(void*);
extern "C" void draw__9J2DScreenFffPC14J2DGrafContext(void*, f32, f32, void*);
extern void* gGraphicsMgr;
extern const f32 lbl_8054372C;
extern const f32 lbl_8054374C;
extern const f32 lbl_80543750;
struct T803FC46C;
typedef void (T803FC46C::*PMF803FC46C)();
extern PMF803FC46C lbl_804B0E4C[];
extern PMF803FC46C lbl_804B0BDC[];
extern "C" void fn_803FC46C(u8* p) {
    Graphics_SetOrthoPort(gGraphicsMgr);
    draw__9J2DScreenFffPC14J2DGrafContext(*(void**)(p + 0x14), lbl_8054372C, lbl_8054372C, ((void**)gGraphicsMgr)[4]);
    if (*(s32*)(p + 0x1c4) != 0xd) {
        (((T803FC46C*)p)->*lbl_804B0E4C[*(s32*)(p + 0x1c4)])();
    } else {
        (((T803FC46C*)p)->*lbl_804B0E4C[*(s32*)(p + 0x1c8)])();
    }
    u8 state = p[0x25e];
    if (state != 0) {
        switch (state) {
        case 1:
            if (p[0x25d] >= 0xf5) {
                p[0x25d] = 0xff;
                p[0x25e] = 2;
                (((T803FC46C*)p)->*lbl_804B0BDC[*(s32*)(p + 0x1cc)])();
            } else {
                p[0x25d] += 10;
            }
            break;
        case 2:
            if (p[0x25d] <= 10) {
                p[0x25d] = 0;
                p[0x25e] = 0;
            } else {
                p[0x25d] -= 10;
            }
            break;
        }
        Graphics_SetOrthoPort(gGraphicsMgr);
        ((Tu803FVObj*)*(void**)(p + 0x5c))->v9(p[0x25d]);
        ((Tu803FVObj*)*(void**)(p + 0x5c))->v59(0, 0, 0, lbl_8054372C, lbl_8054372C, lbl_8054374C, lbl_80543750);
    }
}

extern "C" void MsgWindow_ResetOffscreen(void* a);
extern "C" void fn_803F267C(u8* p);
// Menu: enter state 4. With `skip`, jumps to sub-state 7 at once; otherwise counts how many
// players beyond the first two are present (0x1ac), resets the sub-state and timers, and puts
// the slide-in panes (Pmbabb07, Pnopb08/12/16, Ndata02/05/07) at their off-screen start offsets.
extern "C" void fn_803FC5E4(u8* menu, u8 skip) {
    s32 port;

    MsgWindow_ResetOffscreen(gMsgWindow);
    if (skip) {
        *(s32*)(menu + 0x1c4) = 7;
        fn_803F267C(menu);
    } else {
        if (Pad_IsGbaActive(gPadState, PlayerIndexToPadChannel(0))) {
            if (Pad_IsGbaActive(gPadState, PlayerIndexToPadChannel(1))) {
                *(s32*)(menu + 0x1ac) = 0;
                port = 2;
                do {
                    if (!Pad_IsGbaActive(gPadState, PlayerIndexToPadChannel(port))) {
                        break;
                    }
                    port++;
                    *(s32*)(menu + 0x1ac) += 1;
                } while (port < 4);
            }
        }
        *(s32*)(menu + 0x1c4) = 0;

        *(f32*)(menu + 0x110) = lbl_80543770;
        (*(J2DPane**)(menu + 4))->search(0x506d626162623037ULL /* "Pmbabb07" */)->move(*(f32*)(menu + 0x108), *(f32*)(menu + 0x10c) + *(f32*)(menu + 0x110));

        *(f32*)(menu + 0x114) = lbl_80543768;
        PaneState_MoveFromCenter(*(void**)(menu + 0x74), lbl_8054372C, *(f32*)(menu + 0x114));

        *(f32*)(menu + 0x130) = lbl_80543774;
        (*(J2DPane**)(menu + 4))->search(0x00506e6f70623038ULL /* "Pnopb08" */)->move(*(f32*)(menu + 0x118) + *(f32*)(menu + 0x130), *(f32*)(menu + 0x124));

        *(f32*)(menu + 0x134) = lbl_80543774;
        (*(J2DPane**)(menu + 4))->search(0x00506e6f70623132ULL /* "Pnopb12" */)->move(*(f32*)(menu + 0x11c) + *(f32*)(menu + 0x134), *(f32*)(menu + 0x128));

        *(f32*)(menu + 0x138) = lbl_80543774;
        (*(J2DPane**)(menu + 4))->search(0x00506e6f70623136ULL /* "Pnopb16" */)->move(*(f32*)(menu + 0x120) + *(f32*)(menu + 0x138), *(f32*)(menu + 0x12c));

        *(f32*)(menu + 0x144) = lbl_80543778;
        (*(J2DPane**)(menu + 4))->search(0x004e646174613032ULL /* "Ndata02" */)->move(*(f32*)(menu + 0x13c) + *(f32*)(menu + 0x144), *(f32*)(menu + 0x140));

        *(f32*)(menu + 0x158) = lbl_80543778;
        (*(J2DPane**)(menu + 4))->search(0x004e646174613035ULL /* "Ndata05" */)->move(*(f32*)(menu + 0x148) + *(f32*)(menu + 0x158), *(f32*)(menu + 0x14c));

        (*(J2DPane**)(menu + 4))->search(0x004e646174613037ULL /* "Ndata07" */)->move(*(f32*)(menu + 0x150) + *(f32*)(menu + 0x158), *(f32*)(menu + 0x154));

        *(s32*)(menu + 0x210) = 0;
        *(s32*)(menu + 0x1d0) = 0;
        *(s16*)(menu + 0x240) = 0;
        *(s32*)(menu + 0x1c8) = *(s32*)(menu + 0x1c4);
        *(s32*)(menu + 0x1c4) = 0;
    }
    *(s32*)(menu + 0x350) = 4;
}

extern "C" u8 __vt__13Menu_803FC904[];
class T803FC904Obj {
public:
    virtual void v08(s32);
};
struct T803FC904Base { u32 pad[2]; };
class T803FC904Late : public T803FC904Base {
public:
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v30(s32);
};
extern "C" void* __dt__13Menu_803FC904Fv(u8* menu, s16 deleteFlag) {
    // Destroy the shared and per-slot menu objects before optionally freeing the menu.
    int slot;
    u8* slotBase;

    if (menu != 0) {
        *(void**)menu = __vt__13Menu_803FC904;
        if (*(void**)(menu + 0x8) != 0) {
            ((T803FC904Obj*)*(void**)(menu + 0x8))->v08(1);
        }
        *(void**)(menu + 0x8) = 0;
        if (*(void**)(menu + 0x4) != 0) {
            ((T803FC904Obj*)*(void**)(menu + 0x4))->v08(1);
        }
        *(void**)(menu + 0x4) = 0;
        if (*(void**)(menu + 0xc) != 0) {
            ((T803FC904Obj*)*(void**)(menu + 0xc))->v08(1);
        }
        *(void**)(menu + 0xc) = 0;
        if (*(void**)(menu + 0x10) != 0) {
            ((T803FC904Obj*)*(void**)(menu + 0x10))->v08(1);
        }
        *(void**)(menu + 0x10) = 0;
        if (*(void**)(menu + 0x14) != 0) {
            ((T803FC904Obj*)*(void**)(menu + 0x14))->v08(1);
        }
        *(void**)(menu + 0x14) = 0;

        slotBase = menu;
        for (slot = 0; slot < 4; slot++, slotBase += 4) {
            if (*(void**)(slotBase + 0x18) != 0) {
                ((T803FC904Obj*)*(void**)(slotBase + 0x18))->v08(1);
            }
            *(void**)(slotBase + 0x18) = 0;
            if (*(void**)(slotBase + 0x38) != 0) {
                ((T803FC904Obj*)*(void**)(slotBase + 0x38))->v08(1);
            }
            *(void**)(slotBase + 0x38) = 0;
            if (*(void**)(slotBase + 0x28) != 0) {
                ((T803FC904Obj*)*(void**)(slotBase + 0x28))->v08(1);
            }
            *(void**)(slotBase + 0x28) = 0;
            if (*(void**)(slotBase + 0x48) != 0) {
                ((T803FC904Obj*)*(void**)(slotBase + 0x48))->v08(1);
            }
            *(void**)(slotBase + 0x48) = 0;
        }

        if (*(void**)(menu + 0x60) != 0) {
            ((T803FC904Obj*)*(void**)(menu + 0x60))->v08(1);
        }
        *(void**)(menu + 0x60) = 0;

        slotBase = menu;
        for (int slotIndex = 0; slotIndex < 4; slotIndex++, slotBase += 4) {
            if (*(void**)(slotBase + 0x64) != 0) {
                ((T803FC904Obj*)*(void**)(slotBase + 0x64))->v08(1);
            }
            *(void**)(slotBase + 0x64) = 0;
        }

        if (*(void**)(menu + 0x58) != 0) {
            ((T803FC904Obj*)*(void**)(menu + 0x58))->v08(1);
        }
        *(void**)(menu + 0x58) = 0;
        if (*(void**)(menu + 0x5c) != 0) {
            ((T803FC904Obj*)*(void**)(menu + 0x5c))->v08(1);
        }
        *(void**)(menu + 0x5c) = 0;

        slotBase = menu;
        for (int slotIndex = 0; slotIndex < 4; slotIndex++, slotBase += 4) {
            if (*(void**)(slotBase + 0x78) != 0) {
                ((T803FC904Late*)*(void**)(slotBase + 0x78))->v30(1);
            }
            *(void**)(slotBase + 0x78) = 0;
        }

        if (deleteFlag > 0) {
            delete menu;
        }
    }
    return menu;
}

#include "dolphin/os/OSFastCast.h"
extern "C" u8* gMsgMgr;
extern "C" u8 lbl_804AF86C[];
extern "C" void* load__20J2DAnmLoaderDataBaseFPCv(const void* data);
extern "C" void PaneState_Init(void* self, void* pane);
extern "C" void fn_804372C4(void* self);
extern "C" void fn_80440D78(void* p, void* r);
extern "C" void fn_80440CE4(void* p, void* r);
static inline JUTFont* MenuFont803F() { return *(JUTFont**)(gMsgMgr + MSG_MGR_FONT); }
static inline int MenuFadeAlpha803F(u8 alpha, const f32 factor) { return (f32)alpha * factor; }
#define MENU_PANE_803FC(off, tag) ((*(J2DPane**)(self + (off)))->search(tag))
// Scales the alpha of `count` panes of one screen from the values saved at `alphas`.
static inline void MenuFadePanes803F(u8* self, const s32 screen, const u64*& tags, const s32 count, const s32 alphas, const f32 fade) {
    for (int i = 0; i < count; i++, tags++) {
        J2DPane* pane = MENU_PANE_803FC(screen, *tags);
        ((Tu803FVObj*)pane)->v9(MenuFadeAlpha803F(self[alphas + i], fade));
    }
}
// The same for one row of a table of panes: `row` points `alphas` bytes before the row's saved values.
static inline void MenuFadeRow803F(u8* self, const s32 screen, const u64*& tags, const s32 count, u8*& row, const s32 alphas, const f32 fade) {
    for (int i = 0; i < count; i++, row++, tags++) {
        J2DPane* pane = MENU_PANE_803FC(screen, *tags);
        ((Tu803FVObj*)pane)->v9(MenuFadeAlpha803F(row[alphas], fade));
    }
}
#define MENU_BOUNDS_803FC(off, tag) ((f32*)getBounds__7J2DPaneFv(MENU_PANE_803FC(off, tag)))
#pragma opt_loop_invariants off
extern "C" void* __ct__13Menu_803FCBC4Fv(u8* self) {
    struct FadeRow {
        static inline void applyAt(u8* p, s32 screen, const u64* names, const u8* row, s32 offset, s32 n, f32 factor) {
            for (s32 j = 0; j < n; j++) {
                const u8* alpha = row + j;
                J2DPane* pane = (*(J2DPane**)(p + screen))->search(names[j]);
                u8 saved = alpha[offset];
                ((Tu803FVObj*)pane)->v9(MenuFadeAlpha803F(alpha[offset], factor));
            }
        }
    };
    struct MenuAction803FC {
        u8 data[0x70];
        MenuAction803FC() { fn_804372C4(this); }
    };
    u8* base = (u8*)lbl_80478A60;
    *(void**)self = __vt__13Menu_803FC904;
    *(s32*)(self + 0x1a4) = 0;
    *(s32*)(self + 0x1a8) = 0;
    *(s32*)(self + 0x1ac) = *(u8*)(gGameSharedState + SHARED_FLAG_OFFSET(0x23d));
    *(s32*)(self + 0x1c0) = 0;
    *(u8*)(self + 0x252) = 0;
    *(u8*)(self + 0x25b) = 0;
    *(u8*)(self + 0x25c) = 0;
    *(s32*)(self + 0x1c8) = 0;
    *(s32*)(self + 0x1c4) = 0;
    *(s32*)(self + 0x1cc) = 0;
    for (int i = 0; i < 4; i++) {
        *(s32*)(self + 0x1d0 + i * 4) = 0;
        *(s32*)(self + 0x1e0 + i * 4) = fn_80403414(i);
        *(s32*)(self + 0x1f0 + i * 4) = fn_804033D4(i);
        *(s32*)(self + 0x200 + i * 4) = fn_8040336C(i);
        *(s32*)(self + 0x210 + i * 4) = 0;
        *(s32*)(self + 0x1b0 + i * 4) = 1;
        *(s16*)(self + 0x240 + i * 2) = 0;
    }
    *(s16*)(self + 0x248) = 0;
    *(s16*)(self + 0x24a) = 0;
    *(u8*)(self + 0x25e) = 0;
    *(u8*)(self + 0x25d) = 0;
    *(s16*)(self + 0x24c) = 0;
    *(s32*)(self + 0x350) = 4;

    *(J2DScreen**)(self + 4) = new J2DScreen;
    (*(J2DScreen**)(self + 4))->setPriority((char*)base + MENU_SLOT_OFFSET(0xf6c), 0x1100000, *(JKRArchive**)(gGameSharedState + SHARED_STATE_OFFSET(0x28)));
    *(J2DScreen**)(self + 8) = new J2DScreen;
    (*(J2DScreen**)(self + 8))->setPriority((char*)base + MENU_SLOT_OFFSET(0xf80), 0x1100000, *(JKRArchive**)(gGameSharedState + SHARED_STATE_OFFSET(0x28)));
    *(J2DScreen**)(self + 0xc) = new J2DScreen;
    (*(J2DScreen**)(self + 0xc))->setPriority((char*)base + MENU_SLOT_OFFSET(0xf90), 0x1100000, *(JKRArchive**)(gGameSharedState + SHARED_STATE_OFFSET(0x28)));
    *(J2DScreen**)(self + 0x10) = new J2DScreen;
    (*(J2DScreen**)(self + 0x10))->setPriority((char*)base + MENU_SLOT_OFFSET(0xfa4), 0x1100000, *(JKRArchive**)(gGameSharedState + SHARED_STATE_OFFSET(0x28)));
    *(J2DScreen**)(self + 0x14) = new J2DScreen;
    (*(J2DScreen**)(self + 0x14))->setPriority((char*)base + MENU_SLOT_OFFSET(0xfb4), 0x1100000, *(JKRArchive**)(gGameSharedState + SHARED_STATE_OFFSET(0x28)));
    for (int i = 0; i < 4; i++) {
        *(J2DScreen**)(self + 0x18 + i * 4) = new J2DScreen;
        (*(J2DScreen**)(self + 0x18 + i * 4))->setPriority((char*)base + MENU_SLOT_OFFSET(0xfc4), 0x1100000, *(JKRArchive**)(gGameSharedState + SHARED_STATE_OFFSET(0x28)));
        *(J2DScreen**)(self + 0x28 + i * 4) = new J2DScreen;
        (*(J2DScreen**)(self + 0x28 + i * 4))->setPriority((char*)base + MENU_SLOT_OFFSET(0xfdc), 0x1100000, *(JKRArchive**)(gGameSharedState + SHARED_STATE_OFFSET(0x28)));
        ((J2DPicture*)(*(J2DPane**)(self + 0x28 + i * 4))->search(0x0050636361613030ULL))->setBlackWhite(JUtility::TColor(0x82, 0x82, 0xa0, 0xff), JUtility::TColor(0x82, 0x82, 0xa0, 0x00));
    }

    OSInitFastCast();

    void* resource = fn_804031C4('SCRN', base + MENU_SLOT_OFFSET(0xff4));
    void* dataAnm = fn_804031C4('SCRN', base + MENU_SLOT_OFFSET(0x100c));
    const u64* playerNames = MENU_SLOT_TAGS(base, 0x918);
    for (int i = 0; i < 4; i++) {
        *(void**)(self + 0x38 + i * 4) = load__20J2DAnmLoaderDataBaseFPCv(resource);
        *(void**)(self + 0x48 + i * 4) = load__20J2DAnmLoaderDataBaseFPCv(dataAnm);
        (*(J2DPane**)(self + 0x18 + i * 4))->search(0x4e554c4c5f303031ULL)->setAnimation(*(J2DAnmTransform**)(self + 0x38 + i * 4));
        (*(J2DPane**)(self + 0x28 + i * 4))->search(0x4e64617461793030ULL)->setAnimation(*(J2DAnmTransform**)(self + 0x48 + i * 4));
        *(s32*)(self + 0x220 + i * 4) = 0;
        *(s32*)(self + 0x230 + i * 4) = 0;
        MENU_PANE_803FC(8, playerNames[i])->hide();
    }
    *(s16*)(self + 0x24e) = -1;
    *(s16*)(self + 0x250) = -1;

    const u64* panelNames = (u64*)(base + 0xb8);
    for (int i = 0; i < 20; i++) {
        self[0x25f + i] = *((u8*)MENU_PANE_803FC(4, panelNames[i]) + 0xb2);
    }
    const u64 (*rowNames)[6] = (const u64 (*)[6])(base + 0x158);
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 6; j++) {
            self[0x273 + i * 6 + j] = *((u8*)MENU_PANE_803FC(4, rowNames[i][j]) + 0xb2);
        }
    }
    const u64* itemNames = (u64*)(base + 0x1e8);
    for (int i = 0; i < 24; i++) {
        self[0x285 + i] = *((u8*)MENU_PANE_803FC(4, itemNames[i]) + 0xb2);
    }
    const u64* miscNames = (u64*)(base + 0x2a8);
    for (int i = 0; i < 18; i++) {
        self[0x29d + i] = *((u8*)MENU_PANE_803FC(4, miscNames[i]) + 0xb2);
    }
    MenuFadePanes803F(self, 4, panelNames, 20, 0x25f, lbl_8054372C);
    for (int i = 0; i < 4; i++, rowNames++) {
        FadeRow::applyAt(self, 4, *rowNames, self + i * 6, 0x273, 6, lbl_8054372C);
    }
    MenuFadePanes803F(self, 4, itemNames, 24, 0x285, lbl_8054372C);
    MenuFadePanes803F(self, 4, miscNames, 18, 0x29d, lbl_8054372C);

    *(u8*)(self + 0x258) = 0x9c;
    *(f32*)(self + 0xec) = MENU_BOUNDS_803FC(4, 0x50736375726f3032ULL)[0];
    *(f32*)(self + 0xf0) = MENU_BOUNDS_803FC(4, 0x50736375726f3032ULL)[1];
    *(f32*)(self + 0x108) = MENU_BOUNDS_803FC(4, 0x506d626162623037ULL)[0];
    *(f32*)(self + 0x10c) = MENU_BOUNDS_803FC(4, 0x506d626162623037ULL)[1];
    *(f32*)(self + 0x110) = lbl_8054372C;
    *(f32*)(self + 0x114) = lbl_8054372C;
    *(f32*)(self + 0x118) = MENU_BOUNDS_803FC(4, 0x00506e6f70623038ULL)[0];
    *(f32*)(self + 0x124) = MENU_BOUNDS_803FC(4, 0x00506e6f70623038ULL)[1];
    *(f32*)(self + 0x130) = lbl_8054372C;
    *(f32*)(self + 0x11c) = MENU_BOUNDS_803FC(4, 0x00506e6f70623132ULL)[0];
    *(f32*)(self + 0x128) = MENU_BOUNDS_803FC(4, 0x00506e6f70623132ULL)[1];
    *(f32*)(self + 0x134) = lbl_8054372C;
    *(f32*)(self + 0x120) = MENU_BOUNDS_803FC(4, 0x00506e6f70623136ULL)[0];
    *(f32*)(self + 0x12c) = MENU_BOUNDS_803FC(4, 0x00506e6f70623136ULL)[1];
    *(f32*)(self + 0x138) = lbl_8054372C;
    *(f32*)(self + 0x13c) = MENU_BOUNDS_803FC(4, 0x004e646174613032ULL)[0];
    *(f32*)(self + 0x140) = MENU_BOUNDS_803FC(4, 0x004e646174613032ULL)[1];
    *(f32*)(self + 0x144) = lbl_8054372C;
    *(f32*)(self + 0x148) = MENU_BOUNDS_803FC(4, 0x004e646174613035ULL)[0];
    *(f32*)(self + 0x14c) = MENU_BOUNDS_803FC(4, 0x004e646174613035ULL)[1];
    *(f32*)(self + 0x150) = MENU_BOUNDS_803FC(4, 0x004e646174613037ULL)[0];
    *(f32*)(self + 0x154) = MENU_BOUNDS_803FC(4, 0x004e646174613037ULL)[1];
    *(f32*)(self + 0x158) = lbl_8054372C;

    const u64* slotNames = (u64*)(base + MENU_PLAYER_OFFSET(0x7d8));
    const u64 (*slotParts)[4] = (const u64 (*)[4])(base + MENU_SLOT_OFFSET(0x898));
    for (int i = 0; i < 4; i++) {
        MENU_PANE_803FC(8, slotNames[i])->hide();
        for (int j = 0; j < 2; j++) {
            MENU_PANE_803FC(8, slotParts[i][j])->hide();
        }
    }
    const u64* frameNames = (u64*)(base + 0x338);
    for (int i = 0; i < 11; i++) {
        self[0x2af + i] = *((u8*)MENU_PANE_803FC(8, frameNames[i]) + 0xb2);
    }
    const u64* headNames = (u64*)(base + 0x390);
    for (int i = 0; i < MENU_HEAD_COUNT; i++) {
        self[0x2ba + i] = *((u8*)MENU_PANE_803FC(8, headNames[i]) + 0xb2);
    }
    const u64* bodyNames = (u64*)(base + MENU_BODY_TAGS);
    for (int i = 0; i < MENU_BODY_COUNT; i++) {
        self[0x2c4 + i] = *((u8*)MENU_PANE_803FC(8, bodyNames[i]) + 0xb2);
    }
    const u64 (*playerRows)[9] = (const u64 (*)[9])(base + MENU_PLAYER_OFFSET(0x4d0));
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 9; j++) {
            self[0x2ee + i * 9 + j] = *((u8*)MENU_PANE_803FC(8, playerRows[i][j]) + 0xb2);
        }
    }
    self[0x253] = *((u8*)MENU_PANE_803FC(8, *MENU_SLOT_TAGS(base, 0x7f8)) + 0xb2);
    self[0x254] = *((u8*)MENU_PANE_803FC(8, *MENU_SLOT_TAGS(base, 0x818)) + 0xb2);
    self[0x255] = *((u8*)MENU_PANE_803FC(8, *MENU_SLOT_TAGS(base, 0x838)) + 0xb2);
#if defined(VERSION_G4SJ01)
    self[0x256] = *((u8*)MENU_PANE_803FC(8, *(const u64*)(base + 0x858)) + 0xb2);
    self[0x257] = *((u8*)MENU_PANE_803FC(8, *(const u64*)(base + 0x878)) + 0xb2);
#endif
    MenuFadePanes803F(self, 8, frameNames, 11, 0x2af, lbl_8054372C);
    MenuFadePanes803F(self, 8, headNames, MENU_HEAD_COUNT, 0x2ba, lbl_8054372C);
    MenuFadePanes803F(self, 8, bodyNames, MENU_BODY_COUNT, 0x2c4, lbl_8054372C);
    for (int i = 0; i < 4; i++, playerRows++) {
        FadeRow::applyAt(self, 8, *playerRows, self + i * 9, 0x2ee, 9, lbl_8054372C);
    }
#if defined(VERSION_G4SJ01)
    MENU_PANE_803FC(8, 'Ptgba03')->hide();
    MENU_PANE_803FC(8, 'Ptgba04')->hide();
    MENU_PANE_803FC(8, 'Ptcon03')->hide();
    MENU_PANE_803FC(8, 'Ptcon04')->hide();
#endif
    ((J2DTextBox*)MENU_PANE_803FC(8, 0x5474656e3032ULL))->setFont(MenuFont803F());
    ((J2DTextBox*)MENU_PANE_803FC(8, 0x5474656e3031ULL))->setFont(MenuFont803F());
    ((J2DTextBox*)MENU_PANE_803FC(8, 0x54746b673032ULL))->setFont(MenuFont803F());
    ((J2DTextBox*)MENU_PANE_803FC(8, 0x54746b673031ULL))->setFont(MenuFont803F());
    FORMAT_PANE_MESSAGE(MENU_PANE_803FC(8, 0x5474656e3032ULL), 0xa6);
    FORMAT_PANE_MESSAGE(MENU_PANE_803FC(8, 0x5474656e3031ULL), 0xa6);
    *(f32*)(self + 0x94) = MENU_BOUNDS_803FC(8, 0x004e646174613033ULL)[0];
    *(f32*)(self + 0x98) = MENU_BOUNDS_803FC(8, 0x004e646174613033ULL)[1];
    *(f32*)(self + 0x9c) = lbl_8054372C;
    *(f32*)(self + 0xa0) = MENU_BOUNDS_803FC(8, 0x004e646174613035ULL)[0];
    *(f32*)(self + 0xa4) = MENU_BOUNDS_803FC(8, 0x004e646174613035ULL)[1];
    *(f32*)(self + 0xa8) = lbl_8054372C;
    *(f32*)(self + 0xac) = MENU_BOUNDS_803FC(8, 0x004e646174613036ULL)[0];
    *(f32*)(self + 0xb0) = MENU_BOUNDS_803FC(8, 0x004e646174613036ULL)[1];
    *(f32*)(self + 0xb4) = lbl_8054372C;
    *(f32*)(self + 0xb8) = lbl_8054372C;
    *(f32*)(self + 0xbc) = MENU_BOUNDS_803FC(8, 0x50706c6c626b3032ULL)[0];
    *(f32*)(self + 0xcc) = MENU_BOUNDS_803FC(8, 0x50706c6c626b3032ULL)[1];
    *(f32*)(self + 0xdc) = lbl_8054372C;
    *(f32*)(self + 0xc0) = MENU_BOUNDS_803FC(8, 0x50706c6c626b3132ULL)[0];
    *(f32*)(self + 0xd0) = MENU_BOUNDS_803FC(8, 0x50706c6c626b3132ULL)[1];
    *(f32*)(self + 0xe0) = lbl_8054372C;
    *(f32*)(self + 0xc4) = MENU_BOUNDS_803FC(8, 0x50706c6c626b3232ULL)[0];
    *(f32*)(self + 0xd4) = MENU_BOUNDS_803FC(8, 0x50706c6c626b3232ULL)[1];
    *(f32*)(self + 0xe4) = lbl_8054372C;
    *(f32*)(self + 0xc8) = MENU_BOUNDS_803FC(8, 0x50706c6c626b3332ULL)[0];
    *(f32*)(self + 0xd8) = MENU_BOUNDS_803FC(8, 0x50706c6c626b3332ULL)[1];
    *(f32*)(self + 0xe8) = lbl_8054372C;

    const u64* ruleNames = (u64*)(base + MENU_PLAYER_OFFSET(0x5f0));
    for (int i = 0; i < 20; i++) {
        self[0x312 + i] = *((u8*)MENU_PANE_803FC(0xc, ruleNames[i]) + 0xb2);
    }
    const u64 (*ruleRows)[5] = (const u64 (*)[5])(base + MENU_PLAYER_OFFSET(0x690));
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 5; j++) {
            self[0x326 + i * 5 + j] = *((u8*)MENU_PANE_803FC(0xc, ruleRows[i][j]) + 0xb2);
        }
    }
    const u64* ruleParts = (u64*)(base + MENU_PLAYER_OFFSET(0x708));
    for (int i = 0; i < 26; i++) {
        self[0x335 + i] = *((u8*)MENU_PANE_803FC(0xc, ruleParts[i]) + 0xb2);
    }
    MenuFadePanes803F(self, 0xc, ruleNames, 20, 0x312, lbl_8054372C);
    for (int i = 0; i < 3; i++, ruleRows++) {
        FadeRow::applyAt(self, 0xc, *ruleRows, self + i * 5, 0x326, 5, lbl_8054372C);
    }
    MenuFadePanes803F(self, 0xc, ruleParts, 26, 0x335, lbl_8054372C);
    *(f32*)(self + 0x15c) = MENU_BOUNDS_803FC(0xc, 0x506d626162623037ULL)[0];
    *(f32*)(self + 0x160) = MENU_BOUNDS_803FC(0xc, 0x506d626162623037ULL)[1];
    *(f32*)(self + 0x164) = lbl_8054372C;
    *(f32*)(self + 0x168) = lbl_8054372C;
    *(f32*)(self + 0x16c) = MENU_BOUNDS_803FC(0xc, 0x0050737461623034ULL)[0];
    *(f32*)(self + 0x178) = MENU_BOUNDS_803FC(0xc, 0x0050737461623034ULL)[1];
    *(f32*)(self + 0x184) = lbl_8054372C;
    *(f32*)(self + 0x170) = MENU_BOUNDS_803FC(0xc, 0x005068616e623034ULL)[0];
    *(f32*)(self + 0x17c) = MENU_BOUNDS_803FC(0xc, 0x005068616e623034ULL)[1];
    *(f32*)(self + 0x188) = lbl_8054372C;
    *(f32*)(self + 0x174) = MENU_BOUNDS_803FC(0xc, 0x507275623034ULL)[0];
    *(f32*)(self + 0x180) = MENU_BOUNDS_803FC(0xc, 0x507275623034ULL)[1];
    *(f32*)(self + 0x18c) = lbl_8054372C;
    *(f32*)(self + 0x190) = MENU_BOUNDS_803FC(0xc, 0x506c69626b6b3033ULL)[0];
    *(f32*)(self + 0x194) = MENU_BOUNDS_803FC(0xc, 0x506c69626b6b3033ULL)[1];
    *(f32*)(self + 0x198) = lbl_8054372C;
    *(u8*)(self + 0x259) = 0x9c;
    *(f32*)(self + 0xf4) = MENU_BOUNDS_803FC(0xc, 0x50736375726f3032ULL)[0];
    *(f32*)(self + 0xf8) = MENU_BOUNDS_803FC(0xc, 0x50736375726f3032ULL)[1];
    *(f32*)(self + 0xfc) = MENU_BOUNDS_803FC(0xc, 0x0050737461623034ULL)[1];
    *(f32*)(self + 0x100) = MENU_BOUNDS_803FC(0xc, 0x005068616e623034ULL)[1];
    *(f32*)(self + 0x104) = MENU_BOUNDS_803FC(0xc, 0x507275623034ULL)[1];
    ((J2DTextBox*)MENU_PANE_803FC(0xc, 0x005472756c653031ULL))->setFont(MenuFont803F());
    ((J2DTextBox*)MENU_PANE_803FC(0xc, 0x5468616e3031ULL))->setFont(MenuFont803F());
    ((J2DTextBox*)MENU_PANE_803FC(0xc, 0x547374613031ULL))->setFont(MenuFont803F());
    MENU_PANE_803FC(0xc, 0x005031706c693031ULL)->hide();
    MENU_PANE_803FC(0xc, 0x005032706c693031ULL)->hide();
    MENU_PANE_803FC(0xc, 0x005032706c693032ULL)->hide();
    MENU_PANE_803FC(0xc, 0x005033706c693031ULL)->hide();
    MENU_PANE_803FC(0xc, 0x005033706c693032ULL)->hide();
    MENU_PANE_803FC(0xc, 0x005033706c693033ULL)->hide();
    MENU_PANE_803FC(0xc, 0x005034706c693031ULL)->hide();
    MENU_PANE_803FC(0xc, 0x005034706c693032ULL)->hide();
    MENU_PANE_803FC(0xc, 0x005034706c693033ULL)->hide();
    MENU_PANE_803FC(0xc, 0x005034706c693034ULL)->hide();
    MENU_PANE_803FC(0xc, 0x506762613032ULL)->hide();
    MENU_PANE_803FC(0xc, 0x50636f6e3032ULL)->show();

    ((J2DTextBox*)MENU_PANE_803FC(0x10, 0x547374723031ULL))->setFont(MenuFont803F());
    ((J2DTextBox*)MENU_PANE_803FC(0x10, 0x547374723032ULL))->setFont(MenuFont803F());
    ((J2DTextBox*)MENU_PANE_803FC(0x10, 0x547374723033ULL))->setFont(MenuFont803F());
    ((J2DTextBox*)MENU_PANE_803FC(0x10, 0x547374723034ULL))->setFont(MenuFont803F());
    FORMAT_PANE_MESSAGE(MENU_PANE_803FC(0x10, 0x547374723031ULL), 0xf5);
    FORMAT_PANE_MESSAGE(MENU_PANE_803FC(0x10, 0x547374723032ULL), 0xf5);
    FORMAT_PANE_MESSAGE(MENU_PANE_803FC(0x10, 0x547374723033ULL), 0xf5);
    FORMAT_PANE_MESSAGE(MENU_PANE_803FC(0x10, 0x547374723034ULL), 0xf5);
    *(u8*)(self + 0x25a) = 0x9c;
    *(f32*)(self + 0x19c) = MENU_BOUNDS_803FC(0x10, 0x5061636375723032ULL)[0];
    *(f32*)(self + 0x1a0) = MENU_BOUNDS_803FC(0x10, 0x5061636375723032ULL)[1];

    void* mover;
    mover = operator new(0x2c);
    if (mover != 0) {
        *(void**)mover = lbl_804AF86C;
    }
    *(void**)(self + 0x60) = mover;
    PaneState_Init(*(void**)(self + 0x60), MENU_PANE_803FC(0x10, 0x5074686162623037ULL));
    mover = operator new(0x2c);
    if (mover != 0) {
        *(void**)mover = lbl_804AF86C;
    }
    *(void**)(self + 0x64) = mover;
    PaneState_Init(*(void**)(self + 0x64), MENU_PANE_803FC(0x10, 0x0050737472623134ULL));
    mover = operator new(0x2c);
    if (mover != 0) {
        *(void**)mover = lbl_804AF86C;
    }
    *(void**)(self + 0x68) = mover;
    PaneState_Init(*(void**)(self + 0x68), MENU_PANE_803FC(0x10, 0x0050737472623234ULL));
    mover = operator new(0x2c);
    if (mover != 0) {
        *(void**)mover = lbl_804AF86C;
    }
    *(void**)(self + 0x6c) = mover;
    PaneState_Init(*(void**)(self + 0x6c), MENU_PANE_803FC(0x10, 0x0050737472623334ULL));
    mover = operator new(0x2c);
    if (mover != 0) {
        *(void**)mover = lbl_804AF86C;
    }
    *(void**)(self + 0x70) = mover;
    PaneState_Init(*(void**)(self + 0x70), MENU_PANE_803FC(0x10, 0x0050737472623434ULL));

    *(void**)(self + 0x74) = *(void**)((u8*)lbl_8053AED8 + 8);
    void* image = GetSharedArchiveResource('TIMG', (char*)base + MENU_SLOT_OFFSET(0x1024));
    fn_80440D78(lbl_8053AED8, image);
    fn_80440CE4(lbl_8053AED8, GetSharedArchiveResource('TIMG', (char*)base + MENU_SLOT_OFFSET(0x1038)));

    *(MenuAction803FC**)(self + 0x58) = new MenuAction803FC;
    resource = GetSharedArchiveResource('TIMG', (char*)base + MENU_SLOT_OFFSET(0x104c));
    *(J2DPicture**)(self + 0x5c) = new J2DPicture((ResTIMG*)resource);
    (*(J2DPicture**)(self + 0x5c))->setBlackWhite(JUtility::TColor(0x000000ff), JUtility::TColor(0x00000000));
    *(f32*)(self + 0x88) = lbl_8054372C;
    *(f32*)(self + 0x8c) = lbl_8054372C;
    *(f32*)(self + 0x90) = lbl_8054372C;
    for (int i = 0; i < 4; i++) {
        *(PlayerSound**)(self + 0x78 + i * 4) = new PlayerSound((s8)i, 0, 0, 8);
    }
    return self;
}
#pragma opt_loop_invariants reset
struct T803FC304 {
    void fn_803F59A0();
    void fn_803F5A0C();
    void fn_803F715C();
    void fn_803F726C();
    void ModeMenu_HandleInput();
    void fn_803F8354();
    void fn_803F8AE4();
    void fn_803F8FBC();
    void fn_803F943C();
    void fn_803F9EA8();
    void fn_803FAA88();
    void fn_803FB6F4();
    void fn_803FB9E4();
};

// Run when the menu enters a state.
PMF803FC46C lbl_804B0BDC[13] = {
    &T803FC46C::DataMenu_ResetPanePositions,
    &T803FC46C::fn_803F3310,
    &T803FC46C::fn_803F32E8,
    &T803FC46C::fn_803F2B78,
    &T803FC46C::fn_803F2B5C,
    &T803FC46C::fn_803F2B48,
    &T803FC46C::fn_803F2AEC,
    &T803FC46C::fn_803F267C,
    &T803FC46C::fn_803F2660,
    &T803FC46C::fn_803F2580,
    &T803FC46C::fn_803F1C70,
    &T803FC46C::fn_803F1C5C,
    &T803FC46C::fn_803F1C18,
};

// Update handlers, indexed by the state at +0x1c4.
PMF803FC304 lbl_804B0D14[13] = {
    &T803FC304::fn_803FB9E4,
    &T803FC304::fn_803FB6F4,
    &T803FC304::fn_803FAA88,
    &T803FC304::fn_803F9EA8,
    &T803FC304::fn_803F943C,
    &T803FC304::fn_803F8AE4,
    &T803FC304::fn_803F8FBC,
    &T803FC304::fn_803F8354,
    &T803FC304::ModeMenu_HandleInput,
    &T803FC304::fn_803F726C,
    &T803FC304::fn_803F715C,
    &T803FC304::fn_803F5A0C,
    &T803FC304::fn_803F59A0,
};

// Draw handlers, indexed by the same state.
PMF803FC46C lbl_804B0E4C[13] = {
    &T803FC46C::fn_803F5410,
    &T803FC46C::fn_803F5410,
    &T803FC46C::fn_803F5410,
    &T803FC46C::fn_803F4120,
    &T803FC46C::fn_803F4120,
    &T803FC46C::fn_803F4120,
    &T803FC46C::fn_803F4120,
    &T803FC46C::fn_803F38A4,
    &T803FC46C::fn_803F38A4,
    &T803FC46C::fn_803F38A4,
    &T803FC46C::fn_803F35B0,
    &T803FC46C::fn_803F35B0,
    &T803FC46C::fn_803F358C,
};

#pragma opt_propagation on
#include "JSystem/JAudio/JASFakeMatchFSA.h"
