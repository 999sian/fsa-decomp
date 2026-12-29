#include "types.h"

struct NaviPadRecorder {
    virtual void v0();
    virtual void read(s8* status);
    virtual void write(s8* status);
    u8 active;
};
extern "C" void fn_801192D8(char*, s32, u8, u8, u16, u32);
struct Palette_80118C44 {
    u8 data[0x18];
    Palette_80118C44(s32 slot, int fmt, int alpha, int count, u32 table) {
        fn_801192D8((char*)this, slot, fmt, alpha, count, table);
    }
};
#include <dolphin/gx/GXFifo.h>
#include <cstring>
#include <stdarg.h>

extern "C" void fn_801DCCA0(s32);
extern "C" void fn_801DAF24(s32);
extern "C" void fn_801DEA4C(s32);
extern "C" void fn_801DE8B0(s32, s32, s32, s32);
extern "C" void fn_801DCCDC(s32, s32, s32, s32, s32, s32, s32);
extern "C" void fn_801DE310(s32, s32);
extern "C" void fn_801DEDBC(s32, s32, s32, s32);
extern "C" void fn_801DA39C(s32, s32, s32, s32, s32);
extern "C" void fn_801DA364(void);
extern "C" void fn_801D9F18(s32, s32);
#include <dolphin/gx/GXStruct.h>
#include "std/math.h"
extern "C" void GXSetNumChans(s32);
extern "C" void GXSetNumTevStages(s32);
extern "C" void GXSetNumTexGens(s32);
extern "C" void GXSetTevOrder(s32, s32, s32, s32);
extern "C" void GXSetChanCtrl(s32, s32, s32, s32, s32, s32, s32);
extern "C" void GXSetTevColor(s32, GXColor);
extern "C" void GXSetTevColorIn(s32, s32, s32, s32, s32);
extern "C" void GXSetTevAlphaIn(s32, s32, s32, s32, s32);
extern "C" void GXSetTevColorOp(s32, s32, s32, s32, s32, s32);
extern "C" void GXSetTevAlphaOp(s32, s32, s32, s32, s32, s32);
extern "C" void GXSetBlendMode(s32, s32, s32, s32);
extern "C" void GXClearVtxDesc(void);

// JUtility::TColor (JSystem/JUtility/TColor.h can't be included next to this file's GX prototypes)
struct NaviTColor : public GXColor {
    NaviTColor(const NaviTColor& other) { *(u32*)&r = *(u32*)&other.r; }
    operator u32() const { return *(u32*)&r; }
};

extern "C" void fn_8011C280(int);

extern void* lbl_80290080[];
extern u8 lbl_802FF2A0;
extern u8* lbl_802FF2A4;
extern void* JKRHeap_sSystemHeap;
extern "C" void* JKRHeap_alloc(void*, s32, s32);
extern "C" void* GXInit(void*, s32);
extern "C" void fn_801D97E0(void*, void*, void*);

// JUTFont's virtual functions (JSystem/JUtility/JUTFont.h can't be included next to this file's GX prototypes)
struct VFont_801197E4 {
    virtual void v0();
    virtual void setGX();
    virtual void setGX2();
    virtual f32 drawChar_scale(f32 x, f32 y, f32 w, f32 h, int chr, bool flag);
    virtual int getLeading();
    virtual int getAscent();
    virtual int getDescent();
    virtual int getHeight();
    virtual int getWidth();
    virtual void getWidthEntry(int chr, void* width);
    virtual int getCellWidth();
    virtual int getCellHeight();
    virtual int getFontType();
    virtual void* getResFont();
    virtual bool isLeadByte(int chr);
    virtual void loadImage(int code, int texMap);
    virtual void setBlock();
};

struct VObj_8011A74C {
    virtual void v0(void);
    virtual void v1(void);
    virtual void v2(void);
    virtual void v3(void);
    virtual void v4(void);
    virtual void v5(void);
    virtual void v6(void);
    virtual u32 v7(void);
    virtual u32 v8(void);
    virtual void v9(s32 a, void* c);
    virtual void v10(void);
    virtual void v11(void);
    virtual void v12(void);
    virtual void v13(void);
    virtual void v14(void);
    virtual void v15(s32 a, void* b);
};
extern "C" void fn_8011C3AC(void* param_1, s32 a, s32 b, s32 c);
extern "C" void fn_8011BF04(void* a, void* b);
extern u8 lbl_802C5FC8[];
extern u8 lbl_802C5FF8[];
extern s32 lbl_802FF2E0;
extern u32 lbl_802FF2E4;
extern "C" s32 fn_8011A7C8(void* a, s32 b);
extern "C" void* fn_8015A90C(u32);
extern "C" void fn_8011AC74(void*, int, int, int, int);
extern void* JUTVideo_sManager;
extern void* lbl_802FF2B0;
extern void* JKRHeap_sCurrentHeap;
extern "C" BOOL fn_8011C3C8(u32);
extern "C" u16 fn_801194E4(void* param_1, char* param_2);
extern "C" int fn_801E6578(void* a, void* b);
extern u32* lbl_802C5FBC[];
extern "C" BOOL OSGetResetSwitchState(void);
extern f32 lbl_80301540;
extern u8 lbl_802FF2E8;
extern u8 lbl_802FF2E9;
extern s32 lbl_802FF2EC;
extern s32 lbl_802FF2D8;
extern void (*lbl_802FF2D4)(s32, s32);
extern u8 lbl_802FF2B8;
extern u8 lbl_802FF2BC[4];
extern u8 lbl_802FF2CC[4];
extern "C" void fn_8011BF78(s32 chan, u8 stop);
extern u32 lbl_802FF2D0;
extern u32 lbl_80290128[];
extern "C" void PADControlMotor(s32, u32);
extern "C" void fn_801CE100(long chan, unsigned long command);
extern s32 lbl_802FF2C4;
extern u32 lbl_8029016C[];
extern "C" void fn_801CE1B8(int);
extern "C" void fn_801CE970(int);
extern "C" void fn_801CDCB0(void);
extern "C" void fn_80166C70(void*);
extern "C" void fn_80166FC4(void*, void*);
extern "C" void fn_80166B70(void*, int);
extern "C" void fn_8015D0B8(void*, int);

extern "C" void fn_80166C08(void*, int);
extern "C" void fn_8015AB1C(void*);
extern "C" void fn_801670D0(int, void*, int);
extern "C" void fn_80118B58(void*, int, int);

extern "C" void fn_8015AB40(void*);
extern "C" void fn_801DD5E0(void* p, u32 a, u32 b, u16 c);
extern "C" void fn_801196E0(void*);
extern "C" void fn_80118E24(void* a, void* b, void* c, s32 d);
extern "C" void fn_80119004(void* p);
extern "C" void fn_801190F4(void* p, u8 v);
extern "C" void fn_8011972C(void* p, u8* src);
extern "C" bool fn_80119AD4(void*, void*, void*);
extern "C" void fn_80119C0C(u8* self);
extern "C" void* fn_8015AAB0(u32 size, void* heap, int align);
extern "C" void fn_80119A04(void*);
extern "C" void fn_80119A28(void*);
extern u8 lbl_802900DC[];
extern u8 lbl_80283F48[];
extern "C" void fn_801193D8(u8* self, u16* table);
extern "C" int fn_80119318(u8* self);
extern "C" void fn_801DD58C(void*, s32);
extern "C" void fn_801DD618(void* p, u32 id);
extern "C" void fn_80007AB8(const char*, int, const char*, ...);
extern char lbl_80290040[];
extern char lbl_80290050[];
extern void* lbl_80286A4C[];

// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x80118310-0x8011c4b8 (86 functions). split_file divides it into the game's real files.

extern "C" void fn_80166C08(void*, int);
extern "C" void fn_8015AB1C(void*);
extern "C" void fn_801670D0(int, void*, int);
extern "C" void fn_80118B58(void*, int, int);
// Zero vector at the start of this file's .rodata, before fn_80118378's initialisers.
extern const f32 lbl_801FDBC0[3] = { 0.0f, 0.0f, 0.0f };

extern "C" double fn_801E9EE8(double);
extern "C" void fn_801C69EC(const void* a, const void* b, void* out);
extern "C" void fn_801C692C(const void* src, void* dst);
extern "C" void* fn_80118310(void* param_1, s16 param_2) {
    if (param_1) {
        fn_80166C08(param_1, 0);
        if (param_2 > 0) {
            fn_8015AB1C(param_1);
        }
    }
    return param_1;
}

extern "C" void fn_80118364(void* param_1) {
    *(float*)((char*)param_1 + 0x54) = 1.0f;
    *(float*)((char*)param_1 + 0x58) = 100000.0f;
}

#pragma push
#pragma use_lmw_stmw off
extern "C" void fn_80118378(void* self) {
    struct Vec3 {
        f32 x, y, z;
    };
    struct Clipper {
        void* vtbl;
        Vec3 mLeftPlane;
        Vec3 mRightPlane;
        Vec3 mTopPlane;
        Vec3 mBottomPlane;
        u8 pad34[0x18];
        f32 mFovY;
        f32 mAspect;
        f32 mNear;
        f32 mFar;
    };
    Clipper* c = (Clipper*)self;
    f32 y = c->mNear * (f32)fn_801E9EE8(0.017453293f * (0.5f * c->mFovY));
    f32 x = c->mAspect * y;
    Vec3 bottomLeft = { -x, -y, -c->mNear };
    Vec3 topLeft = { -x, y, -c->mNear };
    Vec3 topRight = { x, y, -c->mNear };
    Vec3 bottomRight = { x, -y, -c->mNear };
    fn_801C69EC(&topLeft, &bottomLeft, &c->mLeftPlane);
    fn_801C69EC(&topRight, &topLeft, &c->mRightPlane);
    fn_801C69EC(&bottomRight, &topRight, &c->mTopPlane);
    fn_801C69EC(&bottomLeft, &bottomRight, &c->mBottomPlane);
    fn_801C692C(&c->mLeftPlane, &c->mLeftPlane);
    fn_801C692C(&c->mRightPlane, &c->mRightPlane);
    fn_801C692C(&c->mTopPlane, &c->mTopPlane);
    fn_801C692C(&c->mBottomPlane, &c->mBottomPlane);
}
#pragma pop

extern "C" void PSMTXMultVec(void*, void*, void*);
#pragma push
#pragma fp_contract off
extern "C" s32 fn_801184E8(void* self, void* mtx, void* pt, f32 radius) {
    struct Vec3 {
        f32 x, y, z;
    };
    struct Clipper {
        void* vtbl;
        Vec3 mLeftPlane;
        Vec3 mRightPlane;
        Vec3 mTopPlane;
        Vec3 mBottomPlane;
        u8 pad34[0x20];
        f32 mNear;
        f32 mFar;
    };
    Clipper* c = (Clipper*)self;
    Vec3 viewPos;
    PSMTXMultVec(mtx, pt, &viewPos);
    if (-viewPos.z < c->mNear - radius) {
        return 1;
    }
    if (-viewPos.z > c->mFar + radius) {
        return 1;
    }
    if (viewPos.x * c->mLeftPlane.x + viewPos.y * c->mLeftPlane.y + viewPos.z * c->mLeftPlane.z > radius) {
        return 1;
    }
    if (viewPos.x * c->mRightPlane.x + viewPos.y * c->mRightPlane.y + viewPos.z * c->mRightPlane.z > radius) {
        return 1;
    }
    if (viewPos.x * c->mTopPlane.x + viewPos.y * c->mTopPlane.y + viewPos.z * c->mTopPlane.z > radius) {
        return 1;
    }
    if (viewPos.x * c->mBottomPlane.x + viewPos.y * c->mBottomPlane.y + viewPos.z * c->mBottomPlane.z > radius) {
        return 1;
    }
    return 0;
}
#pragma pop
extern "C" BOOL fn_801189F4(void);
extern "C" BOOL fn_801189F4(void)
{
    return TRUE;
}

extern "C" void fn_801189FC(char *param_1, int param_2, int param_3, int param_4) {
    fn_801670D0(param_2, param_1, 1);
    fn_801670D0(param_2, param_1 + 1, 1);
    fn_801670D0(param_2, param_1 + 2, (u32)(u8)param_1[1]);
    
    u8 b0 = (u8)param_1[0];
    if ((unsigned)b0 == 2 || (unsigned)b0 == 3 || (unsigned)b0 == 4) {
        register u8 b1 = (u8)param_1[1];
        param_1[b1 + 2] = 0;
    }
    fn_80118B58(param_1, param_3, param_4);
}

extern "C" void fn_80118AB4(char *param_1, char *param_2, int param_3, int param_4) {
    u8 byte1 = (u8)param_2[1];
    u8 byte0 = (u8)param_2[0];
    param_1[0] = (char)byte0;
    param_1[1] = (char)byte1;
    
    u8 stored_byte1 = (u8)param_1[1];
    if (stored_byte1 != 0) {
        memcpy(param_1 + 2, param_2 + 2, stored_byte1);
    }
    
    u8 stored_byte0 = (u8)param_1[0];
    if (stored_byte0 == 2 || stored_byte0 == 3 || stored_byte0 == 4) {
        u8 b1 = (u8)param_1[1];
        param_1[b1 + 2] = 0;
    }
    fn_80118B58(param_1, param_3, param_4);
}

extern "C" void* fn_80118BD0(u8* p, s16 n) {
    if (p) {
        if (p[0x3b] & 1) {
            fn_8015AB40(*(void**)(p + 0x3c));
        }
        if (p[0x3b] & 2) {
            fn_8015AB1C(*(void**)(p + 0x28));
        }
        if (n > 0) {
            fn_8015AB1C(p);
        }
    }
    return p;
}

extern "C" void fn_80118F5C(u8*, void*);
extern "C" void fn_80118C44(u8* p, u8* img, u8 lutID) {
    if (img && lutID < 16) {
        u8*& info = *(u8**)(p + 0x20);
        Palette_80118C44*& palette = *(Palette_80118C44**)(p + 0x28);
        info = img;
        *(u8**)(p + 0x24) = info + *(u32*)(info + 0x1c);
        if (!*(u32*)(info + 0x1c))
            *(u8**)(p + 0x24) = info + 0x20;
        *(void**)(p + 0x2c) = 0;
        p[0x3a] = 0;
        p[0x30] = info[6];
        p[0x31] = info[7];
        p[0x32] = info[0x14];
        p[0x33] = info[0x15];
        *(s16*)(p + 0x34) = (s8)info[0x16];
        *(s16*)(p + 0x36) = (s8)info[0x17];
        *(s16*)(p + 0x38) = *(s16*)(info + 0x1a);
        u16 count = *(u16*)(info + 0xa);
        if (!count) {
            fn_80119004(p);
            return;
        }
        int slot = count > 256 ? lutID % 4 + 16 : lutID;
        if (!palette || !(p[0x3b] & 2)) {
            palette = new Palette_80118C44(slot, info[9], info[1], *(volatile u16*)(info + 0xa), (u32)info + *(u32*)(info + 0xc));
            p[0x3b] = (p[0x3b] & 1) | 2;
        } else {
            fn_801192D8((char*)palette, slot, info[9], info[1], *(u16*)(info + 0xa), (u32)info + *(u32*)(info + 0xc));
        }
        fn_80118F5C(p, palette);
    }
}

extern "C" void fn_80118DF0(void* a, void* b, u8* c) {
    fn_80118E24(a, b, c, c != 0 ? c[0xc] : 0);
}

extern "C" void fn_80118FB4(u8*);
extern "C" void fn_801192D8(char*, s32, u8, u8, u16, u32);
extern "C" void fn_80118E24(void* a, void* b, void* c, s32 slot) {
    u8* p = (u8*)a;
    
    if (b) {
        u8*& img = *(u8**)(p + 0x20);
        img = (u8*)b;
        *(u8**)(p + 0x24) = img + *(u32*)(img + 0x1c);
        if (!*(u32*)(img + 0x1c)) *(u8**)(p + 0x24) = img + 0x20;
        if (p[0x3b] & 2) fn_8015AB1C(*(void**)(p + 0x28));
        *(void**)(p + 0x28) = ((u8*)c);
        p[0x3b] &= 1;
        *(u32*)(p + 0x2c) = 0;
        if (((u8*)c)) {
            p[0x3a] = slot;
            if (slot != ((u8*)c)[12]) {
                u32 count = *(u16*)((u8*)c + 20);
                u8 format = ((u8*)c)[13];
                fn_801192D8((char*)((u8*)c), slot, format, ((u8*)c)[22], count, *(u32*)(((u8*)c) + 16));
            }
        }
        p[48] = img[6];
        p[49] = img[7];
        p[50] = img[20];
        p[51] = img[21];
        *(s16*)(p + 52) = (s8)img[22];
        *(s16*)(p + 54) = (s8)img[23];
        u8* data = img;
        *(s16*)(p + 56) = *(s16*)(data + 26);
        fn_80118FB4(p);
    }
}

extern "C" void fn_80118F5C(u8* p, void* b) {
    if (*(u8*)(*(u8**)(p + 0x20) + 8) != 0) {
        if (b == 0 && *(void**)(p + 0x28) != 0) {
            *(void**)(p + 0x2c) = *(void**)(p + 0x28);
        } else {
            *(void**)(p + 0x2c) = b;
        }
        fn_801190F4(p, (*(u8**)(p + 0x2c))[0xc]);
    }
}

extern "C" void fn_80118FB4(u8* p) {
    if (*(u16*)(*(u8**)(p + 0x20) + 0xa) == 0) {
        fn_80119004(p);
    } else if (*(void**)(p + 0x28) != 0) {
        *(void**)(p + 0x2c) = *(void**)(p + 0x28);
        fn_801190F4(p, (*(u8**)(p + 0x2c))[0xc]);
    }
}

extern "C" void fn_801DCFB8(void* p, void* data, u16 w, u16 h, u8 fmt, u8 a, u8 b, u32 c);
extern "C" void fn_801DD24C(void* p, u8 a, u8 b, u8 c, u8 d, u8 e, f32 x, f32 y, f32 z);
extern "C" void fn_80119004(void* p) {
    u8* self = (u8*)p;
    u8* img = *(u8**)(self + 0x20);
    u32 c = img[0x10] != 0;
    u32 off = *(u32*)(img + 0x1c) ? *(u32*)(img + 0x1c) : 0x20;
    fn_801DCFB8(self, img + off, *(u16*)(img + 2), *(u16*)(img + 4), img[0], self[0x30], self[0x31], c);
    img = *(u8**)(self + 0x20);
    fn_801DD24C(self, self[0x32], self[0x33], img[0x12], img[0x11], img[0x13],
                0.125f * *(u16*)(self + 0x34), 0.125f * *(u16*)(self + 0x36), *(s16*)(self + 0x38) / 100.0f);
}

extern "C" void fn_801DD204(void* p, u8* data, u16 w, u16 h, u8 fmt, u8 a, u8 b, u32 c, u8 d);
extern "C" void fn_801190F4(void* p, u8 v) {
    u8* self = (u8*)p;
    u8* img = *(u8**)(self + 0x20);
    u32 c = img[0x10] != 0;
    f32 z, x, y;
    self[0x3a] = v;
    img = *(u8**)(self + 0x20);
    u32 off = *(u32*)(img + 0x1c) ? *(u32*)(img + 0x1c) : 0x20;
    fn_801DD204(self, img + off, *(u16*)(img + 2), *(u16*)(img + 4), img[0], self[0x30], self[0x31], c, v);
    z = *(s16*)(self + 0x38) / 100.0f;
    x = *(u16*)(self + 0x34) * 0.125f;
    y = *(u16*)(self + 0x36) * 0.125f;
    img = *(u8**)(self + 0x20);
    fn_801DD24C(self, self[0x32], self[0x33], img[0x12], img[0x11], img[0x13], x, y, z);
}

extern "C" void fn_801191F0(u8* param_1, s32 param_2) {
    u8* p = *(u8**)(param_1 + 0x2c);
    if (p != 0) {
        fn_80119318(p);
    }
    fn_801DD58C(param_1, param_2);
}

extern "C" void fn_80119240(u8* self, u8 param_2, u8* param_3) {
    if (param_3 == 0) {
        fn_80007AB8(lbl_80290040, 0x23, lbl_80290050);
    }
    self[0xc] = param_2;
    self[0xd] = param_3[0];
    self[0x16] = param_3[1];
    *(u16*)(self + 0x14) = *(u16*)(param_3 + 2);
    *(u8**)(self + 0x10) = param_3 + 0x20;
    fn_801DD5E0(self, *(u32*)(self + 0x10), self[0xd], *(u16*)(self + 0x14));
}

extern "C" void fn_801192D8(char* param_1, s32 param_2, u8 param_3, u8 param_4, u16 param_5, u32 param_6) {
    param_1[0xc] = param_2;
    param_1[0xd] = param_3;
    param_1[0x16] = param_4;
    *(u16*)(param_1 + 0x14) = param_5;
    *(u32*)(param_1 + 0x10) = param_6;
    fn_801DD5E0(param_1, *(u32*)(param_1 + 0x10), *(u8*)(param_1 + 0xd), *(u16*)(param_1 + 0x14));
}

extern "C" void fn_801DD618(void* p, u32 id);
extern void* lbl_80286A4C[];
extern char lbl_80290040[];
extern char lbl_80290050[];
extern "C" void fn_80007AB8(const char*, int, const char*, ...);
extern "C" int fn_80119318(u8* self) {
    u32 x = *(u16*)(self + 0x14);
    u32 r = (-x | x) >> 31;
    if (r != 0) {
        fn_801DD618(self, self[0xc]);
    }
    return r;
}

extern "C" void* fn_8011935C(u8* self) {
    *(void**)self = lbl_80286A4C;
    fn_801193D8(self, 0);
    return self;
}

extern "C" void* fn_8011939C(u8* self, u16* table) {
    *(void**)self = lbl_80286A4C;
    fn_801193D8(self, table);
    return self;
}

extern "C" void fn_801193D8(u8* self, u16* table) {
    *(u16**)(self + 4) = table;
    if (table != NULL) {
        *(u16*)(self + 0xc) = table[0];
        *(u8**)(self + 8) = (u8*)table + *(u16*)(self + 0xc) * 4 + 4;
    } else {
        *(u16*)(self + 0xc) = 0;
        *(u32*)(self + 8) = 0;
    }
}

#pragma use_lmw_stmw off
extern "C" s32 fn_80119414(u8* self, char* name) {
    u16 count;
    u16 hash;
    u8* table;
    u16* entry = (u16*)(*(u8**)(self + 4) + 4);
    u16 i;
    hash = fn_801194E4(self, name);
    table = *(u8**)(self + 4);
    count = *(u16*)(self + 0xc);
    for (i = 0; i < count; entry += 2, i++) {
        if (*entry == hash && fn_801E6578(table + *(u16*)(table + i * 4 + 6), name) == 0) {
            return i;
        }
    }
    return -1;
}
#pragma use_lmw_stmw reset
extern "C" int fn_801E6578(void* a, void* b);
extern "C" u16 fn_801194E4(void* param_1, char* param_2);
extern "C" void* fn_801194B4(u8* self, u16 idx) {
    if (idx < *(u16*)(self + 0xc)) {
        u8* table = *(u8**)(self + 4);
        u16* e = (u16*)(table + idx * 4);
        return table + e[3];
    }
    return NULL;
}

extern "C" u16 fn_801194E4(void* param_1, char* param_2) {
    s32 hash = 0;
    while (*param_2 != 0) {
        hash = hash * 3 + *param_2++;
    }
    return hash;
}

extern "C" void* fn_80119514(u8* p, s32 size) {
	*(void**)p = lbl_80290080;
	*(s32*)(p + 0xc) = (size + 0x1f) & ~0x1f;
	if (lbl_802FF2A0 != 0) {
		*(void**)(p + 4) = JKRHeap_alloc(JKRHeap_sSystemHeap, *(s32*)(p + 0xc) + 0x80, 0x20);
		*(u8**)(p + 8) = *(u8**)(p + 4) + 0x80;
		GXInitFifoBase(*(GXFifoObj**)(p + 4), *(void**)(p + 8), *(u32*)(p + 0xc));
		fn_801D97E0(*(void**)(p + 4), *(void**)(p + 8), *(void**)(p + 8));
	} else {
		*(void**)(p + 8) = JKRHeap_alloc(JKRHeap_sSystemHeap, *(s32*)(p + 0xc) + 0xa0, 0x20);
		*(s32*)(p + 8) = (*(s32*)(p + 8) + 0x1f) & ~0x1f;
		*(void**)(p + 4) = GXInit(*(void**)(p + 8), *(s32*)(p + 0xc));
		lbl_802FF2A0 = 1;
		lbl_802FF2A4 = p;
	}
	return p;
}

extern void* lbl_80290080[];
extern u8* lbl_802FF2A4;
extern u8 lbl_802FF2A8[5];
extern void* JKRHeap_sSystemHeap;
extern "C" void fn_801D9AFC(void*);
extern "C" void fn_801D9BF8(u8*, u8*, u8*, u8*, u8*);
extern "C" void fn_80159CB4(void*, void*);
#pragma use_lmw_stmw off
extern "C" void* fn_801195F0(u8* p, s16 del)
{
	if (p != nullptr) {
		*(void**)p = lbl_80290080;
		fn_801D9AFC(*(void**)(lbl_802FF2A4 + 4));
		do {
			fn_801D9BF8(&lbl_802FF2A8[0], &lbl_802FF2A8[1], &lbl_802FF2A8[2], &lbl_802FF2A8[3], &lbl_802FF2A8[4]);
		} while (lbl_802FF2A8[2] == 0);
		if (lbl_802FF2A4 == p) {
			lbl_802FF2A4 = nullptr;
		}
		fn_80159CB4(JKRHeap_sSystemHeap, *(void**)(p + 8));
		if (del > 0) {
			fn_8015AB1C(p);
		}
	}
	return p;
}
#pragma use_lmw_stmw reset

extern "C" void fn_801196B4(void* p) {
    char* c = (char*)p;
    *(void**)p = lbl_80283F48;
    *(s32*)(c + 0xc) = -1;
    *(s32*)(c + 0x10) = -1;
    *(s32*)(c + 0x14) = -1;
    *(s32*)(c + 0x18) = -1;
    *(u8*)(c + 0x4) = 0;
}

#pragma push
#pragma dont_inline on
extern "C" void fn_8011972C(void* p, u8* src) {
    u8* d = (u8*)p;
    u8 b0 = src[0];
    u8 b1 = src[1];
    d[0xc] = b0;
    u8 b2 = src[2];
    d[0xd] = b1;
    u8 b3 = src[3];
    d[0xe] = b2;
    d[0xf] = b3;
    d[0x10] = b0;
    d[0x11] = b1;
    d[0x12] = b2;
    d[0x13] = b3;
    d[0x14] = b0;
    d[0x15] = b1;
    d[0x16] = b2;
    d[0x17] = b3;
    d[0x18] = b0;
    d[0x19] = b1;
    d[0x1a] = b2;
    d[0x1b] = b3;
}
#pragma pop

extern "C" void fn_80119780(void* p, u8* a, u8* b) {
    u8* d = (u8*)p;
    u8 a0 = a[0];
    u8 a1 = a[1];
    d[0xc] = a0;
    d[0xd] = a1;
    u8 a2 = a[2];
    d[0xe] = a2;
    u8 a3 = a[3];
    d[0xf] = a3;
    d[0x10] = a0;
    d[0x11] = a1;
    d[0x12] = a2;
    d[0x13] = a3;
    u8 b0 = b[0];
    u8 b1 = b[1];
    d[0x14] = b0;
    d[0x15] = b1;
    u8 b2 = b[2];
    d[0x16] = b2;
    u8 b3 = b[3];
    d[0x17] = b3;
    d[0x18] = b0;
    d[0x19] = b1;
    d[0x1a] = b2;
    d[0x1b] = b3;
}

#pragma push
#pragma use_lmw_stmw off
extern "C" f32 fn_801197E4(VFont_801197E4* font, const u8* str, u32 len, bool flag, f32 x, f32 y, f32 w, f32 h) {
    f32 startX = x;
    for (; len > 0; len--, str++) {
        int chr = *str;
        if (font->isLeadByte(*str)) {
            str++;
            chr <<= 8;
            chr |= *str;
            len--;
        }
        x += font->drawChar_scale(x, y, w, h, chr, flag);
        flag = true;
    }
    return x - startX;
}
#pragma pop

extern "C" BOOL fn_80119A54(void* param_1, void* param_2, void* param_3);
#pragma dont_inline on
extern "C" void* fn_80119904(void* p, void* a, void* b) {
    fn_801196B4(p);
    *(void**)p = lbl_802900DC;
    fn_80119A28(p);
    fn_801196E0(p);
    fn_80119A54(p, a, b);
    return p;
}
#pragma dont_inline reset

extern "C" void fn_80123F9C(const char*);
extern const char lbl_80290090[];
extern "C" void* fn_80119978(void* param_1, s16 param_2) {
    if (param_1 != nullptr) {
        *(void**)param_1 = lbl_802900DC;
        if (((u8*)param_1)[4] != 0) {
            fn_80119A04(param_1);
            fn_80119A28(param_1);
            fn_801196E0(param_1);
        }
        if (param_1 != nullptr) {
            *(void**)param_1 = lbl_80283F48;
        }
        if (param_2 > 0) {
            fn_8015AB1C(param_1);
        }
    }
    return param_1;
}

extern "C" void fn_80119A04(void* param_1) {
    fn_8015AB40(*(void**)((u8*)param_1 + 0x50));
}

extern "C" void fn_80119A28(void* param_1) {
    u8* p = (u8*)param_1;
    *(u32*)(p + 0x48) = 0;
    *(u32*)(p + 0x50) = 0;
    *(u32*)(p + 0x54) = 0;
    *(u32*)(p + 0x58) = 0;
    *(u32*)(p + 0x5c) = 0;
    *(u32*)(p + 0x1c) = 0;
    *(u32*)(p + 0x20) = 0;
    *(s32*)(p + 0x44) = -1;
}

extern "C" BOOL fn_80119A54(void* param_1, void* param_2, void* param_3) {
    if (!fn_80119AD4(param_1, param_2, param_3)) {
        fn_8015AB40(*(void**)((u8*)param_1 + 0x50));
        *(u32*)((u8*)param_1 + 0x48) = 0;
        *(u32*)((u8*)param_1 + 0x50) = 0;
        *(u32*)((u8*)param_1 + 0x54) = 0;
        *(u32*)((u8*)param_1 + 0x58) = 0;
        *(u32*)((u8*)param_1 + 0x5c) = 0;
        *(u32*)((u8*)param_1 + 0x1c) = 0;
        *(u32*)((u8*)param_1 + 0x20) = 0;
        *(s32*)((u8*)param_1 + 0x44) = -1;
        fn_801196E0(param_1);
        *((u8*)param_1 + 4) = 0;
        return FALSE;
    }
    return TRUE;
}

extern "C" bool fn_80119AD4(void* self, void* resource, void* heap) {
    u8* p = (u8*)self;
    fn_80119A04(p);
    fn_80119A28(p);
    fn_801196E0(p);
    if (resource == nullptr) {
        return false;
    }
    *(void**)(p + 0x48) = resource;
    p[4] = true;
    fn_80119C0C(p);
    *(void***)(p + 0x50) = (void**)fn_8015AAB0((*(u16*)(p + 0x60) + *(u16*)(p + 0x62) + *(u16*)(p + 0x64)) * 4, heap, 0);
    void** blocks = *(void***)(p + 0x50);
    if (blocks == nullptr) {
        return false;
    }
    if (*(u16*)(p + 0x60) != 0) {
        *(void***)(p + 0x54) = blocks;
        blocks += *(u16*)(p + 0x60);
    }
    if (*(u16*)(p + 0x62) != 0) {
        *(void***)(p + 0x58) = blocks;
        blocks += *(u16*)(p + 0x62);
    }
    if (*(u16*)(p + 0x64) != 0) {
        *(void***)(p + 0x5c) = blocks;
    }
    ((VFont_801197E4*)self)->setBlock();
    return true;
}

extern "C" void fn_80119C0C(u8* self) {
    *(u16*)(self + 0x60) = 0;
    *(u16*)(self + 0x62) = 0;
    *(u16*)(self + 0x64) = 0;
    u8* block = *(u8**)(self + 0x48) + 0x20;
    for (u32 i = 0; i < *(u32*)(*(u8**)(self + 0x48) + 0xc); i++) {
        switch (*(s32*)block) {
        case 'INF1':
            break;
        case 'WID1':
            *(u16*)(self + 0x60) += 1;
            break;
        case 'GLY1':
            *(u16*)(self + 0x62) += 1;
            break;
        case 'MAP1':
            *(u16*)(self + 0x64) += 1;
            break;
        default:
            fn_80123F9C(lbl_80290090);
            break;
        }
        block += *(u32*)(block + 4);
    }
}

extern void* lbl_801FDC00[];
extern const char lbl_802900B0[];
#pragma push
#pragma use_lmw_stmw off
extern "C" void fn_80119D18(u8* self) {
    int widthNum = 0;
    int glyphNum = 0;
    int mapNum = 0;
    *(u16*)(self + 0x68) = 0xFFFF;
    u8* data = *(u8**)(self + 0x48) + 0x20;
    for (u32 i = 0; i < *(u32*)(*(u8**)(self + 0x48) + 0xc); i++, data += *(u32*)(data + 4)) {
        switch (*(s32*)data) {
        case 'INF1':
            *(u8**)(self + 0x4c) = data;
            *(void**)(self + 0x6c) = &lbl_801FDC00[*(u16*)(*(u8**)(self + 0x4c) + 8)];
            break;
        case 'WID1':
            (*(u8***)(self + 0x54))[widthNum] = data;
            widthNum++;
            break;
        case 'GLY1':
            (*(u8***)(self + 0x58))[glyphNum] = data;
            glyphNum++;
            break;
        case 'MAP1':
            (*(u8***)(self + 0x5c))[mapNum] = data;
            if (*(u16*)(self + 0x68) > *(u16*)((*(u8***)(self + 0x5c))[mapNum] + 0xa)) {
                *(u16*)(self + 0x68) = *(u16*)((*(u8***)(self + 0x5c))[mapNum] + 0xa);
            }
            mapNum++;
            break;
        default:
            fn_80123F9C(lbl_802900B0);
            break;
        }
    }
}
#pragma pop

extern "C" void fn_80119E5C(void) {
    fn_801DCCA0(1);
    fn_801DEA4C(1);
    fn_801DAF24(1);
    fn_801DE8B0(0, 0, 0, 4);
    fn_801DCCDC(4, 0, 0, 1, 0, 0, 2);
    fn_801DE310(0, 0);
    fn_801DEDBC(1, 4, 5, 0xf);
    fn_801DA39C(0, 9, 1, 3, 0);
    fn_801DA39C(0, 0xb, 1, 5, 0);
    fn_801DA39C(0, 0xd, 1, 2, 0xf);
    fn_801DA364();
    fn_801D9F18(9, 1);
    fn_801D9F18(0xb, 1);
    fn_801D9F18(0xd, 1);
}

extern "C" void fn_80119F54(VFont_801197E4* self, GXColor black, GXColor white) {
    if (*(u32*)&black == 0 && *(u32*)&white == 0xffffffff) {
        self->setGX();
        return;
    }
    GXSetNumChans(1);
    GXSetNumTevStages(2);
    GXSetNumTexGens(1);
    GXSetTevOrder(0, 0, 0, 0xff);
    GXSetChanCtrl(4, 0, 0, 1, 0, 0, 2);
    GXSetTevColor(1, black);
    GXSetTevColor(2, white);
    GXSetTevColorIn(0, 2, 4, 8, 0xf);
    GXSetTevAlphaIn(0, 1, 2, 4, 7);
    GXSetTevColorOp(0, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
    GXSetTevOrder(1, 0xff, 0xff, 4);
    GXSetTevColorIn(1, 0xf, 0, 0xa, 0xf);
    GXSetTevAlphaIn(1, 7, 0, 5, 7);
    GXSetTevColorOp(1, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(1, 0, 0, 0, 1, 0);
    GXSetBlendMode(1, 4, 5, 0xf);
    fn_801DA39C(0, 9, 1, 3, 0);
    fn_801DA39C(0, 0xb, 1, 5, 0);
    fn_801DA39C(0, 0xd, 1, 2, 0xf);
    GXClearVtxDesc();
    fn_801D9F18(9, 1);
    fn_801D9F18(0xb, 1);
    fn_801D9F18(0xd, 1);
}
extern "C" void fn_8011A5B8(VObj_8011A74C* param_1, s32 param_2, void* param_3, void* param_4) {
    if (param_4 != 0) {
        param_1->v9(param_2, param_4);
    }
    s32 t = fn_8011A7C8(param_1, param_2);
    param_1->v15(t, param_3);
}

extern "C" s32 fn_8011A7C8(void* a, s32 b);
extern "C" void fn_8011A640(u8* param_1, s32 param_2, u8* param_3) {
    s32 t = fn_8011A7C8(param_1, param_2);
    u32** list = *(u32***)(param_1 + 0x54);
    u32 i;
    u16 n;
    param_3[0] = 0;
    n = *(u16*)(param_1 + 0x60);
    param_3[1] = (u8)*(u16*)(*(u8**)(param_1 + 0x4c) + 0xe);
    for (i = 0; i < n; i++) {
        u8* e = (u8*)list[i];
        if (t >= *(u16*)(e + 8) && t <= *(u16*)(e + 10)) {
            u8* d = (u8*)list[i] + 0xc + (t - *(u16*)(e + 8)) * 2;
            param_3[0] = d[0];
            param_3[1] = d[1];
            return;
        }
    }
}

extern "C" u32 fn_8011A700(void* param_1) {
    VObj_8011A74C* p = (VObj_8011A74C*)param_1;
    u8* q = ((u8**)p)[0x58 / 4];
    if (q != 0) {
        q = *(u8**)q;
        if (q != 0) {
            return *(u16*)(q + 0xc);
        }
    }
    return p->v8();
}

extern "C" u32 fn_8011A74C(void* param_1) {
    VObj_8011A74C* p = (VObj_8011A74C*)param_1;
    u8* q = *(u8**)((u8*)p + 0x58);
    if (q != 0) {
        q = *(u8**)q;
        if (q != 0) {
            return *(u16*)(q + 0xe);
        }
    }
    return p->v7();
}

extern "C" void fn_8011A798(u8* param_1, s32 param_2) {
    void (*fn)(s32) = *(void (**)(s32))(*(u8**)(param_1 + 0x6c));
    fn(param_2);
}

extern const u16 lbl_801FDC0C[];
extern "C" s32 fn_8011AAF4(s32, u32, u16*);
extern "C" s32 fn_8011A7C8(void* self, s32 chr) {
    struct MapBlock {
        u32 header[2];
        u16 mMappingMethod, mStartCode, mEndCode, mNumEntries, mLeading;
    };
    struct Font : VFont_801197E4 {
        u8 pad[0x48];
        u16* info;
        u8 pad2[0xc];
        MapBlock** maps;
        u32 unk60;
        u16 count, unk66, maxCode;
    };
    Font* font = (Font*)self;
    u32 ret = font->info[9];
    if ((((VFont_801197E4*)self)->getFontType() == 2) && (font->maxCode >= 0x8000U) && (chr >= 0x20) && (chr < 0x7FU))
    {
        chr = lbl_801FDC0C[chr - 32];
    }

    MapBlock** maps = font->maps;
    for (int i = 0; i < font->count; i++)
    {
        if ((maps[i]->mStartCode <= chr) && (chr <= maps[i]->mEndCode))
        {
            if (maps[i]->mMappingMethod == 0)
            {
                ret = chr - maps[i]->mStartCode;
                break;
            }
            else if (maps[i]->mMappingMethod == 2)
            {
                ret = *(&maps[i]->mLeading + ((chr - maps[i]->mStartCode)));
                break;
            }
            else if (maps[i]->mMappingMethod == 3)
            {

                u16 *entries = &maps[i]->mLeading;
                int low = 0;
                int high = maps[i]->mNumEntries - 1;

                while (high >= low)
                {
                    int mid = (high + low) / 2;

                    if (chr < entries[mid * 2])
                    {
                        high = mid - 1;
                        continue;
                    }

                    if (chr > entries[mid * 2])
                    {
                        low = mid + 1;
                        continue;
                    }

                    ret = entries[mid * 2 + 1];
                    break;
                }
            }
            else if (maps[i]->mMappingMethod == 1)
            {
                u16 *leading = nullptr;
                if (maps[i]->mNumEntries == 1)
                {
                    leading = &maps[i]->mLeading;
                }
                ret = fn_8011AAF4((s32)self, chr, leading);
                break;
            }
            break;
        }
    }
    return ret;
}

extern "C" void GXInitTexObj(void*, void*, u16, u16, int, int, int, u8);
extern "C" void GXLoadTexObj(void*, int);
extern f32 lbl_80301508;
extern "C" void fn_8011A974(u8* p, int code, int map) {
    int i;
    int page;
    u16**& blocks = *(u16***)(p + 0x58);
    for (i = 0; i < *(u16*)(p + 0x62); i++) {
        if (blocks[i][4] <= code && code <= blocks[i][5]) {
            code -= blocks[i][4];
            break;
        }
    }
    if (i == *(u16*)(p + 0x62)) return;
    int cells = blocks[i][11] * blocks[i][12];
    page = code / cells;
    code %= cells;
    int row = code / blocks[i][11];
    *(int*)(p + 0x1c) = code % blocks[i][11] * blocks[i][6];
    *(int*)(p + 0x20) = row * blocks[i][7];
    if (page != *(int*)(p + 0x44) || i != *(u16*)(p + 0x66)) {
        u16* block = blocks[i];
        GXInitTexObj(p + 0x24, (u8*)block + 32 + page * *(u32*)(block + 8), block[13], block[14], block[10], 0, 0, 0);
        fn_801DD24C(p + 0x24, 1, 1, 0, 0, 0, lbl_80301508, lbl_80301508, lbl_80301508);
        *(int*)(p + 0x44) = page;
        *(u16*)(p + 0x66) = i;
    }
    GXLoadTexObj(p + 0x24, map);
}

extern "C" s32 fn_8011AAF4(s32 param_1, u32 param_2, u16* param_3) {
    s32 iVar2 = (param_2 & 0xff) - 0x40;
    s32 iVar3 = (param_2 >> 8) & 0xff;
    if (iVar2 >= 0x40) {
        iVar2 -= 1;
    }
    u16 uVar1 = 0x31c;
    if (param_3 != 0) {
        uVar1 = *param_3;
    }
    return iVar2 + (iVar3 - 0x88) * 0xbc - 0x5e + uVar1;
}

extern "C" int fn_8011AB38()
{
	return 0;
}

extern "C" BOOL fn_8011AB40(void)
{
    return TRUE;
}

extern "C" int fn_8011AB48(int param_1) {
    int r = 0;
    if ((param_1 >= 0x81 && param_1 <= 0x9f) || (param_1 >= 0xe0 && param_1 <= 0xfc)) {
        r = 1;
    }
    return r;
}

extern "C" void* fn_8011AB78(void* param_1, void* param_2) {
    if (lbl_802FF2B0 == 0) {
        void* obj;
        if (param_2 == 0) {
            param_2 = JKRHeap_sCurrentHeap;
        }
        obj = fn_8015A90C(0x14);
        if (obj != 0) {
            u8* o = (u8*)obj;
            *(s32*)(o + 8) = -1;
            *(void**)(o + 4) = param_1;
            *(s32*)(o + 0) = 0;
            *(void**)(o + 0x10) = param_2 != 0 ? param_2 : JKRHeap_sCurrentHeap;
            o[8] = 0xff;
            o[9] = 0xff;
            o[0xa] = 0xff;
            o[0xb] = 0xff;
            o[0xc] = 1;
        }
        lbl_802FF2B0 = obj;
    }
    return lbl_802FF2B0;
}

extern "C" void* fn_8011AC24(void* p, void* v) {
    void* old = *(void**)((u8*)p + 4);
    if (v != 0) {
        *(void**)((u8*)p + 4) = v;
    }
    return old;
}

extern "C" void fn_8011AC3C(void* param_1) {
    u16* p = *(u16**)((u8*)JUTVideo_sManager + 4);
    fn_8011AC74(param_1, 0, 0, p[2], p[3]);
}

extern void* lbl_80298574[];
extern void* lbl_80298520[];
extern "C" void fn_80168E64(void*, f32, f32, f32, f32, f32, f32);
extern "C" void fn_80168F48(void*);
extern "C" void fn_8011ADE8(u8*, s32, s32, s32, const u8*);
extern "C" void JKRHeap_free(void*, void*);
#pragma push
#pragma use_lmw_stmw off
extern "C" void fn_8011AC74(void* param_1, int left, int top, int right, int bottom) {
    struct Node {
        Node* next;
        s16 x;
        s16 y;
        s16 duration;
        s16 len;
        u8 str[1];
    };
    struct DbPrint {
        Node* list;
        VFont_801197E4* font;
        u32 color;
        u8 visible;
        u8 pad[3];
        void* heap;
    };
    struct GrafContext {
        void* vtable;
        u8 pad[0xd0];
        ~GrafContext() { vtable = lbl_80298520; }
    };
    struct OrthoGraph : GrafContext {
        ~OrthoGraph() { vtable = lbl_80298574; }
    };

    Node* pList = (Node*)&((DbPrint*)param_1)->list;
    Node* currList = ((DbPrint*)param_1)->list;
    Node* next;

    if (((DbPrint*)param_1)->font) {
        if (currList) {
            OrthoGraph orthograph;
            fn_80168E64(&orthograph, left, top, right, bottom, -1.0f, 1.0f);
            fn_80168F48(&orthograph);
            ((DbPrint*)param_1)->font->setGX();
            u32 color = ((DbPrint*)param_1)->color;
            fn_8011972C(((DbPrint*)param_1)->font, (u8*)&color);
            while (currList) {
                if (((DbPrint*)param_1)->visible) {
                    fn_8011ADE8((u8*)param_1, currList->x, currList->y, currList->len, currList->str);
                }
                if (--currList->duration <= 0) {
                    next = currList->next;
                    JKRHeap_free(currList, ((DbPrint*)param_1)->heap);
                    pList->next = next;
                    currList = next;
                } else {
                    pList = currList;
                    currList = currList->next;
                }
            }
        }
    }
}
#pragma pop

extern "C" s32 fn_801E4334(char* buf, u32 size, const char* fmt, va_list args);
extern "C" void fn_801E6768(char* dst, const char* src);
extern "C" void* fn_80159BE0(u32 size, int align, void* heap);

// One queued line of on-screen debug text; the characters follow the header.
struct DbPrintLine_8011AED8 {
    DbPrintLine_8011AED8* next;
    s16 x;
    s16 y;
    s16 duration;
    s16 length;
    char text[1];
};

struct DbPrint_8011AED8 {
    DbPrintLine_8011AED8* first;
    void* font;
    u32 color;
    u8 visible;
    void* heap;

    void enter(int x, int y, int duration, const char* str, int len) {
        if ((len >= 0x100 ? 0xff : len) > 0) {
            void* lineHeap = heap;
            DbPrintLine_8011AED8* line = (DbPrintLine_8011AED8*)fn_80159BE0((len >= 0x100 ? 0xff : len) + 0x10, -4, lineHeap);
            if (line != nullptr) {
                line->x = x;
                line->y = y;
                line->duration = duration;
                line->length = len >= 0x100 ? 0xff : len;
                fn_801E6768(line->text, str);
                line->next = first;
                first = line;
            }
        }
    }
};

extern "C" f32 fn_801197E4(VFont_801197E4* font, const u8* str, u32 len, bool flag, f32 x, f32 y, f32 w, f32 h);
#pragma push
#pragma dont_inline on
#pragma use_lmw_stmw off
extern "C" void fn_8011ADE8(u8* param_1, s32 param_2, s32 param_3, s32 param_4, const u8* param_5) {
    VObj_8011A74C* obj = *(VObj_8011A74C**)(param_1 + 4);
    f32 f7 = (f32)(s32)obj->v7();
    f32 f8 = (f32)(s32)obj->v8();
    fn_801197E4((VFont_801197E4*)obj, param_5, param_4, true, (f32)param_2, (f32)param_3, f8, f7);
}

#pragma push
#pragma dont_inline off
#pragma use_lmw_stmw off
extern "C" void fn_8011AED8(int x, int y, const char* fmt, ...) {
    char buf[0x100];
    va_list args;
    va_start(args, fmt);
    int len = fn_801E4334(buf, 0x100, fmt, args);
    if (len >= 0) {
        DbPrint_8011AED8* manager = (DbPrint_8011AED8*)lbl_802FF2B0;
        manager->enter(x, y, 1, buf, len);
    }
}
#pragma pop

#pragma pop
extern "C" void JKRDisposer_construct(void*);
extern "C" void fn_8011B9A4(void*);
extern "C" void fn_8011BB70(void*);
extern "C" void fn_80166B58(void*, void*);
extern "C" void JSUPtrList_append(void*, void*);
extern "C" void fn_8011B5D4(void*);
extern "C" void fn_8011B184(void);
extern "C" void fn_8011B1F8(u8* p);
extern "C" void* fn_8011B004(u8* p, s32 del) {
    JKRDisposer_construct(p);
    *(void**)p = lbl_8029016C;
    fn_8011B9A4(p + 0x18);
    fn_8011BB70(p + 0x48);
    fn_8011BB70(p + 0x58);
    fn_8011BF04(p + 0x68, p);
    fn_80166B58(p + 0x80, p);
    *(u8*)(p + 0x98) = 0;
    *(u16*)(p + 0x7c) = del;
    if (*(s16*)(p + 0x7c) >= 0) {
        lbl_802FF2BC[del]++;
    }
    fn_8011B184();
    JSUPtrList_append(lbl_802C5FBC, p + 0x80);
    fn_8011B5D4(p);
    *(u32*)(p + 0x90) = 0;
    *(u32*)(p + 0x94) = 0;
    fn_8011B1F8(p);
    return p;
}

extern "C" void* fn_8011B0D8(u8* p, s16 del) {
    if (p) {
        *(u32*)p = (u32)lbl_8029016C;
        s16 idx = *(s16*)(p + 0x7c);
        if (idx >= 0) {
            lbl_802FF2BC[idx]--;
            *(s16*)(p + 0x7c) = -1;
        }
        fn_80166FC4(lbl_802C5FBC, p + 0x80);
        if (p + 0x80) {
            fn_80166B70(p + 0x80, 0);
        }
        fn_8015D0B8(p, 0);
        if (del > 0) {
            fn_8015AB1C(p);
        }
    }
    return p;
}

extern "C" void fn_8011B184(void) {
    if (lbl_802FF2B8 == 0) {
        fn_80166C70(lbl_802C5FBC);
        lbl_802FF2B8 = 1;
    }
}

extern "C" void fn_8011B1C0(void) {
    fn_801CE1B8(5);
    lbl_802FF2C4 = 3;
    fn_801CE970(3);
    fn_801CDCB0();
}

extern "C" void fn_8011B1F8(u8* p) {
    p[0x98] = 0;
    p[0xa8] = 1;
}

extern u8 lbl_802C5FB0[];
extern u32 lbl_802FF2C8, lbl_802FF2C0;
extern int lbl_802FDCF8, lbl_802FDCFC;
extern "C" u32 PADRead(void*);
extern "C" void PADClamp(void*);
extern "C" void PADClampCircle(void*);
extern "C" BOOL PADReset(u32);
extern "C" u32 fn_8011BB8C(void*, s8, s8, int, int, u32);
extern "C" void fn_8011B9E0(void*, const void*, u32);
extern "C" void fn_8011B4C0(u8*);
extern "C" void fn_8011B8F8();
#pragma push
#pragma use_lmw_stmw off
extern "C" u32 fn_8011B20C() {
    u8* base = lbl_802C5FB0;
    lbl_802FF2C8 = PADRead(base + 0x18);
    switch (lbl_802FDCFC) {
    case 1: PADClamp(base + 0x18); break;
    case 2: PADClampCircle(base + 0x18); break;
    }
    s8* status = (s8*)base + 0x18;
    u8* buttons = base + 0x48;
    u8* stick = base + 0x108;
    u8* sub = base + 0x148;
    u32 reset = 0;
    u32 mask;
    for (int i = 0; i < 4; i++, status += 12, buttons += 48, stick += 16, sub += 16) {
        mask = 0x80000000U >> i;
        if (status[10] == 0) {
            u32 bits = fn_8011BB8C(stick, status[2], status[3], lbl_802FDCF8, 0, *(u32*)buttons) << 24;
            bits |= fn_8011BB8C(sub, status[4], status[5], lbl_802FDCF8, 1, *(u32*)buttons) << 16;
            fn_8011B9E0(buttons, status, bits);
        } else if (status[10] == -1) {
            fn_8011BB8C(stick, 0, 0, lbl_802FDCF8, 0, 0);
            fn_8011BB8C(sub, 0, 0, lbl_802FDCF8, 1, 0);
            fn_8011B9E0(buttons, NULL, 0);
            if (!(lbl_802FF2C0 & mask)) reset |= mask;
        } else {
            *(u32*)(buttons + 4) = 0;
            *(u32*)(buttons + 8) = 0;
            *(u32*)(buttons + 24) = 0;
        }
    }
    for (u8* link = *(u8**)(base + 12); link; link = *(u8**)(link + 12)) {
        u8* pad = *(u8**)link;
        NaviPadRecorder* replay = *(NaviPadRecorder**)(pad + 0x94);
        if (replay && replay->active) {
            s8 data[12];
            replay->read(data);
            pad = *(u8**)link;
            u32 bits = fn_8011BB8C(pad + 0x48, data[2], data[3], lbl_802FDCF8, 0, *(u32*)(pad + 24)) << 24;
            pad = *(u8**)link;
            bits |= fn_8011BB8C(pad + 0x58, data[4], data[5], lbl_802FDCF8, 1, *(u32*)(pad + 24)) << 16;
            fn_8011B9E0(*(u8**)link + 24, data, bits);
        } else {
            if (*(s16*)(pad + 0x7c) == -1) fn_8011B4C0(pad);
            fn_8011B5D4(*(u8**)link);
        }
        pad = *(u8**)link;
        NaviPadRecorder* record = *(NaviPadRecorder**)(pad + 0x90);
        if (record && record->active) {
            s16 port = *(s16*)(pad + 0x7c);
            if (port >= 0) {
                int offset = port * 12;
                s8* input = (s8*)base + 0x18 + offset;
                if (!input[10]) record->write(input);
            }
        }
    }
    if (reset) PADReset(reset);
    fn_8011B8F8();
    return lbl_802FF2C8;
}
#pragma pop
extern "C" void fn_8011B4C0(u8* param_1) {
    s32 i;
    for (i = 0; i < 4; i++) {
        if ((s8)lbl_802C5FC8[i * 0xc + 0xa] == 0 && lbl_802FF2BC[i] == 0) {
            *(s16*)(param_1 + 0x7c) = i;
            lbl_802FF2BC[i] = 1;
            fn_8011C3AC(lbl_802C5FF8 + i * 0x30, *(s32*)(param_1 + 0x3c), *(s32*)(param_1 + 0x40), *(s32*)(param_1 + 0x44));
            fn_8011BF04(param_1 + 0x68, param_1);
            return;
        }
    }
}

extern "C" void fn_8011B568(u8* param_1, s32 param_2, s64 param_3) {
    s64 t = *(s64*)&lbl_802FF2E0;
    if (param_3 >= t) {
        void (*fn)(s32, s32) = lbl_802FF2D4;
        lbl_802FF2E9 = 1;
        lbl_802FF2EC = *(s16*)(param_1 + 0x7c);
        if (fn != 0) {
            fn(*(s16*)(param_1 + 0x7c), lbl_802FF2D8);
        }
    }
}

extern "C" s64 OSGetTime();
extern "C" void fn_8011BFE8(void*, s16);
extern "C" void fn_8011C454(u8*, s32, u32);
extern u8* lbl_802C6144;
extern u32 lbl_802FDD08;
extern u32 lbl_802FDD0C;
#pragma opt_propagation off
extern "C" void fn_8011B5D4(void* self) {
    u8* p = (u8*)self;
    u8* base = lbl_802C5FB0;
    s16 port = *(s16*)(p + 0x7c);
    if (port == -1) return;
    if (port >= 0 && port < 4) {
        u8* subBase = base + 0x148;
        u8* status = base + 0x18;
        u8* buttonBase = base + 0x48;
        u8* stickBase = base + 0x108;
        u8* buttons = buttonBase + port * 0x30;
        *(s32*)(p + 0x18) = *(s32*)(buttons + 0x0);
        *(s32*)(p + 0x1C) = *(s32*)(buttons + 0x4);
        *(s32*)(p + 0x20) = *(s32*)(buttons + 0x8);
        *(u8*)(p + 0x24) = *(u8*)(buttons + 0xC);
        *(u8*)(p + 0x25) = *(u8*)(buttons + 0xD);
        *(u8*)(p + 0x26) = *(u8*)(buttons + 0xE);
        *(u8*)(p + 0x27) = *(u8*)(buttons + 0xF);
        *(f32*)(p + 0x28) = *(f32*)(buttons + 0x10);
        *(f32*)(p + 0x2C) = *(f32*)(buttons + 0x14);
        *(s32*)(p + 0x30) = *(s32*)(buttons + 0x18);
        *(s32*)(p + 0x34) = *(s32*)(buttons + 0x1C);
        *(s32*)(p + 0x38) = *(s32*)(buttons + 0x20);
        *(s32*)(p + 0x3C) = *(s32*)(buttons + 0x24);
        *(s32*)(p + 0x40) = *(s32*)(buttons + 0x28);
        *(s32*)(p + 0x44) = *(s32*)(buttons + 0x2C);
        u8* stick = stickBase + *(s16*)(p + 0x7c) * 16;
        *(f32*)(p + 0x48) = *(f32*)(stick + 0x0);
        *(f32*)(p + 0x4C) = *(f32*)(stick + 0x4);
        *(f32*)(p + 0x50) = *(f32*)(stick + 0x8);
        *(s16*)(p + 0x54) = *(s16*)(stick + 0xC);
        *(u8*)(p + 0x56) = *(u8*)(stick + 0xE);
        *(u8*)(p + 0x57) = *(u8*)(stick + 0xF);
        u8* sub = subBase + *(s16*)(p + 0x7c) * 16;
        *(f32*)(p + 0x58) = *(f32*)(sub + 0x0);
        *(f32*)(p + 0x5C) = *(f32*)(sub + 0x4);
        *(f32*)(p + 0x60) = *(f32*)(sub + 0x8);
        *(s16*)(p + 0x64) = *(s16*)(sub + 0xC);
        *(u8*)(p + 0x66) = *(u8*)(sub + 0xE);
        *(u8*)(p + 0x67) = *(u8*)(sub + 0xF);
        p[0x7e] = (status + *(s16*)(p + 0x7c) * 12)[10];
    }
    if (!p[0xa8] || lbl_802FDD08 != (*(u32*)(p + 0x18) & lbl_802FDD0C)) {
        p[0x98] = 0;
    } else if (!lbl_802FF2E9) {
        if (p[0x98] == 1) {
            if (OSGetTime() - *(s64*)(p + 0xa0) >= (((s64)lbl_802FF2E0 << 32) | lbl_802FF2E4)) {
                lbl_802FF2E9 = 1;
                lbl_802FF2EC = *(s16*)(p + 0x7c);
                if (lbl_802FF2D4) lbl_802FF2D4(*(s16*)(p + 0x7c), lbl_802FF2D8);
            }
        } else {
            p[0x98] = 1;
            *(s64*)(p + 0xa0) = OSGetTime();
        }
    }
    for (u8* link = lbl_802C6144; link; link = *(u8**)(link + 12)) {
        s16 channel;
        u8* pattern = *(u8**)link;
        if (pattern[16]) {
            channel = *(s16*)(p + 0x7c);
            if (channel >= 0 && channel < 4) {
                if ((*(u32*)(p + 24) & *(u32*)(pattern + 24)) == *(u32*)(pattern + 20)) {
                    if (pattern[channel + 32] == 1) {
                        fn_8011C454(*(u8**)link, *(s16*)(p + 0x7c), OSGetTime() - ((s64*)(pattern + 40))[channel]);
                    } else {
                        pattern[channel + 32] = 1;
                        u8* obj = *(u8**)link;
                        ((s64*)(obj + 40))[*(s16*)(p + 0x7c)] = OSGetTime();
                    }
                } else {
                    pattern[channel + 32] = 0;
                }
            }
        }
    }
    port = *(s16*)(p + 0x7c);
    if (port >= 0 && port < 4) fn_8011BFE8(p + 0x68, port);
}
#pragma opt_propagation reset
extern "C" void fn_8011B8F8(void) {
    if (lbl_802FF2E9 == 0) {
        if (OSGetResetSwitchState() != 0) {
            lbl_802FF2E8 = 1;
        } else {
            if (lbl_802FF2E8 == 1) {
                void (*fn)(s32, s32) = lbl_802FF2D4;
                lbl_802FF2E9 = 1;
                lbl_802FF2EC = -1;
                if (fn != NULL) {
                    fn(-1, lbl_802FF2D8);
                }
            }
            lbl_802FF2E8 = 0;
        }
    }
}

extern "C" void fn_8011B978(void) {
    fn_8011C280(0);
    fn_8011C3C8(0xf0000000);
}

extern "C" void fn_8011B9A4(void* param_1) {
    char* p = (char*)param_1;
    *(s32*)(p + 0x0) = 0;
    *(s32*)(p + 0x4) = 0;
    *(s32*)(p + 0x8) = 0;
    *(s32*)(p + 0x18) = 0;
    *(u8*)(p + 0xc) = 0;
    *(u8*)(p + 0xd) = 0;
    *(u8*)(p + 0xe) = 0;
    *(u8*)(p + 0xf) = 0;
    *(s32*)(p + 0x1c) = 0;
    *(s32*)(p + 0x20) = 0;
    *(s32*)(p + 0x24) = 0;
    *(s32*)(p + 0x28) = 0;
    *(s32*)(p + 0x2c) = 0;
}

#pragma push
#pragma opt_propagation off
extern "C" void fn_8011B9E0(void* self_, const void* padStatus_, u32 stick_buttons) {
    struct PadStatusLocal {
        u16 button;
        s8 stickX;
        s8 stickY;
        s8 substickX;
        s8 substickY;
        u8 triggerLeft;
        u8 triggerRight;
        u8 analogA;
        u8 analogB;
        s8 err;
    };
    struct CButtonLocal {
        u32 mButton;
        u32 mTrigger;
        u32 mRelease;
        u8 mAnalogA;
        u8 mAnalogB;
        u8 mAnalogL;
        u8 mAnalogR;
        f32 mAnalogLf;
        f32 mAnalogRf;
        u32 mRepeat;
        u32 mRepeatTimer;
        u32 mRepeatLastButton;
        u32 mRepeatMask;
        u32 mRepeatDelay;
        u32 mRepeatFrequency;
    };
    CButtonLocal* self = (CButtonLocal*)self_;
    const PadStatusLocal* padStatus = (const PadStatusLocal*)padStatus_;

    u32 tempButtons;
    u32 buttons;

    if (padStatus != nullptr) {
        tempButtons = padStatus->button;
    } else {
        tempButtons = 0;
    }

    buttons = stick_buttons | tempButtons;
    self->mRepeat = 0;

    if (self->mRepeatDelay != 0) {
        if (self->mRepeatMask != 0) {
            u32 repeatButtons = buttons & self->mRepeatMask;
            self->mRepeat = 0;

            if (repeatButtons == 0) {
                self->mRepeatLastButton = 0;
                self->mRepeatTimer = 0;
            } else {
                u32 mask;
                u32 last = self->mRepeatLastButton;
                if (last == repeatButtons) {
                    self->mRepeatTimer++;
                    if (self->mRepeatTimer == self->mRepeatDelay ||
                        (self->mRepeatTimer > self->mRepeatDelay &&
                         ((self->mRepeatTimer - self->mRepeatDelay) % self->mRepeatFrequency) == 0)) {
                        self->mRepeat = repeatButtons;
                    }
                } else {
                    mask = 0xFFFFFFFF;
                    self->mRepeat = repeatButtons & (last ^ mask);
                    self->mRepeatLastButton = repeatButtons;
                    self->mRepeatTimer = 0;
                }
            }
        }
    }

    {
        u32 mask = 0xFFFFFFFF;
        u32 btn;
        u32 rmask;
        u32 rep;
        self->mTrigger = buttons & (buttons ^ self->mButton);
        btn = self->mButton;
        self->mRelease = btn & (buttons ^ btn);
        self->mButton = buttons;
        rmask = self->mRepeatMask;
        mask = rmask ^ mask;
        rep = self->mRepeat;
        self->mRepeat = rep | (mask & self->mTrigger);
    }

    if (padStatus != nullptr) {
        self->mAnalogA = padStatus->analogA;
        self->mAnalogB = padStatus->analogB;
        self->mAnalogL = padStatus->triggerLeft;
        self->mAnalogR = padStatus->triggerRight;
    } else {
        self->mAnalogA = 0;
        self->mAnalogB = 0;
        self->mAnalogL = 0;
        self->mAnalogR = 0;
    }

    self->mAnalogLf = (f32)(int)self->mAnalogL / 150.0f;
    self->mAnalogRf = (f32)(int)self->mAnalogR / 150.0f;
}
#pragma pop
extern "C" void fn_8011BB70(void* param_1) {
    f32 v = lbl_80301540;
    *(f32*)((char*)param_1 + 0x0) = v;
    *(f32*)((char*)param_1 + 0x4) = v;
    *(f32*)((char*)param_1 + 0x8) = v;
    *(s16*)((char*)param_1 + 0xc) = 0;
}

extern f32 lbl_80301560, lbl_80301564;
extern "C" f64 fn_801E9F80(f64, f64);
extern "C" u32 fn_8011BE50(f32*, u32);
#pragma fp_contract off
extern f32 lbl_80301564;
#pragma fp_contract off
extern "C" u32 fn_8011BB8C(void* stick, s8 x, s8 y, int mode, int sub, u32 buttons) {
    int radius;
    switch (lbl_802FDCFC) {
    case 1: radius = 42; if (!sub) radius = 54; break;
    case 2: radius = 29; if (!sub) radius = 38; break;
    default: radius = 57; if (!sub) radius = 69; break;
    }
    ((s8*)stick)[14] = x;
    ((s8*)stick)[15] = y;
    ((f32*)stick)[0] = (f32)x / radius;
    ((f32*)stick)[1] = (f32)y / radius;
    ((f32*)stick)[2] = std::sqrtf(((f32*)stick)[0] * ((f32*)stick)[0] + ((f32*)stick)[1] * ((f32*)stick)[1]);
    if (((f32*)stick)[2] > 1.0f) {
        if (mode == 1) {
            ((f32*)stick)[0] /= ((f32*)stick)[2];
            ((f32*)stick)[1] /= ((f32*)stick)[2];
        }
        ((f32*)stick)[2] = 1.0f;
    }
    if (((f32*)stick)[2] > lbl_80301540) {
        if (lbl_80301540 == ((f32*)stick)[1]) {
            if (((f32*)stick)[0] > lbl_80301540) {
                ((s16*)stick)[6] = 0x4000;
            } else {
                ((s16*)stick)[6] = -0x4000;
            }
        } else {
            ((s16*)stick)[6] = lbl_80301564 * (f32)fn_801E9F80(((f32*)stick)[0], -((f32*)stick)[1]);
        }
    }
    return fn_8011BE50((f32*)stick, buttons >> (sub == 0 ? 24 : 16));
}
#pragma fp_contract reset
extern f32 lbl_802FDD00;
extern f32 lbl_802FDD04;
extern "C" u32 fn_8011BE50(f32* p, u32 flags) {
    flags &= 0xF;
    if (-lbl_802FDD04 < p[0] && p[0] < lbl_802FDD04) {
        flags &= ~3;
    } else if (p[0] <= -lbl_802FDD00) {
        flags = (flags & ~2) | 1;
    } else if (p[0] >= lbl_802FDD00) {
        flags = (flags & ~1) | 2;
    }
    if (-lbl_802FDD04 < p[1] && p[1] < lbl_802FDD04) {
        flags &= ~0xC;
    } else if (p[1] <= -lbl_802FDD00) {
        flags = (flags & ~8) | 4;
    } else if (p[1] >= lbl_802FDD00) {
        flags = (flags & ~4) | 8;
    }
    return flags;
}

extern "C" void fn_8011BF04(void* a, void* b) {
    struct S { u8 pad[0x7c]; s16 chan; };
    u32* p = (u32*)a;
    S* q = (S*)b;
    s16 chan = q->chan;
    if (chan >= 0 && chan < 4) {
        lbl_802FF2CC[chan] = 0;
        fn_8011BF78(q->chan, 1);
    }
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    p[4] = 0;
    lbl_802FF2D0 = 0xf0000000;
}

extern "C" void fn_801CE100(long chan, unsigned long command);
extern u32 lbl_80290128[];
extern u32 lbl_802FF2D0;
extern u8 lbl_802FF2CC[];
extern u8 lbl_802FF2CC[4];
extern "C" void fn_8011BF78(s32 chan, u8 stop) {
    if (lbl_802FF2D0 & lbl_80290128[chan]) {
        fn_801CE100(chan, (u8)(stop ? 2 : 0));
        lbl_802FF2CC[chan] = 0;
    }
}

#pragma opt_common_subs off
extern "C" void fn_8011BFE8(void* self_void, s16 port) {
    struct CRumble {
        u32 mFrame;
        u32 mLength;
        u8* mData;
        u32 mFrameCount;
        u8* mData2;

        static inline u8 getBit(u8* data, int idx) {
            return (0x80 >> (idx & 7)) & data[idx >> 3];
        }
    };

    CRumble* self = (CRumble*)self_void;
    int chan = port;
    u32* maskTbl = lbl_80290128;
    s32 maskOff = chan << 2;

    u32 bits = lbl_802FF2D0 & *(u32*)((u8*)maskTbl + maskOff);
    if (!((-bits | bits) >> 31)) {
        self->mFrame = 0;
        self->mLength = 0;
        self->mData = NULL;
        self->mFrameCount = 0;
        self->mData2 = NULL;
    }

    if (self->mLength == 0) {
        return;
    }

    if (self->mFrame >= self->mLength) {
        if (lbl_802FF2D0 & *(u32*)((u8*)maskTbl + maskOff)) {
            PADControlMotor(chan, 2);
            lbl_802FF2CC[chan] = 0;
        }
        self->mLength = 0;
    } else if (self->mFrameCount == 0) {
        if (lbl_802FF2CC[port] == 0) {
            if (lbl_802FF2D0 & *(u32*)((u8*)maskTbl + maskOff)) {
                PADControlMotor(chan, 1);
                lbl_802FF2CC[chan] = 1;
            }
        }
        return;
    } else {
        s32 rem = self->mFrame % self->mFrameCount;
        bool bit = CRumble::getBit(self->mData, rem) != 0;
        u8 status = lbl_802FF2CC[port] != 0;
        if (bit && !status) {
            if (lbl_802FF2D0 & *(u32*)((u8*)maskTbl + maskOff)) {
                PADControlMotor(chan, 1);
                lbl_802FF2CC[chan] = 1;
            }
        } else if (!bit) {
            bool hard = false;
            u8* data2 = self->mData2;
            if (data2 != NULL) {
                hard = CRumble::getBit(data2, rem) != 0;
            }
            if (status) {
                if (lbl_802FF2D0 & *(u32*)((u8*)maskTbl + maskOff)) {
                    PADControlMotor(chan, (u8)(hard ? 2 : 0));
                    lbl_802FF2CC[chan] = 0;
                }
            } else if (hard) {
                if (lbl_802FF2D0 & *(u32*)((u8*)maskTbl + maskOff)) {
                    PADControlMotor(chan, 2);
                    lbl_802FF2CC[chan] = 0;
                }
            }
        }
    }
    self->mFrame++;
}
#pragma opt_common_subs reset
extern "C" void* fn_8011C244(s32 id) {
    u32** list = lbl_802C5FBC;
    u32* p;

    for (p = *list; p != 0; p = (u32*)p[3]) {
        char* obj = (char*)p[0];
        if (id == *(s16*)(obj + 0x7c)) {
            return obj;
        }
    }
    return 0;
}

extern u32 lbl_80290138[];
extern "C" void PADControlMotor(s32, u32);
#pragma use_lmw_stmw off
static inline u8* findMotorPad(int i) {
    for (u32* link = lbl_802C5FBC[0]; link; link = (u32*)link[3]) {
        u8* pad = (u8*)link[0];
        if (i == *(s16*)(pad + 0x7c)) return pad;
    }
    return 0;
}

static inline bool motorEnabled(int port) {
    u32 bits = lbl_802FF2D0 & lbl_80290128[port];
    return (-bits | bits) >> 31;
}

static inline void stopPadMotor(u8* pad) {
    int port = *(s16*)(pad + 0x7c);
    *(u32*)(pad + 0x6c) = 0;
    if (motorEnabled(port)) {
        PADControlMotor(port, 2);
        lbl_802FF2CC[port] = 0;
    }
}

#pragma use_lmw_stmw off
extern "C" void fn_8011C280(int mask) {
    int port;
    int flags = mask;
    for (int i = 0; i < 4; i++) {
        if (!(lbl_802FF2D0 & lbl_80290138[i])) {
            if (lbl_802FF2CC[i] && (lbl_802FF2D0 & lbl_80290128[i])) {
                PADControlMotor(i, 0);
                lbl_802FF2CC[i] = 0;
            }
            u8* pad = findMotorPad(i);
            if (pad) {
                port = *(s16*)(pad + 0x7c);
                *(u32*)(pad + 0x6c) = 0;
                if (motorEnabled(port)) {
                    PADControlMotor(port, 2);
                    lbl_802FF2CC[port] = 0;
                }
            }
        }
    }
    lbl_802FF2D0 = flags & 0xf0000000;
}
#pragma use_lmw_stmw reset
extern "C" void fn_8011C3AC(void* param_1, s32 a, s32 b, s32 c) {
    s32* p = (s32*)param_1;
    p[8] = 0;
    p[7] = 0;
    p[9] = a;
    p[10] = b;
    p[11] = c;
}

extern u32 lbl_80290138[4];
extern u32 lbl_802FF2C0;
extern "C" u32 fn_801CDB9C(u32);
extern "C" BOOL fn_8011C3C8(u32 mask) {
    u32* p = lbl_80290138;
    u32 flags = lbl_802FF2C0;
    int i;
    for (i = 0; i < 4; i++, p++) {
        if (flags & *p) {
            mask &= *p ^ -1;
        }
    }
    return fn_801CDB9C(mask) != 0;
}

extern "C" void fn_8011BF78(s32 chan, u8 stop);
extern "C" void fn_8011C454(u8* p, s32 idx, u32 n) {
    if (idx >= 0 && n >= *(u32*)(p + 0x1c)) {
        p[0x11] = 1;
        (p + idx)[0x48] = 1;
        void (*cb)(s32, u8*, u32) = *(void (**)(s32, u8*, u32))(p + 0x4c);
        if (cb != 0) {
            cb(idx, p, *(u32*)(p + 0x50));
        }
    }
}

