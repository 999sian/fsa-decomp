// TU 0x8033f9a0-0x80340ec8 (actor LTZR).
// Function bodies adapted from EverydaySimpleDev/FSA-Decomp (CC0), commit 09725c3.
// Remaining functions of this TU are not yet decompiled.
#include "types.h"
#include "JSystem/JMath/JMath.h"
#include "JSystem/JGeometry.h"
#include "Game/ItemBase.h"
#include "Game/Ltzr.h"

// ---- from src/Game/Ltzr_ctor_80340C60.cpp ----
extern "C" void __construct_array(void* ptr, void* ctor, void* dtor, u32 size, u32 n);
extern "C" void* fn_801BB3B0(void* this_);
extern void* lbl_804AC3E0[];

extern "C" void fn_801BB30C(void* this_, s32);
extern "C" void __dl__FPv(void*);
extern "C" void fn_801BB1AC(void* this_);
extern "C" void Player_RequestKnockback(s32, f32*);
extern "C" void Actor_PlaySound(void*, u32, s32);
extern const f32 lbl_80542268;
extern const f32 lbl_805422AC;
extern const f32 lbl_80542288;
extern const f32 lbl_8054227C;
extern const f32 lbl_8054228C;
extern const f32 lbl_805422B0;
extern const f32 lbl_805422B4;
extern const f32 lbl_8054226C;
extern const f32 lbl_80542270;
extern const f32 lbl_80542274;
extern const f32 lbl_80542278;
extern char lbl_80471EB0[];
extern "C" void fn_801BA670(void);
struct LtzrVec {
    f32 x, y, z;
};
extern "C" void fn_8033FC4C(Mtx m, LtzrVec scale, LtzrVec rot, LtzrVec trans);
extern "C" void Actor_DrawSprite(void* this_, const char* name, s32 id, DrawRec* rec, s32 p5, f32 a, f32 b);
extern "C" u8 fn_80233E40(s32);
extern "C" f32* GetPlayerPosition(s32);
extern "C" void Player_AddDisplacement(s32, f32*);
extern "C" void* SpawnParticleEffect(void*, void*, f32, s32, s32, s32, s32, s32, s32);

extern "C" void* fn_8033F9A0(void* this_, s16 flag) {
    if (this_ != 0) {
        *(void**)this_ = lbl_804AC3E0;
        fn_801BB30C(this_, 0);
        if (flag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

// Draws the Zora, then the pad it hides under. The pad rises and sinks with the Zora's head, so its
// height (z) and drawing layer depend on the Zora's animation frame.
extern "C" void fn_8033FA00(Ltzr* ltzr) {
    fn_801BA670();
    DrawRec rec;
    Mtx padMtx;
    f32 trans[3];
    f32 scale[3];
    f32 rot[3];
    s32 state;

    rec.b20 = 0;
    rec.b21 = 1;
    rec.mLayer = 0;
    PSMTXIdentity(padMtx);
    trans[2] = lbl_80542268;
    trans[1] = lbl_80542268;
    trans[0] = lbl_80542268;
    state = ltzr->m248;
    if (state != ZNRA_STATE_HIDDEN) {
        switch (*(u32*)(ltzr->m270 + LTZR_ANIM_FRAME_OFFSET)) {
        // on the Zora's head, bobbing a little
        case 0:
        case 4:
            trans[2] = lbl_8054226C;
            rec.mSubLayer = 1;
            break;
        case 1:
        case 3:
        case 5:
        case 7:
            trans[2] = lbl_80542270;
            rec.mSubLayer = 1;
            break;
        case 2:
        case 6:
            trans[2] = lbl_80542274;
            rec.mSubLayer = 1;
            break;
        // just above the water
        case 8:
            trans[2] = lbl_80542278;
            rec.mSubLayer = 0;
            break;
        // on the water
        default:
            if (state == ZNRA_STATE_RISING || state == ZNRA_STATE_DIVING) {
                rec.mSubLayer = 0;
            } else {
                rec.mSubLayer = -1;
            }
            break;
        }
    } else {
        rec.mSubLayer = -1;
    }
    rot[0] = 0.0f;
    rot[1] = 0.0f;
    rot[2] = 0.0f;
    scale[0] = ltzr->mPadScale;
    scale[1] = ltzr->mPadScale;
    scale[2] = ltzr->mPadScale;
    ((void (*)(Mtx, f32*, f32*, f32*))fn_8033FC4C)(padMtx, scale, rot, trans);
    rec.mMatrix = padMtx;
    Actor_DrawSprite(ltzr, lbl_80471EB0, LTZR_PAD_SPRITE, &rec, -1, lbl_8054227C, lbl_8054227C);
}

extern "C" void fn_8033FC4C(Mtx m, LtzrVec scale, LtzrVec rot, LtzrVec trans) {
    f32 sx, sy, sz, cx, cy, cxsz, cxcz, cz;
    sx = sin(rot.x);
    sy = sin(rot.y);
    sz = sin(rot.z);
    cx = cos(rot.x);
    cy = cos(rot.y);
    cz = cos(rot.z);
    f32 sxsy = sx * sy;
    cxsz = cx * sz;
    cxcz = cx * cz;
    f32 sxsz = sx * sz;
    f32 sxcz = sx * cz;
    m[0][0] = scale.x * (cy * cz);
    m[1][0] = scale.x * (cy * sz);
    m[2][0] = scale.x * -sy;
    m[0][1] = scale.y * (sxsy * cz - cxsz);
    m[1][1] = scale.y * (sxsy * sz + cxcz);
    m[2][1] = scale.y * (sx * cy);
    m[0][2] = scale.z * (cxcz * sy + sxsz);
    m[1][2] = scale.z * (cxsz * sy - sxcz);
    m[2][2] = scale.z * (cx * cy);
    m[0][3] = trans.x;
    m[1][3] = trans.y;
    m[2][3] = trans.z;
}

extern "C" void fn_802399D8(s32, f32*, s32, u32);
extern "C" u8 Player_CheckAreaByIndex(s32, f32*, s32, f32, s32);
extern "C" u8 fn_8022F478(s32);
extern "C" s32 GetPlayerFormation(s32);
extern "C" s32 GetPlayerRoom(s32);
extern "C" void Players_GetCollisionProbePosition(s32, s32, f32*);
extern "C" void Players_MarkPlatformContact(s32);
extern "C" s32 Actor_FindPlayerInRange(void*, void*, f32);
extern "C" u8 AnmSeqCtrl_IsEndPass(void*);
extern "C" u8 AnmSeqCtrl_IsEndStop(void*);
extern "C" void ApproachByStep(f32*, f32, f32);
extern "C" void fn_801BACE8(void*, s32);
extern const f32 lbl_80542280;
extern const f32 lbl_80542284;
extern const f32 lbl_80542298;
extern const f32 lbl_8054229C;
extern const f32 lbl_805422A0;
extern const f32 lbl_805422A4;
extern const f32 lbl_805422A8;
extern const f32 lbl_80542290;
extern const f32 lbl_80542294;

static inline void ltzrResetBox(char* p) {
    if (*(u32*)(p + 0x1a0) == 0x4c545a52) {
        *(f32*)(p + 0x60) = lbl_80542280;
        *(f32*)(p + 0x64) = lbl_80542280;
        *(f32*)(p + 0x68) = lbl_80542284;
        *(f32*)(p + 0x6c) = lbl_80542284;
        *(f32*)(p + 0x70) = *(f32*)(p + 0x60);
        *(f32*)(p + 0x74) = *(f32*)(p + 0x64);
        *(f32*)(p + 0x78) = *(f32*)(p + 0x68);
        *(f32*)(p + 0x7c) = *(f32*)(p + 0x6c);
    }
}

static inline f32 ltzrSqrt(f32 x) {
    if (x <= lbl_80542268) return x;
    f32 y = __frsqrte(x);
    y = lbl_80542290 * y * (lbl_80542294 - x * (y * y));
    return x * y;
}

static inline void ltzrBlink(f32* t, u8* dir, f32 hi, f32 lo, f32 step) {
    if (*dir == 1) {
        *t += step;
        if (*t >= hi) {
            *t = hi;
            *dir = 0;
        }
    } else {
        *t -= step;
        if (*t <= lo) {
            *t = lo;
            *dir = 1;
        }
    }
}

static inline void ltzrTouch(char* p, s32 i) {
    s32 room;
    room = *(s32*)(p + 4);
    s32 current = GetPlayerRoom(i);
    if (current != room) {
        return;
    }
    for (s32 j = 0; j < 8; j++) {
        f32 maxy;
        f32 maxx;
        f32 miny;
        f32 minx;
        f32 x;
        f32 y;
        JGeometry::TVec3<f32> pt;
        Players_GetCollisionProbePosition(i, j, (f32*)&pt);
        pt.sub(*(JGeometry::TVec3<f32>*)(p + 0xc));
        pt.z = lbl_80542268;
        f32 ang = JMath::atanTable_.atan2_(pt.y, pt.x);
        s32 a = (s32)(ang * lbl_8054228C);
        f32 len = ltzrSqrt(pt.x * pt.x + pt.y * pt.y);
        pt.z = lbl_80542268;
        y = len * JMath::sincosTable_.mTable[(u32)(u16)a >> 5].first;
        x = len * JMath::sincosTable_.mTable[(u32)(u16)a >> 5].second;
        pt.y = y;
        pt.x = x;
        minx = *(f32*)(p + 0x60);
        miny = *(f32*)(p + 0x64);
        maxx = *(f32*)(p + 0x68);
        maxy = *(f32*)(p + 0x6c);
        u8 inside = 0;
        if (x >= minx && y >= miny && x < maxx && y < maxy) {
            inside = 1;
        }
        if (inside) {
            Players_MarkPlatformContact(i);
            return;
        }
    }
}

#pragma opt_strength_reduction off
extern "C" void fn_8033FE04(char* p) {
    switch (*(s32*)(p + 0x248)) {
    case 2:
    case 3:
    case 5: {
        ltzrResetBox(p);
        if (*(s32*)(p + 0x248) == 2 && *(s32*)(p + 0x24c) < 3) {
            ((Ltzr*)p)->v39();
            break;
        }
        JGeometry::TBox2<f32> rect = *(JGeometry::TBox2<f32>*)(p + 0x60);
        rect.addPos(*(f32*)(p + 0xc), *(f32*)(p + 0x10));
        for (s32 i = 0; i < 4; i++) {
            if (fn_80233E40(i) == 1) {
                fn_802399D8(i, (f32*)&rect, *(s32*)(p + 4), *(u32*)(p + 0x198));
            } else if (Player_CheckAreaByIndex(i, (f32*)&rect, *(s32*)(p + 4), lbl_80542288, 0) == 1) {
                if (!(fn_8022F478(i) && GetPlayerFormation(i) == 5)) {
                    if (*(s32*)(p + 0x248) != 5) {
                        Actor_PlaySound(p, 0x50032, 0);
                        SpawnParticleEffect(*(void**)(p + 4), p + 0xc, lbl_8054227C, 0x15b, 0, -2, 0, 0, 1);
                        SpawnParticleEffect(*(void**)(p + 4), p + 0xc, lbl_8054227C, 0x15c, -1, 0, 0, 0, 1);
                    }
                    fn_801BACE8(p, 0);
                }
                ltzrTouch(p, i);
            }
        }
        if (*(s32*)(p + 0x248) == 5) {
            ltzrResetBox(p);
        }
        break;
    }
    }
    if (*(s32*)(p + 0x248) == 1) {
        ltzrBlink((f32*)(p + 0x2b4), (u8*)(p + 0x2b1), 1.2f, 1.0f, 0.03f);
    } else if (1.0f != *(f32*)(p + 0x2b4)) {
        *(f32*)(p + 0x2b4) = 1.0f;
    }
    switch (*(s32*)(p + 0x248)) {
    case 0:
        ltzrResetBox(p);
        ((Ltzr*)p)->v40();
        if (*(s32*)(p + 0x24c) >= *(s32*)(p + 0x250) && Actor_FindPlayerInRange(p, p + 0xc, lbl_805422A0) >= 0) {
            fn_801BACE8(p, 1);
        }
        break;
    case 1:
        Actor_PlaySound(p, 0x50081, 0);
        ltzrResetBox(p);
        ((Ltzr*)p)->v40();
        if (lbl_805422A4 != *(f32*)(p + 0x54)) {
            ApproachByStep((f32*)(p + 0x54), lbl_805422A4, lbl_805422A8);
            *(f32*)(p + 0x58) = *(f32*)(p + 0x54);
            *(f32*)(p + 0x5c) = *(f32*)(p + 0x54);
        } else if (*(s32*)(p + 0x24c) >= *(s32*)(p + 0x250) && AnmSeqCtrl_IsEndPass(p + 0x270)) {
            fn_801BACE8(p, 2);
            ((Ltzr*)p)->v42();
        }
        break;
    case 2:
        if (*(s32*)(p + 0x24c) > 1 && AnmSeqCtrl_IsEndStop(p + 0x270)) {
            fn_801BACE8(p, 3);
        }
        break;
    case 3:
        if (*(s32*)(p + 0x24c) >= *(s32*)(p + 0x250) && AnmSeqCtrl_IsEndPass(p + 0x270)) {
            fn_801BACE8(p, 5);
        }
        break;
    case 5:
        ltzrResetBox(p);
        for (s32 i = 0; i < 4; i++) {
            ltzrTouch(p, i);
        }
        if (*(s32*)(p + 0x24c) > 1 && AnmSeqCtrl_IsEndStop(p + 0x270)) {
            fn_801BACE8(p, 0);
        }
        break;
    }
    ((Ltzr*)p)->v41();
}
#pragma opt_strength_reduction reset
extern "C" s32 fn_80340650(void) { return 0; }
extern "C" s32 fn_80340658(void) { return 0; }
extern "C" s32 fn_80340660(void) { return 0; }

extern "C" void fn_80340668(void* this_) {
 f32 b;
 f32 a=lbl_80542268;
 b=lbl_805422AC;
 u8 hit=0;
 u8* flags=(u8*)this_;
 for(s32 i=0;i<4;i++) {
  if(flags[0x2ac+i]!=0) {
   f32 v[3];v[0]=a;v[1]=a;v[2]=b;
   Player_RequestKnockback(i,v);
   hit=1;
  }
 }
 if(hit==1) {
  Actor_PlaySound(this_,0x50082,0);
  ((Ltzr*)this_)->v39();
 }
}

extern "C" u8 fn_80340734(void* this_) {
    char* p = (char*)this_;
    u8 found = 0;
    if (*(s32*)(p + 0x90) & 1) {
        for (s32 i = 0; i < 4; i++) {
            if (fn_80233E40(i)) {
                f32 dx = *(f32*)(p + 0xc) - GetPlayerPosition(i)[0];
                f32 dy = *(f32*)(p + 0x10) - GetPlayerPosition(i)[1];
                if (dx * dx + dy * dy < lbl_805422B0) {
                    f32 angle = JMath::atanTable_.atan2_(dx, dy);
                    u16 ang = (u16)(s32)(angle * lbl_8054228C);
                    f32 v[3];
                    v[1] = JMath::sincosTable_.cosShort(ang + 0x3000);
                    v[0] = JMath::sincosTable_.sinShort(ang + 0x3000);
                    v[2] = lbl_80542268;
                    Player_AddDisplacement(i, v);
                    found = 1;
                }
            }
        }
        if (found) {
            if (*(void**)(p + 0x2b8) == 0) {
                *(void**)(p + 0x2b8) = SpawnParticleEffect(*(void**)(p + 4), p + 0xc, lbl_805422B4, 0x553, -1, -2, 0, 0, 1);
            }
        } else {
            char* obj = *(char**)(p + 0x2b8);
            if (obj != 0) {
                *(u32*)(obj + 0xf4) |= 1;
                *(s32*)(obj + 0x24) = 1;
                *(void**)(p + 0x2b8) = 0;
            }
        }
    }
    return found;
}

extern "C" u8 Actor_GetOverlappingPlayerMask(void*, s32);
extern "C" void fn_8022DC3C(s32);
extern "C" void Player_ApplyPlatformMove(s32, const JGeometry::TVec3<f32>&);
extern const f32 lbl_80542290;
extern const f32 lbl_80542294;
static inline u8 ltzrTouches(char* p, s32 i) {
    s32 room;
    room = *(s32*)(p + 4);
    s32 current = GetPlayerRoom(i);
    if (current != room) {
        return 0;
    }
    for (s32 j = 0; j < 8; j++) {
        f32 maxy;
        f32 maxx;
        f32 miny;
        f32 minx;
        f32 x;
        f32 y;
        JGeometry::TVec3<f32> pt;
        Players_GetCollisionProbePosition(i, j, (f32*)&pt);
        pt.sub(*(JGeometry::TVec3<f32>*)(p + 0xc));
        pt.z = lbl_80542268;
        f32 ang = JMath::atanTable_.atan2_(pt.y, pt.x);
        s32 a = (s32)(ang * lbl_8054228C);
        f32 len = ltzrSqrt(pt.x * pt.x + pt.y * pt.y);
        pt.z = lbl_80542268;
        y = len * JMath::sincosTable_.mTable[(u32)(u16)a >> 5].first;
        x = len * JMath::sincosTable_.mTable[(u32)(u16)a >> 5].second;
        pt.y = y;
        pt.x = x;
        minx = *(f32*)(p + 0x60);
        miny = *(f32*)(p + 0x64);
        maxx = *(f32*)(p + 0x68);
        maxy = *(f32*)(p + 0x6c);
        u8 inside = 0;
        if (x >= minx && y >= miny && x < maxx && y < maxy) {
            inside = 1;
        }
        if (inside) {
            Players_MarkPlatformContact(i);
            return 1;
        }
    }
    return 0;
}

// LTZR: bobs once (a sine wobble of its height) whenever a player steps on or off it,
// carries the players standing on it with its movement, and remembers who stands on it.
extern "C" void Ltzr_UpdatePlayerContact(char* p) {
    if (*(u8*)(p + 0x2b0)) {
        *(u16*)(p + 0x2b2) += 0x800;
        *(f32*)(p + 0x10) = *(f32*)(p + 0x28) + JMath::sincosTable_.mTable[(u32)(*(u16*)(p + 0x2b2) & 0xffe0) >> 5].first;
        if (*(u16*)(p + 0x2b2) == 0) *(u8*)(p + 0x2b0) = 0;
    }
    for (s32 player = 0; player < 4; player++) {
        u8 onTop = ltzrTouches(p, player);
        if (fn_80233E40(player)) {
            if ((Actor_GetOverlappingPlayerMask(p, -1) & (1 << player)) && (*(u32*)(p + 0x90) & 1)) {
                fn_8022DC3C(player);
            }
        } else {
            if (onTop && *(f32*)(p + 0x14) <= lbl_80542268) {
                Player_ApplyPlatformMove(player, *(JGeometry::TVec3<f32>*)(p + 0xc) - *(JGeometry::TVec3<f32>*)(p + 0x18));
            }
            if (GetPlayerPosition(player)[2] > *(f32*)(p + 0x14)) onTop = 0;
            if (onTop != *(u8*)(p + 0x2ac + player)) {
                SpawnParticleEffect(*(void**)(p + 4), p + 0xc, lbl_8054229C, 0x54e, -1, -2, 0, 0, 1);
                *(u8*)(p + 0x2b0) = 1;
            }
            *(u8*)(p + 0x2ac + player) = onTop;
        }
    }
}

extern "C" void fn_80340BC8(char* p) {
    p[0x2ac] = 0;
    p[0x2ad] = 0;
    p[0x2ae] = 0;
    p[0x2af] = 0;
    *(s16*)(p + 0x2b2) = 0;
    p[0x2b0] = 0;
    *(f32*)(p + 0x10) = *(f32*)(p + 0x28);
}

extern "C" void fn_80340BF0(char* p) {
    fn_801BB1AC(p);
    *(f32*)(p + 0xc) -= lbl_80542288;
    *(f32*)(p + 0x24) -= lbl_80542288;
    *(f32*)(p + 0x10) -= lbl_80542288;
    *(f32*)(p + 0x28) -= lbl_80542288;
    *(f32*)(p + 0x2b4) = lbl_8054227C;
    p[0x2b1] = 1;
}

extern "C" void* fn_80340C60(void* this_) {
    fn_801BB3B0(this_);
    *(void**)this_ = lbl_804AC3E0;
    *(s32*)((char*)this_ + 0x2b8) = 0;
    return this_;
}

#include "JSystem/JAudio/JASFakeMatchFSA.h"
