// Game TU 801D46FC-801D6CEC (BOGF). Function bodies adapted from EverydaySimpleDev/FSA-Decomp (CC0).
// Only functions that re-verify byte-exact are included; the rest remain asm.
#include "types.h"
#include "Game/ItemBase.h"
#include "Game/BogfVortex.h"
#include "Game/RegionalOffsets.h"
#include "JSystem/JMath/JMath.h"
#include "JSystem/JGeometry.h"
#include "JSystem/JKernel/JKRArchive.h"
#include "Game/BogfVortex.h"

extern "C" u8* GetAreaManager(void);
extern u8* gGraphicsMgr;
extern struct BogfGame* gGameContext;

extern "C" void __dt__5ActorFv(void* this_, int flag);
extern "C" void __dl__FPv(void* this_);
extern "C" void __dt__11Tu6CECGroupFv(void* this_, s32 flag);
extern "C" void dtor_801EB8CC(void* this_, s32 flag);
extern "C" void dtor_80217F80(void* this_, s32 flag);
extern void* lbl_804A4958[];
extern void* lbl_804A4808[];
extern void* lbl_8049CC34[];
extern "C" {
}
extern "C" void fn_801D1C18(void* subObj);
extern void* gSoundMgr;
extern "C" s32 Sound_StopBgm(void* mgr, s32 handle);
extern "C" void fn_801D7874(void* slot);
extern "C" void fn_8021BD18(void* subObj, s32 arg);
extern "C" void fn_801D789C(void* child);
extern "C" s32 RandomInt(s32 id);
extern "C" void fn_801E4D54(void* this_);
extern "C" void fn_801E4618(void* this_, JGeometry::TVec2<f32>* out, bool id);
extern "C" void fn_801D7638(void* p);
extern "C" void fn_801D76B4(void* p);
extern "C" void fn_80217A74(void* p);
extern "C" void fn_80217DE8(void* p);
extern "C" void fn_80217BC8(void* p);
extern "C" void fn_80217AB8(void* p);
extern "C" void fn_80217ED4(void* p);
extern "C" void fn_801E6A84(void* p, s32 arg);
extern "C" void detach__5ActorFv(void* this_);
extern "C" void fn_801D74E0(void* a, void* b, s32 c);
extern "C" void AnmSeqCtrl_SetSeq(void* p, s32 a, s32 b, s32 c);
extern "C" u8 fn_801E44CC(void* p, const void* a, void* b, void* n);
extern "C" void fn_801CDCD0(void* p, s32 a, void* b, s32 c);
extern const f32 lbl_8053F0DC;
extern const f32 lbl_8053F0F8;
extern const f32 lbl_8053F104;
extern const f32 lbl_8053F110;
extern const f32 lbl_8053F12C;
extern const f32 lbl_8053F130;

extern "C" void* fn_801D46FC(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        char* p = (char*)this_;
        *(void**)p = lbl_804A4958;
        if (p + 0x568 != 0) {
            char* q = p + 0x578;
            if (q != 0) {
                if (q + 0x24 != 0) {
                    *(void**)(p + 0x59c) = lbl_8049CC34;
                }
            }
        }
        __dt__11Tu6CECGroupFv(p + 0x4c4, -1);
        dtor_801EB8CC(p + 0x464, -1);
        dtor_80217F80(p + 0x448, -1);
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

extern "C" void fn_801D47D8(void)
{
}

extern "C" u8 fn_801CD228(s32 id);
extern "C" void* GetActorPool(void);
extern "C" s32 fn_801F68E0(void);
extern "C" void fn_801F6884(void* p);
extern "C" u8 Actor_CanTargetPlayer(u8* this_, s32 i);
extern "C" void Bogf_UpdateHorizontalVelocity(u8* this_);
extern "C" void fn_801E4D74(void* this_);
extern "C" bool IsGbaRoom(s32 id);
extern "C" void fn_801D5D84(u8* this_, s32 state);
extern "C" void fn_80217CD8(void* p);

extern "C" void fn_801D4A84(u8* this_) {
    if (*(s32*)(this_ + 0x248) == 5) {
        fn_801E4D74(this_);
    }
    if (*(u32*)(this_ + 0x230) & 0x8000) {
        *(volatile u32*)(this_ + 0x230) &= 0xFFFF7FFF;
        if (IsGbaRoom(*(s32*)(this_ + 0x4))) {
            fn_801D5D84(this_, 0x15);
        } else {
            fn_801D5D84(this_, 0x17);
        }
    } else if (*(s32*)(this_ + 0x248) == 0xb) {
        if (IsGbaRoom(*(s32*)(this_ + 0x4))) {
            fn_801D5D84(this_, 0xf);
        } else {
            fn_80217CD8(this_ + 0x448);
            fn_801D5D84(this_, 0xc);
        }
    } else if (IsGbaRoom(*(s32*)(this_ + 0x4))) {
        switch (*(s32*)(this_ + 0x248)) {
        case 0x11:
            break;
        case 0xf:
        case 0x10:
        case 0x12:
        case 0x13:
        case 0x14:
            fn_801D5D84(this_, 0xa);
            break;
        }
    } else if (*(s32*)(this_ + 0x108) > 0 && *(s32*)(this_ + 0x248) != 0x17) {
        fn_80217CD8(this_ + 0x448);
    }
}

extern const f32 lbl_8053F0C8;
extern const f32 lbl_8053F0E0;
extern const f32 lbl_8053F0E4;
extern const f32 lbl_8053F0E8;
extern const f32 lbl_8053F0EC;
extern const f32 lbl_8053F0F0;

extern "C" void fn_801D4BAC(u8* this_) {
    Bogf_UpdateHorizontalVelocity(this_);
    switch (*(s32*)(this_ + 0x248)) {
    case 1:
        *(f32*)(this_ + 0x44) = lbl_8053F0E0;
        break;
    case 6:
        *(f32*)(this_ + 0x44) = lbl_8053F0E4;
        break;
    case 8:
        *(f32*)(this_ + 0x44) += lbl_8053F0E8;
        break;
    default:
        *(f32*)(this_ + 0x44) = lbl_8053F0C8;
        break;
    }
    if (*(s32*)(this_ + 0x248) == 5) {
        *(s16*)(this_ + 0x5d4) += 0x300;
        *(f32*)(this_ + 0x14) = lbl_8053F0F0 * JMASSin(*(s16*)(this_ + 0x5d4)) + lbl_8053F0EC;
    }
}

extern "C" void fn_801D5338(void* this_) {
    s32 state = *(s32*)((char*)this_ + 0x248);
    if (state == 0xb) {
        goto skip;
    }
    if (state < 0xb) {
        if (state >= 8) {
            goto call;
        }
        if (state >= 6) {
            goto skip;
        }
        goto call;
    } else {
        if (state >= 0x1b) {
            goto call;
        }
        if (state >= 0x17) {
            goto skip;
        }
        goto call;
    }
call:
    fn_801D1C18((char*)this_ + 0x270);
skip:
    return;
}

extern "C" s32 Sound_StartBgm(void* mgr, s32 handle, s32 a, s32 b);
extern "C" void fn_801D5B70(u8* this_);
extern "C" s32 Actor_FindPlayerInRange(void* this_, void* pos, f32 range);
extern "C" void fn_801D72C0(void* p, void* pos);
extern "C" void fn_801D70BC(void* p, void* pos, s32 player);
extern "C" void fn_80134DE4(void* game, s32 a, s32 b);
extern "C" void fn_801E667C(void* p);
extern "C" void fn_80217A30(void* p);
extern "C" void fn_802179EC(void* p);
extern "C" void fn_80217874(void* p, f32 t);
extern "C" void fn_8021775C(void* p, f32 t);
extern "C" void Actor_PlaySound(void* this_, s32 p1, s32 p2);
extern "C" void fn_801E4790(void*, bool);
extern const f32 lbl_8053F0CC;
extern const f32 lbl_8053F108;
extern const f32 lbl_8053F114;
struct BogfSlot {
    u8 mActive;
    u8 pad[0x17];
};
struct BogfSlots {
    u8 pad[0x2a8];
    BogfSlot mSlots[4];
};
// Picks a random player other than the current target whose slot is free.
static inline s32 bogfPickPlayer(u8* this_) {
    s32 out[4];
    s32* list = out;
    s32 pick = -1;
    s32 count = 0;
    for (s32 i = 0; i < 4; i++) {
        if (i != *(s32*)(this_ + 0x5b0) && ((BogfSlots*)this_)->mSlots[i].mActive == 0 && Actor_CanTargetPlayer(this_, i)) {
            list[count] = i;
            count++;
        }
    }
    if (count > 0) {
        pick = out[RandomInt(count)];
    }
    return pick;
}
extern "C" void fn_801D5390(u8* this_) {
    switch (*(u32*)(this_ + 0x248)) {
    case 0:
        if (fn_801CD228(*(s32*)(this_ + 0x4))) {
            GetActorPool();
            if (fn_801F68E0() != 0) {
                fn_801D5D84(this_, 1);
            }
        }
        break;
    case 1:
        if (*(f32*)(this_ + 0x14) <= 90.0f) {
            *(f32*)(this_ + 0x14) = 90.0f;
            fn_801D5D84(this_, 2);
        }
        break;
    case 2:
        if (*(s32*)(this_ + 0x24c) >= 0xb4) {
            fn_801D5D84(this_, 3);
        }
        break;
    case 3:
        if (*(s32*)(this_ + 0x24c) >= 0x3c) {
            fn_801F6884(GetActorPool());
            Sound_StartBgm(gSoundMgr, 0x1000004, 1, 0);
            fn_801D5D84(this_, 4);
        }
        break;
    case 4:
        if (*(s32*)(this_ + 0x24c) >= *(s32*)(this_ + 0x250)) {
            *(s32*)(this_ + 0x5b0) = bogfPickPlayer(this_);
            fn_801D5D84(this_, 5);
        }
        break;
    case 5:
        if (*(s32*)(this_ + 0x5b0) != -1 && (((BogfSlots*)this_)->mSlots[*(s32*)(this_ + 0x5b0)].mActive != 0 || !Actor_CanTargetPlayer(this_, *(s32*)(this_ + 0x5b0)))) {
            *(s32*)(this_ + 0x5b0) = bogfPickPlayer(this_);
            fn_801D5D84(this_, 5);
        } else if (*(s32*)(this_ + 0x24c) >= *(s32*)(this_ + 0x250)) {
            s32 pick = bogfPickPlayer(this_);
            if (*(s32*)(this_ + 0x5b0) != -1 || pick != -1) {
                *(s32*)(this_ + 0x5b0) = pick;
                fn_801D5D84(this_, 5);
            }
        }
        break;
    case 6:
        if (*(f32*)(this_ + 0x14) >= 500.0f) {
            *(f32*)(this_ + 0x14) = 500.0f;
            fn_801D5D84(this_, 7);
        }
        break;
    case 7:
        if (!(*(u32*)(this_ + 0x230) & 1) && *(s32*)(this_ + 0x24c) >= 0x1e) {
            fn_801D5D84(this_, 8);
        }
        break;
    case 8:
        if (*(f32*)(this_ + 0x14) <= 31.9f) {
            *(f32*)(this_ + 0x14) = 31.9f;
            fn_801D5D84(this_, 9);
        }
        break;
    case 9:
        if (*(s32*)(this_ + 0x24c) >= 0x78) {
            fn_801D5D84(this_, 0xa);
        }
        break;
    case 10:
        fn_801D5B70(this_);
        break;
    case 11:
        if (*(s32*)(this_ + 0x24c) >= 0xb4) {
            if (IsGbaRoom(*(s32*)(this_ + 0x4))) {
                fn_801D5D84(this_, 0xf);
            } else {
                fn_80217CD8(this_ + 0x448);
                fn_801D5D84(this_, 0xc);
            }
        }
        break;
    case 12:
        if (*(s32*)(this_ + 0x24c) >= *(s32*)(this_ + 0x250)) {
            fn_801D5D84(this_, 0xd);
        }
        break;
    case 13:
        if (this_[0x5cf] != 0) {
            this_[0x5cf]--;
            if (this_[0x5cf] == 0) {
                fn_801D72C0(this_ + 0x4c4, this_ + 0xc);
                Actor_PlaySound(this_, 0x40060, 0);
                fn_801D5D84(this_, 0xe);
            }
        } else if (*(f32*)(this_ + 0x3c) < 0.001f && *(f32*)(this_ + 0x40) < 0.001f) {
            this_[0x5cf] = 10;
        }
        break;
    case 14:
        if (*(s32*)(this_ + 0x24c) >= 6) {
            if (this_[0x5d0] != 0 && (*(u32*)(this_ + 0x230) & 0x10000)) {
                this_[0x5d0]--;
            }
            fn_801D5D84(this_, 0xa);
        }
        break;
    case 15:
        if (this_[0x5cf] != 0) {
            this_[0x5cf]--;
            if (this_[0x5cf] == 0) {
                fn_801D70BC(this_ + 0x4c4, this_ + 0xc, Actor_FindPlayerInRange(this_, this_ + 0xc, 0.0f));
                Actor_PlaySound(this_, 0x40069, 0);
                fn_801D5D84(this_, 0x10);
            }
        } else if (*(f32*)(this_ + 0x3c) < 0.001f && *(f32*)(this_ + 0x40) < 0.001f) {
            this_[0x5cf] = 10;
        }
        break;
    case 16:
        if (*(s32*)(this_ + 0x24c) >= 6) {
            if (this_[0x5d0] != 0 && (*(u32*)(this_ + 0x230) & 0x10000)) {
                this_[0x5d0]--;
            }
            fn_801D5D84(this_, 0xa);
        }
        break;
    case 17:
        if (*(s32*)(this_ + 0x24c) >= 0xf) {
            fn_801D5D84(this_, 0x12);
        }
        break;
    case 18:
        if (*(s32*)(this_ + 0x24c) >= 0xf) {
            fn_801D5D84(this_, 0x13);
        }
        break;
    case 19:
        if (*(s32*)(this_ + 0x24c) >= 0x32) {
            fn_801D5D84(this_, 0x14);
        }
        break;
    case 20:
        if (*(s32*)(this_ + 0x24c) >= 0xf) {
            fn_801D5D84(this_, 0xa);
        }
        break;
    case 21:
        if (__fabsf(*(f32*)(this_ + 0xc) - *(f32*)(this_ + 0x5ec)) < 0.1f &&
            __fabsf(*(f32*)(this_ + 0x10) - *(f32*)(this_ + 0x5f0)) < 0.1f) {
            fn_801D5D84(this_, 0x16);
        }
        break;
    case 22:
        if (__fabsf(*(f32*)(this_ + 0xc) - *(f32*)(this_ + 0x5f4)) < 0.1f &&
            __fabsf(*(f32*)(this_ + 0x10) - *(f32*)(this_ + 0x5f8)) < 0.1f) {
            fn_801D5D84(this_, 0x17);
        }
        break;
    case 23:
        if (*(s32*)(this_ + 0x24c) >= 0x32) {
            *(s32*)(this_ + 0x5b4) = 0;
            *(s32*)(this_ + 0x5b8) = RandomInt(4);
            *(f32*)(this_ + 0x5bc) = *(f32*)(this_ + 0x600);
            *(f32*)(this_ + 0x5c0) = *(f32*)(this_ + 0x604);
            *(s32*)(this_ + 0x4) = *(s32*)(this_ + 0x5fc);
            *(JGeometry::TVec3<f32>*)(this_ + 0xc) = *(JGeometry::TVec3<f32>*)(this_ + 0x600);
            *(JGeometry::TVec3<f32>*)(this_ + 0x18) = *(JGeometry::TVec3<f32>*)(this_ + 0x600);
            fn_801E4790(this_, IsGbaRoom(*(s32*)(this_ + 0x4)));
            if (IsGbaRoom(*(s32*)(this_ + 0x4))) {
                this_[0x5d0] = RandomInt(4) + 3;
                fn_80217A30(this_ + 0x448);
            } else {
                this_[0x5d0] = RandomInt(2) + 1;
                fn_802179EC(this_ + 0x448);
                fn_80217DE8(this_ + 0x448);
                fn_80217CD8(this_ + 0x448);
            }
            fn_801D5D84(this_, 0xa);
        } else if (IsGbaRoom(*(s32*)(this_ + 0x5fc))) {
            fn_80217874(this_ + 0x448, (f32)(0x32 - *(s32*)(this_ + 0x24c)));
        } else {
            fn_8021775C(this_ + 0x448, (f32)(0x32 - *(s32*)(this_ + 0x24c)));
        }
        break;
    case 24:
        GetActorPool();
        if (fn_801F68E0() != 0) {
            fn_80134DE4(gGameContext, 3, 0);
            fn_801D5D84(this_, 0x19);
        }
        break;
    case 25:
        if (*(s32*)(this_ + 0x24c) >= 0x1c2) {
            fn_801D5D84(this_, 0x1a);
        } else if (*(s32*)(this_ + 0x24c) == 0xc8) {
            this_[0x11d] = 0;
        }
        break;
    case 26:
        fn_801E667C(this_ + 0x568);
        break;
    }
}

extern "C" s32 fn_801D652C(void) {
    return Sound_StopBgm(gSoundMgr, 0x3c);
}

extern "C" void ItemBase_Init(void*);
extern "C" void fn_801E4758(void*);
extern "C" void EffectRing_InitParams(void*);
extern "C" void EffectRing_Start(void*, s32, void*);
extern "C" void AnmSeqCtrl_SetSequenceTable(void*, const char*, s32);
extern "C" void fn_801D1D60(void*);
extern "C" void fn_802D7440(void*, s32);
extern "C" void fn_80304C10(s32, const char*, u32, s32, s32);
extern "C" void SpriteMgr_LoadSch(void*, void*, s32, s32, s32, s32);
extern const char lbl_8053A138[8];
extern const char lbl_804694C0[];
#pragma opt_propagation off
// BOGF init: decodes the spawn parameter (+0x90) into its area rectangle and sizes, sets up
// collision/priority, the effect ring, the animation sequence, and loads the GBA sprite schedule
// "gb_ch_obj_tr_sch5.szs" for all four players.
extern "C" void fn_801D6554(u8* p) {
    char ringParams[0x28];
    s32 player;
    ItemBase_Init(p);
    // low nibble of the spawn parameter: variant (0, or 8 and up)
    *(s32*)(p + 0x5dc) = *(u32*)(p + 0x90) & 0xf;
    if (*(s32*)(p + 0x5dc) != 0) *(s32*)(p + 0x5dc) += 7;
    // area origin in 8-pixel tiles, plus a half-tile offset
    u32 spawnParam = *(u32*)(p + 0x90);
    f32 tileSize = 8.0f;
    f32 originY = (f32)((spawnParam >> 13) & 0x1f8);
    f32 originX = (f32)((spawnParam >> 21) & 0x1f8);
    *(f32*)(p + 0x5e0) = tileSize + originX;
    *(f32*)(p + 0x5e4) = tileSize + originY;
    // area size in tiles
    *(u8*)(p + 0x5e8) = (*(u32*)(p + 0x90) >> 10) & 0x3f;
    *(u8*)(p + 0x5e9) = (*(u32*)(p + 0x90) >> 4) & 0x3f;
    fn_801E4790(p, 0);
    fn_801E4758(p);
    *(s32*)(p + 0xb0) = 0;
    *(s32*)(p + 0x98) = 2;
    *(u32*)(p + 0x230) |= 0x320;
    *(s32*)(p + 0x114) = 2;      // hit type
    *(s32*)(p + 0x108) = 1000;   // priority
    *(s32*)(p + 0x244) = *(s32*)(p + 0x108);
    *(u8*)(p + 0x196) = 1;
    *(f32*)(p + 0x54) = 1.7f;    // scale
    *(f32*)(p + 0x58) = 1.7f;
    *(f32*)(p + 0x5c) = 1.7f;
    // remember the spawn position, then lift the actor
    *(f32*)(p + 0x60c) = *(f32*)(p + 0xc);
    *(f32*)(p + 0x610) = *(f32*)(p + 0x10);
    *(f32*)(p + 0x614) = *(f32*)(p + 0x14);
    *(f32*)(p + 0x14) = 500.0f;
    // effect ring at +0x464: default parameters with both modes set to 1
    EffectRing_InitParams(ringParams);
    *(s32*)(ringParams + 0) = 1;
    *(s32*)(ringParams + 4) = 1;
    *(s32*)(p + 0x470) = 1;
    *(s32*)(p + 0x474) = *(s32*)(ringParams + 4);
    *(f32*)(p + 0x478) = *(f32*)(ringParams + 8);
    *(f32*)(p + 0x47c) = *(f32*)(ringParams + 12);
    *(f32*)(p + 0x480) = *(f32*)(ringParams + 16);
    *(f32*)(p + 0x484) = *(f32*)(ringParams + 20);
    *(f32*)(p + 0x488) = *(f32*)(ringParams + 24);
    *(f32*)(p + 0x48c) = *(f32*)(ringParams + 28);
    *(f32*)(p + 0x490) = *(f32*)(ringParams + 32);
    *(s16*)(p + 0x494) = *(s16*)(ringParams + 36);
    EffectRing_Start(p + 0x464, *(s32*)(p + 4), p + 0xc);
    *(s32*)(p + 0x5d8) = *(s32*)(p + 4);
    *(s32*)(p + 0x5b8) = RandomInt(4);
    *(f32*)(p + 0x5bc) = *(f32*)(p + 0xc);
    *(f32*)(p + 0x5c0) = *(f32*)(p + 0x10);
    // exit point: right of the area at its top, and the same x 32 units higher
    f32 areaTop = *(f32*)(p + 0x5e4);
    *(f32*)(p + 0x5ec) = 32.0f + (8.0f * (f32)*(u8*)(p + 0x5e8) + *(f32*)(p + 0x5e0));
    *(f32*)(p + 0x5f0) = areaTop;
    f32 exitTop = -32.0f + *(f32*)(p + 0x5e4);
    *(f32*)(p + 0x5f4) = *(f32*)(p + 0x5ec);
    *(f32*)(p + 0x5f8) = exitTop;
    if (((u8*)gGameContext)[0x7e]) *(u8*)(p + 0x5cc) = 6;
    else *(u8*)(p + 0x5cc) = 3;
    // state machine: state 0, no pending state
    *(s32*)(p + 0x248) = 0;
    *(s32*)(p + 0x24c) = 0;
    *(s32*)(p + 0x250) = -1;
    *(f32*)(p + 0x254) = 0.0f;
    *(f32*)(p + 0x258) = 0.0f;
    AnmSeqCtrl_SetSequenceTable(p + 0x270, lbl_8053A138, 2);
    AnmSeqCtrl_SetSeq(p + 0x270, 0, 2, 0);
    fn_801D1D60(p + 0x270);
    fn_802D7440(GetAreaManager(), 0);
    for (player = 0; player < 4; player++) fn_80304C10(player, lbl_804694C0, 0x6017000, 1, 0);
    void* archive = *(void**)((char*)gGameContext + GAME_UI_ARCHIVE);
    void* schedule = ((JKRArchive*)archive)->getResource('SCH ', lbl_804694C0);
    SpriteMgr_LoadSch(*(void**)(gGraphicsMgr + 0x20), schedule, 0, 0, 0x7000, 0);
}
#pragma opt_propagation reset
extern "C" void* dtor_801D69FC(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        char* p = (char*)this_;
        if (p + 0x10 != 0) {
            if (p + 0x34 != 0) {
                *(void**)(p + 0x34) = lbl_8049CC34;
            }
        }
        if (freeFlag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

extern "C" void* fn_801D6A58(void* slot) {
    fn_801D7874(slot);
    return slot;
}

extern "C" void* fn_801D6A88(void* slot) {
    fn_8021BD18((char*)slot + 0xc, 2);
    fn_801D789C(slot);
    return slot;
}

extern "C" void* fn_801D0F40(void* this_);
extern "C" void __construct_array(void* ptr, void* ctor, void* dtor, u32 size, u32 n);
extern "C" void fn_80218020(void* p);
extern "C" void fn_801EB950(void* p);
extern "C" void __ct__11Tu6CECGroupFv(void* p);
extern "C" void fn_801E4B0C(void* p);
extern "C" void fn_801E6AB8(void* p);


extern "C" void Actor_PlaySound(void* this_, s32 p1, s32 p2);
extern "C" void UpdateEffectRing(void* p, Vec* pos);
extern "C" u8 fn_801EB648(void* p);
extern "C" void fn_801E5754(void* this_);
extern "C" void fn_801E4D88(void* this_);
extern "C" void BGBLGroup_Update(void* p, void* pos);
extern "C" void fn_801CE2BC(void* this_, void* arg);
extern "C" void fn_8021798C(void* p);

extern "C" void fn_801D5180(u8* this_, void* arg) {
    if (!(*(u32*)(this_ + 0x230) & 0x2000)) {
        switch (*(s32*)(this_ + 0x248)) {
        case 1:
        case 2:
        case 3:
            Actor_PlaySound(this_, 0x4005e, 0);
            break;
        }
        if (this_[0x5ce] != 0) {
            this_[0x5ce]--;
            if (this_[0x5ce] == 0) {
                *(u32*)(this_ + 0x230) |= 0x4000;
            }
        }
        JGeometry::TVec3<f32> pos(*(f32*)(this_ + 0xc), *(f32*)(this_ + 0x10), lbl_8053F0EC);
        UpdateEffectRing(this_ + 0x464, &pos);
        if (fn_801EB648(this_ + 0x464)) {
            Actor_PlaySound(this_, 0x40051, 0);
        }
        fn_801E5754(this_);
        fn_801E4D88(this_);
    } else {
        BGBLGroup_Update(this_ + 0x4c4, this_ + 0xc);
        if (*(s32*)(this_ + 0x108) > 0 && !(*(u32*)(this_ + 0x230) & 7)
            && *(s32*)(this_ + 0x248) != 0xb && *(s32*)(this_ + 0x248) != 0x17)
        {
            Actor_PlaySound(this_, 0x4005e, 0);
            switch (*(s32*)(this_ + 0x248)) {
            case 0xc:
            case 0xd:
                Actor_PlaySound(this_, 0x4005f, 0);
                break;
            }
        }
    }
    bool doIt = false;
    switch (*(s32*)(this_ + 0x248)) {
    case 6:
    case 7:
        doIt = true;
        break;
    default:
        if (!(*(u32*)(this_ + 0x230) & 7)) {
            doIt = true;
        }
        break;
    }
    if (doIt) {
        fn_801CE2BC(this_, arg);
    }
    fn_8021798C(this_ + 0x448);
}

#pragma opt_propagation off
extern "C" u8* fn_801D686C(u8* this_) {
    s32 i;
    s32 off;
    fn_801D0F40(this_);
    *(void**)this_ = lbl_804A4958;
    __construct_array(this_ + 0x2a8, (void*)fn_801D6A88, NULL, 0x18, 4);
    __construct_array(this_ + 0x308, (void*)fn_801D6A58, NULL, 0x14, 0x10);
    fn_80218020(this_ + 0x448);
    fn_801EB950(this_ + 0x464);
    __ct__11Tu6CECGroupFv(this_ + 0x4c4);
    fn_801E4B0C(this_ + 0x52c);
    fn_801E4B0C(this_ + 0x540);
    fn_801E4B0C(this_ + 0x554);
    fn_801E6AB8(this_ + 0x568);
    *(s32*)(this_ + 0x5b0) = -1;
    off = 0;
    *(s32*)(this_ + 0x5b4) = off;
    *(s32*)(this_ + 0x5b8) = off;
    *(f32*)(this_ + 0x5bc) = lbl_8053F0C8;
    *(f32*)(this_ + 0x5c0) = lbl_8053F0C8;
    *(f32*)(this_ + 0x5c4) = lbl_8053F0C8;
    *(f32*)(this_ + 0x5c8) = lbl_8053F0C8;
    this_[0x5cc] = off;
    this_[0x5cd] = off;
    this_[0x5ce] = off;
    this_[0x5cf] = off;
    this_[0x5d0] = off;
    this_[0x5d1] = off;
    *(s16*)(this_ + 0x5d2) = off;
    *(s16*)(this_ + 0x5d4) = off;
    *(s32*)(this_ + 0x5d8) = off;
    *(s32*)(this_ + 0x5dc) = off;
    *(f32*)(this_ + 0x5e0) = lbl_8053F0C8;
    *(f32*)(this_ + 0x5e4) = lbl_8053F0C8;
    this_[0x5e8] = off;
    this_[0x5e9] = off;
    *(f32*)(this_ + 0x5ec) = lbl_8053F0C8;
    *(f32*)(this_ + 0x5f0) = lbl_8053F0C8;
    *(f32*)(this_ + 0x5f4) = lbl_8053F0C8;
    *(f32*)(this_ + 0x5f8) = lbl_8053F0C8;
    *(s32*)(this_ + 0x5fc) = off;
    *(f32*)(this_ + 0x600) = lbl_8053F0C8;
    *(f32*)(this_ + 0x604) = lbl_8053F0C8;
    *(f32*)(this_ + 0x608) = lbl_8053F0C8;
    *(f32*)(this_ + 0x60c) = lbl_8053F0C8;
    *(f32*)(this_ + 0x610) = lbl_8053F0C8;
    *(f32*)(this_ + 0x614) = lbl_8053F0C8;
    for (i = 0; i < 4; i++) {
        fn_801D789C(this_ + 0x2a8 + off);
        off += 0x18;
    }
    for (i = 0, off = 0; i < 16; i++) {
        fn_801D7874(this_ + 0x308 + off);
        off += 0x14;
    }
    *(u8**)(this_ + 0x460) = this_;
    return this_;
}
#pragma opt_propagation reset
extern const f32 lbl_8053F0D8;
extern const f32 lbl_8053F0FC;
extern const f32 lbl_8053F134;
extern const f32 lbl_8053F138;

struct BogfGame;
extern BogfGame* gGameContext;
struct BogfRandom {
    u32 seed;
    f32 get_ufloat_1() {
        union { f32 f; u32 s; } out;
        seed = seed * 0x19660d + 0x3c6ef35f;
        out.s = (seed >> 9) | 0x3f800000;
        return out.f - lbl_8053F0D8;
    }
};
struct BogfGame { u8 pad[GAME_RNG_SEED]; BogfRandom rnd; };
static inline f32 bogfRand() { return gGameContext->rnd.get_ufloat_1(); }
static inline f32 bogfRandFrom(BogfGame* game, int multiplier) {
    union { f32 f; u32 bits; } random;
    game->rnd.seed = game->rnd.seed * multiplier + 0x3c6ef35f;
    random.bits = (game->rnd.seed >> 9) | 0x3f800000;
    return random.f-lbl_8053F0D8;
}
static inline u32 bogfRandBits(BogfGame* game, int multiplier) {
    game->rnd.seed = game->rnd.seed * multiplier + 0x3c6ef35f;
    return (game->rnd.seed >> 9) | 0x3f800000;
}
static inline f32 bogfRandFromPM(BogfGame* game, f32 s) { return s * (lbl_8053F138 * bogfRandFrom(game, 0x19660d) - lbl_8053F0D8); }
static inline f32 bogfRandFromF(BogfGame* game, f32 s) { return s * bogfRandFrom(game, 0x19660d); }
static inline f32 bogfRandFromFS(BogfGame* game, f32 s) { return s * bogfRandFrom(game, 0x19660d) + s; }
static inline f32 bogfRandF(f32 s) { return s * gGameContext->rnd.get_ufloat_1(); }
static inline f32 bogfRandPM(f32 s) { return s * (lbl_8053F138 * gGameContext->rnd.get_ufloat_1() - lbl_8053F0D8); }

struct BogfRupy {
    u8 pad[0x3c];
    JGeometry::TVec3<f32> mVel;
};

extern "C" void* GetActorPool(void);
extern "C" s32 Actor_Spawn(void* mgr, u32 kind, s32 room, void* pos, s32 n);
extern "C" void* ActorPool_GetByHandle(void* mgr, s32 id);

extern "C" void fn_801D63D0(u8* this_) {
    for (s32 i = 0; i < 5; i++) {
        s32 id = Actor_Spawn(GetActorPool(), 'RUPY', *(s32*)(this_ + 0x4), this_ + 0xc, 2);
        if (id >= 0) {
            BogfRupy* rupy = (BogfRupy*)ActorPool_GetByHandle(GetActorPool(), id);
            if (rupy != NULL) {
                f32 z;
                f32 random;
                f32 two;
                f32 scale;
                f32 one;
                union { f32 f; u32 bits; } rz, ry, rx;
                JGeometry::TVec3<f32> v;
                one = lbl_8053F0D8;
                two = lbl_8053F138;
                scale = lbl_8053F134;
                z = lbl_8053F0FC;
                rz.bits = bogfRandBits(gGameContext, 0x19660d);
                ry.bits = bogfRandBits(gGameContext, 0x19660d);
                rx.bits = bogfRandBits(gGameContext, 0x19660d);
                random = rz.f;
                random = random - one;
                v.set(scale * (two * (rx.f - one) - one),
                      scale * (two * (ry.f - one) - one),
                      z + z * random);
                rupy->mVel = v;
            }
        }
    }
}


extern const f32 lbl_8053F0D0;
extern const f32 lbl_8053F120;
extern const f32 lbl_8053F124;
extern const f32 lbl_8053F128;
extern "C" s32 Actor_FindPlayerInRange(void* this_, void* pos, f32 range);
extern "C" JGeometry::TVec3<f32>* GetPlayerPosition(s32 player);

static inline void bogfAim(u8* this_, JGeometry::TVec2<f32>* dst, f32 tx, f32 ty) {
    if (dst != NULL) {
        JGeometry::TVec2<f32> d(tx - *(f32*)(this_ + 0xc), ty - *(f32*)(this_ + 0x10));
        if (d.squared() <= lbl_8053F0D0 * FLT_EPSILON) {
            d.set(lbl_8053F0D8, lbl_8053F0C8);
        }
        f32 sq = d.squared();
        if (!(sq <= lbl_8053F0D0 * FLT_EPSILON)) {
            d.scale(JGeometry::TUtilf::inv_sqrt(sq));
        }
        dst->x = *(f32*)(this_ + 0xc);
        d.scale(lbl_8053F128);
        dst->y = *(f32*)(this_ + 0x10);
        dst->add(d);
    }
}

extern "C" void fn_801D5B70(u8* this_) {
    if (*(s32*)(this_ + 0x24c) < *(s32*)(this_ + 0x250)) {
        return;
    }
    if (IsGbaRoom(*(s32*)(this_ + 0x4))) {
        if (this_[0x5d0] == 0) {
            fn_801D5D84(this_, 0x15);
        } else {
            if (gGameContext->rnd.get_ufloat_1() < lbl_8053F120) {
                bool found = false;
                s32 player = Actor_FindPlayerInRange(this_, this_ + 0xc, lbl_8053F124);
                if (player >= 0) {
                    JGeometry::TVec3<f32>* target = GetPlayerPosition(player);
                    f32 tx = target->x;
                    f32 ty = target->y;
                    found = true;
                    bogfAim(this_, (JGeometry::TVec2<f32>*)(this_ + 0x5c4), tx, ty);
                }
                if (found) {
                    fn_801D5D84(this_, 0x11);
                    return;
                }
            }
            fn_801D5D84(this_, 0xf);
        }
    } else if (this_[0x5d0] == 0) {
        if (*(s32*)(this_ + 0x108) <= 0xc) {
            fn_801D5D84(this_, 0xc);
        } else {
            fn_801D5D84(this_, 0x17);
        }
    } else {
        fn_801D5D84(this_, 0xc);
    }
}

extern "C" void fn_801D5D84(u8* p, s32 state) {
    switch (state) {
    case 0:
    case 21:
    case 22:
        break;
    case 1:
    case 2:
        *(f32*)(p + 0x258) = lbl_8053F0C8;
        break;
    case 3:
        fn_80217CD8(p + 0x448);
        Actor_PlaySound(p, 0x40089, 0);
        *(f32*)(p + 0x258) = lbl_8053F0C8;
        break;
    case 4:
        *(f32*)(p + 0x258) = lbl_8053F0C8;
        *(s32*)(p + 0x250) = RandomInt(1) + 0x1e;
        break;
    case 5:
        fn_801E4D74(p);
        *(f32*)(p + 0x258) = lbl_8053F12C;
        if (*(s32*)(p + 0x5b0) == -1) {
            *(s32*)(p + 0x250) = RandomInt(0xb5) + 0x3c;
        } else {
            *(s32*)(p + 0x250) = RandomInt(0xf1) + 0x78;
        }
        break;
    case 6:
        fn_801E4D54(p);
        *(u8*)(p + 0x4c0) = 1;
        *(f32*)(p + 0x4bc) = lbl_8053F0C8;
        *(f32*)(p + 0x258) = lbl_8053F0C8;
        break;
    case 7:
        *(f32*)(p + 0x258) = lbl_8053F0C8;
        break;
    case 8: {
        JGeometry::TVec2<f32> box[2];
        *(s32*)(p + 0x108) = 0x32;
        *(u32*)(p + 0x230) |= 0x2000;
        *(u32*)(p + 0x230) &= 0xFFFFFCFF;
        *(s32*)(p + 0x5b0) = -1;
        *(s32*)(p + 0xb0) = 3;
        fn_801E4618(p, box, IsGbaRoom(*(s32*)(p + 0x4)));
        f32 dx=box[1].x-box[0].x;
        f32 dy=box[1].y-box[0].y;
        f32 cx=box[0].x+0.5f*dx;
        f32 cy=box[0].y+0.5f*dy;
        *(f32*)(p + 0x60c) = cx;
        *(f32*)(p + 0x610) = cy;
        *(f32*)(p + 0x614) = lbl_8053F0C8;
        *(f32*)(p + 0x5bc) = box[0].x + (box[1].x - box[0].x) * bogfRandFrom(gGameContext,0x19660d);
        *(f32*)(p + 0x5c0) = box[0].y + (box[1].y - box[0].y) * bogfRandFrom(gGameContext,0x19660d);
        *(u8*)(p + 0x5d0) = RandomInt(2) + 1;
        *(f32*)(p + 0x258) = lbl_8053F0C8;
        break;
    }
    case 9:
        *(f32*)(p + 0x258) = lbl_8053F0C8;
        break;
    case 10:
        if (IsGbaRoom(*(s32*)(p + 0x4))) {
            *(f32*)(p + 0x258) = lbl_8053F104;
            *(s32*)(p + 0x250) = RandomInt(0xb5) + 0xb4;
            break;
        }
        *(f32*)(p + 0x258) = gGameContext->pad[0x7e] ? lbl_8053F104 : lbl_8053F0D8;
        *(s32*)(p + 0x250) = RandomInt(0x1e1) + 0xf0;
        break;
    case 11:
        if (*(s32*)(p + 0x508) != 4) {
            fn_801D7638(p + 0x4c4);
            fn_801D76B4(p + 0x4c4);
        }
            fn_80217A74(p + 0x448);
            *(f32*)(p + 0x254) = lbl_8053F0C8;
            *(f32*)(p + 0x258) = lbl_8053F0C8;
            *(f32*)(p + 0x3c) = lbl_8053F0C8;
            *(f32*)(p + 0x40) = lbl_8053F0C8;
            *(f32*)(p + 0x44) = lbl_8053F0C8;
            *(u8*)(p + 0x5d1) = 0;
            break;
    case 12:
        *(f32*)(p + 0x258) = gGameContext->pad[0x7e] ? lbl_8053F104 : lbl_8053F0D8;
        *(s32*)(p + 0x250) = RandomInt(0x79) + 0x78;
        fn_801D74E0(p + 0x4c4, p + 0xc, *(s32*)(p + 0x4));
        break;
    case 13:
        *(f32*)(p + 0x258) = lbl_8053F0C8;
        if (*(s32*)(p + 0x508) == 3) {
            *(u8*)(p + 0x51c) = 1;
        }
        *(u8*)(p + 0x5cf) = 0;
        break;
    case 14:
        *(f32*)(p + 0x258) = lbl_8053F0C8;
        break;
    case 15:
        *(f32*)(p + 0x258) = lbl_8053F0C8;
        *(u8*)(p + 0x5cf) = 0;
        fn_801D74E0(p + 0x4c4, p + 0xc, *(s32*)(p + 0x4));
        Actor_PlaySound(p, 0x40068, 0);
        break;
    case 16:
        *(f32*)(p + 0x258) = lbl_8053F0C8;
        break;
    case 17:
        *(f32*)(p + 0x254) = lbl_8053F0C8;
        *(f32*)(p + 0x258) = lbl_8053F0C8;
        break;
    case 18:
        *(f32*)(p + 0x258) = lbl_8053F0C8;
        Actor_PlaySound(p, 0x40061, 0);
        break;
    case 19:
        *(f32*)(p + 0x258) = lbl_8053F130;
        AnmSeqCtrl_SetSeq(p + 0x270, 1, 2, 0);
        Actor_PlaySound(p, 0x40062, 0);
        break;
    case 20:
        *(f32*)(p + 0x258) = lbl_8053F0C8;
        AnmSeqCtrl_SetSeq(p + 0x270, 0, 2, 0);
        break;
    case 23: {
        JGeometry::TVec2<f32> box[2];
        *(s32*)(p + 0x5fc) = *(s32*)(p + 0x5dc);
        *(f32*)(p + 0x608) = lbl_8053F0C8;
        if (IsGbaRoom(*(s32*)(p + 0x4))) {
            *(s32*)(p + 0x5fc) = *(s32*)(p + 0x5d8);
            *(f32*)(p + 0x608) = lbl_8053F110;
        }
            fn_801E4618(p, box, IsGbaRoom(*(s32*)(p + 0x5fc)));
            *(f32*)(p + 0x600) = box[0].x + (box[1].x - box[0].x) * bogfRandFrom(gGameContext,0x19660d);
            *(f32*)(p + 0x604) = box[0].y + (box[1].y - box[0].y) * bogfRandFrom(gGameContext,0x19660d);
            fn_801E44CC(p, box, p + 0x600, 0);
        *(f32*)(p + 0x254) = lbl_8053F0C8;
        *(f32*)(p + 0x258) = lbl_8053F0C8;
        *(f32*)(p + 0x3c) = lbl_8053F0C8;
        *(f32*)(p + 0x40) = lbl_8053F0C8;
        *(f32*)(p + 0x44) = lbl_8053F0C8;
        *(u8*)(p + 0x5d1) = 0;
        if (!IsGbaRoom(*(s32*)(p + 0x4))) {
            fn_80217A74(p + 0x448);
            fn_80217DE8(p + 0x448);
            fn_80217BC8(p + 0x448);
            Actor_PlaySound(p, 0x5003e, 0);
        } else {
            fn_80217AB8(p + 0x448);
            fn_801CDCD0(p, *(s32*)(p + 0x5fc), p + 0x60c, 0x5003d);
        }
        break;
    }
    case 24:
        *(f32*)(p + 0x60) = lbl_8053F0D8;
        *(f32*)(p + 0x64) = lbl_8053F0D8;
        *(f32*)(p + 0x68) = lbl_8053F0DC;
        *(f32*)(p + 0x6c) = lbl_8053F0DC;
        *(f32*)(p + 0x70) = *(f32*)(p + 0x60);
        *(f32*)(p + 0x74) = *(f32*)(p + 0x64);
        *(f32*)(p + 0x78) = *(f32*)(p + 0x68);
        *(f32*)(p + 0x7c) = *(f32*)(p + 0x6c);
        *(f32*)(p + 0x80) = lbl_8053F0D8;
        *(f32*)(p + 0x84) = lbl_8053F0D8;
        *(f32*)(p + 0x88) = lbl_8053F0DC;
        *(f32*)(p + 0x8c) = lbl_8053F0DC;
        *(f32*)(p + 0x258) = lbl_8053F0C8;
        *(f32*)(p + 0x254) = lbl_8053F0C8;
        *(f32*)(p + 0x3c) = lbl_8053F0C8;
        *(f32*)(p + 0x40) = lbl_8053F0C8;
        *(f32*)(p + 0x44) = lbl_8053F0C8;
        *(u8*)(p + 0x5d1) = 0;
        break;
    case 25:
        Actor_PlaySound(p, 0x4008a, 0);
        fn_80217ED4(p + 0x448);
        break;
    case 26:
        fn_801E6A84(p + 0x568, 0);
        detach__5ActorFv(p);
        *(u8*)(p + 0x11c) = 1;
        break;
    default:
        break;
    }
    *(s32*)(p + 0x24c) = 0;
    *(s32*)(p + 0x248) = state;
}

extern const f32 lbl_8053F0F4;
extern const f32 lbl_8053F0F8;
extern const f32 lbl_8053F100;
extern "C" void Actor_CalcStepToPos(void* this_, void* target, JGeometry::TVec2<f32>* out, f32 speed);
extern "C" void ApproachClamped(f32* p, f32 target, f32 a, f32 b);

// Updates BOGF's horizontal (XY) velocity: stops during intro/charge prep, steps directly toward
// the room exit waypoints when leaving, applies knockback if deflected, or smoothly approaches
// velocity toward the targeted player, charge aim point, or wander point.
extern "C" void Bogf_UpdateHorizontalVelocity(u8* actor) {
    Bogf* bogf = (Bogf*)actor;
    switch (bogf->mState) {
    case BOGF_STATE_INTRO_DESCEND:
    case BOGF_STATE_INTRO_WAIT:
    case BOGF_STATE_INTRO_ROAR:
    case BOGF_STATE_PHASE1_PAUSE:
    case BOGF_STATE_CHARGE_PREPARE:
        bogf->mVel.x = lbl_8053F0C8; // 0.0f
        bogf->mVel.y = lbl_8053F0C8; // 0.0f
        return;
    case BOGF_STATE_EXIT_MOVE_TO_EDGE: {
        JGeometry::TVec2<f32> step;
        Actor_CalcStepToPos(bogf, &bogf->mExitEntryPos, &step, lbl_8053F0F4); // max step 1.5f
        bogf->mVel.x = step.x;
        bogf->mVel.y = step.y;
        return;
    }
    case BOGF_STATE_EXIT_MOVE_OUT: {
        JGeometry::TVec2<f32> step;
        Actor_CalcStepToPos(bogf, &bogf->mExitTopPos, &step, lbl_8053F0F8); // max step 0.5f
        bogf->mVel.x = step.x;
        bogf->mVel.y = step.y;
        return;
    }
    }
    if (bogf->mKnockbackActive != 0) {
        s16 angle = bogf->mKnockbackAngle;
        f32 speed = lbl_8053F0E4; // 4.0f
        f32 sinVal = JMath::sincosTable_.mTable[(u16)angle >> 5].first;
        f32 cosVal = JMath::sincosTable_.mTable[(u16)angle >> 5].second;
        bogf->mVel.x = speed * sinVal;
        bogf->mVel.y = speed * cosVal;
        return;
    }
    JGeometry::TVec2<f32> targetVel(lbl_8053F0C8, lbl_8053F0C8);
    bool shouldMove = true;
    f32 targetX, targetY;
    switch (bogf->mState) {
    case BOGF_STATE_PHASE1_PAUSE:
    case BOGF_STATE_PHASE2_ASCEND:
    case BOGF_STATE_PHASE2_WAIT_AIR:
    case BOGF_STATE_PHASE2_DESCEND:
    case BOGF_STATE_PHASE2_LAND:
        shouldMove = false;
        break;
    case BOGF_STATE_CHARGE_RECOIL:
    case BOGF_STATE_CHARGE_DASH:
    case BOGF_STATE_CHARGE_RECOVER:
        targetX = bogf->mChargeTarget.x;
        targetY = bogf->mChargeTarget.y;
        break;
    default:
        if (bogf->mTargetPlayer >= 0) {
            JGeometry::TVec3<f32>* playerPos = GetPlayerPosition(bogf->mTargetPlayer);
            targetX = playerPos->x;
            targetY = playerPos->y;
        } else {
            targetX = bogf->mWanderTarget.x;
            targetY = bogf->mWanderTarget.y;
        }
        break;
    }
    if (shouldMove) {
        targetVel.set(targetX - bogf->mPos.x, targetY - bogf->mPos.y);
        targetVel.normalize();
        if (bogf->mState == BOGF_STATE_CHARGE_RECOIL) {
            targetVel.scale(lbl_8053F0E0); // -2.0f
        } else {
            targetVel.scale(bogf->mMoveSpeed);
        }
    }
    ApproachClamped(&bogf->mVel.x, targetVel.x, lbl_8053F100, lbl_8053F0D8); // rate 0.3f, max 1.0f
    ApproachClamped(&bogf->mVel.y, targetVel.y, lbl_8053F100, lbl_8053F0D8);
}

extern const f32 lbl_8053F104;
extern const f32 lbl_8053F108;
extern const f32 lbl_8053F10C;
extern const f32 lbl_8053F110;
extern "C" void ItemBase_UpdatePhysics(void* p);
extern "C" s32 RandomDirectionExcept(s32 id);
extern "C" void DampedWave_Update(void* p);
#pragma opt_propagation off
// Per-frame update of the Bogf boss: runs the knockback countdown (relaunching at 1.4 along the stored
// angle when it expires), steps the wander target one move in its current direction (choosing a new
// direction when blocked or after 60 frames), applies physics, clamps the height and updates the three
// damped wobble waves.
extern "C" void Bogf_Update(u8* this_) {
    u8 doPhysics = 0;
    if (this_[0x5d1] != 0) { // relaunch countdown
        this_[0x5d1]--;
        if (this_[0x5d1] == 0) {
            fn_80217CD8(this_ + 0x448);
            s16 angle = *(s16*)(this_ + 0x5d2);
            const f32* __restrict table = (const f32*)JMath::sincosTable_.mTable;
            f32 sinA = table[((u16)angle >> 5)*2];
            f32 speed = lbl_8053F104;
            f32 cosA = table[((u16)angle >> 5)*2 + 1];
            ((JGeometry::TVec2f*)(this_ + 0x3c))->set(speed * sinA, speed * cosA); // velocity
        }
    }
    switch (*(s32*)(this_ + 0x248)) { // state
    case 0:
    case 11:
    case 23:
    case 26:
        break;
    case 6:
        if (*(u32*)(this_ + 0x230) & 1) {
            *(f32*)(this_ + 0x14) = *(f32*)(this_ + 0x20);
            *(f32*)(this_ + 0x44) = *(f32*)(this_ + 0x23c);
        }
        doPhysics = 1;
        break;
    case 7:
        *(f32*)(this_ + 0x14) = lbl_8053F108;
        break;
    default: {
        // Move the wander target (0x5bc, 0x5c0) one step in direction 0x5b8 (0: +x, 1: -x, 2: +y, 3: -y).
        f32 prevX = *(f32*)(this_ + 0x5bc);
        f32 prevY = *(f32*)(this_ + 0x5c0);
        switch (*(s32*)(this_ + 0x5b8)) {
        case 0:
            *(f32*)(this_ + 0x5bc) = *(volatile f32*)(this_ + 0x5bc) + lbl_8053F10C;
            break;
        case 1:
            *(f32*)(this_ + 0x5bc) = *(volatile f32*)(this_ + 0x5bc) - lbl_8053F10C;
            break;
        case 2:
            *(f32*)(this_ + 0x5c0) = *(volatile f32*)(this_ + 0x5c0) + lbl_8053F10C;
            break;
        case 3:
            *(f32*)(this_ + 0x5c0) = *(volatile f32*)(this_ + 0x5c0) - lbl_8053F10C;
            break;
        }
        bool changeDir = false;
        JGeometry::TVec3<f32> target(*(f32*)(this_ + 0x5bc), *(f32*)(this_ + 0x5c0), 0.0f);
        u8 blocked = ((ItemBase*)this_)->v17(*(s32*)(this_ + 0x4), (f32*)&target);
        if (blocked) {
            *(f32*)(this_ + 0x5bc) = prevX;
            changeDir = true;
            *(f32*)(this_ + 0x5c0) = prevY;
        } else {
            *(s32*)(this_ + 0x5b4) = *(s32*)(this_ + 0x5b4) + 1; // frames in this direction
            if (*(s32*)(this_ + 0x5b4) >= 60) {
                changeDir = true;
            }
        }
        if (changeDir) {
            *(s32*)(this_ + 0x5b8) = RandomDirectionExcept(*(s32*)(this_ + 0x5b8));
            *(s32*)(this_ + 0x5b4) = 0;
        }
        if (!(*(u32*)(this_ + 0x230) & 7)) {
            doPhysics = 1;
        }
        break;
    }
    }
    if (doPhysics) {
        ItemBase_UpdatePhysics(this_);
    }
    switch (*(s32*)(this_ + 0x248)) {
    case 1: {
        f32 height = *(f32*)(this_ + 0x14);
        if (height < lbl_8053F0EC) {
            *(f32*)(this_ + 0x14) = lbl_8053F0EC;
        }
    } break;
    default:
    if (!IsGbaRoom(*(s32*)(this_ + 0x4))) {
        f32 height = *(f32*)(this_ + 0x14);
        if (height > lbl_8053F108) {
            height = lbl_8053F108;
        } else if (height < lbl_8053F110) {
            height = lbl_8053F110;
        }
        *(f32*)(this_ + 0x14) = height;
    }
    }
    DampedWave_Update(this_ + 0x52c);
    DampedWave_Update(this_ + 0x540);
    DampedWave_Update(this_ + 0x554);
}
#pragma opt_propagation reset
extern "C" u8* GetAreaManager(void);
extern "C" void Camera_AddFocusPoint(void* cam, JGeometry::TVec3<f32>* pos);
extern u8* gGraphicsMgr;
extern const f32 lbl_8053F0CC;
extern const f32 lbl_8053F0D4;
extern const f32 lbl_8053F0DC;

extern "C" f32 __fsels(f32, f32, f32);
#pragma gen_fsel on
// Steers the camera for the Bogf boss by state: state 1 frames the whole arena (its four inset corners),
// states 2/3 and 0x19/0x1A run scripted camera moves to the boss, and the rest just add the boss's
// ground position (kept below the arena's top edge) as a focus point.
extern "C" void Bogf_UpdateCamera(u8* this_) {
    s32 room = *(s32*)(this_ + 0x4);
    u8* area = GetAreaManager();
    f32* bounds;
    if (room < 8) {
        bounds = (f32*)(area + 0xcc); // TV arena rect
    } else {
        bounds = (f32*)(area + 0xdc); // GBA arena rect
    }
    JGeometry::TVec3<f32> focus(*(f32*)(this_ + 0xc), *(f32*)(this_ + 0x10) - *(f32*)(this_ + 0x14), 0.0f);
    f32 minY = lbl_8053F0CC + bounds[1];
    focus.y = minY >= focus.y ? minY : focus.y;
    switch (*(s32*)(this_ + 0x248)) {
    case 0:
    case 0x17:
        break;
    case 1: {
        JGeometry::TVec3<f32> topLeft(32.0f + bounds[0], 32.0f + bounds[1], 0.0f);
        Camera_AddFocusPoint(*(void**)(gGraphicsMgr + 0x24), &topLeft);
        JGeometry::TVec3<f32> topRight(bounds[2] - 32.0f, 32.0f + bounds[1], 0.0f);
        Camera_AddFocusPoint(*(void**)(gGraphicsMgr + 0x24), &topRight);
        JGeometry::TVec3<f32> bottomLeft(32.0f + bounds[0], bounds[3] - 32.0f, 0.0f);
        Camera_AddFocusPoint(*(void**)(gGraphicsMgr + 0x24), &bottomLeft);
        JGeometry::TVec3<f32> bottomRight(bounds[2] - 32.0f, bounds[3] - 32.0f, 0.0f);
        Camera_AddFocusPoint(*(void**)(gGraphicsMgr + 0x24), &bottomRight);
        break;
    }
    case 2:
    case 3: {
        u8* p = *(u8**)(gGraphicsMgr + 0x30);
        if (p[0x284] == 0) {
            p[0x284] = 1;
            *(f32*)(p + 0x28c) = lbl_8053F0D4;
        }
        u8* camera = *(u8**)(gGraphicsMgr + 0x24);
        if (camera[0x7f5] == 0) {
            camera[0x7f4] = 1;
            *(s32*)(camera + 0x7f8) = 4;
            *(f32*)(camera + 0x7fc) = focus.x;
            *(f32*)(camera + 0x800) = focus.y;
            *(f32*)(camera + 0x804) = focus.z;
            camera[0x7f6] = 0;
        }
        break;
    }
    case 0x19: {
        u8* camera = *(u8**)(gGraphicsMgr + 0x24);
        if (camera[0x840] == 0) {
            camera[0x840] = 1;
            *(f32*)(camera + 0x844) = *(f32*)(camera + 0x84c) = focus.x;
            *(f32*)(camera + 0x848) = *(f32*)(camera + 0x850) = focus.y;
            *(f32*)(camera + 0x854) = lbl_8053F0D8;
            *(f32*)(camera + 0x1d4) = lbl_8053F0DC;
            *(f32*)(camera + 0x1d8) = lbl_8053F0DC;
        }
        (*(u8**)(gGraphicsMgr + 0x20))[0x216] = 1;
        break;
    }
    case 0x1a: {
        u8* camera = *(u8**)(gGraphicsMgr + 0x24);
        if (camera[0x7f5] == 0) {
            camera[0x7f4] = 1;
            *(s32*)(camera + 0x7f8) = -1;
            camera[0x7f6] = 0;
        }
        (*(u8**)(gGraphicsMgr + 0x20))[0x216] = 1;
        break;
    }
    default: {
        Camera_AddFocusPoint(*(void**)(gGraphicsMgr + 0x24), &focus);
        u8* camera = *(u8**)(gGraphicsMgr + 0x24);
        if (camera[0x179] == 0) {
            camera[0x178] = 1;
        }
        break;
    }
    }
}
#pragma gen_fsel off
// The compiler generates __sinit here to initialize nine JAudio pools and register their destructors.
#include "JSystem/JAudio/JASFakeMatchFSA.h"
