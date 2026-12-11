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
f32 lbl_8049FDA8[8] = { -5.0f, 21.0f, 5.0f, 21.0f, -8.0f, 23.0f, 10.0f, 18.0f };
u32 lbl_8049FDC8[8] = { 12, 4, 12, 1, 12, 6, 12, 2 };
s32 lbl_8049FDE8[16] = { 0, 1, 2, 0, 5, 6, 7, 5, 10, 11, 12, 10, 15, 16, 17, 15 };
s32 lbl_8049FE28[4] = { 40, 8, 8, 0 };
s32 lbl_8049FE38[16] = { 0, 3, 0, 4, 5, 8, 5, 9, 10, 13, 10, 14, 15, 18, 15, 19 };
s32 lbl_8049FE78[16] = { 0, 3, 0, 2, 1, 3, 1, 2, 2, 1, 2, 0, 3, 1, 3, 0 };
s32 lbl_8049FEB8[16] = { 0, 1, 0, 2, 8, 9, 8, 10, 16, 17, 16, 18, 24, 25, 24, 26 };
s32 lbl_8049FEF8[4] = { 6, 8, 6, 8 };
s32 lbl_8049FF08[4] = { 16, 24, 8, 0 };
s32 lbl_8049FF18[16] = { 0, 6, 0, 7, 8, 14, 8, 15, 16, 22, 16, 23, 24, 30, 24, 31 };
s32 lbl_8049FF58[16] = { 0, 3, 0, 2, 1, 3, 1, 2, 2, 1, 2, 0, 3, 1, 3, 0 };
s32 lbl_8049FF98[16] = { 0, 3, 4, 5, 8, 11, 12, 13, 16, 19, 20, 21, 24, 27, 28, 29 };
s32 lbl_8049FFD8[12] = { 66, 250, 87, 250, 68, 105, 84, 105, 90, 90, 63, 90 };
f32 lbl_804A0008[24][2] = {
    { 777.0f, 0.0f }, { -1.5f, 0.0f }, { 0.0f, 2.7f }, { -0.35f, -1.5f },
    { 1.5f, 0.0f }, { 777.0f, 0.0f }, { 0.0f, 2.7f }, { 0.0f, -1.5f },
    { 1.7f, 0.0f }, { -2.0f, 0.0f }, { 0.12f, 1.0f }, { 0.0f, -1.2f },
    { 2.0f, 0.0f }, { -1.7f, 0.0f }, { 0.15f, 1.0f }, { 0.0f, -1.2f },
    { 1.36f, 0.0f }, { -1.2f, 0.0f }, { 0.0f, 2.0f }, { -0.2f, -0.7f },
    { 1.2f, 0.0f }, { -1.36f, 0.0f }, { 0.0f, 2.0f }, { -0.2f, -0.7f },
};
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
    virtual s32 v19();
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
    char* tbl = (char*)lbl_8049FDA8;
    u16 angle = 0;
    f32 dist = 0.0f;
    s32 dir = 0;
    u8 hit = 0;
    u8 flag = 1;
    JGeometry::TVec3<f32> pos = *(JGeometry::TVec3<f32>*)(self + 0xc);
    char* list[1024];
    char* o;
    s32 idx;
    s32 i;
    s32 n;

    if (*(u16*)(self + 0x94) == 2) {
        if (*(u16*)(self + 0x2aa) == 0xffff) {
            fn_802D6A9C();
            if (!fn_802DCD0C()) {
                f32 xy[2];
                xy[0] = *(f32*)(self + 0xc);
                xy[1] = *(f32*)(self + 0x10);
                *(u16*)(self + 0x2aa) = fn_80226998(xy, *(s32*)(self + 0x4));
            }
            return;
        } else {
            f32 xy[2];
            xy[0] = *(f32*)(self + 0xc);
            xy[1] = *(f32*)(self + 0x10);
            if (*(u16*)(self + 0x2aa) == (u16)fn_80226998(xy, *(s32*)(self + 0x4))) {
                return;
            }
            *(s32*)(self + 0x254) = 0x28;
            *(u16*)(self + 0x94) = 0;
        }
    }
    if (*(s32*)(self + 0x254) == 1) {
        *(u32*)(self + 0xb0) = 0x12205;
        if (*(u32*)(self + 0x90) == 3) {
            *(u32*)(self + 0xb0) = 0x12202;
        }
    }
    if (*(u32*)(self + 0x90) == 3 && fn_8022461C(self + 0xc, *(s32*)(self + 0x4)) != 0x21 &&
        !fn_8022517C(self + 0xc, *(s32*)(self + 0x4))) {
        *(f32*)(self + 0x298) = lbl_8053D37C;
        *(s32*)(self + 0x278) = 0;
        *(u16*)(self + 0x94) = 0;
        *(u32*)(self + 0xb0) = 0x12205;
        *(u32*)(self + 0x90) = 0;
        *(s32*)(self + 0xbc) = 2;
        *(s32*)(self + 0xb8) = 1;
        *(s32*)(self + 0x230) = 0;
    }
    if (*(s32*)(self + 0x230) == 8 || *(s32*)(self + 0x230) == 0xb || *(u32*)(self + 0x90) == 3) {
        flag = 0;
    }
    if (fn_801F3D94(self, flag) != 0) {
        if (*(u32*)(self + 0x90) == 3) {
            *(f32*)(self + 0x44) = lbl_8053D378;
            *(f32*)(self + 0x40) = lbl_8053D378;
            *(f32*)(self + 0x3c) = lbl_8053D378;
            *(f32*)(self + 0x2b4) = lbl_8053D378;
            *(f32*)(self + 0x2b0) = lbl_8053D378;
            *(f32*)(self + 0x2ac) = lbl_8053D378;
        }
        if (!((OctorokActor*)self)->v19()) {
            fn_801F2618(self, 0, 0);
        }
        return;
    }
    if (*(s32*)(self + 0x230) != 8 && *(s32*)(self + 0x230) != 0xb) {
        if (*(s32*)(self + 0x254) == 0) {
            u32 kind = 'NULL';
            if (*(u32*)(self + 0x90) == 2 && *(s32*)(self + 0x258) == 0 && *(s32*)(self + 0x284) < 0) {
                fn_80154590(self + 0x60, lbl_8053D388, lbl_8053D388, lbl_8053D38C, lbl_8053D38C);
                *(s32*)(self + 0x284) = fn_801F2718(self, 'HBMB');
                fn_80154590(self + 0x60, lbl_8053D390, lbl_8053D390, lbl_8053D394, lbl_8053D394);
                idx = *(s32*)(self + 0x284);
                if (idx >= 0) {
                    o = (char*)fn_801F666C(fn_801F856C(), idx);
                    if (o != 0) {
                        if (*(s32*)(o + 0x238) != 0 && *(u16*)(o + 0x94) == 0) {
                            JGeometry::TVec3<f32> v;
                            f32* off;
                            *(s32*)(self + 0x98) = ClassifyBamAngleToQuadrant((s32)(JMath::atanTable_.atan2_(*(f32*)(o + 0xc) - *(f32*)(self + 0xc), *(f32*)(o + 0x10) - *(f32*)(self + 0x10)) * lbl_8053D398));
                            fn_801583E4(&pos.x, (f32*)(self + 0xc));
                            off = (f32*)(tbl + *(s32*)(self + 0x98) * 8);
                            pos.x += off[0];
                            pos.z += off[1];
                            fn_801583D4(&v, lbl_8053D378, lbl_8053D378, lbl_8053D378);
                            *(JGeometry::TVec3<f32>*)(o + 0x3c) = v;
                            kind = 'HBMB';
                            *(JGeometry::TVec3<f32>*)(o + 0xc) = pos;
                            *(u32*)(o + 0x90) = 6;
                            *(s32*)(o + 0x24c) = 0;
                            *(s32*)(o + 0x238) = 200;
                            *(s32*)(o + 0x240) = 50;
                            *(s32*)(o + 0x230) = 0;
                            *(s32*)(self + 0x238) = 0;
                            *(s32*)(self + 0x23c) = 0;
                            *(s32*)(self + 0x25c) = 1;
                            *(s32*)(self + 0x260) = 1;
                            *(s32*)(self + 0x258) = 20;
                        } else {
                            *(s32*)(self + 0x284) = -1;
                        }
                    } else {
                        *(s32*)(self + 0x284) = -1;
                    }
                }
            }
            if (*(s32*)(self + 0x290) != 2 && *(s32*)(self + 0x290) != 3 && *(s32*)(self + 0x290) != 4 && *(s32*)(self + 0x290) != 5) {
                if (fn_801F2FAC(self) || fn_801F2DB4(self, 'NULL', kind, 0)) {
                    if (*(s32*)(self + 0x108) <= 0) {
                        *(s32*)(self + 0xbc) = 2;
                    }
                    if (*(u32*)(self + 0x90) == 3) {
                        *(f32*)(self + 0x44) = lbl_8053D378;
                        *(f32*)(self + 0x40) = lbl_8053D378;
                        *(f32*)(self + 0x3c) = lbl_8053D378;
                        *(f32*)(self + 0x2b4) = lbl_8053D378;
                        *(f32*)(self + 0x2b0) = lbl_8053D378;
                        *(f32*)(self + 0x2ac) = lbl_8053D378;
                        fn_801F2618(self, 0, 0);
                        return;
                    }
                    if (*(s32*)(self + 0x230) != 3 && *(s32*)(self + 0x230) != 0xc && *(s32*)(self + 0x230) != 0xd &&
                        *(s32*)(self + 0x230) != 4 && *(u32*)(self + 0x90) != 2) {
                        *(s32*)(self + 0x230) = 3;
                    }
                    idx = *(s32*)(self + 0x284);
                    if (idx >= 0) {
                        o = (char*)fn_801F666C(fn_801F856C(), idx);
                        if (o != 0) {
                            JGeometry::TVec3<f32> v;
                            fn_801583D4(&v, lbl_8053D378, lbl_8053D378, lbl_8053D39C);
                            *(JGeometry::TVec3<f32>*)(o + 0x3c) = v;
                        }
                        *(s32*)(self + 0x284) = -1;
                    }
                    fn_801F2618(self, 0, 0);
                    return;
                }
            }
        }
    } else {
        if (fn_801F2DB4(self, 'BLZE', 'NULL', 0)) {
            fn_801F2618(self, 0, 0);
            return;
        }
    }
    if (*(s32*)(self + 0x230) != 0xc && *(s32*)(self + 0x230) != 0xd) {
        fn_801EEC98(self, *(s32*)(self + 0x198), &angle, &dir, &dist, (s32*)(self + 0x268), 0, 0);
        if (dir == -1) {
            if (*(s32*)(self + 0x230) == 3 || *(s32*)(self + 0x230) == 4) {
                *(s32*)(self + 0x230) = 0;
            }
            if (*(s32*)(self + 0x230) == 9) {
                *(s32*)(self + 0x230) = 0xb;
            }
        }
        fn_801F71A4((f32*)(self + 0x3c), *(f32*)(self + 0x2ac), lbl_8053D3A0, lbl_8053D37C);
        fn_801F71A4((f32*)(self + 0x40), *(f32*)(self + 0x2b0), lbl_8053D3A0, lbl_8053D37C);
        ((JGeometry::TVec3<f32>*)(self + 0xc))->add(*(JGeometry::TVec3<f32>*)(self + 0x3c));
        if (*(f32*)(self + 0x298) > lbl_8053D3A4) {
            fn_801F2B7C(self, -100, -1, 1);
        }
        if (*(s32*)(self + 0x9c) >= 0) {
            fn_801F0E34(self, 0x40010, 0);
        }
        if (*(s32*)(self + 0x230) == 0 || *(s32*)(self + 0x230) == 4 || *(s32*)(self + 0x230) == 5) {
            hit = fn_801F2618(self, 0, 0);
        }
    }
    switch (*(s32*)(self + 0x230)) {
    case 0:
        if (hit && *(s32*)(self + 0x24c) == 0) {
            *(f32*)(self + 0x2b4) = lbl_8053D378;
            *(f32*)(self + 0x2b0) = lbl_8053D378;
            *(f32*)(self + 0x2ac) = lbl_8053D378;
            *(f32*)(self + 0x44) = lbl_8053D378;
            *(f32*)(self + 0x40) = lbl_8053D378;
            *(f32*)(self + 0x3c) = lbl_8053D378;
            *(s32*)(self + 0x238) = 8;
            *(s32*)(self + 0x98) += 1;
            *(s32*)(self + 0x98) &= 3;
            *(s32*)(self + 0x274) = ((s32*)(tbl + 0x160))[*(s32*)(self + 0x98)];
            *(s32*)(self + 0x230) = 1;
        } else if (*(s32*)(self + 0x23c) == 0) {
            *(f32*)(self + 0x2b4) = lbl_8053D378;
            *(f32*)(self + 0x2b0) = lbl_8053D378;
            *(f32*)(self + 0x2ac) = lbl_8053D378;
            *(s32*)(self + 0x25c) = 0;
            *(s32*)(self + 0x260) = (s32)(lbl_8053D3A8 * fn_80154744()) + 1;
            *(s32*)(self + 0x238) = 8;
            *(s32*)(self + 0x230) = 2;
        } else {
            if (*(s32*)(self + 0x238) == 0) {
                *(s32*)(self + 0x25c) += 1;
                *(s32*)(self + 0x25c) &= 3;
                *(s32*)(self + 0x238) = ((s32*)(tbl + 0x150))[*(s32*)(self + 0x25c)];
            }
            *(s32*)(self + 0x274) = ((s32*)(tbl + 0x110))[*(s32*)(self + 0x98) * 4 + *(s32*)(self + 0x25c)];
            if (*(s32*)(self + 0x280) >= 0 && *(s32*)(self + 0x288) == 1) {
                *(s32*)(self + 0x230) = 3;
            }
            if (*(s32*)(self + 0x240) == 0 && dir == *(s32*)(self + 0x98) && dist <= lbl_8053D3AC) {
                *(s32*)(self + 0x230) = 3;
            }
        }
        break;
    case 1:
        if (*(s32*)(self + 0x238) == 0) {
            switch (*(s32*)(self + 0x98)) {
            case 0:
                *(f32*)(self + 0x2ac) = *(f32*)(self + 0x2a4);
                *(f32*)(self + 0x2b0) = lbl_8053D378;
                *(f32*)(self + 0x2b4) = lbl_8053D378;
                break;
            case 1:
                *(f32*)(self + 0x2ac) = -*(f32*)(self + 0x2a4);
                *(f32*)(self + 0x2b0) = lbl_8053D378;
                *(f32*)(self + 0x2b4) = lbl_8053D378;
                break;
            case 2:
                *(f32*)(self + 0x2ac) = lbl_8053D378;
                *(f32*)(self + 0x2b0) = *(f32*)(self + 0x2a4);
                *(f32*)(self + 0x2b4) = lbl_8053D378;
                break;
            case 3:
                *(f32*)(self + 0x2ac) = lbl_8053D378;
                *(f32*)(self + 0x2b0) = -*(f32*)(self + 0x2a4);
                *(f32*)(self + 0x2b4) = lbl_8053D378;
                break;
            }
            *(s32*)(self + 0x25c) = 0;
            *(s32*)(self + 0x238) = 20;
            if (*(s32*)(self + 0x23c) < 10) {
                *(s32*)(self + 0x23c) = 10;
            }
            *(s32*)(self + 0x24c) = 10;
            *(s32*)(self + 0x230) = 0;
        }
        break;
    case 2:
        if (*(s32*)(self + 0x238) == 0) {
            *(s32*)(self + 0x25c) += 1;
            *(s32*)(self + 0x25c) &= 3;
            *(s32*)(self + 0x238) = 0xf;
            if (*(s32*)(self + 0x260) <= 0) {
                if ((*(s32*)(self + 0x98) & 2) == 0) {
                    if (fn_80154744() < lbl_8053D3B0) {
                        *(s32*)(self + 0x98) = 2;
                    } else {
                        *(s32*)(self + 0x98) = 3;
                    }
                } else {
                    if (fn_80154744() < lbl_8053D3B0) {
                        *(s32*)(self + 0x98) = 0;
                    } else {
                        *(s32*)(self + 0x98) = 1;
                    }
                }
                switch (*(s32*)(self + 0x98)) {
                case 0:
                    *(f32*)(self + 0x2ac) = *(f32*)(self + 0x2a4);
                    *(f32*)(self + 0x2b0) = lbl_8053D378;
                    *(f32*)(self + 0x2b4) = lbl_8053D378;
                    break;
                case 1:
                    *(f32*)(self + 0x2ac) = -*(f32*)(self + 0x2a4);
                    *(f32*)(self + 0x2b0) = lbl_8053D378;
                    *(f32*)(self + 0x2b4) = lbl_8053D378;
                    break;
                case 2:
                    *(f32*)(self + 0x2ac) = lbl_8053D378;
                    *(f32*)(self + 0x2b0) = *(f32*)(self + 0x2a4);
                    *(f32*)(self + 0x2b4) = lbl_8053D378;
                    break;
                case 3:
                    *(f32*)(self + 0x2ac) = lbl_8053D378;
                    *(f32*)(self + 0x2b0) = -*(f32*)(self + 0x2a4);
                    *(f32*)(self + 0x2b4) = lbl_8053D378;
                    break;
                }
                *(s32*)(self + 0x23c) = (s32)(lbl_8053D3B4 * fn_80154744()) + 0x32;
                *(s32*)(self + 0x25c) = 0;
                *(s32*)(self + 0x238) = 8;
                *(s32*)(self + 0x230) = 0;
            } else if (*(s32*)(self + 0x25c) == 0) {
                *(s32*)(self + 0x260) = *(s32*)(self + 0x260) - 1;
            }
        }
        if (dir == ((s32*)(tbl + 0x1b0))[*(s32*)(self + 0x98) * 4 + *(s32*)(self + 0x25c)] && dist <= lbl_8053D3AC) {
            *(s32*)(self + 0x230) = 3;
        }
        *(s32*)(self + 0x274) = ((s32*)(tbl + 0x170))[*(s32*)(self + 0x98) * 4 + *(s32*)(self + 0x25c)];
        break;
    case 3:
        *(f32*)(self + 0x2b4) = lbl_8053D378;
        *(f32*)(self + 0x2b0) = lbl_8053D378;
        *(f32*)(self + 0x2ac) = lbl_8053D378;
        *(s32*)(self + 0x25c) = 0;
        *(s32*)(self + 0x260) = 0;
        *(s32*)(self + 0x264) = 0;
        *(s32*)(self + 0x268) = 0;
        *(s32*)(self + 0x26c) = 0;
        *(s32*)(self + 0x270) = 0;
        *(s32*)(self + 0x238) = 0;
        *(s32*)(self + 0x23c) = 20;
        fn_801583E4(&pos.x, (f32*)(self + 0xc));
        pos.y -= lbl_8053D3B8;
        fn_8013CC50(*(s32*)(self + 0x4), &pos, 0x33b, 0, 1, 0, 0, 1, lbl_8053D37C);
        fn_801F0E34(self, 0x40063, 0);
        fn_801F0E34(self, 0x40009, 0);
        *(s32*)(self + 0x23c) = (s32)(lbl_8053D3BC * fn_80154744()) + 250;
        *(s32*)(self + 0x240) = (s32)(lbl_8053D3C0 * ((f32)(*(s32*)(self + 0x27c) & 7) * fn_80154744())) + 70;
        if (dir != -1) {
            *(s32*)(self + 0x98) = dir;
        }
        *(s32*)(self + 0x264) = 0;
        if (*(s32*)(self + 0x98) == 0) {
            *(s32*)(self + 0x264) = 0xc000;
        } else if (*(s32*)(self + 0x98) == 1) {
            *(s32*)(self + 0x264) = 0x4000;
        } else if (*(s32*)(self + 0x98) == 2) {
            *(s32*)(self + 0x264) = 0x8000;
        }
        *(f32*)(self + 0x294) = lbl_8053D3C4 * *(f32*)(self + 0x2a4) + lbl_8053D3A4 * fn_80154744();
        *(s32*)(self + 0x230) = 4;
        if (*(s32*)(self + 0x280) == -2) {
            *(s32*)(self + 0x240) = (s32)(lbl_8053D3AC * fn_80154744()) + 150;
            *(s32*)(self + 0x230) = 5;
            break;
        }
        if (*(s32*)(self + 0x280) >= 0 && *(s32*)(self + 0x288) == 1) {
            *(s32*)(self + 0x240) = 20;
            *(s32*)(self + 0x244) = 20;
        }
    case 4:
        if (hit) {
            *(f32*)(self + 0x44) = lbl_8053D378;
            *(f32*)(self + 0x40) = lbl_8053D378;
            *(f32*)(self + 0x3c) = lbl_8053D378;
            *(s32*)(self + 0x264) += 0x4000;
            *(s32*)(self + 0x264) &= 0xf000;
        }
        if (*(s32*)(self + 0x250) == 0 && *(s32*)(self + 0x268) >= 0 && fn_8023F264(*(s32*)(self + 0x268))) {
            f32 s;
            f32 c;
            f32* p;
            f32 dx;
            f32 dy;
            if (dir != -1) {
                *(s32*)(self + 0x98) = dir;
            }
            s = JMath::sincosTable_.sinShort(*(s32*)(self + 0x264));
            c = JMath::sincosTable_.cosShort(*(s32*)(self + 0x264));
            p = fn_8023E724(*(s32*)(self + 0x268));
            dx = *(f32*)(self + 0xc) - (lbl_8053D3C8 * s + p[0]);
            dy = *(f32*)(self + 0x10) - (lbl_8053D3C8 * c + p[1]);
            dist = fn_80154378(dx * dx + dy * dy);
            angle = (s32)(JMath::atanTable_.atan2_(-dx, -dy) * lbl_8053D398);
            if (dir != -1) {
                *(s32*)(self + 0x98) = dir;
            }
            idx = *(s32*)(self + 0x280);
            if (idx >= 0 && *(s32*)(self + 0x288) == 1) {
                o = (char*)fn_801F666C(fn_801F856C(), idx);
                if (o != 0) {
                    dx = *(f32*)(o + 0xc) - *(f32*)(self + 0xc);
                    dy = *(f32*)(o + 0x10) - *(f32*)(self + 0x10);
                    *(s32*)(self + 0x250) = (s32)((f32)(*(s32*)(self + 0x27c) & 7) * fn_80154744()) + 20;
                    if (fn_80154378(dx * dx + dy * dy) > lbl_8053D3CC) {
                        angle = (s32)(JMath::atanTable_.atan2_(dx, dy) * lbl_8053D398);
                        angle += (s32)(lbl_8053D3D0 - lbl_8053D3D4 * fn_80154744());
                    }
                }
            }
            *(f32*)(self + 0x2ac) = *(f32*)(self + 0x294) * JMath::sincosTable_.sinShort(angle);
            *(f32*)(self + 0x2b0) = *(f32*)(self + 0x294) * JMath::sincosTable_.cosShort(angle);
        }
        if ((dist < lbl_8053D3D8 && *(s32*)(self + 0x244) == 0) || *(s32*)(self + 0x240) == 0) {
            *(s32*)(self + 0x25c) = 0;
            *(f32*)(self + 0x2b4) = lbl_8053D378;
            *(f32*)(self + 0x2b0) = lbl_8053D378;
            *(f32*)(self + 0x2ac) = lbl_8053D378;
            *(s32*)(self + 0x238) = 8;
            *(s32*)(self + 0x230) = 6;
        }
        break;
    case 5:
        if (hit) {
            *(f32*)(self + 0x44) = lbl_8053D378;
            *(f32*)(self + 0x40) = lbl_8053D378;
            *(f32*)(self + 0x3c) = lbl_8053D378;
            *(u16*)(self + 0x234) = fn_801F6874(*(u32*)(self + 0x98));
            *(s32*)(self + 0x248) = 0x28;
            if (*(s32*)(self + 0x26c) == 0) {
                if (fn_80154744() < lbl_8053D3B0) {
                    *(u16*)(self + 0x234) -= 0x4000;
                } else {
                    *(u16*)(self + 0x234) += 0x4000;
                }
                *(s32*)(self + 0x26c) += 1;
            } else {
                *(s32*)(self + 0x26c) = 0;
                *(u16*)(self + 0x234) += 0x8000;
            }
        }
        if (*(s32*)(self + 0x248) == 0) {
            *(u16*)(self + 0x234) = angle + 0x8000;
            *(s32*)(self + 0x26c) = 0;
        }
        *(s32*)(self + 0x98) = ClassifyBamAngleToQuadrant(*(u16*)(self + 0x234));
        *(f32*)(self + 0x2ac) = lbl_8053D3C4 * JMath::sincosTable_.sinShort(*(u16*)(self + 0x234));
        *(f32*)(self + 0x2b0) = lbl_8053D3C4 * JMath::sincosTable_.cosShort(*(u16*)(self + 0x234));
        if (*(s32*)(self + 0x240) == 0) {
            *(s32*)(self + 0x238) = 20;
            *(s32*)(self + 0x23c) = (s32)(lbl_8053D3B4 * fn_80154744()) + 0x32;
            *(s32*)(self + 0x240) = (s32)((f32)(*(s32*)(self + 0x27c) & 7) * fn_80154744()) + 30;
            *(f32*)(self + 0x2b4) = lbl_8053D378;
            *(f32*)(self + 0x2b0) = lbl_8053D378;
            *(f32*)(self + 0x2ac) = lbl_8053D378;
            *(s32*)(self + 0x230) = 0;
        }
        break;
    case 9:
        if (dir >= 0) {
            *(s32*)(self + 0x98) = dir;
        }
        idx = *(s32*)(self + 0x280);
        if ((idx < 0 && (dist > lbl_8053D3AC || dir < 0)) || (idx >= 0 && *(s32*)(self + 0x288) == 1)) {
            *(s32*)(self + 0x230) = 0xb;
            break;
        }
        if (idx == -2) {
            ((Actor*)self)->v07();
            break;
        }
        *(s32*)(self + 0x23c) = 10;
    case 6:
        if (*(s32*)(self + 0x238) != 0) {
            *(s32*)(self + 0x274) = ((s32*)(tbl + 0x1f0))[*(s32*)(self + 0x98) * 4 + *(s32*)(self + 0x25c)];
            break;
        }
        *(s32*)(self + 0x25c) += 1;
        *(s32*)(self + 0x25c) &= 3;
        *(s32*)(self + 0x238) = 8;
        switch (*(s32*)(self + 0x25c)) {
        case 0:
            *(s32*)(self + 0x238) = 0xf;
            if (*(s32*)(self + 0x23c) == 0) {
                *(f32*)(self + 0x2b4) = lbl_8053D378;
                *(f32*)(self + 0x2b0) = lbl_8053D378;
                *(f32*)(self + 0x2ac) = lbl_8053D378;
                *(s32*)(self + 0x25c) = 0;
                *(s32*)(self + 0x260) = 0;
                *(s32*)(self + 0x264) = 0;
                *(s32*)(self + 0x268) = 0;
                *(s32*)(self + 0x26c) = 0;
                *(s32*)(self + 0x270) = 0;
                *(s32*)(self + 0x238) = 20;
                *(s32*)(self + 0x23c) = (s32)(lbl_8053D3B4 * fn_80154744()) + 0x32;
                *(s32*)(self + 0x240) = (s32)((f32)(*(s32*)(self + 0x27c) & 7) * fn_80154744()) + 30;
                *(s32*)(self + 0x230) = 0;
            } else if (*(u32*)(self + 0x90) != 3) {
                *(s32*)(self + 0x238) = 8;
                *(s32*)(self + 0x244) = 10;
                *(s32*)(self + 0x240) = (s32)(lbl_8053D3C8 * ((f32)(*(s32*)(self + 0x27c) & 7) * fn_80154744())) + 70;
                *(s32*)(self + 0x230) = 4;
                if (*(s32*)(self + 0x280) == -2) {
                    *(s32*)(self + 0x240) = (s32)(lbl_8053D3AC * fn_80154744()) + 150;
                    *(s32*)(self + 0x230) = 5;
                }
            }
            break;
        case 2:
            fn_801583E4(&pos.x, (f32*)(self + 0xc));
            switch (*(s32*)(self + 0x98)) {
            case 0:
                pos.x += lbl_8053D3D8;
                if (*(s32*)(self + 0x230) == 9) {
                    pos.y -= lbl_8053D3C0;
                } else {
                    pos.y -= lbl_8053D3DC;
                }
                break;
            case 1:
                pos.x -= lbl_8053D3D8;
                if (*(s32*)(self + 0x230) == 9) {
                    pos.y -= lbl_8053D3C0;
                } else {
                    pos.y -= lbl_8053D3DC;
                }
                break;
            case 2:
                pos.x -= lbl_8053D3D8;
                break;
            case 3:
                pos.x += lbl_8053D3D8;
                pos.y -= lbl_8053D3C0;
                break;
            }
            idx = Actor_CreateByID(fn_801F856C(), 'OKTM', *(s32*)(self + 0x4), &pos, 1, -1, -1);
            if (idx >= 0) {
                o = (char*)fn_801F666C(fn_801F856C(), idx);
                fn_801F0E34(self, 0x40085, 0);
                fn_801F0E34(self, 0x4000d, 0);
                if (o != 0) {
                    JGeometry::TVec3<f32> v;
                    switch (*(s32*)(self + 0x98)) {
                    case 0:
                        v.x = lbl_8053D3E0;
                        v.y = lbl_8053D378;
                        v.z = lbl_8053D378;
                        break;
                    case 1:
                        v.x = lbl_8053D3E4;
                        v.y = lbl_8053D378;
                        v.z = lbl_8053D378;
                        break;
                    case 2:
                        v.x = lbl_8053D378;
                        v.y = lbl_8053D3E0;
                        v.z = lbl_8053D378;
                        break;
                    case 3:
                        v.x = lbl_8053D378;
                        v.y = lbl_8053D3E4;
                        v.z = lbl_8053D378;
                        break;
                    }
                    *(s32*)(o + 0x98) = *(s32*)(self + 0x98);
                    *(JGeometry::TVec3<f32>*)(o + 0x3c) = v;
                    *(s32*)(o + 0x23c) = 5;
                }
            }
            break;
        case 3:
            if (*(s32*)(self + 0x230) == 9) {
                *(s32*)(self + 0x270) += 1;
                if (*(s32*)(self + 0x270) >= 3) {
                    *(s32*)(self + 0x270) = 0;
                    *(s32*)(self + 0x238) = 0x32;
                }
            }
            break;
        }
        *(s32*)(self + 0x274) = ((s32*)(tbl + 0x1f0))[*(s32*)(self + 0x98) * 4 + *(s32*)(self + 0x25c)];
        break;
    case 7:
        if (dist <= lbl_8053D3CC) {
            *(s32*)(self + 0x230) = 3;
        }
        break;
    case 8:
        if (*(s32*)(self + 0x248) == 1) {
            *(s32*)(self + 0x278) = 1;
        }
        idx = *(s32*)(self + 0x280);
        if (idx == -2) {
            ((Actor*)self)->v07();
            break;
        }
        if (dir < 0) {
            break;
        }
        if ((*(s32*)(self + 0x248) == 0 && dist < lbl_8053D3E8 && idx < 0) || (idx >= 0 && *(s32*)(self + 0x288) == 0)) {
            fn_8013CC50(*(s32*)(self + 0x4), self + 0xc, 0x358, 0, 1, 0, 0, 1, lbl_8053D3EC);
            *(s32*)(self + 0x278) = 0;
            *(u32*)(self + 0xb0) = 0x12202;
            fn_801F0E34(self, 0x40067, 0);
            *(s32*)(self + 0x230) = 0xa;
        }
        break;
    case 0xa:
        fn_801F71A4((f32*)(self + 0x298), lbl_8053D37C, lbl_8053D3A0, lbl_8053D37C);
        if (*(f32*)(self + 0x298) > lbl_8053D3F0) {
            *(f32*)(self + 0x298) = lbl_8053D37C;
            *(s32*)(self + 0x270) = 0;
            *(s32*)(self + 0x230) = 9;
        }
        break;
    case 0xb:
        *(u32*)(self + 0xb0) = 0x4000000;
        fn_801F71A4((f32*)(self + 0x298), lbl_8053D378, lbl_8053D3A0, lbl_8053D37C);
        if (*(f32*)(self + 0x298) < lbl_8053D3F4) {
            fn_8013CC50(*(s32*)(self + 0x4), self + 0xc, 0x358, 0, 1, 0, 0, 1, lbl_8053D3EC);
            fn_801F0E34(self, 0x40067, 0);
            *(f32*)(self + 0x298) = lbl_8053D3F4;
            *(s32*)(self + 0x248) = 10;
            *(s32*)(self + 0x230) = 8;
        }
        break;
    case 0xc:
        *(f32*)(self + 0x2b4) = lbl_8053D378;
        *(f32*)(self + 0x2b0) = lbl_8053D378;
        *(f32*)(self + 0x2ac) = lbl_8053D378;
        *(f32*)(self + 0x44) = lbl_8053D378;
        *(f32*)(self + 0x40) = lbl_8053D378;
        *(f32*)(self + 0x3c) = lbl_8053D378;
        *(f32*)(self + 0x29c) = lbl_8053D378;
        *(s32*)(self + 0x238) = 0;
        *(s32*)(self + 0x23c) = 30;
        *(u32*)(self + 0xb0) = 0x4000000;
        *(s32*)(self + 0x108) = 10000;
        *(s32*)(self + 0x230) = 0xd;
    case 0xd: {
        f32 dx;
        f32 dy;
        *(s32*)(self + 0xd8) = 0;
        *(s32*)(self + 0xdc) = 0;
        fn_801F71A4((f32*)(self + 0xc), *(f32*)(self + 0x2b8), lbl_8053D3F4, lbl_8053D3B0);
        fn_801F71A4((f32*)(self + 0x10), *(f32*)(self + 0x2bc), lbl_8053D3F4, lbl_8053D3B0);
        dx = *(f32*)(self + 0xc) - *(f32*)(self + 0x2b8);
        dy = *(f32*)(self + 0x10) - *(f32*)(self + 0x2bc);
        if (*(s32*)(self + 0x23c) == 0 && fn_80154378(dx * dx + dy * dy) < lbl_8053D3D8) {
            if (*(u32*)(self + 0x90) == 2) {
                if (*(s32*)(self + 0x274) != 0x14) {
                    fn_801F0E34(self, 0x4001a, 0);
                    *(s32*)(self + 0x274) = 0x14;
                }
            } else {
                if (*(s32*)(self + 0x274) != 0x18) {
                    fn_801F0E34(self, 0x4001a, 0);
                    *(s32*)(self + 0x274) = 0x18;
                }
            }
            *(f32*)(self + 0x29c) += lbl_8053D3F4;
            if (fn_802DEB58() == 1) {
                if (*(f32*)(self + 0x29c) > lbl_8053D37C) {
                    fn_8013CC50(*(s32*)(self + 0x4), self + 0xc, 0x2a9, -1, 1, 0, 0, 1, lbl_8053D37C);
                    fn_8013CC50(*(s32*)(self + 0x4), self + 0xc, 0x2aa, -1, 0, 0, 0, 1, lbl_8053D37C);
                    fn_801F0E34(self, 0x30047, 0);
                    ((Actor*)self)->detach();
                }
                return;
            } else {
                *(f32*)(self + 0x2a0) -= lbl_8053D3F8;
                if (*(f32*)(self + 0x2a0) < lbl_8053D3F4) {
                    if (*(u8*)(self + 0x2a8) == 1) {
                        fn_8013CC50(*(s32*)(self + 0x4), self + 0xc, 0x2a9, -1, 1, 0, 0, 1, lbl_8053D37C);
                        fn_8013CC50(*(s32*)(self + 0x4), self + 0xc, 0x2aa, -1, 0, 0, 0, 1, lbl_8053D37C);
                        fn_801F0E34(self, 0x5005f, 0);
                    }
                    ((Actor*)self)->detach();
                }
            }
        } else if (*(s32*)(self + 0x238) == 0 && *(u32*)(self + 0x90) != 2) {
            *(s32*)(self + 0x25c) += 1;
            *(s32*)(self + 0x25c) &= 3;
            *(s32*)(self + 0x238) = (s32)(lbl_8053D3B0 * (f32)((s32*)(tbl + 0x150))[*(s32*)(self + 0x25c)]);
            *(s32*)(self + 0x274) = ((s32*)(tbl + 0x110))[*(s32*)(self + 0x98) * 4 + *(s32*)(self + 0x25c)];
        }
        break;
    }
    case 0xe:
        *(s32*)(self + 0x230) = 0;
        n = fn_801F7818(fn_801F856C(), 'SLR4', *(s32*)(self + 0x4), list, -1);
        for (i = 0; i < n; i++) {
            o = list[i];
            if (o != 0 && *(s32*)(self + 0x280) == *(s32*)(o + 0x28c)) {
                *(s32*)(self + 0x280) = *(s32*)(o + 0x198);
                *(s32*)(o + 0x290) += 1;
                if (*(u32*)(o + 0x90) == 1) {
                    *(s32*)(self + 0x28c) = 1;
                }
                if (*(u32*)(self + 0x90) == 2) {
                    *(s32*)(self + 0x230) = 0xf;
                } else if (*(u32*)(self + 0x90) == 3) {
                    *(s32*)(self + 0x230) = 8;
                }
                return;
            }
        }
        *(s32*)(self + 0x280) = -1;
        if (*(u32*)(self + 0x90) == 2) {
            *(s32*)(self + 0x230) = 0xf;
        } else if (*(u32*)(self + 0x90) == 3) {
            *(s32*)(self + 0x230) = 8;
        }
        break;
    case 0xf:
        if (*(s32*)(self + 0x260) == 0) {
            if (*(s32*)(self + 0x23c) == 0 && dir == ((s32*)(tbl + 0xd0))[*(s32*)(self + 0x98) * 4 + *(s32*)(self + 0x25c)] &&
                dist <= lbl_8053D3AC) {
                *(s32*)(self + 0x98) = dir;
                *(s32*)(self + 0x238) = 0xf;
                *(s32*)(self + 0x23c) = 0;
                *(s32*)(self + 0x25c) = 0;
                *(s32*)(self + 0x260) = 1;
            } else if (*(s32*)(self + 0x238) == 0) {
                *(s32*)(self + 0x238) = 0xf;
                *(s32*)(self + 0x274) = ((s32*)(tbl + 0x90))[*(s32*)(self + 0x98) * 4 + *(s32*)(self + 0x25c)];
                *(s32*)(self + 0x25c) += 1;
                *(s32*)(self + 0x25c) &= 3;
                if (*(s32*)(self + 0x25c) == 0) {
                    *(s32*)(self + 0x98) ^= 2;
                    if (fn_80154744() < lbl_8053D3B0) {
                        *(s32*)(self + 0x98) ^= 1;
                    }
                }
            }
        } else if (*(s32*)(self + 0x238) == 0) {
            *(s32*)(self + 0x238) = ((s32*)(tbl + 0x80))[*(s32*)(self + 0x25c)];
            *(s32*)(self + 0x274) = ((s32*)(tbl + 0x40))[*(s32*)(self + 0x98) * 4 + *(s32*)(self + 0x25c)];
            if (*(s32*)(self + 0x25c) == 1) {
                f32* off;
                fn_801583E4(&pos.x, (f32*)(self + 0xc));
                off = (f32*)(tbl + *(s32*)(self + 0x98) * 8);
                pos.x += off[0];
                pos.z += off[1];
                if (*(s32*)(self + 0x284) < 0) {
                    *(s32*)(self + 0x284) = Actor_CreateByID(fn_801F856C(), 'HBMB', *(s32*)(self + 0x4), &pos, 6, -1, -1);
                    idx = *(s32*)(self + 0x284);
                    if (idx >= 0) {
                        o = (char*)fn_801F666C(fn_801F856C(), idx);
                        if (o != 0) {
                            *(s32*)(o + 0x98) = *(s32*)(self + 0x98);
                        }
                    }
                }
                *(s32*)(self + 0x238) += 10;
            }
            if (*(s32*)(self + 0x25c) == 2) {
                idx = *(s32*)(self + 0x284);
                if (idx >= 0) {
                    f32 spd;
                    o = (char*)fn_801F666C(fn_801F856C(), idx);
                    spd = lbl_8053D3FC + fn_80154744();
                    if (o != 0) {
                        if (*(s32*)(lbl_80529DEC + 0x118) == 0 && *(s32*)(lbl_80529DEC + 0x11c) == 3) {
                            JGeometry::TVec3<f32> v;
                            s32 row = *(s32*)(self + 0x290) * 4;
                            v.x = ((f32*)(tbl + 0x260))[(row + *(s32*)(self + 0x98)) * 2];
                            if (lbl_8053D400 == v.x) {
                                v.x = spd;
                                if (*(s32*)(self + 0x98) == 1) {
                                    v.x = spd * lbl_8053D404;
                                }
                            }
                            v.y = ((f32*)(tbl + 0x260))[(row + *(s32*)(self + 0x98)) * 2 + 1];
                            v.z = lbl_8053D3E0;
                            *(JGeometry::TVec3<f32>*)(o + 0x3c) = v;
                        } else {
                            switch (*(s32*)(self + 0x98)) {
                            case 0: {
                                JGeometry::TVec3<f32> v;
                                fn_801583D4(&v, spd, lbl_8053D378, lbl_8053D3E0);
                                *(JGeometry::TVec3<f32>*)(o + 0x3c) = v;
                                break;
                            }
                            case 1: {
                                JGeometry::TVec3<f32> v;
                                fn_801583D4(&v, -spd, lbl_8053D378, lbl_8053D3E0);
                                *(JGeometry::TVec3<f32>*)(o + 0x3c) = v;
                                break;
                            }
                            case 2: {
                                JGeometry::TVec3<f32> v;
                                fn_801583D4(&v, lbl_8053D378, spd, lbl_8053D3E0);
                                *(JGeometry::TVec3<f32>*)(o + 0x3c) = v;
                                break;
                            }
                            case 3: {
                                JGeometry::TVec3<f32> v;
                                fn_801583D4(&v, lbl_8053D378, -spd, lbl_8053D3E0);
                                *(JGeometry::TVec3<f32>*)(o + 0x3c) = v;
                                break;
                            }
                            }
                        }
                        fn_801F0E34(self, 0x40086, 0);
                        fn_801F0E34(self, 0x40008, 0);
                    }
                    *(s32*)(self + 0x258) = 20;
                    *(s32*)(self + 0x284) = -1;
                }
            }
            *(s32*)(self + 0x25c) += 1;
            if (*(s32*)(self + 0x25c) > 2) {
                *(s32*)(self + 0x25c) = 0;
                *(s32*)(self + 0x260) = 0;
                *(s32*)(self + 0x23c) = 0x5a;
            }
        }
        break;
    }
    if (*(s32*)(self + 0x238) > 0) {
        *(s32*)(self + 0x238) -= 1;
    }
    if (*(s32*)(self + 0x23c) > 0) {
        *(s32*)(self + 0x23c) -= 1;
    }
    if (*(s32*)(self + 0x240) > 0) {
        *(s32*)(self + 0x240) -= 1;
    }
    if (*(s32*)(self + 0x244) > 0) {
        *(s32*)(self + 0x244) -= 1;
    }
    if (*(s32*)(self + 0x248) > 0) {
        *(s32*)(self + 0x248) -= 1;
    }
    if (*(s32*)(self + 0x24c) > 0) {
        *(s32*)(self + 0x24c) -= 1;
    }
    if (*(s32*)(self + 0x250) > 0) {
        *(s32*)(self + 0x250) -= 1;
    }
    if (*(s32*)(self + 0x254) > 0) {
        *(s32*)(self + 0x254) -= 1;
    }
    if (*(s32*)(self + 0x258) > 0) {
        *(s32*)(self + 0x258) -= 1;
    }
    if (*(s32*)(self + 0x230) == 0xd) {
        return;
    }
    if (*(s32*)(self + 0x230) == 3 || *(s32*)(self + 0x230) == 4 || *(s32*)(self + 0x230) == 5) {
        if (!hit || *(s32*)(self + 0x230) != 5) {
            if (*(s32*)(self + 0x238) == 0) {
                *(s32*)(self + 0x25c) += 1;
                *(s32*)(self + 0x25c) &= 3;
                *(s32*)(self + 0x238) = (s32)(lbl_8053D3B0 * (f32)((s32*)(tbl + 0x150))[*(s32*)(self + 0x25c)]);
            }
            *(s32*)(self + 0x274) = ((s32*)(tbl + 0x110))[*(s32*)(self + 0x98) * 4 + *(s32*)(self + 0x25c)];
        }
    }
    idx = *(s32*)(self + 0x280);
    if (idx >= 0) {
        o = (char*)fn_801F666C(fn_801F856C(), idx);
        if (o != 0) {
            if (*(s32*)(o + 0x288) == 0) {
                *(s32*)(self + 0x288) = 0;
            }
            if (*(s32*)(o + 0x288) == 1) {
                *(s32*)(self + 0x288) = 1;
                if (*(u32*)(self + 0x90) == 3 && *(s32*)(self + 0x230) == 9) {
                    *(s32*)(self + 0x230) = 0xb;
                }
            }
        } else {
            *(s32*)(self + 0x280) = -2;
            if (*(s32*)(self + 0x28c) == 1) {
                ((Actor*)self)->v07();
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

