// TU 0x80218cf4-0x8021a570 (actor KEPO).
// Function bodies from EverydaySimpleDev/FSA-Decomp (CC0), commit 09725c3.
#include "types.h"
#include "Game/Kepo.h"
#include "JSystem/JGeometry/Box.h"
extern const f32 lbl_8053FC94;

struct KepoGlobals;
extern KepoGlobals* gGraphicsMgr;
extern "C" void* GetAreaManager(void);
extern "C" void Camera_AddFocusPoint(void* g, f32* v);


// ---- ReturnZero_80218F80.cpp ----
// NEW ACTOR (vtable lbl_804A6550). Two trivial vtable-slot stubs, both return 0.
extern "C" {
#pragma gen_fsel on
static inline f32 kepoMaxR(f32 value, f32 limit) {
    f32 d = limit - value;
    if (d >= 0.0f) {
        d = limit;
    } else {
        d = value;
    }
    return d;
}
static inline f32 kepoMinR(f32 value, f32 limit) {
    f32 d = limit - value;
    if (d >= 0.0f) {
        d = value;
    } else {
        d = limit;
    }
    return d;
}
static inline f32 kepoMaxN(f32 value, f32 limit) { return kepoMaxR(value, limit); }
static inline f32 kepoSub(f32 a, f32 b) { return a - b; }
static inline f32 kepoMaxL(f32 value, f32 limit) {
    f32 lim = limit;
    f32 d = lim - value;
    if (d >= 0.0f) {
        d = lim;
    } else {
        d = value;
    }
    return d;
}
static inline f32 kepoMaxD(f32 value, f32 limit) {
    f32 d = kepoSub(limit, value);
    if (d >= 0.0f) {
        d = limit;
    } else {
        d = value;
    }
    return d;
}
static inline void kepoMaxRef(f32& value, f32 limit) {
    f32 d = limit - value;
    if (d >= 0.0f) {
        d = limit;
    } else {
        d = value;
    }
    value = d;
}
static inline void kepoMaxRefL(f32& value, f32 limit) {
    f32 lim = limit;
    f32 d = lim - value;
    if (d >= 0.0f) {
        d = lim;
    } else {
        d = value;
    }
    value = d;
}
static inline f32 kepoMaxAdd(f32 value, f32 eps, f32 base) {
    f32 limit = eps + base;
    f32 d = limit - value;
    if (d >= 0.0f) {
        d = limit;
    } else {
        d = value;
    }
    return d;
}
static inline f32 kepoMaxD2(f32 value, f32 limit) {
    f32 d = kepoSub(limit, value);
    return d >= 0.0f ? limit : value;
}
static inline f32 kepoMaxRetL(f32 value, f32 limit) {
    f32 lim = limit;
    f32 d = lim - value;
    return d >= 0.0f ? lim : value;
}
static inline void kepoMaxNRef(f32& value, f32 limit) {
    value = kepoMaxR(value, limit);
}
static inline f32 kepoMinL(f32 value, f32 limit) {
    f32 lim = limit;
    f32 d = lim - value;
    if (d >= 0.0f) {
        d = value;
    } else {
        d = lim;
    }
    return d;
}
static inline f32 kepoMinD(f32 value, f32 limit) {
    f32 d = kepoSub(limit, value);
    if (d >= 0.0f) {
        d = value;
    } else {
        d = limit;
    }
    return d;
}
static inline void kepoMinRef(f32& value, f32 limit) {
    f32 d = limit - value;
    if (d >= 0.0f) {
        d = value;
    } else {
        d = limit;
    }
    value = d;
}
#pragma opt_propagation off
// Clamp the owl's focus point to the room and frame extra space above it during greetings.
extern "C" void Kepo_UpdateCameraFocus(KepoActor* owl) {
    // Frame the owl during its approach and leave space above it during greetings.
    if (owl->mMode == KEPO_MODE_FLY_IN || owl->mMode == KEPO_MODE_PERCHED_NEAR) {
        switch (owl->mState) {
        case KEPO_STATE_FLY_IN:
        case KEPO_STATE_LAND:
        case KEPO_STATE_GREET:
        case KEPO_STATE_GREET_TALK: {
            u8* effect = *(u8**)((u8*)gGraphicsMgr + 0x30);
            if (effect[0x284] == 0) {
                effect[0x284] = 1;
                *(f32*)(effect + 0x28c) = 0.05f;
            }
        } break;
        }
    }

    if (owl->mFlags & KEPO_FLAG_INTRO) {
        switch (owl->mState) {
        case KEPO_STATE_INTRO_START:
        case KEPO_STATE_INTRO_MESSAGE: {
            u8* camera = *(u8**)((u8*)gGraphicsMgr + 0x24);
            camera[0x17d] = 1;
        } break;
        }
    } else if (owl->mMode == KEPO_MODE_FLY_IN || owl->mMode == KEPO_MODE_ON_CALL) {
        switch (owl->mState) {
        case KEPO_STATE_FLY_IN:
        case KEPO_STATE_LAND:
        case KEPO_STATE_GREET:
        case KEPO_STATE_GREET_TALK: {
            s32 room = owl->mRoom;
            u8* area = (u8*)GetAreaManager();
            f32* bounds;
            bool inside;

            if (room < 8) {
                bounds = (f32*)(area + 0xcc);
            } else {
                bounds = (f32*)(area + 0xdc);
            }
            inside = false;
            JGeometry::TVec3<f32> focus(owl->mPosX, owl->mPosY - owl->mPosZ, 0.0f);
            struct FocusClamp {
                static f32 sub(f32 a, f32 b) { return a - b; }
                static f32 atLeast(f32 value, f32 limit) {
                    f32 d = sub(limit, value);
                    if (d >= 0.0f) {
                        d = limit;
                    } else {
                        d = value;
                    }
                    return d;
                }
            };
            focus.y = FocusClamp::atLeast(focus.y, 0.001f + bounds[1]);
            focus.x = kepoMaxR(focus.x, 0.001f + bounds[0]);
            focus.x = kepoMinR(focus.x, bounds[2] - 0.001f);
            if (focus.x >= bounds[0] && focus.y >= bounds[1] && focus.x < bounds[2] && focus.y < bounds[3]) {
                inside = true;
            }
            if (inside) {
                if (owl->mMode == KEPO_MODE_FLY_IN && (owl->mState == KEPO_STATE_FLY_IN || owl->mState == KEPO_STATE_LAND)) {
                    u8* camera = *(u8**)((u8*)gGraphicsMgr + 0x24);
                    if (camera[0x7f5] == 0) {
                        camera[0x7f4] = 1;
                        *(s32*)(camera + 0x7f8) = 4;
                        *(f32*)(camera + 0x7fc) = focus.x;
                        *(f32*)(camera + 0x800) = focus.y;
                        *(f32*)(camera + 0x804) = focus.z;
                        camera[0x7f6] = 0;
                    }
                } else {
                    Camera_AddFocusPoint(*(void**)((u8*)gGraphicsMgr + 0x24), &focus.x);
                    switch (owl->mState) {
                    case KEPO_STATE_GREET:
                    case KEPO_STATE_GREET_TALK: {
                        f32 lowerY = 0.001f + bounds[1];
                        f32 value = focus.y - 24.0f;
                        focus.y = lowerY >= value ? lowerY : value;
                        Camera_AddFocusPoint(*(void**)((u8*)gGraphicsMgr + 0x24), &focus.x);
                    } break;
                    }
                }
            }
        } break;
        }
    }
}
int ReturnZero_80218F80(void) { return 0; }
int ReturnZero_80218F88(void) { return 0; }
}

// ---- stub_80219e04.cpp ----
// NEW ACTOR (vtable lbl_804A6550). "Is in an active/vulnerable window"
// predicate: true for states 6-0xa unconditionally, true for state 2
// only when variant (this->0x2b4) == 3, false otherwise.
//
// Cracked via zeldaret/tww's daNpc_Bm1_c::getBitMask() (src/d/actor/d_a_npc_bm1.cpp),
// which uses a `switch` with a default-initialized result variable and
// a single trailing return to get MWCC's switch-lowering to naturally
// produce a shared-tail merge point - if/else-if chains for this same
// logic had failed 3 times (see project_fsa_phase4_kickoff.md, 26th
// batch). The single-comparison case body also needed the established
// "default local + if-override" phrasing (not a bare `return cond;`)
// to avoid MWCC's branchless subfic/cntlzw/srwi canonicalization.
// Case declaration ORDER matters: the single-value case (2) must be
// written FIRST and the range case (6-10) SECOND for MWCC's block
// layout to match retail exactly - the reverse order (range first)
// produced byte-identical LOGIC but a 4-byte-shorter, differently
// laid out object.
extern "C" bool fn_80219E04(void* thisObj) {
    s32 v = *(s32*)((char*)thisObj + 0x248);
    bool result = false;
    switch (v) {
    case 2:
        if (*(s32*)((char*)thisObj + 0x2b4) == 3) { result = true; }
        break;
    case 6: case 7: case 8: case 9: case 10:
        result = true;
        break;
    }
    return result;
}

extern u8 gGameSharedState[];
extern u8 gSaveSlots[];
extern u8 sKepoAnimSequences[];
extern "C" void ItemBase_Init(void* self);
extern "C" void fn_801D0E58(void* self);
extern "C" void AnmSeqCtrl_SetSequenceTable(void* anim, void* arg, s32 n);
extern "C" void AnmSeqCtrl_SetSeq(void* anim, s32 a, s32 b, s32 c);
extern "C" u8 isRoomSwitchSet(void* mgr, u32 kind);
extern "C" void SwingRecord_Choose(void* p);
#pragma float_expressions on
#pragma opt_propagation off
static inline BOOL kepoStageFlag(s32 a, s32 b) {
    if (a < 0 || a > 7) return FALSE;
    if (b < 0 || b > 3) return FALSE;
    return ((1 << (b + a * 4)) & *(u32*)(gSaveSlots + *(s32*)(gSaveSlots + 0x10) * 0xc8 + 0x28)) != 0;
}
struct KepoProgress { u8 pad[0x118]; s32 stage; s32 area; };
static inline KepoProgress* kepoProgress() { KepoProgress* p = (KepoProgress*)gGameSharedState; return p; }
static inline void kepoGetStageFlag(bool& f) { f = kepoStageFlag(kepoProgress()->stage, kepoProgress()->area); }
static inline bool kepoInitStageFlag(void* self) {
    ItemBase_Init(self);
    return kepoStageFlag(kepoProgress()->stage, kepoProgress()->area);
}
#pragma opt_propagation on
// Initialise the owl actor (KEPO): decode spawn parameters, choose its visit mode and initial state, set hit boxes, and configure animations.
extern "C" void Kepo_InitActor(KepoActor* owl) {
    s32 switchId;
    s32 room;
    bool stageCleared;
    bool areaVisited;
    const KepoProgress* progress;
    ItemBase_Init(owl);
    progress = kepoProgress();
    BOOL stageFlag = kepoStageFlag(progress->stage, progress->area);
    stageCleared = stageFlag != 0;
    areaVisited = ((u8*)GetAreaManager())[0x131f9];
    u32& params = owl->mSpawnParam;
    u32& flags = owl->mFlags;
    s32& mode = owl->mMode;
    owl->mMessageId = KEPO_PARAM_MESSAGE(params) + KEPO_FIRST_MESSAGE;
    u32 rawRange = KEPO_PARAM_RANGE(params);
    f32 range = (f32)rawRange;
    owl->mRange = (f32)rawRange >= lbl_8053FC94 ? range : lbl_8053FC94;
    owl->mHeardSwitch = KEPO_PARAM_SWITCH(params);
    if (!progress->stage && !progress->area && KEPO_PARAM_INTRO(params)) flags |= KEPO_FLAG_INTRO;
    if (KEPO_PARAM_PERCHED(params)) {
        mode = KEPO_MODE_PERCHED;
    } else if (stageCleared || areaVisited || ((switchId = owl->mHeardSwitch) && isRoomSwitchSet(GetAreaManager(), switchId))) {
        mode = KEPO_MODE_ON_CALL;
        flags &= ~KEPO_FLAG_INTRO;
    } else {
        mode = KEPO_MODE_FLY_IN;
    }
    switch (mode) { case KEPO_MODE_FLY_IN: case KEPO_MODE_PERCHED_NEAR: flags |= KEPO_FLAG_LEAVES; break; }
    switch (mode) { case KEPO_MODE_FLY_IN: case KEPO_MODE_PERCHED_NEAR: if (KEPO_PARAM_AFTER_TALK(params)) flags |= KEPO_FLAG_AFTER_TALK; break; }
    f32* boxes = owl->mBoxes;
    boxes[0] = -8.0f;
    boxes[1] = -8.0f;
    boxes[2] = 8.0f;
    boxes[3] = 24.0f;
    boxes[4] = 1.0f;
    boxes[5] = 1.0f;
    boxes[6] = -1.0f;
    boxes[7] = -1.0f;
    boxes[8] = 1.0f;
    boxes[9] = 1.0f;
    boxes[10] = -1.0f;
    boxes[11] = -1.0f;
    owl->mFlagsB0 = 0;
    owl->field_98 = 2;
    flags |= 0x380;
    owl->mHealth = KEPO_HEALTH;
    owl->mMaxHealth = owl->mHealth;
    owl->field_194 = 1;
    fn_801D0E58(owl);
    owl->mPosZ = 16.0f;
    room = owl->mRoom;
    u8* areaMgr = (u8*)GetAreaManager();
    f32* areaBounds = room < 8 ? (f32*)(areaMgr + 0xcc) : (f32*)(areaMgr + 0xdc);
    if (owl->mPosX <= 0.5f * (areaBounds[0] + areaBounds[2])) flags |= KEPO_FLAG_LEFT_HALF;
    s32& state = owl->mState;
    switch (mode) {
    case KEPO_MODE_FLY_IN: if (flags & KEPO_FLAG_INTRO) state = KEPO_STATE_INTRO_START; else state = KEPO_STATE_WAIT_NEAR; break;
    case KEPO_MODE_ON_CALL: state = KEPO_STATE_WAIT_CALL; break;
    case KEPO_MODE_PERCHED: state = KEPO_STATE_IDLE; SwingRecord_Choose(owl->mSwing); break;
    case KEPO_MODE_PERCHED_NEAR: state = KEPO_STATE_WAIT_NEAR; SwingRecord_Choose(owl->mSwing); break;
    }
    owl->mStateTimer = 0;
    owl->field_250 = -1;
    owl->mSpeed = 0.0f;
    owl->mTargetSpeed = 0.0f;
    AnmSeqCtrl_SetSequenceTable(owl->mAnim, sKepoAnimSequences, KEPO_ANIM_COUNT);
    AnmSeqCtrl_SetSeq(owl->mAnim, 0, 0, 0);
    if (flags & KEPO_FLAG_INTRO) {
        u8* fadeCtrl = *(u8**)((u8*)gGraphicsMgr + 0x2c);
        fadeCtrl[0xc] = (u8)(s32)owl->mIntroFade;
    }
}
// ---- fn_8021A234_dtor.cpp ----
extern "C" void* ReleaseEmitter(void* handle);
extern "C" void __dt__5ActorFv(void* this_, int flag);
#ifndef dtor_80084580
#define dtor_80084580(p) (::operator delete(p))
#endif
extern void* lbl_804A6550[];
extern void* lbl_804A4808[];
extern void* lbl_8049CC34[];

extern "C" void* fn_8021A234(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        char* p = (char*)this_;
        *(void**)p = lbl_804A6550;
        ReleaseEmitter(*(void**)(p + 0x2c4));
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

extern "C" void* fn_801D0F40(void* self);
extern "C" void InitDefaultRecord(void* rec);
extern void* lbl_804A6550[];

extern "C" void* fn_8021A2D0(u8* self) {
    fn_801D0F40(self);
    *(void***)self = lbl_804A6550;
    *(s32*)(self + 0x2a8) = 0;
    *(f32*)(self + 0x2ac) = 1.5f;
    *(s32*)(self + 0x2b0) = 0;
    *(s32*)(self + 0x2b4) = 0;
    *(s32*)(self + 0x2b8) = -1;
    *(f32*)(self + 0x2bc) = 0.0f;
    *(f32*)(self + 0x2c0) = 0.0f;
    *(s32*)(self + 0x2c4) = 0;
    InitDefaultRecord(self + 0x2c8);
    *(f32*)(self + 0x2d8) = 0.0f;
    return self;
}

struct J3DFrameCtrl {
    BOOL checkPass(f32 frame);
};

extern "C" void Actor_PlaySound(void* self, u32 id, s32 c);
extern "C" void fn_801CE4BC(void* self);
extern "C" void fn_8021B668(void* self);

extern "C" void fn_8021917C(u8* self) {
    if (*(s32*)(self + 0x278) == 1) {
        if (((J3DFrameCtrl*)(self + 0x294))->checkPass(0.1f) || ((J3DFrameCtrl*)(self + 0x294))->checkPass(22.1f) ||
            ((J3DFrameCtrl*)(self + 0x294))->checkPass(44.1f))
        {
            Actor_PlaySound(self, 0x4006b, 0);
        }
    }
    s32 prev = *(s32*)(self + 0x280);
    fn_801CE4BC(self);
    s32 state = *(s32*)(self + 0x278);
    s32 cur = *(s32*)(self + 0x280);
    if (state == 1 && prev != 5 && cur == 5) {
        fn_8021B668(self);
    }
}



static inline bool kepo_IsTalkState(u8* self) {
    bool active = false;
    switch (*(s32*)(self + 0x248)) {
    case 2:
        if (*(s32*)(self + 0x2b4) == 3) active = true;
        break;
    case 6: case 7: case 8: case 9: case 10: active = true; break;
    }
    return active;
}

extern "C" {
u8 Actor_CanTargetPlayer(u8* self, s32 i);
bool IsPlayerLinked(u32 i);
s32 GetPlayerLinkTargetIndex(u32 i);
s32 PlayerIndexToPadChannel(s32 i);
u32 Pad_GetTriggeredButtons(void* w, s32 h, s32 flags);
s32 Player_GetFacingByIndex(s32 i);
void* GetPlayerPosition(s32 player);
}
extern void* gPadState;
extern f32 lbl_8046A640[];
extern f32 lbl_8053FC84;

#pragma float_expressions on
#pragma opt_propagation off
static inline u32 kepo_PlayerPadTrig(s32 i, s32 mask) {
    return Pad_GetTriggeredButtons(gPadState, PlayerIndexToPadChannel(IsPlayerLinked(i) ? GetPlayerLinkTargetIndex(i) : i), mask);
}
extern "C" u8 fn_8021A570(void*, bool);
extern "C" s32 Actor_GetDirToPlayer(u8* self, f32* pos, s32 i, u8 c);
extern "C" s32 GetOppositeDir(s32);
extern "C" void fn_80230BF4(s32 player, s32 a);
extern "C" void SetPlayerPoseAtPosition(s32 player, void* obj, s32 a, s32 b, s32 c, s32 d, s32 e);
extern "C" s32 Game_CountActivePlayers(void* game);
extern void* gGameContext;
static inline void kepo_StartPlayerReaction(u8* self) {
    s32 n = Game_CountActivePlayers(gGameContext);
    for (s32 player = 0; player < n; player++) {
        s32 dir = GetOppositeDir(Actor_GetDirToPlayer(self, (f32*)(self + 0xc), player, 0));
        fn_80230BF4(player, dir);
        SetPlayerPoseAtPosition(player, GetPlayerPosition(player), dir + 0x3c, 0xff, -0x80, -0x80, 1);
    }
}
static inline void kepo_UpdateTalkVoice(u8* self) {
    bool play = false;
    if (*(s32*)(self + 0x248) != 10) {
        if (kepo_IsTalkState(self)) play = true;
    }
    if (fn_8021A570(self + 0x2c8, play)) {
        switch (*(s32*)(self + 0x2c8)) {
        case 0: Actor_PlaySound(self, 0x4006e, 0); break;
        case 1: Actor_PlaySound(self, 0x4006d, 0); break;
        }
    }
}
static inline bool kepo_IsPlayerInBox(u8* self) {
    bool found;
    s32 i;
    f32 b3;
    f32 b2;
    f32 b1;
    f32 b0;
    f32 ay;
    f32 ax;
    f32 xOrigin;
    f32 yOrigin;
    f32 k;
    s32 room;
    found = false;
    i = found;
    k = lbl_8053FC84;
    yOrigin = *(f32*)(self + 0x10);
    xOrigin = *(f32*)(self + 0xc);
    b3 = k + yOrigin;
    b2 = k + xOrigin;
    b1 = yOrigin - k;
    b0 = xOrigin - k;
    do {
        if (!Actor_CanTargetPlayer(self, i)) continue;
        if (kepo_PlayerPadTrig(i, 0x100) == 0) continue;
        ay = lbl_8046A640[Player_GetFacingByIndex(i) * 2 + 1];
        ax = lbl_8046A640[Player_GetFacingByIndex(i) * 2];
        f32* playerPos = (f32*)GetPlayerPosition(i);
        f32 x = ax + playerPos[0];
        f32 y = ay + playerPos[1];
        bool inside = false;
        if (x >= b0 && y >= b1 && x < b2 && y < b3) inside = true;
        if (!inside) continue;
        found = true;
        break;
    } while (++i < 4);
    return found;
}
extern "C" void fn_8021923C(u8* self) {
    void Kepo_SetState(u8* self, s32 state);
    void AnmSeqCtrl_SetSeq(void* anim, s32 a, s32 b, s32 c);
    void Actor_PlaySound(void* self, u32 id, s32 c);
    void Actor_GetHitBox(u8* a, f32* out);
    void PlayerMgr_OfferInteraction(s32 a, s32 b, s32 c, s32 d, s32 e);
    s32 Talk_GetRequestingPlayer(s32 h);
    void Players_OfferInteractionInArea(f32* box, s32 room, s32 h, s32 a, s32 b);
    u8 fn_8038BD08(s32 a, s32 id, s32 room, f32* v, s32 c);
    u8 Msg_TryShowForPlayer(s32 a, s32 id, s32 h, s32 room, f32* v, s32 c);
    u8 Talk_IsFinished(s32 a, s32 h);
    u8 Talk_PollMessageDone(s32 a);
    u8 Talk_TryEndInteraction(s32 a, s32 h);
    s32 Actor_FindPlayerInRange(u8* self, f32* pos, f32 speed);
    u8 Players_TryHoldAll(void);
    u8 AnmSeqCtrl_IsEndStop(void* anim);
    void* GetActorPool(void);
    void Players_SetAllHoldMode(s32);
    void fn_80138B7C(void* p);
    void PlayMenuSound(void* p, u32 a, s32 b);
    extern f32 lbl_8053FC5C;
    extern f32 lbl_8053FC78;
    extern f32 lbl_8053FC88;
    extern f32 lbl_8053FC8C;
    extern f32 lbl_8053FC90;
    extern void* gSoundMgr;

    f32 box[4];
    f32 v0[3];
    f32 v6[3];
    f32 v8[3];
    s32 n;

    if (*(s32*)(self + 0x248) == 3) {
        f32 k;
        f32 x;
        f32 upperX;
        f32 upperY;
        f32 y;
        f32 lowerX;
        f32 lowerY;
        k=lbl_8053FC84;
        y=*(f32*)(self+0x10);
        x=*(f32*)(self+0xc);
        upperY=k+y;
        upperX=k+x;
        lowerX=x-k;
        lowerY=y-k;
        box[3] = upperY;
        box[0] = lowerX;
        box[1] = lowerY;
        box[2] = upperX;
    } else {
        Actor_GetHitBox(self, box);
    }

    switch (*(s32*)(self + 0x248)) {
    case 0:
        *(s32*)(self + 0x2b8) = 0;
        PlayerMgr_OfferInteraction(*(s32*)(self + 0x2b8), *(s32*)(self + 4), *(s32*)(self + 0x198), 0, 0);
        if (Talk_GetRequestingPlayer(*(s32*)(self + 0x198)) == *(s32*)(self + 0x2b8)) {
            v0[0] = lbl_8053FC5C;
            v0[1] = lbl_8053FC88;
            v0[2] = lbl_8053FC5C;
            if (fn_8038BD08(*(s32*)(self + 0x2b8), 0x150, *(s32*)(self + 4), v0, 2)) {
                Kepo_SetState(self, 1);
            }
        }
        break;
    case 1:
        PlayerMgr_OfferInteraction(*(s32*)(self + 0x2b8), *(s32*)(self + 4), *(s32*)(self + 0x198), 0, 0);
        if (!Talk_PollMessageDone(*(s32*)(self + 0x2b8))) break;
        if (!Talk_TryEndInteraction(*(s32*)(self + 0x2b8), *(s32*)(self + 0x198))) break;
        Kepo_SetState(self, 4);
        break;
    case 2:
        *(s32*)(self + 0x2b8) = Actor_FindPlayerInRange(self, (f32*)(self + 0xc), 16.0f * *(f32*)(self + 0x2ac));
        if (*(s32*)(self + 0x2b8) < 0) break;
        if (!Players_TryHoldAll()) break;
        if (*(s32*)(self + 0x2b4) == 0) {
            Kepo_SetState(self, 4);
        } else if (*(s32*)(self + 0x2b4) == 3) {
            Kepo_SetState(self, 8);
        }
        break;
    case 3:
        Players_OfferInteractionInArea(box, *(s32*)(self + 4), *(s32*)(self + 0x198), 1, 0);
        if (kepo_IsPlayerInBox(self)) {
            PlayMenuSound(gSoundMgr, 0x47, -1);
            Kepo_SetState(self, 4);
        }
        break;
    case 4:
        if (__fabsf(*(f32*)(self + 0x24) - *(f32*)(self + 0xc)) < lbl_8053FC78 &&
            __fabsf(*(f32*)(self + 0x28) - *(f32*)(self + 0x10)) < lbl_8053FC78) {
            *(f32*)(self + 0xc) = *(f32*)(self + 0x24);
            *(f32*)(self + 0x10) = *(f32*)(self + 0x28);
            Kepo_SetState(self, 5);
            break;
        } else {
            if (AnmSeqCtrl_IsEndStop(self + 0x270)) {
                if (*(s32*)(self + 0x278) == 0) {
                    AnmSeqCtrl_SetSeq(self + 0x270, 1, 0, 0);
                } else {
                    AnmSeqCtrl_SetSeq(self + 0x270, 0, 0, 0);
                }
            }
        }
        if (*(s32*)(self + 0x24c) == 0x2d) {
            Actor_PlaySound(self, 0x4006c, 0);
        }
        break;
    case 5:
        if (*(f32*)(self + 0x14) <= 16.0f) {
            *(f32*)(self + 0x14) = 16.0f;
            if (AnmSeqCtrl_IsEndStop(self + 0x270)) {
                if (*(s32*)(self + 0x2b4) == 0) {
                    Kepo_SetState(self, 8);
                } else {
                    Kepo_SetState(self, 6);
                }
            }
        }
        break;
    case 6:
        if (((u8*)GetActorPool())[0x3041] == 0) {
            Players_OfferInteractionInArea(box, *(s32*)(self + 4), *(s32*)(self + 0x198), 1, 0);
            *(s32*)(self + 0x2b8) = Talk_GetRequestingPlayer(*(s32*)(self + 0x198));
            if (*(s32*)(self + 0x2b8) >= 0) {
                v6[0] = lbl_8053FC5C;
                v6[1] = lbl_8053FC88;
                v6[2] = lbl_8053FC5C;
                if (Msg_TryShowForPlayer(*(s32*)(self + 0x2b8), *(s32*)(self + 0x2a8), *(s32*)(self + 0x198), *(s32*)(self + 4), v6, 0)) {
                    Kepo_SetState(self, 7);
                }
            }
        }
        break;
    case 7:
        Players_OfferInteractionInArea(box, *(s32*)(self + 4), *(s32*)(self + 0x198), 1, 0);
        if (!Talk_IsFinished(*(s32*)(self + 0x2b8), *(s32*)(self + 0x198))) break;
        if (*(u32*)(self + 0x230) & 0x4000) {
            Kepo_SetState(self, 0xa);
        } else {
            Kepo_SetState(self, 6);
        }
        break;
    case 8:
        PlayerMgr_OfferInteraction(*(s32*)(self + 0x2b8), *(s32*)(self + 4), *(s32*)(self + 0x198), 0, 0);
        if (Talk_GetRequestingPlayer(*(s32*)(self + 0x198)) != *(s32*)(self + 0x2b8)) break;
        v8[0] = lbl_8053FC5C;
        v8[1] = lbl_8053FC88;
        v8[2] = lbl_8053FC5C;
        if (!Msg_TryShowForPlayer(*(s32*)(self + 0x2b8), *(s32*)(self + 0x2a8), *(s32*)(self + 0x198), *(s32*)(self + 4), v8, 0x4002)) break;
        if (*(u32*)(self + 0x230) & 0x10000) {
            fn_80138B7C(gGameContext);
            kepo_StartPlayerReaction(self);
        }
        Kepo_SetState(self, 9);
        break;
    case 9:
        PlayerMgr_OfferInteraction(*(s32*)(self + 0x2b8), *(s32*)(self + 4), *(s32*)(self + 0x198), 0, 0);
        if (!Talk_PollMessageDone(*(s32*)(self + 0x2b8))) break;
        if (!Talk_TryEndInteraction(*(s32*)(self + 0x2b8), *(s32*)(self + 0x198))) break;
        if (*(u32*)(self + 0x230) & 0x10000) {
            n = Game_CountActivePlayers(gGameContext);
            for(s32 player=0;player<n;player++) {
                fn_80230BF4(player,1);
                SetPlayerPoseAtPosition(player,GetPlayerPosition(player),0x3d,0xff,-0x80,-0x80,1);
            }
        }
        Players_SetAllHoldMode(0);
        if (*(u32*)(self + 0x230) & 0x4000) {
            Kepo_SetState(self, 0xa);
        } else {
            Kepo_SetState(self, 6);
        }
        break;
    case 10:
        if (*(u16*)(self + 0x2ce) != 0) break;
        Kepo_SetState(self, 0xb);
        break;
    case 11:
        if (!(*(f32*)(self + 0x14) >= 35.0f)) break;
        *(f32*)(self + 0x14) = 35.0f;
        if (!AnmSeqCtrl_IsEndStop(self + 0x270)) break;
        Kepo_SetState(self, 0xc);
        break;
    case 12:
        if (__fabsf(*(f32*)(self + 0x2bc) - *(f32*)(self + 0xc)) < lbl_8053FC78 &&
            __fabsf(*(f32*)(self + 0x2c0) - *(f32*)(self + 0x10)) < lbl_8053FC78) {
            *(u8*)(self + 0x11c) = 0;
            break;
        }
        if (AnmSeqCtrl_IsEndStop(self + 0x270)) {
            if (*(s32*)(self+0x278)==0) AnmSeqCtrl_SetSeq(self+0x270,1,0,0);
            else AnmSeqCtrl_SetSeq(self + 0x270,0,0,0);
        }
        break;
    }
    kepo_UpdateTalkVoice(self);
}
#pragma opt_propagation reset
#pragma float_expressions reset
extern "C" void fn_8021B5A0(void* self);
extern "C" void fn_8021B5C4(void* self);
extern "C" void SwingRecord_Choose(void* p);
extern "C" void setRoomSwitch(void* mgr, s32 id, s32 a, s32 b);
extern "C" void fn_8043A0E8(s32 a);
extern "C" void fn_8043A608(u32 a);
extern "C" void AnmSeqCtrl_SetSeq(void* p, s32 a, s32 b, s32 c);
extern "C" void fn_801CBB98(f32* box, void* obj, f32 f, s32 t, f32* out);
extern u32 gHud;
extern f32 lbl_8053FC90;
extern const f32 lbl_8053FC94;
extern const f32 lbl_8053FC98;
static inline bool kepoIsSwingState(s32 state) {
    bool result = false;
    switch (state) {
    case 5:
    case 11:
        result = true;
        break;
    }
    return result;
}

#pragma opt_propagation off
/* KEPO: leave the current state (0x248), run the new state's entry actions, and restart the
 * state timer (0x24C). Entering/leaving a swing state (5, 11) toggles via fn_8021B5C4/fn_8021B5A0. */
extern "C" void Kepo_SetState(u8* self, s32 state) {
    s32 oldState = *(s32*)(self + 0x248);
    if (!kepoIsSwingState(oldState) && kepoIsSwingState(state)) {
        fn_8021B5C4(self);
    } else if (kepoIsSwingState(oldState) && !kepoIsSwingState(state)) {
        fn_8021B5A0(self);
    }

    /* exit actions of the old state */
    switch (*(s32*)(self + 0x248)) {
    case 5:
        SwingRecord_Choose(self + 0x2c8);
        break;
    case 7:
    case 9: {
        s32 message = *(s32*)(self + 0x2b0);
        if (message != 0) {
            setRoomSwitch(GetAreaManager(), message, 1, 0xff);
        }
        if (*(u32*)(self + 0x230) & 0x10000) {
            fn_8043A0E8(1);
        }
        if (*(u32*)(self + 0x230) & 0x8000) {
            fn_8043A608(gHud);
            *(u32*)(self + 0x230) &= 0xffff7fff;
        }
    } break;
    }

    /* entry actions of the new state */
    switch ((u32)state) {
    case 0:
    case 1:
    case 2:
    case 3:
        break;
    case 4: {
        s32 room;
        u8* screen;
        f32 out[2];
        *(f32*)(self + 0x258) = lbl_8053FC94;
        room = *(s32*)(self + 4);
        screen = (u8*)GetAreaManager();
        if (room < 8) {
            screen += 0xcc;
        } else {
            screen += 0xdc;
        }
        void* pos = self + 0x24;
        s32 angle = -0x5556;
        if (*(u32*)(self + 0x230) & 0x2000) angle = 0x5556;
        fn_801CBB98((f32*)screen, pos, lbl_8053FC98, angle, out);
        f32 z;
        f32 x;
        f32 y;
        y = out[1];
        x = out[0];
        z = lbl_8053FC90;
        *(f32*)(self + 0xc) = x;
        *(f32*)(self + 0x10) = y;
        *(f32*)(self + 0x14) = z;
    } break;
    case 5:
        *(f32*)(self + 0x258) = 0.0f;
        AnmSeqCtrl_SetSeq(self + 0x270, 2, 0, 0);
        break;
    case 6:
    case 8:
        *(f32*)(self + 0x258) = 0.0f;
        break;
    case 7:
    case 9:
        *(f32*)(self + 0x258) = 0.0f;
        Actor_PlaySound(self, 0x4006c, 0);
        break;
    case 10:
        *(f32*)(self + 0x258) = 0.0f;
        *(u8*)(self + 0x2d4) = 1;
        break;
    case 11:
        *(f32*)(self + 0x258) = 0.0f;
        AnmSeqCtrl_SetSeq(self + 0x270, 3, 0, 0);
        break;
    case 12: {
        s32 room;
        u8* screen;
        s32 angle;
        *(f32*)(self + 0x258) = lbl_8053FC94;
        AnmSeqCtrl_SetSeq(self + 0x270, 1, 0, 0);
        room = *(s32*)(self + 4);
        screen = (u8*)GetAreaManager();
        if (room < 8) {
            screen += 0xcc;
        } else {
            screen += 0xdc;
        }
        if (*(u32*)(self + 0x230) & 0x10000) {
            u32 flags = *(volatile u32*)(self + 0x230);
            angle = -0x3556;
            *(u32*)(self + 0x230) = flags | 0x2000;
        } else if (*(u32*)(self + 0x230) & 0x2000) {
            angle = -0x2aaa;
        } else {
            angle = 0x2aaa;
        }
        fn_801CBB98((f32*)screen, self + 0x24, lbl_8053FC98, angle, (f32*)(self + 0x2bc));
    } break;
    }

    *(s32*)(self + 0x24c) = 0;
    *(s32*)(self + 0x248) = state;
}
#pragma opt_propagation reset
struct KepoVec2 { f32 x, y; };
extern "C" void Actor_CalcStepToPos(void* self, f32 speed, void* dir, KepoVec2* out);

extern "C" void fn_80218F90(u8* self) {
    KepoVec2 v;
    *(f32*)(self + 0x3c) = 0.0f;
    *(f32*)(self + 0x40) = 0.0f;
    *(f32*)(self + 0x44) = 0.0f;
    switch (*(s32*)(self + 0x248)) {
    case 4:
        Actor_CalcStepToPos(self, *(f32*)(self + 0x254), self + 0x24, &v);
        *(f32*)(self + 0x3c) = v.x;
        *(f32*)(self + 0x40) = v.y;
        break;
    case 5:
        *(f32*)(self + 0x44) = -0.5f;
        break;
    case 0xb:
        if (*(s32*)(self + 0x280) >= 0xf || *(s32*)(self + 0x280) < 0xb) {
            *(f32*)(self + 0x44) = 0.8f;
        }
        break;
    case 0xc:
        Actor_CalcStepToPos(self, *(f32*)(self + 0x254), self + 0x2bc, &v);
        *(f32*)(self + 0x3c) = v.x;
        *(f32*)(self + 0x40) = v.y;
        break;
    }
}

struct KepoGlobals {
    u8 pad0[0x2c];
    u8* m2c;
};
extern KepoGlobals* gGraphicsMgr;
extern void* gGameContext;
extern "C" BOOL ApproachByStep(f32* v, f32 target, f32 step);
extern "C" s32 Game_CountActivePlayers(void* game);
extern "C" void fn_80230BF4(s32 player, s32 a);
extern "C" void* GetPlayerPosition(s32 player);
extern "C" void SetPlayerPoseAtPosition(s32 player, void* obj, s32 a, s32 b, s32 c, s32 d, s32 e);
extern "C" void fn_801CE0A4(void* self, void* arg);
extern "C" void fn_8021B548(void* self);

static inline u32 kepoFlag(u8* self) {
    return *(u32*)(self + 0x230) & 0x10000;
}

extern "C" void fn_8021906C(u8* self, void* arg) {
    if (kepoFlag(self) && kepoFlag(self)) {
        switch (*(s32*)(self + 0x248)) {
        case 0:
        case 1:
            break;
        default:
            if (255.0f != *(f32*)(self + 0x2d8) && !ApproachByStep((f32*)(self + 0x2d8), 255.0f, 1.0f)) {
                s32 n = Game_CountActivePlayers(gGameContext);
                for (s32 i = 0; i < n; i++) {
                    fn_80230BF4(i, 1);
                    SetPlayerPoseAtPosition(i, GetPlayerPosition(i), 0x3d, 0xff, -0x80, -0x80, 1);
                }
            }
            break;
        }
        gGraphicsMgr->m2c[0xc] = (s32)*(f32*)(self + 0x2d8);
    }
    fn_801CE0A4(self, arg);
    fn_8021B548(self);
}

#pragma float_expressions on
#include "JSystem/JAudio/JASFakeMatchFSA.h"
