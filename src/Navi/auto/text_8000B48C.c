// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x8000b48c-0x8000d388 (30 functions). split_file divides it into the game's real files.
#include "types.h"
struct Heap_8000B48C {
    virtual void v08();
    virtual void v0C();
    virtual s32 getHeapType() const;
};

extern f32 lbl_802F0BC0[][2];
extern const f32 lbl_802FFB64;
extern const f32 lbl_802FFB60;
extern "C" void fn_8015AB1C(void*);
extern "C" void fn_801C5DA8(const f32 (*)[4], const f32 (*)[4], f32 (*)[4]);
extern "C" void fn_8000C9FC(f32 m[3][4], u32 angle);
extern "C" void fn_8000CAD0(f32 m[3][4], u32 angle);
extern "C" void fn_8000CBA4(f32 m[3][4], u32 angle);

extern "C" BOOL fn_8000B920(void);
extern void* JKRHeap_sSystemHeap;
extern char lbl_80203890[];
extern char lbl_802FEB90[5];
extern "C" void* mDoExt_getZeldaHeap();
extern "C" void* fn_8000F484();
extern "C" void* mDoExt_getArchiveHeap();
extern "C" void* fn_8000F5E4();
extern char lbl_802FB7CC[8];
extern char lbl_802FB7D4[8];
extern char lbl_802FB7DC[8];
extern char lbl_802FB7E4[8];
extern char lbl_802FB7EC[8];
extern char lbl_802FB7F4[8];
extern "C" char* fn_8000B48C(Heap_8000B48C* heap)
{
    char* names = lbl_80203890;
    if (heap == JKRHeap_sSystemHeap) return names + 0x78;
    if (heap == mDoExt_getZeldaHeap()) return names + 0x84;
    if (heap == fn_8000F484()) return names + 0x90;
    if (heap == mDoExt_getArchiveHeap()) return names + 0x9c;
    if (heap == fn_8000F5E4()) return names + 0xa8;
    s32 type = heap->getHeapType();
    switch (type) {
    case 'ASTH': return lbl_802FB7CC;
    case 'EXPH': return lbl_802FB7D4;
    case 'SLID': return lbl_802FB7DC;
    case 'STDH': return lbl_802FB7E4;
    case 'UNIT': return lbl_802FB7EC;
    case 0: return lbl_802FB7F4;
    default:
        s32 tag = type;
        const char* bytes = (const char*)&tag;
        lbl_802FEB90[0] = bytes[0];
        lbl_802FEB90[1] = bytes[1];
        lbl_802FEB90[2] = bytes[2];
        lbl_802FEB90[3] = bytes[3];
        lbl_802FEB90[4] = 0;
        return lbl_802FEB90;
    }
}

extern "C" BOOL fn_8000B920(void)
{
    return TRUE;
}

extern "C" char* fn_8000BECC(char* p)
{
	char* q = *(char**)(p + 0x18);
	if (q != 0) q -= 0xc;
	return q;
}

extern "C" char* fn_8000BEE0(char** p) {
    char* q = *p;
    if (q != 0) q -= 0xc;
    return q;
}

extern "C" int fn_8000BEF4(int p) { return p + 0x40; }

extern "C" int fn_8000BEFC(int p) { return *(int*)(p + 0xc); }

extern "C" int fn_8000BF04(int* p) { return *p; }

extern "C" void* JKRHeap_sSystemHeap;
extern "C" void* lbl_802FF548;
extern "C" void fn_8000B928(void*);
extern "C" void* fn_8000BF0C(void)
{
	return JKRHeap_sSystemHeap;
}

extern "C" void* fn_8000BF14(void)
{
	return JKRHeap_sSystemHeap;
}

extern "C" void fn_8000BF1C(void)
{
	fn_8000B928(lbl_802FF548);
}

extern "C" void fn_8000C8A4(f32 matrix[3][4], s32 param_2, s32 param_3, s32 param_4) {
    f32 m[3][4];
    if ((short)param_4 != 0) {
        fn_8000CBA4(m, param_4);
        fn_801C5DA8(matrix, m, matrix);
    }
    if ((short)param_3 != 0) {
        fn_8000CAD0(m, param_3);
        fn_801C5DA8(matrix, m, matrix);
    }
    if ((short)param_2 != 0) {
        fn_8000C9FC(m, param_2);
        fn_801C5DA8(matrix, m, matrix);
    }
}

extern "C" void fn_8000C950(f32 matrix[3][4], s32 param_2, s32 param_3, s32 param_4) {
    f32 m[3][4];
    if ((short)param_3 != 0) {
        fn_8000CAD0(m, param_3);
        fn_801C5DA8(matrix, m, matrix);
    }
    if ((short)param_2 != 0) {
        fn_8000C9FC(m, param_2);
        fn_801C5DA8(matrix, m, matrix);
    }
    if ((short)param_4 != 0) {
        fn_8000CBA4(m, param_4);
        fn_801C5DA8(matrix, m, matrix);
    }
}

extern "C" void fn_801C61AC(void*);
extern f32 g_mDoMtx_stack_now[3][4];
extern "C" void fn_8000C9FC(f32 m[3][4], u32 angle) {
    f32 c = lbl_802F0BC0[(angle >> 5) & 0x7FF][1];
    f32 s = lbl_802F0BC0[(angle >> 5) & 0x7FF][0];
    m[0][0] = lbl_802FFB60;
    m[0][1] = lbl_802FFB64;
    m[0][2] = lbl_802FFB64;
    m[0][3] = lbl_802FFB64;
    m[1][0] = lbl_802FFB64;
    m[1][1] = c;
    m[1][2] = -s;
    m[1][3] = lbl_802FFB64;
    m[2][0] = lbl_802FFB64;
    m[2][1] = s;
    m[2][2] = c;
    m[2][3] = lbl_802FFB64;
}

extern "C" void fn_8000CA54(f32 matrix[3][4], u32 angle) {
    f32 m[3][4];
    f32 c = lbl_802F0BC0[(angle >> 5) & 0x7FF][1];
    f32 s = lbl_802F0BC0[(angle >> 5) & 0x7FF][0];
    m[0][1] = lbl_802FFB64;
    m[0][0] = lbl_802FFB60;
    m[0][2] = lbl_802FFB64;
    m[0][3] = lbl_802FFB64;
    m[1][0] = lbl_802FFB64;
    m[1][1] = c;
    m[1][2] = -s;
    m[1][3] = lbl_802FFB64;
    m[2][0] = lbl_802FFB64;
    m[2][1] = s;
    m[2][2] = c;
    m[2][3] = lbl_802FFB64;
    fn_801C5DA8(matrix, m, matrix);
}

extern "C" void fn_8000CAD0(f32 m[3][4], u32 angle) {
    f32 c = lbl_802F0BC0[(angle >> 5) & 0x7FF][1];
    f32 s = lbl_802F0BC0[(angle >> 5) & 0x7FF][0];
    m[0][0] = c;
    m[0][1] = lbl_802FFB64;
    m[0][2] = s;
    m[0][3] = lbl_802FFB64;
    m[1][0] = lbl_802FFB64;
    m[1][1] = lbl_802FFB60;
    m[1][2] = lbl_802FFB64;
    m[1][3] = lbl_802FFB64;
    m[2][0] = -s;
    m[2][1] = lbl_802FFB64;
    m[2][2] = c;
    m[2][3] = lbl_802FFB64;
}

extern "C" void fn_8000CB28(f32 matrix[3][4], u32 angle) {
    f32 m[3][4];
    f32 c = lbl_802F0BC0[(angle >> 5) & 0x7FF][1];
    f32 s = lbl_802F0BC0[(angle >> 5) & 0x7FF][0];
    m[0][0] = c;
    m[0][1] = lbl_802FFB64;
    m[0][2] = s;
    m[0][3] = lbl_802FFB64;
    m[1][0] = lbl_802FFB64;
    m[1][1] = lbl_802FFB60;
    m[1][2] = lbl_802FFB64;
    m[1][3] = lbl_802FFB64;
    m[2][0] = -s;
    m[2][1] = lbl_802FFB64;
    m[2][2] = c;
    m[2][3] = lbl_802FFB64;
    fn_801C5DA8(matrix, m, matrix);
}

extern "C" void fn_8000CBA4(f32 m[3][4], u32 angle) {
    f32 c = lbl_802F0BC0[(angle >> 5) & 0x7FF][1];
    f32 s = lbl_802F0BC0[(angle >> 5) & 0x7FF][0];
    m[0][0] = c;
    m[0][1] = -s;
    m[0][2] = lbl_802FFB64;
    m[0][3] = lbl_802FFB64;
    m[1][0] = s;
    m[1][1] = c;
    m[1][2] = lbl_802FFB64;
    m[1][3] = lbl_802FFB64;
    m[2][0] = lbl_802FFB64;
    m[2][1] = lbl_802FFB64;
    m[2][2] = lbl_802FFB60;
    m[2][3] = lbl_802FFB64;
}

extern "C" void fn_8000CBFC(f32 matrix[3][4], u32 angle) {
    f32 c = lbl_802F0BC0[(angle >> 5) & 0x7FF][1];
    f32 m[3][4];
    f32 s = lbl_802F0BC0[(angle >> 5) & 0x7FF][0];
    m[0][0] = c;
    m[0][2] = lbl_802FFB64;
    m[0][3] = lbl_802FFB64;
    m[0][1] = -s;
    m[1][0] = s;
    m[1][1] = c;
    m[1][2] = lbl_802FFB64;
    m[1][3] = lbl_802FFB64;
    m[2][0] = lbl_802FFB64;
    m[2][1] = lbl_802FFB64;
    m[2][2] = lbl_802FFB60;
    m[2][3] = lbl_802FFB64;
    fn_801C5DA8(matrix, m, matrix);
}

extern "C" void* fn_8000CEC4(void* ptr, s16 param_2) {
    if (ptr != nullptr && param_2 > 0) {
        fn_8015AB1C(ptr);
    }
    return ptr;
}

extern const f32 lbl_802FF238;
extern "C" void fn_801158C0(f32*, f32*, f32*);
extern "C" bool fn_80115AC8(f32*);
extern "C" void fn_801C6350(f32 (*)[4], f32*, f32*, f32*);
extern "C" void fn_8000CF00(register f32 (*matrix)[4], const f32* eye, const f32* target, const f32* up, register u32 angle)
{
    f32 m[3][4];
    f32 a[3];
    a[0] = eye[0]; a[1] = eye[1]; a[2] = eye[2];
    f32 b[3];
    b[0] = target[0]; b[1] = target[1]; b[2] = target[2];
    f32 c[3];
    c[0] = up[0]; c[1] = up[1]; c[2] = up[2];
    f32 diff[3];
    fn_801158C0(diff, a, b);
    f32 dir[3];
    dir[0] = diff[0]; dir[1] = diff[1]; dir[2] = diff[2];
    if (!fn_80115AC8(dir)) b[2] += 1.0f;
    if ((f32)__fabs(c[0]) < lbl_802FF238 &&
        (f32)__fabs(c[1]) < lbl_802FF238 &&
        (f32)__fabs(c[2]) < lbl_802FF238) {
        c[1] = 1.0f;
    }
    fn_801C6350(matrix, a, c, b);
    f32 co = lbl_802F0BC0[(angle >> 5) & 0x7FF][1];
    f32 s = lbl_802F0BC0[(angle >> 5) & 0x7FF][0];
    m[0][0] = co;
    m[0][1] = -s;
    m[0][2] = 0.0f;
    m[0][3] = 0.0f;
    m[1][0] = s;
    m[1][1] = co;
    m[1][2] = 0.0f;
    m[1][3] = 0.0f;
    m[2][0] = 0.0f;
    m[2][1] = 0.0f;
    m[2][2] = 1.0f;
    m[2][3] = 0.0f;
    fn_801C5DA8(m, matrix, matrix);
}

#pragma fp_contract off
extern "C" void mDoMtx_concatProjView(f32 (*self)[4], const f32 (*m)[4], f32 (*out)[4]) {
    fn_801C5DA8(self, m, out);
    out[3][0] = self[3][2] * m[2][0] + (self[3][0] * m[0][0] + self[3][1] * m[1][0]);
    out[3][1] = self[3][2] * m[2][1] + (self[3][0] * m[0][1] + self[3][1] * m[1][1]);
    out[3][2] = self[3][2] * m[2][2] + (self[3][0] * m[0][2] + self[3][1] * m[1][2]);
    out[3][3] = self[3][3] + (self[3][2] * m[2][3] + (self[3][0] * m[0][3] + self[3][1] * m[1][3]));
}

#pragma fp_contract off
extern "C" int mDoMtx_inverseTranspose(const f32 src[3][4], f32 dst[3][4]) {
    f32 det = src[0][0] * src[1][1] * src[2][2] +
              src[0][1] * src[1][2] * src[2][0] +
              src[0][2] * src[1][0] * src[2][1] -
              src[2][0] * src[1][1] * src[0][2] -
              src[1][0] * src[0][1] * src[2][2] -
              src[0][0] * src[2][1] * src[1][2];

    if (0.0f == det) {
        return 0;
    }

    f32 invDet = 1.0f / det;
    f32 a00 = src[0][0];
    f32 a10 = src[1][0];
    f32 m20 = invDet * (src[0][1] * src[1][2] - src[1][1] * src[0][2]);
    f32 m21 = invDet * -(a00 * src[1][2] - src[0][2] * a10);
    f32 m22 = invDet * (a00 * src[1][1] - a10 * src[0][1]);
    f32 m00 = invDet * (src[1][1] * src[2][2] - src[2][1] * src[1][2]);
    f32 m01 = invDet * -(a10 * src[2][2] - src[2][0] * src[1][2]);
    f32 m02 = invDet * (a10 * src[2][1] - src[2][0] * src[1][1]);
    f32 m10 = invDet * -(src[0][1] * src[2][2] - src[2][1] * src[0][2]);
    f32 m11 = invDet * (a00 * src[2][2] - src[2][0] * src[0][2]);
    f32 m12 = invDet * -(src[0][0] * src[2][1] - src[2][0] * src[0][1]);

    dst[2][0] = m20;
    dst[2][1] = m21;
    dst[2][2] = m22;
    dst[0][0] = m00;
    dst[0][1] = m01;
    dst[0][2] = m02;
    dst[0][3] = 0.0f;
    dst[1][0] = m10;
    dst[1][1] = m11;
    dst[1][2] = m12;
    dst[1][3] = 0.0f;
    dst[2][3] = 0.0f;
    return 1;
}
#pragma fp_contract reset

#pragma fp_contract reset
extern "C" void fn_8000D318(void) {
    f32 m[3][4];
    fn_801C61AC(m);
    fn_801C5DA8(g_mDoMtx_stack_now, m, g_mDoMtx_stack_now);
}

extern "C" void fn_801C622C(void*);
extern "C" void fn_8000D350(void) {
    f32 m[3][4];
    fn_801C622C(m);
    fn_801C5DA8(g_mDoMtx_stack_now, m, g_mDoMtx_stack_now);
}

