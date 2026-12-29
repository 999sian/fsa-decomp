#include "Game/RegionalOffsets.h"
#include "types.h"
#include "JSystem/ResTIMG.h"
#include "JSystem/JGeometry/Util.h"
#include "JSystem/JMath/JMath.h"
#include "JSystem/JGeometry/Vec.h"

struct Actor {
    virtual ~Actor();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10(u32 a, u32 b);
    virtual u8 v11();
};

struct ResMgrView {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void* getRes(u32 type, u32 name);
};

extern "C" u8 sincosTable___5JMath[];
extern "C" f32 lbl_805400A0;
extern "C" f32 lbl_805400A4;
extern "C" u32 lbl_804A6F48[];
extern "C" char* gGameContext;
extern "C" char* gGraphicsMgr;
extern "C" void* fn_802F745C(void* a, void* b, void* c, void* d);


extern "C" char lbl_804A6F6C[];
extern "C" void __dt__5ActorFv(Actor*, s32);
extern "C" Actor* fn_80255F4C(Actor* p, s16 n) {
    if (p) {
        *(void**)p = lbl_804A6F6C;
        __dt__5ActorFv(p, 0);
        if (n > 0) operator delete(p);
    }
    return p;
}

#include "Game/ItemBase.h"
static inline void shapeRotMtx(f32 m[3][4], s16 rx, s16 ry, s16 rz, const f32 scale) {
    f32 cz;
    f32 cy;
    f32 sz;
    f32 sy;
    f32 sx;
    f32 cx;
    sx = JMASinShort(rx);
    sy = JMASinShort(ry);
    sz = JMASinShort(rz);
    cx = JMACosShort(rx);
    cy = JMACosShort(ry);
    cz = JMACosShort(rz);
    f32 cxcz = cx * cz;
    f32 sxsy = sx * sy;
    f32 cxsz = cx * sz;
    f32 sxcz = sx * cz;
    m[0][0] = scale * (cy * cz);
    m[1][0] = scale * (cy * sz);
    m[2][0] = scale * -sy;
    m[0][1] = scale * (sxsy * cz - cxsz);
    m[1][1] = scale * (sxsy * sz + cxcz);
    m[2][1] = scale * (sx * cy);
    m[0][2] = scale * (cxcz * sy + sx * sz);
    m[1][2] = scale * (cxsz * sy - sxcz);
    m[2][2] = scale * (cx * cy);
}
extern "C" void fn_80255FAC(Actor* param_1) {
    u8* p = (u8*)param_1;
    DrawRec rec;
    f32 mtx[3][4];
    mtx[0][3] = 0.0f;
    mtx[1][3] = 0.0f;
    mtx[2][3] = 0.0f;
    shapeRotMtx(mtx, 0, *(s16*)(p + 0x238), 0, 1.0f);
    rec.w18 = mtx;
    rec.b21 = 1;
    rec.b1d = -2;
    u32 name = lbl_804A6F48[*(u32*)(p + 0x90) & 0x7f];
    if (*(s32*)(p + 0x4) < 8) {
        void* tex = (*(ResMgrView**)(gGameContext + GAME_UI_ARCHIVE))->getRes('TIMG', name);
        fn_802F745C(*(void**)(gGraphicsMgr + 0x20), p + 0xc, tex, &rec);
    }
}

extern "C" void fn_80256410(Actor* param_1);
extern "C" s32 fn_802565BC(Actor* a, s32 arg);
extern "C" void Player_ApplyPlatformMove(s32 player, const JGeometry::TVec3<f32>& v);
extern "C" JGeometry::TVec3<f32>* GetPlayerPosition(s32 player);
extern "C" void Player_AddDisplacement(s32 player, const JGeometry::TVec3<f32>& v);
extern "C" f32 lbl_805400A8;
extern "C" f64 __psq_l(const void* ptr, s32 offset, s32 w, s32 i);
extern "C" void __psq_st(f64 v, void* ptr, s32 offset, s32 w, s32 i);

static inline void mp_zfirst_direct(Actor* a, int count) {
    u8* p = (u8*)a;
    for (int i = 0; i < count; i++) {
        if ((u8)fn_802565BC(a, i) != 0) {
            if ((*(u32*)(p + 0x90) >> 27) == 0 || a->v11() == 1) {
                Player_ApplyPlatformMove(i, *(JGeometry::TVec3<f32>*)(p + 0xc) - *(JGeometry::TVec3<f32>*)(p + 0x18));
                if ((*(s32*)(p + 0x90) & 0x7f) < 6) {
                    JGeometry::TVec3<f32> v;
                    JGeometry::TVec3<f32> v2;
                    v = *(JGeometry::TVec3<f32>*)(p + 0xc) - *GetPlayerPosition(i);
                    v.z = 0.0f;
                    f32 angle = JMath::atanTable_.atan2_(v.y, v.x);
                    angle *= 10430.378f;
                    s32 ang = (s32)angle;
                    f32 len = ((JGeometry::TVec2<f32>*)&v)->length();
                    ang -= 0x40;
                    const f32* trig = (const f32*)&JMath::sincosTable_.mTable[(u16)ang >> 5];
                    const f32 cosine = trig[1];
                    const f32 sine = trig[0];
                    v2.x = len * cosine;
                    v2.y = len * sine;
                    v2.z = 0.0f;
                    JGeometry::TVec3<f32> tmp;
                    tmp.z = v2.z;
                    __psq_st(__psq_l(&v2, 0, 0, 0), &tmp, 0, 0, 0);
                    tmp -= v;
                    JGeometry::TVec3<f32> ret;
                    ret.z = tmp.z;
                    __psq_st(__psq_l(&tmp, 0, 0, 0), &ret, 0, 0, 0);
                    Player_AddDisplacement(i, ret);
                }
            }
        }
    }
}

static inline void mp_xyfirst_direct(Actor* a, int count) {
    u8* p = (u8*)a;
    for (int i = 0; i < count; i++) {
        if ((u8)fn_802565BC(a, i) != 0) {
            if ((*(u32*)(p + 0x90) >> 27) == 0 || a->v11() == 1) {
                Player_ApplyPlatformMove(i, *(JGeometry::TVec3<f32>*)(p + 0xc) - *(JGeometry::TVec3<f32>*)(p + 0x18));
                if ((*(s32*)(p + 0x90) & 0x7f) < 6) {
                    JGeometry::TVec3<f32> v;
                    JGeometry::TVec3<f32> v2;
                    v = *(JGeometry::TVec3<f32>*)(p + 0xc) - *GetPlayerPosition(i);
                    v.z = 0.0f;
                    f32 angle = JMath::atanTable_.atan2_(v.y, v.x);
                    angle *= 10430.378f;
                    s32 ang = (s32)angle;
                    f32 len = ((JGeometry::TVec2<f32>*)&v)->length();
                    ang -= 0x40;
                    const f32* trig = (const f32*)&JMath::sincosTable_.mTable[(u16)ang >> 5];
                    const f32 cosine = trig[1];
                    const f32 sine = trig[0];
                    v2.x = len * cosine;
                    v2.y = len * sine;
                    v2.z = 0.0f;
                    JGeometry::TVec3<f32> tmp;
                    __psq_st(__psq_l(&v2, 0, 0, 0), &tmp, 0, 0, 0);
                    tmp.z = v2.z;
                    tmp -= v;
                    JGeometry::TVec3<f32> ret;
                    __psq_st(__psq_l(&tmp, 0, 0, 0), &ret, 0, 0, 0);
                    ret.z = tmp.z;
                    Player_AddDisplacement(i, ret);
                }
            }
        }
    }
}

static inline void mp_zfirst_only_tmp(Actor* a, int count) {
    u8* p = (u8*)a;
    for (int i = 0; i < count; i++) {
        if ((u8)fn_802565BC(a, i) != 0) {
            if ((*(u32*)(p + 0x90) >> 27) == 0 || a->v11() == 1) {
                Player_ApplyPlatformMove(i, *(JGeometry::TVec3<f32>*)(p + 0xc) - *(JGeometry::TVec3<f32>*)(p + 0x18));
                if ((*(s32*)(p + 0x90) & 0x7f) < 6) {
                    JGeometry::TVec3<f32> v;
                    JGeometry::TVec3<f32> v2;
                    v = *(JGeometry::TVec3<f32>*)(p + 0xc) - *GetPlayerPosition(i);
                    v.z = 0.0f;
                    f32 angle = JMath::atanTable_.atan2_(v.y, v.x);
                    angle *= 10430.378f;
                    s32 ang = (s32)angle;
                    f32 len = ((JGeometry::TVec2<f32>*)&v)->length();
                    ang -= 0x40;
                    const f32* trig = (const f32*)&JMath::sincosTable_.mTable[(u16)ang >> 5];
                    const f32 cosine = trig[1];
                    const f32 sine = trig[0];
                    v2.x = len * cosine;
                    v2.y = len * sine;
                    v2.z = 0.0f;
                    JGeometry::TVec3<f32> tmp;
                    tmp.z = v2.z;
                    __psq_st(__psq_l(&v2, 0, 0, 0), &tmp, 0, 0, 0);
                    tmp -= v;
                    JGeometry::TVec3<f32> ret(tmp);
                    Player_AddDisplacement(i, ret);
                }
            }
        }
    }
}

static inline JGeometry::TVec3<f32> subZ(const JGeometry::TVec3<f32>& a, const JGeometry::TVec3<f32>& b) {
    JGeometry::TVec3<f32> tmp;
    tmp.z = a.z;
    __psq_st(__psq_l(&a, 0, 0, 0), &tmp, 0, 0, 0);
    tmp -= b;
    return tmp;
}

static inline void mp_subZ_no_p(Actor* a, int count) {
    for (int i = 0; i < count; i++) {
        if ((u8)fn_802565BC(a, i) != 0) {
            if ((*(u32*)((u8*)a + 0x90) >> 27) == 0 || a->v11() == 1) {
                Player_ApplyPlatformMove(i, *(JGeometry::TVec3<f32>*)((u8*)a + 0xc) - *(JGeometry::TVec3<f32>*)((u8*)a + 0x18));
                if ((*(s32*)((u8*)a + 0x90) & 0x7f) < 6) {
                    JGeometry::TVec3<f32> v;
                    JGeometry::TVec3<f32> v2;
                    v = *(JGeometry::TVec3<f32>*)((u8*)a + 0xc) - *GetPlayerPosition(i);
                    v.z = 0.0f;
                    f32 angle = JMath::atanTable_.atan2_(v.y, v.x);
                    angle *= 10430.378f;
                    s32 ang = (s32)angle;
                    f32 len = ((JGeometry::TVec2<f32>*)&v)->length();
                    ang -= 0x40;
                    const f32* trig = (const f32*)&JMath::sincosTable_.mTable[(u16)ang >> 5];
                    const f32 cosine = trig[1];
                    const f32 sine = trig[0];
                    v2.x = len * cosine;
                    v2.y = len * sine;
                    v2.z = 0.0f;
                    Player_AddDisplacement(i, subZ(v2, v));
                }
            }
        }
    }
}

static inline void mp_subZ_with_p(Actor* a, int count) {
    u8* p = (u8*)a;
    for (int i = 0; i < count; i++) {
        if ((u8)fn_802565BC(a, i) != 0) {
            if ((*(u32*)(p + 0x90) >> 27) == 0 || a->v11() == 1) {
                Player_ApplyPlatformMove(i, *(JGeometry::TVec3<f32>*)(p + 0xc) - *(JGeometry::TVec3<f32>*)(p + 0x18));
                if ((*(s32*)(p + 0x90) & 0x7f) < 6) {
                    JGeometry::TVec3<f32> v;
                    JGeometry::TVec3<f32> v2;
                    v = *(JGeometry::TVec3<f32>*)(p + 0xc) - *GetPlayerPosition(i);
                    v.z = 0.0f;
                    f32 angle = JMath::atanTable_.atan2_(v.y, v.x);
                    angle *= 10430.378f;
                    s32 ang = (s32)angle;
                    f32 len = ((JGeometry::TVec2<f32>*)&v)->length();
                    ang -= 0x40;
                    const f32* trig = (const f32*)&JMath::sincosTable_.mTable[(u16)ang >> 5];
                    const f32 cosine = trig[1];
                    const f32 sine = trig[0];
                    v2.x = len * cosine;
                    v2.y = len * sine;
                    v2.z = 0.0f;
                    Player_AddDisplacement(i, subZ(v2, v));
                }
            }
        }
    }
}

static inline void mp_no_p_std(Actor* a, int count) {
    for (int i = 0; i < count; i++) {
        if ((u8)fn_802565BC(a, i) != 0) {
            if ((*(u32*)((u8*)a + 0x90) >> 27) == 0 || a->v11() == 1) {
                Player_ApplyPlatformMove(i, *(JGeometry::TVec3<f32>*)((u8*)a + 0xc) - *(JGeometry::TVec3<f32>*)((u8*)a + 0x18));
                if ((*(s32*)((u8*)a + 0x90) & 0x7f) < 6) {
                    JGeometry::TVec3<f32> v;
                    JGeometry::TVec3<f32> v2;
                    v = *(JGeometry::TVec3<f32>*)((u8*)a + 0xc) - *GetPlayerPosition(i);
                    v.z = 0.0f;
                    f32 angle = JMath::atanTable_.atan2_(v.y, v.x);
                    angle *= 10430.378f;
                    s32 ang = (s32)angle;
                    f32 len = ((JGeometry::TVec2<f32>*)&v)->length();
                    ang -= 0x40;
                    const f32* trig = (const f32*)&JMath::sincosTable_.mTable[(u16)ang >> 5];
                    const f32 cosine = trig[1];
                    const f32 sine = trig[0];
                    v2.x = len * cosine;
                    v2.y = len * sine;
                    v2.z = 0.0f;
                    Player_AddDisplacement(i, v2 - v);
                }
            }
        }
    }
}

// Carries along the players standing on the object: its movement, and its turn for the round kinds.
static inline void movePlayers(Actor* a, int count) {
    u8* p = (u8*)a;
    for (int i = 0; i < count; i++) {
        if ((u8)fn_802565BC(a, i) != 0) {
            if ((*(u32*)(p + 0x90) >> 27) == 0 || a->v11() == 1) {
                Player_ApplyPlatformMove(i, *(JGeometry::TVec3<f32>*)(p + 0xc) - *(JGeometry::TVec3<f32>*)(p + 0x18));
                if ((*(s32*)(p + 0x90) & 0x7f) < 6) {
                    JGeometry::TVec3<f32> v;
                    JGeometry::TVec3<f32> v2;
                    v = *(JGeometry::TVec3<f32>*)(p + 0xc) - *GetPlayerPosition(i);
                    v.z = 0.0f;
                    f32 angle = JMath::atanTable_.atan2_(v.y, v.x);
                    angle *= 10430.378f;
                    s32 ang = (s32)angle;
                    f32 len = ((JGeometry::TVec2<f32>*)&v)->length();
                    ang -= 0x40;
                    const f32* trig = (const f32*)&JMath::sincosTable_.mTable[(u16)ang >> 5];
                    const f32 cosine = trig[1];
                    const f32 sine = trig[0];
                    v2.x = len * cosine;
                    v2.y = len * sine;
                    v2.z = 0.0f;
                    Player_AddDisplacement(i, v2 - v);
                }
            }
        }
    }
}

extern "C" void fn_802561D0(Actor* a) {
    struct Local {
        static inline void moveOne(Actor* a, int i) {
            u8* p = (u8*)a;
            if ((*(u32*)(p + 0x90) >> 27) == 0 || a->v11() == 1) {
                Player_ApplyPlatformMove(i, *(JGeometry::TVec3<f32>*)(p + 0xc) - *(JGeometry::TVec3<f32>*)(p + 0x18));
                if ((*(s32*)(p + 0x90) & 0x7f) < 6) {
                    JGeometry::TVec3<f32> v;
                    JGeometry::TVec3<f32> v2;
                    v = *(JGeometry::TVec3<f32>*)(p + 0xc) - *GetPlayerPosition(i);
                    v.z = 0.0f;
                    f32 angle = JMath::atanTable_.atan2_(v.y, v.x);
                    angle *= 10430.378f;
                    s32 ang = (s32)angle;
                    f32 len = ((JGeometry::TVec2<f32>*)&v)->length();
                    ang -= 0x40;
                    f32 c;
                    f32 s;
                    s = len * JMath::sincosTable_.sinShort(ang);
                    c = len * JMath::sincosTable_.cosShort(ang);
                    v2.x = c;
                    v2.y = s;
                    v2.z = 0.0f;
                    Player_AddDisplacement(i, v2 - v);
                }
            }
        }
    };
    u8* p = (u8*)a;
    int i;
    if ((*(u32*)(p + 0x90) >> 27) == 0 || a->v11() == 1) {
        fn_80256410(a);
    }
    for (i = 0; i < 4; i++) {
        if ((u8)fn_802565BC(a, i) != 0) {
            Local::moveOne(a, i);
        }
    }
}

extern "C" u8 sincosTable___5JMath[];
extern "C" f32 lbl_805400AC;
extern "C" f32 lbl_805400B4;
extern "C" void fn_80256410(Actor* param_1)
{
    u8* p = (u8*)param_1;
    s32 w;

    if (*(u32*)(p + 0x234) != 0) {
        *(u32*)(p + 0x234) = *(u32*)(p + 0x234) - 1;
        return;
    }
    w = *(s32*)(p + 0x90);
    if ((w & 0x7f) == 6 || (w & 0x7f) == 7) {
        if (*(u32*)(p + 0x230) < (((u32)w >> 12) & 0x3e0)) {
            *(u32*)(p + 0x230) = *(u32*)(p + 0x230) + 1;
        } else {
            *(u32*)(p + 0x234) = 0x3c;
            *(u32*)(p + 0x230) = 0;
            switch (*(s32*)(p + 0x98)) {
            case 0:
                *(s32*)(p + 0x98) = 1;
                break;
            case 1:
                *(s32*)(p + 0x98) = 0;
                break;
            case 2:
                *(s32*)(p + 0x98) = 3;
                break;
            case 3:
                *(s32*)(p + 0x98) = 2;
                break;
            }
        }
    }
    if ((*(s32*)(p + 0x90) & 0x7f) < 6) {
        *(s16*)(p + 0x238) = *(s16*)(p + 0x238) + 0x40;
    }
    if ((*(s32*)(p + 0x90) & 0x7f) == 6) {
        if (*(s32*)(p + 0x98) == 0) {
            *(f32*)(p + 0xc) = *(f32*)(p + 0xc) + lbl_805400AC;
        } else {
            *(f32*)(p + 0xc) = *(f32*)(p + 0xc) - lbl_805400AC;
        }
    }
    if ((*(s32*)(p + 0x90) & 0x7f) == 7) {
        if (*(s32*)(p + 0x98) == 2) {
            *(f32*)(p + 0x10) = *(f32*)(p + 0x10) + lbl_805400AC;
        } else {
            *(f32*)(p + 0x10) = *(f32*)(p + 0x10) - lbl_805400AC;
        }
    }
    if ((*(s32*)(p + 0x90) & 0x7f) == 8) {
        *(s16*)(p + 0x23a) = *(s16*)(p + 0x23a) + 0x40;
        *(f32*)(p + 0xc) = 64.0f * *(f32*)(sincosTable___5JMath + ((u32)*(s16*)(p + 0x23a) >> 2 & 0x3ff8) + 4) + *(f32*)(p + 0x24);
        *(f32*)(p + 0x10) = 64.0f * *(f32*)(sincosTable___5JMath + ((u32)*(s16*)(p + 0x23a) >> 2 & 0x3ff8)) + *(f32*)(p + 0x28);
    }
}

extern "C" void fn_8022E088(s32 idx, s32 i, Vec* out);
extern "C" void fn_8022DF48(s32 idx);
extern "C" s32 GetPlayerRoom(s32 idx);
// XY-plane length of a vector, shaped like TVec2::length (dot -> squared -> sqrt).
static inline f32 planeDot(const JGeometry::TVec3<f32>& v, const JGeometry::TVec3<f32>& o) {
    const f32 xx = v.x * o.x;
    const f32 yy = v.y * o.y;
    return xx + yy;
}
static inline f32 planeSquaredD(const JGeometry::TVec3<f32>& v) {
    return planeDot(v, v);
}
static inline f32 planeLengthD(const JGeometry::TVec3<f32>& v) {
    return JGeometry::TUtilf::sqrt(planeSquaredD(v));
}
// Binary angle of a vector in the XY plane.
static inline s32 planeAngle(const JGeometry::TVec3<f32>& v) {
    f32 angle = JMath::atanTable_.atan2_(v.y, v.x);
    angle *= 10430.378f;
    return (s32)angle;
}
// Same, with the coordinates by value. The (f32) casts keep the sum from becoming an fmadds.
static inline f32 sumOfSquares(f32 y, f32 x) { return (f32)(x * x) + (f32)(y * y); }
static inline f32 planeSquared(const JGeometry::TVec3<f32>& v) { return sumOfSquares(v.y, v.x); }
static inline f32 planeLength(const JGeometry::TVec3<f32>& v) { return JGeometry::TUtilf::sqrt(planeSquared(v)); }
// Colour of a palette entry of the image.
static inline u16 paletteColor(const ResTIMG* image, u8 index) {
    return *(const u16*)((const u8*)image + image->mPaletteOffset + index * 2);
}
// Palette index (3 bits) of a texel of an 8x8-tiled CI4 image.
static inline u32 texelIndex(const ResTIMG* image, s32 x, s32 y) {
    s32 width = (u16)(image->mSizeX + 7) & ~7;
    s32 offset = (x & 7) + ((y & 7) << 3) + (((x >> 3) + (y >> 3) * (width >> 3)) << 6);
    u8 packed = ((const u8*)image)[image->mImageDataOffset + (offset >> 1)];
    u32 index = (packed >> 4) & 7;
    if (x & 1) {
        index = packed & 7;
    }
    return index;
}
#pragma opt_common_subs off
// Byte-pair offset of a texel in an 8x8-tiled CI4 image.
static inline s32 ci4TexelOffset(s32 x, s32 y, s32 width) {
    s32 blockX = x >> 3;
    s32 blockY = y >> 3;
    s32 offset = (blockX + blockY * (width >> 3)) << 6;
    offset = ((y & 7) << 3) + offset;
    offset = (x & 7) + offset;
    return offset;
}
// Whether the CI4 texture is opaque at a point.
static inline u8 textureHit(const ResTIMG* image, s32 x, s32 y) {
    u8 hit = 0;
    if (x >= 0 && x < image->mSizeX && y >= 0 && y < image->mSizeY) {
        switch (image->mTextureFormat) {
        case 8:
            switch (image->mLutFormat) {
            case 2: {
                u8 index;
                s32 offset = ci4TexelOffset(x, y, (u16)(*(u16*)((u8*)image + 2) + 7) & ~7);
                u8 packed = ((u8*)image)[image->mImageDataOffset + (offset >> 1)];
                index = (packed >> 4) & 7;
                if (x & 1) {
                    index = packed & 7;
                }
                u16 color = *(u16*)((u8*)image + image->mPaletteOffset + index * 2);
                if ((color & 0x8000) || (color & 0xf000) == 0x7000) {
                    hit = 1;
                }
                break;
            }
            case 1:
                hit = 1;
                break;
            }
            break;
        }
    }
    return hit;
}

extern "C" s32 fn_802565BC(Actor* a, s32 arg) {
    u8* p = (u8*)a;
    s32 i;
    s32 room = *(s32*)(p + 0x4);
    s32 actualRoom = GetPlayerRoom(arg);
    if (actualRoom != room) {
        return 0;
    }
    for (i = 0; i < 8; i++) {
        JGeometry::TVec3<f32> d;
        fn_8022E088(arg, i, &d);
        d -= *(JGeometry::TVec3<f32>*)(p + 0xc);
        d.z = 0.0f;
        f32 angle;
        s32 turn = (s32)((angle = JMath::atanTable_.atan2_(d.y, d.x)) *= 10430.378f);
        s32 ang = turn - *(s16*)(p + 0x238);
        const f32 dx = d.x;
        f32 len = JGeometry::TUtilf::sqrt((f32)(dx * dx) + (f32)(d.y * d.y));
        d.z = 0.0f;
        const f32* trig = (const f32*)&JMath::sincosTable_.mTable[(u16)ang >> 5];
        d.x = len * trig[1];
        d.y = len * trig[0];
        u8 inside = 0;
        f32 minX = *(f32*)(p + 0x60);
        f32 minY = *(f32*)(p + 0x64);
        f32 maxX = *(f32*)(p + 0x68);
        f32 maxY = *(f32*)(p + 0x6c);
        if (d.x >= minX && d.y >= minY && d.x < maxX && d.y < maxY) {
            inside = 1;
        }
        if (inside) {
            const ResTIMG* image = *(ResTIMG**)(p + 0x23c);
            s32 y = (s32)d.y + *(u16*)((u8*)image + 4) / 2;
            s32 x = (s32)d.x + *(u16*)((u8*)image + 2) / 2;
            u8 hit = 0;
            if (x >= 0 && x < image->mSizeX && y >= 0 && y < image->mSizeY) {
                switch (image->mTextureFormat) {
                case 8:
                    switch (image->mLutFormat) {
                    case 2: {
                        u32 index;
                        s32 tileX = x >> 3;
                        s32 tileY = y >> 3;
                        s32 width = (image->mSizeX + 7) & 0xfff8;
                        s32 offset = (x & 7) + ((y & 7) << 3) + ((tileX + tileY * (width >> 3)) << 6);
                        const u8* data = (const u8*)image;
                        u8 packed = data[image->mImageDataOffset + (offset >> 1)];
                        index = (packed >> 4) & 7;
                        if (x & 1) {
                            index = packed & 7;
                        }
                        index = (u8)index * 2;
                        u16 color = *(u16*)((u8*)image + image->mPaletteOffset + index);
                        if ((color & 0x8000) || (color & 0xf000) == 0x7000) {
                            hit = 1;
                        }
                        break;
                    }
                    case 1:
                        hit = 1;
                        break;
                    }
                    break;
                }
            }
            if (hit) {
                fn_8022DF48(arg);
                return 1;
            }
        }
    }
    return 0;
}
#pragma opt_propagation reset
#pragma opt_common_subs reset
#pragma dont_inline reset

extern char* gGameContext;
extern u32 lbl_804A6F48[];
extern f32 lbl_805400B4;
#pragma opt_propagation off
extern "C" void fn_80256888(Actor* param_1) {
    char* p = (char*)param_1;
    if (((*(volatile u32*)(p + 0x90) >> 17) & 0x1f) == 0) {
        *(u32*)(p + 0x90) |= 0x20000;
    }
    ResMgrView* mgr = *(ResMgrView**)(gGameContext + GAME_UI_ARCHIVE);
    *(void**)(p + 0x23c) = mgr->getRes(0x3f3f3f3f, lbl_804A6F48[*(u32*)(p + 0x90) & 0x7f]);
    u16 a = *(u16*)(*(char**)(p + 0x23c) + 0x2);
    u16 b = *(u16*)(*(char**)(p + 0x23c) + 0x4);
    f32 y1 = b / 2;
    f32 x1 = a / 2;
    *(f32*)(p + 0x60) = -a / 2;
    *(f32*)(p + 0x64) = -b / 2;
    *(f32*)(p + 0x68) = x1;
    *(f32*)(p + 0x6c) = y1;
    *(u32*)(p + 0x108) = 0;
    *(u32*)(p + 0x230) = 0;
    *(u16*)(p + 0x238) = 0;
    *(u16*)(p + 0x23a) = 0;
    if ((*(s32*)(p + 0x90) & 0x7f) == 8) {
        *(f32*)(p + 0xc) = 64.0f * *(f32*)(sincosTable___5JMath + ((u32)*(s16*)(p + 0x23a) >> 2 & 0x3ff8) + 4) + *(f32*)(p + 0x24);
        *(f32*)(p + 0x10) = 64.0f * *(f32*)(sincosTable___5JMath + ((u32)*(s16*)(p + 0x23a) >> 2 & 0x3ff8)) + *(f32*)(p + 0x28);
    }
    if ((*(s32*)(p + 0x90) & 0x7f) == 6 || (*(s32*)(p + 0x90) & 0x7f) == 7) {
        *(s32*)(p + 0x234) = 0x3c;
    } else {
        *(s32*)(p + 0x234) = 0;
    }
    if ((*(s32*)(p + 0x90) & 0x7f) == 7) {
        *(s32*)(p + 0x98) = 3;
    } else {
        *(s32*)(p + 0x98) = 0;
    }
}
#pragma opt_propagation reset
#include "JSystem/JAudio/JASFakeMatchFSA.h"

