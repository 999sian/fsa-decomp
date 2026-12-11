#include "Game/ItemBase.h"
#include "JSystem/JMath/JMath.h"
#include "std/math.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JAudio/JASFakeMatchFSA.h"
#include "JSystem/JGeometry/Box.h"

extern "C" void* fn_802D6A9C(void);
extern "C" s32 fn_8023DE58(s32 idx);
extern "C" void fn_801EE434(void* handle);
extern "C" void __dt__5ActorFv(void* this_, int how);
extern "C" void __dl__FPv(void* p);
extern void* lbl_804AB8C0[];

extern "C" void* fn_801F856C(void);
extern "C" int fn_801F78F4(void* mgr, unsigned int code, int idx);
extern "C" void* fn_801F666C(void* mgr, int idx);
extern "C" unsigned char fn_801F6758(void* pos, int idx, float margin);
extern const float lbl_80541EEC;
extern "C" int fn_8013CC50(int, char*, float, int, int, int, int, int, int);
extern "C" void fn_8013CB44(void*, void*, int, int, int);
extern const float lbl_80541EBC;
static inline f32 enemyRandUnit(u32* seed) {
    union { f32 f; u32 s; } out;
    *seed = *seed * 0x19660d + 0x3c6ef35f;
    out.s = (*seed >> 9) | 0x3f800000;
    return out.f - lbl_80541EBC;
}

struct RoomMgr131DF { u8 flag(u32 i) { return mFlags[i]; } u8 pad[0x131df]; u8 mFlags[1]; };
extern float lbl_80541E98;
extern const float lbl_80541E9C;
extern const float lbl_80541EBC;
extern const float lbl_80541ECC;
extern const float lbl_80541EE4;
extern float lbl_80541EFC;
extern float lbl_80541F10;
extern "C" u8 fn_8023F264(s32);
extern "C" u8 fn_8022DCD8(s32);
extern "C" u8 fn_8022F478(s32);
extern "C" u8 fn_80236B50(s32);
extern "C" u8 fn_8022D534(s32);
extern "C" void* fn_8023E724(s32);
extern "C" s32 ClassifyBamAngleToQuadrant(u16 angle);
extern const f32 lbl_80541EB8;
static inline s16 enemyAngle(f32 y, f32 x) {
    f32 angle = JMath::atanTable_.atan2_(y, x);
    return angle * lbl_80541EB8;
}
// Virtual interface of the actor, up to the slot this file calls.
struct EnemyVirt {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual u8 v11();
};

// True when the position is outside the room by more than `margin`.
static inline u8 enemyOutside(f32 margin, void* pos, s32 room) {
    return fn_801F6758(pos, room, margin);
}

// True for the kinds that go after a player once they are thrown.
static inline bool enemyChasesWhenThrown(char* this_) {
    switch (*(s32*)(this_ + 0x290)) {
    case 2:
    case 3:
    case 8:
        return true;
    case 0:
    case 1:
    case 4:
    case 5:
    case 6:
    case 7:
        return false;
    }
    return false;
}

// True when the given player stands in `room`.
static inline bool enemyPlayerInRoom(s32 room, s32 player) {
    return room == fn_8023DE58(player);
}

extern "C" void fn_8032F148(void* p1, s32 idx, u16* outAng, s32* outQuad, f32* outDist, s32* outFlag, s32 slot) {
    s32 room;
    char* a = (char*)fn_801F666C(fn_801F856C(), idx);
    f32 dist = lbl_80541E98;
    u32 ang = 0;
    s32 result = -1;
    s32 mode;
    f32 dx;
    f32 dy;
    f32 len;

    if (a == 0) {
        if (outQuad != 0) *outQuad = -1;
        if (outFlag != 0) *outFlag = -1;
        return;
    }
    mode = 0;
    if (fn_8023DE58(slot) < 8 && *(s32*)(a + 4) == 8) {
        mode = 2;
    } else {
        room = *(s32*)(a + 4);
        if (room == fn_8023DE58(slot)) {
            mode = 1;
        }
    }
    if (fn_8023F264(slot) && !fn_8022DCD8(slot) && mode != 0 && !fn_8022F478(slot) && !fn_80236B50(slot) && !fn_8022D534(slot)) {
        if (mode == 1) {
            dx = *(f32*)(a + 0xc) - ((f32*)fn_8023E724(slot))[0];
            dy = *(f32*)(a + 0x10) - ((f32*)fn_8023E724(slot))[1];
        } else {
            JGeometry::TBox2<f32> tmp;
            s32 q = fn_8023DE58(slot);
            char* m = (char*)fn_802D6A9C();
            const JGeometry::TBox2<f32>* box;
            if (q < 8) box = (JGeometry::TBox2<f32>*)(m + 0xcc);
            else box = (JGeometry::TBox2<f32>*)(m + 0xdc);
            tmp = *box;
            dx = *(f32*)(a + 0xc) - (((f32*)fn_8023E724(slot))[0] - ((f32*)&tmp)[0]);
            dy = *(f32*)(a + 0x10) - (((f32*)fn_8023E724(slot))[1] - ((f32*)&tmp)[1]);
        }
        len = std::sqrtf(dx * dx + dy * dy);
        dist = len;
        f32 angle = JMath::atanTable_.atan2_(-dx, -dy);
        angle *= lbl_80541EB8;
        ang = (u32)(s32)angle & 0xffff;
        result = slot;
    }
    if (result < 0) {
        if (outQuad != 0) *outQuad = -1;
        if (outFlag != 0) *outFlag = -1;
    } else {
        if (outAng != 0) *outAng = ang;
        if (outQuad != 0) *outQuad = ClassifyBamAngleToQuadrant((u16)ang);
        if (outDist != 0) *outDist = dist;
        if (outFlag != 0) *outFlag = result;
    }
}

extern "C" void fn_8032F4A8(char* this_) {
    extern unsigned char* lbl_8053AAF8;
    extern unsigned char lbl_80471A78[];
    extern unsigned short fn_8022461C(void* a, int b);
    extern int fn_8023CB24(int a);
    extern int fn_8023CA88(int a);
    extern void fn_801F06F0(char* a, void* p2, int p3, void* p4, int p5, float f6, float f7);
    extern void fn_803075AC(void* h, int room, void* pos, int idx, int a, int b, int c, int d, int e, int f);

    if (*(unsigned char*)(this_ + 0x2a7) != 1 && *(unsigned char*)(this_ + 0x288) != 0) {
        DrawRec rec;
        int bVar1 = 0;
        int uVar9 = 7;
        int iVar8 = 0;

        if (lbl_80541E9C == *(float*)(this_ + 0x14) && (int)fn_8022461C(this_ + 0xc, *(int*)(this_ + 4)) == 0x39) {
            uVar9 = 0;
        }
        rec.b20 = 0;
        if (*(unsigned char*)(this_ + 0x2a8) == 1) {
            int iVar2 = *(int*)(this_ + 0x25c);
            if (iVar2 >= 0 && iVar2 <= 3) {
                iVar8 = iVar2 + 1;
            }
        }
        switch (iVar8) {
        case 1:
            ((u8*)&rec)[0x15] = 0x14;
            ((u8*)&rec)[0x10] = 0xc8;
            ((u8*)&rec)[0x12] = 0x96;
            break;
        case 2:
            ((u8*)&rec)[0x14] = 0x14;
            ((u8*)&rec)[0x11] = 0xc8;
            ((u8*)&rec)[0x12] = 0xaa;
            break;
        case 3:
            ((u8*)&rec)[0x16] = 0x14;
            ((u8*)&rec)[0x10] = 0xb4;
            ((u8*)&rec)[0x11] = 0xc8;
            break;
        case 4:
            ((u8*)&rec)[0x14] = 0x14;
            ((u8*)&rec)[0x16] = 0x14;
            ((u8*)&rec)[0x11] = 0xc3;
            break;
        }
        if (*(int*)(this_ + 0x230) == 3) {
            rec.b1d = 1;
            rec.b1c = 1;
            if (*(int*)(this_ + 0x290) != 0 && (*(unsigned int*)(this_ + 0x26c) & 8) == 0) {
                rec.ids[0xb] = 9;
            }
        } else {
            if (*(int*)(this_ + 0x290) != 0 && *(int*)(this_ + 0x290) != 6) {
                rec.ids[0xb] = 9;
            }
            if (*(int*)(this_ + 0x23c) != 0) {
                rec.w30 = 0x11;
            }
        }
        if (*(unsigned char*)(this_ + 0xc4) != 0) {
            uVar9 = -1;
            ((u8*)&rec)[0x13] = *(unsigned char*)(this_ + 0x288);
            rec.b1d = fn_8023CB24(*(int*)(this_ + 0xc8)) + 1;
            rec.b1c = fn_8023CA88(*(int*)(this_ + 0xc8));
            bVar1 = 1;
        }
        if (*(int*)(this_ + 0x230) == 10) {
            if (lbl_8053AAF8[0x7f] == 1) {
                rec.b1d = fn_8023CB24(*(int*)(this_ + 0x25c)) + 1;
                rec.b1c = fn_8023CA88(*(int*)(this_ + 0x25c));
                if (*(int*)(this_ + 0x290) != 2) {
                    fn_801F06F0(this_, lbl_80471A78, *(int*)(this_ + 0x264) + 0x11, &rec, -1, lbl_80541EBC, lbl_80541EBC);
                    fn_803075AC(*(void**)(this_ + 0x198), *(int*)(this_ + 4), this_ + 0xc, 0x11, 0, 2, -1, 1, 0, 0);
                } else {
                    fn_801F06F0(this_, lbl_80471A78, *(int*)(this_ + 0x264) + 0x1d, &rec, -1, lbl_80541EBC, lbl_80541EBC);
                    fn_803075AC(*(void**)(this_ + 0x198), *(int*)(this_ + 4), this_ + 0xc, 0x1d, 0, 2, -1, 1, 0, 0);
                }
            }
        } else {
            int iVar3 = *(int*)(this_ + 0x290);
            if (iVar3 == 2 || ((iVar3 == 0 || iVar3 == 6 || iVar3 == 1) && *(unsigned char*)(this_ + 0x2a1) == 1)) {
                fn_801F06F0(this_, lbl_80471A78, *(int*)(this_ + 0x264) + 0x2c7, &rec, uVar9, lbl_80541EBC, lbl_80541EBC);
                fn_803075AC(*(void**)(this_ + 0x198), *(int*)(this_ + 4), this_ + 0xc, *(int*)(this_ + 0x264) + 0x2c7, 0, 2, -1, bVar1, 0, 0);
            } else {
                fn_801F06F0(this_, lbl_80471A78, *(int*)(this_ + 0x264) + 0x2af, &rec, uVar9, lbl_80541EBC, lbl_80541EBC);
                fn_803075AC(*(void**)(this_ + 0x198), *(int*)(this_ + 4), this_ + 0xc, *(int*)(this_ + 0x264) + 0x2af, 0, 2, -1, bVar1, 0, 0);
            }
        }
    }
}

extern "C" void fn_803319B8(char* this_);
extern "C" void fn_80331B40(char* this_);
extern "C" void fn_80331C24(char* this_);
extern "C" void fn_80331D38(char* this_);
extern "C" void fn_80331E6C(char* this_);
extern "C" unsigned char fn_80332378(char* this_);
extern "C" void fn_803324A8(char* this_);
extern "C" void fn_80332A60(char* this_);
extern "C" void fn_8032F96C(char* this_) {
    extern unsigned char* lbl_8053AAF8;
    extern void* lbl_8053AED0;
    extern const float lbl_80541EC0;
    extern const float lbl_80541EC4;
    extern const float lbl_80541EC8;
    extern const float lbl_80541ED0;
    extern const float lbl_80541ED4;
    extern float lbl_80541ED8;
    extern const float lbl_80541EDC;
    extern float lbl_80541EE0;
    extern float lbl_80541EE8;
    extern const float lbl_80541EF0;
    extern const float lbl_80541EF4;
    extern const float lbl_80541EF8;
    extern const double lbl_80541F00;
    extern const float lbl_80541F08;
    extern unsigned char fn_8022F9E4(int idx, int a0, unsigned char a1, unsigned char a2);
    extern u8 fn_801F2B7C(char* a, s32 b, s32 c, s32 d);
    extern void fn_801F71A4(void* p, f32 a, f32 b, f32 c);
    extern f32 fn_80154378(f32 x);
    extern int fn_801EEC98(char* a, void* h, u16* ang, s32* quad, f32* dist, s32* who, int g, int i);
    extern void fn_8043D67C(void* mgr, s32 id, s32 arg, s32 flag);
    extern void fn_8043D874(void* mgr, s32 player, s32 n, s32 flag);
    extern void* Actor_CreateByID(void* mgr, u32 name, s32 room, void* pos, u32 arg, s32 a, s32 b);
    extern u8 fn_8022F514(s32 i);
    extern s32 fn_8022F3DC(s32 i);
    extern s32 fn_8022F340(s32 i);
    extern s32 fn_80230CFC(s32 i);
    extern u16 fn_801F6874(u16 dir);
    extern u8 fn_8022E438(s32 i, s32 j);
    extern s32 fn_80236228(s32 i);
    extern s32 fn_80237774(s32 i);
    extern void fn_802362C4(s32 i, s32 n);
    extern void fn_80236554(s32 i, s32 n, s32 c);
    extern void fn_80230EB8(s32 i, s32 n);
    extern void fn_80238548(s32 i, s32 n, void* pos, s32 c);
    extern void fn_801F714C(void* cur, u16 target, s32 a, s32 step);
    extern u8 fn_801F2740(char* a, s32 i);
    extern f32* fn_8023E7B0(s32 i);
    extern u8 fn_8023BCD4(s32 i);
    extern u8 fn_8022D75C(s32 i);
    extern s32 fn_8022CAF8(s32 i);
    extern void fn_801F0E34(char* a, u32 b, u32 c);
    extern void detach__5ActorFv(char* a);

    JGeometry::TVec3<f32>* pos = (JGeometry::TVec3<f32>*)(this_ + 0xc);
    JGeometry::TVec3<f32>* vel = (JGeometry::TVec3<f32>*)(this_ + 0x3c);
    JGeometry::TVec3<f32>* acc = (JGeometry::TVec3<f32>*)(this_ + 0x2b8);
    JGeometry::TVec3<f32>* home = (JGeometry::TVec3<f32>*)(this_ + 0x2d0);
    f32 dist;
    s32 quad;
    s32 who;
    u16 ang;
    s32 hit;
    s32 bestA;
    s32 bestB;

    if (*(s32*)(this_ + 0x230) == 2) {
        if (fn_8022F9E4(*(s32*)(this_ + 0x25c), *(s32*)(this_ + 0x198), 0, 0) == 1) {
            *(s32*)(this_ + 0x230) = 3;
        }
        return;
    }
    if (*(u8*)(this_ + 0x2a7) == 1) {
        if (((EnemyVirt*)this_)->v11() == 1) {
            *(u8*)(this_ + 0x2a7) = 0;
        }
        return;
    }

    quad = -1;
    hit = 0;
    dist = lbl_80541E9C;
    bestA = -1;
    bestB = -1;
    ang = 0;
    who = -1;

    *(s32*)(this_ + 0x26c) += 1;
    *(s32*)(this_ + 0x108) = 1000;
    char* e = *(char**)(this_ + 0x2f4);
    if (e != 0) {
        *(u32*)(e + 0xf4) |= 1;
        *(s32*)(e + 0x24) = 1;
        *(s32*)(this_ + 0x2f4) = 0;
    }
    if (*(s32*)(this_ + 0x290) == 0 || *(s32*)(this_ + 0x290) == 6) {
        fn_80332A60(this_);
        if (*(u8*)(this_ + 0xc4) == 0) {
            fn_803324A8(this_);
        }
    }
    fn_801F71A4(this_ + 0x3c, *(f32*)(this_ + 0x2b8), lbl_80541EC0, lbl_80541EBC);
    fn_801F71A4(this_ + 0x40, *(f32*)(this_ + 0x2bc), lbl_80541EC0, lbl_80541EBC);
    fn_801F71A4(this_ + 0x44, *(f32*)(this_ + 0x2c0), lbl_80541EC4, lbl_80541EBC);
    pos->add(*vel);

    u8 landed = 0;
    if (*(u8*)(this_ + 0xc4) == 0 && (*(s32*)(this_ + 0x290) == 0 || *(s32*)(this_ + 0x290) == 6)) {
        landed = fn_80332378(this_);
        fn_80331E6C(this_);
        fn_80331D38(this_);
    }
    fn_80331C24(this_);
    fn_80331B40(this_);

    switch (*(s32*)(this_ + 0x230)) {
    case 0:
        if (*(s32*)(this_ + 0x23c) != 0) {
            if (*(s32*)(this_ + 0x23c) < 10 && fn_801F2B7C(this_, *(s32*)(this_ + 0x114), -1, 5)) {
                if (lbl_80541E9C != vel->x) {
                    f32 y = lbl_80541EC8;
                    f32 z = lbl_80541ECC;
                    acc->y = y;
                    acc->z = z;
                } else if (lbl_80541E9C != vel->y) {
                    if ((s32)(lbl_80541ED0 * enemyRandUnit((u32*)(lbl_8053AAF8 + 0xb4))) != 0) {
                        acc->x = lbl_80541ECC;
                    } else {
                        acc->x = lbl_80541EC8;
                    }
                    acc->z = lbl_80541ECC;
                }
                *(JGeometry::TVec3<f32>*)(this_ + 0x2c4) = *acc;
                acc->x = acc->y = acc->z = lbl_80541E9C;
                vel->x = vel->y = vel->z = lbl_80541E9C;
                home->set(*pos);
                *(s32*)(this_ + 0x23c) = 0x14;
                if (*(s32*)(this_ + 0x290) != 6) {
                    *(s32*)(this_ + 0x290) = 0xffff;
                    *(s32*)(this_ + 0x230) = 0xb;
                } else {
                    *(s32*)(this_ + 0x23c) = 0;
                }
            } else if (landed) {
                *(s32*)(this_ + 0x23c) = 0;
                home->set(*pos);
                acc->x = lbl_80541E9C;
                acc->y = lbl_80541E9C;
                acc->z = lbl_80541E9C;
                *(u8*)(this_ + 0x2a5) = 1;
            }
        } else {
            if (*(s32*)(this_ + 0x238) == 0) {
                *(s32*)(this_ + 0x238) = (s32)(lbl_80541ED4 * enemyRandUnit((u32*)(lbl_8053AAF8 + 0xb4))) + 0x32;
                *(s32*)(this_ + 0x258) += 1;
                *(s32*)(this_ + 0x258) &= 1;
                acc->x = lbl_80541E9C;
                acc->y = lbl_80541E9C;
                acc->z = lbl_80541E9C;
                if (*(u8*)(this_ + 0x2a5) == 0) {
                    home->set(*pos);
                    *(u8*)(this_ + 0x2a5) = 1;
                }
                if (*(s32*)(this_ + 0x258) == 0) {
                    f32 dx;
                    f32 dy;
                    dy = pos->y - home->y;
                    dx = pos->x - home->x;
                    if (fn_80154378(dx * dx + dy * dy) > lbl_80541ED8 && *(s32*)(this_ + 0x290) == 0) {
                        ang = enemyAngle(-dx, -dy);
                    } else {
                        ang = (s32)(lbl_80541EDC * enemyRandUnit((u32*)(lbl_8053AAF8 + 0xb4)));
                    }
                    f32 speed = lbl_80541EBC;
                    if (*(u8*)(this_ + 0x2a3) == 1) {
                        speed = lbl_80541ED0;
                    }
                    s32 room = *(s32*)(this_ + 4);
                    if (((RoomMgr131DF*)fn_802D6A9C())->flag(room) == 0 || lbl_80541E9C == *(f32*)(this_ + 0x2b4)) {
                        acc->x = speed * JMath::sincosTable_.sinShort(ang);
                        acc->y = speed * JMath::sincosTable_.cosShort(ang);
                    } else {
                        acc->x = speed * JMath::sincosTable_.sinShort(ang);
                    }
                    if (acc->x >= lbl_80541E9C) {
                        *(s32*)(this_ + 0x98) = 0;
                    } else {
                        *(s32*)(this_ + 0x98) = 1;
                    }
                }
            }
            if (pos->z > lbl_80541E9C) {
                vel->z -= lbl_80541EBC;
            }
            if (pos->z <= lbl_80541E9C) {
                pos->z = lbl_80541E9C;
                home->set(*pos);
                *(s32*)(this_ + 0xb8) = 2;
                fn_803319B8(this_);
                if (*(s32*)(this_ + 0x258) == 0) {
                    vel->z = lbl_80541ECC;
                }
            }
            s32 room = *(s32*)(this_ + 4);
            if (((RoomMgr131DF*)fn_802D6A9C())->flag(room) == 1) {
                if (*(s32*)(this_ + 0x23c) <= 0) {
                    acc->y += *(f32*)(this_ + 0x2b4);
                }
                if (lbl_80541E9C == *(f32*)(this_ + 0x2b4)) {
                    *(u8*)(this_ + 0x2a9) = 0;
                } else {
                    *(u8*)(this_ + 0x2a9) = 1;
                }
                *(f32*)(this_ + 0x2b4) = lbl_80541EC0;
                *(s32*)(this_ + 0xb8) = 2;
            }
        }
        break;
    case 1:
        if (*(s32*)(this_ + 0x240) == 0) {
            if (*(s32*)(this_ + 0x268) <= 0 && *(s32*)(this_ + 0x290) != 6) {
                fn_801EEC98(this_, *(void**)(this_ + 0x198), &ang, 0, 0, 0, 0, *(s32*)(this_ + 0x28c));
                *(s32*)(this_ + 0x240) = 10;
                acc->x = lbl_80541EC8 * JMath::sincosTable_.sinShort(ang);
                acc->y = lbl_80541EC8 * JMath::sincosTable_.cosShort(ang);
                acc->z = lbl_80541EC0;
                if (acc->x >= lbl_80541E9C) {
                    *(s32*)(this_ + 0x98) = 0;
                } else {
                    *(s32*)(this_ + 0x98) = 1;
                }
                *(s32*)(this_ + 0x230) = 7;
                *(s32*)(this_ + 0x290) = 1;
            } else {
                *(f32*)(this_ + 0x2b0) = lbl_80541E9C;
                *(s32*)(this_ + 0x268) = 10;
                *(s32*)(this_ + 0x230) = 0;
                fn_803319B8(this_);
                home->set(*pos);
            }
        } else {
            if (*(s32*)(this_ + 0x238) == 0) {
                f32 d = lbl_80541E9C;
                *(s32*)(this_ + 0x238) = 2;
                fn_801EEC98(this_, *(void**)(this_ + 0x198), &ang, &quad, &d, 0, 0, 0);
                if (quad < 0 || *(s32*)(this_ + 0x174) > 0 || d > lbl_80541EE0) {
                    ang = enemyAngle(-(pos->x - home->x), -(pos->y - home->y));
                }
                ang += 0x8000;
                if (landed == 1) {
                    s32 dir;
                    if (*(s32*)(this_ + 0x2ac) == 0) {
                        f32 half = lbl_80541EE4;
                        if (enemyRandUnit((u32*)(lbl_8053AAF8 + 0xb4)) > half) {
                            dir = 1;
                        } else {
                            dir = -1;
                        }
                    } else {
                        dir = *(s32*)(this_ + 0x2ac);
                        if (*(f32*)(this_ + 0x2b0) >= d) {
                            dir = -dir;
                        }
                    }
                    if (dir == 1) {
                        ang += 0x2000;
                        *(s32*)(this_ + 0x2ac) = 1;
                    } else {
                        ang -= 0x2000;
                        *(s32*)(this_ + 0x2ac) = -1;
                    }
                    *(f32*)(this_ + 0x2b0) = d;
                    *(s32*)(this_ + 0x238) = 3;
                } else {
                    *(f32*)(this_ + 0x2b0) = lbl_80541E9C;
                }
                f32 speed = lbl_80541ED0;
                if (*(u8*)(this_ + 0x2a3) == 1) {
                    speed = lbl_80541EE8;
                }
                s32 room = *(s32*)(this_ + 4);
                if (((RoomMgr131DF*)fn_802D6A9C())->flag(room) == 0 || lbl_80541E9C == *(f32*)(this_ + 0x2b4)) {
                    acc->x = speed * JMath::sincosTable_.sinShort(ang);
                    acc->y = speed * JMath::sincosTable_.cosShort(ang);
                } else {
                    acc->x = speed * JMath::sincosTable_.sinShort(ang);
                }
            }
            if (*(s32*)(this_ + 0x250) <= 0) {
                if (acc->x >= lbl_80541E9C) {
                    *(s32*)(this_ + 0x98) = 0;
                } else {
                    *(s32*)(this_ + 0x98) = 1;
                }
                *(s32*)(this_ + 0x250) = 10;
            }
            if (*(s32*)(this_ + 0x268) <= 0 && *(s32*)(this_ + 0x240) % 2 == 1) {
                if (*(u8*)(this_ + 0x2a0) == 1) {
                    fn_8043D67C(lbl_8053AED0, 0x1b6, 0, 0);
                    *(u8*)(this_ + 0x2a0) = 0;
                }
                char* m = (char*)fn_802D6A9C();
                JGeometry::TVec3<f32> p;
                p.z = lbl_80541EEC;
                switch ((s32)(lbl_80541EF0 * enemyRandUnit((u32*)(lbl_8053AAF8 + 0xb4)))) {
                case 0:
                    p.x = *(f32*)(m + 0xcc) - lbl_80541EEC;
                    p.y = (lbl_80541EF4 * (*(f32*)(m + 0xd8) - *(f32*)(m + 0xd0)) + *(f32*)(m + 0xd0)) *
                          enemyRandUnit((u32*)(lbl_8053AAF8 + 0xb4));
                    break;
                case 1:
                    p.x = lbl_80541EEC + *(f32*)(m + 0xd4);
                    p.y = (lbl_80541EF4 * (*(f32*)(m + 0xd8) - *(f32*)(m + 0xd0)) + *(f32*)(m + 0xd0)) *
                          enemyRandUnit((u32*)(lbl_8053AAF8 + 0xb4));
                    break;
                case 2:
                    p.y = *(f32*)(m + 0xd0) - lbl_80541EEC;
                    p.x = (lbl_80541EF4 * (*(f32*)(m + 0xd4) - *(f32*)(m + 0xcc)) + *(f32*)(m + 0xcc)) *
                          enemyRandUnit((u32*)(lbl_8053AAF8 + 0xb4));
                    break;
                case 3:
                    p.y = lbl_80541EEC + *(f32*)(m + 0xd8);
                    p.x = (lbl_80541EF4 * (*(f32*)(m + 0xd4) - *(f32*)(m + 0xcc)) + *(f32*)(m + 0xcc)) *
                          enemyRandUnit((u32*)(lbl_8053AAF8 + 0xb4));
                    break;
                }
                Actor_CreateByID(fn_801F856C(), 'NIWA', 0, &p, (*(u8*)(this_ + 0x2a1) << 12) | 1, -1, -1);
            }
            s32 room = *(s32*)(this_ + 4);
            if (((RoomMgr131DF*)fn_802D6A9C())->flag(room) == 1) {
                acc->y += *(f32*)(this_ + 0x2b4);
                if (lbl_80541E9C == *(f32*)(this_ + 0x2b4)) {
                    *(u8*)(this_ + 0x2a9) = 0;
                } else {
                    *(u8*)(this_ + 0x2a9) = 1;
                }
                *(f32*)(this_ + 0x2b4) = lbl_80541EC0;
            }
        }
        break;
    case 2:
        break;
    case 3:
        if (*(u8*)(this_ + 0xc4) == 0) {
            switch (*(s32*)(this_ + 0x290)) {
            default:
            case 0:
            case 1:
            case 4:
            case 5:
            case 6:
            case 7: {
                *(s32*)(this_ + 0x23c) = 0x12;
                acc->set(*vel);
                s32 room = *(s32*)(this_ + 4);
                if (((RoomMgr131DF*)fn_802D6A9C())->flag(room) == 1) {
                    pos->y -= pos->z;
                    pos->z = lbl_80541E9C;
                    acc->y -= acc->z;
                    acc->z = lbl_80541E9C;
                    vel->y -= vel->z;
                    vel->z = lbl_80541E9C;
                }
                if (fn_8022F514(*(s32*)(this_ + 0x25c)) == 1) {
                    *(s32*)(this_ + 0x25c) = fn_8022F3DC(*(s32*)(this_ + 0x25c));
                }
                *(s32*)(this_ + 0x230) = 0;
                break;
            }
            case 2:
            case 3:
            case 8:
                *(s32*)(this_ + 0x238) = 0;
                *(s32*)(this_ + 0x240) = 1000;
                *(u16*)(this_ + 0x29c) = fn_801F6874(fn_80230CFC(*(s32*)(this_ + 0x25c)));
                *(u16*)(this_ + 0x29e) = *(u16*)(this_ + 0x29c);
                if (*(s32*)(this_ + 0x290) == 2) {
                    *(s32*)(this_ + 0x230) = 4;
                } else if (*(s32*)(this_ + 0x290) == 8) {
                    *(s32*)(this_ + 0x230) = 5;
                } else {
                    *(u16*)(this_ + 0x94) = 0xffff;
                    for (s32 i = 0; i < 4; i++) {
                        if (i != *(s32*)(this_ + 0x25c) && fn_8023F264(i)) {
                            if (*(u16*)(this_ + 0x94) == 0xffff) {
                                *(u16*)(this_ + 0x94) = i;
                            } else {
                                Actor_CreateByID(fn_801F856C(), 'NIWA', *(s32*)(this_ + 4), this_ + 0xc,
                                                 (*(s32*)(this_ + 0x25c) << 8) | (i << 4) | 4, -1, -1);
                            }
                        }
                    }
                    *(s32*)(this_ + 0x230) = 6;
                }
                break;
            }
        } else {
            if (*(u8*)(this_ + 0x2a8) == 0) {
                *(s32*)(this_ + 0x25c) = *(s32*)(this_ + 0xc8);
            }
            *(s32*)(this_ + 0x98) = fn_80230CFC(*(s32*)(this_ + 0xc8));
            pos->set(*(JGeometry::TVec3<f32>*)fn_8023E7B0(*(s32*)(this_ + 0xc8)));
            *(s32*)(this_ + 4) = fn_8023DE58(*(s32*)(this_ + 0xc8));
            *(u8*)(this_ + 0x288) = fn_8023BCD4(*(s32*)(this_ + 0xc8));
        }
        break;
    case 4:
    case 5:
        if (*(s32*)(this_ + 0x238) == 0) {
            *(u16*)(this_ + 0x94) = 0xffff;
            for (s32 i = 0; i < 4; i++) {
                if (fn_8023F264(i) && i != *(s32*)(this_ + 0x25c) && !fn_8022E438(i, *(s32*)(this_ + 0x25c)) &&
                    !fn_8022F514(i) && (u8)((lbl_8053AAF8[0x82] & (u8)(1 << i)) != 0) == 1 &&
                    (*(s32*)(this_ + 4) == fn_8023DE58(i) || fn_8023DE58(i) < 8) && !fn_80236B50(i)) {
                    if (lbl_8053AAF8[0x7f] == 1) {
                        if (bestA < fn_80236228(i)) {
                            bestA = fn_80236228(i);
                            *(u16*)(this_ + 0x94) = i;
                        }
                    } else {
                        if (bestB < fn_80237774(i)) {
                            bestB = fn_80237774(i);
                            *(u16*)(this_ + 0x94) = i;
                        }
                    }
                }
            }
            if (*(u16*)(this_ + 0x94) <= 3) {
                if (*(s32*)(this_ + 0x25c) != fn_8022F3DC(*(u16*)(this_ + 0x94))) {
                    fn_8032F148(this_, *(s32*)(this_ + 0x198), (u16*)(this_ + 0x29e), &quad, &dist, &who,
                                *(u16*)(this_ + 0x94));
                }
                if (who != *(u16*)(this_ + 0x94)) {
                    if (*(s32*)(this_ + 0x25c) == fn_8022F340(*(u16*)(this_ + 0x94)) || *(s32*)(this_ + 8) < 8 ||
                        (fn_8023DE58(*(u16*)(this_ + 0x94)) >= 8 &&
                         !enemyPlayerInRoom(*(s32*)(this_ + 8), *(u16*)(this_ + 0x94)))) {
                        quad = -1;
                    } else {
                        *(u16*)(this_ + 0x29e) = enemyAngle(-pos->x, -pos->y);
                        quad = -1;
                        dist = lbl_80541EF8;
                    }
                }
            } else {
                *(u16*)(this_ + 0x29e) = enemyAngle(-pos->x, -pos->y);
                quad = -1;
                dist = lbl_80541EF8;
            }
            if (*(s32*)(this_ + 0x230) == 4) {
                *(s32*)(this_ + 0x298) = 300;
            } else {
                *(s32*)(this_ + 0x298) = 100;
            }
        }
    case 6:
        if (*(u16*)(this_ + 0x94) <= 3 && *(s32*)(this_ + 0x230) == 6 && *(s32*)(this_ + 0x238) == 0) {
            if (!fn_8022F514(*(u16*)(this_ + 0x94)) && !fn_8022E438(*(u16*)(this_ + 0x94), *(s32*)(this_ + 0x25c))) {
                fn_8032F148(this_, *(s32*)(this_ + 0x198), (u16*)(this_ + 0x29e), &quad, &dist, &who,
                            *(u16*)(this_ + 0x94));
            }
            *(s32*)(this_ + 0x298) = 100;
            if (who != *(u16*)(this_ + 0x94)) {
                if (*(s32*)(this_ + 0x25c) == fn_8022F3DC(*(u16*)(this_ + 0x94)) || *(s32*)(this_ + 8) < 8 ||
                    (fn_8023DE58(*(u16*)(this_ + 0x94)) >= 8 &&
                     !enemyPlayerInRoom(*(s32*)(this_ + 8), *(u16*)(this_ + 0x94)))) {
                    quad = -1;
                } else {
                    *(u16*)(this_ + 0x29e) = enemyAngle(-pos->x, -pos->y);
                    quad = -1;
                    dist = lbl_80541EF8;
                }
            }
        }
        if (fn_801F6758(pos, *(s32*)(this_ + 4), lbl_80541E9C)) {
            if (*(u16*)(this_ + 0x94) <= 3) {
                if (!enemyPlayerInRoom(*(s32*)(this_ + 4), *(u16*)(this_ + 0x94))) {
                    if (fn_8023DE58(*(u16*)(this_ + 0x94)) < 8) {
                        *(s32*)(this_ + 4) = fn_8023DE58(*(u16*)(this_ + 0x94));
                        s32 q = fn_8023DE58(*(u16*)(this_ + 0x94));
                        char* m = (char*)fn_802D6A9C();
                        f32* box;
                        if (q < 8) box = (f32*)(m + 0xcc);
                        else box = (f32*)(m + 0xdc);
                        pos->x = box[0];
                        pos->y = box[1];
                        vel->x = vel->y = vel->z = lbl_80541E9C;
                        *(s32*)(this_ + 0x238) = 1;
                        *(u16*)(this_ + 0x29c) = 0;
                        *(u16*)(this_ + 0x29e) = 0;
                    } else {
                        *(u8*)(this_ + 0x11c) = 0;
                    }
                }
            } else {
                *(u8*)(this_ + 0x11c) = 0;
            }
        }
        if (*(s32*)(this_ + 0x238) == 0) {
            if (quad >= 0 && *(u16*)(this_ + 0x94) <= 3 &&
                enemyPlayerInRoom(*(s32*)(this_ + 4), *(u16*)(this_ + 0x94))) {
                fn_801F714C(this_ + 0x29c, *(u16*)(this_ + 0x29e), 1, 0x1000);
            }
            f32 range = lbl_80541EFC;
            *(s32*)(this_ + 0x238) = (s32)(range * enemyRandUnit((u32*)(lbl_8053AAF8 + 0xb4))) + 2;
        }
        *(s32*)(this_ + 0x23c) = 10000;
        {
            f32 speed = lbl_80541ECC;
            acc->x = speed * JMath::sincosTable_.sinShort(*(u16*)(this_ + 0x29c));
            acc->y = speed * JMath::sincosTable_.cosShort(*(u16*)(this_ + 0x29c));
        }
        if (acc->x >= lbl_80541E9C) {
            *(s32*)(this_ + 0x98) = 0;
        } else {
            *(s32*)(this_ + 0x98) = 1;
        }
        if (quad >= 0 && *(u16*)(this_ + 0x94) <= 3) {
            u8 mask = fn_801F2740(this_, *(s32*)(this_ + 0x25c));
            s32 found = -1;
            if (mask != 0) {
                for (s32 i = 0; i < 4; i++) {
                    if (mask & (1 << i)) {
                        s32 k = i;
                        if (fn_8022F514(i) == 1) {
                            k = fn_8022F3DC(i);
                        }
                        if (*(u16*)(this_ + 0x94) == k) {
                            if (*(s32*)(this_ + 0x290) == 2 || *(s32*)(this_ + 0x290) == 8) {
                                found = i;
                                break;
                            }
                            if (*(u16*)(this_ + 0x94) == k) {
                                found = i;
                                break;
                            }
                        }
                    }
                }
                if (found >= 0) {
                    if (lbl_8053AAF8[0x7f] == 1) {
                        s32 n = fn_80236228(found);
                        if (n > *(s32*)(this_ + 0x298)) {
                            fn_802362C4(found, -*(s32*)(this_ + 0x298));
                        } else {
                            fn_802362C4(found, -n);
                            *(s32*)(this_ + 0x298) = n;
                        }
                    } else {
                        *(s32*)(this_ + 0x298) = fn_80237774(found);
                        if (*(s32*)(this_ + 0x290) == 2) {
                            if (*(s32*)(this_ + 0x298) >= 4) {
                                *(s32*)(this_ + 0x298) = 4;
                            }
                        } else {
                            if (*(s32*)(this_ + 0x298) >= 2) {
                                *(s32*)(this_ + 0x298) = 2;
                            }
                        }
                    }
                    if (lbl_8053AAF8[0x7f] == 0) {
                        if (*(s32*)(this_ + 0x290) == 2) {
                            fn_80238548(found, 4, this_ + 0xc, 1);
                        } else {
                            fn_80238548(found, 2, this_ + 0xc, 1);
                        }
                    } else {
                        fn_801F2B7C(this_, 0, -1, 1);
                    }
                    hit = 1;
                }
            }
        }
        if (hit != 0 && *(s32*)(this_ + 0x298) != 0) {
            *(s32*)(this_ + 0x244) = 0x32;
            *(s32*)(this_ + 0x230) = 9;
            *(s32*)(this_ + 0x238) = 1;
        } else if (*(s32*)(this_ + 0x240) == 0 || hit != 0) {
            *(s32*)(this_ + 0x230) = 8;
        }
        break;
    case 7: {
        s32 a = *(s32*)(this_ + 0x114);
        if (*(u8*)(this_ + 0x2a6) == 1) {
            a = 1;
        }
        fn_801F2B7C(this_, a, -1, 5);
    }
    case 8:
        if (*(s32*)(this_ + 0x290) == 0xffff) {
            acc->z = acc->z + lbl_80541F00;
        }
        if (fn_801F6758(pos, *(s32*)(this_ + 4), lbl_80541EEC) || landed) {
            *(u8*)(this_ + 0x11c) = 0;
        }
        break;
    case 9:
        if (*(s32*)(this_ + 0x238) == 0) {
            if (enemyPlayerInRoom(*(s32*)(this_ + 4), *(s32*)(this_ + 0x25c)) && fn_8023F264(*(s32*)(this_ + 0x25c)) &&
                !fn_8022DCD8(*(s32*)(this_ + 0x25c)) && !fn_80236B50(*(s32*)(this_ + 0x25c)) &&
                !fn_8022D534(*(s32*)(this_ + 0x25c))) {
                f32 dx = pos->x - ((f32*)fn_8023E724(*(s32*)(this_ + 0x25c)))[0];
                f32 dy = pos->y - ((f32*)fn_8023E724(*(s32*)(this_ + 0x25c)))[1];
                dist = fn_80154378(dx * dx + dy * dy);
                *(u16*)(this_ + 0x29e) = enemyAngle(-dx, -dy);
                who = *(s32*)(this_ + 0x25c);
                quad = ClassifyBamAngleToQuadrant(*(u16*)(this_ + 0x29e));
            } else {
                quad = -1;
            }
            f32 range = lbl_80541EFC;
            *(s32*)(this_ + 0x238) = (s32)(range * enemyRandUnit((u32*)(lbl_8053AAF8 + 0xb4))) + 2;
            if (who != *(s32*)(this_ + 0x25c)) {
                *(u16*)(this_ + 0x29e) = enemyAngle(-pos->x, -pos->y);
                quad = 1;
                dist = lbl_80541EF8;
            }
        }
        if (fn_801F6758(pos, *(s32*)(this_ + 4), lbl_80541E9C)) {
            if (!enemyPlayerInRoom(*(s32*)(this_ + 4), *(s32*)(this_ + 0x25c))) {
                *(s32*)(this_ + 4) = fn_8023DE58(*(s32*)(this_ + 0x25c));
                s32 q = fn_8023DE58(*(s32*)(this_ + 0x25c));
                char* m = (char*)fn_802D6A9C();
                f32* box;
                if (q < 8) box = (f32*)(m + 0xcc);
                else box = (f32*)(m + 0xdc);
                pos->x = box[0];
                pos->y = box[1];
                vel->x = vel->y = vel->z = lbl_80541E9C;
                *(s32*)(this_ + 0x238) = 1;
                *(u16*)(this_ + 0x29c) = 0;
                *(u16*)(this_ + 0x29e) = 0;
            } else if (fn_80236B50(*(s32*)(this_ + 0x25c)) == 1) {
                *(u8*)(this_ + 0x11c) = 0;
            }
        }
        if (quad >= 0) {
            fn_801F714C(this_ + 0x29c, *(u16*)(this_ + 0x29e), 1, 0x1000);
        }
        *(s32*)(this_ + 0x23c) = 10000;
        if (*(s32*)(this_ + 0x244) == 0) {
            f32 speed = lbl_80541ECC;
            acc->x = speed * JMath::sincosTable_.sinShort(*(u16*)(this_ + 0x29c));
            acc->y = speed * JMath::sincosTable_.cosShort(*(u16*)(this_ + 0x29c));
        } else {
            acc->x = lbl_80541E9C;
            acc->y = lbl_80541E9C;
        }
        if (acc->x >= lbl_80541E9C) {
            *(s32*)(this_ + 0x98) = 0;
        } else {
            *(s32*)(this_ + 0x98) = 1;
        }
        if (quad >= 0 && dist <= lbl_80541EEC) {
            if (lbl_8053AAF8[0x7f] == 1) {
                s32 n = *(s32*)(this_ + 0x298);
                if (n < 100) {
                    fn_802362C4(fn_8022F340(*(s32*)(this_ + 0x25c)), n);
                } else {
                    fn_8043D874(lbl_8053AED0, fn_8022F340(*(s32*)(this_ + 0x25c)), n, 0);
                }
            } else {
                fn_80236554(*(s32*)(this_ + 0x25c), *(s32*)(this_ + 0x298), 0);
                fn_80230EB8(*(s32*)(this_ + 0x25c), 9);
            }
            hit = 1;
        }
        if (hit != 0) {
            *(s32*)(this_ + 0x230) = 10;
            *(s32*)(this_ + 0x248) = 0x1e;
        }
        break;
    case 10:
        vel->x = vel->y = vel->z = lbl_80541E9C;
        pos->z = lbl_80541E9C;
        if (fn_8023F264(*(s32*)(this_ + 0x25c))) {
            pos->x = ((f32*)fn_8023E724(*(s32*)(this_ + 0x25c)))[0];
            pos->y = ((f32*)fn_8023E724(*(s32*)(this_ + 0x25c)))[1] - lbl_80541F08;
        }
        if (*(s32*)(this_ + 0x248) == 0) {
            detach__5ActorFv(this_);
        }
        break;
    case 11:
        if (*(s32*)(this_ + 0x23c) <= 0) {
            *acc = *(JGeometry::TVec3<f32>*)(this_ + 0x2c4);
            *(s32*)(this_ + 0x230) = 8;
        }
        break;
    }

    if (*(s32*)(this_ + 0x234) == 0 && *(s32*)(this_ + 0x258) == 0) {
        *(s32*)(this_ + 0x234) = 8;
        if (*(s32*)(this_ + 0x230) != 0) {
            *(s32*)(this_ + 0x234) = 4;
        }
        *(s32*)(this_ + 0x254) += 1;
        *(s32*)(this_ + 0x254) &= 3;
        fn_803319B8(this_);
    }
    if (*(s32*)(this_ + 0x230) != 0 && *(s32*)(this_ + 0x230) != 1 && *(s32*)(this_ + 0x24c) == 0) {
        fn_801F0E34(this_, 0x40001, 0);
        u8 ok = 0;
        if (*(u8*)(this_ + 0xc4) == 0) {
            ok = 1;
        } else {
            s32 k = *(s32*)(this_ + 0xc8);
            if (fn_8022F514(*(s32*)(this_ + 0xc8)) == 1) {
                k = fn_8022F3DC(*(s32*)(this_ + 0xc8));
            }
            if (!fn_8022D75C(k)) {
                ok = 1;
            } else if (fn_8022CAF8(*(s32*)(this_ + 0xc8)) == 4 && fn_8022F478(*(s32*)(this_ + 0xc8)) == 1) {
                ok = 1;
            }
        }
        if (ok == 1) {
            if (*(s32*)(this_ + 0x290) == 2 || *(u8*)(this_ + 0x2a1) == 1) {
                fn_8013CC50(*(s32*)(this_ + 4), this_ + 0xc, lbl_80541EBC, 0xd2, 0, 0, 0, 0, 1);
            } else {
                fn_8013CC50(*(s32*)(this_ + 4), this_ + 0xc, lbl_80541EBC, 0x348, 0, 0, 0, 0, 1);
            }
        }
        *(s32*)(this_ + 0x24c) = 0x1e;
    }
    if (*(s32*)(this_ + 0x234) > 0) *(s32*)(this_ + 0x234) -= 1;
    if (*(s32*)(this_ + 0x238) > 0) *(s32*)(this_ + 0x238) -= 1;
    if (*(s32*)(this_ + 0x23c) > 0) *(s32*)(this_ + 0x23c) -= 1;
    if (*(s32*)(this_ + 0x240) > 0) *(s32*)(this_ + 0x240) -= 1;
    if (*(s32*)(this_ + 0x244) > 0) *(s32*)(this_ + 0x244) -= 1;
    if (*(s32*)(this_ + 0x248) > 0) *(s32*)(this_ + 0x248) -= 1;
    if (*(s32*)(this_ + 0x24c) > 0) *(s32*)(this_ + 0x24c) -= 1;
    if (*(s32*)(this_ + 0x250) > 0) *(s32*)(this_ + 0x250) -= 1;
}

extern "C" u8* fn_8020D58C();
extern "C" u8 fn_8020D6AC(void*, int, void*, int, int);
extern "C" u16 fn_80226850(void*, int);
extern "C" u16 fn_8022461C(void*, int);
extern const f32 lbl_80541F0C;
extern "C" BOOL fn_80331664(char* self, int room, f32* pos) {
    int owner = *(int*)(self+0x198);
    u8* slots = fn_8020D58C();
    if (fn_8020D6AC(slots + slots[1]*0x784 + 4, room, pos, owner, 0) == 1) return 1;
    if (fn_801F6758(pos, room, lbl_80541F0C)) return 1;
    int tile = fn_80226850(pos, room);
    if (tile == 0x19c || tile == 0x19d) return 1;
    int kind = fn_8022461C(pos, room);
    if (kind == 0x20 && *(f32*)(self+0x14) > lbl_80541EFC) return 0;
    if (((u32)(kind-0x10) <= 6 || kind == 0x17) && *(f32*)(self+0x14) > lbl_80541EFC) {
        *(int*)(self+0x270) = 300;
        return 0;
    }
    if (kind == 0) {
        *(f32*)(self+0x2b4) = lbl_80541E9C;
        return 0;
    }
    u8 result = 0;
    if (kind == 3 && tile != 0xc) {
        result = 0;
    } else if (kind != 0x27 && kind != 2 && kind != 0x39 &&
        (kind != 0x28 || (int)pos[1] % 16 <= 4) &&
        (kind != 0x29 || (int)pos[1] % 16 >= 12) &&
        (kind != 0x2c || (int)pos[1] % 16 <= 4) &&
        (kind != 0x2d || (int)pos[1] % 16 >= 12) &&
        (kind != 0x2a || (int)pos[0] % 16 <= 4) &&
        (kind != 0x2b || (int)pos[0] % 16 >= 12) &&
        (kind != 0x2e || (int)pos[0] % 16 <= 4) &&
        (kind != 0x2f || (int)pos[0] % 16 >= 12)) {
        result = 1;
    }
    if (*(int*)(self+0x270) > 0) {
        if (result == 1) --*(int*)(self+0x270);
        return 0;
    }
    return result;
}

extern "C" void fn_803319B8(char* this_) {
    extern unsigned char* lbl_8053AAF8;
    extern int fn_801F0E34(void* this_, unsigned int id, int c);
    extern float lbl_80541EFC;
    extern const float lbl_80541EBC;
    int table[4] = {0, 1, 0, 1};
    *(int*)(this_ + 0x264) = table[*(int*)(this_ + 0x254)] + ((*(int*)(this_ + 0x98) & 1) << 1);
    if (*(int*)(this_ + 0x230) == 9) {
        if (lbl_8053AAF8[0x7f] == 1) {
            *(int*)(this_ + 0x264) += 4;
        } else {
            *(int*)(this_ + 0x264) += 8;
        }
    } else if (*(unsigned char*)(this_ + 0x2a3) == 1 && *(unsigned char*)(this_ + 0x2a8) == 0 &&
               (*(float*)(this_ + 0x14) > lbl_80541EFC || *(int*)(this_ + 0x230) == 1)) {
        if (*(int*)(this_ + 0x254) == 0) {
            if (*(int*)(this_ + 0x98) & 1) {
                *(int*)(this_ + 0x264) = 0xd;
            } else {
                *(int*)(this_ + 0x264) = 0xc;
            }
            fn_801F0E34(this_, 0x40001, 0);
        }
        if ((*(int*)(this_ + 0x254) & 1) == 0) {
            if (*(unsigned char*)(this_ + 0x2a1) == 0) {
                fn_8013CC50(*(int*)(this_ + 4), this_ + 0xc, lbl_80541EBC, 0x348, 0, 0, 0, 0, 1);
            } else {
                fn_8013CC50(*(int*)(this_ + 4), this_ + 0xc, lbl_80541EBC, 0xd2, 0, 0, 0, 0, 1);
            }
        }
    }
}

extern "C" void fn_80331B40(char* this_) {
    if (*(unsigned char*)(this_ + 0x2a3) == 1) {
        if (*(int*)(this_ + 0x230) == 1) {
            void* h = *(void**)(this_ + 0x2fc);
            if (h == 0) {
                *(int*)(this_ + 0x2fc) = fn_8013CC50(*(int*)(this_ + 4), this_ + 0xc, lbl_80541EBC, 0x116, 0, 3, 0, 0, 1);
            } else {
                fn_8013CB44(h, this_ + 0xc, 0, 3, 1);
            }
        } else {
            void* h = *(void**)(this_ + 0x2fc);
            if (h != 0) {
                *(unsigned int*)((char*)h + 0xf4) |= 1;
                *(int*)((char*)h + 0x24) = 1;
                *(int*)(this_ + 0x2fc) = 0;
            }
            h = *(void**)(this_ + 0x300);
            if (h != 0) {
                *(unsigned int*)((char*)h + 0xf4) |= 1;
                *(int*)((char*)h + 0x24) = 1;
                *(int*)(this_ + 0x300) = 0;
            }
        }
    }
}

extern "C" void fn_80331C24(char* this_) {
    extern unsigned short fn_8022461C(void* a, int b);
    extern int fn_801F0E34(void* this_, unsigned int id, int c);
    extern float lbl_80541EE8;
    if (*(int*)(this_ + 0x290) == 0 || *(int*)(this_ + 0x290) == 6) {
        int code = fn_8022461C(this_ + 0xc, *(int*)(this_ + 4));
        if (code == 0x39 &&
            ((*(int*)(this_ + 0x230) == 0 && *(int*)(this_ + 0x258) == 0) || *(int*)(this_ + 0x230) == 1) &&
            *(float*)(this_ + 0x14) < lbl_80541EE8) {
            fn_801F0E34(this_, 0x4007f, 0);
            void* h = *(void**)(this_ + 0x2f8);
            if (h == 0) {
                *(int*)(this_ + 0x2f8) = fn_8013CC50(*(int*)(this_ + 4), this_ + 0xc, lbl_80541EBC, 0x4d2, 0, 3, 0, 0, 1);
            } else {
                fn_8013CB44(h, this_ + 0xc, 0, 3, 1);
            }
        } else {
            void* h = *(void**)(this_ + 0x2f8);
            if (h != 0) {
                *(unsigned int*)((char*)h + 0xf4) |= 1;
                *(int*)((char*)h + 0x24) = 1;
                *(int*)(this_ + 0x2f8) = 0;
            }
        }
    }
}

extern "C" void fn_80331D38(char* this_) {
    extern unsigned char fn_8023F264(int idx);
    extern unsigned char fn_80239C00(int idx, void* box, int a2);
    extern unsigned char fn_8022F9E4(int idx, int a0, unsigned char a1, unsigned char a2);
    extern float lbl_80541EFC;
    float limit = lbl_80541EFC;
    float cur = *(float*)(this_ + 0x14);
    if (cur < limit && *(int*)(this_ + 0x268) > 0) {
        float box[4];
        int i = 0;
        box[0] = *(float*)(this_ + 0x60);
        box[1] = *(float*)(this_ + 0x64);
        box[2] = *(float*)(this_ + 0x68);
        box[3] = *(float*)(this_ + 0x6c);
        box[0] += *(float*)(this_ + 0xc);
        box[1] += *(float*)(this_ + 0x10);
        box[2] += *(float*)(this_ + 0xc);
        box[3] += *(float*)(this_ + 0x10);
        do {
            if (fn_8023F264(i) && fn_80239C00(i, box, *(int*)(this_ + 4)) &&
                fn_8022F9E4(i, *(int*)(this_ + 0x198), 1, 0)) {
                float zero = lbl_80541E9C;
                *(float*)(this_ + 0x14) = zero;
                *(int*)(this_ + 0x258) = 0;
                *(int*)(this_ + 0x238) = 0;
                *(int*)(this_ + 0x240) = 0;
                *(float*)(this_ + 0x2b8) = zero;
                *(float*)(this_ + 0x2bc) = zero;
                *(float*)(this_ + 0x2c0) = zero;
                *(float*)(this_ + 0x3c) = zero;
                *(float*)(this_ + 0x40) = zero;
                *(float*)(this_ + 0x44) = zero;
                *(int*)(this_ + 0x25c) = *(int*)(this_ + 0xc8);
                *(int*)(this_ + 0xb8) = 2;
                *(int*)(this_ + 0x230) = 3;
                return;
            }
            i++;
        } while (i < 4);
    }
}

static inline f32 warpSqrt80331(const f32 x) {
    if (x <= 0.0f) return x;
    f32 y = (f32)__frsqrte(x);
    y = 0.5f * y * (3.0f - x * (y * y));
    return x * y;
}

extern "C" void fn_80331E6C(char* this_) {
    u8* self = (u8*)this_;

    if (*(u8*)(self + 0x2a4) == 1) {

        int r27 = -1;
        int r26 = -1;
        if (*(s32*)(self + 0x230) == 3) {
            goto end;
        }
        s32 n = *(s32*)((char*)fn_801F856C() + 0x1008);
        s32 i = 0;
        s32 off = 0;
        for (; i < n; off += 4, i++) {
            char* o = *(char**)((char*)fn_801F856C() + off + 8);
            if (o == 0) continue;
            u32 id = *(s32*)(o + 0x1a0);
            if (id != 'WARP' && id != 'CIRC') continue;
            {
                if (*(s32*)(self + 4) != *(s32*)(o + 4)) continue;
                {
                    f32 dx = *(f32*)(o + 0xc) - *(f32*)(self + 0xc);
                    f32 dy = *(f32*)(o + 0x10) - *(f32*)(self + 0x10);
                    f32 sx = dx * dx;
                    f32 sy = dy * dy;
                    f32 sq = warpSqrt80331(sx + sy);
                    if (!(sq < lbl_80541F10)) continue;
                }
            }
            if (*(s32*)(o + 0x1a0) == 'WARP') {
                if (((ItemBase*)o)->v13() != 0) {
                    if ((u8)((int (*)(void*))(*(void***)o)[13])(o) != 1) continue;
                }
                r27 = *(s32*)(o + 0x198);
                break;
            }
            if (*(u8*)(o + 0x262) == 1) {
                r26 = *(s32*)(o + 0x198);
                break;
            }
        }
        if (r27 < 0 && r26 < 0) goto end;
        char* o;
        JGeometry::TVec3<f32> pos;
        s32 room = 0;
        s32 kind = 0;
        pos.zero();
        if (r27 >= 0) {
            o = (char*)fn_801F666C(fn_801F856C(), r27);
            if (o == 0) goto end;
            pos = *(JGeometry::TVec3<f32>*)(o + 0x238);
            room = *(s32*)(self + 4);
            if (((RoomMgr131DF*)fn_802D6A9C())->flag(room) == 0) {
                pos.z = *(f32*)(self + 0x14);
            }
            {
                s32 v = (*(s32*)(o + 0x90) >> 24) & 7;
                s32 next = v + 7;
                if (v == 0) next = v;
                room = next;
            }
            kind = *(s32*)(o + 0x90) & 0x7f;
        } else if (r26 > 0) {
            o = (char*)fn_801F666C(fn_801F856C(), r26);
            if (o == 0) goto end;
            pos = *(JGeometry::TVec3<f32>*)(o + 0x268);
            room = *(s32*)(self + 4);
            if (((RoomMgr131DF*)fn_802D6A9C())->flag(room) == 0) {
                pos.z = *(f32*)(self + 0x14);
            }
            {
                s32 v = (*(s32*)(o + 0x90) >> 24) & 7;
                s32 next = v + 7;
                if (v == 0) next = v;
                room = next;
            }
            kind = 6;
        }

        if (kind == 6 || kind == 0x14 || kind == 4 || kind == 0x20 || kind == 0x24) {
            if (*(f32*)(self + 0x14) >= lbl_80541EFC) goto end;
            goto warp;
        }
        if (kind == 0 || kind == 3 || kind == 0x15 || kind == 0x23) {
            if (*(f32*)(self + 0x40) >= lbl_80541E9C) goto end;
        }
        if (kind == 1 || kind == 2) {
            if (*(f32*)(self + 0x40) <= lbl_80541E9C) goto end;
        }
        if (kind == 0x17) {
            if (*(f32*)(self + 0x3c) <= lbl_80541E9C) goto end;
        }
        if (kind == 0x18) {
            if (*(f32*)(self + 0x3c) >= lbl_80541E9C) goto end;
        }

warp:
        *(JGeometry::TVec3<f32>*)(self + 0xc) = pos;
        *(s32*)(self + 4) = room;
        *(s32*)(self + 0x284) = 0x14;
        *(JGeometry::TVec3<f32>*)(self + 0x2e8) = pos;
        *(JGeometry::TVec3<f32>*)(self + 0x2d0) = pos;
        *(u8*)(self + 0x2a4) = 0;
        *(u8*)(self + 0x2a5) = 0;
        f32 mag = PSVECMag((Vec*)(self + 0x2b8));
        if (mag < lbl_80541EBC) {
            mag = lbl_80541EBC;
        } else if (mag > lbl_80541ECC) {
            mag = lbl_80541ECC;
        }
        f32 halfMag = mag * lbl_80541EE4;
        if (kind != 6 && kind != 0x14) {
            *(f32*)(self + 0x44) = lbl_80541E9C;
            *(f32*)(self + 0x40) = lbl_80541E9C;
            *(f32*)(self + 0x3c) = lbl_80541E9C;
            *(f32*)(self + 0x2c0) = lbl_80541E9C;
            *(f32*)(self + 0x2bc) = lbl_80541E9C;
            *(f32*)(self + 0x2b8) = lbl_80541E9C;
        }
        *(s32*)(self + 0x238) = 0x14;
        *(s32*)(self + 0x258) = 0;
        switch (kind) {
        case 0:
        case 3:
            *(f32*)(self + 0x40) = -halfMag;
            *(f32*)(self + 0x2bc) = -mag;
            break;
        case 1:
        case 2:
            *(f32*)(self + 0x40) = halfMag;
            *(f32*)(self + 0x2bc) = mag;
            break;
        case 0x17:
            *(f32*)(self + 0x3c) = halfMag;
            *(f32*)(self + 0x2b8) = mag;
            break;
        case 0x18:
            *(f32*)(self + 0x3c) = -halfMag;
            *(f32*)(self + 0x2b8) = -mag;
            break;
        }
        if (*(s32*)(self + 0x23c) > 0) {
            *(s32*)(self + 0x23c) = 0x14;
        }
        goto end;
    }

    *(s32*)(self + 0x284) -= 1;
    if (*(s32*)(self + 0x284) > 0) goto end;
    {
        f32 dx = *(f32*)(self + 0x2e8) - *(f32*)(self + 0xc);
        f32 dy = *(f32*)(self + 0x2ec) - *(f32*)(self + 0x10);
        f32 sx = dx * dx;
        f32 sy = dy * dy;
        f32 sq = warpSqrt80331(sx + sy);
        if (!(sq > lbl_80541F10)) goto end;
    }

    *(u8*)(self + 0x2a4) = 1;
end:
    ;
}

extern "C" unsigned char fn_801F2618(char* a, float* out, unsigned int c);
extern "C" int fn_801F11B4(char* a);
extern "C" void* fn_802D6A9C(void);
#pragma opt_propagation off
extern "C" unsigned char fn_80332378(char* this_) {
    unsigned char r;
    char* p = this_;
    float v[3];
    v[0] = v[1] = v[2] = lbl_80541E9C;
    r = fn_801F2618(this_, v, 0);
    if (r == 1) {
        fn_801F11B4(p);
        int id = *(int*)(p + 4);
        if (*(unsigned char*)((int)fn_802D6A9C() + 0x10000 + id + 0x31df) == 1) {
            float vy = v[1];
            if (vy < lbl_80541E9C) {
                *(float*)(p + 0x2bc) = lbl_80541E9C;
            }
        }
    } else {
        int n = *(int*)(p + 0x270);
        if (n > 0) {
            if (n != *(int*)(p + 0x274)) {
                *(int*)(p + 0x274) = n;
                *(int*)(p + 0x278) = 5;
            } else {
                *(int*)(p + 0x278) = *(int*)(p + 0x278) - 1;
                if (*(int*)(p + 0x278) <= 0) {
                    *(int*)(p + 0x270) = 0;
                    *(int*)(p + 0x274) = 0;
                }
            }
        }
        int id = *(int*)(p + 4);
        if (*(unsigned char*)((int)fn_802D6A9C() + 0x10000 + id + 0x31df) == 1 && *(unsigned char*)(p + 0x2a9) == 1 &&
            lbl_80541E9C == *(float*)(p + 0x2b4)) {
            *(float*)(p + 0x40) = lbl_80541E9C;
            *(float*)(p + 0x2bc) = lbl_80541E9C;
        }
    }
    return r;
}
#pragma opt_propagation reset
extern "C" void fn_803324A8(char* this_) {
    extern unsigned char* lbl_8053AAF8;
    extern const float lbl_80541EBC;
    extern const float lbl_80541ED0;
    extern float lbl_80541ED8;
    extern float lbl_80541EE0;
    extern float lbl_80541EE8;
    extern float lbl_80541EFC;
    extern const float lbl_80541F14;
    extern const float lbl_80541F18;
    extern float lbl_80541F1C;
    extern float lbl_80541F20;
    extern const float lbl_80541F24;
    extern int fn_801EEC98(char* a, void* b, void* c, int* d, float* e, int f, int g, int h);
    extern void fn_801F0E34(char* a, u32 b, u32 c);
    extern s32 fn_8013CC50(u32 id, void* p, f32 f, u32 a, u32 b, u32 c, u32 d, u32 e, u32 g);
    extern unsigned char* fn_802D6A9C(void);
    extern float sincosTable___5JMath[];

    float b = 0.0f;
    int a = -1;
    u16 ang = 0;

    if (*(s32*)(this_ + 0x290) == 6 && *(s32*)(this_ + 0x230) == 0 && *(f32*)(this_ + 0x14) < lbl_80541EFC &&
        *(s32*)(this_ + 0x284) <= 0) {
        fn_801EEC98(this_, *(void**)(this_ + 0x198), 0, &a, &b, 0, 0, 0);
        if (b < lbl_80541ED8 && a >= 0) {
            if (*(u8*)(this_ + 0x2a2) == 1) {
                *(s32*)(this_ + 0x240) = (s32)(enemyRandUnit((u32*)(lbl_8053AAF8 + 0xb4)) * lbl_80541F14) + 0xc8;
            } else {
                *(s32*)(this_ + 0x240) = (s32)(enemyRandUnit((u32*)(lbl_8053AAF8 + 0xb4)) * lbl_80541F18) + 0x64;
            }
            if (*(u8*)(this_ + 0x2a1) == 0) {
                fn_8013CC50(*(u32*)(this_ + 4), this_ + 0xc, lbl_80541EBC, 0x348, 0, 0, 0, 0, 1);
            } else {
                fn_8013CC50(*(u32*)(this_ + 4), this_ + 0xc, lbl_80541EBC, 0xd2, 0, 0, 0, 0, 1);
            }
            fn_801F0E34(this_, 0x40001, 0);
            *(s32*)(this_ + 0x238) = 0;
            *(s32*)(this_ + 0x258) = 0;
            *(f32*)(this_ + 0x14) = lbl_80541E9C;
            *(f32*)(this_ + 0x44) = lbl_80541E9C;
            *(JGeometry::TVec3<f32>*)(this_ + 0x2dc) = *(JGeometry::TVec3<f32>*)(this_ + 0xc);
            *(s32*)(this_ + 0x294) = *(s32*)(this_ + 4);
            *(s32*)(this_ + 0x230) = 1;
        } else {
            *(s32*)(this_ + 0x280) = 0;
        }
    }

    if (*(s32*)(this_ + 0x290) == 6 && *(s32*)(this_ + 0x230) == 1) {
        *(s32*)(this_ + 0x280) += 1;
        if (*(s32*)(this_ + 0x240) % 4 == 0) {
            if (*(s32*)(this_ + 0x290) == 6) {
                f32 dx2;
                f32 dy2;
                f32 dx = *(f32*)(this_ + 0xc) - *(f32*)(this_ + 0x2dc);
                f32 dy = *(f32*)(this_ + 0x10) - *(f32*)(this_ + 0x2e0);
                dx2 = dx * dx;
                dy2 = dy * dy;
                f32 dist = dx2 + dy2;
                *(s32*)(this_ + 0x294) = *(s32*)(this_ + 4);
                *(JGeometry::TVec3<f32>*)(this_ + 0x2dc) = *(JGeometry::TVec3<f32>*)(this_ + 0xc);
                if (*(s32*)(this_ + 0x294) != *(s32*)(this_ + 4) || !(dist < lbl_80541F1C)) {
                    *(s32*)(this_ + 0x280) = 0;
                    return;
                }
            }
        }
        if ((*(u8*)(this_ + 0x2a3) == 1 && *(s32*)(this_ + 0x280) >= 10) || (*(u8*)(this_ + 0x2a3) == 0 && *(s32*)(this_ + 0x280) >= 45)) {
    fn_801EEC98(this_, *(void**)(this_ + 0x198), &ang, &a, &b, 0, 0, 0);
    if (a >= 0 && ((*(u8*)(this_ + 0x2a3) == 0 && b < lbl_80541EE0) ||
                   (*(u8*)(this_ + 0x2a3) == 1 && b < lbl_80541F20))) {
        *(s32*)(this_ + 0x238) = 0x32;
        if (*(u8*)(this_ + 0x2a2) == 1) {
            *(s32*)(this_ + 0x240) = (s32)(enemyRandUnit((u32*)(lbl_8053AAF8 + 0xb4)) * lbl_80541F14) + 0xc8;
        } else {
            *(s32*)(this_ + 0x240) = (s32)(enemyRandUnit((u32*)(lbl_8053AAF8 + 0xb4)) * lbl_80541F18) + 0x64;
        }
        if (*(u8*)(this_ + 0x2a1) == 0) {
            fn_8013CC50(*(u32*)(this_ + 4), this_ + 0xc, lbl_80541EBC, 0x348, 0, 0, 0, 0, 1);
        } else {
            fn_8013CC50(*(u32*)(this_ + 4), this_ + 0xc, lbl_80541EBC, 0xd2, 0, 0, 0, 0, 1);
        }
        fn_801F0E34(this_, 0x40001, 0);

        f32 f31 = lbl_80541ED0;
        if (*(u8*)(this_ + 0x2a3) == 1) {
            f31 = lbl_80541EE8;
        }
        s32 room = *(s32*)(this_ + 4);
        if (((RoomMgr131DF*)fn_802D6A9C())->flag(room) == 0 || *(f32*)(this_ + 0x2b4) == 0.0f) {
            f32 k = lbl_80541EBC;
            f32 scale = lbl_80541ED0;
            f32 spread = lbl_80541F24;
            ang = (u16)(ang + (s32)(spread * (scale * enemyRandUnit((u32*)(lbl_8053AAF8 + 0xb4)) - k)));
            *(f32*)(this_ + 0x2b8) = f31 * JMath::sincosTable_.sinShort(ang);
            *(f32*)(this_ + 0x2bc) = f31 * JMath::sincosTable_.cosShort(ang);        } else {
            *(f32*)(this_ + 0x2b8) = f31 * JMath::sincosTable_.sinShort(ang);

        }
    }
    *(s32*)(this_ + 0x280) = 0;
    }
    }
}

extern "C" s32 fn_801F3D94(char* self, s32 n);
extern "C" s32 fn_801F82CC(void* mgr, char* a, u8 c, f32 f);
extern "C" void fn_801F3128(char* a, f32* out);
extern "C" u8 fn_801F37AC(char* a, u32 x, void* p, u32 d, u32 buf, u32 i);
extern "C" u32 fn_801F2DB4(char* a, u32 b, u32 c, void* buf);
extern "C" u8 fn_801F2FAC(char* a);
extern "C" void fn_801F0E34(char* a, u32 code, u32 z);
extern "C" s32 fn_801A4D1C(s32 h, void* p, void* q);
extern "C" s32 fn_801A6108(s32 h, void* p, void* q);
extern "C" s32 fn_801A4F5C(s32 h, void* p, void* q);
extern "C" s32 fn_801A46FC(s32 h, void* p, void* q);
extern float lbl_80541F28;

extern "C" void fn_80332A60(char* this_) {
    extern unsigned char* lbl_8053AAF8;
    extern const f32 lbl_80541ED0;
    extern float lbl_80541F14, lbl_80541F18, lbl_80541EE8;
    s32 kind;
    char* p=this_;
    u8 hit;
    char* a;
    s32 idx;
    JGeometry::TVec2<f32> offset;
    JGeometry::TBox2<f32> box;
    if (fn_801F3D94(p,1)==0 && *(s32*)(p+0x284)<=0 && *(u8*)(p+0xc4)==0) {
    *(u32*)(p+0xb0)=0x41302;
    if (*(s32*)(p+0x268)>0) {
        kind=0;
        hit=0;
        box.i.x=*(f32*)(p+0x60);
        box.i.y=*(f32*)(p+0x64);
        box.f.x=*(f32*)(p+0x68);
        box.f.y=*(f32*)(p+0x6c);
        offset.x=*(f32*)(p+0xc);
        offset.y=*(f32*)(p+0x10);
        box.addPos(offset);

        idx=fn_801F82CC(fn_801F856C(),p,*(u8*)(p+0x195),lbl_80541F28);
        u8 result;
        if(idx>=0 && idx!=*(s32*)(p+0x198)) {
            a=(char*)fn_801F666C(fn_801F856C(),idx);
            result=0;
            if(a!=0) goto flameTarget;
            goto resultCheck;
flameTarget:
            {
                if(*(u32*)(a+0x1a0)=='FLME') result=1;
                if(result) {
                    JGeometry::TVec3<f32> v;
                    v.zero();
                    fn_801F3128(a,&v.x);
                    v -= *(JGeometry::TVec3<f32>*)(a+0x3c);
                    hit=fn_801F37AC(p,*(u32*)(a+0x118),&v,0,*(u32*)(a+0x168),*(u32*)(a+0x110));
                    if(hit) *(u8*)(a+0x164)=1;
                }
            }
        }
        result=hit;
resultCheck:
        if((u8)result) kind=2;
        else if ((u8)fn_801F2DB4(p,'NULL','FLME',0) || fn_801F2FAC(p) ||
                 fn_801A4D1C(*(s32*)(p+0x198),&box,&offset)!=0 ||
                 fn_801A6108(*(s32*)(p+0x198),&box,&offset)!=0 ||
                 fn_801A4F5C(*(s32*)(p+0x198),&box,&offset)!=0 ||
                 fn_801A46FC(*(s32*)(p+0x198),&box,&offset)!=0) kind=1;
        if(kind>0) {
            if(*(u8*)(p+0x2a2)==1)
                *(s32*)(p+0x240)=(s32)(200.0f*enemyRandUnit((u32*)(lbl_8053AAF8+0xb4)))+200;
            else
                *(s32*)(p+0x240)=(s32)(100.0f*enemyRandUnit((u32*)(lbl_8053AAF8+0xb4)))+100;
            if(*(s32*)((char*)fn_802D6A9C()+4)!=1 || *(s32*)((char*)fn_802D6A9C()+8)!=2)
                *(s32*)(p+0x268)-=1;
            if(*(u8*)(p+0x2a1)==0)
                fn_8013CC50(*(s32*)(p+4),p+0xc,lbl_80541EBC,0x348,0,0,0,0,1);
            else
                fn_8013CC50(*(s32*)(p+4),p+0xc,lbl_80541EBC,0xd2,0,0,0,0,1);
            fn_801F0E34(p,0x40001,0);
            if(*(s32*)(p+0x268)==0)
                *(s32*)(p+0x240)=(s32)(200.0f*enemyRandUnit((u32*)(lbl_8053AAF8+0xb4)))+200;
            if(kind==1 || *(s32*)(p+0x268)==0) {
                *(s32*)(p+0x238)=0;
                *(s32*)(p+0x258)=0;
                *(f32*)(p+0x14)=0.0f;
                *(f32*)(p+0x44)=0.0f;
                if(((JGeometry::TVec3<f32>*)(p+0x3c))->length()>4.0f) {
                    ((JGeometry::TVec3<f32>*)(p+0x3c))->normalize();
                    ((JGeometry::TVec3<f32>*)(p+0x3c))->scale(4.0f);
                }
            } else {
                *(s32*)(p+0x238)=*(s32*)(p+0x240);
                *(s32*)(p+0x258)=0;
                *(f32*)(p+0x14)=0.0f;
                *(f32*)(p+0x44)=0.0f;
                *(JGeometry::TVec3<f32>*)(p+0x2b8)=*(JGeometry::TVec3<f32>*)(p+0x3c);
                ((JGeometry::TVec3<f32>*)(p+0x2b8))->normalize();
                f32 speed=lbl_80541ED0;
                if(*(u8*)(p+0x2a3)==1) speed=lbl_80541EE8;
                ((JGeometry::TVec3<f32>*)(p+0x2b8))->scale(speed);
            }
            *(s32*)(p+0x230)=1;
        }
    }
    *(u32*)(p+0xb0)=0x1000;
    }
}

#pragma opt_propagation off
extern "C" void fn_80333078(char* this_) {
    int h;
    int idx = -1;
    if (*(int*)(this_ + 0x16c) != -1) {
        for (;;) {
            h = fn_801F78F4(fn_801F856C(), 0x4e495741, idx);
            idx = h;
            if (h < 0) break;
            char* obj = (char*)fn_801F666C(fn_801F856C(), h);
            if (obj == 0) continue;
            if (*(int*)(obj + 0x198) == *(int*)(this_ + 0x198)) continue;
            if (*(int*)(obj + 0x16c) != *(int*)(this_ + 0x16c)) continue;
            float margin = lbl_80541EEC;
            void* pos = obj + 0xc;
            int room = *(int*)(obj + 4);
            unsigned char result = fn_801F6758(pos, room, margin);
            if (result && *(unsigned char*)(obj + 0xc4) != 1) continue;
            *(unsigned char*)(this_ + 0x11c) = 0;
            break;
        }
    }
}
#pragma opt_propagation reset
extern "C" void fn_80333148(char* this_) {
    extern unsigned char* lbl_8053AAF8;
    extern char* fn_802D6A9C(void);
    extern int fn_80138A30(unsigned char* a);
    extern int fn_801EEC98(char* a, void* h, u16* p5, int p6, int p7, s32* p8, int p9, int p10);
    extern void fn_8023061C(int a, int b);
    extern unsigned char fn_8022F9E4(s32 idx, s32 a0, s32 a1, s32 a2);

    struct VT14 {
        virtual void s00();
        virtual void s01();
        virtual void s02();
        virtual void s03();
        virtual void s04();
        virtual void s05();
        virtual void s06();
        virtual void s07();
        virtual void s08();
        virtual void s09();
        virtual void s10();
        virtual u8 s11();
        virtual void s12();
        virtual void s13();
    };

    s32 local_18;
    volatile u16 local_8 = 0;
    char* obj = this_;

    *(float*)(this_ + 0x60) = -7.0f;
    *(float*)(this_ + 0x64) = -7.0f;
    *(float*)(this_ + 0x68) = 7.0f;
    *(float*)(this_ + 0x6c) = 7.0f;
    *(float*)(this_ + 0x80) = -7.0f;
    *(float*)(this_ + 0x84) = -7.0f;
    *(float*)(this_ + 0x88) = 7.0f;
    *(float*)(this_ + 0x8c) = 7.0f;
    *(s32*)(this_ + 0x254) = 0;
    *(s32*)(this_ + 0x258) = 0;
    *(s32*)(this_ + 0x25c) = 0;
    *(s32*)(this_ + 0x260) = 0;
    *(s32*)(this_ + 0x234) = 0;
    *(s32*)(this_ + 0x238) = 0;
    *(s32*)(this_ + 0x23c) = 0;
    *(s32*)(this_ + 0x240) = 0;
    *(s32*)(this_ + 0x244) = 0;
    *(s32*)(this_ + 0x248) = 0;
    *(s32*)(this_ + 0x24c) = 0;
    *(s32*)(this_ + 0x250) = 0;
    *(u16*)(this_ + 0x94) = (*(u32*)(this_ + 0x90) >> 4) & 0xf;
    *(s32*)(this_ + 0x25c) = (*(u32*)(this_ + 0x90) >> 8) & 3;
    this_[0x2a1] = (*(u32*)(this_ + 0x90) >> 12) & 1;
    this_[0x2a2] = (*(u32*)(this_ + 0x90) >> 13) & 1;
    this_[0x2a3] = (*(u32*)(this_ + 0x90) >> 15) & 1;
    this_[0x2a7] = (*(u32*)(this_ + 0x90) >> 14) & 1;
    this_[0x2a8] = 0;
    if (((VT14*)this_)->s11() == 1) {
        obj[0x2a7] = 0;
    }
    obj[0x2a4] = 1;
    obj[0x2a5] = 1;
    *(s32*)(obj + 0x290) = *(u32*)(obj + 0x90) & 0xf;
    *(float*)(obj + 0x2d0) = *(float*)(obj + 0xc);
    *(float*)(obj + 0x2d4) = *(float*)(obj + 0x10);
    *(float*)(obj + 0x2d8) = *(float*)(obj + 0x14);
    *(s32*)(obj + 0x108) = 1000;
    *(s32*)(obj + 0x264) = 0;
    *(s32*)(obj + 0x26c) = 0;
    {
    unsigned char* rng = lbl_8053AAF8;
    *(u32*)(rng + 0xb4) = *(u32*)(rng + 0xb4) * 0x19660d + 0x3c6ef35f;
    {
        u32 a = (*(u32*)(rng + 0xb4) >> 9) | 0x3f800000;
        *(s16*)(obj + 0x29c) = 65536.0f * (*(float*)&a - 1.0f);
    }
    }
    *(s16*)(obj + 0x29e) = 0;
    *(u8*)(obj + 0x288) = 0xff;
    *(float*)(obj + 0x2b0) = 0.0f;
    *(s32*)(obj + 0x2ac) = 0;
    *(s32*)(obj + 0x298) = 0;
    *(s32*)(obj + 0x270) = 0;
    *(s32*)(obj + 0x274) = 0;
    *(s32*)(obj + 0x278) = 0;
    *(s32*)(obj + 0x27c) = 50;
    *(s32*)(obj + 0x280) = 0;
    *(JGeometry::TVec3<f32>*)(obj + 0x2dc) = *(JGeometry::TVec3<f32>*)(obj + 0xc);
    *(s32*)(obj + 0x294) = *(s32*)(obj + 4);
    *(s32*)(obj + 0x268) = 10;
    *(s32*)(obj + 0x2f4) = 0;
    *(s32*)(obj + 0x2f8) = 0;
    *(s32*)(obj + 0x2fc) = 0;
    *(s32*)(obj + 0x300) = 0;
    obj[0x2a0] = 1;
    obj[0x2a9] = 1;
    *(float*)(obj + 0x2b4) = 0.3f;
    *(s32*)(obj + 0x28c) = 1;
    if (lbl_8053AAF8[0x7f] == 0) {
        *(s32*)(obj + 0x28c) = 4;
        s32 n = fn_80138A30(lbl_8053AAF8);
        s32 shift = 0;
        for (; n > 0; n--) {
            if (((lbl_8053AAF8[0x83] >> shift) & 3U) == 2) {
                obj[0x2a0] = 0;
                break;
            }
            shift += 2;
        }
    }
    s32 idx;
    *(u8*)(obj + 0x2a6) = 0;
    *(float*)(obj + 0x2b8) = 0.0f;
    *(float*)(obj + 0x2bc) = 0.0f;
    *(float*)(obj + 0x2c0) = 0.0f;
    *(float*)(obj + 0x3c) = 0.0f;
    *(float*)(obj + 0x40) = 0.0f;
    *(float*)(obj + 0x44) = 0.0f;
    *(float*)(obj + 0x2cc) = 0.0f;
    *(float*)(obj + 0x2c8) = 0.0f;
    *(float*)(obj + 0x2c4) = 0.0f;
    *(float*)(obj + 0x184) = 20.0f;
    *(s32*)(obj + 0x284) = 0;
    *(JGeometry::TVec3<f32>*)(obj + 0x2e8) = *(JGeometry::TVec3<f32>*)(obj + 0xc);

    switch (*(s32*)(obj + 0x290)) {
    default:
        *(s32*)(obj + 0x230) = 0;
        *(s32*)(obj + 0xb8) = 2;
        break;
    case 2:
    case 3:
    case 8:
        *(s32*)(obj + 0x230) = 3;
        break;
    case 1: {
        fn_801EEC98(obj, *(void**)(obj + 0x198), (u16*)&local_8, 0, 0, &local_18, 0, *(s32*)(obj + 0x28c));
        *(s32*)(obj + 0x240) = 10;
        if (local_18 == -1) {
            char* m = fn_802D6A9C();
            float y = 0.5f * (*(float*)(m + 0xcc) - *(float*)(m + 0xd4)) + *(float*)(m + 0xd4) - *(float*)(obj + 0xc);
            float x = 0.5f * (*(float*)(m + 0xd0) - *(float*)(m + 0xd8)) + *(float*)(m + 0xd8) - *(float*)(obj + 0x10);
            local_8 = enemyAngle(y, x);
            *(float*)(obj + 0x2b8) = 3.0f * JMath::sincosTable_.sinShort(local_8);
            *(float*)(obj + 0x2bc) = 3.0f * JMath::sincosTable_.cosShort(local_8);
            if (*(float*)(obj + 0x2b8) >= 0.0f) *(s32*)(obj + 0x98) = 0;
            else *(s32*)(obj + 0x98) = 1;
            obj[0x2a6] = 1;
            *(s32*)(obj + 0x230) = 7;
        } else {
            *(s32*)(obj + 0x290) = 1;
            *(s32*)(obj + 0x240) = 1000;
            *(s32*)(obj + 0x230) = 6;
        }
        break;
    }
    case 4:
        *(s32*)(obj + 0xb8) = 2;
        *(s32*)(obj + 0x290) = 0;
        fn_8023061C(*(s32*)(obj + 0x25c), 0);
        idx = *(s32*)(obj + 0x25c);
        goto checkFlag;
    case 5:
        idx = 0;
    checkFlag:
        if (fn_8022F9E4(idx, *(s32*)(obj + 0x198), 0, 0) == 1) {
            *(s32*)(obj + 0x230) = 3;
        } else {
            *(s32*)(obj + 0x230) = 2;
        }
        break;
    case 6:
    case 7:
        *(s32*)(obj + 0x230) = 0;
        *(s32*)(obj + 0xb8) = 2;
        if (*(s32*)(obj + 0x290) == 7) {
            *(s32*)(obj + 0x290) = 6;
            *(s32*)(obj + 0x230) = 1;
            if (*(u8*)(obj + 0x2a2) == 1) {
                unsigned char* rng = lbl_8053AAF8;
                *(u32*)(rng + 0xb4) = *(u32*)(rng + 0xb4) * 0x19660d + 0x3c6ef35f;
                u32 a = (*(u32*)(rng + 0xb4) >> 9) | 0x3f800000;
                *(s32*)(obj + 0x240) = (s32)(200.0f * (*(float*)&a - 1.0f)) + 0xc8;
            } else {
                unsigned char* rng = lbl_8053AAF8;
                *(u32*)(rng + 0xb4) = *(u32*)(rng + 0xb4) * 0x19660d + 0x3c6ef35f;
                u32 a = (*(u32*)(rng + 0xb4) >> 9) | 0x3f800000;
                *(s32*)(obj + 0x240) = (s32)(100.0f * (*(float*)&a - 1.0f)) + 0x64;
            }
        }
        break;
    }
}

extern "C" void* fn_803336B0(char* this_, short how) {
    if (this_) {
        *(void**)this_ = lbl_804AB8C0;
        fn_801EE434(*(void**)(this_ + 0x2f4));
        fn_801EE434(*(void**)(this_ + 0x2f8));
        fn_801EE434(*(void**)(this_ + 0x2fc));
        fn_801EE434(*(void**)(this_ + 0x300));
        __dt__5ActorFv(this_, 0);
        if (how > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

extern "C" char lbl_805091F8[];
extern "C" void __ct__17JASGenericMemPoolFv(void*);
extern "C" void __register_global_object(void*, void (*)(void*), void*);
extern "C" char memPool___58JASPoolAllocObject_MultiThreaded_Q28JASTrack11TChannelMgr[];
extern "C" void __dt__50JASMemPool_MultiThreaded_Q28JASTrack11TChannelMgrFv(void*);
extern "C" char __init__memPool___58JASPoolAllocObject_MultiThreaded_Q28JASTrack11TChannelMgr;
extern "C" char memPool___43JASPoolAllocObject_MultiThreaded_8JASTrack[];
extern "C" void __dt__35JASMemPool_MultiThreaded_8JASTrackFv(void*);
extern "C" char __init__memPool___43JASPoolAllocObject_MultiThreaded_8JASTrack;
extern "C" char memPool___46JASPoolAllocObject_MultiThreaded_10JASChannel[];
extern "C" void __dt__38JASMemPool_MultiThreaded_10JASChannelFv(void*);
extern "C" char __init__memPool___46JASPoolAllocObject_MultiThreaded_10JASChannel;
extern "C" char memPool___37JASPoolAllocObject_15JASPoolObj3_FSA[];
extern "C" void __dt__29JASMemPool_15JASPoolObj3_FSAFv(void*);
extern "C" char __init__memPool___37JASPoolAllocObject_15JASPoolObj3_FSA;
extern "C" char memPool___37JASPoolAllocObject_15JASPoolObj4_FSA[];
extern "C" void __dt__29JASMemPool_15JASPoolObj4_FSAFv(void*);
extern "C" char __init__memPool___37JASPoolAllocObject_15JASPoolObj4_FSA;
extern "C" char memPool___30JASPoolAllocObject_9JAIStream[];
extern "C" void __dt__22JASMemPool_9JAIStreamFv(void*);
extern "C" char __init__memPool___30JASPoolAllocObject_9JAIStream;
extern "C" char memPool___35JASPoolAllocObject_13JAISoundChild[];
extern "C" void __dt__27JASMemPool_13JAISoundChildFv(void*);
extern "C" char __init__memPool___35JASPoolAllocObject_13JAISoundChild;
extern "C" char memPool___27JASPoolAllocObject_6JAISeq[];
extern "C" void __dt__19JASMemPool_6JAISeqFv(void*);
extern "C" char __init__memPool___27JASPoolAllocObject_6JAISeq;
extern "C" char memPool___26JASPoolAllocObject_5JAISe[];
extern "C" void __dt__18JASMemPool_5JAISeFv(void*);
extern "C" char __init__memPool___26JASPoolAllocObject_5JAISe;
extern "C" void fn_80333734(void) {
    if (__init__memPool___58JASPoolAllocObject_MultiThreaded_Q28JASTrack11TChannelMgr == 0) {
        __ct__17JASGenericMemPoolFv(memPool___58JASPoolAllocObject_MultiThreaded_Q28JASTrack11TChannelMgr);
        __register_global_object(memPool___58JASPoolAllocObject_MultiThreaded_Q28JASTrack11TChannelMgr, __dt__50JASMemPool_MultiThreaded_Q28JASTrack11TChannelMgrFv, lbl_805091F8 + 0x0);
        __init__memPool___58JASPoolAllocObject_MultiThreaded_Q28JASTrack11TChannelMgr = 1;
    }
    if (__init__memPool___43JASPoolAllocObject_MultiThreaded_8JASTrack == 0) {
        __ct__17JASGenericMemPoolFv(memPool___43JASPoolAllocObject_MultiThreaded_8JASTrack);
        __register_global_object(memPool___43JASPoolAllocObject_MultiThreaded_8JASTrack, __dt__35JASMemPool_MultiThreaded_8JASTrackFv, lbl_805091F8 + 0xc);
        __init__memPool___43JASPoolAllocObject_MultiThreaded_8JASTrack = 1;
    }
    if (__init__memPool___46JASPoolAllocObject_MultiThreaded_10JASChannel == 0) {
        __ct__17JASGenericMemPoolFv(memPool___46JASPoolAllocObject_MultiThreaded_10JASChannel);
        __register_global_object(memPool___46JASPoolAllocObject_MultiThreaded_10JASChannel, __dt__38JASMemPool_MultiThreaded_10JASChannelFv, lbl_805091F8 + 0x18);
        __init__memPool___46JASPoolAllocObject_MultiThreaded_10JASChannel = 1;
    }
    if (__init__memPool___37JASPoolAllocObject_15JASPoolObj3_FSA == 0) {
        __ct__17JASGenericMemPoolFv(memPool___37JASPoolAllocObject_15JASPoolObj3_FSA);
        __register_global_object(memPool___37JASPoolAllocObject_15JASPoolObj3_FSA, __dt__29JASMemPool_15JASPoolObj3_FSAFv, lbl_805091F8 + 0x24);
        __init__memPool___37JASPoolAllocObject_15JASPoolObj3_FSA = 1;
    }
    if (__init__memPool___37JASPoolAllocObject_15JASPoolObj4_FSA == 0) {
        __ct__17JASGenericMemPoolFv(memPool___37JASPoolAllocObject_15JASPoolObj4_FSA);
        __register_global_object(memPool___37JASPoolAllocObject_15JASPoolObj4_FSA, __dt__29JASMemPool_15JASPoolObj4_FSAFv, lbl_805091F8 + 0x30);
        __init__memPool___37JASPoolAllocObject_15JASPoolObj4_FSA = 1;
    }
    if (__init__memPool___30JASPoolAllocObject_9JAIStream == 0) {
        __ct__17JASGenericMemPoolFv(memPool___30JASPoolAllocObject_9JAIStream);
        __register_global_object(memPool___30JASPoolAllocObject_9JAIStream, __dt__22JASMemPool_9JAIStreamFv, lbl_805091F8 + 0x3c);
        __init__memPool___30JASPoolAllocObject_9JAIStream = 1;
    }
    if (__init__memPool___35JASPoolAllocObject_13JAISoundChild == 0) {
        __ct__17JASGenericMemPoolFv(memPool___35JASPoolAllocObject_13JAISoundChild);
        __register_global_object(memPool___35JASPoolAllocObject_13JAISoundChild, __dt__27JASMemPool_13JAISoundChildFv, lbl_805091F8 + 0x48);
        __init__memPool___35JASPoolAllocObject_13JAISoundChild = 1;
    }
    if (__init__memPool___27JASPoolAllocObject_6JAISeq == 0) {
        __ct__17JASGenericMemPoolFv(memPool___27JASPoolAllocObject_6JAISeq);
        __register_global_object(memPool___27JASPoolAllocObject_6JAISeq, __dt__19JASMemPool_6JAISeqFv, lbl_805091F8 + 0x54);
        __init__memPool___27JASPoolAllocObject_6JAISeq = 1;
    }
    if (__init__memPool___26JASPoolAllocObject_5JAISe == 0) {
        __ct__17JASGenericMemPoolFv(memPool___26JASPoolAllocObject_5JAISe);
        __register_global_object(memPool___26JASPoolAllocObject_5JAISe, __dt__18JASMemPool_5JAISeFv, lbl_805091F8 + 0x60);
        __init__memPool___26JASPoolAllocObject_5JAISe = 1;
    }
}

