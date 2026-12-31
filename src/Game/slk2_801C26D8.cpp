// Game TU 801C26D8-801C5B08 (SLK2). Function bodies adapted from EverydaySimpleDev/FSA-Decomp (CC0).
// Only functions that re-verify byte-exact are included; the rest remain asm.
#include "Game/RegionalOffsets.h"
#include "types.h"
#define GAME_ACTOR_USE_SDK_VEC
#include "Game/Actor.h"
#include "JSystem/JGeometry.h"
#include "Game/ItemBase.h"
#include "Game/Slk2.h"
extern void* lbl_804A46F4[];
extern void* lbl_804A4808[];
extern void* lbl_8049CC34[];
extern "C" void __dt__5ActorFv(void* this_, int flag);
extern "C" void __dl__FPv(void* this_);

extern "C" void* fn_801C0D70();
extern "C" void fn_801C1374(void* subRecord, s32 flag);
extern "C" void fn_801F4F28(void* this_);
extern "C" void Slk2_SetState(void* this_, s32 state);
extern "C" u8 fn_8021D020(void* this_);
extern "C" void fn_8021CDE4(void* this_, s32 state);
extern "C" void fn_80214AF8(void* this_);
extern "C" u8 fn_801C11F0(void* rec);
extern "C" s32 Actor_FindPlayerInRange(void* this_, f32 r, void* pos);
extern "C" u8 fn_801D0D50(void* this_, s32 idx, void* pos, f32 r);
extern "C" void fn_801C1440(void* rec, u32 v);
extern "C" void __dt__15Slk2EffectGroupFv(void* p, s32 flag);
extern void* lbl_804A43E8[];
extern const f32 lbl_8053EE08;
struct Slk2Param {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
};
extern const Slk2Param lbl_8046A748[];
extern const f32 lbl_8053EE14;
extern const f32 lbl_8053EE20;
extern const f32 lbl_8053EE28;
extern const f32 lbl_8053EE50;
extern "C" void Slk2EffectGroup_Stop(void* this_);
extern "C" s32 RandomInt(s32 n);
extern void* lbl_8053AC98;
extern "C" void fn_801C12B8(void* rec);
extern const f32 gZnljGravity;
extern const f32 lbl_8053EE08;
extern const f32 lbl_8053EE0C;
extern const f32 lbl_8053EE10;
struct JMathSinCos { f32 sin; f32 cos; };
extern "C" const JMathSinCos sincosTable___5JMath[];
extern "C" void fn_801D1974(void* this_);
extern "C" void Slk2_ResetFlags7(void* p);
extern "C" void Slk2_InitVtablePairRecord(void* p);
extern "C" void Slk2_ResetBlock0x0(void* p);
extern "C" void fn_80217128(void* p);
extern "C" void fn_80218A8C(void* p);
extern "C" void ResetFlagBlock3c_Zero(void* p);
extern "C" void TurnTimer_Reset(void* p);

extern "C" void fn_801C26D8(void* this_) { Slk2_SetState(this_, 0xd); }

extern "C" void fn_801C26FC(void* this_) {
    if (*(s32*)((char*)this_ + 0x248) != 0xe) {
        Slk2_SetState(this_, 0xe);
    }
}

extern "C" void fn_801C272C(void* this_) {
    *(u8*)((char*)this_ + 0x11d) = 1;
    if (fn_801C11F0(fn_801C0D70())) {
        Slk2_SetState(this_, 6);
    } else if (*(u16*)fn_801C0D70() & 1) {
        Slk2_SetState(this_, 7);
    } else {
        Slk2_SetState(this_, 9);
    }
}

extern "C" void fn_801C27A8(void* this_) {
    if (*(u32*)((char*)this_ + 0x230) & 0x4000) {
        switch (*(s32*)((char*)this_ + 0x248)) {
        case 0:
        case 1:
            Slk2_SetState(this_, 2);
            break;
        }
    }
}

extern "C" void fn_801C27F0(void* this_) {
    s32 flag = (*(u32*)((char*)this_ + 0x230) >> 27) & 1;
    void* subRecord = fn_801C0D70();
    fn_801C1374(subRecord, flag);
    ((Actor*)this_)->Actor::v07();
}

extern const f32 lbl_8053EE04;
extern char* gGraphicsMgr;
extern void* gHud;
extern "C" void Camera_AddFocusPoint(void* cam, void* pos);
extern "C" void fn_8043E7CC(void* a, void* b);
extern "C" void fn_801C283C(u8* this_) {
    switch (*(s32*)(this_ + 0x248)) {
    case 0:
    case 1:
    case 2:
    case 0xd:
    case 0x17:
        return;
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 0xa:
    case 0xb:
    case 0xc:
        if (*(u32*)(this_ + 0x230) & 0x2000) {
            char* a = *(char**)(gGraphicsMgr + 0x30);
            if (*(u8*)(a + 0x284) == 0) {
                *(u8*)(a + 0x284) = 1;
                *(f32*)(a + 0x28c) = lbl_8053EE04;
            }
            f32 x = *(f32*)(this_ + 0xc);
            f32 y = *(f32*)(this_ + 0x10);
            char* cam = *(char**)(gGraphicsMgr + 0x24);
            if (*(u8*)(cam + 0x7f5) == 0) {
                *(u8*)(cam + 0x7f4) = 1;
                *(s32*)(cam + 0x7f8) = 4;
                *(f32*)(cam + 0x7fc) = x;
                *(f32*)(cam + 0x800) = y;
                *(f32*)(cam + 0x804) = lbl_8053EE08;
                *(u8*)(cam + 0x7f6) = 0;
            }
        }
        break;
    default:
        Camera_AddFocusPoint(*(void**)(gGraphicsMgr + 0x24), this_ + 0xc);
        {
            char* cam = *(char**)(gGraphicsMgr + 0x24);
            if (*(u8*)(cam + 0x179) == 0) {
                *(u8*)(cam + 0x178) = 1;
            }
        }
        break;
    }
    JGeometry::TVec3<f32> tmp(*(JGeometry::TVec3<f32>*)(this_ + 0xc));
    JGeometry::TVec3<f32> pos(tmp);
    fn_8043E7CC(gHud, &pos);
}

extern "C" void fn_801C2960(u8* this_) {
    *(u32*)(this_ + 0x230) &= 0xfdffffff;
    switch (*(s32*)(this_ + 0x248)) {
    case 0x10:
        if (!(*(u32*)(this_ + 0x230) & 0x800000)) {
            fn_80214AF8(this_ + 0x4ec);
        }
        break;
    case 0x21:
        if (fn_8021D020(this_)) {
            switch (*(s32*)(this_ + 0x564)) {
            case 0:
                if (!(*(u32*)(this_ + 0x230) & 0x10000)) {
                    Slk2_SetState(this_, 0x29);
                } else if (*(u32*)(this_ + 0x524) & 0x80) {
                    fn_8021CDE4(this_, 1);
                } else {
                    fn_8021CDE4(this_, 2);
                }
                break;
            case 1:
                fn_8021CDE4(this_, 2);
                break;
            case 2:
                fn_8021CDE4(this_, 3);
                break;
            case 3:
                Slk2_SetState(this_, 0x29);
                break;
            }
        } else {
            Slk2_SetState(this_, 0x1b);
        }
        break;
    }
}

extern "C" void ItemBase_UpdatePhysics(void* this_);
extern "C" void fn_801CE5D4(void* this_);
extern "C" void fn_80214CE4(void* this_);
extern "C" void fn_80214994(void* this_);
extern "C" u8 IsGbaRoom(void* this_);
extern "C" u16 getMapCellType(void* p, void* a);
extern "C" u16 getMapTileId(void* p, void* a);
extern "C" void fn_802A381C(void* a, void* b, void* c, s32 d);
extern "C" void Actor_PlaySound(void* this_, s32 a, s32 b);
static inline void slk2UpdateMove(u8* p, BOOL moving, u32 flags) {
    if (!moving) {
        ItemBase_UpdatePhysics(p);
    } else if (!(flags & 2)) {
        fn_801CE5D4(p);
    }
}
static inline bool slk2IsMoving(u8* p) {
    return (*(u32*)(p + 0x230) & 7) != 0;
}
extern "C" void fn_801C2A84(u8* this_) {
    s32 state = *(s32*)(this_ + 0x248);
    switch (state) {
    case 0x17:
    case 0x18:
    case 0x19:
    case 0x1a:
    case 0x2f:
        *(f32*)(this_ + 0x3c) = lbl_8053EE08;
        *(f32*)(this_ + 0x40) = lbl_8053EE08;
        *(f32*)(this_ + 0x44) = lbl_8053EE08;
        return;
    }
    u32 flags = *(u32*)(this_ + 0x230);
    if (!((-(flags & 7) | (flags & 7)) >> 31)) {
        ItemBase_UpdatePhysics(this_);
    } else if (!(flags & 2)) {
        fn_801CE5D4(this_);
    }
    fn_80214CE4(this_ + 0x4ec);
    fn_80214994(this_ + 0x4ec);
    if ((*(u32*)(this_ + 0x524) & 1) && !IsGbaRoom(*(void**)(this_ + 4)) && *(f32*)(this_ + 0x14) <= lbl_8053EE08) {
        state = *(s32*)(this_ + 0x248);
        switch (state) {
        case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9:
        case 0xb: case 0xc: case 0xd: case 0xe:
        case 0x17: case 0x18: case 0x19: case 0x1a:
        case 0x29:
            return;
        }
        if (getMapCellType(this_ + 0xc, *(void**)(this_ + 4)) == 0 && getMapTileId(this_ + 0xc, *(void**)(this_ + 4)) != 0xad) {
            fn_802A381C(lbl_8053AC98, this_ + 0xc, *(void**)(this_ + 4), 0xad);
            Actor_PlaySound(this_, 0x3008a, 0);
        }
    }
}

extern "C" void fn_801C2BF4(void* this_) {
    char* p = (char*)this_;
    f32 c;
    f32 s;
    s32 state = *(s32*)(p + 0x248);

    switch (state) {
    case 6:
    case 0x14:
    case 0x1e:
        *(f32*)(p + 0x44) += gZnljGravity;
        return;
    }
    f32 scale = *(f32*)(p + 0x254);
    f32 mul = scale;
    switch (state) {
    case 0x20:
        if (*(f32*)(p + 0x14) <= lbl_8053EE08) {
            *(f32*)(p + 0x3c) *= lbl_8053EE0C;
            *(f32*)(p + 0x40) *= lbl_8053EE0C;
        }
        break;
    case 0x11: {
        s16 angle = *(s16*)(p + 0x33c);
        s = sincosTable___5JMath[(u16)angle >> 5].sin;
        c = sincosTable___5JMath[(u16)angle >> 5].cos;
        *(f32*)(p + 0x3c) = s * scale;
        *(f32*)(p + 0x40) = c * *(f32*)(p + 0x254);
        break;
    }
    default:
        if (state == 0x1c) {
            switch (*(u8*)(p + 0x34d)) {
            case 0:
            case 8:
                mul = lbl_8053EE08;
                break;
            default:
                mul = lbl_8053EE10;
                break;
            }
        }
        {
            s16 angle = *(s16*)(p + 0x33c);
            s = sincosTable___5JMath[(u16)angle >> 5].sin;
            c = sincosTable___5JMath[(u16)angle >> 5].cos;
            *(f32*)(p + 0x3c) = s * mul;
            *(f32*)(p + 0x40) = c * mul;
        }
        break;
    }
    ((ItemBase*)this_)->v31();
}

extern const f32 gZnljGravity;
extern const f32 lbl_8053EFBC;
extern "C" void fn_801C2D40(u8* this_) {
    if (*(s32*)(this_ + 0xd8) > 0 && *(s32*)(this_ + 0xf8) == 2) {
        return;
    }
    f32 min = -lbl_8053EFBC;
    *(f32*)(this_ + 0x44) += gZnljGravity;
    if (*(f32*)(this_ + 0x44) < min) {
        *(f32*)(this_ + 0x44) = min;
    }
}

extern "C" void fn_801CE2BC(void* this_);
extern "C" void Actor_PlaySound(void* this_, s32 id, s32 c);
extern "C" void fn_80214578(void* this_);
extern "C" void fn_801C2D84(u8* this_) {
  fn_801CE2BC(this_);
  if (*(u8*)(this_ + 0x59c) != 0) {
    *(u8*)(this_ + 0x59c) = *(u8*)(this_ + 0x59c) - 1;
  }
  if (*(s32*)(this_ + 0x564) == 3 && *(u16*)(this_ + 0x59e) != 0) {
    switch (*(s32*)(this_ + 0x248)) {
    case 0x2e:
    case 0x10:
      *(u16*)(this_ + 0x59e) -= 1;
      break;
    }
  }
  switch (*(s32*)(this_ + 0x248)) {
  case 0x24:
  case 0x25:
  case 0x26:
    if (*(s32*)(this_ + 0x340) == 9 && *(u8*)(this_ + 0x34d) == 0 && *(s32*)(this_ + 0x350) == 5) {
      Actor_PlaySound(this_, 0x400c4, 0);
      Actor_PlaySound(this_, 0x400c5, 0);
      fn_80214578(this_ + 0x4ec);
    }
    break;
  }
}

extern "C" void AnimSeq_Update(u8*);
extern "C" void fn_80216A8C(u8*);
extern "C" void fn_801C2E70(u8* this_) {
    *(u8*)(this_ + 0x34c) = *(s32*)(this_ + 0x98);
    if (*(s32*)(this_ + 0x248) != 0x13 || *(s32*)(this_ + 0x24c) <= 1) {
        if (!(*(u32*)(this_ + 0x230) & 0x80000)) {
            AnimSeq_Update(this_ + 0x340);
        }
    }
    fn_80216A8C(this_ + 0x528);
}

extern "C" void Actor_CalcStepToPos(u8* this_, void* src, f32* out, f32 r);
extern "C" u8 fn_801D0DD4(u8* this_);
extern "C" void fn_802188B0(void* p);
extern "C" void fn_801C71BC(u8* this_);
extern "C" s32 ClassifyBamAngleToQuadrant(u16 ang);
extern "C" u8 fn_801C0FEC(void* rec, void* pos, f32* out);
extern "C" u8 fn_801CD228(void* room);
extern "C" void* GetActorPool(void);
extern "C" s32 fn_801F68E0(void* p);
extern "C" void Sound_StopBgm(void* p, s32 x);
extern void* gSoundMgr;
extern "C" void fn_80214E50(void* p);
extern "C" void fn_801C8BC4(u8* this_, s32 a);
extern "C" s16 fn_80217374(void* p, s16 ang);
extern "C" void fn_801C7370(u8* this_, u8 flag);
extern "C" u8 fn_802189AC(void* p);
extern "C" void fn_802144F0(void* p);
extern "C" void fn_801C5B08(u8* this_, u8 flag);
extern "C" void fn_802146A4(void* p);
extern "C" void Slk2_UpdateCloseIn(u8* this_);
extern "C" void fn_801C6BA8(u8* this_);
extern "C" void fn_801C6A4C(u8* this_);
extern u8* gGameContext;
extern "C" u8 fn_801D183C(u8* this_, f32 r);
extern "C" void fn_801C1224(void* rec, void* p);
extern "C" void* GetAreaManager(void);
extern "C" void AreaManager_ShakeRoom(void* mgr, s32 room, s32 a, f32 x, f32 y);
extern "C" void fn_801C6784(u8* this_);
extern "C" u8 fn_802153A8(void* p);
extern s32 lbl_80469450[];
extern "C" u8 fn_8021CFF8(void* this_);
extern const f32 lbl_8053EE18;
extern const f32 lbl_8053EE1C;
extern const f32 lbl_8053EE24;
extern const f32 lbl_8053EE2C;
extern const f32 lbl_8053EE30;
extern const f32 lbl_8053EE34;
extern const f32 lbl_8053EE38;


static inline void slk2ResetHitRect(u8* this_) {
    if (*(u8*)(this_ + 0x34d) == 7) {
        *(u32*)(this_ + 0x230) &= ~0x100;
        s32 room = *(s32*)(this_ + 4);
        if (*(u8*)((u32)GetAreaManager() + 0x10000 + room + 0x31df) == 0) {
            f32 a;
            f32 b;
            a = lbl_8053EE20;
            b = lbl_8053EE14;
            *(f32*)(this_ + 0x60) = a;
            *(f32*)(this_ + 0x64) = a;
            *(f32*)(this_ + 0x68) = b;
            *(f32*)(this_ + 0x6c) = b;
            *(f32*)(this_ + 0x70) = *(f32*)(this_ + 0x60);
            *(f32*)(this_ + 0x74) = *(f32*)(this_ + 0x64);
            *(f32*)(this_ + 0x78) = *(f32*)(this_ + 0x68);
            *(f32*)(this_ + 0x7c) = *(f32*)(this_ + 0x6c);
        }
    }
}

extern "C" void fn_801C2ED4(u8* this_, u8 flag) {
    f32 pos[2];
    f32 delta[2];
    if (flag && (u8)((Actor*)this_)->v17(*(s32*)(this_ + 4), (f32*)(this_ + 0xc))) {
        *(f32*)(this_ + 0xc) = *(f32*)(this_ + 0x18);
        *(f32*)(this_ + 0x10) = *(f32*)(this_ + 0x1c);
        Actor_CalcStepToPos(this_, this_ + 0x32c, delta, lbl_8053EE14);
        *(f32*)(this_ + 0xc) += delta[0];
        *(f32*)(this_ + 0x10) += delta[1];
    }
    if ((*(u16*)fn_801C0D70() & 0x400) && fn_801D0DD4(this_)) {
        switch (*(s32*)(this_ + 0x248)) {
        case 0xe:
        case 0xf:
        case 0x11:
        case 0x1b:
        case 0x22:
        case 0x27:
            if (fn_801C0FEC(fn_801C0D70(), this_ + 0xc, pos)) {
                if (*(u16*)fn_801C0D70() & 0x800) {
                    ((JGeometry::TVec3f*)(this_ + 0x32c))->set(pos[0], pos[1], lbl_8053EE08);
                    Slk2_SetState(this_, 0x1d);
                }
            } else {
                Slk2_SetState(this_, 0x2f);
            }
            break;
        }
    }
    fn_802188B0(this_ + 0x540);
    if (*(u32*)(this_ + 0x230) & 0x40000) {
        if (*(u8*)(this_ + 0x55c) != 0xff) {
            *(u8*)(this_ + 0x55c) += 1;
        }
    } else {
        *(u8*)(this_ + 0x55c) = 0;
    }
    if (*(u8*)(this_ + 0x597)) *(u8*)(this_ + 0x597) -= 1;
    if (*(u8*)(this_ + 0x598)) *(u8*)(this_ + 0x598) -= 1;
    if (*(u8*)(this_ + 0x599)) *(u8*)(this_ + 0x599) -= 1;
    if (*(u8*)(this_ + 0x59a)) *(u8*)(this_ + 0x59a) -= 1;
    if (*(u8*)(this_ + 0x59b)) *(u8*)(this_ + 0x59b) -= 1;

    s32 state = *(s32*)(this_ + 0x248);
    switch (state) {
    case 0:
        if ((*(u32*)(this_ + 0x230) & 0x2000) && fn_801CD228(*(void**)(this_ + 4))) {
            if (Actor_FindPlayerInRange(this_, lbl_8053EE18 * (f32)*(u8*)(this_ + 0x55e), this_ + 0xc) >= 0) {
                Slk2_SetState(this_, 1);
            }
        }
        break;
    case 1:
        if (fn_801F68E0(GetActorPool()) != 0) {
            Sound_StopBgm(gSoundMgr, 0x3c);
            *(u16*)fn_801C0D70() |= 8;
        }
        break;
    case 2:
        if (*(s32*)(this_ + 0x24c) >= *(s32*)(this_ + 0x250)) {
            Slk2_SetState(this_, 3);
        }
        break;
    case 3:
        if (*(s32*)(this_ + 0x24c) >= *(s32*)(this_ + 0x250)) {
            Slk2_SetState(this_, 4);
        }
        break;
    case 4:
        if (*(s32*)(this_ + 0x24c) > 1 && fn_801D0DD4(this_)) {
            Slk2_SetState(this_, 5);
        }
        break;
    case 5:
        if (*(s32*)(this_ + 0x24c) >= *(s32*)(this_ + 0x250)) {
            *(u32*)(this_ + 0x230) |= 0x8000;
            *(u16*)fn_801C0D70() |= 0x10;
        }
        break;
    case 6:
        if (*(s32*)(this_ + 0x24c) >= *(s32*)(this_ + 0x250)) {
            *(s16*)(this_ + 0x33c) = 0;
            if ((*(u16*)fn_801C0D70() & 1) == 0) {
                Slk2_SetState(this_, 9);
            } else {
                Slk2_SetState(this_, 7);
            }
        }
        break;
    case 7:
        if (*(s32*)(this_ + 0x24c) >= 0x1e) {
            Slk2_SetState(this_, 8);
        }
        break;
    case 8:
        if (*(s32*)(this_ + 0x24c) >= 0x5a) {
            Slk2_SetState(this_, 9);
        }
        break;
    case 9:
        if (*(s32*)(this_ + 0x24c) >= 0x3c) {
            if (*(u32*)(this_ + 0x524) & 2) {
                Slk2_SetState(this_, 0xa);
            } else {
                Slk2_SetState(this_, 0xc);
            }
        }
        break;
    case 10:
        if (*(s32*)(this_ + 0x24c) >= 0x73) {
            Slk2_SetState(this_, 0xb);
        }
        break;
    case 11:
        if (*(s32*)(this_ + 0x24c) >= 0x3c) {
            Slk2_SetState(this_, 0xc);
        }
        break;
    case 12:
        if ((*(u32*)(this_ + 0x230) & 0x2000) && *((u8*)gHud + 0x10a) == 0) {
            *(u16*)fn_801C0D70() |= 0x20;
        }
        break;
    case 13:
        if (*(s32*)(this_ + 0x24c) >= 0xa0) {
            *(f32*)(this_ + 0x10) += lbl_8053EE1C;
            Slk2_SetState(this_, 0x1e);
        }
        break;
    case 14:
    case 15:
        if (*(s32*)(this_ + 0x24c) >= *(s32*)(this_ + 0x250) && Actor_FindPlayerInRange(this_, *(f32*)(this_ + 0x5a4), this_ + 0xc) >= 0) {
            if (*(u8*)(this_ + 0x59c) == 0) {
                fn_80214E50(this_ + 0x4ec);
                *(u8*)(this_ + 0x59c) = 0x3c;
            }
            Slk2_SetState(this_, 0x11);
        } else {
            u8 r = IsGbaRoom(*(void**)(this_ + 4));
            if ((!r && *(s32*)(this_ + 0x24c) >= *(u16*)(this_ + 0x5a0)) || (r == 1 && *(s32*)(this_ + 0x24c) >= *(u16*)(this_ + 0x5a2))) {
                Slk2_SetState(this_, 0x11);
                fn_801C8BC4(this_, 0);
            } else {
                *(s16*)(this_ + 0x33c) = fn_80217374(this_ + 0x550, *(s16*)(this_ + 0x33c));
            }
        }
        break;
    case 16: {
        s32 t = *(s32*)(this_ + 0x24c);
        if (t >= *(s32*)(this_ + 0x250)) {
            if (*(s32*)(this_ + 0x564) == 3) {
                Slk2_SetState(this_, 0x2e);
            } else {
                Slk2_SetState(this_, 0xf);
            }
        } else if (t % 6 == 0) {
            *(s16*)(this_ + 0x33c) += 0x4000;
        }
        break;
    }
    case 17:
        fn_801C7370(this_, flag);
        break;
    case 18:
        if (*(s32*)(this_ + 0x24c) >= *(s32*)(this_ + 0x250) || fn_802189AC(this_ + 0x540)) {
            Slk2_SetState(this_, 0x13);
        }
        break;
    case 19:
        if (fn_801D0DD4(this_)) {
            s32 t = *(s32*)(this_ + 0x24c);
            if (t >= *(s32*)(this_ + 0x250) || (t >= 2 && fn_802189AC(this_ + 0x540))) {
                Slk2_SetState(this_, 0x14);
            }
        }
        break;
    case 20:
        slk2ResetHitRect(this_);
        if (*(s32*)(this_ + 0x24c) > 1 && *(f32*)(this_ + 0x14) <= lbl_8053EE08) {
            fn_802144F0(this_ + 0x4ec);
            Slk2_SetState(this_, 0x15);
        }
        break;
    case 21:
        if (*(s32*)(this_ + 0x24c) >= *(s32*)(this_ + 0x250)) {
            Slk2_SetState(this_, 0x16);
        }
        break;
    case 22:
        if (*(s32*)(this_ + 0x24c) >= *(s32*)(this_ + 0x250)) {
            Slk2_SetState(this_, 0x11);
        }
        break;
    case 23:
        if (*(s32*)(this_ + 0x24c) >= 0x6e) {
            Slk2_SetState(this_, 0x11);
        }
        break;
    case 24:
    case 25:
    case 26:
        if (*(s32*)(this_ + 0x24c) >= 0x73) {
            if (state == 0x19 || state == 0x1a) {
                Slk2_SetState(this_, 0xf);
            } else {
                s32 room = *(s32*)(this_ + 4);
                JGeometry::TVec3f save(*(JGeometry::TVec3f*)(this_ + 0xc));
                s32 r;
                *(s32*)(this_ + 4) = *(s32*)(this_ + 0x57c);
                *(f32*)(this_ + 0xc) = *(f32*)(this_ + 0x580);
                *(f32*)(this_ + 0x10) = *(f32*)(this_ + 0x584);
                *(f32*)(this_ + 0x14) = *(f32*)(this_ + 0x588);
                r = Actor_FindPlayerInRange(this_, lbl_8053EE24, this_ + 0xc);
                *(s32*)(this_ + 4) = room;
                ((JGeometry::TVec3f*)(this_ + 0xc))->set(save);
                if (r >= 0) {
                    Slk2_SetState(this_, 0x1e);
                } else {
                    Slk2_SetState(this_, 0x11);
                }
            }
        } else {
            if (*(s32*)(this_ + 0x24c) == 0x46 && *(s32*)(this_ + 0x58c) == 0) {
                fn_802146A4(this_ + 0x4ec);
            }
            if (*(s32*)(this_ + 0x24c) % 4 == 0) {
                *(s16*)(this_ + 0x33c) += 0x4000;
            }
        }
        break;
    case 27:
        fn_801C5B08(this_, flag);
        break;
    case 28:
        slk2ResetHitRect(this_);
        if (*(s32*)(this_ + 0x24c) > 1 && fn_801D0DD4(this_)) {
            Slk2_SetState(this_, 0x1f);
        }
        break;
    case 29:
        if (fn_801D0DD4(this_)) {
            if (*(u16*)fn_801C0D70() & 0x400) {
                if (*(s32*)(this_ + 0x24c) > 0x1e) {
                    Slk2_SetState(this_, 0x1e);
                }
            } else if (*(s32*)(this_ + 0x24c) > 1) {
                Slk2_SetState(this_, 0x1e);
            }
        }
        break;
    case 30:
        if (*(s32*)(this_ + 0x24c) > 1 && *(f32*)(this_ + 0x14) <= lbl_8053EE08) {
            fn_802144F0(this_ + 0x4ec);
            if (*(u32*)(this_ + 0x230) & 0x1000000) {
                *(volatile u32*)(this_ + 0x230) &= ~0x1000000;
                Slk2_SetState(this_, 0x2c);
            } else if (*(u32*)(this_ + 0x230) & 0x2000000) {
                Slk2_SetState(this_, 0x11);
            } else {
                Slk2_SetState(this_, 0x1f);
            }
        }
        break;
    case 31:
        if (*(s32*)(this_ + 0x24c) >= *(s32*)(this_ + 0x250)) {
            Slk2_SetState(this_, 0x1b);
        }
        break;
    case 33:
        if ((*(u32*)(this_ + 0x230) & 0x4000000) && *(s32*)(this_ + 0x24c) % 4 == 0) {
            *(s16*)(this_ + 0x33c) += 0x4000;
        }
        break;
    case 34:
        Slk2_UpdateCloseIn(this_);
        break;
    case 35:
    case 36:
        fn_801C6BA8(this_);
        break;
    case 37:
    case 38:
        fn_801C6A4C(this_);
        break;
    case 32:
    case 39:
    case 40:
        if (*(s32*)(this_ + 0x24c) >= *(s32*)(this_ + 0x250)) {
            if ((*(u32*)(this_ + 0x524) & 8) && *(u8*)(this_ + 0x597) == 0) {
                u8* g = gGameContext;
                *(u32*)(g + GAME_RNG_SEED) = *(u32*)(g + GAME_RNG_SEED) * 0x19660d + 0x3c6ef35f;
                u32 bits = (*(u32*)(g + GAME_RNG_SEED) >> 9) | 0x3f800000;
                if (*(f32*)&bits - lbl_8053EE28 < lbl_8053EE2C && fn_801D183C(this_, lbl_8053EE30)) {
                    Slk2_SetState(this_, 0x22);
                    break;
                }
            }
            *(u8*)(this_ + 0x597) = 0x3c;
            Slk2_SetState(this_, 0x1b);
        }
        break;
    case 41:
        if (*(s32*)(this_ + 0x24c) >= 0xa0) {
            if (*(u32*)(this_ + 0x230) & 0x10000) {
                fn_801C1224(fn_801C0D70(), *(void**)(this_ + 0x10c));
            }
            ((Actor*)this_)->v07();
        } else {
            if (*(u32*)(this_ + 0x230) & 0x8010000) {
                AreaManager_ShakeRoom(GetAreaManager(), *(s32*)(this_ + 4), 0, lbl_8053EE34, lbl_8053EE38);
            }
            if (*(s32*)(this_ + 0x24c) % 8 == 0) {
                *(s16*)(this_ + 0x33c) += 0x4000;
            }
        }
        break;
    case 42:
        if (fn_801D0DD4(this_)) {
            fn_801C6784(this_);
            Slk2_SetState(this_, 0x1c);
        }
        break;
    case 43:
        if (*(s32*)(this_ + 0x24c) >= 0x78) {
            *(u32*)(this_ + 0x230) |= 0x1000000;
            Slk2_SetState(this_, 0x1d);
        }
        break;
    case 44: {
        s32 prev = *(s32*)(this_ + 0x560);
        if (fn_802153A8(this_ + 0x548)) {
            Actor_PlaySound(this_, 0x400bf, 0);
            Slk2_SetState(this_, 0x2d);
        }
        *(s32*)(this_ + 0x560) = *(u8*)(this_ + 0x549);
        if (*(s32*)(this_ + 0x248) == 0x2c) {
            s32 cur = *(s32*)(this_ + 0x560);
            if (prev != cur && cur >= 0 && cur <= 3) {
                Actor_PlaySound(this_, lbl_80469450[cur], 0);
            }
        }
        break;
    }
    case 45:
        if (*(s32*)(this_ + 0x24c) >= 0x4a) {
            Slk2_SetState(this_, 0x1b);
        }
        break;
    case 46:
        if (fn_8021CFF8(this_)) {
            fn_8021CDE4(this_, 2);
        }
        break;
    case 47:
        if (!(*(u16*)fn_801C0D70() & 0x400)) {
            Slk2_SetState(this_, 0xf);
        }
        break;
    }
    if (*(u32*)(this_ + 0x230) & 0x100000) {
        fn_801C71BC(this_);
    }
    *(s32*)(this_ + 0x98) = ClassifyBamAngleToQuadrant((u16)*(s16*)(this_ + 0x33c));
}

extern "C" void Slk2_ExitState(void* this_, s32 state);
extern "C" void fn_800FEB78(void* this_, s32 opcode);

static inline u8 slk2CheckReach(void* this_, f32 r) {
    u8 result = 0;
    char* p = (char*)this_;
    s32 idx = Actor_FindPlayerInRange(this_, lbl_8053EE08, p + 0xc);
    if (idx >= 0) {
        if (fn_801D0D50(this_, idx, p + 0xc, r)) {
            result = 1;
        }
    }
    return result;
}

static inline void slk2SetAnim(u8* p, s32 anim) {
    if (*(s32*)(p + 0x340) != anim) {
        fn_800FEB78(p + 0x340, anim);
    }
}

static inline void slk2SetHitBox(u8* p, f32 a, f32 b) {
    *(f32*)(p + 0x60) = a;
    *(f32*)(p + 0x64) = a;
    *(f32*)(p + 0x68) = b;
    *(f32*)(p + 0x6c) = b;
    *(f32*)(p + 0x70) = *(f32*)(p + 0x60);
    *(f32*)(p + 0x74) = *(f32*)(p + 0x64);
    *(f32*)(p + 0x78) = *(f32*)(p + 0x68);
    *(f32*)(p + 0x7c) = *(f32*)(p + 0x6c);
}

static inline void slk2SetHurtBox(u8* p, f32 a, f32 b) {
    *(f32*)(p + 0x80) = a;
    *(f32*)(p + 0x84) = a;
    *(f32*)(p + 0x88) = b;
    *(f32*)(p + 0x8c) = b;
}

static inline void slk2SetBoxes(u8* p, f32 a, f32 b) {
    slk2SetHitBox(p, a, b);
    slk2SetHurtBox(p, a, b);
}

static inline s32 slk2RandRange(s32 lo, s32 hi) {
    return lo + RandomInt(hi - lo + 1);
}

#pragma auto_inline off
extern "C" void fn_80214740(void* p, s32 room, void* pos, s32 flag);
extern "C" void Hud_ShowMessage(void* a, s32 b, s32 c, s32 d);
extern "C" void Sound_StartBgm(void* a, s32 b, s32 c, s32 d);
extern "C" void fn_802D6BC8(void* a, s32 b);
extern "C" void fn_801F6884(void* a);
extern "C" void fn_8022ADE4(void);
extern "C" void fn_8021425C(void* p, s32 a, s32 b, void* pos, s32 room);
extern "C" void SetCurrentSlotIndex(void* p, s32 idx);
extern "C" void fn_801C7F98(void* this_);
extern "C" void fn_801C7EE4(void* this_);
extern "C" void fn_801D3320(void* this_);
extern "C" u8 fn_801C1314(void* rec);
extern "C" void fn_80134DE4(void* a, s32 b, s32 c);
extern "C" void InitFlagBlock3c_WithFlag(void* p, u8 flag);
extern const f32 lbl_8053EE48;
extern const f32 lbl_8053EE4C;
extern const f32 lbl_8053EE54;
extern const f32 lbl_8053EE58;
extern "C" void Slk2_SetState(void* this_, s32 state) {
    u8* p = (u8*)this_;
    Slk2_ExitState(this_, state);
    switch (state) {
    case 2:
        *(s32*)(p + 0x250) = 1;
        if (!(*(u32*)(p + 0x230) & 0x2000) && (*(u32*)(p + 0x230) & 0x4000)) {
            if (*(u16*)((u8*)fn_801C0D70() + 2) >= 2) {
                *(s32*)(p + 0x250) += RandomInt(0x2d);
            }
        }
        break;
    case 3:
        if (*(s32*)((u8*)fn_801C0D70() + 0x50) >= 0) {
            *(s32*)(p + 0x250) = 0xa0;
        } else {
            *(s32*)(p + 0x250) = 0xeb;
        }
        fn_80214740(p + 0x4ec, *(s32*)(p + 4), p + 0xc, 0);
        break;
    case 4:
        *(u8*)(p + 0x11d) = 1;
        if (*(s32*)((u8*)fn_801C0D70() + 0x50) >= 0) {
            *(f32*)(p + 0x10) += lbl_8053EE1C;
        }
        *(f32*)(p + 0x44) = lbl_8053EE48;
        fn_800FEB78(p + 0x340, 4);
        Actor_PlaySound(this_, 0x40035, 0);
        {
            s32 room = *(s32*)(p + 4);
            if (*(u8*)((u32)GetAreaManager() + 0x10000 + room + 0x31df) != 0) {
                slk2SetHurtBox(p, lbl_8053EE20, lbl_8053EE14);
            }
        }
        break;
    case 5:
        if (fn_801C11F0(fn_801C0D70()) || (*(u16*)fn_801C0D70() & 1)) {
            *(s32*)(p + 0x250) = 0x3c;
        } else {
            *(s32*)(p + 0x250) = 0xf;
        }
        fn_800FEB78(p + 0x340, 0);
        break;
    case 6:
        if (*(u16*)fn_801C0D70() & 2) {
            if (*(u32*)(p + 0x230) & 0x2000) {
                Actor_PlaySound(this_, 0x400d7, 0);
            }
            *(s32*)(p + 0x250) = 0x1e;
        } else if (*(u16*)fn_801C0D70() & 4) {
            if (*(u32*)(p + 0x230) & 0x2000) {
                Actor_PlaySound(this_, 0x4003a, 0);
            }
            *(s32*)(p + 0x250) = 0x3c;
        }
        if (!(*(u32*)(p + 0x230) & 0x4000)) {
            s32 room = *(s32*)(p + 4);
            if (*(u8*)((u32)GetAreaManager() + 0x10000 + room + 0x31df) != 0) {
                slk2SetHurtBox(p, lbl_8053EE20, lbl_8053EE14);
            }
            u8* rec = (u8*)fn_801C0D70();
            *(JGeometry::TVec3f*)(p + 0xc) = *(JGeometry::TVec3f*)(rec + 0x54);
            *(JGeometry::TVec3f*)(p + 0x18) = *(JGeometry::TVec3f*)(rec + 0x54);
            *(f32*)(p + 0x3c) = (lbl_8053EE28 / (f32)*(s32*)(p + 0x250)) * (*(f32*)(p + 0x24) - *(f32*)(p + 0xc));
            *(f32*)(p + 0x40) = (lbl_8053EE28 / (f32)*(s32*)(p + 0x250)) * (*(f32*)(p + 0x28) - *(f32*)(p + 0x10));
            if (*(u16*)fn_801C0D70() & 2) {
                *(f32*)(p + 0x44) = lbl_8053EE08;
                *(s16*)(p + 0x33c) = 0;
                fn_800FEB78(p + 0x340, 0);
            } else if (*(u16*)fn_801C0D70() & 4) {
                *(f32*)(p + 0x44) = lbl_8053EE38 * (-gZnljGravity * (f32)*(s32*)(p + 0x250));
                f32 ang = JMath::atanTable_.atan2_(*(f32*)(p + 0x3c), *(f32*)(p + 0x40));
                *(s16*)(p + 0x33c) = (s16)(ang * lbl_8053EE4C);
                fn_800FEB78(p + 0x340, 4);
            }
        }
        break;
    case 7:
    case 8:
    case 9:
    case 0xb:
        *(f32*)(p + 0x258) = lbl_8053EE08;
        *(f32*)(p + 0x254) = lbl_8053EE08;
        *(f32*)(p + 0x3c) = lbl_8053EE08;
        *(f32*)(p + 0x40) = lbl_8053EE08;
        *(f32*)(p + 0x44) = lbl_8053EE08;
        if (state != 0xb) {
            u8 off = (*(u32*)((u8*)fn_801C0D70() + 0x50) >> 31) ^ 1;
            if (!off) {
                *(f32*)(p + 0xc) = *(f32*)(p + 0x24);
                *(f32*)(p + 0x10) = *(f32*)(p + 0x28);
                *(f32*)(p + 0x14) = *(f32*)(p + 0x2c);
            }
        }
        slk2SetAnim(p, 0);
        break;
    case 0xa:
        *(f32*)(p + 0x254) = lbl_8053EE08;
        *(f32*)(p + 0x258) = lbl_8053EE28;
        *(s16*)(p + 0x33c) = 0;
        slk2SetAnim(p, 1);
        break;
    case 0xc:
        if (*(u32*)(p + 0x230) & 0x2000) {
            Hud_ShowMessage(gHud, 0x19b, 0, 0);
            Sound_StartBgm(gSoundMgr, 0x100000d, 1, 0);
            fn_802D6BC8(GetAreaManager(), 1);
        }
        break;
    case 0xd:
        if (*(u16*)(p + 0x94) % 4 == 0) {
            fn_80214740(p + 0x4ec, *(s32*)(p + 4), p + 0xc, 1);
        }
        break;
    case 0xe:
    case 0xf:
    case 0x10:
        if (state == 0xe) {
            if (*(u32*)(p + 0x230) & 0x2000) {
                if (*(s32*)((u8*)fn_801C0D70() + 0x50) >= 0) {
                    *(u16*)fn_801C0D70() |= 0x40;
                }
                fn_801F6884(GetActorPool());
                fn_8022ADE4();
            }
            *(u8*)(p + 0x11d) = 1;
            if (!(*(u32*)(p + 0x524) & 2)) {
                u8 off = (*(u32*)((u8*)fn_801C0D70() + 0x50) >> 31) ^ 1;
                if (!off) {
                    *(f32*)(p + 0xc) = *(f32*)(p + 0x24);
                    *(f32*)(p + 0x10) = *(f32*)(p + 0x28);
                    *(f32*)(p + 0x14) = *(f32*)(p + 0x2c);
                }
            }
            *(f32*)(p + 0x3c) = lbl_8053EE08;
            *(f32*)(p + 0x40) = lbl_8053EE08;
            *(f32*)(p + 0x44) = lbl_8053EE08;
            *(u32*)(p + 0x230) &= ~0x100;
            slk2SetBoxes(p, lbl_8053EE20, lbl_8053EE14);
            fn_8021425C(p + 0x358, 0, (*(u32*)(p + 0x90) >> 8) & 0xf, p + 0xc, *(s32*)(p + 4));
            SetCurrentSlotIndex(p + 0x358, 0);
            *(s32*)(p + 0x250) = RandomInt(0x1a) + 5;
            TurnTimer_Reset(p + 0x550);
        } else if (state == 0x10) {
            *(s32*)(p + 0x250) = slk2RandRange(lbl_8046A748[*(s32*)(p + 0x564)].unk6, lbl_8046A748[*(s32*)(p + 0x564)].unk8);
            *(u32*)(p + 0x230) &= ~0x800000;
        } else if (state == 0xf) {
            *(s32*)(p + 0x250) = RandomInt(0x10) + 0xf;
            TurnTimer_Reset(p + 0x550);
        }
        *(f32*)(p + 0x258) = lbl_8053EE08;
        slk2SetAnim(p, 0);
        *(f32*)(p + 0x5a4) = (f32)(RandomInt(0x1f) + 0x46);
        *(u16*)(p + 0x5a0) = RandomInt(0x12d) + 0x12c;
        *(u16*)(p + 0x5a2) = RandomInt(0x12c1) + 0x258;
        break;
    case 0x11:
        if (*(s32*)(p + 0x248) != 0x17 && *(s32*)(p + 0x248) != 0x18) {
            *(f32*)(p + 0x258) = lbl_8053EE28;
            slk2SetAnim(p, 1);
            if (*(s32*)(p + 0x248) != 0x16) {
                *(f32*)(p + 0x5a8) = (f32)(RandomInt(0x51) + 0x78);
                *(s32*)(p + 0x2a8) = 0;
                fn_801C7F98(this_);
                fn_801C7EE4(this_);
            }
        }
        break;
    case 0x12:
        if (slk2CheckReach(this_, lbl_8053EE1C)) {
            *(s32*)(p + 0x250) = 2;
        } else {
            *(s32*)(p + 0x250) = 0x5a;
        }
        *(f32*)(p + 0x254) = lbl_8053EE08;
        *(f32*)(p + 0x258) = lbl_8053EE08;
        slk2SetAnim(p, 0);
        {
            f32 ang = JMath::atanTable_.atan2_(*(f32*)(p + 0x32c) - *(f32*)(p + 0xc), *(f32*)(p + 0x330) - *(f32*)(p + 0x10));
            *(s16*)(p + 0x33c) = (s16)(ang * lbl_8053EE4C);
        }
        *(u32*)(p + 0x230) &= ~0x20000;
        break;
    case 0x13:
        if (slk2CheckReach(this_, lbl_8053EE1C)) {
            *(s32*)(p + 0x250) = 2;
        } else {
            *(s32*)(p + 0x250) = 0x1e;
        }
        *(f32*)(p + 0x258) = lbl_8053EE08;
        fn_800FEB78(p + 0x340, 4);
        break;
    case 0x14:
        *(f32*)(p + 0x258) = lbl_8053EE08;
        *(u32*)(p + 0x230) |= 0x100;
        slk2SetBoxes(p, lbl_8053EE28, lbl_8053EE50);
        ((JGeometry::TVec3f*)(p + 0x3c))->set(lbl_8053EE54 * (*(f32*)(p + 0x32c) - *(f32*)(p + 0xc)), lbl_8053EE54 * (*(f32*)(p + 0x330) - *(f32*)(p + 0x10)), lbl_8053EE38 * (lbl_8053EE24 * -gZnljGravity));
        {
            f32 ang = JMath::atanTable_.atan2_(*(f32*)(p + 0x3c), *(f32*)(p + 0x40));
            *(s16*)(p + 0x33c) = (s16)(ang * lbl_8053EE4C);
        }
        Actor_PlaySound(this_, 0x40036, 0);
        break;
    case 0x17:
    case 0x18:
    case 0x19:
    case 0x1a:
        *(f32*)(p + 0x258) = lbl_8053EE28;
        *(s32*)(p + 0x2a8) = 0;
        slk2SetHitBox(p, lbl_8053EE28, lbl_8053EE50);
        *(u32*)(p + 0x230) |= 0x1100;
        *(u32*)(p + 0x230) &= ~0x20000;
        if (state != 0x17) {
            if (*(s32*)(p + 0x58c) == 1) {
                fn_80214740(p + 0x4ec, *(s32*)(p + 0x57c), p + 0x580, 1);
            } else {
                Actor_PlaySound(this_, 0x4004a, 0);
            }
        }
        break;
    case 0x1b:
        if (*(s32*)(p + 0x248) == 0x11) {
            *(u8*)(p + 0x599) = 0x1e;
        }
        *(f32*)(p + 0x258) = lbl_8053EE28;
        slk2SetAnim(p, 1);
        *(f32*)(p + 0x5ac) = (f32)(RandomInt(0x10) + 0x41);
        *(u8*)(p + 0x595) = 0;
        *(u8*)(p + 0x596) = 1;
        break;
    case 0x1c:
        *(f32*)(p + 0x258) = lbl_8053EE08;
        fn_800FEB78(p + 0x340, 4);
        *(f32*)(p + 0x44) = lbl_8053EE48;
        *(u32*)(p + 0x230) |= 0x100;
        slk2SetHitBox(p, lbl_8053EE28, lbl_8053EE50);
        if (*(s32*)(p + 0x248) != 0x2a) {
            Actor_PlaySound(this_, 0x40036, 0);
        }
        break;
    case 0x1d:
        *(f32*)(p + 0x258) = lbl_8053EE08;
        *(u32*)(p + 0x230) |= 0x100;
        slk2SetHitBox(p, lbl_8053EE28, lbl_8053EE50);
        if (*(u16*)fn_801C0D70() & 0x400) {
            fn_80214E50(p + 0x4ec);
            *(u8*)(p + 0x59c) = 0x3c;
            slk2SetAnim(p, 0);
        }
        break;
    case 0x1e:
        if (*(s32*)(p + 0x248) == 0xd) {
            *(u8*)(p + 0x11d) = 1;
            if (!(*(u32*)(p + 0x524) & 2)) {
                u8 off = (*(u32*)((u8*)fn_801C0D70() + 0x50) >> 31) ^ 1;
                if (!off) {
                    *(f32*)(p + 0xc) = *(f32*)(p + 0x24);
                    *(f32*)(p + 0x10) = *(f32*)(p + 0x28);
                    *(f32*)(p + 0x14) = *(f32*)(p + 0x2c);
                }
            }
            *(f32*)(p + 0x3c) = lbl_8053EE08;
            *(f32*)(p + 0x40) = lbl_8053EE08;
            *(f32*)(p + 0x44) = lbl_8053EE08;
            *(u32*)(p + 0x230) &= ~0x100;
            slk2SetBoxes(p, lbl_8053EE20, lbl_8053EE14);
            fn_8021425C(p + 0x358, 0, (*(u32*)(p + 0x90) >> 8) & 0xf, p + 0xc, *(s32*)(p + 4));
            SetCurrentSlotIndex(p + 0x358, 0);
        }
        *(f32*)(p + 0x254) = lbl_8053EE08;
        *(f32*)(p + 0x258) = lbl_8053EE08;
        *(u32*)(p + 0x230) |= 0x100;
        slk2SetBoxes(p, lbl_8053EE28, lbl_8053EE50);
        fn_800FEB78(p + 0x340, 4);
        if (*(s32*)(p + 0x248) == 0xd) {
            s16 ang = *(u16*)(p + 0x94) * 0x10000 / 4 + 0x2000;
            f32 cos = JMath::sincosTable_.mTable[(u16)-ang >> 5].second;
            f32 sin = JMath::sincosTable_.mTable[(u16)-ang >> 5].first;
            f32 x = lbl_8053EE08 * cos - lbl_8053EE58 * sin;
            f32 y = lbl_8053EE08 * sin + lbl_8053EE58 * cos;
            *(f32*)(p + 0x32c) = *(f32*)(p + 0x24);
            *(f32*)(p + 0x330) = *(f32*)(p + 0x28);
            *(f32*)(p + 0x334) = *(f32*)(p + 0x2c);
            *(f32*)(p + 0x32c) += x;
            *(f32*)(p + 0x330) += y;
            Actor_PlaySound(this_, 0x40035, 0);
        } else if (*(u16*)fn_801C0D70() & 0x400) {
            Actor_PlaySound(this_, 0x40036, 0);
        } else {
            fn_801D3320(this_);
            Actor_PlaySound(this_, 0x40036, 0);
        }
        ((JGeometry::TVec3f*)(p + 0x3c))->set(lbl_8053EE54 * (*(f32*)(p + 0x32c) - *(f32*)(p + 0xc)), lbl_8053EE54 * (*(f32*)(p + 0x330) - *(f32*)(p + 0x10)), lbl_8053EE38 * (lbl_8053EE24 * -gZnljGravity));
        {
            f32 ang = JMath::atanTable_.atan2_(*(f32*)(p + 0x3c), *(f32*)(p + 0x40));
            *(s16*)(p + 0x33c) = (s16)(ang * lbl_8053EE4C);
        }
        break;
    case 0x15:
    case 0x1f:
        if (state == 0x15) {
            if (slk2CheckReach(this_, lbl_8053EE1C)) {
                *(s32*)(p + 0x250) = 2;
            } else {
                *(s32*)(p + 0x250) = 0x1e;
            }
        } else {
            s32 idx = *(s32*)(p + 0x564);
            *(s32*)(p + 0x250) = slk2RandRange(lbl_8046A748[idx].unk2, lbl_8046A748[idx].unk4);
        }
        *(f32*)(p + 0x254) = lbl_8053EE08;
        *(f32*)(p + 0x258) = lbl_8053EE08;
        *(u8*)(p + 0x34d) = 8;
        *(u32*)(p + 0x230) &= ~0x100;
        slk2SetBoxes(p, lbl_8053EE20, lbl_8053EE14);
        break;
    case 0x16:
        if (slk2CheckReach(this_, lbl_8053EE1C)) {
            *(s32*)(p + 0x250) = 2;
        } else {
            *(s32*)(p + 0x250) = 0x5a;
        }
        *(f32*)(p + 0x258) = lbl_8053EE08;
        slk2SetAnim(p, 0);
        break;
    case 0x20:
        *(s32*)(p + 0x250) = 0xa;
        *(f32*)(p + 0x254) = lbl_8053EE08;
        *(f32*)(p + 0x258) = lbl_8053EE08;
        break;
    case 0x21:
        *(f32*)(p + 0x254) = lbl_8053EE08;
        *(f32*)(p + 0x258) = lbl_8053EE08;
        if (*(u32*)(p + 0x230) & 0x4000000) {
            slk2SetAnim(p, 0);
        } else {
            f32 ang = JMath::atanTable_.atan2_(*(f32*)(p + 0x3c), *(f32*)(p + 0x40));
            *(s16*)(p + 0x33c) = (s16)(ang * lbl_8053EE4C) - 0x8000;
            fn_800FEB78(p + 0x340, 5);
        }
        Actor_PlaySound(this_, 0x400c2, 0);
        break;
    case 0x22:
        *(s32*)(p + 0x250) = RandomInt(0x10) + 5;
        *(f32*)(p + 0x258) = lbl_8053EE28;
        slk2SetAnim(p, 1);
        *(s32*)(p + 0x2a8) = 0;
        *(u32*)(p + 0x230) |= 0x1000;
        *(f32*)(p + 0x5b0) = (f32)(RandomInt(0x15) + 0x14);
        break;
    case 0x23:
    case 0x24:
    case 0x25:
    case 0x26:
        *(f32*)(p + 0x254) = lbl_8053EE08;
        *(f32*)(p + 0x258) = lbl_8053EE08;
        if (state == 0x23) {
            Actor_PlaySound(this_, 0x40000, 0);
            Actor_PlaySound(this_, 0x400cc, 0);
            fn_800FEB78(p + 0x340, 2);
        } else {
            fn_800FEB78(p + 0x340, 9);
        }
        *(u8*)(p + 0x594) = 0;
        break;
    case 0x27:
    case 0x28:
        if (state == 0x27) {
            *(s32*)(p + 0x250) = RandomInt(1) + 0x5a;
        } else {
            *(s32*)(p + 0x250) = RandomInt(1) + 0x5a;
        }
        *(f32*)(p + 0x258) = lbl_8053EE08;
        if (*(s32*)(p + 0x340) != 3) {
            slk2SetAnim(p, 0);
        }
        break;
    case 0x29:
        *(f32*)(p + 0x258) = lbl_8053EE08;
        slk2SetAnim(p, 0);
        *(s32*)(p + 0x108) = *(s32*)(p + 0x244);
        *(u32*)(p + 0x230) |= 0x300;
        slk2SetHitBox(p, lbl_8053EE28, lbl_8053EE50);
        *(s32*)(p + 0xb0) = 0;
        Actor_PlaySound(this_, 0x40037, 0);
        *(u16*)((u8*)fn_801C0D70() + 6) += 1;
        if (fn_801C1314(fn_801C0D70())) {
            *(u32*)(p + 0x230) |= 0x8000000;
            fn_80134DE4(gGameContext, 0xa0, 0);
        } else if (*(u32*)(p + 0x230) & 0x10000) {
            fn_80134DE4(gGameContext, 3, 0);
        }
        break;
    case 0x2a:
        *(f32*)(p + 0x258) = lbl_8053EE08;
        *(u32*)(p + 0x230) |= 0x100;
        slk2SetHitBox(p, lbl_8053EE28, lbl_8053EE50);
        break;
    case 0x2b:
        *(f32*)(p + 0x254) = lbl_8053EE08;
        *(f32*)(p + 0x258) = lbl_8053EE08;
        *(s16*)(p + 0x33c) = 0;
        slk2SetAnim(p, 7);
        *(u32*)(p + 0x230) |= 0x100;
        slk2SetHitBox(p, lbl_8053EE28, lbl_8053EE50);
        break;
    case 0x2c:
        *(f32*)(p + 0x254) = lbl_8053EE08;
        *(f32*)(p + 0x258) = lbl_8053EE08;
        if (*(s32*)(p + 0x248) == 0x2b || *(s32*)(p + 0x248) == 0x1e) {
            slk2SetAnim(p, 0);
        }
        if (*(s32*)(p + 0x560) == 4) {
            *(s32*)(p + 0x560) = RandomInt(4);
        }
        InitFlagBlock3c_WithFlag(p + 0x548, *(s32*)(p + 0x560));
        {
            s32 cur = *(s32*)(p + 0x560);
            if (cur >= 0 && cur <= 3) {
                Actor_PlaySound(this_, lbl_80469450[cur], 0);
            }
        }
        *(u32*)(p + 0x230) |= 0x100;
        slk2SetHitBox(p, lbl_8053EE28, lbl_8053EE50);
        break;
    case 0x2d:
        *(f32*)(p + 0x254) = lbl_8053EE08;
        *(f32*)(p + 0x258) = lbl_8053EE08;
        *(s16*)(p + 0x33c) = 0;
        fn_800FEB78(p + 0x340, 8);
        *(u32*)(p + 0x230) |= 0x100;
        slk2SetHitBox(p, lbl_8053EE28, lbl_8053EE50);
        Actor_PlaySound(this_, 0x40036, 0);
        break;
    case 0x2e:
        *(f32*)(p + 0x258) = lbl_8053EE08;
        *(s16*)(p + 0x33c) = 0;
        slk2SetAnim(p, 7);
        break;
    case 0x2f:
        *(f32*)(p + 0x254) = lbl_8053EE08;
        *(f32*)(p + 0x258) = lbl_8053EE08;
        *(f32*)(p + 0x3c) = lbl_8053EE08;
        *(f32*)(p + 0x40) = lbl_8053EE08;
        *(f32*)(p + 0x44) = lbl_8053EE08;
        slk2SetAnim(p, 0);
        *(u32*)(p + 0x230) |= 0x100;
        slk2SetHitBox(p, lbl_8053EE28, lbl_8053EE50);
        *(s32*)(p + 0x2a8) = 0;
        break;
    }
    *(s32*)(p + 0x24c) = 0;
    *(s32*)(p + 0x248) = state;
    *(s32*)(p + 0x98) = ClassifyBamAngleToQuadrant((u16)*(s16*)(p + 0x33c));
}
#pragma auto_inline reset

extern "C" void Slk2_ExitState(void* actor, s32 nextState) {
    // Restore Shadow Link's bounds, flags and saved position as needed when leaving a state.
    Slk2* link = (Slk2*)actor;
    f32 upper;
    f32 lower;

    link->mFlags &= ~0x40000;
    link->mStateFrames = 0;
    if (nextState != 0x12 && link->mState != 0x12 &&
        nextState != 0x13 && link->mState != 0x13 &&
        nextState != 0x14 && link->mState != 0x14 &&
        nextState != 0x15 && link->mState != 0x15 &&
        nextState != 0x16 && link->mState != 0x16 &&
        nextState != 0x17 && link->mState != 0x17 &&
        nextState != 0x18 && link->mState != 0x18) {
        link->field_55D = 0;
    }
    if (link->mState == SLK2_STATE_11) {
        link->field_598 = 0;
    }
    lower = 1.0f;
    upper = -1.0f;
    link->mBounds52C[0] = lower;
    link->mBounds52C[1] = lower;
    link->mBounds52C[2] = upper;
    link->mBounds52C[3] = upper;
    switch (link->mState) {
    case 0x10:
        Slk2EffectGroup_Stop((u8*)link + 0x4ec);
        link->mFlags &= ~0x800000;
        break;
    case SLK2_STATE_11:
        link->mFlags &= ~0x1000;
        break;
    case 0x14:
        lower = -8.0f;
        upper = 8.0f;
        link->mFlags &= ~0x100;
        link->mBounds[0][0] = lower;
        link->mBounds[0][1] = lower;
        link->mBounds[0][2] = upper;
        link->mBounds[0][3] = upper;
        link->mBounds[1][0] = link->mBounds[0][0];
        link->mBounds[1][1] = link->mBounds[0][1];
        link->mBounds[1][2] = link->mBounds[0][2];
        link->mBounds[1][3] = link->mBounds[0][3];
        link->mBounds[2][0] = lower;
        link->mBounds[2][1] = lower;
        link->mBounds[2][2] = upper;
        link->mBounds[2][3] = upper;
        break;
    case 0x17:
    case 0x18:
    case 0x19:
        lower = -8.0f;
        upper = 8.0f;
        link->mFlags &= ~0x1100;
        link->mBounds[0][0] = lower;
        link->mBounds[0][1] = lower;
        link->mBounds[0][2] = upper;
        link->mBounds[0][3] = upper;
        link->mBounds[1][0] = link->mBounds[0][0];
        link->mBounds[1][1] = link->mBounds[0][1];
        link->mBounds[1][2] = link->mBounds[0][2];
        link->mBounds[1][3] = link->mBounds[0][3];
        link->mFlags |= 0x40000;
        if (link->mState == 0x17) {
            link->field_59B = 6;
            break;
        }
        if (link->mState == 0x19) {
            link->field_560 = RandomInt(4);
        }
        link->mRoom = link->mSavedRoom;
        *(JGeometry::TVec3f*)&link->mPosX = *(JGeometry::TVec3f*)&link->mSavedPos;
        *(JGeometry::TVec3f*)&link->mPrevPos = *(JGeometry::TVec3f*)&link->mSavedPos;
        break;
    case 0x20:
        link->mFlags &= ~0x80000;
        break;
    case 0x21:
        link->mFlags &= ~0x4000000;
        break;
    case 0x12:
    case 0x13:
    case 0x15:
    case 0x16:
    case 0x2f:
        lower = -8.0f;
        upper = 8.0f;
        link->mFlags &= ~0x100;
        link->mBounds[0][0] = lower;
        link->mBounds[0][1] = lower;
        link->mBounds[0][2] = upper;
        link->mBounds[0][3] = upper;
        link->mBounds[1][0] = link->mBounds[0][0];
        link->mBounds[1][1] = link->mBounds[0][1];
        link->mBounds[1][2] = link->mBounds[0][2];
        link->mBounds[1][3] = link->mBounds[0][3];
        break;
    }
}

extern "C" int fn_801C5340(void) { return 0; }

extern "C" u8 fn_801C5348(void* this_, f32 r) {
    u8 result = 0;
    char* p = (char*)this_;
    s32 idx = Actor_FindPlayerInRange(this_, lbl_8053EE08, p + 0xc);
    if (idx >= 0) {
        if (fn_801D0D50(this_, idx, p + 0xc, r)) {
            result = 1;
        }
    }
    return result;
}

extern "C" bool fn_801C53C4(void* thisObj) {
	return ((*(u32*)((char*)thisObj + 0x230) & 0x40000) != 0 && *(u8*)((char*)thisObj + 0x55c) <= 20) ? true : false;
}

extern "C" void fn_801C53F8(void* this_) {
    u8 off = (*(u32*)((char*)fn_801C0D70() + 0x50) >> 31) ^ 1;
    if (!off && (*(u32*)((char*)this_ + 0x230) & 0x2000)) {
        fn_801C12B8(fn_801C0D70());
    }
}

extern "C" void ItemBase_Init(void* this_);
extern "C" u16 fn_801C14A8(void* this_, void* param_2);
extern "C" void fn_802157B8(void* flags, u8 level);
extern "C" void fn_800FEB78(void* this_, s32 opcode);
extern "C" void fn_801C544C(void* this_) {
    u32 mode;
    void* sub;
    s32 level;
    f32 b;
    f32 a;

    ItemBase_Init(this_);
    *(u16*)((char*)this_ + 0x94) = fn_801C14A8(fn_801C0D70(), *(void**)((char*)this_ + 0x198));
    mode = (*(u32*)((char*)this_ + 0x90) >> 5) & 7;
    if (mode == 1 || mode == 2) {
        *(u32*)((char*)this_ + 0x230) |= 0x6000;
        sub = fn_801C0D70();
        *(f32*)((char*)sub + 0x54) = *(f32*)((char*)this_ + 0xc);
        *(f32*)((char*)sub + 0x58) = *(f32*)((char*)this_ + 0x10);
        *(f32*)((char*)sub + 0x5c) = *(f32*)((char*)this_ + 0x14);
        switch (mode) {
        case 1:
            sub = fn_801C0D70();
            *(u16*)sub |= 2;
            break;
        case 2:
            sub = fn_801C0D70();
            *(u16*)sub |= 4;
            break;
        }
    } else if (mode == 3) {
        *(u32*)((char*)this_ + 0x230) |= 0x4000;
    }
    if (*(u32*)((char*)this_ + 0x230) & 0x4000) {
        sub = fn_801C0D70();
        *(u16*)((char*)sub + 2) += 1;
    }
    *(u8*)((char*)this_ + 0x55e) = (u8)(*(u32*)((char*)this_ + 0x90) >> 20);
    if (*(u8*)((char*)this_ + 0x55e) == 0) {
        *(u8*)((char*)this_ + 0x55e) = 10;
    }
    level = *(s32*)((char*)this_ + 0x90) & 0x1f;
    if (level > 8) {
        level = 8;
    } else if (level < 0) {
        level = 0;
    }
    fn_802157B8((char*)this_ + 0x524, (u8)level);
    b = lbl_8053EE50;
    a = lbl_8053EE28;
    *(f32*)((char*)this_ + 0x60) = a;
    *(f32*)((char*)this_ + 0x64) = a;
    *(f32*)((char*)this_ + 0x68) = b;
    *(f32*)((char*)this_ + 0x6c) = b;
    *(f32*)((char*)this_ + 0x70) = *(f32*)((char*)this_ + 0x60);
    *(f32*)((char*)this_ + 0x74) = *(f32*)((char*)this_ + 0x64);
    *(f32*)((char*)this_ + 0x78) = *(f32*)((char*)this_ + 0x68);
    *(f32*)((char*)this_ + 0x7c) = *(f32*)((char*)this_ + 0x6c);
    *(f32*)((char*)this_ + 0x80) = a;
    *(f32*)((char*)this_ + 0x84) = a;
    *(f32*)((char*)this_ + 0x88) = b;
    *(f32*)((char*)this_ + 0x8c) = b;
    *(u32*)((char*)this_ + 0xb0) = 0x50303;
    *(u32*)((char*)this_ + 0x230) |= 0x100;
    *(u8*)((char*)this_ + 0x11d) = 0;
    *(u32*)((char*)this_ + 0x108) = 1000;
    *(u32*)((char*)this_ + 0x244) = *(u32*)((char*)this_ + 0x108);
    *(u32*)((char*)this_ + 0x114) = 2;
    *(u8*)((char*)this_ + 0x196) = 1;
    *(u16*)((char*)this_ + 0x33c) = 0;
    *(u32*)((char*)this_ + 0x98) = 2;
    *(u32*)((char*)this_ + 0x248) = 0;
    *(u32*)((char*)this_ + 0x24c) = 0;
    *(s32*)((char*)this_ + 0x250) = -1;
    *(f32*)((char*)this_ + 0x254) = lbl_8053EE08;
    *(f32*)((char*)this_ + 0x258) = lbl_8053EE08;
    fn_800FEB78((char*)this_ + 0x340, 0);
    *(f32*)((char*)this_ + 0x32c) = *(f32*)((char*)this_ + 0xc);
    *(f32*)((char*)this_ + 0x330) = *(f32*)((char*)this_ + 0x10);
    *(f32*)((char*)this_ + 0x334) = *(f32*)((char*)this_ + 0x14);
}

extern "C" u32 fn_801C5660(u32 a, u32 b, u32 c, u32 d, u32 e) {
    return ((e & 0xff) << 20) | ((d & 0xf) << 12) | ((c & 0xf) << 8) | ((b & 7) << 5) | (a & 0x1f);
}

extern "C" void* fn_801C5680(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        char* p = (char*)this_;
        *(void**)p = lbl_804A43E8;
        fn_801C1440(fn_801C0D70(), *(u32*)(p + 0x198));
        __dt__15Slk2EffectGroupFv(p + 0x4ec, -1);
        if (this_ != 0) {
            *(void**)p = lbl_804A46F4;
            if (this_ != 0) {
                *(void**)p = lbl_804A4808;
                if (p + 0x270 != 0) {
                    if (p + 0x294 != 0) {
                        *(void**)(p + 0x294) = lbl_8049CC34;
                    }
                }
                __dt__5ActorFv(this_, 0);
            }
        }
        if (freeFlag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

extern "C" void* fn_801C573C(void* this_) {
    char* p = (char*)this_;
    fn_801D1974(this_);
    *(void**)p = lbl_804A43E8;
    Slk2_ResetFlags7(p + 0x358);
    Slk2_InitVtablePairRecord(p + 0x4ec);
    Slk2_ResetBlock0x0(p + 0x524);
    fn_80217128(p + 0x528);
    fn_80218A8C(p + 0x540);
    ResetFlagBlock3c_Zero(p + 0x548);
    TurnTimer_Reset(p + 0x550);
    *(u8*)(p + 0x55c) = 0;
    *(u8*)(p + 0x55d) = 0;
    *(u8*)(p + 0x55e) = 0;
    *(s32*)(p + 0x560) = 4;
    *(s32*)(p + 0x564) = 0;
    *(s32*)(p + 0x568) = lbl_8046A748[0].unk0;
    *(s32*)(p + 0x56c) = 0;
    *(f32*)(p + 0x570) = lbl_8053EE08;
    *(f32*)(p + 0x574) = lbl_8053EE08;
    *(f32*)(p + 0x578) = lbl_8053EE08;
    *(s32*)(p + 0x57c) = 0;
    *(f32*)(p + 0x580) = lbl_8053EE08;
    *(f32*)(p + 0x584) = lbl_8053EE08;
    *(f32*)(p + 0x588) = lbl_8053EE08;
    *(s32*)(p + 0x58c) = 0;
    *(s32*)(p + 0x590) = -1;
    *(u8*)(p + 0x594) = 0;
    *(u8*)(p + 0x595) = 0;
    *(u8*)(p + 0x596) = 0;
    *(u8*)(p + 0x597) = 0;
    *(u8*)(p + 0x598) = 0;
    *(u8*)(p + 0x599) = 0;
    *(u8*)(p + 0x59a) = 0;
    *(u8*)(p + 0x59b) = 0;
    *(u8*)(p + 0x59c) = 0;
    *(u16*)(p + 0x59e) = 0;
    *(u16*)(p + 0x5a0) = 0;
    *(u16*)(p + 0x5a2) = 0;
    *(f32*)(p + 0x5a4) = lbl_8053EE08;
    *(f32*)(p + 0x5a8) = lbl_8053EE08;
    *(f32*)(p + 0x5ac) = lbl_8053EE08;
    *(f32*)(p + 0x5b0) = lbl_8053EE08;
    *(void**)(p + 0x520) = this_;
    *(void**)(p + 0x528) = this_;
    *(void**)(p + 0x540) = this_;
    return this_;
}

extern "C" void* dtor_801CBBE8(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        char* p = (char*)this_;
        *(void**)p = lbl_804A46F4;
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

extern "C" void* dtor_801C5854(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        char* p = (char*)this_;
        *(void**)p = lbl_804A46F4;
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

// Initialize the nine shared JAS pools once and register their destructors.
#include "Game/SinitPoolChain.h"
#include "JSystem/JMath/JMath.h"
