// BOYO_8015B98C: .text 0x8015B98C-0x8015C828 (actor BOYO)
// Function bodies adapted from EverydaySimpleDev/FSA-Decomp (CC0).
#include "types.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JGeometry/Box.h"
#include "JSystem/JMath/JMath.h"
#include <math.h>

static inline f64 sqrtStep(f64 tmpd, f32 mag) {
    return tmpd * 0.5 * (3.0 - mag * (tmpd * tmpd));
}
static inline f32 dolsqrtfull(f32 mag) {
    if (mag > 0.0f) {
        f64 tmpd = __frsqrte(mag);
        tmpd = sqrtStep(tmpd, mag);
        tmpd = sqrtStep(tmpd, mag);
        tmpd = sqrtStep(tmpd, mag);
        return mag * tmpd;
    } else if (mag < 0.0) {
        return NAN;
    } else if (fpclassify(mag) == 1) {
        return NAN;
    } else {
        return mag;
    }
}

// ---- from Game/fn_8015B98C_dtor.cpp

extern "C" void __dt__5ActorFv(void* this_, int flag);
#ifndef dtor_80084580
#define dtor_80084580(p) (::operator delete(p))
#endif
extern void* lbl_804A0260[];

extern "C" void* fn_8015B98C(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        *(void**)this_ = lbl_804A0260;
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            dtor_80084580(this_);
        }
    }
    return this_;
}

extern "C" u16 DirectionToAngle(s32 dir);
extern const f32 lbl_8053D4B8;
extern const f32 lbl_8053D518;
extern const f32 lbl_8053D51C;

extern "C" void fn_8015C42C(char* this_) {
    *(s32*)(this_ + 0x248) = 0;
    *(s32*)(this_ + 0x24c) = 0;
    *(s32*)(this_ + 0x250) = 0;
    *(s32*)(this_ + 0x23c) = 0;
    *(s32*)(this_ + 0x240) = 0;
    *(s32*)(this_ + 0x244) = 0;
    *(f32*)(this_ + 0x260) = *(f32*)(this_ + 0x264) = *(f32*)(this_ + 0x268) = lbl_8053D4B8;
    *(s16*)(this_ + 0x94) = 0;
    *(s32*)(this_ + 0x98) = (*(u32*)(this_ + 0x90) >> 8) & 3;
    *(s32*)(this_ + 0x238) = (*(u32*)(this_ + 0x90) >> 16) & 1;
    *(u32*)(this_ + 0x90) = *(u32*)(this_ + 0x90) & 7;
    *(s16*)(this_ + 0x25c) = 0;
    *(f32*)(this_ + 0x24) = *(f32*)(this_ + 0xc);
    *(f32*)(this_ + 0x28) = *(f32*)(this_ + 0x10);
    *(f32*)(this_ + 0x2c) = *(f32*)(this_ + 0x14);
    *(s32*)(this_ + 0xb8) = 2;
    *(s32*)(this_ + 0x258) = 0;
    *(JGeometry::TVec3<f32>*)(this_ + 0x26c) = *(JGeometry::TVec3<f32>*)(this_ + 0xc);
    *(s32*)(this_ + 0x24c) = DirectionToAngle(*(s32*)(this_ + 0x98));
    *(s32*)(this_ + 0x250) = 100;
    *(f32*)(this_ + 0x234) = lbl_8053D4B8;
    if (*(u32*)(this_ + 0x90) == 2 || *(u32*)(this_ + 0x90) == 3) {
        *(f32*)(this_ + 0x234) = lbl_8053D518;
        *(f32*)(this_ + 0xc) = *(f32*)(this_ + 0x234) * JMASSin(*(s32*)(this_ + 0x24c)) + *(f32*)(this_ + 0x26c);
        *(f32*)(this_ + 0x10) = *(f32*)(this_ + 0x234) * JMASCos(*(s32*)(this_ + 0x24c)) + *(f32*)(this_ + 0x270);
    }
    if (*(u32*)(this_ + 0x90) == 4 || *(u32*)(this_ + 0x90) == 5) {
        *(f32*)(this_ + 0x234) = lbl_8053D51C;
        *(f32*)(this_ + 0xc) = *(f32*)(this_ + 0x234) * JMASSin(*(s32*)(this_ + 0x24c)) + *(f32*)(this_ + 0x26c);
        *(f32*)(this_ + 0x10) = *(f32*)(this_ + 0x234) * JMASCos(*(s32*)(this_ + 0x24c)) + *(f32*)(this_ + 0x270);
    }
    if (*(u32*)(this_ + 0x90) == 2 || *(u32*)(this_ + 0x90) == 4) {
        *(s32*)(this_ + 0x250) = -100;
    }
    if (*(s32*)(this_ + 0x238) != 0) {
        *(s32*)(this_ + 0x250) <<= 1;
    }
    *(s32*)(this_ + 0xbc) = 4;
    *(s32*)(this_ + 0x230) = 0;
}

// Initialize the nine shared JAS memory pools once and register their destructors.
void __sinit_BOYO_8015B98C_cpp(void) {}

struct BoyoDrawKey {
    s32 a, b;
    BoyoDrawKey() { a = -1; b = -1; }
};

struct BoyoDrawParam {
    u8 map[16];      // 0x00
    BoyoDrawKey key; // 0x10
    void* mtx;       // 0x18
    u8 palette;      // 0x1c
    s8 color;        // 0x1d
    u8 f1e, f1f, f20, f21, f22, f23, f24, f25, f26;
    s32 blend;       // 0x28
    u8 f2c, f2d, f2e;
    s32 g;           // 0x30
    s32 h;           // 0x34
    s32 i;           // 0x38

    BoyoDrawParam() {
        for (u8 n = 0; n < 16; n++) {
            map[n] = n;
        }
        key.a = -1;
        key.b = 0;
        mtx = 0;
        palette = 0;
        color = 0;
        f1e = 0;
        f1f = 1;
        f20 = 1;
        f21 = 0;
        f22 = 0;
        f23 = 0;
        f24 = 0;
        f25 = 0;
        f26 = 1;
        blend = 3;
        f2c = 1;
        f2d = 0;
        f2e = 0;
        g = -1;
        h = 0;
        i = 2;
    }
};

extern "C" double sin(double);
extern "C" double cos(double);
extern "C" void Actor_DrawSprite(void* actor, const char* tbl, s32 idx, BoyoDrawParam* param, s32 p5, f32 a, f32 b);
extern const char sBoyoEnemySpriteFile[];
extern const f32 lbl_8053D4BC;
extern const f32 lbl_8053D4C0;

struct BoyoMtx {
    f32 m[3][4];
    BoyoMtx() {
        m[0][3] = 0.0f;
        m[1][3] = 0.0f;
        m[2][3] = 0.0f;
    }
};

extern "C" void BoyoDrawRotatedSprite(char* boyo) {
    // Rotate the enemy sprite around the Y axis using BOYO's fixed-point angle.
    BoyoMtx mtx;
    BoyoDrawParam drawParams;
    f32 cosX;
    f32 yaw;
    f32 sinX;
    f32 sinY;
    f32 sinZ;
    f32 cosY;
    f32 sinXSinY;
    f32 cosZ;

    yaw = *(u16*)(boyo + 0x25c) / lbl_8053D4BC;
    sinX = sin(lbl_8053D4B8);
    sinY = sin(yaw);
    sinZ = sin(lbl_8053D4B8);
    cosX = cos(lbl_8053D4B8);
    cosY = cos(yaw);
    cosZ = cos(lbl_8053D4B8);
    f32 scale = lbl_8053D4C0;
    sinXSinY = sinX * sinY;
    f32 cosXSinZ = cosX * sinZ;
    f32 cosXCosZ = cosX * cosZ;
    f32 sinXSinZ = sinX * sinZ;
    f32 sinXCosZ = sinX * cosZ;

    mtx.m[0][0] = scale * (cosY * cosZ);
    mtx.m[1][0] = scale * (cosY * sinZ);
    mtx.m[2][0] = scale * -sinY;
    mtx.m[0][1] = scale * (sinXSinY * cosZ - cosXSinZ);
    mtx.m[1][1] = scale * (sinXSinY * sinZ + cosXCosZ);
    mtx.m[2][1] = scale * (sinX * cosY);
    mtx.m[0][2] = scale * (cosXCosZ * sinY + sinXSinZ);
    mtx.m[1][2] = scale * (cosXSinZ * sinY - sinXCosZ);
    mtx.m[2][2] = scale * (cosX * cosY);

    drawParams.mtx = &mtx;
    Actor_DrawSprite(boyo, sBoyoEnemySpriteFile, *(s32*)(boyo + 0x258) + 0x70, &drawParams, 0, scale, scale);
}

extern "C" s32 GetPlayerRoom(s32);
extern "C" void* GetPlayerPosition(s32);
static inline bool isPlayerInRoom(s32 player, s32 room) {
    s32 playerRoom = GetPlayerRoom(player);
    return playerRoom == room;
}
extern "C" void Players_RegisterArea(f32* box, s32 room, s32 p);
extern "C" s32 GetPlayerFormation(s32);
extern "C" bool fn_8022F478(s32);
extern "C" bool Player_CheckAreaByIndex(s32, f32*, s32, s32, f32);
extern "C" s32 Actor_FindOverlappingPlayer(void*, s32, s32, s32, s32);
extern "C" void* GetActorPool(void);
extern "C" s32 fn_801F82CC(void*, void*, u8, f32);
extern "C" s32 fn_801A4D1C(s32, f32*, f32*);
extern "C" s32 fn_801A6108(s32, f32*, f32*);
extern "C" s32 fn_801A46FC(s32, f32*, f32*);
extern "C" s32 fn_801A4F5C(s32, f32*, f32*);
extern "C" void fn_80134DE4(void*, s32, s32);
extern "C" void fn_802378AC(s32, f32*);
extern "C" void Actor_PlaySound(void*, s32, s32);
extern "C" void ApproachClamped(f32*, f32, f32, f32);
extern void* gGameContext;
extern s32 lbl_804A0228[];
extern s32 lbl_804A0244[];
extern const f32 lbl_8053D4D0;
extern const f32 lbl_8053D4D4;
extern const f32 lbl_8053D4D8;
extern const f32 lbl_8053D4DC;
extern const f32 lbl_8053D4E0;
extern const f32 lbl_8053D500;
extern const f32 lbl_8053D504;
extern const f32 lbl_8053D508;
extern const f32 lbl_8053D50C;
extern "C" void fn_8015BC7C(char* this_) {
    f32 boxA[4];
    f32 boxB[4];
    f32 dist[4];
    s32 idx[4];
    f32 pos[2];
    f32 cen[2];

    *(f32*)(this_ + 0x60) = -17.0f;
    *(f32*)(this_ + 0x64) = -17.0f;
    *(f32*)(this_ + 0x68) = 17.0f;
    *(f32*)(this_ + 0x6c) = 17.0f;
    *(f32*)(this_ + 0x80) = -10.0f;
    *(f32*)(this_ + 0x84) = -10.0f;
    *(f32*)(this_ + 0x88) = 10.0f;
    *(f32*)(this_ + 0x8c) = 10.0f;
    *(s32*)(this_ + 0x108) = 1000;
    *(u16*)(this_ + 0x25c) -= 0x100;

    boxA[0] = *(f32*)(this_ + 0x80);
    boxA[1] = *(f32*)(this_ + 0x84);
    boxA[2] = *(f32*)(this_ + 0x88);
    boxA[3] = *(f32*)(this_ + 0x8c);
    boxB[0] = *(f32*)(this_ + 0x60);
    boxB[1] = *(f32*)(this_ + 0x64);
    boxB[2] = *(f32*)(this_ + 0x68);
    boxB[3] = *(f32*)(this_ + 0x6c);
    {
        f32 y = *(f32*)(this_ + 0x10);
        f32 x = *(f32*)(this_ + 0xc);
        pos[0] = x;
        pos[1] = y;
        boxA[0] += x;
        boxA[1] += y;
        boxA[2] += x;
        boxA[3] += y;
    }
    Players_RegisterArea(boxA, *(s32*)(this_ + 4), *(s32*)(this_ + 0x198));
    boxB[0] += pos[0];
    boxB[1] += pos[1];
    boxB[2] += pos[0];
    boxB[3] += pos[1];

    for (s32 n = 0; n < 4; n++) {
        dist[n] = -1.0f;
        idx[n] = -1;
        if (isPlayerInRoom(n, *(s32*)(this_ + 4))) {
            f32 dx = *(f32*)GetPlayerPosition(n) - *(f32*)(this_ + 0xc);
            f32 dy = ((f32*)GetPlayerPosition(n))[1] - *(f32*)(this_ + 0x10);
            dist[n] = dolsqrtfull(dx * dx + dy * dy);
            idx[n] = n;
        }
    }

    for (s32 i = 0; i < 4; i++) {
        for (s32 j = 0; j < 4; j++) {
            if (i < j && GetPlayerRoom(i) == GetPlayerRoom(j) && dist[i] > dist[j]) {
                idx[i] = j;
                idx[j] = i;
                dist[i] = dist[j];
                dist[j] = (f32)idx[i];
            }
        }
    }

    bool ok;
    s32 hit;
    s32 target = -1;
    for (s32 k = 0; k < 4; k++) {
        if (idx[k] >= 0) {
            ok = false;
            if (GetPlayerFormation(idx[k]) != 4 && GetPlayerFormation(idx[k]) != 5) {
                ok = true;
            } else if (!fn_8022F478(idx[k])) {
                ok = true;
            }
            if (ok == true && Player_CheckAreaByIndex(idx[k], boxB, *(s32*)(this_ + 4), 0, 0.0f)) {
                target = idx[k];
                break;
            }
        }
    }

    hit = Actor_FindOverlappingPlayer(this_, 0, 0, 0, -1);
    s32 other = fn_801F82CC(GetActorPool(), this_, *(u8*)(this_ + 0x195), 32.0f);
    *(s32*)(this_ + 0xb0) = 0x42304;

    if (target >= 0 || hit >= 0 || other >= 0 || *(s32*)(this_ + 0x9c) >= 0 ||
        *(u16*)(this_ + 0x94) == 1 ||
        fn_801A4D1C(*(s32*)(this_ + 0x198), boxA, pos) != 0 ||
        fn_801A6108(*(s32*)(this_ + 0x198), boxA, pos) != 0 ||
        fn_801A46FC(*(s32*)(this_ + 0x198), boxA, pos) != 0 ||
        fn_801A4F5C(*(s32*)(this_ + 0x198), boxA, pos) != 0) {
        cen[0] = 0.5f * (boxB[0] - boxB[2]) + boxB[2];
        cen[1] = 0.5f * (boxB[1] - boxB[3]) + boxB[3];
        *(s16*)(this_ + 0x94) = 0;
        if (target >= 0) {
            fn_80134DE4(gGameContext, 1, 0);
            fn_802378AC(target, cen);
        } else if (hit >= 0) {
            fn_80134DE4(gGameContext, 1, 0);
            fn_802378AC(hit, cen);
        }
        if (*(s32*)(this_ + 0x230) != 1) {
            Actor_PlaySound(this_, 0x30012, 0);
            *(s32*)(this_ + 0x230) = 1;
        }
    }
    *(s32*)(this_ + 0xb0) = 0x2000;

    switch (*(s32*)(this_ + 0x90)) {
    case 1:
        if (*(s32*)(this_ + 0x240) == 0) {
            f32 t = 0.3f;
            t += 0.3f * (2.0f * (f32)*(s32*)(this_ + 0x238));
            switch (*(s32*)(this_ + 0x98)) {
            case 0:
                *(f32*)(this_ + 0x260) = t;
                *(f32*)(this_ + 0x264) = 0.0f;
                *(f32*)(this_ + 0x268) = 0.0f;
                break;
            case 1:
                *(f32*)(this_ + 0x260) = -t;
                *(f32*)(this_ + 0x264) = 0.0f;
                *(f32*)(this_ + 0x268) = 0.0f;
                break;
            case 2:
                *(f32*)(this_ + 0x260) = 0.0f;
                *(f32*)(this_ + 0x264) = t;
                *(f32*)(this_ + 0x268) = 0.0f;
                break;
            case 3:
                *(f32*)(this_ + 0x260) = 0.0f;
                *(f32*)(this_ + 0x264) = -t;
                *(f32*)(this_ + 0x268) = 0.0f;
                break;
            }
            *(s32*)(this_ + 0x240) = 500;
            if (*(s32*)(this_ + 0x238) != 0) {
                *(s32*)(this_ + 0x240) = 165;
            }
            *(s32*)(this_ + 0x98) = *(s32*)(this_ + 0x98) ^ 1;
        }
        ApproachClamped((f32*)(this_ + 0x3c), *(f32*)(this_ + 0x260), 0.3f, 1.0f);
        ApproachClamped((f32*)(this_ + 0x40), *(f32*)(this_ + 0x264), 0.3f, 1.0f);
        *(JGeometry::TVec3<f32>*)(this_ + 0xc) += *(JGeometry::TVec3<f32>*)(this_ + 0x3c);
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        *(s32*)(this_ + 0x24c) += *(s32*)(this_ + 0x250);
        *(f32*)(this_ + 0xc) = *(f32*)(this_ + 0x234) * JMASSin(*(s32*)(this_ + 0x24c)) + *(f32*)(this_ + 0x26c);
        *(f32*)(this_ + 0x10) = *(f32*)(this_ + 0x234) * JMASCos(*(s32*)(this_ + 0x24c)) + *(f32*)(this_ + 0x270);
        break;
    }

    switch (*(s32*)(this_ + 0x230)) {
    case 0:
        break;
    case 1:
        if (*(s32*)(this_ + 0x23c) == 0) {
            *(s32*)(this_ + 0x248) = *(s32*)(this_ + 0x248) + 1;
            if (*(s32*)(this_ + 0x248) > 6) {
                *(s32*)(this_ + 0x258) = 0;
                *(s32*)(this_ + 0x248) = 0;
                *(s32*)(this_ + 0x230) = 0;
            } else {
                *(s32*)(this_ + 0x258) = lbl_804A0228[*(s32*)(this_ + 0x248)];
                *(s32*)(this_ + 0x23c) = lbl_804A0244[*(s32*)(this_ + 0x248)];
            }
        }
        break;
    }
    if (*(s32*)(this_ + 0x23c) > 0) *(s32*)(this_ + 0x23c) -= 1;
    if (*(s32*)(this_ + 0x240) > 0) *(s32*)(this_ + 0x240) -= 1;
    if (*(s32*)(this_ + 0x244) > 0) *(s32*)(this_ + 0x244) -= 1;
}

#include "JSystem/JAudio/JASFakeMatchFSA.h"
