// Game TU 801BDE5C-801BEDBC (BMST). Function bodies adapted from EverydaySimpleDev/FSA-Decomp (CC0).
// Only functions that re-verify byte-exact are included; the rest remain asm.
#include "types.h"
#include "Game/ItemBase.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JMath/JMath.h"
#include "JSystem/JGeometry/Box.h"

extern "C" void __construct_array(void* ptr, void* ctor, void* dtor, u32 size, u32 n);
extern "C" void* fn_801D0F40(void* this_);
extern void* lbl_804A40E0[];
extern "C" void __dt__5ActorFv(void* this_, int flag);
extern "C" void __dl__FPv(void* this_);
extern void* lbl_804A4808[];
extern void* lbl_8049CC34[];

extern "C" void* fn_801BDE5C(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        char* p = (char*)this_;
        *(void**)p = lbl_804A40E0;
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

struct BmstColor {
    BmstColor(u8 r_, u8 g_, u8 b_, u8 a_) { r = r_; g = g_; b = b_; a = a_; }
    u8 r, g, b, a;
};
extern u8 lbl_804693D8[];
extern "C" void Actor_DrawSprite(void* actor, void* res, u32 id, DrawRec* rec, s32 p5, f32 a, f32 b);
extern "C" void fn_8013AC90(void* pos, void* color, s32 a, s32 flag, s32 b, f32 scale);

extern "C" void fn_801BDEEC(char* this_) {
    DrawRec rec;
    if (*(s32*)(this_ + 0x248) == 2) {
        ((u8*)&rec.w14)[0] = 0x80;
        ((u8*)&rec.w14)[1] = 0x80;
        ((u8*)&rec.w14)[2] = 0x80;
    }
    Actor_DrawSprite(this_, lbl_804693D8, 0x13c, &rec, -1, 1.0f, 1.0f);
    if (!(*(u32*)(this_ + 0x230) & 0x2000)) {
        static BmstColor color(0xff, 0xff, 0xff, 0xff);
        s16 a = *(s16*)(this_ + 0x2a8);
        f32 c = JMASCos(a);
        JGeometry::TVec3<f32> pos(10.0f * JMASSin(a) + *(f32*)(this_ + 0xc),
                                  -15.0f + (6.0f * c + *(f32*)(this_ + 0x10)),
                                  *(f32*)(this_ + 0x14));
        BOOL flag = FALSE;
        if (pos.y >= -15.0f + *(f32*)(this_ + 0x10)) {
            flag = TRUE;
        }
        fn_8013AC90(&pos, &color, 0, flag, 0, 4.0f);
    }
}



extern "C" void* fn_801BEB44(void* this_) {
    fn_801D0F40(this_);
    *(void**)this_ = lbl_804A40E0;
    *(s16*)((char*)this_ + 0x2a8) = 0;
    *(s16*)((char*)this_ + 0x2aa) = 0;
    *(u8*)((char*)this_ + 0x2ac) = 0;
    *(s32*)((char*)this_ + 0x2b0) = 0;
    *(s32*)((char*)this_ + 0x2b4) = 0;
    return this_;
}

extern "C" void* SpawnParticleEffect(u32 id, void* pos, u32 kind, u32 a, u32 b, u32 c, u32 d, u32 e, f32 scale);
extern "C" void v07__5ActorFv(void* this_);

extern "C" void fn_801BE0F4(char* this_) {
    SpawnParticleEffect(*(u32*)(this_ + 4), this_ + 0xc, 0x70, 0, 0, 0, 0, 1, 1.0f);
    SpawnParticleEffect(*(u32*)(this_ + 4), this_ + 0xc, 0x71, 0, 0, 0, 0, 1, 1.0f);
    SpawnParticleEffect(*(u32*)(this_ + 4), this_ + 0xc, 0x72, 0, 0, 0, 0, 1, 1.0f);
    v07__5ActorFv(this_);
}

struct BmstVec2 { f32 x, y; };
extern "C" s32 Actor_FindOverlappingPlayer(void* actor, s32 a, s32 b, s32 c, s32 idx);
extern "C" void fn_8023B6CC(s32 idx);
extern "C" u8 fn_8023E854(s32 idx);
extern "C" void Actor_GetHitBoxCenter(void* actor, BmstVec2* out);
extern "C" u8 HitPlayerGroup(s32 idx, s32 a, BmstVec2* v, s32 d);
extern "C" void Actor_PlaySound(void* actor, u32 msg, s32 arg);
extern "C" u8 fn_801CEBD0(void* actor);

extern "C" u8 fn_801BE19C(char* this_) {
    u8 hit = 0;
    if (*(s32*)(this_ + 0x248) == 2) {
        for (s32 i = 0; i < 4; i++) {
            if (i == Actor_FindOverlappingPlayer(this_, 0, 0, 1, i)) {
                fn_8023B6CC(i);
                if (!fn_8023E854(i)) {
                    BmstVec2 v;
                    Actor_GetHitBoxCenter(this_, &v);
                    if (HitPlayerGroup(i, *(s32*)(this_ + 0x114), &v, 10)) {
                        hit = 1;
                    }
                }
            }
        }
        if (hit) {
            Actor_PlaySound(this_, 0x4000c, 0);
        }
    } else {
        hit = fn_801CEBD0(this_);
    }
    return hit;
}

extern "C" void fn_801F2DB4(void* actor, u32 a, u32 b, u32 c);

extern "C" void fn_801BE284(char* this_) {
    fn_801F2DB4(this_, *(u16*)(this_ + 0x2aa) != 0 ? 'NULL' : *(u32*)(this_ + 0x1a0), 'SWBM', 0);
}

extern "C" void fn_801BE2CC(void) {}

typedef JGeometry::TBox2<f32> BmstRect;
extern "C" void fn_801CE2BC(void* this_);
inline void bmstBox(BmstRect* b, char* this_) {
    JGeometry::TVec2<f32>& p = *(JGeometry::TVec2<f32>*)(this_ + 0xc);
    f32 r = 8.0f;
    b->set(p.x - r, p.y - r, p.x + r, p.y + r);
}
extern "C" void Players_RegisterArea(BmstRect* box, u32 room, u32 id);
extern "C" u8* fn_8020D58C(void);
extern "C" void fn_8020D8C0(void* mgr, BmstRect* box, u32 room, u32 id);

extern "C" void fn_801BE2D0(char* this_) {
    fn_801CE2BC(this_);
    if (*(u16*)(this_ + 0x2aa) != 0) {
        *(u16*)(this_ + 0x2aa) = *(u16*)(this_ + 0x2aa) - 1;
    }
    BmstRect box2;
    BmstRect box;
    bmstBox(&box, this_);
    Players_RegisterArea(&box, *(u32*)(this_ + 4), *(u32*)(this_ + 0x198));
    if (*(u16*)(this_ + 0x2aa) == 0) {
        bmstBox(&box2, this_);
        u32 id = *(u32*)(this_ + 0x198);
        u32 room = *(u32*)(this_ + 4);
        u8* m = fn_8020D58C();
        fn_8020D8C0(m + m[0] * 0x784 + 4, &box2, room, id);
    }
}


extern "C" void* GetAreaManager(void);
extern "C" void Bmst_SetState(char* this_, s32 state);
extern "C" u8 isRoomSwitchSet(void* mgr, s32 id);
extern "C" u8 Actor_IsPlayerInRange(void* this_, s32 player, void* pos, f32 r);
extern "C" JGeometry::TVec3<f32>* GetPlayerPosition(s32 player);

/* BMST (bomb launcher) update: room switches show/hide it (flag 0x2000 in 0x230); while shown,
 * it waits (0), circles its orb (1) until the orb points at a player in range, charges (2),
 * then fires a bomb and cools down (3). 0x248 = state, 0x24C = frames in state, 0x250 = wait time. */
extern "C" void Bmst_Update(char* this_) {
    s16 orbAngle;
    s32 i;
    s32 target;
    if (*(u32*)(this_ + 0x230) & 0x2000) {
        s32 showSwitch = *(s32*)(this_ + 0x2b0);
        if (showSwitch != 0 && isRoomSwitchSet(GetAreaManager(), showSwitch)) {
            *(u32*)(this_ + 0x230) &= ~0x2000;
            Bmst_SetState(this_, 0);
        }
    }
    if (!(*(u32*)(this_ + 0x230) & 0x2000)) {
        s32 hideSwitch = *(s32*)(this_ + 0x2b4);
        if (hideSwitch != 0 && isRoomSwitchSet(GetAreaManager(), hideSwitch)) {
            *(u32*)(this_ + 0x230) |= 0x2000;
        }
    }
    u32 hidden = *(u32*)(this_ + 0x230) & 0x2000;
    if (hidden) {
        Bmst_SetState(this_, 1);
        return;
    }
    if (*(s32*)(this_ + 0x108) <= 0) {
        return;
    }
    switch (*(s32*)(this_ + 0x248)) {
    case 0:
        if (*(s32*)(this_ + 0x24c) >= *(s32*)(this_ + 0x250)) {
            Bmst_SetState(this_, 1);
        }
        break;
    case 1:
        if (!hidden) {
            Actor_PlaySound(this_, 0x400c1, 0);
        }
        *(s16*)(this_ + 0x2a8) += 0x100;
        if (*(s32*)(this_ + 0x24c) >= 30) {
            target = -1;
            /* the orb circles on a 10x6 ellipse; take its direction as a 16-bit angle */
            f32 rad = JMAAtan2Radian(10.0f * JMASSin(*(s16*)(this_ + 0x2a8)), 6.0f * JMASCos(*(s16*)(this_ + 0x2a8)));
            rad *= 10430.378f;
            orbAngle = rad;
            for (i = 0; i < 4; i++) {
                if (Actor_IsPlayerInRange(this_, i, this_ + 0xc, 16.0f * *(u8*)(this_ + 0x2ac))) {
                    f32 dy = GetPlayerPosition(i)->y - (-15.0f + *(f32*)(this_ + 0x10));
                    f32 dx = GetPlayerPosition(i)->x - *(f32*)(this_ + 0xc);
                    f32 playerRad = JMAAtan2Radian(dx, dy);
                    playerRad *= 10430.378f;
                    f32 diff = __fabsf((f32)(s16)(orbAngle - (s16)playerRad));
                    if (0.000030517578f * diff <= 0.02f) {
                        target = i;
                        break;
                    }
                }
            }
            if (target >= 0) {
                Bmst_SetState(this_, 2);
            }
        }
        break;
    case 2:
        if (*(s32*)(this_ + 0x24c) >= 15) {
            Bmst_SetState(this_, 3);
        }
        break;
    case 3:
        if (*(s32*)(this_ + 0x24c) >= *(s32*)(this_ + 0x250)) {
            Bmst_SetState(this_, 1);
        }
        break;
    }
}

extern "C" s32 RandomInt(s32 n);
extern "C" void Bmst_SetState(char* this_, s32 state);
extern "C" void Bmst_LaunchBomb(char* this_);

extern "C" void Bmst_SetState(char* this_, s32 state) {
    switch (state) {
    case 0:
        *(s32*)(this_ + 0x250) = RandomInt(1) + 90;
        break;
    case 2: {
        s16 a = *(s16*)(this_ + 0x2a8);
        f32 c = JMASCos(a);
        JGeometry::TVec3<f32> pos(10.0f * JMASSin(a) + *(f32*)(this_ + 0xc),
                                  -15.0f + (6.0f * c + *(f32*)(this_ + 0x10)),
                                  *(f32*)(this_ + 0x14));
        BOOL flag = FALSE;
        if (pos.y >= -15.0f + *(f32*)(this_ + 0x10)) {
            flag = 1;
        }
        SpawnParticleEffect(*(u32*)(this_ + 4), &pos, 0x1c, 0, flag, 0, 0, 1, 1.0f);
        SpawnParticleEffect(*(u32*)(this_ + 4), &pos, 0x1d, 0, flag, 0, 0, 1, 1.0f);
        Actor_PlaySound(this_, 0x30062, 0);
        *(u16*)(this_ + 0x2aa) = 60;
        break;
    }
    case 3:
        *(s32*)(this_ + 0x250) = RandomInt(1) + 90;
        Bmst_LaunchBomb(this_);
        Actor_PlaySound(this_, 0x30063, 0);
        break;
    }
    *(s32*)(this_ + 0x24c) = 0;
    *(s32*)(this_ + 0x248) = state;
    if (*(u16*)(this_ + 0x2aa) != 0) {
        *(u32*)(this_ + 0xb0) = 0x40002;
    } else {
        *(u32*)(this_ + 0xb0) = 0x40004;
    }
}

extern "C" void ItemBase_Init(void* this_);

extern "C" void fn_801BEA08(char* this_) {
    ItemBase_Init(this_);
    u8 n = *(u32*)(this_ + 0x90);
    if (n > 15) {
        n = 15;
    } else if (n < 1) {
        n = 1;
    }
    *(u8*)(this_ + 0x2ac) = n;
    *(u32*)(this_ + 0x2b0) = (*(u32*)(this_ + 0x90) >> 22) & 0x1f;
    *(u32*)(this_ + 0x2b4) = *(u32*)(this_ + 0x90) >> 27;
    if (*(s32*)(this_ + 0x2b0) != 0) {
        *(u32*)(this_ + 0x230) |= 0x2000;
    }
    *(f32*)(this_ + 0x60) = -8.0f;
    *(f32*)(this_ + 0x64) = -16.0f;
    *(f32*)(this_ + 0x68) = 8.0f;
    *(f32*)(this_ + 0x6c) = 8.0f;
    *(f32*)(this_ + 0x70) = -8.0f;
    *(f32*)(this_ + 0x74) = -20.0f;
    *(f32*)(this_ + 0x78) = 8.0f;
    *(f32*)(this_ + 0x7c) = 8.0f;
    *(f32*)(this_ + 0x80) = 1.0f;
    *(f32*)(this_ + 0x84) = 1.0f;
    *(f32*)(this_ + 0x88) = -1.0f;
    *(f32*)(this_ + 0x8c) = -1.0f;
    *(s32*)(this_ + 0x98) = 2;
    *(u32*)(this_ + 0x230) |= 0x180;
    *(s16*)(this_ + 0x2a8) = RandomInt(0x10000);
    *(s32*)(this_ + 0x248) = 0;
    *(s32*)(this_ + 0x24c) = 0;
    *(s32*)(this_ + 0x250) = RandomInt(1) + 90;
    *(f32*)(this_ + 0x254) = 0.0f;
    *(f32*)(this_ + 0x258) = 0.0f;
    if (*(u16*)(this_ + 0x2aa) != 0) {
        *(u32*)(this_ + 0xb0) = 0x40002;
    } else {
        *(u32*)(this_ + 0xb0) = 0x40004;
    }
}

extern "C" void* GetActorPool(void);
extern "C" void* ActorPool_GetByHandle(void* mgr, s32 id);
extern "C" s32 Actor_CreateByID(void* mgr, u32 fourCC, u32 owner, void* pos, u32 param, s32 p6, s32 p7);

// Position of the orb around its centre, at the current angle.
static inline void bmstGetOrbPos(char* this_, JGeometry::TVec3<f32>* out) {
    s16 angle = *(s16*)(this_ + 0x2a8);
    f32 z = *(f32*)(this_ + 0x14);
    f32 c = JMASCos(angle);
    out->z = z;
    f32 y = -15.0f + (6.0f * c + *(f32*)(this_ + 0x10));
    f32 x = 10.0f * JMASSin(angle) + *(f32*)(this_ + 0xc);
    out->x = x;
    out->y = y;
}
static inline void bmstGetOrbPos2(char* this_, JGeometry::TVec3<f32>* out) {
    f32 z = *(f32*)(this_ + 0x14);
    s16 angle = *(s16*)(this_ + 0x2a8);
    f32 c = JMASCos(angle);
    f32 y = -15.0f + (6.0f * c + *(f32*)(this_ + 0x10));
    out->z = z;
    f32 x = 10.0f * JMASSin(angle) + *(f32*)(this_ + 0xc);
    out->x = x;
    out->y = y;
}
static inline BOOL bmstIsOrbInFront(char* this_, const JGeometry::TVec3<f32>& pos) {
    BOOL front = FALSE;
    if (pos.y >= -15.0f + *(f32*)(this_ + 0x10)) {
        front = TRUE;
    }
    return front;
}
// Fires the bomb away from the centre.
static inline void bmstLaunchBomb(char* bomb, s16 angle, BOOL front) {
    *(s16*)(bomb + 0x94) = front;
    f32 c = JMASCos(angle);
    JGeometry::TVec2<f32> dir;
    dir.set(10.0f * JMASSin(angle), 6.0f * c);
    dir.normalize();
    dir.scale(10.5f);
    JGeometry::TVec3<f32> vel(dir.x, dir.y, 0.0f);
    *(JGeometry::TVec3<f32>*)(bomb + 0x3c) = vel;
}
static inline void bmstLaunchBomb2(char* bomb, char* this_, BOOL front) {
    *(s16*)(bomb + 0x94) = front;
    s16 angle = *(s16*)(this_ + 0x2a8);
    f32 c = JMASCos(angle);
    JGeometry::TVec2<f32> dir;
    dir.set(10.0f * JMASSin(angle), 6.0f * c);
    dir.normalize();
    dir.scale(10.5f);
    JGeometry::TVec3<f32> vel(dir.x, dir.y, 0.0f);
    *(JGeometry::TVec3<f32>*)(bomb + 0x3c) = vel;
}
static inline void bmstLaunchBomb3(char* bomb, BOOL front, s16 angle) {
    *(s16*)(bomb + 0x94) = front;
    f32 c = JMASCos(angle);
    JGeometry::TVec2<f32> dir;
    dir.set(10.0f * JMASSin(angle), 6.0f * c);
    dir.normalize();
    dir.scale(10.5f);
    JGeometry::TVec3<f32> vel(dir.x, dir.y, 0.0f);
    *(JGeometry::TVec3<f32>*)(bomb + 0x3c) = vel;
}
static inline void bmstSetupBomb3(char* this_, s32 id, const JGeometry::TVec3<f32>& pos) {
    if (id >= 0) {
        char* bomb = (char*)ActorPool_GetByHandle(GetActorPool(), id);
        if (bomb != 0) {
            bmstLaunchBomb3(bomb, bmstIsOrbInFront(this_, pos), *(s16*)(this_ + 0x2a8));
        }
    }
}
static inline void bmstLaunchBomb4(char* bomb, BOOL front, char* this_) {
    s16 angle = *(s16*)(this_ + 0x2a8);
    *(s16*)(bomb + 0x94) = front;
    f32 c = JMASCos(angle);
    JGeometry::TVec2<f32> dir;
    dir.set(10.0f * JMASSin(angle), 6.0f * c);
    dir.normalize();
    dir.scale(10.5f);
    JGeometry::TVec3<f32> vel(dir.x, dir.y, 0.0f);
    *(JGeometry::TVec3<f32>*)(bomb + 0x3c) = vel;
}
static inline void bmstSetupBomb4(char* this_, s32 id, const JGeometry::TVec3<f32>& pos) {
    if (id >= 0) {
        char* bomb = (char*)ActorPool_GetByHandle(GetActorPool(), id);
        if (bomb != 0) {
            bmstLaunchBomb4(bomb, bmstIsOrbInFront(this_, pos), this_);
        }
    }
}
static inline bool bmstIsOrbInFrontB(char* this_, const JGeometry::TVec3<f32>& pos) {
    if (pos.y >= -15.0f + *(f32*)(this_ + 0x10)) {
        return true;
    }
    return false;
}
static inline void bmstLaunchBomb6(char* bomb, BOOL front, char* this_) {
    s16 angle = *(s16*)(this_ + 0x2a8);
    *(s16*)(bomb + 0x94) = front;
    f32 c = JMASCos(angle);
    JGeometry::TVec2<f32> dir;
    dir.set(10.0f * JMASSin(angle), 6.0f * c);
    dir.normalize();
    dir.scale(10.5f);
    JGeometry::TVec3<f32> vel(dir.x, dir.y, 0.0f);
    *(JGeometry::TVec3<f32>*)(bomb + 0x3c) = vel;
}
static inline void bmstSetupBomb6(char* this_, s32 id, const JGeometry::TVec3<f32>& pos) {
    if (id >= 0) {
        char* bomb = (char*)ActorPool_GetByHandle(GetActorPool(), id);
        if (bomb != 0) {
            bmstLaunchBomb6(bomb, bmstIsOrbInFrontB(this_, pos), this_);
        }
    }
}
static inline void bmstLaunchBomb7(char* bomb, BOOL front, char* this_) {
    s16 angle = *(s16*)(this_ + 0x2a8);
    *(s16*)(bomb + 0x94) = front;
    JGeometry::TVec2<f32> dir;
    f32 s = JMASSin(angle);
    dir.y = 6.0f * JMASCos(angle);
    dir.x = 10.0f * s;
    dir.normalize();
    dir.scale(10.5f);
    JGeometry::TVec3<f32> vel(dir.x, dir.y, 0.0f);
    *(JGeometry::TVec3<f32>*)(bomb + 0x3c) = vel;
}
static inline void bmstSetupBomb7(char* this_, s32 id, const JGeometry::TVec3<f32>& pos) {
    if (id >= 0) {
        char* bomb = (char*)ActorPool_GetByHandle(GetActorPool(), id);
        if (bomb != 0) {
            bmstLaunchBomb7(bomb, bmstIsOrbInFront(this_, pos), this_);
        }
    }
}
static inline void bmstSetupBomb8(char* this_, s32 id, const JGeometry::TVec3<f32>& pos) {
    if (id >= 0) {
        char* bomb = (char*)ActorPool_GetByHandle(GetActorPool(), id);
        if (bomb != 0) {
            s16 front = 0;
            if (pos.y >= -15.0f + *(f32*)(this_ + 0x10)) {
                front = 1;
            }
            s16 angle = *(s16*)(this_ + 0x2a8);
            *(s16*)(bomb + 0x94) = front;
            f32 c = JMASCos(angle);
            JGeometry::TVec2<f32> dir;
            dir.set(10.0f * JMASSin(angle), 6.0f * c);
            dir.normalize();
            dir.scale(10.5f);
            JGeometry::TVec3<f32> vel(dir.x, dir.y, 0.0f);
            *(JGeometry::TVec3<f32>*)(bomb + 0x3c) = vel;
        }
    }
}
static inline void bmstGetOrbPos3(char* this_, JGeometry::TVec3<f32>* out) {
    s16 angle = *(s16*)(this_ + 0x2a8);
    f32 z = *(f32*)(this_ + 0x14);
    f32 c = JMASCos(angle);
    f32 y = *(f32*)(this_ + 0x10);
    out->z = z;
    y = -15.0f + (6.0f * c + y);
    f32 x = 10.0f * JMASSin(angle) + *(f32*)(this_ + 0xc);
    out->x = x;
    out->y = y;
}
static inline void bmstSetupBomb5(char* this_, s32 id, const JGeometry::TVec3<f32>& pos) {
    if (id >= 0) {
        char* bomb = (char*)ActorPool_GetByHandle(GetActorPool(), id);
        if (bomb != 0) {
            BOOL front = bmstIsOrbInFront(this_, pos);
            bmstLaunchBomb3(bomb, front, *(s16*)(this_ + 0x2a8));
        }
    }
}
static inline void bmstSetupBomb2(char* this_, s32 id, const JGeometry::TVec3<f32>& pos) {
    if (id >= 0) {
        char* bomb = (char*)ActorPool_GetByHandle(GetActorPool(), id);
        if (bomb != 0) {
            bmstLaunchBomb2(bomb, this_, bmstIsOrbInFront(this_, pos));
        }
    }
}
static inline void bmstSetupBomb(char* this_, s32 id, const JGeometry::TVec3<f32>& pos) {
    if (id >= 0) {
        char* bomb = (char*)ActorPool_GetByHandle(GetActorPool(), id);
        if (bomb != 0) {
            bmstLaunchBomb(bomb, *(s16*)(this_ + 0x2a8), bmstIsOrbInFront(this_, pos));
        }
    }
}

#pragma dont_inline on
extern "C" void Bmst_LaunchBomb(char* this_) {
    JGeometry::TVec3<f32> pos;
    bmstGetOrbPos(this_, &pos);
    bmstSetupBomb8(this_, Actor_CreateByID(GetActorPool(), 'LNBM', *(u32*)(this_ + 4), &pos, *(u32*)(this_ + 0x198), -1, -1), pos);
}
#pragma dont_inline reset

#include "JSystem/JAudio/JASFakeMatchFSA.h"
