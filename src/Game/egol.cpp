// Functions imported from EverydaySimpleDev/FSA-Decomp (CC0).
// TU 801AFB38-801B0A00 (EGOL). Remaining functions are not yet decompiled.
#include "types.h"
#include "JSystem/JGeometry/Vec.h"
#include "Game/ItemBase.h"

// from src/Game/fn_801AFB38_dtor.cpp
extern "C" void __dt__5ActorFv(void* this_, int flag);
extern "C" void __dl__FPv(void* this_);
extern void* lbl_804A3548[];

extern "C" void* fn_801AFB38(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        *(void**)this_ = lbl_804A3548;
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

struct EgolRandom {
    u32 seed;
    f32 get_ufloat_1() {
        union { f32 f; u32 s; } out;
        seed = seed * 0x19660d + 0x3c6ef35f;
        out.s = (seed >> 9) | 0x3f800000;
        return out.f - 1.0f;
    }
};
struct EgolGame { u8 pad[0xb4]; EgolRandom rnd; };
extern EgolGame* lbl_8053AAF8;

extern "C" void fn_801B0654(char* this_) {
    if (*(s32*)(this_ + 0x254) == *(s32*)(this_ + 0x108)) {
        return;
    }
    *(s32*)(this_ + 0x254) = *(s32*)(this_ + 0x108);
    if (*(s32*)(this_ + 0x258) > 0) {
        (*(s32*)(this_ + 0x258))--;
    }
    if (*(s32*)(this_ + 0x258) <= 0) {
        *(u32*)(this_ + 0xb0) = 0;
    }
    *(s32*)(this_ + 0x234) = 0;
    *(s32*)(this_ + 0x244) = 0;
    *(s32*)(this_ + 0x250) = *(s32*)(this_ + 0x98) + 0x10;
    EgolGame* g = lbl_8053AAF8;
    *(s32*)(this_ + 0x23c) = (s32)(60.0f * g->rnd.get_ufloat_1()) + 0x3c;
    *(s32*)(this_ + 0x230) = 0;
}

// EGOL init (vtable slot 1)
extern "C" void fn_801B0710(char* this_) {
    *(f32*)(this_ + 0x60) = -12.0f;
    *(f32*)(this_ + 0x64) = -22.0f;
    *(f32*)(this_ + 0x68) = 12.0f;
    *(f32*)(this_ + 0x6c) = 2.0f;
    *(f32*)(this_ + 0x80) = -12.0f;
    *(f32*)(this_ + 0x84) = -22.0f;
    *(f32*)(this_ + 0x88) = 12.0f;
    *(f32*)(this_ + 0x8c) = 8.0f;
    *(f32*)(this_ + 0x70) = -16.0f;
    *(f32*)(this_ + 0x74) = -24.0f;
    *(f32*)(this_ + 0x78) = 16.0f;
    *(f32*)(this_ + 0x7c) = 6.0f;
    *(s32*)(this_ + 0x244) = 0;
    *(s32*)(this_ + 0x248) = 0;
    *(s32*)(this_ + 0x24c) = 0;
    *(s32*)(this_ + 0x234) = 0;
    *(s32*)(this_ + 0x238) = 0;
    *(s32*)(this_ + 0x23c) = 0;
    *(s32*)(this_ + 0x240) = 0;
    *(s32*)(this_ + 0xb8) = 1;
    *(s32*)(this_ + 0x98) = 2;
    *(s32*)(this_ + 0x250) = 0x12;
    *(s32*)(this_ + 0xbc) = 4;
    *(f32*)(this_ + 0x264) = 0.0f;
    *(f32*)(this_ + 0x260) = 0.0f;
    *(f32*)(this_ + 0x25c) = 0.0f;
    *(f32*)(this_ + 0x44) = 0.0f;
    *(f32*)(this_ + 0x40) = 0.0f;
    *(f32*)(this_ + 0x3c) = 0.0f;
    *(s32*)(this_ + 0x108) = 0x3ef;
    *(s32*)(this_ + 0x258) = 2;
    *(s32*)(this_ + 0x254) = *(s32*)(this_ + 0x108);
    *(s32*)(this_ + 0x230) = 0;
}

struct EgolResMgr {
    virtual void v00(); virtual void v01(); virtual void v02();
    virtual void v03();
    virtual void* getRes(u32 type, const char* name);
};
extern "C" void fn_801EFD34(void* this_, void* res, void* data, s32 mode, f32 a, f32 b, f32 c);
extern const char* lbl_804A34F8[];
extern const f32 lbl_8053E888;
extern const f32 lbl_8053E88C;
extern const f32 lbl_8053E890;
extern const f32 lbl_8053E894;

extern "C" void fn_801AFB98(char* this_) {
    DrawRec rec;
    f32 mtx[3][4];
    f32 sx = 1.0f;
    if (*(s32*)(this_ + 0x98) == 0) {
        sx = -1.0f;
    }
    mtx[0][0] = sx;
    mtx[0][1] = 0.0f;
    mtx[0][2] = 0.0f;
    mtx[1][0] = 0.0f;
    mtx[1][1] = 1.0f;
    mtx[1][2] = 0.0f;
    mtx[2][0] = 0.0f;
    mtx[2][1] = 0.0f;
    mtx[2][2] = 1.0f;
    mtx[0][3] = 0.0f;
    mtx[1][3] = 0.0f;
    mtx[2][3] = 0.0f;
    rec.w18 = mtx;
    void* res = ((EgolResMgr*)*(void**)((char*)lbl_8053AAF8 + 0xa4))->getRes('TIMG', lbl_804A34F8[*(s32*)(this_ + 0x250)]);
    fn_801EFD34(this_, res, &rec, 3, 0.0f, -9.0f, 0.0f);
}

struct EgolActorVt {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
};

static inline f32 egolLerp(f32 a, f32 b, f32 t) {
    return t * (a - b) + b;
}

extern "C" int fn_801F3D94(char* this_, s32 flag);
extern "C" u8 fn_801F2618(char* this_, s32 a, s32 b);
extern "C" void fn_801EF510(char* this_);
extern "C" void fn_801F71A4(void* vec, f32 a, f32 b, f32 c);
extern "C" int fn_801F285C(char* this_, s32 a, s32 b, s32 c, s32 idx);
extern "C" u8 fn_80237948(s32 idx, f32* pt);
extern "C" void SpawnParticleEffect(s32 room, void* pos, f32 scale, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
extern "C" void fn_801F0E34(char* this_, u32 id, s32 mode);
extern "C" void fn_801F2B7C(char* this_, s32 a, s32 b, s32 c);
extern "C" void fn_801EEC98(char* this_, s32 res, s32 a, s32* out0, s32* out1, s32 b, s32 c, s32 d, s32 e);
extern "C" const f32 lbl_8053E888;
extern "C" const f32 lbl_8053E890;
extern "C" const f32 lbl_8053E898;
extern const f32 lbl_8053E89C;
extern const f32 lbl_8053E898;
extern const f32 lbl_8053E8A0;
extern const f32 lbl_8053E8A4;
extern const f32 lbl_8053E8A8;
extern const f32 lbl_8053E8AC;
extern const f32 lbl_8053E8B0;
extern const f32 lbl_8053E8B4;
extern const f32 lbl_8053E8B8;
extern const f32 lbl_8053E8BC;
extern "C" void fn_801AFD54(char* this_) {
    s32 i;
    s32 idx;
    f32 fv;
    f32 pt[2];
    u8 hit;
    f32 x, y, z;

    idx = -1;
    if (fn_801F3D94(this_, 1) != 0) {
        fn_801F2618(this_, 0, 0);
        return;
    }
    if (*(s32*)(this_ + 0x108) < 0x3e8) {
        ((EgolActorVt*)this_)->v07();
        *(s32*)(this_ + 0xb0) = 0;
        return;
    }
    fn_801EF510(this_);
    fn_801F71A4(this_ + 0x3c, *(f32*)(this_ + 0x25c), lbl_8053E898, lbl_8053E888);
    fn_801F71A4(this_ + 0x40, *(f32*)(this_ + 0x260), lbl_8053E898, lbl_8053E888);
    *(JGeometry::TVec3<f32>*)(this_ + 0xc) += *(JGeometry::TVec3<f32>*)(this_ + 0x3c);
    for (i = 0; i < 4; i++) {
        s32 r = fn_801F285C(this_, 0, 0, 0, i);
        if (r < 0) {
            continue;
        }
        {
            f32 k;
            f32 x0 = *(f32*)(this_ + 0x60);
            f32 y0 = *(f32*)(this_ + 0x64);
            f32 x1 = *(f32*)(this_ + 0x68);
            f32 y1 = *(f32*)(this_ + 0x6c);
            x0 += *(f32*)(this_ + 0xc);
            x1 += *(f32*)(this_ + 0xc);
            y0 += *(f32*)(this_ + 0x10);
            y1 += *(f32*)(this_ + 0x10);
            k = lbl_8053E89C;
            pt[0] = k * (x0 - x1) + x1;
            pt[1] = k * (y0 - y1) + y1;
        }
        if (fn_80237948(r, pt) == 0) {
            continue;
        }
        SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0xc, lbl_8053E888, 0x117, 0, 1, 0, 0, 1);
        SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0xc, lbl_8053E888, 0x118, 0, 1, 0, 0, 1);
        fn_801F0E34(this_, 0x400d1, 0);
    }
    fn_801F2B7C(this_, -100, -1, 1);
    ((void (*)(char*, s32, s32, s32*, f32*, s32, s32, s32))fn_801EEC98)(this_, *(s32*)(this_ + 0x198), 0, &idx, &fv, 0, 0, 0);
    hit = fn_801F2618(this_, 0, 0);
    switch (*(s32*)(this_ + 0x230)) {
    case 0:
        *(f32*)(this_ + 0x264) = lbl_8053E890;
        *(f32*)(this_ + 0x260) = lbl_8053E890;
        *(f32*)(this_ + 0x25c) = lbl_8053E890;
        *(f32*)(this_ + 0x44) = lbl_8053E890;
        *(f32*)(this_ + 0x40) = lbl_8053E890;
        *(f32*)(this_ + 0x3c) = lbl_8053E890;
        *(u32*)(this_ + 0xb0) = 0xa040004;
        *(s32*)(this_ + 0x98) = 2;
        *(s32*)(this_ + 0x250) = *(s32*)(this_ + 0x98) << 2;
        *(s32*)(this_ + 0x234) = 12;
        *(s32*)(this_ + 0xbc) = 4;
        *(s32*)(this_ + 0x230) = 1;
    case 1:
        if (*(s32*)(this_ + 0x234) == 0) {
            *(s32*)(this_ + 0x250) = *(s32*)(this_ + 0x98) + 0x10;
        }
        if (*(s32*)(this_ + 0x23c) != 0) {
            break;
        }
        if (idx < 0) {
            break;
        }
        if (fv > lbl_8053E8A0) {
            break;
        }
        *(s32*)(this_ + 0x244) = 0;
        *(s32*)(this_ + 0x248) = 0;
        *(s32*)(this_ + 0x234) = 0;
        *(s32*)(this_ + 0x230) = 2;
    case 2:
        if (*(s32*)(this_ + 0x234) != 0) {
            break;
        }
        if (*(s32*)(this_ + 0x244) == 0) {
            *(s32*)(this_ + 0x250) = *(s32*)(this_ + 0x98) << 2;
        } else {
            *(s32*)(this_ + 0x250) = *(s32*)(this_ + 0x98) + 0x10;
            (*(s32*)(this_ + 0x248))++;
            if (*(s32*)(this_ + 0x248) > 2) {
                *(s32*)(this_ + 0x250) = *(s32*)(this_ + 0x98) << 2;
                *(s32*)(this_ + 0x230) = 3;
                break;
            }
        }
        *(s32*)(this_ + 0x234) = 12;
        (*(s32*)(this_ + 0x244))++;
        *(s32*)(this_ + 0x244) &= 1;
        break;
    case 3:
        (*(s32*)(this_ + 0x24c))++;
        if (*(s32*)(this_ + 0x24c) > 0x1e) {
            *(s32*)(this_ + 0x244) = 0;
            *(s32*)(this_ + 0x234) = 0;
            *(s32*)(this_ + 0x24c) = 0;
            *(s32*)(this_ + 0x23c) = (s32)(lbl_8053E8A4 * lbl_8053AAF8->rnd.get_ufloat_1()) + 0x8c;
            *(s32*)(this_ + 0x230) = 4;
        }
        break;
    case 4:
        if (*(s32*)(this_ + 0x240) == 0 && idx >= 0) {
            if (*(s32*)(this_ + 0x98) != idx) {
                *(s32*)(this_ + 0x234) = 0;
                *(s32*)(this_ + 0x244) = 0;
            }
            *(s32*)(this_ + 0x98) = idx;
        }
        *(f32*)(this_ + 0x44) = lbl_8053E890;
        *(f32*)(this_ + 0x40) = lbl_8053E890;
        *(f32*)(this_ + 0x3c) = lbl_8053E890;
        switch (*(s32*)(this_ + 0x98)) {
        case 0:
            *(f32*)(this_ + 0x25c) = lbl_8053E8A8;
            *(f32*)(this_ + 0x260) = lbl_8053E890;
            *(f32*)(this_ + 0x264) = lbl_8053E890;
            break;
        case 1:
            *(f32*)(this_ + 0x25c) = lbl_8053E8AC;
            *(f32*)(this_ + 0x260) = lbl_8053E890;
            *(f32*)(this_ + 0x264) = lbl_8053E890;
            break;
        case 2:
            *(f32*)(this_ + 0x25c) = lbl_8053E890;
            *(f32*)(this_ + 0x260) = lbl_8053E8A8;
            *(f32*)(this_ + 0x264) = lbl_8053E890;
            break;
        case 3:
            *(f32*)(this_ + 0x25c) = lbl_8053E890;
            *(f32*)(this_ + 0x260) = lbl_8053E8AC;
            *(f32*)(this_ + 0x264) = lbl_8053E890;
            break;
        }
        *(u32*)(this_ + 0xb0) = 0xa040010;
        *(s32*)(this_ + 0xbc) = 3;
        *(s32*)(this_ + 0x238) = (s32)(lbl_8053E8B0 * lbl_8053AAF8->rnd.get_ufloat_1()) + 0x14;
        *(s32*)(this_ + 0x230) = 5;
    case 5:
        if (hit) {
            *(s32*)(this_ + 0x98) ^= 2;
            if (lbl_8053AAF8->rnd.get_ufloat_1() < lbl_8053E89C) {
                *(s32*)(this_ + 0x98) ^= 1;
            }
            x = *(f32*)(this_ + 0xc);
            y = *(f32*)(this_ + 0x10);
            z = *(f32*)(this_ + 0x14);
            *(f32*)(this_ + 0x44) = lbl_8053E890;
            *(f32*)(this_ + 0x40) = lbl_8053E890;
            *(f32*)(this_ + 0x3c) = lbl_8053E890;
            switch (*(s32*)(this_ + 0x98)) {
            case 0:
                *(f32*)(this_ + 0x25c) = lbl_8053E8B4;
                *(f32*)(this_ + 0x260) = lbl_8053E890;
                *(f32*)(this_ + 0x264) = lbl_8053E890;
                break;
            case 1:
                *(f32*)(this_ + 0x25c) = lbl_8053E8B8;
                *(f32*)(this_ + 0x260) = lbl_8053E890;
                *(f32*)(this_ + 0x264) = lbl_8053E890;
                break;
            case 2:
                *(f32*)(this_ + 0x25c) = lbl_8053E890;
                *(f32*)(this_ + 0x260) = lbl_8053E8B4;
                *(f32*)(this_ + 0x264) = lbl_8053E890;
                break;
            case 3:
                *(f32*)(this_ + 0x25c) = lbl_8053E890;
                *(f32*)(this_ + 0x260) = lbl_8053E8B8;
                *(f32*)(this_ + 0x264) = lbl_8053E890;
                break;
            }
            *(JGeometry::TVec3<f32>*)(this_ + 0xc) += *(JGeometry::TVec3<f32>*)(this_ + 0x25c);
            if (fn_801F2618(this_, 0, 0)) {
                *(s32*)(this_ + 0x98) ^= 1;
            }
            *(f32*)(this_ + 0xc) = x;
            *(f32*)(this_ + 0x10) = y;
            *(f32*)(this_ + 0x14) = z;
            *(f32*)(this_ + 0x264) = lbl_8053E890;
            *(f32*)(this_ + 0x260) = lbl_8053E890;
            *(f32*)(this_ + 0x25c) = lbl_8053E890;
            *(f32*)(this_ + 0x44) = lbl_8053E890;
            *(f32*)(this_ + 0x40) = lbl_8053E890;
            *(f32*)(this_ + 0x3c) = lbl_8053E890;
            *(s32*)(this_ + 0x240) = (s32)(lbl_8053E8B0 * lbl_8053AAF8->rnd.get_ufloat_1()) + 0x14;
            *(s32*)(this_ + 0x234) = 0;
            *(f32*)(this_ + 0x44) = lbl_8053E890;
            *(f32*)(this_ + 0x40) = lbl_8053E890;
            *(f32*)(this_ + 0x3c) = lbl_8053E890;
            switch (*(s32*)(this_ + 0x98)) {
            case 0:
                *(f32*)(this_ + 0x25c) = lbl_8053E8A8;
                *(f32*)(this_ + 0x260) = lbl_8053E890;
                *(f32*)(this_ + 0x264) = lbl_8053E890;
                break;
            case 1:
                *(f32*)(this_ + 0x25c) = lbl_8053E8AC;
                *(f32*)(this_ + 0x260) = lbl_8053E890;
                *(f32*)(this_ + 0x264) = lbl_8053E890;
                break;
            case 2:
                *(f32*)(this_ + 0x25c) = lbl_8053E890;
                *(f32*)(this_ + 0x260) = lbl_8053E8A8;
                *(f32*)(this_ + 0x264) = lbl_8053E890;
                break;
            case 3:
                *(f32*)(this_ + 0x25c) = lbl_8053E890;
                *(f32*)(this_ + 0x260) = lbl_8053E8AC;
                *(f32*)(this_ + 0x264) = lbl_8053E890;
                break;
            }
        } else if (*(s32*)(this_ + 0x23c) == 0) {
            *(s32*)(this_ + 0x234) = 0;
            *(s32*)(this_ + 0x244) = 0;
            *(s32*)(this_ + 0x250) = *(s32*)(this_ + 0x98) + 0x10;
            EgolGame* g = lbl_8053AAF8;
            *(s32*)(this_ + 0x23c) = (s32)(lbl_8053E8BC * g->rnd.get_ufloat_1()) + 0x3c;
            *(s32*)(this_ + 0x230) = 0;
        } else {
            if (*(s32*)(this_ + 0x234) == 0) {
                *(s32*)(this_ + 0x250) = (*(s32*)(this_ + 0x98) << 2) + *(s32*)(this_ + 0x244);
                *(s32*)(this_ + 0x234) = 6;
                (*(s32*)(this_ + 0x244))++;
                *(s32*)(this_ + 0x244) &= 3;
                if (*(s32*)(this_ + 0x244) & 1) {
                    fn_801F0E34(this_, 0x5007c, 0);
                }
            }
            if (*(s32*)(this_ + 0x238) == 0) {
                *(s32*)(this_ + 0x230) = 4;
            }
        }
        break;
    }
    for (i = 0; i < 4; i++) {
        if (*(s32*)(this_ + i * 4 + 0x234) > 0) {
            (*(s32*)(this_ + i * 4 + 0x234))--;
        }
    }
}

#ifdef EGOL_MOVED
extern "C" void fn_801B0654(char* this_) {
    if (*(s32*)(this_ + 0x254) == *(s32*)(this_ + 0x108)) {
        return;
    }
    *(s32*)(this_ + 0x254) = *(s32*)(this_ + 0x108);
    if (*(s32*)(this_ + 0x258) > 0) {
        (*(s32*)(this_ + 0x258))--;
    }
    if (*(s32*)(this_ + 0x258) <= 0) {
        *(u32*)(this_ + 0xb0) = 0;
    }
    *(s32*)(this_ + 0x234) = 0;
    *(s32*)(this_ + 0x244) = 0;
    *(s32*)(this_ + 0x250) = *(s32*)(this_ + 0x98) + 0x10;
    EgolGame* g = lbl_8053AAF8;
    *(s32*)(this_ + 0x23c) = (s32)(60.0f * g->rnd.get_ufloat_1()) + 0x3c;
    *(s32*)(this_ + 0x230) = 0;
}

// EGOL init (vtable slot 1)
extern "C" void fn_801B0710(char* this_) {
    *(f32*)(this_ + 0x60) = -12.0f;
    *(f32*)(this_ + 0x64) = -22.0f;
    *(f32*)(this_ + 0x68) = 12.0f;
    *(f32*)(this_ + 0x6c) = 2.0f;
    *(f32*)(this_ + 0x80) = -12.0f;
    *(f32*)(this_ + 0x84) = -22.0f;
    *(f32*)(this_ + 0x88) = 12.0f;
    *(f32*)(this_ + 0x8c) = 8.0f;
    *(f32*)(this_ + 0x70) = -16.0f;
    *(f32*)(this_ + 0x74) = -24.0f;
    *(f32*)(this_ + 0x78) = 16.0f;
    *(f32*)(this_ + 0x7c) = 6.0f;
    *(s32*)(this_ + 0x244) = 0;
    *(s32*)(this_ + 0x248) = 0;
    *(s32*)(this_ + 0x24c) = 0;
    *(s32*)(this_ + 0x234) = 0;
    *(s32*)(this_ + 0x238) = 0;
    *(s32*)(this_ + 0x23c) = 0;
    *(s32*)(this_ + 0x240) = 0;
    *(s32*)(this_ + 0xb8) = 1;
    *(s32*)(this_ + 0x98) = 2;
    *(s32*)(this_ + 0x250) = 0x12;
    *(s32*)(this_ + 0xbc) = 4;
    *(f32*)(this_ + 0x264) = 0.0f;
    *(f32*)(this_ + 0x260) = 0.0f;
    *(f32*)(this_ + 0x25c) = 0.0f;
    *(f32*)(this_ + 0x44) = 0.0f;
    *(f32*)(this_ + 0x40) = 0.0f;
    *(f32*)(this_ + 0x3c) = 0.0f;
    *(s32*)(this_ + 0x108) = 0x3ef;
    *(s32*)(this_ + 0x258) = 2;
    *(s32*)(this_ + 0x254) = *(s32*)(this_ + 0x108);
    *(s32*)(this_ + 0x230) = 0;
}
#endif

#include "JSystem/JAudio/JASFakeMatchFSA.h"
