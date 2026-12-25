#include "types.h"
#include <JSystem/JGeometry/Box.h>
#define GAME_ACTOR_USE_SDK_VEC
#include "Game/Actor.h"
#undef GAME_ACTOR_USE_SDK_VEC
#include "JSystem/JAudio/JASFakeMatchFSA.h"

extern "C" void fn_802397B4(void* rect, u32 id, s32 v);
extern "C" u16 getMapCellType(void* pos, s32 room);
extern "C" const f32 lbl_8053F4D0;

extern "C" void fn_802397B4(void* rect, u32 id, s32 v);
extern "C" u16 getMapCellType(void* pos, s32 room);
extern "C" const f32 lbl_8053F4D0;
extern "C" u8* GetAreaManager(void);

inline u16 getGroundKind(u8* actor) { return getMapCellType(actor + 0xc, *(s32*)(actor + 4)); }
extern "C" const f32 lbl_8053F4D4;
extern "C" void fn_801F317C(u8* this_, void* buf);
extern "C" s32 fn_8023AE34(void* buf, s32 room, void* out);
extern "C" s32 fn_8023AA18(void* buf, s32 room, void* out);
extern "C" s32 FindPlayerTouchingBox(void* buf, s32 room, void* out);
extern "C" s32 fn_8023AD54(void* buf, s32 room, void* out);
extern "C" u8 fn_801CC820(s32 h, void* pos);
extern "C" u8 fn_801CC538(s32 h, void* a, void* b, s32 c);
extern "C" s32 fn_801CC640(s32 h, s32 c, void* pos);
extern "C" u8 fn_801E1DE8(u8* this_);
extern "C" void Thnk_SetState(u8* this_, s32 id);
extern "C" u8 Thnk_CanBeHit(u8* this_);
extern "C" void* GetActorPool(void);
extern "C" void* ActorPool_GetByHandle(void* p, s32 idx);
extern "C" void* GetPlayerPosition(s32 h);
extern "C" s32 Actor_ApplyHit(u8* this_, s32 a, void* v, s32 b, s32 mode, s32 h);
extern "C" s32 fn_801E2540(u8* this_) {
    s32 kind;
    s32 ret = 0;

    if ((*(u32*)(this_ + 0x230) & 0x1000) == 0) {
        u8* p;
        f32 lo;
        f32 hi;

        kind = *(s32*)(this_ + 4);
        p = GetAreaManager();
        if (kind < 8) {
            p += 0xcc;
        } else {
            p += 0xdc;
        }
        lo = *(f32*)(p + 0xc) - 8.0f;
        if (*(f32*)(this_ + 0x10) > lo) {
            *(f32*)(this_ + 0x10) = lo;
            ret = 1;
            *(f32*)(this_ + 0x264) = 0.0f;
            *(f32*)(this_ + 0x268) = -1.0f;
            *(f32*)(this_ + 0x26c) = 0.0f;
        } else {
            hi = 24.0f + *(f32*)(p + 0x4);
            if (*(f32*)(this_ + 0x10) < hi) {
                *(f32*)(this_ + 0x10) = hi;
                ret = 1;
                *(f32*)(this_ + 0x264) = 0.0f;
                *(f32*)(this_ + 0x268) = 1.0f;
                *(f32*)(this_ + 0x26c) = 0.0f;
            }
        }
    }
    return ret;
}

extern "C" s32 Actor_FindOverlappingPlayer(u8* this_, s32 a, s32 b, s32 c, s32 d);
extern "C" u8 Thnk_CanBeHit(u8* this_);
extern "C" u8 fn_80235448(s32 id);
extern "C" u8 fn_80235310(s32 id);
extern "C" void fn_801CB688(s32 a, void* b, s32 c, s32 d);
extern "C" u8 fn_801E1DE8(u8* this_);
extern "C" void Thnk_SetState(u8* this_, s32 a);
extern "C" void Actor_PlaySound(u8* this_, s32 a, s32 b);
extern "C" void* GetActorPool(void);
extern "C" void* ActorPool_GetByHandle(void* a, s32 b);
extern "C" u8 fn_801E1D7C(u8* this_);
extern "C" void fn_8023B6CC(s32 id);
extern "C" void fn_802379E4(s32 id, void* pos);
extern "C" u8 lbl_8053AC30;
#pragma opt_propagation off
extern "C" s32 fn_801E2610(u8* this_) {
    s32 ret = 0;
    s32 id = Actor_FindOverlappingPlayer(this_, 0, 0, 1, -1);
    s32 i;

    if (id >= 0) {
        if (Thnk_CanBeHit(this_) && (fn_80235448(id) || fn_80235310(id))) {
            fn_801CB688(*(s32*)(this_ + 4), this_ + 0xc, 0, 0);
            if (*(s32*)(this_ + 0x248) == 0xc && *(s32*)(this_ + 0x24c) >= 6 && !fn_801E1DE8(this_)) {
                Thnk_SetState(this_, 0xd);
            } else if (Thnk_CanBeHit(this_) && (*(volatile u32*)(this_ + 0x230) & 0x10000) == 0) {
                *(u32*)(this_ + 0x230) |= 0x10000;
                Actor_PlaySound(this_, 0x4003d, 0);
                lbl_8053AC30++;
                if (lbl_8053AC30 >= 5) {
                    lbl_8053AC30 = 0;
                }
                *(u32*)(this_ + 0x230) &= ~0x100000;
                if ((*(u32*)(this_ + 0x230) & 0x80000) == 0 && *(s32*)(this_ + 0x2bc) >= 0) {
                    void* p;
                    Actor_PlaySound(this_, 0x5001a, 0);
                    p = ActorPool_GetByHandle(GetActorPool(), *(s32*)(this_ + 0x2bc));
                    if (p != 0) {
                        *(u16*)((u8*)p + 0x94) = 0;
                        *(u8*)((u8*)p + 0x194) = 0;
                    }
                    *(s32*)(this_ + 0x2bc) = -1;
                    *(s32*)(this_ + 0x2c0) = 0;
                    *(u32*)(this_ + 0x230) &= ~0x8000;
                }
            }
            ret = 1;
        } else if (fn_801E1D7C(this_)) {
            for (i = 0; i < 4; i++) {
                if (Actor_FindOverlappingPlayer(this_, 0, 0, 1, i) == i) {
                    fn_8023B6CC(i);
                    fn_802379E4(i, this_ + 0xc);
                }
            }
            if (*(s32*)(this_ + 0x248) == 0xc && *(s32*)(this_ + 0x24c) >= 6 && !fn_801E1DE8(this_)) {
                Thnk_SetState(this_, 0xd);
            }
            ret = 1;
        }
    }
    return ret;
}
#pragma opt_propagation reset
extern "C" s32 fn_801F82CC(void* p, u8* this_, u8 kind, f32 r);
extern "C" u8 fn_801CC8E4(void* p);
extern "C" const f32 lbl_8053F4E4;
extern "C" const f32 lbl_8053F4E8;
extern "C" s32 fn_801E284C(u8* this_) {
    s32 ret = 0;
    s32 id;
    s32 room;
    u8* p;
    s32 ok;

    id = fn_801F82CC(GetActorPool(), this_, this_[0x195], lbl_8053F4E4);
    if (id >= 0 && id != *(s32*)(this_ + 0x198)) {
        p = (u8*)ActorPool_GetByHandle(GetActorPool(), id);
        if (p != 0) {
            room = *(s32*)(this_ + 4);
            if (*(u8*)((u32)GetAreaManager() + 0x131df + room) == 0 && *(f32*)(this_ + 0x14) > lbl_8053F4E8 && fn_801CC8E4(p)) {
                ok = 0;
            } else if (!Thnk_CanBeHit(this_)) {
                ok = 1;
            } else {
                JGeometry::TVec3<f32> v = *(JGeometry::TVec3<f32>*)(this_ + 0xc);
                v.sub(*(JGeometry::TVec3<f32>*)(p + 0x3c));
                ok = Actor_ApplyHit(this_, *(s32*)(p + 0x118), &v, 0, *(s32*)(p + 0x168), -1);
                if ((u8)ok) {
                    ret = 1;
                }
            }
            if ((u8)ok) {
                p[0x164] = 1;
                if (*(s32*)(this_ + 0x248) == 0xc && *(s32*)(this_ + 0x24c) >= 6 && !fn_801E1DE8(this_)) {
                    Thnk_SetState(this_, 0xd);
                } else if (Thnk_CanBeHit(this_) && (*(volatile u32*)(this_ + 0x230) & 0x10000) == 0) {
                    *(u32*)(this_ + 0x230) |= 0x10000;
                    Actor_PlaySound(this_, 0x4003d, 0);
                    lbl_8053AC30++;
                    if (lbl_8053AC30 >= 5) {
                        lbl_8053AC30 = 0;
                    }
                    *(u32*)(this_ + 0x230) &= ~0x100000;
                    if ((*(u32*)(this_ + 0x230) & 0x80000) == 0 && *(s32*)(this_ + 0x2bc) >= 0) {
                        void* q;
                        Actor_PlaySound(this_, 0x5001a, 0);
                        q = ActorPool_GetByHandle(GetActorPool(), *(s32*)(this_ + 0x2bc));
                        if (q != 0) {
                            *(u16*)((u8*)q + 0x94) = 0;
                            *(u8*)((u8*)q + 0x194) = 0;
                        }
                        *(s32*)(this_ + 0x2bc) = -1;
                        *(s32*)(this_ + 0x2c0) = 0;
                        *(u32*)(this_ + 0x230) &= ~0x8000;
                    }
                }
            }
        }
    }
    return ret;
}

#pragma opt_propagation off
// Tests the actor's hit box against each kind of player attack. A hit while vulnerable
// marks it as hit (sound, counter, drops anything it holds); then the hit is applied
// from the attacking player's position. Returns whether damage was applied.
extern "C" s32 Thnk_CheckPlayerHit(u8* this_) {
    f32 touchPos[3];
    JGeometry::TVec3<f32> offset;
    u8 box[0x10];
    JGeometry::TVec3<f32> sourcePos;
    s32 contact[2];
    s32 player;
    u8 hitA = 0;
    u8 hitB = 0;
    u8 hitTouch = 0;
    s32 result = 0;

    offset.x = lbl_8053F4D4;
    offset.y = lbl_8053F4D4;
    offset.z = lbl_8053F4D4;
    fn_801F317C(this_, box);
    player = fn_8023AE34(box, *(s32*)(this_ + 4), contact);
    if (player >= 0) {
        hitA = fn_801CC820(player, &offset);
    } else if ((player = fn_8023AA18(box, *(s32*)(this_ + 4), contact)) >= 0) {
        hitB = 1;
    } else if ((player = FindPlayerTouchingBox(box, *(s32*)(this_ + 4), contact)) >= 0) {
        hitTouch = fn_801CC538(player, contact, touchPos, 0);
    } else if ((player = fn_8023AD54(box, *(s32*)(this_ + 4), contact)) >= 0) {
        result = fn_801CC640(player, 0, &offset);
    }
    if (hitA || hitTouch || (u8)result) {
        if (*(s32*)(this_ + 0x248) == 0xc && *(s32*)(this_ + 0x24c) >= 6 && !fn_801E1DE8(this_)) {
            Thnk_SetState(this_, 0xd);
        } else if (Thnk_CanBeHit(this_) && (*(volatile u32*)(this_ + 0x230) & 0x10000) == 0) {
            *(u32*)(this_ + 0x230) |= 0x10000;
            Actor_PlaySound(this_, 0x4003d, 0);
            lbl_8053AC30++;
            if (lbl_8053AC30 >= 5) {
                lbl_8053AC30 = 0;
            }
            *(u32*)(this_ + 0x230) &= ~0x100000;
            if ((*(u32*)(this_ + 0x230) & 0x80000) == 0 && *(s32*)(this_ + 0x2bc) >= 0) {
                void* held;
                Actor_PlaySound(this_, 0x5001a, 0);
                held = ActorPool_GetByHandle(GetActorPool(), *(s32*)(this_ + 0x2bc));
                if (held != 0) {
                    *(u16*)((u8*)held + 0x94) = 0;
                    *(u8*)((u8*)held + 0x194) = 0;
                }
                *(s32*)(this_ + 0x2bc) = -1;
                *(s32*)(this_ + 0x2c0) = 0;
                *(u32*)(this_ + 0x230) &= ~0x8000;
            }
        }
    }
    result = 0;
    if (player >= 0) {
        s32 hitType;

        sourcePos = *(JGeometry::TVec3<f32>*)GetPlayerPosition(player);
        hitType = 0;
        if (hitB) {
            hitType = 4;
        } else if (hitTouch) {
            sourcePos.x = touchPos[0];
            sourcePos.y = touchPos[1];
            sourcePos.z = touchPos[2];
        } else {
            sourcePos.set(*(JGeometry::TVec3<f32>*)(this_ + 0xc) - offset);
            if (hitA) {
                hitType = 3;
            }
        }
        if (*(u32*)(this_ + 0x230) & 0x10000) {
            result = Actor_ApplyHit(this_, 0, &sourcePos, 0, hitType, player);
        }
    }
    return result;
}
#pragma opt_propagation reset
extern "C" u8 fn_801E1DB4(u8* this_);
extern "C" u8 fn_801D0DD4(u8* this_);
extern "C" const f32 lbl_8053F4D8;
extern "C" const f32 lbl_8053F4E0;
extern "C" const f32 lbl_8053F4EC;
extern "C" const f32 lbl_8053F4F0;
extern "C" const f32 lbl_8053F4F4;
extern "C" const f32 lbl_8053F4F8;
extern "C" const f32 lbl_8053F4FC;
extern "C" const f32 lbl_8053F500;
extern "C" const f32 lbl_8053F504;
extern "C" void fn_801E2D88(u8* this_) {
    switch (*(s32*)(this_ + 0x248)) {
    case 0:
    case 0xe:
        *(f32*)(this_ + 0x60) = lbl_8053F4E0;
        *(f32*)(this_ + 0x64) = lbl_8053F4E0;
        *(f32*)(this_ + 0x68) = lbl_8053F4D8;
        *(f32*)(this_ + 0x6c) = lbl_8053F4D8;
        *(f32*)(this_ + 0x70) = *(f32*)(this_ + 0x60);
        *(f32*)(this_ + 0x74) = *(f32*)(this_ + 0x64);
        *(f32*)(this_ + 0x78) = *(f32*)(this_ + 0x68);
        *(f32*)(this_ + 0x7c) = *(f32*)(this_ + 0x6c);
        return;
    case 0xc:
        *(f32*)(this_ + 0x60) = lbl_8053F4EC;
        *(f32*)(this_ + 0x64) = lbl_8053F4EC;
        *(f32*)(this_ + 0x68) = lbl_8053F4D0;
        *(f32*)(this_ + 0x6c) = lbl_8053F4D0;
        *(f32*)(this_ + 0x70) = lbl_8053F4EC;
        *(f32*)(this_ + 0x74) = lbl_8053F4F0;
        *(f32*)(this_ + 0x78) = lbl_8053F4D0;
        *(f32*)(this_ + 0x7c) = lbl_8053F4D0;
        return;
    }
    if (fn_801E1DB4(this_)) {
        *(f32*)(this_ + 0x60) = lbl_8053F4F4;
        *(f32*)(this_ + 0x64) = lbl_8053F4F8;
        *(f32*)(this_ + 0x68) = lbl_8053F4FC;
        *(f32*)(this_ + 0x6c) = lbl_8053F500;
    } else {
        *(f32*)(this_ + 0x60) = lbl_8053F4EC;
        *(f32*)(this_ + 0x64) = lbl_8053F504;
        *(f32*)(this_ + 0x68) = lbl_8053F4D0;
        *(f32*)(this_ + 0x6c) = lbl_8053F500;
    }
    if (fn_801D0DD4(this_)) {
        *(f32*)(this_ + 0x64) += lbl_8053F500;
        *(f32*)(this_ + 0x6c) += lbl_8053F500;
    }
    *(f32*)(this_ + 0x70) = *(f32*)(this_ + 0x60);
    *(f32*)(this_ + 0x74) = *(f32*)(this_ + 0x64);
    *(f32*)(this_ + 0x78) = *(f32*)(this_ + 0x68);
    *(f32*)(this_ + 0x7c) = *(f32*)(this_ + 0x6c);
}

extern "C" void fn_801E2EE4(const Actor* this_) {
    JGeometry::TBox2<f32> rect(this_->field_0C.x - 8.0f, this_->field_0C.y - 8.0f,
                               8.0f + this_->field_0C.x, 8.0f + this_->field_0C.y);
    fn_802397B4(&rect, this_->field_04, this_->field_198);
}

#pragma opt_propagation off
extern "C" s32 fn_801E2F40(const Actor* this_) {
    BOOL result = FALSE;
    switch (getMapCellType((void*)&this_->field_0C, this_->field_04)) {
    case 3:
    case 13:
    case 14:
        result = TRUE;
        break;
    }
    return result;
}
#pragma opt_propagation reset
void __sinit_tu_801E2540_cpp(void) {
}

