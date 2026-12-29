#define GX_WGPIPE_VOLATILE
#include "types.h"
#include "JSystem/JGeometry/Vec.h"
extern "C" f32 fn_801C6988(const Vec*);
#include "Navi/JSystem/studio_object.h"
extern "C" f32 fn_801326B0(u16 n, void* t, f32 x = 0.0f);
extern "C" void fn_80130BC4(void* a, JGeometry::TVec3f* out);
extern "C" void fn_801D9F18(s32, s32);
extern "C" void fn_801DB8C4(s32, s32, s32);
extern f32 lbl_803016A8;
extern f32 lbl_803016AC;
extern f32 lbl_803016B8;
extern f32 lbl_803016C8;
extern "C" void* fn_8015A90C(s32 size);
extern "C" void* lbl_802FF310;
extern "C" void JUTDirectPrint_changeFrameBuffer(u8* p, void* buf, u16 w, u16 h);
extern "C" void fn_801DE4F4(s32, void*);
extern "C" void fn_8013F0A8(s32 idx, u8* out);
extern "C" void fn_801191F0(void*, s32);
extern "C" void GXSetArray(int, const void*, u8);
extern "C" void GXSetTevOrder(int, int, int, int);
extern "C" void GXSetTexCoordGen2(int, int, int, u32, u8, u32);
extern "C" void GXSetTevDirect(int);
extern "C" void GXSetNumTevStages(u8);
extern "C" void GXSetNumIndStages(u8);
extern "C" void GXSetMisc(int, u32);
extern "C" void GXSetClipMode(int);
extern "C" void GXSetNumTexGens(u8);
extern u8 lbl_80290B80[];
extern u8 lbl_80290CE0[];
extern "C" void GXSetTevColorIn(int, int, int, int, int);
extern "C" void GXSetTevAlphaIn(int, int, int, int, int);
extern "C" void GXSetTevColorOp(int, int, int, int, int, int);
extern "C" void GXSetTevAlphaOp(int, int, int, int, int, int);
extern "C" void fn_801DE160(int, int, int);
extern "C" void GXSetIndTexCoordScale(int, int, int);
extern "C" void fn_801DDEA4(int, void*, s8);
extern "C" void fn_801DDE38(int, int, int, int, int, int, int, int, int, int);

extern "C" void fn_8012302C(void* p, s32 n);
extern "C" void fn_8011F878(void*, u8, u8, u8);
extern "C" void fn_80167A18(void* a, void* b, void* c, void* d);
struct NaviRGB8 { u8 r, g, b; };
#include "stdarg.h"
struct Vec3f { f32 x, y, z; };
extern "C" void fn_801290EC(void);
extern "C" void fn_801290F0(u8* self, void* p);
extern "C" void fn_80129128(void* work, Mtx mtx);
extern "C" void fn_80129734(void* self, u8* obj, f32* out);
extern "C" void fn_80129750(void* param_1, f32* param_2, f32* param_3);
extern "C" void fn_8012976C(void* a, const Vec3f* src, Vec3f* dst);
extern "C" void fn_801297A0(u8* obj, s32 param_2, f32* out);
extern "C" void fn_801297BC(u8* p, const JGeometry::TVec3f* src, JGeometry::TVec3f* out);
extern "C" void fn_80129854(f32* param_1, f32 param_2, f32 param_3);
extern "C" void fn_80129894(f32* m, f32 s, f32 c);
extern "C" void fn_801298D4(f32* param_1, f32 param_2, f32 param_3);
extern "C" void fn_80129914(f32* m, f32 s, f32 c);
extern "C" void fn_80129970(f32* p, f32 a, f32 b);
extern "C" void fn_801299BC(f32* p, f32 a, f32 b);
extern "C" void fn_80129A08(f32* p, f32 a, f32 b);
// The particle shapes' display lists (jpa_dl, jpa_dl_x) and function tables. The draw functions
// reach the tables from the start of .data, so they stay the first data of this file.
u8 lbl_80290DA0[32] __attribute__((aligned(32))) = {
    0x80, 0x00, 0x04, 0x00, 0x00, 0x01, 0x01, 0x02, 0x02, 0x03, 0x03,
};
u8 lbl_80290DC0[32] __attribute__((aligned(32))) = {
    0x80, 0x00, 0x08, 0x00, 0x00, 0x01, 0x01, 0x02, 0x02, 0x03, 0x03, 0x48,
    0x00, 0x49, 0x01, 0x4a, 0x02, 0x4b, 0x03,
};
void* lbl_80290DE0[3] = {
    (void*)fn_801290EC,
    (void*)fn_801290F0,
    (void*)fn_80129128,
};
void* p_direction[5] = {
    (void*)fn_80129734, (void*)fn_80129750, (void*)fn_8012976C,
    (void*)fn_801297A0, (void*)fn_801297BC,
};
void* p_rot[5] = {
    (void*)fn_80129854, (void*)fn_80129894, (void*)fn_801298D4,
    (void*)fn_80129914, (void*)fn_80129854,
};
void* p_plane[3] = {
    (void*)fn_80129970,
    (void*)fn_801299BC,
    (void*)fn_80129A08,
};
class Unk80127A4CListener {
public:
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void* owner, void* item, void* arg);
};
class Unk801334ACObj {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual double vf5(double);
};
struct Unk801334AC {
    f32 val;
    u32 count;
    u32 pad;
    Unk801334ACObj* obj;
};
extern "C" int fn_801E4334(char* buf, u32 n, const void* fmt, va_list args);
extern "C" void fn_80123628(void* p, char* s);
extern "C" void fn_80123928(void* p, const void* fmt, va_list args);
extern "C" void* fn_8015A9A8(int, void*, int);
extern void* JKRHeap_sCurrentHeap;
extern void* lbl_802FF360;
extern void* lbl_802FF348;
extern char lbl_80290AF4[];
extern "C" void* fn_80122E40(void* a, void* b, void* c, s32 d);
extern "C" void fn_80123B6C(void* a, void* b);
extern "C" void fn_80167A68(void* a, void* b);
extern "C" void* fn_80123EB8(void);
extern "C" void fn_80123EB0(void* p);
extern "C" void* fn_80123EA8(void);
extern "C" void fn_80123EA0(void* p);
extern "C" void fn_8015D0B8(void* p, int n);
extern "C" void* fn_80159BE0(u32 size, u32 align, void* p);
extern "C" int fn_80122FB0(int param_1, int param_2);
extern "C" u32 fn_80122FC0(u32 param_1, u32 param_2);
extern "C" void fn_80122FD0(void* p);
extern "C" void fn_80123AFC(void* p, void* q);
extern "C" void fn_8013AF98(void* a, void* b);
extern "C" void fn_80139DEC(void* a, void* b);
extern char lbl_80291450[];

extern "C" void fn_801DBA5C(s32 v, s32 n);
extern "C" void fn_80132450(s16 a, s16 b, s16 c, void* out);
extern "C" void fn_801C5DA8(void* a, void* b, void* c);
extern "C" void fn_801C6684(void* a, void* b, void* c);

extern s32 lbl_802FDDB0;
extern f32 lbl_80301788;
extern f32 lbl_80301694;
extern f32 lbl_80301698;
extern f32 lbl_80301794;
extern f64 lbl_80301778;
extern f32 lbl_802F0BC0[][2];
// JMASSin / JMASCos, on this game's name for the sine/cosine table.
inline f32 NaviSin(s16 angle) { return lbl_802F0BC0[(u16)angle >> 5][0]; }
inline f32 NaviCos(s16 angle) { return lbl_802F0BC0[(u16)angle >> 5][1]; }
// JMath::TRandom_fast_, as embedded in the particle emitter (+0xC4).
struct NaviRandom {
    u32 seed;
    u32 get() { return seed = seed * 0x19660D + 0x3C6EF35F; }
    f32 get_ufloat_1() {
        union { f32 f; u32 s; } out;
        out.s = (get() >> 9) | 0x3F800000;
        return out.f - 1.0f;
    }
};
// JPABaseEmitter's random getters.
struct NaviEmitterRandom {
    u8 pad[0xC4];
    NaviRandom rndm;
    f32 get_r_f() { return rndm.get_ufloat_1(); }
    f32 get_r_zp() { f32 f = rndm.get_ufloat_1(); return f + f - 1.0f; }
    f32 get_r_zh() { return rndm.get_ufloat_1() - 0.5f; }
    s16 get_r_ss() { return (s16)(rndm.get() >> 16); }
};
extern "C" void fn_80123EC0(void* a, ...);
extern "C" void fn_80124034(void* a, ...);
extern "C" void fn_80123FC8(const void* fmt, va_list args);
extern "C" void fn_80124110(void* p);
extern "C" void fn_801E4250(char* buf, u32 n, const char* fmt, ...); // snprintf
extern "C" BOOL OSEnableInterrupts(void);
extern "C" BOOL OSRestoreInterrupts(BOOL level);
extern "C" void fn_8015AB1C(void* p);
extern "C" s32 fn_801C7C6C(void* a, void* b);
extern "C" void fn_801C7D34(void* p);
#include "dolphin/os/OSFastCast.h"
#include "dolphin/os/OSAlarm.h"

struct NaviThreadAlarm {
    OSAlarm alarm;
    u32 thread;
};
#include "dolphin/os/OSTime.h"
#include "dolphin/gx/GXStruct.h"
#include "JSystem/JParticle/JPAList.h"
#include "Navi/JSystem/jut_proc_bar.h"
extern "C" void fn_8013A57C(void);
extern "C" void* fn_80139950(void*, void*, void*);
extern "C" void fn_801334AC(Unk801334AC* p, f32 scale);
extern "C" void fn_8013345C(f32*);
extern void* lbl_802925EC[];
extern void* lbl_80292558[];
struct Unk8012092C {
    void** vt;
    s32 m4;
    u16 m8;
    u16 mA;
    u8 padC[3];
    u8 mF;
    u8 pad10[0x10];
    s32 m20;
    s32 m24;
};
// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x8011f23c-0x80135cf8 (427 functions). split_file divides it into the game's real files.

extern void* lbl_80290ACC[];

extern void* lbl_80298574[];
extern "C" u8 fn_801268E4(void* a, void* b, void* c);
extern f32 lbl_803016CC;
extern "C" void fn_80130090(void** param_1, u8* param_2);
extern void* lbl_80298520[];
extern "C" void fn_80168E04(void* p);
extern "C" void fn_801688F0(void* p, u32* a, u32* b, u32* c, u32* d);
extern "C" void fn_80168A38(void* p, void* rect);

struct Font_8011FAFC {
    virtual void v2();
    virtual void setGX();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual int getHeight();
    virtual int getWidth();
};

struct Color32 {
    u8 r, g, b, a;
};

struct Unk80168Base {
    void** vt;
    u8 pad[0xCC];
    ~Unk80168Base() { vt = lbl_80298520; }
};

struct Unk80168 : Unk80168Base {
    Unk80168() { fn_80168E04(this); }
    ~Unk80168() { vt = lbl_80298574; }
};

struct Unk80120880 {
    void** vt;
    s32 m4;
    u16 m8;
    u16 mA;
    u32 mC;
    f32 x0, y0, x1, y1;
    s32 m20;
    u32 m24;
};
extern "C" void* lbl_802FF364;
extern "C" void* lbl_802FF368;
extern "C" void* lbl_802FF370;
extern "C" void* fn_801328F8(void* ptr, s16 param_2);
extern char lbl_802911E4[];


static inline void fn_80133624_set(u8* self, int i, f32 v) {
    u8* e = *(u8**)(self + 4) + i * 0x14;
    *(void**)(e + 8) = (void*)fn_8013345C;
    *(u32*)(e + 4) = 0;
    *(f32*)(e + 0xC) = v;
}

class Unk80133A44Listener {
public:
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void* owner);
    virtual void vf5(void* owner);
};
class Unk8012B8B4Listener {
public:
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void* owner, void* arg);
};
extern const f32 lbl_803016E0;
extern const f32 lbl_803016E4;
extern const f32 lbl_803017B0;
extern "C" void fn_8012C274(void*);
extern "C" void fn_8015AB1C(void* ptr);
extern u8 lbl_802FF334;
extern f32 lbl_802FEAB4;
extern "C" void fn_80166C08(void*, int);
extern "C" void fn_80166FC4(void* a, void* b);
extern "C" void JSUPtrList_append(void* a, void* b);
extern "C" void fn_80130404(void* a, void* b, s32 c);
class Unk80133ABCList {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6(void* owner, u32 n);
};
class Unk80133ABCObj {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(void* list, f32 v);
};
struct Unk80133ABCElem {
    f32 m0;
    s32 m4;
    void (*m8)(void* elem, f32 v);
    Unk80133ABCObj* m10;
    f32 mC;
};
struct Unk80133ABCArr {
    Unk80133ABCList* m0;
    Unk80133ABCElem* m4;
    s32 m8;
};
class Unk80133ABCCb {
public:
    virtual void vf0(void* list, f32 v);
};
struct Unk80133ABCItem {
    f32 m0;
    s32 m4;
    void (*m8)(void* elem, f64 v);
    f32 mC;
    Unk80133ABCCb* m10;
};
class Unk80133ABCMgr {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void* owner, u32 n);
    Unk80133ABCItem* m4;
    s32 m8;
};
extern "C" void* fn_8011F23C(void* param_1, s16 param_2) {
    if (param_1) {
        fn_80166C08(param_1, 0);
        if (param_2 > 0) {
            fn_8015AB1C(param_1);
        }
    }
    return param_1;
}

#include "Navi/JSystem/JUTException.h"
// JUTDirectPrint's tables, one after the other from lbl_80290788.
struct NaviDirectPrintTables {
    // Rows of a character; the ones from 100 on are in the second table.
    static const u32* rowAt(const u32* table, int offset) {
        const u8* row = (const u8*)table;
        row += offset;
        return (const u32*)row;
    }
    // Doubles each of the top six bits, for the wide frame buffers.
    u32 getWideBits(u32 data) {
        u32* bits = twiceBit;
        u32 a = bits[(data >> 26) & 3];
        u32 b = bits[(data >> 28) & 3] << 4;
        u32 c = bits[(data >> 30) & 3] << 8;
        return (a | b | c) << 19;
    }

    /* 0x000 */ u8 asciiTable[128];
    /* 0x080 */ u32 fontData[64];
    /* 0x180 */ u32 fontData2[77];
    /* 0x2B4 */ u32 twiceBit[4];
};
extern "C" void* fn_8011F290(void)
{
	u8* iVar1 = (u8*)lbl_802FF310;
	if (iVar1 == 0) {
		iVar1 = (u8*)fn_8015A90C(0x2c);
		if (iVar1 != 0) {
			*(s32*)(iVar1 + 0x18) = -1;
			JUTDirectPrint_changeFrameBuffer(iVar1, 0, 0, 0);
			fn_8011F878(iVar1, 0xff, 0xff, 0xff);
		}
		lbl_802FF310 = iVar1;
	}
	return lbl_802FF310;
}

extern "C" void fn_8011F304(u8* p, s32 x, s32 y, s32 w, s32 h) {
    s32 row = 0;
    s32 i;
    s32 temp_r5;
    u32 ctr;
    s16* dst;

    if (*(u32*)p == 0) {
        return;
    }
    if (*(u16*)(p + 4) > 0x190) {
        x *= 2;
        w *= 2;
    }
    if (*(u16*)(p + 6) > 0x12C) {
        y *= 2;
        h *= 2;
    }
    dst = (s16*)(*(u8**)(p + 0x14) + (*(u16*)(p + 8) * y * 2 + x * 2));
    for (row = 0; row < h; row++) {
        i = 0;
        if (w > 0) {
            temp_r5 = w - 8;
            if (w > 8) {
                ctr = (u32)(temp_r5 + 7) >> 3;
                if (temp_r5 > 0) {
                    do {
                        dst[0] = 0x1080;
                        i += 8;
                        dst[1] = 0x1080;
                        dst[2] = 0x1080;
                        dst[3] = 0x1080;
                        dst[4] = 0x1080;
                        dst[5] = 0x1080;
                        dst[6] = 0x1080;
                        dst[7] = 0x1080;
                        dst += 8;
                    } while (--ctr != 0);
                }
            }
            if (i < w) {
                ctr = w - i;
                do {
                    *dst++ = 0x1080;
                    i++;
                } while (--ctr != 0);
            }
        }
        dst += *(u16*)(p + 8) - w;
    }
}

#pragma push
#pragma use_lmw_stmw off
extern "C" void fn_8011F3FC(void* self, int posX, int posY, int ch) {
    extern u8 lbl_80290788[];
    NaviJUTDirectPrint* print = (NaviJUTDirectPrint*)self;
    NaviDirectPrintTables* tables = (NaviDirectPrintTables*)lbl_80290788;
    int colIndex;
    const u32* fontData;
    u16* pixel;
    int y;
    int x;
    u32 data;
    u16 value;

    int codepoint = (100 <= ch) ? ch - 100 : ch;
    colIndex = (codepoint % 5) * 6;
    int rowIndex = (codepoint / 5) * 7;
    int rowOffset = rowIndex << 2;

    const u32* row = tables->rowAt(tables->fontData2, rowOffset);
    fontData = (100 > ch) ? tables->rowAt(tables->fontData, rowOffset) : row;

    int scaleX = (print->fbWidth < 400) ? 1 : 2;
    int scaleY = (print->fbHeight < 300) ? 1 : 2;

    pixel = print->frameMemory + print->stride * posY * scaleY + posX * scaleX;
    for (y = 0; y < 7; y++) {
        data = *fontData << colIndex;
        fontData += 1;

        if (scaleX == 1) {
            data = (data & 0xfc000000) >> 1;
        } else {
            data = tables->getWideBits(data);
        }

        for (x = 0; x < scaleX * 6; x += 2) {
            value = (((data & 0x40000000) ? print->charColorY : 0) |
                     ((data & 0x80000000) ? print->charColorCb4 : 32) +
                         ((data & 0x40000000) ? print->charColorCb2 : 64) +
                         ((data & 0x20000000) ? print->charColorCb4 : 32));
            pixel[0] = value;
            if (scaleY > 1)
                pixel[print->stride] = value;

            value = (((data & 0x20000000) ? print->charColorY : 0) |
                     ((data & 0x40000000) ? print->charColorCr4 : 32) +
                         ((data & 0x20000000) ? print->charColorCr2 : 64) +
                         ((data & 0x10000000) ? print->charColorCr4 : 32));
            pixel[1] = value;
            if (scaleY > 1)
                pixel[1 + print->stride] = value;

            pixel += 2;
            data <<= 2;
        }

        pixel += print->stride * scaleY - 6 * scaleX;
    }
}
#pragma pop

// The original has JUTDirectPrint in another file than JUTVideo, so it's never inlined there.
#pragma push
#pragma dont_inline on
extern "C" void JUTDirectPrint_changeFrameBuffer(u8* p, void* buf, u16 w, u16 h)
{
    *(void**)(p + 0x0) = buf;
    *(void**)(p + 0x14) = buf;
    *(s16*)(p + 0x4) = w;
    *(s16*)(p + 0x6) = h;
    *(u16*)(p + 0x8) = (u16)(((u16)w + 0xf) & 0xfff0);
    *(u32*)(p + 0xc) = *(u16*)(p + 0x8) * *(u16*)(p + 0x6) * 2;
}
#pragma pop

extern u8 lbl_802FDD78[8];
extern "C" void fn_8011F6CC(u8* a, u16 b, u16 c, const void* fmt, ...);
#pragma dont_inline on
extern "C" void fn_8011F6A0(u8* a, u16 b, u16 c, void* e) {
    fn_8011F6CC(a, b, c, lbl_802FDD78, e);
}

extern "C" void DCStoreRange(void*, u32);
extern "C" void fn_8011F3FC(void*, int, int, int);
#pragma push
#pragma use_lmw_stmw off
extern "C" void fn_8011F6CC(u8* p, u16 b, u16 c, const void* fmt, ...) {
    extern u8 lbl_80290788[];
    char* s;
    u16 start;
    int len;
    u16 x;
    u16 y;
    va_list args;
    char buf[256];
    if (*(void**)(p + 0x14)) {
        va_start(args, fmt);
        y = c;
        x = b;
        if (*(void**)(p + 0x14)) {
            len = fn_801E4334(buf, sizeof(buf), fmt, args);
            start = b;
            if (len > 0) {
                s = buf;
                while (len > 0) {
                    int glyph = lbl_80290788[*s & 0x7f];
                    if (glyph == 0xfe) {
                        x = start;
                        y += 7;
                    } else if (glyph == 0xfd) {
                        x = x + 48 - ((x - b + 47) % 48);
                    } else {
                        if (glyph != 0xff) fn_8011F3FC(p, x, y, glyph);
                        x += 6;
                    }
                    len--;
                    s++;
                }
            }
            DCStoreRange(*(void**)(p + 0x14), *(u32*)(p + 0xc));
        }
        va_end(args);
    }
}
#pragma pop
extern "C" void fn_8011F848(void* p, NaviRGB8* c) {
    fn_8011F878(p, c->r, c->g, c->b);
}

extern f64 lbl_80301578;
extern f64 lbl_80301580;
extern f64 lbl_80301588;
extern f64 lbl_80301590;
extern f64 lbl_80301598;
extern f64 lbl_803015A0;
extern f64 lbl_803015A8;
extern f64 lbl_803015B0;
extern f64 lbl_803015B8;
extern f64 lbl_803015C0;
extern "C" void fn_8011F878(void* self, u8 r, u8 g, u8 b) {
    u8* p = (u8*)self;
    f64 cb_b = lbl_80301580 * (s32)b;
    f64 cb_r = lbl_80301588 * (s32)r;
    f64 cb_g = lbl_80301590 * (s32)g;
    u16 cb = lbl_80301578 + (cb_b + (cb_r - cb_g));
    f64 cr_r = lbl_80301580 * (s32)r;
    f64 cr_g = lbl_80301598 * (s32)g;
    f64 cr_b = lbl_803015A0 * (s32)b;
    u16 cr = lbl_80301578 + (cr_r - cr_g - cr_b);
    f64 y_b = lbl_803015B0 * (s32)b;
    f64 y_r = lbl_803015B8 * (s32)r;
    f64 y_g = lbl_803015C0 * (s32)g;
    u16 y = (s32)(lbl_803015A8 + (y_b + (y_r + y_g))) << 8;
    p[0x18] = r;
    p[0x19] = g;
    p[0x1a] = b;
    p[0x1b] = 255;
    *(u16*)(p + 0x1c) = y;
    *(u16*)(p + 0x1e) = cb;
    *(u16*)(p + 0x20) = (u32)cb >> 1;
    *(u16*)(p + 0x22) = (u32)cb >> 2;
    *(u16*)(p + 0x24) = cr;
    *(u16*)(p + 0x26) = (u32)cr >> 1;
    *(u16*)(p + 0x28) = (u32)cr >> 2;
}

#pragma dont_inline reset

extern "C" void fn_8011FA0C(void)
{
}

#pragma dont_inline on
extern "C" void fn_8011FA10(void) {
    extern u32 lbl_802FF318;
    extern u8 lbl_802FDD88;
    extern char lbl_802C6448[];
    extern char lbl_802C6488[];
    extern void* lbl_802FF310;
    u32 v;
    if (lbl_802FF318 == 0) {
        v = 0;
    } else {
        if (lbl_802FF318 + 0x10000 != 0xffff) {
            lbl_802FF318--;
        }
        v = lbl_802FF318;
        if (v < 5) {
            v = 0;
        }
    }
    if (v != 0 && lbl_802FDD88 == 1) {
        u8* p = (u8*)lbl_802FF310;
        volatile u32 t;
        u32 cw;
        Color32 c;
        u32 tw;
        t = *(u32*)(p + 0x18);
        c.r = 0xff;
        c.g = 0xc8;
        c.b = 0xc8;
        c.a = 0xff;
        cw = *(u32*)&c;
        fn_8011F848(p, (NaviRGB8*)&cw);
        fn_8011F6A0(p, 0x10, 0x10, lbl_802C6448);
        fn_8011F6A0(p, 0x10, 0x18, lbl_802C6488);
        tw = t;
        fn_8011F848(p, (NaviRGB8*)&tw);
    }
}

extern "C" u32 fn_801CC930();
extern "C" void fn_8011972C(void*, Color32*);
extern "C" void fn_801197E4(void*, f32, f32, f32, f32, const char*, u32, int);
extern "C" unsigned long strlen(const char*);
extern "C" void fn_8011FAFC() {
    extern u32 lbl_802FF318;
    extern u8 lbl_802FDD88;
    extern Font_8011FAFC** lbl_802FF2B0;
    extern char lbl_802C6448[], lbl_802C6488[];
    extern f32 lbl_803015D0, lbl_803015D4, lbl_803015D8;
    u32 time;
    if (!lbl_802FF318) {
        time = 0;
    } else {
        if (lbl_802FF318 != 0xffffffff) --lbl_802FF318;
        time = lbl_802FF318;
        if (time < 5) time = 0;
    }
    if (!time ) return;
    if (lbl_802FDD88 != 1 ) return;
    if (!lbl_802FF2B0) return;
    Font_8011FAFC* font = lbl_802FF2B0[1];
    if (!font) return;
    const u8 shade = ((fn_801CC930() << 2) & 0xf0) | 15;
    ((void (*)(void*))(*(void***)font)[3])(font);
    Color32 copy;
    Color32 color;
    color.r = 255;
    color.b = color.g = shade;
    color.a = 255;
    *(u32*)&copy = *(u32*)&color;
    fn_8011972C(font, &copy);
    {
        fn_801197E4(font, lbl_803015D0, lbl_803015D4, font->getWidth(),
                     ((int (*)(void*))(*(void***)font)[9])(font), lbl_802C6448, strlen(lbl_802C6448), 1);
    }
    {
        fn_801197E4(font, lbl_803015D0, lbl_803015D8, font->getWidth(),
                     ((int (*)(void*))(*(void***)font)[9])(font), lbl_802C6488, strlen(lbl_802C6488), 1);
    }
}

#pragma dont_inline reset
extern "C" void* lbl_802FDD84;
extern "C" void* JUTAssertion_getSDevice(void)
{
	return lbl_802FDD84;
}

extern "C" void fn_801CC710();
extern "C" s64 OSGetTime();
extern "C" int OSEnableInterrupts();
#pragma push
#pragma use_lmw_stmw off
#pragma opt_lifetimes off
extern "C" void JUTAssertion_showAssert_f(u32 device, char* file, int line, const char* fmt, ...) {
    extern void OSReport(const char*, ...);
    extern void fn_801CC840(void*);
    extern void fn_801CC710();
    extern s64 OSGetTime();
    extern int OSEnableInterrupts();
    extern char lbl_80290A50[], lbl_80290A6C[], lbl_802FDD8C[4];
    char msg[256];
    char title[128];
    va_list args;
    va_start(args, fmt);
    fn_801E4334(msg, 255, fmt, args);
    va_end(args);
    if (device & 2) {
        OSReport(lbl_80290A50, file, line);
        OSReport(lbl_802FDD8C, msg);
    }
    if (device & 1) {
        u8* p = (u8*)lbl_802FF310;
        if (!p) return;
        u32 tw;
        Color32 c;
        u32 cw;
        volatile u32 t = *(u32*)(p + 0x18);
        c.r = 255;
        c.g = 255;
        c.b = 255;
        c.a = 255;
        cw = *(u32*)&c;
        fn_8011F848(p, (NaviRGB8*)&cw);
        fn_8011F304(p, 10, 16, 306, 24);
        fn_801E4250(title, 127, lbl_80290A6C, file, line);
        fn_8011F6A0(p, 16, 16, title);
        fn_8011F6A0(p, 16, 24, msg);
        tw = t;
        fn_8011F848(p, (NaviRGB8*)&tw);
        fn_801CC840(*(void**)p);
        fn_801CC710();
        OSEnableInterrupts();
        u32 count = fn_801CC930();
        while (count == fn_801CC930()) {}
        s64 start = OSGetTime();
        while ((OSGetTime() - start) / ((*(volatile u32*)0x800000f8 >> 2) / 1000) < 2000) {}
    }
}
extern "C" void JUTAssertion_setWarningMessage_f(u32 device, char* file, int line, const char* fmt, ...) {
    extern u32 lbl_802FF318;
    extern char lbl_802C6448[];
    extern char lbl_802C6488[];
    extern u32 lbl_802FDD80;
    extern s32 lbl_802FF31C;
    extern u8 lbl_802FF320;
    extern char lbl_80290A84[]; // "WARNING [%s:%d]"
    extern char lbl_80290A94[];
    extern char lbl_802FDD90[2]; // "\n"
    va_list args;
    va_start(args, fmt);
    u32 life = lbl_802FF318;
    bool formatted = false;
    if (life == 0) {
        if (device & 1) {
            lbl_802FF318 = lbl_802FDD80;
            lbl_802FF31C = 3;
            fn_801E4250(lbl_802C6448, 0x3f, lbl_80290A84, file, line);
        }
        fn_801E4334(lbl_802C6488, 0xff, fmt, args);
        formatted = true;
    }
    if (life == 0 || lbl_802FF320 == 0) {
        if (device & 2) {
            fn_80124034(lbl_80290A94, file, line);
            if (!formatted) {
                fn_80123FC8(fmt, args);
            } else {
                fn_80124110(lbl_802C6488);
            }
            fn_80124110(lbl_802FDD90);
        }
    }
    va_end(args);
}
#pragma pop
extern void* lbl_802FDD84;
extern u8 lbl_802FDD88;
extern void* JUTVideo_sManager;
extern void* lbl_80290AB4[];
extern "C" void* fn_8015A90C(s32 size);
extern void fn_8015AB1C(void* ptr);
extern "C" void* fn_80120138(void* ptr, void* param);
extern "C" void* fn_801CB248(void* ptr);
extern "C" void* fn_801CB28C(void* ptr);
extern "C" void fn_801CC8B4(s32 a);
extern "C" void fn_801CC710(void);
extern "C" void fn_801DB70C(void* a);
extern "C" void fn_801BDDBC(void* p, void* data, s32 count);
extern "C" u32 fn_801CC930(void);
typedef void (*VirtualMethod0)(void*, s16);
extern "C" void fn_80120090(u8 param_1) {
    lbl_802FDD88 = param_1;
}

extern "C" void* fn_80120098(void* param_1)
{
	void* allocated = JUTVideo_sManager;
	if (allocated == 0) {
		allocated = fn_8015A90C(0x58);
		if (allocated != 0) {
			allocated = fn_80120138(allocated, param_1);
		}
	}
	JUTVideo_sManager = allocated;
	return *(void**)&JUTVideo_sManager;
}

extern "C" void fn_801200F0(void)
{
	void* obj = JUTVideo_sManager;
	if (obj != 0) {
		VirtualMethod0 vf = (VirtualMethod0)(*((void**)(*((void***)obj)) + 2));
		vf(obj, 1);
		JUTVideo_sManager = 0;
	}
}

extern "C" void fn_801CB570(void* a, void* b);
extern "C" void JUTVideo_setRenderMode(u8* param_1, s32* param_2);
extern "C" void fn_801204F0(void);
extern "C" void fn_80120578(void* arg);
extern "C" void fn_80120294(void* a);
extern s32 lbl_802FF32C;
extern s32 lbl_802FF330;
#include "Navi/JSystem/JFWDisplay.h"
extern "C" void GXCopyDisp(void* dest, u8 clear);
extern "C" void fn_801DAFF4(void); // GXFlush
extern "C" void fn_801CC840(void*); // VISetNextFrameBuffer
extern u8* lbl_802FF340;           // JUTXfb::sManager
// JUTXfb (JSystem/JUtility/JUTXfb.h): the external frame buffers.
struct NaviJUTXfb {
    int getBufferNum() const { return bufferNum; }
    int getDrawnXfbIndex() const { return drawnXfbIndex; }
    int getSDrawingFlag() const { return drawingFlag; }
    void* getDisplayingXfb() const { return displayingXfbIndex >= 0 ? buffer[displayingXfbIndex] : NULL; }
    void setDisplayingXfbIndex(s16 index) { displayingXfbIndex = index; }
    void setSDrawingFlag(s32 flag) { drawingFlag = flag; }

    /* 0x00 */ void* buffer[3];
    /* 0x0C */ u8 xfbAllocated[3];
    /* 0x10 */ int bufferNum;
    /* 0x14 */ s16 drawingXfbIndex;
    /* 0x16 */ s16 drawnXfbIndex;
    /* 0x18 */ s16 displayingXfbIndex;
    /* 0x1C */ s32 drawingFlag;
};
extern "C" void* fn_80120138(void* ptr, void* param) {
    u8* self = (u8*)ptr;
    *(void**)self = (void*)lbl_80290AB4;
    *(s32*)(self + 4) = 0;
    fn_801CB570(*(void**)self, param);
    JUTVideo_setRenderMode(self, (s32*)param);
    self[0x2c] = 1;
    *(s32*)(self + 0x30) = 2;
    fn_801CC8B4(1);
    fn_801CC710();
    *(s32*)(self + 8) = 0;
    *(u32*)(self + 0xc) = fn_801CC930();
    *(s32*)(self + 0x10) = 1;
    *(s32*)(self + 0x18) = 0;
    lbl_802FF32C = OSGetTick();
    lbl_802FF330 = 0xA3930;
    *(void**)(self + 0x1c) = fn_801CB248(fn_80120294);
    *(void**)(self + 0x20) = fn_801CB28C(fn_80120578);
    *(s32*)(self + 0x24) = 0;
    *(s32*)(self + 0x28) = 0;
    fn_801BDDBC(self + 0x38, self + 0x34, 1);
    fn_801DB70C((void*)fn_801204F0);
    return self;
}

extern "C" void* fn_8012022C(void* param_1, s16 param_2) {
    if (param_1 != 0) {
        *(void**)param_1 = lbl_80290AB4;
        fn_801CB248(*(void**)((u8*)param_1 + 0x1c));
        fn_801CB28C(*(void**)((u8*)param_1 + 0x20));
        if (param_2 > 0) {
            fn_8015AB1C(param_1);
        }
    }
    return param_1;
}

extern "C" void fn_80120294(void* retraceCount) {
    if (((NaviJUTVideo*)JUTVideo_sManager)->preRetraceCallback) {
        ((NaviJUTVideo*)JUTVideo_sManager)->preRetraceCallback(retraceCount);
    }

    OSTick tick = OSGetTick();
    lbl_802FF330 = tick - lbl_802FF32C;
    lbl_802FF32C = tick;

    NaviJUTXfb* xfb = (NaviJUTXfb*)lbl_802FF340;
    if (!xfb) {
        fn_801CC8B4(1);
        fn_801CC710();
        return;
    }

    static void* frameBuffer = NULL;

    if (frameBuffer) {
        GXRenderModeObj* renderMode = (GXRenderModeObj*)((NaviJUTVideo*)JUTVideo_sManager)->renderMode;
        JUTDirectPrint_changeFrameBuffer((u8*)lbl_802FF310, frameBuffer, renderMode->fbWidth, renderMode->efbHeight);
    }

    if (((NaviJUTVideo*)JUTVideo_sManager)->isSetBlack == 1) {
        s32 frameCount = ((NaviJUTVideo*)JUTVideo_sManager)->setBlackFrameCount;
        if (frameCount > 0) {
            frameCount--;
        }
        ((NaviJUTVideo*)JUTVideo_sManager)->setBlackFrameCount = frameCount;
        ((NaviJUTVideo*)JUTVideo_sManager)->isSetBlack = frameCount != 0 ? true : false;
        fn_801CC8B4(1);
        fn_801CC710();
        return;
    }

    if (!xfb) {
        fn_801CC8B4(1);
        fn_801CC710();
        return;
    }

    if (xfb->getBufferNum() == 3 || xfb->getBufferNum() == 2) {
        if (!lbl_802FF334) {
            s16 index = xfb->getDrawnXfbIndex();
            xfb->setDisplayingXfbIndex(index);
            if (index < 0) {
                fn_801CC8B4(1);
                fn_801CC710();
            } else {
                fn_801CC840(xfb->getDisplayingXfb());
                fn_801CC710();
                fn_801CC8B4(0);
                frameBuffer = xfb->getDisplayingXfb();
            }
        }
    } else if (xfb->getBufferNum() == 1) {
        if (xfb->getSDrawingFlag() == 0) {
            s16 index = xfb->getDrawnXfbIndex();
            if (index >= 0) {
                xfb->setDisplayingXfbIndex(index);
                GXCopyDisp(xfb->getDisplayingXfb(), 1);
                fn_801DAFF4();
                xfb->setSDrawingFlag(2);
                frameBuffer = xfb->getDisplayingXfb();
                fn_801CC8B4(0);
            } else {
                fn_801CC8B4(1);
            }
        }
        fn_801CC710();
    }
}

extern "C" void fn_801DB3E0(void);
extern "C" void fn_801204BC(void) {
    lbl_802FF334 = 1;
    fn_801DB3E0();
}

extern "C" void fn_801204E4(void) {
    lbl_802FF334 = 0;
}

extern "C" void fn_801CC840(void*);
extern "C" void fn_801CC710(void);
extern u8* lbl_802FF340;
extern "C" void fn_801204F0(void) {
    u8* p = lbl_802FF340;
    if (p != NULL) {
        lbl_802FF334 = 0;
        if (*(s32*)(p + 0x10) == 1 && *(s32*)(p + 0x1c) == 1) {
            *(s32*)(p + 0x1c) = 0;
            if ((*(s16*)(p + 0x16) >= 0 ? ((void**)p)[*(s16*)(p + 0x16)] : NULL) != NULL) {
                fn_801CC840(*(s16*)(p + 0x16) >= 0 ? ((void**)p)[*(s16*)(p + 0x16)] : NULL);
                fn_801CC710();
            }
        }
    }
}

extern "C" u32 fn_801CC930(void);
extern "C" void fn_801BDE1C(void* p, u32 a, u32 b);
extern "C" void fn_80120578(void* arg)
{
    void (*cb)(void*) = *(void (**)(void*))((u8*)JUTVideo_sManager + 0x28);
    if (cb != 0) {
        cb(arg);
    }
    fn_801BDE1C((u8*)JUTVideo_sManager + 0x38, fn_801CC930(), 0);
}

extern "C" void fn_801CBEE8(s32* p);
extern "C" void fn_801CBA20(void);
extern "C" void JUTVideo_setRenderMode(u8* param_1, s32* param_2)
{
    s32* cur = *(s32**)(param_1 + 4);
    if (cur != 0 && *param_2 != *cur) {
        *(u8*)(param_1 + 0x2c) = 1;
        *(s32*)(param_1 + 0x30) = 4;
    }
    *(s32**)(param_1 + 4) = param_2;
    fn_801CBEE8(*(s32**)(param_1 + 4));
    fn_801CC710();
    if (*(u8*)(param_1 + 0x2c) != 0) {
        fn_801CBA20();
        fn_801CBA20();
    }
}

extern "C" void fn_8012063C(void)
{
}

extern "C" void fn_80120640(void* self) {
    *(s16*)((u8*)self + 0x14) = -1;
    *(s16*)((u8*)self + 0x16) = -1;
    *(s16*)((u8*)self + 0x18) = -1;
}

extern "C" void fn_801DBEE8(u16, u16);
extern "C" void* fn_801DBE58(u16);
extern "C" void fn_80120794(void*, u16, void*, void*, void*);
#pragma push
#pragma use_lmw_stmw off
extern "C" u8* JUTXfb_createManager(void* param_1, void* param_2) {
    if (lbl_802FF340 == 0) {
        u8* obj = (u8*)fn_8015A90C(0x20);
        if (obj != 0) {
            *(void**)(obj + 0x10) = param_2;
            *(s16*)(obj + 0x14) = -1;
            *(s16*)(obj + 0x16) = -1;
            *(s16*)(obj + 0x18) = -1;
            *(s32*)(obj + 0x1c) = 99;
            u8* p = *(u8**)((u8*)JUTVideo_sManager + 4);
            u16 a = *(u16*)(p + 6);
            u16 b = *(u16*)(p + 4);
            fn_801DBEE8(a, *(u16*)(p + 8));
            fn_80120794(obj, b, fn_801DBE58(a), param_1, param_2);
        }
        lbl_802FF340 = obj;
    }
    return lbl_802FF340;
}

extern "C" void fn_80120704(void) {
    s32 i;
    void** p;
    u8* obj;
    if ((obj = lbl_802FF340) != 0) {
        for (i = 0, p = (void**)obj; i < 3; i++) {
            if (obj[i + 0xc] != 0 && *p != 0) {
                fn_8015AB1C(*p);
            }
            p++;
        }
        lbl_802FF340 = 0;
        fn_8015AB1C(obj);
    }
    lbl_802FF340 = 0;
}

extern "C" void fn_80120880(Unk80120880* p, s32 x, s32 y, s32 w, s32 h, u32* q) {
    s32 r = x + w;
    s32 b = y + h;
    p->vt = lbl_80290ACC;
    p->mC = *q;
    p->x0 = x;
    p->y0 = y;
    p->x1 = r;
    p->y1 = b;
    p->m4 = 0;
    p->m8 = 0;
    p->mA = 0;
    p->m24 = 0;
    p->m20 = -1;
}

extern "C" void fn_8012092C(Unk8012092C* p) {
    s32 n = p->m20;
    if (n >= 0) {
        p->m20 = n - 1;
        if (n == 0) {
            p->m4 = p->m24;
        }
    }
    switch (p->m4) {
    case 1:
        break;
    case 2: {
        u16 t = p->mA + 1;
        p->mA = t;
        p->mF = (u8)(0xFF - ((s32)(t * 0xFF) / (s32)p->m8));
        if ((u16)p->mA >= (u16)p->m8) {
            p->m4 = 1;
        }
        goto call;
    }
    case 0:
        p->mF = 0xFF;
    default:
        goto call;
    case 3: {
        u16 t = p->mA + 1;
        p->mA = t;
        p->mF = (u8)((s32)(t * 0xFF) / (s32)p->m8);
        if ((u16)p->mA >= (u16)p->m8) {
            p->m4 = 0;
        }
        goto call;
    }
    }
    return;
call:
    void (*fn)(void*) = (void (*)(void*))p->vt[5];
    fn(p);
}

extern "C" void fn_80120A2C(u8* p) {
    if (*(u8*)(p + 0xf) != 0) {
        Unk80168 obj;
        Color32 col = *(Color32*)(p + 0xc);
        Color32 d = col;
        Color32 c = col;
        Color32 b = col;
        Color32 a = col;
        fn_801688F0(&obj, (u32*)&a, (u32*)&b, (u32*)&c, (u32*)&d);
        fn_80168A38(&obj, p + 0x10);
    }
}

extern "C" bool fn_80120ABC(u8* p, u16 v) {
    bool r = *(s32*)(p + 4) == 0;
    if (r) {
        *(s32*)(p + 4) = 2;
        *(u16*)(p + 0xa) = 0;
        *(u16*)(p + 0x8) = v;
    }
    return r;
}

extern "C" bool fn_80120AEC(u8* p, u16 v) {
    bool r = *(s32*)(p + 4) == 1;
    if (r) {
        *(s32*)(p + 4) = 3;
        *(u16*)(p + 0xa) = 0;
        *(u16*)(p + 0x8) = v;
    }
    return r;
}

#pragma pop
extern "C" void* fn_80120B20(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80290ACC;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void* JUTProcBar_create(void) {
    if (lbl_802FF348 == NULL) {
        lbl_802FF348 = new NaviProcBar();
    }
    return lbl_802FF348;
}

extern "C" void fn_80120C98(void) {
    void* p = lbl_802FF348;
    if (p != NULL && p != NULL) {
        lbl_802FF348 = NULL;
        fn_8015AB1C(p);
    }
    lbl_802FF348 = NULL;
}

extern f32 lbl_802FDDA8;
extern f32 lbl_802FDDAC;
extern f32 lbl_803015F0;
extern f32 lbl_803015F4;
extern "C" void JUTProcBar_clear(void) {
    u8* obj = (u8*)lbl_802FF348;
    obj[0x10] = 0xFF;
    obj[0x11] = 0x81;
    obj[0x12] = 0x1E;
    *(OSTick*)obj = OSGetTick();
    obj = (u8*)lbl_802FF348;
    obj[0x38] = 0xFF;
    obj[0x39] = 0x81;
    obj[0x3A] = 0x1E;
    *(OSTick*)(obj + 0x28) = OSGetTick();
    obj = (u8*)lbl_802FF348;
    obj[0x24] = 0xFF;
    obj[0x25] = 0x81;
    obj[0x26] = 0x1E;
    *(OSTick*)(obj + 0x14) = OSGetTick();
    obj = (u8*)lbl_802FF348;
    obj[0x60] = 0xFF;
    obj[0x61] = 0x81;
    obj[0x62] = 0x1E;
    *(OSTick*)(obj + 0x50) = OSGetTick();
    f32 a = lbl_803015F0;
    *(u32*)((u8*)lbl_802FF348 + 0x104) = 0;
    f32 b = lbl_803015F4;
    lbl_802FDDA8 = a;
    lbl_802FDDAC = b;
}

extern "C" void fn_80120DDC(void);
extern "C" void fn_801225F8(u8* p);
extern "C" void fn_80120DA8(u8* p) {
    fn_80120DDC();
    fn_801225F8(p);
}

extern "C" void fn_80122D04(void* param_1) {
    *(u32*)((u8*)param_1 + 4) = 0;
    *(u32*)((u8*)param_1 + 8) = 0;
    *(u32*)((u8*)param_1 + 0xc) = 0;
}

#pragma push
#pragma use_lmw_stmw off
extern "C" void* fn_80122D18(void* a, void* b, void* c) {
    void* r;
    void* p = lbl_802FF360;
    void* q = fn_80159BE0(fn_80122FB0((s32)a, (s32)b), 0, c);
    r = q;
    if (r != NULL) {
        r = fn_80122E40(q, a, b, 1);
    }
    *(u8**)((u8*)r + 0x28) = (u8*)q + 0x6c;
    fn_80122FD0(r);
    fn_80123AFC(p, r);
    return r;
}
#pragma pop
extern "C" void* fn_80122DA8(void* a, void* b, void* c) {
    void* r;
    void* p = lbl_802FF360;
    void* q = (void*)fn_80122FC0((u32)c, (u32)a);
    r = b;
    if (b != NULL) {
        r = fn_80122E40(b, a, q, 0);
    }
    *(u8**)((u8*)r + 0x28) = (u8*)b + 0x6c;
    fn_80122FD0(r);
    fn_80123AFC(p, r);
    return r;
}

extern "C" void* fn_80122F40(void* p, s16 n) {
    if (p != NULL) {
        *(void**)p = lbl_80290AF4;
        fn_80123B6C(lbl_802FF360, p);
        fn_8015D0B8(p, 0);
        if (n > 0) {
            fn_8015AB1C(p);
        }
    }
    return p;
}

extern "C" int fn_80122FB0(int param_1, int param_2)
{
	return (param_1 + 2) * param_2 + 0x6c;
}

extern "C" u32 fn_80122FC0(u32 param_1, u32 param_2)
{
	return (param_1 - 0x6c) / (param_2 + 2);
}

extern "C" void fn_80122FD0(void* p) {
    u32 i;
    *(u32*)((u8*)p + 0x30) = 0;
    *(u32*)((u8*)p + 0x34) = 0;
    *(u32*)((u8*)p + 0x38) = 0;
    *(u32*)((u8*)p + 0x3c) = 0;
    for (i = 0; i < *(u32*)((u8*)p + 0x24); i++) {
        *(u8*)(*(u8**)((u8*)p + 0x28) + (*(s32*)((u8*)p + 0x20) + 2) * i) = 0;
    }
    *(*(u8**)((u8*)p + 0x28)) = 0xff;
    *(*(u8**)((u8*)p + 0x28) + 1) = 0;
}

extern "C" void fn_8012359C(void* p, const void* fmt, ...) {
    va_list args;
    va_start(args, fmt);
    fn_80123928(p, fmt, args);
}

extern "C" void fn_80123628(void* p, char* s) {
    struct Font {
        virtual void vf8() = 0;
        virtual void vfc() = 0;
        virtual void vf10() = 0;
        virtual void vf14() = 0;
        virtual void vf18() = 0;
        virtual void vf1c() = 0;
        virtual void vf20() = 0;
        virtual void vf24() = 0;
        virtual void vf28() = 0;
        virtual void vf2c() = 0;
        virtual void vf30() = 0;
        virtual void vf34() = 0;
        virtual void vf38() = 0;
        virtual void vf3c() = 0;
        virtual bool isLeadByte(int) = 0;
    };
    struct Console {
        u8 pad[0x20];
        u32 width;
        int count;
        u8* buffer;
        int unk2C;
        int top, first, line, column;
        u8 pad40[8];
        u32 height;
        Font* font;
        u8 pad50[8];
        u32 output;
        u8 pad5C[8];
        int tab;
        u8 pad68[2];
        u8 stopFull, stopWrap;
        int next(int n) { return ++n >= count ? 0 : n; }
        u8* linePtr() { return buffer + (width + 2) * line + 1; }
    };
    Console* c = (Console*)p;
    if (!(c->output & 1)) return;
    u8* src = (u8*)s;
    u8* dst = c->linePtr() + c->column;
    while (*src) {
        if (c->stopFull) {
            int next = c->next(c->line);
            if (c->first == next) break;
        }
        if (*src == '\n') {
            src++;
            c->column = c->width;
        } else if (*src == '\t') {
            src++;
            while (c->column < c->width) {
                *dst++ = ' ';
                c->column++;
                if (c->column % c->tab == 0) break;
            }
        } else if (c->font && c->font->isLeadByte(*src)) {
            if (c->column + 1 < c->width) {
                u8 first = *src++;
                int second = *src++;
                dst[0] = first;
                dst[1] = second;
                dst += 2;
                c->column++;
                c->column++;
            } else {
                *dst++ = 0;
                c->column++;
            }
        } else {
            *dst++ = *src++;
            c->column++;
        }
        if (c->column >= c->width) {
            *dst = 0;
            c->line = c->next(c->line);
            c->column = 0;
            c->buffer[(c->width + 2) * c->line] = 0xFF;
            dst = c->linePtr();
            *dst = 0;
            int distance = c->line - c->top;
            distance = distance >= 0 ? distance : distance + c->count;
            if (distance == c->height) c->top = c->next(c->top);
            if (c->line == c->first) c->first = c->next(c->first);
            if (c->line == c->top) c->top = c->next(c->top);
            if (c->stopWrap) break;
        }
    }
    *dst = 0;
}

extern "C" void fn_80123928(void* p, const void* fmt, va_list args) {
    char buf[0x400];
    fn_801E4334(buf, 0x400, fmt, args);
    fn_80123628(p, buf);
}

extern "C" void fn_80123970(u8* p, s32 n)
{
    s32 d;
    s32 s;
    s32 cnt;
    if (n < 0) {
        d = *(s32*)(p + 0x30) - *(s32*)(p + 0x34);
        if (d < 0) {
            d += *(s32*)(p + 0x24);
        }
        if (n < -d) {
            n = -d;
        }
    } else if (n > 0) {
        s = *(s32*)(p + 0x38) - *(s32*)(p + 0x34);
        if (s < 0) {
            s += *(s32*)(p + 0x24);
        }
        cnt = *(s32*)(p + 0x48);
        if ((u32)(s + 1) <= (u32)cnt) {
            n = 0;
        } else {
            d = *(s32*)(p + 0x38) - *(s32*)(p + 0x30);
            if (d < 0) {
                d += *(s32*)(p + 0x24);
            }
            d = d - cnt + 1;
            if (n > d) {
                n = d;
            }
        }
    }
    *(s32*)(p + 0x30) += n;
    if (*(s32*)(p + 0x30) < 0) {
        *(s32*)(p + 0x30) += *(s32*)(p + 0x24);
    }
    if ((u32)*(s32*)(p + 0x30) >= (u32)*(s32*)(p + 0x24)) {
        *(s32*)(p + 0x30) -= *(s32*)(p + 0x24);
    }
}

extern "C" s32 fn_80123A4C(u8* p) {
    s32 n = *(s32*)(p + 0x38) - *(s32*)(p + 0x34);
    if (n >= 0) {
        return n;
    }
    return n + *(s32*)(p + 0x24);
}

extern "C" s32 fn_80123A70(u8* p) {
    s32 n = *(s32*)(p + 0x30) - *(s32*)(p + 0x34);
    if (n >= 0) {
        return n;
    }
    return n + *(s32*)(p + 0x24);
}

extern "C" void fn_80123A94(void* heap) {
    u32* p;
    u32* q;
    if (heap == 0) {
        heap = JKRHeap_sCurrentHeap;
    }
    p = (u32*)fn_8015A9A8(0x14, heap, 0);
    if (p != 0) {
        q = (u32*)((u8*)p + 4);
        p[1] = 0;
        p[2] = 0;
        p[0] = 0;
        p[1] = (u32)q;
        p[2] = (u32)q;
        p[3] = 0;
        p[4] = 0;
    }
    lbl_802FF360 = p;
}

extern "C" void fn_80123AFC(void* p, void* q) {
    void* arr[6];
    void* t = (u8*)p + 4;
    arr[1] = t;
    arr[0] = t;
    arr[5] = t;
    arr[4] = t;
    arr[3] = t;
    fn_80167A18(&arr[2], p, &arr[3], (u8*)q + 0x18);
    if (*(void**)((u8*)p + 0xc) == NULL) {
        *(void**)((u8*)p + 0xc) = q;
    }
}

void fn_80123B6C(void* arg0, void* arg1) {
    u32* self = (u32*)arg0;
    if (self[3] == (u32)arg1) {
        if (self[0] <= 1) {
            self[3] = 0;
        } else {
            void* volatile sp14 = (u8*)arg0 + 4;
            void* volatile sp10 = (u8*)arg0 + 4;
            u32 next;
            if ((u32)arg1 != self[2] - 0x18) {
                next = ((u32*)arg1)[6] - 0x18;
            } else {
                void* volatile sp0C = (void*)self[1];
                void* volatile sp08 = (void*)self[1];
                next = self[1] - 0x18;
            }
            self[3] = next;
        }
    }
    if ((u32)fn_80123EB8() == (u32)arg1) {
        fn_80123EB0(0);
    }
    if ((u32)fn_80123EA8() == (u32)arg1) {
        fn_80123EA0(0);
    }
    fn_80167A68(arg0, (u8*)arg1 + 0x18);
}

// JGadget::TLinkListNode, TNodeLinkList::iterator and TLinkList<JUTConsole, -24>::iterator. JGadget's own header
// brings in SI prototypes that clash with this file's.
struct NaviListNode {
    NaviListNode* getNext() const { return pNext_; }
    NaviListNode* getPrev() const { return pPrev_; }
    NaviListNode* pNext_;
    NaviListNode* pPrev_;
};
struct NaviNodeIterator {
    NaviNodeIterator(NaviListNode* node) { p_ = node; }
    NaviNodeIterator& operator--() {
        p_ = p_->getPrev();
        return *this;
    }
    NaviListNode* operator->() const { return p_; }
    NaviListNode* p_;
};

// JUTConsole, as far as its manager needs it.
struct NaviConsole {
    /* 0x00 */ u8 unk_0x0[0x18];
    /* 0x18 */ NaviListNode mListNode;
};

struct NaviConsoleIterator {
    NaviConsoleIterator(NaviNodeIterator it) : mIt(it) {}
    NaviConsoleIterator& operator--() {
        --mIt;
        return *this;
    }
    static NaviConsole* Element_toValue(NaviListNode* p) { return (NaviConsole*)((u8*)p - 0x18); }
    NaviConsole* operator->() const { return Element_toValue(mIt.operator->()); }
    NaviConsole& operator*() const {
        NaviConsole* p = this->operator->();
        return *p;
    }
    NaviNodeIterator mIt;
};

struct NaviConsoleList {
    /* 0x00 */ u32 size_;
    /* 0x04 */ NaviListNode oNode_;

    NaviNodeIterator nodeBegin() { return oNode_.pNext_; }
    NaviNodeIterator nodeEnd() { return &oNode_; }
    NaviConsoleIterator begin() { return nodeBegin(); }
    NaviConsoleIterator end() { return nodeEnd(); }
    NaviConsole& front() { return *begin(); }
    NaviConsole& back() { return *--end(); }
    void Insert(NaviConsoleIterator pos, NaviConsole* console) {
        NaviListNode* inserted;
        NaviNodeIterator it = pos.mIt;
        fn_80167A18(&inserted, this, &it, &console->mListNode);
    }
    void Push_back(NaviConsole* console) { Insert(end(), console); }
    void Remove(NaviConsole* console) { fn_80167A68(this, &console->mListNode); }
};

// JUTConsoleManager
struct NaviConsoleManager {
    /* 0x00 */ NaviConsoleList soLink_;
    /* 0x0c */ NaviConsole* mActiveConsole;
    /* 0x10 */ NaviConsole* mDirectConsole;

    void appendConsole(NaviConsole* const console) {
        soLink_.Push_back(console);
        if (mActiveConsole == NULL) {
            mActiveConsole = console;
        }
    }
    void removeConsole(NaviConsole* const console) {
        if (mActiveConsole == console) {
            if (soLink_.size_ <= 1) {
                mActiveConsole = NULL;
            } else {
                mActiveConsole = console != &soLink_.back()
                    ? (NaviConsole*)((u8*)console->mListNode.pNext_ - 0x18)
                    : &soLink_.front();
            }
        }
        if (fn_80123EB8() == console) {
            fn_80123EB0(NULL);
        }
        if (fn_80123EA8() == console) {
            fn_80123EA0(NULL);
        }
        soLink_.Remove(console);
    }
};

extern "C" void fn_80123C34(u8* p) {
    u32 owner = *(u32*)(p + 0xC);
    u8* node = *(u8**)(p + 4);
    u8* end = p + 4;
    while (node != end) {
        if ((u32)(node - 0x18) != owner) {
            fn_8012302C(node - 0x18, 1);
        }
        *(u8**)&node = *(u8**)node;
    }
    if (*(u32*)(p + 0xC) != 0) {
        fn_8012302C((void*)*(u32*)(p + 0xC), 0);
    }
}

extern "C" void fn_80123D00(u8* p, u8 flag) {
    if (*(void**)(p + 0x10) != 0) {
        if (flag != 0) {
            BOOL state = OSEnableInterrupts();
            u32 a = fn_801CC930();
            u32 b = fn_801CC930();
            if (a != b) {
                OSRestoreInterrupts(state);
            }
        }
        fn_8012302C(*(void**)(p + 0x10), 2);
    }
}

extern "C" void fn_80123D7C(NaviConsoleManager* self, NaviConsole* console) {
    if (self->mDirectConsole != NULL) {
        self->appendConsole(self->mDirectConsole);
    }
    if (console != NULL) {
        self->removeConsole(console);
    }
    self->mDirectConsole = console;
}

extern "C" void fn_80123EA0(void* p)
{
	lbl_802FF364 = p;
}

extern "C" void* fn_80123EA8(void)
{
	return lbl_802FF364;
}

extern "C" void fn_80123EB0(void* p)
{
	lbl_802FF368 = p;
}

extern "C" void* fn_80123EB8(void)
{
	return lbl_802FF368;
}

extern "C" void fn_80123EC0(void* a, ...) {
    char buf[0x100];
    va_list args;
    va_start(args, a);
    if (lbl_802FF364 == NULL) {
        fn_801E4334(buf, 0x100, a, args);
    } else if (*(u32*)((u8*)lbl_802FF364 + 0x58) & 3) {
        fn_801E4334(buf, 0x100, a, args);
        fn_80123628(lbl_802FF364, buf);
    }
}

extern "C" void fn_80123F9C(void* p) {
    fn_80123EC0((void*)&lbl_802FDDB0, p);
}

extern "C" void fn_80123FC8(const void* fmt, va_list args) {
    char buf[256];
    if (lbl_802FF368 == 0) {
        fn_801E4334(buf, 0x100, fmt, args);
    } else if (*(u32*)((u8*)lbl_802FF368 + 0x58) & 3) {
        fn_801E4334(buf, 0x100, fmt, args);
        fn_80123628(lbl_802FF368, buf);
    }
}

extern "C" void fn_80124034(void* a, ...);
extern "C" void fn_80124034(void* a, ...) {
    char buf[0x100];
    va_list args;
    va_start(args, a);
    if (lbl_802FF364 == NULL) {
        fn_801E4334(buf, 0x100, a, args);
    } else if (*(u32*)((u8*)lbl_802FF364 + 0x58) & 3) {
        fn_801E4334(buf, 0x100, a, args);
        fn_80123628(lbl_802FF364, buf);
    }
}

extern "C" void fn_80124110(void* p) {
    fn_80123EC0((void*)&lbl_802FDDB0, p);
}

extern "C" void fn_8012413C(void* p) {
    u8* c = (u8*)p;
    *(s32*)(c + 0x828) = 0;
    *(s32*)(c + 0x82c) = 0;
    *(s32*)(c + 0x824) = 0;
    *(u32*)(c + 0x820) = ((u32)c + 0x1f) & ~0x1f;
    *(u8*)(c + 0x830) = 0;
}

extern "C" void* fn_80124160(void* p, s16 n) {
    u8* c = (u8*)p;
    if (c != NULL) {
        c[0x830] = 0;
        if (n > 0) {
            fn_8015AB1C(p);
        }
    }
    return p;
}

extern "C" BOOL fn_801241A4(void* p, void* arg) {
    u8* c = (u8*)p;
    BOOL state;
    BOOL ok;
    if (arg == NULL) {
        return 0;
    }
    state = OSEnableInterrupts();
    ok = fn_801C7C6C(arg, c + 0x834);
    OSRestoreInterrupts(state);
    if (ok == 0) {
        c[0x830] = 0;
        return 0;
    }
    state = OSEnableInterrupts();
    *(s32*)(c + 0x828) = *(s32*)(c + 0x868);
    OSRestoreInterrupts(state);
    *(s32*)(c + 0x82c) = 0;
    c[0x830] = 1;
    return 1;
}

extern "C" void fn_8012424C(void* p) {
    u8* c = (u8*)p;
    if (c[0x830] != 0) {
        BOOL state = OSEnableInterrupts();
        fn_801C7D34(c + 0x834);
        OSRestoreInterrupts(state);
        c[0x830] = 0;
    }
}

extern "C" BOOL DVDReadAsyncPrio(void*, void*, s32, s32, void*, s32);
extern "C" s32 DVDGetCommandBlockStatus(void*);
#pragma use_lmw_stmw off
extern "C" s32 fn_801242AC(u8* p, u8* dst, s32 size) {
    if (!p[0x830]) return -1;
    if (!size) return 0;
    if (size == 1) return 1;
    if (!dst) return -1;
    if ((*(u32*)(p + 0x82c)) >= (*(u32*)(p + 0x828))) return -1;
    u8* out = dst;
    s32 total = 0;
    while ((*(u32*)(p + 0x82c)) < (*(u32*)(p + 0x828))) {
        if (!(*(u32*)(p + 0x824))) {
            (*(u32*)(p + 0x824)) = (*(u32*)(p + 0x828)) - ((*(u32*)(p + 0x82c)) & ~31);
            if ((*(u32*)(p + 0x824)) > 0x800) (*(u32*)(p + 0x824)) = 0x800;
            BOOL state = OSEnableInterrupts();
            BOOL ok = DVDReadAsyncPrio(p + 0x834, (*(u8**)(p + 0x820)), ((*(u32*)(p + 0x824)) + 31) & ~31, (*(u32*)(p + 0x82c)) & ~31, NULL, 2);
            OSRestoreInterrupts(state);
            s32 result;
            if (!ok) {
                result = -1;
            } else {
                BOOL waitState = OSEnableInterrupts();
                while (DVDGetCommandBlockStatus(p + 0x834)) {}
                OSRestoreInterrupts(waitState);
                result = (*(u32*)(p + 0x824));
            }
            if (result < 0) return -1;
        }
        u32 offset = (*(u32*)(p + 0x82c)) & 0x7ff;
        u32 count = (*(u32*)(p + 0x824)) - offset;
        if (total + count > size - 1) count = size - total - 1;
        BOOL newline = FALSE;
        for (u32 i = 0; i < count; i++) {
            u8 ch = (*(u8**)(p + 0x820))[offset++];
            *out++ = ch;
            if (ch == '\n') {
                count = i + 1;
                newline = TRUE;
                break;
            }
        }
        if (offset >= 0x800) (*(u32*)(p + 0x824)) = 0;
        if (newline == TRUE) {
            *out = 0;
            total += count;
            (*(u32*)(p + 0x82c)) += count;
            break;
        }
        (*(u32*)(p + 0x82c)) += count;
        total += count;
        if (total >= size - 1) {
            *out = 0;
            break;
        }
    }
    if ((*(u32*)(p + 0x82c)) >= (*(u32*)(p + 0x828))) *out = 0;
    return total;
}
#pragma use_lmw_stmw reset

extern "C" void fn_8013EE0C();
extern "C" void OSReport(const char*, ...);
extern "C" char lbl_80290B00[];
extern "C" char lbl_80290B10[];
extern "C" void* fn_80124B50(void*);
#include "Navi/JSystem/JUTGba.h"
extern "C" char lbl_80290B2C[]; // "JUTGba.cpp"
extern "C" char lbl_80290B38[]; // "UNKNOWN GBA COMMAND."
extern "C" char lbl_802FDDC0[3]; // "%s"
extern "C" int fn_801BDEE4(void* queue, void* msg, int flags); // OSReceiveMessage
extern "C" void fn_8011C9EC(const char* file, int line, const char* fmt, ...);
extern "C" void fn_80124E44(void* p, void** v);
extern "C" s32 fn_80124E54(s32 param_1, s32* param_2);
extern "C" s32 fn_80124F00(s32 arg, s32* state);
extern "C" s32 fn_80125010(s32 param_1, s32* param_2);
extern "C" s32 fn_80125098(s32 param_1, s32* param_2);
extern "C" s32 fn_801250DC(s32 param_1, s32* param_2);
extern "C" s32 fn_80125124(s32 param_1, s32* param_2);
extern "C" s32 fn_8012516C(s32 param_1, s32* param_2);
extern "C" int fn_801C0884(void*, void* (*)(void*), void*, void*, u32, int, u16);
extern "C" void fn_801C0EEC(void* thread);
#pragma use_lmw_stmw off
extern "C" void* fn_801244E4(void* buf) {
    if (buf) {
        *(void* volatile*)&lbl_802FF370 = buf;
    } else {
        lbl_802FF370 = ::operator new(0x4de0);
    }
    fn_8013EE0C();
    OSReport(lbl_80290B00);
    for (int i = 0; i < 4; i++) {
        u8* e = (u8*)lbl_802FF370 + 0x4c60 + i * 0x5c;
        u8* dst = e;
        for (u32 j = 0; j < 0x5c; j++)
            *dst++ = 0;
        *(int*)(e + 0x28) = i;
        *(int*)(e + 0x2c) = 0;
        *(int*)(e + 0x30) = 0;
        *(int*)(e + 0x24) = 0;
        fn_801BDDBC(e, e + 0x20, 1);
    }
    for (int i = 0; i < 4; i++) {
        u8* e = (u8*)lbl_802FF370 + 0x4c60 + i * 0x5c;
        OSReport(lbl_80290B10, i);
        fn_801C0884((u8*)lbl_802FF370 + i * 0x318, fn_80124B50, e,
                    (u8*)lbl_802FF370 + 0x1c60 + i * 0x1000, 0x1000, 8, 0);
        fn_801C0EEC((u8*)lbl_802FF370 + i * 0x318);
    }
    return lbl_802FF370;
}
#pragma use_lmw_stmw reset
extern "C" void fn_80124674(void* self, s32 idx, u32 a, u32 b, u32 c, u32 d, u32 e, u32 f) {
    u8* p = (u8*)lbl_802FF370 + idx * 0x5c + 0x4c60;
    *(u32*)(p + 0x2c) = c;
    *(u32*)(p + 0x30) = d;
    *(u32*)(p + 0x34) = a;
    *(u32*)(p + 0x38) = b;
    *(u32*)(p + 0x4c) = e;
    *(u32*)(p + 0x50) = f;
    *(u8*)(p + 0x3c) = 0;
    fn_801BDE1C(p, 1, 1);
}

extern "C" s32 fn_801246CC(void* self, s32 idx, u8* out) {
    u8* p = (u8*)lbl_802FF370 + idx * 0x5c + 0x4c60;
    if (*(u32*)(p + 0x24) != 1) {
        return -1;
    }
    if (*(u8*)(p + 0x3c) == 0) {
        if (*(s32*)(p + 0x40) == 1) {
            if (out != 0) {
                *out = 0xff;
            }
        } else if (out != 0) {
            fn_8013F0A8(idx, out);
        }
        return -2;
    } else {
        if (*(s32*)(p + 0x40) == 0) {
            if (out != 0) {
                *out = 100;
            }
        } else if (out != 0) {
            *out = 0;
        }
        return *(s32*)(p + 0x40);
    }
}

extern "C" void fn_80124788(void* self, s32 idx, u32 a, u32 b) {
    u8* e = (u8*)lbl_802FF370 + idx * 0x5c + 0x4c60;
    *(u32*)(e + 0x4c) = a;
    *(u32*)(e + 0x50) = b;
    *(u8*)(e + 0x3c) = 0;
    fn_801BDE1C(e, 2, 1);
}

extern "C" s32 fn_801247D0(void* self, s32 idx, s32* out) {
    u8* e = (u8*)lbl_802FF370 + idx * 0x5c + 0x4c60;
    if (*(u32*)(e + 0x24) != 2) {
        return -1;
    }
    if (e[0x3c] != 1) {
        *out = 0;
        return -2;
    }
    *out = *(s32*)(e + 0x40);
    return 0;
}

extern "C" void fn_80124820(void* self, s32 idx, u32 a, u32 b) {
    u8* e = (u8*)lbl_802FF370 + idx * 0x5c + 0x4c60;
    *(u32*)(e + 0x4c) = a;
    *(u32*)(e + 0x50) = b;
    *(u8*)(e + 0x3c) = 0;
    fn_801BDE1C(e, 3, 1);
}

extern "C" s32 fn_80124868(void* self, s32 idx, s32* out) {
    u8* e = (u8*)lbl_802FF370 + idx * 0x5c + 0x4c60;
    if (*(u32*)(e + 0x24) != 3) {
        return -1;
    }
    if (e[0x3c] != 1) {
        *out = 0;
        return -2;
    }
    *out = *(s32*)(e + 0x40);
    return 0;
}

extern "C" void fn_801248B8(void* self, s32 idx, u32 a, u32 b) {
    u8* e = (u8*)lbl_802FF370 + idx * 0x5c + 0x4c60;
    *(u32*)(e + 0x4c) = a;
    *(u32*)(e + 0x50) = b;
    *(u8*)(e + 0x3c) = 0;
    fn_801BDE1C(e, 4, 1);
}

extern "C" s32 fn_80124900(void* a, s32 idx, u8* out) {
    u8* e = (u8*)lbl_802FF370 + idx * 0x5c + 0x4c60;
    if (*(u32*)(e + 0x24) != 4) {
        return -1;
    }
    if (e[0x3c] != 1) {
        return -2;
    }
    if (*(s32*)(e + 0x40) == 0 && out != NULL) {
        *out = e[0x44];
    }
    return *(s32*)(e + 0x40);
}

extern "C" void fn_8012495C(void* self, s32 idx, u32 c, u32 a, u32 b) {
    u8* e = (u8*)lbl_802FF370 + idx * 0x5c + 0x4c60;
    *(u32*)(e + 0x4c) = a;
    *(u32*)(e + 0x50) = b;
    *(u8*)(e + 0x3c) = 0;
    *(u32*)(e + 0x48) = c;
    fn_801BDE1C(e, 5, 1);
}

extern "C" s32 fn_801249A8(void* a, s32 idx, u8* out) {
    u8* e = (u8*)lbl_802FF370 + idx * 0x5c + 0x4c60;
    if (*(u32*)(e + 0x24) != 5) {
        return -1;
    }
    if (e[0x3c] != 1) {
        return -2;
    }
    if (*(s32*)(e + 0x40) == 0 && out != NULL) {
        *out = e[0x44];
    }
    return *(s32*)(e + 0x40);
}

extern "C" void fn_80124A04(void* self, s32 idx, u32 c, u32 a, u32 b) {
    u8* e = (u8*)lbl_802FF370 + idx * 0x5c + 0x4c60;
    *(u32*)(e + 0x4c) = a;
    *(u32*)(e + 0x50) = b;
    *(u8*)(e + 0x3c) = 0;
    *(u32*)(e + 0x48) = c;
    fn_801BDE1C(e, 6, 1);
}

extern "C" s32 fn_80124A50(void* a, s32 idx, u8* out) {
    u8* e = (u8*)lbl_802FF370 + idx * 0x5c + 0x4c60;
    if (*(u32*)(e + 0x24) != 6) {
        return -1;
    }
    if (e[0x3c] != 1) {
        return -2;
    }
    if (*(s32*)(e + 0x40) == 0 && out != NULL) {
        *out = e[0x44];
    }
    return *(s32*)(e + 0x40);
}

extern "C" void fn_80124AAC(void* self, s32 idx, u32 a, u32 b) {
    u8* e = (u8*)lbl_802FF370 + idx * 0x5c + 0x4c60;
    *(u32*)(e + 0x4c) = a;
    *(u32*)(e + 0x50) = b;
    *(u8*)(e + 0x3c) = 0;
    fn_801BDE1C(e, 7, 1);
}

extern "C" s32 fn_80124AF4(void* a, s32 idx, u8* out) {
    u8* e = (u8*)lbl_802FF370 + idx * 0x5c + 0x4c60;
    if (*(u32*)(e + 0x24) != 7) {
        return -1;
    }
    if (e[0x3c] != 1) {
        return -2;
    }
    if (*(s32*)(e + 0x40) == 0 && out != NULL) {
        *out = e[0x44];
    }
    return *(s32*)(e + 0x40);
}

extern "C" void fn_80124DD0(void* self, OSTime tick);
// A port thread's main loop: waits for a command, then runs it until it's finished or 4 seconds pass.
extern "C" void* fn_80124B50(void* arg) {
    NaviJUTGbaRequest request;
    NaviJUTGbaPort* port = (NaviJUTGbaPort*)arg;
    request.port = port;
    while (true) {
        request.received = fn_801BDEE4(port, &request.command, 0);
        if (request.received == 0) {
            port->threadBusy = 0;
            fn_801BDEE4(port, &request.command, 1);
        }
        port->threadBusy = 1;
        port->result = 0;
        port->command = request.command;
        request.startTime = OSGetTime();
        request.retryCommand = 0;
        request.retryDelay = 0;
        if (request.command == NAVI_JUTGBA_CMD_QUIT) {
            fn_80124E44(lbl_802FF370, (void**)&request);
            port->done = 1;
            return NULL;
        }
        while (true) {
            if (port->unk_0x58 != 0) {
                break;
            }
            if (OSGetTime() - request.startTime > ((*(u32*)0x800000F8 >> 2) / 1000) * 4000) {
                if (port->result != NAVI_GBA_JOYBOOT_UNKNOWN_STATE) {
                    port->result = NAVI_GBA_NOT_READY;
                    port->done = 1;
                }
                break;
            }
            switch (request.command) {
            case NAVI_JUTGBA_CMD_JOYBOOT:
                fn_80124E54((s32)lbl_802FF370, (s32*)&request);
                break;
            case NAVI_JUTGBA_CMD_PROBE_WAIT:
                fn_80124F00((s32)lbl_802FF370, (s32*)&request);
                break;
            case NAVI_JUTGBA_CMD_PROBE:
                fn_80125010((s32)lbl_802FF370, (s32*)&request);
                break;
            case NAVI_JUTGBA_CMD_RESET:
                fn_80125098((s32)lbl_802FF370, (s32*)&request);
                break;
            case NAVI_JUTGBA_CMD_READ:
                fn_801250DC((s32)lbl_802FF370, (s32*)&request);
                break;
            case NAVI_JUTGBA_CMD_WRITE:
                fn_80125124((s32)lbl_802FF370, (s32*)&request);
                break;
            case NAVI_JUTGBA_CMD_GET_STATUS:
                fn_8012516C((s32)lbl_802FF370, (s32*)&request);
                break;
            default:
                fn_8011C9EC(lbl_80290B2C, 625, lbl_802FDDC0, lbl_80290B38);
                break;
            }
            if (request.retryCommand != 0) {
                if (request.retryDelay != 0) {
                    fn_80124DD0(lbl_802FF370, request.retryDelay);
                }
                request.command = request.retryCommand;
                request.retryCommand = 0;
                continue;
            }
            if (port->callback != 0) {
                ((void (*)(NaviJUTGbaPort*, void*))port->callback)(port, (void*)port->callbackArg);
            }
            break;
        }
    }
}

extern "C" void fn_801C0EEC(void*);
extern "C" u32 fn_801C027C(void);
extern "C" void fn_801C1174(void* p);
extern "C" BOOL OSDisableInterrupts(void);
extern "C" void fn_80124DAC(OSAlarm* alarm, OSContext* ctx) {
    fn_801C0EEC(*(void**)((u8*)alarm + 0x28));
}

#include "dolphin/os/OSThread.h"
#include "dolphin/gx/GXVert.h"
#include "dolphin/mtx.h"
extern "C" void fn_80124DD0(void* self, OSTime tick) {
    NaviThreadAlarm timer;
    register BOOL level;

    OSCreateAlarm(&timer.alarm);
    timer.thread = (u32)OSGetCurrentThread();
    level = OSDisableInterrupts();
    OSSetAlarm(&timer.alarm, tick, fn_80124DAC);
    fn_801C1174((void*)timer.thread);
    OSRestoreInterrupts(level);
}

extern "C" void fn_80124E44(void* p, void** v)
{
	*(u32*)((u8*)*v + 0x40) = 0;
}

extern "C" s32 fn_801400E0(s32 a, s32 b, s32 c, s32 d, s32 e, void* f);
extern "C" s32 fn_80124E54(s32 param_1, s32* param_2) {
    u8* r31 = *(u8**)param_2;
    s32 r3 = fn_801400E0(*(s32*)(r31 + 0x28), *(s32*)(r31 + 0x34), *(s32*)(r31 + 0x38), *(s32*)(r31 + 0x2c), *(s32*)(r31 + 0x30), r31 + 0x44);
    *(s32*)(r31 + 0x40) = r3;
    if (*(s32*)(r31 + 0x40) == 0) {
        *(u8*)(r31 + 0x3C) = 1;
    } else if (*(s32*)(r31 + 0x40) == 1 || *(s32*)(r31 + 0x40) == 3) {
        param_2[5] = param_2[4];
        param_2[6] = ((*(u32*)0x800000F8 >> 2) / 1000) * 15;
    }
    return *(s32*)(r31 + 0x40);
}

extern "C" s32 SIProbe(s32);
extern "C" s64 OSGetTime(void);
extern "C" s32 fn_80124F00(s32 arg, s32* state) {
    u8* p = *(u8**)state;
    *(s32*)(p + 0x40) = SIProbe(*(s32*)(p + 0x28));
    if (OSGetTime() - *(s64*)(state + 2) > ((*(u32*)0x800000F8 >> 2) / 1000) * 1000) {
        *(s32*)(p + 0x40) = 8;
        p[0x3c] = 1;
    } else if (*(s32*)(p + 0x40) == 0x80) {
        state[5] = state[4];
        state[6] = ((*(u32*)0x800000F8 >> 2) / 1000) * 15;
    } else if (*(s32*)(p + 0x40) == 8) {
        state[5] = state[4];
        state[6] = ((*(u32*)0x800000F8 >> 2) / 1000) * 50;
    } else {
        p[0x3c] = 1;
    }
    return *(s32*)(p + 0x40);
}

extern "C" s32 fn_801C5B30(void* param_1);
extern "C" s32 fn_80125010(s32 param_1, s32* param_2) {
    u8* r31 = *(u8**)param_2;
    s32 r3 = fn_801C5B30(*(void**)(r31 + 0x28));
    *(s32*)(r31 + 0x40) = r3;
    if (*(s32*)(r31 + 0x40) == 0x80) {
        param_2[5] = param_2[4];
        param_2[6] = ((*(u32*)0x800000F8 >> 2) / 1000) * 15;
    } else {
        *(u8*)(r31 + 0x3C) = 1;
    }
    return *(s32*)(r31 + 0x40);
}

extern "C" s32 fn_8013F008(s32 a, void* b);
extern "C" s32 fn_801401F4(s32 a, s32 b, void* c);
extern "C" void* fn_8012F6F8(void* a, s32 b, void* c);
extern "C" s32 fn_80125098(s32 param_1, s32* param_2) {
    u8* r31 = *(u8**)param_2;
    s32 r3 = fn_8013F008(*(s32*)(r31 + 0x28), r31 + 0x44);
    *(s32*)(r31 + 0x40) = r3;
    r31[0x3C] = 1;
    return *(s32*)(r31 + 0x40);
}

extern "C" s32 fn_801250DC(s32 param_1, s32* param_2) {
    u8* r31 = *(u8**)param_2;
    s32 r3 = fn_801401F4(*(s32*)(r31 + 0x28), *(s32*)(r31 + 0x48), r31 + 0x44);
    *(s32*)(r31 + 0x40) = r3;
    r31[0x3C] = 1;
    return *(s32*)(r31 + 0x40);
}

extern "C" s32 fn_8014034C(s32 a, s32 b, void* c);
extern "C" s32 fn_80125124(s32 param_1, s32* param_2) {
    u8* r31 = *(u8**)param_2;
    s32 r3 = fn_8014034C(*(s32*)(r31 + 0x28), *(s32*)(r31 + 0x48), r31 + 0x44);
    *(s32*)(r31 + 0x40) = r3;
    r31[0x3C] = 1;
    return *(s32*)(r31 + 0x40);
}

extern "C" s32 fn_8013EF14(s32 a, void* b);
extern "C" s32 fn_8012516C(s32 param_1, s32* param_2) {
    u8* r31 = *(u8**)param_2;
    s32 r3 = fn_8013EF14(*(s32*)(r31 + 0x28), r31 + 0x44);
    *(s32*)(r31 + 0x40) = r3;
    r31[0x3C] = 1;
    return *(s32*)(r31 + 0x40);
}

extern "C" u8* fn_801251B0(u8* self, s32 param_2, s32 param_3) {
    u8 buf[16];
    *(s32*)(self + 0x4) = 0;
    *(s32*)(self + 0x8) = 0;
    *(s16*)(self + 0xc) = 0;
    *(s16*)(self + 0xe) = 0;
    *(s16*)(self + 0x10) = 0;
    *(s16*)(self + 0x12) = 0;
    *(s32*)self = param_3;
    fn_8012F6F8(buf, param_2, self);
    return self;
}

extern "C" s32 fn_80125208(u8* self, s32 param_2) {
    u16 n = *(u16*)(self + 0xe);
    s32* list = *(s32**)(self + 0x4);
    u16 i = 0;
    s32 r;
    while (i < n) {
        r = list[i];
        if (param_2 == *(u16*)(r + 0x3c)) {
            return r;
        }
        i++;
    }
    return 0;
}

extern "C" void* fn_80125248(void* a, void* b, void* c) {
    s32 i;
    void* r = NULL;
    u8* arr;
    for (i = 0; i < *(u16*)((u8*)a + 0x12); i++) {
    }
    return r;
}

extern "C" void fn_801252EC(void* param_1, void* param_2) {
    ((void**)*(void***)((u8*)param_1 + 0x4))[*(u16*)((u8*)param_1 + 0xe)] = param_2;
    *(u16*)((u8*)param_1 + 0xe) = *(u16*)((u8*)param_1 + 0xe) + 1;
}

extern "C" void fn_8012530C(void* param_1, void* param_2) {
    ((void**)*(void***)((u8*)param_1 + 0x8))[*(u16*)((u8*)param_1 + 0x12)] = param_2;
    *(u16*)((u8*)param_1 + 0x12) = *(u16*)((u8*)param_1 + 0x12) + 1;
}

extern "C" void fn_8012532C(u32* p) {
    p[2] = 0;
    p[1] = 0;
    p[0] = 0;
    p[6] = 0;
    p[5] = 0;
    p[4] = 0;
    p[3] = 0;
    p[7] = 0;
    p[8] = 0;
    p[9] = 0;
    p[10] = 0;
    p[11] = 0;
    p[12] = 0;
    p[13] = 0;
    p[14] = 0;
    *((u8*)p + 0x47) = 0;
    *((u8*)p + 0x46) = 0;
    *((u8*)p + 0x45) = 0;
    *((u8*)p + 0x44) = 0;
    *((u8*)p + 0x43) = 0;
    *((u8*)p + 0x42) = 0;
    *((u8*)p + 0x41) = 0;
    *((u8*)p + 0x40) = 0;
    *((u8*)p + 0x3f) = 0;
    *((u8*)p + 0x3e) = 0;
    *(u16*)((u8*)p + 0x3c) = 0;
}

extern "C" void fn_80126F38(void* a, void* b);
extern "C" void fn_80127274(void* a, void* b);
extern "C" void fn_80127DD4(void* param_1, u8* self);
extern "C" void fn_8012BC90(void* a, void* b);
extern "C" void fn_80126E48(u8* self, u8* p, u8* other) {
    s32 i;
    *(u8**)(p + 0x0) = other;
    *(u8**)(p + 0x4) = self;
    p[0x216] = 0;
    fn_80127DD4(self, p);
    fn_8012BC90(*(void**)(self + 0x1c), p);
    for (i = 1; i <= other[0x110]; i++) {
        p[0x216]++;
        if ((*(u32*)(**(u8***)(self + 0x1c) + 8) & 0x400000) && *(u32*)(self + 0x24) != 0) {
            fn_80127274(self, p);
        }
        fn_80126F38(self, p);
        if (!(*(u32*)(**(u8***)(self + 0x1c) + 8) & 0x400000) && *(u32*)(self + 0x24) != 0) {
            fn_80127274(self, p);
        }
    }
}

extern "C" void fn_8012756C(u8***);
#pragma use_lmw_stmw off
extern "C" void fn_80126F38(void* a, void* b) {
    typedef void (*DrawFn)(void*);
    typedef void (*ParticleFn)(void*, void*);
    u8* p = (u8*)b;
    *(u32*)(*(u8**)p + 0xf4) &= ~0x80;
        *(f32*)(p + 0x144) = *(f32*)(*(u8**)p + 0xb0) * *(f32*)(**(u8***)((u8*)a + 0x1c) + 0x10);
        *(f32*)(p + 0x148) = *(f32*)(*(u8**)p + 0xb4) * *(f32*)(**(u8***)((u8*)a + 0x1c) + 0x14);
    u32 type = *(u32*)(**(u8***)((u8*)a + 0x1c) + 8) & 15;
    if (type == 0) {
        *(f32*)(p + 0x144) *= 1.02f;
    } else if (type == 1) {
        *(f32*)(p + 0x144) *= 1.02f;
        *(f32*)(p + 0x148) *= 0.4f;
    }
    if (*(void**)((u8*)a + 0x20) && (*(u32*)(**(u8***)((u8*)a + 0x20) + 8) & 1)) {
        *(f32*)(p + 0x14c) = ((*(u32*)(**(u8***)((u8*)a + 0x20) + 8) >> 12) & 3) - 1.0f;
        *(f32*)(p + 0x150) = ((*(u32*)(**(u8***)((u8*)a + 0x20) + 8) >> 14) & 3) - 1.0f;
    } else {
        *(f32*)(p + 0x14c) = *(f32*)(p + 0x150) = 0.0f;
    }
    *(u32*)(p + 0x200) = (*(u32*)(**(u8***)((u8*)a + 0x1c) + 8) >> 4) & 7;
    *(u32*)(p + 0x204) = (*(u32*)(**(u8***)((u8*)a + 0x1c) + 8) >> 7) & 7;
    type = *(u32*)(**(u8***)((u8*)a + 0x1c) + 8) & 15;
    bool special = true;
    if (type != 4 && type != 8)
        special = false;
    *(u32*)(p + 0x20c) = special;
    *(u32*)(p + 0x208) = *(u32*)(p + 0x20c) ? 2 : (*(u32*)(**(u8***)((u8*)a + 0x1c) + 8) >> 10) & 1;
    u32 flags = *(u32*)(**(u8***)((u8*)a + 0x1c) + 8);
    u32 mode;
    if (flags & 0x100000)
        mode = ((flags >> 24) & 1) ? 2 : 1;
    else
        mode = 0;
    *(u32*)(p + 0x210) = mode;
    *(u8**)(p + 0x1e4) = *(u8**)p + 0xc8;
    fn_8012756C((u8***)a);
    for (int i = ((u8*)a)[0x42] - 1; i >= 0; i--)
        (*(DrawFn**)((u8*)a + 4))[i](p);
    if (*(u32*)(**(u8***)((u8*)a + 0x1c) + 8) & 0x200000) {
        for (u8* node = *(u8**)(*(u8**)p + 0xcc); node; node = *(u8**)(node + 0)) {
            *(u8**)(p + 0x1e8) = node;
            if (*(ParticleFn**)((u8*)a + 0x10)) {
                for (int j = ((u8*)a)[0x45] - 1; j >= 0; j--)
                    (*(ParticleFn**)((u8*)a + 0x10))[j](p, node + 8);
            }
        }
    } else {
        for (u8* node = *(u8**)(*(u8**)p + 0xc8); node; node = *(u8**)(node + 4)) {
            *(u8**)(p + 0x1e8) = node;
            if (*(ParticleFn**)((u8*)a + 0x10)) {
                for (int j = ((u8*)a)[0x45] - 1; j >= 0; j--)
                    (*(ParticleFn**)((u8*)a + 0x10))[j](p, node + 8);
            }
        }
    }
    GXSetMisc(1, 0);
    struct EmitterCB {
        virtual void vf0();
        virtual void execute(void*);
        virtual void executeAfter(void*);
        virtual void draw(void*);
        virtual void drawAfter(void*);
    };
    u8* emitter = *(u8**)p;
    EmitterCB* cb = *(EmitterCB**)(emitter + 0xec);
    if (cb)
        cb->drawAfter(emitter);
}
#pragma use_lmw_stmw reset
extern f32 lbl_80301668;
extern f32 lbl_8030166C;
extern f32 lbl_80301674;
extern "C" void fn_801277F0(void*, void*);
#pragma push
#pragma use_lmw_stmw off
extern "C" void fn_80127274(void* a, void* b) {
    typedef void (*DrawFn)(void*);
    typedef void (*ParticleFn)(void*, void*);
    u8* p = (u8*)b;
    *(u32*)(*(u8**)p + 0xf4) |= 0x80;
    if (*(u32*)(**(u8***)((u8*)a + 0x24) + 8) & 0x10000) {
        *(f32*)(p + 0x144) = *(f32*)(*(u8**)p + 0xb0) * *(f32*)(**(u8***)((u8*)a + 0x1c) + 0x10);
        *(f32*)(p + 0x148) = *(f32*)(*(u8**)p + 0xb4) * *(f32*)(**(u8***)((u8*)a + 0x1c) + 0x14);
    } else {
        *(f32*)(p + 0x144) = *(f32*)(*(u8**)p + 0xb0) * *(f32*)(**(u8***)((u8*)a + 0x24) + 0x20);
        *(f32*)(p + 0x148) = *(f32*)(*(u8**)p + 0xb4) * *(f32*)(**(u8***)((u8*)a + 0x24) + 0x24);
    }
    u32 type = *(u32*)(**(u8***)((u8*)a + 0x24) + 8) & 15;
    if (type == 0) {
        *(f32*)(p + 0x144) *= 1.02f;
    } else if (type == 1) {
        *(f32*)(p + 0x144) *= 1.02f;
        *(f32*)(p + 0x148) *= 0.4f;
    }
    *(f32*)(p + 0x14c) = *(f32*)(p + 0x150) = 0.0f;
    *(u32*)(p + 0x200) = (*(u32*)(**(u8***)((u8*)a + 0x24) + 8) >> 4) & 7;
    *(u32*)(p + 0x204) = (*(u32*)(**(u8***)((u8*)a + 0x24) + 8) >> 7) & 7;
    type = *(u32*)(**(u8***)((u8*)a + 0x24) + 8) & 15;
    bool special = true;
    if (type != 4 && type != 8)
        special = false;
    *(u32*)(p + 0x20c) = special;
    *(u32*)(p + 0x208) = *(u32*)(p + 0x20c) ? 2 : (*(u32*)(**(u8***)((u8*)a + 0x24) + 8) >> 10) & 1;
    *(u32*)(p + 0x210) = 0;
    *(u8**)(p + 0x1e4) = *(u8**)p + 0xd4;
    fn_801277F0(a, p);
    for (int i = ((u8*)a)[0x43] - 1; i >= 0; i--)
        (*(DrawFn**)((u8*)a + 8))[i](p);
    if (*(u32*)(**(u8***)((u8*)a + 0x1c) + 8) & 0x200000) {
        for (u8* node = *(u8**)(*(u8**)p + 0xd8); node; node = *(u8**)(node + 0)) {
            *(u8**)(p + 0x1e8) = node;
            if (*(ParticleFn**)((u8*)a + 0x18)) {
                for (int j = ((u8*)a)[0x47] - 1; j >= 0; j--)
                    (*(ParticleFn**)((u8*)a + 0x18))[j](p, node + 8);
            }
        }
    } else {
        for (u8* node = *(u8**)(*(u8**)p + 0xd4); node; node = *(u8**)(node + 4)) {
            *(u8**)(p + 0x1e8) = node;
            if (*(ParticleFn**)((u8*)a + 0x18)) {
                for (int j = ((u8*)a)[0x47] - 1; j >= 0; j--)
                    (*(ParticleFn**)((u8*)a + 0x18))[j](p, node + 8);
            }
        }
    }
    GXSetMisc(1, 0);
    struct EmitterCB {
        virtual void vf0();
        virtual void execute(void*);
        virtual void executeAfter(void*);
        virtual void draw(void*);
        virtual void drawAfter(void*);
    };
    u8* emitter = *(u8**)p;
    EmitterCB* cb = *(EmitterCB**)(emitter + 0xec);
    if (cb)
        cb->drawAfter(emitter);
}
#pragma pop
#pragma use_lmw_stmw off
extern "C" void fn_8012756C(u8*** self) {
    u32 flags = *(u32*)(*self[7] + 8);
    int coord = 1;
    u8 stages = 1;
    u8 gens = 1;
    u8 indirect = 0;
    bool usePlane = true;
    u32 type = flags & 15;
    if (type != 3 && type != 7) {
        usePlane = false;
    }
    int plane = usePlane ? (flags >> 10) & 1 : 0;
    int offset;
    if (self[8]) {
        u32 pivot = *(u32*)(*self[8] + 8);
        offset = ((pivot >> 12 & 3) + (pivot >> 14 & 3) * 3) * 12;
    } else {
        offset = 0x30;
    }
    GXSetArray(9, lbl_80290B80 + (offset + plane * 0x6C), 3);
    GXSetArray(13, lbl_80290CE0 + ((flags >> 25 & 1) + (flags >> 25 & 2)) * 8, 2);
    GXSetTevOrder(0, 0, 0, 0xFF);
    if (self[10]) {
        if (*(u32*)(*self[10] + 8) & 1) {
            fn_801DE160(0, 1, 2);
            GXSetIndTexCoordScale(0, 0, 0);
            u8* data = *self[10];
            fn_801DDEA4(1, data + 12, (s8)data[0x24]);
            fn_801DDE38(0, 0, 0, 7, 1, 0, 0, 0, 0, 0);
            coord = 2;
            indirect = 1;
            gens = 2;
        }
        if (*(u32*)(*self[10] + 8) & 0x100) {
            GXSetTevOrder(1, coord, 3, 0xFF);
            GXSetTevColorIn(1, 0xF, 8, 0, 0xF);
            GXSetTevAlphaIn(1, 7, 4, 0, 7);
            GXSetTevColorOp(1, 0, 0, 0, 1, 0);
            GXSetTevAlphaOp(1, 0, 0, 0, 1, 0);
            stages = 2;
            gens += 1;
        }
    }
    GXSetNumTevStages(stages);
    GXSetNumIndStages(indirect);
    if (*(u32*)(*self[7] + 8) & 0x800000) {
        GXSetMisc(1, 8);
        GXSetClipMode(0);
    } else {
        GXSetClipMode(1);
    }
    GXSetNumTexGens(gens);
}
extern "C" void fn_801277F0(void* selfPtr, void* dataPtr) {
    struct CspData {
        u8 pad0[8];
        u32 mFlags;
        u8 pad1[0x45 - 0xC];
        u8 mTexIdx;
    };
    struct Csp {
        const CspData* mData;
        u32 getType() const { return (mData->mFlags >> 0) & 0x0F; }
        u32 getBasePlaneType() const { return (mData->mFlags >> 10) & 0x01; }
        BOOL isClipOn() const { return mData->mFlags & 0x100000; }
        u8 getTexIdx() const { return mData->mTexIdx; }
    };
    struct Tex {
        void* vtbl;
        u8 tex[1];
        void load(s32 id) { fn_801191F0(tex, id); }
    };
    struct ResMgr {
        u8 pad0[8];
        Tex** pTexAry;
        void load(u16 idx, s32 id) { pTexAry[idx]->load(id); }
    };
    struct Res {
        u8 pad0[0x24];
        Csp* pCsp;
        u8 pad1[0x38 - 0x28];
        u16* texIdxTbl;
        u16 getTexIdx(u8 idx) { return texIdxTbl[idx]; }
    };
    struct WorkData {
        u8 pad0[4];
        Res* mResource;
        ResMgr* mResourceMgr;
    };

    Res* self = (Res*)selfPtr;
    WorkData* data = (WorkData*)dataPtr;

    int base_plane_type = (self->pCsp->getType() == 3 || self->pCsp->getType() == 7) ?
        self->pCsp->getBasePlaneType() : 0;
    int pos_offset = 0x30 + base_plane_type * 0x6C;
    GXSetArray(9, lbl_80290B80 + pos_offset, 3);
    GXSetArray(13, lbl_80290CE0, 2);
    GXSetTevOrder(0, 0, 1, 0xFF);
    GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
    GXSetTevDirect(0);
    GXSetNumTevStages(1);
    GXSetNumIndStages(0);

    if (self->pCsp->isClipOn()) {
        GXSetMisc(1, 8);
        GXSetClipMode(0);
    } else {
        GXSetClipMode(1);
    }
    GXSetNumTexGens(1);

    data->mResourceMgr->load(data->mResource->getTexIdx(self->pCsp->getTexIdx()), 1);
}

#pragma dont_inline on
extern "C" void fn_80127954(void* p, void* a, void* b) {
    s32 i;
    if (*(void**)((u8*)p + 0xc) != NULL) {
        for (i = *(u8*)((u8*)p + 0x44) - 1; i >= 0; i--) {
            ((void (**)(void*, void*))*(void**)((u8*)p + 0xc))[i](a, b);
        }
    }
}

#pragma use_lmw_stmw off
extern "C" void fn_801279D0(u8* p, void* a, void* b) {
    s32 i;
    if (*(void**)(p + 0x14) != 0) {
        for (i = p[0x46] - 1; i >= 0; i--) {
            ((void (**)(void*, void*))(*(u8**)(p + 0x14)))[i](a, b);
        }
    }
}

extern "C" void fn_80127A4C(u8* p, void* a, void* b) {
    s32 i;
    for (i = p[0x3e] - 1; i >= 0; i--) {
        void* e = ((void**)*(void**)(p + 0x30))[i];
        ((Unk80127A4CListener*)((void**)e)[1])->vf4(a, e, b);
    }
}
#pragma dont_inline reset

extern "C" f32 fn_8012F598(void**, f32);
#pragma use_lmw_stmw off
extern "C" void fn_80127AC8(u8* self, u8** data) {
    struct KeyBlock {
        u8* mDataStart;
    };
    struct Resource {
        u8 pad0[0x34];
        KeyBlock** ppKey;
        u8 pad1[0x3f - 0x38];
        u8 keyNum;
    };
    struct Emitter {
        u8 pad0[0x28];
        f32 mRate;
        u8 pad1[0x30 - 0x2c];
        f32 mVolumeMinRad;
        f32 mAwayFromCenterSpeed;
        f32 mAwayFromAxisSpeed;
        f32 mDirSpeed;
        f32 mSpread;
        u8 pad2[0x52 - 0x44];
        s16 mLifeTime;
        u16 mVolumeSize;
        u8 pad3[0xfc - 0x56];
        f32 mScaleOut;
        u32 mTick;
    };
    struct WorkData {
        Emitter* mEmitter;
    };

    Resource* res = (Resource*)self;
    WorkData* wd = (WorkData*)data;

    for (int i = res->keyNum - 1; i >= 0; i--) {
        f32 val = fn_8012F598((void**)res->ppKey[i], (f32)wd->mEmitter->mTick);

        switch (res->ppKey[i]->mDataStart[8]) {
        case 0:
            wd->mEmitter->mRate = val;
            break;
        case 1:
            wd->mEmitter->mVolumeSize = (u16)val;
            break;
        case 3:
            wd->mEmitter->mVolumeMinRad = val;
            break;
        case 4:
            wd->mEmitter->mLifeTime = (s16)val;
            break;
        case 6:
            wd->mEmitter->mAwayFromCenterSpeed = val;
            break;
        case 7:
            wd->mEmitter->mAwayFromAxisSpeed = val;
            break;
        case 8:
            wd->mEmitter->mDirSpeed = val;
            break;
        case 9:
            wd->mEmitter->mSpread = val;
            break;
        case 10:
            wd->mEmitter->mScaleOut = val;
            break;
        }
    }
}

extern "C" void fn_801C622C(Mtx dst, f32 x, f32 y, f32 z);
extern "C" void fn_801C5D74(Mtx src, Mtx dst);
extern "C" void fn_801322A4(const Vec* dir, Mtx mtx);
extern "C" void fn_80127C08(u8* self, u8* work) {
    typedef JGeometry::TVec3f V;
    Mtx scale, rot, global;
    u8*& e = *(u8**)work;
    *(f32*)(work + 0x34) = *(u16*)(e + 0x54);
    *(f32*)(work + 0x38) = *(f32*)(e + 0x30);
    *(f32*)(work + 0x3c) = *(f32*)(e + 0x2c);
    *(int*)(work + 0x1f4) = 0;
    *(int*)(work + 0x1ec) = 0;
    *(int*)(work + 0x1f0) = 1;
    *(int*)(work + 0x1f8) = 2 * (u16)(u32)*(u16*)(**(u8***)(self + 0x2c) + 0x76) + 1;
    fn_801C622C(scale, ((V*)e)->x, ((V*)e)->y, ((V*)e)->z);
    fn_80132450(*(s16*)(e + 0x4c) * 182, *(s16*)(e + 0x4e) * 182, *(s16*)(e + 0x50) * 182, rot);
    fn_801C622C(global, ((V*)(e + 0x98))->x, ((V*)(e + 0x98))->y, ((V*)(e + 0x98))->z);
    fn_801C5DA8(e + 0x68, global, global);
    global[0][3] = *(f32*)(e + 0xa4);
    global[1][3] = *(f32*)(e + 0xa8);
    global[2][3] = *(f32*)(e + 0xac);
    fn_801C5D74((MtxPtr)(e + 0x68), (MtxPtr)(work + 0x78));
    fn_801C5DA8(work + 0x78, rot, work + 0xa8);
    fn_801C5DA8(work + 0xa8, scale, work + 0xd8);
    ((V*)(work + 0x108))->set(*(V*)(e + 0xc));
    ((V*)(work + 0x114))->mul(*(V*)(e + 0x98), *(V*)e);
    fn_801322A4((Vec*)(e + 0x18), (MtxPtr)(work + 0x48));
    ((V*)(work + 0x12c))->set(*(V*)(e + 0x98));
    PSMTXMultVec(global, (Vec*)(e + 0xc), (Vec*)(work + 0x138));
}

#pragma use_lmw_stmw reset

#pragma use_lmw_stmw reset
extern "C" void fn_80127DD4(void* param_1, u8* self) {
    f32 mtx[3][4];
    fn_80132450(*(s16*)(*(u8**)self + 0x4c) * 0xb6, *(s16*)(*(u8**)self + 0x4e) * 0xb6, *(s16*)(*(u8**)self + 0x50) * 0xb6, mtx);
    fn_801C5DA8(*(u8**)self + 0x68, mtx, self + 0xa8);
    fn_801C6684(self + 0xa8, *(u8**)self + 0x18, self + 0x120);
}

extern "C" void fn_80127E54(void) {
}

extern "C" void fn_801DBA5C(s32 v, s32 n);
extern "C" void fn_80132450(s16 a, s16 b, s16 c, void* out);
extern "C" void fn_801C5DA8(void* a, void* b, void* c);
extern "C" void fn_801C6684(void* a, void* b, void* c);
extern "C" void fn_80127E58(u8* self) {
    fn_801DBA5C((s32)(25.0f * *(f32*)(self + 0x144)), 5);
}

extern "C" void fn_801DBA1C(s32 v, s32 n);
extern "C" void fn_80127E94(u8* self) {
    fn_801DBA1C((s32)(25.0f * *(f32*)(self + 0x144)), 5);
}

extern "C" void fn_80127ED0(u8* self, u8* other) {
    f32 scale = 25.0f * *(f32*)(self + 0x144);
    fn_801DBA5C((s32)(*(f32*)(other + 0x60) * scale), 5);
}

extern "C" void fn_801DBA1C(s32 v, s32 n);
extern "C" void fn_80127F14(u8* self, u8* other) {
    f32 scale = 25.0f * *(f32*)(self + 0x144);
    fn_801DBA1C((s32)(*(f32*)(other + 0x60) * scale), 5);
}

extern "C" void fn_80127F58(char* p) {
    u8* obj = *(u8**)p;
    u32 c = *(u32*)(obj + 0x108);
    u8* b = (u8*)&c;
    u32 out;
    b[0] = (((u32)b[0] * (obj[0xb8] + 1)) >> 8) & 0xff;
    b[1] = (((u32)b[1] * (obj[0xb9] + 1)) >> 8) & 0xff;
    b[2] = (((u32)b[2] * (obj[0xba] + 1)) >> 8) & 0xff;
    b[3] = (((u32)b[3] * (obj[0xbb] + 1)) >> 8) & 0xff;
    out = c;
    fn_801DE4F4(1, &out);
}

extern "C" void fn_80127FF4(char* p) {
    u8* obj = *(u8**)p;
    u32 c = *(u32*)(obj + 0x10c);
    u8* b = (u8*)&c;
    u32 out;
    b[0] = (((u32)b[0] * (obj[0xbc] + 1)) >> 8) & 0xff;
    b[1] = (((u32)b[1] * (obj[0xbd] + 1)) >> 8) & 0xff;
    b[2] = (((u32)b[2] * (obj[0xbe] + 1)) >> 8) & 0xff;
    out = c;
    fn_801DE4F4(2, &out);
}

extern "C" void GXSetTevColor(int, GXColor);
extern "C" void fn_80128078(u8** self) {
    u8* p = *self;
    GXColor prm = *(GXColor*)(p + 0x108);
    GXColor env = *(GXColor*)(p + 0x10c);
    prm.r = (prm.r * (p[0xb8] + 1U)) >> 8;
    prm.g = (prm.g * (p[0xb9] + 1U)) >> 8;
    prm.b = (prm.b * (p[0xba] + 1U)) >> 8;
    prm.a = (prm.a * (p[0xbb] + 1U)) >> 8;
    env.r = (env.r * (p[0xbc] + 1U)) >> 8;
    env.g = (env.g * (p[0xbd] + 1U)) >> 8;
    env.b = (env.b * (p[0xbe] + 1U)) >> 8;
    GXSetTevColor(1, prm);
    GXSetTevColor(2, env);
}

extern "C" void fn_80128190(char* p, u8* q) {
    u8* obj = *(u8**)p;
    u32 c = *(u32*)(obj + 0x108);
    u8* b = (u8*)&c;
    u32 out;
    b[3] = (((u32)b[3] * (obj[0xbb] + 1)) >> 8) & 0xff;
    b[3] = (((u32)b[3] * (q[0x96] + 1)) >> 8) & 0xff;
    b[2] = (((u32)b[2] * (obj[0xba] + 1)) >> 8) & 0xff;
    b[1] = (((u32)b[1] * (obj[0xb9] + 1)) >> 8) & 0xff;
    b[0] = (((u32)b[0] * (obj[0xb8] + 1)) >> 8) & 0xff;
    out = c;
    fn_801DE4F4(1, &out);
}

extern "C" void fn_80128240(char* p, char* q) {
    u8* obj = *(u8**)p;
    u32 c = *(u32*)(q + 0x8c);
    u8* b = (u8*)&c;
    u32 out;
    b[0] = (((u32)b[0] * (obj[0xb8] + 1)) >> 8) & 0xff;
    b[1] = (((u32)b[1] * (obj[0xb9] + 1)) >> 8) & 0xff;
    b[2] = (((u32)b[2] * (obj[0xba] + 1)) >> 8) & 0xff;
    b[3] = (((((u32)b[3] * (obj[0xbb] + 1)) >> 8) & 0xff) * ((u32)q[0x96] + 1) >> 8) & 0xff;
    out = c;
    fn_801DE4F4(1, &out);
}

extern "C" void fn_801282F0(u8** work, u8* ptcl) {
    struct ColorOp {
        static inline u32 multi(u32 a, u32 b) { return (a * (b + 1) << 16) >> 24; }
    };
    u8* emtr = *work;
    GXColor prm = *(GXColor*)(ptcl + 0x8c);
    GXColor env = *(GXColor*)(ptcl + 0x90);
    prm.r = ColorOp::multi(prm.r, emtr[0xb8]);
    prm.g = ColorOp::multi(prm.g, emtr[0xb9]);
    prm.b = ColorOp::multi(prm.b, emtr[0xba]);
    prm.a = ColorOp::multi(prm.a, emtr[0xbb]);
    prm.a = ColorOp::multi(prm.a, ptcl[0x96]);
    env.r = ColorOp::multi(env.r, emtr[0xbc]);
    env.g = ColorOp::multi(env.g, emtr[0xbd]);
    env.b = ColorOp::multi(env.b, emtr[0xbe]);
    GXSetTevColor(1, prm);
    GXSetTevColor(2, env);
}

extern "C" void fn_80128424(u8** self, u8* particle) {
    u8* p = *self;
    GXColor prm = *(GXColor*)(p + 0x108);
    GXColor env = *(GXColor*)(particle + 0x90);
    u32 alpha = particle[0x96] + 1U;
    prm.r = (prm.r * (p[0xb8] + 1U)) >> 8;
    prm.g = (prm.g * (p[0xb9] + 1U)) >> 8;
    prm.b = (prm.b * (p[0xba] + 1U)) >> 8;
    prm.a = (prm.a * (p[0xbb] + 1U)) >> 8;
    prm.a = (prm.a * alpha) >> 8;
    env.r = (env.r * (p[0xbc] + 1U)) >> 8;
    env.g = (env.g * (p[0xbd] + 1U)) >> 8;
    env.b = (env.b * (p[0xbe] + 1U)) >> 8;
    GXSetTevColor(1, prm);
    GXSetTevColor(2, env);
}

extern "C" void fn_80128548(char* p, char* q) {
    u8* obj = *(u8**)p;
    u32 c = *(u32*)(q + 0x90);
    u8* b = (u8*)&c;
    u32 out;
    b[0] = (((u32)b[0] * (obj[0xbc] + 1)) >> 8) & 0xff;
    b[1] = (((u32)b[1] * (obj[0xbd] + 1)) >> 8) & 0xff;
    b[2] = (((u32)b[2] * (obj[0xbe] + 1)) >> 8) & 0xff;
    out = c;
    fn_801DE4F4(2, &out);
}

extern "C" void fn_801285CC(char* p) {
    u32 a = *(u32*)(*(char**)p + 0x100);
    s16 m = *(s16*)(**(char***)(*(char**)(p + 4) + 0x1c) + 0x24);
    *(s16*)(p + 0x214) = (a < (u32)m) ? (s16)a : m;
}

extern "C" void fn_801285F8(char* p, char* q) {
    s16 a = *(s16*)(q + 0x80);
    s16 m = *(s16*)(**(char***)(*(char**)(p + 4) + 0x1c) + 0x24);
    *(s16*)(p + 0x214) = (a < m) ? a : m;
}

extern "C" void fn_801DE4F4(s32, void*);
extern "C" void fn_80128620(char* p) {
    u32 a = *(u32*)(*(char**)p + 0x100);
    s32 m = *(s16*)(**(char***)(*(char**)(p + 4) + 0x1c) + 0x24) + 1;
    u32 q = a / m;
    *(s16*)(p + 0x214) = a - q * m;
}

extern "C" void fn_80128650(char* p, char* q) {
    char* info = **(char***)(*(char**)(p + 4) + 0x1c);
    s32 a = *(s16*)(q + 0x80) + (*(u8*)(info + 0x2f) & *(u8*)(q + 0x95));
    s32 m = *(s16*)(info + 0x24) + 1;
    s32 r = a / m;
    *(s16*)(p + 0x214) = a - r * m;
}

extern "C" void fn_8012868C(char* p) {
    char* t = *(char**)(p + 4);
    char* obj = *(char**)p;
    char* info = **(char***)(t + 0x1c);
    u32 a = *(u32*)(obj + 0x100);
    s16 m = *(s16*)(info + 0x24);
    u32 q = a / m;
    s32 r = a - q * m;
    *(s16*)(p + 0x214) = r + (q & 1) * (m - 2 * r);
}

extern "C" void fn_801286CC(u8* param_1, u8* param_2) {
    u8* p = *(u8**)(param_1 + 4);
    u8* iVar2 = **(u8***)(p + 0x1c);
    s32 b = *(u8*)(param_2 + 0x95);
    s32 sum = *(s16*)(param_2 + 0x80) + (b & *(u8*)(iVar2 + 0x2f));
    s32 d = *(s16*)(iVar2 + 0x24);
    s32 q = sum / d;
    s32 rem = sum - q * d;
    *(s16*)(param_1 + 0x214) = rem + (q & 1) * (d - rem * 2);
}

extern "C" void fn_80128718(u8* self) {
    *(s16*)(self + 0x214) = 0;
}

extern "C" void fn_80128724(u8* param_1, u8* param_2) {
    u8* iVar1 = **(u8***)(*(u8**)(param_1 + 4) + 0x1c);
    s32 uVar2 = (s32)*(s16*)(iVar1 + 0x24) + 1;
    s32 iVar3 = (s32)(*(f32*)(param_2 + 0x84) * (f32)uVar2) + (*(u8*)(param_2 + 0x95) & *(u8*)(iVar1 + 0x2f));
    *(s16*)(param_1 + 0x214) = iVar3 % uVar2;
}

extern "C" void fn_80128794(u8* self) {
    *(s16*)(self + 0x214) = 0;
}

extern "C" void fn_801287A0(u8* param_1, u8* param_2) {
    u8* p = *(u8**)(param_1 + 4);
    u8* iVar2 = **(u8***)(p + 0x1c);
    u8 b = *(u8*)(param_2 + 0x95);
    s32 d = *(s16*)(iVar2 + 0x24) + 1;
    s32 m = b & *(u8*)(iVar2 + 0x2f);
    *(s16*)(param_1 + 0x214) = m % d;
}

extern "C" void fn_801287D4(u8* p) {
    u8* a = *(u8**)(p + 4);
    s32 i = *(s16*)(p + 0x214);
    u8* b = *(u8**)(*(u8**)(a + 0x1c) + 0xc);
    u8* e = b + i * 4;
    u8* q = *(u8**)p;
    q[0x108] = e[0];
    q[0x109] = e[1];
    q[0x10a] = e[2];
    q[0x10b] = e[3];
}

extern "C" void fn_80128814(char* p, char* q) {
    s32 i = *(s16*)(p + 0x214);
    char* b = *(char**)(*(char**)(*(char**)(p + 4) + 0x1c) + 0xc);
    u8* e = (u8*)(b + i * 4);
    q[0x8c] = e[0];
    q[0x8d] = e[1];
    q[0x8e] = e[2];
    q[0x8f] = e[3];
}

extern "C" void fn_80128850(u8* p) {
    u8* a = *(u8**)(p + 4);
    s32 i = *(s16*)(p + 0x214);
    u8* b = *(u8**)(*(u8**)(a + 0x1c) + 0x10);
    u8* e = b + i * 4;
    u8* q = *(u8**)p;
    q[0x10c] = e[0];
    q[0x10d] = e[1];
    q[0x10e] = e[2];
    q[0x10f] = e[3];
}

extern "C" void fn_80128890(char* p, char* q) {
    s32 i = *(s16*)(p + 0x214);
    char* b = *(char**)(*(char**)(*(char**)(p + 4) + 0x1c) + 0x10);
    u8* e = (u8*)(b + i * 4);
    q[0x90] = e[0];
    q[0x91] = e[1];
    q[0x92] = e[2];
    q[0x93] = e[3];
}

extern "C" void fn_801288CC(void** self, u8* dst) {
    u8* src = (u8*)*self;
    dst[0x8c] = src[0x108];
    dst[0x8d] = src[0x109];
    dst[0x8e] = src[0x10a];
    dst[0x8f] = src[0x10b];
    dst[0x90] = src[0x10c];
    dst[0x91] = src[0x10d];
    dst[0x92] = src[0x10e];
    dst[0x93] = src[0x10f];
}

extern "C" void fn_801DACA4(s32, s32, s32, s32, s32, s32);
extern "C" void fn_80128914(void)
{
	fn_801DACA4(0, 1, 4, 0x3c, 0, 0x7d);
}

extern "C" void GXLoadTexMtxImm(const f32 (*)[4], u32, u32);

extern "C" void fn_8012894C(void) {
    fn_801DACA4(0, 1, 4, 0x1e, 0, 0x7d);
}

extern "C" void fn_80128984(void) {
    fn_801DACA4(0, 0, 0, 0x1e, 0, 0x7d);
}

#pragma push
#pragma fp_contract off
extern "C" void fn_801289BC(u8* workData) {
    struct Bsp {
        u8* pBsd;
        const void* mTexCrdMtxAnmTbl;
        u32 getTilingS() const { return (*(u32*)(pBsd + 8) >> 25) & 1; }
        u32 getTilingT() const { return (*(u32*)(pBsd + 8) >> 26) & 1; }
        f32 getInitTransX() const { return ((f32*)mTexCrdMtxAnmTbl)[0]; }
        f32 getInitTransY() const { return ((f32*)mTexCrdMtxAnmTbl)[1]; }
        f32 getInitScaleX() const { return ((f32*)mTexCrdMtxAnmTbl)[2]; }
        f32 getInitScaleY() const { return ((f32*)mTexCrdMtxAnmTbl)[3]; }
        f32 getInitRot() const { return ((f32*)mTexCrdMtxAnmTbl)[4]; }
        f32 getIncTransX() const { return ((f32*)mTexCrdMtxAnmTbl)[5]; }
        f32 getIncTransY() const { return ((f32*)mTexCrdMtxAnmTbl)[6]; }
        f32 getIncScaleX() const { return ((f32*)mTexCrdMtxAnmTbl)[7]; }
        f32 getIncScaleY() const { return ((f32*)mTexCrdMtxAnmTbl)[8]; }
        f32 getIncRot() const { return ((f32*)mTexCrdMtxAnmTbl)[9]; }
    };
    Bsp* baseShape = *(Bsp**)(*(u8**)(workData + 4) + 0x1c);
    f32 tickCount = *(u32*)(*(u8**)workData + 0x100);
    f32 halfTilingS = 0.5f * (1.0f + baseShape->getTilingS());
    f32 halfTilingT = 0.5f * (1.0f + baseShape->getTilingT());
    f32 transX = (tickCount * baseShape->getIncTransX()) + baseShape->getInitTransX();
    f32 transY = (tickCount * baseShape->getIncTransY()) + baseShape->getInitTransY();
    f32 scaleX = (tickCount * baseShape->getIncScaleX()) + baseShape->getInitScaleX();
    f32 scaleY = (tickCount * baseShape->getIncScaleY()) + baseShape->getInitScaleY();
    s16 rotation = (tickCount * baseShape->getIncRot()) + baseShape->getInitRot();
    f32 sinRotation = NaviSin(rotation);
    f32 cosRotation = NaviCos(rotation);
    f32 mtx[3][4];
    mtx[0][0] = scaleX * cosRotation;
    mtx[0][1] = -scaleX * sinRotation;
    mtx[0][2] = 0.0f;
    mtx[0][3] = halfTilingS + (scaleX * ((sinRotation * (halfTilingT + transY)) - (cosRotation * (halfTilingS + transX))));
    mtx[1][0] = scaleY * sinRotation;
    mtx[1][1] = scaleY * cosRotation;
    mtx[1][2] = 0.0f;
    mtx[1][3] = halfTilingT + (-scaleY * ((sinRotation * (halfTilingS + transX)) + (cosRotation * (halfTilingT + transY))));
    mtx[2][0] = 0.0f;
    mtx[2][1] = 0.0f;
    mtx[2][2] = 1.0f;
    mtx[2][3] = 0.0f;
    GXLoadTexMtxImm(mtx, 0x1e, 1);
    GXSetTexCoordGen2(0, 1, 4, 0x1e, 0, 0x7d);
}
#pragma pop

#pragma push
#pragma fp_contract off
extern "C" void fn_80128B88(u8* workData, u8* particle) {
    struct Bsp {
        u8* pBsd;
        const void* mTexCrdMtxAnmTbl;
        u32 getTilingS() const { return (*(u32*)(pBsd + 8) >> 25) & 1; }
        u32 getTilingT() const { return (*(u32*)(pBsd + 8) >> 26) & 1; }
        f32 getInitTransX() const { return ((f32*)mTexCrdMtxAnmTbl)[0]; }
        f32 getInitTransY() const { return ((f32*)mTexCrdMtxAnmTbl)[1]; }
        f32 getInitScaleX() const { return ((f32*)mTexCrdMtxAnmTbl)[2]; }
        f32 getInitScaleY() const { return ((f32*)mTexCrdMtxAnmTbl)[3]; }
        f32 getInitRot() const { return ((f32*)mTexCrdMtxAnmTbl)[4]; }
        f32 getIncTransX() const { return ((f32*)mTexCrdMtxAnmTbl)[5]; }
        f32 getIncTransY() const { return ((f32*)mTexCrdMtxAnmTbl)[6]; }
        f32 getIncScaleX() const { return ((f32*)mTexCrdMtxAnmTbl)[7]; }
        f32 getIncScaleY() const { return ((f32*)mTexCrdMtxAnmTbl)[8]; }
        f32 getIncRot() const { return ((f32*)mTexCrdMtxAnmTbl)[9]; }
    };
    Bsp* baseShape = *(Bsp**)(*(u8**)(workData + 4) + 0x1c);
    f32 particleAge = *(s16*)(particle + 0x80);
    f32 halfTilingS = 0.5f * (1.0f + baseShape->getTilingS());
    f32 halfTilingT = 0.5f * (1.0f + baseShape->getTilingT());
    f32 transX = (particleAge * baseShape->getIncTransX()) + baseShape->getInitTransX();
    f32 transY = (particleAge * baseShape->getIncTransY()) + baseShape->getInitTransY();
    f32 scaleX = (particleAge * baseShape->getIncScaleX()) + baseShape->getInitScaleX();
    f32 scaleY = (particleAge * baseShape->getIncScaleY()) + baseShape->getInitScaleY();
    s16 rotation = (particleAge * baseShape->getIncRot()) + baseShape->getInitRot();
    f32 sinRotation = NaviSin(rotation);
    f32 cosRotation = NaviCos(rotation);
    f32 mtx[3][4];
    mtx[0][0] = scaleX * cosRotation;
    mtx[0][1] = -scaleX * sinRotation;
    mtx[0][2] = 0.0f;
    mtx[0][3] = halfTilingS + (scaleX * ((sinRotation * (halfTilingT + transY)) - (cosRotation * (halfTilingS + transX))));
    mtx[1][0] = scaleY * sinRotation;
    mtx[1][1] = scaleY * cosRotation;
    mtx[1][2] = 0.0f;
    mtx[1][3] = halfTilingT + (-scaleY * ((sinRotation * (halfTilingS + transX)) + (cosRotation * (halfTilingT + transY))));
    mtx[2][0] = 0.0f;
    mtx[2][1] = 0.0f;
    mtx[2][2] = 1.0f;
    mtx[2][3] = 0.0f;
    GXLoadTexMtxImm(mtx, 0x1e, 1);
}
#pragma pop

extern "C" void fn_80128D4C(u8* a)
{
    u8* p = *(u8**)(*(u8**)(a + 4) + 0x1c);
    u16 idx = (*(u16**)(*(u8**)(a + 4) + 0x38))[(u8)(*(u8**)p)[0x20]];
    fn_801191F0((*(u8***)(*(u8**)(a + 8) + 8))[idx] + 4, 0);
}

extern "C" void fn_80128DA0(u8* a)
{
    u16 idx = (*(u16**)(*(u8**)(a + 4) + 0x38))[(*(u8**)a)[0x111]];
    fn_801191F0((*(u8***)(*(u8**)(a + 8) + 8))[idx] + 4, 0);
}

extern "C" void fn_80128DF0(u8* a, u8* b)
{
    u16 idx = (*(u16**)(*(u8**)(a + 4) + 0x38))[b[0x94]];
    fn_801191F0((*(u8***)(*(u8**)(a + 8) + 8))[idx] + 4, 0);
}

extern "C" void fn_80128E3C(void** param_1) {
    u8* obj = (u8*)param_1[0];
    u8** info = *(u8***)((u8*)param_1[1] + 0x1c);
    u32 n = (*info)[0x1f] - 1;
    u32 v = *(u32*)(obj + 0x100);
    if (n < v) {
        v = n;
    }
    obj[0x111] = ((u8*)info[2])[v & 0xff];
}

extern "C" void fn_80128E78(char* p, char* q) {
    char* r6;
    s32 m;
    s32 i;
    r6 = *(char**)(*(char**)(p + 4) + 0x1c);
    m = *(s16*)(q + 0x80);
    i = *(u8*)(*(char**)r6 + 0x1f) - 1;
    if (i < m) {
        m = i;
    }
    q[0x94] = (*(char**)(r6 + 8))[(u8)m];
}

extern "C" void fn_80128EB0(void** param_1) {
    u8* obj = (u8*)*param_1;
    u8* info = *(u8**)((u8*)param_1[1] + 0x1c);
    u32 v = *(u32*)(obj + 0x100);
    u8 idx = v % (*(u8**)info)[0x1f];
    obj[0x111] = (*(u8**)(info + 8))[idx];
}

extern "C" void fn_80128EE8(u8* a, u8* b) {
    u8** info = *(u8***)(*(u8**)(a + 4) + 0x1c);
    b[0x94] = info[2][(u8)((*(s16*)(b + 0x80) + (b[0x95] & info[0][0x30])) % info[0][0x1f])];
}

extern "C" void fn_80128F2C(void** param_1) {
    u8* obj = (u8*)*param_1;
    u8* info = *(u8**)((u8*)param_1[1] + 0x1c);
    s32 v = *(s32*)(obj + 0x100);
    s32 m = (*(u8**)info)[0x1f] - 1;
    s32 q = v / m;
    s32 r = v - q * m;
    u8 idx = r + (q & 1) * (m - 2 * r);
    obj[0x111] = (*(u8**)(info + 8))[idx];
}

extern "C" void fn_80128F7C(u8* a, u8* b) {
    u8* info = *(u8**)(*(u8**)(a + 4) + 0x1c);
    s32 v = *(s16*)(b + 0x80) + (b[0x95] & (*(u8**)info)[0x30]);
    s32 m = (*(u8**)info)[0x1f] - 1;
    s32 q = v / m;
    s32 r = v - q * m;
    u8 idx = r + (q & 1) * (m - 2 * r);
    b[0x94] = (*(u8**)(info + 8))[idx];
}

extern "C" void fn_80128FD8(void** param_1) {
    u8* obj = (u8*)*param_1;
    u8* info = *(u8**)((u8*)param_1[1] + 0x1c);
    obj[0x111] = (*(u8**)info)[0x20];
}

extern "C" void fn_801DF2A4(void*, s32);
extern "C" void fn_80128FF4(u8* a, u8* b) {
    u8** info = *(u8***)(*(u8**)(a + 4) + 0x1c);
    u8* hdr = info[0];
    u8* tbl = info[2];
    s32 m = hdr[0x1f];
    s32 v = (s32)(*(f32*)(b + 0x84) * (f32)m) + (b[0x95] & hdr[0x30]);
    b[0x94] = tbl[(u8)(v % m)];
}

extern "C" void fn_8012906C(void** param_1) {
    u8* obj = (u8*)*param_1;
    u8* info = *(u8**)((u8*)param_1[1] + 0x1c);
    obj[0x111] = (*(u8**)info)[0x20];
}

extern "C" void fn_80129088(void** param_1, u8* b) {
    u8* info = *(u8**)((u8*)param_1[1] + 0x1c);
    b[0x94] = (*(u8**)(info + 8))[(u8)((b[0x95] & (*(u8**)info)[0x30]) % (*(u8**)info)[0x1f])];
}

extern "C" void fn_801290C4(void* p) {
    fn_801DF2A4((u8*)p + 0x184, 0);
}

extern "C" void fn_801290EC(void) {
}

extern "C" void fn_801DF378(void* a, s32 b, s32 c);
extern "C" void fn_801290F0(u8* self, void* p) {
    u8 buf[0x38];
    fn_801C5DA8(self + 0x1b4, p, buf);
    fn_801DF378(buf, 0x1e, 0);
}

#pragma push
#pragma fp_contract off
extern "C" void fn_80129128(void* work, Mtx mtx) {
    struct Bsp {
        u8* pBsd;
        const void* mTexCrdMtxAnmTbl;
        u32 getTilingS() const { return (*(u32*)(pBsd + 8) >> 25) & 1; }
        u32 getTilingT() const { return (*(u32*)(pBsd + 8) >> 26) & 1; }
        f32 getInitTransX() const { return ((f32*)mTexCrdMtxAnmTbl)[0]; }
        f32 getInitTransY() const { return ((f32*)mTexCrdMtxAnmTbl)[1]; }
        f32 getInitScaleX() const { return ((f32*)mTexCrdMtxAnmTbl)[2]; }
        f32 getInitScaleY() const { return ((f32*)mTexCrdMtxAnmTbl)[3]; }
        f32 getInitRot() const { return ((f32*)mTexCrdMtxAnmTbl)[4]; }
        f32 getIncTransX() const { return ((f32*)mTexCrdMtxAnmTbl)[5]; }
        f32 getIncTransY() const { return ((f32*)mTexCrdMtxAnmTbl)[6]; }
        f32 getIncScaleX() const { return ((f32*)mTexCrdMtxAnmTbl)[7]; }
        f32 getIncScaleY() const { return ((f32*)mTexCrdMtxAnmTbl)[8]; }
        f32 getIncRot() const { return ((f32*)mTexCrdMtxAnmTbl)[9]; }
    };
    u8* workData = (u8*)work;
    Bsp* baseShape = *(Bsp**)(*(u8**)(workData + 4) + 0x1c);
    f32 tickCount = *(u32*)(*(u8**)workData + 0x100);
    f32 halfTilingS = 0.5f * (1.0f + baseShape->getTilingS());
    f32 halfTilingT = 0.5f * (1.0f + baseShape->getTilingT());
    f32 transX = (tickCount * baseShape->getIncTransX()) + baseShape->getInitTransX();
    f32 transY = (tickCount * baseShape->getIncTransY()) + baseShape->getInitTransY();
    f32 scaleX = (tickCount * baseShape->getIncScaleX()) + baseShape->getInitScaleX();
    f32 scaleY = (tickCount * baseShape->getIncScaleY()) + baseShape->getInitScaleY();
    s16 rotation = (tickCount * baseShape->getIncRot()) + baseShape->getInitRot();
    f32 sinRotation = NaviSin(rotation);
    f32 cosRotation = NaviCos(rotation);
    f32 m[3][4];
    m[0][0] = scaleX * cosRotation;
    m[0][1] = -scaleX * sinRotation;
    m[0][2] = halfTilingS + (scaleX * ((sinRotation * (halfTilingT + transY)) - (cosRotation * (halfTilingS + transX))));
    m[0][3] = 0.0f;
    m[1][0] = scaleY * sinRotation;
    m[1][1] = scaleY * cosRotation;
    m[1][2] = halfTilingT + (-scaleY * ((sinRotation * (halfTilingS + transX)) + (cosRotation * (halfTilingT + transY))));
    m[1][3] = 0.0f;
    m[2][0] = 0.0f;
    m[2][1] = 0.0f;
    m[2][2] = 1.0f;
    m[2][3] = 0.0f;
    fn_801C5DA8(m, workData + 0x1b4, m);
    fn_801C5DA8(m, mtx, m);
    GXLoadTexMtxImm(m, 0x1e, 0);
}
#pragma pop
extern "C" void fn_801C6630(f32 (*a)[4], void* b, void* c);
extern "C" void fn_801DF0BC(void* p, s32 n);
extern u8 lbl_80290DA0[32];
extern u8 lbl_80290DC0[32];
extern void* lbl_80290DE0[3];
extern void* p_direction[5];
extern void* p_rot[5];
extern void* p_plane[3];
extern "C" void fn_80129308(u8* p, u8* q) {
    f32 v[3];
    f32 m[12];

    if (!(*(u32*)(q + 0x7c) & 8)) {
        fn_801C6630((f32(*)[4])(p + 0x184), q, v);
        m[0] = *(f32*)(p + 0x144) * *(f32*)(q + 0x60);
        m[5] = *(f32*)(p + 0x148) * *(f32*)(q + 0x64);
        m[3] = v[0];
        m[7] = v[1];
        m[11] = v[2];
        m[10] = lbl_80301694;
        m[1] = lbl_80301698;
        m[2] = lbl_80301698;
        m[4] = lbl_80301698;
        m[6] = lbl_80301698;
        m[8] = lbl_80301698;
        m[9] = lbl_80301698;
        ((void (*)(void*, s32, f32, f32, f32, f32, f32))fn_801DF2A4)(m, 0, v[2], lbl_80301694, v[1], m[5], *(f32*)(p + 0x148));
        ((void (*)(void*, void*, void*))lbl_80290DE0[*(s32*)(p + 0x210)])(p, m, lbl_80290DE0);
        fn_801DF0BC(lbl_80290DA0, 0x20);
    }
}

extern "C" void GXLoadPosMtxImm(f32 mtx[3][4], u32 id);
extern "C" void GXCallDisplayList(void* list, u32 nbytes);
void* lbl_802FDDC8[2] = { lbl_80290DA0, lbl_80290DC0 };
typedef void (*NaviJPAProjectionFunc)(void* work, Mtx mtx);
typedef void (*NaviJPADirectionFunc)(void* work, void* particle, JGeometry::TVec3f* dir);
typedef void (*NaviJPARotFunc)(f32 sinRot, f32 cosRot, Mtx mtx);
typedef void (*NaviJPAPlaneFunc)(Mtx mtx, f32 scaleX, f32 scaleY);
extern "C" void fn_801293F0(u8* work, u8* particle) {
    if (*(u32*)(particle + 0x7c) & 8) {
        return;
    }

    Vec pos;
    PSMTXMultVec((MtxPtr)(work + 0x184), (Vec*)particle, &pos);
    f32 sinRot = NaviSin(*(u16*)(particle + 0x88));
    f32 cosRot = NaviCos(*(u16*)(particle + 0x88));
    f32 particleX = *(f32*)(work + 0x144) * *(f32*)(particle + 0x60);
    f32 particleY = *(f32*)(work + 0x148) * *(f32*)(particle + 0x64);

    Mtx mtx;
    mtx[0][0] = cosRot * particleX;
    mtx[0][1] = -sinRot * particleY;
    mtx[0][3] = pos.x;
    mtx[1][0] = sinRot * particleX;
    mtx[1][1] = cosRot * particleY;
    mtx[1][3] = pos.y;
    mtx[2][2] = 1.0f;
    mtx[2][3] = pos.z;
    mtx[0][2] = mtx[1][2] = mtx[2][0] = mtx[2][1] = 0.0f;
    GXLoadPosMtxImm(mtx, 0);
    ((void (*)(void*, void*))lbl_80290DE0[*(s32*)(work + 0x210)])(work, mtx);
    GXCallDisplayList(lbl_80290DA0, 0x20);
}

extern "C" void fn_80129604(u8* work, u8* particle) {
    if (*(u32*)(particle + 0x7c) & 8) {
        return;
    }

    Vec pos;
    PSMTXMultVec((MtxPtr)(work + 0x184), (Vec*)particle, &pos);
    f32 sinRot = NaviSin(*(u16*)(particle + 0x88));
    f32 cosRot = NaviCos(*(u16*)(particle + 0x88));
    Mtx mtx;
    f32 scaleX = *(f32*)(work + 0x144) * *(f32*)(particle + 0x60);
    f32 scaleY = *(f32*)(work + 0x148) * *(f32*)(particle + 0x64);
    f32 transformedWidth = sinRot * scaleX;
    f32 transformedHeight = cosRot * scaleY;

    f32 boundsY11 = *(f32*)(work + 0x168);
    f32 boundsY21 = *(f32*)(work + 0x178);

    mtx[0][0] = cosRot * scaleX;
    mtx[0][1] = -sinRot * scaleY;
    mtx[0][2] = 0.0f;
    mtx[0][3] = pos.x;
    mtx[1][0] = transformedWidth * boundsY11;
    mtx[1][1] = transformedHeight * boundsY11;
    mtx[1][2] = -boundsY21;
    mtx[1][3] = pos.y;
    mtx[2][0] = transformedWidth * boundsY21;
    mtx[2][1] = transformedHeight * boundsY21;
    mtx[2][2] = boundsY11;
    mtx[2][3] = pos.z;
    GXLoadPosMtxImm(mtx, 0);
    ((void (*)(void*, void*))lbl_80290DE0[*(s32*)(work + 0x210)])(work, mtx);
    GXCallDisplayList(lbl_80290DA0, 0x20);
}

extern "C" void fn_80129734(void* self, u8* obj, f32* out) {
    f32 x = *(f32*)(obj + 0x24);
    f32 y = *(f32*)(obj + 0x28);
    out[0] = x;
    f32 z = *(f32*)(obj + 0x2c);
    out[1] = y;
    out[2] = z;
}

extern "C" void fn_80129750(void* param_1, f32* param_2, f32* param_3) {
    f32 x = param_2[3];
    f32 y = param_2[4];
    param_3[0] = x;
    f32 z = param_2[5];
    param_3[1] = y;
    param_3[2] = z;
}

extern "C" void fn_8012976C(void* a, const Vec3f* src, Vec3f* dst) {
    dst->x = -src->x;
    dst->y = -src->y;
    dst->z = -src->z;
}

extern "C" void fn_801297A0(u8* obj, s32 param_2, f32* out) {
    f32 a = *(f32*)(obj + 0x120);
    f32 b = *(f32*)(obj + 0x124);
    out[0] = a;
    f32 c = *(f32*)(obj + 0x128);
    out[1] = b;
    out[2] = c;
}

extern "C" void fn_801297BC(u8* p, const JGeometry::TVec3f* src, JGeometry::TVec3f* out) {
    f32 x = src->x;
    f32 y = src->y;
    f32 z = src->z;
    JGeometry::TVec3f tmp;
    tmp.x = x;
    tmp.y = y;
    tmp.z = z;
    u8* q = *(u8**)(p + 0x1e8);
    u8* v = *(u8**)q;
    if (v != 0) {
        JGeometry::TVec3f* vv = (JGeometry::TVec3f*)(v + 0x8);
        out->x = vv->x;
        out->y = vv->y;
        out->z = vv->z;
    } else {
        fn_80130BC4(*(void**)p, out);
    }
    out->sub(tmp);
}

extern "C" void fn_80129854(f32* param_1, f32 param_2, f32 param_3) {
    param_1[0] = param_3;
    f32 one = lbl_80301694;
    f32 zero = lbl_80301698;
    f32 neg = -param_2;
    param_1[1] = zero;
    param_1[2] = neg;
    param_1[3] = zero;
    param_1[4] = zero;
    param_1[5] = one;
    param_1[6] = zero;
    param_1[7] = zero;
    param_1[8] = param_2;
    param_1[9] = zero;
    param_1[10] = param_3;
    param_1[11] = zero;
}

extern "C" void fn_80129894(f32* m, f32 s, f32 c) {
    m[0] = 1.0f;
    m[1] = 0.0f;
    m[2] = 0.0f;
    m[3] = 0.0f;
    m[4] = 0.0f;
    m[5] = c;
    m[6] = -s;
    m[7] = 0.0f;
    m[8] = 0.0f;
    m[9] = s;
    m[10] = c;
    m[11] = 0.0f;
}

extern "C" void fn_801298D4(f32* param_1, f32 param_2, f32 param_3) {
    f32 neg = -param_2;
    param_1[0] = param_3;
    f32 zero = lbl_80301698;
    f32 one = lbl_80301694;
    param_1[1] = neg;
    param_1[2] = zero;
    param_1[3] = zero;
    param_1[4] = param_2;
    param_1[5] = param_3;
    param_1[6] = zero;
    param_1[7] = zero;
    param_1[8] = zero;
    param_1[9] = zero;
    param_1[10] = one;
    param_1[11] = zero;
}

extern f32 lbl_803016A8;
extern f32 lbl_803016AC;
extern "C" void fn_80130BC4(void* a, JGeometry::TVec3f* out);
extern "C" void fn_801D9F18(s32, s32);
extern "C" void fn_801DB8C4(s32, s32, s32);
extern "C" void fn_80129914(f32* m, f32 s, f32 c) {
    f32 one = lbl_80301694;
    f32 zero = lbl_80301698;
    f32 a = lbl_803016A8 * (one - c);
    f32 b = lbl_803016AC * s;
    m[0] = a + c;
    m[1] = a - b;
    m[2] = a + b;
    m[3] = zero;
    m[4] = a + b;
    m[5] = a + c;
    m[6] = a - b;
    m[7] = zero;
    m[8] = a - b;
    m[9] = a + b;
    m[10] = a + c;
    m[11] = zero;
}

extern "C" void fn_80129970(f32* p, f32 a, f32 b) {
    p[0] *= a;
    p[4] *= a;
    p[8] *= a;
    p[1] *= b;
    p[5] *= b;
    p[9] *= b;
}

extern "C" void fn_801299BC(f32* p, f32 a, f32 b) {
    p[0] *= a;
    p[4] *= a;
    p[8] *= a;
    p[2] *= b;
    p[6] *= b;
    p[10] *= b;
}

extern "C" void fn_80129A08(f32* p, f32 a, f32 b) {
    p[0] *= a;
    p[4] *= a;
    p[8] *= a;
    p[1] *= b;
    p[5] *= b;
    p[9] *= b;
    p[2] *= a;
    p[6] *= a;
    p[10] *= a;
}

#pragma push
#pragma fp_contract off
extern "C" void fn_8012A23C(u8* work, u8* particle) {
    if (*(u32*)(particle + 0x7c) & 8) return;
    Mtx m;
    JGeometry::TVec3f dir;
    ((void (**)(u8*, u8*, Vec*))p_direction)[*(u32*)(work + 0x200)](work, particle, &dir);
    JGeometry::TVec3f axis(*(f32*)(work + 0x1a4), *(f32*)(work + 0x1a8), *(f32*)(work + 0x1ac));
    dir.cross(dir, axis);
    if (dir.isZero()) return;
    dir.normalize();
    Vec pos;
    PSMTXMultVecSR((MtxPtr)(work + 0x184), &dir, &dir);
    PSMTXMultVec((MtxPtr)(work + 0x184), (Vec*)particle, &pos);
    f32 x = *(f32*)(work + 0x144) * *(f32*)(particle + 0x60);
    f32 y = *(f32*)(work + 0x148) * *(f32*)(particle + 0x64);
    m[0][0] = dir.x * x;
    m[0][1] = -dir.y * y;
    m[0][3] = pos.x;
    m[1][0] = dir.y * x;
    m[1][1] = dir.x * y;
    m[1][3] = pos.y;
    m[2][2] = 1.0f;
    m[2][3] = pos.z;
    m[0][2] = m[2][0] = m[2][1] = 0.0f;
    GXLoadPosMtxImm(m, 0);
    ((NaviJPAProjectionFunc*)lbl_80290DE0)[*(s32*)(work + 0x210)](work, m);
    GXCallDisplayList(lbl_80290DA0, 32);
}
#pragma pop

extern "C" void fn_8012A460(u8* work, u8* particle) {
    if (*(u32*)(particle + 0x7c) & 8) {
        return;
    }

    f32 sinRot = NaviSin(*(u16*)(particle + 0x88));
    f32 cosRot = NaviCos(*(u16*)(particle + 0x88));
    f32 particleX = *(f32*)(work + 0x144) * *(f32*)(particle + 0x60);
    f32 particleY = *(f32*)(work + 0x148) * *(f32*)(particle + 0x64);
    Mtx mtx;
    ((NaviJPARotFunc*)p_rot)[*(s32*)(work + 0x204)](sinRot, cosRot, mtx);
    ((NaviJPAPlaneFunc*)p_plane)[*(s32*)(work + 0x208)](mtx, particleX, particleY);
    mtx[0][3] = ((Vec*)particle)->x;
    mtx[1][3] = ((Vec*)particle)->y;
    mtx[2][3] = ((Vec*)particle)->z;
    fn_801C5DA8(work + 0x184, mtx, mtx);
    GXLoadPosMtxImm(mtx, 0);
    ((NaviJPAProjectionFunc*)lbl_80290DE0)[*(s32*)(work + 0x210)](work, mtx);
    GXCallDisplayList(lbl_802FDDC8[*(s32*)(work + 0x20c)], 0x20);
}

extern "C" void fn_8012A5B0(void* a, u8* p) {
    if ((*(u32*)(p + 0x7c) & 8) == 0) {
        fn_801D9F18(9, 1);
        fn_801D9F18(0xd, 1);
        fn_801DB8C4(0xb8, 1, 1);
        f32 y;
        f32 z = *(f32*)(p + 0x8);
        y = *(f32*)(p + 0x4);
        f32 x = *(f32*)(p + 0x0);
        *(volatile f32*)0xCC008000 = x;
        *(volatile f32*)0xCC008000 = y;
        *(volatile f32*)0xCC008000 = z;
        *(volatile f32*)0xCC008000 = lbl_80301698;
        *(volatile f32*)0xCC008000 = lbl_80301698;
        fn_801D9F18(9, 2);
        fn_801D9F18(0xd, 2);
    }
}

#pragma push
#pragma fp_contract off
extern "C" void fn_8012A650(u8* work, u8* particle) {
    if (*(u32*)(particle + 0x7c) & 8) {
        return;
    }

    JGeometry::TVec3f pos(*(JGeometry::TVec3f*)particle);
    JGeometry::TVec3f vel;
    vel.set(*(JGeometry::TVec3f*)(particle + 0x24));
    if (vel.isZero()) {
        return;
    }
    vel.setLength(*(f32*)(work + 0x148) * (25.0f * *(f32*)(particle + 0x64)));
    vel.sub(pos, vel);
    fn_801D9F18(9, 1);
    fn_801D9F18(0xd, 1);
    fn_801DB8C4(0xa8, 1, 2);
    GXPosition3f32(pos.x, pos.y, pos.z);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(vel.x, vel.y, vel.z);
    GXTexCoord2f32(0.0f, 1.0f);
    fn_801D9F18(9, 2);
    fn_801D9F18(0xd, 2);
}
#pragma pop

extern "C" void* fn_8012A804(void* p) {
    return *(void**)((char*)p + 4);
}

extern "C" int fn_8012A80C(int* p) { return *p; }

extern "C" void fn_8012B878(u8* p) {
    u8* obj = *(u8**)p;
    Unk80133A44Listener* sub = *(Unk80133A44Listener**)(obj + 0xec);
    if (sub != 0) {
        sub->vf5(obj);
    }
}

extern "C" void fn_8012B8B4(u8* p, void* arg) {
    u8* obj = *(u8**)p;
    Unk8012B8B4Listener* sub = *(Unk8012B8B4Listener**)(obj + 0xf0);
    if (sub != 0) {
        sub->vf4(obj, arg);
    }
}

extern "C" void fn_8012B8F8(void* table, const u8* keys, u8 count, s16 maxFrame, void* heap) {
    int size = maxFrame + 1;
    Color32* colors = (Color32*)fn_80159BE0(size * 4, 4, heap);
    const u8* key = keys;
    Color32* out = colors;
    f32 dr, dg, db, da;
    dr = dg = db = da = 0.0f;
    f32 r = key[2], g = key[3], b = key[4], a = key[5];
    int index = 0;
    for (s16 i = 0; i < size; out++, i++) {
        if (i == *(const s16*)key) {
            u8 red = key[2], green = key[3];
            index++;
            u8 blue = key[4], alpha = key[5];
            r = red;
            g = green;
            b = blue;
            a = alpha;
            out->r = red;
            out->g = green;
            out->b = blue;
            out->a = alpha;
            key += 6;
            if (index < count) {
                f32 scale = 1.0f / (*(const s16*)key - *(const s16*)(key - 6));
                dr = scale * (key[2] - r);
                dg = scale * (key[3] - g);
                db = scale * (key[4] - b);
                da = scale * (key[5] - a);
            } else {
                dr = dg = db = da = 0.0f;
            }
        } else {
            r += dr;
            g += dg;
            b += db;
            a += da;
            out->r = (u8)r;
            out->g = (u8)g;
            out->b = (u8)b;
            out->a = (u8)a;
        }
    }
    *(Color32**)table = colors;
}

extern "C" void fn_8012B8F8(void* table, const u8* keys, u8 count, s16 maxFrame, void* heap);
extern "C" u8** fn_8012BB7C(u8** self, u8* data, void* heap) {
    self[0] = data;
    if (*(u32*)(self[0] + 8) & 0x01000000) {
        self[1] = data + 0x34;
    } else {
        self[1] = NULL;
    }
    if (*(self[0] + 0x1e) & 1) {
        self[2] = data + ((*(u32*)(self[0] + 8) & 0x01000000) ? 0x5c : 0x34);
    } else {
        self[2] = NULL;
    }
    if (*(self[0] + 0x21) & 2) {
        fn_8012B8F8(&self[3], data + *(s16*)(self[0] + 0xc), *(self[0] + 0x22), *(s16*)(self[0] + 0x24), heap);
    } else {
        self[3] = NULL;
    }
    if (*(self[0] + 0x21) & 8) {
        fn_8012B8F8(&self[4], data + *(s16*)(self[0] + 0xe), *(self[0] + 0x23), *(s16*)(self[0] + 0x24), heap);
    } else {
        self[4] = NULL;
    }
    return self;
}

extern "C" void GXSetBlendMode(int, int, int, int);
extern "C" void GXSetZMode(u8, int, u8);
extern "C" void GXSetAlphaCompare(int, u8, int, int, u8);
extern "C" void GXSetTevColorIn(int, int, int, int, int);
extern "C" void GXSetTevAlphaIn(int, int, int, int, int);
extern "C" void GXSetTevDirect(int);
extern "C" void GXSetZCompLoc(u8);
extern "C" void fn_8012BC90(void* ptr, void*) {
    u8** self = (u8**)ptr;
    int* table = (int*)lbl_80290DA0;
    u32 flags = *(u32*)(*self + 8);
    int* color = table + 73 + ((flags >> 15) & 7) * 4;
    int* alpha = table + 97 + ((flags >> 18) & 1) * 4;
    u16 blend = *(u16*)(*self + 0x18);
    GXSetBlendMode((table + 32)[(blend & 3)], (table + 35)[((blend >> 2) & 15)],
                   (table + 35)[((blend >> 6) & 15)], (table + 45)[((blend >> 10) & 15)]);
    u8 z = (*self)[0x1D];
    GXSetZMode(z & 1, (table + 61)[((z >> 1) & 7)], (z >> 4) & 1);
    u8 a = (*self)[0x1A];
    GXSetAlphaCompare((table + 61)[(a & 7)], (*self)[0x1B], (table + 69)[((a >> 3) & 3)],
                      (table + 61)[(a >> 5)], (*self)[0x1C]);
    GXSetTevColorIn(0, color[0], color[1], color[2], color[3]);
    GXSetTevAlphaIn(0, alpha[0], alpha[1], alpha[2], alpha[3]);
    GXSetTevDirect(0);
    GXSetTevDirect(1);
    GXSetZCompLoc(((*self)[0x1D] >> 5) & 1);
}

extern "C" void fn_8012BDD0(u8* p, u8* q) {
    f32 r = *(f32*)(p + 0x1fc);
    u8* b;
    u8* a = *(u8**)(*(u8**)(p + 4) + 0x20);
    b = *(u8**)a;
    if (r < *(f32*)(b + 0xc)) {
        f32 t = r * *(f32*)(a + 0xc);
        *(f32*)(q + 0x60) = *(f32*)(q + 0x68) * (t + *(f32*)(b + 0x14));
        return;
    }
    if (r > *(f32*)(b + 0x10)) {
        f32 t = (r - *(f32*)(b + 0x10)) * *(f32*)(a + 0x14);
        *(f32*)(q + 0x60) = *(f32*)(q + 0x68) * (lbl_803016B8 + t);
        return;
    }
    *(f32*)(q + 0x60) = *(f32*)(q + 0x68);
}

extern "C" void fn_8012BE48(u8* p, u8* q) {
    f32 r = *(f32*)(p + 0x1fc);
    u8* b;
    u8* a = *(u8**)(*(u8**)(p + 4) + 0x20);
    b = *(u8**)a;
    if (r < *(f32*)(b + 0xc)) {
        f32 t = r * *(f32*)(a + 0x10);
        *(f32*)(q + 0x64) = *(f32*)(q + 0x68) * (t + *(f32*)(b + 0x1c));
        return;
    }
    if (r > *(f32*)(b + 0x10)) {
        f32 t = (r - *(f32*)(b + 0x10)) * *(f32*)(a + 0x18);
        *(f32*)(q + 0x64) = *(f32*)(q + 0x68) * (lbl_803016B8 + t);
        return;
    }
    *(f32*)(q + 0x64) = *(f32*)(q + 0x68);
}

extern "C" void fn_8012BEC0(void* a, f32* p) {
    p[0x64 / 4] = p[0x60 / 4];
}

extern "C" void fn_8012BECC(int param_1, int param_2) {
    *(f32 *)(param_1 + 0x1fc) = *(f32 *)(param_2 + 0x84);
}

extern f32 lbl_803016B8;
extern f32 lbl_803016C8;
extern "C" void fn_8012BED8(u8* p, u8* q) {
    s32 v = *(s16*)(q + 0x80);
    u8* a = *(u8**)(*(u8**)(p + 4) + 0x20);
    s32 d = *(s16*)(*(u8**)a + 0x28);
    *(f32*)(p + 0x1fc) = (f32)(v - (v / d) * d) / (f32)d;
}

extern "C" void fn_8012BF3C(u8* p, u8* q) {
    u8* a = *(u8**)(*(u8**)(p + 4) + 0x20);
    s32 d = *(s16*)(*(u8**)a + 0x2a);
    s32 v = *(s16*)(q + 0x80);
    *(f32*)(p + 0x1fc) = (f32)(v - (v / d) * d) / (f32)d;
}

extern "C" void fn_8012BFA0(u8* p, u8* q) {
    u8* a = *(u8**)(*(u8**)(p + 4) + 0x20);
    s16 d = *(s16*)(*(u8**)a + 0x28);
    s16 v = *(s16*)(q + 0x80);
    s32 quo = v / d;
    f32 r = (f32)(v - quo * d) / (f32)d;
    f32 t1 = lbl_803016C8 * r;
    f32 t2 = lbl_803016B8 - t1;
    f32 t3 = (f32)(quo & 1) * t2;
    *(f32*)(p + 0x1fc) = r + t3;
}

extern "C" void fn_8012C034(u8* p, u8* q) {
    u8* a = *(u8**)(*(u8**)(p + 4) + 0x20);
    s16 d = *(s16*)(*(u8**)a + 0x2a);
    s16 v = *(s16*)(q + 0x80);
    s32 quo = v / d;
    f32 r = (f32)(v - quo * d) / (f32)d;
    f32 t1 = lbl_803016C8 * r;
    f32 t2 = lbl_803016B8 - t1;
    f32 t3 = (f32)(quo & 1) * t2;
    *(f32*)(p + 0x1fc) = r + t3;
}

extern "C" void fn_8012C0C8(u8* p, u8* q)
{
    f32 r = *(f32*)(q + 0x84);
    u8* b;
    u8* a = *(u8**)(*(u8**)(p + 4) + 0x20);
    b = *(u8**)a;
    f32 v;
    if (r < *(f32*)(b + 0x2c)) {
        f32 t = r * *(f32*)(a + 4);
        v = lbl_803016CC * (*(f32*)(b + 0x34) + t);
    } else if (r > *(f32*)(b + 0x30)) {
        f32 t = (r - *(f32*)(b + 0x30)) * *(f32*)(a + 8);
        v = lbl_803016CC * (*(f32*)(b + 0x38) + t);
    } else {
        f32 t = lbl_803016CC;
        v = t * *(f32*)(b + 0x38);
    }
    *(u8*)(q + 0x96) = v;
}

extern "C" void* fn_8012C240(void* ptr, void* param_2) {
    *(void**)ptr = param_2;
    fn_8012C274(ptr);
    return ptr;
}

extern f32 lbl_803016D8;
extern "C" void fn_8012C274(void* arg0) {
    u8* d;
    f32 q;
    d = *(u8**)arg0;
    if (lbl_803016D8 != *(f32*)(d + 0x2c)) {
        q = (*(f32*)(d + 0x38) - *(f32*)(d + 0x34)) / *(f32*)(d + 0x2c);
    } else {
        q = lbl_803016B8;
    }
    *(f32*)((u8*)arg0 + 0x4) = q;
    d = *(u8**)arg0;
    if (*(f32*)(d + 0x30) != lbl_803016B8) {
        q = (*(f32*)(d + 0x3c) - *(f32*)(d + 0x38)) / (lbl_803016B8 - *(f32*)(d + 0x30));
    } else {
        q = lbl_803016B8;
    }
    *(f32*)((u8*)arg0 + 0x8) = q;
    d = *(u8**)arg0;
    if (lbl_803016D8 != *(f32*)(d + 0xc)) {
        *(f32*)((u8*)arg0 + 0xc) = (lbl_803016B8 - *(f32*)(d + 0x14)) / *(f32*)(d + 0xc);
        d = *(u8**)arg0;
        *(f32*)((u8*)arg0 + 0x10) = (lbl_803016B8 - *(f32*)(d + 0x1c)) / *(f32*)(d + 0xc);
    } else {
        *(f32*)((u8*)arg0 + 0x10) = lbl_803016B8;
        *(f32*)((u8*)arg0 + 0xc) = lbl_803016B8;
    }
    d = *(u8**)arg0;
    if (lbl_803016B8 != *(f32*)(d + 0x10)) {
        *(f32*)((u8*)arg0 + 0x14) = (*(f32*)(d + 0x18) - lbl_803016B8) / (lbl_803016B8 - *(f32*)(d + 0x10));
        d = *(u8**)arg0;
        *(f32*)((u8*)arg0 + 0x18) = (*(f32*)(d + 0x20) - lbl_803016B8) / (lbl_803016B8 - *(f32*)(d + 0x10));
        return;
    }
    *(f32*)((u8*)arg0 + 0x18) = lbl_803016B8;
    *(f32*)((u8*)arg0 + 0x14) = lbl_803016B8;
}

#pragma use_lmw_stmw off
extern "C" void fn_8012C374(void* workPtr) {
    struct CspData {
        u8 pad[0x34];
        GXColor prmClr;
        GXColor envClr;
    };
    struct Csp {
        CspData* mData;
        void getPrmClr(GXColor* dst) { *dst = mData->prmClr; }
        void getEnvClr(GXColor* dst) { *dst = mData->envClr; }
    };
    struct Res {
        u8 pad[0x24];
        Csp* csp;
        Csp* getCsp() { return csp; }
    };
    struct Emitter {
        u8 pad[0xb8];
        GXColor globalPrmClr;
        GXColor globalEnvClr;
    };
    struct Work {
        Emitter* emitter;
        Res* resource;
    };
    struct Helper {
        static inline u32 colorMulti(u32 a, u32 b) { return ((a * (b + 1)) << 16) >> 24; }
    };
    Work* work = (Work*)workPtr;
    Csp* csp = work->resource->getCsp();
    Emitter* emtr = work->emitter;
    GXColor prm, env;
    csp->getPrmClr(&prm);
    csp->getEnvClr(&env);
    prm.r = Helper::colorMulti(prm.r, emtr->globalPrmClr.r);
    prm.g = Helper::colorMulti(prm.g, emtr->globalPrmClr.g);
    prm.b = Helper::colorMulti(prm.b, emtr->globalPrmClr.b);
    prm.a = Helper::colorMulti(prm.a, emtr->globalPrmClr.a);
    env.r = Helper::colorMulti(env.r, emtr->globalEnvClr.r);
    env.g = Helper::colorMulti(env.g, emtr->globalEnvClr.g);
    env.b = Helper::colorMulti(env.b, emtr->globalEnvClr.b);
    GXSetTevColor(1, prm);
    GXSetTevColor(2, env);
}
#pragma use_lmw_stmw reset

extern "C" void fn_8012C4A4(void* param_1, u8* param_2) {
    f32 val = lbl_803016E0 * (lbl_803016E4 - *(f32*)(param_2 + 0x84));
    OSf32tou8(&val, param_2 + 0x96);
}

extern "C" void fn_8012C4D0(void* param_1, u8* param_2) {
    *(f32*)(param_2 + 0x60) = *(f32*)(param_2 + 0x68) * (lbl_803016E4 - *(f32*)(param_2 + 0x84));
    *(f32*)(param_2 + 0x64) = *(f32*)(param_2 + 0x6c) * (lbl_803016E4 - *(f32*)(param_2 + 0x84));
}

extern "C" const float lbl_803016E4;
extern "C" const float lbl_803016E0;
extern "C" void fn_8012C274(void*);
extern "C" void fn_8012C500(void** param_1, void* param_2) {
    *param_1 = param_2;
}

extern "C" void fn_8012C508(u8* param_1)
{
    u8* p = param_1;
    u8** data = *(u8***)(*(u8**)(p + 4) + 0x28);
    if (*(u32*)(*data + 8) & 1) {
        fn_801DACA4(1, 1, 4, 0x3c, 0, 0x7d);
        fn_801191F0(*(u8**)(*(u8**)(*(u8**)(p + 8) + 8) + (*(u16*)(*(u8**)(*(u8**)(p + 4) + 0x38) + (u8)(*(s8*)(*data + 0x25)) * 2)) * 4) + 4, 2);
    }
    if (*(u32*)(*data + 8) & 0x100) {
        fn_801DACA4(2, 1, 4, 0x3c, 0, 0x7d);
        fn_801191F0(*(u8**)(*(u8**)(*(u8**)(p + 8) + 8) + (*(u16*)(*(u8**)(*(u8**)(p + 4) + 0x38) + (u8)(*(s8*)(*data + 0x26)) * 2)) * 4) + 4, 3);
    }
}

extern "C" void fn_8012C604(void** param_1, void* param_2) {
    *param_1 = param_2;
}

extern "C" void fn_8012C60C(u8* p)
{
    u32 sp10;
    u32 spC;
    u32 sp8;
    u32 r;
    f32 f1;
    f32 f2;
    f32 f3;
    f32 a;
    f32 b;
    f32 c;
    u8* q;

    f3 = 0.0f;
    f2 = 1.0f;
    f1 = 0.5f;
    *(f32*)(p + 0x18) = f3;
    *(f32*)(p + 0x14) = f3;
    *(f32*)(p + 0x10) = f3;

    q = *(u8**)p;
    r = *(u32*)(q + 0xC4) * 0x19660D + 0x3C6EF35F;
    *(u32*)(q + 0xC4) = r;
    sp10 = (r >> 9) | 0x3F800000;
    a = *(f32*)&sp10;
    a = (a - f2) - f1;

    q = *(u8**)p;
    r = *(u32*)(q + 0xC4) * 0x19660D + 0x3C6EF35F;
    *(u32*)(q + 0xC4) = r;
    spC = (r >> 9) | 0x3F800000;
    b = *(f32*)&spC;
    b = (b - f2) - f1;

    q = *(u8**)p;
    r = *(u32*)(q + 0xC4) * 0x19660D + 0x3C6EF35F;
    *(u32*)(q + 0xC4) = r;
    sp8 = (r >> 9) | 0x3F800000;
    c = *(f32*)&sp8;
    c = (c - f2) - f1;

    *(f32*)(p + 0x1C) = c;
    *(f32*)(p + 0x20) = b;
    *(f32*)(p + 0x24) = a;
    f1 = *(f32*)(p + 0x24);
    *(f32*)(p + 0x28) = *(f32*)(p + 0x1C);
    *(f32*)(p + 0x2C) = f3;
    *(f32*)(p + 0x30) = f1;
}

extern "C" void fn_8012C6E8(u8* p) {
    u8* emitter = *(u8**)p;
    u8* res = *(u8**)(emitter + 0xE8);
    u8* data = **(u8***)(res + 0x2C);
    Vec* pos = (Vec*)(p + 0x10);
    if (*(u32*)(data + 8) & 2) {
        f32 z = *(f32*)(p + 0x34) * ((f32)*(s32*)(p + 0x44) / (*(s32*)(p + 0x40) - 1.0f) - 0.5f);
        pos->x = 0.0f;
        pos->y = 0.0f;
        pos->z = z;
        ++*(s32*)(p + 0x44);
    } else {
        u32& seed = *(u32*)(emitter + 0xC4);
        u32 next = seed * 1664525 + 1013904223;
        seed = next;
        u32 bits = (next >> 9) | 0x3F800000;
        f32 z = *(f32*)(p + 0x34) * ((*(f32*)&bits - 1.0f) - 0.5f);
        pos->x = 0.0f;
        pos->y = 0.0f;
        pos->z = z;
    }
    f32 speed = pos->z * *(f32*)(p + 0x11C);
    pos[1].x = 0.0f;
    pos[1].y = 0.0f;
    pos[1].z = speed;
    f32 z = pos->z;
    pos[2].x = 0.0f;
    pos[2].y = 0.0f;
    pos[2].z = z;
}

#pragma push
#pragma fp_contract off
extern "C" void fn_8012C804(u8* p) {
    s16 theta;
    if (*(u32*)(**(u8***)(*(u8**)(*(u8**)p + 0xE8) + 0x2C) + 8) & 2) {
        s16 angle = (s16)((*(s32*)(p + 0x44) << 16) / *(s32*)(p + 0x40));
        theta = angle * *(f32*)(p + 0x3C);
        (*(s32*)(p + 0x44))++;
    } else {
        theta = *(f32*)(p + 0x3C) * (*(NaviEmitterRandom**)p)->get_r_ss();
    }
    f32 rnd = (*(NaviEmitterRandom**)p)->get_r_f();
    if (*(u32*)(**(u8***)(*(u8**)(*(u8**)p + 0xE8) + 0x2C) + 8) & 1) {
        rnd = 1.0f - rnd * rnd;
    }
    f32 rad = *(f32*)(p + 0x34) * (*(f32*)(p + 0x38) + rnd * (1.0f - *(f32*)(p + 0x38)));
    JGeometry::TVec3f* v = (JGeometry::TVec3f*)(p + 0x10);
    v->set(rad * NaviSin(theta), 0.0f, rad * NaviCos(theta));
    v[1].mul(*v, *(JGeometry::TVec3f*)(p + 0x114));
    v[2].set(v->x, 0.0f, v->z);
}
#pragma pop

extern "C" void fn_8012C9B0(u8* p) {
    u32 sp10, spC, sp8, r;
    f32 a, b, c, x, y, z;
    u8* q;
    f32 f2 = 1.0f;
    f32 f1 = 0.5f;
    f32 f3 = 0.0f;
    q = *(u8**)p;
    r = *(u32*)(q + 0xC4) = *(u32*)(q + 0xC4) * 0x19660D + 0x3C6EF35F;
    sp10 = (r >> 9) | 0x3F800000;
    a = *(f32*)&sp10;
    z = *(f32*)(p + 0x34) * ((a - f2) - f1);

    q = *(u8**)p;
    r = *(u32*)(q + 0xC4) = *(u32*)(q + 0xC4) * 0x19660D + 0x3C6EF35F;
    spC = (r >> 9) | 0x3F800000;
    b = *(f32*)&spC;
    y = *(f32*)(p + 0x34) * ((b - f2) - f1);

    q = *(u8**)p;
    r = *(u32*)(q + 0xC4) = *(u32*)(q + 0xC4) * 0x19660D + 0x3C6EF35F;
    sp8 = (r >> 9) | 0x3F800000;
    c = *(f32*)&sp8;
    x = *(f32*)(p + 0x34) * ((c - f2) - f1);
    JGeometry::TVec3f* v = (JGeometry::TVec3f*)(p + 0x10);
    v->set(x, y, z);
    v[1].mul(*v, *(JGeometry::TVec3f*)(p + 0x114));
    v[2].set(v->x, f3, v->z);
}

#pragma push
#pragma fp_contract off
extern "C" void fn_8012CAB8(u8* p) {
    s16 phi, theta;
    if (*(u32*)(**(u8***)(*(u8**)(*(u8**)p + 0xE8) + 0x2C) + 8) & 2) {
        u16 angle = (*(s32*)(p + 0x1EC) << 16) / (*(s32*)(p + 0x1F0) - 1);
        phi = (u16)(((*(s32*)(p + 0x1F4) << 15) / (*(s32*)(p + 0x1F8) - 1)) + 0x4000);
        theta = 32768.0f + angle * *(f32*)(p + 0x3C);
        (*(s32*)(p + 0x1EC))++;
        if (*(s32*)(p + 0x1EC) == *(s32*)(p + 0x1F0)) {
            *(s32*)(p + 0x1EC) = 0;
            (*(s32*)(p + 0x1F4))++;
            if (*(s32*)(p + 0x1F4) * 2 < *(s32*)(p + 0x1F8)) {
                *(s32*)(p + 0x1F0) = (*(s32*)(p + 0x1F0) != 1) ? *(s32*)(p + 0x1F0) + 4 : *(s32*)(p + 0x1F0) + 3;
            } else {
                *(s32*)(p + 0x1F0) = (*(s32*)(p + 0x1F0) != 4) ? *(s32*)(p + 0x1F0) - 4 : 1;
            }
        }
    } else {
        phi = (*(NaviEmitterRandom**)p)->get_r_ss() >> 1;
        theta = *(f32*)(p + 0x3C) * (*(NaviEmitterRandom**)p)->get_r_ss();
    }
    f32 rnd = (*(NaviEmitterRandom**)p)->get_r_f();
    if (*(u32*)(**(u8***)(*(u8**)(*(u8**)p + 0xE8) + 0x2C) + 8) & 1) {
        rnd = 1.0f - rnd * (rnd * rnd);
    }
    f32 rad = *(f32*)(p + 0x34) * (*(f32*)(p + 0x38) + rnd * (1.0f - *(f32*)(p + 0x38)));
    JGeometry::TVec3f* v = (JGeometry::TVec3f*)(p + 0x10);
    v->set(rad * NaviCos(phi) * NaviSin(theta),
           -rad * NaviSin(phi),
           rad * NaviCos(phi) * NaviCos(theta));
    v[1].mul(*v, *(JGeometry::TVec3f*)(p + 0x114));
    v[2].set(v->x, 0.0f, v->z);
}
#pragma pop

#pragma push
#pragma fp_contract off
extern "C" void fn_8012CD40(u8* p) {
    s16 theta = *(f32*)(p + 0x3C) * (*(NaviEmitterRandom**)p)->get_r_ss();
    f32 rnd = (*(NaviEmitterRandom**)p)->get_r_f();
    if (*(u32*)(**(u8***)(*(u8**)(*(u8**)p + 0xE8) + 0x2C) + 8) & 1) {
        rnd = 1.0f - rnd * rnd;
    }
    f32 rad = *(f32*)(p + 0x34) * (*(f32*)(p + 0x38) + rnd * (1.0f - *(f32*)(p + 0x38)));
    JGeometry::TVec3f* v = (JGeometry::TVec3f*)(p + 0x10);
    v->set(rad * NaviSin(theta), *(f32*)(p + 0x34) * (*(NaviEmitterRandom**)p)->get_r_zp(), rad * NaviCos(theta));
    v[1].mul(*v, *(JGeometry::TVec3f*)(p + 0x114));
    v[2].set(v->x, 0.0f, v->z);
}
#pragma pop
extern "C" void fn_8012CEBC(u8* p) {
    u32* q = *(u32**)p + 49;
    u32 r = *q = *q * 0x19660D + 0x3C6EF35F;
    s16 a = *(f32*)(p + 0x3c) * (s16)(r >> 16);
    u32* seed = *(u32**)p + 49;
    r = *seed = *seed * 0x19660D + 0x3C6EF35F;
    s16 b = r >> 16;
    f32 d = *(f32*)(p + 0x34) * *(f32*)(p + 0x38);
    JGeometry::TVec3f* v = (JGeometry::TVec3f*)(p + 0x10);
    v[2].set(d * lbl_802F0BC0[(u16)a >> 5][0] * lbl_802F0BC0[(u16)b >> 5][1],
             d * lbl_802F0BC0[(u16)b >> 5][0],
             d * lbl_802F0BC0[(u16)a >> 5][1] * lbl_802F0BC0[(u16)b >> 5][1]);
    f32 radius = *(f32*)(p + 0x34);
    f32 x = radius * lbl_802F0BC0[(u16)a >> 5][0];
    f32 z = radius * lbl_802F0BC0[(u16)a >> 5][1];
    v->set(v[2].x + x, v[2].y, v[2].z + z);
    v[1].mul(*v, *(JGeometry::TVec3f*)(p + 0x114));
}

extern "C" void fn_8012D010(void*);
extern "C" void* fn_8012CFDC(void* ptr, void* param_2) {
    *(void**)ptr = param_2;
    fn_8012D010(ptr);
    return ptr;
}

extern "C" void fn_8012C9B0(u8*);
extern "C" void fn_8012CAB8(u8*);
extern "C" void fn_8012CD40(u8*);
extern "C" void fn_8012CEBC(u8*);
extern "C" void fn_8012C60C(u8* p);
extern "C" void fn_8012C804(u8*);
extern "C" void fn_8012C6E8(u8*);
extern "C" void fn_8012D010(void* ptr) {
    u32 type = (*(u32*)(*(u8**)ptr + 8) >> 8) & 7;
    switch (type) {
    case 0:
        *(void (**)(u8*))((u8*)ptr + 4) = fn_8012C9B0;
        break;
    case 1:
        *(void (**)(u8*))((u8*)ptr + 4) = fn_8012CAB8;
        break;
    case 2:
        *(void (**)(u8*))((u8*)ptr + 4) = fn_8012CD40;
        break;
    case 3:
        *(void (**)(u8*))((u8*)ptr + 4) = fn_8012CEBC;
        break;
    case 4:
        *(void (**)(void))((u8*)ptr + 4) = (void (*)(void))fn_8012C60C;
        break;
    case 5:
        *(void (**)(void))((u8*)ptr + 4) = (void (*)(void))fn_8012C804;
        break;
    case 6:
        *(void (**)(void))((u8*)ptr + 4) = (void (*)(void))fn_8012C6E8;
        break;
    }
}

extern "C" void* fn_80130754(void*);
#pragma fp_contract off
extern "C" void fn_8012D0AC(u8** block, u8* work) {
    u8* emitter = *(u8**)work;
    if (*(u32*)(emitter + 0xf4) & 0x20) {
        s32 emitCount;
        s32 createCount;

        if (*(u32*)(*(u8**)(*(u8**)(*(u8**)(emitter + 0xe8) + 0x2c)) + 8) & 2) {
            s32 count;
            u8* data = *block;
            if (((*(u32*)(data + 8) >> 8) & 7) == 1) {
                u16 div = *(u16*)(data + 0x76);
                count = 4 * div * div + 2;
            } else {
                count = *(u16*)(data + 0x76);
            }
            emitCount = count;
            *(s32*)(work + 0x44) = 0;
        } else {
            f32 rnd = ((NaviEmitterRandom*)emitter)->get_r_zp();
            f32 newPtclCount = *(f32*)(*(u8**)work + 0x28) * (1.0f + *(f32*)(*block + 0x50) * rnd);
            f32 newEmitCount = *(f32*)(*(u8**)work + 0xf8) + newPtclCount;
            *(f32*)(*(u8**)work + 0xf8) = newEmitCount;
            emitCount = (s32)newEmitCount;
            *(f32*)(*(u8**)work + 0xf8) -= emitCount;

            if ((*(u32*)(*(u8**)work + 0xf4) & 0x10) && 0.0f < newPtclCount && newPtclCount < 1.0f) {
                emitCount = 1;
            }
        }

        *(s32*)(work + 0x40) = emitCount;
        if (*(u32*)(*(u8**)work + 0xf4) & 1) {
            emitCount = 0;
        }

        createCount = emitCount;
        while (createCount > 0) {
            if (fn_80130754(*(u8**)work) == NULL) {
                break;
            }
            createCount--;
        }
    }

    if (++*(s16*)(*(u8**)work + 0x106) >= (*(u8*)(*(u8**)work + 0x56) + 1)) {
        *(s16*)(*(u8**)work + 0x106) -= (*(u8*)(*(u8**)work + 0x56) + 1);
        *(u32*)(*(u8**)work + 0xf4) |= 0x20;
    } else {
        *(u32*)(*(u8**)work + 0xf4) &= ~0x20;
    }

    *(u32*)(*(u8**)work + 0xf4) &= ~0x10;
}
#pragma fp_contract reset
extern "C" void fn_8012D2B0(u8* p, u8* r4, u8* q)
{
    if ((*(u32*)(*(u8**)q + 8) >> 16) & 2) {
        JMathInlineVEC::PSVECScale((JGeometry::TVec3f*)(q + 0x1c), (JGeometry::TVec3f*)(p + 4), *(f32*)(q + 0x28));
    } else {
        fn_801C6684(r4 + 0x78, q + 0x1c, p + 4);
        ((JGeometry::TVec3f*)(p + 4))->scale(*(f32*)(q + 0x28));
    }
}

extern "C" void fn_8012D350(u8* p, void*, u8* field, u8* particle) {
    typedef JGeometry::TVec3<f32> Vec3;
    Vec3 force(*(Vec3*)(p + 4));
    if (!(*(u32*)(particle + 0x7C) & 4)) {
        u8* data = *(u8**)field;
        u32 flags = *(u32*)(data + 8) >> 16;
        if (flags & 0x78) {
            f32 fade;
            f32 time = *(f32*)(particle + 0x84);
            fade = 1.0f;
            if (((flags & 8) && time < *(f32*)(data + 0x38)) ||
                ((flags & 16) && time >= *(f32*)(data + 0x3C))) {
                fade = 0.0f;
            } else if ((flags & 64) && time >= *(f32*)(data + 0x34)) {
                f32 delta = (*(f32*)(data + 0x3C) - time);
                fade = delta * *(f32*)(field + 12);
            } else if ((flags & 32) && time < *(f32*)(data + 0x30)) {
                f32 delta = (time - *(f32*)(data + 0x38));
                fade = delta * *(f32*)(field + 8);
            }
            force.scale(fade);
        }
    }
    switch ((*(u32*)(*(u8**)field + 8) >> 8) & 3) {
    case 0: ((Vec3*)(particle + 0x3C))->add(force); break;
    case 1: ((Vec3*)(particle + 0x30))->add(force); break;
    case 2: ((Vec3*)(particle + 0x48))->add(force); break;
    }
}

#pragma fp_contract off
extern "C" void fn_8012D4C8(u8* self, u8* workData, u8* block) {
    struct BlockData {
        u8 pad[8];
        u32 flags;
    };
    struct Block {
        BlockData* mData;
        u8 pad[0x18];
        JGeometry::TVec3f mVelocity;
        f32 mSpeed;
        inline u32 getSttFlag() const { return mData->flags >> 16; }
        inline int checkStatus(u16 flag) const { return getSttFlag() & flag; }
        inline const JGeometry::TVec3f& getDir() const { return mVelocity; }
        inline f32 getMag() const { return mSpeed; }
    };
    Block* b = (Block*)block;
    JGeometry::TVec3f normVec;
    normVec.normalize(b->getDir());
    if (b->checkStatus(2)) {
        ((JGeometry::TVec3f*)(self + 4))->scale(b->getMag(), normVec);
    } else {
        PSMTXMultVecSR((MtxPtr)(workData + 0x78), (Vec*)&normVec, (Vec*)(self + 4));
        ((JGeometry::TVec3f*)(self + 4))->scale(b->getMag());
    }
}

extern "C" void fn_8012D604(u8* p, void*, u8* field, u8* particle) {
    typedef JGeometry::TVec3<f32> Vec3;
    Vec3 force(*(Vec3*)(p + 4));
    if (!(*(u32*)(particle + 0x7C) & 4)) {
        u8* data = *(u8**)field;
        u32 flags = *(u32*)(data + 8) >> 16;
        if (flags & 0x78) {
            f32 fade;
            f32 time = *(f32*)(particle + 0x84);
            fade = 1.0f;
            if (((flags & 8) && time < *(f32*)(data + 0x38)) ||
                ((flags & 16) && time >= *(f32*)(data + 0x3C))) {
                fade = 0.0f;
            } else if ((flags & 64) && time >= *(f32*)(data + 0x34)) {
                f32 delta = (*(f32*)(data + 0x3C) - time);
                fade = delta * *(f32*)(field + 12);
            } else if ((flags & 32) && time < *(f32*)(data + 0x30)) {
                f32 delta = (time - *(f32*)(data + 0x38));
                fade = delta * *(f32*)(field + 8);
            }
            force.scale(fade);
        }
    }
    switch ((*(u32*)(*(u8**)field + 8) >> 8) & 3) {
    case 0: ((Vec3*)(particle + 0x3C))->add(force); break;
    case 1: ((Vec3*)(particle + 0x30))->add(force); break;
    case 2: ((Vec3*)(particle + 0x48))->add(force); break;
    }
    if ((*(u32*)(*(u8**)field + 8) >> 16) & 4) {
        f32 length = fn_801C6988((const Vec*)(particle + 0x30));
        f32 limit = *(f32*)(*(u8**)field + 0x28);
        if (length > limit) {
            ((Vec3*)(particle + 0x30))->scale(limit / length);
        }
    }
}

#pragma fp_contract reset
extern "C" void fn_8012D7F8(u8* p, u8* a, u8* b) {
    JGeometry::TVec3f* out = (JGeometry::TVec3f*)(p + 0x10);
    out->sub(*(JGeometry::TVec3f*)(b + 0x10), *(JGeometry::TVec3f*)(a + 0x108));
    fn_801C6684(a + 0x78, out, out);
}

#pragma push
#pragma fp_contract off
extern "C" void fn_8012D848(u8* p, void*, u8* field, u8* particle) {
    typedef JGeometry::TVec3<f32> Vec3;
    struct Block {
        u8* mData;
        u8 pad[0x24];
        f32 mMag;
        inline f32 getMag() const { return mMag; }
    };
    ((Vec3*)(p + 4))->sub(*(Vec3*)(p + 0x10), *(Vec3*)(particle + 0xC));
    ((Vec3*)(p + 4))->setLength(((Block*)field)->getMag());

    Vec3 force(*(Vec3*)(p + 4));
    if (!(*(u32*)(particle + 0x7C) & 4)) {
        u8* data = *(u8**)field;
        u32 flags = *(u32*)(data + 8) >> 16;
        if (flags & 0x78) {
            f32 fade;
            f32 time = *(f32*)(particle + 0x84);
            fade = 1.0f;
            if (((flags & 8) && time < *(f32*)(data + 0x38)) ||
                ((flags & 16) && time >= *(f32*)(data + 0x3C))) {
                fade = 0.0f;
            } else if ((flags & 64) && time >= *(f32*)(data + 0x34)) {
                f32 delta = (*(f32*)(data + 0x3C) - time);
                fade = delta * *(f32*)(field + 12);
            } else if ((flags & 32) && time < *(f32*)(data + 0x30)) {
                f32 delta = (time - *(f32*)(data + 0x38));
                fade = delta * *(f32*)(field + 8);
            }
            force.scale(fade);
        }
    }
    switch ((*(u32*)(*(u8**)field + 8) >> 8) & 3) {
    case 0: ((Vec3*)(particle + 0x3C))->add(force); break;
    case 1: ((Vec3*)(particle + 0x30))->add(force); break;
    case 2: ((Vec3*)(particle + 0x48))->add(force); break;
    }
}
#pragma pop

extern "C" void fn_8012DA68(u8* p, u8* a, u8* b) {
    JGeometry::TVec3f* out = (JGeometry::TVec3f*)(p + 0x10);
    out->sub(*(JGeometry::TVec3f*)(b + 0x10), *(JGeometry::TVec3f*)(a + 0x108));
    fn_801C6684(a + 0x78, out, out);
    f32 f = *(f32*)(*(u8**)b + 0x2c);
    *(f32*)(p + 0x1c) = f * f;
}

#pragma push
#pragma fp_contract off
extern "C" void fn_8012DADC(u8* p, void*, u8* field, u8* particle) {
    typedef JGeometry::TVec3<f32> Vec3;
    struct Block {
        u8* mData;
        u8 pad[0x24];
        f32 mMag;
        inline f32 getMag() const { return mMag; }
    };
    ((Vec3*)(p + 4))->sub(*(Vec3*)(p + 0x10), *(Vec3*)(particle + 0xC));
    f32 dist = ((Vec3*)(p + 4))->squared();
    f32 radius = *(f32*)(p + 0x1C);
    if (dist > radius) {
        ((Vec3*)(p + 4))->setLength(radius * (10.0f * ((Block*)field)->getMag()) / dist);
    } else {
        ((Vec3*)(p + 4))->setLength(10.0f * ((Block*)field)->getMag());
    }

    Vec3 force(*(Vec3*)(p + 4));
    if (!(*(u32*)(particle + 0x7C) & 4)) {
        u8* data = *(u8**)field;
        u32 flags = *(u32*)(data + 8) >> 16;
        if (flags & 0x78) {
            f32 fade;
            f32 time = *(f32*)(particle + 0x84);
            fade = 1.0f;
            if (((flags & 8) && time < *(f32*)(data + 0x38)) ||
                ((flags & 16) && time >= *(f32*)(data + 0x3C))) {
                fade = 0.0f;
            } else if ((flags & 64) && time >= *(f32*)(data + 0x34)) {
                f32 delta = (*(f32*)(data + 0x3C) - time);
                fade = delta * *(f32*)(field + 12);
            } else if ((flags & 32) && time < *(f32*)(data + 0x30)) {
                f32 delta = (time - *(f32*)(data + 0x38));
                fade = delta * *(f32*)(field + 8);
            }
            force.scale(fade);
        }
    }
    switch ((*(u32*)(*(u8**)field + 8) >> 8) & 3) {
    case 0: ((Vec3*)(particle + 0x3C))->add(force); break;
    case 1: ((Vec3*)(particle + 0x30))->add(force); break;
    case 2: ((Vec3*)(particle + 0x48))->add(force); break;
    }
}
extern "C" void fn_8012DDB8(u8* p, u8* work, u8* field) {
    PSMTXMultVecSR((MtxPtr)(work + 0xA8), (Vec*)(field + 0x1C), (Vec*)(p + 0x10));
    ((JGeometry::TVec3<f32>*)(p + 0x10))->normalize();
    f32 radius = *(f32*)(field + 0x18);
    *(f32*)(p + 0x1C) = radius * radius;
    *(f32*)(p + 0x20) = 1.0f / *(f32*)(p + 0x1C);
}

extern "C" void fn_801C69EC(const Vec* a, const Vec* b, Vec* out);
#pragma push
#pragma fp_contract off
extern "C" void fn_8012DEC0(u8* p, void*, u8* field, u8* particle) {
    typedef JGeometry::TVec3<f32> Vec3;
    Vec3& axis = *(Vec3*)(p + 0x10);
    Vec3& pos = *(Vec3*)(particle + 0xc);
    Vec3 radial;
    radial.scale(axis.dot(pos), axis);
    radial.sub(pos, radial);
    f32 fade;
    f32 mag = radial.squared();
    if (mag > *(f32*)(p + 0x1c)) {
        mag = *(f32*)(*(u8**)field + 0x28);
    } else {
        mag *= *(f32*)(p + 0x20);
        mag = (1.0f - mag) * *(f32*)(field + 0x28) + mag * *(f32*)(*(u8**)field + 0x28);
    }
    radial.normalize();
    fn_801C69EC((Vec*)&radial, (Vec*)(p + 0x10), (Vec*)(p + 4));
    ((Vec3*)(p + 4))->scale(mag);

    Vec3 force(*(Vec3*)(p + 4));
    if (!(*(u32*)(particle + 0x7C) & 4)) {
        u8* data = *(u8**)field;
        u32 flags = *(u32*)(data + 8) >> 16;
        if (flags & 0x78) {
            f32 time = *(f32*)(particle + 0x84);
            fade = 1.0f;
            if (((flags & 8) && time < *(f32*)(data + 0x38)) ||
                ((flags & 16) && time >= *(f32*)(data + 0x3C))) {
                fade = 0.0f;
            } else if ((flags & 64) && time >= *(f32*)(data + 0x34)) {
                f32 delta = (*(f32*)(data + 0x3C) - time);
                fade = delta * *(f32*)(field + 12);
            } else if ((flags & 32) && time < *(f32*)(data + 0x30)) {
                f32 delta = (time - *(f32*)(data + 0x38));
                fade = delta * *(f32*)(field + 8);
            }
            force.scale(fade);
        }
    }
    switch ((*(u32*)(*(u8**)field + 8) >> 8) & 3) {
    case 0: ((Vec3*)(particle + 0x3C))->add(force); break;
    case 1: ((Vec3*)(particle + 0x30))->add(force); break;
    case 2: ((Vec3*)(particle + 0x48))->add(force); break;
    }
}
#pragma pop

extern "C" void fn_801C69EC(const Vec*, const Vec*, Vec*);
#pragma push
#pragma fp_contract off
extern "C" void fn_8012E1D4(u8* p, u8* work, u8* field) {
    JGeometry::TVec3<f32> v2;
    JGeometry::TVec3<f32> v1;
    fn_801C69EC((Vec*)(field + 0x10), (Vec*)(field + 0x1C), &v1);
    fn_801C69EC((Vec*)(field + 0x1C), &v1, &v2);
    PSMTXMultVecSR((MtxPtr)(work + 0xA8), &v2, (Vec*)(p + 0x10));
    PSMTXMultVecSR((MtxPtr)(work + 0xA8), (Vec*)(field + 0x1C), (Vec*)(p + 0x1C));
    PSMTXMultVecSR((MtxPtr)(work + 0xA8), &v1, (Vec*)(p + 0x28));
    ((JGeometry::TVec3<f32>*)(p + 0x10))->normalize();
    ((JGeometry::TVec3<f32>*)(p + 0x1C))->normalize();
    ((JGeometry::TVec3<f32>*)(p + 0x28))->normalize();
}
#pragma pop

extern "C" void fn_8012E808(u8* p, u8* work, u8* field, u8* particle) {
    typedef JGeometry::TVec3<f32> Vec3;
    s16 age = *(s16*)(particle + 0x80);
    if (age != 0) {
        u16 interval = (*(u8**)field)[0x40];
        if (!interval) return;
        if (age % (u8)interval) return;
    }
    f32 fade = 1.0f;
    NaviEmitterRandom* emitter = *(NaviEmitterRandom**)work;
    Vec3* v = (Vec3*)(p + 4);
    v->set(emitter->get_r_f() - 0.5f, emitter->get_r_f() - 0.5f, emitter->get_r_f() - 0.5f);
    v->scale(*(f32*)(field + 0x28));
    Vec3 force(*(Vec3*)(p + 4));
    if (!(*(u32*)(particle + 0x7C) & 4)) {
        u8* data = *(u8**)field;
        u32 flags = *(u32*)(data + 8) >> 16;
        if (flags & 0x78) {

            f32 time = *(f32*)(particle + 0x84);

            if (((flags & 8) && time < *(f32*)(data + 0x38)) ||
                ((flags & 16) && time >= *(f32*)(data + 0x3C))) {
                fade = 0.0f;
            } else if ((flags & 64) && time >= *(f32*)(data + 0x34)) {
                f32 delta = (*(f32*)(data + 0x3C) - time);
                fade = delta * *(f32*)(field + 12);
            } else if ((flags & 32) && time < *(f32*)(data + 0x30)) {
                f32 delta = (time - *(f32*)(data + 0x38));
                fade = delta * *(f32*)(field + 8);
            }
            force.scale(fade);
        }
    }
    switch ((*(u32*)(*(u8**)field + 8) >> 8) & 3) {
    case 0: ((Vec3*)(particle + 0x3C))->add(force); break;
    case 1: ((Vec3*)(particle + 0x30))->add(force); break;
    case 2: ((Vec3*)(particle + 0x48))->add(force); break;
    }
}

#pragma pop
extern const f32 lbl_80301710;
extern const f32 lbl_80301714;
extern "C" void fn_8012EA6C(void* a, void* b, u8* p2, u8* p3) {
    f32 var_f3;
    f32 f2;
    u8* p;
    u32 flags;
    f32 t;

    if (!(*(u32*)(p3 + 0x7c) & 4)) {
        f2 = *(f32*)(p3 + 0x84);
        p = *(u8**)p2;
        flags = *(u32*)(p + 8) >> 16;
        var_f3 = lbl_80301710;
        if ((flags & 8) && f2 < *(f32*)(p + 0x38)) {
            var_f3 = lbl_80301714;
        } else if ((flags & 0x10) && f2 < *(f32*)(p + 0x3c)) {
            var_f3 = lbl_80301714;
        } else if ((flags & 0x40) && f2 < *(f32*)(p + 0x34)) {
            var_f3 = (*(f32*)(p + 0x3c) - f2) * *(f32*)(p2 + 0xc);
        } else if ((flags & 0x20) && f2 < *(f32*)(p + 0x30)) {
            var_f3 = (f2 - *(f32*)(p + 0x38)) * *(f32*)(p2 + 8);
        }
        t = (lbl_80301710 - *(f32*)(p2 + 0x28)) * var_f3;
        *(f32*)(p3 + 0x74) = *(f32*)(p3 + 0x74) * (lbl_80301710 - t);
        return;
    }
    *(f32*)(p3 + 0x74) = *(f32*)(p3 + 0x74) * *(f32*)(p2 + 0x28);
}

extern "C" void fn_801C613C(Mtx m, const Vec* axis, f32 rad);
#pragma push
#pragma fp_contract off
extern "C" void fn_8012EB48(u8* p, u8* work, u8* field) {
    JGeometry::TVec3<f32> axis;
    PSMTXMultVecSR((MtxPtr)(work + 0xA8), (Vec*)(field + 0x1C), (Vec*)&axis);
    axis.normalize();
    Mtx mtx;
    fn_801C613C(mtx, (Vec*)&axis, *(f32*)(field + 0x28));
    ((JGeometry::TVec3<f32>*)(p + 0x10))->set(mtx[0][0], mtx[1][0], mtx[2][0]);
    ((JGeometry::TVec3<f32>*)(p + 0x1C))->set(mtx[0][1], mtx[1][1], mtx[2][1]);
    ((JGeometry::TVec3<f32>*)(p + 0x28))->set(mtx[0][2], mtx[1][2], mtx[2][2]);
}

extern "C" void fn_8012EC8C(u8* p, void*, u8* field, u8* particle) {
    typedef JGeometry::TVec3<f32> Vec3;
    Mtx m;
    Vec3 rotated;
    m[0][0] = *(f32*)(p + 0x10);
    m[1][0] = *(f32*)(p + 0x14);
    m[2][0] = *(f32*)(p + 0x18);
    m[0][1] = *(f32*)(p + 0x1c);
    m[1][1] = *(f32*)(p + 0x20);
    m[2][1] = *(f32*)(p + 0x24);
    m[0][2] = *(f32*)(p + 0x28);
    m[1][2] = *(f32*)(p + 0x2c);
    m[2][2] = *(f32*)(p + 0x30);
    m[0][3] = m[1][3] = m[2][3] = 0.0f;
    PSMTXMultVecSR(m, (Vec*)(particle + 12), &rotated);
    Vec3* pos = (Vec3*)(particle + 12);
    Vec3* delta = (Vec3*)(p + 4);
    delta->set(rotated.x - pos->x, rotated.y - pos->y, rotated.z - pos->z);
    Vec3 force(*(Vec3*)(p + 4));
    if (!(*(u32*)(particle + 0x7C) & 4)) {
        u8* data = *(u8**)field;
        u32 flags = *(u32*)(data + 8) >> 16;
        if (flags & 0x78) {
            f32 fade;
            f32 time = *(f32*)(particle + 0x84);
            fade = 1.0f;
            if (((flags & 8) && time < *(f32*)(data + 0x38)) ||
                ((flags & 16) && time >= *(f32*)(data + 0x3C))) {
                fade = 0.0f;
            } else if ((flags & 64) && time >= *(f32*)(data + 0x34)) {
                f32 delta = (*(f32*)(data + 0x3C) - time);
                fade = delta * *(f32*)(field + 12);
            } else if ((flags & 32) && time < *(f32*)(data + 0x30)) {
                f32 delta = (time - *(f32*)(data + 0x38));
                fade = delta * *(f32*)(field + 8);
            }
            force.scale(fade);
        }
    }
    switch ((*(u32*)(*(u8**)field + 8) >> 8) & 3) {
    case 0: ((Vec3*)(particle + 0x3C))->add(force); break;
    case 1: ((Vec3*)(particle + 0x30))->add(force); break;
    case 2: ((Vec3*)(particle + 0x48))->add(force); break;
    }
}

#pragma pop
extern void* lbl_80290F9C[];
extern void* lbl_80290FCC[];
extern void* lbl_80290FFC[];
extern void* lbl_8029102C[];
extern void* lbl_80291060[];
extern void* lbl_80291090[];
extern void* lbl_802910C0[];
extern void* lbl_802910F0[];
extern void* lbl_8029111C[];
extern void* lbl_8029114C[];
extern "C" void fn_8012EF18(void*, void*);
extern "C" void* fn_8012EEE0(void* ptr, void* param_2, void* param_3) {
    *(void**)ptr = param_2;
    fn_8012EF18(ptr, param_3);
    return ptr;
}

extern "C" void fn_8012EF18(void* arg0, void* heap) {
    u8* self = (u8*)arg0;
    *(f32*)(self + 8) = *(f32*)(*(u8**)self + 0x30) - *(f32*)(*(u8**)self + 0x38);
    if (0.0f == *(f32*)(self + 8)) {
        *(f32*)(self + 8) = 1.0f;
    } else {
        *(f32*)(self + 8) = 1.0f / *(f32*)(self + 8);
    }

    *(f32*)(self + 0xC) = *(f32*)(*(u8**)self + 0x3C) - *(f32*)(*(u8**)self + 0x34);
    if (0.0f == *(f32*)(self + 0xC)) {
        *(f32*)(self + 0xC) = 1.0f;
    } else {
        *(f32*)(self + 0xC) = 1.0f / *(f32*)(self + 0xC);
    }

    ((JGeometry::TVec3<f32>*)(self + 0x10))->set(*(JGeometry::TVec3<f32>*)(*(u8**)self + 0xC));
    ((JGeometry::TVec3<f32>*)(self + 0x1C))->set(*(JGeometry::TVec3<f32>*)(*(u8**)self + 0x18));
    *(f32*)(self + 0x28) = *(f32*)(*(u8**)self + 0x24);

    switch (*(u32*)(*(u8**)self + 8) & 0xF) {
    case 0: {
        void* p = fn_8015A9A8(0x10, heap, 0);
        if (p != nullptr) {
            *(void**)p = lbl_80290F9C;
            *(void**)p = lbl_8029114C;
        }
        *(void**)(self + 4) = p;
        break;
    }
    case 1: {
        void* p = fn_8015A9A8(0x10, heap, 0);
        if (p != nullptr) {
            *(void**)p = lbl_80290F9C;
            *(void**)p = lbl_8029111C;
        }
        *(void**)(self + 4) = p;
        break;
    }
    case 2: {
        void* p = fn_8015A9A8(0x1C, heap, 0);
        if (p != nullptr) {
            *(void**)p = lbl_80290F9C;
            *(void**)p = lbl_802910F0;
        }
        *(void**)(self + 4) = p;
        break;
    }
    case 3: {
        void* p = fn_8015A9A8(0x20, heap, 0);
        if (p != nullptr) {
            *(void**)p = lbl_80290F9C;
            *(void**)p = lbl_802910C0;
        }
        *(void**)(self + 4) = p;
        break;
    }
    case 4: {
        void* p = fn_8015A9A8(0x24, heap, 0);
        if (p != nullptr) {
            *(void**)p = lbl_80290F9C;
            *(void**)p = lbl_80291090;
        }
        *(void**)(self + 4) = p;
        break;
    }
    case 5: {
        void* p = fn_8015A9A8(0x10, heap, 0);
        if (p != nullptr) {
            *(void**)p = lbl_80290F9C;
            *(void**)p = lbl_8029102C;
        }
        *(void**)(self + 4) = p;
        break;
    }
    case 6: {
        void* p = fn_8015A9A8(0x10, heap, 0);
        if (p != nullptr) {
            *(void**)p = lbl_80290F9C;
            *(void**)p = lbl_80290FFC;
        }
        *(void**)(self + 4) = p;
        break;
    }
    case 7: {
        void* p = fn_8015A9A8(0x34, heap, 0);
        if (p != nullptr) {
            *(void**)p = lbl_80290F9C;
            *(void**)p = lbl_80291060;
        }
        *(void**)(self + 4) = p;
        break;
    }
    case 8: {
        void* p = fn_8015A9A8(0x34, heap, 0);
        if (p != nullptr) {
            *(void**)p = lbl_80290F9C;
            *(void**)p = lbl_80290FCC;
        }
        *(void**)(self + 4) = p;
        break;
    }
    default:
        *(void**)(self + 4) = nullptr;
        break;
    }
}

extern void* lbl_80290F9C[];
extern "C" void* fn_8012F204(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80290F9C;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern void* lbl_80290FCC[];
extern "C" void* fn_8012F24C(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80290FCC;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_80290F9C;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern void* lbl_80290FFC[];
extern "C" void* fn_8012F2A8(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80290FFC;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_80290F9C;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern void* lbl_8029102C[];
extern "C" void* fn_8012F304(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8029102C;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_80290F9C;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern void* lbl_80291060[];
extern "C" void* fn_8012F360(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80291060;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_80290F9C;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern void* lbl_80291090[];
extern "C" void* fn_8012F3BC(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80291090;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_80290F9C;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern void* lbl_802910C0[];
extern "C" void* fn_8012F418(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_802910C0;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_80290F9C;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern void* lbl_802910F0[];
extern "C" void* fn_8012F474(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_802910F0;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_80290F9C;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern void* lbl_8029111C[];
extern "C" void* fn_8012F4D0(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8029111C;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_80290F9C;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern void* lbl_8029114C[];
extern "C" void* fn_8012F52C(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8029114C;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_80290F9C;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void fn_8012F588(u32* p, u32 v)
{
	p[0] = v;
	p[1] = v + 0xc;
}

extern "C" f32 fn_8012F598(void** p, f32 t) {
    u8* obj = (u8*)p[0];
    if (obj[0xb] != 0) {
        f32* arr = (f32*)p[1];
        s32 idx = obj[9] - 1;
        s32 a = (s32)t;
        s32 b = (s32)arr[idx];
        s32 q = (a / (b + 1)) * (b + 1);
        t = t - (f32)q;
    }
    return fn_801326B0(obj[9], p[1]);
}

extern "C" void fn_80118C44(void* a, u8* b, s32 c);
extern void* lbl_8029116C[];
extern "C" void* fn_8012F62C(u8* self, s32 param_2) {
    *(void**)self = lbl_8029116C;
    self[0x3f] &= 2;
    *(s32*)(self + 0x2c) = 0;
    *(s32*)(self + 0x24) = 0;
    *(s32*)(self + 0x44) = param_2;
    fn_80118C44(self + 4, (u8*)*(s32*)(self + 0x44) + 0x20, 0);
    return self;
}

extern "C" void fn_80118BD0(void* a, s32 b);
extern "C" void* fn_8012F694(u8* self, s16 param_2) {
    if (self != nullptr) {
        *(void**)self = lbl_8029116C;
        fn_80118BD0(self + 4, -1);
        if (param_2 > 0) {
            fn_8015AB1C(self);
        }
    }
    return self;
}

extern "C" void fn_8012F738(void* p);
extern "C" void* fn_8012F6F8(void* a, s32 b, void* c) {
    if (b == 0x322d3130) {
        fn_8012F738(a);
    }
    return a;
}

#pragma use_lmw_stmw off
extern "C" void fn_80166C70(void*);
extern "C" void* fn_8015AAB0(u32, void*, int);
extern "C" void* fn_801E0F6C(void*, void*, void*, u32, u32);
extern "C" void JSUPtrList_prepend(void*, void*);
extern "C" void* fn_80130234(void*);
extern "C" void* fn_80130264(void*, s16);
extern "C" void fn_801302A0(u32*);
extern "C" void* fn_801302B0(void*, s16);
extern "C" void* fn_80130304(u8*, s16);
extern "C" u8* fn_80130364(u8*);
#pragma use_lmw_stmw off
extern "C" void* fn_8012FAF8(u8* self, u32 ptclNum_, u32 emtrNum_, void* heap, u8 groups, u8 resnum) {
    fn_80166C70(self + 4);
    *(void**)(self + 0x10) = NULL;
    *(void**)(self + 0x14) = NULL;
    *(u32*)(self + 0x18) = 0;

    *(u32*)(self + 0x24) = emtrNum_;
    *(u32*)(self + 0x28) = ptclNum_;
    *(u8*)(self + 0x2c) = groups;
    *(u8*)(self + 0x2d) = resnum;

    u32 count;
    count = *(u32*)(self + 0x24);
    u8* p_emtr = (u8*)fn_801E0F6C(fn_8015AAB0(count * 0x114 + 0x10, heap, 0),
                                  (void*)fn_80130364, (void*)fn_80130304, 0x114, count);
    for (u32 i = 0; i < *(u32*)(self + 0x24); i++) {
        JSUPtrList_prepend(self + 4, p_emtr + i * 0x114 + 0x58);
    }

    count = *(u32*)(self + 0x28);
    u8* p_ptcl = (u8*)fn_801E0F6C(fn_8015AAB0(count * 0xa0 + 0x10, heap, 0),
                                  (void*)fn_801302A0, (void*)fn_80130264, 0xa0, count);
    for (u32 i = 0; i < *(u32*)(self + 0x28); i++) {
        u8* node = p_ptcl + i * 0xa0;
        if (*(u8**)(self + 0x14) != NULL) {
            *(u8**)(node + 0) = *(u8**)(self + 0x14);
            *(u8**)(node + 4) = NULL;
            *(u8**)(*(u8**)(self + 0x14) + 4) = node;
            *(u8**)(self + 0x14) = node;
        } else {
            *(u8**)(self + 0x10) = node;
            *(u8**)(self + 0x14) = node;
            *(u8**)(node + 0) = NULL;
            *(u8**)(node + 4) = NULL;
        }
        *(u32*)(self + 0x18) += 1;
    }

    count = *(u8*)(self + 0x2c);
    *(void**)self = fn_801E0F6C(fn_8015AAB0(count * 0xc + 0x10, heap, 0),
                                (void*)fn_80130234, (void*)fn_801302B0, 0xc, count);

    *(void***)(self + 0x1c) = (void**)fn_8015AAB0(*(u8*)(self + 0x2d) * 4, heap, 0);
    for (int i = 0; i < *(u8*)(self + 0x2d); i++) {
        (*(void***)(self + 0x1c))[i] = NULL;
    }

    void* wd = fn_8015A9A8(0x218, heap, 0);
    if (wd != NULL) {
        *(u32*)((u8*)wd + 0xc) = 0;
    }
    *(void**)(self + 0x20) = wd;

    return self;
}
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw off
#pragma dont_inline on
extern "C" void* fn_8012FCFC(u8* self, Vec3f* pos, s32 arg2, u8 arg3, u8 arg4, s32 arg5, s32 arg6)
{
    u8* obj;
    u8* list;
    s32 r;
    f32 z;
    f32 y;
    f32 x;

    r = fn_80125208(*(u8**)(*(u8**)(self + 0x1c) + ((arg4 * 4) & 0x3FC)), arg2);
    if (r != 0 && *(u32*)(self + 0xc) != 0) {
        list = *(u8**)(self + 0x4);
        fn_80166FC4(self + 0x4, list);
        JSUPtrList_append(*(u8**)self + arg3 * 0xc, list);
        obj = *(u8**)list;
        fn_80130404(obj, self, r);
        x = pos->x;
        *(u8**)(obj + 0xE0) = self + 0x10;
        y = pos->y;
        *(s32*)(obj + 0xEC) = arg5;
        z = pos->z;
        *(s32*)(obj + 0xF0) = arg6;
        *(u8*)(obj + 0x112) = arg3;
        *(u8*)(obj + 0x113) = arg4;
        *(f32*)(obj + 0xA4) = x;
        *(f32*)(obj + 0xA8) = y;
        *(f32*)(obj + 0xAC) = z;
        return obj;
    }
    return NULL;
}
#pragma dont_inline reset
#pragma use_lmw_stmw reset
extern "C" void fn_8012FDE0(u8* p)
{
    u8* node;
    u8* actor;
    u8 i;
    for (i = 0; i < *(u8*)(p + 0x2c); i++) {
        node = *(u8**)(*(u8**)p + i * 0xc);
        while (node != 0) {
            actor = *(u8**)node;
            node = *(u8**)(node + 0xc);
            if (fn_801268E4(*(void**)(actor + 0xe8), *(void**)(p + 0x20), actor) && !(*(u32*)(actor + 0xf4) & 0x200)) {
                fn_80130090((void**)p, actor);
            }
        }
    }
}

extern "C" void GXSetTevColorOp(int, int, int, int, int, int);
extern "C" void GXSetTevAlphaOp(int, int, int, int, int, int);
extern "C" void GXEnableTexOffsets(int, int, int);
extern "C" void GXSetCullMode(int);
extern "C" void GXSetCoPlanar(int);
extern "C" void GXClearVtxDesc(void);
extern "C" void fn_801DA39C(int, int, int, int, int);
extern "C" void GXSetCurrentMtx(int);
extern "C" void GXSetChanCtrl(int, int, int, int, int, int, int);
extern "C" void GXSetNumChans(int);
extern "C" void fn_8013010C(void*);
extern "C" void fn_8012FE90(u8* p, Mtx* m, u8 group) {
    fn_801C5D74(m[0], (f32 (*)[4])(*(u8**)(p + 0x20) + 0x184));
    fn_801C5D74(m[1], (f32 (*)[4])(*(u8**)(p + 0x20) + 0x1b4));
    fn_8013010C(p);
    GXSetTevColorOp(0, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
    GXEnableTexOffsets(0, 1, 1);
    GXEnableTexOffsets(1, 1, 1);
    GXEnableTexOffsets(2, 1, 1);
    GXSetCullMode(0);
    GXSetCoPlanar(0);
    GXClearVtxDesc();
    fn_801D9F18(9, 2);
    fn_801D9F18(0xD, 2);
    fn_801DA39C(0, 9, 1, 1, 0);
    fn_801DA39C(0, 0xD, 1, 1, 0);
    fn_801DA39C(1, 9, 1, 4, 0);
    fn_801DA39C(1, 0xD, 1, 4, 0);
    GXSetCurrentMtx(0);
    GXSetChanCtrl(4, 0, 0, 1, 0, 0, 2);
    GXSetChanCtrl(5, 0, 0, 1, 0, 0, 2);
    GXSetNumChans(0);
    for (u8* node = (*(u8***)p)[group * 3]; node; node = *(u8**)(node + 12)) {
        u8* emitter = *(u8**)node;
        if (!(*(u32*)(emitter + 0xf4) & 4)) {
            *(void**)(*(u8**)(p + 0x20) + 8) = (*(void***)(p + 0x1c))[emitter[0x113]];
            fn_80126E48(*(u8**)(emitter + 0xe8), *(u8**)(p + 0x20), emitter);
        }
    }
}

extern "C" void fn_80130974(void* p);
extern "C" void fn_80166FC4(void* a, void* b);
extern "C" void JSUPtrList_prepend(void* a, void* b);
extern "C" void fn_80130090(void** param_1, u8* param_2) {
    fn_80130974(param_2);
    *(u32*)(param_2 + 0xf4) |= 0x300;
    fn_80166FC4((u8*)*param_1 + param_2[0x112] * 0xc, param_2 + 0x58);
    JSUPtrList_prepend(param_1 + 1, param_2 + 0x58);
}

extern "C" void fn_801300FC(u8* p, u32 v, u8 i) {
    (*(u32**)(p + 0x1c))[i] = v;
}

#pragma push
#pragma fp_contract off
extern "C" void fn_8013010C(void* self) {
    struct WorkData {
        u8 pad[0x154];
        Mtx mYBBCamMtx;
        Mtx mPosCamMtx;
    };
    struct EmitterMgr {
        u8 pad[0x20];
        WorkData* pWd;
    };
    EmitterMgr* mgr = (EmitterMgr*)self;
    JGeometry::TVec3f v(0.0f, mgr->pWd->mPosCamMtx[1][1], mgr->pWd->mPosCamMtx[2][1]);
    v.normalize();
    mgr->pWd->mYBBCamMtx[0][0] = 1.0f;
    mgr->pWd->mYBBCamMtx[0][1] = 0.0f;
    mgr->pWd->mYBBCamMtx[0][2] = 0.0f;
    mgr->pWd->mYBBCamMtx[0][3] = mgr->pWd->mPosCamMtx[0][3];

    mgr->pWd->mYBBCamMtx[1][0] = 0.0f;
    mgr->pWd->mYBBCamMtx[1][1] = v.y;
    mgr->pWd->mYBBCamMtx[1][2] = -v.z;
    mgr->pWd->mYBBCamMtx[1][3] = mgr->pWd->mPosCamMtx[1][3];

    mgr->pWd->mYBBCamMtx[2][0] = 0.0f;
    mgr->pWd->mYBBCamMtx[2][1] = v.z;
    mgr->pWd->mYBBCamMtx[2][2] = v.y;
    mgr->pWd->mYBBCamMtx[2][3] = mgr->pWd->mPosCamMtx[2][3];
}
#pragma pop

extern "C" void fn_80166C70(void* param_1);
extern "C" void* fn_80130234(void* param_1) {
    fn_80166C70(param_1);
    return param_1;
}

extern "C" void* fn_80130264(void* ptr, s16 param_2) {
    if (ptr != nullptr && param_2 > 0) {
        fn_8015AB1C(ptr);
    }
    return ptr;
}

extern "C" void fn_80166B70(void*, s32);
extern "C" void fn_8015AB1C(void*);
extern "C" void fn_80166B58(void*, void*);
extern "C" void fn_801302A0(u32* p) {
    p[0] = 0;
    p[1] = 0;
}

extern "C" void fn_80166C08(void*, int);
extern "C" void* fn_801302B0(void* param_1, s16 param_2) {
    if (param_1) {
        fn_80166C08(param_1, 0);
        if (param_2 > 0) {
            fn_8015AB1C(param_1);
        }
    }
    return param_1;
}

extern "C" void* fn_80130304(u8* p, s16 del) {
    if (p) {
        if (p + 0x58) {
            fn_80166B70(p + 0x58, 0);
        }
        if (del > 0) {
            fn_8015AB1C(p);
        }
    }
    return p;
}

extern "C" u8* fn_80130364(u8* p) {
    fn_80166B58(p + 0x58, p);
    *(u32*)(p + 0xc4) = 0;
    *(u32*)(p + 0xc8) = 0;
    *(u32*)(p + 0xcc) = 0;
    *(u32*)(p + 0xd0) = 0;
    *(u32*)(p + 0xd4) = 0;
    *(u32*)(p + 0xd8) = 0;
    *(u32*)(p + 0xdc) = 0;
    return p;
}

extern void* lbl_80247020[];
extern "C" void* fn_801303BC(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80247020;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern f32 lbl_802FEAB8[ ];
extern "C" void fn_801C5D48(f32 (*mtx)[4]);
extern f32 lbl_80301748;
extern f32 lbl_8030174C;
extern f32 lbl_80301750;
extern f32 lbl_80301754;
extern f32 lbl_80301758;
#pragma fp_contract off
extern "C" void fn_80130404(void* a, void* b, s32 c) {
    u8* p = (u8*)a;
    *(void**)(p + 0xe4) = b;
    *(s32*)(p + 0xe8) = c;
    {
        Vec* src = (Vec*)(**(u8***)(*(u8**)(p + 0xe8) + 0x2c) + 0x10);
        ((JGeometry::TVec3f*)(p + 0x0))->set(src->x, src->y, src->z);
    }
    {
        Vec* src = (Vec*)(**(u8***)(*(u8**)(p + 0xe8) + 0x2c) + 0x1c);
        ((JGeometry::TVec3f*)(p + 0xc))->set(src->x, src->y, src->z);
    }
    {
        Vec* src = (Vec*)(**(u8***)(*(u8**)(p + 0xe8) + 0x2c) + 0x28);
        ((JGeometry::TVec3f*)(p + 0x18))->set(src->x, src->y, src->z);
    }
    JGeometry::TVec3f* dir = (JGeometry::TVec3f*)(p + 0x18);
    f32 sq;
    sq = dir->squared();
    if (!(sq <= 32.0f * lbl_802FEAB8[0])) {
        f32 inv = JGeometry::TUtilf::inv_sqrt(sq);
        dir->scale(inv);
    }
    s16* rot = (s16*)(**(u8***)(*(u8**)(p + 0xe8) + 0x2c) + 0x68);
    s16 x, y, z;
    z = rot[2];
    y = rot[1];
    x = rot[0];
    *(s16*)(p + 0x4c) = x;
    *(s16*)(p + 0x4e) = y;
    *(s16*)(p + 0x50) = z;
    *(s32*)(p + 0x24) = *(s16*)(**(u8***)(*(u8**)(p + 0xe8) + 0x2c) + 0x6E);
    *(s16*)(p + 0x52) = *(s16*)(**(u8***)(*(u8**)(p + 0xe8) + 0x2c) + 0x72);
    *(u16*)(p + 0x54) = *(u16*)(**(u8***)(*(u8**)(p + 0xe8) + 0x2c) + 0x74);
    *(f32*)(p + 0x28) = *(f32*)(**(u8***)(*(u8**)(p + 0xe8) + 0x2c) + 0x4C);
    *(u8*)(p + 0x56) = *(u8*)(**(u8***)(*(u8**)(p + 0xe8) + 0x2c) + 0x78);
    *(f32*)(p + 0x2C) = *(f32*)(**(u8***)(*(u8**)(p + 0xe8) + 0x2c) + 0x58);
    *(f32*)(p + 0x30) = *(f32*)(**(u8***)(*(u8**)(p + 0xe8) + 0x2c) + 0x5C);
    *(f32*)(p + 0x34) = *(f32*)(**(u8***)(*(u8**)(p + 0xe8) + 0x2c) + 0x34);
    *(f32*)(p + 0x38) = *(f32*)(**(u8***)(*(u8**)(p + 0xe8) + 0x2c) + 0x38);
    *(f32*)(p + 0x3C) = *(f32*)(**(u8***)(*(u8**)(p + 0xe8) + 0x2c) + 0x40);
    *(f32*)(p + 0x40) = *(f32*)(**(u8***)(*(u8**)(p + 0xe8) + 0x2c) + 0x44);
    *(f32*)(p + 0x44) = *(f32*)(**(u8***)(*(u8**)(p + 0xe8) + 0x2c) + 0x3C);
    *(f32*)(p + 0x48) = *(f32*)(**(u8***)(*(u8**)(p + 0xe8) + 0x2c) + 0x60);
    u32* seed = (u32*)(*(u8**)(*(u8**)(p + 0xe4) + 0x20) + 0xc);
    u32 next = *seed * 1664525 + 1013904223;
    *(u32*)(p + 0xc4) = *seed = next;
    fn_801C5D48((f32 (*)[4])(p + 0x68));
    f32 one = 1.0f;
    f32 zero = 0.0f;
    *(f32*)(p + 0x98) = one;
    *(f32*)(p + 0x9C) = one;
    *(f32*)(p + 0xA0) = one;
    *(f32*)(p + 0xAC) = zero;
    *(f32*)(p + 0xA8) = zero;
    *(f32*)(p + 0xA4) = zero;
    *(f32*)(p + 0xB0) = one;
    *(f32*)(p + 0xB4) = one;
    p[0xbf] = 0xff;
    p[0xbe] = 0xff;
    p[0xbd] = 0xff;
    p[0xbc] = 0xff;
    p[0xbb] = 0xff;
    p[0xba] = 0xff;
    p[0xb9] = 0xff;
    p[0xb8] = 0xff;
    u8* color = **(u8***)(c + 0x1c);
    p[0x108] = color[0x26];
    p[0x109] = color[0x27];
    p[0x10a] = color[0x28];
    p[0x10b] = color[0x29];
    color = **(u8***)(c + 0x1c);
    p[0x10c] = color[0x2a];
    p[0x10d] = color[0x2b];
    p[0x10e] = color[0x2c];
    p[0x10f] = color[0x2d];
    *(u32*)(p + 0xc0) = 0;
    *(f32*)(p + 0xfc) = one;
    *(f32*)(p + 0xf8) = zero;
    *(u32*)(p + 0xf4) = 0x30;
    p[0x110] = 1;
    *(u32*)(p + 0x100) = 0;
    *(u16*)(p + 0x104) = 0;
    *(u16*)(p + 0x106) = 0;
}
#pragma fp_contract reset
extern "C" void fn_80130D00(void*, void*);
extern "C" void* fn_80130754(void* self) {
    struct Res {
        u8 pad[0x2c];
        void (**funcs)(void*);
    };
    struct Mgr {
        u8 pad[0x20];
        void* workData;
    };
    struct Emitter {
        u8 pad[0xc8];
        JPAList<u8> alivePtclBase;
        JPAList<u8> alivePtclChld;
        JPAList<u8>* ptclPool;
        Mgr* manager;
        Res* resource;
    };
    Emitter* e = (Emitter*)self;
    if (e->ptclPool->getNum() != 0) {
        JPANode<u8>* node = e->ptclPool->pop_front();
        e->alivePtclBase.push_front(node);
        e->resource->funcs[1](e->manager->workData);
        fn_80130D00(node->getObject(), e->manager->workData);
        return node->getObject();
    }
    return nullptr;
}

extern "C" void fn_801315DC(void* p, s32 a, s32 b, s32 c);
#pragma push
#pragma dont_inline on
extern "C" void* fn_80130874(void* arg0, s32 arg1) {
    u8* t;
    u8* n;
    u32 type;
    s32 idx;
    t = *(u8**)((u8*)arg0 + 0xe0);
    if (*(u32*)(t + 0x8) != 0) {
        n = 0;
        type = *(u32*)(t + 0x8);
        if (type == 1) {
            n = *(u8**)(t + 0x0);
            *(u32*)(t + 0x4) = 0;
            *(u32*)(t + 0x0) = 0;
            *(u32*)(t + 0x8) = *(u32*)(t + 0x8) - 1;
        } else if (type != 0) {
            n = *(u8**)(t + 0x0);
            **(u32**)(n + 0x4) = 0;
            *(u32*)(t + 0x0) = *(u32*)(n + 0x4);
            *(u32*)(t + 0x8) = *(u32*)(t + 0x8) - 1;
        }
        if (*(u8**)((u8*)arg0 + 0xd4) != 0) {
            *(u32*)(n + 0x0) = 0;
            *(u32*)(n + 0x4) = *(u32*)((u8*)arg0 + 0xd4);
            **(u32**)((u8*)arg0 + 0xd4) = (u32)n;
            *(u8**)((u8*)arg0 + 0xd4) = n;
        } else {
            *(u8**)((u8*)arg0 + 0xd8) = n;
            *(u8**)((u8*)arg0 + 0xd4) = n;
            *(u32*)(n + 0x0) = 0;
            *(u32*)(n + 0x4) = 0;
        }
        idx = *(s32*)((u8*)arg0 + 0xdc);
        *(s32*)((u8*)arg0 + 0xdc) = idx + 1;
        fn_801315DC(n + 0x8, *(s32*)(*(u8**)((u8*)arg0 + 0xe4) + 0x20), arg1, idx);
        return n + 0x8;
    }
    return 0;
}
#pragma pop

extern "C" void fn_80130974(void* p) {
    struct Emitter {
        u8 pad[0xc8];
        JPAList<u8> alivePtclBase;
        JPAList<u8> alivePtclChld;
        JPAList<u8>* ptclPool;
    };
    Emitter* e = (Emitter*)p;
    while (e->alivePtclBase.getNum()) {
        e->ptclPool->push_front(e->alivePtclBase.pop_back());
    }
    while (e->alivePtclChld.getNum()) {
        e->ptclPool->push_front(e->alivePtclChld.pop_back());
    }
}

extern "C" s32 fn_80130AE8(u8* p) {
    s16 v = *(s16*)(p + 0x104);
    if (v >= *(s16*)(**(u8***)(*(u8**)(p + 0xe8) + 0x2c) + 0x70)) {
        return 1;
    }
    if ((*(u32*)(p + 0xf4) & 2) == 0) {
        *(s16*)(p + 0x104) = v + 1;
    }
    return 0;
}

extern "C" int fn_80130B28(u8* p) {
    s32 n;
    if (*(u32*)(p + 0xf4) & 0x100) {
        return 1;
    }
    n = *(s32*)(p + 0x24);
    if (n == 0) {
        return 0;
    }
    if (n < 0) {
        *(volatile u32*)(p + 0xf4) |= 8;
        return (*(s32*)(p + 0xd0) + *(s32*)(p + 0xdc)) == 0;
    }
    if (*(u32*)(p + 0x100) >= (u32)n) {
        *(volatile u32*)(p + 0xf4) |= 8;
        if (*(u32*)(p + 0xf4) & 0x40) {
            return 0;
        }
        return (*(s32*)(p + 0xd0) + *(s32*)(p + 0xdc)) == 0;
    }
    return 0;
}

extern "C" void fn_801C622C(f32 (*)[4], f32, f32, f32);
extern "C" void fn_801C6630(f32 (*)[4], void*, void*);
extern "C" void fn_80130BC4(void* a, JGeometry::TVec3f* out) {
    u8* self = (u8*)a;
    f32 m[3][4];
    fn_801C622C(m, *(f32*)(self + 0x98), *(f32*)(self + 0x9c), *(f32*)(self + 0xa0));
    fn_801C5DA8(self + 0x68, m, m);
    f32 z;
    f32 y;
    f32 x;
    x = *(f32*)(self + 0xa4);
    y = *(f32*)(self + 0xa8);
    z = *(f32*)(self + 0xac);
    m[0][3] = x;
    m[1][3] = y;
    m[2][3] = z;
    fn_801C6630(m, self + 0xc, out);
}

extern "C" u32 fn_80130C44(u8* param_1)
{
    return *(u32*)(*(u32*)(*(u32*)(param_1 + 0xe4) + 0x20) + 0x40);
}

extern "C" u8 fn_80130C54(void* param_1) {
    void* p = *(void**)((u8*)param_1 + 0xe4);
    p = *(void**)((u8*)p + 0x20);
    return *(u8*)((u8*)p + 0x216);
}

extern "C" s32 fn_80130C64(u8* a, u32 b, s32 c)
{
    u8* r6 = *(u8**)(*(u8**)(a + 0xe4) + 0x20);
    u8* r5 = *(u8**)(r6 + 8);
    u8** tbl = *(u8***)(r5 + 8);
    u16 idx = (*(u16**)(*(u8**)(a + 0xe8) + 0x38))[b & 0xff];
    fn_801191F0(tbl[idx] + 4, c);
    return 1;
}

extern void* lbl_802470EC[];
extern "C" void* fn_80130CB8(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_802470EC;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" bool fn_801321E4(void*, void*);
#pragma push
#pragma fp_contract off
extern "C" bool fn_80131CE4(void* selfPtr, void* workPtr) {
    struct ParticleCB {
        virtual void vf0();
        virtual void execute(void*, void*);
    };
    struct ChildShapeData {
        u8 pad[0x42];
        s16 mRate;
    };
    struct ChildShape {
        ChildShapeData* mData;
    };
    struct Res {
        u8 pad[0x24];
        ChildShape* pCsp;
    };
    struct Emitter {
        u8 pad0[0x48];
        f32 mAirResist;
        u8 pad1[0xf0 - 0x4c];
        ParticleCB* mParticleCallback;
    };
    struct WorkData {
        Emitter* mEmitter;
        Res* mResource;
        u8 pad[0x12c - 0x8];
        JGeometry::TVec3f mPublicScale;
        JGeometry::TVec3f mGlobalPos;
    };
    struct Particle {
        JGeometry::TVec3f mPosition;
        JGeometry::TVec3f mLocalPosition;
        JGeometry::TVec3f mOffsetPosition;
        JGeometry::TVec3f mVelocity;
        JGeometry::TVec3f mVelType1;
        JGeometry::TVec3f mVelType0;
        JGeometry::TVec3f mVelType2;
        JGeometry::TVec3f mBaseAxis;
        f32 mParticleScaleX;
        f32 mParticleScaleY;
        f32 mScaleOut;
        f32 mAlphaWaveRandom;
        f32 mMoment;
        f32 mDrag;
        u32 unk78;
        u32 mFlags;
        s16 mAge;
        s16 mLifeTime;
        f32 mTime;
        u16 mRotateAngle;
        s16 mRotateSpeed;
    };

    if (++((Particle*)selfPtr)->mAge >= ((Particle*)selfPtr)->mLifeTime) {
        return true;
    }

    ((Particle*)selfPtr)->mTime = (f32)((Particle*)selfPtr)->mAge / (f32)((Particle*)selfPtr)->mLifeTime;

    if (((Particle*)selfPtr)->mFlags & 0x20) {
        ((Particle*)selfPtr)->mOffsetPosition.set(((WorkData*)workPtr)->mGlobalPos);
    }
    ((Particle*)selfPtr)->mVelType2.zero();
    if (!(((Particle*)selfPtr)->mFlags & 0x40)) {
        fn_80127A4C((u8*)((WorkData*)workPtr)->mResource, workPtr, selfPtr);
    }
    ((Particle*)selfPtr)->mVelType2.add(((Particle*)selfPtr)->mVelType0);
    ((Particle*)selfPtr)->mVelType1.scale(((WorkData*)workPtr)->mEmitter->mAirResist);
    f32 vel = ((Particle*)selfPtr)->mMoment * ((Particle*)selfPtr)->mDrag;
    ((Particle*)selfPtr)->mVelocity.set(
        vel * (((Particle*)selfPtr)->mVelType1.x + ((Particle*)selfPtr)->mVelType2.x),
        vel * (((Particle*)selfPtr)->mVelType1.y + ((Particle*)selfPtr)->mVelType2.y),
        vel * (((Particle*)selfPtr)->mVelType1.z + ((Particle*)selfPtr)->mVelType2.z));

    if (((WorkData*)workPtr)->mEmitter->mParticleCallback != nullptr) {
        ((WorkData*)workPtr)->mEmitter->mParticleCallback->execute(((WorkData*)workPtr)->mEmitter, selfPtr);
    }

    if (((Particle*)selfPtr)->mFlags & 2) {
        return true;
    }

    fn_80127954(((WorkData*)workPtr)->mResource, workPtr, selfPtr);
    ((Particle*)selfPtr)->mRotateAngle += ((Particle*)selfPtr)->mRotateSpeed;

    if (((WorkData*)workPtr)->mResource->pCsp != nullptr && fn_801321E4(selfPtr, workPtr)) {
        for (int i = ((WorkData*)workPtr)->mResource->pCsp->mData->mRate; i > 0; i--) {
            fn_80130874(((WorkData*)workPtr)->mEmitter, (s32)selfPtr);
        }
    }

    ((Particle*)selfPtr)->mLocalPosition.add(((Particle*)selfPtr)->mVelocity);
    ((Particle*)selfPtr)->mPosition.set(
        ((Particle*)selfPtr)->mOffsetPosition.x + ((Particle*)selfPtr)->mLocalPosition.x * ((WorkData*)workPtr)->mPublicScale.x,
        ((Particle*)selfPtr)->mOffsetPosition.y + ((Particle*)selfPtr)->mLocalPosition.y * ((WorkData*)workPtr)->mPublicScale.y,
        ((Particle*)selfPtr)->mOffsetPosition.z + ((Particle*)selfPtr)->mLocalPosition.z * ((WorkData*)workPtr)->mPublicScale.z);
    return false;
}
#pragma pop

#pragma push
#pragma fp_contract off
extern "C" bool fn_80131F7C(void* selfPtr, void* workPtr) {
    struct ParticleCB {
        virtual void vf0();
        virtual void execute(void*, void*);
    };
    struct ChildShapeData {
        u8 pad[0x1c];
        f32 mGravity;
    };
    struct ChildShape {
        ChildShapeData* mData;
    };
    struct Res {
        u8 pad[0x24];
        ChildShape* pCsp;
    };
    struct Emitter {
        u8 pad0[0x48];
        f32 mAirResist;
        u8 pad1[0xf0 - 0x4c];
        ParticleCB* mParticleCallback;
    };
    struct WorkData {
        Emitter* mEmitter;
        Res* mResource;
        u8 pad[0x12c - 0x8];
        JGeometry::TVec3f mPublicScale;
        JGeometry::TVec3f mGlobalPos;
    };
    struct Particle {
        JGeometry::TVec3f mPosition;
        JGeometry::TVec3f mLocalPosition;
        JGeometry::TVec3f mOffsetPosition;
        JGeometry::TVec3f mVelocity;
        JGeometry::TVec3f mVelType1;
        JGeometry::TVec3f mVelType0;
        JGeometry::TVec3f mVelType2;
        JGeometry::TVec3f mBaseAxis;
        f32 mParticleScaleX;
        f32 mParticleScaleY;
        f32 mScaleOut;
        f32 mAlphaWaveRandom;
        f32 mMoment;
        f32 mDrag;
        u32 unk78;
        u32 mFlags;
        s16 mAge;
        s16 mLifeTime;
        f32 mTime;
        u16 mRotateAngle;
        s16 mRotateSpeed;

        inline bool calc_c(WorkData* work) {
            if (++mAge >= mLifeTime) {
                return true;
            }

            mTime = (f32)mAge / (f32)mLifeTime;

            if (mAge != 0) {
                if (mFlags & 0x20) {
                    mOffsetPosition.set(work->mGlobalPos);
                }
                mVelType1.y -= work->mResource->pCsp->mData->mGravity;
                mVelType2.zero();
                if (!(mFlags & 0x40)) {
                    fn_80127A4C((u8*)work->mResource, work, this);
                }
                mVelType2.add(mVelType0);
                mVelType1.scale(work->mEmitter->mAirResist);
                f32 vel = mMoment * mDrag;
                mVelocity.set(
                    vel * (mVelType1.x + mVelType2.x),
                    vel * (mVelType1.y + mVelType2.y),
                    vel * (mVelType1.z + mVelType2.z));
            }

            if (work->mEmitter->mParticleCallback != nullptr) {
                work->mEmitter->mParticleCallback->execute(work->mEmitter, this);
            }

            if (mFlags & 2) {
                return true;
            }

            fn_801279D0((u8*)work->mResource, work, this);
            mRotateAngle += mRotateSpeed;
            mLocalPosition.add(mVelocity);
            mPosition.set(
                mOffsetPosition.x + mLocalPosition.x * work->mPublicScale.x,
                mOffsetPosition.y + mLocalPosition.y * work->mPublicScale.y,
                mOffsetPosition.z + mLocalPosition.z * work->mPublicScale.z);
            return false;
        }
    };

    return ((Particle*)selfPtr)->calc_c((WorkData*)workPtr);
}
#pragma pop

extern "C" bool fn_801321E4(void* param_1, void* param_2) {
    u8* t = *(u8**)((u8*)param_2 + 4);
    u8* obj = **(u8***)(t + 0x24);
    s32 n = *(s16*)((u8*)param_1 + 0x82) - 1;
    s32 q = (s32)((f32)n * *(f32*)(obj + 0x3c));
    s32 a = *(s16*)((u8*)param_1 + 0x80) - q;
    if (a >= 0) {
        s32 d = obj[0x44] + 1;
        if (a == (a / d) * d) {
            return true;
        }
    }
    return false;
}

extern "C" f32 fn_80132264(void* param_1, u8* param_2) {
    f32 v = lbl_80301788 * *(f32*)((u8*)param_1 + 0x60);
    return v * *(f32*)(*(u8**)(*(u8**)(param_2 + 0xe4) + 0x20) + 0x144);
}

extern "C" f32 fn_80132284(void* param_1, u8* param_2) {
    f32 v = lbl_80301788 * *(f32*)((u8*)param_1 + 0x64);
    return v * *(f32*)(*(u8**)(*(u8**)(param_2 + 0xe4) + 0x20) + 0x148);
}

extern "C" f32 fn_801C6988(const Vec* v);
#pragma push
#pragma fp_contract off
extern "C" void fn_801322A4(const Vec* dir, Mtx mtx) {
    JGeometry::TVec3f axis(dir->y, -dir->x, 0.0f);
    f32 sn = fn_801C6988(&axis);
    if (sn <= JGeometry::TUtilf::epsilon()) {
        axis.zero();
    } else {
        axis.div(sn);
    }
    f32 x = axis.x;
    f32 y = axis.y;
    f32 cs = dir->z;
    f32 xx = x * x;
    f32 yy = y * y;
    f32 xs = x * sn;
    f32 ys = y * sn;
    f32 xy = (1.0f - cs) * (x * y);
    mtx[0][0] = xx + cs * (1.0f - xx);
    mtx[0][1] = xy;
    mtx[0][2] = -ys;
    mtx[0][3] = 0.0f;
    mtx[1][0] = xy;
    mtx[1][1] = yy + cs * (1.0f - yy);
    mtx[1][2] = xs;
    mtx[1][3] = 0.0f;
    mtx[2][0] = ys;
    mtx[2][1] = -xs;
    mtx[2][2] = cs;
    mtx[2][3] = 0.0f;
}
#pragma pop
extern "C" void fn_801323DC(u32 param_1, u32 param_2, f32* param_3) {
    f32* a = lbl_802F0BC0[(param_1 >> 5) & 0x7FF];
    f32* b = lbl_802F0BC0[(param_2 >> 5) & 0x7FF];
    f32 zero = lbl_80301794;
    f32 sA = a[0];
    f32 cA = a[1];
    f32 sB = b[0];
    f32 cB = b[1];
    param_3[0] = cA * cB;
    param_3[1] = -sB;
    param_3[2] = sA * cB;
    param_3[4] = cA * sB;
    param_3[5] = cB;
    param_3[6] = sA * sB;
    param_3[8] = -sA;
    param_3[10] = cA;
    param_3[11] = zero;
    param_3[9] = zero;
    param_3[7] = zero;
    param_3[3] = zero;
}

extern "C" void fn_80132450(s16 a, s16 b, s16 c, void* out) {
    f32* m = (f32*)out;
    f32 sy = lbl_802F0BC0[(u16)b >> 3][0];
    f32 cy = lbl_802F0BC0[(u16)b >> 3][1];
    f32 sz = lbl_802F0BC0[(u16)c >> 3][0];
    f32 cz = lbl_802F0BC0[(u16)c >> 3][1];
    f32 sx = lbl_802F0BC0[(u16)a >> 3][0];
    f32 cx = lbl_802F0BC0[(u16)a >> 3][1];
    m[0] = cy * cz;
    m[4] = cy * sz;
    m[8] = -sy;
    m[9] = sx * cy;
    m[10] = cx * cy;
    m[1] = sx * cz * sy - cx * sz;
    m[6] = cx * sz * sy - sx * cz;
    m[2] = sx * sz + cx * cz * sy;
    m[5] = cx * cz + sx * sz * sy;
    m[11] = lbl_80301794;
    m[7] = lbl_80301794;
    m[3] = lbl_80301794;
}

extern "C" void fn_80132524(f32 m[][4], f32 rot[][4], f32* scale, f32* pos);
extern "C" void fn_801324FC(void* a, void* b, void* c) {
    struct Vec3f buf;
    fn_80132524((f32 (*)[4])a, (f32 (*)[4])b, (f32*)&buf, (f32*)c);
}

extern "C" f32 fn_801C6988(const Vec*);
extern "C" void fn_801C5D48(f32 (*)[4]);
extern "C" void fn_80132524(f32 m[][4], f32 rot[][4], f32* scale, f32* pos) {
    JGeometry::TVec3f v;
    v.set(m[0][0], m[1][0], m[2][0]);
    scale[0] = fn_801C6988(&v);
    v.set(m[0][1], m[1][1], m[2][1]);
    scale[1] = fn_801C6988(&v);
    v.set(m[0][2], m[1][2], m[2][2]);
    scale[2] = fn_801C6988(&v);
    fn_801C5D48(rot);
    if (0.0f != scale[0]) {
        f32 inv = 1.0f / scale[0];
        f32 x = m[0][0] * inv;
        f32 y = m[1][0] * inv;
        f32 z = m[2][0] * inv;
        rot[0][0] = x;
        rot[1][0] = y;
        rot[2][0] = z;
    }
    if (0.0f != scale[1]) {
        f32 inv = 1.0f / scale[1];
        f32 x = m[0][1] * inv;
        f32 y = m[1][1] * inv;
        f32 z = m[2][1] * inv;
        rot[0][1] = x;
        rot[1][1] = y;
        rot[2][1] = z;
    }
    if (0.0f != scale[2]) {
        f32 inv = 1.0f / scale[2];
        f32 x = m[0][2] * inv;
        f32 y = m[1][2] * inv;
        f32 z = m[2][2] * inv;
        rot[0][2] = x;
        rot[1][2] = y;
        rot[2][2] = z;
    }
    pos[0] = m[0][3];
    pos[1] = m[1][3];
    pos[2] = m[2][3];
}

extern "C" f32 fn_801326B0(u16 arg0, void* arg1, f32 farg0) {
    f32* t = (f32*)arg1;
    s32 n;
    s32 mid;
    if (farg0 < t[0]) {
        return t[1];
    }
    n = arg0;
    if (t[(n - 1) * 4] <= farg0) {
        return t[(n - 1) * 4 + 1];
    }
    while (n > 1) {
        mid = n / 2;
        if (farg0 >= t[mid * 4]) {
            t += mid * 4;
            n -= mid;
        } else {
            n = mid;
        }
    }
    f32 d = farg0 - t[0];
    f32 u = d / (t[4] - t[0]);
    f32 uu = u * u;
    f32 v = uu - u;
    f32 w = ((u + u) * v) - uu;
    f32 a = (t[1] - t[5]) * w + t[1];
    return a - d * ((u * t[3]) - ((t[6] * v) + ((t[3] * v) + t[3])));
}

extern "C" void* fn_80132778(void* param_1, s16 param_2) {
    if (param_1 != nullptr) {
        *(void**)param_1 = (void*)lbl_802911E4;
        fn_801328F8(param_1, 0);
        if (param_2 > 0) {
            fn_8015AB1C(param_1);
        }
    }
    return param_1;
}

extern "C" u32 fn_801327D8(void) {
    return 3;
}

extern "C" BOOL fn_801327E0(void) {
    return TRUE;
}

extern "C" void fn_801327E8(void) {
}

extern "C" float lbl_803017A0;
extern "C" float fn_801327EC(void) {
    return lbl_803017A0;
}

extern "C" void fn_801327F4(void) {
}

extern f32 lbl_802FEAB4;
extern "C" f32 fn_801327F8(void) {
    f32 temp = lbl_802FEAB4;
    return temp;
}

extern "C" void fn_80132804(void) {
}

extern "C" float lbl_803017A0;
extern "C" float fn_80132808(void) {
    return lbl_803017A0;
}

extern "C" void fn_80132810(void) {
}

extern "C" float fn_80132814(void) {
    return lbl_803017A0;
}

extern "C" void fn_8013281C(void) {
}

extern "C" void fn_80132820(void)
{
    return;
}

extern "C" void fn_80132824(void)
{
    return;
}

extern "C" BOOL fn_80132828(void)
{
    return TRUE;
}

extern "C" void fn_80132830(void)
{
    return;
}

extern "C" void fn_80132834(void) {
}

extern "C" void fn_80132838(void) {
}

extern "C" void fn_8013283C(void) {
}

extern "C" void fn_80132840(void) {
}

extern "C" void fn_80132844(void) {
}

extern "C" void fn_80132848(void) {
}

extern "C" float fn_8013284C(void) {
    return lbl_803017A0;
}

extern "C" void fn_80132854(void) {
}

extern char lbl_802912A4[];
extern "C" void* fn_80132858(void* param_1, s16 param_2) {
    if (param_1 != nullptr) {
        *(void**)param_1 = (void*)lbl_802912A4;
        fn_801328F8(param_1, 0);
        if (param_2 > 0) {
            fn_8015AB1C(param_1);
        }
    }
    return param_1;
}

extern "C" int fn_801328B8(void) {
    return 5;
}

extern "C" BOOL fn_801328C0(void)
{
	return TRUE;
}

extern "C" void fn_801328C8(void) {
}

extern void* lbl_803017A8;
extern "C" void* fn_801328CC(void)
{
	return lbl_803017A8;
}

extern "C" void fn_801328D4(void) {
}

extern "C" void fn_801328D8(void) {
}

extern "C" void fn_801328DC(void)
{
}

extern "C" void fn_801328E0(void)
{
}

extern "C" void fn_801328E4(void) {
}

extern "C" void fn_801328E8(void) {
}

extern "C" void fn_801328EC(void) {
}

extern "C" void fn_801328F0(void) {
}

extern "C" void fn_801328F4(void) {
}

extern void* lbl_80291320[];
extern "C" void* fn_801328F8(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80291320;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" int fn_80132940()
{
	return 0;
}

extern "C" void fn_80132948(void) {
}

extern "C" int fn_8013294C()
{
	return 0;
}

extern "C" void fn_80132954(void) {
}

extern "C" int fn_80132958()
{
	return 0;
}

extern "C" void fn_80132960(void) {
}

extern "C" void fn_80132964(void) {
}

extern "C" void fn_80132968(void)
{
}

extern "C" void fn_8013296C(void)
{
}

extern "C" int fn_80132970(void)
{
	return -1;
}

extern "C" int fn_80132978(void* param_1, void* param_2, f32* param_3) {
    f32 val = lbl_803017B0;
    param_3[0] = val;
    param_3[1] = val;
    param_3[2] = val;
    param_3[3] = val;
    param_3[4] = val;
    param_3[5] = val;
    param_3[6] = val;
    param_3[7] = val;
    param_3[8] = val;
    param_3[9] = val;
    param_3[10] = val;
    param_3[11] = val;
    return 0;
}

extern char lbl_8029138C[];
extern "C" void fn_8013AB60(void* self);
extern "C" void fn_80139830(void* self);
extern "C" void fn_80132B3C(void* self, f32 f, void* table);
extern "C" void fn_80132BBC(void* self, f32 f, void* table);
extern f32 lbl_803017B8;
extern char lbl_802914AC[];
extern char lbl_80201E40[];
extern float lbl_803017B8;
extern f32 lbl_803017B8;
extern "C" char lbl_8029138C[];
#pragma dont_inline on
extern "C" void* fn_801329B4(void* param_1, s16 param_2) {
    if (param_1 != nullptr) {
        *(void**)param_1 = (void*)lbl_8029138C;
        fn_801328F8(param_1, 0);
        if (param_2 > 0) {
            fn_8015AB1C(param_1);
        }
    }
    return param_1;
}
#pragma dont_inline reset
extern "C" BOOL fn_80132A14(void)
{
    return TRUE;
}

extern "C" BOOL fn_80132A1C(void)
{
    return TRUE;
}

extern "C" int fn_80132A24(void)
{
    return 0;
}

extern "C" void fn_80132A2C(void)
{
}

extern "C" int fn_80132A30()
{
	return 0;
}

extern "C" void fn_80132A38(void) {
}

extern "C" void* fn_80132A3C(void* param_1) {
    void* local[3];
    fn_8013AB60(param_1);
    *(void**)param_1 = (void*)lbl_802914AC;
    fn_80139830((u8*)param_1 + 0x60);
    *((u8*)param_1 + 0x74) = 0;
    *((u8*)param_1 + 0x75) = 0;
    f32 f = lbl_803017B8;
    local[0] = ((void**)lbl_80201E40)[0];
    local[1] = ((void**)lbl_80201E40)[1];
    local[2] = ((void**)lbl_80201E40)[2];
    fn_80132B3C(param_1, f, local);
    fn_80132BBC(param_1, lbl_803017B8, local);
    return param_1;
}

extern "C" void fn_80139860(u8* p, s16 del);
extern "C" void fn_8013AC50(void* p, s16 v);
extern "C" void* fn_80132ACC(void* p, s16 param_2) {
    if (p != nullptr) {
        *(void**)p = lbl_802914AC;
        fn_80139860((u8*)p + 0x60, -1);
        fn_8013AC50(p, 0);
        if (param_2 > 0) {
            fn_8015AB1C(p);
        }
    }
    return p;
}

extern "C" void fn_801C5F6C(void* dst, s32 axis, f32 v);
extern "C" void fn_801C61E0(void* tmp, void* dst, f32 x, f32 y, f32 z);
extern f32 lbl_803017BC;
extern "C" void fn_80132B3C(void* self, f32 f, void* table) {
    u8 tmp[0x30];
    f32* v = (f32*)table;
    *(f32*)((u8*)self + 0x78) = v[0];
    *(f32*)((u8*)self + 0x7c) = v[1];
    *(f32*)((u8*)self + 0x80) = v[2];
    *(f32*)((u8*)self + 0x90) = f;
    fn_801C5F6C(tmp, 0x79, lbl_803017BC * f);
    fn_801C61E0(tmp, (u8*)self + 0x98, v[0], v[1], v[2]);
}

extern void* lbl_8020597C[];
extern "C" void* fn_80132C50(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8020597C;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void fn_80167A18(void* a, void* b, void* c, void* d);
extern "C" void fn_80132D1C(u32 p, u32 q) {
    u32 arr[6];
    u32 v = p + 8;
    arr[1] = v;
    arr[0] = v;
    arr[5] = v;
    arr[4] = v;
    arr[3] = v;
    fn_80167A18(&arr[2], (void*)(p + 4), &arr[3], (void*)(q + 4));
}

extern "C" u8* fn_80132E20(u8* p, u8* a) {
    fn_8013AF98(p, a);
    *(void**)p = lbl_80291450;
    fn_80139DEC(p + 8, a + 0x60);
    return p;
}

extern "C" int fn_801E3C54(void*, const void*, int);
extern "C" void fn_80139E0C(void*, int);
extern "C" void fn_8013AFB8(void*, int);
extern "C" void* fn_80132E74(void* p, s16 param_2) {
    if (p != nullptr) {
        *(void**)p = lbl_80291450;
        fn_80139E0C((u8*)p + 8, -1);
        fn_8013AFB8(p, 0);
        if (param_2 > 0) {
            fn_8015AB1C(p);
        }
    }
    return p;
}

extern char lbl_803017C0[];
extern char lbl_803017C0[8];
extern "C" BOOL fn_80132EE4(void* p, u8** q) {
    u8* d = *q + 0x10;
    if (fn_801E3C54(d, lbl_803017C0, 8) != 0) return FALSE;
    u16 n = *(u16*)(d + 0xe);
    if (n < 2) return FALSE;
    return n <= 4;
}

extern "C" void fn_80132FA0(u8* p, u8** q, u32 flags);
extern "C" void fn_8013B140(void);
extern "C" void fn_80132F5C(u8* param_1, u8** param_2, u32 param_3) {
    s32* obj = (s32*)param_2[0];
    if (obj[1] == 0x4a465642) {
        fn_80132FA0(param_1, param_2, param_3);
    } else {
        fn_8013B140();
    }
}

extern "C" void fn_801678C8(void*, void*, u32);
extern "C" void fn_80132FA0(u8* p, u8** q, u32 flags) {
    u8* data = *q + 8;
    u32 f = flags & 0xf;
    if (flags & 0x10) f |= 0x10;
    if (flags & 0x20) f |= 0x20;
    if (flags & 0x40) f |= 0x40;
    u8* local = data;
    fn_801678C8(p + 8, &local, f);
}

extern "C" double fn_801E98A8(double);
extern "C" double fn_801E9E10(double);
#pragma push
#pragma fp_contract off
extern "C" void fn_80133000(Mtx dst, const Vec& scale, const Vec& rot, const Vec& trans) {
    Mtx scaleMtx;
    fn_801C622C(scaleMtx, scale.x, scale.y, scale.z);
    Mtx tmpMtx;
    Mtx rotMtx;

    f32 y, cy, z, cz, cx, sx, sy, rx, ry, rz, sz;
    z = rot.z;
    y = rot.y;
    rx = 0.017453292519943295f * rot.x;
    cx = (f32)fn_801E98A8(rx);
    sx = (f32)fn_801E9E10(rx);
    ry = 0.017453292519943295f * y;
    cy = (f32)fn_801E98A8(ry);
    sy = (f32)fn_801E9E10(ry);
    rz = 0.017453292519943295f * z;
    cz = (f32)fn_801E98A8(rz);
    sz = (f32)fn_801E9E10(rz);

    f32 sx_sz, sx_cz, cx_sz, cx_cz;
    cx_cz = cx * cz;
    sx_cz = sx * cz;
    cx_sz = cx * sz;
    sx_sz = sx * sz;

    rotMtx[0][0] = cy * cz;
    rotMtx[1][0] = cy * sz;
    rotMtx[2][0] = -sy;
    rotMtx[2][1] = sx * cy;
    rotMtx[2][2] = cx * cy;
    rotMtx[0][1] = sx_cz * sy - cx_sz;
    rotMtx[0][2] = sx_sz + cx_cz * sy;
    rotMtx[1][1] = cx_cz + sx_sz * sy;
    rotMtx[1][2] = cx_sz * sy - sx_cz;
    rotMtx[0][3] = 0.0f;
    rotMtx[1][3] = 0.0f;
    rotMtx[2][3] = 0.0f;

    fn_801C5DA8(rotMtx, scaleMtx, tmpMtx);
    fn_801C61E0(tmpMtx, dst, trans.x, trans.y, trans.z);
}

extern "C" f64 fn_801E9F80(f64, f64);
extern "C" f64 fn_801E9F60(f64);
#pragma opt_common_subs off
extern "C" void fn_801331C0(Vec& scale, Vec& rot, Vec& trans, const Mtx m) {
    extern f32 lbl_802FEAB8[];
    extern f32 lbl_803017E0, lbl_803017CC;
    extern f64 lbl_803017D0, lbl_803017D8;
    extern f64 lbl_803017E8, lbl_803017F0, lbl_803017F8;
    JGeometry::TVec3f x(m[0][0], m[1][0], m[2][0]);
    scale.x = fn_801C6988(&x);
    JGeometry::TVec3f y(m[0][1], m[1][1], m[2][1]);
    scale.y = fn_801C6988(&y);
    JGeometry::TVec3f z(m[0][2], m[1][2], m[2][2]);
    scale.z = fn_801C6988(&z);
    trans.x = m[0][3];
    trans.y = m[1][3];
    trans.z = m[2][3];

    register f64 rx, ry, rz;
    f64 sx = lbl_803017D0, sy = lbl_803017D0, sz = lbl_803017D0;
    if (lbl_803017CC != scale.x) sx = lbl_803017D8 / scale.x;
    if (lbl_803017CC != scale.y) sy = lbl_803017D8 / scale.y;
    if (lbl_803017CC != scale.z) sz = lbl_803017D8 / scale.z;
    f64 e = m[2][0] * sx;
    f64 g = m[2][2] * sz;
    f64 f = m[2][1] * sy;
    f64 d = m[1][1] * sy;
    f64 c = m[1][0] * sx;
    f64 b = m[0][1] * sy;
    f64 a = m[0][0] * sx;
    f32 eps = lbl_803017E0 * lbl_802FEAB8[0];

    if (e - lbl_803017D8 >= -eps) {
        rx = fn_801E9F80(-b, d);
        ry = lbl_803017E8;
        rz = lbl_803017D0;
    } else if (lbl_803017D8 + e <= eps) {
        rx = fn_801E9F80(b, d);
        ry = lbl_803017F0;
        rz = lbl_803017D0;
    } else {
        rx = fn_801E9F80(f, g);
        rz = fn_801E9F80(c, a);
        ry = fn_801E9F60(-e);
    }
    rx *= lbl_803017F8;
    ry *= lbl_803017F8;
    rz *= lbl_803017F8;
    ((JGeometry::TVec3f&)rot).set(rx, ry, rz);
}
#pragma opt_common_subs reset
extern void* lbl_80292694[];
extern "C" void* fn_80133414(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80292694;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void fn_8013345C(f32* p)
{
    p[0] = p[3];
    ((s32*)p)[2] = 0;
}

extern "C" void fn_80133470(u8* p, f64 t) {
    *(f32*)p = *(f32*)(p + 0xc) * ((f64)*(u32*)(p + 4) * t);
}

extern "C" void fn_801334AC(Unk801334AC* p, f32 scale) {
    p->val = p->obj->vf5((f64)p->count * scale);
}

extern void* lbl_80292684[];
extern "C" void* fn_80133510(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80292684;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_80292694;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void fn_8013356C(void) {}

extern "C" void fn_80133570(void) {}

extern "C" void fn_80133574(void) {}

extern "C" void fn_80133578(void) {}

extern "C" void fn_8013357C(void) {}

extern "C" void fn_80133580(void) {}

extern "C" void fn_801338F8(u8* p, void* unused, int i);
extern "C" void fn_80133910(u8* p, void* unused, int i, f32* v);
extern "C" void fn_8013393C(u8* p, void* unused, int i, f32* v);
extern "C" void fn_80133968(u8* p, u8* q, int i, void* a, void* b);
extern "C" void fn_801339D8(u8* p, u8* q, int i, void** a);
typedef void (*DispatchFn)(void*, void*, int, void*, void*);
extern "C" void fn_80133584(void* a, void* b, int c, unsigned int type, void* d, void* e) {
    DispatchFn fn;
    switch (type) {
    case 1: fn = (DispatchFn)fn_801338F8; break;
    case 2: fn = (DispatchFn)fn_80133910; break;
    case 3: fn = (DispatchFn)fn_8013393C; break;
    case 16: fn = (DispatchFn)fn_80133968; break;
    case 18: fn = (DispatchFn)fn_801339D8; break;
    default: return;
    }
    fn(a, b, c, d, e);
}

// Sets several variables, listed in indices, from consecutive values of the same type (see fn_80133584).
inline void fn_80133584_n(void* a, void* b, const u32* indices, u32 num, unsigned int type, void* d, void* e) {
    const u32* end;
    const u32* p;
    u32 size;
    u8* content = (u8*)d;
    DispatchFn fn;
    switch (type) {
    case 1: fn = (DispatchFn)fn_801338F8; size = 0; break;
    case 2: fn = (DispatchFn)fn_80133910; size = 4; break;
    case 3: fn = (DispatchFn)fn_8013393C; size = 4; break;
    case 18: fn = (DispatchFn)fn_801339D8; size = 4; break;
    default: return;
    }
    p = indices;
    end = indices + num;
    while (p != end) {
        fn(a, b, *p++, content, (void*)size);
        content += size;
    }
}

extern "C" const u32 lbl_80201E74[];
extern "C" const u32 lbl_80201E80[];

extern "C" void fn_80133624(u8* self, int* idx, f32* vals) {
    int i0 = idx[0];
    int i1 = idx[1];
    int i2 = idx[2];
    u8* e;
    e = *(u8**)(self + 4) + i0 * 0x14;
    *(void**)(e + 8) = (void*)fn_8013345C;
    *(u32*)(e + 4) = 0;
    *(f32*)(e + 0xC) = vals[0];
    e = *(u8**)(self + 4) + i1 * 0x14;
    *(void**)(e + 8) = (void*)fn_8013345C;
    *(u32*)(e + 4) = 0;
    *(f32*)(e + 0xC) = vals[1];
    e = *(u8**)(self + 4) + i2 * 0x14;
    *(void**)(e + 8) = (void*)fn_8013345C;
    *(u32*)(e + 4) = 0;
    *(f32*)(e + 0xC) = vals[2];
}

extern "C" void fn_80133694(int param_1, f32* param_2, int* param_3) {
    int i1 = param_3[1];
    char* base = *(char**)(param_1 + 4);
    int i2 = param_3[2];
    param_2[0] = *(f32*)(base + param_3[0] * 0x14);
    param_2[1] = *(f32*)(base + i1 * 0x14);
    param_2[2] = *(f32*)(base + i2 * 0x14);
}

extern "C" void fn_801336CC(u8* self, s32* idx, u8* vals) {
    u8 v3 = vals[3];
    u8 v2 = vals[2];
    u8 v1 = vals[1];
    u8 v0 = vals[0];
    fn_80133624_set(self, idx[0], (f32)v0);
    fn_80133624_set(self, idx[1], (f32)v1);
    fn_80133624_set(self, idx[2], (f32)v2);
    fn_80133624_set(self, idx[3], (f32)v3);
}

extern "C" void fn_801337AC(u8* p, u8* out, const u32* indices) {
    struct Channel {
        static inline int clamp(f32 value) {
            extern f32 lbl_80301808, lbl_8030180C;
            if (value <= lbl_80301808) return 0;
            if (value >= lbl_8030180C) return 255;
            return (int)value;
        }
    };
    out[0] = Channel::clamp((*(f32**)(p + 4))[indices[0] * 5]);
    out[1] = Channel::clamp((*(f32**)(p + 4))[indices[1] * 5]);
    out[2] = Channel::clamp((*(f32**)(p + 4))[indices[2] * 5]);
    out[3] = Channel::clamp((*(f32**)(p + 4))[indices[3] * 5]);
}

extern "C" void fn_801338F8(u8* p, void* unused, int i) {
    *(u32*)(*(u8**)(p + 4) + i * 0x14 + 8) = 0;
}

extern "C" void fn_80133910(u8* p, void* unused, int i, f32* v) {
    f32 f = *v;
    u8* e = *(u8**)(p + 4) + i * 0x14;
    *(void**)(e + 8) = (void*)fn_8013345C;
    *(u32*)(e + 4) = 0;
    *(f32*)(e + 0xc) = f;
}

extern "C" void fn_80133470(u8* p, f64 t);
extern "C" void fn_8013393C(u8* p, void* unused, int i, f32* v) {
    f32 f = *v;
    u8* e = *(u8**)(p + 4) + i * 0x14;
    *(void**)(e + 8) = (void*)fn_80133470;
    *(u32*)(e + 4) = 0;
    *(f32*)(e + 0xc) = f;
}

extern "C" void fn_80133968(u8* p, u8* q, int i, void* a, void* b) {
    u8* e = *(u8**)(p + 4) + i * 0x14;
    u8* r = (u8*)fn_80139950(*(u8**)(q + 0x14) + 0x60, a, b);
    u32 v;
    if (r == 0) {
        v = 0;
    } else {
        v = *(u32*)(r + 0x14);
    }
    *(void**)(e + 8) = (void*)fn_801334AC;
    *(u32*)(e + 4) = 0;
    *(u32*)(e + 0xc) = v;
}

extern "C" void* fn_801399E4(void*, void*);
extern "C" void fn_801339D8(u8* p, u8* q, int i, void** a) {
    u8* e = *(u8**)(p + 4) + i * 0x14;
    u8* r = (u8*)fn_801399E4(*(u8**)(q + 0x14) + 0x60, *a);
    u32 v;
    if (r == 0) {
        v = 0;
    } else {
        v = *(u32*)(r + 0x14);
    }
    *(void**)(e + 8) = (void*)fn_801334AC;
    *(u32*)(e + 4) = 0;
    *(u32*)(e + 0xc) = v;
}

extern "C" void fn_80133A44(u8* p) {
    Unk80133A44Listener* obj = *(Unk80133A44Listener**)(p + 0x34);
    if (obj != 0) {
        obj->vf4(p);
    }
}

extern "C" void fn_80133A80(u8* p) {
    Unk80133A44Listener* obj = *(Unk80133A44Listener**)(p + 0x34);
    if (obj != 0) {
        obj->vf5(p);
    }
}

#pragma use_lmw_stmw off
extern "C" void fn_80133ABC(void* param_1, u32 param_2)
{
    Unk80133ABCMgr* arr = *(Unk80133ABCMgr**)((u8*)param_1 + 0x34);
    if (arr != 0) {
        Unk80133ABCItem* end;
        Unk80133ABCItem* cur;
        Unk80133ABCItem* e;
        f64 f;
        e = arr->m4;
        end = (Unk80133ABCItem*)((u8*)e + arr->m8 * 0x14);
        f = *(f64*)(*(u8**)((u8*)param_1 + 0x14) + 0x58);
        while (e != end) {
            s32 v = e->m4;
            cur = e;
            e = (Unk80133ABCItem*)((u8*)e + 0x14);
            if ((u32)(-1 - v) <= param_2) {
                cur->m4 = -1;
            } else {
                cur->m4 = v + param_2;
            }
            if (cur->m8 != 0) {
                cur->m8(cur, f);
                cur->m10->vf0(arr, cur->m0);
            }
        }
        arr->vf4(param_1, param_2);
    }
}
#pragma use_lmw_stmw reset
extern "C" void fn_80133BB0(int param_1, void* param_2, void* param_3, void* param_4, void* param_5) {
    int* obj = *(int**)(param_1 + 0x34);
    if (obj != 0) {
        int** vftbl = *(int***)obj;
        void (*method)(int, int, void*, void*, void*, void*) = (void (*)(int, int, void*, void*, void*, void*))vftbl[7];
        method(param_1, (int)obj, param_2, param_3, param_4, param_5);
    }
}

extern void* lbl_8029259C[];
extern void* lbl_8029260C[];
extern "C" void* fn_80133C0C(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8029259C;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8029260C;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" u8* fn_80133C68(u8* p, void* a, void* b) {
    fn_8013A57C();
    *(void***)(p + 8) = lbl_802925EC;
    *(void**)(p + 0x34) = b;
    *(void***)(p + 8) = lbl_80292558;
    return p;
}

extern void* lbl_80292500[];
extern void* lbl_8029260C[];
extern "C" void* fn_8013414C(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80292500;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8029260C;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

// How a paragraph gives the value of an adaptor's variable (JStudio).
enum AdaptorOperation_80134200 {
    ADAPTOR_OP_VOID = 1,
    ADAPTOR_OP_IMMEDIATE = 2,
    ADAPTOR_OP_TIME = 3,
    ADAPTOR_OP_FUNCTION_NAME = 0x10,
    ADAPTOR_OP_FUNCTION_INDEX = 0x12
};

// Sets one variable of an adaptor.
static inline void adaptor_setValue_80134200(void* adaptor, void* object, u32 id, u32 op, const void* content, u32 size) {
    DispatchFn fn;
    switch (op) {
    case ADAPTOR_OP_VOID: fn = (DispatchFn)fn_801338F8; break;
    case ADAPTOR_OP_IMMEDIATE: fn = (DispatchFn)fn_80133910; break;
    case ADAPTOR_OP_TIME: fn = (DispatchFn)fn_8013393C; break;
    case ADAPTOR_OP_FUNCTION_NAME: fn = (DispatchFn)fn_80133968; break;
    case ADAPTOR_OP_FUNCTION_INDEX: fn = (DispatchFn)fn_801339D8; break;
    default: return;
    }
    fn(adaptor, object, id, (void*)content, (void*)size);
}

// Sets several variables of an adaptor from consecutive values.
static inline void adaptor_setValues_80134200(void* adaptor, void* object, const u32* ids, u32 count, u32 op, const void* content, u32 size) {
    const u32* end;
    const u32* id;
    u32 stride;
    const u8* value = (const u8*)content;
    DispatchFn fn;
    switch (op) {
    case ADAPTOR_OP_VOID: fn = (DispatchFn)fn_801338F8; stride = 0; break;
    case ADAPTOR_OP_IMMEDIATE: fn = (DispatchFn)fn_80133910; stride = 4; break;
    case ADAPTOR_OP_TIME: fn = (DispatchFn)fn_8013393C; stride = 4; break;
    case ADAPTOR_OP_FUNCTION_INDEX: fn = (DispatchFn)fn_801339D8; stride = 4; break;
    default: return;
    }
    id = ids;
    end = ids + count;
    while (id != end) {
        fn(adaptor, object, *id++, (void*)value, (void*)stride);
        value += stride;
    }
}

extern "C" const u32 lbl_80201E74[3];
extern "C" const u32 lbl_80201E80[4];
extern "C" const u32 lbl_80201EA8[3];
extern "C" const u32 lbl_80201EB4[4];
extern "C" const u32 lbl_80301818[2];

extern void* lbl_802924B4[];
extern "C" u8* fn_801341A8(u8* p, void* a, void* b) {
    fn_8013A57C();
    *(void**)(p + 8) = &lbl_802925EC;
    *(void**)(p + 0x34) = b;
    *(void**)(p + 8) = &lbl_802924B4;
    return p;
}

#pragma use_lmw_stmw off
extern "C" void fn_80134200(u8* p, u32 code, const void* content, u32 size) {
    void* adaptor = *(void**)(p + 0x34);
    if (adaptor == 0) {
        return;
    }
    u32 count;
    const u32* ids;
    u32 id;
    u32 op = code & 0x1f;
    switch (code >> 5) {
    case 0x1d: id = 0; goto single;
    case 0x1e: id = 1; goto single;
    case 0x1f: id = 2; goto single;
    case 0x20: id = 3; goto single;
    case 0x21: ids = lbl_80201E74; count = 3; goto multiple;
    case 0x22: ids = lbl_80201E80; count = 4; goto multiple;
    default: return;
    }
    return;
single:
    adaptor_setValue_80134200(adaptor, p, id, op, content, size);
    return;
multiple:
    adaptor_setValues_80134200(adaptor, p, ids, count, op, content, size);
}
#pragma use_lmw_stmw reset
extern void* lbl_80292438[];
extern "C" void* fn_801343E4(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80292438;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8029260C;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern void* lbl_802923F0[];
extern "C" u8* fn_80134440(u8* p, void* a, void* b) {
    fn_8013A57C();
    *(void**)(p + 8) = &lbl_802925EC;
    *(void**)(p + 0x34) = b;
    *(void**)(p + 8) = &lbl_802923F0;
    return p;
}

extern void* lbl_80292398[];
extern "C" void* fn_80134898(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80292398;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8029260C;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern void* lbl_80292354[];
extern "C" u8* fn_801348F4(u8* p, void* a, void* b) {
    fn_8013A57C();
    *(void**)(p + 8) = &lbl_802925EC;
    *(void**)(p + 0x34) = b;
    *(void**)(p + 8) = &lbl_80292354;
    return p;
}

#pragma use_lmw_stmw off
extern "C" void fn_8013494C(u8* p, u32 code, const void* content, u32 size) {
    void* adaptor = *(void**)(p + 0x34);
    if (adaptor == 0) {
        return;
    }
    u32 count;
    const u32* ids;
    u32 id;
    u32 op = code & 0x1f;
    switch (code >> 5) {
    case 0x1d: id = 0; goto single;
    case 0x1e: id = 1; goto single;
    case 0x1f: id = 2; goto single;
    case 0x20: id = 3; goto single;
    case 0x2b: id = 4; goto single;
    case 0x2c: id = 5; goto single;
    case 0x21: ids = lbl_80201EA8; count = 3; goto multiple;
    case 0x22: ids = lbl_80201EB4; count = 4; goto multiple;
    case 0x2d: ids = lbl_80301818; count = 2; goto multiple;
    default: return;
    }
    return;
single:
    adaptor_setValue_80134200(adaptor, p, id, op, content, size);
    return;
multiple:
    adaptor_setValues_80134200(adaptor, p, ids, count, op, content, size);
}
#pragma use_lmw_stmw reset
extern void* lbl_802922F4[];
extern "C" void* fn_80134B3C(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_802922F4;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8029260C;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern void* lbl_802922B0[];
extern "C" u8* fn_80134B98(u8* p, void* a, void* b) {
    fn_8013A57C();
    *(void**)(p + 8) = &lbl_802925EC;
    *(void**)(p + 0x34) = b;
    *(void**)(p + 8) = &lbl_802922B0;
    return p;
}

extern u32 lbl_80201E50[];
extern u32 lbl_80301820[2];
extern NaviStudioValueOutput lbl_802C6604[];
extern NaviStudioValueOutput lbl_802FF378;
#pragma opt_propagation off
#pragma use_lmw_stmw off
extern "C" void fn_80134BF0(NaviStudioObject* p, u32 code, const void* content, u32 size) {
    typedef void (NaviStudioAdaptor::*Handler)(u32, const void*, u32);
    extern Handler lbl_80291A78;
    extern Handler lbl_80291A84;
    const u32* base = lbl_80201E50;
    NaviStudioAdaptor* adaptor = p->adaptor;
    if (!adaptor) return;
    u32 count;
    const u32* ids;
    u32 id;
    NaviStudioValueOutput* output;
    u32 op = code & 31;
    extern void* lbl_802026C0[];
    Handler handler = *(Handler*)&lbl_802026C0;
    switch (code >> 5) {
    case 54: handler = lbl_80291A78; output = lbl_802C6604; goto special;
    case 55: handler = lbl_80291A84; goto direct;
    case 29: id = 0; goto single;
    case 30: id = 1; goto single;
    case 31: id = 2; goto single;
    case 32: id = 3; goto single;
    case 21: id = 4; goto single;
    case 22: id = 5; goto single;
    case 23: id = 6; goto single;
    case 25: id = 7; goto single;
    case 26: id = 8; goto single;
    case 27: id = 9; goto single;
    case 35: id = 10; goto single;
    case 36: id = 11; goto single;
    case 33: ids = base + 29; count = 3; goto multiple;
    case 34: ids = base + 32; count = 4; goto multiple;
    case 24: ids = base + 36; count = 3; goto multiple;
    case 28: ids = base + 39; count = 3; goto multiple;
    case 37: ids = lbl_80301820; count = 2; goto multiple;
    default: return;
    }
special:
    switch (op) {
    case 16: case 17: case 18: {
        adaptor_setValue_80134200(adaptor, p, 12, op, content, size);
        NaviStudioVariableValue* values = adaptor->values;
        values[12].output = output ? output : &lbl_802FF378;
        return;
    }
    default:
        (adaptor->*handler)(op, content, size);
        return;
    }
single:
    adaptor_setValue_80134200(adaptor, p, id, op, content, size);
    return;
multiple:
    adaptor_setValues_80134200(adaptor, p, ids, count, op, content, size);
    return;
direct:
    (adaptor->*handler)(op, content, size);
}
#pragma use_lmw_stmw reset
#pragma opt_propagation reset

extern void* lbl_80292070[];
struct fn_80135858_Obj {
    virtual void Release(int);
    virtual void fn_0C(int);
    virtual void fn_10(int);
    virtual void fn_14(int);
};
extern void* lbl_802026C0[];
extern void* lbl_80291BB4;
extern "C" void fn_8013A5EC(int ptr, int param);
extern "C" void fn_8013A57C(void);
extern "C" void fn_801E10DC(int ptr, uint param);
extern "C" int fn_80135858(int param_1, s16 param_2) {
    if (param_1 != 0) {
        *(void**)(param_1 + 0x8) = lbl_80292070;
        if (param_1 != 0) {
            *(void**)(param_1 + 0x8) = lbl_802925EC;
            fn_80135858_Obj* obj = *(fn_80135858_Obj**)(param_1 + 0x34);
            if (obj != 0) {
                obj->Release(1);
            }
            fn_8013A5EC(param_1, 0);
        }
        if (param_2 > 0) {
            fn_8015AB1C((void*)param_1);
        }
    }
    return param_1;
}

extern void* lbl_80292148[];
extern "C" int fn_801358EC(int param_1, s16 param_2) {
    if (param_1 != 0) {
        *(void**)(param_1 + 0x8) = lbl_80292148;
        if (param_1 != 0) {
            *(void**)(param_1 + 0x8) = lbl_802925EC;
            fn_80135858_Obj* obj = *(fn_80135858_Obj**)(param_1 + 0x34);
            if (obj != 0) {
                obj->Release(1);
            }
            fn_8013A5EC(param_1, 0);
        }
        if (param_2 > 0) {
            fn_8015AB1C((void*)param_1);
        }
    }
    return param_1;
}

extern void* lbl_8029220C[];
extern "C" int fn_80135980(int param_1, s16 param_2) {
    if (param_1 != 0) {
        *(void**)(param_1 + 0x8) = lbl_8029220C;
        if (param_1 != 0) {
            *(void**)(param_1 + 0x8) = lbl_802925EC;
            fn_80135858_Obj* obj = *(fn_80135858_Obj**)(param_1 + 0x34);
            if (obj != 0) {
                obj->Release(1);
            }
            fn_8013A5EC(param_1, 0);
        }
        if (param_2 > 0) {
            fn_8015AB1C((void*)param_1);
        }
    }
    return param_1;
}

extern "C" int fn_80135A14(int param_1, s16 param_2) {
    if (param_1 != 0) {
        *(void**)(param_1 + 0x8) = lbl_802922B0;
        if (param_1 != 0) {
            *(void**)(param_1 + 0x8) = lbl_802925EC;
            fn_80135858_Obj* obj = *(fn_80135858_Obj**)(param_1 + 0x34);
            if (obj != 0) {
                obj->Release(1);
            }
            fn_8013A5EC(param_1, 0);
        }
        if (param_2 > 0) {
            fn_8015AB1C((void*)param_1);
        }
    }
    return param_1;
}

extern "C" int fn_80135AA8(int param_1, s16 param_2) {
    if (param_1 != 0) {
        *(void**)(param_1 + 0x8) = lbl_80292354;
        if (param_1 != 0) {
            *(void**)(param_1 + 0x8) = lbl_802925EC;
            fn_80135858_Obj* obj = *(fn_80135858_Obj**)(param_1 + 0x34);
            if (obj != 0) {
                obj->Release(1);
            }
            fn_8013A5EC(param_1, 0);
        }
        if (param_2 > 0) {
            fn_8015AB1C((void*)param_1);
        }
    }
    return param_1;
}

extern "C" int fn_80135B3C(int param_1, s16 param_2) {
    if (param_1 != 0) {
        *(void**)(param_1 + 0x8) = lbl_802923F0;
        if (param_1 != 0) {
            *(void**)(param_1 + 0x8) = lbl_802925EC;
            fn_80135858_Obj* obj = *(fn_80135858_Obj**)(param_1 + 0x34);
            if (obj != 0) {
                obj->Release(1);
            }
            fn_8013A5EC(param_1, 0);
        }
        if (param_2 > 0) {
            fn_8015AB1C((void*)param_1);
        }
    }
    return param_1;
}

extern "C" int fn_80135BD0(int param_1, s16 param_2) {
    if (param_1 != 0) {
        *(void**)(param_1 + 0x8) = lbl_802924B4;
        if (param_1 != 0) {
            *(void**)(param_1 + 0x8) = lbl_802925EC;
            fn_80135858_Obj* obj = *(fn_80135858_Obj**)(param_1 + 0x34);
            if (obj != 0) {
                obj->Release(1);
            }
            fn_8013A5EC(param_1, 0);
        }
        if (param_2 > 0) {
            fn_8015AB1C((void*)param_1);
        }
    }
    return param_1;
}

extern "C" int fn_80135C64(int param_1, s16 param_2) {
    if (param_1 != 0) {
        *(void**)(param_1 + 0x8) = lbl_80292558;
        if (param_1 != 0) {
            *(void**)(param_1 + 0x8) = lbl_802925EC;
            fn_80135858_Obj* obj = *(fn_80135858_Obj**)(param_1 + 0x34);
            if (obj != 0) {
                obj->Release(1);
            }
            fn_8013A5EC(param_1, 0);
        }
        if (param_2 > 0) {
            fn_8015AB1C((void*)param_1);
        }
    }
    return param_1;
}

