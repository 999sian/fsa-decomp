#include "types.h"
#include "Game/Actor.h"
#include "Game/SinitPoolChain.h"
#include "Game/ItemBase.h"
#define Vec SDKVec
#include "JSystem/JMath/JMath.h"
#include "JSystem/JGeometry/Vec.h"
#undef Vec

class ActorResMgr {
public:
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void* vf18(u32 type, const char* name);
};

extern "C" void* fn_801F856C(void);
extern "C" void* fn_801F666C(void*, s32);
extern void* lbl_804A00C8[];
extern f32 lbl_8053D378;
extern f32 lbl_8053D39C;
extern "C" void __dt__5ActorFv(void*, s32);
extern "C" void __dl__FPv(void*);
extern "C" s32 fn_801F6874(u32 x);
extern "C" u16 fn_8022461C(void* p, s32 b);
extern "C" u8 fn_802DE9A0(void);
extern "C" const f32 sincosTable___5JMath[];
extern f32 lbl_8053D388;
extern f32 lbl_8053D3D8;
extern f32 lbl_8053D37C, lbl_8053D380, lbl_8053D38C, lbl_8053D390, lbl_8053D394, lbl_8053D3C0;
extern f32 lbl_8053D3A4, lbl_8053D3C4, lbl_8053D3F4, lbl_8053D3FC, lbl_8053D410, lbl_8053D414;
extern f32 lbl_8053D418, lbl_8053D41C;
extern void* lbl_8053AAF8;
extern s32 lbl_8053AB50;
extern u32 lbl_8049FDC8[];
extern s32 lbl_8049FFD8[];
extern char lbl_80529DEC[];
extern "C" double sin(double x);
extern "C" double cos(double x);
extern "C" void fn_801F06F0(void* this_, const char* name, s32 id, DrawRec* rec, s32 p5, f32 a, f32 b);
extern "C" void fn_802F86CC(void*, void*, void*, s32, f32, f32, DrawRec*);
extern const char lbl_80465E00[];
extern const char lbl_80465E14[];
extern u8* lbl_8053AB10;
extern const f32 lbl_8053D384;
extern "C" void fn_801555D8(char* self) {
    if (*(u16*)(self + 0x94) == 2) {
        return;
    }
    if (*(s32*)(self + 0x278) != 0) {
        return;
    }
    DrawRec rec;
    f32 mtx[3][4];
    f32 ss;
    f32 cz;
    f32 cs,a0,a1,a2,a3,a4,a5,a6,a7,a8;
    f32 cc;
    f32 sx;
    f32 sy;
    f32 sz;
    f32 cx;
    f32 cy;
    f32 ay;
    f32 s;
    mtx[0][3] = 0.0f;
    mtx[1][3] = 0.0f;
    mtx[2][3] = 0.0f;
    if (*(s32*)(lbl_80529DEC + 0x118) == 0 && *(s32*)(lbl_80529DEC + 0x11c) == 3 && *(u32*)(self + 0x90) == 2) {
        rec.ids[2] = 4;
    }
    if (*(s32*)(self + 0x230) == 0xd) {
        ay = *(f32*)(self + 0x29c);
        s = *(f32*)(self + 0x2a0);
        sx = (f32)sin(lbl_8053D378);
        sy = (f32)sin(ay);
        sz = (f32)sin(lbl_8053D378);
        cx = (f32)cos(lbl_8053D378);
        cy = (f32)cos(ay);
        cz = (f32)cos(lbl_8053D378);
        rec.w18 = mtx;
        cc = cx * cz;
        ss = sx * sy;
        cs = cx * sz;
        a0 = cy * cz;
        a1 = cy * sz;
        a2 = -sy;
        a3 = ss * cz - cs;
        a4 = ss * sz + cc;
        a5 = sx * cy;
        a6 = cc * sy + sx * sz;
        a7 = cs * sy - sx * cz;
        a8 = cx * cy;
        mtx[0][0] = s * a0;
        mtx[1][0] = s * a1;
        mtx[2][0] = s * a2;
        mtx[0][1] = s * a3;
        mtx[1][1] = s * a4;
        mtx[2][1] = s * a5;
        mtx[0][2] = s * a6;
        mtx[1][2] = s * a7;
        mtx[2][2] = s * a8;
        if (*(u32*)(self + 0x90) == 2) {
            fn_801F06F0(self, lbl_80465E00, *(s32*)(self + 0x274) + 0x114, &rec, 0, lbl_8053D37C, lbl_8053D37C);
            return;
        }
        if (*(f32*)(self + 0x29c) == lbl_8053D378) {
            s32 id = *(s32*)(self + 0x274) + 0x4f;
            if (*(s32*)(self + 0x4) < 8) {
                void* res = (*(ActorResMgr**)((u8*)lbl_8053AAF8 + 0xa4))->vf18('SOB ', lbl_80465E00);
                fn_802F86CC(*(void**)(lbl_8053AB10 + 0x20), self + 0xc, res, id, lbl_8053D37C, lbl_8053D37C, &rec);
            }
        } else {
            s32 id = *(s32*)(self + 0x274) + 0x8f;
            if (*(s32*)(self + 0x4) < 8) {
                void* res = (*(ActorResMgr**)((u8*)lbl_8053AAF8 + 0xa4))->vf18('SOB ', lbl_80465E14);
                fn_802F86CC(*(void**)(lbl_8053AB10 + 0x20), self + 0xc, res, id, lbl_8053D37C, lbl_8053D37C, &rec);
            }
        }
        return;
    }
    if (*(u32*)(self + 0x90) == 3) {
        f32 s = *(f32*)(self + 0x298);
        mtx[0][0] = s;
        mtx[0][1] = lbl_8053D378;
        mtx[0][2] = lbl_8053D378;
        mtx[1][0] = lbl_8053D378;
        mtx[1][1] = s;
        mtx[1][2] = lbl_8053D378;
        mtx[2][0] = lbl_8053D378;
        mtx[2][1] = lbl_8053D378;
        mtx[2][2] = s;
        rec.w18 = mtx;
    }
    if (*(u32*)(self + 0x90) == 2) {
        fn_801F06F0(self, lbl_80465E00, *(s32*)(self + 0x274) + 0x114, &rec, 0, lbl_8053D37C, lbl_8053D37C);
    } else if (*(u32*)(self + 0x90) != 3) {
        fn_801F06F0(self, lbl_80465E00, *(s32*)(self + 0x274) + 0x4f, &rec, 0, lbl_8053D37C, lbl_8053D37C);
    }
    if (*(u32*)(self + 0x90) == 3) {
        const JGeometry::TVec3f saved = *(JGeometry::TVec3f*)(self + 0xc);
        ((Vec*)(self + 0xc))->y = ((Vec*)(self + 0xc))->y - lbl_8053D380;
        fn_801F06F0(self, lbl_80465E00, *(s32*)(self + 0x274) + 0x4f, &rec, -1, 1.0f, 1.0f);
        ((Vec*)(self + 0xc))->x = saved.x;
        ((Vec*)(self + 0xc))->y = saved.y;
        ((Vec*)(self + 0xc))->z = saved.z;
        f32 s = lbl_8053D384;
        mtx[0][0] = s;
        mtx[0][1] = lbl_8053D378;
        mtx[0][2] = lbl_8053D378;
        mtx[1][0] = lbl_8053D378;
        mtx[1][1] = s;
        mtx[1][2] = lbl_8053D378;
        mtx[2][0] = lbl_8053D378;
        mtx[2][1] = lbl_8053D378;
        mtx[2][2] = s;
        rec.w18 = mtx;
        if (*(s32*)(self + 0x4) < 8) {
            void* res = (*(ActorResMgr**)((u8*)lbl_8053AAF8 + 0xa4))->vf18('SOB ', lbl_80465E00);
            fn_802F86CC(*(void**)(lbl_8053AB10 + 0x20), self + 0xc, res, 0x6f, lbl_8053D37C, lbl_8053D37C, &rec);
        }
    }
}

class OctorokActor : public Actor {
public:
    virtual u8 v19();
};

extern "C" void fn_802D6A9C(void);
extern "C" u8 fn_802DCD0C(void);
extern "C" void fn_801583D4(void* thisObj, f32 x, f32 y, f32 z);
extern "C" void fn_801583E4(f32* dst, const f32* src);
extern "C" f32 fn_80154744(void);
extern "C" f32 fn_80154378(f32);
extern "C" void fn_80154590(void*, f32, f32, f32, f32);
extern "C" s32 fn_801F2718(void*, u32);
extern "C" u32 fn_80226998(void* p, s32 layer);
extern "C" u8 fn_8022517C(void* p, s32 layer);
extern "C" u8 fn_802DEB58(void);
extern "C" s32 fn_801F7818(void* pool, u32 type, s32 room, char** out, s32 exceptId);
extern "C" s32 ClassifyBamAngleToQuadrant(u16 angle);
extern "C" s32 Actor_CreateByID(void*, u32, s32, void*, s32, s32, s32);
extern "C" void fn_801F71A4(f32*, f32, f32, f32);
extern "C" void fn_801F2B7C(void*, s32, s32, s32);
extern "C" void fn_801F0E34(void*, s32, s32);
extern "C" void* fn_8013CC50(s32, void*, s32, s32, s32, s32, s32, s32, f32);
extern "C" s32 fn_801F3D94(void*, s32);
extern "C" u8 fn_801F2618(void*, s32, s32);
extern "C" void fn_801EEC98(void*, s32, u16*, s32*, f32*, s32*, s32, s32);
extern "C" u8 fn_801F2FAC(void*);
extern "C" u8 fn_801F2DB4(void*, u32, u32, s32);
extern "C" u8 fn_8023F264(s32);
extern "C" f32* fn_8023E724(s32);
extern f32 lbl_8049FDA8[];
extern f32 lbl_8053D398, lbl_8053D3A0, lbl_8053D3A8, lbl_8053D3AC, lbl_8053D3B0, lbl_8053D3B4;
extern f32 lbl_8053D3B8, lbl_8053D3BC, lbl_8053D3C8, lbl_8053D3CC, lbl_8053D3D0, lbl_8053D3D4;
extern f32 lbl_8053D3DC, lbl_8053D3E0, lbl_8053D3E4, lbl_8053D3E8, lbl_8053D3EC, lbl_8053D3F0;
extern f32 lbl_8053D3F8, lbl_8053D400, lbl_8053D404;
extern "C" void fn_80155B44(char* self) {
    if (*(u16*)(self + 0x94) == 2) {
        if (*(u16*)(self + 0x2aa) == 0xffff) {
            fn_802D6A9C();
            fn_802DCD0C();
        }
        return;
    }
    s32 st = *(s32*)(self + 0x230);
    if (st == 0x8 || st == 0xb) {
        return;
    }
    if (*(s32*)(self + 0x254) == 0) {
        if (*(u32*)(self + 0x90) == 2) {
            if (*(s32*)(self + 0x284) >= 0) {
                return;
            }
        }
    }
}

extern "C" s32 fn_80157C68(char* self) {
    if (*(s32*)(self + 0x230) == 0xd) {
        return 1;
    }
    if (*(f32*)(self + 0x14) > lbl_8053D3D8) {
        return 0;
    }
    *(f32*)(self + 0x2b8) = *(f32*)(self + 0xc);
    *(f32*)(self + 0x2bc) = *(f32*)(self + 0x10);
    *(f32*)(self + 0x2c0) = *(f32*)(self + 0x14);
    *(f32*)(self + 0x2b8) = (f32)((s32)*(f32*)(self + 0x2b8) & 0xFFF8);
    *(f32*)(self + 0x2bc) = (f32)((s32)*(f32*)(self + 0x2bc) & 0xFFF8);
    s32 angle = (s16)fn_801F6874(*(u32*)(self + 0x98));
    *(f32*)(self + 0x2b8) = lbl_8053D388 * JMath::sincosTable_.mTable[(u16)angle >> 5].first + *(f32*)(self + 0x2b8);
    angle = (s16)fn_801F6874(*(u32*)(self + 0x98));
    *(f32*)(self + 0x2bc) = lbl_8053D388 * JMath::sincosTable_.mTable[(u16)angle >> 5].second + *(f32*)(self + 0x2bc);
    s32 k = (u16)fn_8022461C(self + 0x2b8, *(s32*)(self + 4));
    if ((u32)(k - 2) <= 1 || k == 0xe) {
        if (k == 0xe && fn_802DE9A0() == 1) {
            *(u8*)(self + 0x2a8) = 1;
        }
        *(s32*)(self + 0xd8) = 0;
        *(s32*)(self + 0xdc) = 0;
        *(f32*)(self + 0x3c) = 0.0f;
        *(f32*)(self + 0x40) = 0.0f;
        *(f32*)(self + 0x44) = 0.0f;
        *(f32*)(self + 0x2ac) = 0.0f;
        *(f32*)(self + 0x2b0) = 0.0f;
        *(f32*)(self + 0x2b4) = 0.0f;
        *(s32*)(self + 0x254) = 10000;
        *(s32*)(self + 0x230) = 0xc;
        *(s32*)(self + 0x108) = 200;
        return 1;
    }
    return 0;
}

extern "C" void fn_80157E20(char* self) {
    s32 idx = *(s32*)(self + 0x284);
    if (idx >= 0) {
        void* p = fn_801F666C(fn_801F856C(), idx);
        if (p != NULL) {
            JGeometry::TVec3f v;
            v.x = 0.0f;
            v.y = 0.0f;
            v.z = 5.0f;
            *(JGeometry::TVec3f*)((char*)p + 0x3c) = v;
        }
        *(s32*)(self + 0x284) = -1;
    }
    if (*(s32*)(self + 0x108) <= 0) {
        s32 idx2 = *(s32*)(self + 0x280);
        if (idx2 >= 0) {
            void* p = fn_801F666C(fn_801F856C(), idx2);
            if (p != NULL) *(s32*)((char*)p + 0x290) -= 1;
        }
    }
}

extern "C" void* fn_80157ED0(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        *(void**)this_ = lbl_804A00C8;
        char* p = (char*)this_;
        s32 idx = *(s32*)(p + 0x280);
        if (idx >= 0) {
            void* found = fn_801F666C(fn_801F856C(), idx);
            if (found != 0) *(s32*)((char*)found + 0x290) -= 1;
        }
        idx = *(s32*)(p + 0x284);
        if (idx >= 0) {
            void* found = fn_801F666C(fn_801F856C(), idx);
            if (found != 0) {
                JGeometry::TVec3f v;
                v.x = 0.0f;
                v.y = 0.0f;
                v.z = 5.0f;
                *(JGeometry::TVec3f*)((char*)found + 0x3c) = v;
            }
            *(s32*)(p + 0x284) = -1;
        }
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) __dl__FPv(this_);
    }
    return this_;
}

extern "C" void fn_80157FB0(char* self) {
    char* rng;
    u32 seed;
    u32 bits;
    u32 bits2;
    s32 i;
    f32 frand;
    *(f32*)(self + 0x60) = -8.0f;
    *(f32*)(self + 0x64) = -12.0f;
    *(f32*)(self + 0x68) = 8.0f;
    *(f32*)(self + 0x6c) = 12.0f;
    *(f32*)(self + 0x84) = *(f32*)(self + 0x80) = -6.0f;
    *(f32*)(self + 0x8c) = *(f32*)(self + 0x88) = 6.0f;
    *(f32*)(self + 0x74) = *(f32*)(self + 0x70) = -10.0f;
    *(f32*)(self + 0x7c) = *(f32*)(self + 0x78) = 10.0f;
    *(u16*)(self + 0x94) = (u16)((*(u32*)(self + 0x90) >> 16) & 0xff);
    *(s32*)(self + 0x280) = *(u32*)(self + 0x90) >> 24;
    *(s32*)(self + 0x28c) = 0;
    if (*(s32*)(self + 0x280) == 0) {
        *(s32*)(self + 0x280) = -1;
    }
    for (s32 once = 0; once < 1; ++once) {
    *(s32*)(self + 0x25c) = 0;
    *(s32*)(self + 0x260) = 0;
    *(s32*)(self + 0x264) = 0;
    *(s32*)(self + 0x268) = 0;
    *(s32*)(self + 0x26c) = 0;
    *(s32*)(self + 0x270) = 0;
    *(s32*)(self + 0x238) = 0;
    *(s32*)(self + 0x23c) = 0;
    *(s32*)(self + 0x240) = 0;
    *(s32*)(self + 0x244) = 0;
    *(s32*)(self + 0x248) = 0;
    *(s32*)(self + 0x24c) = 0;
    *(s32*)(self + 0x250) = 0;
    *(s32*)(self + 0x254) = 0;
    *(s32*)(self + 0x258) = 0;
    *(u32*)(self + 0x90) &= 0xff;
    *(u32*)(self + 0x108) = lbl_8049FDC8[*(u32*)(self + 0x90) * 2];
    *(s32*)(self + 0x274) = 0;
    *(s32*)(self + 0x278) = 0;
    *(f32*)(self + 0x298) = 1.0f;
    *(f32*)(self + 0x2b4) = 0.0f;
    *(f32*)(self + 0x2b0) = 0.0f;
    *(f32*)(self + 0x2ac) = 0.0f;
    *(f32*)(self + 0x44) = 0.0f;
    *(f32*)(self + 0x40) = 0.0f;
    *(f32*)(self + 0x3c) = 0.0f;
    rng = (char*)lbl_8053AAF8;
    *(u32*)(rng + 0xb4) = *(u32*)(rng + 0xb4) * 0x19660d + 0x3c6ef35f;
    frand = *(f32*)&(bits = (*(u32*)(rng + 0xb4) >> 9) | 0x3f800000);
    *(u32*)(self + 0x98) = (s32)(3.99f * (frand - 1.0f)) & 3;
    *(u8*)(self + 0x2a8) = 0;
    *(s32*)(self + 0x238) = 8;
    *(s32*)(self + 0x284) = -1;
    *(s32*)(self + 0x27c) = lbl_8053AB50;
    *(u16*)(self + 0x2aa) = 0xffff;
    lbl_8053AB50++;
    *(u32*)(self + 0xb0) = 0x12205;
    if (*(u16*)(self + 0x94) == 2 || *(u32*)(self + 0x90) == 3) {
        *(u32*)(self + 0xb0) = 0x4000000;
    }
    }
    *(s32*)(self + 0x290) = 0;
    if (*(u32*)(self + 0x90) == 2 && *(s32*)(lbl_80529DEC + 0x118) == 0 && *(s32*)(lbl_80529DEC + 0x11c) == 3) {
        *(s32*)(self + 0x108) = 1;
        for (i = 0; i < 6; i++) {
            if ((s32)(0.1f * *(f32*)(self + 0xc)) == lbl_8049FFD8[i * 2] &&
                (s32)(0.1f * *(f32*)(self + 0x10)) == lbl_8049FFD8[i * 2 + 1]) {
                *(s32*)(self + 0x290) = i;
                break;
            }
        }
    }
    *(f32*)(self + 0x2a4) = 0.7f;
    if (*(u16*)(self + 0x94) == 1) {
        *(f32*)(self + 0x2a4) = 1.4f;
    }
    rng = (char*)lbl_8053AAF8;
    *(u32*)(rng + 0xb4) = *(u32*)(rng + 0xb4) * 0x19660d + 0x3c6ef35f;
    frand = *(f32*)&(bits2 = (*(u32*)(rng + 0xb4) >> 9) | 0x3f800000);
    *(f32*)(self + 0x294) = 1.5f * *(f32*)(self + 0x2a4) + 0.2f * (frand - 1.0f);
    *(u16*)(self + 0x234) = 0;
    switch (*(s32*)(self + 0x90)) {
    case 2:
        *(s32*)(self + 0xbc) = 4;
        *(s32*)(self + 0xb8) = 1;
        *(s32*)(self + 0x230) = 0xf;
        break;
    case 1:
    default:
        *(s32*)(self + 0xbc) = 2;
        *(s32*)(self + 0xb8) = 1;
        *(s32*)(self + 0x230) = 0;
        break;
    case 3:
        *(f32*)(self + 0x298) = 0.0f;
        *(s32*)(self + 0x278) = 1;
        *(s32*)(self + 0x230) = 8;
        break;
    }
    *(f32*)(self + 0x29c) = 0.0f;
    *(f32*)(self + 0x2a0) = 1.0f;
    *(s32*)(self + 0x288) = 0;
    if (*(s32*)(self + 0x280) >= 0) {
        *(s32*)(self + 0x230) = 0xe;
    }
}

extern "C" void fn_801583D4(void* thisObj, f32 x, f32 y, f32 z) {
	*(f32*)((char*)thisObj + 0x0) = x;
	*(f32*)((char*)thisObj + 0x4) = y;
	*(f32*)((char*)thisObj + 0x8) = z;
}

extern "C" void fn_801583E4(f32* dst, const f32* src) { dst[0] = src[0]; dst[1] = src[1]; dst[2] = src[2]; }

void __sinit_tu_801555D8_cpp(void) {
}

