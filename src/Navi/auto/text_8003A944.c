#include "types.h"
#include "JSystem/J2D/J2DPicture.h"
// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x8003a944-0x80041b7c (90 functions). split_file divides it into the game's real files.

extern "C" void fn_80041C88(f64* v, f32* out);
extern f64 lbl_802FFDE8;
extern void* lbl_802469E8[];
extern void* lbl_80246AF4[];
extern void* lbl_80246B28[];
extern void* lbl_80246ABC[];
extern void* lbl_80246A88[];
extern void* lbl_80246A20[];
extern void* lbl_80246A54[];
extern void* lbl_80299A8C[];
extern void* lbl_802BF110[];
extern s64 lbl_802FFEC8;
extern u8 lbl_802BF14C[];
extern u8 lbl_802BF4C4[];
extern f32 lbl_802FFDD0;
extern f32 lbl_802FFDD4;
extern f32 lbl_802FFE90;
extern f32 lbl_802FFEA0;
extern f32 lbl_802FFEA4;
extern f32 lbl_802FFEA8;
extern f32 lbl_802FFEAC;
extern f32 lbl_802FFEB0;
extern f32 lbl_802FFEB4;
extern s16 lbl_802FEFB4[3];
extern u8 lbl_802FEF6C[8];
extern u8 lbl_802FEF74[4];
extern f32 lbl_802FEE74;
extern f32 lbl_802FEE78;
extern "C" void fn_801E41AC(void* dst, void* src, ...);
extern "C" void fn_801E66C0(void* dst, void* src);
extern "C" void* fn_80160564(u32 tag, void* name, void* data);
extern void* lbl_802FECC8;
extern "C" void fn_8003AA34(u32* p);
struct VObj_8003A988 {
    virtual void m0(s32 a);
    virtual void m1();
    virtual void m2(s32 a);
};
struct VObj_800402B4 {
    virtual void m0();
    virtual void m1();
    virtual void m2(s16 a);
};
extern "C" void* fn_800F0D64(void* p);
extern u8 lbl_802BB0FC[];
extern u8 lbl_802B7CA0[];
extern s32 lbl_802FC158;
struct Vec3_8003C318 {
    f32 x, y, z;
};
extern u8 lbl_802BF188[];
extern s16 lbl_802FF04C;
extern "C" s32 fn_80041190(s32 arg);
extern "C" s32 fn_80040E90(s32 arg);
extern "C" s32 fn_80040F64(s32 arg);
extern f32 lbl_802FFED0;
extern s32 (*lbl_802FF05C)(s32);
extern s8 lbl_802FF060;
extern s16 lbl_802FF062;
extern s16 lbl_802FF064;
extern s16 lbl_802FF066;
extern s16 lbl_802FF068;
extern f32 lbl_802FF06C;
extern f32 lbl_802FF070;
extern f32 lbl_802FEF5C;
extern "C" void fn_80043FCC(void* a, void* b, void* c, void* d);
extern "C" void fn_80043518(void* a, void* b, void* c, void* d);
struct VObj_80041AC4 {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual void m6();
    virtual void m7();
    virtual void m8();
    virtual void m9();
    virtual void m10();
    virtual void m11();
    virtual void m12();
    virtual void m13();
    virtual void m14();
    virtual void m15();
    virtual void m16();
    virtual void m17();
    virtual void m18();
    virtual void m19();
    virtual void m20();
    virtual void m21();
    virtual void vf60(s32 a, void* b);
    virtual void m24();
    virtual void* vf68(s32 a);
};
struct VObj_80041740 {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual void m6();
    virtual void m7();
    virtual void m8();
    virtual void m9();
    virtual void* vf30();
    virtual void m11();
    virtual void m12();
    virtual void m13();
    virtual void m14();
    virtual void m15();
    virtual void m16();
    virtual void m17();
    virtual void m18();
    virtual void m19();
    virtual void m20();
    virtual void m21();
    virtual void m22();
    virtual void m23();
    virtual void m24();
    virtual void vf6C(s32 a, void* b);
    virtual void m26();
    virtual void* vf74(s32 a);
};
struct Color_8003C7DC {
    u8 r, g, b, a;
};
struct FogAdjTable_8003C7DC {
    u16 r[10];
};
extern "C" void fn_801DEA74(s32 type, Color_8003C7DC color, f32 startz, f32 endz, f32 nearz, f32 farz);
extern "C" void fn_801DEC98(u8 enable, u16 center, FogAdjTable_8003C7DC* table);
static inline Color_8003C7DC makeColor_8003C7DC(u8 r, u8 g, u8 b, u8 a) {
    Color_8003C7DC c;
    c.r = r;
    c.g = g;
    c.b = b;
    c.a = a;
    return c;
}
static inline void setFog_8003C7DC(s32 type, Color_8003C7DC color, f32 startz, f32 endz, f32 nearz, f32 farz) {
    fn_801DEA74(type, color, startz, endz, nearz, farz);
}
extern s16 lbl_802FEFAC[3];
extern f32 lbl_802FFDD0;
extern f32 lbl_802FFDD4;
extern f32 lbl_802FFDF0;
extern u16 lbl_802FF054;
extern u8 lbl_802FF056;
extern u8 lbl_802FF057;
extern FogAdjTable_8003C7DC lbl_80246984[];
extern FogAdjTable_8003C7DC lbl_802BF1FC;
extern u8 lbl_802FEFA8[4];
extern s16 lbl_802FEFD4[3];
extern s16 lbl_802FEFDC[3];
extern s16 lbl_802FEF80[3];
extern f32 lbl_802FEE5C;
extern f32 lbl_802FEE60;
extern "C" void fn_80017FEC(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g);
extern "C" void cXyz_scale(Vec3_8003C318* out, const void* v, f32 s);
static inline void cXyz_scale(Vec3_8003C318* out, f32 s) {
    cXyz_scale(out, lbl_802BF188, s);
}
union Size_8003C040 {
    f32 dim[2];
    u32 words[2];
};

struct Font_8003BCF4 {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual void m6();
    virtual void m7();
    virtual void m8();
    virtual void getWidthEntry(int, u8*);
    virtual int getWidth();
    virtual void m11();
    virtual void m12();
    virtual void m13();
    virtual bool isLeadByte(int);
};

struct VObj_8003B920 {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual void m6();
    virtual void m7();
    virtual void m8();
};
extern "C" void* fn_801E0D40(void* dst, void* src, s16 size, s16 count);
extern "C" void fn_8000CEC4(void);
extern "C" void fn_8015AB1C(void* ptr);
extern u8 g_j3dSys[];
extern "C" void fn_8003CDD4(void);
extern "C" void* fn_8003CD98(void* ptr, s16 param_2);
extern "C" void fn_8004816C(void* dst, void* src);
extern "C" void fn_80047B58(void* dst, void* src);
extern "C" void fn_80047144(void* dst, void* src);
extern "C" void fn_80042638(void* dst, void* src, void* src2);
extern "C" void* fn_801E0DB8(void* dst, void* src, void* src2, s16 size, s16 count);
extern "C" u32* fn_8003A944(u32* param_1) {
    fn_8003AA34(param_1);
    param_1[0] = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    return param_1;
}

extern "C" u8* fn_8003A988(u8* param_1, s16 param_2) {
    VObj_8003A988* obj;

    if (param_1 != 0) {
        obj = *(VObj_8003A988**)(param_1 + 0x34);
        if (obj != 0) {
            obj->m0(1);
        }
        obj = *(VObj_8003A988**)(param_1 + 0x38);
        if (obj != 0) {
            obj->m0(1);
        }
        obj = *(VObj_8003A988**)(param_1 + 0x3c);
        if (obj != 0) {
            obj->m0(1);
        }
        if (0 < param_2) {
            fn_8015AB1C(param_1);
        }
    }
    return param_1;
}

extern char lbl_80246468[];
extern char lbl_802FC130[4];
extern char lbl_802FC134[4];
extern "C" void* __nw__FUl(u32);
extern "C" void* fn_80119904(void*, void*, int);
extern "C" void* JUTAssertion_getSDevice();
extern "C" void JUTAssertion_showAssert_f(void*, const char*, int, const char*, ...);
extern "C" void OSPanic(const char*, int, const char*, ...);
#pragma use_lmw_stmw off
extern "C" void fn_8003AA34(u32 *p)
{
  void *new_var[2];
  new_var[1] = fn_80160564(0x524f4f54, (void *) "rock_24_20_4i_j.bfn", lbl_802FECC8);
  new_var[0] = __nw__FUl(0x70);
  if (new_var[0])
  {
    new_var[0] = fn_80119904(new_var[0], new_var[1], 0);
  }
  p[13] = (u32) new_var[0];
  if (!p[13])
  {
    JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), "d_message.cpp", 58, lbl_802FC130, "mTxtFont != 0");
    OSPanic("d_message.cpp", 58, lbl_802FC134);
  }
  new_var[1] = fn_80160564(0x524f4f54, (void *) "rodb_16_11_4i.bfn", lbl_802FECC8);
  new_var[0] = __nw__FUl(0x70);
  if (new_var[0])
  {
    new_var[0] = fn_80119904(new_var[0], new_var[1], 0);
  }
  p[14] = (u32) new_var[0];
  if (!p[14])
  {
    JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), "d_message.cpp", 64, lbl_802FC130, "mRubFont != 0");
    OSPanic("d_message.cpp", 64, lbl_802FC134);
  }
  new_var[1] = fn_80160564(0x524f4f54, (void *) "rock_24_20_4i_Num.bfn", lbl_802FECC8);
  new_var[0] = __nw__FUl(0x70);
  if (new_var[0])
  {
    new_var[0] = fn_80119904(new_var[0], new_var[1], 0);
  }
  p[15] = (u32) new_var[0];
  if (!p[15])
  {
    JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), "d_message.cpp", 70, lbl_802FC130, "mNumFont != 0");
    OSPanic("d_message.cpp", 70, lbl_802FC134);
  }
}
#pragma use_lmw_stmw reset

extern "C" void NaviMessage_setPicturePanes(u32* param_1, u32 param_2, u32 param_3, u32 param_4, u32 param_5) {
    param_1[0] = param_2;
    param_1[1] = param_3;
    param_1[2] = param_4;
    param_1[3] = param_5;
}

extern "C" void fn_8003B920(VObj_8003B920* obj) {
    obj->m8();
}

extern "C" void* fn_80160564(u32 tag, void* name, void* data);
extern u8 lbl_80246678[];
extern u8 lbl_802464E8[];
extern void* lbl_802FECC8;
extern "C" void fn_8003B94C(void* a, s32 mode, void* p) {
    switch (mode) {
    case 0:
        fn_801E41AC(p, &lbl_802FC158, fn_800F0D64(lbl_802B7CA0));
        break;
    case 1:
        fn_801E41AC(p, &lbl_802FC158, *(s32*)(lbl_802BB0FC + 0x3f8));
        break;
    default:
        return;
    }
}

extern void* lbl_802FEC7C;
extern "C" void* fn_8015FDA8(const char*, void*);
#pragma opt_propagation off
extern "C" void fn_8003B9D0(J2DPicture** panes, u32 id, int type, u8 x, u8 y) {
    u8 index = id;
    char* names = lbl_80246468;
    if (panes[index]) {
        panes[index]->resize(x, y);
        switch (type) {
        case 0: {
            panes[index]->changeTexture((ResTIMG*)fn_8015FDA8(names + 0xcc, lbl_802FEC7C), 0);
            break;
        }
        case 1: {
            panes[index]->changeTexture((ResTIMG*)fn_8015FDA8(names + 0xe4, lbl_802FEC7C), 0);
            break;
        }
        case 3: {
            panes[index]->changeTexture((ResTIMG*)fn_8015FDA8(names + 0xfc, lbl_802FEC7C), 0);
            break;
        }
        case 4: {
            panes[index]->changeTexture((ResTIMG*)fn_8015FDA8(names + 0x114, lbl_802FEC7C), 0);
            break;
        }
        case 5: {
            panes[index]->changeTexture((ResTIMG*)fn_8015FDA8(names + 0x128, lbl_802FEC7C), 0);
            break;
        }
        case 8: {
            panes[index]->changeTexture((ResTIMG*)fn_8015FDA8(names + 0x13c, lbl_802FEC7C), 0);
            break;
        }
        case 9: {
            panes[index]->changeTexture((ResTIMG*)fn_8015FDA8(names + 0x154, lbl_802FEC7C), 0);
            break;
        }
        case 10: {
            panes[index]->changeTexture((ResTIMG*)fn_8015FDA8(names + 0x168, lbl_802FEC7C), 0);
            break;
        }
        case 11: {
            panes[index]->changeTexture((ResTIMG*)fn_8015FDA8(names + 0x180, lbl_802FEC7C), 0);
            break;
        }
        case 12: {
            panes[index]->changeTexture((ResTIMG*)fn_8015FDA8(names + 0x194, lbl_802FEC7C), 0);
            break;
        }
        case 13: {
            panes[index]->changeTexture((ResTIMG*)fn_8015FDA8(names + 0x1a8, lbl_802FEC7C), 0);
            break;
        }
        case 14: {
            panes[index]->changeTexture((ResTIMG*)fn_8015FDA8(names + 0x1bc, lbl_802FEC7C), 0);
            break;
        }
        }
        panes[index]->show();
    }
}
#pragma opt_propagation reset
extern "C" u32 fn_8003BCA4(void* a, u16 idx) {
    u32* p = (u32*)fn_80160564(0x524f4f54, lbl_80246678, lbl_802FECC8);
    return *(u32*)((u8*)p + idx * 4 + 0x2c);
}

extern "C" s32 fn_8003C040(u8*, u8*, f32*, f32);
extern "C" void fn_8003C19C(void*, s32, void*);
extern "C" unsigned long strlen(const char*);
extern char lbl_802FC13C[8];
extern f32 lbl_802FFDAC;
#pragma push
#pragma use_lmw_stmw off
#pragma fp_contract off
extern "C" f32 fn_8003BCF4(u8* self, char* out, u8* pane, int index) {
    char buffer[256], line[128], prefix[16];
    u8* data = (u8*)fn_80160564(0x524f4f54, lbl_802464E8, lbl_802FECC8) + 32;
    u8* entry = data + index*8;
    u32 offset = *(u32*)(data+4) + *(u32*)(entry+16);
    int lines = 0;
    char* src = (char*)data + (offset + 8);
    char* buf = buffer;
    f32 width = 0.0f;
    *(f32*)(self+44) = *(f32*)(pane+284);
    *(f32*)(self+48) = *(f32*)(pane+288);
    Font_8003BCF4* font = *(Font_8003BCF4**)(self+52);
    f32 scale = *(f32*)(self+44) / font->getWidth();
    char* dst = line;
    buffer[0] = 0;
    out[0] = 0;
    line[0] = 0;
    while (*src) {
        if ((u8)*src == 26) {
            src += *src;
        } else {
            font = *(Font_8003BCF4**)(self+52);
            if (font->isLeadByte((u8)*src)) {
                u8 metric[3];
                int high = dst[0] = src[0];
                int low = dst[1] = src[1];
                int code = ((high<<8) & 0xff00) | (u8)low;
                src += 2;
                dst += 2;
                font = *(Font_8003BCF4**)(self+52);
                font->getWidthEntry(code,metric);
                width += (int)metric[1];
            } else {
                int ch = *src++;
                *dst++ = ch;
                if (ch == 10) {
                    *dst = 0;
                    fn_8003C040(self, pane, &scale, width);
                    f32 space = *(f32*)(pane+40) - *(f32*)(pane+32) - width * scale;
                    fn_8003C19C(self, (s32)(space * lbl_802FFDAC), buf);
                    fn_801E66C0(buf, line);
                    width = 0.0f;
                    dst = line;
                    lines++;
                } else {
                    u8 metric[3];
                    font = *(Font_8003BCF4**)(self+52);
                    font->getWidthEntry(ch,metric);
                    width += (int)metric[1];
                }
            }
        }
        *dst = 0;
    }
    if (strlen(line) && line[0] != 10) {
        f32 height = *(f32*)(pane+44) - *(f32*)(pane+36) - (lines == 0 ? *(f32*)(self+48) : *(f32*)(self+48) + *(f32*)(pane+280));
        fn_801E41AC(prefix, lbl_802FC13C, (s32)(height * lbl_802FFDAC));
        fn_801E66C0(out, prefix);
        fn_8003C040(self, pane, &scale, width);
        f32 space = *(f32*)(pane+40) - *(f32*)(pane+32) - width * scale;
        fn_8003C19C(self, (s32)(space * lbl_802FFDAC), buf);
        fn_801E66C0(buf, line);
        fn_801E66C0(out, buf);
    }
    return width;
}
#pragma pop
extern f32 lbl_802FFDA8;
extern "C" s32 fn_8003C040(u8* self, u8* pane, f32* scale, f32 width) {
    if (width * *scale > *(f32*)(pane + 0x28) - *(f32*)(pane + 0x20)) {
        f32 size = *(f32*)(self + 0x2c);
        f32 ratio;
        for (;;) {
            ratio = size / (s32)(*(VObj_80041740**)(self + 0x34))->vf30();
            if (width * ratio <= *(f32*)(pane + 0x28) - *(f32*)(pane + 0x20))
                break;
            size -= 1.0f;
        }
        *(f32*)(self + 0x2c) = size;
        *scale = ratio;
        Size_8003C040 dims = *(Size_8003C040*)(self + 0x2c);
        f32 x = dims.dim[0];
        f32 y = dims.dim[1];
        *(f32*)(pane + 0x11c) = x > 0.0f ? x : 0.0f;
        f32 height = y > 0.0f ? y : 0.0f;
        *(f32*)(pane + 0x120) = height;
    }
    return 1;
}

extern s32 lbl_802FC144;
extern "C" void fn_8003C19C(void* a, s32 n, void* p) {
    char buf[16];
    if (n > 0) {
        fn_801E41AC(buf, &lbl_802FC144, n);
        fn_801E66C0(p, buf);
    }
}

extern "C" void* fn_8003C1EC(void* a, s32 idx) {
    u8* p = (u8*)fn_80160564(0x524f4f54, lbl_802464E8, lbl_802FECC8) + 0x20;
    return p + *(s32*)(p + 4) + *(s32*)(p + (idx << 3) + 0x10) + 8;
}

extern "C" u16 fn_8003C250(void* a, char* p) {
    char c;
    u16 n = 0;
    while ((c = *p) != 0) {
        if (c == 0x1a) {
            p += p[1];
        } else {
            if (c == 0xa) {
                n++;
            }
            p++;
        }
    }
    return n + 1;
}

extern "C" void fn_8003C2A4(u8* p) {
    p[4] = 0;
    p[3] = 0;
}

extern "C" void fn_8003C2B4(u8* p, s16 a, s16 b, s16 c, s16 d, s16 e, s16 f, s16 g, s16 h, s16 i, s16 j, s16 k, s16 l, s16 m) {
    *(s16*)(p + 0x18) = a;
    *(s16*)(p + 0x1a) = b;
    *(s16*)(p + 0x1c) = c;
    *(s16*)(p + 0xc) = d;
    *(s16*)(p + 0xe) = e;
    *(s16*)(p + 0x10) = f;
    *(s16*)(p + 0x12) = g;
    *(s16*)(p + 0x14) = h;
    *(s16*)(p + 0x16) = i;
    *(s16*)(p + 0x6) = j;
    *(s16*)(p + 0x8) = k;
    *(s16*)(p + 0xa) = l;
    *(s16*)(p + 0x24) = m;
    *(s16*)(p + 0x26) = m;
    *(s16*)(p + 0x28) = m;
    *(s16*)(p + 0x1e) = m;
    *(s16*)(p + 0x20) = m;
    *(s16*)(p + 0x22) = m;
}

extern "C" void* memset(void* dst, int c, unsigned long n);
extern "C" f32* fn_8003C34C(f32* out, u8* obj);
extern "C" f32* NaviLight_getPosition(f32* out) {
    fn_8003C34C(out, lbl_802BB0FC);
    return out;
}

extern "C" f32* fn_8003C34C(f32* out, u8* obj) {
    out[0] = *(f32*)(obj + 0x408);
    out[1] = *(f32*)(obj + 0x40c);
    out[2] = *(f32*)(obj + 0x410);
    return out;
}

extern "C" void fn_8003C368(u8* p, u8 a, u8 b) {
    memset(p, 0, 0xb0);
    p[0xa9] = a;
    p[0xa5] = p[0xa9];
    p[0xa6] = p[0xa9];
    p[0xaa] = b;
    p[0xa4] = 1;
    p[0xac] = 0x7b;
    *(s16*)(p + 0x80) = 0;
    *(s16*)(p + 0x82) = 0;
    *(s16*)(p + 0x84) = 0;
    *(s16*)(p + 0x86) = 0xff;
    p[0x88] = 0xff;
    p[0x89] = 0xff;
    p[0x8a] = 0xff;
    p[0x8b] = 0xff;
    *(s16*)(p + 0x96) = 0xff;
    p[0x8c] = 0;
    p[0x8d] = 0;
    p[0x8e] = 0;
    p[0x8f] = 0;
}

extern "C" void fn_8003C418(void) {
    fn_80017FEC(0x1e, 0, 0, 0, 0, -1, 0);
    fn_80017FEC(0x1c, 0, 0, 0, 0, -1, 0);
    fn_80017FEC(0x1d, 0, 0, 0, 0, -1, 0);
}

// Vector with cXyz's copy constructor and empty destructor.
struct Xyz_8003C494 : public Vec3_8003C318 {
    Xyz_8003C494(const Vec3_8003C318& v) {
        x = v.x;
        y = v.y;
        z = v.z;
    }
    Xyz_8003C494(const Xyz_8003C494& v) {
        x = v.x;
        y = v.y;
        z = v.z;
    }
    // v * scale
    Xyz_8003C494(const void* v, f32 scale) {
        Vec3_8003C318 scaled;
        cXyz_scale(&scaled, v, scale);
        x = scaled.x;
        y = scaled.y;
        z = scaled.z;
    }
    ~Xyz_8003C494() {}
};

extern "C" Xyz_8003C494 fn_8003C494(void) {
    Xyz_8003C494 wind(lbl_802BF188, *(f32*)(lbl_802BF188 + 0x1c));

    return wind;
}

extern f64 lbl_802FFDD8;
extern f64 lbl_802FFDE0;
extern f32 lbl_802FEAB0[]; // NaN
// MSL's FP_* classes: 1 NaN, 2 infinite, 3 zero, 4 normal, 5 subnormal.
static inline int navi_fpclassifyf(f32 x) {
    switch (*(s32*)&x & 0x7f800000) {
    case 0x7f800000:
        if (*(s32*)&x & 0x007fffff) {
            return 1;
        } else {
            return 2;
        }
    case 0:
        if (*(s32*)&x & 0x007fffff) {
            return 5;
        } else {
            return 3;
        }
    }
    return 4;
}

static inline f32 navi_sqrtf(f32 x) {
    if (x > lbl_802FFDD4) {
        f64 guess = __frsqrte((f64)x);
        guess = lbl_802FFDD8 * guess * (lbl_802FFDE0 - guess * guess * x);
        guess = lbl_802FFDD8 * guess * (lbl_802FFDE0 - guess * guess * x);
        guess = lbl_802FFDD8 * guess * (lbl_802FFDE0 - guess * guess * x);
        return (f32)(x * guess);
    } else if (x < lbl_802FFDE8) {
        return lbl_802FEAB0[0];
    } else if (navi_fpclassifyf(x) == 1) {
        return lbl_802FEAB0[0];
    }
    return x;
}

extern "C" f32 fn_801C6970(void* v);                                      // PSVECSquareMag
extern "C" void fn_801159E0(Vec3_8003C318* out, Vec3_8003C318* v);        // normalized copy of v
extern "C" bool fn_80115B18(Vec3_8003C318* a, const Vec3_8003C318* b);    // a != b
extern const Vec3_8003C318 lbl_802C5C94;                                  // zero vector
static inline void normalize_8003C510(Vec3_8003C318* v) {
    Vec3_8003C318 norm;
    fn_801159E0(&norm, v);
    *v = norm;
}

extern "C" void* fn_8003C4F4(void) {
    return lbl_802BF188;
}

extern "C" f32 fn_8003C500(void) {
    return *(f32*)(lbl_802BF188 + 0x1c);
}

#pragma push
#pragma fp_contract off
extern "C" void fn_8003C510(void* param_1, Vec3_8003C318* dir, f32* power) {
    Vec3_8003C318 v;
    Xyz_8003C494 wind(lbl_802BF188, *(f32*)(lbl_802BF188 + 0x1c));

    v = wind;
    *power = navi_sqrtf(fn_801C6970(&v));
    normalize_8003C510(&v);
    if (fn_80115B18(&v, &lbl_802C5C94)) {
        *dir = v;
    } else {
        *dir = *(Vec3_8003C318*)lbl_802BF188;
    }
}
#pragma pop
extern "C" void fn_8003C6E0(u8* p, f32* out, f32 a, f32 b) {
    f64 v[3];
    f32 n[3];
    f32 t;

    v[0] = *(f32*)(p + 0xe4) - *(f32*)(p + 0xd8);
    if (b != lbl_802FFDD4) {
        v[1] = *(f32*)(p + 0xe8) - *(f32*)(p + 0xdc);
    } else {
        v[1] = lbl_802FFDE8;
    }
    v[2] = *(f32*)(p + 0xec) - *(f32*)(p + 0xe0);
    fn_80041C88(v, n);
    t = n[0] * a;
    out[0] = *(f32*)(p + 0xd8) + t;
    t = n[1] * b;
    out[1] = *(f32*)(p + 0xdc) + t;
    t = n[2] * a;
    out[2] = *(f32*)(p + 0xe0) + t;
    if (lbl_802FFDD4 == b) {
        out[1] = lbl_802FFDD4;
    }
}

extern "C" void fn_8003C7DC(void) {
    u8 alpha;
    f32 nearz;
    f32 farz = lbl_802FFDF0;
    u8* cam = *(u8**)(lbl_802B7CA0 + 0x16c0);
    int i;
    Color_8003C7DC color = makeColor_8003C7DC(lbl_802FEFAC[0], lbl_802FEFAC[1], lbl_802FEFAC[2], alpha);
    nearz = lbl_802FFDD0;
    if (cam != 0) {
        if (*(f32*)(cam + 0xc8) >= lbl_802FFDD4 && *(f32*)(cam + 0xcc) >= lbl_802FFDD4 &&
            *(f32*)(cam + 0xc8) < *(f32*)(cam + 0xcc)) {
            nearz = *(f32*)(cam + 0xc8);
            farz = *(f32*)(cam + 0xcc);
        }
    }
    fn_801DEA74(2, color, lbl_802FEE5C, lbl_802FEE60, nearz, farz);
    {
        u16 center = lbl_802FF054;
        u8 enable = lbl_802FF056;
        for (i = 0; i < 10; i++) {
            lbl_802BF1FC.r[i] = lbl_80246984[lbl_802FF057].r[i];
        }
        fn_801DEC98(enable, center, &lbl_802BF1FC);
    }
}

extern s16 lbl_802FEFA0[3];
extern "C" void fn_8003CA1C(u8* first, u8* second) {
    s16 r = lbl_802FEFA0[0] + lbl_802FEFD4[0];
    s16 g = lbl_802FEFA0[1] + lbl_802FEFD4[1];
    s16 b = lbl_802FEFA0[2] + lbl_802FEFD4[2];
    if (r < 0) r = 0;
    if (g < 0) g = 0;
    if (b < 0) b = 0;
    if (r > 255) r = 255;
    if (g > 255) g = 255;
    if (b > 255) b = 255;
    first[0] = r;
    first[1] = g;
    first[2] = b;

    r = lbl_802FEFA8[0] + lbl_802FEFDC[0];
    g = lbl_802FEFA8[1] + lbl_802FEFDC[1];
    b = lbl_802FEFA8[2] + lbl_802FEFDC[2];
    if (r < 0) r = 0;
    if (g < 0) g = 0;
    if (b < 0) b = 0;
    if (r > 255) r = 255;
    if (g > 255) g = 255;
    if (b > 255) b = 255;
    second[0] = r;
    second[1] = g;
    second[2] = b;
}

extern "C" void fn_8003CB48(void* p) {
    fn_80043518(g_j3dSys, (u8*)p + 0x10, (u8*)p + 0x4c, (u8*)p + 0x50);
}

extern "C" void fn_8003CB80(void* p) {
    fn_80043FCC(g_j3dSys, (u8*)p + 0x20, (u8*)p + 0x10, (u8*)p + 0x14);
}

extern "C" void fn_8003CC68(void);
extern "C" void* fn_8003CC2C(void* ptr, s16 param_2);
extern "C" void* fn_8003CBB8(void* param_1) {
    *(void**)param_1 = lbl_80299A8C;
    *((s32*)param_1 + 1) = 0;
    *((s32*)param_1 + 2) = 0;
    *((s32*)param_1 + 3) = 0;
    *(void**)param_1 = lbl_80246ABC;
    fn_801E0DB8((char*)param_1 + 0x18, (void*)fn_8003CC68, (void*)fn_8003CC2C, 0x38, 0x64);
    return param_1;
}

extern "C" void* fn_8003CC2C(void* ptr, s16 param_2) {
    if (ptr != nullptr && param_2 > 0) {
        fn_8015AB1C(ptr);
    }
    return ptr;
}

extern "C" void fn_8003CC68(void) {}

extern "C" void fn_8003CC6C(int param_1) {
    fn_80047B58(g_j3dSys, (void*)(param_1 + 0x10));
    fn_80047144(g_j3dSys, (void*)(param_1 + 0x10));
}

extern "C" void* fn_8003CCB4(void* ptr, s16 param_2) {
    if (ptr != nullptr && param_2 > 0) {
        fn_8015AB1C(ptr);
    }
    return ptr;
}

extern "C" void fn_8003CCF0(void) {}

extern "C" void fn_8003CCF4(void* param_1) {
    fn_8004816C(g_j3dSys, (char*)param_1 + 0x10);
}

extern "C" void* fn_8003CD24(void* param_1) {
    *(void**)param_1 = lbl_80299A8C;
    *((s32*)param_1 + 1) = 0;
    *((s32*)param_1 + 2) = 0;
    *((s32*)param_1 + 3) = 0;
    *(void**)param_1 = lbl_80246A54;
    fn_801E0DB8((char*)param_1 + 0x20, (void*)fn_8003CDD4, (void*)fn_8003CD98, 0x2c, 0x64);
    return param_1;
}

extern "C" void* fn_8003CD98(void* ptr, s16 param_2) {
    if (ptr != nullptr && param_2 > 0) {
        fn_8015AB1C(ptr);
    }
    return ptr;
}

extern "C" void fn_8003CDD4(void) {}

extern "C" void fn_8003CDD8(void* param_1) {
    fn_80042638(g_j3dSys, (char*)param_1 + 0x10, (char*)param_1 + 0x14);
}

extern "C" void fn_8003CEBC(void);
extern "C" void* fn_8003CE80(void* ptr, s16 param_2);
extern "C" void* fn_8003CE0C(void* param_1) {
    *(void**)param_1 = lbl_80299A8C;
    *((s32*)param_1 + 1) = 0;
    *((s32*)param_1 + 2) = 0;
    *((s32*)param_1 + 3) = 0;
    *(void**)param_1 = lbl_80246A20;
    fn_801E0DB8((char*)param_1 + 0x18, (void*)fn_8003CEBC, (void*)fn_8003CE80, 0x38, 0x96);
    return param_1;
}

extern "C" void* fn_8003CE80(void* ptr, s16 param_2) {
    if (ptr != nullptr && param_2 > 0) {
        fn_8015AB1C(ptr);
    }
    return ptr;
}

extern "C" void fn_8003CEBC(void) {}

extern "C" void fn_80045AB8(void* dst, void* src);
extern "C" void fn_8003CEC0(void* param_1) {
    fn_80045AB8(g_j3dSys, (char*)param_1 + 0x10);
}

extern "C" void fn_8003E1A4(void) {
    u8* a = lbl_802BF14C;
    u8* b = lbl_802BF4C4;
    *(f32*)(a + 0x00) = lbl_802FFDD0;
    *(f32*)(a + 0x04) = lbl_802FFDD4;
    *(f32*)(a + 0x08) = lbl_802FFDD4;
    *(f32*)(a + 0x0c) = lbl_802FFEA0;
    *(f32*)(a + 0x10) = lbl_802FFEA4;
    *(f32*)(a + 0x14) = lbl_802FFEA8;
    *(f32*)(a + 0x18) = lbl_802FFEAC;
    *(f32*)(a + 0x1c) = lbl_802FFEB0;
    *(f32*)(a + 0x20) = lbl_802FFEB4;
    *(f32*)(a + 0x24) = lbl_802FFE90;
    a[0x2e] = 0;
    a[0x2f] = 0;
    *(s16*)(a + 0x2c) = 0;
    *(f32*)(a + 0x28) = lbl_802FFDD4;
    *(f32*)(a + 0x00) = *(f32*)(b + 0x68);
    *(f32*)(a + 0x04) = *(f32*)(b + 0x6c);
    *(f32*)(a + 0x08) = *(f32*)(b + 0x70);
    *(f32*)(a + 0x10) = *(f32*)(b + 0x78);
    *(f32*)(a + 0x14) = *(f32*)(b + 0x7c);
    a[0x2e] = *(s16*)(b + 0x9e);
    *(f32*)(a + 0x18) = *(f32*)(b + 0x80);
    *(f32*)(a + 0x1c) = *(f32*)(b + 0x84);
    *(f32*)(a + 0x20) = *(f32*)(b + 0x88);
    a[0x2f] = *(s16*)(b + 0xa0);
    *(f32*)(a + 0x24) = *(f32*)(b + 0x8c);
    *(s16*)(a + 0x2c) = *(s16*)(b + 0x9c);
    *(f32*)(a + 0x0c) = *(f32*)(b + 0x74);
}

extern u8 lbl_802BF11C[];
extern u8 lbl_802469AC[];
extern u8 lbl_802FC160[8];
extern "C" void* __nw__FUli(u32, int);
extern "C" void* fn_800639B4(void*, void*, void*, int);
struct PacketBase_8003E4B8 {
    void* vtable;
    u32 fields[3];
    PacketBase_8003E4B8() {
        vtable = lbl_80299A8C;
        fields[2] = fields[1] = fields[0] = 0;
    }
    ~PacketBase_8003E4B8() {}
};

struct Packet_8003E4B8 : PacketBase_8003E4B8 {
    void* resource;
    u8 entries[100][0x38];
    u8 tail[0x1c];

    void* operator new(unsigned long size, int align) { return __nw__FUli(size, align); }
    void initEntries() {
        fn_801E0DB8(entries, (void*)fn_8003CCF0, (void*)fn_8003CCB4, 0x38, 100);
    }
    Packet_8003E4B8() {
        vtable = lbl_80246A88;
        initEntries();
    }
    ~Packet_8003E4B8() {}
};

extern u8 lbl_802469BC[];
#pragma use_lmw_stmw off
extern "C" void fn_8003E280() {
    u8* camera = *(u8**)(lbl_802B7CA0 + 0x13e4);
    void* res = fn_800639B4(lbl_802FC160, lbl_802469AC, lbl_802B7CA0 + 0x2200, 0x40);
    u8*& obj = *(u8**)((u8*)lbl_802BF110 + 8);
    *(void**)(obj + 0x10) = res;
    *(void**)(obj + 0x14) = fn_800639B4(lbl_802FC160, lbl_802469BC, lbl_802B7CA0 + 0x2200, 0x40);
    u8* eye = obj;
    *(f32*)(eye + 0x1608) = *(f32*)(camera + 0xd8);
    *(f32*)(eye + 0x160c) = *(f32*)(camera + 0xdc);
    *(f32*)(eye + 0x1610) = *(f32*)(camera + 0xe0);
    u8* center = obj;
    *(f32*)(center + 0x1614) = *(f32*)(camera + 0xe4);
    *(f32*)(center + 0x1618) = *(f32*)(camera + 0xe8);
    *(f32*)(center + 0x161c) = *(f32*)(camera + 0xec);
    *(f32*)(obj + 0x162c) = 0.0f;
    *(f32*)(obj + 0x1630) = 0.0f;
    *(f32*)(obj + 0x1634) = 0.0f;
    *(f32*)(obj + 0x1638) = 0.0f;
    *(f32*)(obj + 0x163c) = 0.0f;
    *(f32*)(obj + 0x1640) = 0.0f;
    obj[0x1644] = 0;
    *(f32*)(obj + 0x1620) = 0.0f;
    *(f32*)(obj + 0x1624) = 0.0f;
    *(f32*)(obj + 0x1628) = 0.0f;
    for (int i = 0; i < 100; i++) {
        obj[0x18 + i * 0x38] = 0;
        *(f32*)(obj + 0x48 + i * 0x38) = -2500.0f;
    }
    *(s16*)(obj + 0x1600) = 0;
}
#pragma use_lmw_stmw reset
extern "C" void fn_8003E4B8() {
    u8* player = *(u8**)(lbl_802B7CA0 + 0x13e4);
    u8* p = (u8*)new (32) Packet_8003E4B8;
    u8*& obj = *(u8**)(lbl_802BF11C + 8);
    obj = p;
    if (obj) {
        *(void**)(obj + 0x10) = fn_800639B4(lbl_802FC160, lbl_802469AC, lbl_802B7CA0 + 0x2200, 0x40);
        for (int i = 0; i < 100; i++) {
            obj[0x14 + i * 0x38] = 0;
        }
        *(s16*)(obj + 0x1608) = 0;
        u8* dst = obj;
        *(f32*)(dst + 0x15f4) = *(f32*)(player + 0xd8);
        *(f32*)(dst + 0x15f8) = *(f32*)(player + 0xdc);
        *(f32*)(dst + 0x15fc) = *(f32*)(player + 0xe0);
    }
}

extern "C" void fn_80040120(void) {
    extern void* lbl_802BF0E8[];
    if (lbl_802BF0E8[1] != nullptr) {
        ((VObj_800402B4*)lbl_802BF0E8[1])->m2(1);
    }
    lbl_802BF0E8[1] = nullptr;
    if (lbl_802BF0E8[2] != nullptr) {
        ((VObj_800402B4*)lbl_802BF0E8[2])->m2(1);
    }
    lbl_802BF0E8[2] = nullptr;
}

extern "C" void* fn_80040628(void* ptr, s16 param_2) {
    if (ptr != nullptr && param_2 > 0) {
        fn_8015AB1C(ptr);
    }
    return ptr;
}

extern "C" s32 fn_80040E90(s32 arg) {
    if (lbl_802FF060 == 0) {
        lbl_802FF060++;
        lbl_802FEF5C = lbl_802FFDD0;
    } else if (lbl_802FF060 != -1) {
        lbl_802FEF5C = lbl_802FFDD0;
        if (*(s32*)(lbl_802BB0FC + 0xf4) == 0x28 && lbl_802FF05C != fn_80040F64) {
            if (lbl_802FF05C != 0) {
                lbl_802FF060 = -1;
                lbl_802FF05C(0);
            }
            lbl_802FF05C = fn_80040F64;
            lbl_802FF060 = 0;
            lbl_802FF062 = 0;
            lbl_802FF064 = 0;
            lbl_802FF066 = 0;
            lbl_802FF068 = 0;
            lbl_802FF06C = lbl_802FFDD4;
            lbl_802FF070 = lbl_802FFDD4;
            lbl_802FF05C(0);
        }
    }
    return 1;
}

extern "C" s32 fn_800410BC(void);
extern "C" s32 fn_80040F64(s32 arg) {
    if (lbl_802FF060 == 0) {
        lbl_802FF060++;
        lbl_802FF06C = lbl_802FFED0;
    } else if (lbl_802FF060 != -1) {
        lbl_802FEF5C = lbl_802FEF5C - lbl_802FF06C;
        if (lbl_802FEF5C < 0.0f) {
            lbl_802FEF5C = 0.0f;
            if (lbl_802FF05C != (s32 (*)(s32))fn_800410BC) {
                if (lbl_802FF05C != 0) {
                    lbl_802FF060 = -1;
                    lbl_802FF05C(0);
                }
                lbl_802FF05C = (s32 (*)(s32))fn_800410BC;
                lbl_802FF060 = 0;
                lbl_802FF062 = 0;
                lbl_802FF064 = 0;
                lbl_802FF066 = 0;
                lbl_802FF068 = 0;
                lbl_802FF06C = lbl_802FFDD4;
                lbl_802FF070 = lbl_802FFDD4;
                lbl_802FF05C(0);
            }
        }
        if (*(s32*)(lbl_802BB0FC + 0xf4) == 0x27 && lbl_802FF05C != fn_80041190) {
            if (lbl_802FF05C != 0) {
                lbl_802FF060 = -1;
                lbl_802FF05C(0);
            }
            lbl_802FF05C = fn_80041190;
            lbl_802FF060 = 0;
            lbl_802FF062 = 0;
            lbl_802FF064 = 0;
            lbl_802FF066 = 0;
            lbl_802FF068 = 0;
            lbl_802FF06C = lbl_802FFDD4;
            lbl_802FF070 = lbl_802FFDD4;
            lbl_802FF05C(0);
        }
    }
    return 1;
}

extern "C" s32 fn_800410BC(void) {
    if (lbl_802FF060 == 0) {
        lbl_802FF060++;
        lbl_802FEF5C = lbl_802FFDD4;
    } else if (lbl_802FF060 != -1) {
        lbl_802FEF5C = lbl_802FFDD4;
        if (*(s32*)(lbl_802BB0FC + 0xf4) == 0x27 && lbl_802FF05C != fn_80041190) {
            if (lbl_802FF05C != 0) {
                lbl_802FF060 = -1;
                lbl_802FF05C(0);
            }
            lbl_802FF05C = fn_80041190;
            lbl_802FF060 = 0;
            lbl_802FF062 = 0;
            lbl_802FF064 = 0;
            lbl_802FF066 = 0;
            lbl_802FF068 = 0;
            lbl_802FF06C = lbl_802FFDD4;
            lbl_802FF070 = lbl_802FFDD4;
            lbl_802FF05C(0);
        }
    }
    return 1;
}

extern "C" s32 fn_80041190(s32 arg) {
    if (lbl_802FF060 == 0) {
        lbl_802FF060++;
        lbl_802FF06C = lbl_802FFED0;
    } else if (lbl_802FF060 != -1) {
        lbl_802FEF5C = lbl_802FEF5C + lbl_802FF06C;
        if (lbl_802FEF5C > lbl_802FFDD0) {
            lbl_802FEF5C = lbl_802FFDD0;
            if (lbl_802FF05C != fn_80040E90) {
                if (lbl_802FF05C != 0) {
                    lbl_802FF060 = -1;
                    lbl_802FF05C(0);
                }
                lbl_802FF05C = fn_80040E90;
                lbl_802FF060 = 0;
                lbl_802FF062 = 0;
                lbl_802FF064 = 0;
                lbl_802FF066 = 0;
                lbl_802FF068 = 0;
                lbl_802FF06C = lbl_802FFDD4;
                lbl_802FF070 = lbl_802FFDD4;
                lbl_802FF05C(0);
            }
        }
    }
    return 1;
}

extern u8 lbl_802FEF60[8];
extern u8 lbl_802FEF68[4];
struct VObj_80041348 {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual void m6();
    virtual void m7();
    virtual void m8();
    virtual void m9();
    virtual void* vf30();
    virtual void m11();
    virtual void m12();
    virtual void m13();
    virtual void m14();
    virtual void m15();
    virtual void m16();
    virtual void m17();
    virtual void m18();
    virtual void m19();
    virtual void m20();
    virtual u16* vf5C(s32 a);
    virtual void vf60(s32 a, void* b);
    virtual void m23();
    virtual void* vf68(s32 a);
    virtual void vf6C(s32 a, void* b);
    virtual void m26();
    virtual void* vf74(s32 a);
    virtual void m28();
    virtual void m29();
    virtual u8 vf80(s32 a);
    virtual void m31();
    virtual void m32();
    virtual void m33();
    virtual void m34();
    virtual void vf94(u8 a);
};
extern "C" void fn_80041348(void* self, void* param_2);
extern "C" void fn_80041740(void* self);
extern "C" void fn_80041854(void* self);
extern "C" void fn_80041968(void* self);
extern "C" void fn_80041AC4(void* self);
extern "C" void fn_800415E4(void* self);
extern "C" void fn_80041268(void* self, void* param_2, s32 param_3) {
    s32 i;
    for (i = *(u16*)(*(u8**)((u8*)self + 4) + 0x5c) - 1; i >= 0; i--) {
        void* elem = ((void**)*(u8**)(*(u8**)((u8*)self + 4) + 0x60))[(u16)i];
        if (param_3 == 0) {
            ((void (*)(void*, void*))fn_80041348)(elem, param_2);
        } else if (param_3 == 1) {
            ((void (*)(void*, void*))fn_80041740)(elem, param_2);
        } else if (param_3 == 2) {
            ((void (*)(void*, void*))fn_80041854)(elem, param_2);
        } else if (param_3 == 3) {
            ((void (*)(void*, void*))fn_80041968)(elem, param_2);
        } else if (param_3 == 4) {
            ((void (*)(void*, void*))fn_80041AC4)(elem, param_2);
        } else {
            ((void (*)(void*, void*))fn_800415E4)(elem, param_2);
        }
    }
}

#pragma use_lmw_stmw off
extern "C" void fn_80041348(void* self, void* param_2) {
    int num;
    int stage;
    u16* colorChan = (*(VObj_80041348**)((u8*)self + 0x24))->vf5C(0);
    *colorChan = (*colorChan & ~0x3c) | 0x4;
    *colorChan &= ~0x7800;
    stage = *(s16*)((u8*)(*(VObj_80041348**)((u8*)self + 0x2c))->vf68(3) + 6);
    num = 0xff;
    if (stage > 0) {
        if ((*(VObj_80041348**)((u8*)self + 0x2c))->vf80(stage - 1) == 0xd) {
            num = stage - 1;
        }
    }
    if (num != 0xff) {
        if (((u8*)param_2)[0x8f] != 0) {
            (*(VObj_80041348**)((u8*)self + 0x2c))->vf94((u8)(num + 1));
            if ((*(VObj_80041348**)((u8*)self + 0x2c))->vf74(1) != 0) {
                (*(VObj_80041348**)((u8*)self + 0x2c))->vf6C(1, (u8*)param_2 + 0x8c);
                *colorChan = (*colorChan & ~0x3c) | 0xc;
                *colorChan &= ~0x7800;
            }
        } else {
            (*(VObj_80041348**)((u8*)self + 0x2c))->vf94((u8)num);
        }
    }
    u8* p = (u8*)(*(VObj_80041348**)((u8*)self + 0x2c))->vf68(0);
    if (p != 0) {
        *(s16*)(lbl_802FEF60 + 6) = *(s16*)(p + 6);
        (*(VObj_80041348**)((u8*)self + 0x2c))->vf60(0, lbl_802FEF60);
    }
    u8* q = (u8*)(*(VObj_80041348**)((u8*)self + 0x2c))->vf74(0);
    if (q != 0) {
        lbl_802FEF68[3] = q[3];
        (*(VObj_80041348**)((u8*)self + 0x2c))->vf6C(0, lbl_802FEF68);
    }
    if ((*(VObj_80041348**)((u8*)self + 0x34))->vf30() != 0) {
        u8* r = (u8*)(*(VObj_80041348**)((u8*)self + 0x34))->vf30();
        if (r[0] != 0) {
            r[0] = 2;
            *(f32*)(r + 4) = lbl_802FEE74;
            *(f32*)(r + 8) = lbl_802FEE78;
            if (*(f32*)(r + 4) > *(f32*)(r + 8)) {
                *(f32*)(r + 4) = *(f32*)(r + 8);
            }
            *(f32*)(r + 0xc) = *(f32*)(*(u8**)(lbl_802B7CA0 + 0x16c0) + 0xc8);
            *(f32*)(r + 0x10) = *(f32*)(*(u8**)(lbl_802B7CA0 + 0x16c0) + 0xcc);
            r[0x14] = lbl_802FEFAC[0];
            r[0x15] = lbl_802FEFAC[1];
            r[0x16] = lbl_802FEFAC[2];
        }
    }
}
#pragma use_lmw_stmw reset

extern "C" void fn_800415DC(void) {}

extern "C" void fn_800415E0(void) {}

extern "C" void fn_800415E4(void* self) {
    u8* p = (u8*)(*(VObj_80041AC4**)((u8*)self + 0x2c))->vf68(0);
    if (p != 0) {
        *(s16*)(lbl_802FEF6C + 6) = *(s16*)(p + 6);
        (*(VObj_80041AC4**)((u8*)self + 0x2c))->vf60(0, lbl_802FEF6C);
    }
    u8* q = (u8*)(*(VObj_80041740**)((u8*)self + 0x2c))->vf74(0);
    if (q != 0) {
        lbl_802FEF74[3] = q[3];
        (*(VObj_80041740**)((u8*)self + 0x2c))->vf6C(0, lbl_802FEF74);
    }
    if ((*(VObj_80041740**)((u8*)self + 0x34))->vf30() != 0) {
        u8* r = (u8*)(*(VObj_80041740**)((u8*)self + 0x34))->vf30();
        if (r[0] != 0) {
            r[0] = 2;
            *(f32*)(r + 4) = lbl_802FEE74;
            *(f32*)(r + 8) = lbl_802FEE78;
            if (*(f32*)(r + 4) > *(f32*)(r + 8)) {
                *(f32*)(r + 4) = *(f32*)(r + 8);
            }
            *(f32*)(r + 0xc) = *(f32*)(*(u8**)(lbl_802B7CA0 + 0x16c0) + 0xc8);
            *(f32*)(r + 0x10) = *(f32*)(*(u8**)(lbl_802B7CA0 + 0x16c0) + 0xcc);
            r[0x14] = lbl_802FEFAC[0];
            r[0x15] = lbl_802FEFAC[1];
            r[0x16] = lbl_802FEFAC[2];
        }
    }
}

extern "C" void fn_80041740(void* self) {
    u8* p = (u8*)(*(VObj_80041740**)((u8*)self + 0x2c))->vf74(0);
    if (p != 0) {
        lbl_802FEFA8[3] = p[3];
        (*(VObj_80041740**)((u8*)self + 0x2c))->vf6C(0, lbl_802FEFA8);
    }
    if ((*(VObj_80041740**)((u8*)self + 0x34))->vf30() != 0) {
        u8* q = (u8*)(*(VObj_80041740**)((u8*)self + 0x34))->vf30();
        if (q[0] != 0) {
            q[0] = 2;
            *(f32*)(q + 4) = lbl_802FEE5C;
            *(f32*)(q + 8) = lbl_802FEE60;
            if (*(f32*)(q + 4) > *(f32*)(q + 8)) {
                *(f32*)(q + 4) = *(f32*)(q + 8);
            }
            *(f32*)(q + 0xc) = *(f32*)(*(u8**)(lbl_802B7CA0 + 0x16c0) + 0xc8);
            *(f32*)(q + 0x10) = *(f32*)(*(u8**)(lbl_802B7CA0 + 0x16c0) + 0xcc);
            q[0x14] = lbl_802FEF80[0];
            q[0x15] = lbl_802FEF80[1];
            q[0x16] = lbl_802FEF80[2];
        }
    }
}

extern u8 lbl_802FF00C[4];
extern s16 lbl_802FEFAC[3];
extern f32 lbl_802FEE74;
extern f32 lbl_802FEE78;
extern "C" void fn_80041854(void* self) {
    u8* p = (u8*)(*(VObj_80041740**)((u8*)self + 0x2c))->vf74(0);
    if (p != 0) {
        lbl_802FF00C[3] = p[3];
        (*(VObj_80041740**)((u8*)self + 0x2c))->vf6C(0, lbl_802FF00C);
    }
    if ((*(VObj_80041740**)((u8*)self + 0x34))->vf30() != 0) {
        u8* q = (u8*)(*(VObj_80041740**)((u8*)self + 0x34))->vf30();
        if (q[0] != 0) {
            q[0] = 2;
            *(f32*)(q + 4) = lbl_802FEE74;
            *(f32*)(q + 8) = lbl_802FEE78;
            if (*(f32*)(q + 4) > *(f32*)(q + 8)) {
                *(f32*)(q + 4) = *(f32*)(q + 8);
            }
            *(f32*)(q + 0xc) = *(f32*)(*(u8**)(lbl_802B7CA0 + 0x16c0) + 0xc8);
            *(f32*)(q + 0x10) = *(f32*)(*(u8**)(lbl_802B7CA0 + 0x16c0) + 0xcc);
            q[0x14] = lbl_802FEFAC[0];
            q[0x15] = lbl_802FEFAC[1];
            q[0x16] = lbl_802FEFAC[2];
        }
    }
}

extern u8 lbl_802FF030[8];
extern u8 lbl_802FF038[4];
extern "C" void fn_80041968(void* self) {
    u8* p = (u8*)(*(VObj_80041AC4**)((u8*)self + 0x2c))->vf68(0);
    if (p != 0) {
        *(s16*)(lbl_802FF030 + 6) = *(s16*)(p + 6);
        (*(VObj_80041AC4**)((u8*)self + 0x2c))->vf60(0, lbl_802FF030);
    }
    u8* q = (u8*)(*(VObj_80041740**)((u8*)self + 0x2c))->vf74(0);
    if (q != 0) {
        lbl_802FF038[3] = q[3];
        (*(VObj_80041740**)((u8*)self + 0x2c))->vf6C(0, lbl_802FF038);
    }
    if ((*(VObj_80041740**)((u8*)self + 0x34))->vf30() != 0) {
        u8* r = (u8*)(*(VObj_80041740**)((u8*)self + 0x34))->vf30();
        if (r[0] != 0) {
            r[0] = 2;
            *(f32*)(r + 4) = lbl_802FEE74;
            *(f32*)(r + 8) = lbl_802FEE78;
            if (*(f32*)(r + 4) > *(f32*)(r + 8)) {
                *(f32*)(r + 4) = *(f32*)(r + 8);
            }
            *(f32*)(r + 0xc) = *(f32*)(*(u8**)(lbl_802B7CA0 + 0x16c0) + 0xc8);
            *(f32*)(r + 0x10) = *(f32*)(*(u8**)(lbl_802B7CA0 + 0x16c0) + 0xcc);
            r[0x14] = lbl_802FEFAC[0];
            r[0x15] = lbl_802FEFAC[1];
            r[0x16] = lbl_802FEFAC[2];
        }
    }
}

extern "C" void fn_80041AC4(void* self) {
    s16* p = (s16*)(*(VObj_80041AC4**)((u8*)self + 0x2c))->vf68(0);
    if (p != 0) {
        *(s16*)((u8*)&lbl_802FF04C + 6) = p[3];
        (*(VObj_80041AC4**)((u8*)self + 0x2c))->vf60(0, &lbl_802FF04C);
    }
}

extern "C" void* fn_80041B34(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_802469E8;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void* fn_800401AC(void* param_1, s16 param_2) {
    if (param_1 != nullptr) {
        *(void**)param_1 = lbl_80246AF4;
        fn_801E0D40((char*)param_1 + 0x20, &fn_8000CEC4, 0xc, 0x8);
        if (param_1 != nullptr) {
            *(void**)param_1 = lbl_80299A8C;
        }
        if (param_2 > 0) {
            fn_8015AB1C(param_1);
        }
    }
    return param_1;
}

extern "C" void* fn_80040230(void* param_1, s16 param_2) {
    if (param_1 != nullptr) {
        *(void**)param_1 = lbl_80246B28;
        fn_801E0D40((char*)param_1 + 0x10, &fn_8000CEC4, 0xc, 0x2);
        if (param_1 != nullptr) {
            *(void**)param_1 = lbl_80299A8C;
        }
        if (param_2 > 0) {
            fn_8015AB1C(param_1);
        }
    }
    return param_1;
}

extern "C" void fn_800402B4(void) {
    extern void* lbl_802BF110[];
    if (lbl_802BF110[2] != nullptr) {
        ((VObj_800402B4*)lbl_802BF110[2])->m2(1);
    }
    lbl_802BF110[2] = nullptr;
}

extern "C" void* fn_80040308(void* param_1, s16 param_2) {
    if (param_1 != nullptr) {
        *(void**)param_1 = lbl_80246ABC;
        fn_801E0D40((char*)param_1 + 0x18, &fn_8003CC2C, 0x38, 0x64);
        if (param_1 != nullptr) {
            *(void**)param_1 = lbl_80299A8C;
        }
        if (param_2 > 0) {
            fn_8015AB1C(param_1);
        }
    }
    return param_1;
}

extern "C" void* fn_8004038C(void* param_1, s16 param_2) {
    if (param_1 != nullptr) {
        *(void**)param_1 = lbl_80246A88;
        fn_801E0D40((char*)param_1 + 0x14, &fn_8003CCB4, 0x38, 0x64);
        if (param_1 != nullptr) {
            *(void**)param_1 = lbl_80299A8C;
        }
        if (param_2 > 0) {
            fn_8015AB1C(param_1);
        }
    }
    return param_1;
}

extern void* lbl_802BF104[];
extern "C" void fn_80040410(void) {
    extern void* lbl_802BF104[];
    if (lbl_802BF104[2] != nullptr) {
        ((VObj_800402B4*)lbl_802BF104[2])->m2(1);
    }
    lbl_802BF104[2] = nullptr;
}

extern "C" void* fn_80040464(void* param_1, s16 param_2) {
    if (param_1 != nullptr) {
        *(void**)param_1 = lbl_80246A20;
        fn_801E0D40((char*)param_1 + 0x18, &fn_8003CE80, 0x38, 0x96);
        if (param_1 != nullptr) {
            *(void**)param_1 = lbl_80299A8C;
        }
        if (param_2 > 0) {
            fn_8015AB1C(param_1);
        }
    }
    return param_1;
}

extern "C" void fn_800404E8(void) {
    extern void* lbl_802BF0F4[];
    if (lbl_802BF0F4[3] != nullptr) {
        register void** vtable = *(void***)lbl_802BF0F4[3];
        void (*fn)(void*, s16) = (void (*)(void*, s16))vtable[4];
        fn(lbl_802BF0F4[3], 1);
    }
    lbl_802BF0F4[3] = nullptr;
}

extern "C" void* fn_8004053C(void* param_1, s16 param_2) {
    if (param_1 != nullptr) {
        *(void**)param_1 = lbl_80246A54;
        fn_801E0D40((char*)param_1 + 0x20, &fn_8003CD98, 0x2c, 0x64);
        if (param_1 != nullptr) {
            *(void**)param_1 = lbl_80299A8C;
        }
        if (param_2 > 0) {
            fn_8015AB1C(param_1);
        }
    }
    return param_1;
}

extern "C" void fn_800405C0(void) {
    extern void* lbl_802BF128[];
    void* obj = lbl_802BF128[2];
    if (obj != nullptr) {
        fn_801E0D40(obj, &fn_80040628, 0x34, 0x1e);
        fn_8015AB1C(obj);
    }
    lbl_802BF128[2] = nullptr;
}

extern "C" void fn_8003FBA4(s16 param_1, s16 param_2, s16 param_3, f32 factor) {
    f32 d1 = (f32)param_1 * factor;
    f32 d2 = (f32)param_2 * factor;
    f32 d3 = (f32)param_3 * factor;

    lbl_802FEFB4[0] = (s16)(s32)d1;
    lbl_802FEFB4[1] = (s16)(s32)d2;
    lbl_802FEFB4[2] = (s16)(s32)d3;
}

extern s16 lbl_802FEFBC[3];
// Stores an environment colour offset: red, green and blue, each scaled by ratio.
extern "C" void fn_8003FC40(s16 red, s16 green, s16 blue, f32 ratio) {
    f32 scaledRed = (f32)red * ratio;
    f32 scaledGreen = (f32)green * ratio;
    f32 scaledBlue = (f32)blue * ratio;

    lbl_802FEFBC[0] = (s16)(s32)scaledRed;
    lbl_802FEFBC[1] = (s16)(s32)scaledGreen;
    lbl_802FEFBC[2] = (s16)(s32)scaledBlue;
}

extern s16 sBgAddColAmb[3];
// Sets the color added to the background's ambient light: red, green and blue, each scaled by ratio.
extern "C" void dKy_bg_addcol_amb_set(s16 red, s16 green, s16 blue, f32 ratio) {
    f32 scaledRed = (f32)red * ratio;
    f32 scaledGreen = (f32)green * ratio;
    f32 scaledBlue = (f32)blue * ratio;

    sBgAddColAmb[0] = (s16)(s32)scaledRed;
    sBgAddColAmb[1] = (s16)(s32)scaledGreen;
    sBgAddColAmb[2] = (s16)(s32)scaledBlue;
}

extern s16 lbl_802FEFCC[3];
extern "C" void fn_8003FD78(s16 param_1, s16 param_2, s16 param_3, f32 factor) {
    f32 d1 = (f32)param_1 * factor;
    f32 d2 = (f32)param_2 * factor;
    f32 d3 = (f32)param_3 * factor;

    lbl_802FEFCC[0] = (s16)(s32)d1;
    lbl_802FEFCC[1] = (s16)(s32)d2;
    lbl_802FEFCC[2] = (s16)(s32)d3;
}

extern s16 lbl_802FEFD4[3];
extern "C" void fn_8003FE14(s16 param_1, s16 param_2, s16 param_3, f32 factor) {
    f32 d1 = (f32)param_1 * factor;
    f32 d2 = (f32)param_2 * factor;
    f32 d3 = (f32)param_3 * factor;

    lbl_802FEFD4[0] = (s16)(s32)d1;
    lbl_802FEFD4[1] = (s16)(s32)d2;
    lbl_802FEFD4[2] = (s16)(s32)d3;
}

extern s16 lbl_802FEFDC[3];
extern "C" void fn_8003FEB0(s16 param_1, s16 param_2, s16 param_3, f32 factor) {
    f32 d1 = (f32)param_1 * factor;
    f32 d2 = (f32)param_2 * factor;
    f32 d3 = (f32)param_3 * factor;

    lbl_802FEFDC[0] = (s16)(s32)d1;
    lbl_802FEFDC[1] = (s16)(s32)d2;
    lbl_802FEFDC[2] = (s16)(s32)d3;
}

extern s16 lbl_802FEFE4[3];
extern "C" void fn_8003FF4C(s16 param_1, s16 param_2, s16 param_3, f32 factor) {
    f32 d1 = (f32)param_1 * factor;
    f32 d2 = (f32)param_2 * factor;
    f32 d3 = (f32)param_3 * factor;

    lbl_802FEFE4[0] = (s16)(s32)d1;
    lbl_802FEFE4[1] = (s16)(s32)d2;
    lbl_802FEFE4[2] = (s16)(s32)d3;
}

extern s16 lbl_802FEFEC[3];
extern "C" void fn_8003FFE8(s16 param_1, s16 param_2, s16 param_3, f32 factor) {
    f32 d1 = (f32)param_1 * factor;
    f32 d2 = (f32)param_2 * factor;
    f32 d3 = (f32)param_3 * factor;

    lbl_802FEFEC[0] = (s16)(s32)d1;
    lbl_802FEFEC[1] = (s16)(s32)d2;
    lbl_802FEFEC[2] = (s16)(s32)d3;
}

extern s16 lbl_802FEFF4[3];
extern "C" void fn_80040084(s16 param_1, s16 param_2, s16 param_3, f32 factor) {
    f32 d1 = (f32)param_1 * factor;
    f32 d2 = (f32)param_2 * factor;
    f32 d3 = (f32)param_3 * factor;

    lbl_802FEFF4[0] = (s16)(s32)d1;
    lbl_802FEFF4[1] = (s16)(s32)d2;
    lbl_802FEFF4[2] = (s16)(s32)d3;
}