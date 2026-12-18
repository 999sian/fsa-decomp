#include "types.h"
#define GAME_ACTOR_USE_SDK_VEC
#include "Game/Actor.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JMath/JMath.h"
#include "Game/SinitPoolChain.h"

// Trail of up to 16 points (count at +0x2a8 of fn_801D1974_obj).
struct PointTrail {
    s32 count;
    JGeometry::TVec2<f32> pts[16];

    JGeometry::TVec2<f32>& get(s32 i) {
        if (count <= i) {
            i = 0;
        }
        return pts[i];
    }
    void removeFront() {
        if (count >= 1) {
            s32 n = count - 1;
            for (s32 i = 0; i < n; i++) {
                s32 j = i + 1;
                pts[i].x = pts[j].x;
                pts[i].y = pts[j].y;
            }
            count = n;
        }
    }
    void add(const JGeometry::TVec2<f32>& p) {
        if (count < 16) {
            pts[count].x = p.x;
            pts[count].y = p.y;
            count++;
        }
    }
};

struct fn_801D1974_obj {
    void* vtbl;
    u8 pad04[0xc - 4];
    JGeometry::TVec3<f32> m00c;
    u8 pad[0x2a8 - 0x18];
    s32 m2a8;
    JGeometry::TVec2<f32> m2ac[16];
    f32 m32c;
    f32 m330;
    f32 m334;
    s32 m338;
    s16 m33c;

    PointTrail& trail() { return *(PointTrail*)&m2a8; }
    JGeometry::TVec2<f32>& pointAt(s32 i) { return m2ac[i]; }
    s32 pointIndex(s32 i) {
        if (m2a8 <= i) i = 0;
        return i;
    }
    JGeometry::TVec2<f32>& point(s32 i) {
        return m2ac[pointIndex(i)];
    }
    void popPoint() {
        if (m2a8 >= 1) {
            int n = m2a8 - 1;
            for (int i = 0; i < n; i++) {
                int j = i + 1;
                fn_801D1974_obj* from = (fn_801D1974_obj*)((u8*)this + j * 8);
                trail().pts[i].x = from->m2ac[0].x;
                trail().pts[i].y = from->m2ac[0].y;
            }
            m2a8 = n;
        }
    }
    void pushPoint(f32 x, f32 y) {
        if (m2a8 < 16) {
            fn_801D1974_obj* dst = (fn_801D1974_obj*)((u8*)this + m2a8 * 8);
            dst->m2ac[0].x = x;
            dst->m2ac[0].y = y;
            m2a8++;
        }
    }
    void pushPoint(const JGeometry::TVec2<f32>& p) {
        if (m2a8 < 16) {
            fn_801D1974_obj* dst = (fn_801D1974_obj*)((u8*)this + m2a8 * 8);
            dst->m2ac[0].x = p.x;
            dst->m2ac[0].y = p.y;
            m2a8++;
        }
    }
};

extern const f32 lbl_8053F018;
extern const f32 lbl_8053F01C;
extern const f64 lbl_8053F020;
extern const f32 lbl_8053F028;
extern void* lbl_804A46F4[];
extern "C" void fn_801D0F40(void* p);
extern "C" void __construct_array(void* ptr, void* ctor, void* dtor, u32 size, u32 n);
extern "C" void __ct__Q29JGeometry8TVec2_f_Fv();
extern "C" u8 fn_801F320C(void* a, s32 x);
extern "C" u8 fn_801F329C(void* a, s32 x);
extern "C" u8 fn_801CF888(void* this_, void* a, void* b, s32 c);
extern "C" void fn_801CD150(const JGeometry::TVec3<f32>* src, JGeometry::TVec3<f32>* dst);
extern "C" void fn_8022E114(int index, JGeometry::TVec3<f32>* a0);
extern const f32 lbl_8053F02C;
extern const f32 lbl_8053F030;
extern "C" u8 fn_801D0B44(void* this_);
extern "C" u16 fn_802265FC(JGeometry::TVec3<f32>* a, s32 room);
extern "C" const JGeometry::TVec3<f32>* fn_8023E578(s32 idx);
extern "C" const JGeometry::TVec3<f32>* GetPlayerPosition(s32 idx);
typedef u8 (*VirtFn)(void*, s32, void*);

static inline s16 dirToAngle(const JGeometry::TVec2<f32>& v) {
    f32 radian = JMath::atanTable_.atan2_(v.x, v.y);
    return (s16)(radian * lbl_8053F018);
}

// Distance between two angles, in degrees.
static inline f32 angleDistance(s16 a, s16 b) {
    s16 diff = a - b;
    f32 distance = __fabsf((f32)diff);
    return lbl_8053F01C * distance;
}

static inline f32 angleToDegree(f32 angle) { return lbl_8053F01C * angle; }

// True if a is closer to target than b.
static inline bool isNearerAngle(s16 target, s16 a, s16 b) {
    f32 distA = __fabsf((f32)(s16)(target - a));
    f32 distB = __fabsf((f32)(s16)(target - b));
    return angleToDegree(distA) < angleToDegree(distB);
}

#pragma opt_propagation off
extern "C" void fn_801D11FC(u8* this_)
{
    s16 minus;
    s16 plus;
    s16 target = dirToAngle(*(JGeometry::TVec2<f32>*)(this_ + 0x264));
    s16 cur = *(s16*)(this_ + 0x33c);
    plus = cur + 0x5b0;
    f32 plusDist = angleDistance(target, plus);
    minus = cur - 0x5b0;
    if (plusDist < angleDistance(target, minus)) {
        *(s16*)(this_ + 0x33c) = plus;
    } else {
        *(s16*)(this_ + 0x33c) = minus;
    }
}
#pragma opt_propagation reset
extern "C" s32 fn_801D12CC(fn_801D1974_obj* this_) {
    fn_801D1974_obj* object = this_;
    s32 ret = 0;
    u8 lost;
    s32 idx;
    u8 far_;
    s32 i;
    s32 n;
    JGeometry::TVec3<f32> v;
    JGeometry::TVec3<f32> p;
    JGeometry::TVec3<f32> tmp;
    JGeometry::TVec3<f32> pos;

    if (object->m338 >= 0 && ((u8 (*)(void*, s32))fn_801D0B44)(object, object->m338)) {
        idx = object->m338;
        fn_8022E114(idx, &pos);
        if (fn_801F329C(object, idx)) {
            fn_801CD150(&pos, &tmp);
            v.x = tmp.x;
            v.y = tmp.y;
            v.z = tmp.z;
        } else {
            v.x = pos.x;
            v.y = pos.y;
            v.z = pos.z;
        }
        p.x = v.x;
        p.y = v.y;
        p.z = lbl_8053F028;
        if ((u8)((Actor*)object)->v17(*(s32*)((u8*)object + 4), (f32*)&p)) {
            s32 kind = fn_802265FC(&v, *(s32*)((u8*)object + 4));
            if (kind >= 0x2c || kind < 0x27) {
                object->m2a8 = 0;
                return 0;
            }
        }
        ret = 1;
        if (!fn_801CF888(object, &object->m00c, &v, *(s32*)((u8*)object + 4))) {
            object->m2a8 = 0;
            ((JGeometry::TVec3<f32>*)&object->m32c)->set(v.x, v.y, lbl_8053F028);
        } else {
            if (object->m2a8 >= 1) {
                f32 dy;
                f32 dx;
                dx = object->m32c - object->m00c.x;
                dy = object->m330 - object->m00c.y;
                f32 r = lbl_8053F02C + *(f32*)((u8*)object + 0x258);
                f32 dx2 = dx * dx;
                f32 dy2 = dy * dy;
                if (dx2 + dy2 <= r * r) {
                    if (object->m2a8 >= 1) {
                        n = object->m2a8 - 1;
                        for (i = 0; i < n; i++) {
                            s32 j = i + 1;
                            fn_801D1974_obj* from = (fn_801D1974_obj*)((u8*)object + j * 8);
                            object->trail().pts[i].x = from->m2ac[0].x;
                            object->trail().pts[i].y = from->m2ac[0].y;
                        }
                        object->m2a8 = n;
                    }
                }
            }
            far_ = 0;
            lost = 0;
            if (object->m2a8 == 0) {
                lost = 1;
            } else {
                JGeometry::TVec2<f32> q1;
                s32 qidx = object->pointIndex(object->m2a8 - 1);
                q1.x = object->m2ac[qidx].x;
                q1.y = object->m2ac[qidx].y;
                if (fn_801CF888(object, &q1, &v, *(s32*)((u8*)object + 4))) {
                    lost = 1;
                } else {
                    f32 ex = v.x - q1.x;
                    f32 ey = v.y - q1.y;
                    if (ex * ex + ey * ey >= lbl_8053F030) {
                        far_ = 1;
                        if (object->m2a8 >= 2) {
                            JGeometry::TVec2<f32> q2;
                            s32 qidx = object->pointIndex(object->m2a8 - 2);
                            q2.x = object->m2ac[qidx].x;
                            q2.y = object->m2ac[qidx].y;
                            if (!fn_801CF888(object, &q2, &v, *(s32*)((u8*)object + 4))) {
                                if (object->m2a8 > 0) {
                                    object->m2a8--;
                                }
                            }
                        }
                    }
                }
            }
            if (far_ || (u8)lost) {
                idx = object->m2a8;
                if (idx >= 0x10) {
                    object->m2a8 = 0;
                    return 0;
                }
                if ((u8)lost && *(s32*)((u8*)object + 0x24c) > 2) {
                    f32 y = v.y - (GetPlayerPosition(object->m338)->y - fn_8023E578(object->m338)->y);
                    f32 x = v.x - (GetPlayerPosition(object->m338)->x - fn_8023E578(object->m338)->x);
                    object->pushPoint(JGeometry::TVec2<f32>(x, y));
                } else {
                    if (idx < 16) {
                        fn_801D1974_obj* dst = (fn_801D1974_obj*)((u8*)object + idx * 8);
                        dst->m2ac[0].x = v.x;
                        dst->m2ac[0].y = v.y;
                        object->m2a8++;
                    }
                }
            }
            ((JGeometry::TVec3<f32>*)&object->m32c)->set(object->m2ac[object->pointIndex(0)].x, object->m2ac[object->pointIndex(0)].y, lbl_8053F028);
        }
    }
    if (!(u8)ret) {
        object->m2a8 = 0;
    }
    return ret;
}

extern "C" s32 fn_801D183C(u8* this_, f32 radius) {
    s32 result = 0;
    JGeometry::TVec3<f32> v;
    JGeometry::TVec3<f32> tmp;
    JGeometry::TVec3<f32> pos;
    s32 idx;

    idx = *(s32*)(this_ + 0x338);
    if (idx >= 0 && idx < 4 && fn_801F320C(this_, idx)) {
        idx = *(s32*)(this_ + 0x338);
        fn_8022E114(idx, &pos);
        if (fn_801F329C(this_, idx)) {
            fn_801CD150(&pos, &tmp);
            v.x = tmp.x;
            v.y = tmp.y;
            v.z = tmp.z;
        } else {
            v.x = pos.x;
            v.y = pos.y;
            v.z = pos.z;
        }
        if (lbl_8053F028 == radius ||
            (v.x - *(f32*)(this_ + 0xc)) * (v.x - *(f32*)(this_ + 0xc)) + (v.y - *(f32*)(this_ + 0x10)) * (v.y - *(f32*)(this_ + 0x10)) <= radius * radius) {
            if (!fn_801CF888(this_, this_ + 0xc, &v, *(s32*)(this_ + 4))) {
                result = 1;
            }
        }
    }
    return result;
}

extern "C" fn_801D1974_obj* fn_801D1974(fn_801D1974_obj* p)
{
    fn_801D0F40(p);
    p->vtbl = lbl_804A46F4;
    p->m2a8 = 0;
    __construct_array(p->m2ac, (void*)__ct__Q29JGeometry8TVec2_f_Fv, 0, 8, 0x10);
    p->m32c = lbl_8053F028;
    p->m330 = lbl_8053F028;
    p->m334 = lbl_8053F028;
    p->m338 = -1;
    p->m33c = 0;
    return p;
}

