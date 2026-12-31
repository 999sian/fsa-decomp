// Game TU 801DC264-801DCC98 (BOIT). Function bodies adapted from EverydaySimpleDev/FSA-Decomp (CC0).
// Only functions that re-verify byte-exact are included; the rest remain asm.
#include "Game/RegionalOffsets.h"
#include "types.h"
#include "JSystem/JGeometry.h"
extern "C" bool IsGbaRoom(s32 id);
extern "C" void fn_80307AC8(void* obj, u32 id, void* pos, u32 kind, u32 a, u32 b, s32 c);
extern "C" void Actor_DrawSobSprite(void* actor, void* res, u32 id, void* rec, s32 p5, u32 p6, u32 p7, f32 a, f32 b);
extern "C" void fn_801F2DB4(void* actor, u32 a, u32 b, u32 c);
extern "C" void fn_801D22A0(void* obj, u32 a, u32 b);
extern u8 lbl_80469AE4[];
extern const f32 lbl_8053F340;
extern const f32 lbl_8053F344;
extern const f32 lbl_8053F35C;

extern "C" {
}
extern f32 gZnljGravity;
extern "C" void fn_801CE2BC(void* this_);
struct ActorSlot37 {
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
    virtual void slot37();
};
extern "C" void __dt__5ActorFv(void* this_, int flag);
extern "C" void __dl__FPv(void* this_);
extern "C" void* LinkMgr_Get(void);
extern void* lbl_804A4F90[];
extern void* lbl_804A4808[];
extern void* lbl_8049CC34[];
extern "C" void* fn_801D0F40(void* this_);
extern "C" void* GetAreaManager(void);
extern "C" void AreaManager_ShakeRoom(void* mgr, s32 id, s32 a, f32 x, f32 y);
extern "C" void fn_80134DE4(void* game, s32 a, s32 b);
extern void* gGameContext;
extern "C" void Actor_PlaySound(void* this_, s32 p1, s32 p2);
extern "C" void fn_801DAD88(void* mgr);
extern "C" void fn_801DAF3C(void* mgr, void* p);
extern "C" void detach__5ActorFv(void* this_);
extern "C" void ItemBase_Init(void* this_);
extern "C" void AnmSeqCtrl_SetSequenceTable(void* ctrl, void* seqs, s32 num);
extern "C" void AnmSeqCtrl_SetSeq(void* ctrl, s32 seq, s32 mode, bool keep);
extern "C" void fn_801D1D60(void* ctrl);
extern void* lbl_8053A150[2];
extern const f32 lbl_8053F360;
extern const f32 lbl_8053F364;
extern const f32 lbl_8053F368;
extern const f32 lbl_8053F36C;
extern const f32 lbl_8053F370;

extern "C" void fn_801DC7D0(u8* this_) {
    switch (*(s32*)(this_ + 0x248)) {
    case 0:
        break;
    case 1:
        AreaManager_ShakeRoom(GetAreaManager(), *(s32*)(this_ + 0x4), 0, lbl_8053F360, lbl_8053F364);
        fn_80134DE4(gGameContext, 1, 0);
        if (*(s32*)(this_ + 0x24c) >= 60) {
            Actor_PlaySound(this_, 0x40055, 0);
            *(u16*)((u8*)LinkMgr_Get() + 0x84) &= ~1;
            fn_801DAD88(LinkMgr_Get());
            *(s32*)(this_ + 0x24c) = 0;
            *(s32*)(this_ + 0x248) = 2;
        }
        break;
    case 2:
        if (*(s32*)(this_ + 0x24c) >= 120) {
            detach__5ActorFv(this_);
        }
        break;
    }
}

extern "C" void fn_801DC89C(u8* this_) {
    ItemBase_Init(this_);
    *(f32*)(this_ + 0x60) = lbl_8053F368;
    *(f32*)(this_ + 0x64) = lbl_8053F36C;
    *(f32*)(this_ + 0x68) = lbl_8053F370;
    *(f32*)(this_ + 0x6c) = lbl_8053F370;
    *(f32*)(this_ + 0x80) = lbl_8053F340;
    *(f32*)(this_ + 0x84) = lbl_8053F340;
    *(f32*)(this_ + 0x88) = lbl_8053F35C;
    *(f32*)(this_ + 0x8c) = lbl_8053F35C;
    *(u32*)(this_ + 0xb0) = 0x40004;
    *(s32*)(this_ + 0x98) = 2;
    *(u32*)(this_ + 0x230) |= 0x2a0;
    *(s32*)(this_ + 0x108) = 1000;
    *(s32*)(this_ + 0x244) = *(s32*)(this_ + 0x108);
    *(s32*)(this_ + 0x114) = 2;
    this_[0x196] = 1;
    *(s32*)(this_ + 0x248) = 0;
    *(s32*)(this_ + 0x24c) = 0;
    *(s32*)(this_ + 0x250) = -1;
    *(f32*)(this_ + 0x254) = lbl_8053F344;
    *(f32*)(this_ + 0x258) = lbl_8053F344;
    AnmSeqCtrl_SetSequenceTable(this_ + 0x270, lbl_8053A150, 2);
    AnmSeqCtrl_SetSeq(this_ + 0x270, 0, 2, false);
    fn_801D1D60(this_ + 0x270);
    fn_801DAF3C(LinkMgr_Get(), *(void**)(this_ + 0x198));
}


extern "C" u8 fn_801DC264(void* thisPtr)
{
    char* t = (char*)thisPtr;
    s32 total;
    u8 result = 0;
    if (*(s32*)(t + 0x278) == 1) {
        total = *(s32*)(t + 0xdc);
        s32 elapsed = *(s32*)(t + 0xd8);
        s32 remain = total - 25;
        if (elapsed > remain || total < 25) {
            if (total < 25) {
                result = (u8)(elapsed * 255 / total);
            } else {
                result = (u8)((elapsed - remain) * 255 / 25);
            }
        }
    }
    return result;
}

extern "C" void fn_801DC758(void* thisPtr)
{
    f32 zero = lbl_8053F344;
    *(f32*)((char*)thisPtr + 0x3c) = zero;
    *(f32*)((char*)thisPtr + 0x44) = zero;
    if (*(s32*)((char*)thisPtr + 0x248) == 2) {
        f32 kick = __fabsf(gZnljGravity);
        f32 vy = *(f32*)((char*)thisPtr + 0x40);
        *(f32*)((char*)thisPtr + 0x40) = vy + kick;
    } else {
        *(f32*)((char*)thisPtr + 0x40) = zero;
    }
}

extern "C" void fn_801DC2D4(u8* this_) {
    if (IsGbaRoom(*(s32*)(this_ + 0x4))) {
        fn_80307AC8(*(void**)(this_ + 0x198), *(u32*)(this_ + 0x4), this_ + 0xc, *(s32*)(this_ + 0x280) + 0xe3, 0, 0, -1);
    } else {
        Actor_DrawSobSprite(this_, lbl_80469AE4, *(s32*)(this_ + 0x280) + 0xe3, 0, -1, 0, 0, lbl_8053F340, lbl_8053F340);
    }
}

extern "C" int fn_801DC364(u8* this_) {
    if (*(f32*)(this_ + 0x68) - *(f32*)(this_ + 0x60) > lbl_8053F344 && *(f32*)(this_ + 0x6c) - *(f32*)(this_ + 0x64) > lbl_8053F344) {
        fn_801F2DB4(this_, *(u32*)(this_ + 0x1a0), 'NULL', 0);
    }
    return 0;
}


extern const f32 lbl_8053F340;
struct BoitRandom {
    u32 seed;
    u32 get() {
        seed = seed * 0x19660d + 0x3c6ef35f;
        return seed;
    }
    f32 get_ufloat_1() {
        union { f32 f; u32 s; } out;
        out.s = (get() >> 9) | 0x3f800000;
        return out.f - lbl_8053F340;
    }
};
struct BoitGame { u8 pad[GAME_RNG_SEED]; BoitRandom rnd; };

struct BoitRupy {
    u8 pad[0x3c];
    JGeometry::TVec3<f32> mVel;
};

extern "C" s32 Actor_FindOverlappingPlayer(void* this_, s32 a, s32* out, s32 b, s32 player);
extern "C" void fn_8023B6CC(s32 player);
extern "C" void* GetPlayerPosition(s32 player);
extern "C" bool Actor_ApplyHit(void* this_, s32 a, void* pos, s32 b, s32 v, s32 player);
extern "C" void* GetActorPool(void);
extern "C" s32 Actor_Spawn(void* mgr, u32 kind, s32 room, void* pos, s32 n);
extern "C" void* ActorPool_GetByHandle(void* mgr, s32 id);
extern "C" void fn_801DADD0(void* mgr);
extern const f32 lbl_8053F348;
extern const f32 lbl_8053F34C;
extern const f32 lbl_8053F350;
extern const f32 lbl_8053F354;
extern const f32 lbl_8053F358;

union BoitRandomFloat { f32 f; u32 s; };

// Throws a rupee upwards with a small sideways spread.
static inline void BoitTossUp(JGeometry::TVec3<f32>& vel) {
    BoitRandomFloat ux;
    BoitRandomFloat uy;
    f32 rand;
    f32 one;
    f32 spread;
    f32 two;
    f32 x;
    f32 y;
    BoitGame* gy = (BoitGame*)gGameContext;
    gy->rnd.seed = gy->rnd.seed * 0x19660d + 0x3c6ef35f;
    uy.s = (gy->rnd.seed >> 9) | 0x3f800000;
    rand = uy.f;
    one = lbl_8053F340;
    spread = lbl_8053F348;
    two = lbl_8053F34C;
    y = lbl_8053F350;
    f32 zero = lbl_8053F344;
    rand -= one;
    y = y - two * rand;
    BoitGame* gx = (BoitGame*)gGameContext;
    gx->rnd.seed = gx->rnd.seed * 0x19660d + 0x3c6ef35f;
    ux.s = (gx->rnd.seed >> 9) | 0x3f800000;
    x = ux.f;
    x -= one;
    x = two * x - one;
    x = spread * x;
    vel.set(x, y, zero);
}

// Scatters a rupee in a random direction.
static inline void BoitScatter(JGeometry::TVec3<f32>& vel) {
    BoitRandomFloat ux;
    BoitRandomFloat uy;
    BoitRandomFloat uz;
    BoitGame* gx;
    BoitGame* gy;
    BoitGame* gz;
    f32 one;
    f32 spread;
    f32 two;
    f32 rand;
    f32 randX;
    f32 x;
    f32 y;
    f32 z;
    gz = (BoitGame*)gGameContext;
    gz->rnd.seed = gz->rnd.seed * 0x19660d + 0x3c6ef35f;
    uz.s = (gz->rnd.seed >> 9) | 0x3f800000;
    one = lbl_8053F340;
    spread = lbl_8053F354;
    two = lbl_8053F34C;
    z = lbl_8053F358;
    rand = uz.f;
    rand -= one;
    z = z * rand + z;
    gy = (BoitGame*)gGameContext;
    gy->rnd.seed = gy->rnd.seed * 0x19660d + 0x3c6ef35f;
    uy.s = (gy->rnd.seed >> 9) | 0x3f800000;
    rand = uy.f;
    rand -= one;
    rand = two * rand - one;
    y = spread * rand;
    gx = (BoitGame*)gGameContext;
    gx->rnd.seed = gx->rnd.seed * 0x19660d + 0x3c6ef35f;
    ux.s = (gx->rnd.seed >> 9) | 0x3f800000;
    randX = ux.f;
    x = randX - one;
    x = two * x - one;
    x = spread * x;
    vel.x = x;
    vel.y = y;
    vel.z = z;
}

#pragma opt_propagation off
#pragma opt_common_subs off
// Rupee box hit check: for each player whose attack hits the box, spawn a rupee
// (tossed up or scattered, by a per-room flag); on any hit, stop the box, play its
// hit animation and sound. Returns whether it was hit.
extern "C" bool Boit_CheckHit(u8* this_) {
    bool hit = false;
    if (*(f32*)(this_ + 0x68) - *(f32*)(this_ + 0x60) > lbl_8053F344
        && *(f32*)(this_ + 0x6c) - *(f32*)(this_ + 0x64) > lbl_8053F344)
    {
        for (s32 player = 0; player < 4; player++) {
            s32 hitType;
            s32 handle;
            if (Actor_FindOverlappingPlayer(this_, 0, &hitType, 1, player) == player) {
                fn_8023B6CC(player);
                if (Actor_ApplyHit(this_, 0, GetPlayerPosition(player), 0, hitType, player)) {
                    hit = true;
                    this_[0x2a8]++;
                    s32 room = *(s32*)(this_ + 0x4);
                    u8 tossUp = *(u8*)((u8*)GetAreaManager() + 0x131df + room);
                    u32 kind = 'RUPY' & 0xffff0000;
                    handle = Actor_Spawn(GetActorPool(), kind + 0x5059, *(s32*)(this_ + 0x4), this_ + 0xc, 2);
                    if (handle >= 0) {
                        BoitRupy* rupy = (BoitRupy*)ActorPool_GetByHandle(GetActorPool(), handle);
                        if (rupy != NULL) {
                            JGeometry::TVec3<f32> scatterVel;
                            JGeometry::TVec3<f32> tossVel;
                            if (tossUp) {
                                BoitTossUp(tossVel);
                                rupy->mVel = tossVel;
                            } else {
                                BoitScatter(scatterVel);
                                rupy->mVel = scatterVel;
                            }
                        }
                    }
                }
            }
        }
        if (hit) {
            *(s32*)(this_ + 0xf8) = 0;
            *(f32*)(this_ + 0x3c) = lbl_8053F344;
            *(f32*)(this_ + 0x40) = lbl_8053F344;
            *(f32*)(this_ + 0x44) = lbl_8053F344;
            *(f32*)(this_ + 0x14) = lbl_8053F344;
            AnmSeqCtrl_SetSeq(this_ + 0x270, 1, 0, false);
            Actor_PlaySound(this_, 0x40054, 0);
            fn_801DADD0(LinkMgr_Get());
        }
    }
    return hit;
}
#pragma opt_common_subs reset
#pragma opt_propagation reset
extern "C" void fn_801DC6B4(u8* this_) {
    fn_801D22A0(this_ + 0x270, 0, 2);
    if (this_[0x2a8] >= 10) {
        *(f32*)(this_ + 0x60) = lbl_8053F340;
        *(f32*)(this_ + 0x64) = lbl_8053F340;
        *(f32*)(this_ + 0x68) = lbl_8053F35C;
        *(f32*)(this_ + 0x6c) = lbl_8053F35C;
        *(f32*)(this_ + 0x70) = *(f32*)(this_ + 0x60);
        *(f32*)(this_ + 0x74) = *(f32*)(this_ + 0x64);
        *(f32*)(this_ + 0x78) = *(f32*)(this_ + 0x68);
        *(f32*)(this_ + 0x7c) = *(f32*)(this_ + 0x6c);
        *(u32*)(this_ + 0xb0) = 0;
        *(u16*)((u8*)LinkMgr_Get() + 0x84) |= 1;
        *(s32*)(this_ + 0x24c) = 0;
        *(s32*)(this_ + 0x248) = 1;
    }
}

extern "C" void fn_801DC790(void* this_) {
    u32 flags = *(u32*)((char*)this_ + 0x230);
    if ((flags & 7) == 0) {
        fn_801CE2BC(this_);
    } else {
        ((ActorSlot37*)this_)->slot37();
    }
}

extern "C" void* fn_801DC990(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        char* p = (char*)this_;
        *(void**)p = lbl_804A4F90;
        void* singleton = LinkMgr_Get();
        *(s32*)((char*)singleton + 0x4) = -1;
        if (this_ != 0) {
            *(void**)p = lbl_804A4808;
            if (p + 0x270 != 0) {
                if (p + 0x294 != 0) {
                    *(void**)(p + 0x294) = lbl_8049CC34;
                }
            }
            __dt__5ActorFv(this_, 0);
        }
        if (freeFlag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

extern "C" void* fn_801DCA30(void* this_) {
    fn_801D0F40(this_);
    *(void**)this_ = lbl_804A4F90;
    *(u8*)((char*)this_ + 0x2a8) = 0;
    return this_;
}

// The compiler generates a static initializer to register destructors for the nine shared JAS pools.
#include "JSystem/JAudio/JASFakeMatchFSA.h"
