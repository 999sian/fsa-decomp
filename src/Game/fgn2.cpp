// Functions imported from EverydaySimpleDev/FSA-Decomp (CC0).
// TU 80187144-8018A8D8 (FGN2). Remaining functions are not yet decompiled.
#include "types.h"
#include "Game/ItemBase.h"
#include "JSystem/JGeometry/Vec.h"

// from src/Game/stub_8018a6a0.cpp
extern void* lbl_8053AF80[2];

// fn_8018A6A0(this, a, b) - trivial 2-float pair setter.
extern "C" void fn_8018A6A0(void* thisObj, f32 a, f32 b) {
	char* p = (char*)thisObj;
	*(f32*)(p + 0x0) = a;
	*(f32*)(p + 0x4) = b;
}

// fn_8018A6AC() - returns the global sound-bank pointer.
extern "C" void* fn_8018A6AC(void) {
	return lbl_8053AF80[0];
}

// Small (inline-style) accessors.
extern char* lbl_8053AAF8;
extern "C" void* fn_8013C824(void* a);
extern "C" void* fn_801F856C(void);
extern "C" void* fn_801F6884(void* mgr);
extern "C" void* fn_801F68E0(void* mgr);

extern "C" void fn_8018A588(char* p, s32 v) { *(s32*)(p + 0x108) = v; }
extern "C" u16 fn_8018A590(char* p) { return *(u16*)(p + 0x94); }
extern "C" void fn_8018A598(char* p, u8 v) { *(u8*)(p + 0x11c) = v; }
extern "C" void fn_8018A5A0(char* p, s32 v) { *(s32*)(p + 0x98) = v; }
extern "C" void fn_8018A5A8(char* p, u16 v) { *(u16*)(p + 0x94) = v; }
extern "C" u8 fn_8018A5B0(char* p) { return *(u8*)(p + 0x11c); }
extern "C" f32* fn_8018A5B8(f32* v, f32 x, f32 y, f32 z) { v[0] = x; v[1] = y; v[2] = z; return v; }
extern "C" void fn_8018A5C8(char* p, u8 v) { *(u8*)(p + 0xbb) = v; }
extern "C" void fn_8018A5D0(char* p) { *(u32*)(p + 0xf4) &= ~4; }
extern "C" void fn_8018A5E0(char* p) { *(u32*)(p + 0xf4) |= 4; }
extern "C" void* fn_8018A5F0(void* a) { return *(void**)((char*)fn_8013C824(a) + 0xc); }
extern "C" BOOL fn_8018A614(s32 bit) { return (*(u8*)(lbl_8053AAF8 + 0x82) & (u8)(1 << bit)) != 0; }
extern "C" void* fn_8018A63C(void) { return fn_801F6884(fn_801F856C()); }
extern "C" void* fn_8018A660(void) { return fn_801F68E0(fn_801F856C()); }
extern "C" void fn_8018A684(f32* dst, const f32* src) { dst[0] = src[0]; dst[1] = src[1]; dst[2] = src[2]; }

struct ActorVt_fgn2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void setShadow(s32 type, f32 x, f32 y);
    virtual u8 v9(f32 x, f32 y, f32 z);
};
extern "C" void fn_801F0E34(void* this_, s32 p1, s32 p2);

extern "C" void fn_80187144(ActorVt_fgn2* this_) {
    fn_801F0E34(this_, 0x40047, 0);
    this_->setShadow(*(s8*)((char*)this_ + 0x2ee), 8.0f, -16.0f);
}

extern "C" void* fn_804032E8(u32, const char*);
extern "C" void fn_801EFD34(void*, void*, DrawRec*, s32, f32, f32, f32);
extern const char lbl_804A1960[];
extern const f32 lbl_8053DFE8, lbl_8053DFEC, lbl_8053DFF0, lbl_8053DFF4, lbl_8053DFF8;
#pragma opt_propagation off
extern "C" void fn_801871A0(char* this_) {
    const char* tbl = lbl_804A1960;
    DrawRec rec;
    f32 sy = lbl_8053DFE8;
    f32 sx = sy;
    JGeometry::TVec3<f32> pos(*(Vec*)(this_ + 0xc));
    f32 mtx[3][4];
    void* tex;
    u8* tag = (u8*)&rec.w10;
    mtx[0][3] = sy;
    mtx[1][3] = sy;
    mtx[2][3] = sy;
    rec.b1f = 0;
    if (*(u32*)(this_ + 0x90) != 0 && *(u32*)(this_ + 0x90) != 1) {
        return;
    }
    *(f32*)(this_ + 0x14) = lbl_8053DFE8;
    switch (*(s32*)(this_ + 0x278)) {
    case 0: {
        const char* const* p = (const char* const*)(tbl + 0xb0);
        tex = fn_804032E8('FGAN', p[*(s32*)(this_ + 0x26c)]);
        break;
    }
    case 1: {
        const char* const* p = (const char* const*)(tbl + 0xf0);
        tex = fn_804032E8('FGAN', p[*(s32*)(this_ + 0x26c)]);
        const f32 (*sc)[2] = (const f32 (*)[2])(tbl + 0xc8);
        sx = sc[*(s32*)(this_ + 0x26c)][0];
        sy = sc[*(s32*)(this_ + 0x26c)][1];
        break;
    }
    case 2: {
        const char* const* p = (const char* const*)(tbl + 0x104);
        tex = fn_804032E8('FGAN', p[*(s32*)(this_ + 0x26c)]);
        sy = lbl_8053DFEC;
        break;
    }
    case 3: {
        const char* const* p = (const char* const*)(tbl + 0x124);
        tex = fn_804032E8('FGAN', p[*(s32*)(this_ + 0x26c)]);
        break;
    }
    }
    rec.b1d = -2;
    rec.b1c = 0;
    tag[0] = 0;
    tag[1] = 0;
    tag[2] = 0;
    tag[3] = (u8)(lbl_8053DFF0 * *(f32*)(this_ + 0x290));
    mtx[0][0] = lbl_8053DFF4;
    mtx[0][1] = lbl_8053DFE8;
    mtx[0][2] = lbl_8053DFE8;
    mtx[1][0] = lbl_8053DFE8;
    mtx[1][1] = lbl_8053DFF8;
    mtx[1][2] = lbl_8053DFE8;
    mtx[2][0] = lbl_8053DFE8;
    mtx[2][1] = lbl_8053DFE8;
    mtx[2][2] = mtx[1][1];
    rec.w18 = mtx;
    fn_801EFD34(this_, tex, &rec, -1, sx, sy, lbl_8053DFE8);
    *(Vec*)(this_ + 0xc) = pos;
    rec.b1d = *(u8*)(this_ + 0x2ee);
    rec.w30 = 14;
    f32 sy2 = *(f32*)(this_ + 0x2cc);
    mtx[0][0] = *(f32*)(this_ + 0x2c8);
    mtx[0][1] = lbl_8053DFE8;
    mtx[0][2] = lbl_8053DFE8;
    mtx[1][0] = lbl_8053DFE8;
    mtx[1][1] = sy2;
    mtx[1][2] = lbl_8053DFE8;
    mtx[2][0] = lbl_8053DFE8;
    mtx[2][1] = lbl_8053DFE8;
    mtx[2][2] = sy2;
    rec.w18 = mtx;
    tag[0] = 0xff;
    tag[1] = 0xff;
    tag[2] = 0xff;
    tag[3] = (u8)*(f32*)(this_ + 0x290);
    fn_801EFD34(this_, tex, &rec, -1, sx, sy, lbl_8053DFE8);
}
#pragma opt_propagation reset
static u8 lbl_804C17A8[0x10];
extern s32 lbl_80539FB8;
extern s32 lbl_8053AB78;
extern s32 lbl_8053AB7C;
extern s32 lbl_8053AB80;
extern u8 lbl_80539FBC;
extern u8 lbl_8053AB84;
extern u16 lbl_80539FC0[4];
// Layout of lbl_804A1960 (timer and effect-id tables).
struct Fgn2Tbl {
    u8 pad00[0x30];
    s32 t30[6];
    s32 t48[5];
    s32 t5c[8];
    s32 t7c[5];
    u16 t90[4][2];
    u16 ta0[4][2];
};
extern const f32 lbl_8053DFE0, lbl_8053DFE4, lbl_8053DFFC, lbl_8053E000, lbl_8053E004, lbl_8053E008, lbl_8053E00C;
extern const f32 lbl_8053E010, lbl_8053E014, lbl_8053E018, lbl_8053E01C, lbl_8053E020, lbl_8053E024, lbl_8053E028;
extern const f32 lbl_8053E02C, lbl_8053E030, lbl_8053E034, lbl_8053E038, lbl_8053E03C, lbl_8053E040, lbl_8053E044;
extern const f32 lbl_8053E048, lbl_8053E04C, lbl_8053E050, lbl_8053E054, lbl_8053E058, lbl_8053E05C, lbl_8053E060;
extern const f32 lbl_8053E064, lbl_8053E068, lbl_8053E06C, lbl_8053E070, lbl_8053E074, lbl_8053E078, lbl_8053E07C;
extern const f32 lbl_8053E080, lbl_8053E084, lbl_8053E088, lbl_8053E08C, lbl_8053E090, lbl_8053E094, lbl_8053E098;
extern const f32 lbl_8053E09C, lbl_8053E0A0, lbl_8053E0A4;
extern "C" s32 fn_8013CC50(void* room, void* pos, u16 id, f32 f, s32 a, s32 b, s32 c, s32 d, s32 e);
extern "C" u16 fn_80189DEC(char* this_);
extern "C" void forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(void* mgr, void* emitter);
extern "C" void __ct__Q29JGeometry8TVec3_f_Fv(void*);
extern "C" void fn_801546F4(void*, void*);
extern "C" void fn_8017ECC0(void);
extern "C" void fn_8017EC70(void*, f32);
extern "C" void fn_8017ED08(void);
extern "C" void fn_80154718(void*);
extern "C" void fn_801F3D94(void*, s32);
extern "C" u8 fn_801F2FAC(void*);
extern "C" void fn_801546BC(void*);
extern "C" void fn_801F71A4(f32*, f32, f32, f32);
extern "C" void fn_801545F0(void*, void*);
extern "C" void fn_8013CB44(void*, void*, s32, s32, s32);
extern "C" void* fn_8017EC5C(void*, f32, f32, f32, f32);
extern "C" void fn_8017EC38(void*, void*);
extern "C" void fn_80154558(void*, void*);
extern "C" u8 fn_8017EB94(void*);
extern "C" void fn_80458F9C(void*, s32);
extern "C" void fn_8022ADE4(void);
extern "C" void fn_8017EB44(void*);
extern "C" void fn_8017EB1C(f32);
extern "C" void fn_80458FF0(void*, s32, s32, s32);
extern "C" void fn_8017EACC(void*, s32, s32, s32);
extern "C" f32 fn_80154744(void);
extern "C" s32 fn_8015465C(f32, f32);
extern "C" f32 fn_801544FC(s32);
extern "C" f32 fn_801544E4(s32);
extern "C" f32 fn_80154378(f32);
extern "C" s32 fn_801545E8(void*);
extern "C" void fn_801EEC98(void*, s32, u16*, s32*, f32*, s32*, s32, s32);
extern "C" f32 fn_8015436C(f32);
extern "C" s32 fn_8015461C(void*);
extern "C" s32 fn_80154310(u32, s32, void*, s32, s32, s32);
extern "C" char* fn_8015445C(s32);
extern "C" void fn_801546D0(void*, void*);
extern "C" f32* fn_801544DC(char*);
extern "C" s32 fn_8022F3DC(s32);
extern "C" void fn_8017EAF8(char*, void*);
extern "C" s32 ClassifyBamAngleToQuadrant(u16);
extern "C" void fn_8017EAB4(void*);
extern "C" u8 fn_801F6758(void*, s32, f32);
extern "C" void fn_80154590(void*, f32, f32, f32, f32);
extern "C" s32 fn_80154510(void*);
extern "C" u8 fn_801F2B7C(void*, s32, s32, s32);
extern "C" s32 fn_801F285C(void*, s32, s32, s32, s32);
extern "C" void fn_8023B6CC(s32);
extern "C" void fn_80230FD0(s32, s32);
extern "C" s32 fn_801F2718(void*, u32);
extern "C" u32 fn_801544C8(char*);
// Another FGN2 bumped into this one: bounce it back or knock it out.
static inline void fgn2_HitOther(char* this_, char* o) {
    if (fn_801544C8(o) != 10) return;
    if (*(s32*)(this_ + 0x230) == 0x12) return;
    if (*(s32*)(this_ + 0x230) == 0x13) return;
    if (*(u8*)(o + 0x2ef) == 1) {
        f32 lim = lbl_8053E018;
        if (lbl_8053AB78 > 1) lim = lbl_8053E0A4;
        *(s32*)(o + 0x238) = 0;
        *(s32*)(o + 0x23c) = 0;
        if (*(f32*)(this_ + 0x28c) >= lim) {
            fn_8018A598(o, 0);
            if (*(s32*)(this_ + 0x268) >= 0) ((s32*)lbl_804C17A8)[*(s32*)(this_ + 0x268)] = 0;
            *(s32*)(this_ + 0x268) = -1;
            lbl_8053AB7C--;
            if (--lbl_8053AB78 <= 0) {
                fn_8018A588(o, 0);
                lbl_8053AB78 = 0;
                lbl_8053AB7C = 0;
                lbl_8053AB84 = 1;
                *(u32*)(this_ + 0x90) = 0;
                *(u16*)(this_ + 0x94) = 0;
                *(s32*)(this_ + 0x27c) = *(u16*)(this_ + 0x94);
                *(s32*)(this_ + 0x270) = lbl_80539FB8;
                fn_8018A684((f32*)(this_ + 0x2d4), (f32*)(this_ + 0xc));
                fn_801F0E34(this_, 0x40044, 0);
                *(s32*)(this_ + 0x230) = 0x14;
            } else {
                fn_8013CC50(*(void**)(this_ + 4), fn_801544DC(o), 0x556, lbl_8053E028, 0, 1, 0, 0, 1);
                fn_801F0E34(this_, 0x40047, 0);
                *(s32*)(this_ + 0x230) = 0x1c;
            }
        } else {
            *(u8*)(o + 0x2ef) = 0;
            *(s32*)(o + 0x254) = 1;
            fn_801F0E34(this_, 0x3002b, 0);
            *(s32*)(this_ + 0x230) = 13;
        }
    }
}
extern "C" void fn_80187530(char* this_) {
    const Fgn2Tbl* tbl = (const Fgn2Tbl*)lbl_804A1960;
    Vec pos;
    Vec v54;
    f32 box[4];
    Vec save;
    f32 tmpbox[4];
    Vec one;
    f32 off[2];
    f32 dist;
    s32 quad;
    u16 ang;
    s32 k;
    s32 i;
    char* q;
    char* o;
    s32 hit;

    __ct__Q29JGeometry8TVec3_f_Fv(&pos);
    __ct__Q29JGeometry8TVec3_f_Fv(&v54);
    fn_801546F4(box, this_ + 0x60);
    fn_8018A6A0(off, *(f32*)(this_ + 0x2bc), *(f32*)(this_ + 0x2c0));
    quad = -1;
    ang = 0;
    k = -1;
    fn_8018A684(&pos.x, (f32*)(this_ + 0xc));
    pos.y -= lbl_8053DFFC;
    if (*(u32*)(this_ + 0x90) == 0) {
        *(s32*)(this_ + 0x108) = 10000;
        fn_8017ECC0();
    }
    if (((ActorVt_fgn2*)this_)->v9(lbl_8053DFE0, lbl_8053DFE4, lbl_8053E000)) {
        fn_8017EC70(this_ + 0xc, lbl_8053DFF4);
        fn_8017ED08();
        return;
    }
    fn_80154718(&pos);
    if (*(s32*)(this_ + 0x234) > 0) (*(s32*)(this_ + 0x234))--;
    if (*(s32*)(this_ + 0x238) > 0) (*(s32*)(this_ + 0x238))--;
    if (*(s32*)(this_ + 0x23c) > 0) (*(s32*)(this_ + 0x23c))--;
    if (*(s32*)(this_ + 0x240) > 0) (*(s32*)(this_ + 0x240))--;
    if (*(s32*)(this_ + 0x244) > 0) (*(s32*)(this_ + 0x244))--;
    if (*(s32*)(this_ + 0x248) > 0) (*(s32*)(this_ + 0x248))--;
    fn_801F3D94(this_, 0);
    if (*(s32*)(this_ + 0x230) == 0x16) {
        if (*(u32*)(this_ + 0x90) == 0 || *(u32*)(this_ + 0x90) == 1) {
            (*(s32*)(this_ + 0x250))++;
            if (*(s32*)(this_ + 0x250) > 250) {
                *(s32*)(this_ + 0x26c) = 5;
                *(f32*)(this_ + 0x280) = lbl_8053DFE8;
                *(s32*)(this_ + 0x234) = tbl->t30[*(s32*)(this_ + 0x26c)];
                *(s32*)(this_ + 0x230) = 0x17;
                return;
            }
            if (fn_801F2FAC(this_)) {
                if (*(f32*)(this_ + 0x14) == lbl_8053DFE8 && *(s32*)(this_ + 0x254) != 0) {
                    *(s32*)(this_ + 0x26c) = 0;
                    *(s32*)(this_ + 0x254) = 0;
                    *(s32*)(this_ + 0x270) -= 10000 - *(s32*)(this_ + 0x108);
                    lbl_80539FB8 = *(s32*)(this_ + 0x270);
                    fn_801F0E34(this_, 0x40046, 0);
                    if (*(s32*)(this_ + 0x270) <= 0 && *(u32*)(this_ + 0x90) == 0) {
                        *(s32*)(this_ + 0x230) = 0x19;
                    }
                }
                fn_801546BC(this_ + 0x3c);
            }
        }
    }
    if (*(u32*)(this_ + 0x90) == 0 || *(u32*)(this_ + 0x90) == 1) {
        fn_801F71A4((f32*)(this_ + 0x3c), *(f32*)(this_ + 0x2b0), lbl_8053E004, lbl_8053DFF4);
        fn_801F71A4((f32*)(this_ + 0x40), *(f32*)(this_ + 0x2b4), lbl_8053E004, lbl_8053DFF4);
        fn_801F71A4((f32*)(this_ + 0x14), *(f32*)(this_ + 0x288), lbl_8053E004, *(f32*)(this_ + 0x280));
    }
    fn_801545F0(this_ + 0xc, this_ + 0x3c);
    if (*(void**)(this_ + 0x314) != 0) {
        fn_8013CB44(*(void**)(this_ + 0x314), this_ + 0xc, 0, 1, 1);
    }

    switch (*(s32*)(this_ + 0x230)) {
    case 0:
        if (!lbl_80539FBC) {
            fn_8017EC38(box, fn_8017EC5C(tmpbox, lbl_8053E008, lbl_8053E008, lbl_8053E00C, lbl_8053E00C));
            fn_80154558(box, off);
            fn_80154558(box + 2, off);
            if (!fn_8017EB94(box)) break;
        }
        if ((s32)fn_8018A660() == 0) break;
        if (!lbl_80539FBC) fn_80458F9C(fn_8018A6AC(), 0x3c);
        fn_8022ADE4();
        *(f32*)(this_ + 0x280) = lbl_8053E010;
        *(s32*)(this_ + 0x26c) = 0;
        *(s32*)(this_ + 0x234) = 0;
        *(s32*)(this_ + 0x250) = 0;
        lbl_8053AB80 = 0;
        *(f32*)(this_ + 0x28c) = lbl_8053DFE8;
        *(s32*)(this_ + 0x278) = 2;
        *(s32*)(this_ + 0x230) = 1;
    case 1:
        fn_8018A684(&pos.x, (f32*)(this_ + 0xc));
        pos.y -= lbl_8053DFFC;
        if (!lbl_80539FBC) {
            fn_8017EB44(&pos);
            fn_8017EB1C(lbl_8053E014);
            (*(s32*)(this_ + 0x250))++;
            if (*(s32*)(this_ + 0x250) < 100) break;
            if (*(s32*)(this_ + 0x250) == 100) {
                fn_801F0E34(this_, 0x40074, 0);
                fn_8013CC50(*(void**)(this_ + 4), this_ + 0xc, 0x362, lbl_8053DFF4, 0, 4, 0, 0, 1);
                fn_8013CC50(*(void**)(this_ + 4), this_ + 0xc, 0x363, lbl_8053DFF4, 0, 4, 0, 0, 1);
                fn_8013CC50(*(void**)(this_ + 4), this_ + 0xc, 0x364, lbl_8053DFF4, 0, 4, 0, 0, 1);
                fn_8013CC50(*(void**)(this_ + 4), this_ + 0xc, 0x365, lbl_8053DFF4, 0, 4, 0, 0, 1);
            }
        } else {
            fn_8017EC70(&pos, lbl_8053DFF4);
        }
        *(s32*)(this_ + 0x250) = 0;
        *(s32*)(this_ + 0x230) = 2;
    case 2:
        if (!lbl_80539FBC) {
            fn_8018A684(&pos.x, (f32*)(this_ + 0xc));
            pos.y -= lbl_8053DFFC;
            fn_8017EB44(&pos);
            fn_8017EB1C(lbl_8053E014);
            (*(s32*)(this_ + 0x250))++;
            if (*(s32*)(this_ + 0x250) < 300) break;
        } else {
            fn_8018A684(&pos.x, (f32*)(this_ + 0xc));
            pos.y -= lbl_8053DFFC;
            fn_8017EC70(&pos, lbl_8053DFF4);
        }
        *(f32*)(this_ + 0x2cc) = lbl_8053E018;
        *(f32*)(this_ + 0x2c8) = lbl_8053DFE8;
        *(s32*)(this_ + 0x250) = 0;
        *(s32*)(this_ + 0x230) = 3;
    case 3:
        fn_8018A684(&pos.x, (f32*)(this_ + 0xc));
        pos.y -= lbl_8053DFFC;
        fn_8017EB44(&pos);
        fn_8017EB1C(lbl_8053E014);
        fn_801F71A4((f32*)(this_ + 0x290), lbl_8053E01C, lbl_8053E020, lbl_8053E018);
        fn_801F71A4((f32*)(this_ + 0x2cc), lbl_8053DFF4, lbl_8053E004, lbl_8053E024);
        fn_801F71A4((f32*)(this_ + 0x2c8), lbl_8053DFF4, lbl_8053E004, lbl_8053E028);
        if (*(f32*)(this_ + 0x2c8) >= lbl_8053E02C && *(f32*)(this_ + 0x290) >= lbl_8053E030) {
            fn_8018A684((f32*)(this_ + 0x2c8), fn_8018A5B8(&one.x, lbl_8053DFF4, lbl_8053DFF4, lbl_8053DFF4));
            *(f32*)(this_ + 0x290) = lbl_8053E01C;
            *(s32*)(this_ + 0x250) = 0;
            *(s32*)(this_ + 0x238) = 1;
            if (!lbl_80539FBC) *(s32*)(this_ + 0x238) = 50;
            *(s32*)(this_ + 0x264) = 0;
            lbl_8053AB84 = 0;
            lbl_8053AB7C = 0;
            lbl_8053AB78 = 1;
            *(s32*)(this_ + 0x230) = 4;
        }
        break;
    case 4:
        fn_8018A684(&pos.x, (f32*)(this_ + 0xc));
        pos.y -= lbl_8053DFFC;
        fn_8017EB44(&pos);
        fn_8017EB1C(lbl_8053E014);
        if (*(s32*)(this_ + 0x238) != 0) break;
        i = 1;
        while (i < 4) {
            s32 h = fn_80154310('FGN2', fn_8015461C(this_), this_ + 0xc, (i << 4) | 1, -1, -1);
            if (h < 0) continue;
            o = fn_8015445C(h);
            if (o == 0) continue;
            if (fn_8018A5B0(o) != 1) continue;
            lbl_8053AB7C++;
            fn_8018A684((f32*)(o + 0x2e0), (f32*)(this_ + 0x2e0));
            fn_8018A684((f32*)(o + 0x2bc), (f32*)(this_ + 0x2bc));
            *(s32*)(o + 0x260) = *(s32*)(this_ + 0x260);
            if ((u8)fn_8018A614(i)) {
                lbl_8053AB78++;
            } else {
                *(s32*)(o + 0x264) = 1;
            }
            i++;
        }
        *(s32*)(this_ + 0x23c) = 0;
        if (!lbl_80539FBC) {
            fn_801F0E34(this_, 0x40042, 0);
            *(s32*)(this_ + 0x23c) = 100;
        }
        *(s32*)(this_ + 0x230) = 5;
        break;
    case 5:
        *(f32*)(this_ + 0x280) = lbl_8053E010;
        *(s32*)(this_ + 0x26c) = 0;
        *(s32*)(this_ + 0x234) = 0;
        *(s32*)(this_ + 0x238) = 0;
        *(f32*)(this_ + 0x28c) = lbl_8053DFE8;
        *(f32*)(this_ + 0x2ac) = lbl_8053DFE8;
        *(s32*)(this_ + 0x278) = 2;
        *(s32*)(this_ + 0x230) = 6;
    case 6:
        if (*(u32*)(this_ + 0x90) == 0) {
            fn_8018A684(&pos.x, (f32*)(this_ + 0xc));
            pos.x = *(f32*)(this_ + 0x2bc);
            pos.x -= lbl_8053DFE0;
            pos.y -= lbl_8053DFFC;
            fn_8017EB44(&pos);
            fn_8017EB1C(lbl_8053E014);
            if (*(s32*)(this_ + 0x23c) == 0 && lbl_8053AB80 == 0) {
                lbl_8053AB80 = 1;
                break;
            }
            if (*(f32*)(this_ + 0x2ac) > lbl_8053E034 && lbl_8053AB80 == 1) {
                if (!lbl_80539FBC) fn_801F0E34(this_, 0x40043, 0);
                lbl_8053AB80 = 2;
                break;
            }
        }
        fn_801F71A4((f32*)(this_ + 0x290), lbl_8053E01C, lbl_8053E020, lbl_8053E018);
        fn_801F71A4((f32*)(this_ + 0xc), *(f32*)(this_ + 0x2d4), lbl_8053E020, lbl_8053E018);
        fn_801F71A4((f32*)(this_ + 0x2ac), lbl_8053DFF4, lbl_8053E028, lbl_8053E028);
        if (lbl_8053AB80 != 2) break;
        if (*(s32*)(this_ + 0x238) == 0) {
            if (!lbl_80539FBC) {
                if (*(s32*)(this_ + 0x234) != 0) break;
                *(s32*)(this_ + 0x234) = tbl->t48[*(s32*)(this_ + 0x26c)];
                *(s32*)(this_ + 0x278) = 1;
                (*(s32*)(this_ + 0x26c))++;
                if (*(s32*)(this_ + 0x26c) == 4) *(s32*)(this_ + 0x238) = 40;
            } else {
                *(s32*)(this_ + 0x238) = 2;
            }
        } else if (*(s32*)(this_ + 0x238) == 1) {
            if (!lbl_80539FBC) fn_80458FF0(fn_8018A6AC(), 0x1000004, 0, 0);
            lbl_80539FBC = 1;
            *(s32*)(this_ + 0x230) = 7;
        }
        break;
    case 7:
        if (*(s32*)(this_ + 0x234) != 0) break;
        (*(s32*)(this_ + 0x26c))--;
        *(s32*)(this_ + 0x234) = tbl->t48[*(s32*)(this_ + 0x26c)];
        if (*(s32*)(this_ + 0x26c) >= 0) break;
        if (*(u32*)(this_ + 0x90) == 0) fn_8018A63C();
        *(s32*)(this_ + 0x26c) = 0;
        *(s32*)(this_ + 0x278) = 2;
        *(s32*)(this_ + 0x230) = 8;
    case 8:
        *(s32*)(this_ + 0x248) = 120;
        if (*(void**)(this_ + 0x314) == 0) {
            *(s32*)(this_ + 0x314) = fn_8013CC50(*(void**)(this_ + 4), this_ + 0xc, 0x380, lbl_8053DFF4, 0, 0, 0, 0, 1);
            if (*(void**)(this_ + 0x314) != 0) {
                fn_8017EACC(*(void**)(this_ + 0x314), (s32)*(f32*)(this_ + 0x294), (s32)*(f32*)(this_ + 0x298), (s32)*(f32*)(this_ + 0x29c));
            }
        }
        *(s32*)(this_ + 0x238) = (s32)(lbl_8053E03C * fn_80154744() + lbl_8053E038);
        if (*(s32*)(this_ + 0x268) >= 0) {
            ((s32*)lbl_804C17A8)[*(s32*)(this_ + 0x268)] = 0;
            *(s32*)(this_ + 0x23c) = 0;
        }
        *(s32*)(this_ + 0x268) = -1;
        *(f32*)(this_ + 0x280) = lbl_8053E010;
        *(s32*)(this_ + 0x26c) = 0;
        *(s32*)(this_ + 0x234) = tbl->t5c[*(s32*)(this_ + 0x26c)];
        if (*(f32*)(this_ + 0x28c) == lbl_8053DFE8) *(f32*)(this_ + 0x28c) = lbl_8053E024;
        *(s32*)(this_ + 0x278) = 2;
        *(s32*)(this_ + 0x230) = 9;
    case 9: {
        f32 dx;
        f32 dy;
        fn_801F71A4((f32*)(this_ + 0x290), lbl_8053E01C, lbl_8053DFF4, lbl_8053E040);
        if (*(s32*)(this_ + 0x234) == 0) {
            (*(s32*)(this_ + 0x26c))++;
            if (*(s32*)(this_ + 0x26c) > 7) *(s32*)(this_ + 0x26c) = 0;
            *(s32*)(this_ + 0x234) = tbl->t5c[*(s32*)(this_ + 0x26c)];
        }
        dx = *(f32*)(this_ + 0x2bc) - *(f32*)(this_ + 0xc);
        dy = *(f32*)(this_ + 0x2c0) - *(f32*)(this_ + 0x10);
        if (*(f32*)(this_ + 0x14) >= lbl_8053DFFC) {
            s32 rnd = (s32)(lbl_8053E044 - lbl_8053E048 * fn_80154744());
            s32 a = (s16)(fn_8015465C(dx, dy) + rnd);
            if (*(s32*)(this_ + 0x250) != 0) a = fn_8015465C(dx, dy);
            if (*(s32*)(this_ + 0x23c) == 0) {
                f32 r;
                *(f32*)(this_ + 0x2b0) = lbl_8053E010 * fn_801544FC(a);
                *(f32*)(this_ + 0x2b4) = lbl_8053E010 * fn_801544E4(a);
                r = fn_80154744();
                *(s32*)(this_ + 0x23c) = (s32)(lbl_8053E000 * r + lbl_8053E000);
            }
        }
        if (fn_80154378(dx * dx + dy * dy) > lbl_8053E04C) {
            if (*(s32*)(this_ + 0x250) == 0) {
                fn_801546BC(this_ + 0x2b0);
                *(s32*)(this_ + 0x250) = 1;
            }
        } else {
            *(s32*)(this_ + 0x250) = 0;
        }
        if (*(s32*)(this_ + 0x248) == 0) {
            fn_801EEC98(this_, fn_801545E8(this_), &ang, &quad, &dist, 0, 0, 0);
            if (quad >= 0 && dist < lbl_8053E000) *(s32*)(this_ + 0x230) = 0x11;
        }
        if (*(s32*)(this_ + 0x238) != 0) break;
        *(s32*)(this_ + 0x268) = (s32)(lbl_8053E050 * fn_80154744());
        switch (lbl_8053AB7C) {
        case 3:
            for (i = 0; i < 4; i++) {
                if (((s32*)lbl_804C17A8)[*(s32*)(this_ + 0x268)] == 0) {
                    *(f32*)(this_ + 0x2d4) = *(f32*)(this_ + 0x2bc);
                    *(f32*)(this_ + 0x2d4) += lbl_8053E054 - lbl_8053E058 * (f32)*(s32*)(this_ + 0x268);
                    *(f32*)(this_ + 0x2d8) = *(f32*)(this_ + 0x2c0) - lbl_8053E05C;
                    ((s32*)lbl_804C17A8)[*(s32*)(this_ + 0x268)] = 1;
                    *(s32*)(this_ + 0x230) = 10;
                    break;
                }
                (*(s32*)(this_ + 0x268))++;
                *(s32*)(this_ + 0x268) &= 3;
            }
            break;
        case 2:
            if (*(s32*)(this_ + 0x268) > 2) *(s32*)(this_ + 0x268) = (s32)(lbl_8053E060 * fn_80154744());
            for (i = 0; i < 3; i++) {
                if (((s32*)lbl_804C17A8)[*(s32*)(this_ + 0x268)] == 0) {
                    *(f32*)(this_ + 0x2d4) = *(f32*)(this_ + 0x2bc);
                    *(f32*)(this_ + 0x2d4) += lbl_8053E064 - lbl_8053E068 * (f32)*(s32*)(this_ + 0x268);
                    *(f32*)(this_ + 0x2d8) = *(f32*)(this_ + 0x2c0) - lbl_8053E05C;
                    ((s32*)lbl_804C17A8)[*(s32*)(this_ + 0x268)] = 1;
                    *(s32*)(this_ + 0x230) = 10;
                    break;
                }
                (*(s32*)(this_ + 0x268))++;
                if (*(s32*)(this_ + 0x268) > 2) *(s32*)(this_ + 0x268) = 0;
            }
            break;
        case 1:
            if (*(s32*)(this_ + 0x268) > 1) *(s32*)(this_ + 0x268) = (s32)(lbl_8053E06C * fn_80154744());
            for (i = 0; i < 2; i++) {
                if (((s32*)lbl_804C17A8)[*(s32*)(this_ + 0x268)] == 0) {
                    if (*(s32*)(this_ + 0x268) == 0) {
                        *(f32*)(this_ + 0x2d4) = lbl_8053E070 + *(f32*)(this_ + 0x2bc);
                    } else {
                        *(f32*)(this_ + 0x2d4) = lbl_8053E074 + *(f32*)(this_ + 0x2bc);
                    }
                    *(f32*)(this_ + 0x2d8) = *(f32*)(this_ + 0x2c0) - lbl_8053E05C;
                    ((s32*)lbl_804C17A8)[*(s32*)(this_ + 0x268)] = 1;
                    *(s32*)(this_ + 0x230) = 10;
                    break;
                }
                (*(s32*)(this_ + 0x268))++;
                if (*(s32*)(this_ + 0x268) > 1) *(s32*)(this_ + 0x268) = 0;
            }
            break;
        default:
            *(f32*)(this_ + 0x2d4) = *(f32*)(this_ + 0x2bc);
            *(f32*)(this_ + 0x2d8) = *(f32*)(this_ + 0x2c0) - lbl_8053E05C;
            *(s32*)(this_ + 0x230) = 10;
            break;
        }
        break;
    }
    case 10:
        *(f32*)(this_ + 0x2b0) = lbl_8053DFE8;
        *(f32*)(this_ + 0x2b4) = lbl_8053DFE8;
        fn_801546BC(this_ + 0x3c);
        *(s32*)(this_ + 0x230) = 11;
    case 11:
        fn_801F71A4((f32*)(this_ + 0xc), *(f32*)(this_ + 0x2d4), lbl_8053E020, lbl_8053E078 * fn_8015436C(*(f32*)(this_ + 0xc) - *(f32*)(this_ + 0x2d4)));
        fn_801F71A4((f32*)(this_ + 0x10), *(f32*)(this_ + 0x2d8), lbl_8053E020, lbl_8053E078 * fn_8015436C(*(f32*)(this_ + 0x10) - *(f32*)(this_ + 0x2d8)));
        if (fn_8015436C(*(f32*)(this_ + 0xc) - *(f32*)(this_ + 0x2d4)) > lbl_8053E010) break;
        if (fn_8015436C(*(f32*)(this_ + 0x10) - *(f32*)(this_ + 0x2d8)) > lbl_8053E010) break;
        *(s32*)(this_ + 0x26c) = 0;
        *(u16*)(this_ + 0x2ec) = 0;
        *(s32*)(this_ + 0x230) = 12;
    case 12: {
        s32 kind;
        s32 sel;
        fn_8018A684(&pos.x, (f32*)(this_ + 0xc));
        pos.x -= lbl_8053E07C;
        pos.y -= lbl_8053E080;
        pos.z = lbl_8053DFE8;
        kind = 10;
        if (*(s32*)(this_ + 0x264) != 0) kind = 11;
        sel = fn_80189DEC(this_);
        *(s32*)(this_ + 0x274) = fn_80154310('FGN2', fn_8015461C(this_), &pos, (sel << 4) | kind, -1, -1);
        if (*(s32*)(this_ + 0x274) < 0) break;
        *(s32*)(this_ + 0x278) = 2;
        *(s32*)(this_ + 0x238) = 40;
        o = fn_8015445C(*(s32*)(this_ + 0x274));
        if (o == 0) break;
        *(s32*)(this_ + 0x258) = -1;
        fn_801F0E34(this_, 0x3002c, 0);
        *(s32*)(o + 0x274) = fn_801545E8(this_);
        *(s32*)(this_ + 0x230) = 13;
        break;
    }
    case 13:
        if (*(s32*)(this_ + 0x238) != 0) break;
        *(s32*)(this_ + 0x250) = 0;
        *(s32*)(this_ + 0x26c) = 0;
        *(s32*)(this_ + 0x234) = tbl->t48[*(s32*)(this_ + 0x26c)];
        if (*(s32*)(this_ + 0x274) >= 0) {
            o = fn_8015445C(*(s32*)(this_ + 0x274));
            *(s32*)(this_ + 0x278) = 1;
            if (o != 0) {
                fn_801546D0(&save, this_ + 0xc);
                fn_801F0E34(this_, 0x40043, 0);
                fn_801546BC(&v54);
                fn_8018A684((f32*)(this_ + 0xc), fn_801544DC(o));
                if (*(s32*)(this_ + 0x27c) != *(u16*)(this_ + 0x94) &&
                    *(s32*)(this_ + 0x27c) != fn_8022F3DC(*(u16*)(this_ + 0x94)) &&
                    *(u16*)(this_ + 0x94) != fn_8022F3DC(*(s32*)(this_ + 0x27c))) {
                    *(u16*)(this_ + 0x94) = *(s32*)(this_ + 0x27c);
                }
                if (*(s32*)(this_ + 0x258) >= 0) {
                    fn_80189DEC(this_);
                    fn_8013CC50(*(void**)(this_ + 4), fn_801544DC(o), lbl_80539FC0[*(u16*)(this_ + 0x94)], lbl_8053DFF4, 1, 2, 0, 0, 1);
                } else {
                    *(s32*)(this_ + 0x258) = (s32)(lbl_8053E06C * fn_80154744());
                }
                fn_801EEC98(this_, fn_801545E8(this_), &ang, &quad, 0, 0, *(u16*)(this_ + 0x94), 2);
                fn_8018A684((f32*)(this_ + 0xc), &save.x);
                if (*(s32*)(this_ + 0x258) != 0) {
                    ang -= *(u16*)(this_ + 0x2ec);
                } else {
                    ang += *(u16*)(this_ + 0x2ec);
                }
                (*(s32*)(this_ + 0x258))++;
                *(s32*)(this_ + 0x258) &= 1;
                *(u16*)(this_ + 0x2ec) = 0x800;
                fn_801546BC(&v54);
                v54.x = *(f32*)(this_ + 0x28c) * fn_801544FC((s16)ang);
                v54.y = *(f32*)(this_ + 0x28c) * fn_801544E4((s16)ang);
                *(u8*)(o + 0x2ef) = 0;
                fn_8018A5A8(o, *(u16*)(this_ + 0x94));
                fn_8017EAF8(o, &v54);
                fn_8018A5A0(o, ClassifyBamAngleToQuadrant(ang));
            } else {
                *(s32*)(this_ + 0x274) = -1;
            }
            *(s32*)(this_ + 0x230) = 14;
        } else {
            *(s32*)(this_ + 0x230) = 8;
        }
        break;
    case 14:
        if (*(s32*)(this_ + 0x26c) >= 4) break;
        if (*(s32*)(this_ + 0x234) != 0) break;
        *(s32*)(this_ + 0x234) = tbl->t48[*(s32*)(this_ + 0x26c)];
        (*(s32*)(this_ + 0x26c))++;
        if (*(s32*)(this_ + 0x26c) == 4) {
            *(s32*)(this_ + 0x234) = 20;
            *(s32*)(this_ + 0x230) = 15;
        }
        break;
    case 15:
        if (*(s32*)(this_ + 0x234) != 0) break;
        *(s32*)(this_ + 0x230) = 16;
    case 16:
        fn_801EEC98(this_, fn_801545E8(this_), &ang, &quad, &dist, 0, 0, 0);
        if (quad >= 0 && dist < lbl_8053E000) {
            *(s32*)(this_ + 0x230) = 0x11;
            break;
        }
        if (*(s32*)(this_ + 0x274) >= 0) {
            if (fn_8015445C(*(s32*)(this_ + 0x274)) == 0) {
                *(s32*)(this_ + 0x274) = -1;
                *(s32*)(this_ + 0x230) = 8;
                break;
            }
        } else {
            *(s32*)(this_ + 0x230) = 8;
            break;
        }
        if (*(s32*)(this_ + 0x234) != 0) break;
        if (*(s32*)(this_ + 0x278) == 1) {
            (*(s32*)(this_ + 0x26c))--;
            if (*(s32*)(this_ + 0x26c) < 0) {
                *(s32*)(this_ + 0x26c) = 0;
                *(s32*)(this_ + 0x278) = 2;
            }
            *(s32*)(this_ + 0x234) = tbl->t48[*(s32*)(this_ + 0x26c)];
        } else {
            (*(s32*)(this_ + 0x26c))++;
            if (*(s32*)(this_ + 0x26c) > 7) *(s32*)(this_ + 0x26c) = 0;
            *(s32*)(this_ + 0x234) = tbl->t5c[*(s32*)(this_ + 0x26c)];
        }
        break;
    case 20:
        *(s32*)(this_ + 0x26c) = 0;
        *(s32*)(this_ + 0x234) = tbl->t7c[*(s32*)(this_ + 0x26c)];
        ((s32*)lbl_804C17A8)[0] = 0;
        ((s32*)lbl_804C17A8)[1] = 0;
        ((s32*)lbl_804C17A8)[2] = 0;
        ((s32*)lbl_804C17A8)[3] = 0;
        fn_8018A684(&pos.x, (f32*)(this_ + 0xc));
        if (*(void**)(this_ + 0x314) != 0) {
            fn_8017EAB4(*(void**)(this_ + 0x314));
            *(void**)(this_ + 0x314) = 0;
        }
        if ((s32)fn_8018A660() == 0) break;
        if (*(s32*)(this_ + 0x260) < 2) {
            fn_80154310('GOLD', fn_8015461C(this_), this_ + 0xc, 0x63, -1, -1);
            (*(s32*)(this_ + 0x260))++;
        }
        fn_8013CC50(*(void**)(this_ + 4), &pos, 0x370, lbl_8053DFF4, 0, 1, 0, 0, 1);
        fn_8013CC50(*(void**)(this_ + 4), &pos, 0x371, lbl_8053DFF4, 0, 1, 0, 0, 1);
        *(s32*)(this_ + 0x234) = 10;
        *(s32*)(this_ + 0x278) = 3;
        *(s32*)(this_ + 0x230) = 0x15;
    case 21:
        fn_8018A684(&pos.x, (f32*)(this_ + 0xc));
        pos.y -= lbl_8053E084;
        fn_8017EC70(&pos, lbl_8053DFF4);
        if (*(s32*)(this_ + 0x234) != 0) break;
        if (*(s32*)(this_ + 0x26c) < 4) {
            (*(s32*)(this_ + 0x26c))++;
            *(s32*)(this_ + 0x234) = tbl->t7c[*(s32*)(this_ + 0x26c)];
            break;
        }
        *(f32*)(this_ + 0x288) = lbl_8053DFE8;
        *(s32*)(this_ + 0x26c) = 0;
        *(s32*)(this_ + 0x278) = 0;
        *(s32*)(this_ + 0x234) = tbl->t30[*(s32*)(this_ + 0x26c)];
        *(f32*)(this_ + 0x280) = lbl_8053E024;
        *(s32*)(this_ + 0x250) = 0;
        *(s32*)(this_ + 0x254) = 0;
        fn_8018A63C();
        *(s32*)(this_ + 0x230) = 0x16;
        break;
    case 17:
        fn_801546BC(this_ + 0x2b0);
        fn_801546BC(this_ + 0x3c);
        *(s32*)(this_ + 0x26c) = 0;
        *(s32*)(this_ + 0x234) += 30;
        fn_8018A684(&pos.x, (f32*)(this_ + 0xc));
        pos.x -= lbl_8053E07C;
        pos.y -= lbl_8053E088;
        fn_8013CC50(*(void**)(this_ + 4), &pos, 0xcb, lbl_8053E010, 1, 5, 0, 0, 1);
        fn_8013CC50(*(void**)(this_ + 4), &pos, 0xcc, lbl_8053E010, 1, 5, 0, 0, 1);
        *(s32*)(this_ + 0x25c) = 0;
        *(s32*)(this_ + 0x230) = 0x12;
    case 18:
        if (*(s32*)(this_ + 0x234) == 0) {
            *(s32*)(this_ + 0x278) = 1;
            fn_80154590(this_ + 0x60, lbl_8053DFE4, lbl_8053E08C, lbl_8053E04C, lbl_8053E090);
            if (*(s32*)(this_ + 0x26c) == 0) {
                fn_801F0E34(this_, 0x40043, 0);
                fn_801EEC98(this_, fn_801545E8(this_), &ang, &quad, 0, 0, 0, 0);
                if (quad < 0) {
                    *(s32*)(this_ + 0x230) = 8;
                    break;
                }
                *(f32*)(this_ + 0x3c) = lbl_8053E094 * fn_801544FC((s16)ang);
                *(f32*)(this_ + 0x40) = lbl_8053E094 * fn_801544E4((s16)ang);
            }
            (*(s32*)(this_ + 0x26c))++;
            *(s32*)(this_ + 0x234) = tbl->t48[*(s32*)(this_ + 0x26c)];
            if (*(s32*)(this_ + 0x26c) == 4) {
                *(s32*)(this_ + 0x234) = 50;
                *(s32*)(this_ + 0x230) = 0x13;
            }
        }
        if (*(s32*)(this_ + 0x278) == 1) {
            fn_8018A684(&pos.x, (f32*)(this_ + 0xc));
            *(f32*)(this_ + 0x10) -= *(f32*)(this_ + 0x14);
            *(f32*)(this_ + 0x14) = lbl_8053DFE8;
            fn_801F2B7C(this_, fn_80154510(this_), -1, 6);
            fn_8018A684((f32*)(this_ + 0xc), &pos.x);
        }
        break;
    case 19:
        if (*(s32*)(this_ + 0x234) != 0) {
            if (fn_801F6758(this_ + 0xc, *(s32*)(this_ + 4), lbl_8053E098)) {
                fn_801546BC(this_ + 0x2b0);
                fn_801546BC(this_ + 0x3c);
            }
            break;
        }
        if (fn_8015436C(*(f32*)(this_ + 0x3c) - *(f32*)(this_ + 0x2b0)) > lbl_8053E028) break;
        if (fn_8015436C(*(f32*)(this_ + 0x40) - *(f32*)(this_ + 0x2b4)) > lbl_8053E028) break;
        (*(s32*)(this_ + 0x26c))--;
        if (*(s32*)(this_ + 0x26c) >= 0) {
            *(s32*)(this_ + 0x234) = tbl->t48[*(s32*)(this_ + 0x26c)];
            break;
        }
        *(s32*)(this_ + 0x26c) = 0;
        fn_80154590(this_ + 0x60, lbl_8053DFE4, lbl_8053E08C, lbl_8053E084, lbl_8053DFFC);
        *(s32*)(this_ + 0x26c) = 0;
        *(s32*)(this_ + 0x234) = tbl->t5c[*(s32*)(this_ + 0x26c)];
        *(f32*)(this_ + 0x28c) = lbl_8053E024;
        *(s32*)(this_ + 0x278) = 2;
        *(s32*)(this_ + 0x230) = 8;
        break;
    case 22:
        if (*(f32*)(this_ + 0x14) < lbl_8053E028) *(f32*)(this_ + 0x14) = lbl_8053DFE8;
        if (*(s32*)(this_ + 0x254) == 0) {
            if (*(s32*)(this_ + 0x26c) < 5) {
                if (*(s32*)(this_ + 0x234) != 0) break;
                (*(s32*)(this_ + 0x26c))++;
                *(s32*)(this_ + 0x234) = tbl->t30[*(s32*)(this_ + 0x26c)];
                break;
            }
            *(s32*)(this_ + 0x254) = 1;
            break;
        }
        if ((*(s32*)(this_ + 0x250) & 0x1f) == 0) fn_801F0E34(this_, 0x40045, 0);
        if (*(s32*)(this_ + 0x234) != 0) break;
        *(s32*)(this_ + 0x26c) ^= 1;
        if (*(s32*)(this_ + 0x26c) == 4) {
            *(s32*)(this_ + 0x234) = 4;
        } else {
            *(s32*)(this_ + 0x234) = 8;
        }
        break;
    case 23:
        if (*(s32*)(this_ + 0x234) == 0) {
            (*(s32*)(this_ + 0x26c))--;
            *(s32*)(this_ + 0x234) = tbl->t30[*(s32*)(this_ + 0x26c)];
            *(f32*)(this_ + 0x280) = lbl_8053DFF4;
        }
        if (*(s32*)(this_ + 0x26c) > 0) break;
        *(f32*)(this_ + 0x28c) = lbl_8053DFE8;
        *(s32*)(this_ + 0x250) = 0;
        *(s32*)(this_ + 0x230) = 0x18;
        break;
    case 24:
        fn_801F71A4((f32*)(this_ + 0x2cc), lbl_8053E018, lbl_8053E004, lbl_8053E024);
        fn_801F71A4((f32*)(this_ + 0x2c8), lbl_8053DFE8, lbl_8053E004, lbl_8053E028);
        if (*(f32*)(this_ + 0x2c8) < lbl_8053E028) {
            fn_8018A684((f32*)(this_ + 0xc), (f32*)(this_ + 0x2e0));
            fn_8018A684((f32*)(this_ + 0x2d4), (f32*)(this_ + 0xc));
            *(f32*)(this_ + 0x290) = lbl_8053DFE8;
            *(s32*)(this_ + 0x230) = 0;
        }
        break;
    case 29:
        if (*(u32*)(this_ + 0x90) != 11) {
            for (i = 0, q = this_; i < 4; i++, q += 4) {
                if (i != *(u16*)(this_ + 0x94)) {
                    if (*(char**)(q + 0x2f4) != 0) fn_8018A5E0(*(char**)(q + 0x2f4));
                    if (*(char**)(q + 0x304) != 0) fn_8018A5E0(*(char**)(q + 0x304));
                } else {
                    if (*(char**)(q + 0x2f4) != 0) fn_8018A5D0(*(char**)(q + 0x2f4));
                    if (*(char**)(q + 0x304) != 0) fn_8018A5D0(*(char**)(q + 0x304));
                }
            }
        }
        if (*(f32*)(this_ + 0x3c) == lbl_8053DFE8 && *(f32*)(this_ + 0x40) == lbl_8053DFE8) break;
        for (i = 0, q = this_; i < 4; i++, q += 4) {
            if (*(void**)(q + 0x2f4) != 0) fn_8013CB44(*(void**)(q + 0x2f4), this_ + 0xc, 1, 2, 1);
            if (*(void**)(q + 0x304) != 0) fn_8013CB44(*(void**)(q + 0x304), this_ + 0xc, 1, 2, 1);
        }
        if (*(s32*)(this_ + 0x238) != 0) break;
        hit = 0;
        if (*(s32*)(this_ + 0x254) <= 50) {
            if (*(s32*)(this_ + 0x254) == 0) fn_801F0E34(this_, 0x3002b, 0);
            (*(s32*)(this_ + 0x254))++;
        }
        if (*(s32*)(this_ + 0x254) > 50 && fn_801F6758(this_ + 0xc, fn_8015461C(this_), lbl_8053DFE4)) {
            hit = 1;
            if (*(u32*)(this_ + 0x90) == 10 && *(u8*)(this_ + 0x2f0) != 0) {
                s32 a2;
                for (i = 0, q = this_; i < 4; i++, q += 4) {
                    void* e = *(void**)(q + 0x2f4);
                    if (e != 0) {
                        forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(((void* (*)(void))fn_8018A5F0)(), e);
                        *(void**)(q + 0x2f4) = 0;
                    }
                    e = *(void**)(q + 0x304);
                    if (e != 0) {
                        forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(((void* (*)(void))fn_8018A5F0)(), e);
                        *(void**)(q + 0x304) = 0;
                    }
                }
                fn_8013CC50(*(void**)(this_ + 4), this_ + 0xc, tbl->ta0[*(u16*)(this_ + 0x94)][0], lbl_8053DFF4, 1, 2, 0, 0, 1);
                fn_8013CC50(*(void**)(this_ + 4), this_ + 0xc, tbl->ta0[*(u16*)(this_ + 0x94)][1], lbl_8053DFF4, 1, 2, 0, 0, 1);
                a2 = (u16)fn_8015465C(lbl_8053E09C - *(f32*)(this_ + 0xc), lbl_8053E038 - *(f32*)(this_ + 0x10)) + 0xd000;
                fn_801546BC(&v54);
                for (i = 0; i < 7; i++, a2 += 0x1000) {
                    s32 h = fn_80154310('FGN2', fn_8015461C(this_), this_ + 0xc, 0xc, -1, -1);
                    if (h >= 0) {
                        fn_801F0E34(this_, 0x30037, 0);
                        o = fn_8015445C(h);
                        if (o != 0) {
                            s16 a3;
                            fn_8018A5A8(o, *(u16*)(this_ + 0x94));
                            a3 = a2;
                            v54.x = lbl_8053E018 * fn_801544FC(a3);
                            v54.y = lbl_8053E018 * fn_801544E4(a3);
                            fn_8017EAF8(o, &v54);
                        }
                    }
                }
                o = fn_8015445C(*(s32*)(this_ + 0x274));
                if (o != 0 && fn_8018A5B0(o) == 1) *(s32*)(o + 0x274) = -1;
                fn_8018A598(this_, 0);
                return;
            }
        }
        if (!hit) {
            k = fn_801F285C(this_, 0, 0, 1, -1);
            if (k >= 0 &&
                (*(u16*)(this_ + 0x94) == k || *(u16*)(this_ + 0x94) == fn_8022F3DC(k) || k == fn_8022F3DC(*(u16*)(this_ + 0x94))) &&
                *(u32*)(this_ + 0x90) == 10) {
                o = fn_8015445C(*(s32*)(this_ + 0x274));
                if (o != 0) {
                    f32 dx;
                    f32 dz;
                    *(u16*)(this_ + 0x94) = k;
                    (*(s32*)(this_ + 0x250))++;
                    *(f32*)(o + 0x28c) = lbl_8053E0A0 * (f32)*(s32*)(this_ + 0x250) + *(f32*)(o + 0x28c);
                    if (*(f32*)(o + 0x28c) > lbl_8053E018) *(f32*)(o + 0x28c) = lbl_8053E018;
                    *(s32*)(this_ + 0xd8) = 0;
                    fn_8023B6CC(k);
                    dx = fn_801544DC(o)[0] - *(f32*)(this_ + 0xc);
                    dz = lbl_8053DFE0 + fn_801544DC(o)[2];
                    ang = fn_8015465C(dx, fn_801544DC(o)[1] - dz - *(f32*)(this_ + 0x10));
                    fn_80230FD0(k, 0x20038);
                    fn_8013CC50(*(void**)(this_ + 4), this_ + 0xc, lbl_80539FC0[*(u16*)(this_ + 0x94)], lbl_8053DFF4, 1, 2, 0, 0, 1);
                    *(f32*)(this_ + 0x3c) = *(f32*)(o + 0x28c) * fn_801544FC((s16)ang);
                    *(f32*)(this_ + 0x40) = *(f32*)(o + 0x28c) * fn_801544E4((s16)ang);
                    *(u8*)(this_ + 0x2ef) = 1;
                    *(s32*)(this_ + 0x238) = 30;
                    *(s32*)(this_ + 0x23c) = 100;
                    return;
                }
            }
        }
        if (!hit) {
            if (*(s32*)(this_ + 0x23c) == 0 && fn_801F2B7C(this_, -100, -1, 1)) {
                fn_801F0E34(this_, 0x40042, 0);
                fn_801F0E34(this_, 0x30037, 0);
                hit = 1;
            }
            if ((k >= 0 && *(u32*)(this_ + 0x90) == 11) || lbl_8053AB84 == 1) {
                if (k >= 0) fn_8023B6CC(k);
                if (fn_80154744() < lbl_8053E004) {
                    fn_80154310('HART', fn_8015461C(this_), this_ + 0xc, 0, -1, -1);
                }
                hit = 1;
            }
        }
        if (hit || *(s32*)(this_ + 0x108) == 0) {
            o = fn_8015445C(*(s32*)(this_ + 0x274));
            for (i = 0, q = this_; i < 4; i++, q += 4) {
                void* e = *(void**)(q + 0x2f4);
                if (e != 0) {
                    forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(((void* (*)(void))fn_8018A5F0)(), e);
                    *(void**)(q + 0x2f4) = 0;
                }
                e = *(void**)(q + 0x304);
                if (e != 0) {
                    forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(((void* (*)(void))fn_8018A5F0)(), e);
                    *(void**)(q + 0x304) = 0;
                }
            }
            if (*(u32*)(this_ + 0x90) == 10) {
                fn_8013CC50(*(void**)(this_ + 4), this_ + 0xc, tbl->ta0[*(u16*)(this_ + 0x94)][0], lbl_8053DFF4, 1, 2, 0, 0, 1);
                fn_8013CC50(*(void**)(this_ + 4), this_ + 0xc, tbl->ta0[*(u16*)(this_ + 0x94)][1], lbl_8053DFF4, 1, 2, 0, 0, 1);
            } else {
                fn_8013CC50(*(void**)(this_ + 4), this_ + 0xc, 0x36e, lbl_8053DFF4, 1, 2, 0, 0, 1);
                fn_8013CC50(*(void**)(this_ + 4), this_ + 0xc, 0x36f, lbl_8053DFF4, 1, 2, 0, 0, 1);
            }
            if (o != 0) {
                *(f32*)(o + 0x28c) = lbl_8053E024;
                *(s32*)(o + 0x274) = -1;
                *(s32*)(this_ + 0x274) = -1;
            }
            fn_8018A598(this_, 0);
        }
        break;
    case 30:
        *(u16*)(this_ + 0x94) &= 3;
        *(s32*)(this_ + 0x2f4) = fn_8013CC50(*(void**)(this_ + 4), this_ + 0xc, tbl->t90[*(u16*)(this_ + 0x94)][0], lbl_8053E020, 1, 2, 0, 0, 1);
        *(s32*)(this_ + 0x304) = fn_8013CC50(*(void**)(this_ + 4), this_ + 0xc, tbl->t90[*(u16*)(this_ + 0x94)][1], lbl_8053E020, 1, 2, 0, 0, 1);
        *(s32*)(this_ + 0x230) = 0x1f;
    case 31:
        if (*(char**)(this_ + 0x2f4) != 0) {
            fn_8013CB44(*(char**)(this_ + 0x2f4), this_ + 0xc, 1, 2, 1);
            fn_8018A5C8(*(char**)(this_ + 0x2f4), *(f32*)(this_ + 0x290));
        }
        if (*(char**)(this_ + 0x304) != 0) {
            fn_8013CB44(*(char**)(this_ + 0x304), this_ + 0xc, 1, 2, 1);
            fn_8018A5C8(*(char**)(this_ + 0x304), *(f32*)(this_ + 0x290));
        }
        if (fn_801F2B7C(this_, -100, -1, 1)) {
            void* e = *(void**)(this_ + 0x2f4);
            if (e != 0) {
                forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(((void* (*)(void))fn_8018A5F0)(), e);
                *(void**)(this_ + 0x2f4) = 0;
            }
            e = *(void**)(this_ + 0x304);
            if (e != 0) {
                forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(((void* (*)(void))fn_8018A5F0)(), e);
                *(void**)(this_ + 0x304) = 0;
            }
            fn_8013CC50(*(void**)(this_ + 4), this_ + 0xc, 0x36e, lbl_8053E020, 1, 2, 0, 0, 1);
            fn_8013CC50(*(void**)(this_ + 4), this_ + 0xc, 0x36f, lbl_8053E020, 1, 2, 0, 0, 1);
            fn_801F0E34(this_, 0x30037, 0);
            fn_8018A598(this_, 0);
            break;
        }
        if (*(s32*)(this_ + 0x234) != 0 && lbl_8053AB84 != 1) break;
        fn_801F71A4((f32*)(this_ + 0x290), lbl_8053DFE8, lbl_8053E020, lbl_8053E018);
        if (*(f32*)(this_ + 0x290) < lbl_8053E040) fn_8018A598(this_, 0);
        break;
    case 25:
        if ((s32)fn_8018A660() == 0) break;
        *(s32*)(this_ + 0x26c) = 0;
        *(s32*)(this_ + 0x24c) = 0;
        *(s32*)(this_ + 0x250) = 0;
        *(s32*)(this_ + 0x234) = 0;
        *(s32*)(this_ + 0x278) = 3;
        *(s32*)(this_ + 0x26c) = 4;
        *(f32*)(this_ + 0x280) = lbl_8053E040;
        *(f32*)(this_ + 0x288) = lbl_8053DFFC;
        *(u8*)(this_ + 0x2ee) = 0;
        *(s32*)(this_ + 0x230) = 0x1a;
    case 26:
        if (fn_8015436C(*(f32*)(this_ + 0x14) - *(f32*)(this_ + 0x288)) <= lbl_8053DFF4) {
            if (*(void**)(this_ + 0x314) != 0) {
                fn_8017EAB4(*(void**)(this_ + 0x314));
                *(void**)(this_ + 0x314) = 0;
            }
            fn_8018A63C();
            ((ActorVt_fgn2*)this_)->v7();
        }
        break;
    case 28:
        fn_801F71A4((f32*)(this_ + 0x2cc), lbl_8053E018, lbl_8053E004, lbl_8053E024);
        fn_801F71A4((f32*)(this_ + 0x2c8), lbl_8053DFE8, lbl_8053E004, lbl_8053E028);
        if (*(f32*)(this_ + 0x2c8) < lbl_8053E028) {
            if (*(void**)(this_ + 0x314) != 0) {
                fn_8017EAB4(*(void**)(this_ + 0x314));
                *(void**)(this_ + 0x314) = 0;
            }
            fn_8018A598(this_, 0);
        }
        break;
    }

    if (*(s32*)(this_ + 0x230) == 9 || *(s32*)(this_ + 0x230) == 16 || *(s32*)(this_ + 0x230) == 23) {
        *(f32*)(this_ + 0x288) = lbl_8053E0A4 * fn_801544E4((s16)*(s32*)(this_ + 0x24c)) + lbl_8053DFFC;
        *(s32*)(this_ + 0x24c) += 0x300;
    }
    if (*(s32*)(this_ + 0x264) != 0) {
        if (lbl_8053AB84 == 1) {
            fn_801F0E34(this_, 0x40047, 0);
            if (*(s32*)(this_ + 0x268) >= 0) ((s32*)lbl_804C17A8)[*(s32*)(this_ + 0x268)] = 0;
            *(s32*)(this_ + 0x268) = -1;
            if (*(s32*)(this_ + 0x274) >= 0) {
                o = fn_8015445C(*(s32*)(this_ + 0x274));
                if (o != 0) fn_8018A598(o, 0);
            }
            *(s32*)(this_ + 0x230) = 0x1c;
        }
        return;
    }
    if (*(s32*)(this_ + 0x230) == 15 || *(s32*)(this_ + 0x230) == 16 || *(s32*)(this_ + 0x230) == 18 || *(s32*)(this_ + 0x230) == 19) {
        f32 z = *(f32*)(this_ + 0x14);
        s32 h;
        *(f32*)(this_ + 0x10) -= z;
        *(f32*)(this_ + 0x14) = lbl_8053DFE8;
        h = fn_801F2718(this_, 'FGN2');
        *(f32*)(this_ + 0x14) = z;
        *(f32*)(this_ + 0x10) += *(f32*)(this_ + 0x14);
        if (h < 0) return;
        o = fn_8015445C(h);
        if (o == 0) return;
        if (*(u16*)(this_ + 0x94) != fn_8018A590(o)) {
            if (*(u16*)(this_ + 0x94) != fn_8022F3DC(fn_8018A590(o))) {
                s32 t = fn_8022F3DC(*(u16*)(this_ + 0x94));
                if (t != fn_8018A590(o)) return;
            }
        }
        if (fn_801544C8(o) != 10) return;
        if (*(s32*)(this_ + 0x230) == 0x12) return;
        if (*(s32*)(this_ + 0x230) == 0x13) return;
        if (*(u8*)(o + 0x2ef) == 1) {
            f32 lim = lbl_8053E018;
            if (lbl_8053AB78 > 1) lim = lbl_8053E0A4;
            *(s32*)(o + 0x238) = 0;
            *(s32*)(o + 0x23c) = 0;
            if (*(f32*)(this_ + 0x28c) >= lim) {
                fn_8018A598(o, 0);
                if (*(s32*)(this_ + 0x268) >= 0) ((s32*)lbl_804C17A8)[*(s32*)(this_ + 0x268)] = 0;
                *(s32*)(this_ + 0x268) = -1;
                lbl_8053AB7C--;
                if (--lbl_8053AB78 <= 0) {
                    fn_8018A588(o, 0);
                    lbl_8053AB78 = 0;
                    lbl_8053AB7C = 0;
                    lbl_8053AB84 = 1;
                    *(u32*)(this_ + 0x90) = 0;
                    *(u16*)(this_ + 0x94) = 0;
                    *(s32*)(this_ + 0x27c) = *(u16*)(this_ + 0x94);
                    *(s32*)(this_ + 0x270) = lbl_80539FB8;
                    fn_8018A684((f32*)(this_ + 0x2d4), (f32*)(this_ + 0xc));
                    fn_801F0E34(this_, 0x40044, 0);
                    *(s32*)(this_ + 0x230) = 0x14;
                } else {
                    fn_8013CC50(*(void**)(this_ + 4), fn_801544DC(o), 0x556, lbl_8053E028, 0, 1, 0, 0, 1);
                    fn_801F0E34(this_, 0x40047, 0);
                    *(s32*)(this_ + 0x230) = 0x1c;
                }
            } else {
                *(u8*)(o + 0x2ef) = 0;
                *(s32*)(o + 0x254) = 1;
                fn_801F0E34(this_, 0x3002b, 0);
                *(s32*)(this_ + 0x230) = 13;
            }
        }
    }
}

extern "C" s32 fn_8022EA0C(s32 idx);
extern "C" u8 fn_8023F264(s32 idx);
extern "C" s32 fn_8023DE58(s32 idx);
extern "C" u8 fn_80230188(s32 idx);
extern "C" u8 fn_80236B50(s32 idx);
extern "C" u8 fn_8022DCD8(s32 idx);
extern s32 lbl_8053AB78;
extern const f32 lbl_8053DFF4;
extern const f32 lbl_8053E050;
#pragma opt_propagation off
extern "C" u16 fn_80189DEC(char* this_) {
    s32 cur = fn_8022EA0C(*(u16*)(this_ + 0x94));
    char* p = this_;
    s32 h;
    s32 i;
    s32 cand;
    u32 bits;
    char* rng;
    f32 f;
    if (cur < 0) {
        cur = 0;
    }
    if (fn_8023F264(cur) == 0) {
        goto retry;
    }
    h = *(s32*)(p + 0x4);
    if (h != fn_8023DE58(cur)) {
        goto retry;
    }
    if (fn_80230188(cur) != 0 || fn_80236B50(cur) != 0 || lbl_8053AB78 == 1) {
    retry:
        rng = lbl_8053AAF8;
        *(u32*)(rng + 0xb4) = *(u32*)(rng + 0xb4) * 0x19660d + 0x3c6ef35f;
        bits = (*(u32*)(rng + 0xb4) >> 9) | 0x3f800000;
        cand = (s32)(lbl_8053E050 * (*(f32*)&bits - lbl_8053DFF4));
        for (i = 0; i < 4; i++) {
            if (cand != cur && fn_8023F264(cand) != 0) {
                h = *(s32*)(p + 0x4);
                if (h == fn_8023DE58(cand) && fn_8022EA0C(cand) == cand && fn_80230188(cand) == 0 && fn_80236B50(cand) == 0 && fn_8022DCD8(cand) == 0) {
                    *(s16*)(p + 0x94) = cand;
                    if (lbl_8053AB78 == 1) {
                        *(s32*)(p + 0x27c) = *(u16*)(p + 0x94);
                    }
                    return *(u16*)(p + 0x94);
                }
            }
            cand++;
            cand &= 3;
        }
    }
    *(s16*)(p + 0x94) = cur;
    return *(u16*)(p + 0x94);
}
#pragma opt_propagation reset
extern "C" void __dt__5ActorFv(void* this_, int flag);
extern "C" void __dl__FPv(void* this_);
extern "C" void fn_801EE434(void* handle);
extern "C" void* fn_802D6A9C(void);
extern "C" void fn_802D7440(void* mgr, s32 a);
extern "C" void fn_8022ADCC(void);
extern "C" char* fn_801F666C(void* mgr, s32 handle);
extern void* lbl_804A1A98[];
struct Handles_fgn2 { u8 pad[0x2f4]; void* a[4]; void* b[4]; void* c; };

// FGN2 destructor
extern "C" void* fn_80189F74(char* this_, s16 freeFlag) {
    if (this_ != 0) {
        *(void**)this_ = lbl_804A1A98;
        s32 h;
        for (int i = 0; i < 4; i++) {
            fn_801EE434(((Handles_fgn2*)this_)->a[i]);
            fn_801EE434(((Handles_fgn2*)this_)->b[i]);
        }
        fn_801EE434(((Handles_fgn2*)this_)->c);
        if (*(u32*)(this_ + 0x90) == 0) {
            fn_802D7440(fn_802D6A9C(), 1);
            fn_8022ADCC();
        }
        if (*(u32*)(this_ + 0x90) == 10) {
            h = *(s32*)(this_ + 0x274);
            if (h >= 0) {
                char* c = fn_801F666C(fn_801F856C(), h);
                if (c != 0) {
                    *(f32*)(c + 0x28c) = 3.0f;
                    *(s32*)(this_ + 0x274) = -1;
                }
            }
        }
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

extern const f32 lbl_8053DFE0;
extern const f32 lbl_8053DFE4;
extern const f32 lbl_8053DFFC;
extern const f32 lbl_8053E00C;
extern const f32 lbl_8053E010;
extern const f32 lbl_8053E01C;
extern const f32 lbl_8053E084;
extern const f32 lbl_8053E08C;
extern const f32 lbl_8053E098;
extern const f32 lbl_8053E0B0;
extern const f32 lbl_8053E0B4;
extern const f32 lbl_8053E0B8;
extern const f64 lbl_8053E0C0;
extern s32 lbl_80539FB8;
extern s32 lbl_8053AB7C;
extern s32 lbl_8053AB80;
extern u8 lbl_80539FBC;
extern u8 lbl_8053AB84;
extern char lbl_804A19F0[];
extern "C" s32 fn_8013CC50(void* room, void* pos, u16 id, f32 f, s32 a, s32 b, s32 c, s32 d, s32 e);
#pragma opt_propagation off
extern "C" void fn_8018A070(char* this_) {
    char* tbl;
    char* p;
    char* entry;
    s32 k;
    s32 off;
    char* h;
    off = 0;
    p = this_;
    *(u16*)(this_ + 0x94) = (*(u32*)(this_ + 0x90) >> 4) & 0xf;
    *(u32*)(this_ + 0x90) &= 0xf;
    *(s32*)(this_ + 0x24c) = off;
    *(s32*)(this_ + 0x250) = off;
    *(s32*)(this_ + 0x254) = off;
    *(s32*)(this_ + 0x258) = off;
    *(s32*)(this_ + 0x25c) = off;
    *(s32*)(this_ + 0x260) = off;
    *(s32*)(this_ + 0x264) = off;
    *(s32*)(this_ + 0x268) = off;
    *(s32*)(this_ + 0x234) = off;
    *(s32*)(this_ + 0x238) = off;
    *(s32*)(this_ + 0x23c) = off;
    *(s32*)(this_ + 0x240) = off;
    *(s32*)(this_ + 0x244) = off;
    *(s32*)(this_ + 0x248) = off;
    *(u8*)(this_ + 0x196) = 1;
    *(s32*)(this_ + 0x26c) = off;
    *(f32*)(this_ + 0x2ac) = lbl_8053DFE8;
    *(f32*)(this_ + 0x2b8) = lbl_8053DFE8;
    *(f32*)(this_ + 0x2b4) = lbl_8053DFE8;
    *(f32*)(this_ + 0x2b0) = lbl_8053DFE8;
    *(f32*)(this_ + 0x44) = lbl_8053DFE8;
    *(f32*)(this_ + 0x40) = lbl_8053DFE8;
    *(f32*)(this_ + 0x3c) = lbl_8053DFE8;
    *(s32*)(this_ + 0x2f4) = off;
    *(s32*)(this_ + 0x304) = off;
    *(s32*)(this_ + 0x2f8) = off;
    *(s32*)(this_ + 0x308) = off;
    *(s32*)(this_ + 0x2fc) = off;
    *(s32*)(this_ + 0x30c) = off;
    *(s32*)(this_ + 0x300) = off;
    *(s32*)(this_ + 0x310) = off;
    *(s32*)(this_ + 0x314) = off;
    *(f32*)(this_ + 0x14) = lbl_8053DFF4;
    *(f32*)(this_ + 0x280) = lbl_8053E010;
    *(f32*)(this_ + 0x28c) = lbl_8053DFE8;
    *(u8*)(this_ + 0x2ef) = off;
    *(u32*)(this_ + 0x274) = -1;
    *(s32*)(this_ + 0x278) = 2;
    *(u16*)(this_ + 0x2ec) = off;
    *(f32*)(this_ + 0x294) = lbl_8053E01C;
    *(f32*)(this_ + 0x2a0) = *(f32*)(lbl_804A1960 + *(u16*)(this_ + 0x94) * 12);
    *(f32*)(this_ + 0x298) = lbl_8053E01C;
    *(f32*)(this_ + 0x2a4) = *(f32*)(lbl_804A1960 + *(u16*)(this_ + 0x94) * 12 + 4);
    *(f32*)(this_ + 0x29c) = lbl_8053E01C;
    *(f32*)(this_ + 0x2a8) = *(f32*)(lbl_804A1960 + *(u16*)(this_ + 0x94) * 12 + 8);
    *(u32*)(this_ + 0x108) = 10000;
    *(u8*)(this_ + 0x2f0) = off;
    *(f32*)(this_ + 0x290) = lbl_8053E01C;
    *(f32*)(this_ + 0x284) = lbl_8053DFE8;
    *(f32*)(this_ + 0x288) = lbl_8053DFE8;
    *(f32*)(this_ + 0x2c8) = lbl_8053DFF4;
    *(f32*)(this_ + 0x2cc) = lbl_8053DFF4;
    *(f32*)(this_ + 0x2d0) = lbl_8053DFF4;
    fn_8018A684((f32*)(this_ + 0x2bc), (f32*)(this_ + 0xc));
    *(f32*)(this_ + 0x2c0) = *(f32*)(this_ + 0x2c0) + lbl_8053DFE0;
    *(f32*)(this_ + 0x2d4) = *(f32*)(this_ + 0xc);
    *(f32*)(this_ + 0x2d8) = *(f32*)(this_ + 0x10);
    *(f32*)(this_ + 0x2dc) = *(f32*)(this_ + 0x14);

    switch (*(s32*)(this_ + 0x90)) {
    case 0: default:
        *(f32*)(this_ + 0x60) = lbl_8053DFE4;
        *(f32*)(this_ + 0x64) = lbl_8053E08C;
        *(f32*)(this_ + 0x68) = lbl_8053E084;
        *(f32*)(this_ + 0x6c) = lbl_8053DFFC;
        *(f32*)(this_ + 0x80) = lbl_8053E08C;
        *(f32*)(this_ + 0x84) = lbl_8053E08C;
        *(f32*)(this_ + 0x88) = lbl_8053DFE0;
        *(f32*)(this_ + 0x8c) = lbl_8053DFE0;
        *(f32*)(this_ + 0x290) = lbl_8053DFE8;
        *(f32*)(this_ + 0xc) = *(f32*)(this_ + 0xc) - lbl_8053E00C;
        fn_8018A684((f32*)(this_ + 0x2e0), (f32*)(this_ + 0xc));
        fn_8018A684((f32*)(this_ + 0x2d4), (f32*)(this_ + 0xc));
        fn_802D7440(fn_802D6A9C(), 0);
        lbl_80539FB8 = 100;
        lbl_8053AB78 = 0;
        lbl_8053AB7C = 0;
        lbl_8053AB80 = 0;
        lbl_80539FBC = 0;
        lbl_8053AB84 = 0;
        *(u32*)(lbl_804C17A8 + 0) = 0;
        *(u32*)(lbl_804C17A8 + 4) = 0;
        *(u32*)(lbl_804C17A8 + 8) = 0;
        *(u32*)(lbl_804C17A8 + 12) = 0;
        *(s32*)(this_ + 0x114) = 2;
        *(f32*)(this_ + 0x288) = lbl_8053DFFC;
        *(u8*)(this_ + 0x2ee) = 1;
        *(u32*)(this_ + 0x230) = 0;
        break;
    case 1:
        *(f32*)(this_ + 0x60) = lbl_8053DFE4;
        *(f32*)(this_ + 0x64) = lbl_8053E08C;
        *(f32*)(this_ + 0x68) = lbl_8053E084;
        *(f32*)(this_ + 0x6c) = lbl_8053DFFC;
        *(f32*)(this_ + 0x80) = lbl_8053E08C;
        *(f32*)(this_ + 0x84) = lbl_8053E08C;
        *(f32*)(this_ + 0x88) = lbl_8053DFE0;
        *(f32*)(this_ + 0x8c) = lbl_8053DFE0;
        *(f32*)(this_ + 0x290) = lbl_8053DFE8;
        *(f32*)(this_ + 0x2d4) += lbl_8053E098 * (f32)*(u16*)(this_ + 0x94);
        *(s32*)(this_ + 0x114) = 2;
        *(f32*)(this_ + 0x288) = lbl_8053DFFC;
        *(u8*)(this_ + 0x2ee) = 1;
        *(s32*)(this_ + 0x230) = 5;
        break;
    case 10:
        tbl = lbl_804A19F0;
        p = this_;
        for (k = 0; k < 4; k++) {
            entry = tbl + off;
            *(s32*)(p + 0x2f4) = fn_8013CC50(*(void**)(this_ + 4), this_ + 0xc, *(u16*)entry, lbl_8053DFF4, 1, 2, 0, 0, 1);
            *(s32*)(p + 0x304) = fn_8013CC50(*(void**)(this_ + 4), this_ + 0xc, *(u16*)(entry + 2), lbl_8053DFF4, 1, 2, 0, 0, 1);
            if (k != *(u16*)(this_ + 0x94)) {
                h = *(char**)(p + 0x2f4);
                if (h != 0) {
                    *(u32*)(h + 0xf4) |= 4;
                }
                h = *(char**)(p + 0x304);
                if (h != 0) {
                    *(u32*)(h + 0xf4) |= 4;
                }
            }
            off += 4;
            p += 4;
        }
        *(u8*)(this_ + 0x2f0) = 0xb;
        if (lbl_8053AB78 == 1) {
            *(u8*)(this_ + 0x2f0) = 6;
        }

    case 11:
        *(f32*)(this_ + 0x2d0) = lbl_8053DFE8;
        *(f32*)(this_ + 0x2cc) = lbl_8053DFE8;
        *(f32*)(this_ + 0x2c8) = lbl_8053DFE8;
        *(u8*)(this_ + 0x2ee) = 2;
        *(f32*)(this_ + 0x60) = lbl_8053E0B0;
        *(f32*)(this_ + 0x64) = lbl_8053E0B0;
        *(f32*)(this_ + 0x68) = lbl_8053E0B4;
        *(f32*)(this_ + 0x6c) = lbl_8053E0B4;
        *(f32*)(this_ + 0x80) = lbl_8053E0B8;
        *(f32*)(this_ + 0x84) = lbl_8053E0B8;
        *(f32*)(this_ + 0x88) = lbl_8053E010;
        *(f32*)(this_ + 0x8c) = lbl_8053E010;
        if (*(u32*)(this_ + 0x90) == 11) {
            *(s32*)(this_ + 0x2f4) = fn_8013CC50(*(void**)(this_ + 4), this_ + 0xc, 0x37a, lbl_8053DFF4, 1, 2, 0, 0, 1);
            *(s32*)(this_ + 0x304) = fn_8013CC50(*(void**)(this_ + 4), this_ + 0xc, 0x37b, lbl_8053DFF4, 1, 2, 0, 0, 1);
        }
        *(s32*)(this_ + 0x118) = 4;
        *(s32*)(this_ + 0x230) = 0x1d;
        break;
    case 12:
        *(s32*)(this_ + 0x234) = 0x1e;
        *(u8*)(this_ + 0x2ee) = 2;
        *(f32*)(this_ + 0x60) = lbl_8053E0B8;
        *(f32*)(this_ + 0x64) = lbl_8053E0B8;
        *(f32*)(this_ + 0x68) = lbl_8053E010;
        *(f32*)(this_ + 0x6c) = lbl_8053E010;
        *(f32*)(this_ + 0x80) = lbl_8053E0B8;
        *(f32*)(this_ + 0x84) = lbl_8053E0B8;
        *(f32*)(this_ + 0x88) = lbl_8053E010;
        *(f32*)(this_ + 0x8c) = lbl_8053E010;
        *(s32*)(this_ + 0x118) = 2;
        *(s32*)(this_ + 0x230) = 0x1e;
        break;
    }
    *(s32*)(this_ + 0x27c) = *(u16*)(this_ + 0x94);
    *(s32*)(this_ + 0x270) = lbl_80539FB8 << 2;
}
#pragma opt_propagation reset


#include "JSystem/JAudio/JASFakeMatchFSA.h"
