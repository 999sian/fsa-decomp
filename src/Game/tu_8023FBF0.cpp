// TU 0x8023FBF0-0x80255F4C: player object (0x1250-byte Link actor) accessors and helpers.
// Small bodies originally from EverydaySimpleDev/FSA-Decomp (CC0), commit 09725c3.
#include "Game/RegionalOffsets.h"
#include "types.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JGeometry/Box.h"
#include "Game/PlayerEffects.h"
#include "Game/PlayerWarp.h"
#include "Game/PlayerSwim.h"
#include "Game/PlayerFollow.h"
#include "Game/PlayerPush.h"
#include "Game/PlayerInput.h"
inline bool padActive6(char* p);
extern const f32 sPlayerZeroF;

#define U8(p, o) (*(u8*)((char*)(p) + (o)))
#define U16(p, o) (*(u16*)((char*)(p) + (o)))
#define S16(p, o) (*(s16*)((char*)(p) + (o)))
#define S32(p, o) (*(s32*)((char*)(p) + (o)))
#define F32(p, o) (*(f32*)((char*)(p) + (o)))
#define PTR(p, o) (*(void**)((char*)(p) + (o)))
#define V3(p, o) (*(JGeometry::TVec3<f32>*)((char*)(p) + (o)))
#define STATE_OR2(p, o, a, b)          \
    s32 s = S32(p, o);                 \
    BOOL r = 0;                        \
    if (s == (a) || s == (b)) r = 1;   \
    return r
// Linked-player forwarders: if linked to another player (0xd60 >= 0), ask the global table.
#define FWD(addr, callee, off)                     \
    s32 fn_##addr(char* p) {                       \
        s32 linked = S32(p, 0xd60);                \
        if (linked >= 0) {                         \
            return fn_##callee(linked);            \
        }                                          \
        return S32(p, off);                        \
    }

// Game code is built without auto-inlining; only explicit inlines expand.
#pragma auto_inline off

inline s32 getDA4(char* p) {
    s32 v = S32(p, 0xda4);
    if (v < 0) return -1;
    return v;
}

extern "C" f32 lbl_80540088;
extern "C" s32 GetPlayerRoom(s32);
extern "C" char* gGameContext;
extern "C" char lbl_804A6F38[];
extern "C" char lbl_8049F140[];
extern "C" char lbl_804A64A8[];
extern "C" void __dt__18JPAEmitterCallBackFv(void* this_, s16 flag);
extern "C" void __dt__19JPAParticleCallBackFv(void* this_, s16 flag);
extern "C" void fn_80241E64(void* p);
struct DtorObjA {
    virtual ~DtorObjA();
};
struct DtorObjB {
    u8 unk_0x0[8];
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual ~DtorObjB();
};
extern "C" void __dl__FPv(void* p);

struct GameRandom {
    u32 seed;
    f32 get_ufloat_1() {
        union { f32 f; u32 s; } out;
        seed = seed * 0x19660d + 0x3c6ef35f;
        out.s = (seed >> 9) | 0x3f800000;
        return out.f - 1.0f;
    }
};

inline f32 gameRnd() { return ((GameRandom*)(gGameContext + GAME_RNG_SEED))->get_ufloat_1(); }

inline s32 playerIdx(char* p) {
    s32 linked = S32(p, 0xd60);
    if (linked >= 0) {
        return linked;
    }
    return S32(p, 0x4);
}

extern "C" void fn_80270948(char*, const JGeometry::TVec3<f32>*);
extern "C" void Key_SetReturnPoint(void*, const JGeometry::TVec3<f32>*, s32);
extern "C" int gTransitionLeader;

typedef JGeometry::TVec3<f32> TrailPos;
struct PlayerTrail {
    u8 pad0[0x8];
    f32 x, y, z;
    u8 pad14[0x38 - 0x14];
    TrailPos pos[0x31];
    u8 onGround[0x31];
};

// Puts the current position at the head of the trail. Same body as fn_8024B9E8.
inline void pushTrail(PlayerTrail* t) {
    if (U8(t, 0x1216) != 0) {
        return;
    }
    for (int i = 0x30; i > 0; i--) {
        t->pos[i] = t->pos[i - 1];
        t->onGround[i] = t->onGround[i - 1];
    }
    t->pos[0] = *(JGeometry::TVec3<f32>*)&t->x;
    t->onGround[0] = U8(PTR(t, 0xbf0), 0xb4);
}

// The scene manager's per-room flags.
struct SceneRooms {
    u8 pad0[0x131df];
    u8 flags[4];
    u8 getFlag(s32 room) const { return flags[room]; }
};

extern "C" bool Player_CanRequestState(char*, s32);
extern "C" void* GetActorPool(void);
extern "C" void* ActorPool_GetByHandle(void*, s32);

inline char* getActor(s32 id) { return (char*)ActorPool_GetByHandle(GetActorPool(), id); }

inline bool changeState(char* p, s32 st, u8 flag) {
    if (!Player_CanRequestState(p, st)) {
        return false;
    }
    S32(p, 0x1244) = st;
    U8(p, 0x124c) = 1;
    if (flag) {
        U8(p, 0x124d) = 1;
    }
    if (S32(p, 0xd60) < 0 && U8(p, 0xcfe) == 1 && S32(p, 0x1244) != 0) {
        U8(p, 0xcfe) = 0;
    }
    return true;
}

extern "C" bool IsPlayerLinked(s32);
extern "C" s32 GetPlayerLinkTargetIndex(s32);
extern "C" f32 fn_80309FCC(void*, s32);
extern "C" f32 fn_80309F20(void*, s32);

inline s32 countSharing(const char* p) {
    s32 linked;
    s32 c;
    s32 i;
    s32 me;
    c = 0;
    me = S32(p, 0x4);
    for (i = 0; i < 4; i++) {
        if (i == me) {
            c++;
        } else if (IsPlayerLinked(i)) {
            if ((linked = S32(p, 0xd60)) >= 0) {
                if (linked == GetPlayerLinkTargetIndex(i)) {
                    c++;
                }
            } else {
                linked = S32(p, 0x4);
                if (linked == GetPlayerLinkTargetIndex(i)) {
                    c++;
                }
            }
        } else if (i == S32(p, 0xd60)) {
            c++;
        }
    }
    return c;
}

inline s32 countSharingH(const char* p) {
s32 c;
s32 i;
s32 linked;
c = 0;
    for (i = 0; i < 4; i++) {
        if (i == S32(p, 0x4)) {
            c++;
        } else if (IsPlayerLinked(i)) {
            if ((linked = S32(p, 0xd60)) >= 0) {
                if (linked == GetPlayerLinkTargetIndex(i)) {
                    c++;
                }
            } else {
                linked = S32(p, 0x4);
                if (linked == GetPlayerLinkTargetIndex(i)) {
                    c++;
                }
            }
        } else if (i == S32(p, 0xd60)) {
            c++;
        }
    }
    return c;
}

inline s32 countSharingT(const char* p) {
    s32 c;
    s32 i;
    s32 linked;
    c = 0;
    for (i = 0; i < 4; i++) {
        if (i == S32(p, 0x4)) {
            c++;
        } else if (IsPlayerLinked(i)) {
            if ((linked = S32(p, 0xd60)) >= 0) {
                if (linked == GetPlayerLinkTargetIndex(i)) {
                    c++;
                }
            } else {
                linked = S32(p, 0x4);
                if (linked == GetPlayerLinkTargetIndex(i)) {
                    c++;
                }
            }
        } else if (i == S32(p, 0xd60)) {
            c++;
        }
    }
    return c;
}

extern "C" char* GetAreaManager(void);
extern "C" s32 fn_80234004(s32);
extern "C" s32 GetPlayerFormation(s32);

// padActive() with the linked-player table walk expanded inline (no other helpers needed).
inline bool padCheck(char* p) {
    bool ok;
    s32 idx;
    s32 r;
    s32 cnt;
    s32 i;
    s32 c;
    s32 linked;
    if (U8(p, 0xc80) == 0) {
        ok = false;
    } else if (U8(p, 0xcee) != 0) {
        ok = false;
    } else if (U8(p, 0x1215) != 0) {
        ok = false;
    } else if (U8(p, 0xca0) == 0) {
        ok = false;
    } else if (U8(p, 0xce9) == 0) {
        ok = false;
    } else {
        ok = true;
    }
    if (!ok) {
        return false;
    }
    c = 0;
    for (i = c; i < 4; i++) {
        if (i == S32(p, 0x4)) {
            c++;
        } else if (IsPlayerLinked(i)) {
            if ((linked = S32(p, 0xd60)) >= 0) {
                if (linked == GetPlayerLinkTargetIndex(i)) {
                    c++;
                }
            } else {
                linked = S32(p, 0x4);
                if (linked == GetPlayerLinkTargetIndex(i)) {
                    c++;
                }
            }
        } else if (i == S32(p, 0xd60)) {
            c++;
        }
    }
    if (c < 2) {
        r = 5;
    } else if (S32(p, 0xd60) >= 0) {
        r = GetPlayerFormation(S32(p, 0xd60));
    } else {
        r = S32(p, 0x120c);
    }
    if (r == 4) {
        idx = S32(p, 0xd60) >= 0 ? fn_80234004(S32(p, 0xd60)) : S32(p, 0x1224);
        if (S32(p, 0xd60) < 0) {
            r = 0;
        } else {
            cnt = 0;
            for (i = 0; i < S32(p, 0x4); i++) {
                linked = S32(p, 0xd60);
                if (linked == GetPlayerLinkTargetIndex(i)) {
                    cnt++;
                }
            }
            r = cnt + 1;
        }
        if (idx != r) {
            return false;
        }
    }
    if (U8(p, 0x11ea) != 0) {
        ok = true;
    } else {
        ok = false;
    }
    return ok;
}

inline f32* roomOffset(s32 room) {
    char* r = GetAreaManager();
    return room < 8 ? (f32*)(r + 0xcc) : (f32*)(r + 0xdc);
}

inline void setOff(JGeometry::TVec3<f32>* v, const JGeometry::TVec3<f32>* src, f32 dx, f32 dy) {
    v->x = src->x;
    v->y = src->y;
    v->z = src->z;
    v->x += dx;
    v->y += dy;
}

inline bool isIdleState(char* p) {
    return S32(p, 0x1240) == 0x0 || S32(p, 0x1240) == 0x2 || S32(p, 0x1240) == 0x3 || S32(p, 0x1240) == 0x4 ||
           S32(p, 0x1240) == 0x8 || S32(p, 0x1240) == 0x4a || S32(p, 0x1240) == 0x4b;
}

inline bool isBusyState(char* p) {
    return S32(p, 0x1240) == 1 || (U16(p, 0x3c4) >= 0x1bf && U16(p, 0x3c4) < 0x1c6);
}

inline bool isShrinking(char* p) {
    bool r = false;
    if (S32(p, 0x1240) == 0x49 || S32(p, 0x1244) == 0x49) {
        r = true;
    }
    return r;
}

inline bool isBusy(char* p) {
    bool r = false;
    if (S32(p, 0x1240) == 0x4a || S32(p, 0x1240) == 0x4b) {
        r = true;
    }
    return r;
}

inline bool inOtherRoom(char* p) {
    bool r = false;
    if (U8(p, 0xce8) != 0 && S32(p, 0x3b4) != 8) {
        r = true;
    }
    return r;
}

struct PlayerSoundHandle {
    u8 _0[8];
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void play(u32*);
};

extern "C" void* GetParticleSystem(void);
extern "C" void forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(void*, void*);

// Deletes a particle emitter at once, with the particles it has out, and clears the pointer to it.
#define DELETE_EMITTER(emitter) \
    if ((emitter) != NULL) { \
        void* mgr = PTR((char*)GetParticleSystem(), 0xc); \
        forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(mgr, (emitter)); \
        (emitter) = NULL; \
    }
#define DELETE_JPA(p, off) DELETE_EMITTER(PTR(p, off))

extern "C" s32 GetPlayerFormation(s32);

inline s32 getMode(char* p) {
    if (countSharing(p) <= 1) {
        return 5;
    }
    s32 linked = S32(p, 0xd60);
    if (linked >= 0) {
        return GetPlayerFormation(linked);
    }
    return S32(p, 0x120c);
}
inline s32 countSharingD134(const char* p) {
    s32 linked;
    s32 c;
    s32 i;
    c = 0;
    for (i = 0; i < 4; i++) {
        if (i == S32(p, 0x4)) {
            c++;
        } else if (IsPlayerLinked(i)) {
            if ((linked = S32(p, 0xd60)) >= 0) {
                if (linked == GetPlayerLinkTargetIndex(i)) {
                    c++;
                }
            } else {
                linked = S32(p, 0x4);
                if (linked == GetPlayerLinkTargetIndex(i)) {
                    c++;
                }
            }
        } else if (i == S32(p, 0xd60)) {
            c++;
        }
    }
    return c;
}
inline bool isSpecialD134(char* p) {
    s32 state = S32(p,0x1240);
    bool result = false;
    if (state == 9 || state == 10) result = true;
    return result;
}

inline s32 getModeH(const char* p) {
    if (countSharingH(p) <= 1) {
        return 5;
    }
    s32 linked = S32(p, 0xd60);
    if (linked >= 0) {
        return GetPlayerFormation(linked);
    }
    return S32(p, 0x120c);
}

inline u8 btn(char* p, s32 i) { return (*(u8**)(p + 0xbf0))[i + 0x48]; }

extern "C" char* gHud;
extern "C" s32 fn_802373EC(s32);
extern "C" s32 fn_8023725C(s32);

inline BOOL setItem(char* p, s32 a, s32 b) {
    S32(p, 0xc10) = a;
    if (S32(p, 0xc10) == 0) {
        S32(p, 0xc14) = 0;
    } else if (S32(p, 0xc10) != 0) {
        if (b < 2 || S32(p, 0xc10) != 2) {
            S32(p, 0xc14) = b;
            U8(gHud, 0x255) |= (u8)(1 << S32(p, 0x4));
        }
    }
    if (S32(p, 0xc10) != 0) {
        U8(gHud, 0x255) |= (u8)(1 << S32(p, 0x4));
        if (U8(gGameContext, 0x7f) == 0 && S32(p, 0x464) < 0x3c) {
            S32(p, 0x464) = 0x3c;
        }
    }
    return 1;
}

inline s32 getItem(char* p) {
    s32 linked = S32(p, 0xd60);
    if (linked >= 0) {
        return fn_802373EC(linked);
    }
    return S32(p, 0xc10);
}

inline s32 getItemLevel(char* p) {
    s32 linked = S32(p, 0xd60);
    if (linked >= 0) {
        return fn_8023725C(linked);
    }
    if (S32(p, 0xc10) == 0) {
        return 0;
    }
    return S32(p, 0xc14);
}

inline void resetTrail(char* p) {
    PlayerTrail* t = (PlayerTrail*)p;
    for (int i = 0; i < 0x31; i++) {
        t->pos[i].x = t->x;
        t->pos[i].y = t->y;
        t->pos[i].z = t->z;
        if (t->z > sPlayerZeroF) {
            t->onGround[i] = 1;
        } else {
            t->onGround[i] = 0;
        }
    }
}

extern "C" {
extern char* gGameContext;
extern void* gSoundMgr;
bool fn_8022AF5C(void);
bool fn_8022ADFC(void);
void PlayTimedStateMusic(void);
bool IsPlayerCarrying(s32);
bool Player_IsBeingCarried(s32);
bool fn_80270C88(char*);
void Player_SetFormation(char*, s32, s32);
bool fn_80236890(void);
bool fn_802D7804(char*, s32, s32);
bool fn_8028FBA0(char*);
void fn_8028FC2C(char*);
f32* fn_80238430(s32);
bool fn_8026E5F8(char*, JGeometry::TVec2<f32>*);
void PlayMenuSound(void*, u32, s32);
s32 fn_8040305C(void*);
void* fn_804033D4(s32);
char* GetAreaManager(void);
s32 Actor_CreateByID(void* mgr, u32 id, void* owner, void* pos, u32 param, s32 a, s32 b);
void fn_8024D134(char*);
s32 GetPlayerFormation(s32);
bool fn_8025F500(char*);
void* GetActorPool(void);
s32 ActorPool_FindNextOfType(void*, u32, s32);
void fn_802C1778(void*);
void fn_802C1674(void*);
f32* GetPlayerPosition(s32);
void fn_802362C4(s32);
bool fn_80236B50(s32);
bool Player_CanRequestState(char*, s32);
void fn_80272160(char*, s32, void*, s32);
bool fn_80239D38(void);
bool IsPlayerLinked(s32);
bool fn_8022C1D8(s32);
void fn_80237524(s32);
bool fn_80270A8C(char*);
void fn_8024B2E0(char*);
void fn_8024E694(char*, s32, s32);
bool fn_8030381C(s32);
void fn_803037D4(s32, s32);
void fn_80458F04(void*, s32);
extern void* gGraphicsMgr;
void fn_8030AE84(void*, f32*);
u8 Camera_IsPointInsideInsetViewport(void*, const JGeometry::TVec3<f32>*);
extern f32 lbl_80540030;
extern const f32 lbl_80540094;
f32 fn_80309D90(void*, s32);
void ScreenEffects_Start(void*, s32, void*, s32);
void* SpawnParticleEffect(s32, void*, f32, s32, s32, s32, s32, s32, s32);
void PlayPlayerSound(char*, s32);
void fn_8043A170(s32, s32);
void fn_80270D08(char*);
void fn_80286688(char*);
void fn_80265E88(char*);
u8 fn_8022D930(s32);
u8 fn_8022D894(s32);
void fn_802490A8(char*);
void fn_8026FD14(char*);
// Once per frame: records the player's position in the follow trail when it has moved far enough
// (or is in the air), then applies this frame's pending displacements to the position.
void Player_UpdateTrailAndMove(char* player) {
    PlayerTrail* trail = (PlayerTrail*)player;
    s32 room;
    char* entry;
    u8 airborne;
    s32 i;
    airborne = 0;
    i = 0;
    entry = player;
    for (; i < 0x31; i++, entry += sizeof(TrailPos)) {
        room = S32(player, 0x3b4);
        SceneRooms* scene = (SceneRooms*)GetAreaManager();
        if (scene->getFlag(room) != 0) {
            // Height of trail entry i (pos[i].y) above ground, or two grounded entries in a row.
            if (F32(entry, 0x40) > sPlayerZeroF) { airborne = 1; break; }
            if (i == 0x30) {
                if (trail->onGround[i] == 1) { airborne = 1; break; }
            } else if (trail->onGround[i] == 1 && trail->onGround[i + 1] == 1) {
                airborne = 1; break;
            }
        } else if (F32(entry, 0x40) > sPlayerZeroF) { airborne = 1; break; }
    }
    if ((trail->pos[0] - V3(player, 8)).length() >= lbl_80540030 || airborne) {
        if (U8(player, 0xce8) == 0 && U8(player, 0x454) == 0 && S32(player, 0x11f4) == 0 &&
            U8(player, 0x435) == 0) {
            pushTrail(trail);
        }
    }
    V3(player, 0x20) = V3(player, 0x14);
    if (U8(player, 0x457) != 0) {
        // Warp requested: jump straight to the saved position and room.
        U8(player, 0x457) = 0;
        V3(player, 8) = V3(player, 0x14);
        S32(player, 0x3b4) = S32(player, 0x3b8);
    } else {
        V3(player, 8) += V3(player, 0x2dc);
        V3(player, 0x2dc).zero();
        V3(player, 0x14) = V3(player, 8);
        S32(player, 0x3b8) = S32(player, 0x3b4);
    }
    if (U8(player, 0xce8) == 0) V3(player, 8) += V3(player, 0x2d0);
    V3(player, 0x2d0).zero();
    V3(player, 8) += V3(player, 0x2e8);
    V3(player, 0x2e8).zero();
    S32(player, 0xda0) = S32(player, 0xd94);
    if (S32(player, 0x1170) > 0) S32(player, 0x1170)--;
    S32(player, 0x3e4) = S32(player, 0x3dc);
}
void fn_80285E58(char*);
void Player_UpdateMagnifyingLens(char*);
void fn_80276538(char*);
void fn_80276078(char*);
void fn_8030B774(s32);
void Player_UpdateSoundSources(char*);
void SoundSource_UpdatePositionAndTimers(void*);
s32 GbaView_IsRectVisible(void*, s32, f32*);
void fn_8030B084(void*, s32, JGeometry::TVec3<f32>);
s32 fn_8023697C(s32);
s32 GetPlayerLinkTargetIndex(s32);
void fn_8023619C(s32);
void fn_802702C4(char*);
extern void* gPadState;
u8 fn_8023BD70(s32);
s32 ResolveLinkedPlayerIndex(s32);
s32 fn_8027218C(char*);
u8 fn_80236D14(s32);
u8 fn_80236E3C(s32);
s32 fn_80237060(s32);
s32 fn_802375B0(s32);
s32 fn_80237810(s32);
s32 fn_802376D8(s32);
s32 fn_80234004(s32);
s32 fn_802373EC(s32);
s32 fn_80237774(s32);
s32 fn_80236100(s32);
s32 Players_GetForceGems(s32);
s32 fn_80237488(s32);
s32 fn_8023BEA8(s32);
s32 fn_8023C36C(s32);
u8 fn_8030B110(void*, s32, JGeometry::TVec3<f32>);
u8 isSamePlayerGroup(s32, s32);
s32 PlayerIndexToPadChannel(s32);
s32 Pad_IsGbaActive(void*, s32);
s32 fn_8030A3B0(void*, s32);
void SetField_0x98(void*, s32);
u8 fn_80243C64(char*);

inline bool actionReady(char* p) {
    bool ok;
    s32 target;
    s32 linked;
    s32 own;
    s32 i;
    s32 t;
    if (U8(p, 0xc80) == 0) {
        ok = false;
    } else if (U8(p, 0xcee) != 0) {
        ok = false;
    } else if (U8(p, 0x1215) != 0) {
        ok = false;
    } else if (U8(p, 0xca0) == 0) {
        ok = false;
    } else if (U8(p, 0xce9) == 0) {
        ok = false;
    } else {
        ok = true;
    }
    if (!ok) {
        return false;
    }
    if (countSharingH(p) <= 1) {
        t = 5;
    } else {
        if (S32(p, 0xd60) >= 0) {
            t = GetPlayerFormation(S32(p, 0xd60));
        } else {
            t = S32(p, 0x120c);
        }
    }
    if (t == 4) {
        target = S32(p, 0xd60) >= 0 ? fn_80234004(S32(p, 0xd60)) : S32(p, 0x1224);
        if (S32(p, 0xd60) < 0) {
            own = 0;
        } else {
            own = 0;
            for (i = 0; i < S32(p, 0x4); i++) {
                linked = S32(p, 0xd60);
                if (linked == GetPlayerLinkTargetIndex(i)) {
                    own++;
                }
            }
            own++;
        }
        if (target != own) {
            return false;
        }
    }
    if (U8(p, 0x11ea) == 0) {
        return false;
    }
    return true;
}
void* GetActorPool();
extern char* gHud;
extern f32 lbl_80540038;
extern f32 lbl_80540070;
extern f32 lbl_80540050;
extern f32 lbl_80540078;
BOOL fn_80225EF4(JGeometry::TVec3<f32>* pos, s32 room);
f32 Player_GetStickXByIndex(s32 index);
f32 Player_GetStickYByIndex(s32 index);
extern "C" u32 Map_GetTerrainAtPosition(JGeometry::TVec2<f32>*, s32);
s32 fn_8023725C(s32);
void fn_8023764C(s32, s32);
s32 fn_80230E1C(s32, u8);
u8 Player_HasCarryAttachment(char*);
u8 Player_IsCarrying(char*);
u8 fn_8024F63C(char*);
u8 Player_IsPushing(char*);
u8 Player_UpdatePlayerPush(char*);
u8 fn_80250FD4(char*);
u8 fn_802729F0(char*, s32);
u8 fn_8024FEBC(char*);
s32 fn_8024FF6C(char*);
u8 fn_8024FE78(char*);
u8 fn_8024FEFC(char*);
void* ActorPool_GetByHandle(void*, s32);
void fn_8026942C(void*, s32, void*);
s32 fn_8026947C(void*);

// ---- BODY ----
void fn_8023FBF0(char* p) {
    if (U8(p, 0x42c) != 0) {
        U8(p, 0x42d) = 1;
    }
}
u8 fn_8023FC08(char* p) { return U8(p, 0x42c); }
void fn_8023FC10(char* p, s32 v) {
    if (S32(p, 0xca8) < v) {
        S32(p, 0xca8) = v;
    }
}
void* fn_8023FC24(char* p) { return PTR(p, 0xbec); }
s32 fn_8023FC2C(char* p) {
    if (U8(p, 0xd2d) == 1) {
        return 0;
    }
    if (U8(p, 0x498) == 0) {
        return 0;
    }
    return S32(p, 0x494);
}

inline s32 linkIdx(char* p) { return S32(p, 0xd60) >= 0 ? fn_80234004(S32(p, 0xd60)) : S32(p, 0x1224); }
inline s32 linkRank(char* p) {
    s32 c;
    s32 n;
    s32 linked = S32(p, 0xd60);
    if (linked < 0) {
        return 0;
    }
    c = 0;
    n = S32(p, 0x4);
    for (int i = 0; i < n; i++) {
        if (linked == GetPlayerLinkTargetIndex(i)) {
            c++;
        }
    }
    return c + 1;
}
inline s32 linkOrder(const char* p) {
    s32 linked = S32(p, 0xd60);
    if (linked >= 0) return fn_80234004(linked);
    return S32(p, 0x1224);
}
inline bool isRoomReady(s32 room) {
    bool r = true;
    if (room != 8 && !fn_802D7804(GetAreaManager(), room, 1)) {
        r = false;
    }
    return r;
}
inline bool isOtherRoomGone(char* p) {
    bool r = false;
    if (inOtherRoom(p) && !fn_802D7804(GetAreaManager(), S32(p, 0x3b4), 1)) {
        r = true;
    }
    return r;
}
inline bool canLeaveOtherRoom(char* p) {
    bool r = false;
    if (isOtherRoomGone(p) && isRoomReady(S32(p, 0xce4))) {
        r = true;
    }
    return r;
}
inline bool isLeavingRoom(char* p) {
    bool r = true;
    if (!isShrinking(p) && !canLeaveOtherRoom(p)) {
        r = false;
    }
    return r;
}
inline BOOL linkRankOwner(char* p) {
    s32 r;
    s32 c;
    s32 i;
    s32 v = linkOrder(p);
    s32 linked = S32(p, 0xd60);
    if (linked < 0) {
        r = 0;
    } else {
        c = 0;
        s32 n = S32(p, 0x4);
        for (i = 0; i < n; i++) {
            if (linked == GetPlayerLinkTargetIndex(i)) {
                c++;
            }
        }
        r = c + 1;
    }
    return v != r;
}
inline s32 linkRankConst(const s32* p) {
    if (p[0xd60 / 4] < 0) {
        return 0;
    }
    s32 c = 0;
    for (s32 i = 0; i < p[1]; i++) {
        if (p[0xd60 / 4] == GetPlayerLinkTargetIndex(i)) {
            c++;
        }
    }
    return c + 1;
}
inline void countIfLinkedConst(const s32* p, s32 i, s32& c) {
    s32 linked = p[0xd60 / 4];
    if (linked >= 0) {
        if (linked == GetPlayerLinkTargetIndex(i)) {
            c++;
        }
    } else {
        linked = p[1];
        if (linked == GetPlayerLinkTargetIndex(i)) {
            c++;
        }
    }
}
inline s32 countSharingConst(const s32* p) {
    s32 c;
    s32 i;
    c = 0;
    for (i = 0; i < 4; i++) {
        if (i == p[1]) {
            c++;
        } else if (IsPlayerLinked(i)) {
            countIfLinkedConst(p, i, c);
        } else if (i == p[0xd60 / 4]) {
            c++;
        }
    }
    return c;
}
inline s32 getModeConst(const s32* p) {
    if (countSharingConst(p) <= 1) {
        return 5;
    }
    return p[0xd60 / 4] >= 0 ? GetPlayerFormation(p[0xd60 / 4]) : p[0x120c / 4];
}
inline s32 linkIdxConst(const s32* p) {
    return p[0xd60 / 4] >= 0 ? fn_80234004(p[0xd60 / 4]) : p[0x1224 / 4];
}
inline BOOL isLinkOwnerConst(const s32* p) {
    u8 bit = 1 << p[1];
    if (!(U8(gGameContext, 0x82) & bit) && p[0xd60 / 4] < 0) {
        return 1;
    }
    if (getModeConst(p) == 4) {
        return linkIdxConst(p) != linkRankConst(p);
    }
    return ((u32)p[0xd60 / 4] >> 31) ^ 1;
}
inline s32 linkRankInto(const char* p, s32& linked, s32& n) {
    linked = S32(p, 0xd60);
    if (linked < 0) {
        return 0;
    }
    s32 c = 0;
    n = S32(p, 0x4);
    for (s32 i = 0; i < n; i++) {
        if (linked == GetPlayerLinkTargetIndex(i)) {
            c++;
        }
    }
    return c + 1;
}
inline void countIfLinked(const char* p, s32 i, s32& c) {
    s32 linked = S32(p, 0xd60);
    if (linked >= 0) {
        if (linked == GetPlayerLinkTargetIndex(i)) c++;
    } else {
        linked = S32(p, 4);
        if (linked == GetPlayerLinkTargetIndex(i)) c++;
    }
}
inline s32 countSharingCached(const char* p) {
    s32 me;
    s32 i;
    s32 c;
    c = 0;
    me = S32(p, 4);
    for (i = 0; i < 4; i++) {
        if (i == me) c++;
        else if (IsPlayerLinked(i)) countIfLinked(p, i, c);
        else if (i == S32(p, 0xd60)) c++;
    }
    return c;
}
inline s32 getModeCached(const char* p) {
    if (countSharingCached(p) <= 1) return 5;
    s32 linked = S32(p, 0xd60);
    if (linked >= 0) return GetPlayerFormation(linked);
    return S32(p, 0x120c);
}
inline s32 countSharingOwnerCached(const char* p) {
    s32 linked;
    s32 me;
    s32 c;
    s32 i;
    c = 0;
    me = S32(p, 4);
    for (i = 0; i < 4; i++) {
        if (i == me) c++;
        else if (IsPlayerLinked(i)) {
            linked = S32(p, 0xd60);
            if (linked >= 0) {
                if (linked == GetPlayerLinkTargetIndex(i)) c++;
            } else {
                linked = S32(p, 4);
                if (linked == GetPlayerLinkTargetIndex(i)) c++;
            }
        } else if (i == S32(p, 0xd60)) c++;
    }
    return c;
}
inline s32 getModeOwnerCached(const char* p) {
    if (countSharingOwnerCached(p) <= 1) return 5;
    s32 linked = S32(p, 0xd60);
    if (linked >= 0) return GetPlayerFormation(linked);
    return S32(p, 0x120c);
}
inline BOOL isLinkOwnerCached(char* p) {
    u8 bit = 1 << S32(p, 4);
    if (!(U8(gGameContext, 0x82) & bit) && S32(p, 0xd60) < 0) return 1;
    if (getModeOwnerCached(p) == 4) {
        return linkRankOwner(p);
    }
    return ((u32)S32(p, 0xd60) >> 31) ^ 1;
}

inline s32 countSharingInto(const char* p, s32& linked, s32& me) {
    s32 c;
    s32 i;
    c = 0;
    me = S32(p, 4);
    for (i = 0; i < 4; i++) {
        if (i == me) c++;
        else if (IsPlayerLinked(i)) {
            linked = S32(p, 0xd60);
            if (linked >= 0) {
                if (linked == GetPlayerLinkTargetIndex(i)) c++;
            } else {
                linked = S32(p, 4);
                if (linked == GetPlayerLinkTargetIndex(i)) c++;
            }
        } else if (i == S32(p, 0xd60)) c++;
    }
    return c;
}
inline s32 getModeInto(const char* p, s32& linked, s32& me) {
    if (countSharingInto(p, linked, me) <= 1) return 5;
    s32 target = S32(p, 0xd60);
    if (target >= 0) return GetPlayerFormation(target);
    return S32(p, 0x120c);
}
inline BOOL isLinkOwnerOrdered(char* p) {
    s32 n;
    s32 linked;
    s32 order;
    u8 bit = 1 << S32(p, 4);
    if (!(U8(gGameContext, 0x82) & bit) && S32(p, 0xd60) < 0) return 1;
    if (getModeInto(p, linked, order) == 4) {
        order = linkOrder(p);
        return order != linkRankInto(p, linked, n);
    }
    return ((u32)S32(p, 0xd60) >> 31) ^ 1;
}

inline BOOL isLinkOwnerCached(char*);
inline s32 getModeCached(const char*);
inline s32 getModeConst(const s32* p);
inline BOOL isLinkOwnerConst(const s32* p);
// Alpha the player is drawn with: 0 when not shown; halved in linked mode (4) when isLinkOwnerConst holds.
extern "C" u8 Player_GetDrawAlpha(const s32* player) {
    bool visible;
    if (U8(player, 0xc80) == 0) visible = false;
    else if (U8(player, 0xcee) != 0) visible = false;
    else if (U8(player, 0x1215) != 0) visible = false;
    else if (U8(player, 0xca0) == 0) visible = false; // alpha
    else if (U8(player, 0xce9) == 0) visible = false;
    else visible = true;
    if (visible) {
        if (getModeConst(player) == 4 && (u8)isLinkOwnerConst(player) && U8(player, 0xcfe) == 0 && U8(player, 0x454) == 0) {
            return (u32)U8(player, 0xca0) >> 1;
        }
        return U8(player, 0xca0);
    }
    return 0;
}

u8 fn_8023FF50(char* p) {
    s32 linked = S32(p, 0xd60);
    if (linked >= 0) {
        return fn_8023BD70(linked);
    }
    return U8(p, 0x1202);
}
u8 fn_8023FF88(char* p) { return U8(p, 0x1200); }
void fn_8023FF90(char* p, const f32* v) {
    F32(p, 0xc90) = v[0];
    F32(p, 0xc94) = v[1];
    F32(p, 0xc98) = v[2];
}
BOOL fn_8023FFAC(char* p) { return F32(p, 0xc8c) < 1.0f; }
inline s32 countSharing2(char* p) {
    s32 c = 0;
    s32 i = c;
    s32 me;
    s32 linked;
    for (i = 0; i < 4; i++) {
        if (i == S32(p, 0x4)) {
            c++;
        } else if (IsPlayerLinked(i)) {
            linked = S32(p, 0xd60);
            if (linked >= 0) {
                if (linked == GetPlayerLinkTargetIndex(i)) {
                    c++;
                }
            } else {
                me = S32(p, 0x4);
                if (me == GetPlayerLinkTargetIndex(i)) {
                    c++;
                }
            }
        } else if (i == S32(p, 0xd60)) {
            c++;
        }
    }
    return c;
}
inline BOOL playerSelected(char* p) {
    u8 bit = 1 << S32(p, 4);
    return ((u32)U8(gGameContext, 0x82) & bit) != 0;
}

inline s32 countSharing3(char* p) {
    s32 me;
    s32 linked;
    s32 c;
    s32 i;
    c = 0;
    for (i = 0; i < 4; i++) {
        if (i == S32(p, 0x4)) {
            c++;
        } else if (IsPlayerLinked(i)) {
            if ((linked = S32(p, 0xd60)) >= 0) {
                if (linked == GetPlayerLinkTargetIndex(i)) {
                    c++;
                }
            } else {
                me = S32(p, 0x4);
                if (me == GetPlayerLinkTargetIndex(i)) {
                    c++;
                }
            }
        } else if (i == S32(p, 0xd60)) {
            c++;
        }
    }
    return c;
}
inline s32 getMode3(char* p) {
    if (countSharing3(p) <= 1) {
        return 5;
    }
    s32 linked = S32(p, 0xd60);
    if (linked >= 0) {
        return GetPlayerFormation(linked);
    }
    return S32(p, 0x120c);
}
inline s32 getMode2(char* p) {
    if (countSharing2(p) <= 1) {
        return 5;
    }
    s32 linked = S32(p, 0xd60);
    if (linked >= 0) {
        return GetPlayerFormation(linked);
    }
    return S32(p, 0x120c);
}
inline s32 linkRank2(char* p) {
    s32 l;
    s32 c;
    s32 i;
    if (S32(p, 0xd60) < 0) {
        return 0;
    }
    c = 0;
    for (i = 0; i < S32(p, 0x4); i++) {
        l = S32(p, 0xd60);
        if (l == GetPlayerLinkTargetIndex(i)) {
            c++;
        }
    }
    return c + 1;
}

inline BOOL isLinkOwner(char* p) {
    u8 bit = 1 << S32(p, 0x4);
    if (!(U8(gGameContext, 0x82) & bit) && S32(p, 0xd60) < 0) {
        return 1;
    }
    if (getMode2(p) == 4) {
        s32 v = linkIdx(p);
        return v != linkRank2(p);
    }
    return ((u32)S32(p, 0xd60) >> 31) ^ 1;
}
inline s32 countSharingLO(char* p, s32& me) {
    s32 c = 0;
    for (s32 i = 0; i < 4; i++) {
        if (i == S32(p, 0x4)) {
            c++;
        } else if (IsPlayerLinked(i)) {
            s32 linked = S32(p, 0xd60);
            if (linked >= 0) {
                if (linked == GetPlayerLinkTargetIndex(i)) {
                    c++;
                }
            } else {
                me = S32(p, 0x4);
                if (me == GetPlayerLinkTargetIndex(i)) {
                    c++;
                }
            }
        } else if (i == S32(p, 0xd60)) {
            c++;
        }
    }
    return c;
}
inline s32 getModeLO(char* p, s32& me) {
    if (countSharingLO(p, me) <= 1) {
        return 5;
    }
    s32 linked = S32(p, 0xd60);
    if (linked >= 0) {
        return GetPlayerFormation(linked);
    }
    return S32(p, 0x120c);
}
inline BOOL isLinkOwner3(char* p) {
    s32 me;
    u8 bit = 1 << S32(p, 0x4);
    if (!(U8(gGameContext, 0x82) & bit) && S32(p, 0xd60) < 0) {
        return 1;
    }
    if (getModeLO(p, me) == 4) {
        s32 v = linkIdx(p);
        return v != linkRank2(p);
    }
    return ((u32)S32(p, 0xd60) >> 31) ^ 1;
}
inline BOOL isLinkOwnerTransition(char* p) {
    s32 me;
    u8 bit = 1 << S32(p, 4);
    if (!(U8(gGameContext, 0x82) & bit) && S32(p, 0xd60) < 0) return 1;
    if (getModeLO(p, me) == 4) {
        s32 v = linkIdx(p);
        return v != linkRank2(p);
    }
    return ((u32)S32(p, 0xd60) >> 31) ^ 1;
}
// Starts an animation; a linked player out of turn gets the waiting one instead.
inline void startAnim(char* p, s32 anim, u8 flag) {
    s32 me;
    if (anim == 0xe8 && getModeLO(p, me) == 4) {
        s32 v = linkIdx(p);
        if (v != linkRank2(p)) {
            S16(p, 0x450) = 0x1c5;
            goto done;
        }
    }
    if (anim >= 0) {
        S16(p, 0x450) = anim;
    }
done:
    U8(p, 0xca2) = flag;
    U8(p, 0x456) = 1;
}
s32 fn_80236630(s32);
s32 fn_802366CC(s32);
s32 fn_80236768(s32);
s32 fn_8023FFC4(char* p) {
    if ((u8)isLinkOwner3(p)) {
        return fn_80236630(ResolveLinkedPlayerIndex(S32(p, 0x4)));
    }
    if (U8(p, 0xbe8)) {
        return S32(p, 0xbe4);
    }
    return 0;
}
s32 fn_8024018C(char* p) {
    if ((u8)isLinkOwner3(p)) {
        return fn_802366CC(ResolveLinkedPlayerIndex(S32(p, 0x4)));
    }
    if (U8(p, 0x42c)) {
        return S32(p, 0xbe0);
    }
    return 0;
}
s32 fn_80240354(char* p) {
    if ((u8)isLinkOwner3(p)) {
        return fn_80236768(ResolveLinkedPlayerIndex(S32(p, 0x4)));
    }
    if (U8(p, 0xbdc)) {
        return S32(p, 0xbd8);
    }
    return 0;
}
inline s32 cnt2(char* p) {
    s32 linked;
    s32 c;
    s32 i;
    c = 0;
    for (i = 0; i < 4; i++) {
        if (i == S32(p, 0x4)) {
            c++;
        } else if (IsPlayerLinked(i)) {
            if ((linked = S32(p, 0xd60)) >= 0) {
                if (linked == GetPlayerLinkTargetIndex(i)) {
                    c++;
                }
            } else {
                linked = S32(p, 0x4);
                if (linked == GetPlayerLinkTargetIndex(i)) {
                    c++;
                }
            }
        } else if (i == S32(p, 0xd60)) {
            c++;
        }
    }
    return c;
}
void fn_8024051C(char* p) {
    s32 mode;
    if (cnt2(p) <= 1) {
        mode = 5;
    } else if (S32(p, 0xd60) >= 0) {
        mode = GetPlayerFormation(S32(p, 0xd60));
    } else {
        mode = S32(p, 0x120c);
    }
    if (mode != 4 && U8(p, 0x1215) == 0) {
        U8(p, 0x43e) = 1;
    }
}
s32 fn_80240628(char* p) {
    s32 linked = S32(p, 0xd60);
    if (linked >= 0) {
        return linked;
    }
    return S32(p, 0x4);
}
u32 Player_GetLinkTargetIndex(char* p) { return S32(p, 0xd60); }
s32 fn_8024064C(const char* p) { return ResolveLinkedPlayerIndex(*(const s32*)(p + 4)); }
BOOL Player_ShouldResolveLink(const s32* p) {
    u8 bit = 1 << p[1];
    if (!(U8(gGameContext, 0x82) & bit) && p[0xd60 / 4] < 0) return 1;
    if (getModeConst(p) == 4) {
        return linkIdxConst(p) != linkRankConst(p);
    }
    return ((u32)p[0xd60 / 4] >> 31) ^ 1;
}
BOOL Player_IsLinked(char* p) { return ((u32)S32(p, 0xd60) >> 31) ^ 1; }
BOOL fn_80240818(char* p) {
    BOOL r = 0;
    if (S32(p, 0x1240) == 0x49 || S32(p, 0x1244) == 0x49) {
        r = 1;
    }
    return r;
}
s32 ClaimField_0x11f4(char* p, s32 val) {
    if (S32(p, 0x11f4) <= 0) {
        S32(p, 0x11f4) = val;
        return 1;
    } else {
        return 0;
    }
}
u8 GetField_0x436(char* p) { return U8(p, 0x436); }
void* GetPtrField_0x4(char* p) { return PTR(p, 0x4); }
u8 GetField_0xcfe(char* p) { return U8(p, 0xcfe); }
void IncrementField_0x1224(char* p) { S32(p, 0x1224) += 1; }
FWD(80240888, 80234004, 0x1224)
u8 fn_802408C0(char* p) { return U8(p, 0x1217); }
void fn_802408C8(char* p, s32 a, const JGeometry::TVec3<f32>& v) {
    if (S32(p, 0xd60) >= 0) {
        return;
    }
    if (fn_8030B110(PTR(p, 0xbec), a, v) && !fn_80270A8C(p) && U8(p, 0xce8) == 0) {
        Player_SetFormation(p, 5, 0);
        if (getMode3(p) == 5) {
            PlayerTrail* t = (PlayerTrail*)p;
            for (int i = 0; i < 0x31; i++) {
                t->pos[i].x = v.x;
                t->pos[i].y = v.y;
                t->pos[i].z = v.z;
                t->pos[i].z = 0.0f;
                t->onGround[i] = 0;
            }
            U8(p, 0x1216) = 1;
        }
    }
}
u8 fn_80233EDC(s32);
#pragma opt_lifetimes off
bool fn_80240B84(const s32* p) {
    if ((u8)isLinkOwnerConst(p)) {
        return ((bool (*)(s32))fn_80233EDC)(ResolveLinkedPlayerIndex(p[1]));
    }
    bool r = false;
    if (p[0x1240 / 4] == 0x1b || p[0x1244 / 4] == 0x1b) {
        r = true;
    }
    return r;
}
#pragma opt_lifetimes on
u8 fn_80240AD4(char* p) {
    if (U8(p, 0xce8) != 0) {
        return 0;
    }
    return U8(p, 0x1216);
}
u8 fn_80240AF0(char* p) { return U8(p, 0x1215); }
u8 fn_80240AF8(char* p) { return U8(p, 0x1214); }
BOOL fn_80240B00(char* p) { STATE_OR2(p, 0x1240, 0xf, 0x10); }
BOOL fn_80240B20(char* p) { return S32(p, 0x1240) == 0x11 ? 1 : 0; }
BOOL fn_80240B34(char* p) {
    BOOL r = 0;
    if (S32(p, 0x1240) == 0x51 && S32(p, 0x46c) >= 0xd2) {
        r = 1;
    }
    return r;
}
BOOL fn_80240B5C(char* p) { return S32(p, 0x1240) == 0x51 ? 1 : 0; }
BOOL fn_80240B70(char* p) { return S32(p, 0x1240) == 0x50 ? 1 : 0; }
BOOL fn_80240D50(char* p) { return S32(p, 0x1240) == 0x4f ? 1 : 0; }
BOOL fn_80240D64(char* p) {
    BOOL r = 0;
    if (S32(p, 0x1240) == 0x4c || S32(p, 0x1240) == 0x4d || S32(p, 0x1240) == 0x4e) r = 1;
    return r;
}
BOOL fn_80240D8C(char* p) { STATE_OR2(p, 0x1244, 0x38, 0x13); }
BOOL fn_80240DAC(char* p) { STATE_OR2(p, 0x1240, 0x38, 0x13); }
#pragma exceptions off
bool fn_80240DCC(char* __restrict self) {
    return isLeavingRoom(self);
}
#pragma exceptions reset
BOOL fn_80240ED4(char* p) { STATE_OR2(p, 0x1240, 0x1e, 0x32); }
BOOL fn_80240EF4(char* p) { STATE_OR2(p, 0x1240, 0x42, 0x43); }
BOOL fn_80240F14(char* p) { return S32(p, 0x1240) == 0x41 ? 1 : 0; }

s32 Player_IsInState39ByIndex(s32);
s32 Player_IsInState39(const s32* player) {
    // In mode 5, link owners report the linked player's state.
    if (getModeConst(player) == 5 && (u8)isLinkOwnerConst(player)) {
        return Player_IsInState39ByIndex(ResolveLinkedPlayerIndex(player[1]));
    }
    return player[0x1240 / 4] == 0x39 ? 1 : 0;
}

BOOL fn_8024119C(char* p) {
    BOOL r = 0;
    if (S32(p, 0x1240) == 0xc && S32(p, 0x11e4) != 0xc) {
        r = 1;
    }
    return r;
}
BOOL fn_802411C4(char* p) { return S32(p, 0x1240) == 0xc ? 1 : 0; }
BOOL fn_802411D8(char* p) { return S32(p, 0x1240) == 0xa ? 1 : 0; }
BOOL fn_802411EC(char* p) { return S32(p, 0x1240) == 0x1 ? 1 : 0; }
BOOL fn_80241200(char* p) {
    BOOL r = 0;
    if (S32(p, 0x1240) == 1 || (U16(p, 0x3c4) >= 0x1bf && U16(p, 0x3c4) < 0x1c6)) {
        r = 1;
    }
    return r;
}
BOOL fn_80241230(char* p) {
    BOOL r = 0;
    if (S32(p, 0x1240) == 0xb || S32(p, 0x1244) == 0xb) {
        r = 1;
    }
    return r;
}
BOOL fn_80241258(char* p) { return fn_8027218C(p) == 4 ? 1 : 0; }
BOOL fn_80241284(char* p) { STATE_OR2(p, 0x1240, 0x9, 0xa); }
BOOL fn_802412A4(char* p) { STATE_OR2(p, 0x1240, 0x4a, 0x4b); }
u8 Player_GetField_0x458(char* p) { return U8(p, 0x458); }
u8 fn_802412CC(char* p) { return U8(p, 0x460); }
void fn_802412D4(char* p) { U8(p, 0xcaf) = 1; }
bool fn_802412E0(char* p) {
    return S32(p, 0x1240) == 0xd || S32(p, 0x1240) == 0xe || S32(p, 0x1240) == 0x11 || S32(p, 0x1240) == 0x12 || S32(p, 0x1240) == 0x1a || S32(p, 0x1240) == 0x3c || S32(p, 0x1240) == 0x3b || S32(p, 0x1240) == 0x3a || S32(p, 0x1240) == 0x47;
}
bool fn_80241338(char* p) {
    return S32(p, 0x1240) == 0x4 || S32(p, 0x1240) == 0x8 || S32(p, 0x1240) == 0x39 || S32(p, 0x1240) == 0x44 || S32(p, 0x1240) == 0x45 || S32(p, 0x1240) == 0x3d || S32(p, 0x1240) == 0x37;
}
bool fn_80241380(char* p) {
    return S32(p, 0x1240) == 0x0 || S32(p, 0x1240) == 0x2 || S32(p, 0x1240) == 0x3 || S32(p, 0x1240) == 0x4 || S32(p, 0x1240) == 0x8 || S32(p, 0x1240) == 0x4a || S32(p, 0x1240) == 0x4b;
}
BOOL fn_802413C8(char* p) { STATE_OR2(p, 0x1240, 0x8, 0x37); }
u8 Player_GetField_0x454(char* p) { return U8(p, 0x454); }
BOOL fn_802413F0(char* p) {
    if (U8(p, 0xc80) == 0) return 0;
    if (U8(p, 0xcee) != 0) return 0;
    if (U8(p, 0x1215) != 0) return 0;
    if (U8(p, 0xca0) == 0) return 0;
    return U8(p, 0xce9) != 0;
}
void fn_80241454(char* p, u8 v) { U8(p, 0xc80) = v; }
char* fn_8024145C(char* p) {
    if (U8(p, 0xd64) == 1) {
        return p + 0x2f4;
    }
    return p + 0x8;
}
BOOL fn_80241478(char* p) { return S32(p, 0x1240) == 0xe ? 1 : 0; }
void fn_8024148C(char* p) { U8(p, 0xb7b) = 1; }
u8 fn_80241498(char* p) {
    s32 linked = S32(p, 0xd60);
    if (linked >= 0) {
        return fn_80236D14(linked);
    }
    return U8(p, 0xb7b);
}
void fn_802414D0(char* p) { U8(p, 0xb7a) = 1; }
u8 fn_802414DC(char* p) {
    s32 linked = S32(p, 0xd60);
    if (linked >= 0) {
        return fn_80236E3C(linked);
    }
    return U8(p, 0xb7a);
}
s32 fn_80241514(char* p, s32 v) {
    S32(p, 0xc18) = v;
    if (U8(gGameContext, 0x7f) == 0 && S32(p, 0x464) < 0x3c) {
        S32(p, 0x464) = 0x3c;
    }
    return 1;
}
FWD(80241544, 80237060, 0xc18)
s32 fn_8024157C(char* p, s32 v) {
    if (S32(p, 0xc10) == 0 || (v >= 2 && S32(p, 0xc10) == 2)) {
        return 0;
    }
    S32(p, 0xc14) = v;
    U8(gHud, 0x255) |= (u8)(1 << S32(p, 0x4));
    return 1;
}
s32 Player_GetEquippedItemLevel(char* p) {
    s32 linked = S32(p, 0xd60);
    if (linked >= 0) {
        return fn_8023725C(linked);
    }
    if (S32(p, 0xc10) == 0) {
        return 0;
    }
    return S32(p, 0xc14);
}
FWD(802416C4, 802373EC, 0xc10)
FWD(80241794, 802375B0, 0xc08)
FWD(802417CC, 80237810, 0xbf8)
BOOL Player_SetEquippedItem(char* p, s32 a, s32 b) { return setItem(p, a, b); }
void fn_802416FC(char* p, s32 n) {
    s32 linked = S32(p, 0xd60);
    if (linked >= 0) {
        fn_80237524(linked);
        return;
    }
    if (U8(gGameContext, 0x7f) == 0) {
        if (S32(p, 0xbfc) <= 0 || fn_80270A8C(p)) {
            return;
        }
    }
    S32(p, 0xc08) += n;
    if (S32(p, 0xc08) > 0x180) {
        S32(p, 0xc08) = 0x180;
    }
}
void fn_80241804(char* p, s32 v) {
    s32 linked = S32(p, 0xd60);
    if (linked >= 0) {
        fn_8023764C(linked, v);
    } else if (v < 0) {
        S32(p, 0xbfc) = 0;
    } else if (v >= S32(p, 0xbf8)) {
        S32(p, 0xbfc) = S32(p, 0xbf8);
    } else {
        S32(p, 0xbfc) = v;
    }
}
FWD(80241864, 802376D8, 0xbfc)
s32 fn_8024189C(char* p) {
    s32 linked = S32(p, 0xd60);
    if (linked >= 0) {
        return fn_80237774(linked);
    }
    if (U8(p, 0xc00) != 0) {
        return 0;
    } else {
        return S32(p, 0xbfc);
    }
}
FWD(802418E8, 80236100, 0xc04)
s32 fn_80241920(char* p) {
    s32 linked = S32(p, 0xd60);
    if (linked >= 0) {
        return Players_GetForceGems(linked);
    }
    s32 val = S32(p, 0xc04);
    u32 mask = ((u32)val >> 31) - 1;
    return val & mask;
}
u8 fn_802349EC(s32);
u8 fn_80241964(char* p) {
    if (countSharing3(p) <= 1) {
        return 1;
    }
    if (getMode2(p) == 4) {
        return 1;
    }
    for (s32 i = 0; i < 4; i++) {
        if (i != S32(p, 0x4) && isSamePlayerGroup(S32(p, 0x4), i) && !fn_802349EC(i)) {
            return 0;
        }
    }
    return 1;
}
void fn_80241B44(char* p, f32* out) {
    if (S32(p, 0x3b4) < 8) {
        char* r = (char*)PTR(gGraphicsMgr, 0x24);
        out[0] = F32(r, 0x164);
        out[1] = F32(r, 0x168);
        out[2] = F32(r, 0x16c);
        out[3] = F32(r, 0x170);
    } else {
        fn_8030AE84(PTR(p, 0xbec), out);
    }
}

#pragma opt_propagation off
// Test any corner or all four against the inset TV viewport, or use the player's GBA view.
u32 Player_IsRectVisible(char* player, s32 room, const JGeometry::TBox2<f32>* rect, u8 allowPartial) {
    if (8 > room) {
        if (allowPartial == 1) {
            {
                JGeometry::TVec3<f32> corner(rect->i.x, rect->i.y, sPlayerZeroF);
                if (Camera_IsPointInsideInsetViewport(PTR(gGraphicsMgr, 0x24), &corner)) {
                    return 1;
                }
            }
            {
                JGeometry::TVec3<f32> corner(rect->i.x, rect->f.y, sPlayerZeroF);
                if (Camera_IsPointInsideInsetViewport(PTR(gGraphicsMgr, 0x24), &corner)) {
                    return 1;
                }
            }
            {
                JGeometry::TVec3<f32> corner(rect->f.x, rect->i.y, sPlayerZeroF);
                if (Camera_IsPointInsideInsetViewport(PTR(gGraphicsMgr, 0x24), &corner)) {
                    return 1;
                }
            }
            {
                JGeometry::TVec3<f32> corner(rect->f.x, rect->f.y, sPlayerZeroF);
                return Camera_IsPointInsideInsetViewport(PTR(gGraphicsMgr, 0x24), &corner) != 0;
            }
        } else {
            {
                JGeometry::TVec3<f32> corner(rect->i.x, rect->i.y, sPlayerZeroF);
                if (!Camera_IsPointInsideInsetViewport(PTR(gGraphicsMgr, 0x24), &corner)) {
                    return 0;
                }
            }
            {
                JGeometry::TVec3<f32> corner(rect->i.x, rect->f.y, sPlayerZeroF);
                if (!Camera_IsPointInsideInsetViewport(PTR(gGraphicsMgr, 0x24), &corner)) {
                    return 0;
                }
            }
            {
                JGeometry::TVec3<f32> corner(rect->f.x, rect->i.y, sPlayerZeroF);
                if (!Camera_IsPointInsideInsetViewport(PTR(gGraphicsMgr, 0x24), &corner)) {
                    return 0;
                }
            }
            {
                JGeometry::TVec3<f32> corner(rect->f.x, rect->f.y, sPlayerZeroF);
                return Camera_IsPointInsideInsetViewport(PTR(gGraphicsMgr, 0x24), &corner) != 0;
            }
        }
    }
    f32 gbaRect[4];
    f32 bottom;
    f32 right;
    f32 top;
    f32 left;
    left = rect->i.x;
    top = rect->i.y;
    right = rect->f.x;
    bottom = rect->f.y;
    gbaRect[0] = left;
    gbaRect[1] = top;
    gbaRect[2] = right;
    gbaRect[3] = bottom;
    return GbaView_IsRectVisible(PTR(player, 0xbec), room, gbaRect);
}
#pragma opt_propagation reset
void fn_80241DD0(char* p, s32 room, const JGeometry::TVec3<f32>& v) {
    if (room < 8) {
        Camera_IsPointInsideInsetViewport(PTR(gGraphicsMgr, 0x24), &v);
    } else {
        fn_8030B084(PTR(p, 0xbec), room, v);
    }
}
void fn_80241E28(char* p, s32 a, const JGeometry::TVec3<f32>& v) {
    fn_8030B110(PTR(p, 0xbec), a, v);
}

// Player_DeleteEffects: deletes every particle emitter the player keeps alive. Called when the player is
// destroyed or taken over by an event, among others.
extern "C" void fn_80241E64(void* player) {
    PlayerEffects* effects = (PlayerEffects*)player;
    DELETE_EMITTER(effects->mEmitter1274);
    DELETE_EMITTER(effects->mEmitter128C);
    DELETE_EMITTER(effects->mEmitter12B0);
    DELETE_EMITTER(effects->mEmitter12B4);
    DELETE_EMITTER(effects->mEmitter12B8);
    DELETE_EMITTER(effects->mEmitter12BC);
    DELETE_EMITTER(effects->mEmitter12C4);
    DELETE_EMITTER(effects->mEmitter12C8);
    DELETE_EMITTER(effects->mEmitter12CC);
    DELETE_EMITTER(effects->mEmitter12E4);
    DELETE_EMITTER(effects->mEmitter1308);
    DELETE_EMITTER(effects->mEmitter132C);
    DELETE_EMITTER(effects->mEmitter1350);
    DELETE_EMITTER(effects->mEmitter1354);
    DELETE_EMITTER(effects->mEmitter1358);
    DELETE_EMITTER(effects->mEmitter136C);
    DELETE_EMITTER(effects->mEmitter1370);
    DELETE_EMITTER(effects->mEmitter135C);
    DELETE_EMITTER(effects->mEmitter1368);
    DELETE_EMITTER(effects->mEmitter1360);
    DELETE_EMITTER(effects->mEmitter1364);
    DELETE_EMITTER(effects->mEmitter1374);
    DELETE_EMITTER(effects->mEmitter1378);
    DELETE_EMITTER(effects->mEmitter137C);
    DELETE_EMITTER(effects->mEmitter1380);
    DELETE_EMITTER(effects->mEmitter1384);
    DELETE_EMITTER(effects->mFormationEmitter);
    DELETE_EMITTER(effects->mEmitter138C);
    DELETE_EMITTER(effects->mEmitter1390);
    DELETE_EMITTER(effects->mEmitter1394);
}

char* fn_802422C4(char* p) { return (char*)PTR(p, 0xbf0) + 0x14; }

// Places a player in the new area after a transition: a player in state 0x33/0x34 who isn't carrying anything
// follows the leader (gTransitionLeader); any other player stays where it is if it's on the TV screen and inside
// the area's bounds, and otherwise moves to the leader's position. The player's trail and history are reset, and
// a key the player carries gets the new position as its return point.
void Player_PlaceAfterTransition(char* player) {
    if (fn_80270A8C(player) && !Player_HasCarryAttachment(player)) {
        fn_80270948(player, (const TrailPos*)GetPlayerPosition(gTransitionLeader));
    } else {
        JGeometry::TBox2<f32> areaBounds;
        areaBounds = *(JGeometry::TBox2<f32>*)(GetAreaManager() + 0xcc);
        if (S32(player, 0x3b4) < 8) {
            f32 y;
            f32 x = F32(player, 8);
            bool inside = false;
            if (x >= areaBounds.i.x && (y = F32(player, 0xc)) >= areaBounds.i.y &&
                x < areaBounds.f.x && y < areaBounds.f.y) {
                inside = true;
            }
            if (inside) goto positioned;
        }
        {
            F32(player, 8) = GetPlayerPosition(gTransitionLeader)[0];
            F32(player, 0xc) = GetPlayerPosition(gTransitionLeader)[1];
            S32(player, 0x3b4) = 0;
        }
    }
positioned:
    V3(player, 0x2c4) = V3(player, 8);
    V3(player, 0xcb0) = V3(player, 0x2c4);
    V3(player, 0xd1c) = V3(player, 0xcb0);
    F32(player, 0x344) = sPlayerZeroF;
    F32(player, 0x348) = sPlayerZeroF;
    F32(player, 0x34c) = sPlayerZeroF;
    F32(player, 0x368) = sPlayerZeroF;
    F32(player, 0x36c) = sPlayerZeroF;
    F32(player, 0x370) = sPlayerZeroF;
    S32(player, 0xd54) = 10;
    if (U8(player, 0x1216) == 0) {
        if (U8(player, 0x454) != 0) {
            fn_8024B2E0(player);
        } else {
            resetTrail(player);
        }
    }
    if (fn_8025F500(player) && S32(player, 0xd6c) == 'KEY0') {
        void* key = ActorPool_GetByHandle(GetActorPool(), S32(player, 0xd68));
        if (key != NULL) {
            TrailPos pos = V3(player, 8);
            Key_SetReturnPoint(key, &pos, S32(player, 0x3b4));
        }
    } else {
        s32 carriedId = S32(player, 0xd88);
        if (carriedId >= 0) {
            char* key = getActor(carriedId);
            if (key != NULL && S32(key, 0x1a0) == 'KEY0') {
                TrailPos pos = V3(player, 8);
                Key_SetReturnPoint(key, &pos, S32(player, 0x3b4));
            }
        }
    }
    S32(player, 0x122c) = 5;
}

void fn_80242560(char* p) {
    if (fn_8025F500(p) && S32(p, 0xd6c) == 'KEY0') {
        void* a = ActorPool_GetByHandle(GetActorPool(), S32(p, 0xd68));
        if (a != NULL) {
            fn_802C1778(a);
        }
    }
    s32 id = -1;
    for (;;) {
        id = ActorPool_FindNextOfType(GetActorPool(), 'KEY0', id);
        if (id < 0) {
            break;
        }
        void* a = getActor(id);
        if (a != NULL) {
            fn_802C1674(a);
            fn_802C1778(a);
        }
    }
    S32(p, 0x3b0) = 3;
}
BOOL fn_80242624(char* p, const JGeometry::TVec3<f32>& v) {
    if (changeState(p, 0x4d, 1)) {
        F32(p, 0x374) = v.x;
        F32(p, 0x378) = v.y;
        F32(p, 0x37c) = v.z;
        return 1;
    }
    return 0;
}
s32 fn_802426E0(char* p, s32 v) {
    if (S32(p, 0xd8c) != v) {
        return 0;
    }
    U8(p, 0xd90) = 1;
    return 1;
}
// Remember the cannon only if the player can enter it.
BOOL Player_TryEnterCannon(char* player, s32 cannonHandle) {
    if ((u8)isLinkOwner3(player)) {
        return FALSE;
    }
    if (Player_HasCarryAttachment(player)) {
        return FALSE;
    }
    if (changeState(player, PLAYER_STATE_IN_CANNON, 1)) {
        S32(player, PLAYER_CANNON_HANDLE) = cannonHandle;
        return TRUE;
    }
    return FALSE;
}

// Counts down the time a swimming player has left. A player that isn't just following its link target gets a signal
// on its GBA every second, and one whose time is limited is sent back out of a GBA room when it runs out. On the TV
// the time is dropped.
void Player_UpdateSwimTimer(char* player) {
    if (U8(player, SWIM_NO_CONTROL) == 0) {
        if (isBusy(player)) { // in one of the two swimming states
            if (S32(player, SWIM_TIME_LEFT) > 0) {
                S32(player, SWIM_TIME_LEFT) = S32(player, SWIM_TIME_LEFT) - 1;
                u8 followsLink = isLinkOwner3(player);
                if (!followsLink && S32(player, SWIM_TIME_LEFT) > 0 && S32(player, SWIM_TIME_LEFT) % 60 == 0 && fn_8030381C(S32(player, WARP_PLAYER_INDEX))) {
                    fn_803037D4(S32(player, WARP_PLAYER_INDEX), 2);
                }
            }
            if (U8(player, SWIM_TIME_LIMITED) != 0 && S32(player, SWIM_TIME_LEFT) <= 0 && S32(player, SWIM_ROOM) >= WARP_TV_ROOM_COUNT) {
                fn_8028FC2C(player);
            }
            if (S32(player, SWIM_ROOM) < WARP_TV_ROOM_COUNT && S32(player, SWIM_TIME_LEFT) > 0) {
                S32(player, SWIM_TIME_LEFT) = 0;
            }
        }
    }
}

void fn_80242BC0(char* p) {
    if (U8(p, 0x454) != 0) {
        return;
    }
    if (S32(p, 0xbd8) > 0) {
        S32(p, 0xbd8)--;
        if (S32(p, 0xbd8) > 0 && S32(p, 0xbd8) % 60 == 0 && fn_8030381C(S32(p, 0x4))) {
            fn_803037D4(S32(p, 0x4), 2);
        }
    }
    if (S32(p, 0xd60) < 0 && U8(p, 0xbdc) != 0 && S32(p, 0xbd8) <= 0 && S32(p, 0x3b4) >= 8) {
        fn_8028FBA0(p);
    }
    if (S32(p, 0x3b4) < 8 && S32(p, 0xbd8) > 0) {
        S32(p, 0xbd8) = 0;
    }
}
void fn_80242CB0(char* p) {
    if (U8(p, 0x43e) != 1) {
        return;
    }
    if (!isIdleState(p) && S32(p, 0x1240) != 0x12) {
        return;
    }
    if (isBusyState(p)) {
        return;
    }
    if (S32(p, 0xd60) < 0) {
        U8(p, 0x43e) = 0;
        return;
    }
    f32* v = fn_80238430(S32(p, 0xd60));
    JGeometry::TVec2<f32> pos;
    pos.x = v[0];
    pos.y = v[1];
    if (fn_8026E5F8(p, &pos)) {
        U8(p, 0x43e) = 0;
    }
}

extern "C" u16 getMapTileId(f32* pos, u32 room);
#pragma opt_common_subs off
void fn_80242DAC(char* player) {
    // Apply tile-driven drift, slowing to a stop on other tiles.
    enum {
        TILE_DRIFT_SLOW_POS_X = 0xb7,
        TILE_DRIFT_SLOW_NEG_X = 0xb6,
        TILE_DRIFT_SLOW_POS_Y = 0xb5,
        TILE_DRIFT_SLOW_NEG_Y = 0xb4,
        TILE_DRIFT_FAST_POS_X = 0x98,
        TILE_DRIFT_FAST_NEG_X = 0x97,
        TILE_DRIFT_FAST_POS_Y = 0x96,
        TILE_DRIFT_FAST_NEG_Y = 0x95,
        DRIFT_VELOCITY = 0x414,
        DRIFT_VELOCITY_X = DRIFT_VELOCITY,
        DRIFT_VELOCITY_Y = DRIFT_VELOCITY + sizeof(f32)
    };
    register u16 tileType = getMapTileId((f32*)(player + WARP_POSITION), S32(player, WARP_ROOM));
    if (tileType == TILE_DRIFT_SLOW_POS_X) {
        F32(player, DRIFT_VELOCITY_X) += 0.05f;
    } else if (tileType == TILE_DRIFT_SLOW_NEG_X) {
        F32(player, DRIFT_VELOCITY_X) -= 0.05f;
    } else if (tileType == TILE_DRIFT_SLOW_POS_Y) {
        F32(player, DRIFT_VELOCITY_Y) += 0.05f;
    } else if (tileType == TILE_DRIFT_SLOW_NEG_Y) {
        F32(player, DRIFT_VELOCITY_Y) -= 0.05f;
    } else if (tileType == TILE_DRIFT_FAST_POS_X) {
        F32(player, DRIFT_VELOCITY_X) += 0.15f;
    } else if (tileType == TILE_DRIFT_FAST_NEG_X) {
        F32(player, DRIFT_VELOCITY_X) -= 0.15f;
    } else if (tileType == TILE_DRIFT_FAST_POS_Y) {
        F32(player, DRIFT_VELOCITY_Y) += 0.15f;
    } else if (tileType == TILE_DRIFT_FAST_NEG_Y) {
        F32(player, DRIFT_VELOCITY_Y) -= 0.15f;
    } else {
        f32 speed = V3(player, DRIFT_VELOCITY).length();
        speed -= 0.05f;
        if (speed <= 0.0f) {
            V3(player, DRIFT_VELOCITY).setAll(0.0f);
        } else {
            V3(player, DRIFT_VELOCITY).normalize();
            V3(player, DRIFT_VELOCITY).scale(speed);
        }
        V3(player, WARP_POSITION) += V3(player, DRIFT_VELOCITY);
        return;
    }
    f32 speed = V3(player, DRIFT_VELOCITY).length();
    if ((u16)(tileType - TILE_DRIFT_FAST_POS_Y) <= 2 || tileType == TILE_DRIFT_FAST_NEG_Y) {
        if (speed >= 2.0f) {
            V3(player, DRIFT_VELOCITY).normalize();
            V3(player, DRIFT_VELOCITY).scale(2.0f);
        }
    } else {
        if (speed >= 0.5f) {
            V3(player, DRIFT_VELOCITY).normalize();
            V3(player, DRIFT_VELOCITY).scale(0.5f);
        }
    }
    V3(player, WARP_POSITION) += V3(player, DRIFT_VELOCITY);
}
#pragma opt_common_subs on
extern "C" u8 Player_IsInSameGroup(char* p, s32 i) { return isSamePlayerGroup(S32(p, 0x4), i); }
BOOL fn_802431B8(char* p) {
    for (int i = 0; i < 4; i++) {
        if (fn_8023697C(i) >= 0 && ((u8(*)(s32, s32))isSamePlayerGroup)(fn_8023697C(i), S32(p, 0x4))) {
            return 1;
        }
    }
    return 0;
}
s32 fn_8024322C(char* p) { return S32(p, 0xd08); }

inline s32 countSharing6(char* p) {
    s32 c;
    s32 i;
    s32 linked;
    s32 me;
    c = 0;
    for (i = 0; i < 4; i++) {
        if (i == S32(p, 0x4)) {
            c++;
        } else if (IsPlayerLinked(i)) {
            if ((linked = S32(p, 0xd60)) >= 0) {
                if (linked == GetPlayerLinkTargetIndex(i)) {
                    c++;
                }
            } else {
                me = S32(p, 0x4);
                if (me == GetPlayerLinkTargetIndex(i)) {
                    c++;
                  }
              }
          } else if (i == S32(p, 0xd60)) {
              c++;
          }
      }
      return c;
  }
  inline s32 getMode6(char* p) {
    if (countSharing6(p) <= 1) {
        return 5;
    }
    s32 linked = S32(p, 0xd60);
    if (linked >= 0) {
        return GetPlayerFormation(linked);
    }
    return S32(p, 0x120c);
}
inline s32 linkRank6(char* p) {
    s32 c;
    s32 i;
    s32 l;
    if (S32(p, 0xd60) < 0) return 0;
    c = 0;
    for (i = 0; i < S32(p, 4); i++) {
        l = S32(p, 0xd60);
        if (l == GetPlayerLinkTargetIndex(i)) c++;
    }
    return c + 1;
}
inline bool padActive6(char* p) {
    bool ok;
    if (U8(p, 0xc80) == 0) {
        ok = false;
    } else if (U8(p, 0xcee) != 0) {
        ok = false;
    } else if (U8(p, 0x1215) != 0) {
        ok = false;
    } else if (U8(p, 0xca0) == 0) {
        ok = false;
    } else if (U8(p, 0xce9) == 0) {
        ok = false;
    } else {
        ok = true;
    }
    if (!ok) {
        return false;
    }
    if ((getMode6(p) == 4 && linkIdx(p) != linkRank6(p)) || U8(p, 0x11ea) == 0) {
        return false;
    }
    return true;
}


inline bool padActive(char* p) {
    bool ok;
    s32 v;
    if (U8(p, 0xc80) == 0) {
        ok = false;
    } else if (U8(p, 0xcee) != 0) {
        ok = false;
    } else if (U8(p, 0x1215) != 0) {
        ok = false;
    } else if (U8(p, 0xca0) == 0) {
        ok = false;
    } else if (U8(p, 0xce9) == 0) {
        ok = false;
    } else {
        ok = true;
    }
    if (!ok) {
        return false;
    }
    if ((getModeLO(p, v) == 4 && (v = linkIdx(p)) != linkRank2(p)) || U8(p, 0x11ea) == 0) {
        return false;
    }
    return true;
}


// Versions of the helpers above for fn_80243234: the declaration order and the
// nesting of the inlines decide which saved register each variable gets.
inline void countIfSharing(char* p, s32 i, s32& c, s32& me) {
    s32 linked = S32(p, 0xd60);
    if (linked >= 0) {
        if (linked == GetPlayerLinkTargetIndex(i)) {
            c++;
        }
    } else {
        me = S32(p, 0x4);
        if (me == GetPlayerLinkTargetIndex(i)) {
            c++;
        }
    }
}
inline s32 countSharingShared(char* p, s32& me) {
    s32 c;
    s32 i;
    c = 0;
    for (i = 0; i < 4; i++) {
        if (i == S32(p, 0x4)) {
            c++;
        } else if (IsPlayerLinked(i)) {
            countIfSharing(p, i, c, me);
        } else if (i == S32(p, 0xd60)) {
            c++;
        }
    }
    return c;
}
inline s32 getModeShared(char* p, s32& me) {
    if (countSharingShared(p, me) <= 1) {
        return 5;
    }
    s32 linked = S32(p, 0xd60);
    if (linked >= 0) {
        return GetPlayerFormation(linked);
    }
    return S32(p, 0x120c);
}
inline bool canUsePad(char* p) {
    bool ok;
    if (U8(p, 0xc80) == 0) {
        ok = false;
    } else if (U8(p, 0xcee) != 0) {
        ok = false;
    } else if (U8(p, 0x1215) != 0) {
        ok = false;
    } else if (U8(p, 0xca0) == 0) {
        ok = false;
    } else if (U8(p, 0xce9) == 0) {
        ok = false;
    } else {
        ok = true;
    }
    return ok;
}
inline bool sharesLinkTarget(char* p, s32 i) {
    s32 linked = S32(p, 0xd60);
    return linked == GetPlayerLinkTargetIndex(i);
}
inline s32 linkRankNested(char* p) {
    s32 c;
    s32 i;
    if (S32(p, 0xd60) < 0) return 0;
    c = 0;
    for (i = 0; i < S32(p, 4); i++) {
        if (sharesLinkTarget(p, i)) c++;
    }
    return c + 1;
}
inline bool padActiveFirst(char* p) {
    s32 v;
    if (!canUsePad(p)) {
        return false;
    }
    if ((getModeShared(p, v) == 4 && (v = linkIdx(p)) != linkRankNested(p)) || U8(p, 0x11ea) == 0) {
        return false;
    }
    return true;
}
inline bool padActiveNested(char* p) {
    if (!canUsePad(p)) {
        return false;
    }
    if ((getMode6(p) == 4 && linkIdx(p) != linkRankNested(p)) || U8(p, 0x11ea) == 0) {
        return false;
    }
    return true;
}

inline bool roomFlag(const int& room) {
    return U8(GetAreaManager() + 0x131df, room) != 0;
}
inline bool roomFlagOf(int room, char* m) {
    return U8(m + 0x131df, room) != 0;
}
inline bool roomEnabled2(char* p) {
    int room = S32(p, 0x3b4);
    return roomFlagOf(room, GetAreaManager());
}
inline bool roomEnabled3(char* p) {
    int room = S32(p, 0x3b4);
    return roomFlag(room);
}
inline bool roomEnabled(char* p) {
    return roomFlag(S32(p, 0x3b4));
}
inline bool roomEnabled4(char* p) {
    return roomEnabled3(p);
}
inline bool roomEnabled5(char* p) {
    return roomEnabled4(p);
}

BOOL fn_80243234(char* p) {
    if(!roomEnabled5(p)) return 0;
    if ((S32(p,0x3dc)==0 && (!padActiveFirst(p) ? sPlayerZeroF : fn_80309F20(gPadState,PlayerIndexToPadChannel(S32(p,0x11ec))))>sPlayerZeroF) ||
        (S32(p,0x3dc)==1 && (!padActiveNested(p) ? sPlayerZeroF : fn_80309F20(gPadState,PlayerIndexToPadChannel(S32(p,0x11ec))))>sPlayerZeroF)) {
        S32(p,0x3e8)=3;
        S32(p,0x3dc)=3;
        return 1;
    }
    if(S32(p,0x3dc)==0 && (!padActiveNested(p) ? sPlayerZeroF : fn_80309FCC(gPadState,PlayerIndexToPadChannel(S32(p,0x11ec))))>sPlayerZeroF) goto ready;
    if(S32(p,0x3dc)==1 && (!padActiveNested(p) ? sPlayerZeroF : fn_80309FCC(gPadState,PlayerIndexToPadChannel(S32(p,0x11ec))))<sPlayerZeroF) goto ready;
    if(S32(p,0x3dc)==3) {
        if(!((!padActiveNested(p) ? sPlayerZeroF : fn_80309F20(gPadState,PlayerIndexToPadChannel(S32(p,0x11ec))))>sPlayerZeroF)) goto fail;
ready:
        return 1;
    }
fail:
    return 0;
}

#pragma opt_common_subs off
#pragma opt_loop_invariants off
#pragma opt_lifetimes off
u8 fn_80243C64(char* p) {
    if (!padActive(p)) return 0;
    if (S32(p, 0x3dc) == 0 &&
        (!padActive6(p) ? sPlayerZeroF : fn_80309FCC(gPadState, PlayerIndexToPadChannel(S32(p,0x11ec)))) < sPlayerZeroF) goto ready;
    if (S32(p, 0x3dc) == 1 &&
        (!padActive6(p) ? sPlayerZeroF : fn_80309FCC(gPadState, PlayerIndexToPadChannel(S32(p,0x11ec)))) > sPlayerZeroF) goto ready;
    if (S32(p, 0x3dc) == 2 &&
        (!padActive6(p) ? sPlayerZeroF : fn_80309F20(gPadState, PlayerIndexToPadChannel(S32(p,0x11ec)))) > sPlayerZeroF) goto ready;
    if (S32(p, 0x3dc) == 3) {
        if (!((!padActive6(p) ? sPlayerZeroF : fn_80309F20(gPadState, PlayerIndexToPadChannel(S32(p,0x11ec)))) < sPlayerZeroF)) goto fail;
ready:
        return 1;
    }
fail:
    return 0;
}
#pragma opt_common_subs reset
#pragma opt_loop_invariants reset
#pragma opt_lifetimes reset
inline bool padActive(char* p);
inline bool padActive6(char* p);


u32 Pad_GetTriggeredButtonsLastFrame(void*, s32, u32);
u32 Pad_GetTriggeredButtonsTwoFramesAgo(void*, s32, u32);
u8 fn_8022B244(void);
u32 Pad_GetHeldButtons(void*, s32, u32);
u32 Pad_GetTriggeredButtons(void*, s32, u32);
f32 fn_80309D90(void*, s32);
f32 fn_80309F20(void*, s32);
f32 fn_80309FCC(void*, s32);
enum { PAD_BUTTON_A = 0x100, PAD_TRIGGER_R = 0x20, PAD_BUTTON_B = 0x200 };
#define PADF(fn, mask) fn(gPadState, PlayerIndexToPadChannel(S32(p, 0x11ec)), mask)
// Check whether the player is holding A or R while input is enabled.
BOOL Player_IsActionHeld(char* p) {
    if (!padActive(p)) {
        return FALSE;
    }
    if (PADF(Pad_GetHeldButtons, PAD_BUTTON_A)) {
        return TRUE;
    }
    return PADF(Pad_GetHeldButtons, PAD_TRIGGER_R) != 0;
}
BOOL Player_IsActionTriggered(char* p) {

    // A and R trigger an action in any room. Some rooms also accept B.
    if (!padActive(p)) {
        return 0;
    }
    if (PADF(Pad_GetTriggeredButtons, PAD_BUTTON_A)) {
        return 1;
    }
    if (PADF(Pad_GetTriggeredButtons, PAD_TRIGGER_R)) {
        return 1;
    }
    s32 room = S32(p, 0x3b4);
    if (U8(GetAreaManager() + 0x131df, room) != 0 &&
        PADF(Pad_GetTriggeredButtons, PAD_BUTTON_B)) {
        return 1;
    }
    return 0;
}
#define PAD_GATED(addr, fn, mask) \
    BOOL fn_##addr(char* p) { \
        if (!padActive(p)) { \
            return 0; \
        } \
        if (U8(p, 0x456) != 0) { \
            return 0; \
        } \
        if (S32(p, 0x11f0) > 0) { \
            return 0; \
        } \
        return PADF(fn, mask) != 0; \
    }
#define PAD_GATED2(addr, fn, mask) \
    BOOL fn_##addr(char* p) { \
        if (!padActive(p)) { \
            return 0; \
        } \
        if (fn_8022B244()) { \
            return 0; \
        } \
        if (U8(p, 0x456) != 0) { \
            return 0; \
        } \
        if (S32(p, 0x11f0) > 0) { \
            return 0; \
        } \
        return PADF(fn, mask) != 0; \
    }
// Check for an R press two frames ago only if player input is enabled now.
BOOL Player_WasRTriggeredTwoFramesAgo(char* player) {
    if (!padActive(player)) {
        return FALSE;
    }
    if (U8(player, PlayerInput::ButtonLockout) != 0) {
        return FALSE;
    }
    if (S32(player, PlayerInput::InputCooldown) > 0) {
        return FALSE;
    }
    return Pad_GetTriggeredButtonsTwoFramesAgo(gPadState,
        PlayerIndexToPadChannel(S32(player, PlayerInput::PadIndex)), PAD_TRIGGER_R) != 0;
}

// Check whether the player pressed R this frame while input was enabled.
BOOL Player_IsRTriggered(char* player) {
    if (!padActive(player)) {
        return FALSE;
    }
    if (U8(player, PlayerInput::ButtonLockout) != 0) {
        return FALSE;
    }
    if (S32(player, PlayerInput::InputCooldown) > 0) {
        return FALSE;
    }
    return Pad_GetTriggeredButtons(gPadState,
        PlayerIndexToPadChannel(S32(player, PlayerInput::PadIndex)), PAD_TRIGGER_R) != 0;
}

// Report whether R is held after the player's input lockout and cooldown clear.
BOOL Player_IsRHeld(char* player) {
    if (!padActive(player)) {
        return FALSE;
    }
    if (U8(player, PlayerInput::ButtonLockout) != 0) {
        return FALSE;
    }
    if (S32(player, PlayerInput::InputCooldown) > 0) {
        return FALSE;
    }
    return Pad_GetHeldButtons(gPadState,
        PlayerIndexToPadChannel(S32(player, PlayerInput::PadIndex)), PAD_TRIGGER_R) != 0;
}
inline s32 countSharingB(char* p) {
    s32 c;
    s32 i;
    s32 linked;
    c = 0;
    for (i = 0; i < 4; i++) {
        if (i == S32(p, 0x4)) {
            c++;
        } else if (IsPlayerLinked(i)) {
            if ((linked = S32(p, 0xd60)) >= 0) {
                if (linked == GetPlayerLinkTargetIndex(i)) {
                    c++;
                }
            } else {
                linked = S32(p, 0x4);
                if (linked == GetPlayerLinkTargetIndex(i)) {
                    c++;
                }
            }
        } else if (i == S32(p, 0xd60)) {
            c++;
        }
    }
    return c;
}
inline s32 getModeB(char* p) {
    if (countSharingB(p) <= 1) {
        return 5;
    }
    s32 linked = S32(p, 0xd60);
    if (linked >= 0) {
        return GetPlayerFormation(linked);
    }
    return S32(p, 0x120c);
}
inline bool padActive3(char* p) {
    bool ok;
    if (U8(p, 0xc80) == 0) {
        ok = false;
    } else if (U8(p, 0xcee) != 0) {
        ok = false;
    } else if (U8(p, 0x1215) != 0) {
        ok = false;
    } else if (U8(p, 0xca0) == 0) {
        ok = false;
    } else if (U8(p, 0xce9) == 0) {
        ok = false;
    } else {
        ok = true;
    }
    if (!ok) {
        return false;
    }
    if ((getModeB(p) == 4 && linkIdx(p) != linkRank2(p)) || U8(p, 0x11ea) == 0) {
        return false;
    }
    return true;
}
  inline s32 countSharingC(char* p) { s32 c; s32 i; c = 0; for (i = 0; i < 4; i++) { if (i == S32(p, 0x4)) { c++; } else if (IsPlayerLinked(i)) { s32 linked = S32(p, 0xd60); if (linked >= 0) { if (linked == GetPlayerLinkTargetIndex(i)) { c++; } } else { s32 me = S32(p, 0x4);
                        if (me == GetPlayerLinkTargetIndex(i)) {
                      c++;
                  }
              }
          } else if (i == S32(p, 0xd60)) {
              c++;
          }
      }
      return c;
  }
  inline s32 getModeC(char* p) {
    if (countSharingC(p) <= 1) {
        return 5;
    }
    s32 linked = S32(p, 0xd60);
    if (linked >= 0) {
        return GetPlayerFormation(linked);
    }
    return S32(p, 0x120c);
}
inline bool padActiveC(char* p) {
    bool ok;
    if (U8(p, 0xc80) == 0) {
        ok = false;
    } else if (U8(p, 0xcee) != 0) {
        ok = false;
    } else if (U8(p, 0x1215) != 0) {
        ok = false;
    } else if (U8(p, 0xca0) == 0) {
        ok = false;
    } else if (U8(p, 0xce9) == 0) {
        ok = false;
    } else {
        ok = true;
    }
    if (!ok) {
        return false;
    }
    if ((getModeC(p) == 4 && linkIdx(p) != linkRank2(p)) || U8(p, 0x11ea) == 0) {
        return false;
    }
    return true;
}
// Check for an A press last frame only if player input is enabled now.
BOOL Player_WasATriggeredLastFrame(char* player) {
    if (!padActive(player)) {
        return FALSE;
    }
    if (U8(player, PlayerInput::ButtonLockout) != 0) {
        return FALSE;
    }
    if (S32(player, PlayerInput::InputCooldown) > 0) {
        return FALSE;
    }
    return Pad_GetTriggeredButtonsLastFrame(gPadState,
        PlayerIndexToPadChannel(S32(player, PlayerInput::PadIndex)), PAD_BUTTON_A) != 0;
}

// Check whether this player is holding A while input is enabled.
BOOL Player_IsAHeld(char* player) {
    if (!padActive(player)) {
        return FALSE;
    }
    if (U8(player, PlayerInput::ButtonLockout) != 0) {
        return FALSE;
    }
    if (S32(player, PlayerInput::InputCooldown) > 0) {
        return FALSE;
    }
    return Pad_GetHeldButtons(gPadState,
        PlayerIndexToPadChannel(S32(player, PlayerInput::PadIndex)), PAD_BUTTON_A) != 0;
}

// Check for a new A press after formation and input lockout checks.
BOOL Player_CheckAPress(char* player) {
    if (!padActive(player)) {
        return FALSE;
    }
    if (U8(player, PlayerInput::ButtonLockout) != 0) {
        return FALSE;
    }
    if (S32(player, PlayerInput::InputCooldown) > 0) {
        return FALSE;
    }
    return Pad_GetTriggeredButtons(gPadState,
        PlayerIndexToPadChannel(S32(player, PlayerInput::PadIndex)), PAD_BUTTON_A) != 0;
}

// Check for a new A press while this player can accept input.
BOOL Player_IsATriggered(char* player) {
    if (!padActive(player)) {
        return FALSE;
    }
    if (U8(player, PlayerInput::ButtonLockout) != 0) {
        return FALSE;
    }
    if (S32(player, PlayerInput::InputCooldown) > 0) {
        return FALSE;
    }
    return Pad_GetTriggeredButtons(gPadState,
        PlayerIndexToPadChannel(S32(player, PlayerInput::PadIndex)), PAD_BUTTON_A) != 0;
}
inline s32 countSharing4(char* p) {
    s32 c;
    s32 i;
    c = 0;
    for (i = 0; i < 4; i++) {
        if (i == S32(p, 0x4)) {
            c++;
        } else if (IsPlayerLinked(i)) {
            s32 linked = S32(p, 0xd60);
            if (linked >= 0) {
                if (linked == GetPlayerLinkTargetIndex(i)) {
                    c++;
                }
            } else {
                s32 me = S32(p, 0x4);
                if (me == GetPlayerLinkTargetIndex(i)) {
                    c++;
                }
            }
        } else if (i == S32(p, 0xd60)) {
            c++;
        }
    }
    return c;
}
inline s32 getMode4(char* p) {
    if (countSharing4(p) <= 1) {
        return 5;
    }
    s32 linked = S32(p, 0xd60);
    if (linked >= 0) {
        return GetPlayerFormation(linked);
    }
    return S32(p, 0x120c);
}
inline bool padActive4(char* p) {
    bool ok;
    if (U8(p, 0xc80) == 0) {
        ok = false;
    } else if (U8(p, 0xcee) != 0) {
        ok = false;
    } else if (U8(p, 0x1215) != 0) {
        ok = false;
    } else if (U8(p, 0xca0) == 0) {
        ok = false;
    } else if (U8(p, 0xce9) == 0) {
        ok = false;
    } else {
        ok = true;
    }
    if (!ok) {
        return false;
    }
    if ((getMode4(p) == 4 && linkIdx(p) != linkRank2(p)) || U8(p, 0x11ea) == 0) {
        return false;
    }
    return true;
}
inline s32 countSharing5(char* p, s32& me) {
    s32 c;
    s32 i;
    c = 0;
    for (i = 0; i < 4; i++) {
        if (i == S32(p, 0x4)) {
            c++;
        } else if (IsPlayerLinked(i)) {
            s32 linked = S32(p, 0xd60);
            if (linked >= 0) {
                if (linked == GetPlayerLinkTargetIndex(i)) {
                    c++;
                }
            } else {
                me = S32(p, 0x4);
                if (me == GetPlayerLinkTargetIndex(i)) {
                    c++;
                }
            }
        } else if (i == S32(p, 0xd60)) {
            c++;
        }
    }
    return c;
}
inline s32 getMode5(char* p, s32& me) {
    if (countSharing5(p, me) <= 1) {
        return 5;
    }
    s32 linked = S32(p, 0xd60);
    if (linked >= 0) {
        return GetPlayerFormation(linked);
    }
    return S32(p, 0x120c);
}
inline bool padActive5(char* p) {
    bool ok;
    s32 v;
    if (U8(p, 0xc80) == 0) {
        ok = false;
    } else if (U8(p, 0xcee) != 0) {
        ok = false;
    } else if (U8(p, 0x1215) != 0) {
        ok = false;
    } else if (U8(p, 0xca0) == 0) {
        ok = false;
    } else if (U8(p, 0xce9) == 0) {
        ok = false;
    } else {
        ok = true;
    }
    if (!ok) {
        return false;
    }
    if ((getMode5(p, v) == 4 && (v = linkIdx(p)) != linkRank2(p)) || U8(p, 0x11ea) == 0) {
        return false;
    }
    return true;
}
// Sharing a controller with others, and it's another player's turn: takes that player's place.
inline void getTurnOwnerPlace(char* p, JGeometry::TVec3<f32>& pos, s32& room) {
    s32 v;
    if (getMode5(p, v) == 4 && (v = linkIdx(p)) != linkRank2(p)) {
        JGeometry::TVec3<f32>* src = (JGeometry::TVec3<f32>*)GetPlayerPosition(ResolveLinkedPlayerIndex(S32(p, 0x4)));
        pos.x = src->x;
        pos.y = src->y;
        pos.z = src->z;
        room = GetPlayerRoom(ResolveLinkedPlayerIndex(S32(p, 0x4)));
    }
}
// Check whether the player can attack and is holding B.
BOOL Player_IsAttackHeld(char* player) {
    enum {
        PAD_BUTTON_B = 0x200,
        PLAYER_BUTTON_LOCKOUT = 0x456,
        PLAYER_PAD_INDEX = 0x11ec,
        PLAYER_INPUT_COOLDOWN = 0x11f0,
    };

    // Ignore held B while input is locked or the player's cooldown is active.
    if (!padActive5(player)) {
        return 0;
    }
    if (fn_8022B244()) {
        return 0;
    }
    if (U8(player, PLAYER_BUTTON_LOCKOUT) != 0) {
        return 0;
    }
    if (S32(player, PLAYER_INPUT_COOLDOWN) > 0) {
        return 0;
    }
    return Pad_GetHeldButtons(gPadState, PlayerIndexToPadChannel(S32(player, PLAYER_PAD_INDEX)), PAD_BUTTON_B) != 0;
}
// Returns whether this player's B (attack/sword) button was newly pressed this
// frame, provided their pad is active, global attack lockout (fn_8022B244) and
// per-player button lockout (0x456) are off, and the post-busy input cooldown
// (0x11f0) has elapsed.
BOOL Player_IsAttackTriggered(char* player) {
    enum {
        PAD_BUTTON_B = 0x200,
        PLAYER_BUTTON_LOCKOUT = 0x456,
        PLAYER_PAD_INDEX = 0x11ec,
        PLAYER_INPUT_COOLDOWN = 0x11f0
    };

    if (!padActive5(player)) {
        return 0;
    }
    if (fn_8022B244()) {
        return 0;
    }
    if (U8(player, PLAYER_BUTTON_LOCKOUT) != 0) {
        return 0;
    }
    if (S32(player, PLAYER_INPUT_COOLDOWN) > 0) {
        return 0;
    }
    return Pad_GetTriggeredButtons(gPadState, PlayerIndexToPadChannel(S32(player, PLAYER_PAD_INDEX)), PAD_BUTTON_B) != 0;
}
#define PAD_BTN(addr, fn) \
    u32 fn_##addr(char* p, u32 mask) { \
        return !padActive(p) ? 0 : fn(gPadState, PlayerIndexToPadChannel(S32(p, 0x11ec)), mask); \
    }
#define PAD_AXIS(addr, fn) \
    f32 fn_##addr(char* p) { \
        return !padActive(p) ? 0.0f : fn(gPadState, PlayerIndexToPadChannel(S32(p, 0x11ec))); \
    }
u32 fn_80246904(char* p, u32 mask) {
    return !padActive5(p) ? 0 : Pad_GetTriggeredButtonsLastFrame(gPadState, PlayerIndexToPadChannel(S32(p, 0x11ec)), mask);
}
u32 Player_IsButtonHeld(char* p, u32 mask) {
    return !padActive5(p) ? 0 : Pad_GetHeldButtons(gPadState, PlayerIndexToPadChannel(S32(p, 0x11ec)), mask);
}
u32 Player_CheckPadButtons(char* p, u32 mask) {
    return !padActive5(p) ? 0 : Pad_GetTriggeredButtons(gPadState, PlayerIndexToPadChannel(S32(p, 0x11ec)), mask);
}
inline s32 countSharing6(char* p);
f32 fn_80246F28(char* p) {
    return !padActive5(p) ? 0.0f : fn_80309D90(gPadState, PlayerIndexToPadChannel(S32(p, 0x11ec)));
}
f32 fn_8024712C(char* p) {
    return !padActive5(p) ? 0.0f : fn_80309F20(gPadState, PlayerIndexToPadChannel(S32(p, 0x11ec)));
}
f32 fn_80247330(char* p) {
    return !padActive5(p) ? 0.0f : fn_80309FCC(gPadState, PlayerIndexToPadChannel(S32(p, 0x11ec)));
}
s32 fn_80247534(char* p) { return Pad_IsGbaActive(gPadState, PlayerIndexToPadChannel(S32(p, 0x11ec))); }
s32 fn_80247564(char* p) { return fn_8030A3B0(gPadState, PlayerIndexToPadChannel(S32(p, 0x11ec))); }
s32 fn_80247594(char* p, s32 amount) {
    s32 linked = S32(p, 0xd60);
    if (linked >= 0) {
        return fn_80237488(linked);
    }
    if (U8(p, 0x1201) == 1) {
        return 1;
    }
    s32 pool = S32(p, 0xc08);
    if (pool >= amount) {
        S32(p, 0xc08) = pool - amount;
        U8(p, 0x1201) = 1;
        return 1;
    }
    if (pool > 0) {
        S32(p, 0xc08) = 0;
        U8(p, 0x1201) = 1;
        return 1;
    }
    U8(p, 0x1202) = 1;
    return 0;
}

void ResumeStageMusic(void);
inline s32 timer476(char* p) {
 s32 linked = S32(p, 0xd60);
 if (linked >= 0) return fn_8023C36C(linked);
 return S32(p, 0x48c);
}
inline s32 counter476(char* p) {
 s32 linked = S32(p, 0xd60);
 if (linked >= 0) return fn_8023BEA8(linked);
 return S32(p, 0xbc0);
}
inline BOOL owner476(char* p) {
 if (!(U8(gGameContext, 0x82) & (u8)(1 << S32(p, 4))) && S32(p, 0xd60) < 0) return 1;
 s32 me;
 if (getMode5(p, me) == 4) {
  s32 a = linkIdx(p);
  return a != linkRank2(p);
 }
 return ((u32)S32(p, 0xd60) >> 31) ^ 1;
}
inline bool resetState476(char* p) {
 if (!Player_CanRequestState(p, 0)) return false;
 if (!(U8(gGameContext, 0x82) & (u8)(1 << S32(p, 4))) && S32(p, 0xd60) < 0) {
  S32(p, 0x1244) = 1;
 } else if (U8(p, 0x434) != 0) {
  if (S32(p, 0x1240) == 2) return false;
  S32(p, 0x1244) = 2;
 } else {
  S32(p, 0x1244) = 0;
 }
 U8(p, 0x124c) = 1;
 if (S32(p, 0xd60) < 0 && U8(p, 0xcfe) == 1 && S32(p, 0x1244) != 0) U8(p, 0xcfe) = 0;
 return true;
}

// Updates the player's timed state and resumes stage music after all players' timers expire.
void fn_8024762C(char* player) {
    if (fn_8022AF5C()) {
        if (U8(player, 0xce8) == 0 && S32(player, 0x1240) != 0xb) {
            if (changeState(player, 0xb, 1)) {
                U8(player, 0xbd4) = 1;
            }
        }
        if (S32(player, 0xd60) >= 0) {
            return;
        }
        if (S32(player, 0xbc0) > 0) {
            S32(player, 0xbc0) -= 1;
        }
        return;
    }
    if (U8(player, 0x454) != 0) {
        return;
    }
    bool stateBlocked;
    if (!(u8)owner476(player)) {
        stateBlocked = S32(player, 0x1240) == 0x1b || S32(player, 0x1244) == 0x1b;
    } else {
        stateBlocked = ((bool (*)(s32))fn_80233EDC)(ResolveLinkedPlayerIndex(S32(player, 0x4)));
    }
    if (stateBlocked) {
        return;
    }
    if (U8(player, 0xce8) != 0) {
        return;
    }
    if (S32(player, 0xd60) < 0) {
        if (S32(player, 0x48c) > 0) {
            S32(player, 0x48c) -= 1;
            if (U8(player, 0x491) == 1) {
                S32(player, 0x48c) = 1;
            }
        }
        if (S32(player, 0x48c) == 0) {
            S32(player, 0xbc0) = 0;
        } else if (S32(player, 0xbc0) > 0) {
            S32(player, 0xbc0) -= 1;
        }
    } else {
        s32 linkedTimer = timer476(player);
        if (linkedTimer > 0 && S32(player, 0x48c) == 0) {
            U8(player, 0x490) = 1;
        }
        S32(player, 0x48c) = timer476(player);
        S32(player, 0xbc0) = counter476(player);
    }
    s32 remainingFrames = timer476(player);
    if (remainingFrames > 0 && S32(player, 0x1240) != 0xb) {
        if (Player_CanRequestState(player, 0xb)) {
            S32(player, 0x1244) = 0xb;
            U8(player, 0x124c) = 1;
            U8(player, 0x124d) = 1;
            if (S32(player, 0xd60) < 0 && U8(player, 0xcfe) == 1 && S32(player, 0x1244) != 0) {
                U8(player, 0xcfe) = 0;
            }
        }
    } else if (timer476(player) == 0 && S32(player, 0x1240) == 0xb) {
        if (resetState476(player) && U8(player, 0xbd4) == 0) {
            SpawnParticleEffect(S32(player, 0x3b4), player + 8, lbl_80540030, 0x503, 1, 1, 0, 0, 1);
        }
    }
    if ((U8(gGameContext, 0x82) & (u8)(1 << S32(player, 0x4))) && S32(gSoundMgr, SOUND_CURRENT_BGM) == 0x1000019) {
        s32 playerIndex;
        for (playerIndex = 0; playerIndex < 4; playerIndex++) {
            if (fn_8023C36C(playerIndex) > 0) {
                return;
            }
        }
        ResumeStageMusic();
    }
}

// Puts the player in timed state 0xB: (re)starts its timer at +0x48C (720 frames in
// adventure mode, 360 otherwise) and requests the state, starting its music when the
// timer was idle. Returns whether the state was started or refreshed.
BOOL Player_StartTimedState(char* player) {
    s32 linked;
    s32 idx;
    s32 mode;
    s32 n;
    s32 i;

    if (fn_8022AF5C()) {
        S32(player, 0xbc0) = 0x3c;
        return 1;
    }
    if (fn_8022ADFC()) {
        return 0;
    }
    // already in the state: only refresh the timer
    if (S32(player, 0x1240) == 0xb) {
        if (U8(gGameContext, 0x7f) != 0) {
            S32(player, 0x48c) = 0x2d0;
        } else {
            S32(player, 0x48c) = 0x168;
        }
        S32(player, 0xbc0) = 0x3c;
        return 1;
    }
    if (!Player_CanRequestState(player, 0xb)) {
        return 0;
    }
    mode = getMode3(player);
    if (mode == 4) {
        Player_SetFormation(player, 5, 1);
    }
    mode = getMode2(player);
    if (mode == 4) {
        return 0;
    }
    if (S32(player, 0x48c) == 0) {
        U8(player, 0x490) = 1;
    }
    if (U8(gGameContext, 0x7f) != 0) {
        S32(player, 0x48c) = 0x2d0;
    } else {
        S32(player, 0x48c) = 0x168;
    }
    // not linked to another player
    if (S32(player, 0xd60) < 0) {
        if (Player_CanRequestState(player, 0xb)) {
            S32(player, 0x1244) = 0xb;
            U8(player, 0x124c) = 1;
            U8(player, 0x124d) = 1;
            if (S32(player, 0xd60) < 0 && U8(player, 0xcfe) == 1 && S32(player, 0x1244) != 0) {
                U8(player, 0xcfe) = 0;
            }
        }
        if (U8(player, 0x490) == 1) {
            PlayTimedStateMusic();
        }
    }
    return 1;
}

FWD(80247B9C, 8023BEA8, 0xbc0)
FWD(80247BD4, 8023C36C, 0x48c)
void fn_80247F0C(char* p) {
    if (S32(p, 0xc9c) > 0) {
        S32(p, 0xc9c)--;
        return;
    }
    if (F32(p, 0xc8c) < 1.0f) {
        F32(p, 0xc8c) += lbl_80540038;
        if (F32(p, 0xc8c) >= 1.0f) {
            F32(p, 0xc8c) = 1.0f;
        }
    }
}
void fn_80247F58(char* p) {
    s32 linked = S32(p, 0xd60);
    if (linked >= 0 && fn_80236B50(linked)) {
        if (Player_CanRequestState(p, 0x33)) {
            fn_80272160(p, 0, p + 0x8, 0x12);
        }
    } else if (fn_80239D38() && U8(p, 0xd34) == 0 && Player_CanRequestState(p, 0x33)) {
        fn_80272160(p, 0, p + 0x8, 0x12);
    }
}

extern "C" s32 ResolveLinkedPlayerIndex(s32);
extern "C" f32* fn_8023E32C(s32);
extern "C" f32* fn_8023E4E4(s32, s32);
extern "C" u8 fn_8023E45C(s32, s32);
extern "C" s32 fn_80234004(s32);
extern "C" u8 fn_8023ED8C(s32);
extern "C" u8 fn_8022F478(s32);
extern "C" s32 fn_8023ECF0(s32);
extern "C" void fn_8023105C(void);
extern "C" void fn_802310F8(s32);
extern "C" void fn_802382D0(s32, s32);
extern "C" u8 fn_802DCD0C(void*);
extern "C" void PlayPlayerSoundByIndex(s32, s32);
extern "C" void fn_80238244(s32);
extern "C" s32 Game_CountActivePlayers(void*);
// Change the shared player formation and resync positions and trail history when leaving a linked formation.
void Player_SetFormation(char* player, s32 formation, s32 playFeedback) {
    s32 index;
    s32 sharingCount = countSharing3(player);
    if (sharingCount > 1 && U8(player, 0x1216) != 1 && U8(player, 0xcfe) != 1 &&
        (U8(gGameContext, 0x7e) == 0 || U8(player, 0xcfe) != 1)) {
        s32 leaderRoom = GetPlayerRoom(ResolveLinkedPlayerIndex(S32(player, 4)));
        u8 (*roomData)[0x10000] = (u8(*)[0x10000])GetAreaManager();
        if (roomData[1][leaderRoom + 0x31df] != 0 && formation != 4) {
            formation = 5;
        }
        if (Game_CountActivePlayers(gGameContext) == 2 || Game_CountActivePlayers(gGameContext) == 3) {
            if (formation == 2) {
                formation = 1;
            } else if (formation == 3) {
                formation = 0;
            }
        }
        if ((u8)playFeedback == 1 && (u8)Player_HasCarryAttachment(player)) {
            if (S32(player, 0x120c) != 4) {
                return;
            }
            switch (formation) {
            case 5:
                break;
            default:
                return;
            }
        }
        if (U8(player, 0x1214) == 0 && S32(player, 0x120c) == formation) {
            return;
        }
        {
            if (playerSelected(player) && formation != 4 &&
                S32(player, 0x120c) == 4) {
                s32 linkIndex = linkIdx(player);
                if (linkIndex != 0) {
                    f32* leaderPosition = GetPlayerPosition(ResolveLinkedPlayerIndex(S32(player, 4)));
                    s32 targetRoom = GetPlayerRoom(ResolveLinkedPlayerIndex(S32(player, 4)));
                    if (!(u8)fn_8030B110(PTR(player, 0xbec), targetRoom, *(JGeometry::TVec3<f32>*)leaderPosition)) {
                        s32 previousRoom = S32(player, 0x3b4);
                        S32(player, 0x3b4) = GetPlayerRoom(ResolveLinkedPlayerIndex(S32(player, 4)));
                        S32(player, 0xce0) = previousRoom;
                        S32(player, 0xce4) = S32(player, 0x3b4);
                        if (S32(player, 0x3b4) >= 8 && previousRoom < 8) {
                            f32* leaderEntryPosition = fn_8023E32C(ResolveLinkedPlayerIndex(S32(player, 4)));
                            F32(player, 0xcb0) = leaderEntryPosition[0];
                            F32(player, 0xcb4) = leaderEntryPosition[1];
                            F32(player, 0xcb8) = leaderEntryPosition[2];
                        }
                        f32* targetPosition = GetPlayerPosition(ResolveLinkedPlayerIndex(S32(player, 4)));
                        F32(player, 0x8) = targetPosition[0];
                        F32(player, 0xc) = targetPosition[1];
                        F32(player, 0x10) = targetPosition[2];
                        F32(player, 0x2c) = F32(player, 0x8);
                        F32(player, 0x30) = F32(player, 0xc);
                        F32(player, 0x34) = F32(player, 0x10);
                        V3(player, 0xcbc) = V3(player, 0x8);
                        V3(player, 0xd1c) = V3(player, 0xcbc);
                    }
                    PlayerTrail* trail = (PlayerTrail*)player;
                    for (index = 0; index < 0x31; index++) {
                        f32* trailPosition = fn_8023E4E4(ResolveLinkedPlayerIndex(S32(player, 4)), 0);
                        trail->pos[index].x = trailPosition[0];
                        trail->pos[index].y = trailPosition[1];
                        trail->pos[index].z = trailPosition[2];
                        trail->onGround[index] = fn_8023E45C(ResolveLinkedPlayerIndex(S32(player, 4)), 0);
                    }
                    if (!fn_802DCD0C(GetAreaManager())) {
                        U8(player, 0x1216) = 1;
                    }
                }
            }
            for (index = 0; index < 4; index++) {
                if (isSamePlayerGroup(S32(player, 4), index) && fn_8023ED8C(index) &&
                    (fn_8022F478(index) || (S32(player, 0x120c) == 4 && formation != 4))) {
                    fn_8023ECF0(index);
                    fn_8023105C();
                    fn_802310F8(index);
                }
            }
            S32(player, 0x1210) = S32(player, 0x120c);
            S32(player, 0x120c) = formation;
            S32(player, 0x1224) = 0;
            if (S32(player, 0x120c) != 4) {
                fn_802382D0(S32(player, 4), 0);
            }
            if (playerSelected(player) && (u8)playFeedback == 1) {
                U8(player, 0x121d) = 1;
            }
            if (S32(player, 0xd60) < 0) {
                if (formation == 4) {
                    if ((u8)playFeedback == 1) {
                        PlayPlayerSound(player, 0x10010);
                    }
                    S32(player, 0x123c) = 1;
                } else {
                    if (U8(player, 0x1216) == 0) {
                        if (U8(player, 0x454) != 0) {
                            fn_8024B2E0(player);
                        } else {
                            resetTrail(player);
                        }
                    }
                    if (S32(player, 0x1210) == 4) {
                        for (index = 0; index < 4; index++) {
                            if (isSamePlayerGroup(S32(player, 4), index)) {
                                if ((u8)playFeedback == 1) {
                                    PlayPlayerSoundByIndex(index, 0x10011);
                                }
                                if (IsPlayerLinked(index)) {
                                    fn_80238244(index);
                                }
                            }
                        }
                    } else if ((u8)playFeedback == 1) {
                        if (formation != 5) {
                            PlayPlayerSound(player, 0x20037);
                        }
                        for (index = 0; index < 4; index++) {
                            if (formation == 0) {
                                PlayPlayerSoundByIndex(index, 0x10018);
                            } else if (formation == 1) {
                                PlayPlayerSoundByIndex(index, 0x10019);
                            } else if (formation == 2) {
                                PlayPlayerSoundByIndex(index, 0x10017);
                            } else if (formation == 3) {
                                PlayPlayerSoundByIndex(index, 0x1001a);
                            }
                        }
                    }
                }
            }
        }
    }
}

// Starts the player's area transition and sets its destination just inside the opposite edge.
void fn_802520C0(char* player, s32* direction) {
    if (Player_HasCarryAttachment(player)) return;
    if ((u8)playerSelected(player)) {
        if ((u8)isLinkOwnerTransition(player)) {
            f32* leaderPosition = GetPlayerPosition(ResolveLinkedPlayerIndex(S32(player, TRANSITION_PLAYER_INDEX)));
            F32(player, TRANSITION_X) = leaderPosition[0];
            F32(player, TRANSITION_Y) = leaderPosition[1];
            F32(player, TRANSITION_Z) = leaderPosition[2];
            S32(player, TRANSITION_ROOM) = GetPlayerRoom(ResolveLinkedPlayerIndex(S32(player, TRANSITION_PLAYER_INDEX)));
            F32(player, TRANSITION_PREVIOUS_X) = F32(player, TRANSITION_X);
            F32(player, TRANSITION_PREVIOUS_Y) = F32(player, TRANSITION_Y);
            F32(player, TRANSITION_PREVIOUS_Z) = F32(player, TRANSITION_Z);
        }
        U8(player, TRANSITION_TRAIL_LOCKED) = 0;
        Player_SetFormation(player, TRANSITION_FORMATION, 0);
        U8(player, TRANSITION_TRAIL_LOCKED) = 0;
        if (U8(player, TRANSITION_TRAIL_LOCKED) == 0) {
            if (U8(player, TRANSITION_FIELD_454) != 0) {
                fn_8024B2E0(player);
            } else {
                resetTrail(player);
            }
        }
    } else {
        f32* linkedPosition = GetPlayerPosition(S32(player, TRANSITION_LINK_TARGET));
        F32(player, TRANSITION_X) = linkedPosition[0];
        F32(player, TRANSITION_Y) = linkedPosition[1];
        F32(player, TRANSITION_Z) = linkedPosition[2];
        S32(player, TRANSITION_ROOM) = GetPlayerRoom(S32(player, TRANSITION_LINK_TARGET));
        F32(player, TRANSITION_PREVIOUS_X) = F32(player, TRANSITION_X);
        F32(player, TRANSITION_PREVIOUS_Y) = F32(player, TRANSITION_Y);
        F32(player, TRANSITION_PREVIOUS_Z) = F32(player, TRANSITION_Z);
    }
    if (changeState(player, PLAYER_STATE_AREA_TRANSITION, 1)) {
        F32(player, TRANSITION_START_X) = F32(player, TRANSITION_X);
        F32(player, TRANSITION_START_Y) = F32(player, TRANSITION_Y);
        F32(player, TRANSITION_START_Z) = F32(player, TRANSITION_Z);
        F32(player, TRANSITION_START_Z) = 0.0f;
        F32(player, TRANSITION_END_X) = F32(player, TRANSITION_X);
        F32(player, TRANSITION_END_Y) = F32(player, TRANSITION_Y);
        F32(player, TRANSITION_END_Z) = F32(player, TRANSITION_Z);
        F32(player, TRANSITION_END_Z) = 0.0f;
        if (direction[0] == 1 && direction[1] == 0) {
            char* area = GetAreaManager();
            f32 inset = AREA_TRANSITION_INSET;
            F32(player, TRANSITION_END_X) = inset + F32(area, AREA_BOUNDS_MIN_X);
        } else if (direction[0] == -1 && direction[1] == 0) {
            F32(player, TRANSITION_END_X) = F32(GetAreaManager(), AREA_BOUNDS_MAX_X) - AREA_TRANSITION_INSET;
        } else if (direction[0] == 0 && direction[1] == 1) {
            char* area = GetAreaManager();
            f32 inset = AREA_TRANSITION_INSET;
            F32(player, TRANSITION_END_Y) = inset + F32(area, AREA_BOUNDS_MIN_Y);
        } else if (direction[0] == 0 && direction[1] == -1) {
            F32(player, TRANSITION_END_Y) = F32(GetAreaManager(), AREA_BOUNDS_MAX_Y) - AREA_TRANSITION_INSET;
        }
    }
}

/*
 * Keeps a free-moving player inside the current area's bounds (minus a
 * margin), pushing back on one axis edge per call.
 */
void Player_ClampToAreaBounds(char* player) {
    if (U8(player, 0x454) != 0) {
        return;
    }
    if (Player_HasCarryAttachment(player)) {
        return;
    }
    u8 exempt;
    if ((u8)isLinkOwner3(player)) {
        exempt = fn_80233EDC(ResolveLinkedPlayerIndex(S32(player, 0x4)));
    } else {
        exempt = 0;
        if (S32(player, 0x1240) == 0x1b || S32(player, 0x1244) == 0x1b) {
            exempt = 1;
        }
    }
    if (exempt != 0) {
        return;
    }
    if (S32(player, 0x3b0) > 0) {
        return;
    }
    if (S32(player, 0x3b4) >= 8) {
        return;
    }
    JGeometry::TBox2<f32> bounds;
    bounds = *(JGeometry::TBox2<f32>*)(GetAreaManager() + 0xcc);
    if (F32(player, 0x8) <= lbl_80540070 + bounds.i.x) {
        F32(player, 0x8) = lbl_80540070 + bounds.i.x;
    } else if (F32(player, 0x8) >= bounds.f.x - lbl_80540070) {
        F32(player, 0x8) = bounds.f.x - lbl_80540070;
    } else if (F32(player, 0xc) <= lbl_80540070 + bounds.i.y) {
        F32(player, 0xc) = lbl_80540070 + bounds.i.y;
    } else if (F32(player, 0xc) >= bounds.f.y - lbl_80540070) {
        F32(player, 0xc) = bounds.f.y - lbl_80540070;
    }
}

// Find the direction of a passable room edge the player can exit through.
s32 fn_802527B0(char* player, s32* exitDirection) {
    exitDirection[0] = 0; exitDirection[1] = 0;
    if (!Player_CanRequestState(player, 0x1b)) return 0;
    if (S32(player, 0x1240) == 0x1b) return 0;
    if (U8(player, 0x454) != 0) return 0;
    if (S32(player, 0x3b4) >= 8) return 0;
    if (U8(player, 0x1216) == 1) return 0;
    JGeometry::TVec3<f32> position = V3(player, 0x8);
    if (!Player_HasCarryAttachment(player) && position.z > lbl_80540070) return 0;
    JGeometry::TBox2<f32> roomBounds;
    roomBounds = *(JGeometry::TBox2<f32>*)(GetAreaManager() + 0xcc);
    if (position.x <= lbl_80540078 + roomBounds.i.x) {
        if (U8(gGameContext, 0x7e) != 0 || Player_GetStickXByIndex(S32(player, 0x4)) < sPlayerZeroF || (u8)fn_80225EF4(&position, 0)) {
            JGeometry::TVec2<f32> tilePosition(lbl_80540050 + roomBounds.i.x, position.y);
            u16 tileType = Map_GetTerrainAtPosition(&tilePosition, S32(player, 0x3b4));
            if (tileType == 1 || (tileType == 0x22 && U8(GetAreaManager(), 0x170) == 1)) return 0;
            exitDirection[0] = -1; exitDirection[1] = 0; return 1;
        }
    }
    if (position.x >= roomBounds.f.x - lbl_80540078) {
        if (U8(gGameContext, 0x7e) != 0 || Player_GetStickXByIndex(S32(player, 0x4)) > sPlayerZeroF || (u8)fn_80225EF4(&position, 0)) {
            JGeometry::TVec2<f32> tilePosition(roomBounds.f.x - lbl_80540050, position.y);
            u16 tileType = Map_GetTerrainAtPosition(&tilePosition, S32(player, 0x3b4));
            if (tileType == 1 || (tileType == 0x22 && U8(GetAreaManager(), 0x170) == 1)) return 0;
            exitDirection[0] = 1; exitDirection[1] = 0; return 1;
        }
    }
    if (position.y <= lbl_80540078 + roomBounds.i.y) {
        if (U8(gGameContext, 0x7e) != 0 || Player_GetStickYByIndex(S32(player, 0x4)) > sPlayerZeroF || (u8)fn_80225EF4(&position, 0)) {
            JGeometry::TVec2<f32> tilePosition(position.x, lbl_80540050 + roomBounds.i.y);
            u16 tileType = Map_GetTerrainAtPosition(&tilePosition, S32(player, 0x3b4));
            if (tileType == 1 || (tileType == 0x22 && U8(GetAreaManager(), 0x170) == 1)) return 0;
            exitDirection[0] = 0; exitDirection[1] = -1; return 1;
        }
    }
    if (position.y >= roomBounds.f.y - lbl_80540078) {
        if (U8(gGameContext, 0x7e) != 0 || Player_GetStickYByIndex(S32(player, 0x4)) < sPlayerZeroF || (u8)fn_80225EF4(&position, 0)) {
            JGeometry::TVec2<f32> tilePosition(position.x, roomBounds.f.y - lbl_80540050);
            u16 tileType = Map_GetTerrainAtPosition(&tilePosition, S32(player, 0x3b4));
            if (tileType == 1 || (tileType == 0x22 && U8(GetAreaManager(), 0x170) == 1)) return 0;
            exitDirection[0] = 0; exitDirection[1] = 1; return 1;
        }
    }
    return 0;
}

#pragma opt_common_subs off
static inline void resetTrailFrom486(char* p,int start) {
    char* q;
    int i=start;
    q=p;
    for(;i<0x31;i++) {
        F32(q,0x38)=F32(p,8);F32(q,0x3c)=F32(p,0xc);F32(q,0x40)=F32(p,0x10);
        if(F32(p,0x10)>0.0f)p[0x284+i]=1;
        else p[0x284+i]=0;
        q+=0xc;
    }
}
static inline void resetGuardedTrail486(char* p) {
    if(U8(p,0x1216)==0) {
        if(U8(p,0x454)!=0)fn_8024B2E0(p);
        else resetTrail(p);
    }
}
void fn_80248604(char* p) {
    if (U8(p, 0x1216) == 0) {
        if (U8(p, 0x454) != 0) {
            fn_8024B2E0(p);
        } else {
            resetTrailFrom486(p, 0);
        }
    }
}
#pragma opt_common_subs reset
inline s32 countSharing2R(char* p, s32& me) {
    s32 c = 0;
    s32 i = c;
    s32 linked;
    for (i = 0; i < 4; i++) {
        if (i == S32(p, 0x4)) {
            c++;
        } else if (IsPlayerLinked(i)) {
            linked = S32(p, 0xd60);
            if (linked >= 0) {
                if (linked == GetPlayerLinkTargetIndex(i)) {
                    c++;
                }
            } else {
                me = S32(p, 0x4);
                if (me == GetPlayerLinkTargetIndex(i)) {
                    c++;
                }
            }
        } else if (i == S32(p, 0xd60)) {
            c++;
        }
    }
    return c;
}
inline s32 getMode2R(char* p, s32& me) {
    if (countSharing2R(p, me) <= 1) {
        return 5;
    }
    s32 linked = S32(p, 0xd60);
    if (linked >= 0) {
        return GetPlayerFormation(linked);
    }
    return S32(p, 0x120c);
}
#pragma opt_lifetimes off
BOOL fn_8024DA64(char* p, s32 anim, u8 flag) {
    if (S32(p, 0x1240) != 0) {
        return 0;
    }
    startAnim(p, anim, flag);
    return 1;
}
#pragma opt_lifetimes reset
s32 Player_GetFormation(const char* p) {
    if (countSharing(p) <= 1) {
        return 5;
    }
    s32 linked = S32(p, 0xd60);
    if (linked >= 0) {
        return GetPlayerFormation(linked);
    }
    return S32(p, 0x120c);
}
s32 fn_80248778(const char* p) {
    s32 n;
    s32 linked = *(const s32*)(p + 0xd60);
    if (linked < 0) {
        return 0;
    }
    n = *(const s32*)(p + 0x4);
    s32 c = 0;
    for (int i = 0; i < n; i++) {
        if (linked == GetPlayerLinkTargetIndex(i)) {
            c++;
        }
    }
    return c + 1;
}
s32 fn_802487FC(const char* p) {
    s32 mode;
    if (countSharing(p) <= 1) {
        mode = 5;
    } else {
        s32 linked = S32(p, 0xd60);
        if (linked >= 0) {
            mode = GetPlayerFormation(linked);
        } else {
            mode = S32(p, 0x120c);
        }
    }
    if (mode == 4) {
        return 1;
    }
    s32 linked;
    s32 c;
    s32 i;
    c = 0;
    for (i = 0; i < 4; i++) {
        if (i == S32(p, 0x4)) {
            c++;
        } else if (IsPlayerLinked(i)) {
            if ((linked = S32(p, 0xd60)) >= 0) {
                if (linked == GetPlayerLinkTargetIndex(i)) {
                    c++;
                }
            } else {
                linked = S32(p, 0x4);
                if (linked == GetPlayerLinkTargetIndex(i)) {
                    c++;
                }
            }
        } else if (i == S32(p, 0xd60)) {
            c++;
        }
    }
    return c;
}
s32 Player_GetGroupMemberCount(const char* p) {
    s32 c;
    s32 i;
    s32 linked;
    c = 0;
    for (i = 0; i < 4; i++) {
        if (i == S32(p, 0x4)) {
            c++;
        } else if (IsPlayerLinked(i)) {
            if ((linked = S32(p, 0xd60)) >= 0) {
                if (linked == GetPlayerLinkTargetIndex(i)) {
                    c++;
                }
            } else {
                linked = S32(p, 0x4);
                if (linked == GetPlayerLinkTargetIndex(i)) {
                    c++;
                }
            }
        } else if (i == S32(p, 0xd60)) {
            c++;
        }
    }
    return c;
}
extern "C" u32 Map_GetTerrainAtPosition(JGeometry::TVec2<f32>*, s32);
extern "C" u32 fn_80226998(JGeometry::TVec2<f32>*, s32);
inline bool inRoomBox(const f32* r, const JGeometry::TVec2<f32>& v) {
    bool in = 0;
    f32 x = v.x;
    f32 y;
    if (x >= r[0] && (y = v.y) >= r[1] && x < r[2] && y < r[3]) {
        in = 1;
    }
    return in;
}
bool fn_80248A24(char* p) {
    bool edge = 0;
    JGeometry::TVec2<f32> v;
    v.x = F32(p, 0x8);
    v.y = F32(p, 0xc);
    while (true) {
        v.y += 8.0f;
        if (!inRoomBox(roomOffset(S32(p, 0x3b4)), v)) {
            v.y = roomOffset(S32(p, 0x3b4))[3] - 24.0f;
            edge = 1;
            break;
        }
        Map_GetTerrainAtPosition(&v, S32(p, 0x3b4));
        if ((u16)fn_80226998(&v, S32(p, 0x3b4)) == 0x231) {
            break;
        }
    }
    v.y += 24.0f;
    if (fn_8026E5F8(p, &v)) {
        U8(p, 0x43f) = 1;
        if (edge == 1) {
            U8(p, 0x440) = 1;
        }
        return 1;
    }
    return 0;
}
bool fn_80248B9C(char* p) {
    bool edge = 0;
    JGeometry::TVec2<f32> v;
    v.x = F32(p, 0x8);
    v.y = F32(p, 0xc);
    do {
        v.y += 8.0f;
        if (!inRoomBox(roomOffset(S32(p, 0x3b4)), v)) {
            return 0;
        }
    } while ((u16)Map_GetTerrainAtPosition(&v, S32(p, 0x3b4)) != 0x3e);
    while (true) {
        v.y += 8.0f;
        if (!inRoomBox(roomOffset(S32(p, 0x3b4)), v)) {
            v.y = roomOffset(S32(p, 0x3b4))[3] - 24.0f;
            edge = 1;
            break;
        }
        if ((u16)fn_80226998(&v, S32(p, 0x3b4)) == 0x231) {
            break;
        }
    }
    v.y += 24.0f;
    if (fn_8026E5F8(p, &v)) {
        U8(p, 0x43f) = 1;
        if (edge == 1) {
            U8(p, 0x440) = 1;
        }
        F32(p, 0x444) = 0.0f;
        return 1;
    }
    return 0;
}
void fn_80248DAC(char* p) { U8(p, 0x121e) = 0; }
void fn_80248DB8(char* p) {
    U8(p, 0x1217) = 0;
    S32(p, 0x1218) = 3;
}
void fn_80248DCC(char* p) { S32(p, 0x1238) = 0xb4; }
void fn_80248DD8(char* p) {
    U8(p, 0x1214) = 1;
    if (S32(p, 0xd60) >= 0) {
        U8(p, 0x1215) = 1;
        f32* v = GetPlayerPosition(S32(p, 0xd60));
        F32(p, 0x8) = v[0];
        F32(p, 0xc) = v[1];
        F32(p, 0x10) = v[2];
        changeState(p, 3, 0);
    }
    S32(p, 0x1224) = 0;
    U8(p, 0x1217) = 0;
}
void fn_80248E94(char* p, u8 on) {
    if (on != 1 && U8(p, 0x121e) != 1 && S32(p, 0xbac) <= 0 && (on != 0 || !fn_8022AF5C())) {
        if (on == 1) {
            for (s32 i = 0; i < 4; i++) {
                if (((u8(*)(s32, s32))isSamePlayerGroup)(S32(p, 0x4), i) && IsPlayerCarrying(i)) {
                    return;
                }
            }
        }
        for (s32 i = 0; i < 4; i++) {
            if (((u8(*)(s32, s32))isSamePlayerGroup)(S32(p, 0x4), i) && Player_IsBeingCarried(i)) {
                return;
            }
        }
        U8(p, 0x1214) = on;
        if (U8(p, 0x1214) == 0) {
            U8(p, 0x1215) = 0;
        } else {
            changeState(p, 3, 0);
        }
        U8(p, 0x1217) = 0;
    }
}
void Player_ReleaseHeld(char* p) {
    void* base = GetActorPool();
    char* found = (char*)ActorPool_GetByHandle(base, S32(p, 0x1230));
    if (found != 0) {
        U8(found, 0x11c) = 0;
        S32(p, 0x1230) = -1;
    } else if (U8(p, 0x121f) == 1) {
        U8(p, 0x121f) = 0;
        if (S32(p, 0x11f0) < 5) {
            S32(p, 0x11f0) = 5;
        }
    }
}
u8 GetBusyLocked(char* p) { return U8(p, 0x121f); }
void ClearBusyLocked(char* p) {
    if (U8(p, 0x121f) != 1) return;
    U8(p, 0x121f) = 0;
    if (S32(p, 0x11f0) >= 5) return;
    S32(p, 0x11f0) = 5;
}
void SetBusyLocked(char* p) { U8(p, 0x121f) = 1; }

extern "C" u8 Players_GetField_0x454(s32);
extern "C" u8 fn_8023E98C(s32);
extern "C" s32 fn_8023EC54(s32);
extern "C" u8 fn_8022DEAC(s32);
extern "C" u8 fn_8022D75C(s32);
extern "C" u8 fn_80235274(s32);
extern "C" u8 fn_80234CF8(s32);
extern "C" u8 fn_80234C5C(s32);
extern "C" u8 fn_80235744(s32);
extern "C" u8 fn_802353AC(s32);
extern "C" u8 fn_80234E30(s32);
extern "C" char* fn_8008E328(s32);
extern "C" void fn_80134FE0(void*, s32);
extern const f32 lbl_80540044;
#pragma opt_lifetimes off
inline s32 countSharing7Into(char* p, s32& linked, s32& owner, s32& count, s32& i) {
    count = 0;
    for (i = 0; i < 4; ++i) {
        if (i == S32(p, 4)) count++;
        else if (IsPlayerLinked(i)) {
            linked = S32(p, 0xd60);
            if (linked >= 0) {
                if (linked == GetPlayerLinkTargetIndex(i)) count++;
            } else {
                owner = S32(p, 4);
                if (owner == GetPlayerLinkTargetIndex(i)) count++;
            }
        } else if (i == S32(p, 0xd60)) count++;
    }
    return count;
}
// The direct count and the mode check allocate their loop locals in different orders.
inline s32 countSharing7(char* p, s32& linked) {
    s32 owner, count, i;
    return countSharing7Into(p, linked, owner, count, i);
}
inline s32 countModeSharing7(char* p, s32& linked) {
    s32 count, i, owner;
    return countSharing7Into(p, linked, owner, count, i);
}
inline s32 getMode7(char* p, s32& linked) {
    if (countModeSharing7(p, linked) <= 1) return 5;
    s32 target = S32(p, 0xd60);
    if (target >= 0) return GetPlayerFormation(target);
    return S32(p, 0x120c);
}
inline s32 countSharing8(char* p, s32& me, s32& c, s32& i) {
    s32 linked;
    c = 0;
    for (i = 0; i < 4; i++) {
        if (i == S32(p, 0x4)) {
            c++;
        } else if (IsPlayerLinked(i)) {
            if ((linked = S32(p, 0xd60)) >= 0) {
                if (linked == GetPlayerLinkTargetIndex(i)) {
                    c++;
                }
            } else {
                me = S32(p, 0x4);
                if (me == GetPlayerLinkTargetIndex(i)) {
                    c++;
                }
            }
        } else if (i == S32(p, 0xd60)) {
            c++;
        }
    }
    return c;
}
inline s32 getMode8(char* p, s32& me, s32& c, s32& i) {
    s32 linked;
    if (countSharing8(p, me, c, i) <= 1) {
        return 5;
    }
    if ((linked = S32(p, 0xd60)) >= 0) {
        return GetPlayerFormation(linked);
    }
    return S32(p, 0x120c);
}
inline s32 linkRank8(char* p) {
    s32 l;
    s32 i;
    s32 c;
    if (S32(p, 0xd60) < 0) {
        return 0;
    }
    c = 0;
    for (i = 0; i < S32(p, 0x4); i++) {
        l = S32(p, 0xd60);
        if (l == GetPlayerLinkTargetIndex(i)) {
            c++;
        }
    }
    return c + 1;
}
// padActive6, with the count's variables shared with the turn check.
inline bool padActive8(char* p) {
    s32 me;
    s32 c;
    s32 i;
    bool ok;
    if (U8(p, 0xc80) == 0) {
        ok = false;
    } else if (U8(p, 0xcee) != 0) {
        ok = false;
    } else if (U8(p, 0x1215) != 0) {
        ok = false;
    } else if (U8(p, 0xca0) == 0) {
        ok = false;
    } else if (U8(p, 0xce9) == 0) {
        ok = false;
    } else {
        ok = true;
    }
    if (!ok) {
        return false;
    }
    if ((getMode8(p, me, c, i) == 4 && (me = linkIdx(p)) != linkRank8(p)) || U8(p, 0x11ea) == 0) {
        return false;
    }
    return true;
}
extern "C" void fn_802490A8(char* p) {
    if (S32(p, 0x1220) > 0) return;

    s32 linked;
    s32 player = S32(p, 4);
    if (getMode7(p, linked) == 4) player = ResolveLinkedPlayerIndex(S32(p, 4));
    if (Players_GetField_0x454(player)) return;
    if (fn_80236B50(player)) return;
    if (GetPlayerPosition(player)[2] > sPlayerZeroF) return;
    if (Player_IsBeingCarried(player)) return;
    for (s32 i = 0; i < 4; ++i) {
        if (!((u8(*)(s32, s32))isSamePlayerGroup)(S32(p, 4), i)) continue;
        if (fn_8023E98C(i) && !((u8(*)(s32, s32))isSamePlayerGroup)(i, fn_8023EC54(i))) return;
        if (fn_8022DEAC(i) && getMode7(p, linked) != 4) return;
        if (fn_8022D930(i)) return;
        if (fn_8022D894(i)) return;
        if (fn_8022D75C(i)) return;
        if (fn_80235274(i)) return;
        if (fn_80234CF8(i)) return;
        if (fn_80234C5C(i)) return;
        if (fn_80235744(i)) return;
        if (fn_802353AC(i)) return;
        if (fn_80233EDC(i)) return;
        if (fn_80234E30(i)) return;
    }
    if (U8(gGameContext, 0x7e) && U8(p, 0xcfe) == 1) return;
    if (fn_8022AF5C()) return;
    if (U8(p, 0x121e) == 1) return;

    char* stick = fn_8008E328(PlayerIndexToPadChannel(S32(p, 0x11ec)));
    if (S32(p, 0xd60) < 0 && countSharing7(p, linked) >= 2 && PADF(Pad_GetTriggeredButtons, 0x40)) {
        if (getMode7(p, linked) == 5) {
            if (!U8(gGameContext, 0x7e)) fn_80134FE0(gGameContext, 1);
            S32(p, 0x1230) = Actor_CreateByID(GetActorPool(), 'FORM', PTR(p, 0x3b4), p + 8, S32(p, 4) & 3, -1, -1);
        } else {
            Player_SetFormation(p, 5, 1);
        }
        return;
    }
    if (!roomEnabled(p) && (!padActive8(p) ? 0 : PADF(Pad_GetHeldButtons, 0x40))) {
        if ((!padActive6(p) ? 0 : PADF(Pad_GetTriggeredButtons, 8)) &&
            !(!padActive6(p) ? 0 : PADF(Pad_GetHeldButtons, 1)) &&
            !(!padActive6(p) ? 0 : PADF(Pad_GetHeldButtons, 2))) {
            Player_SetFormation(p, 2, 1);
            return;
        }
        if ((!padActive6(p) ? 0 : PADF(Pad_GetTriggeredButtons, 1)) &&
            !(!padActive6(p) ? 0 : PADF(Pad_GetHeldButtons, 8)) &&
            !(!padActive6(p) ? 0 : PADF(Pad_GetHeldButtons, 4))) {
            Player_SetFormation(p, 3, 1);
            return;
        }
        if ((!padActive6(p) ? 0 : PADF(Pad_GetTriggeredButtons, 4)) &&
            !(!padActive6(p) ? 0 : PADF(Pad_GetHeldButtons, 1)) &&
            !(!padActive6(p) ? 0 : PADF(Pad_GetHeldButtons, 2))) {
            Player_SetFormation(p, 1, 1);
            return;
        }
        if ((!padActive6(p) ? 0 : PADF(Pad_GetTriggeredButtons, 2)) &&
            !(!padActive6(p) ? 0 : PADF(Pad_GetHeldButtons, 8)) &&
            !(!padActive6(p) ? 0 : PADF(Pad_GetHeldButtons, 4))) {
            Player_SetFormation(p, 0, 1);
            return;
        }
    }
    bool blocked = false;
    for (s32 i = 0; i < 4; ++i) {
        if (((u8(*)(s32, s32))isSamePlayerGroup)(S32(p, 4), i) && fn_8022DEAC(i)) {
            blocked = true;
            break;
        }
    }
    if (!(u8)Pad_IsGbaActive(gPadState, PlayerIndexToPadChannel(S32(p, 0x11ec))) && stick && !blocked &&
        F32(stick, 0x60) > lbl_80540044) {
        s16 angle = *(s16*)(stick + 0x64);
        if (angle < -0x7000 || angle >= 0x7000) Player_SetFormation(p, 2, 1);
        else if (angle >= -0x5000 && angle < -0x3000) Player_SetFormation(p, 3, 1);
        else if (angle >= -0x1000 && angle < 0x1000) Player_SetFormation(p, 1, 1);
        else if (angle >= 0x3000 && angle < 0x5000) Player_SetFormation(p, 0, 1);
    }
}
#pragma opt_lifetimes reset
bool fn_8024AFF8(char* p) {
    if (U8(p, 0xce8) == 1) {
        return 0;
    }
    if (S32(p, 0x1240) == 0x49) {
        U8(p, 0x124d) = 0;
        if (!Player_CanRequestState(p, 0)) {
            return 0;
        }
        u8 bit = 1 << S32(p, 0x4);
    if (!(U8(gGameContext, 0x82) & bit) && S32(p, 0xd60) < 0) {
            S32(p, 0x1244) = 1;
        } else if (U8(p, 0x434) != 0) {
            if (S32(p, 0x1240) == 2) {
                return 0;
            }
            S32(p, 0x1244) = 2;
        } else {
            S32(p, 0x1244) = 0;
        }
        U8(p, 0x124c) = 1;
        if (S32(p, 0xd60) < 0 && U8(p, 0xcfe) == 1 && S32(p, 0x1244) != 0) {
            U8(p, 0xcfe) = 0;
        }
        return 1;
    }
    return 0;
}
bool fn_8024B108(char* p, s32 a) {
    if (fn_80270C88(p)) {
        return 0;
    }
    if (changeState(p, 0x49, 1)) {
        S32(p, 0x1178) = a;
        char* act = getActor(S32(p, 0x1230));
        if (act != NULL) {
            U8(act, 0x11c) = 0;
            S32(p, 0x1230) = -1;
        } else if (U8(p, 0x121f) == 1) {
            U8(p, 0x121f) = 0;
            if (S32(p, 0x11f0) < 5) {
                S32(p, 0x11f0) = 5;
            }
        }
        Player_SetFormation(p, 4, 0);
        DELETE_JPA(p, 0x1388);
        return 1;
    }
    return 0;
}
BOOL fn_8024B24C(char* p) {
    char* sub = (char*)PTR(p, 0xbf0);
    BOOL r = 0;
    if (U8(sub, 0x98) != 0 || U8(sub, 0x99) != 0) r = 1;
    return r;
}
void fn_8024B274(char* p, s32 v) { SetField_0x98(PTR(p, 0xbf0), v); }
void Player_GetCollisionProbePosition(char* p, s32 idx, void* out) { fn_8026942C(PTR(p, 0xbf0), idx, out); }
s32 fn_8024B2BC(char* p) { return fn_8026947C(PTR(p, 0xbf0)); }

inline s32 getLinkedPlayer(const char* p) { return S32(p, 0xd60); }
inline void countIfLinkedTo(const char* p, s32 i, s32& c) {
    s32 linked = getLinkedPlayer(p);
    if (linked >= 0) {
        if (linked == GetPlayerLinkTargetIndex(i)) c++;
    } else {
        s32 me = S32(p, 0x4);
        if (me == GetPlayerLinkTargetIndex(i)) c++;
    }
}
inline void setTrailPos(PlayerTrail* t, int i, const TrailPos& v) {
    t->pos[i].x = v.x;
    t->pos[i].y = v.y;
    t->pos[i].z = v.z;
}
inline s32 countSharingNested(const char* p) {
    s32 c;
    s32 i;
    c = 0;
    for (i = 0; i < 4; i++) {
        if (i == S32(p, 0x4)) c++;
        else if (IsPlayerLinked(i)) countIfLinkedTo(p, i, c);
        else if (i == S32(p, 0xd60)) c++;
    }
    return c;
}

void fn_8024B2E0(char* p) {
    s32 k;
    s32 j;
    TrailPos s;

    if (U8(p, 0x1216) != 0) {
        return;
    }
    PlayerTrail* tr = (PlayerTrail*)p;
    if (S32(p, 0xd60) >= 0) {
        for (int i = 0; i < 0x31; i++) {
            tr->pos[i].x = F32(p, 0x32c);
            tr->pos[i].y = F32(p, 0x330);
            tr->pos[i].z = F32(p, 0x334);
            tr->onGround[i] = 0;
        }
        return;
    }
    if (countSharingNested(p) <= 1) {
        for (int i = 0; i < 0x31; i++) {
            tr->pos[i].x = F32(p, 0x32c);
            tr->pos[i].y = F32(p, 0x330);
            tr->pos[i].z = F32(p, 0x334);
        }
    } else {
        s = V3(p, 0x8);
        k = 1;
        j = S32(p, 0x4) + 1;
        while (k < countSharingNested(p)) {
            while (!isSamePlayerGroup(S32(p, 0x4), j)) {
                if (j >= 4) {
                    break;
                }
                j++;
            }
            if (j >= 4) {
                break;
            }
            {
                TrailPos* nxt = (TrailPos*)GetPlayerPosition(j);
                f32 nx = nxt->x;
                f32 ny = nxt->y;
                f32 nz = nxt->z;
                for (int t = 0; t < 12; t++) {
                    JGeometry::TVec3<f32> w = JGeometry::TVec3<f32>(
                        s.x * (f32)(12 - t) / 12.0f + nx * (f32)t / 12.0f,
                        s.y * (f32)(12 - t) / 12.0f + ny * (f32)t / 12.0f,
                        s.z * (f32)(12 - t) / 12.0f + nz * (f32)t / 12.0f);
                    setTrailPos(tr, (k - 1) * 12 + t, w);
                }
                s.x = nx;
                s.y = ny;
                s.z = nz;
            }
            k++;
            j++;
        }
        for (int i = (countSharingNested(p) - 1) * 12; i < 0x31; i++) {
            tr->pos[i].x = s.x;
            tr->pos[i].y = s.y;
            tr->pos[i].z = s.z;
        }
    }
    for (int i = 0; i < 0x31; i++) {
        if (tr->pos[i].z > sPlayerZeroF) {
            tr->onGround[i] = 1;
        } else {
            tr->onGround[i] = 0;
        }
    }
}

void fn_8024B9E8(PlayerTrail* t) {
    if (U8(t, 0x1216) != 0) {
        return;
    }
    for (int i = 0x30; i > 0; i--) {
        t->pos[i] = t->pos[i - 1];
        t->onGround[i] = t->onGround[i - 1];
    }
    t->pos[0] = *(JGeometry::TVec3<f32>*)&t->x;
    t->onGround[0] = U8(PTR(t, 0xbf0), 0xb4);
}
void fn_8024BAEC(char* p) {
    if (U8(p, 0x1216) != 0) return;
    if (U8(p, 0x454) != 0) { fn_8024B2E0(p); return; }
    PlayerTrail* t = (PlayerTrail*)p;
    for (int i = 0; i < 0x31; i++) {
        t->pos[i].x = t->x;
        t->pos[i].y = t->y;
        t->pos[i].z = t->z;
        if (t->z > 0.0f) t->onGround[i] = true;
        else t->onGround[i] = false;
    }
}
void fn_8024BB88(char* p) { U8(p, 0xced) = 1; }
s32 fn_8024BB94(char* p) {
    if (U8(p, 0xce8) != 0) {
        return S32(p, 0xcf4);
    }
    return 0;
}
u8 PlayerMgr_HasAnyStatusFlagSet(s32);
s32 GetPlayerRoom(s32);
JGeometry::TVec3<f32>* fn_8023A478(s32);
inline s32 getRoom(char* p) { return S32(p, 0x3b4); }
void fn_8024BBB8(char* p) {
    if (fn_80270C88(p)) {
        return;
    }
    if (S32(p, 0x1240) == 0x3f || S32(p, 0x1240) == 0xc) {
        return;
    }
    if (U8(p, 0xb9a) == 0 && U8(p, 0xcf0) == 0 && S32(p, 0x1240) != 0x3c && S32(p, 0x1244) != 0x3c) {
        for (s32 i = 0; i < 4; i++) {
            if (!isSamePlayerGroup(S32(p, 0x4), i) && PlayerMgr_HasAnyStatusFlagSet(i) && getRoom(p) == GetPlayerRoom(i)) {
                f32 range = 50.0f;
                if (fn_8022B244()) {
                    range = 80.0f;
                } else if (fn_8023725C(i) >= 2) {
                    range *= 2.0f;
                }
                JGeometry::TVec3<f32> e;
                JGeometry::TVec3<f32> d(*fn_8023A478(i));
                d -= V3(p, 0x8);
                e = d;
                if (JGeometry::TUtil<f32>::sqrt(e.x * e.x + e.y * e.y) < range) {
                    changeState(p, 0x3f, 1);
                    break;
                }
            }
        }
    }
    U8(p, 0xb9d) = 0;
}

extern "C" void ScreenEffects_Start(void* p, s32 room, void* pos, s32 flag);
#pragma opt_lifetimes off
inline s32 countSharing50090R(const char* p, s32& linked, s32& me) {
    s32 c;
    s32 i;
    c = 0;
    for (i = 0; i < 4; i++) {
        if (i == S32(p, 4)) c++;
        else if (IsPlayerLinked(i)) {
            if ((linked = S32(p, 0xd60)) >= 0) {
                if (linked == GetPlayerLinkTargetIndex(i)) c++;
            } else {
                me = S32(p, 4);
                if (me == GetPlayerLinkTargetIndex(i)) c++;
            }
        } else if (i == S32(p,0xd60)) c++;
    }
    return c;
}

// Shows the magnifying lens around the player on the TV while L is held, as long as fewer than two
// players share this player's formation. A player in room 8 is shown at its area offset and one in a
// later room at the position kept at +0xcb0. The menu sound plays on the frame L is pressed.
void Player_UpdateMagnifyingLens(char* player) {
    enum {
        BUTTON_L = 0x40,
        MAGNIFYING_LENS_EFFECT = 5,
        MAGNIFYING_LENS_SOUND = 0x1e
    };
    s32 linkedPlayer;
    if (U8(player, 0x454)) return;
    if (countSharing7(player, linkedPlayer) >= 2) return;
    if (!U8(gGameContext, 0x7f)) return;
    u32 buttonL = !padActive8(player) ? 0 : Pad_GetHeldButtons(gPadState, PlayerIndexToPadChannel(S32(player, 0x11ec)), BUTTON_L);
    if (!buttonL) return;
    if (S32(player, 0x3b4) < 8) {
        ScreenEffects_Start(PTR(gGraphicsMgr, 0x30), S32(player, 0x3b4), player + 8, MAGNIFYING_LENS_EFFECT);
    } else if (S32(player, 0x3b4) == 8) {
        JGeometry::TVec3<f32> tvPos;
        tvPos.x = F32(player, 8);
        tvPos.y = F32(player, 0xc);
        tvPos.z = F32(player, 0x10);
        char* areaManager = GetAreaManager();
        tvPos.add(JGeometry::TVec3<f32>(F32(areaManager, 0xcc), F32(areaManager, 0xd0), sPlayerZeroF));
        ScreenEffects_Start(PTR(gGraphicsMgr, 0x30), 0, &tvPos, MAGNIFYING_LENS_EFFECT);
    } else {
        ScreenEffects_Start(PTR(gGraphicsMgr, 0x30), 0, player + 0xcb0, MAGNIFYING_LENS_EFFECT);
    }
    buttonL = !padActive6(player) ? 0 : Pad_GetTriggeredButtons(gPadState, PlayerIndexToPadChannel(S32(player, 0x11ec)), BUTTON_L);
    if (!buttonL) return;
    // Both calls only read a GBA link flag; the result is ignored.
    if ((u8)Pad_IsGbaActive(gPadState, PlayerIndexToPadChannel(S32(player, 0x11ec)))) fn_8030381C(S32(player, 4));
    if (S32(player, 0x3b4) >= 8) fn_8030381C(S32(player, 4));
    PlayMenuSound(gSoundMgr, MAGNIFYING_LENS_SOUND, (s8)S32(player, 4));
}
u8 Player_GetField_0xce8(char* p) { return U8(p, 0xce8); }
BOOL fn_8024C35C(char* p) { return S32(p, 0x3b4) >= 8 ? 1 : 0; }
JGeometry::TVec3<f32>* fn_8024C378(char* p) {
    if (S32(p, 0x3b4) == 8) {
        char* r = GetAreaManager();
        f32 x = F32(r, 0xcc);
        f32 y = F32(r, 0xd0);
        f32* o = roomOffset(S32(p, 0x3b4));
        f32 ox = o[0];
        f32 oy = o[1];
        JGeometry::TVec3<f32>* src = (JGeometry::TVec3<f32>*)(p + 0x8);
        JGeometry::TVec3<f32>* v = (JGeometry::TVec3<f32>*)(p + 0x1268);
        v->x = src->x;
        v->y = src->y;
        v->z = src->z;
        v->x += x - ox;
        v->y += y - oy;
        return v;
    }
    return (JGeometry::TVec3<f32>*)(p + 0x8);
}
BOOL fn_8024C448(char* p) { return ((u32)S32(p, 0xd40) >> 31) ^ 1; }
u8 fn_8024C458(char* p) { return U8(p, 0xd4c); }
s32 fn_8024C460(char* p, s32 v) {
    if (U8(p, 0xd4c) == 0) return 1;
    if (S32(p, 0xd44) != v) return 1;
    S32(p, 0xd44) = -1;
    S32(p, 0xd3c) = -1;
    U8(p, 0xd4c) = 0;
    U8(p, 0xd4d) = 0;
    if (S32(p, 0xd74) < 3) {
        S32(p, 0xd74) = 3;
    }
    S32(p, 0xd50) = 0x14;
    return 1;
}
BOOL fn_8024C4C4(char* p, s32 id) {
    if (U8(p, 0xd4c) == 1) {
        return 0;
    }
    U8(p, 0xd4c) = 1;
    S32(p, 0xd44) = id;
    U8(p, 0xd4d) = 1;
    char* a = getActor(id);
    if (a == NULL || F32(a, 0xc) < F32(p, 0x8)) {
        Actor_CreateByID(GetActorPool(), 'PEFF', PTR(p, 0x3b4), p + 0x8, (S32(p, 0x4) & 3) | 0x18, -1, -1);
    } else {
        Actor_CreateByID(GetActorPool(), 'PEFF', PTR(p, 0x3b4), p + 0x8, (S32(p, 0x4) & 3) | 0x1c, -1, -1);
    }
    return 1;
}

// Trigger the effect once for the current target, defaulting to the left if it disappeared.
BOOL Player_TryActivateTargetEffect(char* player, s32 targetHandle) {
    const s32 targetLeft = 0x18;
    const s32 targetRight = 0x1C;
    u8 canActivate;

    if ((u8)isLinkOwner3(player)) {
        canActivate = 0;
    } else if (U8(player, 0x1216) == 1) {
        canActivate = 0;
    } else if (U8(player, 0xD4C) == 1) {
        canActivate = 0;
    } else {
        if (S32(player, 0xD44) != targetHandle) {
            canActivate = 0;
        } else {
            canActivate = 1;
        }
    }
    if (!canActivate) {
        return FALSE;
    }

    U8(player, 0xD4C) = 1;
    char* target = getActor(targetHandle);
    if (target == NULL || F32(target, 0xC) < F32(player, 0x8)) {
        Actor_CreateByID(GetActorPool(), 'PEFF', PTR(player, 0x3B4), player + 0x8, (S32(player, 0x4) & 3) | targetLeft, -1, -1);
    } else {
        Actor_CreateByID(GetActorPool(), 'PEFF', PTR(player, 0x3B4), player + 0x8, (S32(player, 0x4) & 3) | targetRight, -1, -1);
    }
    return TRUE;
}

BOOL fn_8024C828(char* p, s32 a) {
    if ((u8)isLinkOwner3(p)) {
        return 0;
    }
    if (U8(p, 0x1216) == 1) {
        return 0;
    }
    if (U8(p, 0xd4c) == 1) {
        return 0;
    }
    return S32(p, 0xd44) == a ? 1 : 0;
}
BOOL fn_8024CA0C(char* p, s32 v) { return S32(p, 0xd44) == v ? 1 : 0; }
void fn_8024CA20(char* p) {
    if (S32(p, 0xd50) > 0) {
        S32(p, 0xd50)--;
    }
    if (U8(p, 0xd4d) == 0) {
        if (S32(p, 0xd3c) < 0) {
            S32(p, 0xd44) = -1;
            U8(p, 0xd4c) = 0;
        } else if (S32(p, 0xd44) < 0) {
            if (U8(p, 0xd4e) == 0 || fn_8022C1D8(S32(p, 0x4))) {
                S32(p, 0xd44) = S32(p, 0xd3c);
            }
        }
    }
    S32(p, 0xd40) = S32(p, 0xd3c);
    S32(p, 0xd3c) = -1;
}

void Player_OfferInteraction(char* player, s32 room, s32 targetHandle, u8 requiresInput, u8 checkFacing) {
    // Queue the first eligible target in the player's room for this frame.
    const s32 requiredDirection = 3;

    if (S32(player, 0xd50) <= 0 && (S32(player, 0xd44) < 0 || S32(player, 0xd44) == targetHandle) && S32(player, 0xd3c) < 0) {
        if (!(u8)isLinkOwner3(player) && room == getRoom(player) && !Player_HasCarryAttachment(player) && U8(player, 0xce8) == 0) {
            if (U8(player, 0x454) == 0) {
                bool interactionBlocked = false;
                if (S32(player, 0x1240) == 0xb || S32(player, 0x1244) == 0xb) {
                    interactionBlocked = true;
                }
                if (interactionBlocked) {
                    return;
                }
            }
            if (checkFacing != 1 || S32(player, 0x3dc) == requiredDirection) {
                S32(player, 0xd3c) = targetHandle;
                U8(player, 0xd4e) = requiresInput;
            }
        }
    }
}

extern const JGeometry::TVec3<f32> gPlayerTileAheadOffsets[];
#pragma opt_lifetimes off
// Offers the player an interaction (handle) for this frame when the tile in front of them lies in area:
// only when no cooldown is running, nothing else is offered or held, the player is in that room, free to act
// and not busy (states 0xB); faceUpOnly requires facing up (direction 3).
void Player_OfferInteractionInArea(char* p, const JGeometry::TBox2<f32>* area, s32 room, s32 handle, u8 needsCheck, u8 faceUpOnly) {
    if (S32(p, 0xd50) <= 0 && (S32(p, 0xd44) < 0 || S32(p, 0xd44) == handle) && S32(p, 0xd3c) < 0) {
        if (!(u8)isLinkOwner3(p) && room == S32(p, 0x3b4) && !Player_HasCarryAttachment(p) && U8(p, 0xce8) == 0) {
            if (U8(p, 0x454) == 0) {
                bool busy = false;
                if (S32(p, 0x1240) == 0xb || S32(p, 0x1244) == 0xb) busy = true;
                if (busy) return;
            }
            if (faceUpOnly != 1 || S32(p, 0x3dc) == 3) {
                JGeometry::TVec3<f32> ahead;
                ahead.set(gPlayerTileAheadOffsets[S32(p, 0x3dc)]);
                ahead += V3(p, 8);
                ahead.z = 0.0f;
                JGeometry::TBox2<f32> box;
                box.i.setAll(0.0f);
                box.i.y = ahead.y;
                box.i.x = ahead.x;
                box.f.x = ahead.x;
                box.f.y = ahead.y;
                if (box.i.x <= area->i.x) box.i.x = area->i.x;
                if (ahead.y <= area->i.y) box.i.y = area->i.y;
                box.f.setMin(area->f);
                if (box.isValid()) {
                    S32(p, 0xd3c) = handle;
                    U8(p, 0xd4e) = needsCheck;
                }
            }
        }
    }
}
#pragma opt_lifetimes reset
BOOL fn_8024D058(char* p,u8 on) {
    if(on) {
        U8(p,0x454)=0;
        if(U8(p,0x1216)==0) {
            if(U8(p,0x454)!=0)fn_8024B2E0(p);
            else resetTrailFrom486(p,0);
        }
    }else {
        fn_8024B2E0(p);
        U8(p,0x454)=0;
    }
    S32(p,0xd74)=10;
    S32(p,0x11f0)=10;
    fn_8024D134(p);
    return 1;
}

extern "C" void forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(void* mgr, void* emitter);
extern "C" f32 lbl_80540050;
extern "C" f32 lbl_80540070;
void fn_8024D134(char* p) {
    s32 st;
    s32 n;
    JGeometry::TVec3<f32> v;
    if (U8(gGameContext, 0x7e) == 0 && S32(p, 0xd60) < 0) {
    if (getModeB(p) == 5 || getModeB(p) == 4) return;
    {
    U8(p, 0x121d) = 0;
    if (PTR(p, 0x1388) != 0) {
        forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(*(void**)((char*)GetParticleSystem() + 0xc), (void*)S32(p, 0x1388));
        PTR(p, 0x1388) = 0;
    }
    v.set(V3(p, 0x8));
    v.z = sPlayerZeroF;
    st = getModeB(p);
    switch(st) {
    case 0:
        st = getModeB(p);
        n = st == 4 ? 1 : countSharingD134(p);
        v.x += lbl_80540050 * (f32)(n - 1);
        break;
    case 1:
        st = getModeB(p);
        n = st == 4 ? 1 : countSharingT(p);
        v.y += lbl_80540050 * (f32)(n - 1);
        break;
    case 2:
        v.x += lbl_80540050;
        v.y += lbl_80540050;
        break;
    case 3: {
        bool special = isSpecialD134(p);
        if(special) v.set(V3(p,0x11b4));
        else switch(S32(p, 4)) {
        case 0: v.y += lbl_80540070; break;
        case 1: v.x += lbl_80540070; break;
        case 2: v.x -= lbl_80540070; break;
        case 3: v.y -= lbl_80540070; break;
        }
        break;
    }
    }
    st = getModeB(p);
    switch(st) {
    case 0: PTR(p, 0x1388) = SpawnParticleEffect(S32(p, 0x3b4), &v, lbl_80540030, 0x35e, 0, -1, 0, 0, 1); break;
    case 1: PTR(p, 0x1388) = SpawnParticleEffect(S32(p, 0x3b4), &v, lbl_80540030, 0x360, 0, -1, 0, 0, 1); break;
    case 2: PTR(p, 0x1388) = SpawnParticleEffect(S32(p, 0x3b4), &v, lbl_80540030, 0x35f, 0, -1, 0, 0, 1); break;
    case 3: PTR(p, 0x1388) = SpawnParticleEffect(S32(p, 0x3b4), &v, lbl_80540030, 0x361, 0, -1, 0, 0, 1); break;
    }
}
}
}

s32 fn_8024D98C(char* p) {
    U8(p, 0x455) = 1;
    return 1;
}
BOOL fn_8024D99C(char* p, const JGeometry::TVec3<f32>& v, u8 f) {
    *(JGeometry::TVec3<f32>*)(p + 0x32c) = v;
    U16(p, 0x452)++;
    if (U16(p, 0x452) >= 0x18) {
        U16(p, 0x452) = 0;
    }
    if (S32(p, 0x3dc) == 0) {
        U16(p, 0x450) = 0;
    } else if (S32(p, 0x3dc) == 1) {
        U16(p, 0x450) = 8;
    } else if (S32(p, 0x3dc) == 2) {
        U16(p, 0x450) = 0x10;
    } else {
        U16(p, 0x450) = 0x18;
    }
    U16(p, 0x450) += (u8)(U16(p, 0x452) / 3);
    U8(p, 0xca2) = f;
    fn_8024B2E0(p);
    return 1;
}
BOOL fn_8024DC00(char* p, const JGeometry::TVec3<f32>& v, s32 frame, u8 a, u8 b, u8 c, u8 check) {
    *(JGeometry::TVec3<f32>*)(p + 0x32c) = v;
    if (frame >= 0) {
        U16(p, 0x450) = frame;
    }
    U8(p, 0xca2) = a;
    U8(p, 0xca3) = b;
    U8(p, 0xca4) = c;
    if (check == 1) {
        JGeometry::TVec3<f32> d;
        JGeometry::TVec3<f32> t(*(JGeometry::TVec3<f32>*)(p + 0x8));
        t -= v;
        d = t;
        if (PSVECMag((Vec*)&d) >= 0.1f) {
            fn_8024B2E0(p);
        }
    }
    if (frame != 0xc3) {
        U8(p, 0xcfe) = 0;
    }
    return 1;
}

/* Puts the player into the knocked-down state (+0x454), unless already down or blocked.
 * From state 0x4F it first picks the follow-up mode (+0x1244). It saves the position,
 * picks the down animation for the facing direction (+0x3dc) and drops a held actor.
 * Returns FALSE when the player couldn't go down. */
BOOL fn_8024DCD0(char* player) {
    bool canEnter;
    if (U8(player, 0x454) != 0) {
        canEnter = false;
    } else if (U8(player, 0xce8) == 1) {
        canEnter = false;
    } else if (U8(player, 0x1216) == 1) {
        canEnter = false;
    } else {
        canEnter = true;
    }
    if (!canEnter) {
        return 0;
    }
    if (S32(player, 0x1240) == 0x4f) {
        if (Player_CanRequestState(player, 0)) {
            if ((U8(gGameContext, 0x82) & (u8)(1 << S32(player, 0x4))) == 0 && S32(player, 0xd60) < 0) {
                S32(player, 0x1244) = 1;
            } else if (U8(player, 0x434) != 0) {
                if (S32(player, 0x1240) == 2) {
                    goto set_down;
                }
                S32(player, 0x1244) = 2;
            } else {
                S32(player, 0x1244) = 0;
            }
            U8(player, 0x124c) = 1;
            if (S32(player, 0xd60) < 0 && U8(player, 0xcfe) == 1 && S32(player, 0x1244) != 0) {
                U8(player, 0xcfe) = 0;
            }
        }
    }
set_down:
    U8(player, 0x454) = 1;
    V3(player, 0x32c) = V3(player, 0x8);
    U8(player, 0x455) = 0;
    U16(player, 0x450) = U16(player, 0x3c4);
    if (fn_80270A8C(player)) {
        U16(player, 0x450) = U16(player, 0x3c4);
    } else if (Player_HasCarryAttachment(player)) {
        U16(player, 0x450) = U16(player, 0x3c4);
    } else {
        BOOL isBusy = S32(player, 0x1240) == 0x4a || S32(player, 0x1240) == 0x4b;
        if (isBusy) {
            s32 dir = S32(player, 0x3dc);
            if (dir == 0) {
                U16(player, 0x450) = 0x1e8;
            } else if (dir == 1) {
                U16(player, 0x450) = 0x1ec;
            } else if (dir == 2) {
                U16(player, 0x450) = 0x1f0;
            } else {
                U16(player, 0x450) = 0x1f4;
            }
        } else if (Player_IsCarrying(player)) {
            s32 dir = S32(player, 0x3dc);
            if (dir == 0) {
                U16(player, 0x450) = 0x2c0;
            } else if (dir == 1) {
                U16(player, 0x450) = 0x2c4;
            } else if (dir == 2) {
                U16(player, 0x450) = 0x2c8;
            } else {
                U16(player, 0x450) = 0x2cf;
            }
        } else {
            BOOL inRange = S32(player, 0x1240) == 1 || (U16(player, 0x3c4) >= 0x1bf && U16(player, 0x3c4) < 0x1c6);
            if (!inRange) {
                s32 dir = S32(player, 0x3dc);
                if (dir == 0) {
                    U16(player, 0x450) = 0x3c;
                } else if (dir == 1) {
                    U16(player, 0x450) = 0x3d;
                } else if (dir == 2) {
                    U16(player, 0x450) = 0x3e;
                } else {
                    U16(player, 0x450) = 0x3f;
                }
            }
        }
    }
    U8(player, 0xca2) = 0xff;
    U16(player, 0x452) = 0;
    fn_80241E64(player);
    char* held = getActor(S32(player, 0x1230));
    if (held != NULL) {
        U8(held, 0x11c) = 0;
        S32(player, 0x1230) = -1;
    } else if (U8(player, 0x121f) == 1) {
        U8(player, 0x121f) = 0;
        if (S32(player, 0x11f0) < 5) {
            S32(player, 0x11f0) = 5;
        }
    }
    U8(player, 0xcae) = 1;
    U8(player, 0xcaf) = 1;
    return 1;
}

char* fn_8024E018(char* p) { return p + 0x2b8; }
void fn_8024E020(char* p, const f32* v) {
    F32(p, 0x2b8) = v[0];
    F32(p, 0x2bc) = v[1];
    F32(p, 0x2c0) = v[2];
}
s32 fn_8024E03C(char* p) {
    if (S32(p, 0x48c) > 0) {
        S32(p, 0x48c) = 1;
        return 1;
    }
    return 0;
}
BOOL fn_8024E060(char* p) {
    if (U8(p, 0x454) != 0) {
        return 0;
    }
    if (U8(p, 0xce8) == 1) {
        return 0;
    }
    return U8(p, 0x1216) != 1;
}

#pragma opt_propagation on
void Player_UpdateSoundSources(char* player) {
    // Check the periodic warning and refresh both sound sources in TV coordinates.
    PlayerEffects* audio = (PlayerEffects*)player;
    audio->mWarningTimer = audio->mWarningTimer + 1;
    if (audio->mWarningTimer >= 60) {
        audio->mWarningTimer = 0;
        u8 canWarn;
        if (U8(gGameContext, 0x7F) != 0) {
            canWarn = (S32(gGameContext, 0x4C) == 7 || S32(gGameContext, 0x4C) == 8 || S32(gGameContext, 0x4C) == 9 ||
                  S32(gGameContext, 0x4C) == 0x16 || S32(gGameContext, 0x4C) == 0xA || S32(gGameContext, 0x4C) == 0xB) ? 1 : 0;
        } else {
            canWarn = (S32(gGameContext, 0x4C) == 7 || S32(gGameContext, 0x4C) == 8 || S32(gGameContext, 0x4C) == 9 ||
                  S32(gGameContext, 0x4C) == 0x16 || S32(gGameContext, 0x4C) == 0xA || S32(gGameContext, 0x4C) == 0xB ||
                  S32(gGameContext, 0x4C) == 0xC) ? 1 : 0;
        }
        if (!canWarn) {
            goto updatePosition;
        }
        if (fn_80270A8C(player)) {
            goto updatePosition;
        }
        if (U8(player, 0x454) != 0) {
            goto updatePosition;
        }
        s32 warningValue;
        if (S32(player, 0xD60) >= 0) {
            warningValue = fn_80237774(S32(player, 0xD60));
        } else if (U8(player, 0xC00) != 0) {
            warningValue = 0;
        } else {
            warningValue = S32(player, 0xBFC);
        }
        if (warningValue > 4) {
            goto updatePosition;
        }
        if (S32(player, 0xD60) >= 0) {
            goto updatePosition;
        }
        if ((u8)Pad_IsGbaActive(gPadState, PlayerIndexToPadChannel(S32(player, 0x11EC))) && fn_8030381C(S32(player, 0x4))) {
            fn_803037D4(S32(player, 0x4), 6);
            goto updatePosition;
        }
        if (S32(player, 0x3B4) >= 8) {
            fn_8030381C(S32(player, 0x4));
        }
        PlayMenuSound(gSoundMgr, 5, (s8)S32(player, 0x4));
    }
updatePosition:
    if (S32(player, 0x3B4) < 8) {
        V3(player, 0x1258) = V3(player, 0x8);
    } else {
        const char* __restrict origin;
        const char* __restrict sourcePos;
        if (S32(player, 0x3B4) == 8) {
            char* area = GetAreaManager();
            f32 tvX = F32(area, 0xCC);
            f32 tvY = F32(area, 0xD0);
            s32 room = S32(player, 0x3B4);
            char* areas = GetAreaManager();
            origin = (room < 8) ? areas + 0xCC : areas + 0xDC;
            f32 originX = F32(origin, 0);
            f32 originY = F32(origin, 4);
            F32(player, 0x1268) = F32(player, 0x8);
            F32(player, 0x126C) = F32(player, 0xC);
            F32(player, 0x1270) = F32(player, 0x10);
            F32(player, 0x1268) = F32(player, 0x1268) + (tvX - originX);
            F32(player, 0x126C) = F32(player, 0x126C) + (tvY - originY);
            sourcePos = (char*)&V3(player, 0x1268);
        } else {
            sourcePos = player + 0x8;
        }
        JGeometry::TVec3<f32>* soundPos = &V3(player, 0x1258);
        const JGeometry::TVec3<f32>& pos = V3(sourcePos, 0);
        *soundPos = pos;
    }
    SoundSource_UpdatePositionAndTimers(audio->mSoundSources[0]);
    SoundSource_UpdatePositionAndTimers(audio->mSoundSources[1]);
}
void fn_8024E344(char* p) {
    if (S32(p, 0x3b4) < 8) {
        fn_8024E694(p, (s32)(20.0f * gameRnd()) + 0x32, 0);
    } else {
        fn_8024E694(p, 0x32, 0);
    }
}
void fn_8024E3D8(char* p) {
    if (S32(p, 0x3b4) < 8) {
        fn_8024E694(p, (s32)(10.0f * gameRnd()) + 0x14, 0);
    } else {
        fn_8024E694(p, 0x14, 0);
    }
}
void fn_8024E46C(char* p) {
    if (S32(p, 0x3b4) < 8) {
        fn_8024E694(p, (s32)(5.0f * gameRnd()) + 5, 0);
    } else {
        fn_8024E694(p, 5, 0);
    }
}
static inline void dropItem(char* p, s32 idx) {
    s32 item = getItem(p);
    s32 lvl = getItemLevel(p);
    Actor_CreateByID(GetActorPool(), 'LSTI', PTR(p, 0x3b4), p + 0x8, item | ((lvl << 22) | (idx << 17)), -1, -1);
}
void fn_8024E500(char* p) {
    if ((U8(gGameContext, 0x82) & (u8)(1 << S32(p, 0x4))) && getItem(p) != 0) {
        dropItem(p, S32(p, 0x4));
        setItem(p, 0, 1);
    }
}

static inline s32 availableRupees(char* p) {
    s32 linked = S32(p,0xd60);
    if(linked>=0) return Players_GetForceGems(linked);
    s32 v = S32(p,0xc04);
    if(v>=0) return v;
    return 0;
}

static inline void adjustRupees(char* p, s32 n) {
    s32 linked = S32(p, 0xd60);
    if (linked >= 0) {
        ((void (*)(s32, s32))fn_802362C4)(linked, n);
        return;
    }
    s32 old = S32(p, 0xc04);
    if (old > 9999) {
        for (;;) {}
    }
    S32(p, 0xc04) = old + 1;
    if (S32(p, 0xc04) == old) {
        for (;;) {}
    }
    S32(p, 0xc04) = old;
    if (n >= 0) {
        S32(p, 0xc04) += n;
        if (S32(p, 0xc04) > 9999) {
            S32(p, 0xc04) = 9999;
        }
    } else {
        s32 cur = S32(p, 0xc04);
        if (cur < 0) {
            return;
        }
        if (cur + n >= 0) {
            S32(p, 0xc04) = cur + n;
        } else {
            S32(p, 0xc04) = 0;
        }
    }
    if (n == 1) {
        fn_802702C4(p);
    }
}

#pragma opt_lifetimes off
// Drop rupees at the active player's position and deduct their value from the balance.
void fn_8024E694(char* player, s32 requestedRupees, s32 useDenomination) {
    s32 amount = requestedRupees;
    JGeometry::TVec3<f32> dropPosition = V3(player, 0x8);
    s32 room = S32(player, 0x3b4);
    u8 specialDrop;
    s32 useDenominationIndex = useDenomination;
    s32 balance, denominationIndex;

    getTurnOwnerPlace(player, dropPosition, room);
    specialDrop = 0;
    if (S32(player, 0x1240) == 0x51) {
        specialDrop = 1;
    }

    balance = availableRupees(player);
    if (amount > balance) {
        amount = availableRupees(player);
    }
    if (S32(player, 0x3b4) >= 8) {
        if (amount < 1) {
            return;
        }
        if (amount < 5) {
            amount = 1;
        } else if (amount < 0x14) {
            amount = 5;
        } else if (amount < 0x32) {
            amount = 0x14;
        } else if (amount < 0x64) {
            amount = 0x32;
        } else if (amount < 0x96) {
            amount = 0x64;
        } else if (amount < 0xc8) {
            amount = 0x96;
        } else if (amount < 0x12c) {
            amount = 0xc8;
        } else if (amount < 0x3e8) {
            amount = 0x12c;
        } else if (amount < 0x5dc) {
            amount = 0x3e8;
        } else if (amount < 0x7d0) {
            amount = 0x5dc;
        } else if (amount < 0xbb8) {
            amount = 0x7d0;
        } else {
            amount = 0xbb8;
        }
        useDenominationIndex = 1;
    }

    if ((u8)useDenominationIndex) {
        switch (amount) {
        case 1:
            denominationIndex = 0;
            break;
        case 5:
            denominationIndex = 1;
            break;
        case 0x14:
            denominationIndex = 2;
            break;
        case 0x32:
            denominationIndex = 3;
            break;
        case 0x64:
            denominationIndex = 4;
            break;
        case 0x96:
            denominationIndex = 5;
            break;
        case 0xc8:
            denominationIndex = 6;
            break;
        case 0x12c:
            denominationIndex = 7;
            break;
        case 0x3e8:
            denominationIndex = 8;
            break;
        case 0x5dc:
            denominationIndex = 9;
            break;
        case 0x7d0:
            denominationIndex = 10;
            break;
        case 0xbb8:
            denominationIndex = 11;
            break;
        default:
            return;
        }
        if (specialDrop) {
            Actor_CreateByID(GetActorPool(), 'GOLD', (void*)room, &dropPosition, denominationIndex | 0x70000, -1, -1);
        } else {
            Actor_CreateByID(GetActorPool(), 'GOLD', (void*)room, &dropPosition, denominationIndex | 0x40000, -1, -1);
        }
        adjustRupees(player, -amount);
    } else {
        balance = availableRupees(player);
        if (amount > balance) {
            amount = availableRupees(player);
        }
        if (amount > 0) {
            if (specialDrop) {
                Actor_CreateByID(GetActorPool(), 'GOLD', (void*)room, &dropPosition, amount | 0x60000, -1, -1);
            } else {
                Actor_CreateByID(GetActorPool(), 'GOLD', (void*)room, &dropPosition, amount, -1, -1);
            }
            adjustRupees(player, -amount);
        }
    }
}
#pragma opt_lifetimes reset
void fn_8024ECCC(char* p, s32 n) {
    s32 linked = S32(p, 0xd60);
    if (linked >= 0) {
        fn_8023619C(linked);
        return;
    }
    if (S32(p, 0xc04) > 9999) {
        for (;;) {}
    }
    S32(p, 0xc04) += n;
    if (S32(p, 0xc04) > 9999) {
        S32(p, 0xc04) = 9999;
    } else if (S32(p, 0xc04) < -5000) {
        S32(p, 0xc04) = -5000;
    }
    if (n == 1) {
        fn_802702C4(p);
    }
}
void fn_8024ED4C(char* p, s32 n) {
    adjustRupees(p, n);
}
u8 fn_8024EE0C(char* p) { return U8(p, 0x3d9); }
u8 fn_8024EE14(char* p) { return U8(p, 0x3d8); }
u16 fn_8024EE1C(char* p) { return U16(p, 0x3c4); }
extern u8 lbl_8053ACD8[4];
s32 fn_8023E10C(s32);
s32 GetPlayerRoom(s32);
JGeometry::TVec3<f32>* fn_8023E214(s32);
void fn_80402FBC(s32, JGeometry::TVec3<f32>);
void fn_8024EE24(char* p) {
    if (S32(p, 0xd60) < 0) {
        if (S32(p, 0x11dc) > 0) {
            S32(p, 0x11dc)--;
            if (S32(p, 0x11dc) < 0x60) {
                if (U8(p, 0x11e0) == 0 && (S32(p, 0x11dc) & 0x10) == 0) {
                    lbl_8053ACD8[S32(p, 0x4)] = 1;
                } else {
                    lbl_8053ACD8[S32(p, 0x4)] = 0;
                }
                if ((S32(p, 0x11dc) & 0x1f) == 0xf) {
                    if ((u8)Pad_IsGbaActive(gPadState, PlayerIndexToPadChannel(S32(p, 0x11ec))) && fn_8030381C(S32(p, 0x4))) {
                        fn_803037D4(S32(p, 0x4), 5);
                    } else {
                        if (S32(p, 0x3b4) >= 8) {
                            fn_8030381C(S32(p, 0x4));
                        }
                        PlayMenuSound(gSoundMgr, 9, (s8)S32(p, 0x4));
                    }
                }
            }
            if (fn_8023E10C(ResolveLinkedPlayerIndex(S32(p, 0x4))) < 8) {
                s32 idx = S32(p, 0x4);
                fn_80402FBC(idx, *fn_8023E214(ResolveLinkedPlayerIndex(idx)));
            }
        } else if (GetPlayerRoom(ResolveLinkedPlayerIndex(S32(p, 0x4))) < 8) {
            lbl_8053ACD8[S32(p, 0x4)] = 1;
        } else {
            lbl_8053ACD8[S32(p, 0x4)] = 0;
        }
    }
}
s32 fn_8024EFA0(char* p, u8 v) {
    s32 linked = S32(p, 0xd60);
    if (linked >= 0) {
        return fn_80230E1C(linked, v);
    }
    if (S32(p, 0x11dc) == 0) {
        S32(p, 0x11dc) = 0x70;
        U8(p, 0x11e0) = v;
        return 1;
    }
    return 0;
}
void fn_8024EFF8(char* p, u32 se) {
    if ((u8)Pad_IsGbaActive(gPadState, PlayerIndexToPadChannel(S32(p, 0x11ec))) && fn_8030381C(S32(p, 0x4))) {
        if (se == 4) {
            fn_803037D4(S32(p, 0x4), 4);
            return;
        }
        if (se == 9) {
            fn_803037D4(S32(p, 0x4), 5);
            return;
        }
        if (se == 5) {
            fn_803037D4(S32(p, 0x4), 6);
            return;
        }
    }
    if (S32(p, 0x3b4) >= 8 && fn_8030381C(S32(p, 0x4)) && se == 3) {
        fn_803037D4(S32(p, 0x4), 0xf);
        return;
    }
    PlayMenuSound(gSoundMgr, se, (s8)S32(p, 0x4));
}

extern "C" bool fn_8022BC38(s32, s32, void*);
extern "C" s32 fn_802D7948(void*);
// Route a player sound to eligible handhelds or play it through the room's sound handle.
extern "C" void PlayPlayerSound(char* player, s32 soundId) {
    if ((soundId == 0x20024 || soundId == 0x2002b) && fn_8022B244()) soundId = 0x20046;
    if ((u8)Pad_IsGbaActive(gPadState, PlayerIndexToPadChannel(S32(player, 0x11ec))) &&
        (U8(gGameContext, 0x82) & (u8)(1 << S32(player, 4))) && fn_8030381C(S32(player, 4))) {
        if (soundId == 0x20034) {
            fn_803037D4(S32(player, 4), 12);
            return;
        }
        if (soundId == 0x20011) {
            fn_803037D4(S32(player, 4), 4);
            return;
        }
        if (S32(player, 0x3b4) >= 8) {
            if (soundId == 0x30009) {
                for (s32 playerIndex = 0; playerIndex < 4; playerIndex++) {
                    if ((playerIndex == S32(player, 4) || fn_8022BC38(playerIndex, S32(player, 0x3b4), player + 8)) &&
                        fn_8030381C(playerIndex) && (U8(gGameContext, 0x82) & (u8)(1 << playerIndex))) fn_803037D4(playerIndex, 8);
                }
                return;
            }
            if (soundId == 0x30004) {
                for (s32 playerIndex = 0; playerIndex < 4; playerIndex++) {
                    if ((playerIndex == S32(player, 4) || fn_8022BC38(playerIndex, S32(player, 0x3b4), player + 8)) &&
                        fn_8030381C(playerIndex) && (U8(gGameContext, 0x82) & (u8)(1 << playerIndex))) fn_803037D4(playerIndex, 11);
                }
                return;
            }
            if (soundId == 0x2003a) {
                for (s32 playerIndex = 0; playerIndex < 4; playerIndex++) {
                    if ((playerIndex == S32(player, 4) || fn_8022BC38(playerIndex, S32(player, 0x3b4), player + 8)) &&
                        fn_8030381C(playerIndex) && (U8(gGameContext, 0x82) & (u8)(1 << playerIndex))) fn_803037D4(playerIndex, 7);
                }
                return;
            }
        }
    }
    if (S32(gGameContext, 0x4c) == 12) {
        U8(PTR(player, 0x1254), 0x44) = 0;
        U8(PTR(player, 0x1254), 0x45) = 0;
        u32 soundRequest = soundId;
        void* soundHandle = PTR(player, 0x1254);
        ((PlayerSoundHandle*)soundHandle)->play(&soundRequest);
    } else if (fn_802D7804(GetAreaManager(), S32(player, 0x3b4), 0x800)) {
        if (S32(player, 0x3b4) < 8) {
            U8(PTR(player, 0x1250), 0x44) = 0;
            U8(PTR(player, 0x1250), 0x45) = 0;
            u32 soundRequest = soundId;
            void* soundHandle = PTR(player, 0x1250);
            ((PlayerSoundHandle*)soundHandle)->play(&soundRequest);
        } else {
            U8(PTR(player, 0x1254), 0x44) = 1;
            U8(PTR(player, 0x1254), 0x45) = 0;
            u32 soundRequest = soundId;
            void* soundHandle = PTR(player, 0x1254);
            ((PlayerSoundHandle*)soundHandle)->play(&soundRequest);
        }
    } else if (S32(player, 0x3b4) < 8) {
        U8(PTR(player, 0x1250), 0x44) = 0;
        if (fn_802D7948(GetAreaManager()) == 1) U8(PTR(player, 0x1250), 0x45) = 2;
        else U8(PTR(player, 0x1250), 0x45) = 0;
        u32 soundRequest = soundId;
        void* soundHandle = PTR(player, 0x1250);
        ((PlayerSoundHandle*)soundHandle)->play(&soundRequest);
    } else if (S32(player, 0x3b4) == 8) {
        U8(PTR(player, 0x1250), 0x44) = 1;
        U8(PTR(player, 0x1250), 0x45) = 3;
        u32 soundRequest = soundId;
        void* soundHandle = PTR(player, 0x1250);
        ((PlayerSoundHandle*)soundHandle)->play(&soundRequest);
    } else {
        char* roomManager = GetAreaManager();
        if (S32(player, 0x3b4) < S32(roomManager, 0x54)) {
            U8(PTR(player, 0x1254), 0x44) = 1;
            if (fn_802D7948(GetAreaManager()) == 1) U8(PTR(player, 0x1254), 0x45) = 2;
            else U8(PTR(player, 0x1254), 0x45) = 1;
            u32 soundRequest = soundId;
            void* soundHandle = PTR(player, 0x1254);
            ((PlayerSoundHandle*)soundHandle)->play(&soundRequest);
        } else {
            U8(PTR(player, 0x1254), 0x44) = 1;
            U8(PTR(player, 0x1254), 0x45) = 2;
            u32 soundRequest = soundId;
            void* soundHandle = PTR(player, 0x1254);
            ((PlayerSoundHandle*)soundHandle)->play(&soundRequest);
        }
    }
}

void fn_8024F54C(char* p, s32 id) {
    if (S32(p, 0x3b4) >= 8 && fn_8030381C(playerIdx(p)) && id == 0x1000002) {
        fn_803037D4(playerIdx(p), 0x10);
    } else {
        fn_80458F04(gSoundMgr, id);
    }
}
u8 fn_8024F5E4(char* p) {
    if (!Player_HasCarryAttachment(p) && S32(p, 0x1240) == 0x19) {
        return 1;
    }
    return 0;
}
u8 fn_8024F630(char* p) { return U8(PTR(p, 0xbf0), 0xb4); }

extern "C" f32 lbl_80540030;
extern "C" f32 lbl_80540084;
extern "C" char lbl_8046AE28[];
extern "C" char lbl_8046AE58[];
extern "C" s32 fn_8022D7F8(s32);
extern "C" u8 Tile_IsBlockedAt(JGeometry::TVec3<f32>*, s32, s32);
extern "C" u8 Player_RecordRoomRectHit(char*, JGeometry::TVec3<f32>*, s32);
extern "C" u8 fn_8022D894(s32);
extern "C" s32 Player_GetFacingByIndex(s32);
extern "C" s32 fn_80238EDC(s32);
extern "C" u8 Player_CheckAreaByIndex(s32, void*, s32, s32, f32);
extern "C" u8 fn_8025F590(char*);
inline s32 countGrabSharing(char* p) {
    s32 me;
    s32 linked;
    s32 c;
    s32 i;
    c = 0;
    for (i = 0; i < 4; i++) {
        if (i == S32(p, 0x4)) {
            c++;
        } else if (IsPlayerLinked(i)) {
            if ((linked = S32(p, 0xd60)) >= 0) {
                if (linked == GetPlayerLinkTargetIndex(i)) {
                    c++;
                }
            } else {
                me = S32(p, 0x4);
                if (me == GetPlayerLinkTargetIndex(i)) {
                    c++;
                }
            }
        } else if (i == S32(p, 0xd60)) {
            c++;
        }
    }
    return c;
}
inline s32 getGrabMode(char* p) {
    if (countGrabSharing(p) <= 1) {
        return 5;
    }
    s32 linked = S32(p, 0xd60);
    if (linked >= 0) {
        return GetPlayerFormation(linked);
    }
    return S32(p, 0x120c);
}
inline s32 countGrabSharingRef(char* p, s32& target) {
    s32 c;
    s32 i;
    c = 0;
    for (i = 0; i < 4; i++) {
        if (i == S32(p, 0x4)) {
            c++;
        } else if (IsPlayerLinked(i)) {
            if ((target = S32(p, 0xd60)) >= 0) {
                if (target == GetPlayerLinkTargetIndex(i)) {
                    c++;
                }
            } else {
                target = S32(p, 0x4);
                if (target == GetPlayerLinkTargetIndex(i)) {
                    c++;
                }
            }
        } else if (i == S32(p, 0xd60)) {
            c++;
        }
    }
    return c;
}
inline s32 getGrabModeRef(char* p, s32& target) {
    if (countGrabSharingRef(p, target) <= 1) {
        return 5;
    }
    s32 linked = S32(p, 0xd60);
    if (linked >= 0) {
        return GetPlayerFormation(linked);
    }
    return S32(p, 0x120c);
}

inline s32 grabLinkRank(char* p) {
    s32 l;
    s32 c;
    s32 i;
    if (S32(p, 0xd60) < 0) return 0;
    c = 0;
    for (i = 0; i < S32(p, 4); i++) {
        l = S32(p, 0xd60);
        if (l == GetPlayerLinkTargetIndex(i)) c++;
    }
    return c + 1;
}

inline bool grabPadActive(char* p) {
    bool ok;
    s32 v;
    if (U8(p, 0xc80) == 0) {
        ok = false;
    } else if (U8(p, 0xcee) != 0) {
        ok = false;
    } else if (U8(p, 0x1215) != 0) {
        ok = false;
    } else if (U8(p, 0xca0) == 0) {
        ok = false;
    } else if (U8(p, 0xce9) == 0) {
        ok = false;
    } else {
        ok = true;
    }
    if (!ok) {
        return false;
    }
    if ((getModeLO(p, v) == 4 && (v = linkIdx(p)) != grabLinkRank(p)) || U8(p, 0x11ea) == 0) {
        return false;
    }
    return true;
}

inline bool grabPressed(char* p) {
    if(!grabPadActive(p))return false;
    if(U8(p,0x456)!=0)return false;
    if(S32(p,0x11f0)>0)return false;
    return Pad_GetHeldButtons(gPadState,PlayerIndexToPadChannel(S32(p,0x11ec)),0x20)!=0;
}
inline bool grabHeld(char* p) {
    if(!padActive6(p))return false;
    if(U8(p,0x456)!=0)return false;
    if(S32(p,0x11f0)>0)return false;
    return Pad_GetTriggeredButtons(gPadState,PlayerIndexToPadChannel(S32(p,0x11ec)),0x20)!=0;
}
u8 fn_8024F63C(char* p) {
    u8 bVar1;
    bool found;
    s32 i;
    s32 cnt;
    s32 r30;
    s32 tgt;
    s32 direction;
    s32 mode;
    s32 st;
    f32 lo;
    f32 hi;
    JGeometry::TVec3<f32> tmp;
    JGeometry::TBox2f box;
    JGeometry::TVec2f* t2;

    if (!grabPressed(p)) {
        if (S32(p, 0xdac) >= 0) {
            if (getActor(fn_8022D7F8(S32(p, 0xdac))) == 0) {
                S32(p, 0xdac) = -1;
                S32(p, 0xda8) = 0;
                S32(p, 0xda4) = -1;
                return 0;
            }
        } else {
            if (!grabHeld(p)) {
                S32(p, 0xdac) = -1;
                S32(p, 0xda8) = 0;
                S32(p, 0xda4) = -1;
                return 0;
            }
        }
    }

    mode=getGrabModeRef(p, direction);
    if (mode == 5 && S32(p, 0xd60) >= 0) {
        S32(p, 0xdac) = -1;
        S32(p, 0xda8) = 0;
        S32(p, 0xda4) = -1;
        return 0;
    }

    tmp.set(*(JGeometry::TVec3<f32>*)(lbl_8046AE28 + S32(p, 0x3dc) * 12));
    tmp += V3(p, 0x8);
    if (Tile_IsBlockedAt(&tmp, S32(p, 0x3b4), 1) || Player_RecordRoomRectHit(p, &tmp, S32(p, 0x3b4))) {
            S32(p, 0xdac) = -1;
            S32(p, 0xda8) = 0;
            return 0;
    }

    t2=(JGeometry::TVec2f*)lbl_8046AE58;
    lo=lbl_80540084;
    hi=lbl_80540030;
    box.set(lo,lo,hi,hi);
    box.addPos(*(JGeometry::TVec2f*)(p+8));
    f32 x=t2[S32(p,0x3dc)].x;
    f32 y=t2[S32(p,0x3dc)].y;
    box.addPos(x,y);

    for (r30 = 0; r30 < 4; r30++) {
        if (r30 == S32(p, 0x4)) {
            continue;
        }
        if (!fn_8022D894(r30)) {
            continue;
        }
        direction=S32(p,0x3dc);
        if (direction != Player_GetFacingByIndex(r30)) {
            continue;
        }
        found = 0;
        for (i = 0; i < 4; i++) {
            if (r30 == fn_80238EDC(i)) {
                found = 1;
                break;
            }
        }
        if (found) {
            continue;
        }
        if (!Player_CheckAreaByIndex(r30, (f32*)&box, S32(p, 0x3b4), 0, sPlayerZeroF)) {
            continue;
        }
        st=S32(p,0x1240);
        if(st!=0x1a) {
            if(st==0 || (u32)(st-2)<=1 || (st==0x11 && !fn_8025F500(p) && !fn_8025F590(p))) {
                if(changeState(p,0x1a,1))goto finish;
            }
        }
        if (fn_8022D7F8(r30) >= 0) {
            S32(p, 0xda4) = fn_8022D7F8(r30);
        }
        S32(p, 0xdac) = r30;
        S32(p, 0xda8) = 3;
        return 1;
    }
finish:
    if (S32(p, 0xda8) <= 0) goto failure;
success:
    return 1;
failure:
    return 0;
}

u8 fn_8024FE78(char* p) {
    if (fn_8024F63C(p)) {
        return fn_80243C64(p);
    }
    return 0;
}
u8 fn_8024FEBC(char* p) {
    if (S32(p, 0x1240) == 0x1a && fn_80243C64(p)) {
        return 1;
    }
    return 0;
}
u8 fn_8024FEFC(char* p) {
    u8 r = 0;
    if (fn_8024FEBC(p) || fn_8024FE78(p)) {
        r = 1;
    }
    return r;
}
s32 fn_8024FF54(char* p) { s32 v = S32(p, 0xdac);
    if (v < 0) return -1;
    return v; }
s32 fn_8024FF6C(char* p) { return getDA4(p); }
s32 Player_GetPushedActorHandle(char* p) { s32 v = S32(p, 0xd94);
    if (v < 0) return -1;
    return v; }
void fn_8024FF9C(char* p, s32 v) {
    if (S32(p, 0xd94) == v) {
        S32(p, 0xd94) = -1;
    }
}
void fn_8024FFB4(char* p, s32 v) {
    if (S32(p, 0xd94) < 0) {
        S32(p, 0xd94) = v;
    }
}
u8 fn_8024FFC8(char* p, s32 v) {
    if (fn_8024FEFC(p) && v == getDA4(p)) {
        return 1;
    }
    return 0;
}
u8 fn_80250030(char* p, s32 v) {
    if (Player_IsPushing(p) && fn_802729F0(p, v)) {
        return 1;
    }
    return 0;
}

extern "C" u8 fn_8022D930(s32);
extern "C" u8 HasPlayerPushedWallLongEnough(s32);
extern "C" s32 GetPlayerPushedActorHandle(s32);
extern "C" char lbl_8046AE08[];

#pragma opt_lifetimes on
inline s32 countSharing50090Q(const char* p, s32& linked, s32& me) {
    s32 c;
    s32 i;
    c = 0;
    for (i = 0; i < 4; i++) {
        if (i == S32(p, 4)) c++;
        else if (IsPlayerLinked(i)) {
            if ((linked = S32(p, 0xd60)) >= 0) {
                if (linked == GetPlayerLinkTargetIndex(i)) c++;
            } else {
                me = S32(p, 4);
                if (me == GetPlayerLinkTargetIndex(i)) c++;
            }
        } else if (i == S32(p,0xd60)) c++;
    }
    return c;
}
#pragma opt_lifetimes reset

inline s32 sharingMode50090Q(const char* p, s32& linked, s32& me) {
    if (countSharing50090Q(p,linked,me) <= 1) return 5;
    s32 index = S32(p,0xd60);
    if (index >= 0) return GetPlayerFormation(index);
    return S32(p,0x120c);
}

inline s32 sharingMode50090R(const char* p, s32& linked, s32& me) {
    if (countSharing50090R(p,linked,me) <= 1) return 5;
    s32 index = S32(p,0xd60);
    if (index >= 0) return GetPlayerFormation(index);
    return S32(p,0x120c);
}

inline s32 getIdReal(const char* p) { return S32(p, 4); }
inline s32 getLinkTargetReal(const char* p) { return S32(p, 0xd60); }
inline s32 countSharingReal(const char* p) {
    s32 c = 0;
    for (s32 i = 0; i < 4; i++) {
        if (i == getIdReal(p)) {
            c++;
        } else if (IsPlayerLinked(i)) {
            if (getLinkTargetReal(p) >= 0) {
                if (getLinkTargetReal(p) == GetPlayerLinkTargetIndex(i)) {
                    c++;
                }
            } else {
                if (getIdReal(p) == GetPlayerLinkTargetIndex(i)) {
                    c++;
                }
            }
        } else if (i == getLinkTargetReal(p)) {
            c++;
        }
    }
    return c;
}
inline s32 getModeReal(const char* p) {
    if (countSharingReal(p) <= 1) {
        return 5;
    }
    if (getLinkTargetReal(p) >= 0) {
        return GetPlayerFormation(getLinkTargetReal(p));
    }
    return S32(p, 0x120c);
}
inline s32 linkRankReal(const char* p) {
    if (getLinkTargetReal(p) < 0) {
        return 0;
    }
    s32 c = 0;
    for (s32 i = 0; i < getIdReal(p); i++) {
        if (getLinkTargetReal(p) == GetPlayerLinkTargetIndex(i)) {
            c++;
        }
    }
    return c + 1;
}
inline s32 linkIdxReal(const char* p) {
    if (getLinkTargetReal(p) >= 0) {
        return fn_80234004(getLinkTargetReal(p));
    }
    return S32(p, 0x1224);
}
inline bool isPadReadyReal(const char* p) {
    if (U8(p, 0xc80) == 0) return false;
    if (U8(p, 0xcee) != 0) return false;
    if (U8(p, 0x1215) != 0) return false;
    if (U8(p, 0xca0) == 0) return false;
    if (U8(p, 0xce9) == 0) return false;
    return true;
}
inline bool padActiveReal(const char* p) {
    if (!isPadReadyReal(p)) return false;
    if ((getModeReal(p) == 4 && linkIdxReal(p) != linkRankReal(p)) || U8(p, 0x11ea) == 0) {
        return false;
    }
    return true;
}

#pragma opt_strength_reduction off
u8 Player_UpdatePlayerPush(char* p) {
    if (F32(p, 0x10) > 0.0f) {
        S32(p, 0xd9c) = -1;
        S32(p, 0xd98) = 0;
        return 0;
    }
    if (getModeReal(p) == 5 && S32(p, 0xd60) >= 0) {
        S32(p, 0xd9c) = -1;
        S32(p, 0xd98) = 0;
        return 0;
    }
    if (S32(p, 0xd9c) >= 0 && fn_8022D930(S32(p, 0xd9c))) {
        S32(p, 0xd98) = 3;
        return 1;
    }
    JGeometry::TBox2<f32> box(lbl_80540084, lbl_80540084, lbl_80540030, lbl_80540030);
    box.addPos(*(JGeometry::TVec2<f32>*)(p + 8));
    f32 xoff = F32(lbl_8046AE08, S32(p,0x3dc)*8);
    f32 yoff = ((f32*)(lbl_8046AE08 + S32(p,0x3dc)*8))[1];
    box.i.x += xoff; box.i.y += yoff; box.f.x += xoff; box.f.y += yoff;
    for (int i = 0; i < 4; i++) {
        s32 me = S32(p, 4);
        if (i == me || !HasPlayerPushedWallLongEnough(i)) continue;
        if (!Player_CheckAreaByIndex(i, &box, S32(p, 0x3b4), 0, 0.0f)) continue;
        f32 f;
        if (S32(p, 0x3dc) == 0) {
            f = !padActiveReal(p) ? 0.0f : fn_80309FCC(gPadState, PlayerIndexToPadChannel(S32(p, 0x11ec)));
            if (f <= 0.0f) continue;
        } else if (S32(p, 0x3dc) == 1) {
            f = !padActiveReal(p) ? 0.0f : fn_80309FCC(gPadState, PlayerIndexToPadChannel(S32(p, 0x11ec)));
            if (f >= 0.0f) continue;
        } else if (S32(p, 0x3dc) == 2) {
            f = !padActiveReal(p) ? 0.0f : fn_80309F20(gPadState, PlayerIndexToPadChannel(S32(p, 0x11ec)));
            if (f >= 0.0f) continue;
        } else if (S32(p, 0x3dc) == 3) {
            f = !padActiveReal(p) ? 0.0f : fn_80309F20(gPadState, PlayerIndexToPadChannel(S32(p, 0x11ec)));
            if (f <= 0.0f) continue;
        }
        if (GetPlayerPushedActorHandle(i) >= 0) S32(p, 0xd94) = GetPlayerPushedActorHandle(i);
        S32(p, 0xd9c) = i;
        S32(p, 0xd98) = 3;
        return 1;
    }
    return S32(p, 0xd98) > 0;
}
#pragma opt_strength_reduction reset
inline s32 getModeOwn(char* p) {
    s32 me;
    return getModeLO(p, me);
}
// True once the player has pushed against a wall long enough: 20 frames, or 18 for a player linked to
// a leader. In formation 4 only the player whose turn it is counts, and a linked player whose group
// has no formation (5) never does.
int Player_HasPushedWallLongEnough(char* player) {
    enum {
        PLAYER_MAP_COLLISION = 0xbf0,
        PLAYER_LINK_TARGET = 0xd60, // index of the player this one is linked to, -1 if none
        COL_WALL_PUSH_TIMER = 0xa0,
        PUSH_FRAMES = 20,
        LINKED_PUSH_FRAMES = 18
    };

    if (getModeOwn(player) == 4) {
        s32 linkIndex = linkIdx(player);
        if (linkIndex != linkRank2(player)) {
            return 0;
        }
    }
    if (getMode2(player) == 5 && S32(player, PLAYER_LINK_TARGET) >= 0) {
        return 0;
    }
    if (S32(player, PLAYER_LINK_TARGET) >= 0) {
        if (S32(PTR(player, PLAYER_MAP_COLLISION), COL_WALL_PUSH_TIMER) >= LINKED_PUSH_FRAMES) {
            return 1;
        }
    } else if (S32(PTR(player, PLAYER_MAP_COLLISION), COL_WALL_PUSH_TIMER) >= PUSH_FRAMES) {
        return 1;
    }
    return 0;
}
#pragma opt_common_subs off
/*
 * Player state check: true when the Player_HasPushedWallLongEnough condition holds (written out
 * inline here), or when Player_UpdatePlayerPush or fn_80250FD4 is set, or the player's
 * current action (0x1240) is 0xe.
 */
u8 Player_IsPushing(char* player) {
    bool baseCheck;

    if (getModeOwn(player) == 4) {
        s32 linkIndex = linkIdx(player);
        if (linkIndex != linkRank2(player)) {
            baseCheck = false;
            goto done;
        }
    }
    if (getMode2(player) == 5 && S32(player, 0xd60) >= 0) {
        baseCheck = false;
        goto done;
    }
    if (S32(player, 0xd60) >= 0) {
        if (S32(PTR(player, 0xbf0), 0xa0) >= 0x12) {
            baseCheck = true;
            goto done;
        }
    } else if (S32(PTR(player, 0xbf0), 0xa0) >= 0x14) {
        baseCheck = true;
        goto done;
    }
    baseCheck = false;
done:
    if (baseCheck || Player_UpdatePlayerPush(player) != 0 || S32(player, 0x1240) == 0xe || fn_80250FD4(player) != 0) {
        return 1;
    }
    return 0;
}
#pragma opt_common_subs reset
u8 fn_80250FD4(char* p) {
    f32 f;
    if (S32(p, 0x1240) != 0x1a) goto ret0;
    if (S32(p, 0x3dc) == 0) {
        f = !padActive(p) ? 0.0f : fn_80309FCC(gPadState, PlayerIndexToPadChannel(S32(p, 0x11ec)));
        if (f > 0.0f) goto ret1;
    }
    if (S32(p, 0x3dc) == 1) {
        f = !padActive6(p) ? 0.0f : fn_80309FCC(gPadState, PlayerIndexToPadChannel(S32(p, 0x11ec)));
        if (f < 0.0f) goto ret1;
    }
    if (S32(p, 0x3dc) == 2) {
        f = !padActive6(p) ? 0.0f : fn_80309F20(gPadState, PlayerIndexToPadChannel(S32(p, 0x11ec)));
        if (f < 0.0f) goto ret1;
    }
    if (S32(p, 0x3dc) == 3) {
        f = !padActive6(p) ? 0.0f : fn_80309F20(gPadState, PlayerIndexToPadChannel(S32(p, 0x11ec)));
        if (f > 0.0f) goto ret1;
    }
    goto ret0;
ret1:
    return 1;
ret0:
    return 0;
}

BOOL fn_802517E4(char* p) { return S32(p, 0x1240) == 0x1a; }
BOOL fn_802517F8(char* p, u8 all) {
    char* s = (char*)PTR(p, 0xbf0);
    if (U8(s, 0x49) == 1) {
        return 1;
    }
    if (U8(s, 0x48) == 1) {
        return 1;
    }
    if (all == 1 && U8(s, 0x4c) == 1) {
        return 1;
    }
    if (all == 1 && U8(s, 0x4d) == 1) {
        return 1;
    }
    if (all == 1 && U8(s, 0x4e) == 1) {
        return 1;
    }
    if (all == 1 && U8(s, 0x4f) == 1) {
        return 1;
    }
    return 0;
}
BOOL fn_802518AC(char* p, u8 v) {
    char* s = (char*)PTR(p, 0xbf0);
    if (U8(s, 0x4a) == 1) return 1;
    if (v == 1 && U8(s, 0x4c) == 1) return 1;
    if (v == 1 && U8(s, 0x4d) == 1) return 1;
    return 0;
}
BOOL fn_8025190C(char* p, u8 v) {
    char* s = (char*)PTR(p, 0xbf0);
    if (U8(s, 0x4b) == 1) return 1;
    if (v == 1 && U8(s, 0x4e) == 1) return 1;
    if (v == 1 && U8(s, 0x4f) == 1) return 1;
    return 0;
}
u8 fn_8025196C(char* p, s32 i) { return btn(p, i); }
bool fn_8025197C(char* p, u8 all) {
    int i;
    u8* s = (u8*)PTR(p, 0xbf0);
    for (i = 0; i < 8; i++) {
        if (!all && i >= 4) {
            return 0;
        }
        if (s[0xb4] == 1 && (i == 2 || i == 4 || i == 5)) {
            continue;
        }
        if (s[i + 0x48] == 1) {
            return 1;
        }
    }
    return 0;
}
#pragma dummy_marker
bool Player_RequestState(char* p, s32 st) {
    if (!Player_CanRequestState(p, st)) {
        return 0;
    }
    if (!(U8(gGameContext, 0x82) & (u8)(1 << S32(p, 0x4))) && S32(p, 0xd60) < 0 && st == 0) {
        S32(p, 0x1244) = 1;
    } else if (U8(p, 0x434) != 0 && st == 0) {
        if (S32(p, 0x1240) == 2) {
            return 0;
        }
        S32(p, 0x1244) = 2;
    } else {
        S32(p, 0x1244) = st;
    }
    U8(p, 0x124c) = 1;
    if (st != 0 && st != 2 && st != 3) {
        U8(p, 0x124d) = 1;
    }
    if (S32(p, 0xd60) < 0 && U8(p, 0xcfe) == 1 && S32(p, 0x1244) != 0) {
        U8(p, 0xcfe) = 0;
    }
    return 1;
}
bool Player_CanRequestState(char* p, s32 st) {
    if (U8(p, 0x124d) == 1) {
        return 0;
    }
    if (U8(p, 0x124c) == 1 && S32(p, 0x1244) != 0 && !(S32(p, 0x1244) == 2 || S32(p, 0x1244) == 3)) {
        return 0;
    }
    if (U8(p, 0x124c) == 1 && S32(p, 0x1244) == 2 && (st == 0 || st == 3)) {
        return 0;
    }
    s32 next = S32(p, 0x1244);
    if (next == 1 && st != 0) {
        return 0;
    }
    if (U8(p, 0xcee) == 1) {
        return 0;
    }
    if (S32(p, 0xd60) >= 0 && U8(p, 0xce8) == 0 && U8(p, 0x1214) != 0 && st != 3) {
        return 0;
    }
    if (U8(p, 0x1215) != 0 && st != 3) {
        return 0;
    }
    if (S32(p, 0x1240) == st) {
        return 0;
    }
    if (next == st) {
        return 0;
    }
    if (U8(gGameContext, 0x7e) != 0 && fn_80236890()) {
        return 0;
    }
    return 1;
}
void fn_80252BAC(char* p, const JGeometry::TVec3<f32>& v) { V3(p, 0x2e8) += v; }
void fn_80252BD0(PlayerTrail* t, const JGeometry::TVec3<f32>& v) {
    V3(t, 0x2dc) += v;
    U8(t, 0x435) = 1;
    for (int i = 0; i < 0x31; i++) {
        t->pos[i] += V3(t, 0x2dc);
    }
}
void fn_80252CF0(PlayerTrail* t, const JGeometry::TVec3<f32>& v) {
    V3(t, 0x2dc) += v;
    pushTrail(t);
    pushTrail(t);
}
void fn_80252F14(char* p, const JGeometry::TVec3<f32>& v) {
    V3(p, 0x2d0) += v;
    U8(p, 0x434) = 1;
}
void Fairy_SetField_0xd28(char* p, u32 v) { S32(p, 0xd28) = v; }
void* Fairy_GetField_0x11b4Ptr(char* p) { return p + 0x11b4; }
void Fairy_SetSubField_0x29c(char* p, u32 v) { S32(PTR(p, 0xbec), 0x29c) = v; }
void Fairy_SetSubField_0x298(char* p, u32 v) { S32(PTR(p, 0xbec), 0x298) = v; }
u32 Fairy_GetSubField_0x294(char* p) { return S32(PTR(p, 0xbec), 0x294); }
u32 Fairy_GetSubField_0x290(char* p) { return S32(PTR(p, 0xbec), 0x290); }
void fn_80252F80(char* p, const JGeometry::TVec3<f32>& pos, s32 a, s32 b, u8 c) {
    V3(p, 0x2c4) = pos;
    S32(p, 0x3e0) = a;
    S32(p, 0xd00) = b;
    if (b == 1) {
        U8(p, 0xcfe) = 1;
    } else {
        U8(p, 0xcfe) = 0;
    }
    U8(p, 0xd04) = c;
}
void EmptyHook_80252FBC(void) {}

extern "C" void fn_8030BD3C(void*, s32);
extern const f32 lbl_8054004C, lbl_80540048, lbl_8054008C, lbl_80540090;
extern f32 lbl_80540080;
extern "C" void Player_GetFormationTarget(char*, JGeometry::TVec3<f32>*);
extern "C" void fn_8027F854(char*, JGeometry::TVec3<f32>*, s32);
extern "C" const JGeometry::TVec2<f32>& fn_8022DFD4(int);
extern "C" u8 fn_8023EBB8(s32);
extern "C" s32 GetPlayerCarriedHandle(s32);
extern "C" u8 fn_802341D0(s32);
extern "C" u8 Player_IsEnabled(s32);
extern "C" int fn_8022D9CC(int);
static inline bool playerInputBusy(u8* s) {
    for (s32 i = 0; i < 8; i++) {
        if (s[0xb4] == 1 && (i == 2 || (u32)(i - 4) <= 1)) continue;
        if (s[i + 0x48] == 1) return true;
    }
    return false;
}
// Keeps the strongest motion of the group on one axis, in whichever direction it already has.
static inline void playerTrackMotion(f32& acc, f32 motion) {
    if (0.0f == acc) acc = motion;
    else if (acc > 0.0f) { if (motion > acc) acc = motion; }
    else if (motion < acc) acc = motion;
}
// The sharing mode of this player's group: 5 when it is alone.
static inline s32 playerShareMode(char* p) {
    if (countSharingH(p) <= 1) return 5;
    if (S32(p, 0xd60) >= 0) return GetPlayerFormation(S32(p, 0xd60));
    return S32(p, 0x120c);
}
// Whether this player moves with the one it is linked to.
static inline bool playerFollowsLink(char* p) {
    if (!(U8(gGameContext, 0x82) & (u8)(1 << S32(p, 4))) && S32(p, 0xd60) < 0) return true;
    if (getModeReal(p) == 4) return linkIdxReal(p) != linkRankReal(p);
    return S32(p, 0xd60) >= 0;
}
#pragma opt_lifetimes on
void Player_Update(char* p) {
    if (U8(p, 0x121f)) return;
    if (U8(p, 0xce8)) return;
    if (U8(p, 0x454)) return;
    if (fn_80270A8C(p)) return;
    {
        bool b = false;
        if (S32(p, 0x1240) == 1 || (U16(p, 0x3c4) >= 0x1bf && U16(p, 0x3c4) < 0x1c6)) {
            b = true;
        }
        if (b) {
            return;
        }
    }
    if (Player_HasCarryAttachment(p)) {
        return;
    }
    if (S32(p, 0x1240) == 0xe) {
        return;
    }
    struct Group {
        static s32 count(char* p, s32& c, s32& i) {
        c = 0;
            for (i = 0; i < 4; i++) {
                if (i == S32(p, 0x4)) {
                    c++;
                } else if (IsPlayerLinked(i)) {
                    if (getLinkTargetReal(p) >= 0) {
                        if (getLinkTargetReal(p) == GetPlayerLinkTargetIndex(i)) {
                            c++;
                        }
                    } else {
                        if (getIdReal(p) == GetPlayerLinkTargetIndex(i)) {
                            c++;
                        }
                    }
                } else if (i == S32(p, 0xd60)) {
                    c++;
                }
            }
            return c;
        }
        static s32 mode(char* p) {
            s32 c, i;
            if (count(p, c, i) <= 1) return 5;
            if (S32(p, 0xd60) >= 0) return GetPlayerFormation(S32(p, 0xd60));
            return S32(p, 0x120c);
        }
    };
    if (Group::mode(p) == 4) {
        return;
    }
    JGeometry::TVec3<f32>& pos = *(JGeometry::TVec3<f32>*)(p + 8);
    if ((S32(p, 0xd60) >= 0 && S32(p, 0xd9c) < 0 && S32(p, 0xdac) < 0) || U8(p, 0x1216)) {
        bool blocked;
        if (playerFollowsLink(p)) {
            blocked = ((bool (*)(s32))fn_80233EDC)(ResolveLinkedPlayerIndex(S32(p, 4)));
        } else {
            blocked = S32(p, 0x1240) == 0x1b || S32(p, 0x1244) == 0x1b;
        }
        if (blocked) return;
        if (S32(p, 0x1240) == 0x19) return;
        if (S32(p, 0x122c) > 0) return;

        JGeometry::TVec3<f32> target;
        Player_GetFormationTarget(p, &target);
        JGeometry::TVec3<f32> delta = target - pos;
        if (!U8(p, 0x1216)) delta.z = sPlayerZeroF;
        f32 distance = delta.length();
        f32 speed;
        if (S32(p, 0x1218) > 0) {
            speed = lbl_8054004C;
        } else {
            speed = playerInputBusy((u8*)PTR(p, 0xbf0)) ? lbl_8054008C : lbl_80540090;
        }
        if (distance >= speed) {
            delta.normalize();
            delta.scale(speed);
            pos += delta;
        } else {
            pos.set(target);
            U8(p, 0x1216) = 0;
            if (!U8(p, 0x1214) && S32(p, 0x1218) == 0) U8(p, 0x1217) = 1;
            if (S32(p, 0xd60) >= 0 && U8(p, 0x1214) == 1) U8(p, 0x1215) = 1;
            fn_8030BD3C(PTR(p, 0xbec), S32(p, 4));
        }
        return;
    }
    s32 firstPartner = S32(p, 0xd9c);
    if (firstPartner >= 0 || S32(p, 0xdac) >= 0) {
        JGeometry::TVec3<f32> target;
        if (firstPartner >= 0) target.set(*(JGeometry::TVec3<f32>*)GetPlayerPosition(firstPartner));
        else target.set(*(JGeometry::TVec3<f32>*)GetPlayerPosition(S32(p, 0xdac)));
        switch (S32(p, 0x3dc)) {
        case 0: target.x -= lbl_80540070; break;
        case 1: target.x += lbl_80540070; break;
        case 2: target.y -= lbl_80540070; break;
        case 3: target.y += lbl_80540070; break;
        }
        JGeometry::TVec3<f32> delta = target - pos;
        delta.z = sPlayerZeroF;
        f32 distance = delta.length();
        if (playerInputBusy((u8*)PTR(p, 0xbf0))) {
            delta.normalize();
            delta.scale(lbl_8054008C);
            pos.x += delta.x;
            pos.y += delta.y;
        } else if (distance >= 3.0f) {
            delta.normalize();
            delta.scale(3.0f);
            pos.x += delta.x;
            pos.y += delta.y;
        } else {
            pos.x = target.x;
            pos.y = target.y;
        }
        return;
    }
    for (s32 i = 0; i < 4; ++i) {
        if (i != S32(p, 4) && isSamePlayerGroup(i, S32(p, 4)) && fn_8023EBB8(i)) {
            char* actor = (char*)ActorPool_GetByHandle(GetActorPool(), GetPlayerCarriedHandle(i));
            if (actor && S32(actor, 0x1a4)) {
                pos.set(*(JGeometry::TVec3<f32>*)(p + 0x14));
                return;
            }
        }
    }
    if (Group::mode(p) == 5) return;
    if (Player_IsPushing(p)) return;
    const s32 room = S32(p, 0x3b4);
    if (((SceneRooms*)GetAreaManager())->getFlag(room)) return;
    if (!fn_802341D0(S32(p, 4))) return;

    f32 x = sPlayerZeroF;
    f32 y = x;
    for (s32 i = 0; i < 4; ++i) {
        if (!Player_IsEnabled(i) || !isSamePlayerGroup(i, S32(p, 4))) continue;
        if (fn_8022D930(i) || fn_8022D894(i) || (u8)fn_8022D9CC(i)) {
            JGeometry::TVec3<f32> target;
            fn_8027F854(p, &target, i);
            JGeometry::TVec3<f32> delta = target - pos;
            delta.z = sPlayerZeroF;
            if (delta.length() >= lbl_80540080) {
                delta.normalize();
                delta.scale(lbl_80540080);
                pos.x += delta.x;
                pos.y += delta.y;
            } else {
                pos.x = target.x;
                pos.y = target.y;
            }
            return;
        }
        const JGeometry::TVec2<f32> motion = fn_8022DFD4(i);
        playerTrackMotion(x, motion.x);
        playerTrackMotion(y, motion.y);
    }
    if ((x > 0.0f && F32((char*)PTR(p, 0xbf0), 0x14) >= 0.0f) ||
        (x < 0.0f && F32((char*)PTR(p, 0xbf0), 0x14) <= 0.0f)) {
        pos.x += x - F32((char*)PTR(p, 0xbf0), 0x14);
    }
    if ((y > 0.0f && F32((char*)PTR(p, 0xbf0), 0x18) >= 0.0f) ||
        (y < 0.0f && F32((char*)PTR(p, 0xbf0), 0x18) <= 0.0f)) {
        pos.y += y - F32((char*)PTR(p, 0xbf0), 0x18);
    }
}
#pragma opt_lifetimes reset

#pragma opt_lifetimes off
void Player_PreUpdate(char* p) {
    if (U8(p, 0xcac) != 0) {
        if (S32(p, 0x1234) == 1) {
            if (fn_80309D90(gPadState, PlayerIndexToPadChannel(S32(p, 0x11ec))) > sPlayerZeroF) {
                S32(p, 0x1234) = 0;
            }
        }
        if (S32(p, 0x11f0) > 0) {
            S32(p, 0x11f0)--;
        }
        if (U8(p, 0x13b8) != 0) {
            U8(PTR(gGraphicsMgr, 0x20), 0x216) = 1;
        }
        void* e = PTR(p, 0x12c4);
        if (e != NULL) {
            if (U8(gGameContext, 0x94) == 1 || U8(p, 0x121f) != 0 || U8(p, 0x454) != 0) {
                S32(e, 0xf4) |= 4;
                S32(PTR(p, 0x12c4), 0xf4) |= 2;
            } else {
                S32(e, 0xf4) &= ~4;
                S32(PTR(p, 0x12c4), 0xf4) &= ~2;
            }
        }
        void* e2 = PTR(p, 0x12c8);
        if (e2 != NULL) {
            if (U8(gGameContext, 0x94) == 1 || U8(p, 0x121f) != 0 || U8(p, 0x454) != 0) {
                S32(e2, 0xf4) |= 4;
                S32(PTR(p, 0x12c8), 0xf4) |= 2;
            } else {
                S32(e2, 0xf4) &= ~4;
                S32(PTR(p, 0x12c8), 0xf4) &= ~2;
            }
        }
        if (U8(gGameContext, 0x94) == 1 || U8(p, 0x121f) != 0) {
            fn_80270D08(p);
            fn_80286688(p);
            fn_80265E88(p);
            char* q = p;
            for (s32 i = 0; i < 5; i++) {
                S32(q, 0xdb0) = -1;
                S32(q, 0x1030) = -1;
                S32(q, 0xdb4) = -1;
                S32(q, 0x1034) = -1;
                S32(q, 0xdb8) = -1;
                S32(q, 0x1038) = -1;
                S32(q, 0xdbc) = -1;
                S32(q, 0x103c) = -1;
                S32(q, 0xdc0) = -1;
                S32(q, 0x1040) = -1;
                S32(q, 0xdc4) = -1;
                S32(q, 0x1044) = -1;
                S32(q, 0xdc8) = -1;
                S32(q, 0x1048) = -1;
                S32(q, 0xdcc) = -1;
                S32(q, 0x104c) = -1;
                S32(q, 0xdd0) = -1;
                S32(q, 0x1050) = -1;
                S32(q, 0xdd4) = -1;
                S32(q, 0x1054) = -1;
                S32(q, 0xdd8) = -1;
                S32(q, 0x1058) = -1;
                S32(q, 0xddc) = -1;
                S32(q, 0x105c) = -1;
                S32(q, 0xde0) = -1;
                S32(q, 0x1060) = -1;
                S32(q, 0xde4) = -1;
                S32(q, 0x1064) = -1;
                S32(q, 0xde8) = -1;
                S32(q, 0x1068) = -1;
                S32(q, 0xdec) = -1;
                S32(q, 0x106c) = -1;
                q += 0x40;
            }
            return;
        }
        V3(p, 0x2f4).x = sPlayerZeroF;
        V3(p, 0x2f4).y = sPlayerZeroF;
        V3(p, 0x2f4).z = lbl_80540094;
        V3(p, 0x2f4) += V3(p, 0x8);
        S32(p, 0xc0c) = S32(p, 0xc08);
        void* b = PTR(p, 0xbf0);
        F32(b, 0x14) = sPlayerZeroF;
        F32(b, 0x18) = sPlayerZeroF;
        if (U8(gGameContext, 0x80) == 0) {
            fn_802490A8(p);
        }
        fn_8026FD14(p);
        Player_UpdateTrailAndMove(p);
        if (U8(gGameContext, 0x80) != 0) {
            S32(p, 0xd38)++;
            S32(p, 0x1208)++;
            if (S32(p, 0xd38) == 0x10) {
                SpawnParticleEffect(S32(p, 0x3b4), p + 0x8, lbl_80540030, 0x418, 0, 1, 0, 0, 1);
                SpawnParticleEffect(S32(p, 0x3b4), p + 0x8, lbl_80540030, 0x419, 0, 1, 0, 0, 1);
                SpawnParticleEffect(S32(p, 0x3b4), p + 0x8, lbl_80540030, 0x41a, 0, 1, 0, 0, 1);
                PlayPlayerSound(p, 0x4004e);
            } else if (S32(p, 0xd38) == 0x83) {
                U8(p, 0xc80) = 1;
                PlayPlayerSound(p, 0x20043);
            }
            if ((U8(gGameContext, 0x82) & (u8)(1 << S32(p, 0x4))) != 0) {
                switch (S32(p, 0x4)) {
                case 0:
                    if (S32(p, 0xd38) == 0xc0) {
                        ScreenEffects_Start(PTR(gGraphicsMgr, 0x30), S32(p, 0x3b4), p + 0x8, 1);
                        if ((u8)Pad_IsGbaActive(gPadState, PlayerIndexToPadChannel(S32(p, 0x11ec)))) {
                            fn_8030381C(S32(p, 0x4));
                        }
                        if (S32(p, 0x3b4) >= 8) {
                            fn_8030381C(S32(p, 0x4));
                        }
                        PlayMenuSound(gSoundMgr, 0x25, (s8)S32(p, 0x4));
                    } else if (S32(p, 0xd38) == 0xe0) {
                        fn_8043A170(S32(p, 0x4), 0);
                    }
                    break;
                case 1:
                    if (S32(p, 0xd38) == 0xe0) {
                        ScreenEffects_Start(PTR(gGraphicsMgr, 0x30), S32(p, 0x3b4), p + 0x8, 1);
                        if ((u8)Pad_IsGbaActive(gPadState, PlayerIndexToPadChannel(S32(p, 0x11ec)))) {
                            fn_8030381C(S32(p, 0x4));
                        }
                        if (S32(p, 0x3b4) >= 8) {
                            fn_8030381C(S32(p, 0x4));
                        }
                        PlayMenuSound(gSoundMgr, 0x25, (s8)S32(p, 0x4));
                    } else if (S32(p, 0xd38) == 0x100) {
                        fn_8043A170(S32(p, 0x4), 0);
                    }
                    break;
                case 2:
                    if (S32(p, 0xd38) == 0xf8) {
                        ScreenEffects_Start(PTR(gGraphicsMgr, 0x30), S32(p, 0x3b4), p + 0x8, 1);
                        if ((u8)Pad_IsGbaActive(gPadState, PlayerIndexToPadChannel(S32(p, 0x11ec)))) {
                            fn_8030381C(S32(p, 0x4));
                        }
                        if (S32(p, 0x3b4) >= 8) {
                            fn_8030381C(S32(p, 0x4));
                        }
                        PlayMenuSound(gSoundMgr, 0x25, (s8)S32(p, 0x4));
                    } else if (S32(p, 0xd38) == 0x118) {
                        fn_8043A170(S32(p, 0x4), 0);
                    }
                    break;
                case 3:
                    if (S32(p, 0xd38) == 0x108) {
                        ScreenEffects_Start(PTR(gGraphicsMgr, 0x30), S32(p, 0x3b4), p + 0x8, 1);
                        if ((u8)Pad_IsGbaActive(gPadState, PlayerIndexToPadChannel(S32(p, 0x11ec)))) {
                            fn_8030381C(S32(p, 0x4));
                        }
                        if (S32(p, 0x3b4) >= 8) {
                            fn_8030381C(S32(p, 0x4));
                        }
                        PlayMenuSound(gSoundMgr, 0x25, (s8)S32(p, 0x4));
                    } else if (S32(p, 0xd38) == 0x128) {
                        fn_8043A170(S32(p, 0x4), 0);
                    }
                    break;
                }
            }
        } else {
            fn_80285E58(p);
        }
        Player_UpdateMagnifyingLens(p);
        fn_80276538(p);
        fn_80276078(p);
        fn_8030B774(S32(p, 0xbec));
        Player_UpdateSoundSources(p);
        if (S32(p, 0xd48) > 0) {
            S32(p, 0xd48)--;
        }
    }
}
#pragma opt_lifetimes reset
struct PlayerKills { u8 pad[0xc1c]; s32 m[13]; };
inline void initItemState(char* p) {
    S32(p, 0xc10) = S32(GetAreaManager(), 0x48);
    S32(p, 0xc14) = S32(GetAreaManager(), 0x4c);
    S32(p, 0xc18) = 1;
    U8(p, 0xb7a) = 0;
    U8(p, 0xb7b) = 0;
    if (U8(gGameContext, 0x7f) != 0) {
        if (S32(p, 0xd60) >= 0) {
            S32(p, 0xbf8) = 0x10;
        } else {
            S32(p, 0xbf8) = fn_8040305C(fn_804033D4(S32(p, 0x4))) * 4;
        }
    } else {
        S32(p, 0xbf8) = fn_8040305C(fn_804033D4(S32(p, 0x4))) * 4;
    }
    if (U8(gGameContext, 0x7f) != 0) {
        F32(p, 0xb90) = 0.0f;
    } else {
        F32(p, 0xb90) = 85.333336f;
    }
    S32(p, 0xc08) = 0x180;
    S32(p, 0xc0c) = 0x180;
    S32(p, 0xbfc) = S32(p, 0xbf8) - 4;
}
void fn_802544B0(char* p) {
    initItemState(p);
    if (U8(gGameContext, 0x7f) != 0) {
        if (S32(p, 0xd60) >= 0) {
            S32(p, 0xc04) = 0;
        } else {
            S32(p, 0xc04) = 0;
        }
    } else {
        S32(p, 0xc04) = 0;
    }
    for (int i = 0; i < 13; i++) {
        ((PlayerKills*)p)->m[i] = 0;
    }
    S32(p, 0xc50) = 0;
    S32(p, 0xc54) = 0;
    S32(p, 0xc58) = 0;
    S32(p, 0xc5c) = 0;
    S32(p, 0xc60) = 0;
    S32(p, 0xc64) = 0;
    S32(p, 0xc68) = 0;
    S32(p, 0xc6c) = 0;
    S32(p, 0xc70) = 0;
    S32(p, 0xc74) = 0;
    S32(p, 0xc78) = 0;
    S32(p, 0xc7c) = 0;
}
extern u8 gSaveSlots[];
extern u8 gGameSharedState[];
extern "C" void* lbl_8053AD70;
extern const f32 lbl_80540048;
extern const f32 lbl_80540058;
extern "C" u8 fn_802DE814(void);
extern "C" u8 fn_802DEBF8(void);
void PlayerMapCollision_Reset(void*);
void fn_8027221C(char*, s32);
void fn_8027023C(char*);
void fn_8030BD3C(void*, s32);
void fn_8037AE00(void*);

inline BOOL stageCleared(s32 a, s32 b) {
    if (a < 0 || a > 7) return FALSE;
    if (b < 0 || b > 3) return FALSE;
    return ((1 << (b + a * 4)) & *(u32*)(gSaveSlots + *(s32*)(gSaveSlots + 0x10) * 0xc8 + 0x28)) != 0;
}

inline BOOL curStageCleared() {
    s32 a = S32(GetAreaManager(), 4);
    s32 b = S32(GetAreaManager(), 8);
    return stageCleared(a, b);
}

inline BOOL isCurStageCleared() { return curStageCleared(); }

inline BOOL isLinkTarget(s32 linked, s32 i) { return linked == GetPlayerLinkTargetIndex(i); }

inline s32 linkRankLive(char* p) {
    if (S32(p, 0xd60) < 0) {
        return 0;
    }
    s32 c = 0;
    for (s32 i = 0; i < S32(p, 0x4); i++) {
        if (isLinkTarget(S32(p, 0xd60), i)) {
            c++;
        }
    }
    return c + 1;
}

inline void offsetFrom(JGeometry::TVec3<f32>& out, const JGeometry::TVec3<f32>& a, const JGeometry::TVec3<f32>& b) {
    JGeometry::TVec3<f32> t(a);
    t -= b;
    out = t;
}

inline void warpTo(char* p, const JGeometry::TVec3<f32>& v, s32 frame, u8 a, s8 b, s8 c, u8 check) {
    *(JGeometry::TVec3<f32>*)(p + 0x32c) = v;
    if (frame >= 0) {
        U16(p, 0x450) = frame;
    }
    U8(p, 0xca2) = a;
    *(s8*)(p + 0xca3) = b;
    *(s8*)(p + 0xca4) = c;
    if (check == 1) {
        JGeometry::TVec3<f32> d;
        offsetFrom(d, *(JGeometry::TVec3<f32>*)(p + 0x8), v);
        if (PSVECMag((Vec*)&d) >= 0.1f) {
            fn_8024B2E0(p);
        }
    }
    if (frame != 0xc3) {
        U8(p, 0xcfe) = 0;
    }
}

struct PlayerSlots {
    u8 pad[0xdb0];
    s32 a[80];
    s32 b[80];
    s32 c[80];
};

void fn_80254660(char* p) { initItemState(p); }

void fn_80254744(char* p) {
    if (S32(p, 0xd00) >= 2 && isCurStageCleared()) {
        S32(p, 0xd00) = 0;
        U8(p, 0xcfe) = 0;
    }
    if (U8(gGameContext, 0x7f) == 0 && (U8(gGameContext, 0x82) & (u8)(1 << S32(p, 0x4))) == 0) {
        U8(p, 0xcac) = 0;
        S32(p, 0xd60) = -1;
        S32(p, 0x11ec) = -1;
        S32(p, 0x1244) = 1;
        S32(p, 0x1240) = 1;
        S32(p, 0x1248) = 1;
    } else if (U8(gGameContext, 0x7f) != 0 && fn_802DE814() && (U8(gGameContext, 0x82) & (u8)(1 << S32(p, 0x4))) == 0) {
        U8(p, 0xcac) = 0;
        S32(p, 0xd60) = -1;
        S32(p, 0x11ec) = -1;
        S32(p, 0x1244) = 1;
        S32(p, 0x1240) = 1;
        S32(p, 0x1248) = 1;
    } else if (fn_802DEBF8() || U8(gGameContext, 0x7e) == 0) {
        U8(p, 0xcac) = 1;
        S32(p, 0x11ec) = 0;
        if (S32(p, 0x4) == 0) {
            S32(p, 0xd60) = -1;
        } else {
            S32(p, 0xd60) = 0;
        }
        S32(p, 0x1244) = 0;
        S32(p, 0x1240) = 0;
        S32(p, 0x1248) = 0;
    } else if (Game_CountActivePlayers(gGameContext) == 2) {
        U8(p, 0xcac) = 1;
        s32 me = S32(p, 0x4);
        if ((U8(gGameContext, 0x82) & (u8)(1 << me)) != 0) {
            S32(p, 0xd60) = -1;
            S32(p, 0x11ec) = S32(p, 0x4);
        } else {
            S32(p, 0xd60) = me - 2;
            S32(p, 0x11ec) = S32(p, 0xd60);
        }
        S32(p, 0x1244) = 0;
        S32(p, 0x1240) = 0;
        S32(p, 0x1248) = 0;
    } else if (Game_CountActivePlayers(gGameContext) == 3) {
        U8(p, 0xcac) = 1;
        if ((U8(gGameContext, 0x82) & (u8)(1 << S32(p, 0x4))) != 0) {
            S32(p, 0xd60) = -1;
            S32(p, 0x11ec) = S32(p, 0x4);
        } else {
            s32 v = S32(gGameSharedState, SHARED_STATE_OFFSET(0x64));
            if (v < 0 || v >= 3) {
                S32(p, 0xd60) = 0;
            } else {
                S32(p, 0xd60) = v;
            }
            S32(p, 0x11ec) = S32(p, 0xd60);
        }
        S32(p, 0x1244) = 0;
        S32(p, 0x1240) = 0;
        S32(p, 0x1248) = 0;
    } else {
        U8(p, 0xcac) = 1;
        S32(p, 0xd60) = -1;
        s32 me = S32(p, 0x4);
        if ((U8(gGameContext, 0x82) & (u8)(1 << me)) != 0) {
            S32(p, 0x11ec) = me;
            S32(p, 0x1244) = 0;
            S32(p, 0x1240) = 0;
            S32(p, 0x1248) = 0;
        } else {
            S32(p, 0x11ec) = -1;
            S32(p, 0x1244) = 1;
            S32(p, 0x1240) = 1;
            S32(p, 0x1248) = 1;
        }
    }

    if (S32(p, 0xd60) >= 0 && U8(p, 0xcfe) == 0) {
        V3(p, 0x2c4) = *(JGeometry::TVec3<f32>*)GetPlayerPosition(S32(p, 0xd60));
        if (U8(p, 0xd04) != 0) {
            F32(p, 0x2c8) += lbl_80540070 * linkRankLive(p);
        } else {
            F32(p, 0x2c4) += lbl_80540070 * linkRankLive(p);
        }
    }
    U8(p, 0x11ea) = 1;
    V3(p, 0x8) = V3(p, 0x2c4);
    V3(p, 0x2f4) = V3(p, 0x8);
    V3(p, 0xcbc) = V3(p, 0x2f4);
    V3(p, 0xcb0) = V3(p, 0xcbc);
    V3(p, 0xcd4) = V3(p, 0xcb0);
    V3(p, 0xcc8) = V3(p, 0xcd4);
    V3(p, 0x32c) = V3(p, 0xcc8);
    V3(p, 0xd1c) = V3(p, 0x32c);
    if (S32(p, 0xd00) == 2) {
        F32(p, 0x334) = F32(p, 0x10) = lbl_80540030;
    }
    V3(p, 0x318) = V3(p, 0x8);
    V3(p, 0x14) = V3(p, 0x8);
    V3(p, 0x20) = V3(p, 0x14);
    V3(p, 0x2c) = V3(p, 0x20);
    U8(p, 0x3c0) = 0;
    U8(p, 0x3c1) = 0;
    U8(p, 0x3c2) = 0;
    if (U8(p, 0xcfe) == 1) {
        S32(p, 0x120c) = 4;
        S32(p, 0x1210) = 4;
    } else {
        S32(p, 0x120c) = 5;
        S32(p, 0x1210) = 5;
    }
    U8(p, 0x121c) = 0;
    U8(p, 0x121d) = 0;
    U8(p, 0x121f) = 0;
    S32(p, 0x1220) = 0;
    V3(p, 0x1258) = V3(p, 0x8);
    U8(p, 0x434) = 0;
    U8(p, 0x435) = 0;
    F32(p, 0x2d0) = F32(p, 0x2d4) = F32(p, 0x2d8) = sPlayerZeroF;
    F32(p, 0x2dc) = F32(p, 0x2e0) = F32(p, 0x2e4) = sPlayerZeroF;
    F32(p, 0x2e8) = F32(p, 0x2ec) = F32(p, 0x2f0) = sPlayerZeroF;
    S32(p, 0x3b4) = 0;
    S32(p, 0x3b8) = 0;
    S32(p, 0xce4) = 0;
    S32(p, 0xce0) = 0;
    S32(p, 0x3bc) = S32(p, 0x3b4);
    S32(p, 0xd28) = S32(p, 0x3b4);
    U8(p, 0x455) = 0;
    S32(p, 0x3f0) = S32(p, 0x3e4) = S32(p, 0x3dc) = S32(p, 0x3e8) = S32(p, 0x3ec) = S32(p, 0x3e0);
    U8(p, 0x124d) = 0;
    U8(p, 0x124c) = 0;
    U8(p, 0x458) = 0;
    U8(p, 0x459) = 0;
    S32(p, 0x3f4) = 0;
    U8(p, 0x3f8) = U8(p, 0x3f9) = 0;
    U8(p, 0x3fa) = U8(p, 0x3fb) = 0;
    U8(p, 0x3fc) = U8(p, 0x3fd) = 0;
    U8(p, 0x3fe) = 0;
    S32(p, 0x3b0) = 0;
    U8(p, 0x437) = U8(p, 0x3f8);
    U8(p, 0x438) = U8(p, 0x3f9);
    U8(p, 0x439) = U8(p, 0x3fa);
    U8(p, 0x43a) = U8(p, 0x3fb);
    U8(p, 0x43b) = U8(p, 0x3fc);
    U8(p, 0x43c) = U8(p, 0x3fd);
    U8(p, 0x3ff) = 0;
    U8(p, 0x400) = 0;
    U8(p, 0x401) = 0;
    U8(p, 0x402) = 0;
    U8(p, 0x403) = 0;
    U8(p, 0x404) = 0;
    S32(p, 0x40c) = 0;
    S32(p, 0x408) = 0;
    F32(p, 0x410) = sPlayerZeroF;
    if (S32(p, 0x1240) == 1) {
        U16(p, 0x3c4) = 0x31d;
    } else {
        switch (S32(p, 0x3dc)) {
        case 0:
            U16(p, 0x3c4) = 0x3c;
            break;
        case 0x1c1:
            U16(p, 0x3c4) = 0x3d;
            break;
        case 1:
            goto defaultFrame;
        default:
        defaultFrame:
            U16(p, 0x3c4) = 0x3e;
            break;
        case 3:
            U16(p, 0x3c4) = 0x3f;
            break;
        }
    }
    U16(p, 0x3c6) = U16(p, 0x3c4);
    U8(p, 0x458) = 0;
    S32(p, 0x45c) = 0;
    U8(p, 0x43d) = 0;
    U8(p, 0x3d8) = 0;
    U8(p, 0x3d9) = 0;
    *(s8*)(p + 0xca3) = -0x80;
    *(s8*)(p + 0xca4) = -0x80;
    fn_80276538(p);
    fn_80276078(p);
    S32(p, 0xbf4) = 0;
    S32(p, 0x464) = 0;
    S32(p, 0x468) = 0;
    S32(p, 0x46c) = 0;
    S32(p, 0x470) = 0;
    F32(p, 0x474) = sPlayerZeroF;
    F32(p, 0x478) = sPlayerZeroF;
    F32(p, 0x47c) = sPlayerZeroF;
    U8(p, 0x484) = 0;
    S32(p, 0x480) = 0;
    S32(p, 0x488) = 0;
    S32(p, 0x48c) = 0;
    U8(p, 0x490) = 0;
    U8(p, 0x491) = 0;
    U8(p, 0x457) = 0;
    U8(p, 0xcad) = 0;
    U8(p, 0xcae) = 0;
    U8(p, 0xcaf) = 0;
    U8(p, 0xd64) = 0;
    S32(p, 0xd6c) = 0x4e554c4c;
    PlayerMapCollision_Reset(PTR(p, 0xbf0));
    U8(p, 0xce8) = 0;
    U8(p, 0xce9) = 1;
    S32(p, 0xcf4) = 0x29;
    S32(p, 0xcf8) = 0x29;
    U8(p, 0xcea) = 0;
    U8(p, 0xceb) = 0;
    U8(p, 0xcec) = 0;
    U8(p, 0xcf2) = 0;
    U8(p, 0xced) = 0;
    U8(p, 0xcf1) = 0;
    U8(p, 0xcf0) = 0;
    F32(p, 0x344) = sPlayerZeroF;
    F32(p, 0x348) = sPlayerZeroF;
    F32(p, 0x34c) = sPlayerZeroF;
    F32(p, 0x350) = sPlayerZeroF;
    F32(p, 0x354) = sPlayerZeroF;
    F32(p, 0x358) = sPlayerZeroF;
    F32(p, 0x35c) = sPlayerZeroF;
    F32(p, 0x360) = sPlayerZeroF;
    F32(p, 0x364) = sPlayerZeroF;
    F32(p, 0xd78) = sPlayerZeroF;
    F32(p, 0xd7c) = sPlayerZeroF;
    F32(p, 0xd80) = sPlayerZeroF;
    F32(p, 0x414) = sPlayerZeroF;
    F32(p, 0x418) = sPlayerZeroF;
    F32(p, 0x41c) = sPlayerZeroF;
    F32(p, 0x420) = sPlayerZeroF;
    F32(p, 0x424) = sPlayerZeroF;
    F32(p, 0x428) = sPlayerZeroF;
    F32(p, 0x368) = sPlayerZeroF;
    F32(p, 0x36c) = sPlayerZeroF;
    F32(p, 0x370) = sPlayerZeroF;
    F32(p, 0x38c) = sPlayerZeroF;
    F32(p, 0x390) = sPlayerZeroF;
    F32(p, 0x374) = sPlayerZeroF;
    F32(p, 0x378) = sPlayerZeroF;
    F32(p, 0x37c) = sPlayerZeroF;
    F32(p, 0x2b8) = sPlayerZeroF;
    F32(p, 0x2bc) = sPlayerZeroF;
    F32(p, 0x2c0) = sPlayerZeroF;
    if (U8(gGameContext, 0x7f) != 0) {
        U8(p, 0xc80) = 1;
    } else {
        U8(p, 0xc80) = 0;
    }
    F32(p, 0xc98) = F32(p, 0xc94) = F32(p, 0xc90) = F32(p, 0xc8c) = F32(p, 0xc88) = F32(p, 0xc84) = lbl_80540030;
    S32(p, 0xc9c) = 0;
    fn_8027221C(p, 0);
    U8(p, 0xcfc) = 0;
    U8(p, 0xcfd) = 0;
    S32(p, 0xd08) = -1;
    S32(p, 0xd0c) = 0;
    U8(p, 0xd2c) = 0;
    U8(p, 0xd2d) = 0;
    S32(p, 0xd30) = 0;
    S32(p, 0x494) = 0;
    U8(p, 0x498) = 0;
    U8(p, 0x499) = 0;
    S32(p, 0x49c) = -1;
    U8(p, 0xd34) = 0;
    U8(p, 0xc00) = 0;
    U8(p, 0xd35) = 0;
    S32(p, 0xd70) = -1;
    S32(p, 0xd68) = -1;
    S32(p, 0xd88) = -1;
    S32(p, 0xd8c) = -1;
    S32(p, 0xd94) = -1;
    S32(p, 0xda0) = -1;
    S32(p, 0xd98) = 0;
    S32(p, 0xd9c) = -1;
    S32(p, 0xda4) = -1;
    S32(p, 0xda8) = 0;
    S32(p, 0xdac) = -1;
    for (int i = 0; i < 80; i++) {
        ((PlayerSlots*)p)->a[i] = -1;
        ((PlayerSlots*)p)->b[i] = -1;
        ((PlayerSlots*)p)->c[i] = -1;
    }
    S32(p, 0x1170) = 0;
    S32(p, 0xb00) = -1;
    S32(p, 0xb40) = -1;
    S32(p, 0xb04) = -1;
    S32(p, 0xb44) = -1;
    S32(p, 0xb08) = -1;
    S32(p, 0xb48) = -1;
    S32(p, 0xb7c) = -1;
    S32(p, 0xb74) = 0;
    S32(p, 0xb0c) = -1;
    S32(p, 0xb4c) = -1;
    S32(p, 0xb10) = -1;
    S32(p, 0xb50) = -1;
    S32(p, 0xb14) = -1;
    S32(p, 0xb54) = -1;
    S32(p, 0xb80) = -1;
    S32(p, 0xb30) = -1;
    S32(p, 0xb34) = -1;
    S32(p, 0xb18) = -1;
    S32(p, 0xb1c) = -1;
    S32(p, 0xb5c) = -1;
    S32(p, 0xb20) = -1;
    S32(p, 0xb60) = -1;
    S32(p, 0xb24) = -1;
    S32(p, 0xb64) = -1;
    U8(p, 0xb78) = 0;
    S32(p, 0xb28) = -1;
    S32(p, 0xb2c) = -1;
    U8(p, 0xbb8) = 0;
    S32(p, 0xb38) = -1;
    S32(p, 0xb6c) = -1;
    U8(p, 0xb68) = 0;
    S32(p, 0xb3c) = -1;
    S32(p, 0xb70) = -1;
    S32(p, 0xb58) = -1;
    U8(p, 0xb99) = 0;
    U8(p, 0xb9e) = 0;
    U8(p, 0xb9f) = 0;
    S32(p, 0xba0) = 0;
    U8(p, 0xba4) = 0;
    U8(p, 0xb9a) = 0;
    U8(p, 0xb9b) = 0;
    U8(p, 0xb9c) = 0;
    S32(p, 0xbb4) = -1;
    U8(p, 0xbb9) = 0;
    U8(p, 0xbba) = 0;
    F32(p, 0xbbc) = lbl_80540048;
    U8(p, 0xbd4) = 0;
    S32(p, 0xbc0) = 0;
    S32(p, 0xbac) = 0;
    U8(p, 0xb79) = 0;
    U8(p, 0x1204) = 0;
    U8(p, 0xca0) = 0xff;
    U8(p, 0xca1) = 0xff;
    U8(p, 0xca2) = 0xff;
    S32(p, 0xca8) = 0;
    S32(p, 0x1264) = 0;
    S32(p, 0x11dc) = 0;
    S32(p, 0x1274) = 0;
    S32(p, 0x128c) = 0;
    S32(p, 0x12b0) = 0;
    S32(p, 0x12b4) = 0;
    S32(p, 0x12b8) = 0;
    S32(p, 0x12bc) = 0;
    S32(p, 0x12c0) = -1;
    S32(p, 0x12c4) = 0;
    S32(p, 0x12c8) = 0;
    S32(p, 0x12cc) = 0;
    S32(p, 0x12e4) = 0;
    S32(p, 0x1308) = 0;
    S32(p, 0x132c) = 0;
    S32(p, 0x1350) = 0;
    S32(p, 0x1354) = 0;
    S32(p, 0x1358) = 0;
    S32(p, 0x136c) = 0;
    S32(p, 0x1370) = 0;
    S32(p, 0x135c) = 0;
    S32(p, 0x1374) = 0;
    S32(p, 0x1378) = 0;
    S32(p, 0x1368) = 0;
    S32(p, 0x1360) = 0;
    S32(p, 0x1364) = 0;
    S32(p, 0x137c) = 0;
    S32(p, 0x1380) = 0;
    S32(p, 0x1384) = 0;
    S32(p, 0x1388) = 0;
    S32(p, 0x138c) = 0;
    S32(p, 0x1390) = 0;
    S32(p, 0x1394) = 0;
    S32(p, 0x139c) = S32(p, 0x4);
    S32(p, 0x13a0) = 0;
    S32(p, 0x13ac) = S32(p, 0x4);
    S32(p, 0x13b0) = 1;
    S32(p, 0xd74) = 0;
    U8(p, 0x11e0) = 0;
    S32(p, 0x11b0) = 0;
    fn_8027023C(p);
    U8(p, 0x11e9) = 0;
    U8(p, 0x1174) = 0;
    U8(p, 0x454) = 0;
    U8(p, 0x456) = 0;
    U16(p, 0x452) = 0;
    S32(p, 0xd38) = 0;
    S32(p, 0xd3c) = -1;
    S32(p, 0xd44) = -1;
    U8(p, 0xd4c) = 0;
    U8(p, 0xd4d) = 0;
    U8(p, 0xd4e) = 0;
    S32(p, 0xd50) = 0;
    S32(p, 0x11f4) = 0;
    S32(p, 0xd54) = 0;
    S32(p, 0xd58) = 0;
    S32(p, 0x11f8) = -1;
    S32(p, 0x1230) = -1;
    S32(p, 0x1234) = 0;
    U8(p, 0xafc) = 0;
    U8(p, 0xb9d) = 0;
    U8(p, 0xd5c) = 0;
    S32(p, 0x11fc) = -1;
    U8(p, 0x460) = 0;
    U8(p, 0xb84) = 0;
    V3(p, 0x11b4) = V3(p, 0x8);
    U16(p, 0x11c0) = 0;
    U8(p, 0xcee) = 0;
    U8(p, 0xcef) = 0;
    U8(p, 0x42c) = 0;
    S32(p, 0xbe0) = 0;
    S32(p, 0x430) = 0;
    U8(p, 0x42d) = 0;
    U8(p, 0x43e) = 0;
    U8(p, 0x43f) = 0;
    U8(p, 0x440) = 0;
    U8(p, 0x441) = 0;
    F32(p, 0x444) = sPlayerZeroF;
    S32(p, 0xbd8) = 0;
    U8(p, 0xbdc) = 0;
    S32(p, 0xbe4) = 0;
    U8(p, 0xbe8) = 0;
    U8(p, 0x1214) = 0;
    U8(p, 0x1216) = 0;
    U8(p, 0x1215) = 0;
    U8(p, 0x1217) = 0;
    S32(p, 0x1218) = 0;
    S32(p, 0x1224) = 0;
    S32(p, 0x123c) = 0;
    S32(p, 0x1228) = 0;
    S32(p, 0x122c) = 0;
    S32(p, 0x1238) = 0;
    S32(p, 0x11ac) = 0;
    U8(p, 0x492) = 0;
    U8(p, 0x1200) = 0;
    U8(p, 0x1201) = 0;
    U8(p, 0x1202) = 0;
    S32(p, 0x11c4) = 0;
    S32(p, 0x11c8) = 0;
    S32(p, 0x11d4) = 0;
    U8(p, 0x11d8) = 0;
    S32(p, 0x11cc) = 0;
    U16(p, 0x3c8) = 0x195;
    U16(p, 0x3ca) = 0x18f;
    S32(p, 0x3cc) = 0;
    S32(p, 0x3d0) = 0;
    S32(p, 0x3d4) = 0;
    U8(p, 0xd90) = 0;
    S32(p, 0x394) = 0;
    S32(p, 0x1208) = 0;
    S32(p, 0xd48) = 0;
    S32(p, 0xba8) = 0;
    U8(p, 0x436) = 0;
    U8(p, 0x1203) = 0;
    S32(p, 0xb94) = 0;
    S32(p, 0x448) = 3;
    S32(p, 0x44c) = 0;
    U8(p, 0x13b8) = 0;
    S32(p, 0xd84) = 0;
    S32(p, 0x11f0) = 0;
    U8(p, 0x11e8) = 0;
    if (fn_802DEBF8()) {
        U8(p, 0x121e) = 1;
        U8(p, 0x1214) = 1;
        if (S32(p, 0xd60) >= 0) {
            U8(p, 0x1215) = 1;
            f32* v = GetPlayerPosition(S32(p, 0xd60));
            F32(p, 0x8) = v[0];
            F32(p, 0xc) = v[1];
            F32(p, 0x10) = v[2];
            changeState(p, 3, 0);
        }
        S32(p, 0x1224) = 0;
        U8(p, 0x1217) = 0;
    } else {
        U8(p, 0x121e) = 0;
    }
    if (U8(p, 0x1216) == 0) {
        if (U8(p, 0x454) != 0) {
            fn_8024B2E0(p);
        } else {
            resetTrail(p);
        }
    }
    PlayerTrail* t = (PlayerTrail*)p;
    for (int i = 0; i < 0x31; i++) {
        JGeometry::TVec3<f32> base(V3(p, 0x8));
        if (U8(p, 0xd04) != 0) {
            t->pos[i].set(t->x, t->y + lbl_80540070 * i / lbl_80540058, sPlayerZeroF);
        } else {
            t->pos[i].set(t->x + lbl_80540070 * i / lbl_80540058, t->y, sPlayerZeroF);
        }
        t->onGround[i] = 0;
    }
    if (U8(gGameContext, 0x7f) != 0 &&
        (S32(p, 0xd60) >= 0 ? fn_802375B0(S32(p, 0xd60)) : S32(p, 0xc08)) <= 0 && !isBusyState(p)) {
        if (S32(p, 0x3dc) == 0) {
            V3(p, 0x338).set(lbl_80540070 + F32(p, 0x8), F32(p, 0xc), F32(p, 0x10));
        } else if (S32(p, 0x3dc) == 1) {
            V3(p, 0x338).set(F32(p, 0x8) - lbl_80540070, F32(p, 0xc), F32(p, 0x10));
        } else if (S32(p, 0x3dc) == 2) {
            V3(p, 0x338).set(F32(p, 0x8), lbl_80540070 + F32(p, 0xc), F32(p, 0x10));
        } else {
            V3(p, 0x338).set(F32(p, 0x8), F32(p, 0xc) - lbl_80540070, F32(p, 0x10));
        }
    } else {
        F32(p, 0x338) = F32(p, 0x8);
        F32(p, 0x33c) = F32(p, 0xc);
        F32(p, 0x340) = F32(p, 0x10);
    }
    fn_8030BD3C(PTR(p, 0xbec), S32(p, 0x4));
    if (U8(p, 0xcfe) == 1) {
        s32 row = S32(GetAreaManager(), 4);
        s32 col = S32(GetAreaManager(), 8);
        if (stageCleared(row, col) == FALSE) {
            fn_8024DCD0(p);
            warpTo(p, V3(p, 0x8), 0xc3, 0xff, -0x80, -0x80, 1);
            fn_8037AE00(lbl_8053AD70);
        }
    } else if (S32(p, 0xd00) == 2) {
        fn_8024DCD0(p);
        warpTo(p, V3(p, 0x8), 0x121, 0xff, -0x80, -0x80, 1);
        fn_8037AE00(lbl_8053AD70);
    }
}

extern "C" void* fn_802558E4(u8* p, s16 flag) {
    if (p != 0) {
        *(void**)p = (void*)lbl_804A6F38;
        fn_80241E64(p);
        delete (DtorObjA*)PTR(p, 0xbf0);
        delete (DtorObjA*)PTR(p, 0xbec);
        delete (DtorObjB*)PTR(p, 0x1254);
        delete (DtorObjB*)PTR(p, 0x1250);
        if (p + 0x13a8 != 0) {
            *(void**)(p + 0x13a8) = (void*)lbl_8049F140;
            __dt__18JPAEmitterCallBackFv(p + 0x13a8, 0);
        }
        if (p + 0x1398 != 0) {
            *(void**)(p + 0x1398) = (void*)lbl_8049F140;
            __dt__18JPAEmitterCallBackFv(p + 0x1398, 0);
        }
        if (p + 0x1330 != 0) {
            *(void**)(p + 0x1330) = (void*)lbl_804A64A8;
            __dt__19JPAParticleCallBackFv(p + 0x1330, 0);
        }
        if (p + 0x130c != 0) {
            *(void**)(p + 0x130c) = (void*)lbl_804A64A8;
            __dt__19JPAParticleCallBackFv(p + 0x130c, 0);
        }
        if (p + 0x12e8 != 0) {
            *(void**)(p + 0x12e8) = (void*)lbl_804A64A8;
            __dt__19JPAParticleCallBackFv(p + 0x12e8, 0);
        }
        if (p + 0x12d0 != 0) {
            *(void**)(p + 0x12d0) = (void*)lbl_804A64A8;
            __dt__19JPAParticleCallBackFv(p + 0x12d0, 0);
        }
        if (p + 0x1290 != 0) {
            *(void**)(p + 0x1290) = (void*)lbl_804A64A8;
            __dt__19JPAParticleCallBackFv(p + 0x1290, 0);
        }
        if (p + 0x1278 != 0) {
            *(void**)(p + 0x1278) = (void*)lbl_804A64A8;
            __dt__19JPAParticleCallBackFv(p + 0x1278, 0);
        }
        if (flag > 0) {
            __dl__FPv(p);
        }
    }
    return p;
}

} // extern "C"

#include "Game/WaveController.h"

PlayerSound::~PlayerSound() {}

extern "C" {

extern "C" void __construct_array(void* p, void* ctor, void* dtor, u32 size, u32 n);
extern "C" void __ct__Q29JGeometry8TVec3_f_Fv();
extern "C" void fn_8018E890(void);
extern "C" void fn_8030BDF8(void);
struct Unk_8030BDF8 { Unk_8030BDF8(); u8 pad[0x2c0]; };
struct Unk_8026F9E8 { Unk_8026F9E8(void* player); u8 pad[0xc0]; };
extern "C" void fn_8026F9E8(void* o, void* p);
extern "C" void* __nw__FUl(u32 size);
extern "C" char __vt__19JPAParticleCallBack[];
extern "C" char __vt__18JPAEmitterCallBack[];
extern "C" void* __ct__6PlayerFi(u8* p, s32 idx) {
    PTR(p, 0x0) = lbl_804A6F38;
    __construct_array(p + 0x38, (void*)__ct__Q29JGeometry8TVec3_f_Fv, 0, 0xc, 0x31);
    __construct_array(p + 0x4e0, (void*)fn_8018E890, 0, 0x10, 3);
    __construct_array(p + 0x510, (void*)fn_8018E890, 0, 0x10, 3);
    __construct_array(p + 0x550, (void*)fn_8018E890, 0, 0x10, 3);
    __construct_array(p + 0x5fc, (void*)fn_8018E890, 0, 0x10, 0x50);
    PTR(p, 0x1278) = __vt__19JPAParticleCallBack;
    PTR(p, 0x1278) = lbl_804A64A8;
    U8(p, 0x1288) = 0;
    PTR(p, 0x1290) = __vt__19JPAParticleCallBack;
    PTR(p, 0x1290) = lbl_804A64A8;
    U8(p, 0x12a0) = 0;
    PTR(p, 0x12d0) = __vt__19JPAParticleCallBack;
    PTR(p, 0x12d0) = lbl_804A64A8;
    U8(p, 0x12e0) = 0;
    PTR(p, 0x12e8) = __vt__19JPAParticleCallBack;
    PTR(p, 0x12e8) = lbl_804A64A8;
    U8(p, 0x12f8) = 0;
    PTR(p, 0x130c) = __vt__19JPAParticleCallBack;
    PTR(p, 0x130c) = lbl_804A64A8;
    U8(p, 0x131c) = 0;
    PTR(p, 0x1330) = __vt__19JPAParticleCallBack;
    PTR(p, 0x1330) = lbl_804A64A8;
    U8(p, 0x1340) = 0;
    PTR(p, 0x1398) = __vt__18JPAEmitterCallBack;
    PTR(p, 0x1398) = lbl_8049F140;
    S32(p, 0x13a4) = 0;
    PTR(p, 0x13a8) = __vt__18JPAEmitterCallBack;
    PTR(p, 0x13a8) = lbl_8049F140;
    S32(p, 0x13b4) = 0;
    S32(p, 0x4) = idx;
    F32(p, 0x1258) = sPlayerZeroF;
    F32(p, 0x125c) = sPlayerZeroF;
    F32(p, 0x1260) = sPlayerZeroF;
    PTR(p, 0x1250) = new PlayerSound((s8)idx, (JGeometry::TVec3f*)(p + 0x1258), NULL, 8);
    PTR(p, 0x1254) = new PlayerSound((s8)idx, NULL, NULL, 8);
    PTR(p, 0xbec) = new Unk_8030BDF8;
    PTR(p, 0xbf0) = new Unk_8026F9E8(p);
    U8(p, 0xcac) = 0;
    return p;
}
#pragma opt_lifetimes reset
} // extern "C"

#include "JSystem/JAudio/JASFakeMatchFSA.h"
extern "C" BOOL Player_IsPressingFacingDir(char* p) {
    f32 f;
    if (!padActive(p)) return 0;
    if (S32(p, 0x3dc) == 0) {
        f = !padActive6(p) ? 0.0f : fn_80309FCC(gPadState, PlayerIndexToPadChannel(S32(p, 0x11ec)));
        if (f > 0.0f) goto ret1;
    }
    if (S32(p, 0x3dc) == 1) {
        f = !padActive6(p) ? 0.0f : fn_80309FCC(gPadState, PlayerIndexToPadChannel(S32(p, 0x11ec)));
        if (f < 0.0f) goto ret1;
    }
    if (S32(p, 0x3dc) == 2) {
        f = !padActive6(p) ? 0.0f : fn_80309F20(gPadState, PlayerIndexToPadChannel(S32(p, 0x11ec)));
        if (f < 0.0f) goto ret1;
    }
    if (S32(p, 0x3dc) == 3) {
        f = !padActive6(p) ? 0.0f : fn_80309F20(gPadState, PlayerIndexToPadChannel(S32(p, 0x11ec)));
        if (f > 0.0f) goto ret1;
    }
    goto ret0;
ret1:
    return 1;
ret0:
    return 0;
}
