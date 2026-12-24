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
extern "C" char* lbl_8053AAF8;
extern "C" char* lbl_8053AB10;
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
        void* tex = (*(ResMgrView**)(lbl_8053AAF8 + 0xa4))->getRes('TIMG', name);
        fn_802F745C(*(void**)(lbl_8053AB10 + 0x20), p + 0xc, tex, &rec);
    }
}

extern "C" void fn_80256410(Actor* param_1);
extern "C" s32 fn_802565BC(Actor* a, s32 arg);
extern "C" void fn_8023DF68(s32 player, const JGeometry::TVec3<f32>& v);
extern "C" JGeometry::TVec3<f32>* GetPlayerPosition(s32 player);
extern "C" void fn_8023DFF4(s32 player, const JGeometry::TVec3<f32>& v);
extern "C" f32 lbl_805400A8;
// Carries along the players standing on the object: its movement, and its turn for the round kinds.
static inline void movePlayers(Actor* a, int count) {
    u8* p = (u8*)a;
    for (int i = 0; i < count; i++) {
        if ((u8)fn_802565BC(a, i) != 0) {
            if ((*(u32*)(p + 0x90) >> 27) == 0 || a->v11() == 1) {
                fn_8023DF68(i, *(JGeometry::TVec3<f32>*)(p + 0xc) - *(JGeometry::TVec3<f32>*)(p + 0x18));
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
                    fn_8023DFF4(i, v2 - v);
                }
            }
        }
    }
}

#define MOVE_HEAD(name) \
static inline void name(Actor* a, int count) { \
    u8* p = (u8*)a; \
    for (int i = 0; i < count; i++) { \
        if ((u8)fn_802565BC(a, i) != 0) { \
            if ((*(u32*)(p + 0x90) >> 27) == 0 || a->v11() == 1) { \
                fn_8023DF68(i, *(JGeometry::TVec3<f32>*)(p + 0xc) - *(JGeometry::TVec3<f32>*)(p + 0x18)); \
                if ((*(s32*)(p + 0x90) & 0x7f) < 6) { \
                    JGeometry::TVec3<f32> v; \
                    v = *(JGeometry::TVec3<f32>*)(p + 0xc) - *GetPlayerPosition(i); \
                    v.z = 0.0f; \
                    f32 angle = JMath::atanTable_.atan2_(v.y, v.x); \
                    angle *= 10430.378f; \
                    s32 ang = (s32)angle; \
                    f32 len = ((JGeometry::TVec2<f32>*)&v)->length(); \
                    ang -= 0x40;
#define MOVE_TAIL } } } } }
static inline void polarSet(JGeometry::TVec3<f32>& out, f32 len, s32 ang) {
    const f32* trig = (const f32*)&JMath::sincosTable_.mTable[(u16)ang >> 5];
    out.x = len * trig[1];
    out.y = len * trig[0];
    out.z = 0.0f;
}
static inline void polarXY(JGeometry::TVec3<f32>& out, f32 len, s32 ang) {
    const f32* trig = (const f32*)&JMath::sincosTable_.mTable[(u16)ang >> 5];
    const f32 cosine = trig[1];
    const f32 sine = trig[0];
    out.x = len * cosine;
    out.y = len * sine;
}
#define TRIG const f32* trig = (const f32*)&JMath::sincosTable_.mTable[(u16)ang >> 5];
static inline void setXYZ(JGeometry::TVec3<f32>& out, f32 x, f32 y, f32 z) {
    out.x = x;
    out.y = y;
    out.z = z;
}
#define SINCOS TRIG const f32 cosine = trig[1]; const f32 sine = trig[0];
MOVE_HEAD(movePlayersA)
JGeometry::TVec3<f32> v2;
SINCOS
v2.x = len * cosine;
v2.y = len * sine;
v2.z = lbl_805400A0;
fn_8023DFF4(i, v2 - v);
MOVE_TAIL
MOVE_HEAD(movePlayersB)
Vec v2;
SINCOS
v2.x = len * cosine;
v2.y = len * sine;
v2.z = 0.0f;
fn_8023DFF4(i, *(JGeometry::TVec3<f32>*)&v2 - v);
MOVE_TAIL
MOVE_HEAD(movePlayersC)
JGeometry::TVec3<f32> v2;
SINCOS
((f32*)&v2)[0] = len * cosine;
((f32*)&v2)[1] = len * sine;
((f32*)&v2)[2] = 0.0f;
fn_8023DFF4(i, v2 - v);
MOVE_TAIL
MOVE_HEAD(movePlayersD)
JGeometry::TVec3<f32> v2;
SINCOS
v2.x = len * cosine;
v2.y = len * sine;
v2.z = 0;
fn_8023DFF4(i, v2 - v);
MOVE_TAIL
MOVE_HEAD(movePlayersE)
JGeometry::TVec3<f32> v2;
SINCOS
v2.z = 0.0f;
v2.y = len * sine;
v2.x = len * cosine;
fn_8023DFF4(i, v2 - v);
MOVE_TAIL
MOVE_HEAD(movePlayersF)
f32 v2[3];
SINCOS
v2[0] = len * cosine;
v2[1] = len * sine;
v2[2] = 0.0f;
fn_8023DFF4(i, *(JGeometry::TVec3<f32>*)v2 - v);
MOVE_TAIL

extern "C" void fn_802561D0(Actor* a) {
    if ((*(u32*)((u8*)a + 0x90) >> 27) == 0 || a->v11() == 1) {
        fn_80256410(a);
    }
    movePlayers(a, 4);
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
extern "C" s32 fn_8023DE58(s32 idx);
#pragma opt_common_subs off
// Whether the CI4 texture is opaque at a point.
static inline u8 textureHit(const ResTIMG* image, s32 x, s32 y) {
    u8 hit = 0;
    if (x >= 0 && x < image->mSizeX && y >= 0 && y < image->mSizeY) {
        switch (image->mTextureFormat) {
        case 8:
            switch (image->mLutFormat) {
            case 2: {
                u8 index;
                s32 blockX = x >> 3;
                s32 blockY = y >> 3;
                s32 width = (u16)(image->mSizeX + 7) & ~7;
                s32 offset = (blockX + blockY * (width >> 3)) << 6;
                offset = ((y & 7) << 3) + offset;
                offset = (x & 7) + offset;
                s32 dataOffset = image->mImageDataOffset + (offset >> 1);
                u8 packed = *((u8*)image + dataOffset);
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
    s32 actualRoom = fn_8023DE58(arg);
    if (actualRoom != room) {
        return 0;
    }
    for (i = 0; i < 8; i++) {
        JGeometry::TVec3<f32> d;
        fn_8022E088(arg, i, &d);
        d -= *(JGeometry::TVec3<f32>*)(p + 0xc);
        d.z = 0.0f;
        f32 angle = JMath::atanTable_.atan2_(d.y, d.x);
        angle *= 10430.378f;
        s32 ang = (s32)angle;
        ang -= *(s16*)(p + 0x238);
        const f32 squareX = d.x * d.x;
        const f32 squareY = d.y * d.y;
        f32 len = JGeometry::TUtilf::sqrt(squareX + squareY);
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
            u8 hit = textureHit(*(ResTIMG**)(p + 0x23c), (s32)d.x + image->mSizeX / 2, (s32)d.y + image->mSizeY / 2);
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

extern char* lbl_8053AAF8;
extern u32 lbl_804A6F48[];
extern f32 lbl_805400B4;
#pragma opt_propagation off
extern "C" void fn_80256888(Actor* param_1) {
    char* p = (char*)param_1;
    if (((*(volatile u32*)(p + 0x90) >> 17) & 0x1f) == 0) {
        *(u32*)(p + 0x90) |= 0x20000;
    }
    ResMgrView* mgr = *(ResMgrView**)(lbl_8053AAF8 + 0xa4);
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

