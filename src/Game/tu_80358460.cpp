#include "types.h"
class ResMgr8035B0E0 {
public:
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void* vf18(u32, u32);
};
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JGeometry/Box.h"
#include "Game/ItemBase.h"
extern "C" unsigned char sincosTable___5JMath[];
extern "C" void* lbl_8053AB10;
extern "C" u32 lbl_8053A1B8[2];
extern "C" char lbl_804724E0[];
extern "C" void fn_802F745C(void*, const void*, void*, DrawRec*);
#include "JSystem/JMath/JMath.h"
static inline void rotationEuler80359E18(f32 m[3][4], s16 rx, s16 ry, s16 rz, const f32 scale)
{
    f32 cz;
    f32 cy;
    f32 sz;
    f32 sy;
    f32 sx;
    f32 cx;
    sx = JMath::sincosTable_.mTable[(u16)rx >> 5].first;
    sy = JMath::sincosTable_.mTable[(u16)ry >> 5].first;
    sz = JMath::sincosTable_.mTable[(u16)rz >> 5].first;
    cx = JMath::sincosTable_.mTable[(u16)rx >> 5].second;
    cy = JMath::sincosTable_.mTable[(u16)ry >> 5].second;
    cz = JMath::sincosTable_.mTable[(u16)rz >> 5].second;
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
static inline void rotProducts(f32 m[3][4], f32 sx, f32 sy, f32 sz, f32 cx, f32 cy, f32 cz, const f32 scale)
{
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
static inline void rotG(f32 m[3][4], s16 rx, s16 ry, s16 rz, const f32 scale)
{
    f32 cx, cy, cz, sx, sy, sz;
    sx = JMath::sincosTable_.mTable[(u16)rx >> 5].first;
    sy = JMath::sincosTable_.mTable[(u16)ry >> 5].first;
    sz = JMath::sincosTable_.mTable[(u16)rz >> 5].first;
    cx = JMath::sincosTable_.mTable[(u16)rx >> 5].second;
    cy = JMath::sincosTable_.mTable[(u16)ry >> 5].second;
    cz = JMath::sincosTable_.mTable[(u16)rz >> 5].second;
    rotProducts(m, sx, sy, sz, cx, cy, cz, scale);
}
#define ROT_VARIANT(name, a, b, c, d, e, f) \
static inline void name(f32 m[3][4], s16 rx, s16 ry, s16 rz, const f32 scale) \
{ \
    f32 a; f32 b; f32 c; f32 d; f32 e; f32 f; \
    sx = JMath::sincosTable_.mTable[(u16)rx >> 5].first; \
    sy = JMath::sincosTable_.mTable[(u16)ry >> 5].first; \
    sz = JMath::sincosTable_.mTable[(u16)rz >> 5].first; \
    cx = JMath::sincosTable_.mTable[(u16)rx >> 5].second; \
    cy = JMath::sincosTable_.mTable[(u16)ry >> 5].second; \
    cz = JMath::sincosTable_.mTable[(u16)rz >> 5].second; \
    f32 cxcz = cx * cz; \
    f32 sxsy = sx * sy; \
    f32 cxsz = cx * sz; \
    f32 sxcz = sx * cz; \
    m[0][0] = scale * (cy * cz); \
    m[1][0] = scale * (cy * sz); \
    m[2][0] = scale * -sy; \
    m[0][1] = scale * (sxsy * cz - cxsz); \
    m[1][1] = scale * (sxsy * sz + cxcz); \
    m[2][1] = scale * (sx * cy); \
    m[0][2] = scale * (cxcz * sy + sx * sz); \
    m[1][2] = scale * (cxsz * sy - sxcz); \
    m[2][2] = scale * (cx * cy); \
}
ROT_VARIANT(rotG1, cz, cy, sz, sy, sx, cx)
ROT_VARIANT(rotG2, cz, cy, cx, sz, sy, sx)
ROT_VARIANT(rotG3, sz, sy, sx, cz, cy, cx)
ROT_VARIANT(rotG4, cx, cy, cz, sx, sy, sz)
ROT_VARIANT(rotG5, sx, sy, sz, cx, cy, cz)
ROT_VARIANT(rotG6, sx, cx, sy, cy, sz, cz)
ROT_VARIANT(rotG7, cx, sx, cy, sy, cz, sz)
ROT_VARIANT(rotG8, sz, cz, sy, cy, sx, cx)
static inline void rotH(f32 m[3][4], s16 rx, s16 ry, s16 rz, const f32 scale)
{
    f32 sx = JMath::sincosTable_.mTable[(u16)rx >> 5].first;
    f32 sy = JMASinShort(ry);
    f32 sz = JMASinShort(rz);
    f32 cx = JMACosShort(rx);
    f32 cy = JMACosShort(ry);
    f32 cz = JMACosShort(rz);
    rotProducts(m, sx, sy, sz, cx, cy, cz, scale);
}
static inline void rotI(f32 m[3][4], s16 rx, s16 ry, s16 rz, const f32 scale)
{
    f32 sx = JMASinShort(rx);
    f32 sy = JMASinShort(ry);
    f32 sz = JMASinShort(rz);
    f32 cx = JMath::sincosTable_.mTable[(u16)rx >> 5].second;
    f32 cy = JMACosShort(ry);
    f32 cz = JMACosShort(rz);
    rotProducts(m, sx, sy, sz, cx, cy, cz, scale);
}
static inline void rotJ(f32 m[3][4], s16 rx, s16 ry, s16 rz, const f32 scale)
{
    f32 sy = JMASinShort(ry);
    f32 cy = JMACosShort(ry);
    f32 sz = JMASinShort(rz);
    f32 cz = JMACosShort(rz);
    rotProducts(m, JMASinShort(rx), sy, sz, JMACosShort(rx), cy, cz, scale);
}
static inline void rotK(f32 m[3][4], s16 rx, s16 ry, s16 rz, const f32 scale)
{
    f32 sx = JMASinShort(rx);
    f32 sy = JMASinShort(ry);
    f32 sz = JMASinShort(rz);
    rotProducts(m, sx, sy, sz, JMACosShort(rx), JMACosShort(ry), JMACosShort(rz), scale);
}
static inline void rotL(f32 m[3][4], s16 rx, s16 ry, s16 rz, const f32 scale)
{
    f32 cx = JMACosShort(rx);
    f32 cy = JMACosShort(ry);
    f32 cz = JMACosShort(rz);
    rotProducts(m, JMASinShort(rx), JMASinShort(ry), JMASinShort(rz), cx, cy, cz, scale);
}
static inline void rotA(f32 m[3][4], s16 rx, s16 ry, s16 rz, const f32 scale)
{
    f32 sx = JMASinShort(rx);
    f32 sy = JMASinShort(ry);
    f32 sz = JMASinShort(rz);
    f32 cx = JMACosShort(rx);
    f32 cy = JMACosShort(ry);
    f32 cz = JMACosShort(rz);
    rotProducts(m, sx, sy, sz, cx, cy, cz, scale);
}
static inline void rotB(f32 m[3][4], s16 rx, s16 ry, s16 rz, const f32 scale)
{
    rotProducts(m, JMASinShort(rx), JMASinShort(ry), JMASinShort(rz), JMACosShort(rx), JMACosShort(ry), JMACosShort(rz), scale);
}
static inline void sinCosC(s16 a, f32& s, f32& c) { s = JMASinShort(a); c = JMACosShort(a); }
static inline void rotC(f32 m[3][4], s16 rx, s16 ry, s16 rz, const f32 scale)
{
    f32 sx, sy, sz, cx, cy, cz;
    sinCosC(rx, sx, cx);
    sinCosC(ry, sy, cy);
    sinCosC(rz, sz, cz);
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
static inline f32 cosD(s16 a) { f32 c = JMACosShort(a); return c; }
static inline void rotD(f32 m[3][4], s16 rx, s16 ry, s16 rz, const f32 scale)
{
    f32 sx = JMASinShort(rx);
    f32 sy = JMASinShort(ry);
    f32 sz = JMASinShort(rz);
    f32 cx = cosD(rx);
    f32 cy = cosD(ry);
    f32 cz = cosD(rz);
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
static inline void rotE(f32 m[3][4], s16 rx, s16 ry, s16 rz, const f32 scale)
{
    f32 cx, sx;
    f32 sy = JMASinShort(ry);
    f32 sz = JMASinShort(rz);
    sx = JMASinShort(rx);
    cx = JMACosShort(rx);
    f32 cy = JMACosShort(ry);
    f32 cz = JMACosShort(rz);
    f32 cxsz = cx * sz;
    f32 cxcz = cx * cz;
    f32 sxsy = sx * sy;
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
static inline void rotF(f32 m[3][4], const s16& rx, const s16& ry, const s16& rz, const f32 scale)
{
    f32 sx = JMASinShort(rx);
    f32 sy = JMASinShort(ry);
    f32 sz = JMASinShort(rz);
    f32 cx = JMACosShort(rx);
    f32 cy = JMACosShort(ry);
    f32 cz = JMACosShort(rz);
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
#define GAME_ACTOR_USE_SDK_VEC
#include "Game/Actor.h"


struct Unk8035A1D4 {
    void state0();
    void state1();
    void state2();
    void state4();
};
typedef void (Unk8035A1D4::*Unk8035A1D4Func)();
static Unk8035A1D4Func lbl_804AD30C[] = {
    &Unk8035A1D4::state0, &Unk8035A1D4::state1, &Unk8035A1D4::state2,
    &Unk8035A1D4::state2, &Unk8035A1D4::state4,
};

extern "C" void __dt__5ActorFv(Actor*, s32);
extern "C" char lbl_804AD348[];
extern "C" unsigned char sincosTable___5JMath[];
extern "C" const f32 lbl_8054286C;
extern "C" const f32 lbl_8054287C;
extern "C" const f32 lbl_80542880;
extern "C" const f32 lbl_80542884;
extern "C" const f32 lbl_8054288C;
extern "C" u8* lbl_8053AC98;
extern "C" u8* lbl_8053AAF8;
extern "C" const f32 lbl_80542890;
extern "C" const f32 lbl_80542894;
extern "C" const f32 lbl_80542898;
// Tile types of a closed (0) and an open (1) panel.
extern "C" const u16 lbl_80542868[2] = { 0x360, 0xc };
extern "C" const f32 lbl_80542870;
extern "C" const f32 lbl_8054289C;
extern "C" const f32 lbl_805428A0;
extern "C" const f32 lbl_805428A4;
extern "C" const f32 lbl_805428A8;
extern "C" const f32 lbl_805428AC;
extern "C" s32 GetPlayerRoom(void*);
struct Vec8035A860 {
    f32 x, y, z;
    Vec8035A860& operator-=(const Vec8035A860& o) {
        x -= o.x;
        y -= o.y;
        z -= o.z;
        return *this;
    }
};
extern "C" unsigned char sincosTable___5JMath[];
extern "C" u8 Player_IsEnabled(s32 i);
extern "C" void fn_8022DF48(void*);
extern "C" void fn_8022E088(void*, s32, Vec8035A860*);
extern "C" s32 fn_8035AE9C(u8* self, void* obj);
extern "C" void fn_801F317C(u8* self, f32* out);
extern "C" u8* fn_801902C0(void);
extern "C" void fn_8022E088(void*, s32, Vec8035A860*);
extern "C" void fn_8035AA54(u8* self);
extern "C" void fn_801F0D20(u8* self, s32 i);
extern "C" bool fn_8022D75C(void*);
extern "C" bool fn_80230188(void*);
extern "C" bool IsPlayerLinked(void*);
extern "C" void Player_ApplyPlatformMove(s32, Vec8035A860*);
extern "C" void Player_RequestKnockback(s32, f32*);
extern "C" u8 fn_80235448(s32 i);
extern "C" void fn_802A381C(u8* a, Vec8035A860* v, u32 room, u32 idx);
extern "C" u8 fn_8023AAF8(s32 i, f32* box, s32 room, Vec8035A860* out);
static inline void spawnGridCounter803597EC(u8* self, u16 idx, s32 state, s32& k) {
    JGeometry::TVec3f vec;
    JGeometry::TVec3f saved;
    vec = *(JGeometry::TVec3f*)(self + 0xc) + JGeometry::TVec3f(*(f32*)(self + 0x60), *(f32*)(self + 0x64), lbl_8054286C);
    saved = vec;
    *(s32*)(self + 0x258) = state;
    for (k = 0; k < 6; ++k) {
        for (s32 j = 0; j < 6; ++j) {
            fn_802A381C(lbl_8053AC98, (Vec8035A860*)&vec, *(s32*)(self + 4), idx);
            vec.y += lbl_80542870;
        }
        vec.y = saved.y;
        vec.x += lbl_80542870;
    }
}
static inline void spawnGridTimed(u8* self, u32 idx, s32 state, s32 delay, s32& k) {
    JGeometry::TVec3f vec;
    JGeometry::TVec3f saved;
    *(s32*)(self + 0x254) = delay;
    vec = *(JGeometry::TVec3f*)(self + 0xc) + JGeometry::TVec3f(*(f32*)(self + 0x60), *(f32*)(self + 0x64), lbl_8054286C);
    saved = vec;
    *(s32*)(self + 0x258) = state;
    for (k = 0; k < 6; ++k) {
        for (s32 j = 0; j < 6; ++j) {
            fn_802A381C(lbl_8053AC98, (Vec8035A860*)&vec, *(s32*)(self + 4), idx);
            vec.y += lbl_80542870;
        }
        vec.y = saved.y;
        vec.x += lbl_80542870;
    }
}
static inline void spawnGridWithCooldown(u8* self, s32 state, s32& k) {
    JGeometry::TVec3f vec;
    JGeometry::TVec3f saved;
    vec = *(JGeometry::TVec3f*)(self + 0xc) + JGeometry::TVec3f(*(f32*)(self + 0x60), *(f32*)(self + 0x64), lbl_8054286C);
    saved = vec;
    *(s32*)(self + 0x258) = state;
    u32 idx = lbl_80542868[state];
    for (k = 0; k < 6; ++k) {
        for (s32 j = 0; j < 6; ++j) {
            fn_802A381C(lbl_8053AC98, (Vec8035A860*)&vec, *(s32*)(self + 4), idx);
            vec.y += lbl_80542870;
        }
        vec.y = saved.y;
        vec.x += lbl_80542870;
    }
}
static inline bool areOpposed(s8 a, u8 b) {
    s32 product = a;
    product *= (s8)b;
    return product < 0;
}
// Scales a box edge towards the pivot.
static inline f32 scaleAboutPivot(f32 edge, f32 scale, f32 pivot) {
    edge -= pivot;
    return edge * scale + pivot;
}
static inline void spawnGridState(u8* self, u16 idx, s32 state) {
    JGeometry::TVec3f vec;
    JGeometry::TVec3f saved;
    vec = *(JGeometry::TVec3f*)(self + 0xc) + JGeometry::TVec3f(*(f32*)(self + 0x60), *(f32*)(self + 0x64), lbl_8054286C);
    saved = vec;
    *(s32*)(self + 0x258) = state;
    for (s32 i = 0; i < 6; ++i) {
        for (s32 j = 0; j < 6; ++j) {
            fn_802A381C(lbl_8053AC98, (Vec8035A860*)&vec, *(s32*)(self + 4), idx);
            vec.y += lbl_80542870;
        }
        vec.y = saved.y;
        vec.x += lbl_80542870;
    }
}
static inline void applyRotationCounter803597EC(u8* self, s32& i) {
    s16 ang;
    f32 d;
    f32 cs;
    for (i = 0; i < 4; i++) {
        if (Player_IsEnabled(i) && (s8)self[0x246 + i] != 0 && !fn_8022D75C((void*)i) && !fn_80230188((void*)i) && !IsPlayerLinked((void*)i)) {
            ang = *(s16*)(self + 0x230);
            f32 an;
            f32 sn = JMath::sincosTable_.mTable[(u16)ang >> 5].first;
            an = __fabsf(sn);
            cs = lbl_8054288C * (sn * an);
            if (*(u8*)(lbl_8053AAF8 + 0x7e) != 0 && (s32)((*(u32*)(self + 0x90) >> 7) & 0x1f) >= 2) {
                cs = cs * lbl_80542890;
            }
            if (*(u8*)(self + 0x244) == 0) {
                if (*(s32*)(self + 0x258) == 1) {
                    Vec8035A860 vec;
                    vec.x = lbl_8054286C;
                    vec.y = lbl_80542894 * cs;
                    vec.z = lbl_8054286C;
                    Player_ApplyPlatformMove(i, &vec);
                }
            } else {
                if (*(s32*)(self + 0x258) == 1) {
                    Vec8035A860 vec;
                    vec.x = lbl_8054286C;
                    vec.y = cs;
                    vec.z = lbl_8054286C;
                    Player_ApplyPlatformMove(i, &vec);
                }
            }
        }
    }
}
// Switch the 6x6 tiles under the panel to its open (1) or closed (0) type.
static inline void fillPanelTiles(u8* self, s32 state) {
    JGeometry::TVec3f vec;
    JGeometry::TVec3f saved;
    vec = *(JGeometry::TVec3f*)(self + 0xc) + JGeometry::TVec3f(*(f32*)(self + 0x60), *(f32*)(self + 0x64), lbl_8054286C);
    saved = vec;
    *(s32*)(self + 0x258) = state;
    u32 idx = lbl_80542868[state];
    for (s32 i = 0; i < 6; ++i) {
        for (s32 j = 0; j < 6; ++j) {
            fn_802A381C(lbl_8053AC98, (Vec8035A860*)&vec, *(s32*)(self + 4), idx);
            vec.y += lbl_80542870;
        }
        vec.y = saved.y;
        vec.x += lbl_80542870;
    }
}
static inline void closePanelTiles(u8* self, s32 state) {
    s32 column;
    u32 idx;
    s32 row;
    JGeometry::TVec3f vec;
    JGeometry::TVec3f saved;
    vec = *(JGeometry::TVec3f*)(self + 0xc) + JGeometry::TVec3f(*(f32*)(self + 0x60), *(f32*)(self + 0x64), lbl_8054286C);
    saved = vec;
    *(s32*)(self + 0x258) = state;
    idx = lbl_80542868[state];
    for (column = 0; column < 6; ++column) {
        for (row = 0; row < 6; ++row) {
            fn_802A381C(lbl_8053AC98, (Vec8035A860*)&vec, *(s32*)(self + 4), idx);
            vec.y += lbl_80542870;
        }
        vec.y = saved.y;
        vec.x += lbl_80542870;
    }
}
static inline void openPanelTiles(u8* self, s32 state) {
    s32 column;
    s32 row;
    u32 idx;
    JGeometry::TVec3f vec;
    JGeometry::TVec3f saved;
    vec = *(JGeometry::TVec3f*)(self + 0xc) + JGeometry::TVec3f(*(f32*)(self + 0x60), *(f32*)(self + 0x64), lbl_8054286C);
    saved = vec;
    *(s32*)(self + 0x258) = state;
    idx = lbl_80542868[state];
    for (column = 0; column < 6; ++column) {
        for (row = 0; row < 6; ++row) {
            fn_802A381C(lbl_8053AC98, (Vec8035A860*)&vec, *(s32*)(self + 4), idx);
            vec.y += lbl_80542870;
        }
        vec.y = saved.y;
        vec.x += lbl_80542870;
    }
}
static inline void probeContactsCounter80358F98(u8* self, s32& i, f32* box, f32* v8) {
    f32 d;
    f32 py;
    s8 r;
    for (i = 0; i < 4; i++) {
        u8* q = self + i;
        q[0x246] = 0;
        q[0x24a] = 0;
        if (!Player_IsEnabled(i)) continue;
        q[0x246] = fn_8035AE9C(self, (void*)i);
        fn_801F317C(self, box);
        py = *(f32*)(self + 0x10);
        f32 c = __fabsf(*(f32*)(sincosTable___5JMath + ((u16)*(s16*)(self + 0x230) >> 5) * 8 + 4));
        box[1] = c * (box[1] - py) + py;
        box[3] = c * (box[3] - py) + py;
        if (fn_8023AAF8(i, box, *(s32*)(self + 0x4), (Vec8035A860*)v8)) {
            d = py - v8[1];
            if (self[0x24e] != 0 && lbl_8054286C == d) {
                d = lbl_8054287C;
            }
            if (self[0x24e] == 0 && __fabsf(d) <= lbl_80542880) {
                d = lbl_8054286C;
            }
            *(f32*)(self + 0x240) += lbl_80542884 * d;
            if (d >= lbl_8054286C) {
                r = 1;
            } else {
                r = -1;
            }
        } else {
            r = 0;
        }
        q[0x24a] = r;
    }
}
static inline void pushOpposedCounter80358F98(u8* self, s32& a, s32& b) {
    Vec8035A860 cv;
    for (a = 0; a < 4; a++) {
        if ((s8)self[0x24a + a] != 0) {
            for (b = 0; b < 4; b++) {
                u8 t;
                if (!IsPlayerLinked((void*)b) && (s8)self[0x24a + b] == 0 && (s8)(t = self[0x246 + b]) != 0 &&
                    (s8)self[0x24a + a] * (s8)t < 0) {
                    cv.x = lbl_8054286C;
                    cv.y = lbl_8054286C;
                    cv.z = lbl_80542898;
                    Player_RequestKnockback(b, (f32*)&cv);
                }
            }
        }
    }
}
extern "C" Actor* fn_80358460(Actor* p, s16 n) {
    if (p != 0) {
        *(void**)p = lbl_804AD348;
        __dt__5ActorFv(p, 0);
        if (n > 0) operator delete(p);
    }
    return p;
}

extern "C" s8 fn_8035AC84(u8* self, s32 i);
extern "C" bool fn_8023EFEC(s32 i);
extern "C" u32 fn_8023EEB4(s32 i);
extern "C" s32 fn_8023EF50(s32 i);
extern "C" void* GetActorPool(void);
extern "C" Actor* ActorPool_GetByHandle(void*, s32);
extern "C" void SpawnParticleEffect(s32, void*, s32, s32, s32, s32, s32, s32, f32);
extern "C" const f32 lbl_80542878;
extern "C" const f32 lbl_80542888;
#pragma opt_lifetimes off
extern "C" void state4__11Unk8035A1D4Fv(u8* self) {
    JGeometry::TVec3f dv1;
    Vec8035A860 cv;
    f32 box[4];
    Vec8035A860 vB;
    Vec8035A860 vA;
    JGeometry::TVec3f dv2;
    f32 v8[2];
    s16 old;
    s32 i;
    bool canTurn;
    f32 d;
    f32 py;
    s8 r;

    if (*(s32*)(self + 0x250) > 0) {
        *(s32*)(self + 0x250) -= 1;
    }
    if (*(s32*)(self + 0x26c) > 0) {
        *(s32*)(self + 0x26c) -= 1;
    }
    if (self[0x245] != 0) {
        u8* p = fn_801902C0();
        s32 cnt = *(s32*)(p + 0x79c);
        if (cnt < 0x10) {
            f32* v = (f32*)(p + cnt * 0x18 + 0x61c);
            v[0] = *(f32*)(self + 0xc);
            v[1] = *(f32*)(self + 0x10);
            v[2] = *(f32*)(self + 0x14);
            p[*(s32*)(p + 0x79c) * 0x18 + 0x628] = 0;
            *(s32*)(p + 0x79c) += 1;
        }
    }
    *(f32*)(self + 0x240) = lbl_8054286C;
    for (i = 0; i < 4; i++) {
        self[0x246 + i] = 0;
        self[0x24a + i] = 0;
        if (!Player_IsEnabled(i)) continue;
        self[0x246 + i] = fn_8035AC84(self, i);
        fn_801F317C(self, box);
        py = *(f32*)(self + 0x10);
        f32 c = JMath::sincosTable_.cosShort(*(s16*)(self + 0x230));
        box[1] = (box[1] - py) * __fabsf(c) + py;
        box[3] = (box[3] - py) * __fabsf(c) + py;
        if (fn_8023AAF8(i, box, *(s32*)(self + 0x4), (Vec8035A860*)v8)) {
            d = py - v8[1];
            if (self[0x24e] != 0 && lbl_8054286C == d) {
                d = lbl_8054287C;
            }
            if (self[0x24e] == 0 && __fabsf(d) <= lbl_80542880) {
                d = lbl_8054286C;
            }
            *(f32*)(self + 0x240) += lbl_80542884 * d;
            if (d >= lbl_8054286C) {
                r = 1;
            } else {
                r = -1;
            }
        } else {
            r = 0;
        }
        self[0x24a + i] = r;
        Actor* h = *(Actor**)(self + 0x25c + i * 4);
        if (h == 0) {
            if (fn_8023EFEC(i) && fn_8023EEB4(i) == 'YASI') {
                *(Actor**)(self + 0x25c + i * 4) = ActorPool_GetByHandle(GetActorPool(), fn_8023EF50(i));
            }
        } else if (h->field_11C == 0) {
            *(Actor**)(self + 0x25c + i * 4) = 0;
        } else if (*(s16*)(self + 0x230) == 0) {
            if (!((JGeometry::TVec3f*)&h->field_3C)->isZero() &&
                *(volatile f32*)&h->field_0C.z + *(volatile f32*)&h->field_3C.z < lbl_80542878) {
                dv1 = *(JGeometry::TVec3f*)&h->field_0C;
                dv1 -= *(JGeometry::TVec3f*)(self + 0xc);
                f32 x0 = *(f32*)(self + 0x60);
                f32 y0 = *(f32*)(self + 0x64);
                f32 x1 = *(f32*)(self + 0x68);
                f32 y1 = *(f32*)(self + 0x6c);
                bool inside = false;
                if (dv1.x >= x0 && dv1.y >= y0 && dv1.x < x1 && dv1.y < y1) {
                    inside = true;
                }
                if (inside) {
                    (*(Actor**)(self + 0x25c + i * 4))->v16();
                    *(Actor**)(self + 0x25c + i * 4) = 0;
                    if (dv1.y >= lbl_8054286C) {
                        *(s16*)(self + 0x270) = 0x20;
                    } else {
                        *(s16*)(self + 0x270) = -0x20;
                    }
                    *(s32*)(self + 0x26c) = 200;
                }
            }
        }
    }
    if (*(s32*)(self + 0x250) == -1) {
        for (s32 a = 0; a < 4; a++) {
            if ((s8)self[0x246 + a] != 0) {
                for (s32 b = 0; b < 4; b++) {
                    if ((s8)self[0x246 + b] == 0) {
                        *(s32*)(self + 0x250) = 6;
                        break;
                    }
                }
            }
        }
    }
    if (((s8)self[0x24a] | (s8)self[0x24b] | (s8)self[0x24c] | (s8)self[0x24d]) != 0 &&
        lbl_8054286C != *(f32*)(self + 0x240)) {
        fn_801F0D20(self, 3);
    }
    for (i = 0; i < 4; i++) {
        if (!Player_IsEnabled(i)) continue;
        if ((s8)self[0x246 + i] == 0) continue;
        if (fn_8022D75C((void*)i)) continue;
        if (fn_80230188((void*)i)) continue;
        if (IsPlayerLinked((void*)i)) continue;
        f32 size;
        f32 sn = JMath::sincosTable_.sinShort(*(s16*)(self + 0x230));
        size = __fabsf(sn);
        f32 push = lbl_8054288C * (sn * size);
        if (lbl_8053AAF8[0x7e] != 0 && (s32)((*(u32*)(self + 0x90) >> 7) & 0x1f) >= 2) {
            push = push * lbl_80542890;
        }
        if (self[0x244] == 0) {
            if (*(s32*)(self + 0x258) == 1) {
                vA.x = lbl_8054286C;
                vA.y = lbl_80542894 * push;
                vA.z = lbl_8054286C;
                Player_ApplyPlatformMove(i, &vA);
            }
        } else {
            if (*(s32*)(self + 0x258) == 1) {
                vB.x = lbl_8054286C;
                vB.y = push;
                vB.z = lbl_8054286C;
                Player_ApplyPlatformMove(i, &vB);
            }
        }
    }
    s32 j;
    for (j = 0; j < 4; j++) {
        if ((s8)self[0x24a + j] != 0) {
            for (i = 0; i < 4; i++) {
                u8 t;
                if (!IsPlayerLinked((void*)i) && (s8)self[0x24a + i] == 0 && (s8)(t = self[0x246 + i]) != 0 &&
                    areOpposed(self[0x24a + j], t)) {
                    cv.x = lbl_8054286C;
                    cv.y = lbl_8054286C;
                    cv.z = lbl_80542898;
                    Player_RequestKnockback(i, (f32*)&cv);
                }
            }
        }
    }
    fn_8035AA54(self);
    old = *(s16*)(self + 0x230);
    if (old != 0x3e00 && old != -0x3e00) {
        canTurn = true;
    } else {
        f32 x0 = *(f32*)(self + 0x60);
        f32 y0 = *(f32*)(self + 0x64);
        f32 x1 = *(f32*)(self + 0x68);
        f32 y1 = *(f32*)(self + 0x6c);
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 8; j++) {
                fn_8022E088((void*)i, j, (Vec8035A860*)&dv2);
                dv2 -= *(JGeometry::TVec3f*)(self + 0xc);
                dv2.z = lbl_8054286C;
                bool inside = false;
                if (dv2.x >= x0 && dv2.y >= y0 && dv2.x < x1 && dv2.y < y1) {
                    inside = true;
                }
                if (inside) {
                    canTurn = false;
                    goto turn;
                }
            }
        }
        canTurn = true;
    }
turn:
    if (!canTurn) {
        *(s16*)(self + 0x238) = 0;
    }
    *(s16*)(self + 0x230) += *(s16*)(self + 0x238);
    if (*(s16*)(self + 0x238) > 0 && *(s16*)(self + 0x230) >= 0x3e00) {
        *(s16*)(self + 0x230) = 0x3e00;
        *(s16*)(self + 0x238) = 0;
        *(s16*)(self + 0x23a) = 0;
    } else if (*(s16*)(self + 0x238) < 0 && *(s16*)(self + 0x230) <= -0x3e00) {
        *(s16*)(self + 0x230) = -0x3e00;
        *(s16*)(self + 0x238) = 0;
        *(s16*)(self + 0x23a) = 0;
    } else if (lbl_8054286C == *(f32*)(self + 0x240) && *(s16*)(self + 0x230) * old <= 0) {
        *(s16*)(self + 0x230) = 0;
        *(s16*)(self + 0x238) = 0;
        *(s16*)(self + 0x23a) = 0;
        self[0x245] = 0;
        closePanelTiles(self, 0);
        if (*(s32*)(self + 0x250) == 0) {
            *(s32*)(self + 0x250) = -1;
        }
    }
    if (old == 0 && *(s16*)(self + 0x230) != 0) {
        SpawnParticleEffect(*(s32*)(self + 4), self + 0xc, 0x3de, 0, 0, 0, 0, 1, lbl_80542878);
        SpawnParticleEffect(*(s32*)(self + 4), self + 0xc, 0x3df, 0, 0, 0, 0, 1, lbl_80542878);
        SpawnParticleEffect(*(s32*)(self + 4), self + 0xc, 0x3e0, 0, 0, 0, 0, 1, lbl_80542878);
        SpawnParticleEffect(*(s32*)(self + 4), self + 0xc, 0x3e1, 0, 0, 0, 0, 1, lbl_80542878);
        self[0x245] = 1;
        fillPanelTiles(self, 1);
    }
    if (*(s16*)(self + 0x230) != 0) {
        *(s32*)(self + 0x250) = 0;
    }
    if (*(s16*)(self + 0x230) == 0 &&
        (((s8)self[0x246] | (s8)self[0x247] | (s8)self[0x248] | (s8)self[0x249]) != 0 || *(s32*)(self + 0x26c) != 0)) {
        if (*(s32*)(self + 0x26c) != 0) {
            *(s16*)(self + 0x23c) += *(s16*)(self + 0x270);
            if (*(s16*)(self + 0x23c) >= 0xc80 || *(s16*)(self + 0x23c) < -0xc80) {
                *(s16*)(self + 0x23e) *= -1;
            }
        } else {
            *(s16*)(self + 0x23c) += *(s16*)(self + 0x23e);
            if (*(s16*)(self + 0x23c) >= 0x640 || *(s16*)(self + 0x23c) < -0x640) {
                *(s16*)(self + 0x23e) *= -1;
            }
        }
    } else {
        *(s16*)(self + 0x23c) = 0;
    }
}
#pragma opt_lifetimes reset
extern "C" void state2__11Unk8035A1D4Fv(u8* self) {
    Vec8035A860 cv;
    f32 box[4];
    f32 v8[2];
    f32 d;
    f32 py;
    s32 k;
    s8 r;

    if (self[0x245] != 0) {
        u8* p = fn_801902C0();
        if (*(s32*)(p + 0x79c) < 0x10) {
            f32* v = (f32*)(p + *(s32*)(p + 0x79c) * 0x18 + 0x61c);
            v[0] = *(f32*)(self + 0xc);
            v[1] = *(f32*)(self + 0x10);
            v[2] = *(f32*)(self + 0x14);
            p[*(s32*)(p + 0x79c) * 0x18 + 0x628] = 0;
            *(s32*)(p + 0x79c) += 1;
        }
    }
    *(f32*)(self + 0x240) = lbl_8054286C;
    for (s32 i = 0; i < 4; i++) {
        self[0x246 + i] = 0;
        self[0x24a + i] = 0;
        if (!Player_IsEnabled(i)) continue;
        self[0x246 + i] = fn_8035AE9C(self, (void*)i);
        fn_801F317C(self, box);
        py = *(f32*)(self + 0x10);
        f32 c = JMath::sincosTable_.cosShort(*(s16*)(self + 0x230));
        box[1] = (box[1] - py) * __fabsf(c) + py;
        box[3] = (box[3] - py) * __fabsf(c) + py;
        if (fn_8023AAF8(i, box, *(s32*)(self + 0x4), (Vec8035A860*)v8)) {
            d = py - v8[1];
            if (self[0x24e] != 0 && lbl_8054286C == d) {
                d = lbl_8054287C;
            }
            if (self[0x24e] == 0 && __fabsf(d) <= lbl_80542880) {
                d = lbl_8054286C;
            }
            *(f32*)(self + 0x240) += lbl_80542884 * d;
            if (d >= lbl_8054286C) {
                r = 1;
            } else {
                r = -1;
            }
        } else {
            r = 0;
        }
        self[0x24a + i] = r;
    }
    if (((s8)self[0x24a] | (s8)self[0x24b] | (s8)self[0x24c] | (s8)self[0x24d]) != 0 &&
        lbl_8054286C != *(f32*)(self + 0x240)) {
        fn_801F0D20(self, 3);
    }
    applyRotationCounter803597EC(self, k);
    for (s32 a = 0; a < 4; a++) {
        if ((s8)self[0x24a + a] != 0) {
            for (s32 b = 0; b < 4; b++) {
                u8 t;
                if (!IsPlayerLinked((void*)b) && (s8)self[0x24a + b] == 0 && (s8)(t = self[0x246 + b]) != 0 &&
                    areOpposed(self[0x24a + a], t)) {
                    cv.x = lbl_8054286C;
                    cv.y = lbl_8054286C;
                    cv.z = lbl_80542898;
                    Player_RequestKnockback(b, (f32*)&cv);
                }
            }
        }
    }
    if (lbl_8054286C != *(f32*)(self + 0x240)) {
        if (lbl_8053AAF8[0x7e] == 0) {
            if (*(f32*)(self + 0x240) > lbl_8054286C) {
                *(f32*)(self + 0x240) = lbl_8054289C;
            } else {
                *(f32*)(self + 0x240) = lbl_805428A0;
            }
        } else {
            if (*(f32*)(self + 0x240) > lbl_8054286C) {
                *(f32*)(self + 0x240) = lbl_80542898;
            } else {
                *(f32*)(self + 0x240) = lbl_805428A4;
            }
        }
        *(s16*)(self + 0x23a) = (s16)*(f32*)(self + 0x240);
    } else {
        *(s16*)(self + 0x23a) = (s16)((-(lbl_8054287C * (f32)*(s16*)(self + 0x238)) - lbl_805428A8 * (f32)*(s16*)(self + 0x230)) / lbl_805428AC);
    }
    *(s16*)(self + 0x238) += *(s16*)(self + 0x23a);
    s16 old = *(s16*)(self + 0x230);
    *(s16*)(self + 0x230) = old + *(s16*)(self + 0x238);
    if ((s32)((*(u32*)(self + 0x90) >> 7) & 0x1f) == 2) {
        if (*(s16*)(self + 0x230) <= -0x3e00) {
            *(s16*)(self + 0x230) = -0x3e00;
            *(s16*)(self + 0x238) = 0;
            *(s16*)(self + 0x23a) = 0;
        } else if (*(s16*)(self + 0x230) >= 0) {
            *(s16*)(self + 0x230) = 0;
            *(s16*)(self + 0x238) = 0;
            *(s16*)(self + 0x23a) = 0;
            self[0x245] = 0;
            openPanelTiles(self, 0);
        }
    } else {
        if (*(s16*)(self + 0x230) >= 0x3e00) {
            *(s16*)(self + 0x230) = 0x3e00;
            *(s16*)(self + 0x238) = 0;
            *(s16*)(self + 0x23a) = 0;
        } else if (*(s16*)(self + 0x230) <= 0) {
            *(s16*)(self + 0x230) = 0;
            *(s16*)(self + 0x238) = 0;
            *(s16*)(self + 0x23a) = 0;
            self[0x245] = 0;
            fillPanelTiles(self, 0);
        }
    }
    if (old == 0 && *(s16*)(self + 0x230) != 0) {
        SpawnParticleEffect(*(s32*)(self + 4), self + 0xc, 0x3de, 0, 0, 0, 0, 1, lbl_80542878);
        SpawnParticleEffect(*(s32*)(self + 4), self + 0xc, 0x3df, 0, 0, 0, 0, 1, lbl_80542878);
        SpawnParticleEffect(*(s32*)(self + 4), self + 0xc, 0x3e0, 0, 0, 0, 0, 1, lbl_80542878);
        SpawnParticleEffect(*(s32*)(self + 4), self + 0xc, 0x3e1, 0, 0, 0, 0, 1, lbl_80542878);
        self[0x245] = 1;
        fillPanelTiles(self, 1);
    }
}
extern "C" void fn_801F0D20(u8* self, s32 i);
extern "C" bool fn_8022D75C(void*);
extern "C" bool fn_80230188(void*);
extern "C" bool IsPlayerLinked(void*);
extern "C" void Player_ApplyPlatformMove(s32, Vec8035A860*);
extern "C" void Player_RequestKnockback(s32, f32*);
extern "C" u8 fn_80235448(s32 i);
// Update the platform's rotation from player contacts and stop it at the next horizontal position.
extern "C" void state1__11Unk8035A1D4Fv(u8* actor) {
    u8* self;
    u8* playerSlot;
    s32 playerFlags;
    s32 i;
    s32 contactPlayer;
    s32 otherPlayer;
    s16 angularVelocity;
    s16 angle;
    f32 impulse[3];
    f32 collisionBox[4];
    f32 contactOffsetY;
    f32 pivotY;
    f32 contactPosition[2];

    self = actor;
    playerFlags = 0;
    *(f32*)(self + 0x240) = lbl_8054286C;
    *(u8*)(self + 0x24e) = 0;
    if (*(s32*)(self + 0x254) != 0) {
        *(s32*)(self + 0x254) -= 1;
        if (*(s32*)(self + 0x254) == 0) {
            fn_801F0D20(self, 3);
        }
    }
    for (i = 0; i < 4; i++) {
        playerSlot = self + i;
        playerSlot[0x246] = 0;
        playerSlot[0x24a] = 0;
        if (Player_IsEnabled(i)) {
            playerSlot[0x246] = fn_8035AE9C(self, (void*)i);
            if (fn_80235448(i) && (s8)playerSlot[0x246] != 0) {
                *(u8*)(self + 0x24e) |= 1 << i;
            }
        }
        fn_801F317C(self, collisionBox);
        angle = *(s16*)(self + 0x230);
        pivotY = *(f32*)(self + 0x10);
        f32 cosAngle = JMath::sincosTable_.mTable[(u16)angle >> 5].second;
        collisionBox[1] = (collisionBox[1] - pivotY) * __fabsf(cosAngle) + pivotY;
        collisionBox[3] = (collisionBox[3] - pivotY) * __fabsf(cosAngle) + pivotY;
        s32 contactSide;
        if (fn_8023AAF8(i, collisionBox, *(s32*)(self + 4), (Vec8035A860*)contactPosition)) {
            contactOffsetY = pivotY - contactPosition[1];
            if (self[0x24e] != 0 && lbl_8054286C == contactOffsetY) contactOffsetY = lbl_8054287C;
            if (self[0x24e] == 0 && __fabs(contactOffsetY) <= lbl_80542880) contactOffsetY = lbl_8054286C;
            *(f32*)(self + 0x240) += lbl_80542884 * contactOffsetY;
            contactSide = contactOffsetY >= lbl_8054286C ? 1 : -1;
        } else {
            contactSide = 0;
        }
        playerSlot[0x24a] = contactSide;
        playerFlags |= *(u8*)(self + 0x24e);
        playerFlags |= (s8)playerSlot[0x24a] << i;
    }
    if (playerFlags != 0) {
        if (*(s16*)(self + 0x238) == 0 && lbl_8054286C != *(f32*)(self + 0x240)) {
            spawnGridTimed(self, lbl_80542868[1], 1, 30, playerFlags);
        }
        if (*(f32*)(self + 0x240) > lbl_8054286C) {
            *(s16*)(self + 0x238) = 0x200;
        } else if (*(f32*)(self + 0x240) < lbl_8054286C) {
            *(s16*)(self + 0x238) = -0x200;
        }
    }
    applyRotationCounter803597EC(self, contactPlayer);
    for (contactPlayer = 0; contactPlayer < 4; contactPlayer++) {
        if ((s8)self[0x24a + contactPlayer] != 0) {
            for (otherPlayer = 0; otherPlayer < 4; otherPlayer++) {
                u8 otherSide;
                if (!IsPlayerLinked((void*)otherPlayer) && (s8)self[0x24a + otherPlayer] == 0 && (s8)(otherSide = self[0x246 + otherPlayer]) != 0 &&
                    areOpposed(self[0x24a + contactPlayer], otherSide)) {
                    impulse[0] = lbl_8054286C;
                    impulse[1] = lbl_8054286C;
                    impulse[2] = lbl_80542898;
                    Player_RequestKnockback(otherPlayer, impulse);
                }
            }
        }
    }
    angle = *(s16*)(self + 0x230);
    *(s16*)(self + 0x230) = angle + *(s16*)(self + 0x238);
    angularVelocity = *(s16*)(self + 0x238);
    if (angularVelocity < 0) {
        if ((angle > 0x4000 && *(s16*)(self + 0x230) <= 0x4000) ||
            (angle >= -0x4000 && *(s16*)(self + 0x230) < -0x4000)) self[0x244] ^= 1;
    } else if (angularVelocity > 0) {
        if ((angle <= 0x4000 && *(s16*)(self + 0x230) > 0x4000) ||
            (angle < -0x4000 && *(s16*)(self + 0x230) >= -0x4000)) self[0x244] ^= 1;
    }
    if (*(s16*)(self + 0x230) == 0 || *(s16*)(self + 0x230) == -0x8000) {
        if (*(s16*)(self + 0x238) != 0) {
            spawnGridWithCooldown(self, 0, playerFlags);
        }
        *(s16*)(self + 0x238) = 0;
    }
}

#pragma optimization_level 3
extern "C" void fn_80359E18(u8* self)
{
    DrawRec rec;
    Mtx mtx;
    mtx[0][3] = lbl_8054286C;
    mtx[1][3] = lbl_8054286C;
    mtx[2][3] = lbl_8054286C;
    if ((s32)((*(u32*)(self + 0x90) >> 7) & 0x1f) == 4 && *(s16*)(self + 0x230) == 0) {
        rotationEuler80359E18(mtx, *(s16*)(self + 0x23c), 0, 0, 1.0f);
    } else {
        rotationEuler80359E18(mtx, *(s16*)(self + 0x230), 0, 0, 1.0f);
    }
    rec.w18 = mtx;
    rec.b21 = 1;
    rec.b1d = -2;
    rec.b25 = 1;
    if ((s32)(*(u32*)(self + 0x90) & 0x7f) == 1) rec.b24 = 1;
    u32 resource = lbl_8053A1B8[*(u32*)(self + 0x90) & 0x7f];
    if (*(s32*)(self + 4) < 8) {
        void* texture = (*(ResMgr8035B0E0**)(lbl_8053AAF8 + 0xa4))->vf18('TIMG', resource);
        fn_802F745C(*(void**)((u8*)lbl_8053AB10 + 0x20), self + 0xc, texture, &rec);
    }
    if ((s32)((*(u32*)(self + 0x90) >> 7) & 0x1f) < 2) {
        *(s8*)&rec.b1c = -1;
        rec.b1d = -2;
        mtx[0][3] = lbl_8054286C;
    mtx[1][3] = lbl_8054286C;
    mtx[2][3] = lbl_8054286C;
        mtx[0][0] = 1.5f;
        mtx[0][1] = lbl_8054286C;
        mtx[0][2] = lbl_8054286C;
        mtx[1][0] = lbl_8054286C;
        mtx[1][1] = 1.5f;
        mtx[1][2] = lbl_8054286C;
        mtx[2][0] = lbl_8054286C;
        mtx[2][1] = lbl_8054286C;
        mtx[2][2] = 1.5f;
        rec.w18 = mtx;
        void* texture = (*(ResMgr8035B0E0**)(lbl_8053AAF8 + 0xa4))->vf18('TIMG', (u32)lbl_804724E0);
        JGeometry::TVec3<f32> pos;
        pos.set(*(f32*)(self + 0xc), *(f32*)(self + 0x10), lbl_8054286C);
        if (*(s32*)(self + 4) < 8) {
            fn_802F745C(*(void**)((u8*)lbl_8053AB10 + 0x20), &pos, texture, &rec);
        }
    }
}
#pragma optimization_level reset
extern "C" void fn_8035A1D4(Unk8035A1D4* self) {
    u32 v = *(u32*)((u8*)self + 0x90);
    (self->*lbl_804AD30C[(v >> 7) & 0x1f])();
}

extern "C" const f32 lbl_805428AC;
extern "C" const f32 lbl_805428BC;
extern "C" const f32 lbl_805428C0;
#pragma peephole off
extern "C" void state0__11Unk8035A1D4Fv(u8* self) {
    f32 cv[3];
    f32 box[4];
    f32 tmp[2];
    u8* p;
    s32 a;
    s32 flags;
    f32 py;
    s16 vel;
    s16 old;
    f32 dy;

    p = self;
    *(f32*)(p + 0x240) = lbl_8054286C;
    for (s32 i = 0; i < 4; i++) {
        s32 r;
        p[0x246 + i] = 0;
        p[0x24a + i] = 0;
        if (Player_IsEnabled(i)) {
            p[0x246 + i] = fn_8035AE9C(p, (void*)i);
            fn_801F317C(p, box);
            py = *(f32*)(p + 0x10);
            f32 c = JMath::sincosTable_.cosShort(*(s16*)(p + 0x230));
            box[1] = (box[1] - py) * __fabsf(c) + py;
            box[3] = (box[3] - py) * __fabsf(c) + py;
            if (fn_8023AAF8(i, box, *(s32*)(p + 4), (Vec8035A860*)tmp)) {
                dy = py - tmp[1];
                if (p[0x24e] != 0 && lbl_8054286C == dy) dy = lbl_8054287C;
                if (p[0x24e] == 0 && __fabs(dy) <= lbl_80542880) dy = lbl_8054286C;
                *(f32*)(p + 0x240) += lbl_80542884 * dy;
                r = dy >= lbl_8054286C ? 1 : -1;
            } else {
                r = 0;
            }
            p[0x24a + i] = r;
        }
    }

    flags = (s8)p[0x24a] | (s8)p[0x24b] | (s8)p[0x24c] | (s8)p[0x24d];
    if (flags != 0 && lbl_8054286C != *(f32*)(p + 0x240)) {
        fn_801F0D20(p, 3);
    }

    applyRotationCounter803597EC(p, a);

    for (s32 m = 0; m < 4; m++) {
        if ((s8)p[0x24a + m] != 0) {
            for (s32 n = 0; n < 4; n++) {
                u8 t;
                if (!IsPlayerLinked((void*)n) && (s8)p[0x24a + n] == 0 && (s8)(t = p[0x246 + n]) != 0 &&
                    areOpposed(p[0x24a + m], t)) {
                    cv[0] = lbl_8054286C;
                    cv[1] = lbl_8054286C;
                    cv[2] = lbl_80542898;
                    Player_RequestKnockback(n, cv);
                }
            }
        }
    }

    if (p[0x244] == 0) {
        *(s16*)(p + 0x23a) = (s16)((*(f32*)(p + 0x240) - lbl_805428BC * (f32)*(s16*)(p + 0x238) - lbl_805428C0 * (f32)*(s16*)(p + 0x230)) / lbl_805428AC);
    }
    else if (*(s16*)(p + 0x230) > 0) {
        *(s16*)(p + 0x23a) = (s16)((*(f32*)(p + 0x240) - lbl_805428BC * (f32)*(s16*)(p + 0x238) - lbl_805428C0 * (f32)(*(s16*)(p + 0x230) - 0x8000)) / lbl_805428AC);
    } else {
        *(s16*)(p + 0x23a) = (s16)((*(f32*)(p + 0x240) - lbl_805428BC * (f32)*(s16*)(p + 0x238) - lbl_805428C0 * (f32)(*(s16*)(p + 0x230) + 0x8000)) / lbl_805428AC);
    }
    if (*(s16*)(p + 0x238) == 0 && *(s16*)(p + 0x23a) != 0) {
        openPanelTiles(p, 1);
    }
    *(s16*)(p + 0x238) += *(s16*)(p + 0x23a);
    old = *(s16*)(p + 0x230);
    *(s16*)(p + 0x230) = old + *(s16*)(p + 0x238);
    vel = *(s16*)(p + 0x238);
    if (vel < 0) {
        if ((old > 0x4000 && *(s16*)(p + 0x230) <= 0x4000) ||
            (old >= -0x4000 && *(s16*)(p + 0x230) < -0x4000)) p[0x244] ^= 1;
    } else if (vel > 0) {
        if ((old <= 0x4000 && *(s16*)(p + 0x230) > 0x4000) ||
            (old < -0x4000 && *(s16*)(p + 0x230) >= -0x4000)) p[0x244] ^= 1;
    }
}
#pragma peephole reset
extern "C" Vec8035A860* GetPlayerPosition(void*);
extern "C" void fn_8022BE24(void*, Vec8035A860*);
extern "C" unsigned char sincosTable___5JMath[];
static inline bool boxContains8035A860(const JGeometry::TBox2f& box, const JGeometry::TVec3f& p) {
    return p.x >= box.i.x && p.y >= box.i.y && p.x < box.f.x && p.y < box.f.y;
}
static inline bool hitsTiltedBox(u8* self, const JGeometry::TVec3f& p) {
    JGeometry::TBox2f box = *(JGeometry::TBox2f*)(self + 0x60);
    f32 c = __fabsf(JMath::sincosTable_.cosShort(*(s16*)(self + 0x230)));
    box.i.y *= c;
    box.f.y *= c;
    return p.x >= box.i.x && p.y >= box.i.y && p.x < box.f.x && p.y < box.f.y;
}
#pragma opt_propagation off
extern "C" void fn_8035A860(u8* self, void* obj, f32 speed) {
    Vec8035A860 sc;
    JGeometry::TVec3f d;
    d = *(JGeometry::TVec3f*)GetPlayerPosition(obj);
    JGeometry::TBox2f box = *(JGeometry::TBox2f*)(self + 0x60);
    box.i.x += 10.0f;
    box.f.x -= 10.0f;
    d -= *(JGeometry::TVec3f*)(self + 0xc);
    d.z = 0.0f;
    u32 inside = boxContains8035A860(box, d);
    bool hit = inside != 0;
    if (hit) {
        s16 ang = *(s16*)(self + 0x230);
        f32 cs = JMath::sincosTable_.mTable[(u16)ang >> 5].second;
        f32 sn = JMath::sincosTable_.mTable[(u16)ang >> 5].first;
        f32 absSn = __fabsf(sn);
        f32 sp = __fabsf(speed);
        f32 h = *(f32*)(self + 0x6c);
        f32 s = 0.5f * absSn;
        s *= sp / (h * __fabsf(cs));
        if (s > 0.5f) s = 0.5f;
        f32 r;
        if (*(u8*)(self + 0x244) == 0) {
            if ((f32)*(s16*)(self + 0x230) * speed >= 0.0f) r = 1.0f - s;
            else r = 1.0f + s;
        } else {
            if ((f32)*(s16*)(self + 0x230) * speed >= 0.0f) r = 1.0f + s;
            else r = 1.0f - s;
        }
        sc.x = r;
        sc.y = 1.0f;
        sc.z = r;
        fn_8022BE24(obj, &sc);
    }
}
#pragma opt_propagation reset
extern "C" u8* lbl_8053AAF8;
extern "C" s32 fn_8022CAF8(s32);
// All four corner flags are set and the tilt speed is small.
static inline u8 isPressedAndResting(u8* self) {
    u8 resting = 0;
    u8 set = 0;
    if (*(s8*)(self + 0x246) != 0 && *(s8*)(self + 0x247) != 0 && *(s8*)(self + 0x248) != 0 && *(s8*)(self + 0x249) != 0) {
        set = 1;
    }
    if (set && __fabsf(*(f32*)(self + 0x240)) < 33.0f) {
        resting = 1;
    }
    return resting;
}

extern "C" void fn_8035AA54(u8* self) {
    s32 flipped = 0;
    u8 resting = isPressedAndResting(self);
    u8 flip = resting;
    if (lbl_8053AAF8[0x7e] == 0) {
        flip = resting & (fn_8022CAF8(0) == 1);
    }
    if (*(f32*)(self + 0x240) != 0.0f) {
        if (flip || *(s32*)(self + 0x250) > 0) {
            if (lbl_8053AAF8[0x7e] == 0) {
                if (*(f32*)(self + 0x240) > 0.0f) {
                    *(f32*)(self + 0x240) = -1500.0f;
                } else {
                    *(f32*)(self + 0x240) = 1500.0f;
                }
            } else {
                if (*(f32*)(self + 0x240) > 0.0f) {
                    *(f32*)(self + 0x240) = -10.0f;
                } else {
                    *(f32*)(self + 0x240) = 10.0f;
                }
            }
            flipped = 1;
        } else {
            if (lbl_8053AAF8[0x7e] == 0) {
                if (*(f32*)(self + 0x240) > 0.0f) {
                    *(f32*)(self + 0x240) = 1500.0f;
                } else {
                    *(f32*)(self + 0x240) = -1500.0f;
                }
            } else {
                if (*(f32*)(self + 0x240) > 0.0f) {
                    *(f32*)(self + 0x240) = 10.0f;
                } else {
                    *(f32*)(self + 0x240) = -10.0f;
                }
            }
        }
        *(s16*)(self + 0x23a) = (s16)*(f32*)(self + 0x240);
    } else {
        *(s16*)(self + 0x23a) = (s16)((-(0.1f * (f32)*(s16*)(self + 0x238)) - 0.01f * (f32)*(s16*)(self + 0x230)) / 15.0f);
    }
    *(s16*)(self + 0x238) += *(s16*)(self + 0x23a);
    if (flipped) {
        *(f32*)(self + 0x240) = 0.0f;
    }
}
extern "C" s8 fn_8035AC84(u8* self, s32 i) {
    if (fn_8022D75C((void*)i)) return 0;
    if (fn_80230188((void*)i)) return 0;
    s32 room = *(s32*)(self + 0x4);
    s32 playerRoom = GetPlayerRoom((void*)i);
    if (playerRoom != room) return 0;
    if (GetPlayerPosition((void*)i)->z > 0.0f) {
        fn_8022DF48((void*)i);
        return 0;
    }
    for (s32 j = 0; j < 8; j++) {
        if ((*(s16*)(self + 0x230) >= 0x3c00 && *(s16*)(self + 0x230) <= 0x4400) || (*(s16*)(self + 0x230) <= -0x3c00 && *(s16*)(self + 0x230) >= -0x4400)) return 0;
        JGeometry::TVec3f pos;
        fn_8022E088((void*)i, j, (Vec8035A860*)&pos);
        pos.sub(*(JGeometry::TVec3f*)(self + 0xc));
        pos.z = 0.0f;
        if (hitsTiltedBox(self, pos)) {
            fn_8022DF48((void*)i);
            f32 dy = *(f32*)(self + 0x10) - GetPlayerPosition((void*)i)->y;
            if (0.0f == dy) dy = lbl_8054287C;
            *(f32*)(self + 0x240) += dy;
            fn_8035A860(self, (void*)i, dy);
            if (dy >= 0.0f) return 1;
            return -1;
        }
    }
    return 0;
}
#pragma opt_lifetimes reset
extern "C" bool fn_8022D75C(void*);
extern "C" bool fn_80230188(void*);
extern "C" s32 GetPlayerRoom(void*);
extern "C" void fn_8022DF48(void*);
extern "C" void fn_8022E088(void*, s32, Vec8035A860*);
extern "C" bool IsPlayerLinked(void*);
extern "C" void Player_ApplyPlatformMove(s32, Vec8035A860*);
extern "C" void Player_RequestKnockback(s32, f32*);
extern "C" s32 fn_8035AE9C(u8* self, void* obj) {
    if (fn_8022D75C(obj)) return 0;
    if (fn_80230188(obj)) return 0;
    s32 room = *(s32*)(self + 0x4);
    s32 playerRoom = GetPlayerRoom(obj);
    if (playerRoom != room) return 0;
    if (GetPlayerPosition(obj)->z > 0.0f) {
        fn_8022DF48(obj);
        return 0;
    }
    for (s32 i = 0; i < 8; i++) {
        if ((*(s16*)(self + 0x230) >= 0x3c00 && *(s16*)(self + 0x230) <= 0x4400) || (*(s16*)(self + 0x230) <= -0x3c00 && *(s16*)(self + 0x230) >= -0x4400)) return 0;
        JGeometry::TVec3f pos;
        fn_8022E088(obj, i, (Vec8035A860*)&pos);
        pos.sub(*(JGeometry::TVec3f*)(self + 0xc));
        pos.z = 0.0f;
        if (hitsTiltedBox(self, pos)) {
            fn_8022DF48(obj);
            f32 dy = *(f32*)(self + 0x10) - GetPlayerPosition(obj)->y;
            if (self[0x24e] != 0 && 0.0f == dy) dy = lbl_8054287C;
            if (self[0x24e] == 0 && __fabsf(dy) <= lbl_80542880) dy = 0.0f;
            *(f32*)(self + 0x240) += dy;
            fn_8035A860(self, obj, dy);
            if (dy >= 0.0f) return 1;
            return -1;
        }
    }
    return 0;
}

extern "C" u32 lbl_8053A1B8[2];
extern "C" u32 lbl_8053A1B8[2];
extern "C" void fn_8035B0E0(u8* self) {
    *(void**)(self + 0x234) = (*(ResMgr8035B0E0**)(lbl_8053AAF8 + 0xa4))->vf18(0x3f3f3f3f, lbl_8053A1B8[*(u32*)(self + 0x90) & 0x7f]);
    ((JGeometry::TBox2f*)(self + 0x60))->set(-(*(u16**)(self + 0x234))[1] / 2, -(*(u16**)(self + 0x234))[2] / 2, (*(u16**)(self + 0x234))[1] / 2, (*(u16**)(self + 0x234))[2] / 2);
    *(s32*)(self + 0x108) = 0;
    *(s16*)(self + 0x230) = 0;
    *(s16*)(self + 0x238) = 0;
    *(s16*)(self + 0x23a) = 0;
    *(s16*)(self + 0x23c) = 0;
    *(s16*)(self + 0x23e) = 24;
    *(f32*)(self + 0x240) = lbl_8054286C;
    self[0x244] = 0;
    self[0x245] = 0;
    self[0x24e] = 0;
    for (int i = 0; i < 4; i++) {
        self[0x246 + i] = 0;
        self[0x24a + i] = 0;
    }
    *(s32*)(self + 0x250) = 0;
    *(s32*)(self + 0x26c) = 0;
    for (int i = 0; i < 8; i++) {
        *(s32*)(self + 0x25c + i * 4) = 0;
    }
    spawnGridState(self, lbl_80542868[0], 0);
}

#include "JSystem/JAudio/JASFakeMatchFSA.h"

