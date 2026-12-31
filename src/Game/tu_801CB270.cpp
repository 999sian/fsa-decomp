// Game TU 801CB270-801CDC8C (unnamed). Function bodies adapted from EverydaySimpleDev/FSA-Decomp (CC0).
// Only functions that re-verify byte-exact are included; the rest remain asm.
#define JGEOMETRY_VEC2_EXPLICIT_COPY
#include "types.h"
#include "Game/RegionalOffsets.h"
#include "JSystem/ResTIMG.h"
#include "JSystem/JGeometry.h"
extern "C" void* GetPlayerLinkTargetIndex(void* p);
extern "C" s32 Players_GetForceGems(void* p);
extern "C" u32 fn_80226998(void* p, s32 layer);
extern "C" s32 Game_CountActivePlayers(void* p);
extern "C" u8 Players_GetField_0x454(s32 idx);
extern "C" void* GetActorPool(void);
extern "C" void Actor_Spawn(void* mgr, u32 tag, u32 a, u32 b, u32 flags);
extern u8* gGameContext;
extern const f32 lbl_8053EF60;
extern const f64 lbl_8053EF68;
extern const f64 lbl_8053EF70;
extern const f32 lbl_8053EF7C;
extern const f32 lbl_8053EF90;
extern const f32 lbl_8053EF98;
extern const f32 lbl_8053EF78;
extern const f32 lbl_8053EF94;
extern int __float_epsilon[];

extern "C" u8 IsPlayerLinked(void* this_);
extern "C" BOOL fn_801CD9F0(f32* value, f32 target, f32 step);
extern "C" u8 fn_80303750(void* this_);
extern "C" s32 fn_801CD970(s16* value, s16 target, s16 step);

extern "C" s32 GetPlayerRoom(s32 playerIdx);

extern "C" void C_VECReflect(const JGeometry::TVec3f* src, const JGeometry::TVec3f* normal, JGeometry::TVec3f* dst);

extern "C" void SpawnRupee(u32 a, u32 b, u8 flag) {
    s32 kind = 4;
    kind += (flag != 0);
    Actor_Spawn(GetActorPool(), 'RUPY', a, b, kind | 0x261e00);
}

extern "C" void fn_801CB7A0(u8* obj) {
    if (obj != 0) {
        *(u32*)(obj + 0xf4) |= 0x40;
        *(u32*)(obj + 0xf4) |= 0x1;
        *(u32*)(obj + 0x24) = 1;
    }
}

extern "C" s32 fn_801CC8E4(void* thisObj) {
	char* p = (char*)thisObj;
	s32 result = 0;
	if (*(u32*)(p + 0x1a0) == 0x424D5459 && *(s32*)(p + 0x230) != 3) {
		result = 1;
	}
	return result;
}

extern "C" s32 Actor_IsRupeeKind8To11(void* thisObj) {
	char* p = (char*)thisObj;
	s32 result = 0;
	if (*(u32*)(p + 0x1a0) == 0x52555059) {
		s32 typeVal = -1;
		u16 v94 = *(u16*)(p + 0x94);
		if (v94 == 0 || v94 == 3) {
			typeVal = *(u32*)(p + 0x90) & 0xff;
		}
		if (typeVal >= 8 && typeVal <= 0xb) {
			result = 1;
		}
	}
	return result;
}

extern "C" s32 Actor_IsRupeeKind4To7(void* thisObj) {
	char* p = (char*)thisObj;
	s32 result = 0;
	if (*(u32*)(p + 0x1a0) == 0x52555059) {
		s32 typeVal = -1;
		u16 v94 = *(u16*)(p + 0x94);
		if (v94 == 0 || v94 == 3) {
			typeVal = *(u32*)(p + 0x90) & 0xff;
		}
		if (typeVal >= 4 && typeVal <= 7) {
			result = 1;
		}
	}
	return result;
}

extern "C" s32 Actor_IsRupee(void* thisObj) {
	char* p = (char*)thisObj;
	s32 result = 0;
	if (*(u32*)(p + 0x1a0) == 0x52555059) {
		s32 typeVal = -1;
		u16 v94 = *(u16*)(p + 0x94);
		if (v94 == 0 || v94 == 3) {
			typeVal = *(u32*)(p + 0x90) & 0xff;
		}
		if (typeVal >= 0) {
			result = 1;
		}
	}
	return result;
}

extern "C" BOOL fn_801CCC78(void* p, s32 layer) {
    BOOL result = FALSE;
    switch ((u16)fn_80226998(p, layer)) {
    case 0x40: case 0x41: case 0x42: case 0x43: case 0x44:
    case 0x45: case 0x46: case 0x47: case 0x48: case 0x49:
        result = TRUE;
        break;
    }
    return result;
}

extern "C" void fn_801CCCC4(f32* v) {
    v[0] = lbl_8053EF98 + (f32)(u32)((s32)v[0] & ~0xf);
    v[1] = lbl_8053EF98 + (f32)(u32)((s32)v[1] & ~0xf);
}

extern "C" void fn_801CCD34(const f32* src, f32* dst) {
    dst[0] = lbl_8053EF98 + (f32)(u32)((s32)src[0] & ~0xf);
    dst[1] = lbl_8053EF98 + (f32)(u32)((s32)src[1] & ~0xf);
}

extern "C" void fn_801CCF34(void* p) {
    if (IsPlayerLinked(p)) {
        p = GetPlayerLinkTargetIndex(p);
    }
    Players_GetForceGems(p);
}

extern "C" BOOL fn_801CCF7C(void) {
    s32 n = Game_CountActivePlayers(gGameContext);
    for (s32 i = 0; i < n; i++) {
        if (!Players_GetField_0x454(i)) {
            return FALSE;
        }
    }
    return TRUE;
}

extern "C" s32 fn_801CD1D0(void* this_) {
    s32 result = 0;
    if (!IsPlayerLinked(this_)) {
        if (fn_80303750(this_)) {
            result = 1;
        }
    }
    return result;
}

extern "C" s32 fn_801CD228(s32 groupID) {
    s32 result = 1;
    for (s32 i = 0; i < 4; i++) {
        if (GetPlayerRoom(i) != groupID) {
            result = 0;
            break;
        }
    }
    return result;
}

extern "C" s32 fn_801CD290(s32 groupID) {
    s32 result = 0;
    for (s32 i = 0; i < 4; i++) {
        if (GetPlayerRoom(i) == groupID) {
            result = 1;
            break;
        }
    }
    return result;
}

extern "C" bool IsGbaRoom(s32 id) {
    bool r = false;
    if (id >= 8) {
        r = true;
    }
    return r;
}

extern "C" s32 fn_801CD30C(s32 val) {
	s32 result = 0;
	switch (val) {
	case 0:
		result = 3;
		break;
	case 1:
		result = 2;
		break;
	case 3:
		result = 1;
		break;
	default:
		break;
	}
	return result;
}

extern "C" s32 GetOppositeDir(s32 val) {
	s32 result = 0;
	switch (val) {
	case 0:
		result = 1;
		break;
	case 2:
		result = 3;
		break;
	case 3:
		result = 2;
		break;
	default:
		break;
	}
	return result;
}

extern "C" s32 RandomInt(s32 n) {
    u32* seed = (u32*)(gGameContext + GAME_RNG_SEED);
    *seed = *seed * 0x19660d + 0x3c6ef35f;
    u32 bits = (*seed >> 9) | 0x3f800000;
    return (f32)n * (*(f32*)&bits - lbl_8053EF60);
}

extern "C" BOOL LerpToward(f32* value, f32 target, f32 rate, f32 eps) {
    if (rate > lbl_8053EF60) {
        rate = lbl_8053EF60;
    }
    eps = __fabsf(eps);
    *value = rate * (target - *value) + *value;
    if (__fabsf(*value - target) <= eps) {
        return FALSE;
    }
    return TRUE;
}

extern "C" s32 ApproachAngleS16(s16* value, s16 target, s16 step) {
    return fn_801CD970(value, target, step);
}

extern "C" s32 ApproachByStep(f32* value, f32 target, f32 step) {
    return fn_801CD9F0(value, target, step);
}

extern "C" s32 fn_801CD970(s16* value, s16 target, s16 step) {
	s16 diff = target - *value;
	if (step < 0) {
		step = -step;
	}
	if (diff > 0) {
		diff -= step;
		if (diff > 0) {
			*value = target - diff;
		} else {
			*value = target;
		}
	} else {
		diff += step;
		if (diff < 0) {
			*value = target - diff;
		} else {
			*value = target;
		}
	}
	s32 result = 1;
	if (*value == target) {
		result = 0;
	}
	return result;
}

extern "C" BOOL fn_801CD9F0(f32* value, f32 target, f32 step) {
    f32 d = target - *value;
    if (step < 0.0f) {
        step = -step;
    }
    if (d > 0.0f) {
        d -= step;
        if (d > 0.0f) {
            *value = target - d;
        } else {
            *value = target;
        }
    } else {
        d += step;
        if (d < 0.0f) {
            *value = target - d;
        } else {
            *value = target;
        }
    }
    BOOL r = TRUE;
    if (*value == target) {
        r = FALSE;
    }
    return r;
}

extern "C" u8* GetAreaManager(void);
extern "C" void UpdateEmitterPosition(void* h, void* pos, u32 a, u32 b, u32 c);
extern "C" void* GetParticleSystem();
class JPABaseEmitter;
class JPAEmitterManager {
public:
    void forceDeleteEmitter(JPABaseEmitter*);
};
extern const f32 lbl_8053EF80;
extern const f32 lbl_8053EF8C;
extern const f32 lbl_8053EFA4;
extern const f32 lbl_8053EFA8;
extern const f32 lbl_8053EFAC;
extern const f32 lbl_8053EFB0;

static inline u8 emitterDone(u8* q) {
    u8 dead = 0;
    if ((*(u32*)(q + 0xf4) & 8) && *(s32*)(q + 0xd0) + *(s32*)(q + 0xdc) == 0) {
        dead = 1;
    }
    return dead;
}

extern "C" void fn_801CB71C(JPABaseEmitter** pe, void* pos, u32 a, u32 b) {
    JPABaseEmitter* e = *pe;
    if (e == 0) {
        return;
    }
    if (emitterDone((u8*)e)) {
        JPAEmitterManager* mgr = *(JPAEmitterManager**)((char*)GetParticleSystem() + 0xc);
        mgr->forceDeleteEmitter(*pe);
        *pe = 0;
        return;
    }
    UpdateEmitterPosition(e, pos, a, b, 1);
}

extern "C" void Area_GbaToTvPos(const f32* src, f32* dst) {
    u8* a = GetAreaManager();
    u8* b = GetAreaManager();
    f32 dx = src[0] - *(f32*)(b + 0xdc);
    f32 dy = src[1] - *(f32*)(b + 0xe0);
    f32 x = *(f32*)(a + 0xcc) + dx;
    f32 y = *(f32*)(a + 0xd0) + dy;
    f32 z = src[2];
    dst[0] = x;
    dst[1] = y;
    dst[2] = z;
}

extern "C" void Area_TvToGbaPos(const f32* src, f32* dst) {
    u8* a = GetAreaManager();
    u8* b = GetAreaManager();
    f32 dx = src[0] - *(f32*)(a + 0xcc);
    f32 dy = src[1] - *(f32*)(a + 0xd0);
    f32 x = *(f32*)(b + 0xdc) + dx;
    f32 y = *(f32*)(b + 0xe0) + dy;
    f32 z = src[2];
    dst[0] = x;
    dst[1] = y;
    dst[2] = z;
}

extern "C" f32 fn_801CD6D8(f32 p0, f32 p1, f32 p2, f32 p3, f32 t) {
    f32 ht = lbl_8053EF8C * t;
    f32 t2 = t * t;
    f32 t3 = t2 * t;
    f32 b1 = lbl_8053EF60 + (lbl_8053EFAC * t3 - lbl_8053EFB0 * t2);
    f32 b0 = (lbl_8053EFA8 * t3 + t2) - ht;
    f32 b2 = ht + (lbl_8053EFA4 * t3 + lbl_8053EF80 * t2);
    f32 b3 = lbl_8053EF8C * t3 - lbl_8053EF8C * t2;
    return p3 * b3 + (p2 * b2 + (p0 * b0 + p1 * b1));
}

static inline f32 safeSqrt(f32 x) {
    if (x <= lbl_8053EF7C) {
        return x;
    }
    f32 y = (f32)__frsqrte(x);
    y = (lbl_8053EF8C * y) * (lbl_8053EF90 - x * (y * y));
    return x * y;
}

static inline f32 clampf(f32 v, f32 lo, f32 hi) {
    if (v > hi) {
        v = hi;
    } else if (v < lo) {
        v = lo;
    }
    return v;
}

static inline bool equals2(const f32* a, const f32* b) {
    return a[0] == b[0] && a[1] == b[1];
}

static inline void lerpTo(f32* from, f32 to, f32 t) {
    f32 r = t;
    if (r > lbl_8053EF60) {
        r = lbl_8053EF60;
    }
    *from += (to - *from) * r;
}


extern "C" int fn_801CD754(f32* a, f32* b, f32 t, f32 maxStep, f32 limit) {
    f32 len;

    t = clampf(t, lbl_8053EF7C, lbl_8053EF60);
    f32 d[2];
    f32* p = d;
    f32 dx = b[0];
    dx -= a[0];
    f32 dy = b[1];
    dy -= a[1];
    p[0] = dx;
    p[1] = dy;
    len = safeSqrt(p[0] * p[0] + p[1] * p[1]);
    if (len > lbl_8053EF7C) {
        if (len * t < maxStep) {
            t = clampf(maxStep * (lbl_8053EF60 / len), t, lbl_8053EF60);
        } else if (len * t > limit) {
            t = clampf(limit * (lbl_8053EF60 / len), lbl_8053EF7C, t);
        }
        f32 bx = b[0];
        f32 r = t;
        if (r > lbl_8053EF60) {
            r = lbl_8053EF60;
        }
        f32 by = b[1];
        f32 ax = a[0];
        bx -= ax;
        bx = r * bx + ax;
        a[0] = bx;
        lerpTo(&a[1], by, t);
    }
    u8 eq = false;
    if (a[0] == b[0] && a[1] == b[1]) {
        eq = true;
    }
    return (u32)__cntlzw(eq) >> 5;
}

extern "C" void SpawnParticleEffect(f32 scale, u32 owner, void* pos, s32 id, s32 a, s32 b, s32 c, s32 d, s32 e);

extern "C" void fn_801CB4A4(void* actor, void* pos, s32 c, s32 d) {
    SpawnParticleEffect(lbl_8053EF60, (u32)actor, pos, 0x473, c, d + 1, 0, 0, 1);
    SpawnParticleEffect(lbl_8053EF60, (u32)actor, pos, 0x474, c, d + 1, 0, 0, 1);
}

extern "C" void SpawnHitEffect117And118(void* actor, void* pos, s32 c, s32 d) {
    SpawnParticleEffect(lbl_8053EF60, (u32)actor, pos, 0x117, c, d + 1, 0, 0, 1);
    SpawnParticleEffect(lbl_8053EF60, (u32)actor, pos, 0x118, c, d + 1, 0, 0, 1);
}

extern "C" void fn_801CB5CC(void* actor, void* pos, s32 c, s32 d) {
    SpawnParticleEffect(lbl_8053EF60, (u32)actor, pos, 0xff, c, d + 1, 0, 0, 1);
    SpawnParticleEffect(lbl_8053EF60, (u32)actor, pos, 0x100, c, d + 1, 0, 0, 1);
    SpawnParticleEffect(lbl_8053EF60, (u32)actor, pos, 0x101, c, d + 1, 0, 0, 1);
}

extern "C" void SpawnHitParticles24A24B(void* actor, void* pos, s32 c, s32 d) {
    SpawnParticleEffect(lbl_8053EF60, (u32)actor, pos, 0x24a, c, d + 1, 0, 0, 1);
    SpawnParticleEffect(lbl_8053EF60, (u32)actor, pos, 0x24b, c, d + 1, 0, 0, 1);
}


extern "C" s16 fn_801CB7CC(s16 angle) {
    u16 x = angle;
    if (x <= 0x4000) {
        u16 t = 0x4000 - x;
        return t + 0x4000;
    }
    if (x >= 0x4000 && x <= 0x8000) {
        u16 t = x - 0x4000;
        return 0x4000 - t;
    }
    if (x >= 0x8000 && x <= 0xc000) {
        u16 t = 0xc000 - x;
        return t + 0xc000;
    }
    u16 t = x - 0xc000;
    return 0xc000 - t;
}

extern const f32 lbl_8053EF84;
extern const f32 lbl_8053EF88;

static inline s16 dirToAngle(const JGeometry::TVec2<f32>& v) {
    f32 radian = JMath::atanTable_.atan2_(v.x, v.y);
    return (s16)(radian * lbl_8053EF84);
}

// Distance between two angles, in degrees.
static inline f32 angleDistance(s16 a, s16 b) {
    s16 diff = a - b;
    f32 distance = __fabsf((f32)diff);
    return lbl_8053EF88 * distance;
}

static inline void setFromAngle(JGeometry::TVec2<f32>& out, s16 angle) {
    out.set(JMath::sincosTable_.mTable[(u16)angle >> 5].first,
            JMath::sincosTable_.mTable[(u16)angle >> 5].second);
}

// Nudges pos away from center by pushDist if within minDist, clamping the push direction within +/-90 degrees of facing (or +/-45 degrees when coincident).
extern "C" u8 Vec2_PushAwayFromPoint(const JGeometry::TVec2<f32>* centerPtr, const JGeometry::TVec2<f32>* facingPtr, JGeometry::TVec2<f32>* posPtr, f32 minDist, f32 pushDist) {
    const JGeometry::TVec2<f32>& center = *centerPtr;
    const JGeometry::TVec2<f32>& facing = *facingPtr;
    JGeometry::TVec2<f32>& pos = *posPtr;
    JGeometry::TVec2<f32> dir(pos.x - center.x, pos.y - center.y);
    u8 moved = 0;
    f32 distSq = dir.x * dir.x + dir.y * dir.y;
    if (distSq <= 32.0f * *(f32*)__float_epsilon) {
        moved = 1;
        f32 vx = facing.x;
        f32 vy = facing.y;
        if (vx * vx + vy * vy <= 32.0f * *(f32*)__float_epsilon) {
            vx = 0.0f;
            vy = 1.0f;
        }
        if (RandomInt(2) == 0) {
            // Rotate facing by -45 degrees (sincosTable_ index 0x700 / 0x800).
            f32 cosVal = JMath::sincosTable_.mTable[0x700].second;
            f32 sinVal = JMath::sincosTable_.mTable[0x700].first;
            dir.x = vx * cosVal - vy * sinVal;
            dir.y = vx * sinVal + vy * cosVal;
        } else {
            // Rotate facing by +45 degrees (sincosTable_ index 0x100 / 0x800).
            f32 cosVal = JMath::sincosTable_.mTable[0x100].second;
            f32 sinVal = JMath::sincosTable_.mTable[0x100].first;
            dir.x = vx * cosVal - vy * sinVal;
            dir.y = vx * sinVal + vy * cosVal;
        }
    } else if (distSq <= minDist * minDist) {
        moved = 1;
        s16 plusRaw;
        int minusAngle;
        s16 facingAngle = dirToAngle(facing);
        s16 dirAngle = dirToAngle(dir);
        if (angleDistance(facingAngle, dirAngle) > 0.5f) {
            // Clamp dir to whichever +/-90 degree limit from facing is closer.
            plusRaw = facingAngle + 0x4000;
            s16 plusAngle = plusRaw;
            facingAngle = facingAngle - 0x4000;
            minusAngle = facingAngle;
            f32 minusDist = __fabsf((f32)(s16)(dirAngle - (s16)minusAngle));
            f32 plusDist = __fabsf((f32)(s16)(dirAngle - plusAngle));
            if (lbl_8053EF88 * plusDist < lbl_8053EF88 * minusDist) {
                setFromAngle(dir, plusAngle);
            } else {
                setFromAngle(dir, minusAngle);
            }
        }
    }
    if (moved) {
        dir.normalize();
        dir.scale(pushDist);
        pos.add(dir);
    }
    return moved;
}
#pragma opt_lifetimes reset
#pragma opt_propagation reset
static inline bool boxContains(const JGeometry::TBox2<f32>& box, const JGeometry::TVec2<f32>& pt)
{
    bool inside = false;
    if (pt.x >= box.i.x && pt.y >= box.i.y && pt.x < box.f.x && pt.y < box.f.y) {
        inside = true;
    }
    return inside;
}

static inline f32 absf(f32 x)
{
    return __fabsf(x);
}

// Direction of a vector as an unsigned 16-bit angle.
static inline u16 vecAngle(JGeometry::TVec2<f32> v)
{
    f32 radian = JMath::atanTable_.atan2_(v.x, v.y);
    return (u16)(s32)(radian * lbl_8053EF84);
}

// |tan(angle)|, or 0 where it has no finite value.
static inline f32 absTangent(s16 angle)
{
    f32 tangent = lbl_8053EF7C;
    f32 c = JMath::sincosTable_.cosShort(angle);
    if (absf(c) > *(f32*)__float_epsilon) {
        tangent = (lbl_8053EF60 / c) * JMath::sincosTable_.sinShort(angle);
    }
    return absf(tangent);
}

#pragma opt_dead_code off
extern "C" void fn_801CBB98(const JGeometry::TBox2<f32>* box, const JGeometry::TVec2<f32>* pt, s16 ang, JGeometry::TVec2<f32>* out, f32 d)
{
    typedef JGeometry::TVec2<f32> Vec2;
    out->x = ((Vec2*)pt)->x;
    out->y = ((Vec2*)pt)->y;
    if (!boxContains(*box, *pt)) {
        return;
    }
    if (absf(JMath::sincosTable_.sinShort(ang)) <= *(f32*)__float_epsilon) {
        if (JMath::sincosTable_.cosShort(ang) > lbl_8053EF7C) {
            out->y = box->f.y + d;
        } else {
            out->y = box->i.y - d;
        }
        return;
    }
    if (absf(JMath::sincosTable_.cosShort(ang)) <= *(f32*)__float_epsilon) {
        if (JMath::sincosTable_.sinShort(ang) > lbl_8053EF7C) {
            out->x = box->f.x + d;
        } else {
            out->x = box->i.x - d;
        }
        return;
    }
    u16 uang = ang;
    if (uang <= 0x4000) {
        u16 t = vecAngle(box->f - *pt);
        s16 a = ang;
        if (uang < t) {
            out->x = pt->x + absf(box->f.y - pt->y) * absTangent(a);
            out->y = box->f.y;
        } else {
            out->x = box->f.x;
            out->y = pt->y + absf(box->f.x - pt->x) * absTangent(0x4000 - a);
        }
        out->x += d * JMath::sincosTable_.sinShort(a);
        out->y += d * JMath::sincosTable_.cosShort(a);
    } else if (uang >= 0x4000 && uang <= 0x8000) {
        u16 t = vecAngle(Vec2(box->f.x, box->i.y) - *pt);
        ang = (s16)(0x8000 - uang);
        if ((u32)(t - uang) >> 31) {
            out->x = pt->x + absf(pt->y - box->i.y) * absTangent(ang);
            out->y = box->i.y;
        } else {
            out->x = box->f.x;
            out->y = pt->y - absf(box->f.x - pt->x) * absTangent(0x4000 - ang);
        }
        out->x += d * JMath::sincosTable_.sinShort(ang);
        out->y -= d * JMath::sincosTable_.cosShort(ang);
    } else if (uang >= 0x8000 && uang <= 0xc000) {
        u16 t = vecAngle(box->i - *pt);
        s16 a = (s16)(uang - 0x8000);
        if ((u32)(uang - t) >> 31) {
            out->x = pt->x - absf(pt->y - box->i.y) * absTangent(a);
            out->y = box->i.y;
        } else {
            out->x = box->i.x;
            out->y = pt->y - absf(pt->x - box->i.x) * absTangent(0x4000 - a);
        }
        out->x -= d * JMath::sincosTable_.sinShort(a);
        out->y -= d * JMath::sincosTable_.cosShort(a);
    } else {
        u16 t = vecAngle(Vec2(box->i.x, box->f.y) - *pt);
        s16 a = (s16)(0x10000 - uang);
        if ((u32)(t - uang) >> 31) {
            out->x = pt->x - absf(box->f.y - pt->y) * absTangent(a);
            out->y = box->f.y;
        } else {
            out->x = box->i.x;
            out->y = pt->y + absf(pt->x - box->i.x) * absTangent(0x4000 - a);
        }
        out->x -= d * JMath::sincosTable_.sinShort(a);
        out->y += d * JMath::sincosTable_.cosShort(a);
    }
}
#pragma opt_dead_code reset
extern "C" s32 Box2_GetPushInside(const f32* a, const f32* b, f32* out) {
    s32 result = 0;
    out[0] = lbl_8053EF7C;
    out[1] = lbl_8053EF7C;
    f32 d = a[0] - b[0];
    if (d > lbl_8053EF7C) {
        out[0] += d;
        result = 1;
    }
    d = b[2] - a[2];
    if (d > lbl_8053EF7C) {
        out[0] -= d;
        result = 1;
    }
    d = a[1] - b[1];
    if (d > lbl_8053EF7C) {
        out[1] += d;
        result = 1;
    }
    d = b[3] - a[3];
    if (d > lbl_8053EF7C) {
        out[1] -= d;
        result = 1;
    }
    return result;
}

extern "C" void fn_801CC350(const JGeometry::TVec3f* normal, JGeometry::TVec3f* v) {
    f32 z = v->z;
    JGeometry::TVec3f a(v->x, v->y, 0.0f);
    if (a.isZero()) {
        v->set(-a.x, -a.y, z);
        return;
    }
    JGeometry::TVec3f n(normal->x, normal->y, 0.0f);
    if (n.isZero()) {
        v->set(-a.x, -a.y, z);
        return;
    }
    n.normalize();
    JGeometry::TVec3f r;
    C_VECReflect(&a, &n, &r);
    if (__fabsf(r.x) < 0.05f && __fabsf(r.y) < 0.05f) {
        v->set(-a.x, -a.y, z);
        return;
    }
    f32 mag = a.length();
    r.scale(mag);
    v->set(r.x, r.y, z);
}

extern "C" u8 Player_IsEnabled(s32 idx);
extern "C" u32 Map_GetTerrainAtPosition(void* p, s32 layer);
extern const f32 lbl_8053EFA0;

extern "C" s32 fn_801CCB1C(const f32* pos, s32 layer) {
    s32 result = 0;
    f32 v[2];
    f32 y = pos[1] - pos[2];
    v[0] = pos[0];
    v[1] = y;
    u8* mgr = GetAreaManager() + 0x10000;
    if (mgr[layer + 0x31df] != 0) {
        if ((u16)Map_GetTerrainAtPosition(v, layer) == 2) {
            f32 w[2];
            w[0] = v[0];
            w[1] = lbl_8053EFA0 + v[1];
            if ((u16)Map_GetTerrainAtPosition(w, layer) == 2) {
                result = 1;
            }
        }
    }
    return result;
}

extern "C" s32 fn_801CCBD0(const f32* pos, s32 layer) {
    s32 result = 0;
    f32 v[2];
    v[0] = pos[0];
    v[1] = pos[1];
    for (s32 i = 0; i < 2; i++) {
        switch ((u16)fn_80226998(v, layer)) {
        case 0x19c:
        case 0x19d:
            result = 1;
            break;
        }
        v[1] -= lbl_8053EFA0;
    }
    return result;
}

extern "C" s32 fn_801CCDA4(void) {
    s32 best = -1;
    s32 second = 0x7fffffff;
    s32 min = second;
    s32 n = Game_CountActivePlayers(gGameContext);
    for (s32 i = 0; i < n; i++) {
        if (Player_IsEnabled(i)) {
            s32 v = Players_GetForceGems((void*)i);
            if (v < min) {
                min = v;
                best = i;
            } else if (v == min) {
                second = min;
            }
        }
    }
    if (second == min) {
        best = -1;
    }
    return best;
}

extern "C" s32 fn_8023B2B0(s32 player);
extern "C" void* ActorPool_GetByHandle(void* base, s32 id);
extern "C" void detach__5ActorFv(void* actor);
extern "C" f32* GetPlayerPosition(s32 idx);
extern "C" u8 fn_80236B50(s32 idx);
extern "C" u8 Player_IsGrabbed(s32 idx);
extern "C" u8 fn_80234C5C(s32 idx);
extern "C" u8 Player_IsBeingCarried(s32 idx);
extern "C" u8 Players_GetResolvedField_0xce8(s32 idx);
extern "C" u8 fn_802349EC(s32 idx);
extern "C" s32 GetPlayerFormation(s32 idx);
extern "C" u8 fn_8022F478(s32 idx);
extern int __float_max[];

extern "C" s32 Slk2_GetArrowVelocity(s32 player, f32* outPos) {
    s32 id;
    s32 result = 0;
    if (outPos != 0) {
        outPos[0] = lbl_8053EF7C;
        outPos[1] = lbl_8053EF7C;
        outPos[2] = lbl_8053EF7C;
    }
    id = fn_8023B2B0(player);
    if (id >= 0) {
        u8* a = (u8*)ActorPool_GetByHandle(GetActorPool(), id);
        if (a != 0 && a[0x11c] != 0 && *(u32*)(a + 0x1a0) == 'ARRW' && *(s32*)(a + 0x108) > 0) {
            result = 1;
            if (outPos != 0) {
                outPos[0] = *(f32*)(a + 0x3c);
                outPos[1] = *(f32*)(a + 0x40);
                outPos[2] = *(f32*)(a + 0x44);
            }
            detach__5ActorFv(a);
        }
    }
    return result;
}

static inline f32 sq(f32 x) { return x * x; }

extern "C" s32 fn_801CCE3C(const f32* pos, s32 group) {
    f32 dy;
    f32 best = *(f32*)__float_max;
    s32 bestIdx = -1;
    for (s32 i = 0; i < 4; i++) {
        if (Player_IsEnabled(i) && group == GetPlayerRoom(i) && !IsPlayerLinked((void*)i)) {
            dy = GetPlayerPosition(i)[1] - pos[1];
            f32 d = sq(GetPlayerPosition(i)[0] - pos[0]) + sq(dy);
            if (d < best) {
                best = d;
                bestIdx = i;
            }
        }
    }
    return bestIdx;
}

extern "C" s32 Player_IsAvailable(s32 i) {
    s32 result = 0;
    if (Player_IsEnabled(i) && !fn_80236B50(i) && !Player_IsGrabbed(i) && !fn_80234C5C(i) && !Player_IsBeingCarried(i)
        && !Players_GetField_0x454(i) && !Players_GetResolvedField_0xce8(i) && !fn_802349EC(i)) {
        switch (GetPlayerFormation(i)) {
        case 4:
        case 5:
            if (!fn_8022F478(i)) {
                result = 1;
            }
            break;
        default:
            result = 1;
            break;
        }
    }
    return result;
}

extern "C" s32 fn_8023B358(s32 player);

extern "C" s32 Slk2_ConsumePcdmHit(s32 player, s32* outId, f32* outPos) {
    s32 id;
    s32 result = 0;
    if (outId != 0) {
        *outId = -1;
    }
    if (outPos != 0) {
        outPos[0] = lbl_8053EF7C;
        outPos[1] = lbl_8053EF7C;
        outPos[2] = lbl_8053EF7C;
    }
    id = fn_8023B358(player);
    if (id >= 0) {
        u8* a = (u8*)ActorPool_GetByHandle(GetActorPool(), id);
        if (a != 0 && a[0x11c] != 0 && *(u32*)(a + 0x1a0) == 'PCDM' && *(s32*)(a + 0x108) > 0) {
            result = 1;
            if (outId != 0) {
                *outId = id;
            }
            if (outPos != 0) {
                outPos[0] = *(f32*)(a + 0x3c);
                outPos[1] = *(f32*)(a + 0x40);
                outPos[2] = *(f32*)(a + 0x44);
            }
            *(s32*)(a + 0x108) = 0;
        }
    }
    return result;
}

extern "C" s32 fn_801CC730(s32 player, s32* outId, f32* outPos) {
    s32 id;
    s32 result = 0;
    if (outId != 0) {
        *outId = -1;
    }
    if (outPos != 0) {
        outPos[0] = lbl_8053EF7C;
        outPos[1] = lbl_8053EF7C;
        outPos[2] = lbl_8053EF7C;
    }
    id = fn_8023B2B0(player);
    if (id >= 0) {
        u8* a = (u8*)ActorPool_GetByHandle(GetActorPool(), id);
        if (a != 0 && a[0x11c] != 0 && *(u32*)(a + 0x1a0) == 'ARRW' && *(s32*)(a + 0x108) > 0) {
            result = 1;
            if (outId != 0) {
                *outId = id;
            }
            if (outPos != 0) {
                outPos[0] = *(f32*)(a + 0x3c);
                outPos[1] = *(f32*)(a + 0x40);
                outPos[2] = *(f32*)(a + 0x44);
            }
            *(s32*)(a + 0x108) = 0;
        }
    }
    return result;
}

extern "C" s32 GetPlayerActorHandle(s32 player);
extern const f32 lbl_8053EF90;
static inline JGeometry::TVec3<f32> posXY(const f32* in) {
    return JGeometry::TVec3<f32>(in[0], in[1], 0.0f);
}
static inline JGeometry::TVec3<f32> scaledVel(u8* a) {
    JGeometry::TVec3<f32> v;
    v = *(JGeometry::TVec3<f32>*)(a + 0x3c);
    v.scale(3.0f);
    return v;
}
static inline void subVel(JGeometry::TVec3<f32>* out, const JGeometry::TVec3<f32>& pos, u8* a) {
    JGeometry::TVec3<f32> v;
    v = *(JGeometry::TVec3<f32>*)(a + 0x3c);
    v.scale(3.0f);
    out->sub(pos, v);
}
static inline void subScaledVel(JGeometry::TVec3<f32>* out, const f32* in, JGeometry::TVec3<f32> vel) {
    vel.scale(3.0f);
    out->sub(JGeometry::TVec3<f32>(in[0], in[1], 0.0f), vel);
}

extern "C" s32 Slk2_ResolveBoomerangHit(s32 player, const f32* in, JGeometry::TVec3<f32>* out, s32* outId) {
    s32 result = 0;
    if (outId != 0) {
        *outId = -1;
    }
    s32 id = GetPlayerActorHandle(player);
    if (id >= 0) {
        u8* a = (u8*)ActorPool_GetByHandle(GetActorPool(), id);
        if (a != 0 && a[0x11c] != 0 && *(u32*)(a + 0x1a0) == 'BOME') {
            result = 1;
            if (outId != 0) {
                *outId = id;
            }
            *(s32*)(a + 0x254) = 1;
            if (out != 0) {
                JGeometry::TVec3<f32> pos;
                JGeometry::TVec3<f32> scaled;
                scaled = *(JGeometry::TVec3<f32>*)(a + 0x3c);
                scaled.scale(3.0f);
                out->sub((pos.set(in[0], in[1], 0.0f), pos), scaled);
            }
        }
    }
    return result;
}

extern const f32 lbl_8053EF9C;

extern "C" s32 fn_801CC9F8(const f32* pos, s32 layer) {
    s32 result = 0;
    u8* mgr = GetAreaManager() + 0x10000;
    if (mgr[layer + 0x31df] != 0 && (u16)Map_GetTerrainAtPosition((void*)pos, layer) == 0) {
        if ((u16)Map_GetTerrainAtPosition(&JGeometry::TVec2<f32>(lbl_8053EF9C + pos[0], pos[1]), layer) == 0) {
            if ((u16)Map_GetTerrainAtPosition(&JGeometry::TVec2<f32>(pos[0] - lbl_8053EF9C, pos[1]), layer) == 0) {
                if ((u16)Map_GetTerrainAtPosition(&JGeometry::TVec2<f32>(pos[0], lbl_8053EF9C + pos[1]), layer) == 0) {
                    if ((u16)Map_GetTerrainAtPosition(&JGeometry::TVec2<f32>(pos[0], pos[1] - lbl_8053EF9C), layer) == 0) {
                        result = 1;
                    }
                }
            }
        }
    }
    return result;
}

extern "C" s32 RandomDirectionExcept(s32 exclude) {
    s32 list[3];
    s32 i = 0;
    s32* p = list;
    s32 n = i;
    for (; i < 4; i++) {
        if (i != exclude) {
            *p++ = i;
            n++;
        }
    }
    return list[RandomInt(n)];
}
struct CB270ResMgr {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void* get(u32 type, const char* name);
};
extern const f32 lbl_8053EF58;
extern const f32 lbl_8053EF5C;

extern "C" f32 fn_801CB270(const char* name, GXTexObj* tex, GXTlutObj* tlut) {
    ResTIMG* img = (ResTIMG*)(*(CB270ResMgr**)(gGameContext + GAME_UI_ARCHIVE))->get('TIMG', name);
    u32 mip = img->mIsMIPmapEnabled != 0;
    void* data = (u8*)img + (img->mImageDataOffset != 0 ? img->mImageDataOffset : 0x20);
    if (img->mPaletteFormat != 0) {
        GXInitTexObjCI(tex, data, img->mSizeX, img->mSizeY, (GXCITexFmt)img->mTextureFormat,
                       (GXTexWrapMode)img->mWrapS, (GXTexWrapMode)img->mWrapT, mip, 0);
        if (tlut != 0) {
            GXInitTlutObj(tlut, (u8*)img + img->mPaletteOffset, (GXTlutFmt)img->mLutFormat, (u16)img->mPaletteEntryCount);
        }
    } else {
        GXInitTexObj(tex, data, img->mSizeX, img->mSizeY, (GXTexFmt)img->mTextureFormat,
                     (GXTexWrapMode)img->mWrapS, (GXTexWrapMode)img->mWrapT, mip);
    }
    GXInitTexObjLOD(tex, (GXTexFilter)img->mMinFilterType, (GXTexFilter)img->mMagFilterType,
                    lbl_8053EF58 * img->mMinLOD, lbl_8053EF58 * img->mMaxLOD, lbl_8053EF5C * img->mLODBias,
                    (GXBool)img->mIsBiasClamp, (GXBool)img->mDoEdgeLOD, (GXAnisotropy)img->mIsMaxAnisotropy);
    return (f32)img->mSizeY * (lbl_8053EF60 / (f32)img->mSizeX);
}

extern "C" s32 fn_801CD398(s32 a, s32 b) {
    if (a == b) {
        return RandomDirectionExcept(a);
    } else {
        s32 list[2];
        s32* p = list;
        s32 n = 0;
        for (s32 i = 0; i < 4; i++) {
            if (i != a && i != b) {
                *p++ = i;
                n++;
            }
        }
        return list[RandomInt(n)];
    }
}

// Initialize the nine shared JAS memory pools and register their destructors.
#include "JSystem/JAudio/JASFakeMatchFSA.h"
#include "JSystem/JMath/JMath.h"
