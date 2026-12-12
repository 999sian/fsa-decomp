#include "types.h"
#include "JSystem/JGeometry/Vec.h"
#include "Game/SinitPoolChain.h"
#include "JSystem/JMath/JMath.h"
#pragma dont_inline on
extern "C" void fn_801C8B50(char* this_);
#pragma dont_inline reset
extern "C" void fn_801C3B7C(void* this_, s32 state);
extern "C" u8 fn_800FD4C0(void* ring, u8 a, u8 b);
extern "C" JGeometry::TVec3<f32> fn_800FE294(void* ring, u8 i);
extern "C" void fn_800FD818(void* p, s32 n);
extern "C" void* GetCurrentSlotPtr(void* thisPtr);
extern "C" s32 fn_801CD664(s32 n);

struct TndrG { u8 pad[0x131df]; u8 arr[4]; };
struct TndrMotion { u8 pad[0x2a8]; s32 state; JGeometry::TVec2<f32> points[2]; };
extern "C" u8 fn_800FD5E8(void* ring, u8 i);
extern "C" s32 fn_800FE25C(void* ring, u8 i);
extern "C" u8 fn_801CC9F8(void* p, s32 room);
extern "C" u16 fn_8022461C(void* p, s32 room);
extern "C" u8 fn_801CAEF4(char* this_, void* p, s32 room);
extern "C" void fn_801C9234(char* this_, f32* out);
extern "C" void* lbl_8053AAF8;
extern "C" f32 lbl_8053EEF4;
extern "C" f32 lbl_8053EF04;
extern "C" f32 lbl_8053EED4;
extern "C" TndrG* fn_802D6A9C(void);
extern "C" u32 fn_800FD548(void* ring, u8 i);
extern "C" u8 fn_801CF888(void* this_, void* a, void* b, s32 c);
extern "C" void* GetCurrentSlotPtr(void* thisPtr);
extern "C" f32 lbl_8053EEC8;
extern "C" void fn_800FDE38(void* p);
extern "C" void fn_801C8C84(char* this_, s32 a, s32 b);
extern "C" s16 fn_801D02E0(char* this_, void* p);
extern "C" u8 fn_800FD894(void* ring, s32 id, u8* buf, s32 n);
extern "C" s32 fn_801CD664(s32 n);

extern "C" f32 lbl_8053EECC;
extern "C" f32 lbl_8053EED0;
extern "C" f32 lbl_8053EED4;
extern "C" const f32 lbl_8053EED8;
extern "C" f32 lbl_8053EEDC;
extern "C" f32 lbl_8053EEE0;
extern "C" f32 lbl_8053EEE4;
extern "C" void* lbl_8053AC98;

extern "C" void fn_801C71BC(char* this_) {
    u8 done;
    u8 ca;
    u8 c9;
    u8 c8;
    u8 a;
    u8 b;
    u8 c;
    u8* s;
    s32 t;

    *(u32*)(this_ + 0x230) &= 0xffefffff;
    if (!(*(u32*)(this_ + 0x230) & 0x2000000)) {
        done = 0;
        a = ((u8*)GetCurrentSlotPtr(this_ + 0x358))[3];
        fn_800FD818(GetCurrentSlotPtr(this_ + 0x358), 1);
        b = ((u8*)GetCurrentSlotPtr(this_ + 0x358))[3];
        s = (u8*)GetCurrentSlotPtr(this_ + 0x358);
        if (a < s[2]) {
            s[3] = a;
        }
        fn_800FD818(GetCurrentSlotPtr(this_ + 0x358), -1);
        c = ((u8*)GetCurrentSlotPtr(this_ + 0x358))[3];
        s = (u8*)GetCurrentSlotPtr(this_ + 0x358);
        if ((u8)(s8)a < s[2]) {
            s[3] = a;
        }
        if (&c8 != 0) {
            c8 = c;
        }
        if (&c9 != 0) {
            c9 = a;
        }
        if (&ca != 0) {
            ca = b;
        }
        if (fn_800FD4C0(GetCurrentSlotPtr(this_ + 0x358), c9, c8) ||
            fn_800FD4C0(GetCurrentSlotPtr(this_ + 0x358), c9, ca)) {
            *(s32*)(this_ + 0x2a8) = 0;
            *(u32*)(this_ + 0x230) &= 0xfffdefff;
            *(u32*)(this_ + 0x230) |= 0x400000;
            const JGeometry::TVec3<f32>& pos = fn_800FE294(GetCurrentSlotPtr(this_ + 0x358), 0xff);
            done = 1;
            *(f32*)(this_ + 0x32c) = pos.x;
            *(f32*)(this_ + 0x330) = pos.y;
            *(f32*)(this_ + 0x334) = pos.z;
        }
        if (done) {
            return;
        }
    }
    fn_801C8B50(this_);
    t = fn_801CD664(0x4001) - 0x2000;
    *(s16*)(this_ + 0x33c) += t;
    if (!(*(u32*)(this_ + 0x524) & 0x40)) {
        fn_801C3B7C(this_, 0x1c);
    }
}

extern "C" void fn_801C79A0(char* this_);
extern "C" u8 fn_801C5340(void);
extern "C" u8 fn_801C53C4(char* this_);
extern "C" BOOL fn_801C7BD0(char* this_);
extern "C" s32 fn_801D05F8(void* p, void* pos, f32 radius);
extern "C" s32 fn_801D0280(void* p, s32 id = -1);
extern "C" u8 fn_801D0DD4(void* p);
extern "C" u8 fn_8029E248(void* p, void* pos, s32 room);
extern "C" u8 fn_801CCB1C(void* p, s32 room);
extern "C" void fn_801CD930(void* p, s32 v, s32 n);
#pragma opt_lifetimes off
static inline void getSlotNeighbours(char* this_, u8* prev, u8* next) {
    u32 c;
    u32 b;
    u32 a = ((u8*)GetCurrentSlotPtr(this_+0x358))[3];
    fn_800FD818(GetCurrentSlotPtr(this_+0x358),1);
    b = ((u8*)GetCurrentSlotPtr(this_+0x358))[3];
    u8* s = (u8*)GetCurrentSlotPtr(this_+0x358);
    if(a<s[2]) s[3]=a;
    fn_800FD818(GetCurrentSlotPtr(this_+0x358),-1);
    c = ((u8*)GetCurrentSlotPtr(this_+0x358))[3];
    s=(u8*)GetCurrentSlotPtr(this_+0x358);
    if((u8)(s8)a<s[2]) s[3]=a;
    if(prev) *prev=c;
    if(next) *next=b;
}
#pragma opt_lifetimes reset

#pragma opt_lifetimes off
extern "C" void fn_801C7370(char* this_, u8 param_2) {
    JMARandFast* rnd;
    u8 c9;
    u8 c8;
    u8 a;
    u8 b;
    u8 c;
    BOOL r28;
    u8* s;
    s32 room;
    s32 d;
    s16 s14;
    s16 s15;
    u8 busy;

    if (!(*(u32*)(this_ + 0x230) & 0x2000000)) {
        if (fn_801C5340()) {
            *(u32*)(this_ + 0x230) |= 0x2000000;
            fn_801C3B7C(this_, 0x1e);
            return;
        }
        if (*(volatile u32*)(this_ + 0x230) & 0x400000) {
            *(u32*)(this_ + 0x230) &= 0xffbfffff;
            fn_801C3B7C(this_, 0x12);
            return;
        }
        if (*(u8*)(this_ + 0x55c) >= 0x1e && *(u8*)(this_ + 0x55d) == 1) {
            rnd = (JMARandFast*)((u8*)lbl_8053AAF8 + 0xb4);
            if (rnd->get_ufloat_1() < 0.5f) {
                *(u8*)(this_ + 0x55d) = 0;
            }
        }
    }
    busy = fn_801C53C4(this_);
    if (!(*(u32*)(this_ + 0x230) & 0x2000000) && !busy && *(u8*)(this_ + 0x55d) == 0 &&
        fn_801D05F8(this_, this_ + 0xc, *(f32*)(this_ + 0x5a8)) < 0) {
        fn_801C3B7C(this_, 0xf);
        return;
    }
    if (!(*(u32*)(this_ + 0x230) & 0x2000000) && !busy && *(u8*)(this_ + 0x598) == 0 &&
        fn_801D05F8(this_, this_ + 0xc, lbl_8053EED0) >= 0) {
        fn_801C3B7C(this_, 0x1b);
        return;
    }
    r28 = fn_801C7BD0(this_);
    if (*(u32*)(this_ + 0x524) & 0x1000) {
        if (fn_800FD5E8(GetCurrentSlotPtr(this_ + 0x358), 0xff) &&
            !fn_8029E248(lbl_8053AC98, this_ + 0xc, *(s32*)(this_ + 0x4))) {
            JGeometry::TVec3<f32> tmp;
            f32 y = *(f32*)(this_ + 0x10) - lbl_8053EED4;
            room = *(s32*)(this_ + 0x4);
            f32 z = *(f32*)(this_ + 0x14);
            tmp.x = *(f32*)(this_ + 0xc);
            tmp.y = y;
            tmp.z = z;
            fn_8029E248(lbl_8053AC98, &tmp, room);
        }
    }
    room = *(s32*)(this_ + 0x4);
    if (room != fn_800FE25C(GetCurrentSlotPtr(this_ + 0x358), 0xff)) {
        fn_801C79A0(this_);
        return;
    }
    if ((u8)r28) {
        if (*(u8*)(this_ + 0x55d) != 0) {
            *(u8*)(this_ + 0x55d) -= 1;
        }
        if ((u8)fn_800FD548(GetCurrentSlotPtr(this_ + 0x358), 0xff)) {
            fn_801C3B7C(this_, 0x12);
            return;
        }
        const JGeometry::TVec3<f32>& v40 = fn_800FE294(GetCurrentSlotPtr(this_ + 0x358), 0xff);
        if (fn_801CCB1C((void*)&v40, *(s32*)(this_ + 0x4))) {
            fn_801C8B50(this_);
            if (!fn_801D0DD4(this_)) {
                return;
            }
            if (*(u32*)(this_ + 0x524) & 0x40) {
                return;
            }
            rnd = (JMARandFast*)((u8*)lbl_8053AAF8 + 0xb4);
            if (!(rnd->get_ufloat_1() < lbl_8053EED8)) {
                return;
            }
            getSlotNeighbours(this_, &c8, &c9);
            s = (u8*)GetCurrentSlotPtr(this_ + 0x358);
            if (s[1] != 0) {
                room = *(s32*)(this_ + 0x4);
                if (room == fn_800FE25C(GetCurrentSlotPtr(this_ + 0x358), c8)) {
                    const JGeometry::TVec3<f32>& v1c = fn_800FE294(GetCurrentSlotPtr(this_ + 0x358), c8);
                    if (*(f32*)(this_ + 0xc) < v1c.x) {
                        *(s16*)(this_ + 0x33c) = 0x4000;
                    } else {
                        *(s16*)(this_ + 0x33c) = -0x4000;
                    }
                } else {
                    rnd = (JMARandFast*)((u8*)lbl_8053AAF8 + 0xb4);
                    if (rnd->get_ufloat_1() < lbl_8053EED8) {
                        *(s16*)(this_ + 0x33c) = 0x4000;
                    } else {
                        *(s16*)(this_ + 0x33c) = -0x4000;
                    }
                }
            } else {
                room = *(s32*)(this_ + 0x4);
                if (room == fn_800FE25C(GetCurrentSlotPtr(this_ + 0x358), c9)) {
                    const JGeometry::TVec3<f32>& v28 = fn_800FE294(GetCurrentSlotPtr(this_ + 0x358), c9);
                    if (*(f32*)(this_ + 0xc) < v28.x) {
                        *(s16*)(this_ + 0x33c) = 0x4000;
                    } else {
                        *(s16*)(this_ + 0x33c) = -0x4000;
                    }
                } else {
                    rnd = (JMARandFast*)((u8*)lbl_8053AAF8 + 0xb4);
                    if (rnd->get_ufloat_1() < lbl_8053EED8) {
                        *(s16*)(this_ + 0x33c) = 0x4000;
                    } else {
                        *(s16*)(this_ + 0x33c) = -0x4000;
                    }
                }
            }
            fn_801C3B7C(this_, 0x1c);
            return;
        }
    } else {
        if (param_2) {
            fn_801C8C84(this_, 1, 0);
        }
    }
    s14 = fn_801D02E0(this_, this_ + 0x32c);
    if (*(u32*)(this_ + 0x230) & 0x20000) {
        fn_801CD930(this_ + 0x33c, s14, 0x500);
    } else {
        *(s16*)(this_ + 0x33c) = s14;
    }
    if (*(s32*)(this_ + 0x24c) % 30 == 0 && !busy) {
        r28 = 0;
        d = fn_801D05F8(this_, this_ + 0xc, lbl_8053EEDC);
        if (d >= 0) {
            s15 = fn_801D0280(this_, d);
            s14 = *(s16*)(this_ + 0x33c);
            if (lbl_8053EEE0 * __fabsf((f32)(s16)(s14 - s15)) <= lbl_8053EEE4) {
                r28 = 1;
            }
        }
        if ((u8)r28) {
            fn_801C8B50(this_);
        }
    }
}
#pragma opt_lifetimes reset
extern "C" u8 fn_800FD594(void* ring, u8 i);
extern "C" u8 fn_801CD2F8(s32 p);
extern "C" s32 fn_800FE25C(void* ring, u8 i);
extern "C" void fn_801C79A0(char* this_) {
    u8 buf[0x30];
    s32 r;
    u8 t;

    *(u32*)(this_ + 0x230) &= 0xfdffffff;
    const JGeometry::TVec3<f32>& pos = fn_800FE294(GetCurrentSlotPtr(this_ + 0x358), 0xff);
    *(f32*)(this_ + 0x32c) = pos.x;
    *(f32*)(this_ + 0x330) = pos.y;
    *(f32*)(this_ + 0x334) = pos.z;
    *(s32*)(this_ + 0x56c) = *(s32*)(this_ + 0x4);
    *(f32*)(this_ + 0x570) = *(f32*)(this_ + 0xc);
    *(f32*)(this_ + 0x574) = *(f32*)(this_ + 0x10);
    *(f32*)(this_ + 0x578) = *(f32*)(this_ + 0x14);
    *(s32*)(this_ + 0x4) = fn_800FE25C(GetCurrentSlotPtr(this_ + 0x358), 0xff);
    *(JGeometry::TVec3<f32>*)(this_ + 0xc) = *(JGeometry::TVec3<f32>*)(this_ + 0x32c);
    *(JGeometry::TVec3<f32>*)(this_ + 0x18) = *(JGeometry::TVec3<f32>*)(this_ + 0x32c);
    *(s32*)(this_ + 0x57c) = *(s32*)(this_ + 0x4);
    *(f32*)(this_ + 0x580) = *(f32*)(this_ + 0xc);
    *(f32*)(this_ + 0x584) = *(f32*)(this_ + 0x10);
    *(f32*)(this_ + 0x588) = *(f32*)(this_ + 0x14);
    if (fn_800FD594(GetCurrentSlotPtr(this_ + 0x358), 0xff)) {
        *(u32*)(this_ + 0x230) |= 0x20000;
    } else {
        *(u32*)(this_ + 0x230) &= 0xfffdffff;
    }
    s32 n = 1;
    if (((u8*)GetCurrentSlotPtr(this_ + 0x358))[1] != 0) {
        n = -1;
    }
    fn_800FD818(GetCurrentSlotPtr(this_ + 0x358), n);
    fn_801C8C84(this_, 0, 1);
    r = fn_800FD894(GetCurrentSlotPtr(this_ + 0x358), *(s32*)(this_ + 0x4), buf, 0x30);
    if (r <= 3) {
        *(u8*)(this_ + 0x55d) = 1;
    } else {
        *(u8*)(this_ + 0x55d) = fn_801CD664(4) + 1;
        if (*(u32*)(this_ + 0x524) & 0x100) {
            *(u8*)(this_ + 0x55d) += 1;
        }
        t = r - 2;
        if (t >= *(u8*)(this_ + 0x55d)) {
            t = *(u8*)(this_ + 0x55d);
        }
        *(u8*)(this_ + 0x55d) = t;
    }
    if (*(u32*)(this_ + 0x524) & 0x4) {
        *(s32*)(this_ + 0x4) = *(s32*)(this_ + 0x56c);
        *(f32*)(this_ + 0xc) = *(f32*)(this_ + 0x570);
        *(f32*)(this_ + 0x10) = *(f32*)(this_ + 0x574);
        *(f32*)(this_ + 0x14) = *(f32*)(this_ + 0x578);
        if (fn_801CD2F8(*(s32*)(this_ + 0x56c))) {
            *(s32*)(this_ + 0x58c) = 1;
        } else {
            *(s32*)(this_ + 0x58c) = 0;
        }
        fn_801C3B7C(this_, 0x18);
    } else {
        fn_801C3B7C(this_, 0x17);
    }
}

extern "C" f32 lbl_8053EEF0;
extern "C" f32 lbl_8053EDF0;
extern "C" f32 lbl_8053EEF4;
extern "C" f32 lbl_8053EEF8;
extern "C" u8 fn_801CCB1C(void* pos, s32 layer);
extern "C" u8 fn_801CC9F8(void* pos, s32 layer);
extern "C" u16 fn_8022461C(void* pos, s32 room);
#pragma opt_lifetimes off
#pragma opt_propagation off
static inline void tndrUpdateTarget(char* this_) {
    const JGeometry::TVec3<f32>& pos = fn_800FE294(GetCurrentSlotPtr(this_ + 0x358), 0xff);
    Vec q;
    JGeometry::setTVec3f(&pos.x, &q.x);
    if (fn_801CC9F8(this_ + 0xc, *(s32*)(this_+4)) && !fn_8022461C(&q, *(s32*)(this_+4))) {
        *(f32*)(this_ + 0x32c) = q.x;
        *(f32*)(this_ + 0x330) = q.y;
        *(f32*)(this_ + 0x334) = q.z;
    } else {
        ((JGeometry::TVec3<f32>*)(this_+0x32c))->set(q.x, *(f32*)(this_+0x10), q.z);
    }
}
#pragma opt_lifetimes off
#pragma opt_propagation off
#pragma fp_contract off
extern "C" BOOL fn_801C7BD0(char* this_) {
    BOOL result = 0;
    int state = *(s32*)(this_ + 0x2a8);
    if (state == 2) {
        f32 dz;
        f32 dx;
        dx = *(f32*)(this_ + 0x32c) - *(f32*)(this_ + 0xc);
        dz = *(f32*)(this_ + 0x330) - *(f32*)(this_ + 0x10);
        f32 r = lbl_8053EEF0 + lbl_8053EDF0;
        if (dx * dx + dz * dz <= r * r) {
            f32 z;
            f32 x;
            f32 y;
            s32 i = 1;
            if (state <= 1) {
                i = 0;
            }
            TndrMotion* __restrict py = (TndrMotion*)(this_ + i * 8);
            y = py->points[0].y;
            s32 j = 1;
            if (state <= 1) {
                j = 0;
            }
            TndrMotion* __restrict px = (TndrMotion*)(this_ + j * 8);
            z = lbl_8053EEF4;
            x = px->points[0].x;
            ((JGeometry::TVec3<f32>*)(this_+0x32c))->set(x, y, z);
            *(s32*)(this_ + 0x2a8) = 0;
            *(u32*)(this_ + 0x230) &= 0xffffefff;
        }
    } else {
        f32 tx = *(f32*)(this_ + 0x32c);
        f32 ty = *(f32*)(this_ + 0x330);
        f32 r = lbl_8053EEF8;
        s32 room = *(s32*)(this_ + 0x4);
        u8 k = 0;
        TndrG* g = fn_802D6A9C();
        if (g->arr[room] != 0) {
            r = lbl_8053EEF0 + lbl_8053EDF0;
            JGeometry::TVec3<f32> p = fn_800FE294(GetCurrentSlotPtr(this_ + 0x358), 0xff);
            if (!fn_801CCB1C(&p, *(s32*)(this_+4))) {
                tx = p.x;
                ty = p.y;
            } else {
                k = 1;
            }
            room = *(s32*)(this_+4);
            if (room == fn_800FE25C(GetCurrentSlotPtr(this_ + 0x358), 0xff) && !(u8)fn_800FD548(GetCurrentSlotPtr(this_ + 0x358), 0xff)) {
                tndrUpdateTarget(this_);
            }
        }
        f32 dx = tx - *(f32*)(this_ + 0xc);
        f32 dz = ty - *(f32*)(this_ + 0x10);
        if (dx * dx + dz * dz <= r * r) {
            if (k) {
                fn_801C8B50(this_);
            } else {
                if (fn_800FD594(GetCurrentSlotPtr(this_ + 0x358), 0xff)) {
                    *(u32*)(this_ + 0x230) |= 0x20000;
                } else {
                    *(u32*)(this_ + 0x230) &= 0xfffdffff;
                }
                result = 1;
                if (((u8*)GetCurrentSlotPtr(this_ + 0x358))[1] != 0) {
                    result = -1;
                }
                fn_800FD818(GetCurrentSlotPtr(this_ + 0x358), result);
                fn_801C8C84(this_, 0, 0);
            }
            result = 1;
        }
    }
    return result;
}
#pragma opt_lifetimes on
#pragma opt_propagation on
#pragma fp_contract reset
extern "C" void fn_801C7EE4(char* this_) {
    TndrG* g;
    s32 id;
    if (*(u32*)(this_ + 0x230) & 0x2000000) {
        return;
    }
    if (!(u8)fn_800FD548(GetCurrentSlotPtr(this_ + 0x358), 0xff)) {
        return;
    }
    id = *(s32*)(this_ + 0x4);
    g = fn_802D6A9C();
    if (!(g->arr[id] != 0 && __fabsf(*(f32*)(this_ + 0x10) - *(f32*)(this_ + 0x330)) > lbl_8053EEC8) && !fn_801CF888(this_, this_ + 0xc, this_ + 0x32c, *(s32*)(this_ + 0x4))) {
        return;
    }
    *(u32*)(this_ + 0x230) |= 0x400000;
}

extern "C" void fn_801C844C(char* p);
extern "C" f32 lbl_8053EEFC;
extern "C" void fn_801C7F98(char* this_) {
    JGeometry::TVec3<f32> va;
    JGeometry::TVec3<f32> vb;
    u8 cb;
    u8 ca;
    u8 p9;
    u8 p8;
    s32 ang;
    u8 a1;
    u8 b1;
    u8 c1;
    u8 a2;
    u8 b2;
    u8 c2;
    u8* s;
    f32 ax;
    f32 ay;

    fn_801C844C(this_);
    fn_801C8C84(this_, 0, 0);
    ang = (s16)(*(s16*)(this_ + 0x33c) = fn_801D02E0(this_, this_ + 0x32c));
    *(u32*)(this_ + 0x230) &= 0xfffdffff;
    a1 = ((u8*)GetCurrentSlotPtr(this_ + 0x358))[3];
    fn_800FD818(GetCurrentSlotPtr(this_ + 0x358), 1);
    b1 = ((u8*)GetCurrentSlotPtr(this_ + 0x358))[3];
    s = (u8*)GetCurrentSlotPtr(this_ + 0x358);
    if (a1 < s[2]) {
        s[3] = a1;
    }
    fn_800FD818(GetCurrentSlotPtr(this_ + 0x358), -1);
    c1 = ((u8*)GetCurrentSlotPtr(this_ + 0x358))[3];
    s = (u8*)GetCurrentSlotPtr(this_ + 0x358);
    if ((u8)(s8)a1 < s[2]) {
        s[3] = a1;
    }
    if (&cb != 0) {
        cb = c1;
    }
    if (&ca != 0) {
        ca = b1;
    }
    if (*(u32*)(this_ + 0x230) & 0x2000000) {
        s32 room = *(s32*)(this_ + 0x4);
        if (room != fn_800FE25C(GetCurrentSlotPtr(this_ + 0x358), cb)) {
            s = (u8*)GetCurrentSlotPtr(this_ + 0x358);
            s[1] = 1;
            return;
        }
        s32 room2 = *(s32*)(this_ + 0x4);
        if (room2 != fn_800FE25C(GetCurrentSlotPtr(this_ + 0x358), ca)) {
            s = (u8*)GetCurrentSlotPtr(this_ + 0x358);
            s[1] = 0;
            return;
        }
        s = (u8*)GetCurrentSlotPtr(this_ + 0x358);
        s[1] = 0;
        return;
    }
    s = (u8*)GetCurrentSlotPtr(this_ + 0x358);
    if (fn_800FD5E8(GetCurrentSlotPtr(this_ + 0x358), s[3])) {
        a2 = ((u8*)GetCurrentSlotPtr(this_ + 0x358))[3];
        fn_800FD818(GetCurrentSlotPtr(this_ + 0x358), 1);
        b2 = ((u8*)GetCurrentSlotPtr(this_ + 0x358))[3];
        s = (u8*)GetCurrentSlotPtr(this_ + 0x358);
        if (a2 < s[2]) {
            s[3] = a2;
        }
        fn_800FD818(GetCurrentSlotPtr(this_ + 0x358), -1);
        c2 = ((u8*)GetCurrentSlotPtr(this_ + 0x358))[3];
        s = (u8*)GetCurrentSlotPtr(this_ + 0x358);
        if ((u8)(s8)a2 < s[2]) {
            s[3] = a2;
        }
        if (&p8 != 0) {
            p8 = c2;
        }
        if (&p9 != 0) {
            p9 = b2;
        }
        JMARandFast* rnd = (JMARandFast*)((u8*)lbl_8053AAF8 + 0xb4);
        if (rnd->get_ufloat_1() < 0.5f) {
            c2 = p9;
            s32 room = *(s32*)(this_ + 4);
            if (room != fn_800FE25C(GetCurrentSlotPtr(this_ + 0x358), c2)) {
                c2 = p8;
            }
        } else {
            c2 = p8;
            s32 room = *(s32*)(this_ + 4);
            if (room != fn_800FE25C(GetCurrentSlotPtr(this_ + 0x358), c2)) {
                c2 = p9;
            }
        }
        if (ca == c2) {
            s = (u8*)GetCurrentSlotPtr(this_ + 0x358);
            s[1] = 1;
        } else {
            s = (u8*)GetCurrentSlotPtr(this_ + 0x358);
            s[1] = 0;
        }
        return;
    }
    va = fn_800FE294(GetCurrentSlotPtr(this_ + 0x358), ca);
    vb = fn_800FE294(GetCurrentSlotPtr(this_ + 0x358), cb);
    ay = va.y - *(f32*)(this_ + 0x330);
    ax = va.x - *(f32*)(this_ + 0x32c);
    f32 tb = JMAAtan2Radian(vb.x - *(f32*)(this_ + 0x32c), vb.y - *(f32*)(this_ + 0x330));
    f32 db = __fabsf((f32)(s16)(ang - (s32)(tb * lbl_8053EEFC)));
    f32 ta = JMAAtan2Radian(ax, ay);
    f32 da = __fabsf((f32)(s16)(ang - (s32)(ta * lbl_8053EEFC)));
    if (0.000030517578f * da < 0.000030517578f * db) {
        s32 room = *(s32*)(this_ + 4);
        if (room != fn_800FE25C(GetCurrentSlotPtr(this_ + 0x358), cb)) {
            s = (u8*)GetCurrentSlotPtr(this_ + 0x358);
            s[1] = 1;
        } else {
            s = (u8*)GetCurrentSlotPtr(this_ + 0x358);
            s[1] = 0;
        }
    } else {
        s32 room = *(s32*)(this_ + 4);
        if (room != fn_800FE25C(GetCurrentSlotPtr(this_ + 0x358), ca)) {
            s = (u8*)GetCurrentSlotPtr(this_ + 0x358);
            s[1] = 0;
        } else {
            s = (u8*)GetCurrentSlotPtr(this_ + 0x358);
            s[1] = 1;
        }
    }
}

extern "C" void fn_801C887C(char*);
extern "C" void fn_800FE2E4(void*, void*, s32);
extern "C" f32 lbl_8053EF00;
static inline f32 tndrRandom() {
    return ((JMARandFast*)((u8*)lbl_8053AAF8 + 0xb4))->get_ufloat_1();
}

extern "C" void fn_801C844C(char* p) {
    JGeometry::TVec3<f32> nextA;
    JGeometry::TVec3<f32> nextB;
    JGeometry::TVec3<f32> pos = *(JGeometry::TVec3<f32>*)(p + 0xc);
    u8 pairB1;
    u8 pairB0;
    u8 pairA1;
    u8 pairA0;
    u8 a1;
    u8 b1;
    u8 c1;
    u8 a2;
    u8 b2;
    u8 c2;
    u8* slot;
    fn_800FE2E4(GetCurrentSlotPtr(p + 0x358), &pos, *(s32*)(p + 4));
    if (*(u32*)(p + 0x230) & 0x2000000) return;
    if ((*(u32*)(p + 0x524) & 0x100) != 0) {
        slot = (u8*)GetCurrentSlotPtr(p + 0x358);
        if (fn_800FD5E8(GetCurrentSlotPtr(p + 0x358), slot[3])) {
            a1 = ((u8*)GetCurrentSlotPtr(p + 0x358))[3];
            fn_800FD818(GetCurrentSlotPtr(p + 0x358), 1);
            b1 = ((u8*)GetCurrentSlotPtr(p + 0x358))[3];
            slot = (u8*)GetCurrentSlotPtr(p + 0x358);
            if (a1 < slot[2]) slot[3] = a1;
            fn_800FD818(GetCurrentSlotPtr(p + 0x358), -1);
            c1 = ((u8*)GetCurrentSlotPtr(p + 0x358))[3];
            slot = (u8*)GetCurrentSlotPtr(p + 0x358);
            if ((u8)(s8)a1 < slot[2]) slot[3] = a1;
            if (&pairA0 != 0) pairA0 = c1;
            if (&pairA1 != 0) pairA1 = b1;
            if (tndrRandom() < 0.5f) {
                a1 = pairA1;
                s32 room = *(s32*)(p + 4);
                if (room != fn_800FE25C(GetCurrentSlotPtr(p + 0x358), a1)) a1 = pairA0;
            } else {
                a1 = pairA0;
                s32 room = *(s32*)(p + 4);
                if (room != fn_800FE25C(GetCurrentSlotPtr(p + 0x358), a1)) a1 = pairA1;
            }
            slot = (u8*)GetCurrentSlotPtr(p + 0x358);
            if ((u8)(s8)a1 < slot[2]) slot[3] = a1;
        }
    }
    if (*(u32*)(p + 0x230) & 0x200000) return;
    s32 room = *(s32*)(p + 4);
    u8 (*manager)[0x10000] = (u8 (*)[0x10000])fn_802D6A9C();
    if (manager[1][room + 0x31df]) {
        fn_801C887C(p);
        return;
    }
    JMARandFast* rnd = (JMARandFast*)((u8*)lbl_8053AAF8 + 0xb4);
    if (!(rnd->get_ufloat_1() < 0.4f)) return;
    a2 = ((u8*)GetCurrentSlotPtr(p + 0x358))[3];
    fn_800FD818(GetCurrentSlotPtr(p + 0x358), 1);
    b2 = ((u8*)GetCurrentSlotPtr(p + 0x358))[3];
    slot = (u8*)GetCurrentSlotPtr(p + 0x358);
    if (a2 < slot[2]) slot[3] = a2;
    fn_800FD818(GetCurrentSlotPtr(p + 0x358), -1);
    c2 = ((u8*)GetCurrentSlotPtr(p + 0x358))[3];
    slot = (u8*)GetCurrentSlotPtr(p + 0x358);
    if ((u8)(s8)a2 < slot[2]) slot[3] = a2;
    if (&pairB1 != 0) pairB1 = c2;
    if (&pairB0 != 0) pairB0 = b2;
    if (((JMARandFast*)((u8*)lbl_8053AAF8 + 0xb4))->get_ufloat_1() < 0.5f) {
        s32 curRoom = *(s32*)(p + 4);
        if (curRoom == fn_800FE25C(GetCurrentSlotPtr(p + 0x358), pairB1)) {
            nextA = fn_800FE294(GetCurrentSlotPtr(p + 0x358), pairB1);
            if (!fn_801CF888(p, p + 0xc, &nextA, *(s32*)(p + 4))) {
                c2 = pairB1;
                slot = (u8*)GetCurrentSlotPtr(p + 0x358);
                if (c2 < slot[2]) slot[3] = c2;
            }
        }
    } else {
        s32 curRoom = *(s32*)(p + 4);
        if (curRoom == fn_800FE25C(GetCurrentSlotPtr(p + 0x358), pairB0)) {
            nextB = fn_800FE294(GetCurrentSlotPtr(p + 0x358), pairB0);
            if (!fn_801CF888(p, p + 0xc, &nextB, *(s32*)(p + 4))) {
                c2 = pairB0;
                slot = (u8*)GetCurrentSlotPtr(p + 0x358);
                if (c2 < slot[2]) slot[3] = c2;
            }
        }
    }
}

#pragma opt_lifetimes off
extern "C" void fn_801C887C(char* this_) {
    const JGeometry::TVec3f& v28 = fn_800FE294(GetCurrentSlotPtr(this_ + 0x358), 0xff);
    u8 ba;
    u8 b9;
    u8 b8;
    u8 a;
    u8 b;
    u8 c;
    u8* s;
    s32 room;
    JMARandFast* rnd;

    if (fn_801CCB1C((void*)&v28, *(s32*)(this_ + 4))) {
        a = ((u8*)GetCurrentSlotPtr(this_ + 0x358))[3];
        fn_800FD818(GetCurrentSlotPtr(this_ + 0x358), 1);
        b = ((u8*)GetCurrentSlotPtr(this_ + 0x358))[3];
        s = (u8*)GetCurrentSlotPtr(this_ + 0x358);
        if (a < s[2]) {
            s[3] = a;
        }
        fn_800FD818(GetCurrentSlotPtr(this_ + 0x358), -1);
        c = ((u8*)GetCurrentSlotPtr(this_ + 0x358))[3];
        s = (u8*)GetCurrentSlotPtr(this_ + 0x358);
        if ((u8)(s8)a < s[2]) {
            s[3] = a;
        }
        if (&ba != 0) {
            ba = c;
        }
        if (&b9 != 0) {
            b9 = a;
        }
        if (&b8 != 0) {
            b8 = b;
        }
        room = *(s32*)(this_ + 4);
        if (room != fn_800FE25C(GetCurrentSlotPtr(this_ + 0x358), ba)) {
            a = b8;
            s = (u8*)GetCurrentSlotPtr(this_ + 0x358);
            if (a < s[2]) {
                s[3] = a;
            }
        } else {
            room = *(s32*)(this_ + 4);
            if (room != fn_800FE25C(GetCurrentSlotPtr(this_ + 0x358), b8)) {
            a = ba;
            s = (u8*)GetCurrentSlotPtr(this_ + 0x358);
            if (a < s[2]) {
                s[3] = a;
            }
        } else {
            rnd = (JMARandFast*)((u8*)lbl_8053AAF8 + 0xb4);
            if (rnd->get_ufloat_1() < 0.5f) {
                const JGeometry::TVec3f& v1c = fn_800FE294(GetCurrentSlotPtr(this_ + 0x358), ba);
                if (fn_801CCB1C((void*)&v1c, *(s32*)(this_ + 4))) {
                    a = b8;
                    s = (u8*)GetCurrentSlotPtr(this_ + 0x358);
                    if (a < s[2]) { s[3] = a; }
                } else {
                    a = ba;
                    s = (u8*)GetCurrentSlotPtr(this_ + 0x358);
                    if (a < s[2]) { s[3] = a; }
                }
            } else {
                const JGeometry::TVec3f& v10 = fn_800FE294(GetCurrentSlotPtr(this_ + 0x358), b8);
                if (fn_801CCB1C((void*)&v10, *(s32*)(this_ + 4))) {
                    a = ba;
                    s = (u8*)GetCurrentSlotPtr(this_ + 0x358);
                    if (a < s[2]) { s[3] = a; }
                } else {
                    a = b8;
                    s = (u8*)GetCurrentSlotPtr(this_ + 0x358);
                    if (a < s[2]) { s[3] = a; }
                }
            }
        }
        }
        room = *(s32*)(this_ + 4);
        if (room != fn_800FE25C(GetCurrentSlotPtr(this_ + 0x358), 0xff)) {
            a = b9;
            s = (u8*)GetCurrentSlotPtr(this_ + 0x358);
            if (a < s[2]) {
                s[3] = a;
            }
        }
    }
}
#pragma opt_lifetimes reset
#pragma dont_inline on
extern "C" void fn_801C8B50(char* this_) {
    *(s32*)(this_ + 0x2a8) = 0;
    *(u32*)(this_ + 0x230) &= 0xffffefff;
    fn_800FDE38(GetCurrentSlotPtr(this_ + 0x358));
    fn_801C8C84(this_, 0, 0);
    *(s16*)(this_ + 0x33c) = fn_801D02E0(this_, this_ + 0x32c);
    *(u32*)(this_ + 0x230) &= 0xfffdffff;
}
#pragma dont_inline reset

extern "C" void fn_801C8BC4(char* this_, u8 param_2) {
    u8 buf[0x30];
    void* p;
    s32 r;
    u8 t;
    if (param_2) {
        p = GetCurrentSlotPtr(this_ + 0x358);
        r = fn_800FD894(p, *(s32*)(this_ + 0x4), buf, 0x30);
        if (r <= 3) {
            *(u8*)(this_ + 0x55d) = 1;
        } else {
            *(u8*)(this_ + 0x55d) = fn_801CD664(4) + 1;
            if (*(u32*)(this_ + 0x524) & 0x100) {
                *(u8*)(this_ + 0x55d) += 1;
            }
            t = r - 2;
            if (t >= *(u8*)(this_ + 0x55d)) {
                t = *(u8*)(this_ + 0x55d);
            }
            *(u8*)(this_ + 0x55d) = t;
        }
    } else {
        *(u8*)(this_ + 0x55d) = fn_801CD664(0xc) + 1;
    }
}

static inline void getSlotNeighbours(char* this_, u8* prev, u8* cur, u8* next) {
    u32 c;
    u32 b;
    u32 a = ((u8*)GetCurrentSlotPtr(this_ + 0x358))[3];
    fn_800FD818(GetCurrentSlotPtr(this_ + 0x358), 1);
    b = ((u8*)GetCurrentSlotPtr(this_ + 0x358))[3];
    u8* s = (u8*)GetCurrentSlotPtr(this_ + 0x358);
    if (a < s[2]) s[3] = a;
    fn_800FD818(GetCurrentSlotPtr(this_ + 0x358), -1);
    c = ((u8*)GetCurrentSlotPtr(this_ + 0x358))[3];
    s = (u8*)GetCurrentSlotPtr(this_ + 0x358);
    if ((u8)(s8)a < s[2]) s[3] = a;
    if (prev) *prev = c;
    if (cur) *cur = a;
    if (next) *next = b;
}

static inline u8 tndrCheckTurnBack(char* this_) {
    u32 c;
    u8 done = 0;
    u32 b;
    u32 a;
    u8 prev;
    u8 cur;
    u8 next;
    a = ((u8*)GetCurrentSlotPtr(this_ + 0x358))[3];
    fn_800FD818(GetCurrentSlotPtr(this_ + 0x358), 1);
    b = ((u8*)GetCurrentSlotPtr(this_ + 0x358))[3];
    u8* s = (u8*)GetCurrentSlotPtr(this_ + 0x358);
    if (a < s[2]) s[3] = a;
    fn_800FD818(GetCurrentSlotPtr(this_ + 0x358), -1);
    c = ((u8*)GetCurrentSlotPtr(this_ + 0x358))[3];
    s = (u8*)GetCurrentSlotPtr(this_ + 0x358);
    if ((u8)(s8)a < s[2]) s[3] = a;
    if (&prev != 0) prev = c;
    if (&cur != 0) cur = a;
    if (&next != 0) next = b;
    if (fn_800FD4C0(GetCurrentSlotPtr(this_ + 0x358), cur, prev) ||
        fn_800FD4C0(GetCurrentSlotPtr(this_ + 0x358), cur, next)) {
        *(s32*)(this_ + 0x2a8) = 0;
        *(u32*)(this_ + 0x230) &= 0xfffdefff;
        *(u32*)(this_ + 0x230) |= 0x400000;
        const JGeometry::TVec3<f32>& pos = fn_800FE294(GetCurrentSlotPtr(this_ + 0x358), 0xff);
        *(f32*)(this_ + 0x32c) = pos.x;
        *(f32*)(this_ + 0x330) = pos.y;
        *(f32*)(this_ + 0x334) = pos.z;
        done = 1;
    }
    return done;
}

static inline u8 tndrRoomFlag(s32 room) {
    TndrG* mgr = fn_802D6A9C();
    return mgr->arr[room];
}

static inline u8 tndrIsNearRailEnd(char* this_) {
    u32 c;
    u8 done = 0;
    u32 b;
    u32 a;
    u8 next;
    u8 prev;
    u8* s;
    if ((*(u32*)(this_ + 0x230) & 0x200000) ||
        (s = (u8*)GetCurrentSlotPtr(this_ + 0x358), fn_800FD5E8(GetCurrentSlotPtr(this_ + 0x358), s[3]))) {
        done = 1;
    } else if (*(u32*)(this_ + 0x524) & 0x100) {
        a = ((u8*)GetCurrentSlotPtr(this_ + 0x358))[3];
        fn_800FD818(GetCurrentSlotPtr(this_ + 0x358), 1);
        b = ((u8*)GetCurrentSlotPtr(this_ + 0x358))[3];
        s = (u8*)GetCurrentSlotPtr(this_ + 0x358);
        if (a < s[2]) s[3] = a;
        fn_800FD818(GetCurrentSlotPtr(this_ + 0x358), -1);
        c = ((u8*)GetCurrentSlotPtr(this_ + 0x358))[3];
        s = (u8*)GetCurrentSlotPtr(this_ + 0x358);
        if ((u8)(s8)a < s[2]) s[3] = a;
        if (&prev != 0) prev = c;
        if (&next != 0) next = b;
        if (fn_800FD5E8(GetCurrentSlotPtr(this_ + 0x358), prev) ||
            fn_800FD5E8(GetCurrentSlotPtr(this_ + 0x358), next)) {
            done = 1;
        }
    }
    return done;
}

extern "C" void fn_801C8C84(char* this_, s32 a2, s32 a3) {
    u8 bA;
    u8 bB;
    u8* s;
    u8 done;
    u8 bC;
    u8 cc;
    u8 cb;
    u8 ca;
    u8 c9;
    u8 c8;
    f32 v[2];
    JGeometry::TVec3<f32> old;
    u8* rng;
    u32 bits;
    f32 r;
    char* me = this_;
    s32 room;

    if (!(u8)a2) {
        const JGeometry::TVec3<f32>& q = fn_800FE294(GetCurrentSlotPtr(me + 0x358), 0xff);
        *(f32*)(me + 0x32c) = q.x;
        *(f32*)(me + 0x330) = q.y;
        *(f32*)(me + 0x334) = q.z;
        room = *(s32*)(me + 0x4);
        TndrG* mgr = fn_802D6A9C();
        if (mgr->arr[room]) {
            room = *(s32*)(me + 0x4);
            if (room != fn_800FE25C(GetCurrentSlotPtr(me + 0x358), 0xff)) {
                return;
            }
            if ((u8)fn_800FD548(GetCurrentSlotPtr(me + 0x358), 0xff)) {
                return;
            }
            const JGeometry::TVec3f& next = fn_800FE294(GetCurrentSlotPtr(me + 0x358), 0xff);
            JGeometry::TVec3f p(next);
            if (fn_801CC9F8(me + 0xc, *(s32*)(me + 0x4)) && !(u16)fn_8022461C(&p, *(s32*)(me + 0x4))) {
                *(f32*)(me + 0x32c) = p.x;
                *(f32*)(me + 0x330) = p.y;
                *(f32*)(me + 0x334) = p.z;
            } else {
                ((JGeometry::TVec3f*)(me + 0x32c))->set(p.x, *(f32*)(me + 0x10), p.z);
            }
            return;
        }
        if ((u8)a3) {
            return;
        }
        done = 0;
        if (!(*(u32*)(me + 0x230) & 0x200000)) {
            s = (u8*)GetCurrentSlotPtr(me + 0x358);
            if (fn_800FD5E8(GetCurrentSlotPtr(me + 0x358), s[3])) {
                done = 1;
            } else if (*(u32*)(me + 0x524) & 0x100) {
                s = (u8*)GetCurrentSlotPtr(me + 0x358);
                bA = s[3];
                fn_800FD818(GetCurrentSlotPtr(me + 0x358), 1);
                s = (u8*)GetCurrentSlotPtr(me + 0x358);
                bB = s[3];
                s = (u8*)GetCurrentSlotPtr(me + 0x358);
                if ((u8)(s8)bA < s[2]) {
                    s[3] = bA;
                }
                fn_800FD818(GetCurrentSlotPtr(me + 0x358), -1);
                s = (u8*)GetCurrentSlotPtr(me + 0x358);
                bC = s[3];
                s = (u8*)GetCurrentSlotPtr(me + 0x358);
                if ((u8)(s8)bA < s[2]) {
                    s[3] = bA;
                }
                if (&cb != 0) {
                    cb = bC;
                }
                if (&cc != 0) {
                    cc = bB;
                }
                if (fn_800FD5E8(GetCurrentSlotPtr(me + 0x358), cb) || fn_800FD5E8(GetCurrentSlotPtr(me + 0x358), cc)) {
                    done = 1;
                }
            }
        } else {
            done = 1;
        }
        if (done) {
            return;
        }
        old = *(JGeometry::TVec3<f32>*)(me + 0x32c);
        *(f32*)(me + 0x32c) += 16.0f * (2.0f * ((JMARandFast*)((u8*)lbl_8053AAF8 + 0xb4))->get_ufloat_1() - 1.0f);
        *(f32*)(me + 0x330) += 16.0f * (2.0f * ((JMARandFast*)((u8*)lbl_8053AAF8 + 0xb4))->get_ufloat_1() - 1.0f);
        if (fn_801CAEF4(me, me + 0x32c, *(s32*)(me + 4))) {
            *(f32*)(me + 0x32c) = old.x;
            *(f32*)(me + 0x330) = old.y;
            *(f32*)(me + 0x334) = old.z;
        }
        return;
    }

    done = 1;
    if (*(u8*)(me + 0x59b) != 0) {
        done = 0;
    } else {
        room = *(s32*)(me + 4);
        TndrG* mgr = fn_802D6A9C();
        if (mgr->arr[room] || ((*(u32*)(me + 0x524) & 0x100) && fn_800FD5E8(GetCurrentSlotPtr(me + 0x358), 0xff))) done = 0;
    }
    if (!done) {
        return;
    }
    fn_801C9234(me, v);
    if ((*(u32*)(me + 0x524) & 0x800) && !(*(u32*)(me + 0x230) & 0x2000000) && !(*(u32*)(me + 0x230) & 0x100000) && fn_801CF888(me, v, me + 0x32c, *(s32*)(me + 4))) {
        done = 0;
        s = (u8*)GetCurrentSlotPtr(me + 0x358);
        bA = s[3];
        fn_800FD818(GetCurrentSlotPtr(me + 0x358), 1);
        s = (u8*)GetCurrentSlotPtr(me + 0x358);
        bB = s[3];
        s = (u8*)GetCurrentSlotPtr(me + 0x358);
        if ((u8)(s8)bA < s[2]) {
            s[3] = bA;
        }
        fn_800FD818(GetCurrentSlotPtr(me + 0x358), -1);
        s = (u8*)GetCurrentSlotPtr(me + 0x358);
        bC = s[3];
        s = (u8*)GetCurrentSlotPtr(me + 0x358);
        if ((u8)(s8)bA < s[2]) {
            s[3] = bA;
        }
        if (&c8 != 0) {
            c8 = bC;
        }
        if (&c9 != 0) {
            c9 = bA;
        }
        if (&ca != 0) {
            ca = bB;
        }
        if (fn_800FD4C0(GetCurrentSlotPtr(me + 0x358), c9, c8) || fn_800FD4C0(GetCurrentSlotPtr(me + 0x358), c9, ca)) {
            *(s32*)(me + 0x2a8) = 0;
            *(u32*)(me + 0x230) &= 0xfffdefff;
            *(u32*)(me + 0x230) |= 0x400000;
            const JGeometry::TVec3<f32>& q2 = fn_800FE294(GetCurrentSlotPtr(me + 0x358), 0xff);
            *(f32*)(me + 0x32c) = q2.x;
            *(f32*)(me + 0x330) = q2.y;
            *(f32*)(me + 0x334) = q2.z;
            done = 1;
        }
        if (done) return;
    }
    if (*(s32*)(me + 0x2a8) < 0x10) {
        TndrMotion* slot = (TndrMotion*)(me + *(s32*)(me + 0x2a8) * 8);
        slot->points[0].x = v[0];
        slot->points[0].y = v[1];
        *(s32*)(me + 0x2a8) += 1;
    }
    if (*(s32*)(me + 0x2a8) < 0x10) {
        TndrMotion* slot = (TndrMotion*)(me + *(s32*)(me + 0x2a8) * 8);
        slot->points[0].x = *(f32*)(me + 0x32c);
        slot->points[0].y = *(f32*)(me + 0x330);
        *(s32*)(me + 0x2a8) += 1;
    }
    ((JGeometry::TVec3f*)(me + 0x32c))->set(v[0], v[1], lbl_8053EEF4);
    *(s16*)(me + 0x33c) = fn_801D02E0(me, me + 0x32c);
    *(u32*)(me + 0x230) &= 0xfffdffff;
    *(u32*)(me + 0x230) |= 0x1000;
}

extern "C" void fn_801C9420(char* this_, f32* v);
extern "C" void fn_801C9234(char* this_, f32* out)
{
    f32 v[2];
    f32 a270x;
    f32 a270y;
    f32 a90x;
    f32 a90y;
    f32 x;
    f32 y;
    x = *(f32*)(this_ + 0x264);
    y = *(f32*)(this_ + 0x268);
    f32 t0 = JMAAtan2Radian(*(f32*)(this_ + 0x3c), *(f32*)(this_ + 0x40));
    s16 ang = t0 * lbl_8053EEFC;
    a90x = x * JMACosShort(0x4000) - y * JMASinShort(0x4000);
    a90y = x * JMASinShort(0x4000) + y * JMACosShort(0x4000);
    a270x = x * JMACosShort(0xC000) - y * JMASinShort(0xC000);
    a270y = x * JMASinShort(0xC000) + y * JMACosShort(0xC000);
    f32 t1 = JMAAtan2Radian(a90x, a90y);
    s16 i1 = t1 * lbl_8053EEFC;
    f32 d1 = __fabsf((f32)(s16)(ang - i1));
    f32 t2 = JMAAtan2Radian(a270x, a270y);
    s16 i2 = t2 * lbl_8053EEFC;
    f32 d2 = __fabsf((f32)(s16)(ang - i2));
    if (0.000030517578f * d2 < 0.000030517578f * d1) {
        v[0] = a270x;
        v[1] = a270y;
    } else {
        v[0] = a90x;
        v[1] = a90y;
    }
    fn_801C9420(this_, v);
    f32 ox = *(f32*)(this_ + 0xc) + v[0];
    f32 oy = *(f32*)(this_ + 0x10) + v[1];
    out[0] = ox;
    out[1] = oy;
}

extern "C" void fn_801C9420(char* this_, f32* v) {
    JGeometry::TVec2<f32> cur;
    JGeometry::TVec2<f32> next;
    JGeometry::TVec2<f32> prev;
    s32 j;
    s32 i;
    f32 ox = *(f32*)(this_ + 0xc);
    f32 oy = *(f32*)(this_ + 0x10);
    for (i = 0; i < 2; i++) {
        ((JGeometry::TVec2<f32>*)v)->normalize();
        ((JGeometry::TVec2<f32>*)v)->scale(8.0f);
        f32 vx = v[0];
        f32 vy = v[1];
        cur.x = ox;
        cur.y = oy;
        for (j = 0; j < 30; j++) {
            prev.x = cur.x;
            prev.y = cur.y;
            cur.x += vx;
            cur.y += vy;
            if (fn_801CF888(this_, &prev, &cur, *(s32*)(this_ + 0x4))) {
                break;
            }
            JGeometry::TVec2<f32> d;
            d.x = 0.0f;
            d.y = *(f32*)(this_ + 0x330) - cur.y;
            d.x = *(f32*)(this_ + 0x32c) - cur.x;
            d.normalize();
            d.scale(14.0f);
            next.x = cur.x + d.x;
            next.y = cur.y + d.y;
            if (!fn_801CF888(this_, &cur, &next, *(s32*)(this_ + 0x4))) {
                ((JGeometry::TVec2<f32>*)v)->set(cur.x - ox, cur.y - oy);
                return;
            }
        }
        v[0] = -v[0];
        v[1] = -v[1];
    }
    *(u32*)(this_ + 0x230) |= 0x100000;
    v[0] = -v[0];
    v[1] = -v[1];
    ((JGeometry::TVec2<f32>*)v)->normalize();
    ((JGeometry::TVec2<f32>*)v)->scale(8.0f);
}

extern "C" void* lbl_8053AAF8;
extern "C" void fn_800FD818(void* p, s32 n);
extern "C" s32 fn_800FE25C(void* p, u8 n);
extern "C" u8 fn_801C976C(char* this_) {
    u8 prev;
    u8 next;
    getSlotNeighbours(this_, &prev, &next);
    u8 x;
    s32 cur;
    if (((JMARandFast*)((u8*)lbl_8053AAF8 + 0xb4))->get_ufloat_1() < lbl_8053EED8) {
        x = next;
        cur = *(s32*)(this_ + 4);
        if (cur != fn_800FE25C(GetCurrentSlotPtr(this_ + 0x358), x)) {
            x = prev;
        }
    } else {
        x = prev;
        cur = *(s32*)(this_ + 4);
        if (cur != fn_800FE25C(GetCurrentSlotPtr(this_ + 0x358), x)) {
            x = next;
        }
    }
    return x;
}

void __sinit_tu_801C71BC_cpp(void) {}
