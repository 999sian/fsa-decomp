// Game TU 801D6CEC-801D7AFC (unnamed). Function bodies adapted from EverydaySimpleDev/FSA-Decomp (CC0).
// Only functions that re-verify byte-exact are included; the rest remain asm.
#include "types.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JMath/JMath.h"
extern "C" void fn_801E4AB0(void* obj, s32 a, s32 b, f32 c);
extern const f32 lbl_8053F154;
extern const f32 lbl_8053F190;
extern const f32 lbl_8053F194;
extern const f32 lbl_8053F198;

extern "C" {
extern const f32 sBGBLZero;
}
extern "C" void fn_8021BD18(void* subObj, s32 arg);

extern "C" void fn_801D76B4(void* thisPtr)
{
    char* t = (char*)thisPtr;
    *(s32*)(t + 0x0) = -1;
    f32 c = sBGBLZero;
    *(s32*)(t + 0x4) = -1;
    *(s32*)(t + 0x8) = -1;
    *(s32*)(t + 0xc) = -1;
    *(s32*)(t + 0x10) = -1;
    *(s32*)(t + 0x14) = -1;
    *(s32*)(t + 0x18) = -1;
    *(s32*)(t + 0x1c) = -1;
    *(s32*)(t + 0x20) = -1;
    *(s32*)(t + 0x24) = -1;
    *(s32*)(t + 0x28) = -1;
    *(s32*)(t + 0x2c) = -1;
    *(s32*)(t + 0x30) = -1;
    *(s32*)(t + 0x34) = -1;
    *(s32*)(t + 0x38) = -1;
    *(s32*)(t + 0x3c) = -1;
    *(s32*)(t + 0x40) = 0;
    *(s32*)(t + 0x44) = 0;
    *(f32*)(t + 0x48) = c;
    *(f32*)(t + 0x4c) = c;
    *(f32*)(t + 0x50) = c;
    *(s16*)(t + 0x54) = 0;
    *(s16*)(t + 0x56) = 0;
    *(s8*)(t + 0x58) = 0;
    *(f32*)(t + 0x5c) = c;
    *(f32*)(t + 0x60) = c;
    *(s32*)(t + 0x64) = 0;
}

extern "C" void fn_801D6CEC(const f32* src, f32* dst) {
    dst[0] = src[0];
    dst[1] = src[5];
    dst[2] = sBGBLZero;
}

extern "C" void fn_801D6D08(u8* this_) {
    fn_801E4AB0(this_ + 0x28, 0x1e, 0x400, lbl_8053F154);
}

extern "C" void fn_801D7830(f32* v) {
    v[2] *= 0.97f;
    v[3] *= 0.97f;
    v[4] += -0.2f;
    if (v[4] < -4.0f) {
        v[4] = -4.0f;
    }
}

extern "C" void fn_801D7874(u8* this_) {
    *(s32*)(this_ + 0x0) = -1;
    this_[4] = 0;
    this_[5] = 0;
    *(f32*)(this_ + 0x8) = sBGBLZero;
    *(f32*)(this_ + 0xc) = sBGBLZero;
    *(f32*)(this_ + 0x10) = sBGBLZero;
}

extern "C" void fn_801D789C(void* child) {
    *(u8*)((char*)child + 0x0) = 0;
    *(s32*)((char*)child + 0x4) = 0;
    *(s32*)((char*)child + 0x8) = 0;
    fn_8021BD18((char*)child + 0xc, 2);
}

extern "C" void* GetActorPool(void);
extern "C" void* ActorPool_GetByHandle(void* base, s32 id);
extern "C" s32 Actor_CreateByID(void* base, u32 fourCC, u32 owner, void* posPtr, u32 param, s32 p6, s32 p7);
extern "C" u8 IsGbaRoom(s32 id);
extern "C" void __dl__FPv(void* p);
extern const f32 sBGBLTVOffsetY;
extern const f32 sBGBLGbaOffsetY;
extern const f32 lbl_8053F174;
extern const f32 lbl_8053F178;
extern "C" void BGBL_SetScale(u8* this_, f32 s);
extern "C" void ApproachAngleS16(void* p, s32 v, s32 n);
extern int __float_epsilon[];


struct Tu6CECVec { f32 x, y, z; };
static inline void tu6cec_set(f32* d, f32 x, f32 y, f32 z) { d[0] = x; d[1] = y; d[2] = z; }

static inline void tu6cec_kill(s32 id) {
    if (id >= 0) {
        char* a = (char*)ActorPool_GetByHandle(GetActorPool(), id);
        if (a != 0) {
            a[0x11c] = 0;
        }
    }
}

#include "Game/BGBLGroup.h"

struct Tu6CECIds {
    Tu6CECIds() {
        for (int i = 0; i < BGBL_RING_COUNT; i++) {
            ids[i] = -1;
        }
    }
    s32 ids[BGBL_RING_COUNT];
};

struct Tu6CECGroup : Tu6CECIds {
    void init() {
        ids[0] = -1;
        f32 c = sBGBLZero;
        ids[1] = -1;
        ids[2] = -1;
        ids[3] = -1;
        ids[4] = -1;
        ids[5] = -1;
        ids[6] = -1;
        ids[7] = -1;
        ids[8] = -1;
        ids[9] = -1;
        ids[10] = -1;
        ids[11] = -1;
        ids[12] = -1;
        ids[13] = -1;
        ids[14] = -1;
        ids[15] = -1;
        mRoom = 0;
        mState = BGBL_IDLE;
        pos[0] = c;
        pos[1] = c;
        pos[2] = c;
        mAngle = 0;
        mAngularSpeed = 0;
        mBrake = 0;
        mRadius = c;
        mScale = c;
        mExpandFrame = 0;
    }
    Tu6CECGroup();
    void init3() {
        for (int i = 0; i < BGBL_RING_COUNT; i++) {
            ids[i] = -1;
        }
        mRoom = 0;
        mState = BGBL_IDLE;
        pos[0] = sBGBLZero;
        pos[1] = sBGBLZero;
        pos[2] = sBGBLZero;
        mAngle = 0;
        mAngularSpeed = 0;
        mBrake = 0;
        mRadius = sBGBLZero;
        mScale = sBGBLZero;
        mExpandFrame = 0;
    }
    ~Tu6CECGroup();
    void release() { s32* p = ids; for (int i = 0; i < BGBL_RING_COUNT; i++) { tu6cec_kill(*p); p++; } }
    /* 0x40 */ s32 mRoom;
    /* 0x44 */ s32 mState;
    /* 0x48 */ f32 pos[3];
    /* 0x54 */ s16 mAngle;
    /* 0x56 */ s16 mAngularSpeed;
    /* 0x58 */ s8 mBrake;
    /* 0x5c */ f32 mRadius;
    /* 0x60 */ f32 mScale;
    /* 0x64 */ s32 mExpandFrame;
};

extern "C" void fn_801D74E0(Tu6CECGroup* g, Tu6CECVec p, s32 kind) {
    g->init3();
    g->mRoom = kind;
    tu6cec_set(g->pos, p.x, sBGBLTVOffsetY + p.y, p.z);
    if (IsGbaRoom(g->mRoom)) {
        g->pos[1] = sBGBLGbaOffsetY + p.y;
    }
    s32 n;
    if (IsGbaRoom(g->mRoom)) {
        g->mState = BGBL_SINGLE;
        n = 1;
    } else {
        g->mState = BGBL_EXPANDING;
        n = BGBL_RING_COUNT;
    }
    for (int i = 0; i < n; i++) {
        g->ids[i] = Actor_CreateByID(GetActorPool(), 'BGBL', g->mRoom, g->pos, 0, -1, -1);
    }
}

extern "C" void fn_801D7638(Tu6CECGroup* g) {
    s32* p = g->ids;
    s32 id;
    for (int i = 0; i < BGBL_RING_COUNT; i++) {
        id = *p;
        tu6cec_kill(id);
        p++;
    }
}

Tu6CECGroup::~Tu6CECGroup() {
    release();
}

Tu6CECGroup::Tu6CECGroup() {
    mRoom = 0;
    mState = BGBL_IDLE;
    pos[0] = sBGBLZero;
    pos[1] = sBGBLZero;
    pos[2] = sBGBLZero;
    mAngle = 0;
    mAngularSpeed = 0;
    mBrake = 0;
    mRadius = sBGBLZero;
    mScale = sBGBLZero;
    mExpandFrame = 0;
}

extern int __float_epsilon[];
extern const f32 lbl_8053F158;
extern const f32 lbl_8053F15C;
extern const f32 lbl_8053F160;
extern const f32 lbl_8053F164;
extern const f32 lbl_8053F168;

struct Tu6CECUtil {
    static f32 inv_sqrt(f32 x) {
        if (x <= sBGBLZero)
            return x;
        f32 y = __frsqrte(x);
        y = lbl_8053F160 * y * (lbl_8053F164 - (x * (y * y)));
        return y;
    }
};
static inline f32 tu6cec_invSqrt(f32 x) { return Tu6CECUtil::inv_sqrt(x); }


struct Tu6CECVec2 {
    f32 x, y;
    void normalize() {
        f32 sq = x * x + y * y;
        if (sq <= lbl_8053F158 * *(f32*)__float_epsilon) {
            return;
        }
        f32 inv = tu6cec_invSqrt(sq);
        x *= inv;
        y *= inv;
    }
    void normalizeOr(f32 dx, f32 dy) {
        f32 sq = x * x + y * y;
        if (sq <= lbl_8053F158 * *(f32*)__float_epsilon) {
            x = dx;
            y = dy;
        } else {
            normalize();
        }
    }
};

static inline void tu6cec_scale(f32& x, f32& y, f32 s) { x *= s; y *= s; }
extern "C" void fn_801D6D38(char* p, Tu6CECVec2* in) {
    f32 y = in->y;
    f32 x = in->x;
    f32 sq = x * x + y * y;
    if (sq <= lbl_8053F158 * *(f32*)__float_epsilon) {
        x = sBGBLZero;
        y = lbl_8053F15C;
    } else {
        f32 sq2 = x * x + y * y;
        if (!(sq2 <= lbl_8053F158 * *(f32*)__float_epsilon)) {
            f32 inv = tu6cec_invSqrt(sq2);
            x *= inv;
            y *= inv;
        }
    }
    tu6cec_scale(x, y, lbl_8053F168);
    fn_801E4AB0(p, 0x3c, 0x2000, x);
    fn_801E4AB0(p + 0x14, 0x3c, 0x2000, y);
}

// Moves value towards target so that it arrives in `frames` frames.
static inline void tu6cec_ease(f32& value, f32 target, f32 frames) {
    if (frames < *(f32*)__float_epsilon) {
        value = target;
    } else {
        value += (1.0f / frames) * (target - value);
    }
}

#pragma opt_lifetimes off
extern "C" void BGBLGroup_Update(Tu6CECGroup* group, const f32* origin) {
    // Keep the GBA projectile at the origin offset or expand and rotate the TV ring.
    s32 singleHandle;
    s32 handle;
    int i;
    tu6cec_set(group->pos, origin[0], sBGBLTVOffsetY + origin[1], origin[2]);
    if (IsGbaRoom(group->mRoom)) {
        group->pos[1] = sBGBLGbaOffsetY + origin[1];
    }
    switch (group->mState) {
    case BGBL_IDLE:
    case BGBL_LAUNCHED:
        break;
    case BGBL_SINGLE: {
        singleHandle = group->ids[0];
        if (singleHandle >= 0) {
            char* projectile = (char*)ActorPool_GetByHandle(GetActorPool(), singleHandle);
            if (projectile != 0) {
                *(JGeometry::TVec3<f32>*)(projectile + 0xc) = *(JGeometry::TVec3<f32>*)group->pos;
            }
        }
        break;
    }
    case BGBL_EXPANDING:
        group->mExpandFrame++;
        if (group->mExpandFrame >= BGBL_EXPAND_FRAMES) {
            group->mState = BGBL_ORBITING;
        } else {
            f32 framesLeft = (f32)(BGBL_EXPAND_FRAMES - group->mExpandFrame);
            tu6cec_ease(group->mScale, 1.0f, framesLeft);
            tu6cec_ease(group->mRadius, 60.0f, framesLeft);
        }
        break;
    case BGBL_ORBITING:
        if ((u8)group->mBrake != 0) {
            ApproachAngleS16(&group->mAngularSpeed, 0, 0x20);
        } else {
            ApproachAngleS16(&group->mAngularSpeed, 0x100, 0x10);
        }
        group->mAngle += group->mAngularSpeed;
        break;
    }
    switch (group->mState) {
    case BGBL_EXPANDING:
    case BGBL_ORBITING: {
        for (i = 0; i < BGBL_RING_COUNT; i++) {
            handle = group->ids[i];
            if (handle >= 0) {
                char* projectile = (char*)ActorPool_GetByHandle(GetActorPool(), handle);
                if (projectile != 0) {
                    u16 angle = -(s16)(group->mAngle + i * BGBL_ANGLE_STEP);
                    f32 offsetX;
                    f32 radius;
                    f32 z;
                    z = group->pos[2];
                    radius = group->mRadius;
                    offsetX = sBGBLZero;
                    f32 centerY = group->pos[1];
                    f32 centerX = group->pos[0];
                    f32 sine = JMath::sincosTable_.mTable[angle >> 5].first;
                    f32 cosine = JMath::sincosTable_.mTable[angle >> 5].second;
                    f32 x = centerX + (offsetX * cosine - radius * sine);
                    f32 y = centerY + (offsetX * sine + radius * cosine);
                    JGeometry::TVec3<f32> position;
                    position.x = x;
                    position.y = y;
                    position.z = z;
                    *(JGeometry::TVec3<f32>*)(projectile + 0xc) = position;
                    if (group->mState == BGBL_EXPANDING) {
                        BGBL_SetScale((u8*)projectile, group->mScale);
                    }
                }
            }
        }
    }
    }
}
#pragma opt_lifetimes reset
extern "C" f32* GetPlayerPosition(s32 idx);
extern "C" s32 RandomInt(s32 n);
extern const f32 lbl_8053F174;
extern const f32 lbl_8053F188;

struct Tu6CECVel { f32 x, y, z; };

static inline void tu6cec_orbit(JGeometry::TVec3<f32>& out, const f32* center, f32 ox, f32 oy, s16 ang) {
    out.z = center[2];
    f32 cy = center[1];
    f32 cx = center[0];
    f32 sn = JMASSin(ang);
    f32 cs = JMASCos(ang);
    f32 x = cx + (ox * cs - oy * sn);
    f32 y = cy + (ox * sn + oy * cs);
    out.x = x;
    out.y = y;
}

extern "C" void fn_801D70BC(Tu6CECGroup* g, Tu6CECVec p, s32 player) {
    tu6cec_set(g->pos, p.x, sBGBLTVOffsetY + p.y, p.z);
    if (IsGbaRoom(g->mRoom)) {
        g->pos[1] = sBGBLGbaOffsetY + p.y;
    }
    s32 id = g->ids[0];
    if (id >= 0) {
        char* a = (char*)ActorPool_GetByHandle(GetActorPool(), id);
        if (a != 0) {
            f32 vx, vy;
            if (player >= 0 && player < 4) {
                f32 dx, dy;
                dy = GetPlayerPosition(player)[1] - *(f32*)(a + 0x10);
                dx = GetPlayerPosition(player)[0] - *(f32*)(a + 0xc);
                f32 sq = dx * dx + dy * dy;
                if (sq <= lbl_8053F158 * *(f32*)__float_epsilon) {
                    dx = lbl_8053F174;
                    dy = sBGBLZero;
                } else {
                    f32 sq2 = dx * dx + dy * dy;
                    if (!(sq2 <= lbl_8053F158 * *(f32*)__float_epsilon)) {
                        f32 inv = tu6cec_invSqrt(sq2);
                        dx *= inv;
                        dy *= inv;
                    }
                }
                s16 ang = -(s16)(RandomInt(0xe39) - 0x71c);
                f32 cs = JMASCos(ang);
                f32 sn = JMASSin(ang);
                vx = dx * cs - dy * sn;
                vy = dx * sn + dy * cs;
            } else {
                s16 ang = RandomInt(0x10000);
                vy = JMASCos(ang);
                vx = JMASSin(ang);
            }
            vx *= lbl_8053F188;
            vy *= lbl_8053F188;
            *(JGeometry::TVec3<f32>*)(a + 0x3c) = JGeometry::TVec3<f32>(vx, vy, sBGBLZero);
        }
    }
    g->mState = BGBL_LAUNCHED;
}

extern const f32 lbl_8053F18C;
extern "C" u8 sincosTable___5JMath[];

extern "C" void fn_801D72C0(Tu6CECGroup* g, Tu6CECVec p) {
    s16 off;
    s32 id;
    int i;
    tu6cec_set(g->pos, p.x, sBGBLTVOffsetY + p.y, p.z);
    if (IsGbaRoom(g->mRoom)) {
        g->pos[1] = sBGBLGbaOffsetY + p.y;
    }
    i = 0;
    off = 0;
    for (; i < BGBL_RING_COUNT; i++, off += BGBL_ANGLE_STEP) {
        id = g->ids[i];
        if (id >= 0) {
            char* projectile = (char*)ActorPool_GetByHandle(GetActorPool(), id);
            if (projectile != 0) {
                s16 ang = -(s16)(g->mAngle + off);
                JGeometry::TVec3<f32> d;
                const f32& radius = g->mRadius;
                f32 posZ = g->pos[2];
                struct Center {
                    static f32 rotateX(f32 x, f32 y, f32 sn, f32 cs) { return x * cs - y * sn; }
                    static f32 rotateY(f32 x, f32 y, f32 sn, f32 cs) { return x * sn + y * cs; }
                    static f32 getX(const Tu6CECGroup* g) { return g->pos[0]; }
                    static const f32& getY(const Tu6CECGroup* g) { return g->pos[1]; }
                };
                
                const f32& sine = JMASSin(ang);
                f32 cosine = JMASCos(ang);
                f32 offsetX = 0.0f;
                f32 dx = Center::rotateX(offsetX, radius, sine, cosine);
                f32 x = Center::getX(g) + dx;
                f32 y = Center::getY(g) + Center::rotateY(offsetX, radius, sine, cosine);
                d.x = x;
                d.y = y;
                d.z = posZ;
                d.sub(*(JGeometry::TVec3<f32>*)g->pos);
                d.normalize();
                d.scale(lbl_8053F18C);
                *(JGeometry::TVec3<f32>*)(projectile + 0x3c) = JGeometry::TVec3<f32>(d.x, d.y, 0.0f);
            }
        }
    }
    g->mState = BGBL_LAUNCHED;
}

// The compiler generates __sinit here to initialize nine JAudio pools and register their destructors.
#include "JSystem/JAudio/JASFakeMatchFSA.h"
