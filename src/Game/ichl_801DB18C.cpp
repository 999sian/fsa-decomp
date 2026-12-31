// Game TU 801DB18C-801DC264 (ICHL). Function bodies adapted from EverydaySimpleDev/FSA-Decomp (CC0).
// Only functions that re-verify byte-exact are included; the rest remain asm.
#include "types.h"

extern "C" void fn_801CE0A4(void* this_);
extern "C" void UpdateEmitterPosition(s32 handle, void* posPtr, s32 a, s32 b, s32 c);
extern "C" void fn_801CE4BC(void* this_);
extern "C" void Actor_PlaySound(void* target, u32 effectId, s32 flag);
extern "C" void __dt__5ActorFv(void* this_, int flag);
extern "C" void __dl__FPv(void* this_);
extern "C" void ReleaseEmitter(void* handle);
extern "C" void* LinkMgr_Get(void);
extern "C" void fn_801DAEAC(void* singleton, s32 id);
extern void* lbl_804A4EE8[];
extern void* lbl_804A4808[];
extern void* lbl_8049CC34[];

struct IchlDrawKey {
    s32 a, b;
    IchlDrawKey() { a = -1; b = -1; }
};
struct IchlDrawParam {
    u8 map[16];      // 0x00
    IchlDrawKey key; // 0x10
    void* c;         // 0x18
    u8 palette;      // 0x1c
    u8 color;        // 0x1d
    u8 f1e, f1f, f20, f21, f22, f23, f24, f25, f26;
    s32 blend;       // 0x28
    u8 f2c, f2d, f2e;
    s32 g;           // 0x30
    s32 h;           // 0x34
    s32 i;           // 0x38

    IchlDrawParam() {
        for (u8 n = 0; n < 16; n++) {
            map[n] = n;
        }
        key.a = -1;
        key.b = 0;
        c = 0;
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
struct IchlVec2 {
    f32 x, y;
};
struct IchlVec3 {
    f32 x, y, z;
};
extern const char lbl_80469AA4[];
extern const f32 lbl_8053F2E0;
extern const f32 lbl_8053F2E4;
extern const f32 lbl_8053F2E8;
extern const f32 lbl_8053F2EC;
extern const f32 lbl_8053F2F0;
extern "C" void Actor_DrawSobSprite(void* this_, const char* name, s32 id, IchlDrawParam* param, s32 a, s32 b, s32 c, f32 s0, f32 s1);
extern "C" u8 Actor_GetOverlappingPlayerMask(void* this_, s32 id);
extern "C" void Actor_GetHitBoxCenter(void* this_, IchlVec2* out);
extern "C" u8 Actor_NeedsGbaToTvPos(void* this_, s32 i);
extern "C" void Area_GbaToTvPos(IchlVec3* in, IchlVec3* out);
extern "C" void HitPlayerGroup(s32 i, s32 room, IchlVec2* pos, s32 flag);
struct IchlSinCos {
    f32 s, c;
};
#include "JSystem/JMath/JMath.h"
static inline void ichlScale(IchlVec2* v, f32 s) {
    v->x *= s;
    v->y *= s;
}
static inline void ichlSet2(IchlVec2* v, f32 x, f32 y) {
    v->x = x;
    v->y = y;
}
static inline void ichlSet(IchlVec3* v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

extern "C" void fn_801DB18C(char* p) {
    IchlDrawParam param;
    param.palette = 1;
    param.color = 0;
    Actor_DrawSobSprite(p, lbl_80469AA4, *(s32*)(p + 0x280) + 0xe3, &param, -1, 0, 0, lbl_8053F2E0, lbl_8053F2E0);
}

extern "C" u8 fn_801DB2C8(char* p) {
    u8 r = 0;
    if (*(f32*)(p + 0x68) - *(f32*)(p + 0x60) > lbl_8053F2E4 &&
        *(f32*)(p + 0x6c) - *(f32*)(p + 0x64) > lbl_8053F2E4) {
        r = Actor_GetOverlappingPlayerMask(p, -1);
        if (r) {
            IchlVec2 v;
            IchlVec2 o;
            Actor_GetHitBoxCenter(p, &v);
            for (s32 i = 0; i < 4; i++) {
                if (r & (1 << i)) {
                    if (Actor_NeedsGbaToTvPos(p, i)) {
                        IchlVec3 b;
                        IchlVec3 a;
                        a.x = v.x;
                        a.y = v.y;
                        a.z = lbl_8053F2E4;
                        Area_GbaToTvPos(&a, &b);
                        o.x = b.x;
                        o.y = b.y;
                    } else {
                        o.x = v.x;
                        o.y = v.y;
                    }
                    HitPlayerGroup(i, *(s32*)(p + 0x114), &o, 1);
                }
            }
        }
    }
    return r;
}

#pragma opt_propagation off
extern "C" void fn_801DB3F0(char* p) {
    if (lbl_8053F2E4 != *(f32*)(p + 0x2b4)) {
        if (*(s32*)(p + 0x248) == 0) {
            *(f32*)(p + 0x2b4) *= lbl_8053F2E8;
        } else {
            *(f32*)(p + 0x2b4) *= lbl_8053F2EC;
        }
        if (__fabs(*(f32*)(p + 0x2b4)) < lbl_8053F2F0) {
            *(f32*)(p + 0x2b4) = lbl_8053F2E4;
        }
    }
    if (lbl_8053F2E4 != *(f32*)(p + 0x2b8)) {
        if (*(s32*)(p + 0x248) == 0) {
            *(f32*)(p + 0x2b8) *= lbl_8053F2E8;
        } else {
            *(f32*)(p + 0x2b8) *= lbl_8053F2EC;
        }
        if (__fabs(*(f32*)(p + 0x2b8)) < lbl_8053F2F0) {
            *(f32*)(p + 0x2b8) = lbl_8053F2E4;
        }
    }
    if (*(s32*)(p + 0x248) == 0) {
        ichlSet((IchlVec3*)(p + 0x3c), *(f32*)(p + 0x2b4), *(f32*)(p + 0x2b8), lbl_8053F2E4);
    } else {
        f32 r;
        f32 by;
        f32 c;
        f32 sx;
        f32 sy;
        s16 ang = *(s16*)(p + 0x2dc);
        r = *(f32*)(p + 0x2d4);
        sx = JMath::sincosTable_.mTable[(u16)ang >> 5].first;
        sx *= r;
        by = *(f32*)(p + 0x2c0);
        c = JMath::sincosTable_.mTable[(u16)ang >> 5].second;
        sy = c * r;
        ichlSet((IchlVec3*)(p + 0x3c), (*(f32*)(p + 0x2bc) + sx) - *(f32*)(p + 0xc), (by + sy) - *(f32*)(p + 0x10), lbl_8053F2E4);
    }
}
#pragma opt_propagation reset
extern "C" void fn_801DB51C(void* this_) {
    fn_801CE0A4(this_);
    UpdateEmitterPosition(*(s32*)((char*)this_ + 0x2e4), (char*)this_ + 0xc, 1, 0, 1);
}

extern "C" void fn_801DB560(void* this_) {
    char* p = (char*)this_;
    s32 before = *(s32*)(p + 0x280);
    fn_801CE4BC(this_);
    if (before == 8) {
        if (*(s32*)(p + 0x280) == 7) {
            Actor_PlaySound(this_, 0x4005b, 0);
        }
    }
}

extern "C" void* fn_801DBEF4(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        char* p = (char*)this_;
        *(void**)p = lbl_804A4EE8;
        ReleaseEmitter(*(void**)(p + 0x2e4));
        *(s32*)(p + 0x2e4) = 0;
        if (*(s32*)(p + 0x16c) == -1) {
            void* singleton = LinkMgr_Get();
            fn_801DAEAC(singleton, *(s32*)(p + 0x198));
        }
        if (this_ != 0) {
            *(void**)p = lbl_804A4808;
            if (p + 0x270 != 0) {
                if (p + 0x294 != 0) {
                    *(void**)(p + 0x294) = lbl_8049CC34;
                }
            }
            __dt__5ActorFv(this_, 0);
        }
        if (freeFlag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

extern const f32 lbl_8053F33C;
extern const f32 lbl_8053F2F4;
extern const f32 lbl_8053F2F8;
extern "C" void Ichl_StartCircling(char* p);
extern "C" s32 Actor_FindPlayerInRange(void* this_, void* pos, f32 r);
extern "C" void fn_801D0F40(void* this_);
extern "C" void ApproachByStep(f32* v, f32 target, f32 step);
extern "C" void ApproachAngleS16(s16* v, s32 target, s32 step);
extern "C" void Ichl_UpdateOrbit(char* p);

extern "C" void fn_801DB950(char* p, s32 state);

extern "C" void fn_801DB5C0(char* p) {
    switch (*(s32*)(p + 0x248)) {
    case 0:
        if (*(s32*)(p + 0x24c) >= *(s32*)(p + 0x250)) {
            fn_801DB950(p, 1);
        }
        break;
    case 1: {
        ApproachByStep((f32*)(p + 0x2d4), *(f32*)(p + 0x2d8), lbl_8053F2E0);
        ApproachByStep((f32*)(p + 0x2e0), lbl_8053F2F4, lbl_8053F2F8);
        if (*(s16*)(p + 0x2de) != 0x200) {
            s32 step = 0x20;
            if (*(s16*)(p + 0x2de) > 0x200) {
                step = 0x800;
            }
            ApproachAngleS16((s16*)(p + 0x2de), 0x200, step);
        }
        s32 r = Actor_FindPlayerInRange(p, p + 0x2bc, *(f32*)(p + 0x2b0));
        if (r == -1) {
            *(s32*)(p + 0x2a8) = -1;
            *(s32*)(p + 0x2ac) = 0;
        } else {
            (*(u32*)(p + 0x2ac))++;
            if (*(s32*)(p + 0x2a8) != r && *(u32*)(p + 0x2ac) >= 0x5a) {
                *(s32*)(p + 0x2a8) = r;
                *(s32*)(p + 0x2ac) = 0;
            }
        }
        Ichl_UpdateOrbit(p);
        break;
    }
    }
}

extern "C" void fn_801DB950(char* p, s32 state) {
    switch (state) {
    case 1:
        *(s32*)(p + 0x250) = -1;
        *(f32*)(p + 0x2a0) = lbl_8053F2E0;
        *(s32*)(p + 0x2ac) = 0;
        Ichl_StartCircling(p);
        *(s32*)(p + 0x2a8) = Actor_FindPlayerInRange(p, p + 0x2bc, *(f32*)(p + 0x2b0));
        break;
    }
    *(s32*)(p + 0x24c) = 0;
    *(s32*)(p + 0x248) = state;
}

extern "C" char* fn_801DBFB0(char* p) {
    fn_801D0F40(p);
    *(void**)p = lbl_804A4EE8;
    *(s32*)(p + 0x2a8) = -1;
    *(s32*)(p + 0x2ac) = 0;
    *(f32*)(p + 0x2b0) = lbl_8053F2E4;
    *(f32*)(p + 0x2b4) = lbl_8053F2E4;
    *(f32*)(p + 0x2b8) = lbl_8053F2E4;
    *(f32*)(p + 0x2bc) = lbl_8053F2E4;
    *(f32*)(p + 0x2c0) = lbl_8053F2E4;
    *(f32*)(p + 0x2c4) = lbl_8053F2E4;
    *(f32*)(p + 0x2c8) = lbl_8053F2E4;
    *(f32*)(p + 0x2cc) = lbl_8053F2E4;
    *(f32*)(p + 0x2d0) = lbl_8053F2E4;
    *(f32*)(p + 0x2d4) = lbl_8053F33C;
    *(f32*)(p + 0x2d8) = lbl_8053F33C;
    *(s16*)(p + 0x2dc) = 0;
    *(s16*)(p + 0x2de) = 0;
    *(f32*)(p + 0x2e0) = lbl_8053F2E4;
    *(s32*)(p + 0x2e4) = 0;
    return p;
}

extern const f32 lbl_8053F328;
extern const f32 lbl_8053F32C;
extern const f32 lbl_8053F330;
extern const f32 lbl_8053F300;
extern const f32 lbl_8053F334;
extern const f32 lbl_8053F338;
extern char lbl_8053A148[8];
extern "C" void ItemBase_Init(void* this_);
extern "C" s32 RandomInt(s32 n);
extern "C" void fn_801D1D60(void* this_);
extern "C" s32 SpawnParticleEffect(s32 room, void* pos, f32 scale, s32 id, s32 a, s32 b, s32 c, s32 d, s32 e);
extern "C" void fn_801DAF14(void* singleton, s32 id);
extern "C" void AnmSeqCtrl_SetSequenceTable(void*, const char*, int);
extern "C" void AnmSeqCtrl_SetSeq(void*, int, int, int);

extern "C" void fn_801DBCEC(char* p) {
    ItemBase_Init(p);
    *(f32*)(p + 0x60) = lbl_8053F328;
    *(f32*)(p + 0x64) = lbl_8053F32C;
    *(f32*)(p + 0x68) = lbl_8053F330;
    *(f32*)(p + 0x6c) = lbl_8053F330;
    *(f32*)(p + 0x80) = lbl_8053F2E0;
    *(f32*)(p + 0x84) = lbl_8053F2E0;
    *(f32*)(p + 0x88) = lbl_8053F300;
    *(f32*)(p + 0x8c) = lbl_8053F300;
    *(s32*)(p + 0xb0) = 0x10101;
    *(s32*)(p + 0x98) = 2;
    *(u32*)(p + 0x230) |= 0x20;
    *(s32*)(p + 0x114) = 2;
    *(u8*)(p + 0x194) = 1;
    if (*(s32*)(p + 0x16c) == -1) {
        s16 ang = RandomInt(0x3800);
        if (RandomInt(2) == 0) {
            ang = -ang;
        }
        s32 n = RandomInt(0x3c) + 1;
        ichlSet2((IchlVec2*)(p + 0x2b4), lbl_8053F2E4, lbl_8053F334 * n);
        s16 a = -ang;
        f32 x = *(f32*)(p + 0x2b4);
        *(f32*)(p + 0x2b4) = x * JMath::sincosTable_.mTable[(u16)a >> 5].second - *(f32*)(p + 0x2b8) * JMath::sincosTable_.mTable[(u16)a >> 5].first;
        *(f32*)(p + 0x2b8) = x * JMath::sincosTable_.mTable[(u16)a >> 5].first + *(f32*)(p + 0x2b8) * JMath::sincosTable_.mTable[(u16)a >> 5].second;
    }
    *(s32*)(p + 0x248) = 0;
    *(s32*)(p + 0x24c) = 0;
    if (*(s32*)(p + 0x16c) == -1) {
        *(s32*)(p + 0x250) = RandomInt(1) + 1;
    } else {
        *(s32*)(p + 0x250) = RandomInt(0x3d) + 0x1e;
    }
    *(f32*)(p + 0x254) = lbl_8053F2E4;
    *(f32*)(p + 0x258) = lbl_8053F2E4;
    AnmSeqCtrl_SetSequenceTable(p + 0x270, lbl_8053A148, 1);
    AnmSeqCtrl_SetSeq(p + 0x270, 0, 2, 0);
    *(f32*)(p + 0x2a0) = lbl_8053F338;
    fn_801D1D60(p + 0x270);
    *(s32*)(p + 0x2e4) = SpawnParticleEffect(*(s32*)(p + 0x4), p + 0xc, lbl_8053F2E0, 0x258, 1, 0, 0, 0, 1);
    if (*(s32*)(p + 0x16c) == -1) {
        fn_801DAF14(LinkMgr_Get(), *(s32*)(p + 0x198));
    }
}

#include "JSystem/JGeometry/Vec.h"
typedef JGeometry::TVec2<f32> IchlV2;
extern "C" u8 LinkMgr_GetLeaderPos(void* singleton, void* out);
extern const f32 lbl_8053F300;

static inline void ichlSub(IchlV2& out, const IchlV2& a, const IchlV2& b) {
    out.x = a.x - b.x;
    out.y = a.y - b.y;
}

#pragma opt_propagation off
// Move the orbit center toward the anchor or player at a capped speed and advance the angle.
extern "C" void Ichl_UpdateOrbit(char* ichl) {
    IchlV2& drift = *(IchlV2*)(ichl + 0x2b4);
    IchlV2& center = *(IchlV2*)(ichl + 0x2bc);
    IchlV2& anchor = *(IchlV2*)(ichl + 0x2c4);
    IchlV2& leaderOffset = *(IchlV2*)(ichl + 0x2cc);
    f32 targetX;
    f32 targetY;
    if (*(s32*)(ichl + 0x16c) == -1) {
        IchlV2 leaderPos;
        if (LinkMgr_GetLeaderPos(LinkMgr_Get(), &leaderPos)) {
            anchor.x = leaderPos.x;
            anchor.y = leaderPos.y;
            anchor.x += leaderOffset.x;
            anchor.y += leaderOffset.y;
        }
    }
    if (*(s32*)(ichl + 0x2a8) == -1) {
        targetX = anchor.x;
        targetY = anchor.y;
        targetX += drift.x;
        targetY += drift.y;
    } else {
        IchlV2 playerPos = *(IchlV2*)(ichl + *(s32*)(ichl + 0x2a8) * 0xc + 0x1ac);
        IchlV2 radial;
        radial.x = center.x - playerPos.x;
        radial.y = center.y - playerPos.y;
        if (radial.squared() <= JGeometry::TUtilf::epsilon()) {
            radial.x = 0.0f;
            radial.y = -1.0f;
        } else {
            radial.normalize();
        }
        radial.scale(*(f32*)(ichl + 0x2d4));
        targetX = playerPos.x + radial.x;
        targetY = playerPos.y + radial.y;
        targetX += drift.x;
        targetY += drift.y;
    }
    f32 dx;
    f32 dy;
    dx = center.x;
    dy = center.y;
    IchlV2 movement;
    dx = targetX - dx;
    dy = targetY - dy;
    movement.x = dx;
    movement.y = dy;
    if (!(movement.squared() <= JGeometry::TUtilf::epsilon())) {
        f32 step = *(f32*)(ichl + 0x2e0);
        f32 distance = movement.length();
        if (distance < step) {
            step = distance;
        }
        movement.normalize();
        movement.scale(step);
        center.x += movement.x;
        center.y += movement.y;
    }
    if (*(u32*)(ichl + 0x230) & 0x2000) {
        *(s16*)(ichl + 0x2dc) -= *(s16*)(ichl + 0x2de);
    } else {
        *(s16*)(ichl + 0x2dc) += *(s16*)(ichl + 0x2de);
    }
}
#pragma opt_propagation reset
extern const f32 lbl_8053F308;
extern const f32 lbl_8053F30C;
extern const f32 lbl_8053F310;
extern const f32 lbl_8053F314;
extern const f32 lbl_8053F318;
extern const f32 lbl_8053F31C;

#pragma fp_contract off
static inline f32 ichlSq(const IchlV2& v) {
    return v.x * v.x + v.y * v.y;
}
static inline f32 ichlLen(const IchlV2& v) {
    f32 sq = ichlSq(v);
    if (sq <= 0.0f) return sq;
    f32 inv = __frsqrte(sq);
    f32 refined = (0.5f * inv) * __fnmsubs(sq, inv * inv, 3.0f);
    return sq * refined;
}
static inline bool ichlIsZero(const IchlV2& v) {
    return v.squared() <= JGeometry::TUtilf::epsilon();
}

extern const f32 lbl_8053F2FC;
extern int __float_epsilon[];
#pragma opt_lifetimes off
#pragma opt_propagation on
// ICHL: picks a new circling path. Chooses a random turn direction (flag 0x2000), target
// radius and start angle; a free-roaming one (no owner at 0x16c) instead aims its orbit along
// its drift vector, then the orbit centre is set relative to the linked actor and a random
// search radius is chosen.
extern "C" void Ichl_StartCircling(char* p) {
    if (RandomInt(2) == 0) {
        *(u32*)(p + 0x230) &= ~0x2000;
    } else {
        *(u32*)(p + 0x230) |= 0x2000;
    }
    *(f32*)(p + 0x2d8) = RandomInt(0x1f) + 0x1e;
    *(s16*)(p + 0x2de) = 0;
    *(s16*)(p + 0x2dc) = RandomInt(0x10000);
    if (*(s32*)(p + 0x16c) == -1) {
        const IchlV2& drift = *(IchlV2*)(p + 0x2b4);
        if (ichlIsZero(drift) == false) {
            f32 dirX, dirY;
            if (drift.x < lbl_8053F2E4) {
                // rotate the drift by 270 degrees
                f32 c = JMath::sincosTable_.mTable[0x600].second;
                f32 s = JMath::sincosTable_.mTable[0x600].first;
                dirX = __fmsubs(drift.x, c, drift.y * s);
                dirY = __fmadds(drift.x, s, drift.y * c);
                *(u32*)(p + 0x230) |= 0x2000;
            } else {
                // rotate the drift by 90 degrees
                f32 c = JMath::sincosTable_.mTable[0x200].second;
                f32 s = JMath::sincosTable_.mTable[0x200].first;
                dirX = __fmsubs(drift.x, c, drift.y * s);
                dirY = __fmadds(drift.x, s, drift.y * c);
                *(u32*)(p + 0x230) &= ~0x2000;
            }
            if (RandomInt(2) == 0) {
                *(u32*)(p + 0x230) ^= 0x2000;
                dirX = -dirX;
                dirY = -dirY;
            }
            f32 angle = JMAAtan2Radian(dirX, dirY);
            angle *= lbl_8053F308;
            *(s16*)(p + 0x2dc) = angle;
            *(s16*)(p + 0x2de) = lbl_8053F30C * (lbl_8053F310 * ichlLen(*(IchlV2*)(p + 0x2b4)));
        }
    }
    s16 orbitAngle = *(s16*)(p + 0x2dc);
    f32 offsetX = JMath::sincosTable_.mTable[(u16)orbitAngle >> 5].first;
    f32 radius = *(f32*)(p + 0x2d4);
    f32 offsetY = JMath::sincosTable_.mTable[(u16)orbitAngle >> 5].second;
    offsetX = -offsetX;
    offsetY = -offsetY;
    offsetX *= radius;
    offsetY *= radius;
    *(f32*)(p + 0x2bc) = *(f32*)(p + 0xc);
    *(f32*)(p + 0x2c0) = *(f32*)(p + 0x10);
    *(f32*)(p + 0x2bc) += offsetX;
    *(f32*)(p + 0x2c0) += offsetY;
    *(f32*)(p + 0x2c4) = *(f32*)(p + 0x2bc);
    *(f32*)(p + 0x2c8) = *(f32*)(p + 0x2c0);
    if (*(s32*)(p + 0x16c) == -1) {
        IchlVec3 leaderPos;
        if (LinkMgr_GetLeaderPos(LinkMgr_Get(), &leaderPos)) {
            *(f32*)(p + 0x2cc) = *(f32*)(p + 0x2c4);
            *(f32*)(p + 0x2d0) = *(f32*)(p + 0x2c8);
            *(f32*)(p + 0x2cc) -= leaderPos.x;
            *(f32*)(p + 0x2d0) -= leaderPos.y;
        }
        switch (RandomInt(3)) {
        case 0:
            *(f32*)(p + 0x2b0) = lbl_8053F314;
            break;
        case 1:
            *(f32*)(p + 0x2b0) = lbl_8053F318;
            break;
        default:
            *(f32*)(p + 0x2b0) = lbl_8053F31C;
            break;
        }
    } else {
        *(f32*)(p + 0x2b0) = lbl_8053F2E4;
    }
}

// Initialize the nine shared JAS memory pools and register their destructors.
#include "JSystem/JAudio/JASFakeMatchFSA.h"
#include "sdk/stl/math.h"
