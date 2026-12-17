#include "types.h"
#include "JSystem/J2D/J2DPane.h"
#include "dolphin/os/OSTime.h"
#include "JSystem/J2D/J2DPicture.h"
#include "Game/FsaVObj.h"
#include "Game/FileSelectMenu.h"

struct Tu803CE9ECObj {
    virtual void v0();

    void fn_803C2E24();
    void fn_803C3904();
    void fn_803C4054();
    void fn_803C4330();
    void fn_803C4628();
    void fn_803C5190();
    void fn_803C579C();
    void fn_803C5808();
    void fn_803C61C4();
    void fn_803C6690();
    void fn_803C6798();
    void fn_803C70B8();
    void fn_803C7CA0();
    void fn_803C7F7C();
    void fn_803C8B80();
    void fn_803C92B8();
    void fn_803C9338();
    void fn_803C9898();
    void fn_803C9F14();
    void fn_803C9F80();
    void fn_803CABAC();
    void fn_803CB3DC();
    void fn_803CBE38();
    void fn_803CBEE0();
    void fn_803CBF0C();
    void fn_803CC048();
    void fn_803CC0D8();
    void fn_803CC17C();
    void fn_803CC2BC();
    void fn_803CC3DC();
    void fn_803CC490();
    void fn_803CC53C();
    void fn_803CC62C();
    void fn_803CC760();
    void fn_803CD2DC();
    void fn_803CD75C();
    void fn_803CDEE8();
    void fn_803CE05C();
    void fn_803CE11C();
    void fn_803CE370();
};
typedef void (Tu803CE9ECObj::*Tu803CE9ECFn)();

// State handlers, indexed by the state at +0x110.
Tu803CE9ECFn lbl_804AFD70[40] = {
    &Tu803CE9ECObj::fn_803CE370,
    &Tu803CE9ECObj::fn_803CE11C,
    &Tu803CE9ECObj::fn_803CE05C,
    &Tu803CE9ECObj::fn_803CDEE8,
    &Tu803CE9ECObj::fn_803CD75C,
    &Tu803CE9ECObj::fn_803CD2DC,
    &Tu803CE9ECObj::fn_803CC760,
    &Tu803CE9ECObj::fn_803CC62C,
    &Tu803CE9ECObj::fn_803CC53C,
    &Tu803CE9ECObj::fn_803CC490,
    &Tu803CE9ECObj::fn_803CC3DC,
    &Tu803CE9ECObj::fn_803CC2BC,
    &Tu803CE9ECObj::fn_803CC17C,
    &Tu803CE9ECObj::fn_803CC0D8,
    &Tu803CE9ECObj::fn_803CC048,
    &Tu803CE9ECObj::fn_803CBF0C,
    &Tu803CE9ECObj::fn_803CBEE0,
    &Tu803CE9ECObj::fn_803CBE38,
    &Tu803CE9ECObj::fn_803CB3DC,
    &Tu803CE9ECObj::fn_803CABAC,
    &Tu803CE9ECObj::fn_803C9F80,
    &Tu803CE9ECObj::fn_803C9F14,
    &Tu803CE9ECObj::fn_803C9898,
    &Tu803CE9ECObj::fn_803C9338,
    &Tu803CE9ECObj::fn_803C92B8,
    &Tu803CE9ECObj::fn_803C8B80,
    &Tu803CE9ECObj::fn_803C7F7C,
    &Tu803CE9ECObj::fn_803C7CA0,
    &Tu803CE9ECObj::fn_803C70B8,
    &Tu803CE9ECObj::fn_803C6798,
    &Tu803CE9ECObj::fn_803C6690,
    &Tu803CE9ECObj::fn_803C61C4,
    &Tu803CE9ECObj::fn_803C5808,
    &Tu803CE9ECObj::fn_803C579C,
    &Tu803CE9ECObj::fn_803C5190,
    &Tu803CE9ECObj::fn_803C4628,
    &Tu803CE9ECObj::fn_803C4330,
    &Tu803CE9ECObj::fn_803C4054,
    &Tu803CE9ECObj::fn_803C3904,
    &Tu803CE9ECObj::fn_803C2E24,
};

struct MenuSlots38 {
    u8 pad0[0x38];
    u8* slot[3];
};

struct MenuSlots44 {
    u8 pad0[0x44];
    u8* slot[3];
};

static inline s32* buildMenuOrder(s32* order, u8* menu) {
    s32* out = order;
    for (s32 n = 0; n < 3; n++) {
        if (n != *(s32*)(menu + 0xa4)) *out++ = n;
    }
    return order;
}

static inline void addMenuTiming(s32& total, s32 value) { total = value + total; }

static inline f32 menuPulseSquare(s32 value) { return (f32)(value * value); }

struct MenuSlots24 {
    u8 pad0[0x24];
    u8* slot[2];
    u8 pad2c[0xdc-0x2c];
    s16 pulseFrame;
    u8 padde[0x118-0xde];
    u8 flags118[13];
    u8 flags125[13];
    u8 flags132[81];
    u8 flags183[19];
    u8 flags196[9];
    u8 flags19f[4];
};

struct Tu803Blk {
    u32 w[0x78];
};

struct VtSlot9 {
    void* v0;
    void* v1;
    void* v2;
    void* v3;
    void* v4;
    void* v5;
    void* v6;
    void* v7;
    void* v8;
    void (*v9)(void* a, s32 b);
};

extern "C" void* lbl_8053AD30;
extern "C" void* lbl_8053AF80;
extern "C" u32 fn_80309C4C(void* a, u32 b, int c);
extern "C" void fn_80458880(void* a, int b, int c);
extern "C" void fn_803C0018(char* p);


extern "C" void OSResetSystem(int reset, unsigned long resetCode, int forceMenu);
extern "C" u32 fn_80309A9C(void* a, u32 b, int c);
extern "C" void fn_803C05D8(u8* p);
extern "C" void fn_8040245C(void* a, s32 b, s32 c, u8 d, s32 e);
extern "C" f32 lbl_80543458;

extern "C" char lbl_804AFF60[];
extern "C" char lbl_80529DEC[];
extern "C" u32 lbl_8053ADB0;
extern "C" u32 getTotalFreeSize__7JKRHeapFv(void* heap);
extern "C" void __dl__FPv(void* p);

struct DtorVt {
    void* v0;
    void* v1;
    void (*v2)(void* a, s32 b);
    void (*v3)(void* a);
};

struct DtorBase {
    virtual void del(s32 b) = 0;
    virtual void v1() = 0;
};

static inline void releaseSlot(void* obj) {
    if (obj != 0) {
        ((DtorBase*)obj)->del(1);
    }
}

struct J2DTextBoxVt {
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9(u32 a);
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void* v15(u32 a, u32 b, u32 c);
};
extern "C" char lbl_8051C1A0[];
extern "C" char lbl_8050EC80[];
extern "C" u8* lbl_8053AAF8;
extern "C" void* lbl_8053AEC0;
extern "C" void fn_804310BC(void* a);
extern "C" void fn_80403514(void* a);
extern "C" int fn_803B9A94(void* a, u32 b, int c, u32 d, int e, int f);
extern "C" void fn_803C24BC(char* p);
extern "C" s32 fn_803B9BDC(char* this_);
extern "C" void fn_803BF004(char* this_);
extern "C" void fn_803B93E8(void* a, void* b, void* c, s32 d);
extern "C" void fn_803BACF8(void* a, u8 b);
extern "C" const u64 lbl_80476938[];
extern "C" u32 lbl_80476980[];
extern "C" f32 lbl_80543458;
extern "C" f32 lbl_80543498;
extern "C" f32* getBounds__7J2DPaneFv(void* this_);
extern "C" u32 fn_803B9940(void* a, s32 b);
extern "C" u8 fn_803B90E4(u32 a, s32 b);
extern "C" u8 fn_803B8CAC(u32 a, s32 b);
extern "C" void fn_803B9B8C(void* a);
extern "C" void fn_80402B10(void* a, s16 b, u8 c, f32 d);
extern "C" s32 fn_803B933C(void* unused, void* slots, s32 idx);
extern "C" void fn_803B9CCC(char* this_, void* src, u32 len, s32 offset);
static inline void setFade(void* a, s16 b, s32 c, f32 d, f32 e) {
    ((void (*)(void*, s16, s32, f32, f32))fn_80402B10)(a, b, c, d, e);
}
extern "C" void fn_80402628(void* a, s16 b, u8 c, s32 d);
extern "C" void fn_804023D0(void* a, void* b, u8 c);
extern "C" void fn_803B9D54(void* a, void* b, u32 c, void* d, u32 e, s32 f);
extern "C" s32 CARDGetSerialNo(s32 chan, u64* serial);
extern "C" void fn_803CE4CC(char* p);
extern "C" void PaneState_MoveFromCenter(void* a, f32 b, f32 c);
extern "C" char* getStringPtr__10J2DTextBoxCFv(void* this_);
extern "C" f32 lbl_80543494;
extern "C" void FormatMessageAndMeasure(char* a, s32 b, int c, int d, int e);
extern "C" const u8 lbl_804765D0[];
extern "C" u8 lbl_8050DB0C[];
extern "C" f32 lbl_8054349C;
extern "C" void fn_803BC6F0(char* this_, u32 a, f32 t);
extern "C" f32 lbl_80543478;
extern "C" f32 lbl_805434A0;
extern "C" f32 lbl_8054345C;
extern "C" u8 fn_80402940(void* p, s32 id, f32 a, f32 b, s32 c);

// This file's .rodata tables (0x804765D0 on), in the original's order: J2D pane names, mostly one per file slot.
static const u64 sLevelTextNames[3] = {0x5466316c76ULL, 0x5466326c76ULL, 0x5466336c76ULL}; // 'Tf1lv'
static const u64 sFairyTextNames[3] = {0x546631666972ULL, 0x546632666972ULL, 0x546633666972ULL}; // 'Tf1fir'
static const u64 sDateTextNames[3] = {0x54663164617465ULL, 0x54663264617465ULL, 0x54663364617465ULL}; // 'Tf1date'
// The battle and adventure panels' panes
static const u64 sPanelNames[81] = {
    0x506162623130ULL, 0x506162623039ULL, 0x506162623038ULL, 0x506162623037ULL, 0x506162623036ULL, // 'Pabb10'
    0x506162623035ULL, 0x506162623034ULL, 0x506162623033ULL, 0x506162623032ULL, 0x506162623031ULL,
    0x576261743031ULL, // 'Wbat01'
    0x50626174633130ULL, 0x50626174633039ULL, 0x50626174633038ULL, 0x50626174633037ULL, 0x50626174633036ULL, // 'Pbatc10'
    0x50626174633035ULL, 0x50626174633034ULL, 0x50626174633033ULL, 0x50626174633032ULL, 0x50626174633031ULL,
    0x5071623130ULL, 0x5071623039ULL, 0x5071623038ULL, 0x5071623037ULL, 0x5071623036ULL, // 'Pqb10'
    0x5071623035ULL, 0x5071623034ULL, 0x5071623033ULL, 0x5071623032ULL, 0x5071623031ULL,
    0x50626174623039ULL, 0x50626174623038ULL, 0x50626174623037ULL, 0x50626174623036ULL, 0x50626174623035ULL, // 'Pbatb09'
    0x50626174623034ULL, 0x50626174623033ULL, 0x50626174623032ULL, 0x50626174623031ULL,
    0x546261743031ULL, 0x576164763031ULL, // 'Tbat01', 'Wadv01'
    0x50616468753033ULL, 0x50616468753032ULL, 0x506164766c3032ULL, 0x506164766c3031ULL, // 'Padhu03', 'Padvl02'
    0x50616476773732ULL, 0x50616476773731ULL, 0x50616476773730ULL, // 'Padvw72'
    0x50616476773632ULL, 0x50616476773631ULL, 0x50616476773630ULL,
    0x50616476773532ULL, 0x50616476773531ULL, 0x50616476773530ULL,
    0x50616476773432ULL, 0x50616476773431ULL, 0x50616476773430ULL,
    0x50616476773332ULL, 0x50616476773331ULL, 0x50616476773330ULL,
    0x50616476773232ULL, 0x50616476773231ULL, 0x50616476773230ULL,
    0x50616476773132ULL, 0x50616476773131ULL, 0x50616476773130ULL,
    0x50616476773734ULL, 0x50616476773733ULL, 0x50616476773634ULL, 0x50616476773633ULL,
    0x50616476773534ULL, 0x50616476773533ULL, 0x50616476773434ULL, 0x50616476773433ULL,
    0x50616476773334ULL, 0x50616476773333ULL, 0x50616476773234ULL, 0x50616476773233ULL,
    0x50616476773134ULL, 0x50616476773133ULL,
};
static const u64 sPanelFrontNames[19] = {
    0x50616468753031ULL, // 'Padhu01'
    0x50616476623039ULL, 0x50616476623038ULL, 0x50616476623037ULL, 0x50616476623036ULL, 0x50616476623035ULL, // 'Padvb09'
    0x50616476623034ULL, 0x50616476623033ULL, 0x50616476623032ULL, 0x50616476623031ULL,
    0x546164763031ULL, // 'Tadv01'
    0x50626c693031ULL, 0x50626c693032ULL, 0x50626c693033ULL, 0x50626c693034ULL, // 'Pbli01'
    0x50626c693131ULL, 0x50626c693132ULL, 0x50626c693133ULL, 0x50626c693134ULL,
};
// 'Pdb08'..'Pdb01', 'Tdb01'
static const u64 sMessageBoxNames[9] = {
    0x5064623038ULL, 0x5064623037ULL, 0x5064623036ULL, 0x5064623035ULL, 0x5064623034ULL,
    0x5064623033ULL, 0x5064623032ULL, 0x5064623031ULL, 0x5464623031ULL,
};
// 'Pqb01'..'Pqb10'
static const u64 sBattleNames[10] = {
    0x5071623031ULL, 0x5071623032ULL, 0x5071623033ULL, 0x5071623034ULL, 0x5071623035ULL,
    0x5071623036ULL, 0x5071623037ULL, 0x5071623038ULL, 0x5071623039ULL, 0x5071623130ULL,
};
// The adventure panel's worlds: alone, then the left and right one of a pair ('Padvw10', 'Padvw11', 'Padvw12')
static const u64 sWorldNames[7] = {
    0x50616476773130ULL, 0x50616476773230ULL, 0x50616476773330ULL, 0x50616476773430ULL,
    0x50616476773530ULL, 0x50616476773630ULL, 0x50616476773730ULL,
};
static const u64 sWorldLeftNames[8] = {
    0x50616476773131ULL, 0x50616476773231ULL, 0x50616476773331ULL, 0x50616476773431ULL,
    0x50616476773531ULL, 0x50616476773631ULL, 0x50616476773731ULL, 0x506164766c3031ULL,
};
static const u64 sWorldRightNames[8] = {
    0x50616476773132ULL, 0x50616476773232ULL, 0x50616476773332ULL, 0x50616476773432ULL,
    0x50616476773532ULL, 0x50616476773632ULL, 0x50616476773732ULL, 0x506164766c3032ULL,
};
// 'Pf1tbb07'..'Pf1tbb01'
static const u64 sTitleBack07[3] = {0x5066317462623037ULL, 0x5066327462623037ULL, 0x5066337462623037ULL};
static const u64 sTitleBack06[3] = {0x5066317462623036ULL, 0x5066327462623036ULL, 0x5066337462623036ULL};
static const u64 sTitleBack05[3] = {0x5066317462623035ULL, 0x5066327462623035ULL, 0x5066337462623035ULL};
static const u64 sTitleBack04[3] = {0x5066317462623034ULL, 0x5066327462623034ULL, 0x5066337462623034ULL};
static const u64 sTitleBack03[3] = {0x5066317462623033ULL, 0x5066327462623033ULL, 0x5066337462623033ULL};
static const u64 sTitleBack02[3] = {0x5066317462623032ULL, 0x5066327462623032ULL, 0x5066337462623032ULL};
static const u64 sTitleBack01[3] = {0x5066317462623031ULL, 0x5066327462623031ULL, 0x5066337462623031ULL};
// 'Pf1tb05'..'Pf1tb01', 'Pf1t01'
static const u64 sTitleFrame05[3] = {0x50663174623035ULL, 0x50663274623035ULL, 0x50663374623035ULL};
static const u64 sTitleFrame04[3] = {0x50663174623034ULL, 0x50663274623034ULL, 0x50663374623034ULL};
static const u64 sTitleFrame03[3] = {0x50663174623033ULL, 0x50663274623033ULL, 0x50663374623033ULL};
static const u64 sTitleFrame02[3] = {0x50663174623032ULL, 0x50663274623032ULL, 0x50663374623032ULL};
static const u64 sTitleFrame01[3] = {0x50663174623031ULL, 0x50663274623031ULL, 0x50663374623031ULL};
static const u64 sTitle01[3] = {0x506631743031ULL, 0x506632743031ULL, 0x506633743031ULL};
// 'Pf1bb05'..'Pf1bb01'
static const u64 sFileBack05[3] = {0x50663162623035ULL, 0x50663262623035ULL, 0x50663362623035ULL};
static const u64 sFileBack04[3] = {0x50663162623034ULL, 0x50663262623034ULL, 0x50663362623034ULL};
static const u64 sFileBack03[3] = {0x50663162623033ULL, 0x50663262623033ULL, 0x50663362623033ULL};
static const u64 sFileBack02[3] = {0x50663162623032ULL, 0x50663262623032ULL, 0x50663362623032ULL};
static const u64 sFileBack01[3] = {0x50663162623031ULL, 0x50663262623031ULL, 0x50663362623031ULL};
// 'Pf1b05'..'Pf1b01'
static const u64 sFileFrame05[3] = {0x506631623035ULL, 0x506632623035ULL, 0x506633623035ULL};
static const u64 sFileFrame04[3] = {0x506631623034ULL, 0x506632623034ULL, 0x506633623034ULL};
static const u64 sFileFrame03[3] = {0x506631623033ULL, 0x506632623033ULL, 0x506633623033ULL};
static const u64 sFileFrame02[3] = {0x506631623032ULL, 0x506632623032ULL, 0x506633623032ULL};
static const u64 sFileFrame01[3] = {0x506631623031ULL, 0x506632623031ULL, 0x506633623031ULL};
// 'Pstrb04', 'Pcopb04', 'Pdelb04', 'Pbacb04'
static const u64 sButtonFrontNames[4] = {0x50737472623034ULL, 0x50636f70623034ULL, 0x5064656c623034ULL, 0x50626163623034ULL};
static const u64 sFileBack06[3] = {0x50663162623036ULL, 0x50663262623036ULL, 0x50663362623036ULL}; // 'Pf1bb06'
static const u64 sTitleBack08[3] = {0x5066317462623038ULL, 0x5066327462623038ULL, 0x5066337462623038ULL}; // 'Pf1tbb08'
static const s32 sLevelTextIds[8] = {0x2c, 0x2d, 0x2e, 0x2f, 0x30, 0x31, 0x32, 0x33};
static const u64 sFileDateNames[3] = {0x54663164617465ULL, 0x54663264617465ULL, 0x54663364617465ULL}; // 'Tf1date'
static const u64 sFileLevelNames[3] = {0x5466316c76ULL, 0x5466326c76ULL, 0x5466336c76ULL}; // 'Tf1lv'
static const u64 sFileFairyNames[3] = {0x546631666972ULL, 0x546632666972ULL, 0x546633666972ULL}; // 'Tf1fir'
// The back, delete, copy and start buttons: 'Pbacb01', 'Pdelb01', 'Pcopb01', 'Pstrb01'
static const u64 sBackButtonNames[4] = {0x50626163623031ULL, 0x50626163623032ULL, 0x50626163623033ULL, 0x50626163623034ULL};
static const u64 sDeleteButtonNames[4] = {0x5064656c623031ULL, 0x5064656c623032ULL, 0x5064656c623033ULL, 0x5064656c623034ULL};
static const u64 sCopyButtonNames[4] = {0x50636f70623031ULL, 0x50636f70623032ULL, 0x50636f70623033ULL, 0x50636f70623034ULL};
static const u64 sStartButtonNames[4] = {0x50737472623031ULL, 0x50737472623032ULL, 0x50737472623033ULL, 0x50737472623034ULL};
static const s32 sBossIcons[6] = {0x199, 0x1e7, 0x17f, 0x201, 0x1cd, 0x1b3}; // sprite of each cleared world's boss

static inline s32 getFileIcon(u32 slot, const u8* base = lbl_804765D0) {
    u32 k = 0;
    s32 j;
    for (j = 0; j < 8; j++) {
        if (fn_803B8CAC(slot, j)) {
            k++;
        } else {
            return ((const s32*)(base + 0x730))[k];
        }
    }
    return ((const s32*)(base + 0x730))[7];
}

static inline void startObj(char* this_, s32 off) {
    f32 d = *(f32*)(*(char**)(this_ + 0x3c) + 0xc) - *(f32*)(*(char**)(this_ + 0x38) + 0xc);
    PaneState_MoveFromCenter(*(void**)(this_ + off), lbl_80543458, d);
    setFade(*(void**)(this_ + off), *(s16*)(lbl_8050DB0C + 0x1ba), 0, lbl_80543458, lbl_80543498);
    fn_80402628(*(void**)(this_ + off), *(s16*)(lbl_8050DB0C + 0x1ba), *(u8*)(*(char**)(this_ + off) + 0x28), 0);
}

static inline BOOL isTimeSet(s64 t) {
    BOOL r = FALSE;
    if (t != 0) {
        r = TRUE;
    }
    return r;
}

struct KeyObjVt {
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
    virtual void v13();
    virtual void v14();
    virtual void* v15(u32 a, u64 b);
};

struct PaneObjVt {
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9(s32 b);
};

struct Clr {
    u8 r, g, b, a;
};

struct ColorVt {
    void* v[15];
    void* (*v15)(void* self, u32 a, u64 b);
    void* v16[60];
    void (*v76)(void* self, void* a, void* b);
};

struct TextBoxVt15 {
    void* v[15];
    void* (*v15)(void* a, u64 b);
};

typedef void* (*KeyGetFn)(void* self, u64 key);
typedef void (*Fn5Fn)(void* a, s16 b, s32 c, f32 d, f32 e);

// Virtual slot 15 of this_+8 maps a u64 key from the lbl_804765D0 table to an object, which is set on this_[cell+idx*4].
static inline u8* menuSlot(char* p, const s32 index) {
    char* selected = p;
    selected += index * 4;
    return *(u8**)(selected + 0x38);
}

static inline void setCell(u8* this_, s32 cell, s32 idx, s32 keyOff, u8 flag) {
    u8* sub = *(u8**)(this_ + 8);
    void* o = ((KeyGetFn)(*(void***)sub)[15])(sub, *(u64*)(lbl_804765D0 + keyOff + idx * 8));
    fn_804023D0(*(void**)(this_ + cell + idx * 4), o, flag);
}

static inline void setCellT(u8* this_, u8* tbl, s32 cell, s32 idx, s32 keyOff, u8 flag) {
    u8* sub = *(u8**)(this_ + 8);
    void* o = ((KeyGetFn)(*(void***)sub)[15])(sub, *(u64*)(tbl + keyOff + idx * 8));
    fn_804023D0(*(void**)(this_ + cell + idx * 4), o, flag);
}

static inline void setCellU(u8* this_, u8* tbl, s32 keyOff, s32 flagOff) {
    s32 idx = *(s32*)(this_ + 0xa4);
    u8* sub = *(u8**)(this_ + 8);
    void* o = ((KeyGetFn)(*(void***)sub)[15])(sub, *(u64*)(tbl + keyOff + idx * 8));
    fn_804023D0(*(void**)(this_ + 0x38 + idx * 4), o, *(u8*)(this_ + flagOff));
}

static inline void drawTextRow(u8* p, u8* q, u8* t) {
    s32 k;
    for (k = 0; k < 4; k++) {
        void* object = *(void**)(p + 0x8);
        void* s = ((J2DPane*)object)->search(*(u64*)t);
        fn_804023D0(*(void**)(q + 0x24), s, p[k + 0x19f]);
        t += 8;
    }
}

// Keyed loop: each entry's key from the lbl_804765D0 table feeds the virtual call on p+recvOff, then fn_804023D0 sets target.
static inline void setKeyed(u8* p, s32 recvOff, void* target, u8* keys, s32 n, s32 flagOff) {
    s32 i;
    for (i = 0; i < n; i++) {
        void* s = ((TextBoxVt15*)*(void**)(p + recvOff))->v15(*(void**)(p + recvOff), *(u64*)(keys + i * 8));
        fn_804023D0(target, s, p[i + flagOff]);
    }
}

struct Obj9 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v9(s32 b);
};

struct Vt15x3 {
    void* v[15];
    void* (*v15)(void* self, u32 a, u32 b, u32 c);
};

static inline void* callVt3(u8* p, u32 a, u32 b, u32 c) {
    void* obj = *(void**)(p + 8);
    return (*(Vt15x3**)obj)->v15(obj, a, b, c);
}

static inline void setKeyedAt(u8* p, s32 recvOff, s32 tgtOff, u8* keys, s32 n, s32 flagOff) {
    u8* k = keys;
    s32 i;
    for (i = 0; i < n; i++, k += 8) {
        void* object = *(void**)(p + recvOff);
        void* s = ((J2DPane*)object)->search(*(u64*)k);
        fn_804023D0(*(void**)(p + tgtOff), s, p[i + flagOff]);
    }
}

static inline void bindPanes(u8* p, s32 recvOff, s32 tgtOff, s32 idx, const u64* names, s32 n, s32 flagOff) {
    for (s32 i = 0; i < n; i++) {
        void* pane = ((J2DPane*)*(void**)(p + recvOff))->search(names[i]);
        fn_804023D0(*(void**)(p + idx * 4 + tgtOff), pane, p[i + flagOff]);
    }
}

static inline void setKeyedB(u8* p, s32 recvOff, s32 tgtOff, u8* keys, s32 n, s32 flagOff) {
    s32 i;
    u8* k = keys;
    for (i = 0; i < n; i++, k += 8) {
        u64 key = *(u64*)k;
        void* s = ((TextBoxVt15*)*(void**)(p + recvOff))->v15(*(void**)(p + recvOff), key);
        fn_804023D0(*(void**)(p + tgtOff), s, p[i + flagOff]);
    }
}

struct PaneVt9 {
    void* v0;
    void* v1;
    void* v2;
    void* v3;
    void* v4;
    void* v5;
    void* v6;
    void* v7;
    void* v8;
    void (*v9)(void* a, s32 b);
};

struct PaneVirtVt {
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9(s32 b);
};

static inline void stopPane(void* obj) {
    ((PaneVirtVt*)obj)->v9(0);
}

struct KeyLookupVt {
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
    virtual void v13();
    virtual void v14();
    virtual void* v15(u64 key);
};

static inline void* keyObj(void* obj, u64 key) {
    return ((KeyLookupVt*)obj)->v15(key);
}

static inline void setScoreCell(u8* p, const u8* table, s32 cell, s32 idx, s32 flagOff) {
    void* o = keyObj(*(void**)(p + 8), ((const u64*)table)[idx]);
    fn_804023D0(((void**)(p + cell))[idx], o, p[flagOff]);
}

static inline void tu803C_setCell(u8* this_, s32 cell, s32 idx, s32 keyOff, s32 flagOff) {
    void* o = keyObj(*(void**)(this_ + 8), *(u64*)(lbl_804765D0 + keyOff + idx * 8));
    fn_804023D0(*(void**)(this_ + cell + idx * 4), o, this_[flagOff]);
}

static inline void tu803C_setCell2(u8* this_, u8* base, s32 cell, s32 idx, s32 keyOff, s32 flagOff) {
    void* o = keyObj(*(void**)(this_ + 8), *(u64*)(base + keyOff + idx * 8));
    fn_804023D0(*(void**)(this_ + idx * 4 + cell), o, this_[flagOff]);
}

static inline void tu803C_setCellK(u8* this_, u8* base, s32 cell, s32 idx, s32 keyOff, s32 flagOff) {
    void* o = keyObj(*(void**)(this_ + 8), ((const u64*)(base + keyOff))[idx]);
    fn_804023D0(*(void**)(this_ + (idx * 4 + cell)), o, this_[flagOff]);
}

// Binds the panes of file `slot`'s panel
static inline void bindFilePanes(u8* p, s32 slot) {
    fn_804023D0(*(void**)(p + slot * 4 + 0x38), (*(J2DPane**)(p + 8))->search(sFileFairyNames[slot]), p[0x125]);
    fn_804023D0(*(void**)(p + slot * 4 + 0x38), (*(J2DPane**)(p + 8))->search(sFileLevelNames[slot]), p[0x126]);
    fn_804023D0(*(void**)(p + slot * 4 + 0x38), (*(J2DPane**)(p + 8))->search(sFileDateNames[slot]), p[0x127]);
    fn_804023D0(*(void**)(p + slot * 4 + 0x38), (*(J2DPane**)(p + 8))->search(sFileFrame01[slot]), p[0x128]);
    fn_804023D0(*(void**)(p + slot * 4 + 0x38), (*(J2DPane**)(p + 8))->search(sFileFrame02[slot]), p[0x129]);
    fn_804023D0(*(void**)(p + slot * 4 + 0x38), (*(J2DPane**)(p + 8))->search(sFileFrame03[slot]), p[0x12a]);
    fn_804023D0(*(void**)(p + slot * 4 + 0x38), (*(J2DPane**)(p + 8))->search(sFileFrame04[slot]), p[0x12b]);
    fn_804023D0(*(void**)(p + slot * 4 + 0x38), (*(J2DPane**)(p + 8))->search(sFileFrame05[slot]), p[0x12c]);
    fn_804023D0(*(void**)(p + slot * 4 + 0x38), (*(J2DPane**)(p + 8))->search(sFileBack01[slot]), p[0x12d]);
    fn_804023D0(*(void**)(p + slot * 4 + 0x38), (*(J2DPane**)(p + 8))->search(sFileBack02[slot]), p[0x12e]);
    fn_804023D0(*(void**)(p + slot * 4 + 0x38), (*(J2DPane**)(p + 8))->search(sFileBack03[slot]), p[0x12f]);
    fn_804023D0(*(void**)(p + slot * 4 + 0x38), (*(J2DPane**)(p + 8))->search(sFileBack04[slot]), p[0x130]);
    fn_804023D0(*(void**)(p + slot * 4 + 0x38), (*(J2DPane**)(p + 8))->search(sFileBack05[slot]), p[0x131]);
}

// Binds the panes of file `slot`'s title
static inline void bindTitlePanes(u8* p, s32 slot) {
    fn_804023D0(*(void**)(p + slot * 4 + 0x44), (*(J2DPane**)(p + 8))->search(sTitle01[slot]), p[0x118]);
    fn_804023D0(*(void**)(p + slot * 4 + 0x44), (*(J2DPane**)(p + 8))->search(sTitleFrame01[slot]), p[0x119]);
    fn_804023D0(*(void**)(p + slot * 4 + 0x44), (*(J2DPane**)(p + 8))->search(sTitleFrame02[slot]), p[0x11a]);
    fn_804023D0(*(void**)(p + slot * 4 + 0x44), (*(J2DPane**)(p + 8))->search(sTitleFrame03[slot]), p[0x11b]);
    fn_804023D0(*(void**)(p + slot * 4 + 0x44), (*(J2DPane**)(p + 8))->search(sTitleFrame04[slot]), p[0x11c]);
    fn_804023D0(*(void**)(p + slot * 4 + 0x44), (*(J2DPane**)(p + 8))->search(sTitleFrame05[slot]), p[0x11d]);
    fn_804023D0(*(void**)(p + slot * 4 + 0x44), (*(J2DPane**)(p + 8))->search(sTitleBack01[slot]), p[0x11e]);
    fn_804023D0(*(void**)(p + slot * 4 + 0x44), (*(J2DPane**)(p + 8))->search(sTitleBack02[slot]), p[0x11f]);
    fn_804023D0(*(void**)(p + slot * 4 + 0x44), (*(J2DPane**)(p + 8))->search(sTitleBack03[slot]), p[0x120]);
    fn_804023D0(*(void**)(p + slot * 4 + 0x44), (*(J2DPane**)(p + 8))->search(sTitleBack04[slot]), p[0x121]);
    fn_804023D0(*(void**)(p + slot * 4 + 0x44), (*(J2DPane**)(p + 8))->search(sTitleBack05[slot]), p[0x122]);
    fn_804023D0(*(void**)(p + slot * 4 + 0x44), (*(J2DPane**)(p + 8))->search(sTitleBack06[slot]), p[0x123]);
    fn_804023D0(*(void**)(p + slot * 4 + 0x44), (*(J2DPane**)(p + 8))->search(sTitleBack07[slot]), p[0x124]);
}

static inline u8* titlePane(u8* p, s32 idx) { return *(u8**)(p + (idx * 4 + 0x44)); }

// X halfway between two pane states
static inline f32 paneMiddleX(const u8* a, const u8* b) {
    return (*(const f32*)(a + 0xc) + *(const f32*)(b + 0xc)) * 0.5f;
}

static inline void tu803C_setCellQ(u8* this_, u8* base, u8* tgt, s32 idx, s32 keyOff, s32 flagOff) {
    void* o = keyObj(*(void**)(this_ + 8), *(u64*)(base + keyOff + idx * 8));
    fn_804023D0(*(void**)(tgt + 0x44), o, this_[flagOff]);
}

static inline void tu803C_group(u8* p,u8* q,u8* keys,s32 count,s32 layout,s32 cell,s32 flag) {
    s32 j;
    for(j=0;j<count;j++,keys+=8) {
        fn_804023D0(*(void**)(q+cell),keyObj(*(void**)(p+layout),*(u64*)keys),p[flag+j]);
    }
}

// Centre X of a pane state
static inline f32 paneCenterX(const void* state) {
    return *(const f32*)((const u8*)state + 0xc);
}

// How far pane state `from` is from `to`, along X
static inline f32 paneOffsetX(const void* to, const void* from) {
    f32 toX = paneCenterX(to);
    f32 fromX = paneCenterX(from);
    return toX - fromX;
}

static inline void tu803C_max(s32* m, s32 v) {
    if (*m < v) {
        *m = v;
    }
}

static inline void initPane(void* obj) {
    PaneState_MoveFromCenter(obj, lbl_80543458, lbl_80543458);
    *(s16*)((u8*)obj + 0x22) = 0;
    stopPane(*(void**)((u8*)obj + 4));
}
extern "C" void PaneState_MoveFromCenter(void* state, f32 x, f32 y);

static inline void setCopDelColors(u8* p) {
    ((J2DPicture*)((J2DPane*)*(void**)(p+8))->search(0x50636f70623031ULL))->setBlackWhite(*(JUtility::TColor*)(p+0xe4),*(JUtility::TColor*)(p+0xe0));
    ((J2DPicture*)((J2DPane*)*(void**)(p+8))->search(0x50636f70623032ULL))->setBlackWhite(*(JUtility::TColor*)(p+0xe4),*(JUtility::TColor*)(p+0xe0));
    ((J2DPicture*)((J2DPane*)*(void**)(p+8))->search(0x5064656c623031ULL))->setBlackWhite(*(JUtility::TColor*)(p+0xe4),*(JUtility::TColor*)(p+0xe0));
    ((J2DPicture*)((J2DPane*)*(void**)(p+8))->search(0x5064656c623032ULL))->setBlackWhite(*(JUtility::TColor*)(p+0xe4),*(JUtility::TColor*)(p+0xe0));
}

// File-select menu, as far as its slot colors go: one white/black pair per group of panes.
struct FileMenuColors {
    u8 pad0[8];
    J2DPane* screen;           // 0x8
    u8 padC[0xe8 - 0xc];
    JUtility::TColor white[5]; // 0xe8
    JUtility::TColor black[5]; // 0xfc

    void setTitleFrameColor(s32 idx, JUtility::TColor b, JUtility::TColor w) {
        ((J2DPicture*)screen->search(sTitleFrame01[idx]))->setBlackWhite(b, w);
        ((J2DPicture*)screen->search(sTitleFrame02[idx]))->setBlackWhite(b, w);
        ((J2DPicture*)screen->search(sTitleFrame03[idx]))->setBlackWhite(b, w);
        ((J2DPicture*)screen->search(sTitleFrame04[idx]))->setBlackWhite(b, w);
        ((J2DPicture*)screen->search(sTitleFrame05[idx]))->setBlackWhite(JUtility::TColor(b.r, b.g, b.b, 255), w);
    }
    void setTitleBackColor(s32 idx, JUtility::TColor b, JUtility::TColor w) {
        ((J2DPicture*)screen->search(sTitleBack01[idx]))->setBlackWhite(b, w);
        ((J2DPicture*)screen->search(sTitleBack02[idx]))->setBlackWhite(b, w);
        ((J2DPicture*)screen->search(sTitleBack03[idx]))->setBlackWhite(b, w);
        ((J2DPicture*)screen->search(sTitleBack04[idx]))->setBlackWhite(b, w);
        ((J2DPicture*)screen->search(sTitleBack05[idx]))->setBlackWhite(b, w);
    }
    void setFileFrameColor(s32 idx, JUtility::TColor b, JUtility::TColor w) {
        ((J2DPicture*)screen->search(sFileFrame01[idx]))->setBlackWhite(b, w);
        ((J2DPicture*)screen->search(sFileFrame02[idx]))->setBlackWhite(b, w);
        ((J2DPicture*)screen->search(sFileFrame03[idx]))->setBlackWhite(b, w);
        ((J2DPicture*)screen->search(sFileFrame04[idx]))->setBlackWhite(b, w);
        ((J2DPicture*)screen->search(sFileFrame05[idx]))->setBlackWhite(JUtility::TColor(b.r, b.g, b.b, 255), w);
    }
    void setFileBackColor(s32 idx, JUtility::TColor b, JUtility::TColor w) {
        ((J2DPicture*)screen->search(sFileBack01[idx]))->setBlackWhite(b, w);
        ((J2DPicture*)screen->search(sFileBack02[idx]))->setBlackWhite(b, w);
        ((J2DPicture*)screen->search(sFileBack03[idx]))->setBlackWhite(b, w);
        ((J2DPicture*)screen->search(sFileBack04[idx]))->setBlackWhite(b, w);
    }
};

#pragma opt_common_subs on
void fn_803BC6F0(char* this_, u32 a, f32 k) {
    FileMenuColors* self = (FileMenuColors*)this_;
    s32 idx = a;
    if (k > 1.0f) k = 1.0f;
    if (k < 0.0f) k = 0.0f;
    JUtility::TColor black, white;
    black.r = (f32)(0 - self->black[0].r) * k + (f32)self->black[0].r;
    black.g = (f32)(0 - self->black[0].g) * k + (f32)self->black[0].g;
    black.b = (f32)(0 - self->black[0].b) * k + (f32)self->black[0].b;
    black.a = 0;
    white.r = (f32)(0x80 - self->white[0].r) * k + (f32)self->white[0].r;
    white.g = (f32)(0x80 - self->white[0].g) * k + (f32)self->white[0].g;
    white.b = (f32)(0x80 - self->white[0].b) * k + (f32)self->white[0].b;
    white.a = 255;
    ((J2DPicture*)self->screen->search(sTitle01[idx]))->setBlackWhite(black, white);

    black.r = (f32)(0x82 - self->black[1].r) * k + (f32)self->black[1].r;
    black.g = (f32)(0x82 - self->black[1].g) * k + (f32)self->black[1].g;
    black.b = (f32)(0x82 - self->black[1].b) * k + (f32)self->black[1].b;
    black.a = 0;
    white.r = (f32)(0xb4 - self->white[1].r) * k + (f32)self->white[1].r;
    white.g = (f32)(0xb4 - self->white[1].g) * k + (f32)self->white[1].g;
    white.b = (f32)(0xb4 - self->white[1].b) * k + (f32)self->white[1].b;
    white.a = 255;
    self->setTitleFrameColor(idx, black, white);

    black.r = (f32)(0x50 - self->black[2].r) * k + (f32)self->black[2].r;
    black.g = (f32)(0x50 - self->black[2].g) * k + (f32)self->black[2].g;
    black.b = (f32)(0x50 - self->black[2].b) * k + (f32)self->black[2].b;
    black.a = 0;
    white.r = (f32)(0x80 - self->white[2].r) * k + (f32)self->white[2].r;
    white.g = (f32)(0x80 - self->white[2].g) * k + (f32)self->white[2].g;
    white.b = (f32)(0x80 - self->white[2].b) * k + (f32)self->white[2].b;
    white.a = 255;
    self->setTitleBackColor(idx, black, white);

    black.r = (f32)(0x82 - self->black[3].r) * k + (f32)self->black[3].r;
    black.g = (f32)(0x82 - self->black[3].g) * k + (f32)self->black[3].g;
    black.b = (f32)(0x82 - self->black[3].b) * k + (f32)self->black[3].b;
    black.a = 0;
    white.r = (f32)(0xb4 - self->white[3].r) * k + (f32)self->white[3].r;
    white.g = (f32)(0xb4 - self->white[3].g) * k + (f32)self->white[3].g;
    white.b = (f32)(0xb4 - self->white[3].b) * k + (f32)self->white[3].b;
    white.a = 255;
    self->setFileFrameColor(idx, black, white);

    black.r = (f32)(0xb4 - self->black[4].r) * k + (f32)self->black[4].r;
    black.g = (f32)(0xb4 - self->black[4].g) * k + (f32)self->black[4].g;
    black.b = (f32)(0xb4 - self->black[4].b) * k + (f32)self->black[4].b;
    black.a = 0;
    white.r = (f32)(0xb4 - self->white[4].r) * k + (f32)self->white[4].r;
    white.g = (f32)(0xb4 - self->white[4].g) * k + (f32)self->white[4].g;
    white.b = (f32)(0xb4 - self->white[4].b) * k + (f32)self->white[4].b;
    white.a = 255;
    self->setFileBackColor(idx, black, white);
}

extern "C" void fn_803BD5E0(u8* p, s32 idx) {
    FileMenuColors* self = (FileMenuColors*)p;
    ((J2DPicture*)self->screen->search(sTitle01[idx]))->setBlackWhite(JUtility::TColor(0, 0, 0, 0), JUtility::TColor(0x80, 0x80, 0x80, 0xff));
    self->setTitleFrameColor(idx, JUtility::TColor(0x82, 0x82, 0x82, 0), JUtility::TColor(0xb4, 0xb4, 0xb4, 0xff));
    self->setTitleBackColor(idx, JUtility::TColor(0x50, 0x50, 0x50, 0), JUtility::TColor(0x80, 0x80, 0x80, 0xff));
    self->setFileFrameColor(idx, JUtility::TColor(0x64, 0x64, 0x64, 0), JUtility::TColor(0x82, 0x82, 0x82, 0xff));
    self->setFileBackColor(idx, JUtility::TColor(0xb4, 0xb4, 0xb4, 0), JUtility::TColor(0xb4, 0xb4, 0xb4, 0xff));
}
// Finds the picture keyed by key[idx] on p+8 and sets its black/white colors.
static inline void setPictureBlackWhite(u8* p, const u64* key, s32 idx, Clr black, Clr white) {
    FsaVObj* r = (FsaVObj*)((J2DPane*)*(void**)(p + 8))->search(key[idx]);
    r->v76((u32*)&black, (u32*)&white);
}

#pragma opt_propagation on
extern "C" void fn_803BDD44(u8* p, s32 idx) {
    FileMenuColors* self = (FileMenuColors*)p;
    ((J2DPicture*)self->screen->search(sTitle01[idx]))->setBlackWhite(self->black[0], self->white[0]);
    self->setTitleFrameColor(idx, self->black[1], self->white[1]);
    self->setTitleBackColor(idx, self->black[2], self->white[2]);
    self->setFileFrameColor(idx, self->black[3], self->white[3]);
    self->setFileBackColor(idx, self->black[4], self->white[4]);
}
#include "Game/ItemBase.h"
extern "C" void* lbl_8053AB10;
extern "C" void fn_8013B490(void*);
#include "JSystem/JUtility/JUTVideo.h"
#include "JSystem/J2D/J2DScreen.h"
extern "C" void fn_8013B414(void*,f32*,s32);
extern "C" void fn_802F86CC(void*,void*,void*,s32,DrawRec*,f32,f32);
extern "C" const f32 lbl_8054347C,lbl_80543480,lbl_80543484,lbl_80543488,lbl_8054348C,lbl_80543490;
static inline void advanceMenuPulse(MenuSlots24* p) { p->pulseFrame++; }
struct MenuResourceLookup {
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void* find(u32, const char*);
};
static inline void* menuDrawResource(const char* name) {
    MenuResourceLookup* mgr=*(MenuResourceLookup**)(lbl_8053AAF8+0xa4);
    return mgr->find(0x534f4220,name);
}
#pragma opt_loop_invariants reset
#pragma opt_common_subs reset
#pragma opt_strength_reduction on
extern "C" void fn_803BE3D8(u8* p) {
    JGeometry::TVec3<f32> pos1, pos2, pos;
    (*(s16*)(p + 0xdc))++;
    if (*(s16*)(p + 0xdc) >= 0x36) *(s16*)(p + 0xdc) = 0;
    if (*(s32*)(p + 0xd0) != 0) {
        DrawRec rec1;
        DrawRec rec2;
        for (s32 i = 0; i < 8; i++) {
            {
                f32 width;
                J2DPane* pane = (J2DPane*)keyObj(*(void**)(p + 4), sWorldRightNames[i]);
                width = pane->mBounds.f.x - pane->mBounds.i.x;
                pane = (J2DPane*)keyObj(*(void**)(p + 4), sWorldRightNames[i]);
                pos1.x = lbl_8054347C * (width * lbl_80543480 + pane->mGlobalBounds.i.x) / (f32)(int)JUTVideo::getManager()->getFbWidth();
                pane = (J2DPane*)keyObj(*(void**)(p + 4), sWorldRightNames[i]);
                width = pane->mBounds.f.y - pane->mBounds.i.y;
                pane = (J2DPane*)keyObj(*(void**)(p + 4), sWorldRightNames[i]);
                pos1.y = lbl_80543484 * (lbl_80543488 + (width * lbl_80543480 + pane->mGlobalBounds.i.y)) / (f32)(int)JUTVideo::getManager()->getEfbHeight();
                pos1.z = 0.0f;
            }
            {
                f32 width;
                J2DPane* pane = (J2DPane*)keyObj(*(void**)(p + 4), sWorldLeftNames[i]);
                width = pane->mBounds.f.x - pane->mBounds.i.x;
                pane = (J2DPane*)keyObj(*(void**)(p + 4), sWorldLeftNames[i]);
                pos2.x = lbl_8054347C * (width * lbl_80543480 + pane->mGlobalBounds.i.x) / (f32)(int)JUTVideo::getManager()->getFbWidth();
                pane = (J2DPane*)keyObj(*(void**)(p + 4), sWorldLeftNames[i]);
                width = pane->mBounds.f.y - pane->mBounds.i.y;
                pane = (J2DPane*)keyObj(*(void**)(p + 4), sWorldLeftNames[i]);
                pos2.y = lbl_80543484 * (lbl_80543488 + (width * lbl_80543480 + pane->mGlobalBounds.i.y)) / (f32)(int)JUTVideo::getManager()->getEfbHeight();
                pos2.z = 0.0f;
            }
            rec1.b26 = 0;
            ((u8*)&rec1.w10)[0] = 0;
            ((u8*)&rec1.w10)[1] = 0;
            ((u8*)&rec1.w10)[2] = 0;
            ((u8*)&rec1.w10)[3] = ((u8*)keyObj(*(void**)(p + 4), sWorldRightNames[i]))[0xb2];
            ((u8*)&rec2.w10)[3] = ((u8*)keyObj(*(void**)(p + 4), sWorldLeftNames[i]))[0xb2];
            rec2.b26 = 0;
            f32 rect[4];
            rect[0] = 0.0f;
            rect[1] = 0.0f;
            rect[2] = lbl_8054347C;
            rect[3] = lbl_80543484;
            fn_8013B414(lbl_8053AB10, rect, 1);
            if (i == 6) {
                fn_802F86CC(*(void**)((u8*)lbl_8053AB10 + 0x20), &pos1, menuDrawResource("enemy_both2_sob.bin"), 0xab, &rec1, lbl_80543478, lbl_80543478);
                fn_802F86CC(*(void**)((u8*)lbl_8053AB10 + 0x20), &pos2, menuDrawResource("enemy_both2_sob.bin"), 0xab, &rec2, lbl_80543478, lbl_80543478);
            } else if (i == 7) {
                rec1.ids[7] = 12;
                rec2.ids[7] = 12;
                fn_802F86CC(*(void**)((u8*)lbl_8053AB10 + 0x20), &pos1, menuDrawResource("player_sob.bin"), 0x10, &rec1, lbl_80543478, lbl_80543478);
                fn_802F86CC(*(void**)((u8*)lbl_8053AB10 + 0x20), &pos2, menuDrawResource("player_sob.bin"), 0x10, &rec2, lbl_80543478, lbl_80543478);
            } else {
                s32 id = sBossIcons[i] + 8;
                fn_802F86CC(*(void**)((u8*)lbl_8053AB10 + 0x20), &pos1, menuDrawResource("enemy_gc_sob.bin"), id, &rec1, lbl_80543478, lbl_80543478);
                id = sBossIcons[i] + 8;
                fn_802F86CC(*(void**)((u8*)lbl_8053AB10 + 0x20), &pos2, menuDrawResource("enemy_gc_sob.bin"), id, &rec2, lbl_80543478, lbl_80543478);
            }
        }
    } else {
        for (s32 i = 0; i < 8; i++) {
            if (i < 7 && *(s32*)(p + 0xb8 + i * 4) != 0) {
                DrawRec rec;
                rec.b26 = 0;
                ((u8*)&rec.w10)[3] = ((u8*)keyObj(*(void**)(p + 4), sWorldNames[i]))[0xb2];
                if (i == 6) {
                    {
                        f32 width;
                        J2DPane* pane = (J2DPane*)keyObj(*(void**)(p + 4), sWorldNames[i]);
                        width = pane->mBounds.f.x - pane->mBounds.i.x;
                        pane = (J2DPane*)keyObj(*(void**)(p + 4), sWorldNames[i]);
                        pos.x = lbl_80543458 + lbl_8054347C * (width * lbl_80543480 + pane->mGlobalBounds.i.x) / (f32)(int)JUTVideo::getManager()->getFbWidth();
                        pane = (J2DPane*)keyObj(*(void**)(p + 4), sWorldNames[i]);
                        width = pane->mBounds.f.y - pane->mBounds.i.y;
                        pane = (J2DPane*)keyObj(*(void**)(p + 4), sWorldNames[i]);
                        pos.y = lbl_80543484 * (lbl_8054348C + (width * lbl_80543480 + pane->mGlobalBounds.i.y)) / (f32)(int)JUTVideo::getManager()->getEfbHeight();
                        pos.z = lbl_80543458;
                    }
                    f32 rect[4];
                    rect[0] = lbl_80543458;
                    rect[1] = lbl_80543458;
                    rect[2] = lbl_8054347C;
                    rect[3] = lbl_80543484;
                    fn_8013B414(lbl_8053AB10, rect, 1);
                    s32 id = (*(s16*)(p + 0xdc) % 27) / 9 + 0x21b;
                    fn_802F86CC(*(void**)((u8*)lbl_8053AB10 + 0x20), &pos, menuDrawResource("enemy_gc_sob.bin"), id, &rec, lbl_80543478, lbl_80543478);
                } else {
                    {
                        f32 width;
                        J2DPane* pane = (J2DPane*)keyObj(*(void**)(p + 4), sWorldNames[i]);
                        width = pane->mBounds.f.x - pane->mBounds.i.x;
                        pane = (J2DPane*)keyObj(*(void**)(p + 4), sWorldNames[i]);
                        pos.x = lbl_80543458 + lbl_8054347C * (width * lbl_80543480 + pane->mGlobalBounds.i.x) / (f32)(int)JUTVideo::getManager()->getFbWidth();
                        pane = (J2DPane*)keyObj(*(void**)(p + 4), sWorldNames[i]);
                        width = pane->mBounds.f.y - pane->mBounds.i.y;
                        pane = (J2DPane*)keyObj(*(void**)(p + 4), sWorldNames[i]);
                        pos.y = lbl_80543484 * (lbl_80543490 + (width * lbl_80543480 + pane->mGlobalBounds.i.y)) / (f32)(int)JUTVideo::getManager()->getEfbHeight();
                        pos.z = lbl_80543458;
                    }
                    f32 rect[4];
                    rect[0] = lbl_80543458;
                    rect[1] = lbl_80543458;
                    rect[2] = lbl_8054347C;
                    rect[3] = lbl_80543484;
                    fn_8013B414(lbl_8053AB10, rect, 1);
                    s32 id = *(s16*)(p + 0xdc) / 9 + sBossIcons[i];
                    fn_802F86CC(*(void**)((u8*)lbl_8053AB10 + 0x20), &pos, menuDrawResource("enemy_gc_sob.bin"), id, &rec, lbl_80543478, lbl_80543478);
                }
            }
        }
    }
    fn_8013B490(lbl_8053AB10);
}
#pragma opt_strength_reduction reset

#pragma opt_propagation off
extern "C" void fn_803BF004(char* pc) {
    u8* p = (u8*)pc;
    u8* base;
    u8* selected;
    s32 idx;
    f32 d;
    u8* o;

    base = (u8*)lbl_804765D0;
    {
        f32 zero = 0.0f;
        *(s16*)(*(u8**)(p + 0x20) + 0x20) = 0;
        *(s16*)(*(u8**)(p + 0x20) + 0x26) = 0;

        idx = *(s32*)(p + 0xa4);
        f32 first = *(f32*)(*(u8**)(p + 0x38) + 0xc);
        f32 second = *(f32*)(menuSlot((char*)p, idx) + 0xc);
        d = first - second;
        PaneState_MoveFromCenter((void*)menuSlot((char*)p, idx), zero, d);
    }
    {
        u8* q = p;
        q += *(s32*)(p + 0xa4) * 4;
        *(s16*)(*(u8**)(q + 0x38) + 0x22) = 0;
        q = p;
        q += *(s32*)(p + 0xa4) * 4;
        *(s16*)(*(u8**)(q + 0x38) + 0x26) = 0;
    }
    o = menuSlot((char*)p, *(s32*)(p + 0xa4));
    {
        void* sub = *(void**)(o + 4);
        ((PaneVirtVt*)sub)->v9(o[0x28]);
    }

    idx = *(s32*)(p + 0xa4);
    {
        const u64* key = (const u64*)(base + 0x780);
        J2DPane* screen = *(J2DPane**)(p + 8);
        fn_804023D0(*(void**)((selected = p + idx * 4) + 0x38), screen->search(key[idx]), p[0x125]);
    }
    {
        const u64* key = (const u64*)(base + 0x768);
        fn_804023D0(*(void**)(selected + 0x38), ((J2DPane*)*(void**)(p + 8))->search(key[idx]), p[0x126]);
    }
    {
        const u64* key = (const u64*)(base + 0x750);
        fn_804023D0(*(void**)(selected + 0x38), ((J2DPane*)*(void**)(p + 8))->search(key[idx]), p[0x127]);
    }
    {
        const u64* key = (const u64*)(base + 0x6c8);
        fn_804023D0(*(void**)(selected + 0x38), ((J2DPane*)*(void**)(p + 8))->search(key[idx]), p[0x128]);
    }
    {
        const u64* key = (const u64*)(base + 0x6b0);
        fn_804023D0(*(void**)(selected + 0x38), ((J2DPane*)*(void**)(p + 8))->search(key[idx]), p[0x129]);
    }
    {
        const u64* key = (const u64*)(base + 0x698);
        fn_804023D0(*(void**)(selected + 0x38), ((J2DPane*)*(void**)(p + 8))->search(key[idx]), p[0x12a]);
    }
    {
        const u64* key = (const u64*)(base + 0x680);
        fn_804023D0(*(void**)(selected + 0x38), ((J2DPane*)*(void**)(p + 8))->search(key[idx]), p[0x12b]);
    }
    {
        const u64* key = (const u64*)(base + 0x668);
        fn_804023D0(*(void**)(selected + 0x38), ((J2DPane*)*(void**)(p + 8))->search(key[idx]), p[0x12c]);
    }
    {
        const u64* key = (const u64*)(base + 0x650);
        fn_804023D0(*(void**)(selected + 0x38), ((J2DPane*)*(void**)(p + 8))->search(key[idx]), p[0x12d]);
    }
    {
        const u64* key = (const u64*)(base + 0x638);
        fn_804023D0(*(void**)(selected + 0x38), ((J2DPane*)*(void**)(p + 8))->search(key[idx]), p[0x12e]);
    }
    {
        const u64* key = (const u64*)(base + 0x620);
        fn_804023D0(*(void**)(selected + 0x38), ((J2DPane*)*(void**)(p + 8))->search(key[idx]), p[0x12f]);
    }
    {
        const u64* key = (const u64*)(base + 0x608);
        fn_804023D0(*(void**)(selected + 0x38), ((J2DPane*)*(void**)(p + 8))->search(key[idx]), p[0x130]);
    }
    {
        const u64* key = (const u64*)(base + 0x5f0);
        J2DPane* screen = *(J2DPane**)(p + 8);
        fn_804023D0(*(void**)(selected + 0x38), screen->search(key[idx]), p[0x131]);
    }

    *(s16*)(p + 0xd8) = 0;
    *(s16*)(p + 0xda) = 0;
    p[0x112] = p[0x110];
    p[0x110] = 0x23;
    fn_80458880(lbl_8053AF80, 0x62, -1);
}
#pragma opt_propagation reset
extern "C" void fn_803BF3BC(u8* this_) {
    *(u8*)(*(u8**)(*(u8**)(this_ + 0x20) + 4) + 0xb0) = 1;
    PaneState_MoveFromCenter(*(void**)(this_ + 0x50), -300.0f, 0.0f);
    *(s16*)(*(u8**)(this_ + 0x50) + 0x20) = 0;
    ((J2DPane*)*(void**)(*(u8**)(this_ + 0x50) + 4))->setAlpha(0);
    fn_804023D0(*(void**)(this_ + 0x50), ((J2DPane*)*(void**)(this_ + 8))->search(0x50666375723031ULL), *(u8*)(*(u8**)(this_ + 0x50) + 0x28));
    fn_804023D0(*(void**)(this_ + 0x50), ((J2DPane*)*(void**)(this_ + 8))->search(0x50666375723032ULL), *(u8*)(*(u8**)(this_ + 0x50) + 0x28));
    fn_804023D0(*(void**)(this_ + 0x50), ((J2DPane*)*(void**)(this_ + 8))->search(0x50666375723033ULL), *(u8*)(*(u8**)(this_ + 0x50) + 0x28));
    fn_804023D0(*(void**)(this_ + 0x50), ((J2DPane*)*(void**)(this_ + 8))->search(0x50666375723034ULL), *(u8*)(*(u8**)(this_ + 0x50) + 0x28));

    if (this_[0x115] & (u8)(1 << *(s32*)(this_ + 0xa4))) {
        *(s16*)(*(u8**)(this_ + 0x20) + 0x20) = 0;
        *(s16*)(*(u8**)(this_ + 0x20) + 0x26) = 0;
    } else {
        *(s16*)(*(u8**)(this_ + 0x14) + 0x20) = 0;
        *(s16*)(*(u8**)(this_ + 0x14) + 0x26) = 0;
        *(s16*)(*(u8**)(this_ + 0x18) + 0x20) = 0;
        *(s16*)(*(u8**)(this_ + 0x18) + 0x26) = 0;
        *(s16*)(*(u8**)(this_ + 0x1c) + 0x20) = 0;
        *(s16*)(*(u8**)(this_ + 0x1c) + 0x26) = 0;
        PaneState_MoveFromCenter(*(void**)(this_ + 0x20), 600.0f, 0.0f);
        *(s16*)(*(u8**)(this_ + 0x20) + 0x20) = 0;
        ((J2DPane*)*(void**)(*(u8**)(this_ + 0x20) + 4))->setAlpha(0);
        setKeyedAt(this_, 4, 0x20, (u8*)lbl_80476938, 9, 0x196);
        *(s16*)(*(u8**)(this_ + 0x20) + 0x26) = 0;
    }
    ((J2DPane*)*(void**)(*(u8**)(this_ + 0x34) + 4))->setAlpha(0);
    fn_804023D0(*(void**)(this_ + 0x34), ((J2DPane*)*(void**)(this_ + 8))->search(0x5061636375723031ULL), *(u8*)(*(u8**)(this_ + 0x34) + 0x28));
    *(s16*)(*(u8**)(this_ + 0x34) + 0x26) = 0;
    *(s16*)(*(u8**)(this_ + 0x24) + 0x22) = 0;
    *(s16*)(*(u8**)(this_ + 0x24) + 0x26) = 0;
    *(s16*)(*(u8**)(this_ + 0x28) + 0x22) = 0;
    *(s16*)(*(u8**)(this_ + 0x28) + 0x26) = 0;
    *(s16*)(this_ + 0xd8) = 0;
    *(s16*)(this_ + 0xda) = 0;
    this_[0x112] = this_[0x110];
    this_[0x110] = 0x22;
}
#pragma opt_lifetimes reset
extern "C" void fn_803BF698(u8* this_) {
    u32 state;

    fn_803CE4CC((char*)this_);
    state = 0x117;
    if (lbl_8053AAF8[0x7f] != 0) {
        state = 0x116;
    }
    *(u32*)(this_ + 0x84) = state;
    FormatMessageAndMeasure(getStringPtr__10J2DTextBoxCFv(((J2DPane*)*(void**)(this_ + 8))->search(0x5466743031ULL)), *(s32*)(this_ + 0x84), 0, 0, 0);
    if (*(u32*)(this_ + 0x84) == 0x60 || *(u32*)(this_ + 0x84) == 0x64) {
        *(s32*)(this_ + 0xb0) = 0x5a;
    }
    PaneState_MoveFromCenter(*(void**)(this_ + 0x50), lbl_80543494, lbl_80543458);
    *(u16*)(*(u8**)(this_ + 0x50) + 0x20) = 0;
    ((J2DPane*)*(void**)(*(u8**)(this_ + 0x50) + 4))->setAlpha(0);
    fn_804023D0(*(void**)(this_ + 0x50), ((J2DPane*)*(void**)(this_ + 8))->search(0x50666375723031ULL), *(u8*)(*(u8**)(this_ + 0x50) + 0x28));
    fn_804023D0(*(void**)(this_ + 0x50), ((J2DPane*)*(void**)(this_ + 8))->search(0x50666375723032ULL), *(u8*)(*(u8**)(this_ + 0x50) + 0x28));
    fn_804023D0(*(void**)(this_ + 0x50), ((J2DPane*)*(void**)(this_ + 8))->search(0x50666375723033ULL), *(u8*)(*(u8**)(this_ + 0x50) + 0x28));
    fn_804023D0(*(void**)(this_ + 0x50), ((J2DPane*)*(void**)(this_ + 8))->search(0x50666375723034ULL), *(u8*)(*(u8**)(this_ + 0x50) + 0x28));
    *(u16*)(*(u8**)(this_ + 0x38) + 0x20) = 0;
    *(u16*)(*(u8**)(this_ + 0x38) + 0x22) = 0;
    *(u16*)(*(u8**)(this_ + 0x38) + 0x26) = 0;
    *(u16*)(*(u8**)(this_ + 0x44) + 0x20) = 0;
    *(u16*)(*(u8**)(this_ + 0x44) + 0x22) = 0;
    *(u16*)(*(u8**)(this_ + 0x44) + 0x26) = 0;
    *(u16*)(*(u8**)(this_ + 0x3c) + 0x20) = 0;
    *(u16*)(*(u8**)(this_ + 0x3c) + 0x22) = 0;
    *(u16*)(*(u8**)(this_ + 0x3c) + 0x26) = 0;
    *(u16*)(*(u8**)(this_ + 0x48) + 0x20) = 0;
    *(u16*)(*(u8**)(this_ + 0x48) + 0x22) = 0;
    *(u16*)(*(u8**)(this_ + 0x48) + 0x26) = 0;
    *(u16*)(*(u8**)(this_ + 0x40) + 0x20) = 0;
    *(u16*)(*(u8**)(this_ + 0x40) + 0x22) = 0;
    *(u16*)(*(u8**)(this_ + 0x40) + 0x26) = 0;
    *(u16*)(*(u8**)(this_ + 0x4c) + 0x20) = 0;
    *(u16*)(*(u8**)(this_ + 0x4c) + 0x22) = 0;
    *(u16*)(*(u8**)(this_ + 0x4c) + 0x26) = 0;
    ((J2DPane*)*(void**)(*(u8**)(this_ + 0x34) + 4))->setAlpha(0);
    fn_804023D0(*(void**)(this_ + 0x34), ((J2DPane*)*(void**)(this_ + 8))->search(0x5061636375723031ULL), *(u8*)(*(u8**)(this_ + 0x34) + 0x28));
    if (this_[0x115] & (u8)(1 << *(s32*)(this_+0xa4))) {
        *(u16*)(*(u8**)(this_+0x20)+0x20)=0;
        *(u16*)(*(u8**)(this_+0x20)+0x26)=0;
    } else {
    *(u16*)(*(u8**)(this_ + 0x14) + 0x20) = 0;
    *(u16*)(*(u8**)(this_ + 0x14) + 0x26) = 0;
    *(u16*)(*(u8**)(this_ + 0x18) + 0x20) = 0;
    *(u16*)(*(u8**)(this_ + 0x18) + 0x26) = 0;
    *(u16*)(*(u8**)(this_ + 0x1c) + 0x20) = 0;
    *(u16*)(*(u8**)(this_ + 0x1c) + 0x26) = 0;
    }
    *(u16*)(*(u8**)(this_ + 0x24) + 0x22) = 0;
    *(u16*)(*(u8**)(this_ + 0x24) + 0x26) = 0;
    *(u16*)(*(u8**)(this_ + 0x28) + 0x22) = 0;
    *(u16*)(*(u8**)(this_ + 0x28) + 0x26) = 0;
    *(u16*)(this_ + 0xd8) = 0;
    *(u16*)(this_ + 0xda) = 0;
    this_[0x112] = this_[0x110];
    this_[0x110] = 0x27;
}

static inline int menuWidthPair(const u8* p) {
    return *(const s16*)(p + 0x1e4) + *(const s16*)(p + 0x1e2);
}

#pragma opt_propagation off
static inline s16 menuWidthSum(const u8* p) {
    int a = *(const s16*)(p + 0x1e2);
    int b = *(const s16*)(p + 0x1e4);
    int c = *(const s16*)(p + 0x1e0);
    return c + (b + a);
}
#pragma opt_propagation reset

static inline void bindMenuNine(u8* p, const u8* tbl) {
    int i;
    const u64* keys;
    i = 0;
    keys = (const u64*)(tbl + 0x368);
    for (; i < 9; ++i, ++keys) {
        void* pane = ((J2DPane*)*(void**)(p + 4))->search(*keys);
        fn_804023D0(*(void**)(p + 0x20), pane, p[i + 0x196]);
    }
}

static inline void bindMenuKeys(u8* p) {
    const u64* keys;
    int i;
    i = 0;
    keys = lbl_80476938;
    for (; i < 9; ++i, ++keys) {
        void* pane = ((J2DPane*)*(void**)(p + 4))->search(*keys);
        fn_804023D0(*(void**)(p + 0x20), pane, p[i + 0x196]);
    }
}

#pragma opt_strength_reduction off
extern "C" void fn_803BF9C4(u8* p) {
    u8* tbl = (u8*)lbl_804765D0;
    u8* q;
    s32 i;
    int k;
    const u64* keys;
    u8* o;
    void* r;
    void* obj;

    *(u8*)(*(u8**)(*(u8**)(p + 0x20) + 4) + 0xb0) = 1;
    *(u8*)(*(u8**)(*(u8**)(p + 0x34) + 4) + 0xb0) = 1;
    obj = *(void**)(*(u8**)(p + 0x50) + 4);
    ((Obj9*)obj)->v9(0);
    fn_804023D0(*(void**)(p + 0x50), ((J2DPane*)*(void**)(p+8))->search(0x50666375723031ULL), (*(u8**)(p + 0x50))[0x28]);
    fn_804023D0(*(void**)(p + 0x50), ((J2DPane*)*(void**)(p+8))->search(0x50666375723032ULL), (*(u8**)(p + 0x50))[0x28]);
    fn_804023D0(*(void**)(p + 0x50), ((J2DPane*)*(void**)(p+8))->search(0x50666375723033ULL), (*(u8**)(p + 0x50))[0x28]);
    fn_804023D0(*(void**)(p + 0x50), ((J2DPane*)*(void**)(p+8))->search(0x50666375723034ULL), (*(u8**)(p + 0x50))[0x28]);

    ((J2DPicture*)((J2DPane*)*(void**)(p+8))->search(0x50636f70623031ULL))->setBlackWhite(*(JUtility::TColor*)(p+0xe4),*(JUtility::TColor*)(p+0xe0));
    ((J2DPicture*)((J2DPane*)*(void**)(p+8))->search(0x50636f70623032ULL))->setBlackWhite(*(JUtility::TColor*)(p+0xe4),*(JUtility::TColor*)(p+0xe0));
    ((J2DPicture*)((J2DPane*)*(void**)(p+8))->search(0x5064656c623031ULL))->setBlackWhite(*(JUtility::TColor*)(p+0xe4),*(JUtility::TColor*)(p+0xe0));
    ((J2DPicture*)((J2DPane*)*(void**)(p+8))->search(0x5064656c623032ULL))->setBlackWhite(*(JUtility::TColor*)(p+0xe4),*(JUtility::TColor*)(p+0xe0));

    *(s16*)(*(u8**)(p + 0x38) + 0x20) = 0;
    *(s16*)(*(u8**)(p + 0x38) + 0x22) = 0;
    *(s16*)(*(u8**)(p + 0x38) + 0x26) = 0;
    *(s16*)(*(u8**)(p + 0x44) + 0x20) = 0;
    *(s16*)(*(u8**)(p + 0x44) + 0x22) = 0;
    *(s16*)(*(u8**)(p + 0x44) + 0x26) = 0;
    *(s16*)(*(u8**)(p + 0x3c) + 0x20) = 0;
    *(s16*)(*(u8**)(p + 0x3c) + 0x22) = 0;
    *(s16*)(*(u8**)(p + 0x3c) + 0x26) = 0;
    *(s16*)(*(u8**)(p + 0x48) + 0x20) = 0;
    *(s16*)(*(u8**)(p + 0x48) + 0x22) = 0;
    *(s16*)(*(u8**)(p + 0x48) + 0x26) = 0;
    *(s16*)(*(u8**)(p + 0x40) + 0x20) = 0;
    *(s16*)(*(u8**)(p + 0x40) + 0x22) = 0;
    *(s16*)(*(u8**)(p + 0x40) + 0x26) = 0;
    *(s16*)(*(u8**)(p + 0x4c) + 0x20) = 0;
    *(s16*)(*(u8**)(p + 0x4c) + 0x22) = 0;
    *(s16*)(*(u8**)(p + 0x4c) + 0x26) = 0;

    PaneState_MoveFromCenter(*(void**)(p + 0x20), 1.0f, 0.0f);
    *(s16*)(*(u8**)(p + 0x20) + 0x20) = 0;
    obj = *(void**)(*(u8**)(p + 0x20) + 4);
    ((Obj9*)obj)->v9(*(u8*)(*(u8**)(p + 0x20) + 0x28));

    bindMenuNine(p, tbl);
    *(s16*)(*(u8**)(p + 0x20) + 0x26) = 0;
    obj = *(void**)(*(u8**)(p + 0x34) + 4);
    ((Obj9*)obj)->v9(0);
    fn_804023D0(*(void**)(p + 0x34), ((J2DPane*)*(void**)(p+8))->search(0x5061636375723031ULL), (*(u8**)(p + 0x34))[0x28]);
    *(s16*)(*(u8**)(p + 0x34) + 0x26) = 0;

    q = p;
    for (i = 0; i < 4; i++) {
        *(u8*)(*(u8**)(*(u8**)(q + 0x24) + 4) + 0xb0) = 1;
        PaneState_MoveFromCenter(*(void**)(q + 0x24), 0.0f, 100.0f);
        *(s16*)(*(u8**)(q + 0x24) + 0x22) = 0;
        obj = *(void**)(*(u8**)(q + 0x24) + 4);
        ((Obj9*)obj)->v9(0);
        *(s16*)(*(u8**)(q + 0x24) + 0x26) = k = 0;
        switch (i) {
        case 0:
            keys = (const u64*)(tbl + 0x7f8);
            for (; k < 4; k++, keys++) {
                obj = *(void**)(p + 8);
                r = ((J2DPane*)obj)->search(*keys);
                fn_804023D0(*(void**)(q + 0x24), r, p[k + 0x19f]);
            }
            break;
        case 1:
            keys = (const u64*)(tbl + 0x7d8);
            for (; k < 4; k++, keys++) {
                obj = *(void**)(p + 8);
                r = ((J2DPane*)obj)->search(*keys);
                fn_804023D0(*(void**)(q + 0x24), r, p[k + 0x19f]);
            }
            break;
        case 2:
            keys = (const u64*)(tbl + 0x7b8);
            for (; k < 4; k++, keys++) {
                obj = *(void**)(p + 8);
                r = ((J2DPane*)obj)->search(*keys);
                fn_804023D0(*(void**)(q + 0x24), r, p[k + 0x19f]);
            }
            break;
        case 3:
            keys = (const u64*)(tbl + 0x798);
            for (; k < 4; k++, keys++) {
                obj = *(void**)(p + 8);
                r = ((J2DPane*)obj)->search(*keys);
                fn_804023D0(*(void**)(q + 0x24), r, p[k + 0x19f]);
            }
            break;
        }
        q += 4;
    }

    FormatMessageAndMeasure(getStringPtr__10J2DTextBoxCFv(((J2DPane*)*(void**)(p+8))->search(0x547374723031ULL)), 0x11e, 0, 0, 0);
    FormatMessageAndMeasure(getStringPtr__10J2DTextBoxCFv(((J2DPane*)*(void**)(p+8))->search(0x54636f703031ULL)), 0x11f, 0, 0, 0);

    {
        const s16* widths = (const s16*)(lbl_8050DB0C + 0x1e0);
        s16 sum = widths[1] + (widths[0] + widths[2]);
        *(s16*)(p + 0xd8) = *(s16*)(lbl_8050DB0C + 0x1e6);
        if (*(s16*)(p + 0xd8) < sum) {
            *(s16*)(p + 0xd8) = sum;
        }
    }
    *(s16*)(p + 0xda) = 0;
    p[0x112] = p[0x110];
    p[0x110] = 0x20;
}
#pragma opt_strength_reduction reset
extern "C" void fn_803C0018(char* p) {
    s32 state = 0x117;
    if (lbl_8053AAF8[0x7f] != 0) {
        state = 0x116;
    }
    *(s32*)(p + 0x84) = state;
    FormatMessageAndMeasure(getStringPtr__10J2DTextBoxCFv(((J2DPane*)*(void**)(p + 8))->search(0x5466743031ULL)), *(s32*)(p + 0x84), 0, 0, 0);
    if (*(u32*)(p + 0x84) == 0x60 || *(u32*)(p + 0x84) == 0x64) {
        *(s32*)(p + 0xb0) = 0x5a;
    }
    ((J2DPane*)*(void**)(*(u8**)(p + 0x50) + 4))->setAlpha(0);
    fn_804023D0(*(void**)(p + 0x50), ((J2DPane*)*(void**)(p + 8))->search(0x50666375723031ULL), *(u8*)(*(u8**)(p + 0x50) + 0x28));
    fn_804023D0(*(void**)(p + 0x50), ((J2DPane*)*(void**)(p + 8))->search(0x50666375723032ULL), *(u8*)(*(u8**)(p + 0x50) + 0x28));
    fn_804023D0(*(void**)(p + 0x50), ((J2DPane*)*(void**)(p + 8))->search(0x50666375723033ULL), *(u8*)(*(u8**)(p + 0x50) + 0x28));
    fn_804023D0(*(void**)(p + 0x50), ((J2DPane*)*(void**)(p + 8))->search(0x50666375723034ULL), *(u8*)(*(u8**)(p + 0x50) + 0x28));
    *(s16*)(*(u8**)(p + 0x38) + 0x20) = 0;
    *(s16*)(*(u8**)(p + 0x38) + 0x22) = 0;
    *(s16*)(*(u8**)(p + 0x38) + 0x26) = 0;
    *(s16*)(*(u8**)(p + 0x44) + 0x20) = 0;
    *(s16*)(*(u8**)(p + 0x44) + 0x22) = 0;
    *(s16*)(*(u8**)(p + 0x44) + 0x26) = 0;
    *(s16*)(*(u8**)(p + 0x3c) + 0x20) = 0;
    *(s16*)(*(u8**)(p + 0x3c) + 0x22) = 0;
    *(s16*)(*(u8**)(p + 0x3c) + 0x26) = 0;
    *(s16*)(*(u8**)(p + 0x48) + 0x20) = 0;
    *(s16*)(*(u8**)(p + 0x48) + 0x22) = 0;
    *(s16*)(*(u8**)(p + 0x48) + 0x26) = 0;
    *(s16*)(*(u8**)(p + 0x40) + 0x20) = 0;
    *(s16*)(*(u8**)(p + 0x40) + 0x22) = 0;
    *(s16*)(*(u8**)(p + 0x40) + 0x26) = 0;
    *(s16*)(*(u8**)(p + 0x4c) + 0x20) = 0;
    *(s16*)(*(u8**)(p + 0x4c) + 0x22) = 0;
    *(s16*)(*(u8**)(p + 0x4c) + 0x26) = 0;
    ((J2DPane*)*(void**)(*(u8**)(p + 0x34) + 4))->setAlpha(0);
    fn_804023D0(*(void**)(p + 0x34), ((J2DPane*)*(void**)(p + 8))->search(0x5061636375723031ULL), *(u8*)(*(u8**)(p + 0x34) + 0x28));
    *(s16*)(*(u8**)(p + 0x14) + 0x20) = 0;
    *(s16*)(*(u8**)(p + 0x14) + 0x26) = 0;
    *(s16*)(*(u8**)(p + 0x18) + 0x20) = 0;
    *(s16*)(*(u8**)(p + 0x18) + 0x26) = 0;
    *(s16*)(*(u8**)(p + 0x1c) + 0x20) = 0;
    *(s16*)(*(u8**)(p + 0x1c) + 0x26) = 0;
    *(s16*)(p + 0xd8) = 0;
    *(s16*)(p + 0xda) = 0;
    p[0x112] = p[0x110];
    p[0x110] = 0x1d;
}

extern "C" void fn_803C02CC(u8* p) {
    s32 state = 0x117;
    if (lbl_8053AAF8[0x7f] != 0) {
        state = 0x116;
    }
    *(s32*)(p + 0x84) = state;
    FormatMessageAndMeasure(getStringPtr__10J2DTextBoxCFv(((J2DPane*)*(void**)(p + 8))->search(0x5466743031ULL)), *(s32*)(p + 0x84), 0, 0, 0);
    if (*(u32*)(p + 0x84) == 0x60 || *(u32*)(p + 0x84) == 0x64) {
        *(s32*)(p + 0xb0) = 0x5a;
    }
    ((J2DPane*)*(void**)(*(u8**)(p + 0x50) + 4))->setAlpha(0);
    fn_804023D0(*(void**)(p + 0x50), ((J2DPane*)*(void**)(p + 8))->search(0x50666375723031ULL), *(u8*)(*(u8**)(p + 0x50) + 0x28));
    fn_804023D0(*(void**)(p + 0x50), ((J2DPane*)*(void**)(p + 8))->search(0x50666375723032ULL), *(u8*)(*(u8**)(p + 0x50) + 0x28));
    fn_804023D0(*(void**)(p + 0x50), ((J2DPane*)*(void**)(p + 8))->search(0x50666375723033ULL), *(u8*)(*(u8**)(p + 0x50) + 0x28));
    fn_804023D0(*(void**)(p + 0x50), ((J2DPane*)*(void**)(p + 8))->search(0x50666375723034ULL), *(u8*)(*(u8**)(p + 0x50) + 0x28));
    *(s16*)(*(u8**)(p + 0x38) + 0x20) = 0;
    *(s16*)(*(u8**)(p + 0x38) + 0x22) = 0;
    *(s16*)(*(u8**)(p + 0x38) + 0x26) = 0;
    *(s16*)(*(u8**)(p + 0x44) + 0x20) = 0;
    *(s16*)(*(u8**)(p + 0x44) + 0x22) = 0;
    *(s16*)(*(u8**)(p + 0x44) + 0x26) = 0;
    *(s16*)(*(u8**)(p + 0x3c) + 0x20) = 0;
    *(s16*)(*(u8**)(p + 0x3c) + 0x22) = 0;
    *(s16*)(*(u8**)(p + 0x3c) + 0x26) = 0;
    *(s16*)(*(u8**)(p + 0x48) + 0x20) = 0;
    *(s16*)(*(u8**)(p + 0x48) + 0x22) = 0;
    *(s16*)(*(u8**)(p + 0x48) + 0x26) = 0;
    *(s16*)(*(u8**)(p + 0x40) + 0x20) = 0;
    *(s16*)(*(u8**)(p + 0x40) + 0x22) = 0;
    *(s16*)(*(u8**)(p + 0x40) + 0x26) = 0;
    *(s16*)(*(u8**)(p + 0x4c) + 0x20) = 0;
    *(s16*)(*(u8**)(p + 0x4c) + 0x22) = 0;
    *(s16*)(*(u8**)(p + 0x4c) + 0x26) = 0;
    ((J2DPane*)*(void**)(*(u8**)(p + 0x34) + 4))->setAlpha(0);
    fn_804023D0(*(void**)(p + 0x34), ((J2DPane*)*(void**)(p + 8))->search(0x5061636375723031ULL), *(u8*)(*(u8**)(p + 0x34) + 0x28));
    if (p[0x115] & (u8)(1 << *(s32*)(p + 0xa0))) {
        *(s16*)(*(u8**)(p + 0x20) + 0x20) = 0;
        *(s16*)(*(u8**)(p + 0x20) + 0x26) = 0;
    } else {
        *(s16*)(*(u8**)(p + 0x14) + 0x20) = 0;
        *(s16*)(*(u8**)(p + 0x14) + 0x26) = 0;
        *(s16*)(*(u8**)(p + 0x18) + 0x20) = 0;
        *(s16*)(*(u8**)(p + 0x18) + 0x26) = 0;
        *(s16*)(*(u8**)(p + 0x1c) + 0x20) = 0;
        *(s16*)(*(u8**)(p + 0x1c) + 0x26) = 0;
    }
    *(s16*)(*(u8**)(p + 0x24) + 0x22) = 0;
    *(s16*)(*(u8**)(p + 0x24) + 0x26) = 0;
    *(s16*)(*(u8**)(p + 0x28) + 0x22) = 0;
    *(s16*)(*(u8**)(p + 0x28) + 0x26) = 0;
    *(s16*)(p + 0xd8) = 0;
    *(s16*)(p + 0xda) = 0;
    p[0x112] = p[0x110];
    p[0x110] = 0x1c;
}

extern "C" void fn_803C05D8(u8* p) {
    s32 i;
    s32 j;
    u32* q;

    for (i = 0; i < 8; i++) {
        if (fn_803B90E4(*(u32*)(p + 0xa0), i)) {
            ((J2DPane*)*(void**)(p + 4))->search(((u64*)lbl_80476980)[i + 2])->hide();
        } else {
            ((J2DPane*)*(void**)(p + 4))->search(((u64*)lbl_80476980)[i + 2])->show();
        }
    }

    *(u32*)(p + 0xa8) = *(u32*)(p + 0xa0);
    q = (u32*)p;
    for (j = 0; j < 8; j++) {
        q[0x2e] = fn_803B8CAC(*(u32*)(p + 0xa0), j);
        q++;
    }

    ((J2DPane*)*(void**)(*(u8**)(p + 0x50) + 4))->setAlpha(0);
    fn_804023D0(*(void**)(p + 0x50), ((J2DPane*)*(void**)(p + 8))->search(0x50666375723031ULL), *(u8*)(*(u8**)(p + 0x50) + 0x28));
    fn_804023D0(*(void**)(p + 0x50), ((J2DPane*)*(void**)(p + 8))->search(0x50666375723032ULL), *(u8*)(*(u8**)(p + 0x50) + 0x28));
    fn_804023D0(*(void**)(p + 0x50), ((J2DPane*)*(void**)(p + 8))->search(0x50666375723033ULL), *(u8*)(*(u8**)(p + 0x50) + 0x28));
    fn_804023D0(*(void**)(p + 0x50), ((J2DPane*)*(void**)(p + 8))->search(0x50666375723034ULL), *(u8*)(*(u8**)(p + 0x50) + 0x28));
    *(s16*)(*(u8**)(p + 0x38) + 0x20) = 0;
    *(s16*)(*(u8**)(p + 0x38) + 0x22) = 0;
    *(s16*)(*(u8**)(p + 0x38) + 0x26) = 0;
    *(s16*)(*(u8**)(p + 0x44) + 0x20) = 0;
    *(s16*)(*(u8**)(p + 0x44) + 0x22) = 0;
    *(s16*)(*(u8**)(p + 0x44) + 0x26) = 0;
    *(s16*)(*(u8**)(p + 0x3c) + 0x20) = 0;
    *(s16*)(*(u8**)(p + 0x3c) + 0x22) = 0;
    *(s16*)(*(u8**)(p + 0x3c) + 0x26) = 0;
    *(s16*)(*(u8**)(p + 0x48) + 0x20) = 0;
    *(s16*)(*(u8**)(p + 0x48) + 0x22) = 0;
    *(s16*)(*(u8**)(p + 0x48) + 0x26) = 0;
    *(s16*)(*(u8**)(p + 0x40) + 0x20) = 0;
    *(s16*)(*(u8**)(p + 0x40) + 0x22) = 0;
    *(s16*)(*(u8**)(p + 0x40) + 0x26) = 0;
    *(s16*)(*(u8**)(p + 0x4c) + 0x20) = 0;
    *(s16*)(*(u8**)(p + 0x4c) + 0x22) = 0;
    *(s16*)(*(u8**)(p + 0x4c) + 0x26) = 0;
    ((J2DPane*)*(void**)(*(u8**)(p + 0x34) + 4))->setAlpha(0);
    fn_804023D0(*(void**)(p + 0x34), ((J2DPane*)*(void**)(p + 8))->search(0x5061636375723031ULL), *(u8*)(*(u8**)(p + 0x34) + 0x28));
    *(s16*)(*(u8**)(p + 0x34) + 0x26) = 0;
    if (p[0x115] & (u8)(1 << *(s32*)(p + 0xa0))) {
        ((J2DPane*)*(void**)(*(u8**)(p + 0x20) + 4))->show();
        PaneState_MoveFromCenter(*(void**)(p + 0x20), 600.0f, 0.0f);
        *(s16*)(*(u8**)(p + 0x20) + 0x20) = 0;
        ((J2DPane*)*(void**)(*(u8**)(p + 0x20) + 4))->setAlpha(0);
        q = (u32*)lbl_80476938;
        for (i = 0; i < 9; i++) {
            fn_804023D0(*(void**)(p + 0x20), ((J2DPane*)*(void**)(p + 4))->search(*(u64*)q), p[0x196 + i]);
            q += 2;
        }
        *(s16*)(*(u8**)(p + 0x20) + 0x26) = 0;
    } else {
        *(s16*)(*(u8**)(p + 0x14) + 0x20) = 0;
        *(s16*)(*(u8**)(p + 0x14) + 0x26) = 0;
        *(s16*)(*(u8**)(p + 0x18) + 0x20) = 0;
        *(s16*)(*(u8**)(p + 0x18) + 0x26) = 0;
        *(s16*)(*(u8**)(p + 0x1c) + 0x20) = 0;
        *(s16*)(*(u8**)(p + 0x1c) + 0x26) = 0;
    }
    FormatMessageAndMeasure(getStringPtr__10J2DTextBoxCFv(((J2DPane*)*(void**)(p + 8))->search(0x547374723031ULL)), 0x11e, 0, 0, 0);
    FormatMessageAndMeasure(getStringPtr__10J2DTextBoxCFv(((J2DPane*)*(void**)(p + 8))->search(0x54636f703031ULL)), 0x11f, 0, 0, 0);
    *(s16*)(*(u8**)(p + 0x24) + 0x22) = 0;
    *(s16*)(*(u8**)(p + 0x24) + 0x26) = 0;
    *(s16*)(*(u8**)(p + 0x28) + 0x22) = 0;
    *(s16*)(*(u8**)(p + 0x28) + 0x26) = 0;
    *(s16*)(p + 0xd8) = 0;
    *(s16*)(p + 0xda) = 0;
    p[0x112] = p[0x110];
    p[0x110] = 0x1a;
}

#pragma opt_propagation off
// Set up the selected file slot, refresh controller panes and text, and start the menu transition.
extern "C" void fn_803C0A34(char* menuObject) {
    u8* menu = (u8*)menuObject;
    u8* controllerPaneKey;
    int i;
    int j;
    u8* paneKeys;
    u8* paneKeyTable;
    u8* selectedSlotBase;
    s32 slotIndex;
    f32 slotYOffset;
    u8* pane;

    paneKeyTable = (u8*)lbl_804765D0;
    for (i = 0, controllerPaneKey = paneKeyTable + 0x3b0; i < 8; i++, controllerPaneKey += 8) {
        if (fn_803B90E4(*(u32*)(menu + 0xa0), i)) {
            pane = (u8*)keyObj(*(void**)(menu + 4), *(u64*)(controllerPaneKey + 0x10));
            pane[0xb0] = 0;
        } else {
            pane = (u8*)keyObj(*(void**)(menu + 4), *(u64*)(controllerPaneKey + 0x10));
            pane[0xb0] = 1;
        }
    }

    *(u32*)(menu + 0xa8) = *(u32*)(menu + 0xa0);
    { u8* q;
    int k;
    q = menu;
    for (k = 0; k < 8; k++, q += 4) {
        *(u32*)(q + 0xb8) = fn_803B8CAC(*(u32*)(menu + 0xa0), k);
    }
    }

    *(s32*)(menu + 0x84) = 100;
    FormatMessageAndMeasure(getStringPtr__10J2DTextBoxCFv(keyObj(*(void**)(menu + 8), 0x5466743031ULL)), *(s32*)(menu + 0x84), 0, 0, 0);
    if (*(u32*)(menu + 0x84) == 0x60 || *(u32*)(menu + 0x84) == 100) {
        *(s32*)(menu + 0xb0) = 0x5a;
    }

    fn_803CE4CC((char*)menu);
    {
        f32 zero = lbl_80543458;
        *(s32*)(menu + 0x80) = 0;
        PaneState_MoveFromCenter(*(void**)(menu + 0x14), zero, zero);
    }
    *(s16*)(*(u8**)(menu + 0x14) + 0x22) = 0;
    stopPane(*(void**)(*(u8**)(menu + 0x14) + 4));
    PaneState_MoveFromCenter(*(void**)(menu + 0x18), lbl_80543458, lbl_80543458);
    *(s16*)(*(u8**)(menu + 0x18) + 0x22) = 0;
    stopPane(*(void**)(*(u8**)(menu + 0x18) + 4));
    PaneState_MoveFromCenter(*(void**)(menu + 0x1c), lbl_80543458, lbl_80543458);
    *(s16*)(*(u8**)(menu + 0x1c) + 0x22) = 0;
    stopPane(*(void**)(*(u8**)(menu + 0x1c) + 4));

    for (j = 0, paneKeys = paneKeyTable + 0x48; j < 0x51; j++, paneKeys += 8) {
        fn_804023D0(*(void**)(menu + 0x14), keyObj(*(void**)(menu + 4), *(u64*)paneKeys), menu[0x132 + j]);
    }
    { int k;
 u8* key;
 for (k = 0, key = paneKeyTable + 0x2d0; k < 0x13; k++, key += 8) {
        fn_804023D0(*(void**)(menu + 0x14), keyObj(*(void**)(menu + 8), *(u64*)key), menu[0x183 + k]);
    }
}

    {
        u8* firstPane = *(u8**)(menu + 0x14);
        *(s16*)(firstPane + 0x26) = 0;
        f32 zero = 0.0f;
        *(s16*)(*(u8**)(menu + 0x18) + 0x26) = 0;
        *(s16*)(*(u8**)(menu + 0x1c) + 0x26) = 0;
        *(s16*)(*(u8**)(menu + 0x20) + 0x20) = 0;
        *(s16*)(*(u8**)(menu + 0x20) + 0x26) = 0;

        slotIndex = *(s32*)(menu + 0xa0);
        f32 firstSlotY = *(f32*)(*(u8**)(menu + 0x38) + 0xc);
        f32 selectedSlotY = *(f32*)(menuSlot((char*)menu, slotIndex) + 0xc);
        slotYOffset = firstSlotY - selectedSlotY;
        PaneState_MoveFromCenter((void*)menuSlot((char*)menu, slotIndex), zero, slotYOffset);
    }
    {
        u8* q = menu;
        q += *(s32*)(menu + 0xa0) * 4;
        *(s16*)(*(u8**)(q + 0x38) + 0x22) = 0;
        q = menu;
        q += *(s32*)(menu + 0xa0) * 4;
        *(s16*)(*(u8**)(q + 0x38) + 0x26) = 0;
    }
    pane = menuSlot((char*)menu, *(s32*)(menu + 0xa0));
    {
        void* sub = *(void**)(pane + 4);
        ((PaneVirtVt*)sub)->v9(pane[0x28]);
    }

    slotIndex = *(s32*)(menu + 0xa0);
    {
 const u64* key = (const u64*)(paneKeyTable + 0x780);
 fn_804023D0(*(void**)((selectedSlotBase = menu + slotIndex * 4) + 0x38), ((J2DPane*)*(void**)(menu + 8))->search(key[slotIndex]), menu[0x125]);
 }
    { const u64* key = (const u64*)(paneKeyTable + 0x768);
 fn_804023D0(*(void**)(selectedSlotBase + 0x38), ((J2DPane*)*(void**)(menu + 8))->search(key[slotIndex]), menu[0x126]);
 }
    { const u64* key = (const u64*)(paneKeyTable + 0x750);
 fn_804023D0(*(void**)(selectedSlotBase + 0x38), ((J2DPane*)*(void**)(menu + 8))->search(key[slotIndex]), menu[0x127]);
 }
    { const u64* key = (const u64*)(paneKeyTable + 0x6c8);
 fn_804023D0(*(void**)(selectedSlotBase + 0x38), ((J2DPane*)*(void**)(menu + 8))->search(key[slotIndex]), menu[0x128]);
 }
    { const u64* key = (const u64*)(paneKeyTable + 0x6b0);
 fn_804023D0(*(void**)(selectedSlotBase + 0x38), ((J2DPane*)*(void**)(menu + 8))->search(key[slotIndex]), menu[0x129]);
 }
    { const u64* key = (const u64*)(paneKeyTable + 0x698);
 fn_804023D0(*(void**)(selectedSlotBase + 0x38), ((J2DPane*)*(void**)(menu + 8))->search(key[slotIndex]), menu[0x12a]);
 }
    { const u64* key = (const u64*)(paneKeyTable + 0x680);
 fn_804023D0(*(void**)(selectedSlotBase + 0x38), ((J2DPane*)*(void**)(menu + 8))->search(key[slotIndex]), menu[0x12b]);
 }
    { const u64* key = (const u64*)(paneKeyTable + 0x668);
 fn_804023D0(*(void**)(selectedSlotBase + 0x38), ((J2DPane*)*(void**)(menu + 8))->search(key[slotIndex]), menu[0x12c]);
 }
    { const u64* key = (const u64*)(paneKeyTable + 0x650);
 fn_804023D0(*(void**)(selectedSlotBase + 0x38), ((J2DPane*)*(void**)(menu + 8))->search(key[slotIndex]), menu[0x12d]);
 }
    { const u64* key = (const u64*)(paneKeyTable + 0x638);
 fn_804023D0(*(void**)(selectedSlotBase + 0x38), ((J2DPane*)*(void**)(menu + 8))->search(key[slotIndex]), menu[0x12e]);
 }
    { const u64* key = (const u64*)(paneKeyTable + 0x620);
 fn_804023D0(*(void**)(selectedSlotBase + 0x38), ((J2DPane*)*(void**)(menu + 8))->search(key[slotIndex]), menu[0x12f]);
 }
    { const u64* key = (const u64*)(paneKeyTable + 0x608);
 fn_804023D0(*(void**)(selectedSlotBase + 0x38), ((J2DPane*)*(void**)(menu + 8))->search(key[slotIndex]), menu[0x130]);
 }
    { const u64* key = (const u64*)(paneKeyTable + 0x5f0);
 fn_804023D0(*(void**)(selectedSlotBase + 0x38), ((J2DPane*)*(void**)(menu + 8))->search(key[slotIndex]), menu[0x131]);
 }

    *(s16*)(menu + 0xd8) = 0;
    *(s16*)(menu + 0xda) = 0;
    menu[0x112] = menu[0x110];
    menu[0x110] = 0x17;
    fn_80458880(lbl_8053AF80, 0x5b, -1);
}
#pragma opt_propagation reset
extern "C" void fn_803C1054(u8* p) {
    *(u8*)(*(u8**)(*(u8**)(p + 0x20) + 4) + 0xb0) = 1;
    PaneState_MoveFromCenter(*(void**)(p + 0x50), -300.0f, 0.0f);
    *(s16*)(*(u8**)(p + 0x50) + 0x20) = 0;
    ((J2DPane*)*(void**)(*(u8**)(p + 0x50) + 4))->setAlpha(0);
    fn_804023D0(*(void**)(p + 0x50), ((J2DPane*)*(void**)(p + 8))->search(0x50666375723031ULL), *(u8*)(*(u8**)(p + 0x50) + 0x28));
    fn_804023D0(*(void**)(p + 0x50), ((J2DPane*)*(void**)(p + 8))->search(0x50666375723032ULL), *(u8*)(*(u8**)(p + 0x50) + 0x28));
    fn_804023D0(*(void**)(p + 0x50), ((J2DPane*)*(void**)(p + 8))->search(0x50666375723033ULL), *(u8*)(*(u8**)(p + 0x50) + 0x28));
    fn_804023D0(*(void**)(p + 0x50), ((J2DPane*)*(void**)(p + 8))->search(0x50666375723034ULL), *(u8*)(*(u8**)(p + 0x50) + 0x28));

    if (p[0x115] & (u8)(1 << *(s32*)(p + 0xa0))) {
        *(s16*)(*(u8**)(p + 0x20) + 0x20) = 0;
        *(s16*)(*(u8**)(p + 0x20) + 0x26) = 0;
    } else {
        *(s16*)(*(u8**)(p + 0x14) + 0x20) = 0;
        *(s16*)(*(u8**)(p + 0x14) + 0x26) = 0;
        *(s16*)(*(u8**)(p + 0x18) + 0x20) = 0;
        *(s16*)(*(u8**)(p + 0x18) + 0x26) = 0;
        *(s16*)(*(u8**)(p + 0x1c) + 0x20) = 0;
        *(s16*)(*(u8**)(p + 0x1c) + 0x26) = 0;
        PaneState_MoveFromCenter(*(void**)(p + 0x20), 600.0f, *(f32*)(*(u8**)(p + 0x3c) + 0xc) - *(f32*)(*(u8**)(p + 0x38) + 0xc));
        *(s16*)(*(u8**)(p + 0x20) + 0x20) = 0;
        ((J2DPane*)*(void**)(*(u8**)(p + 0x20) + 4))->setAlpha(0);
        setKeyedAt(p, 4, 0x20, (u8*)lbl_80476938, 9, 0x196);
        *(s16*)(*(u8**)(p + 0x20) + 0x26) = 0;
    }
    ((J2DPane*)*(void**)(*(u8**)(p + 0x34) + 4))->setAlpha(0);
    fn_804023D0(*(void**)(p + 0x34), ((J2DPane*)*(void**)(p + 8))->search(0x5061636375723031ULL), *(u8*)(*(u8**)(p + 0x34) + 0x28));
    *(s16*)(*(u8**)(p + 0x34) + 0x26) = 0;
    *(s16*)(*(u8**)(p + 0x24) + 0x22) = 0;
    *(s16*)(*(u8**)(p + 0x24) + 0x26) = 0;
    *(s16*)(*(u8**)(p + 0x28) + 0x22) = 0;
    *(s16*)(*(u8**)(p + 0x28) + 0x26) = 0;
    *(s16*)(p + 0xd8) = 0;
    *(s16*)(p + 0xda) = 0;
    p[0x112] = p[0x110];
    p[0x110] = 0x16;
}

extern "C" void fn_803C1340(u8* p) {
    void* o;

    PaneState_MoveFromCenter(*(void**)(p + 0x50), -300.0f, 0.0f);
    *(s16*)(*(u8**)(p + 0x50) + 0x20) = 0;
    ((J2DPane*)*(void**)(*(u8**)(p+0x50)+4))->setAlpha(0);
    fn_804023D0(*(void**)(p + 0x50), ((J2DPane*)*(void**)(p+8))->search(0x0050666375723031ULL), (*(u8**)(p + 0x50))[0x28]);
    fn_804023D0(*(void**)(p + 0x50), ((J2DPane*)*(void**)(p+8))->search(0x0050666375723032ULL), (*(u8**)(p + 0x50))[0x28]);
    fn_804023D0(*(void**)(p + 0x50), ((J2DPane*)*(void**)(p+8))->search(0x0050666375723033ULL), (*(u8**)(p + 0x50))[0x28]);
    fn_804023D0(*(void**)(p + 0x50), ((J2DPane*)*(void**)(p+8))->search(0x0050666375723034ULL), (*(u8**)(p + 0x50))[0x28]);

    ((J2DPicture*)((J2DPane*)*(void**)(p+8))->search(0x50636f70623031ULL))->setBlackWhite(*(JUtility::TColor*)(p+0xe4),*(JUtility::TColor*)(p+0xe0));
    ((J2DPicture*)((J2DPane*)*(void**)(p+8))->search(0x50636f70623032ULL))->setBlackWhite(*(JUtility::TColor*)(p+0xe4),*(JUtility::TColor*)(p+0xe0));
    ((J2DPicture*)((J2DPane*)*(void**)(p+8))->search(0x5064656c623031ULL))->setBlackWhite(*(JUtility::TColor*)(p+0xe4),*(JUtility::TColor*)(p+0xe0));
    ((J2DPicture*)((J2DPane*)*(void**)(p+8))->search(0x5064656c623032ULL))->setBlackWhite(*(JUtility::TColor*)(p+0xe4),*(JUtility::TColor*)(p+0xe0));
    *(s16*)(*(u8**)(p + 0x38) + 0x20) = 0;
    *(s16*)(*(u8**)(p + 0x38) + 0x22) = 0;
    *(s16*)(*(u8**)(p + 0x38) + 0x26) = 0;
    *(s16*)(*(u8**)(p + 0x44) + 0x20) = 0;
    *(s16*)(*(u8**)(p + 0x44) + 0x22) = 0;
    *(s16*)(*(u8**)(p + 0x44) + 0x26) = 0;
    *(s16*)(*(u8**)(p + 0x3c) + 0x20) = 0;
    *(s16*)(*(u8**)(p + 0x3c) + 0x22) = 0;
    *(s16*)(*(u8**)(p + 0x3c) + 0x26) = 0;
    *(s16*)(*(u8**)(p + 0x48) + 0x20) = 0;
    *(s16*)(*(u8**)(p + 0x48) + 0x22) = 0;
    *(s16*)(*(u8**)(p + 0x48) + 0x26) = 0;
    *(s16*)(*(u8**)(p + 0x40) + 0x20) = 0;
    *(s16*)(*(u8**)(p + 0x40) + 0x22) = 0;
    *(s16*)(*(u8**)(p + 0x40) + 0x26) = 0;
    *(s16*)(*(u8**)(p + 0x4c) + 0x20) = 0;
    *(s16*)(*(u8**)(p + 0x4c) + 0x22) = 0;
    *(s16*)(*(u8**)(p + 0x4c) + 0x26) = 0;
    *(s16*)(*(u8**)(p + 0x14) + 0x20) = 0;
    *(s16*)(*(u8**)(p + 0x14) + 0x26) = 0;
    *(s16*)(*(u8**)(p + 0x18) + 0x20) = 0;
    *(s16*)(*(u8**)(p + 0x18) + 0x26) = 0;
    *(s16*)(*(u8**)(p + 0x1c) + 0x20) = 0;
    *(s16*)(*(u8**)(p + 0x1c) + 0x26) = 0;

    ((J2DPane*)*(void**)(*(u8**)(p+0x34)+4))->setAlpha(0);
    fn_804023D0(*(void**)(p + 0x34), ((J2DPane*)*(void**)(p+8))->search(0x5061636375723031ULL), (*(u8**)(p + 0x34))[0x28]);
    *(s16*)(*(u8**)(p + 0x34) + 0x26) = 0;
    *(s16*)(*(u8**)(p + 0x24) + 0x22) = 0;
    *(s16*)(*(u8**)(p + 0x24) + 0x26) = 0;
    *(s16*)(*(u8**)(p + 0x28) + 0x22) = 0;
    *(s16*)(*(u8**)(p + 0x28) + 0x26) = 0;
    *(s16*)(*(u8**)(p + 0x2c) + 0x22) = 0;
    *(s16*)(*(u8**)(p + 0x2c) + 0x26) = 0;
    *(s16*)(*(u8**)(p + 0x30) + 0x22) = 0;
    *(s16*)(*(u8**)(p + 0x30) + 0x26) = 0;

    *(f32*)(p + 0x70) = 0.0f;
    *(f32*)(p + 0x64) = 0.0f;
    *(f32*)(p + 0x74) = 0.0f;
    *(f32*)(p + 0x68) = 0.0f;
    *(f32*)(p + 0x78) = 0.0f;
    *(f32*)(p + 0x6c) = 0.0f;
    *(s16*)(p + 0xd8) = 0;
    *(s16*)(p + 0xda) = 0;
    p[0x112] = p[0x110];
    p[0x110] = 0x14;
}


#pragma opt_lifetimes off
extern "C" void fn_803C1734(u8* this_) {
 u8* p=this_;
 s32 textIndex;
 u8* base=(u8*)lbl_804765D0;
 u8* kp;
 s32 j;
 {kp=base+0x3b0;
 for(j=0;j<8;j++,kp+=8){
 if(fn_803B90E4(*(u32*)(p+0xa4),j)) ((J2DPane*)*(void**)(p+4))->search(*(u64*)(kp+0x10))->hide();
 else ((J2DPane*)*(void**)(p+4))->search(*(u64*)(kp+0x10))->show();
 }
 }
 *(u32*)(p+0xa8)=*(u32*)(p+0xa4);
 {kp=p;
 for(j=0;j<8;j++,kp+=4) *(u32*)(kp+0xb8)=fn_803B8CAC(*(u32*)(p+0xa4),j);}
((J2DPane*)*(void**)(*(u8**)(p+0x14)+4))->show();
((J2DPane*)*(void**)(*(u8**)(p+0x18)+4))->show();
((J2DPane*)*(void**)(*(u8**)(p+0x1c)+4))->show();
((J2DPane*)*(void**)(*(u8**)(p+0x34)+4))->show();
((J2DPane*)*(void**)(*(u8**)(p+0x24)+4))->show();
((J2DPane*)*(void**)(*(u8**)(p+0x28)+4))->show();
((J2DPane*)*(void**)(*(u8**)(p+0x2c)+4))->show();
((J2DPane*)*(void**)(*(u8**)(p+0x30)+4))->show();
if(*(u64*)(lbl_8050EC80+*(u32*)(p+0xa4)*200+0x20)==0) {
((J2DPicture*)((J2DPane*)*(void**)(p+8))->search(0x50636f70623031ULL))->setBlackWhite(JUtility::TColor(0x50,0x50,0x50,0),JUtility::TColor(0xb4,0xb4,0xb4,0xff));
((J2DPicture*)((J2DPane*)*(void**)(p+8))->search(0x50636f70623032ULL))->setBlackWhite(JUtility::TColor(0x50,0x50,0x50,0),JUtility::TColor(0xb4,0xb4,0xb4,0xff));
((J2DPicture*)((J2DPane*)*(void**)(p+8))->search(0x5064656c623031ULL))->setBlackWhite(JUtility::TColor(0x50,0x50,0x50,0),JUtility::TColor(0xb4,0xb4,0xb4,0xff));
((J2DPicture*)((J2DPane*)*(void**)(p+8))->search(0x5064656c623032ULL))->setBlackWhite(JUtility::TColor(0x50,0x50,0x50,0),JUtility::TColor(0xb4,0xb4,0xb4,0xff));
} else {
((J2DPicture*)((J2DPane*)*(void**)(p+8))->search(0x50636f70623031ULL))->setBlackWhite(*(JUtility::TColor*)(p+0xe4),*(JUtility::TColor*)(p+0xe0));
((J2DPicture*)((J2DPane*)*(void**)(p+8))->search(0x50636f70623032ULL))->setBlackWhite(*(JUtility::TColor*)(p+0xe4),*(JUtility::TColor*)(p+0xe0));
((J2DPicture*)((J2DPane*)*(void**)(p+8))->search(0x5064656c623031ULL))->setBlackWhite(*(JUtility::TColor*)(p+0xe4),*(JUtility::TColor*)(p+0xe0));
((J2DPicture*)((J2DPane*)*(void**)(p+8))->search(0x5064656c623032ULL))->setBlackWhite(*(JUtility::TColor*)(p+0xe4),*(JUtility::TColor*)(p+0xe0));
}
stopPane(*(void**)(*(u8**)(p+0x50)+4));
fn_804023D0(*(void**)(p+0x50),((J2DPane*)*(void**)(p+8))->search(0x50666375723031ULL),(*(u8**)(p+0x50))[0x28]);
fn_804023D0(*(void**)(p+0x50),((J2DPane*)*(void**)(p+8))->search(0x50666375723032ULL),(*(u8**)(p+0x50))[0x28]);
fn_804023D0(*(void**)(p+0x50),((J2DPane*)*(void**)(p+8))->search(0x50666375723033ULL),(*(u8**)(p+0x50))[0x28]);
fn_804023D0(*(void**)(p+0x50),((J2DPane*)*(void**)(p+8))->search(0x50666375723034ULL),(*(u8**)(p+0x50))[0x28]);
*(s16*)(*(u8**)(p+0x50)+0x26)=0;
*(s16*)(*(u8**)(p+0x38)+0x20)=0;
*(s16*)(*(u8**)(p+0x38)+0x22)=0;
*(s16*)(*(u8**)(p+0x38)+0x26)=0;
*(s16*)(*(u8**)(p+0x44)+0x20)=0;
*(s16*)(*(u8**)(p+0x44)+0x22)=0;
*(s16*)(*(u8**)(p+0x44)+0x26)=0;
*(s16*)(*(u8**)(p+0x3c)+0x20)=0;
*(s16*)(*(u8**)(p+0x3c)+0x22)=0;
*(s16*)(*(u8**)(p+0x3c)+0x26)=0;
*(s16*)(*(u8**)(p+0x48)+0x20)=0;
*(s16*)(*(u8**)(p+0x48)+0x22)=0;
*(s16*)(*(u8**)(p+0x48)+0x26)=0;
*(s16*)(*(u8**)(p+0x40)+0x20)=0;
*(s16*)(*(u8**)(p+0x40)+0x22)=0;
*(s16*)(*(u8**)(p+0x40)+0x26)=0;
*(s16*)(*(u8**)(p+0x4c)+0x20)=0;
*(s16*)(*(u8**)(p+0x4c)+0x22)=0;
*(s16*)(*(u8**)(p+0x4c)+0x26)=0;
PaneState_MoveFromCenter(*(void**)(p+0x14),0.0f,1.0f);
*(s16*)(*(u8**)(p+0x14)+0x20)=0;
stopPane(*(void**)(*(u8**)(p+0x14)+4));
PaneState_MoveFromCenter(*(void**)(p+0x18),0.0f,1.0f);
*(s16*)(*(u8**)(p+0x18)+0x20)=0;
stopPane(*(void**)(*(u8**)(p+0x18)+4));
PaneState_MoveFromCenter(*(void**)(p+0x1c),0.0f,1.0f);
*(s16*)(*(u8**)(p+0x1c)+0x20)=0;
stopPane(*(void**)(*(u8**)(p+0x1c)+4));
{textIndex=0;kp=base+0x48;for(;textIndex<81;textIndex++,kp+=8){fn_804023D0(*(void**)(p+0x14),((J2DPane*)*(void**)(p+4))->search(*(u64*)kp),p[textIndex+0x132]);}}
{textIndex=0;kp=base+0x2d0;for(;textIndex<19;textIndex++,kp+=8){fn_804023D0(*(void**)(p+0x14),((J2DPane*)*(void**)(p+8))->search(*(u64*)kp),p[textIndex+0x183]);}}
*(s16*)(*(u8**)(p+0x14)+0x26)=0;
*(s16*)(*(u8**)(p+0x18)+0x26)=0;
*(s16*)(*(u8**)(p+0x1c)+0x26)=0;
stopPane(*(void**)(*(u8**)(p+0x34)+4));
fn_804023D0(*(void**)(p+0x34),((J2DPane*)*(void**)(p+8))->search(0x5061636375723031ULL),(*(u8**)(p+0x34))[0x28]);
*(s16*)(*(u8**)(p+0x34)+0x26)=0;
{u8* q;s32 i;q=p;for(i=0;i<4;i++,q+=4){
PaneState_MoveFromCenter(*(void**)(q+0x24),1.0f,lbl_8054349C);
*(s16*)(*(u8**)(q+0x24)+0x22)=0;
stopPane(*(void**)(*(u8**)(q+0x24)+4));
switch(i){
case 0:{j=0;kp=base+0x7f8;for(;j<4;j++,kp+=8){fn_804023D0(*(void**)(q+0x24),((J2DPane*)*(void**)(p+8))->search(*(u64*)kp),p[j+0x19f]);}break;}
case 1:{u8* kp;s32 j;j=0;kp=base+0x7d8;for(;j<4;j++,kp+=8){fn_804023D0(*(void**)(q+0x24),((J2DPane*)*(void**)(p+8))->search(*(u64*)kp),p[j+0x19f]);}break;}
case 2:{u8* kp;s32 j;j=0;kp=base+0x7b8;for(;j<4;j++,kp+=8){fn_804023D0(*(void**)(q+0x24),((J2DPane*)*(void**)(p+8))->search(*(u64*)kp),p[j+0x19f]);}break;}
case 3:{u8* kp;s32 j;j=0;kp=base+0x798;for(;j<4;j++,kp+=8){fn_804023D0(*(void**)(q+0x24),((J2DPane*)*(void**)(p+8))->search(*(u64*)kp),p[j+0x19f]);}break;}
}
*(s16*)(*(u8**)(q+0x24)+0x26)=0;}}
FormatMessageAndMeasure(getStringPtr__10J2DTextBoxCFv(((J2DPane*)*(void**)(p+8))->search(0x547374723031ULL)),280,0,0,0);
FormatMessageAndMeasure(getStringPtr__10J2DTextBoxCFv(((J2DPane*)*(void**)(p+8))->search(0x54636f703031ULL)),281,0,0,0);
FormatMessageAndMeasure(getStringPtr__10J2DTextBoxCFv(((J2DPane*)*(void**)(p+8))->search(0x5464656c3031ULL)),282,0,0,0);
FormatMessageAndMeasure(getStringPtr__10J2DTextBoxCFv(((J2DPane*)*(void**)(p+8))->search(0x546261633031ULL)),283,0,0,0);
*(s16*)(p+0xd8)=0;*(s16*)(p+0xda)=0;p[0x112]=p[0x110];p[0x110]=0x12;}
#pragma opt_lifetimes reset
extern "C" void fn_803C21A8(u8* this_) {
    u32 state;

    fn_803CE4CC((char*)this_);
    state = 0x117;
    if (lbl_8053AAF8[0x7f] != 0) {
        state = 0x116;
    }
    *(u32*)(this_ + 0x84) = state;
    FormatMessageAndMeasure(getStringPtr__10J2DTextBoxCFv(((J2DPane*)*(void**)(this_ + 8))->search(0x5466743031ULL)), *(s32*)(this_ + 0x84), 0, 0, 0);
    if (*(u32*)(this_ + 0x84) == 0x60 || *(u32*)(this_ + 0x84) == 0x64) {
        *(s32*)(this_ + 0xb0) = 0x5a;
    }
    PaneState_MoveFromCenter(*(void**)(this_ + 0x50), lbl_80543494, lbl_80543458);
    *(u16*)(*(u8**)(this_ + 0x50) + 0x20) = 0;
    ((J2DPane*)*(void**)(*(u8**)(this_ + 0x50) + 4))->setAlpha(0);
    fn_804023D0(*(void**)(this_ + 0x50), ((J2DPane*)*(void**)(this_ + 8))->search(0x50666375723031ULL), *(u8*)(*(u8**)(this_ + 0x50) + 0x28));
    fn_804023D0(*(void**)(this_ + 0x50), ((J2DPane*)*(void**)(this_ + 8))->search(0x50666375723032ULL), *(u8*)(*(u8**)(this_ + 0x50) + 0x28));
    fn_804023D0(*(void**)(this_ + 0x50), ((J2DPane*)*(void**)(this_ + 8))->search(0x50666375723033ULL), *(u8*)(*(u8**)(this_ + 0x50) + 0x28));
    fn_804023D0(*(void**)(this_ + 0x50), ((J2DPane*)*(void**)(this_ + 8))->search(0x50666375723034ULL), *(u8*)(*(u8**)(this_ + 0x50) + 0x28));
    *(u16*)(*(u8**)(this_ + 0x38) + 0x20) = 0;
    *(u16*)(*(u8**)(this_ + 0x38) + 0x22) = 0;
    *(u16*)(*(u8**)(this_ + 0x38) + 0x26) = 0;
    *(u16*)(*(u8**)(this_ + 0x44) + 0x20) = 0;
    *(u16*)(*(u8**)(this_ + 0x44) + 0x22) = 0;
    *(u16*)(*(u8**)(this_ + 0x44) + 0x26) = 0;
    *(u16*)(*(u8**)(this_ + 0x3c) + 0x20) = 0;
    *(u16*)(*(u8**)(this_ + 0x3c) + 0x22) = 0;
    *(u16*)(*(u8**)(this_ + 0x3c) + 0x26) = 0;
    *(u16*)(*(u8**)(this_ + 0x48) + 0x20) = 0;
    *(u16*)(*(u8**)(this_ + 0x48) + 0x22) = 0;
    *(u16*)(*(u8**)(this_ + 0x48) + 0x26) = 0;
    *(u16*)(*(u8**)(this_ + 0x40) + 0x20) = 0;
    *(u16*)(*(u8**)(this_ + 0x40) + 0x22) = 0;
    *(u16*)(*(u8**)(this_ + 0x40) + 0x26) = 0;
    *(u16*)(*(u8**)(this_ + 0x4c) + 0x20) = 0;
    *(u16*)(*(u8**)(this_ + 0x4c) + 0x22) = 0;
    *(u16*)(*(u8**)(this_ + 0x4c) + 0x26) = 0;
    *(u16*)(*(u8**)(this_ + 0x14) + 0x20) = 0;
    *(u16*)(*(u8**)(this_ + 0x14) + 0x26) = 0;
    *(u16*)(*(u8**)(this_ + 0x18) + 0x20) = 0;
    *(u16*)(*(u8**)(this_ + 0x18) + 0x26) = 0;
    *(u16*)(*(u8**)(this_ + 0x1c) + 0x20) = 0;
    *(u16*)(*(u8**)(this_ + 0x1c) + 0x26) = 0;
    ((J2DPane*)*(void**)(*(u8**)(this_ + 0x34) + 4))->setAlpha(0);
    fn_804023D0(*(void**)(this_ + 0x34), ((J2DPane*)*(void**)(this_ + 8))->search(0x5061636375723031ULL), *(u8*)(*(u8**)(this_ + 0x34) + 0x28));
    *(u16*)(*(u8**)(this_ + 0x24) + 0x22) = 0;
    *(u16*)(*(u8**)(this_ + 0x24) + 0x26) = 0;
    *(u16*)(*(u8**)(this_ + 0x28) + 0x22) = 0;
    *(u16*)(*(u8**)(this_ + 0x28) + 0x26) = 0;
    *(u16*)(*(u8**)(this_ + 0x2c) + 0x22) = 0;
    *(u16*)(*(u8**)(this_ + 0x2c) + 0x26) = 0;
    *(u16*)(*(u8**)(this_ + 0x30) + 0x22) = 0;
    *(u16*)(*(u8**)(this_ + 0x30) + 0x26) = 0;
    *(u16*)(this_ + 0xd8) = 0;
    *(u16*)(this_ + 0xda) = 0;
    this_[0x112] = this_[0x110];
    this_[0x110] = 6;
}

#pragma opt_lifetimes off
void fn_803C24BC(char* this_) {
    u8* ob;
    u8* sub;
    void* r;
    u32 state;
    char* s;
    u8* o54;
    u8* o;
    f32 fa;
    f32 fb;
    const u8* base = lbl_804765D0;
    unsigned char* const p = (unsigned char*)this_;
    u32* k0;
    u32* k1;
    u32* k2;
    u32* k3;
    u32* k4;
    u32* k5;
    u32* k6;
    u32* k7;
    u32* k8;
    u32* k9;
    u32* k10;
    u32* k11;
    u32* k12;
    u32* j0;
    u32* j1;
    u32* j2;
    u32* j3;
    u32* j4;
    u32* j5;
    u32* j6;
    u32* j7;
    u32* j8;
    u32* j9;
    u32* j10;
    u32* j11;
    u32* j12;
    s32 n;

    fn_803CE4CC((char*)p);
    state = 0x117;
    if (lbl_8053AAF8[0x7f] != 0) {
        state = 0x116;
    }
    *(u32*)(p + 0x84) = state;
    sub = *(u8**)(p + 8);
    r = ((J2DPane*)sub)->search(0x5466743031ULL);
    s = getStringPtr__10J2DTextBoxCFv(r);
    FormatMessageAndMeasure(s, *(u32*)(p + 0x84), 0, 0, 0);
    if (*(u32*)(p + 0x84) == 0x60 || *(u32*)(p + 0x84) == 0x64) {
        *(u32*)(p + 0xb0) = 0x5a;
    }
    fa = lbl_80543494;
    fb = lbl_80543458;
    o = *(u8**)(p + 0x14);
    *(u8*)(*(u8**)(o + 4) + 0xb0) = 0;
    o = *(u8**)(p + 0x18);
    *(u8*)(*(u8**)(o + 4) + 0xb0) = 0;
    o = *(u8**)(p + 0x1c);
    *(u8*)(*(u8**)(o + 4) + 0xb0) = 0;
    o = *(u8**)(p + 0x34);
    *(u8*)(*(u8**)(o + 4) + 0xb0) = 0;
    o = *(u8**)(p + 0x24);
    *(u8*)(*(u8**)(o + 4) + 0xb0) = 0;
    o = *(u8**)(p + 0x28);
    *(u8*)(*(u8**)(o + 4) + 0xb0) = 0;
    o = *(u8**)(p + 0x2c);
    *(u8*)(*(u8**)(o + 4) + 0xb0) = 0;
    o = *(u8**)(p + 0x30);
    *(u8*)(*(u8**)(o + 4) + 0xb0) = 0;
    o = *(u8**)(p + 0x50);
    *(u8*)(*(u8**)(o + 4) + 0xb0) = 1;
    o = *(u8**)(p + 0x38);
    *(u8*)(*(u8**)(o + 4) + 0xb0) = 1;
    o = *(u8**)(p + 0x44);
    *(u8*)(*(u8**)(o + 4) + 0xb0) = 1;
    o = *(u8**)(p + 0x3c);
    *(u8*)(*(u8**)(o + 4) + 0xb0) = 1;
    o = *(u8**)(p + 0x48);
    *(u8*)(*(u8**)(o + 4) + 0xb0) = 1;
    o = *(u8**)(p + 0x40);
    *(u8*)(*(u8**)(o + 4) + 0xb0) = 1;
    o = *(u8**)(p + 0x4c);
    *(u8*)(*(u8**)(o + 4) + 0xb0) = 1;

    PaneState_MoveFromCenter(*(void**)(p + 0x50), fa, fb);
    *(u16*)(*(u8**)(p + 0x50) + 0x20) = 0;
    sub = *(u8**)(*(u8**)(p + 0x50) + 4);
    ((J2DPane*)sub)->setAlpha(0);

    fn_804023D0(*(void**)(p + 0x50), ((J2DPane*)*(void**)(p+8))->search(0x0050666375723031ULL), (*(u8**)(p+0x50))[0x28]);
    fn_804023D0(*(void**)(p + 0x50), ((J2DPane*)*(void**)(p+8))->search(0x0050666375723032ULL), (*(u8**)(p+0x50))[0x28]);
    fn_804023D0(*(void**)(p + 0x50), ((J2DPane*)*(void**)(p+8))->search(0x0050666375723033ULL), (*(u8**)(p+0x50))[0x28]);
    fn_804023D0(*(void**)(p + 0x50), ((J2DPane*)*(void**)(p+8))->search(0x0050666375723034ULL), (*(u8**)(p+0x50))[0x28]);
    *(u16*)(*(u8**)(p + 0x50) + 0x26) = 0;

    k0 = (u32*)(base + 0x780);
    k1 = (u32*)(base + 0x768);
    k2 = (u32*)(base + 0x750);
    k3 = (u32*)(base + 0x6c8);
    k4 = (u32*)(base + 0x6b0);
    k5 = (u32*)(base + 0x698);
    k6 = (u32*)(base + 0x680);
    k7 = (u32*)(base + 0x668);
    k8 = (u32*)(base + 0x650);
    k9 = (u32*)(base + 0x638);
    k10 = (u32*)(base + 0x620);
    k11 = (u32*)(base + 0x608);
    k12 = (u32*)(base + 0x5f0);
    j0 = (u32*)(base + 0x5d8);
    j1 = (u32*)(base + 0x5c0);
    j2 = (u32*)(base + 0x5a8);
    j3 = (u32*)(base + 0x590);
    j4 = (u32*)(base + 0x578);
    j5 = (u32*)(base + 0x560);
    j6 = (u32*)(base + 0x548);
    j7 = (u32*)(base + 0x530);
    j8 = (u32*)(base + 0x518);
    j9 = (u32*)(base + 0x500);
    j10 = (u32*)(base + 0x4e8);
    j11 = (u32*)(base + 0x4d0);
    j12 = (u32*)(base + 0x4b8);

    for (n = 0; n < 3; n++) {
        ob = p + n * 4;

        PaneState_MoveFromCenter(*(void**)(ob + 0x38), lbl_80543458, lbl_805434A0);
        *(u16*)(*(u8**)(ob + 0x38) + 0x22) = 0;
        sub = *(u8**)(*(u8**)(ob + 0x38) + 4);
        ((J2DPane*)sub)->setAlpha(0);

        sub = *(u8**)(p + 8);
        r = ((J2DPane*)sub)->search(*(u64*)k0);
        fn_804023D0(*(void**)(ob + 0x38), r, p[0x125]);
        sub = *(u8**)(p + 8);
        r = ((J2DPane*)sub)->search(*(u64*)k1);
        fn_804023D0(*(void**)(ob + 0x38), r, p[0x126]);
        sub = *(u8**)(p + 8);
        r = ((J2DPane*)sub)->search(*(u64*)k2);
        fn_804023D0(*(void**)(ob + 0x38), r, p[0x127]);
        sub = *(u8**)(p + 8);
        r = ((J2DPane*)sub)->search(*(u64*)k3);
        fn_804023D0(*(void**)(ob + 0x38), r, p[0x128]);
        sub = *(u8**)(p + 8);
        r = ((J2DPane*)sub)->search(*(u64*)k4);
        fn_804023D0(*(void**)(ob + 0x38), r, p[0x129]);
        sub = *(u8**)(p + 8);
        r = ((J2DPane*)sub)->search(*(u64*)k5);
        fn_804023D0(*(void**)(ob + 0x38), r, p[0x12a]);
        sub = *(u8**)(p + 8);
        r = ((J2DPane*)sub)->search(*(u64*)k6);
        fn_804023D0(*(void**)(ob + 0x38), r, p[0x12b]);
        sub = *(u8**)(p + 8);
        r = ((J2DPane*)sub)->search(*(u64*)k7);
        fn_804023D0(*(void**)(ob + 0x38), r, p[0x12c]);
        sub = *(u8**)(p + 8);
        r = ((J2DPane*)sub)->search(*(u64*)k8);
        fn_804023D0(*(void**)(ob + 0x38), r, p[0x12d]);
        sub = *(u8**)(p + 8);
        r = ((J2DPane*)sub)->search(*(u64*)k9);
        fn_804023D0(*(void**)(ob + 0x38), r, p[0x12e]);
        sub = *(u8**)(p + 8);
        r = ((J2DPane*)sub)->search(*(u64*)k10);
        fn_804023D0(*(void**)(ob + 0x38), r, p[0x12f]);
        sub = *(u8**)(p + 8);
        r = ((J2DPane*)sub)->search(*(u64*)k11);
        fn_804023D0(*(void**)(ob + 0x38), r, p[0x130]);
        sub = *(u8**)(p + 8);
        r = ((J2DPane*)sub)->search(*(u64*)k12);
        fn_804023D0(*(void**)(ob + 0x38), r, p[0x131]);
        *(u16*)(*(u8**)(ob + 0x38) + 0x26) = 0;

        PaneState_MoveFromCenter(*(void**)(ob + 0x44), lbl_80543494, lbl_80543458);
        *(u16*)(*(u8**)(ob + 0x44) + 0x20) = 0;
        sub = *(u8**)(*(u8**)(ob + 0x44) + 4);
        ((J2DPane*)sub)->setAlpha(0);

        sub = *(u8**)(p + 8);
        r = ((J2DPane*)sub)->search(*(u64*)j0);
        fn_804023D0(*(void**)(ob + 0x44), r, p[0x118]);
        sub = *(u8**)(p + 8);
        r = ((J2DPane*)sub)->search(*(u64*)j1);
        fn_804023D0(*(void**)(ob + 0x44), r, p[0x119]);
        sub = *(u8**)(p + 8);
        r = ((J2DPane*)sub)->search(*(u64*)j2);
        fn_804023D0(*(void**)(ob + 0x44), r, p[0x11a]);
        sub = *(u8**)(p + 8);
        r = ((J2DPane*)sub)->search(*(u64*)j3);
        fn_804023D0(*(void**)(ob + 0x44), r, p[0x11b]);
        sub = *(u8**)(p + 8);
        r = ((J2DPane*)sub)->search(*(u64*)j4);
        fn_804023D0(*(void**)(ob + 0x44), r, p[0x11c]);
        sub = *(u8**)(p + 8);
        r = ((J2DPane*)sub)->search(*(u64*)j5);
        fn_804023D0(*(void**)(ob + 0x44), r, p[0x11d]);
        sub = *(u8**)(p + 8);
        r = ((J2DPane*)sub)->search(*(u64*)j6);
        fn_804023D0(*(void**)(ob + 0x44), r, p[0x11e]);
        sub = *(u8**)(p + 8);
        r = ((J2DPane*)sub)->search(*(u64*)j7);
        fn_804023D0(*(void**)(ob + 0x44), r, p[0x11f]);
        sub = *(u8**)(p + 8);
        r = ((J2DPane*)sub)->search(*(u64*)j8);
        fn_804023D0(*(void**)(ob + 0x44), r, p[0x120]);
        sub = *(u8**)(p + 8);
        r = ((J2DPane*)sub)->search(*(u64*)j9);
        fn_804023D0(*(void**)(ob + 0x44), r, p[0x121]);
        sub = *(u8**)(p + 8);
        r = ((J2DPane*)sub)->search(*(u64*)j10);
        fn_804023D0(*(void**)(ob + 0x44), r, p[0x122]);
        sub = *(u8**)(p + 8);
        r = ((J2DPane*)sub)->search(*(u64*)j11);
        fn_804023D0(*(void**)(ob + 0x44), r, p[0x123]);
        sub = *(u8**)(p + 8);
        r = ((J2DPane*)sub)->search(*(u64*)j12);
        fn_804023D0(*(void**)(ob + 0x44), r, p[0x124]);
        *(u16*)(*(u8**)(ob + 0x44) + 0x26) = 0;

        k0 += 2; k1 += 2; k2 += 2; k3 += 2; k4 += 2; k5 += 2; k6 += 2;
        k7 += 2; k8 += 2; k9 += 2; k10 += 2; k11 += 2; k12 += 2;
        j0 += 2; j1 += 2; j2 += 2; j3 += 2; j4 += 2; j5 += 2; j6 += 2;
        j7 += 2; j8 += 2; j9 += 2; j10 += 2; j11 += 2; j12 += 2;
    }

    PaneState_MoveFromCenter(*(void**)(p + 0x54), lbl_80543494, lbl_80543458);
    *(u16*)(*(u8**)(p + 0x54) + 0x22) = 0;
    sub = *(u8**)(*(u8**)(p + 0x54) + 4);
    ((J2DPane*)sub)->setAlpha(0);
    *(u16*)(*(u8**)(p + 0x54) + 0x26) = 0;
    *(u16*)(p + 0xd8) = 0;
    *(u16*)(p + 0xda) = 0;
    p[0x112] = p[0x110];
    p[0x110] = 4;
}
#pragma opt_lifetimes off
#pragma opt_propagation off
#pragma opt_strength_reduction off
extern "C" void fn_803C2E24(u8* p) {
    const u8* base = lbl_804765D0;
    u8* tbl = lbl_8050DB0C;
    s32 order[2];
    u8* ord;
    s32 off;
    s32 k;
    s32 rowOff;
    u8* row;
    s32 i;
    s32 idx;
    s32 j;
    u8* slot;
    J2DPane* screen;
    const u64* keys;
    s16 step = *(s16*)(tbl + 0x1fc);
    s16 rowTime = *(s16*)(tbl + 0x1fa);
    s16 start = *(s16*)(tbl + 0x1f4);
    i = *(s16*)(tbl + 0x1f6);
    s16 rowStart = *(s16*)(tbl + 0x1f8);
    s16 c = *(s16*)(tbl + 0x1fe);
    s16 a = *(s16*)(tbl + 0x200);
    s16 b = *(s16*)(tbl + 0x202);
    int max = start + i;
    int total = step * 3;
    total = rowTime + total;
    total = rowStart + total;
    if (max < total) {
        max = total;
    }
    total = a + b;
    total = c + total;
    if (max < total) {
        max = total;
    }

    ord = (u8*)order;
    s32* out = (s32*)ord;
    for (s32 n = 0; n < 3; ++n) {
        if (n != *(s32*)(p + 0xa4)) {
            *out++ = n;
        }
    }

    *(s16*)(p + 0xd8) = *(s16*)(p + 0xd8) + 1;
    if (*(s16*)(p + 0xd8) > start) {
        if ((p[0x115] & (u8)(1 << *(s32*)(p + 0xa4))) != 0) {
            ((Fn5Fn)fn_80402B10)(*(void**)(p + 0x20), i, 0, lbl_80543458, lbl_80543498);
            slot = *(u8**)(p + 0x20);
            fn_80402628(slot, i, slot[0x28], 0);
            i = 0;
            for (const u64* key = (const u64*)(base + 0x368); i < 9; i++, key++) {
                screen = *(J2DPane**)(p + 4);
                fn_804023D0(*(void**)(p + 0x20), screen->search(*key), p[0x196 + i]);
            }
        } else {
            ((Fn5Fn)fn_80402B10)(*(void**)(p + 0x14), i, 0, lbl_80543458, lbl_80543498);
            slot = *(u8**)(p + 0x14);
            fn_80402628(slot, i, slot[0x28], 0);
            ((Fn5Fn)fn_80402B10)(*(void**)(p + 0x18), i, 0, lbl_80543458, lbl_80543498);
            slot = *(u8**)(p + 0x18);
            fn_80402628(slot, i, slot[0x28], 0);
            ((Fn5Fn)fn_80402B10)(*(void**)(p + 0x1c), i, 0, lbl_80543458, lbl_80543498);
            slot = *(u8**)(p + 0x1c);
            fn_80402628(slot, i, slot[0x28], 0);
            i = 0;
            for (const u64* key = (const u64*)(base + 0x48); i < 0x51; i++, key++) {
                screen = *(J2DPane**)(p + 4);
                fn_804023D0(*(void**)(p + 0x14), screen->search(*key), p[0x132 + i]);
            }
            i = 0;
            for (const u64* key = (const u64*)(base + 0x2d0); i < 0x13; i++, key++) {
                screen = *(J2DPane**)(p + 8);
                fn_804023D0(*(void**)(p + 0x14), screen->search(*key), p[0x183 + i]);
            }
        }
    }

    row = p;
    i = 0;
    rowOff = 0;
    for (; i < 2; i++, rowOff += step, row += 4) {
        if (*(s16*)(p + 0xd8) > rowStart + rowOff) {
            ((Fn5Fn)fn_80402940)(*(void**)(row + 0x24), rowTime, 0, lbl_80543458, lbl_8054349C);
            slot = *(u8**)(row + 0x24);
            fn_80402628(slot, rowTime, slot[0x28], 0);
            switch (i) {
            case 0:
                j = 0;
                for (const u64* key = (const u64*)(base + 0x7f8); j < 4; j++, key++) {
                    fn_804023D0(*(void**)(row + 0x24), (*(J2DPane**)(p + 8))->search(*key), p[0x19f + j]);
                }
                break;
            case 1:
                j = 0;
                for (const u64* key = (const u64*)(base + 0x7d8); j < 4; j++, key++) {
                    fn_804023D0(*(void**)(row + 0x24), (*(J2DPane**)(p + 8))->search(*key), p[0x19f + j]);
                }
                break;
            case 2:
                j = 0;
                for (const u64* key = (const u64*)(base + 0x7b8); j < 4; j++, key++) {
                    fn_804023D0(*(void**)(row + 0x24), (*(J2DPane**)(p + 8))->search(*key), p[0x19f + j]);
                }
                break;
            case 3:
                j = 0;
                for (const u64* key = (const u64*)(base + 0x798); j < 4; j++, key++) {
                    fn_804023D0(*(void**)(row + 0x24), (*(J2DPane**)(p + 8))->search(*key), p[0x19f + j]);
                }
                break;
            }
        }
    }

    k = 0;
    off = 0;
    do {
        if (*(s16*)(p + 0xd8) > c + off) {
            ((Fn5Fn)fn_80402B10)(*(void**)(p + 0x38 + *(s32*)ord * 4), a, 0, lbl_80543498, lbl_80543458);
            fn_80402628(*(void**)(p + 0x38 + *(s32*)ord * 4), a, 0, *(u8*)(*(u8**)(p + 0x38 + *(s32*)ord * 4) + 0x28));
            idx = *(s32*)ord;
            keys = (const u64*)(base + 0x780);
            screen = *(J2DPane**)(p + 8);
            fn_804023D0(*(void**)(p + 0x38 + idx * 4), screen->search(keys[idx]), p[0x125]);
            keys = (const u64*)(base + 0x768);
            screen = *(J2DPane**)(p + 8);
            fn_804023D0(*(void**)(p + 0x38 + idx * 4), screen->search(keys[idx]), p[0x126]);
            keys = (const u64*)(base + 0x750);
            screen = *(J2DPane**)(p + 8);
            fn_804023D0(*(void**)(p + 0x38 + idx * 4), screen->search(keys[idx]), p[0x127]);
            keys = (const u64*)(base + 0x6c8);
            screen = *(J2DPane**)(p + 8);
            fn_804023D0(*(void**)(p + 0x38 + idx * 4), screen->search(keys[idx]), p[0x128]);
            keys = (const u64*)(base + 0x6b0);
            screen = *(J2DPane**)(p + 8);
            fn_804023D0(*(void**)(p + 0x38 + idx * 4), screen->search(keys[idx]), p[0x129]);
            keys = (const u64*)(base + 0x698);
            screen = *(J2DPane**)(p + 8);
            fn_804023D0(*(void**)(p + 0x38 + idx * 4), screen->search(keys[idx]), p[0x12a]);
            keys = (const u64*)(base + 0x680);
            screen = *(J2DPane**)(p + 8);
            fn_804023D0(*(void**)(p + 0x38 + idx * 4), screen->search(keys[idx]), p[0x12b]);
            keys = (const u64*)(base + 0x668);
            screen = *(J2DPane**)(p + 8);
            fn_804023D0(*(void**)(p + 0x38 + idx * 4), screen->search(keys[idx]), p[0x12c]);
            keys = (const u64*)(base + 0x650);
            screen = *(J2DPane**)(p + 8);
            fn_804023D0(*(void**)(p + 0x38 + idx * 4), screen->search(keys[idx]), p[0x12d]);
            keys = (const u64*)(base + 0x638);
            screen = *(J2DPane**)(p + 8);
            fn_804023D0(*(void**)(p + 0x38 + idx * 4), screen->search(keys[idx]), p[0x12e]);
            keys = (const u64*)(base + 0x620);
            screen = *(J2DPane**)(p + 8);
            fn_804023D0(*(void**)(p + 0x38 + idx * 4), screen->search(keys[idx]), p[0x12f]);
            keys = (const u64*)(base + 0x608);
            screen = *(J2DPane**)(p + 8);
            fn_804023D0(*(void**)(p + 0x38 + idx * 4), screen->search(keys[idx]), p[0x130]);
            keys = (const u64*)(base + 0x5f0);
            screen = *(J2DPane**)(p + 8);
            fn_804023D0(*(void**)(p + 0x38 + idx * 4), screen->search(keys[idx]), p[0x131]);

            ((Fn5Fn)fn_80402B10)(*(void**)(p + 0x44 + *(s32*)ord * 4), a, 0, lbl_80543498, lbl_80543458);
            fn_80402628(*(void**)(p + 0x44 + *(s32*)ord * 4), a, 0, *(u8*)(*(u8**)(p + 0x44 + *(s32*)ord * 4) + 0x28));
            idx = *(s32*)ord;
            keys = (const u64*)(base + 0x5d8);
            screen = *(J2DPane**)(p + 8);
            fn_804023D0(*(void**)(p + 0x44 + idx * 4), screen->search(keys[idx]), p[0x118]);
            keys = (const u64*)(base + 0x5c0);
            screen = *(J2DPane**)(p + 8);
            fn_804023D0(*(void**)(p + 0x44 + idx * 4), screen->search(keys[idx]), p[0x119]);
            keys = (const u64*)(base + 0x5a8);
            screen = *(J2DPane**)(p + 8);
            fn_804023D0(*(void**)(p + 0x44 + idx * 4), screen->search(keys[idx]), p[0x11a]);
            keys = (const u64*)(base + 0x590);
            screen = *(J2DPane**)(p + 8);
            fn_804023D0(*(void**)(p + 0x44 + idx * 4), screen->search(keys[idx]), p[0x11b]);
            keys = (const u64*)(base + 0x578);
            screen = *(J2DPane**)(p + 8);
            fn_804023D0(*(void**)(p + 0x44 + idx * 4), screen->search(keys[idx]), p[0x11c]);
            keys = (const u64*)(base + 0x560);
            screen = *(J2DPane**)(p + 8);
            fn_804023D0(*(void**)(p + 0x44 + idx * 4), screen->search(keys[idx]), p[0x11d]);
            keys = (const u64*)(base + 0x548);
            screen = *(J2DPane**)(p + 8);
            fn_804023D0(*(void**)(p + 0x44 + idx * 4), screen->search(keys[idx]), p[0x11e]);
            keys = (const u64*)(base + 0x530);
            screen = *(J2DPane**)(p + 8);
            fn_804023D0(*(void**)(p + 0x44 + idx * 4), screen->search(keys[idx]), p[0x11f]);
            keys = (const u64*)(base + 0x518);
            screen = *(J2DPane**)(p + 8);
            fn_804023D0(*(void**)(p + 0x44 + idx * 4), screen->search(keys[idx]), p[0x120]);
            keys = (const u64*)(base + 0x500);
            screen = *(J2DPane**)(p + 8);
            fn_804023D0(*(void**)(p + 0x44 + idx * 4), screen->search(keys[idx]), p[0x121]);
            keys = (const u64*)(base + 0x4e8);
            screen = *(J2DPane**)(p + 8);
            fn_804023D0(*(void**)(p + 0x44 + idx * 4), screen->search(keys[idx]), p[0x122]);
            keys = (const u64*)(base + 0x4d0);
            screen = *(J2DPane**)(p + 8);
            fn_804023D0(*(void**)(p + 0x44 + idx * 4), screen->search(keys[idx]), p[0x123]);
            keys = (const u64*)(base + 0x4b8);
            screen = *(J2DPane**)(p + 8);
            fn_804023D0(*(void**)(p + 0x44 + idx * 4), screen->search(keys[idx]), p[0x124]);
        }
        k++;
        off += b;
        ord += 4;
    } while (k < 2);

    if (*(s32*)(p + 0xa4) != 0 && *(s16*)(p + 0xd8) > c) {
        f32 first;
        f32 second;
        slot = menuSlot((char*)p, *(s32*)(p + 0xa4));
        first = *(f32*)(*(u8**)(p + 0x38) + 0xc);
        second = *(f32*)(slot + 0xc);
        ((Fn5Fn)fn_80402940)(slot, a, 0, first - second, lbl_80543458);
        u8* selected = p;
        selected += *(s32*)(p + 0xa4) * 4;
        slot = *(u8**)(selected + 0x44);
        first = *(f32*)(*(u8**)(p + 0x44) + 0xc);
        second = *(f32*)(slot + 0xc);
        ((Fn5Fn)fn_80402940)(slot, a, 0, first - second, lbl_80543458);
    }
    if (*(s16*)(p + 0xd8) > max) {
        p[0x112] = p[0x110];
        p[0x110] = 5;
    }
}
#pragma opt_strength_reduction reset
#pragma opt_propagation reset
#pragma opt_lifetimes off
typedef void* (*KeyGetFn)(void* self, u64 key);
typedef void (*Fn5Fn)(void* a, s16 b, s32 c, f32 d, f32 e);
#pragma opt_propagation off
#pragma opt_strength_reduction off
extern "C" void fn_803C3904(u8* this_) {
    const u8* base = lbl_804765D0;
    s32 order[2];
    u8* ord = (u8*)order;
    s32* out = order;
    s32 off;
    s32 k;
    s32 idx;
    u8* slot;
    J2DPane* screen;
    const u64* keys;
    s16 a = *(s16*)(lbl_8050DB0C + 0x200);
    s16 b = *(s16*)(lbl_8050DB0C + 0x202);
    s16 c = *(s16*)(lbl_8050DB0C + 0x1fe);
    int total = a + b;
    total = c + total;

    for (s32 n = 0; n < 3; ++n) {
        if (n != *(s32*)(this_ + 0xa4)) {
            *out++ = n;
        }
    }
    *(s16*)(this_ + 0xd8) = *(s16*)(this_ + 0xd8) + 1;

    k = 0;
    off = 0;
    do {
        if (*(s16*)(this_ + 0xd8) > c + off) {
            ((Fn5Fn)fn_80402B10)(*(void**)(this_ + 0x38 + *(s32*)ord * 4), a, 0, lbl_80543498, lbl_80543458);
            fn_80402628(*(void**)(this_ + 0x38 + *(s32*)ord * 4), a, 0, *(u8*)(*(u8**)(this_ + 0x38 + *(s32*)ord * 4) + 0x28));
            idx = *(s32*)ord;
            keys = (const u64*)(base + 0x780);
            screen = *(J2DPane**)(this_ + 8);
            fn_804023D0(*(void**)(this_ + 0x38 + idx * 4), screen->search(keys[idx]), this_[0x125]);
            keys = (const u64*)(base + 0x768);
            screen = *(J2DPane**)(this_ + 8);
            fn_804023D0(*(void**)(this_ + 0x38 + idx * 4), screen->search(keys[idx]), this_[0x126]);
            keys = (const u64*)(base + 0x750);
            screen = *(J2DPane**)(this_ + 8);
            fn_804023D0(*(void**)(this_ + 0x38 + idx * 4), screen->search(keys[idx]), this_[0x127]);
            keys = (const u64*)(base + 0x6c8);
            screen = *(J2DPane**)(this_ + 8);
            fn_804023D0(*(void**)(this_ + 0x38 + idx * 4), screen->search(keys[idx]), this_[0x128]);
            keys = (const u64*)(base + 0x6b0);
            screen = *(J2DPane**)(this_ + 8);
            fn_804023D0(*(void**)(this_ + 0x38 + idx * 4), screen->search(keys[idx]), this_[0x129]);
            keys = (const u64*)(base + 0x698);
            screen = *(J2DPane**)(this_ + 8);
            fn_804023D0(*(void**)(this_ + 0x38 + idx * 4), screen->search(keys[idx]), this_[0x12a]);
            keys = (const u64*)(base + 0x680);
            screen = *(J2DPane**)(this_ + 8);
            fn_804023D0(*(void**)(this_ + 0x38 + idx * 4), screen->search(keys[idx]), this_[0x12b]);
            keys = (const u64*)(base + 0x668);
            screen = *(J2DPane**)(this_ + 8);
            fn_804023D0(*(void**)(this_ + 0x38 + idx * 4), screen->search(keys[idx]), this_[0x12c]);
            keys = (const u64*)(base + 0x650);
            screen = *(J2DPane**)(this_ + 8);
            fn_804023D0(*(void**)(this_ + 0x38 + idx * 4), screen->search(keys[idx]), this_[0x12d]);
            keys = (const u64*)(base + 0x638);
            screen = *(J2DPane**)(this_ + 8);
            fn_804023D0(*(void**)(this_ + 0x38 + idx * 4), screen->search(keys[idx]), this_[0x12e]);
            keys = (const u64*)(base + 0x620);
            screen = *(J2DPane**)(this_ + 8);
            fn_804023D0(*(void**)(this_ + 0x38 + idx * 4), screen->search(keys[idx]), this_[0x12f]);
            keys = (const u64*)(base + 0x608);
            screen = *(J2DPane**)(this_ + 8);
            fn_804023D0(*(void**)(this_ + 0x38 + idx * 4), screen->search(keys[idx]), this_[0x130]);
            keys = (const u64*)(base + 0x5f0);
            screen = *(J2DPane**)(this_ + 8);
            fn_804023D0(*(void**)(this_ + 0x38 + idx * 4), screen->search(keys[idx]), this_[0x131]);

            ((Fn5Fn)fn_80402B10)(*(void**)(this_ + 0x44 + *(s32*)ord * 4), a, 0, lbl_80543498, lbl_80543458);
            fn_80402628(*(void**)(this_ + 0x44 + *(s32*)ord * 4), a, 0, *(u8*)(*(u8**)(this_ + 0x44 + *(s32*)ord * 4) + 0x28));
            idx = *(s32*)ord;
            keys = (const u64*)(base + 0x5d8);
            screen = *(J2DPane**)(this_ + 8);
            fn_804023D0(*(void**)(this_ + 0x44 + idx * 4), screen->search(keys[idx]), this_[0x118]);
            keys = (const u64*)(base + 0x5c0);
            screen = *(J2DPane**)(this_ + 8);
            fn_804023D0(*(void**)(this_ + 0x44 + idx * 4), screen->search(keys[idx]), this_[0x119]);
            keys = (const u64*)(base + 0x5a8);
            screen = *(J2DPane**)(this_ + 8);
            fn_804023D0(*(void**)(this_ + 0x44 + idx * 4), screen->search(keys[idx]), this_[0x11a]);
            keys = (const u64*)(base + 0x590);
            screen = *(J2DPane**)(this_ + 8);
            fn_804023D0(*(void**)(this_ + 0x44 + idx * 4), screen->search(keys[idx]), this_[0x11b]);
            keys = (const u64*)(base + 0x578);
            screen = *(J2DPane**)(this_ + 8);
            fn_804023D0(*(void**)(this_ + 0x44 + idx * 4), screen->search(keys[idx]), this_[0x11c]);
            keys = (const u64*)(base + 0x560);
            screen = *(J2DPane**)(this_ + 8);
            fn_804023D0(*(void**)(this_ + 0x44 + idx * 4), screen->search(keys[idx]), this_[0x11d]);
            keys = (const u64*)(base + 0x548);
            screen = *(J2DPane**)(this_ + 8);
            fn_804023D0(*(void**)(this_ + 0x44 + idx * 4), screen->search(keys[idx]), this_[0x11e]);
            keys = (const u64*)(base + 0x530);
            screen = *(J2DPane**)(this_ + 8);
            fn_804023D0(*(void**)(this_ + 0x44 + idx * 4), screen->search(keys[idx]), this_[0x11f]);
            keys = (const u64*)(base + 0x518);
            screen = *(J2DPane**)(this_ + 8);
            fn_804023D0(*(void**)(this_ + 0x44 + idx * 4), screen->search(keys[idx]), this_[0x120]);
            keys = (const u64*)(base + 0x500);
            screen = *(J2DPane**)(this_ + 8);
            fn_804023D0(*(void**)(this_ + 0x44 + idx * 4), screen->search(keys[idx]), this_[0x121]);
            keys = (const u64*)(base + 0x4e8);
            screen = *(J2DPane**)(this_ + 8);
            fn_804023D0(*(void**)(this_ + 0x44 + idx * 4), screen->search(keys[idx]), this_[0x122]);
            keys = (const u64*)(base + 0x4d0);
            screen = *(J2DPane**)(this_ + 8);
            fn_804023D0(*(void**)(this_ + 0x44 + idx * 4), screen->search(keys[idx]), this_[0x123]);
            keys = (const u64*)(base + 0x4b8);
            screen = *(J2DPane**)(this_ + 8);
            fn_804023D0(*(void**)(this_ + 0x44 + idx * 4), screen->search(keys[idx]), this_[0x124]);
        }
        k++;
        off += b;
        ord += 4;
    } while (k < 2);

    if (*(s32*)(this_ + 0xa4) != 0 && *(s16*)(this_ + 0xd8) > c) {
        f32 first;
        f32 second;
        slot = menuSlot((char*)this_, *(s32*)(this_ + 0xa4));
        first = *(f32*)(*(u8**)(this_ + 0x38) + 0xc);
        second = *(f32*)(slot + 0xc);
        ((Fn5Fn)fn_80402940)(slot, a, 0, first - second, lbl_80543458);
        u8* selected = this_;
        selected += *(s32*)(this_ + 0xa4) * 4;
        slot = *(u8**)(selected + 0x44);
        first = *(f32*)(*(u8**)(this_ + 0x44) + 0xc);
        second = *(f32*)(slot + 0xc);
        ((Fn5Fn)fn_80402940)(slot, a, 0, first - second, lbl_80543458);
    }
    if (*(s16*)(this_ + 0xd8) > total) {
        this_[0x112] = this_[0x110];
        this_[0x110] = 5;
    }
}
#pragma opt_strength_reduction reset
#pragma opt_propagation reset
extern "C" f32 lbl_805434A4;
extern "C" f32 lbl_805434A8;
extern "C" void fn_803BF3BC(u8* p);
extern "C" void fn_803BF698(u8* p);
extern "C" void PaneState_MoveFromCenter(void* a, f32 b, f32 c);
extern "C" void fn_8040245C(void* a, s32 b, s32 c, u8 d, s32 e);
extern "C" f64 lbl_80543468;
static inline f32 cursorPulse(u8* p) {
    f32 v = lbl_80543458;
    s16 t = *(s16*)(p + 0xda);
    if (t != 0) {
        if (t < 5) {
            v = lbl_805434A4 * (f32)(t * t) / lbl_805434A8;
            *(s16*)(p + 0xda) = t + 1;
        } else if (t < 10) {
            v = lbl_805434A4 * (f32)((10 - t) * (10 - t)) / lbl_805434A8;
            *(s16*)(p + 0xda) = t + 1;
        } else {
            *(s16*)(p + 0xda) = 0;
        }
    }
    return v;
}
#pragma opt_propagation on
extern "C" void fn_803C4054(u8* p) {
    f32 zero;
    f32 v;
    s32 i;

    if (fn_80309C4C(lbl_8053AD30, 1, 1) != 0) {
        if (p[0x114] != 0) {
            p[0x114] = p[0x114] - 1;
            *(s16*)(p + 0xda) = 1;
            *(s16*)(*(u8**)(p + 0x34) + 0x26) = 0x1e;
            fn_80458880(lbl_8053AF80, 0x26, -1);
        }
    } else {
        if (fn_80309C4C(lbl_8053AD30, 2, 1) != 0) {
            if (p[0x114] < 1) {
                p[0x114] = p[0x114] + 1;
                *(s16*)(p + 0xda) = 1;
                *(s16*)(*(u8**)(p + 0x34) + 0x26) = 0x1e;
                fn_80458880(lbl_8053AF80, 0x26, -1);
            }
        } else {
            if (fn_80309C4C(lbl_8053AD30, 0x100, 1) != 0) {
                if (p[0x114] == 0) {
                    fn_803BF3BC(p);
                    fn_80458880(lbl_8053AF80, 0xb, -1);
                } else {
                    *(s32*)(p + 0x80) = 0;
                    fn_803BF698(p);
                    fn_80458880(lbl_8053AF80, 0xc, -1);
                }
            }
        }
    }

    if (p[0x110] == 0x25) {
        v = lbl_80543458;
        if (*(s16*)(p + 0xda) != 0) {
            if (*(s16*)(p + 0xda) < 5) {
                v = 5.0f * (f32)(*(s16*)(p + 0xda) * *(s16*)(p + 0xda)) / 25.0f;
                (*(s16*)(p + 0xda))++;
            } else if (*(s16*)(p + 0xda) < 10) {
                v = 5.0f * (f32)((10 - *(s16*)(p + 0xda)) * (10 - *(s16*)(p + 0xda))) / 25.0f;
                (*(s16*)(p + 0xda))++;
            } else {
                *(s16*)(p + 0xda) = 0;
            }
        }
        zero = lbl_80543458;
        for (i = 0; i < 2; i++) {
            if (zero != v && i == p[0x114]) {
                PaneState_MoveFromCenter(*(void**)(p + 0x24 + i * 4), zero, v);
            } else {
                PaneState_MoveFromCenter(*(void**)(p + 0x24 + i * 4), lbl_80543458, lbl_80543458);
            }
        }
        PaneState_MoveFromCenter(*(void**)(p + 0x34), *(f32*)(((u8**)(p + 0x24))[p[0x114]] + 8) - *(f32*)(*(u8**)(p + 0x24) + 8), v);
        fn_8040245C(*(void**)(p + 0x34), 0x3c, 0, (*(u8**)(p + 0x34))[0x28], 1);
        fn_804023D0(*(void**)(p + 0x34), ((J2DPane*)*(void**)(p + 8))->search(0x5061636375723031ULL), (*(u8**)(p + 0x34))[0x28]);
    }
}
extern "C" void fn_803C4330(char* p) {
    s32 state;

    if (*(s32*)(p + 0xb0) > 0) {
        *(s32*)(p + 0xb0) = *(s32*)(p + 0xb0) - 1;
    }
    if (fn_80309C4C(lbl_8053AD30, 0x1300, 1) != 0 || *(s32*)(p + 0xb0) == 0) {
        *(s32*)(p + 0xb0) = -1;
        fn_803CE4CC(p);
        state = 0x117;
        if (lbl_8053AAF8[0x7f] != 0) {
            state = 0x116;
        }
        *(s32*)(p + 0x84) = state;
        FormatMessageAndMeasure(getStringPtr__10J2DTextBoxCFv(((J2DPane*)*(void**)(p + 8))->search(0x5466743031ULL)), *(s32*)(p + 0x84), 0, 0, 0);
        if (*(u32*)(p + 0x84) == 0x60 || *(u32*)(p + 0x84) == 0x64) {
            *(s32*)(p + 0xb0) = 0x5a;
        }
        PaneState_MoveFromCenter(*(void**)(p + 0x50), lbl_80543494, lbl_80543458);
        *(s16*)(*(char**)(p + 0x50) + 0x20) = 0;
        ((J2DPane*)*(void**)(*(u8**)(p + 0x50) + 4))->setAlpha(0);
        fn_804023D0(*(void**)(p + 0x50), ((J2DPane*)*(void**)(p + 8))->search(0x50666375723031ULL), *(u8*)(*(char**)(p + 0x50) + 0x28));
        fn_804023D0(*(void**)(p + 0x50), ((J2DPane*)*(void**)(p + 8))->search(0x50666375723032ULL), *(u8*)(*(char**)(p + 0x50) + 0x28));
        fn_804023D0(*(void**)(p + 0x50), ((J2DPane*)*(void**)(p + 8))->search(0x50666375723033ULL), *(u8*)(*(char**)(p + 0x50) + 0x28));
        fn_804023D0(*(void**)(p + 0x50), ((J2DPane*)*(void**)(p + 8))->search(0x50666375723034ULL), *(u8*)(*(char**)(p + 0x50) + 0x28));
        *(s16*)(*(char**)(p + 0x38) + 0x20) = 0;
        *(s16*)(*(char**)(p + 0x38) + 0x22) = 0;
        *(s16*)(*(char**)(p + 0x38) + 0x26) = 0;
        *(s16*)(*(char**)(p + 0x44) + 0x20) = 0;
        *(s16*)(*(char**)(p + 0x44) + 0x22) = 0;
        *(s16*)(*(char**)(p + 0x44) + 0x26) = 0;
        *(s16*)(*(char**)(p + 0x3c) + 0x20) = 0;
        *(s16*)(*(char**)(p + 0x3c) + 0x22) = 0;
        *(s16*)(*(char**)(p + 0x3c) + 0x26) = 0;
        *(s16*)(*(char**)(p + 0x48) + 0x20) = 0;
        *(s16*)(*(char**)(p + 0x48) + 0x22) = 0;
        *(s16*)(*(char**)(p + 0x48) + 0x26) = 0;
        *(s16*)(*(char**)(p + 0x40) + 0x20) = 0;
        *(s16*)(*(char**)(p + 0x40) + 0x22) = 0;
        *(s16*)(*(char**)(p + 0x40) + 0x26) = 0;
        *(s16*)(*(char**)(p + 0x4c) + 0x20) = 0;
        *(s16*)(*(char**)(p + 0x4c) + 0x22) = 0;
        *(s16*)(*(char**)(p + 0x4c) + 0x26) = 0;
        ((J2DPane*)*(void**)(*(u8**)(p + 0x34) + 4))->setAlpha(0);
        fn_804023D0(*(void**)(p + 0x34), ((J2DPane*)*(void**)(p + 8))->search(0x5061636375723031ULL), *(u8*)(*(char**)(p + 0x34) + 0x28));
        *(s16*)(p + 0xd8) = 0;
        *(s16*)(p + 0xda) = 0;
        p[0x112] = p[0x110];
        p[0x110] = 0x26;
        fn_80458880(lbl_8053AF80, 0xb, -1);
    }
}

#pragma opt_lifetimes on
#pragma opt_propagation off
extern "C" void fn_803C4628(u8* this_) {
    void* pane;
    s32 end;
    u8* tbl=(u8*)lbl_804765D0;
    u8* cfg=lbl_8050DB0C;
    s16 a=*(s16*)(cfg+0x208);
    s16 b=*(s16*)(cfg+0x20a);
    s16 e=*(s16*)(cfg+0x210);
    end=a+b;
    s32 c=*(s16*)(cfg+0x20c);
    s32 d=*(s16*)(cfg+0x20e);
    s32 f=*(s16*)(cfg+0x212);
    if(e<end) e=end;
    s32 total=c+d;
    if(total<e+f) total=e+f;
    *(s16*)(this_+0xd8)+=1;
    if(*(s16*)(this_+0xd8)>a && *(s16*)(this_+0xd8)<=end) {
        fn_80402940(menuSlot((char*)this_,*(s32*)(this_+0xa4)),b,*(f32*)(*(u8**)(this_+0x38)+0xc)-*(f32*)(menuSlot((char*)this_,*(s32*)(this_+0xa4))+0xc),*(f32*)(*(u8**)(this_+0x40)+0xc)-*(f32*)(menuSlot((char*)this_,*(s32*)(this_+0xa4))+0xc),0);
        fn_80402628(menuSlot((char*)this_,*(s32*)(this_+0xa4)),b,menuSlot((char*)this_,*(s32*)(this_+0xa4))[0x28],0);
        {s32 cur=*(s32*)(this_+0xa4); u8* selected; {const u64* keys=(const u64*)(tbl+0x780); pane=((J2DPane*)*(void**)(this_+8))->search(keys[cur]); selected=this_+cur*4; fn_804023D0(*(void**)(selected+0x38),pane,this_[0x125]);}
{const u64* keys=(const u64*)(tbl+0x768); pane=((J2DPane*)*(void**)(this_+8))->search(keys[cur]); fn_804023D0(*(void**)(selected+0x38),pane,this_[0x126]);}
{const u64* keys=(const u64*)(tbl+0x750); pane=((J2DPane*)*(void**)(this_+8))->search(keys[cur]); fn_804023D0(*(void**)(selected+0x38),pane,this_[0x127]);}
{const u64* keys=(const u64*)(tbl+0x6c8); pane=((J2DPane*)*(void**)(this_+8))->search(keys[cur]); fn_804023D0(*(void**)(selected+0x38),pane,this_[0x128]);}
{const u64* keys=(const u64*)(tbl+0x6b0); pane=((J2DPane*)*(void**)(this_+8))->search(keys[cur]); fn_804023D0(*(void**)(selected+0x38),pane,this_[0x129]);}
{const u64* keys=(const u64*)(tbl+0x698); pane=((J2DPane*)*(void**)(this_+8))->search(keys[cur]); fn_804023D0(*(void**)(selected+0x38),pane,this_[0x12a]);}
{const u64* keys=(const u64*)(tbl+0x680); pane=((J2DPane*)*(void**)(this_+8))->search(keys[cur]); fn_804023D0(*(void**)(selected+0x38),pane,this_[0x12b]);}
{const u64* keys=(const u64*)(tbl+0x668); pane=((J2DPane*)*(void**)(this_+8))->search(keys[cur]); fn_804023D0(*(void**)(selected+0x38),pane,this_[0x12c]);}
{const u64* keys=(const u64*)(tbl+0x650); pane=((J2DPane*)*(void**)(this_+8))->search(keys[cur]); fn_804023D0(*(void**)(selected+0x38),pane,this_[0x12d]);}
{const u64* keys=(const u64*)(tbl+0x638); pane=((J2DPane*)*(void**)(this_+8))->search(keys[cur]); fn_804023D0(*(void**)(selected+0x38),pane,this_[0x12e]);}
{const u64* keys=(const u64*)(tbl+0x620); pane=((J2DPane*)*(void**)(this_+8))->search(keys[cur]); fn_804023D0(*(void**)(selected+0x38),pane,this_[0x12f]);}
{const u64* keys=(const u64*)(tbl+0x608); pane=((J2DPane*)*(void**)(this_+8))->search(keys[cur]); fn_804023D0(*(void**)(selected+0x38),pane,this_[0x130]);}
{const u64* keys=(const u64*)(tbl+0x5f0); pane=((J2DPane*)*(void**)(this_+8))->search(keys[cur]); fn_804023D0(*(void**)(selected+0x38),pane,this_[0x131]);}}
        if(*(s16*)(this_+0xd8)==end) {
            PaneState_MoveFromCenter(menuSlot((char*)this_,*(s32*)(this_+0xa4)),lbl_80543498,*(f32*)(*(u8**)(this_+0x38)+0xc)-*(f32*)(menuSlot((char*)this_,*(s32*)(this_+0xa4))+0xc));
            *(s16*)(menuSlot((char*)this_,*(s32*)(this_+0xa4))+0x20)=0;
            ((J2DPane*)*(void**)(menuSlot((char*)this_,*(s32*)(this_+0xa4))+4))->setAlpha(0);
            {s32 cur=*(s32*)(this_+0xa4); u8* selected; {const u64* keys=(const u64*)(tbl+0x780); pane=((J2DPane*)*(void**)(this_+8))->search(keys[cur]); selected=this_+cur*4; fn_804023D0(*(void**)(selected+0x38),pane,this_[0x125]);}
{const u64* keys=(const u64*)(tbl+0x768); pane=((J2DPane*)*(void**)(this_+8))->search(keys[cur]); fn_804023D0(*(void**)(selected+0x38),pane,this_[0x126]);}
{const u64* keys=(const u64*)(tbl+0x750); pane=((J2DPane*)*(void**)(this_+8))->search(keys[cur]); fn_804023D0(*(void**)(selected+0x38),pane,this_[0x127]);}
{const u64* keys=(const u64*)(tbl+0x6c8); pane=((J2DPane*)*(void**)(this_+8))->search(keys[cur]); fn_804023D0(*(void**)(selected+0x38),pane,this_[0x128]);}
{const u64* keys=(const u64*)(tbl+0x6b0); pane=((J2DPane*)*(void**)(this_+8))->search(keys[cur]); fn_804023D0(*(void**)(selected+0x38),pane,this_[0x129]);}
{const u64* keys=(const u64*)(tbl+0x698); pane=((J2DPane*)*(void**)(this_+8))->search(keys[cur]); fn_804023D0(*(void**)(selected+0x38),pane,this_[0x12a]);}
{const u64* keys=(const u64*)(tbl+0x680); pane=((J2DPane*)*(void**)(this_+8))->search(keys[cur]); fn_804023D0(*(void**)(selected+0x38),pane,this_[0x12b]);}
{const u64* keys=(const u64*)(tbl+0x668); pane=((J2DPane*)*(void**)(this_+8))->search(keys[cur]); fn_804023D0(*(void**)(selected+0x38),pane,this_[0x12c]);}
{const u64* keys=(const u64*)(tbl+0x650); pane=((J2DPane*)*(void**)(this_+8))->search(keys[cur]); fn_804023D0(*(void**)(selected+0x38),pane,this_[0x12d]);}
{const u64* keys=(const u64*)(tbl+0x638); pane=((J2DPane*)*(void**)(this_+8))->search(keys[cur]); fn_804023D0(*(void**)(selected+0x38),pane,this_[0x12e]);}
{const u64* keys=(const u64*)(tbl+0x620); pane=((J2DPane*)*(void**)(this_+8))->search(keys[cur]); fn_804023D0(*(void**)(selected+0x38),pane,this_[0x12f]);}
{const u64* keys=(const u64*)(tbl+0x608); pane=((J2DPane*)*(void**)(this_+8))->search(keys[cur]); fn_804023D0(*(void**)(selected+0x38),pane,this_[0x130]);}
{const u64* keys=(const u64*)(tbl+0x5f0); pane=((J2DPane*)*(void**)(this_+8))->search(keys[cur]); fn_804023D0(*(void**)(selected+0x38),pane,this_[0x131]);}}
            *(s16*)(menuSlot((char*)this_,*(s32*)(this_+0xa4))+0x26)=0;
            *(s32*)(this_+0x84)=0x60;
            FormatMessageAndMeasure(getStringPtr__10J2DTextBoxCFv(((J2DPane*)*(void**)(this_+8))->search(0x5466743031ULL)),*(s32*)(this_+0x84),0,0,0);
            if(*(u32*)(this_+0x84)==0x60 || *(u32*)(this_+0x84)==0x64) *(s32*)(this_+0xb0)=0x5a;
            fn_803CE4CC((char*)this_);
            *(s32*)(this_+0x80)=0;
        }
        bool enabled=(this_[0x115] & (u8)(1<<*(s32*)(this_+0xa4))) != 0;
        if (enabled) {
            ((void (*)(char*,f32))fn_803BC6F0)((char*)this_,lbl_80543478-(f32)(*(s16*)(this_+0xd8)-a)/(f32)b);
        }
    }
    if(*(s16*)(this_+0xd8)>c) {
        ((Fn5Fn)fn_80402B10)(*(void**)(this_+0x20),d,0,lbl_80543458,lbl_80543498);
        fn_80402628(*(void**)(this_+0x20),d,(*(u8**)(this_+0x20))[0x28],0);
        s32 i;
        const u8* key;
        i=0;
        key=tbl+0x368;
        for(;i<9;i++,key+=8) fn_804023D0(*(void**)(this_+0x20),((J2DPane*)*(void**)(this_+4))->search(*(u64*)key),this_[0x196+i]);
    }
    if(*(s16*)(this_+0xd8)>e) {
        ((Fn5Fn)fn_80402B10)(menuSlot((char*)this_,*(s32*)(this_+0xa4)),f,0,lbl_80543498,lbl_80543458);
        ((void (*)(void*,s16,u8,u8))fn_80402628)(menuSlot((char*)this_,*(s32*)(this_+0xa4)),f,0,menuSlot((char*)this_,*(s32*)(this_+0xa4))[0x28]);
        {s32 cur=*(s32*)(this_+0xa4); u8* selected; {const u64* keys=(const u64*)(tbl+0x780); pane=((J2DPane*)*(void**)(this_+8))->search(keys[cur]); selected=this_+cur*4; fn_804023D0(*(void**)(selected+0x38),pane,this_[0x125]);}
{const u64* keys=(const u64*)(tbl+0x768); pane=((J2DPane*)*(void**)(this_+8))->search(keys[cur]); fn_804023D0(*(void**)(selected+0x38),pane,this_[0x126]);}
{const u64* keys=(const u64*)(tbl+0x750); pane=((J2DPane*)*(void**)(this_+8))->search(keys[cur]); fn_804023D0(*(void**)(selected+0x38),pane,this_[0x127]);}
{const u64* keys=(const u64*)(tbl+0x6c8); pane=((J2DPane*)*(void**)(this_+8))->search(keys[cur]); fn_804023D0(*(void**)(selected+0x38),pane,this_[0x128]);}
{const u64* keys=(const u64*)(tbl+0x6b0); pane=((J2DPane*)*(void**)(this_+8))->search(keys[cur]); fn_804023D0(*(void**)(selected+0x38),pane,this_[0x129]);}
{const u64* keys=(const u64*)(tbl+0x698); pane=((J2DPane*)*(void**)(this_+8))->search(keys[cur]); fn_804023D0(*(void**)(selected+0x38),pane,this_[0x12a]);}
{const u64* keys=(const u64*)(tbl+0x680); pane=((J2DPane*)*(void**)(this_+8))->search(keys[cur]); fn_804023D0(*(void**)(selected+0x38),pane,this_[0x12b]);}
{const u64* keys=(const u64*)(tbl+0x668); pane=((J2DPane*)*(void**)(this_+8))->search(keys[cur]); fn_804023D0(*(void**)(selected+0x38),pane,this_[0x12c]);}
{const u64* keys=(const u64*)(tbl+0x650); pane=((J2DPane*)*(void**)(this_+8))->search(keys[cur]); fn_804023D0(*(void**)(selected+0x38),pane,this_[0x12d]);}
{const u64* keys=(const u64*)(tbl+0x638); pane=((J2DPane*)*(void**)(this_+8))->search(keys[cur]); fn_804023D0(*(void**)(selected+0x38),pane,this_[0x12e]);}
{const u64* keys=(const u64*)(tbl+0x620); pane=((J2DPane*)*(void**)(this_+8))->search(keys[cur]); fn_804023D0(*(void**)(selected+0x38),pane,this_[0x12f]);}
{const u64* keys=(const u64*)(tbl+0x608); pane=((J2DPane*)*(void**)(this_+8))->search(keys[cur]); fn_804023D0(*(void**)(selected+0x38),pane,this_[0x130]);}
{const u64* keys=(const u64*)(tbl+0x5f0); pane=((J2DPane*)*(void**)(this_+8))->search(keys[cur]); fn_804023D0(*(void**)(selected+0x38),pane,this_[0x131]);}}
    }
    if(*(s16*)(this_+0xd8)>total) {this_[0x112]=this_[0x110];this_[0x110]=0x24;}
}
#pragma opt_strength_reduction on
#pragma opt_propagation on
#pragma opt_lifetimes on
// State handler FILE_SELECT_ERASE_FILE: erases the selected save file. The file's panels (or its message box)
// and the two buttons slide away and fade out, then the message box comes in; when the animation is over the
// file is reset to its defaults and the writing of the save data to the memory card starts.
extern "C" void fn_803C5190(u8* p) {
    FileSelectMenu* menu = (FileSelectMenu*)p;
    const u8* timing = lbl_8050DB0C;
    s16 slideOutStart = *(s16*)(timing + 0x21c);
    s16 slideOutFrames = *(s16*)(timing + 0x21e);
    s16 buttonStart = *(s16*)(timing + 0x220);
    s16 buttonFrames = *(s16*)(timing + 0x222);
    s16 buttonDelay = *(s16*)(timing + 0x224);
    s16 messageStart = *(s16*)(timing + 0x226);
    s16 messageFrames = *(s16*)(timing + 0x228);
    s32 slideOutEnd = slideOutStart + slideOutFrames;
    s32 end = buttonStart + buttonFrames + buttonDelay;
    s32 i;

    if (messageStart < slideOutEnd) {
        messageStart = slideOutEnd;
    }
    if (end < messageStart + messageFrames) {
        end = messageStart + messageFrames;
    }

    menu->mFrame = menu->mFrame + 1;
    if (menu->mFrame > slideOutStart && menu->mFrame <= slideOutEnd) {
        if ((menu->mMessageFiles & (u8)(1 << menu->mSelectedFile)) != 0) {
            ((Fn5Fn)fn_80402B10)(menu->mMessageBoxPane, slideOutFrames, 0, lbl_80543458, lbl_80543498);
            fn_80402628(menu->mMessageBoxPane, slideOutFrames, menu->mMessageBoxPane->alpha, 0);
            bindPanes(p, 4, 0x20, 0, sMessageBoxNames, 9, 0x196);
            if (menu->mFrame == slideOutEnd) {
                PaneState_MoveFromCenter(menu->mMessageBoxPane, lbl_80543498, lbl_80543458);
                menu->mMessageBoxPane->field20 = 0;
                menu->mMessageBoxPane->pane->setAlpha(0);
                bindPanes(p, 4, 0x20, 0, sMessageBoxNames, 9, 0x196);
                menu->mMessageBoxPane->alphaFrame = 0;
            }
        } else {
            ((Fn5Fn)fn_80402B10)(menu->mInfoPanes[0], slideOutFrames, 0, lbl_80543458, lbl_80543498);
            fn_80402628(menu->mInfoPanes[0], slideOutFrames, menu->mInfoPanes[0]->alpha, 0);
            ((Fn5Fn)fn_80402B10)(menu->mInfoPanes[1], slideOutFrames, 0, lbl_80543458, lbl_80543498);
            fn_80402628(menu->mInfoPanes[1], slideOutFrames, menu->mInfoPanes[1]->alpha, 0);
            ((Fn5Fn)fn_80402B10)(menu->mInfoPanes[2], slideOutFrames, 0, lbl_80543458, lbl_80543498);
            fn_80402628(menu->mInfoPanes[2], slideOutFrames, menu->mInfoPanes[2]->alpha, 0);
            bindPanes(p, 4, 0x14, 0, sPanelNames, 0x51, 0x132);
            bindPanes(p, 8, 0x14, 0, sPanelFrontNames, 0x13, 0x183);
        }
        if (menu->mFrame == slideOutEnd) {
            menu->mPromptId = 0x5f;
            FormatMessageAndMeasure(getStringPtr__10J2DTextBoxCFv(menu->mMainScreen->search(0x5466743031ULL)), menu->mPromptId, 0, 0, 0); // 'Tft01'
            if ((u32)menu->mPromptId == 0x60 || (u32)menu->mPromptId == 0x64) {
                menu->mPromptTimer = 90;
            }
            FormatMessageAndMeasure(getStringPtr__10J2DTextBoxCFv(menu->mPanelScreen->search(0x5464623031ULL)), 0x67, 0, 0, 0); // 'Tdb01'
        }
    }
    for (s32 row = 0; row < 2; row++) {
        // p + row * 4 + 0x24 is mButtonPanes[row], p[0x19f + i] is mButtonAlphas[i]
        if (menu->mFrame > buttonStart + row * buttonDelay) {
            fn_80402940(*(void**)(p + row * 4 + 0x24), buttonFrames, lbl_80543458, lbl_8054349C, 0);
            fn_80402628(*(void**)(p + row * 4 + 0x24), buttonFrames, (*(PaneState**)(p + row * 4 + 0x24))->alpha, 0);
            switch (row) {
            case 0: {
                const u64* name;
                for (i = 0, name = sStartButtonNames; i < 4; i++, name++) {
                    fn_804023D0(*(void**)(p + row * 4 + 0x24), menu->mMainScreen->search(*name), p[0x19f + i]);
                }
                break;
            }
            case 1: {
                const u64* name;
                for (i = 0, name = sCopyButtonNames; i < 4; i++, name++) {
                    fn_804023D0(*(void**)(p + row * 4 + 0x24), menu->mMainScreen->search(*name), p[0x19f + i]);
                }
                break;
            }
            case 2: {
                const u64* name;
                for (i = 0, name = sDeleteButtonNames; i < 4; i++, name++) {
                    fn_804023D0(*(void**)(p + row * 4 + 0x24), menu->mMainScreen->search(*name), p[0x19f + i]);
                }
                break;
            }
            case 3: {
                const u64* name;
                for (i = 0, name = sBackButtonNames; i < 4; i++, name++) {
                    fn_804023D0(*(void**)(p + row * 4 + 0x24), menu->mMainScreen->search(*name), p[0x19f + i]);
                }
                break;
            }
            }
        }
    }
    if (menu->mFrame > messageStart) {
        ((Fn5Fn)fn_80402B10)(menu->mMessageBoxPane, messageFrames, 0, lbl_80543498, lbl_80543458);
        fn_80402628(menu->mMessageBoxPane, messageFrames, 0, menu->mMessageBoxPane->alpha);
        const u64* name;
        for (i = 0, name = sMessageBoxNames; i < 9; i++, name++) {
            fn_804023D0(menu->mMessageBoxPane, menu->mPanelScreen->search(*name), p[0x196 + i]);
        }
    }
    if (menu->mFrame > end) {
        // Reset the file, update its checksum, and write all three files.
        fn_803B933C(lbl_8050EC80, menu->mSaveFiles, menu->mSelectedFile);
        fn_803BACF8(menu->mSaveFiles, (u8)(u32)menu->mSelectedFile);
        fn_803B9CCC(lbl_8051C1A0, menu->mSaveFiles, FILE_SELECT_SAVE_SIZE, 0);
        menu->mPreviousState = menu->mState;
        menu->mState = FILE_SELECT_ERASE_WRITE;
    }
}
extern "C" void fn_803C579C(char* this_) {
    s32 r = fn_803B9BDC(lbl_8051C1A0);
    if (r == 2) {
        *(u32*)(this_ + 0x84) = 0;
        *(u32*)(this_ + 0x80) = 0x68;
        *(u8*)(this_ + 0x112) = *(u8*)(this_ + 0x110);
        *(u8*)(this_ + 0x110) = 0;
    } else if (r == 1) {
        fn_803BF004(this_);
    }
}

extern "C" void fn_803C5808(u8* p) {
    const u8* timing = lbl_8050DB0C;
    s16 a = *(s16*)(timing + 0x17c);
    s16 b = *(s16*)(timing + 0x17e);
    s16 c = *(s16*)(timing + 0x180);
    s16 d = *(s16*)(timing + 0x182);
    s16 e = *(s16*)(timing + 0x184);
    s16 f = *(s16*)(timing + 0x186);
    s16 g = *(s16*)(timing + 0x188);
    s16 h = *(s16*)(timing + 0x18a);
    s32 lim = a + b + c;
    s32 i;

    if (lim < d + e) {
        lim = d + e;
    }
    if (lim < f + g + h * 3) {
        lim = f + g + h * 3;
    }

    s32 list[2];
    s32* order = list;
    s32* out = order;
    for (s32 n = 0; n < 3; n++) {
        if (n != *(s32*)(p + 0xa4)) {
            *out++ = n;
        }
    }

    *(s16*)(p + 0xd8) = *(s16*)(p + 0xd8) + 1;
    for (i = 0; i < 2; i++, order++) {
        if (*(s16*)(p + 0xd8) > a + i * c) {
            s32 slot;
            ((Fn5Fn)fn_80402B10)(*(void**)(p + *order * 4 + 0x38), b, 0, lbl_80543458, lbl_80543498);
            fn_80402628(*(void**)(p + *order * 4 + 0x38), b, *(u8*)(*(u8**)(p + *order * 4 + 0x38) + 0x28), 0);
            slot = *order;
            fn_804023D0(*(void**)(p + slot * 4 + 0x38), (*(J2DPane**)(p + 8))->search(sFileFairyNames[slot]), p[0x125]);
            fn_804023D0(*(void**)(p + slot * 4 + 0x38), (*(J2DPane**)(p + 8))->search(sFileLevelNames[slot]), p[0x126]);
            fn_804023D0(*(void**)(p + slot * 4 + 0x38), (*(J2DPane**)(p + 8))->search(sFileDateNames[slot]), p[0x127]);
            fn_804023D0(*(void**)(p + slot * 4 + 0x38), (*(J2DPane**)(p + 8))->search(sFileFrame01[slot]), p[0x128]);
            fn_804023D0(*(void**)(p + slot * 4 + 0x38), (*(J2DPane**)(p + 8))->search(sFileFrame02[slot]), p[0x129]);
            fn_804023D0(*(void**)(p + slot * 4 + 0x38), (*(J2DPane**)(p + 8))->search(sFileFrame03[slot]), p[0x12a]);
            fn_804023D0(*(void**)(p + slot * 4 + 0x38), (*(J2DPane**)(p + 8))->search(sFileFrame04[slot]), p[0x12b]);
            fn_804023D0(*(void**)(p + slot * 4 + 0x38), (*(J2DPane**)(p + 8))->search(sFileFrame05[slot]), p[0x12c]);
            fn_804023D0(*(void**)(p + slot * 4 + 0x38), (*(J2DPane**)(p + 8))->search(sFileBack01[slot]), p[0x12d]);
            fn_804023D0(*(void**)(p + slot * 4 + 0x38), (*(J2DPane**)(p + 8))->search(sFileBack02[slot]), p[0x12e]);
            fn_804023D0(*(void**)(p + slot * 4 + 0x38), (*(J2DPane**)(p + 8))->search(sFileBack03[slot]), p[0x12f]);
            fn_804023D0(*(void**)(p + slot * 4 + 0x38), (*(J2DPane**)(p + 8))->search(sFileBack04[slot]), p[0x130]);
            fn_804023D0(*(void**)(p + slot * 4 + 0x38), (*(J2DPane**)(p + 8))->search(sFileBack05[slot]), p[0x131]);
            ((Fn5Fn)fn_80402B10)(*(void**)(p + *order * 4 + 0x44), b, 0, lbl_80543458, lbl_80543498);
            fn_80402628(*(void**)(p + *order * 4 + 0x44), b, *(u8*)(*(u8**)(p + *order * 4 + 0x44) + 0x28), 0);
            slot = *order;
            fn_804023D0(*(void**)(p + slot * 4 + 0x44), (*(J2DPane**)(p + 8))->search(sTitle01[slot]), p[0x118]);
            fn_804023D0(*(void**)(p + slot * 4 + 0x44), (*(J2DPane**)(p + 8))->search(sTitleFrame01[slot]), p[0x119]);
            fn_804023D0(*(void**)(p + slot * 4 + 0x44), (*(J2DPane**)(p + 8))->search(sTitleFrame02[slot]), p[0x11a]);
            fn_804023D0(*(void**)(p + slot * 4 + 0x44), (*(J2DPane**)(p + 8))->search(sTitleFrame03[slot]), p[0x11b]);
            fn_804023D0(*(void**)(p + slot * 4 + 0x44), (*(J2DPane**)(p + 8))->search(sTitleFrame04[slot]), p[0x11c]);
            fn_804023D0(*(void**)(p + slot * 4 + 0x44), (*(J2DPane**)(p + 8))->search(sTitleFrame05[slot]), p[0x11d]);
            fn_804023D0(*(void**)(p + slot * 4 + 0x44), (*(J2DPane**)(p + 8))->search(sTitleBack01[slot]), p[0x11e]);
            fn_804023D0(*(void**)(p + slot * 4 + 0x44), (*(J2DPane**)(p + 8))->search(sTitleBack02[slot]), p[0x11f]);
            fn_804023D0(*(void**)(p + slot * 4 + 0x44), (*(J2DPane**)(p + 8))->search(sTitleBack03[slot]), p[0x120]);
            fn_804023D0(*(void**)(p + slot * 4 + 0x44), (*(J2DPane**)(p + 8))->search(sTitleBack04[slot]), p[0x121]);
            fn_804023D0(*(void**)(p + slot * 4 + 0x44), (*(J2DPane**)(p + 8))->search(sTitleBack05[slot]), p[0x122]);
            fn_804023D0(*(void**)(p + slot * 4 + 0x44), (*(J2DPane**)(p + 8))->search(sTitleBack06[slot]), p[0x123]);
            fn_804023D0(*(void**)(p + slot * 4 + 0x44), (*(J2DPane**)(p + 8))->search(sTitleBack07[slot]), p[0x124]);
        }
    }

    if (*(s32*)(p + 0xa4) != 0 && *(s16*)(p + 0xd8) > a) {
        MenuSlots38* files = (MenuSlots38*)p;
        MenuSlots44* titles = (MenuSlots44*)p;
        fn_80402940(files->slot[*(s32*)(p + 0xa4)], b, lbl_80543458,
                    paneOffsetX(files->slot[0], files->slot[*(s32*)(p + 0xa4)]), 0);
        fn_80402940(titles->slot[*(s32*)(p + 0xa4)], b, lbl_80543458,
                    paneOffsetX(titles->slot[0], titles->slot[*(s32*)(p + 0xa4)]), 0);
    }

    if (*(s16*)(p + 0xd8) > d) {
        setFade(*(void**)(p + 0x20), e, 0, lbl_80543498, lbl_80543458);
        fn_80402628(*(void**)(p + 0x20), e, 0, *(u8*)(*(u8**)(p + 0x20) + 0x28));
        bindPanes(p, 4, 0x20, 0, sMessageBoxNames, 9, 0x196);
    }

    for (s32 row = 0; row < 2; row++) {
        if (*(s16*)(p + 0xd8) > f + row * h) {
            ((Fn5Fn)fn_80402940)(*(void**)(p + row * 4 + 0x24), g, 0, lbl_8054349C, lbl_80543458);
            fn_80402628(*(void**)(p + row * 4 + 0x24), g, 0, *(u8*)(*(u8**)(p + row * 4 + 0x24) + 0x28));
            switch (row) {
            case 0:
                bindPanes(p, 8, 0x24, row, sStartButtonNames, 4, 0x19f);
                break;
            case 1:
                bindPanes(p, 8, 0x24, row, sCopyButtonNames, 4, 0x19f);
                break;
            case 2:
                bindPanes(p, 8, 0x24, row, sDeleteButtonNames, 4, 0x19f);
                break;
            case 3:
                bindPanes(p, 8, 0x24, row, sBackButtonNames, 4, 0x19f);
                break;
            }
        }
    }
    if (*(s16*)(p + 0xd8) > lim) {
        p[0x112] = p[0x110];
        p[0x110] = 0x25;
    }
}
#pragma opt_loop_invariants reset
extern "C" void fn_803C61C4(u8* p) {
    s16 sVar;
    s32 E;
    s32 F;
    u8* tbl;
    s32 off;
    u8* q;
    s32 B;
    s32 C;
    s32 hi;
    s16 A;
    s32 i;
    s32 EF;
    s32 start;
    s32 j;
    s32 lo;
    s32 n;

    tbl = (u8*)lbl_804765D0;
    A = *(s16*)(lbl_8050DB0C + 0x1e2);
    B = *(s16*)(lbl_8050DB0C + 0x1e4);
    C = *(s16*)(lbl_8050DB0C + 0x1e0);
    sVar = *(s16*)(lbl_8050DB0C + 0x1e6);
    E = *(s16*)(lbl_8050DB0C + 0x1e8);
    F = *(s16*)(lbl_8050DB0C + 0x1ea);
    n = B + A;
    n += 1;
    n += C;
    if (sVar < n) {
        sVar = n;
    }
    start = sVar;
    EF = E + F;
    EF += start;
    *(s16*)(p + 0xd8) += 1;
    if (p[0x112] != 5) {
        q = p;
        off = 0;
        for (i = 0; i < 4; i++) {
            lo = C + off;
            if (*(s16*)(p + 0xd8) > lo && *(s16*)(p + 0xd8) <= (hi = A + lo)) {
                fn_80402940(*(void**)(q + 0x24), A, lbl_80543458, lbl_8054349C, 0);
                fn_80402628(*(void**)(q + 0x24), A, *(u8*)(*(u8**)(q + 0x24) + 0x28), 0);
                switch (i) {
                case 0:
                    {
                        s32 k = 0;
                        u8* t = tbl + 0x7f8;
                        for (; k < 4; ++k, t += 8) {
                            void* object = *(void**)(p + 8);
                            void* result = ((J2DPane*)object)->search(*(u64*)t);
                            fn_804023D0(*(void**)(q + 0x24), result, p[k + 0x19f]);
                        }
                    }
                    break;
                case 1:
                    {
                        s32 k = 0;
                        u8* t = tbl + 0x7d8;
                        for (; k < 4; ++k, t += 8) {
                            void* object = *(void**)(p + 8);
                            void* result = (*(TextBoxVt15**)object)->v15(object, *(u64*)t);
                            fn_804023D0(*(void**)(q + 0x24), result, p[k + 0x19f]);
                        }
                    }
                    break;
                case 2:
                    {
                        s32 k = 0;
                        u8* t = tbl + 0x7b8;
                        for (; k < 4; ++k, t += 8) {
                            void* object = *(void**)(p + 8);
                            void* result = (*(TextBoxVt15**)object)->v15(object, *(u64*)t);
                            fn_804023D0(*(void**)(q + 0x24), result, p[k + 0x19f]);
                        }
                    }
                    break;
                case 3:
                    {
                        s32 k = 0;
                        u8* t = tbl + 0x798;
                        for (; k < 4; ++k, t += 8) {
                            void* object = *(void**)(p + 8);
                            void* result = (*(TextBoxVt15**)object)->v15(object, *(u64*)t);
                            fn_804023D0(*(void**)(q + 0x24), result, p[k + 0x19f]);
                        }
                    }
                    break;
                }
                if (*(s16*)(p + 0xd8) == hi) {
                    if (i == 0) {
                        char* s = getStringPtr__10J2DTextBoxCFv(((J2DPane*)*(void**)(p + 0x8))->search( 0x547374723031ULL));
                        FormatMessageAndMeasure(s, 0x11e, 0, 0, 0);
                        *(s16*)(*(u8**)(q + 0x24) + 0x22) = 0;
                        *(s16*)(*(u8**)(q + 0x24) + 0x26) = 0;
                    } else if (i == 1) {
                        char* s = getStringPtr__10J2DTextBoxCFv(((J2DPane*)*(void**)(p + 0x8))->search( 0x54636F703031ULL));
                        FormatMessageAndMeasure(s, 0x11f, 0, 0, 0);
                        *(s16*)(*(u8**)(q + 0x24) + 0x22) = 0;
                        *(s16*)(*(u8**)(q + 0x24) + 0x26) = 0;
                    }
                }
            }
            off += B;
            q += 4;
        }
    }

    q = p;
    off = 0;
    for (j = 0; j < 2; j++) {
        if (*(s16*)(p + 0xd8) > start + off) {
            fn_80402940(*(void**)(q + 0x24), E, lbl_8054349C, lbl_80543458, 0);
            fn_80402628(*(void**)(q + 0x24), E, 0, *(u8*)(*(u8**)(q + 0x24) + 0x28));
            switch (j) {
            case 0:
                {
                        s32 k = 0;
                        u8* t = tbl + 0x7f8;
                        for (; k < 4; ++k, t += 8) {
                            void* object = *(void**)(p + 8);
                            void* result = (*(TextBoxVt15**)object)->v15(object, *(u64*)t);
                            fn_804023D0(*(void**)(q + 0x24), result, p[k + 0x19f]);
                        }
                    }
                break;
            case 1:
                {
                        s32 k = 0;
                        u8* t = tbl + 0x7d8;
                        for (; k < 4; ++k, t += 8) {
                            void* object = *(void**)(p + 8);
                            void* result = (*(TextBoxVt15**)object)->v15(object, *(u64*)t);
                            fn_804023D0(*(void**)(q + 0x24), result, p[k + 0x19f]);
                        }
                    }
                break;
            case 2:
                {
                        s32 k = 0;
                        u8* t = tbl + 0x7b8;
                        for (; k < 4; ++k, t += 8) {
                            void* object = *(void**)(p + 8);
                            void* result = (*(TextBoxVt15**)object)->v15(object, *(u64*)t);
                            fn_804023D0(*(void**)(q + 0x24), result, p[k + 0x19f]);
                        }
                    }
                break;
            case 3:
                {
                        s32 k = 0;
                        u8* t = tbl + 0x798;
                        for (; k < 4; ++k, t += 8) {
                            void* object = *(void**)(p + 8);
                            void* result = (*(TextBoxVt15**)object)->v15(object, *(u64*)t);
                            fn_804023D0(*(void**)(q + 0x24), result, p[k + 0x19f]);
                        }
                    }
                break;
            }
        }
        off += F;
        q += 4;
    }
    if (*(s16*)(p + 0xd8) > EF) {
        p[0x112] = p[0x110];
        p[0x110] = 0x25;
    }
}
#pragma opt_strength_reduction reset
extern "C" u8 lbl_8050DB0C[];
extern "C" u8 fn_80402940(void* p, s32 id, f32 a, f32 b, s32 c);
extern "C" void fn_803BC6F0(char* this_, u32 a, f32 t);
#pragma opt_strength_reduction on
#pragma opt_propagation on
#pragma opt_lifetimes on
extern "C" void fn_803C6690(char* p) {
    s32 start = *(s16*)(lbl_8050DB0C + 0x1cc);
    s32 dur = *(s16*)(lbl_8050DB0C + 0x1ce);
    s32 end = start + dur;
    s32 i;
    *(s16*)(p + 0xd8) += 1;
    if (*(s16*)(p + 0xd8) > start) {
        for (i = 0; i < 3; i++) {
            fn_80402940(*(void**)(p + 0x38 + i * 4), dur, *(f32*)(p + 0x70 + i * 4), 0.0f, 0);
            fn_80402940(*(void**)(p + 0x44 + i * 4), dur, *(f32*)(p + 0x64 + i * 4), 0.0f, 0);
        }
        fn_803BC6F0(p, *(u32*)(p + 0xa4), 1.0f - (f32)(*(s16*)(p + 0xd8) - start) / (f32)dur);
    }
    if (*(s16*)(p + 0xd8) > end) {
        p[0x112] = p[0x110];
        p[0x110] = 5;
    }
}

extern "C" void fn_803C6798(u8* p) {
    u8* base = (u8*)lbl_804765D0;
    s16 t1b8 = *(s16*)(lbl_8050DB0C + 0x1b8);
    s16 t1ba = *(s16*)(lbl_8050DB0C + 0x1ba);
    s16 t1c2 = *(s16*)(lbl_8050DB0C + 0x1c2);
    s16 t1c4 = *(s16*)(lbl_8050DB0C + 0x1c4);
    s32 m = t1b8 + t1ba;
    tu803C_max(&m, *(s16*)(lbl_8050DB0C + 0x1bc) + *(s16*)(lbl_8050DB0C + 0x1be) + *(s16*)(lbl_8050DB0C + 0x1c0));
    tu803C_max(&m, t1c2 + t1c4);
    (*(s16*)(p + 0xd8))++;
    if (*(s16*)(p + 0xd8) > t1b8) {
        s32 j;
        u8* kq;
        PaneState_MoveFromCenter(*(void**)(p + 0x14), lbl_80543458, *(f32*)(*(u8**)(p + 0x3c) + 0xc) - *(f32*)(*(u8**)(p + 0x38) + 0xc));
        setFade(*(void**)(p + 0x14), t1ba, 0, lbl_80543458, lbl_80543498);
        fn_80402628(*(void**)(p + 0x14), t1ba, (*(u8**)(p + 0x14))[0x28], 0);
        PaneState_MoveFromCenter(*(void**)(p + 0x18), lbl_80543458, *(f32*)(*(u8**)(p + 0x3c) + 0xc) - *(f32*)(*(u8**)(p + 0x38) + 0xc));
        setFade(*(void**)(p + 0x18), t1ba, 0, lbl_80543458, lbl_80543498);
        fn_80402628(*(void**)(p + 0x18), t1ba, (*(u8**)(p + 0x18))[0x28], 0);
        PaneState_MoveFromCenter(*(void**)(p + 0x1c), lbl_80543458, *(f32*)(*(u8**)(p + 0x3c) + 0xc) - *(f32*)(*(u8**)(p + 0x38) + 0xc));
        setFade(*(void**)(p + 0x1c), t1ba, 0, lbl_80543458, lbl_80543498);
        fn_80402628(*(void**)(p + 0x1c), t1ba, (*(u8**)(p + 0x1c))[0x28], 0);
        for (j = 0, kq = base + 0x48; j < 0x51; j++, kq += 8) {
            fn_804023D0(*(void**)(p + 0x14), keyObj(*(void**)(p + 4), *(u64*)kq), p[0x132 + j]);
        }
        for (j = 0, kq = base + 0x2d0; j < 0x13; j++, kq += 8) {
            fn_804023D0(*(void**)(p + 0x14), keyObj(*(void**)(p + 8), *(u64*)kq), p[0x183 + j]);
        }
    }
    if (*(s16*)(p + 0xd8) > t1c2) {
        s32 i;
        for (i = 0; i < 3; i++) {
            if (i != *(s32*)(p + 0xa4) && i != *(s32*)(p + 0xa0)) {
                PaneState_MoveFromCenter(*(void**)(p + i * 4 + 0x38), lbl_80543458, lbl_80543458);
                PaneState_MoveFromCenter(*(void**)(p + i * 4 + 0x44), lbl_80543458, lbl_80543458);
                setFade(*(void**)(p + i * 4 + 0x38), t1c4, 0, lbl_80543498, lbl_80543458);
                fn_80402628(*(void**)(p + i * 4 + 0x38), t1c4, 0, (*(u8**)(p + i * 4 + 0x38))[0x28]);
                tu803C_setCell2(p, base, 0x38, i, 0x780, 0x125);
                tu803C_setCell2(p, base, 0x38, i, 0x768, 0x126);
                tu803C_setCell2(p, base, 0x38, i, 0x750, 0x127);
                tu803C_setCell2(p, base, 0x38, i, 0x6c8, 0x128);
                tu803C_setCell2(p, base, 0x38, i, 0x6b0, 0x129);
                tu803C_setCell2(p, base, 0x38, i, 0x698, 0x12a);
                tu803C_setCell2(p, base, 0x38, i, 0x680, 0x12b);
                tu803C_setCell2(p, base, 0x38, i, 0x668, 0x12c);
                tu803C_setCell2(p, base, 0x38, i, 0x650, 0x12d);
                tu803C_setCell2(p, base, 0x38, i, 0x638, 0x12e);
                tu803C_setCell2(p, base, 0x38, i, 0x620, 0x12f);
                tu803C_setCell2(p, base, 0x38, i, 0x608, 0x130);
                tu803C_setCell2(p, base, 0x38, i, 0x5f0, 0x131);
                setFade(*(void**)(p + i * 4 + 0x44), t1c4, 0, lbl_80543498, lbl_80543458);
                fn_80402628(*(void**)(p + i * 4 + 0x44), t1c4, 0, (*(u8**)(p + i * 4 + 0x44))[0x28]);
                tu803C_setCell2(p, base, 0x44, i, 0x5d8, 0x118);
                tu803C_setCell2(p, base, 0x44, i, 0x5c0, 0x119);
                tu803C_setCell2(p, base, 0x44, i, 0x5a8, 0x11a);
                tu803C_setCell2(p, base, 0x44, i, 0x590, 0x11b);
                tu803C_setCell2(p, base, 0x44, i, 0x578, 0x11c);
                tu803C_setCell2(p, base, 0x44, i, 0x560, 0x11d);
                tu803C_setCell2(p, base, 0x44, i, 0x548, 0x11e);
                tu803C_setCell2(p, base, 0x44, i, 0x530, 0x11f);
                tu803C_setCell2(p, base, 0x44, i, 0x518, 0x120);
                tu803C_setCell2(p, base, 0x44, i, 0x500, 0x121);
                tu803C_setCell2(p, base, 0x44, i, 0x4e8, 0x122);
                tu803C_setCell2(p, base, 0x44, i, 0x4d0, 0x123);
                tu803C_setCell2(p, base, 0x44, i, 0x4b8, 0x124);
            } else {
                fn_80402940(*(void**)(p + i * 4 + 0x38), t1c4, *(f32*)(p + i * 4 + 0x70), lbl_80543458, 0);
                fn_80402940(*(void**)(p + i * 4 + 0x44), t1c4, *(f32*)(p + i * 4 + 0x64), lbl_80543458, 0);
            }
        }
    }
    if (*(s16*)(p + 0xd8) > m) {
        p[0x112] = p[0x110];
        p[0x110] = 5;
    }
}

#pragma opt_lifetimes off
extern "C" void fn_803C70B8(u8* p) {
    u8* base = (u8*)lbl_804765D0;
    s32 t1b8 = *(s16*)(lbl_8050DB0C + 0x1b8);
    s32 t1ba = *(s16*)(lbl_8050DB0C + 0x1ba);
    s32 t1be=*(s16*)(lbl_8050DB0C+0x1be);
    s32 t1c0=*(s16*)(lbl_8050DB0C+0x1c0);
    s32 t1bc=*(s16*)(lbl_8050DB0C+0x1bc);
    s16 t1c2 = *(s16*)(lbl_8050DB0C + 0x1c2);
    s32 t1c4 = *(s16*)(lbl_8050DB0C + 0x1c4);
    s32 m = t1b8 + t1ba;
    s32 other=t1be+t1c0;
    other=t1bc+other;
    tu803C_max(&m, other);
    tu803C_max(&m, t1c2 + t1c4);
    (*(s16*)(p + 0xd8))++;
    if (*(s16*)(p + 0xd8) > t1b8) {
        s32 j;
        u8* kq;
        if (p[0x115] & (u8)(1 << *(u32*)(p + 0xa0))) {
            PaneState_MoveFromCenter(*(void**)(p+0x20),lbl_80543458,*(f32*)(*(u8**)(p+0x3c)+0xc)-*(f32*)(*(u8**)(p+0x38)+0xc));
            setFade(*(void**)(p+0x20),t1ba,0,lbl_80543458,lbl_80543498);
            fn_80402628(*(void**)(p+0x20),t1ba,(*(u8**)(p+0x20))[0x28],0);
            for(j=0,kq=base+0x368;j<9;j++,kq+=8) fn_804023D0(*(void**)(p+0x20),keyObj(*(void**)(p+4),*(u64*)kq),p[0x196+j]);
        } else {
        PaneState_MoveFromCenter(*(void**)(p + 0x14), lbl_80543458, *(f32*)(*(u8**)(p + 0x3c) + 0xc) - *(f32*)(*(u8**)(p + 0x38) + 0xc));
        setFade(*(void**)(p + 0x14), t1ba, 0, lbl_80543458, lbl_80543498);
        fn_80402628(*(void**)(p + 0x14), t1ba, (*(u8**)(p + 0x14))[0x28], 0);
        PaneState_MoveFromCenter(*(void**)(p + 0x18), lbl_80543458, *(f32*)(*(u8**)(p + 0x3c) + 0xc) - *(f32*)(*(u8**)(p + 0x38) + 0xc));
        setFade(*(void**)(p + 0x18), t1ba, 0, lbl_80543458, lbl_80543498);
        fn_80402628(*(void**)(p + 0x18), t1ba, (*(u8**)(p + 0x18))[0x28], 0);
        PaneState_MoveFromCenter(*(void**)(p + 0x1c), lbl_80543458, *(f32*)(*(u8**)(p + 0x3c) + 0xc) - *(f32*)(*(u8**)(p + 0x38) + 0xc));
        setFade(*(void**)(p + 0x1c), t1ba, 0, lbl_80543458, lbl_80543498);
        fn_80402628(*(void**)(p + 0x1c), t1ba, (*(u8**)(p + 0x1c))[0x28], 0);
        for (j = 0, kq = base + 0x48; j < 0x51; j++, kq += 8) {
            fn_804023D0(*(void**)(p + 0x14), keyObj(*(void**)(p + 4), *(u64*)kq), p[0x132 + j]);
        }
        for (j = 0, kq = base + 0x2d0; j < 0x13; j++, kq += 8) {
            fn_804023D0(*(void**)(p + 0x14), keyObj(*(void**)(p + 8), *(u64*)kq), p[0x183 + j]);
        }
        }
    }
    {
        s32 k=0;
        u8* q=p;
        s32 i;
        for(i=0;i<2;q+=4,k+=t1c0,i++) {
            if(*(s16*)(p+0xd8)>t1bc+k) {
                s32 j; u8* kq;
                fn_80402940(*(void**)(q+0x24),t1be,lbl_80543458,lbl_8054349C,0);
                fn_80402628(*(void**)(q+0x24),t1be,(*(u8**)(q+0x24))[0x28],0);
                switch(i) {
                case 0:
                    for(j=0,kq=base+0x7f8;j<4;j++,kq+=8) fn_804023D0(*(void**)(q+0x24),keyObj(*(void**)(p+8),*(u64*)kq),p[0x19f+j]);
                    break;
                case 1:
                    for(j=0,kq=base+0x7d8;j<4;j++,kq+=8) fn_804023D0(*(void**)(q+0x24),keyObj(*(void**)(p+8),*(u64*)kq),p[0x19f+j]);
                    break;
                case 2:
                    for(j=0,kq=base+0x7b8;j<4;j++,kq+=8) fn_804023D0(*(void**)(q+0x24),keyObj(*(void**)(p+8),*(u64*)kq),p[0x19f+j]);
                    break;
                case 3:
                    for(j=0,kq=base+0x798;j<4;j++,kq+=8) fn_804023D0(*(void**)(q+0x24),keyObj(*(void**)(p+8),*(u64*)kq),p[0x19f+j]);
                    break;
                }
            }
        }
    }
    if (*(s16*)(p + 0xd8) > t1c2) {
        s32 i;
        for (i = 0; i < 3; i++) {
            if (i != *(s32*)(p + 0xa4) && i != *(s32*)(p + 0xa0)) {
                PaneState_MoveFromCenter(*(void**)(p + i * 4 + 0x38), lbl_80543458, lbl_80543458);
                PaneState_MoveFromCenter(*(void**)(p + i * 4 + 0x44), lbl_80543458, lbl_80543458);
                setFade(*(void**)(p + i * 4 + 0x38), t1c4, 0, lbl_80543498, lbl_80543458);
                fn_80402628(*(void**)(p + i * 4 + 0x38), t1c4, 0, (*(u8**)(p + i * 4 + 0x38))[0x28]);
                tu803C_setCell2(p, base, 0x38, i, 0x780, 0x125);
                tu803C_setCell2(p, base, 0x38, i, 0x768, 0x126);
                tu803C_setCell2(p, base, 0x38, i, 0x750, 0x127);
                tu803C_setCell2(p, base, 0x38, i, 0x6c8, 0x128);
                tu803C_setCell2(p, base, 0x38, i, 0x6b0, 0x129);
                tu803C_setCell2(p, base, 0x38, i, 0x698, 0x12a);
                tu803C_setCell2(p, base, 0x38, i, 0x680, 0x12b);
                tu803C_setCell2(p, base, 0x38, i, 0x668, 0x12c);
                tu803C_setCell2(p, base, 0x38, i, 0x650, 0x12d);
                tu803C_setCell2(p, base, 0x38, i, 0x638, 0x12e);
                tu803C_setCell2(p, base, 0x38, i, 0x620, 0x12f);
                tu803C_setCell2(p, base, 0x38, i, 0x608, 0x130);
                tu803C_setCell2(p, base, 0x38, i, 0x5f0, 0x131);
                setFade(*(void**)(p + i * 4 + 0x44), t1c4, 0, lbl_80543498, lbl_80543458);
                fn_80402628(*(void**)(p + i * 4 + 0x44), t1c4, 0, (*(u8**)(p + i * 4 + 0x44))[0x28]);
                tu803C_setCell2(p, base, 0x44, i, 0x5d8, 0x118);
                tu803C_setCell2(p, base, 0x44, i, 0x5c0, 0x119);
                tu803C_setCell2(p, base, 0x44, i, 0x5a8, 0x11a);
                tu803C_setCell2(p, base, 0x44, i, 0x590, 0x11b);
                tu803C_setCell2(p, base, 0x44, i, 0x578, 0x11c);
                tu803C_setCell2(p, base, 0x44, i, 0x560, 0x11d);
                tu803C_setCell2(p, base, 0x44, i, 0x548, 0x11e);
                tu803C_setCell2(p, base, 0x44, i, 0x530, 0x11f);
                tu803C_setCell2(p, base, 0x44, i, 0x518, 0x120);
                tu803C_setCell2(p, base, 0x44, i, 0x500, 0x121);
                tu803C_setCell2(p, base, 0x44, i, 0x4e8, 0x122);
                tu803C_setCell2(p, base, 0x44, i, 0x4d0, 0x123);
                tu803C_setCell2(p, base, 0x44, i, 0x4b8, 0x124);
            } else {
                fn_80402940(*(void**)(p + i * 4 + 0x38), t1c4, *(f32*)(p + i * 4 + 0x70), lbl_80543458, 0);
                fn_80402940(*(void**)(p + i * 4 + 0x44), t1c4, *(f32*)(p + i * 4 + 0x64), lbl_80543458, 0);
            }
        }
        fn_803BC6F0((char*)p,*(u32*)(p+0xa4),lbl_80543478-(f32)(*(s16*)(p+0xd8)-t1c2)/(f32)t1c4);
    }
    if (*(s16*)(p + 0xd8) > m) {
        p[0x112] = p[0x110];
        p[0x110] = 5;
    }
}
#pragma opt_lifetimes reset
extern "C" void fn_803C1054(u8* p);
extern "C" void fn_803C02CC(u8* p);
extern "C" void PaneState_MoveFromCenter(void* a, f32 b, f32 c);
extern "C" void fn_8040245C(void* a, s32 b, s32 c, u8 d, s32 e);
extern "C" f32 lbl_805434A4;
extern "C" f32 lbl_805434A8;
extern "C" void fn_803C7CA0(u8* p) {
    f32 zero;
    f32 v;
    s32 i;

    if (fn_80309C4C(lbl_8053AD30, 1, 1) != 0) {
        if (p[0x114] != 0) {
            p[0x114] = p[0x114] - 1;
            *(s16*)(p + 0xda) = 1;
            *(s16*)(*(u8**)(p + 0x34) + 0x26) = 0x1e;
            fn_80458880(lbl_8053AF80, 0x26, -1);
        }
    } else {
        if (fn_80309C4C(lbl_8053AD30, 2, 1) != 0) {
            if (p[0x114] < 1) {
                p[0x114] = p[0x114] + 1;
                *(s16*)(p + 0xda) = 1;
                *(s16*)(*(u8**)(p + 0x34) + 0x26) = 0x1e;
                fn_80458880(lbl_8053AF80, 0x26, -1);
            }
        } else {
            if (fn_80309C4C(lbl_8053AD30, 0x100, 1) != 0) {
                if (p[0x114] == 0) {
                    fn_803C1054(p);
                    fn_80458880(lbl_8053AF80, 0xb, -1);
                } else {
                    *(s32*)(p + 0x80) = 0;
                    fn_803C02CC(p);
                    fn_80458880(lbl_8053AF80, 0xc, -1);
                }
            }
        }
    }

    if (p[0x110] == 0x1b) {
        v = lbl_80543458;
        if (*(s16*)(p + 0xda) != 0) {
            if (*(s16*)(p + 0xda) < 5) {
                v = 5.0f * (f32)(*(s16*)(p + 0xda) * *(s16*)(p + 0xda)) / 25.0f;
                (*(s16*)(p + 0xda))++;
            } else if (*(s16*)(p + 0xda) < 10) {
                v = 5.0f * (f32)((10 - *(s16*)(p + 0xda)) * (10 - *(s16*)(p + 0xda))) / 25.0f;
                (*(s16*)(p + 0xda))++;
            } else {
                *(s16*)(p + 0xda) = 0;
            }
        }
        zero = lbl_80543458;
        for (i = 0; i < 2; i++) {
            if (zero != v && i == p[0x114]) {
                PaneState_MoveFromCenter(*(void**)(p + 0x24 + i * 4), zero, v);
            } else {
                PaneState_MoveFromCenter(*(void**)(p + 0x24 + i * 4), lbl_80543458, lbl_80543458);
            }
        }
        PaneState_MoveFromCenter(*(void**)(p + 0x34), *(f32*)(((u8**)(p + 0x24))[p[0x114]] + 8) - *(f32*)(*(u8**)(p + 0x24) + 8), v);
        fn_8040245C(*(void**)(p + 0x34), 0x3c, 0, (*(u8**)(p + 0x34))[0x28], 1);
        fn_804023D0(*(void**)(p + 0x34), ((J2DPane*)*(void**)(p + 8))->search(0x5061636375723031ULL), (*(u8**)(p + 0x34))[0x28]);
    }
}

#pragma optimization_level 4
#pragma opt_strength_reduction on
extern "C" void fn_803C7F7C(u8* p) {
    const u8* timing = lbl_8050DB0C;
    s16 a = *(s16*)(timing + 0x1a4);
    s16 b = *(s16*)(timing + 0x1a6);
    s32 e;
    s32 c = *(s16*)(timing + 0x1a8);
    s32 d = *(s16*)(timing + 0x1aa);
    e = *(s16*)(timing + 0x1ac);
    s16 f = *(s16*)(timing + 0x1ae);
    s32 g = *(s16*)(timing + 0x1b0);
    s32 m = a + b;
    s32 other = d + e;
    other = c + other;
    tu803C_max(&m, other);
    tu803C_max(&m, f + g);
    (*(s16*)(p + 0xd8))++;
    if (*(s16*)(p + 0xd8) > a) {
        if (p[0x115] & (u8)(1 << *(u32*)(p + 0xa0))) {
            PaneState_MoveFromCenter(*(void**)(p + 0x20), lbl_80543458, *(f32*)(*(u8**)(p + 0x3c) + 0xc) - *(f32*)(*(u8**)(p + 0x38) + 0xc));
            setFade(*(void**)(p + 0x20), b, 0, lbl_80543498, lbl_80543458);
            fn_80402628(*(void**)(p + 0x20), b, 0, (*(u8**)(p + 0x20))[0x28]);
            bindPanes(p, 4, 0x20, 0, sMessageBoxNames, 9, 0x196);
        } else {
            PaneState_MoveFromCenter(*(void**)(p + 0x14), lbl_80543458, *(f32*)(*(u8**)(p + 0x3c) + 0xc) - *(f32*)(*(u8**)(p + 0x38) + 0xc));
            setFade(*(void**)(p + 0x14), b, 0, lbl_80543498, lbl_80543458);
            fn_80402628(*(void**)(p + 0x14), b, 0, (*(u8**)(p + 0x14))[0x28]);
            PaneState_MoveFromCenter(*(void**)(p + 0x18), lbl_80543458, *(f32*)(*(u8**)(p + 0x3c) + 0xc) - *(f32*)(*(u8**)(p + 0x38) + 0xc));
            setFade(*(void**)(p + 0x18), b, 0, lbl_80543498, lbl_80543458);
            fn_80402628(*(void**)(p + 0x18), b, 0, (*(u8**)(p + 0x18))[0x28]);
            PaneState_MoveFromCenter(*(void**)(p + 0x1c), lbl_80543458, *(f32*)(*(u8**)(p + 0x3c) + 0xc) - *(f32*)(*(u8**)(p + 0x38) + 0xc));
            setFade(*(void**)(p + 0x1c), b, 0, lbl_80543498, lbl_80543458);
            fn_80402628(*(void**)(p + 0x1c), b, 0, (*(u8**)(p + 0x1c))[0x28]);
            bindPanes(p, 4, 0x14, 0, sPanelNames, 0x51, 0x132);
            bindPanes(p, 8, 0x14, 0, sPanelFrontNames, 0x13, 0x183);
        }
    }
    for (s32 row = 0; row < 2; row++) {
        if (*(s16*)(p + 0xd8) > c + row * e) {
            fn_80402940(*(void**)(p + row * 4 + 0x24), d, lbl_8054349C, lbl_80543458, 0);
            fn_80402628(*(void**)(p + row * 4 + 0x24), d, 0, (*(u8**)(p + row * 4 + 0x24))[0x28]);
            switch (row) {
            case 0:
                bindPanes(p, 8, 0x24, row, sStartButtonNames, 4, 0x19f);
                break;
            case 1:
                bindPanes(p, 8, 0x24, row, sCopyButtonNames, 4, 0x19f);
                break;
            case 2:
                bindPanes(p, 8, 0x24, row, sDeleteButtonNames, 4, 0x19f);
                break;
            case 3:
                bindPanes(p, 8, 0x24, row, sBackButtonNames, 4, 0x19f);
                break;
            }
        }
    }
    for (s32 i = 0; i < 3; i++) {
        if (i != *(s32*)(p + 0xa4)) {
            if (i != *(s32*)(p + 0xa0)) {
                if (*(s16*)(p + 0xd8) > f) {
                    PaneState_MoveFromCenter(*(void**)(p + i * 4 + 0x38), lbl_80543458, *(f32*)(p + i * 4 + 0x70));
                    PaneState_MoveFromCenter(*(void**)(p + i * 4 + 0x44), lbl_80543458, *(f32*)(p + i * 4 + 0x64));
                    setFade(*(void**)(p + i * 4 + 0x38), g, 0, lbl_80543458, lbl_80543498);
                    fn_80402628(*(void**)(p + i * 4 + 0x38), g, (*(u8**)(p + i * 4 + 0x38))[0x28], 0);
                    tu803C_setCell2(p, (u8*)sFileFairyNames, 0x38, i, 0, 0x125);
                    tu803C_setCell2(p, (u8*)sFileLevelNames, 0x38, i, 0, 0x126);
                    tu803C_setCell2(p, (u8*)sFileDateNames, 0x38, i, 0, 0x127);
                    tu803C_setCell2(p, (u8*)sFileFrame01, 0x38, i, 0, 0x128);
                    tu803C_setCell2(p, (u8*)sFileFrame02, 0x38, i, 0, 0x129);
                    tu803C_setCell2(p, (u8*)sFileFrame03, 0x38, i, 0, 0x12a);
                    tu803C_setCell2(p, (u8*)sFileFrame04, 0x38, i, 0, 0x12b);
                    tu803C_setCell2(p, (u8*)sFileFrame05, 0x38, i, 0, 0x12c);
                    tu803C_setCell2(p, (u8*)sFileBack01, 0x38, i, 0, 0x12d);
                    tu803C_setCell2(p, (u8*)sFileBack02, 0x38, i, 0, 0x12e);
                    tu803C_setCell2(p, (u8*)sFileBack03, 0x38, i, 0, 0x12f);
                    tu803C_setCell2(p, (u8*)sFileBack04, 0x38, i, 0, 0x130);
                    tu803C_setCell2(p, (u8*)sFileBack05, 0x38, i, 0, 0x131);
                    setFade(*(void**)(p + i * 4 + 0x44), g, 0, lbl_80543458, lbl_80543498);
                    fn_80402628(*(void**)(p + i * 4 + 0x44), g, (*(u8**)(p + i * 4 + 0x44))[0x28], 0);
                    tu803C_setCell2(p, (u8*)sTitle01, 0x44, i, 0, 0x118);
                    tu803C_setCell2(p, (u8*)sTitleFrame01, 0x44, i, 0, 0x119);
                    tu803C_setCell2(p, (u8*)sTitleFrame02, 0x44, i, 0, 0x11a);
                    tu803C_setCell2(p, (u8*)sTitleFrame03, 0x44, i, 0, 0x11b);
                    tu803C_setCell2(p, (u8*)sTitleFrame04, 0x44, i, 0, 0x11c);
                    tu803C_setCell2(p, (u8*)sTitleFrame05, 0x44, i, 0, 0x11d);
                    tu803C_setCell2(p, (u8*)sTitleBack01, 0x44, i, 0, 0x11e);
                    tu803C_setCell2(p, (u8*)sTitleBack02, 0x44, i, 0, 0x11f);
                    tu803C_setCell2(p, (u8*)sTitleBack03, 0x44, i, 0, 0x120);
                    tu803C_setCell2(p, (u8*)sTitleBack04, 0x44, i, 0, 0x121);
                    tu803C_setCell2(p, (u8*)sTitleBack05, 0x44, i, 0, 0x122);
                    tu803C_setCell2(p, (u8*)sTitleBack06, 0x44, i, 0, 0x123);
                    tu803C_setCell2(p, (u8*)sTitleBack07, 0x44, i, 0, 0x124);
                }
            } else if (*(s16*)(p + 0xd8) > f) {
                fn_80402940(*(void**)(p + i * 4 + 0x38), g, *(f32*)(p + i * 4 + 0x70),
                            paneOffsetX(*(void**)(p + 0x3c), *(void**)(p + i * 4 + 0x38)), 0);
                fn_80402940(*(void**)(p + i * 4 + 0x44), g, *(f32*)(p + i * 4 + 0x64),
                            paneOffsetX(*(void**)(p + 0x48), *(void**)(p + i * 4 + 0x44)), 0);
            }
        }
    }
    if (*(s16*)(p + 0xd8) > m) {
        *(f32*)(p + *(s32*)(p + 0xa0) * 4 + 0x70) = paneOffsetX(*(void**)(p + 0x3c), *(void**)(p + *(s32*)(p + 0xa0) * 4 + 0x38));
        *(f32*)(p + *(s32*)(p + 0xa0) * 4 + 0x64) = paneOffsetX(*(void**)(p + 0x48), *(void**)(p + *(s32*)(p + 0xa0) * 4 + 0x44));
        p[0x112] = p[0x110];
        p[0x110] = 0x1b;
    }
}
#pragma opt_strength_reduction reset
extern "C" void fn_803C8B80(u8* p) {
    f32 zero;
    f32 v;
    s32 i;
    s32 state;

    if (fn_80309A9C(lbl_8053AD30, 8, 1) != 0) {
        *(s32*)(p + 0xa0) = *(s32*)(p + 0xa0) - 1;
        if (*(s32*)(p + 0xa0) < 0) {
            *(s32*)(p + 0xa0) = 2;
        }
        if (*(s32*)(p + 0xa0) == *(s32*)(p + 0xa4)) {
            *(s32*)(p + 0xa0) = *(s32*)(p + 0xa0) - 1;
            if (*(s32*)(p + 0xa0) < 0) {
                *(s32*)(p + 0xa0) = 2;
            }
        }
        if (*(s32*)(p + 0xa0) == *(s32*)(p + 0xa4)) {
            *(s32*)(p + 0xa0) = *(s32*)(p + 0xa0) - 1;
            if (*(s32*)(p + 0xa0) < 0) {
                *(s32*)(p + 0xa0) = 2;
            }
        }
        *(s16*)(p + 0xda) = 1;
        *(s16*)(*(u8**)(p + 0x50) + 0x26) = 0x1e;
        fn_80458880(lbl_8053AF80, 0x26, -1);
    } else if (fn_80309A9C(lbl_8053AD30, 4, 1) != 0) {
        *(s32*)(p + 0xa0) = *(s32*)(p + 0xa0) + 1;
        if (*(s32*)(p + 0xa0) > 2) {
            *(s32*)(p + 0xa0) = 0;
        }
        if (*(s32*)(p + 0xa0) == *(s32*)(p + 0xa4)) {
            *(s32*)(p + 0xa0) = *(s32*)(p + 0xa0) + 1;
            if (*(s32*)(p + 0xa0) > 2) {
                *(s32*)(p + 0xa0) = 0;
            }
        }
        if (*(s32*)(p + 0xa0) == *(s32*)(p + 0xa4)) {
            *(s32*)(p + 0xa0) = *(s32*)(p + 0xa0) + 1;
            if (*(s32*)(p + 0xa0) > 2) {
                *(s32*)(p + 0xa0) = 0;
            }
        }
        *(s16*)(p + 0xda) = 1;
        *(s16*)(*(u8**)(p + 0x50) + 0x26) = 0x1e;
        fn_80458880(lbl_8053AF80, 0x26, -1);
    } else if (fn_80309C4C(lbl_8053AD30, 0x1100, 1) != 0) {
        p[0x114] = 1;
        *(s32*)(p + 0x84) = 0x62;
        FormatMessageAndMeasure(getStringPtr__10J2DTextBoxCFv(((J2DPane*)*(void**)(p + 8))->search(0x5466743031ULL)), *(s32*)(p + 0x84), 0, 0, 0);
        if (*(u32*)(p + 0x84) == 0x60 || *(u32*)(p + 0x84) == 0x64) {
            *(s32*)(p + 0xb0) = 0x5a;
        }
        if (p[0x115] & (u8)(1 << *(s32*)(p + 0xa0))) {
            FormatMessageAndMeasure(getStringPtr__10J2DTextBoxCFv(((J2DPane*)*(void**)(p + 4))->search(0x5464623031ULL)), 0x66, 0, 0, 0);
        } else {
            *(s32*)(p + 0x80) = 0;
        }
        fn_80458880(lbl_8053AF80, 0xb, -1);
        fn_803C05D8(p);
    } else if (fn_80309C4C(lbl_8053AD30, 0x200, 1) != 0) {
        *(s32*)(p + 0x80) = 0;
        state = 0x117;
        if (lbl_8053AAF8[0x7f] != 0) {
            state = 0x116;
        }
        *(s32*)(p + 0x84) = state;
        FormatMessageAndMeasure(getStringPtr__10J2DTextBoxCFv(((J2DPane*)*(void**)(p + 8))->search(0x5466743031ULL)), *(s32*)(p + 0x84), 0, 0, 0);
        if (*(u32*)(p + 0x84) == 0x60 || *(u32*)(p + 0x84) == 0x64) {
            *(s32*)(p + 0xb0) = 0x5a;
        }
        PaneState_MoveFromCenter(*(void**)(p + 0x50), -300.0f, 0.0f);
        *(s16*)(*(u8**)(p + 0x50) + 0x20) = 0;
        ((J2DPane*)*(void**)(*(u8**)(p + 0x50) + 4))->setAlpha(0);
        fn_804023D0(*(void**)(p + 0x50), ((J2DPane*)*(void**)(p + 8))->search(0x50666375723031ULL), *(u8*)(*(u8**)(p + 0x50) + 0x28));
        fn_804023D0(*(void**)(p + 0x50), ((J2DPane*)*(void**)(p + 8))->search(0x50666375723032ULL), *(u8*)(*(u8**)(p + 0x50) + 0x28));
        fn_804023D0(*(void**)(p + 0x50), ((J2DPane*)*(void**)(p + 8))->search(0x50666375723033ULL), *(u8*)(*(u8**)(p + 0x50) + 0x28));
        fn_804023D0(*(void**)(p + 0x50), ((J2DPane*)*(void**)(p + 8))->search(0x50666375723034ULL), *(u8*)(*(u8**)(p + 0x50) + 0x28));
        *(s16*)(*(u8**)(p + 0x38) + 0x20) = 0;
        *(s16*)(*(u8**)(p + 0x38) + 0x22) = 0;
        *(s16*)(*(u8**)(p + 0x38) + 0x26) = 0;
        *(s16*)(*(u8**)(p + 0x44) + 0x20) = 0;
        *(s16*)(*(u8**)(p + 0x44) + 0x22) = 0;
        *(s16*)(*(u8**)(p + 0x44) + 0x26) = 0;
        *(s16*)(*(u8**)(p + 0x3c) + 0x20) = 0;
        *(s16*)(*(u8**)(p + 0x3c) + 0x22) = 0;
        *(s16*)(*(u8**)(p + 0x3c) + 0x26) = 0;
        *(s16*)(*(u8**)(p + 0x48) + 0x20) = 0;
        *(s16*)(*(u8**)(p + 0x48) + 0x22) = 0;
        *(s16*)(*(u8**)(p + 0x48) + 0x26) = 0;
        *(s16*)(*(u8**)(p + 0x40) + 0x20) = 0;
        *(s16*)(*(u8**)(p + 0x40) + 0x22) = 0;
        *(s16*)(*(u8**)(p + 0x40) + 0x26) = 0;
        *(s16*)(*(u8**)(p + 0x4c) + 0x20) = 0;
        *(s16*)(*(u8**)(p + 0x4c) + 0x22) = 0;
        *(s16*)(*(u8**)(p + 0x4c) + 0x26) = 0;
        *(s16*)(p + 0xd8) = 0;
        *(s16*)(p + 0xda) = 0;
        p[0x112] = p[0x110];
        p[0x110] = 0x1e;
        fn_80458880(lbl_8053AF80, 0xc, -1);
    }
    if (p[0x110] == 0x19) {
        v = 0.0f;
        if (*(s16*)(p + 0xda) != 0) {
            if (*(s16*)(p + 0xda) < 5) {
                v = 5.0f * (f32)(*(s16*)(p + 0xda) * *(s16*)(p + 0xda)) / 25.0f;
                (*(s16*)(p + 0xda))++;
            } else if (*(s16*)(p + 0xda) < 10) {
                v = 5.0f * (f32)((10 - *(s16*)(p + 0xda)) * (10 - *(s16*)(p + 0xda))) / 25.0f;
                (*(s16*)(p + 0xda))++;
            } else {
                *(s16*)(p + 0xda) = 0;
            }
        }
        zero = 0.0f;
        for (i = 0; i < 3; i++) {
            if (zero != v && i == *(s32*)(p + 0xa0)) {
                PaneState_MoveFromCenter(*(void**)(p + 0x44 + i * 4), zero, *(f32*)(p + 0x64 + i * 4) + v);
            } else {
                PaneState_MoveFromCenter(*(void**)(p + 0x44 + i * 4), 0.0f, *(f32*)(p + 0x64 + i * 4));
            }
        }
        f32* bounds = getBounds__7J2DPaneFv(*(void**)(((u8**)(p + 0x44))[*(s32*)(p + 0xa0)] + 4));
        PaneState_MoveFromCenter(*(void**)(p + 0x50), 0.0f, bounds[1] - *(f32*)(*(u8**)(p + 0x44) + 0xc));
        fn_8040245C(*(void**)(p + 0x50), 0x3c, 0, *(u8*)(*(u8**)(p + 0x50) + 0x28), 1);
        fn_804023D0(*(void**)(p + 0x50), ((J2DPane*)*(void**)(p + 8))->search(0x50666375723031ULL), *(u8*)(*(u8**)(p + 0x50) + 0x28));
        fn_804023D0(*(void**)(p + 0x50), ((J2DPane*)*(void**)(p + 8))->search(0x50666375723032ULL), *(u8*)(*(u8**)(p + 0x50) + 0x28));
        fn_804023D0(*(void**)(p + 0x50), ((J2DPane*)*(void**)(p + 8))->search(0x50666375723033ULL), *(u8*)(*(u8**)(p + 0x50) + 0x28));
        fn_804023D0(*(void**)(p + 0x50), ((J2DPane*)*(void**)(p + 8))->search(0x50666375723034ULL), *(u8*)(*(u8**)(p + 0x50) + 0x28));
    }
}
#pragma opt_lifetimes on
extern "C" void fn_803C92B8(char* p) {
    if (*(s32*)(p + 0xb0) > 0) {
        *(s32*)(p + 0xb0) = *(s32*)(p + 0xb0) - 1;
    }
    if (fn_80309C4C(lbl_8053AD30, 0x1300, 1) != 0 || *(s32*)(p + 0xb0) == 0) {
        *(s32*)(p + 0xb0) = -1;
        fn_803C0018(p);
        fn_80458880(lbl_8053AF80, 0xb, -1);
    }
}

extern "C" f32 lbl_805434AC;
#pragma opt_propagation off
// Slide the selected file slot into place, fade the panels, and advance the menu state.
extern "C" void fn_803C9338(u8* menu) {
    const u8* paneTags = lbl_804765D0;
    u8* timingData = lbl_8050DB0C;
    s16 slotDelay = *(s16*)(timingData + 0x1ec);
    s16 slotDuration = *(s16*)(timingData + 0x1ee);
    s16 panelDelay = *(s16*)(timingData + 0x1f0);
    s16 panelDuration = *(s16*)(timingData + 0x1f2);
    u8* selectedSlotEntry;
    s32 selectedSlot;
    s32 transitionEnd = slotDelay + slotDuration;
    s32 paneIndex;
    if (transitionEnd < panelDelay + panelDuration) {
        transitionEnd = panelDelay + panelDuration;
    }
    *(s16*)(menu + 0xd8) = *(s16*)(menu + 0xd8) + 1;
    if (*(s16*)(menu + 0xd8) > slotDelay) {
        {
            u8* slot = menuSlot((char*)menu, *(s32*)(menu + 0xa0));
            ((Fn5Fn)fn_80402940)(slot, slotDuration, 0, *(f32*)(*(u8**)(menu + 0x38) + 0xc) - *(f32*)(slot + 0xc), *(f32*)(*(u8**)(menu + 0x3c) + 0xc) - *(f32*)(slot + 0xc));
        }
        fn_80402628(menuSlot((char*)menu, *(s32*)(menu + 0xa0)), slotDuration, 0, *(u8*)(menuSlot((char*)menu, *(s32*)(menu + 0xa0)) + 0x28));
        selectedSlot = *(s32*)(menu + 0xa0);
        {
            const u64* tag = (const u64*)(paneTags + 0x780);
            J2DPane* screen = *(J2DPane**)(menu + 8);
            fn_804023D0(*(void**)((selectedSlotEntry = menu + selectedSlot * 4) + 0x38), screen->search(tag[selectedSlot]), menu[0x125]);
        }
        {
            const u64* tag = (const u64*)(paneTags + 0x768);
            fn_804023D0(*(void**)(selectedSlotEntry + 0x38), ((J2DPane*)*(void**)(menu + 8))->search(tag[selectedSlot]), menu[0x126]);
        }
        {
            const u64* tag = (const u64*)(paneTags + 0x750);
            fn_804023D0(*(void**)(selectedSlotEntry + 0x38), ((J2DPane*)*(void**)(menu + 8))->search(tag[selectedSlot]), menu[0x127]);
        }
        {
            const u64* tag = (const u64*)(paneTags + 0x6c8);
            fn_804023D0(*(void**)(selectedSlotEntry + 0x38), ((J2DPane*)*(void**)(menu + 8))->search(tag[selectedSlot]), menu[0x128]);
        }
        {
            const u64* tag = (const u64*)(paneTags + 0x6b0);
            fn_804023D0(*(void**)(selectedSlotEntry + 0x38), ((J2DPane*)*(void**)(menu + 8))->search(tag[selectedSlot]), menu[0x129]);
        }
        {
            const u64* tag = (const u64*)(paneTags + 0x698);
            fn_804023D0(*(void**)(selectedSlotEntry + 0x38), ((J2DPane*)*(void**)(menu + 8))->search(tag[selectedSlot]), menu[0x12a]);
        }
        {
            const u64* tag = (const u64*)(paneTags + 0x680);
            fn_804023D0(*(void**)(selectedSlotEntry + 0x38), ((J2DPane*)*(void**)(menu + 8))->search(tag[selectedSlot]), menu[0x12b]);
        }
        {
            const u64* tag = (const u64*)(paneTags + 0x668);
            fn_804023D0(*(void**)(selectedSlotEntry + 0x38), ((J2DPane*)*(void**)(menu + 8))->search(tag[selectedSlot]), menu[0x12c]);
        }
        {
            const u64* tag = (const u64*)(paneTags + 0x650);
            fn_804023D0(*(void**)(selectedSlotEntry + 0x38), ((J2DPane*)*(void**)(menu + 8))->search(tag[selectedSlot]), menu[0x12d]);
        }
        {
            const u64* tag = (const u64*)(paneTags + 0x638);
            fn_804023D0(*(void**)(selectedSlotEntry + 0x38), ((J2DPane*)*(void**)(menu + 8))->search(tag[selectedSlot]), menu[0x12e]);
        }
        {
            const u64* tag = (const u64*)(paneTags + 0x620);
            fn_804023D0(*(void**)(selectedSlotEntry + 0x38), ((J2DPane*)*(void**)(menu + 8))->search(tag[selectedSlot]), menu[0x12f]);
        }
        {
            const u64* tag = (const u64*)(paneTags + 0x608);
            fn_804023D0(*(void**)(selectedSlotEntry + 0x38), ((J2DPane*)*(void**)(menu + 8))->search(tag[selectedSlot]), menu[0x130]);
        }
        {
            const u64* tag = (const u64*)(paneTags + 0x5f0);
            fn_804023D0(*(void**)(selectedSlotEntry + 0x38), ((J2DPane*)*(void**)(menu + 8))->search(tag[selectedSlot]), menu[0x131]);
        }
        ((Fn5Fn)fn_80402940)(*(void**)(menu + 0x14), slotDuration, 0, lbl_80543458, *(f32*)(*(u8**)(menu + 0x3c) + 0xc) - *(f32*)(*(u8**)(menu + 0x38) + 0xc));
        fn_80402628(*(void**)(menu + 0x14), slotDuration, 0, *(u8*)(*(u8**)(menu + 0x14) + 0x28));
        ((Fn5Fn)fn_80402940)(*(void**)(menu + 0x18), slotDuration, 0, lbl_80543458, *(f32*)(*(u8**)(menu + 0x3c) + 0xc) - *(f32*)(*(u8**)(menu + 0x38) + 0xc));
        fn_80402628(*(void**)(menu + 0x18), slotDuration, 0, *(u8*)(*(u8**)(menu + 0x18) + 0x28));
        ((Fn5Fn)fn_80402940)(*(void**)(menu + 0x1c), slotDuration, 0, lbl_80543458, *(f32*)(*(u8**)(menu + 0x3c) + 0xc) - *(f32*)(*(u8**)(menu + 0x38) + 0xc));
        fn_80402628(*(void**)(menu + 0x1c), slotDuration, 0, *(u8*)(*(u8**)(menu + 0x1c) + 0x28));
        paneIndex = 0;
        for (const u64* tag = (const u64*)(paneTags + 0x48); paneIndex < 0x51; paneIndex++, tag++) {
            u8* screen = *(u8**)(menu + 0x4);
            void* pane = keyObj(screen, *tag);
            fn_804023D0(*(void**)(menu + 0x14), pane, menu[0x132 + paneIndex]);
        }
        paneIndex = 0;
        for (const u64* tag = (const u64*)(paneTags + 0x2d0); paneIndex < 0x13; paneIndex++, tag++) {
            u8* screen = *(u8**)(menu + 0x8);
            void* pane = keyObj(screen, *tag);
            fn_804023D0(*(void**)(menu + 0x14), pane, menu[0x183 + paneIndex]);
        }
    }
    if (*(s16*)(menu + 0xd8) > panelDelay) {
        ((Fn5Fn)fn_80402B10)(*(void**)(menu + 0x20), panelDuration, 0, lbl_80543458, lbl_805434AC);
        fn_80402628(*(void**)(menu + 0x20), panelDuration, *(u8*)(*(u8**)(menu + 0x20) + 0x28), 0);
        paneIndex = 0;
        for (const u64* tag = (const u64*)(paneTags + 0x368); paneIndex < 9; paneIndex++, tag++) {
            u8* screen = *(u8**)(menu + 0x4);
            void* pane = keyObj(screen, *tag);
            fn_804023D0(*(void**)(menu + 0x20), pane, menu[0x196 + paneIndex]);
        }
    }
    if (*(s16*)(menu + 0xd8) > transitionEnd) {
        *(u8*)(menu + 0x112) = *(u8*)(menu + 0x110);
        *(u8*)(menu + 0x110) = 0x18;
    }
}
#pragma opt_propagation reset

extern "C" f32 lbl_80543478;
#pragma opt_propagation on
#pragma opt_lifetimes on
extern "C" void fn_803C9898(u8* p) {
    const u8* timing = lbl_8050DB0C;
    s16 a = *(s16*)(timing + 0x1d0);
    s16 b = *(s16*)(timing + 0x1d2);
    s16 c = *(s16*)(timing + 0x1d4);
    s16 d = *(s16*)(timing + 0x1d6);
    s16 e = *(s16*)(timing + 0x1d8);
    s16 f = *(s16*)(timing + 0x1da);
    s16 g = *(s16*)(timing + 0x1dc);
    s32 sum = a + b;
    s32 lim = c + d + e;
    s32 i;

    if (f < sum) {
        f = sum;
    }
    if (lim < f + g) {
        lim = f + g;
    }
    *(s16*)(p + 0xd8) = *(s16*)(p + 0xd8) + 1;
    if (*(s16*)(p + 0xd8) > a && *(s16*)(p + 0xd8) <= sum) {
        if ((p[0x115] & (u8)(1 << *(s32*)(p + 0xa0))) != 0) {
            ((Fn5Fn)fn_80402B10)(*(void**)(p + 0x20), b, 0, lbl_80543458, lbl_80543498);
            fn_80402628(*(void**)(p + 0x20), b, *(u8*)(*(u8**)(p + 0x20) + 0x28), 0);
            bindPanes(p, 4, 0x20, 0, sMessageBoxNames, 9, 0x196);
            if (*(s16*)(p + 0xd8) == sum) {
                PaneState_MoveFromCenter(*(void**)(p + 0x20), lbl_80543498,
                            *(f32*)(*(u8**)(p + 0x3c) + 0xc) - *(f32*)(*(u8**)(p + 0x38) + 0xc));
                *(s16*)(*(u8**)(p + 0x20) + 0x20) = 0;
                ((PaneObjVt*)*(void**)(*(u8**)(p + 0x20) + 0x4))->v9(0);
                bindPanes(p, 4, 0x20, 0, sMessageBoxNames, 9, 0x196);
                *(s16*)(*(u8**)(p + 0x20) + 0x26) = 0;
            }
        } else {
            ((Fn5Fn)fn_80402B10)(*(void**)(p + 0x14), b, 0, lbl_80543458, lbl_80543498);
            fn_80402628(*(void**)(p + 0x14), b, *(u8*)(*(u8**)(p + 0x14) + 0x28), 0);
            ((Fn5Fn)fn_80402B10)(*(void**)(p + 0x18), b, 0, lbl_80543458, lbl_80543498);
            fn_80402628(*(void**)(p + 0x18), b, *(u8*)(*(u8**)(p + 0x18) + 0x28), 0);
            ((Fn5Fn)fn_80402B10)(*(void**)(p + 0x1c), b, 0, lbl_80543458, lbl_80543498);
            fn_80402628(*(void**)(p + 0x1c), b, *(u8*)(*(u8**)(p + 0x1c) + 0x28), 0);
            bindPanes(p, 4, 0x14, 0, sPanelNames, 0x51, 0x132);
            bindPanes(p, 8, 0x14, 0, sPanelFrontNames, 0x13, 0x183);
        }
        fn_803BC6F0((char*)p, *(u32*)(p + 0xa4), lbl_80543478 - (f32)(*(s16*)(p + 0xd8) - a) / (f32)b);
        if (*(s16*)(p + 0xd8) == sum) {
            *(s32*)(p + 0x84) = 0x63;
            FormatMessageAndMeasure(getStringPtr__10J2DTextBoxCFv(((J2DPane*)*(void**)(p + 8))->search(0x5466743031ULL)), *(s32*)(p + 0x84), 0, 0, 0);
            if (*(u32*)(p + 0x84) == 0x60 || *(u32*)(p + 0x84) == 0x64) {
                *(s32*)(p + 0xb0) = 0x5a;
            }
            FormatMessageAndMeasure(getStringPtr__10J2DTextBoxCFv(((J2DPane*)*(void**)(p + 4))->search(0x5464623031ULL)), 0x67, 0, 0, 0);
        }
    }
    for (s32 row = 0; row < 2; row++) {
        if (*(s16*)(p + 0xd8) > c + row * e) {
            ((Fn5Fn)fn_80402940)(*(void**)(p + row * 4 + 0x24), d, 0, lbl_80543458, lbl_8054349C);
            fn_80402628(*(void**)(p + row * 4 + 0x24), d, *(u8*)(*(u8**)(p + row * 4 + 0x24) + 0x28), 0);
            switch (row) {
            case 0:
                for (i = 0; i < 4; i++) {
                    fn_804023D0(*(void**)(p + row * 4 + 0x24), (*(J2DPane**)(p + 8))->search(sStartButtonNames[i]), p[0x19f + i]);
                }
                break;
            case 1:
                for (i = 0; i < 4; i++) {
                    fn_804023D0(*(void**)(p + row * 4 + 0x24), (*(J2DPane**)(p + 8))->search(sCopyButtonNames[i]), p[0x19f + i]);
                }
                break;
            case 2:
                for (i = 0; i < 4; i++) {
                    fn_804023D0(*(void**)(p + row * 4 + 0x24), (*(J2DPane**)(p + 8))->search(sDeleteButtonNames[i]), p[0x19f + i]);
                }
                break;
            case 3:
                for (i = 0; i < 4; i++) {
                    fn_804023D0(*(void**)(p + row * 4 + 0x24), (*(J2DPane**)(p + 8))->search(sBackButtonNames[i]), p[0x19f + i]);
                }
                break;
            }
        }
    }
    if (*(s16*)(p + 0xd8) > f) {
        ((Fn5Fn)fn_80402B10)(*(void**)(p + 0x20), g, 0, lbl_80543498, lbl_80543458);
        fn_80402628(*(void**)(p + 0x20), g, 0, *(u8*)(*(u8**)(p + 0x20) + 0x28));
        bindPanes(p, 4, 0x20, 0, sMessageBoxNames, 9, 0x196);
    }
    if (*(s16*)(p + 0xd8) > lim) {
        memcpy(*(u8**)(p + 0x5c) + *(u32*)(p + 0xa0) * 200, *(u8**)(p + 0x5c) + *(u32*)(p + 0xa4) * 200, 200);
        fn_803BACF8(*(void**)(p + 0x5c), (u8)*(u32*)(p + 0xa0));
        fn_803B9CCC(lbl_8051C1A0, *(void**)(p + 0x5c), 0x258, 0);
        p[0x112] = p[0x110];
        p[0x110] = 0x15;
    }
}
extern "C" void fn_803C0A34(char* p);
extern "C" void fn_803CE4CC(char* p);
extern "C" void fn_803C9F14(char* this_) {
    s32 r = fn_803B9BDC(lbl_8051C1A0);
    if (r == 2) {
        *(u32*)(this_ + 0x84) = 0;
        *(u32*)(this_ + 0x80) = 0x69;
        *(u8*)(this_ + 0x112) = *(u8*)(this_ + 0x110);
        *(u8*)(this_ + 0x110) = 0;
    } else if (r == 1) {
        fn_803C0A34(this_);
    }
}

#pragma opt_propagation off
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
extern "C" void fn_803C9F80(u8* p) {
    const u8* base = lbl_804765D0;
    u8* tbl = lbl_8050DB0C;
    s32 order[2];
    J2DPane* screen;
    s32 rowOff;
    u8* row;
    s32 i;
    s32 idx;
    s32 max;
    s32 c;
    s32 start;
    s32 time;
    s32 end;
    s32 b;
    s32 off;
    s32 a;
    s32 k;
    u8* ord;
    s32 rowTime;
    k = *(s16*)(tbl + 0x198);
    rowTime = *(s16*)(tbl + 0x196);
    start = *(s16*)(tbl + 0x190);
    time = *(s16*)(tbl + 0x192);
    off = *(s16*)(tbl + 0x194);
    c = *(s16*)(tbl + 0x19a);
    a = *(s16*)(tbl + 0x19c);
    b = *(s16*)(tbl + 0x19e);
    end = start + time;
    max = end;
    int total = k * 3;
    total = rowTime + total;
    total = off + total;
    if (max < total) {
        max = total;
    }
    total = a + b;
    total = c + total;
    if (max < total) {
        max = total;
    }

    ord = (u8*)order;
    s32* out = (s32*)ord;
    for (s32 n = 0; n < 3; ++n) {
        if (n != *(s32*)(p + 0xa4)) {
            *out++ = n;
        }
    }

    *(s16*)(p + 0xd8) = *(s16*)(p + 0xd8) + 1;
    if (*(s16*)(p + 0xd8) > start) {
        ((Fn5Fn)fn_80402B10)(*(void**)(p + 0x14), time, 0, 0.0f, lbl_80543498);
        fn_80402628(*(void**)(p + 0x14), time, *(u8*)(*(u8**)(p + 0x14) + 0x28), 0);
        ((Fn5Fn)fn_80402B10)(*(void**)(p + 0x18), time, 0, 0.0f, lbl_80543498);
        fn_80402628(*(void**)(p + 0x18), time, *(u8*)(*(u8**)(p + 0x18) + 0x28), 0);
        ((Fn5Fn)fn_80402B10)(*(void**)(p + 0x1c), time, 0, 0.0f, lbl_80543498);
        fn_80402628(*(void**)(p + 0x1c), time, *(u8*)(*(u8**)(p + 0x1c) + 0x28), 0);
        {
            const u64* key;
            s32 j = 0;
            key = (const u64*)(base + 0x48);
            for (; j < 0x51; j++, key++) {
                fn_804023D0(*(void**)(p + 0x14), (*(J2DPane**)(p + 4))->search(*key), p[0x132 + j]);
            }
        }
        {
            const u64* key;
            s32 j = 0;
            key = (const u64*)(base + 0x2d0);
            for (; j < 0x13; j++, key++) {
                fn_804023D0(*(void**)(p + 0x14), (*(J2DPane**)(p + 8))->search(*key), p[0x183 + j]);
            }
        }
        if (*(s16*)(p + 0xd8) <= end) {
            fn_803BC6F0((char*)p, *(u32*)(p + 0xa4), (f32)(*(s16*)(p + 0xd8) - start) / (f32)time);
        }
    }

    row = p;
    i = 0;
    rowOff = 0;
    for (; i < 4; i++, rowOff += k, row += 4) {
        if (*(s16*)(p + 0xd8) > off + rowOff) {
            fn_80402940(*(void**)(row + 0x24), rowTime, 0.0f, lbl_8054349C, 0);
            fn_80402628(*(void**)(row + 0x24), rowTime, *(u8*)(*(u8**)(row + 0x24) + 0x28), 0);
            switch (i) {
            case 0: {
                s32 j = 0;
                const u64* key = (const u64*)(base + 0x7f8);
                for (; j < 4; j++, key++) {
                    screen = *(J2DPane**)(p + 8);
                    fn_804023D0(*(void**)(row + 0x24), screen->search(*key), p[0x19f + j]);
                }
                break;
            }
            case 1: {
                const u64* key;
                s32 j = 0;
                key = (const u64*)(base + 0x7d8);
                for (; j < 4; j++, key++) {
                    screen = *(J2DPane**)(p + 8);
                    fn_804023D0(*(void**)(row + 0x24), screen->search(*key), p[0x19f + j]);
                }
                break;
            }
            case 2: {
                const u64* key;
                s32 j = 0;
                key = (const u64*)(base + 0x7b8);
                for (; j < 4; j++, key++) {
                    screen = *(J2DPane**)(p + 8);
                    fn_804023D0(*(void**)(row + 0x24), screen->search(*key), p[0x19f + j]);
                }
                break;
            }
            case 3: {
                const u64* key;
                s32 j = 0;
                key = (const u64*)(base + 0x798);
                for (; j < 4; j++, key++) {
                    screen = *(J2DPane**)(p + 8);
                    fn_804023D0(*(void**)(row + 0x24), screen->search(*key), p[0x19f + j]);
                }
                break;
            }
            }
        }
    }

    f32 fileX = (*(f32*)(*(u8**)(p + 0x3c) + 0xc) + *(f32*)(*(u8**)(p + 0x40) + 0xc)) / 2.0f;
    f32 titleX = (*(f32*)(*(u8**)(p + 0x48) + 0xc) + *(f32*)(*(u8**)(p + 0x4c) + 0xc)) / 2.0f;
    k = 0;
    off = 0;
    do {
        if (*(s16*)(p + 0xd8) > c + off) {
            if (*(s32*)ord == 0) {
                *(f32*)(p + 0x70) = fileX - *(f32*)(*(u8**)(p + 0x38) + 0xc);
                *(f32*)(p + 0x64) = titleX - *(f32*)(*(u8**)(p + 0x44) + 0xc);
                PaneState_MoveFromCenter(*(void**)(p + 0x38 + *(s32*)ord * 4), 0.0f, *(f32*)(p + 0x70));
                PaneState_MoveFromCenter(*(void**)(p + 0x44 + *(s32*)ord * 4), 0.0f, *(f32*)(p + 0x64));
            } else if (*(s32*)ord == 1) {
                f32 fileLeft = *(f32*)(*(u8**)(p + 0x3c) + 0xc);
                *(f32*)(p + 0x74) = fileX - fileLeft + (f32)k * (*(f32*)(*(u8**)(p + 0x40) + 0xc) - fileLeft);
                f32 titleLeft = *(f32*)(*(u8**)(p + 0x48) + 0xc);
                *(f32*)(p + 0x68) = titleX - titleLeft + (f32)k * (*(f32*)(*(u8**)(p + 0x4c) + 0xc) - titleLeft);
                PaneState_MoveFromCenter(*(void**)(p + 0x38 + *(s32*)ord * 4), 0.0f, *(f32*)(p + 0x74));
                PaneState_MoveFromCenter(*(void**)(p + 0x44 + *(s32*)ord * 4), 0.0f, *(f32*)(p + 0x68));
            } else {
                *(f32*)(p + 0x78) = fileX - *(f32*)(*(u8**)(p + 0x3c) + 0xc);
                *(f32*)(p + 0x6c) = titleX - *(f32*)(*(u8**)(p + 0x48) + 0xc);
                PaneState_MoveFromCenter(*(void**)(p + 0x38 + *(s32*)ord * 4), 0.0f, *(f32*)(p + 0x78));
                PaneState_MoveFromCenter(*(void**)(p + 0x44 + *(s32*)ord * 4), 0.0f, *(f32*)(p + 0x6c));
            }
            ((Fn5Fn)fn_80402B10)(*(void**)(p + 0x38 + *(s32*)ord * 4), a, 0, lbl_80543498, 0.0f);
            fn_80402628(*(void**)(p + 0x38 + *(s32*)ord * 4), a, 0, *(u8*)(*(u8**)(p + 0x38 + *(s32*)ord * 4) + 0x28));
            idx = *(s32*)ord;
            {
                const u64* keys;
                J2DPane* pane;
                keys = (const u64*)(base + 0x780);
                pane = *(J2DPane**)(p + 8);
                fn_804023D0(*(void**)(p + 0x38 + idx * 4), pane->search(keys[idx]), p[0x125]);
                keys = (const u64*)(base + 0x768);
                pane = *(J2DPane**)(p + 8);
                fn_804023D0(*(void**)(p + 0x38 + idx * 4), pane->search(keys[idx]), p[0x126]);
                keys = (const u64*)(base + 0x750);
                pane = *(J2DPane**)(p + 8);
                fn_804023D0(*(void**)(p + 0x38 + idx * 4), pane->search(keys[idx]), p[0x127]);
                keys = (const u64*)(base + 0x6c8);
                pane = *(J2DPane**)(p + 8);
                fn_804023D0(*(void**)(p + 0x38 + idx * 4), pane->search(keys[idx]), p[0x128]);
                keys = (const u64*)(base + 0x6b0);
                pane = *(J2DPane**)(p + 8);
                fn_804023D0(*(void**)(p + 0x38 + idx * 4), pane->search(keys[idx]), p[0x129]);
                keys = (const u64*)(base + 0x698);
                pane = *(J2DPane**)(p + 8);
                fn_804023D0(*(void**)(p + 0x38 + idx * 4), pane->search(keys[idx]), p[0x12a]);
                keys = (const u64*)(base + 0x680);
                pane = *(J2DPane**)(p + 8);
                fn_804023D0(*(void**)(p + 0x38 + idx * 4), pane->search(keys[idx]), p[0x12b]);
                keys = (const u64*)(base + 0x668);
                pane = *(J2DPane**)(p + 8);
                fn_804023D0(*(void**)(p + 0x38 + idx * 4), pane->search(keys[idx]), p[0x12c]);
                keys = (const u64*)(base + 0x650);
                pane = *(J2DPane**)(p + 8);
                fn_804023D0(*(void**)(p + 0x38 + idx * 4), pane->search(keys[idx]), p[0x12d]);
                keys = (const u64*)(base + 0x638);
                pane = *(J2DPane**)(p + 8);
                fn_804023D0(*(void**)(p + 0x38 + idx * 4), pane->search(keys[idx]), p[0x12e]);
                keys = (const u64*)(base + 0x620);
                pane = *(J2DPane**)(p + 8);
                fn_804023D0(*(void**)(p + 0x38 + idx * 4), pane->search(keys[idx]), p[0x12f]);
                keys = (const u64*)(base + 0x608);
                pane = *(J2DPane**)(p + 8);
                fn_804023D0(*(void**)(p + 0x38 + idx * 4), pane->search(keys[idx]), p[0x130]);
                keys = (const u64*)(base + 0x5f0);
                pane = *(J2DPane**)(p + 8);
                fn_804023D0(*(void**)(p + 0x38 + idx * 4), pane->search(keys[idx]), p[0x131]);
            }

            ((Fn5Fn)fn_80402B10)(*(void**)(p + 0x44 + *(s32*)ord * 4), a, 0, lbl_80543498, 0.0f);
            fn_80402628(*(void**)(p + 0x44 + *(s32*)ord * 4), a, 0, *(u8*)(*(u8**)(p + 0x44 + *(s32*)ord * 4) + 0x28));
            idx = *(s32*)ord;
            {
                const u64* keys;
                J2DPane* pane;
                keys = (const u64*)(base + 0x5d8);
                pane = *(J2DPane**)(p + 8);
                fn_804023D0(*(void**)(p + 0x44 + idx * 4), pane->search(keys[idx]), p[0x118]);
                keys = (const u64*)(base + 0x5c0);
                pane = *(J2DPane**)(p + 8);
                fn_804023D0(*(void**)(p + 0x44 + idx * 4), pane->search(keys[idx]), p[0x119]);
                keys = (const u64*)(base + 0x5a8);
                pane = *(J2DPane**)(p + 8);
                fn_804023D0(*(void**)(p + 0x44 + idx * 4), pane->search(keys[idx]), p[0x11a]);
                keys = (const u64*)(base + 0x590);
                pane = *(J2DPane**)(p + 8);
                fn_804023D0(*(void**)(p + 0x44 + idx * 4), pane->search(keys[idx]), p[0x11b]);
                keys = (const u64*)(base + 0x578);
                pane = *(J2DPane**)(p + 8);
                fn_804023D0(*(void**)(p + 0x44 + idx * 4), pane->search(keys[idx]), p[0x11c]);
                keys = (const u64*)(base + 0x560);
                pane = *(J2DPane**)(p + 8);
                fn_804023D0(*(void**)(p + 0x44 + idx * 4), pane->search(keys[idx]), p[0x11d]);
                keys = (const u64*)(base + 0x548);
                pane = *(J2DPane**)(p + 8);
                fn_804023D0(*(void**)(p + 0x44 + idx * 4), pane->search(keys[idx]), p[0x11e]);
                keys = (const u64*)(base + 0x530);
                pane = *(J2DPane**)(p + 8);
                fn_804023D0(*(void**)(p + 0x44 + idx * 4), pane->search(keys[idx]), p[0x11f]);
                keys = (const u64*)(base + 0x518);
                pane = *(J2DPane**)(p + 8);
                fn_804023D0(*(void**)(p + 0x44 + idx * 4), pane->search(keys[idx]), p[0x120]);
                keys = (const u64*)(base + 0x500);
                pane = *(J2DPane**)(p + 8);
                fn_804023D0(*(void**)(p + 0x44 + idx * 4), pane->search(keys[idx]), p[0x121]);
                keys = (const u64*)(base + 0x4e8);
                pane = *(J2DPane**)(p + 8);
                fn_804023D0(*(void**)(p + 0x44 + idx * 4), pane->search(keys[idx]), p[0x122]);
                keys = (const u64*)(base + 0x4d0);
                pane = *(J2DPane**)(p + 8);
                fn_804023D0(*(void**)(p + 0x44 + idx * 4), pane->search(keys[idx]), p[0x123]);
                keys = (const u64*)(base + 0x4b8);
                pane = *(J2DPane**)(p + 8);
                fn_804023D0(*(void**)(p + 0x44 + idx * 4), pane->search(keys[idx]), p[0x124]);
            }
        }
        k++;
        off += b;
        ord += 4;
    } while (k < 2);

    *(f32*)(p + *(s32*)(p + 0xa4) * 4 + 0x70) = paneOffsetX(*(void**)(p + 0x38), *(void**)(p + *(s32*)(p + 0xa4) * 4 + 0x38));
    *(f32*)(p + *(s32*)(p + 0xa4) * 4 + 0x64) = paneOffsetX(*(void**)(p + 0x44), *(void**)(p + *(s32*)(p + 0xa4) * 4 + 0x44));
    if (*(s16*)(p + 0xd8) > max) {
        p[0x112] = p[0x110];
        p[0x110] = 0x19;
    }
}
#pragma opt_strength_reduction reset
#pragma opt_propagation reset
extern "C" void fn_803CABAC(u8* p) {
    f32 zero;
    f32 v;
    s32 i;

    if (fn_80309C4C(lbl_8053AD30, 0x1100, 1) != 0) {
        switch (*(s32*)(p + 0xa0)) {
        case 0:
            *(s32*)(lbl_8050EC80 + 0x10) = *(s32*)(p + 0xa4);
            *(OSTime*)(lbl_8050EC80 + *(s32*)(lbl_8050EC80 + 0x10) * 200 + 0x20) = OSGetTime();
            if (p[0x116] != 0) {
                fn_804310BC(lbl_8053AEC0);
                p[0x1a3] = 0;
            }
            fn_80403514(lbl_80529DEC);
            *(s32*)(p + 0x1a8) = 4;
            p[0x112] = p[0x110];
            p[0x110] = 0x28;
            lbl_80529DEC[0x23b] = *(s32*)(p + 0xa4);
            break;
        case 1:
            if ((s32)lbl_8053AAF8[0xff] != 0) {
                if (*(s32*)(p + 0xa4) == 0) {
                    if (*(u64*)(lbl_8050EC80 + 0xe8) == 0) {
                        *(s32*)(p + 0xa0) = 1;
                    } else {
                        *(s32*)(p + 0xa0) = 2;
                    }
                }
                if (*(s32*)(p + 0xa4) == 1) {
                    if (*(u64*)(lbl_8050EC80 + 0x1b0) == 0) {
                        *(s32*)(p + 0xa0) = 0;
                    } else {
                        *(s32*)(p + 0xa0) = 2;
                    }
                } else {
                    if (*(u64*)(lbl_8050EC80 + 0x20) == 0) {
                        *(s32*)(p + 0xa0) = 0;
                    } else {
                        *(s32*)(p + 0xa0) = 1;
                    }
                }
                *(s32*)(p + 0x84) = 0x61;
                FormatMessageAndMeasure(getStringPtr__10J2DTextBoxCFv(((J2DPane*)*(void**)(p + 8))->search(0x5466743031ULL)), *(s32*)(p + 0x84), 0, 0, 0);
                if (*(u32*)(p + 0x84) == 0x60 || *(u32*)(p + 0x84) == 0x64) {
                    *(s32*)(p + 0xb0) = 0x5a;
                }
                fn_803C1340(p);
                break;
            }
            return;
        case 2:
            if ((s32)lbl_8053AAF8[0xff] != 0 && *(u64*)(lbl_8050EC80 + *(s32*)(p + 0xa4) * 200 + 0x20) != 0) {
                p[0x114] = 1;
                *(s32*)(p + 0x84) = 0x5e;
                FormatMessageAndMeasure(getStringPtr__10J2DTextBoxCFv(((J2DPane*)*(void**)(p + 8))->search(0x5466743031ULL)), *(s32*)(p + 0x84), 0, 0, 0);
                if (*(u32*)(p + 0x84) == 0x60 || *(u32*)(p + 0x84) == 0x64) {
                    *(s32*)(p + 0xb0) = 0x5a;
                }
                ((J2DPane*)*(void**)(*(u8**)(p + 0x34) + 4))->setAlpha(0);
                fn_804023D0(*(void**)(p + 0x34), ((J2DPane*)*(void**)(p + 8))->search(0x5061636375723031ULL), *(u8*)(*(char**)(p + 0x34) + 0x28));
                *(s16*)(*(char**)(p + 0x34) + 0x26) = 0;
                setCopDelColors(p);
                *(s16*)(*(char**)(p + 0x24) + 0x22) = 0;
                *(s16*)(*(char**)(p + 0x24) + 0x26) = 0;
                *(s16*)(*(char**)(p + 0x28) + 0x22) = 0;
                *(s16*)(*(char**)(p + 0x28) + 0x26) = 0;
                *(s16*)(*(char**)(p + 0x2c) + 0x22) = 0;
                *(s16*)(*(char**)(p + 0x2c) + 0x26) = 0;
                *(s16*)(*(char**)(p + 0x30) + 0x22) = 0;
                *(s16*)(*(char**)(p + 0x30) + 0x26) = 0;
                *(s16*)(p + 0xd8) = 0;
                *(s16*)(p + 0xda) = 0;
                p[0x112] = p[0x110];
                p[0x110] = 0x1f;
                break;
            }
            return;
        case 3:
            fn_803C21A8(p);
            break;
        }
        if (*(s32*)(p + 0xa0) != 3) {
            fn_80458880(lbl_8053AF80, 0xb, -1);
        } else {
            fn_80458880(lbl_8053AF80, 0xc, -1);
        }
    } else if (fn_80309C4C(lbl_8053AD30, 0x200, 1) != 0) {
        fn_803C21A8(p);
        fn_80458880(lbl_8053AF80, 0xc, -1);
    } else if (fn_80309A9C(lbl_8053AD30, 2, 1) != 0) {
        fn_80458880(lbl_8053AF80, 0x26, -1);
        if (*(u64*)(lbl_8050EC80 + *(s32*)(p + 0xa4) * 200 + 0x20) == 0) {
            if (*(s32*)(p + 0xa0) == 0) {
                *(s32*)(p + 0xa0) = 3;
            } else {
                *(s32*)(p + 0xa0) = 0;
            }
        } else {
            *(s32*)(p + 0xa0) = *(s32*)(p + 0xa0) + 1;
            if (*(s32*)(p + 0xa0) >= 4) {
                *(s32*)(p + 0xa0) = 0;
            }
        }
        *(s16*)(p + 0xda) = 1;
        *(s16*)(*(u8**)(p + 0x34) + 0x26) = 0x1e;
    } else if (fn_80309A9C(lbl_8053AD30, 1, 1) != 0) {
        fn_80458880(lbl_8053AF80, 0x26, -1);
        if (*(u64*)(lbl_8050EC80 + *(s32*)(p + 0xa4) * 200 + 0x20) == 0) {
            if (*(s32*)(p + 0xa0) == 0) {
                *(s32*)(p + 0xa0) = 3;
            } else {
                *(s32*)(p + 0xa0) = 0;
            }
        } else {
            *(s32*)(p + 0xa0) = *(s32*)(p + 0xa0) - 1;
            if (*(s32*)(p + 0xa0) < 0) {
                *(s32*)(p + 0xa0) = 3;
            }
        }
        *(s16*)(p + 0xda) = 1;
        *(s16*)(*(u8**)(p + 0x34) + 0x26) = 0x1e;
    }

    if (p[0x110] == 0x13) {
        v = 0.0f;
        if (*(s16*)(p + 0xda) != 0) {
            if (*(s16*)(p + 0xda) < 5) {
                v = 5.0f * (f32)(*(s16*)(p + 0xda) * *(s16*)(p + 0xda)) / 25.0f;
                (*(s16*)(p + 0xda))++;
            } else if (*(s16*)(p + 0xda) < 10) {
                v = 5.0f * (f32)((10 - *(s16*)(p + 0xda)) * (10 - *(s16*)(p + 0xda))) / 25.0f;
                (*(s16*)(p + 0xda))++;
            } else {
                *(s16*)(p + 0xda) = 0;
            }
        }
        zero = 0.0f;
        for (i = 0; i < 4; i++) {
            if (zero != v && i == *(s32*)(p + 0xa0)) {
                PaneState_MoveFromCenter(*(void**)(p + 0x24 + i * 4), zero, v);
            } else {
                PaneState_MoveFromCenter(*(void**)(p + 0x24 + i * 4), 0.0f, 0.0f);
            }
        }
        PaneState_MoveFromCenter(*(void**)(p + 0x34), *(f32*)(((u8**)(p + 0x24))[*(s32*)(p + 0xa0)] + 8) - *(f32*)(*(u8**)(p + 0x24) + 8), v);
        fn_8040245C(*(void**)(p + 0x34), 0x3c, 0, (*(u8**)(p + 0x34))[0x28], 1);
        fn_804023D0(*(void**)(p + 0x34), ((J2DPane*)*(void**)(p + 8))->search(0x5061636375723031ULL), (*(u8**)(p + 0x34))[0x28]);
    }
}

#pragma opt_propagation off
extern "C" void fn_803CB3DC(u8* p) {
 const u8* base = lbl_804765D0;
 u8* tbl = lbl_8050DB0C;
 s32 b = *(s16*)(tbl+0x17e);
 s32 c = *(s16*)(tbl+0x180);
 s32 a = *(s16*)(tbl+0x17c);
 s32 lim = c+(a+b);
 s32 d = *(s16*)(tbl+0x182);
 s32 e = *(s16*)(tbl+0x184);
 s32 f = *(s16*)(tbl+0x186);
 s32 g = *(s16*)(tbl+0x188);
 s32 h = *(s16*)(tbl+0x18a);
 if(lim<d+e) lim=d+e;
 s32 tail=g+h*3;
 tail=f+tail;
 if(lim<tail) lim=tail;
 s32 ids[2]; s32* id=ids; s32* dst=id;
 for(s32 j=0;j<3;j++){if(j!=*(s32*)(p+0xa4)) *dst++=j;}
 *(s16*)(p+0xd8)+=1;
 s32 off; s32 i;
 i=0;off=0;
 for(;i<2;i++,off+=c,id++) {
 if(*(s16*)(p+0xd8)>a+off) {
 ((Fn5Fn)fn_80402B10)(*(void**)(p+0x38+*id*4),b,0,lbl_80543458,lbl_80543498);
 fn_80402628(*(void**)(p+0x38+*id*4),b,(*(u8**)(p+0x38+*id*4))[0x28],0);
 s32 idx=*id;
 s32 cell;
#define KB(o, fl) { const u64* key = (const u64*)(base + o); fn_804023D0(*(void**)(p+cell),((J2DPane*)*(void**)(p+8))->search(key[idx]),p[fl]); }
 { const u64* key = (const u64*)(base + 0x780); fn_804023D0(*(void**)(p+(cell=(idx<<2)+0x38)),((J2DPane*)*(void**)(p+8))->search(key[idx]),p[0x125]); }
 KB(0x768,0x126) KB(0x750,0x127) KB(0x6c8,0x128) KB(0x6b0,0x129) KB(0x698,0x12a) KB(0x680,0x12b)
 KB(0x668,0x12c) KB(0x650,0x12d) KB(0x638,0x12e) KB(0x620,0x12f) KB(0x608,0x130) KB(0x5f0,0x131)
 ((Fn5Fn)fn_80402B10)(*(void**)(p+0x44+*id*4),b,0,lbl_80543458,lbl_80543498);
 fn_80402628(*(void**)(p+0x44+*id*4),b,(*(u8**)(p+0x44+*id*4))[0x28],0);
 idx=*id;
 { const u64* key = (const u64*)(base + 0x5d8); fn_804023D0(*(void**)(p+(cell=(idx<<2)+0x44)),((J2DPane*)*(void**)(p+8))->search(key[idx]),p[0x118]); }
 KB(0x5c0,0x119) KB(0x5a8,0x11a) KB(0x590,0x11b) KB(0x578,0x11c) KB(0x560,0x11d) KB(0x548,0x11e)
 KB(0x530,0x11f) KB(0x518,0x120) KB(0x500,0x121) KB(0x4e8,0x122) KB(0x4d0,0x123) KB(0x4b8,0x124)
#undef KB
 }}
 if(*(s32*)(p+0xa4)!=0 && *(s16*)(p+0xd8)>a){
 {u8* q=p; q+=*(s32*)(p+0xa4)*4;
 f32 other=*(f32*)(*(u8**)(q+0x38)+0xc);
 f32 delta=*(f32*)(*(u8**)(p+0x38)+0xc)-other;
 fn_80402940(*(void**)(q+0x38),b,lbl_80543458,delta,0);}
 {u8* q=p; q+=*(s32*)(p+0xa4)*4;
 f32 other=*(f32*)(*(u8**)(q+0x44)+0xc);
 f32 delta=*(f32*)(*(u8**)(p+0x44)+0xc)-other;
 fn_80402940(*(void**)(q+0x44),b,lbl_80543458,delta,0);}
 }
 if(*(s16*)(p+0xd8)>d){
 ((Fn5Fn)fn_80402B10)(*(void**)(p+0x14),e,0,lbl_80543498,lbl_80543458);
 fn_80402628(*(void**)(p+0x14),e,0,(*(u8**)(p+0x14))[0x28]);
 ((Fn5Fn)fn_80402B10)(*(void**)(p+0x18),e,0,lbl_80543498,lbl_80543458);
 fn_80402628(*(void**)(p+0x18),e,0,(*(u8**)(p+0x18))[0x28]);
 ((Fn5Fn)fn_80402B10)(*(void**)(p+0x1c),e,0,lbl_80543498,lbl_80543458);
 fn_80402628(*(void**)(p+0x1c),e,0,(*(u8**)(p+0x1c))[0x28]);
 {s32 k;const u8* kp; k=0;kp=base+0x48;for(;k<0x51;k++,kp+=8)fn_804023D0(*(void**)(p+0x14),((J2DPane*)*(void**)(p+4))->search(*(u64*)kp),p[k+0x132]);}
 {s32 k;const u8* kp; k=0;kp=base+0x2d0;for(;k<0x13;k++,kp+=8)fn_804023D0(*(void**)(p+0x14),((J2DPane*)*(void**)(p+8))->search(*(u64*)kp),p[k+0x183]);}
 }
 u8* q=p; s32 row=0; off=0;
 for(;row<4;row++,off+=h,q+=4){
 if(*(s16*)(p+0xd8)>f+off){
 fn_80402940(*(void**)(q+0x24),g,lbl_80543458,lbl_8054349C,0);
 fn_80402628(*(void**)(q+0x24),g,0,(*(u8**)(q+0x24))[0x28]);
 switch(row){
 case 0:{s32 k;const u8* kp; k=0;kp=base+0x7f8;for(;k<4;k++,kp+=8)fn_804023D0(*(void**)(q+0x24),((J2DPane*)*(void**)(p+8))->search(*(u64*)kp),p[k+0x19f]);}break;
 case 1:{s32 k;const u8* kp; k=0;kp=base+0x7d8;for(;k<4;k++,kp+=8)fn_804023D0(*(void**)(q+0x24),((J2DPane*)*(void**)(p+8))->search(*(u64*)kp),p[k+0x19f]);}break;
 case 2:{s32 k;const u8* kp; k=0;kp=base+0x7b8;for(;k<4;k++,kp+=8)fn_804023D0(*(void**)(q+0x24),((J2DPane*)*(void**)(p+8))->search(*(u64*)kp),p[k+0x19f]);}break;
 case 3:{s32 k;const u8* kp; k=0;kp=base+0x798;for(;k<4;k++,kp+=8)fn_804023D0(*(void**)(q+0x24),((J2DPane*)*(void**)(p+8))->search(*(u64*)kp),p[k+0x19f]);}break;
 }}}
 if(*(s16*)(p+0xd8)>lim){p[0x112]=p[0x110];p[0x110]=0x13;}
}
#pragma opt_propagation reset
extern "C" void fn_803CBE38(char* p) {
    int r;
    r = fn_803B9A94(lbl_8051C1A0, *(u32*)(p + 0x5c), 0x258, *(u32*)(p + 0x60), 0x1d4c, 0);
    if (r != 0) {
        if (r == 1) {
            lbl_8053AAF8[0xff] = 1;
            fn_803C24BC(p);
            *(u64*)(lbl_8050EC80 + 8) = *(u64*)(lbl_8051C1A0 + 0x1ff8);
        } else if (r == 2) {
            p[0x112] = p[0x110];
            p[0x110] = 1;
        }
    }
}

extern "C" void fn_803CBEE0(void) {
    OSResetSystem(1, 1, 1);
}

extern "C" void fn_803CBF0C(char* p) {
    if (fn_80309C4C(lbl_8053AD30, 1, 1) != 0) {
        if (*(u8*)(p + 0x114) != 0) {
            *(u8*)(p + 0x114) = *(u8*)(p + 0x114) - 1;
            fn_80458880(lbl_8053AF80, 0x26, -1);
        }
    } else if (fn_80309C4C(lbl_8053AD30, 2, 1) != 0) {
        if (*(u8*)(p + 0x114) < 1) {
            *(u8*)(p + 0x114) = *(u8*)(p + 0x114) + 1;
            fn_80458880(lbl_8053AF80, 0x26, -1);
        }
    } else if (fn_80309C4C(lbl_8053AD30, 0x100, 1) != 0) {
        if (*(u8*)(p + 0x114) == 0) {
            *(s32*)(p + 0x80) = 0;
            *(u8*)(p + 0x112) = *(u8*)(p + 0x110);
            *(u8*)(p + 0x110) = 0x10;
            fn_80458880(lbl_8053AF80, 0xb, -1);
        } else {
            if (*(u8*)((u8*)lbl_8053AAF8 + 0x7f) != 0) {
                *(s32*)(p + 0x80) = 0x5c;
            } else {
                *(s32*)(p + 0x80) = 0x256;
            }
            *(u8*)(p + 0x112) = *(u8*)(p + 0x110);
            *(u8*)(p + 0x110) = 3;
            fn_80458880(lbl_8053AF80, 0xc, -1);
        }
    }
}

extern "C" void* lbl_8053AD30;
extern "C" void* lbl_8053AF80;
extern "C" u32 fn_80309C4C(void* a, u32 b, int c);
extern "C" void fn_80458880(void* a, int b, int c);
extern "C" void fn_803CC048(char* p) {
    if (*(s32*)(p + 0xb0) > 0) {
        *(s32*)(p + 0xb0) = *(s32*)(p + 0xb0) - 1;
    }
    if (fn_80309C4C(lbl_8053AD30, 0x1300, 1) != 0 || *(s32*)(p + 0xb0) == 0) {
        *(s32*)(p + 0xb0) = -1;
        *(s32*)(p + 0x80) = 0;
        p[0x112] = p[0x110];
        p[0x110] = 1;
        fn_80458880(lbl_8053AF80, 0xb, -1);
    }
}

extern "C" char lbl_80529DEC[];
extern "C" int fn_803B9C5C(void* a);
extern "C" void fn_803CC0D8(char* p) {
    int r = fn_803B9C5C(lbl_8051C1A0);
    if (r == 1) {
        *(s32*)(p + 0x80) = 0x55;
        p[0x112] = p[0x110];
        p[0x110] = 0xe;
        p[0x113] = 0;
        lbl_80529DEC[0x24c] = 0;
        *(s32*)(p + 0xb0) = 0x5a;
    } else if (r == 2) {
        *(s32*)(p + 0x80) = 0x56;
        p[0x112] = p[0x110];
        p[0x110] = 0;
        p[0x113] = 0;
        lbl_80529DEC[0x24c] = 0;
    }
}

extern "C" void fn_803B9DDC(void* a);
extern "C" void fn_803CC17C(u8* p) {
    if (fn_80309C4C(lbl_8053AD30, 1, 1) != 0) {
        if (p[0x114] != 0) {
            p[0x114] = p[0x114] - 1;
            fn_80458880(lbl_8053AF80, 0x26, -1);
        }
    } else {
        if (fn_80309C4C(lbl_8053AD30, 2, 1) != 0) {
            if (p[0x114] < 1) {
                p[0x114] = p[0x114] + 1;
                fn_80458880(lbl_8053AF80, 0x26, -1);
            }
        } else {
            if (fn_80309C4C(lbl_8053AD30, 0x100, 1) != 0) {
                if (p[0x114] == 0) {
                    fn_803B9DDC(lbl_8051C1A0);
                    *(s32*)(p + 0x80) = 0x54;
                    p[0x112] = p[0x110];
                    p[0x110] = 0xd;
                    p[0x113] = 1;
                    lbl_80529DEC[0x24c] = 1;
                    fn_80458880(lbl_8053AF80, 0xb, -1);
                } else {
                    *(s32*)(p + 0x80) = 0x52;
                    p[0x112] = p[0x110];
                    p[0x110] = 2;
                    fn_80458880(lbl_8053AF80, 0xc, -1);
                }
            }
        }
    }
}

extern "C" void fn_803CC2BC(char* p) {
    if (fn_80309C4C(lbl_8053AD30, 1, 1) != 0) {
        if (*(u8*)(p + 0x114) != 0) {
            *(u8*)(p + 0x114) = *(u8*)(p + 0x114) - 1;
            fn_80458880(lbl_8053AF80, 0x26, -1);
        }
    } else if (fn_80309C4C(lbl_8053AD30, 2, 1) != 0) {
        if (*(u8*)(p + 0x114) < 1) {
            *(u8*)(p + 0x114) = *(u8*)(p + 0x114) + 1;
            fn_80458880(lbl_8053AF80, 0x26, -1);
        }
    } else if (fn_80309C4C(lbl_8053AD30, 0x100, 1) != 0) {
        if (*(u8*)(p + 0x114) == 0) {
            *(s32*)(p + 0x80) = 0x53;
            *(u8*)(p + 0x112) = *(u8*)(p + 0x110);
            *(u8*)(p + 0x110) = 0xc;
            fn_80458880(lbl_8053AF80, 0xb, -1);
        } else {
            *(s32*)(p + 0x80) = 0x52;
            *(u8*)(p + 0x112) = *(u8*)(p + 0x110);
            *(u8*)(p + 0x110) = 2;
            fn_80458880(lbl_8053AF80, 0xc, -1);
        }
    }
}

extern "C" void fn_803CC3DC(char* p) {
    if (*(s32*)(p + 0xb0) > 0) {
        *(s32*)(p + 0xb0) = *(s32*)(p + 0xb0) - 1;
    }
    if (fn_80309C4C(lbl_8053AD30, 0x1300, 1) != 0 || *(s32*)(p + 0xb0) == 0) {
        *(s32*)(p + 0xb0) = -1;
        *(s32*)(p + 0x80) = 0;
        lbl_8053AAF8[0xff] = 1;
        fn_803C24BC(p);
        fn_80458880(lbl_8053AF80, 0xb, -1);
        *(u64*)(lbl_8050EC80 + 8) = *(u64*)(lbl_8051C1A0 + 0x1ff8);
    }
}

extern "C" void fn_803CC490(char* p) {
    int r = fn_803B9BDC(lbl_8051C1A0);
    if (r == 1) {
        *(s32*)(p + 0x80) = 0x5b;
        p[0x112] = p[0x110];
        p[0x110] = 0xa;
        p[0x113] = 0;
        lbl_80529DEC[0x24c] = 0;
        *(s32*)(p + 0xb0) = 0x5a;
    } else if (r == 2) {
        *(s32*)(p + 0x80) = 0x5a;
        fn_803CE4CC(p);
        p[0x112] = p[0x110];
        p[0x110] = 0;
        p[0x113] = 0;
        lbl_80529DEC[0x24c] = 0;
    }
}

extern "C" void fn_803CC53C(char* p) {
    u64 serial;
    fn_803B93E8(lbl_8050EC80, *(void**)(p + 0x5c), *(void**)(p + 0x60), 0);
    fn_803BACF8(*(void**)(p + 0x5c), 0);
    fn_803B93E8(lbl_8050EC80, *(void**)(p + 0x5c), *(void**)(p + 0x60), 1);
    fn_803BACF8(*(void**)(p + 0x5c), 1);
    fn_803B93E8(lbl_8050EC80, *(void**)(p + 0x5c), *(void**)(p + 0x60), 2);
    fn_803BACF8(*(void**)(p + 0x5c), 2);
    fn_803B9D54(lbl_8051C1A0, *(void**)(p + 0x5c), 0x258, *(void**)(p + 0x60), 0x1d4c, 0);
    p[0x112] = p[0x110];
    p[0x110] = 9;
    CARDGetSerialNo(((u8*)lbl_8051C1A0)[0x1ff4], &serial);
    *(u64*)(lbl_8051C1A0 + 0x1ff8) = serial;
}

extern "C" void fn_803CC62C(u8* p) {
    u32 r;
    r = fn_80309C4C(lbl_8053AD30, 1, 1);
    if (r != 0) {
        if (p[0x114] != 0) {
            p[0x114] = p[0x114] - 1;
            fn_80458880(lbl_8053AF80, 0x26, -1);
        }
    } else {
        r = fn_80309C4C(lbl_8053AD30, 2, 1);
        if (r != 0) {
            if (p[0x114] < 1) {
                p[0x114] = p[0x114] + 1;
                fn_80458880(lbl_8053AF80, 0x26, -1);
            }
        } else {
            r = fn_80309C4C(lbl_8053AD30, 0x100, 1);
            if (r != 0) {
                if (p[0x114] == 0) {
                    *(s32*)(p + 0x80) = 0x59;
                    p[0x112] = p[0x110];
                    p[0x110] = 8;
                    p[0x113] = 1;
                    lbl_80529DEC[0x24c] = 1;
                    fn_80458880(lbl_8053AF80, 0xb, -1);
                } else {
                    *(s32*)(p + 0x80) = 0x58;
                    p[0x112] = p[0x110];
                    p[0x110] = 2;
                    fn_80458880(lbl_8053AF80, 0xc, -1);
                }
            }
        }
    }
}

#pragma opt_propagation off
#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
extern "C" void fn_803CC760(MenuSlots24* menu) {
    u8* p = (u8*)menu;
    s32 mx;
    s32 t168;
    s32 t16c;
    s32 t16e;
    int t170;
    s32 t172;
    s16 t174;
    s32 t176;
    s32 aVal, sVal;
    s32 ord[2];
    s32* pw;
    u8* keys;
    s32 i, j;
    u8* base = (u8*)lbl_804765D0;
    u8* tb = lbl_8050DB0C;

    t170 = *(s16*)(tb + 0x170);
    t16e = *(s16*)(tb + 0x16e);
    t168 = *(s16*)(tb + 0x168);
    s32 t16a;
    t16a = *(s16*)(tb + 0x16a);
    t16c = *(s16*)(tb + 0x16c);
    t172 = *(s16*)(tb + 0x172);
    t174 = *(s16*)(tb + 0x174);
    t176 = *(s16*)(tb + 0x176);
    mx = t168 + t16a;
    aVal = t170 * 3;
    addMenuTiming(aVal, t16e);
    addMenuTiming(aVal, t16c);
    if (mx < aVal) mx = aVal;
    sVal = t174 + t176;
    addMenuTiming(sVal, t172);
    if (mx < sVal) mx = sVal;
    u8* ordWalker = (u8*)ord;
    pw = (s32*)ordWalker;
    for (s32 n = 0; n < 3; n++) if (n != *(s32*)(p + 0xa4)) *pw++ = n;

    *(s16*)(p + 0xd8) += 1;
    if (*(s16*)(p + 0xd8) > t168) {
        ((Fn5Fn)fn_80402B10)(*(void**)(p + 0x14), t16a, 0, lbl_80543458, lbl_80543498);
        fn_80402628(*(void**)(p + 0x14), t16a, *(u8*)(*(u8**)(p + 0x14) + 0x28), 0);
        ((Fn5Fn)fn_80402B10)(*(void**)(p + 0x18), t16a, 0, lbl_80543458, lbl_80543498);
        fn_80402628(*(void**)(p + 0x18), t16a, *(u8*)(*(u8**)(p + 0x18) + 0x28), 0);
        ((Fn5Fn)fn_80402B10)(*(void**)(p + 0x1c), t16a, 0, lbl_80543458, lbl_80543498);
        fn_80402628(*(void**)(p + 0x1c), t16a, *(u8*)(*(u8**)(p + 0x1c) + 0x28), 0);
        {u8* keys;
        for (i = 0, keys = base + 0x48; i < 0x51; i++, keys += 8) {
            void* o = (*(J2DPane**)(p + 4))->search(*(u64*)keys);
            fn_804023D0(*(void**)(p + 0x14), o, ((MenuSlots24*)p)->flags132[(u32)i]); }}
        {u8* keys;
        for (i = 0, keys = base + 0x2d0; i < 0x13; i++, keys += 8) {
            void* o = (*(J2DPane**)(p + 8))->search(*(u64*)keys);
            fn_804023D0(*(void**)(p + 0x14), o, ((MenuSlots24*)p)->flags183[(u32)i]); }}
    }
    u8* q = p;
    s32 offset = 0;
    for (i = 0; i < 4; i++, q += 4, offset += t170) {
        if (*(s16*)(p + 0xd8) > t16c + offset) {
            fn_80402940(*(void**)(q + 0x24), t16e, lbl_80543458, lbl_8054349C, 0);
            fn_80402628(*(void**)(q + 0x24), t16e, (*(u8**)(q + 0x24))[0x28], 0);
            switch (i) {
            case 0:{j=0;keys=base+0x7f8;
                do {void* o=(*(J2DPane**)(p+8))->search(*(u64*)keys);fn_804023D0(*(void**)(q+0x24),o,((MenuSlots24*)p)->flags19f[(u32)j]);j++;keys+=8;}while(j<4);}break;
            case 1:{j=0;keys=base+0x7d8;
                do {void* o=(*(J2DPane**)(p+8))->search(*(u64*)keys);fn_804023D0(*(void**)(q+0x24),o,((MenuSlots24*)p)->flags19f[(u32)j]);j++;keys+=8;}while(j<4);}break;
            case 2:{j=0;keys=base+0x7b8;
                do {void* o=(*(J2DPane**)(p+8))->search(*(u64*)keys);fn_804023D0(*(void**)(q+0x24),o,((MenuSlots24*)p)->flags19f[(u32)j]);j++;keys+=8;}while(j<4);}break;
            case 3:{j=0;keys=base+0x798;
                do {void* o=(*(J2DPane**)(p+8))->search(*(u64*)keys);fn_804023D0(*(void**)(q+0x24),o,((MenuSlots24*)p)->flags19f[(u32)j]);j++;keys+=8;}while(j<4);}break;
            }
        }
    }

    s32 off, k;
    unsigned int idx;
    void* pane;
    k = 0;
    off = 0;
    do {
        if (*(s16*)(p + 0xd8) > t172 + off) {
            ((Fn5Fn)fn_80402B10)(*(void**)(p + 0x38 + *(s32*)ordWalker * 4), t174, 0, lbl_80543498, lbl_80543458);
            fn_80402628(*(void**)(p + 0x38 + *(s32*)ordWalker * 4), t174, 0, *(u8*)(*(u8**)(p + 0x38 + *(s32*)ordWalker * 4) + 0x28));
            idx = *(s32*)ordWalker;
            { const u64* keys = (const u64*)(base + 0x780); pane = (*(J2DPane**)(p + 8))->search(keys[idx]); fn_804023D0(*(void**)(p + 0x38 + idx * 4), pane, p[0x125]); }
            { const u64* keys = (const u64*)(base + 0x768); pane = (*(J2DPane**)(p + 8))->search(keys[idx]); fn_804023D0(*(void**)(p + 0x38 + idx * 4), pane, p[0x126]); }
            { const u64* keys = (const u64*)(base + 0x750); pane = (*(J2DPane**)(p + 8))->search(keys[idx]); fn_804023D0(*(void**)(p + 0x38 + idx * 4), pane, p[0x127]); }
            { const u64* keys = (const u64*)(base + 0x6c8); pane = (*(J2DPane**)(p + 8))->search(keys[idx]); fn_804023D0(*(void**)(p + 0x38 + idx * 4), pane, p[0x128]); }
            { const u64* keys = (const u64*)(base + 0x6b0); pane = (*(J2DPane**)(p + 8))->search(keys[idx]); fn_804023D0(*(void**)(p + 0x38 + idx * 4), pane, p[0x129]); }
            { const u64* keys = (const u64*)(base + 0x698); pane = (*(J2DPane**)(p + 8))->search(keys[idx]); fn_804023D0(*(void**)(p + 0x38 + idx * 4), pane, p[0x12a]); }
            { const u64* keys = (const u64*)(base + 0x680); pane = (*(J2DPane**)(p + 8))->search(keys[idx]); fn_804023D0(*(void**)(p + 0x38 + idx * 4), pane, p[0x12b]); }
            { const u64* keys = (const u64*)(base + 0x668); pane = (*(J2DPane**)(p + 8))->search(keys[idx]); fn_804023D0(*(void**)(p + 0x38 + idx * 4), pane, p[0x12c]); }
            { const u64* keys = (const u64*)(base + 0x650); pane = (*(J2DPane**)(p + 8))->search(keys[idx]); fn_804023D0(*(void**)(p + 0x38 + idx * 4), pane, p[0x12d]); }
            { const u64* keys = (const u64*)(base + 0x638); pane = (*(J2DPane**)(p + 8))->search(keys[idx]); fn_804023D0(*(void**)(p + 0x38 + idx * 4), pane, p[0x12e]); }
            { const u64* keys = (const u64*)(base + 0x620); pane = (*(J2DPane**)(p + 8))->search(keys[idx]); fn_804023D0(*(void**)(p + 0x38 + idx * 4), pane, p[0x12f]); }
            { const u64* keys = (const u64*)(base + 0x608); pane = (*(J2DPane**)(p + 8))->search(keys[idx]); fn_804023D0(*(void**)(p + 0x38 + idx * 4), pane, p[0x130]); }
            { const u64* keys = (const u64*)(base + 0x5f0); pane = (*(J2DPane**)(p + 8))->search(keys[idx]); fn_804023D0(*(void**)(p + 0x38 + idx * 4), pane, p[0x131]); }
            ((Fn5Fn)fn_80402B10)(*(void**)(p + 0x44 + *(s32*)ordWalker * 4), t174, 0, lbl_80543498, lbl_80543458);
            fn_80402628(*(void**)(p + 0x44 + *(s32*)ordWalker * 4), t174, 0, *(u8*)(*(u8**)(p + 0x44 + *(s32*)ordWalker * 4) + 0x28));
            idx = *(s32*)ordWalker;
            { const u64* keys = (const u64*)(base + 0x5d8); pane = (*(J2DPane**)(p + 8))->search(keys[idx]); fn_804023D0(*(void**)(p + 0x44 + idx * 4), pane, p[0x118]); }
            { const u64* keys = (const u64*)(base + 0x5c0); pane = (*(J2DPane**)(p + 8))->search(keys[idx]); fn_804023D0(*(void**)(p + 0x44 + idx * 4), pane, p[0x119]); }
            { const u64* keys = (const u64*)(base + 0x5a8); pane = (*(J2DPane**)(p + 8))->search(keys[idx]); fn_804023D0(*(void**)(p + 0x44 + idx * 4), pane, p[0x11a]); }
            { const u64* keys = (const u64*)(base + 0x590); pane = (*(J2DPane**)(p + 8))->search(keys[idx]); fn_804023D0(*(void**)(p + 0x44 + idx * 4), pane, p[0x11b]); }
            { const u64* keys = (const u64*)(base + 0x578); pane = (*(J2DPane**)(p + 8))->search(keys[idx]); fn_804023D0(*(void**)(p + 0x44 + idx * 4), pane, p[0x11c]); }
            { const u64* keys = (const u64*)(base + 0x560); pane = (*(J2DPane**)(p + 8))->search(keys[idx]); fn_804023D0(*(void**)(p + 0x44 + idx * 4), pane, p[0x11d]); }
            { const u64* keys = (const u64*)(base + 0x548); pane = (*(J2DPane**)(p + 8))->search(keys[idx]); fn_804023D0(*(void**)(p + 0x44 + idx * 4), pane, p[0x11e]); }
            { const u64* keys = (const u64*)(base + 0x530); pane = (*(J2DPane**)(p + 8))->search(keys[idx]); fn_804023D0(*(void**)(p + 0x44 + idx * 4), pane, p[0x11f]); }
            { const u64* keys = (const u64*)(base + 0x518); pane = (*(J2DPane**)(p + 8))->search(keys[idx]); fn_804023D0(*(void**)(p + 0x44 + idx * 4), pane, p[0x120]); }
            { const u64* keys = (const u64*)(base + 0x500); pane = (*(J2DPane**)(p + 8))->search(keys[idx]); fn_804023D0(*(void**)(p + 0x44 + idx * 4), pane, p[0x121]); }
            { const u64* keys = (const u64*)(base + 0x4e8); pane = (*(J2DPane**)(p + 8))->search(keys[idx]); fn_804023D0(*(void**)(p + 0x44 + idx * 4), pane, p[0x122]); }
            { const u64* keys = (const u64*)(base + 0x4d0); pane = (*(J2DPane**)(p + 8))->search(keys[idx]); fn_804023D0(*(void**)(p + 0x44 + idx * 4), pane, p[0x123]); }
            { const u64* keys = (const u64*)(base + 0x4b8); pane = (*(J2DPane**)(p + 8))->search(keys[idx]); fn_804023D0(*(void**)(p + 0x44 + idx * 4), pane, p[0x124]); }
        }
        k++;
        off += t176;
        ordWalker += 4;
    } while (k < 2);

    if (*(s32*)(p + 0xa4) != 0 && *(s16*)(p + 0xd8) > t172) {
        MenuSlots38* slots = (MenuSlots38*)p;
        fn_80402940(slots->slot[*(s32*)(p + 0xa4)], t174,
            *(f32*)(slots->slot[0] + 0xc) - *(f32*)(slots->slot[*(s32*)(p + 0xa4)] + 0xc), lbl_80543458, 0);
        MenuSlots44* slots2 = (MenuSlots44*)p;
        fn_80402940(slots2->slot[*(s32*)(p + 0xa4)], t174,
            *(f32*)(slots2->slot[0] + 0xc) - *(f32*)(slots2->slot[*(s32*)(p + 0xa4)] + 0xc), lbl_80543458, 0);
    }
    if (*(s16*)(p + 0xd8) > mx) {
        {
            u32 b;
            u32 a;
            a = *(u32*)(p + 0xe0);
            b = *(u32*)(p + 0xe4);
            FsaVObj* r = (FsaVObj*)((J2DPane*)*(void**)(p + 8))->search(0x50636f70623031ULL);
            r->v76(&b, &a);
        }
        {
            u32 b;
            u32 a;
            a = *(u32*)(p + 0xe0);
            b = *(u32*)(p + 0xe4);
            FsaVObj* r = (FsaVObj*)((J2DPane*)*(void**)(p + 8))->search(0x50636f70623032ULL);
            r->v76(&b, &a);
        }
        {
            u32 b;
            u32 a;
            a = *(u32*)(p + 0xe0);
            b = *(u32*)(p + 0xe4);
            FsaVObj* r = (FsaVObj*)((J2DPane*)*(void**)(p + 8))->search(0x5064656c623031ULL);
            r->v76(&b, &a);
        }
        {
            u32 b;
            u32 a;
            a = *(u32*)(p + 0xe0);
            b = *(u32*)(p + 0xe4);
            FsaVObj* r = (FsaVObj*)((J2DPane*)*(void**)(p + 8))->search(0x5064656c623032ULL);
            r->v76(&b, &a);
        }
        p[0x112] = p[0x110];
        p[0x110] = 5;
    }
}
#pragma opt_loop_invariants reset
#pragma opt_strength_reduction reset
#pragma opt_propagation reset
extern "C" void* lbl_8053AEC0;
extern "C" void fn_803C1734(u8* p);
extern "C" void fn_803BF9C4(u8* p);
extern "C" void fn_804310BC(void* a);
extern "C" u32 fn_80309A9C(void* a, u32 b, int c);
extern "C" u32 fn_80309A9A(void* a, u32 b, int c);
extern "C" void fn_803CD2DC(u8* p) {
    f32 zero;
    f32 v;
    s32 i;

    if (fn_80309C4C(lbl_8053AD30, 0x1100, 1) != 0) {
        u8 flags = p[0x115];
        if (flags & (u8)(1 << *(s32*)(p + 0xa4))) {
            p[0x114] = 1;
            *(s32*)(p + 0x84) = 0x5e;
            FormatMessageAndMeasure(getStringPtr__10J2DTextBoxCFv(((J2DPane*)*(void**)(p + 8))->search(0x5466743031ULL)), *(s32*)(p + 0x84), 0, 0, 0);
            if (*(u32*)(p + 0x84) == 0x60 || *(u32*)(p + 0x84) == 0x64) {
                *(s32*)(p + 0xb0) = 0x5a;
            }
            FormatMessageAndMeasure(getStringPtr__10J2DTextBoxCFv(((J2DPane*)*(void**)(p + 4))->search(0x5464623031ULL)), 0x65, 0, 0, 0);
            fn_803BF9C4(p);
        } else {
            *(s32*)(p + 0xa0) = 0;
            fn_803C1734(p);
        }
        fn_80458880(lbl_8053AF80, 0xb, -1);
    } else if (fn_80309C4C(lbl_8053AD30, 0x200, 1) != 0) {
        if (p[0x116] != 0) {
            fn_804310BC(lbl_8053AEC0);
            p[0x1a3] = 0;
        }
        *(s32*)(p + 0x1a8) = 2;
        fn_80458880(lbl_8053AF80, 0xc, -1);
    } else if (fn_80309A9C(lbl_8053AD30, 4, 1) != 0) {
        fn_80458880(lbl_8053AF80, 0x26, -1);
        *(s32*)(p + 0xa4) = *(s32*)(p + 0xa4) + 1;
        if (*(s32*)(p + 0xa4) >= 3) {
            *(s32*)(p + 0xa4) = 0;
        }
        *(s16*)(p + 0xda) = 1;
        *(s16*)(*(u8**)(p + 0x50) + 0x26) = 0x1e;
    } else if (fn_80309A9C(lbl_8053AD30, 8, 1) != 0) {
        fn_80458880(lbl_8053AF80, 0x26, -1);
        *(s32*)(p + 0xa4) = *(s32*)(p + 0xa4) - 1;
        if (*(s32*)(p + 0xa4) < 0) {
            *(s32*)(p + 0xa4) = 2;
        }
        *(s16*)(p + 0xda) = 1;
        *(s16*)(*(u8**)(p + 0x50) + 0x26) = 0x1e;
    }
    if (p[0x110] == 5) {
        v = 0.0f;
        if (*(s16*)(p + 0xda) != 0) {
            if (*(s16*)(p + 0xda) < 5) {
                v = 5.0f * (f32)(*(s16*)(p + 0xda) * *(s16*)(p + 0xda)) / 25.0f;
                (*(s16*)(p + 0xda))++;
            } else if (*(s16*)(p + 0xda) < 10) {
                v = 5.0f * (f32)((10 - *(s16*)(p + 0xda)) * (10 - *(s16*)(p + 0xda))) / 25.0f;
                (*(s16*)(p + 0xda))++;
            } else {
                *(s16*)(p + 0xda) = 0;
            }
        }
        zero = 0.0f;
        for (i = 0; i < 3; i++) {
            if (zero != v && i == *(s32*)(p + 0xa4)) {
                PaneState_MoveFromCenter(*(void**)(p + 0x44 + i * 4), zero, v);
            } else {
                PaneState_MoveFromCenter(*(void**)(p + 0x44 + i * 4), 0.0f, 0.0f);
            }
        }
        f32* bounds = getBounds__7J2DPaneFv(*(void**)(((u8**)(p + 0x44))[*(s32*)(p + 0xa4)] + 4));
        PaneState_MoveFromCenter(*(void**)(p + 0x50), 0.0f, bounds[1] - *(f32*)(*(u8**)(p + 0x44) + 0xc));
        fn_8040245C(*(void**)(p + 0x50), 0x3c, 0, *(u8*)(*(u8**)(p + 0x50) + 0x28), 1);
        fn_804023D0(*(void**)(p + 0x50), ((J2DPane*)*(void**)(p + 8))->search(0x50666375723031ULL), *(u8*)(*(u8**)(p + 0x50) + 0x28));
        fn_804023D0(*(void**)(p + 0x50), ((J2DPane*)*(void**)(p + 8))->search(0x50666375723032ULL), *(u8*)(*(u8**)(p + 0x50) + 0x28));
        fn_804023D0(*(void**)(p + 0x50), ((J2DPane*)*(void**)(p + 8))->search(0x50666375723033ULL), *(u8*)(*(u8**)(p + 0x50) + 0x28));
        fn_804023D0(*(void**)(p + 0x50), ((J2DPane*)*(void**)(p + 8))->search(0x50666375723034ULL), *(u8*)(*(u8**)(p + 0x50) + 0x28));
    }
}

#pragma opt_lifetimes off
extern "C" void fn_803CD75C(u8* p) {
    u8* base = (u8*)lbl_804765D0;
    s32 i;
    const u32* kt;
    s16 c = *(s16*)(lbl_8050DB0C + 0x154);
    s16 b = *(s16*)(lbl_8050DB0C + 0x156);
    s32 a = *(s16*)(lbl_8050DB0C + 0x158);
    s16 d = *(s16*)(lbl_8050DB0C + 0x15a);
    s16 e = *(s16*)(lbl_8050DB0C + 0x15c);
    s16 f = *(s16*)(lbl_8050DB0C + 0x15e);
    s16 g = *(s16*)(lbl_8050DB0C + 0x160);
    s32 m = c + b;
    tu803C_max(&m, c + (b + a * 2));
    tu803C_max(&m, d + e);
    tu803C_max(&m, f + g);
    *(s16*)(p + 0xd8) += 1;
    if (*(s16*)(p + 0xd8) > c) {
        setFade(*(void**)(p + 0x50), b, 0, lbl_80543494, lbl_80543458);
    }
    for (i = 0; i < 3; i++) {
        if (*(s16*)(p + 0xd8) > c + i * a) {
            fn_80402940(*(void**)(p + 0x38 + (2 - i) * 4), b, lbl_805434A0, lbl_80543458, 0);
            fn_80402628(*(void**)(p + 0x38 + (2 - i) * 4), b, 0, ((u8*)*(void**)(p + 0x38 + (2 - i) * 4))[0x28]);
            kt = (const u32*)(base + 0x780);
            fn_804023D0(*(void**)(p + 0x38 + (2 - i) * 4), keyObj(*(void**)(p + 8), ((u64)kt[(2 - i) * 2] << 32) | kt[(2 - i) * 2 + 1]), p[0x125]);
            kt = (const u32*)(base + 0x768);
            fn_804023D0(*(void**)(p + 0x38 + (2 - i) * 4), keyObj(*(void**)(p + 8), ((u64)kt[(2 - i) * 2] << 32) | kt[(2 - i) * 2 + 1]), p[0x126]);
            kt = (const u32*)(base + 0x750);
            fn_804023D0(*(void**)(p + 0x38 + (2 - i) * 4), keyObj(*(void**)(p + 8), ((u64)kt[(2 - i) * 2] << 32) | kt[(2 - i) * 2 + 1]), p[0x127]);
            kt = (const u32*)(base + 0x6c8);
            fn_804023D0(*(void**)(p + 0x38 + (2 - i) * 4), keyObj(*(void**)(p + 8), ((u64)kt[(2 - i) * 2] << 32) | kt[(2 - i) * 2 + 1]), p[0x128]);
            kt = (const u32*)(base + 0x6b0);
            fn_804023D0(*(void**)(p + 0x38 + (2 - i) * 4), keyObj(*(void**)(p + 8), ((u64)kt[(2 - i) * 2] << 32) | kt[(2 - i) * 2 + 1]), p[0x129]);
            kt = (const u32*)(base + 0x698);
            fn_804023D0(*(void**)(p + 0x38 + (2 - i) * 4), keyObj(*(void**)(p + 8), ((u64)kt[(2 - i) * 2] << 32) | kt[(2 - i) * 2 + 1]), p[0x12a]);
            kt = (const u32*)(base + 0x680);
            fn_804023D0(*(void**)(p + 0x38 + (2 - i) * 4), keyObj(*(void**)(p + 8), ((u64)kt[(2 - i) * 2] << 32) | kt[(2 - i) * 2 + 1]), p[0x12b]);
            kt = (const u32*)(base + 0x668);
            fn_804023D0(*(void**)(p + 0x38 + (2 - i) * 4), keyObj(*(void**)(p + 8), ((u64)kt[(2 - i) * 2] << 32) | kt[(2 - i) * 2 + 1]), p[0x12c]);
            kt = (const u32*)(base + 0x650);
            fn_804023D0(*(void**)(p + 0x38 + (2 - i) * 4), keyObj(*(void**)(p + 8), ((u64)kt[(2 - i) * 2] << 32) | kt[(2 - i) * 2 + 1]), p[0x12d]);
            kt = (const u32*)(base + 0x638);
            fn_804023D0(*(void**)(p + 0x38 + (2 - i) * 4), keyObj(*(void**)(p + 8), ((u64)kt[(2 - i) * 2] << 32) | kt[(2 - i) * 2 + 1]), p[0x12e]);
            kt = (const u32*)(base + 0x620);
            fn_804023D0(*(void**)(p + 0x38 + (2 - i) * 4), keyObj(*(void**)(p + 8), ((u64)kt[(2 - i) * 2] << 32) | kt[(2 - i) * 2 + 1]), p[0x12f]);
            kt = (const u32*)(base + 0x608);
            fn_804023D0(*(void**)(p + 0x38 + (2 - i) * 4), keyObj(*(void**)(p + 8), ((u64)kt[(2 - i) * 2] << 32) | kt[(2 - i) * 2 + 1]), p[0x130]);
            kt = (const u32*)(base + 0x5f0);
            fn_804023D0(*(void**)(p + 0x38 + (2 - i) * 4), keyObj(*(void**)(p + 8), ((u64)kt[(2 - i) * 2] << 32) | kt[(2 - i) * 2 + 1]), p[0x131]);
            setFade(*(void**)(p + 0x44 + i * 4), b, 0, lbl_80543494, lbl_80543458);
            fn_80402628(*(void**)(p + 0x44 + i * 4), b, 0, ((u8*)*(void**)(p + 0x44 + i * 4))[0x28]);
            tu803C_setCell2(p, base, 0x44, i, 0x5d8, 0x118);
            tu803C_setCell2(p, base, 0x44, i, 0x5c0, 0x119);
            tu803C_setCell2(p, base, 0x44, i, 0x5a8, 0x11a);
            tu803C_setCell2(p, base, 0x44, i, 0x590, 0x11b);
            tu803C_setCell2(p, base, 0x44, i, 0x578, 0x11c);
            tu803C_setCell2(p, base, 0x44, i, 0x560, 0x11d);
            tu803C_setCell2(p, base, 0x44, i, 0x548, 0x11e);
            tu803C_setCell2(p, base, 0x44, i, 0x530, 0x11f);
            tu803C_setCell2(p, base, 0x44, i, 0x518, 0x120);
            tu803C_setCell2(p, base, 0x44, i, 0x500, 0x121);
            tu803C_setCell2(p, base, 0x44, i, 0x4e8, 0x122);
            tu803C_setCell2(p, base, 0x44, i, 0x4d0, 0x123);
            tu803C_setCell2(p, base, 0x44, i, 0x4b8, 0x124);
        }
    }
    if (*(s16*)(p + 0xd8) > d) {
        fn_80402940(*(void**)(p + 0x54), e, lbl_8054345C, lbl_80543458, 0);
        fn_80402628(*(void**)(p + 0x54), e, 0, ((u8*)*(void**)(p + 0x54))[0x28]);
    }
    if (*(s16*)(p + 0xd8) == f + 1) {
        p[0x1a4] = 1;
    }
    if (*(s16*)(p + 0xd8) > m) {
        p[0x112] = p[0x110];
        p[0x110] = 5;
    }
}
#pragma opt_lifetimes reset
extern "C" void fn_803B950C(void* a, void* b);
extern "C" void fn_80403680(void* p);
extern "C" void fn_803CDEE8(u8* p) {
    u32 r;
    int i;
    r = fn_80309C4C(lbl_8053AD30, 1, 1);
    if (r != 0) {
        if (p[0x114] != 0) {
            p[0x114] = p[0x114] - 1;
            fn_80458880(lbl_8053AF80, 0x26, -1);
        }
    } else {
        r = fn_80309C4C(lbl_8053AD30, 2, 1);
        if (r != 0) {
            if (p[0x114] < 1) {
                p[0x114] = p[0x114] + 1;
                fn_80458880(lbl_8053AF80, 0x26, -1);
            }
        } else {
            r = fn_80309C4C(lbl_8053AD30, 0x100, 1);
            if (r != 0) {
                if (p[0x114] == 0) {
                    *(s32*)(p + 0x80) = 0;
                    lbl_8053AAF8[0xff] = 0;
                    for (i = 0; i < 3; i++) {
                        fn_803B950C((u8*)lbl_8050EC80 + i * 0xc8 + 0x20, (u8*)lbl_8050EC80 + i * 0x9c4 + 0x280);
                    }
                    fn_80403680(&lbl_80529DEC);
                    fn_803C24BC((char*)p);
                    fn_80458880(lbl_8053AF80, 0xb, -1);
                } else {
                    *(s32*)(p + 0x80) = 0;
                    p[0x112] = p[0x110];
                    p[0x110] = 1;
                    fn_80458880(lbl_8053AF80, 0xc, -1);
                }
            }
        }
    }
}

extern "C" void fn_803CE05C(char* p) {
    if (fn_80309C4C(lbl_8053AD30, 0x1300, 1) != 0) {
        if (*(u32*)(p + 0x7c) == 0x51) {
            *(s32*)(p + 0x80) = 0x83;
        } else if (*(u32*)(p + 0x7c) == 0x83) {
            *(s32*)(p + 0x80) = 0x84;
            p[0x112] = p[0x110];
            p[0x110] = 0xf;
        } else {
            if (lbl_8053AAF8[0x7f] != 0) {
                *(s32*)(p + 0x80) = 0x5c;
            } else {
                *(s32*)(p + 0x80) = 0x256;
            }
            p[0x112] = p[0x110];
            p[0x110] = 3;
        }
        fn_80458880(lbl_8053AF80, 0xb, -1);
    }
}

#pragma opt_propagation off
#pragma opt_strength_reduction off
extern "C" void fn_803CE11C(u8* p) {
    u32 state;
    f32* bounds;
    char* obj;
    f32 dx;
    f32 left;
    f32 x;
    f32 limit;
    s16 duration;

    state = fn_803B9940(lbl_8051C1A0, 0);
    bounds = getBounds__7J2DPaneFv(*(void**)(*(char**)(p + 0x20) + 4));
    obj=*(char**)(p+0x20);
    left=*bounds;
    x=*(f32*)(obj+8);
    dx=left-x;
    limit=lbl_80543498;
    if (dx < limit) {
        duration=*(s16*)(lbl_8050DB0C+0x1d2);
        setFade(obj, duration, 0, lbl_80543458, limit);
        fn_80402628(*(void**)(p + 0x20), *(s16*)(lbl_8050DB0C + 0x1d2), *(u8*)(*(char**)(p + 0x20) + 0x28), 0);
        bindMenuKeys(p);
        p[0x117] = 0;
    } else {
        switch (state) {
        case 0:
            *(s32*)(p + 0x80) = 0x4c;
            p[0x112] = p[0x110];
            p[0x1a4] = 1;
            fn_803C24BC((char*)p);
            p[0x110] = 2;
            *(u32*)((u8*)lbl_8050EC80 + 0xc) = 0;
            *(u32*)((u8*)lbl_8050EC80 + 0x8) = 0;
            break;
        case 1:
            *(s32*)(p + 0x80) = 0x4d;
            p[0x112] = p[0x110];
            p[0x1a4] = 1;
            p[0x110] = 2;
            break;
        case 2:
            *(s32*)(p + 0x80) = 0x4e;
            p[0x112] = p[0x110];
            p[0x1a4] = 1;
            p[0x110] = 2;
            break;
        case 3:
            *(s32*)(p + 0x80) = 0x4f;
            p[0x112] = p[0x110];
            p[0x1a4] = 1;
            p[0x110] = 2;
            break;
        case 4:
            *(s32*)(p + 0x80) = 0x50;
            p[0x112] = p[0x110];
            p[0x110] = 0xb;
            break;
        case 5:
            *(s32*)(p + 0x80) = 0x51;
            p[0x112] = p[0x110];
            p[0x1a4] = 1;
            p[0x110] = 2;
            break;
        case 6:
            fn_803B9B8C(lbl_8051C1A0);
            *(s32*)(p + 0x80) = 0;
            p[0x112] = p[0x110];
            p[0x110] = 0x11;
            break;
        case 7:
            *(s32*)(p + 0x80) = 0x57;
            p[0x112] = p[0x110];
            p[0x110] = 7;
            break;
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        default:
            *(s32*)(p + 0x80) = 0;
            break;
        }
    }
}
#pragma opt_strength_reduction reset
#pragma opt_propagation reset
extern "C" void FormatMessageAndMeasure(char* a, s32 b, int c, int d, int e);
extern "C" char* getStringPtr__10J2DTextBoxCFv(void* this_);
extern "C" f32* getBounds__7J2DPaneFv(void* this_);
extern "C" f32 lbl_80543498;
extern "C" void fn_803CE370(char* p) {
    u32 r;
    if (*(s32*)(p + 0xb0) > 0) {
        *(s32*)(p + 0xb0) = *(s32*)(p + 0xb0) - 1;
    }
    if (fn_80309C4C(lbl_8053AD30, 0x1300, 1) != 0 || *(s32*)(p + 0xb0) == 0) {
        *(s32*)(p + 0xb0) = -1;
        *(s32*)(p + 0x80) = 0;
        r = 0x117;
        if (lbl_8053AAF8[0x7f] != 0) {
            r = 0x116;
        }
        *(s32*)(p + 0x84) = r;
        void* tb = ((KeyLookupVt*)*(void**)(p + 8))->v15(0x5466743031ULL);
        FormatMessageAndMeasure(getStringPtr__10J2DTextBoxCFv(tb), *(s32*)(p + 0x84), 0, 0, 0);
        if (*(u32*)(p + 0x84) == 0x60 || *(u32*)(p + 0x84) == 0x64) {
            *(s32*)(p + 0xb0) = 0x5a;
        }
        f32* bounds = getBounds__7J2DPaneFv(*(void**)(*(char**)(p + 0x20) + 4));
        f32 c = lbl_80543498;
        f32 d = *bounds - *(f32*)(*(char**)(p + 0x20) + 8);
        if (d < c) {
            *(s16*)(*(char**)(p + 0x20) + 0x20) = 0;
            *(s16*)(*(char**)(p + 0x20) + 0x26) = 0;
            p[0x117] = 1;
        }
        p[0x112] = p[0x110];
        p[0x110] = 1;
        fn_80458880(lbl_8053AF80, 0xb, -1);
    }
}

extern u32 lbl_8053ADB0;
extern "C" s32 fn_803CE4B0(void) {
    if (lbl_8053ADB0 != 0) {
        return *(s32*)(lbl_8053ADB0 + 0x1a8);
    }
    return 3;
}

extern "C" int snprintf(char* s, unsigned long n, const char* fmt, ...);
extern "C" u8 fn_803BADAC(void* a);
#pragma opt_lifetimes off
extern "C" void fn_803CE4CC(char* p) {
    const u8* base;
    s32 i;
    OSCalendarTime cal;

    base = lbl_804765D0;
    for (i = 0; i < 3; i++) {
        u8* rec = (u8*)lbl_8050EC80 + i * 0xc8;
        p[0x115] &= ~(u8)(1 << i);
        if ((s32)lbl_8053AAF8[0xff] != 0) {
            if (fn_803BADAC(rec + 0x20)) {
                s64 t = *(s64*)(rec + 0x20);
                if (isTimeSet(t)) {
                    OSTicksToCalendarTime(t, &cal);
                    snprintf(getStringPtr__10J2DTextBoxCFv(((J2DPane*)*(void**)(p + 8))->search(((const u64*)(base + 0x30))[i])), 0x1e, (const char*)(base + 0x868), cal.mon + 1, cal.mday, cal.year, cal.hour, cal.min, cal.sec);
                    ((J2DPane*)*(void**)(p + 8))->search(((const u64*)(base + 0x0))[i])->show();
                    ((J2DPane*)*(void**)(p + 8))->search(((const u64*)(base + 0x18))[i])->hide();
                    ((J2DPane*)*(void**)(p + 8))->search(((const u64*)(base + 0x30))[i])->show();
                    s32 icon;
                    icon = getFileIcon(0);
                    FormatMessageAndMeasure(getStringPtr__10J2DTextBoxCFv(((J2DPane*)*(void**)(p + 8))->search(0x5466316c76ULL)), icon, 0, 0, 0);
                    icon = getFileIcon(1);
                    FormatMessageAndMeasure(getStringPtr__10J2DTextBoxCFv(((J2DPane*)*(void**)(p + 8))->search(0x5466326c76ULL)), icon, 0, 0, 0);
                    icon = getFileIcon(2);
                    FormatMessageAndMeasure(getStringPtr__10J2DTextBoxCFv(((J2DPane*)*(void**)(p + 8))->search(0x5466336c76ULL)), icon, 0, 0, 0);
                } else {
                    FormatMessageAndMeasure(getStringPtr__10J2DTextBoxCFv(((J2DPane*)*(void**)(p + 8))->search(((const u64*)(base + 0x18))[i])), 0x6a, 0, 0, 0);
                    ((J2DPane*)*(void**)(p + 8))->search(((const u64*)(base + 0x0))[i])->hide();
                    ((J2DPane*)*(void**)(p + 8))->search(((const u64*)(base + 0x18))[i])->show();
                    ((J2DPane*)*(void**)(p + 8))->search(((const u64*)(base + 0x30))[i])->hide();
                }
                fn_803BDD44((u8*)p, i);
            } else {
                FormatMessageAndMeasure(getStringPtr__10J2DTextBoxCFv(((J2DPane*)*(void**)(p + 8))->search(((const u64*)(base + 0x18))[i])), 0x11d, 0, 0, 0);
                ((J2DPane*)*(void**)(p + 8))->search(((const u64*)(base + 0x0))[i])->hide();
                ((J2DPane*)*(void**)(p + 8))->search(((const u64*)(base + 0x18))[i])->show();
                ((J2DPane*)*(void**)(p + 8))->search(((const u64*)(base + 0x30))[i])->hide();
                p[0x115] |= (u8)(1 << i);
                fn_803BD5E0((u8*)p, i);
            }
        } else {
            FormatMessageAndMeasure(getStringPtr__10J2DTextBoxCFv(((J2DPane*)*(void**)(p + 8))->search(((const u64*)(base + 0x18))[i])), 0x6a, 0, 0, 0);
            ((J2DPane*)*(void**)(p + 8))->search(((const u64*)(base + 0x0))[i])->hide();
            ((J2DPane*)*(void**)(p + 8))->search(((const u64*)(base + 0x18))[i])->show();
            ((J2DPane*)*(void**)(p + 8))->search(((const u64*)(base + 0x30))[i])->hide();
            fn_803BDD44((u8*)p, i);
        }
    }
}
#pragma opt_lifetimes reset
extern "C" void* lbl_8053ACA8;
extern "C" void* lbl_8053AED8;
extern "C" void fn_80431174(void* a, u8 b);
extern "C" u8 fn_802B1DCC(void* a);
extern "C" void fn_80440BF4(void* a, s32 b);
extern "C" void fn_80431A9C(void* a, u64 b);
extern "C" s32 fn_804317AC(void* a);
extern "C" s32 fn_80431740(void* a);
extern "C" f32 lbl_80543460;
extern "C" f32 lbl_8054345C;
#pragma opt_propagation off
extern "C" void fn_803CE9EC(u8* p) {
    u8* base;
    s32 st;
    u32 v;
    s16 pos;
    s16 lim;
    f32 t;

    *(s32*)(p + 0x1a8) = 3;
    if (p[0x116] == 1) {
        fn_80431174(lbl_8053AEC0, p[0x114]);
    }
    base = (u8*)lbl_8051C1A0;
    {
        if ((base[0x1ff5] == 0 || base[0x1ff5] == 1) && fn_802B1DCC(lbl_8053ACA8) == 0) {
            if (p[0x113] == 0 && p[0x117] == 0) {
                p[0x112] = p[0x110];
                p[0x110] = 1;
            }
        }
    }
    if (p[0x116] < 2) {
        (((Tu803CE9ECObj*)lbl_8053ADB0)->*(lbl_804AFD70[p[0x110]]))();
    }
    {
        if (p[0x110] != p[0x111]) {
            p[0x111] = p[0x110];
            switch (p[0x110]) {
            case 0:
            case 2:
            case 5:
            case 10:
            case 14:
            case 19:
                p[0x1a5] = 0;
                break;
            case 3: case 7: case 11: case 12: case 15:
                p[0x1a5] = 1;
                break;
            case 37: default:
                break;
            }
        }
        if (p[0x1a5] != p[0x1a6]) {
            p[0x1a4] = 2;
        } else if (p[0x1a4] == 2) {
            p[0x1a4] = 1;
        }
        switch (p[0x1a4]) {
        case 1:
            lim = *(s16*)(lbl_8050DB0C + 0x160);
            ++*(s16*)(p + 0xde);
            if (*(s16*)(p + 0xde) < lim) {
                t = (f32)(*(s16*)(p + 0xde) * *(s16*)(p + 0xde)) / (f32)(lim * lim);
                PaneState_MoveFromCenter(*(void**)(p + 0x58), lbl_80543458, lbl_80543460 * t + lbl_8054345C);
                u8* obj = *(u8**)(p + 0x58);
                (*(J2DTextBoxVt**)(obj + 4))->v9((s32)(t * (f32)obj[0x28]));
            } else {
                *(s16*)(p + 0xde) = lim;
                PaneState_MoveFromCenter(*(void**)(p + 0x58), 0.0f, 0.0f);
                u8* obj = *(u8**)(p + 0x58);
                (*(J2DTextBoxVt**)(obj + 4))->v9(obj[0x28]);
                p[0x1a4] = 0;
            }
            break;
        case 2:
            lim = *(s16*)(lbl_8050DB0C + 0x160);
            --*(s16*)(p + 0xde);
            if ((s16)*(s16*)(p + 0xde) > 0) {
                t = (f32)(*(s16*)(p + 0xde) * *(s16*)(p + 0xde)) / (f32)(lim * lim);
                PaneState_MoveFromCenter(*(void**)(p + 0x58), lbl_80543458, lbl_80543460 * t + lbl_8054345C);
                u8* obj = *(u8**)(p + 0x58);
                (*(J2DTextBoxVt**)(obj + 4))->v9((s32)(t * (f32)obj[0x28]));
            } else {
                *(s16*)(p + 0xde) = 0;
                PaneState_MoveFromCenter(*(void**)(p + 0x58), 0.0f, -200.0f);
                (*(J2DTextBoxVt**)(*(u8**)(p + 0x58) + 4))->v9(0);
                p[0x1a6] = p[0x1a5];
                if (p[0x1a5] == 0) fn_80440BF4(lbl_8053AED8, 1);
                else fn_80440BF4(lbl_8053AED8, 0);
                p[0x1a4] = 1;
            }
            break;
        }
    }
    u32 previous = *(u32*)(p + 0x7c);
    u32 next = *(u32*)(p + 0x80);
    if (previous != next) {
        if (p[0x116] == 0) {
            *(u32*)(p + 0x7c) = next;
            v = *(s32*)(p + 0x7c);
            if (v != 0) {
                if (v == 0x50 || v == 0x53 || v == 0x57 || v == 0x5c || v == 0x84 || v == 0x256) {
                    ((void (*)(void*, u32, s32, void*))fn_80431A9C)(lbl_8053AEC0, v, 0, p + 0x114);
                    p[0x1a3] = 0;
                } else {
                    ((void (*)(void*, u32, s32, void*))fn_80431A9C)(lbl_8053AEC0, v, 0, 0);
                    p[0x1a3] = 0;
                }
                p[0x116] = 2;
            }
        } else if (p[0x116] == 1) {
            p[0x116] = 3;
        }
    }
    if (p[0x116] == 2) {
        if (p[0x1a3] > 0x48) {
            p[0x1a3] = 0x50;
        } else {
            p[0x1a3] += 8;
        }
        if (fn_804317AC(lbl_8053AEC0) != 0) {
            p[0x1a3] = 0x50;
            p[0x116] = 1;
        }
    } else if (p[0x116] == 3) {
        if (p[0x1a3] < 8) {
            p[0x1a3] = 0;
        } else {
            p[0x1a3] -= 8;
        }
        if (fn_80431740(lbl_8053AEC0) != 0) {
            p[0x1a3] = 0;
            p[0x116] = 0;
        }
    }
    base[0x1ff5] = 2;
}
#pragma opt_propagation reset
extern "C" const u64 lbl_804769D0[];
extern "C" void* lbl_8053AB10;
extern "C" f32 lbl_805434B0;
extern "C" f32 lbl_805434B4;
extern "C" f32 lbl_805434B8;
extern "C" void fn_8013B490(void* a);
extern "C" void fn_804316EC(void* a);
extern "C" void fn_80440EE8(void* a);

extern "C" void draw__9J2DScreenFffPC14J2DGrafContext(void* a, f32 x, f32 y, void* ctx);
// Position the controller cursor on the first open slot and draw the menu and overlays.
extern "C" void fn_803CEED4(u8* menu) {
    f32 cursorY;
    f32 cursorXOffset;

    for (int i = 0; i < 8; ++i) {
        if (((s32*)(menu + 0xb8))[i] == 0) {
            *(s32*)(menu + 0xb4) = i;
            break;
        }
    }

    if (*(s32*)(menu + 0xb4) < 7) {
        cursorY = getBounds__7J2DPaneFv(((J2DPane*)*(void**)(menu + 4))->search(lbl_804769D0[4]))[0];
        cursorXOffset = getBounds__7J2DPaneFv(((J2DPane*)*(void**)(menu + 4))->search(lbl_804769D0[*(s32*)(menu + 0xb4)]))[0] - cursorY;
        cursorY = getBounds__7J2DPaneFv(((J2DPane*)*(void**)(menu + 4))->search(lbl_804769D0[4]))[1];
        cursorY = getBounds__7J2DPaneFv(((J2DPane*)*(void**)(menu + 4))->search(lbl_804769D0[*(s32*)(menu + 0xb4)]))[1] - cursorY;

        {
            J2DPane* cursorPane = ((J2DPane*)*(void**)(menu + 8))->search(0x0050616468753031ULL);
            cursorPane->move(*(f32*)(menu + 0x88) + cursorXOffset, *(f32*)(menu + 0x94) + cursorY);
        }
        {
            J2DPane* cursorPane = ((J2DPane*)*(void**)(menu + 4))->search(0x0050616468753032ULL);
            cursorPane->move(*(f32*)(menu + 0x8c) + cursorXOffset, *(f32*)(menu + 0x98) + cursorY);
        }
        {
            J2DPane* cursorPane = ((J2DPane*)*(void**)(menu + 4))->search(0x0050616468753033ULL);
            cursorPane->move(*(f32*)(menu + 0x90) + cursorXOffset, *(f32*)(menu + 0x9c) + cursorY);
        }
    }

    fn_8013B490(lbl_8053AB10);
    draw__9J2DScreenFffPC14J2DGrafContext(*(void**)(menu + 4), lbl_80543458, lbl_80543458, *(void**)((u8*)lbl_8053AB10 + 0x10));

    {
        u8* controllerViewPane = *(u8**)(*(u8**)(menu + 0x14) + 4);
        if (controllerViewPane[0xb0] != 0 && (*(u32*)(lbl_8050EC80 + *(u32*)(menu + 0xa8) * 0xc8 + 0x28) & 1)) {
            if (fn_803B8CAC(*(u32*)(menu + 0xa8), 0) && fn_803B8CAC(*(u32*)(menu + 0xa8), 1) && fn_803B8CAC(*(u32*)(menu + 0xa8), 2) && fn_803B8CAC(*(u32*)(menu + 0xa8), 3) && fn_803B8CAC(*(u32*)(menu + 0xa8), 4) && fn_803B8CAC(*(u32*)(menu + 0xa8), 5) && fn_803B8CAC(*(u32*)(menu + 0xa8), 6)) {
                if (((u8*)((J2DPane*)*(void**)(menu + 8))->search(0x0050616468753031ULL))[0xb0] != 0) {
                    ((J2DPane*)*(void**)(menu + 8))->search(0x0050616468753031ULL)->hide();
                    ((J2DPane*)*(void**)(menu + 4))->search(0x0050616468753032ULL)->hide();
                    ((J2DPane*)*(void**)(menu + 4))->search(0x0050616468753033ULL)->hide();
                }
            } else if (((u8*)((J2DPane*)*(void**)(menu + 8))->search(0x0050616468753031ULL))[0xb0] == 0) {
                ((J2DPane*)*(void**)(menu + 8))->search(0x0050616468753031ULL)->show();
                ((J2DPane*)*(void**)(menu + 4))->search(0x0050616468753032ULL)->show();
                ((J2DPane*)*(void**)(menu + 4))->search(0x0050616468753033ULL)->show();
            }
            fn_803BE3D8(menu);
        } else {
            if (((u8*)((J2DPane*)*(void**)(menu + 8))->search(0x0050616468753031ULL))[0xb0] == 0) {
                goto drawCursor;
            }
            ((J2DPane*)*(void**)(menu + 8))->search(0x0050616468753031ULL)->hide();
            ((J2DPane*)*(void**)(menu + 4))->search(0x0050616468753032ULL)->hide();
            ((J2DPane*)*(void**)(menu + 4))->search(0x0050616468753033ULL)->hide();
        }
drawCursor:
        draw__9J2DScreenFffPC14J2DGrafContext(*(void**)(menu + 8), lbl_80543458, lbl_80543458, *(void**)((u8*)lbl_8053AB10 + 0x10));
    }

    if (*(u8*)(menu + 0x116) != 0) {
        (*(J2DPicture**)(menu + 0x10))->setAlpha(menu[0x1a3]);
        (*(J2DPicture**)(menu + 0x10))->draw(lbl_805434B0, lbl_805434B0, lbl_805434B4, lbl_805434B8, false, false, false);
        fn_804316EC(lbl_8053AEC0);
    }
    fn_80440EE8(lbl_8053AED8);
}

extern "C" void fn_804310CC(void* a);
extern "C" void fn_803CF504(u8* p) {
    *(s32*)(p + 0x1a8) = 3;
    const u8* tbl = lbl_804765D0;
    fn_804310CC(lbl_8053AEC0);
    *(s32*)(p + 0x80) = 0;
    *(s32*)(p + 0x7c) = 0;
    *(u32*)(p + 0x84) = 0x117;
    *(u32*)(p + 0xa4) = (u8)lbl_80529DEC[0x23b];
    *(s32*)(p + 0xa0) = 0;
    *(s32*)(p + 0xa8) = 0;
    p[0x113] = 0;
    *(s32*)(p + 0xac) = 0;
    p[0x111] = 1;
    p[0x112] = 1;
    p[0x110] = 1;
    p[0x114] = 0;
    p[0x115] = 0;
    *(s32*)(p + 0xb0) = -1;
    *(s16*)(p + 0xdc) = 0;
    p[0x116] = 0;
    *(s32*)(p + 0xb4) = 0;
    p[0x117] = 0;
    u32 msg = *(u32*)(p + 0x84);
    if (msg == 0x117 && lbl_8053AAF8[0x7f] != 0) {
        *(u32*)(p + 0x84) = msg = 0x116;
    }
    const u32 key = 0x66743031;
    FormatMessageAndMeasure(getStringPtr__10J2DTextBoxCFv(((J2DPane*)*(void**)(p + 8))->search((0x54ULL << 32) | key)), *(u32*)(p + 0x84), 0, 0, 0);
    if (*(u32*)(p + 0x84) == 0x60 || *(u32*)(p + 0x84) == 0x64) {
        *(s32*)(p + 0xb0) = 0x5a;
    }
    {
        u8* q;
        s32 i;
        i = 0;
        q = p;
        for (; i < 8; i++) {
            *(u32*)(q + 0xb8) = fn_803B8CAC(0, i);
            q += 4;
        }
    }
    ((J2DPane*)*(void**)(*(u8**)(p + 0x14) + 4))->hide();
    ((J2DPane*)*(void**)(*(u8**)(p + 0x18) + 4))->hide();
    ((J2DPane*)*(void**)(*(u8**)(p + 0x1c) + 4))->hide();
    ((J2DPane*)*(void**)(*(u8**)(p + 0x20) + 4))->hide();
    ((J2DPane*)*(void**)(*(u8**)(p + 0x34) + 4))->hide();
    ((J2DPane*)*(void**)(*(u8**)(p + 0x24) + 4))->hide();
    ((J2DPane*)*(void**)(*(u8**)(p + 0x28) + 4))->hide();
    ((J2DPane*)*(void**)(*(u8**)(p + 0x2c) + 4))->hide();
    ((J2DPane*)*(void**)(*(u8**)(p + 0x30) + 4))->hide();
    ((J2DPane*)*(void**)(*(u8**)(p + 0x50) + 4))->show();
    {
        u8* q = p;
        const u64* k15 = &((const u64*)tbl)[0];
        const u64* k16 = &((const u64*)tbl)[3];
        const u64* k17 = &((const u64*)tbl)[6];
        s32 i;
        for (i = 0; i < 3; i++) {
            ((J2DPane*)*(void**)(*(u8**)(q + 0x38) + 4))->show();
            ((J2DPane*)*(void**)(*(u8**)(q + 0x44) + 4))->show();
            ((J2DPane*)*(void**)(p + 8))->search(*k15)->hide();
            ((J2DPane*)*(void**)(p + 8))->search(*k16)->hide();
            ((J2DPane*)*(void**)(p + 8))->search(*k17)->hide();
            q += 4;
            k15++;
            k16++;
            k17++;
        }
    }
    PaneState_MoveFromCenter(*(void**)(p + 0x50), -300.0f, 0.0f);
    *(s16*)(*(u8**)(p + 0x50) + 0x20) = 0;
    ((J2DPane*)*(void**)(*(u8**)(p + 0x50) + 4))->setAlpha(0);
    fn_804023D0(*(void**)(p + 0x50), ((J2DPane*)*(void**)(p + 8))->search(0x50666375723031ULL), *(u8*)(*(u8**)(p + 0x50) + 0x28));
    fn_804023D0(*(void**)(p + 0x50), ((J2DPane*)*(void**)(p + 8))->search(0x50666375723032ULL), *(u8*)(*(u8**)(p + 0x50) + 0x28));
    fn_804023D0(*(void**)(p + 0x50), ((J2DPane*)*(void**)(p + 8))->search(0x50666375723033ULL), *(u8*)(*(u8**)(p + 0x50) + 0x28));
    fn_804023D0(*(void**)(p + 0x50), ((J2DPane*)*(void**)(p + 8))->search(0x50666375723034ULL), *(u8*)(*(u8**)(p + 0x50) + 0x28));
    {
        u8* q;
        const u64* k780 = (const u64*)(tbl + 0x780);
        const u64* k768 = (const u64*)(tbl + 0x768);
        const u64* k750 = (const u64*)(tbl + 0x750);
        const u64* k6c8 = (const u64*)(tbl + 0x6c8);
        const u64* k6b0 = (const u64*)(tbl + 0x6b0);
        const u64* k698 = (const u64*)(tbl + 0x698);
        const u64* k680 = (const u64*)(tbl + 0x680);
        const u64* k668 = (const u64*)(tbl + 0x668);
        const u64* k650 = (const u64*)(tbl + 0x650);
        const u64* k638 = (const u64*)(tbl + 0x638);
        const u64* k620 = (const u64*)(tbl + 0x620);
        const u64* k608 = (const u64*)(tbl + 0x608);
        const u64* k5f0 = (const u64*)(tbl + 0x5f0);
        const u64* k5d8 = (const u64*)(tbl + 0x5d8);
        const u64* k5c0 = (const u64*)(tbl + 0x5c0);
        const u64* k5a8 = (const u64*)(tbl + 0x5a8);
        const u64* k590 = (const u64*)(tbl + 0x590);
        const u64* k578 = (const u64*)(tbl + 0x578);
        const u64* k560 = (const u64*)(tbl + 0x560);
        const u64* k548 = (const u64*)(tbl + 0x548);
        const u64* k530 = (const u64*)(tbl + 0x530);
        const u64* k518 = (const u64*)(tbl + 0x518);
        const u64* k500 = (const u64*)(tbl + 0x500);
        const u64* k4e8 = (const u64*)(tbl + 0x4e8);
        const u64* k4d0 = (const u64*)(tbl + 0x4d0);
        const u64* k4b8 = (const u64*)(tbl + 0x4b8);
        s32 j;
        *(s16*)(*(u8**)(p + 0x50) + 0x26) = 0;
        q = p;
        for (j = 0; j < 3; j++) {
            PaneState_MoveFromCenter(*(void**)(q + 0x38), 0.0f, 300.0f);
            *(s16*)(*(u8**)(q + 0x38) + 0x22) = 0;
            ((J2DPane*)*(void**)(*(u8**)(q + 0x38) + 4))->setAlpha(0);
            fn_804023D0(*(void**)(q + 0x38), ((J2DPane*)*(void**)(p + 8))->search(*k780), p[0x125]);
            fn_804023D0(*(void**)(q + 0x38), ((J2DPane*)*(void**)(p + 8))->search(*k768), p[0x126]);
            fn_804023D0(*(void**)(q + 0x38), ((J2DPane*)*(void**)(p + 8))->search(*k750), p[0x127]);
            fn_804023D0(*(void**)(q + 0x38), ((J2DPane*)*(void**)(p + 8))->search(*k6c8), p[0x128]);
            fn_804023D0(*(void**)(q + 0x38), ((J2DPane*)*(void**)(p + 8))->search(*k6b0), p[0x129]);
            fn_804023D0(*(void**)(q + 0x38), ((J2DPane*)*(void**)(p + 8))->search(*k698), p[0x12a]);
            fn_804023D0(*(void**)(q + 0x38), ((J2DPane*)*(void**)(p + 8))->search(*k680), p[0x12b]);
            fn_804023D0(*(void**)(q + 0x38), ((J2DPane*)*(void**)(p + 8))->search(*k668), p[0x12c]);
            fn_804023D0(*(void**)(q + 0x38), ((J2DPane*)*(void**)(p + 8))->search(*k650), p[0x12d]);
            fn_804023D0(*(void**)(q + 0x38), ((J2DPane*)*(void**)(p + 8))->search(*k638), p[0x12e]);
            fn_804023D0(*(void**)(q + 0x38), ((J2DPane*)*(void**)(p + 8))->search(*k620), p[0x12f]);
            fn_804023D0(*(void**)(q + 0x38), ((J2DPane*)*(void**)(p + 8))->search(*k608), p[0x130]);
            fn_804023D0(*(void**)(q + 0x38), ((J2DPane*)*(void**)(p + 8))->search(*k5f0), p[0x131]);
            *(s16*)(*(u8**)(q + 0x38) + 0x26) = 0;
            PaneState_MoveFromCenter(*(void**)(q + 0x44), -300.0f, 0.0f);
            *(s16*)(*(u8**)(q + 0x44) + 0x20) = 0;
            ((J2DPane*)*(void**)(*(u8**)(q + 0x44) + 4))->setAlpha(0);
            fn_804023D0(*(void**)(q + 0x44), ((J2DPane*)*(void**)(p + 8))->search(*k5d8), p[0x118]);
            fn_804023D0(*(void**)(q + 0x44), ((J2DPane*)*(void**)(p + 8))->search(*k5c0), p[0x119]);
            fn_804023D0(*(void**)(q + 0x44), ((J2DPane*)*(void**)(p + 8))->search(*k5a8), p[0x11a]);
            fn_804023D0(*(void**)(q + 0x44), ((J2DPane*)*(void**)(p + 8))->search(*k590), p[0x11b]);
            fn_804023D0(*(void**)(q + 0x44), ((J2DPane*)*(void**)(p + 8))->search(*k578), p[0x11c]);
            fn_804023D0(*(void**)(q + 0x44), ((J2DPane*)*(void**)(p + 8))->search(*k560), p[0x11d]);
            fn_804023D0(*(void**)(q + 0x44), ((J2DPane*)*(void**)(p + 8))->search(*k548), p[0x11e]);
            fn_804023D0(*(void**)(q + 0x44), ((J2DPane*)*(void**)(p + 8))->search(*k530), p[0x11f]);
            fn_804023D0(*(void**)(q + 0x44), ((J2DPane*)*(void**)(p + 8))->search(*k518), p[0x120]);
            fn_804023D0(*(void**)(q + 0x44), ((J2DPane*)*(void**)(p + 8))->search(*k500), p[0x121]);
            fn_804023D0(*(void**)(q + 0x44), ((J2DPane*)*(void**)(p + 8))->search(*k4e8), p[0x122]);
            fn_804023D0(*(void**)(q + 0x44), ((J2DPane*)*(void**)(p + 8))->search(*k4d0), p[0x123]);
            fn_804023D0(*(void**)(q + 0x44), ((J2DPane*)*(void**)(p + 8))->search(*k4b8), p[0x124]);
            *(s16*)(*(u8**)(q + 0x44) + 0x26) = 0;
            q += 4;
            k780++; k768++; k750++; k6c8++; k6b0++; k698++; k680++; k668++; k650++; k638++;
            k620++; k608++; k5f0++; k5d8++; k5c0++; k5a8++; k590++; k578++; k560++; k548++;
            k530++; k518++; k500++; k4e8++; k4d0++; k4b8++;
        }
    }
    PaneState_MoveFromCenter(*(void**)(p + 0x54), 0.0f, -200.0f);
    *(s16*)(*(u8**)(p + 0x54) + 0x22) = 0;
    ((J2DPane*)*(void**)(*(u8**)(p + 0x54) + 4))->setAlpha(0);
    *(s16*)(*(u8**)(p + 0x54) + 0x26) = 0;
    *(s16*)(p + 0xde) = 0;
    p[0x1a4] = 0;
    p[0x1a5] = 0;
    p[0x1a6] = 0;
    PaneState_MoveFromCenter(*(void**)(p + 0x58), 0.0f, -200.0f);
    ((J2DPane*)*(void**)(*(u8**)(p + 0x58) + 4))->setAlpha(0);
    *(s16*)(p + 0xd8) = 0;
    *(s16*)(p + 0xda) = 0;
}

extern "C" u8* fn_803CFFBC(u8* p, s16 flags) {
    void** q;
    void** r;

    if (p != 0) {
        *(void**)p = lbl_804AFF60;
        getTotalFreeSize__7JKRHeapFv(*(void**)(lbl_80529DEC + 8));
        releaseSlot(*(void**)(p + 4));
        releaseSlot(*(void**)(p + 8));
        releaseSlot(*(void**)(p + 0x10));
        *(void**)(p + 0x10) = 0;
        releaseSlot(*(void**)(p + 0x14));
        *(void**)(p + 0x14) = 0;
        releaseSlot(*(void**)(p + 0x18));
        *(void**)(p + 0x18) = 0;
        releaseSlot(*(void**)(p + 0x1c));
        *(void**)(p + 0x1c) = 0;
        releaseSlot(*(void**)(p + 0x20));
        *(void**)(p + 0x20) = 0;

        q = (void**)p;
        for (int i = 0; i < 4; i++) {
            releaseSlot(q[9]);
            q[9] = 0;
            q++;
        }

        releaseSlot(*(void**)(p + 0x34));
        *(void**)(p + 0x34) = 0;

        r = (void**)p;
        for (int i = 0; i < 3; i++) {
            releaseSlot(r[0xe]);
            r[0xe] = 0;
            releaseSlot(r[0x11]);
            r[0x11] = 0;
            r++;
        }

        releaseSlot(*(void**)(p + 0x50));
        *(void**)(p + 0x50) = 0;
        releaseSlot(*(void**)(p + 0x54));
        *(void**)(p + 0x54) = 0;

        {
            void* obj = *(void**)(lbl_80529DEC + 0x30);
            ((DtorBase*)obj)->v1();
        }
        lbl_8053ADB0 = 0;
        if (flags > 0) {
            __dl__FPv(p);
        }
    }
    return p;
}

extern "C" void __construct_array(void* p, void* ctor, void* dtor, u32 size, u32 n);
extern "C" void __ct__Q28JUtility6TColorFv(void* p);
extern "C" void fn_80403680(void* a);
extern "C" void fn_802FF798(void* a);
extern "C" u8 lbl_804AF86C[];
extern "C" u8* lbl_8053AD78;
static inline void setPaneFont(J2DPane* screen, u64 tag) {
    JUTFont* font = *(JUTFont**)(lbl_8053AD78 + 0x154);
    ((J2DTextBox*)screen->search(tag))->setFont(font);
}
static inline void* newMenuCell() {
    void** cell = (void**)operator new(0x2c);
    if (cell != 0) {
        *cell = lbl_804AF86C;
    }
    return cell;
}
extern "C" u8* lbl_8053AD78;
extern "C" void* GetSharedArchiveResource(u32 type, const char* name);
extern "C" void PaneState_Init(void* a, void* b);
extern "C" void fn_802F9714(void* a, void* res, s32 b, s32 c, s32 d, s32 e);
extern "C" void fn_802F93F4(void* a, void* res, s32 b, s32 c, s32 d, s32 e, s32 f);
extern "C" void fn_80440D78(void* a, void* b);
extern "C" void fn_80440CE4(void* a, void* b);
extern "C" void fn_80458FF0(void* mgr, u32 id, s32 a, s32 b);
extern "C" void fn_80458408(void* mgr, u32 id, s32 a);
extern "C" u8* fn_803D0264(u8* p) {
    const u8* base = lbl_804765D0;

    *(void**)p = lbl_804AFF60;
    *(s32*)(p + 0xe0) = -1;
    *(s32*)(p + 0xe4) = -1;
    __construct_array(p + 0xe8, __ct__Q28JUtility6TColorFv, 0, 4, 5);
    __construct_array(p + 0xfc, __ct__Q28JUtility6TColorFv, 0, 4, 5);
    getTotalFreeSize__7JKRHeapFv(*(void**)(lbl_80529DEC + 8));
    lbl_8053AAF8[0xff] = 0;
    for (int i = 0; i < 3; i++) {
        fn_803B950C(lbl_8050EC80 + i * 0xc8 + 0x20, lbl_8050EC80 + i * 0x9c4 + 0x280);
    }
    fn_80403680(lbl_80529DEC);
    if ((u8)lbl_80529DEC[0x242] == 0) {
        lbl_80529DEC[0x242] = 1;
        fn_802FF798(*(void**)((u8*)lbl_8053AB10 + 0x20));
        fn_802F9714(*(void**)((u8*)lbl_8053AB10 + 0x20), (*(MenuResourceLookup**)(lbl_8053AAF8 + 0xa4))->find('SCH ', (const char*)base + 0x888), 0, 0, 0, 0);
        fn_802F9714(*(void**)((u8*)lbl_8053AB10 + 0x20), (*(MenuResourceLookup**)(lbl_8053AAF8 + 0xa4))->find('SCH ', (const char*)base + 0x8a0), 0, 0, 0x7000, 0);
        fn_802F93F4(*(void**)((u8*)lbl_8053AB10 + 0x20), (*(MenuResourceLookup**)(lbl_8053AAF8 + 0xa4))->find('SCL ', (const char*)base + 0x8b8), 0, 0, 0, 0, 0);
        fn_802F9714(*(void**)((u8*)lbl_8053AB10 + 0x20), (*(MenuResourceLookup**)(lbl_8053AAF8 + 0xa4))->find('SCH ', (const char*)base + 0x8d0), 0, 2, 0x4000, 0);
        fn_802F93F4(*(void**)((u8*)lbl_8053AB10 + 0x20), (*(MenuResourceLookup**)(lbl_8053AAF8 + 0xa4))->find('SCL ', (const char*)base + 0x8b8), 0, 2, 0, 0, 0);
        fn_802F9714(*(void**)((u8*)lbl_8053AB10 + 0x20), (*(MenuResourceLookup**)(lbl_8053AAF8 + 0xa4))->find('SCH ', (const char*)base + 0x8e0), 0, 3, 0, 0);
        fn_802F93F4(*(void**)((u8*)lbl_8053AB10 + 0x20), (*(MenuResourceLookup**)(lbl_8053AAF8 + 0xa4))->find('SCL ', (const char*)base + 0x8b8), 0, 3, 0, 0, 0);
        *(*(u8**)((u8*)lbl_8053AB10 + 0x20) + 0x2364) = 1;
    }
    lbl_8053ADB0 = (u32)p;
    *(s32*)(p + 0x80) = 0;
    *(s32*)(p + 0x7c) = 0;
    *(s32*)(p + 0x84) = 0;
    *(s32*)(p + 0xa4) = (u8)lbl_80529DEC[0x23b];
    *(s32*)(p + 0xa0) = 0;
    *(s32*)(p + 0xa8) = 0;
    p[0x113] = 0;
    *(s32*)(p + 0xac) = 0;
    p[0x111] = 1;
    p[0x112] = 1;
    p[0x110] = 1;
    p[0x114] = 0;
    *(void**)(p + 0x5c) = lbl_8050EC80 + 0x20;
    *(void**)(p + 0x60) = lbl_8050EC80 + 0x280;
    p[0x115] = 0;
    *(s32*)(p + 0xb0) = -1;
    *(s16*)(p + 0xdc) = 0;
    p[0x116] = 0;
    *(s32*)(p + 0xb4) = 0;
    p[0x117] = 0;
    *(s16*)(p + 0xda) = 0;
    p[0x1a4] = 0;
    p[0x1a5] = 0;
    p[0x1a6] = 0;
    for (int i = 0; i < 8; i++) {
        *(s32*)(p + 0xb8 + i * 4) = fn_803B8CAC(0, i);
    }

    *(J2DScreen**)(p + 4) = new J2DScreen();
    (*(J2DScreen**)(p + 4))->setPriority((const char*)base + 0x8f0, 0x1100000, *(JKRArchive**)(lbl_80529DEC + 0x30));
    *(J2DScreen**)(p + 8) = new J2DScreen();
    (*(J2DScreen**)(p + 8))->setPriority((const char*)base + 0x900, 0x1100000, *(JKRArchive**)(lbl_80529DEC + 0x30));
    ((J2DPane*)*(void**)(p + 8))->search(0x5061636375723032ULL)->setAlpha(0x9c);
    ((J2DPane*)*(void**)(p + 8))->search(0x0050666375723035ULL)->setAlpha(0x9c);
    {
        const ResTIMG* timg = (const ResTIMG*)GetSharedArchiveResource('TIMG', (const char*)base + 0x918);
        *(J2DPicture**)(p + 0x10) = new J2DPicture(timg);
    }
    (*(J2DPicture**)(p + 0x10))->setBlackWhite(JUtility::TColor(0xff), JUtility::TColor(0));

    *(void**)(p + 0x14) = newMenuCell();
    PaneState_Init(*(void**)(p + 0x14), ((J2DPane*)*(void**)(p + 4))->search(0x004e646174613034ULL));
    *(void**)(p + 0x18) = newMenuCell();
    PaneState_Init(*(void**)(p + 0x18), ((J2DPane*)*(void**)(p + 8))->search(0x004e646174613031ULL));
    *(void**)(p + 0x1c) = newMenuCell();
    PaneState_Init(*(void**)(p + 0x1c), ((J2DPane*)*(void**)(p + 8))->search(0x4e64617461623031ULL));
    *(void**)(p + 0x20) = newMenuCell();
    PaneState_Init(*(void**)(p + 0x20), ((J2DPane*)*(void**)(p + 4))->search(0x004e646174613036ULL));
    {
        int i = 0;
        const u64* k = (const u64*)(base + 0x6e0);
        for (; i < 4; i++, k++) {
            *(void**)(p + 0x24 + i * 4) = newMenuCell();
            PaneState_Init(*(void**)(p + 0x24 + i * 4), ((J2DPane*)*(void**)(p + 8))->search(*k));
        }
    }
    *(void**)(p + 0x34) = newMenuCell();
    PaneState_Init(*(void**)(p + 0x34), ((J2DPane*)*(void**)(p + 8))->search(0x5061636375723032ULL));
    {
        int i = 0;
        const u64* k2;
        const u64* k;
        k = (const u64*)(base + 0x700);
        k2 = (const u64*)(base + 0x718);
        for (; i < 3; i++, k++, k2++) {
            *(void**)(p + 0x38 + i * 4) = newMenuCell();
            PaneState_Init(*(void**)(p + 0x38 + i * 4), ((J2DPane*)*(void**)(p + 8))->search(*k));
            *(void**)(p + 0x44 + i * 4) = newMenuCell();
            PaneState_Init(*(void**)(p + 0x44 + i * 4), ((J2DPane*)*(void**)(p + 8))->search(*k2));
        }
    }
    *(void**)(p + 0x50) = newMenuCell();
    PaneState_Init(*(void**)(p + 0x50), ((J2DPane*)*(void**)(p + 8))->search(0x0050666375723035ULL));
    *(void**)(p + 0x54) = newMenuCell();
    PaneState_Init(*(void**)(p + 0x54), ((J2DPane*)*(void**)(p + 8))->search(0x50667462626b3033ULL));

    *(void**)(p + 0x58) = *(void**)((u8*)lbl_8053AED8 + 8);
    fn_80440D78(lbl_8053AED8, GetSharedArchiveResource('TIMG', (const char*)base + 0x928));
    fn_80440CE4(lbl_8053AED8, GetSharedArchiveResource('TIMG', (const char*)base + 0x93c));

    if (lbl_8053AAF8[0x7f] != 0) {
        ((J2DPane*)*(void**)(p + 8))->search(0x000050626c693034ULL)->hide();
    } else {
        ((J2DPane*)*(void**)(p + 8))->search(0x000050626c693134ULL)->hide();
    }

    setPaneFont((J2DPane*)*(void**)(p + 4), 0x0000005464623031ULL);
    setPaneFont((J2DPane*)*(void**)(p + 4), 0x0000546261743031ULL);
    setPaneFont((J2DPane*)*(void**)(p + 8), 0x0000546164763031ULL);
    setPaneFont((J2DPane*)*(void**)(p + 8), 0x0000546261633031ULL);
    setPaneFont((J2DPane*)*(void**)(p + 8), 0x00005464656c3031ULL);
    setPaneFont((J2DPane*)*(void**)(p + 8), 0x000054636f703031ULL);
    setPaneFont((J2DPane*)*(void**)(p + 8), 0x0000547374723031ULL);
    setPaneFont((J2DPane*)*(void**)(p + 8), 0x0054663364617465ULL);
    setPaneFont((J2DPane*)*(void**)(p + 8), 0x0000005466336c76ULL);
    setPaneFont((J2DPane*)*(void**)(p + 8), 0x0000546633666972ULL);
    setPaneFont((J2DPane*)*(void**)(p + 8), 0x0054663264617465ULL);
    setPaneFont((J2DPane*)*(void**)(p + 8), 0x0000005466326c76ULL);
    setPaneFont((J2DPane*)*(void**)(p + 8), 0x0000546632666972ULL);
    setPaneFont((J2DPane*)*(void**)(p + 8), 0x0054663164617465ULL);
    setPaneFont((J2DPane*)*(void**)(p + 8), 0x0000005466316c76ULL);
    setPaneFont((J2DPane*)*(void**)(p + 8), 0x0000546631666972ULL);
    setPaneFont((J2DPane*)*(void**)(p + 8), 0x0000005466743031ULL);

    *(JUtility::TColor*)(p + 0xe4) = ((J2DPicture*)((J2DPane*)*(void**)(p + 8))->search(0x0050636f70623031ULL))->getBlack();
    *(JUtility::TColor*)(p + 0xe0) = ((J2DPicture*)((J2DPane*)*(void**)(p + 8))->search(0x0050636f70623031ULL))->getWhite();
    *(JUtility::TColor*)(p + 0xfc) = ((J2DPicture*)((J2DPane*)*(void**)(p + 8))->search(0x0000506631743031ULL))->getBlack();
    *(JUtility::TColor*)(p + 0xe8) = ((J2DPicture*)((J2DPane*)*(void**)(p + 8))->search(0x0000506631743031ULL))->getWhite();
    *(JUtility::TColor*)(p + 0x100) = ((J2DPicture*)((J2DPane*)*(void**)(p + 8))->search(0x0050663174623031ULL))->getBlack();
    *(JUtility::TColor*)(p + 0xec) = ((J2DPicture*)((J2DPane*)*(void**)(p + 8))->search(0x0050663174623031ULL))->getWhite();
    *(JUtility::TColor*)(p + 0x104) = ((J2DPicture*)((J2DPane*)*(void**)(p + 8))->search(0x5066317462623031ULL))->getBlack();
    *(JUtility::TColor*)(p + 0xf0) = ((J2DPicture*)((J2DPane*)*(void**)(p + 8))->search(0x5066317462623031ULL))->getWhite();
    *(JUtility::TColor*)(p + 0x108) = ((J2DPicture*)((J2DPane*)*(void**)(p + 8))->search(0x0000506631623031ULL))->getBlack();
    *(JUtility::TColor*)(p + 0xf4) = ((J2DPicture*)((J2DPane*)*(void**)(p + 8))->search(0x0000506631623031ULL))->getWhite();
    *(JUtility::TColor*)(p + 0x10c) = ((J2DPicture*)((J2DPane*)*(void**)(p + 8))->search(0x0050663162623031ULL))->getBlack();
    *(JUtility::TColor*)(p + 0xf8) = ((J2DPicture*)((J2DPane*)*(void**)(p + 8))->search(0x0050663162623031ULL))->getWhite();
    ((J2DPicture*)((J2DPane*)*(void**)(p + 8))->search(0x0000506631623031ULL))->getBlack();
    ((J2DPicture*)((J2DPane*)*(void**)(p + 8))->search(0x0000506631623031ULL))->getWhite();
    ((J2DPicture*)((J2DPane*)*(void**)(p + 8))->search(0x0000506631623035ULL))->getBlack();
    ((J2DPicture*)((J2DPane*)*(void**)(p + 8))->search(0x0000506631623035ULL))->getWhite();

    p[0x118] = *((u8*)((J2DPane*)*(void**)(p + 8))->search(0x0000506631743031ULL) + 0xb2);
    p[0x119] = *((u8*)((J2DPane*)*(void**)(p + 8))->search(0x0050663174623031ULL) + 0xb2);
    p[0x11a] = *((u8*)((J2DPane*)*(void**)(p + 8))->search(0x0050663174623032ULL) + 0xb2);
    p[0x11b] = *((u8*)((J2DPane*)*(void**)(p + 8))->search(0x0050663174623033ULL) + 0xb2);
    p[0x11c] = *((u8*)((J2DPane*)*(void**)(p + 8))->search(0x0050663174623034ULL) + 0xb2);
    p[0x11d] = *((u8*)((J2DPane*)*(void**)(p + 8))->search(0x0050663174623035ULL) + 0xb2);
    p[0x11e] = *((u8*)((J2DPane*)*(void**)(p + 8))->search(0x5066317462623031ULL) + 0xb2);
    p[0x11f] = *((u8*)((J2DPane*)*(void**)(p + 8))->search(0x5066317462623032ULL) + 0xb2);
    p[0x120] = *((u8*)((J2DPane*)*(void**)(p + 8))->search(0x5066317462623033ULL) + 0xb2);
    p[0x121] = *((u8*)((J2DPane*)*(void**)(p + 8))->search(0x5066317462623034ULL) + 0xb2);
    p[0x122] = *((u8*)((J2DPane*)*(void**)(p + 8))->search(0x5066317462623035ULL) + 0xb2);
    p[0x123] = *((u8*)((J2DPane*)*(void**)(p + 8))->search(0x5066317462623036ULL) + 0xb2);
    p[0x124] = *((u8*)((J2DPane*)*(void**)(p + 8))->search(0x5066317462623037ULL) + 0xb2);
    p[0x125] = *((u8*)((J2DPane*)*(void**)(p + 8))->search(0x0000546631666972ULL) + 0xb2);
    p[0x126] = *((u8*)((J2DPane*)*(void**)(p + 8))->search(0x0000005466316c76ULL) + 0xb2);
    p[0x127] = *((u8*)((J2DPane*)*(void**)(p + 8))->search(0x0054663164617465ULL) + 0xb2);
    p[0x128] = *((u8*)((J2DPane*)*(void**)(p + 8))->search(0x0000506631623031ULL) + 0xb2);
    p[0x129] = *((u8*)((J2DPane*)*(void**)(p + 8))->search(0x0000506631623032ULL) + 0xb2);
    p[0x12a] = *((u8*)((J2DPane*)*(void**)(p + 8))->search(0x0000506631623033ULL) + 0xb2);
    p[0x12b] = *((u8*)((J2DPane*)*(void**)(p + 8))->search(0x0000506631623034ULL) + 0xb2);
    p[0x12c] = *((u8*)((J2DPane*)*(void**)(p + 8))->search(0x0000506631623035ULL) + 0xb2);
    p[0x12d] = *((u8*)((J2DPane*)*(void**)(p + 8))->search(0x0050663162623031ULL) + 0xb2);
    p[0x12e] = *((u8*)((J2DPane*)*(void**)(p + 8))->search(0x0050663162623032ULL) + 0xb2);
    p[0x12f] = *((u8*)((J2DPane*)*(void**)(p + 8))->search(0x0050663162623033ULL) + 0xb2);
    p[0x130] = *((u8*)((J2DPane*)*(void**)(p + 8))->search(0x0050663162623034ULL) + 0xb2);
    p[0x131] = *((u8*)((J2DPane*)*(void**)(p + 8))->search(0x0050663162623035ULL) + 0xb2);
    {
        int i = 0;
        const u64* k = (const u64*)(base + 0x48);
        for (; i < 0x51; i++, k++) {
            p[0x132 + i] = *((u8*)((J2DPane*)*(void**)(p + 4))->search(*k) + 0xb2);
        }
    }
    {
        int i = 0;
        const u64* k = (const u64*)(base + 0x2d0);
        for (; i < 0x13; i++, k++) {
            p[0x183 + i] = *((u8*)((J2DPane*)*(void**)(p + 8))->search(*k) + 0xb2);
        }
    }
    {
        int i = 0;
        const u64* k = (const u64*)(base + 0x368);
        for (; i < 9; i++, k++) {
            p[0x196 + i] = *((u8*)((J2DPane*)*(void**)(p + 4))->search(*k) + 0xb2);
        }
    }
    p[0x19f] = *((u8*)((J2DPane*)*(void**)(p + 8))->search(0x0050626163623031ULL) + 0xb2);
    p[0x1a0] = *((u8*)((J2DPane*)*(void**)(p + 8))->search(0x0050626163623032ULL) + 0xb2);
    p[0x1a1] = *((u8*)((J2DPane*)*(void**)(p + 8))->search(0x0050626163623033ULL) + 0xb2);
    p[0x1a2] = *((u8*)((J2DPane*)*(void**)(p + 8))->search(0x0050626163623034ULL) + 0xb2);
    p[0x1a3] = 0;

    FormatMessageAndMeasure(getStringPtr__10J2DTextBoxCFv(((J2DPane*)*(void**)(p + 8))->search(0x0000546164763031ULL)), 0xa4, 0, 0, 0);
    FormatMessageAndMeasure(getStringPtr__10J2DTextBoxCFv(((J2DPane*)*(void**)(p + 4))->search(0x0000546261743031ULL)), 0xa5, 0, 0, 0);
    FormatMessageAndMeasure(getStringPtr__10J2DTextBoxCFv(((J2DPane*)*(void**)(p + 8))->search(0x0000547374723031ULL)), 0x118, 0, 0, 0);
    FormatMessageAndMeasure(getStringPtr__10J2DTextBoxCFv(((J2DPane*)*(void**)(p + 8))->search(0x000054636f703031ULL)), 0x119, 0, 0, 0);
    FormatMessageAndMeasure(getStringPtr__10J2DTextBoxCFv(((J2DPane*)*(void**)(p + 8))->search(0x00005464656c3031ULL)), 0x11a, 0, 0, 0);
    FormatMessageAndMeasure(getStringPtr__10J2DTextBoxCFv(((J2DPane*)*(void**)(p + 8))->search(0x0000546261633031ULL)), 0x11b, 0, 0, 0);

    *(f32*)(p + 0x6c) = *(f32*)(p + 0x78) = *(f32*)(p + 0x68) = *(f32*)(p + 0x74) = *(f32*)(p + 0x64) = *(f32*)(p + 0x70) = lbl_80543458;

    ((J2DPane*)*(void**)(p + 4))->search(0x004e646174613036ULL)->hide();
    ((J2DPane*)*(void**)(p + 4))->search(((const u64*)(base + 0x3b0))[0])->hide();
    ((J2DPane*)*(void**)(p + 4))->search(((const u64*)(base + 0x3b0))[1])->hide();
    ((J2DPane*)*(void**)(p + 4))->search(0x0050616476773130ULL)->hide();
    ((J2DPane*)*(void**)(p + 4))->search(0x0050616476773131ULL)->hide();
    ((J2DPane*)*(void**)(p + 4))->search(0x0050616476773132ULL)->hide();
    ((J2DPane*)*(void**)(p + 4))->search(0x0050616476773133ULL)->hide();
    ((J2DPane*)*(void**)(p + 4))->search(0x0050616476773134ULL)->hide();
    ((J2DPane*)*(void**)(p + 4))->search(0x0050616476773230ULL)->hide();
    ((J2DPane*)*(void**)(p + 4))->search(0x0050616476773231ULL)->hide();
    ((J2DPane*)*(void**)(p + 4))->search(0x0050616476773232ULL)->hide();
    ((J2DPane*)*(void**)(p + 4))->search(0x0050616476773233ULL)->hide();
    ((J2DPane*)*(void**)(p + 4))->search(0x0050616476773234ULL)->hide();
    ((J2DPane*)*(void**)(p + 4))->search(0x0050616476773330ULL)->hide();
    ((J2DPane*)*(void**)(p + 4))->search(0x0050616476773331ULL)->hide();
    ((J2DPane*)*(void**)(p + 4))->search(0x0050616476773332ULL)->hide();
    ((J2DPane*)*(void**)(p + 4))->search(0x0050616476773333ULL)->hide();
    ((J2DPane*)*(void**)(p + 4))->search(0x0050616476773334ULL)->hide();
    ((J2DPane*)*(void**)(p + 4))->search(0x0050616476773430ULL)->hide();
    ((J2DPane*)*(void**)(p + 4))->search(0x0050616476773431ULL)->hide();
    ((J2DPane*)*(void**)(p + 4))->search(0x0050616476773432ULL)->hide();
    ((J2DPane*)*(void**)(p + 4))->search(0x0050616476773433ULL)->hide();
    ((J2DPane*)*(void**)(p + 4))->search(0x0050616476773434ULL)->hide();
    ((J2DPane*)*(void**)(p + 4))->search(0x0050616476773530ULL)->hide();
    ((J2DPane*)*(void**)(p + 4))->search(0x0050616476773531ULL)->hide();
    ((J2DPane*)*(void**)(p + 4))->search(0x0050616476773532ULL)->hide();
    ((J2DPane*)*(void**)(p + 4))->search(0x0050616476773533ULL)->hide();
    ((J2DPane*)*(void**)(p + 4))->search(0x0050616476773534ULL)->hide();
    ((J2DPane*)*(void**)(p + 4))->search(0x0050616476773630ULL)->hide();
    ((J2DPane*)*(void**)(p + 4))->search(0x0050616476773631ULL)->hide();
    ((J2DPane*)*(void**)(p + 4))->search(0x0050616476773632ULL)->hide();
    ((J2DPane*)*(void**)(p + 4))->search(0x0050616476773633ULL)->hide();
    ((J2DPane*)*(void**)(p + 4))->search(0x0050616476773634ULL)->hide();
    ((J2DPane*)*(void**)(p + 4))->search(0x0050616476773730ULL)->hide();
    ((J2DPane*)*(void**)(p + 4))->search(0x0050616476773731ULL)->hide();
    ((J2DPane*)*(void**)(p + 4))->search(0x0050616476773732ULL)->hide();
    ((J2DPane*)*(void**)(p + 4))->search(0x0050616476773733ULL)->hide();
    ((J2DPane*)*(void**)(p + 4))->search(0x0050616476773734ULL)->hide();
    ((J2DPane*)*(void**)(p + 4))->search(0x00506164766c3032ULL)->hide();
    ((J2DPane*)*(void**)(p + 4))->search(0x00506164766c3031ULL)->hide();
    ((J2DPane*)*(void**)(p + 8))->search(0x0050616468753031ULL)->hide();
    ((J2DPane*)*(void**)(p + 4))->search(0x0050616468753032ULL)->hide();
    ((J2DPane*)*(void**)(p + 4))->search(0x0050616468753033ULL)->hide();

    *(f32*)(p + 0x88) = getBounds__7J2DPaneFv(((J2DPane*)*(void**)(p + 8))->search(0x0050616468753031ULL))[0];
    *(f32*)(p + 0x8c) = getBounds__7J2DPaneFv(((J2DPane*)*(void**)(p + 4))->search(0x0050616468753032ULL))[0];
    *(f32*)(p + 0x90) = getBounds__7J2DPaneFv(((J2DPane*)*(void**)(p + 4))->search(0x0050616468753033ULL))[0];
    *(f32*)(p + 0x94) = getBounds__7J2DPaneFv(((J2DPane*)*(void**)(p + 8))->search(0x0050616468753031ULL))[1];
    *(f32*)(p + 0x98) = getBounds__7J2DPaneFv(((J2DPane*)*(void**)(p + 4))->search(0x0050616468753032ULL))[1];
    *(f32*)(p + 0x9c) = getBounds__7J2DPaneFv(((J2DPane*)*(void**)(p + 4))->search(0x0050616468753033ULL))[1];
    ((J2DPane*)*(void**)(p + 8))->search(0x0050616468753031ULL)->setAlpha(0xff);
    *(s16*)(p + 0xd8) = 0;
    *(s16*)(p + 0xda) = 0;

    if (*(s32*)((u8*)lbl_8053AF80 + 0x58) != 0x100001a) {
        fn_80458FF0(lbl_8053AF80, 0x100001a, 0, 0);
        fn_80458408(lbl_8053AF80, 0x100001a, 0);
        lbl_80529DEC[0x248] = 0;
    } else if ((u8)lbl_80529DEC[0x248] != 0) {
        fn_80458408(lbl_8053AF80, 0x100001a, 0);
        lbl_80529DEC[0x248] = 0;
    }
    return p;
}

#pragma opt_common_subs on
#pragma opt_propagation on
#include "JSystem/JAudio/JASFakeMatchFSA.h"
