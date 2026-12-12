#include "types.h"
#include "Game/SinitPoolChain.h"
#include "JSystem/JGeometry.h"

extern "C" void fn_801EE434(void*);
extern "C" void __dl__FPv(void*);
extern const float lbl_8053F69C;
extern const float lbl_8053F6A0;
extern const float lbl_8053F6A4;
extern const float lbl_8053F6A8;
extern const float lbl_8053F6AC;
extern const float lbl_8053F6B0;
extern const float lbl_8053F678;
extern "C" u16 fn_801CD664(s32);
extern const float lbl_8053F67C;
extern const float lbl_8053F698;
extern "C" char sincosTable___5JMath[];
extern "C" void* fn_8013CC50(void* mgr, f32* pos, u16 id, s32 a, s32 b, s32 c, s32 d, s32 e, f32 scale);
extern "C" void fn_801EB1F4(char* p, JGeometry::TVec3<f32>* a, JGeometry::TVec3<f32>* out);
extern "C" void fn_801CD950(f32* value, f32 target, f32 step);

static inline f32 pushMin(f32 a, f32 b) {
    return __fsel(a - b, b, a);
}

static inline f32 pushSq(const f32 v) {
    return v * v;
}

static inline f32 pushDistSq(f32 x1, f32 x2, f32 y1, f32 y2) {
    f32 dx = x1 - x2;
    f32 dy = y1 - y2;
    f32 dxx = dx * dx;
    f32 dyy = dy * dy;
    return dxx + dyy;
}

static inline f32 pushDistSqC(const f32 x2, const f32 y2, const f32 x1, const f32 y1) {
    f32 dx = x1 - x2;
    f32 dy = y1 - y2;
    f32 dxx = dx * dx;
    f32 dyy = dy * dy;
    return dxx + dyy;
}

static inline bool pushInRange(f32 x1, f32 y1, f32 x2, f32 y2, f32 r) {
    f32 dx = x1 - x2;
    f32 dy = y1 - y2;
    f32 dxx = dx * dx;
    f32 dyy = dy * dy;
    return dxx + dyy <= r * r;
}

static inline bool pushInRangeA(char* __restrict p, f32 x, f32 y) {
    f32 dx = x - *(f32*)(p + 0x0);
    f32 dy = y - *(f32*)(p + 0x4);
    f32 dxx = dx * dx;
    f32 dyy = dy * dy;
    f32 r = *(f32*)(p + 0x1c);
    return dxx + dyy <= r * r;
}

static inline bool pushInRangeY(f32 y1, f32 x1, f32 y2, f32 x2, f32 r) {
    f32 dx = x1 - x2;
    f32 dy = y1 - y2;
    f32 dxx = dx * dx;
    f32 dyy = dy * dy;
    return dxx + dyy <= r * r;
}

static inline bool pushInRangeB(f32 dx, f32 dy, f32 r) {
    f32 dxx = dx * dx;
    f32 dyy = dy * dy;
    return dxx + dyy <= r * r;
}

static inline void pushRotate(JGeometry::TVec2<f32>& v, const f32 x, const f32 y, const s16 ang) {
    v.set(x * JMASCos(ang) - y * JMASSin(ang), x * JMASSin(ang) + y * JMASCos(ang));
}

static inline void calcPush(char* p, const JGeometry::TVec3<f32>* v, JGeometry::TVec3<f32>* out) {
    out->set(0.0f, 0.0f, 0.0f);
    if (v->z <= *(f32*)(p + 0x14)) {
        f32 dx = v->x - *(f32*)(p + 0x0);
        f32 dy = v->y - *(f32*)(p + 0x4);
        f32 dx2 = dx * dx;
        f32 dy2 = dy * dy;
        f32 d = JMAFastSqrt(dx2 + dy2);
        if (d <= *(f32*)(p + 0x18)) {
            f32 t = 0.0f;
            if (*(f32*)(p + 0x18) != *(f32*)(p + 0x1c)) {
                t = (d - *(f32*)(p + 0x18)) * (1.0f / (*(f32*)(p + 0x1c) - *(f32*)(p + 0x18)));
            }
            if (t > 1.0f) {
                t = 1.0f;
            } else if (t < 0.0f) {
                t = 0.0f;
            }
            f32 m = t * (*(f32*)(p + 0x24) - *(f32*)(p + 0x20)) + *(f32*)(p + 0x20);
            out->sub(*(JGeometry::TVec3<f32>*)p, *v);
            out->z = 0.0f;
            out->normalize();
            out->scale(pushMin(d, m));
        }
    }
}

extern "C" void fn_801EB00C(char* p, JGeometry::TVec3<f32>* a, JGeometry::TVec3<f32>* out) {
    JGeometry::TVec3<f32> dir;
    JGeometry::TVec3<f32> b;

    calcPush(p, a, &dir);
    fn_801EB1F4(p, a, &b);
    out->set(dir);
    *out += b;
}

extern "C" void fn_801EB1F4(char* __restrict p, JGeometry::TVec3<f32>* __restrict a, JGeometry::TVec3<f32>* out) {
    out->set(0.0f, 0.0f, 0.0f);
    if (a->z <= *(f32*)(p + 0x14)) {
        f32 rad = *(f32*)(p + 0x1c);
        if (pushDistSq(a->x, *(f32*)(p + 0x0), a->y, *(f32*)(p + 0x4)) <= rad * rad) {
            f32 dy = a->y;
            f32 dx = a->x;
            dy -= *(f32*)(p + 0x4);
            dx -= *(f32*)(p + 0x0);
            s16 ang = -*(s16*)(p + 0x30);
            f32 c = JMASCos(ang);
            f32 s = JMASSin(ang);
            JGeometry::TVec2<f32> dir(dx * c - dy * s, dx * s + dy * c);
            if (dir.squared() <= JGeometry::TUtilf::epsilon()) {
                dir.set(0.0f, 0.1f);
            } else {
                f32 len = dir.length();
                fn_801CD950(&len, *(f32*)(p + 0x1c), *(f32*)(p + 0x28));
                dir.normalize();
                dir.scale(len);
            }
            f32 x = dir.x;
            f32 y = dir.y;
            x += *(f32*)(p + 0x0);
            y += *(f32*)(p + 0x4);
            JGeometry::TVec3<f32> pos(x, y, a->z);
            out->sub(pos, *a);
            out->z = *(f32*)(p + 0x2c);
        }
    }
}

extern "C" void* fn_8013C824(void);
extern "C" void forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(void* mgr, void* emitter);
extern "C" void fn_8013CB44(void* obj, void* p, s32 a, s32 b, s32 c);
extern "C" void fn_801CD950(f32* value, f32 target, f32 step);
extern const float lbl_8053F690;
extern const float lbl_8053F694;

// The effect has been told to stop and has faded out completely.
static inline u8 isFadedOut(const char* p) {
    s32 ret = 0;
    if (*(u8*)(p + 0x5c) != 0 && 0.0f == *(f32*)(p + 0x54)) {
        ret = 1;
    }
    return ret;
}

static inline void setVec(f32* v, const f32 x, const f32 y, const f32 z) {
    v[0] = x;
    v[1] = y;
    v[2] = z;
}

struct EffectMgr {
    u8 pad[0xc];
    void* mgr;
};

extern "C" void fn_801EB418(char* p, JGeometry::TVec3<f32>* a) {
    f32 x;
    f32 ry;
    f32 y;
    f32 z;
    f32 rx;
    bool del;
    s32 off;
    void** slot;
    u8 flag;
    s32 i;

    f32 py = a->y;
    f32 px = a->x;
    *(f32*)(p + 0x0) = px;
    f32 pz = a->z;
    *(f32*)(p + 0x4) = py;
    *(f32*)(p + 0x8) = pz;
    *(s16*)(p + 0x5e) += 0x16a;

    if (*(f32*)(p + 0x54) != *(f32*)(p + 0x58)) {
        f32 step = lbl_8053F690;
        if (*(f32*)(p + 0x54) > *(f32*)(p + 0x58)) {
            step = lbl_8053F694;
        }
        fn_801CD950((f32*)(p + 0x54), *(f32*)(p + 0x58), step);
    }

    del = isFadedOut(p) != 0;
    flag = (u8)(s32)*(f32*)(p + 0x54);
    rx = lbl_8053F678;
    z = a->z;
    y = a->y;
    ry = lbl_8053F698;
    x = a->x;
    slot = (void**)p;
    for (i = 0, off = 0; i < 7; i++, off += 0x1f70, slot++) {
        s16 t = (s16)(*(s16*)(p + 0x5e) + off);
        u32 idx = (u32)(-(s32)t) >> 2 & 0x3ff8;
        f32* tbl = (f32*)(sincosTable___5JMath + idx);
        f32 sn = tbl[0];
        f32 cs = tbl[1];
        JGeometry::TVec2<f32> rot(rx * cs - ry * sn, rx * sn + ry * cs);
        JGeometry::TVec3<f32> v(x + rot.x, y + rot.y, z);

        if (slot[13] != 0) {
            if (del) {
                EffectMgr* m = (EffectMgr*)fn_8013C824();
                forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(m->mgr, slot[13]);
                slot[13] = 0;
            } else {
                fn_8013CB44(slot[13], &v, *(s32*)(p + 0xc), *(s32*)(p + 0x10), 1);
                *(u8*)((char*)slot[13] + 0xbb) = flag;
            }
        }
        if (i == 0 && *(void**)(p + 0x50) != 0) {
            if (del) {
                EffectMgr* m = (EffectMgr*)fn_8013C824();
                forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(m->mgr, *(void**)(p + 0x50));
                *(void**)(p + 0x50) = 0;
            } else {
                fn_8013CB44(*(void**)(p + 0x50), &v, *(s32*)(p + 0xc), *(s32*)(p + 0x10), 1);
                *(u8*)((char*)*(void**)(p + 0x50) + 0xbb) = flag;
            }
        }
    }
}

extern "C" int fn_801EB648(void* param_1) {
    int result = 0;
    if ((unsigned char)(int)*(float*)((char*)param_1 + 0x54) != 0) {
        unsigned int* p = (unsigned int*)((char*)param_1 + 0x34);
        unsigned int v;
        v = p[0];
        if (v != 0) {
            result = 1;
        } else {
            p = (unsigned int*)((char*)p + 4);
            v = *(unsigned int*)((char*)p + 0x30);
            if (v != 0) {
                result = 1;
            } else {
                v = *(unsigned int*)((char*)p + 0x34);
                p = (unsigned int*)((char*)p + 4);
                if (v != 0) {
                    result = 1;
                } else {
                    v = *(unsigned int*)((char*)p + 0x34);
                    p = (unsigned int*)((char*)p + 4);
                    if (v != 0) {
                        result = 1;
                    } else {
                        v = *(unsigned int*)((char*)p + 0x34);
                        p = (unsigned int*)((char*)p + 4);
                        if (v != 0) {
                            result = 1;
                        } else {
                            v = *(unsigned int*)((char*)p + 0x34);
                            p = (unsigned int*)((char*)p + 4);
                            if (v != 0) {
                                result = 1;
                            } else {
                                v = *(unsigned int*)((char*)p + 0x34);
                                if (v != 0) {
                                    result = 1;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return result;
}

extern "C" void fn_801EB710(char* this_, void* mgr, f32* src) {
    int i;
    f32 v[3];
    f32 scale;
    f32 z;
    f32 y;
    f32 x;
    f32 rot;
    x = src[0];
    y = src[1];
    z = src[2];
    *(f32*)(this_ + 0x0) = x;
    *(f32*)(this_ + 0x4) = y;
    *(f32*)(this_ + 0x8) = z;
    *(u8*)(this_ + 0x5c) = 0;
    u8 flag = (u8)(s32)*(f32*)(this_ + 0x54);
    rot = lbl_8053F678;
    scale = lbl_8053F698;
    for (i = 0; i < 7; i++) {
        s16 t = (s16)(*(s16*)(this_ + 0x5e) + i * 0x1f70);
        u32 idx = (u32)(-(s32)t) >> 2 & 0x3ff8;
        f32* tbl = (f32*)(sincosTable___5JMath + idx);
        f32 sn = tbl[0];
        f32 cs = tbl[1];
        v[0] = x + (rot * cs - scale * sn);
        v[1] = y + (rot * sn + scale * cs);
        v[2] = z;
        void** slot = (void**)this_ + i;
        if (slot[13] == 0) {
            slot[13] = fn_8013CC50(mgr, v, (u16)(i + 0x233), *(s32*)(this_ + 0xc), *(s32*)(this_ + 0x10), 0, 0, 1, lbl_8053F67C);
            if (slot[13] != 0) {
                *(u8*)((char*)slot[13] + 0xbb) = flag;
            }
        }
        if (i == 0 && *(s32*)(this_ + 0x50) == 0) {
            *(void**)(this_ + 0x50) = fn_8013CC50(mgr, v, 0x23a, *(s32*)(this_ + 0xc), *(s32*)(this_ + 0x10), 0, 0, 1, lbl_8053F67C);
            if (*(s32*)(this_ + 0x50) != 0) {
                *(u8*)(*(char**)(this_ + 0x50) + 0xbb) = flag;
            }
        }
    }
}

extern "C" char* dtor_801EB8CC(char* p, s16 freeFlag) {
    if (p != 0) {
        for (s32 i = 0; i < 7; i++) {
            fn_801EE434(*(void**)(p + 0x34 + i * 4));
        }
        fn_801EE434(*(void**)(p + 0x50));
        if (freeFlag > 0) {
            __dl__FPv(p);
        }
    }
    return p;
}

extern "C" char* fn_801EB950(char* p) {
    *(f32*)(p + 0x0) = lbl_8053F678;
    *(f32*)(p + 0x4) = lbl_8053F678;
    *(f32*)(p + 0x8) = lbl_8053F678;
    *(s32*)(p + 0xC) = 1;
    *(s32*)(p + 0x10) = 1;
    *(f32*)(p + 0x14) = lbl_8053F69C;
    *(f32*)(p + 0x18) = lbl_8053F6A0;
    *(f32*)(p + 0x1C) = lbl_8053F6A4;
    *(f32*)(p + 0x20) = lbl_8053F6A8;
    *(f32*)(p + 0x24) = lbl_8053F6AC;
    *(f32*)(p + 0x28) = lbl_8053F6B0;
    *(f32*)(p + 0x2C) = lbl_8053F6AC;
    *(s16*)(p + 0x30) = 0x600;
    *(s32*)(p + 0x50) = 0;
    *(f32*)(p + 0x54) = lbl_8053F678;
    *(f32*)(p + 0x58) = lbl_8053F678;
    *(u8*)(p + 0x5C) = 0;
    *(s16*)(p + 0x5E) = fn_801CD664(0x10000);
    *(s32*)(p + 0x34) = 0;
    *(s32*)(p + 0x38) = 0;
    *(s32*)(p + 0x3C) = 0;
    *(s32*)(p + 0x40) = 0;
    *(s32*)(p + 0x44) = 0;
    *(s32*)(p + 0x48) = 0;
    *(s32*)(p + 0x4C) = 0;
    return p;
}

extern "C" void fn_801EBA14(char* p) {
    *(s32*)(p + 0x0) = 1;
    *(s32*)(p + 0x4) = 1;
    *(f32*)(p + 0x8) = lbl_8053F69C;
    *(f32*)(p + 0xc) = lbl_8053F6A0;
    *(f32*)(p + 0x10) = lbl_8053F6A4;
    *(f32*)(p + 0x14) = lbl_8053F6A8;
    *(f32*)(p + 0x18) = lbl_8053F6AC;
    *(f32*)(p + 0x1c) = lbl_8053F6B0;
    *(f32*)(p + 0x20) = lbl_8053F6AC;
    *(s16*)(p + 0x24) = 0x600;
}

void __sinit_tu_801EB00C_cpp(void) {}

