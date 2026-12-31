// TU 0x8021d734-0x8021f064 (actor NAVI).
// Function bodies from EverydaySimpleDev/FSA-Decomp (CC0), commit 09725c3.
#include "types.h"
#include "Game/RegionalOffsets.h"
#include "JSystem/JMath/JMath.h"
#include "JSystem/JGeometry/Vec.h"
static inline JGeometry::TVec2<f32> navi_sub2(const JGeometry::TVec2<f32>& a, const JGeometry::TVec2<f32>& b) {
    JGeometry::TVec2<f32> result;
    result.set(a);
    result.x -= b.x;
    result.y -= b.y;
    return result;
}
static inline JGeometry::TVec2<f32> navi_add2(const JGeometry::TVec2<f32>& a, const JGeometry::TVec2<f32>& b) {
    JGeometry::TVec2<f32> result;
    result.set(a);
    result.add(b);
    return result;
}
#include "JSystem/JParticle/JPAEmitter.h"

// ---- fn_8021ED04_dtor.cpp ----
extern "C" void* ReleaseEmitter(void* handle);
extern "C" u16* fn_8021F064(void);
extern "C" void fn_8021F1F0(void* registry, s32 id);
extern "C" void __dt__5ActorFv(void* this_, int flag);
#ifndef dtor_80084580
#define dtor_80084580(p) (::operator delete(p))
#endif
extern void* lbl_804A6708[];
extern void* lbl_804A4808[];
extern void* lbl_8049CC34[];

extern "C" void* fn_8021ED04(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        char* p = (char*)this_;
        *(void**)p = lbl_804A6708;
        ReleaseEmitter(*(void**)(p + 0x2d0));
        ReleaseEmitter(*(void**)(p + 0x2d4));
        if (*(u32*)(p + 0x230) & 0x4000) {
            void* registry = fn_8021F064();
            fn_8021F1F0(registry, *(s32*)(p + 0x198));
        }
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
            dtor_80084580(this_);
        }
    }
    return this_;
}

extern "C" void Navi_SetState(char* p, s32 state);
typedef u16 EffectId;
extern "C" void* SpawnParticleEffect(s32 id, void* pos, EffectId kind, s32 a, s32 b, s32 c, s32 d, s32 e, f32 scale);
extern "C" void detach__5ActorFv(void* this_);
extern "C" void* GetPlayerPosition(s32 i);
extern "C" void Players_SetAllHoldMode(s32 a);
extern const u8 lbl_8046A7AC[];
extern const f32 lbl_8053FDA0;
extern "C" void Actor_DetachFromArea(void* p);
extern "C" u8 Player_IsEnabled(s32 i);
extern "C" s32 GetPlayerRoom(s32 i);
extern "C" void PlayPlayerSoundByIndex(s32 player, s32 id);
extern "C" s32 Player_GetFacingByIndex(s32 i);
extern "C" void SetPlayerPoseAtPosition(s32 a, void* b, s32 c, s32 d, s32 e, s32 f, s32 g);
extern "C" u8 IsPlayerLinked(s32 i);
extern "C" s32 GetPlayerLinkTargetIndex(s32 i);
extern "C" s32 Actor_GetDirToPlayer(void* p, void* pos, s32 i, s32 d);
extern "C" s32 GetOppositeDir(s32 a);
extern "C" void fn_80230BF4(s32 a, s32 b);
extern "C" void Actor_PlaySound(void* this_, s32 id, s32 a);
extern u16 lbl_8046A78C[4][4];
static inline bool navi_eq(s32 a, s32 b) { return a == b; }
static inline s32 navi_room(const char* p) { return *(const s32*)(p + 4); }
extern const u8 lbl_8053FD50[6];
extern "C" void fn_801CE120(void* this_);
extern "C" void fn_801D0F40(void* this_);
struct NaviVec {
    f32 x, y, z;
    NaviVec() {}
    NaviVec(f32 a, f32 b, f32 c) { x = a; y = b; z = c; }
};
extern "C" void Camera_AddFocusPoint(void* p, NaviVec* v);
extern const f32 lbl_8053FD64;
extern const f32 lbl_8053FD88;
extern const f32 lbl_8053FD58;
extern const f32 lbl_8053FD60;
extern const f32 lbl_8053FD5C;

/* NaviActor::mState */
enum NaviState {
    NAVI_STATE_OPENING_WAIT = 0,    /* 0-2: only in the rooms where the game starts */
    NAVI_STATE_OPENING_FLASH = 1,   /* effects where the players stand */
    NAVI_STATE_OPENING_PLAYERS = 2, /* the players are shown */
    NAVI_STATE_HIDDEN = 3,          /* until a player comes near; entering it again removes her */
    NAVI_STATE_APPEAR = 4,          /* spirals outwards */
    NAVI_STATE_WAIT_TALK = 5,
    NAVI_STATE_TALK = 6,
    NAVI_STATE_DISAPPEAR = 7,       /* spirals back inwards */
    NAVI_STATE_RISE_WAIT = 8,
    NAVI_STATE_RISE = 9,            /* flies up and fades out */
    NAVI_STATE_FLY_AWAY = 10
};

/* NaviActor::mFlags */
enum NaviFlag {
    NAVI_FLAG_LEADER = 0x2000,           /* the one that talks and controls the players */
    NAVI_FLAG_GROUP = 0x4000,            /* one of several, see fn_8021F064 */
    NAVI_FLAG_FLY_AWAY = 0x8000,         /* flies away after talking */
    NAVI_FLAG_NEAR_PLAYER = 0x10000,     /* circles the player, not her starting position */
    NAVI_FLAG_OPENING = 0x20000,
    NAVI_FLAG_PLAYERS_RELEASED = 0x40000 /* Players_SetAllHoldMode was called */
};

/* Actor 'NAVI': the fairy. */
struct NaviActor {
    /* 0x000 */ void* mVtable;
    /* 0x004 */ s32 mRoomId;
    /* 0x008 */ u32 field_08;
    /* 0x00C */ NaviVec mPos;
    /* 0x018 */ u8 _pad18[0x24 - 0x18];
    /* 0x024 */ NaviVec mHomePos;
    /* 0x030 */ u8 _pad30[0x230 - 0x30];
    /* 0x230 */ u32 mFlags;             /* NaviFlag */
    /* 0x234 */ u8 _pad234[0x248 - 0x234];
    /* 0x248 */ s32 mState;             /* NaviState */
    /* 0x24C */ s32 mStateTimer;
    /* 0x250 */ s32 mRiseDelay;
    /* 0x254 */ u8 _pad254[0x2A8 - 0x254];
    /* 0x2A8 */ s32 mMessageId;
    /* 0x2AC */ u8 mColor;              /* 0-5 */
    /* 0x2AD */ u8 mRange;              /* how near a player has to be */
    /* 0x2B0 */ s32 mAppearSwitch;      /* 0 = none */
    /* 0x2B4 */ s32 mPlayer;            /* the player she came to, -1 = none */
    /* 0x2B8 */ f32 mAlpha;
    /* 0x2BC */ f32 mOrbitRadius;
    /* 0x2C0 */ f32 mOrbitX, mOrbitY;   /* where she flies to next */
    /* 0x2C8 */ f32 mCenterX, mCenterY; /* what she circles */
    /* 0x2D0 */ void* mColorEmitter;    /* tinted with her color */
    /* 0x2D4 */ void* mEmitter;
};

extern const u8 lbl_8046A7AC[]; /* RGB for each mColor */
static inline void* navi_effect(s32 room, const NaviVec& pos, const u16& id) {
    u16 kind = id;
    return SpawnParticleEffect(room, (void*)&pos, kind, 0, 0, 0, 0, 1, 1.0f);
}
static inline void navi_startEffect(char* p, s32 i) {
    NaviVec v(((f32*)GetPlayerPosition(i))[0], ((f32*)GetPlayerPosition(i))[1], lbl_8053FD58);
    for (s32 j = 0; j < 4; j++) {
        navi_effect(navi_room(p), v, lbl_8046A78C[i][j]);
    }
}
static inline void navi_startEffects(char* p) {
    for (s32 i = 0; i < 4; i++) {
        if (Player_IsEnabled(i) && GetPlayerRoom(i) == navi_room(p)) {
            navi_startEffect(p, i);
            PlayPlayerSoundByIndex(i, 0x20063);
        }
    }
}
static inline void navi_showColors(char* p) {
    for (s32 i = 0; i < 4; i++) {
        if (Player_IsEnabled(i) && GetPlayerRoom(i) == navi_room(p)) {
            NaviVec v(((f32*)GetPlayerPosition(i))[0], ((f32*)GetPlayerPosition(i))[1], lbl_8053FD58);
            SetPlayerPoseAtPosition(i, &v, Player_GetFacingByIndex(i) + 0x3c, 0xff, -0x80, -0x80, 1);
        }
    }
}
static inline void navi_assignColors(char* p) {
    for (s32 i = 0; i < 4; i++) {
        if (Player_IsEnabled(i) && GetPlayerRoom(i) == navi_room(p)) {
            s32 c;
            if (*(u32*)(p + 0x230) & 0x4000) {
                c = 3;
            } else if (IsPlayerLinked(i)) {
                c = Player_GetFacingByIndex(GetPlayerLinkTargetIndex(i));
            } else {
                c = GetOppositeDir(Actor_GetDirToPlayer(p, p + 0xc, i, 0));
            }
            fn_80230BF4(i, c);
            NaviVec v(((f32*)GetPlayerPosition(i))[0], ((f32*)GetPlayerPosition(i))[1], lbl_8053FD58);
            SetPlayerPoseAtPosition(i, &v, c + 0x3c, 0xff, -0x80, -0x80, 1);
        }
    }
}
extern char* gGraphicsMgr;
extern "C" void Actor_CalcStepToPos(void* self, f32 speed, void* dir, void* out);
extern int __float_max[];
extern const f32 lbl_8053FD68;
extern const f32 lbl_8053FD6C;
extern const f32 lbl_8053FD70;
extern const f32 lbl_8053FD74;
extern const f32 lbl_8053FD78;
extern const f32 lbl_8053FD7C;

extern "C" void fn_8021D734(char* p) {
    if (*(s32*)(p + 0x248) != 8) {
        Navi_SetState(p, 8);
    }
}

extern "C" void fn_8021D764(char* p) {
    if (*(s32*)(p + 0x248) != 6) {
        Navi_SetState(p, 6);
    }
}

extern "C" bool fn_8021D794(char* p) {
    return *(s32*)(p + 0x248) == 5;
}

extern "C" void Actor_DrawSobSprite(char* this_, char* name, s32 id, u8* buf, s32 flags, s32 a6, s32 a7, f32 a8, f32 a9);
extern s32 lbl_8046A7C0[];
extern char lbl_8046A7D8[];

struct LimtDrawParam {
    LimtDrawParam() : m40(-1), m44(-1) {
        for (u8 i = 0; i < 16; i++) {
            mIdx[i] = i;
        }
    }
    void reset() {
        m40 = -1;
        m44 = 0;
        mMtx = 0;
        m4C = 0;
        m4D = 0;
        m4E = 0;
        m4F = 1;
        m50 = 1;
        m51 = 0;
        m52 = 0;
        m53 = 0;
        m54 = 0;
        m55 = 0;
        m56 = 1;
        m58 = 3;
        m5C = 1;
        m5D = 0;
        m5E = 0;
        m60 = -1;
        m64 = 0;
        m68 = 2;
    }
    u8 mIdx[16];
    s32 m40;
    s32 m44;
    f32 (*mMtx)[4];
    u8 m4C, m4D, m4E, m4F, m50, m51, m52, m53, m54, m55, m56;
    s32 m58;
    u8 m5C, m5D, m5E;
    s32 m60;
    s32 m64;
    s32 m68;
};
static inline bool naviIsState9(char* p) {
    bool flag = false;
    switch (*(s32*)(p + 0x248)) {
    case 9:
        flag = true;
        break;
    }
    return flag;
}
extern "C" void fn_8021D7A8(char* p) {
    if (*(s32*)(p + 0x248) != 3 && *(f32*)(p + 0x2b8) > lbl_8053FD58) {
        LimtDrawParam prm;
        prm.reset();
        ((u8*)&prm.m40)[3] = (s32)*(f32*)(p + 0x2b8);
        prm.m50 = naviIsState9(p);
        s32 id = lbl_8046A7C0[*(u8*)(p + 0x2ac)];
        Actor_DrawSobSprite(p, lbl_8046A7D8, id += *(s32*)(p + 0x280), prm.mIdx, 0x407, 0, 0, 1.0f, 1.0f);
    }
}

extern "C" void fn_8021D938(char* p) {
    if (*(s32*)(p + 0x248) != 3) {
        u32 fl = *(u32*)(p + 0x230);
        if ((fl & 0x2000) && !(fl & 0x40000)) {
            u8* q = *(u8**)(gGraphicsMgr + 0x30);
            if (q[0x284] == 0) {
                q[0x284] = 1;
                *(f32*)(q + 0x28c) = lbl_8053FD60;
            }
        }
        if (!(*(u32*)(p + 0x230) & 0x10000)) {
            NaviVec v(*(f32*)(p + 0x2c8), *(f32*)(p + 0x2cc) - *(f32*)(p + 0x14), lbl_8053FD58);
            Camera_AddFocusPoint(*(void**)(gGraphicsMgr + 0x24), &v);
        }
    }
}

extern "C" void fn_8021D9D4(char* p) {
    fn_801CE120(p);
    if (*(s32*)(p + 0x248) == 9 && *(f32*)(p + 0x14) > 350.0f) {
        *(f32*)(p + 0x14) = 350.0f;
    }
}

extern "C" void fn_8021DA20(char* p) {
    f32 v[2];
    *(f32*)(p + 0x3c) = lbl_8053FD58;
    *(f32*)(p + 0x40) = lbl_8053FD58;
    *(f32*)(p + 0x44) = lbl_8053FD58;
    switch (*(s32*)(p + 0x248)) {
    case 4:
        *(f32*)(p + 0x44) = lbl_8053FD68;
        break;
    case 7:
        *(f32*)(p + 0x44) = lbl_8053FD6C;
        break;
    case 9:
        *(f32*)(p + 0x44) = lbl_8053FD70;
        break;
    }
    switch (*(s32*)(p + 0x248)) {
    case 4:
    case 7:
        Actor_CalcStepToPos(p, *(f32*)__float_max, p + 0x2c0, v);
        *(f32*)(p + 0x3c) = v[0];
        *(f32*)(p + 0x40) = v[1];
        break;
    case 10:
        *(f32*)(p + 0x3c) = lbl_8053FD74;
        *(f32*)(p + 0x40) = lbl_8053FD78;
        break;
    case 9:
        *(f32*)(p + 0x40) = lbl_8053FD7C;
        break;
    }
}

extern "C" void fn_801CE0A4(void* this_);
extern "C" void UpdateEmitterPosition(void* obj, void* pos, s32 a, s32 b, s32 c);
extern const f32 lbl_8053FD80;
extern const f32 lbl_8053FD84;
extern const f32 lbl_8053FD5C;
static inline void naviClamp(f32& v, f32 lo, f32 hi) {
    if (v > hi) {
        v = hi;
    } else if (v < lo) {
        v = lo;
    }
}
extern "C" void fn_8021DB24(char* p) {
    f32 f;
    s32 flag;
    fn_801CE0A4(p);
    if (*(s32*)(p + 0x248) == 9) {
        f32 x = *(f32*)(p + 0x14);
        f32 base = lbl_8053FD80;
        x -= base;
        f = lbl_8053FD84;
        f = x * f;
        if (f > lbl_8053FD5C) {
            f = lbl_8053FD5C;
        } else if (f < lbl_8053FD58) {
            f = lbl_8053FD58;
        }
        *(f32*)(p + 0x2b8) = lbl_8053FD88 * f;
    } else {
        *(f32*)(p + 0x2b8) = lbl_8053FD88;
    }
    flag = 0;
    switch (*(s32*)(p + 0x248)) {
    case 9:
        flag = 1;
        break;
    default:
        break;
    }
    UpdateEmitterPosition(*(void**)(p + 0x2d0), p + 0xc, 0, -1, flag);
    flag = 0;
    switch (*(s32*)(p + 0x248)) {
    case 9:
        flag = 1;
        break;
    default:
        break;
    }
    UpdateEmitterPosition(*(void**)(p + 0x2d4), p + 0xc, 0, -1, flag);
    if (*(void**)(p + 0x2d0) != 0) {
        *(char*)(*(char**)(p + 0x2d0) + 0xbb) = (char)(s32)*(f32*)(p + 0x2b8);
    }
    if (*(void**)(p + 0x2d4) != 0) {
        *(char*)(*(char**)(p + 0x2d4) + 0xbb) = (char)(s32)*(f32*)(p + 0x2b8);
    }
}

extern const f32 lbl_8053FD8C;
extern const f32 lbl_8053FD90;
extern "C" s32 fn_801CCE3C(void* a, void* b);
extern "C" s32 Actor_FindPlayerInRange(char* p, void* pos, f32 scale);
extern "C" void* GetAreaManager(void);
extern "C" u8 isRoomSwitchSet(void* mgr, s32 kind);
extern "C" u8 Players_TryHoldAll(void);
extern "C" void Players_SetAllHoldMode(s32 a);
extern "C" void Navi_UpdateSpiral(char* p);
extern "C" void* GetPlayerPosition(s32 i);
extern "C" void LerpToward(void* p, f32 a, f32 b, f32 c);
extern "C" void fn_801CD754(void* p, f32 a, f32 b, void* v, f32 c);
extern int __float_epsilon[];
extern const f32 lbl_8053FDA0;
extern const f32 lbl_8053FDA4;
extern const f32 lbl_8053FDA8;
extern const f32 lbl_8053FDAC;
extern const f32 lbl_8053FDB0;
extern const f32 lbl_8053FDB4;
extern const f32 lbl_8053FDB8;
extern const f32 lbl_8053FDBC;

static inline f32 navi_invsqrt(f32 x) {
    if (x <= lbl_8053FD58) {
        return x;
    }
    f32 y = __frsqrte(x);
    x = lbl_8053FDA8 * y * (lbl_8053FDAC - (x * (y * y)));
    return x;
}

static inline f32 navi_sqrt(f32 x) {
    if (x <= lbl_8053FD58) {
        return x;
    }
    f32 y = __frsqrte(x);
    y = lbl_8053FDA8 * y * (lbl_8053FDAC - (x * (y * y)));
    x *= y;
    return x;
}
static inline void navi_invsqrt_inplace(f32& x) {
    if (x <= lbl_8053FD58) return;
    f32 y = __frsqrte(x);
    x = lbl_8053FDA8 * y * (lbl_8053FDAC - (x * (y * y)));
}
extern "C" u16* fn_8021F064(void);
extern "C" u8 fn_8021F094(void);
extern "C" void PlayerMgr_OfferInteraction(s32 a, void* b, void* c, s32 d, s32 e);
extern "C" s32 Talk_GetRequestingPlayer(void* a);
extern "C" u8 Msg_TryShowForPlayer(s32 a, s32 b, s32 c, s32 d, void* e, s32 f);
extern "C" u8 Talk_PollMessageDone(s32 a);
extern "C" u8 Talk_TryEndInteraction(s32 a, void* b);
// The fairy's per-frame state machine: the opening sequence, waiting hidden until a player comes
// in range, appearing, talking (the leader; group members report to the companion registry),
// then disappearing, rising away or flying off.
extern "C" void Navi_UpdateState(char* p) {
    NaviActor* navi = (NaviActor*)p;
    switch (navi->mState) {
    case NAVI_STATE_OPENING_WAIT:
        if (navi->mStateTimer >= 5) {
            Navi_SetState(p, NAVI_STATE_OPENING_FLASH);
        }
        break;
    case NAVI_STATE_OPENING_FLASH:
        if (navi->mStateTimer >= 45) {
            Navi_SetState(p, NAVI_STATE_OPENING_PLAYERS);
        }
        break;
    case NAVI_STATE_OPENING_PLAYERS:
        if (navi->mStateTimer < 45) {
            break;
        }
        navi->mPlayer = fn_801CCE3C(&navi->mPos, (void*)navi->mRoomId);
        if (navi->mPlayer < 0) {
            navi->mPlayer = 0;
        }
        Navi_SetState(p, NAVI_STATE_WAIT_TALK);
        break;
    case NAVI_STATE_HIDDEN: {
        // A player within mRange (in units of lbl_8053FD8C) ...
        navi->mPlayer = Actor_FindPlayerInRange(p, &navi->mPos, lbl_8053FD8C * (f32)navi->mRange);
        if (navi->mPlayer < 0) {
            break;
        }
        // ... and her switch, if any, is set.
        u8 canAppear = 0;
        s32 appearSwitch = navi->mAppearSwitch;
        if (appearSwitch != 0) {
            if (isRoomSwitchSet(GetAreaManager(), appearSwitch)) {
                canAppear = 1;
            }
        } else {
            canAppear = 1;
        }
        if (canAppear && Players_TryHoldAll()) {
            Navi_SetState(p, NAVI_STATE_APPEAR);
        }
        break;
    }
    case NAVI_STATE_APPEAR:
        if (navi->mStateTimer >= 120) {
            Navi_SetState(p, NAVI_STATE_WAIT_TALK);
        } else {
            Navi_UpdateSpiral(p);
        }
        break;
    case NAVI_STATE_WAIT_TALK: {
        f32 talkOffset[3];
        if (!(navi->mFlags & NAVI_FLAG_LEADER)) {
            break;
        }
        if (navi->mFlags & NAVI_FLAG_GROUP) {
            fn_8021F064();
            if (!fn_8021F094()) {
                break;
            }
        }
        PlayerMgr_OfferInteraction(navi->mPlayer, (void*)navi->mRoomId, *(void**)(p + 0x198), 0, 0);
        if (navi->mPlayer != Talk_GetRequestingPlayer(*(void**)(p + 0x198))) {
            break;
        }
        talkOffset[0] = lbl_8053FD58;
        talkOffset[1] = lbl_8053FD90;
        talkOffset[2] = lbl_8053FD58;
        if (!Msg_TryShowForPlayer(navi->mPlayer, navi->mMessageId, *(s32*)(p + 0x198), navi->mRoomId, talkOffset, 0x4002)) {
            break;
        }
        if (navi->mFlags & NAVI_FLAG_GROUP) {
            u16* groupFlags = fn_8021F064();
            *groupFlags |= 1;
        } else {
            Navi_SetState(p, NAVI_STATE_TALK);
        }
        break;
    }
    case NAVI_STATE_TALK:
        if (!(navi->mFlags & NAVI_FLAG_LEADER)) {
            break;
        }
        PlayerMgr_OfferInteraction(navi->mPlayer, (void*)navi->mRoomId, *(void**)(p + 0x198), 0, 0);
        if (!Talk_PollMessageDone(navi->mPlayer)) {
            break;
        }
        if (!Talk_TryEndInteraction(navi->mPlayer, *(void**)(p + 0x198))) {
            break;
        }
        if (navi->mFlags & NAVI_FLAG_GROUP) {
            u16* groupFlags = fn_8021F064();
            *groupFlags |= 2;
        } else if (navi->mFlags & NAVI_FLAG_FLY_AWAY) {
            Navi_SetState(p, NAVI_STATE_FLY_AWAY);
        } else {
            Navi_SetState(p, NAVI_STATE_DISAPPEAR);
        }
        break;
    case NAVI_STATE_DISAPPEAR:
        if (navi->mStateTimer >= 120) {
            Navi_SetState(p, NAVI_STATE_HIDDEN);
        } else {
            Navi_UpdateSpiral(p);
        }
        break;
    case NAVI_STATE_FLY_AWAY:
        if (navi->mStateTimer >= 240) {
            Navi_SetState(p, NAVI_STATE_HIDDEN);
            break;
        }
        if (navi->mStateTimer != 120) {
            break;
        }
        if (navi->mFlags & NAVI_FLAG_PLAYERS_RELEASED) {
            break;
        }
        if (navi->mFlags & NAVI_FLAG_LEADER) {
            Players_SetAllHoldMode(0);
            navi->mFlags |= NAVI_FLAG_PLAYERS_RELEASED;
        }
        break;
    case NAVI_STATE_RISE_WAIT:
        if (navi->mStateTimer >= navi->mRiseDelay) {
            Navi_SetState(p, NAVI_STATE_RISE);
        }
        break;
    case NAVI_STATE_RISE:
        if (navi->mPos.z >= lbl_8053FD64) {  // height
            Navi_SetState(p, NAVI_STATE_HIDDEN);
        }
        break;
    }
}

/* Puts Navi in a new state (NaviState) and does what has to happen once on entering it: effects, the orbit she
   flies in on, turning the players to her, or letting go of them. (this_ + 0xc is mPos: the compiler keeps
   &mPos in a register, which doesn't match.) */
extern "C" void Navi_SetState(char* this_, s32 state) {
    switch (state) {
    case NAVI_STATE_OPENING_WAIT:
        break;
    case NAVI_STATE_OPENING_FLASH:
        Actor_DetachFromArea(this_);
        if (((NaviActor*)this_)->mFlags & NAVI_FLAG_LEADER) {
            navi_startEffects(this_);
        }
        break;
    case NAVI_STATE_OPENING_PLAYERS:
        if (((NaviActor*)this_)->mFlags & NAVI_FLAG_LEADER) {
            navi_showColors(this_);
        }
        break;
    case NAVI_STATE_HIDDEN:
        if (!(((NaviActor*)this_)->mFlags & NAVI_FLAG_PLAYERS_RELEASED) && (((NaviActor*)this_)->mFlags & NAVI_FLAG_LEADER)) {
            Players_SetAllHoldMode(0);
            ((NaviActor*)this_)->mFlags |= NAVI_FLAG_PLAYERS_RELEASED;
        }
        detach__5ActorFv(this_);
        break;
    case NAVI_STATE_APPEAR: {
        Actor_DetachFromArea(this_);
        ((NaviActor*)this_)->mOrbitRadius = 1.0f;
        u8 circlePlayer = 0;
        s32 player = ((NaviActor*)this_)->mPlayer;
        if (player >= 0 && (((NaviActor*)this_)->mFlags & (NAVI_FLAG_NEAR_PLAYER | NAVI_FLAG_OPENING))) {
            circlePlayer = 1;
        }
        if (circlePlayer) {
            f32* playerPos = (f32*)GetPlayerPosition(player);
            ((NaviActor*)this_)->mCenterX = playerPos[0];
            ((NaviActor*)this_)->mCenterY = playerPos[1];
        } else {
            ((NaviActor*)this_)->mCenterX = ((NaviActor*)this_)->mHomePos.x;
            ((NaviActor*)this_)->mCenterY = ((NaviActor*)this_)->mHomePos.y;
        }
        f32 startBuffer[2];
        f32* start = startBuffer;
        start[0] = ((NaviActor*)this_)->mCenterX;
        start[1] = ((NaviActor*)this_)->mCenterY;
        JGeometry::TVec2<f32> offset;
        offset.x = JMath::sincosTable_.mTable[0x600].first;
        offset.y = JMath::sincosTable_.mTable[0x600].second;
        offset.scale(((NaviActor*)this_)->mOrbitRadius);
        ((JGeometry::TVec2<f32>*)start)->add(offset);
        ((NaviActor*)this_)->mOrbitX = start[0];
        ((NaviActor*)this_)->mOrbitY = start[1];
        f32 y = ((NaviActor*)this_)->mOrbitY;
        f32 x = ((NaviActor*)this_)->mOrbitX;
        ((NaviActor*)this_)->mPos.x = x;
        ((NaviActor*)this_)->mPos.y = y;
        ((NaviActor*)this_)->mPos.z = lbl_8053FD58;
        s32 oldState = ((NaviActor*)this_)->mState;
        s32 rising = 0;
        s32 room = ((NaviActor*)this_)->mRoomId;
        switch (oldState) {
        case NAVI_STATE_RISE: rising = 1; break;
        }
        ((NaviActor*)this_)->mColorEmitter = SpawnParticleEffect(room, this_ + 0xc, 0x32c, 0, -1, 0, 0, rising, 1.0f);
        rising = 0;
        oldState = ((NaviActor*)this_)->mState;
        room = ((NaviActor*)this_)->mRoomId;
        switch (oldState) {
        case NAVI_STATE_RISE: rising = 1; break;
        }
        ((NaviActor*)this_)->mEmitter = SpawnParticleEffect(room, this_ + 0xc, 0x184, 0, -1, 0, 0, rising, 1.0f);
        void* emitter = ((NaviActor*)this_)->mColorEmitter;
        if (emitter) {
            int rgb = ((NaviActor*)this_)->mColor * 3;
            ((JPABaseEmitter*)emitter)->setGlobalEnvColor(lbl_8046A7AC[rgb], lbl_8046A7AC[rgb + 1], lbl_8046A7AC[rgb + 2]);
        }
        if (((NaviActor*)this_)->mFlags & NAVI_FLAG_LEADER) {
            Actor_PlaySound(this_, 0x40073, 0);
        }
        break;
    }
    case NAVI_STATE_WAIT_TALK:
        break;
    case NAVI_STATE_TALK:
        if (((NaviActor*)this_)->mFlags & NAVI_FLAG_LEADER) {
            navi_assignColors(this_);
        }
        break;
    case NAVI_STATE_DISAPPEAR: {
        ((NaviActor*)this_)->mOrbitRadius = lbl_8053FDA0;
        u8 circlePlayer = 0;
        s32 player = ((NaviActor*)this_)->mPlayer;
        if (player >= 0 && (((NaviActor*)this_)->mFlags & (NAVI_FLAG_NEAR_PLAYER | NAVI_FLAG_OPENING))) {
            circlePlayer = 1;
        }
        if (circlePlayer) {
            f32* playerPos = (f32*)GetPlayerPosition(player);
            ((NaviActor*)this_)->mCenterX = playerPos[0];
            ((NaviActor*)this_)->mCenterY = playerPos[1];
        } else {
            ((NaviActor*)this_)->mCenterX = ((NaviActor*)this_)->mHomePos.x;
            ((NaviActor*)this_)->mCenterY = ((NaviActor*)this_)->mHomePos.y;
        }
        ((NaviActor*)this_)->mOrbitX = ((NaviActor*)this_)->mPos.x;
        ((NaviActor*)this_)->mOrbitY = ((NaviActor*)this_)->mPos.y;
        if (!(((NaviActor*)this_)->mFlags & NAVI_FLAG_PLAYERS_RELEASED) && (((NaviActor*)this_)->mFlags & NAVI_FLAG_LEADER)) {
            Players_SetAllHoldMode(0);
            ((NaviActor*)this_)->mFlags |= NAVI_FLAG_PLAYERS_RELEASED;
        }
        break;
    }
    case NAVI_STATE_RISE_WAIT:
        ((NaviActor*)this_)->mRiseDelay = lbl_8053FD50[((NaviActor*)this_)->mColor];
        if (!(((NaviActor*)this_)->mFlags & NAVI_FLAG_PLAYERS_RELEASED) && (((NaviActor*)this_)->mFlags & NAVI_FLAG_LEADER)) {
            Players_SetAllHoldMode(0);
            ((NaviActor*)this_)->mFlags |= NAVI_FLAG_PLAYERS_RELEASED;
        }
        break;
    case NAVI_STATE_RISE:
        break;
    case NAVI_STATE_FLY_AWAY:
        break;
    }
    ((NaviActor*)this_)->mStateTimer = 0;
    ((NaviActor*)this_)->mState = state;
}

#pragma opt_deadcode off
// Update the fairy's spiral around her home position or the selected player.
extern "C" void Navi_UpdateSpiral(char* actor) {
    NaviActor* navi = (NaviActor*)actor;
    struct Local {
        static inline void approach(f32& value, f32 target, f32 frames) {
            if (frames < *(f32*)__float_epsilon) {
                value = target;
            } else {
                value += (1.0f / frames) * (target - value);
            }
        }
        static inline s16 orbitAngle(NaviActor* navi, f32 len) {
            s16 ang = 0x622;
            if (len > lbl_8053FDB8) {
                s16 v = (lbl_8053FD5C / len) * (lbl_8053FDBC * navi->mOrbitRadius);
                if (v > 0x622) {
                    v = 0x622;
                } else if (v < 0x200) {
                    v = 0x200;
                }
                ang = v;
            }
            if (navi->mState == NAVI_STATE_DISAPPEAR) {
                ang = -ang;
            }
            return ang;
        }
    };

    switch (navi->mState) {
    case NAVI_STATE_APPEAR:
        Local::approach(navi->mOrbitRadius, lbl_8053FDA0, (f32)(0x78 - navi->mStateTimer));
        break;
    case NAVI_STATE_DISAPPEAR:
        Local::approach(navi->mOrbitRadius, 1.0f, (f32)(0x78 - navi->mStateTimer));
        break;
    }

    f32 target[2];
    f32 d[2];
    f32* dp = d;
    dp[0] = navi->mOrbitX;
    dp[1] = navi->mOrbitY;
    f32 dx = dp[0] - navi->mCenterX;
    f32 dy = dp[1] - navi->mCenterY;
    dp[0] = dx;
    dp[1] = dy;
    if (!(dx * dx + dy * dy <= lbl_8053FDA4 * *(f32*)__float_epsilon)) {
        f32 inv = navi_invsqrt(dx * dx + dy * dy);
        dx *= inv;
        dy *= inv;
    }
    dx *= navi->mOrbitRadius;
    dy *= navi->mOrbitRadius;

    s32 playerIndex = navi->mPlayer;
    u8 orbitPlayer = 0;
    if (playerIndex >= 0 && (navi->mFlags & (NAVI_FLAG_NEAR_PLAYER | NAVI_FLAG_OPENING))) {
        orbitPlayer = 1;
    }
    f32 centerX;
    f32 centerY;
    if (orbitPlayer) {
        f32* playerPosition = (f32*)GetPlayerPosition(playerIndex);
        centerX = playerPosition[0];
        centerY = playerPosition[1];
    } else {
        centerX = navi->mHomePos.x;
        centerY = navi->mHomePos.y;
    }
    LerpToward(&navi->mCenterX, centerX, lbl_8053FD5C, lbl_8053FD58);
    LerpToward(&navi->mCenterY, centerY, lbl_8053FD5C, lbl_8053FD58);

    f32 next[2];
    f32* np = next;
    np[0] = navi->mCenterX;
    np[1] = navi->mCenterY;
    np[0] += dx;
    np[1] += dy;
    target[0] = np[0];
    target[1] = np[1];

    if (navi->mState == NAVI_STATE_DISAPPEAR) {
        u8 orbitPlayer = 0;
        if (navi->mPlayer >= 0 && (navi->mFlags & (NAVI_FLAG_NEAR_PLAYER | NAVI_FLAG_OPENING))) {
            orbitPlayer = 1;
        }
        if (orbitPlayer) {
            fn_801CD754(&navi->mOrbitX, lbl_8053FDB0, lbl_8053FD5C, target, lbl_8053FDB4);
            goto moved;
        }
    }
    navi->mOrbitX = target[0];
    navi->mOrbitY = target[1];

moved:
    f32 diff[2];
    f32* fp = diff;
    fp[0] = navi->mOrbitX;
    fp[1] = navi->mOrbitY;
    fp[0] -= navi->mCenterX;
    fp[1] -= navi->mCenterY;
    f32 offsetY = fp[1];
    s16 ang = Local::orbitAngle(navi, navi_sqrt(offsetY * offsetY + fp[0] * fp[0]));
    f32 cosAngle;
    f32 sinAngle;
    sinAngle = JMath::sincosTable_.mTable[(u16)-ang >> 5].first;
    cosAngle = JMath::sincosTable_.mTable[(u16)-ang >> 5].second;
    f32 out[2];
    f32* op = out;
    f32 rotatedX = fp[0] * cosAngle - offsetY * sinAngle;
    f32 rotatedY = fp[0] * sinAngle + offsetY * cosAngle;
    op[0] = navi->mCenterX;
    op[1] = navi->mCenterY;
    op[0] += rotatedX;
    op[1] += rotatedY;
    navi->mOrbitX = op[0];
    navi->mOrbitY = op[1];
}
#pragma opt_deadcode reset
extern "C" void ItemBase_Init(char* p);
extern "C" void AnmSeqCtrl_SetSequenceTable(char* anim, u8* arg, s32 n);
extern "C" void AnmSeqCtrl_SetSeq(char* anim, s32 a, s32 b, s32 c);
extern "C" void fn_801D1D60(char* anim);
extern "C" void GrowableArray_PushBack(void* arr, void* item);
extern "C" void detach__5ActorFv(void* this_);
extern u8 gGameSharedState[];
extern u8 gSaveSlots[];
extern const u8 lbl_8046A7AC[];
extern u8 lbl_8053A188[1];
extern const f32 lbl_8053FDC8;
struct NaviRGB { u8 r, g, b; };

// Initialize the actor from spawn parameters and saved progress, then create its particle emitters.
extern "C" void fn_8021E8D0(char* actor) {
    s32 colorIndex;
    s32 worldIndex;
    s32 stageIndex;
    s32 alreadyCollected;
    void* emitter;

    ItemBase_Init(actor);
    *(u32*)(actor + 0x2a8) = (*(u32*)(actor + 0x90) & 0xffff) + 0x12b;
    colorIndex = (*(u32*)(actor + 0x90) >> 0x10) & 7;
    if (colorIndex > 5) {
        colorIndex = 5;
    } else if (colorIndex < 0) {
        colorIndex = 0;
    }
    *(u8*)(actor + 0x2ac) = colorIndex;
    if (!((*(u32*)(actor + 0x90) >> 0x13) & 1)) {
        *(u32*)(actor + 0x230) |= 0x10000;
    }
    *(u8*)(actor + 0x2ad) = (*(u32*)(actor + 0x90) >> 0x14) & 0x3f;
    if (*(u8*)(actor + 0x2ad) < 1) {
        *(u8*)(actor + 0x2ad) = 1;
    }
    *(u32*)(actor + 0x2b0) = (*(u32*)(actor + 0x90) >> 0x1a) & 0x1f;
    u8* hudState = gGameSharedState;
    s32 world = *(s32*)(hudState + SHARED_STAGE);
    if (world == 6 && *(s32*)(hudState + SHARED_STAGE_PART) == 0 && (*(u32*)(actor + 0x90) >> 31) != 0) {
        *(u32*)(actor + 0x230) |= 0x4000;
        if (*(u8*)(actor + 0x2ac) == 0) {
            *(u32*)(actor + 0x230) |= 0x2000;
        }
    } else if (world == 6 && *(s32*)(gGameSharedState + SHARED_STAGE_PART) == 1 && (*(u32*)(actor + 0x90) >> 31) != 0) {
        *(u32*)(actor + 0x230) |= 0xa000;
        *(u32*)(actor + 0x230) &= 0xfffeffff;
    } else {
        *(u32*)(actor + 0x230) |= 0x2000;
    }
    if ((*(u32*)(actor + 0x90) >> 31) != 0 && *(s32*)(gGameSharedState + SHARED_STAGE_PART) == 0) {
        switch (*(s32*)(hudState + SHARED_STAGE)) {
        case 1: case 2: case 3: case 4: case 5: case 6:
            *(u32*)(actor + 0x230) |= 0x20000;
            *(u32*)(actor + 0x230) &= 0xfffeffff;
            break;
        default: break;
        }
    }
    *(f32*)(actor + 0x60) = lbl_8053FD5C;
    *(f32*)(actor + 0x64) = lbl_8053FD5C;
    *(f32*)(actor + 0x68) = lbl_8053FDC8;
    *(f32*)(actor + 0x6c) = lbl_8053FDC8;
    *(f32*)(actor + 0x70) = *(f32*)(actor + 0x60);
    *(f32*)(actor + 0x74) = *(f32*)(actor + 0x64);
    *(f32*)(actor + 0x78) = *(f32*)(actor + 0x68);
    *(f32*)(actor + 0x7c) = *(f32*)(actor + 0x6c);
    *(f32*)(actor + 0x80) = lbl_8053FD5C;
    *(f32*)(actor + 0x84) = lbl_8053FD5C;
    *(f32*)(actor + 0x88) = lbl_8053FDC8;
    *(f32*)(actor + 0x8c) = lbl_8053FDC8;
    *(u32*)(actor + 0xb0) = 0;
    *(u32*)(actor + 0x98) = 2;
    *(u32*)(actor + 0x230) |= 0x380;
    *(u32*)(actor + 0x108) = 1000;
    *(u32*)(actor + 0x244) = *(u32*)(actor + 0x108);
    *(u8*)(actor + 0x194) = 1;
    if (*(u32*)(actor + 0x230) & 0x20000) {
        *(f32*)(actor + 0x14) = lbl_8053FDA0;
    }
    *(f32*)(actor + 0x2c8) = *(f32*)(actor + 0xc);
    *(f32*)(actor + 0x2cc) = *(f32*)(actor + 0x10);
    if (*(u32*)(actor + 0x230) & 0x20000) {
        *(u32*)(actor + 0x248) = 0;
    } else {
        *(u32*)(actor + 0x248) = 3;
    }
    *(void**)(actor + 0x24c) = 0;
    *(s32*)(actor + 0x250) = -1;
    *(f32*)(actor + 0x254) = lbl_8053FD58;
    *(f32*)(actor + 0x258) = lbl_8053FD58;
    AnmSeqCtrl_SetSequenceTable(actor + 0x270, lbl_8053A188, 1);
    AnmSeqCtrl_SetSeq(actor + 0x270, 0, 2, 0);
    fn_801D1D60(actor + 0x270);
    if (*(u32*)(actor + 0x230) & 0x4000) {
        GrowableArray_PushBack(fn_8021F064(), *(void**)(actor + 0x198));
    }
    if (((u8*)GetAreaManager())[0x131f9] == 2) {
        detach__5ActorFv(actor);
    } else if (*(u32*)(actor + 0x230) & 0x20000) {
        worldIndex = *(s32*)(hudState + SHARED_STAGE);
        stageIndex = *(s32*)(gGameSharedState + SHARED_STAGE_PART);
        if (worldIndex < 0 || worldIndex > 7) {
            alreadyCollected = 0;
        } else if (stageIndex < 0 || stageIndex > 3) {
            alreadyCollected = 0;
        } else {
            u8* saveData = gSaveSlots;
            u32 mask = 1u << (stageIndex + worldIndex * 4);
            s32 saveSlot = *(s32*)(saveData + 0x10);
            alreadyCollected = mask & *(u32*)(saveData + 0x28 + 0xc8 * saveSlot);
            alreadyCollected = alreadyCollected != 0;
        }
        if (alreadyCollected != 0) {
            detach__5ActorFv(actor);
        } else {
            s32 state = *(s32*)(actor + 0x248);
            s32 snapToGround = 0;
            s32 room = *(s32*)(actor + 4);
            switch (state) {
            case 9: snapToGround = 1; break;
            }
            emitter = SpawnParticleEffect(room, actor + 0xc, 0x32c, 0, -1, 0, 0, snapToGround, lbl_8053FD5C);
            *(void**)(actor + 0x2d0) = emitter;
            snapToGround = 0;
            state = *(s32*)(actor + 0x248);
            room = *(s32*)(actor + 4);
            switch (state) {
            case 9: snapToGround = 1; break;
            }
            emitter = SpawnParticleEffect(room, actor + 0xc, 0x184, 0, -1, 0, 0, snapToGround, lbl_8053FD5C);
            *(void**)(actor + 0x2d4) = emitter;
            emitter = *(void**)(actor + 0x2d0);
            if (emitter != 0) {
                int colorOffset = *(u8*)(actor + 0x2ac) * 3;
                ((JPABaseEmitter*)emitter)->setGlobalEnvColor(lbl_8046A7AC[colorOffset], lbl_8046A7AC[colorOffset + 1], lbl_8046A7AC[colorOffset + 2]);
            }
        }
    }
}

extern "C" void* fn_8021EDC0(char* p) {
    fn_801D0F40(p);
    *(void**)p = lbl_804A6708;
    *(s32*)(p + 0x2a8) = 0;
    p[0x2ac] = 0;
    p[0x2ad] = 0;
    *(s32*)(p + 0x2b0) = 0;
    *(s32*)(p + 0x2b4) = -1;
    *(f32*)(p + 0x2b8) = lbl_8053FD88;
    *(f32*)(p + 0x2bc) = lbl_8053FD58;
    *(f32*)(p + 0x2c0) = lbl_8053FD58;
    *(f32*)(p + 0x2c4) = lbl_8053FD58;
    *(f32*)(p + 0x2c8) = lbl_8053FD58;
    *(f32*)(p + 0x2cc) = lbl_8053FD58;
    *(s32*)(p + 0x2d0) = 0;
    *(s32*)(p + 0x2d4) = 0;
    return p;
}

#include "JSystem/JAudio/JASFakeMatchFSA.h"
