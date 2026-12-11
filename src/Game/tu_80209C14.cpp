#include "Game/ItemBase.h"

extern "C" void* fn_801D0F40(void* this_);
extern "C" void* fn_801F856C();
extern "C" void* fn_801F666C(void* mgr, s32 idx);
extern "C" void fn_802075D8(void*, u16);
extern "C" void v07__5ActorFv(void*);
extern "C" u32 fn_801F37AC(void*, u32, void*, u32, u32, u32);
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JMath/JMath.h"
#include "JSystem/JGeometry/Box.h"
#include "Game/SinitPoolChain.h"
static inline void setFobrVelocity(u8* p, const f32 x, const f32 y, const f32 z) {
    *(f32*)(p + 0x2b4) = x;
    *(f32*)(p + 0x2b8) = y;
    *(f32*)(p + 0x2bc) = z;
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
extern "C" f32 lbl_8053EFB8;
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
extern "C" void fn_801D22DC(u8* p, s32 a, s32 b, s32 c);
extern "C" void fn_801D22A0(u8* p, s32 a, s32 b);
extern "C" void fn_801F0E34(u8* p, s32 a, s32 b);
extern "C" s32 fn_801D05F8(u8* p, u8* pos, f32 f);
extern "C" s32 fn_801D0280(u8* p);
extern "C" s32 fn_801CD664(s32 a);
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
    if ((u8)fn_801F37AC(this_, value, pos, 0, buf, index)) {
        this_->m230 &= ~0x80;
    }
}

extern "C" void fn_80209CF4(u8* this_, const JGeometry::TVec2<f32>* pos) {
    if ((*(volatile u32*)(this_ + 0x230) & 0x2000) != 0) {
        return;
    }
    *(u32*)(this_ + 0x230) |= 0x8000;
    *(JGeometry::TVec2<f32>*)(this_ + 0x2C8) = *pos;
}

extern "C" void fn_80209D20(u8* this_, u32 value, u8 flag) {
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
extern "C" char lbl_8046A354[];
extern "C" u8* lbl_8053AAF8;
extern "C" u8* lbl_8053AB10;
extern "C" void fn_801F06F0(void* this_, const char* name, s32 id, DrawRec* rec, s32 p5, f32 a, f32 b);
extern "C" void fn_801EF830(s32 room, void* pos, DrawRec* rec, s32 a, char* name, s32 id, s32 e);
extern "C" void fn_802F86CC(void* mgr, void* pos, void* res, s32 id, f32 sx, f32 sy, DrawRec* rec);
extern "C" void fn_80209D54(u8* this_) {
    if (JMathInlineVEC::PSVECSquareMag((const Vec*)(this_ + 0x54)) <= lbl_8053F960 * *(f32*)__float_epsilon) {
        return;
    }

    DrawRec rec;
    rec.b1c = 0;
    rec.b1d = 0;
    f32 mtx[3][4];
    mtx[0][3] = lbl_8053F964;
    mtx[1][3] = lbl_8053F964;
    mtx[2][3] = lbl_8053F964;
    mtx[0][0] = *(f32*)(this_ + 0x54);
    mtx[0][1] = lbl_8053F964;
    mtx[0][2] = lbl_8053F964;
    mtx[1][0] = lbl_8053F964;
    mtx[1][1] = *(f32*)(this_ + 0x58);
    mtx[1][2] = lbl_8053F964;
    mtx[2][0] = lbl_8053F964;
    mtx[2][1] = lbl_8053F964;
    mtx[2][2] = *(f32*)(this_ + 0x5c);
    rec.w18 = mtx;

    s32 id = *(s32*)(this_ + 0x280) + 0x2c9;
    if ((*(u32*)(this_ + 0x230) & 0x80) == 0) {
        fn_801F06F0(this_, lbl_8046A354, id, &rec, 7, lbl_8053F968, lbl_8053F968);
    } else {
        if (*(u32*)(this_ + 0x138) == 0) {
            fn_801EF830(*(s32*)(this_ + 4), this_ + 0xc, &rec, 7, lbl_8046A354, id, 0);
        }
        if (*(s32*)(this_ + 4) < 8) {
            void* res = (*(ItemResMgr**)(lbl_8053AAF8 + 0xa4))->getRes('SOB ', lbl_8046A354);
            fn_802F86CC(*(void**)(lbl_8053AB10 + 0x20), this_ + 0xc, res, id, lbl_8053F968, lbl_8053F968, &rec);
        }
    }
}

extern "C" void fn_80209FBC(u8* this_) {
    void* actor = fn_801F666C(fn_801F856C(), *(s32*)(this_ + 0x2A8));
    if (actor != 0) {
        fn_802075D8(actor, *(u16*)(this_ + 0x94));
    }
    v07__5ActorFv(this_);
}

extern "C" void* fn_801F856C();
extern "C" void* fn_801F666C(void* mgr, s32 idx);
extern "C" void fn_802075D8(void*, u16);
extern "C" void v07__5ActorFv(void*);
extern "C" u32 fn_801F2DB4(void*, u32, u32, void*);
extern "C" void fn_8020A008(ItemBase* this_) {
    this_->m230 |= 0x80;
}

extern "C" s32 fn_801F285C(void*, u32, void*, u32, s32);
extern "C" void* fn_8023E724(s32);
extern "C" s32 fn_8023B6CC(s32);
extern "C" void fn_80207830(void*, u16, s32, s32, void*, u32);
extern "C" s32 fn_8020A018(u8* this_) {
    u32 out;
    if (*(f32*)(this_ + 0x68) - *(f32*)(this_ + 0x60) > 0.0f &&
        *(f32*)(this_ + 0x6C) - *(f32*)(this_ + 0x64) > 0.0f) {
        s32 player = fn_801F285C(this_, 0, &out, 1, -1);
        if (player >= 0) {
            void* actor = fn_801F666C(fn_801F856C(), *(s32*)(this_ + 0x2A8));
            if (actor != 0) {
                fn_80207830(actor, *(u16*)(this_ + 0x94), player, fn_8023B6CC(player), fn_8023E724(player), out);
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
void fn_801F317C(char* this_, u8* buf);
s32 fn_8023AE34(u8* buf, u32 id, f32* pos);
s32 fn_8023AA18(u8* buf, u32 id, f32* pos);
s32 fn_8023AC74(u8* buf, u32 id, f32* pos);
s32 fn_8023AD54(u8* buf, u32 id, f32* pos);
u8 fn_801CC820(s32 id, f32* v);
void fn_801CC538(s32 id, f32* pos, f32* buf, s32* out);
void fn_801CC640(s32 id, s32* out, f32* v);
u8 fn_801EAC20(char* this_, s32 id);
u8 fn_801EAC54(char* this_, s32 id);
void fn_801CB538(u32 id, f32* p, s32 a, s32 b);
extern "C" void fn_801F317C(char* this_, u8* buf);
extern "C" s32 fn_8023AE34(u8* buf, u32 id, f32* pos);
extern "C" s32 fn_8023AA18(u8* buf, u32 id, f32* pos);
extern "C" s32 fn_8023AC74(u8* buf, u32 id, f32* pos);
extern "C" s32 fn_8023AD54(u8* buf, u32 id, f32* pos);
extern "C" u8 fn_801CC820(s32 id, f32* v);
extern "C" void fn_801CC538(s32 id, f32* pos, f32* buf, s32* out);
extern "C" void fn_801CC640(s32 id, s32* out, f32* v);
extern "C" u8 fn_801EAC20(char* this_, s32 id);
extern "C" u8 fn_801EAC54(char* this_, s32 id);
extern "C" void fn_801CB538(u32 id, f32* p, s32 a, s32 b);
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

    fn_801F317C(this_, bufC);
    id = fn_8023AE34(bufC, *(u32*)(this_ + 0x4), pos);
    if (id >= 0) {
        hit = fn_801CC820(id, 0);
    } else {
        id = fn_8023AA18(bufC, *(u32*)(this_ + 0x4), pos);
        if (id >= 0) {
            wall = 1;
        } else {
            id = fn_8023AC74(bufC, *(u32*)(this_ + 0x4), pos);
            if (id >= 0) {
                fn_801CC538(id, pos, 0, &n);
            } else {
                id = fn_8023AD54(bufC, *(u32*)(this_ + 0x4), pos);
                if (id >= 0) {
                    fn_801CC640(id, &n, 0);
                }
            }
        }
    }
    r = 0;
    if (id >= 0) {
        if (wall) {
            if (fn_801EAC20(this_ + 0x1dc, id)) {
                r = 1;
            }
        } else if (hit || (n >= 0 && fn_801EAC54(this_ + 0x1dc, n))) {
            r = 1;
        }
        if (r) {
            p3[0] = pos[0];
            p3[1] = pos[1];
            p3[2] = lbl_8053F96C;
            fn_801CB538(*(u32*)(this_ + 0x4), p3, 0, 0);
        }
    }
    return r;
}

extern "C" void fn_8020A2C0(void* this_) {
    char* p = (char*)this_;
    switch (*(s32*)(p + 0x248)) {
    case 3:
        *(f32*)(p + 0x44) += lbl_8053F970 * lbl_8053EFB8;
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
        *(f32*)(p + 0x44) += lbl_8053EFB8;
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
extern "C" u8 fn_801D21F0(void* p);
extern "C" u8 fn_801D217C(void* p);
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
        if (*(s32*)(this_ + 0x24c) > 1 && fn_801D21F0(this_ + 0x270)) {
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
        if (*(s32*)(this_ + 0x24c) > 1 && fn_801D21F0(this_ + 0x270)) {
            switch (*(s32*)(this_ + 0x278)) {
            case 1:
                fn_801D22DC(this_ + 0x270, 2, 0, 0);
                break;
            case 2:
                fn_801D22DC(this_ + 0x270, 3, 0, 0);
                break;
            case 3:
                fn_8020AA78(this_, 2);
                break;
            }
        }
        break;
    case 2:
        if (*(s32*)(this_ + 0x24c) > 1 && fn_801D21F0(this_ + 0x270)) {
            void* actor = fn_801F666C(fn_801F856C(), *(s32*)(this_ + 0x2a8));
            if (actor != 0) {
                fn_80207ECC(actor);
            }
            fn_8020AA78(this_, 7);
        }
        break;
    case 3:
        if (*(s32*)(this_ + 0x24c) > 1 && fn_801D21F0(this_ + 0x270)) {
            fn_8020AA78(this_, 4);
        }
        break;
    case 4:
        if (*(s32*)(this_ + 0x24c) > 1 && fn_801D21F0(this_ + 0x270)) {
            fn_8020AA78(this_, 5);
        }
        break;
    case 5:
        if (*(s32*)(this_ + 0x24c) > 1 && fn_801D21F0(this_ + 0x270)) {
            switch (*(s32*)(this_ + 0x278)) {
            case 1:
                fn_801D22DC(this_ + 0x270, 2, 0, 0);
                break;
            case 2:
                fn_801D22DC(this_ + 0x270, 3, 0, 0);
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
                    void* actor = fn_801F666C(fn_801F856C(), *(s32*)(this_ + 0x2a8));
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
        if (*(s32*)(this_ + 0x278) == 5 && fn_801D217C(this_ + 0x270)) {
            if (*(u32*)(this_ + 0x230) & 0x4000) {
                fn_8020AA78(this_, 7);
            } else if (*(u32*)(this_ + 0x230) & 0x8000) {
                fn_8020AA78(this_, 9);
            }
        }
        break;
    case 7:
        if (*(s32*)(this_ + 0x24c) > 1 && fn_801D21F0(this_ + 0x270)) {
            switch (*(s32*)(this_ + 0x278)) {
            case 1:
                fn_801D22DC(this_ + 0x270, 2, 0, 0);
                fn_801F0E34(this_, 0x50036, 0);
                break;
            case 2:
                fn_801D22DC(this_ + 0x270, 3, 0, 0);
                break;
            case 3:
                fn_801D22DC(this_ + 0x270, 4, 0, 0);
                break;
            case 4:
                *(u8*)(this_ + 0x2b1) = *(u8*)(this_ + 0x2b1) - 1;
                if (*(u8*)(this_ + 0x2b1) == 0) {
                    void* actor = fn_801F666C(fn_801F856C(), *(s32*)(this_ + 0x2a8));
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
                    fn_801D22DC(this_ + 0x270, 1, 0, 0);
                }
                break;
            }
        }
        break;
    case 8:
        if (*(s32*)(this_ + 0x24c) > 1 && fn_801D21F0(this_ + 0x270)) {
            switch (*(s32*)(this_ + 0x278)) {
            case 1:
                fn_801D22DC(this_ + 0x270, 2, 0, 0);
                fn_801F0E34(this_, 0x50036, 0);
                break;
            case 2:
                fn_801D22DC(this_ + 0x270, 3, 0, 0);
                break;
            case 3:
                fn_801D22DC(this_ + 0x270, 4, 0, 0);
                break;
            case 4:
                *(u8*)(this_ + 0x2b1) = *(u8*)(this_ + 0x2b1) - 1;
                if (*(u8*)(this_ + 0x2b1) == 0) {
                    fn_8020AA78(this_, 0xb);
                } else {
                    fn_801D22DC(this_ + 0x270, 1, 0, 0);
                }
                break;
            }
        }
        break;
    case 9:
        if (*(s32*)(this_ + 0x24c) > 1 && fn_801D21F0(this_ + 0x270)) {
            switch (*(s32*)(this_ + 0x278)) {
            case 1:
                fn_801D22DC(this_ + 0x270, 6, 0, 0);
                fn_801F0E34(this_, 0x50039, 0);
                break;
            case 6:
                fn_801D22DC(this_ + 0x270, 3, 0, 0);
                break;
            case 3:
                fn_8020AA78(this_, 0xa);
                break;
            }
        }
        break;
    case 10:
        if (*(s32*)(this_ + 0x24c) > 1 && fn_801D21F0(this_ + 0x270)) {
            void* actor = fn_801F666C(fn_801F856C(), *(s32*)(this_ + 0x2a8));
            if (actor != 0) {
                fn_80207E24(actor);
            }
            fn_8020AA78(this_, 6);
        }
        break;
    case 11:
        if (*(s32*)(this_ + 0x24c) > 1 && fn_801D21F0(this_ + 0x270)) {
            fn_8020AA78(this_, 0xc);
        }
        break;
    case 12:
        if (*(s32*)(this_ + 0x24c) >= 0xc) {
            void* actor = fn_801F666C(fn_801F856C(), *(s32*)(this_ + 0x2a8));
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

#pragma opt_propagation on
extern "C" void fn_8020AA78(u8* this_, s32 state) {
    s16 ang;
    u32 idx;
    f32 horizontal, vertical, gravity;

    if (*(u32*)(this_ + 0x230) & 0x2000) {
        switch (state) {
        case 8: case 11: case 12: break;
        default: return;
        }
    }
    switch (state) {
    case 0:
    case 3:
    case 12:
        break;
    case 1: {
        fn_801D22DC(this_ + 0x270, 1, 0, 0);
        f32 zero = lbl_8053F964;
        *(f32*)(this_ + 0x2b4) = zero;
        *(f32*)(this_ + 0x2b8) = zero;
        *(f32*)(this_ + 0x2bc) = zero;
        break;
    }
    case 2:
        fn_801D22DC(this_ + 0x270, 4, 0, 0);
        break;
    case 4:
        fn_801D22DC(this_ + 0x270, 8, 0, 0);
        break;
    case 5: {
        fn_801D22DC(this_ + 0x270, 1, 0, 0);
        {
        f32 x = lbl_8053F988 * *(f32*)(this_ + 0x2c0);
        f32 y = lbl_8053F988 * *(f32*)(this_ + 0x2c4);
        f32 z = lbl_8053F98C * (lbl_8053F990 * -lbl_8053EFB8);
        *(f32*)(this_ + 0x2b4) = x;
        *(f32*)(this_ + 0x2b8) = y;
        *(f32*)(this_ + 0x2bc) = z;
        }
        break;
    }
    case 6:
        fn_801D22A0(this_ + 0x270, 5, 2);
        break;
    case 7: {
        *(u32*)(this_ + 0x230) &= ~0x4000;
        *(s32*)(this_ + 0x98) = *(s32*)(this_ + 0x2ac);
        fn_801D22DC(this_ + 0x270, 1, 0, 0);
        f32 zero = lbl_8053F964;
        *(f32*)(this_ + 0x2b4) = zero;
        *(f32*)(this_ + 0x2b8) = zero;
        switch (*(s32*)(this_ + 0x98)) {
        case 0:
            *(f32*)(this_ + 0x2b4) = lbl_8053F994;
            *(f32*)(this_ + 0x2b8) = zero;
            break;
        case 1:
            *(f32*)(this_ + 0x2b4) = lbl_8053F998;
            *(f32*)(this_ + 0x2b8) = zero;
            break;
        case 2:
            *(f32*)(this_ + 0x2b4) = zero;
            *(f32*)(this_ + 0x2b8) = lbl_8053F994;
            break;
        case 3:
            *(f32*)(this_ + 0x2b4) = zero;
            *(f32*)(this_ + 0x2b8) = lbl_8053F998;
            break;
        }
        *(f32*)(this_ + 0x2bc) = lbl_8053F98C * (lbl_8053F990 * -lbl_8053EFB8);
        *(u8*)(this_ + 0x2b1) = *(u8*)(this_ + 0x2b0);
        if (*(u8*)(this_ + 0x2b1) < 1) {
            *(u8*)(this_ + 0x2b1) = 1;
        }
        break;
    }
    case 8:
        *(u32*)(this_ + 0x230) &= ~0x2000;
        fn_801D22DC(this_ + 0x270, 1, 0, 0);
        {
        s32 target = fn_801D05F8(this_, this_ + 0xC, lbl_8053F964);
        if (target >= 0) {
            ang = ((s16 (*)(u8*, s32))fn_801D0280)(this_, target) - 0x8000;
        } else {
            ang = fn_801CD664(0x10000);
        }
        }
        idx = (u16)ang >> 5;
        {
        f32 x = lbl_8053F99C * JMath::sincosTable_.sinShort(ang);
        f32 y = lbl_8053F99C * JMath::sincosTable_.cosShort(ang);
        f32 z = lbl_8053F98C * (lbl_8053F990 * -lbl_8053EFB8);
        *(f32*)(this_ + 0x2b4) = x;
        *(f32*)(this_ + 0x2b8) = y;
        *(f32*)(this_ + 0x2bc) = z;
        }
        *(u8*)(this_ + 0x2b1) = 3;
        break;
    case 9: {
        *(u32*)(this_ + 0x230) &= ~0x8000;
        fn_801D22DC(this_ + 0x270, 1, 0, 0);
        {
        f32 x = lbl_8053F9A0 * (*(f32*)(this_ + 0x2c8) - *(f32*)(this_ + 0xC));
        f32 y = lbl_8053F9A0 * (*(f32*)(this_ + 0x2cc) - *(f32*)(this_ + 0x10));
        f32 z = lbl_8053F98C * (lbl_8053F9A4 * -lbl_8053EFB8);
        *(f32*)(this_ + 0x2b4) = x;
        *(f32*)(this_ + 0x2b8) = y;
        *(f32*)(this_ + 0x2bc) = z;
        }
        break;
    }
    case 10:
        fn_801D22DC(this_ + 0x270, 4, 0, 0);
        break;
    case 11: {
        fn_801D22DC(this_ + 0x270, 9, 0, 0);
        fn_801F0E34(this_, 0x50038, 0);
        f32 low = lbl_8053F968;
        f32 high = lbl_8053F9A8;
        *(f32*)(this_ + 0x60) = low;
        *(f32*)(this_ + 0x64) = low;
        *(f32*)(this_ + 0x68) = high;
        *(f32*)(this_ + 0x6C) = high;
        *(f32*)(this_ + 0x70) = *(f32*)(this_ + 0x60);
        *(f32*)(this_ + 0x74) = *(f32*)(this_ + 0x64);
        *(f32*)(this_ + 0x78) = *(f32*)(this_ + 0x68);
        *(f32*)(this_ + 0x7C) = *(f32*)(this_ + 0x6C);
        break;
    }
    }
    *(s32*)(this_ + 0x24C) = 0;
    *(s32*)(this_ + 0x248) = state;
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

void fn_8020B130(void) {}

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

extern "C" void fn_801D0ED0(u8* this_);
extern "C" void fn_801D2608(u8* p, void* data, s32 n);
extern "C" void fn_801D22DC(u8* p, s32 a, s32 b, s32 c);
extern "C" void fn_801F0E34(u8* p, s32 a, s32 b);
extern "C" s32 fn_801D05F8(u8* p, u8* pos, f32 f);
extern "C" s32 fn_801D0280(u8* p);
extern "C" s32 fn_801CD664(s32 a);
extern "C" u8 lbl_804A5D38[];
extern "C" u8 sincosTable___5JMath[];
extern "C" void fn_8020AE50(u8* this_) {
    s16 ang;
    s32 idx;
    void* actor;
    f32 k;
    u8* tbl;
    fn_801D0ED0(this_);
    *(f32*)(this_ + 0x60) = 1.0f;
    *(f32*)(this_ + 0x64) = 1.0f;
    *(f32*)(this_ + 0x68) = -1.0f;
    *(f32*)(this_ + 0x6C) = -1.0f;
    *(f32*)(this_ + 0x70) = *(f32*)(this_ + 0x60);
    *(f32*)(this_ + 0x74) = *(f32*)(this_ + 0x64);
    *(f32*)(this_ + 0x78) = *(f32*)(this_ + 0x68);
    *(f32*)(this_ + 0x7C) = *(f32*)(this_ + 0x6C);
    *(f32*)(this_ + 0x80) = 1.0f;
    *(f32*)(this_ + 0x84) = 1.0f;
    *(f32*)(this_ + 0x88) = -1.0f;
    *(f32*)(this_ + 0x8C) = -1.0f;
    *(s32*)(this_ + 0xB0) = 0x50303;
    *(s32*)(this_ + 0x98) = 2;
    *(u32*)(this_ + 0x230) |= 0x80;
    *(u8*)(this_ + 0x194) = 1;
    *(s32*)(this_ + 0x2A8) = *(s32*)(this_ + 0x90);
    actor = fn_801F666C(fn_801F856C(), *(s32*)(this_ + 0x2A8));
    fn_801D2608(this_ + 0x270, lbl_804A5D38, 10);
    switch (*(s32*)((u8*)actor + 0x340)) {
    case 0:
        *(s32*)(this_ + 0x248) = 6;
        fn_801D22DC(this_ + 0x270, 5, 2, 0);
        *(f32*)(this_ + 0x60) = -8.0f;
        *(f32*)(this_ + 0x64) = -8.0f;
        *(f32*)(this_ + 0x68) = 8.0f;
        *(f32*)(this_ + 0x6C) = 8.0f;
        *(f32*)(this_ + 0x70) = *(f32*)(this_ + 0x60);
        *(f32*)(this_ + 0x74) = *(f32*)(this_ + 0x64);
        *(f32*)(this_ + 0x78) = *(f32*)(this_ + 0x68);
        *(f32*)(this_ + 0x7C) = *(f32*)(this_ + 0x6C);
        break;
    case 1:
    case 2:
        *(s32*)(this_ + 0x248) = 0;
        fn_801D22DC(this_ + 0x270, 0, 0, 0);
        fn_801F0E34(this_, 0x50037, 0);
        break;
    case 3:
        *(s32*)(this_ + 0x248) = 3;
        fn_801D22DC(this_ + 0x270, 7, 0, 0);
        fn_801F0E34(this_, 0x50037, 0);
        if (fn_801D05F8(this_, this_ + 0xC, 0.0f) >= 0) {
            ang = fn_801D0280(this_) - 0x8000;
        } else {
            ang = fn_801CD664(0x10000);
        }
        k = -0.2f;
        idx = ((s32)ang >> 2) & 0x3FF8;
        tbl = (u8*)sincosTable___5JMath;
        *(f32*)(this_ + 0x2BC) = 0.5f * (50.0f * (0.3f * -k));
        *(f32*)(this_ + 0x2B4) = *(f32*)(tbl + idx) * 1.5f;
        *(f32*)(this_ + 0x2B8) = *(f32*)(tbl + idx + 4) * 1.5f;
        *(f32*)(this_ + 0x3C) = *(f32*)(this_ + 0x2B4);
        *(f32*)(this_ + 0x40) = *(f32*)(this_ + 0x2B8);
        *(f32*)(this_ + 0x44) = *(f32*)(this_ + 0x2BC);
        break;
    }
    *(s32*)(this_ + 0x24C) = 0;
    *(s32*)(this_ + 0x250) = -1;
    *(f32*)(this_ + 0x254) = 0.0f;
    *(f32*)(this_ + 0x258) = 0.0f;
}
