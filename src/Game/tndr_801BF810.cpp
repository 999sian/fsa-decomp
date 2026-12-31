// Game TU 801BF810-801C0D70 (TNDR). Function bodies adapted from EverydaySimpleDev/FSA-Decomp (CC0).
// Only functions that re-verify byte-exact are included; the rest remain asm.
#include "types.h"
#include "Game/Tndr.h"
#include "float.h"
#define JGEOMETRY_VEC2_EXPLICIT_COPY
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JMath/JMath.h"

extern "C" void __dt__5ActorFv(void* this_, int flag);
extern "C" void __dl__FPv(void* this_);
extern void* lbl_804A4230[];
extern void* lbl_804A4808[];
extern void* lbl_8049CC34[];
extern "C" void Actor_DrawSprite(void* this_, void* table, u32 id, void* data, f32 f1, f32 f2, s32 mode);
extern void* lbl_80469400[];
extern "C" const f32 lbl_8053ED30;

extern "C" void* fn_801BF810(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        char* p = (char*)this_;
        *(void**)p = lbl_804A4230;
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

extern "C" void fn_801BF8A0(void* this_) {
    u8 buf[0x48];

    *(s32*)(buf + 0x10) = -1;
    *(s32*)(buf + 0x14) = -1;

    for (u8 i = 0; i < 16; i++) {
        buf[i] = i;
    }

    *(s32*)(buf + 0x10) = -1;
    *(s32*)(buf + 0x14) = 0;
    *(s32*)(buf + 0x18) = 0;
    buf[0x1c] = 0;
    buf[0x1d] = 0;
    buf[0x1e] = 0;
    buf[0x1f] = 1;
    buf[0x20] = 1;
    buf[0x21] = 0;
    buf[0x22] = 0;
    buf[0x23] = 0;
    buf[0x24] = 0;
    buf[0x25] = 0;
    buf[0x26] = 1;
    *(s32*)(buf + 0x28) = 3;
    buf[0x2c] = 1;
    buf[0x2d] = 0;
    buf[0x2e] = 0;
    *(s32*)(buf + 0x30) = -1;
    *(s32*)(buf + 0x34) = 0;
    *(s32*)(buf + 0x38) = 2;

    if (*(u32*)((char*)this_ + 0x230) & 0x4000) {
        buf[0x10] = 0;
        buf[0x11] = 0;
        buf[0x12] = 0;
        buf[0x13] = 0x9f;
    }

    Actor_DrawSprite(this_, lbl_80469400, *(u32*)((char*)this_ + 0x280) + 0x16e, buf, lbl_8053ED30, lbl_8053ED30, 7);
}

extern "C" s32 fn_801F2FAC(void* this_);
extern "C" const f32 lbl_8053ED34;

extern "C" s32 fn_801BF9EC(char* this_) {
    s32 r = 0;
    if (!(*(u32*)(this_ + 0x230) & 0x4000) &&
        *(f32*)(this_ + 0x68) - *(f32*)(this_ + 0x60) > lbl_8053ED34 &&
        *(f32*)(this_ + 0x6c) - *(f32*)(this_ + 0x64) > lbl_8053ED34) {
        r = fn_801F2FAC(this_);
    }
    return r;
}

extern "C" void fn_801CE4BC(void* this_);
extern "C" const f32 lbl_8053ED3C;

extern "C" void fn_801BFCB8(char* this_) {
    f32 f = lbl_8053ED30;
    switch (*(s32*)(this_ + 0x248)) {
    case 1:
    case 3:
    case 4:
        f = lbl_8053ED3C;
        break;
    }
    *(f32*)(this_ + 0x2a0) = f;
    fn_801CE4BC(this_);
}

extern "C" f32* GetPlayerPosition(s32 id);

extern "C" void fn_801BFC4C(char* this_) {
    *(f32*)(this_ + 0x2b8) = *(f32*)(this_ + 0xc);
    *(f32*)(this_ + 0x2bc) = *(f32*)(this_ + 0x10);
    if (*(s32*)(this_ + 0x2a8) >= 0) {
        f32* v = GetPlayerPosition(*(s32*)(this_ + 0x2a8));
        *(f32*)(this_ + 0x2c0) = v[0];
        *(f32*)(this_ + 0x2c4) = v[1];
    } else {
        *(f32*)(this_ + 0x2c0) = *(f32*)(this_ + 0x24);
        *(f32*)(this_ + 0x2c4) = *(f32*)(this_ + 0x28);
    }
}

extern "C" void* fn_801D0F40(void* this_);

extern "C" void* fn_801C0AD8(char* this_) {
    fn_801D0F40(this_);
    *(void**)this_ = lbl_804A4230;
    *(s32*)(this_ + 0x2a8) = -1;
    *(f32*)(this_ + 0x2ac) = lbl_8053ED34;
    *(s16*)(this_ + 0x2b0) = 0;
    *(s16*)(this_ + 0x2b2) = 0;
    *(u8*)(this_ + 0x2b4) = 0;
    *(f32*)(this_ + 0x2b8) = lbl_8053ED34;
    *(f32*)(this_ + 0x2bc) = lbl_8053ED34;
    *(f32*)(this_ + 0x2c0) = lbl_8053ED34;
    *(f32*)(this_ + 0x2c4) = lbl_8053ED34;
    *(f32*)(this_ + 0x2c8) = lbl_8053ED34;
    *(f32*)(this_ + 0x2cc) = lbl_8053ED34;
    return this_;
}

struct TndrG { u8 pad[0x131df]; u8 arr[4]; };
extern "C" TndrG* GetAreaManager(void);
extern "C" s32 fn_801CEA60(void* this_);
extern "C" s32 fn_801CE9F8(void* this_);
extern "C" const f32 lbl_8053ED38;

extern "C" s32 fn_801BFA50(char* this_) {
    s32 r = 0;
    if (!(*(u32*)(this_ + 0x230) & 0x4000)) {
        s32 id = *(s32*)(this_ + 0x4);
        TndrG* g = GetAreaManager(); if (g->arr[id] == 0 && *(f32*)(this_ + 0x14) > lbl_8053ED38) {
            r = fn_801CEA60(this_);
        } else {
            r = fn_801CE9F8(this_);
        }
    }
    return r;
}

extern "C" void ItemBase_Init(void* this_);
extern "C" s32 RandomInt(s32 n);
extern "C" void AnmSeqCtrl_SetSequenceTable(void* obj, void* tbl, s32 n);
extern "C" void AnmSeqCtrl_SetSeq(void* obj, s32 a, s32 b, s32 c);
extern u8 lbl_8053A128[8];
extern const f32 lbl_8053ED80;
extern const f32 lbl_8053ED84;
extern const f32 lbl_8053ED88;
extern const f32 lbl_8053ED8C;
extern const f32 lbl_8053ED58;

extern "C" void fn_801C097C(char* this_) {
    ItemBase_Init(this_);
    u8 v = *(u32*)(this_ + 0x90);
    *(u8*)(this_ + 0x2b4) = (v > 4) ? v : 4;
    if (*(u32*)(this_ + 0x90) >> 31) {
        *(u32*)(this_ + 0x230) |= 0x4000;
    }
    *(f32*)(this_ + 0x80) = lbl_8053ED30;
    *(f32*)(this_ + 0x84) = lbl_8053ED30;
    *(f32*)(this_ + 0x88) = lbl_8053ED80;
    *(f32*)(this_ + 0x8c) = lbl_8053ED80;
    *(f32*)(this_ + 0x60) = lbl_8053ED84;
    *(f32*)(this_ + 0x64) = lbl_8053ED88;
    *(f32*)(this_ + 0x68) = lbl_8053ED8C;
    *(f32*)(this_ + 0x6c) = lbl_8053ED58;
    if (*(u32*)(this_ + 0x230) & 0x4000) {
        *(f32*)(this_ + 0x70) = lbl_8053ED30;
        *(f32*)(this_ + 0x74) = lbl_8053ED30;
        *(f32*)(this_ + 0x78) = lbl_8053ED80;
        *(f32*)(this_ + 0x7c) = lbl_8053ED80;
        *(u32*)(this_ + 0xb0) = 0;
    } else {
        *(f32*)(this_ + 0x70) = *(f32*)(this_ + 0x60);
        *(f32*)(this_ + 0x74) = *(f32*)(this_ + 0x64);
        *(f32*)(this_ + 0x78) = *(f32*)(this_ + 0x68);
        *(f32*)(this_ + 0x7c) = *(f32*)(this_ + 0x6c);
        *(u32*)(this_ + 0xb0) = 0x50202;
    }
    *(s32*)(this_ + 0x98) = 2;
    *(u32*)(this_ + 0x230) |= 0x20;
    *(u8*)(this_ + 0x194) = 1;
    *(f32*)(this_ + 0x14) = lbl_8053ED30;
    *(s32*)(this_ + 0x248) = 0;
    *(s32*)(this_ + 0x24c) = 0;
    *(s32*)(this_ + 0x250) = RandomInt(0x37) + 6;
    *(f32*)(this_ + 0x254) = lbl_8053ED34;
    *(f32*)(this_ + 0x258) = lbl_8053ED34;
    AnmSeqCtrl_SetSequenceTable(this_ + 0x270, lbl_8053A128, 2);
    AnmSeqCtrl_SetSeq(this_ + 0x270, 0, 0, 0);
}

extern "C" void fn_801D22A0(void* obj, s32 a, s32 b);
extern "C" void Actor_PlaySound(void* this_, u32 id, u32 c);
extern "C" s16 Actor_AngleToPlayerRecord(void* this_, s32 id);
extern const f32 lbl_8053ED68;

static inline void tndrSetRoute(char* this_) {
    *(f32*)(this_ + 0x2b8) = *(f32*)(this_ + 0xc);
    *(f32*)(this_ + 0x2bc) = *(f32*)(this_ + 0x10);
    if (*(s32*)(this_ + 0x2a8) >= 0) {
        f32* v = GetPlayerPosition(*(s32*)(this_ + 0x2a8));
        *(f32*)(this_ + 0x2c0) = v[0];
        *(f32*)(this_ + 0x2c4) = v[1];
    } else {
        *(f32*)(this_ + 0x2c0) = *(f32*)(this_ + 0x24);
        *(f32*)(this_ + 0x2c4) = *(f32*)(this_ + 0x28);
    }
}

extern "C" void fn_801C0438(char* this_, s32 st) {
    switch (st) {
    case 0:
        *(s32*)(this_ + 0x250) = RandomInt(0x37) + 6;
        *(s32*)(this_ + 0x2a8) = -1;
        AnmSeqCtrl_SetSeq(this_ + 0x270, 0, 0, 0);
        break;
    case 1:
        fn_801D22A0(this_ + 0x270, 1, 2);
        if (*(s32*)(this_ + 0x248) != 6) {
            Actor_PlaySound(this_, 0x400aa, 0);
        }
        break;
    case 2:
        if (*(u32*)(this_ + 0x230) & 0x4000) {
            *(s32*)(this_ + 0x250) = RandomInt(0x1a5) + 0xb4;
        } else {
            *(s32*)(this_ + 0x250) = RandomInt(0xb5) + 0x78;
        }
        fn_801D22A0(this_ + 0x270, 1, 2);
        tndrSetRoute(this_);
        break;
    case 3:
        fn_801D22A0(this_ + 0x270, 1, 2);
        *(f32*)(this_ + 0x258) = lbl_8053ED34;
        *(f32*)(this_ + 0x254) = lbl_8053ED34;
        break;
    case 4:
        fn_801D22A0(this_ + 0x270, 1, 2);
        *(f32*)(this_ + 0x258) = lbl_8053ED68;
        *(s16*)(this_ + 0x2b2) = Actor_AngleToPlayerRecord(this_, *(s32*)(this_ + 0x2a8));
        break;
    case 5: {
        fn_801D22A0(this_ + 0x270, 1, 2);
        *(f32*)(this_ + 0x2b8) = *(f32*)(this_ + 0xc);
        *(f32*)(this_ + 0x2bc) = *(f32*)(this_ + 0x10);
        f32* v = GetPlayerPosition(*(s32*)(this_ + 0x2a8));
        *(f32*)(this_ + 0x2c0) = v[0];
        *(f32*)(this_ + 0x2c4) = v[1];
        *(f32*)(this_ + 0x2c8) = *(f32*)(this_ + 0x3c);
        *(f32*)(this_ + 0x2cc) = *(f32*)(this_ + 0x40);
        break;
    }
    case 6:
        *(s32*)(this_ + 0x2a8) = -1;
        fn_801D22A0(this_ + 0x270, 1, 2);
        break;
    }
    *(s32*)(this_ + 0x24c) = 0;
    *(s32*)(this_ + 0x248) = st;
}

extern int __float_epsilon[];
extern "C" const f32 lbl_8053ED6C;
extern "C" const f32 lbl_8053ED70;
extern "C" const f32 lbl_8053ED74;
extern "C" const f32 lbl_8053ED78;
extern "C" const f32 lbl_8053ED7C;
extern "C" void LerpToward(f32* value, f32 target, f32 rate, f32 eps);
extern "C" f32 Enemy_PlayerDistSqXY(void* actor, s32 idx, void* pos);

static inline JGeometry::TVec2<f32> tndrRotate(const JGeometry::TVec2<f32>& v, s16 angle) {
    f32 sn = JMASSin(angle);
    f32 cs = JMASCos(angle);
    return JGeometry::TVec2<f32>(v.x * cs - v.y * sn, v.x * sn + v.y * cs);
}

#pragma opt_dead_code off
// Moves TNDR's orbit point: the orbit centre eases onto the target player (or home), the point is pulled to
// approachDistance from it, then turned about it by turnStep (less when far, faded while recovering).
extern "C" void Tndr_UpdateOrbit(char* this_) {
    typedef JGeometry::TVec2<f32> Vec2;
    TndrBehavior* tndr = (TndrBehavior*)this_;
    Vec2 delta;
    Vec2 target;
    f32 offset[2];
    f32* dp = offset;
    dp[0] = tndr->orbitX;
    dp[1] = tndr->orbitY;
    dp[0] -= tndr->orbitCenterX;
    dp[1] -= tndr->orbitCenterY;
    delta.x = dp[0];
    delta.y = dp[1];
    delta.normalize();
    delta.scale(tndr->approachDistance);

    if (tndr->targetPlayer >= 0) {
        target = *(Vec2*)GetPlayerPosition(tndr->targetPlayer);
    } else {
        target = *(Vec2*)&tndr->homeX;
    }
    LerpToward(&tndr->orbitCenterX, target.x, lbl_8053ED30, lbl_8053ED34);
    LerpToward(&tndr->orbitCenterY, target.y, lbl_8053ED30, lbl_8053ED34);
    f32 next[2];
    f32* np = next;
    np[0] = tndr->orbitCenterX;
    np[1] = tndr->orbitCenterY;
    np[0] += delta.x;
    np[1] += delta.y;
    target.x = np[0];
    target.y = np[1];
    LerpToward(&tndr->orbitX, target.x, lbl_8053ED78, lbl_8053ED34);
    LerpToward(&tndr->orbitY, target.y, lbl_8053ED78, lbl_8053ED34);

    f32 rel[2];
    f32* rp = rel;
    rp[0] = tndr->orbitX;
    rp[1] = tndr->orbitY;
    rp[0] -= tndr->orbitCenterX;
    rp[1] -= tndr->orbitCenterY;
    f32 relY = rp[1];
    f32 dist;
    if (tndr->targetPlayer >= 0) {
        dist = JMAFastSqrt(Enemy_PlayerDistSqXY(this_, tndr->targetPlayer, &tndr->x));
    } else {
        f32 dx = tndr->homeX - tndr->x;
        f32 dy = tndr->homeY - tndr->y;
        f32 sqx = dx * dx;
        f32 sqy = dy * dy;
        dist = JMAFastSqrt(sqx + sqy);
    }

    s16 turn = tndr->turnStep;
    if (dist > lbl_8053ED7C) {
        s16 scaled = (s16)((lbl_8053ED30 / dist) * ((f32)turn * tndr->approachDistance));
        if (scaled > turn) {
            scaled = turn;
        } else if (scaled < 0x100) {
            scaled = 0x100;
        }
        turn = scaled;
    }
    if (tndr->state == TNDR_RECOVER) {
        f32 rate = lbl_8053ED30 - lbl_8053ED78 * (f32)(TNDR_RECOVERY_FRAMES - tndr->stateFrame);
        turn = (s16)(rate * (f32)turn);
    }

    if (tndr->flags & TNDR_FLAG_ORBIT_CLOCKWISE) {
        turn = -turn;
    }
    f32 cs;
    f32 sn;
    sn = JMath::sincosTable_.mTable[(u16)-turn >> 5].first;
    cs = JMath::sincosTable_.mTable[(u16)-turn >> 5].second;
    f32 out[2];
    f32* op = out;
    f32 rx = rp[0] * cs - relY * sn;
    f32 ry = rp[0] * sn + relY * cs;
    op[0] = tndr->orbitCenterX;
    op[1] = tndr->orbitCenterY;
    op[0] += rx;
    op[1] += ry;
    tndr->orbitX = op[0];
    tndr->orbitY = op[1];
}
#pragma opt_dead_code reset
extern "C" void Actor_CalcStepToPos(void* this_, void* target, f32 maxd, f32* out);
extern const f64 lbl_8053ED50;
extern const f32 lbl_8053ED40;
extern const f32 lbl_8053ED44;
extern const f32 lbl_8053ED48;

static inline void tndrApproach(f32* cur, f32 target, f32 n) {
    if (n < FLT_EPSILON) {
        *cur = target;
    } else {
        *cur += (lbl_8053ED30 / n) * (target - *cur);
    }
}

static inline void tndrAddMax(f32* p, f32 d, f32 mx) {
    *p = *p + d;
    if (*p > mx) {
        *p = mx;
    }
}

static inline void tndrSubMin(f32* p, f32 d, f32 mn) {
    *p = *p - d;
    if (*p < mn) {
        *p = mn;
    }
}

extern "C" void fn_801BFD08(char* this_) {
    *(f32*)(this_ + 0x3c) = lbl_8053ED34;
    *(f32*)(this_ + 0x40) = lbl_8053ED34;
    *(f32*)(this_ + 0x44) = lbl_8053ED34;
    f32 v[2];
    v[0] = lbl_8053ED34;
    v[1] = lbl_8053ED34;
    switch (*(s32*)(this_ + 0x248)) {
    case 2:
    case 5:
        Actor_CalcStepToPos(this_, this_ + 0x2b8, FLT_MAX, v);
        *(f32*)(this_ + 0x3c) = v[0];
        *(f32*)(this_ + 0x40) = v[1];
        if (*(s32*)(this_ + 0x248) == 5) {
            f32 n = 20 - *(s32*)(this_ + 0x24c);
            tndrApproach((f32*)(this_ + 0x2c8), lbl_8053ED34, n);
            tndrApproach((f32*)(this_ + 0x2cc), lbl_8053ED34, n);
            *(f32*)(this_ + 0x3c) = *(f32*)(this_ + 0x3c) + *(f32*)(this_ + 0x2c8);
            *(f32*)(this_ + 0x40) = *(f32*)(this_ + 0x40) + *(f32*)(this_ + 0x2cc);
        }
        break;
    case 4: {
        s16 a = *(s16*)(this_ + 0x2b2);
        v[0] = JMath::sincosTable_.sinShort(a);
        v[1] = JMath::sincosTable_.cosShort(a);
        *(f32*)(this_ + 0x3c) = *(f32*)(this_ + 0x254) * v[0];
        *(f32*)(this_ + 0x40) = *(f32*)(this_ + 0x254) * v[1];
        break;
    }
    }
    switch (*(s32*)(this_ + 0x248)) {
    case 1:
        *(f32*)(this_ + 0x14) += 0.4f;
        if (*(f32*)(this_ + 0x14) > 18.0f) {
            *(f32*)(this_ + 0x14) = 18.0f;
        }
        break;
    case 6:
        *(f32*)(this_ + 0x14) -= 0.2f;
        if (*(f32*)(this_ + 0x14) < 1.0f) {
            *(f32*)(this_ + 0x14) = 1.0f;
        }
        break;
    default:
        break;
    }
}

extern "C" s32 Actor_FindPlayerInRange(void* this_, void* pos, f32 f);
extern "C" u8 Players_GetField_0x454(s32 i);
extern "C" u8 Actor_CanTargetPlayer(void* this_, s32 id);
extern "C" u8 isSamePlayerGroup(u32 i, s32 b);
extern "C" s32 Map_GetTerrainAtPosition(void* a, s32 b);
static inline u16 tndrTileAt(f32 x, f32 y, s32 room) {
    JGeometry::TVec2<f32> pos(x, y);
    return Map_GetTerrainAtPosition(&pos, room);
}
// Updates TNDR's target selection and transitions between rising, pursuing, charging, and descending.
extern "C" void fn_801BFF04(TndrBehavior* tndr) {
    switch (tndr->state) {
    case TNDR_WAIT:
        if (tndr->stateFrame >= tndr->stateDuration) {
            tndr->targetPlayer = Actor_FindPlayerInRange((char*)tndr, &tndr->x, lbl_8053ED38 * (f32)tndr->searchRangeInTiles);
            if (tndr->targetPlayer >= 0) {
                fn_801C0438((char*)tndr, TNDR_RISE);
            }
        }
        return;
    case TNDR_RISE:
        if (tndr->height >= 18.0f) {
            tndr->height = 18.0f;
            tndr->approachDistance = (f32)(RandomInt(0x21) + 0x30);
            tndr->turnStep = RandomInt(0x101) + 0x200;
            if (RandomInt(2) == 0) {
                tndr->flags &= ~0x2000;
            } else {
                tndr->flags |= 0x2000;
            }
            fn_801C0438((char*)tndr, TNDR_PURSUE);
        }
        return;
    case TNDR_PURSUE: {
        s32 targetPlayer = tndr->targetPlayer;
        if (targetPlayer < 0) goto findTarget;
        if (!Players_GetField_0x454(targetPlayer) && !Actor_CanTargetPlayer((char*)tndr, tndr->targetPlayer)) {
            s32 candidatePlayer = Actor_FindPlayerInRange((char*)tndr, &tndr->x, lbl_8053ED38 * (f32)tndr->searchRangeInTiles);
            if (candidatePlayer >= 0 && candidatePlayer != tndr->targetPlayer && isSamePlayerGroup(candidatePlayer, tndr->targetPlayer)) {
                tndr->targetPlayer = candidatePlayer;
                fn_801C0438((char*)tndr, TNDR_PURSUE);
            } else {
                fn_801C0438((char*)tndr, TNDR_DESCEND);
            }
            return;
        }
        if (tndr->stateFrame >= tndr->stateDuration && !Players_GetField_0x454(tndr->targetPlayer)) {
            f32 distanceSquared = Enemy_PlayerDistSqXY((char*)tndr, tndr->targetPlayer, &tndr->x);
            f32 attackRange = lbl_8053ED38 + tndr->approachDistance;
            if (distanceSquared <= attackRange * attackRange) {
                fn_801C0438((char*)tndr, TNDR_PAUSE_BEFORE_CHARGE);
                return;
            }
        }
        Tndr_UpdateOrbit((char*)tndr);
        return;
    }
findTarget:
        tndr->targetPlayer = Actor_FindPlayerInRange((char*)tndr, &tndr->x, lbl_8053ED38 * (f32)tndr->searchRangeInTiles);
        if (tndr->targetPlayer >= 0) {
            fn_801C0438((char*)tndr, TNDR_PURSUE);
        } else {
            Tndr_UpdateOrbit((char*)tndr);
        }
        return;
    case TNDR_PAUSE_BEFORE_CHARGE:
        if (tndr->stateFrame >= TNDR_CHARGE_PAUSE_FRAMES) {
            if (!Actor_CanTargetPlayer((char*)tndr, tndr->targetPlayer)) {
                s32 candidatePlayer = Actor_FindPlayerInRange((char*)tndr, &tndr->x, lbl_8053ED38 * (f32)tndr->searchRangeInTiles);
                if (candidatePlayer >= 0 && candidatePlayer != tndr->targetPlayer && isSamePlayerGroup(candidatePlayer, tndr->targetPlayer)) {
                    tndr->targetPlayer = candidatePlayer;
                    fn_801C0438((char*)tndr, TNDR_PURSUE);
                } else {
                    fn_801C0438((char*)tndr, TNDR_DESCEND);
                }
            } else {
                fn_801C0438((char*)tndr, TNDR_CHARGE);
            }
        }
        return;
    case TNDR_CHARGE:
        if (tndr->stateFrame >= TNDR_CHARGE_FRAMES) {
            if (!Actor_CanTargetPlayer((char*)tndr, tndr->targetPlayer)) {
                s32 candidatePlayer = Actor_FindPlayerInRange((char*)tndr, &tndr->x, lbl_8053ED38 * (f32)tndr->searchRangeInTiles);
                if (candidatePlayer >= 0 && candidatePlayer != tndr->targetPlayer && isSamePlayerGroup(candidatePlayer, tndr->targetPlayer)) {
                    tndr->targetPlayer = candidatePlayer;
                    fn_801C0438((char*)tndr, TNDR_PURSUE);
                } else {
                    fn_801C0438((char*)tndr, TNDR_DESCEND);
                }
            } else {
                fn_801C0438((char*)tndr, TNDR_RECOVER);
            }
        }
        return;
    case TNDR_RECOVER:
        if (!Actor_CanTargetPlayer((char*)tndr, tndr->targetPlayer)) {
            s32 candidatePlayer = Actor_FindPlayerInRange((char*)tndr, &tndr->x, lbl_8053ED38 * (f32)tndr->searchRangeInTiles);
            if (candidatePlayer >= 0 && candidatePlayer != tndr->targetPlayer && isSamePlayerGroup(candidatePlayer, tndr->targetPlayer)) {
                tndr->targetPlayer = candidatePlayer;
                fn_801C0438((char*)tndr, TNDR_PURSUE);
            } else {
                fn_801C0438((char*)tndr, TNDR_DESCEND);
            }
            return;
        }
        Tndr_UpdateOrbit((char*)tndr);
        if (tndr->stateFrame >= TNDR_RECOVERY_FRAMES) {
            fn_801C0438((char*)tndr, TNDR_PURSUE);
        }
        return;
    case TNDR_DESCEND: {
        if (!(tndr->height <= 1.0f)) {
            return;
        }
        tndr->height = 1.0f;
        u8 riseAgain = 0;
        s32 room = tndr->room;
        u8 (*roomData)[0x10000] = (u8 (*)[0x10000])GetAreaManager();
        if (roomData[1][room + 0x31df] != 0) {
            if (tndrTileAt(tndr->x, 8.0f + (tndr->y - tndr->height), tndr->room) == 2) {
                riseAgain = 1;
            }
        }
        if (riseAgain) {
            tndr->targetPlayer = -1;
            fn_801C0438((char*)tndr, TNDR_RISE);
        } else {
            fn_801C0438((char*)tndr, TNDR_WAIT);
        }
        break;
    }
    }
}

extern "C" void Actor_GetProjectedBox70(void* this_, void* out);
extern "C" s32 FindPlayerTouchingBox(void* a, u32 id, void* out);
extern "C" s32 FindPlayerPcdmTouchingBox(void* a, u32 id, void* out);
extern "C" u8 Slk2_ResolveBoomerangHit(s32 id, void* a, void* pos, s32* out);
extern "C" void Slk2_ConsumePcdmHit(s32 id, s32* a, void* pos);
extern "C" s32 Actor_ApplyHit(void* this_, s32 kind, void* pos, s32 a, s32 b, s32 id);

extern "C" s32 fn_801BFAD0(char* this_) {
    if ((*(u32*)(this_ + 0x230) & 0x4000) ||
        *(f32*)(this_ + 0x78) - *(f32*)(this_ + 0x70) <= lbl_8053ED34 ||
        *(f32*)(this_ + 0x7c) - *(f32*)(this_ + 0x74) <= lbl_8053ED34) {
        return 0;
    }
    s32 n8 = -1;
    Vec v54;
    JGeometry::TVec3<f32> v48;
    u8 buf38[16];
    u8 buf0c[8];
    s32 id;
    u8 hit = 0;
    v48.x = lbl_8053ED34;
    v48.y = lbl_8053ED34;
    v48.z = lbl_8053ED34;
    Actor_GetProjectedBox70(this_, buf38);
    id = FindPlayerTouchingBox(buf38, *(u32*)(this_ + 0x4), buf0c);
    if (id >= 0) {
        hit = Slk2_ResolveBoomerangHit(id, buf0c, &v54, &n8);
    } else {
        id = FindPlayerPcdmTouchingBox(buf38, *(u32*)(this_ + 0x4), buf0c);
        if (id >= 0) {
            Slk2_ConsumePcdmHit(id, &n8, &v48);
        }
    }
    s32 r = 0;
    if (id >= 0) {
        JGeometry::TVec3<f32> dir(*(JGeometry::TVec3<f32>*)(this_ + 0xc) - v48);
        if (hit) {
            dir.set(v54.x, v54.y, v54.z);
        }
        r = Actor_ApplyHit(this_, 4, &dir, 0, 0, id);
    }
    return r;
}

// Initialize the nine shared JAS memory pools once and register their destructors.
#include "JSystem/JAudio/JASFakeMatchFSA.h"
