#include "Game/RegionalOffsets.h"
#include "Game/ItemBase.h"

extern "C" void* fn_801D0F40(void* this_);
extern "C" void* GetActorPool();
extern "C" void* ActorPool_GetByHandle(void* mgr, s32 idx);
extern "C" void ActorGroup_OnMemberGone(void*, u16);
extern "C" void v07__5ActorFv(void*);
extern "C" u32 Actor_ApplyHit(void*, u32, void*, u32, u32, u32);
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JMath/JMath.h"
#include "JSystem/JGeometry/Box.h"
#include "Game/SinitPoolChain.h"
#include "Game/Fosl.h"
static inline void setFobrVelocity(u8* p, const f32 x, const f32 y, const f32 z) {
    *(f32*)(p + 0x2b4) = x;
    *(f32*)(p + 0x2b8) = y;
    *(f32*)(p + 0x2bc) = z;
}

static inline f32 fobrScale(f32 value, const f32 scale) {
    value *= scale;
    return value;
}

struct ItemResMgr {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void* getRes(s32 type, char* name);
};

union FobrWord {
    u32 w;
    u8 b[4];
};

struct FobrArgs {
    u8 order[0x10];
    FobrWord f10;
    FobrWord f14;
    void* ptr;
    u8 b1c, b1d, b1e, b1f, b20, b21, b22, b23, b24, b25, b26;
    u8 pad0;
    u32 w28;
    u8 b2c, b2d, b2e;
    u8 pad1;
    u32 x30, x34, x38;
};


extern void* lbl_804A5D60[];
extern "C" void __dt__5ActorFv(void* this_, int flag);
extern "C" void __dl__FPv(void* this_);
extern void* lbl_804A4808[];
extern void* lbl_8049CC34[];
extern "C" f32 lbl_8053F970;
extern "C" const f32 lbl_8053F964;
extern "C" f32 gZnljGravity;
extern "C" const f32 lbl_8053F968;
extern "C" f32 lbl_8053F98C;
extern "C" f32 lbl_8053F990;
extern "C" f32 lbl_8053F994;
extern "C" f32 lbl_8053F998;
extern "C" f32 lbl_8053F99C;
extern "C" f32 lbl_8053F9A0;
extern "C" f32 lbl_8053F9A4;
extern "C" f32 lbl_8053F9A8;
extern "C" const f32 lbl_8053F988;
extern "C" u8 sincosTable___5JMath[];
extern "C" u8 sincosTable___5JMath[];
extern "C" void AnmSeqCtrl_SetSeq(u8* p, s32 a, s32 b, s32 c);
extern "C" void fn_801D22A0(u8* p, s32 a, s32 b);
extern "C" void Actor_PlaySound(u8* p, s32 a, s32 b);
extern "C" s32 Actor_FindPlayerInRange(u8* p, u8* pos, f32 f);
extern "C" s32 Actor_AngleToPlayerRecord(u8* p);
extern "C" s32 RandomInt(s32 a);
extern "C" void* fn_80209C14(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        char* p = (char*)this_;
        *(void**)p = lbl_804A5D60;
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

extern "C" void fn_80209CA4(ItemBase* this_, u32 index, u32 value, void* pos, u32 buf) {
    if ((u8)Actor_ApplyHit(this_, value, pos, 0, buf, index)) {
        this_->m230 &= ~0x80;
    }
}

extern "C" void SlmnPart_RequestGather(u8* this_, const JGeometry::TVec2<f32>* pos) {
    if ((*(volatile u32*)(this_ + 0x230) & 0x2000) != 0) {
        return;
    }
    *(u32*)(this_ + 0x230) |= 0x8000;
    *(JGeometry::TVec2<f32>*)(this_ + 0x2C8) = *pos;
}

extern "C" void SlmnPart_RequestMove(u8* this_, u32 value, u8 flag) {
    if ((*(volatile u32*)(this_ + 0x230) & 0x2000) != 0) {
        return;
    }
    *(u32*)(this_ + 0x230) |= 0x4000;
    *(u32*)(this_ + 0x2AC) = value;
    *(u8*)(this_ + 0x2B0) = flag;
}

extern "C" void fn_80209D44(ItemBase* this_) {
    this_->m230 |= 0x2000;
}

extern "C" int __float_epsilon[];
extern "C" f32 lbl_8053F960;
extern "C" char sFoslEnemySobFilename[];
extern "C" u8* gGameContext;
extern "C" u8* gGraphicsMgr;
extern "C" void Actor_DrawSprite(void* this_, const char* name, s32 id, DrawRec* rec, s32 p5, f32 a, f32 b);
extern "C" void Actor_DrawShadow(s32 room, void* pos, DrawRec* rec, s32 a, char* name, s32 id, s32 e);
extern "C" void Map_DrawSpriteFrame(void* mgr, void* pos, void* res, s32 id, f32 sx, f32 sy, DrawRec* rec);
static inline void setFobrScaleMtx(f32 (*m)[4], f32 x, f32 y, f32 z) {
    m[0][0] = x;
    m[0][1] = 0.0f;
    m[0][2] = 0.0f;
    m[1][0] = 0.0f;
    m[1][1] = y;
    m[1][2] = 0.0f;
    m[2][0] = 0.0f;
    m[2][1] = 0.0f;
    m[2][2] = z;
}
extern "C" void Fosl_Draw(Fosl* slime) {
    // Draw the scaled slime, bypassing GBA sprite submission in TV-only mode.
    if (slime->mDrawScale.isZero() == false) {
        DrawRec rec;
        rec.mLayer = 0;
        rec.mSubLayer = 0;
        f32 mtx[3][4];
        mtx[0][3] = 0.0f;
        mtx[1][3] = 0.0f;
        mtx[2][3] = 0.0f;
        setFobrScaleMtx(mtx, slime->mDrawScale.x, slime->mDrawScale.y, slime->mDrawScale.z);
        rec.mMatrix = mtx;

        s32 spriteId = slime->mAnimDraw.mSpriteOffset + FOSL_SPRITE_BASE;
        if ((slime->mFlags & FOSL_FLAG_DRAW_TV_ONLY) == 0) {
            Actor_DrawSprite(slime, sFoslEnemySobFilename, spriteId, &rec, 7, 1.0f, 1.0f);
        } else {
            if (slime->field_138 == 0) {
                Actor_DrawShadow(slime->mRoom, &slime->mPos, &rec, 7, sFoslEnemySobFilename, spriteId, 0);
            }
            if (slime->mRoom < 8) {
                void* sprites = (*(ItemResMgr**)(gGameContext + GAME_UI_ARCHIVE))->getRes('SOB ', sFoslEnemySobFilename);
                Map_DrawSpriteFrame(*(void**)(gGraphicsMgr + 0x20), &slime->mPos, sprites, spriteId, 1.0f, 1.0f, &rec);
            }
        }
    }
}

extern "C" void fn_80209FBC(u8* this_) {
    void* actor = ActorPool_GetByHandle(GetActorPool(), *(s32*)(this_ + 0x2A8));
    if (actor != 0) {
        ActorGroup_OnMemberGone(actor, *(u16*)(this_ + 0x94));
    }
    v07__5ActorFv(this_);
}

extern "C" void* GetActorPool();
extern "C" void* ActorPool_GetByHandle(void* mgr, s32 idx);
extern "C" void ActorGroup_OnMemberGone(void*, u16);
extern "C" void v07__5ActorFv(void*);
extern "C" u32 fn_801F2DB4(void*, u32, u32, void*);
extern "C" void fn_8020A008(ItemBase* this_) {
    this_->m230 |= 0x80;
}

extern "C" s32 Actor_FindOverlappingPlayer(void*, u32, void*, u32, s32);
extern "C" void* GetPlayerPosition(s32);
extern "C" s32 fn_8023B6CC(s32);
extern "C" void ActorGroup_OnMemberHit(void*, u16, s32, s32, void*, u32);
extern "C" s32 fn_8020A018(u8* this_) {
    u32 out;
    if (*(f32*)(this_ + 0x68) - *(f32*)(this_ + 0x60) > 0.0f &&
        *(f32*)(this_ + 0x6C) - *(f32*)(this_ + 0x64) > 0.0f) {
        s32 player = Actor_FindOverlappingPlayer(this_, 0, &out, 1, -1);
        if (player >= 0) {
            void* actor = ActorPool_GetByHandle(GetActorPool(), *(s32*)(this_ + 0x2A8));
            if (actor != 0) {
                ActorGroup_OnMemberHit(actor, *(u16*)(this_ + 0x94), player, fn_8023B6CC(player), GetPlayerPosition(player), out);
            }
        }
    }
    return 0;
}

extern "C" s32 fn_8020A0E8(u8* this_) {
    fn_801F2DB4(this_, *(u32*)(this_ + 0x1A0), 'NULL', 0);
    return 0;
}

extern f32 lbl_8053F96C;
extern "C" void Actor_GetProjectedBox70(char* this_, u8* buf);
extern "C" s32 FindPlayerArrowTouchingBox(u8* buf, u32 id, f32* pos);
extern "C" s32 fn_8023AA18(u8* buf, u32 id, f32* pos);
extern "C" s32 FindPlayerTouchingBox(u8* buf, u32 id, f32* pos);
extern "C" s32 FindPlayerPcdmTouchingBox(u8* buf, u32 id, f32* pos);
extern "C" u8 Slk2_GetArrowVelocity(s32 id, f32* v);
extern "C" void Slk2_ResolveBoomerangHit(s32 id, f32* pos, f32* buf, s32* out);
extern "C" void Slk2_ConsumePcdmHit(s32 id, s32* out, f32* v);
extern "C" u8 Cooldown_TryStartForPlayer(char* this_, s32 id);
extern "C" u8 Cooldown_TryStartForActor(char* this_, s32 id);
extern "C" void SpawnHitEffect117And118(u32 id, f32* p, s32 a, s32 b);
extern "C" u8 fn_8020A11C(char* this_) {
    s32 n;
    f32 pos[2];
    f32 p3[3];
    u8 bufC[24];
    s32 id;
    u8 hit;
    u8 wall;
    u8 r;

    if (*(f32*)(this_ + 0x78) - *(f32*)(this_ + 0x70) <= lbl_8053F964 ||
        *(f32*)(this_ + 0x7c) - *(f32*)(this_ + 0x74) <= lbl_8053F964) {
        return 0;
    }
    n = -1;
    hit = 0;
    wall = 0;

    Actor_GetProjectedBox70(this_, bufC);
    id = FindPlayerArrowTouchingBox(bufC, *(u32*)(this_ + 0x4), pos);
    if (id >= 0) {
        hit = Slk2_GetArrowVelocity(id, 0);
    } else {
        id = fn_8023AA18(bufC, *(u32*)(this_ + 0x4), pos);
        if (id >= 0) {
            wall = 1;
        } else {
            id = FindPlayerTouchingBox(bufC, *(u32*)(this_ + 0x4), pos);
            if (id >= 0) {
                Slk2_ResolveBoomerangHit(id, pos, 0, &n);
            } else {
                id = FindPlayerPcdmTouchingBox(bufC, *(u32*)(this_ + 0x4), pos);
                if (id >= 0) {
                    Slk2_ConsumePcdmHit(id, &n, 0);
                }
            }
        }
    }
    r = 0;
    if (id >= 0) {
        if (wall) {
            if (Cooldown_TryStartForPlayer(this_ + 0x1dc, id)) {
                r = 1;
            }
        } else if (hit || (n >= 0 && Cooldown_TryStartForActor(this_ + 0x1dc, n))) {
            r = 1;
        }
        if (r) {
            p3[0] = pos[0];
            p3[1] = pos[1];
            p3[2] = lbl_8053F96C;
            SpawnHitEffect117And118(*(u32*)(this_ + 0x4), p3, 0, 0);
        }
    }
    return r;
}

extern "C" void fn_8020A2C0(void* this_) {
    char* p = (char*)this_;
    switch (*(s32*)(p + 0x248)) {
    case 3:
        *(f32*)(p + 0x44) += lbl_8053F970 * gZnljGravity;
        break;
    case 1:
    case 5:
    case 7:
    case 8:
    case 9:
        switch (*(s32*)(p + 0x278)) {
        case 2:
        case 6:
            *(f32*)(p + 0x3c) = *(f32*)(p + 0x2b4);
            *(f32*)(p + 0x40) = *(f32*)(p + 0x2b8);
            break;
        default:
            *(f32*)(p + 0x40) = *(f32*)(p + 0x3c) = lbl_8053F964;
            break;
        }
        *(f32*)(p + 0x44) += gZnljGravity;
        break;
    default:
        *(f32*)(p + 0x40) = *(f32*)(p + 0x3c) = lbl_8053F964;
        ((ItemBase*)this_)->v31();
        break;
    }
}

static inline void fobrInterpolate(f32* value, const f32 target, const f32 frames) {
    f32 current;
    if (frames < *(f32*)__float_epsilon) {
        *value = target;
    } else {
        f32 k = lbl_8053F968 / frames;
        current = *value;
        *value = k * (target - current) + current;
    }
}

static inline void fobrApproach(f32* value, const f32 frames) {
    f32 current;
    if (frames < *(f32*)__float_epsilon) {
        *value = lbl_8053F964;
    } else {
        f32 k = lbl_8053F968 / frames;
        f32 target = lbl_8053F964;
        current = *value;
        *value = k * (target - current) + current;
    }
}

extern "C" const f32 lbl_8053F974;
extern "C" const f32 lbl_8053F978;
extern "C" void fn_8020AA78(u8* this_, s32 state);
extern "C" u8 AnmSeqCtrl_IsEndStop(void* p);
extern "C" u8 AnmSeqCtrl_IsEndPass(void* p);
extern "C" void fn_80207ECC(void* p);
extern "C" u8 fn_80207E58(void* p);
extern "C" void fn_80207E24(void* p);
extern "C" void fn_8020A384(u8* this_) {
    if (*(u32*)(this_ + 0x230) & 0x2000) {
        switch (*(s32*)(this_ + 0x248)) {
        case 8:
        case 11:
        case 12:
            break;
        default:
            switch (*(s32*)(this_ + 0x278)) {
            case 2:
            case 6:
                break;
            default:
                fn_8020AA78(this_, 0xb);
                break;
            }
            break;
        }
    }
    switch (*(s32*)(this_ + 0x248)) {
    case 0:
        if (*(s32*)(this_ + 0x24c) > 1 && AnmSeqCtrl_IsEndStop(this_ + 0x270)) {
            ((JGeometry::TBox2<f32>*)(this_ + 0x60))->i.set(lbl_8053F974, lbl_8053F974);
            ((JGeometry::TBox2<f32>*)(this_ + 0x60))->f.set(lbl_8053F978, lbl_8053F978);
            *(f32*)(this_ + 0x70) = *(f32*)(this_ + 0x60);
            *(f32*)(this_ + 0x74) = *(f32*)(this_ + 0x64);
            *(f32*)(this_ + 0x78) = *(f32*)(this_ + 0x68);
            *(f32*)(this_ + 0x7c) = *(f32*)(this_ + 0x6c);
            fn_8020AA78(this_, 1);
        }
        break;
    case 1:
        if (*(s32*)(this_ + 0x24c) > 1 && AnmSeqCtrl_IsEndStop(this_ + 0x270)) {
            switch (*(s32*)(this_ + 0x278)) {
            case 1:
                AnmSeqCtrl_SetSeq(this_ + 0x270, 2, 0, 0);
                break;
            case 2:
                AnmSeqCtrl_SetSeq(this_ + 0x270, 3, 0, 0);
                break;
            case 3:
                fn_8020AA78(this_, 2);
                break;
            }
        }
        break;
    case 2:
        if (*(s32*)(this_ + 0x24c) > 1 && AnmSeqCtrl_IsEndStop(this_ + 0x270)) {
            void* actor = ActorPool_GetByHandle(GetActorPool(), *(s32*)(this_ + 0x2a8));
            if (actor != 0) {
                fn_80207ECC(actor);
            }
            fn_8020AA78(this_, 7);
        }
        break;
    case 3:
        if (*(s32*)(this_ + 0x24c) > 1 && AnmSeqCtrl_IsEndStop(this_ + 0x270)) {
            fn_8020AA78(this_, 4);
        }
        break;
    case 4:
        if (*(s32*)(this_ + 0x24c) > 1 && AnmSeqCtrl_IsEndStop(this_ + 0x270)) {
            fn_8020AA78(this_, 5);
        }
        break;
    case 5:
        if (*(s32*)(this_ + 0x24c) > 1 && AnmSeqCtrl_IsEndStop(this_ + 0x270)) {
            switch (*(s32*)(this_ + 0x278)) {
            case 1:
                AnmSeqCtrl_SetSeq(this_ + 0x270, 2, 0, 0);
                break;
            case 2:
                AnmSeqCtrl_SetSeq(this_ + 0x270, 3, 0, 0);
                break;
            case 3:
                {
                    ((JGeometry::TBox2<f32>*)(this_ + 0x60))->i.set(lbl_8053F974, lbl_8053F974);
            ((JGeometry::TBox2<f32>*)(this_ + 0x60))->f.set(lbl_8053F978, lbl_8053F978);
                    *(f32*)(this_ + 0x70) = *(f32*)(this_ + 0x60);
                    *(f32*)(this_ + 0x74) = *(f32*)(this_ + 0x64);
                    *(f32*)(this_ + 0x78) = *(f32*)(this_ + 0x68);
                    *(f32*)(this_ + 0x7c) = *(f32*)(this_ + 0x6c);
                }
                {
                    void* actor = ActorPool_GetByHandle(GetActorPool(), *(s32*)(this_ + 0x2a8));
                    if (actor != 0) {
                        fn_80207ECC(actor);
                    }
                }
                fn_8020AA78(this_, 7);
                break;
            }
        }
        break;
    case 6:
        if (*(s32*)(this_ + 0x278) == 5 && AnmSeqCtrl_IsEndPass(this_ + 0x270)) {
            if (*(u32*)(this_ + 0x230) & 0x4000) {
                fn_8020AA78(this_, 7);
            } else if (*(u32*)(this_ + 0x230) & 0x8000) {
                fn_8020AA78(this_, 9);
            }
        }
        break;
    case 7:
        if (*(s32*)(this_ + 0x24c) > 1 && AnmSeqCtrl_IsEndStop(this_ + 0x270)) {
            switch (*(s32*)(this_ + 0x278)) {
            case 1:
                AnmSeqCtrl_SetSeq(this_ + 0x270, 2, 0, 0);
                Actor_PlaySound(this_, 0x50036, 0);
                break;
            case 2:
                AnmSeqCtrl_SetSeq(this_ + 0x270, 3, 0, 0);
                break;
            case 3:
                AnmSeqCtrl_SetSeq(this_ + 0x270, 4, 0, 0);
                break;
            case 4:
                *(u8*)(this_ + 0x2b1) = *(u8*)(this_ + 0x2b1) - 1;
                if (*(u8*)(this_ + 0x2b1) == 0) {
                    void* actor = ActorPool_GetByHandle(GetActorPool(), *(s32*)(this_ + 0x2a8));
                    if (actor != 0) {
                        if (fn_80207E58(actor)) {
                            fn_8020AA78(this_, 0xb);
                        } else {
                            fn_8020AA78(this_, 6);
                        }
                    } else {
                        fn_8020AA78(this_, 0xb);
                    }
                } else {
                    AnmSeqCtrl_SetSeq(this_ + 0x270, 1, 0, 0);
                }
                break;
            }
        }
        break;
    case 8:
        if (*(s32*)(this_ + 0x24c) > 1 && AnmSeqCtrl_IsEndStop(this_ + 0x270)) {
            switch (*(s32*)(this_ + 0x278)) {
            case 1:
                AnmSeqCtrl_SetSeq(this_ + 0x270, 2, 0, 0);
                Actor_PlaySound(this_, 0x50036, 0);
                break;
            case 2:
                AnmSeqCtrl_SetSeq(this_ + 0x270, 3, 0, 0);
                break;
            case 3:
                AnmSeqCtrl_SetSeq(this_ + 0x270, 4, 0, 0);
                break;
            case 4:
                *(u8*)(this_ + 0x2b1) = *(u8*)(this_ + 0x2b1) - 1;
                if (*(u8*)(this_ + 0x2b1) == 0) {
                    fn_8020AA78(this_, 0xb);
                } else {
                    AnmSeqCtrl_SetSeq(this_ + 0x270, 1, 0, 0);
                }
                break;
            }
        }
        break;
    case 9:
        if (*(s32*)(this_ + 0x24c) > 1 && AnmSeqCtrl_IsEndStop(this_ + 0x270)) {
            switch (*(s32*)(this_ + 0x278)) {
            case 1:
                AnmSeqCtrl_SetSeq(this_ + 0x270, 6, 0, 0);
                Actor_PlaySound(this_, 0x50039, 0);
                break;
            case 6:
                AnmSeqCtrl_SetSeq(this_ + 0x270, 3, 0, 0);
                break;
            case 3:
                fn_8020AA78(this_, 0xa);
                break;
            }
        }
        break;
    case 10:
        if (*(s32*)(this_ + 0x24c) > 1 && AnmSeqCtrl_IsEndStop(this_ + 0x270)) {
            void* actor = ActorPool_GetByHandle(GetActorPool(), *(s32*)(this_ + 0x2a8));
            if (actor != 0) {
                fn_80207E24(actor);
            }
            fn_8020AA78(this_, 6);
        }
        break;
    case 11:
        if (*(s32*)(this_ + 0x24c) > 1 && AnmSeqCtrl_IsEndStop(this_ + 0x270)) {
            fn_8020AA78(this_, 0xc);
        }
        break;
    case 12:
        if (*(s32*)(this_ + 0x24c) >= 0xc) {
            void* actor = ActorPool_GetByHandle(GetActorPool(), *(s32*)(this_ + 0x2a8));
            if (actor != 0) {
                *(u8*)((u8*)actor + 0x11c) = 0;
            }
            *(u8*)(this_ + 0x11c) = 0;
        } else {
            f32 x = (f32)(0xc - *(s32*)(this_ + 0x24c));
            if (x < *(f32*)__float_epsilon) {
                *(f32*)(this_ + 0x54) = lbl_8053F964;
            } else {
                f32 k = lbl_8053F968;
                x = k / x;
                *(f32*)(this_ + 0x54) += x * (lbl_8053F964 - *(f32*)(this_ + 0x54));
            }
            *(f32*)(this_ + 0x58) = *(f32*)(this_ + 0x54);
            *(f32*)(this_ + 0x5c) = *(f32*)(this_ + 0x54);
        }
        break;
    }
}

#pragma opt_propagation off
// Puts a FOSL slime in a new state: starts the state's animation and works out the velocity of its hop.
// A hop rises at half of (frames in the air * gravity), so that it lands right when its time is up
// (12 frames, or 22 for the long jump; gZnljGravity is the gravity, -0.2).
extern "C" void fn_8020AA78(u8* this_, s32 state) {
    Fosl* slime = (Fosl*)this_;
    if (slime->mFlags & FOSL_FLAG_DISMISSED) {
        switch (state) {
        case FOSL_STATE_FLEE: case FOSL_STATE_VANISH: case FOSL_STATE_SHRINK: break;
        default: return;
        }
    }
    switch (state) {
    case FOSL_STATE_APPEAR:
    case FOSL_STATE_THROWN:
    case FOSL_STATE_SHRINK:
        break;
    case FOSL_STATE_APPEAR_HOP:
        AnmSeqCtrl_SetSeq(slime->mAnimation, 1, 0, 0);
        setFobrVelocity(this_, 0.0f, 0.0f, 0.0f);
        break;
    case FOSL_STATE_APPEAR_LAND:
        AnmSeqCtrl_SetSeq(slime->mAnimation, 4, 0, 0);
        break;
    case FOSL_STATE_THROWN_LAND:
        AnmSeqCtrl_SetSeq(slime->mAnimation, 8, 0, 0);
        break;
    case FOSL_STATE_HOP_BACK: {
        f32 velX;
        f32 velY;
        f32 rate;
        AnmSeqCtrl_SetSeq(slime->mAnimation, 1, 0, 0);
        rate = 1.0f / 12.0f;
        velX = slime->mReturnOffsetX;
        velY = slime->mReturnOffsetY;
        velX = rate * velX;
        velY = rate * velY;
        f32 velZ = 0.5f * (12.0f * -gZnljGravity);
        slime->mHopVelX = velX;
        slime->mHopVelY = velY;
        slime->mHopVelZ = velZ;
        break;
    }
    case FOSL_STATE_WAIT:
        fn_801D22A0(slime->mAnimation, 5, 2);
        break;
    case FOSL_STATE_HOP:
        slime->mFlags &= ~FOSL_FLAG_HOP_ORDERED;
        slime->mDirection = slime->mOrderedDirection;
        AnmSeqCtrl_SetSeq(slime->mAnimation, 1, 0, 0);
        slime->mHopVelX = 0.0f;
        slime->mHopVelY = 0.0f;
        switch (slime->mDirection) {
        case FOSL_DIR_RIGHT:
            slime->mHopVelX = 1.4f;
            slime->mHopVelY = 0.0f;
            break;
        case FOSL_DIR_LEFT:
            slime->mHopVelX = -1.4f;
            slime->mHopVelY = 0.0f;
            break;
        case FOSL_DIR_DOWN:
            slime->mHopVelX = 0.0f;
            slime->mHopVelY = 1.4f;
            break;
        case FOSL_DIR_UP:
            slime->mHopVelX = 0.0f;
            slime->mHopVelY = -1.4f;
            break;
        }
        slime->mHopVelZ = 0.5f * (12.0f * -gZnljGravity);
        slime->mHopsLeft = slime->mOrderedHops;
        if (slime->mHopsLeft < 1) {
            slime->mHopsLeft = 1;
        }
        break;
    case FOSL_STATE_FLEE: {
        s16 angle;
        slime->mFlags &= ~FOSL_FLAG_DISMISSED;
        AnmSeqCtrl_SetSeq(slime->mAnimation, 1, 0, 0);
        // away from the nearest player, or any way when there's none
        s32 player = Actor_FindPlayerInRange(this_, this_ + 0xC, 0.0f);
        if (player >= 0) {
            angle = ((s16 (*)(u8*, s32))Actor_AngleToPlayerRecord)(this_, player) - 0x8000;
        } else {
            angle = RandomInt(0x10000);
        }
        f32 velY = JMath::sincosTable_.cosShort(angle);
        f32 velX = JMath::sincosTable_.sinShort(angle);
        velX *= 4.0f;
        f32 velZ = 0.5f * (12.0f * -gZnljGravity);
        slime->mHopVelX = velX;
        slime->mHopVelY = fobrScale(velY, 4.0f);
        slime->mHopVelZ = velZ;
        slime->mHopsLeft = 3;
        break;
    }
    case FOSL_STATE_JUMP_TO: {
        slime->mFlags &= ~FOSL_FLAG_JUMP_ORDERED;
        AnmSeqCtrl_SetSeq(slime->mAnimation, 1, 0, 0);
        f32 rate = 1.0f / 22.0f;
        f32 velY = rate * (slime->mJumpTargetY - slime->mPos.y);
        f32 velX = rate;
        velX *= slime->mJumpTargetX - slime->mPos.x;
        f32 velZ = 0.5f * (22.0f * -gZnljGravity);
        slime->mHopVelX = velX;
        slime->mHopVelY = velY;
        slime->mHopVelZ = velZ;
        break;
    }
    case FOSL_STATE_JUMP_LAND:
        AnmSeqCtrl_SetSeq(slime->mAnimation, 4, 0, 0);
        break;
    case FOSL_STATE_VANISH:
        AnmSeqCtrl_SetSeq(slime->mAnimation, 9, 0, 0);
        Actor_PlaySound(this_, 0x50038, 0);
        // an inside-out box: nothing can touch it anymore
        slime->mBox60.i.set(1.0f, 1.0f);
        slime->mBox60.f.set(-1.0f, -1.0f);
        slime->mBox70.i.x = slime->mBox60.i.x;
        slime->mBox70.i.y = slime->mBox60.i.y;
        slime->mBox70.f.x = slime->mBox60.f.x;
        slime->mBox70.f.y = slime->mBox60.f.y;
        break;
    }
    slime->mStateTimer = 0;
    slime->mState = state;
}
#pragma opt_propagation reset
extern "C" void* fn_8020B0B8(char* this_) {
    fn_801D0F40(this_);
    *(void**)this_ = lbl_804A5D60;
    f32 zero = 0.0f;
    *(s32*)(this_ + 0x2a8) = -1;
    *(s32*)(this_ + 0x2ac) = 0;
    *(u8*)(this_ + 0x2b0) = 1;
    *(u8*)(this_ + 0x2b1) = 0;
    *(f32*)(this_ + 0x2b4) = zero;
    *(f32*)(this_ + 0x2b8) = zero;
    *(f32*)(this_ + 0x2bc) = zero;
    *(f32*)(this_ + 0x2c0) = zero;
    *(f32*)(this_ + 0x2c4) = zero;
    *(f32*)(this_ + 0x2c8) = zero;
    *(f32*)(this_ + 0x2cc) = zero;
    return this_;
}

#include "JSystem/JAudio/JASFakeMatchFSA.h"

// Keep regional definitions that were present before source-tree consolidation.
#if !defined(VERSION_G4SJ01)
extern "C" void fn_8020AE2C(void* param_1) {
    f32 f1 = *(f32*)((u8*)param_1 + 0x24);
    f32 f0 = *(f32*)((u8*)param_1 + 0xc);
    f32 f3 = *(f32*)((u8*)param_1 + 0x28);
    f32 f2 = *(f32*)((u8*)param_1 + 0x10);
    f32 diff1 = f1 - f0;
    f32 diff2 = f3 - f2;
    *(f32*)((u8*)param_1 + 0x2c0) = diff1;
    *(f32*)((u8*)param_1 + 0x2c4) = diff2;
}
#endif
#if defined(VERSION_G4SJ01)
extern "C" void fn_8020AE2C(void* param_1) {
    f32 f1 = *(f32*)((u8*)param_1 + 0x24);
    f32 f0 = *(f32*)((u8*)param_1 + 0xc);
    f32 f3 = *(f32*)((u8*)param_1 + 0x28);
    f32 f2 = *(f32*)((u8*)param_1 + 0x10);
    *(f32*)((u8*)param_1 + 0x2c0) = f1 - f0;
    *(f32*)((u8*)param_1 + 0x2c4) = f3 - f2;
}

#endif

extern "C" void ItemBase_Init(u8* this_);
extern "C" void AnmSeqCtrl_SetSequenceTable(u8* p, void* data, s32 n);
extern "C" void AnmSeqCtrl_SetSeq(u8* p, s32 a, s32 b, s32 c);
extern "C" void Actor_PlaySound(u8* p, s32 a, s32 b);
extern "C" s32 Actor_FindPlayerInRange(u8* p, u8* pos, f32 f);
extern "C" s32 Actor_AngleToPlayerRecord(u8* p);
extern "C" s32 RandomInt(s32 a);
extern "C" u8 gFoslAnimSequences[];
extern "C" u8 sincosTable___5JMath[];
extern "C" void Fosl_Init(u8* slime) {
    // The leader selects whether the slime waits, appears or flies away from a player.
    Fosl* self = (Fosl*)slime;
    void* leader;
    ItemBase_Init(slime);
    self->mBox60.i.set(1.0f, 1.0f);
    self->mBox60.f.set(-1.0f, -1.0f);
    self->mBox70.i.x = self->mBox60.i.x;
    self->mBox70.i.y = self->mBox60.i.y;
    self->mBox70.f.x = self->mBox60.f.x;
    self->mBox70.f.y = self->mBox60.f.y;
    ((JGeometry::TBox2<f32>*)(slime + 0x80))->i.set(1.0f, 1.0f);
    ((JGeometry::TBox2<f32>*)(slime + 0x80))->f.set(-1.0f, -1.0f);
    *(s32*)(slime + 0xB0) = 0x50303;
    *(s32*)(slime + 0x98) = FOSL_DIR_DOWN;
    self->mFlags |= ITEMBASE_FLAG_NO_PUSH;
    *(u8*)(slime + 0x194) = 1;
    self->mLeader = *(s32*)(slime + 0x90);
    leader = ActorPool_GetByHandle(GetActorPool(), self->mLeader);
    AnmSeqCtrl_SetSequenceTable(self->mAnimation, gFoslAnimSequences, 10);
    switch (*(s32*)((u8*)leader + 0x340)) {
    case 0:
        self->mState = FOSL_STATE_WAIT;
        AnmSeqCtrl_SetSeq(self->mAnimation, 5, 2, 0);
        self->mBox60.i.set(-8.0f, -8.0f);
        self->mBox60.f.set(8.0f, 8.0f);
        self->mBox70.i.x = self->mBox60.i.x;
        self->mBox70.i.y = self->mBox60.i.y;
        self->mBox70.f.x = self->mBox60.f.x;
        self->mBox70.f.y = self->mBox60.f.y;
        break;
    case 1:
    case 2:
        self->mState = FOSL_STATE_APPEAR;
        AnmSeqCtrl_SetSeq(self->mAnimation, 0, 0, 0);
        Actor_PlaySound(slime, 0x50037, 0);
        break;
    case 3: {
        s16 launchAngle;
        self->mState = FOSL_STATE_THROWN;
        AnmSeqCtrl_SetSeq(self->mAnimation, 7, 0, 0);
        Actor_PlaySound(slime, 0x50037, 0);
        s32 target = Actor_FindPlayerInRange(slime, slime + 0xC, 0.0f);
        if (target >= 0) {
            launchAngle = ((s16 (*)(u8*, s32))Actor_AngleToPlayerRecord)(slime, target) - 0x8000;
        } else {
            launchAngle = RandomInt(0x10000);
        }
        f32 y = JMath::sincosTable_.cosShort(launchAngle);
        f32 x = JMath::sincosTable_.sinShort(launchAngle);
        x *= 1.5f;
        f32 z = 0.5f * (50.0f * (0.3f * -gZnljGravity));
        *(f32*)(slime + 0x2B4) = x;
        *(f32*)(slime + 0x2B8) = fobrScale(y, 1.5f);
        *(f32*)(slime + 0x2BC) = z;
        *(f32*)(slime + 0x3C) = *(f32*)(slime + 0x2B4);
        *(f32*)(slime + 0x40) = *(f32*)(slime + 0x2B8);
        *(f32*)(slime + 0x44) = *(f32*)(slime + 0x2BC);
        break;
    }
    }
    *(s32*)(slime + 0x24C) = 0;
    *(s32*)(slime + 0x250) = -1;
    *(f32*)(slime + 0x254) = 0.0f;
    *(f32*)(slime + 0x258) = 0.0f;
}
