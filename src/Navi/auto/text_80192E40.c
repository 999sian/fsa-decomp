#include "types.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/J3D/J3DPacket.h"
#include "JSystem/J3D/J3DTransform.h"
#include "JSystem/J3D/J3DSys.h"
#include "JSystem/J3D/J3DModel.h"
#include "JSystem/J3D/J3DMtxBuffer.h"
#include "JSystem/J3D/J3DShape.h"
#include "JSystem/J3D/J3DMaterial.h"

typedef struct {
    u32 a;
    u32 b;
    u32 c;
} NaviEntry12;

typedef struct {
    f32 v[9];
} NaviEntry36;

extern u32 lbl_802FF6B8;

// g_j3dSys as the JSystem class it is.
#define NAVI_J3DSYS (*(J3DSys*)g_j3dSys)
extern NaviEntry12 sMtxLoadPipeline__11J3DShapeMtx[];
extern "C" void fn_801937C8(void* e, s32 idx);
extern "C" void fn_801E10DC(void* p, s32 idx, NaviEntry12 tmp);
extern void* lbl_80299E10[];

// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x80192e40-0x80196184 (91 functions). split_file divides it into the game's real files.

extern void* lbl_80299E38[];
extern "C" void fn_8015AB1C(void* ptr);
extern void* lbl_80299A78[];
extern void* lbl_80299A8C[];
extern "C" void fn_801DF0BC(u32 a, u32 b);
extern "C" void fn_801969C8(u32 a);
extern "C" void fn_80194830(u32* a);
extern "C" void* fn_8015AA60(u32 size, u32 align);
extern "C" void* fn_8015A90C(u32 size);
extern u32 lbl_802FF6E0;
struct VObj_801941F8 {
    virtual void vf0(void);
    virtual void vf1(void);
    virtual void vf2(void);
    virtual void vf3(void);
    virtual void vf4(void);
    virtual void vf5(void);
    virtual void vf6(void);
};
extern "C" void fn_80192E40(u32* p) {
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    p[4] = 0;
    p[5] = 0;
    p[6] = 0;
    p[7] = 0;
    p[8] = 0;
    p[9] = 0;
    p[10] = 0;
    p[11] = 0;
    p[12] = 0;
    p[13] = 0;
    p[14] = 0;
    p[15] = 0;
    p[16] = 0;
    p[17] = 0;
    p[18] = 0;
    *(u8*)(p + 19) = 0;
    p[20] = 4;
    *(u8*)(p + 21) = 0;
    p[22] = 4;
}

extern "C" void fn_80192EA8(u32* p, u32* src) {
    p[0] = (u32)src;
    p[1] = src[6];
    p[3] = src[7];
    p[5] = src[9];
    p[2] = 0;
    p[4] = 0;
    p[6] = 0;
    p[7] = src[6];
    p[9] = src[7];
    p[8] = 0;
    p[10] = 0;
    p[11] = p[1];
    p[12] = p[3];
    p[13] = p[5];
}

extern "C" void fn_80192F08(u32* p) {
    p[0] = 0;
    p[2] = 0;
    p[1] = 0;
    p[4] = 0;
    p[3] = 0;
    p[6] = 0;
    p[5] = 0;
    p[8] = 0;
    p[7] = 0;
    p[10] = 0;
    p[9] = 0;
    p[11] = 0;
    p[12] = 0;
    p[13] = 0;
    p[11] = p[1];
    p[12] = p[3];
    p[13] = p[5];
}

extern "C" void* fn_80192F60(void* ptr, s16 param_2) {
    if (ptr != nullptr && param_2 > 0) {
        fn_8015AB1C(ptr);
    }
    return ptr;
}

// J3DVertexBuffer::setArray; J3DVertexBuffer is a file of its own in the original: J3DPacket calls it.
#pragma dont_inline on
extern "C" void fn_80192F9C(u32* p) {
    extern u32 g_j3dSys[];
    u32 a = p[11];
    u32 b = p[12];
    u32 c = p[13];
    g_j3dSys[67] = a;
    g_j3dSys[68] = b;
    g_j3dSys[69] = c;
}
#pragma dont_inline reset

extern "C" void fn_80192FC0(void* p) {
    *(s16*)p = 0;
    *(u32*)((u8*)p + 0x4) = 0;
    *(u32*)((u8*)p + 0x8) = 0;
}

extern "C" void* fn_80192FD4(void* ptr, s16 param_2) {
    if (ptr != nullptr && param_2 > 0) {
        fn_8015AB1C(ptr);
    }
    return ptr;
}

extern "C" void fn_80193010(f32* m) {
    f32 sx = (m[0] * m[0] + m[4] * m[4]) + m[8] * m[8];
    f32 sy = (m[1] * m[1] + m[5] * m[5]) + m[9] * m[9];
    f32 sz = (m[2] * m[2] + m[6] * m[6]) + m[10] * m[10];
    if (sx > 0.0f) {
        sx = sx * __frsqrte(sx);
    }
    if (sy > 0.0f) {
        sy = sy * __frsqrte(sy);
    }
    if (sz > 0.0f) {
        sz = sz * __frsqrte(sz);
    }
    m[0] = sx;
    m[1] = 0.0f;
    m[2] = 0.0f;
    m[4] = 0.0f;
    m[5] = sy;
    m[6] = 0.0f;
    m[8] = 0.0f;
    m[9] = 0.0f;
    m[10] = sz;
}

extern "C" void fn_801C692C(const Vec* src, Vec* dst);
#pragma fp_contract off
extern "C" void fn_80193100(f32* m) {
    f32 x = m[0] * m[0] + m[4] * m[4] + m[8] * m[8];
    f32 z = m[2] * m[2] + m[6] * m[6] + m[10] * m[10];
    if (x > 0.0f) {
        x = JMAFastSqrt(x);
    }
    if (z > 0.0f) {
        z = JMAFastSqrt(z);
    }
    Vec vec = { 0.0f, -m[9], m[5] };
    fn_801C692C(&vec, &vec);
    m[0] = x;
    m[2] = 0.0f;
    m[4] = 0.0f;
    m[6] = vec.y * z;
    m[8] = 0.0f;
    m[10] = vec.z * z;
}
#pragma fp_contract reset

// J3DTransform's functions are in a file of their own in the original: J3DShapeMtx calls this one.
#pragma dont_inline on
extern "C" s32 fn_8019323C(f32 (*m)[4], f32* out) {
    f32 c00 = m[1][1] * m[2][2] - m[1][2] * m[2][1];
    f32 c01 = m[1][2] * m[2][0] - m[1][0] * m[2][2];
    f32 c02 = m[1][0] * m[2][1] - m[1][1] * m[2][0];
    f32 c10 = m[0][2] * m[2][1] - m[0][1] * m[2][2];
    f32 c11 = m[0][0] * m[2][2] - m[0][2] * m[2][0];
    f32 c12 = m[0][1] * m[2][0] - m[0][0] * m[2][1];
    f32 c20 = m[0][1] * m[1][2] - m[0][2] * m[1][1];
    f32 c21 = m[0][2] * m[1][0] - m[0][0] * m[1][2];
    f32 c22 = m[0][0] * m[1][1] - m[0][1] * m[1][0];
    f32 det = m[0][0] * c00 + m[1][0] * c10 + m[2][0] * c20;
    if (det == 0.0f) {
        return 0;
    }
    f32 invDet = 1.0f / det;
    out[0] = c00 * invDet;
    out[1] = c01 * invDet;
    out[2] = c02 * invDet;
    out[3] = c10 * invDet;
    out[4] = c11 * invDet;
    out[5] = c12 * invDet;
    out[6] = c20 * invDet;
    out[7] = c21 * invDet;
    out[8] = c22 * invDet;
    return 1;
}
#pragma dont_inline reset

#pragma fp_contract off
extern "C" void fn_80193304(u8* p, f32* out) {
    extern u8 lbl_802F0BC0[];
    u32 ia = ((s32)*(s16*)(p + 0xe) >> 2) & 0x3FF8;
    u32 ib = ((s32)*(s16*)(p + 0x10) >> 2) & 0x3FF8;
    u32 ic = ((s32)*(s16*)(p + 0xc) >> 2) & 0x3FF8;
    f32 sa = *(f32*)(lbl_802F0BC0 + ia);
    f32 ca = *(f32*)(lbl_802F0BC0 + ia + 4);
    f32 sb = *(f32*)(lbl_802F0BC0 + ib);
    f32 cb = *(f32*)(lbl_802F0BC0 + ib + 4);
    f32 sc = *(f32*)(lbl_802F0BC0 + ic);
    f32 cc = *(f32*)(lbl_802F0BC0 + ic + 4);
    out[8] = -sa;
    out[0] = cb * ca;
    out[4] = sb * ca;
    out[9] = ca * sc;
    out[10] = ca * cc;
    out[1] = sc * cb * sa - cc * sb;
    out[6] = cc * sb * sa - sc * cb;
    out[2] = sb * sc + cc * cb * sa;
    out[5] = cc * cb + sc * sb * sa;
    out[3] = *(f32*)(p + 0x14);
    out[7] = *(f32*)(p + 0x18);
    out[11] = *(f32*)(p + 0x1c);
}
#pragma fp_contract reset

#pragma fp_contract off
extern "C" void fn_801933DC(u32 a, u32 b, u32 c, f32* out, f32 x, f32 y, f32 z) {
    extern u8 lbl_802F0BC0[];
    f32 sb = *(f32*)(lbl_802F0BC0 + ((b >> 2) & 0x3FF8));
    f32 cb = *(f32*)(lbl_802F0BC0 + ((b >> 2) & 0x3FF8) + 4);
    f32 cc = *(f32*)(lbl_802F0BC0 + ((c >> 2) & 0x3FF8) + 4);
    f32 sa = *(f32*)(lbl_802F0BC0 + ((a >> 2) & 0x3FF8));
    f32 ca = *(f32*)(lbl_802F0BC0 + ((a >> 2) & 0x3FF8) + 4);
    f32 sc = *(f32*)(lbl_802F0BC0 + ((c >> 2) & 0x3FF8));
    out[8] = -sb;
    out[0] = cc * cb;
    out[4] = sc * cb;
    out[9] = cb * sa;
    out[10] = cb * ca;
    out[1] = sa * cc * sb - ca * sc;
    out[6] = ca * sc * sb - sa * cc;
    out[2] = sa * sc + ca * cc * sb;
    out[5] = ca * cc + sa * sc * sb;
    out[3] = x;
    out[7] = y;
    out[11] = z;
}
#pragma fp_contract reset
extern "C" void fn_8019349C(f32* p, f32* q, f32* out) {
    extern u8 lbl_802F0BC0[];
    u32 idx = ((s32)*(s16*)(p + 2) >> 2) & 0x3FF8;
    f32 s = *(f32*)(lbl_802F0BC0 + idx);
    f32 c = *(f32*)(lbl_802F0BC0 + idx + 4);
    f32 x = p[0];
    f32 y = p[1];
    out[0] = x * c;
    out[1] = -(x * s);
    out[2] = p[3] + (q[0] + (-(x * c) * q[0] + (x * s) * q[1]));
    out[4] = y * s;
    out[5] = y * c;
    out[6] = p[4] + (q[1] + (-(y * s) * q[0] - (y * c) * q[1]));
    out[3] = 0.0f;
    out[7] = 0.0f;
    out[8] = 0.0f;
    out[9] = 0.0f;
    out[10] = 1.0f;
    out[11] = 0.0f;
}

extern "C" void fn_80193550(f32* p, f32* q, f32* out) {
    extern u8 lbl_802F0BC0[];
    u32 idx = ((s32)*(s16*)(p + 2) >> 2) & 0x3FF8;
    f32 s = *(f32*)(lbl_802F0BC0 + idx);
    f32 c = *(f32*)(lbl_802F0BC0 + idx + 4);
    f32 x = p[0];
    f32 y = p[1];
    out[0] = x * c;
    out[1] = -(x * s);
    out[3] = p[3] + (q[0] + (-(x * c) * q[0] + (x * s) * q[1]));
    out[4] = y * s;
    out[5] = y * c;
    out[7] = p[4] + (q[1] + (-(y * s) * q[0] - (y * c) * q[1]));
    out[2] = 0.0f;
    out[6] = 0.0f;
    out[8] = 0.0f;
    out[9] = 0.0f;
    out[10] = 1.0f;
    out[11] = 0.0f;
}

#pragma fp_contract reset
extern "C" void fn_80193604(f32* p, f32* out) {
    extern u8 lbl_802F0BC0[];
    u32 idx = ((s32)*(s16*)(p + 2) >> 2) & 0x3FF8;
    f32 s = *(f32*)(lbl_802F0BC0 + idx);
    f32 c = *(f32*)(lbl_802F0BC0 + idx + 4);
    f32 x = p[0];
    f32 y = p[1];
    f32 a = p[3] - 0.5f;
    f32 b = (p[4] - 0.5f) + y;
    out[0] = x * c;
    out[1] = y * s;
    out[2] = 0.5f + (a * c - s * b);
    out[4] = -x * s;
    out[5] = y * c;
    out[6] = 0.5f + (-a * s - c * b);
    out[10] = 1.0f;
    out[11] = 0.0f;
    out[9] = 0.0f;
    out[8] = 0.0f;
    out[7] = 0.0f;
    out[3] = 0.0f;
}
#pragma fp_contract off
extern "C" void fn_801936B4(f32* p, f32* out) {
    extern u8 lbl_802F0BC0[];
    u32 idx = ((s32)*(s16*)(p + 2) >> 2) & 0x3FF8;
    f32 s = *(f32*)(lbl_802F0BC0 + idx);
    f32 c = *(f32*)(lbl_802F0BC0 + idx + 4);
    f32 x = p[0];
    f32 y = p[1];
    f32 a = p[3] - 0.5f;
    f32 b = (p[4] - 0.5f) + y;
    out[0] = x * c;
    out[1] = y * s;
    out[3] = 0.5f + (a * c - s * b);
    out[4] = -x * s;
    out[5] = y * c;
    out[7] = 0.5f + (-a * s - c * b);
    out[11] = 0.0f;
    out[9] = 0.0f;
    out[8] = 0.0f;
    out[6] = 0.0f;
    out[2] = 0.0f;
    out[10] = 1.0f;
}
#pragma fp_contract reset
extern "C" void fn_80193764(f32* a, f32* b) {
    a[0] *= b[0];
    a[1] *= b[1];
    a[2] *= b[2];
    a[4] *= b[0];
    a[5] *= b[1];
    a[6] *= b[2];
    a[8] *= b[0];
    a[9] *= b[1];
    a[10] *= b[2];
}

extern "C" f32 __psq_l(void* p, int off, int w, int gqr);
extern "C" void __psq_st(f32 v, void* p, int off, int w, int gqr);
extern "C" f32 __ps_mul(f32 a, f32 b);
#pragma push
#pragma dont_inline on
extern "C" void fn_801937C8(void* e, s32 idx) {
    JGeometry::TVec3f* a = (JGeometry::TVec3f*)e;
    const JGeometry::TVec3f* b = (const JGeometry::TVec3f*)idx;
    a[0].mul(*b);
    a[1].mul(*b);
    a[2].mul(*b);
}

extern "C" void fn_8019381C(const Mtx a, const Mtx44 b, Mtx out) {
    for (int i = 0; i < 3; ++i) {
        f32 x = a[i][0], y = a[i][1], z = a[i][2], w = a[i][3];
        for (int j = 0; j < 4; ++j) {
            out[i][j] = x * b[0][j] + y * b[1][j] + z * b[2][j] + w * b[3][j];
        }
    }
}

extern "C" void fn_801DD204(GXTexObj*, void*, u16, u16, u8, u8, u8, u8, int);
extern "C" void fn_801DD5E0(GXTlutObj*, void*, u8, u16);
extern "C" void fn_801DD618(GXTlutObj*, int);
extern "C" void fn_801DD24C(GXTexObj*, u8, u8, f32, f32, f32, u8, u8, u8);
extern "C" void fn_80193A1C(u8* self, u16 index, int map) {
    GXTexObj tex;
    GXTlutObj tlut;
    u8* img = *(u8**)(self + 4) + index * 0x20;
    if (!img[8]) {
        GXInitTexObj(&tex, img + *(u32*)(img + 28), *(u16*)(img + 2), *(u16*)(img + 4),
                     (GXTexFmt)img[0], (GXTexWrapMode)img[6], (GXTexWrapMode)img[7], img[16]);
    } else {
        fn_801DD204(&tex, img + *(u32*)(img + 28), *(u16*)(img + 2), *(u16*)(img + 4),
                    img[0], img[6], img[7], img[16], map);
        fn_801DD5E0(&tlut, img + *(u32*)(img + 12), img[9], *(u16*)(img + 10));
        fn_801DD618(&tlut, map);
    }
    fn_801DD24C(&tex, img[20], img[21], 0.125f * (s8)img[22], 0.125f * (s8)img[23],
                0.01f * *(s16*)(img + 26), img[18], img[17], img[19]);
    GXLoadTexObj(&tex, (GXTexMapID)map);
}

#pragma pop

extern "C" u32 fn_80193B74(u32* p, u32 n) {
    p[3] = (n + 0x1f) & ~0x1f;
    p[0] = (u32)fn_8015AA60(p[3], 0x20);
    p[1] = (u32)fn_8015AA60(p[3], 0x20);
    p[2] = 0;
    return 0;
}

extern "C" u32 fn_80193BD4(u32* p, u32 n) {
    p[3] = (n + 0x1f) & ~0x1f;
    p[0] = (u32)fn_8015AA60(p[3], 0x20);
    p[1] = p[0];
    p[2] = 0;
    return 0;
}

extern "C" void fn_801DF0BC(u32 a, u32 b);
extern "C" void* memcpy(void* dst, const void* src, u32 n);
extern "C" void* fn_8015AA60(u32 size, u32 align);
extern "C" void fn_801BC250(void* p, u32 n);
extern "C" u32 fn_80193C2C(u32* p) {
    if (p[0] == p[1]) {
        p[1] = (u32)fn_8015AA60(p[3], 0x20);
        memcpy((void*)p[1], (void*)p[0], p[3]);
        fn_801BC250((void*)p[1], p[3]);
    }
    return 0;
}

extern "C" void fn_80193C94(u32* p, u32 a, u32 b) {
    p[3] = (b + 0x1f) & ~0x1f;
    p[0] = a;
    p[1] = p[0];
    p[2] = b;
}

extern "C" void fn_80193CB4(u32* p) {
    u32 a = p[0];
    fn_801DF0BC(a, p[2]);
}

extern "C" void fn_80193CE0(u32* p)
{
    extern u32 lbl_802FF6B0;
    extern u32 lbl_802FFA80;
    extern u8 lbl_802EE618[];
    extern u32 OSDisableInterrupts(void);
    extern void fn_801DFFF0(void*, u32, u32);
    u32 tmp = p[0];
    p[0] = p[1];
    p[1] = tmp;
    lbl_802FF6B0 = OSDisableInterrupts();
    fn_801DFFF0(lbl_802EE618, p[0], p[3]);
    lbl_802FFA80 = (u32)lbl_802EE618;
}

extern "C" u32 fn_80193D40(u32* p) {
    extern u32 lbl_802FF6B0;
    extern u32 lbl_802FFA80;
    extern u32 lbl_802EE618[];
    extern void fn_801E0034(void);
    extern void fn_801E0008(void);
    extern void OSRestoreInterrupts(u32);
    fn_801E0034();
    OSRestoreInterrupts(lbl_802FF6B0);
    p[2] = lbl_802EE618[2] - lbl_802EE618[0];
    fn_801E0008();
    lbl_802FFA80 = 0;
    return p[2];
}

extern "C" void fn_80193D9C(u32* p)
{
    extern u32 lbl_802FF6B0;
    extern u32 lbl_802FFA80;
    extern u8 lbl_802EE618[];
    extern u32 OSDisableInterrupts(void);
    extern void fn_801DFFF0(void*, u32, u32);
    u32 tmp = p[0];
    p[0] = p[1];
    p[1] = tmp;
    lbl_802FF6B0 = OSDisableInterrupts();
    fn_801DFFF0(lbl_802EE618, p[0], p[3]);
    lbl_802FFA80 = (u32)lbl_802EE618;
}

extern "C" u32 fn_80193DFC(u32* p) {
    extern u32 lbl_802FF6B0;
    extern u32 lbl_802FFA80;
    extern void OSRestoreInterrupts(u32);
    OSRestoreInterrupts(lbl_802FF6B0);
    lbl_802FFA80 = 0;
    return p[2];
}

extern "C" BOOL fn_80193E38(void);
extern "C" BOOL fn_80193E38(void)
{
    return TRUE;
}

extern "C" void fn_80193E40(u32* p, u32* node) {
    u32 head = p[2];
    if (head == 0) {
        p[2] = (u32)node;
    } else {
        node[1] = head;
        p[2] = (u32)node;
    }
}

extern "C" void* fn_80193E60(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80299A78;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_80299A8C;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" int fn_80193EBC(u8* p, u32 n) {
    u32* a;
    int r;
    a = (u32*)fn_8015A90C(0x10);
    if (a != 0) {
        a[0] = 0;
        a[1] = 0;
        a[2] = 0;
        a[3] = 0;
    }
    *(u32**)(p + 0x20) = a;
    a = *(u32**)(p + 0x20);
    if (a == 0) {
        r = 4;
    } else {
        a[3] = (n + 0x1f) & ~0x1f;
        a[0] = (u32)fn_8015AA60(a[3], 0x20);
        a[1] = (u32)fn_8015AA60(a[3], 0x20);
        r = a[2] = 0;
    }
    return r;
}

extern "C" int fn_80193F60(u8* p, u32 n) {
    u32* a;
    int r;
    a = (u32*)fn_8015A90C(0x10);
    if (a != 0) {
        a[0] = 0;
        a[1] = 0;
        a[2] = 0;
        a[3] = 0;
    }
    *(u32**)(p + 0x20) = a;
    a = *(u32**)(p + 0x20);
    if (a == 0) {
        r = 4;
    } else {
        a[3] = (n + 0x1f) & ~0x1f;
        a[0] = (u32)fn_8015AA60(a[3], 0x20);
        a[1] = a[0];
        a[2] = 0;
        r = 0;
    }
    return r;
}

extern "C" void fn_80193FFC(u32* p) {
    u32* q = (u32*)p[8];
    fn_801DF0BC(q[0], q[2]);
}

extern "C" void fn_80194028(void** p) {
    extern void* lbl_80299A64[];
    extern void* lbl_80299A78[];
    extern void* lbl_80299A8C[];
    void* a = lbl_80299A8C;
    void* b = lbl_80299A78;
    void* c = lbl_80299A64;
    p[0] = a;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    p[0] = b;
    p[4] = 0;
    p[8] = 0;
    p[9] = 0;
    p[0] = c;
    p[10] = 0;
    p[12] = 0;
    p[13] = (void*)-1;
    p[14] = 0;
    p[15] = 0;
}

extern "C" void* lbl_80299A64[];
extern "C" void* fn_80194084(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80299A64;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_80299A78;
            if (ptr != nullptr) {
                *(void**)ptr = lbl_80299A8C;
            }
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void J3DMatPacket_addShapePacket(u32* p, u32* node) {
    u32 head = p[11];
    if (head == 0) {
        p[11] = (u32)node;
    } else {
        node[1] = head;
        p[11] = (u32)node;
    }
}

extern "C" void fn_80194110(u32* p) {
    extern u32 lbl_802FF6B0;
    extern u32 lbl_802FFA80;
    extern u8 lbl_802EE618[];
    extern u32 OSDisableInterrupts(void);
    extern void fn_801DFFF0(void*, u32, u32);
    u8* base = *(u8**)((u8*)p + 0x28);
    u32* q = *(u32**)(base + 0x20);
    u32 tmp = q[0];
    q[0] = q[1];
    q[1] = tmp;
    lbl_802FF6B0 = OSDisableInterrupts();
    fn_801DFFF0(lbl_802EE618, q[0], q[3]);
    lbl_802FFA80 = (u32)lbl_802EE618;
}

extern "C" u32 fn_80194174(u32* p) {
    extern u32 lbl_802FF6B0;
    extern u32 lbl_802FFA80;
    extern u32 lbl_802EE618[];
    extern void fn_801E0034(void);
    extern void fn_801E0008(void);
    extern void OSRestoreInterrupts(u32);
    u8* base = *(u8**)((u8*)p + 0x28);
    u32* q = *(u32**)(base + 0x20);
    fn_801E0034();
    OSRestoreInterrupts(lbl_802FF6B0);
    q[2] = lbl_802EE618[2] - lbl_802EE618[0];
    fn_801E0008();
    lbl_802FFA80 = 0;
    return q[2];
}

extern "C" s32 J3DMatPacket_isSame(u32* p, u32* q) {
    s32 r = 0;
    s32 a = p[13];
    if (a == q[13]) {
        if (a >= 0) {
            return 1;
        }
    }
    return r;
}

extern "C" void fn_801941F8(u32* p) {
    u32* it;
    VObj_801941F8* obj = (VObj_801941F8*)p[12];
    obj->vf4();
    fn_801DF0BC(*(u32*)p[8], ((u32*)p[8])[2]);
    it = (u32*)p[11];
    fn_801969C8(((u32*)p[11])[10]);
    for (; it != nullptr; it = (u32*)it[1]) {
        if (it[8] != 0) {
            fn_801DF0BC(*(u32*)it[8], ((u32*)it[8])[2]);
        }
        fn_80194830(it);
    }
    lbl_802FF6E0 = 0;
}

extern "C" void fn_8019428C(u32* p) {
    extern void* lbl_80299A2C[];
    void* a = lbl_80299A8C;
    void* b = lbl_80299A78;
    void* c = lbl_80299A2C;
    p[0] = (u32)a;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    p[0] = (u32)b;
    p[4] = 0;
    p[8] = 0;
    p[9] = 0;
    p[0] = (u32)c;
    p[10] = 0;
    p[11] = 0;
    p[12] = 0;
    p[13] = 0;
    p[14] = 0;
}

extern "C" void* lbl_80299A2C[];
extern "C" void* fn_801942E4(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80299A2C;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_80299A78;
            if (ptr != nullptr) {
                *(void**)ptr = lbl_80299A8C;
            }
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern u32 lbl_802999A8[];
extern u32 lbl_802999C4[];
extern "C" u32 fn_80194350(J3DShapePacket* packet, u32 flags) {
    u32 size = 0;
    for (int i = 0; i < 7; i++) {
        if (flags & lbl_802999A8[i])
            size += lbl_802999C4[i];
    }
    size += ((flags >> 4) & 15) * 72;
    u32 count = (flags >> 8) & 15;
    if (count) {
        u32 n = packet->getShape()->getMaterial()->getTexGenNum();
        if (count > n) n = count;
        if (flags & 0x1000)
            size += n * 61 + 10;
        else
            size += n * 53;
    }
    count = (flags >> 16) & 15;
    if (count) {
        u8 stages = packet->getShape()->getMaterial()->getTevStageNum() > 8U ? (u8)8 : packet->getShape()->getMaterial()->getTevStageNum();
        u32 current = stages;
        u32 n = current;
        if (count > current) n = count;
        if (flags & 0x4000000)
            {
                u32 bytes = n * 55;
                bytes += ((n + 1) / 2) * 55;
                size += bytes;
            }
        else
            size += n * 55;
    }
    count = (flags >> 20) & 15;
    if (count) {
        u8 stages = packet->getShape()->getMaterial()->getTevStageNum() > 8U ? (u8)8 : packet->getShape()->getMaterial()->getTevStageNum();
        u32 current = stages;
        u32 n = current;
        if (count > current) n = count;
        size += n * 10;
        if (flags & 0x8000000) size += n * 5;
    }
    return (size + 31) & ~31;
}

extern "C" u32 fn_80194350(J3DShapePacket*, u32);
extern "C" void* fn_8015A90C(u32 size);
extern "C" void fn_80191E7C(u32* p);
extern "C" void fn_80191AE0(u32 a, u32 b);
extern "C" void fn_80191A60(u8* a, u32 b);
extern "C" void fn_80194BB0(u8* a);
extern "C" void fn_801C5DA8(u32 a, u8* b, u8* c);
extern u32 lbl_802FF6D0;
struct Navi801951A0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7(u32 a, u32 b, u8* buf);
};
extern u8 g_j3dSys[];
extern u8 lbl_802FF6C1;                      // J3DShapeMtx::sLODFlag
extern J3DTexMtxObj* lbl_802FF6D4;           // J3DDifferedTexMtx::sTexMtxObj
extern "C" void fn_801A8538(const J3DModelData* modelData); // J3DModelData::syncJ3DSysFlags

// J3DShapePacket::prepareDraw, inlined in draw and drawFast.
static inline void naviShapePacket_prepareDraw(J3DShapePacket* packet) {
    fn_80192F9C((u32*)packet->mModel->getVertexBuffer());
    NAVI_J3DSYS.setModel(packet->mModel);
    NAVI_J3DSYS.setShapePacket(packet);

    lbl_802FF6C1 = packet->mModel->checkFlag(J3DMODEL_LevelOfDetail);

    if (packet->mModel->checkFlag(J3DMODEL_SkinPosCpu)) {
        packet->mShape->onFlag(J3DShape_SkinPos);
    } else {
        packet->mShape->offFlag(J3DShape_SkinPos);
    }

    if (packet->mModel->checkFlag(J3DMODEL_SkinNrmCpu) && packet->mShape->checkFlag(J3DShape_EnableLOD) == false) {
        packet->mShape->onFlag(J3DShape_SkinNorm);
    } else {
        packet->mShape->offFlag(J3DShape_SkinNorm);
    }

    packet->mShape->setCurrentViewNoPtr(packet->mMtxBuffer->getCurrentViewNoPtr());
    packet->mShape->setScaleFlagArray(packet->mMtxBuffer->getScaleFlagArray());
    packet->mShape->setDrawMtx(packet->mMtxBuffer->getDrawMtxPtrPtr());

    if (!packet->mShape->getNBTFlag()) {
        packet->mShape->setNrmMtx(packet->mMtxBuffer->getNrmMtxPtrPtr());
    } else {
        packet->mShape->setNrmMtx(packet->mMtxBuffer->getBumpMtxPtrPtr()[packet->mShape->getBumpMtxOffset()]);
    }

    fn_801A8538(packet->mModel->getModelData());
}

extern "C" int fn_801945C4(u8* p, u32 param_2) {
    u32* a;
    s32 iVar1;
    s32 iVar4;
    *(u32*)(p + 0x34) = param_2;
    iVar1 = fn_80194350((J3DShapePacket*)p, param_2);
    a = (u32*)fn_8015A90C(0x10);
    if (a != 0) {
        a[0] = 0;
        a[1] = 0;
        a[2] = 0;
        a[3] = 0;
    }
    *(u32**)(p + 0x20) = a;
    a = *(u32**)(p + 0x20);
    if (a == 0) {
        iVar1 = 4;
    } else {
        a[3] = (iVar1 + 0x1f) & ~0x1f;
        a[0] = (u32)fn_8015AA60(a[3], 0x20);
        a[1] = (u32)fn_8015AA60(a[3], 0x20);
        a[2] = 0;
        iVar1 = 0;
    }
    iVar4 = 0;
    if (iVar1 != 0) {
        iVar4 = iVar1;
    }
    return iVar4;
}

extern "C" void fn_80194680(J3DShapePacket* packet) {
    if (!packet->checkFlag(J3DShape_Hidden) && packet->mShape) {
        naviShapePacket_prepareDraw(packet);

        if (packet->mTexMtxObj) {
            J3DMaterial* material = packet->mShape->getMaterial();
            lbl_802FF6D0 = (u32)material->getTexGenBlock();
            lbl_802FF6D4 = packet->getTexMtxObj();
        } else {
            lbl_802FF6D0 = 0;
        }

        J3DDisplayListObj* displayList = packet->mDisplayList;
        if (displayList) {
            GXCallDisplayList(displayList->mDisplayList[0], displayList->mSize);
        }

        packet->mShape->draw();
    }
}

extern "C" void fn_80194830(u32* a) {
    J3DShapePacket* packet = (J3DShapePacket*)a;
    if (!packet->checkFlag(J3DShape_Hidden) && packet->mShape) {
        naviShapePacket_prepareDraw(packet);

        if (packet->mTexMtxObj) {
            J3DMaterial* material = packet->mShape->getMaterial();
            lbl_802FF6D0 = (u32)material->getTexGenBlock();
            lbl_802FF6D4 = packet->getTexMtxObj();
        } else {
            lbl_802FF6D0 = 0;
        }

        packet->mShape->drawFast();
    }
}

extern "C" void fn_801949C8(void) {
}

extern NaviEntry12 lbl_8029B128[];
extern u16 lbl_802EE628[];
extern u8 g_j3dSys[];
extern "C" bool fn_801949CC(J3DMatPacket* packet, J3DDrawBuffer* buffer) {
    sortFunc func = ((sortFunc*)lbl_8029B128)[buffer->mSortType];
    return (buffer->*func)(packet);
}

extern "C" void fn_80194A2C(void) {
    lbl_802EE628[9] = 0xffff;
    lbl_802EE628[8] = 0xffff;
    lbl_802EE628[7] = 0xffff;
    lbl_802EE628[6] = 0xffff;
    lbl_802EE628[5] = 0xffff;
    lbl_802EE628[4] = 0xffff;
    lbl_802EE628[3] = 0xffff;
    lbl_802EE628[2] = 0xffff;
    lbl_802EE628[1] = 0xffff;
    lbl_802EE628[0] = 0xffff;
}

extern "C" void fn_80191EA0(u8* a, s32 b, s32 c);
extern "C" void fn_80194A68(u32 param_1, s32 param_2, s16 param_3) {
    *(volatile u8*)0xCC008000 = 0x20;
    *(volatile u16*)0xCC008000 = param_3;
    *(volatile u16*)0xCC008000 = (u16)(param_2 * 12) | 0xb000;
    *(volatile u8*)0xCC008000 = 0x28;
    *(volatile u16*)0xCC008000 = param_3;
    *(volatile u16*)0xCC008000 = (u16)(param_2 * 9 + 0x400) | 0x8000;
}

extern "C" void fn_80194AAC(u32 param_1, s32 param_2, s32 param_3) {
    fn_80191A60(*(u8**)(*(u8**)(g_j3dSys + 0x40) + 0x30), param_2 * 3);
    fn_80191EA0(g_j3dSys, param_2, param_3);
}

extern "C" void fn_80194B0C(u32 param_1, s32 param_2) {
    fn_80191E7C((u32*)g_j3dSys);
    fn_80191AE0(*(u32*)(*(u32*)(g_j3dSys + 0x40) + 0x30), param_2 * 3);
}

extern "C" void fn_80194B58(u32 param_1, s32 param_2) {
    fn_80191A60((u8*)(*(u32*)(*(u32*)(g_j3dSys + 0x40) + 0x30)), param_2 * 3);
    fn_80191AE0(*(u32*)(*(u32*)(g_j3dSys + 0x40) + 0x30), param_2 * 3);
}

extern "C" void fn_801951A0(Navi801951A0* p, u32 param_2, u32 param_3) {
    u8 buf[48];
    fn_801C5DA8(*(u32*)(*(u32*)(g_j3dSys + 0x40) + 0x30), (u8*)*(u32*)(g_j3dSys + 0x104) + (u16)param_3 * 0x30, buf);
    if (lbl_802FF6D0 != 0) {
        fn_80194BB0(buf);
    }
    fn_80191A60(buf, param_2 * 3);
    p->v7(param_2, param_3, buf);
}

extern "C" void fn_80191BB8(u32 a, u32 b);
extern u32 lbl_802FF6C4;
extern "C" void fn_80195248(Navi801951A0* p, u32 param_2, u32 param_3) {
    u8 buf[48];
    fn_801C5DA8(*(u32*)(*(u32*)(g_j3dSys + 0x40) + 0x30), (u8*)*(u32*)(g_j3dSys + 0x104) + (u16)param_3 * 0x30, buf);
    if (lbl_802FF6D0 != 0) {
        fn_80194BB0(buf);
    }
    fn_80191A60((u8*)*(u32*)(*(u32*)(g_j3dSys + 0x40) + 0x30), param_2 * 3);
    p->v7(param_2, param_3, buf);
}

extern "C" void fn_801952FC(void* p, u32 param_2, u32 param_3) {
    u8 buf[48];
    fn_801C5DA8(*(u32*)(*(u32*)(g_j3dSys + 0x40) + 0x30), (u8*)*(u32*)(g_j3dSys + 0x104) + (u16)param_3 * 0x30, buf);
    if (lbl_802FF6D0 != 0) {
        fn_80194BB0(buf);
    }
    param_2 *= 3;
    fn_80191A60(buf, param_2);
    fn_80191AE0(*(u32*)(*(u32*)(g_j3dSys + 0x40) + 0x30), param_2);
    if (lbl_802FF6C4 == 0x2000) {
        fn_80191BB8(*(u32*)(*(u32*)(g_j3dSys + 0x40) + 0x30), param_2 + 0x1e);
    }
}

extern "C" void fn_801953A4(void* p, u32 param_2, u32 param_3) {
    u8 buf[48];
    if (lbl_802FF6D0 != 0) {
        fn_801C5DA8(*(u32*)(*(u32*)(g_j3dSys + 0x40) + 0x30), (u8*)*(u32*)(g_j3dSys + 0x104) + (u16)param_3 * 0x30, buf);
        fn_80194BB0(buf);
    }
    param_2 *= 3;
    fn_80191A60((u8*)*(u32*)(*(u32*)(g_j3dSys + 0x40) + 0x30), param_2);
    fn_80191AE0(*(u32*)(*(u32*)(g_j3dSys + 0x40) + 0x30), param_2);
    if (lbl_802FF6C4 == 0x2000) {
        fn_80191BB8(*(u32*)(*(u32*)(g_j3dSys + 0x40) + 0x30), param_2 + 0x1e);
    }
}

extern "C" void fn_80195458(Navi801951A0* p, u32 param_2, u32 param_3) {
    u8 buf[48];
    fn_801C5DA8(*(u32*)(*(u32*)(g_j3dSys + 0x40) + 0x30), (u8*)*(u32*)(g_j3dSys + 0x104) + (u16)param_3 * 0x30, buf);
    fn_801C5DA8((u32)buf, (u8*)*(u32*)(*(u32*)(*(u32*)(g_j3dSys + 0x38) + 4) + 0x3c) + (param_3 & 0xffff) * 0x30, buf);
    if (lbl_802FF6D0 != 0) {
        fn_80194BB0(buf);
    }
    fn_80191A60(buf, param_2 * 3);
    p->v7(param_2, param_3, buf);
}

extern "C" void load__11J3DShapeMtxCFv(u8* p) {
    u16 idx = *(u16*)(p + 4);
    NaviEntry12 tmp = sMtxLoadPipeline__11J3DShapeMtx[lbl_802FF6B8];
    fn_801E10DC(p, 0, tmp);
}

extern "C" void fn_80195588(u8* p, s32 x, Mtx33* src, Mtx33* dst) {
    J3DPSMtx33Copy(src[*(u16*)(p + 4)], dst[*(u16*)(p + 4)]);
    fn_801937C8(dst[*(u16*)(p + 4)], x);
}

extern "C" void fn_801DAC08(s32 attr, void* base, s32 stride);
extern NaviEntry12 sMtxLoadPipeline__21J3DShapeMtxConcatView[];
extern u32 sMtxPtrTbl__21J3DShapeMtxConcatView[];
extern "C" void fn_801955EC(const J3DShapeMtxConcatView* shapeMtx) {
    J3DShapeMtxConcatView::sMtxPtrTbl[0] = (MtxP)NAVI_J3DSYS.getModel()->mMtxBuffer->mUserAnmMtx[0];
    J3DShapeMtxConcatView::sMtxPtrTbl[1] = (MtxP)NAVI_J3DSYS.getModel()->mMtxBuffer->getWeightAnmMtx(0);
    J3DShapeMtxConcatView::LoadMtxConcatViewFunction func = J3DShapeMtxConcatView::sMtxLoadPipeline[lbl_802FF6B8];
    NAVI_J3DSYS.mModelDrawMtx = (Mtx*)J3DShapeMtxConcatView::sMtxPtrTbl[NAVI_J3DSYS.mModel->mModelData->mJointTree.mMtxData.mDrawMtxFlag[shapeMtx->mUseMtxIndex]];
    GXSetArray(GX_POS_MTX_ARRAY, NAVI_J3DSYS.mModelDrawMtx, sizeof(Mtx));
    (shapeMtx->*func)(0, NAVI_J3DSYS.mModel->mModelData->mJointTree.getDrawMtxIndex(shapeMtx->mUseMtxIndex));
}

extern u8* lbl_802FF6BC;
extern u8 lbl_802FF6C0;
extern "C" void fn_80191B4C(Mtx33 mtx, u32 row);
extern "C" void fn_80191C50(Mtx33 mtx, u32 row);
extern "C" void fn_801956C0(const J3DShapeMtxConcatView* shapeMtx, int slot, u16 drawIdx, Mtx nrmMtx) {
    if (lbl_802FF6BC[drawIdx] == 1) {
        if (lbl_802FF6C4 == 0x2000) {
            fn_80191BB8((u32)nrmMtx, GX_TEXMTX0);
        }
        if (!lbl_802FF6C0) {
            fn_80191AE0((u32)nrmMtx, 0);
        } else {
            Mtx33 mtx;
            Vec* scale = NAVI_J3DSYS.getNBTScale();
            J3DPSMtx33CopyFrom34(nrmMtx, mtx);
            fn_801937C8(mtx, (s32)scale);
            fn_80191B4C(mtx, 0);
        }
    } else {
        Mtx33 mtx;
        fn_8019323C(nrmMtx, mtx[0]);
        if (lbl_802FF6C4 == 0x2000) {
            fn_80191C50(mtx, GX_TEXMTX0);
        }
        if (!lbl_802FF6C0) {
            fn_80191B4C(mtx, 0);
        } else {
            Vec* scale = NAVI_J3DSYS.getNBTScale();
            fn_801937C8(mtx, (s32)scale);
            fn_80191B4C(mtx, 0);
        }
    }
}

void J3DShapeMtxMulti::load() const {
    LoadMtxIndxFunction func = sMtxLoadPipeline[lbl_802FF6B8];
    int count = mUseMtxNum;
    u16* table = mUseMtxIndexTable;
    for (int i = 0; i < count; i++) {
        if (table[i] != 0xFFFF) {
            (this->*func)(i, table[i]);
        }
    }
}

#pragma use_lmw_stmw off
extern "C" void fn_80195890(u8* p, s32 x, Mtx33* src, Mtx33* dst) {
    int count = *(u16*)(p + 8);
    for (int i = 0; i < count; i++) {
        if ((*(u16**)(p + 0xc))[i] != 0xffff) {
            J3DPSMtx33Copy(src[(*(u16**)(p + 0xc))[i]], dst[(*(u16**)(p + 0xc))[i]]);
            fn_801937C8(dst[(*(u16**)(p + 0xc))[i]], x);
        }
    }
}

#pragma use_lmw_stmw off
extern "C" void J3DShapeMtxMultiConcatView_load(const J3DShapeMtxMultiConcatView* shapeMtx) {
    J3DShapeMtxConcatView::sMtxPtrTbl[0] = (MtxP)NAVI_J3DSYS.getModel()->mMtxBuffer->mUserAnmMtx[0];
    J3DShapeMtxConcatView::sMtxPtrTbl[1] = (MtxP)NAVI_J3DSYS.getModel()->mMtxBuffer->getWeightAnmMtx(0);
    if (!lbl_802FF6C1) {
        J3DShapeMtxConcatView::LoadMtxConcatViewFunction func = J3DShapeMtxConcatView::sMtxLoadPipeline[lbl_802FF6B8];
        int useMtxNum;
        int i;
        u16 drawMtxIndex;
        u16* useMtxIndexTable = shapeMtx->mUseMtxIndexTable;
        useMtxNum = shapeMtx->mUseMtxNum;
        for (i = 0; i < useMtxNum; useMtxIndexTable++, i++) {
            u16 useMtxIndex = *useMtxIndexTable;
            if (useMtxIndex != 0xffff) {
                drawMtxIndex = NAVI_J3DSYS.getModel()->getModelData()->mJointTree.getDrawMtxIndex(useMtxIndex);
                u8 drawMtxFlag = NAVI_J3DSYS.getModel()->getModelData()->mJointTree.getDrawMtxFlag(useMtxIndex);
                NAVI_J3DSYS.setModelDrawMtx((Mtx*)J3DShapeMtxConcatView::sMtxPtrTbl[drawMtxFlag]);
                (shapeMtx->*func)(i, drawMtxIndex);
            }
        }
    } else {
        u16* importantMtxIndices = NAVI_J3DSYS.getModel()->getModelData()->mJointTree.getWEvlpImportantMtxIndex();
        NAVI_J3DSYS.setModelDrawMtx((Mtx*)J3DShapeMtxConcatView::sMtxPtrTbl[0]);
        int useMtxNum;
        int i;
        u16 importantMtxIndex;
        u16* useMtxIndexTable = shapeMtx->mUseMtxIndexTable;
        useMtxNum = shapeMtx->mUseMtxNum;
        for (i = 0; i < useMtxNum; useMtxIndexTable++, i++) {
            u32 pipeline = lbl_802FF6B8;
            J3DShapeMtxConcatView::LoadMtxConcatViewFunction func = J3DShapeMtxConcatView::sMtxLoadLODPipeline[pipeline];
            u16 useMtxIndex = *useMtxIndexTable;
            if (useMtxIndex != 0xffff) {
                importantMtxIndex = importantMtxIndices[useMtxIndex];
                if (importantMtxIndex != lbl_802EE628[i]) {
                    u8 drawMtxFlag = NAVI_J3DSYS.getModel()->getModelData()->mJointTree.getDrawMtxFlag(useMtxIndex);
                    if (drawMtxFlag == 0) {
                        func = J3DShapeMtxConcatView::sMtxLoadPipeline[pipeline];
                    }
                    (shapeMtx->*func)(i, importantMtxIndex);
                    lbl_802EE628[i] = importantMtxIndex;
                }
            }
        }
    }
}
#pragma use_lmw_stmw reset

extern "C" void fn_80195B3C(const J3DShapeMtxConcatView* shapeMtx, int slot, u16 drawIdx, Mtx nrmMtx) {
    if (lbl_802FF6BC[drawIdx] == 1) {
        if (lbl_802FF6C4 == 0x2000) {
            fn_80191BB8((u32)nrmMtx, slot * 3 + GX_TEXMTX0);
        }
        if (!lbl_802FF6C0) {
            fn_80191AE0((u32)nrmMtx, slot * 3);
        } else {
            Mtx33 mtx;
            Vec* scale = NAVI_J3DSYS.getNBTScale();
            J3DPSMtx33CopyFrom34(nrmMtx, mtx);
            fn_801937C8(mtx, (s32)scale);
            fn_80191B4C(mtx, 0);
        }
    } else {
        Mtx33 mtx;
        fn_8019323C(nrmMtx, mtx[0]);
        if (lbl_802FF6C4 == 0x2000) {
            fn_80191C50(mtx, slot * 3 + GX_TEXMTX0);
        }
        if (!lbl_802FF6C0) {
            fn_80191B4C(mtx, slot * 3);
        } else {
            Vec* scale = NAVI_J3DSYS.getNBTScale();
            fn_801937C8(mtx, (s32)scale);
            fn_80191B4C(mtx, slot * 3);
        }
    }
}

#pragma push
#pragma dont_inline on
extern "C" void fn_80195C74(const J3DShapeMtxConcatView* shapeMtx) {
    Mtx mtx;
    J3DModel* model = NAVI_J3DSYS.mModel;
    u16 drawIdx = model->mModelData->mJointTree.mMtxData.mDrawMtxIdx[shapeMtx->mUseMtxIndex];
    if (model->mModelData->mJointTree.mMtxData.mDrawMtxFlag[shapeMtx->mUseMtxIndex] == 0) {
        fn_801C5DA8((u32)NAVI_J3DSYS.mViewMtx, (u8*)model->mMtxBuffer->mUserAnmMtx[drawIdx], (u8*)mtx);
    } else {
        fn_801C5DA8((u32)NAVI_J3DSYS.mViewMtx, (u8*)model->mMtxBuffer->mWeightEnvelopeMatrices[drawIdx], (u8*)mtx);
    }
    fn_80193010((f32*)mtx);
    fn_80191A60((u8*)mtx, 0);
    mtx[0][0] = 1.0f / mtx[0][0];
    mtx[1][1] = 1.0f / mtx[1][1];
    mtx[2][2] = 1.0f / mtx[2][2];
    mtx[0][3] = 0.0f;
    mtx[1][3] = 0.0f;
    mtx[2][3] = 0.0f;
    if (!lbl_802FF6C0) {
        fn_80191AE0((u32)mtx, 0);
    } else {
        fn_80193764((f32*)mtx, (f32*)NAVI_J3DSYS.mNBTScale);
        fn_80191AE0((u32)mtx, 0);
    }
}

extern "C" void fn_80193100(f32*);
extern "C" void fn_80195D7C(const J3DShapeMtxConcatView* shapeMtx) {
    Mtx mtx;
    Mtx* view = &NAVI_J3DSYS.mViewMtx;
    u16 idx = shapeMtx->mUseMtxIndex;
    J3DModel* model = NAVI_J3DSYS.mModel;
    u16 drawIdx = model->mModelData->mJointTree.mMtxData.mDrawMtxIdx[idx];
    if (model->mModelData->mJointTree.mMtxData.mDrawMtxFlag[idx] == 0) {
        fn_801C5DA8((u32)view, (u8*)model->mMtxBuffer->mUserAnmMtx[drawIdx], (u8*)mtx);
    } else {
        fn_801C5DA8((u32)view, (u8*)model->mMtxBuffer->mWeightEnvelopeMatrices[drawIdx], (u8*)mtx);
    }
    fn_80193100((f32*)mtx);
    fn_80191A60((u8*)mtx, 0);
    if (lbl_802FF6BC[shapeMtx->mUseMtxIndex] == 1) {
        if (!lbl_802FF6C0) {
            fn_80191AE0((u32)mtx, 0);
        } else {
            fn_80193764((f32*)mtx, (f32*)NAVI_J3DSYS.mNBTScale);
            fn_80191AE0((u32)mtx, 0);
        }
    
    } else {
        Mtx33 normal;
        fn_8019323C(mtx, normal[0]);
        if (!lbl_802FF6C0) {
            fn_80191B4C(normal, 0);
        } else {
            fn_801937C8(normal, (s32)NAVI_J3DSYS.mNBTScale);
            fn_80191B4C(normal, 0);
        }
    }
}

#pragma pop

#pragma use_lmw_stmw reset
extern void* lbl_80299CF8[];
extern "C" void* fn_80195EB8(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80299CF8;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_80299E10;
            if (ptr != nullptr) {
                *(void**)ptr = lbl_80299E38;
            }
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" u32 fn_80195F24(void) { return 0x534D5942; }

extern "C" void fn_80195F30(void) {}

extern "C" u16 fn_80195F34(u8* p) { return *(u16*)(p + 4); }

extern void* lbl_80299D50[];
extern "C" void* fn_80195F3C(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80299D50;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_80299E10;
            if (ptr != nullptr) {
                *(void**)ptr = lbl_80299E38;
            }
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" u32 fn_80195FA8(void) { return 0x534D4242; }

extern void* lbl_80299DA8[];
extern "C" void* fn_80195FB4(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80299DA8;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_80299E10;
            if (ptr != nullptr) {
                *(void**)ptr = lbl_80299E38;
            }
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" u32 fn_80196020(void) { return 0x534D4D43; }

extern "C" u16 fn_8019602C(u8* p) { return *(u16*)(p + 8); }

extern "C" u16 fn_80196034(u8* p, u16 idx) { return ((u16*)*(void**)(p + 0xC))[idx]; }

extern "C" void fn_80196044(void) {}

extern void* lbl_80299DF0[];
extern "C" void* fn_80196048(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80299DF0;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_80299E38;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" u32 fn_801960A4(void) { return 0x534D4D4C; }

extern "C" u16 fn_801960B0(u8* p) { return *(u16*)(p + 8); }

extern "C" u16 fn_801960B8(u8* p, u16 idx) { return ((u16*)*(void**)(p + 0xC))[idx]; }

extern void* lbl_80299E10[];
extern "C" void* fn_801960C8(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80299E10;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_80299E38;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" u32 fn_80196124(void) { return 0x534D4356; }

extern "C" void* fn_80196130(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80299E38;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" u32 fn_80196178(void) { return 0x534D5458; }

