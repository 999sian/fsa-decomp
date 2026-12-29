// TU 0x8020c0a8-0x8020cca8 (actor ZASL).
// Function bodies from EverydaySimpleDev/FSA-Decomp (CC0), commit 09725c3.
#include "Game/RegionalOffsets.h"
#include "types.h"
#include "JSystem/JMath/JMath.h"
#include "Game/ItemBase.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JGeometry/Box.h"
#define GAME_ACTOR_USE_SDK_VEC
#include "Game/Actor.h"

extern "C" void Actor_DrawSprite(void* actor, void* res, u32 id, DrawRec* rec, s32 p5, f32 a, f32 b);
extern char lbl_8046A3AC[];
extern const f32 lbl_8053F9E8;
extern "C" void ItemBase_Init(void*);
extern "C" bool fn_801CF144(void*);
extern "C" s32 fn_801CF720(void*, s32);
extern "C" s32 DirectionToAngle(s32);
extern "C" void AnmSeqCtrl_SetSequenceTable(void*, void*, s32);
extern "C" void AnmSeqCtrl_SetSeq(void*, s32, s32, s32);
extern "C" void fn_801D1D60(void*);
extern "C" void detach__5ActorFv(void*);
extern "C" char lbl_8053A178;

extern "C" void ItemBase_UpdatePhysics(void*);
extern "C" void fn_801CE5D4(void*);
extern "C" u8* GetAreaManager(void);
extern "C" bool Tile_IsBlockedAt(void*, void*, s32);
extern "C" u8* fn_8020D58C(void);
extern "C" bool fn_8020D6AC(void*, void*, void*, u32, void*);
extern "C" char lbl_8053F9E0;
extern "C" void fn_8020C6E8(void* this_);
extern "C" s32 RandomInt(s32);
extern "C" s32 fn_801CF6B8(void*);
extern "C" s32 fn_801CF798(void*, s32, s32);
extern "C" s32 Actor_AngleToPlayerRecord(void*, s32);
extern "C" bool fn_801D0DD4(void*);
extern "C" bool fn_801CC9F8(void*, s32);
extern "C" bool AnmSeqCtrl_IsEndPass(void*);
extern "C" void Actor_PlaySound(void*, s32, s32);
extern char* gGameContext;
extern const f32 lbl_8053F9EC;
extern const f32 lbl_8053F9F0;
extern const f32 lbl_8053F9F4;

struct ZaslVObj {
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
    virtual u8 v19(s32 room, void* pos);
};

// ---- Zasl_ctor_8020CA34.cpp ----
extern "C" void __construct_array(void* ptr, void* ctor, void* dtor, u32 size, u32 n);
extern "C" void* fn_801D0F40(void* this_);
extern void* lbl_804A5F40[];

extern "C" void __dt__5ActorFv(void* this_, int flag);
extern "C" void __dl__FPv(void* this_);
extern void* lbl_804A4808[];
extern void* lbl_8049CC34[];
extern "C" void* fn_8020C0A8(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        char* p = (char*)this_;
        *(void**)p = lbl_804A5F40;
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

extern "C" void fn_8020C138(u8* this_) {
    DrawRec rec;
    rec.ids[2] = 4;
    Actor_DrawSprite(this_, lbl_8046A3AC, *(u32*)(this_ + 0x280) + 0x2c9, &rec, 0, lbl_8053F9E8, lbl_8053F9E8);
}

#pragma opt_propagation off
extern "C" bool fn_8020C26C(ItemBase* self, void* a, void* b) {
    bool ret;
    s32 v;
    void* l=0;
    ItemBase* p=self;
    if((p->m230&7)!=0) l=&lbl_8053F9E0;
    ret=true;
    if(!Tile_IsBlockedAt(b,a,0)) {
        v=((Actor*)p)->field_198;
        u8* m=fn_8020D58C();
        if(!fn_8020D6AC(m+m[1]*0x784+4,a,b,v,l)) ret=false;
    }
    return ret;
}
#pragma opt_propagation reset
extern "C" void ItemBase_UpdatePhysics(void*);
extern "C" void fn_801CE5D4(void*);
extern "C" u8* GetAreaManager(void);
extern "C" bool Tile_IsBlockedAt(void*, void*, s32);
extern "C" u8* fn_8020D58C(void);
extern "C" bool fn_8020D6AC(void*, void*, void*, u32, void*);
extern "C" char lbl_8053F9E0;
extern "C" void fn_8020C30C(void* p) {
    if ((*(u32*)((char*)p + 0x230) & 7) == 0) {
        ItemBase_UpdatePhysics(p);
    } else {
        s32 off = *(s32*)((char*)p + 4);
        u8* base = GetAreaManager();
        if (*(u8*)((u32)base + 0x10000 + off + 0x31df) != 0) {
            fn_801CE5D4(p);
        }
    }
}

extern "C" void fn_8020C374(void* p) {
    char* c = (char*)p;
    s16 a = *(s16*)(c + 0x2ae);
    JGeometry::TVec2<f32> velocity(JMASinShort(a), JMACosShort(a));
    velocity.scale(*(f32*)(c + 0x254));
    ((JGeometry::TVec2<f32>*)(c + 0x3c))->set(velocity);
    ((ItemBase*)p)->v31();
}

#pragma opt_lifetimes off
// ZASL movement update. State 0 (stand): when the timer runs out, pick a direction and start
// walking. State 1 (walk): turn on `blocked`, otherwise when the timer runs out either stop
// (35% chance) or pick a new direction. State 2: face away from the target actor. Plays the
// step sound on animation keyframes while moving on screen.
extern "C" void fn_8020C3D0(void* this_, bool blocked) {
    char* p = (char*)this_;
    char* game;
    s32 state;
    s32 dir;
    s32 room;
    u8* stage;
    u32 seed;
    u32 bits;
    f32 roll;

    fn_8020C6E8(this_);
    state = *(s32*)(p + 0x248);
    switch (state) {
    case 0:
        if (*(s32*)(p + 0x24c) >= *(s32*)(p + 0x250)) {
            *(s32*)(p + 0x250) = RandomInt(0x29) + 0x3c;
            *(f32*)(p + 0x258) = lbl_8053F9EC;
            *(s32*)(p + 0x2a8) = -1;
            *(u8*)(p + 0x2ac) = 0;
            if (fn_801CF144(this_)) {
                *(s32*)(p + 0x98) = fn_801CF720(this_, 3);
            } else {
                *(s32*)(p + 0x98) = fn_801CF6B8(this_);
            }
            *(s16*)(p + 0x2ae) = DirectionToAngle(*(s32*)(p + 0x98));
            *(s32*)(p + 0x24c) = 0;
            *(s32*)(p + 0x248) = 1;
        }
        break;
    case 1:
        if (blocked) {
            if (fn_801CF144(this_)) {
                dir = *(s32*)(p + 0x98);
                if (dir == 3) {
                    *(s32*)(p + 0x98) = fn_801CF720(this_, 3);
                } else {
                    *(s32*)(p + 0x98) = fn_801CF798(this_, 3, dir);
                }
            } else {
                *(s32*)(p + 0x98) = fn_801CF720(this_, *(s32*)(p + 0x98));
            }
            *(s32*)(p + 0x250) += 10;
        } else {
            if (*(s32*)(p + 0x24c) >= *(s32*)(p + 0x250)) {
                // inline LCG random float in [0, 1)
                game = gGameContext;
                seed = *(u32*)(game + GAME_RNG_SEED) * 0x19660d + 0x3c6ef35f;
                *(u32*)(game + GAME_RNG_SEED) = seed;
                bits = (*(u32*)(game + GAME_RNG_SEED) >> 9) | 0x3f800000;
                roll = *(f32*)&bits - lbl_8053F9E8;
                if (roll < lbl_8053F9F0) {
                    *(s32*)(p + 0x250) = RandomInt(0x3d) + 0x28;
                    *(f32*)(p + 0x258) = lbl_8053F9F4;
                    *(s32*)(p + 0x2a8) = -1;
                    *(u8*)(p + 0x2ac) = 0;
                    *(s32*)(p + 0x24c) = 0;
                    *(s32*)(p + 0x248) = 0;
                } else {
                    *(s32*)(p + 0x250) = RandomInt(0x29) + 0x3c;
                    *(f32*)(p + 0x258) = lbl_8053F9EC;
                    *(s32*)(p + 0x2a8) = -1;
                    *(u8*)(p + 0x2ac) = 0;
                    if (fn_801CF144(this_)) {
                        *(s32*)(p + 0x98) = fn_801CF720(this_, 3);
                    } else {
                        *(s32*)(p + 0x98) = fn_801CF6B8(this_);
                    }
                    *(s16*)(p + 0x2ae) = DirectionToAngle(*(s32*)(p + 0x98));
                    *(s32*)(p + 0x24c) = 0;
                    *(s32*)(p + 0x248) = 1;
                }
            }
        }
        *(s16*)(p + 0x2ae) = DirectionToAngle(*(s32*)(p + 0x98));
        break;
    case 2:
        *(s16*)(p + 0x2ae) = Actor_AngleToPlayerRecord(this_, *(s32*)(p + 0x2a8)) - 0x8000;
        room = *(s32*)(p + 4);
        stage = GetAreaManager();
        if (*(u8*)((u32)stage + 0x10000 + room + 0x31df) != 0) {
            if (!fn_801D0DD4(this_) || !fn_801CC9F8(p + 0xc, *(s32*)(p + 4))) {
                if (*(s16*)(p + 0x2ae) > 0) {
                    *(s16*)(p + 0x2ae) = 0x4000;
                } else {
                    *(s16*)(p + 0x2ae) = -0x4000;
                }
            }
        }
        break;
    }
    if (fn_801D0DD4(this_) && *(s32*)(p + 0x248) != 0 && AnmSeqCtrl_IsEndPass(p + 0x270)) {
        Actor_PlaySound(this_, 0x5004f, 0);
    }
}
#pragma opt_lifetimes reset
extern "C" s32 Player_IsEnabled(s32);
extern "C" s32 fn_8022D75C(s32);
extern "C" s32 fn_8022F478(s32);
extern "C" s32 GetPlayerRoom(s32);
extern "C" f32 Enemy_PlayerDistSqXY(void*, s32, void*);
extern "C" s32 RandomInt(s32);
extern const f32 lbl_8053F9F4;
extern const f32 lbl_8053F9F8;
extern "C" void fn_8020C6E8(void* this_) {
    char* p = (char*)this_;
    s32 i;
    s32 best = -1;
    if (*(u32*)(p + 0x230) & 0x2000) {
        f32 min = FLT_MAX;
        for (i = 0; i < 4; i++) {
            if (!(u8)Player_IsEnabled(i)) {
                continue;
            }
            if ((u8)fn_8022D75C(i)) {
                continue;
            }
            if ((u8)fn_8022F478(i)) {
                continue;
            }
            s32 owner = *(s32*)(p + 4);
            s32 cur = GetPlayerRoom(i);
            if (cur != owner) {
                continue;
            }
            f32 d = Enemy_PlayerDistSqXY(this_, i, p + 0xc);
            if (d < min) {
                min = d;
                best = i;
            }
        }
    }
    if (*(s32*)(p + 0x248) == 2) {
        if (best < 0) {
            *(s32*)(p + 0x250) = RandomInt(0x3d) + 0x28;
            *(f32*)(p + 0x258) = lbl_8053F9F4;
            *(s32*)(p + 0x2a8) = -1;
            *(u8*)(p + 0x2ac) = 0;
            *(s32*)(p + 0x24c) = 0;
            *(s32*)(p + 0x248) = 0;
        } else if (*(u8*)(p + 0x2ac) == 0) {
            if (*(s32*)(p + 0x2a8) != best) {
                *(s32*)(p + 0x2a8) = best;
                *(u8*)(p + 0x2ac) = 0x5a;
            }
        } else {
            *(u8*)(p + 0x2ac) = *(u8*)(p + 0x2ac) - 1;
        }
    } else if (best >= 0) {
        *(s32*)(p + 0x2a8) = best;
        *(u8*)(p + 0x2ac) = 0x5a;
        *(f32*)(p + 0x258) = lbl_8053F9F8;
        *(s32*)(p + 0x24c) = 0;
        *(s32*)(p + 0x248) = 2;
    } else {
        *(u8*)(p + 0x2ac) = 0;
    }
}

extern "C" void fn_8020C878(void* this_) {
    char* p = (char*)this_;
    ItemBase_Init(this_);
    if (*(u32*)(p + 0x90) & 1) {
        *(u32*)(p + 0x230) |= 0x2000;
    }
    *(s32*)(p + 0xb0) = 0x31101;
    if (*(s32*)(p + 0x98) == 3) {
        if (fn_801CF144(this_)) {
            *(s32*)(p + 0x98) = fn_801CF720(this_, 3);
        }
    }
    *(s16*)(p + 0x2ae) = DirectionToAngle(*(s32*)(p + 0x98));
    *(u8*)(p + 0x194) = 1;
    *(s32*)(p + 0x248) = 0;
    *(s32*)(p + 0x24c) = 0;
    s32 v = RandomInt(0x3d) + 0x28;
    f32 f = lbl_8053F9F4;
    *(s32*)(p + 0x250) = v;
    *(f32*)(p + 0x254) = f;
    *(f32*)(p + 0x258) = f;
    AnmSeqCtrl_SetSequenceTable(p + 0x270, (void*)&lbl_8053A178, 1);
    AnmSeqCtrl_SetSeq(p + 0x270, 0, 2, 0);
    fn_801D1D60(p + 0x270);
    if (*(u32*)(p + 0x230) & 0x2000) {
        if (((ZaslVObj*)this_)->v19(*(s32*)(p + 4), p + 0xc)) {
            detach__5ActorFv(this_);
        } else {
            s32 n = *(s32*)(p + 4);
            u8* base = GetAreaManager();
            f32* pf;
            if (n < 8) {
                pf = (f32*)(base + 0xcc);
            } else {
                pf = (f32*)(base + 0xdc);
            }
            JGeometry::TBox2<f32> box(*(f32*)(p + 0x80) + *(f32*)(p + 0xc), *(f32*)(p + 0x84) + *(f32*)(p + 0x10),
                                      *(f32*)(p + 0x88) + *(f32*)(p + 0xc), *(f32*)(p + 0x8c) + *(f32*)(p + 0x10));
            bool bVar1 = false;
            if (box.i.x >= pf[0] && box.i.y >= pf[1] && box.f.x < pf[2] && box.f.y < pf[3]) {
                bVar1 = true;
            }
            if (!bVar1) {
                detach__5ActorFv(this_);
            }
        }
    }
}

extern "C" void* fn_8020CA34(void* this_) {
    fn_801D0F40(this_);
    *(void**)this_ = lbl_804A5F40;
    *(s32*)((char*)this_ + 0x2a8) = -1;
    *(u8*)((char*)this_ + 0x2ac) = 0;
    *(s16*)((char*)this_ + 0x2ae) = 0;
    return this_;
}

#include "JSystem/JAudio/JASFakeMatchFSA.h"
#include "JSystem/JMath/JMath.h"
#include "sdk/stl/float.h"
