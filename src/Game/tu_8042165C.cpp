#include "Game/PalMenuLayout.h"
#include "types.h"
#include "JSystem/JGeometry/Box.h"
#include "JSystem/JUtility/TColor.h"

struct HudPlayerState {
    u8 pad[0x89];
    u8 visible;
    u8 tail[0x3e];
};

class J2DOrthoGraph {
public:
    J2DOrthoGraph(f32 x, f32 y, f32 width, f32 height, f32 near, f32 far);
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void setPort();
    void setOrtho(const JGeometry::TBox2<f32>&, f32, f32);
    void setOrtho(f32 l, f32 t, f32 w, f32 h, f32 n, f32 f) {
        JGeometry::TBox2<f32> ortho(l, t, l + w, t + h);
        setOrtho(ortho, n, f);
    }

    u8 data[0xd0];
};
// The video manager's render mode sizes.
static inline s32 HudVideoWidth(u8* video) { return *(u16*)(*(u8**)(video + 4) + 4); }
static inline s32 HudVideoHeight(u8* video) { return *(u16*)(*(u8**)(video + 4) + 6); }

class J2DGrafContext;
class J2DScreen {
public:
    J2DScreen();
    void draw(f32, f32, const J2DGrafContext*);

    u8 data[0x118];
};

extern "C" void Graphics_SetOrthoPort(void*);
extern u8* gGraphicsMgr;
extern const f32 lbl_80543A40;
extern const f32 lbl_80543A44;
extern const f32 lbl_80543A48;
extern const f32 lbl_80543A4C;

extern u8* gGameContext;

extern u8 gGameSharedState[];
static inline s32* HudCounts() { return (s32*)gGameSharedState; }
extern "C" u32 fn_80237774(s32 i);
extern "C" u8 IsPlayerLinked(s32 i);
extern "C" s32 GetPlayerLinkTargetIndex(s32 i);
extern "C" u32 fn_80236100(s32 i);
extern "C" void __dl__FPv(void* this_);
extern void* lbl_804B146C[];

// Sub-object whose virtual slots 9 and 15 are called by Hud_FadePlayerWindow.
struct SubObj {
    virtual void w00();
    virtual void w01();
    virtual void w02();
    virtual void w03();
    virtual void w04();
    virtual void w05();
    virtual void w06();
    virtual void w07(s32 v);
    virtual void w08();
    virtual void w09();
    virtual void w10();
    virtual void w11();
    virtual void w12();
    virtual SubObj* w13(u64 x);
};
extern const u8 lbl_8048E1B8[];
enum {
    HUD_SPOT_PLAYER_COUNT = 4,
    HUD_SPOT_COUNT = 10,
    HUD_SPOT_NONE = 0xff,
    HUD_SPOT_TV_ROOM_COUNT = 8,  // rooms 0-7 are on the TV, 8 and up on a GBA
    HUD_SPOT_STAY_FRAMES = 60,   // how long a window keeps its spot
    HUD_SPOT_PAUSE_FRAMES = 120, // timer value at which a window without a spot stops counting
};

// Which of the ten HUD spots each player's window may move to.
struct HudSpotState {
    /* 0x000 */ u8 pad0[0x198];
    /* 0x198 */ s32 timers[4];   // frames since the player's window took its spot
    /* 0x1A8 */ u8 pad1a8[0x48];
    /* 0x1F0 */ u16 blocked[4];  // bit n: this player's window can't go to spot n
    /* 0x1F8 */ u8 pad1f8[0x55];
    /* 0x24D */ u8 spot[4];      // index into hudSpotX / hudSpotY, or HUD_SPOT_NONE
    /* 0x251 */ u8 lastSpot[4];  // the spot it had before
};
struct HudSpotTables {
    u8 pad0[0xfd0];
    f32 x[10];
    f32 y[10];
    u8 order[4][10];
};
struct HudAlphaTags {
u8 pad0[0x148];
u64 meter[4][4];
u64 badge[4][3];
u64 heart0[4][8];
u64 heart1[4][8];
u64 heart2[4][8];
u64 heart3[4][8];
u64 item0[4][3];
u64 item1[4][3];
u64 digit0[4][12];
u64 digit1[4][12];
u64 pair[4][2];
u64 timer0[4][5];
u64 timer1[4][5];
u64 icon[4][6];
u64 extra[4][2];
u8 padc68[0x140];
u64 side[4][1];
u64 status[4][1];
u8 padde8[0x40];
u64 a[4][1];
u64 b[4][1];
u8 pade68[0x60];
u64 c[4][1];
u64 d[4][1];
u64 e[4][1];
u64 f[4][1];
};

struct HeartPane {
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
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual u8* search(u64);
    virtual void v14();
    virtual void v15();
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
    virtual bool append(u32, f32);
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
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void set(f32, f32, f32, f32, f32, f32, f32, f32);
    virtual void v64();
    virtual void v65();
    virtual void v66(); virtual void v67(); virtual void v68(); virtual void v69();
    virtual void v70(); virtual void v71(); virtual void v72();
    virtual void setColor(JUtility::TColor color);
    virtual void v74();
    virtual JUtility::TColor getBlack() const;
    virtual JUtility::TColor getWhite() const;
};

static inline void RankColors(u8* obj, JUtility::TColor a, JUtility::TColor b, JUtility::TColor c, JUtility::TColor d) {
    ((JUtility::TColor*)(obj+0x150))->setRGBA(a);
    ((JUtility::TColor*)(obj+0x154))->setRGBA(b);
    ((JUtility::TColor*)(obj+0x158))->setRGBA(c);
    ((JUtility::TColor*)(obj+0x15c))->setRGBA(d);
}

static inline u8* GetHeart(u8* obj, u64 key) { return ((HeartPane*)obj)->search(key); }
static inline void SetHeart(u8* obj, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, f32 g, f32 h) { ((HeartPane*)obj)->set(a,b,c,d,e,f,g,h); }
extern u8 gSaveSlots[];
extern u32 lbl_804B145C[];
extern "C" u32 fn_802375B0(s32 i);
extern "C" void Hud_FadePlayerWindow(u8* this_, s32 i, u8 flag);
extern "C" void fn_80424148(u8* this_, s32 i, u8 flag);
extern "C" void fn_8044172C(void* p);
extern u8* gHud;
extern u8* gPadState;
extern "C" u8 Players_GetField_0x454(s32 i);
extern "C" s32 fn_80237810(s32 i);

typedef u8* (*SubGetFn)(u8*, u64);
typedef void (*SubSetFn)(u8*, f32, f32, f32, f32, f32, f32, f32, f32);

// Virtual slot 15 of this_->sub: returns the object for a 64-bit key.
static inline u8* GetSub(u8* this_, u64 key) {
    u8* sub = *(u8**)(this_ + 4);
    return ((SubGetFn)(*(void***)sub)[15])(sub, key);
}

// Virtual slot 65 of an object: eight float arguments.
static inline void SetSub(u8* sub, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, f32 g, f32 h) {
    ((SubSetFn)(*(void***)sub)[65])(sub, a, b, c, d, e, f, g, h);
}
extern "C" s32 ResolveLinkedPlayerIndex(s32 i);
extern "C" u8 fn_8023BE0C(void);
extern "C" u32 PlayerIndexToPadChannel(s32 i);
extern "C" s32 Pad_GetHeldButtons(u8* a, u32 b, s32 c);
extern "C" u32 fn_802373EC(s32 i);
extern "C" s32 fn_8023725C(s32 i);
extern "C" u8 fn_8022C8EC(s32 i);
extern "C" s32 GetPlayerRoom(s32 i);
extern "C" void* GetPlayerPosition(s32 i);
extern "C" u8 fn_8043DF24(u8* obj, f32 x, f32 y, f32 px, f32 py, f32 r);
extern "C" void Camera_ProjectToScreen(void* a, void* b, s32 c, s32 d, f32* out);

typedef u8* (*PairCallFn)(u8* self, u32 a, u32 b);

// Virtual slot 15 of the sub-object at this+4: takes a (u32, u32) pair and returns the object whose 0xb0 byte is set.
static inline u8* CallPair(u8* this_, u32 a, u32 b) {
    u8* sub = *(u8**)(this_ + 4);
    return ((PairCallFn)(*(void***)sub)[15])(sub, a, b);
}

static inline u8* FindHudPane(u8* self, const u64* __restrict tag) {
    HeartPane* pane = *(HeartPane**)(self + 4);
    return pane->search(*tag);
}
static inline bool HudHasFlag(u8* self, u32 mask) {
    return (self[0x259] & (u8)mask) != 0;
}
// This TU's .rodata (0x8048E1B8): J2D pane tags, one row per player. The code only matches when the
// tables are separate arrays of this file, which the compiler pools behind one base.
// Texture names (the strings are 0x000-0x147) and the HUD's vtable, in .data.
extern "C" void* MainHud_Destroy(void* this_, s16 how);
static const char* hudHeartTextures[3] = { "kk_heart_01.bti", "kk_heart_02.bti", "kk_heart_03.bti" };
static const char* hudRupyTextures[10] = {
    "kk_rupyNum_00.bti", "kk_rupyNum_01.bti", "kk_rupyNum_02.bti", "kk_rupyNum_03.bti", "kk_rupyNum_04.bti",
    "kk_rupyNum_05.bti", "kk_rupyNum_06.bti", "kk_rupyNum_07.bti", "kk_rupyNum_08.bti", "kk_rupyNum_09.bti",
};
static const char* hudRankTextures[4] = {
    "kk_mainRank_01.bti", "kk_mainRank_02.bti", "kk_mainRank_03.bti", "kk_mainRank_04.bti",
};
static void* hudVtable[3] = { 0, 0, (void*)MainHud_Destroy };
extern const u64 hudMeterTags[4][4] = {           // 0x148
    { 0x00005070316d3031ULL, 0x00005070316d3032ULL, 0x00005070316d3033ULL, 0x00005070316d3034ULL }, // Pp1m01...
    { 0x00005070326d3031ULL, 0x00005070326d3032ULL, 0x00005070326d3033ULL, 0x00005070326d3034ULL }, // Pp2m01...
    { 0x00005070336d3031ULL, 0x00005070336d3032ULL, 0x00005070336d3033ULL, 0x00005070336d3034ULL }, // Pp3m01...
    { 0x00005070346d3031ULL, 0x00005070346d3032ULL, 0x00005070346d3033ULL, 0x00005070346d3034ULL }, // Pp4m01...
};
extern const u64 hudBadgeTags[4][3] = {           // 0x1c8
    { 0x005070316d623031ULL, 0x005070316d623032ULL, 0x005070316d623033ULL }, // Pp1mb01...
    { 0x005070326d623031ULL, 0x005070326d623032ULL, 0x005070326d623033ULL }, // Pp2mb01...
    { 0x005070336d623031ULL, 0x005070336d623032ULL, 0x005070336d623033ULL }, // Pp3mb01...
    { 0x005070346d623031ULL, 0x005070346d623032ULL, 0x005070346d623033ULL }, // Pp4mb01...
};
extern const u64 hudHeartTagsA[4][8] = {          // 0x228
    { 0x005070316c663031ULL, 0x005070316c663032ULL, 0x005070316c663033ULL, 0x005070316c663034ULL,
      0x005070316c663035ULL, 0x005070316c663036ULL, 0x005070316c663037ULL, 0x005070316c663038ULL }, // Pp1lf01...
    { 0x005070326c663031ULL, 0x005070326c663032ULL, 0x005070326c663033ULL, 0x005070326c663034ULL,
      0x005070326c663035ULL, 0x005070326c663036ULL, 0x005070326c663037ULL, 0x005070326c663038ULL }, // Pp2lf01...
    { 0x005070336c663031ULL, 0x005070336c663032ULL, 0x005070336c663033ULL, 0x005070336c663034ULL,
      0x005070336c663035ULL, 0x005070336c663036ULL, 0x005070336c663037ULL, 0x005070336c663038ULL }, // Pp3lf01...
    { 0x005070346c663031ULL, 0x005070346c663032ULL, 0x005070346c663033ULL, 0x005070346c663034ULL,
      0x005070346c663035ULL, 0x005070346c663036ULL, 0x005070346c663037ULL, 0x005070346c663038ULL }, // Pp4lf01...
};
extern const u64 hudHeartTagsB[4][8] = { // 0x328
    { 0x5070316c666b3031ULL, 0x5070316c666b3032ULL, 0x5070316c666b3033ULL, 0x5070316c666b3034ULL,
      0x5070316c666b3035ULL, 0x5070316c666b3036ULL, 0x5070316c666b3037ULL, 0x5070316c666b3038ULL }, // Pp1lfk01...Pp1lfk08
    { 0x5070326c666b3031ULL, 0x5070326c666b3032ULL, 0x5070326c666b3033ULL, 0x5070326c666b3034ULL,
      0x5070326c666b3035ULL, 0x5070326c666b3036ULL, 0x5070326c666b3037ULL, 0x5070326c666b3038ULL }, // Pp2lfk01...Pp2lfk08
    { 0x5070336c666b3031ULL, 0x5070336c666b3032ULL, 0x5070336c666b3033ULL, 0x5070336c666b3034ULL,
      0x5070336c666b3035ULL, 0x5070336c666b3036ULL, 0x5070336c666b3037ULL, 0x5070336c666b3038ULL }, // Pp3lfk01...Pp3lfk08
    { 0x5070346c666b3031ULL, 0x5070346c666b3032ULL, 0x5070346c666b3033ULL, 0x5070346c666b3034ULL,
      0x5070346c666b3035ULL, 0x5070346c666b3036ULL, 0x5070346c666b3037ULL, 0x5070346c666b3038ULL }, // Pp4lfk01...Pp4lfk08
};
extern const u64 hudHeartTagsC[4][8] = { // 0x428
    { 0x005070316c663039ULL, 0x005070316c663130ULL, 0x005070316c663131ULL, 0x005070316c663132ULL,
      0x005070316c663133ULL, 0x005070316c663134ULL, 0x005070316c663135ULL, 0x005070316c663136ULL }, // Pp1lf09...Pp1lf16
    { 0x005070326c663039ULL, 0x005070326c663130ULL, 0x005070326c663131ULL, 0x005070326c663132ULL,
      0x005070326c663133ULL, 0x005070326c663134ULL, 0x005070326c663135ULL, 0x005070326c663136ULL }, // Pp2lf09...Pp2lf16
    { 0x005070336c663039ULL, 0x005070336c663130ULL, 0x005070336c663131ULL, 0x005070336c663132ULL,
      0x005070336c663133ULL, 0x005070336c663134ULL, 0x005070336c663135ULL, 0x005070336c663136ULL }, // Pp3lf09...Pp3lf16
    { 0x005070346c663039ULL, 0x005070346c663130ULL, 0x005070346c663131ULL, 0x005070346c663132ULL,
      0x005070346c663133ULL, 0x005070346c663134ULL, 0x005070346c663135ULL, 0x005070346c663136ULL }, // Pp4lf09...Pp4lf16
};
extern const u64 hudHeartTagsD[4][8] = { // 0x528
    { 0x5070316c666b3039ULL, 0x5070316c666b3130ULL, 0x5070316c666b3131ULL, 0x5070316c666b3132ULL,
      0x5070316c666b3133ULL, 0x5070316c666b3134ULL, 0x5070316c666b3135ULL, 0x5070316c666b3136ULL }, // Pp1lfk09...Pp1lfk16
    { 0x5070326c666b3039ULL, 0x5070326c666b3130ULL, 0x5070326c666b3131ULL, 0x5070326c666b3132ULL,
      0x5070326c666b3133ULL, 0x5070326c666b3134ULL, 0x5070326c666b3135ULL, 0x5070326c666b3136ULL }, // Pp2lfk09...Pp2lfk16
    { 0x5070336c666b3039ULL, 0x5070336c666b3130ULL, 0x5070336c666b3131ULL, 0x5070336c666b3132ULL,
      0x5070336c666b3133ULL, 0x5070336c666b3134ULL, 0x5070336c666b3135ULL, 0x5070336c666b3136ULL }, // Pp3lfk09...Pp3lfk16
    { 0x5070346c666b3039ULL, 0x5070346c666b3130ULL, 0x5070346c666b3131ULL, 0x5070346c666b3132ULL,
      0x5070346c666b3133ULL, 0x5070346c666b3134ULL, 0x5070346c666b3135ULL, 0x5070346c666b3136ULL }, // Pp4lfk09...Pp4lfk16
};
extern const u64 hudItemTagsA[4][3] = { // 0x628
    { 0x5070316969623031ULL, 0x5070316969623032ULL, 0x5070316969623033ULL }, // Pp1iib01...Pp1iib03
    { 0x5070326969623031ULL, 0x5070326969623032ULL, 0x5070326969623033ULL }, // Pp2iib01...Pp2iib03
    { 0x5070336969623031ULL, 0x5070336969623032ULL, 0x5070336969623033ULL }, // Pp3iib01...Pp3iib03
    { 0x5070346969623031ULL, 0x5070346969623032ULL, 0x5070346969623033ULL }, // Pp4iib01...Pp4iib03
};
extern const u64 hudItemTags[4][3] = { // 0x688
    { 0x0050316c65323031ULL, 0x0050316c65323032ULL, 0x0050316c65323033ULL }, // P1le201...P1le203
    { 0x0050326c65323031ULL, 0x0050326c65323032ULL, 0x0050326c65323033ULL }, // P2le201...P2le203
    { 0x0050336c65323031ULL, 0x0050336c65323032ULL, 0x0050336c65323033ULL }, // P3le201...P3le203
    { 0x0050346c65323031ULL, 0x0050346c65323032ULL, 0x0050346c65323033ULL }, // P4le201...P4le203
};
extern const u64 hudDigitTags0[4][12] = { // 0x6e8
    { 0x0050703169693031ULL, 0x0050703169693033ULL, 0x0050703169693035ULL, 0x0050703169693037ULL,
      0x0050703169693039ULL, 0x0050703169693131ULL, 0x0050703169693133ULL, 0x0050703169693135ULL,
      0x0050703169693137ULL, 0x0050703169693139ULL, 0x0050703169693231ULL, 0x0050703169693233ULL }, // Pp1ii01...Pp1ii23
    { 0x0050703269693031ULL, 0x0050703269693033ULL, 0x0050703269693035ULL, 0x0050703269693037ULL,
      0x0050703269693039ULL, 0x0050703269693131ULL, 0x0050703269693133ULL, 0x0050703269693135ULL,
      0x0050703269693137ULL, 0x0050703269693139ULL, 0x0050703269693231ULL, 0x0050703269693233ULL }, // Pp2ii01...Pp2ii23
    { 0x0050703369693031ULL, 0x0050703369693033ULL, 0x0050703369693035ULL, 0x0050703369693037ULL,
      0x0050703369693039ULL, 0x0050703369693131ULL, 0x0050703369693133ULL, 0x0050703369693135ULL,
      0x0050703369693137ULL, 0x0050703369693139ULL, 0x0050703369693231ULL, 0x0050703369693233ULL }, // Pp3ii01...Pp3ii23
    { 0x0050703469693031ULL, 0x0050703469693033ULL, 0x0050703469693035ULL, 0x0050703469693037ULL,
      0x0050703469693039ULL, 0x0050703469693131ULL, 0x0050703469693133ULL, 0x0050703469693135ULL,
      0x0050703469693137ULL, 0x0050703469693139ULL, 0x0050703469693231ULL, 0x0050703469693233ULL }, // Pp4ii01...Pp4ii23
};
extern const u64 hudDigitTags1[4][12] = { // 0x868
    { 0x0050703169693032ULL, 0x0050703169693034ULL, 0x0050703169693036ULL, 0x0050703169693038ULL,
      0x0050703169693130ULL, 0x0050703169693132ULL, 0x0050703169693134ULL, 0x0050703169693136ULL,
      0x0050703169693138ULL, 0x0050703169693230ULL, 0x0050703169693232ULL, 0x0050703169693234ULL }, // Pp1ii02...Pp1ii24
    { 0x0050703269693032ULL, 0x0050703269693034ULL, 0x0050703269693036ULL, 0x0050703269693038ULL,
      0x0050703269693130ULL, 0x0050703269693132ULL, 0x0050703269693134ULL, 0x0050703269693136ULL,
      0x0050703269693138ULL, 0x0050703269693230ULL, 0x0050703269693232ULL, 0x0050703269693234ULL }, // Pp2ii02...Pp2ii24
    { 0x0050703369693032ULL, 0x0050703369693034ULL, 0x0050703369693036ULL, 0x0050703369693038ULL,
      0x0050703369693130ULL, 0x0050703369693132ULL, 0x0050703369693134ULL, 0x0050703369693136ULL,
      0x0050703369693138ULL, 0x0050703369693230ULL, 0x0050703369693232ULL, 0x0050703369693234ULL }, // Pp3ii02...Pp3ii24
    { 0x0050703469693032ULL, 0x0050703469693034ULL, 0x0050703469693036ULL, 0x0050703469693038ULL,
      0x0050703469693130ULL, 0x0050703469693132ULL, 0x0050703469693134ULL, 0x0050703469693136ULL,
      0x0050703469693138ULL, 0x0050703469693230ULL, 0x0050703469693232ULL, 0x0050703469693234ULL }, // Pp4ii02...Pp4ii24
};
extern const u64 hudPairTags[4][2] = {            // 0x9e8
    { 0x0000005031723031ULL, 0x00005031726b3031ULL }, // P1r01, P1rk01
    { 0x0000005032723031ULL, 0x00005032726b3031ULL }, // P2r01, P2rk01
    { 0x0000005033723031ULL, 0x00005033726b3031ULL }, // P3r01, P3rk01
    { 0x0000005034723031ULL, 0x00005034726b3031ULL }, // P4r01, P4rk01
};
// Digits of each player's counter: the picture and its shadow.
extern const u64 hudTimerTagsA[4][5] = {          // 0xa28
    { 0x0000005031733031ULL, 0x0000005031733032ULL, 0x0000005031733033ULL, 0x0000005031733034ULL, 0x0000005031733035ULL }, // P1s01...
    { 0x0000005032733031ULL, 0x0000005032733032ULL, 0x0000005032733033ULL, 0x0000005032733034ULL, 0x0000005032733035ULL }, // P2s01...
    { 0x0000005033733031ULL, 0x0000005033733032ULL, 0x0000005033733033ULL, 0x0000005033733034ULL, 0x0000005033733035ULL }, // P3s01...
    { 0x0000005034723031ULL, 0x0000005034723032ULL, 0x0000005034723033ULL, 0x0000005034723034ULL, 0x0000005034723035ULL }, // P4r01...
};
extern const u64 hudTimerTagsB[4][5] = {          // 0xac8
    { 0x00005031736b3031ULL, 0x00005031736b3032ULL, 0x00005031736b3033ULL, 0x00005031736b3034ULL, 0x00005031736b3035ULL }, // P1sk01...
    { 0x00005032736b3031ULL, 0x00005032736b3032ULL, 0x00005032736b3033ULL, 0x00005032736b3034ULL, 0x00005032736b3035ULL }, // P2sk01...
    { 0x00005033736b3031ULL, 0x00005033736b3032ULL, 0x00005033736b3033ULL, 0x00005033736b3034ULL, 0x00005033736b3035ULL }, // P3sk01...
    { 0x00005034726b3031ULL, 0x00005034726b3032ULL, 0x00005034726b3033ULL, 0x00005034726b3034ULL, 0x00005034726b3035ULL }, // P4rk01...
};
extern const u64 hudIconTags[4][6] = {            // 0xb68: Pp1i01, Pp1i02, Pp1ib01...Pp1ib04
    { 0x0000507031693031ULL, 0x0000507031693032ULL, 0x0050703169623031ULL, 0x0050703169623032ULL, 0x0050703169623033ULL, 0x0050703169623034ULL },
    { 0x0000507032693031ULL, 0x0000507032693032ULL, 0x0050703269623031ULL, 0x0050703269623032ULL, 0x0050703269623033ULL, 0x0050703269623034ULL },
    { 0x0000507033693031ULL, 0x0000507033693032ULL, 0x0050703369623031ULL, 0x0050703369623032ULL, 0x0050703369623033ULL, 0x0050703369623034ULL },
    { 0x0000507034693031ULL, 0x0000507034693032ULL, 0x0050703469623031ULL, 0x0050703469623032ULL, 0x0050703469623033ULL, 0x0050703469623034ULL },
};
extern const u64 hudStTags[4][2] = {              // 0xc28
    { 0x0050313173743031ULL, 0x0050313173743032ULL }, // P11st01, P11st02
    { 0x0050323173743031ULL, 0x0050323173743032ULL }, // P21st01, P21st02
    { 0x0050333173743031ULL, 0x0050333173743032ULL }, // P31st01, P31st02
    { 0x0050343173743031ULL, 0x0050343173743032ULL }, // P41st01, P41st02
};
extern const u64 hudLifeTagsA[16] = {             // 0xc68: Pp1lf01...16
    0x005070316c663031ULL, 0x005070316c663032ULL, 0x005070316c663033ULL, 0x005070316c663034ULL,
    0x005070316c663035ULL, 0x005070316c663036ULL, 0x005070316c663037ULL, 0x005070316c663038ULL,
    0x005070316c663039ULL, 0x005070316c663130ULL, 0x005070316c663131ULL, 0x005070316c663132ULL,
    0x005070316c663133ULL, 0x005070316c663134ULL, 0x005070316c663135ULL, 0x005070316c663136ULL,
};
extern const u64 hudLifeTagsB[16] = {             // 0xce8: Pp1lfk01...16
    0x5070316c666b3031ULL, 0x5070316c666b3032ULL, 0x5070316c666b3033ULL, 0x5070316c666b3034ULL,
    0x5070316c666b3035ULL, 0x5070316c666b3036ULL, 0x5070316c666b3037ULL, 0x5070316c666b3038ULL,
    0x5070316c666b3039ULL, 0x5070316c666b3130ULL, 0x5070316c666b3131ULL, 0x5070316c666b3132ULL,
    0x5070316c666b3133ULL, 0x5070316c666b3134ULL, 0x5070316c666b3135ULL, 0x5070316c666b3136ULL,
};
extern const u64 hudSt02Tags[4] = {               // 0xd68
    0x0050313173743032ULL, 0x0050323173743032ULL, 0x0050333173743032ULL, 0x0050343173743032ULL, // P11st02...
};
extern const u64 hudSt01Tags[4] = {               // 0xd88
    0x0050313173743031ULL, 0x0050323173743031ULL, 0x0050333173743031ULL, 0x0050343173743031ULL, // P11st01...
};
extern const u64 hudRa02Tags[4] = {               // 0xda8
    0x0050703172613032ULL, 0x0050703272613032ULL, 0x0050703372613032ULL, 0x0050703472613032ULL, // Pp1ra02...
};
extern const u64 hudRa01Tags[4] = {               // 0xdc8
    0x0050703172613031ULL, 0x0050703272613031ULL, 0x0050703372613031ULL, 0x0050703472613031ULL, // Pp1ra01...
};
extern const u64 hudDataTags2[4] = {              // 0xde8
    0x004e646174613031ULL, 0x004e646174613034ULL, 0x004e646174613037ULL, 0x004e646174613130ULL, // Ndata01, 04, 07, 10
};
extern const u64 hudDataTags3[4] = {              // 0xe08
    0x004e646174613230ULL, 0x004e646174613231ULL, 0x004e646174613232ULL, 0x004e646174613233ULL, // Ndata20...23
};
extern const u64 hudMarkTags[4] = {               // 0xe28
    0x5070316e6f693032ULL, // Pp1noi02
    0x5070316e6f693033ULL, // Pp1noi03
    0x5070336e6f693032ULL, // Pp3noi02
    0x5070346e6f693032ULL, // Pp4noi02
};
extern const u64 hudNoiTags[4] = {                // 0xe48
    0x5070316e6f693031ULL, // Pp1noi01
    0x5070316e6f693034ULL, // Pp1noi04
    0x5070336e6f693031ULL, // Pp3noi01
    0x5070346e6f693031ULL, // Pp4noi01
};
extern const u64 hudIibTags[4] = {                // 0xe68
    0x5070316969623033ULL, // Pp1iib03
    0x5070326969623033ULL, // Pp2iib03
    0x5070336969623033ULL, // Pp3iib03
    0x5070346969623033ULL, // Pp4iib03
};
extern const u64 hudDataTags0[4] = {              // 0xe88
    0x004e646174613033ULL, // Ndata03
    0x004e646174613036ULL, // Ndata06
    0x004e646174613039ULL, // Ndata09
    0x004e646174613132ULL, // Ndata12
};
extern const u64 hudDataTags1[4] = {              // 0xea8
    0x004e646174613032ULL, // Ndata02
    0x004e646174613035ULL, // Ndata05
    0x004e646174613038ULL, // Ndata08
    0x004e646174613131ULL, // Ndata11
};
extern const u64 hudNameTags[1][4] = {            // 0xec8
    { 0x005070316e6d3034ULL, 0x005070326e6d3034ULL, 0x005070336e6d3034ULL, 0x005070346e6d3034ULL }, // Pp1nm04...
};
extern const u64 hudNm03Tags[4] = {               // 0xee8
    0x005070316e6d3033ULL, 0x005070326e6d3033ULL, 0x005070336e6d3033ULL, 0x005070346e6d3033ULL, // Pp1nm03...
};
extern const u64 hudNm02Tags[4] = {               // 0xf08
    0x005070316e6d3032ULL, 0x005070326e6d3032ULL, 0x005070336e6d3032ULL, 0x005070346e6d3032ULL, // Pp1nm02...
};
extern const u64 hudNm01Tags[4] = {               // 0xf28
    0x005070316e6d3031ULL, 0x005070326e6d3031ULL, 0x005070336e6d3031ULL, 0x005070346e6d3031ULL, // Pp1nm01...
};
extern const u64 hudHubukiTags[11] = {            // 0xf48
    0x506870316d623033ULL, // Php1mb03
    0x506870316d623031ULL, // Php1mb01
    0x506870316d623031ULL, // Php1mb01
    0x00506870316d3034ULL, // Php1m04
    0x00506870316d3033ULL, // Php1m03
    0x00506870316d3032ULL, // Php1m02
    0x00506870316d3031ULL, // Php1m01
    0x506870316e6d3034ULL, // Php1nm04
    0x506870316e6d3033ULL, // Php1nm03
    0x506870316e6d3032ULL, // Php1nm02
    0x506870316e6d3031ULL, // Php1nm01
};
extern const u64 hudTimeTags[6] = {               // 0xfa0
    0x00000050746b3031ULL, // Ptk01
    0x0000000050743031ULL, // Pt01
    0x00000050746b3032ULL, // Ptk02
    0x0000000050743032ULL, // Pt02
    0x00005074696d3031ULL, // Ptim01
    0x00005074696d3032ULL, // Ptim02
};
// The ten spots a player's window can take, and the order each player tries them in.
extern const f32 hudSpotX[10] = {                 // 0xfd0
    102.5f, 502.5f, 102.5f, 502.5f, 302.5f, 302.5f, 102.5f, 102.5f, 502.5f, 502.5f,
};
extern const f32 hudSpotY[10] = {                 // 0xff8
    60.0f, 60.0f, 420.0f, 420.0f, 60.0f, 420.0f, 180.0f, 300.0f, 180.0f, 300.0f,
};
extern const u8 hudSpotOrder[4][10] = {           // 0x1020
    { 0, 1, 2, 3, 4, 6, 7, 5, 8, 9 },
    { 1, 3, 0, 2, 4, 8, 9, 5, 6, 7 },
    { 2, 0, 3, 1, 5, 7, 6, 4, 9, 8 },
    { 3, 2, 1, 0, 5, 9, 8, 4, 7, 6 },
};
extern const char hudSobName[16] = "player_sob.bin";           // 0x1048
extern const char hudMinusName[20] = "kk_rupyNumMinus.bti";    // 0x1058
// Player bit set kept in a byte of the HUD object.
struct HudBitFlag {
    u8 value;
    bool check(u8 mask) const { return (value & mask) != 0; }
    void set(u8 mask) { value |= mask; }
    void clear(u8 mask) { value &= ~mask; }
};
extern const u64 lbl_8048F158[];
extern u32 hudDigitTextureNames[];
extern "C" s32 fn_802366CC(void);
extern "C" u32 GetSharedArchiveResource(u32 tag, u32 id);

typedef void (*Slot68Fn)(u8* self, u32 a, u32 b);

#include "JSystem/JUtility/TColor.h"
typedef void (*SetBlackWhiteFn)(u8* self, JUtility::TColor black, JUtility::TColor white);

// Picture pane reached through GetSub: changeTexture(img, id) at vtable 0x110, setBlackWhite(black, white) at 0x130.
struct TimerPicture {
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
    virtual void* changeTexture(u32 img, u8 id);
    virtual void p67(); virtual void p68(); virtual void p69(); virtual void p70();
    virtual void p71(); virtual void p72(); virtual void p73();
    virtual bool setBlackWhite(JUtility::TColor black, JUtility::TColor white);
};

static inline TimerPicture* GetPicture(u8* this_, u64 key) {
    return (TimerPicture*)(*(SubObj**)(this_ + 4))->w13(key);
}

// Shows or hides the separator of player idx's timer (both picture layers).
static inline void SetTimerMark(u8* this_, u8* base, u32 idx, u8 v) {
    ((u8*)GetPicture(this_, ((u64*)(base + 0xa28 + idx * 0x28))[4]))[0xb0] = v;
    ((u8*)GetPicture(this_, ((u64*)(base + 0xac8 + idx * 0x28))[4]))[0xb0] = v;
}

struct HudTimerTables {
    u8 pad[0xa28];
    u64 digitsA[4][5];
    u64 digitsB[4][5];
};

// Sets digit `pos` of player idx's timer (both picture layers) to texture tex.
static inline void SetTimerDigitAt(u8* this_, const u64* a, const u64* b, u32 pos, u32 tex) {
    GetPicture(this_, a[pos])->changeTexture(tex, 0);
    GetPicture(this_, b[pos])->changeTexture(tex, 0);
}

static inline void SetTimerDigit(u8* this_, u32 tex, const u64* a, const u64* b, u32 pos) {
    GetPicture(this_, a[pos])->changeTexture(tex, 0);
    GetPicture(this_, b[pos])->changeTexture(tex, 0);
}

// Sets digit `pos` of player idx's timer (both picture layers) to texture tex.
static inline void SetPlayerTimerDigit(u8* this_, void* tex, s32 idx, u32 pos) {
    GetPicture(this_, hudTimerTagsA[idx][pos])->changeTexture((u32)tex, 0);
    GetPicture(this_, hudTimerTagsB[idx][pos])->changeTexture((u32)tex, 0);
}

static inline const u64* TimerTagsA(u32 idx) { return hudTimerTagsA[idx]; }

// Virtual slot 68 of an object returned by SubObj::w13: calls (u32, 0).
static inline void CallSlot68(u8* obj, u32 s) {
    ((Slot68Fn)(*(void***)obj)[68])(obj, s, 0);
}

// Virtual slot 15 of obj keyed by a 64-bit value.
static inline u8* GetKeyed(u8* obj, u64 key) {
    return ((SubGetFn)(*(void***)obj)[15])(obj, key);
}

// Virtual slot 15 of obj keyed by a 64-bit value: sets the 0xb0 byte of the returned object.
static inline void SetKeyFlag(u8* obj, u64 key, u8 v) {
    u8* ret = GetKeyed(obj, key);
    ret[0xb0] = v;
}

// Virtual slot 2 of an owned sub-object: destroy(freeFlag).
struct DtorSlot2 {
    virtual void destroy(s32 freeFlag);
};

// Releases the owned object in a member slot, then clears the slot.
static inline void ReleaseSlot(void** slot) {
    DtorSlot2* obj = (DtorSlot2*)*slot;
    if (obj != 0) {
        obj->destroy(1);
    }
    *slot = 0;
}
// Chooses the spot of the screen each player's window is shown at: the first in the player's order of
// preference that isn't taken by another player and doesn't cover any player on the TV. A window keeps
// its spot for a second, then has to look for a different one.
extern "C" void fn_8042165C(HudSpotState* this_) {
    f32 screenPos[2];

    for (s32 player = 0; player < HUD_SPOT_PLAYER_COUNT; player++) {
        this_->blocked[player] = 0;
    }

    // Find out which spots are blocked for whom.
    for (s32 player = 0; player < HUD_SPOT_PLAYER_COUNT; player++) {
        s32 playerBit = 1 << player;
        u32 playing = gGameContext[0x82] & (u8)playerBit;
        u32 isPlaying = (-playing | playing) >> 31; // playing != 0
        if (isPlaying && !fn_8022C8EC(player)) {
            // spots 0-3 are the players' own corners: the others keep out
            for (s32 other = 0; other < HUD_SPOT_PLAYER_COUNT; other++) {
                if (other != player) this_->blocked[other] |= (u16)playerBit;
            }
            if (GetPlayerRoom(player) < HUD_SPOT_TV_ROOM_COUNT) {
                Camera_ProjectToScreen(*(void**)(gGraphicsMgr + 0x24), GetPlayerPosition(player), 0, 0, screenPos);
                for (s32 spot = 0; spot < HUD_SPOT_COUNT; spot++) {
                    // would a window there cover the player?
                    if (!fn_8043DF24(gHud, hudSpotX[spot], hudSpotY[spot], screenPos[0], screenPos[1], lbl_80543A40)) {
                        for (s32 other = 0; other < HUD_SPOT_PLAYER_COUNT; other++) {
                            this_->blocked[other] |= (u16)(1 << spot);
                        }
                    }
                }
            }
        }
        if (this_->spot[player] != HUD_SPOT_NONE) {
            for (s32 other = 0; other < HUD_SPOT_PLAYER_COUNT; other++) {
                if (other != player) this_->blocked[other] |= (u16)(1 << this_->spot[player]);
            }
        }
    }

    for (s32 player = 0; player < HUD_SPOT_PLAYER_COUNT; player++) {
        if ((gGameContext[0x82] & (u8)(1 << player)) != 0 && !fn_8022C8EC(player) && GetPlayerRoom(player) < HUD_SPOT_TV_ROOM_COUNT) {
            for (s32 choice = 0; choice < HUD_SPOT_COUNT; choice++) {
                if ((this_->blocked[player] & (u16)(1 << hudSpotOrder[player][choice])) == 0) {
                    if (this_->lastSpot[player] != hudSpotOrder[player][choice] && this_->spot[player] == HUD_SPOT_NONE) {
                        this_->spot[player] = hudSpotOrder[player][choice];
                        this_->timers[player] = 0;
                        for (s32 other = 0; other < HUD_SPOT_PLAYER_COUNT; other++) {
                            this_->blocked[other] |= (u16)(1 << this_->spot[player]);
                        }
                    }
                    break;
                }
            }
            if (this_->spot[player] != HUD_SPOT_NONE) {
                this_->timers[player]++;
                if (this_->timers[player] >= HUD_SPOT_STAY_FRAMES) {
                    this_->lastSpot[player] = this_->spot[player];
                    this_->spot[player] = HUD_SPOT_NONE;
                }
            } else if (this_->timers[player] != 0) {
                this_->timers[player]++;
                if (this_->timers[player] >= HUD_SPOT_PAUSE_FRAMES) {
                    this_->timers[player] = 0;
                }
            }
        }
    }
}

#pragma opt_lifetimes off
// Fades player `player`'s HUD window by 0.1 a frame: out to 0 when the player isn't present (bit in +0x25d), else
// to full when their count in gGameSharedState is non-zero, or to 0.6 when it is zero. When the alpha changed (or
// `force`), every pane of the window gets its base alpha times the window's.
extern "C" void Hud_FadePlayerWindow(u8* this_, s32 player, u8 force) {
    u8* tags = (u8*)lbl_8048E1B8;
    u8 bit = 1 << player;
    f32 oldAlpha = ((f32*)(this_ + 0x118))[player];

    if (!(this_[0x25d] & bit)) {
        if (oldAlpha > lbl_80543A40) {
            ((f32*)(this_ + 0x118))[player] = oldAlpha - lbl_80543A44;
        } else {
            ((f32*)(this_ + 0x118))[player] = lbl_80543A40;
        }
        (*(u8**)(gGraphicsMgr + 0x20))[0x217 + player] = 1;
    } else {
        s32* counts = (s32*)gGameSharedState;
        if (counts[HUD_HEALTH / 4 + player] == 0) {
            if (oldAlpha > lbl_80543A48) {
                ((f32*)(this_ + 0x118))[player] = oldAlpha - lbl_80543A44;
                if (((f32*)(this_ + 0x118))[player] <= lbl_80543A48) {
                    ((f32*)(this_ + 0x118))[player] = lbl_80543A48;
                }
            } else if (oldAlpha < lbl_80543A48) {
                ((f32*)(this_ + 0x118))[player] = oldAlpha + lbl_80543A44;
                if (((f32*)(this_ + 0x118))[player] >= lbl_80543A48) {
                    ((f32*)(this_ + 0x118))[player] = lbl_80543A48;
                }
            }
        } else {
            if (oldAlpha < lbl_80543A4C) {
                ((f32*)(this_ + 0x118))[player] = oldAlpha + lbl_80543A44;
            } else {
                ((f32*)(this_ + 0x118))[player] = lbl_80543A4C;
            }
        }
    }

    if (((f32*)(this_ + 0x118))[player] != oldAlpha || force) {
        u64* tag0 = (u64*)(tags + 0xc68);
        u64* tag1 = (u64*)(tags + 0xce8);
        u64* tag2 = (u64*)(tags + 0xca8);
        u64* tag3 = (u64*)(tags + 0xd28);
        u8* slot = this_ + player * 4;
        s32 j;
        // the frame: four panes in each of eight rows
        for (j = 0; j < 8; j++) {
            (*(SubObj**)(slot + 0x8))->w13(*tag0)->w07((s32)((f32)this_[0x21c] * *(f32*)(slot + 0x118)));
            (*(SubObj**)(slot + 0x8))->w13(*tag1)->w07((s32)((f32)this_[0x21d] * *(f32*)(slot + 0x118)));
            (*(SubObj**)(slot + 0x8))->w13(*tag2)->w07((s32)((f32)this_[0x21e] * *(f32*)(slot + 0x118)));
            (*(SubObj**)(slot + 0x8))->w13(*tag3)->w07((s32)((f32)this_[0x21f] * *(f32*)(slot + 0x118)));
            tag0++;
            tag1++;
            tag2++;
            tag3++;
        }
        // the six panes of its contents
        tag3 = (u64*)(tags + 0xfa0);
        for (j = 0; j < 6; j++) {
            SubObj* pane = (*(SubObj**)(slot + 0x2c))->w13(*tag3);
            f32 baseAlpha = this_[0x247 + j];
            pane->w07((s32)(baseAlpha * *(f32*)(slot + 0x118)));
            tag3++;
        }
    }
}
#pragma opt_lifetimes reset
// Update the player's countdown digits and tick the HUD timer down while it is active.
extern "C" void fn_80421D78(u8* hud, s32 playerIndex) {
    u8* twoDigitLayout;
    u8* playerCache;
    s32 seconds;
    u32 digitTexture;

    if ((ResolveLinkedPlayerIndex(playerIndex), fn_802366CC()) > 0 &&
        (ResolveLinkedPlayerIndex(playerIndex), fn_802366CC()) < 300) {
        ResolveLinkedPlayerIndex(playerIndex);
        seconds = fn_802366CC() / 60 + 1;
        playerCache = hud + playerIndex;
        if (seconds != playerCache[0x25e]) {
            if (seconds > 99) {
                seconds = 99;
            }
            if (seconds < 0) {
                seconds = 0;
            }
            if (seconds < 10) {
                digitTexture = GetSharedArchiveResource('TIMG', hudDigitTextureNames[seconds]);
                u8* oneDigitLayout = hud + playerIndex * 4;
                ((TimerPicture*)((SubObj*)*(u8**)(oneDigitLayout + 0x2c))->w13(lbl_8048F158[0]))->changeTexture(digitTexture, 0);
                ((TimerPicture*)((SubObj*)*(u8**)(oneDigitLayout + 0x2c))->w13(lbl_8048F158[1]))->changeTexture(digitTexture, 0);
                if (((u8*)((SubObj*)*(u8**)(oneDigitLayout + 0x2c))->w13(lbl_8048F158[2]))[0xb0] == 1) {
                    u8* pane = (u8*)((SubObj*)*(u8**)(oneDigitLayout + 0x2c))->w13(lbl_8048F158[2]);
                    pane[0xb0] = 0;
                    pane = (u8*)GetPicture(oneDigitLayout + 0x28, lbl_8048F158[3]);
                    pane[0xb0] = 0;
                }
            } else {
                void* tensTexture = (void*)GetSharedArchiveResource('TIMG', hudDigitTextureNames[seconds / 10]);
                twoDigitLayout = hud + playerIndex * 4;
                ((TimerPicture*)((SubObj*)*(u8**)(twoDigitLayout + 0x2c))->w13(lbl_8048F158[0]))->changeTexture((u32)tensTexture, 0);
                ((TimerPicture*)((SubObj*)*(u8**)(twoDigitLayout + 0x2c))->w13(lbl_8048F158[1]))->changeTexture((u32)tensTexture, 0);
                digitTexture = GetSharedArchiveResource('TIMG', hudDigitTextureNames[seconds % 10]);
                ((TimerPicture*)((SubObj*)*(u8**)(twoDigitLayout + 0x2c))->w13(lbl_8048F158[2]))->changeTexture(digitTexture, 0);
                ((TimerPicture*)((SubObj*)*(u8**)(twoDigitLayout + 0x2c))->w13(lbl_8048F158[3]))->changeTexture(digitTexture, 0);
                if (((u8*)((SubObj*)*(u8**)(twoDigitLayout + 0x2c))->w13(lbl_8048F158[2]))[0xb0] == 0) {
                    u8* pane = (u8*)((SubObj*)*(u8**)(twoDigitLayout + 0x2c))->w13(lbl_8048F158[2]);
                    const u64 secondDigitTag = lbl_8048F158[3];
                    pane[0xb0] = 1;
                    pane = (u8*)((SubObj*)*(u8**)(twoDigitLayout + 0x2c))->w13(secondDigitTag);
                    pane[0xb0] = 1;
                }
            }
            playerCache[0x25e] = seconds;
        }
    } else {
        hud[playerIndex + 0x25e] = 0;
    }
    s32 remainingTicks;
    u8* playerTimer;
    playerTimer = hud + playerIndex * 2;
    remainingTicks = *(s16*)(playerTimer + 0x208);
    if (remainingTicks > 0) {
        *(s16*)(playerTimer + 0x208) = remainingTicks - 1;
    }
}

extern "C" void fn_8042215C(u8* this_, s32 idx) {
const u8* base = lbl_8048E1B8;
s16* timer = (s16*)(this_ + idx * 2);
if (timer[0xf4] == 0) {
((u32*)(this_ + 0x1a8))[idx] = fn_80237774(idx);
((s32*)(this_ + 0x1c8))[idx] = fn_80237810(idx);
} else {
s32 cnt = ((s32*)(this_ + 0x1c8))[idx];
s32 n = ((s32*)(this_ + 0x1a8))[idx];
if(cnt > 32) cnt=32;
if(cnt < 0) cnt=0;
if(cnt<n) n=cnt;
if(n<0) n=0;
const u64* a=(const u64*)(base+0xc68);
const u64* b=(const u64*)(base+0xce8);
const u64* c=(const u64*)(base+0xca8);
const u64* d=(const u64*)(base+0xd28);
for(s32 k=0;k<8;k++) {
if(n>=4) {GetHeart(*(u8**)(this_ + idx * 4 + 8), a[k])[0xb0] = 1;
GetHeart(*(u8**)(this_ + idx * 4 + 8), b[k])[0xb0] = 1;
SetHeart(GetHeart(*(u8**)(this_ + idx * 4 + 8), a[k]), 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f);
SetHeart(GetHeart(*(u8**)(this_ + idx * 4 + 8), b[k]), 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f);
GetHeart(*(u8**)(this_ + idx * 4 + 8), c[k])[0xb0] = 0;
GetHeart(*(u8**)(this_ + idx * 4 + 8), d[k])[0xb0] = 0;
n-=4; cnt -= 4;}
else {
if(n==0) {
GetHeart(*(u8**)(this_ + idx * 4 + 8), a[k])[0xb0] = 0; GetHeart(*(u8**)(this_ + idx * 4 + 8), b[k])[0xb0] = 0;
if(cnt>0) {GetHeart(*(u8**)(this_ + idx * 4 + 8), c[k])[0xb0] = 1; GetHeart(*(u8**)(this_ + idx * 4 + 8), d[k])[0xb0] = 1; cnt-=4;}
else {GetHeart(*(u8**)(this_ + idx * 4 + 8), c[k])[0xb0] = 0; GetHeart(*(u8**)(this_ + idx * 4 + 8), d[k])[0xb0] = 0;}
} else if(n==1) {GetHeart(*(u8**)(this_ + idx * 4 + 8), a[k])[0xb0] = 1;
GetHeart(*(u8**)(this_ + idx * 4 + 8), b[k])[0xb0] = 1;
SetHeart(GetHeart(*(u8**)(this_ + idx * 4 + 8), a[k]), 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f);
SetHeart(GetHeart(*(u8**)(this_ + idx * 4 + 8), b[k]), 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f);
GetHeart(*(u8**)(this_ + idx * 4 + 8), c[k])[0xb0] = 0;
GetHeart(*(u8**)(this_ + idx * 4 + 8), d[k])[0xb0] = 0;
cnt -= 4;}
else if(n==2) {GetHeart(*(u8**)(this_ + idx * 4 + 8), a[k])[0xb0] = 1;
GetHeart(*(u8**)(this_ + idx * 4 + 8), b[k])[0xb0] = 1;
SetHeart(GetHeart(*(u8**)(this_ + idx * 4 + 8), a[k]), 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f);
SetHeart(GetHeart(*(u8**)(this_ + idx * 4 + 8), b[k]), 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f);
GetHeart(*(u8**)(this_ + idx * 4 + 8), c[k])[0xb0] = 0;
GetHeart(*(u8**)(this_ + idx * 4 + 8), d[k])[0xb0] = 0;
cnt -= 4;}
else if(n==3) {GetHeart(*(u8**)(this_ + idx * 4 + 8), a[k])[0xb0] = 1;
GetHeart(*(u8**)(this_ + idx * 4 + 8), b[k])[0xb0] = 1;
SetHeart(GetHeart(*(u8**)(this_ + idx * 4 + 8), a[k]), 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f);
SetHeart(GetHeart(*(u8**)(this_ + idx * 4 + 8), b[k]), 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f);
GetHeart(*(u8**)(this_ + idx * 4 + 8), c[k])[0xb0] = 0;
GetHeart(*(u8**)(this_ + idx * 4 + 8), d[k])[0xb0] = 0;
cnt -= 4;}
n=0;
}
}
timer[0xf4]--;
}
}

extern const u64 lbl_8048EF20[];
extern const u64 lbl_8048EF40[];
extern "C" void fn_80422824(u8* p) {
    s32 count=0;
    s32 next=0;
    s32 rank[4];
    s32 used[4];
    if ((p[0x256]&1) || (p[0x256]&2) || (p[0x256]&4) || (p[0x256]&8)) {
        if (p[0x25b]==0) {
            p[0x25b]=1;
            return;
        }
        for (s32 i=0;i<4;i++) {
            rank[i]=0;
            used[i]=0;
            if (gGameContext[0x82] & (u8)(1<<i)) {
                if (gSaveSlots[*(s32*)(gSaveSlots+0x10)*0xc8+0x89]!=0) GetHeart(*(u8**)(p+0x18),lbl_8048EF20[i])[0xb0]=1;
                else GetHeart(*(u8**)(p+0x18),lbl_8048EF20[i])[0xb0]=0;
                count++;
            }
        }
        do {
            s32 ties;
            s32 maximum;
            maximum=-5001;
            ties=0;
            for (s32 i=0;i<count;i++) {
                if (used[i]==0 && maximum<(s32)fn_80237774(i)) maximum=(s32)fn_80237774(i);
            }
            for (s32 i=0;i<count;i++) {
                if (used[i]==0 && maximum==(s32)fn_80237774(i)) {
                    rank[i]=next;
                    ties++;
                    used[i]=1;
                }
            }
            next+=ties;
        } while (next<count);
        for (s32 i=0;i<count;i++) {
            switch (rank[i]) {
            case 0:
                ((HeartPane*)GetHeart(*(u8**)(p+0x18),lbl_8048EF40[i]))->setColor(JUtility::TColor(255,255,255,255));
                RankColors(GetHeart(*(u8**)(p+0x18),lbl_8048EF40[i]),JUtility::TColor(185,18,18,255),JUtility::TColor(216,58,22,255),JUtility::TColor(185,84,18,255),JUtility::TColor(255,157,16,255));
                SetHeart(GetHeart(*(u8**)(p+0x18),lbl_8048EF20[i]),lbl_80543A4C,lbl_80543A40,lbl_80543A40,lbl_80543A40,lbl_80543A4C,lbl_80543A4C,lbl_80543A4C,lbl_80543A4C);
                SetHeart(GetHeart(*(u8**)(p+0x18),lbl_8048EF40[i]),lbl_80543A4C,lbl_80543A40,lbl_80543A40,lbl_80543A40,lbl_80543A4C,lbl_80543A4C,lbl_80543A4C,lbl_80543A4C);
                break;
            case 1:
                ((HeartPane*)GetHeart(*(u8**)(p+0x18),lbl_8048EF40[i]))->setColor(JUtility::TColor(255,255,255,255));
                RankColors(GetHeart(*(u8**)(p+0x18),lbl_8048EF40[i]),JUtility::TColor(242,72,9,255),JUtility::TColor(242,72,9,255),JUtility::TColor(242,171,36,255),JUtility::TColor(252,255,33,255));
                SetHeart(GetHeart(*(u8**)(p+0x18),lbl_8048EF20[i]),lbl_80543A40,lbl_80543A4C,lbl_80543A40,lbl_80543A40,lbl_80543A4C,lbl_80543A4C,lbl_80543A4C,lbl_80543A4C);
                SetHeart(GetHeart(*(u8**)(p+0x18),lbl_8048EF40[i]),lbl_80543A40,lbl_80543A4C,lbl_80543A40,lbl_80543A40,lbl_80543A4C,lbl_80543A4C,lbl_80543A4C,lbl_80543A4C);
                break;
            case 2:
                ((HeartPane*)GetHeart(*(u8**)(p+0x18),lbl_8048EF40[i]))->setColor(JUtility::TColor(255,255,119,255));
                RankColors(GetHeart(*(u8**)(p+0x18),lbl_8048EF40[i]),JUtility::TColor(255,255,255,255),JUtility::TColor(255,255,255,255),JUtility::TColor(255,255,255,255),JUtility::TColor(255,255,255,255));
                SetHeart(GetHeart(*(u8**)(p+0x18),lbl_8048EF20[i]),lbl_80543A40,lbl_80543A40,lbl_80543A4C,lbl_80543A40,lbl_80543A4C,lbl_80543A4C,lbl_80543A4C,lbl_80543A4C);
                SetHeart(GetHeart(*(u8**)(p+0x18),lbl_8048EF40[i]),lbl_80543A40,lbl_80543A40,lbl_80543A4C,lbl_80543A40,lbl_80543A4C,lbl_80543A4C,lbl_80543A4C,lbl_80543A4C);
                break;
            case 3:
                ((HeartPane*)GetHeart(*(u8**)(p+0x18),lbl_8048EF40[i]))->setColor(JUtility::TColor(216,255,161,255));
                RankColors(GetHeart(*(u8**)(p+0x18),lbl_8048EF40[i]),JUtility::TColor(255,255,255,255),JUtility::TColor(255,255,255,255),JUtility::TColor(255,255,255,255),JUtility::TColor(255,255,255,255));
                SetHeart(GetHeart(*(u8**)(p+0x18),lbl_8048EF20[i]),lbl_80543A40,lbl_80543A40,lbl_80543A40,lbl_80543A4C,lbl_80543A4C,lbl_80543A4C,lbl_80543A4C,lbl_80543A4C);
                SetHeart(GetHeart(*(u8**)(p+0x18),lbl_8048EF40[i]),lbl_80543A40,lbl_80543A40,lbl_80543A40,lbl_80543A4C,lbl_80543A4C,lbl_80543A4C,lbl_80543A4C,lbl_80543A4C);
                break;
            }
        }
    }
}

#pragma opt_lifetimes on
// Draws a player's Force Gem count (the table at gGameSharedState + 0xe8) as four digits, clamped
// to 9999; a negative count (down to -5000) is drawn in red with a minus sign in front.
extern "C" void Hud_UpdateForceGemCounter(u8* this_, u32 player) {
    if (this_[0x257] & (u8)(1 << player)) {
        s32 count;
        s32 slot = 0;
        s32 value = ((s32*)(gGameSharedState + HUD_FORCE_GEMS))[player];
        s32 j;
        s32 digit;
        void* tex;
        count = value;
        if (value > 9999) {
            count = 9999;
        }
        if (count < 0) {
            for (j = 0; j < 5; j++) {
                GetPicture(this_, hudTimerTagsA[player][j])->setBlackWhite(JUtility::TColor(0, 0, 0, 0), JUtility::TColor(0xff, 0x55, 0x41, 0xff));
            }
            if (count < -5000) {
                count = -5000;
            }
            count *= -1;
            tex = (void*)GetSharedArchiveResource('TIMG', (u32)hudMinusName);
            GetPicture(this_, hudTimerTagsA[player][slot])->changeTexture((u32)tex, 0);
            GetPicture(this_, hudTimerTagsB[player][slot])->changeTexture((u32)tex, 0);
            ((u8*)GetPicture(this_, hudTimerTagsA[player][4]))[0xb0] = 1;
            ((u8*)GetPicture(this_, hudTimerTagsB[player][4]))[0xb0] = 1;
            slot = 1;
        } else {
            for (j = 0; j < 5; j++) {
                GetPicture(this_, hudTimerTagsA[player][j])->setBlackWhite(*(JUtility::TColor*)(this_ + 0x214), *(JUtility::TColor*)(this_ + 0x210));
            }
            ((u8*)GetPicture(this_, hudTimerTagsA[player][4]))[0xb0] = 0;
            ((u8*)GetPicture(this_, hudTimerTagsB[player][4]))[0xb0] = 0;
        }
        digit = count / 1000;
        count %= 1000;
        tex = (void*)GetSharedArchiveResource('TIMG', hudDigitTextureNames[digit]);
        SetPlayerTimerDigit(this_, tex, player, slot);
        digit = count / 100;
        count %= 100;
        SetPlayerTimerDigit(this_, (void*)GetSharedArchiveResource('TIMG', hudDigitTextureNames[digit]), player, slot + 1);
        digit = count / 10;
        count %= 10;
        SetPlayerTimerDigit(this_, (void*)GetSharedArchiveResource('TIMG', hudDigitTextureNames[digit]), player, slot + 2);
        SetPlayerTimerDigit(this_, (void*)GetSharedArchiveResource('TIMG', hudDigitTextureNames[count]), player, slot + 3);
    }
}
#pragma opt_lifetimes reset
#pragma opt_lifetimes off
// Update a player's HUD heart fills and show empty containers up to their health capacity.
extern "C" void fn_80423804(u8* hud, u32 playerIndex) {
    enum { MAX_HEARTS = 8, QUARTERS_PER_HEART = 4, MAX_HEALTH = MAX_HEARTS * QUARTERS_PER_HEART };
    enum { ACTIVE_PLAYERS = 0x256, PANE_VISIBLE = 0xb0 };
    s32 remainingCapacity;
    s32 heartIndex;
    s32 remainingHealth;
    if (hud[ACTIVE_PLAYERS] & (u8)(1 << playerIndex)) {
        remainingCapacity = fn_80237810(playerIndex);
        s32 displayedHealth = ((s32*)(gGameSharedState + HUD_HEALTH))[playerIndex];
        remainingHealth = displayedHealth;
        if (remainingCapacity > MAX_HEALTH) {
            remainingCapacity = MAX_HEALTH;
        }
        if (remainingCapacity < 0) {
            remainingCapacity = 0;
        }
        if (remainingCapacity < remainingHealth) {
            remainingHealth = remainingCapacity;
        }
        if (remainingHealth < 0) {
            remainingHealth = 0;
        }

        for (heartIndex = 0; heartIndex < MAX_HEARTS; heartIndex++) {
            if (remainingHealth >= QUARTERS_PER_HEART) {
                SetHeart(FindHudPane(hud, &hudHeartTagsA[playerIndex][heartIndex]), 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f);
                SetHeart(FindHudPane(hud, &hudHeartTagsB[playerIndex][heartIndex]), 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f);
                FindHudPane(hud, &hudHeartTagsC[playerIndex][heartIndex])[PANE_VISIBLE] = 0;
                FindHudPane(hud, &hudHeartTagsD[playerIndex][heartIndex])[PANE_VISIBLE] = 0;
                remainingHealth -= QUARTERS_PER_HEART;
                remainingCapacity -= QUARTERS_PER_HEART;
            } else {
                if (remainingHealth == 0) {
                    SetHeart(FindHudPane(hud, &hudHeartTagsA[playerIndex][heartIndex]), 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f);
                    SetHeart(FindHudPane(hud, &hudHeartTagsB[playerIndex][heartIndex]), 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f);
                    if (remainingCapacity > 0) {
                        FindHudPane(hud, &hudHeartTagsC[playerIndex][heartIndex])[PANE_VISIBLE] = 1;
                        FindHudPane(hud, &hudHeartTagsD[playerIndex][heartIndex])[PANE_VISIBLE] = 1;
                        remainingCapacity -= QUARTERS_PER_HEART;
                    } else {
                        FindHudPane(hud, &hudHeartTagsC[playerIndex][heartIndex])[PANE_VISIBLE] = 0;
                        FindHudPane(hud, &hudHeartTagsD[playerIndex][heartIndex])[PANE_VISIBLE] = 0;
                    }
                } else if (remainingHealth == 1) {
                    SetHeart(FindHudPane(hud, &hudHeartTagsA[playerIndex][heartIndex]), 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f);
                    SetHeart(FindHudPane(hud, &hudHeartTagsB[playerIndex][heartIndex]), 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f);
                    FindHudPane(hud, &hudHeartTagsC[playerIndex][heartIndex])[PANE_VISIBLE] = 0;
                    FindHudPane(hud, &hudHeartTagsD[playerIndex][heartIndex])[PANE_VISIBLE] = 0;
                    remainingCapacity -= QUARTERS_PER_HEART;
                } else if (remainingHealth == 2) {
                    SetHeart(FindHudPane(hud, &hudHeartTagsA[playerIndex][heartIndex]), 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f);
                    SetHeart(FindHudPane(hud, &hudHeartTagsB[playerIndex][heartIndex]), 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f);
                    FindHudPane(hud, &hudHeartTagsC[playerIndex][heartIndex])[PANE_VISIBLE] = 0;
                    FindHudPane(hud, &hudHeartTagsD[playerIndex][heartIndex])[PANE_VISIBLE] = 0;
                    remainingCapacity -= QUARTERS_PER_HEART;
                } else if (remainingHealth == 3) {
                    SetHeart(FindHudPane(hud, &hudHeartTagsA[playerIndex][heartIndex]), 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f);
                    SetHeart(FindHudPane(hud, &hudHeartTagsB[playerIndex][heartIndex]), 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f);
                    FindHudPane(hud, &hudHeartTagsC[playerIndex][heartIndex])[PANE_VISIBLE] = 0;
                    FindHudPane(hud, &hudHeartTagsD[playerIndex][heartIndex])[PANE_VISIBLE] = 0;
                    remainingCapacity -= QUARTERS_PER_HEART;
                }
                remainingHealth = 0;
            }
        }
    }
}
#pragma opt_propagation reset
#pragma opt_lifetimes reset
// Updates one player's HUD panes: shows or hides the player's mark (bit in 0x259), and when the
// player's item (fn_802373EC) changes, shows only the matching item icon of the 12 (both layers)
// plus the three level-2 panes if the item is at level 2.
extern "C" void Hud_UpdatePlayerItemIcon(u8* this_, s32 player) {
    u8* pane;
    u8 shown;
    s32 icon = -1;
    shown = ((HudBitFlag*)(this_ + 0x259))->check(1 << player);
    if (!shown && !Players_GetField_0x454(player)) {
        ResolveLinkedPlayerIndex(player);
        shown = fn_8023BE0C();
        if (shown && !(gHud[0x255] & (u8)(1 << player))) {
            ((HudBitFlag*)(this_ + 0x259))->set(1 << player);
            pane = ((HeartPane*)*(u8**)(this_ + 4))->search(hudMarkTags[player]);
            pane[0xb0] = 1;
        }
    } else if ((u32)Pad_GetHeldButtons(gPadState, PlayerIndexToPadChannel(player), 0x100) == 0 || (gHud[0x255] & (u8)(1 << player)) || Players_GetField_0x454(player)) {
        ((HudBitFlag*)(this_ + 0x259))->clear(1 << player);
        pane = ((HeartPane*)*(u8**)(this_ + 4))->search(hudMarkTags[player]);
        pane[0xb0] = 0;
    }

    switch (fn_802373EC(player)) {
    case 1:
        icon = 5;
        break;
    case 2:
        icon = 0xb;
        break;
    case 3:
        icon = 2;
        break;
    case 4:
        icon = 3;
        break;
    case 5:
        icon = 6;
        break;
    case 6:
        icon = 7;
        break;
    case 7:
        icon = 4;
        break;
    case 8:
        icon = 8;
        break;
    case 9:
        icon = 0xa;
        break;
    case 10:
        icon = 1;
        break;
    case 11:
    case 12:
    case 13:
        icon = 0;
        break;
    }

    if (icon != ((s32*)(this_ + 0x148))[player] || (gHud[0x255] & (u8)(1 << player))) {
        ((s32*)(this_ + 0x148))[player] = icon;
        for (s32 j = 0; j < 12; j++) {
            if (j == icon) {
                pane = ((HeartPane*)*(u8**)(this_ + 4))->search(hudDigitTags0[player][j]);
                pane[0xb0] = 1;
                pane = ((HeartPane*)*(u8**)(this_ + 4))->search(hudDigitTags1[player][j]);
                pane[0xb0] = 1;
            } else {
                pane = ((HeartPane*)*(u8**)(this_ + 4))->search(hudDigitTags0[player][j]);
                pane[0xb0] = 0;
                pane = ((HeartPane*)*(u8**)(this_ + 4))->search(hudDigitTags1[player][j]);
                pane[0xb0] = 0;
            }
        }
        if (fn_8023725C(player) == 2) {
            for (s32 j = 0; j < 3; j++) {
                pane = ((HeartPane*)*(u8**)(this_ + 4))->search(hudItemTags[player][j]);
                pane[0xb0] = 1;
            }
        } else {
            for (s32 j = 0; j < 3; j++) {
                pane = ((HeartPane*)*(u8**)(this_ + 4))->search(hudItemTags[player][j]);
                pane[0xb0] = 0;
            }
        }
    }
}
extern "C" f32 Hud_GetBottomSlideOffset(void* = 0);
extern "C" f32 Hud_GetTopSlideOffset(void* = 0);
extern "C" void PaneState_MoveFromCenter(void* = 0, f32 = 0.0f, f32 = 0.0f);
extern const f32 lbl_80543A6C;
extern "C" void fn_8037EB4C(void);
// Window fades: step an alpha down to `lo`, up to `hi`, or toward `to`.
static inline void HudFadeOut(f32* alpha, f32 step, f32 lo) {
    if (*alpha > step) {
        *alpha = *alpha - step;
    } else {
        *alpha = lo;
    }
}
static inline void HudFadeIn(f32* alpha, f32 step, f32 lim, f32 hi) {
    if (*alpha < lim) *alpha += step; else *alpha = hi;
}
static inline void HudFadeToward(f32* alpha, f32 step, f32 to) {
    if (*alpha > to) {
        *alpha -= step;
        if (*alpha <= to) *alpha = to;
    } else if (*alpha < to) {
        *alpha += step;
        if (*alpha >= to) *alpha = to;
    }
}
#pragma opt_common_subs on
#pragma opt_lifetimes on
extern "C" void fn_80424148(u8* this_, s32 i, u8 flag) {
    f32 a = ((f32*)(this_ + 0x108))[i];
    f32 b = ((f32*)(this_ + 0x128))[i];
    f32 c = ((f32*)(this_ + 0x138))[i];
    if (i >= 2) {
        PaneState_MoveFromCenter(((void**)(this_ + 0x50))[i], lbl_80543A40, Hud_GetBottomSlideOffset(gHud));
        PaneState_MoveFromCenter(((void**)(this_ + 0x60))[i], lbl_80543A40, Hud_GetBottomSlideOffset(gHud));
        PaneState_MoveFromCenter(((void**)(this_ + 0x70))[i], lbl_80543A40, Hud_GetBottomSlideOffset(gHud));
        PaneState_MoveFromCenter(((void**)(this_ + 0x80))[i], lbl_80543A40, Hud_GetBottomSlideOffset(gHud));
        PaneState_MoveFromCenter(((void**)(this_ + 0x90))[i], ((f32*)(this_ + 0xf8))[i], Hud_GetBottomSlideOffset(gHud));
        PaneState_MoveFromCenter(((void**)(this_ + 0xa0))[i], ((f32*)(this_ + 0xf8))[i], Hud_GetBottomSlideOffset(gHud));
        PaneState_MoveFromCenter(((void**)(this_ + 0xb0))[i], ((f32*)(this_ + 0xf8))[i], Hud_GetBottomSlideOffset(gHud));
        PaneState_MoveFromCenter(((void**)(this_ + 0xc0))[i], ((f32*)(this_ + 0xf8))[i], Hud_GetBottomSlideOffset(gHud));
        PaneState_MoveFromCenter(((void**)(this_ + 0xd0))[i], ((f32*)(this_ + 0xf8))[i], Hud_GetBottomSlideOffset(gHud));
        PaneState_MoveFromCenter(((void**)(this_ + 0xe0))[i], ((f32*)(this_ + 0xf8))[i], Hud_GetBottomSlideOffset(gHud));
    } else {
        PaneState_MoveFromCenter(((void**)(this_ + 0x50))[i], lbl_80543A40, Hud_GetTopSlideOffset(gHud));
        PaneState_MoveFromCenter(((void**)(this_ + 0x60))[i], lbl_80543A40, Hud_GetTopSlideOffset(gHud));
        PaneState_MoveFromCenter(((void**)(this_ + 0x70))[i], lbl_80543A40, Hud_GetTopSlideOffset(gHud));
        PaneState_MoveFromCenter(((void**)(this_ + 0x80))[i], lbl_80543A40, Hud_GetTopSlideOffset(gHud));
        PaneState_MoveFromCenter(((void**)(this_ + 0x90))[i], ((f32*)(this_ + 0xf8))[i], Hud_GetTopSlideOffset(gHud));
        PaneState_MoveFromCenter(((void**)(this_ + 0xa0))[i], ((f32*)(this_ + 0xf8))[i], Hud_GetTopSlideOffset(gHud));
        PaneState_MoveFromCenter(((void**)(this_ + 0xb0))[i], ((f32*)(this_ + 0xf8))[i], Hud_GetTopSlideOffset(gHud));
        PaneState_MoveFromCenter(((void**)(this_ + 0xc0))[i], ((f32*)(this_ + 0xf8))[i], Hud_GetTopSlideOffset(gHud));
        PaneState_MoveFromCenter(((void**)(this_ + 0xd0))[i], ((f32*)(this_ + 0xf8))[i], Hud_GetTopSlideOffset(gHud));
        PaneState_MoveFromCenter(((void**)(this_ + 0xe0))[i], ((f32*)(this_ + 0xf8))[i], Hud_GetTopSlideOffset(gHud));
    }
    fn_8042165C((HudSpotState*)this_);
    fn_8037EB4C();
    if ((gHud[0xdc] >> 4) & 1) gHud[0xdc] &= ~(u8)(1 << i);
    u32 shown = this_[0x25d] & (u8)(1 << i);
    if (!((-shown | shown) >> 31) || (gHud[0xdc] & (u8)(1 << i)) || (*(u8**)(gGraphicsMgr + 0x30))[0x284] || gGameContext[0x85]) {
        HudFadeOut(&((f32*)(this_ + 0x108))[i], lbl_80543A44, lbl_80543A40);
        HudFadeOut(&((f32*)(this_ + 0x128))[i], lbl_80543A44, lbl_80543A40);
        HudFadeOut(&((f32*)(this_ + 0x138))[i], lbl_80543A44, lbl_80543A40);
        (*(u8**)(gGraphicsMgr + 0x20))[0x217 + i] = 1;
    } else if (HudCounts()[HUD_HEALTH / 4 + i] == 0) {
        HudFadeToward(&((f32*)(this_ + 0x108))[i], lbl_80543A44, lbl_80543A48);
        if ((*(u8**)(gGraphicsMgr + 0x20))[0x148 + i]) {
            HudFadeIn(&((f32*)(this_ + 0x128))[i], lbl_80543A44, lbl_80543A6C, lbl_80543A4C);
            HudFadeToward(&((f32*)(this_ + 0x138))[i], lbl_80543A44, lbl_80543A48);
        } else {
            HudFadeOut(&((f32*)(this_ + 0x128))[i], lbl_80543A44, lbl_80543A40);
            HudFadeOut(&((f32*)(this_ + 0x138))[i], lbl_80543A44, lbl_80543A40);
        }
    } else {
        HudFadeIn(&((f32*)(this_ + 0x108))[i], lbl_80543A44, lbl_80543A6C, lbl_80543A4C);
        HudFadeIn(&((f32*)(this_ + 0x128))[i], lbl_80543A44, lbl_80543A6C, lbl_80543A4C);
        HudFadeIn(&((f32*)(this_ + 0x138))[i], lbl_80543A44, lbl_80543A6C, lbl_80543A4C);
    }
    if (a == ((f32*)(this_ + 0x108))[i] && b == ((f32*)(this_ + 0x128))[i] && c == ((f32*)(this_ + 0x138))[i] && !flag) return;
    for (s32 j = 0; j < 4; j++)
        ((SubObj*)((HeartPane*)*(u8**)(this_ + 4))->search(hudMeterTags[i][j]))->w07(this_[0x218] * *(f32*)(this_ + 0x108 + i * 4));
    for (s32 j = 0; j < 3; j++) {
        SubObj* pane = (SubObj*)((HeartPane*)*(u8**)(this_ + 4))->search(hudBadgeTags[i][j]);
        f32 baseAlpha = this_[0x219 + j];
        pane->w07(baseAlpha * *(f32*)(this_ + 0x108 + i * 4));
    }
    for (s32 j = 0; j < 8; j++) {
        ((SubObj*)((HeartPane*)*(u8**)(this_ + 4))->search(hudHeartTagsA[i][j]))->w07(this_[0x21c] * *(f32*)(this_ + 0x108 + i * 4));
        ((SubObj*)((HeartPane*)*(u8**)(this_ + 4))->search(hudHeartTagsB[i][j]))->w07(this_[0x21d] * *(f32*)(this_ + 0x108 + i * 4));
        ((SubObj*)((HeartPane*)*(u8**)(this_ + 4))->search(hudHeartTagsC[i][j]))->w07(this_[0x21e] * *(f32*)(this_ + 0x108 + i * 4));
        ((SubObj*)((HeartPane*)*(u8**)(this_ + 4))->search(hudHeartTagsD[i][j]))->w07(this_[0x21f] * *(f32*)(this_ + 0x108 + i * 4));
    }
    for (s32 j = 0; j < 3; j++) {
        SubObj* pane = (SubObj*)((HeartPane*)*(u8**)(this_ + 4))->search(hudItemTagsA[i][j]);
        f32 baseAlpha = this_[0x220 + j];
        pane->w07(baseAlpha * *(f32*)(this_ + 0x108 + i * 4));
        pane = (SubObj*)((HeartPane*)*(u8**)(this_ + 4))->search(hudItemTags[i][j]);
        baseAlpha = this_[0x223 + j];
        pane->w07(baseAlpha * *(f32*)(this_ + 0x108 + i * 4));
    }
    for (s32 j = 0; j < 12; j++) {
        ((SubObj*)((HeartPane*)*(u8**)(this_ + 4))->search(hudDigitTags0[i][j]))->w07(this_[0x226] * *(f32*)(this_ + 0x108 + i * 4));
        ((SubObj*)((HeartPane*)*(u8**)(this_ + 4))->search(hudDigitTags1[i][j]))->w07(this_[0x227] * *(f32*)(this_ + 0x108 + i * 4));
    }
    ((SubObj*)((HeartPane*)*(u8**)(this_ + 4))->search(hudPairTags[i][0]))->w07(this_[0x228] * ((f32*)(this_ + 0x108))[i]);
    ((SubObj*)((HeartPane*)*(u8**)(this_ + 4))->search(hudPairTags[i][1]))->w07(this_[0x229] * ((f32*)(this_ + 0x108))[i]);
    for (s32 j = 0; j < 5; j++) {
        ((SubObj*)((HeartPane*)*(u8**)(this_ + 4))->search(hudTimerTagsA[i][j]))->w07(this_[0x22a] * *(f32*)(this_ + 0x108 + i * 4));
        ((SubObj*)((HeartPane*)*(u8**)(this_ + 4))->search(hudTimerTagsB[i][j]))->w07(this_[0x22b] * *(f32*)(this_ + 0x108 + i * 4));
    }
    for (s32 j = 0; j < 6; j++) {
        SubObj* pane = (SubObj*)((HeartPane*)*(u8**)(this_ + 4))->search(hudIconTags[i][j]);
        f32 baseAlpha = this_[0x22c + j];
        pane->w07(baseAlpha * *(f32*)(this_ + 0x108 + i * 4));
    }
    ((SubObj*)((HeartPane*)*(u8**)(this_ + 0x18))->search(hudRa02Tags[i]))->w07(this_[0x232] * ((f32*)(this_ + 0x138))[i]);
    ((SubObj*)((HeartPane*)*(u8**)(this_ + 4))->search(hudRa01Tags[i]))->w07(this_[0x233] * ((f32*)(this_ + 0x128))[i]);
    ((SubObj*)((HeartPane*)*(u8**)(this_ + 0x18))->search(hudStTags[i][0]))->w07(this_[0x234] * ((f32*)(this_ + 0x108))[i]);
    ((SubObj*)((HeartPane*)*(u8**)(this_ + 0x18))->search(hudStTags[i][1]))->w07(this_[0x235] * ((f32*)(this_ + 0x108))[i]);
    ((SubObj*)((HeartPane*)*(u8**)(this_ + 4))->search(hudMarkTags[i]))->w07(this_[0x236] * ((f32*)(this_ + 0x108))[i]);
    ((SubObj*)((HeartPane*)*(u8**)(this_ + 4))->search(hudNoiTags[i]))->w07(this_[0x237] * ((f32*)(this_ + 0x108))[i]);
    ((SubObj*)((HeartPane*)*(u8**)(this_ + 4))->search(hudNameTags[0][i]))->w07(this_[0x238] * ((f32*)(this_ + 0x108))[i]);
    ((SubObj*)((HeartPane*)*(u8**)(this_ + 4))->search(hudNm03Tags[i]))->w07(this_[0x239] * ((f32*)(this_ + 0x108))[i]);
    ((SubObj*)((HeartPane*)*(u8**)(this_ + 4))->search(hudNm02Tags[i]))->w07(this_[0x23a] * ((f32*)(this_ + 0x108))[i]);
    ((SubObj*)((HeartPane*)*(u8**)(this_ + 4))->search(hudNm01Tags[i]))->w07(this_[0x23b] * ((f32*)(this_ + 0x108))[i]);
}
extern "C" void fn_80425128(u8* this_) {
    s32 j;
    s32 bit;
    s32 flag;
    s32 i;

    for (i = 0; i < 4; i++) {
        bit = 1 << i;
        flag = (gGameContext[0x82] & (u8)bit) != 0;
        if (flag != 0) {
            ((u32*)gGameSharedState)[HUD_HEALTH / 4 + i] = fn_80237774(i);
            for (j = 0; j < 4; j++) {
                if (j != i && IsPlayerLinked(j) && GetPlayerLinkTargetIndex(j) == i) {
                    ((u32*)gGameSharedState)[HUD_HEALTH / 4 + j] = ((u32*)gGameSharedState)[HUD_HEALTH / 4 + i];
                }
            }
            this_[0x256] |= (u8)bit;
            *(u32*)(this_ + 0x168 + i * 4) = 0;
            ((u32*)gGameSharedState)[HUD_FORCE_GEMS / 4 + i] = fn_80236100(i);
            this_[0x257] |= (u8)bit;
            *(u32*)(this_ + 0x178 + i * 4) = 0;
        }
    }
}

extern "C" s32 Players_GetForceGems(s32 i);
extern "C" void PlayPlayerSoundByIndex(s32 i, s32 msg);
extern "C" void fn_8023619C(s32 i, s32 v);
extern "C" void fn_802362C4(s32 i, s32 v);
extern "C" void fn_80425234(u8* this_, s32 i, s32 val, u8 flag) {
    s32 k;
    s32 sum;
    u32* table;

    if (IsPlayerLinked(i)) {
        k = GetPlayerLinkTargetIndex(i);
    } else {
        k = i;
    }
    if (flag) {
        sum = val + (s32)fn_80236100(k);
        if (sum > 9999) {
            val = 9999 - Players_GetForceGems(k);
        } else if (sum < -5000) {
            val = -5000 - Players_GetForceGems(k);
        }
    } else {
        sum = val + Players_GetForceGems(k);
        if (sum > 9999) {
            val = 9999 - Players_GetForceGems(k);
        } else if (sum < 0) {
            if (Players_GetForceGems(k) <= 0) {
                val = 0;
            } else {
                val = -Players_GetForceGems(k);
            }
        }
    }
    if (val >= 1000 || val <= -1000) {
        s32 a = __abs(val);
        ((s16*)(this_ + 0x1f8))[i] = a / 100;
        ((s16*)(this_ + 0x200))[i] = 0;
    } else {
        PlayPlayerSoundByIndex(i, 0x20034);
    }
    if (flag) {
        fn_8023619C(k, val);
    } else {
        fn_802362C4(k, val);
    }
    table = (u32*)gGameSharedState;
    table[HUD_FORCE_GEMS / 4 + k] = fn_80236100(k);
    ((u32*)(this_ + 0x178))[k] = 0;
    this_[0x257] |= (u8)(1 << k);
}

// Copies player i's counter to every player linked to i.
static inline void SyncLinkedCount(s32 i) {
    u8* table = gGameSharedState;
    for (int j = 0; j < 4; j++) {
        if (j != i && IsPlayerLinked(j) && GetPlayerLinkTargetIndex(j) == i) {
            *(s32*)(table + j * 4 + HUD_HEALTH) = *(s32*)(table + i * 4 + HUD_HEALTH);
        }
    }
}

extern "C" void fn_80230EB8(s32 i, s32 a);
extern u8 gMenuSettings[];

// Displayed count of player i.
static inline s32 ShownCount1(s32 i) { return ((s32*)(gGameSharedState + HUD_HEALTH))[i]; }

// Steps player i's displayed count toward the real one by 2 every other frame.
static inline void StepCount2(u8* this_, s32 i) {
    s32 shown;
    s32 over;
    s32* count = &((s32*)(gGameSharedState + HUD_FORCE_GEMS))[i];
    shown = *count;
    if (shown < (s32)fn_80236100(i)) {
        ((s32*)(this_ + 0x178))[i] = ((s32*)(this_ + 0x178))[i] + 1;
        if (((s32*)(this_ + 0x178))[i] >= 2) {
            *count = *count + 2;
            shown = *count;
            if (shown >= (s32)fn_80236100(i)) {
                *count = fn_80236100(i);
                fn_80230EB8(i, 0x51);
            } else {
                fn_80230EB8(i, 4);
            }
            this_[0x257] |= (u8)(1 << i);
            ((s32*)(this_ + 0x178))[i] = 0;
        }
    } else {
        over = *count;
        if (over > (s32)fn_80236100(i)) {
            ((s32*)(this_ + 0x178))[i] = ((s32*)(this_ + 0x178))[i] + 1;
            if (((s32*)(this_ + 0x178))[i] >= 2) {
                *count = *count - 2;
                over = *count;
                if (over < (s32)fn_80236100(i)) {
                    *count = fn_80236100(i);
                    fn_80230EB8(i, 0x51);
                } else {
                    fn_80230EB8(i, 0x4e);
                }
                this_[0x257] |= (u8)(1 << i);
                ((s32*)(this_ + 0x178))[i] = 0;
            }
        } else {
            ((s32*)(this_ + 0x178))[i] = 0;
        }
    }
}

struct J2DPane {
    JGeometry::TBox2<f32>* getBounds();
};

// Pane reached through GetKeyed: resize(w, h) at vtable 0x18.
struct HudResizePane {
    virtual void r00();
    virtual void r01();
    virtual void r02();
    virtual void r03();
    virtual void resize(f32 w, f32 h);
};

static inline BOOL HudBitSet(u8 flags, u8 mask) { return (flags & mask) != 0; }

// The counters the HUD currently shows (gGameSharedState).
struct HudShownCounts {
    u8 pad0[HUD_HEALTH];
    s32 countD8[4];
    s32 countE8[4];
    u8 padF8[0x10];
    s32 count108[4];
};

struct HudAlphas {
    u8 pad0[0xf8];
    f32 alpha[4]; // 0xf8
};

// Shows or hides a player's part of the HUD.
static inline void HudUpdateActive(u8* this_, u8 mask) {
    if (HudBitSet(gGameContext[0x82], mask) == FALSE) {
        this_[0x25d] &= ~mask;
    } else if (HudBitSet(gHud[0xdd], mask) != FALSE && !(this_[0x25c] & mask)) {
        this_[0x25c] |= mask;
        this_[0x25d] |= mask;
    } else if (gHud[0xdc] & 0x10) {
        this_[0x25d] &= ~mask;
    } else if (*(s32*)(gGameContext + 0x4c) == 0xb) {
        this_[0x25d] &= ~mask;
    }
}

// Where each player's window is on the screen (*(gGraphicsMgr + 0x20)).
struct HudWindows {
    struct Rect {
        s32 x, y, w, h;
    };
    u8 pad0[0x148];
    u8 shown[4];       // 0x148
    u8 pad14C[0x84];
    Rect rect[4];      // 0x1d0
};

extern "C" void fn_80422824(u8* this_);
extern "C" u8 fn_8023BD70(s32 i);
extern "C" void UpdateGbaWindow(void* p);
extern const f32 lbl_80543A68;
extern const f32 lbl_80543A70;
extern const f32 lbl_80543A74;
extern const f32 lbl_80543A78;
extern const f32 lbl_80543A7C;
extern const f32 lbl_80543A80;
extern const f32 lbl_80543A84;

extern "C" void fn_804253E0(u8* hud, s32 playerIndex) {
    // Animate the displayed counters toward the actual totals and pace the queued sounds.
    s16* soundTimerSlot;
    s32 increaseLinkIndex, decreaseLinkIndex;
    u8 *countsOnIncrease, *countsOnDecrease;
    if (ShownCount1(playerIndex) < (s32)fn_80237774(playerIndex)) {
        ((s32*)(hud + 0x168))[playerIndex] = ((s32*)(hud + 0x168))[playerIndex] + 1;
        if (((s32*)(hud + 0x168))[playerIndex] >= 10) {
            ((s32*)(gGameSharedState + HUD_HEALTH))[playerIndex] = ((s32*)(gGameSharedState + HUD_HEALTH))[playerIndex] + 1;
            countsOnIncrease = gGameSharedState;
            for (increaseLinkIndex = 0; increaseLinkIndex < 4; increaseLinkIndex++) {
                if (increaseLinkIndex != playerIndex && IsPlayerLinked(increaseLinkIndex) && GetPlayerLinkTargetIndex(increaseLinkIndex) == playerIndex) {
                    *(s32*)(countsOnIncrease + increaseLinkIndex * 4 + HUD_HEALTH) = *(s32*)(countsOnIncrease + playerIndex * 4 + HUD_HEALTH);
                }
            }
            hud[0x256] |= (u8)(1 << playerIndex);
            ((s32*)(hud + 0x168))[playerIndex] = 0;
            fn_80230EB8(playerIndex, 9);
            ((s16*)(hud + 0x1e8))[playerIndex] = *(s16*)(gMenuSettings + 0x74) * *(s16*)(gMenuSettings + 0x76) + 0x1e;
            ((s32*)(hud + 0x1b8))[playerIndex] = ((s32*)(hud + 0x1a8))[playerIndex];
            ((s32*)(hud + 0x1a8))[playerIndex] = ((s32*)(gGameSharedState + HUD_HEALTH))[playerIndex];
            ((s32*)(hud + 0x1c8))[playerIndex] = fn_80237810(playerIndex);
        }
    } else if (ShownCount1(playerIndex) > (s32)fn_80237774(playerIndex)) {
        s32 playerBit = 1 << playerIndex;
        gGameSharedState[SHARED_FLAG_OFFSET(0x24a)] |= (u8)playerBit;
        ((s32*)(hud + 0x168))[playerIndex] = ((s32*)(hud + 0x168))[playerIndex] + 1;
        if (((s32*)(hud + 0x168))[playerIndex] >= 10) {
            ((s32*)(gGameSharedState + HUD_HEALTH))[playerIndex] = ((s32*)(gGameSharedState + HUD_HEALTH))[playerIndex] - 1;
            countsOnDecrease = gGameSharedState;
            for (decreaseLinkIndex = 0; decreaseLinkIndex < 4; decreaseLinkIndex++) {
                if (decreaseLinkIndex != playerIndex && IsPlayerLinked(decreaseLinkIndex) && GetPlayerLinkTargetIndex(decreaseLinkIndex) == playerIndex) {
                    *(s32*)(countsOnDecrease + decreaseLinkIndex * 4 + HUD_HEALTH) = *(s32*)(countsOnDecrease + playerIndex * 4 + HUD_HEALTH);
                }
            }
            hud[0x256] |= (u8)playerBit;
            ((s32*)(hud + 0x168))[playerIndex] = 0;
        }
        ((s16*)(hud + 0x1e8))[playerIndex] = *(s16*)(gMenuSettings + 0x74) * *(s16*)(gMenuSettings + 0x76) + 0x1e;
        ((s32*)(hud + 0x1b8))[playerIndex] = ((s32*)(hud + 0x1a8))[playerIndex];
        ((s32*)(hud + 0x1a8))[playerIndex] = ((s32*)(gGameSharedState + HUD_HEALTH))[playerIndex];
        ((s32*)(hud + 0x1c8))[playerIndex] = fn_80237810(playerIndex);
    } else {
        ((s32*)(hud + 0x168))[playerIndex] = 0;
    }

    StepCount2(hud, playerIndex);

    soundTimerSlot = (s16*)(hud + playerIndex * 2);
    if (soundTimerSlot[0x1f8 / 2] > 0) {
        if (soundTimerSlot[0x200 / 2] == 0) {
            soundTimerSlot[0x1f8 / 2]--;
            PlayPlayerSoundByIndex(playerIndex, 0x20034);
            if (soundTimerSlot[0x1f8 / 2] != 0) {
                soundTimerSlot[0x200 / 2] = 12;
            }
        } else {
            soundTimerSlot[0x200 / 2]--;
        }
    }
}

// One player's counters, crowns and timer bars.
static inline void HudUpdatePlayer(void* obj, s32 i) {
    u8 mask = 1 << i;
    u8* this_ = (u8*)obj;
    HudUpdateActive(this_, mask);
    if (gGameContext[0x82] & mask) {
        fn_804253E0(this_, i);
        if ((gGameContext[0x83] >> (i * 2) & 3U) == 1) {
            if (GetPlayerRoom(i) >= 8) {
                if (!(this_[0x258] & mask)) {
                    this_[0x258] |= (u8)(1 << i);
                    GetHeart(*(u8**)(this_ + 0x18), ((u64*)(lbl_8048E1B8 + 0xda8))[i])[0xb0] = 1;
                    GetHeart(*(u8**)(this_ + 4), ((u64*)(lbl_8048E1B8 + 0xdc8))[i])[0xb0] = 1;
                    GetHeart(*(u8**)(this_ + 4), ((u64*)(lbl_8048E1B8 + 0xde8))[i])[0xb0] = 0;
                }
            } else if (this_[0x258] & mask) {
                this_[0x258] &= ~mask;
                GetHeart(*(u8**)(this_ + 0x18), ((u64*)(lbl_8048E1B8 + 0xda8))[i])[0xb0] = 0;
                GetHeart(*(u8**)(this_ + 4), ((u64*)(lbl_8048E1B8 + 0xdc8))[i])[0xb0] = 0;
                GetHeart(*(u8**)(this_ + 4), ((u64*)(lbl_8048E1B8 + 0xde8))[i])[0xb0] = 1;
            }
        }
        Hud_UpdatePlayerItemIcon(this_, i);
        if ((gGameContext[0x83] >> (i * 2) & 3U) == 2) {
            if (!(this_[0x25a] & mask)) {
                if (fn_8023BD70(i)) {
                    this_[0x25a] |= (u8)(1 << i);
                    GetHeart(*(u8**)(this_ + 4), ((u64*)(lbl_8048E1B8 + 0xec8))[i])[0xb0] = 1;
                }
            } else if ((u32)Pad_GetHeldButtons(gPadState, PlayerIndexToPadChannel(i), 0x100) == 0 || (this_[0x255] & mask)) {
                this_[0x25a] &= ~mask;
                GetHeart(*(u8**)(this_ + 4), ((u64*)(lbl_8048E1B8 + 0xec8))[i])[0xb0] = 0;
            }
        }
        if (this_[0x255] & mask) {
            s32 v = ((HudShownCounts*)gGameSharedState)->count108[i];
            if (v > 0x180) {
                v = 0x180;
            }
            if (v < 0) {
                v = 0;
            }
            for (int j = 0; j < 4; j++) {
                if (v >= 0x60) {
                    u8* pane = GetHeart(*(u8**)(this_ + 4), ((u64(*)[4])(lbl_8048E1B8 + 0x148))[i][j]);
                    ((HudResizePane*)GetHeart(*(u8**)(this_ + 4), ((u64(*)[4])(lbl_8048E1B8 + 0x148))[i][j]))
                        ->resize(*(f32*)(this_ + 0xf4), *(f32*)(pane + 0x2c) - *(f32*)(pane + 0x24));
                    v -= 0x60;
                } else {
                    u8* pane = GetHeart(*(u8**)(this_ + 4), ((u64(*)[4])(lbl_8048E1B8 + 0x148))[i][j]);
                    ((HudResizePane*)GetHeart(*(u8**)(this_ + 4), ((u64(*)[4])(lbl_8048E1B8 + 0x148))[i][j]))
                        ->resize(*(f32*)(this_ + 0xf4) * ((f32)v / lbl_80543A68), *(f32*)(pane + 0x2c) - *(f32*)(pane + 0x24));
                    v = 0;
                }
            }
        }
        Hud_UpdateForceGemCounter(this_, i);
        fn_80423804(this_, i);
    }
}

// Keeps a player's window rectangle up to date and slides its frame in or out.
static inline void HudUpdateWindow(HudAlphas* hud, s32 k) {
    u8* this_ = (u8*)hud;
    fn_80424148(this_, k, 0);
    if ((*(HudWindows**)(gGraphicsMgr + 0x20))->shown[k] != 0) {
        s32 y;
        s32 x;
        x = (s32)((J2DPane*)GetHeart(*(u8**)(this_ + 4), ((u64*)(lbl_8048E1B8 + 0xdc8))[k]))->getBounds()->i.x;
        y = (s32)((J2DPane*)GetHeart(*(u8**)(this_ + 4), ((u64*)(lbl_8048E1B8 + 0xdc8))[k]))->getBounds()->i.y;
        u8* p = GetHeart(*(u8**)(this_ + 4), ((u64*)(lbl_8048E1B8 + 0xdc8))[k]);
        f32 w = *(f32*)(p + 0x28) - *(f32*)(p + 0x20);
        p = GetHeart(*(u8**)(this_ + 4), ((u64*)(lbl_8048E1B8 + 0xdc8))[k]);
        f32 h = *(f32*)(p + 0x2c) - *(f32*)(p + 0x24);
        HudWindows* windows = *(HudWindows**)(gGraphicsMgr + 0x20);
        windows->rect[k].x = x;
        windows->rect[k].y = y;
        windows->rect[k].w = (s32)w;
        windows->rect[k].h = (s32)h;
        if (k == 0 || k == 2) {
            if (hud->alpha[k] < lbl_80543A70) {
                hud->alpha[k] = hud->alpha[k] + lbl_80543A74;
            } else {
                hud->alpha[k] = lbl_80543A78;
            }
        } else {
            if (hud->alpha[k] > lbl_80543A7C) {
                hud->alpha[k] = hud->alpha[k] - lbl_80543A74;
            } else {
                hud->alpha[k] = lbl_80543A80;
            }
        }
    } else {
        if (k == 0 || k == 2) {
            if (hud->alpha[k] < lbl_80543A74) {
                hud->alpha[k] = lbl_80543A40;
            } else {
                hud->alpha[k] = hud->alpha[k] - lbl_80543A74;
            }
        } else {
            if (hud->alpha[k] > lbl_80543A84) {
                hud->alpha[k] = lbl_80543A40;
            } else {
                hud->alpha[k] = hud->alpha[k] + lbl_80543A74;
            }
        }
    }
}

#pragma inline_max_size(4000)
#pragma inline_max_total_size(20000)
extern "C" void fn_804257E4(u8* this_) {
    s32 i;

    for (i = 0; i < 4; i++) {
        HudUpdatePlayer(this_, i);
    }

    fn_80422824(this_);

    for (s32 k = 0; k < 4; k++) {
        HudUpdateWindow((HudAlphas*)this_, k);
    }

    for (i = 0; i < 4; i++) {
        if (gGameContext[0x82] & (u8)(1 << i)) {
            fn_8042215C(this_, i);
            fn_80421D78(this_, i);
        }
    }
    for (i = 0; i < 4; i++) {
        if (gGameContext[0x82] & (u8)(1 << i)) {
            Hud_FadePlayerWindow(this_, i, 0);
        }
    }
    UpdateGbaWindow(*(void**)(this_ + 0xf0));
    this_[0x255] = 0;
    this_[0x256] = 0;
    this_[0x257] = 0;
}
#pragma inline_max_total_size reset
#pragma inline_max_size reset
extern "C" void fn_80425F24(u8* this_) {
    Graphics_SetOrthoPort(gGraphicsMgr);
    (*(J2DScreen**)(this_ + 0x18))->draw(lbl_80543A40, lbl_80543A40, *(J2DGrafContext**)(gGraphicsMgr + 0x10));
}

extern u8* sManager__8JUTVideo;
extern const f32 lbl_80543A58;
extern const f32 lbl_80543A88;
extern const f32 lbl_80543A8C;
extern "C" void fn_8044148C(void*);
// True in the two game states where the per-player timers stay hidden.
static inline bool HudHideTimer() {
    if (*(s32*)(gGameContext + 0x4c) == 0xb) return true;
    return gGameContext[0x88] == 2;
}
#pragma fp_contract on
#pragma opt_propagation reset
#pragma opt_common_subs off
// Draw player status and countdown overlays at projected positions, then draw the main HUD.
extern "C" void fn_80425F6C(u8* hud) {
    f32 statusY;
    f32 statusX;
    f32 countdownY;
    f32 countdownX;
    f32 projectedPosition[3];
    f32 right;
    f32 bottom;
    f32 width;
    f32 height;
    f32 cameraScale = *(f32*)(*(u8**)(gGraphicsMgr + 0x24) + 0x858);
    f32 hudScale = *(f32*)(gMenuSettings + 0x40);
    u8* renderMode = *(u8**)(sManager__8JUTVideo + 4);
    width = hudScale * ((f32)(s32)*(u16*)(renderMode + 4) / cameraScale);
    height = hudScale * ((f32)(s32)*(u16*)(renderMode + 6) / cameraScale);
    right = lbl_80543A40 + width;
    bottom = lbl_80543A40 + height;
    for (s32 playerIndex = 0; playerIndex < 4; playerIndex++) {
        if (gGameContext[0x82] & (u8)(1 << playerIndex)) {
            u8* timers = hud + 2 * playerIndex;
            u8* screens = hud + 4 * playerIndex;
            if (GetPlayerRoom(ResolveLinkedPlayerIndex(playerIndex)) < 8) {
                if (*(s16*)(timers + 0x1e8) > 0 && (gSaveSlots + 0xc8 * *(s32*)(gSaveSlots + 0x10))[0x89] != 0) {
                    Camera_ProjectToScreen(*(void**)(gGraphicsMgr + 0x24), GetPlayerPosition(ResolveLinkedPlayerIndex(playerIndex)), 0, 0, projectedPosition);
                    renderMode = *(u8**)(sManager__8JUTVideo + 4);
                    s32 fbWidth = *(u16*)(renderMode + 4);
                    s32 efbHeight = *(u16*)(renderMode + 6);
                    J2DOrthoGraph* graph = (*(J2DOrthoGraph**)(hud + 0x4c));
                    f32 offset = (f32)(s32)*(s16*)(gMenuSettings + 0x4e);
                    f32 x = width * (projectedPosition[0] / (f32)fbWidth);
                    statusX = x - (f32)fbWidth * lbl_80543A58;
                    f32 y = height * (projectedPosition[1] / (f32)efbHeight);
                    statusY = offset + (y - (f32)efbHeight * lbl_80543A58);
                    JGeometry::TBox2<f32> box(lbl_80543A40, lbl_80543A40, right, bottom);
                    graph->setOrtho(box, lbl_80543A88, lbl_80543A8C);
                    ((*(J2DOrthoGraph**)(hud + 0x4c)))->setPort();
                    (*(J2DScreen**)(screens + 8))->draw(statusX, statusY, *(J2DGrafContext**)(hud + 0x4c));
                    *(s16*)(timers + 0x208) = 0;
                } else if (!HudHideTimer()) {
                    if (((s32(*)(s32))fn_802366CC)(ResolveLinkedPlayerIndex(playerIndex)) > 0) {
                        if (((s32(*)(s32))fn_802366CC)(ResolveLinkedPlayerIndex(playerIndex)) < 300) {
                            Camera_ProjectToScreen(*(void**)(gGraphicsMgr + 0x24), GetPlayerPosition(ResolveLinkedPlayerIndex(playerIndex)), 0, 0, projectedPosition);
                            renderMode = *(u8**)(sManager__8JUTVideo + 4);
                            s32 fbWidth = *(u16*)(renderMode + 4);
                            s32 efbHeight = *(u16*)(renderMode + 6);
                            J2DOrthoGraph* graph = (*(J2DOrthoGraph**)(hud + 0x4c));
                            f32 offset = (f32)(s32)*(s16*)(gMenuSettings + 0x4e);
                            f32 x = width * (projectedPosition[0] / (f32)fbWidth);
                            countdownX = x - (f32)fbWidth * lbl_80543A58;
                            f32 y = height * (projectedPosition[1] / (f32)efbHeight);
                            countdownY = offset + (y - (f32)efbHeight * lbl_80543A58);
                            JGeometry::TBox2<f32> box(lbl_80543A40, lbl_80543A40, right, bottom);
                            graph->setOrtho(box, lbl_80543A88, lbl_80543A8C);
                            ((*(J2DOrthoGraph**)(hud + 0x4c)))->setPort();
                            (*(J2DScreen**)(screens + 0x2c))->draw(countdownX, countdownY, *(J2DGrafContext**)(hud + 0x4c));
                        }
                    }
                }
            }
        }
    }
    Graphics_SetOrthoPort(gGraphicsMgr);
    (*(J2DScreen**)(hud + 4))->draw(lbl_80543A40, lbl_80543A40, *(J2DGrafContext**)(gGraphicsMgr + 0x10));
    fn_8044148C(*(void**)(hud + 0xf0));
}
#pragma opt_common_subs reset

// The HUD's per-player state, as reset by fn_804263A8.
struct HudPlayers {
    u8 pad0[0xf8];
    f32 slide[4];      // 0x0f8
    f32 alpha108[4];   // 0x108
    f32 alpha118[4];   // 0x118
    f32 alpha128[4];   // 0x128
    f32 alpha138[4];   // 0x138
    s32 last148[4];    // 0x148
    s32 unk158[4];     // 0x158
    s32 timer168[4];   // 0x168
    s32 timer178[4];   // 0x178
    s32 timer188[4];   // 0x188
    s32 spotTimer[4];  // 0x198
    s32 count1A8[4];   // 0x1a8
    s32 count1B8[4];   // 0x1b8
    s32 count1C8[4];   // 0x1c8
    s32 count1D8[4];   // 0x1d8
    s16 timer1E8[4];   // 0x1e8
    u16 blocked[4];    // 0x1f0
    s16 timer1F8[4];   // 0x1f8
    s16 timer200[4];   // 0x200
    s16 timer208[4];   // 0x208
    u8 pad210[0x3d];
    u8 spot[4];        // 0x24d
    u8 lastSpot[4];    // 0x251
    u8 dirty[3];       // 0x255
    u8 flags[4];       // 0x258
    u8 seen;           // 0x25c
    u8 active;         // 0x25d
};


#pragma opt_propagation on
static inline BOOL HudBitOn(u8 flags, u8 mask) { return (flags & mask) ? TRUE : FALSE; }

// Takes a player's counters from the game.
static inline void HudLoadPlayerCounts(s32 i) {
    ((HudShownCounts*)gGameSharedState)->countD8[i] = fn_80237774(i);
    ((HudShownCounts*)gGameSharedState)->countE8[i] = fn_80236100(i);
    ((HudShownCounts*)gGameSharedState)->count108[i] = fn_802375B0(i);
}

// Marks whether a player's window is in use.
static inline void HudUpdateActive(HudPlayers* hud, u8 mask) {
    if (!HudBitOn(gGameContext[0x82], mask)) {
        hud->active &= ~mask;
    } else if (HudBitOn(gHud[0xdd], mask) && !(hud->seen & mask)) {
        hud->seen |= mask;
        hud->active |= mask;
    } else if (gHud[0xdc] & 0x10) {
        hud->active &= ~mask;
    } else if (*(s32*)(gGameContext + 0x4c) == 0xb) {
        hud->active &= ~mask;
    }
}

#pragma opt_propagation on
extern "C" void fn_804263A8(HudPlayers* hud) {
    u8* this_ = (u8*)hud;
    s32 i;

    for (i = 0; i < 4; i++) {
        HudUpdateActive(hud, 1 << i);
        HudLoadPlayerCounts(i);
        hud->unk158[i] = 0x180;
        hud->timer168[i] = 0;
        hud->timer178[i] = 0;
        hud->timer188[i] = 0;
        hud->alpha138[i] = hud->alpha128[i] = hud->alpha118[i] = hud->alpha108[i] = hud->slide[i] = lbl_80543A40;
        hud->lastSpot[i] = i;
        hud->spot[i] = 0xff;
        hud->blocked[i] = 0;
        hud->spotTimer[i] = 0;
        hud->count1A8[i] = 0;
        hud->count1B8[i] = 0;
        hud->count1C8[i] = 0;
        hud->timer1E8[i] = 0;
        hud->timer1F8[i] = 0;
        hud->timer200[i] = 0;
        hud->count1D8[i] = 0;
        hud->timer208[i] = 0;
    }

    for (i = 0; i < 4; i++) {
        if (gGameContext[0x82] & (u8)(1 << i)) {
            Hud_FadePlayerWindow(this_, i, 1);
        }
    }

    for (i = 0; i < 3; i++) {
        hud->dirty[i] = 0xf;
    }
    for (i = 0; i < 4; i++) {
        hud->flags[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        hud->last148[i] = -2;
    }

    for (s32 j = 0; j < 4; j++) {
        if (gGameContext[0x82] & (u8)(1 << j)) {
            GetHeart(*(u8**)(this_ + 0x18), hudSt02Tags[j])[0xb0] = 0;
            GetHeart(*(u8**)(this_ + 0x18), hudRa02Tags[j])[0xb0] = 0;
            GetHeart(*(u8**)(this_ + 4), hudRa01Tags[j])[0xb0] = 0;
            GetHeart(*(u8**)(this_ + 4), hudDataTags2[j])[0xb0] = 1;
            GetHeart(*(u8**)(this_ + 4), hudMarkTags[j])[0xb0] = 0;
            GetHeart(*(u8**)(this_ + 4), hudIibTags[j])[0xb0] = 1;
            if (gSaveSlots[*(s32*)(gSaveSlots + 0x10) * 0xc8 + 0x89]) {
                GetHeart(*(u8**)(this_ + 4), hudDataTags0[j])[0xb0] = 1;
            } else {
                GetHeart(*(u8**)(this_ + 4), hudDataTags0[j])[0xb0] = 0;
            }
            if (((gGameContext[0x83] >> (j * 2)) & 3U) == 2) {
                GetHeart(*(u8**)(this_ + 4), hudDataTags3[j])[0xb0] = 1;
                GetHeart(*(u8**)(this_ + 4), hudDataTags1[j])[0xb0] = 1;
                GetHeart(*(u8**)(this_ + 4), hudNameTags[0][j])[0xb0] = 0;
            } else {
                GetHeart(*(u8**)(this_ + 4), hudDataTags3[j])[0xb0] = 0;
                GetHeart(*(u8**)(this_ + 4), hudDataTags1[j])[0xb0] = 0;
                GetHeart(*(u8**)(this_ + 4), hudNameTags[0][j])[0xb0] = 0;
            }
        } else {
            GetHeart(*(u8**)(this_ + 0x18), hudSt02Tags[j])[0xb0] = 0;
            GetHeart(*(u8**)(this_ + 0x18), hudRa02Tags[j])[0xb0] = 0;
            GetHeart(*(u8**)(this_ + 4), hudRa01Tags[j])[0xb0] = 0;
            GetHeart(*(u8**)(this_ + 4), hudDataTags2[j])[0xb0] = 0;
            GetHeart(*(u8**)(this_ + 4), hudDataTags3[j])[0xb0] = 0;
            GetHeart(*(u8**)(this_ + 4), hudMarkTags[j])[0xb0] = 0;
            GetHeart(*(u8**)(this_ + 4), hudIibTags[j])[0xb0] = 0;
            GetHeart(*(u8**)(this_ + 4), hudDataTags0[j])[0xb0] = 0;
            GetHeart(*(u8**)(this_ + 4), hudDataTags1[j])[0xb0] = 0;
            GetHeart(*(u8**)(this_ + 4), hudNameTags[0][j])[0xb0] = 0;
        }
    }

    for (s32 j = 0; j < 4; j++) {
        u32 image = GetSharedArchiveResource(0x54494D47, lbl_804B145C[0]);
        ((TimerPicture*)GetHeart(*(u8**)(this_ + 0x18), hudSt02Tags[j]))->changeTexture(image, 0);
        ((TimerPicture*)GetHeart(*(u8**)(this_ + 0x18), hudSt01Tags[j]))->changeTexture(image, 0);
    }

    for (s32 j = 0; j < 4; j++) {
        if (gGameContext[0x82] & (u8)(1 << j)) {
            fn_80424148(this_, j, 1);
        }
    }
    fn_8044172C(*(void**)(this_ + 0xf0));
}
// Destructor of the main HUD: releases every screen and per-player pane it owns,
// then frees the HUD itself when called with a positive delete flag.
extern "C" void* MainHud_Destroy(void* this_, s16 how) {
    if (this_ != 0) {
        *(void**)this_ = lbl_804B146C;
        ReleaseSlot((void**)((u8*)this_ + 0x4c));
        ReleaseSlot((void**)((u8*)this_ + 0xf0));
        ReleaseSlot((void**)((u8*)this_ + 0x4));

        // Two objects per player: slots 2..5 and 11..14.
        void** playerSlot = (void**)this_;
        for (s32 player = 0; player < 4; player++) {
            ReleaseSlot(playerSlot + 2);
            ReleaseSlot(playerSlot + 11);
            playerSlot++;
        }

        ReleaseSlot((void**)((u8*)this_ + 0x18));

        // Ten panes per player, in rows of four slots starting at slot 20.
        void** paneSlot = (void**)this_;
        for (s32 player = 0; player < 4; player++) {
            ReleaseSlot(paneSlot + 20);
            ReleaseSlot(paneSlot + 24);
            ReleaseSlot(paneSlot + 28);
            ReleaseSlot(paneSlot + 32);
            ReleaseSlot(paneSlot + 36);
            ReleaseSlot(paneSlot + 40);
            ReleaseSlot(paneSlot + 44);
            ReleaseSlot(paneSlot + 48);
            ReleaseSlot(paneSlot + 52);
            ReleaseSlot(paneSlot + 56);
            paneSlot++;
        }

        if (how > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

extern u8 lbl_804B1428[];
extern "C" void* __nw__FUl(u32 size);
extern "C" void __ct__9J2DScreenFv(void* this_);
extern "C" void __ct__13J2DOrthoGraphFffffff(void* this_, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f);
extern "C" void fn_80441778(void);
extern void* lbl_804AF86C[];
extern "C" void PaneState_Init(void*, void*);
extern "C" void setPriority__9J2DScreenFPCcUlP10JKRArchive(void*, const char*, u32, void*);
static inline u8* hudCtorScreen() {
    u8* screen = (u8*)__nw__FUl(0x118);
    if (screen) __ct__9J2DScreenFv(screen);
    return screen;
}
static inline u8* hudCtorFind(u8* screen, const u64* tag) { return GetHeart(screen, *tag); }
static inline void hudCtorChild(u8* owner, u32 offset, u8** screen, const u64* tag) {
    u8* child = (u8*)__nw__FUl(0x2c);
    if (child) *(void**)child = lbl_804AF86C;
    *(u8**)(owner + offset) = child;
    u8* pane = hudCtorFind(*screen, tag);
    PaneState_Init(*(void**)(owner + offset), pane);
}
static inline JUtility::TColor hudCtorColor(u8* pane, u32 slot) {
    JUtility::TColor color;
    ((void (*)(JUtility::TColor*, u8*))(*(void***)pane)[slot])(&color, pane);
    return color;
}
static inline void hudCtorAppend(u8* pane, u32 texture, f32 blend) {
    ((bool (*)(u8*, u32, f32))(*(void***)pane)[39])(pane, texture, blend);
}
extern "C" u32 fn_804030C4(u32, u32);
extern "C" void* fn_80426DEC(u8* this_) {
    u8* p = this_;
    *(void**)p = hudVtable;
    *(s32*)(p + 0x210) = -1;
    *(s32*)(p + 0x214) = -1;
    p[0x25d] = 0;
    p[0x25c] = 0;
    p[0x25e] = 0;
    p[0x25f] = 0;
    p[0x260] = 0;
    p[0x261] = 0;
    gHud[0x10e] |= 1;

    *(J2DOrthoGraph**)(p + 0x4c) = new J2DOrthoGraph(0.0f, 0.0f, HudVideoWidth(sManager__8JUTVideo),
                                                     HudVideoHeight(sManager__8JUTVideo), -10000.0f, 10000.0f);
    u8* animator = (u8*)__nw__FUl(0x10);
    if (animator) {
        ((void (*)(void*))fn_80441778)(animator);
    }
    *(u8**)(p + 0xf0) = animator;

    *(u8**)(p + 4) = hudCtorScreen();
    setPriority__9J2DScreenFPCcUlP10JKRArchive(*(void**)(p + 4), "main_bat.blo", 0x1100000, *(void**)(gGameSharedState + SHARED_STATE_OFFSET(0x4c)));
    u8* screens = p;
    for (s32 i = 0; i < 4; i++, screens += 4) {
        *(J2DScreen**)(screens + 8) = new J2DScreen();
        setPriority__9J2DScreenFPCcUlP10JKRArchive(*(void**)(screens + 8), "main_hubuki.blo", 0x1100000, *(void**)(gGameSharedState + SHARED_STATE_OFFSET(0x4c)));
        *(J2DScreen**)(screens + 0x2c) = new J2DScreen();
        setPriority__9J2DScreenFPCcUlP10JKRArchive(*(void**)(screens + 0x2c), "main_diving.blo", 0x1100000, *(void**)(gGameSharedState + SHARED_STATE_OFFSET(0x20)));
    }
    *(u8**)(p + 0x18) = hudCtorScreen();
    setPriority__9J2DScreenFPCcUlP10JKRArchive(*(void**)(p + 0x18), "main_bat_ranking.blo", 0x1100000, *(void**)(gGameSharedState + SHARED_STATE_OFFSET(0x4c)));

    GetHeart(*(u8**)(p + 4), 0x5070316c693031ULL)[0xb0] = 0;
    GetHeart(*(u8**)(p + 4), 0x5070326c693031ULL)[0xb0] = 0;
    GetHeart(*(u8**)(p + 4), 0x5070336c693031ULL)[0xb0] = 0;
    GetHeart(*(u8**)(p + 4), 0x5070346c693031ULL)[0xb0] = 0;
    u8* pane = GetHeart(*(u8**)(p + 4), hudMeterTags[0][0]);
    *(f32*)(p + 0xf4) = *(f32*)(pane + 0x28) - *(f32*)(pane + 0x20);
    ((JUtility::TColor*)(p + 0x214))->setRGBA(((HeartPane*)GetHeart(*(u8**)(p + 4), hudTimerTagsA[0][0]))->getBlack());
    ((JUtility::TColor*)(p + 0x210))->setRGBA(((HeartPane*)GetHeart(*(u8**)(p + 4), hudTimerTagsA[0][0]))->getWhite());

    for (s32 i = 0; i < 4; i++) {
        u8* owner = p + i * 4;
        hudCtorChild(owner, 0x50, (u8**)(p + 0x18), &hudSt02Tags[i]);
        hudCtorChild(owner, 0x60, (u8**)(p + 0x18), &hudRa02Tags[i]);
        hudCtorChild(owner, 0x70, (u8**)(p + 4), &hudRa01Tags[i]);
        hudCtorChild(owner, 0x80, (u8**)(p + 4), &hudDataTags2[i]);
        hudCtorChild(owner, 0x90, (u8**)(p + 4), &hudDataTags3[i]);
        hudCtorChild(owner, 0xa0, (u8**)(p + 4), &hudMarkTags[i]);
        hudCtorChild(owner, 0xb0, (u8**)(p + 4), &hudIibTags[i]);
        hudCtorChild(owner, 0xc0, (u8**)(p + 4), &hudDataTags0[i]);
        hudCtorChild(owner, 0xd0, (u8**)(p + 4), &hudDataTags1[i]);
        hudCtorChild(owner, 0xe0, (u8**)(p + 4), &hudNameTags[0][i]);
    }

    p[0x218] = GetHeart(*(u8**)(p + 4), hudMeterTags[0][0])[0xb2];
    for (s32 i = 0; i < 3; i++) {
        p[0x219 + i] = GetHeart(*(u8**)(p + 4), hudBadgeTags[0][i])[0xb2];
    }
    p[0x21c] = GetHeart(*(u8**)(p + 4), hudHeartTagsA[0][0])[0xb2];
    p[0x21d] = GetHeart(*(u8**)(p + 4), hudHeartTagsB[0][0])[0xb2];
    p[0x21e] = GetHeart(*(u8**)(p + 4), hudHeartTagsC[0][0])[0xb2];
    p[0x21f] = GetHeart(*(u8**)(p + 4), hudHeartTagsD[0][0])[0xb2];
    for (s32 i = 0; i < 3; i++) {
        (p + i)[0x220] = GetHeart(*(u8**)(p + 4), hudItemTagsA[0][i])[0xb2];
        (p + i)[0x223] = GetHeart(*(u8**)(p + 4), hudItemTags[0][i])[0xb2];
    }
    p[0x226] = GetHeart(*(u8**)(p + 4), hudDigitTags0[0][0])[0xb2];
    p[0x227] = GetHeart(*(u8**)(p + 4), hudDigitTags1[0][0])[0xb2];
    p[0x228] = GetHeart(*(u8**)(p + 4), hudPairTags[0][0])[0xb2];
    p[0x229] = GetHeart(*(u8**)(p + 4), hudPairTags[0][1])[0xb2];
    p[0x22a] = GetHeart(*(u8**)(p + 4), hudTimerTagsA[0][0])[0xb2];
    p[0x22b] = GetHeart(*(u8**)(p + 4), hudTimerTagsB[0][0])[0xb2];
    for (s32 i = 0; i < 6; i++) {
        p[0x22c + i] = GetHeart(*(u8**)(p + 4), hudIconTags[0][i])[0xb2];
    }
    p[0x232] = GetHeart(*(u8**)(p + 0x18), hudRa02Tags[0])[0xb2];
    p[0x233] = GetHeart(*(u8**)(p + 4), hudRa01Tags[0])[0xb2];
    p[0x234] = GetHeart(*(u8**)(p + 0x18), hudStTags[0][0])[0xb2];
    p[0x235] = GetHeart(*(u8**)(p + 0x18), hudStTags[0][1])[0xb2];
    p[0x236] = GetHeart(*(u8**)(p + 4), hudMarkTags[0])[0xb2];
    p[0x237] = GetHeart(*(u8**)(p + 4), hudNoiTags[0])[0xb2];
    p[0x238] = GetHeart(*(u8**)(p + 4), hudNameTags[0][0])[0xb2];
    p[0x239] = GetHeart(*(u8**)(p + 4), hudNm03Tags[0])[0xb2];
    p[0x23a] = GetHeart(*(u8**)(p + 4), hudNm02Tags[0])[0xb2];
    p[0x23b] = GetHeart(*(u8**)(p + 4), hudNm01Tags[0])[0xb2];
    for (s32 i = 0; i < 6; i++) {
        p[0x247 + i] = GetHeart(*(u8**)(p + 0x2c), hudTimeTags[i])[0xb2];
    }

    for (s32 i = 0; i < 4; i++) {
        for (s32 j = 0; j < 8; j++) {
            for (s32 k = 0; k < 3; k++) {
                u32 texture = GetSharedArchiveResource('TIMG', (u32)hudHeartTextures[k]);
                ((HeartPane*)GetHeart(*(u8**)(p + 4), hudHeartTagsA[i][j]))->append(texture, 1.0f);
                ((HeartPane*)GetHeart(*(u8**)(p + 4), hudHeartTagsB[i][j]))->append(texture, 1.0f);
            }
        }
    }
    for (s32 i = 0; i < 4; i++) {
        for (s32 j = 1; j < 4; j++) {
            u32 texture = GetSharedArchiveResource('TIMG', (u32)hudRankTextures[j]);
            ((HeartPane*)GetHeart(*(u8**)(p + 0x18), hudSt02Tags[i]))->append(texture, 1.0f);
            ((HeartPane*)GetHeart(*(u8**)(p + 0x18), hudSt01Tags[i]))->append(texture, 1.0f);
        }
    }
    screens = p;
    for (s32 i = 0; i < 4; i++, screens += 4) {
        for (s32 j = 0; j < 8; j++) {
            for (s32 k = 0; k < 3; k++) {
                u32 texture = GetSharedArchiveResource('TIMG', (u32)hudHeartTextures[k]);
                ((HeartPane*)GetHeart(*(u8**)(screens + 8), hudLifeTagsA[j]))->append(texture, 1.0f);
                ((HeartPane*)GetHeart(*(u8**)(screens + 8), hudLifeTagsB[j]))->append(texture, 1.0f);
            }
        }
    }
    return p;
}


#include "JSystem/JAudio/JASFakeMatchFSA.h"
