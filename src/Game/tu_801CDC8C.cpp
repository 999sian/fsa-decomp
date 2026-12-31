// Game TU 801CDC8C-801D11FC (unnamed). Function bodies adapted from EverydaySimpleDev/FSA-Decomp (CC0).
// Only functions that re-verify byte-exact are included; the rest remain asm.
#include "Game/RegionalOffsets.h"
#include "types.h"
#include "Game/ItemBase.h"
#include "JSystem/JMath/JMath.h"
extern "C" void fn_801D1C18(void* obj);
extern "C" u8 Player_IsAvailable(u32 id);
extern "C" u32 Actor_IsPlayerInRoom(u8* this_, u32 id);
extern "C" s32 GetPlayerRoom(s32 id);
extern "C" s32 GetPlayerFormation(s32 id);
extern "C" u8 IsPlayerLinked(s32 id);
extern "C" s32 ApproachByStep(f32* value, f32 target, f32 step);
extern "C" u8* GetAreaManager();
extern const f32 lbl_8053EFC4;
extern const f32 lbl_8053EFCC;
extern const f32 lbl_8053EFD0;
extern "C" s32 ClassifyBamAngleToQuadrant(u16 angle);
extern "C" u8 fn_801F2FAC(void* this_);
extern const f32 lbl_8053EFD4;
extern const f32 lbl_8053EFD8;
extern const f32 lbl_8053EFEC;
extern const f32 lbl_8053EFDC;
extern const f32 lbl_8053EFE0;
extern const f32 lbl_8053EFF8;
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JAudio/JAUSoundObject.h"
extern "C" s32 Actor_FindOverlappingPlayer(void* this_, f32* pos, s32* out, s32 a, s32 idx);
extern "C" void fn_8023B6CC(s32 idx);
extern "C" void Player_HitGroupFromPosition(s32 idx, void* pos);
extern "C" u8 Cooldown_TryStartForPlayer(void* list, s32 idx);
extern "C" void SpawnHitEffect117And118(u32 room, f32* pos, s32 a, s32 b);
extern "C" u16 getMapCellType(void* pos, s32 room);
extern "C" u16 Map_GetTerrainAtPosition(f32* pos, s32 room);

extern "C" JAUSoundObject* fn_801F1184(void* this_);
extern "C" void Actor_PlaySound(void* this_, void* arg, u32 c);
extern "C" u8* GetAreaManager(void);
extern "C" void fn_801CCD34(f32* in, f32* out);
extern const f32 lbl_8053EFC8;
extern "C" void __ct__5ActorFv(void* this_);
extern "C" void* fn_801D267C(void* this_);
extern "C" s32 RandomInt(s32 n);
extern void* lbl_804A4808[];
extern const f32 lbl_8053EFC4;
extern const f32 lbl_8053EFD0;
extern const f32 lbl_8053EFDC;
extern const f32 lbl_8053F010;
extern const f32 lbl_8053F014;
extern const f32 lbl_8053EFF0;
extern const f32 lbl_8053EFE0;
extern const f32 lbl_8053EFE4;
extern const f32 lbl_8053EFE8;
extern int __float_epsilon[];
extern "C" s32 fn_801CF720(u8* this_, s32 dir);
extern "C" u8 fn_801CCB1C(const f32* pos, s32 layer);
extern "C" u8 fn_801CFCF0(u8* this_, s32 idx);
extern "C" s32 fn_801CF798(u8* this_, s32 idx, s32 dir);
extern "C" s32 RandomDirectionExcept(s32 exclude);

extern "C" {
}

extern "C" void fn_801CDC8C(void* this_, u32 id) {
    JAUSoundObject* obj = fn_801F1184(this_);
    if (obj != 0) {
        obj->stopSound(id, 0);
    }
}

struct Vec3f { f32 x, y, z; };

extern "C" void fn_801CDCD0(u8* this_, u32 id, const JGeometry::TVec3<f32>& pos, void* arg) {
    JGeometry::TVec3<f32> save(*(JGeometry::TVec3<f32>*)(this_ + 0xc));
    u32 old = *(u32*)(this_ + 0x4);
    *(u32*)(this_ + 0x4) = id;
    *(f32*)(this_ + 0xc) = pos.x;
    *(f32*)(this_ + 0x10) = pos.y;
    *(f32*)(this_ + 0x14) = pos.z;
    Actor_PlaySound(this_, arg, 0);
    *(u32*)(this_ + 0x4) = old;
    *(f32*)(this_ + 0xc) = save.x;
    *(f32*)(this_ + 0x10) = save.y;
    *(f32*)(this_ + 0x14) = save.z;
}

extern "C" s32 fn_801F3D94(void* this_, u8 flag);
extern "C" s32 IsGbaRoom(s32 room);
#pragma opt_propagation off
// ItemBase per-frame update: runs the first-update hook once, saves last frame's velocity, checks for hits
// and the v21/v22 events, handles health running out, then runs the move/draw hooks (v36, v37, v38 on TV only).
extern "C" void fn_801CDD58(ItemBase* this_) {
    s32 prevHitTimer;

    if ((this_->m230 & ITEMBASE_FLAG_STARTED) == 0) {
        *(volatile u32*)&this_->m230 |= ITEMBASE_FLAG_STARTED;
        this_->v19();
    }
    this_->m230 &= ~ITEMBASE_FLAG_FRAME_MASK;
    this_->m240 = 0;
    {
        s32 push = 1;
        if (this_->m230 & ITEMBASE_FLAG_NO_PUSH) {
            push = 0;
        }
        // previous velocity
        this_->m234 = *(f32*)((u8*)this_ + 0x3c);
        this_->m238 = *(f32*)((u8*)this_ + 0x40);
        this_->m23C = *(f32*)((u8*)this_ + 0x44);
        if (this_->m230 & ITEMBASE_FLAG_FIXED_HEALTH) {
            *(u32*)((u8*)this_ + 0x108) = this_->m244;
        }
        this_->v20();
        prevHitTimer = *(s32*)((u8*)this_ + 0xd8);
        if (fn_801F3D94(this_, push) != 0) {
            this_->m230 |= ITEMBASE_FLAG_HIT;
        } else if (this_->v21()) {
            this_->m230 |= ITEMBASE_FLAG_EVENT_A;
            this_->v25();
        } else if (this_->v22()) {
            this_->m230 |= ITEMBASE_FLAG_EVENT_B;
            this_->v26();
        }
        // while knocked back without being pushed, cap the vertical velocity
        if (!(u8)push && *(s32*)((u8*)this_ + 0xd8) > 0 && *(s32*)((u8*)this_ + 0xf8) == 2) {
            f32 velZ = *(f32*)((u8*)this_ + 0x44);
            if (velZ > lbl_8053EFC4) {
                *(f32*)((u8*)this_ + 0x44) = lbl_8053EFC4;
            }
        }
    }
    if (this_->m230 & ITEMBASE_FLAG_FIXED_HEALTH) {
        *(u32*)((u8*)this_ + 0x108) = this_->m244;
    }
    // hit timer just ran out
    if (prevHitTimer == 1 && *(s32*)((u8*)this_ + 0xd8) == 0) {
        this_->v27();
    }
    if ((this_->m230 & ITEMBASE_FLAG_DEPLETED) == 0 && *(s32*)((u8*)this_ + 0x108) <= 0) {
        *(volatile u32*)&this_->m230 |= ITEMBASE_FLAG_DEPLETED;
        this_->v28();
    }
    this_->v36();
    {
        s32 result = this_->v23();
        u8 eventThisFrame = (this_->m230 & 7) != 0;
        if (!eventThisFrame && (this_->m230 & ITEMBASE_FLAG_NO_V24) == 0) {
            this_->m240 = this_->v24();
        }
        this_->v37(result);
    }
    if (!(u8)IsGbaRoom(*(s32*)((u8*)this_ + 4))) {
        this_->v38();
    }
}
#pragma opt_propagation reset
extern "C" void fn_801CE00C(void) {}

extern "C" f32 __fsels(f32 a, f32 b, f32 c);
#pragma gen_fsel on
extern "C" void fn_801CE010(u8* this_, f32* out) {
    s32 idx = *(s32*)(this_ + 0x4);
    u8* mgr = GetAreaManager();
    f32* r;
    if (idx < 8) {
        r = (f32*)(mgr + 0xcc);
    } else {
        r = (f32*)(mgr + 0xdc);
    }
    f32 y0 = *(f32*)(this_ + 0x10) - *(f32*)(this_ + 0x14);
    out[0] = *(f32*)(this_ + 0xc);
    out[1] = y0;
    out[2] = lbl_8053EFC4;
    f32 lim = lbl_8053EFC8 + r[1];
    f32 y = out[1];
    out[1] = lim >= y ? lim : y;
}
#pragma gen_fsel off
#pragma push
#pragma opt_propagation off
#pragma opt_lifetimes off
extern "C" void fn_801CE0A4(ItemBase* this_) {
    if ((this_->m230 & 7) == 0) {
        this_->m24C++;
        if (this_->m24C < 0) {
            this_->m24C = 0;
        }
        void** slot = *(void***)this_;
        slot = (void**)slot[0x90 / 4];
        ((void (*)(ItemBase*))slot)(this_);
        this_->v35();
    }
}
#pragma pop
extern "C" void fn_801CE120(ItemBase* this_) {
    if ((*(u32*)((u8*)this_ + 0x230) & 7) == 0) {
        if (this_->m254 != this_->m258) {
            f32 step = this_->m25C;
            if (this_->m254 > this_->m258) {
                step = this_->m260;
            }
            ApproachByStep(&this_->m254, this_->m258, step);
        }
        this_->v32();
        *(JGeometry::TVec3<f32>*)((u8*)this_ + 0xc) += *(JGeometry::TVec3<f32>*)((u8*)this_ + 0x3c);
        this_->v33();
        if (*(f32*)((u8*)this_ + 0x14) <= lbl_8053EFC4) {
            u32 idx = *(u32*)((u8*)this_ + 0x4);
            u8* mgr = GetAreaManager();
            if (mgr[0x131df + idx]) {
                this_->v30();
            } else if (*(u32*)((u8*)this_ + 0x230) & 0x40) {
                *(f32*)((u8*)this_ + 0x14) = lbl_8053EFCC * -*(f32*)((u8*)this_ + 0x14);
                *(f32*)((u8*)this_ + 0x44) = lbl_8053EFCC * -*(f32*)((u8*)this_ + 0x44);
                this_->m254 *= lbl_8053EFCC;
                this_->m258 *= lbl_8053EFCC;
                *(f32*)((u8*)this_ + 0x3c) *= lbl_8053EFCC;
                *(f32*)((u8*)this_ + 0x40) *= lbl_8053EFCC;
                if (__fabs(*(f32*)((u8*)this_ + 0x44)) < lbl_8053EFD0) {
                    *(f32*)((u8*)this_ + 0x14) = lbl_8053EFC4;
                    *(f32*)((u8*)this_ + 0x44) = lbl_8053EFC4;
                } else {
                    this_->v29();
                }
            } else {
                *(f32*)((u8*)this_ + 0x14) = lbl_8053EFC4;
                *(f32*)((u8*)this_ + 0x44) = lbl_8053EFC4;
            }
        }
    }
}

extern "C" s32 ApproachByStep(f32* value, f32 target, f32 step);
extern const f32 lbl_8053EFCC;

#pragma push
#pragma opt_propagation off
#pragma opt_lifetimes off
extern "C" void fn_801CE2BC(ItemBase* this_) {
    this_->m24C++;
    if (this_->m24C < 0) {
        this_->m24C = 0;
    }
    void** slot = *(void***)this_;
    slot = (void**)slot[0x90 / 4];
    ((void (*)(ItemBase*))slot)(this_);
    this_->v35();
}
#pragma pop
extern "C" s32 ApproachByStep(f32* value, f32 target, f32 step);
extern const f32 lbl_8053EFCC;
extern "C" void ItemBase_UpdatePhysics(ItemBase* this_) {
    u8* self = (u8*)this_;
    if (*(f32*)(self + 0x254) != *(f32*)(self + 0x258)) {
        f32 step = *(f32*)(self + 0x25c);
        if (*(f32*)(self + 0x254) > *(f32*)(self + 0x258)) {
            step = *(f32*)(self + 0x260);
        }
        ApproachByStep((f32*)(self + 0x254), *(f32*)(self + 0x258), step);
    }
    this_->v32();
    *(JGeometry::TVec3<f32>*)(self + 0xc) += *(JGeometry::TVec3<f32>*)(self + 0x3c);
    this_->v33();
    if (*(f32*)(self + 0x14) <= lbl_8053EFC4) {
        u32 idx = *(u32*)(self + 0x4);
        u8* mgr = GetAreaManager();
        if (mgr[0x131df + idx]) {
            this_->v30();
        } else if (*(u32*)(self + 0x230) & 0x40) {
            *(f32*)(self + 0x14) = lbl_8053EFCC * -*(f32*)(self + 0x14);
            *(f32*)(self + 0x44) = lbl_8053EFCC * -*(f32*)(self + 0x44);
            *(f32*)(self + 0x254) *= lbl_8053EFCC;
            *(f32*)(self + 0x258) *= lbl_8053EFCC;
            *(f32*)(self + 0x3c) *= lbl_8053EFCC;
            *(f32*)(self + 0x40) *= lbl_8053EFCC;
            if (__fabs(*(f32*)(self + 0x44)) < lbl_8053EFD0) {
                *(f32*)(self + 0x14) = lbl_8053EFC4;
                *(f32*)(self + 0x44) = lbl_8053EFC4;
            } else {
                this_->v29();
            }
        } else {
            *(f32*)(self + 0x14) = lbl_8053EFC4;
            *(f32*)(self + 0x44) = lbl_8053EFC4;
        }
    }
}

extern "C" void fn_801CE4BC(u8* this_) {
    fn_801D1C18(this_ + 0x270);
}

extern "C" void fn_801CE4E0(void) {}

extern "C" void fn_801CE4E4(void) {}

extern "C" void ItemBase_SetVelocityFromDirection(ItemBase* this_) {
    u8* p = (u8*)this_;
    switch (*(s32*)(p + 0x98)) {
    case 0:
        *(f32*)(p + 0x3c) = *(f32*)(p + 0x254);
        *(f32*)(p + 0x40) = lbl_8053EFC4;
        break;
    case 1:
        *(f32*)(p + 0x3c) = -*(f32*)(p + 0x254);
        *(f32*)(p + 0x40) = lbl_8053EFC4;
        break;
    case 2:
        *(f32*)(p + 0x3c) = lbl_8053EFC4;
        *(f32*)(p + 0x40) = *(f32*)(p + 0x254);
        break;
    case 3:
        *(f32*)(p + 0x3c) = lbl_8053EFC4;
        *(f32*)(p + 0x40) = -*(f32*)(p + 0x254);
        break;
    }
    this_->v31();
}

extern "C" void fn_801CE594(u8* this_) {
    if (*(s32*)(this_ + 0xd8) > 0 && *(s32*)(this_ + 0xf8) == 2) {
        return;
    }
    *(f32*)(this_ + 0x44) += -0.2f;
    if (*(f32*)(this_ + 0x44) < -4.0f) {
        *(f32*)(this_ + 0x44) = -4.0f;
    }
}

extern "C" void Actor_HitOverlappingPlayers(u8* this_, u32 a, s32 b, s32 c);
extern "C" s32 Actor_ResolveTerrainCollision(u8* this_, s32 a);
extern "C" s32 fn_801F2DB4(u8* this_, u32 a, u32 b, s32 c);
extern "C" void fn_801CE5D4(u8* this_) {
    if (*(u32*)(this_ + 0x230) & 7) {
        *(f32*)(this_ + 0x14) = *(f32*)(this_ + 0x20);
        *(f32*)(this_ + 0x44) = *(f32*)(this_ + 0x23c);
        ((ItemBase*)this_)->v31();
        *(f32*)(this_ + 0x14) += *(f32*)(this_ + 0x44);
        if (*(f32*)(this_ + 0x14) <= lbl_8053EFC4) {
            u32 base = *(u32*)(this_ + 0x4);
            u8* p = GetAreaManager();
            if (p[base + 0x131df]) {
                ((ItemBase*)this_)->v30();
            } else {
                *(f32*)(this_ + 0x14) = lbl_8053EFC4;
                *(f32*)(this_ + 0x44) = lbl_8053EFC4;
            }
        }
    }
}

extern "C" void fn_801CE694(u8* this_) {
    if (!(*(u32*)(this_ + 0x230) & 0x20) && getMapCellType(this_ + 0xc, *(s32*)(this_ + 0x4)) == 2) {
        f32 neg = -*(f32*)(this_ + 0x14);
        *(f32*)(this_ + 0x10) = *(f32*)(this_ + 0x10) + neg;
        *(f32*)(this_ + 0x14) = lbl_8053EFC4;
        if (*(f32*)(this_ + 0x88) - *(f32*)(this_ + 0x80) > lbl_8053EFC4 &&
            *(f32*)(this_ + 0x8c) - *(f32*)(this_ + 0x84) > lbl_8053EFC4) {
            bool hit = false;
            f32 out[2];
            f32 vec[2];
            f32 y = *(f32*)(this_ + 0x10) - *(f32*)(this_ + 0x14);
            vec[0] = *(f32*)(this_ + 0xc);
            vec[1] = *(f32*)(this_ + 0x8c) + y;
            u16 kind = Map_GetTerrainAtPosition(vec, *(s32*)(this_ + 0x4));
            switch (kind) {
            case 0:
                if (*(f32*)(this_ + 0x14) <= lbl_8053EFC4) {
                    hit = true;
                }
                break;
            case 2:
                break;
            default:
                hit = true;
                break;
            }
            if (hit) {
                fn_801CCD34(vec, out);
                *(f32*)(this_ + 0x10) = (out[1] - lbl_8053EFDC) - *(f32*)(this_ + 0x8c);
                *(f32*)(this_ + 0x14) = lbl_8053EFC4;
                *(f32*)(this_ + 0x44) = lbl_8053EFC4;
                *(u32*)(this_ + 0x230) |= 8;
            }
        }
    } else {
        *(f32*)(this_ + 0x14) = lbl_8053EFC4;
        *(f32*)(this_ + 0x44) = lbl_8053EFC4;
        *(u32*)(this_ + 0x230) |= 8;
    }
}

extern "C" u16 Map_GetTerrainAtPosition(f32* pos, s32 room);
extern "C" void fn_801CE800(u8* this_) {
    f32 pos[2];
    f32 out[2];
    if (!(*(f32*)(this_ + 0x88) - *(f32*)(this_ + 0x80) > 0.0f)) {
        return;
    }
    if (!(*(f32*)(this_ + 0x8c) - *(f32*)(this_ + 0x84) > 0.0f)) {
        return;
    }
    f32 y = *(f32*)(this_ + 0x10) - *(f32*)(this_ + 0x14);
    pos[0] = *(f32*)(this_ + 0xc);
    bool bVar1 = false;
    pos[1] = *(f32*)(this_ + 0x8c) + y;
    switch (Map_GetTerrainAtPosition(pos, *(s32*)(this_ + 0x4))) {
    case 0:
        if (*(f32*)(this_ + 0x14) <= lbl_8053EFC4) {
            bVar1 = true;
        }
        break;
    case 2:
        break;
    case 1:
    default:
        bVar1 = true;
        break;
    }
    if (bVar1) {
        fn_801CCD34(pos, out);
        *(f32*)(this_ + 0x10) = (out[1] - lbl_8053EFDC) - *(f32*)(this_ + 0x8c);
        *(f32*)(this_ + 0x14) = lbl_8053EFC4;
        *(f32*)(this_ + 0x44) = lbl_8053EFC4;
        *(u32*)(this_ + 0x230) |= 8;
    }
}

extern "C" void fn_801CE914(void) {}

extern "C" void fn_801CE918(void) {}

extern "C" void fn_801CE91C(void) {}

extern "C" void fn_801CE920(void) {}

extern "C" void fn_801CE924(void) {}

extern "C" s32 fn_801CE928(u8* this_) {
    s32 result = 0;
    if (*(f32*)(this_ + 0x68) - *(f32*)(this_ + 0x60) > lbl_8053EFC4 && *(f32*)(this_ + 0x6c) - *(f32*)(this_ + 0x64) > lbl_8053EFC4) {
        result = ((s32 (*)(u8*, u32, s32, s32))Actor_HitOverlappingPlayers)(this_, *(u32*)(this_ + 0x114), -1, 1);
    }
    return result;
}

extern "C" s32 fn_801CE98C(u8* this_) {
    s32 result = 0;
    if (!(*(u32*)(this_ + 0x230) & 0x1000) && *(f32*)(this_ + 0x88) - *(f32*)(this_ + 0x80) > lbl_8053EFC4 && *(f32*)(this_ + 0x8c) - *(f32*)(this_ + 0x84) > lbl_8053EFC4) {
        result = ((s32 (*)(u8*, u8*, s32))Actor_ResolveTerrainCollision)(this_, this_ + 0x264, 0);
    }
    return result;
}

extern "C" s32 fn_801CE9F8(u8* this_) {
    s32 result = 0;
    if (*(f32*)(this_ + 0x68) - *(f32*)(this_ + 0x60) > lbl_8053EFC4 && *(f32*)(this_ + 0x6c) - *(f32*)(this_ + 0x64) > lbl_8053EFC4) {
        u32 tag = 0x4E554C4C;
        result = fn_801F2DB4(this_, tag, tag, 0);
    }
    return result;
}

extern "C" s32 fn_801F82CC(void* a, u8* b, u8 c, f32 d);
extern "C" void* ActorPool_GetByHandle(void* a, s32 b);
extern "C" void* GetActorPool(void);
extern "C" u8 fn_801CC8E4(void);
extern "C" u8 Actor_ApplyHit(u8* a, u32 b, f32* c, u32 d, u32 e, u32 f);
extern "C" u8 fn_801CEA60(u8* this_) {
    u8 result = 0;
    if (*(f32*)(this_ + 0x68) - *(f32*)(this_ + 0x60) > lbl_8053EFC4 &&
        *(f32*)(this_ + 0x6c) - *(f32*)(this_ + 0x64) > lbl_8053EFC4) {
        s32 idx = fn_801F82CC(GetActorPool(), this_, this_[0x195], lbl_8053EFE0);
        if (idx >= 0 && idx != *(s32*)(this_ + 0x198)) {
            u8* obj = (u8*)ActorPool_GetByHandle(GetActorPool(), idx);
            if (obj != 0) {
                if (fn_801CC8E4()) {
                    result = 0;
                } else {
                    JGeometry::TVec3f vec = *(JGeometry::TVec3f*)(this_ + 0xc);
                    vec -= *(JGeometry::TVec3f*)(obj + 0x3c);
                    result = Actor_ApplyHit(this_, *(u32*)(obj + 0x118), (f32*)&vec, 0, *(u32*)(obj + 0x168), *(u32*)(obj + 0x110));
                }
            }
            if (result != 0) {
                obj[0x164] = 1;
            }
        }
    }
    return result;
}

extern "C" u8 fn_801CEB78(u8* this_) {
    u8 result = 0;
    if (*(f32*)(this_ + 0x68) - *(f32*)(this_ + 0x60) > lbl_8053EFC4 && *(f32*)(this_ + 0x6c) - *(f32*)(this_ + 0x64) > lbl_8053EFC4) {
        result = fn_801F2FAC(this_);
    }
    return result;
}

extern "C" u8 fn_801CEBD0(u8* this_) {
    u8 result = 0;
    if (*(f32*)(this_ + 0x68) - *(f32*)(this_ + 0x60) > lbl_8053EFC4 && *(f32*)(this_ + 0x6c) - *(f32*)(this_ + 0x64) > lbl_8053EFC4) {
        for (s32 i = 0; i < 4; i++) {
            f32 pos[2];
            s32 out;
            if (i == Actor_FindOverlappingPlayer(this_, pos, &out, 0, i)) {
                fn_8023B6CC(i);
                Player_HitGroupFromPosition(i, this_ + 0xc);
                if (out == 1 && Cooldown_TryStartForPlayer(this_ + 0x1dc, i)) {
                    f32 vec[3];
                    vec[0] = pos[0];
                    vec[1] = pos[1];
                    vec[2] = lbl_8053EFC4;
                    SpawnHitEffect117And118(*(u32*)(this_ + 0x4), vec, 0, 0);
                    result = 1;
                }
            }
        }
        if (result) {
            Actor_PlaySound(this_, (void*)0x400d1, 0);
        }
    }
    return result;
}

extern "C" int fn_801CECEC(void) { return 0; }

extern "C" void* ActorPool_GetByHandle(void* mgr, s32 idx);
extern "C" s32 Actor_CreateByID(void* mgr, u32 name, u32 id, f32* pos, u32 arg5, s32 arg6, s32 arg7);
extern "C" void fn_801D2CF0(void* obj, f32* dir);
extern int __float_max[];
#pragma fp_contract on
static inline f32 DirectionInvSqrt(f32 lengthSquared) {
    if (lengthSquared <= lbl_8053EFC4) {
        return lengthSquared;
    }
    f32 estimate = __frsqrte(lengthSquared);
    f32 square = estimate * estimate;
    return (lbl_8053EFE4 * estimate) * __fnmsubs(lengthSquared, square, lbl_8053EFE8);
}
#pragma opt_lifetimes off
#pragma fp_contract off
extern "C" s32 ItemBase_ShootAtNearestPlayer(u8* shooter, u32 projectileId, f32 speed, f32 range) {
    // Spawn a projectile aimed at the closest eligible player within range.
    f32 nearestDistanceSq = *(f32*)__float_max;
    f32 rangeSq = range * range;
    s32 roomOrHandle;
    s32 spawned;
    s32 nearestPlayer = -1;
    u32 roomMatches;
    u8 canTargetPlayer;
    u8* playerPositionSlot;
    s32 playerIndex;
    JGeometry::TVec2<f32> launchVelocity;
    playerPositionSlot = shooter;
    for (playerIndex = 0; playerIndex < 4; playerIndex++, playerPositionSlot += 0xc) {
        canTargetPlayer = 0;
        if (Player_IsAvailable(playerIndex)) {
            roomMatches = 0;
            switch (*(u32*)(shooter + 0x1a0)) {
            case 'KEPO':
            case 'FLOR':
            case 'FBGE':
            case 'FALL':
            case 'HRMN':
            case 'TINK':
            case 'SLK2':
            case 'NAVI':
            case 'TZOK':
                roomOrHandle = *(s32*)(shooter + 0x4);
                s32 playerRoom = GetPlayerRoom(playerIndex);
                if (playerRoom == roomOrHandle) {
                    roomMatches = 1;
                }
                break;
            default:
                roomMatches = Actor_IsPlayerInRoom(shooter, playerIndex);
                break;
            }
            if ((u8)roomMatches) {
                switch (*(u32*)(shooter + 0x1a0)) {
                case 'NAVI':
                case 'HRMN':
                case 'FLOR':
                case 'FALL':
                case 'KEPO':
                case 'TNDR':
                case 'TINK':
                case 'TZOK':
                    if (GetPlayerFormation(playerIndex) == 4) {
                        canTargetPlayer = 1;
                    } else if (!IsPlayerLinked(playerIndex)) {
                        canTargetPlayer = 1;
                    }
                    break;
                default:
                    canTargetPlayer = 1;
                    break;
                }
            }
        }
        if (canTargetPlayer) {
            JGeometry::TVec2<f32> delta(*(f32*)(playerPositionSlot + 0x1ac) - *(f32*)(shooter + 0xc), *(f32*)(playerPositionSlot + 0x1b0) - *(f32*)(shooter + 0x10));
            f32 distanceSq = delta.squared();
            if (distanceSq < nearestDistanceSq && (lbl_8053EFC4 == range || distanceSq <= rangeSq)) {
                nearestDistanceSq = distanceSq;
                nearestPlayer = playerIndex;
            }
        }
    }
    if (nearestPlayer < 0) {
        return 0;
    }
    spawned = 0;
    roomOrHandle = Actor_CreateByID(GetActorPool(), projectileId, *(u32*)(shooter + 0x4), (f32*)(shooter + 0xc), 0, -1, -1);
    if (roomOrHandle >= 0) {
        void* projectile = ActorPool_GetByHandle(GetActorPool(), roomOrHandle);
        if (projectile != 0) {
            f32* targetPosition = (f32*)(shooter + 0x1ac + nearestPlayer * 0xc);
            f32 dx = targetPosition[0] - *(f32*)(shooter + 0xc);
            f32 dy = targetPosition[1] - *(f32*)(shooter + 0x10);
            launchVelocity.x = dx;
            launchVelocity.y = dy;
            if (launchVelocity.squared() <= JGeometry::TUtilf::epsilon()) {
                launchVelocity.x = lbl_8053EFC4;
                launchVelocity.y = speed;
            } else {
                if (!(launchVelocity.squared() <= JGeometry::TUtilf::epsilon())) {
                    f32 inverseLength = DirectionInvSqrt(launchVelocity.squared());
                    launchVelocity.scale(inverseLength);
                }
                launchVelocity.scale(speed);
            }
            fn_801D2CF0(projectile, (f32*)&launchVelocity);
            spawned = 1;
        }
    }
    return spawned;
}
#pragma fp_contract reset
#pragma opt_lifetimes reset

#pragma fp_contract off
extern "C" s32 fn_801CF0F4(const u8* this_) {
    const f32 x = *(const f32*)(this_ + 0x3c);
    f32 a = JMath::atanTable_.atan2_(x, *(const f32*)(this_ + 0x40));
    return ClassifyBamAngleToQuadrant((s32)(a * lbl_8053EFEC));
}

extern "C" bool fn_801CF144(const u8* this_) {
    f32 pos[3];
    f32 y, x, z;
    bool result = false;
    y = *(const f32*)(this_ + 0x10) - *(const f32*)(this_ + 0x14) - lbl_8053EFF0;
    x = *(const f32*)(this_ + 0xc);
    z = lbl_8053EFC4;
    s32 room = *(const s32*)(this_ + 0x4);
    pos[0] = x;
    pos[1] = y;
    pos[2] = z;
    if (fn_801CCB1C(pos, room)) result = true;
    return result;
}

extern "C" s32 fn_801CF6B8(u8* this_);
extern "C" s32 GetOppositeDir(s32 side);
extern void* gGameContext;
static inline s32 choosePointDirection(const u8* self, const f32* pt, const u8 swap) {
    f32 dx = __fabsf(pt[0] - *(const f32*)(self + 0xc));
    f32 dy = __fabsf(pt[1] - *(const f32*)(self + 0x10));
    if ((dx > dy && swap == 0) || (dx <= dy && swap == 1)) {
        return *(const f32*)(self + 0xc) < pt[0] ? 0 : 1;
    }
    return *(const f32*)(self + 0x10) < pt[1] ? 2 : 3;
}
// Choose a movement direction toward the nearest eligible player, with a random fallback.
extern "C" s32 fn_801CF1B0(u8* actor, u8 avoidCurrentDirection, f32 maxDistance, f32 alternateAxisChance) {
    s32 playerIdx;
    s32 nearestPlayer = -1;
    s32 roomMatches;
    u8 canTarget;
    u8* positionCursor = actor;
    f32 nearestDistanceSquared = *(f32*)__float_max;
    f32 maxDistanceSquared = maxDistance * maxDistance;
    s32 direction = avoidCurrentDirection;

    for (playerIdx = 0; playerIdx < 4; playerIdx++, positionCursor += 12) {
        canTarget = 0;
        if (Player_IsAvailable(playerIdx)) {
            roomMatches = 0;
            switch (*(u32*)(actor + 0x1a0)) {
            case 'KEPO':
            case 'FLOR':
            case 'FBGE':
            case 'FALL':
            case 'HRMN':
            case 'TINK':
            case 'SLK2':
            case 'NAVI':
            case 'TZOK': {
                s32 room = *(s32*)(actor + 4);
                s32 playerRoom = GetPlayerRoom(playerIdx);
                if (playerRoom == room) {
                    roomMatches = 1;
                }
                break;
            }
            default:
                roomMatches = Actor_IsPlayerInRoom(actor, playerIdx);
            }
            if ((u8)roomMatches) {
                switch (*(u32*)(actor + 0x1a0)) {
                case 'NAVI':
                case 'HRMN':
                case 'FLOR':
                case 'FALL':
                case 'KEPO':
                case 'TNDR':
                case 'TINK':
                case 'TZOK':
                    if (GetPlayerFormation(playerIdx) == 4) {
                        canTarget = 1;
                    } else if (!IsPlayerLinked(playerIdx)) {
                        canTarget = 1;
                    }
                    break;
                default:
                    canTarget = 1;
                }
            }
        }

        if (canTarget) {
            JGeometry::TVec2<f32> delta(*(f32*)(positionCursor + 0x1ac) - *(f32*)(actor + 0xc), *(f32*)(positionCursor + 0x1b0) - *(f32*)(actor + 0x10));
            f32 distanceSquared = delta.squared();
            if (distanceSquared < nearestDistanceSquared && (lbl_8053EFC4 == maxDistance || distanceSquared <= maxDistanceSquared)) {
                nearestDistanceSquared = distanceSquared;
                nearestPlayer = playerIdx;
            }
        }
    }

    if (nearestPlayer < 0) {
        direction = fn_801CF6B8(actor);
    } else {
        u8 preferMinorAxis = 0;
        if (((JMARandFast*)((u8*)gGameContext + GAME_RNG_SEED))->get_ufloat_1() < alternateAxisChance) preferMinorAxis = 1;
        f32* targetPos = (f32*)(actor + 0x1ac + nearestPlayer * 12);
        s32 candidateDirection;
        f32 dx = targetPos[0] - *(f32*)(actor + 0xc);
        f32 dy = targetPos[1] - *(f32*)(actor + 0x10);

        f32 absY = __fabsf(dy);
        f32 absX = __fabsf(dx);
        if ((absX > absY && preferMinorAxis == 0) || (absX <= absY && preferMinorAxis == 1)) {
            candidateDirection = *(f32*)(actor + 0xc) < targetPos[0] ? 0 : 1;
        } else {
            candidateDirection = *(f32*)(actor + 0x10) < targetPos[1] ? 2 : 3;
        }

        direction = candidateDirection;
        if (avoidCurrentDirection) {
            if (candidateDirection == *(s32*)(actor + 0x98)) {
                s32 targetDirection;
                direction = fn_801CF720(actor, *(s32*)(actor + 0x98));
                targetDirection = choosePointDirection(actor, targetPos, 0);
                if (direction == GetOppositeDir(targetDirection)) {
                    direction = fn_801CF798(actor, direction, *(s32*)(actor + 0x98));
                }
            }
        } else if (fn_801CFCF0(actor, candidateDirection)) {
            dx = targetPos[0] - *(f32*)(actor + 0xc);
            dy = targetPos[1] - *(f32*)(actor + 0x10);
            f32 absY = __fabsf(dy);
            f32 absX = __fabsf(dx);
            if ((absX > absY && preferMinorAxis != 0) || (absX <= absY && !preferMinorAxis == 1)) {
                candidateDirection = *(f32*)(actor + 0xc) < targetPos[0] ? 0 : 1;
            } else {
                candidateDirection = *(f32*)(actor + 0x10) < targetPos[1] ? 2 : 3;
            }
            direction = candidateDirection;
        }
    }
    return direction;
}

extern "C" s32 fn_801CF6B8(u8* this_) {
    s32 idx = RandomInt(4);
    if (fn_801CFCF0(this_, idx)) {
        idx = fn_801CF720(this_, idx);
    }
    return idx;
}

extern "C" u8 fn_801CCB1C(const f32* pos, s32 layer);
extern "C" u8 fn_801CFCF0(u8* this_, s32 idx);
extern "C" s32 fn_801CF798(u8* this_, s32 idx, s32 dir);
extern "C" s32 RandomDirectionExcept(s32 exclude);
extern "C" s32 fn_801CF720(u8* this_, s32 dir) {
    s32 idx = RandomDirectionExcept(dir);
    if (fn_801CFCF0(this_, idx)) {
        idx = fn_801CF798(this_, dir, idx);
    }
    return idx;
}

extern "C" s32 fn_801CF798(u8* this_, s32 idx, s32 dir) {
    s32 arr[2];
    s32* p = arr;
    for (s32 v = 0; v < 4; v++) {
        if (v != idx && v != dir) {
            *p++ = v;
        }
    }
    s32 i = RandomInt(2);
    if (fn_801CFCF0(this_, arr[i]) == 0) {
        return arr[i];
    }
    return arr[1 - i];
}

extern const f32 lbl_8053EFF4;
extern "C" u8 ItemBase_TestRoomSegment(ItemBase* this_, f32* a, f32* b, s32 idx);
static inline bool Vec2IsZero(const JGeometry::TVec2f& v) {
    return v.squared() <= JGeometry::TUtilf::epsilon();
}
#pragma fp_contract on
#pragma opt_lifetimes on
extern "C" u8 ItemBase_IsPathBlocked(ItemBase* this_, const f32* a, const f32* b, s32 idx) {
    u8 blocked = ItemBase_TestRoomSegment(this_, (f32*)a, (f32*)b, idx);
    if (!blocked) {
        JGeometry::TVec2f d(b[0] - a[0], b[1] - a[1]);
        bool zero = Vec2IsZero(d);
        if (!zero) {
            d.normalize();
            f32 cs = JMath::sincosTable_.mTable[1536].second;
            f32 sn = JMath::sincosTable_.mTable[1536].first;
            JGeometry::TVec2f v;
            v.x = d.x * cs - d.y * sn;
            v.y = d.x * sn + d.y * cs;
            v.scale(7.0f);
            JGeometry::TVec2f pa;
            JGeometry::TVec2f pb;
            pa.set(*(const JGeometry::TVec2f*)a);
            pb.set(*(const JGeometry::TVec2f*)b);
            pa.add(v);
            pb.add(v);
            blocked = ItemBase_TestRoomSegment(this_, &pa.x, &pb.x, idx);
            if (!blocked) {
                JGeometry::TVec2f n;
                n.x = -v.x;
                n.y = -v.y;
                pa.set(*(const JGeometry::TVec2f*)a);
                pb.set(*(const JGeometry::TVec2f*)b);
                pa.add(n);
                pb.add(n);
                blocked = ItemBase_TestRoomSegment(this_, &pa.x, &pb.x, idx);
            }
        }
    }
    return blocked;
}
#pragma fp_contract on
#pragma opt_lifetimes on
#pragma opt_propagation on
extern "C" u8 ItemBase_TestRoomSegment(ItemBase* item, f32* start, f32* end, s32 roomIndex) {
    // Treat out-of-bounds endpoints as blocked, then test every eight units and the endpoint.

    JGeometry::TVec3<f32> sample;
    u8* areaManager = GetAreaManager();
    int room = roomIndex;
    f32* bounds;
    if (roomIndex < 8)
        bounds = (f32*)(areaManager + 0xcc);
    else
        bounds = (f32*)(areaManager + 0xdc);
    if (start[0] < bounds[0] || start[1] < bounds[1] || start[0] >= bounds[2] || start[1] >= bounds[3] ||
        end[0] < bounds[0] || end[1] < bounds[1] || end[0] >= bounds[2] || end[1] >= bounds[3])
        return 1;
    JGeometry::TVec2<f32> step(end[0] - start[0], end[1] - start[1]);
    f32 length = JMAFastSqrt(step.squared());
    if (length <= 0.0f) {
        JGeometry::TVec3<f32> endpoint(start[0], start[1], 0.0f);
        return item->v17(room, &endpoint.x);
    }
    u8 blocked = 0;
    step.normalize();
    step.scale(8.0f);
    sample.set(start[0], start[1], 0.0f);
    s32 sampleCount = (s32)(0.125f * length) + 1;
    for (s32 i = 0; i < sampleCount; i++) {
        if (item->v17(room, &sample.x)) {
            blocked = 1;
            break;
        }
        sample.x += step.x;
        sample.y += step.y;
    }
    if (!blocked) {
        JGeometry::TVec3<f32> endpoint(end[0], end[1], 0.0f);
        blocked = item->v17(room, &endpoint.x);
    }
    return blocked;
}
#pragma opt_propagation reset
#pragma opt_lifetimes reset
#pragma fp_contract reset
extern "C" u8 ItemBase_IsMoveBlocked(u8* this_, s32 idx, f32 v);
extern const f32 lbl_8053EFFC;
extern "C" u8 fn_801CFCF0(u8* this_, s32 idx) {
    f32 v = lbl_8053EFFC;
    switch (idx) {
    case 0:
        v += *(f32*)(this_ + 0x88);
        break;
    case 1:
        v -= *(f32*)(this_ + 0x80);
        break;
    case 2:
        v += *(f32*)(this_ + 0x8c);
        break;
    case 3:
        v -= *(f32*)(this_ + 0x84);
        break;
    }
    return ItemBase_IsMoveBlocked(this_, idx, v);
}

// Returns 1 if moving the item `dist` units in direction `dir` (an ItemBaseMoveDir) would
// leave the area bounds or hit something: the item's collision box (Actor+0x80), stretched
// along the move axis, is sampled on an 8-unit grid with the v17 point-blocked check.
extern "C" u8 ItemBase_IsMoveBlocked(u8* item, s32 dir, f32 dist) {
    s32 lastCol;
    s32 lastRow;
    s32 rows;
    s32 cols;
    s32 row;
    s32 col;
    int room;
    JGeometry::TVec3<f32> pos(*(JGeometry::TVec3<f32>*)(item + 0xc));
    dist = lbl_8053EFE4 * dist; /* 0.5f: half the move */
    switch (dir) {
    case ITEMBASE_MOVE_POS_X:
        pos.x += dist;
        break;
    case ITEMBASE_MOVE_NEG_X:
        pos.x -= dist;
        break;
    case ITEMBASE_MOVE_POS_Y:
        pos.y += dist;
        break;
    case ITEMBASE_MOVE_NEG_Y:
        pos.y -= dist;
        break;
    }
    f32 minX = *(f32*)(item + 0x80);
    f32 minY = *(f32*)(item + 0x84);
    f32 maxX = *(f32*)(item + 0x88);
    f32 maxY = *(f32*)(item + 0x8c);
    switch (dir) {
    case ITEMBASE_MOVE_POS_X:
    case ITEMBASE_MOVE_NEG_X:
        minX = -dist;
        maxX = dist;
        break;
    case ITEMBASE_MOVE_POS_Y:
    case ITEMBASE_MOVE_NEG_Y:
        minY = -dist;
        maxY = dist;
        break;
    }
    f32 offsetY = pos.y - *(f32*)(item + 0x14);
    room = *(s32*)(item + 0x4);
    minX += pos.x;
    maxX += pos.x;
    minY += offsetY;
    maxY += offsetY;

    u8* areaMgr = GetAreaManager();
    f32* bounds;
    if (room < 8) {
        bounds = (f32*)(areaMgr + 0xcc); /* TV area */
    } else {
        bounds = (f32*)(areaMgr + 0xdc); /* GBA area */
    }
    u8 inside = 0;
    if (minX >= bounds[0] && minY >= bounds[1] && maxX < bounds[2] && maxY < bounds[3]) {
        inside = 1;
    }
    if (!inside) {
        return 1;
    }
    f32 width = maxX - minX;
    f32 height;
    if (width < lbl_8053EFC4 || (height = maxY - minY) < lbl_8053EFC4) { /* 0.0f */
        return 1;
    }

    f32 probe[3];
    probe[0] = minX;
    probe[1] = minY;
    probe[2] = lbl_8053EFC4;
    s32 stepsX = (s32)(lbl_8053EFF8 * width); /* 0.125f = 1/8 */
    s32 stepsY = (s32)(lbl_8053EFF8 * height);
    cols = stepsX + 2;
    rows = stepsY + 2;
    lastCol = cols - 1;
    lastRow = rows - 1;
    for (row = 0; row < rows; row++) {
        probe[0] = minX;
        if (row == lastRow) {
            probe[1] = maxY;
        }
        for (col = 0; col < cols; col++) {
            if (col == lastCol) {
                probe[0] = maxX;
            }
            if (((ItemBase*)item)->v17(room, probe)) {
                return 1;
            }
            probe[0] += lbl_8053EFDC; /* 8.0f grid step */
        }
        probe[1] += lbl_8053EFDC;
    }
    return 0;
}

extern "C" s32 Actor_GetDirToPlayer(u8* this_, f32* pos, s32 idx, u8 flag) {
    f32* rec = (f32*)(this_ + idx * 0xc + 0x1ac);
    f32 ax = __fabsf(rec[0] - pos[0]);
    f32 az = __fabsf(rec[1] - pos[1]);
    if (ax > az) {
        if (flag == 0) goto x_axis;
    }
    if (!(ax <= az) || flag != 1) goto z_axis;
x_axis:
    if (pos[0] < rec[0]) return 0;
    return 1;
z_axis:
    if (pos[1] < rec[1]) return 2;
    return 3;
}

#pragma fp_contract on
extern "C" void Actor_CalcStepToTarget(const u8* this_, s32 idx, f32* out, f32 maxLen) {
    const f32* const rec = (const f32*)(this_ + idx * 0xc + 0x1ac);
    JGeometry::TVec2<f32> delta(rec[0] - *(const f32*)(this_ + 0xc), rec[1] - *(const f32*)(this_ + 0x10));
    delta.normalize();
    f32 ddx = rec[0] - *(const f32*)(this_ + 0xc);
    f32 ddz = rec[1] - *(const f32*)(this_ + 0x10);
    out[0] = delta.x;
    out[1] = delta.y;
    f32 a = ddx * ddx;
    f32 b = ddz * ddz;
    f32 dist = JMAFastSqrt(a + b);
    if (dist < maxLen) maxLen = dist;
    out[0] *= maxLen;
    out[1] *= maxLen;
}
#pragma opt_propagation off
#pragma fp_contract on
extern "C" void Actor_CalcStepToPos(const u8* this_, const f32* pos, f32* out, f32 maxLen) {
    JGeometry::TVec2<f32> delta(pos[0] - *(const f32*)(this_ + 0xc), pos[1] - *(const f32*)(this_ + 0x10));
    delta.normalize();
    f32 ddx = pos[0] - *(const f32*)(this_ + 0xc);
    f32 ddz = pos[1] - *(const f32*)(this_ + 0x10);
    out[0] = delta.x;
    out[1] = delta.y;
    f32 a = ddx * ddx;
    f32 b = ddz * ddz;
    f32 dist = JMAFastSqrt(a + b);
    if (dist < maxLen) maxLen = dist;
    out[0] *= maxLen;
    out[1] *= maxLen;
}
#pragma fp_contract off
#pragma opt_propagation reset
extern "C" s16 Actor_AngleToPlayerRecord(const u8* this_, s32 idx) {
    const Vec* self = (const Vec*)(this_ + 0xc);
    f32 x = self->x;
    f32 y = self->y;
    const Vec* rec = (const Vec*)(this_ + idx * 0xc + 0x1ac);
    f32 ang = JMath::atanTable_.atan2_(rec->x - x, rec->y - y);
    return ang * lbl_8053EFEC;
}
extern "C" s16 fn_801D02E0(const u8* this_, const Vec& pos) {
    f32 dy = pos.y - *(const f32*)(this_ + 0x10);
    f32 dx = pos.x - *(const f32*)(this_ + 0xc);
    f32 ang = JMath::atanTable_.atan2Radian(dx, dy);
    return ang * lbl_8053EFEC;
}

extern const f32 lbl_8053F000;
extern const f32 lbl_8053F004;
// Returns the eligible player (same room / reachable, and for some actor kinds not linked to
// another player) whose bearing from `pos` is closest to `ang`, or -1. Player positions are
// cached at this+0x1ac (one Vec per player).
extern "C" s32 Actor_FindPlayerInDirection(u8* this_, f32* pos, s16 ang) {
    u32 inReach;
    u8 eligible;
    u8* playerPos;
    s32 direction;
    s32 bestPlayer;
    u32 player;
    f32 bestScore = lbl_8053F000;
    direction = ang;
    bestPlayer = -1;
    playerPos = this_;
    for (player = 0; (s32)player < 4; player++, playerPos += 12) {
        eligible = 0;
        if (Player_IsAvailable(player)) {
            inReach = 0;
            switch (*(u32*)(this_ + 0x1a0)) {
            case 'KEPO':
            case 'FLOR':
            case 'FBGE':
            case 'FALL':
            case 'HRMN':
            case 'TINK':
            case 'SLK2':
            case 'NAVI':
            case 'TZOK':
                { s32 room = *(s32*)(this_ + 4);
                s32 playerRoom = GetPlayerRoom(player);
                if (playerRoom == room) {
                    inReach = TRUE;
                }
                }
                break;
            default:
                inReach = Actor_IsPlayerInRoom(this_, player);
                break;
            }
            if ((u8)inReach) {
                switch (*(u32*)(this_ + 0x1a0)) {
                case 'NAVI':
                case 'HRMN':
                case 'FLOR':
                case 'FALL':
                case 'KEPO':
                case 'TNDR':
                case 'TINK':
                case 'TZOK':
                    if (GetPlayerFormation(player) == 4) {
                        eligible = true;
                    } else if (!IsPlayerLinked(player)) {
                        eligible = true;
                    }
                    break;
                default:
                    eligible = true;
                    break;
                }
            }
        }
        if (eligible) {
            f32 bearing = JMath::atanTable_.atan2_(*(f32*)(playerPos + 0x1ac) - pos[0], *(f32*)(playerPos + 0x1b0) - pos[1]);
            bearing *= lbl_8053EFEC;
            s32 bearingAngle = (s32)bearing;
            s16 delta = (s16)(direction - bearingAngle);
            f32 difference = (f32)delta;
            difference = __fabsf(difference);
            f32 score = lbl_8053F004 * difference;
            if (score < bestScore) {
                bestScore = score;
                bestPlayer = player;
            }
        }
    }
    return bestPlayer;
}

#pragma opt_propagation off
// Returns the nearest player (0-3) within `radius` of `pos` that this actor can reach, or -1.
// Some actor kinds only see players in their exact room, and some skip players that are linked
// (unless in formation 4). A radius of 0 means no limit.
extern "C" s32 Actor_FindPlayerInRange(u8* this_, JGeometry::TVec2<f32>* pos, f32 radius) {
    u32 inRoom;
    u8 eligible;
    u8* playerPos;
    s32 best;
    u32 i;
    f32 radiusSq = radius * radius;
    f32 bestDistSq = *(f32*)__float_max;
    best = -1;
    playerPos = this_;
    for (i = 0; (s32)i < 4; i++, playerPos += 12) {
        eligible = 0;
        if (Player_IsAvailable(i)) {
            inRoom = 0;
            switch (*(u32*)(this_ + 0x1a0)) {
            case 'KEPO':
            case 'FLOR':
            case 'FBGE':
            case 'FALL':
            case 'HRMN':
            case 'TINK':
            case 'SLK2':
            case 'NAVI':
            case 'TZOK':
                { s32 room = *(s32*)(this_ + 4);
                s32 playerRoom = GetPlayerRoom(i);
                if (playerRoom == room) {
                    inRoom = TRUE;
                }
                }
                break;
            default:
                inRoom = Actor_IsPlayerInRoom(this_, i);
                break;
            }
            if ((u8)inRoom) {
                switch (*(u32*)(this_ + 0x1a0)) {
                case 'NAVI':
                case 'HRMN':
                case 'FLOR':
                case 'FALL':
                case 'KEPO':
                case 'TNDR':
                case 'TINK':
                case 'TZOK':
                    if (GetPlayerFormation(i) == 4) {
                        eligible = true;
                    } else if (!IsPlayerLinked(i)) {
                        eligible = true;
                    }
                    break;
                default:
                    eligible = true;
                    break;
                }
            }
        }
        if (eligible) {
            f32 targetX;
            f32 x;
            f32 targetY;
            f32 y;
            targetY = pos->y;
            y = *(f32*)(playerPos + 0x1b0);
            x = *(f32*)(playerPos + 0x1ac);
            targetX = pos->x;
            f32 dy = y - targetY;
            f32 dx = x - targetX;
            f32 distSq = dx * dx + dy * dy;
            if (distSq < bestDistSq && (lbl_8053EFC4 == radius || distSq <= radiusSq)) {
                bestDistSq = distSq;
                best = i;
            }
        }
    }
    return best;
}
#pragma opt_propagation reset
// Returns 1 if player `player` (0-3) is one this actor can reach (same room and link rules as
// Actor_FindPlayerInRange) and the player's position (x, y) is within `radius` of `point`.
extern "C" s32 Actor_IsPlayerInRange(u8* this_, u32 player, f32 radius, f32* point) {
    u32 inRoom;
    u8 eligible;
    s32 result;

    result = 0;
    if ((s32)player >= 0 && (s32)player < 4) {
        eligible = 0;
        if (Player_IsAvailable(player)) {
            inRoom = 0;
            switch (*(s32*)(this_ + 0x1a0)) {
            case 'KEPO':
            case 'FLOR':
            case 'FBGE':
            case 'FALL':
            case 'HRMN':
            case 'TINK':
            case 'SLK2':
            case 'NAVI':
            case 'TZOK': {
                s32 room = *(s32*)(this_ + 4);
                s32 playerRoom = GetPlayerRoom(player);
                if (playerRoom == room) {
                    inRoom = 1;
                }
                break;
            }
            default:
                inRoom = Actor_IsPlayerInRoom(this_, player);
                break;
            }
            if ((u8)inRoom) {
                switch (*(s32*)(this_ + 0x1a0)) {
                case 'NAVI':
                case 'HRMN':
                case 'FLOR':
                case 'FALL':
                case 'KEPO':
                case 'TNDR':
                case 'TINK':
                case 'TZOK':
                    if (GetPlayerFormation(player) == 4) {
                        eligible = 1;
                    } else if (!IsPlayerLinked(player)) {
                        eligible = 1;
                    }
                    break;
                default:
                    eligible = 1;
                    break;
                }
            }
        }
        if (eligible) {
            f32 radiusSq = radius * radius;
            f32* playerPos = (f32*)(this_ + player * 0xc + 0x1ac);
            f32 dy = playerPos[1] - point[1];
            f32 dx = playerPos[0] - point[0];
            f32 distSq = dx * dx + dy * dy;
            u8 inside = 0;
            if (distSq <= radiusSq) {
                inside = 1;
            }
            if (inside) {
                result = 1;
            }
        }
    }
    return result;
}
#pragma opt_lifetimes reset

extern "C" u8 Player_IsAvailable(u32 id);
extern "C" u32 Actor_IsPlayerInRoom(u8* this_, u32 id);
extern "C" s32 GetPlayerRoom(s32 id);
extern "C" s32 GetPlayerFormation(s32 id);
extern "C" u8 IsPlayerLinked(s32 id);
extern "C" s32 GetPlayerRoom(s32 id);
extern "C" s32 GetPlayerFormation(s32 id);
extern "C" u8 IsPlayerLinked(s32 id);
extern "C" s32 Actor_CanTargetPlayer(u8* this_, u32 id) {
    s32 result = 0;
    if (Player_IsAvailable(id)) {
        s32 ok = 0;
        switch (*(s32*)(this_ + 0x1a0)) {
        case 0x4b45504f:
        case 0x464c4f52:
        case 0x46424745:
        case 0x46414c4c:
        case 0x48524d4e:
        case 0x54494e4b:
        case 0x534c4b32:
        case 0x4e415649:
        case 0x545a4f4b: {
            s32 room = *(s32*)(this_ + 4);
            s32 roomId = GetPlayerRoom(id);
            if (roomId == room) {
                ok = 1;
            }
            break;
        }
        default:
            ok = Actor_IsPlayerInRoom(this_, id);
            break;
        }
        if ((u8)ok) {
            switch (*(s32*)(this_ + 0x1a0)) {
            case 0x4e415649:
            case 0x48524d4e:
            case 0x464c4f52:
            case 0x46414c4c:
            case 0x4b45504f:
            case 0x544e4452:
            case 0x54494e4b:
            case 0x545a4f4b:
                if (GetPlayerFormation(id) == 4) {
                    result = 1;
                } else if (!IsPlayerLinked(id)) {
                    result = 1;
                }
                break;
            default:
                result = 1;
                break;
            }
        }
    }
    return result;
}

extern "C" s32 fn_801D0D50(void* thisArg, s32 playerIdx, f32* point, f32 radius) {
    u8* p = (u8*)thisArg;
    f32 radiusSq = radius * radius;
    s32 result = 0;
    f32* record = (f32*)(p + playerIdx * 0xc + 0x1ac);
    f32 dz = record[1] - point[1];
    f32 dx = record[0] - point[0];
    f32 distSq = dx * dx + dz * dz;
    if (distSq <= radiusSq) {
        result = 1;
    }
    return result;
}
#pragma fp_contract reset

#pragma fp_contract off
extern "C" f32 Enemy_PlayerDistSqXY(void* thisArg, s32 playerIdx, f32* point) {
    u8* p = (u8*)thisArg;
    f32* record = (f32*)(p + playerIdx * 0xc + 0x1ac);
    f32 dz = record[1] - point[1];
    f32 dx = record[0] - point[0];
    return dx * dx + dz * dz;
}

#pragma opt_propagation off
extern "C" BOOL fn_801D0DD4(const ItemBase* this_) {
    u32 room = *(u32*)this_->mActor;
    u8* g = GetAreaManager();
    if (g[0x131df + room] != 0) {
        return (this_->m230 & 0x18) != 0;
    }
    return *(const f32*)(this_->mActor + 0x10) <= lbl_8053EFC4 ? TRUE : FALSE;
}
#pragma opt_propagation reset
extern "C" void fn_801D0E58(char* p) {
    f32 v[2];
    fn_801CCD34((f32*)(p + 0xc), v);
    *(f32*)(p + 0xc) = v[0];
    *(f32*)(p + 0x10) = v[1];
    *(f32*)(p + 0x18) = *(f32*)(p + 0xc);
    *(f32*)(p + 0x1c) = *(f32*)(p + 0x10);
    *(f32*)(p + 0x20) = *(f32*)(p + 0x14);
    *(f32*)(p + 0x24) = *(f32*)(p + 0xc);
    *(f32*)(p + 0x28) = *(f32*)(p + 0x10);
    *(f32*)(p + 0x2c) = *(f32*)(p + 0x14);
}

#pragma fp_contract reset

extern "C" void fn_801D0ECC(void) {}

extern "C" void ItemBase_Init(u8* this_) {
    *(f32*)(this_ + 0x60) = lbl_8053F010;
    *(f32*)(this_ + 0x64) = lbl_8053F010;
    *(f32*)(this_ + 0x68) = lbl_8053EFDC;
    *(f32*)(this_ + 0x6c) = lbl_8053EFDC;
    *(f32*)(this_ + 0x80) = lbl_8053F010;
    *(f32*)(this_ + 0x84) = lbl_8053F010;
    *(f32*)(this_ + 0x88) = lbl_8053EFDC;
    *(f32*)(this_ + 0x8c) = lbl_8053EFDC;
    *(u32*)(this_ + 0xb0) = 0x11101;
    *(s32*)(this_ + 0x98) = RandomInt(4);
    *(u32*)(this_ + 0x244) = *(u32*)(this_ + 0x108);
}

extern "C" void* fn_801D0F40(u8* this_) {
    __ct__5ActorFv(this_);
    *(void**)this_ = lbl_804A4808;
    *(u32*)(this_ + 0x230) = 0;
    *(f32*)(this_ + 0x234) = lbl_8053EFC4;
    *(f32*)(this_ + 0x238) = lbl_8053EFC4;
    *(f32*)(this_ + 0x23c) = lbl_8053EFC4;
    *(u8*)(this_ + 0x240) = 0;
    *(u32*)(this_ + 0x244) = 8;
    *(u32*)(this_ + 0x248) = 0;
    *(u32*)(this_ + 0x24c) = 0;
    *(u32*)(this_ + 0x250) = 0;
    *(f32*)(this_ + 0x254) = lbl_8053EFC4;
    *(f32*)(this_ + 0x258) = lbl_8053EFC4;
    *(f32*)(this_ + 0x25c) = lbl_8053EFD0;
    *(f32*)(this_ + 0x260) = lbl_8053F014;
    *(f32*)(this_ + 0x264) = lbl_8053EFC4;
    *(f32*)(this_ + 0x268) = lbl_8053EFC4;
    *(f32*)(this_ + 0x26c) = lbl_8053EFC4;
    fn_801D267C(this_ + 0x270);
    return this_;
}

// The compiler emits __sinit_tu_801CDC8C_cpp to initialize the nine shared JAS pools and register their destructors.
#include "JSystem/JAudio/JASFakeMatchFSA.h"
