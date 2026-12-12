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
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void setPort();
    void setOrtho(const JGeometry::TBox2<f32>&, f32, f32);
    void setOrtho(f32 l, f32 t, f32 w, f32 h, f32 n, f32 f) {
        JGeometry::TBox2<f32> ortho(l, t, l + w, t + h);
        setOrtho(ortho, n, f);
    }
};

class J2DGrafContext;
class J2DScreen {
public:
    void draw(f32, f32, const J2DGrafContext*);
};

extern "C" void fn_8013B490(void*);
extern u8* lbl_8053AB10;
extern const f32 lbl_80543A40;
extern const f32 lbl_80543A44;
extern const f32 lbl_80543A48;
extern const f32 lbl_80543A4C;

extern u8* lbl_8053AAF8;

extern u8 lbl_80529DEC[];
static inline s32* HudCounts() { return (s32*)lbl_80529DEC; }
extern "C" u32 fn_80237774(s32 i);
extern "C" u8 fn_8022F514(s32 i);
extern "C" s32 fn_8022F3DC(s32 i);
extern "C" u32 fn_80236100(s32 i);
extern "C" void __dl__FPv(void* this_);
extern void* lbl_804B146C[];

// Sub-object whose virtual slots 9 and 15 are called by fn_80421A34.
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
// Which of the ten HUD spots each player's window may move to.
struct HudSpotState {
    u8 pad0[0x198];
    s32 timers[4];
    u8 pad1a8[0x48];
    u16 blocked[4];
    u8 pad1f8[0x55];
    u8 spot[4];
    u8 lastSpot[4];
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
extern u8 lbl_8050EC80[];
extern u32 lbl_804B145C[];
extern "C" u32 fn_802375B0(s32 i);
extern "C" void fn_80421A34(u8* this_, s32 i, u8 flag);
extern "C" void fn_80424148(u8* this_, s32 i, u8 flag);
extern "C" void fn_8044172C(void* p);
extern u8* lbl_8053AED0;
extern u8* lbl_8053AD30;
extern "C" u8 fn_80230188(s32 i);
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
extern "C" s32 fn_8022EA0C(s32 i);
extern "C" u8 fn_8023BE0C(void);
extern "C" u32 fn_8030AAF4(s32 i);
extern "C" s32 fn_80309D24(u8* a, u32 b, s32 c);
extern "C" u32 fn_802373EC(s32 i);
extern "C" s32 fn_8023725C(s32 i);
extern "C" u8 fn_8022C8EC(s32 i);
extern "C" s32 fn_8023DE58(s32 i);
extern "C" void* fn_8023E724(s32 i);
extern "C" u8 fn_8043DF24(u8* obj, f32 x, f32 y, f32 px, f32 py, f32 r);
extern "C" void fn_8030C5F0(void* a, void* b, s32 c, s32 d, f32* out);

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
// TODO: only the layout is right so far. hudMarkTags has its real values; every table initialised
// with a lone 1 is a PLACEHOLDER whose contents still have to be copied from the original.
extern const u8 hudTagsHead[0x228] = {1};         // 0x000 PLACEHOLDER (texture names, meter tags)
extern const u64 hudHeartTagsA[4][8] = {{1}};     // 0x228 PLACEHOLDER
extern const u64 hudHeartTagsB[4][8] = {{1}};     // 0x328 PLACEHOLDER
extern const u64 hudHeartTagsC[4][8] = {{1}};     // 0x428 PLACEHOLDER
extern const u64 hudHeartTagsD[4][8] = {{1}};     // 0x528 PLACEHOLDER
extern const u8 hudTagsMid[0x60] = {1};           // 0x628 PLACEHOLDER
extern const u64 hudItemTags[4][3] = {{1}};       // 0x688 PLACEHOLDER
extern const u64 hudDigitTags0[4][12] = {{1}};    // 0x6e8 PLACEHOLDER
extern const u64 hudDigitTags1[4][12] = {{1}};    // 0x868 PLACEHOLDER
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
extern const u64 hudLifeTags[2][16] = {           // 0xc68: Pp1lf01...16, Pp1lfk01...16
    { 0x005070316c663031ULL, 0x005070316c663032ULL, 0x005070316c663033ULL, 0x005070316c663034ULL,
      0x005070316c663035ULL, 0x005070316c663036ULL, 0x005070316c663037ULL, 0x005070316c663038ULL,
      0x005070316c663039ULL, 0x005070316c663130ULL, 0x005070316c663131ULL, 0x005070316c663132ULL,
      0x005070316c663133ULL, 0x005070316c663134ULL, 0x005070316c663135ULL, 0x005070316c663136ULL },
    { 0x5070316c666b3031ULL, 0x5070316c666b3032ULL, 0x5070316c666b3033ULL, 0x5070316c666b3034ULL,
      0x5070316c666b3035ULL, 0x5070316c666b3036ULL, 0x5070316c666b3037ULL, 0x5070316c666b3038ULL,
      0x5070316c666b3039ULL, 0x5070316c666b3130ULL, 0x5070316c666b3131ULL, 0x5070316c666b3132ULL,
      0x5070316c666b3133ULL, 0x5070316c666b3134ULL, 0x5070316c666b3135ULL, 0x5070316c666b3136ULL },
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
extern const u64 hudNameTags[4][4] = {            // 0xec8
    { 0x005070316e6d3034ULL, 0x005070326e6d3034ULL, 0x005070336e6d3034ULL, 0x005070346e6d3034ULL }, // Pp1nm04...
    { 0x005070316e6d3033ULL, 0x005070326e6d3033ULL, 0x005070336e6d3033ULL, 0x005070346e6d3033ULL }, // Pp1nm03...
    { 0x005070316e6d3032ULL, 0x005070326e6d3032ULL, 0x005070336e6d3032ULL, 0x005070346e6d3032ULL }, // Pp1nm02...
    { 0x005070316e6d3031ULL, 0x005070326e6d3031ULL, 0x005070336e6d3031ULL, 0x005070346e6d3031ULL }, // Pp1nm01...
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
extern u32 lbl_804B1434[];
extern "C" s32 fn_802366CC(void);
extern "C" u32 fn_804030C4(u32 tag, u32 id);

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
extern "C" void fn_8042165C(HudSpotState* this_) {
    f32 pos[2];

    for (s32 i = 0; i < 4; i++) {
        this_->blocked[i] = 0;
    }
    for (s32 i = 0; i < 4; i++) {
        s32 mask = 1 << i;
        u32 active = lbl_8053AAF8[0x82] & (u8)mask;
        u32 on = (-active | active) >> 31;
        if (on && !fn_8022C8EC(i)) {
            for (s32 k = 0; k < 4; k++) {
                if (k != i) this_->blocked[k] |= (u16)mask;
            }
            if (fn_8023DE58(i) < 8) {
                fn_8030C5F0(*(void**)(lbl_8053AB10 + 0x24), fn_8023E724(i), 0, 0, pos);
                for (s32 j = 0; j < 10; j++) {
                    if (!fn_8043DF24(lbl_8053AED0, hudSpotX[j], hudSpotY[j], pos[0], pos[1], lbl_80543A40)) {
                        for (s32 k = 0; k < 4; k++) {
                            this_->blocked[k] |= (u16)(1 << j);
                        }
                    }
                }
            }
        }
        if (this_->spot[i] != 0xff) {
            for (s32 k = 0; k < 4; k++) {
                if (k != i) this_->blocked[k] |= (u16)(1 << this_->spot[i]);
            }
        }
    }

    for (s32 i = 0; i < 4; i++) {
        if ((lbl_8053AAF8[0x82] & (u8)(1 << i)) != 0 && !fn_8022C8EC(i) && fn_8023DE58(i) < 8) {
            for (s32 j = 0; j < 10; j++) {
                if ((this_->blocked[i] & (u16)(1 << hudSpotOrder[i][j])) == 0) {
                    if (this_->lastSpot[i] != hudSpotOrder[i][j] && this_->spot[i] == 0xff) {
                        this_->spot[i] = hudSpotOrder[i][j];
                        this_->timers[i] = 0;
                        for (s32 k = 0; k < 4; k++) {
                            this_->blocked[k] |= (u16)(1 << this_->spot[i]);
                        }
                    }
                    break;
                }
            }
            if (this_->spot[i] != 0xff) {
                this_->timers[i]++;
                if (this_->timers[i] >= 60) {
                    this_->lastSpot[i] = this_->spot[i];
                    this_->spot[i] = 0xff;
                }
            } else if (this_->timers[i] != 0) {
                this_->timers[i]++;
                if (this_->timers[i] >= 120) {
                    this_->timers[i] = 0;
                }
            }
        }
    }
}

#pragma opt_lifetimes off
extern "C" void fn_80421A34(u8* this_, s32 i, u8 flag) {
    u8* base = (u8*)lbl_8048E1B8;
    u8 bit = 1 << i;
    f32 old = ((f32*)(this_ + 0x118))[i];

    if (!(this_[0x25d] & bit)) {
        if (old > lbl_80543A40) {
            ((f32*)(this_ + 0x118))[i] = old - lbl_80543A44;
        } else {
            ((f32*)(this_ + 0x118))[i] = lbl_80543A40;
        }
        (*(u8**)(lbl_8053AB10 + 0x20))[0x217 + i] = 1;
    } else {
        s32* table = (s32*)lbl_80529DEC;
        if (table[0x36 + i] == 0) {
            if (old > lbl_80543A48) {
                ((f32*)(this_ + 0x118))[i] = old - lbl_80543A44;
                if (((f32*)(this_ + 0x118))[i] <= lbl_80543A48) {
                    ((f32*)(this_ + 0x118))[i] = lbl_80543A48;
                }
            } else if (old < lbl_80543A48) {
                ((f32*)(this_ + 0x118))[i] = old + lbl_80543A44;
                if (((f32*)(this_ + 0x118))[i] >= lbl_80543A48) {
                    ((f32*)(this_ + 0x118))[i] = lbl_80543A48;
                }
            }
        } else {
            if (old < lbl_80543A4C) {
                ((f32*)(this_ + 0x118))[i] = old + lbl_80543A44;
            } else {
                ((f32*)(this_ + 0x118))[i] = lbl_80543A4C;
            }
        }
    }

    if (((f32*)(this_ + 0x118))[i] != old || flag) {
        u64* a = (u64*)(base + 0xc68);
        u64* b = (u64*)(base + 0xce8);
        u64* c = (u64*)(base + 0xca8);
        u64* d = (u64*)(base + 0xd28);
        u8* p = this_ + i*4;
        s32 j;
        for (j = 0; j < 8; j++) {
            (*(SubObj**)(p + 0x8))->w13(*a)->w07((s32)((f32)this_[0x21c] * *(f32*)(p + 0x118)));
            (*(SubObj**)(p + 0x8))->w13(*b)->w07((s32)((f32)this_[0x21d] * *(f32*)(p + 0x118)));
            (*(SubObj**)(p + 0x8))->w13(*c)->w07((s32)((f32)this_[0x21e] * *(f32*)(p + 0x118)));
            (*(SubObj**)(p + 0x8))->w13(*d)->w07((s32)((f32)this_[0x21f] * *(f32*)(p + 0x118)));
            a++;
            b++;
            c++;
            d++;
        }
        d = (u64*)(base + 0xfa0);
        for (j = 0; j < 6; j++) {
            SubObj* pane=(*(SubObj**)(p+0x2c))->w13(*d);
            f32 alpha=this_[0x247+j];
            pane->w07((s32)(alpha**(f32*)(p+0x118)));
            d++;
        }
    }
}
#pragma opt_lifetimes reset
extern "C" void fn_80421D78(u8* this_, s32 idx) {
    u8* p2;
    u8* q;
    s32 n;
    u32 s;

    if ((fn_8022EA0C(idx), fn_802366CC()) > 0 &&
        (fn_8022EA0C(idx), fn_802366CC()) < 300) {
            fn_8022EA0C(idx);
            n = fn_802366CC() / 60 + 1;
            q = this_ + idx;
            if (n != q[0x25e]) {
                if (n > 99) {
                    n = 99;
                }
                if (n < 0) {
                    n = 0;
                }
                if (n < 10) {
                    s = fn_804030C4(0x54494d47, lbl_804B1434[n]);
                    u8* p = this_ + idx * 4;
                    ((TimerPicture*)((SubObj*)*(u8**)(p + 0x2c))->w13(lbl_8048F158[0]))->changeTexture(s, 0);
                    ((TimerPicture*)((SubObj*)*(u8**)(p + 0x2c))->w13(lbl_8048F158[1]))->changeTexture(s, 0);
                    if (((u8*)((SubObj*)*(u8**)(p + 0x2c))->w13(lbl_8048F158[2]))[0xb0] == 1) {
                        u8* pane = (u8*)((SubObj*)*(u8**)(p + 0x2c))->w13(lbl_8048F158[2]);
                        pane[0xb0] = 0;
                        pane = (u8*)GetPicture(p + 0x28, lbl_8048F158[3]);
                        pane[0xb0] = 0;
                    }
                } else {
                    void* image = (void*)fn_804030C4(0x54494d47, lbl_804B1434[n / 10]);
                    p2 = this_ + idx * 4;
                    ((TimerPicture*)((SubObj*)*(u8**)(p2 + 0x2c))->w13(lbl_8048F158[0]))->changeTexture((u32)image, 0);
                    ((TimerPicture*)((SubObj*)*(u8**)(p2 + 0x2c))->w13(lbl_8048F158[1]))->changeTexture((u32)image, 0);
                    s = fn_804030C4(0x54494d47, lbl_804B1434[n % 10]);
                    ((TimerPicture*)((SubObj*)*(u8**)(p2 + 0x2c))->w13(lbl_8048F158[2]))->changeTexture(s, 0);
                    ((TimerPicture*)((SubObj*)*(u8**)(p2 + 0x2c))->w13(lbl_8048F158[3]))->changeTexture(s, 0);
                    if (((u8*)((SubObj*)*(u8**)(p2 + 0x2c))->w13(lbl_8048F158[2]))[0xb0] == 0) {
                        u8* pane = (u8*)((SubObj*)*(u8**)(p2 + 0x2c))->w13(lbl_8048F158[2]);
                        const u64 key = lbl_8048F158[3];
                        pane[0xb0] = 1;
                        pane = (u8*)((SubObj*)*(u8**)(p2 + 0x2c))->w13(key);
                        pane[0xb0] = 1;
                    }
                }
                q[0x25e] = n;
            }
    } else {
        this_[idx + 0x25e] = 0;
    }
    s32 ticks;
    u8* timer;
    timer = this_ + idx * 2;
    ticks = *(s16*)(timer + 0x208);
    if (ticks > 0) {
        *(s16*)(timer + 0x208) = ticks - 1;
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
    const u64* marks;
    s32 count=0;
    s32 next=0;
    if (!(p[0x256]&1) && !(p[0x256]&2) && !(p[0x256]&4) && !(p[0x256]&8)) return;
    if (!p[0x25b]) {p[0x25b]=1;return;}
    s32 rank[4];
    s32 used[4];
    marks=lbl_8048EF20;
    for(s32 i=0;i<4;i++) {
        rank[i]=0;used[i]=0;
        if (lbl_8053AAF8[0x82] & (u8)(1<<i)) {
            if(lbl_8050EC80[*(s32*)(lbl_8050EC80+0x10)*0xc8+0x89]) GetHeart(*(u8**)(p+0x18),marks[i])[0xb0]=1;
            else GetHeart(*(u8**)(p+0x18),marks[i])[0xb0]=0;
            count++;
        }
    }
    do {
        s32 ties;
        s32 maximum;
        maximum=-5001;
        ties=0;
        for(s32 i=0;i<count;i++) {
            if(!used[i] && maximum<(s32)fn_80237774(i)) maximum=fn_80237774(i);
        }
        for(s32 i=0;i<count;i++) {
            if(!used[i] && maximum==(s32)fn_80237774(i)) {
                rank[i]=next;
                ties++;
                used[i]=1;
            }
        }
        next+=ties;
    }while(next<count);
    for(s32 i=0;i<count;i++) {
        switch(rank[i]) {
        case 0:
            ((HeartPane*)GetHeart(*(u8**)(p+0x18),lbl_8048EF40[i]))->setColor(JUtility::TColor(255,255,255,255));
            RankColors(GetHeart(*(u8**)(p+0x18),lbl_8048EF40[i]),JUtility::TColor(185,18,18,255),JUtility::TColor(216,58,22,255),JUtility::TColor(185,84,18,255),JUtility::TColor(255,157,16,255));
            SetHeart(GetHeart(*(u8**)(p+0x18),marks[i]),lbl_80543A4C,lbl_80543A40,lbl_80543A40,lbl_80543A40,lbl_80543A4C,lbl_80543A4C,lbl_80543A4C,lbl_80543A4C);
            SetHeart(GetHeart(*(u8**)(p+0x18),lbl_8048EF40[i]),lbl_80543A4C,lbl_80543A40,lbl_80543A40,lbl_80543A40,lbl_80543A4C,lbl_80543A4C,lbl_80543A4C,lbl_80543A4C);
            break;
        case 1:
            ((HeartPane*)GetHeart(*(u8**)(p+0x18),lbl_8048EF40[i]))->setColor(JUtility::TColor(255,255,255,255));
            RankColors(GetHeart(*(u8**)(p+0x18),lbl_8048EF40[i]),JUtility::TColor(242,72,9,255),JUtility::TColor(242,72,9,255),JUtility::TColor(242,171,36,255),JUtility::TColor(252,255,33,255));
            SetHeart(GetHeart(*(u8**)(p+0x18),marks[i]),lbl_80543A40,lbl_80543A4C,lbl_80543A40,lbl_80543A40,lbl_80543A4C,lbl_80543A4C,lbl_80543A4C,lbl_80543A4C);
            SetHeart(GetHeart(*(u8**)(p+0x18),lbl_8048EF40[i]),lbl_80543A40,lbl_80543A4C,lbl_80543A40,lbl_80543A40,lbl_80543A4C,lbl_80543A4C,lbl_80543A4C,lbl_80543A4C);
            break;
        case 2:
            ((HeartPane*)GetHeart(*(u8**)(p+0x18),lbl_8048EF40[i]))->setColor(JUtility::TColor(255,255,119,255));
            RankColors(GetHeart(*(u8**)(p+0x18),lbl_8048EF40[i]),JUtility::TColor(255,255,255,255),JUtility::TColor(255,255,255,255),JUtility::TColor(255,255,255,255),JUtility::TColor(255,255,255,255));
            SetHeart(GetHeart(*(u8**)(p+0x18),marks[i]),lbl_80543A40,lbl_80543A40,lbl_80543A4C,lbl_80543A40,lbl_80543A4C,lbl_80543A4C,lbl_80543A4C,lbl_80543A4C);
            SetHeart(GetHeart(*(u8**)(p+0x18),lbl_8048EF40[i]),lbl_80543A40,lbl_80543A40,lbl_80543A4C,lbl_80543A40,lbl_80543A4C,lbl_80543A4C,lbl_80543A4C,lbl_80543A4C);
            break;
        case 3:
            ((HeartPane*)GetHeart(*(u8**)(p+0x18),lbl_8048EF40[i]))->setColor(JUtility::TColor(216,255,161,255));
            RankColors(GetHeart(*(u8**)(p+0x18),lbl_8048EF40[i]),JUtility::TColor(255,255,255,255),JUtility::TColor(255,255,255,255),JUtility::TColor(255,255,255,255),JUtility::TColor(255,255,255,255));
            SetHeart(GetHeart(*(u8**)(p+0x18),marks[i]),lbl_80543A40,lbl_80543A40,lbl_80543A40,lbl_80543A4C,lbl_80543A4C,lbl_80543A4C,lbl_80543A4C,lbl_80543A4C);
            SetHeart(GetHeart(*(u8**)(p+0x18),lbl_8048EF40[i]),lbl_80543A40,lbl_80543A40,lbl_80543A40,lbl_80543A4C,lbl_80543A4C,lbl_80543A4C,lbl_80543A4C,lbl_80543A4C);
            break;
        }
    }
}

#pragma opt_lifetimes off
extern "C" void fn_80423248(u8* this_, u32 idx) {
    if (this_[0x257] & (u8)(1 << idx)) {
        int t;
        int sel = 0;
        int v = ((s32*)(lbl_80529DEC + 0xe8))[idx];
        int j;
        int digit;
        t = v;
        if (v > 9999) {
            t = 9999;
        }
        if (t < 0) {
            const u64* p = &hudTimerTagsA[idx][0];
            for (j = 0; j < 5; j++) {
                GetPicture(this_, *p)->setBlackWhite(JUtility::TColor(0, 0, 0, 0), JUtility::TColor(0xff, 0x55, 0x41, 0xff));
                p++;
            }
            if (t < -5000) {
                t = -5000;
            }
            t *= -1;
            u32 s = fn_804030C4(0x54494d47, (u32)hudMinusName);
            GetPicture(this_, hudTimerTagsA[idx][0])->changeTexture(s, 0);
            GetPicture(this_, hudTimerTagsB[idx][0])->changeTexture(s, 0);
            ((u8*)GetPicture(this_, hudTimerTagsA[idx][4]))[0xb0] = 1;
            ((u8*)GetPicture(this_, hudTimerTagsB[idx][4]))[0xb0] = 1;
            sel = 1;
        } else {
            const u64* p = &hudTimerTagsA[idx][0];
            for (j = 0; j < 5; j++) {
                GetPicture(this_, *p)->setBlackWhite(*(JUtility::TColor*)(this_ + 0x214), *(JUtility::TColor*)(this_ + 0x210));
                p++;
            }
            ((u8*)GetPicture(this_, hudTimerTagsA[idx][4]))[0xb0] = 0;
            ((u8*)GetPicture(this_, hudTimerTagsB[idx][4]))[0xb0] = 0;
        }
        digit = t / 1000;
        t %= 1000;
        SetTimerDigitAt(this_, hudTimerTagsA[idx], hudTimerTagsB[idx], sel, fn_804030C4(0x54494d47, lbl_804B1434[digit]));
        digit = t / 100;
        t %= 100;
        SetTimerDigitAt(this_, hudTimerTagsA[idx], hudTimerTagsB[idx], sel + 1, fn_804030C4(0x54494d47, lbl_804B1434[digit]));
        digit = t / 10;
        t %= 10;
        SetTimerDigitAt(this_, hudTimerTagsA[idx], hudTimerTagsB[idx], sel + 2, fn_804030C4(0x54494d47, lbl_804B1434[digit]));
        SetTimerDigitAt(this_, hudTimerTagsA[idx], hudTimerTagsB[idx], sel + 3, fn_804030C4(0x54494d47, lbl_804B1434[t]));
    }
}
#pragma opt_lifetimes reset
#pragma opt_lifetimes off
extern "C" void fn_80423804(u8* this_, u32 idx) {
    s32 n;
    s32 j;
    s32 k;
    if (this_[0x256] & (u8)(1 << idx)) {
        n = fn_80237810(idx);
        s32 cnt = ((s32*)(lbl_80529DEC + 0xd8))[idx];
        k = cnt;
        if (n > 0x20) {
            n = 0x20;
        }
        if (n < 0) {
            n = 0;
        }
        if (n < k) {
            k = n;
        }
        if (k < 0) {
            k = 0;
        }

        for (j = 0; j < 8; j++) {
            if (k >= 4) {
                SetHeart(FindHudPane(this_, &hudHeartTagsA[idx][j]), 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f);
                SetHeart(FindHudPane(this_, &hudHeartTagsB[idx][j]), 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f);
                FindHudPane(this_, &hudHeartTagsC[idx][j])[0xb0] = 0;
                FindHudPane(this_, &hudHeartTagsD[idx][j])[0xb0] = 0;
                k -= 4;
                n -= 4;
            } else {
                if (k == 0) {
                    SetHeart(FindHudPane(this_, &hudHeartTagsA[idx][j]), 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f);
                    SetHeart(FindHudPane(this_, &hudHeartTagsB[idx][j]), 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f);
                    if (n > 0) {
                        FindHudPane(this_, &hudHeartTagsC[idx][j])[0xb0] = 1;
                        FindHudPane(this_, &hudHeartTagsD[idx][j])[0xb0] = 1;
                        n -= 4;
                    } else {
                        FindHudPane(this_, &hudHeartTagsC[idx][j])[0xb0] = 0;
                        FindHudPane(this_, &hudHeartTagsD[idx][j])[0xb0] = 0;
                    }
                } else if (k == 1) {
                    SetHeart(FindHudPane(this_, &hudHeartTagsA[idx][j]), 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f);
                    SetHeart(FindHudPane(this_, &hudHeartTagsB[idx][j]), 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f);
                    FindHudPane(this_, &hudHeartTagsC[idx][j])[0xb0] = 0;
                    FindHudPane(this_, &hudHeartTagsD[idx][j])[0xb0] = 0;
                    n -= 4;
                } else if (k == 2) {
                    SetHeart(FindHudPane(this_, &hudHeartTagsA[idx][j]), 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f);
                    SetHeart(FindHudPane(this_, &hudHeartTagsB[idx][j]), 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f);
                    FindHudPane(this_, &hudHeartTagsC[idx][j])[0xb0] = 0;
                    FindHudPane(this_, &hudHeartTagsD[idx][j])[0xb0] = 0;
                    n -= 4;
                } else if (k == 3) {
                    SetHeart(FindHudPane(this_, &hudHeartTagsA[idx][j]), 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f);
                    SetHeart(FindHudPane(this_, &hudHeartTagsB[idx][j]), 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f);
                    FindHudPane(this_, &hudHeartTagsC[idx][j])[0xb0] = 0;
                    FindHudPane(this_, &hudHeartTagsD[idx][j])[0xb0] = 0;
                    n -= 4;
                }
                k = 0;
            }
        }
    }
}
#pragma opt_propagation reset
#pragma opt_lifetimes reset
extern "C" void fn_80423DF0(u8* this_, s32 i) {
    u8* pane;
    u8 flag;
    s32 idx = -1;
    flag = ((HudBitFlag*)(this_ + 0x259))->check(1 << i);
    if (!flag && !fn_80230188(i)) {
        fn_8022EA0C(i);
        flag = fn_8023BE0C();
        if (flag && !(lbl_8053AED0[0x255] & (u8)(1 << i))) {
            ((HudBitFlag*)(this_ + 0x259))->set(1 << i);
            pane = ((HeartPane*)*(u8**)(this_ + 4))->search(hudMarkTags[i]);
            pane[0xb0] = 1;
        }
    } else if ((u32)fn_80309D24(lbl_8053AD30, fn_8030AAF4(i), 0x100) == 0 || (lbl_8053AED0[0x255] & (u8)(1 << i)) || fn_80230188(i)) {
        ((HudBitFlag*)(this_ + 0x259))->clear(1 << i);
        pane = ((HeartPane*)*(u8**)(this_ + 4))->search(hudMarkTags[i]);
        pane[0xb0] = 0;
    }

    switch (fn_802373EC(i)) {
    case 1:
        idx = 5;
        break;
    case 2:
        idx = 0xb;
        break;
    case 3:
        idx = 2;
        break;
    case 4:
        idx = 3;
        break;
    case 5:
        idx = 6;
        break;
    case 6:
        idx = 7;
        break;
    case 7:
        idx = 4;
        break;
    case 8:
        idx = 8;
        break;
    case 9:
        idx = 0xa;
        break;
    case 10:
        idx = 1;
        break;
    case 11:
    case 12:
    case 13:
        idx = 0;
        break;
    }

    if (idx != ((s32*)(this_ + 0x148))[i] || (lbl_8053AED0[0x255] & (u8)(1 << i))) {
        ((s32*)(this_ + 0x148))[i] = idx;
        for (s32 j = 0; j < 12; j++) {
            if (j == idx) {
                pane = ((HeartPane*)*(u8**)(this_ + 4))->search(hudDigitTags0[i][j]);
                pane[0xb0] = 1;
                pane = ((HeartPane*)*(u8**)(this_ + 4))->search(hudDigitTags1[i][j]);
                pane[0xb0] = 1;
            } else {
                pane = ((HeartPane*)*(u8**)(this_ + 4))->search(hudDigitTags0[i][j]);
                pane[0xb0] = 0;
                pane = ((HeartPane*)*(u8**)(this_ + 4))->search(hudDigitTags1[i][j]);
                pane[0xb0] = 0;
            }
        }
        if (fn_8023725C(i) == 2) {
            for (s32 j = 0; j < 3; j++) {
                pane = ((HeartPane*)*(u8**)(this_ + 4))->search(hudItemTags[i][j]);
                pane[0xb0] = 1;
            }
        } else {
            for (s32 j = 0; j < 3; j++) {
                pane = ((HeartPane*)*(u8**)(this_ + 4))->search(hudItemTags[i][j]);
                pane[0xb0] = 0;
            }
        }
    }
}
extern "C" f32 fn_8043D57C(void* = 0);
extern "C" f32 fn_8043D514(void* = 0);
extern "C" void fn_80402E08(void* = 0, f32 = 0.0f, f32 = 0.0f);
extern const f32 lbl_80543A6C;
extern "C" void fn_8037EB4C(void);
#pragma push
#pragma dont_inline off
extern "C" void fn_80424148(u8* this_, s32 i, u8 flag) {
    u8* p=this_+i*4;
    const u8* table=lbl_8048E1B8;
const HudAlphaTags* tags=(const HudAlphaTags*)table;
    f32 a=*(f32*)(p+0x108);
    f32 b=*(f32*)(p+0x128);
    f32 c=*(f32*)(p+0x138);
    if(i>=2) {
fn_80402E08(*(void**)(p+0x50),lbl_80543A40,fn_8043D57C(lbl_8053AED0));
fn_80402E08(*(void**)(p+0x60),lbl_80543A40,fn_8043D57C(lbl_8053AED0));
fn_80402E08(*(void**)(p+0x70),lbl_80543A40,fn_8043D57C(lbl_8053AED0));
fn_80402E08(*(void**)(p+0x80),lbl_80543A40,fn_8043D57C(lbl_8053AED0));
fn_80402E08(*(void**)(p+0x90),*(f32*)(p+0xf8),fn_8043D57C(lbl_8053AED0));
fn_80402E08(*(void**)(p+0xa0),*(f32*)(p+0xf8),fn_8043D57C(lbl_8053AED0));
fn_80402E08(*(void**)(p+0xb0),*(f32*)(p+0xf8),fn_8043D57C(lbl_8053AED0));
fn_80402E08(*(void**)(p+0xc0),*(f32*)(p+0xf8),fn_8043D57C(lbl_8053AED0));
fn_80402E08(*(void**)(p+0xd0),*(f32*)(p+0xf8),fn_8043D57C(lbl_8053AED0));
fn_80402E08(*(void**)(p+0xe0),*(f32*)(p+0xf8),fn_8043D57C(lbl_8053AED0));
} else {
fn_80402E08(*(void**)(p+0x50),lbl_80543A40,fn_8043D514(lbl_8053AED0));
fn_80402E08(*(void**)(p+0x60),lbl_80543A40,fn_8043D514(lbl_8053AED0));
fn_80402E08(*(void**)(p+0x70),lbl_80543A40,fn_8043D514(lbl_8053AED0));
fn_80402E08(*(void**)(p+0x80),lbl_80543A40,fn_8043D514(lbl_8053AED0));
fn_80402E08(*(void**)(p+0x90),*(f32*)(p+0xf8),fn_8043D514(lbl_8053AED0));
fn_80402E08(*(void**)(p+0xa0),*(f32*)(p+0xf8),fn_8043D514(lbl_8053AED0));
fn_80402E08(*(void**)(p+0xb0),*(f32*)(p+0xf8),fn_8043D514(lbl_8053AED0));
fn_80402E08(*(void**)(p+0xc0),*(f32*)(p+0xf8),fn_8043D514(lbl_8053AED0));
fn_80402E08(*(void**)(p+0xd0),*(f32*)(p+0xf8),fn_8043D514(lbl_8053AED0));
fn_80402E08(*(void**)(p+0xe0),*(f32*)(p+0xf8),fn_8043D514(lbl_8053AED0));
    }
    fn_8042165C((HudSpotState*)this_);
    fn_8037EB4C();
    if((lbl_8053AED0[0xdc]>>4)&1)lbl_8053AED0[0xdc]&=~(u8)(1<<i);
    if(!(((u32)(-(s32)(this_[0x25d] & (u8)(1<<i))|(this_[0x25d] & (u8)(1<<i)))>>31)) || (lbl_8053AED0[0xdc]&(u8)(1<<i)) || (*(u8**)(lbl_8053AB10+0x30))[0x284] || lbl_8053AAF8[0x85]) {
if(*(f32*)(p+0x108)>lbl_80543A44)*(f32*)(p+0x108)-=lbl_80543A44;else *(f32*)(p+0x108)=lbl_80543A40;
if(*(f32*)(p+0x128)>lbl_80543A44)*(f32*)(p+0x128)-=lbl_80543A44;else *(f32*)(p+0x128)=lbl_80543A40;
if(*(f32*)(p+0x138)>lbl_80543A44)*(f32*)(p+0x138)-=lbl_80543A44;else *(f32*)(p+0x138)=lbl_80543A40;
(*(u8**)(lbl_8053AB10+0x20))[0x217+i]=1;
    } else if(*(s32*)(lbl_80529DEC+0xd8+i*4)==0) {
if(*(f32*)(p+0x108)>lbl_80543A48) {
*(f32*)(p+0x108)-=lbl_80543A44;
if(*(f32*)(p+0x108)<=lbl_80543A48)*(f32*)(p+0x108)=lbl_80543A48;
}else if(*(f32*)(p+0x108)<lbl_80543A48) {
*(f32*)(p+0x108)+=lbl_80543A44;
if(*(f32*)(p+0x108)>=lbl_80543A48)*(f32*)(p+0x108)=lbl_80543A48;
}
if((*(u8**)(lbl_8053AB10+0x20))[0x148+i]) {
if(*(f32*)(p+0x128)<lbl_80543A6C)*(f32*)(p+0x128)+=lbl_80543A44;else *(f32*)(p+0x128)=lbl_80543A4C;
if(*(f32*)(p+0x138)>lbl_80543A48) {
*(f32*)(p+0x138)-=lbl_80543A44;
if(*(f32*)(p+0x138)<=lbl_80543A48)*(f32*)(p+0x138)=lbl_80543A48;
}else if(*(f32*)(p+0x138)<lbl_80543A48) {
*(f32*)(p+0x138)+=lbl_80543A44;
if(*(f32*)(p+0x138)>=lbl_80543A48)*(f32*)(p+0x138)=lbl_80543A48;
}
}else {
if(*(f32*)(p+0x128)>lbl_80543A44)*(f32*)(p+0x128)-=lbl_80543A44;else *(f32*)(p+0x128)=lbl_80543A40;
if(*(f32*)(p+0x138)>lbl_80543A44)*(f32*)(p+0x138)-=lbl_80543A44;else *(f32*)(p+0x138)=lbl_80543A40;
}
    } else {
if(*(f32*)(p+0x108)<lbl_80543A6C)*(f32*)(p+0x108)+=lbl_80543A44;else *(f32*)(p+0x108)=lbl_80543A4C;
if(*(f32*)(p+0x128)<lbl_80543A6C)*(f32*)(p+0x128)+=lbl_80543A44;else *(f32*)(p+0x128)=lbl_80543A4C;
if(*(f32*)(p+0x138)<lbl_80543A6C)*(f32*)(p+0x138)+=lbl_80543A44;else *(f32*)(p+0x138)=lbl_80543A4C;
}
    s32 alphaOffset=i*4+0x108;
    if(a==*(f32*)(p+0x108) && b==*(f32*)(p+0x128) && c==*(f32*)(p+0x138) && !flag)return;
{
const u64* k0=tags->meter[i];
for(s32 j=0;j<4;j++){
((SubObj*)((HeartPane*)*(void**)(this_+4))->search(*(k0)))->w07((s32)((f32)(u32)this_[0x218]**(f32*)(this_+alphaOffset)));
k0++;
}
}
{
const u64* k0=tags->badge[i];
for(s32 j=0;j<3;j++){
((SubObj*)((HeartPane*)*(void**)(this_+4))->search(*(k0)))->w07((s32)((f32)(u32)this_[0x219+j]**(f32*)(this_+alphaOffset)));
k0++;
}
}
{
const u64* k0=tags->heart0[i];
const u64* k1=tags->heart1[i];
const u64* k2=tags->heart2[i];
const u64* k3=tags->heart3[i];
for(s32 j=0;j<8;j++){
((SubObj*)((HeartPane*)*(void**)(this_+4))->search(*(k0)))->w07((s32)((f32)(u32)this_[0x21c]**(f32*)(this_+alphaOffset)));
((SubObj*)((HeartPane*)*(void**)(this_+4))->search(*(k1)))->w07((s32)((f32)(u32)this_[0x21d]**(f32*)(this_+alphaOffset)));
((SubObj*)((HeartPane*)*(void**)(this_+4))->search(*(k2)))->w07((s32)((f32)(u32)this_[0x21e]**(f32*)(this_+alphaOffset)));
((SubObj*)((HeartPane*)*(void**)(this_+4))->search(*(k3)))->w07((s32)((f32)(u32)this_[0x21f]**(f32*)(this_+alphaOffset)));
k0++;
k1++;
k2++;
k3++;
}
}
{
const u64* k0=tags->item0[i];
const u64* k1=tags->item1[i];
for(s32 j=0;j<3;j++){
((SubObj*)((HeartPane*)*(void**)(this_+4))->search(*(k0)))->w07((s32)((f32)(u32)this_[0x220+j]**(f32*)(this_+alphaOffset)));
((SubObj*)((HeartPane*)*(void**)(this_+4))->search(*(k1)))->w07((s32)((f32)(u32)this_[0x223+j]**(f32*)(this_+alphaOffset)));
k0++;
k1++;
}
}
{
const u64* k0=tags->digit0[i];
const u64* k1=tags->digit1[i];
for(s32 j=0;j<12;j++){
((SubObj*)((HeartPane*)*(void**)(this_+4))->search(*(k0)))->w07((s32)((f32)(u32)this_[0x226]**(f32*)(this_+alphaOffset)));
((SubObj*)((HeartPane*)*(void**)(this_+4))->search(*(k1)))->w07((s32)((f32)(u32)this_[0x227]**(f32*)(this_+alphaOffset)));
k0++;
k1++;
}
}
((SubObj*)((HeartPane*)*(void**)(this_+4))->search(*(tags->pair[i])))->w07((s32)((f32)(u32)this_[0x228]**(f32*)(this_+alphaOffset)));
((SubObj*)((HeartPane*)*(void**)(this_+4))->search(*(tags->pair[i]+1)))->w07((s32)((f32)(u32)this_[0x229]**(f32*)(this_+alphaOffset)));
{
const u64* k0=tags->timer0[i];
const u64* k1=tags->timer1[i];
for(s32 j=0;j<5;j++){
((SubObj*)((HeartPane*)*(void**)(this_+4))->search(*(k0)))->w07((s32)((f32)(u32)this_[0x22a]**(f32*)(this_+alphaOffset)));
((SubObj*)((HeartPane*)*(void**)(this_+4))->search(*(k1)))->w07((s32)((f32)(u32)this_[0x22b]**(f32*)(this_+alphaOffset)));
k0++;
k1++;
}
}
{
const u64* k0=tags->icon[i];
for(s32 j=0;j<6;j++){
((SubObj*)((HeartPane*)*(void**)(this_+4))->search(*(k0)))->w07((s32)((f32)(u32)this_[0x22c+j]**(f32*)(this_+alphaOffset)));
k0++;
}
}
((SubObj*)GetKeyed(*(u8**)(this_+24), *(tags->side[i])))->w07((s32)((f32)(u32)this_[0x232]*((f32*)(this_+0x138))[i]));
((SubObj*)((HeartPane*)*(void**)(this_+4))->search(*(tags->status[i])))->w07((s32)((f32)(u32)this_[0x233]*((f32*)(this_+0x128))[i]));
((SubObj*)GetKeyed(*(u8**)(this_+24), *(tags->extra[i])))->w07((s32)((f32)(u32)this_[0x234]**(f32*)(this_+alphaOffset)));
((SubObj*)GetKeyed(*(u8**)(this_+24), *(tags->extra[i]+1)))->w07((s32)((f32)(u32)this_[0x235]**(f32*)(this_+alphaOffset)));
((SubObj*)((HeartPane*)*(void**)(this_+4))->search(*(tags->a[i])))->w07((s32)((f32)(u32)this_[0x236]**(f32*)(this_+alphaOffset)));
((SubObj*)((HeartPane*)*(void**)(this_+4))->search(*(tags->b[i])))->w07((s32)((f32)(u32)this_[0x237]**(f32*)(this_+alphaOffset)));
((SubObj*)((HeartPane*)*(void**)(this_+4))->search(*(tags->c[i])))->w07((s32)((f32)(u32)this_[0x238]**(f32*)(this_+alphaOffset)));
((SubObj*)((HeartPane*)*(void**)(this_+4))->search(*(tags->d[i])))->w07((s32)((f32)(u32)this_[0x239]**(f32*)(this_+alphaOffset)));
((SubObj*)((HeartPane*)*(void**)(this_+4))->search(*(tags->e[i])))->w07((s32)((f32)(u32)this_[0x23a]**(f32*)(this_+alphaOffset)));
((SubObj*)((HeartPane*)*(void**)(this_+4))->search(*(tags->f[i])))->w07((s32)((f32)(u32)this_[0x23b]**(f32*)(this_+alphaOffset)));
}
#pragma pop

extern "C" void fn_80425128(u8* this_) {
    s32 j;
    s32 bit;
    s32 flag;
    s32 i;

    for (i = 0; i < 4; i++) {
        bit = 1 << i;
        flag = (lbl_8053AAF8[0x82] & (u8)bit) != 0;
        if (flag != 0) {
            ((u32*)lbl_80529DEC)[0x36 + i] = fn_80237774(i);
            for (j = 0; j < 4; j++) {
                if (j != i && fn_8022F514(j) && fn_8022F3DC(j) == i) {
                    ((u32*)lbl_80529DEC)[0x36 + j] = ((u32*)lbl_80529DEC)[0x36 + i];
                }
            }
            this_[0x256] |= (u8)bit;
            *(u32*)(this_ + 0x168 + i * 4) = 0;
            ((u32*)lbl_80529DEC)[0x3a + i] = fn_80236100(i);
            this_[0x257] |= (u8)bit;
            *(u32*)(this_ + 0x178 + i * 4) = 0;
        }
    }
}

extern "C" s32 fn_80236228(s32 i);
extern "C" void fn_80230FD0(s32 i, s32 msg);
extern "C" void fn_8023619C(s32 i, s32 v);
extern "C" void fn_802362C4(s32 i, s32 v);
extern "C" void fn_80425234(u8* this_, s32 i, s32 val, u8 flag) {
    s32 k;
    s32 sum;
    u32* table;

    if (fn_8022F514(i)) {
        k = fn_8022F3DC(i);
    } else {
        k = i;
    }
    if (flag) {
        sum = val + (s32)fn_80236100(k);
        if (sum > 9999) {
            val = 9999 - fn_80236228(k);
        } else if (sum < -5000) {
            val = -5000 - fn_80236228(k);
        }
    } else {
        sum = val + fn_80236228(k);
        if (sum > 9999) {
            val = 9999 - fn_80236228(k);
        } else if (sum < 0) {
            if (fn_80236228(k) <= 0) {
                val = 0;
            } else {
                val = -fn_80236228(k);
            }
        }
    }
    if (val >= 1000 || val <= -1000) {
        s32 a = __abs(val);
        ((s16*)(this_ + 0x1f8))[i] = a / 100;
        ((s16*)(this_ + 0x200))[i] = 0;
    } else {
        fn_80230FD0(i, 0x20034);
    }
    if (flag) {
        fn_8023619C(k, val);
    } else {
        fn_802362C4(k, val);
    }
    table = (u32*)lbl_80529DEC;
    table[0x3a + k] = fn_80236100(k);
    ((u32*)(this_ + 0x178))[k] = 0;
    this_[0x257] |= (u8)(1 << k);
}

// Copies player i's counter to every player linked to i.
static inline void SyncLinkedCount(s32 i) {
    u8* table = lbl_80529DEC;
    for (int j = 0; j < 4; j++) {
        if (j != i && fn_8022F514(j) && fn_8022F3DC(j) == i) {
            *(s32*)(table + j * 4 + 0xd8) = *(s32*)(table + i * 4 + 0xd8);
        }
    }
}

extern "C" void fn_80230EB8(s32 i, s32 a);
extern u8 lbl_8050DB0C[];

// Displayed count of player i.
static inline s32 ShownCount1(s32 i) { return ((s32*)(lbl_80529DEC + 0xd8))[i]; }

// Steps player i's displayed count toward the real one by 2 every other frame.
static inline void StepCount2(u8* this_, s32 i) {
    s32 shown;
    s32 over;
    s32* count = &((s32*)(lbl_80529DEC + 0xe8))[i];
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

// The counters the HUD currently shows (lbl_80529DEC).
struct HudShownCounts {
    u8 pad0[0xd8];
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
    if (HudBitSet(lbl_8053AAF8[0x82], mask) == FALSE) {
        this_[0x25d] &= ~mask;
    } else if (HudBitSet(lbl_8053AED0[0xdd], mask) != FALSE && !(this_[0x25c] & mask)) {
        this_[0x25c] |= mask;
        this_[0x25d] |= mask;
    } else if (lbl_8053AED0[0xdc] & 0x10) {
        this_[0x25d] &= ~mask;
    } else if (*(s32*)(lbl_8053AAF8 + 0x4c) == 0xb) {
        this_[0x25d] &= ~mask;
    }
}

// Where each player's window is on the screen (*(lbl_8053AB10 + 0x20)).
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
extern "C" void fn_80441490(void* p);
extern const f32 lbl_80543A68;
extern const f32 lbl_80543A70;
extern const f32 lbl_80543A74;
extern const f32 lbl_80543A78;
extern const f32 lbl_80543A7C;
extern const f32 lbl_80543A80;
extern const f32 lbl_80543A84;

extern "C" void fn_804253E0(u8* this_, s32 i) {
    s16* t;
    s32 j1, j2;
    u8 *table1, *table2;
    if (ShownCount1(i) < (s32)fn_80237774(i)) {
        ((s32*)(this_ + 0x168))[i] = ((s32*)(this_ + 0x168))[i] + 1;
        if (((s32*)(this_ + 0x168))[i] >= 10) {
            ((s32*)(lbl_80529DEC + 0xd8))[i] = ((s32*)(lbl_80529DEC + 0xd8))[i] + 1;
            table1 = lbl_80529DEC;
            for (j1 = 0; j1 < 4; j1++) {
                if (j1 != i && fn_8022F514(j1) && fn_8022F3DC(j1) == i) {
                    *(s32*)(table1 + j1 * 4 + 0xd8) = *(s32*)(table1 + i * 4 + 0xd8);
                }
            }
            this_[0x256] |= (u8)(1 << i);
            ((s32*)(this_ + 0x168))[i] = 0;
            fn_80230EB8(i, 9);
            ((s16*)(this_ + 0x1e8))[i] = *(s16*)(lbl_8050DB0C + 0x74) * *(s16*)(lbl_8050DB0C + 0x76) + 0x1e;
            ((s32*)(this_ + 0x1b8))[i] = ((s32*)(this_ + 0x1a8))[i];
            ((s32*)(this_ + 0x1a8))[i] = ((s32*)(lbl_80529DEC + 0xd8))[i];
            ((s32*)(this_ + 0x1c8))[i] = fn_80237810(i);
        }
    } else if (ShownCount1(i) > (s32)fn_80237774(i)) {
        s32 bit = 1 << i;
        lbl_80529DEC[0x24a] |= (u8)bit;
        ((s32*)(this_ + 0x168))[i] = ((s32*)(this_ + 0x168))[i] + 1;
        if (((s32*)(this_ + 0x168))[i] >= 10) {
            ((s32*)(lbl_80529DEC + 0xd8))[i] = ((s32*)(lbl_80529DEC + 0xd8))[i] - 1;
            table2 = lbl_80529DEC;
            for (j2 = 0; j2 < 4; j2++) {
                if (j2 != i && fn_8022F514(j2) && fn_8022F3DC(j2) == i) {
                    *(s32*)(table2 + j2 * 4 + 0xd8) = *(s32*)(table2 + i * 4 + 0xd8);
                }
            }
            this_[0x256] |= (u8)bit;
            ((s32*)(this_ + 0x168))[i] = 0;
        }
        ((s16*)(this_ + 0x1e8))[i] = *(s16*)(lbl_8050DB0C + 0x74) * *(s16*)(lbl_8050DB0C + 0x76) + 0x1e;
        ((s32*)(this_ + 0x1b8))[i] = ((s32*)(this_ + 0x1a8))[i];
        ((s32*)(this_ + 0x1a8))[i] = ((s32*)(lbl_80529DEC + 0xd8))[i];
        ((s32*)(this_ + 0x1c8))[i] = fn_80237810(i);
    } else {
        ((s32*)(this_ + 0x168))[i] = 0;
    }

    StepCount2(this_, i);

    t = (s16*)(this_ + i * 2);
    if (t[0x1f8 / 2] > 0) {
        if (t[0x200 / 2] == 0) {
            t[0x1f8 / 2]--;
            fn_80230FD0(i, 0x20034);
            if (t[0x1f8 / 2] != 0) {
                t[0x200 / 2] = 12;
            }
        } else {
            t[0x200 / 2]--;
        }
    }
}

// One player's counters, crowns and timer bars.
static inline void HudUpdatePlayer(void* obj, s32 i) {
    u8* this_ = (u8*)obj;
    u8 mask = 1 << i;
#define base lbl_8048E1B8
    HudUpdateActive(this_, mask);
    if (lbl_8053AAF8[0x82] & mask) {
        fn_804253E0(this_, i);
        if ((lbl_8053AAF8[0x83] >> (i * 2) & 3U) == 1) {
            if (fn_8023DE58(i) >= 8) {
                if (!(this_[0x258] & mask)) {
                    this_[0x258] |= (u8)(1 << i);
                    GetHeart(*(u8**)(this_ + 0x18), ((u64*)(base + 0xda8))[i])[0xb0] = 1;
                    GetHeart(*(u8**)(this_ + 4), ((u64*)(base + 0xdc8))[i])[0xb0] = 1;
                    GetHeart(*(u8**)(this_ + 4), ((u64*)(base + 0xde8))[i])[0xb0] = 0;
                }
            } else if (this_[0x258] & mask) {
                this_[0x258] &= ~mask;
                GetHeart(*(u8**)(this_ + 0x18), ((u64*)(base + 0xda8))[i])[0xb0] = 0;
                GetHeart(*(u8**)(this_ + 4), ((u64*)(base + 0xdc8))[i])[0xb0] = 0;
                GetHeart(*(u8**)(this_ + 4), ((u64*)(base + 0xde8))[i])[0xb0] = 1;
            }
        }
        fn_80423DF0(this_, i);
        if ((lbl_8053AAF8[0x83] >> (i * 2) & 3U) == 2) {
            if (!(this_[0x25a] & mask)) {
                if (fn_8023BD70(i)) {
                    this_[0x25a] |= (u8)(1 << i);
                    GetHeart(*(u8**)(this_ + 4), ((u64*)(base + 0xec8))[i])[0xb0] = 1;
                }
            } else if ((u32)fn_80309D24(lbl_8053AD30, fn_8030AAF4(i), 0x100) == 0 || (this_[0x255] & mask)) {
                this_[0x25a] &= ~mask;
                GetHeart(*(u8**)(this_ + 4), ((u64*)(base + 0xec8))[i])[0xb0] = 0;
            }
        }
        if (this_[0x255] & mask) {
            s32 v = ((HudShownCounts*)lbl_80529DEC)->count108[i];
            if (v > 0x180) {
                v = 0x180;
            }
            if (v < 0) {
                v = 0;
            }
            for (int j = 0; j < 4; j++) {
                if (v >= 0x60) {
                    u8* pane = GetHeart(*(u8**)(this_ + 4), ((u64(*)[4])(base + 0x148))[i][j]);
                    ((HudResizePane*)GetHeart(*(u8**)(this_ + 4), ((u64(*)[4])(base + 0x148))[i][j]))
                        ->resize(*(f32*)(this_ + 0xf4), *(f32*)(pane + 0x2c) - *(f32*)(pane + 0x24));
                    v -= 0x60;
                } else {
                    u8* pane = GetHeart(*(u8**)(this_ + 4), ((u64(*)[4])(base + 0x148))[i][j]);
                    ((HudResizePane*)GetHeart(*(u8**)(this_ + 4), ((u64(*)[4])(base + 0x148))[i][j]))
                        ->resize(*(f32*)(this_ + 0xf4) * ((f32)v / lbl_80543A68), *(f32*)(pane + 0x2c) - *(f32*)(pane + 0x24));
                    v = 0;
                }
            }
        }
        fn_80423248(this_, i);
        fn_80423804(this_, i);
    }
}

// Keeps a player's window rectangle up to date and slides its frame in or out.
static inline void HudUpdateWindow(HudAlphas* hud, s32 k) {
    u8* this_ = (u8*)hud;
    fn_80424148(this_, k, 0);
    if ((*(HudWindows**)(lbl_8053AB10 + 0x20))->shown[k] != 0) {
        s32 y;
        s32 x;
        x = (s32)((J2DPane*)GetHeart(*(u8**)(this_ + 4), ((u64*)(lbl_8048E1B8 + 0xdc8))[k]))->getBounds()->i.x;
        y = (s32)((J2DPane*)GetHeart(*(u8**)(this_ + 4), ((u64*)(lbl_8048E1B8 + 0xdc8))[k]))->getBounds()->i.y;
        u8* p = GetHeart(*(u8**)(this_ + 4), ((u64*)(lbl_8048E1B8 + 0xdc8))[k]);
        f32 w = *(f32*)(p + 0x28) - *(f32*)(p + 0x20);
        p = GetHeart(*(u8**)(this_ + 4), ((u64*)(lbl_8048E1B8 + 0xdc8))[k]);
        f32 h = *(f32*)(p + 0x2c) - *(f32*)(p + 0x24);
        HudWindows* windows = *(HudWindows**)(lbl_8053AB10 + 0x20);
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

extern "C" void fn_804257E4(void* obj) {
    u8* this_ = (u8*)obj;
    u8* base = (u8*)lbl_8048E1B8;
    u8 mask;
    s32 sh;
    u64* tv1;
    u64* on1;
    u64* off1;
    u64* on2;
    register s32* counts;
    u64* bars;
    s32 bit;
    u64* pos = (u64*)(base + 0xdc8);

    counts = (s32*)lbl_80529DEC;
    on1 = pos;
    tv1 = (u64*)(base + 0xda8);
    off1 = (u64*)(base + 0xde8);
    on2 = (u64*)(base + 0xec8);
    bars = (u64*)(base + 0x148);
    {
    s32 i = 0;
    sh = 0;
    for (; i < 4; ) {
        bit = 1 << i;
        mask = bit;
        if (HudBitSet(lbl_8053AAF8[0x82], mask) == FALSE) {
            this_[0x25d] &= ~mask;
        } else if (HudBitSet(lbl_8053AED0[0xdd], mask) != FALSE && !(this_[0x25c] & mask)) {
            this_[0x25c] |= mask;
            this_[0x25d] |= mask;
        } else if (lbl_8053AED0[0xdc] & 0x10) {
            this_[0x25d] &= ~mask;
        } else if (*(s32*)(lbl_8053AAF8 + 0x4c) == 0xb) {
            this_[0x25d] &= ~mask;
        }
        if (lbl_8053AAF8[0x82] & mask) {
            fn_804253E0(this_, i);
            if ((lbl_8053AAF8[0x83] >> sh & 3U) == 1) {
                if (fn_8023DE58(i) >= 8) {
                    if (!(this_[0x258] & mask)) {
                        this_[0x258] |= (u8)bit;
                        GetHeart(*(u8**)(this_ + 0x18), *tv1)[0xb0] = 1;
                        GetHeart(*(u8**)(this_ + 4), *on1)[0xb0] = 1;
                        GetHeart(*(u8**)(this_ + 4), *off1)[0xb0] = 0;
                    }
                } else if (this_[0x258] & mask) {
                    this_[0x258] &= ~mask;
                    GetHeart(*(u8**)(this_ + 0x18), *tv1)[0xb0] = 0;
                    GetHeart(*(u8**)(this_ + 4), *on1)[0xb0] = 0;
                    GetHeart(*(u8**)(this_ + 4), *off1)[0xb0] = 1;
                }
            }
            fn_80423DF0(this_, i);
            if ((lbl_8053AAF8[0x83] >> sh & 3U) == 2) {
                if (!(this_[0x25a] & mask)) {
                    if (fn_8023BD70(i)) {
                        this_[0x25a] |= (u8)bit;
                        GetHeart(*(u8**)(this_ + 4), *on2)[0xb0] = 1;
                    }
                } else if ((u32)fn_80309D24(lbl_8053AD30, fn_8030AAF4(i), 0x100) == 0 || (this_[0x255] & mask)) {
                    this_[0x25a] &= ~mask;
                    GetHeart(*(u8**)(this_ + 4), *on2)[0xb0] = 0;
                }
            }
            if (this_[0x255] & mask) {
                u64* key;
                s32 j;
                s32 v = counts[0x42];
                if (v > 0x180) {
                    v = 0x180;
                }
                if (v < 0) {
                    v = 0;
                }
                for (j = 0, key = bars; j < 4; j++) {
                    if (v >= 0x60) {
                        u8* pane = GetHeart(*(u8**)(this_ + 4), *key);
                        ((HudResizePane*)GetHeart(*(u8**)(this_ + 4), *key))
                            ->resize(*(f32*)(this_ + 0xf4), *(f32*)(pane + 0x2c) - *(f32*)(pane + 0x24));
                        v -= 0x60;
                    } else {
                        u8* pane = GetHeart(*(u8**)(this_ + 4), *key);
                        ((HudResizePane*)GetHeart(*(u8**)(this_ + 4), *key))
                            ->resize(*(f32*)(this_ + 0xf4) * ((f32)v / lbl_80543A68), *(f32*)(pane + 0x2c) - *(f32*)(pane + 0x24));
                        v = 0;
                    }
                    key++;
                }
            }
            fn_80423248(this_, i);
            fn_80423804(this_, i);
        }
        i++;
        sh += 2;
        tv1++;
        on1++;
        off1++;
        on2++;
        counts++;
        bars += 4;
    }

    }
    fn_80422824(this_);
    {
        s32 x;
        s32 y;
        s32 off;
        u8* fp;
        s32 k;
        for (k = 0, fp = this_, off = 0; k < 4; ) {
            fn_80424148(this_, k, 0);
            if ((*(u8**)(lbl_8053AB10 + 0x20))[k + 0x148] != 0) {
                x = (s32)((J2DPane*)GetHeart(*(u8**)(this_ + 4), *pos))->getBounds()->i.x;
                y = (s32)((J2DPane*)GetHeart(*(u8**)(this_ + 4), *pos))->getBounds()->i.y;
                u8* p = GetHeart(*(u8**)(this_ + 4), *pos);
                f32 w = *(f32*)(p + 0x28) - *(f32*)(p + 0x20);
                p = GetHeart(*(u8**)(this_ + 4), *pos);
                f32 h = *(f32*)(p + 0x2c) - *(f32*)(p + 0x24);
                u8* dst = *(u8**)(lbl_8053AB10 + 0x20) + off;
                *(s32*)(dst + 0x1d0) = x;
                *(s32*)(dst + 0x1d4) = y;
                *(s32*)(dst + 0x1d8) = (s32)w;
                *(s32*)(dst + 0x1dc) = (s32)h;
                if (k == 0 || k == 2) {
                    if (*(f32*)(fp + 0xf8) < lbl_80543A70) {
                        *(f32*)(fp + 0xf8) = *(f32*)(fp + 0xf8) + lbl_80543A74;
                    } else {
                        *(f32*)(fp + 0xf8) = lbl_80543A78;
                    }
                } else {
                    if (*(f32*)(fp + 0xf8) > lbl_80543A7C) {
                        *(f32*)(fp + 0xf8) = *(f32*)(fp + 0xf8) - lbl_80543A74;
                    } else {
                        *(f32*)(fp + 0xf8) = lbl_80543A80;
                    }
                }
            } else {
                if (k == 0 || k == 2) {
                    if (*(f32*)(fp + 0xf8) < lbl_80543A74) {
                        *(f32*)(fp + 0xf8) = lbl_80543A40;
                    } else {
                        *(f32*)(fp + 0xf8) = *(f32*)(fp + 0xf8) - lbl_80543A74;
                    }
                } else {
                    if (*(f32*)(fp + 0xf8) > lbl_80543A84) {
                        *(f32*)(fp + 0xf8) = lbl_80543A40;
                    } else {
                        *(f32*)(fp + 0xf8) = *(f32*)(fp + 0xf8) + lbl_80543A74;
                    }
                }
            }
            k++;
            pos++;
            off += 0x10;
            fp += 4;
        }
    }

    for (s32 n = 0; n < 4; n++) {
        if (lbl_8053AAF8[0x82] & (u8)(1 << n)) {
            fn_8042215C(this_, n);
            fn_80421D78(this_, n);
        }
    }
    for (s32 m = 0; m < 4; m++) {
        if (lbl_8053AAF8[0x82] & (u8)(1 << m)) {
            fn_80421A34(this_, m, 0);
        }
    }
    fn_80441490(*(void**)(this_ + 0xf0));
    this_[0x255] = 0;
    this_[0x256] = 0;
    this_[0x257] = 0;
}

extern "C" void fn_80425F24(u8* this_) {
    fn_8013B490(lbl_8053AB10);
    (*(J2DScreen**)(this_ + 0x18))->draw(lbl_80543A40, lbl_80543A40, *(J2DGrafContext**)(lbl_8053AB10 + 0x10));
}

extern u8* sManager__8JUTVideo;
extern const f32 lbl_80543A58;
extern const f32 lbl_80543A88;
extern const f32 lbl_80543A8C;
extern "C" void fn_8044148C(void*);
// True in the two game states where the per-player timers stay hidden.
static inline bool HudHideTimer() {
    if (*(s32*)(lbl_8053AAF8 + 0x4c) == 0xb) return true;
    return lbl_8053AAF8[0x88] == 2;
}
#pragma fp_contract on
#pragma opt_propagation reset
#pragma opt_common_subs off
extern "C" void fn_80425F6C(u8* self) {
    f32 ay;
    f32 ax;
    f32 by;
    f32 bx;
    f32 pos[3];
    f32 right;
    f32 bottom;
    f32 width;
    f32 height;
    f32 scale = *(f32*)(*(u8**)(lbl_8053AB10 + 0x24) + 0x858);
    f32 factor = *(f32*)(lbl_8050DB0C + 0x40);
    u8* video = *(u8**)(sManager__8JUTVideo + 4);
    width = factor * ((f32)(s32)*(u16*)(video + 4) / scale);
    height = factor * ((f32)(s32)*(u16*)(video + 6) / scale);
    right = lbl_80543A40 + width;
    bottom = lbl_80543A40 + height;
    for (s32 i = 0; i < 4; i++) {
        if (lbl_8053AAF8[0x82] & (u8)(1 << i)) {
            u8* timers = self + 2 * i;
            u8* screens = self + 4 * i;
            if (fn_8023DE58(fn_8022EA0C(i)) < 8) {
                if (*(s16*)(timers + 0x1e8) > 0 && (lbl_8050EC80 + 0xc8 * *(s32*)(lbl_8050EC80 + 0x10))[0x89] != 0) {
                    fn_8030C5F0(*(void**)(lbl_8053AB10 + 0x24), fn_8023E724(fn_8022EA0C(i)), 0, 0, pos);
                    video = *(u8**)(sManager__8JUTVideo + 4);
                    s32 fbWidth = *(u16*)(video + 4);
                    s32 efbHeight = *(u16*)(video + 6);
                    J2DOrthoGraph* graph = *(J2DOrthoGraph**)(self + 0x4c);
                    f32 offset = (f32)(s32)*(s16*)(lbl_8050DB0C + 0x4e);
                    f32 x = width * (pos[0] / (f32)fbWidth);
                    ax = x - (f32)fbWidth * lbl_80543A58;
                    f32 y = height * (pos[1] / (f32)efbHeight);
                    ay = offset + (y - (f32)efbHeight * lbl_80543A58);
                    JGeometry::TBox2<f32> box(lbl_80543A40, lbl_80543A40, right, bottom);
                    graph->setOrtho(box, lbl_80543A88, lbl_80543A8C);
                    (*(J2DOrthoGraph**)(self + 0x4c))->setPort();
                    (*(J2DScreen**)(screens + 8))->draw(ax, ay, *(J2DGrafContext**)(self + 0x4c));
                    *(s16*)(timers + 0x208) = 0;
                } else if (!HudHideTimer()) {
                    if (((s32(*)(s32))fn_802366CC)(fn_8022EA0C(i)) > 0) {
                        if (((s32(*)(s32))fn_802366CC)(fn_8022EA0C(i)) < 300) {
                            fn_8030C5F0(*(void**)(lbl_8053AB10 + 0x24), fn_8023E724(fn_8022EA0C(i)), 0, 0, pos);
                            video = *(u8**)(sManager__8JUTVideo + 4);
                            s32 fbWidth = *(u16*)(video + 4);
                            s32 efbHeight = *(u16*)(video + 6);
                            J2DOrthoGraph* graph = *(J2DOrthoGraph**)(self + 0x4c);
                            f32 offset = (f32)(s32)*(s16*)(lbl_8050DB0C + 0x4e);
                            f32 x = width * (pos[0] / (f32)fbWidth);
                            bx = x - (f32)fbWidth * lbl_80543A58;
                            f32 y = height * (pos[1] / (f32)efbHeight);
                            by = offset + (y - (f32)efbHeight * lbl_80543A58);
                            JGeometry::TBox2<f32> box(lbl_80543A40, lbl_80543A40, right, bottom);
                            graph->setOrtho(box, lbl_80543A88, lbl_80543A8C);
                            (*(J2DOrthoGraph**)(self + 0x4c))->setPort();
                            (*(J2DScreen**)(screens + 0x2c))->draw(bx, by, *(J2DGrafContext**)(self + 0x4c));
                        }
                    }
                }
            }
        }
    }
    fn_8013B490(lbl_8053AB10);
    (*(J2DScreen**)(self + 4))->draw(lbl_80543A40, lbl_80543A40, *(J2DGrafContext**)(lbl_8053AB10 + 0x10));
    fn_8044148C(*(void**)(self + 0xf0));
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
static inline BOOL HudTestBit(const u8* flags, u8 mask) { return (*flags & mask) ? TRUE : FALSE; }
static inline BOOL HudBitOn(u8 flags, u8 mask) { return (flags & mask) ? TRUE : FALSE; }

// Takes a player's counters from the game.
static inline void HudLoadCounts(HudShownCounts* shown, s32 i) {
    shown->countD8[i] = fn_80237774(i);
    shown->countE8[i] = fn_80236100(i);
    shown->count108[i] = fn_802375B0(i);
}

// Marks whether a player's window is in use.
static inline void HudUpdateActive(HudPlayers* hud, u8 mask) {
    if (!HudBitOn(lbl_8053AAF8[0x82], mask)) {
        hud->active &= ~mask;
    } else if (HudBitOn(lbl_8053AED0[0xdd], mask) && !(hud->seen & mask)) {
        hud->seen |= mask;
        hud->active |= mask;
    } else if (lbl_8053AED0[0xdc] & 0x10) {
        hud->active &= ~mask;
    } else if (*(s32*)(lbl_8053AAF8 + 0x4c) == 0xb) {
        hud->active &= ~mask;
    }
}

// Shows the panes of the players in the game and hides the others'.
static inline void HudResetPanes(u8* this_) {
    for (s32 j = 0; j < 4; j++) {
        if (lbl_8053AAF8[0x82] & (u8)(1 << j)) {
            GetHeart(*(u8**)(this_ + 0x18), hudSt02Tags[j])[0xb0] = 0;
            GetHeart(*(u8**)(this_ + 0x18), hudRa02Tags[j])[0xb0] = 0;
            GetHeart(*(u8**)(this_ + 4), hudRa01Tags[j])[0xb0] = 0;
            GetHeart(*(u8**)(this_ + 4), hudDataTags2[j])[0xb0] = 1;
            GetHeart(*(u8**)(this_ + 4), hudMarkTags[j])[0xb0] = 0;
            GetHeart(*(u8**)(this_ + 4), hudIibTags[j])[0xb0] = 1;
            if (lbl_8050EC80[*(s32*)(lbl_8050EC80 + 0x10) * 0xc8 + 0x89]) {
                GetHeart(*(u8**)(this_ + 4), hudDataTags0[j])[0xb0] = 1;
            } else {
                GetHeart(*(u8**)(this_ + 4), hudDataTags0[j])[0xb0] = 0;
            }
            if (((lbl_8053AAF8[0x83] >> (j * 2)) & 3U) == 2) {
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
}

// Gives every player's state panes their first picture.
static inline void HudResetPictures(u8* this_) {
    for (s32 j = 0; j < 4; j++) {
        u32 image = fn_804030C4(0x54494D47, lbl_804B145C[0]);
        ((TimerPicture*)GetHeart(*(u8**)(this_ + 0x18), hudSt02Tags[j]))->changeTexture(image, 0);
        ((TimerPicture*)GetHeart(*(u8**)(this_ + 0x18), hudSt01Tags[j]))->changeTexture(image, 0);
    }
}

#pragma opt_propagation on
extern "C" void fn_804263A8(u8* this_) {
    HudPlayers* hud = (HudPlayers*)this_;
    s32 i;

    for (i = 0; i < 4; i++) {
        HudUpdateActive(hud, 1 << i);
        HudCounts()[0x36 + i] = fn_80237774(i);
        HudCounts()[0x3a + i] = fn_80236100(i);
        HudCounts()[0x42 + i] = fn_802375B0(i);
        hud->unk158[i] = 0x180;
        hud->timer168[i] = 0;
        hud->timer178[i] = 0;
        hud->timer188[i] = 0;
        hud->slide[i] = lbl_80543A40;
        hud->alpha108[i] = lbl_80543A40;
        hud->alpha118[i] = lbl_80543A40;
        hud->alpha128[i] = lbl_80543A40;
        hud->alpha138[i] = lbl_80543A40;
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
        if (lbl_8053AAF8[0x82] & (u8)(1 << i)) {
            fn_80421A34(this_, i, 1);
        }
    }

    hud->dirty[0] = 0xf;
    hud->dirty[1] = 0xf;
    hud->dirty[2] = 0xf;
    hud->flags[0] = 0;
    hud->flags[1] = 0;
    hud->flags[2] = 0;
    hud->flags[3] = 0;
    hud->last148[0] = -2;
    hud->last148[1] = -2;
    hud->last148[2] = -2;
    hud->last148[3] = -2;

    for (s32 j = 0; j < 4; j++) {
        if (lbl_8053AAF8[0x82] & (u8)(1 << j)) {
            GetHeart(*(u8**)(this_ + 0x18), hudSt02Tags[j])[0xb0] = 0;
            GetHeart(*(u8**)(this_ + 0x18), hudRa02Tags[j])[0xb0] = 0;
            GetHeart(*(u8**)(this_ + 4), hudRa01Tags[j])[0xb0] = 0;
            GetHeart(*(u8**)(this_ + 4), hudDataTags2[j])[0xb0] = 1;
            GetHeart(*(u8**)(this_ + 4), hudMarkTags[j])[0xb0] = 0;
            GetHeart(*(u8**)(this_ + 4), hudIibTags[j])[0xb0] = 1;
            if (lbl_8050EC80[*(s32*)(lbl_8050EC80 + 0x10) * 0xc8 + 0x89]) {
                GetHeart(*(u8**)(this_ + 4), hudDataTags0[j])[0xb0] = 1;
            } else {
                GetHeart(*(u8**)(this_ + 4), hudDataTags0[j])[0xb0] = 0;
            }
            if (((lbl_8053AAF8[0x83] >> (j * 2)) & 3U) == 2) {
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
        u32 image = fn_804030C4(0x54494D47, lbl_804B145C[0]);
        ((TimerPicture*)GetHeart(*(u8**)(this_ + 0x18), hudSt02Tags[j]))->changeTexture(image, 0);
        ((TimerPicture*)GetHeart(*(u8**)(this_ + 0x18), hudSt01Tags[j]))->changeTexture(image, 0);
    }

    for (s32 j = 0; j < 4; j++) {
        if (lbl_8053AAF8[0x82] & (u8)(1 << j)) {
            fn_80424148(this_, j, 1);
        }
    }
    fn_8044172C(*(void**)(this_ + 0xf0));
}
extern "C" void* fn_80426AD4(void* this_, s16 how) {
    if (this_ != 0) {
        *(void**)this_ = lbl_804B146C;
        ReleaseSlot((void**)((u8*)this_ + 0x4c));
        ReleaseSlot((void**)((u8*)this_ + 0xf0));
        ReleaseSlot((void**)((u8*)this_ + 0x4));

        void** slot = (void**)this_;
        for (s32 i = 0; i < 4; i++) {
            ReleaseSlot(slot + 2);
            ReleaseSlot(slot + 11);
            slot++;
        }

        ReleaseSlot((void**)((u8*)this_ + 0x18));

        void** base = (void**)this_;
        for (s32 i = 0; i < 4; i++) {
            ReleaseSlot(base + 20);
            ReleaseSlot(base + 24);
            ReleaseSlot(base + 28);
            ReleaseSlot(base + 32);
            ReleaseSlot(base + 36);
            ReleaseSlot(base + 40);
            ReleaseSlot(base + 44);
            ReleaseSlot(base + 48);
            ReleaseSlot(base + 52);
            ReleaseSlot(base + 56);
            base++;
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
extern "C" void fn_80402F04(void*, void*);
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
    fn_80402F04(*(void**)(owner + offset), pane);
}
static inline JUtility::TColor hudCtorColor(u8* pane, u32 slot) {
    JUtility::TColor color;
    ((void (*)(JUtility::TColor*, u8*))(*(void***)pane)[slot])(&color, pane);
    return color;
}
static inline void hudCtorAppend(u8* pane, u32 texture, f32 blend) {
    ((bool (*)(u8*, u32, f32))(*(void***)pane)[39])(pane, texture, blend);
}
#pragma opt_common_subs off
extern "C" void* fn_80426DEC(u8* this_) {
const u8* data=lbl_804B1428;
const u8* base=lbl_8048E1B8;
u8* p=this_;
*(void**)p=(void*)(data+0x44);
*(s32*)(p+0x210)=-1;*(s32*)(p+0x214)=-1;
p[0x25d]=0;p[0x25c]=0;p[0x25e]=0;p[0x25f]=0;p[0x260]=0;p[0x261]=0;
lbl_8053AED0[0x10e]|=1;
u8* graph=(u8*)__nw__FUl(0xd4);
if(graph) {
u8* video=*(u8**)(sManager__8JUTVideo+4);
s32 height=*(u16*)(video+6);
s32 width=*(u16*)(video+4);
__ct__13J2DOrthoGraphFffffff(graph,0.0f,0.0f,(f32)width,(f32)height,-10000.0f,10000.0f);
}
*(u8**)(p+0x4c)=graph;
u8* animator=(u8*)__nw__FUl(0x10);if(animator)((void(*)(void*))fn_80441778)(animator);
*(u8**)(p+0xf0)=animator;
*(u8**)(p+4)=hudCtorScreen();
setPriority__9J2DScreenFPCcUlP10JKRArchive(*(void**)(p+4),(const char*)base+0x106c,0x1100000,*(void**)(lbl_80529DEC+0x4c));
u8* screens=p;
for(s32 i=0;i<4;i++,screens+=4) {
*(u8**)(screens+8)=hudCtorScreen();
setPriority__9J2DScreenFPCcUlP10JKRArchive(*(void**)(screens+8),(const char*)base+0x107c,0x1100000,*(void**)(lbl_80529DEC+0x4c));
*(u8**)(screens+0x2c)=hudCtorScreen();
setPriority__9J2DScreenFPCcUlP10JKRArchive(*(void**)(screens+0x2c),(const char*)base+0x108c,0x1100000,*(void**)(lbl_80529DEC+0x20));
}
*(u8**)(p+0x18)=hudCtorScreen();
setPriority__9J2DScreenFPCcUlP10JKRArchive(*(void**)(p+0x18),(const char*)base+0x109c,0x1100000,*(void**)(lbl_80529DEC+0x4c));
GetHeart(*(u8**)(p+4),0x5070316c693031ULL)[0xb0]=0;
GetHeart(*(u8**)(p+4),0x5070326c693031ULL)[0xb0]=0;
GetHeart(*(u8**)(p+4),0x5070336c693031ULL)[0xb0]=0;
GetHeart(*(u8**)(p+4),0x5070346c693031ULL)[0xb0]=0;
u8* pane=hudCtorFind(*(u8**)(p+0x4),(const u64*)(base+0x148));
*(f32*)(p+0xf4)=(*(f32*)(pane+0x28)-*(f32*)(pane+0x20));
((JUtility::TColor*)(p+0x214))->setRGBA(((HeartPane*)hudCtorFind(*(u8**)(p+4),(const u64*)(base+0xa28)))->getBlack());
((JUtility::TColor*)(p+0x210))->setRGBA(((HeartPane*)hudCtorFind(*(u8**)(p+4),(const u64*)(base+0xa28)))->getWhite());
const u64* tags0=(const u64*)(base+0xd68);
const u64* tags1=(const u64*)(base+0xda8);
const u64* tags2=(const u64*)(base+0xdc8);
const u64* tags3=(const u64*)(base+0xde8);
const u64* tags4=(const u64*)(base+0xe08);
const u64* tags5=(const u64*)(base+0xe28);
const u64* tags6=(const u64*)(base+0xe68);
const u64* tags7=(const u64*)(base+0xe88);
const u64* tags8=(const u64*)(base+0xea8);
const u64* tags9=(const u64*)(base+0xec8);
const u64* firstTags=tags0;
u8* owner=p;
for(s32 i=0;i<4;i++,owner+=4,tags0++,tags1++,tags2++,tags3++,tags4++,tags5++,tags6++,tags7++,tags8++,tags9++) {
hudCtorChild(owner,0x50,(u8**)(p+0x18),tags0);
hudCtorChild(owner,0x60,(u8**)(p+0x18),tags1);
hudCtorChild(owner,0x70,(u8**)(p+4),tags2);
hudCtorChild(owner,0x80,(u8**)(p+4),tags3);
hudCtorChild(owner,0x90,(u8**)(p+4),tags4);
hudCtorChild(owner,0xa0,(u8**)(p+4),tags5);
hudCtorChild(owner,0xb0,(u8**)(p+4),tags6);
hudCtorChild(owner,0xc0,(u8**)(p+4),tags7);
hudCtorChild(owner,0xd0,(u8**)(p+4),tags8);
hudCtorChild(owner,0xe0,(u8**)(p+4),tags9);
}
p[0x218]=hudCtorFind(*(u8**)(p+0x4),(const u64*)(base+0x148))[0xb2];
for(s32 i=0;i<3;i++)p[0x219+i]=hudCtorFind(*(u8**)(p+4),(const u64*)(base+0x1c8)+i)[0xb2];
p[0x21c]=hudCtorFind(*(u8**)(p+0x4),(const u64*)(base+0x228))[0xb2];
p[0x21d]=hudCtorFind(*(u8**)(p+0x4),(const u64*)(base+0x328))[0xb2];
p[0x21e]=hudCtorFind(*(u8**)(p+0x4),(const u64*)(base+0x428))[0xb2];
p[0x21f]=hudCtorFind(*(u8**)(p+0x4),(const u64*)(base+0x528))[0xb2];
for(s32 i=0;i<3;i++) {p[0x220+i]=hudCtorFind(*(u8**)(p+4),(const u64*)(base+0x628)+i)[0xb2];p[0x223+i]=hudCtorFind(*(u8**)(p+4),(const u64*)(base+0x688)+i)[0xb2];}
p[0x226]=hudCtorFind(*(u8**)(p+0x4),(const u64*)(base+0x6e8))[0xb2];
p[0x227]=hudCtorFind(*(u8**)(p+0x4),(const u64*)(base+0x868))[0xb2];
p[0x228]=hudCtorFind(*(u8**)(p+0x4),(const u64*)(base+0x9e8))[0xb2];
p[0x229]=hudCtorFind(*(u8**)(p+0x4),(const u64*)(base+0x9f0))[0xb2];
p[0x22a]=hudCtorFind(*(u8**)(p+0x4),(const u64*)(base+0xa28))[0xb2];
p[0x22b]=hudCtorFind(*(u8**)(p+0x4),(const u64*)(base+0xac8))[0xb2];
for(s32 i=0;i<6;i++)p[0x22c+i]=hudCtorFind(*(u8**)(p+4),(const u64*)(base+0xb68)+i)[0xb2];
p[0x232]=hudCtorFind(*(u8**)(p+0x18),(const u64*)(base+0xda8))[0xb2];
p[0x233]=hudCtorFind(*(u8**)(p+0x4),(const u64*)(base+0xdc8))[0xb2];
p[0x234]=hudCtorFind(*(u8**)(p+0x18),(const u64*)(base+0xc28))[0xb2];
p[0x235]=hudCtorFind(*(u8**)(p+0x18),(const u64*)(base+0xc30))[0xb2];
p[0x236]=hudCtorFind(*(u8**)(p+0x4),(const u64*)(base+0xe28))[0xb2];
p[0x237]=hudCtorFind(*(u8**)(p+0x4),(const u64*)(base+0xe48))[0xb2];
p[0x238]=hudCtorFind(*(u8**)(p+0x4),(const u64*)(base+0xec8))[0xb2];
p[0x239]=hudCtorFind(*(u8**)(p+0x4),(const u64*)(base+0xee8))[0xb2];
p[0x23a]=hudCtorFind(*(u8**)(p+0x4),(const u64*)(base+0xf08))[0xb2];
p[0x23b]=hudCtorFind(*(u8**)(p+0x4),(const u64*)(base+0xf28))[0xb2];
for(s32 i=0;i<6;i++)p[0x247+i]=hudCtorFind(*(u8**)(p+0x2c),(const u64*)(base+0xfa0)+i)[0xb2];
for(s32 i=0;i<4;i++) for(s32 j=0;j<8;j++) for(s32 k=0;k<3;k++) {
u32 resource=fn_804030C4('TIMG',((const u32*)data)[k]);
((HeartPane*)hudCtorFind(*(u8**)(p+4),(const u64*)(base+0x228)+i*8+j))->append(resource,lbl_80543A4C);
((HeartPane*)hudCtorFind(*(u8**)(p+4),(const u64*)(base+0x328)+i*8+j))->append(resource,lbl_80543A4C);
}
for(s32 i=0;i<4;i++)for(s32 j=1;j<4;j++) {
u32 resource=fn_804030C4('TIMG',((const u32*)(data+0x34))[j]);
((HeartPane*)hudCtorFind(*(u8**)(p+0x18),firstTags+i))->append(resource,lbl_80543A4C);
((HeartPane*)hudCtorFind(*(u8**)(p+0x18),(const u64*)(base+0xd88)+i))->append(resource,lbl_80543A4C);
}
for(s32 i=0;i<4;i++)for(s32 j=0;j<8;j++)for(s32 k=0;k<3;k++) {
u32 resource=fn_804030C4('TIMG',((const u32*)data)[k]);
((HeartPane*)hudCtorFind(*(u8**)(p+8+i*4),(const u64*)(base+0xc68)+j))->append(resource,lbl_80543A4C);
((HeartPane*)hudCtorFind(*(u8**)(screens+8),(const u64*)(base+0xce8)+j))->append(resource,lbl_80543A4C);
}
return p;
}
#pragma opt_common_subs reset


#include "JSystem/JAudio/JASFakeMatchFSA.h"
