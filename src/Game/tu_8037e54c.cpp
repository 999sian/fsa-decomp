#pragma optimization_level 3
// TU 0x8037e54c-0x8038de74.
// Function bodies adapted from EverydaySimpleDev/FSA-Decomp (CC0), commit 09725c3.
// Remaining functions of this TU are not yet decompiled.
#include "Game/PalSceneLayout.h"
#include <string.h>
#include "types.h"
#include "Game/MessageWindow.h"
#include "Game/UiConfig.h"
extern "C" s32 ResolveLinkedPlayerIndex(s32);
extern "C" void* GetAreaManager();
extern "C" u8 isRoomSwitchSet(void*, u8);
extern "C" s32 Game_CountActivePlayers(void*);
extern "C" s32 GetPlayerFormation(s32);
extern "C" u32 GetPlayerCarriedType(s32);
extern "C" s32 GetPlayerCarriedHandle(s32);
extern "C" void fn_8023EE28(s32);
extern "C" s32 fn_8023ECF0(s32);
extern "C" u8 IsPlayerCarrying(s32);
extern "C" void* GetActorPool();
extern "C" void* ActorPool_GetByHandle(void*, s32);
extern "C" s32 fn_80236100(s32);
extern "C" s32 fn_802373EC(s32);
extern "C" u8 fn_802D7E5C(void*, u8, s32);
extern "C" u8 fn_802D46D8(void* cfg, s32 index, u32 bit, u8 set);
extern "C" u8 fn_8022C8EC(s32 a);
extern "C" void fn_8030C4A0(u8* p, f32* in, u8 flag, f32* out);
extern "C" u8 fn_80303750(s32 a);
extern "C" s32 GetPlayerRoom(s32 x);
extern "C" u8 fn_80390818(void* p);
extern u8 gSaveSlots[];
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JUtility/JUTFont.h"
#include "JSystem/JUtility/TColor.h"
#include "JSystem/JUtility/JUTVideo.h"
extern "C" u32 fn_80383EB0(s32 p, s32 q);
typedef JGeometry::TVec3<f32> MsgPos;  // passed by value (callers copy it to the stack)
typedef u32 MsgSlot;
extern "C" u8 MessageWindow_TryOpenSub(s32 unused, MsgSlot p, s32 unused2, u32 id, MsgPos pos, u16 flags);
extern "C" u8 MsgMgr_AreOtherPlayersReady(s32 unused, s32 self, u32 id, u16 flags);
extern f32 lbl_805430F8;
extern f32 lbl_805430FC;
extern u8* gGraphicsMgr;

// ---- from src/Game/Dtor_lbl804AF070_8038D90C.cpp ----
// fn_8038D90C - actor@__vt__6MsgMgr: destructor. Reinstalls the base
// vtable; if registered at global gMsgMgr, releases 4 sub-
// objects (12-byte array elements at this->0x114+4*i) and one more
// sub-object at this->0x154, then this->0x4 - all via own virtual
// slot 0 (byte offset 0x8) - then clears gMsgMgr. Finally
// conditionally forwards to __dl__FPv. See
// [[reference_fsa_virtual_dispatch_codegen_trick]] for why this calls
// through a real `virtual` member rather than a manual cast.
extern "C" void __dl__FPv(void* this_);
extern void* __vt__6MsgMgr[];
struct InfEntry {
    u32 offset;
    u16 id;
    u16 pad;
};
struct Inf1 {
    u32 magic;
    u32 size;
    u16 count;
    u16 entSize;
    u8 pad[4];
    InfEntry entries[1];
};
struct MsgData {
    u8 pad[0x20];
    Inf1 inf;
};

struct DrawObj {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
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
    virtual void draw(f32 x, f32 y);
};


extern const f32 lbl_805430C8;
extern const f32 lbl_805430B8;
extern const f32 lbl_805430BC;
extern const f32 lbl_805430C0;
extern const f32 lbl_805430C4;
extern const f32 lbl_805430CC;
extern void* lbl_804AF32C[];
class J2DTextBox {
public:
    char* getStringPtr() const;
    struct TFontSize {
        TFontSize(f32 x_, f32 y_) { x = x_; y = y_; }
        f32 x, y;
    };
    void setFontSize(f32 sizeX, f32 sizeY) {
        f32 x;
        if (sizeX > 0.0f) {
            x = sizeX;
        } else {
            x = 0.0f;
        }
        mFontSizeX = x;

        f32 y;
        if (sizeY > 0.0f) {
            y = sizeY;
        } else {
            y = 0.0f;
        }
        mFontSizeY = y;
    }
    void setFontSize(TFontSize size) { setFontSize(size.x, size.y); }
    void setFontColor(JUtility::TColor a, JUtility::TColor b) {
        mCharColor = a;
        mGradColor = b;
    }
    J2DTextBox(const char*, const char*, s16);
    u8 pad[0x104];
    JUtility::TColor mCharColor;  // 0x104
    JUtility::TColor mGradColor;  // 0x108
    u8 pad10c[0x11c - 0x10c];
    f32 mFontSizeX;               // 0x11c
    f32 mFontSizeY;               // 0x120
    u8 pad124[0x138 - 0x124];
};

struct Mgr {
    u8 pad0[0x4];
    DrawObj* p4;    // 0x04
    MsgData* p8;    // 0x08 message data
    u8 padc[0x3c - 0xc];
    u32 w3c;        // 0x3c message index of the banner text (what p4 holds)
    s32 w40;
    u32 w44;        // 0x44 timer: frames counted while be9 is 1, up to 100 minutes
    u32 w48;        // 0x48 timer limit in seconds: past it, switch bea is set to beb
    s32 w4c[4];     // 0x4c
    f32 f5c;        // 0x5c
    f32 f60;
    f32 f64;
    f32 f68;
        f32 f6c;        // 0x6c banner text width at the font's base size of 20
        // 0x6c banner text width at the font's base size of 20
    f32 f70;        // 0x70 scrolling banner text: x
    f32 f74;        //      y
    f32 f78;        //      x step per frame
    s32 w7c;        //      frames of scrolling left (0: stays until dismissed)
    u8 pad80[0xe4 - 0x80];
    u8 be4;         // 0xe4 banner shown
    u8 be5;         //      players (bit mask) whose button 0x100 dismisses it
    u8 be6;         // 0xe6
    u8 be7;         //      per-player bits, cleared each frame
    u8 be8;         // 0xe8 per-player bits, cleared each frame
    u8 be9;         //      timer state: 0 off, 1 counting, else paused
    u8 bea;         //      room switch the timer drives
    u8 beb;         //      value the switch takes once the limit is passed
    u8 bec;
    u8 bed;         //      sets lbl_8053ACD8[player] for every active player each frame
    u8 padee[0xf0 - 0xee];
    s16 hf0[4];     // 0xf0
    s32 wf8;        // 0xf8
    s32 wfc[4];     // 0xfc
    u8 pad10c[0x114 - 0x10c];
#if defined(VERSION_G4SP01)
    PalMessageInfo message;
#endif
    void* sub[4];
};
extern Mgr* gMsgMgr;

struct CharFontVt {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09(int ch, s32* info);
};

static inline s32 fn_8037F580_getw(char* buf, s32* idx) {
    s32 info;
    CharFontVt* font = *(CharFontVt**)((u8*)gMsgMgr + MSG_MGR_FONT);
    font->v09(buf[*idx], &info);
    return ((u8*)&info)[1];
}

static inline f32 fn_8037F580_adv(f32 acc, f32 scale, s32 w, char* buf, s32* idx, char ch) {
    *idx += 1;
    buf[*idx] = ch;
    return scale * (f32)(s32)w + acc;
}

static inline f32 fn_8037F580_skip(f32 acc, f32 scale, s32 w, s32* idx) {
    *idx += 1;
    return scale * (f32)(s32)w + acc;
}

static inline s32 fn_80381560_getw(int ch) {
    s32 info;
    CharFontVt* font = *(CharFontVt**)((u8*)gMsgMgr + MSG_MGR_FONT);
    font->v09(ch, &info);
    return ((u8*)&info)[1];
}

struct GameState {
    u8 pad0[0x4c];
    s32 mode;       // 0x4c
    u8 pad50[0x7e - 0x50];
    u8 b7e;         // 0x7e
    u8 b7f;         // 0x7f
    u8 pad80[2];
    u8 b82;         // 0x82
};
extern GameState* gGameContext;
extern "C" s32 GetLinkedOrOwnPlayerIndex(s32 p);

// Talk_TryEndInteraction mode flag: explicit compare chain (no range merge), 0xc only while b7f is clear.
static inline u8 fn_80384C58_flag(void) {
    u8 f = 0;
    if (gGameContext->b7f != 0) {
        if (gGameContext->mode == 7) goto yes;
        if (gGameContext->mode == 8) goto yes;
        if (gGameContext->mode == 9) goto yes;
        if (gGameContext->mode == 0x16) goto yes;
        if (gGameContext->mode == 0xa) goto yes;
        if (gGameContext->mode == 0xb) goto yes;
    } else {
        if (gGameContext->mode == 7) goto yes;
        if (gGameContext->mode == 8) goto yes;
        if (gGameContext->mode == 9) goto yes;
        if (gGameContext->mode == 0x16) goto yes;
        if (gGameContext->mode == 0xa) goto yes;
        if (gGameContext->mode == 0xb) goto yes;
        if (gGameContext->mode == 0xc) goto yes;
    }
    return f;
yes:
    f = 1;
    return f;
}

static inline s32 fn_80384C58_slot(s32 p) {
    if (fn_80384C58_flag()) {
        s32 r = GetLinkedOrOwnPlayerIndex(p);
        if (r >= 0 && r < 4) {
            return r;
        }
    }
    return p;
}

// Mode test shared by the slot-remap checks in Talk_TryCloseMessageWindow: mode 0xc only counts while b7f is clear.
static inline bool fn_80385960_remapMode(void) {
    s32 mode = gGameContext->mode;
    u8 f = 0;
    if (gGameContext->b7f == 0) {
        if (mode == 7 || mode == 8 || mode == 9 || mode == 0x16 || mode == 0xa || mode == 0xb || mode == 0xc) {
            f = 1;
        }
    } else {
        if (mode == 7 || mode == 8 || mode == 9 || mode == 0x16 || mode == 0xa || mode == 0xb) {
            f = 1;
        }
    }
    return f != 0;
}

static inline s32 fn_80385960_slot(s32 p) {
    if (fn_80385960_remapMode()) {
        s32 i = GetLinkedOrOwnPlayerIndex(p);
        if (i >= 0 && i < 4) {
            return i;
        }
    }
    return p;
}
extern "C" void fn_80390850(void* p);
extern "C" void PlayMenuSound(void* base, s32 a, s32 b);
extern "C" void MessageWindow_Reset(void* p);
extern "C" void fn_80230224(s32 a, s32 b);
extern "C" u8 Player_IsEnabled(s32 a);
extern u8 gGameSharedState[];
extern "C" int snprintf(char* s, unsigned long n, const char* fmt, ...);
extern "C" char* strcat(char* dst, const char* src);
extern "C" f32 fn_80381560(u8 type, s32 num, f32 scale);
extern "C" f32 fn_8037F580(u8 type, s32 num, char* out, s32* len, f32 scale);
extern f32 lbl_805430E8;
extern f32 lbl_805430EC;


static inline bool inModeA(GameState* g) {
    bool r = false;
    if (g->mode == 7 || g->mode == 8 || g->mode == 9 || g->mode == 0x16 || g->mode == 10 || g->mode == 11) {
        r = true;
    }
    return r;
}
static inline bool inModeB(GameState* g) {
    bool r = false;
    if (g->mode == 7 || g->mode == 8 || g->mode == 9 || g->mode == 0x16 || g->mode == 10 || g->mode == 11 || g->mode == 12) {
        r = true;
    }
    return r;
}
static inline bool isShared() {
    GameState* g = gGameContext;
    if (g->b7f) {
        return inModeA(g) != 0;
    } else {
        return inModeB(g) != 0;
    }
}
// Tag (owner actor id) of the actor that started the message.
static inline s32 originalTag80383EB0(s32 p) {
    p = ResolveLinkedPlayerIndex(p);
    return p;
}
static inline s32 resolvePlayer(s32 p) {
    if (isShared()) {
        s32 r = GetLinkedOrOwnPlayerIndex(p);
        if (r >= 0 && r < 4) {
            return r;
        }
    }
    return p;
}


extern "C" u8 fn_80390818(void* p);
// Fills in the default values of the 2D screens' settings (message windows, menus, title screen).
extern "C" void __ct__9T37ConfigFv(UiConfig* this_) {
    this_->mVtable = lbl_804AF32C;
    this_->mOverrideJijiMessage = 0;
    this_->unk_0x05 = 0;
    this_->mJijiMessageId = 0;
    this_->unk_0x08 = lbl_805430B8;
    this_->unk_0x30 = lbl_805430BC;
    this_->unk_0x34 = lbl_805430C0;
    this_->mBigMessageScale = lbl_805430C4;
    this_->mMessageOffsetY = lbl_805430C8;
    this_->mMessageCharFadeTime = 6;
    this_->unk_0x40 = lbl_805430CC;
    this_->unk_0x4E = -40;
    this_->unk_0x50 = 80;
    this_->unk_0x52 = 5;
    this_->unk_0x54 = 80;
    this_->unk_0x56 = 3;
    this_->unk_0x58 = 0;
    this_->unk_0x5A = 60;
    this_->unk_0x5C = 3;
    this_->unk_0x5E = 10;
    this_->unk_0x60 = 15;
    this_->unk_0x62 = 30;
    this_->unk_0x64 = 4;
    this_->unk_0x66 = 22;
    this_->unk_0x68 = 16;
    this_->unk_0x6A = 24;
    this_->unk_0x6C = 120;
    this_->unk_0x6E = 0;
    this_->unk_0x70 = 22;
    this_->unk_0x74 = 5;
    this_->unk_0x76 = 30;
    this_->unk_0x78 = 0;
    this_->unk_0x7A = 30;
    this_->unk_0x7C = 5;
    this_->unk_0x7E = 5;
    this_->unk_0x80 = 50;
    this_->unk_0x2FA = 0;
    this_->unk_0x2FB = 0;

    this_->unk_0x8C = 28;
    this_->unk_0x8E = 5;
    this_->unk_0x90 = 26;
    this_->unk_0x92 = 5;
    this_->unk_0x94 = 14;
    this_->unk_0x96 = 10;
    this_->unk_0x98 = 10;
    this_->unk_0x9A = 50;
    this_->unk_0x9C = 1;
    this_->unk_0x9E = 30;

    this_->unk_0xC8 = 0;
    this_->unk_0xCA = 22;
    this_->unk_0xCC = 20;
    this_->unk_0xCE = 20;
    this_->unk_0xD0 = 14;
    this_->unk_0xD2 = 20;
    this_->unk_0xD4 = 20;
    this_->unk_0xD6 = 16;
    this_->unk_0xD8 = 5;
    this_->unk_0xDA = 20;

    this_->unk_0xDC = 10;
    this_->unk_0xDE = 16;
    this_->unk_0xE0 = 12;
    this_->unk_0xE2 = 5;
    this_->unk_0xE4 = 10;
    this_->unk_0xE6 = 20;
    this_->unk_0xE8 = 0;
    this_->unk_0xEA = 10;
    this_->unk_0xEC = 5;
    this_->unk_0xEE = 2;

    this_->unk_0xF0 = 20;
    this_->unk_0xF2 = 0;
    this_->unk_0xF4 = 20;
    this_->unk_0xF6 = 5;
    this_->unk_0xF8 = 10;
    this_->unk_0xFA = 5;

    this_->unk_0x104 = 10;
    this_->unk_0x106 = 3;
    this_->unk_0x108 = 10;
    this_->unk_0x10A = 20;

    this_->unk_0x118 = 0;
    this_->unk_0x11A = 18;
    this_->unk_0x11C = 8;
    this_->unk_0x11E = 22;
    this_->unk_0x120 = 0;
    this_->unk_0x122 = 15;
    this_->unk_0x124 = 18;
    this_->unk_0x126 = 15;
    this_->unk_0x128 = 100;
    this_->unk_0x12A = 200;

    this_->unk_0x12C = 30;
    this_->unk_0x12E = 20;

    this_->unk_0x154 = 0;
    this_->unk_0x156 = 20;
    this_->unk_0x158 = 6;
    this_->unk_0x15A = 0;
    this_->unk_0x15C = 20;
    this_->unk_0x15E = 0;
    this_->unk_0x160 = 20;

    this_->unk_0x168 = 0;
    this_->unk_0x16A = 18;
    this_->unk_0x16C = 0;
    this_->unk_0x16E = 10;
    this_->unk_0x170 = 8;
    this_->unk_0x172 = 10;
    this_->unk_0x174 = 20;
    this_->unk_0x176 = 6;

    this_->unk_0x17C = 0;
    this_->unk_0x17E = 16;
    this_->unk_0x180 = 6;
    this_->unk_0x182 = 10;
    this_->unk_0x184 = 20;
    this_->unk_0x186 = 10;
    this_->unk_0x188 = 10;
    this_->unk_0x18A = 8;

    this_->unk_0x190 = 0;
    this_->unk_0x192 = 20;
    this_->unk_0x194 = 0;
    this_->unk_0x196 = 10;
    this_->unk_0x198 = 8;
    this_->unk_0x19A = 20;
    this_->unk_0x19C = 20;
    this_->unk_0x19E = 10;

    this_->unk_0x1A4 = 0;
    this_->unk_0x1A6 = 20;
    this_->unk_0x1A8 = 0;
    this_->unk_0x1AA = 6;
    this_->unk_0x1AC = 8;
    this_->unk_0x1AE = 0;
    this_->unk_0x1B0 = 20;

    this_->unk_0x1B8 = 0;
    this_->unk_0x1BA = 20;
    this_->unk_0x1BC = 0;
    this_->unk_0x1BE = 10;
    this_->unk_0x1C0 = 8;
    this_->unk_0x1C2 = 0;
    this_->unk_0x1C4 = 20;

    this_->unk_0x1CC = 0;
    this_->unk_0x1CE = 20;
    this_->unk_0x1D0 = 0;
    this_->unk_0x1D2 = 20;
    this_->unk_0x1D4 = 0;
    this_->unk_0x1D6 = 10;
    this_->unk_0x1D8 = 8;
    this_->unk_0x1DA = 20;
    this_->unk_0x1DC = 20;

    this_->unk_0x1E0 = 0;
    this_->unk_0x1E2 = 10;
    this_->unk_0x1E4 = 8;
    this_->unk_0x1E6 = 20;
    this_->unk_0x1E8 = 10;
    this_->unk_0x1EA = 8;
    this_->unk_0x1EC = 0;
    this_->unk_0x1EE = 20;
    this_->unk_0x1F0 = 0;
    this_->unk_0x1F2 = 20;

    this_->unk_0x1F4 = 0;
    this_->unk_0x1F6 = 20;
    this_->unk_0x1F8 = 0;
    this_->unk_0x1FA = 10;
    this_->unk_0x1FC = 8;
    this_->unk_0x1FE = 20;
    this_->unk_0x200 = 20;
    this_->unk_0x202 = 10;

    this_->unk_0x208 = 0;
    this_->unk_0x20A = 20;
    this_->unk_0x20C = 0;
    this_->unk_0x20E = 20;
    this_->unk_0x210 = 20;
    this_->unk_0x212 = 20;

    this_->unk_0x21C = 0;
    this_->unk_0x21E = 20;
    this_->unk_0x220 = 0;
    this_->unk_0x222 = 10;
    this_->unk_0x224 = 8;
    this_->unk_0x226 = 20;
    this_->unk_0x228 = 20;
    this_->unk_0x22A = 30;
    this_->unk_0x22C = 80;
    this_->unk_0x22E = 30;

    this_->unk_0x230 = 0;
    this_->unk_0x232 = 0;
    this_->unk_0x234 = 0;
    this_->unk_0x236 = 0;
    this_->unk_0x238 = 10;
    this_->unk_0x23C = 10;
    this_->unk_0x23A = 4;
    this_->unk_0x23E = 0;
    this_->unk_0x240 = -55;
    this_->unk_0x244 = 12;
    this_->unk_0x246 = 4;
    this_->unk_0x248 = 8;
    this_->unk_0x24A = 10;
    this_->unk_0x24C = 8;
    this_->unk_0x24E = 4;
    this_->unk_0x250 = 8;
    this_->unk_0x252 = 7;
    this_->unk_0x254 = 4;
    this_->unk_0x256 = 8;
    this_->unk_0x258 = 30;
    this_->unk_0x25A = 5;
    this_->unk_0x25C = 8;
    this_->unk_0x25E = 10;
    this_->unk_0x260 = 0;
    this_->unk_0x262 = 12;
    this_->unk_0x264 = 0;
    this_->unk_0x266 = 12;
    this_->unk_0x268 = 5;
    this_->unk_0x26C = 24;
    this_->unk_0x26E = 15;
    this_->unk_0x290 = 80;
    this_->unk_0x270 = 2;
    this_->unk_0x272 = 5;
    this_->unk_0x274 = 0;
    this_->unk_0x276 = 6;
    this_->unk_0x278 = 0;
    this_->unk_0x27A = 0;
    this_->unk_0x27C = 0;
    this_->unk_0x27E = -12;
    this_->unk_0x280 = 0;
    this_->unk_0x282 = 0;

    this_->mChoiceBlinkTime = 60;
    this_->mArrowRestTime = 20;
    this_->mArrowStep1Time = 10;
    this_->mArrowStep2Time = 8;
    this_->mArrowStep3Time = 6;
    this_->mArrowStep4Time = 4;
    this_->unk_0x294 = -60;
    this_->unk_0x296 = 300;
    this_->unk_0x298 = 350;
    this_->unk_0x29A = 490;
    this_->mTitlePulseTime = 36;
    this_->mTitlePulseHoldTime = 50;
    this_->mTitlePulseMinAlpha = 0;

    this_->unk_0x2A2 = 0;
    this_->unk_0x2A4 = 0;
    this_->unk_0x2A6 = 0;
    this_->unk_0x2A8 = 16;
    this_->unk_0x2AA = 2;
    this_->unk_0x2AC = 0;
    this_->unk_0x2AE = 0;
    this_->unk_0x2B0 = 1150;
    this_->unk_0x2B2 = 6;
    this_->unk_0x2B4 = 0;
    this_->unk_0x2B6 = 20;
    this_->unk_0x2B8 = 5;
    this_->unk_0x2BA = 0;
    this_->unk_0x2BC = 0;
    this_->unk_0x2BE = 10;
    this_->unk_0x2C0 = 30;
    this_->unk_0x2C2 = 70;
    this_->unk_0x2C4 = 35;
    this_->unk_0x2C6 = 80;
    this_->unk_0x2C8 = 40;
    this_->unk_0x2CA = 140;
    this_->unk_0x2CC = 0;
    this_->unk_0x2CE = 74;
    this_->unk_0x2D0 = 30;
    this_->unk_0x2D2 = 0;
    this_->unk_0x2D4 = 0;
    this_->unk_0x2D6 = 0;
    this_->unk_0x2D8 = 0;
    this_->unk_0x2DA = 0;
    this_->unk_0x2DC = 0;
    this_->unk_0x2DE = 0;
    this_->unk_0x2E0 = 0;
    this_->unk_0x2E2 = 0;
    this_->unk_0x2E4 = 0;
    this_->unk_0x2E6 = 0;
    this_->unk_0x2E8 = 200;
    this_->unk_0x2EA = 130;
    this_->unk_0x2EC = 0;
    this_->mMessageIconSpaces = 2;
    this_->unk_0x44 = lbl_805430C4;
    this_->unk_0x48 = lbl_805430B8;
    this_->unk_0x2F8 = 80;

    this_->unk_0x30C = 0;
    this_->mShadowWhiteR = 80;
    this_->mShadowWhiteG = 20;
    this_->mShadowWhiteB = 150;
    this_->mShadowBlackR = 0;
    this_->mShadowBlackG = 0;
    this_->mShadowBlackB = 0;
    this_->unk_0x30A = 0;
    this_->unk_0x30B = 0;
    this_->unk_0x30C = 0;
    this_->unk_0x30D = 0;
}

extern "C" bool fn_8037E4BC() {
    for (s32 i = 0; i < 4; i++) {
        if ((gGameContext->b82 & (u8)(1 << i)) && fn_80390818(gMsgMgr->sub[i]) == 1) {
            return true;
        }
    }
    return false;
}

extern "C" s32 fn_8037E54C(s32 p) {
    if (p >= 0 && p < 4) {
        s32 i = resolvePlayer(p);
        if (*(s32*)(gGameSharedState + SHARED_STAGE) >= 8 && *(s32*)(gGameSharedState + SHARED_STAGE_PART) == 0) {
            return gMsgMgr->w4c[i];
        }
    }
    return 0;
}

extern "C" u8 fn_8037E694(s32 p) {
    s32 i = resolvePlayer(p);
    return *((u8*)gMsgMgr->sub[i] + 0x44);
}

extern "C" bool fn_8037E7AC(s32 p) {
    s32 i = resolvePlayer(p);
    return (gMsgMgr->be8 & (u8)(1 << i)) != 0;
}

extern "C" void fn_8037E8D4(s32 p) {
    s32 i = resolvePlayer(p);
    gMsgMgr->be8 |= (u8)(1 << i);
}

extern "C" void fn_8037E9F4(s32 p) {
    s32 i = resolvePlayer(p);
    fn_80390850(gMsgMgr->sub[i]);
}

extern "C" void fn_8037EB0C(f32* a, f32* b, f32* c, f32* d, u8* e) {
    *a = gMsgMgr->f5c;
    *b = gMsgMgr->f64;
    *c = gMsgMgr->f60;
    *d = gMsgMgr->f68;
    *e = gMsgMgr->be6;
}

extern "C" s32 fn_8037EE8C(s32 p) {
    s32 i = resolvePlayer(p);
    s32 r = *(s32*)((u8*)gMsgMgr->sub[i] + 0x2c) + 1;
    if (r > 3) {
        r = 0;
    }
    return r;
}

extern "C" s32 fn_8037EFB4(s32 p) {
    s32 i = resolvePlayer(p);
    return *(s32*)((u8*)gMsgMgr->sub[i] + 0x2c);
}

extern "C" void fn_80390C6C(void* p);
extern "C" void GbaLink_ReadWord(s32 p) {
    s32 i = resolvePlayer(p);
    fn_80390C6C(gMsgMgr->sub[i]);
}

extern "C" u8 GbaLink_GetState(s32 p) {
    s32 i = resolvePlayer(p);
    return *((u8*)gMsgMgr->sub[i] + 0x24);
}


struct Slot0 {
    virtual void slot0(s32 arg);
};

static void ReleaseIfSet(void* p, s32 arg) {
    if (p != 0) {
        ((Slot0*)p)->slot0(arg);
    }
}

extern "C" void* fn_8038D90C(void* this_, s16 flag) {
    if (this_ != 0) {
        *(void**)this_ = __vt__6MsgMgr;
        if (gMsgMgr != 0) {
            for (s32 i = 0; i < 4; i++) {
                void* p = *(void**)((char*)this_ + MSG_MGR_SUB + 4 * i);
                if (p != 0) {
                    ReleaseIfSet(p, 1);
                    *(void**)((char*)this_ + MSG_MGR_SUB + 4 * i) = 0;
                }
            }
            void* p154 = *(void**)((char*)this_ + MSG_MGR_FONT);
            if (p154 != 0) {
                ((Slot0*)p154)->slot0(1);
            }
            *(void**)((char*)this_ + MSG_MGR_FONT) = 0;
            void* p4 = *(void**)((char*)this_ + 0x4);
            if (p4 != 0) {
                ((Slot0*)p4)->slot0(1);
            }
            *(void**)((char*)this_ + 0x4) = 0;
            gMsgMgr = 0;
        }
        if (flag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

// ---- from src/Game/fn_8038DBF0_dtor.cpp ----
extern "C" void __dl__FPv(void* this_);
extern void* lbl_804AF32C[];

extern "C" void* __dt__9T37ConfigFv(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        *(void**)this_ = lbl_804AF32C;
        if (freeFlag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}



extern "C" u8 fn_8038A984(s32 a, s32 b, s32 c, u32 id, s32 e, u16 f);
extern "C" u32 fn_803846BC(u32 id) {
    u32 i;
    Inf1* inf = &gMsgMgr->p8->inf;
    for (i = 0; i < inf->count; i++) {
        if (inf->entries[i].id == id) {
            id = i;
            break;
        }
    }
    if (i >= inf->count) {
        id = 0x12b;
    }
    return id;
}

extern "C" u8 fn_8038A42C(s32, s32, s32, u32, s32, const JGeometry::TVec3<f32>*, u16);
static inline u8 canShowMessage(s32 p) {
    if (!fn_80303750(resolvePlayer(p))) return 0;
    u8 hit;
    for (s32 i=0;i<4;++i) {
        if ((gGameContext->b82 & (u8)(1<<i)) && fn_80390818(gMsgMgr->sub[i])==1) {
            hit=1;
            goto found;
        }
    }
    hit=0;
found:
    if (hit) return 0;
    return 1;
}
extern "C" void fn_8022FBB8(s32, s32);
extern "C" u8 fn_802308E0(s32);
static inline u32 messageIndexById(const u32 id) {
    u32 result;
    u32 i;
    Inf1* inf = &gMsgMgr->p8->inf;
    for (i = 0; i < inf->count; i++) {
        if (inf->entries[i].id == id) { result = i; break; }
    }
    if (i >= inf->count) result = 0x12b;
    return result;
}
static inline u8 showMessageById(s32 manager, s32 player, s32 source, u32 id, s32 value, JGeometry::TVec3<f32> pos, u32 flags) {
    typedef u8 (*ShowFn)(s32, s32, s32, u32, s32, const JGeometry::TVec3<f32>*, u32);
    u32 index = messageIndexById(id);
    return ((ShowFn)fn_8038A42C)((s32)gMsgMgr, player, source, index, value, &pos, flags);
}
static inline u8 showMessageByIdTo(u32& index, s32 player, s32 source, u32 id, s32 value, JGeometry::TVec3<f32> pos, u32 flags) {
    typedef u8 (*ShowFn)(s32, s32, s32, u32, s32, const JGeometry::TVec3<f32>*, u32);
    index = messageIndexById(id);
    return ((ShowFn)fn_8038A42C)((s32)gMsgMgr, player, source, index, value, &pos, flags);
}
extern "C" u8 fn_8038C60C(s32 a, s32 b, s32 c, u32 id, s32 e, u16 f) {
    u32 i;
    u32 count;
    Inf1* inf = &gMsgMgr->p8->inf;
    i = 0;
    count = inf->count;
    for (; i < count; i++) {
        if (inf->entries[i].id == id) {
            id = i;
            break;
        }
    }
    if (i >= count) {
        id = 0x12b;
    }
    return fn_8038A984(a, b, c, id, e, f);
}

static inline u8 isPartyMessageIndex(s32 p, u32 id) {
    s32 q = resolvePlayer(p);
    Inf1* inf = &gMsgMgr->p8->inf;
    char* e = (char*)inf + inf->size + 8 + inf->entries[id].offset;
    if (e[0] == 0x1a && e[2] == 2 && e[4] == 0x1f) return 1;
    if (e[0] == 0x1a && e[2] == 2 && e[4] == 0x2f && ((u8*)gMsgMgr)[0xed] == 0 &&
        Game_CountActivePlayers(gGameContext) >= 2 && GetPlayerRoom(ResolveLinkedPlayerIndex(q)) >= 8) {
        ((u8*)gMsgMgr)[0xed] = 1;
        *(s32*)((u8*)gMsgMgr + 0x110) = q;
        ((u8*)gMsgMgr)[0xee] = e[5];
        return 1;
    }
    return 0;
}

static inline void notifyOthers(s32 q, s32 payload, s32 f4, s32 f2) {
    for (s32 i = 0; i < 4; i++) {
        if (i != q && (gGameContext->b82 & (u8)(1 << i))) {
            if (GetPlayerFormation(i) == 4) fn_8022FBB8(ResolveLinkedPlayerIndex(i), payload); else fn_8022FBB8(i, payload);
            ((u8*)gMsgMgr->sub[resolvePlayer(i)])[0x24] = 9;
            if (!f4 && !f2) fn_802308E0(i);
        }
    }
}

static inline u8 isPartyMessageById(s32 p, u32 id) {
    return isPartyMessageIndex(p, messageIndexById(id));
}


static inline u32 followingMessage(s32 p, u32 id) {
    s32 q = resolvePlayer(p);
    Inf1* inf = &gMsgMgr->p8->inf;
    char* e = (char*)inf + inf->size + inf->entries[id].offset + 8;
    u32 next = id;
    if (e[0] == 0x1a && e[2] == 2 && e[4] == 5) next = *(s32*)(e + 5);
    return fn_80383EB0(q, next);
}

static inline u8 showMessageByIdP(s32 player, s32 source, u32 id, s32 value, JGeometry::TVec3<f32> pos, u32 flags) {
    typedef u8 (*ShowFn)(s32, s32, s32, u32, s32, const JGeometry::TVec3<f32>*, u32);
    u32 index = messageIndexById(id);
    return ((ShowFn)fn_8038A42C)((s32)gMsgMgr, player, source, index, value, &pos, flags);
}
static inline u8 showMessageByIdQ(s32 player, s32 value, s32 source, u32 id, JGeometry::TVec3<f32> pos, u32 flags) {
    typedef u8 (*ShowFn)(s32, s32, s32, u32, s32, const JGeometry::TVec3<f32>*, u32);
    u32 index = messageIndexById(id);
    return ((ShowFn)fn_8038A42C)((s32)gMsgMgr, player, source, index, value, &pos, flags);
}
static inline u8 showMessageByIdR(s32 manager, s32 value, s32 player, s32 source, u32 id, JGeometry::TVec3<f32> pos, u32 flags) {
    typedef u8 (*ShowFn)(s32, s32, s32, u32, s32, const JGeometry::TVec3<f32>*, u32);
    u32 index = messageIndexById(id);
    return ((ShowFn)fn_8038A42C)((s32)gMsgMgr, player, source, index, value, &pos, flags);
}
static inline u8 showMessageByIdS(s32 manager, s32 player, s32 source, u32 id, s32 value, JGeometry::TVec3<f32> pos, u32 flags) {
    typedef u8 (*ShowFn)(s32, s32, s32, u32, s32, const JGeometry::TVec3<f32>*, u32);
    return ((ShowFn)fn_8038A42C)((s32)gMsgMgr, player, source, messageIndexById(id), value, &pos, flags);
}
static inline u32 messageIndexByIdI(const u32 id) {
    u32 i;
    u32 result;
    Inf1* inf = &gMsgMgr->p8->inf;
    for (i = 0; i < inf->count; i++) {
        if (inf->entries[i].id == id) { result = i; break; }
    }
    if (i >= inf->count) result = 0x12b;
    return result;
}
static inline u8 showMessageByIdT(s32 manager, s32 player, s32 source, u32 id, s32 value, JGeometry::TVec3<f32> pos, u32 flags) {
    typedef u8 (*ShowFn)(s32, s32, s32, u32, s32, const JGeometry::TVec3<f32>*, u32);
    u32 index = messageIndexByIdI(id);
    return ((ShowFn)fn_8038A42C)((s32)gMsgMgr, player, source, index, value, &pos, flags);
}
static inline u8 canShowMessageI(s32 p) {
    if (!fn_80303750(resolvePlayer(p))) return 0;
    s32 i;
    u8 hit;
    for (i=0;i<4;++i) {
        if ((gGameContext->b82 & (u8)(1<<i)) && fn_80390818(gMsgMgr->sub[i])==1) {
            hit=1;
            goto found;
        }
    }
    hit=0;
found:
    if (hit) return 0;
    return 1;
}
static inline u8 isPartyMessageIndexX(s32 p, u32 id) {
    s32 q;
    Inf1* inf;
    char* e;
    q = resolvePlayer(p);
    inf = &gMsgMgr->p8->inf;
    e = (char*)inf + inf->size + 8 + inf->entries[id].offset;
    if (e[0] == 0x1a && e[2] == 2 && e[4] == 0x1f) return 1;
    if (e[0] == 0x1a && e[2] == 2 && e[4] == 0x2f && ((u8*)gMsgMgr)[0xed] == 0 &&
        Game_CountActivePlayers(gGameContext) >= 2 && GetPlayerRoom(ResolveLinkedPlayerIndex(q)) >= 8) {
        ((u8*)gMsgMgr)[0xed] = 1;
        *(s32*)((u8*)gMsgMgr + 0x110) = q;
        ((u8*)gMsgMgr)[0xee] = e[5];
        return 1;
    }
    return 0;
}
static inline void notifyOthersQ(s32 q, s32 f4, s32 payload, s32 f2) {
    for (s32 i = 0; i < 4; i++) {
        if (i != q && (gGameContext->b82 & (u8)(1 << i))) {
            if (GetPlayerFormation(i) == 4) fn_8022FBB8(ResolveLinkedPlayerIndex(i), payload); else fn_8022FBB8(i, payload);
            ((u8*)gMsgMgr->sub[resolvePlayer(i)])[0x24] = 9;
            if (!f4 && !f2) fn_802308E0(i);
        }
    }
}



#pragma push
#pragma opt_propagation on
extern "C" u8 Msg_TryShowForPlayer(s32 who, u32 id, s32 data, s32 room, const JGeometry::TVec3<f32>* pos, u32 flags) {
    typedef u8 (*ShowFn)(s32, s32, s32, u32, s32, u32);
    typedef u8 (*ReadyFn)(s32, s32, u32, u32);
    f32 out[3];
    f32 in[2];
    u16 flags16;
    s32 source = who;
    s32 player;
    player = resolvePlayer(source);
    if (!gGameContext->b7f && !(flags & 0x2000)) return 0;
    u32 message = messageIndexById(id);
    u32 index = fn_80383EB0(player, message);
    id = gMsgMgr->p8->inf.entries[index].id;
    if (fn_802D46D8(GetAreaManager(), player, index, 0) == 1) {
        id = gMsgMgr->p8->inf.entries[followingMessage(player, index)].id;
    }

    if (gGameContext->b7e == 0 || ((flags16 = flags), (flags & 0x40))) {
        if (room < 8) {
            JGeometry::TVec3<f32> v; v = *pos;
            return showMessageById((s32)gMsgMgr, player, source, id, data, v, flags);
        }
        if (!fn_8022C8EC(0)) {
            in[0] = lbl_805430F8;
            in[1] = lbl_805430FC;
            fn_8030C4A0(*(u8**)(gGraphicsMgr + 0x24), in, 1, out);
            JGeometry::TVec3<f32> v; v = *(JGeometry::TVec3<f32>*)out;
            return showMessageById((s32)gMsgMgr, player, source, id, data, v, flags);
        }
        if (canShowMessage(player)) {
            JGeometry::TVec3<f32> v; v = *pos;
            return showMessageById((s32)gMsgMgr, player, source, id, data, v, flags);
        }
        return ((ShowFn)fn_8038C60C)((s32)gMsgMgr, player, source, id, data, flags);
    }
    int partyIndex = messageIndexById(id);
    if (isPartyMessageIndex(player, partyIndex)) {
        u32 readyIndex = messageIndexById(id);
        if (((ReadyFn)MsgMgr_AreOtherPlayersReady)((s32)gMsgMgr, player, readyIndex, flags)) {
            JGeometry::TVec3<f32> v; v = *pos;
            if (showMessageById((s32)gMsgMgr, player, source, id, data, v, flags)) {
                notifyOthers(resolvePlayer(source), data, flags16 & 4, flags16 & 2);
                return 1;
            }
        }
    } else {
        if (canShowMessage(player)) {
            JGeometry::TVec3<f32> v; v = *pos;
            return showMessageById((s32)gMsgMgr, player, source, id, data, v, flags);
        }
        return ((ShowFn)fn_8038C60C)((s32)gMsgMgr, player, source, id, data, flags);
    }
    return 0;
}
#pragma pop
extern "C" void MessageWindow_Reset(void* p);
extern "C" void fn_80390E68(void* p);
extern "C" void fn_8038D454() {
    for (s32 i = 0; i < 4; i++) {
        MessageWindow_Reset(gMsgMgr->sub[i]);
    }
}

static inline bool testBit(u8 bits, s32 n) {
    return (bits & (u8)(1 << n)) != 0;
}
static inline void updateWindow(s32 slot) {
    if (slot != -1 && testBit(gGameContext->b82, slot) == true) {
        fn_80390E68(gMsgMgr->sub[slot]);
    }
}

extern "C" void fn_8038D4A8() {
    for (s32 i = 0; i < 4; i++) {
        updateWindow(gMsgMgr->wfc[i]);
    }
    if (gMsgMgr->be4) {
        gMsgMgr->p4->draw(gMsgMgr->f70, gMsgMgr->f74);
    }
}

extern "C" void fn_8038D870() {
    for (s32 i = 0; i < 4; i++) {
        MessageWindow_Reset(gMsgMgr->sub[i]);
        *(MsgData**)((u8*)gMsgMgr->sub[i] + 4) = gMsgMgr->p8;
        gMsgMgr->wfc[i] = -1;
        gMsgMgr->hf0[i] = 0;
    }
    gMsgMgr->wf8 = 0;
    gMsgMgr->be4 = 0;
}

extern "C" u16 fn_803846A4(s32 i) {
    return gMsgMgr->p8->inf.entries[i].id;
}



extern "C" void fn_8038938C(s32 p, s32 v) {
    s32 i = resolvePlayer(p);
    if (v > 9999) {
        v = 9999;
    }
    *(s16*)((u8*)gMsgMgr->sub[i] + 0x3e) = v;
}


extern "C" s8* fn_80383E2C(s32 idx, s8* out) {
    Inf1* inf = &gMsgMgr->p8->inf;
    s8* p = (s8*)inf + inf->size + inf->entries[idx].offset + 8;
    *out = 0;
    if (p[0] == 0x1a && p[2] == 2) {
        switch (p[4]) {
        case 7: case 16: case 23: case 24: case 29: case 32:
        case 33: case 35: case 42: case 44: case 48: case 51:
            *out = p[4];
            return p;
        }
    }
    return 0;
}

extern "C" u32 GetPlayerCarriedType(s32 p);
extern "C" s32 GetPlayerCarriedHandle(s32 p);
extern "C" void fn_8023EE28(s32 p);
extern "C" s32 fn_8023ECF0(s32 p);
extern "C" u8 IsPlayerCarrying(s32 p);
extern "C" s32 fn_80236100(s32 p);
extern "C" s32 fn_802373EC(s32 p);

static inline BOOL stageFlagSet(s32 stage, s32 part) {
    if (stage < 0 || stage > 7) return FALSE;
    if (part < 0 || part > 3) return FALSE;
    return (*(u32*)(gSaveSlots + *(s32*)(gSaveSlots + 0x10) * 0xc8 + 0x28) & (1 << (stage * 4 + part))) != 0;
}
// Follows a "is the player carrying ..." branch: cmd[5] selects what has to be carried.
static inline s32 nextIfCarrying(s32 original, s32 player, s8* cmd) {
    u8 kind = cmd[5];
    s32 yes = *(s32*)(cmd + 6);
    u32 consume = *(u8*)(cmd + 14);
    s32 no = *(s32*)(cmd + 10);
    switch (kind) {
    case 0: case 1: case 2: case 16:
        if (GetPlayerCarriedType(original) == 'KEY0') {
            s32 handle = GetPlayerCarriedHandle(original);
            s32 k = *(s32*)((u8*)ActorPool_GetByHandle(GetActorPool(), handle) + 0x280);
            if ((k == 0 && kind == 0) || (k == 1 && kind == 1) || (k == 2 && kind == 2) || (k == 9 && kind == 16)) {
                no = yes; if (consume) fn_8023EE28(original);
            }
        } break;
    case 3: if (GetPlayerCarriedType(original) == 'BORD') { no = yes; if (consume) fn_8023EE28(original); } break;
    case 4: if (GetPlayerCarriedType(original) == 'STON') { no = yes; if (consume) fn_8023EE28(original); } break;
    case 5: if (GetPlayerCarriedType(original) == 'HBMB') { no = yes; if (consume) fn_8023EE28(original); } break;
    case 6: if (GetPlayerCarriedType(original) == 'NIWA') { no = yes; if (consume) fn_8023EE28(original); } break;
    case 7: if (GetPlayerCarriedType(original) == 'GRAS') { no = yes; if (consume) fn_8023EE28(original); } break;
    case 8: case 9: case 10:
        if (GetPlayerCarriedType(original) == 'TUBO') {
            s32 handle = GetPlayerCarriedHandle(original);
            u32 k = (*(u32*)((u8*)ActorPool_GetByHandle(GetActorPool(), handle) + 0x90) >> 7) & 31;
            if ((k == 0 && kind == 10) || (k == 1 && kind == 8) || (k == 2 && kind == 9)) {
                no = yes; if (consume) fn_8023EE28(original);
            }
        } break;
    case 11: case 12: case 13: case 14:
        if (GetPlayerCarriedType(original) == 'PLAY') {
            if ((fn_8023ECF0(player) == 0 && kind == 11) ||
                (fn_8023ECF0(original) == 1 && kind == 12) ||
                (fn_8023ECF0(original) == 2 && kind == 13) ||
                (fn_8023ECF0(original) == 3 && kind == 14)) no = yes;
        } break;
    case 15: if (!IsPlayerCarrying(original)) no = yes; break;
    }
    return no;
}

#pragma push
#pragma opt_lifetimes on
extern "C" u32 fn_80383EB0(s32 p, s32 entry) {
    s8 op;
    s8* cmd;
    u32 result;
    s32 shift;
    s32 handle;
    u8 kind;
    struct Index { u32 value; } linked;

    linked.value = ResolveLinkedPlayerIndex(p);
    int player = resolvePlayer(p);

    shift = player * 2;
    p = entry;
    while (true) {
        Inf1* inf = &gMsgMgr->p8->inf;
        cmd = (s8*)inf + inf->size + inf->entries[p].offset + 8;
        op = 0;
        if (cmd[0] == 0x1a && cmd[2] == 2) {
            switch (cmd[4]) {
            case 7: case 16: case 23: case 24: case 29: case 32:
            case 33: case 35: case 42: case 44: case 48: case 51:
                op = cmd[4]; break;
            default: goto invalid;
            }
        } else {
        invalid:
            cmd = 0;
        }
        if (cmd == 0) break;
        switch (op) {
        case 7: {
            s32 yes = *(s32*)(cmd + 6), no = *(s32*)(cmd + 10);
            if (isRoomSwitchSet(GetAreaManager(), cmd[5])) p = yes; else p = no;
            break;
        }
        case 16: {
            kind = cmd[5];
            s32 yes = *(s32*)(cmd + 6);
            u32 consume = ((u8*)cmd)[14];
            s32 no = *(s32*)(cmd + 10);

            switch (kind) {
            case 0: case 1: case 2: case 16:
                if (GetPlayerCarriedType(linked.value) == 'KEY0') {
                    handle = GetPlayerCarriedHandle(linked.value);
                    s32 k = *(s32*)((u8*)ActorPool_GetByHandle(GetActorPool(), handle) + 0x280);
                    if ((k == 0 && kind == 0) || (k == 1 && kind == 1) || (k == 2 && kind == 2) || (k == 9 && kind == 16)) {
                        no = yes; if (consume) fn_8023EE28(linked.value);
                    }
                } break;
            case 3: if (GetPlayerCarriedType(linked.value) == 'BORD') { no = yes; if (consume) fn_8023EE28(linked.value); } break;
            case 4: if (GetPlayerCarriedType(linked.value) == 'STON') { no = yes; if (consume) fn_8023EE28(linked.value); } break;
            case 5: if (GetPlayerCarriedType(linked.value) == 'HBMB') { no = yes; if (consume) fn_8023EE28(linked.value); } break;
            case 6: if (GetPlayerCarriedType(linked.value) == 'NIWA') { no = yes; if (consume) fn_8023EE28(linked.value); } break;
            case 7: if (GetPlayerCarriedType(linked.value) == 'GRAS') { no = yes; if (consume) fn_8023EE28(linked.value); } break;
            case 8: case 9: case 10:
                if (GetPlayerCarriedType(linked.value) == 'TUBO') {
                    handle = GetPlayerCarriedHandle(linked.value);
                    u32 k = (*(u32*)((u8*)ActorPool_GetByHandle(GetActorPool(), handle) + 0x90) >> 7) & 31;
                    if ((k == 0 && kind == 10) || (k == 1 && kind == 8) || (k == 2 && kind == 9)) {
                        no = yes; if (consume) fn_8023EE28(linked.value);
                    }
                } break;
            case 11: case 12: case 13: case 14:
                if (GetPlayerCarriedType(linked.value) == 'PLAY') {
                    if ((fn_8023ECF0(player) == 0 && kind == 11) ||
                        (fn_8023ECF0(linked.value) == 1 && kind == 12) ||
                        (fn_8023ECF0(linked.value) == 2 && kind == 13) ||
                        (fn_8023ECF0(linked.value) == 3 && kind == 14)) no = yes;
                } break;
            case 15: if (!IsPlayerCarrying(linked.value)) no = yes; break;
            }
            p = no; break;
        }
        case 23: {
            u32 i;
            u32 n = (u8)cmd[5];
            u32* seed = (u32*)((u8*)gGameContext + GAME_RNG_SEED);
            *seed = *seed * 0x19660d + 0x3c6ef35f;
            union { u32 u; f32 f; } random;
            random.u = (*seed >> 9) | 0x3f800000;
            s32 v = (s32)(n * (random.f - lbl_805430C4)) + 1;
            if (v > (s32)n) v = n;
            Inf1* table = &gMsgMgr->p8->inf;
            u32 wanted = table->entries[p].id + v;

            for (i = 0; i < table->count; i++) {
                if (table->entries[i].id == wanted) { result = i; break; }
            }
            if (i >= table->count) result = 0x12b;
            p = result;
            break;
        }
        case 24: {
            s32 a = *(s32*)(cmd + 5), b = *(s32*)(cmd + 9);
            s32 c = *(s32*)(cmd + 13), d = *(s32*)(cmd + 17);
            switch (Game_CountActivePlayers(gGameContext)) {
            case 1: p = a; break; case 2: p = b; break;
            case 3: p = c; break; case 4: p = d; break;
            } break;
        }
        case 29: {
            s32 threshold = *(s32*)(cmd + 5);
            s32 yes = *(s32*)(cmd + 9), no = *(s32*)(cmd + 13);
            if (fn_80236100(player) >= threshold) p = yes; else p = no;
            break;
        }
        case 32: {
            s32 a = *(s32*)(cmd + 5), b = *(s32*)(cmd + 9);
            s32 c = *(s32*)(cmd + 13), d = *(s32*)(cmd + 17);
            switch (player) {
            case 0: p = a; break; case 1: p = b; break;
            case 2: p = c; break; case 3: p = d; break;
            } break;
        }
        case 33: {
            s32 fallback;
            s32 room; s32 bit; s32 yes;
            int set;
            yes = *(s32*)(cmd + 5);
            fallback = *(s32*)(cmd + 9);
            room = *(s32*)(gGameSharedState + SHARED_STAGE);
            bit = *(s32*)(gGameSharedState + SHARED_STAGE_PART);
            if (room < 0 || room > 7) set = 0;
            else if (bit < 0 || bit > 3) set = 0;
            else set = (*(u32*)(gSaveSlots + *(s32*)(gSaveSlots + 0x10) * 0xc8 + 0x28) & (1 << (room * 4 + bit))) != 0;
            if (set) p = yes; else p = fallback;
            break;
        }
        case 35: {
            s32 yes, no;
            u8 which;
            u32 index = (u8)cmd[5];
            u16 bit = *(u16*)(cmd + 6);
            yes = *(s32*)(cmd + 8);
            no = *(s32*)(cmd + 12);
            if (index >= 1 && index <= 4) which = index - 1;
            else which = player;
            if (fn_802D7E5C(GetAreaManager(), which, bit)) p = yes; else p = no;
            break;
        }
        case 42: {
            s32 yes = *(s32*)(cmd + 5), no = *(s32*)(cmd + 9);
            if ((*(u8*)((u8*)gGameContext + 0x83) >> shift & 3) == 2u) p = yes;
            else p = no;
            break;
        }
        case 44: {
            s32 yes = *(s32*)(cmd + 5), no = *(s32*)(cmd + 9);
            if (GetPlayerFormation(player) != 4) p = yes; else p = no; break;
        }
        case 48: {
            s32 yes = *(s32*)(cmd + 5), no = *(s32*)(cmd + 9);
            if (fn_802373EC(player) == 1) p = yes; else p = no; break;
        }
        case 51: continue;
        }
    }
    return p;
}
#pragma pop
extern "C" void fn_8038911C(s32 p, s32 v) {
    s32 i = resolvePlayer(p);
    if (v > 99999) {
        v = 99999;
    }
    *(s32*)((u8*)gMsgMgr->sub[i] + 0x38) = v;
}

extern "C" void fn_80389254(s32 p, s32 v) {
    s32 i = resolvePlayer(p);
    if (v > 99999) {
        v = 99999;
    }
    *(s32*)((u8*)gMsgMgr->sub[i] + 0x34) = v;
}

extern "C" void fn_803894BC(s32 p, s32 v) {
    s32 i = resolvePlayer(p);
    if (v > 9) {
        v = 9;
    }
    *(s16*)((u8*)gMsgMgr->sub[i] + 0x3c) = v;
}


struct Vec2f { f32 x, y, z; };

extern u8 gMenuSettings[];
extern void* gHud;
extern "C" void fn_8043DF8C(void* p, f32 x, f32 y);
struct SubFlags { u16 pad : 9; u16 big : 1; u16 rest : 6; };
#define POS(i) (((Vec2f*)((u8*)gMsgMgr + MSG_MGR_POS))[i])
extern "C" void fn_8037EB4C() {
    struct Local {
        static inline void draw(s32 i) {
            f32 h;
            f32 w;
            f32 s;
            u8* q;
            u8* sub;
            sub = *(u8**)((u8*)gMsgMgr + MSG_MGR_SUB + i * 4);
            s = lbl_805430C4;
            if ((*(u16*)(sub + 0x28) >> 6) & 1) {
                s = *(f32*)(gMenuSettings + 0x38);
            }
            q = *(u8**)(sub + 0x48);
            w = s * *(f32*)(q + 0xb8);
            h = s * *(f32*)(q + 0xbc);
            if (sub[0x24]) {
                fn_8043DF8C(gHud, POS(i).x - 0.5f * w, POS(i).y - 0.5f * h);
                fn_8043DF8C(gHud, POS(i).x - -(0.5f * w), POS(i).y - 0.5f * h);
                fn_8043DF8C(gHud, POS(i).x - 0.5f * w, POS(i).y - -(0.5f * h));
                fn_8043DF8C(gHud, POS(i).x - -(0.5f * w), POS(i).y - -(0.5f * h));
            }
        }
    };
    for (s32 i = 0; i < 4; i++) {
        Local::draw(i);
    }
}


extern "C" u8 fn_802308E0(s32 p);
extern "C" u8 Player_IsEnabled(s32 p);
extern "C" u8 fn_802300EC(s32 p);
extern "C" void fn_80230AD4(s32 p);
extern "C" u8 fn_8037EC98(s32 p, u16 flags) {
    s32 i = resolvePlayer(p);
    if ((flags & 4) || (flags & 2)) {
        return 1;
    }
    if (gGameContext->b7e == 1) {
        return fn_802308E0(i);
    }
    s32 list[4];
    s32 n = 0;
    s32 ok = 0;
    for (s32 j = 0; j < 4; j++) {
        list[j] = -1;
        if (Player_IsEnabled(j) == 1) {
            list[j] = j;
            n++;
        }
    }
    for (s32 j = 0; j < 4; j++) {
        if (list[j] >= 0 && fn_802300EC(list[j]) == 1) {
            ok++;
        }
    }
    if (n != ok) {
        return 0;
    }
    for (s32 j = 0; j < 4; j++) {
        if (list[j] >= 0) {
            fn_80230AD4(list[j]);
        }
    }
    return 1;
}


static inline s32 resolvePlayerConst(const int p) {
    if(isShared()) {
        const int r=GetLinkedOrOwnPlayerIndex(p);
        if(r>=0 && r<4) return r;
    }
    return p;
}

extern "C" u8 Talk_PollMessageDone(s32 p);
extern "C" u8 Talk_TryCloseMessageWindow(s32 p);
extern "C" u8 Talk_TryEndInteraction(s32 p, s32 q);
static inline u8 isActive(s32 p) {
    s32 i = resolvePlayer(p);
    return *((u8*)gMsgMgr->sub[i] + 0x24);
}

// Inactive slots are finished immediately. Active ones must finish the message and release the interaction.
extern "C" u8 Talk_IsFinished(s32 player, s32 actorHandle) {
    s32 slot = resolvePlayer(player);
    if (!isActive(slot)) {
        return 1;
    }
    if (Talk_PollMessageDone(player)) {
        return Talk_TryEndInteraction(player, actorHandle);
    }
    return 0;
}

// Inactive slots are already finished. Otherwise, try to close the window once the message ends.
extern "C" u8 Talk_TryFinish(s32 player) {
    s32 slot = resolvePlayer(player);
    if (!isActive(slot)) {
        return 1;
    }
    if (Talk_PollMessageDone(player)) {
        return Talk_TryCloseMessageWindow(player);
    }
    return 0;
}


extern f32 lbl_805430D0;
extern "C" f32 FormatMessageAndMeasure(char* out, u32 id, int num, char* out2, char* out3);
// Shows a line of text over the screen, unless one is already up (returns 0 then).
// With `scrollFrames` set, the text crosses the screen from right to left in that many frames;
// with 0 it stays centred on `x` until a player of `dismissPlayerMask` dismisses it.
extern "C" u8 MsgMgr_ShowBanner(u32 messageIndex, s32 scrollFrames, u8 dismissPlayerMask, const JUtility::TColor* __restrict color, f32 x, f32 y, f32 fontWidth, f32 fontHeight) {
    if (!gMsgMgr->be4) {
        if (gMsgMgr->w3c != messageIndex) {
            gMsgMgr->w3c = messageIndex;
            char* text = ((J2DTextBox*)gMsgMgr->p4)->getStringPtr();
            gMsgMgr->f6c = FormatMessageAndMeasure(text, gMsgMgr->w3c, 0, 0, 0);
        }
        f32 scale = fontWidth / 20.0f;
        f32 textWidth = gMsgMgr->f6c * scale;
        f32 scrollDistance = textWidth + (s32)JUTVideo::getManager()->getFbWidth();
        J2DTextBox::TFontSize fontSize(fontWidth, fontHeight);
        ((J2DTextBox*)gMsgMgr->p4)->setFontSize(fontSize);
        ((J2DTextBox*)gMsgMgr->p4)->setFontColor(*color, *color);
        gMsgMgr->w7c = scrollFrames;
        if (gMsgMgr->w7c == 0) {
            gMsgMgr->f70 = x - gMsgMgr->f6c * scale / 2.0f;
            gMsgMgr->f78 = 0.0f;
        } else {
            gMsgMgr->f70 = (s32)JUTVideo::getManager()->getFbWidth();
            gMsgMgr->f78 = scrollDistance / gMsgMgr->w7c;
        }
        gMsgMgr->f74 = y - fontHeight / 2.0f;
        gMsgMgr->be5 = dismissPlayerMask;
        gMsgMgr->be4 = 1;
        return 1;
    }
    return 0;
}

#pragma opt_lifetimes off
extern "C" f32 fn_8037F580(u8 type, s32 num, char* out, s32* len, f32 scale) {
    s32 w;
    f32 acc = lbl_805430C8;
    switch(type) {
    case 1:
        out[*len] = (char)0xa0;
        w = fn_8037F580_getw(out, len);
        acc = scale * (f32)(s32)w + acc;
        ++*len;
        out[*len] = 'F';
        w = fn_8037F580_getw(out, len);
        acc = scale * (f32)(s32)w + acc;
        ++*len;
        out[*len] = 'o';
        w = fn_8037F580_getw(out, len);
        acc = scale * (f32)(s32)w + acc;
        ++*len;
        out[*len] = 'r';
        w = fn_8037F580_getw(out, len);
        acc = scale * (f32)(s32)w + acc;
        ++*len;
        out[*len] = 'c';
        w = fn_8037F580_getw(out, len);
        acc = scale * (f32)(s32)w + acc;
        ++*len;
        out[*len] = 'e';
        w = fn_8037F580_getw(out, len);
        acc = scale * (f32)(s32)w + acc;
        ++*len;
        out[*len] = (char)0xa0;
        w = fn_8037F580_getw(out, len);
        acc = scale * (f32)(s32)w + acc;
        ++*len;
        out[*len] = 'G';
        w = fn_8037F580_getw(out, len);
        acc = scale * (f32)(s32)w + acc;
        ++*len;
        out[*len] = 'e';
        w = fn_8037F580_getw(out, len);
        acc = scale * (f32)(s32)w + acc;
        ++*len;
        out[*len] = 'm';
        w = fn_8037F580_getw(out, len);
        acc = scale * (f32)(s32)w + acc;
        ++*len;
        if(num!=1) {
            out[*len] = 's';
            w = fn_8037F580_getw(out, len);
            acc = scale * (f32)(s32)w + acc;
        ++*len;
        }
        break;
    case 2:
        out[*len] = (char)0xa0;
        w = fn_8037F580_getw(out, len);
        acc = scale * (f32)(s32)w + acc;
        ++*len;
        out[*len] = 'C';
        w = fn_8037F580_getw(out, len);
        acc = scale * (f32)(s32)w + acc;
        ++*len;
        out[*len] = 'u';
        w = fn_8037F580_getw(out, len);
        acc = scale * (f32)(s32)w + acc;
        ++*len;
        out[*len] = 'c';
        w = fn_8037F580_getw(out, len);
        acc = scale * (f32)(s32)w + acc;
        ++*len;
        out[*len] = 'c';
        w = fn_8037F580_getw(out, len);
        acc = scale * (f32)(s32)w + acc;
        ++*len;
        out[*len] = 'o';
        w = fn_8037F580_getw(out, len);
        acc = scale * (f32)(s32)w + acc;
        ++*len;
        if(num!=1) {
            out[*len] = 's';
            w = fn_8037F580_getw(out, len);
            acc = scale * (f32)(s32)w + acc;
        ++*len;
        }
        break;
    case 3:
        out[*len] = (char)0xa0;
        w = fn_8037F580_getw(out, len);
        acc = scale * (f32)(s32)w + acc;
        ++*len;
        out[*len] = 'b';
        w = fn_8037F580_getw(out, len);
        acc = scale * (f32)(s32)w + acc;
        ++*len;
        out[*len] = 'a';
        w = fn_8037F580_getw(out, len);
        acc = scale * (f32)(s32)w + acc;
        ++*len;
        out[*len] = 'd';
        w = fn_8037F580_getw(out, len);
        acc = scale * (f32)(s32)w + acc;
        ++*len;
        out[*len] = 'd';
        w = fn_8037F580_getw(out, len);
        acc = scale * (f32)(s32)w + acc;
        ++*len;
        if(num==1) {
            out[*len] = 'y';
            w = fn_8037F580_getw(out, len);
            acc = scale * (f32)(s32)w + acc;
        ++*len;
        } else {
            out[*len] = 'i';
            w = fn_8037F580_getw(out,len);
            acc = scale * (f32)(s32)w + acc;
        ++*len;
        out[*len] = 'e';
            w = fn_8037F580_getw(out,len);
            acc = scale * (f32)(s32)w + acc;
        ++*len;
        out[*len] = 's';
            w = fn_8037F580_getw(out,len);
            acc = scale * (f32)(s32)w + acc;
        ++*len;
        }
        break;
    case 4:
        out[*len] = (char)0xa0;
        w = fn_8037F580_getw(out, len);
        acc = scale * (f32)(s32)w + acc;
        ++*len;
        out[*len] = 't';
        w = fn_8037F580_getw(out, len);
        acc = scale * (f32)(s32)w + acc;
        ++*len;
        out[*len] = 'i';
        w = fn_8037F580_getw(out, len);
        acc = scale * (f32)(s32)w + acc;
        ++*len;
        out[*len] = 'm';
        w = fn_8037F580_getw(out, len);
        acc = scale * (f32)(s32)w + acc;
        ++*len;
        out[*len] = 'e';
        w = fn_8037F580_getw(out, len);
        acc = scale * (f32)(s32)w + acc;
        ++*len;
        if(num!=1) {
            out[*len] = 's';
            w = fn_8037F580_getw(out, len);
            acc = scale * (f32)(s32)w + acc;
        ++*len;
        }
        break;
    case 5:
        out[*len] = (char)0xa0;
        w = fn_8037F580_getw(out, len);
        acc = scale * (f32)(s32)w + acc;
        ++*len;
        out[*len] = 's';
        w = fn_8037F580_getw(out, len);
        acc = scale * (f32)(s32)w + acc;
        ++*len;
        out[*len] = 'y';
        w = fn_8037F580_getw(out, len);
        acc = scale * (f32)(s32)w + acc;
        ++*len;
        out[*len] = 's';
        w = fn_8037F580_getw(out, len);
        acc = scale * (f32)(s32)w + acc;
        ++*len;
        out[*len] = 't';
        w = fn_8037F580_getw(out, len);
        acc = scale * (f32)(s32)w + acc;
        ++*len;
        out[*len] = 'e';
        w = fn_8037F580_getw(out, len);
        acc = scale * (f32)(s32)w + acc;
        ++*len;
        out[*len] = 'm';
        w = fn_8037F580_getw(out, len);
        acc = scale * (f32)(s32)w + acc;
        ++*len;
        if(num!=1) {
            out[*len] = 's';
            w = fn_8037F580_getw(out, len);
            acc = scale * (f32)(s32)w + acc;
        ++*len;
        }
        break;
    case 6:
        out[*len] = (char)0xa0;
        w = fn_8037F580_getw(out, len);
        acc = scale * (f32)(s32)w + acc;
        ++*len;
        out[*len] = 't';
        w = fn_8037F580_getw(out, len);
        acc = scale * (f32)(s32)w + acc;
        ++*len;
        out[*len] = 'h';
        w = fn_8037F580_getw(out, len);
        acc = scale * (f32)(s32)w + acc;
        ++*len;
        out[*len] = 'i';
        w = fn_8037F580_getw(out, len);
        acc = scale * (f32)(s32)w + acc;
        ++*len;
        out[*len] = 'e';
        w = fn_8037F580_getw(out, len);
        acc = scale * (f32)(s32)w + acc;
        ++*len;
        if(num==1) {
            out[*len] = 'f';
            w = fn_8037F580_getw(out, len);
            acc = scale * (f32)(s32)w + acc;
        ++*len;
        } else {
            out[*len] = 'v';
            w = fn_8037F580_getw(out,len);
            acc = scale * (f32)(s32)w + acc;
        ++*len;
        out[*len] = 'e';
            w = fn_8037F580_getw(out,len);
            acc = scale * (f32)(s32)w + acc;
        ++*len;
        out[*len] = 's';
            w = fn_8037F580_getw(out,len);
            acc = scale * (f32)(s32)w + acc;
        ++*len;
        }
        break;
    case 7:
        out[*len] = (char)0xa0;
        w = fn_8037F580_getw(out, len);
        acc = scale * (f32)(s32)w + acc;
        ++*len;
        out[*len] = 'm';
        w = fn_8037F580_getw(out, len);
        acc = scale * (f32)(s32)w + acc;
        ++*len;
        out[*len] = 'o';
        w = fn_8037F580_getw(out, len);
        acc = scale * (f32)(s32)w + acc;
        ++*len;
        out[*len] = 'l';
        w = fn_8037F580_getw(out, len);
        acc = scale * (f32)(s32)w + acc;
        ++*len;
        out[*len] = 'e';
        w = fn_8037F580_getw(out, len);
        acc = scale * (f32)(s32)w + acc;
        ++*len;
        if(num!=1) {
            out[*len] = 's';
            w = fn_8037F580_getw(out, len);
            acc = scale * (f32)(s32)w + acc;
        ++*len;
        }
        break;
    case 8:
        out[*len] = (char)0xa0;
        w = fn_8037F580_getw(out, len);
        acc = scale * (f32)(s32)w + acc;
        ++*len;
        out[*len] = 'r';
        w = fn_8037F580_getw(out, len);
        acc = scale * (f32)(s32)w + acc;
        ++*len;
        out[*len] = 'e';
        w = fn_8037F580_getw(out, len);
        acc = scale * (f32)(s32)w + acc;
        ++*len;
        out[*len] = 't';
        w = fn_8037F580_getw(out, len);
        acc = scale * (f32)(s32)w + acc;
        ++*len;
        out[*len] = 'u';
        w = fn_8037F580_getw(out, len);
        acc = scale * (f32)(s32)w + acc;
        ++*len;
        out[*len] = 'r';
        w = fn_8037F580_getw(out, len);
        acc = scale * (f32)(s32)w + acc;
        ++*len;
        out[*len] = 'n';
        w = fn_8037F580_getw(out, len);
        acc = scale * (f32)(s32)w + acc;
        ++*len;
        if(num!=1) {
            out[*len] = 's';
            w = fn_8037F580_getw(out, len);
            acc = scale * (f32)(s32)w + acc;
        ++*len;
        }
        break;
    case 9:
        out[*len] = (char)0xa0;
        w = fn_8037F580_getw(out, len);
        acc = scale * (f32)(s32)w + acc;
        ++*len;
        out[*len] = 'F';
        w = fn_8037F580_getw(out, len);
        acc = scale * (f32)(s32)w + acc;
        ++*len;
        out[*len] = 'o';
        w = fn_8037F580_getw(out, len);
        acc = scale * (f32)(s32)w + acc;
        ++*len;
        out[*len] = 'r';
        w = fn_8037F580_getw(out, len);
        acc = scale * (f32)(s32)w + acc;
        ++*len;
        out[*len] = 'c';
        w = fn_8037F580_getw(out, len);
        acc = scale * (f32)(s32)w + acc;
        ++*len;
        out[*len] = 'e';
        w = fn_8037F580_getw(out, len);
        acc = scale * (f32)(s32)w + acc;
        ++*len;
        out[*len] = (char)0xa0;
        w = fn_8037F580_getw(out, len);
        acc = scale * (f32)(s32)w + acc;
        ++*len;
        out[*len] = 'F';
        w = fn_8037F580_getw(out, len);
        acc = scale * (f32)(s32)w + acc;
        ++*len;
        out[*len] = 'a';
        w = fn_8037F580_getw(out, len);
        acc = scale * (f32)(s32)w + acc;
        ++*len;
        out[*len] = 'i';
        w = fn_8037F580_getw(out, len);
        acc = scale * (f32)(s32)w + acc;
        ++*len;
        out[*len] = 'r';
        w = fn_8037F580_getw(out, len);
        acc = scale * (f32)(s32)w + acc;
        ++*len;
        if(num==1) {
            out[*len] = 'y';
            w = fn_8037F580_getw(out, len);
            acc = scale * (f32)(s32)w + acc;
        ++*len;
        } else {
            out[*len] = 'i';
            w = fn_8037F580_getw(out,len);
            acc = scale * (f32)(s32)w + acc;
        ++*len;
        out[*len] = 'e';
            w = fn_8037F580_getw(out,len);
            acc = scale * (f32)(s32)w + acc;
        ++*len;
        out[*len] = 's';
            w = fn_8037F580_getw(out,len);
            acc = scale * (f32)(s32)w + acc;
        ++*len;
        }
        break;
    default:
        break;
    }
    return acc;
}
#pragma opt_lifetimes reset
extern "C" f32 fn_80381560(u8 type, s32 num, f32 scale)
{
    f32 acc = lbl_805430C8;
    switch (type) {
    case 1:
        acc = scale * (f32)fn_80381560_getw(0xa0) + acc;
        acc = scale * (f32)fn_80381560_getw('F') + acc;
        acc = scale * (f32)fn_80381560_getw('o') + acc;
        acc = scale * (f32)fn_80381560_getw('r') + acc;
        acc = scale * (f32)fn_80381560_getw('c') + acc;
        acc = scale * (f32)fn_80381560_getw('e') + acc;
        acc = scale * (f32)fn_80381560_getw(0xa0) + acc;
        acc = scale * (f32)fn_80381560_getw('G') + acc;
        acc = scale * (f32)fn_80381560_getw('e') + acc;
        acc = scale * (f32)fn_80381560_getw('m') + acc;
        if (num != 1) {
            acc = scale * (f32)fn_80381560_getw('s') + acc;
        }
        break;
    case 2:
        acc = scale * (f32)fn_80381560_getw(0xa0) + acc;
        acc = scale * (f32)fn_80381560_getw('C') + acc;
        acc = scale * (f32)fn_80381560_getw('u') + acc;
        acc = scale * (f32)fn_80381560_getw('c') + acc;
        acc = scale * (f32)fn_80381560_getw('c') + acc;
        acc = scale * (f32)fn_80381560_getw('o') + acc;
        if (num != 1) {
            acc = scale * (f32)fn_80381560_getw('s') + acc;
        }
        break;
    case 3:
        acc = scale * (f32)fn_80381560_getw(0xa0) + acc;
        acc = scale * (f32)fn_80381560_getw('b') + acc;
        acc = scale * (f32)fn_80381560_getw('a') + acc;
        acc = scale * (f32)fn_80381560_getw('d') + acc;
        acc = scale * (f32)fn_80381560_getw('d') + acc;
        if (num == 1) {
            acc = scale * (f32)fn_80381560_getw('y') + acc;
        } else {
            acc = scale * (f32)fn_80381560_getw('i') + acc;
            acc = scale * (f32)fn_80381560_getw('e') + acc;
            acc = scale * (f32)fn_80381560_getw('s') + acc;
        }
        break;
    case 4:
        acc = scale * (f32)fn_80381560_getw(0xa0) + acc;
        acc = scale * (f32)fn_80381560_getw('t') + acc;
        acc = scale * (f32)fn_80381560_getw('i') + acc;
        acc = scale * (f32)fn_80381560_getw('m') + acc;
        acc = scale * (f32)fn_80381560_getw('e') + acc;
        if (num != 1) {
            acc = scale * (f32)fn_80381560_getw('s') + acc;
        }
        break;
    case 5:
        acc = scale * (f32)fn_80381560_getw(0xa0) + acc;
        acc = scale * (f32)fn_80381560_getw('s') + acc;
        acc = scale * (f32)fn_80381560_getw('y') + acc;
        acc = scale * (f32)fn_80381560_getw('s') + acc;
        acc = scale * (f32)fn_80381560_getw('t') + acc;
        acc = scale * (f32)fn_80381560_getw('e') + acc;
        acc = scale * (f32)fn_80381560_getw('m') + acc;
        if (num != 1) {
            acc = scale * (f32)fn_80381560_getw('s') + acc;
        }
        break;
    case 6:
        acc = scale * (f32)fn_80381560_getw(0xa0) + acc;
        acc = scale * (f32)fn_80381560_getw('t') + acc;
        acc = scale * (f32)fn_80381560_getw('h') + acc;
        acc = scale * (f32)fn_80381560_getw('i') + acc;
        acc = scale * (f32)fn_80381560_getw('e') + acc;
        if (num == 1) {
            acc = scale * (f32)fn_80381560_getw('f') + acc;
        } else {
            acc = scale * (f32)fn_80381560_getw('v') + acc;
            acc = scale * (f32)fn_80381560_getw('e') + acc;
            acc = scale * (f32)fn_80381560_getw('s') + acc;
        }
        break;
    case 7:
        acc = scale * (f32)fn_80381560_getw(0xa0) + acc;
        acc = scale * (f32)fn_80381560_getw('m') + acc;
        acc = scale * (f32)fn_80381560_getw('o') + acc;
        acc = scale * (f32)fn_80381560_getw('l') + acc;
        acc = scale * (f32)fn_80381560_getw('e') + acc;
        if (num != 1) {
            acc = scale * (f32)fn_80381560_getw('s') + acc;
        }
        break;
    case 8:
        acc = scale * (f32)fn_80381560_getw(0xa0) + acc;
        acc = scale * (f32)fn_80381560_getw('r') + acc;
        acc = scale * (f32)fn_80381560_getw('e') + acc;
        acc = scale * (f32)fn_80381560_getw('t') + acc;
        acc = scale * (f32)fn_80381560_getw('u') + acc;
        acc = scale * (f32)fn_80381560_getw('r') + acc;
        acc = scale * (f32)fn_80381560_getw('n') + acc;
        if (num != 1) {
            acc = scale * (f32)fn_80381560_getw('s') + acc;
        }
        break;
    case 9:
        acc = scale * (f32)fn_80381560_getw(0xa0) + acc;
        acc = scale * (f32)fn_80381560_getw('F') + acc;
        acc = scale * (f32)fn_80381560_getw('o') + acc;
        acc = scale * (f32)fn_80381560_getw('r') + acc;
        acc = scale * (f32)fn_80381560_getw('c') + acc;
        acc = scale * (f32)fn_80381560_getw('e') + acc;
        acc = scale * (f32)fn_80381560_getw(0xa0) + acc;
        acc = scale * (f32)fn_80381560_getw('F') + acc;
        acc = scale * (f32)fn_80381560_getw('a') + acc;
        acc = scale * (f32)fn_80381560_getw('i') + acc;
        acc = scale * (f32)fn_80381560_getw('r') + acc;
        if (num == 1) {
            acc = scale * (f32)fn_80381560_getw('y') + acc;
        } else {
            acc = scale * (f32)fn_80381560_getw('i') + acc;
            acc = scale * (f32)fn_80381560_getw('e') + acc;
            acc = scale * (f32)fn_80381560_getw('s') + acc;
        }
        break;
    default:
        break;
    }
    return acc;
}

#pragma dont_inline on
#pragma opt_loop_invariants off
extern "C" f32 FormatChoiceMessage(char* out, u32 id, int num, char* out2, char* out3) {
    f32 lw[10];
    char padbuf[0x10];
    s32 len;
    char chunk[3];
    s32 row;
    s32 col;
    s32 i;
    f32 maxW = lbl_805430C8;
    f32 width = maxW;
    Inf1* inf = &gMsgMgr->p8->inf;
    i = 0;
    col = 1;
    char* data = (char*)inf + inf->size + inf->entries[id].offset + 8;
    u8 mode = 0;
    char c;

    len = 0;
    lw[0] = maxW;
    lw[1] = maxW;
    lw[2] = maxW;
    lw[3] = maxW;
    lw[4] = maxW;
    lw[5] = maxW;
    lw[6] = maxW;
    lw[7] = maxW;
    lw[8] = maxW;
    lw[9] = maxW;
    while ((c = data[i]) != 0) {
        if (c == '\n') {
            lw[col - 1] = width;
            if (width > maxW) {
                maxW = width;
            }
            width = lbl_805430C8;
            col++;
            i++;
        } else if (c == 0x1a) {
            if (data[i + 2] == 2) {
                char t = data[i + 4];
                if (t == 0 || t == 10 || t == 0x12 || t == 0x19) {
                } else if (t == 1 || t == 9 || t == 0x11 || t == 0x1a) {
                }
            } else if (data[i + 2] == 3) {
                int ch = num + '0';
                JUTFont::TWidth tw;
                (*(JUTFont**)((u8*)gMsgMgr + MSG_MGR_FONT))->getWidthEntry(ch, &tw);
                width += (s32)tw.w1;
                width += fn_80381560(data[i + 5], num, lbl_805430E8);
            }
            i += data[i + 1];
        } else {
            s32 code = c & 0xff;
            i++;
            if ((*(JUTFont**)((u8*)gMsgMgr + MSG_MGR_FONT))->isLeadByte(code)) {
                code <<= 8;
                code |= (u8)data[i++];
            }
            JUTFont::TWidth tw;
            (*(JUTFont**)((u8*)gMsgMgr + MSG_MGR_FONT))->getWidthEntry(code, &tw);
            width += (s32)tw.w1;
        }
    }
    lw[col - 1] = width;
    if (width > maxW) {
        maxW = width;
    }
    i = 0;
    len = 0;
    row = 1;
    width = lbl_805430C8;
    chunk[2] = 0;
    chunk[1] = 0;
    chunk[0] = 0;
    out[0] = 0;
    if (out2) {
        out2[0] = 0;
    }
    if (out3) {
        out3[0] = 0;
    }
    {
        s32 pad = (s32)((lbl_805430EC - lw[row - 1]) / 2.0f + 0.5f);
        if (pad > 0) {
            snprintf(padbuf, 0xf, "\x1b" "CR[%d]", pad);
            strcat(out, padbuf);
        }
    }
    while ((c = data[i]) != 0) {
        if (c == '\n') {
            chunk[0] = c;
            chunk[1] = 0;
            if (mode == 1 && out2) {
                strcat(out2, chunk);
            } else if (mode == 2 && out3) {
                strcat(out3, chunk);
            } else {
                strcat(out, chunk);
            }
            row++;
            i++;
            {
                s32 pad = (s32)((lbl_805430EC - lw[row - 1]) / 2.0f + 0.5f);
                if (pad > 0) {
                    snprintf(padbuf, 0xf, "\x1b" "CR[%d]", pad);
                    strcat(out, padbuf);
                }
            }
            width = lbl_805430C8;
        } else if (c == 0x1a) {
            if (data[i + 2] == 2) {
                char t = data[i + 4];
                if (t == 0 || t == 10 || t == 0x12 || t == 0x19) {
                    if (mode < 2) {
                        (&gMsgMgr->f5c)[mode] = width;
                        (&gMsgMgr->f64)[mode] = row - 1;
                        mode++;
                    }
                } else if (t == 1 || t == 9 || t == 0x11 || t == 0x1a) {
                    if (mode < 2) {
                        (&gMsgMgr->f5c)[mode] = width;
                        (&gMsgMgr->f64)[mode] = row - 1;
                        gMsgMgr->be6 = mode;
                        mode++;
                    }
                }
            } else if (data[i + 2] == 3) {
                int ch = num + '0';
                chunk[0] = ch;
                chunk[1] = 0;
                if (mode == 1 && out2) {
                    strcat(out2, chunk);
                } else if (mode == 2 && out3) {
                    strcat(out3, chunk);
                } else {
                    strcat(out, chunk);
                }
                JUTFont::TWidth tw;
                (*(JUTFont**)((u8*)gMsgMgr + MSG_MGR_FONT))->getWidthEntry(ch, &tw);
                width += (s32)tw.w1;
                width += fn_8037F580(data[i + 5], num, out, &len, lbl_805430E8);
            }
            i += data[i + 1];
        } else {
            s32 code = c & 0xff;
            if ((*(JUTFont**)((u8*)gMsgMgr + MSG_MGR_FONT))->isLeadByte(code)) {
                chunk[0] = data[i];
                code <<= 8;
                chunk[1] = data[i + 1];
                chunk[2] = 0;
                if (mode == 1 && out2) {
                    if (chunk[0] != ' ') {
                        strcat(out2, chunk);
                    }
                } else if (mode == 2 && out3) {
                    strcat(out3, chunk);
                } else {
                    strcat(out, chunk);
                }
                code |= (u8)data[i];
                i += 2;
            } else {
                chunk[0] = data[i];
                chunk[1] = 0;
                if (mode == 1 && out2) {
                    if (chunk[0] != ' ') {
                        strcat(out2, chunk);
                    }
                } else if (mode == 2 && out3) {
                    strcat(out3, chunk);
                } else {
                    strcat(out, chunk);
                }
                i++;
            }
            JUTFont::TWidth tw;
            (*(JUTFont**)((u8*)gMsgMgr + MSG_MGR_FONT))->getWidthEntry(code, &tw);
            width += (s32)tw.w1;
        }
    }
    chunk[0] = c;
    chunk[1] = 0;
    if (mode == 1 && out2) {
        strcat(out2, chunk);
    } else if (mode == 2 && out3) {
        strcat(out3, chunk);
    } else {
        strcat(out, chunk);
    }
    return maxW;
}
#pragma opt_loop_invariants reset
#pragma dont_inline reset
class ResLoader {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void* getRes(u32 type, const char* name);
};
struct GameStateRes {
    u8 pad[GAME_CONTEXT_OFFSET(0xa8)];
    ResLoader* loader;
};
class MsgSub {
public:
    MsgSub(s32 idx);
    u8 pad[0x5c];
};
class MsgMgr {
public:
    MsgMgr();
    virtual ~MsgMgr();
    J2DTextBox* mTextBox;               // 0x04
    void* mMsgData;                     // 0x08
    JGeometry::TVec3<f32> m0c[4];       // 0x0c
    s32 m3c;                            // 0x3c
    s32 m40;                            // 0x40
    s32 m44;                            // 0x44
    s32 m48;                            // 0x48
    s32 m4c[4];                         // 0x4c
    f32 m5c, m60, m64, m68, m6c, m70, m74, m78; // 0x5c
    s32 m7c;                            // 0x7c
    char mBuf[100];                     // 0x80
    u8 me4, me5, me6, me7, me8, me9, mea, meb, mec, med, mee; // 0xe4
    u8 padef[0x10c - 0xef];
    s32 m10c;                           // 0x10c
    s32 m110;                           // 0x110
#if defined(VERSION_G4SP01)
    PalMessageInfo mMessage;
#endif
    MsgSub* mSub[4];
    JGeometry::TVec3<f32> m124[4];      // 0x124
    JUTResFont* mFont;                  // 0x154
};

extern "C" char lbl_804755B0[];
extern "C" char lbl_804755C4[];
static inline JUTResFont* createResFont(const ResFONT* font) {
    return new JUTResFont(font, 0);
}
#pragma optimization_level 4
MsgMgr::MsgMgr() {
    gMsgMgr = (Mgr*)this;
    mFont = createResFont((ResFONT*)((GameStateRes*)gGameContext)->loader->getRes(0x3f3f3f3f, lbl_804755B0));
    mMsgData = ((GameStateRes*)gGameContext)->loader->getRes(0x3f3f3f3f, lbl_804755C4);
    for (s32 i = 0; i < 4; i++) {
        mSub[i] = new MsgSub(i);
        m0c[i].set(0.0f, 0.0f, 0.0f);
        m4c[i] = 0;
    }
    mec = 0;
    mBuf[0] = 0;
    m40 = -1;
    m3c = -1;
    m7c = 0;
    me5 = 0;
    m6c = m70 = m74 = m78 = 0.0f;
    me4 = 0;
    m5c = m60 = m64 = m68 = 0.0f;
    me6 = 0;
    me7 = 0;
    me8 = 0;
    m44 = 0;
    me9 = 0;
    m48 = 0;
    mea = 0;
    meb = 0;
    m10c = 0;
    med = 0;
    m110 = 0;
    mee = 0;
    mTextBox = new J2DTextBox(lbl_804755B0, mBuf, 100);
}
#pragma optimization_level reset

extern "C" void MsgSub_Update(void* p);
extern "C" s32 PlayerIndexToPadChannel(s32 i);
extern "C" void* Pad_GetTriggeredButtons(void* p, s32 id, s32 mask);
extern void* gPadState;
extern "C" void* GetAreaManager();
extern "C" u8 isRoomSwitchSet(void* p, u8 id);
extern "C" void setRoomSwitch(void* p, u8 id, s32 on, s32 v);
extern "C" s32 Game_CountActivePlayers(void* p);
extern u8 lbl_8053ACD8;
#pragma opt_lifetimes on
#pragma opt_propagation on
// Per-frame update of the message manager: updates each active player's message window,
// scrolls the banner text and closes it when its time runs out or a player it belongs to
// presses button 0x100, runs the timer that drives room switch bea, and clears the
// per-player flags of this frame.
extern "C" void MsgMgr_Update() {
    s32 i;
    s32 j;
    s32 k;
    u8 id;
    s32 n;
    gMsgMgr->be7 = 0;
    for (i = 0; i < 4; i++) {
        if (testBit(gGameContext->b82, i) == true) {
            *(s32*)((u8*)gMsgMgr->sub[i] + 0x18) = i;
            MsgSub_Update(gMsgMgr->sub[i]);
        }
    }
    if (gMsgMgr->be4) {
        if (gMsgMgr->w7c == 0) {
            for (j = 0; j < 4; j++) {
                if ((gMsgMgr->be5 & (1 << j)) && Pad_GetTriggeredButtons(gPadState, PlayerIndexToPadChannel(j), 0x100)) {
                    gMsgMgr->be4 = 0;
                }
            }
        } else {
            gMsgMgr->w7c--;
            gMsgMgr->f70 -= gMsgMgr->f78;
            if (gMsgMgr->w7c == 0) {
                gMsgMgr->be4 = false;
            }
            {
                for (k = 0; k < 4; k++) {
                    if ((gMsgMgr->be5 & (1 << k)) && Pad_GetTriggeredButtons(gPadState, PlayerIndexToPadChannel(k), 0x100)) {
                        gMsgMgr->be4 = 0;
                    }
                }
            }
        }
    }
    if (gMsgMgr->be9) {
        // counts frames (60 per second) up to 100 minutes
        if (gMsgMgr->be9 == 1 && gMsgMgr->w44 < 360000) {
            gMsgMgr->w44++;
        }
        Mgr* mgr = gMsgMgr;
        s32 frames = mgr->w44;
        s32 minutes = frames / 3600;
        s32 seconds = (frames / 60) % 60;
        if (seconds == 0) {
            seconds = 1;
        }
        if (seconds + minutes * 60 > mgr->w48) {
            if (mgr->beb) {
                if (!isRoomSwitchSet(GetAreaManager(), mgr->bea)) {
                    frames = gMsgMgr->bea;
                    setRoomSwitch(GetAreaManager(), frames, 1, 0xff);
                }
            } else {
                if (isRoomSwitchSet(GetAreaManager(), mgr->bea) == 1) {
                    frames = gMsgMgr->bea;
                    setRoomSwitch(GetAreaManager(), frames, 0, 0xff);
                }
            }
        }
    }
    if (gMsgMgr->bed) {
        for (n = 0; n < Game_CountActivePlayers(gGameContext); n++) {
            (&lbl_8053ACD8)[n] = 1;
        }
    }
    gMsgMgr->be8 = 0;
}
extern "C" u8 fn_8022FA80(s32 p);
extern "C" u8 Players_GetField_0x454(s32 p);
extern "C" u8 isSamePlayerGroup(s32 p, s32 q);
// Whether a message shown to everyone can be opened now, `opener` being the player who starts it.
// Every other active player must have a free message window, and that player's whole group must
// either be free to be held in place, or already be held when the message itself holds nobody
// (GBA_MESSAGE_REQUEST_FLAG_2, GBA_MESSAGE_REQUEST_PLAYERS_FREE, or message 0x265).
extern "C" u8 MsgMgr_AreOtherPlayersReady(s32 unusedManager, s32 opener, u32 messageIndex, u16 requestFlags) {
    enum { NOT_READY = 0, READY = 1, NOT_INVOLVED = 2 };
    u8 readiness[4];
    for (s32 player = 0; player < 4; player++) {
        readiness[player] = NOT_READY;
        if (player != opener && (gGameContext->b82 & (u8)(1 << player))) {
            if (!fn_8022FA80(player) && !isActive(player)) {
                if ((requestFlags & GBA_MESSAGE_REQUEST_PLAYERS_FREE) || (requestFlags & GBA_MESSAGE_REQUEST_FLAG_2) || messageIndex == 0x265) {
                    if (Players_GetField_0x454(player)) {
                        readiness[player] = READY;
                        for (s32 member = 0; member < 4; member++) {
                            if (isSamePlayerGroup(player, member) && !Players_GetField_0x454(member)) {
                                readiness[player] = NOT_READY;
                            }
                        }
                    }
                } else {
                    if (fn_802300EC(player)) {
                        readiness[player] = READY;
                        for (s32 member = 0; member < 4; member++) {
                            if (isSamePlayerGroup(player, member) && !fn_802300EC(member)) {
                                readiness[player] = NOT_READY;
                            }
                        }
                    }
                }
            }
        } else {
            readiness[player] = NOT_INVOLVED;
        }
    }
    if (readiness[0] && readiness[1] && readiness[2] && readiness[3]) {
        return 1;
    }
    return 0;
}


extern "C" u8 Players_EndInteractionWithActor(s32 p, s32 a);
extern "C" s32 GetPlayerFormation(s32 p);
extern "C" s32 ResolveLinkedPlayerIndex(s32 p);
extern "C" u8 Players_SetGroupHoldMode(s32 p, s32 a);
static inline void copyFlag(u8& out, u8 value) { out = value; }
static inline void resolveInto3(u32& out, s32 p) {
    if (isShared()) {
        s32 r = GetLinkedOrOwnPlayerIndex(p);
        if (r >= 0 && r < 4) {
            out = r;
            return;
        }
    }
    out = p;
}
static inline void resolveInto2(s32& out, s32 p) {
    if (isShared()) {
        s32 r = GetLinkedOrOwnPlayerIndex(p);
        if (r >= 0 && r < 4) {
            out = r;
            return;
        }
    }
    out = p;
}
#pragma push
#pragma opt_propagation off
extern "C" void MessageManager_CloseCompanionWindows(s32 unusedManager, s32 player, s32 actorHandle, u8 releasePlayers, u8 endInteraction) {
    // Close companion windows, routing interaction cleanup to the original or linked player.
    s32 originalPlayer;
    u8 shouldEndInteraction = 0, shouldRelease = 0;
    s32 handle = 0;
    s32 messageSlot;

    handle += actorHandle;
    shouldRelease += releasePlayers;
    shouldEndInteraction += endInteraction;
    originalPlayer = player;
    resolveInto2(messageSlot, player);
    for (player = 0; player < 4; player++) {
        if (isActive(player) == MESSAGE_WINDOW_COMPANION) {
            if (shouldEndInteraction) {
                if (player == messageSlot) {
                    Players_EndInteractionWithActor(originalPlayer, handle);
                } else if (GetPlayerFormation(player) == 4) {
                    Players_EndInteractionWithActor(ResolveLinkedPlayerIndex(player), handle);
                } else {
                    Players_EndInteractionWithActor(player, handle);
                }
            }
            if (shouldRelease) {
                Players_SetGroupHoldMode(player, 0);
            }
            ((MessageWindowPrefix*)gMsgMgr->sub[resolvePlayer(player)])->state = MESSAGE_WINDOW_IDLE;
        }
    }
}
#pragma pop
extern "C" u8 fn_80303750(s32 p);
extern "C" void MsgSub_TrySetMessageId(void* sub, u32 id, s32 z);
static inline void setActive(s32 p, u8 v) {
    s32 i = resolvePlayer(p);
    *((u8*)gMsgMgr->sub[i] + 0x24) = v;
}
// Opens the intro message when the player's GBA window is available.
extern "C" u8 fn_80389BF0(s32 playerIndex, u32 messageId) {
    s32 resolvedPlayer = resolvePlayer(playerIndex);
    if (!isActive(resolvedPlayer) && !fn_80303750(resolvedPlayer)) {
        MsgSub_TrySetMessageId(gMsgMgr->sub[resolvedPlayer], messageId, 0);
        setActive(resolvedPlayer, MESSAGE_WINDOW_START);
        *(u16*)((u8*)gMsgMgr->sub[resolvedPlayer] + 0x28) |= 0x1000;
        *(u16*)((u8*)gMsgMgr->sub[resolvedPlayer] + 0x28) |= GBA_MESSAGE_WINDOW_FLAG_80;
        *(u16*)((u8*)gMsgMgr->sub[resolvedPlayer] + 0x28) |= GBA_MESSAGE_WINDOW_FLAG_20;
        return 1;
    }
    return 0;
}


extern "C" u8 fn_8022C8EC(s32 p);
#pragma optimization_level 3
// Queue a GBA message for an eligible player, opening it immediately or on an A press.
extern "C" u8 fn_8038B8A8(s32 unusedManager, const s32 playerIndex, s32 requestPlayer, u32 messageId, u16 flags) {
    if (!isActive(playerIndex) && !fn_80303750(playerIndex) && fn_8022C8EC(playerIndex)) {
        if (flags & GBA_MESSAGE_IMMEDIATE_MASK) {
            MsgSub_TrySetMessageId(gMsgMgr->sub[playerIndex], messageId, 0);
            setActive(playerIndex, 1);
            if (flags & GBA_MESSAGE_REQUEST_FLAG_2) {
                *(u16*)((u8*)gMsgMgr->sub[playerIndex] + 0x28) |= GBA_MESSAGE_WINDOW_FLAG_80;
            } else {
                *(u16*)((u8*)gMsgMgr->sub[playerIndex] + 0x28) |= GBA_MESSAGE_WINDOW_DEFAULT;
            }
            if (flags & GBA_MESSAGE_REQUEST_FLAG_8) {
                *(u16*)((u8*)gMsgMgr->sub[playerIndex] + 0x28) |= GBA_MESSAGE_WINDOW_FLAG_10;
            } else if (flags & GBA_MESSAGE_REQUEST_FLAG_10) {
                *(u16*)((u8*)gMsgMgr->sub[playerIndex] + 0x28) |= GBA_MESSAGE_WINDOW_FLAG_20;
            }
            if (flags & GBA_MESSAGE_REQUEST_FLAG_100) {
                *(u16*)((u8*)gMsgMgr->sub[playerIndex] + 0x28) |= GBA_MESSAGE_WINDOW_FLAG_100;
            }
            return 1;
        }
        if (Pad_GetTriggeredButtons(gPadState, PlayerIndexToPadChannel(playerIndex), 0x100) && fn_8037EC98(requestPlayer, flags)) {
            MsgSub_TrySetMessageId(gMsgMgr->sub[playerIndex], messageId, 0);
            setActive(playerIndex, 1);
            return 1;
        }
    }
    return 0;
}
// Whether the message starts with a GBA hand-over command; the 0x2f form also hands the window to `who`.
static inline bool isGbaHandover(s8* e, s32 who) {
    if (e[0] == 0x1a && e[2] == 2 && e[4] == 0x1f) {
        return true;
    }
    if (e[0] == 0x1a && e[2] == 2 && e[4] == 0x2f && ((u8*)gMsgMgr)[0xed] == 0 &&
        Game_CountActivePlayers(gGameContext) >= 2 && GetPlayerRoom(ResolveLinkedPlayerIndex(who)) >= 8) {
        ((u8*)gMsgMgr)[0xed] = 1;
        *(s32*)((u8*)gMsgMgr + 0x110) = who;
        ((u8*)gMsgMgr)[0xee] = e[5];
        return true;
    }
    return false;
}
static inline bool isGbaHandoverMsg(s32 p, s32 id) {
    s8* e;
    s32 who = resolvePlayer(p);
    Inf1* inf = &gMsgMgr->p8->inf;
    e = (s8*)inf + inf->size + inf->entries[id].offset + 8;
    return isGbaHandover(e, who);
}
extern "C" u8 fn_8038BD08(s32 a, s32 id, s32 room, const JGeometry::TVec3<f32>* pos, s32 flags) {
    typedef u8 (*TvFn)(s32, s32, s32, u32, JGeometry::TVec3<f32>*, s32);
    typedef u8 (*CheckFn)(s32, s32, u32, s32);
    typedef u8 (*TailFn)(s32, s32, s32, u32, s32);
    u16 flags16;
    s32 q;
    s8* e;
    f32 out[3];
    f32 in[2];
    bool ok;
    s32 p = resolvePlayer(a);
    if (!gGameContext->b7f && !(flags & 0x2000)) {
        return 0;
    }
    id = fn_80383EB0(p, id);
    flags16 = flags;
    if (!(flags & 0x20)) {
        if (fn_802D46D8(GetAreaManager(), p, id, 0) == 1) {
            return 0;
        }
    } else if (fn_802D46D8(GetAreaManager(), p, id, 0) == 1) {
        q = resolvePlayer(p);
        Inf1* inf = &gMsgMgr->p8->inf;
        e = (s8*)inf + inf->size + inf->entries[id].offset + 8;
        s32 next = id;
        if (e[0] == 0x1a && e[2] == 2 && e[4] == 5) {
            next = *(s32*)(e + 5);
        }
        id = fn_80383EB0(q, next);
    }
    if (gGameContext->b7e == 0 || (flags16 & 0x40)) {
        if (room < 8) {
            JGeometry::TVec3<f32> v;
            v = *pos;
            return ((TvFn)MessageWindow_TryOpenSub)((s32)gMsgMgr, p, a, id, &v, flags);
        }
        if (!fn_8022C8EC(0)) {
            in[0] = lbl_805430F8;
            in[1] = lbl_805430FC;
            fn_8030C4A0(*(u8**)(gGraphicsMgr + 0x24), in, 1, out);
            JGeometry::TVec3<f32> v(*(Vec*)out);
            return ((TvFn)MessageWindow_TryOpenSub)((s32)gMsgMgr, p, a, id, &v, flags);
        }
        if (!fn_80303750(resolvePlayer(p))) {
            ok = false;
        } else if (fn_8037E4BC()) {
            ok = false;
        } else {
            ok = true;
        }
        if (ok) {
            JGeometry::TVec3<f32> v;
            v = *pos;
            return ((TvFn)MessageWindow_TryOpenSub)((s32)gMsgMgr, p, a, id, &v, flags);
        }
        return ((TailFn)fn_8038B8A8)((s32)gMsgMgr, p, a, id, flags);
    }
    if (isGbaHandoverMsg(p, id)) {
        if (((CheckFn)MsgMgr_AreOtherPlayersReady)((s32)gMsgMgr, p, id, flags)) {
            JGeometry::TVec3<f32> v;
            v = *pos;
            if (((TvFn)MessageWindow_TryOpenSub)((s32)gMsgMgr, p, a, id, &v, flags)) {
                return 1;
            }
        }
    } else {
        if (!fn_80303750(resolvePlayer(p))) {
            ok = false;
        } else if (fn_8037E4BC()) {
            ok = false;
        } else {
            ok = true;
        }
        if (ok) {
            JGeometry::TVec3<f32> v;
            v = *pos;
            return ((TvFn)MessageWindow_TryOpenSub)((s32)gMsgMgr, p, a, id, &v, flags);
        }
        return ((TailFn)fn_8038B8A8)((s32)gMsgMgr, p, a, id, flags);
    }
    return 0;
}

struct Vec3Raw { f32 x, y, z; };
extern void* gSoundMgr;
extern "C" void PlayMenuSound(void* p, s32 a, s32 b);
static inline s32 resolved(s32 p) { return resolvePlayer(p); }
#define SUBFLAGS(p) (*(u16*)((u8*)gMsgMgr->sub[p] + 0x28))
static inline void setSubFlag(s32 p, u16 bit) { SUBFLAGS(p) |= bit; }
static inline u8* getSub(s32 p) { return (u8*)gMsgMgr->sub[p]; }
// The same window through the byte offset of its slot in MsgMgr::sub.
static inline u8* subAt(s32 offset) {
    u32 mgr = 0;
    mgr += (u32)gMsgMgr + offset;
    return (u8*)((Mgr*)mgr)->sub[0];
}
static inline void setSubFlagAt(s32 offset, u16 bit) { *(u16*)(subAt(offset) + 0x28) |= bit; }
static inline void setSubPosAt(s32 offset, JGeometry::TVec3<f32> pos, s32 val) {
    u8* sub = subAt(offset);
    *(JGeometry::TVec3<f32>*)(sub + 0x50) = pos;
    *(s32*)(sub + 0x30) = val;
}
static inline void addActive(s32 p) {
    gMsgMgr->wfc[gMsgMgr->wf8] = resolvePlayer(p);
    gMsgMgr->wf8++;
}
// Open a TV message at the supplied position if the slot is free and the request allows immediate display.
extern "C" u8 MessageWindow_TryOpenSub(s32 unused, MsgSlot slot, s32 unused2, u32 messageId, MsgPos position, u16 flags) {
    if (!isActive(slot)) {
        u32 request = flags;
        if (request & POSITIONED_MESSAGE_IMMEDIATE_MASK) {
            s32 slotOffset;
            BOOL silent = request & POSITIONED_MESSAGE_SILENT;
            if (silent) {
                setSubFlag(slot, POSITIONED_MESSAGE_SILENT);
            } else if (request & POSITIONED_MESSAGE_FLAG_200) {
                setSubFlag(slot, POSITIONED_MESSAGE_FLAG_200);
            } else if (request & POSITIONED_MESSAGE_FLAG_400) {
                setSubFlag(slot, POSITIONED_MESSAGE_FLAG_400);
            }
            slotOffset = (s32)slot * 4;
            MsgSub_TrySetMessageId(subAt(slotOffset), messageId, 0);
            setSubPosAt(slotOffset, position, -1);
            setActive(slot, MESSAGE_WINDOW_START_POSITIONED);
            addActive(slot);
            if (request & GBA_MESSAGE_REQUEST_FLAG_2) {
                setSubFlagAt(slotOffset, GBA_MESSAGE_WINDOW_FLAG_80);
            } else {
                setSubFlagAt(slotOffset, GBA_MESSAGE_WINDOW_DEFAULT);
            }
            if (request & GBA_MESSAGE_REQUEST_FLAG_8) {
                setSubFlagAt(slotOffset, GBA_MESSAGE_WINDOW_FLAG_10);
            } else if (request & GBA_MESSAGE_REQUEST_FLAG_10) {
                setSubFlagAt(slotOffset, GBA_MESSAGE_WINDOW_FLAG_20);
            }
            if (request & GBA_MESSAGE_REQUEST_FLAG_100) {
                setSubFlagAt(slotOffset, GBA_MESSAGE_WINDOW_FLAG_100);
            }
            if (request & POSITIONED_MESSAGE_REQUEST_FLAG_4000) {
                setSubFlagAt(slotOffset, POSITIONED_MESSAGE_WINDOW_FLAG_2000);
            }
            if (!silent) {
                PlayMenuSound(gSoundMgr, 0x28, -1);
            }
            return 1;
        }
    }
    return 0;
}

extern "C" void MessageWindow_ResetForNextMessage(void* sub);
extern "C" u32 fn_80383EB0(s32 i, s32 q);
// Restarts a waiting dialogue window with the resolved message.
extern "C" u8 fn_8038470C(s32 player, s32 messageIndex) {
    s32 windowSlot = resolvePlayer(player);
    MessageWindow_ResetForNextMessage(gMsgMgr->sub[windowSlot]);
    u32 resolvedIndex = fn_80383EB0(windowSlot, messageIndex);
    if (isActive(windowSlot) == MESSAGE_WINDOW_WAITING) {
        MsgSub_TrySetMessageId(gMsgMgr->sub[windowSlot], resolvedIndex, 1);
        setActive(windowSlot, MESSAGE_WINDOW_START);
        return 1;
    }
    if (isActive(windowSlot) == MESSAGE_WINDOW_WAITING_POSITIONED) {
        MsgSub_TrySetMessageId(gMsgMgr->sub[windowSlot], resolvedIndex, 1);
        setActive(windowSlot, MESSAGE_WINDOW_START_POSITIONED);
        return 1;
    }
    return 0;
}

extern "C" void fn_80230224(s32 i, s32 b);
// Lets the players held by p's message move again.
static inline u8 releasePlayers(s32 p) {
    s32 i = resolvePlayer(p);
    u16 flags = SUBFLAGS(i);
    if (((flags >> 3) & 1) || (flags & 0x80)) {
        return 1;
    }
    if (gGameContext->b7e == 1) {
        return Players_SetGroupHoldMode(i, 0);
    }
    s32 list[4];
    for (s32 j = 0; j < 4; j++) {
        list[j] = -1;
        if (Player_IsEnabled(j) == 1) {
            list[j] = j;
        }
    }
    for (s32 j = 0; j < 4; j++) {
        if (list[j] >= 0) {
            fn_80230224(list[j], 0);
        }
    }
    return 1;
}
// Takes p out of the list addActive() fills.
static inline void removeActive(s32 p) {
    s32 found;
    s32 player = resolvePlayer(p);
    s32 list[4];
    for (s32 i = 0; i < gMsgMgr->wf8; i++) {
        list[i] = gMsgMgr->wfc[i];
        if (gMsgMgr->wfc[i] == player) {
            gMsgMgr->wfc[i] = -1;
            found = i;
        }
    }
    gMsgMgr->wf8--;
    for (s32 i = found; i < gMsgMgr->wf8; i++) {
        gMsgMgr->wfc[i] = list[i + 1];
    }
    gMsgMgr->wfc[gMsgMgr->wf8] = -1;
}
static inline u16 getSubFlags(s32 p) {
    u8* sub = getSub(p);
    return *(u16*)(sub + 0x28);
}
static inline bool isPressed(s32 p) {
    return Pad_GetTriggeredButtons(gPadState, PlayerIndexToPadChannel(p), 0x100) != 0;
}
// A player without a message of their own may press on p's shared message.
static inline bool isPressedByOther(s32 p) {
    bool pressed = false;
    for (s32 i = 0; i < 4; i++) {
        if (gGameContext->b82 & (u8)(1 << i)) {
            u8 state = *((u8*)gMsgMgr->sub[i] + 0x24);
            if ((state == 0 || state == 9) && Pad_GetTriggeredButtons(gPadState, PlayerIndexToPadChannel(i), 0x100)) {
                pressed = true;
            }
        }
    }
    if (pressed && (SUBFLAGS(p) & 0x100)) {
        return true;
    }
    return false;
}
static inline bool isDone(s32 p) {
    s32 i = resolvePlayer(p);
    return (gMsgMgr->be7 & (u8)(1 << i)) != 0;
}
static inline void setDone(s32 p) {
    s32 i = resolvePlayer(p);
    gMsgMgr->be7 |= (u8)(1 << i);
}
static inline u8 isBusy(s32 p) {
    s32 i = resolvePlayer(p);
    return *((u8*)gMsgMgr->sub[i] + 0x40);
}
static inline u32 getTextId(s32 p) {
    s32 i = resolvePlayer(p);
    return *(u32*)((u8*)gMsgMgr->sub[i] + 0x2c);
}
extern "C" u8 fn_80390894(void* sub, u32 v);
// Turns p's message to its next page, with the page's sound.
static inline void turnPage(s32 p) {
    switch (fn_80390894(gMsgMgr->sub[p], getTextId(p))) {
    case 1:
        PlayMenuSound(gSoundMgr, 0x59, -1);
        break;
    case 2:
        PlayMenuSound(gSoundMgr, 0x5a, -1);
        break;
    }
}
// Marks message id as read by p.
static inline void markRead(s32 p, u32 id) {
    fn_802D46D8(GetAreaManager(), p, id, 1);
}
// Marks the message sub shows as read by p.
static inline void markSubRead(s32 p, u8* sub) {
    fn_802D46D8(GetAreaManager(), p, *(u32*)(sub + 0x20), 1);
}
#pragma opt_lifetimes on
extern "C" u8 Talk_TryEndInteraction(s32 p, s32 q) {
    s32 slot = resolvePlayer(p);
    if (isActive(slot) == 0) {
        return 1;
    }
    if (isActive(slot) == 5 || isActive(slot) == 8) {
        if (((u8*)gMsgMgr->sub[resolvePlayer(slot)])[0x40] == 0) {
            u8 ok;
            u16 flags = SUBFLAGS(slot);
            if (((flags >> 2) & 1) == 0) {
                if (flags & 0x800) {
                    ok = 1;
                } else {
                    ok = Players_EndInteractionWithActor(p, q);
                }
                if (ok && releasePlayers(p)) {
                    markRead(slot, *(u32*)((u8*)gMsgMgr->sub[slot] + 0x20));
                    if (isActive(slot) == 8) {
                        removeActive(slot);
                        if (!(SUBFLAGS(slot) & 0x40)) {
                            PlayMenuSound(gSoundMgr, 0x29, -1);
                        }
                    }
                    u8 first = 1, second = 0;
                    void* sub = gMsgMgr->sub[slot];
                    flags = *(u16*)((u8*)sub + 0x28);
                    if (((flags >> 3) & 1) || (flags & 0x80)) first = 0;
                    if ((flags & 0x800) == 0) second = 1;
                    MessageWindow_Reset(sub);
                    MessageManager_CloseCompanionWindows((s32)gMsgMgr, p, q, first, second);
                    return 1;
                }
            } else {
                if (flags & 0x800) {
                    ok = 1;
                } else {
                    ok = Players_EndInteractionWithActor(p, q);
                }
                if (ok) {
                    markRead(slot, *(u32*)((u8*)gMsgMgr->sub[slot] + 0x20));
                    if (isActive(slot) == 8) {
                        removeActive(slot);
                        if (!(SUBFLAGS(slot) & 0x40)) {
                            PlayMenuSound(gSoundMgr, 0x29, -1);
                        }
                    }
                    u8 second = 0;
                    void* sub = gMsgMgr->sub[slot];
                    if (((*(u16*)((u8*)sub + 0x28) >> 11) & 1) == 0) second = 1;
                    MessageWindow_Reset(sub);
                    MessageManager_CloseCompanionWindows((s32)gMsgMgr, p, q, 0, second);
                    return 1;
                }
            }
        }
    }
    return 0;
}
#pragma opt_lifetimes reset
u8 Talk_TryCloseMessageWindow(s32 p) {
    s32 slot = resolvePlayer(p);
    if (isActive(slot) == 0) {
        return 1;
    }
    if (isActive(slot) == 5 || isActive(slot) == 8) {
        if (((u8*)gMsgMgr->sub[resolvePlayer(slot)])[0x40] == 0) {
            if (((SUBFLAGS(slot) >> 12) & 1) == 1) {
                MessageWindow_Reset(gMsgMgr->sub[slot]);
                return 1;
            }
            if (!(SUBFLAGS(slot) & 1)) {
                if (releasePlayers(p)) {
                    markRead(slot, *(u32*)((u8*)gMsgMgr->sub[slot] + 0x20));
                    if (isActive(slot) == 8) {
                        removeActive(slot);
                        if (!(SUBFLAGS(slot) & 0x40)) {
                            PlayMenuSound(gSoundMgr, 0x29, -1);
                        }
                    }
                    MessageWindow_Reset(gMsgMgr->sub[slot]);
                    return 1;
                }
            } else {
                markSubRead(slot, (u8*)gMsgMgr->sub[slot]);
                if (isActive(slot) == 8) {
                    removeActive(slot);
                    if (!(SUBFLAGS(slot) & 0x40)) {
                        PlayMenuSound(gSoundMgr, 0x29, -1);
                    }
                }
                MessageWindow_Reset(gMsgMgr->sub[slot]);
                return 1;
            }
        }
    }
    return 0;
}
#pragma opt_lifetimes reset
extern "C" u8 MessageWindow_TryClearLinkedActors(void* sub);
extern "C" u8 fn_80390BA8(void* sub);
extern "C" s32 fn_80390BDC(void* sub);
extern "C" s32 fn_80390C38(void* sub);
extern "C" u8 fn_80390894(void* sub, u32 v);
extern "C" void fn_80390B64(void* sub);
extern "C" u8 fn_802D46D8(void* cfg, s32 index, u32 bit, u8 set);
extern "C" void OSReport(const char* fmt, ...);
#pragma opt_lifetimes off
extern "C" u8 Talk_PollMessageDone(s32 p) {
    s32 i = resolvePlayer(p);
    BOOL done = (gMsgMgr->be7 & (u8)(1 << resolvePlayer(i))) != 0;
    if (done & 1) {
        return 1;
    }
    s32 hfOff = i * 2;
    {
        u32 m = 0;
        m += (u32)gMsgMgr + hfOff;
        if (((Mgr*)m)->hf0[0] > 0) {
            ((Mgr*)m)->hf0[0]--;
            u32 m2 = 0;
            m2 += (u32)gMsgMgr + hfOff;
            if (((Mgr*)m2)->hf0[0] == 0) {
                setDone(i);
                return 1;
            }
            return 0;
        }
    }
    if (isActive(i) == 5 || isActive(i) == 8) {
        u8 needsPress = 0;
        u8 timedOut = 0;
        if (MessageWindow_TryClearLinkedActors(getSub(i)) == 0) {
            return 0;
        }
        if (fn_80390BA8(getSub(i)) != 0xff) {
            if (fn_80390BA8(getSub(i)) == 0) {
                needsPress = 1;
            }
            if ((u32)fn_80390BDC(getSub(i)) == 0) {
                timedOut = 1;
            }
        }
        if (isBusy(i) == 0) {
            if (((isPressed(i) || isPressedByOther(i)) && !needsPress) ||
                (((getSubFlags(i) >> 5) & 1) && !(getSubFlags(i) & 0x1000)) || timedOut == 1) {
                if (((getSubFlags(i) >> 12) & 1) == 1) {
                    return 1;
                }
                turnPage(i);
                if (((getSubFlags(i) >> 12) & 1) == 0) {
                    markSubRead(i, getSub(i));
                }
                if ((u32)fn_80390C38(getSub(i)) != 0xffffffff) {
                    fn_8038470C(i, fn_80390C38(getSub(i)));
                    return 0;
                }
                gMsgMgr->hf0[i] = 2;
                return 0;
            }
        } else if (((isPressed(i) || isPressedByOther(i)) && !needsPress) || timedOut == 1) {
            OSReport("====>%d, %d\n", i, (getSubFlags(i) >> 8) & 1);
            fn_80390B64(getSub(i));
            turnPage(i);
            if (isActive(i) == 5) {
                setActive(i, 2);
            } else {
                setActive(i, 7);
            }
            return 0;
        }
    }
    return 0;
}
#pragma opt_lifetimes reset
extern "C" u8 fn_80387494(s32 p) {
    s32 slot = resolvePlayer(p);
    if (isActive(slot) == 0) {
        return 1;
    }
    if (isActive(slot) == 5 || isActive(slot) == 8 || isActive(slot) == 1 || isActive(slot) == 6 ||
        isActive(slot) == 3 || isActive(slot) == 7 || isActive(slot) == 4) {
        if (!(SUBFLAGS(slot) & 1)) {
            if (releasePlayers(p)) {
                markRead(slot, *(u32*)((u8*)gMsgMgr->sub[slot] + 0x20));
                u16 flags;
                u8* sub = (u8*)gMsgMgr->sub[slot];
                flags = *(u16*)(sub + 0x28);
                if (((flags >> 3) & 1) || (flags & 0x80)) {
                    if (isActive(slot) == 8) {
                        removeActive(slot);
                        if (!(SUBFLAGS(slot) & 0x40)) {
                            PlayMenuSound(gSoundMgr, 0x29, -1);
                        }
                    }
                    MessageWindow_Reset(gMsgMgr->sub[slot]);
                    return 1;
                }
                sub[0x42] = 1;
                if (isActive(slot) == 6 || isActive(slot) == 7) {
                    setActive(slot, 8);
                } else {
                    setActive(slot, 5);
                }
                return 0;
            }
        } else {
            if ((SUBFLAGS(slot) & 8) || (SUBFLAGS(slot) & 0x80)) {
                if (isActive(slot) == 8) {
                    removeActive(slot);
                    if (!(SUBFLAGS(slot) & 0x40)) {
                        PlayMenuSound(gSoundMgr, 0x29, -1);
                    }
                }
                MessageWindow_Reset(gMsgMgr->sub[slot]);
                return 1;
            }
            *((u8*)gMsgMgr->sub[slot] + 0x42) = 1;
            if (isActive(slot) == 6 || isActive(slot) == 7) {
                setActive(slot, 8);
            } else {
                setActive(slot, 5);
            }
            return 0;
        }
    }
    return 0;
}
extern "C" u8 fn_8022FCF0(s32 q, s32 v);
extern "C" void fn_8022FC54(s32 q, s32 v);
// Opens a dialogue window at the supplied position and registers its player as active.
extern "C" u8 fn_8038A42C(s32 unused, s32 windowSlot, s32 sourcePlayer, u32 messageIndex, s32 actorHandle, const MsgPos* position, u16 flags) {
    if (!isActive(windowSlot) && (Pad_GetTriggeredButtons(gPadState, PlayerIndexToPadChannel(windowSlot), 0x100) || (flags & 0x19f))) {
        u8 ready = 0;
        if (flags & 0x1000) {
            if (fn_8037EC98(sourcePlayer, flags)) {
                ready = 1;
                SUBFLAGS(windowSlot) |= 0x800;
            }
        } else if (fn_8022FCF0(sourcePlayer, actorHandle) && fn_8037EC98(sourcePlayer, flags)) {
            fn_8022FC54(sourcePlayer, actorHandle);
            ready = 1;
        }
        if (ready) {
            s32 suppressSound = flags & 0x40;
            if (suppressSound) {
                SUBFLAGS(windowSlot) |= 0x40;
            } else if (flags & 0x200) {
                SUBFLAGS(windowSlot) |= 0x200;
            } else if (flags & 0x400) {
                SUBFLAGS(windowSlot) |= 0x400;
            }
            MsgSub_TrySetMessageId(gMsgMgr->sub[windowSlot], messageIndex, 0);
            JGeometry::TVec3<f32> windowPosition(*position);
            u8* window = (u8*)gMsgMgr->sub[windowSlot];
            *(JGeometry::TVec3<f32>*)(window + 0x50) = windowPosition;
            *(s32*)(window + 0x30) = actorHandle;
            setActive(windowSlot, MESSAGE_WINDOW_START_POSITIONED);
            gMsgMgr->wfc[gMsgMgr->wf8] = resolvePlayer(windowSlot);
            gMsgMgr->wf8++;
            if (flags & 2) {
                SUBFLAGS(windowSlot) |= 0x80;
            }
            if (flags & 0x80) {
                SUBFLAGS(windowSlot) |= 0x4;
            }
            if (flags & 4) {
                SUBFLAGS(windowSlot) |= 0x8;
            }
            if (flags & 0x100) {
                SUBFLAGS(windowSlot) |= 0x100;
            }
            if (flags & 0x4000) {
                SUBFLAGS(windowSlot) |= 0x2000;
            }
            if (!suppressSound) {
                PlayMenuSound(gSoundMgr, 0x28, -1);
            }
            return 1;
        }
    }
    return 0;
}


extern "C" u8 fn_8038A984(s32 unusedManager, s32 windowPlayer, s32 sourcePlayer, u32 messageId, s32 actorHandle, u16 flags) {
    // Opens a talk message on the player's Game Boy Advance, at once or on an A press, and starts the conversation
    // with the actor unless the request has none. Returns 1 if the window opened.
    if (!isActive(windowPlayer) && !fn_80303750(windowPlayer) && fn_8022C8EC(windowPlayer) &&
        (Pad_GetTriggeredButtons(gPadState, PlayerIndexToPadChannel(windowPlayer), 0x100) || (flags & TALK_MESSAGE_IMMEDIATE_MASK))) {
        u8 ready = 0;
        // fn_8037EC98 holds the players in place, fn_8022FCF0 asks whether the player can talk to the actor.
        if (flags & GBA_MESSAGE_REQUEST_NO_ACTOR) {
            if (fn_8037EC98(sourcePlayer, flags)) {
                ready = 1;
                SUBFLAGS(windowPlayer) |= GBA_MESSAGE_WINDOW_NO_ACTOR;
            }
        } else if (fn_8022FCF0(sourcePlayer, actorHandle) && fn_8037EC98(sourcePlayer, flags)) {
            fn_8022FC54(sourcePlayer, actorHandle);
            ready = 1;
        }
        if (ready) {
            MsgSub_TrySetMessageId(gMsgMgr->sub[windowPlayer], messageId, 0);
            setActive(windowPlayer, MESSAGE_WINDOW_START);
            if (flags & GBA_MESSAGE_REQUEST_FLAG_2) {
                SUBFLAGS(windowPlayer) |= GBA_MESSAGE_WINDOW_FLAG_80;
            }
            if (flags & GBA_MESSAGE_REQUEST_KEEP_HOLD) {
                SUBFLAGS(windowPlayer) |= GBA_MESSAGE_WINDOW_KEEP_HOLD;
            }
            if (flags & GBA_MESSAGE_REQUEST_PLAYERS_FREE) {
                SUBFLAGS(windowPlayer) |= GBA_MESSAGE_WINDOW_PLAYERS_FREE;
            }
            if (flags & GBA_MESSAGE_REQUEST_FLAG_100) {
                SUBFLAGS(windowPlayer) |= GBA_MESSAGE_WINDOW_FLAG_100;
            }
            return 1;
        }
    }
    return 0;
}

extern "C" void fn_8022FBB8(s32, s32);

static inline u8 isPartyMessage(s32 p, u32 id) {
    s32 q = resolvePlayer(p);
    Inf1* inf = &gMsgMgr->p8->inf;
    char* e = (char*)inf + inf->size + 8 + inf->entries[id].offset;
    if (e[0] == 0x1a && e[2] == 2 && e[4] == 0x1f) return 1;
    if (e[0] == 0x1a && e[2] == 2 && e[4] == 0x2f && ((u8*)gMsgMgr)[0xed] == 0 &&
        Game_CountActivePlayers(gGameContext) >= 2 && GetPlayerRoom(ResolveLinkedPlayerIndex(q)) >= 8) {
        ((u8*)gMsgMgr)[0xed] = 1;
        *(s32*)((u8*)gMsgMgr + 0x110) = q;
        ((u8*)gMsgMgr)[0xee] = e[5];
        return 1;
    }
    return 0;
}

static inline void notifyOtherPlayers(s32 a, s32 p3, u16 flags) {
    s32 q = resolvePlayer(a);
    s32 f4 = flags & 4;
    s32 f2 = flags & 2;
    for (s32 i = 0; i < 4; i++) {
        if (i != q && (gGameContext->b82 & (u8)(1 << i))) {
            if (GetPlayerFormation(i) == 4) fn_8022FBB8(ResolveLinkedPlayerIndex(i), p3); else fn_8022FBB8(i, p3);
            ((u8*)gMsgMgr->sub[resolvePlayer(i)])[0x24] = 9;
            if (!f4 && !f2) fn_802308E0(i);
        }
    }
}
#pragma opt_lifetimes off
extern "C" u8 Msg_OpenMessage(s32 a, u32 id, s32 p3, s32 room, const JGeometry::TVec3<f32>* pos, u16 flags) {
    f32 out[3];
    f32 in[2];
    s32 p = resolvePlayer(a);
    if (!gGameContext->b7f && !(flags & 0x2000)) return 0;
    const s32 displayRoom = room;
    id = fn_80383EB0(p, id);
    if (id == 0xea || id == 0xeb) {
        if (fn_802D46D8(GetAreaManager(), p, id, 0) == 1) return 0;
    } else if (fn_802D46D8(GetAreaManager(), p, id, 0) == 1) {
        id = followingMessage(p, id);
    }
    if (gGameContext->b7e == 0 || (flags & 0x40)) {
        if (displayRoom < 8) {
            JGeometry::TVec3<f32> v; v = *pos;
            return fn_8038A42C((s32)gMsgMgr, p, a, id, p3, &v, flags);
        }
        if (!fn_8022C8EC(0)) {
            in[0] = lbl_805430F8;
            in[1] = lbl_805430FC;
            fn_8030C4A0(*(u8**)(gGraphicsMgr + 0x24), in, 1, out);
            JGeometry::TVec3<f32> v(*(Vec*)out);
            return fn_8038A42C((s32)gMsgMgr, p, a, id, p3, &v, flags);
        }
        if (canShowMessage(p)) {
            JGeometry::TVec3<f32> v; v = *pos;
            return fn_8038A42C((s32)gMsgMgr, p, a, id, p3, &v, flags);
        }
        return fn_8038A984((s32)gMsgMgr, p, a, id, p3, flags);
    }
    u16 notifyFlags = flags;
    if (isPartyMessageIndex(p, id)) {
        if (MsgMgr_AreOtherPlayersReady((s32)gMsgMgr, p, id, flags)) {
            JGeometry::TVec3<f32> v; v = *pos;
            if (fn_8038A42C((s32)gMsgMgr, p, a, id, p3, &v, flags)) {
                notifyOtherPlayers(a, p3, notifyFlags);
                return 1;
            }
        }
    } else {
        if (canShowMessage(p)) {
            JGeometry::TVec3<f32> v; v = *pos;
            return fn_8038A42C((s32)gMsgMgr, p, a, id, p3, &v, flags);
        }
        return fn_8038A984((s32)gMsgMgr, p, a, id, p3, flags);
    }
    return 0;
}
#pragma opt_lifetimes reset
extern "C" f32 fn_8037F580(u8 type, s32 num, char* out, s32* len, f32 scale);
extern "C" f32 fn_80381560(u8 type, s32 num, f32 scale);
extern f32 lbl_805430E8;
extern f32 lbl_805430EC;
#define PUT_CH(ch) \
    if (mode == 1 && out2) { out2[len] = (ch); } \
    else if (mode == 2 && out3) { out3[len] = (ch); } \
    else { out[len] = (ch); }
static inline JUTFont* msgFont() { return *(JUTFont**)((u8*)gMsgMgr + MSG_MGR_FONT); }
// The unsigned value of a message character.
static inline int charCode(const s8 c) { return (u8)c; }
#pragma optimization_level 3
#pragma opt_loop_invariants off
extern "C" f32 FormatMessageAndMeasure(char* out, u32 messageId, int count, char* out2, char* out3) {
    // Expand message controls into text buffers while accumulating glyph widths.
    s8* token;
    f32 width = lbl_805430C8;
    Inf1* info = &gMsgMgr->p8->inf;
    s8* messageBytes = (s8*)info + info->size + info->entries[messageId].offset + 8;
    s32 readOffset = 0;
    s32 lineCount = 1;
    u8 mode = 0;
    s32 len = 0;
    s8 byte;
    while ((byte = (token = messageBytes + readOffset)[0]) != 0) {
        if (byte == '\n') {
            PUT_CH(byte);
            lineCount++;
            readOffset++;
            len++;
        } else if (byte == 0x1a) {
            if (token[2] == 2) {
                s8 controlId = token[4];
                if (controlId == 0 || controlId == 10 || controlId == 0x12 || controlId == 0x19) {
                    if (mode < 2) {
                        (&gMsgMgr->f5c)[mode] = width;
                        (&gMsgMgr->f64)[mode] = lineCount - 1;
                        if (mode == 0) {
                            if (out2) {
                                out[len] = 0;
                                len = 0;
                            }
                        } else if (mode == 1 && out3) {
                            out2[len] = 0;
                            len = 0;
                        }
                        mode++;
                    }
                } else if (controlId == 1 || controlId == 9 || controlId == 0x11 || controlId == 0x1a) {
                    if (mode < 2) {
                        (&gMsgMgr->f5c)[mode] = width;
                        (&gMsgMgr->f64)[mode] = lineCount - 1;
                        gMsgMgr->be6 = mode;
                        if (mode == 0) {
                            if (out2) {
                                out[len] = 0;
                                len = 0;
                            }
                        } else if (mode == 1 && out3) {
                            out2[len] = 0;
                            len = 0;
                        }
                        mode++;
                    }
                }
            } else if (token[2] == 3) {
                int digit = count + '0';
                PUT_CH(digit);
                len++;
                JUTFont::TWidth glyphWidth;
                msgFont()->getWidthEntry(digit, &glyphWidth);
                width += (s32)glyphWidth.w1;
                width += fn_8037F580(token[5], count, out, &len, lbl_805430C4);
            }
            readOffset += token[1];
        } else {
            PUT_CH(byte);
            unsigned int code = *(u8*)token;
            len++;
            readOffset++;
            if (msgFont()->isLeadByte(code)) {
                code <<= 8;
                PUT_CH(messageBytes[readOffset]);
                code |= charCode(messageBytes[readOffset++]);
                len++;
            }
            JUTFont::TWidth glyphWidth;
            msgFont()->getWidthEntry(code, &glyphWidth);
            width += (s32)glyphWidth.w1;
        }
    }
    PUT_CH(byte);
    return width;
}

#if defined(VERSION_G4SP01)
extern "C" f32 fn_80372A10(char* out, u32 id, u32 capacity, s32 count, char* out2, char* out3) {
    gMsgMgr->message.capacity = capacity;
    f32 width = FormatMessageAndMeasure(out, id, count, out2, out3);
    gMsgMgr->message.length = strlen(out);
    return width;
}
#endif

static inline s32 messagePadding(const f32 value) {
    return (s32)(value / 2.0f + 0.5f);
}
static inline void finishMessageLine(char* out, char* line, s32 col, f32 width, f32 fa, f32 fb, char* padbuf = NULL) {
    s32 pad = messagePadding(fa - width * fb);
    for (s32 i = 0; i < 2; i++) {
        if ((&gMsgMgr->f64)[i] == col - 1) {
            (&gMsgMgr->f5c)[i] += pad;
        }
    }
    if (pad > 0) {
        snprintf(padbuf, 0xf, "\x1b" "CR[%d]", pad);
        strcat(out, padbuf);
    }
    strcat(out, line);
}
extern "C" void fn_80230E1C(s32, s32);
// 1 if the player's bit is set, else 0.
static inline u32 hasPlayerBit(GameState* g, s32 player) {
    u32 set = g->b82 & (u8)(1 << player);
    return (-set | set) >> 31;
}
// The player's two mode bits.
static inline u32 playerModeBits(GameState* g, s32 player) {
    return (u32)(((u8*)g)[0x83] >> (player * 2)) & 3;
}
// The width of `ch` in the message font.
static inline s32 messageCharWidth(int ch) {
    JUTFont::TWidth tw;
    msgFont()->getWidthEntry(ch, &tw);
    return tw.w1;
}
// Whether `ch` is the first byte of a two-byte character.
static inline bool isMessageLeadByte(JUTFont* font, int ch) { return font->isLeadByte(ch); }
// Remembers where marker `mode` is: its x position and its row.
static inline void setMessageMarker(u8 mode, f32 x, s32 row) {
    (&gMsgMgr->f5c)[mode] = x;
    (&gMsgMgr->f64)[mode] = row;
}

#pragma optimization_level 3
extern "C" s32 fn_803837A4(char* out, s32 idx, s32 player, s32 val, f32 fa, f32 fb) {
    char* p;
    Inf1* inf = &gMsgMgr->p8->inf;
    char* str = (char*)inf + inf->size + inf->entries[idx].offset + 8;
    s32 num = val;
    s32 pos = 0;
    s32 col = 1;
    u8 mode = 0;
    s32 len = 0;
    f32 width = lbl_805430C8;
    char padbuf[16];
    char line[100];
    char c;
    u32 code;
    for (s32 i = 0; i < 2; i++) {
        (&gMsgMgr->f5c)[i] = width;
        (&gMsgMgr->f64)[i] = width;
    }
    out[0] = 0;
    while ((c = (p = str + pos)[0]) != 0) {
        if (c == '\n') {
            line[len] = c;
            line[len + 1] = 0;
            finishMessageLine(out, line, col, width, fa, fb, padbuf);
            width = lbl_805430C8;
            len = 0;
            col++;
            pos++;
        } else if (c == 0x1a) {
            if (p[2] == 2) {
                char t = p[4];
                if (t == 0 || t == 10 || t == 0x12 || t == 0x19) {
                    if (mode < 2) {
                        setMessageMarker(mode, width, col - 1);
                        mode++;
                    }
                } else if (t == 1 || t == 9 || t == 0x11 || t == 0x1a) {
                    if (mode < 2) {
                        setMessageMarker(mode, width, col - 1);
                        gMsgMgr->be6 = mode;
                        mode++;
                    }
                } else if (t == 0x2e) {
                    if (player >= 1 && player <= 4 && hasPlayerBit(gGameContext, player - 1) &&
                        playerModeBits(gGameContext, player - 1) == 1 && GetPlayerRoom(player - 1) >= 8) {
                        fn_80230E1C(player - 1, 0);
                    }
                }
            } else if (p[2] == 3) {
                if (p[4] == 0) {
                    s32 ch = player + '0';
                    line[len++] = ch;
                    width += messageCharWidth(ch);
                    width += fn_8037F580(p[5], player, line, &len, lbl_805430C4);
                } else if (p[4] == 2) {
                    s32 divisor = 1000;
                    bool started = false;
                    s32 digit = 0;
                    do {
                        if (val >= divisor) started = true;
                        if (started || divisor == 1) {
                            s32 ch = val / divisor + '0';
                            line[len++] = ch;
                            width += messageCharWidth(ch);
                        }
                        val %= divisor;
                        divisor /= 10;
                        digit++;
                    } while (digit < 4);
                    width += fn_8037F580(p[5], num, line, &len, lbl_805430C4);
                }
            }
            pos += p[1];
        } else {
            line[len] = c;
            code = *(u8*)p;
            len++;
            pos++;
            if (isMessageLeadByte(msgFont(), code)) {
                code <<= 8;
                line[len] = str[pos];
                code |= charCode(str[pos++]);
                len++;
            }
            width += messageCharWidth(code);
        }
    }
    line[len] = c;
    finishMessageLine(out, line, col, width, fa, fb, padbuf);
    return col;
}
struct T37Config {
    T37Config();
    ~T37Config();
    u8 data[0x310];
};
// MWCC generates __sinit_tu_8037e54c_cpp to construct the message window configuration and JAudio pools and register their destructors.
static T37Config sConfig;
#include "JSystem/JAudio/JASFakeMatchFSA.h"
