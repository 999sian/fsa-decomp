// TU 0x8026fc20-0x8027e5bc: player-class methods (Link object, see tu_8023FBF0).
// A few small bodies originally from EverydaySimpleDev/FSA-Decomp (CC0), commit 09725c3.
#include "types.h"
#define GAME_ACTOR_USE_SDK_VEC
#include "Game/Actor.h"
#include "Game/PlayerForcedMovement.h"
#include "Game/PlayerGallop.h"
#include "Game/RegionalOffsets.h"
extern "C" const f32 lbl_805402D4;
extern "C" const f32 lbl_8054028C;
extern "C" const f32 lbl_80540298;
extern "C" int __float_epsilon[];
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JGeometry/Box.h"
#include "JSystem/JParticle/JPAEmitter.h"
#include "JSystem/JMath/JMath.h"

#define U8(p, o) (*(u8*)((char*)(p) + (o)))
#define U16(p, o) (*(u16*)((char*)(p) + (o)))
#define S16(p, o) (*(s16*)((char*)(p) + (o)))
#define S32(p, o) (*(s32*)((char*)(p) + (o)))
#define F32(p, o) (*(f32*)((char*)(p) + (o)))
#define PTR(p, o) (*(void**)((char*)(p) + (o)))

#pragma pool_data on
const u32 liftDataPrefix[96] = {
#include "Game/liftDataPrefix.inc"
};
const u8 liftFrames[4][8] = {
    {0,2,4,6,0,2,4,6},
    {0,2,4,6,0,2,4,6},
    {0,2,4,6,0,8,10,12},
    {0,2,4,6,0,8,10,12}
};
const f32 liftOffsets[4][3] = {{18.0f,0.0f,2.0f},{-18.0f,0.0f,2.0f},{4.0f,18.0f,2.0f},{-4.0f,-18.0f,2.0f}};
const f32 liftChargedOffsets[4][3] = {{-24.0f,3.0f,2.0f},{24.0f,3.0f,2.0f},{1.0f,-24.0f,2.0f},{-5.0f,22.0f,2.0f}};
#pragma pool_data reset

#pragma auto_inline off

struct Vec2f {
    f32 x, y;
};

extern "C" {
extern u8 gGameSharedState[];
extern void* lbl_8053AC98;
bool Player_IsLinked(char* p);
s32 Player_GetLinkTargetIndex(char* p);
s32 fn_8023A1A4(s32);
s32 fn_80237774(s32);
void HitPlayerGroup(s32, s32, s32, s32);
void* GetParticleSystem(void);
void forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(void*, void*);
void* SpawnParticleEffect(void* a, void* pos, s32 kind, s32 b, s32 c, s32 d, void* e, s32 f, f32 scale);
s32 Actor_CreateByID(void* mgr, u32 id, void* owner, void* pos, u32 param, s32 a, s32 b);
void* GetActorPool(void);
void* ActorPool_GetByHandle(void* mgr, s32 id);
bool fn_8025F418(char*);
void fn_80231194(s32);
extern char* gGameContext;
bool Player_HasCarryAttachment(void);
void fn_8025FEDC(char*);
void fn_8025F698(char*, s32);
void fn_8024EFF8(char*, s32);
void fn_802382D0(s32, s32);
s32 fn_802376D8(s32);
void Player_UpdateFacing(char*);

bool fn_802576CC(void*, void*, void*, void*);
bool fn_802575B8(void*, void*, void*, void*);
bool fn_802574CC(void*, void*, void*, void*);
bool Player_FindAttackBoxOverlap(void*, void*, void*, void*);
u8 fn_80256F44(void*, void*, void*, void*);
bool fn_802573E0(void*, void*, void*, void*);
u8 Player_CheckAttackBoxHit(char*, JGeometry::TBox2<f32>*, f32*, s32, s32);
u8 Player_CheckGallopHit(char*, const JGeometry::TBox2<f32>*, s32, f32*);
s32 fn_80241864(char*);
s32 fn_80241544(char*);
u8 Player_IsAttackHeld(char*);
void UpdateEmitterPosition(void*,void*,s32,s32,s32);
void Player_SetFacingBoxesFromDir(char*);
void Player_SetReversedFacingBoxes(char*);
bool fn_80241200(char*);
s32 Player_GetFormation(char*);
s32 fn_80248778(char*);
s32 fn_80240888(char*);
u8 Player_RequestState(char*, s32);
void PlayPlayerSound(char*, s32);
void fn_80268B3C(char*);
void fn_802685D4(char*);
char* GetAreaManager(void);
bool fn_802413F0(char*);
u8 fn_802412CC(char*);
u8 fn_802411D8(char*);
s32 fn_80247BD4(char*);
extern const f32 lbl_8046BB48[][3];
void fn_8024E46C(char*);
void fn_8024E3D8(char*);
void fn_8024E344(char*);
u8 Player_GetField_0xce8(char*);
void Player_GetCollisionProbePosition(char*, s32, f32*);
u8 fn_80274238(char*, const JGeometry::TBox2<f32>*, s32, f32*, s32);
s32 Player_GetPushedActorHandle(char*);
s32 fn_8024FF6C(char*);
bool Player_IsPushing(char*);
bool fn_8024FEFC(char*);
extern const Vec2f lbl_8046BD68[];
extern const Vec2f lbl_8046BD48[];
bool GetBusyLocked(char*);
void fn_802A20F0(void*, void*, s32, void*, s32, s32);
}

struct EmitterObj {
    u8 pad0[0x24];
    s32 m24;
    u8 pad28[0xf4 - 0x28];
    u32 mF4;
};

inline void killEmitter(char* p, s32 off) {
    EmitterObj* e = (EmitterObj*)PTR(p, off);
    if (e != NULL) {
        e->mF4 |= 1;
        e->m24 = 1;
        PTR(p, off) = NULL;
    }
}

inline void stopEmitter(char* p, s32 off) {
    if (PTR(p, off) != NULL) {
        ((EmitterObj*)PTR(p, off))->mF4 &= ~0x40;
        EmitterObj* e = (EmitterObj*)PTR(p, off);
        e->mF4 |= 1;
        e->m24 = 1;
        PTR(p, off) = NULL;
    }
}

#define DELETE_JPA(p, off) \
    if (PTR(p, off) != NULL) { \
        void* mgr = PTR((char*)GetParticleSystem(), 0xc); \
        forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(mgr, PTR(p, off)); \
        PTR(p, off) = NULL; \
    }

inline void resetC74(char* p) {
    S32(p, 0xc74) = 0;
    ((s16*)(gGameSharedState + SHARED_STATE_OFFSET(0x1f4)))[S32(p, 0x4)] = 0;
}

inline bool isDying(char* p) {
    bool r;
    if (S32(p, 0x1244) == 0x33 || S32(p, 0x1240) == 0x33 || S32(p, 0x1240) == 0x34) {
        r = true;
    } else {
        r = false;
    }
    return r;
}

inline bool isDead(char* p) {
    bool r;
    if (U8(p, 0xd2d) != 0 || S32(p, 0x1244) == 0x34 || S32(p, 0x1240) == 0x34) {
        r = true;
    } else {
        r = false;
    }
    return r;
}

struct Vec3 {
    f32 x, y, z;
    void set(f32 ax, f32 ay, f32 az) {
        x = ax;
        y = ay;
        z = az;
    }
};

inline BOOL inBox2(const f32* box, f32 x, f32 y) {
    BOOL in = 0;
    if (x >= box[0] && y >= box[1] && x < box[2] && y < box[3]) {
        in = 1;
    }
    return in;
}

inline BOOL inRect(const JGeometry::TVec2<f32>& pt, f32 x0, f32 y0, f32 x1, f32 y1) {
    BOOL in = 0;
    if (pt.x >= x0 && pt.y >= y0 && pt.x < x1 && pt.y < y1) {
        in = 1;
    }
    return in;
}

struct PlayerAreas2 {
    u8 pad0[0xef0];
    s32 mId[0x50];
};

inline bool liftPositionsEqual(const JGeometry::TVec3<f32>& a, const JGeometry::TVec3<f32>& b, const f32 epsilon, const f32 height) {
    bool equal=false;
    bool xy=false;
    bool axis=false;
    f32 d=a.x-b.x;
    if(-epsilon<=d && d<=epsilon) axis=true;
    if(axis) {
        axis=false;
        d=a.y-b.y;
        if(-epsilon<=d && d<=epsilon) axis=true;
        if(axis) xy=true;
    }
    if(xy) {
        axis=false;
        d=height-b.z;
        if(-epsilon<=d && d<=epsilon) axis=true;
        if(axis) equal=true;
    }
    return equal;
}
struct PlayerPos {
    u8 pad0[0x8];
    JGeometry::TVec3<f32> pos;
};

struct PlayerOfs {
    u8 pad0[0x8];
    JGeometry::TVec3<f32> pos;
    u8 pad14[0x12a4 - 0x14];
    JGeometry::TVec3<f32> ofs;
};

struct PlayerAreas {
    u8 pad0[0x5fc];
    f32 mBox[0x50][4];
    u8 padAFC[0xdb0 - 0xafc];
    s32 mId[0x50];
    u8 padEF0[0x1030 - 0xef0];
    s32 mOwner[0x50];
};

extern "C" {

s32 fn_8026FC20(char* p) {
    if (Player_IsLinked(p)) {
        return fn_8023A1A4(Player_GetLinkTargetIndex(p));
    }
    return S32(p, 0xbac);
}

// ---- Player_GetLinkedHandleOrInvalid.cpp ----
// The player-object "special-state" cluster: accessors/mutators on a
// shared set of fields. Player_HasAnyStatusFlagSet (the OR-of-3-flags combined
// predicate with a shared-tail accumulator) is kept separately as raw
// asm in Dolphin/os/extab_8026fce0.s - it matches the already-
// documented "default value, conditionally overridden, single merge
// point" idiom that has repeatedly failed natural-C++ promotion this
// session.

// Player_GetLinkedHandleOrInvalid(player) - if `player->0xb9c` is set, returns the handle
// stored at `player->0x3dc`; otherwise returns -1.
void* Player_GetLinkedHandleOrInvalid(void* thisPtr) {
	char* p = (char*)thisPtr;
	if (*(u8*)(p + 0xb9c) != 0) {
		return *(void**)(p + 0x3dc);
	}
	return (void*)-1;
}

// Player_GetField_0xb9b(player) - trivial byte accessor for `player->0xb9b`.
u8 Player_GetField_0xb9b(void* thisPtr) {
	return *(u8*)((char*)thisPtr + 0xb9b);
}

}


extern "C" void fn_8026FC8C(char* p) {
    S32(p, 0xc9c) = 0;
    F32(p, 0xc84) = 1.0f;
    F32(p, 0xc88) = 1.0f;
    F32(p, 0xc8c) = 1.0f;
    S32(p, 0x468) = 10;
}

// ---- Player_CheckField_0xc9c.cpp ----
extern "C" {

// Player_CheckField_0xc9c(player) - returns whether `player->0xc9c` is nonzero.
BOOL Player_CheckField_0xc9c(void* thisPtr) {
	return *(s32*)((char*)thisPtr + 0xc9c) != 0;
}

// Player_GetModeSubPtr_0xb9a(player) - returns `player+0x5c0` if `player->0xb9a` is
// set, else `player+0x8`.
void* Player_GetModeSubPtr_0xb9a(void* thisPtr) {
	char* p = (char*)thisPtr;
	if (*(u8*)(p + 0xb9a) != 0) {
		return p + 0x5c0;
	}
	return p + 0x8;
}

}

// ---- Player_HasAnyStatusFlagSet_8026FCE0.cpp ----
// Player_HasAnyStatusFlagSet(player) - returns true if ANY of the three flags
// `player->0xb9a`/`0xb9c`/`0xb9d` is set, false only if all three are
// clear.
//
// A plain bare `return a || b || c;` with `bool` return type matches
// retail exactly on the first attempt - the CAED4-family recipe
// (see project_fsa_phase4_kickoff.md) generalizes cleanly to a 3-term
// OR-chain of independent byte flags, not just 2-term chains.
extern "C" bool Player_HasAnyStatusFlagSet(void* player) {
	char* p = (char*)player;
	return *(u8*)(p + 0xb9a) || *(u8*)(p + 0xb9c) || *(u8*)(p + 0xb9d);
}


extern "C" {
inline void clearCombo(char* p) {
    S32(p, 0x117c) = 0;
    S32(p, 0x1180) = 0;
    S32(p, 0x1184) = 0;
    S32(p, 0x1188) = 0;
    S32(p, 0x118c) = 0;
    S32(p, 0x1190) = 0;
    S32(p, 0x1194) = 0;
    S32(p, 0x1198) = 0;
    for (int i = 0; i < 4; i++) {
        U8(p, 0x119c + i) = 0;
        U8(p, 0x11a0 + i) = 0;
        U8(p, 0x11a4 + i) = 0;
        U8(p, 0x11a8 + i) = 0;
    }
}
f32 fn_80246F28(char*);
f32 fn_80247330(char*);
f32 fn_8024712C(char*);
inline void pushDir(char* p, s32 i) {
    U8(p, 0x11a8 + i) = U8(p, 0x11a4 + i);
    U8(p, 0x11a4 + i) = U8(p, 0x11a0 + i);
    U8(p, 0x11a0 + i) = U8(p, 0x119c + i);
    U8(p, 0x119c + i) = 1;
}
inline void decPos(char* p, s32 o) {
    if (S32(p, o) > 0) {
        S32(p, o)--;
    }
}
// Per-frame update of the player's input timers: a hold counter for the 0x11c4/0x11c8 input,
// 60-frame "recently pushed" timers for each stick direction (+x 0x117c, -x 0x1180, -y 0x1184, +y 0x1188),
// clearing the per-direction latch bytes once the stick leaves that direction, and four more countdowns.
void fn_8026FD14(char* player) {
    if (fn_80246F28(player) > 0.0f) {
        if (S32(player, 0x11c8) >= 3) {
            S32(player, 0x11c4) = 3;
        } else if (S32(player, 0x11c4) > 0) {
            S32(player, 0x11c4)--;
        }
        S32(player, 0x11c8) = 0;
    } else {
        if (S32(player, 0x11c8) < 3) {
            S32(player, 0x11c8)++;
        }
        decPos(player, 0x11c4);
    }
    decPos(player, 0x11d4);
    decPos(player, 0x11cc);
    if (fn_80247330(player) > 0.0f && 0.0f == fn_8024712C(player)) {
        S32(player, 0x117c) = 60;
        if (S32(player, 0x1184) < S32(player, 0x1180) && S32(player, 0x1188) < S32(player, 0x1180)) {
            S32(player, 0x1184) = 0;
        }
    } else {
        decPos(player, 0x117c);
    }
    if (fn_80247330(player) < 0.0f && 0.0f == fn_8024712C(player)) {
        S32(player, 0x1180) = 60;
        if (S32(player, 0x1184) < S32(player, 0x117c) && S32(player, 0x1188) < S32(player, 0x117c)) {
            S32(player, 0x1184) = 0;
        }
    } else {
        decPos(player, 0x1180);
    }
    if (fn_8024712C(player) < 0.0f && 0.0f == fn_80247330(player)) {
        S32(player, 0x1184) = 60;
        if (S32(player, 0x117c) < S32(player, 0x1188) && S32(player, 0x1180) < S32(player, 0x1188)) {
            S32(player, 0x1184) = 0;
        }
    } else {
        decPos(player, 0x1184);
    }
    if (fn_8024712C(player) > 0.0f && 0.0f == fn_80247330(player)) {
        S32(player, 0x1188) = 60;
        if (S32(player, 0x117c) < S32(player, 0x1184) && S32(player, 0x1180) < S32(player, 0x1184)) {
            S32(player, 0x1184) = 0;
        }
    } else {
        decPos(player, 0x1188);
    }
    if (fn_80247330(player) <= 0.0f) {
        U8(player, 0x119c) = 0; U8(player, 0x11a0) = 0; U8(player, 0x11a4) = 0; U8(player, 0x11a8) = 0;
    }
    if (fn_80247330(player) >= 0.0f) {
        U8(player, 0x119d) = 0; U8(player, 0x11a1) = 0; U8(player, 0x11a5) = 0; U8(player, 0x11a9) = 0;
    }
    if (fn_8024712C(player) >= 0.0f) {
        U8(player, 0x119e) = 0; U8(player, 0x11a2) = 0; U8(player, 0x11a6) = 0; U8(player, 0x11aa) = 0;
    }
    if (fn_8024712C(player) <= 0.0f) {
        U8(player, 0x119f) = 0; U8(player, 0x11a3) = 0; U8(player, 0x11a7) = 0; U8(player, 0x11ab) = 0;
    }
    for (s32 slot = 0; slot < 4; slot++) {
        decPos(player + slot * 4, 0x118c);
    }
}
void fn_80270088(char* p) {
    if (fn_80246F28(p) > 0.0f) {
        if (U8(p, 0x119c) == 0 && U8(p, 0x119d) == 0 && U8(p, 0x119e) == 0 && U8(p, 0x119f) == 0) {
            S32(p, 0x1198) = 0;
            S32(p, 0x1194) = 0;
            S32(p, 0x1190) = 0;
            S32(p, 0x118c) = 0;
        }
    } else if (U8(p, 0x119c) == 1 || U8(p, 0x119d) == 1 || U8(p, 0x119e) == 1 || U8(p, 0x119f) == 1) {
        S32(p, 0x1198) = 0;
        S32(p, 0x1194) = 0;
        S32(p, 0x1190) = 0;
        S32(p, 0x118c) = 0;
    }
    S32(p, 0x1198) = S32(p, 0x1194);
    S32(p, 0x1194) = S32(p, 0x1190);
    S32(p, 0x1190) = S32(p, 0x118c);
    S32(p, 0x118c) = 0x3c;
    if (fn_80247330(p) > 0.0f) {
        pushDir(p, 0);
    }
    if (fn_80247330(p) < 0.0f) {
        pushDir(p, 1);
    }
    if (fn_8024712C(p) < 0.0f) {
        pushDir(p, 2);
    }
    if (fn_8024712C(p) > 0.0f) {
        pushDir(p, 3);
    }
}
void fn_8027023C(char* p) { clearCombo(p); }
void fn_802702A4(char* p) {
    if (S32(p, 0xc7c) < 99999999) {
        S32(p, 0xc7c)++;
    }
}
void fn_802702C4(char* p) {
    if (S32(p, 0xc78) < 99999999) {
        S32(p, 0xc78)++;
    }
}
void fn_802702EC(char* p);
s32 fn_802702E4(char* p) { return S32(p, 0xc74); }
void fn_802702EC(char* p) { resetC74(p); }
s32 fn_80270310(char* p) { return S32(p, 0xc70); }
void fn_80270318(char* p) {
    S32(p, 0xc74)++;
    if (S32(p, 0xc74) >= 9999) {
        S32(p, 0xc74) = 9999;
    }
    if (S32(p, 0xc70) < S32(p, 0xc74)) {
        S32(p, 0xc70) = S32(p, 0xc74);
    }
}
s32 fn_80270350(char* p) { return S32(p, 0xc64); }
s32 fn_80270358(char* p) { return S32(p, 0xc50); }
void fn_80270360(char* p, s32 id) {
    if (S32(p, 0xc50) < 9999999) {
        S32(p, 0xc50) += 1;
    }
    char* a = (char*)ActorPool_GetByHandle(GetActorPool(), id);
    if (a == NULL) {
        return;
    }
    s32 kind;
    switch (S32(a, 0x1a0)) {
    case 'OKTA': kind = 0; break;
    case 'AMOS': kind = 1; break;
    case 'POOH': kind = 2; break;
    case 'BZBR': kind = 3; break;
    case 'DDRK': kind = 4; break;
    case 'DGTL': kind = 5; break;
    case 'HINO': kind = 6; break;
    case 'SLR1': kind = 7; break;
    case 'TKTA': kind = 8; break;
    case 'SLR2': kind = 7; break;
    case 'KETH': kind = 9; break;
    case 'BPOH': kind = 10; break;
    case 'MOZO': kind = 11; break;
    case 'Poon': kind = 12; break;
    default: kind = 13; break;
    }
    if (kind < 13) {
        s32* c = (s32*)(p + kind * 4);
        if (c[0xc1c / 4] < 9999999) {
            c[0xc1c / 4] += 1;
        }
    }
}
void fn_802708D0(char* p) {
    U8(p, 0xd2d) = 1;
    S32(p, 0xd30) = 0;
    U8(p, 0xcfc) = 0;
}
void fn_802708E8(char* p) {
    U8(p, 0xd2d) = 1;
    S32(p, 0xd30) = 0;
    U8(p, 0xcfc) = 0;
    DELETE_JPA(p, 0x1308);
}
void fn_80270948(char* p, const JGeometry::TVec3<f32>* pos) {
    if (isDying(p)) {
        if (U8(p, 0xd2c) != 1) {
            if (pos == NULL) {
                *(JGeometry::TVec3<f32>*)(p + 0xd10) = *(JGeometry::TVec3<f32>*)(p + 0x8);
            } else {
                *(JGeometry::TVec3<f32>*)(p + 0xd10) = *pos;
            }
            U8(p, 0xd2c) = 1;
        }
    }
}
void fn_802709C8(char* p) {
    fn_802A20F0(lbl_8053AC98, p + 0x30c, S32(p, 0x4), PTR(p, 0x3b4), 0, 1);
}
BOOL fn_80270A04(char* p) {
    BOOL r = 0;
    if (fn_80241864(p) <= 0 && U8(p, 0xcfc) != 0) {
        r = 1;
    }
    return r;
}
BOOL fn_80270A58(char* p) {
    if (U8(p, 0xd2d) != 0 || S32(p, 0x1244) == 0x34 || S32(p, 0x1240) == 0x34) {
        return 1;
    }
    return 0;
}
}

// ---- stub_80270a8c.cpp ----
// fn_80270A8C - the sub-checker delegate for fn_80236B50 in the
// "per-player capability predicate" family. Returns true if
// playerObj->0x1244 == 0x33(51) OR playerObj->0x1240 == 0x33 OR
// playerObj->0x1240 == 0x34(52).
extern "C" s32 fn_80270A8C(void* playerObj) {
	if (*(s32*)((char*)playerObj + 0x1244) == 0x33 ||
	    *(s32*)((char*)playerObj + 0x1240) == 0x33 ||
	    *(s32*)((char*)playerObj + 0x1240) == 0x34) {
		return 1;
	}
	return 0;
}

extern "C" {
#pragma opt_propagation off
BOOL fn_80270ABC(const char* player) {
    char* p = (char*)player;
    if (U8(player, 0xce8) == 1) {
        return 1;
    }
    if (U8(p, 0xcee) == 1) {
        return 1;
    }
    if (U8(p, 0x1216) != 0) {
        return 1;
    }
    if (U8(p, 0x1215) != 0) {
        return 1;
    }
    if (U8(p, 0xcf0) == 1) {
        return 1;
    }
    if (fn_802412CC(p) == 1) {
        return 1;
    }
    if (fn_802411D8(p) == 1) {
        return 1;
    }
    if (isDying(p)) {
        return 1;
    }
    if (isDead(p)) {
        return 1;
    }
    if (Player_IsLinked(p) && Player_GetFormation(p) == 5) {
        return 1;
    }
    if (S32(p, 0x1240) == 1) {
        return 1;
    }
    if (S32(p, 0x1240) == 0x19 || S32(p, 0x1244) == 0x19) {
        return 1;
    }
    if (fn_80247BD4(p) > 0) {
        return 1;
    }
    if (S32(p, 0x468) > 0) {
        return 1;
    }
    return S32(p, 0x464) > 0;
}
#pragma opt_propagation reset
inline BOOL isBusy(char* p) {
    if (fn_80241200(p)) {
        return 1;
    }
    if (Player_GetFormation(p) == 4) {
        s32 v = fn_80248778(p);
        s32 w = fn_80240888(p);
        if (w != v) {
            return 1;
        }
    }
    return fn_80270ABC(p);
}
BOOL fn_80270C88(char* p) { return isBusy(p); }
void fn_80270D08(char* p) {
    if (S32(p, 0x464) > 0) {
        S32(p, 0x464)--;
    }
    if (S32(p, 0x468) > 0) {
        S32(p, 0x468)--;
    }
}
void Player_ApplyDamage(char* p, s32 n) {
    if (Player_IsLinked(p)) {
        S32(p, 0xbfc) = fn_80237774(Player_GetLinkTargetIndex(p));
    } else {
        S32(p, 0xbfc) -= n;
    }
    if (S32(p, 0xbfc) <= 0) {
        S32(p, 0xbfc) = 0;
        Player_RequestState(p, 0x33);
    }
    if (n > 0) {
        resetC74(p);
    }
}
inline void addLife(char* p, s32 n, u8 flag) {
    if (U8(p, 0xd35) != 0) {
        return;
    }
    if (U8(gGameContext, 0x7f) == 0 && (U8(gGameContext, 0x82) & (u8)(1 << S32(p, 0x4)))) {
        if (S32(p, 0xbfc) <= 0 || isDying(p)) {
            return;
        }
    }
    s32 old = S32(p, 0xbfc);
    S32(p, 0xbfc) = old + 1;
    if (S32(p, 0xbfc) == old) {
        for (;;) {}
    }
    S32(p, 0xbfc) = old;
    if (Player_IsLinked(p)) {
        S32(p, 0xbfc) = fn_802376D8(Player_GetLinkTargetIndex(p));
    } else {
        S32(p, 0xbfc) += n;
    }
    if (S32(p, 0xbfc) > S32(p, 0xbf8)) {
        S32(p, 0xbfc) = S32(p, 0xbf8);
    }
    U8(p, 0xd35) = flag;
}
u8 fn_80236890(void);
u8 isSamePlayerGroup(s32, s32);
s32 fn_802417CC(char*);
extern "C" u8 Player_IsInSameGroup(char*, s32);
void fn_802363DC(s32);
u8 fn_80239D38(void);
s32 ActorPool_FindFirstOfType(void*, s32);
u8 fn_80236B50(s32);
u8 fn_80236AB4(s32);
void fn_80236350(s32);
inline u8 isStage7() { return S32(gGameContext, 0x4c) == 7; }
/* Per-frame player respawn/forced-state check: revives a downed player at
 * their respawn point (0xd10) with reduced life, handles the pending 0xd35
 * state, and in stage 7 counts down 0x494 before triggering every linked
 * player's event once no 'TNGL' actor remains. */
void fn_8027057C(char* player) {
    if (U8(gGameContext, 0x7f) == 0 && (U8(gGameContext, 0x82) & (u8)(1 << S32(player, 0x4)))) {
        return;
    }
    if (U8(gGameContext, 0x7e) != 0 && fn_80236890()) {
        return;
    }
    if (U8(player, 0xd2d) == 1) {
        return;
    }
    if (U8(player, 0xd2c) == 1) {
        U8(player, 0x124d) = 0;
        if (Player_RequestState(player, 0)) {
            addLife(player, fn_802417CC(player) - 4, 0);
            S32(player, 0x464) = 0xb4;
            U8(player, 0xd2c) = 0;
            *(JGeometry::TVec3<f32>*)(player + 0x8) = *(JGeometry::TVec3<f32>*)(player + 0xd10);
            S32(player, 0x3b4) = 0;
            U8(player, 0xcfc) = 0;
        }
    } else if (U8(player, 0xcfd) == 1 && F32(player, 0x10) <= 0.0f && F32(player, 0x1c) > 0.0f && U8(gGameContext, 0x7e) != 0) {
        for (s32 i = 0; i < 4; i++) {
            if (Player_IsInSameGroup(player, i)) {
                fn_802363DC(i);
            }
        }
    } else if (U8(player, 0xd35) == 1) {
        U8(player, 0x124d) = 0;
        if (Player_RequestState(player, 0x34)) {
            U8(player, 0xcfc) = 0;
            U8(player, 0xd34) = 1;
        }
    } else {
        u8 stage7 = isStage7();
        if (stage7 && U8(gGameContext, 0x7f) != 0 && U8(gGameContext, 0x7e) != 0 && !((u8(*)(char*))Player_HasCarryAttachment)(player) &&
            !fn_80239D38() && S32(player, 0x494) > 0) {
            S32(player, 0x494)--;
            if (S32(player, 0x494) == 0) {
                if (ActorPool_FindFirstOfType(GetActorPool(), 'TNGL') >= 0) {
                    S32(player, 0x494) = 1;
                } else {
                    U8(player, 0xcfc) = 0;
                    for (s32 i = 0; i < 4; i++) {
                        if (isSamePlayerGroup(S32(player, 0x4), i) && fn_80236B50(i) && !fn_80236AB4(i)) {
                            fn_80236350(i);
                        }
                    }
                }
            }
        }
    }
}
void fn_80270DDC(char* p, s32 n, u8 flag) {
    if (U8(p, 0xd35) != 0) {
        return;
    }
    if (U8(gGameContext, 0x7f) == 0 && (U8(gGameContext, 0x82) & (u8)(1 << S32(p, 0x4)))) {
        if (S32(p, 0xbfc) <= 0 || isDying(p)) {
            return;
        }
    }
    s32 old = S32(p, 0xbfc);
    S32(p, 0xbfc) = old + 1;
    if (S32(p, 0xbfc) == old) {
        for (;;) {}
    }
    S32(p, 0xbfc) = old;
    if (Player_IsLinked(p)) {
        S32(p, 0xbfc) = fn_802376D8(Player_GetLinkTargetIndex(p));
    } else {
        S32(p, 0xbfc) += n;
    }
    if (S32(p, 0xbfc) > S32(p, 0xbf8)) {
        S32(p, 0xbfc) = S32(p, 0xbf8);
    }
    U8(p, 0xd35) = flag;
}
void fn_80270F00(char* p, s32 n) {
    S32(p, 0xbf8) += n;
    if (S32(p, 0xbf8) > 0x20) {
        S32(p, 0xbf8) = 0x20;
    }
    addLife(p, S32(p, 0xbf8), 0);
}
void fn_80271038(char* p, s32 a) { HitPlayerGroup(S32(p, 0x4), 0, a, 0xf); }
void fn_80271068(char* p, s32 a) { HitPlayerGroup(S32(p, 0x4), 0, a, 0xe); }
void fn_80271098(char* p, s32 a) { HitPlayerGroup(S32(p, 0x4), 0, a, 0xd); }

u8 Player_CanRequestState(char*, s32);
u8 fn_80240B5C(char*);
u8 fn_80241498(char*);
void fn_8024E500(char*);
u8 Player_ShouldResolveLink(char*);
u8 fn_80240B70(char*);
void fn_80236468(s32, s32);
s32 fn_8024189C(char*);
void Hud_ShowMessage(void*, s32, s32, s32);
extern void* gHud;
void fn_80134DE4(void* game, s32 a, s32 b);
u8 fn_8022B1F8(void);
u8 fn_8022B244(void);
void fn_8024E694(char*, s32, s32);
extern u8 gSaveSlots[];
extern const f32 lbl_80540288, lbl_80540290, lbl_80540294, lbl_8054029C, lbl_805402A0, lbl_805402A4, lbl_805402A8,
    lbl_805402AC, lbl_805402B0, lbl_805402B4, lbl_805402B8;
inline f32 hitInvSqrt(f32 x) {
    if (x <= lbl_8054028C) {
        return x;
    }
    f32 y = __frsqrte(x);
    y = lbl_8054029C * y * (lbl_805402A0 - (x * (y * y)));
    return y;
}
inline f32 hitInvSqrtSelf(f32 x) {
    if (x <= lbl_8054028C) {
        return x;
    }
    f32 y = __frsqrte(x);
    x = lbl_8054029C * y * (lbl_805402A0 - (x * (y * y)));
    return x;
}
inline bool hitIsZero(const JGeometry::TVec3<f32>* v) {
    return v->squared() <= lbl_80540298 * FLT_EPSILON;
}
inline void hitInvSqrtRef(f32& x) {
    if (x <= lbl_8054028C) {
        return;
    }
    f32 y = __frsqrte(x);
    x = lbl_8054029C * y * (lbl_805402A0 - (x * (y * y)));
}
inline void hitNormalize(JGeometry::TVec3<f32>* v) {
    f32 sq = v->squared();
    if (!(sq <= lbl_80540298 * FLT_EPSILON)) {
        f32 invsqrt = hitInvSqrt(sq);
        v->scale(invsqrt);
    }
}
inline JGeometry::TVec2<f32>& hitSubEq(JGeometry::TVec2<f32>& v, const Vec2f* pt) {
    v.x -= pt->x;
    v.y -= pt->y;
    return v;
}
inline JGeometry::TVec2<f32> hitDelta(char* p, const Vec2f* pt) {
    JGeometry::TVec2<f32> v;
    v.x = F32(p, 0x8);
    v.y = F32(p, 0xc);
    return hitSubEq(v, pt);
}
inline BOOL isHitBusy(char* p) {
    if (fn_80241200(p)) {
        return 1;
    }
    if (Player_GetFormation(p) == 4 && fn_80240888(p) != fn_80248778(p)) {
        return 1;
    }
    return fn_80270ABC(p);
}
bool Player_TakeHit(char* p_, s32 id, s32 n_, Vec2f* pt, s32 action) {
    char* p = p_;
    s32 n = n_;
    u8 ok;
    if (fn_80240B5C(p)) {
        n = 0;
    }
    if (fn_80241498(p)) {
        if (n <= 0) {
            n = 0;
        } else if (n == 1) {
            n = 1;
        } else {
            n /= 2;
        }
    }
    if (isDying(p)) {
        return false;
    }
    if (n >= 4 && U8(gGameContext, 0x7f) == 0) {
        u8 v;
        if (U8(gGameContext, 0x7f) != 0) {
            v = U8(gSaveSlots + S32(gSaveSlots, 0x10) * 0xc8, 0x7e);
        } else {
            v = U8(gSaveSlots + S32(gSaveSlots, 0x10) * 0xc8, 0x7f);
        }
        if (v == 1) {
            fn_8024E500(p);
        }
    }
    if (action == 0x1b && U8(gGameContext, 0x7f) != 0 && S32(gGameSharedState, SHARED_STAGE) == 0 &&
        S32(gGameSharedState, SHARED_STAGE_PART) == 2) {
        return false;
    }
    if (action != 0x11 && !(action == 0x12 || action == 0x13)) {
        if (action == 0xd || action == 0xe || action == 0xf) {
            if (Player_ShouldResolveLink(p)) {
                return false;
            }
        } else if ((u8)isHitBusy(p)) {
            return false;
        }
    }
    if (action == 0x16 && fn_80240B70(p)) {
        return false;
    }
    if (action == 0xa && !Player_CanRequestState(p, 0x35)) {
        return false;
    }
    S32(p, 0x11e4) = action;
    if (action == 0x12) {
#if defined(VERSION_G4SJ01)
        U8(p, 0x498) = 1;
#else
        U8(p, 0x499) = 1;
#endif
    }
    if (action == 0x12 || action == 0x13) {
        S32(p, 0xbfc) = 0;
    } else if (id == S32(p, 0x4)) {
        if (Player_IsLinked(p)) {
            fn_80236468(Player_GetLinkTargetIndex(p), n);
        } else {
            fn_80236468(S32(p, 0x4), n);
        }
    }
    if (fn_8024189C(p) <= 0) {
        Player_RequestState(p, 0x33);
        return true;
    }
    if (n > 0) {
        S32(p, 0x488) = 4;
    }
    if ((U8(gGameContext, 0x82) & (u8)(1 << S32(p, 0x4))) && n >= 4 && fn_8024189C(p) > 0) {
        Hud_ShowMessage(gHud, 0x18f, S32(p, 0x4), 0);
    }
    if (n >= 4) {
        fn_80134DE4(gGameContext, 2, 0);
    } else if (n >= 1) {
        fn_80134DE4(gGameContext, 1, 0);
    }
    if (action == 0x16) {
        if (fn_80240B5C(p)) {
            if (U8(p, 0x484) == 0) {
                U8(p, 0x484) = 1;
                S32(p, 0x480) = 0x3c;
                JGeometry::TVec3<f32> v;
                v.x = F32(p, 0x8);
                v.y = F32(p, 0xc);
                v.z = F32(p, 0x10);
                v.y += lbl_80540290;
                SpawnParticleEffect(PTR(p, 0x3b4), &v, 0x28d, 0, 1, 0, 0, 1, lbl_80540288);
                SpawnParticleEffect(PTR(p, 0x3b4), &v, 0x28e, 0, 1, 0, 0, 1, lbl_80540288);
                PlayPlayerSound(p, 0x2003d);
                return true;
            }
            return false;
        }
        if (n > 0) {
            S32(p, 0x464) = 2;
        }
        if (Player_RequestState(p, 0x50)) {
            JGeometry::TVec2<f32> d = hitDelta(p, pt);
            f32 rad = JMath::atanTable_.atan2_(d.y, d.x);
            s16 a = (s32)(rad * lbl_80540294);
            if (a < -0x6000) {
                S32(p, 0x3dc) = 1;
                S32(p, 0x3e8) = 1;
            } else if (a < -0x2000) {
                S32(p, 0x3dc) = 3;
                S32(p, 0x3e8) = 3;
            } else if (a < 0x2000) {
                S32(p, 0x3dc) = 0;
                S32(p, 0x3e8) = 0;
            } else if (a < 0x6000) {
                S32(p, 0x3dc) = 2;
                S32(p, 0x3e8) = 2;
            } else {
                S32(p, 0x3dc) = 1;
                S32(p, 0x3e8) = 1;
            }
            return true;
        }
        return false;
    }
    if (action == 0x18) {
        if (Player_RequestState(p, 0x51)) {
            JGeometry::TVec2<f32> d = hitDelta(p, pt);
            f32 rad = JMath::atanTable_.atan2_(d.y, d.x);
            s32 a = (s32)(rad * lbl_80540294);
            s32 room = S32(p, 0x3b4);
            if (*(u8*)((u32)GetAreaManager() + 0x131df + room)) {
                if ((s16)a < -0x4000) {
                    S32(p, 0x3dc) = 1;
                    S32(p, 0x3e8) = 1;
                } else if ((s16)a < 0x4000) {
                    S32(p, 0x3dc) = 0;
                    S32(p, 0x3e8) = 0;
                } else {
                    S32(p, 0x3dc) = 1;
                    S32(p, 0x3e8) = 1;
                }
            } else if ((s16)a < -0x6000) {
                S32(p, 0x3dc) = 1;
                S32(p, 0x3e8) = 1;
            } else if ((s16)a < -0x2000) {
                S32(p, 0x3dc) = 3;
                S32(p, 0x3e8) = 3;
            } else if ((s16)a < 0x2000) {
                S32(p, 0x3dc) = 0;
                S32(p, 0x3e8) = 0;
            } else if ((s16)a < 0x6000) {
                S32(p, 0x3dc) = 2;
                S32(p, 0x3e8) = 2;
            } else {
                S32(p, 0x3dc) = 1;
                S32(p, 0x3e8) = 1;
            }
            return true;
        }
        return false;
    }
    if (fn_80240B5C(p) && S32(p, 0x46c) > 0) {
        S32(p, 0x46c) -= 30;
        if (S32(p, 0x46c) < 0) {
            S32(p, 0x46c) = 0;
        }
        fn_8024E3D8(p);
        S32(p, 0x464) = 0x3c;
        return true;
    }
    if (action == 0x11 || action == 0) {
        S32(p, 0x464) = 0xb4;
        return true;
    }
    JGeometry::TVec2<f32> d = hitDelta(p, pt);
    if (d.squared() <= JGeometry::TUtil<f32>::epsilon()) {
        d.x = lbl_8054028C;
        d.y = lbl_80540288;
    } else {
        d.normalize();
    }
    JGeometry::TVec3<f32> dir(d.x, d.y, lbl_8054028C);
    if (action == 1 || action == 0x19 || action == 0x1c) {
        dir *= lbl_805402A4;
        if (n > 4) {
            dir.z = lbl_805402A8;
        } else {
            dir.z = lbl_805402A0;
        }
    } else if (action == 2 || action == 0x17) {
        dir *= lbl_805402A0;
        if (n > 4) {
            dir.z = lbl_805402A8;
        } else {
            dir.z = lbl_805402A0;
        }
    } else if (action == 3) {
        dir *= lbl_80540290;
        if (n > 4) {
            dir.z = lbl_805402A8;
        } else {
            dir.z = lbl_805402A0;
        }
    } else if (action == 4 || action == 7) {
        dir *= lbl_805402AC;
        dir.z = lbl_805402A8;
    } else if (action == 5 || action == 8) {
        dir *= lbl_80540288;
        dir.z = lbl_805402A8;
    } else if (action == 6 || action == 9 || action == 0x13) {
        dir *= lbl_805402A4;
        dir.z = lbl_805402A8;
    } else if (action == 0x14 || action == 0x15) {
        dir.set(0.0f, 0.0f, 0.0f);
    } else if (action == 0x1b) {
        dir *= lbl_80540290;
    } else if (action == 0xb || action == 0xc) {
        dir.set(0.0f, 0.0f, 0.0f);
    } else if (action == 0x1a) {
        dir *= lbl_8054029C;
        dir.z = lbl_805402B0;
    }
    if (action == 0xa) {
        S32(p, 0x464) = 0x3c;
        ok = Player_RequestState(p, 0x35);
    } else if (action == 0xd) {
        if (PSVECMag((Vec*)(p + 0x35c)) < lbl_805402B4) {
            JGeometry::TVec3<f32> t(pt->x, pt->y, lbl_8054028C);
            ((JGeometry::TVec3<f32>*)(p + 0x35c))->set(*(JGeometry::TVec3<f32>*)(p + 0x8) - t);
            F32(p, 0x364) = lbl_8054028C;
            hitNormalize((JGeometry::TVec3<f32>*)(p + 0x35c));
            ((JGeometry::TVec3<f32>*)(p + 0x35c))->scale(lbl_805402B4);
        }
        if (S32(p, 0x1240) == 8) {
            Player_RequestState(p, 0x37);
        } else if (S32(p, 0x1240) != 2) {
            Player_RequestState(p, 2);
        }
    } else if (action == 0xe) {
        if (PSVECMag((Vec*)(p + 0x35c)) < lbl_805402B0) {
            JGeometry::TVec3<f32> t(pt->x, pt->y, lbl_8054028C);
            ((JGeometry::TVec3<f32>*)(p + 0x35c))->set(*(JGeometry::TVec3<f32>*)(p + 0x8) - t);
            F32(p, 0x364) = lbl_8054028C;
            hitNormalize((JGeometry::TVec3<f32>*)(p + 0x35c));
            ((JGeometry::TVec3<f32>*)(p + 0x35c))->scale(lbl_805402B0);
        }
        if (S32(p, 0x1240) == 8) {
            Player_RequestState(p, 0x37);
        } else if (S32(p, 0x1240) != 2) {
            Player_RequestState(p, 2);
        }
    } else if (action == 0xf) {
        if (PSVECMag((Vec*)(p + 0x35c)) < lbl_805402A8) {
            JGeometry::TVec3<f32> t(pt->x, pt->y, lbl_8054028C);
            ((JGeometry::TVec3<f32>*)(p + 0x35c))->set(*(JGeometry::TVec3<f32>*)(p + 0x8) - t);
            F32(p, 0x364) = lbl_8054028C;
            hitNormalize((JGeometry::TVec3<f32>*)(p + 0x35c));
            ((JGeometry::TVec3<f32>*)(p + 0x35c))->scale(lbl_805402A8);
        }
        if (S32(p, 0x1240) == 8) {
            Player_RequestState(p, 0x37);
        } else if (S32(p, 0x1240) != 2) {
            Player_RequestState(p, 2);
        }
    } else if (action == 0x10) {
        dir *= lbl_805402B8;
        ok = Player_RequestState(p, 0x37);
    } else if (action == 0x12) {
        S32(p, 0x464) = 0;
        ok = Player_RequestState(p, 0x33);
    } else if (action == 0x14) {
        ok = Player_RequestState(p, 0x40);
        S32(p, 0x464) = 0x3c;
        if (ok == 1) {
            if (fn_8022B1F8() || fn_8022B244()) {
                S32(p, 0xc9c) = 0x3c;
            } else {
                S32(p, 0xc9c) = 0x12c;
            }
        }
    } else if (action == 0x15) {
        ok = Player_RequestState(p, 0x40);
        S32(p, 0x464) = 0x3c;
        if (ok == 1) {
            if (fn_8022B1F8() || fn_8022B244()) {
                S32(p, 0xc9c) = 0x3c;
            } else {
                S32(p, 0xc9c) = 0x258;
            }
        }
    } else if (action == 0x1b) {
        if (S32(p, 0xc9c) <= 0) {
            fn_8024E694(p, 0x64, 1);
        }
        ok = Player_RequestState(p, 0x10);
        S32(p, 0x464) = 0x3c;
        if (ok == 1) {
            S32(p, 0xc9c) = 0x12c;
            F32(p, 0xc8c) = lbl_8054029C;
        }
    } else if (action == 0xb || action == 0xc) {
        ok = Player_RequestState(p, 0xc);
    } else {
        S32(p, 0x464) = 0x3c;
        ok = Player_RequestState(p, 0xf);
    }
    if (ok == 1) {
        F32(p, 0x350) = dir.x;
        F32(p, 0x354) = dir.y;
        F32(p, 0x358) = dir.z;
    }
    if ((u32)(action - 1) <= 8 || (u32)(action - 0x13) <= 2 || (u32)(action - 0x1a) <= 1 || action == 0x1c) {
        SpawnParticleEffect(PTR(p, 0x3b4), p + 0x8, 0x24a, 1, 1, 0, 0, 1, lbl_80540288);
        SpawnParticleEffect(PTR(p, 0x3b4), p + 0x8, 0x24b, 1, 1, 0, 0, 1, lbl_80540288);
        s32 room = S32(p, 0x3b4);
        if (room >= 8) {
            s32 no = S32(p, 0x4);
            Actor_CreateByID(GetActorPool(), 'PEFF', (void*)room, p + 0x8, (no & 3) | 0x28, -1, no);
        }
    }
    return true;
}

void fn_80272160(char* p, s32 a, s32 b, s32 c) { HitPlayerGroup(S32(p, 0x4), a, b, c); }
s32 fn_80272184(void) { return 4; }
s32 fn_8027218C(char* p) {
    if (S32(p, 0x1240) != 4) {
        return 0;
    }
    return S32(p, 0x45c);
}
s32 fn_802721A8(char* p) {
    U8(p, 0xcae) = 1;
    if (U8(p, 0x492) == 1) {
        return 4;
    }
    if (S32(p, 0xbf4) <= 0) {
        return 0;
    }
    if (fn_80241544(p) >= 2) {
        return S32(p, 0xbf4) + 2;
    }
    return S32(p, 0xbf4);
}
void fn_8027221C(char* p, s32 v) { S32(p, 0xbf4) = v; }
inline BOOL inBox(const f32* box, const f32* pt) {
    BOOL in = 0;
    f32 x = pt[0];
    f32 y;
    if (x >= box[0] && (y = pt[1]) >= box[1] && x < box[2] && y < box[3]) {
        in = 1;
    }
    return in;
}
bool fn_80272768(char* p, const f32* box, s32 room, s32 id) {
    if (!fn_802413F0(p)) {
        return 0;
    }
    if (room != S32(p, 0x3b4)) {
        return 0;
    }
    if (Player_GetPushedActorHandle(p) >= 0 && id != Player_GetPushedActorHandle(p)) {
        return 0;
    }
    if (!Player_IsPushing(p)) {
        return 0;
    }
    f32 x = F32(p, 0x8);
    f32 y = F32(p, 0xc);
    x += lbl_8046BD68[S32(p, 0x3dc)].x;
    y += lbl_8046BD68[S32(p, 0x3dc)].y;
    BOOL in = inBox2(box, x, y);
    if (!(u8)in) {
        return 0;
    }
    if (S32(p, 0xd94) < 0) {
        S32(p, 0xd94) = id;
    }
    return 1;
}
bool fn_802728AC(char* p, const f32* box, s32 room, s32 id) {
    if (!fn_802413F0(p)) {
        return 0;
    }
    if (room != S32(p, 0x3b4)) {
        return 0;
    }
    if (fn_8024FF6C(p) >= 0 && id != fn_8024FF6C(p)) {
        return 0;
    }
    if (!fn_8024FEFC(p)) {
        return 0;
    }
    f32 x = F32(p, 0x8);
    f32 y = F32(p, 0xc);
    x += lbl_8046BD48[S32(p, 0x3dc)].x;
    y += lbl_8046BD48[S32(p, 0x3dc)].y;
    BOOL in = inBox2(box, x, y);
    if (!(u8)in) {
        return 0;
    }
    if (S32(p, 0xda4) < 0) {
        S32(p, 0xda4) = id;
    }
    return 1;
}
#pragma push
bool fn_802729F0(char* __restrict p, s32 id) {
    for (int i = 0; i < 80; i++) {
        s32 v = S32(p, 0xef0);
        if (v >= 0 && v == id) return true;
        p += 4;
    }
    return false;
}
#pragma pop
BOOL fn_80272B4C(PlayerAreas* pa, const f32* pt) {
    for (int i = 0; i < 0x50; i++) {
        if (pa->mId[i] >= 0 && fn_802413F0((char*)pa) && pa->mOwner[i] == S32(pa, 0x3b4)) {
            if ((u8)inBox(pa->mBox[i], pt)) {
                return 1;
            }
        }
    }
    return 0;
}
BOOL fn_80272C20(char* p, const f32* box, s32 a, s32 b) {
    if (GetBusyLocked(p)) {
        return 0;
    }
    if (Player_GetField_0xce8(p)) {
        return 0;
    }
    if (U8(p, 0xcee) == 1) {
        return 0;
    }
    f32 x0 = box[0];
    f32 y0 = box[1];
    f32 x1 = box[2];
    f32 y1 = box[3];
    x0 -= 2.5f;
    y0 -= 2.5f;
    x1 += 2.5f;
    y1 += 2.5f;
    for (s32 i = 0; i < 8; i++) {
        JGeometry::TVec2<f32> pt;
        Player_GetCollisionProbePosition(p, i, &pt.x);
        bool in = (pt.x >= x0 && pt.y >= y0 && pt.x < x1 && pt.y < y1);
        if (!in) {
            goto add;
        }
    }
    return 0;
add:
    PlayerAreas* pa = (PlayerAreas*)p;
    for (int j = 0; j < 0x50; j++) {
        if (pa->mId[j] < 0) {
            pa->mId[j] = b;
            pa->mOwner[j] = a;
            pa->mBox[j][0] = box[0];
            pa->mBox[j][1] = box[1];
            pa->mBox[j][2] = box[2];
            pa->mBox[j][3] = box[3];
            return 1;
        }
    }
    return 0;
}
inline f32* roomOffset(s32 room) {
    char* r = GetAreaManager();
    return room < 8 ? (f32*)(r + 0xcc) : (f32*)(r + 0xdc);
}
u8 Player_IsRTriggered(char*);
u8 fn_8025F2CC(char*);
u8 Player_CanRequestState(char*, s32);
// Check whether the player can enter state 17 while touching the box in room coordinates.
bool Player_CanRequestState17InBox(char* player, const JGeometry::TBox2<f32>* box, s32 room) {
    if (room != S32(player, AREA_CHECK_ROOM)) {
        return false;
    }
    if (F32(player, AREA_CHECK_POSITION_Z) > 0.0f) {
        return false;
    }
    if (!Player_IsRTriggered(player)) {
        return false;
    }
    if (!fn_8025F2CC(player)) {
        return false;
    }
    if (!fn_802413F0(player)) {
        return false;
    }
    if (!Player_CanRequestState(player, PLAYER_STATE_17)) {
        return false;
    }
    JGeometry::TBox2<f32> area(*box);
    f32* areaOrigin = roomOffset(room);
    JGeometry::TVec2<f32> areaShift;
    areaShift.x = -areaOrigin[0];
    areaShift.y = -areaOrigin[1];
    area.addPos(areaShift);
    JGeometry::TBox2<f32> overlap(*(JGeometry::TBox2<f32>*)(player + AREA_CHECK_PLAYER_BOX));
    f32* playerOrigin = roomOffset(S32(player, AREA_CHECK_ROOM));
    JGeometry::TVec2<f32> playerShift;
    playerShift.x = -playerOrigin[0];
    playerShift.y = -playerOrigin[1];
    overlap.addPos(playerShift);
    overlap.i.setMax(area.i);
    overlap.f.setMin(area.f);
    bool intersects = false;
    if (overlap.f.x >= overlap.i.x && overlap.f.y >= overlap.i.y) {
        intersects = true;
    }
    return intersects;
}
extern "C" u8 fn_8025F590(char*);
extern "C" u8 Player_GetField_0x454(char*);
inline bool boxHit(const JGeometry::TBox2<f32>& m, const JGeometry::TBox2<f32>& b) {
    JGeometry::TBox2<f32> c(m);
    c.i.setMax(b.i);
    c.f.setMin(b.f);
    bool r = 0;
    if (c.f.x >= c.i.x && c.f.y >= c.i.y) {
        r = 1;
    }
    return r;
}
#pragma opt_lifetimes off
// Tests a room-relative overlap with the carried object's bounds and returns its center on a hit.
bool fn_80273518(char* player, const JGeometry::TBox2<f32>* targetBox, s32 targetRoom, f32* hitCenter) {
    char* carriedActor;
    s32 playerRoom;
    f32 playerMaxX, playerMinY, playerMinX, targetMinX, targetMinY, targetMaxX, targetMaxY, playerMaxY;
    f32 actorMinX, actorMaxY, actorMaxX, actorMinY;
    if (!fn_802413F0(player)) {
        return false;
    }
    if (GetBusyLocked(player)) {
        return false;
    }
    if (Player_GetField_0x454(player)) {
        return false;
    }
    if (targetRoom != S32(player, 0x3b4)) {
        return false;
    }
    targetMinX = targetBox->i.x;
    targetMinY = targetBox->i.y;
    targetMaxX = targetBox->f.x;
    targetMaxY = targetBox->f.y;
    f32* targetOrigin = roomOffset(targetRoom);
    JGeometry::TVec2<f32> targetOffset;
    targetOffset.x = -targetOrigin[0];
    targetOffset.y = -targetOrigin[1];
    targetMinX += targetOffset.x;
    targetMinY += targetOffset.y;
    targetMaxX += targetOffset.x;
    targetMaxY += targetOffset.y;
    if (targetRoom != S32(player, 0x3b4) && (S32(player, 0x3b4) != 8 || targetRoom >= 8)) {
        return false;
    }
    if (U8(player, 0x459) != 0) {
        if (fn_8025F590(player)) {
            playerMinX = -8.0f;
            playerMinY = -8.0f;
            playerMaxX = 8.0f;
            playerMaxY = 8.0f;
            f32* carryOrigin = roomOffset(S32(player, 0x3b4));
            f32 offsetX = -carryOrigin[0], offsetY = -carryOrigin[1];
            playerMinX += offsetX;
            playerMinY += offsetY;
            playerMaxX += offsetX;
            playerMaxY += offsetY;
            f32 carryX = F32(player,0x2f4), carryY = F32(player,0x2f8);
            playerMinX += carryX;
            playerMinY += carryY;
            playerMaxX += carryX;
            playerMaxY += carryY;
            f32 overlapMinX = playerMinX, overlapMinY = playerMinY, overlapMaxX = playerMaxX, overlapMaxY = playerMaxY;
            if (overlapMinX <= targetMinX) overlapMinX = targetMinX;
            if (overlapMinY <= targetMinY) overlapMinY = targetMinY;
            if (overlapMaxX >= targetMaxX) overlapMaxX = targetMaxX;
            if (overlapMaxY >= targetMaxY) overlapMaxY = targetMaxY;
            bool overlaps = false;
            if (overlapMaxX >= overlapMinX && overlapMaxY >= overlapMinY) overlaps = true;
            if (overlaps) {
                hitCenter[0] = 0.5f * (playerMinX - playerMaxX) + playerMaxX;
                hitCenter[1] = 0.5f * (playerMinY - playerMaxY) + playerMaxY;
                return true;
            }
        } else {
            carriedActor = (char*)ActorPool_GetByHandle(GetActorPool(), S32(player, 0xd68));
            if (carriedActor != NULL) {
                actorMinX = ((Actor*)carriedActor)->field_60;
                actorMinY = ((Actor*)carriedActor)->field_64;
                actorMaxX = ((Actor*)carriedActor)->field_68;
                actorMaxY = ((Actor*)carriedActor)->field_6C;
                playerRoom = S32(player, 0x3b4);
                f32* carryOrigin = roomOffset(playerRoom);
                f32 offsetX = -carryOrigin[0], offsetY = -carryOrigin[1];
                actorMinX += offsetX;
                actorMinY += offsetY;
                actorMaxX += offsetX;
                actorMaxY += offsetY;
                f32 carryX = F32(player,0x2f4), carryY = F32(player,0x2f8);
                actorMinX += carryX;
                actorMinY += carryY;
                actorMaxX += carryX;
                actorMaxY += carryY;
                f32 overlapMinX = actorMinX, overlapMinY = actorMinY, overlapMaxX = actorMaxX, overlapMaxY = actorMaxY;
                if (overlapMinX <= targetMinX) overlapMinX = targetMinX;
                if (overlapMinY <= targetMinY) overlapMinY = targetMinY;
                if (overlapMaxX >= targetMaxX) overlapMaxX = targetMaxX;
                if (overlapMaxY >= targetMaxY) overlapMaxY = targetMaxY;
                bool overlaps = false;
                if (overlapMaxX >= overlapMinX && overlapMaxY >= overlapMinY) overlaps = true;
                if (overlaps) {
                    hitCenter[0] = 0.5f * (actorMinX - actorMaxX) + actorMaxX;
                    hitCenter[1] = 0.5f * (actorMinY - actorMaxY) + actorMaxY;
                    ((Actor*)carriedActor)->v16();
                    return true;
                }
            }
        }
    }
    return false;
}
#pragma opt_lifetimes reset
s32 fn_80241864(char*);
// Returns whether the player can be picked up (state 0x19) and touches `box`, given in room `room`'s
// coordinates. Both boxes are made room-relative first, so a player on a TV room (below 8) can also be
// tested against room 8. A dying player with no health left qualifies without the state check if +0xcfc is set.
bool Player_CanBePickedUpInBox(char* player, const JGeometry::TBox2<f32>* box, s32 room) {
    if (!fn_802413F0(player)) {
        return 0;
    }
    if (room != S32(player, 0x3b4) && (S32(player, 0x3b4) >= 8 || room != 8)) {
        return 0;
    }
    if (F32(player, 0x10) > 0.0f) {
        return 0;
    }
    bool isDowned;
    if (isDying(player)) {
        isDowned = 0;
        if (fn_80241864(player) <= 0 && U8(player, 0xcfc) != 0) {
            isDowned = 1;
        }
        if (isDowned) {
            goto testOverlap;
        }
    }
    if (!Player_CanRequestState(player, 0x19)) {
        return 0;
    }
testOverlap:
    JGeometry::TBox2<f32> targetBox(*box);
    f32* targetOrigin = roomOffset(room);
    JGeometry::TVec2<f32> targetOffset;
    targetOffset.x = -targetOrigin[0];
    targetOffset.y = -targetOrigin[1];
    targetBox.addPos(targetOffset);
    JGeometry::TBox2<f32> overlap(*(JGeometry::TBox2<f32>*)(player + 0x4d0));
    f32* playerOrigin = roomOffset(S32(player, 0x3b4));
    JGeometry::TVec2<f32> playerOffset;
    playerOffset.x = -playerOrigin[0];
    playerOffset.y = -playerOrigin[1];
    overlap.addPos(playerOffset);
    overlap.i.setMax(targetBox.i);
    overlap.f.setMin(targetBox.f);
    bool overlaps = 0;
    if (overlap.f.x >= overlap.i.x && overlap.f.y >= overlap.i.y) {
        overlaps = 1;
    }
    return overlaps;
}
// Tests whether `box` (in room `room`, coming from direction `attackDir`) overlaps the player's
// box at +0x5ec while the player stands on the ground facing it. On a hit it optionally spawns the
// spark effects and plays the sound (only once per cooldown) and restarts the 5-frame cooldown.
bool fn_80272224(char* player, const f32* box, s32 room, s32 attackDir, u8 spawnEffect, u8 playSound) {
    if (!fn_802413F0(player)) {
        return 0;
    }
    if (room != S32(player, 0x3b4)) {
        return 0;
    }
    if (F32(player, 0x10) > 0.0f) {
        return 0;
    }
    if (U8(player, 0xb98) == 0) {
        return 0;
    }
    if (Player_IsLinked(player) && Player_GetFormation(player) == 5) {
        return 0;
    }
    if (fn_80241200(player)) {
        return 0;
    }
    if (attackDir < 0) {
        return 0;
    }
    // Only hits coming from the direction the player faces count.
    if (S32(player, 0x3ec) >= 0 && attackDir >= 0) {
        switch (S32(player, 0x3ec)) {
        case 0:
            if (attackDir != 1) return 0;
            break;
        case 1:
            if (attackDir != 0) return 0;
            break;
        case 2:
            if (attackDir != 3) return 0;
            break;
        case 3:
            if (attackDir != 2) return 0;
            break;
        }
    }
    JGeometry::TBox2<f32>* playerBox = (JGeometry::TBox2<f32>*)(player + 0x5ec);
    JGeometry::TBox2<f32> overlap(*playerBox);
    const JGeometry::TBox2<f32>* other = (const JGeometry::TBox2<f32>*)box;
    overlap.i.setMax(other->i);
    overlap.f.setMin(other->f);
    bool hit = 0;
    if (overlap.f.x >= overlap.i.x && overlap.f.y >= overlap.i.y) {
        hit = 1;
    }
    if (hit) {
        if (spawnEffect == 1 && S32(player, 0x3f4) <= 0) {
            JGeometry::TVec3<f32> center;
            center.x = 0.5f * (playerBox->i.x - playerBox->f.x) + playerBox->f.x;
            center.y = 0.5f * (playerBox->i.y - playerBox->f.y) + playerBox->f.y;
            center.z = F32(player, 0x10);
            SpawnParticleEffect(PTR(player, 0x3b4), &center, 0x117, 1, 1, 0, NULL, 1, 1.0f);
            SpawnParticleEffect(PTR(player, 0x3b4), &center, 0x118, 1, 1, 0, NULL, 1, 1.0f);
        }
        if (playSound == 1 && S32(player, 0x3f4) <= 0) {
            PlayPlayerSound(player, 0x20003);
        }
        S32(player, 0x3f4) = 5;
        return 1;
    }
    return 0;
}
u8 Player_GetField_0x454(char*);
inline bool areaTail(char* p, const f32* box, f32 h) {
    char* base = (char*)PTR(p, 0x3b4);
    if (*(u8*)((s32)GetAreaManager() + 0x10000 + base + 0x31df) == 0 && F32(p, 0x10) > h) {
        return 0;
    }
    if (U8(p, 0xcee) != 0) {
        return 0;
    }
    if (U8(p, 0x1216) != 0) {
        return 0;
    }
    if (U8(p, 0x1215) != 0) {
        return 0;
    }
    if (U8(p, 0xcf0) != 0) {
        return 0;
    }
    if (S32(p, 0x1238) > 0) {
        return 0;
    }
    if (!fn_802413F0(p)) {
        return 0;
    }
    JGeometry::TBox2<f32> b(*(JGeometry::TBox2<f32>*)(p + 0x4c0));
    const JGeometry::TBox2<f32>* o = (const JGeometry::TBox2<f32>*)box;
    b.i.setMax(o->i);
    b.f.setMin(o->f);
    bool r = 0;
    if (b.f.x >= b.i.x && b.f.y >= b.i.y) {
        r = 1;
    }
    return r;
}
inline bool areaCheck(char* p, const f32* box, s32 room, u8 force, f32 h) {
    if (room != S32(p, 0x3b4)) {
        return 0;
    }
    if (!force && isDying(p)) {
        return 0;
    }
    if (Player_GetField_0x454(p)) {
        return 0;
    }
    return areaTail(p, box, h);
}
inline BOOL areaTailB(char* p, const f32* box, f32 h) {
    char* base = (char*)PTR(p, 0x3b4);
    if (*(u8*)((s32)GetAreaManager() + 0x10000 + base + 0x31df) == 0 && F32(p, 0x10) > h) {
        return 0;
    }
    if (U8(p, 0xcee) != 0) {
        return 0;
    }
    if (U8(p, 0x1216) != 0) {
        return 0;
    }
    if (U8(p, 0x1215) != 0) {
        return 0;
    }
    if (U8(p, 0xcf0) != 0) {
        return 0;
    }
    if (S32(p, 0x1238) > 0) {
        return 0;
    }
    if (!fn_802413F0(p)) {
        return 0;
    }
    JGeometry::TBox2<f32> b(*(JGeometry::TBox2<f32>*)(p + 0x4c0));
    const JGeometry::TBox2<f32>* o = (const JGeometry::TBox2<f32>*)box;
    b.i.setMax(o->i);
    b.f.setMin(o->f);
    BOOL r = 0;
    if (b.f.x >= b.i.x && b.f.y >= b.i.y) {
        r = 1;
    }
    return r;
}
inline BOOL areaCheckB(char* p, const f32* box, s32 room, u8 force, f32 h) {
    if (room != S32(p, 0x3b4)) {
        return 0;
    }
    if (!force && isDying(p)) {
        return 0;
    }
    if (Player_GetField_0x454(p)) {
        return 0;
    }
    return areaTailB(p, box, h);
}
bool fn_802730D8(char* p, const f32* box, s32 room, u8 force, f32 h) { return areaCheck(p, box, room, force, h); }
// Returns true if the player is vulnerable (not invulnerable/busy, +0x42c clear,
// in `room`, not dying, +0x454 clear, grounded unless the room allows airborne hits,
// and active) and their body box (+0x4c0) overlaps `box`.
bool Player_IsVulnerableInBox(char* player, const f32* box, s32 room) {
    if ((u8)isBusy(player)) {
        return 0;
    }
    if (U8(player, 0x42c) != 0) {
        return 0;
    }
    if (room != S32(player, 0x3b4)) {
        return 0;
    }
    if (isDying(player)) {
        return 0;
    }
    if (Player_GetField_0x454(player)) {
        return 0;
    }
    return areaTail(player, box, 0.0f);
}
BOOL Player_RegisterArea(char* p, const f32* box, s32 a, s32 b) {
    if (GetBusyLocked(p)) {
        return 0;
    }
    PlayerAreas* pa = (PlayerAreas*)p;
    for (int i = 0; i < 0x50; i++) {
        if (pa->mId[i] < 0) {
            pa->mId[i] = b;
            pa->mOwner[i] = a;
            pa->mBox[i][0] = box[0];
            pa->mBox[i][1] = box[1];
            pa->mBox[i][2] = box[2];
            pa->mBox[i][3] = box[3];
            return 1;
        }
    }
    return 0;
}
}

extern "C" {
inline void setAround(JGeometry::TBox2<f32>* b, const JGeometry::TVec2<f32>& c, f32 r) {
    b->set(c.x - r, c.y - r, r + c.x, r + c.y);
}
inline bool boxOverlap(const JGeometry::TBox2<f32>& a, const JGeometry::TBox2<f32>* o) {
    JGeometry::TBox2<f32> b(a);
    b.i.setMax(o->i);
    b.f.setMin(o->f);
    bool r = 0;
    if (b.f.x >= b.i.x && b.f.y >= b.i.y) {
        r = 1;
    }
    return r;
}
// While the player's attack is active (+0x458 == 1), tests box (room-local) against
// the player's inner (+0x4a0) and outer (+0x4b0) attack boxes. On a hit, writes the
// hit point to out (centre of both boxes, or of the outer box alone) and returns 1.
// checkOuter enables the outer box; useCombinedCentre picks which centre it reports.
u8 Player_CheckAttackBoxHit(char* p, JGeometry::TBox2<f32>* box, f32* out, s32 checkOuter, s32 useCombinedCentre) {
    if (!fn_802413F0(p)) {
        return 0;
    }
    if (GetBusyLocked(p)) {
        return 0;
    }
    if (Player_GetField_0x454(p)) {
        return 0;
    }
    if (U8(p, 0x458) == 1) {
        JGeometry::TBox2<f32> inner(*(JGeometry::TBox2<f32>*)(p + 0x4a0));
        f32* offset = roomOffset(S32(p, 0x3b4));
        JGeometry::TVec2<f32> toLocal;
        toLocal.x = -offset[0];
        toLocal.y = -offset[1];
        inner.addPos(toLocal);
        JGeometry::TBox2<f32> outer(*(JGeometry::TBox2<f32>*)(p + 0x4b0));
        f32* offset2 = roomOffset(S32(p, 0x3b4));
        JGeometry::TVec2<f32> toLocal2;
        toLocal2.x = -offset2[0];
        toLocal2.y = -offset2[1];
        outer.addPos(toLocal2);
        if (boxOverlap(inner, box)) {
            out[0] = (outer.f.x + (outer.i.x + (inner.i.x + inner.f.x))) / 4.0f;
            out[1] = (outer.f.y + (outer.i.y + (inner.i.y + inner.f.y))) / 4.0f;
            return 1;
        }
        if ((u8)checkOuter && boxOverlap(outer, box)) {
            if ((u8)useCombinedCentre) {
                out[0] = (outer.f.x + (outer.i.x + (inner.i.x + inner.f.x))) / 4.0f;
                out[1] = (outer.f.y + (outer.i.y + (inner.i.y + inner.f.y))) / 4.0f;
                return 1;
            }
            out[0] = 0.5f * (outer.i.x - outer.f.x) + outer.f.x;
            out[1] = 0.5f * (outer.i.y - outer.f.y) + outer.f.y;
            return 1;
        }
    }
    return 0;
}
bool fn_80273C30(void* a, void* b, void* c, void* d) {
    if (((bool (*)(void*, void*, void*, void*))fn_80274238)(a, b, c, d)) {
        return 1;
    }
    if (fn_802576CC(a, b, c, d)) {
        return 1;
    }
    if (fn_802575B8(a, b, c, d)) {
        return 1;
    }
    if (fn_802574CC(a, b, c, d)) {
        return 1;
    }
    if (Player_FindAttackBoxOverlap(a, b, c, d)) {
        return 1;
    }
    return fn_80256F44(a, b, c, d) != 0;
}
bool fn_80273D44(void* a, void* b, void* c, void* d) {
    if (((bool (*)(void*, void*, void*, void*))fn_80274238)(a, b, c, d)) {
        return 1;
    }
    if (fn_802576CC(a, b, c, d)) {
        return 1;
    }
    if (fn_802575B8(a, b, c, d)) {
        return 1;
    }
    if (fn_802574CC(a, b, c, d)) {
        return 1;
    }
    if (fn_802573E0(a, b, c, d)) {
        return 1;
    }
    if (Player_FindAttackBoxOverlap(a, b, c, d)) {
        return 1;
    }
    return fn_80256F44(a, b, c, d) != 0;
}
inline u8 hitCheck8(char* p, const f32* box, s32 room) {
    if (room != S32(p, 0x3b4)) {
        return 0;
    }
    if (isDying(p)) {
        return 0;
    }
    if (Player_GetField_0x454(p)) {
        return 0;
    }
    return areaTail(p, box, 8.0f);
}
// Tests whether a galloping player's body box overlaps `targetBox` (in room `room`, within
// 8.0f height). Marks +0x492 so damage queries treat the hit as a gallop trample (power 4),
// and writes the hit position in world coordinates to `hitPos` when it connects.
u8 Player_CheckGallopHit(char* player, const JGeometry::TBox2<f32>* targetBox, s32 room, f32* hitPos) {
    enum {
        GALLOP_POS_X = 0x8,
        GALLOP_POS_Y = 0xc,
        GALLOP_ROOM = 0x3b4,
        GALLOP_HIT_ACTIVE = 0x492,
    };
    const f32* box = (const f32*)targetBox;
    U8(player, GALLOP_HIT_ACTIVE) = 0;
    if (!fn_802413F0(player)) {
        return 0;
    }
    if (room != S32(player, GALLOP_ROOM)) {
        return 0;
    }
    BOOL hit = 0;
    if (fn_80247BD4(player) > 0) {
        hit = areaCheckB(player, box, room, 0, 8.0f);
        if ((u8)hit == 1) {
            hitPos[0] = F32(player, GALLOP_POS_X);
            hitPos[1] = F32(player, GALLOP_POS_Y);
        }
        U8(player, GALLOP_HIT_ACTIVE) = 1;
    }
    if ((u8)hit == 1) {
        f32* origin = roomOffset(room);
        hitPos[0] += origin[0];
        hitPos[1] += origin[1];
    }
    return (u8)hit;
}
u8 fn_80273E7C(char* p, const JGeometry::TBox2<f32>* box, s32 room, f32* out, s32 arg) {
    if (!fn_802413F0(p)) {
        return 0;
    }
    if (room != S32(p, 0x3b4)) {
        return 0;
    }
    JGeometry::TBox2<f32> b(*box);
    f32* o = roomOffset(room);
    JGeometry::TVec2<f32> n;
    n.x = -o[0];
    n.y = -o[1];
    b.addPos(n);
    u8 r = Player_CheckAttackBoxHit(p, &b, out, arg, 0);
    if (r == 1) {
        f32* o2 = roomOffset(room);
        out[0] += o2[0];
        out[1] += o2[1];
    }
    return (u8)r;
}
u8 fn_80274238(char* p, const JGeometry::TBox2<f32>* box, s32 room, f32* out, s32 arg) {
    U8(p, 0x492) = 0;
    if (!fn_802413F0(p)) {
        return 0;
    }
    if (room != S32(p, 0x3b4)) {
        return 0;
    }
    JGeometry::TBox2<f32> b(*box);
    f32* o = roomOffset(room);
    JGeometry::TVec2<f32> n;
    n.x = -o[0];
    n.y = -o[1];
    b.addPos(n);
    u8 r = Player_CheckAttackBoxHit(p, &b, out, arg, 1);
    if (r == 1) {
        f32* o2 = roomOffset(room);
        out[0] += o2[0];
        out[1] += o2[1];
    }
    if (!(u8)r) {
        r = Player_CheckGallopHit(p, box, room, out);
    }
    return (u8)r;
}
u8 fn_8023434C(s32);
void Player_SetAttackBoxesFromSpinAngle(char*);
inline bool isSolo(char* p) { return Player_GetFormation(p) == 3 && !fn_8023434C(S32(p, 0x4)); }
void Player_UpdateRepeatedSpin(char* player) {
    // Advance the spin animation and rotate the attack boxes relative to the starting direction.
    if (Player_GetFormation(player) == 3 && !fn_8023434C(S32(player, SPIN_PLAYER_INDEX))) {
        U8(player, SPIN_ANIM_TIMER)++;
    } else if (U8(player, SPIN_ANIM_TIMER) >= 0xe && U8(player, SPIN_ANIM_TIMER) < 0x25) {
        U8(player, SPIN_ANIM_TIMER) += 2;
        if (U8(player, SPIN_ANIM_TIMER) > 0x25) {
            U8(player, SPIN_ANIM_TIMER) = 0x25;
        }
    } else {
        U8(player, SPIN_ANIM_TIMER)++;
    }
    S16(player, SPIN_ANGLE) = 0;
    if (U8(player, SPIN_ANIM_TIMER) < 6) {
        U8(player, SPIN_ANIM_FRAME) = 8;
    } else if (U8(player, SPIN_ANIM_TIMER) < 8) {
        U8(player, SPIN_ANIM_FRAME) = 9;
    } else if (U8(player, SPIN_ANIM_TIMER) < 9) {
        U8(player, SPIN_ANIM_FRAME) = 10;
    } else if (U8(player, SPIN_ANIM_TIMER) < SPIN_LOOP_START) {
        U8(player, SPIN_ANIM_FRAME) = 0;
    } else if (U8(player, SPIN_ANIM_TIMER) < 0x1f) {
        U8(player, SPIN_ANIM_FRAME) = ((U8(player, SPIN_ANIM_TIMER) - SPIN_LOOP_START) / 3 + 1) & 7;
        S16(player, SPIN_ANGLE) = (U8(player, SPIN_ANIM_TIMER) - SPIN_LOOP_START) * SPIN_ANGLE_STEP;
    } else if (U8(player, SPIN_ANIM_TIMER) < SPIN_LOOP_END) {
        U8(player, SPIN_ANIM_FRAME) = ((U8(player, SPIN_ANIM_TIMER) - SPIN_LOOP_START) / 3 + 1) & 7;
        S16(player, SPIN_ANGLE) = (U8(player, SPIN_ANIM_TIMER) - SPIN_LOOP_START) * SPIN_ANGLE_STEP;
    } else {
        fn_802A20F0(lbl_8053AC98, player + SPIN_POSITION, S32(player, SPIN_PLAYER_INDEX), PTR(player, SPIN_MAP), 0, 1);
        S32(player, SPIN_COMPLETED_TURNS)++;
        s32 turnLimit;
        if (Player_GetFormation(player) == 3 && !fn_8023434C(S32(player, SPIN_PLAYER_INDEX))) {
            turnLimit = 6;
        } else {
            turnLimit = 12;
        }
        if (S32(player, SPIN_COMPLETED_TURNS) < turnLimit) {
            U8(player, SPIN_ANIM_TIMER) = SPIN_LOOP_START;
            U8(player, SPIN_ANIM_FRAME) = 0;
        } else {
            U8(player, SPIN_ANIM_FRAME) = 11;
            Player_RequestState(player, 0xc);
        }
        S16(player, SPIN_ANGLE) = 0;
    }
    switch (S32(player, SPIN_DIRECTION)) {
    case 0:
        break;
    case 1:
        S16(player, SPIN_ANGLE) += 0x8000;
        break;
    case 2:
        S16(player, SPIN_ANGLE) += 0x4000;
        break;
    case 3:
        S16(player, SPIN_ANGLE) -= 0x4000;
        break;
    }
    Player_SetAttackBoxesFromSpinAngle(player);
}
// Spin attack: advances the swing frame (+0x3FA) and sets the sword sprite (+0x3FB) and the
// sword angle (+0x11C0) for it: a wind-up, then a full turn (slower, 0xAAA per frame, for a lone
// player in mode 3; 0x1000 per frame otherwise), then back to the normal state. The angle is
// turned to the facing (+0x3DC) and mirrored when the room is flipped, then the sword is updated.
void Player_UpdateSpinAttackSwing(char* player) {
    U8(player, 0x3fa)++;
    S16(player, 0x11c0) = 0;
    if (Player_GetFormation(player) == 3 && !fn_8023434C(S32(player, 0x4))) {
        if (U8(player, 0x3fa) < 3) {
            U8(player, 0x3fb) = 9;
            S16(player, 0x11c0) = -0x6000;
        } else if (U8(player, 0x3fa) < 7) {
            U8(player, 0x3fb) = 8;
            S16(player, 0x11c0) = -0x7000;
        } else if (U8(player, 0x3fa) < 8) {
            U8(player, 0x3fb) = 9;
            S16(player, 0x11c0) = -0x6000;
        } else if (U8(player, 0x3fa) < 9) {
            U8(player, 0x3fb) = 10;
            S16(player, 0x11c0) = -0x4000;
        } else if (U8(player, 0x3fa) < 10) {
            U8(player, 0x3fb) = 0;
            S16(player, 0x11c0) = -0x2000;
        } else if (U8(player, 0x3fa) < 31) {
            U8(player, 0x3fb) = ((U8(player, 0x3fa) - 10) / 3 + 1) & 7;
            S16(player, 0x11c0) = (U8(player, 0x3fa) - 10) * 0xaaa;
        } else if (U8(player, 0x3fa) < 34) {
            U8(player, 0x3fb) = 11;
            S16(player, 0x11c0) = (U8(player, 0x3fa) - 10) * 0xaaa;
        } else {
            U8(player, 0x3fb) = 11;
            fn_802A20F0(lbl_8053AC98, player + 0x8, S32(player, 0x4), PTR(player, 0x3b4), 0, 1);
            Player_RequestState(player, 0);
        }
    } else {
        if (U8(player, 0x3fa) < 3) {
            U8(player, 0x3fb) = 9;
            S16(player, 0x11c0) = -0x6000;
        } else if (U8(player, 0x3fa) < 7) {
            U8(player, 0x3fb) = 8;
            S16(player, 0x11c0) = -0x7000;
        } else if (U8(player, 0x3fa) < 8) {
            U8(player, 0x3fb) = 9;
            S16(player, 0x11c0) = -0x6000;
        } else if (U8(player, 0x3fa) < 9) {
            U8(player, 0x3fb) = 10;
            S16(player, 0x11c0) = -0x4000;
        } else if (U8(player, 0x3fa) < 10) {
            U8(player, 0x3fb) = 0;
            S16(player, 0x11c0) = -0x2000;
        } else if (U8(player, 0x3fa) < 24) {
            U8(player, 0x3fb) = ((U8(player, 0x3fa) - 10) / 2 + 1) & 7;
            S16(player, 0x11c0) = (U8(player, 0x3fa) - 10) * 0x1000;
        } else if (U8(player, 0x3fa) < 26) {
            U8(player, 0x3fb) = 11;
            S16(player, 0x11c0) = (U8(player, 0x3fa) - 10) * 0x1000;
        } else {
            U8(player, 0x3fb) = 11;
            fn_802A20F0(lbl_8053AC98, player + 0x8, S32(player, 0x4), PTR(player, 0x3b4), 0, 1);
            Player_RequestState(player, 0);
        }
    }
    switch (S32(player, 0x3dc)) {
    case 0:
        break;
    case 1:
        S16(player, 0x11c0) += 0x8000;
        break;
    case 2:
        S16(player, 0x11c0) += 0x4000;
        break;
    case 3:
        S16(player, 0x11c0) -= 0x4000;
        break;
    }
    char* room = (char*)PTR(player, 0x3b4);
    if (*(u8*)((s32)GetAreaManager() + 0x10000 + room + 0x31df) != 0) {
        S16(player, 0x11c0) = -S16(player, 0x11c0);
    }
    Player_SetAttackBoxesFromSpinAngle(player);
}

extern "C" void UpdateEmitterPosition(void*,void*,s32,s32,s32);
extern "C" void Player_SetReversedFacingBoxes(char*);
void fn_80274CB8(char* p) {
    f32 epsilon;
    f32 eps;
    f32 neg;
    f32 d;
    bool b7;
    bool b8;
    bool b9;
    s32 idx;
    u8 st;
    const u8* t;
    const f32* v;
    s32 id;
    void* a;
    const u8* tb;
    char* self;

    self = p;
    tb = (const u8*)liftDataPrefix;

    f32 height = F32(self,0x10);
    if (height > lbl_8054028C) {
        st = U8(self, 0x3f8);
        if (U8(self,0x3f8) < 4) {
            U8(self, 0x3f8) = st + 1;
            U8(self, 0x3f9) = 0;
        } else if (U8(self,0x3f8) < 8) {
            U8(self, 0x3f8) = st + 1;
            U8(self, 0x3f9) = 2;
        } else {
            U8(self, 0x3f8) = 8;
            U8(self, 0x3f9) = 4;
        }
        return;
    }

    b9=liftPositionsEqual(*(JGeometry::TVec3<f32>*)(self+8),*(JGeometry::TVec3<f32>*)(self+0x14),JGeometry::TUtilf::epsilon(),height);
    if (b9) {
        U8(self, 0x3f8) = 0;
    } else {
        U8(self, 0x3f8) = U8(self, 0x3f8) + 1;
        if (U8(self, 0x3f8) >= 0x1c) {
            U8(self, 0x3f8) = 0;
        }
    }

    if(U8(self,0x403)>=0xa8) {
        if (U8(self,0x3f8) < 4) {
            U8(self, 0x3f9) = 0;
        } else if (U8(self,0x3f8) < 8) {
            U8(self, 0x3f9) = 2;
        } else if (U8(self,0x3f8) < 10) {
            U8(self, 0x3f9) = 4;
        } else if (U8(self,0x3f8) < 14) {
            U8(self, 0x3f9) = 6;
        } else if (U8(self,0x3f8) < 18) {
            U8(self, 0x3f9) = 0;
        } else if (U8(self,0x3f8) < 22) {
            U8(self, 0x3f9) = 2;
        } else if (U8(self,0x3f8) < 24) {
            U8(self, 0x3f9) = 4;
        } else {
            U8(self, 0x3f9) = 6;
        }
        } else {
        if (U8(self,0x3f8) < 4) {
            U8(self, 0x3f9) = liftFrames[S32(self,0x3dc)][0];
        } else if (U8(self,0x3f8) < 6) {
            U8(self, 0x3f9) = liftFrames[S32(self,0x3dc)][1];
        } else if (U8(self,0x3f8) < 10) {
            U8(self, 0x3f9) = liftFrames[S32(self,0x3dc)][2];
        } else if (U8(self,0x3f8) < 14) {
            U8(self, 0x3f9) = liftFrames[S32(self,0x3dc)][3];
        } else if (U8(self,0x3f8) < 18) {
            U8(self, 0x3f9) = liftFrames[S32(self,0x3dc)][4];
        } else if (U8(self,0x3f8) < 20) {
            U8(self, 0x3f9) = liftFrames[S32(self,0x3dc)][5];
        } else if (U8(self,0x3f8) < 24) {
            U8(self, 0x3f9) = liftFrames[S32(self,0x3dc)][6];
        } else {
            U8(self, 0x3f9) = liftFrames[S32(self,0x3dc)][7];
        }
        }
    if (S32(self, 0x3b4) >= 8) {
        if (U8(self, 0x403) >= 0x30 && (U8(self, 0x404) & 2) == 0) {
            U8(self, 0x3f9) = U8(self, 0x3f9) + 1;
        }
    }

    if(U8(self,0x403)<0xa7) {
        v=liftOffsets[S32(self,0x3dc)];
        F32(self,0x12a4)=v[0];
        F32(self,0x12a8)=v[1];
        F32(self,0x12ac)=v[2];
    } else {
        v=liftChargedOffsets[S32(self,0x3dc)];
        F32(self,0x12a4)=v[0];
        F32(self,0x12a8)=v[1];
        F32(self,0x12ac)=v[2];
    }
    *(JGeometry::TVec3<f32>*)(self + 0x12a4) += *(JGeometry::TVec3<f32>*)(self + 0x8);

    F32(self, 0x127c) = F32(self, 0x12a4);
    F32(self, 0x1280) = F32(self, 0x12a8);
    F32(self, 0x1284) = F32(self, 0x12ac);
    F32(self, 0x1294) = F32(self, 0x12a4);
    F32(self, 0x1298) = F32(self, 0x12a8);
    F32(self, 0x129c) = F32(self, 0x12ac);

    id = S32(self, 0x12c0);
    if (id >= 0) {
        a = ActorPool_GetByHandle(GetActorPool(), id);
        if (a != NULL) {
            *(JGeometry::TVec3<f32>*)((char*)a + 0xc) = *(JGeometry::TVec3<f32>*)(self + 0x12a4);
        } else S32(self,0x12c0)=-1;
    }

    if(U8(self,0x403)<0xa8) {
        if(fn_80241544(self)>=2 || U8(self,0x403)<=0x30) U8(self,0x403)++;
        if(U8(self,0x403)==0x30) {
            if(PTR(self,0x12b0)) {
                ((JPABaseEmitter*)PTR(self,0x12b0))->becomeInvalidEmitter();
                PTR(self,0x12b0)=0;
            }
            if(!PTR(self,0x1274)) {
                PTR(self,0x1274)=SpawnParticleEffect(PTR(self,0x3b4),self+0x12a4,0xcb,0,-1,0,self+0x1278,1,1.0f);
                if(PTR(self,0x1274)) ((JPABaseEmitter*)PTR(self,0x1274))->mFlags|=0x40;
            }
            if(!PTR(self,0x128c)) {
                PTR(self,0x128c)=SpawnParticleEffect(PTR(self,0x3b4),self+0x12a4,0xcc,0,-1,0,self+0x1290,1,1.0f);
                if(PTR(self,0x128c)) ((JPABaseEmitter*)PTR(self,0x128c))->mFlags|=0x40;
            }
            if(!PTR(self,0x12b4)) {
                if(fn_80241544(self)==2) {
                    if(S32(self,0x3dc)==0 || S32(self,0x3dc)==1) PTR(self,0x12b4)=SpawnParticleEffect(PTR(self,0x3b4),self+0x12a4,0x271,0,-1,0,0,1,1.0f);
                    else PTR(self,0x12b4)=SpawnParticleEffect(PTR(self,0x3b4),self+0x12a4,0x273,0,-1,0,0,1,1.0f);
                } else {
                    if(S32(self,0x3dc)==0 || S32(self,0x3dc)==1) PTR(self,0x12b4)=SpawnParticleEffect(PTR(self,0x3b4),self+0x12a4,0x270,0,-1,0,0,1,1.0f);
                    else PTR(self,0x12b4)=SpawnParticleEffect(PTR(self,0x3b4),self+0x12a4,0x272,0,-1,0,0,1,1.0f);
                }
            }
            S32(self,0x12c0)=Actor_CreateByID(GetActorPool(),'PEFF',PTR(self,0x3b4),self+0x12a4,(S32(self,4)&3)|8,-1,-1);
            PlayPlayerSound(self,0x2000d);
        } else if(U8(self,0x403)==0xa8) {
            if(S32(self,0x3b4)<8) {
                if(!PTR(self,0x1274)) {
                    PTR(self,0x1274)=SpawnParticleEffect(PTR(self,0x3b4),self+0x12a4,0xcb,0,-1,0,self+0x1278,1,1.0f);
                    if(PTR(self,0x1274)) ((JPABaseEmitter*)PTR(self,0x1274))->mFlags|=0x40;
                }
                if(!PTR(self,0x128c)) {
                    PTR(self,0x128c)=SpawnParticleEffect(PTR(self,0x3b4),self+0x12a4,0xcc,0,-1,0,self+0x1290,1,1.0f);
                    if(PTR(self,0x128c)) ((JPABaseEmitter*)PTR(self,0x128c))->mFlags|=0x40;
                }
            }
            S32(self,0x12c0)=Actor_CreateByID(GetActorPool(),'PEFF',PTR(self,0x3b4),self+0x12a4,(S32(self,4)&3)|8,-1,-1);
            PlayPlayerSound(self,0x20027);
        }
    } else if(!PTR(self,0x12b8)) {
        switch(S32(self,4)) {
        case 0: PTR(self,0x12b8)=SpawnParticleEffect(PTR(self,0x3b4),self+8,0x26c,0,-1,0,0,1,1.0f);break;
        case 1: PTR(self,0x12b8)=SpawnParticleEffect(PTR(self,0x3b4),self+8,0x26e,0,-1,0,0,1,1.0f);break;
        case 2: PTR(self,0x12b8)=SpawnParticleEffect(PTR(self,0x3b4),self+8,0x26b,0,-1,0,0,1,1.0f);break;
        case 3: PTR(self,0x12b8)=SpawnParticleEffect(PTR(self,0x3b4),self+8,0x26d,0,-1,0,0,1,1.0f);break;
        }
    }
    if(PTR(self,0x1274)) {
        UpdateEmitterPosition(PTR(self,0x1274),self+0x12a4,0,-1,1);
        if(((JPABaseEmitter*)PTR(self,0x1274))->isEnableDeleteEmitter()) {
            void* manager=GetParticleSystem();
            forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(PTR(manager,0xc),PTR(self,0x1274));
            PTR(self,0x1274)=0;
        }
    }
    if(PTR(self,0x128c)) {
        UpdateEmitterPosition(PTR(self,0x128c),self+0x12a4,0,-1,1);
        if(((JPABaseEmitter*)PTR(self,0x128c))->isEnableDeleteEmitter()) {
            void* manager=GetParticleSystem();
            forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(PTR(manager,0xc),PTR(self,0x128c));
            PTR(self,0x128c)=0;
        }
    }
    if(!Player_IsAttackHeld(self)) {
        if(Player_GetFormation(self)==4) {
            int value=fn_80248778(self);
            s32 current=fn_80240888(self);
            if(current!=value) Player_RequestState(self,0);
        }
        if(U8(self,0x403)<0x30) Player_RequestState(self,0);
        else if(U8(self,0x403)<0xa8) {
            if(Player_RequestState(self,9)) S32(self,0x11ac)=1;
        } else Player_RequestState(self,10);
    }
    if(U8(self,0x403)<0xa8) Player_SetFacingBoxesFromDir(self);
    else Player_SetReversedFacingBoxes(self);
}

void fn_80276538(char* p) {
    setAround((JGeometry::TBox2<f32>*)(p + 0x4c0), *(JGeometry::TVec2<f32>*)(p + 0x8), 7.0f);
    JGeometry::TBox2<f32>* b = (JGeometry::TBox2<f32>*)(p + 0x4d0);
    b->set(-15.0f, -15.0f, 15.0f, 15.0f);
    b->addPos(*(JGeometry::TVec2<f32>*)(p + 0x8));
}
void fn_80277100(void) {}
void fn_80277104(char* p) {
    if (U8(p, 0x3fa) < 2) {
        U8(p, 0x3fb) = 0;
    } else if (U8(p, 0x3fa) < 6) {
        U8(p, 0x3fb) = 1;
    } else if (U8(p, 0x3fa) < 10) {
        U8(p, 0x3fb) = 2;
    } else {
        U8(p, 0x3fb) = 3;
    }
    if (U8(p, 0x3fa) >= 14) {
        if (U8(p, 0xcad) != 0) {
            Player_RequestState(p, 8);
        } else {
            Player_RequestState(p, 0);
        }
    } else {
        U8(p, 0x3fa)++;
    }
    fn_80268B3C(p);
}
void fn_802771BC(char* p) { U8(p, 0x458) = 0; }
void fn_802771C8(char* p) {
    U8(p, 0xd5c) = 0;
    killEmitter(p, 0x136c);
    killEmitter(p, 0x1370);
}
extern "C" {
void Player_WalkWithStick(char*, f32);
u16 getMapCellType(void*, void*);
void UpdateEmitterPosition(void* h, void* pos, s32 a, s32 b, s32 c);
}
/* Per-frame airborne step for a player-like actor: applies velocity (+0x350) to the position (+8),
   lands when y <= 0, advances the animation counter (+0x3fa) and maps it to a pose index (+0x3fb)
   by the actor's kind (+0x45c), then on the ground keeps a terrain-specific dust/splash emitter
   alive (effect 0x3d4 on terrain 0x39, otherwise 0x3d3) and kills the other one. */
void fn_80277220(char* player) {
    F32(player, 0x358) = 0.0f;
    JMathInlineVEC::PSVECAdd((Vec*)(player + 8), (Vec*)(player + 0x350), (Vec*)(player + 8));
    if (F32(player, 0x10) <= 0.0f) {
        Player_WalkWithStick(player, 1.5f);
    }
    U8(player, 0x3fc)++;
    if (U8(player, 0x3fc) >= 20) {
        Player_RequestState(player, 0);
    }
    fn_80268B3C(player);
    switch (S32(player, 0x45c)) {
    case 0:
        if (U8(player, 0x3fa) < 4) {
            U8(player, 0x3fb) = U8(player, 0x3fa);
        } else {
            U8(player, 0x3fb) = U8(player, 0x3fa) - 1;
        }
        if (U8(player, 0x3fb) >= 7) {
            U8(player, 0x3fb) = 6;
        }
        break;
    case 1:
        if (U8(player, 0x3fa) < 4) {
            U8(player, 0x3fb) = U8(player, 0x3fa);
        } else {
            U8(player, 0x3fb) = U8(player, 0x3fa) - 1;
        }
        if (U8(player, 0x3fb) >= 8) {
            U8(player, 0x3fb) = 7;
        }
        break;
    case 2:
        if (U8(player, 0x3fa) < 1) {
            U8(player, 0x3fb) = 0;
        } else if (U8(player, 0x3fa) < 5) {
            U8(player, 0x3fb) = 1;
        } else if (U8(player, 0x3fa) < 6) {
            U8(player, 0x3fb) = 2;
        } else {
            U8(player, 0x3fb) = 3;
        }
        break;
    case 3:
        if (U8(player, 0x3fa) < 2) {
            U8(player, 0x3fb) = 0;
        } else if (U8(player, 0x3fa) < 4) {
            U8(player, 0x3fb) = 1;
        } else if (U8(player, 0x3fa) < 13) {
            U8(player, 0x3fb) = 2;
        } else {
            U8(player, 0x3fb) = 3;
        }
        break;
    case 4:
        if (U8(player, 0x3fa) < 6) {
            U8(player, 0x3fb) = 0;
        } else if (U8(player, 0x3fa) < 7) {
            U8(player, 0x3fb) = 1;
        } else if (U8(player, 0x3fa) < 8) {
            U8(player, 0x3fb) = 2;
        } else if (U8(player, 0x3fa) < 9) {
            U8(player, 0x3fb) = 3;
        } else if (U8(player, 0x3fa) < 11) {
            U8(player, 0x3fb) = 4;
        } else {
            U8(player, 0x3fb) = 5;
        }
        break;
    }
    U8(player, 0x3fa)++;
    if (F32(player, 0x10) <= 0.0f) {
        if (getMapCellType(player + 8, PTR(player, 0x3b4)) == 0x39) {
            if (PTR(player, 0x1370) == NULL) {
                PTR(player, 0x1370) = SpawnParticleEffect(PTR(player, 0x3b4), player + 8, 0x3d4, 0, -1, (s32)(player + 0x13a8), NULL, 1, 1.0f);
            } else {
                UpdateEmitterPosition(PTR(player, 0x1370), player + 8, 0, -1, 1);
            }
            killEmitter(player, 0x136c);
        } else {
            if (PTR(player, 0x136c) == NULL) {
                PTR(player, 0x136c) = SpawnParticleEffect(PTR(player, 0x3b4), player + 8, 0x3d3, 0, -1, (s32)(player + 0x1398), NULL, 1, 1.0f);
            } else {
                UpdateEmitterPosition(PTR(player, 0x136c), player + 8, 0, -1, 1);
            }
            killEmitter(player, 0x1370);
        }
    }
}
void fn_80277580(char* p) {
    if (S32(p, 0x1248) != 4) {
        S32(p, 0x45c) = 0;
        U8(p, 0x3fa) = 7;
    } else if (U8(p, 0x439) >= 7) {
        U8(p, 0x3fa) = 7;
    } else {
        U8(p, 0x3fa) = U8(p, 0x439);
    }
    U8(p, 0x458) = 0;
}
void fn_802775C8(char* p) {
    killEmitter(p, 0x137c);
    killEmitter(p, 0x1380);
}
void fn_8027761C(char* p) {
    if (U8(p, 0x3fc) >= 0x18) {
        U8(p, 0x3fd) = 3;
        Player_RequestState(p, 0xf);
    } else {
        U8(p, 0x3fd) = (U8(p, 0x3fc) >> 1) % 3;
    }
    U8(p, 0x3fc)++;
    fn_80268B3C(p);
}
void fn_8027769C(char* p) {
    U8(p, 0x458) = 0;
    if (PTR(p, 0x137c) == NULL) {
        PTR(p, 0x137c) = SpawnParticleEffect(PTR(p, 0x3b4), p + 0x8, 0x285, 0, -1, 0, 0, 1, 1.0f);
    }
    if (PTR(p, 0x1380) == NULL) {
        PTR(p, 0x1380) = SpawnParticleEffect(PTR(p, 0x3b4), p + 0x8, 0x286, 0, 3, 0, 0, 1, 1.0f);
    }
    PlayPlayerSound(p, 0x10013);
}
void fn_8027774C(char* p) {
    S32(p, 0x464) = 0xb4;
    U8(p, 0xd2d) = 0;
    S32(p, 0xd30) = 0;
    U8(p, 0xd35) = 0;
    U8(p, 0xc00) = 0;
}
void fn_80277E18(char* p) {
    U8(p, 0x124d) = 1;
    S32(p, 0xd30) = 0;
    if (U8(p, 0xd35) == 0) {
        if (fn_80241544(p) <= 1) {
            SpawnParticleEffect(PTR(p, 0x3b4), p + 0x8, 0x3ae, 1, 1, 0, 0, 1, 1.0f);
        } else {
            SpawnParticleEffect(PTR(p, 0x3b4), p + 0x8, 0x3af, 1, 1, 0, 0, 1, 1.0f);
        }
    }
}
void fn_80277EBC(char* p) {
    DELETE_JPA(p, 0x1308);
    if (fn_8025F418(p)) {
        fn_80231194(S32(p, 0xd70));
    }
    S32(p, 0x494) = 0;
    U8(p, 0x498) = 0;
    U8(p, 0xcfc) = 0;
    S32(p, 0xd08) = -1;
    S32(p, 0xd0c) = 0;
    U8(p, 0xd34) = 0;
    U8(p, 0x499) = 0;
    U8(p, 0xba4) = 0;
    s32 id = S32(p, 0x49c);
    if (id >= 0) {
        char* a = (char*)ActorPool_GetByHandle(GetActorPool(), id);
        if (a != NULL) {
            U8(a, 0x11c) = 0;
        }
        S32(p, 0x49c) = -1;
    }
    if (S32(p, 0x1244) != 0x34) {
        U8(p, 0xd2d) = 0;
        U8(p, 0xc00) = 0;
    }
}

extern "C" {
s32 fn_80241920(char*);
s32 Players_GetForceGems(s32);
s32 Game_CountActivePlayers(void*);
s32 fn_801F6718(void*, s32, s32, void*, s32, s32);
void* Player_CheckPadButtons(char*, s32);
void Sound_StopBgm(void*, s32);
extern void* gSoundMgr;
Vec* GetPlayerPos(s32);
s32 GetPlayerRoom(s32);
s32 Player_GetFacingByIndex(s32);
void fn_80230C6C(s32);
u8 fn_8023E98C(s32);
void* Player_IsButtonHeld(char*, s32);
u8 fn_8022BC38(s32, s32, void*);
Vec* GetPlayerPosition(s32);
u8 fn_80234D94(s32);
u8 Player_CheckAreaByIndex(s32, void*, s32, s32, f32);
extern u8* gGraphicsMgr;
extern const f32 lbl_805402F0, lbl_805402F4, lbl_805402C0, lbl_805402C4, lbl_805402D8, lbl_80540300;
extern const f64 lbl_805402F8;
}
struct HitSlots {
    u8 pad0[0x48];
    u8 slot[8];
    u8 pad50[0xb4 - 0x50];
    u8 mode;
};
inline u8 hitAnySlot(char* s) {
    HitSlots* o = (HitSlots*)s;
    for (s32 i = 0; i < 8; i++) {
        if (o->mode == 1 && (i == 2 || i == 4 || i == 5)) {
            continue;
        }
        if (o->slot[i] == 1) {
            return 1;
        }
    }
    return 0;
}
inline bool hitInMask(char* p) {
    return U8(gGameContext, 0x82) & (u8)(1 << S32(p, 0x4));
}

void fn_80277F98(char* p) {
    u16 g = getMapCellType(p + 8, PTR(p, 0x3b4));
    s32 h;
    if (S32(gGameContext, 0x4c) != 0xb && U8(p, 0xcfc) == 1 && !((u8(*)(char*))Player_HasCarryAttachment)(p)) {
        if (g == 3 || g == 0xe || g == 0x3a) {
            SpawnParticleEffect(PTR(p, 0x3b4), p + 0x8, 0x503, 1, 1, 0, 0, 1, lbl_80540288);
            if (S32(p, 0x3b4) < 8) {
                F32(p, 0x8) = F32(p, 0x2c4);
                F32(p, 0xc) = F32(p, 0x2c8);
                F32(p, 0x10) = F32(p, 0x2cc);
            } else {
                F32(p, 0x8) = F32(p, 0xcbc);
                F32(p, 0xc) = F32(p, 0xcc0);
                F32(p, 0x10) = F32(p, 0xcc4);
            }
            F32(p, 0x2c) = F32(p, 0x8);
            F32(p, 0x30) = F32(p, 0xc);
            F32(p, 0x34) = F32(p, 0x10);
            S32(p, 0x3bc) = S32(p, 0x3b4);
            SpawnParticleEffect(PTR(p, 0x3b4), p + 0x8, 0x503, 1, 1, 0, 0, 1, lbl_80540288);
        }
    }
    if (U8(gGameContext, 0x7e) == 0 && !Player_ShouldResolveLink(p)) {
        s32 no = S32(p, 0x4);
        char* cam = *(char**)(gGraphicsMgr + 0x24);
        if (U8(cam, 0x7f5) == 0) {
            U8(cam, 0x7f4) = 1;
            S32(cam, 0x7f8) = no;
            U8(cam, 0x7f6) = 1;
        }
    }
    u8 c = U8(p, 0x3fc);
    if (c < 0x48) {
        U8(p, 0x3fd) = c / 6 % 4;
        U8(p, 0x3fc)++;
    } else if (c < 0x4c) {
        U8(p, 0x3fd) = 4;
        U8(p, 0x3fc)++;
    } else if (c < 0x88) {
        U8(p, 0x3fd) = 6;
        U8(p, 0x3fc)++;
        if (U8(p, 0x3fc) == 0x6a) {
            bool on = hitInMask(p);
            if (on) {
                if (U8(gGameContext, 0x7f) != 0) {
                    if (U8(gGameContext, 0x7e) != 0) {
                        s32 n = fn_80241920(p) / 2;
                        if (n > 2000) {
                            n = 2000;
                        }
                        s32 old = fn_80241920(p);
                        fn_8024E694(p, n, 0);
                        s32 d = old - fn_80241920(p);
                        if (d == 0) {
                            Hud_ShowMessage(gHud, 0x19a, S32(p, 0x4), 0);
                        } else {
                            Hud_ShowMessage(gHud, 0x198, S32(p, 0x4), d);
                        }
                    }
                } else {
                    Hud_ShowMessage(gHud, 0x19a, S32(p, 0x4), 0);
                }
            }
        }
    } else {
        if (((u8(*)(char*))Player_HasCarryAttachment)(p)) {
            S32(p, 0x494) = 0;
            U8(p, 0x498) = 0;
        } else if (U8(p, 0x499) == 0 && U8(p, 0xd2d) == 0 && S32(p, 0x494) == 0) {
            u8 stage7 = isStage7();
            if (stage7 && U8(gGameContext, 0x7f) != 0 && U8(gGameContext, 0x7e) != 0) {
                s32 cnt = 1;
                for (s32 i = 0; i < 4; i++) {
                    if ((U8(gGameContext, 0x82) & (u8)(1 << i)) && !Player_IsInSameGroup(p, i)) {
                        s32 m = Players_GetForceGems(i);
                        if (fn_80241920(p) < m) {
                            cnt++;
                        }
                    }
                }
                if (cnt >= Game_CountActivePlayers(gGameContext)) {
                    cnt = 4;
                }
                switch (cnt) {
                case 1:
                    S32(p, 0x494) = 0x258;
                    break;
                case 2:
                    S32(p, 0x494) = 0x1a4;
                    break;
                case 3:
                    S32(p, 0x494) = 0x12c;
                    break;
                case 4:
                    S32(p, 0x494) = 0xb4;
                    break;
                }
                if (!Player_IsLinked(p) && S32(p, 0x49c) < 0 && ActorPool_FindFirstOfType(GetActorPool(), 'BLZD') < 0) {
                    switch (cnt) {
                    case 1:
                        S32(p, 0x49c) = fn_801F6718(GetActorPool(), S32(p, 0x4), S32(p, 0x3b4), p + 0x8, 0, 3);
                        break;
                    case 2:
                        S32(p, 0x49c) = fn_801F6718(GetActorPool(), S32(p, 0x4), S32(p, 0x3b4), p + 0x8, 0, 5);
                        break;
                    case 3:
                        S32(p, 0x49c) = fn_801F6718(GetActorPool(), S32(p, 0x4), S32(p, 0x3b4), p + 0x8, 0, 6);
                        break;
                    case 4:
                        S32(p, 0x49c) = fn_801F6718(GetActorPool(), S32(p, 0x4), S32(p, 0x3b4), p + 0x8, 0, 7);
                        break;
                    }
                }
                if (PTR(p, 0x1308) == NULL && !fn_80239D38()) {
                    PTR(p, 0x1308) = SpawnParticleEffect(PTR(p, 0x3b4), p + 0x8, 0x565, 0, -1, 0, p + 0x130c, 1, lbl_8054029C);
                }
                Actor_CreateByID(GetActorPool(), 'PEFF', PTR(p, 0x3b4), p + 0x8, (S32(p, 0x4) & 3) | 0x38, -1, -1);
            }
        }
        h = S32(p, 0x49c);
        if (h >= 0) {
            char* a = (char*)ActorPool_GetByHandle(GetActorPool(), h);
            if (a != NULL && ((u8(*)(char*))Player_HasCarryAttachment)(p)) {
                U8(a, 0x11c) = 0;
            }
        }
        if (F32(p, 0x10) > lbl_8054028C) {
            U8(p, 0x3fd) = 5;
            U8(p, 0x3fa) = 0;
        } else {
            u8 t = U8(p, 0x3fa);
            if (t == 0) {
                if (Player_CheckPadButtons(p, 0x100) != NULL && S32(gGameContext, 0x4c) == 7 && U8(gGameSharedState, SHARED_FLAG_OFFSET(0x240)) == 0) {
                    U8(p, 0x3fa) = 0x18;
                    PlayPlayerSound(p, 0x20032);
                }
            } else {
                U8(p, 0x3fa) = t - 1;
            }
            u8 t2 = U8(p, 0x3fa);
            if (t2 == 0) {
                U8(p, 0x3fd) = 6;
            } else if (t2 < 8) {
                U8(p, 0x3fd) = 7;
            } else if (t2 < 0x10) {
                U8(p, 0x3fd) = 6;
            } else {
                U8(p, 0x3fd) = 7;
            }
            if (U8(p, 0x3fa) == 0x10) {
                U8(p, 0xba4) = 1;
                F32(p, 0x5dc) = lbl_805402F0;
                F32(p, 0x5e0) = lbl_805402F4;
                F32(p, 0x5e4) = lbl_805402C0;
                F32(p, 0x5e8) = lbl_805402C4;
                F32(p, 0x5dc) += F32(p, 0x8);
                F32(p, 0x5e0) += F32(p, 0xc);
                F32(p, 0x5e4) += F32(p, 0x8);
                F32(p, 0x5e8) += F32(p, 0xc);
            } else if (U8(p, 0x3fa) == 0xf) {
                U8(p, 0xba4) = 0;
            }
        }
        if (U8(p, 0xcfc) == 0) {
            U8(p, 0xcfc) = 1;
            if (fn_80239D38()) {
                if (U8(gGameSharedState, SHARED_FLAG_OFFSET(0x253)) == 0) {
                    S32(gGameSharedState, SHARED_STATE_OFFSET(0x1ac)) = S32(gSoundMgr, 0x58);
                    U8(gGameSharedState, SHARED_FLAG_OFFSET(0x253)) = 1;
                }
                if (PTR(gSoundMgr, 0x58) != NULL) {
                    Sound_StopBgm(gSoundMgr, 0x14);
                }
            }
        }
    }
    if (fn_8025F418(p)) {
        S32(p, 0xd08) = -1;
        S32(p, 0xd0c) = 0x78;
        U8(p, 0xcfd) = 1;
        U8(p, 0xcfc) = 0;
        *(JGeometry::TVec3<f32>*)(p + 0x8) = *(JGeometry::TVec3<f32>*)GetPlayerPos(S32(p, 0xd70));
        s32 r = GetPlayerRoom(S32(p, 0xd70));
        char* m = GetAreaManager();
        f32* b = r < 8 ? (f32*)(m + 0xcc) : (f32*)(m + 0xdc);
        f32 bx = b[0];
        f32 by = b[1];
        h = S32(p, 0x3b4);
        char* m2 = GetAreaManager();
        f32* b2 = h < 8 ? (f32*)(m2 + 0xcc) : (f32*)(m2 + 0xdc);
        f32 x = b2[0];
        f32 y = b2[1];
        F32(p, 0x8) += x - bx;
        F32(p, 0xc) += y - by;
        F32(p, 0xc) += lbl_805402B0;
        F32(p, 0x10) += lbl_805402B0;
        s32 dir = Player_GetFacingByIndex(S32(p, 0xd70));
        S32(p, 0x3dc) = dir;
        S32(p, 0x3e8) = dir;
        if (S32(p, 0x3b4) < 8 && S32(p, 0xd70) >= 0 && GetPlayerRoom(S32(p, 0xd70)) > 8) {
            fn_80230C6C(S32(p, 0xd70));
        }
    } else if (U8(p, 0xd2d) == 1) {
        s32 t = S32(p, 0xd30);
        if (t == 0) {
            if (!(Player_IsLinked(p) &&
                  (!Player_IsLinked(p) || (fn_8023E98C(Player_GetLinkTargetIndex(p)) && fn_80236B50(Player_GetLinkTargetIndex(p))) ||
                   (!fn_80236AB4(Player_GetLinkTargetIndex(p)) && fn_80236B50(Player_GetLinkTargetIndex(p)))))) {
                PlayPlayerSound(p, 0x20033);
                S32(p, 0xd30)++;
            }
        } else if (t == 0x3c) {
            S32(p, 0xd30) = t + 1;
            F32(p, 0x344) = lbl_8054028C;
            F32(p, 0x348) = lbl_8054028C;
            F32(p, 0x34c) = lbl_805402B0;
            S32(p, 0x3dc) = 2;
            S32(p, 0x3e8) = 2;
        } else if (t > 0x3c) {
            if (F32(p, 0x34c) > lbl_8054028C || F32(p, 0x10) > lbl_8054028C) {
                *(JGeometry::TVec3<f32>*)(p + 0x8) += *(JGeometry::TVec3<f32>*)(p + 0x344);
                F32(p, 0x34c) -= lbl_805402B8;
            } else {
                F32(p, 0x10) = lbl_8054028C;
                if (!(Player_IsLinked(p) && (!Player_IsLinked(p) || fn_80236B50(Player_GetLinkTargetIndex(p))))) {
                    U8(p, 0x124d) = 0;
                    if (Player_RequestState(p, 0)) {
                        U8(p, 0xc00) = 0;
                        addLife(p, fn_802417CC(p) - 4, 0);
                    }
                }
            }
        } else {
            S32(p, 0xd30) = t + 1;
        }
    } else {
        S32(p, 0xbf4) = 4;
        JGeometry::TVec3<f32>& pos = *(JGeometry::TVec3<f32>*)(p + 0x8);
        JGeometry::TVec3<f32>& v = *(JGeometry::TVec3<f32>*)(p + 0xd78);
        if (!hitIsZero(&v)) {
            pos += v;
            F32(p, 0xd80) = F32(p, 0xd80) - lbl_805402F8;
            if (F32(p, 0x10) <= 0.0f) {
                F32(p, 0xd78) = 0.0f;
                F32(p, 0xd7c) = 0.0f;
                F32(p, 0xd80) = 0.0f;
                F32(p, 0x10) = 0.0f;
            }
        } else if (S32(p, 0xd08) >= 0) {
            if ((Player_IsButtonHeld(p, 0x100) != NULL || Player_IsButtonHeld(p, 0x200) != NULL || Player_IsButtonHeld(p, 0x20) != NULL) &&
                fn_8022BC38(S32(p, 0xd08), S32(p, 0x3b4), p + 0x8)) {
                JGeometry::TVec3<f32> tgt(*GetPlayerPosition(S32(p, 0xd08)));
                tgt.x += lbl_805402D8;
                h = S32(p, 0x3b4);
                if (!*(u8*)((u32)GetAreaManager() + 0x131df + h)) {
                    tgt.y += lbl_805402C4;
                }
                tgt.z = lbl_8054028C;
                JGeometry::TVec3<f32> d = tgt - pos;
                if (PSVECMag(&d) >= lbl_805402D8 || fn_80234D94(S32(p, 0xd08))) {
                    S32(p, 0xd08) = -1;
                    S32(p, 0xd0c) = 0x78;
                } else if (PSVECMag(&d) >= lbl_805402A0) {
                    hitNormalize(&d);
                    d.scale(lbl_805402A0);
                    pos += d;
                } else {
                    F32(p, 0x8) = tgt.x;
                    F32(p, 0xc) = tgt.y;
                    F32(p, 0x10) = tgt.z;
                }
            } else {
                S32(p, 0xd08) = -1;
            }
        } else if (U8(p, 0xcfc) == 1 && U8(gGameSharedState, SHARED_FLAG_OFFSET(0x240)) == 0 && S32(gGameContext, 0x4c) != 0xb) {
            if (S32(p, 0xd0c) <= 0 &&
                (Player_IsButtonHeld(p, 0x100) != NULL || Player_IsButtonHeld(p, 0x200) != NULL || Player_IsButtonHeld(p, 0x20) != NULL)) {
                f32 box[4];
                box[0] = lbl_805402F0;
                box[1] = lbl_805402F4;
                box[2] = lbl_805402C0;
                box[3] = lbl_805402C4;
                box[0] += F32(p, 0x8);
                box[1] += F32(p, 0xc);
                box[2] += F32(p, 0x8);
                box[3] += F32(p, 0xc);
                if (fn_80247330(p) < lbl_8054028C) {
                    Player_WalkWithStick(p, lbl_805402A4);
                } else {
                    Player_WalkWithStick(p, lbl_80540300);
                }
                for (s32 i = 0; i < 4; i++) {
                    if (i != S32(p, 0x4) && (U8(gGameContext, 0x82) & (u8)(1 << i)) &&
                        Player_CheckAreaByIndex(i, box, S32(p, 0x3b4), 0, lbl_8054028C)) {
                        S32(p, 0xd08) = i;
                        PlayPlayerSound(p, 0x2004b);
                        break;
                    }
                }
                S32(p, 0xd0c) = 0x12;
            } else {
                Player_WalkWithStick(p, lbl_80540300);
            }
        }
        if (hitAnySlot((char*)PTR(p, 0xbf0))) {
            F32(p, 0xd78) = -F32(p, 0xd78) * lbl_8054029C;
            F32(p, 0xd7c) = -F32(p, 0xd7c) * lbl_8054029C;
        }
    }
    fn_8027057C(p);
    fn_80268B3C(p);
    if (S32(p, 0xd0c) > 0) {
        S32(p, 0xd0c)--;
    }
    if (PTR(p, 0x1308) != NULL) {
        ((Vec3*)(p + 0x1320))->set(F32(p, 0x8), F32(p, 0xc) - lbl_805402A8, lbl_805402D8 + F32(p, 0x10));
        F32(p, 0x1310) = F32(p, 0x1320);
        F32(p, 0x1314) = F32(p, 0x1324);
        F32(p, 0x1318) = F32(p, 0x1328);
    }
}

void fn_802790C0(char* p) {
    if (Player_HasCarryAttachment() && !fn_8025F418(p)) {
        fn_8025FEDC(p);
    }
    fn_8025F698(p, 0);
    if (S32(p, 0xc64) < 99999999) {
        S32(p, 0xc64)++;
    }
    U8(p, 0x124d) = 1;
    S32(p, 0x464) = 0;
    S32(p, 0x494) = 0;
    U8(p, 0x498) = 1;
    U8(p, 0x458) = 0;
    U8(p, 0xcfd) = 0;
    S32(p, 0xd08) = -1;
    S32(p, 0xd0c) = 0;
    U8(p, 0xc00) = 1;
    PlayPlayerSound(p, 0x10005);
    fn_8024EFF8(p, 10);
    if (!Player_IsLinked(p)) {
        fn_802382D0(S32(p, 0x4), 0);
    }
    F32(p, 0x10) = 0.0f;
    U8(p, 0xba4) = 0;
}
void fn_802791AC(void) {}
void fn_8027966C(char* p) {
    S32(p, 0x464) = 0x3c;
    U8(p, 0x458) = 0;
    PlayPlayerSound(p, 0x10004);
    F32(p, 0x358) = 0.0f;
}
inline bool sameCount(char* p) {
    s32 v = fn_80248778(p);
    s32 w = fn_80240888(p);
    if (w == v) {
        return true;
    }
    return false;
}
void fn_802796B8(char* p) {
    if ((Player_GetFormation(p) == 4 && sameCount(p)) || (Player_GetFormation(p) != 4 && !Player_IsLinked(p))) {
        s32 t = S32(p, 0x11e4);
        if (t == 4 || t == 7) {
            fn_8024E46C(p);
        } else if (t == 5 || t == 8) {
            fn_8024E3D8(p);
        } else if (t == 6 || t == 9) {
            fn_8024E344(p);
        }
    }
    killEmitter(p, 0x132c);
    killEmitter(p, 0x135c);
    killEmitter(p, 0x136c);
    killEmitter(p, 0x1370);
}
void fn_80279F94(char* p) {
    DELETE_JPA(p, 0x1308);
    S32(p, 0x464) = 0x3c;
}
void fn_80279FE8(char* p) {
    U8(p, 0x3fc)++;
    if (U8(gGameContext, 0x7f) != 0) {
        if (U8(p, 0x3fc) >= 0x78) {
            Player_RequestState(p, 0);
        }
    } else {
        if (U8(p, 0x3fc) >= 0x5a) {
            Player_RequestState(p, 0);
        }
    }
    U8(p, 0x3fd) = (U8(p, 0x3fc) / 6) % 4;
    fn_80268B3C(p);
    if (PTR(p, 0x1308) != NULL) {
        Vec3* v = (Vec3*)(p + 0x1320);
        v->set(F32(p, 0x8), F32(p, 0xc), 16.0f + F32(p, 0x10));
        Vec3* w = (Vec3*)(p + 0x1310);
        w->x = v->x;
        w->y = v->y;
        w->z = v->z;
    }
}
void fn_8027A0D4(char* p) {
    U8(p, 0x458) = 0;
    if (PTR(p, 0x1308) == NULL) {
        PTR(p, 0x1308) = SpawnParticleEffect(PTR(p, 0x3b4), p + 0x8, 0x565, 0, -1, 0, p + 0x130c, 1, 0.5f);
    }
    Actor_CreateByID(GetActorPool(), 'PEFF', PTR(p, 0x3b4), p + 0x8, (S32(p, 0x4) & 3) | 0x10, -1, -1);
    PlayPlayerSound(p, 0x2002a);
}
void fn_8027A178(char* p) {
    killEmitter(p, 0x1374);
    killEmitter(p, 0x1378);
    U16(p, 0x11c0) = 0;
    U8(p, 0xbb9) = 0;
    U8(p, 0xbd4) = 0;
    U8(p, 0xbba) = 0;
}
void fn_8027B5F0(char* p) {
    U16(p, 0x11c0) = 0;
    S32(p, 0x11ac) = 0;
    DELETE_JPA(p, 0x12bc);
}
void fn_8027A908(char* p) {
    S32(p, 0xbf4) = 8;
    U8(p, 0x458) = 0;
    U8(p, 0xbb9) = 0;
    U8(p, 0xbba) = 0;
    F32(p, 0xbbc) = 3.0f;
    F32(p, 0x10) = 0.0f;
    Player_UpdateFacing(p);
    clearCombo(p);
    if (U8(p, 0x490) == 1) {
        PlayPlayerSound(p, 0x40075);
        SpawnParticleEffect(PTR(p, 0x3b4), p + 0x8, 0x503, 1, 1, 0, 0, 1, 1.0f);
    } else {
        U8(p, 0x3fd) = 1;
    }
}
void fn_8027AA10(char* p) {
    DELETE_JPA(p, 0x12b8);
    DELETE_JPA(p, 0x12bc);
    DELETE_JPA(p, 0x1374);
    DELETE_JPA(p, 0x1378);
    U16(p, 0x11c0) = 0;
}
// Enters player state 6: plays its sounds, spawns the per-player-colour effects and sets the
// target position just beside the player in the direction it is facing on its colour.
void fn_8027B304(char* player) {
    S32(player, 0xbf4) = 6;
    U8(player, 0x458) = 1;
    PlayPlayerSound(player, 0x10001);
    PlayPlayerSound(player, 0x20028);
    Player_UpdateFacing(player);
    clearCombo(player);
    S32(player, 0x11b0) = 0;
    if (PTR(player, 0x12bc) == NULL) {
        PTR(player, 0x12bc) = SpawnParticleEffect(PTR(player, 0x3b4), player + 0x8, 0x26a, 0, 1, 0, NULL, 1, 1.0f);
    }
    if (PTR(player, 0x12b8) == NULL) {
        switch (S32(player, 0x4)) {
        case 0:
            PTR(player, 0x12b8) = SpawnParticleEffect(PTR(player, 0x3b4), player + 0x8, 0x267, 0, -1, 0, NULL, 1, 1.0f);
            break;
        case 1:
            PTR(player, 0x12b8) = SpawnParticleEffect(PTR(player, 0x3b4), player + 0x8, 0x269, 0, -1, 0, NULL, 1, 1.0f);
            break;
        case 2:
            PTR(player, 0x12b8) = SpawnParticleEffect(PTR(player, 0x3b4), player + 0x8, 0x266, 0, -1, 0, NULL, 1, 1.0f);
            break;
        case 3:
            PTR(player, 0x12b8) = SpawnParticleEffect(PTR(player, 0x3b4), player + 0x8, 0x268, 0, -1, 0, NULL, 1, 1.0f);
            break;
        }
    }
    PlayerOfs* ofs = (PlayerOfs*)player;
    *(JGeometry::TVec3<f32>*)(player + 0x11b4) = ofs->pos;
    switch (S32(player, 0x4)) {
    case 0: {
        char* room = (char*)PTR(player, 0x3b4);
        if (*(u8*)((s32)GetAreaManager() + 0x10000 + room + 0x31df) != 0) {
            F32(player, 0x11b8) -= 4.0f;
        } else {
            F32(player, 0x11b8) += 16.0f;
        }
        break;
    }
    case 1:
        F32(player, 0x11b4) += 16.0f;
        break;
    case 2:
        F32(player, 0x11b4) -= 16.0f;
        break;
    case 3: {
        char* room = (char*)PTR(player, 0x3b4);
        if (*(u8*)((s32)GetAreaManager() + 0x10000 + room + 0x31df) != 0) {
            F32(player, 0x11b8) += 4.0f;
        } else {
            F32(player, 0x11b8) -= 16.0f;
        }
        break;
    }
    }
    S16(player, 0x11c0) = 0;
}
// Enters the player's spin attack state: sets attack power from the spin tier, plays voice/slash
// sounds, clears the sword combo buffer, initializes the Cross-formation spin orbit center from
// the player index and room view mode, resets the spin angle, and spawns the spin trail emitter.
void Player_EnterSpinAttack(char* player) {
    enum {
        SPIN_PLAYER_INDEX = 0x4,
        SPIN_POS = 0x8,
        SPIN_ROOM = 0x3b4,
        SPIN_ATTACK_ACTIVE = 0x458,
        SPIN_ATTACK_POWER = 0xbf4,
        SPIN_CHARGE_LEVEL = 0x11ac,
        SPIN_CENTER = 0x11b4,
        SPIN_CENTER_X = 0x11b4,
        SPIN_CENTER_Y = 0x11b8,
        SPIN_ANGLE = 0x11c0,
        SPIN_TRAIL_EMITTER = 0x12bc,
        SPIN_SFX_VOICE = 0x10001,
        SPIN_SFX_SLASH = 0x20001,
        SPIN_SFX_WHOOSH = 0x2000e,
        SPIN_EFFECT_TRAIL = 0x26a,
        AREA_SIDE_VIEW_HI = 0x10000,
        AREA_SIDE_VIEW_LO = 0x31df
    };

    switch (S32(player, SPIN_CHARGE_LEVEL)) {
    case 1: S32(player, SPIN_ATTACK_POWER) = 8; break;
    case 2: S32(player, SPIN_ATTACK_POWER) = 6; break;
    case 3: S32(player, SPIN_ATTACK_POWER) = 4; break;
    case 4: S32(player, SPIN_ATTACK_POWER) = 8; break;
    default: S32(player, SPIN_ATTACK_POWER) = 4; break;
    }
    U8(player, SPIN_ATTACK_ACTIVE) = 1;
    Player_UpdateFacing(player);
    PlayPlayerSound(player, SPIN_SFX_VOICE);
    PlayPlayerSound(player, SPIN_SFX_SLASH);
    PlayPlayerSound(player, SPIN_SFX_WHOOSH);
    clearCombo(player);
    PlayerOfs* playerPos = (PlayerOfs*)player;
    *(JGeometry::TVec3<f32>*)(player + SPIN_CENTER) = playerPos->pos;
    switch (S32(player, SPIN_PLAYER_INDEX)) {
    case 0: {
        char* roomOffset = (char*)PTR(player, SPIN_ROOM);
        if (*(u8*)((s32)GetAreaManager() + AREA_SIDE_VIEW_HI + roomOffset + AREA_SIDE_VIEW_LO) != 0) {
            F32(player, SPIN_CENTER_Y) -= 4.0f;
        } else {
            F32(player, SPIN_CENTER_Y) += 16.0f;
        }
        break;
    }
    case 1:
        F32(player, SPIN_CENTER_X) += 16.0f;
        break;
    case 2:
        F32(player, SPIN_CENTER_X) -= 16.0f;
        break;
    case 3: {
        char* roomOffset = (char*)PTR(player, SPIN_ROOM);
        if (*(u8*)((s32)GetAreaManager() + AREA_SIDE_VIEW_HI + roomOffset + AREA_SIDE_VIEW_LO) != 0) {
            F32(player, SPIN_CENTER_Y) += 4.0f;
        } else {
            F32(player, SPIN_CENTER_Y) -= 16.0f;
        }
        break;
    }
    }
    S16(player, SPIN_ANGLE) = 0;
    if (PTR(player, SPIN_TRAIL_EMITTER) == NULL) {
        PTR(player, SPIN_TRAIL_EMITTER) = SpawnParticleEffect(PTR(player, SPIN_ROOM), player + SPIN_POS, SPIN_EFFECT_TRAIL, 0, 1, 0, NULL, 1, 1.0f);
    }
}
inline void setOfs30c(char* p, f32 x, f32 y) {
    PlayerOfs* po = (PlayerOfs*)p;
    JGeometry::TVec3<f32>* v = (JGeometry::TVec3<f32>*)(p + 0x30c);
    v->x = x;
    v->y = y;
    v->z = 0.0f;
    *v += po->pos;
}
#define setBox(p, off, a, b, c, d_) { PlayerOfs* po_ = (PlayerOfs*)(p); ((JGeometry::TBox2<f32>*)((p) + (off)))->set(a, b, c, d_); }
// Sets the box at `off` to the square that reaches `r` from the player to each side.
#define setBoxAround(p, off, r) setBox(p, off, po_->pos.x - (r), po_->pos.y - (r), (r) + po_->pos.x, (r) + po_->pos.y)
extern "C" {
void* Player_CheckPadButtons(char*, s32);
u8 fn_8022AF5C(void);
void Hud_ShowMessage(void*, s32, s32, s32);
extern void* gHud;
}
// Animates the player's gallop (state 0x0B) and sets its speed: each stride starts fast and slows down, and
// being spurred on (B) makes it quicker. Then moves the player's boxes along with them.
void fn_8027439C(char* player) {
    if (U8(player, GALLOP_PHASE) == GALLOP_PHASE_START) {
        U8(player, GALLOP_ANIM_TIMER)++;
        if (U8(player, GALLOP_ANIM_TIMER) <= 1 * GALLOP_INTRO_FRAME_LENGTH) {
            U8(player, GALLOP_ANIM_FRAME) = 0;
        } else if (U8(player, GALLOP_ANIM_TIMER) <= 2 * GALLOP_INTRO_FRAME_LENGTH) {
            U8(player, GALLOP_ANIM_FRAME) = 1;
        } else if (U8(player, GALLOP_ANIM_TIMER) <= 3 * GALLOP_INTRO_FRAME_LENGTH) {
            U8(player, GALLOP_ANIM_FRAME) = 2;
        } else if (U8(player, GALLOP_ANIM_TIMER) <= 4 * GALLOP_INTRO_FRAME_LENGTH) {
            U8(player, GALLOP_ANIM_FRAME) = 3;
        } else if (U8(player, GALLOP_ANIM_TIMER) <= 5 * GALLOP_INTRO_FRAME_LENGTH) {
            U8(player, GALLOP_ANIM_FRAME) = 0;
        } else if (U8(player, GALLOP_ANIM_TIMER) <= 6 * GALLOP_INTRO_FRAME_LENGTH) {
            U8(player, GALLOP_ANIM_FRAME) = 1;
        } else if (U8(player, GALLOP_ANIM_TIMER) <= 7 * GALLOP_INTRO_FRAME_LENGTH) {
            U8(player, GALLOP_ANIM_FRAME) = 2;
        } else if (U8(player, GALLOP_ANIM_TIMER) <= 8 * GALLOP_INTRO_FRAME_LENGTH) {
            U8(player, GALLOP_ANIM_FRAME) = 3;
        } else {
            U8(player, GALLOP_PHASE) = GALLOP_PHASE_RUN;
            U8(player, GALLOP_ANIM_TIMER) = 0;
            U8(player, GALLOP_ANIM_FRAME) = 0;
            if (U8(player, GALLOP_SHOW_MESSAGE) == 1) {
                Hud_ShowMessage(gHud, GALLOP_MESSAGE, S32(player, GALLOP_PLAYER_INDEX), 0);
                U8(player, GALLOP_SHOW_MESSAGE) = 0;
            }
        }
    } else if (U8(player, GALLOP_PHASE) == GALLOP_PHASE_REBOUND) {
        U8(player, GALLOP_ANIM_TIMER)++;
        if (U8(player, GALLOP_ANIM_TIMER) <= 1 * GALLOP_INTRO_FRAME_LENGTH) {
            U8(player, GALLOP_ANIM_FRAME) = 0;
        } else if (U8(player, GALLOP_ANIM_TIMER) <= 2 * GALLOP_INTRO_FRAME_LENGTH) {
            U8(player, GALLOP_ANIM_FRAME) = 1;
        } else if (U8(player, GALLOP_ANIM_TIMER) <= 3 * GALLOP_INTRO_FRAME_LENGTH) {
            U8(player, GALLOP_ANIM_FRAME) = 2;
        } else if (U8(player, GALLOP_ANIM_TIMER) <= 4 * GALLOP_INTRO_FRAME_LENGTH) {
            U8(player, GALLOP_ANIM_FRAME) = 3;
        } else if (U8(player, GALLOP_ANIM_TIMER) <= 5 * GALLOP_INTRO_FRAME_LENGTH) {
            U8(player, GALLOP_ANIM_FRAME) = 0;
        } else if (U8(player, GALLOP_ANIM_TIMER) <= 6 * GALLOP_INTRO_FRAME_LENGTH) {
            U8(player, GALLOP_ANIM_FRAME) = 1;
        } else {
            U8(player, GALLOP_PHASE) = GALLOP_PHASE_RUN;
            U8(player, GALLOP_ANIM_TIMER) = 0;
            U8(player, GALLOP_ANIM_FRAME) = 0;
        }
    } else {
        void* spurPressed;
        if (S32(player, GALLOP_AUTO_SPUR_TIME) > 0 || ((spurPressed = Player_CheckPadButtons(player, GALLOP_SPUR_BUTTON)) != NULL && !fn_8022AF5C())) {
            U8(player, GALLOP_SPURRED) = 1;
        }
        if (U8(player, GALLOP_SPURRED) == 1) {
            U8(player, GALLOP_ANIM_TIMER) += 2;
        } else {
            U8(player, GALLOP_ANIM_TIMER)++;
        }
        if (U8(player, GALLOP_ANIM_TIMER) >= GALLOP_STEP_LENGTH) {
            U8(player, GALLOP_ANIM_FRAME) = 0;
            U8(player, GALLOP_ANIM_TIMER) = 0;
            if (U8(player, GALLOP_SPURRED) == 1) {
                F32(player, GALLOP_SPEED) = 4.0f;
            } else {
                F32(player, GALLOP_SPEED) = 3.0f;
            }
            U8(player, GALLOP_SPURRED) = 0;
        }
        if (U8(player, GALLOP_ANIM_TIMER) < 7) {
            U8(player, GALLOP_ANIM_FRAME) = 0;
        } else if (U8(player, GALLOP_ANIM_TIMER) < 12) {
            U8(player, GALLOP_ANIM_FRAME) = 1;
        } else {
            U8(player, GALLOP_ANIM_FRAME) = 2;
        }
        if (U8(player, GALLOP_ANIM_FRAME) >= 1) {
            F32(player, GALLOP_SPEED) -= 0.2f;
            if (F32(player, GALLOP_SPEED) < 2.0f) {
                F32(player, GALLOP_SPEED) = 2.0f;
            }
        }
        if (F32(player, GALLOP_Z) > 0.0f) { // jumping
            if (F32(player, GALLOP_VELOCITY_Z) > 1.0f) {
                U8(player, GALLOP_ANIM_FRAME) = 2;
            } else {
                U8(player, GALLOP_ANIM_FRAME) = 0;
            }
        }
    }
    setBoxAround(player, 0x4b0, 20.0f);
    setBoxAround(player, 0x4a0, 12.0f);
    setOfs30c(player, 0.0f, 0.0f);
    S32(player, 0x3f0) = -1;
}
extern "C" {
u8 fn_80241230(char*);
u8 fn_80241284(char*);
u8 fn_80241338(char*);
u8 fn_802412E0(char*);
}
inline void hitR(char* p) {
    setBox(p, 0x5ec, 8.0f + po_->pos.x, po_->pos.y - 8.0f, 16.0f + po_->pos.x, 8.0f + po_->pos.y);
    S32(p, 0x3ec) = 0;
    U8(p, 0xb98) = 1;
}
inline void hitL(char* p) {
    setBox(p, 0x5ec, po_->pos.x - 16.0f, po_->pos.y - 8.0f, po_->pos.x - 8.0f, 8.0f + po_->pos.y);
    S32(p, 0x3ec) = 1;
    U8(p, 0xb98) = 1;
}
inline void hitD(char* p) {
    setBox(p, 0x5ec, po_->pos.x - 8.0f, 8.0f + po_->pos.y, 8.0f + po_->pos.x, 16.0f + po_->pos.y);
    S32(p, 0x3ec) = 2;
    U8(p, 0xb98) = 1;
}
inline void hitU(char* p) {
    setBox(p, 0x5ec, po_->pos.x - 8.0f, po_->pos.y - 16.0f, 8.0f + po_->pos.x, po_->pos.y - 8.0f);
    S32(p, 0x3ec) = 3;
    U8(p, 0xb98) = 1;
}
inline void hitAll(char* p) {
    setBox(p, 0x5ec, po_->pos.x - 15.0f, po_->pos.y - 15.0f, 15.0f + po_->pos.x, po_->pos.y - 15.0f);
    S32(p, 0x3ec) = -1;
    U8(p, 0xb98) = 1;
}
// Updates the player hitbox from the current action and facing direction.
void fn_80276078(char* player) {
    U8(player, 0xb98) = 0;
    if (!fn_802413F0(player)) {
        return;
    }
    if (S32(player, 0x468) > 0) {
        hitAll(player);
    } else if (S32(player, 0x1240) == 0 || S32(player, 0x1240) == 2 || S32(player, 0x1240) == 3) {
        switch (S32(player, FORCED_MOVE_DIRECTION)) {
        case FORCED_MOVE_POSITIVE_X:
            hitR(player);
            break;
        case FORCED_MOVE_NEGATIVE_X:
            hitL(player);
            break;
        case FORCED_MOVE_POSITIVE_Y:
            hitD(player);
            break;
        case FORCED_MOVE_NEGATIVE_Y:
            hitU(player);
            break;
        }
    } else if (fn_80241284(player) || fn_80241230(player)) {
        hitAll(player);
    } else if (fn_80241338(player)) {
        switch (S32(player, FORCED_MOVE_DIRECTION)) {
        case FORCED_MOVE_POSITIVE_X:
            hitU(player);
            break;
        case FORCED_MOVE_NEGATIVE_X:
            hitU(player);
            break;
        case FORCED_MOVE_POSITIVE_Y:
            hitL(player);
            break;
        case FORCED_MOVE_NEGATIVE_Y:
            hitR(player);
            break;
        }
    } else if (fn_802412E0(player)) {
        switch (S32(player, FORCED_MOVE_DIRECTION)) {
        case FORCED_MOVE_POSITIVE_X:
            hitL(player);
            break;
        case FORCED_MOVE_NEGATIVE_X:
            hitR(player);
            break;
        case FORCED_MOVE_POSITIVE_Y:
            hitU(player);
            break;
        case FORCED_MOVE_NEGATIVE_Y:
            hitD(player);
            break;
        }
    }
}
extern "C" u8 Player_IsAttackHeld(char*);
extern "C" void Player_SetFacingBoxesFromDir(char*);
inline void setOfs30c2(char* p, f32 x, f32 y) {
    PlayerOfs* po = (PlayerOfs*)p;
    JGeometry::TVec3<f32>* v = (JGeometry::TVec3<f32>*)(p + 0x30c);
    v->set(x, y, 0.0f);
    *v += po->pos;
}
inline void endState(char* p, u8 n) {
    if (U8(p, 0x3fa) >= n) {
        if (Player_IsAttackHeld(p)) {
            Player_RequestState(p, 8);
        } else {
            Player_RequestState(p, 0);
        }
    } else {
        U8(p, 0x3fa)++;
    }
}
void fn_802756E4(char* p) {
    s32 ang = 0;
    switch (S32(p, 0x45c)) {
    case 0:
        if (U8(p, 0x3fa) < 4) {
            U8(p, 0x3fb) = U8(p, 0x3fa);
        } else {
            U8(p, 0x3fb) = U8(p, 0x3fa) - 1;
        }
        if (U8(p, 0x3fb) >= 7) {
            U8(p, 0x3fb) = 6;
        }
        endState(p, 7);
        switch (S32(p, 0x3dc)) {
        case 0: ang = (s16)(U8(p, 0x3fb) << 12) - 0x4000; break;
        case 1: ang = (s16)(-U8(p, 0x3fb) << 12) - 0x4000; break;
        case 2: ang = (s16)(-U8(p, 0x3fb) << 12) - 0x8000; break;
        case 3: ang = (s16)(-U8(p, 0x3fb) << 12); break;
        }
        break;
    case 1:
        if (U8(p, 0x3fa) < 4) {
            U8(p, 0x3fb) = U8(p, 0x3fa);
        } else {
            U8(p, 0x3fb) = U8(p, 0x3fa) - 1;
        }
        if (U8(p, 0x3fb) >= 8) {
            U8(p, 0x3fb) = 7;
        }
        endState(p, 8);
        switch (S32(p, 0x3dc)) {
        case 0: ang = (s16)(-U8(p, 0x3fb) << 12) + 0x4000; break;
        case 1: ang = (s16)(U8(p, 0x3fb) << 12) + 0x4000; break;
        case 2: ang = (s16)(U8(p, 0x3fb) << 12); break;
        case 3: ang = (s16)(U8(p, 0x3fb) << 12) - 0x8000; break;
        }
        break;
    case 2:
        if (U8(p, 0x3fa) < 1) {
            U8(p, 0x3fb) = 0;
        } else if (U8(p, 0x3fa) < 5) {
            U8(p, 0x3fb) = 1;
        } else if (U8(p, 0x3fa) < 6) {
            U8(p, 0x3fb) = 2;
        } else {
            U8(p, 0x3fb) = 3;
        }
        endState(p, 7);
        Player_SetFacingBoxesFromDir(p);
        break;
    case 3:
        if (U8(p, 0x3fa) < 2) {
            U8(p, 0x3fb) = 0;
        } else if (U8(p, 0x3fa) < 4) {
            U8(p, 0x3fb) = 1;
        } else if (U8(p, 0x3fa) < 13) {
            U8(p, 0x3fb) = 2;
        } else {
            U8(p, 0x3fb) = 3;
        }
        endState(p, 15);
        Player_SetFacingBoxesFromDir(p);
        break;
    case 4:
        if (U8(p, 0x3fa) < 6) {
            U8(p, 0x3fb) = 0;
        } else if (U8(p, 0x3fa) < 7) {
            U8(p, 0x3fb) = 1;
        } else if (U8(p, 0x3fa) < 8) {
            U8(p, 0x3fb) = 2;
        } else if (U8(p, 0x3fa) < 9) {
            U8(p, 0x3fb) = 3;
        } else if (U8(p, 0x3fa) < 11) {
            U8(p, 0x3fb) = 4;
        } else {
            U8(p, 0x3fb) = 5;
        }
        endState(p, 30);
        Player_SetFacingBoxesFromDir(p);
        break;
    }
    switch (S32(p, 0x45c)) {
    case 0:
    case 1:
        Player_SetFacingBoxesFromDir(p);
        s16 a2 = ang;
        if (a2 <= -0x7000) {
            setOfs30c2(p, -16.0f, 0.0f);
        } else if (a2 <= -0x5000) {
            setOfs30c2(p, -16.0f, -16.0f);
        } else if (a2 <= -0x3000) {
            setOfs30c2(p, 0.0f, -16.0f);
        } else if (a2 <= -0x1000) {
            setOfs30c2(p, 16.0f, -16.0f);
        } else if (a2 <= 0x1000) {
            setOfs30c2(p, 16.0f, 0.0f);
        } else if (a2 <= 0x3000) {
            setOfs30c2(p, 16.0f, 16.0f);
        } else if (a2 <= 0x5000) {
            setOfs30c2(p, 0.0f, 16.0f);
        } else if (a2 <= 0x7000) {
            setOfs30c2(p, -16.0f, 16.0f);
        } else {
            setOfs30c2(p, -16.0f, 0.0f);
        }
        break;
    case 2:
    case 3:
    case 4:
        Player_SetFacingBoxesFromDir(p);
        break;
    }
}
inline void faceLeft(char* p, s32 d) {
    setBox(p, 0x4b0, po_->pos.x - 32.0f, po_->pos.y - 8.0f, po_->pos.x - 16.0f, 8.0f + po_->pos.y);
    setBox(p, 0x4a0, po_->pos.x - 16.0f, po_->pos.y - 8.0f, 4.0f + po_->pos.x, 8.0f + po_->pos.y);
    setOfs30c(p, -16.0f, 0.0f);
    S32(p, 0x3f0) = d;
}
inline void faceRight(char* p, s32 d) {
    setBox(p, 0x4b0, 16.0f + po_->pos.x, po_->pos.y - 8.0f, 32.0f + po_->pos.x, 8.0f + po_->pos.y);
    setBox(p, 0x4a0, po_->pos.x - 4.0f, po_->pos.y - 8.0f, 16.0f + po_->pos.x, 8.0f + po_->pos.y);
    setOfs30c(p, 16.0f, 0.0f);
    S32(p, 0x3f0) = d;
}
inline void faceUp(char* p, s32 d) {
    setBox(p, 0x4b0, po_->pos.x - 8.0f, po_->pos.y - 32.0f, 8.0f + po_->pos.x, po_->pos.y - 16.0f);
    setBox(p, 0x4a0, po_->pos.x - 8.0f, po_->pos.y - 16.0f, 8.0f + po_->pos.x, 4.0f + po_->pos.y);
    setOfs30c(p, 0.0f, -16.0f);
    S32(p, 0x3f0) = d;
}
inline void faceDown(char* p, s32 d) {
    setBox(p, 0x4b0, po_->pos.x - 8.0f, 16.0f + po_->pos.y, 8.0f + po_->pos.x, 32.0f + po_->pos.y);
    setBox(p, 0x4a0, po_->pos.x - 8.0f, po_->pos.y - 4.0f, 8.0f + po_->pos.x, 16.0f + po_->pos.y);
    setOfs30c(p, 0.0f, 16.0f);
    S32(p, 0x3f0) = d;
}
// Set the player's forward boxes and interaction point from the facing angle.
void Player_SetAttackBoxesFromSpinAngle(char* player) {
    s16 facingAngle = S16(player, 0x11c0);
    if (facingAngle < -0x7000) {
        faceLeft(player, 1);
    } else if (facingAngle < -0x5000) {
        setBox(player, 0x4b0, po_->pos.x - 24.0f, po_->pos.y - 24.0f, po_->pos.x - 8.0f, po_->pos.y - 8.0f);
        setBox(player, 0x4a0, po_->pos.x - 16.0f, po_->pos.y - 16.0f, po_->pos.x, po_->pos.y);
        setOfs30c(player, -16.0f, -16.0f);
        if (S32(player, 0x3f0) != 3 || S32(player, 0x3f0) != 1) {
            S32(player, 0x3f0) = 3;
        }
    } else if (facingAngle < -0x3000) {
        faceUp(player, 3);
    } else if (facingAngle < -0x1000) {
        setBox(player, 0x4b0, 8.0f + po_->pos.x, po_->pos.y - 24.0f, 24.0f + po_->pos.x, po_->pos.y - 8.0f);
        setBox(player, 0x4a0, po_->pos.x, po_->pos.y - 16.0f, 16.0f + po_->pos.x, po_->pos.y);
        setOfs30c(player, 16.0f, -16.0f);
        if (S32(player, 0x3f0) != 3 || S32(player, 0x3f0) != 0) {
            S32(player, 0x3f0) = 3;
        }
    } else if (facingAngle < 0x1000) {
        faceRight(player, 0);
    } else if (facingAngle < 0x3000) {
        setBox(player, 0x4b0, 8.0f + po_->pos.x, 8.0f + po_->pos.y, 24.0f + po_->pos.x, 24.0f + po_->pos.y);
        setBox(player, 0x4a0, po_->pos.x, po_->pos.y, 16.0f + po_->pos.x, 16.0f + po_->pos.y);
        setOfs30c(player, 16.0f, 16.0f);
        if (S32(player, 0x3f0) != 2 || S32(player, 0x3f0) != 0) {
            S32(player, 0x3f0) = 2;
        }
    } else if (facingAngle < 0x5000) {
        faceDown(player, 2);
    } else if (facingAngle < 0x7000) {
        setBox(player, 0x4b0, po_->pos.x - 24.0f, 8.0f + po_->pos.y, po_->pos.x - 8.0f, 24.0f + po_->pos.y);
        setBox(player, 0x4a0, po_->pos.x - 16.0f, po_->pos.y, po_->pos.x, 16.0f + po_->pos.y);
        setOfs30c(player, -16.0f, 16.0f);
        if (S32(player, 0x3f0) != 2 || S32(player, 0x3f0) != 1) {
            S32(player, 0x3f0) = 2;
        }
    } else {
        faceLeft(player, 1);
    }
}
// Set the player's forward boxes facing opposite to the 4-way direction at 0x3dc.
void Player_SetReversedFacingBoxes(char* player) {
    switch (S32(player, 0x3dc)) {
    case 0: faceLeft(player, 1); break;
    case 1: faceRight(player, 0); break;
    case 2: faceUp(player, 3); break;
    case 3: faceDown(player, 2); break;
    }
}
// Set the player's forward boxes and interaction point from the 4-way direction at 0x3dc.
void Player_SetFacingBoxesFromDir(char* player) {
    switch (S32(player, 0x3dc)) {
    case 0: faceRight(player, 0); break;
    case 1: faceLeft(player, 1); break;
    case 2: faceDown(player, 2); break;
    case 3: faceUp(player, 3); break;
    }
}
/* Enter player state 15: reset its timer, and coming from states 7, 8, 9 or 0x1c spawn the two
 * facing-specific effects (unless already alive, at 0x135c and 0x132c) with their sounds;
 * other previous states only play a sound. */
void Player_EnterState15(char* player) {
    S32(player, 0x464) = 0x3c;
    U8(player, 0x458) = 0;
    s32 prevState = S32(player, 0x11e4);
    if (prevState == 7 || (u32)(prevState - 8) <= 1 || prevState == 0x1c) {
        if (PTR(player, 0x135c) == NULL) {
            switch (S32(player, 0x3dc)) { // facing: right, left, down, up
            case 0:
                PTR(player, 0x135c) = SpawnParticleEffect(PTR(player, 0x3b4), player + 0x8, 0x248, 0, 0, 0, NULL, 1, 1.0f);
                break;
            case 1:
                PTR(player, 0x135c) = SpawnParticleEffect(PTR(player, 0x3b4), player + 0x8, 0x247, 0, 0, 0, NULL, 1, 1.0f);
                break;
            case 2:
                PTR(player, 0x135c) = SpawnParticleEffect(PTR(player, 0x3b4), player + 0x8, 0x246, 0, -1, 0, NULL, 1, 1.0f);
                break;
            case 3:
                PTR(player, 0x135c) = SpawnParticleEffect(PTR(player, 0x3b4), player + 0x8, 0x249, 0, 0, 0, NULL, 1, 1.0f);
                break;
            }
        }
        if (PTR(player, 0x132c) == NULL) {
            switch (S32(player, 0x3dc)) {
            case 0:
                PTR(player, 0x132c) = SpawnParticleEffect(PTR(player, 0x3b4), player + 0x8, 0x244, 0, 0, 0, player + 0x1330, 1, 1.0f);
                break;
            case 1:
                PTR(player, 0x132c) = SpawnParticleEffect(PTR(player, 0x3b4), player + 0x8, 0x243, 0, 0, 0, player + 0x1330, 1, 1.0f);
                break;
            case 2:
                PTR(player, 0x132c) = SpawnParticleEffect(PTR(player, 0x3b4), player + 0x8, 0x242, 0, -1, 0, player + 0x1330, 1, 1.0f);
                break;
            case 3:
                PTR(player, 0x132c) = SpawnParticleEffect(PTR(player, 0x3b4), player + 0x8, 0x245, 0, 0, 0, player + 0x1330, 1, 1.0f);
                break;
            }
        }
        PlayPlayerSound(player, 0x10014);
        PlayPlayerSound(player, 0x2004c);
    } else if (prevState == 3) {
        PlayPlayerSound(player, 0x10016);
        PlayPlayerSound(player, 0x2004d);
    } else {
        PlayPlayerSound(player, 0x10004);
    }
}
extern const Vec2f lbl_8046BCA8[];
u8 Player_IsBeingCarried(s32);
u8 fn_802DEBF8(void);
u8 Player_IsAttackTriggered(char*);
u8 fn_80243234(char*);
struct PlayerCombo {
    u8 pad0[0x117c];
    s32 mTimerA[4];
    s32 mTimerB[4];
    u8 mDir[4][4];
};
inline bool comboAllSet(char* p) {
    PlayerCombo* c = (PlayerCombo*)p;
    for (int i = 0; i < 4; i++) {
        if (!(c->mTimerA[i] > 0)) {
            return false;
        }
    }
    return true;
}
inline s32 comboDirCount(char* p) {
    PlayerCombo* c = (PlayerCombo*)p;
    for (int i = 0; i < 4; i++) {
        if (!(c->mTimerB[i] > 0)) {
            return i;
        }
        bool any = 0;
        for (int j = 0; j < 4; j++) {
            if (c->mDir[i][j] == 1) {
                any = 1;
            }
        }
        if (!any) {
            return i;
        }
    }
    return 4;
}
// Starts an attack when the attack button is pressed and the player may act. All four
// combo timers running, or at least three combo directions held, or a pending combo
// (+0x11D4) start the combined attack (state 9, kind 2/3/4 in +0x11AC); otherwise, with
// the item flag set, state 7 (launched along the facing direction's table entry) or
// state 5, else the plain attack (state 4). Returns TRUE if a state was entered.
BOOL Player_TryStartAttack(char* player) {
    if (S32(player, 0xc9c) > 0) {
        return 0;
    }
    if (Player_IsLinked(player) && Player_GetFormation(player) == 5) {
        return 0;
    }
    if (Player_IsLinked(player) && Player_IsBeingCarried(Player_GetLinkTargetIndex(player)) && Player_GetFormation(player) != 4) {
        return 0;
    }
    if (fn_802DEBF8()) {
        return 0;
    }
    if (fn_80241544(player) <= 0) {
        return 0;
    }
    if (Player_IsAttackTriggered(player)) {
        if (comboAllSet(player)) {
            if (Player_RequestState(player, 9)) {
                S32(player, 0x11ac) = 2;
                return 1;
            }
        } else {
            if (comboDirCount(player) >= 3) {
                if (Player_RequestState(player, 9)) {
                    S32(player, 0x11ac) = 3;
                    return 1;
                }
            } else if (S32(player, 0x11d4) > 0) {
                if (Player_RequestState(player, 9)) {
                    S32(player, 0x11ac) = 4;
                    return 1;
                }
            } else if (U8(PTR(player, 0xbf0), 0xb4) != 0) {
                if (fn_80243234(player)) {
                    if (Player_RequestState(player, 7)) {
                        F32(player, 0x344) = lbl_8046BCA8[S32(player, 0x3dc)].x;
                        F32(player, 0x348) = lbl_8046BCA8[S32(player, 0x3dc)].y;
                        F32(player, 0x34c) = -4.0f;
                        return 1;
                    }
                } else if (Player_RequestState(player, 5)) {
                    return 1;
                }
            } else if (Player_RequestState(player, 4)) {
                return 1;
            }
        }
    }
    return 0;
}
void fn_802356B8(s32);

extern "C" {
void Player_GetFormationTarget(char*, JGeometry::TVec3<f32>*);
f32 PSVECMag(const Vec*);
u8 fn_80241284(char*);
s32 fn_80237810(s32);
s32 fn_8024189C(char*);
extern const Vec2f lbl_8046BD88[];
}
static inline void playerMovementDelta(JGeometry::TVec3<f32>& out, const JGeometry::TVec3<f32>& target, const JGeometry::TVec3<f32>& pos) {
    JGeometry::TVec3<f32> delta(target);
    delta -= pos;
    out = delta;
}

void fn_8027B648(char* player) {
    // Move during the sword swing, spawn its beam, and track the swing with the emitter.
    JGeometry::TVec3<f32> targetPosition;
    JGeometry::TVec3<f32> step;
    JGeometry::TVec3<f32> emitterPosition;
    JGeometry::TVec3<f32> movementDelta;
    JGeometry::TVec3<f32> beamPosition;
    Player_UpdateSpinAttackSwing(player);
    if (Player_GetFormation(player) == 3 && !fn_8023434C(S32(player, 0x4)) && U8(player, 0x3fa) >= 11 && U8(player, 0x3fa) < 35) {
        Player_GetFormationTarget(player, &targetPosition);
        JGeometry::TVec3<f32>& position = *(JGeometry::TVec3<f32>*)(player + 8);
        playerMovementDelta(movementDelta, targetPosition, position);
        step = movementDelta;
        step.z = 0.0f;
        if (PSVECMag((Vec*)&step) >= 6.0f) {
            step.normalize();
            step.scale(6.0f);
            position += step;
        } else {
            position.set(targetPosition);
        }
    }
    fn_802A20F0(lbl_8053AC98, player + 0x30c, S32(player, 0x4), PTR(player, 0x3b4), 0, 1);
    fn_80268B3C(player);
    if (U8(player, 0x3fa) == 10) {
        s32 facing = S32(player, 0x3dc);
        if (S32(player, 0xb38) < 0) {
            if (fn_80241284(player) && S32(player, 0x11ac) == 1 && fn_80241544(player) >= 2) {
                goto spawnBeam;
            }
            if (Player_IsLinked(player)) {
                s32 beamThreshold = fn_80237810(Player_GetLinkTargetIndex(player));
                if (fn_80237774(Player_GetLinkTargetIndex(player)) >= beamThreshold) {
                    goto spawnBeam;
                }
                goto updateEmitter;
            } else {
                register s32 beamThreshold = fn_802417CC(player);
                if (fn_8024189C(player) < beamThreshold) {
                    goto updateEmitter;
                }
            }
        spawnBeam:
            beamPosition.x = F32(player, 0x8);
            beamPosition.y = F32(player, 0xc);
            beamPosition.z = F32(player, 0x10);
            beamPosition.x += lbl_8046BD88[facing].x;
            beamPosition.y += lbl_8046BD88[facing].y;
            if (fn_80241284(player) && S32(player, 0x11ac) == 1) {
                long playerIndex = S32(player, 0x4);
                S32(player, 0xb38) = Actor_CreateByID(GetActorPool(), 'SWBM', PTR(player, 0x3b4), &beamPosition, ((facing & 3) << 4) | 0x100 | (playerIndex & 3), -1, playerIndex);
            } else {
                register s32 playerIndex = S32(player, 0x4);
                S32(player, 0xb38) = Actor_CreateByID(GetActorPool(), 'SWBM', PTR(player, 0x3b4), &beamPosition, ((facing & 3) << 4) | (playerIndex & 3), -1, playerIndex);
            }
            if (S32(player, 0xb38) >= 0) {
                S32(player, 0xb6c) = S32(player, 0x3b4);
            }
        }
    }
updateEmitter:
    if (PTR(player, 0x12bc) != NULL) {
        emitterPosition = *(JGeometry::TVec3<f32>*)(player + 8);
        emitterPosition.x += JMASCos(S16(player, (u32)0x11c0)) * 20.0f;
        emitterPosition.y += JMASSin(S16(player, 0x11c0)) * 20.0f;
        UpdateEmitterPosition(PTR(player, 0x12bc), &emitterPosition, 0, 1, 1);
    }
}
void fn_8027BC90(char* p) {
    stopEmitter(p, 0x1274);
    stopEmitter(p, 0x128c);
    killEmitter(p, 0x12b0);
    killEmitter(p, 0x12b4);
    killEmitter(p, 0x12b8);
    s32 id = S32(p, 0x12c0);
    if (id >= 0) {
        char* a = (char*)ActorPool_GetByHandle(GetActorPool(), id);
        if (a != NULL) {
            U8(a, 0x11c) = 0;
        }
        S32(p, 0x12c0) = -1;
    }
    if (S32(p, 0x1244) != 0xf) {
        F32(p, 0x10) = 0.0f;
    }
    if (U8(p, 0xcae) == 1) {
        for (s32 i = 0; i < 4; i++) {
            if (i != S32(p, 0x4) && isSamePlayerGroup(S32(p, 0x4), i)) {
                fn_802356B8(i);
            }
        }
    }
    if (U8(p, 0xcae) == 1 || U8(p, 0xcaf) == 1 || (S32(p, 0x1244) != 0x38 && S32(p, 0x1244) != 0x37)) {
        U8(p, 0xcad) = 0;
        U8(p, 0x403) = 0;
    }
    U8(p, 0xcae) = 0;
    U8(p, 0xcaf) = 0;
    S32(p, 0x40c) = 0;
}
void fn_8027C4FC(char* p) {
    S32(p, 0xbf4) = 2;
    U8(p, 0x458) = 1;
    U8(p, 0xcae) = 0;
    U8(p, 0xcaf) = 0;
    if (U8(p, 0xcad) == 0) {
        U8(p, 0xcad) = 1;
        U8(p, 0x403) = 0;
    }
    F32(p, 0x344) = 0.0f;
    F32(p, 0x348) = 0.0f;
    F32(p, 0x34c) = 0.0f;
    if (U8(p, 0x403) < 0x30) {
        if (PTR(p, 0x12b0) == NULL) {
            PTR(p, 0x12b0) = SpawnParticleEffect(PTR(p, 0x3b4), p + 0x8, 0x26f, 0, 1, 0, 0, 1, 1.0f);
        }
    } else if (PTR(p, 0x12b4) == NULL) {
        if (fn_80241544(p) == 2) {
            if (S32(p, 0x3dc) == 0 || S32(p, 0x3dc) == 1) {
                PTR(p, 0x12b4) = SpawnParticleEffect(PTR(p, 0x3b4), p + 0x12a4, 0x271, 0, -1, 0, 0, 1, 1.0f);
            } else {
                PTR(p, 0x12b4) = SpawnParticleEffect(PTR(p, 0x3b4), p + 0x12a4, 0x273, 0, -1, 0, 0, 1, 1.0f);
            }
        } else {
            if (S32(p, 0x3dc) == 0 || S32(p, 0x3dc) == 1) {
                PTR(p, 0x12b4) = SpawnParticleEffect(PTR(p, 0x3b4), p + 0x12a4, 0x270, 0, -1, 0, 0, 1, 1.0f);
            } else {
                PTR(p, 0x12b4) = SpawnParticleEffect(PTR(p, 0x3b4), p + 0x12a4, 0x272, 0, -1, 0, 0, 1, 1.0f);
            }
        }
    }
    U8(p, 0x404) = 0;
    S32(p, 0x40c) = 0;
}
void fn_8027C6B8(char* p) { U8(p, 0x436) = 0; }
extern "C" {
f32 Player_GetStickYByIndex(s32);
u8 Player_IsAttackHeld(char*);
}
struct RoomRect { f32 x0, y0, x1, y1; };
inline bool rectIn(const RoomRect& r, const JGeometry::TVec2<f32>& v) {
    bool in = 0;
    if (v.x >= r.x0 && v.y >= r.y0 && v.x < r.x1 && v.y < r.y1) {
        in = 1;
    }
    return in;
}
inline bool pointInRect(const JGeometry::TVec2<f32>& v, const RoomRect& r) {
    const f32* coords = &v.x;
    f32 x = *coords++;
    f32 y;
    bool in = 0;
    if (x >= r.x0 && (y = *coords) >= r.y0 && x < r.x1 && y < r.y1) {
        in = 1;
    }
    return in;
}
inline bool rectContains(f32 x, f32 y, const RoomRect& r) {
    bool in = 0;
    if (x >= r.x0 && y >= r.y0 && x < r.x1 && y < r.y1) in = 1;
    return in;
}
inline void stopVel(char* p) {
    ((JGeometry::TVec3<f32>*)(p + 0x368))->set(F32(p, 0x344), F32(p, 0x348), 0.0f);
    F32(p, 0x344) = 0.0f;
    F32(p, 0x348) = 0.0f;
    F32(p, 0x34c) = 0.0f;
}
inline void landVel(char* p) {
    if (Player_IsAttackHeld(p)) {
        if (Player_RequestState(p, 8)) {
            stopVel(p);
        }
    } else {
        if (Player_RequestState(p, 0)) {
            stopVel(p);
        }
    }
}
extern "C" {
void* Player_IsButtonHeld(char*, s32);
void fn_80274CB8(char*);
u8 fn_8022486C(void*, void*);
s8 fn_8024EE0C(char*);
s8 fn_8024EE14(char*);
extern u8* gGraphicsMgr;
extern const JGeometry::TVec3<f32> lbl_8046BBA8[];
}
void fn_8027BE74(char* p) {
    U8(p, 0x404)++;
    JGeometry::TVec3<f32>* vel = (JGeometry::TVec3<f32>*)(p + 0x344);
    if (!vel->isZero() || F32(p, 0x10) > 0.0f) {
        JMathInlineVEC::PSVECAdd((Vec*)(p + 8), (Vec*)vel, (Vec*)(p + 8));
        F32(p, 0x34c) -= 0.25f;
        if (F32(p, 0x10) <= 0.0f) {
            F32(p, 0x10) = 0.0f;
            stopVel(p);
            U8(p, 0x43d) = 3;
        }
        if (U8(p, 0x403) < 0xa8) {
            Player_SetFacingBoxesFromDir(p);
        } else {
            Player_SetReversedFacingBoxes(p);
        }
        fn_80274CB8(p);
        fn_80268B3C(p);
    } else {
        if (U8(p, 0x43d) != 0) {
            U8(p, 0x43d)--;
        } else if (Player_IsButtonHeld(p, 0x20) != NULL) {
            if (0.0f == fn_80246F28(p) && U8(PTR(p, 0xbf0), 0xb7) != 0) {
                F32(p, 0x344) = F32(p, 0x368);
                F32(p, 0x348) = F32(p, 0x36c);
            } else {
                F32(p, 0x344) = 2.5f * fn_80247330(p);
                F32(p, 0x348) = 2.5f * -fn_8024712C(p);
            }
            F32(p, 0x34c) = 1.5f;
            PlayPlayerSound(p, 0x10002);
        } else {
            Player_WalkWithStick(p, 1.125f);
        }
        Player_TryStartAttack(p);
        fn_80274CB8(p);
        fn_80268B3C(p);
        if (U8(p, 0x403) < 0xa8) {
            u8* q = (u8*)PTR(p, 0xbf0);
            if (q[S32(p, 0x3dc) + 0x48] != 0 && Player_RequestState(p, 0x37)) {
                const f32* src = (const f32*)&lbl_8046BBA8[S32(p, 0x3dc)];
                f32 sx = *src++;
                f32 sy = *src++;
                F32(p, 0x350) = sx;
                f32 sz = *src;
                F32(p, 0x354) = sy;
                F32(p, 0x358) = sz;
                fn_802A20F0(lbl_8053AC98, p + 0x30c, S32(p, 0x4), PTR(p, 0x3b4), 0, 1);
                if (fn_8022486C(p + 0x30c, PTR(p, 0x3b4))) {
                    PlayPlayerSound(p, 0x20062);
                } else {
                    PlayPlayerSound(p, 0x20061);
                }
            }
        }
    }
    if (PTR(p, 0x12b0) != NULL) {
        JGeometry::TVec3<f32> v(*(JGeometry::TVec3<f32>*)(p + 8));
        switch (S32(p, 0x3dc)) {
        case 0:
            v.x += (U8(p, 0x403) * 14) / 48 + 6;
            break;
        case 1:
            v.x -= (U8(p, 0x403) * 14) / 48 + 6;
            break;
        case 2:
            v.x += 4.0f;
            v.y += (U8(p, 0x403) * 14) / 48 + 2;
            break;
        case 3:
            v.x -= 4.0f;
            v.y -= (U8(p, 0x403) * 14) / 48 + 7;
            break;
        }
        UpdateEmitterPosition(PTR(p, 0x12b0), &v, 0, 1, 1);
    }
    if (PTR(p, 0x12b4) != NULL) {
        JGeometry::TVec3<f32> v(*(JGeometry::TVec3<f32>*)(p + 8));
        if (U8(p, 0x403) < 0xa8) {
            switch (S32(p, 0x3dc)) {
            case 0:
                v.x += 13.0f;
                break;
            case 1:
                v.x -= 13.0f;
                break;
            case 2:
                v.x += 4.0f;
                v.y += 9.0f;
                break;
            case 3:
                v.x -= 4.0f;
                v.y -= 14.0f;
                break;
            }
        } else {
            switch (S32(p, 0x3dc)) {
            case 0:
                v.x -= 19.0f;
                break;
            case 1:
                v.x += 17.0f;
                break;
            case 2:
                v.x += 2.0f;
                v.y -= 17.0f;
                break;
            case 3:
                v.x -= 5.0f;
                v.y += 11.0f;
                break;
            }
        }
        s32 a = fn_8024EE0C(p);
        UpdateEmitterPosition(PTR(p, 0x12b4), &v, fn_8024EE14(p), a - 1, 0);
    }
    if (PTR(p, 0x12b8) != NULL) {
        s32 a = fn_8024EE0C(p);
        UpdateEmitterPosition(PTR(p, 0x12b8), p + 8, fn_8024EE14(p), a - 1, 0);
    }
    if (S32(p, 0x40c) < 30) {
        S32(p, 0x40c)++;
    } else {
        char* g = *(char**)(gGraphicsMgr + 0x24);
        if (U8(g, 0x7f4) == 0) {
            U8(g, 0x7f5) = 1;
        }
    }
    if ((U8(p, 0xcae) == 1 || U8(p, 0xcaf) == 1) && Player_RequestState(p, 0)) {
        U8(p, 0x403) = 0;
    }
}
// Apply gravity and advance the player's airborne animation, then handle landing and floor contact.
void fn_8027C6C4(char* player) {
    F32(player, REBOUND_VELOCITY_Z) -= 0.25f;
    if (F32(player, REBOUND_VELOCITY_Z) < -8.0f) {
        F32(player, REBOUND_VELOCITY_Z) = -8.0f;
    }
    char* roomIndex = (char*)PTR(player, REBOUND_ROOM);
    if (*(u8*)((s32)GetAreaManager() + 0x10000 + roomIndex + 0x31df) != 0) {
        F32(player, FORCED_MOVE_X) += F32(player, REBOUND_VELOCITY);
        F32(player, FORCED_MOVE_Y) -= F32(player, REBOUND_VELOCITY_Z);
        F32(player, REBOUND_Z) = 0.5f;
        RoomRect roomBounds = *(RoomRect*)roomOffset(S32(player, REBOUND_ROOM));
        roomBounds.x0 -= -16.0f;
        roomBounds.y0 -= -16.0f;
        roomBounds.x1 += -16.0f;
        roomBounds.y1 += -16.0f;
        if (F32(player, REBOUND_VELOCITY_Z) < 0.0f) {
            if (U8(PTR(player, FORCED_MOVE_CONTACT), 0x4a) != 0) {
                goto resetHeight;
            } else {
                bool inside = false;
                f32 y;
                f32 x;
                x = F32(player, FORCED_MOVE_X);
                if (x >= roomBounds.x0) {
                    y = F32(player, FORCED_MOVE_Y);
                    if (y >= roomBounds.y0 && x < roomBounds.x1 && y < roomBounds.y1) inside = true;
                }
                if (inside) goto keepHeight;
            }
        resetHeight:
            F32(player, REBOUND_Z) = 0.0f;
        keepHeight:;

        }
    } else {
        JMathInlineVEC::PSVECAdd((Vec*)(player + FORCED_MOVE_X), (Vec*)(player + REBOUND_VELOCITY), (Vec*)(player + FORCED_MOVE_X));
        if (F32(player, REBOUND_VELOCITY_Z) < 0.0f && F32(player, REBOUND_Z) <= 0.0f) {
            F32(player, REBOUND_Z) = 0.0f;
        }
    }
    if (U8(player, REBOUND_FRAMES) < 6) {
        U8(player, 0x3fb) = 0;
    } else if (U8(player, REBOUND_FRAMES) < 7) {
        U8(player, 0x458) = 1;
        U8(player, 0x3fb) = 1;
    } else if (U8(player, REBOUND_FRAMES) < 8) {
        U8(player, 0x3fb) = 2;
    } else if (U8(player, REBOUND_FRAMES) < 9) {
        U8(player, 0x3fb) = 3;
    } else if (U8(player, REBOUND_FRAMES) < 11) {
        U8(player, 0x3fb) = 4;
    } else {
        U8(player, 0x3fb) = 5;
    }
    if (U8(player, REBOUND_FRAMES) >= 15) {
        char* roomIndex = (char*)PTR(player, REBOUND_ROOM);
        if (*(u8*)((s32)GetAreaManager() + 0x10000 + roomIndex + 0x31df) != 0 && Player_GetStickYByIndex(S32(player, FORCED_MOVE_PLAYER_INDEX)) != 0.0f) {
            JGeometry::TVec3<f32> floorProbe;
            Player_GetCollisionProbePosition(player, 2, &floorProbe.x);
            floorProbe.y += 2.0f;
            if (getMapCellType(&floorProbe, PTR(player, REBOUND_ROOM)) != 2) {
                landVel(player);
            }
        }
        if (F32(player, REBOUND_VELOCITY_Z) < 0.0f && F32(player, REBOUND_Z) <= 0.0f) {
            landVel(player);
        }
    } else {
        U8(player, REBOUND_FRAMES)++;
    }
    Player_SetFacingBoxesFromDir(player);
    fn_802685D4(player);
}
#if !defined(VERSION_G4SJ01)
extern "C" u8 fn_80234B24(s32);
#endif
inline bool anyBtn(char* p) {
    u8* s = (u8*)PTR(p, 0xbf0);
    for (s32 i = 0; i < 8; i++) {
        if (s[0xb4] == 1 && (i == 2 || i == 4 || i == 5)) {
            continue;
        }
        if (s[i + 0x48] == 1) {
            return 1;
        }
    }
    return 0;
}
// Apply knockback, then rebound and return to the normal state on landing.
void fn_802791B0(char* player) {
    if (U8(player, REBOUND_PHASE) == 0) {
        JMathInlineVEC::PSVECAdd((Vec*)(player + FORCED_MOVE_X), (Vec*)(player + KNOCKBACK_VELOCITY), (Vec*)(player + FORCED_MOVE_X));
        if (F32(player, REBOUND_Z) < 0.0f) {
            F32(player, REBOUND_Z) = 0.0f;
        }
        F32(player, KNOCKBACK_VELOCITY_Z) -= 0.25f;
        if (F32(player, KNOCKBACK_VELOCITY_Z) < -4.0f) {
            F32(player, KNOCKBACK_VELOCITY_Z) = -4.0f;
        }
        U8(player, 0x11e9) = 1;
        RoomRect roomBounds = *(RoomRect*)roomOffset(S32(player, REBOUND_ROOM));
        roomBounds.x0 -= -16.0f;
        roomBounds.y0 -= -16.0f;
        roomBounds.x1 += -16.0f;
        roomBounds.y1 += -16.0f;
        if (!anyBtn(player)) {
            f32 y;
            f32 x;
            bool insideRoom = 0;
            if ((x = F32(player, FORCED_MOVE_X)) >= roomBounds.x0) {
                if ((y = F32(player, FORCED_MOVE_Y)) >= roomBounds.y0) {
                    if (x < roomBounds.x1) {
                        if (y < roomBounds.y1) {
                            insideRoom = 1;
                        }
                    }
                }
            }
#if defined(VERSION_G4SJ01)
            if (insideRoom) {
#else
            if (insideRoom && (!Player_IsLinked(player) || Player_GetFormation(player) == 4 || fn_80234B24(Player_GetLinkTargetIndex(player)))) {
#endif
                goto updateAnimation;
            }
        }
        if (U8(player, REBOUND_FRAMES) >= REBOUND_INPUT_DELAY) {
            if (fn_8024189C(player) <= 0) {
                Player_RequestState(player, 0x33);
            } else {
                JGeometry::TVec3<f32>& reboundVelocity = *(JGeometry::TVec3<f32>*)(player + REBOUND_VELOCITY);
                reboundVelocity.x = F32(player, KNOCKBACK_VELOCITY);
                reboundVelocity.y = F32(player, KNOCKBACK_VELOCITY_Y);
                reboundVelocity.z = F32(player, KNOCKBACK_VELOCITY_Z);
                reboundVelocity.z = 0.0f;
                reboundVelocity.normalize();
                reboundVelocity.scale(-2.0f);
                reboundVelocity.z = 4.0f;
                U8(player, REBOUND_PHASE)++;
            }
        }
    } else {
        JMathInlineVEC::PSVECAdd((Vec*)(player + FORCED_MOVE_X), (Vec*)(player + REBOUND_VELOCITY), (Vec*)(player + FORCED_MOVE_X));
        if (F32(player, REBOUND_Z) < 0.0f && F32(player, REBOUND_VELOCITY_Z) < 0.0f) {
            F32(player, REBOUND_Z) = 0.0f;
            stopVel(player);
            Player_RequestState(player, 0);
        } else if (F32(player, REBOUND_VELOCITY_Z) >= -4.0f) {
            F32(player, REBOUND_VELOCITY_Z) -= 0.25f;
            if (F32(player, REBOUND_VELOCITY_Z) < -4.0f) {
                F32(player, REBOUND_VELOCITY_Z) = -4.0f;
            }
        }
    }
updateAnimation:
    if (U8(player, REBOUND_FRAMES) < REBOUND_INPUT_DELAY) {
        U8(player, REBOUND_FRAMES)++;
    }
    if (U8(player, REBOUND_FRAMES) < REBOUND_FIRST_ANIMATION_END) {
        U8(player, REBOUND_ANIMATION_PHASE) = 0;
    } else if (U8(player, REBOUND_FRAMES) < REBOUND_SECOND_ANIMATION_END) {
        U8(player, REBOUND_ANIMATION_PHASE) = 1;
    } else {
        U8(player, REBOUND_ANIMATION_PHASE) = 2;
    }
    fn_80268B3C(player);
}
extern "C++" void JPAGetXYZRotateMtx(s16, s16, s16, f32 (*)[4]);
extern "C" const s32 lbl_8046BC98[];
inline void groundDustFx(char* p) {
    if (F32(p, 0x10) <= 0.0f) {
        if (getMapCellType(p + 8, PTR(p, 0x3b4)) == 0x39) {
            if (PTR(p, 0x1370) == NULL) {
                PTR(p, 0x1370) = SpawnParticleEffect(PTR(p, 0x3b4), p + 8, 0x3d4, 0, -1, (s32)(p + 0x13a8), NULL, 1, 1.0f);
            } else {
                UpdateEmitterPosition(PTR(p, 0x1370), p + 8, 0, -1, 1);
            }
            killEmitter(p, 0x136c);
        } else {
            if (PTR(p, 0x136c) == NULL) {
                PTR(p, 0x136c) = SpawnParticleEffect(PTR(p, 0x3b4), p + 8, 0x3d3, 0, -1, (s32)(p + 0x1398), NULL, 1, 1.0f);
            } else {
                UpdateEmitterPosition(PTR(p, 0x136c), p + 8, 0, -1, 1);
            }
            killEmitter(p, 0x1370);
        }
    }
}
inline void landState(char* p) {
    if (U8(p, 0x3fa) >= 20 && F32(p, 0x10) <= 0.0f) {
        if (fn_8024189C(p) <= 0) {
            Player_RequestState(p, 0x33);
        } else if (S32(p, 0x1248) == 0x4a || S32(p, 0x1248) == 0x4b) {
            Player_RequestState(p, S32(p, 0x1248));
        } else {
            Player_RequestState(p, 0);
        }
    }
}
// Advances the player's airborne movement, handles landing, and updates the attached particle effects.
void fn_80279824(char* player) {
    JMathInlineVEC::PSVECAdd((Vec*)(player + 8), (Vec*)(player + 0x350), (Vec*)(player + 8));
    if (F32(player, 0x10) < 0.0f) {
        F32(player, 0x10) = 0.0f;
    }
    if (F32(player, 0x358) >= -4.0f) {
        F32(player, 0x358) -= 0.25f;
        if (F32(player, 0x358) < -4.0f) {
            F32(player, 0x358) = -4.0f;
        }
    }
    U8(player, 0x3fa)++;
    if (U8(player, 0x3fa) < 10) {
        if (S32(player, 0x488) > 0) {
            U8(player, 0x3fd) = 0;
        } else {
            U8(player, 0x3fd) = 1;
        }
    } else if (U8(player, 0x3fa) < 14) {
        U8(player, 0x3fd) = 2;
    } else {
        U8(player, 0x3fd) = 3;
    }
    if (S32(player, 0x11e4) == 3) {
        U8(player, 0x11e9) = 1;
        s32 room = S32(player, 0x3b4);
        RoomRect roomBounds;
        const u32* boundsWords = (const u32*)roomOffset(room);
        ((u32*)&roomBounds)[0] = boundsWords[0];
        ((u32*)&roomBounds)[1] = boundsWords[1];
        ((u32*)&roomBounds)[2] = boundsWords[2];
        ((u32*)&roomBounds)[3] = boundsWords[3];
        RoomRect* bounds = &roomBounds;
        bounds->x0 -= lbl_805402D4;
        bounds->y0 -= lbl_805402D4;
        bounds->x1 += lbl_805402D4;
        landState(player);
    } else {
        if (F32(player, 0x10) <= 0.0f) {
            Player_WalkWithStick(player, 1.5f);
        }
        landState(player);
    }
    if (PTR(player, 0x135c) != NULL) {
        switch (S32(player, 0x3dc)) {
        case 0:
        case 1:
        case 3:
            UpdateEmitterPosition(PTR(player, 0x135c), player + 8, 0, 0, 1);
            break;
        case 2:
            UpdateEmitterPosition(PTR(player, 0x135c), player + 8, 0, -1, 1);
            break;
        }
        ((JPABaseEmitter*)PTR(player, 0x135c))->setGlobalRotation(JGeometry::TVec3s((s32)0, lbl_8046BC98[S32(player, 0x3dc)], (s32)0));
    }
    if (PTR(player, 0x132c) != NULL) {
        F32(player, 0x1344) = F32(player, 0x8);
        F32(player, 0x1348) = F32(player, 0xc);
        F32(player, 0x134c) = F32(player, 0x10);
        if (S32(player, 0x3dc) == 2) {
            F32(player, 0x1348) -= 3.0f;
        } else if (S32(player, 0x3dc) == 3) {
            F32(player, 0x1348) += 3.0f;
        }
        F32(player, 0x1334) = F32(player, 0x1344);
        F32(player, 0x1338) = F32(player, 0x1348);
        F32(player, 0x133c) = F32(player, 0x134c);
        ((JPABaseEmitter*)PTR(player, 0x132c))->setGlobalRotation(JGeometry::TVec3s((s32)0, lbl_8046BC98[S32(player, 0x3dc)], (s32)0));
    }
    groundDustFx(player);
    if (S32(player, 0x11e4) == 0x17 || S32(player, 0x11e4) == 0x19) {
        fn_802685D4(player);
    } else {
        fn_80268B3C(player);
    }
}
extern "C" {
u8 fn_8024B24C(char*);
void AreaManager_ShakeRoom(void* mgr, s32 a, s32 b, f32 x, f32 y);
void fn_80134DE4(void* game, s32 a, s32 b);
void SpriteMgr_AddWarpEffect(void*, void*, s32, s32, f32, f32);
extern const JGeometry::TVec3<f32> lbl_8046BB78[];
}
inline void quake(void* pos, s32 room) {
    if (room < 8) {
        SpriteMgr_AddWarpEffect(*(void**)(gGraphicsMgr + 0x20), pos, 1, 0, 1.0f, 1.0f);
    }
}
void fn_8027CC90(char* p) {
    JGeometry::TVec3<f32>* vel = (JGeometry::TVec3<f32>*)(p + 0x344);
    if ((!vel->isZero() || F32(p, 0x10) > 0.0f) && U8(p, 0x3fa) >= 11) {
        F32(p, 0x34c) -= 0.25f;
        if (F32(p, 0x34c) < -6.5f) {
            F32(p, 0x34c) = -6.5f;
        }
        char* base = (char*)PTR(p, 0x3b4);
        if (*(u8*)((s32)GetAreaManager() + 0x10000 + base + 0x31df) != 0) {
            F32(p, 0x8) += F32(p, 0x344);
            F32(p, 0xc) -= F32(p, 0x34c);
            F32(p, 0x10) = 0.5f;
            RoomRect r = *(RoomRect*)roomOffset(S32(p, 0x3b4));
            r.x0 -= -16.0f;
            r.y0 -= -16.0f;
            r.x1 += -16.0f;
            r.y1 += -16.0f;
            if (F32(p, 0x34c) < 0.0f) {
                if (U8(PTR(p, 0xbf0), 0x4a) != 0 || !pointInRect(*(JGeometry::TVec2<f32>*)(p + 8), r)) {
                    stopVel(p);
                    F32(p, 0x10) = 0.0f;
                }
            }
        } else {
            JMathInlineVEC::PSVECAdd((Vec*)(p + 8), (Vec*)(p + 0x344), (Vec*)(p + 8));
            if (F32(p, 0x34c) < 0.0f && F32(p, 0x10) <= 0.0f) {
                F32(p, 0x10) = 0.0f;
                stopVel(p);
            }
        }
    }
    if (U8(p, 0x3fa) < 2) {
        U8(p, 0x3fb) = 0;
        U8(p, 0x3fa)++;
    } else if (U8(p, 0x3fa) < 10) {
        U8(p, 0x3fb) = 1;
        U8(p, 0x3fa)++;
    } else if (U8(p, 0x3fa) < 11) {
        U8(p, 0x3fb) = 0;
        U8(p, 0x3fa)++;
    } else if (U8(p, 0x3fa) < 12) {
        U8(p, 0x3fb) = 2;
        char* base = (char*)PTR(p, 0x3b4);
        if (*(u8*)((s32)GetAreaManager() + 0x10000 + base + 0x31df) != 0) {
            S32(p, 0xbf4) = 10;
            U8(p, 0x458) = 1;
        }
        if (F32(p, 0x10) <= 0.0f) {
            u16 g = getMapCellType(p + 8, PTR(p, 0x3b4));
            if ((g == 3 || g == 14) && !fn_8024B24C(p)) {
                Player_RequestState(p, 0);
            } else {
                U8(p, 0x458) = 1;
                S32(p, 0xbf4) = 10;
                AreaManager_ShakeRoom(GetAreaManager(), S32(p, 0x3b4), 0, 4.0f, 0.0f);
                fn_80134DE4(gGameContext, 1, 0);
                void* pp = p + 8;
                if (S32(p, 0x3b4) < 8) {
                    SpriteMgr_AddWarpEffect(*(void**)(gGraphicsMgr + 0x20), pp, 1, 0, 1.0f, 1.0f);
                }
                PlayPlayerSound(p, 0x20024);
                SpawnParticleEffect(PTR(p, 0x3b4), p + 8, 0x23d, 0, 0, 0, NULL, 1, 1.0f);
                SpawnParticleEffect(PTR(p, 0x3b4), p + 8, 0x23e, 0, 0, 0, NULL, 1, 1.0f);
                SpawnParticleEffect(PTR(p, 0x3b4), p + 8, 0x23f, 0, 0, 0, NULL, 1, 1.0f);
                if (g == 0x39 || g == 13) {
                    SpawnParticleEffect(PTR(p, 0x3b4), p + 8, 0x3d0, 0, 0, 0, NULL, 1, 1.0f);
                    s32 no = S32(p, 0x4);
                    Actor_CreateByID(GetActorPool(), 'PEFF', PTR(p, 0x3b4), p + 0x5c0, (no & 3) | 0x2c, -1, no);
                } else {
                    SpawnParticleEffect(PTR(p, 0x3b4), p + 8, 0x3cf, 0, 0, 0, NULL, 1, 1.0f);
                }
                Actor_CreateByID(GetActorPool(), 'PEFF', PTR(p, 0x3b4), p + 0x8, (S32(p, 0x4) & 3) | 0x14, -1, -1);
                U8(p, 0x3fa)++;
            }
        }
    } else if (U8(p, 0x3fa) < 20) {
        U8(p, 0x3fb) = 2;
        U8(p, 0x3fa)++;
    } else {
        U8(p, 0x3fb) = 2;
        Player_RequestState(p, 6);
    }
    PlayerOfs* po = (PlayerOfs*)p;
    const f32* src = (const f32*)&lbl_8046BB78[S32(p, 0x3dc)];
    f32 sx = *src++;
    f32 sy = *src++;
    po->ofs.x = sx;
    f32 sz = *src;
    po->ofs.y = sy;
    po->ofs.z = sz;
    po->ofs += po->pos;
    if (PTR(p, 0x1274) != NULL) {
        F32(p, 0x127c) = F32(p, 0x12a4);
        F32(p, 0x1280) = F32(p, 0x12a8);
        F32(p, 0x1284) = F32(p, 0x12ac);
    }
    if (PTR(p, 0x128c) != NULL) {
        F32(p, 0x1294) = F32(p, 0x12a4);
        F32(p, 0x1298) = F32(p, 0x12a8);
        F32(p, 0x129c) = F32(p, 0x12ac);
    }
    s32 id = S32(p, 0x12c0);
    if (id >= 0) {
        char* a = (char*)ActorPool_GetByHandle(GetActorPool(), id);
        if (a != NULL) {
            *(JGeometry::TVec3<f32>*)(a + 0xc) = ((PlayerOfs*)p)->ofs;
        }
    }
    setBox(p, 0x4b0, po_->pos.x - 20.0f, po_->pos.y - 20.0f, 20.0f + po_->pos.x, 20.0f + po_->pos.y);
    setBox(p, 0x4a0, po_->pos.x - 12.0f, po_->pos.y - 12.0f, 12.0f + po_->pos.x, 12.0f + po_->pos.y);
    setOfs30c(p, 0.0f, 0.0f);
    S32(p, 0x3f0) = -1;
    fn_802685D4(p);
}
inline void spawnDeathFx(char* p) {
    if (fn_80241544(p) <= 1) {
        SpawnParticleEffect(PTR(p, 0x3b4), p + 8, 0x3b0, 1, 1, 0, NULL, 1, 1.0f);
        SpawnParticleEffect(PTR(p, 0x3b4), p + 8, 0x3b1, 1, 1, 0, NULL, 1, 1.0f);
    } else {
        SpawnParticleEffect(PTR(p, 0x3b4), p + 8, 0x3b2, 1, 1, 0, NULL, 1, 1.0f);
        SpawnParticleEffect(PTR(p, 0x3b4), p + 8, 0x3b3, 1, 1, 0, NULL, 1, 1.0f);
    }
    SpawnParticleEffect(PTR(p, 0x3b4), p + 8, 0x3a7, 1, 1, 0, NULL, 1, 1.0f);
    SpawnParticleEffect(PTR(p, 0x3b4), p + 8, 0x3a8, 1, 1, 0, NULL, 1, 1.0f);
    SpawnParticleEffect(PTR(p, 0x3b4), p + 8, 0x3a9, 1, 1, 0, NULL, 1, 1.0f);
    SpawnParticleEffect(PTR(p, 0x3b4), p + 8, 0x3aa, 1, 1, 0, NULL, 1, 1.0f);
    SpawnParticleEffect(PTR(p, 0x3b4), p + 8, 0x3ab, 1, 1, 0, NULL, 1, 1.0f);
    Actor_CreateByID(GetActorPool(), 'TNGL', PTR(p, 0x3b4), p + 8, 1, -1, S32(p, 0x4));
}
inline void reviveLife(char* p) {
    if (S32(p, 0xd30) == 420) {
        U8(p, 0xc00) = 0;
        if (fn_8024189C(p) <= 0) {
            addLife(p, fn_802417CC(p) - 4, 0);
        }
    }
}
void fn_8027776C(char* p) {
    if (U8(gGameContext, 0x7e) == 0) {
        char* a = (char*)ActorPool_GetByHandle(GetActorPool(), ActorPool_FindFirstOfType(GetActorPool(), 'TNGL'));
        if (a != NULL) {
            if (a == NULL) {
                return;
            }
            if (U8(a, 0x251) == 0) {
                return;
            }
        }
        if (S32(p, 0xd30) < 60) {
            S32(p, 0xd30) = 60;
            S32(p, 0x3dc) = 2;
            S32(p, 0x3e8) = 2;
            spawnDeathFx(p);
        }
        reviveLife(p);
        if (S32(p, 0xd30) >= 480) {
            U8(p, 0x124d) = 0;
            Player_RequestState(p, 0);
        } else {
            S32(p, 0xd30)++;
        }
    } else {
        if (S32(p, 0xd30) == 60) {
            S32(p, 0xd30)++;
            S32(p, 0x3dc) = 2;
            S32(p, 0x3e8) = 2;
            spawnDeathFx(p);
        }
        reviveLife(p);
        if (S32(p, 0xd30) >= 480) {
            if (!Player_IsLinked(p) || (Player_IsLinked(p) && !fn_80236B50(Player_GetLinkTargetIndex(p)))) {
                U8(p, 0x124d) = 0;
                Player_RequestState(p, 0);
            }
        } else {
            S32(p, 0xd30)++;
        }
    }
}
extern "C" {
void fn_80230BF4(s32, s32);
void fn_80230C6C(s32);
u8 fn_8025196C(char*, s32);
extern const JGeometry::TVec3<f32> lbl_8046BC38[];
}
void fn_8027A1E0(char* p) {
    s32 oldDir = S32(p, 0x3dc);
    fn_8027439C(p);
    if (F32(p, 0x10) <= 0.0f && (U8(p, 0x3fd) == 1 || U8(p, 0x3fd) == 2)) {
        Player_UpdateFacing(p);
    }
    if (U8(p, 0x3fd) == 1) {
        JGeometry::TVec3<f32> v;
        v.set(lbl_8046BC38[S32(p, 0x3e8)]);
        v.scale(F32(p, 0xbbc));
        if (F32(p, 0x10) > 0.0f) {
            v.scale(0.7f);
        }
        *(JGeometry::TVec3<f32>*)(p + 8) += v;
        if (F32(p, 0x10) <= 0.0f) {
            PlayPlayerSound(p, 0x40076);
            if (Player_CheckPadButtons(p, 0x100) != NULL) {
                F32(p, 0x34c) = 2.0f;
                PlayPlayerSound(p, 0x2004a);
            }
        }
        if (F32(p, 0x10) > 0.0f || F32(p, 0x34c) > 0.0f) {
            F32(p, 0x34c) -= 0.1f;
            F32(p, 0x10) += F32(p, 0x34c);
            if (F32(p, 0x10) < 0.0f) {
                F32(p, 0x34c) = 0.0f;
                F32(p, 0x10) = 0.0f;
                U8(p, 0x3fb) = 0;
                U8(p, 0x3fa) = 6;
            }
        }
        if (getMapCellType(p + 8, PTR(p, 0x3b4)) == 0x39) {
            if (PTR(p, 0x1378) != NULL && oldDir != S32(p, 0x3dc)) {
                EmitterObj* e = (EmitterObj*)PTR(p, 0x1378);
                e->mF4 |= 1;
                e->m24 = 1;
                PTR(p, 0x1378) = NULL;
            }
            if (PTR(p, 0x1378) == NULL) {
                if (S32(p, 0x3dc) == 0 || S32(p, 0x3dc) == 1) {
                    PTR(p, 0x1378) = SpawnParticleEffect(PTR(p, 0x3b4), p + 8, 0x250, 0, -1, (s32)(p + 0x13a8), NULL, 1, 1.0f);
                } else {
                    PTR(p, 0x1378) = SpawnParticleEffect(PTR(p, 0x3b4), p + 8, 0x251, 0, -1, (s32)(p + 0x13a8), NULL, 1, 1.0f);
                }
            } else {
                UpdateEmitterPosition(PTR(p, 0x1378), p + 8, 0, -1, 1);
            }
            killEmitter(p, 0x1374);
        } else {
            if (PTR(p, 0x1374) != NULL && oldDir != S32(p, 0x3dc)) {
                EmitterObj* e = (EmitterObj*)PTR(p, 0x1374);
                e->mF4 |= 1;
                e->m24 = 1;
                PTR(p, 0x1374) = NULL;
            }
            if (PTR(p, 0x1374) == NULL) {
                if (S32(p, 0x3dc) == 0 || S32(p, 0x3dc) == 1) {
                    PTR(p, 0x1374) = SpawnParticleEffect(PTR(p, 0x3b4), p + 8, 0x24e, 0, -1, (s32)(p + 0x1398), NULL, 1, 1.0f);
                } else {
                    PTR(p, 0x1374) = SpawnParticleEffect(PTR(p, 0x3b4), p + 8, 0x24f, 0, -1, (s32)(p + 0x1398), NULL, 1, 1.0f);
                }
            } else {
                UpdateEmitterPosition(PTR(p, 0x1374), p + 8, 0, -1, 1);
            }
            killEmitter(p, 0x1378);
        }
        U8(p, 0xbb9) = 1;
        setBox(p, 0xbc4, po_->pos.x - 20.0f, po_->pos.y - 20.0f, 20.0f + po_->pos.x, 20.0f + po_->pos.y);
        fn_802A20F0(lbl_8053AC98, p + 0x30c, S32(p, 0x4), PTR(p, 0x3b4), 0, 1);
    }
    fn_802685D4(p);
    if (U8(p, 0x3fd) == 1) {
        for (s32 i = 0; i < 8; i++) {
            JGeometry::TVec3<f32> v;
            Player_GetCollisionProbePosition(p, i, &v.x);
            v.sub(v, *(JGeometry::TVec3<f32>*)(p + 8));
            v.scale(2.0f, v);
            v.add(v, *(JGeometry::TVec3<f32>*)(p + 8));
            fn_802A20F0(lbl_8053AC98, &v, S32(p, 0x4), PTR(p, 0x3b4), 0, 1);
        }
        if (F32(p, 0x10) <= 0.0f && fn_8025196C(p, S32(p, 0x3dc))) {
            if (fn_8022AF5C()) {
                U8(p, 0x3fd) = 2;
                U8(p, 0x3fa) = 0;
                U8(p, 0x3fb) = 0;
                PlayPlayerSound(p, 0x20010);
                if (0.0f != F32(p, 0x348)) {
                    AreaManager_ShakeRoom(GetAreaManager(), S32(p, 0x3b4), 0, 4.0f, 0.0f);
                } else {
                    AreaManager_ShakeRoom(GetAreaManager(), S32(p, 0x3b4), 0, 0.0f, 4.0f);
                }
                switch (S32(p, 0x3dc)) {
                case 0:
                    ((JGeometry::TVec3<f32>*)(p + 0x344))->set(-2.5f, 0.0f, 2.0f);
                    break;
                case 1:
                    ((JGeometry::TVec3<f32>*)(p + 0x344))->set(2.5f, 0.0f, 2.0f);
                    break;
                case 2:
                    ((JGeometry::TVec3<f32>*)(p + 0x344))->set(0.0f, -2.5f, 2.0f);
                    break;
                case 3:
                    ((JGeometry::TVec3<f32>*)(p + 0x344))->set(0.0f, 2.5f, 2.0f);
                    break;
                }
            } else {
                s32 d = S32(p, 0x3dc);
                for (s32 i = 0; i < 4; i++) {
                    if (Player_IsInSameGroup(p, i)) {
                        switch (d) {
                        case 0: fn_80230BF4(i, 1); break;
                        case 1: fn_80230BF4(i, 0); break;
                        case 2: fn_80230BF4(i, 3); break;
                        case 3: fn_80230BF4(i, 2); break;
                        }
                    }
                }
            }
        }
    } else if (U8(p, 0x3fd) == 2) {
        F32(p, 0x34c) -= 0.25f;
        if (F32(p, 0x34c) < -4.0f) {
            F32(p, 0x34c) = -4.0f;
        }
        JMathInlineVEC::PSVECAdd((Vec*)(p + 8), (Vec*)(p + 0x344), (Vec*)(p + 8));
        if (F32(p, 0x10) < 0.0f && F32(p, 0x34c) < 0.0f) {
            F32(p, 0x344) = 0.0f;
            F32(p, 0x348) = 0.0f;
            F32(p, 0x34c) = 0.0f;
            F32(p, 0x10) = 0.0f;
        }
    }
    if (fn_8025F418(p)) {
        fn_80230C6C(S32(p, 0xd70));
    }
}
extern "C" {
u8 Tile_IsBlockedAt(const JGeometry::TVec3<f32>&, void*, s32);
f32 Player_GetStickXByIndex(s32);
extern const JGeometry::TVec3<f32> lbl_8046BBD8[];
}
inline bool wallAt(char* p, f32 x, f32 y) {
    void* obj = PTR(p, 0x3b4);
    return Tile_IsBlockedAt(JGeometry::TVec3<f32>(x, y, F32(p, 0x11bc)), obj, 1);
}
inline bool wallAtX(char* p, f32 x) {
    void* obj = PTR(p, 0x3b4);
    f32 z = F32(p, 0x11bc);
    f32 y = F32(p, 0x11b8);
    return Tile_IsBlockedAt(JGeometry::TVec3<f32>(x, y, z), obj, 1);
}
inline void addPos(char* p, const JGeometry::TVec3<f32>& a) {
    JGeometry::TVec3<f32> v;
    v.set(a);
    *(JGeometry::TVec3<f32>*)(p + 8) += v;
}
inline void moveToward(char* p) {
    JGeometry::TVec3<f32> t;
    Player_GetFormationTarget(p, &t);
    JGeometry::TVec3<f32>& pos = *(JGeometry::TVec3<f32>*)(p + 8);
    JGeometry::TVec3<f32> d = t - pos;
    d.z = 0.0f;
    if (PSVECMag((Vec*)&d) >= 6.0f) {
        d.normalize();
        d.scale(6.0f);
        pos += d;
    } else {
        pos.set(t);
    }
}
static inline void getDisplacement(JGeometry::TVec3<f32>& d, JGeometry::TVec3<f32>& t, JGeometry::TVec3<f32>& pos) {
    d = t - pos;
}

void fn_8027AAD0(char* p) {
    s32 a;
    Player_UpdateRepeatedSpin(p);
    Player_UpdateFacing(p);
    if (Player_GetFormation(p) == 3 && !fn_8023434C(S32(p, 0x4))) {
        if (Player_GetStickXByIndex(S32(p, 0x4)) > 0.0f) {
            if (!wallAt(p, 24.0f + F32(p, 0x11b4), F32(p, 0x11b8) - 24.0f) &&
                !wallAtX(p, 24.0f + F32(p, 0x11b4)) &&
                !wallAt(p, 24.0f + F32(p, 0x11b4), 24.0f + F32(p, 0x11b8))) {
                F32(p, 0x11b4) += 2.0f;
            }
        } else if (Player_GetStickXByIndex(S32(p, 0x4)) < 0.0f) {
            if (!wallAt(p, F32(p, 0x11b4) - 24.0f, F32(p, 0x11b8) - 24.0f) &&
                !wallAtX(p, F32(p, 0x11b4) - 24.0f) &&
                !wallAt(p, F32(p, 0x11b4) - 24.0f, 24.0f + F32(p, 0x11b8))) {
                F32(p, 0x11b4) -= 2.0f;
            }
        }
        if (Player_GetStickYByIndex(S32(p, 0x4)) < 0.0f) {
            if (!wallAt(p, 24.0f + F32(p, 0x11b4), 24.0f + F32(p, 0x11b8)) &&
                !wallAt(p, F32(p, 0x11b4), 24.0f + F32(p, 0x11b8)) &&
                !wallAt(p, F32(p, 0x11b4) - 24.0f, 24.0f + F32(p, 0x11b8))) {
                F32(p, 0x11b8) += 2.0f;
            }
        } else if (Player_GetStickYByIndex(S32(p, 0x4)) > 0.0f) {
            if (!wallAt(p, 24.0f + F32(p, 0x11b4), F32(p, 0x11b8) - 24.0f) &&
                !wallAt(p, F32(p, 0x11b4), F32(p, 0x11b8) - 24.0f) &&
                !wallAt(p, F32(p, 0x11b4) - 24.0f, F32(p, 0x11b8) - 24.0f)) {
                F32(p, 0x11b8) -= 2.0f;
            }
        }
        if (U8(p, 0x3fa) >= 11) {
            JGeometry::TVec3<f32> t;
            Player_GetFormationTarget(p, &t);
            JGeometry::TVec3<f32>& pos = *(JGeometry::TVec3<f32>*)(p + 8);
            JGeometry::TVec3<f32> d;
            getDisplacement(d, t, pos);
            d.z = 0.0f;
            if (PSVECMag((Vec*)&d) >= 6.0f) {
                d.normalize();
                d.scale(6.0f);
                pos += d;
            } else {
                pos.set(t);
            }
        }
    } else {
        addPos(p, lbl_8046BBD8[S32(p, 0x3e8)]);
    }
    fn_802A20F0(lbl_8053AC98, p + 0x30c, S32(p, 0x4), PTR(p, 0x3b4), 0, 1);
    fn_802A20F0(lbl_8053AC98, p + 0x30c, S32(p, 0x4), PTR(p, 0x3b4), 0, 1);
    fn_80268B3C(p);
    for (s32 i = 0; i < 8; i++) {
        JGeometry::TVec3<f32> v;
        Player_GetCollisionProbePosition(p, i, &v.x);
        v.sub(v, *(JGeometry::TVec3<f32>*)(p + 8));
        v.scale(2.0f, v);
        v.add(v, *(JGeometry::TVec3<f32>*)(p + 8));
        fn_802A20F0(lbl_8053AC98, &v, S32(p, 0x4), PTR(p, 0x3b4), 0, 1);
    }
    PlayPlayerSound(p, 0x20029);
    if (PTR(p, 0x12b8) != NULL) {
        a = fn_8024EE0C(p);
        UpdateEmitterPosition(PTR(p, 0x12b8), p + 8, fn_8024EE14(p), a - 1, 0);
    }
    if (PTR(p, 0x12bc) != NULL) {
        JGeometry::TVec3<f32> w(*(JGeometry::TVec3<f32>*)(p + 8));
        s16 ang = S16(p, 0x11c0);
        w.x += 20.0f * JMASCos(ang);
        w.y += 20.0f * JMASSin(ang);
        a = fn_8024EE0C(p);
        UpdateEmitterPosition(PTR(p, 0x12bc), &w, fn_8024EE14(p), a + 1, 0);
    }
    if (getMapCellType(p + 8, PTR(p, 0x3b4)) == 0x39) {
        if (PTR(p, 0x1378) == NULL) {
            PTR(p, 0x1378) = SpawnParticleEffect(PTR(p, 0x3b4), p + 8, 0x3d4, 0, -1, (s32)(p + 0x13a8), NULL, 1, 1.0f);
        } else {
            UpdateEmitterPosition(PTR(p, 0x1378), p + 8, 0, -1, 1);
        }
        killEmitter(p, 0x1374);
    } else {
        if (PTR(p, 0x1374) == NULL) {
            PTR(p, 0x1374) = SpawnParticleEffect(PTR(p, 0x3b4), p + 8, 0x3d3, 0, -1, (s32)(p + 0x1398), NULL, 1, 1.0f);
        } else {
            UpdateEmitterPosition(PTR(p, 0x1374), p + 8, 0, -1, 1);
        }
        killEmitter(p, 0x1378);
    }
}
void fn_8027CAA8(char* p) {
    U8(p, 0x458) = 0;
    U8(p, 0x436) = 1;
    char* base = (char*)PTR(p, 0x3b4);
    if (*(u8*)((s32)GetAreaManager() + 0x10000 + base + 0x31df) != 0) {
        F32(p, 0x348) = 0.0f;
    }
    S32(p, 0xbf4) = 8;
    PlayPlayerSound(p, 0x1000b);
}
void fn_8027CB24(char* p) {
    if (S32(p, 0x1244) != 0xf) {
        F32(p, 0x10) = 0.0f;
    }
    U8(p, 0x436) = 0;
}
void fn_8027CB44(char* p) {
    if (U8(p, 0x3fa) < 0xf) {
        U8(p, 0x3fa)++;
    } else {
        Player_RequestState(p, 0);
    }
    U8(p, 0x3fb) = 2;
    fn_802685D4(p);
}
void fn_8027CB9C(char* p) {
    U8(p, 0x458) = 0;
    U8(p, 0x436) = 1;
}
void fn_8027CBB0(char* p) {
    F32(p, 0x10) = 0.0f;
    U8(p, 0x460) = 0;
    U8(p, 0x436) = 0;
    stopEmitter(p, 0x1274);
    stopEmitter(p, 0x128c);
    s32 id = S32(p, 0x12c0);
    if (id >= 0) {
        char* a = (char*)ActorPool_GetByHandle(GetActorPool(), id);
        if (a != NULL) {
            U8(a, 0x11c) = 0;
        }
        S32(p, 0x12c0) = -1;
    }
}
}

extern "C" {
inline s32 comboFreeSlot(char* p) {
    PlayerCombo* c = (PlayerCombo*)p;
    for (int i = 0; i < 4; i++) {
        if (!(c->mTimerB[i] > 0)) {
            return i;
        }
    }
    return 4;
}
void fn_8027D320(char* p) {
    U8(p, 0x458) = 0;
    U8(p, 0x460) = 1;
    U8(p, 0x436) = 1;
    F32(p, 0x344) = 0.0f;
    F32(p, 0x348) = 0.0f;
    F32(p, 0x34c) = -4.0f;
    char* base = (char*)PTR(p, 0x3b4);
    if (*(u8*)((s32)GetAreaManager() + 0x10000 + base + 0x31df) != 0 && F32(p, 0x10) < 0.5f) {
        F32(p, 0x10) = 0.5f;
    }
    PlayPlayerSound(p, 0x10001);
    PlayPlayerSound(p, 0x20001);
    PlayPlayerSound(p, 0x2000e);
    PlayerOfs* po = (PlayerOfs*)p;
    const f32* o = lbl_8046BB48[S32(p, 0x3dc)];
    po->ofs.x = o[0];
    po->ofs.y = o[1];
    po->ofs.z = o[2];
    po->ofs += po->pos;
    if (PTR(p, 0x1274) == NULL) {
        PTR(p, 0x1274) = SpawnParticleEffect(PTR(p, 0x3b4), p + 0x12a4, 0xcb, 0, -1, 0, p + 0x1278, 1, 1.0f);
        if (PTR(p, 0x1274) != NULL) {
            ((EmitterObj*)PTR(p, 0x1274))->mF4 |= 0x40;
        }
    }
    if (PTR(p, 0x128c) == NULL) {
        PTR(p, 0x128c) = SpawnParticleEffect(PTR(p, 0x3b4), p + 0x12a4, 0xcc, 0, -1, 0, p + 0x1290, 1, 1.0f);
        if (PTR(p, 0x128c) != NULL) {
            ((EmitterObj*)PTR(p, 0x128c))->mF4 |= 0x40;
        }
    }
    S32(p, 0x12c0) = Actor_CreateByID(GetActorPool(), 'PEFF', PTR(p, 0x3b4), p + 0x12a4, (S32(p, 0x4) & 3) | 8, -1, -1);
}
void fn_8027D4F4(char* p) {
    if (comboFreeSlot(p) >= 4) {
        clearCombo(p);
    }
    if (S32(p, 0x45c) == 0 || S32(p, 0x45c) == 1 || S32(p, 0x45c) == 2) {
        S32(p, 0x11cc) = 0x14;
        S32(p, 0x11d0) = S32(p, 0x3dc);
        return;
    }
    S32(p, 0x11cc) = 0;
}

extern "C" int __float_epsilon[];
extern "C" const f32 lbl_80540298;
extern "C" const f32 lbl_805402B8;
extern "C" const f32 lbl_8054028C;
void fn_8027D5F0(char* p) {
    Player_TryStartAttack(p);
    fn_802756E4(p);
    fn_802A20F0(lbl_8053AC98, p + 0x30c, S32(p, 0x4), PTR(p, 0x3b4), 0, 1);
    fn_80268B3C(p);
    switch (S32(p, 0x45c)) {
    case 0:
        if (U8(p, 0x3fa) == 4) {
            s32 b38 = S32(p, 0xb38);
            s32 dir = S32(p, 0x3dc);
            if (b38 < 0) {
                JGeometry::TVec3<f32> w;
                if (!fn_80241284(p) || S32(p, 0x11ac) != 1) goto link0;
                if (fn_80241544(p) < 2) {
                    link0:
                    if (Player_IsLinked(p)) {
                        s32 m = fn_80237810(Player_GetLinkTargetIndex(p));
                        if (fn_80237774(Player_GetLinkTargetIndex(p)) >= m) goto create0;
                        break;
                    } else {
                        register s32 m = fn_802417CC(p);
                        if (fn_8024189C(p) < m) break;
                    }
                }
            create0:
                w.x = F32(p, 0x8);
                w.y = F32(p, 0xc);
                w.z = F32(p, 0x10);
                w.x += lbl_8046BD88[dir].x;
                w.y += lbl_8046BD88[dir].y;
                if (fn_80241284(p) && S32(p, 0x11ac) == 1) {
                    long no = S32(p, 0x4);
                    S32(p, 0xb38) = Actor_CreateByID(GetActorPool(), 'SWBM', PTR(p, 0x3b4), &w, ((dir & 3) << 4) | 0x100 | (no & 3), -1, no);
                } else {
                    register s32 no = S32(p, 0x4);
                    S32(p, 0xb38) = Actor_CreateByID(GetActorPool(), 'SWBM', PTR(p, 0x3b4), &w, ((dir & 3) << 4) | (no & 3), -1, no);
                }
            check0:
                if (S32(p, 0xb38) >= 0) {
                    S32(p, 0xb6c) = S32(p, 0x3b4);
                }
            }
        }
        break;
    case 1:
        if (U8(p, 0x3fa) == 4) {
            s32 b38 = S32(p, 0xb38);
            s32 dir = S32(p, 0x3dc);
            if (b38 < 0) {
                JGeometry::TVec3<f32> w;
                if (!fn_80241284(p) || S32(p, 0x11ac) != 1) goto link1;
                if (fn_80241544(p) < 2) {
                    link1:
                    if (Player_IsLinked(p)) {
                        s32 m = fn_80237810(Player_GetLinkTargetIndex(p));
                        if (fn_80237774(Player_GetLinkTargetIndex(p)) >= m) goto create1;
                        break;
                    } else {
                        register s32 m = fn_802417CC(p);
                        if (fn_8024189C(p) < m) break;
                    }
                }
            create1:
                w.x = F32(p, 0x8);
                w.y = F32(p, 0xc);
                w.z = F32(p, 0x10);
                w.x += lbl_8046BD88[dir].x;
                w.y += lbl_8046BD88[dir].y;
                if (fn_80241284(p) && S32(p, 0x11ac) == 1) {
                    long no = S32(p, 0x4);
                    S32(p, 0xb38) = Actor_CreateByID(GetActorPool(), 'SWBM', PTR(p, 0x3b4), &w, ((dir & 3) << 4) | 0x100 | (no & 3), -1, no);
                } else {
                    register s32 no = S32(p, 0x4);
                    S32(p, 0xb38) = Actor_CreateByID(GetActorPool(), 'SWBM', PTR(p, 0x3b4), &w, ((dir & 3) << 4) | (no & 3), -1, no);
                }
            check1:
                if (S32(p, 0xb38) >= 0) {
                    S32(p, 0xb6c) = S32(p, 0x3b4);
                }
            }
        }
        break;
    case 2:
        if (U8(p, 0x3fa) == 2) {
            s32 b38 = S32(p, 0xb38);
            s32 dir = S32(p, 0x3dc);
            if (b38 < 0) {
                JGeometry::TVec3<f32> w;
                if (!fn_80241284(p) || S32(p, 0x11ac) != 1) goto link2;
                if (fn_80241544(p) < 2) {
                    link2:
                    if (Player_IsLinked(p)) {
                        s32 m = fn_80237810(Player_GetLinkTargetIndex(p));
                        if (fn_80237774(Player_GetLinkTargetIndex(p)) >= m) goto create2;
                        break;
                    } else {
                        register s32 m = fn_802417CC(p);
                        if (fn_8024189C(p) < m) break;
                    }
                }
            create2:
                w.x = F32(p, 0x8);
                w.y = F32(p, 0xc);
                w.z = F32(p, 0x10);
                w.x += lbl_8046BD88[dir].x;
                w.y += lbl_8046BD88[dir].y;
                if (fn_80241284(p) && S32(p, 0x11ac) == 1) {
                    long no = S32(p, 0x4);
                    S32(p, 0xb38) = Actor_CreateByID(GetActorPool(), 'SWBM', PTR(p, 0x3b4), &w, ((dir & 3) << 4) | 0x100 | (no & 3), -1, no);
                } else {
                    register s32 no = S32(p, 0x4);
                    S32(p, 0xb38) = Actor_CreateByID(GetActorPool(), 'SWBM', PTR(p, 0x3b4), &w, ((dir & 3) << 4) | (no & 3), -1, no);
                }
            check2:
                if (S32(p, 0xb38) >= 0) {
                    S32(p, 0xb6c) = S32(p, 0x3b4);
                }
            }
        }
        break;
    case 3:
        if (U8(p, 0x3fa) == 4) {
            s32 b38 = S32(p, 0xb38);
            s32 dir = S32(p, 0x3dc);
            if (b38 < 0) {
                JGeometry::TVec3<f32> w;
                if (!fn_80241284(p) || S32(p, 0x11ac) != 1) goto link3;
                if (fn_80241544(p) < 2) {
                    link3:
                    if (Player_IsLinked(p)) {
                        s32 m = fn_80237810(Player_GetLinkTargetIndex(p));
                        if (fn_80237774(Player_GetLinkTargetIndex(p)) >= m) goto create3;
                        break;
                    } else {
                        register s32 m = fn_802417CC(p);
                        if (fn_8024189C(p) < m) break;
                    }
                }
            create3:
                w.x = F32(p, 0x8);
                w.y = F32(p, 0xc);
                w.z = F32(p, 0x10);
                w.x += lbl_8046BD88[dir].x;
                w.y += lbl_8046BD88[dir].y;
                if (fn_80241284(p) && S32(p, 0x11ac) == 1) {
                    long no = S32(p, 0x4);
                    S32(p, 0xb38) = Actor_CreateByID(GetActorPool(), 'SWBM', PTR(p, 0x3b4), &w, ((dir & 3) << 4) | 0x100 | (no & 3), -1, no);
                } else {
                    register s32 no = S32(p, 0x4);
                    S32(p, 0xb38) = Actor_CreateByID(GetActorPool(), 'SWBM', PTR(p, 0x3b4), &w, ((dir & 3) << 4) | (no & 3), -1, no);
                }
            check3:
                if (S32(p, 0xb38) >= 0) {
                    S32(p, 0xb6c) = S32(p, 0x3b4);
                }
            }
        }
        break;
    case 4: {
        JGeometry::TVec3<f32>& pos = *(JGeometry::TVec3<f32>*)(p + 0x8);
        JGeometry::TVec3<f32>& vel = *(JGeometry::TVec3<f32>*)(p + 0x344);
        if (!(JMathInlineVEC::PSVECSquareMag((const Vec*)&vel) <= lbl_80540298 * *(f32*)__float_epsilon)) {
            pos += vel;
            F32(p, 0x34c) -= lbl_805402B8;
            if (pos.z < 0.0f) {
                pos.z = 0.0f;
                s32 b38 = S32(p, 0xb38);
                s32 dir = S32(p, 0x3dc);
                if (b38 < 0) {
                    JGeometry::TVec3<f32> w;
                    if (!fn_80241284(p) || S32(p, 0x11ac) != 1) goto link4;
                    if (fn_80241544(p) < 2) {
                        link4:
                        if (Player_IsLinked(p)) {
                            s32 m = fn_80237810(Player_GetLinkTargetIndex(p));
                            if (fn_80237774(Player_GetLinkTargetIndex(p)) >= m) goto create4;
                            goto landed;
                        } else {
                            register s32 m = fn_802417CC(p);
                            if (fn_8024189C(p) < m) goto landed;
                        }
                    }
                create4:
                    w.x = F32(p, 0x8);
                    w.y = F32(p, 0xc);
                    w.z = F32(p, 0x10);
                    w.x += lbl_8046BD88[dir].x;
                    w.y += lbl_8046BD88[dir].y;
                    if (fn_80241284(p) && S32(p, 0x11ac) == 1) {
                        long no = S32(p, 0x4);
                        S32(p, 0xb38) = Actor_CreateByID(GetActorPool(), 'SWBM', PTR(p, 0x3b4), &w, ((dir & 3) << 4) | 0x100 | (no & 3), -1, no);
                    } else {
                        register s32 no = S32(p, 0x4);
                        S32(p, 0xb38) = Actor_CreateByID(GetActorPool(), 'SWBM', PTR(p, 0x3b4), &w, ((dir & 3) << 4) | (no & 3), -1, no);
                    }
                check4:
                    if (S32(p, 0xb38) >= 0) {
                        S32(p, 0xb6c) = S32(p, 0x3b4);
                    }
                }
            } else goto flags;
        } else goto flags;
    landed:
        f32 sx = F32(p, 0x344);
        f32 sy = F32(p, 0x348);
        F32(p, 0x368) = sx;
        F32(p, 0x36c) = sy;
        F32(p, 0x370) = lbl_8054028C;
        F32(p, 0x344) = lbl_8054028C;
        F32(p, 0x348) = lbl_8054028C;
        F32(p, 0x34c) = lbl_8054028C;
    flags:
        if (U8(p, 0x3fa) == 6) {
            U8(p, 0x458) = 1;
        } else if (U8(p, 0x3fa) == 0xf) {
            U8(p, 0x458) = 0;
        }
        break;
    }
    }
}

inline s32 comboDirCount2(char* p) {
    PlayerCombo* c = (PlayerCombo*)p;
    for (int i = 0; i < 4; i++) {
        if (!(c->mTimerB[i] > 0)) {
            return i;
        }
        bool any = 0;
        u8* d = c->mDir[i];
        for (int j = 0; j < 4; j++) {
            if (d[j] == 1) {
                any = 1;
            }
        }
        if (!any) {
            return i;
        }
    }
    return 4;
}
// Select the sword combo attack and set up the forward hop for its finisher.
void fn_8027DEA0(char* player) {
    bool comboComplete = 0;
    if (comboDirCount2(player) >= 3) {
        comboComplete = 1;
        clearCombo(player);
    } else {
        fn_80270088(player);
    }
    if (!(Player_GetFormation(player) == 3 && !fn_8023434C(S32(player, 0x4))) && (comboComplete == 1 || S32(player, 0x11c4) > 0)) {
        S32(player, 0x45c) = 4;
        Player_UpdateFacing(player);
        if (S32(player, 0x3dc) == 0) {
            ((JGeometry::TVec3<f32>*)(player + 0x344))->set(4.0f, 0.0f, 1.0f);
        } else if (S32(player, 0x3dc) == 1) {
            ((JGeometry::TVec3<f32>*)(player + 0x344))->set(-4.0f, 0.0f, 1.0f);
        } else if (S32(player, 0x3dc) == 2) {
            ((JGeometry::TVec3<f32>*)(player + 0x344))->set(0.0f, 4.0f, 1.0f);
        } else {
            ((JGeometry::TVec3<f32>*)(player + 0x344))->set(0.0f, -4.0f, 1.0f);
        }
        F32(player, 0x10) = 0.0f;
    } else if (!(Player_GetFormation(player) == 3 && !fn_8023434C(S32(player, 0x4))) && S32(player, 0x11cc) > 0 &&
               ((S32(player, 0x11d0) == 0 && fn_80247330(player) < 0.0f) || (S32(player, 0x11d0) == 1 && fn_80247330(player) > 0.0f) ||
                (S32(player, 0x11d0) == 2 && fn_8024712C(player) > 0.0f) || (S32(player, 0x11d0) == 3 && fn_8024712C(player) < 0.0f))) {
        S32(player, 0x45c) = 3;
    } else if (comboDirCount2(player) == 0) {
        if (comboFreeSlot(player) <= 2) {
            S32(player, 0x45c) = 2;
        } else if (comboFreeSlot(player) == 3) {
            S32(player, 0x45c) = 0;
        } else {
            S32(player, 0x45c) = 1;
        }
    } else {
        if (comboFreeSlot(player) <= 2) {
            S32(player, 0x45c) = 0;
        } else {
            S32(player, 0x45c) = 1;
        }
    }
    if (S32(player, 0x45c) == 4) {
        U8(player, 0x458) = 0;
        S32(player, 0xbf4) = 8;
        PlayPlayerSound(player, 0x1000b);
    } else {
        U8(player, 0x458) = 1;
        S32(player, 0xbf4) = 4;
        PlayPlayerSound(player, 0x10000);
    }
    PlayPlayerSound(player, 0x20000);
    S32(player, 0x3f0) = S32(player, 0x3dc);
}
}

#include "JSystem/JAudio/JASFakeMatchFSA.h"
