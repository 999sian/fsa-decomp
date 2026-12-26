// TU 0x8032ab80-0x8032df94 (actor RUPY).
// Function bodies from EverydaySimpleDev/FSA-Decomp (CC0), commit 09725c3.
#include "Game/RegionalOffsets.h"
#include "Game/esd/types.h"
#include "JSystem/JGeometry/Vec.h"
#define Vec ActorVec
#include "Game/Rupy.h"
#undef Vec
#include "Game/ItemBase.h"
#include "std/math.h"
#include "JSystem/JMath/JMath.h"

extern const f32 lbl_80541D88;
extern const f32 lbl_80541DFC;

union RupyRandomBits { u32 word; f32 value; };

struct RupyTbl {
    s32 frame[12];
    u16 se0[12];
    u16 se1[12];
    u16 se2[12];
    u16 se3[12];
    u8 pad90[0x30];
    s32 msg[8];
};

extern const f32 lbl_80541DC4;
extern const f32 lbl_80541DD0;
static inline s32 RupyFrame(const s32* frames, s32 index) { return frames[index]; }
static inline s32 RupyAlpha(const f32 value) { return lbl_80541DC4 * value * lbl_80541DD0; }

// Scaled rotation matrix (X, Y, Z angles) into the upper 3x3 of m.
static inline void RupyRotScaleMtx(f32 (*m)[4], f32 s, f32 rx, f32 ry, f32 rz) {
    f32 cz;
    f32 cy;
    f32 sz;
    f32 sy;
    f32 sx;
    f32 cx;
    sx = sin(rx);
    sy = sin(ry);
    sz = sin(rz);
    cx = cos(rx);
    cy = cos(ry);
    cz = cos(rz);
    f32 sxsy = sx * sy;
    f32 cxsz = cx * sz;
    f32 cxcz = cx * cz;
    f32 sxsz = sx * sz;
    f32 sxcz = sx * cz;
    f32 cycz = cy * cz;
    f32 cysz = cy * sz;
    m[0][0] = s * cycz;
    m[1][0] = s * cysz;
    m[2][0] = s * -sy;
    m[0][1] = s * (sxsy * cz - cxsz);
    m[1][1] = s * (sxsy * sz + cxcz);
    m[2][1] = s * (sx * cy);
    m[0][2] = s * (cxcz * sy + sxsz);
    m[1][2] = s * (cxsz * sy - sxcz);
    m[2][2] = s * (cx * cy);
}

// Rotation coefficients kept together while constructing a scaled matrix.
struct RupyRotation {
    f32 sx, sy, sz, cx, cy, cz;
    void set(f32 ry) {
        sx = sin(lbl_80541D88);
        sy = sin(ry);
        sz = sin(lbl_80541D88);
        cx = cos(lbl_80541D88);
        cy = cos(ry);
        cz = cos(lbl_80541D88);
    }
};

static inline void RupyDrawMtx(f32 (*mtx)[4], DrawRec& rec, const f32 scale, const f32 ang) {
        f32 cy;
        f32 cx;
        f32 sz;
        f32 sy;
        f32 sx;
        f32 cz;
        sx = sin(lbl_80541D88);
        sy = sin(ang);
        sz = sin(lbl_80541D88);
        cx = cos(lbl_80541D88);
        cy = cos(ang);
        cz = cos(lbl_80541D88);
        f32 cxcz = cx * cz;
        f32 cxsz = cx * sz;
        f32 sxsy = sx * sy;
        f32 sxsz = sx * sz;
        f32 sxcz = sx * cz;
        f32 cycz = cy * cz;
        f32 cysz = cy * sz;
        rec.w18 = mtx;
        rec.b2d = 1;
        rec.b20 = 0;
        mtx[0][0] = scale * cycz;
        mtx[1][0] = scale * cysz;
        mtx[2][0] = scale * -sy;
        mtx[0][1] = scale * (sxsy * cz - cxsz);
        mtx[1][1] = scale * (sxsy * sz + cxcz);
        mtx[2][1] = scale * (sx * cy);
        mtx[0][2] = scale * (cxcz * sy + sxsz);
        mtx[1][2] = scale * (cxsz * sy - sxcz);
        mtx[2][2] = scale * (cx * cy);
}

static inline void RupyDrawMtxConfig(f32 (*mtx)[4], DrawRec& rec, const JGeometry::TVec2f& config) {
        f32 cx;
        const f32 s = config.x;
        const f32 ang = config.y;
        f32 sz;
        f32 sy;
        f32 sx;
        f32 cy;
        f32 cz;
        sx = sin(lbl_80541D88);
        sy = sin(ang);
        sz = sin(lbl_80541D88);
        cx = cos(lbl_80541D88);
        cy = cos(ang);
        cz = cos(lbl_80541D88);
        f32 sxsy = sx * sy;
        f32 cxsz = cx * sz;
        f32 cxcz = cx * cz;
        f32 sxsz = sx * sz;
        f32 sxcz = sx * cz;
        f32 cycz = cy * cz;
        f32 cysz = cy * sz;
        rec.w18 = mtx;
        rec.b2d = 1;
        rec.b20 = 0;
        mtx[0][0] = s * cycz;
        mtx[1][0] = s * cysz;
        mtx[2][0] = s * -sy;
        mtx[0][1] = s * (sxsy * cz - cxsz);
        mtx[1][1] = s * (sxsy * sz + cxcz);
        mtx[2][1] = s * (sx * cy);
        mtx[0][2] = s * (cxcz * sy + sxsz);
        mtx[1][2] = s * (cxsz * sy - sxcz);
        mtx[2][2] = s * (cx * cy);
}

// Resource manager at lbl_8053AAF8+0xA4: vtable 0x18 looks up a resource by type and name.
struct RupyResMgr {
    virtual void r0();
    virtual void r1();
    virtual void r2();
    virtual void r3();
    virtual void* get(u32 type, const char* name);
};

// Actor vtable slot 13 (byte offset 0x34).
struct RupySlot13 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual u8 slot13();
};

// ---- fn_8032AB80_dtor.cpp ----
extern "C" void __dt__5ActorFv(void* this_, int flag);
extern "C" void dtor_80084580(void* this_);
extern void* lbl_804AB6D8[];
extern const f32 lbl_80541D88;
extern const f32 lbl_80541D90;
extern const f32 lbl_80541D98;
extern const f32 lbl_80541D9C;
extern const f32 lbl_80541DA0;
extern const f32 lbl_80541DA4;
extern "C" u16 getMapCellType(void* pos, s32 room);
extern "C" u8 fn_802DE9A0(void);
extern "C" u8 fn_802DEB58(void);
extern "C" void Actor_PlaySound(void* this_, u32 id, s32 flag);
extern "C" void* SpawnParticleEffect(u32 room, void* pos, f32 scale, s32 id, s32 a, s32 b, s32 c, s32 d, s32 e);
extern void* lbl_8053AAF8;
extern const f32 lbl_80541DA8;
extern const f32 lbl_80541DAC;
extern const f32 lbl_80541DB0;
extern const f32 lbl_80541DB4;
extern "C" void* GetAreaManager(void);
extern "C" void fn_801F0D20(void* this_, s32 a);
extern "C" u8 fn_802DEBA0(void);
extern const f32 lbl_80541D8C;
extern const f32 lbl_80541D94;
extern void* lbl_8053AED0;
// First animation frame of each rupee kind.
static const s32 lbl_80471948[12] = {1, 5, 9, 13, 17, 21, 25, 29, 0x45a, 0x456, 0x462, 0x45e};
// Effects of each rupee kind: the trail, then the three of its appearance.
static const u16 lbl_80471978[12] = {0x347, 0x347, 0x346, 0x346, 0x345, 0x345, 0x345, 0x345, 0x345, 0x345, 0x345, 0x345};
static const u16 lbl_80471990[12] = {0x354, 0x354, 0x351, 0x351, 0x34e, 0x34e, 0x34e, 0x34e, 0x34e, 0x34e, 0x34e, 0x34e};
static const u16 lbl_804719A8[12] = {0x355, 0x355, 0x352, 0x352, 0x34f, 0x34f, 0x34f, 0x34f, 0x34f, 0x34f, 0x34f, 0x34f};
static const u16 lbl_804719C0[12] = {0x356, 0x356, 0x353, 0x353, 0x350, 0x350, 0x350, 0x350, 0x350, 0x350, 0x350, 0x350};
// Worth of each rupee kind.
static const u32 lbl_804719D8[12] = {1, 5, 20, 50, 100, 150, 200, 300, 1000, 1500, 2000, 3000};
// Messages of the kinds from 4 on.
static const s32 lbl_80471A08[8] = {0x194, 0x193, 0x192, 0x191, 0x1b7, 0x1b8, 0x1b9, 0x1ba};
// Sprite archives, the second for the kinds from 8 on.
static const char lbl_80471A28[] = "enemy_both2_sob.bin";
static const char lbl_80471A3C[] = "enemy_gc_sob.bin";
extern "C" u8 fn_8023B0F4(s32 idx, void* box, u32 room, s32 a, f32 f);
extern "C" u8 fn_80230188(s32 idx);
extern "C" u8 fn_80234ECC(s32 idx);
extern "C" u8 Player_IsBeingCarried(s32 idx);
extern "C" u8 fn_80236B50(s32 idx);
extern "C" u8 fn_8023B9CC(s32 d, void* rect, u32 room, void* out8, u32 e);
extern "C" u8 fn_8023B848(s32 d, void* rect, u32 room, void* out8);
extern "C" u8 fn_80234C5C(s32 idx);
extern "C" u8 fn_8022B7C4(s32 idx);
extern "C" u8 IsPlayerLinked(s32 idx);
extern "C" s32 GetPlayerLinkTargetIndex(s32 idx);
extern "C" u8 fn_802D7F40(void* rec, u32 sw);
extern "C" void fn_802D7F84(void* rec, u32 sw, s32 on);
extern "C" void fn_8043D67C(void* mgr, s32 id, s32 arg, s32 flag);
extern "C" void fn_8043D874(void* mgr, s32 idx, u32 id, s32 flag);
extern "C" void fn_80230FD0(s32 idx, s32 id);
extern "C" void fn_802362C4(s32 idx, u32 id);
extern "C" u8 fn_8023ED8C(s32 idx);
extern "C" u8 fn_8023EBB8(s32 idx);
extern "C" u8 fn_80233DA4(s32 idx);
extern "C" u8 fn_802308E0(s32 idx);
extern "C" void* GetPlayerPosition(s32 idx);
extern "C" u8 fn_80233E40(s32 idx);
extern "C" void fn_80230498(s32 idx, void* vec, s32 a, s32 b, s32 c, s32 d, s32 e);
extern "C" void detach__5ActorFv(void* this_);
extern "C" s32 Actor_CreateByID(void* mgr, u32 name, u32 room, void* pos, u32 param, s32 a, s32 b);
extern "C" void* GetActorPool(void);
struct RupyVec3 : JGeometry::TVec3f {
    RupyVec3(const f32& x_, const f32& y_, const f32& z_) {
        y = y_;
        x = x_;
        z = z_;
    }
    RupyVec3(f32 y_, f32 x_) {
        x = x_;
        y = y_;
        z = x_;
    }
};

static inline f32 rupyInitRand01() {
    u32* s = (u32*)lbl_8053AAF8;
    s[GAME_RNG_SEED / 4] = s[GAME_RNG_SEED / 4] * 0x19660du + 0x3c6ef35fu;
    u32 a = (s[GAME_RNG_SEED / 4] >> 9) | 0x3f800000u;
    return *(f32*)&a - lbl_80541D90;
}

// Fast LCG at lbl_8053AAF8+0xB4; returns a value in [0,1).
static inline f32 rupyRand01() {
    u32* s = (u32*)lbl_8053AAF8;
    s[GAME_RNG_SEED / 4] = s[GAME_RNG_SEED / 4] * 0x19660du + 0x3c6ef35fu;
    u32 a = (s[GAME_RNG_SEED / 4] >> 9) | 0x3f800000u;
    return *(f32*)&a - 1.0f;
}

extern "C" void* fn_8032AB80(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        *(void**)this_ = lbl_804AB6D8;
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            dtor_80084580(this_);
        }
    }
    return this_;
}

// Lets a player collect the rupee: one who touches it, or whose weapon does. Rupees worth
// less than 100 go straight to the player's count. A bigger one creates the item message
// (IMUP), which takes over, unless the player's state (fn_8023ED8C, fn_8023EBB8,
// fn_80233DA4) rules that out: then it's counted at once too.
extern "C" void fn_8032ABE0(void* this_) {
    s32 collector;
    Rupy* rupee = (Rupy*)this_;
    s32 i;
    f32 pos[2];
    f32 box[4];
    JGeometry::TVec3f playerPos;
    JGeometry::TVec3f messagePos;
    s32 state = rupee->mState;

    if (state == RUPY_FALL || state == RUPY_SINK || (u32)(state - RUPY_REST) <= RUPY_THROWN - RUPY_REST ||
        state == RUPY_PLACED || state == RUPY_FLY_TO_TARGET) {
        if (rupee->field_94 != RUPY_SPAWN_THROWN) {
            u8 mode = *((u8*)lbl_8053AAF8 + 0x7e);
            if (mode == 1 && rupee->mLifetime <= RUPY_COLLECTIBLE_LIFETIME_ALT) {
            } else {
                if (mode != 0) {
                    return;
                }
                if (rupee->mLifetime > RUPY_COLLECTIBLE_LIFETIME) {
                    return;
                }
            }
        }

        f32 y = rupee->mPos.y;
        f32 x = rupee->mPos.x;
        pos[0] = x;
        pos[1] = y;
        box[0] = rupee->field_60;
        box[1] = rupee->field_64;
        box[2] = rupee->field_68;
        box[3] = rupee->field_6C;
        box[0] += pos[0];
        box[1] += pos[1];
        box[2] += pos[0];
        box[3] += pos[1];

        // A player standing on it
        collector = -1;
        for (i = 0; i < 4; i++) {
            if (fn_8023B0F4(i, box, rupee->mRoom, 0, rupee->mPos.z) == 1) {
                if (rupee->mPos.z > lbl_80541D8C && rupee->field_94 != RUPY_SPAWN_THROWN) {
                    continue;
                }
                if (fn_80230188(i) != 1 && fn_80234ECC(i) != 1 && Player_IsBeingCarried(i) != 1) {
                    collector = i;
                    break;
                }
            }
        }

        // Otherwise, one reaching it with a weapon
        if (collector < 0 && (rupee->mPos.z < lbl_80541D8C || rupee->field_94 == RUPY_SPAWN_THROWN)) {
            for (i = 0; i < 4; i++) {
                if (fn_80230188(i) == 0 && Player_IsBeingCarried(i) == 0 && fn_80236B50(i) == 0 &&
                    (fn_8023B9CC(i, box, rupee->mRoom, pos, 1) == 1 ||
                     fn_8023B848(i, box, rupee->mRoom, pos) == 1)) {
                    collector = i;
                    break;
                }
            }
        }

        if (collector < 0) {
            return;
        }
        if (fn_80234C5C(collector) != 0) {
            return;
        }
        if ((rupee->field_94 != RUPY_SPAWN_GHOST && fn_8022B7C4(collector) == 0) ||
            (rupee->field_94 == RUPY_SPAWN_GHOST && fn_8022B7C4(collector) == 1)) {
            rupee->mDrawScale = lbl_80541D90;
            i = collector;
            if (IsPlayerLinked(collector) == 1) {
                i = GetPlayerLinkTargetIndex(collector);
            }
            // Message 0x13f, once: when the room manager's words 4 and 8 are 0 and switch 0 is off.
            if (*(s32*)((u8*)GetAreaManager() + 4) == 0 && *(s32*)((u8*)GetAreaManager() + 8) == 0 &&
                fn_802D7F40(GetAreaManager(), 0) == 0) {
                fn_8043D67C(lbl_8053AED0, 0x13f, i, 0);
                fn_802D7F84(GetAreaManager(), 0, 1);
            }
            if (rupee->mKind >= RUPY_FIRST_BIG_KIND) {
                if (fn_8023ED8C(collector) == 0 && fn_8023EBB8(collector) == 0 && fn_80233DA4(collector) == 0) {
                    if (fn_802308E0(collector) == 1) {
                        playerPos = *(JGeometry::TVec3f*)GetPlayerPosition(collector);
                        messagePos.x = playerPos.x;
                        messagePos.y = playerPos.y - lbl_80541D94;
                        messagePos.z = playerPos.z;
                        if (fn_80233E40(collector)) {
                            fn_80230498(collector, &playerPos, 0x336, 0xff, -0x80, -0x80, 1);
                        } else {
                            fn_80230498(collector, &playerPos, 0xed, 0xff, -0x80, -0x80, 1);
                        }
                        Actor_CreateByID(GetActorPool(), 'IMUP', rupee->mRoom, &messagePos,
                                         rupee->mKind + (collector << 24) + (collector << 26) + 0xa00000, -1, -1);
                        detach__5ActorFv(this_);
                    }
                } else {
                    fn_8043D874(lbl_8053AED0, collector, lbl_804719D8[rupee->mKind], 0);
                    rupee->field_94 = RUPY_SPAWN_COLLECTED;
                    rupee->mCollector = collector;
                    rupee->mState = RUPY_COLLECTED;
                    rupee->mAppearTimer = 0;
                    rupee->mFlagsB0 = 0;
                }
            } else {
                fn_80230FD0(i, 0x20011);
                fn_802362C4(collector, lbl_804719D8[rupee->mKind]);
                rupee->field_94 = RUPY_SPAWN_COLLECTED;
                rupee->mCollector = collector;
                rupee->mState = RUPY_COLLECTED;
                rupee->mAppearTimer = 0;
                rupee->mFlagsB0 = 0;
            }
        }
    }
}

/* Ground check for a falling object: once it is on the ground, a pit cell (3)
 * makes it fall in (state 5), a deep liquid cell (0xe) sinks it with a splash
 * sized by 0x268, and a shallow cell (0xd) makes it float (state 6). Returns
 * 1 if the object was taken by the cell. */
extern "C" s32 fn_8032B0A4(void* this_) {
    u8* p = (u8*)this_;
    u16 subtype = *(u16*)(p + 0x94);
    s32 cellType;
    u32 splashId;
    u32 rippleId;

    if (subtype == 0x23 || subtype == 0x24) {
        return 0;
    }
    if (*(f32*)(p + 0x14) > lbl_80541D98) {
        return 0;
    }
    cellType = (u16)getMapCellType(p + 0xc, *(s32*)(p + 0x4));
    if (cellType == 3) {
        *(s32*)(p + 0x24c) = 0x3ff;
        *(f32*)(p + 0x44) = lbl_80541D88;
        *(f32*)(p + 0x40) = lbl_80541D88;
        *(f32*)(p + 0x3c) = lbl_80541D88;
        *(s32*)(p + 0x230) = 5;
        return 1;
    }
    if (cellType == 0xe) {
        *(s32*)(p + 0x24c) = 0x3ff;
        *(f32*)(p + 0x44) = lbl_80541D88;
        *(f32*)(p + 0x40) = lbl_80541D88;
        *(f32*)(p + 0x3c) = lbl_80541D88;
        *(f32*)(p + 0x238) = lbl_80541D88;
        if (*(s32*)(p + 0x230) != 5) {
            *(s32*)(p + 0x230) = 5;
            if (fn_802DE9A0() == 1) {
                splashId = 0x2a9;
                rippleId = 0x2aa;
                Actor_PlaySound(this_, 0x50040, 0);
            } else {
                if (fn_802DEB58() == 1) {
                    splashId = 0x45e;
                    rippleId = 0x45f;
                    Actor_PlaySound(this_, 0x5003f, 0);
                } else {
                    return 1;
                }
            }
            if (*(s32*)(p + 0x268) < 4) {
                SpawnParticleEffect(*(u32*)(p + 0x4), p + 0xc, lbl_80541D9C, splashId, -1, 1, 0, 0, 1);
                SpawnParticleEffect(*(u32*)(p + 0x4), p + 0xc, lbl_80541D9C, rippleId, 0, 0, 0, 0, 1);
            } else if (*(s32*)(p + 0x268) < 8) {
                SpawnParticleEffect(*(u32*)(p + 0x4), p + 0xc, lbl_80541D90, splashId, -1, 1, 0, 0, 1);
                SpawnParticleEffect(*(u32*)(p + 0x4), p + 0xc, lbl_80541D90, rippleId, 0, 0, 0, 0, 1);
            } else {
                SpawnParticleEffect(*(u32*)(p + 0x4), p + 0xc, lbl_80541DA0, splashId, -1, 1, 0, 0, 1);
                SpawnParticleEffect(*(u32*)(p + 0x4), p + 0xc, lbl_80541DA0, rippleId, 0, 0, 0, 0, 1);
            }
        }
        return 1;
    }
    if (cellType == 0xd) {
        *(f32*)(p + 0x44) = lbl_80541D88;
        *(f32*)(p + 0x40) = lbl_80541D88;
        *(f32*)(p + 0x3c) = lbl_80541D88;
        *(f32*)(p + 0x44) = lbl_80541DA4;
        *(f32*)(p + 0x238) = lbl_80541D90;
        if (*(s32*)(p + 0x230) != 6) {
            *(s32*)(p + 0x24c) = 0x1e;
            if (*(s32*)(p + 0x268) < 4) {
                SpawnParticleEffect(*(u32*)(p + 0x4), p + 0xc, lbl_80541D9C, 0x3d0, 0, 1, 0, 0, 1);
            } else if (*(s32*)(p + 0x268) < 8) {
                SpawnParticleEffect(*(u32*)(p + 0x4), p + 0xc, lbl_80541D90, 0x3d0, 0, 1, 0, 0, 1);
            } else {
                SpawnParticleEffect(*(u32*)(p + 0x4), p + 0xc, lbl_80541DA0, 0x3d0, 0, 1, 0, 0, 1);
            }
            Actor_PlaySound(this_, 0x30022, 0);
        }
        *(s32*)(p + 0x230) = 6;
        return 1;
    }
    return 0;
}

// Makes a falling rupee speed up, bounce once in a random direction, then come to rest. Rooms seen
// from the side (room manager's byte 0x131df + room) have no height: there it falls along y.
// Returns 0 if it landed in water or a pit, where fn_8032B0A4 takes over.
extern "C" s32 fn_8032B3F8(void* this_) {
    Rupy* rupee = (Rupy*)this_;
    u32 room = rupee->mRoom;
    u8* roomManager = (u8*)GetAreaManager();
    if (roomManager[room + 0x131df] == 0) {
        if (rupee->mPos.z > lbl_80541D88 || rupee->mVel.z > lbl_80541D88) {
            rupee->mVel.z = rupee->mVel.z - lbl_80541DA8;
        } else if (rupee->mPos.z <= lbl_80541D88) {
            rupee->mPos.z = lbl_80541D88;
            if (rupee->mHasLandingSound == 1) {
                fn_801F0D20(this_, RUPY_LANDING_SOUND);
                rupee->mHasLandingSound = 0;
            }
            if ((u8)fn_8032B0A4(this_) != 0) {
                return 0;
            }
            if (rupee->mHasBounced == 0) {
                if (fn_802DEBA0() == 0) {
                    Actor_PlaySound(this_, RUPY_BOUNCE_SOUND, 0);
                }
                rupee->mHasBounced = 1;
                if (rupee->mBouncesStraight == 0) {
                    rupee->mVel.z = 2.0f + (1.0f - 2.0f * rupyRand01());
                    rupee->mVel.x = 0.5f - rupyRand01();
                    rupee->mVel.y = 0.5f - rupyRand01();
                } else {
                    rupee->mVel.z = 2.0f;
                    rupee->mBouncesStraight = 0;
                }
            } else {
                rupee->mVel.z = lbl_80541D88;
                rupee->mVel.y = lbl_80541D88;
                rupee->mVel.x = lbl_80541D88;
                if (rupee->mStaysPlaced != 0) {
                    rupee->mState = RUPY_PLACED;
                } else {
                    rupee->mState = RUPY_REST;
                }
            }
        }
    } else {
        // turn height into y
        if (lbl_80541D88 != rupee->mVel.z) {
            rupee->mVel.y = rupee->mVel.y - rupee->mVel.z;
            rupee->mVel.z = lbl_80541D88;
        }
        if (rupee->mPos.z > lbl_80541D88) {
            rupee->mPos.y = rupee->mPos.y - rupee->mPos.z;
            rupee->mPos.z = lbl_80541D88;
        }
        rupee->mVel.y = rupee->mVel.y + lbl_80541DA8;
        if (rupee->mHitMap == 1 && rupee->mVel.y > lbl_80541D88) {
            if (lbl_80541D88 != rupee->mHitX) {
                rupee->mVel.x = rupee->mVel.x - rupee->mVel.x;
            }
            if (lbl_80541D88 != rupee->mHitY) {
                if (rupee->mHasLandingSound == 1) {
                    fn_801F0D20(this_, RUPY_LANDING_SOUND);
                    rupee->mHasLandingSound = 0;
                }
                if (rupee->mHasBounced == 0) {
                    if (fn_802DEBA0() == 0) {
                        Actor_PlaySound(this_, RUPY_BOUNCE_SOUND, 0);
                    }
                    rupee->mHasBounced = 1;
                    rupee->mVel.z = lbl_80541D88;
                    rupee->mVel.x = 0.5f - rupyRand01();
                    rupee->mVel.y = -2.0f + (1.0f - 2.0f * rupyRand01());
                } else {
                    rupee->mVel.x = lbl_80541D88;
                    rupee->mVel.z = lbl_80541D88;
                    rupee->mVel.y = lbl_80541DB4; // keeps it pressed to the ground
                    if (rupee->mStaysPlaced != 0) {
                        rupee->mState = RUPY_PLACED;
                    } else {
                        rupee->mState = RUPY_REST;
                    }
                }
            }
        }
    }
    return 1;
}

#pragma opt_propagation reset
extern "C" u8 fn_8023A51C(s32 player);       // is the player making an impact (dash into something, heavy blow)?
extern "C" s32 GetPlayerRoom(s32 player);      // the player's room
extern "C" void* fn_8023A478(s32 player);    // where the player's impact is
extern "C" u8 fn_8030C2A8(void* camera, void* pos);   // is pos on screen, 14 pixels or more from the edge?
extern "C" s32 fn_8023A240(void);            // facing of the first player dashing into something, or -1
extern "C" void* GetActorPool(void);
extern "C" s32 Actor_Spawn(void* pool, s32 actorId, s32 room, void* pos, s32 spawnParam);   // creates an actor, returns its handle
extern "C" void* ActorPool_GetByHandle(void* pool, s32 handle);
extern "C" void detach__5ActorFv(void* this_);
extern const f32 lbl_80541DB8;   // 6400 (80 units, squared)
extern const f32 lbl_80541DBC;   // 5
extern const f32 lbl_80541DC0;
extern "C" u8 fn_801F2618(void* a, s32 b, s32 c);
extern void* lbl_8053AB10;
// Bounce a Force Gem when a nearby player triggers it, using the room's viewing angle.
extern "C" void fn_8032B7C0(void* actor) {
    u8* rupee = (u8*)actor;
    bool playerNearby;
    s32 room;
    u16 subtype = *(u16*)(rupee + 0x94);
    if (subtype == RUPY_SPAWN_GHOST || subtype == 0x24) {
        return;
    }
    room = *(s32*)(rupee + 4);
    playerNearby = false;
    u8* roomData = (u8*)GetAreaManager() + 0x10000;
    if (roomData[room + 0x31df] == 0) {
        if (*(s32*)(rupee + 0x230) == RUPY_REST || *(s32*)(rupee + 0x230) == RUPY_PLACED) {
            for (s32 playerIndex = 0; playerIndex < 4; playerIndex++) {
                if (!fn_8023A51C(playerIndex)) continue;
                room = *(s32*)(rupee + 4);
                if (room != GetPlayerRoom(playerIndex)) continue;
                f32* playerPos = (f32*)fn_8023A478(playerIndex);
                f32 dx = playerPos[0] - *(f32*)(rupee + 0xc);
                f32 dy = playerPos[1] - *(f32*)(rupee + 0x10);
                f32 dx2 = dx * dx;
                f32 dy2 = dy * dy;
                if (dx2 + dy2 > lbl_80541DB8) continue;
                playerNearby = true;
                break;
            }
            if (playerNearby && *(f32*)(rupee + 0x14) <= lbl_80541D98) {
                *(f32*)(rupee + 0x44) = lbl_80541DBC;
                switch (fn_8023A240()) {
                case 0:
                    *(JGeometry::TVec3f*)(rupee + 0x3c) = JGeometry::TVec3f(lbl_80541DB0, lbl_80541D88, *(f32*)(rupee + 0x44));
                    break;
                case 1:
                    *(JGeometry::TVec3f*)(rupee + 0x3c) = JGeometry::TVec3f(lbl_80541DA0, lbl_80541D88, *(f32*)(rupee + 0x44));
                    break;
                case 2:
                    *(JGeometry::TVec3f*)(rupee + 0x3c) = JGeometry::TVec3f(lbl_80541D88, lbl_80541DB0, *(f32*)(rupee + 0x44));
                    break;
                case 3:
                    *(JGeometry::TVec3f*)(rupee + 0x3c) = JGeometry::TVec3f(lbl_80541D88, lbl_80541DA0, *(f32*)(rupee + 0x44));
                    break;
                }
                *(s32*)(rupee + 0x260) = 1;
                *(s32*)(rupee + 0x230) = RUPY_FALL;
            }
        }
    } else if (*(s32*)(rupee + 0x230) == RUPY_FALL || *(s32*)(rupee + 0x230) == RUPY_REST || *(s32*)(rupee + 0x230) == RUPY_PLACED) {
        *(f32*)(rupee + 0x28c) = lbl_80541D88;
        *(f32*)(rupee + 0x288) = lbl_80541D88;
        *(f32*)(rupee + 0x284) = lbl_80541D88;
        rupee[0x283] = 1;
        rupee[0x27e] = fn_801F2618(actor, (s32)(rupee + 0x284), 0);
        if (rupee[0x283] == 1) {
            *(JGeometry::TVec3f*)(rupee + 0xc) = *(JGeometry::TVec3f*)(rupee + 0x29c);
        }
        if (*(s32*)(rupee + 0x230) != RUPY_FALL) {
            for (s32 playerIndex = 0; playerIndex < 4; playerIndex++) {
                if (!fn_8023A51C(playerIndex)) continue;
                room = *(s32*)(rupee + 4);
                if (room != GetPlayerRoom(playerIndex)) continue;
                f32* playerPos = (f32*)fn_8023A478(playerIndex);
                f32 dx = playerPos[0] - *(f32*)(rupee + 0xc);
                f32 dy = playerPos[1] - *(f32*)(rupee + 0x10);
                f32 dx2 = dx * dx;
                f32 dy2 = dy * dy;
                if (dx2 + dy2 > lbl_80541DB8) continue;
                playerNearby = true;
                break;
            }
            if (playerNearby && rupee[0x27e] != 0) {
                *(f32*)(rupee + 0x40) = lbl_80541DC0;
                switch (fn_8023A240()) {
                case 0:
                    *(JGeometry::TVec3f*)(rupee + 0x3c) = JGeometry::TVec3f(lbl_80541DA0, *(f32*)(rupee + 0x40), lbl_80541D88);
                    break;
                case 1:
                    *(JGeometry::TVec3f*)(rupee + 0x3c) = JGeometry::TVec3f(lbl_80541DB0, *(f32*)(rupee + 0x40), lbl_80541D88);
                    break;
                case 2:
                    *(JGeometry::TVec3f*)(rupee + 0x3c) = JGeometry::TVec3f(0.0f, *(f32*)(rupee + 0x40), 0.0f);
                    break;
                case 3:
                    *(JGeometry::TVec3f*)(rupee + 0x3c) = JGeometry::TVec3f(0.0f, *(f32*)(rupee + 0x40), 0.0f);
                    break;
                }
                *(s32*)(rupee + 0x260) = 1;
                *(s32*)(rupee + 0x230) = RUPY_FALL;
            }
        }
    }
}
// Update of a hidden rupee (RUPY_HIDDEN_DROP, RUPY_HIDDEN): it waits until a player in the same
// room makes an impact (a dash into something, a heavy blow) within 80 units while the spot is
// on screen, then flies out. RUPY_HIDDEN comes out itself; RUPY_HIDDEN_DROP, or one that hides
// an 'ESRY', creates the new actor and goes away. The SAVED spawn types turn on their switch.
extern "C" void fn_8032BB90(void* this_) {
    Rupy* rupee = (Rupy*)this_;
    s32 room;
    u32 actorId;
    s32 direction;
    s32 player = 0;
    do {
        if (fn_8023A51C(player) != 1) continue;
        room = rupee->mRoom;
        if (room != GetPlayerRoom(player)) continue;
        f32* impactPos = (f32*)fn_8023A478(player);
        JGeometry::TVec2f* rupeePos = (JGeometry::TVec2f*)&rupee->mPos;
        f32 dx = impactPos[0] - rupeePos->x;
        f32 dy = impactPos[1] - rupeePos->y;
        f32 dx2 = dx * dx;
        f32 dy2 = dy * dy;
        if (dx2 + dy2 > lbl_80541DB8) continue;
        // Is it in the camera's view?
        if (fn_8030C2A8(*(void**)((char*)lbl_8053AB10 + 0x24), rupeePos) != 1) continue;

        rupee->mPos.z = lbl_80541DBC;
        if (rupee->mState == RUPY_HIDDEN_DROP || rupee->mEsryVariant != RUPY_ESRY_NONE) {
            // mKind becomes the spawn parameter of the new actor.
            actorId = 'RUPY';
            if (rupee->mEsryVariant != RUPY_ESRY_NONE) {
                actorId = 'ESRY';
                rupee->mKind |= rupee->field_90 & RUPY_PARAM_SWITCH_MASK;
                rupee->mKind |= ESRY_PARAM_FROM_RUPY;
                u16 spawnType = rupee->field_94;
                if (spawnType == RUPY_SPAWN_ESRY_A_SHAKEN || spawnType == RUPY_SPAWN_ESRY_B_SHAKEN) {
                    direction = fn_8023A240();
                } else if (rupee->mEsryVariant == RUPY_ESRY_A) {
                    direction = spawnType - RUPY_SPAWN_ESRY_A_FIRST;
                } else {
                    direction = spawnType - RUPY_SPAWN_ESRY_B_FIRST;
                }
            } else {
                rupee->mKind |= RUPY_PARAM_LANDING_SOUND;
                u16 spawnType = rupee->field_94;
                if (spawnType == RUPY_SPAWN_DROP_SAVED_SHAKEN || spawnType == RUPY_SPAWN_DROP_SHAKEN) {
                    direction = fn_8023A240();
                } else if (spawnType >= RUPY_SPAWN_DROP_SAVED_FIRST && spawnType <= RUPY_SPAWN_DROP_SAVED_LAST) {
                    direction = spawnType - RUPY_SPAWN_DROP_SAVED_FIRST;
                } else {
                    direction = spawnType - RUPY_SPAWN_DROP_FIRST;
                }
            }
            s32 handle = Actor_Spawn(GetActorPool(), actorId, rupee->mRoom, &rupee->mPos, rupee->mKind);
            if (handle >= 0) {
                Actor* spawned = (Actor*)ActorPool_GetByHandle(GetActorPool(), handle);
                switch (direction) {
                case RUPY_FLY_LEFT:
                    *(JGeometry::TVec3f*)&spawned->mVel = JGeometry::TVec3f(lbl_80541DB0, lbl_80541D88, lbl_80541DBC);
                    break;
                case RUPY_FLY_RIGHT:
                    *(JGeometry::TVec3f*)&spawned->mVel = JGeometry::TVec3f(lbl_80541DA0, lbl_80541D88, lbl_80541DBC);
                    break;
                case RUPY_FLY_UP:
                    *(JGeometry::TVec3f*)&spawned->mVel = JGeometry::TVec3f(lbl_80541D88, -lbl_80541DA0, lbl_80541DBC);
                    break;
                case RUPY_FLY_DOWN:
                    *(JGeometry::TVec3f*)&spawned->mVel = JGeometry::TVec3f(lbl_80541D88, lbl_80541DA0, lbl_80541DBC);
                    break;
                }
            }
            detach__5ActorFv(rupee);
        } else {
            if (rupee->field_94 == RUPY_SPAWN_HIDDEN_SAVED_SHAKEN) {
                direction = fn_8023A240();
            } else {
                direction = rupee->field_94 - RUPY_SPAWN_HIDDEN_SAVED_FIRST;
            }
            switch (direction) {
            case RUPY_FLY_LEFT:
                *(JGeometry::TVec3f*)&rupee->mVel = JGeometry::TVec3f(lbl_80541DB0, lbl_80541D88, lbl_80541DBC);
                break;
            case RUPY_FLY_RIGHT:
                *(JGeometry::TVec3f*)&rupee->mVel = JGeometry::TVec3f(lbl_80541DA0, lbl_80541D88, lbl_80541DBC);
                break;
            case RUPY_FLY_UP:
                *(JGeometry::TVec3f*)&rupee->mVel = JGeometry::TVec3f(lbl_80541D88, -lbl_80541DA0, lbl_80541DBC);
                break;
            case RUPY_FLY_DOWN:
                *(JGeometry::TVec3f*)&rupee->mVel = JGeometry::TVec3f(lbl_80541D88, lbl_80541DA0, lbl_80541DBC);
                break;
            }
            if (*((u8*)lbl_8053AAF8 + 0x7e) == 1) {
                rupee->mLifetime = RUPY_SHAKEN_LIFETIME_ALT;
            } else {
                rupee->mLifetime = RUPY_SHAKEN_LIFETIME;
            }
            rupee->mFlagsB0 = RUPY_ACTOR_FLAGS;
            if (rupee->mKind >= RUPY_FIRST_BIG_KIND) {
                rupee->mFlagsB0 = RUPY_ACTOR_FLAGS_BIG;
            }
            rupee->mState = RUPY_FALL;
        }

        u16 spawnType = rupee->field_94;
        if ((spawnType >= RUPY_SPAWN_DROP_SAVED_FIRST && spawnType <= RUPY_SPAWN_DROP_SAVED_LAST) ||
            (spawnType >= RUPY_SPAWN_HIDDEN_SAVED_FIRST && spawnType <= RUPY_SPAWN_HIDDEN_SAVED_LAST) ||
            spawnType == RUPY_SPAWN_DROP_SAVED_SHAKEN || spawnType == RUPY_SPAWN_HIDDEN_SAVED_SHAKEN) {
            rupee->v10(0xff, 1);
        }
        return;
    } while (++player < 4);
}

extern "C" void fn_802F86CC(void* a, void* pos, void* obj, s32 id, DrawRec* rec, f32 sx, f32 sy);
extern "C" void Actor_SyncSpriteToGba(void* h, s32 room, void* pos, s32 id, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
extern "C" void Actor_DrawSprite(void* actor, const char* res, s32 id, DrawRec* rec, s32 p5, f32 a, f32 b);
extern "C" s32 GetPlayerDrawSubLayer(s32 i);
extern "C" s8 GetPlayerDrawLayer(s32 i);
extern const f32 lbl_80541DC4;
extern const f32 lbl_80541DC8;
extern const f32 lbl_80541DCC;
extern const f32 lbl_80541DD0;
#pragma opt_common_subs off
extern "C" void fn_8032BFB0(char* p) {
    s32 big;
    const char* name;
    s32 mode;
    s32 id;
    f32 angle;
    f32 scale;
    s32 st = *(s32*)(p + 0x230);
    if (st == 7) {
        return;
    }
    if (st == 8) {
        return;
    }
    if (st == 0xc) {
        return;
    }
    if (st == 0xe) {
        return;
    }
    if (st == 0x11 || *(u16*)(p + 0x94) == 0x24) {
        return;
    }
    if (st == 0xa) {
        if (lbl_80541D88 == *(f32*)(p + 0x238)) {
            return;
        }
    } else if (st == 0xf || st == 0x10) {
        if (*(s32*)(p + 4) < 8) {
            return;
        }
    }
    name = lbl_80471A28;
    scale = *(f32*)(p + 0x238);
    big = 0;
    if (*(s32*)(p + 0x268) >= 8) {
        name = lbl_80471A3C;
        big = 1;
    }
    DrawRec rec;
    f32 mtx[3][4];
    JGeometry::TVec3<f32> save;
    PSMTXIdentity(mtx);
    angle = *(f32*)(p + 0x23c);
    RupyDrawMtx(mtx, rec, scale, angle);
    st = *(s32*)(p + 0x230);
    if (st == 5 || st == 6) {
        ((u8*)&rec.w10)[3] = (s32)((lbl_80541DC4 * (f32)*(s32*)(p + 0x24c)) / lbl_80541DC8);
        id = *(s32*)(p + 0x254) + lbl_80471948[*(s32*)(p + 0x268)];
        if (*(s32*)(p + 4) >= 8) {
            return;
        }
        void* obj = (*(RupyResMgr**)((u8*)lbl_8053AAF8 + GAME_UI_ARCHIVE))->get('SOB ', name);
        fn_802F86CC(*(void**)((u8*)lbl_8053AB10 + 0x20), p + 0xc, obj, id, &rec, lbl_80541D90, lbl_80541D90);
        return;
    }
    if (*(u16*)(p + 0x94) != 2 && *(s32*)(p + 0x24c) < 0x100 && (*(s32*)(p + 0x24c) & 2) && *(s32*)(p + 4) >= 8) {
        if (((u8*)lbl_8053AAF8)[0x96] != 1) {
            return;
        }
    }
    rec.b1d = 1;
    if (*(s32*)(p + 4) < 8 && *(s32*)(p + 0x24c) < 0xe0) {
        s32 t = *(s32*)(p + 0x24c) % 64;
        if (t > 0x20) {
            f32 a = lbl_80541DCC - (f32)t;
            f32 b = lbl_80541DC4 * a;
            ((u8*)&rec.w10)[3] = (s32)(b * lbl_80541DD0);
        } else {
            f32 a = lbl_80541DC4 * (f32)t;
            ((u8*)&rec.w10)[3] = (s32)(a * lbl_80541DD0);
        }
    }
    if (*(f32*)(p + 0x14) > lbl_80541D88) {
        rec.b1c = 1;
    } else if (*(u16*)(p + 0x94) == 0x23) {
        rec.b1c = -1;
    } else {
        rec.b1c = 0;
    }
    mode = 7;
    if (*(u16*)(p + 0x94) == 0x23) {
        mode = -1;
        ((u8*)&rec.w10)[3] = 0x7f;
        ((u8*)&rec.w10)[0] = 0x7f;
        ((u8*)&rec.w10)[1] = 0x7f;
        ((u8*)&rec.w10)[2] = 0x7f;
    } else if (*(s32*)(p + 0x230) == 3 || *(s32*)(p + 0x230) == 4) {
        if (*(s32*)(p + 0x264) >= 0 && *(s32*)(p + 0x264) <= 3) {
            rec.b1d = GetPlayerDrawSubLayer(*(s32*)(p + 0x264)) + 1;
            rec.b1c = GetPlayerDrawLayer(*(s32*)(p + 0x264));
        }
        mode = -1;
    }
    if (*(s32*)(p + 0x230) == 0xd && *(f32*)(p + 0x14) > lbl_80541D88) {
        rec.w30 = 0x11;
    }
    save = *(JGeometry::TVec3<f32>*)(p + 0xc);
    *(JGeometry::TVec3<f32>*)(p + 0xc) += *(JGeometry::TVec3<f32>*)(p + 0x290);
    Actor_DrawSprite(p, name, *(s32*)(p + 0x254) + lbl_80471948[*(s32*)(p + 0x268)], &rec, mode, lbl_80541D90, lbl_80541D90);
    id = *(s32*)(p + 0x254) + lbl_80471948[*(s32*)(p + 0x268)];
    if (*(s32*)(p + 0x268) >= 8) {
        id = *(s32*)(p + 0x254) + lbl_80471948[*(s32*)(p + 0x268) - 4];
    }
    if (*(s32*)(p + 0x230) == 0xb) {
        Actor_SyncSpriteToGba(*(void**)(p + 0x198), *(s32*)(p + 4), p + 0xc, id, big != 0, 2, -1, 1, 0, 0);
    } else {
        Actor_SyncSpriteToGba(*(void**)(p + 0x198), *(s32*)(p + 4), p + 0xc, id, big != 0, 2, -1, 0, 0, 0);
    }
    *(JGeometry::TVec3<f32>*)(p + 0xc) = save;
}
#pragma opt_common_subs reset
extern const f32 lbl_80541DE0;
extern const f32 lbl_80541DE4;
extern const f32 lbl_80541DE8;
extern const f32 lbl_80541DEC;
extern const f32 lbl_80541DF0;
extern const f32 lbl_80541DF4;
extern const f32 lbl_80541DF8;
extern const f32 lbl_80541E18;
extern "C" u8 fn_801F6758(void* pos, s32 room, f32 r);
extern "C" void fn_8032B7C0(void* p);
extern "C" u8 fn_801F2618(void* a, s32 b, s32 c);
extern "C" void ApproachClamped(void* v, f32 a, f32 b, f32 c);
extern "C" void fn_801F714C(void* a, u16 b, s32 c, s32 d);
extern "C" void fn_8030C210(void* a, void* b);
extern "C" s32 fn_8022F340(s32 a);
extern "C" void Actor_DetachFromArea(void* a);
extern "C" u8 Player_IsEnabled(s32 a);
// Whether a rupee following another one is close enough to merge with it.
static inline bool rupyIsNear(f32 dx, f32 dy) {
    return std::sqrtf(dx * dx + dy * dy) < lbl_80541D98;
}
#pragma opt_propagation off
#pragma opt_lifetimes off
extern "C" void fn_8032C664(u8* p) {
    s32 i;
    s32 room;
    u8* tbl;
    f32 dx;
    f32 dy;
    *(JGeometry::TVec3f*)(p + 0x29c) = *(JGeometry::TVec3f*)(p + 0xc);
    if (*(s32*)(p + 0x230) != 0x11 && *(s32*)(p + 0x230) != 0xf && *(s32*)(p + 0x230) != 0x10) {
        *(JGeometry::TVec3f*)(p + 0xc) += *(JGeometry::TVec3f*)(p + 0x3c);
    }
    if (*(u16*)(p + 0x94) != 1) {
 f32 margin=lbl_80541DE0; void* pos=p+0xc; s32 room=*(s32*)(p+4);
 if (fn_801F6758(pos,room,margin)==1) {
        p[0x11c] = 0;
    }}
    fn_8032B7C0(p);
    switch (*(s32*)(p + 0x230)) {
    case 0x11:
        if (*(s32*)(p + 0x278) <= 0) {
            *(s32*)(p + 0x230) = *(s32*)(p + 0x234);
        }
        (*(s32*)(p + 0x278))--;
        return;
    case 0:
        if (((JGeometry::TVec3f*)(p + 0x3c))->squared() > lbl_80541DE4) {
 const u16* sounds=lbl_80471978;
            SpawnParticleEffect(*(u32*)(p + 4), p + 0xc, lbl_80541DE8, sounds[*(s32*)(p + 0x268)], 0, 0, 0, 0, 1);
        }
        if (*(u16*)(p + 0x94) == 0x22) {
            f32 margin=lbl_80541DEC; void* pos=p+0xc; s32 room=*(s32*)(p+4);
 if (fn_801F6758(pos,room,margin)) {
                *(f32*)(p + 0x3c) = 0.0f;
                *(f32*)(p + 0x40) = 0.0f;
            }
            fn_801F2618(p, 0, 0);
        }
        if (p[0x17d] == 1 && p[0x280] == 1) {
            fn_801F0D20(p, 0x42);
            p[0x280] = 0;
        }
        if ((u8)fn_8032B3F8(p) == 0) {
            break;
        }
        if (p[0x27d] != 0) {
            break;
        }
    case 1:
        if ((u8)fn_8032B0A4(p) != 0) {
            break;
        }
        ApproachClamped(p + 0x298, lbl_80541DF0 * JMath::sincosTable_.mTable[(u16)*(s32*)(p + 0x270) >> 5].first + lbl_80541DB4, lbl_80541DE4, lbl_80541DE4);
{ RupyRandomBits bits1; u32* rng=(u32*)lbl_8053AAF8;
 rng[GAME_RNG_SEED / 4]=rng[GAME_RNG_SEED / 4]*0x19660dU+0x3c6ef35fU;
 bits1.word=(rng[GAME_RNG_SEED / 4]>>9)|0x3f800000U;
        *(s32*)(p + 0x270) += (s32)(lbl_80541DF4 * (bits1.value-1.0f)) + 0x200;
}
        for (i = 0; i < 4; i++) {
            if (fn_80230188(i) == 0) {
                (*(s32*)(p + 0x24c))--;
                break;
            }
        }
        room = *(s32*)(p + 4);
        tbl = (u8*)GetAreaManager() + 0x10000;
        if (tbl[room + 0x31df] != 0) {
            if (p[0x27e] == 0 && *(s32*)(p + 0x230) == 1) {
                *(s32*)(p + 0x230) = 0;
            }
        } else if (*(f32*)(p + 0x14) > 0.0f) {
            *(s32*)(p + 0x230) = 0;
            *(s32*)(p + 0x260) = 1;
        }
        if (*(s32*)(p + 0x24c) <= 0) {
            detach__5ActorFv(p);
        }
        break;
    case 0xf:
        Actor_PlaySound(p, 0x5006d, 0);
        {const u16* sounds=lbl_80471990;
        SpawnParticleEffect(*(u32*)(p + 4), p + 0xc, 1.0f, sounds[*(s32*)(p + 0x268)], 0, 0, 0, 0, 1);
        }
        {const u16* sounds=lbl_804719A8;
        SpawnParticleEffect(*(u32*)(p + 4), p + 0xc, 1.0f, sounds[*(s32*)(p + 0x268)], 0, 0, 0, 0, 1);
        }
        {const u16* sounds=lbl_804719C0;
        SpawnParticleEffect(*(u32*)(p + 4), p + 0xc, 1.0f, sounds[*(s32*)(p + 0x268)], 0, 0, 0, 0, 1);
        }
        *(s32*)(p + 0x230) = 0x10;
    case 0x10: {
        s32 t = *(s32*)(p + 0x274);
        if (t <= 0) {
            if (p[0x27d] != 0) {
                *(s32*)(p + 0x230) = 9;
            } else {
                *(s32*)(p + 0x230) = 0;
                room = *(s32*)(p + 4);
                tbl = (u8*)GetAreaManager() + 0x10000;
                if (tbl[room + 0x31df] == 1) {
                    *(f32*)(p + 0x40) = lbl_80541DB4;
                }
            }
            *(f32*)(p + 0x238) = 1.0f;
            *(s32*)(p + 0xb0) = 0x20000;
            if (*(s32*)(p + 0x268) >= 4) {
                *(s32*)(p + 0xb0) = 0x2000a;
            }
        } else if (t > 0) {
            *(s32*)(p + 0x274) = t - 1;
        }
        break;
    }
    case 2:
        for (i = 0; i < 4; i++) {
            if (fn_80230188(i) == 0) {
                (*(s32*)(p + 0x24c))--;
                break;
            }
        }
        if (fn_801F2618(p, 0, 0) || *(s32*)(p + 0x24c) <= 0) {
            detach__5ActorFv(p);
        }
        break;
    case 3:
        *(f32*)(p + 0x44) = 0.0f;
        *(f32*)(p + 0x40) = 0.0f;
        *(f32*)(p + 0x3c) = 0.0f;
        if (*(s32*)(p + 0x268) >= 4 && *(s32*)(p + 0x264) >= 0 && *(s32*)(p + 4) >= 8 &&
            ((u8*)lbl_8053AAF8)[0x7e] == 1) {
            s32 player=fn_8022F340(*(s32*)(p+0x264)); const s32* messages=lbl_80471A08;
 fn_8043D67C(lbl_8053AED0, messages[*(s32*)(p + 0x268) - 4], player, 0);
        }
        Actor_DetachFromArea(p);
        *(s32*)(p + 0x250) = 0;
        *(f32*)(p + 0x44) = lbl_80541DB4;
        *(s32*)(p + 0x24c) = 0x212;
        *(s32*)(p + 0x230) = 4;
    case 4:
        *(f32*)(p + 0x44) = *(f32*)(p + 0x44) - lbl_80541DAC;
        if (*(f32*)(p + 0x14) <= 0.0f && *(f32*)(p + 0x44) < 0.0f) {
            *(f32*)(p + 0x44) = 0.0f;
            *(f32*)(p + 0x40) = 0.0f;
            *(f32*)(p + 0x3c) = 0.0f;
            *(f32*)(p + 0x14) = 0.0f;
        }
        if (p[0x282] == 0 && *(s32*)(p + 0x264) >= 0) {
            if (Player_IsEnabled(*(s32*)(p + 0x264))) {
                *(f32*)(p + 0xc) = ((f32*)GetPlayerPosition(*(s32*)(p + 0x264)))[0];
                *(f32*)(p + 0x10) = ((f32*)GetPlayerPosition(*(s32*)(p + 0x264)))[1] - lbl_80541DF8;
                *(f32*)(p + 0x14) = ((f32*)GetPlayerPosition(*(s32*)(p + 0x264)))[2];
            }
        } else {
            s32 idx = *(s32*)(p + 0x264);
            if (idx >= 0) {
                u8* o = (u8*)ActorPool_GetByHandle(GetActorPool(), idx);
                if (o != 0) {
                    *(f32*)(p + 0xc) = *(f32*)(o + 0xc);
                    *(f32*)(p + 0x10) = *(f32*)(o + 0x10) - lbl_80541DF8;
                }
            }
        }
        for (i = 0; i < 4; i++) {
            if (fn_80230188(i) == 0) {
                (*(s32*)(p + 0x24c))--;
                break;
            }
        }
        if (*(s32*)(p + 0x24c) <= 0x1f4) {
            p[0x11c] = 0;
        }
        break;
    case 6:
        for (i = 0; i < 4; i++) {
            if (fn_80230188(i) == 0) {
                (*(s32*)(p + 0x24c))--;
                break;
            }
        }
        if (*(s32*)(p + 0x24c) <= 0) {
            detach__5ActorFv(p);
        }
        break;
    case 5:
        detach__5ActorFv(p);
        break;
    case 7:
    case 8:
        fn_8032BB90((char*)p);
        break;
    case 0xb:
        if (*(u16*)(p + 0x94) == 0) {
            *(s32*)(p + 0xb0) = 0x20000;
            if (*(s32*)(p + 0x268) >= 4) {
                *(s32*)(p + 0xb0) = 0x2000a;
            }
            room = *(s32*)(p + 4);
            tbl = (u8*)GetAreaManager() + 0x10000;
            if (tbl[room + 0x31df] != 0 && *(f32*)(p + 0x14) > 0.0f) {
                *(f32*)(p + 0x10) = *(f32*)(p + 0x10) - *(f32*)(p + 0x14);
                *(f32*)(p + 0x14) = 0.0f;
            }
            *(s32*)(p + 0x230) = 0;
        }
        break;
    case 9:
        if (p[0x280] == 1) {
            fn_801F0D20(p, 0x42);
            p[0x280] = 0;
        }
        if ((u8)fn_8032B0A4(p) != 0) {
            break;
        }
        if (*(s32*)(p + 0x274) > 0) {
            (*(s32*)(p + 0x274))--;
        }
        if (*(u16*)(p + 0x94) != 0x23 && *(u16*)(p + 0x94) != 0x24) {
            ApproachClamped(p + 0x298, lbl_80541DF0 * JMath::sincosTable_.mTable[(u16)*(s32*)(p + 0x270) >> 5].first + lbl_80541DB4, lbl_80541DE4, lbl_80541DE4);
{ RupyRandomBits bits2; u32* rng=(u32*)lbl_8053AAF8;
 rng[GAME_RNG_SEED / 4]=rng[GAME_RNG_SEED / 4]*0x19660dU+0x3c6ef35fU;
 bits2.word=(rng[GAME_RNG_SEED / 4]>>9)|0x3f800000U;
            *(s32*)(p + 0x270) += (s32)(lbl_80541DF4 * (bits2.value-1.0f)) + 0x200;
}
        }
        room = *(s32*)(p + 4);
        tbl = (u8*)GetAreaManager() + 0x10000;
        if (tbl[room + 0x31df] != 0 && p[0x27e] == 0) {
            *(s32*)(p + 0x230) = 0;
        }
        break;
    case 0xa:
        if (((RupySlot13*)p)->slot13()) {
            *(s32*)(p + 0x24c) = 0x30c;
            p[0x27d] = 1;
            *(s32*)(p + 0x230) = 0xf;
        }
        break;
    case 0xc:
        if (((RupySlot13*)p)->slot13()) {
            if (*(s32*)(p + 0x268) >= 4) {
                room = *(s32*)(p + 4);
                if (room >= 8) {
                    Actor_CreateByID(GetActorPool(), 0x52534e50, room, p + 0xc, 0, -1, -1);
                }
            }
{ RupyRandomBits bits3; u32* rng=(u32*)lbl_8053AAF8;
 rng[GAME_RNG_SEED / 4]=rng[GAME_RNG_SEED / 4]*0x19660dU+0x3c6ef35fU;
 bits3.word=(rng[GAME_RNG_SEED / 4]>>9)|0x3f800000U;
            *(s32*)(p + 0x250) = (s32)(lbl_80541DFC * (bits3.value-1.0f)) + 0x3c;
}
            if (((u8*)lbl_8053AAF8)[0x7e] == 1) {
                *(s32*)(p + 0x24c) = 0x3d9;
            } else {
                *(s32*)(p + 0x24c) = 0x325;
            }
            *(s32*)(p + 0xb0) = 0x20000;
            if (*(s32*)(p + 0x268) >= 4) {
                *(s32*)(p + 0xb0) = 0x2000a;
            }
            *(s32*)(p + 0x230) = 0;
        }
        break;
    case 0xe:
{ RupyRandomBits bits4; u32* rng=(u32*)lbl_8053AAF8;
 rng[GAME_RNG_SEED / 4]=rng[GAME_RNG_SEED / 4]*0x19660dU+0x3c6ef35fU;
 bits4.word=(rng[GAME_RNG_SEED / 4]>>9)|0x3f800000U;
        *(s32*)(p + 0x250) = (s32)(lbl_80541DFC * (bits4.value-1.0f)) + 0x3c;
}
        if (((u8*)lbl_8053AAF8)[0x7e] == 1) {
            *(s32*)(p + 0x24c) = 0x3d9;
        } else {
            *(s32*)(p + 0x24c) = 0x325;
        }
        *(s32*)(p + 0xb0) = 0x20000;
        if (*(s32*)(p + 0x268) >= 4) {
            *(s32*)(p + 0xb0) = 0x2000a;
        }
        *(s32*)(p + 0x230) = 0;
        break;
    case 0xd: {
        s32 idx = *(s32*)(p + 0x26c);
        if (idx >= 0) {
            u8* o = (u8*)ActorPool_GetByHandle(GetActorPool(), idx);
            if (o == 0 || o[0x11c] == 0) {
                *(s32*)(p + 0x26c) = -1;
                break;
            }
            dy = *(f32*)(p + 0x10) - *(f32*)(p + 0x14) - *(f32*)(o + 0x10);
            dx = *(f32*)(p + 0xc) - *(f32*)(o + 0xc);
            if (rupyIsNear(dx, dy)) {
                s32 j = *(s32*)(o + 0x26c);
                if (j >= 0) {
                    u8* o2 = (u8*)ActorPool_GetByHandle(GetActorPool(), j);
                    if (o2 != 0) {
                        (*(s32*)(o2 + 0x2c0))++;
                    }
                }
                detach__5ActorFv(p);
                break;
            }
{ RupyRandomBits bits5; u32* rng=(u32*)lbl_8053AAF8;
 rng[GAME_RNG_SEED / 4]=rng[GAME_RNG_SEED / 4]*0x19660dU+0x3c6ef35fU;
 bits5.word=(rng[GAME_RNG_SEED / 4]>>9)|0x3f800000U;
            *(s32*)(p + 0x258) += (s32)(lbl_80541DF4 * (bits5.value-1.0f)) + 0x200;
}
            ApproachClamped(p + 0x14, lbl_80541D98 * JMath::sincosTable_.mTable[(u16)*(s32*)(p + 0x258) >> 5].first + lbl_80541DF8, lbl_80541DAC, lbl_80541DBC);
            if (*(f32*)(p + 0x14) < lbl_80541DF8) {
                break;
            }
            fn_801F714C(p + 0x240, (u16)(*(u16*)(p + 0x242) + (s32)(lbl_80541E18 * JMath::atanTable_.atan2_(-dx, -dy))), 1, 0x1000);
            fn_801F714C(p + 0x242, 0, 1, 0x500);
            *(f32*)(p + 0x3c) = lbl_80541DBC * JMath::sincosTable_.sinShort(*(u16*)(p + 0x240));
            *(f32*)(p + 0x40) = lbl_80541DBC * JMath::sincosTable_.cosShort(*(u16*)(p + 0x240));
        } else {
            *(f32*)(p + 0x44) = 0.0f;
            *(f32*)(p + 0x40) = 0.0f;
            *(f32*)(p + 0x3c) = 0.0f;
            *(s32*)(p + 0x230) = 0;
            *(u16*)(p + 0x94) = 0;
        }
        for (i = 0; i < 4; i++) {
            if (fn_80230188(i) == 0) {
                (*(s32*)(p + 0x24c))--;
                break;
            }
        }
        if (*(s32*)(p + 0x24c) <= 0) {
            detach__5ActorFv(p);
        }
        break;
    }
    }
    fn_8032ABE0(p);
    {
        s32 st = *(s32*)(p + 0x230);
        if (st != 7 && st != 8 && st != 0xa && st != 0xc && st != 0xe && *(s32*)(p + 4) < 8 &&
            *(s32*)(p + 0x268) >= 3 && p[0x281] == 0) {
            JGeometry::TVec3f v(*(f32*)(p + 0xc), *(f32*)(p + 0x10) - *(f32*)(p + 0x14), 0.0f);
            fn_8030C210(*(void**)((u8*)lbl_8053AB10 + 0x24), &v);
        }
    }
    (*(s32*)(p + 0x250))--;
    if (*(s32*)(p + 0x250) <= 0) {
        if (*(s32*)(p + 0x24c) >= 0x100) {
            (*(s32*)(p + 0x254))++;
            *(s32*)(p + 0x254) &= 3;
            if (*(s32*)(p + 0x254) == 0) {
{ RupyRandomBits bits6; u32* rng=(u32*)lbl_8053AAF8;
 rng[GAME_RNG_SEED / 4]=rng[GAME_RNG_SEED / 4]*0x19660dU+0x3c6ef35fU;
 bits6.word=(rng[GAME_RNG_SEED / 4]>>9)|0x3f800000U;
                *(s32*)(p + 0x250) = (s32)(lbl_80541DFC * (bits6.value-1.0f)) + 0x3c;
}
            } else {
                *(s32*)(p + 0x250) = 2;
            }
        } else {
            *(s32*)(p + 0x254) = 0;
        }
    }
    if (((u8*)lbl_8053AAF8)[0xfe] == 0 && fn_802DEBA0() == 0) {
        p[0x11c] = 0;
    }
}

#pragma opt_lifetimes reset
#pragma opt_propagation reset
// RUPY: small helpers.
extern const f32 lbl_80541D88;
extern "C" void fn_8032D534(char* p) {
    *(f32*)(p + 0x44) = lbl_80541D88;
    *(f32*)(p + 0x40) = lbl_80541D88;
    *(f32*)(p + 0x3c) = lbl_80541D88;
    if (*(s32*)(p + 0x24c) < 800) {
        *(s32*)(p + 0x24c) = 800;
    }
    *(s32*)(p + 0x230) = 1;
}

extern "C" u32 fn_8032D564(void* p, s32 i) { return lbl_804719D8[i]; }

// NONMATCHING (93.1%): the constant extent copy is scheduled before the
// register saves here, after them in retail.
// fn_8032D578 - RUPY: can the rupee land at pos? Checks the collision map
// first, then the tile type.
struct RupyPt { f32 x, y; };
extern RupyPt lbl_80541D80;
extern u32 lbl_80541D84;
extern "C" u8* fn_8020D58C();
extern "C" u8 fn_8020D6AC(void* slot, s32 room, void* pos, u32 id, RupyPt* ext);
extern "C" u16 getMapCellType(void* pos, s32 room);
extern "C" bool Tile_IsBlockedAt(void* pos, s32 room, s32 a);
extern "C" u8 fn_8032D578(char* p, s32 room, void* pos) {
    RupyPt ext;
    *(u32*)&ext = *(u32*)&lbl_80541D80;
    ((u32*)&ext)[1] = *(u32*)&lbl_80541D84;
    u32 id = *(u32*)(p + 0x198);
    u8* mgr = fn_8020D58C();
    if (fn_8020D6AC(mgr + 4 + mgr[1] * 0x784, room, pos, id, &ext) == 1) {
        return 1;
    }
    bool ok;
    s32 t = getMapCellType(pos, room);
    if (t == 0x3b || t == 0x23) {
        ok = 0;
    } else {
        ok = Tile_IsBlockedAt(pos, room, 0);
    }
    if (!ok) {
        *(u8*)(p + 0x283) = 0;
    }
    return ok;
}

// ---- FlagClear_8032D660.cpp ----
// fn_8032D660(this) - RUPY's (Rupee) vtable slot override. Gated on
// this->0x94 (a halfword) being exactly 0x19 or 0x1a - likely a
// rupee-color/value subtype range. When in that range, makes a
// virtual call through its own vtable slot 13 (byte offset 0x34,
// shared with many other actors); if that call returns true, clears
// this->0x280 (a byte flag - plausibly "is still collectible/active",
// given RUPY's role as a pickup). See
// [[reference_fsa_virtual_dispatch_codegen_trick]] for why this calls
// through a real `virtual` member rather than a manual cast.
struct ActorSlot13 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual u8 slot13();
};

extern "C" void fn_8032D660(void* this_) {
    u16 subtype = *(u16*)((char*)this_ + 0x94);
    if (subtype == 0x19 || subtype == 0x1a) {
        if (((ActorSlot13*)this_)->slot13() != 0) {
            *(u8*)((char*)this_ + 0x280) = 0;
        }
    }
}

extern const f32 lbl_80541DFC;
extern const f32 lbl_80541E1C;
extern const f32 lbl_80541E20;
extern const f32 lbl_80541E24;
extern const f32 lbl_80541E28;
extern const f32 lbl_80541E2C;
extern const f32 lbl_80541E30;
extern const f32 lbl_80541E34;
extern const f32 lbl_80541E38;

extern "C" void fn_8032D6C0(void* this_) {
    u8* p = (u8*)this_;
    s32 room;

    *(u16*)(p + 0x94) = (*(u32*)(p + 0x90) >> 16) & 0xff;
    *(s32*)(p + 0x268) = *(u32*)(p + 0x90) & 0xff;
    *(s32*)(p + 0x24c) = 0;
    *(s32*)(p + 0x250) = 0;
    *(s32*)(p + 0x254) = 0;
    *(u16*)(p + 0x240) = 0;
    *(s32*)(p + 0x258) = 0;
    *(u16*)(p + 0x242) = 0;
    *(s32*)(p + 0x25c) = 0;
    *(u16*)(p + 0x244) = 0;
    *(s32*)(p + 0x260) = 1;
    *(u8*)(p + 0x280) = (*(u32*)(p + 0x90) >> 25) & 1;
    *(u8*)(p + 0x281) = (*(u32*)(p + 0x90) >> 26) & 1;
    *(s32*)(p + 0x278) = (*(u32*)(p + 0x90) >> 8) & 0xff;
    *(s32*)(p + 0x234) = 0x12;
    *(s32*)(p + 0x264) = -1;
    *(f32*)(p + 0x238) = lbl_80541D90;
    *(f32*)(p + 0x23c) = lbl_80541D88;
    *(s32*)(p + 0x250) = (s32)(lbl_80541DFC * rupyInitRand01()) + 0x3c;
    *(f32*)(p + 0x80) = lbl_80541E1C;
    *(f32*)(p + 0x84) = lbl_80541D88;
    *(f32*)(p + 0x88) = lbl_80541D98;
    *(f32*)(p + 0x8c) = lbl_80541E20;
    *(f32*)(p + 0x60) = lbl_80541E24;
    *(f32*)(p + 0x64) = lbl_80541E24;
    *(f32*)(p + 0x68) = lbl_80541E20;
    *(f32*)(p + 0x6c) = lbl_80541E20;
    if (((u8*)lbl_8053AAF8)[0x7e] == 1) {
        *(s32*)(p + 0x24c) = 0x3f2;
    } else {
        *(s32*)(p + 0x24c) = 0x33e;
    }
    *(s32*)(p + 0x248) = 0;
    if (*(s32*)(p + 0x268) >= 8) {
        *(f32*)(p + 0x80) = lbl_80541E24;
        *(f32*)(p + 0x84) = lbl_80541E1C;
        *(f32*)(p + 0x88) = lbl_80541E20;
        *(f32*)(p + 0x8c) = lbl_80541D94;
        *(f32*)(p + 0x60) = lbl_80541E28;
        *(f32*)(p + 0x64) = lbl_80541E28;
        *(f32*)(p + 0x68) = lbl_80541E2C;
        *(f32*)(p + 0x6c) = lbl_80541E2C;
    }
    *(s32*)(p + 0x26c) = -1;
    *(u8*)(p + 0x282) = 0;
    *(u8*)(p + 0x27c) = 1;
    *(u8*)(p + 0x27d) = 0;
    *(u8*)(p + 0x27e) = 0;
    *(f32*)(p + 0x28c) = lbl_80541D88;
    *(f32*)(p + 0x288) = lbl_80541D88;
    *(f32*)(p + 0x284) = lbl_80541D88;
    *(u8*)(p + 0x27f) = (*(u32*)(p + 0x90) >> 24) & 1;
    *(s32*)(p + 0x270) = 0;
    *(f32*)(p + 0x298) = lbl_80541D88;
    *(f32*)(p + 0x294) = lbl_80541D88;
    *(f32*)(p + 0x290) = lbl_80541D88;
    *(s32*)(p + 0x274) = 0;
    *(JGeometry::TVec3f*)(p + 0x29c) = *(JGeometry::TVec3f*)(p + 0xc);
    *(u8*)(p + 0x283) = 0;

    switch (*(u16*)(p + 0x94)) {
    case 0:
    case 34:
        *(s32*)(p + 0xb0) = 0x20000;
        if (*(s32*)(p + 0x268) >= 4) {
            *(s32*)(p + 0xb0) = 0x2000a;
        }
        room = *(s32*)(p + 0x4);
        {
            u8* tbl = (u8*)GetAreaManager() + 0x10000;
            if (tbl[room + 0x31df] == 1) {
                *(f32*)(p + 0x10) = *(f32*)(p + 0x10) - *(f32*)(p + 0x14);
                *(f32*)(p + 0x14) = lbl_80541D88;
                *(f32*)(p + 0x40) = *(f32*)(p + 0x40) - *(f32*)(p + 0x44);
                *(f32*)(p + 0x44) = lbl_80541D88;
            }
        }
        *(s32*)(p + 0x230) = 0;
        break;
    case 1:
        *(s32*)(p + 0x230) = 0xb;
        break;
    case 2:
        *(s32*)(p + 0x24c) = 0x12c;
        *(f32*)(p + 0x80) = lbl_80541E1C;
        *(f32*)(p + 0x84) = lbl_80541E1C;
        *(f32*)(p + 0x88) = lbl_80541D98;
        *(f32*)(p + 0x8c) = lbl_80541D98;
        *(f32*)(p + 0x14) = *(f32*)(p + 0x14) + lbl_80541D98;
        *(f32*)(p + 0x10) = *(f32*)(p + 0x10) + lbl_80541D98;
        *(s32*)(p + 0x230) = 2;
        break;
    case 3:
        *(s32*)(p + 0xb0) = 0x20000;
        if (*(s32*)(p + 0x268) >= 4) {
            *(s32*)(p + 0xb0) = 0x2000a;
        }
        room = *(s32*)(p + 0x4);
        {
            u8* tbl = (u8*)GetAreaManager() + 0x10000;
            if (tbl[room + 0x31df] == 1) {
                *(f32*)(p + 0x40) = lbl_80541DB4;
            }
        }
        *(s32*)(p + 0x24c) = 0x30c;
        *(u8*)(p + 0x27d) = 1;
        *(s32*)(p + 0x230) = 9;
        break;
    case 21:
    case 22:
    case 23:
    case 24:
    case 33:
        *(s32*)(p + 0x248) = 2;
        /* fall through */
    case 12:
    case 13:
    case 14:
    case 15:
    case 31:
        if (((ActorSlot13*)this_)->slot13() != 0) {
            detach__5ActorFv(this_);
            return;
        }
        *(s32*)(p + 0x24c) = 0;
        *(s32*)(p + 0x230) = 8;
        *(u8*)(p + 0x280) = 1;
        break;
    case 17:
    case 18:
    case 19:
    case 20:
    case 32:
        *(s32*)(p + 0x248) = 1;
        /* fall through */
    case 4:
    case 5:
    case 6:
    case 7:
    case 29:
        if (((ActorSlot13*)this_)->slot13() != 0) {
            detach__5ActorFv(this_);
            return;
        }
        /* fall through */
    case 8:
    case 9:
    case 10:
    case 11:
    case 30:
        *(s32*)(p + 0x24c) = 0;
        *(s32*)(p + 0x230) = 7;
        *(u8*)(p + 0x280) = 1;
        break;
    case 25:
    case 26:
        *(f32*)(p + 0x238) = lbl_80541D88;
        *(u8*)(p + 0x280) = 1;
        *(s32*)(p + 0x274) = 0xa;
        if (((ActorSlot13*)this_)->slot13() != 0 && *(u16*)(p + 0x94) == 0x1a) {
            *(f32*)(p + 0x238) = lbl_80541D90;
        }
        *(s32*)(p + 0x230) = 0xa;
        break;
    case 16:
        if (((ActorSlot13*)this_)->slot13() != 0) {
            detach__5ActorFv(this_);
            return;
        }
        *(f32*)(p + 0x14) = lbl_80541E30;
        *(u8*)(p + 0x280) = 1;
        *(s32*)(p + 0x230) = 0xc;
        break;
    case 27:
        if (!(*(u32*)(p + 0x198) & 1)) {
            *(s16*)(p + 0x242) = (s16)(rupyInitRand01() * lbl_80541E34 + lbl_80541E34);
        } else {
            *(s16*)(p + 0x242) = (s16)(lbl_80541E38 - lbl_80541E34 * rupyInitRand01());
        }
        if (((u8*)lbl_8053AAF8)[0x7e] == 1) {
            *(s32*)(p + 0x24c) = 0x3f2;
        } else {
            *(s32*)(p + 0x24c) = 0x33e;
        }
        *(s32*)(p + 0x230) = 0xd;
        break;
    case 28:
        *(f32*)(p + 0x14) = lbl_80541E30;
        *(s32*)(p + 0x230) = 0xe;
        if (*(s32*)(p + 0x268) >= 4) {
            room = *(s32*)(p + 0x4);
            if (room >= 8) {
                Actor_CreateByID(GetActorPool(), 0x52534e50, room, p + 0xc, 0, -1, -1);
            }
        }
        break;
    case 35:
    case 36:
        *(s32*)(p + 0x24c) = 0x30c;
        *(u8*)(p + 0x27d) = 1;
        *(s32*)(p + 0x230) = 9;
        break;
    case 37:
        *(s32*)(p + 0x274) = 0xa;
        *(s32*)(p + 0x24c) = 0x30c;
        *(u8*)(p + 0x27d) = 1;
        *(s32*)(p + 0x230) = 0;
        break;
    case 38:
        if (((u8*)lbl_8053AAF8)[0x7e] == 1) {
            *(s32*)(p + 0x24c) = 0x3d9;
        } else {
            *(s32*)(p + 0x24c) = 0x325;
        }
        *(s32*)(p + 0x274) = 0xa;
        room = *(s32*)(p + 0x4);
        {
            u8* tbl = (u8*)GetAreaManager() + 0x10000;
            if (tbl[room + 0x31df] == 1) {
                *(f32*)(p + 0x10) = *(f32*)(p + 0x10) - *(f32*)(p + 0x14);
                *(f32*)(p + 0x14) = lbl_80541D88;
                *(f32*)(p + 0x40) = *(f32*)(p + 0x40) - *(f32*)(p + 0x44);
                *(f32*)(p + 0x44) = lbl_80541D88;
            }
        }
        *(s32*)(p + 0x230) = 0xf;
        break;
    default:
        break;
    }

    if (*(s32*)(p + 0x278) > 0) {
        *(s32*)(p + 0x234) = *(s32*)(p + 0x230);
        *(s32*)(p + 0x230) = 0x11;
    }
    if (((u8*)lbl_8053AAF8)[0x7f] == 0) {
        detach__5ActorFv(this_);
    } else {
        *(u8*)(p + 0x194) = 1;
    }
}

// Shared JAudio pool __sinit (docs/game/sinit_pools.md). Drop the ESD
// macros/typedefs that clash with the JSystem headers first.
#undef ALIGN_NEXT
#undef ALIGN_PREV
#undef ARRAY_SIZE
#undef ASM
#undef ATTRIBUTE_ALIGN
#undef IS_ALIGNED
#undef IS_NOT_ALIGNED
#undef MACROS_H
#undef MAX
#undef MIN
#undef NULL
#define NULL 0
#define unknown jsys_unknown
#include "JSystem/JAudio/JASFakeMatchFSA.h"
