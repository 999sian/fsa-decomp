#include "Game/RegionalOffsets.h"
#include "types.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JMath/JMath.h"

extern "C" char lbl_80465D60[];
extern "C" const f32 lbl_8053D1D0;
extern "C" const f32 lbl_8053D1D4;
extern "C" void Actor_DrawSprite(void* this_, const char* str, s32 a, s32 b, s32 c, f32 f1, f32 f2);
extern "C" void fn_8014DCD4(u8* this_) {
    Actor_DrawSprite(this_, lbl_80465D60, *(s32*)(this_ + 0x264) + 0x2b, 0, 7, 1.0f, 1.0f);
}

extern "C" void* GetActorPool(void);
extern "C" void* ActorPool_GetByHandle(void* reg, s32 id);
extern "C" s32 Actor_PlaySound(void* a, u32 code, u32 z);
extern "C" f32 lbl_8053D1EC;
extern "C" const f32 lbl_8053D1DC;
extern "C" const f32 lbl_8053D210;
extern "C" const f32 lbl_8053D21C;
extern "C" const f32 lbl_8053D250;
extern "C" const f32 lbl_8053D254;

struct HinoRandom {
    u32 seed;
    f32 get_ufloat_1() {
        union { f32 f; u32 s; } out;
        seed = seed * 0x19660d + 0x3c6ef35f;
        out.s = (seed >> 9) | 0x3f800000;
        return out.f - lbl_8053D1D0;
    }
};
struct HinoGame { u8 pad[GAME_RNG_SEED]; HinoRandom rnd; };
extern HinoGame* lbl_8053AAF8;

// Same draw as HinoRandom::get_ufloat_1, written with a bit-cast temporary.
static inline f32 hinoRandF() {
    HinoRandom* r = &lbl_8053AAF8->rnd;
    r->seed = r->seed * 0x19660d + 0x3c6ef35f;
    u32 bits = (r->seed >> 9) | 0x3f800000u;
    return *(f32*)&bits - lbl_8053D1D0;
}
static inline f32 hinoRandF2() {
    u32* seed = (u32*)((u8*)lbl_8053AAF8 + GAME_RNG_SEED);
    *seed = *seed * 0x19660d + 0x3c6ef35f;
    u32 bits = (*seed >> 9) | 0x3f800000u;
    return *(f32*)&bits - lbl_8053D1D0;
}
struct HinoRandom2 {
    u32 seed;
    f32 get() {
        seed = 0x19660d * seed + 0x3c6ef35f;
        u32 bits = (seed >> 9) | 0x3f800000u;
        return *(f32*)&bits - lbl_8053D1D0;
    }
};
#define HINO_RAND3() (((HinoRandom2*)((u8*)lbl_8053AAF8 + GAME_RNG_SEED))->get())

struct HinoRect {
    f32 x0;
    f32 y0;
    f32 x1;
    f32 y1;
};

struct HinoActor {
    /* 0x000 */ void* vtbl;
    /* 0x004 */ s32 mRoom;
    /* 0x008 */ u8 pad008[4];
    /* 0x00C */ JGeometry::TVec3f mPos;
    /* 0x018 */ u8 pad018[0x24];
    /* 0x03C */ JGeometry::TVec3f mVel;
    /* 0x048 */ u8 pad048[0x48];
    /* 0x090 */ u32 mSpawnParam;
    /* 0x094 */ u8 pad094[4];
    /* 0x098 */ s32 mDir;
    /* 0x09C */ s32 mHitActorId;
    /* 0x0A0 */ u8 pad0A0[0x10];
    /* 0x0B0 */ u32 mFieldB0;
    /* 0x0B4 */ u8 pad0B4[8];
    /* 0x0BC */ s32 mFieldBC;
    /* 0x0C0 */ u8 pad0C0[0x48];
    /* 0x108 */ s32 mPriority;
    /* 0x10C */ u8 pad10C[8];
    /* 0x114 */ s32 mHitType;
    /* 0x118 */ u8 pad118[0x80];
    /* 0x198 */ s32 mField198;
    /* 0x19C */ u8 pad19C[0x94];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 mTimer0;
    /* 0x238 */ s32 mTimer1;
    /* 0x23C */ s32 mTimer2;
    /* 0x240 */ s32 mTimer3;
    /* 0x244 */ s32 mTimer4;
    /* 0x248 */ s32 mStep;
    /* 0x24C */ s32 mCount;
    /* 0x250 */ s32 mChildId;
    /* 0x254 */ s32 mGrabId;
    /* 0x258 */ s32 mField258;
    /* 0x25C */ s32 mField25C;
    /* 0x260 */ s32 mField260;
    /* 0x264 */ s32 mAnim;
    /* 0x268 */ s32 mTargetId;
    /* 0x26C */ u16 mAngle;
    /* 0x26E */ u16 mThrowAngle;
    /* 0x270 */ JGeometry::TVec3f mMove;
    /* 0x27C */ JGeometry::TVec3f mThrow;
};

extern "C" s32 lbl_8049F840[];
static s32 sRupeeValues[8] = { 1, 5, 20, 50, 100, 150, 200, 300 };
static s32 sWalkAnims[10] = { 0, 1, 2, 3, 28, 4, 5, 6, 7, 29 };
static s32 sWalkTimes[5] = { 8, 15, 8, 15, 8 };
static s32 sNoticeAnims[4] = { 20, 21, 22, 23 };
static s32 sThrowAnims[22] = { 16, 17, 16, 17, 16, 17, 16, 17, 9, 2, 25, 18, 19, 18, 19, 18, 19, 18, 19, 13, 6, 27 };
static s32 sThrowTimes[11] = { 7, 7, 7, 7, 7, 7, 7, 7, 2, 2, 10 };
static s32 sChaseAnims[12] = { 8, 9, 10, 11, 10, 9, 12, 13, 14, 15, 14, 13 };
static s32 sChaseTimes[6] = { 5, 2, 2, 5, 2, 2 };
static s32 sGrabAnims[10] = { 16, 17, 9, 2, 25, 18, 19, 13, 6, 27 };
static s32 sGrabTimes[5] = { 14, 14, 2, 2, 10 };
extern "C" f32 lbl_8053D1E0;
extern "C" f32 lbl_8053D1E4;
extern "C" f32 lbl_8053D1E8;
extern "C" const f32 lbl_8053D1D8;
extern "C" const f32 lbl_8053D1F0;
extern "C" const f32 lbl_8053D1F4;
extern "C" const f32 lbl_8053D1F8;
extern "C" const f32 lbl_8053D1FC;
extern "C" const f32 lbl_8053D200;
extern "C" const f32 lbl_8053D204;
extern "C" const f32 lbl_8053D208;
extern "C" const f32 lbl_8053D20C;
extern "C" const f32 lbl_8053D214;
extern "C" const f32 lbl_8053D218;
extern "C" const f32 lbl_8053D220;
extern "C" const f32 lbl_8053D224;
extern "C" const f32 lbl_8053D228;
extern "C" const f32 lbl_8053D22C;
extern "C" const f32 lbl_8053D230;
extern "C" const f32 lbl_8053D234;
extern "C" const f32 lbl_8053D238;
extern "C" const f32 lbl_8053D23C;
extern "C" const f32 lbl_8053D240;
extern "C" void* GetPlayerPosition(s32 i);
extern "C" u8 fn_801F2618(void* this_, void* out, s32 a);
extern "C" int fn_8022F784(int index, int a0, const JGeometry::TVec3<f32>& a1);
extern "C" s32 fn_801F3D94(void* a, u8 b);
extern "C" void Actor_FindNearestPlayer(void*, s32, u16*, s32*, f32*, s32*, s32, s32);
extern "C" u8 fn_801F2DB4(void* this_, u32 a, u32 b, void* c);
extern "C" u8 fn_801F2FAC(void* a);
extern "C" s32 Actor_FindOverlappingPlayer(void*, s32, s32, s32, s32);
extern "C" void ApproachClamped(f32* p, f32 a, f32 b, f32 c);
extern "C" s32 fn_80237774(s32 i);
extern "C" s32 fn_80236228(s32 i);
extern "C" u8 fn_80236BEC(s32 i);
extern "C" void fn_801F2B7C(void* this_, s32 a, s32 b, s32 c);
extern "C" u8 fn_801F6758(void*, f32, s32);
extern "C" void* GetAreaManager(void);
extern "C" void* fn_8022C5EC(s32 i, s32 a);
extern "C" s32 Actor_Spawn(void* mgr, u32 tag, s32 room, void* pos, s32 n);
extern "C" void fn_802362C4(s32 i, s32 n);
extern "C" u8 fn_80236B50(s32 i);
extern "C" u8 fn_80230188(s32 i);
extern "C" u8 fn_8022DCD8(s32 i);
extern "C" u8 fn_8022F478(s32 i);
extern "C" u8 fn_8022D534(s32 i);
extern "C" u8 fn_8022F8AC(s32 i, s32 a);
extern "C" u8 fn_8022F948(s32 i, s32 a);
extern "C" void fn_8022F820(s32 i, s32 a, void* pos);
extern "C" s16 DirectionToAngle(s32 dir);
extern "C" s32 Actor_CreateByID(void* mgr, u32 id, s32 room, void* pos, u32 param, s32 a, s32 b);

static inline HinoRect* hinoRoomRect(s32 room) {
    u8* mgr = (u8*)GetAreaManager();
    if (room < 8) {
        return (HinoRect*)(mgr + 0xcc);
    }
    return (HinoRect*)(mgr + 0xdc);
}

static inline HinoRect hinoGetRoomRect(s32 room) {
    u8* mgr = (u8*)GetAreaManager();
    HinoRect* rect;
    if (room < 8) {
        rect = (HinoRect*)(mgr + 0xcc);
    } else {
        rect = (HinoRect*)(mgr + 0xdc);
    }
    return *rect;
}

static inline int hinoReleaseGrabbed(HinoActor* self) {
    JGeometry::TVec3f v;
    f32 oz;
    f32 oy;
    f32 ox;
    v.z = lbl_8053D1D4;
    v.y = lbl_8053D1D4;
    v.x = lbl_8053D1D4;
    if (self->mDir == 2) {
        v.x = lbl_8053D1D4;
        v.y = lbl_8053D1E0;
        v.z = lbl_8053D1D4;
    } else {
        v.x = lbl_8053D1D4;
        v.y = lbl_8053D1E4;
        v.z = lbl_8053D1D4;
    }
    if (self->mGrabId >= 0) {
        ox = self->mPos.x;
        oy = self->mPos.y;
        oz = self->mPos.z;
        f32* t = (f32*)GetPlayerPosition(self->mGrabId);
        self->mPos.x = t[0];
        self->mPos.y = t[1];
        self->mPos.z = t[2];
        if (fn_801F2618(self, 0, 0)) {
            f32 ang = JMath::atanTable_.atan2_(ox - self->mPos.x, oy - self->mPos.y);
            s32 idx = (s32)(ang * lbl_8053D1E8);
            v.x = lbl_8053D1EC * JMath::sincosTable_.sinShort(idx);
            v.y = lbl_8053D1EC * JMath::sincosTable_.cosShort(idx);
        }
        self->mPos.x = ox;
        self->mPos.y = oy;
        self->mPos.z = oz;
        if ((u8)fn_8022F784(self->mGrabId, self->mField198, v)) {
            return 1;
        }
    }
    return 0;
}

static inline f32 hinoRandom() {
    return lbl_8053AAF8->rnd.get_ufloat_1();
}

struct HinoGameRandom {
    u8 pad[GAME_RNG_SEED];
    JMath::TRandom_fast_ rnd;
};
#define HINO_RANDOM() (((HinoGameRandom*)lbl_8053AAF8)->rnd.get_ufloat_1())

static inline s16 hinoDirAngle(s32 dir) {
    return (u16)(dir << 15);
}

static inline bool hinoThrowGrabbed(HinoActor* self) {
    JGeometry::TVec3f v;
    v.z = lbl_8053D1D4;
    v.y = lbl_8053D1D4;
    v.x = lbl_8053D1D4;
    if (self->mDir == 2) {
        v.x = lbl_8053D1D4;
        v.y = lbl_8053D1E0;
        v.z = lbl_8053D1D4;
    } else {
        v.x = lbl_8053D1D4;
        v.y = lbl_8053D1E4;
        v.z = lbl_8053D1D4;
    }
    if (self->mGrabId >= 0) {
        f32 ox = self->mPos.x;
        f32 oy = self->mPos.y;
        f32 oz = self->mPos.z;
        f32* t = (f32*)GetPlayerPosition(self->mGrabId);
        self->mPos.x = t[0];
        self->mPos.y = t[1];
        self->mPos.z = t[2];
        if (fn_801F2618(self, 0, 0)) {
            f32 ang = JMath::atanTable_.atan2_(ox - self->mPos.x, oy - self->mPos.y);
            s32 idx = (s32)(ang * lbl_8053D1E8);
            v.x = lbl_8053D1EC * JMath::sincosTable_.sinShort(idx);
            v.y = lbl_8053D1EC * JMath::sincosTable_.cosShort(idx);
        }
        self->mPos.x = ox;
        self->mPos.y = oy;
        self->mPos.z = oz;
        if ((u8)fn_8022F784(self->mGrabId, self->mField198, v)) {
            return true;
        }
    }
    return false;
}

extern "C" void fn_8014DD14(HinoActor* self) {
    JGeometry::TVec3f pos;
    JGeometry::TVec3f vel;
    s32 dir;
    f32 dist;
    s32 id;
    u8 touched;
    u8 hit;
    u8 blocked;
    s32 dead;
    s32 base;
    pos = self->mPos;
    dir = 0;
    dist = 0.0f;
    if (self->mSpawnParam == 1) {
        if (self->mPos.z > 0.0f) {
            if (0.0f != self->mVel.z) {
                self->mVel.z -= 1.0f;
                if (self->mVel.z < -10.0f) {
                    self->mVel.z = -10.0f;
                }
                self->mPos.add(self->mVel);
            }
            return;
        }
        self->mPos.z = 0.0f;
        self->mVel.z = 0.0f;
        self->mVel.y = 0.0f;
        self->mVel.x = 0.0f;
        self->mFieldB0 = 0x9042012;
        self->mSpawnParam = 0;
    }

    vel.x = self->mVel.x;
    vel.y = self->mVel.y;
    vel.z = self->mVel.z;
    dead = 1;
    if (self->mPriority > 0) {
        dead = 0;
    }
    if (fn_801F3D94(self, dead) != 0 && self->mPriority <= 0) {
        fn_801F2618(self, 0, 0);
        return;
    }

    Actor_FindNearestPlayer(self, self->mField198, 0, &dir, &dist, &self->mTargetId, 0, 0);
    id = self->mHitActorId;
    touched = 0;
    vel.x = self->mVel.x;
    vel.y = self->mVel.y;
    vel.z = self->mVel.z;
    if (id >= 0) {
        u8* other = (u8*)ActorPool_GetByHandle(GetActorPool(), id);
        if (other != 0) {
            touched = 1;
            if (*(u32*)(other + 0x1a0) == 'BOYO') {
                self->mVel.x *= lbl_8053D1DC;
                self->mVel.y *= lbl_8053D1DC;
            }
        }
    }

    if (fn_801F2DB4(self, 'HBMB', 'NULL', 0) || fn_801F2FAC(self) || touched == 1) {
        self->mFieldBC = 3;
        if (self->mPriority > 0) {
            self->mVel.x = vel.x;
            self->mVel.y = vel.y;
            self->mVel.z = vel.z;
        }
        if (self->mState == 9) {
            if (hinoReleaseGrabbed(self)) {
                self->mGrabId = -1;
                self->mCount = 0;
                self->mDir ^= 1;
                self->mStep = 4;
                self->mTimer0 = 8;
                self->mState = 1;
            }
        }
        Actor_FindOverlappingPlayer(self, 0, 0, 1, -1);
        if (self->mState == 7) {
            id = self->mChildId;
            if (id >= 0) {
                u8* p = (u8*)ActorPool_GetByHandle(GetActorPool(), id);
                if (p != 0) {
                    vel.y = 0.0f;
                    vel.x = 0.0f;
                    vel.z = 0.0f;
                    vel.z = lbl_8053D1EC;
                    *(JGeometry::TVec3f*)(p + 0x3c) = vel;
                    Actor_PlaySound(self, 0x40008, 0);
                }
            }
            if (self->mField258 == 0) {
                self->mField258 = 1;
                if (dir != self->mDir) {
                    self->mDir ^= 1;
                    dir = self->mDir;
                    self->mStep = 4;
                    self->mTimer0 = 8;
                }
                self->mCount = 0;
                self->mState = 1;
            }
        } else if (self->mState == 1) {
            if (self->mField258 == 0) {
                self->mField258 = 1;
                if (dir != self->mDir) {
                    self->mDir ^= 1;
                    dir = self->mDir;
                    self->mStep = 4;
                    self->mTimer0 = 8;
                }
            }
        }
        self->mMove.z = lbl_8053D1D4;
        self->mMove.y = lbl_8053D1D4;
        self->mMove.x = lbl_8053D1D4;
    }

    ApproachClamped(&self->mVel.x, self->mMove.x, lbl_8053D1F0, lbl_8053D1D0);
    ApproachClamped(&self->mVel.y, self->mMove.y, lbl_8053D1F0, lbl_8053D1D0);
    self->mPos.add(self->mVel);

    if (self->mTimer3 == 0 && self->mTargetId >= 0 && dist < lbl_8053D1F4 &&
        fn_80237774(self->mTargetId) > 0 && fn_80236228(self->mTargetId) > 0 &&
        !fn_80236BEC(self->mTargetId) && self->mState == 5 && self->mState != 9) {
        self->mGrabId = self->mTargetId;
        self->mFieldBC = 4;
        self->mState = 8;
    }

    if (self->mState != 8 && self->mState != 9) {
        if (self->mState == 5) {
            fn_801F2B7C(self, 4, -1, 3);
        } else {
            fn_801F2B7C(self, self->mHitType, -1, 1);
        }
    }

    hit = fn_801F2618(self, 0, 0);
    blocked = hit;
    switch (self->mState) {
    case 0:
        self->mStep = 0;
        self->mCount = 0;
        self->mField258 = 0;
        self->mState = 1;
    case 1:
        if (hit) {
            self->mDir ^= 1;
            self->mMove.z = lbl_8053D1D4;
            self->mMove.y = lbl_8053D1D4;
            self->mMove.x = lbl_8053D1D4;
            self->mVel.x = lbl_8053D1D4;
            self->mVel.y = lbl_8053D1D4;
            self->mStep = 4;
            self->mTimer0 = 8;
        }
        if (self->mTimer0 == 0) {
            self->mStep++;
            self->mStep &= 3;
            Actor_PlaySound(self, 0x400a4, 0);
            self->mMove.z = lbl_8053D1D4;
            self->mMove.y = lbl_8053D1D4;
            self->mMove.x = lbl_8053D1D4;
            if ((self->mStep & 1) == 0) {
                s16 ang = (s16)((self->mDir & 1) << 15);
                self->mMove.x = lbl_8053D1F8 * JMath::sincosTable_.sinShort(ang);
                if (self->mStep == 0) {
                    self->mCount++;
                    if (self->mCount > 2) {
                        ang += (s16)(lbl_8053D1FC - lbl_8053D200 * lbl_8053AAF8->rnd.get_ufloat_1());
                        self->mCount = 0;
                    }
                }
                self->mMove.y = lbl_8053D1F8 * JMath::sincosTable_.cosShort(ang);
            }
            self->mTimer0 = sWalkTimes[self->mStep];
        }
        base = (self->mDir == 2) ? 0 : 5;
        self->mAnim = sWalkAnims[base + self->mStep];
        if (self->mAnim != 0x1c && self->mAnim != 0x1d) {
            if ((self->mTimer3 == 0 && dir == self->mDir && dist < lbl_8053D204) || self->mField258 != 0) {
                self->mField258 = 0;
                if (dist > lbl_8053D208 && lbl_8053AAF8->rnd.get_ufloat_1() < lbl_8053D1DC) {
                    self->mCount = 0;
                    self->mState = 6;
                } else {
                    self->mState = 2;
                }
            }
        }
        break;
    case 2:
        self->mTimer0 = 5;
        self->mStep = 0;
        self->mCount = 0;
        self->mMove.z = lbl_8053D1D4;
        self->mMove.y = lbl_8053D1D4;
        self->mMove.x = lbl_8053D1D4;
        self->mVel.x = lbl_8053D1D4;
        self->mVel.y = lbl_8053D1D4;
        Actor_PlaySound(self, 0x40092, 0);
        self->mState = 3;
    case 3:
        if (self->mTimer0 == 0) {
            self->mTimer0 = 5;
            self->mStep++;
            self->mStep &= 1;
            if (self->mStep == 0) {
                self->mCount++;
                if (self->mCount > 3) {
                    self->mState = 4;
                }
            }
        }
        base = (self->mDir == 2) ? 0 : 2;
        self->mAnim = sNoticeAnims[base + self->mStep];
        break;
    case 4:
        self->mTimer0 = 0;
        self->mStep = 0;
        self->mCount = 0;
        self->mMove.z = lbl_8053D1D4;
        self->mMove.y = lbl_8053D1D4;
        self->mMove.x = lbl_8053D1D4;
        self->mVel.x = lbl_8053D1D4;
        self->mVel.y = lbl_8053D1D4;
        Actor_FindNearestPlayer(self, self->mField198, &self->mAngle, &dir, &dist, 0, self->mTargetId, 2);
        if (dir == -1) {
            blocked = 1;
        } else {
            if (self->mAngle > 0x4000 && self->mAngle < 0xc000) {
                self->mDir = 3;
            } else {
                self->mDir = 2;
            }
            self->mTimer2 = 70;
            self->mState = 5;
        }
    case 5:
        if (self->mTimer2 == 0 || blocked) {
            self->mTimer0 = 0;
            if (lbl_8053AAF8->rnd.get_ufloat_1() < lbl_8053D1DC) {
                self->mDir ^= 1;
                self->mStep = 4;
                self->mTimer0 = 8;
            }
            self->mCount = 0;
            self->mTimer3 = 100;
            self->mMove.z = lbl_8053D1D4;
            self->mMove.y = lbl_8053D1D4;
            self->mMove.x = lbl_8053D1D4;
            self->mVel.x = lbl_8053D1D4;
            self->mVel.y = lbl_8053D1D4;
            self->mState = 1;
            break;
        }
        self->mMove.x = lbl_8053D20C * JMath::sincosTable_.sinShort(self->mAngle);
        self->mMove.y = lbl_8053D20C * JMath::sincosTable_.cosShort(self->mAngle);
        if (self->mTimer0 == 0) {
            self->mStep++;
            if (self->mStep > 5) {
                Actor_PlaySound(self, 0x40093, 0);
                self->mStep = 0;
            }
            self->mTimer0 = sChaseTimes[self->mStep];
        }
        base = (self->mDir == 2) ? 0 : 6;
        self->mAnim = sChaseAnims[base + self->mStep];
        break;
    case 6:
        self->mStep = 0;
        self->mChildId = -1;
        self->mTimer0 = sThrowTimes[self->mStep];
        self->mMove.z = lbl_8053D1D4;
        self->mMove.y = lbl_8053D1D4;
        self->mMove.x = lbl_8053D1D4;
        self->mVel.x = lbl_8053D1D4;
        self->mVel.y = lbl_8053D1D4;
        Actor_FindNearestPlayer(self, self->mField198, &self->mAngle, &dir, &dist, &self->mTargetId, 0, 0);
        self->mState = 7;
    case 7:
        if (self->mTimer0 == 0) {
            if (self->mStep == 0) {
                pos.x = self->mPos.x;
                pos.y = self->mPos.y;
                pos.z = self->mPos.z;
                if (self->mDir == 2) {
                    pos.x += lbl_8053D210;
                    pos.y += lbl_8053D214;
                    pos.z += lbl_8053D218;
                } else {
                    pos.x += lbl_8053D21C;
                    pos.y += lbl_8053D220;
                    pos.z += lbl_8053D1E0;
                }
                self->mChildId = Actor_CreateByID(GetActorPool(), 'OIWA', self->mRoom, &pos, 1, -1, -1);
            }
            self->mStep++;
            if (self->mStep == 8) {
                u8* rock = (u8*)ActorPool_GetByHandle(GetActorPool(), self->mChildId);
                if (rock != 0) {
                    s32 ang = DirectionToAngle(self->mDir);
                    f32 speed;
                    speed = lbl_8053D20C + lbl_8053D20C * lbl_8053AAF8->rnd.get_ufloat_1();
                    ang += (s32)(lbl_8053D224 - lbl_8053D228 * lbl_8053AAF8->rnd.get_ufloat_1());
                    vel.x = speed * JMath::sincosTable_.sinShort(ang);
                    vel.y = speed * JMath::sincosTable_.cosShort(ang);
                    vel.z = 3.0f;
                    *(JGeometry::TVec3f*)(rock + 0x3c) = vel;
                    Actor_PlaySound(self, 0x40093, 0);
                    Actor_PlaySound(self, 0x40008, 0);
                }
            }
            if (self->mStep > 10) {
                self->mTimer3 = 100;
                self->mCount++;
                if (self->mCount < 3) {
                    self->mState = 6;
                    return;
                }
                self->mDir ^= 1;
                self->mStep = 4;
                self->mChildId = -1;
                self->mTimer0 = 8;
                self->mState = 1;
                return;
            }
            self->mTimer0 = sThrowTimes[self->mStep];
        }
        base = (self->mDir == 2) ? 0 : 11;
        self->mAnim = sThrowAnims[base + self->mStep];
        break;
    case 8:
        if (self->mGrabId >= 0 && !fn_8022F948(self->mGrabId, self->mField198)) {
            self->mStep = 0;
            self->mTimer3 = 100;
            self->mFieldBC = 3;
            self->mState = 0;
            break;
        }
        self->mStep = 0;
        self->mCount = 0;
        self->mField25C = 0;
        self->mField260 = 0;
        self->mTimer0 = sGrabTimes[self->mStep];
        self->mTimer1 = 0;
        self->mThrow.z = lbl_8053D1D4;
        self->mThrow.y = lbl_8053D1D4;
        self->mThrow.x = lbl_8053D1D4;
        if (fn_801F6758(&self->mPos, lbl_8053D22C, self->mRoom)) {
            HinoRect rect = hinoGetRoomRect(self->mRoom);
            pos.x = (rect.x0 + rect.x1) / 2.0f;
            pos.y = (rect.y0 + rect.y1) / 2.0f;
            f32 ang = JMath::atanTable_.atan2_(pos.x - self->mPos.x, pos.y - self->mPos.y);
            self->mThrowAngle = (s32)(ang * lbl_8053D1E8);
            self->mThrow.x = 15.0f * JMath::sincosTable_.sinShort(self->mThrowAngle);
            self->mThrow.y = 15.0f * JMath::sincosTable_.cosShort(self->mThrowAngle);
            if (self->mPos.y < pos.y) {
                self->mDir = 2;
            } else {
                self->mDir = 3;
            }
        }
        self->mMove.z = lbl_8053D1D4;
        self->mMove.y = lbl_8053D1D4;
        self->mMove.x = lbl_8053D1D4;
        self->mVel.x = lbl_8053D1D4;
        self->mVel.y = lbl_8053D1D4;
        Actor_PlaySound(self, 0x40094, 0);
        self->mState = 9;
    case 9:
        pos.x = self->mPos.x;
        pos.y = self->mPos.y;
        pos.z = self->mPos.z;
        if (self->mDir == 2) {
            pos.x += lbl_8053D210;
            pos.y += lbl_8053D214;
            pos.z += lbl_8053D218;
        } else {
            pos.x += lbl_8053D21C;
            pos.y += lbl_8053D220;
            pos.z += lbl_8053D1E0;
        }
        pos.x += lbl_8053D230 - (f32)(self->mCount * 8);
        if (self->mGrabId >= 0 && fn_8022C5EC(self->mGrabId, 0xf) != 0 && self->mField25C < 10) {
            self->mField25C++;
        }
        if (self->mTimer1 == 0) {
            self->mTimer1 = 12;
            self->mCount++;
            self->mCount &= 1;
            if (self->mField25C < 10 && self->mGrabId >= 0 && fn_80236228(self->mGrabId) > 0) {
                s32 ang = DirectionToAngle(self->mDir);
                s32 n;
                s32 i = 0;
                n = (s32)(lbl_8053D234 * lbl_8053AAF8->rnd.get_ufloat_1());
                ang -= (s16)(0x1000 - (self->mCount << 13));
                ang -= (s32)(lbl_8053D238 - lbl_8053D23C * lbl_8053AAF8->rnd.get_ufloat_1());
                vel.x = lbl_8053D1D0 + lbl_8053D240 * lbl_8053AAF8->rnd.get_ufloat_1();
                vel.y = lbl_8053D1D0 + lbl_8053D240 * lbl_8053AAF8->rnd.get_ufloat_1();
                vel.z = lbl_8053D20C;
                for (; i < 8; i++) {
                    if (self->mGrabId >= 0 && fn_80236228(self->mGrabId) >= sRupeeValues[n]) {
                        id = Actor_Spawn(GetActorPool(), 'RUPY', self->mRoom, &pos, n);
                        if (id >= 0) {
                            u8* rupee = (u8*)ActorPool_GetByHandle(GetActorPool(), id);
                            if (rupee != 0) {
                                if (self->mThrow.x == lbl_8053D1D4 && self->mThrow.y == lbl_8053D1D4) {
                                    vel.x *= JMath::sincosTable_.sinShort(ang);
                                    vel.y *= JMath::sincosTable_.cosShort(ang);
                                } else {
                                    vel.x *= JMath::sincosTable_.sinShort(self->mThrowAngle);
                                    vel.y *= JMath::sincosTable_.cosShort(self->mThrowAngle);
                                }
                                *(JGeometry::TVec3f*)(rupee + 0x3c) = vel;
                            }
                            fn_802362C4(self->mGrabId, -sRupeeValues[n]);
                            break;
                        }
                    }
                    n++;
                    n &= 7;
                }
            }
        }
        if (self->mGrabId >= 0) {
            if (fn_80236B50(self->mGrabId) || fn_80230188(self->mGrabId) || fn_8022DCD8(self->mGrabId) ||
                fn_8022F478(self->mGrabId) || fn_80237774(self->mGrabId) <= 0 || fn_8022D534(self->mGrabId)) {
                if (hinoReleaseGrabbed(self)) {
                    self->mGrabId = -1;
                    self->mTimer0 = 0;
                    self->mStep = 5;
                    self->mField25C = 11;
                }
            }
            if (self->mGrabId >= 0 && !fn_8022F8AC(self->mGrabId, self->mField198)) {
                self->mGrabId = -1;
                self->mTimer0 = 0;
                self->mStep = 5;
                self->mField25C = 11;
            }
        }
        if (self->mTimer0 == 0) {
            self->mStep++;
            if ((self->mStep & 1) == 0 && self->mField25C < 10 && self->mGrabId >= 0 &&
                fn_80236228(self->mGrabId) > 0) {
                self->mStep = 0;
            }
            if (self->mStep > 2) {
                if (self->mDir == 2) {
                    vel.x = lbl_8053D1D4;
                    vel.y = lbl_8053D1E0;
                    vel.z = lbl_8053D1D4;
                } else {
                    vel.x = lbl_8053D1D4;
                    vel.y = lbl_8053D1E4;
                    vel.z = lbl_8053D1D4;
                }
                if (self->mGrabId >= 0) {
                    pos.x = self->mPos.x;
                    pos.y = self->mPos.y;
                    pos.z = self->mPos.z;
                    f32* t = (f32*)GetPlayerPosition(self->mGrabId);
                    self->mPos.x = t[0];
                    self->mPos.y = t[1];
                    self->mPos.z = t[2];
                    if (fn_801F2618(self, 0, 0)) {
                        vel.z = lbl_8053D1D4;
                        vel.y = lbl_8053D1D4;
                        vel.x = lbl_8053D1D4;
                    }
                    self->mPos.x = pos.x;
                    self->mPos.y = pos.y;
                    self->mPos.z = pos.z;
                }
                if (hinoReleaseGrabbed(self)) {
                    self->mGrabId = -1;
                }
            }
            if (self->mStep > 4) {
                self->mStep = 4;
                if (self->mGrabId >= 0) {
                    if (hinoReleaseGrabbed(self)) {
                        self->mGrabId = -1;
                    }
                }
                if (self->mGrabId < 0) {
                    self->mCount = 0;
                    self->mGrabId = -1;
                    self->mDir ^= 1;
                    self->mStep = 4;
                    self->mTimer0 = 8;
                    self->mFieldBC = 3;
                    self->mState = 1;
                    break;
                }
            }
            self->mTimer0 = sGrabTimes[self->mStep];
        }
        if (self->mStep <= 2 && self->mGrabId >= 0) {
            fn_8022F820(self->mGrabId, self->mField198, &pos);
        }
        base = (self->mDir == 2) ? 0 : 5;
        self->mAnim = sGrabAnims[base + self->mStep];
        break;
    }

    if (self->mTimer0 > 0) {
        self->mTimer0--;
    }
    if (self->mTimer1 > 0) {
        self->mTimer1--;
    }
    if (self->mTimer2 > 0) {
        self->mTimer2--;
    }
    if (self->mTimer3 > 0) {
        self->mTimer3--;
    }
    if (self->mTimer4 > 0) {
        self->mTimer4--;
    }
}
extern "C" void fn_8014F76C(u8* this_) {
    s32 id = *(s32*)(this_ + 0x250);
    if (id >= 0) {
        u8* p = (u8*)ActorPool_GetByHandle(GetActorPool(), id);
        if (p != 0) {
            JGeometry::TVec3f v;
            v.y = 0.0f;
            v.x = 0.0f;
            v.z = 0.0f;
            v.z = lbl_8053D1EC;
            *(JGeometry::TVec3f*)(p + 0x3c) = v;
            *(s32*)(this_ + 0x250) = -1;
            Actor_PlaySound(this_, 0x40008, 0);
        }
    }
}

extern "C" char lbl_8049F9B4[];
extern "C" f32 lbl_8053D1E0;
extern "C" f32 lbl_8053D1E4;
extern "C" f32 lbl_8053D1E8;
extern "C" void* GetPlayerPosition(s32 i);
extern "C" u8 fn_801F2618(void* this_, void* out, s32 a);
extern "C" void __dt__5ActorFv(void* this_, s32 in);
extern "C" int fn_8022F784(int index, int a0, const JGeometry::TVec3<f32>& a1);
extern "C" void* fn_8014F7FC(u8* this_, int flag) {
    s32 id;
    u8* self = this_;
    int del = flag;
    JGeometry::TVec3f w;
    JGeometry::TVec3f v;
    if (self != 0) {
        *(void**)self = lbl_8049F9B4;
        v.z = 0.0f;
        v.y = 0.0f;
        v.x = 0.0f;
        if (*(s32*)(self + 0x98) == 2) {
            v.x = 0.0f;
            v.y = lbl_8053D1E0;
            v.z = 0.0f;
        } else {
            v.x = 0.0f;
            v.y = lbl_8053D1E4;
            v.z = 0.0f;
        }
        if (*(s32*)(self + 0x254) >= 0) {
            f32 ox = *(f32*)(self + 0xc);
            f32 oy = *(f32*)(self + 0x10);
            f32 oz = *(f32*)(self + 0x14);
            f32* t = (f32*)GetPlayerPosition(*(s32*)(self + 0x254));
            *(f32*)(self + 0xc) = t[0];
            *(f32*)(self + 0x10) = t[1];
            *(f32*)(self + 0x14) = t[2];
            if (fn_801F2618(self, 0, 0)) {
                f32 ang = JMath::atanTable_.atan2_(ox - *(f32*)(self + 0xc), oy - *(f32*)(self + 0x10));
                s32 idx = (s32)(ang * lbl_8053D1E8);
                v.x = lbl_8053D1EC * JMath::sincosTable_.sinShort(idx);
                v.y = lbl_8053D1EC * JMath::sincosTable_.cosShort(idx);
            }
            *(f32*)(self + 0xc) = ox;
            *(f32*)(self + 0x10) = oy;
            *(f32*)(self + 0x14) = oz;
            fn_8022F784(*(s32*)(self + 0x254), *(s32*)(self + 0x198), v);
        }
        id = *(s32*)(self + 0x250);
        if (id >= 0) {
            u8* p = (u8*)ActorPool_GetByHandle(GetActorPool(), id);
            if (p != 0) {
                w.y = 0.0f;
                w.x = 0.0f;
                w.z = 0.0f;
                w.z = lbl_8053D1EC;
                *(JGeometry::TVec3f*)(p + 0x3c) = w;
                *(s32*)(self + 0x250) = -1;
                Actor_PlaySound(self, 0x40008, 0);
            }
        }
        __dt__5ActorFv(self, 0);
        if ((s16)del > 0) {
            operator delete(self);
        }
    }
    return self;
}

#pragma opt_propagation off
extern "C" void fn_8014F9FC(u8* this_) {
    f32 lim;
    f32 result;
    f32 one;
    f32 random;
    f32 a = lbl_8053D250;
    f32 c = lbl_8053D21C;
    *(f32*)(this_ + 0x60) = a;
    f32 b = lbl_8053D254;
    *(f32*)(this_ + 0x64) = a;
    f32 d = lbl_8053D210;
    *(f32*)(this_ + 0x68) = b;
    *(f32*)(this_ + 0x6c) = c;
    *(f32*)(this_ + 0x80) = d;
    *(f32*)(this_ + 0x84) = d;
    *(f32*)(this_ + 0x88) = c;
    *(f32*)(this_ + 0x8c) = c;
    *(s32*)(this_ + 0x248) = 0;
    *(s32*)(this_ + 0x24c) = 0;
    *(s32*)(this_ + 0x250) = 0;
    *(s32*)(this_ + 0x254) = 0;
    *(s32*)(this_ + 0x258) = 0;
    *(s32*)(this_ + 0x25c) = 0;
    *(s32*)(this_ + 0x260) = 0;
    *(s32*)(this_ + 0x234) = 0;
    *(s32*)(this_ + 0x238) = 0;
    *(s32*)(this_ + 0x23c) = 0;
    *(s32*)(this_ + 0x240) = 0;
    *(s32*)(this_ + 0x244) = 0;
    *(u32*)(this_ + 0x90) &= 1;
    *(s32*)(this_ + 0x264) = 0;
    *(s32*)(this_ + 0x268) = -1;
    if (*(u32*)(this_ + 0x90) != 1) {
        *(u32*)(this_ + 0xb0) = 0x9042012;
    }
    *(s32*)(this_ + 0xbc) = 3;
    *(s32*)(this_ + 0xb8) = 1;
    one = lbl_8053D1D0;
    *(s32*)(this_ + 0x98) = 2;
    lim = lbl_8053D1DC;
    HinoRandom* rnd = &lbl_8053AAF8->rnd;
    rnd->seed = rnd->seed * 0x19660d + 0x3c6ef35f;
    union {
        f32 f;
        u32 s;
    } u;
    u.s = (rnd->seed >> 9) | 0x3f800000;
    random = u.f;
    result = random - one;
    if (result < lim) {
        *(s32*)(this_ + 0x98) = 3;
    }
    *(s16*)(this_ + 0x26c) = 0;
    f32 z = lbl_8053D1D4;
    *(f32*)(this_ + 0x278) = z;
    *(f32*)(this_ + 0x274) = z;
    *(f32*)(this_ + 0x270) = z;
    *(f32*)(this_ + 0x284) = z;
    *(f32*)(this_ + 0x280) = z;
    *(f32*)(this_ + 0x27c) = z;
    *(s16*)(this_ + 0x26e) = 0;
    *(s32*)(this_ + 0x250) = -1;
    *(s32*)(this_ + 0x254) = -1;
    *(s32*)(this_ + 0x230) = 0;
}
#pragma opt_propagation reset
#include "JSystem/JAudio/JASFakeMatchFSA.h"
