// Functions imported from EverydaySimpleDev/FSA-Decomp (CC0).
// TU 801A0710-801A35AC (TENN). Remaining functions are not yet decompiled.
#include "types.h"
#include "std/math.h"
#include "Game/ItemBase.h"
#include "JSystem/JMath/JMath.h"
#include "JSystem/JGeometry/Vec.h"
#define GAME_ACTOR_USE_SDK_VEC
#include "Game/Actor.h"
extern "C" void fn_8030C210(void*, void*);
extern "C" Vec* fn_8023E724(s32);
extern "C" void* fn_801F856C(void);
extern "C" void* fn_801F666C(void*, s32);
extern "C" void fn_801F0E34(void*, s32, s32);
extern "C" void fn_801F71A4(f32*, f32, f32, f32);

extern "C" void fn_801F06F0(void* this_, const char* name, s32 id, DrawRec* rec, s32 p5, f32 a, f32 b);
extern const char lbl_804684E8[];
extern const f32 lbl_8053E4F0;
extern const f32 lbl_8053E4F4;
extern const f32 lbl_8053E4F8;
extern const f32 lbl_8053E4FC;
extern const f32 lbl_8053E504;
extern const f32 lbl_8053E53C;
extern const f32 lbl_8053E554;
extern const f32 lbl_8053E594;
extern const f32 lbl_8053E598;
extern const f32 lbl_8053E59C;
extern const f32 lbl_8053E5A0;
extern const f32 lbl_8053E5A4;
extern const f32 lbl_8053E5A8;
extern const f32 lbl_8053E5AC;
extern s32 lbl_804A2B90[];
extern s32 lbl_8053ABC0;
extern u8 lbl_8053ABC4;
extern u8 lbl_8053ABC5;
extern f32 lbl_8053A0F8;
extern const f32 lbl_8053E500;
extern const f32 lbl_8053E538;
extern const f32 lbl_8053E540;
extern const f32 lbl_8053E55C;
extern const f32 lbl_8053E518;
extern const f32 lbl_8053E51C;
extern const f32 lbl_8053E544;
extern const f32 lbl_8053E548;
extern const f32 lbl_8053E54C;
extern const f32 lbl_8053E550;
extern const f32 lbl_8053E558;
extern char* lbl_8053AAF8;
extern void* lbl_8053AB10;

// from src/Game/fn_801A0710.cpp
extern "C" void fn_801A0910(void* this_);
extern "C" void fn_801A0754(void* this_);

// TENN (vtable lbl_804A2BF4, ctor fn_80201294) cluster, part 1/9.
// draw() dispatcher - calls 2 sub-pieces (fn_801A0754/fn_801A0910).
extern "C" void fn_801A0710(void* this_) {
    s32 state = *(s32*)((char*)this_ + 0x274);
    if (state == 0) {
        goto call0910;
    }
    if (state < 0) {
        goto skip;
    }
    if (state >= 3) {
        goto skip;
    }
    goto call0754;
call0910:
    fn_801A0910(this_);
    goto skip;
call0754:
    fn_801A0754(this_);
skip:
    return;
}

extern "C" void fn_801A0754(void* this_) {
    DrawRec rec;
    f32 m[3][4];

    m[0][3] = 0.0f;
    m[1][3] = 0.0f;
    m[2][3] = 0.0f;
    m[0][0] = 1.0f;
    m[0][1] = 0.0f;
    m[0][2] = 0.0f;
    m[1][0] = 0.0f;
    m[1][1] = 1.0f;
    m[1][2] = 0.0f;
    m[2][0] = 0.0f;
    m[2][1] = 0.0f;
    m[2][2] = 1.0f;

    if (*(s32*)((char*)this_ + 0x274) == 2) {
        m[0][0] = 2.0f;
        m[0][1] = 0.0f;
        m[0][2] = 0.0f;
        m[1][0] = 0.0f;
        m[1][1] = 2.0f;
        m[1][2] = 0.0f;
        m[2][0] = 0.0f;
        m[2][1] = 0.0f;
        m[2][2] = 2.0f;
        rec.w18 = m;
        rec.w30 = 0x11;
        ((u8*)&rec)[0x13] = (u8)(s32)*(f32*)((char*)this_ + 0x340);
        fn_801F06F0(this_, lbl_804684E8, *(s32*)((char*)this_ + 0x264) + 0x2ba, &rec, 0, 1.0f, 1.0f);
    }
}

extern const f32 lbl_8053E508;
extern const f32 lbl_8053E50C;
extern const f64 lbl_8053E510;
extern s32 lbl_8053AF28;
extern const char* lbl_804A2BE4[];
extern "C" void* fn_804032E8(u32 type, const char* name);
extern "C" void fn_801EFD34(void* this_, void* res, DrawRec* rec, s32 n, f32 a, f32 b, f32 c);
extern "C" void fn_801A0910(void* this_) {
    DrawRec rec;
    f32 m[3][4];
    f32 saved;
    f32 sx;
    f32 sy;

    saved = *(f32*)((char*)this_ + 0x10);
    m[0][3] = 0.0f;
    m[1][3] = 0.0f;
    m[2][3] = 0.0f;
    sy = *(f32*)((char*)this_ + 0x328);
    sx = *(f32*)((char*)this_ + 0x324);
    m[0][0] = sx;
    m[0][1] = 0.0f;
    m[0][2] = 0.0f;
    m[1][0] = 0.0f;
    m[1][1] = sy;
    m[1][2] = 0.0f;
    m[2][0] = 0.0f;
    m[2][1] = 0.0f;
    m[2][2] = sy;
    rec.w18 = m;

    *(f32*)((char*)this_ + 0x10) = saved + (*(f32*)((char*)this_ + 0x33c) - lbl_8053E500);
    fn_801EFD34(this_, fn_804032E8(0x54494D47, lbl_804A2BE4[*(s32*)((char*)this_ + 0x264)]), &rec, 7, 0.0f, lbl_8053E504, 0.0f);
    *(f32*)((char*)this_ + 0x10) = saved;

    if (*(s32*)((char*)this_ + 0x2c4) >= 0) {
        s32 t;
        s32 q;
        *(s16*)((char*)lbl_8053AF28 + 0x10) = (u8)*(s32*)((char*)this_ + 0x26c);
        *(u8*)((char*)lbl_8053AF28 + 0x14) |= 1;
        t = *(s32*)((char*)this_ + 0x2c4);
        q = t / 60;
        *(u8*)((char*)lbl_8053AF28 + 0x12) = t / 60;
        *(u8*)((char*)lbl_8053AF28 + 0x13) = (s32)(lbl_8053E508 * (f32)(t - q * 60) / lbl_8053E50C);
        *(u8*)((char*)lbl_8053AF28 + 0x14) |= 2;
    }
}

// from src/Game/Tenn_update_801A0B8C.cpp
extern "C" void fn_801A17B8(void* this_);
extern "C" void fn_801A0F90(void* this_);
extern "C" void fn_801A0BE4(void* this_);

// TENN cluster, part 4/9 (88B). update() dispatcher - routes to 3
// private state handlers (fn_801A0BE4/fn_801A0F90/fn_801A17B8, landed
// alongside).
extern "C" void fn_801A0B8C(void* this_) {
    switch (*(s32*)((char*)this_ + 0x274)) {
        case 0: fn_801A17B8(this_); break;
        case 1: fn_801A0F90(this_); break;
        case 2: fn_801A0BE4(this_); break;
    }
}

extern "C" void fn_801A0BE4(void* this_) {
    char* entry;
    char* owner;
    s32 i;
    s32 id;
    char* p = (char*)this_;
    ((JGeometry::TVec3<f32>*)(p+0xc))->add(*(JGeometry::TVec3<f32>*)(p+0x3c));
    fn_8030C210(*(void**)((char*)lbl_8053AB10+0x24), p+0xc);
    switch (*(s32*)(p+0x230)) {
    case 0x12:
        id = *(s32*)(p+0x320);
        if (id < 0) {
            *(s32*)(p+0x23c) = 50;
            *(f32*)(p+0x3c) = lbl_8053E4F0;
            *(f32*)(p+0x40) = lbl_8053E518;
            *(f32*)(p+0x44) = lbl_8053E51C;
            fn_801F0E34(p,0x3004d,0);
            *(s32*)(p+0x230) = 0x13;
            break;
        }
        char* found = (char*)fn_801F666C(fn_801F856C(),id);
        if (!found) {
            *(s32*)(p+0x23c) = 50;
            *(f32*)(p+0x3c) = lbl_8053E4F0;
            *(f32*)(p+0x40) = lbl_8053E518;
            *(f32*)(p+0x44) = lbl_8053E51C;
            fn_801F0E34(p,0x3004d,0);
            *(s32*)(p+0x230) = 0x13;
            break;
        }
        entry = p;
        owner = found;
        for(i=0;i<4;i++,entry+=4,owner+=4) {
            if (*(s32*)(entry+0x27c) >= 0) {
                f32 dx = *(f32*)(p+0xc)-fn_8023E724(i)->x;
                f32 dy = *(f32*)(p+0x10)-fn_8023E724(i)->y;
                f32 dist = std::sqrtf(dx*dx+dy*dy);
                if (dist > lbl_8053E500) {
                    f32 angle = JMath::atanTable_.atan2_(-dx,-dy);
                    angle *= lbl_8053E538;
                    s32 a = (s32)angle;
                    f32* sc = (f32*)((char*)JMath::sincosTable_.mTable + (((u16)a>>2)&0x3ff8));
                    *(f32*)(p+0x3c) = lbl_8053E53C * sc[0];
                    *(f32*)(p+0x40) = lbl_8053E53C * sc[1];
                } else {
                    *(s32*)(owner+0x2ac) = 1;
                    *(s32*)(p+0x23c) = 50;
                    *(f32*)(p+0x3c) *= lbl_8053E540;
                    *(f32*)(p+0x40) *= lbl_8053E540;
                    *(f32*)(p+0x44) = lbl_8053E51C;
                    fn_801F0E34(p,0x3004d,0);
                    *(s32*)(p+0x230) = 0x13;
                }
            }
        }
        break;
    case 0x13:
        fn_801F71A4((f32*)(p+0x340),lbl_8053E4F0,lbl_8053E544,lbl_8053E518);
        if (*(f32*)(p+0x14) <= lbl_8053E4F0) {
            fn_801F0E34(p,0x3004c,0);
            *(f32*)(p+0x14) = lbl_8053E4F0;
            *(f32*)(p+0x44) = lbl_8053E51C;
        } else {
            *(f32*)(p+0x44) -= lbl_8053E544;
        }
        if (*(s32*)(p+0x23c)==0 || *(f32*)(p+0x340) < lbl_8053E4FC) p[0x11c]=0;
        break;
    }
}

extern "C" void fn_801F0E34(void*, s32, s32);
extern "C" void fn_801F71A4(f32*, f32, f32, f32);
extern "C" u8 fn_801F2740(void*, s32);
extern "C" s32 fn_8022F3DC(void);
extern "C" u8 fn_801F2B7C(void*, s32, s32, s32);
extern "C" s32 fn_801F285C(void*, f32*, u32*, u32, s32);
extern "C" u16 fn_8023CBC0(s32);
extern "C" u8 fn_802353AC(s32);
extern "C" s32 fn_80138A30(void*);
extern "C" void fn_8023B6CC(s32);
extern "C" void fn_80230FD0(s32, s32);
extern "C" u8 fn_8023F264(s32);
extern "C" s32 fn_8023DE58(s32);
extern "C" u8 fn_80230188(s32);
extern "C" void fn_801EEC98(void*, s32, s16*, s32, s32, s32, s32, s32);
extern "C" void* fn_801F856C(void);
extern "C" void* fn_801F666C(void*, s32);
extern "C" Vec* fn_8023E724(s32);
extern "C" s32 fn_801F2718(void*, u32);
extern "C" void fn_8030C210(void*, void*);
extern "C" u8 fn_801F6758(void*, f32, s32);
#pragma opt_propagation off
extern "C" void fn_801A0F90(void* this_) {
    s32 flag = 0;
    char* p = (char*)this_;
    u16 ang;
    s32 cnt;
    s32 idx;
    s32 r29;
    char* o;
    f32 scale;

    ((JGeometry::TVec3<f32>*)(p + 0xc))->add(*(JGeometry::TVec3<f32>*)(p + 0x3c));
    fn_8030C210(*(void**)((char*)lbl_8053AB10 + 0x24), p + 0xc);

    {
        s32 st = *(s32*)(p + 0x230);
        if (st == 0x10) goto L_E38;
        if (st >= 0x10) goto L_8F8;
        if (st == 0xe) goto L_904;
        if (st >= 0xe) goto L_90C;
        goto L_F58;
    }
L_8F8:
    if (*(s32*)(p + 0x230) >= 0x12) goto L_F58;
    goto L_ED4;
L_904:
    *(s32*)(p + 0x230) = 0xf;
L_90C:
    if (*(f32*)(p + 0x3c) != lbl_8053E4F0) goto L_974;
    if (*(f32*)(p + 0x40) != lbl_8053E4F0) goto L_974;
    if (*(f32*)(p + 0x14) <= lbl_8053E4F0) {
        fn_801F0E34(this_, 0x3004c, 0);
        *(f32*)(p + 0x14) = 0.0f;
        *(f32*)(p + 0x44) = lbl_8053E518;
    } else {
        *(f32*)(p + 0x44) = *(f32*)(p + 0x44) - lbl_8053E544;
    }
    goto L_F58;
L_974:
    if (*(f32*)(p + 0x14) <= 0.0f) {
        fn_801F0E34(this_, 0x3004c, 0);
        *(f32*)(p + 0x14) = 0.0f;
        *(f32*)(p + 0x44) = lbl_8053E51C;
    } else {
        *(f32*)(p + 0x44) = *(f32*)(p + 0x44) - lbl_8053E548;
    }
    fn_801F71A4((f32*)(p + 0x14), lbl_8053E500, lbl_8053E548, lbl_8053E4F8);
    if (*(s32*)(p + 0x23c) != 0) goto L_F58;
    *(f32*)(p + 0x60) = lbl_8053E54C;
    *(f32*)(p + 0x64) = lbl_8053E54C;
    *(f32*)(p + 0x68) = lbl_8053E550;
    *(f32*)(p + 0x6c) = lbl_8053E550;
    {
        u8 r = fn_801F2740(this_, -1);
        s32 v;
        if ((r & 0xff) == 0) goto L_A8C;
        idx = 0;
        for (v = r; v > 0; v >>= 1) {
            idx++;
        }
        idx -= 1;
        if (idx < 0) idx = 0;
        if (*(s32*)(p + 0x264) != idx) {
            idx = fn_8022F3DC();
            if (*(s32*)(p + 0x264) != idx) goto L_A8C;
        }
        if (fn_801F2B7C(this_, 0, -1, 1) & 0xff) {
            fn_801F0E34(this_, 0x3004d, 0);
            flag = 1;
            lbl_8053ABC5 = 1;
            goto L_F58;
        }
    }
L_A8C:
    *(f32*)(p + 0x60) = lbl_8053E554;
    *(f32*)(p + 0x64) = lbl_8053E554;
    *(f32*)(p + 0x68) = lbl_8053E53C;
    *(f32*)(p + 0x6c) = lbl_8053E53C;
    *(s32*)(p + 0x278) = fn_801F285C(this_, 0, 0, 1, -1);
    if (*(s32*)(p + 0x278) < 0) goto L_F58;
    if (*(s32*)(p + 0x264) != *(s32*)(p + 0x278)) {
        s32 t = fn_8022F3DC();
        if (*(s32*)(p + 0x264) != t) goto L_F58;
    }
    {
        s32 r0;
        if (*(s32*)(p + 0x278) < 0) {
            r0 = -1;
        } else {
            u16 c = fn_8023CBC0(*(s32*)(p + 0x278));
            if (c >= 0x43 && c < 0x6f) {
                r0 = 1;
            } else {
                r0 = 0;
            }
        }
        if (r0 != 0) goto L_F58;
    }
    scale = lbl_8053A0F8;
    if (fn_802353AC(*(s32*)(p + 0x264)) & 0xff) scale = scale * lbl_8053E558;
    *(s32*)(p + 0x264) += 1;
    cnt = fn_80138A30(lbl_8053AAF8);
    if (*(s32*)(p + 0x264) >= cnt) *(s32*)(p + 0x264) = 0;
    *(s32*)(p + 0x248) += 1;
    fn_8023B6CC(*(s32*)(p + 0x278));
    fn_80230FD0(*(s32*)(p + 0x278), 0x2003f);
    cnt = fn_80138A30(lbl_8053AAF8);
    if (*(s32*)(p + 0x248) >= cnt) goto L_D14;
    if ((fn_8023F264(*(s32*)(p + 0x264)) & 0xff) == 0) goto L_E30;
    r29 = *(s32*)(p + 0x4);
    if (r29 != fn_8023DE58(*(s32*)(p + 0x264))) goto L_E30;
    if (fn_80230188(*(s32*)(p + 0x264)) & 0xff) goto L_E30;
    fn_801EEC98(this_, *(s32*)(p + 0x198), (s16*)&ang, 0, 0, 0, *(s32*)(p + 0x264), 2);
    {
        char* game = lbl_8053AAF8;
        u32 bits;
        f32 rf;
        *(u32*)(game + 0xb4) = *(u32*)(game + 0xb4) * 0x19660d + 0x3c6ef35f;
        bits = (*(u32*)(game + 0xb4) >> 9) | 0x3f800000;
        rf = *(f32*)&bits - lbl_8053E4FC;
        if (rf < lbl_8053E544) ang -= 0x600;
        else ang += 0x600;
    }
    *(f32*)(p + 0x3c) = *(f32*)((char*)JMath::sincosTable_.mTable + (((u16)ang >> 2) & 0x3ff8)) * scale;
    *(f32*)(p + 0x40) = *(f32*)((char*)JMath::sincosTable_.mTable + (((u16)ang >> 2) & 0x3ff8) + 4) * scale;
    *(s32*)(p + 0x23c) = 0x1e;
    r29 = *(s32*)(p + 0x320);
    if (r29 < 0) goto L_E30;
    o = (char*)fn_801F666C(fn_801F856C(), r29);
    if (o == 0) goto L_E30;
    *(s32*)(o + 0x254) += 1;
    if (*(s32*)(o + 0x254) > 0x3e7) *(s32*)(o + 0x254) = 0x3e7;
    *(s32*)(o + 0x26c) += 1;
    if (*(s32*)(o + 0x26c) > 0x3e7) *(s32*)(o + 0x26c) = 0x3e7;
    if (*(s32*)(o + 0x254) > 0x3e7) *(s32*)(o + 0x254) = 0x3e7;
    goto L_F58;
L_D14:
    r29 = *(s32*)(p + 0x320);
    if (r29 < 0) goto L_E30;
    o = (char*)fn_801F666C(fn_801F856C(), r29);
    if (o == 0) goto L_E30;
    *(s32*)(p + 0x248) = 0;
    *(s32*)(p + 0x264) = 4;
    if (fn_80138A30(lbl_8053AAF8) > 1) {
        *(s32*)(o + 0x254) += 1;
        if (*(s32*)(o + 0x254) > 0x3e7) *(s32*)(o + 0x254) = 0x3e7;
        *(s32*)(o + 0x26c) += 1;
        if (*(s32*)(o + 0x26c) > 0x3e7) *(s32*)(o + 0x26c) = 0x3e7;
    }
    fn_8023E724(0);
    fn_8023E724(0);
    if (*(s32*)(p + 0x278) < 0) goto L_E30;
    {
        f32 dx = *(f32*)(o + 0xc) - *(f32*)(p + 0xc);
        f32 dy = *(f32*)(o + 0x10) - *(f32*)(p + 0x10);
        f32 a = JMath::atanTable_.atan2_(dx, dy);
        a *= lbl_8053E538;
        s32 ai = (s32)a;
        ang = (u16)ai;
        *(f32*)(p + 0x3c) = lbl_8053A0F8 * *(f32*)((char*)JMath::sincosTable_.mTable + (((u16)ai >> 2) & 0x3ff8));
        *(f32*)(p + 0x40) = lbl_8053A0F8 * *(f32*)((char*)JMath::sincosTable_.mTable + (((u16)ang >> 2) & 0x3ff8) + 4);
    }
    *(s32*)(p + 0x230) = 0x10;
    goto L_F58;
L_E30:
    flag = 1;
    goto L_F58;
L_E38:
    r29 = fn_801F2718(this_, 0x54454e4e);
    if (*(f32*)(p + 0x14) <= 0.0f) {
        fn_801F0E34(this_, 0x3004c, 0);
        *(f32*)(p + 0x14) = 0.0f;
        *(f32*)(p + 0x44) = lbl_8053E51C;
    } else {
        *(f32*)(p + 0x44) = *(f32*)(p + 0x44) - lbl_8053E548;
    }
    if (lbl_8053ABC4 != 1) goto L_F58;
    if (r29 < 0) goto L_F58;
    o = (char*)fn_801F666C(fn_801F856C(), r29);
    if (o == 0) goto L_F58;
    *(s32*)(o + 0x258) = 1;
    *(s32*)(p + 0x230) = 0xe;
    goto L_F58;
L_ED4:
    fn_801F71A4((f32*)(p + 0x340), 0.0f, lbl_8053E544, lbl_8053E518);
    if (*(f32*)(p + 0x14) <= 0.0f) {
        fn_801F0E34(this_, 0x3004c, 0);
        *(f32*)(p + 0x14) = 0.0f;
        *(f32*)(p + 0x44) = lbl_8053E51C;
    } else {
        *(f32*)(p + 0x44) = *(f32*)(p + 0x44) - lbl_8053E544;
    }
    if (*(s32*)(p + 0x23c) == 0) goto L_F50;
    if (!(*(f32*)(p + 0x340) < lbl_8053E4FC)) goto L_F58;
L_F50:
    *(u8*)(p + 0x11c) = 0;
L_F58:
    if (*(s32*)(p + 0x230) == 0x11) goto L_1030;
    if (*(s32*)(p + 0x108) == 0) goto L_F94;
    if ((u8)flag == 1) goto L_F94;
    if ((fn_801F6758(p + 0xc, lbl_8053E55C, *(s32*)(p + 0x4)) & 0xff) == 0) goto L_1030;
L_F94:
    *(s32*)(p + 0x23c) = 0x32;
    if (*(s32*)(p + 0x108) == 0) goto L_FE8;
    r29 = *(s32*)(p + 0x320);
    if (r29 < 0) goto L_FE8;
    o = (char*)fn_801F666C(fn_801F856C(), r29);
    if (o == 0) goto L_FE8;
    *(s32*)(o + 0x268) = *(s32*)(p + 0x264);
    char* score = o + *(s32*)(p + 0x264) * 4;
    ++*(s32*)(score + 0x28c);
L_FE8:
    *(f32*)(p + 0x3c) = *(f32*)(p + 0x3c) * lbl_8053E540;
    *(f32*)(p + 0x40) = *(f32*)(p + 0x40) * lbl_8053E540;
    *(f32*)(p + 0x44) = lbl_8053E51C;
    fn_801F0E34(this_, 0x3004d, 0);
    lbl_8053ABC0 = 1;
    *(s32*)(p + 0x230) = 0x11;
L_1030:
    if (*(s32*)(p + 0x238) > 0) *(s32*)(p + 0x238) -= 1;
    if (*(s32*)(p + 0x23c) > 0) *(s32*)(p + 0x23c) -= 1;
    char* tail = p + 8;
    if (*(s32*)(tail + 0x238) > 0) *(s32*)(tail + 0x238) -= 1;
    if (*(s32*)(tail + 0x23c) > 0) *(s32*)(tail + 0x23c) -= 1;
}
#pragma opt_propagation reset

extern "C" {
u8 fn_802308E0(s32);
void* fn_8013CC50(s32 room, void* pos, s32 kind, s32 a, s32 b, s32 c, s32 d, s32 e, f32 scale);
void fn_80230498(s32, void*, s32, s32, s32, s32, s32);
u32 fn_8022C5EC(s32, s32);
s32 fn_8030AAF4(s32);
u32 fn_80309D6C(void*, s32, s32);
char* fn_8013C824(void);
void forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(void*, void*);
void fn_8023061C(s32, s32);
void fn_80239914(void* box, s32 room, s32 handle);
void fn_8022FEB8(void* box, s32 room, s32 handle, s32, s32);
s32 fn_8022FD8C(s32);
u8 fn_802300EC(s32);
u8 fn_8038AD24(s32, s32, s32, s32, const JGeometry::TVec3<f32>&, s32);
void fn_8022FE80(s32, s32, s32, s32, s32);
u8 fn_803865B8(s32);
s32 fn_8037EFB4(s32);
void fn_8038470C(s32, s32);
u8 fn_80388CAC(s32, s32);
void fn_80230534(s32);
void fn_801F0D20(void*, s32);
void fn_80458FF0(void*, s32, s32, s32);
void fn_8022AF44(void);
void fn_8022AF2C(void);
void fn_80458508(void* snd, s32 a);
void fn_80138B7C(void* game);
s32 Actor_CreateByID(void* mgr, u32 kind, s32 room, void* pos, u32 param, s32 a, s32 b);
s32 fn_801F68E0(void*);
void fn_80230C6C(s32);
void fn_8038938C(s32, s32);
u8 fn_80384C58(s32, s32);
void fn_801F6884(void*);
s32 fn_801F8544(void* mgr, u32 kind, s32 room, void* pos, s32 n);
}
extern void* lbl_8053AD30;
extern void* lbl_8053AF80;
extern u8 lbl_8050EC80[];
extern s32 lbl_804A2BD0[];
extern const f32 lbl_8053E560;
extern const f32 lbl_8053E564;
extern const f32 lbl_8053E568;
extern const f32 lbl_8053E56C;
extern const f32 lbl_8053E570;
extern const f32 lbl_8053E574;
extern const f32 lbl_8053E578;
extern const f32 lbl_8053E57C;
extern const f32 lbl_8053E580;
extern const f32 lbl_8053E584;
extern const f32 lbl_8053E588;
extern const f32 lbl_8053E58C;
extern const f32 lbl_8053E590;

struct TennBox {
    f32 x0;
    f32 y0;
    f32 x1;
    f32 y1;
};

#define TENN_AT(o) ((char*)p + (o))
#define TENN_S32(o) (*(s32*)TENN_AT(o))
#define TENN_F32(o) (*(f32*)TENN_AT(o))
struct TennWork {
    u8 pad0[0x238];
    s32 timers[4];     // 0x238
    u8 pad248[0x34];
    s32 ids[4];        // 0x27c
    s32 wins[4];       // 0x28c
    s32 flags[4];      // 0x29c
    s32 counts[4];     // 0x2ac
    u8 steps[4];       // 0x2bc
    s32 unk2C0;
    s32 unk2C4;
    s32 scores[20];    // 0x2c8
    u8 pad318[0x2c];
    void* emitters[4]; // 0x344
};

#define TENN_IDS (((TennWork*)p)->ids)
#define TENN_WINS (((TennWork*)p)->wins)
#define TENN_FLAGS (((TennWork*)p)->flags)
#define TENN_COUNTS (((TennWork*)p)->counts)
#define TENN_SCORES (((TennWork*)p)->scores)
#define TENN_EMITTERS (((TennWork*)p)->emitters)

struct Tenn {
    void* vtable;
    s32 field_0x4;
    u8 pad8[4];
    f32 field_0xc;
    f32 field_0x10;
    f32 field_0x14;
    u8 pad18[0x48];
    f32 field_0x60;
    f32 field_0x64;
    f32 field_0x68;
    f32 field_0x6c;
    f32 field_0x70;
    u8 pad74[0x24];
    s32 field_0x98;
    u8 pad9C[0xfc];
    s32 field_0x198;
    u8 pad19C[0x94];
    s32 field_0x230;
    s32 field_0x234;
    s32 field_0x238;
    s32 field_0x23c;
    s32 field_0x240;
    s32 field_0x244;
    s32 field_0x248;
    s32 field_0x24c;
    s32 field_0x250;
    s32 field_0x254;
    s32 field_0x258;
    s32 field_0x25c;
    s32 field_0x260;
    s32 field_0x264;
    s32 field_0x268;
    s32 field_0x26c;
    u8 field_0x270;
    s32 field_0x274;
    s32 field_0x278;
    s32 ids[4];        // 0x27c
    s32 wins[4];       // 0x28c
    s32 flags[4];      // 0x29c
    s32 counts[4];     // 0x2ac
    u8 steps[4];       // 0x2bc
    s32 field_0x2c0;
    s32 field_0x2c4;
    s32 scores[20];    // 0x2c8
    s32 field_0x318;
    s32 field_0x31c;
    s32 field_0x320;
    f32 field_0x324;
    f32 field_0x328;
    f32 field_0x32c;
    f32 field_0x330;
    f32 field_0x334;
    f32 field_0x338;
    f32 field_0x33c;
    f32 field_0x340;
    void* emitters[4]; // 0x344
};

struct TennBoxWords {
    u32 w[4];
};

#define TENN(o) (p->field_##o)

static inline void tennBounce(Tenn* p) {
    TENN(0x24c) = 1;
    TENN(0x248) = 0;
    TENN(0x238) = 0;
    TENN(0x33c) = lbl_8053E578;
    TENN(0x324) = lbl_8053E57C;
    TENN(0x328) = lbl_8053E580;
    TENN(0x32c) = lbl_8053E584;
}

static inline void tennShakePlayer(Tenn* p, s32 player) {
    if (player >= 0) {
        s32 anim = 0x3c;
        u8 step;
        if (p->emitters[player] == 0) {
            s32 room = TENN(0x4);
            p->emitters[player] = fn_8013CC50(room, fn_8023E724(player), 0x565, 0, -1, 0, 0, 1, lbl_8053E544);
            fn_80230FD0(player, 0x2002a);
        }
        p->counts[player]++;
        p->steps[player] = (p->counts[player] / 6) % 4;
        step = p->steps[player];
        if (step == 0) {
            anim = 0x3e;
        } else if (step == 1) {
            anim = 0x3d;
        } else if (step == 2) {
            anim = 0x3f;
        }
        fn_80230498(player, fn_8023E724(player), anim, 0xff, -0x80, -0x80, 1);
    }
}

static inline u8 tennStartMessage(s32 player, s32 msg, s32 handle, s32 room, const JGeometry::TVec3<f32>& pos, s32 flags) {
    JGeometry::TVec3<f32> at = pos;
    return fn_8038AD24(player, msg, handle, room, at, flags);
}

static inline f32 tennRandom(void) {
    char* game = lbl_8053AAF8;
    u32 bits;
    *(u32*)(game + 0xb4) = *(u32*)(game + 0xb4) * 0x19660d + 0x3c6ef35f;
    bits = (*(u32*)(game + 0xb4) >> 9) | 0x3f800000;
    return *(f32*)&bits - lbl_8053E4FC;
}

static inline void tennFocusCamera(const JGeometry::TVec3<f32>& pos) {
    char* cam = *(char**)((char*)lbl_8053AB10 + 0x24);
    if (*(u8*)(cam + 0x7f5) == 0) {
        *(u8*)(cam + 0x7f4) = 1;
        *(s32*)(cam + 0x7f8) = 4;
        *(f32*)(cam + 0x7fc) = pos.x;
        *(f32*)(cam + 0x800) = pos.y;
        *(f32*)(cam + 0x804) = pos.z;
        *(u8*)(cam + 0x7f6) = 0;
    }
}

static inline void tennDeleteEmitter(void* emitter) {
    forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(*(void**)(fn_8013C824() + 0xc), emitter);
}

static inline void tennStartBounce(char* p) {
    TENN_S32(0x24c) = 1;
    TENN_S32(0x248) = 0;
    TENN_S32(0x238) = 0;
    TENN_F32(0x33c) = lbl_8053E578;
    TENN_F32(0x324) = lbl_8053E57C;
    TENN_F32(0x328) = lbl_8053E580;
    TENN_F32(0x32c) = lbl_8053E584;
}
extern "C" void fn_801A17B8(void* this_) {
    Tenn* p = (Tenn*)this_;
    s32 count;
    JGeometry::TVec3<f32> pos = *(JGeometry::TVec3<f32>*)&TENN(0xc);
    Vec pos2;

    pos2.x = TENN(0xc);
    pos2.y = TENN(0x10);
    pos2.z = TENN(0x14);
    fn_801F71A4(&TENN(0x33c), lbl_8053E4F0, lbl_8053E548, lbl_8053E4FC);
    fn_801F71A4(&TENN(0x324), TENN(0x330), lbl_8053E560, lbl_8053E564);
    fn_801F71A4(&TENN(0x328), TENN(0x334), lbl_8053E560, lbl_8053E564);

    if (TENN(0x230) == 0xb || TENN(0x230) == 0xc) {
        for (s32 i = 0; i < 4; i++) {
            if (p->ids[i] >= 0 && p->counts[i] != 0) {
                if (p->flags[i] == 0) {
                    if (fn_802308E0(p->ids[i]) != 1) continue;
                    p->flags[i] = 1;
                    for (s32 j = 0; j < 4; j++) {
                        if (i == ((s32 (*)(s32))fn_8022F3DC)(j)) {
                            p->ids[j] = j;
                            p->counts[j] = 1;
                            p->flags[j] = 1;
                        }
                    }
                }
                {
                    s32 player = p->ids[i];
                    if (player >= 0) {
                        s32 anim = 0x3c;
                        u8 step;
                        if (p->emitters[player] == 0) {
                            s32 room = TENN(0x4);
                            p->emitters[player] = fn_8013CC50(room, fn_8023E724(player), 0x565, 0, -1, 0, 0, 1, lbl_8053E544);
                            fn_80230FD0(player, 0x2002a);
                        }
                        p->counts[player]++;
                        p->steps[player] = (p->counts[player] / 6) % 4;
                        step = p->steps[player];
                        if (step == 0) {
                            anim = 0x3e;
                        } else if (step == 1) {
                            anim = 0x3d;
                        } else if (step == 2) {
                            anim = 0x3f;
                        }
                        fn_80230498(player, fn_8023E724(player), anim, 0xff, -0x80, -0x80, 1);
                    }
                }
                if (fn_8022C5EC(p->ids[i], 0xf) != 0) {
                    p->counts[i] += 5;
                }
                if (fn_80309D6C(lbl_8053AD30, fn_8030AAF4(p->ids[i]), 0x300) != 0) {
                    p->counts[i] += 5;
                }
                if (p->counts[i] >= 0x168) {
                    for (s32 j = 0; j < 4; j++) {
                        if (i == ((s32 (*)(s32))fn_8022F3DC)(j)) {
                            if (p->emitters[j] != 0) {
                                void* manager = *(void**)(fn_8013C824() + 0xc);
                                forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(manager, p->emitters[j]);
                                p->emitters[j] = 0;
                            }
                            p->ids[j] = -1;
                        }
                    }
                    if (p->emitters[i] != 0) {
                        void* manager = *(void**)(fn_8013C824() + 0xc);
                        forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(manager, p->emitters[i]);
                        p->emitters[i] = 0;
                    }
                    fn_8023061C(p->ids[i], 0);
                    p->ids[i] = -1;
                }
            }
        }
    }

    JGeometry::TVec3<f32> pos3 = *(JGeometry::TVec3<f32>*)&TENN(0xc);
    pos.y -= lbl_8053E568;
    TennBox box;
    box.x0 = TENN(0x60);
    box.y0 = TENN(0x64);
    box.x1 = TENN(0x68);
    box.y1 = TENN(0x6c);
    box.x0 += TENN(0xc);
    box.x1 += TENN(0xc);
    box.y0 += TENN(0x10);
    box.y1 += TENN(0x10);
    fn_80239914(&box, TENN(0x4), TENN(0x198));
    *(TennBoxWords*)&box = *(TennBoxWords*)&TENN(0x70);
    f32* at = &TENN(0xc);
    box.x0 += TENN(0xc);
    box.x1 += TENN(0xc);
    box.y0 += TENN(0x10);
    box.y1 += TENN(0x10);

    switch (TENN(0x230)) {
    case 0:
        if (TENN(0x244) != 0) break;
        TENN(0x2c0) = fn_80138A30(lbl_8053AAF8);
        TENN(0x230) = 1;
    case 1: {
        f32 dist;
        s32 found;
        s32 msg;
        fn_801EEC98(p, TENN(0x198), 0, (s32)&found, (s32)&dist, 0, 0, 0);
        if (found < 0) break;
        if (dist > lbl_8053E568) break;
        fn_8022FEB8(&box, TENN(0x4), TENN(0x198), 1, 0);
        TENN(0x278) = fn_8022FD8C(TENN(0x198));
        if (TENN(0x278) < 0) break;
        if (!fn_802300EC(TENN(0x278))) break;
        msg = 0x352;
        if (TENN(0x270) == 1) msg = 0x371;
        if (fn_8038AD24(TENN(0x278), msg, TENN(0x198), TENN(0x4), JGeometry::TVec3<f32>(pos), 0x100)) {
            TENN(0x230) = 2;
        }
        break;
    }
    case 2:
        tennFocusCamera(pos3);
        fn_8022FE80(TENN(0x278), TENN(0x4), TENN(0x198), 0, 0);
        if (fn_803865B8(TENN(0x278))) {
            switch (fn_8037EFB4(TENN(0x278))) {
            case 0:
                fn_8038470C(TENN(0x278), 0x354);
                TENN(0x230) = 3;
                break;
            case 1:
                fn_8038470C(TENN(0x278), 0x353);
                TENN(0x230) = 0xd;
                break;
            }
        }
        break;
    case 3:
        tennFocusCamera(pos3);
        fn_8022FE80(TENN(0x278), TENN(0x4), TENN(0x198), 0, 0);
        if (fn_80388CAC(TENN(0x278), TENN(0x198))) {
            fn_80230534(0);
            TENN(0x2c4) = 0xe10;
            fn_801F0D20(p, 0x3a);
            fn_80458FF0(lbl_8053AF80, 0x1000007, 1, 0);
            fn_8022AF44();
            TENN(0x230) = 4;
        }
        break;
    case 4: {
        lbl_8053ABC0 = 0;
        lbl_8053ABC4 = 0;
        TENN(0x320) = Actor_CreateByID(fn_801F856C(), 'TENN', TENN(0x4), &pos2, 1, -1, -1);
        s32 id = TENN(0x320);
        if (id < 0) break;
        Tenn* o = (Tenn*)fn_801F666C(fn_801F856C(), id);
        if (o == 0) break;
        o->field_0x320 = TENN(0x198);
        o->field_0x264 = TENN(0x268);
        TENN(0x23c) = 200;
        TENN(0x250) = (s32)(lbl_8053E56C * tennRandom());
        TENN(0x254) = 0;
        TENN(0x258) = 0;
        TENN(0x230) = 5;
        break;
    }
    case 5:
        fn_8030C210(*(void**)((char*)lbl_8053AB10 + 0x24), at);
        p->scores[TENN(0x318)] = TENN(0x254);
        if (p->scores[TENN(0x318)] > 999) {
            p->scores[TENN(0x318)] = 999;
        }
        TENN(0x2c4)--;
        if (TENN(0x2c4) < 0) {
            TENN(0x2c4) = 0;
        }
        if (TENN(0x2c4) / 60 <= 11 && TENN(0x2c4) % 60 == 0 && TENN(0x2c4) > 60) {
            fn_801F0D20(p, 0x3f);
            fn_80458508(lbl_8053AF80, 1);
        }
        if (p->scores[TENN(0x318)] > TENN(0x31c)) {
            TENN(0x31c) = p->scores[TENN(0x318)];
        }
        if (TENN(0x2c4) == 0) {
            if (TENN(0x23c) > 2 || lbl_8053ABC0 == 1) {
                fn_801F0D20(p, 0x3b);
                fn_80458508(lbl_8053AF80, 0);
                s32 id = TENN(0x320);
                if (id >= 0) {
                    char* o = (char*)fn_801F666C(fn_801F856C(), id);
                    if (o != 0) {
                        *(s32*)(o + 0x108) = 0;
                    }
                }
                TENN(0x24c) = 0;
                TENN(0x250) = 0x32;
                if (lbl_8053ABC5 == 1) {
                    TENN(0x250) = 0x78;
                }
                TENN(0x2c4) = -1;
                TENN(0x230) = 6;
                break;
            }
        } else if (lbl_8053ABC0 == 1) {
            TENN(0x318)++;
            if (TENN(0x318) >= 20) {
                TENN(0x318) = 19;
            }
            TENN(0x230) = 4;
            break;
        }
        if (TENN(0x23c) != 0) {
            if (TENN(0x23c) == 1) {
                s32 id = TENN(0x320);
                if (id >= 0) {
                    Tenn* o = (Tenn*)fn_801F666C(fn_801F856C(), id);
                    if (o != 0) {
                        JGeometry::TVec3<f32> vel;
                        u16 ang;
                        f32 speed;
                        vel.zero();
                        if (o->field_0x264 >= 4) {
                            o->field_0x264 = TENN(0x268);
                        }
                        speed = lbl_8053E570 * (f32)TENN(0x254) + lbl_8053E4F8;
                        lbl_8053A0F8 = speed;
                        if (speed > lbl_8053E574) {
                            lbl_8053A0F8 = lbl_8053E574;
                        }
                        fn_801F0E34(p, 0x40091, 0);
                        fn_801EEC98(p, TENN(0x198), (s16*)&ang, 0, 0, 0, o->field_0x264, 2);
                        vel.x = lbl_8053A0F8 * JMath::sincosTable_.sinShort(ang);
                        vel.y = lbl_8053A0F8 * JMath::sincosTable_.cosShort(ang);
                        *(JGeometry::TVec3<f32>*)((char*)o + 0x3c) = vel;
                    }
                }
                TENN(0x33c) = lbl_8053E578;
                TENN(0x24c) = 1;
                TENN(0x248) = 0;
                TENN(0x238) = 0;
                TENN(0x324) = lbl_8053E57C;
                TENN(0x328) = lbl_8053E580;
                TENN(0x32c) = lbl_8053E584;
                if (TENN(0x254) != 0) {
                    fn_8013CC50(TENN(0x4), &TENN(0xc), 300, 0, 1, 0, 0, 1, TENN(0x324));
                }
            }
        } else if (TENN(0x258) == 0) {
            f32 dx;
            f32 dy;
            s32 id = TENN(0x320);
            if (id < 0) break;
            Tenn* o = (Tenn*)fn_801F666C(fn_801F856C(), id);
            if (o == 0) break;
            dx = o->field_0xc - o->field_0xc;
            dy = o->field_0xc - o->field_0x10;
            if (std::sqrtf(dx * dx + dy * dy) > lbl_8053E588) {
                lbl_8053ABC4 = 1;
            }
        } else {
            lbl_8053ABC4 = 0;
            if (TENN(0x2c0) == 1) {
                TENN(0x254)++;
                if (TENN(0x254) >= 999) {
                    TENN(0x254) = 999;
                }
                TENN(0x26c)++;
                if (TENN(0x26c) >= 999) {
                    TENN(0x26c) = 999;
                }
            }
            if (TENN(0x254) >= 999 || TENN(0x26c) >= 999) {
                s32 id = TENN(0x320);
                if (id >= 0) {
                    char* o = (char*)fn_801F666C(fn_801F856C(), id);
                    if (o != 0) {
                        *(s32*)(o + 0x108) = 0;
                        TENN(0x2c4) = 0;
                    }
                }
            }
            TENN(0x258) = 0;
            TENN(0x23c) = 2;
            fn_801F0E34(p, 0x40080, 0);
            if (TENN(0x254) < 10) {
                TENN(0x250) ^= 1;
            } else if ((TENN(0x254) & 7) == 0) {
                TENN(0x250) = (TENN(0x254) >> 1) & 1;
            } else {
                TENN(0x250) = (s32)(lbl_8053E56C * tennRandom());
            }
        }
        break;
    case 6:
        fn_8030C210(*(void**)((char*)lbl_8053AB10 + 0x24), at);
        TENN(0x250)--;
        if (TENN(0x250) <= 0) {
            TENN(0x250) = 0;
            if (fn_801F68E0(fn_801F856C()) != 0) {
                for (s32 i = 0; i < 4; i++) {
                    fn_80230C6C(i);
                }
                TENN(0x230) = 7;
            }
        }
        break;
    case 7:
        fn_8022FE80(0, fn_8023DE58(0), TENN(0x198), 0, 0);
        if (fn_8022FD8C(TENN(0x198)) == 0) {
            fn_8038AD24(0, 0x356, TENN(0x198), TENN(0x4), JGeometry::TVec3<f32>(pos), 0x102);
            TENN(0x23c) = 0;
            TENN(0x230) = 8;
        }
        break;
    case 8:
        fn_8030C210(*(void**)((char*)lbl_8053AB10 + 0x24), at);
        fn_8022FE80(0, fn_8023DE58(0), TENN(0x198), 0, 0);
        if (fn_803865B8(0)) {
            TENN(0x250) = 0;
            fn_80138B7C(lbl_8053AAF8);
            fn_8022AF2C();
            if (TENN(0x26c) == 0) {
                fn_8038470C(0, 0x35b);
            } else {
                u8* rec;
                fn_8038938C(0, TENN(0x26c));
                rec = lbl_8050EC80 + *(s32*)(lbl_8050EC80 + 0x10) * 0xc8;
                if (*(u16*)(rec + 0x34) < (u16)TENN(0x26c)) {
                    *(u16*)(rec + 0x34) = TENN(0x26c);
                    fn_8038470C(0, 0x357);
                } else {
                    fn_8038470C(0, 0x358);
                }
                rec = lbl_8050EC80 + *(s32*)(lbl_8050EC80 + 0x10) * 0xc8;
                if (*(u16*)(rec + 0x36) < (u16)TENN(0x31c)) {
                    *(u16*)(rec + 0x36) = TENN(0x31c);
                }
            }
            TENN(0x258) = 0;
            TENN(0x25c) = 0;
            TENN(0x230) = 9;
        }
        break;
    case 9:
        fn_8030C210(*(void**)((char*)lbl_8053AB10 + 0x24), at);
        fn_8022FE80(0, fn_8023DE58(0), TENN(0x198), 0, 0);
        if (fn_803865B8(0) && fn_80384C58(0, TENN(0x198))) {
            s32 best;
            s32 bestIdx;
            s32 k;
            if (TENN(0x26c) == 0) {
                fn_801F6884(fn_801F856C());
                TENN(0x270) = 1;
                TENN(0x230) = 0;
                break;
            }
            TENN(0x25c) = TENN(0x31c) * 10;
            if (TENN(0x25c) > 500) {
                TENN(0x25c) = 500;
            }
            best = -1;
            bestIdx = -1;
            for (k = 0; k < 4; k++) {
                s32 wins = p->wins[k];
                if (wins > 0) {
                    if (best < 0 && wins != 0) {
                        p->ids[k] = k;
                        best = wins;
                        bestIdx = k;
                    } else if (best < wins) {
                        p->ids[k] = k;
                        p->ids[bestIdx] = -1;
                        best = wins;
                        bestIdx = k;
                    }
                }
            }
            for (k = 0; k < 4; k++) {
                if (p->wins[k] > 0 && bestIdx != k && best == p->wins[k]) {
                    p->ids[k] = k;
                }
            }
            if (bestIdx < 0) {
                TENN(0x258) = 1;
                fn_801F0E34(p, 0x3004d, 0);
                TENN(0x320) = Actor_CreateByID(fn_801F856C(), 'TENN', TENN(0x4), &pos2, 2, -1, -1);
                s32 id = TENN(0x320);
                if (id >= 0) {
                    Tenn* o = (Tenn*)fn_801F666C(fn_801F856C(), id);
                    if (o != 0) {
                        tennBounce(p);
                        o->field_0x264 = 4;
                    }
                }
            } else {
                for (s32 i = 0; i < 4; i++) {
                    if (p->ids[i] >= 0) {
                        TENN(0x320) = Actor_CreateByID(fn_801F856C(), 'TENN', TENN(0x4), &pos2, 2, -1, -1);
                        s32 id = TENN(0x320);
                        if (id >= 0) {
                            Tenn* o = (Tenn*)fn_801F666C(fn_801F856C(), id);
                            if (o != 0) {
                                tennBounce(p);
                                o->field_0x264 = i;
                                o->field_0x320 = TENN(0x198);
                                o->ids[i] = p->ids[i];
                            }
                        }
                    }
                }
            }
            TENN(0x230) = 10;
        }
        break;
    case 10: {
        s32 rupees;
        fn_8030C210(*(void**)((char*)lbl_8053AB10 + 0x24), at);
        if (TENN(0x258) == 0) {
            count = 0;
            for (s32 i = 0; i < 4; i++) {
                if (p->ids[i] >= 0) {
                    count++;
                    if (p->counts[i] != 0) {
                        count--;
                    }
                }
            }
            if (count != 0) break;
        } else {
            pos2.x = TENN(0xc);
            pos2.y = TENN(0x10);
            pos2.z = TENN(0x14);
            pos2.y -= lbl_8053E500;
            TENN(0x23c) = 0x50;
            fn_801F0E34(p, 0x4000e, 0);
            p->emitters[0] = fn_8013CC50(TENN(0x4), &pos2, 0x565, 0, 1, 0, 0, 1, lbl_8053E58C);
        }
        fn_801F6884(fn_801F856C());
        count = 0;
        rupees = TENN(0x26c) * 40;
        if (rupees > 9999) {
            rupees = 9999;
        }
        while (rupees > 0 && count < 200) {
            s32 kind = (s32)(lbl_8053E590 * tennRandom());
            if (rupees >= lbl_804A2BD0[kind]) {
                rupees -= lbl_804A2BD0[kind];
                s32 rupy = fn_801F8544(fn_801F856C(), 'RUPY', TENN(0x4), &TENN(0xc), kind | 0x220000);
                if (rupy >= 0) {
                    char* o = (char*)fn_801F666C(fn_801F856C(), rupy);
                    if (o != 0) {
                        JGeometry::TVec3<f32> vel;
                        vel.x = lbl_8053E4F8 - lbl_8053E51C * tennRandom();
                        vel.y = lbl_8053E51C - lbl_8053E4F8 * tennRandom();
                        vel.z = lbl_8053E518 * tennRandom() + lbl_8053E518;
                        *(JGeometry::TVec3<f32>*)(o + 0x3c) = vel;
                    }
                }
            }
            count++;
        }
        ((Actor*)p)->v10(0xff, 1);
        TENN(0x230) = 0xb;
        break;
    }
    case 0xb:
        if (TENN(0x258) != 0 && TENN(0x23c) == 0 && p->emitters[0] != 0) {
            void* manager = *(void**)(fn_8013C824() + 0xc);
            forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(manager, p->emitters[count]);
            p->emitters[0] = 0;
            TENN(0x258) = 0;
        }
        fn_8022FEB8(&box, TENN(0x4), TENN(0x198), 1, 0);
        TENN(0x278) = fn_8022FD8C(TENN(0x198));
        if (TENN(0x278) < 0) break;
        if (!fn_802300EC(TENN(0x278))) break;
        if (fn_8038AD24(TENN(0x278), 0x35c, TENN(0x198), TENN(0x4), JGeometry::TVec3<f32>(pos), 0x100)) {
            TENN(0x230) = 0xc;
        }
        break;
    case 0xc:
        tennFocusCamera(pos3);
        fn_8022FEB8(&box, TENN(0x4), TENN(0x198), 1, 0);
        if (fn_80388CAC(TENN(0x278), TENN(0x198))) {
            TENN(0x230) = 0xb;
        }
        break;
    case 0xd:
        tennFocusCamera(pos3);
        fn_8022FEB8(&box, TENN(0x4), TENN(0x198), 1, 0);
        if (fn_80388CAC(TENN(0x278), TENN(0x198))) {
            fn_80230534(0);
            TENN(0x230) = 0;
            TENN(0x244) = 100;
        }
        break;
    }

    s32 mode = TENN(0x24c);
    if (TENN(0x238) == 0) {
        s32 idx = (TENN(0x98) << 2) + TENN(0x248);
        switch (mode) {
        case 0:
            TENN(0x264) = lbl_804A2B90[idx];
            break;
        case 1:
            TENN(0x264) = 3;
            TENN(0x24c) = 0;
            TENN(0x238) = 10;
            TENN(0x248) = 3;
            break;
        }
        if ((TENN(0x248) & 1) == 0) {
            TENN(0x238) = 12;
        } else {
            TENN(0x238) = 10;
        }
        TENN(0x248) = TENN(0x248) + 1;
        TENN(0x248) = TENN(0x248) & 3;
    }
    if (TENN(0x238) > 0) TENN(0x238)--;
    if (TENN(0x23c) > 0) TENN(0x23c)--;
    if (TENN(0x240) > 0) TENN(0x240)--;
    if (TENN(0x244) > 0) TENN(0x244)--;
}

extern "C" void __dt__5ActorFv(void* this_, int flag);
extern "C" void __dl__FPv(void* this_);
extern "C" void fn_801EE434(void* handle);
extern "C" void fn_8022AF2C(void);
extern "C" void fn_80138B7C(void* game);
extern "C" void fn_80458508(void* snd, s32 a);
extern char* lbl_8053AAF8;
extern void* lbl_8053AB10;
extern void* lbl_8053AF80;

struct Handles_tenn { u8 pad[0x344]; void* h[4]; };
// TENN destructor
extern void* lbl_804A2BF4[];
extern "C" void* fn_801A2F90(char* this_, s16 freeFlag) {
    if (this_ != 0) {
        *(void**)this_ = lbl_804A2BF4;
        if (*(s32*)(this_ + 0x274) == 0) {
            s32 state = *(s32*)(this_ + 0x230);
            if (state == 5 || state == 6) {
                fn_8022AF2C();
                if (*(s32*)(lbl_8053AAF8 + 0x4c) != 9) {
                    fn_80138B7C(lbl_8053AAF8);
                    fn_80458508(lbl_8053AF80, 0);
                }
            }
        }
        for (int i = 0; i < 4; i++) {
            fn_801EE434(((Handles_tenn*)this_)->h[i]);
        }
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

extern "C" void fn_801A3068(char* this_) {
    *(s32*)(this_ + 0x248) = 0;
    *(s32*)(this_ + 0x24c) = 0;
    *(s32*)(this_ + 0x250) = 0;
    *(s32*)(this_ + 0x254) = 0;
    *(s32*)(this_ + 0x258) = 0;
    *(s32*)(this_ + 0x25c) = 0;
    *(s32*)(this_ + 0x260) = 0;
    *(s32*)(this_ + 0x238) = 0;
    *(s32*)(this_ + 0x23c) = 0;
    *(s32*)(this_ + 0x240) = 0;
    *(s32*)(this_ + 0x244) = 0;
    *(s32*)(this_ + 0x2c8) = 0;
    *(s32*)(this_ + 0x2cc) = 0;
    *(s32*)(this_ + 0x2d0) = 0;
    *(s32*)(this_ + 0x2d4) = 0;
    *(s32*)(this_ + 0x2d8) = 0;
    *(s32*)(this_ + 0x2dc) = 0;
    *(s32*)(this_ + 0x2e0) = 0;
    *(s32*)(this_ + 0x2e4) = 0;
    *(s32*)(this_ + 0x2e8) = 0;
    *(s32*)(this_ + 0x2ec) = 0;
    *(s32*)(this_ + 0x2f0) = 0;
    *(s32*)(this_ + 0x2f4) = 0;
    *(s32*)(this_ + 0x2f8) = 0;
    *(s32*)(this_ + 0x2fc) = 0;
    *(s32*)(this_ + 0x300) = 0;
    *(s32*)(this_ + 0x304) = 0;
    *(s32*)(this_ + 0x308) = 0;
    *(s32*)(this_ + 0x30c) = 0;
    *(s32*)(this_ + 0x310) = 0;
    *(s32*)(this_ + 0x314) = 0;
    *(s32*)(this_ + 0x28c) = 0;
    *(s32*)(this_ + 0x27c) = -1;
    *(s32*)(this_ + 0x29c) = 0;
    *(s32*)(this_ + 0x2ac) = 0;
    *(u8*)(this_ + 0x2bc) = 0;
    *(s32*)(this_ + 0x344) = 0;
    *(s32*)(this_ + 0x290) = 0;
    *(s32*)(this_ + 0x280) = -1;
    *(s32*)(this_ + 0x2a0) = 0;
    *(s32*)(this_ + 0x2b0) = 0;
    *(u8*)(this_ + 0x2bd) = 0;
    *(s32*)(this_ + 0x348) = 0;
    *(s32*)(this_ + 0x294) = 0;
    *(s32*)(this_ + 0x284) = -1;
    *(s32*)(this_ + 0x2a4) = 0;
    *(s32*)(this_ + 0x2b4) = 0;
    *(u8*)(this_ + 0x2be) = 0;
    *(s32*)(this_ + 0x34c) = 0;
    *(s32*)(this_ + 0x298) = 0;
    *(s32*)(this_ + 0x288) = -1;
    *(s32*)(this_ + 0x2a8) = 0;
    *(s32*)(this_ + 0x2b8) = 0;
    *(u8*)(this_ + 0x2bf) = 0;
    *(s32*)(this_ + 0x350) = 0;
    *(s32*)(this_ + 0x31c) = 0;
    *(s32*)(this_ + 0x2c4) = -1;
    *(s32*)(this_ + 0x318) = 0;
    *(s32*)(this_ + 0x264) = 0;
    *(s32*)(this_ + 0x268) = 0;
    *(f32*)(this_ + 0x33c) = lbl_8053E4F0;
    *(f32*)(this_ + 0x324) = lbl_8053E4FC;
    *(f32*)(this_ + 0x328) = lbl_8053E4FC;
    *(f32*)(this_ + 0x32c) = lbl_8053E4FC;
    *(f32*)(this_ + 0x330) = lbl_8053E4FC;
    *(f32*)(this_ + 0x334) = lbl_8053E4FC;
    *(f32*)(this_ + 0x338) = lbl_8053E4FC;
    *(f32*)(this_ + 0x340) = lbl_8053E594;
    *(s32*)(this_ + 0x278) = -1;
    *(s32*)(this_ + 0x2c0) = 0;
    *(s32*)(this_ + 0x320) = -1;
    *(s32*)(this_ + 0x26c) = 0;
    *(u8*)(this_ + 0x270) = 0;
    *(s32*)(this_ + 0x274) = *(s32*)(this_ + 0x90) & 0xf;

    switch (*(s32*)(this_ + 0x274)) {
    case 0:
        if (*(s32*)(this_ + 0x238) == 0) {
            *(s32*)(this_ + 0x264) = lbl_804A2B90[(*(u32*)(this_ + 0x98) << 2) + *(u32*)(this_ + 0x248)];
            if ((*(s32*)(this_ + 0x248) & 1) == 0) {
                *(s32*)(this_ + 0x238) = 12;
            } else {
                *(s32*)(this_ + 0x238) = 10;
            }
            *(s32*)(this_ + 0x248) = *(s32*)(this_ + 0x248) + 1;
            *(s32*)(this_ + 0x248) = *(s32*)(this_ + 0x248) & 3;
        }
        *(s32*)(this_ + 0xb0) = 0xa040004;
        *(f32*)(this_ + 0x60) = lbl_8053E598;
        *(f32*)(this_ + 0x64) = lbl_8053E59C;
        *(f32*)(this_ + 0x68) = lbl_8053E5A0;
        *(f32*)(this_ + 0x6c) = lbl_8053E5A4;
        *(f32*)(this_ + 0x70) = lbl_8053E5A8;
        *(f32*)(this_ + 0x74) = lbl_8053E554;
        *(f32*)(this_ + 0x78) = lbl_8053E5AC;
        *(f32*)(this_ + 0x7c) = lbl_8053E53C;
        *(s32*)(this_ + 0x98) = 2;
        lbl_8053ABC0 = 0;
        lbl_8053ABC5 = 0;
        lbl_8053ABC4 = 0;
        lbl_8053A0F8 = lbl_8053E4F8;
        u8 cVar4 = ((Actor*)this_)->v11();
        if (cVar4 != 0) {
            *(s32*)(this_ + 0x230) = 0xb;
        } else {
            *(s32*)(this_ + 0x230) = 0;
        }
        break;
    case 1:
        *(s32*)(this_ + 0x108) = 10000;
        *(f32*)(this_ + 0x60) = lbl_8053E554;
        *(f32*)(this_ + 0x64) = lbl_8053E554;
        *(f32*)(this_ + 0x68) = lbl_8053E53C;
        *(f32*)(this_ + 0x6c) = lbl_8053E53C;
        *(f32*)(this_ + 0x80) = lbl_8053E504;
        *(f32*)(this_ + 0x84) = lbl_8053E504;
        *(f32*)(this_ + 0x88) = lbl_8053E4F8;
        *(f32*)(this_ + 0x8c) = lbl_8053E4F8;
        *(s32*)(this_ + 0x230) = 0xe;
        break;
    case 2:
        *(s32*)(this_ + 0x108) = 10000;
        *(f32*)(this_ + 0x60) = lbl_8053E554;
        *(f32*)(this_ + 0x64) = lbl_8053E554;
        *(f32*)(this_ + 0x68) = lbl_8053E53C;
        *(f32*)(this_ + 0x6c) = lbl_8053E53C;
        *(f32*)(this_ + 0x80) = lbl_8053E504;
        *(f32*)(this_ + 0x84) = lbl_8053E504;
        *(f32*)(this_ + 0x88) = lbl_8053E4F8;
        *(f32*)(this_ + 0x8c) = lbl_8053E4F8;
        *(s32*)(this_ + 0x230) = 0x12;
        break;
    }
}

#include "JSystem/JAudio/JASFakeMatchFSA.h"
