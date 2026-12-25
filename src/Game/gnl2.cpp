// TU 0x802e2990-0x802e40a8 (actor GNL2).
// Function bodies from EverydaySimpleDev/FSA-Decomp (CC0), commit 09725c3.
#include "Game/esd/types.h"

// ---- Gol2_SetField_0x2f4.cpp ----
// GOL2 (vtable lbl_804A9C20, ctor fn_80201898) cluster, part 1/5 (8B,
// no extab - leaf). Trivial single-byte setter (this->0x2f4).
extern "C" {

void Gol2_SetField_0x2f4(void* thisPtr, u8 val) { *(u8*)((char*)thisPtr + 0x2f4) = val; }

}

// Shared JAudio pool __sinit (docs/game/sinit_pools.md). Drop the ESD
// macros/typedefs that clash with the JSystem headers first.
#undef ALIGN_NEXT
#undef ALIGN_PREV
#undef ARRAY_SIZE
#undef ASM
#undef ATTRIBUTE_ALIGN
#undef IS_ALIGNED
#undef IS_NOT_ALIGNED
#undef MACROS_H
#undef MAX
#undef MIN
#undef NULL
#define NULL 0
#define unknown jsys_unknown
extern "C" {
void ReleaseEmitter(void* h);
void __dt__5ActorFv(void* this_, int flag);
void __dl__FPv(void* p);
void fn_80457E54(void* p, s32 a);
}
extern void* __vt__4GNL2[];
extern void* gSoundMgr;

extern "C" void* fn_802E3A48(char* this_, s16 freeFlag) {
    if (this_ != 0) {
        *(void**)this_ = __vt__4GNL2;
        char* p = this_;
        for (s32 i = 0; i < 4; i++, p += 4) {
            if (*(void**)(p + 0x2c8) != 0) {
                ReleaseEmitter(*(void**)(p + 0x2c8));
            }
            if (*(void**)(p + 0x2d8) != 0) {
                ReleaseEmitter(*(void**)(p + 0x2d8));
            }
        }
        if (*(void**)(this_ + 0x2e8) != 0) {
            ReleaseEmitter(*(void**)(this_ + 0x2e8));
        }
        if (*(void**)(this_ + 0x2ec) != 0) {
            ReleaseEmitter(*(void**)(this_ + 0x2ec));
        }
        if (*(s32*)(this_ + 0x238) != 5) {
            fn_80457E54(gSoundMgr, 0);
        }
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}


#include "Game/ItemBase.h"
#include "JSystem/JGeometry/Vec.h"
class Gnl2ResMgr {
public:
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void* vf18(u32 type, const char* name);
};
extern u8* lbl_8053AAF8;
extern u8* lbl_8053AB10;
extern const char lbl_8046F090[];
extern const char lbl_8046F0A4[];
extern "C" void Actor_DrawSprite(void* actor, const char* res, u32 id, DrawRec* rec, s32 p5, f32 a, f32 b);
extern "C" void fn_802F745C(void* mgr, void* pos, void* tex, DrawRec* prm);

extern "C" void fn_802E2998(u8* this_) {
    if (*(s32*)(this_ + 0x230) <= 3) {
        f32 x = *(f32*)(this_ + 0xc);
        f32 y = *(f32*)(this_ + 0x10);
        f32 z = *(f32*)(this_ + 0x14);
        for (s32 i = 0; i < 4; i++) {
            *(JGeometry::TVec3<f32>*)(this_ + 0xc) = *(JGeometry::TVec3<f32>*)(this_ + 0x258 + i * 0xc);
            if (*(s32*)(this_ + 0x288 + i * 4) == 1) {
                Actor_DrawSprite(this_, lbl_8046F090, 0x25a, 0, 7, 1.0f, 1.0f);
            } else {
                Actor_DrawSprite(this_, lbl_8046F090, 0x25b, 0, 7, 1.0f, 1.0f);
            }
        }
        *(f32*)(this_ + 0xc) = x;
        *(f32*)(this_ + 0x10) = y;
        *(f32*)(this_ + 0x14) = z;
    }
    if (*(s32*)(this_ + 0x238) == 5) {
        DrawRec rec;
        *(s8*)&rec.b1d = -2;
        void* tex = (*(Gnl2ResMgr**)(lbl_8053AAF8 + 0xa4))->vf18('TIMG', lbl_8046F0A4);
        JGeometry::TVec3<f32> pos(80.0f + *(f32*)(this_ + 0xc), 48.0f + *(f32*)(this_ + 0x10), *(f32*)(this_ + 0x14));
        if (*(s32*)(this_ + 4) < 8) {
            fn_802F745C(*(void**)(lbl_8053AB10 + 0x20), &pos, tex, &rec);
        }
    }
}

#include "JSystem/JGeometry/Box.h"
extern "C" void* SpawnParticleEffect(u32 id, void* pos, u32 kind, s32 a, u32 b, u32 c, u32 d, u32 e, f32 scale);
extern "C" s32 fn_8023B8E4(JGeometry::TBox2<f32>* box, s32 room, JGeometry::TVec2<f32>* pos, s32 n);
extern "C" s32 fn_80237060(void);
extern "C" void Actor_PlaySound(void* p, s32 a, s32 b);
extern "C" void fn_80134DE4(u8* game, s32 a, s32 b);
extern "C" void HitPlayerGroup(s32 player, s32 a, JGeometry::TVec2<f32>* pos, s32 n);
extern "C" u8 fn_801F2B7C(u8* p, s32 type, s32 a, s32 b);
extern "C" void fn_80239914(JGeometry::TBox2<f32>* box, s32 room, s32 id);
extern "C" u8 fn_802DE7CC(void);
extern "C" void fn_8043D67C(void* mgr, s32 id, s32 a, s32 b);
extern "C" void* GetAreaManager(void);
extern "C" u8 AreaManager_IsActorClearFlagSet(void* mgr, s32 id);
extern "C" void Actor_SetClearFlag(u8* p);
extern "C" void* GetActorPool(void);
extern "C" s32 Actor_CreateByID(void* base, u32 fourCC, u32 owner, void* posPtr, u32 param, s32 p6, s32 p7);
extern "C" void fn_801F0D20(void* p, s32 a);
extern "C" void fn_8030C210(void* view, JGeometry::TVec3<f32>* pos);
extern u8 lbl_8053AC00;
extern void* lbl_8053AED0;
extern u8 lbl_80529DEC[];
extern u8 gSaveSlots[];
extern const f32 lbl_805411C8;
extern const f32 lbl_805411D4;
extern const f32 lbl_805411D8;
extern const f32 lbl_805411DC;
extern const f32 lbl_805411E0;
extern const f32 lbl_805411E4;
extern const f32 lbl_805411E8;
extern const f32 lbl_805411EC;
extern const f32 lbl_805411F0;
struct Gnl2Actor {
    u8 pad_0[4];
    u32 mRoom;                           // 0x4
    u8 pad_8[4];
    JGeometry::TVec3<f32> mPos;          // 0xC
    u8 pad_18[0x90 - 0x18];
    u32 mParam;                          // 0x90
    u8 pad_94[0x230 - 0x94];
    s32 mState;                          // 0x230
    s32 mTimer;                          // 0x234
    s32 mLayout;                         // 0x238
    s32 unk_23C;                         // 0x23C number of players (Game_CountActivePlayers)
    s32 mFlagId;                         // 0x240
    s32 unk_244;                         // 0x244 bit 7 of mParam
    s32 mElapsed;                        // 0x248
    JGeometry::TVec3<f32> mHome;         // 0x24C
    JGeometry::TVec3<f32> mPointPos[4];  // 0x258
    s32 mPointState[4];                  // 0x288
    s32 mPointTimer[4];                  // 0x298
    s32 mPointWait[4];                   // 0x2A8
    u16 mLinkEffect[4];                  // 0x2B8
    u8 mPointAlpha[4];                   // 0x2C0
    s32 unk_2C4;                         // 0x2C4
    void* mPointEmitter[4];              // 0x2C8
    void* mLinkEmitter[4];               // 0x2D8
    void* unk_2E8;                       // 0x2E8 layout 5's extra emitters (effects 0xc6, 0xc7)
    void* unk_2EC;                       // 0x2EC
    u8 pad_2F0[4];
    u8 mAlpha;                           // 0x2F4
};

// Per layout: where the four points are, and the effect linking each to the next.
static const f32 sPointX[6][4] = {
    {0.0f, 64.0f, 0.0f, 64.0f}, {0.0f, -48.0f, 48.0f, 0.0f},  {0.0f, 32.0f, 64.0f, 96.0f},
    {0.0f, 0.0f, 0.0f, 0.0f},   {0.0f, 48.0f, 112.0f, 160.0f}, {0.0f, 160.0f, 0.0f, 160.0f},
};
static const f32 sPointY[6][4] = {
    {0.0f, 0.0f, 64.0f, 64.0f},  {0.0f, 48.0f, 48.0f, 96.0f}, {0.0f, 0.0f, 0.0f, 0.0f},
    {0.0f, 32.0f, 64.0f, 96.0f}, {0.0f, 48.0f, 48.0f, 0.0f},  {0.0f, 0.0f, 96.0f, 96.0f},
};
static const f32 sLinkX[6][4] = {
    {32.0f, 0.0f, 0.0f, -32.0f}, {-24.0f, 24.0f, -24.0f, 24.0f}, {16.0f, 16.0f, 16.0f, -16.0f},
    {0.0f, 0.0f, 0.0f, 0.0f},    {24.0f, 32.0f, 24.0f, 0.0f},    {0.0f, 0.0f, 0.0f, 0.0f},
};
static const f32 sLinkY[6][4] = {
    {0.0f, 32.0f, -32.0f, 0.0f}, {24.0f, 24.0f, -24.0f, -24.0f}, {0.0f, 0.0f, 0.0f, 0.0f},
    {16.0f, 16.0f, 16.0f, 0.0f}, {24.0f, 0.0f, -24.0f, 0.0f},    {0.0f, 0.0f, 0.0f, 0.0f},
};
static const u16 sLinkEffect[6][4] = {
    {0x10d, 0x10f, 0x10f, 0x10d}, {0x10c, 0x10b, 0x10b, 0x10c}, {0x10e, 0x10e, 0x10e, 0},
    {0x110, 0x110, 0x110, 0},     {0x10b, 0x10d, 0x10c, 0},     {0x106, 0x107, 0x108, 0x109},
};
static const f32 sHitBox0[4][4][4] = {{{1.0f}}};
static const f32 sHitBox0b[4][4][4] = {{{1.0f}}};
static const f32 sHitBox1[4][3][4] = {{{1.0f}}};
static const f32 sHitBox1b[4][3][4] = {{{1.0f}}};
static const f32 sHitBox4[3][3][4] = {{{1.0f}}};
static const f32 sHitBox4b[3][3][4] = {{{1.0f}}};
static const f32 sCamOffset[6][2] = {{1.0f}};
struct Gnl2Layout;
extern const Gnl2Layout lbl_8046EA10;
class Gnl2Self {
public:
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30(s32 a, s32 b);
};

static inline BOOL gnl2StageFlag(s32 a, s32 b) {
    if (a < 0 || a > 7) return FALSE;
    if (b < 0 || b > 3) return FALSE;
    return ((1 << (b + a * 4)) & *(u32*)(gSaveSlots + *(s32*)(gSaveSlots + 0x10) * 0xc8 + 0x28)) != 0;
}

static inline void Gnl2BreakLinksFwd(u8* this_) {
    u8* pPos = this_;
    u8* cur = this_ + 0xc;
    u8* pEmt = this_;
    s32 k;
    for (k = 0; k < 4; k++, pPos += 0xc, pEmt += 4) {
        *(JGeometry::TVec3<f32>*)cur = *(JGeometry::TVec3<f32>*)(pPos + 0x258);
        SpawnParticleEffect(*(u32*)(this_ + 4), cur, 0x7b, 0, 0, 0, 0, 1, lbl_805411C8);
        SpawnParticleEffect(*(u32*)(this_ + 4), cur, 0x7c, 0, 0, 0, 0, 1, lbl_805411C8);
        SpawnParticleEffect(*(u32*)(this_ + 4), cur, 0x7d, 0, 0, 0, 0, 1, lbl_805411C8);
        u8* emt = *(u8**)(pEmt + 0x2d8);
        if (emt != 0) {
            *(u32*)(emt + 0xf4) |= 1;
            *(s32*)(emt + 0x24) = 1;
            *(u8**)(pEmt + 0x2d8) = 0;
        }
    }
}

static inline void Gnl2BreakLinksRev(u8* this_) {
    s32 k;
    u8* pEmt = this_;
    u8* cur = this_ + 0xc;
    u8* pPos = this_;
    for (k = 0; k < 4; k++, pPos += 0xc, pEmt += 4) {
        *(JGeometry::TVec3<f32>*)cur = *(JGeometry::TVec3<f32>*)(pPos + 0x258);
        SpawnParticleEffect(*(u32*)(this_ + 4), cur, 0x7b, 0, 0, 0, 0, 1, lbl_805411C8);
        SpawnParticleEffect(*(u32*)(this_ + 4), cur, 0x7c, 0, 0, 0, 0, 1, lbl_805411C8);
        SpawnParticleEffect(*(u32*)(this_ + 4), cur, 0x7d, 0, 0, 0, 0, 1, lbl_805411C8);
        u8* emt = *(u8**)(pEmt + 0x2d8);
        if (emt != 0) {
            *(u32*)(emt + 0xf4) |= 1;
            *(s32*)(emt + 0x24) = 1;
            *(u8**)(pEmt + 0x2d8) = 0;
        }
    }
}

static inline void Gnl2BreakLinksCurEmt(u8* this_) {
    u8* cur = this_ + 0xc;
    u8* pEmt = this_;
    s32 k;
    for (k = 0; k < 4; k++, pEmt += 4) {
        *(JGeometry::TVec3<f32>*)cur = *(JGeometry::TVec3<f32>*)(this_ + 0x258 + k * 0xc);
        SpawnParticleEffect(*(u32*)(this_ + 4), cur, 0x7b, 0, 0, 0, 0, 1, lbl_805411C8);
        SpawnParticleEffect(*(u32*)(this_ + 4), cur, 0x7c, 0, 0, 0, 0, 1, lbl_805411C8);
        SpawnParticleEffect(*(u32*)(this_ + 4), cur, 0x7d, 0, 0, 0, 0, 1, lbl_805411C8);
        u8* emt = *(u8**)(pEmt + 0x2d8);
        if (emt != 0) {
            *(u32*)(emt + 0xf4) |= 1;
            *(s32*)(emt + 0x24) = 1;
            *(u8**)(pEmt + 0x2d8) = 0;
        }
    }
}

static inline void Gnl2BreakLinksEmtCur(u8* this_) {
    u8* pEmt = this_;
    u8* cur = this_ + 0xc;
    s32 k;
    for (k = 0; k < 4; k++, pEmt += 4) {
        *(JGeometry::TVec3<f32>*)cur = *(JGeometry::TVec3<f32>*)(this_ + 0x258 + k * 0xc);
        SpawnParticleEffect(*(u32*)(this_ + 4), cur, 0x7b, 0, 0, 0, 0, 1, lbl_805411C8);
        SpawnParticleEffect(*(u32*)(this_ + 4), cur, 0x7c, 0, 0, 0, 0, 1, lbl_805411C8);
        SpawnParticleEffect(*(u32*)(this_ + 4), cur, 0x7d, 0, 0, 0, 0, 1, lbl_805411C8);
        u8* emt = *(u8**)(pEmt + 0x2d8);
        if (emt != 0) {
            *(u32*)(emt + 0xf4) |= 1;
            *(s32*)(emt + 0x24) = 1;
            *(u8**)(pEmt + 0x2d8) = 0;
        }
    }
}

static inline void Gnl2BreakLinksCurOnly(u8* this_) {
    u8* cur = this_ + 0xc;
    for (s32 k = 0; k < 4; k++) {
        *(JGeometry::TVec3<f32>*)cur = *(JGeometry::TVec3<f32>*)(this_ + 0x258 + k * 0xc);
        SpawnParticleEffect(*(u32*)(this_ + 4), cur, 0x7b, 0, 0, 0, 0, 1, lbl_805411C8);
        SpawnParticleEffect(*(u32*)(this_ + 4), cur, 0x7c, 0, 0, 0, 0, 1, lbl_805411C8);
        SpawnParticleEffect(*(u32*)(this_ + 4), cur, 0x7d, 0, 0, 0, 0, 1, lbl_805411C8);
        u8* emt = *(u8**)(this_ + 0x2d8 + k * 4);
        if (emt != 0) {
            *(u32*)(emt + 0xf4) |= 1;
            *(s32*)(emt + 0x24) = 1;
            *(u8**)(this_ + 0x2d8 + k * 4) = 0;
        }
    }
}

static inline void Gnl2BreakLinksEmtOnly(u8* this_) {
    u8* pEmt = this_;
    for (s32 k = 0; k < 4; k++, pEmt += 4) {
        *(JGeometry::TVec3<f32>*)(this_ + 0xc) = *(JGeometry::TVec3<f32>*)(this_ + 0x258 + k * 0xc);
        SpawnParticleEffect(*(u32*)(this_ + 4), this_ + 0xc, 0x7b, 0, 0, 0, 0, 1, lbl_805411C8);
        SpawnParticleEffect(*(u32*)(this_ + 4), this_ + 0xc, 0x7c, 0, 0, 0, 0, 1, lbl_805411C8);
        SpawnParticleEffect(*(u32*)(this_ + 4), this_ + 0xc, 0x7d, 0, 0, 0, 0, 1, lbl_805411C8);
        u8* emt = *(u8**)(pEmt + 0x2d8);
        if (emt != 0) {
            *(u32*)(emt + 0xf4) |= 1;
            *(s32*)(emt + 0x24) = 1;
            *(u8**)(pEmt + 0x2d8) = 0;
        }
    }
}

static inline void Gnl2BreakLinksKFirst(u8* this_) {
    s32 k;
    u8* cur = this_ + 0xc;
    u8* pEmt = this_;
    for (k = 0; k < 4; k++, pEmt += 4) {
        *(JGeometry::TVec3<f32>*)cur = *(JGeometry::TVec3<f32>*)(this_ + 0x258 + k * 0xc);
        SpawnParticleEffect(*(u32*)(this_ + 4), cur, 0x7b, 0, 0, 0, 0, 1, lbl_805411C8);
        SpawnParticleEffect(*(u32*)(this_ + 4), cur, 0x7c, 0, 0, 0, 0, 1, lbl_805411C8);
        SpawnParticleEffect(*(u32*)(this_ + 4), cur, 0x7d, 0, 0, 0, 0, 1, lbl_805411C8);
        u8* emt = *(u8**)(pEmt + 0x2d8);
        if (emt != 0) {
            *(u32*)(emt + 0xf4) |= 1;
            *(s32*)(emt + 0x24) = 1;
            *(u8**)(pEmt + 0x2d8) = 0;
        }
    }
}

static inline void Gnl2BreakLinksRefK(u8* this_, s32& k) {
    for (k = 0; k < 4; k++) {
        *(JGeometry::TVec3<f32>*)(this_ + 0xc) = *(JGeometry::TVec3<f32>*)(this_ + 0x258 + k * 0xc);
        SpawnParticleEffect(*(u32*)(this_ + 4), this_ + 0xc, 0x7b, 0, 0, 0, 0, 1, lbl_805411C8);
        SpawnParticleEffect(*(u32*)(this_ + 4), this_ + 0xc, 0x7c, 0, 0, 0, 0, 1, lbl_805411C8);
        SpawnParticleEffect(*(u32*)(this_ + 4), this_ + 0xc, 0x7d, 0, 0, 0, 0, 1, lbl_805411C8);
        u8* emt = *(u8**)(this_ + 0x2d8 + k * 4);
        if (emt != 0) {
            *(u32*)(emt + 0xf4) |= 1;
            *(s32*)(emt + 0x24) = 1;
            *(u8**)(this_ + 0x2d8 + k * 4) = 0;
        }
    }
}

extern "C" void fn_802E2C28(u8* this_) {
    s32 k;
    s32 i;
    s32 done;
    JGeometry::TBox2<f32> box;
    JGeometry::TVec2<f32> v;
    JGeometry::TBox2<f32>* r60 = (JGeometry::TBox2<f32>*)(this_ + 0x60);
    JGeometry::TBox2<f32>* r80 = (JGeometry::TBox2<f32>*)(this_ + 0x80);
    if (*(s32*)(this_ + 0x230) < 1) {
        *(s32*)(this_ + 0x248) = *(s32*)(this_ + 0x248) + 1;
    }
    *(f32*)(this_ + 0xc) = *(f32*)(this_ + 0x24c);
    *(f32*)(this_ + 0x10) = *(f32*)(this_ + 0x250);
    *(f32*)(this_ + 0x14) = *(f32*)(this_ + 0x254);
    f32 x = *(f32*)(this_ + 0xc);
    f32 y = *(f32*)(this_ + 0x10);
    f32 z = *(f32*)(this_ + 0x14);
    switch (*(s32*)(this_ + 0x230)) {
    case 3:
    case 5:
        break;
    case 2:
        (*(s32*)(this_ + 0x2c4))--;
        if (*(s32*)(this_ + 0x2c4) == 0) {
            lbl_8053AC00 = 1;
            *(s32*)(this_ + 0x230) = 0;
        }
    case 0: {
        s32 j;
        done = 0;
        for (i = 0; i < 4; i++) {
            if (*(s32*)(this_ + 0x288 + i * 4) == 4) {
                done++;
            }
        }
        for (i = 0; i < 4; i++) {
            *(JGeometry::TVec3<f32>*)(this_ + 0xc) = *(JGeometry::TVec3<f32>*)(this_ + 0x258 + i * 0xc);
            r60->set(lbl_805411D4, lbl_805411D4, lbl_805411D8, lbl_805411D8);
            box.set(*r60);
            v.set(*(f32*)(this_ + 0xc), *(f32*)(this_ + 0x10));
            box.addPos(v);
            s32 player = fn_8023B8E4(&box, *(s32*)(this_ + 4), &v, 1);
            s32 st = *(s32*)(this_ + 0x288 + i * 4);
            if (st == 1) {
                if (player >= 0 && fn_80237060() == 2) {
                    SpawnParticleEffect(*(u32*)(this_ + 4), this_ + 0xc, 0x113, 1, 1, 0, 0, 1, lbl_805411C8);
                    SpawnParticleEffect(*(u32*)(this_ + 4), this_ + 0xc, 0x114, 1, 1, 0, 0, 1, lbl_805411C8);
                    *(s32*)(this_ + 0x288 + i * 4) = 2;
                    *(s32*)(this_ + 0x298 + i * 4) = 20;
                    *(s32*)(this_ + 0x2a8 + i * 4) = 0;
                    this_[0x2c0 + i] = 0xff;
                    Actor_PlaySound(this_, 0x3003a, 0);
                    fn_80134DE4(lbl_8053AAF8, 1, 0);
                    if (done >= 3) {
                        *(s32*)(this_ + 0x288 + i * 4) = 3;
                        this_[0x2c0 + i] = 0;
                        (*(u8**)(this_ + 0x2c8 + i * 4))[0xbb] = this_[0x2c0 + i];
                    }
                } else if (player >= 0) {
                    SpawnParticleEffect(*(u32*)(this_ + 4), this_ + 0xc, 0x7b, 0, 0, 0, 0, 1, lbl_805411C8);
                    JGeometry::TVec2<f32> at(*(f32*)(this_ + 0xc), *(f32*)(this_ + 0x10));
                    HitPlayerGroup(player, 0, &at, 10);
                    Actor_PlaySound(this_, 0x3008b, 0);
                    *(s32*)(this_ + 0x230) = 2;
                    *(s32*)(this_ + 0x2c4) = 0x2d;
                }
            } else if (st == 2) {
                this_[0x2c0 + i] -= 12;
                (*(s32*)(this_ + 0x298 + i * 4))--;
                if (*(s32*)(this_ + 0x298 + i * 4) == 0) {
                    this_[0x2c0 + i] = 0;
                    *(s32*)(this_ + 0x288 + i * 4) = 3;
                }
                (*(u8**)(this_ + 0x2c8 + i * 4))[0xbb] = this_[0x2c0 + i];
            } else if (st == 3) {
                if (*(void**)(this_ + 0x2c8 + i * 4) != 0) {
                    ReleaseEmitter(*(void**)(this_ + 0x2c8 + i * 4));
                    *(void**)(this_ + 0x2c8 + i * 4) = 0;
                }
                *(s32*)(this_ + 0x288 + i * 4) = 4;
                if (done >= 3) {
                    *(s32*)(this_ + 0x298 + i * 4) = 1;
                }
            } else if (st == 4) {
                if (*(s32*)(this_ + 0x2a8 + i * 4) != 0) {
                    (*(s32*)(this_ + 0x2a8 + i * 4))--;
                }
                if (*(s32*)(this_ + 0x2a8 + i * 4) == 0 && player >= 0) {
                    SpawnParticleEffect(*(u32*)(this_ + 4), this_ + 0xc, 0x113, 1, 1, 0, 0, 1, lbl_805411C8);
                    SpawnParticleEffect(*(u32*)(this_ + 4), this_ + 0xc, 0x114, 1, 1, 0, 0, 1, lbl_805411C8);
                    *(s32*)(this_ + 0x2a8 + i * 4) = 20;
                }
            }
            r80->set(lbl_805411D4, lbl_805411D4, lbl_805411D8, lbl_805411D8);
            box = *r80;
            v.set(*(f32*)(this_ + 0xc), *(f32*)(this_ + 0x10));
            box.addPos(v);
            fn_80239914(&box, *(s32*)(this_ + 4), *(s32*)(this_ + 0x198));
            if (*(u16*)(this_ + 0x2b8 + i * 2) == 0) {
                continue;
            }
            switch (*(s32*)(this_ + 0x238)) {
            case 0:
            default: {
                const f32* b0 = sHitBox0[*(s32*)(this_ + 0x238)][i];
                r60->set(b0[0], b0[1], b0[2], b0[3]);
                box.set(*r60);
                v.set(*(f32*)(this_ + 0xc), *(f32*)(this_ + 0x10));
                box.addPos(v);
                if (!fn_801F2B7C(this_, *(s32*)(this_ + 0x114), -1, 0x1a)) {
                    const f32* b1 = sHitBox0b[*(s32*)(this_ + 0x238)][i];
                    r80->set(b1[0], b1[1], b1[2], b1[3]);
                    box.set(*r80);
                    v.set(*(f32*)(this_ + 0xc), *(f32*)(this_ + 0x10));
                    box.addPos(v);
                    fn_80239914(&box, *(s32*)(this_ + 4), *(s32*)(this_ + 0x198));
                }
                break;
            }
            case 1: {
                for (j = 0; j < 3; j++) {
                    const f32* b0 = sHitBox1[i][j];
                    r60->set(b0[0], b0[1], b0[2], b0[3]);
                    box.set(*r60);
                    v.set(*(f32*)(this_ + 0xc), *(f32*)(this_ + 0x10));
                    box.addPos(v);
                    if (!fn_801F2B7C(this_, *(s32*)(this_ + 0x114), -1, 0x1a)) {
                        const f32* b1 = sHitBox1b[i][j];
                        r80->set(b1[0], b1[1], b1[2], b1[3]);
                        box.set(*r80);
                        v.set(*(f32*)(this_ + 0xc), *(f32*)(this_ + 0x10));
                        box.addPos(v);
                        fn_80239914(&box, *(s32*)(this_ + 4), *(s32*)(this_ + 0x198));
                    }
                }
                break;
            }
            case 4:
                if (i >= 3) {
                    break;
                }
                if (i != 1) {
                    for (j = 0; j < 3; j++) {
                        const f32* b0 = sHitBox4[i][j];
                        r60->set(b0[0], b0[1], b0[2], b0[3]);
                        box.set(*r60);
                        v.set(*(f32*)(this_ + 0xc), *(f32*)(this_ + 0x10));
                        box.addPos(v);
                        if (!fn_801F2B7C(this_, *(s32*)(this_ + 0x114), -1, 4)) {
                            const f32* b1 = sHitBox4b[i][j];
                            r80->set(b1[0], b1[1], b1[2], b1[3]);
                            box.set(*r80);
                            v.set(*(f32*)(this_ + 0xc), *(f32*)(this_ + 0x10));
                            box.addPos(v);
                            fn_80239914(&box, *(s32*)(this_ + 4), *(s32*)(this_ + 0x198));
                        }
                    }
                } else {
                    r60->set(lbl_805411DC, lbl_805411E0, lbl_805411E4, lbl_805411E8);
                    box.set(*r60);
                    v.set(*(f32*)(this_ + 0xc), *(f32*)(this_ + 0x10));
                    box.addPos(v);
                    if (!fn_801F2B7C(this_, *(s32*)(this_ + 0x114), -1, 4)) {
                        r80->set(lbl_805411DC, lbl_805411EC, lbl_805411E4, lbl_805411F0);
                        box.set(*r80);
                        v.set(*(f32*)(this_ + 0xc), *(f32*)(this_ + 0x10));
                        box.addPos(v);
                        fn_80239914(&box, *(s32*)(this_ + 4), *(s32*)(this_ + 0x198));
                    }
                }
                break;
            case 5:
                break;
            }
        }
        s32 waiting = 0;
        for (i = 0; i < 4; i++) {
            if (*(s32*)(this_ + 0x288 + i * 4) != 4) {
                waiting = 1;
            }
        }
        if (waiting != 0) {
            break;
        }
        for (k = 0; k < 4; k++) {
            *(JGeometry::TVec3<f32>*)(this_ + 0xc) = *(JGeometry::TVec3<f32>*)(this_ + 0x258 + k * 0xc);
            SpawnParticleEffect(*(u32*)(this_ + 4), this_ + 0xc, 0x7b, 0, 0, 0, 0, 1, lbl_805411C8);
            SpawnParticleEffect(*(u32*)(this_ + 4), this_ + 0xc, 0x7c, 0, 0, 0, 0, 1, lbl_805411C8);
            SpawnParticleEffect(*(u32*)(this_ + 4), this_ + 0xc, 0x7d, 0, 0, 0, 0, 1, lbl_805411C8);
            u8* emt = *(u8**)(this_ + 0x2d8 + k * 4);
            if (emt != 0) {
                *(u32*)(emt + 0xf4) |= 1;
                *(s32*)(emt + 0x24) = 1;
                *(u8**)(this_ + 0x2d8 + k * 4) = 0;
            }
        }
        if (*(s32*)(this_ + 0x238) == 5) {
            ((Gnl2Self*)this_)->vf30(0xff, 1);
        } else if (*(s32*)(this_ + 0x244) != 0) {
            ((Gnl2Self*)this_)->vf30(0xff, 1);
        }
        if (fn_802DE7CC()) {
            if (!gnl2StageFlag(*(s32*)(lbl_80529DEC + 0x118), *(s32*)(lbl_80529DEC + 0x11c))) {
                fn_8043D67C(lbl_8053AED0, 0x341, 0, 0);
            }
        }
        Actor_PlaySound(this_, 0x30039, 0);
        *(s32*)(this_ + 0x230) = 1;
        *(s32*)(this_ + 0x234) = 20;
        break;
    }
    case 1:
        (*(s32*)(this_ + 0x234))--;
        if (*(s32*)(this_ + 0x234) == 0) {
            *(s32*)(this_ + 0x230) = 4;
            *(s32*)(this_ + 0x234) = 100;
        }
        break;
    case 4:
        (*(s32*)(this_ + 0x234))--;
        if (*(s32*)(this_ + 0x234) == 0) {
            if (*(s32*)(this_ + 0x238) != 5) {
                *(f32*)(this_ + 0xc) = x;
                *(f32*)(this_ + 0x10) = y;
                *(f32*)(this_ + 0x14) = z;
                s32 bonus = 0;
                if (*(s32*)(this_ + 0x248) < 600) {
                    if (lbl_8053AAF8[0x7e] == 1) {
                        bonus = 2;
                    } else {
                        bonus = 1;
                    }
                }
                if (!AreaManager_IsActorClearFlagSet(GetAreaManager(), *(s32*)(this_ + 0x16c))) {
                    Actor_SetClearFlag(this_);
                } else {
                    bonus = 0;
                }
                if (*(s32*)((u8*)GetAreaManager() + 4) != 7 || *(s32*)((u8*)GetAreaManager() + 8) != 3) {
                    Actor_CreateByID(GetActorPool(), 0x474f414c, *(u32*)(this_ + 4), this_ + 0xc,
                                     ((bonus << 17) + ((*(s32*)(this_ + 0x238) + 1) << 12)) + 2, -1, -1);
                }
                this_[0x11c] = 0;
            } else {
                *(s32*)(this_ + 0x230) = 5;
            }
        } else if (*(s32*)(this_ + 0x234) == 0x3c) {
            fn_801F0D20(this_, 3);
        }
        break;
    }
    if (*(s32*)(this_ + 0x230) < 4) {
        Actor_PlaySound(this_, 0x30038, 0);
    }
    *(f32*)(this_ + 0xc) = x;
    *(f32*)(this_ + 0x10) = y;
    *(f32*)(this_ + 0x14) = z;
    {
        JGeometry::TVec3<f32> at(*(f32*)(this_ + 0xc) + sCamOffset[*(s32*)(this_ + 0x238)][0],
                                 *(f32*)(this_ + 0x10) + sCamOffset[*(s32*)(this_ + 0x238)][1],
                                 *(f32*)(this_ + 0x14));
        fn_8030C210(*(void**)(lbl_8053AB10 + 0x24), &at);
    }
    if (*(u8**)(this_ + 0x2e8) != 0) {
        (*(u8**)(this_ + 0x2e8))[0xbb] = this_[0x2f4];
    }
    if (*(u8**)(this_ + 0x2ec) != 0) {
        (*(u8**)(this_ + 0x2ec))[0xbb] = this_[0x2f4];
    }
}

struct Gnl2Layout {
    f32 x[6][4];
    f32 y[6][4];
    f32 dx[6][4];
    f32 dy[6][4];
    u16 eff[6][4];
};
extern const Gnl2Layout lbl_8046EA10;
extern "C" s32 Game_CountActivePlayers(void* game);
extern "C" void* GetAreaManager(void);
extern "C" u8 isRoomSwitchSet(void* mgr, s32 id);
extern "C" void* SpawnParticleEffect(u32 id, void* pos, u32 kind, s32 a, u32 b, u32 c, u32 d, u32 e, f32 scale);

// Sets up the point puzzle from its spawn parameter: layout (bits 0-4) and completion flag
// (bits 22-26). Unless the flag is already set, it places the four points and their link
// effects; layout 5 also gets two extra effects.
extern "C" void Gnl2_Init(Gnl2Actor* this_) {
    s32 i;
    this_->mLayout = this_->mParam & 0x1f;
    this_->mFlagId = (this_->mParam >> 22) & 0x1f;
    this_->unk_244 = (this_->mParam >> 7) & 1;
    this_->unk_23C = Game_CountActivePlayers(lbl_8053AAF8);
    for (i = 0; i < 4; i++) {
        this_->mPointEmitter[i] = 0;
        this_->mLinkEmitter[i] = 0;
    }
    this_->unk_2E8 = 0;
    this_->unk_2EC = 0;
    this_->mAlpha = 0xff;
    if (!isRoomSwitchSet(GetAreaManager(), this_->mFlagId)) {
        for (i = 0; i < 4; i++) {
            this_->mPointPos[i].x = this_->mPos.x + sPointX[this_->mLayout][i];
            this_->mPointPos[i].y = this_->mPos.y + sPointY[this_->mLayout][i];
            this_->mPointPos[i].z = 0.0f;
            this_->mPointTimer[i] = 0;
            this_->mPointWait[i] = 0;
            this_->mPointState[i] = 1;
            this_->mPointEmitter[i] = SpawnParticleEffect(this_->mRoom, &this_->mPointPos[i], 0x10a, 0, 0, 0, 0, 1, 1.0f);
        }
        if (this_->mLayout != 5) {
            for (i = 0; i < 4; i++) {
                this_->mLinkEffect[i] = sLinkEffect[this_->mLayout][i];
                if (sLinkEffect[this_->mLayout][i] != 0) {
                    JGeometry::TVec3<f32> linkPos(this_->mPointPos[i].x + sLinkX[this_->mLayout][i],
                                                  this_->mPointPos[i].y + sLinkY[this_->mLayout][i],
                                                  this_->mPointPos[i].z);
                    this_->mLinkEmitter[i] = SpawnParticleEffect(this_->mRoom, &linkPos, sLinkEffect[this_->mLayout][i], 1, 1, 0, 0, 1, 1.0f);
                }
            }
        }
        this_->mState = 0;
        this_->mTimer = 0;
        this_->mHome.set(this_->mPos);
    } else {
        this_->mHome.set(this_->mPos);
        this_->mState = 5;
    }
    if (this_->mLayout == 5) {
        JGeometry::TVec3<f32> effectPosA(80.0f + this_->mPos.x, 48.0f + this_->mPos.y, this_->mPos.z);
        this_->unk_2E8 = SpawnParticleEffect(this_->mRoom, &effectPosA, 0xc6, 0, 0, 0, 0, 1, 1.0f);
        JGeometry::TVec3<f32> effectPosB(80.0f + this_->mPos.x, 48.0f + this_->mPos.y, this_->mPos.z);
        this_->unk_2EC = SpawnParticleEffect(this_->mRoom, &effectPosB, 0xc7, 0, 0, 0, 0, 1, 1.0f);
    }
    this_->mElapsed = 0;
    if (this_->mLayout != 5) {
        fn_80457E54(gSoundMgr, 1);
    }
}
#include "JSystem/JAudio/JASFakeMatchFSA.h"
