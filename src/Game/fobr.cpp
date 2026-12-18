// TU 0x8020b354-0x8020c0a8 (actor FOBR).
// Function bodies from EverydaySimpleDev/FSA-Decomp (CC0), commit 09725c3.
#include "types.h"
#include "JSystem/JGeometry/Vec.h"
struct JMathSinCos { f32 first; f32 second; };
extern "C" const JMathSinCos sincosTable___5JMath[];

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

class FobrResMgr {
public:
    virtual void e0();
    virtual void e1();
    virtual void e2();
    virtual void e3();
    virtual u32 load(u32 a, void* b);
};

extern "C" void fn_801F06F0(u8* this_, void* lbl, s32 idx, void* args, u32 mask, f32 a, f32 b);
extern "C" void fn_801EF830(s32 idx, f32* pos, void* args, u32 mask, void* lbl, u32 p6, u8* p7);
extern "C" void fn_802F86CC(void* mgr, f32* pos, void* name, u32 id, void* args, f32 a, f32 b);
extern char lbl_8046A384[];
extern void* lbl_8053AB10;
extern "C" void* GetActorPool();
extern "C" s32 fn_801F82CC(void* mgr, u8* this_, u8 kind, f32 radius);
extern "C" void* ActorPool_GetByHandle(void* mgr, s32 id);
extern "C" u8 fn_801CC8E4(void* actor);
extern "C" const f32 lbl_8053F9D4;
extern "C" const f32 lbl_8053F9D8;
extern "C" void* fn_802D6A9C();
struct FobrVec { f32 x, y, z; };

// ---- Fobr_ctor_8020BE40.cpp ----
extern "C" void __construct_array(void* ptr, void* ctor, void* dtor, u32 size, u32 n);
extern "C" void* fn_801D0F40(void* this_);
extern void* lbl_804A5E98[];

extern "C" void __dt__5ActorFv(void* this_, int flag);
extern "C" void __dl__FPv(void* this_);
extern void* lbl_804A4808[];
extern void* lbl_8049CC34[];
extern "C" u32 fn_801F37AC(void*, u32, void*, u32, u32, u32);
extern "C" void* fn_8020B354(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        char* p = (char*)this_;
        *(void**)p = lbl_804A5E98;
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

extern "C" void fn_8020B3E4(void* this_, u32 index, u32 value, void* pos, u32 buf) {
    if ((u8)fn_801F37AC(this_, value, pos, 0, buf, index)) {
        *(u32*)((char*)this_ + 0x230) &= ~0x80;
    }
}

extern "C" void fn_801F0E34(void* this_, u32 id, s32 c);
extern "C" const f32 lbl_8053F9B8;
extern "C" const f32 lbl_8053F9BC;
extern "C" const f32 lbl_8053F9C0;
extern "C" const f32 lbl_8053F9C4;
static inline f32 fobrSin(s16 angle) { return sincosTable___5JMath[(u16)angle >> 5].first; }
static inline f32 fobrCos(s16 angle) { return sincosTable___5JMath[(u16)angle >> 5].second; }

static inline void fobrSetBox(f32* box, f32 left, f32 top, f32 right, f32 bottom) {
    box[0] = left;
    box[1] = top;
    box[2] = right;
    box[3] = bottom;
}

static inline void fobrSetVelocity(FobrVec* vel, s16 angle, f32 speed, f32 z) {
    vel->x = fobrSin(angle) * speed;
    vel->y = fobrCos(angle) * speed;
    vel->z = z;
}

#pragma opt_propagation off
extern "C" void fn_8020B434(u8* this_) {
    if (*(s32*)(this_ + 0x248) == 1) {
        fn_801F0E34(this_, 0x400d8, 0);
        f32 a;
        f32 s;
        f32 b;
        f32 sn;
        f32 cs;
        s32 idx;
        const JMathSinCos* tbl;
        a = lbl_8053F9B8;
        tbl = sincosTable___5JMath;
        b = lbl_8053F9BC;
        *(f32*)(this_ + 0x60) = a;
        *(f32*)(this_ + 0x64) = a;
        *(f32*)(this_ + 0x68) = b;
        *(f32*)(this_ + 0x6c) = b;
        *(f32*)(this_ + 0x70) = *(f32*)(this_ + 0x60);
        *(f32*)(this_ + 0x74) = *(f32*)(this_ + 0x64);
        *(f32*)(this_ + 0x78) = *(f32*)(this_ + 0x68);
        *(f32*)(this_ + 0x7c) = *(f32*)(this_ + 0x6c);
        idx = (((*(u16*)(this_ + 0x94) & 3) << 14) - 0x6000) >> 5 & 0x7ff;
        sn = tbl[idx].first;
        cs = tbl[idx].second;
        s = lbl_8053F9C0;
        sn = sn * s;
        cs = s * cs;
        *(f32*)(this_ + 0x3c) = sn;
        *(f32*)(this_ + 0x40) = cs;
        *(f32*)(this_ + 0x44) = lbl_8053F9C4;
        *(u32*)(this_ + 0x24c) = 0;
        *(u32*)(this_ + 0x248) = 2;
    }
}
#pragma opt_propagation reset
extern "C" const f32 lbl_8053F9C8;
extern "C" const f32 lbl_8053F9CC;
extern "C" void fn_8020B500(u8* param_1) {
    if (*(s32*)(param_1 + 0x248) != 0) {
        return;
    }
    *(f32*)(param_1 + 0x60) = lbl_8053F9C8;
    *(f32*)(param_1 + 0x64) = lbl_8053F9C8;
    *(f32*)(param_1 + 0x68) = lbl_8053F9CC;
    *(f32*)(param_1 + 0x6c) = lbl_8053F9CC;
    *(f32*)(param_1 + 0x70) = *(f32*)(param_1 + 0x60);
    *(f32*)(param_1 + 0x74) = *(f32*)(param_1 + 0x64);
    *(f32*)(param_1 + 0x78) = *(f32*)(param_1 + 0x68);
    *(f32*)(param_1 + 0x7c) = *(f32*)(param_1 + 0x6c);
    *(s32*)(param_1 + 0x24c) = 0;
    *(s32*)(param_1 + 0x248) = 1;
}

extern void* lbl_8053AAF8;
extern "C" void fn_8020B558(u8* this_) {
    if (*(s32*)(this_ + 0x248) != 0) {
        FobrArgs args;
        args.f10.w = -1;
        args.f14.w = -1;
        for (u8 i = 0; i < 0x10; i++) {
            args.order[i] = i;
        }
        args.f10.w = -1;
        args.f14.w = 0;
        args.ptr = 0;
        args.b1c = 0;
        args.b1d = 0;
        args.b1e = 0;
        args.b1f = 1;
        args.b20 = 1;
        args.b21 = 0;
        args.b22 = 0;
        args.b23 = 0;
        args.b24 = 0;
        args.b25 = 0;
        args.b26 = 1;
        args.w28 = 3;
        args.b2c = 1;
        args.b2d = 0;
        args.b2e = 0;
        args.x30 = -1;
        args.x34 = 0;
        args.x38 = 2;
        args.b1c = 0;
        args.b1d = 0;
        s32 iVar6 = *(s32*)(this_ + 0x280) + 0x2bf;
        if ((*(u32*)(this_ + 0x230) & 0x80) == 0) {
            fn_801F06F0(this_, lbl_8046A384, iVar6, &args, 7, lbl_8053F9B8, lbl_8053F9B8);
        } else {
            if (*(u32*)(this_ + 0x138) == 0) {
                fn_801EF830(*(s32*)(this_ + 4), (f32*)(this_ + 0xc), &args, 7, lbl_8046A384, iVar6, 0);
            }
            if (*(s32*)(this_ + 4) < 8) {
                FobrResMgr* m = (FobrResMgr*)*(void**)((u8*)lbl_8053AAF8 + 0xa4);
                void* name = (void*)m->load(0x534F4220, lbl_8046A384);
                fn_802F86CC(*(void**)((u8*)lbl_8053AB10 + 0x20), (f32*)(this_ + 0xc), name, iVar6, &args, lbl_8053F9B8, lbl_8053F9B8);
            }
        }
    }
}

extern "C" void* GetActorPool();
extern "C" void* ActorPool_GetByHandle(void* mgr, s32 idx);
extern "C" void fn_802075D8(void*, u16);
extern "C" void v07__5ActorFv(void*);
extern "C" void fn_8020B74C(u8* this_) {
    void* actor = ActorPool_GetByHandle(GetActorPool(), *(s32*)(this_ + 0x2A8));
    if (actor != 0) {
        fn_802075D8(actor, *(u16*)(this_ + 0x94));
    }
    v07__5ActorFv(this_);
}

extern "C" void* fn_802D6A9C();
extern "C" void fn_8030C210(void* mgr, f32* pos);
extern "C" const f32 lbl_8053F9D0;
#pragma gen_fsel on
extern "C" void fn_8020B798(u8* param_1) {
    if (*(s32*)(param_1 + 0x248) != 0) {
        s32 room = *(s32*)(param_1 + 0x4);
        u8* base = (u8*)fn_802D6A9C();
        f32* box;
        if (room < 8) {
            box = (f32*)(base + 0xcc);
        } else {
            box = (f32*)(base + 0xdc);
        }
        f32 vec[3];
        f32 y = *(f32*)(param_1 + 0x10) - *(f32*)(param_1 + 0x14);
        vec[0] = *(f32*)(param_1 + 0xc);
        vec[1] = y;
        vec[2] = lbl_8053F9C4;
        f32 t = lbl_8053F9D0 + box[1];
        vec[1] = t >= y ? t : y;
        fn_8030C210(*(void**)((u8*)lbl_8053AB10 + 0x24), vec);
    }
}
#pragma gen_fsel off
extern "C" void fn_8020B838(u8* this_) {
    *(u32*)(this_ + 0x230) |= 0x80;
}

extern "C" s32 fn_801F285C(void*, u32, void*, u32, s32);
extern "C" void* GetPlayerPosition(s32);
extern "C" s32 fn_8023B6CC(s32);
extern "C" void fn_80207830(void*, u16, s32, s32, void*, u32);
extern "C" s32 fn_8020B848(u8* this_) {
    u32 out;
    if (*(f32*)(this_ + 0x68) - *(f32*)(this_ + 0x60) > 0.0f &&
        *(f32*)(this_ + 0x6C) - *(f32*)(this_ + 0x64) > 0.0f) {
        s32 player = fn_801F285C(this_, 0, &out, 1, -1);
        if (player >= 0) {
            void* actor = ActorPool_GetByHandle(GetActorPool(), *(s32*)(this_ + 0x2A8));
            if (actor != 0) {
                fn_80207830(actor, *(u16*)(this_ + 0x94), player, fn_8023B6CC(player), GetPlayerPosition(player), out);
            }
        }
    }
    return 0;
}

extern "C" s32 fn_8020B918(u8* this_) {
    if (*(f32*)(this_ + 0x68) - *(f32*)(this_ + 0x60) > 0.0f &&
        *(f32*)(this_ + 0x6C) - *(f32*)(this_ + 0x64) > 0.0f) {
        s32 room;
        s32 id = fn_801F82CC(GetActorPool(), this_, *(u8*)(this_ + 0x195), lbl_8053F9D4);
        if (id >= 0 && id != *(s32*)(this_ + 0x198)) {
            void* actor = ActorPool_GetByHandle(GetActorPool(), id);
            if (actor != 0) {
                room = *(s32*)(this_ + 0x4);
                u8* base = (u8*)fn_802D6A9C() + 0x10000;
                if ((base + room)[0x31df] == 0 && *(f32*)(this_ + 0x14) > lbl_8053F9D8 &&
                    fn_801CC8E4(actor)) {
                } else {
                    void* target = ActorPool_GetByHandle(GetActorPool(), *(s32*)(this_ + 0x2A8));
                    if (target != 0) {
                        JGeometry::TVec3<f32> d(*(JGeometry::TVec3<f32>*)(this_ + 0xc));
                        d -= *(JGeometry::TVec3<f32>*)((u8*)actor + 0x3c);
                        fn_80207830(target, *(u16*)(this_ + 0x94), *(s32*)((u8*)actor + 0x110), *(s32*)((u8*)actor + 0x118), &d, *(u32*)((u8*)actor + 0x168));
                    }
                    *(u8*)((u8*)actor + 0x164) = 1;
                }
            }
        }
    }
    return 0;
}

extern "C" void fn_801F317C(void*, void*);
extern "C" s32 fn_8023AE34(void*, s32, void*);
extern "C" s32 fn_8023AC74(void*, s32, void*);
extern "C" s32 fn_8023AD54(void*, s32, void*);
extern "C" u8 fn_801CC820(s32, FobrVec*);
extern "C" u8 fn_801CC538(s32, void*, FobrVec*, s32);
extern "C" void fn_801CC640(s32, s32, FobrVec*);
extern "C" s32 fn_8020BA58(u8* p) {
    if (*(f32*)(p + 0x78) - *(f32*)(p + 0x70) <= lbl_8053F9C4 ||
        *(f32*)(p + 0x7C) - *(f32*)(p + 0x74) <= lbl_8053F9C4) {
        return 0;
    }
    s32 idx;
    u32 info[2];
    JGeometry::TVec3f alt;
    JGeometry::TVec3f off;
    u32 box[4];
    off.set(lbl_8053F9C4, lbl_8053F9C4, lbl_8053F9C4);
    u8 useOff = 0;
    u8 isC = 0;
    fn_801F317C(p, box);
    idx = fn_8023AE34(box, *(s32*)(p + 0x4), info);
    if (idx >= 0) {
        useOff = fn_801CC820(idx, (FobrVec*)&off);
    } else if ((idx = fn_8023AC74(box, *(s32*)(p + 0x4), info)) >= 0) {
        isC = fn_801CC538(idx, info, (FobrVec*)&alt, 0);
    } else if ((idx = fn_8023AD54(box, *(s32*)(p + 0x4), info)) >= 0) {
        fn_801CC640(idx, 0, (FobrVec*)&off);
    }
    s32 r = 0;
    if (idx >= 0) {
        r = 1;
        void* actor = ActorPool_GetByHandle(GetActorPool(), *(s32*)(p + 0x2A8));
        if (actor != 0) {
            JGeometry::TVec3f d(*(JGeometry::TVec3f*)GetPlayerPosition(idx));
            u32 mode = 0;
            if (isC) {
                d.set(alt);
            } else {
                d.set(*(JGeometry::TVec3f*)(p + 0xc) - off);
                if (useOff) {
                    mode = 3;
                }
            }
            fn_80207830(actor, *(u16*)(p + 0x94), idx, 4, &d, mode);
        }
    }
    return r;
}

extern "C" void fn_8020BC2C() {
}

extern "C" u32 fn_801F37AC(void*, u32, void*, u32, u32, u32);
extern "C" void* fn_802D6A9C();
extern "C" const f32 lbl_8053F9D4;
extern "C" void fn_8020BC30(void* this_) {
    char* p = (char*)this_;
    switch (*(s32*)(p + 0x248)) {
    case 2: {
        s32 kind = *(s32*)(p + 0x4);
        char* record = (char*)fn_802D6A9C();
        f32* r = (f32*)((kind < 8) ? (record + 0xcc) : (record + 0xdc));
        if (*(f32*)(p + 0xc) < r[0] - lbl_8053F9D4 || *(f32*)(p + 0x10) < r[1] - lbl_8053F9D4 ||
            *(f32*)(p + 0xc) > lbl_8053F9D4 + r[2] || *(f32*)(p + 0x10) > lbl_8053F9D4 + r[3]) {
            *(u8*)(p + 0x11c) = 0;
        }
        break;
    }
    case 1:
        break;
    }
}

extern "C" void fn_8020BCE4(char* this_) {
    *(f32*)(this_ + 0xc) = *(f32*)(this_ + 0x24);
    *(f32*)(this_ + 0x10) = *(f32*)(this_ + 0x28);
    *(f32*)(this_ + 0x14) = *(f32*)(this_ + 0x2c);
}

extern "C" void fn_801D0ED0(void* this_);
extern "C" void fn_801D2608(void* p, void* tbl, s32 n);
extern "C" void fn_801D22DC(void* p, s32 a, s32 b, s32 c);
extern "C" void* fn_802D6A9C(void);
extern "C" const f32 lbl_8053F9DC;
extern char lbl_8053A170[8];
extern "C" void fn_8020BD00(void* this_) {
    char* p = (char*)this_;
    s32 kind;
    char* record;
    f32* r;
    f32 sumX;
    f32 sumY;
    f32 k;

    fn_801D0ED0(this_);
    *(f32*)(p + 0x60) = lbl_8053F9B8;
    *(f32*)(p + 0x64) = lbl_8053F9B8;
    *(f32*)(p + 0x68) = lbl_8053F9BC;
    *(f32*)(p + 0x6c) = lbl_8053F9BC;
    *(f32*)(p + 0x70) = *(f32*)(p + 0x60);
    *(f32*)(p + 0x74) = *(f32*)(p + 0x64);
    *(f32*)(p + 0x78) = *(f32*)(p + 0x68);
    *(f32*)(p + 0x7c) = *(f32*)(p + 0x6c);
    *(f32*)(p + 0x80) = lbl_8053F9B8;
    *(f32*)(p + 0x84) = lbl_8053F9B8;
    *(f32*)(p + 0x88) = lbl_8053F9BC;
    *(f32*)(p + 0x8c) = lbl_8053F9BC;
    *(s32*)(p + 0xb0) = 0x50003;
    *(s32*)(p + 0x98) = 2;
    *(u32*)(p + 0x230) |= 0x80;
    *(u8*)(p + 0x194) = 1;
    *(s32*)(p + 0x2a8) = *(s32*)(p + 0x90);
    *(s32*)(p + 0x248) = 0;
    *(s32*)(p + 0x24c) = 0;
    *(s32*)(p + 0x250) = -1;
    *(f32*)(p + 0x254) = lbl_8053F9C4;
    *(f32*)(p + 0x258) = lbl_8053F9C4;
    fn_801D2608(p + 0x270, lbl_8053A170, 1);
    fn_801D22DC(p + 0x270, 0, 2, 0);
    kind = *(s32*)(p + 0x4);
    record = (char*)fn_802D6A9C();
    r = (f32*)((kind < 8) ? (record + 0xcc) : (record + 0xdc));
    k = lbl_8053F9DC;
    sumX = r[0] + r[2];
    sumY = r[1] + r[3];
    *(f32*)(p + 0xc) = k * sumX;
    *(f32*)(p + 0x10) = k * sumY;
    *(f32*)(p + 0x14) = lbl_8053F9C4;
}

extern "C" void* fn_8020BE40(void* this_) {
    fn_801D0F40(this_);
    *(void**)this_ = lbl_804A5E98;
    *(s32*)((char*)this_ + 0x2a8) = -1;
    return this_;
}

#include "JSystem/JAudio/JASFakeMatchFSA.h"
#include "Game/ItemBase.h"
