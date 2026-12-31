// TU 0x80313c20-0x80316e34 (actor TWTG).
// Function bodies from EverydaySimpleDev/FSA-Decomp (CC0), commit 09725c3.
#include "Game/RegionalOffsets.h"
#include "Game/esd/types.h"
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
#ifndef unknown
#define unknown jsys_unknown
#endif
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JMath/JMath.h"
#include "Game/AnimEffectRec.h"
#include "Game/Twtg.h"

struct Actor {
    Actor();
    ~Actor();
};

extern "C" void ResetResourceHandleRecord(void* h);

class ResourceHandle {
public:
    ResourceHandle() { ResetResourceHandleRecord(this); }
    ~ResourceHandle();
private:
    unsigned char pad[0x1c];
};

class Twtg : public Actor {
public:
    Twtg();
    void update();
    void updateCapture();
    void updateStageChangeTalk();
    void updateIdle();
    void updateMessage();
    void updateRankings();
    void updateFirstReward500();
    void updateFirstReward300();
    void updateEligibleRewards();
    void updateScoreDialogue();
    void updateRandomReward();
    void updatePlayerSelection();
};

typedef void (Twtg::*TwtgStateFn)();

extern const s32 sTwtgMessages[] = { 0x474, 0x475, 0x476, 0x477, 0x478, 0x479, 0x47a, 0x47b };
extern const s32 sTwtgStates[] = { 5, 6, 7, 8, 9, 10, 8, 8 };
extern const s32 sTwtgIdleFrames[] = { 19, 20, 21, 22 };
extern const char sTwtgSprite[] = "enemy_both2_sob.bin";

// State handlers, indexed by the state at +0x230.
TwtgStateFn lbl_804AACDC[11] = {
    &Twtg::updateCapture,
    &Twtg::updateStageChangeTalk,
    &Twtg::updateIdle,
    &Twtg::updateMessage,
    &Twtg::updateRankings,
    &Twtg::updateFirstReward500,
    &Twtg::updateFirstReward300,
    &Twtg::updateEligibleRewards,
    &Twtg::updateScoreDialogue,
    &Twtg::updateRandomReward,
    &Twtg::updatePlayerSelection,
};

extern "C" {
void* fn_803169E0(char*, s16);
void fn_803167F4(char*);
void fn_8031662C(char*);
void update__4TwtgFv(Twtg*);
void v02__5ActorFv();
void v04__5ActorFv();
void v05__5ActorFv();
void v07__5ActorFv();
void v08__5ActorFv();
void v09__5ActorFv();
void v10__5ActorFUlUl();
void v11__5ActorFv();
void v12__5ActorFv();
void v13__5ActorFv();
void v14__5ActorFv();
void v15__5ActorFv();
void v16__5ActorFv();
void v17__5ActorFiPf();
void v18__5ActorFiPf();

void* lbl_804AAD60[] = {
    NULL, NULL,
    (void*)fn_803169E0,
    (void*)fn_803167F4,
    (void*)v02__5ActorFv,
    (void*)update__4TwtgFv,
    (void*)v04__5ActorFv,
    (void*)v05__5ActorFv,
    (void*)fn_8031662C,
    (void*)v07__5ActorFv,
    (void*)v08__5ActorFv,
    (void*)v09__5ActorFv,
    (void*)v10__5ActorFUlUl,
    (void*)v11__5ActorFv,
    (void*)v12__5ActorFv,
    (void*)v13__5ActorFv,
    (void*)v14__5ActorFv,
    (void*)v15__5ActorFv,
    (void*)v16__5ActorFv,
    (void*)v17__5ActorFiPf,
    (void*)v18__5ActorFiPf,
};
}

extern "C" void Actor_PlaySound(void* this_, s32 p1, s32 p2);
extern "C" void Actor_DrawSprite(void* this_, const char* name, s32 id, s32 a, s32 b, f32 s0, f32 s1);
extern "C" void Actor_SyncSpriteToGba(u32 callerID, u32 ownerID, void* posPtr, s32 effectRef, s32 flag,
                            s32 mode, s32 targetPlayerIdx, s32 kind, s32 stackArg9, s32 stackArg10);

extern "C" void Players_RegisterArea(TwtgBox* box, u32 room, u32 id);

extern "C" void Players_OfferInteractionInArea(TwtgBox*, s32, void*, s32, s32);
extern "C" s32 Talk_GetRequestingPlayer(void*);
extern "C" u8 fn_802300EC(void);
extern "C" s32 Player_GetFacingByIndex(s32);
extern "C" u8 Msg_OpenMessage(s32, s32, void*, s32, JGeometry::TVec3f, s32);
extern "C" void fn_8022FF8C(s32, TwtgBox*, s32, void*, s32, s32);
extern "C" u8 Talk_IsFinished(s32, void*);

void Twtg::updateMessage() {
    char* p = (char*)this;
    TwtgBox b;
    b.min.x = *(f32*)(p + 0x60);
    b.min.y = *(f32*)(p + 0x64);
    b.max.x = *(f32*)(p + 0x68);
    b.max.y = *(f32*)(p + 0x6c);
    b.min.x += *(f32*)(p + 0xc);
    b.min.y += *(f32*)(p + 0x10);
    b.max.x += *(f32*)(p + 0xc);
    b.max.y += *(f32*)(p + 0x10);
    s32 msg;
    s32 slot;
    if (*(s32*)(p + 0x234) != 1) {
        Players_OfferInteractionInArea(&b, *(s32*)(p + 4), *(void**)(p + 0x198), 1, 0);
        slot = Talk_GetRequestingPlayer(*(void**)(p + 0x198));
        if (slot >= 0 && fn_802300EC() && Player_GetFacingByIndex(slot) == 3) {
            msg = *(s32*)(p + 0x268);
            void* room = *(void**)(p + 0x198);
            s32 player = *(s32*)(p + 4);
            if (Msg_OpenMessage(slot, msg, room, player, *(JGeometry::TVec3f*)(p + 0xc), 0x220)) {
                *(s32*)(p + 0x254) = slot;
                *(s32*)(p + 0x268) = msg;
                *(s32*)(p + 0x234) = 1;
            }
        }
    } else {
        fn_8022FF8C(*(s32*)(p + 0x254), &b, *(s32*)(p + 4), *(void**)(p + 0x198), 1, 0);
        if (Talk_IsFinished(*(s32*)(p + 0x254), *(void**)(p + 0x198))) {
            *(s32*)(p + 0x254) = -1;
            *(s32*)(p + 0x234) = 0;
        }
    }
}

static const f32 sTwtgFacingRange = 80.0f;
static const f32 sTwtgAngleUnitsPerRadian = 10430.378f;
extern char* gGameContext;
extern "C" s32 GetPlayerRoom(s32);
extern "C" void Actor_GetNearestPlayerDir(void* p, JGeometry::TVec3f* out, f32* dist, s32 idx);
extern "C" void fn_8013665C(void* game, s32 a, s32 b);
extern u8 lbl_8053ABF8;
extern u8 gGameSharedState[];
extern "C" u8 Talk_PollMessageDone(s32 slot);
extern "C" u8 fn_8038470C(s32 slot, s32 msg);
extern "C" void PlayerMgr_OfferInteraction(s32 slot, s32 player, void* room, s32 a, s32 b);
extern "C" void fn_8013670C(char* game, s32 msg);
extern "C" s32 fn_8037EFB4(s32 slot);
extern "C" void Talk_TryEndInteraction(s32 slot, void* room);
extern "C" u8 Player_IsBeingCarried(s32 slot);
extern "C" u8 fn_8022F478(s32 slot);
extern "C" JGeometry::TVec3f* GetPlayerPosition(s32 slot);
extern "C" void fn_80230BF4(s32 slot, s32 v);
extern "C" void SetPlayerPoseAtPosition(s32 slot, JGeometry::TVec3f* v, s32 a, s32 b, s32 c, s32 d, s32 e);

static inline void twtgUpdateDir(char* p, JGeometry::TVec3f& v, f32& dist) {
    if (*(s32*)(p + 0x274) <= 0) {
        *(s32*)(p + 0x274) = 20;
        s32 room;
        s32 owner;
        if (*(s32*)(p + 0x254) < 0 || (room = *(s32*)(p + 0x4), owner = GetPlayerRoom(*(s32*)(p + 0x254)), owner != room)) {
            Actor_GetNearestPlayerDir(p, &v, &dist, 0);
        } else {
            Actor_GetNearestPlayerDir(p, &v, &dist, *(s32*)(p + 0x254) + 1);
        }
        if (dist < sTwtgFacingRange) {
            f32 ang = JMAAtan2Radian(-v.x, -v.y);
            ang *= sTwtgAngleUnitsPerRadian;
            u16 a = (s32)ang;
            if (a < 0x2000 || a >= 0xe000) {
                *(s32*)(p + 0x270) = 3;
            } else if (a >= 0x2000 && a < 0x6000) {
                *(s32*)(p + 0x270) = 1;
            } else if (a >= 0x6000 && a <= 0xa000) {
                *(s32*)(p + 0x270) = 2;
            } else {
                *(s32*)(p + 0x270) = 0;
            }
        } else {
            *(s32*)(p + 0x270) = 2;
        }
    } else {
        (*(s32*)(p + 0x274))--;
    }
}

extern "C" s32 Game_CountActivePlayers(void* game);
extern "C" void* GetAreaManager(void);
extern "C" void fn_803894BC(s32 slot, s32 v);
extern void* gHud;
extern "C" void fn_8043D874(void* mgr, s32 k, s32 a, s32 b);

static inline u8 twtgPlayerFlag(const s32 i) {
    char* rec = (char*)GetAreaManager();
    if (i >= 0 && i < 4) {
        return rec[0x131d8 + i];
    }
    return 0;
}

static inline u8 twtgAsk(char* p, s32 msg) {
    if (fn_8038470C(*(s32*)(p + 0x254), msg)) {
        *(s32*)(p + 0x268) = msg;
        *(s32*)(p + 0x234) = 1;
        return 1;
    }
    return 0;
}

struct TwtgRandom {
    u32 seed;
    f32 get() {
        union { f32 f; u32 s; } out;
        seed = seed * 0x19660d + 0x3c6ef35f;
        out.s = (seed >> 9) | 0x3f800000;
        return out.f - 1.0f;
    }
};

#pragma opt_propagation off
// Turns the actor toward nearby players and advances its dialogue and player selection sequence.
void Twtg::updatePlayerSelection() {
    char* actor = (char*)this;
    TwtgBox worldBounds;
    JGeometry::TVec3f playerDirection;
    f32 playerDistance;
    s32 playerCount;
    s32 playerSlot;
    s32 stepOrMessageId;

    if (*(s32*)(actor + 0x274) <= 0) {
        *(s32*)(actor + 0x274) = 20;
    
        s32 playerRoom;
        if (*(s32*)(actor + 0x254) < 0 || (playerSlot = *(s32*)(actor + 0x4), playerRoom = GetPlayerRoom(*(s32*)(actor + 0x254)), playerRoom != playerSlot)) {
            Actor_GetNearestPlayerDir(actor, &playerDirection, &playerDistance, 0);
        } else {
            Actor_GetNearestPlayerDir(actor, &playerDirection, &playerDistance, *(s32*)(actor + 0x254) + 1);
        }
        if (playerDistance < sTwtgFacingRange) {
            f32 x = -playerDirection.x;
            f32 y = -playerDirection.y;
            f32 radians = JMAAtan2Radian(x, y);
            radians *= sTwtgAngleUnitsPerRadian;
            u16 facingAngle = (s32)radians;
            if (facingAngle < 0x2000 || facingAngle >= 0xe000) {
                *(s32*)(actor + 0x270) = 3;
            } else if (facingAngle >= 0x2000 && facingAngle < 0x6000) {
                *(s32*)(actor + 0x270) = 1;
            } else if (facingAngle >= 0x6000 && facingAngle <= 0xa000) {
                *(s32*)(actor + 0x270) = 2;
            } else {
                *(s32*)(actor + 0x270) = 0;
            }
        } else {
            *(s32*)(actor + 0x270) = 2;
        }
    } else {
        (*(s32*)(actor + 0x274))--;
    }

    worldBounds.min.x = *(f32*)(actor + 0x258);
    worldBounds.min.y = *(f32*)(actor + 0x25c);
    worldBounds.max.x = *(f32*)(actor + 0x260);
    worldBounds.max.y = *(f32*)(actor + 0x264);
    worldBounds.min.x += *(f32*)(actor + 0xc);
    worldBounds.min.y += *(f32*)(actor + 0x10);
    worldBounds.max.x += *(f32*)(actor + 0xc);
    worldBounds.max.y += *(f32*)(actor + 0x10);
    if (*(s32*)(actor + 0x234) == 0) {
        playerCount = Game_CountActivePlayers(gGameContext);
        switch (*(s32*)(actor + 0x238)) {
        case 0:
            Players_OfferInteractionInArea(&worldBounds, *(s32*)(actor + 4), *(void**)(actor + 0x198), 0, 0);
            playerSlot = Talk_GetRequestingPlayer(*(void**)(actor + 0x198));
            if (playerSlot >= 0 && fn_802300EC()) {
                void* room = *(void**)(actor + 0x198);
                s32 player = *(s32*)(actor + 4);
                if (Msg_OpenMessage(playerSlot, 0x4db, room, player, *(JGeometry::TVec3f*)(actor + 0xc), 0x110)) {
                    *(s32*)(actor + 0x254) = playerSlot;
                    *(s32*)(actor + 0x268) = 0x4db;
                    *(s32*)(actor + 0x234) = 1;
                }
            }
            break;
        case 1:
            fn_8022FF8C(*(s32*)(actor + 0x254), &worldBounds, *(s32*)(actor + 4), *(void**)(actor + 0x198), 1, 0);
            twtgAsk(actor, 0x4cf);
            break;
        case 2:
            fn_8022FF8C(*(s32*)(actor + 0x254), &worldBounds, *(s32*)(actor + 4), *(void**)(actor + 0x198), 1, 0);
            twtgAsk(actor, 0x4dc);
            for (playerSlot = 0; playerSlot < playerCount; playerSlot++) {
                if (twtgPlayerFlag(playerSlot)) {
                    break;
                }
            }
            if (playerSlot >= playerCount) {
                *(s32*)(actor + 0x238) = 7;
            }
            break;
        case 3:
        case 4:
        case 5:
        case 6:
            fn_8022FF8C(*(s32*)(actor + 0x254), &worldBounds, *(s32*)(actor + 4), *(void**)(actor + 0x198), 1, 0);
            while ((stepOrMessageId = *(s32*)(actor + 0x238)) < 7) {
                playerSlot = stepOrMessageId - 3;
                if (twtgPlayerFlag(playerSlot)) {
                    break;
                }
                (*(s32*)(actor + 0x238))++;
            }
            if (*(s32*)(actor + 0x238) < playerCount + 3) {
                stepOrMessageId = *(s32*)(actor + 0x238) + 0x4d1;
                if (fn_8038470C(*(s32*)(actor + 0x254), stepOrMessageId)) {
                    *(s32*)(actor + 0x268) = stepOrMessageId;
                    *(s32*)(actor + 0x234) = 1;
                }
                break;
            }
        case 7:
            fn_8022FF8C(*(s32*)(actor + 0x254), &worldBounds, *(s32*)(actor + 4), *(void**)(actor + 0x198), 1, 0);
            if (twtgAsk(actor, 0x4dd)) {
                for (stepOrMessageId = 0; stepOrMessageId < playerCount; stepOrMessageId++) {
                    if (twtgPlayerFlag(stepOrMessageId)) {
                        fn_8043D874(gHud, stepOrMessageId, -0x12c, 0);
                    }
                }
                *(s32*)(actor + 0x238) = 8;
            }
            break;
        case 8:
            fn_8022FF8C(*(s32*)(actor + 0x254), &worldBounds, *(s32*)(actor + 4), *(void**)(actor + 0x198), 1, 0);
            twtgAsk(actor, 0x4de);
            break;
        default:
            *(s32*)(actor + 0x230) = 4;
            *(s32*)(actor + 0x238) = 5;
            *(s32*)(actor + 0x254) = 0;
            *(s32*)(actor + 0x234) = 0;
            break;
        }
    } else if (*(s32*)(actor + 0x234) == 1) {
        fn_8022FF8C(*(s32*)(actor + 0x254), &worldBounds, *(s32*)(actor + 4), *(void**)(actor + 0x198), 1, 0);
        if (Talk_PollMessageDone(*(s32*)(actor + 0x254))) {
            if (*(s32*)(actor + 0x238) < 8) {
                *(s32*)(actor + 0x238) = *(s32*)(actor + 0x238) + 1;
                *(s32*)(actor + 0x234) = 0;
            } else {
                *(s32*)(actor + 0x230) = 4;
                *(s32*)(actor + 0x238) = 0;
                *(s32*)(actor + 0x234) = 0;
            }
        }
    }
}
#pragma opt_propagation reset
// Face the nearby player and run the dialogue that awards 300 to a randomly selected player.
void Twtg::updateRandomReward() {
    TwtgStateData* actor = (TwtgStateData*)this;
    TwtgBox bounds;
    JGeometry::TVec3f direction;
    f32 playerDistance;
    twtgUpdateDir((char*)actor, direction, playerDistance);
    bounds.min.x = actor->talkBounds.min.x;
    bounds.min.y = actor->talkBounds.min.y;
    bounds.max.x = actor->talkBounds.max.x;
    bounds.max.y = actor->talkBounds.max.y;
    bounds.min.x += actor->position.x;
    bounds.min.y += actor->position.y;
    bounds.max.x += actor->position.x;
    bounds.max.y += actor->position.y;
    s32 speaker;
    if (actor->messageOpen == 0) {
        switch (actor->dialogueStep) {
        case 0:
            Players_OfferInteractionInArea(&bounds, actor->room, actor->talkHandle, 0, 0);
            speaker = Talk_GetRequestingPlayer(actor->talkHandle);
            if (speaker >= 0 && fn_802300EC()) {
                void* talkHandle = actor->talkHandle;
                s32 actorRoom = actor->room;
                if (Msg_OpenMessage(speaker, TWTG_REWARD_GREETING, talkHandle, actorRoom, actor->position, 0x110)) {
                    actor->talkingPlayer = speaker;
                    actor->messageId = TWTG_REWARD_GREETING;
                    actor->messageOpen = 1;
                }
            }
            break;
        case 1:
            fn_8022FF8C(actor->talkingPlayer, &bounds, actor->room, actor->talkHandle, 1, 0);
            twtgAsk((char*)actor, TWTG_REWARD_PROMPT);
            break;
        case 2: {
            fn_8022FF8C(actor->talkingPlayer, &bounds, actor->room, actor->talkHandle, 1, 0);
            s32 playerCount = Game_CountActivePlayers(gGameContext);
            f32 roll = ((TwtgRandom*)(gGameContext + GAME_RNG_SEED))->get();
            s32 rewardPlayer = (s32)(roll * playerCount) & 3;
            fn_803894BC(actor->talkingPlayer, rewardPlayer + 1);
            if (twtgAsk((char*)actor, 0x4da)) {
                fn_8043D874(gHud, rewardPlayer, 300, 0);
            }
            break;
        }
        default:
            actor->actorState = 4;
            actor->dialogueStep = 5;
            actor->talkingPlayer = 0;
            actor->messageOpen = 0;
            break;
        }
    } else if (actor->messageOpen == 1) {
        fn_8022FF8C(actor->talkingPlayer, &bounds, actor->room, actor->talkHandle, 1, 0);
        if (Talk_PollMessageDone(actor->talkingPlayer)) {
            if (actor->dialogueStep < 2) {
                (actor->dialogueStep)++;
                actor->messageOpen = 0;
            } else {
                actor->actorState = 4;
                actor->dialogueStep = 0;
                actor->messageOpen = 0;
            }
        }
    }
}

extern "C" s32 fn_80235ACC(s32 i);
extern "C" void fn_8038938C(s32 slot, s32 v);
extern "C" void fn_80389254(s32 slot, s32 v);

// Face the nearby player and run the score dialogue for each participating slot.
void Twtg::updateScoreDialogue() {
    TwtgStateData* actor = (TwtgStateData*)this;
    TwtgBox worldBounds;
    JGeometry::TVec3f direction;
    f32 playerDistance;
    if (actor->facingTimer <= 0) {
        actor->facingTimer = 20;
        s32 actorRoom;
        s32 playerRoom;
        if (actor->talkingPlayer < 0 || (actorRoom = actor->room, (playerRoom = GetPlayerRoom(actor->talkingPlayer), playerRoom != actorRoom))) {
            Actor_GetNearestPlayerDir(actor, &direction, &playerDistance, 0);
        } else {
            Actor_GetNearestPlayerDir(actor, &direction, &playerDistance, actor->talkingPlayer + 1);
        }
        if (playerDistance < sTwtgFacingRange) {
            f32 radians = JMAAtan2Radian(-direction.x, -direction.y);
            radians *= sTwtgAngleUnitsPerRadian;
            u16 angle = (s32)radians;
            if (angle < 0x2000 || angle >= 0xe000) {
                actor->facing = 3;
            } else if (angle >= 0x2000 && angle < 0x6000) {
                actor->facing = 1;
            } else if (angle >= 0x6000 && angle <= 0xa000) {
                actor->facing = 2;
            } else {
                actor->facing = 0;
            }
        } else {
            actor->facing = 2;
        }
    } else {
        (actor->facingTimer)--;
    }
    worldBounds.min.x = actor->talkBounds.min.x;
    worldBounds.min.y = actor->talkBounds.min.y;
    worldBounds.max.x = actor->talkBounds.max.x;
    worldBounds.max.y = actor->talkBounds.max.y;
    worldBounds.min.x += actor->position.x;
    worldBounds.min.y += actor->position.y;
    worldBounds.max.x += actor->position.x;
    worldBounds.max.y += actor->position.y;
    s32 playerSlot;
    if (actor->messageOpen == 0) {
        switch (actor->dialogueStep) {
        case 0: {
            Players_OfferInteractionInArea(&worldBounds, actor->room, actor->talkHandle, 0, 0);
            playerSlot = Talk_GetRequestingPlayer(actor->talkHandle);
            if (playerSlot >= 0 && fn_802300EC()) {
                void* talkHandle = actor->talkHandle;
                s32 actorRoom = actor->room;
                if (Msg_OpenMessage(playerSlot, 0x481, talkHandle, actorRoom, actor->position, 0x110)) {
                    actor->talkingPlayer = playerSlot;
                    actor->messageId = 0x481;
                    actor->messageOpen = 1;
                }
            }
            break;
        }
        case 1:
        case 2:
        case 3:
        case 4: {
            fn_8022FF8C(actor->talkingPlayer, &worldBounds, actor->room, actor->talkHandle, 1, 0);
            s32 score = fn_80235ACC(actor->dialogueStep - 1);
            fn_8038938C(actor->talkingPlayer, score);
            if (score != 0) {
                if (*(s32*)((char*)actor + 0x23c) == 3) {
                    fn_80389254(actor->talkingPlayer, score * 5);
                } else if (*(s32*)((char*)actor + 0x23c) == 6) {
                    fn_80389254(actor->talkingPlayer, score * 10);
                } else {
                    fn_80389254(actor->talkingPlayer, score * 20);
                }
                twtgAsk((char*)actor, actor->dialogueStep + 0x481);
            } else {
                twtgAsk((char*)actor, actor->dialogueStep + 0x486);
            }
            break;
        }
        default:
            actor->actorState = 4;
            actor->dialogueStep = 5;
            actor->talkingPlayer = 0;
            actor->messageOpen = 0;
            break;
        }
    } else if (actor->messageOpen == 1) {
        fn_8022FF8C(actor->talkingPlayer, &worldBounds, actor->room, actor->talkHandle, 1, 0);
        if (Talk_PollMessageDone(actor->talkingPlayer)) {
            if (actor->dialogueStep >= 1 && actor->dialogueStep <= 4) {
                s32 score = fn_80235ACC(actor->dialogueStep - 1);
                if (score != 0) {
                    if (*(s32*)((char*)actor + 0x23c) == 3) {
                        fn_8043D874(gHud, actor->dialogueStep - 1, score * 5, 0);
                    } else if (*(s32*)((char*)actor + 0x23c) == 6) {
                        fn_8043D874(gHud, actor->dialogueStep - 1, score * 10, 0);
                    } else {
                        fn_8043D874(gHud, actor->dialogueStep - 1, score * 20, 0);
                    }
                }
            }
            if (actor->dialogueStep >= Game_CountActivePlayers(gGameContext)) {
                actor->dialogueStep = 4;
            }
            if (actor->dialogueStep < 4) {
                (actor->dialogueStep)++;
                actor->messageOpen = 0;
            } else {
                actor->actorState = 4;
                actor->dialogueStep = 0;
                actor->messageOpen = 0;
            }
        }
    }
}

#pragma opt_propagation off
// Turns TWTG toward a nearby player and runs the dialogue that awards eligible players 300 Force Gems.
void Twtg::updateEligibleRewards() {
    TwtgStateData* actor = (TwtgStateData*)this;
    TwtgBox worldBounds;
    JGeometry::TVec3f direction;
    f32 playerDistance;
    s32 activePlayerCount;
    s32 slot;
    s32 stepOrMessage;

    if (actor->facingTimer <= 0) {
        actor->facingTimer = 20;
    
        s32 playerRoom;
        if (actor->talkingPlayer < 0 || (slot = actor->room, playerRoom = GetPlayerRoom(actor->talkingPlayer), playerRoom != slot)) {
            Actor_GetNearestPlayerDir(actor, &direction, &playerDistance, 0);
        } else {
            Actor_GetNearestPlayerDir(actor, &direction, &playerDistance, actor->talkingPlayer + 1);
        }
        if (playerDistance < sTwtgFacingRange) {
            f32 x = -direction.x;
            f32 y = -direction.y;
            f32 radians = JMAAtan2Radian(x, y);
            radians *= sTwtgAngleUnitsPerRadian;
            u16 angle = (s32)radians;
            if (angle < 0x2000 || angle >= 0xe000) {
                actor->facing = 3;
            } else if (angle >= 0x2000 && angle < 0x6000) {
                actor->facing = 1;
            } else if (angle >= 0x6000 && angle <= 0xa000) {
                actor->facing = 2;
            } else {
                actor->facing = 0;
            }
        } else {
            actor->facing = 2;
        }
    } else {
        (actor->facingTimer)--;
    }

    worldBounds.min.x = actor->talkBounds.min.x;
    worldBounds.min.y = actor->talkBounds.min.y;
    worldBounds.max.x = actor->talkBounds.max.x;
    worldBounds.max.y = actor->talkBounds.max.y;
    worldBounds.min.x += actor->position.x;
    worldBounds.min.y += actor->position.y;
    worldBounds.max.x += actor->position.x;
    worldBounds.max.y += actor->position.y;
    if (actor->messageOpen == 0) {
        activePlayerCount = Game_CountActivePlayers(gGameContext);
        switch (actor->dialogueStep) {
        case 0:
            Players_OfferInteractionInArea(&worldBounds, actor->room, actor->talkHandle, 0, 0);
            slot = Talk_GetRequestingPlayer(actor->talkHandle);
            if (slot >= 0 && fn_802300EC()) {
                void* talkHandle = actor->talkHandle;
                s32 actorRoom = actor->room;
                if (Msg_OpenMessage(slot, TWTG_REWARD_GREETING, talkHandle, actorRoom, actor->position, 0x110)) {
                    actor->talkingPlayer = slot;
                    actor->messageId = TWTG_REWARD_GREETING;
                    actor->messageOpen = 1;
                }
            }
            break;
        case 1:
            fn_8022FF8C(actor->talkingPlayer, &worldBounds, actor->room, actor->talkHandle, 1, 0);
            twtgAsk((char*)actor, TWTG_REWARD_PROMPT);
            break;
        case 2:
            fn_8022FF8C(actor->talkingPlayer, &worldBounds, actor->room, actor->talkHandle, 1, 0);
            twtgAsk((char*)actor, TWTG_REWARD_CHECK_PLAYERS);
            for (slot = 0; slot < activePlayerCount; slot++) {
                if (twtgPlayerFlag(slot)) {
                    break;
                }
            }
            if (slot >= activePlayerCount) {
                actor->dialogueStep = 7;
            }
            break;
        case 3:
        case 4:
        case 5:
        case 6:
            fn_8022FF8C(actor->talkingPlayer, &worldBounds, actor->room, actor->talkHandle, 1, 0);
            while ((stepOrMessage = actor->dialogueStep) < 7) {
                slot = stepOrMessage - 3;
                if (twtgPlayerFlag(slot)) {
                    break;
                }
                (actor->dialogueStep)++;
            }
            if (actor->dialogueStep < activePlayerCount + 3) {
                stepOrMessage = actor->dialogueStep + (TWTG_REWARD_FIRST_PLAYER - 3);
                if (fn_8038470C(actor->talkingPlayer, stepOrMessage)) {
                    actor->messageId = stepOrMessage;
                    actor->messageOpen = 1;
                }
                break;
            }
        case 7:
            fn_8022FF8C(actor->talkingPlayer, &worldBounds, actor->room, actor->talkHandle, 1, 0);
            if (twtgAsk((char*)actor, TWTG_REWARD_CONFIRM)) {
                for (stepOrMessage = 0; stepOrMessage < 4; stepOrMessage++) {
                    if (twtgPlayerFlag(stepOrMessage)) {
                        fn_8043D874(gHud, stepOrMessage, 0x12c, 0);
                    }
                }
                actor->dialogueStep = 8;
            }
            break;
        case 8:
            fn_8022FF8C(actor->talkingPlayer, &worldBounds, actor->room, actor->talkHandle, 1, 0);
            twtgAsk((char*)actor, TWTG_REWARD_FAREWELL);
            break;
        default:
            actor->actorState = 4;
            actor->dialogueStep = 5;
            actor->talkingPlayer = 0;
            actor->messageOpen = 0;
            break;
        }
    } else if (actor->messageOpen == 1) {
        fn_8022FF8C(actor->talkingPlayer, &worldBounds, actor->room, actor->talkHandle, 1, 0);
        if (Talk_PollMessageDone(actor->talkingPlayer)) {
            if (actor->dialogueStep < 8) {
                actor->dialogueStep = actor->dialogueStep + 1;
                actor->messageOpen = 0;
            } else {
                actor->actorState = 4;
                actor->dialogueStep = 0;
                actor->messageOpen = 0;
            }
        }
    }
}
#pragma opt_propagation reset

void Twtg::updateFirstReward300() {
    TwtgStateData* actor = (TwtgStateData*)this;
    // Run the reward dialogue and grant 300 to the first eligible player.
    TwtgBox bounds;
    JGeometry::TVec3f direction;
    f32 playerDistance;
    twtgUpdateDir((char*)actor, direction, playerDistance);
    bounds.min.x = actor->talkBounds.min.x;
    bounds.min.y = actor->talkBounds.min.y;
    bounds.max.x = actor->talkBounds.max.x;
    bounds.max.y = actor->talkBounds.max.y;
    bounds.min.x += actor->position.x;
    bounds.min.y += actor->position.y;
    bounds.max.x += actor->position.x;
    bounds.max.y += actor->position.y;
    s32 speaker;
    if (actor->messageOpen == 0) {
        s32 playerCount = Game_CountActivePlayers(gGameContext);
        switch (actor->dialogueStep) {
        case 0:
            Players_OfferInteractionInArea(&bounds, actor->room, actor->talkHandle, 0, 0);
            speaker = Talk_GetRequestingPlayer(actor->talkHandle);
            if (speaker >= 0 && fn_802300EC()) {
                void* talkHandle = actor->talkHandle;
                s32 actorRoom = actor->room;
                if (Msg_OpenMessage(speaker, TWTG_REWARD_GREETING, talkHandle, actorRoom, actor->position, 0x110)) {
                    actor->talkingPlayer = speaker;
                    actor->messageId = TWTG_REWARD_GREETING;
                    actor->messageOpen = 1;
                }
            }
            break;
        case 1:
            fn_8022FF8C(actor->talkingPlayer, &bounds, actor->room, actor->talkHandle, 1, 0);
            twtgAsk((char*)actor, TWTG_REWARD_PROMPT);
            break;
        case 2: {
            fn_8022FF8C(actor->talkingPlayer, &bounds, actor->room, actor->talkHandle, 1, 0);
            s32 rewardPlayer;
            for (rewardPlayer = 0; rewardPlayer < playerCount; rewardPlayer++) {
                if (twtgPlayerFlag(rewardPlayer)) {
                    break;
                }
            }
            rewardPlayer &= 3;
            fn_803894BC(actor->talkingPlayer, rewardPlayer + 1);
            if (twtgAsk((char*)actor, 0x4d2)) {
                fn_8043D874(gHud, rewardPlayer, 300, 0);
            }
            break;
        }
        default:
            actor->actorState = 4;
            actor->dialogueStep = 5;
            actor->talkingPlayer = 0;
            actor->messageOpen = 0;
            break;
        }
    } else if (actor->messageOpen == 1) {
        fn_8022FF8C(actor->talkingPlayer, &bounds, actor->room, actor->talkHandle, 1, 0);
        if (Talk_PollMessageDone(actor->talkingPlayer)) {
            if (actor->dialogueStep < 2) {
                (actor->dialogueStep)++;
                actor->messageOpen = 0;
            } else {
                actor->actorState = 4;
                actor->dialogueStep = 0;
                actor->messageOpen = 0;
            }
        }
    }
}

// Face the nearby player and run the dialogue that awards 500 to the first eligible player.
void Twtg::updateFirstReward500() {
    TwtgStateData* actor = (TwtgStateData*)this;
    TwtgBox bounds;
    JGeometry::TVec3f direction;
    f32 playerDistance;
    if (actor->facingTimer <= 0) {
        actor->facingTimer = 20;
        s32 room;
        s32 playerRoom;
        if (actor->talkingPlayer < 0 || (room = actor->room, playerRoom = GetPlayerRoom(actor->talkingPlayer), playerRoom != room)) {
            Actor_GetNearestPlayerDir((char*)actor, &direction, &playerDistance, 0);
        } else {
            Actor_GetNearestPlayerDir((char*)actor, &direction, &playerDistance, actor->talkingPlayer + 1);
        }
        if (playerDistance < sTwtgFacingRange) {
            f32 radians = JMAAtan2Radian(-direction.x, -direction.y);
            radians *= sTwtgAngleUnitsPerRadian;
            u16 angle = (s32)radians;
            if (angle < 0x2000 || angle >= 0xe000) {
                actor->facing = 3;
            } else if (angle >= 0x2000 && angle < 0x6000) {
                actor->facing = 1;
            } else if (angle >= 0x6000 && angle <= 0xa000) {
                actor->facing = 2;
            } else {
                actor->facing = 0;
            }
        } else {
            actor->facing = 2;
        }
    } else {
        (actor->facingTimer)--;
    }
    bounds.min.x = actor->talkBounds.min.x;
    bounds.min.y = actor->talkBounds.min.y;
    bounds.max.x = actor->talkBounds.max.x;
    bounds.max.y = actor->talkBounds.max.y;
    bounds.min.x += actor->position.x;
    bounds.min.y += actor->position.y;
    bounds.max.x += actor->position.x;
    bounds.max.y += actor->position.y;
    s32 speaker;
    if (actor->messageOpen == 0) {
        s32 playerCount = Game_CountActivePlayers(gGameContext);
        switch (actor->dialogueStep) {
        case 0:
            Players_OfferInteractionInArea(&bounds, actor->room, actor->talkHandle, 0, 0);
            speaker = Talk_GetRequestingPlayer(actor->talkHandle);
            if (speaker >= 0 && fn_802300EC()) {
                void* talkHandle = actor->talkHandle;
                s32 actorRoom = actor->room;
                if (Msg_OpenMessage(speaker, TWTG_REWARD_GREETING, talkHandle, actorRoom, actor->position, 0x110)) {
                    actor->talkingPlayer = speaker;
                    actor->messageId = TWTG_REWARD_GREETING;
                    actor->messageOpen = 1;
                }
            }
            break;
        case 1:
            fn_8022FF8C(actor->talkingPlayer, &bounds, actor->room, actor->talkHandle, 1, 0);
            twtgAsk((char*)actor, TWTG_REWARD_PROMPT);
            break;
        case 2: {
            fn_8022FF8C(actor->talkingPlayer, &bounds, actor->room, actor->talkHandle, 1, 0);
            s32 rewardPlayer;
            for (rewardPlayer = 0; rewardPlayer < playerCount; rewardPlayer++) {
                if (twtgPlayerFlag(rewardPlayer)) {
                    break;
                }
            }
            if (rewardPlayer < playerCount) {
                actor->messageId = TWTG_REWARD_ELIGIBLE_PLAYER;
                fn_803894BC(actor->talkingPlayer, rewardPlayer + 1);
            } else {
                actor->messageId = TWTG_REWARD_NO_ELIGIBLE_PLAYER;
            }
            if (twtgAsk((char*)actor, actor->messageId) && (u32)actor->messageId == TWTG_REWARD_ELIGIBLE_PLAYER) {
                fn_8043D874(gHud, rewardPlayer, 500, 0);
            }
            break;
        }
        default:
            actor->actorState = 4;
            actor->dialogueStep = 5;
            actor->talkingPlayer = 0;
            actor->messageOpen = 0;
            break;
        }
    } else if (actor->messageOpen == 1) {
        fn_8022FF8C(actor->talkingPlayer, &bounds, actor->room, actor->talkHandle, 1, 0);
        if (Talk_PollMessageDone(actor->talkingPlayer)) {
            if (actor->dialogueStep < 2) {
                (actor->dialogueStep)++;
                actor->messageOpen = 0;
            } else {
                actor->actorState = 4;
                actor->dialogueStep = 0;
                actor->messageOpen = 0;
            }
        }
    }
}

extern "C" s32 Players_GetForceGems(s32 i);
extern "C" void fn_80458F04(void* mgr, u32 id);
extern "C" void fn_8038911C(s32 slot, s32 v);
extern "C" void fn_803B8C74(u8 v);
extern void* gSoundMgr;

struct TwtgOrd { u8 pad[0x244]; s32 order[4]; };

// Number of active players whose score beats player id's.
static inline s32 twtgCountAhead(s32 id) {
    s32 score = Players_GetForceGems(id);
    s32 rank = 0;
    for (s32 i = 0; i < 4; i++) {
        if (i != id && (*(u8*)(gGameContext + 0x82) & (u8)(1 << i)) && score < Players_GetForceGems(i)) {
            rank++;
        }
    }
    return rank;
}

// Sorts the player order by score, highest first.
static inline void twtgSortOrder(TwtgOrd* actor) {
    for (s32 k = Game_CountActivePlayers(gGameContext) - 1; k > 0; k--) {
        for (s32 j = 0; j < k; j++) {
            s32 next = Players_GetForceGems(actor->order[j + 1]);
            if (Players_GetForceGems(actor->order[j]) < next) {
                s32 t = actor->order[j];
                actor->order[j] = actor->order[j + 1];
                actor->order[j + 1] = t;
            }
        }
    }
}

// Adds one to the saved counter, which stops at 99.
static inline void twtgIncCount(u8* save) {
    if (save[SHARED_FLAG_OFFSET(0x24f)] < 99) {
        save[SHARED_FLAG_OFFSET(0x24f)]++;
    } else {
        save[SHARED_FLAG_OFFSET(0x24f)] = 99;
    }
}

#pragma optimization_level 4
// Present the player rankings and combined score, then award one reward per 999 points.
void Twtg::updateRankings() {
    TwtgOrd* actor = (TwtgOrd*)this;
    char* actorBytes = (char*)actor;
    TwtgStateData* dialogue = (TwtgStateData*)actor;
    TwtgBox worldTalkBounds;
    worldTalkBounds.min.x = dialogue->talkBounds.min.x;
    worldTalkBounds.min.y = dialogue->talkBounds.min.y;
    worldTalkBounds.max.x = dialogue->talkBounds.max.x;
    worldTalkBounds.max.y = dialogue->talkBounds.max.y;
    worldTalkBounds.min.x += dialogue->position.x;
    worldTalkBounds.min.y += dialogue->position.y;
    worldTalkBounds.max.x += dialogue->position.x;
    worldTalkBounds.max.y += dialogue->position.y;
    fn_8022FF8C(*(s32*)(actorBytes + 0x254), &worldTalkBounds, dialogue->room, dialogue->talkHandle, 1, 0);
    if (dialogue->messageOpen == 0) {
        switch (dialogue->dialogueStep) {
        case 0:
            if (twtgAsk(actorBytes, 0x486)) {
                twtgSortOrder(actor);
            }
            break;
        case 1:
        case 2:
        case 3:
        case 4: {
            s32 playersAhead = twtgCountAhead(actor->order[4 - dialogue->dialogueStep]);
            fn_803894BC(*(s32*)(actorBytes + 0x254), playersAhead + 1);
            fn_8038938C(*(s32*)(actorBytes + 0x254), Players_GetForceGems(actor->order[4 - dialogue->dialogueStep]));
            if (playersAhead != 0) {
                twtgAsk(actorBytes, actor->order[4 - dialogue->dialogueStep] + 0x48b);
            } else if (twtgAsk(actorBytes, actor->order[4 - dialogue->dialogueStep] + 0x48f)) {
                fn_80458F04(gSoundMgr, 0x1000027);
            }
            break;
        }
        case 5:
        default: {
            s32 playerCount = Game_CountActivePlayers(gGameContext);
            s32 totalScore = 0;
            for (s32 index = 0; index < playerCount; index++) {
                totalScore += Players_GetForceGems(index);
            }
            fn_80389254(*(s32*)(actorBytes + 0x254), totalScore);
            s32 rewardCount = totalScore / 999;
            if (rewardCount != 0) {
                for (s32 index = 0; index < rewardCount; index++) {
                    twtgIncCount(gGameSharedState);
                }
                fn_8038911C(*(s32*)(actorBytes + 0x254), rewardCount);
                twtgAsk(actorBytes, 0x493);
            } else {
                twtgAsk(actorBytes, 0x495);
            }
            break;
        }
        }
    } else if (dialogue->messageOpen == 1) {
        fn_8022FF8C(*(s32*)(actorBytes + 0x254), &worldTalkBounds, dialogue->room, dialogue->talkHandle, 1, 0);
        if (Talk_PollMessageDone(*(s32*)(actorBytes + 0x254))) {
            if (dialogue->dialogueStep < 5) {
                if (dialogue->dialogueStep == 0) {
                    dialogue->dialogueStep = 5 - Game_CountActivePlayers(gGameContext);
                } else {
                    (dialogue->dialogueStep)++;
                }
                dialogue->messageOpen = 0;
            } else {
                Talk_TryEndInteraction(*(s32*)(actorBytes + 0x254), dialogue->talkHandle);
                fn_803B8C74(gGameSharedState[SHARED_FLAG_OFFSET(0x24f)]);
                fn_8013665C(gGameContext, 10, 2);
                dialogue->messageOpen = 2;
            }
        }
    }
}

void Twtg::updateIdle() {}

// Face a nearby player and change stages when the conversation ends.
void Twtg::updateStageChangeTalk() {
    TwtgStateData* actor = (TwtgStateData*)this;
    TwtgBox worldBounds;
    JGeometry::TVec3f direction;
    f32 distance;
    twtgUpdateDir((char*)actor, direction, distance);
    worldBounds.min.x = actor->talkBounds.min.x;
    worldBounds.min.y = actor->talkBounds.min.y;
    worldBounds.max.x = actor->talkBounds.max.x;
    worldBounds.max.y = actor->talkBounds.max.y;
    worldBounds.min.x += actor->position.x;
    worldBounds.min.y += actor->position.y;
    worldBounds.max.x += actor->position.x;
    worldBounds.max.y += actor->position.y;
    s32 speaker;
    if (actor->messageOpen == 0) {
        Players_OfferInteractionInArea(&worldBounds, actor->room, actor->talkHandle, 0, 0);
        speaker = Talk_GetRequestingPlayer(actor->talkHandle);
        if (speaker >= 0 && fn_802300EC()) {
            void* talkHandle = actor->talkHandle;
            s32 roomId = actor->room;
            if (Msg_OpenMessage(speaker, TWTG_STAGE_CHANGE_MESSAGE, talkHandle, roomId, actor->position, 0x110)) {
                actor->talkingPlayer = speaker;
                actor->messageId = TWTG_STAGE_CHANGE_MESSAGE;
                actor->messageOpen = 1;
            }
        }
    } else {
        fn_8022FF8C(actor->talkingPlayer, &worldBounds, actor->room, actor->talkHandle, 1, 0);
        if (Talk_IsFinished(actor->talkingPlayer, actor->talkHandle)) {
            fn_8013665C(gGameContext, 10, 2);
            actor->messageOpen = 2;
        }
    }
}

static inline u8 twtgStartCapture(char* p, s32 slot, s32 msg, s32 flags) {
    void* room = *(void**)(p + 0x198);
    s32 player = *(s32*)(p + 4);
    if (Msg_OpenMessage(slot, msg, room, player, *(JGeometry::TVec3f*)(p + 0xc), flags)) {
        *(s32*)(p + 0x254) = slot;
        *(s32*)(p + 0x268) = msg;
        *(s32*)(p + 0x234) = 1;
        return 1;
    }
    return 0;
}
void Twtg::updateCapture() {
    char* p = (char*)this;
    TwtgBox b;
    JGeometry::TVec3f tmp;
    JGeometry::TVec3f v;
    f32 dist;
    if (*(s32*)(p + 0x274) <= 0) {
        *(s32*)(p + 0x274) = 20;
        s32 room;
        s32 owner;
        if (*(s32*)(p + 0x254) < 0 || (room = *(s32*)(p + 0x4), owner = GetPlayerRoom(*(s32*)(p + 0x254)), owner != room)) {
            Actor_GetNearestPlayerDir(p, &v, &dist, 0);
        } else {
            Actor_GetNearestPlayerDir(p, &v, &dist, *(s32*)(p + 0x254) + 1);
        }
        if (dist < sTwtgFacingRange) {
            f32 ang = JMAAtan2Radian(-v.x, -v.y);
            ang *= sTwtgAngleUnitsPerRadian;
            u16 a = (s32)ang;
            if (a < 0x2000 || a >= 0xe000) {
                *(s32*)(p + 0x270) = 3;
            } else if (a >= 0x2000 && a < 0x6000) {
                *(s32*)(p + 0x270) = 1;
            } else if (a >= 0x6000 && a <= 0xa000) {
                *(s32*)(p + 0x270) = 2;
            } else {
                *(s32*)(p + 0x270) = 0;
            }
        } else {
            *(s32*)(p + 0x270) = 2;
        }
    } else {
        (*(s32*)(p + 0x274))--;
    }
    if (*(s32*)(p + 0x234) == 0) {
        s32 slot;
        s32 found = -1;
        s32 i;
        b.min.x = *(f32*)(p + 0x258);
        b.min.y = *(f32*)(p + 0x25c);
        b.max.x = *(f32*)(p + 0x260);
        b.max.y = *(f32*)(p + 0x264);
        b.min.x += *(f32*)(p + 0xc);
        b.min.y += *(f32*)(p + 0x10);
        b.max.x += *(f32*)(p + 0xc);
        b.max.y += *(f32*)(p + 0x10);
        for (i = 0; i < 4; i++) {
            if (Player_IsBeingCarried(i) == 0 && fn_8022F478(i) == 0 && ((u8 (*)(s32))fn_802300EC)(i) != 0 && Player_GetFacingByIndex(i) == 2) {
                JGeometry::TVec3f* pt = GetPlayerPosition(i);
                f32 py;
                f32 px = pt->x;
                u8 ok = 0;
                if (px >= b.min.x && (py = pt->y) >= b.min.y && px < b.max.x && py < b.max.y) {
                    ok = 1;
                }
                if (ok) {
                    found = i;
                    break;
                }
            }
        }
        if (found >= 0) {
            fn_8022FF8C(found, &b, *(s32*)(p + 4), *(void**)(p + 0x198), 0, 0);
            if (!twtgStartCapture(p, found, 0x47e, 0x110)) {
                return;
            }
            tmp = *GetPlayerPosition(found);
            tmp.y = b.min.y - 1.0f;
            fn_80230BF4(found, 3);
            SetPlayerPoseAtPosition(found, &tmp, 0x3e, 0xff, -0x80, -0x80, 1);
            Actor_PlaySound(p, 0x50057, 0);
        } else {
            b.min.x = *(f32*)(p + 0x60);
            b.min.y = *(f32*)(p + 0x64);
            b.max.x = *(f32*)(p + 0x68);
            b.max.y = *(f32*)(p + 0x6c);
            b.min.x += *(f32*)(p + 0xc);
            b.min.y += *(f32*)(p + 0x10);
            b.max.x += *(f32*)(p + 0xc);
            b.max.y += *(f32*)(p + 0x10);
            Players_OfferInteractionInArea(&b, *(s32*)(p + 4), *(void**)(p + 0x198), 1, 0);
            slot = Talk_GetRequestingPlayer(*(void**)(p + 0x198));
            if (slot >= 0) {
                if (((u8 (*)(s32))fn_802300EC)(slot)) {
                    if (*(u8*)((char*)gGameContext + 0x7e) != 0) {
                        twtgStartCapture(p, slot, 0x47c, 0x120);
                    } else {
                        twtgStartCapture(p, slot, 0x47d, 0x10);
                    }
                }
            }
        }
    } else if (*(s32*)(p + 0x234) == 1) {
        switch (*(s32*)(p + 0x268)) {
        case 0x47d:
            b.min.x = *(f32*)(p + 0x60);
            b.min.y = *(f32*)(p + 0x64);
            b.max.x = *(f32*)(p + 0x68);
            b.max.y = *(f32*)(p + 0x6c);
            b.min.x += *(f32*)(p + 0xc);
            b.min.y += *(f32*)(p + 0x10);
            b.max.x += *(f32*)(p + 0xc);
            b.max.y += *(f32*)(p + 0x10);
            fn_8022FF8C(*(s32*)(p + 0x254), &b, *(s32*)(p + 4), *(void**)(p + 0x198), 1, 0);
            if (Talk_IsFinished(*(s32*)(p + 0x254), *(void**)(p + 0x198))) {
                *(s32*)(p + 0x254) = -1;
                *(s32*)(p + 0x234) = 0;
            }
            break;
        case 0x47e:
            b.min.x = *(f32*)(p + 0x258);
            b.min.y = *(f32*)(p + 0x25c);
            b.max.x = *(f32*)(p + 0x260);
            b.max.y = *(f32*)(p + 0x264);
            b.min.x += *(f32*)(p + 0xc);
            b.min.y += *(f32*)(p + 0x10);
            b.max.x += *(f32*)(p + 0xc);
            b.max.y += *(f32*)(p + 0x10);
            PlayerMgr_OfferInteraction(*(s32*)(p + 0x254), *(s32*)(p + 4), *(void**)(p + 0x198), 1, 0);
            if (Talk_PollMessageDone(*(s32*)(p + 0x254))) {
                if (fn_8037EFB4(*(s32*)(p + 0x254)) == 0) {
                    Talk_TryEndInteraction(*(s32*)(p + 0x254), *(void**)(p + 0x198));
                    if (*(u8*)((char*)gGameContext + 0x7e) != 0 && *(u8*)((char*)gGameSharedState + SHARED_FLAG_OFFSET(0x24e)) != 0) {
                        lbl_8053ABF8 = 1;
                        *(u8*)((char*)gGameSharedState + SHARED_FLAG_OFFSET(0x24e)) = 0;
                        fn_8013670C(gGameContext, 0xc);
                        *(s32*)(p + 0x234) = 2;
                    } else {
                        lbl_8053ABF8 = 1;
                        fn_8013670C(gGameContext, 6);
                        *(s32*)(p + 0x234) = 2;
                    }
                } else if (fn_8038470C(*(s32*)(p + 0x254), 0x47f)) {
                    *(s32*)(p + 0x268) = 0x47f;
                }
            }
            break;
        case 0x47f:
            b.min.x = *(f32*)(p + 0x258);
            b.min.y = *(f32*)(p + 0x25c);
            b.max.x = *(f32*)(p + 0x260);
            b.max.y = *(f32*)(p + 0x264);
            b.min.x += *(f32*)(p + 0xc);
            b.min.y += *(f32*)(p + 0x10);
            b.max.x += *(f32*)(p + 0xc);
            b.max.y += *(f32*)(p + 0x10);
            PlayerMgr_OfferInteraction(*(s32*)(p + 0x254), *(s32*)(p + 4), *(void**)(p + 0x198), 1, 0);
            if (Talk_IsFinished(*(s32*)(p + 0x254), *(void**)(p + 0x198))) {
                *(s32*)(p + 0x254) = -1;
                *(s32*)(p + 0x234) = 0;
            }
            break;
        case 0x47c:
        default:
            b.min.x = *(f32*)(p + 0x60);
            b.min.y = *(f32*)(p + 0x64);
            b.max.x = *(f32*)(p + 0x68);
            b.max.y = *(f32*)(p + 0x6c);
            b.min.x += *(f32*)(p + 0xc);
            b.min.y += *(f32*)(p + 0x10);
            b.max.x += *(f32*)(p + 0xc);
            b.max.y += *(f32*)(p + 0x10);
            fn_8022FF8C(*(s32*)(p + 0x254), &b, *(s32*)(p + 4), *(void**)(p + 0x198), 1, 0);
            if (Talk_IsFinished(*(s32*)(p + 0x254), *(void**)(p + 0x198))) {
                *(s32*)(p + 0x254) = -1;
                *(s32*)(p + 0x234) = 0;
            }
            break;
        }
    }
}

// fn_8031662C - TWTG: draw(). Picks the frame from the animated effect
// record while it runs (playing its sound on mode changes), else from the
// idle table, then draws the model and its effect.
extern "C" void fn_8031662C(char* p) {
    s32 frame;
    if (*(s32*)(p + 0x230) == 3) {
        return;
    }
    if (*(s32*)(p + 0x234) == 1 && *(s32*)(p + 0x254) >= 0) {
        s32 snd = fn_80316E74(*(AnimEffectRec**)(p + 0x278), *(s32*)(p + 0x254));
        if (fn_80316E34(*(AnimEffectRec**)(p + 0x278)) >= 0) {
            frame = fn_80316E34(*(AnimEffectRec**)(p + 0x278));
            if ((u32)snd != 0xFFFFFFFF) {
                Actor_PlaySound(p, snd, 0);
            }
        } else {
            frame = sTwtgIdleFrames[*(s32*)(p + 0x270)];
        }
    } else {
        frame = sTwtgIdleFrames[*(s32*)(p + 0x270)];
    }
    Actor_DrawSprite(p, sTwtgSprite, frame + 0xc0, 0, 7, 1.0f, 1.0f);
    Actor_SyncSpriteToGba(*(u32*)(p + 0x198), *(u32*)(p + 0x4), p + 0xc, frame + 0xc0, 0, 2, -1, 0, 0, 0);
}

// fn_80316754 - TWTG: update(). Refreshes the collision box and runs the
// state handler from the member-function table lbl_804AACDC.
void Twtg::update() {
    char* p = (char*)this;
    TwtgBox box;
    box.min.x = *(f32*)(p + 0x60);
    box.min.y = *(f32*)(p + 0x64);
    box.max.x = *(f32*)(p + 0x68);
    box.max.y = *(f32*)(p + 0x6c);
    box.min.x += *(f32*)(p + 0xc);
    box.min.y += *(f32*)(p + 0x10);
    box.max.x += *(f32*)(p + 0xc);
    box.max.y += *(f32*)(p + 0x10);
    Players_RegisterArea(&box, *(u32*)(p + 0x4), *(u32*)(p + 0x198));
    (this->*lbl_804AACDC[*(s32*)(p + 0x230)])();
}

// fn_803167F4 - TWTG: setParams().
extern u8 gSaveSlots[];
extern "C" void fn_802D7844(void* rec, s32 a, s32 b);

extern "C" void fn_803167F4(char* p) {
    *(u32*)(p + 0x230) = *(u32*)(p + 0x90) & 3;
    *(s32*)(p + 0x234) = 0;
    *(s32*)(p + 0x240) = 0;
    *(u32*)(p + 0x23c) = (*(u32*)(p + 0x90) >> 4) & 7;
    if (*(s32*)(p + 0x230) == 0) {
        *(f32*)(p + 0x60) = -8.0f;
        *(f32*)(p + 0x64) = -8.0f;
        *(f32*)(p + 0x68) = 8.0f;
        *(f32*)(p + 0x6c) = 8.0f;
        *(f32*)(p + 0x258) = -24.0f;
        *(f32*)(p + 0x25c) = 128.0f;
        *(f32*)(p + 0x260) = 24.0f;
        *(f32*)(p + 0x264) = 160.0f;
        for (s32 i = 0; i < 4; i++) {
            fn_802D7844(GetAreaManager(), 0, i);
        }
    } else if (*(s32*)(p + 0x230) == 3) {
        *(f32*)(p + 0x60) = 0.0f;
        *(f32*)(p + 0x64) = 0.0f;
        *(f32*)(p + 0x68) = 16.0f;
        *(f32*)(p + 0x6c) = 16.0f;
        *(f32*)(p + 0x258) = 0.0f;
        *(f32*)(p + 0x25c) = 0.0f;
        *(f32*)(p + 0x260) = 16.0f;
        *(f32*)(p + 0x264) = 16.0f;
    } else {
        *(s32*)(p + 0x230) = sTwtgStates[*(s32*)(p + 0x23c)];
        *(f32*)(p + 0x60) = -8.0f;
        *(f32*)(p + 0x64) = -8.0f;
        *(f32*)(p + 0x68) = 8.0f;
        *(f32*)(p + 0x6c) = 8.0f;
        *(f32*)(p + 0x258) = -24.0f;
        *(f32*)(p + 0x25c) = -24.0f;
        *(f32*)(p + 0x260) = 24.0f;
        *(f32*)(p + 0x264) = 24.0f;
    }
    s32 k = *(s32*)(p + 0x23c);
    u8* g = gSaveSlots + *(s32*)(gSaveSlots + 0x10) * 0xc8;
    u32 r = (u8)(1 << k) & g[0x7a];
    if ((-r | r) >> 31) {
        *(s32*)(p + 0x268) = sTwtgMessages[k];
    } else {
        *(s32*)(p + 0x268) = 0x473;
    }
    *(s32*)(p + 0x244) = 0;
    *(s32*)(p + 0x248) = 1;
    *(s32*)(p + 0x24c) = 2;
    *(s32*)(p + 0x250) = 3;
    *(s32*)(p + 0x254) = -1;
    *(s32*)(p + 0x238) = 0;
    *(u8*)(p + 0x26c) = 0;
    *(s32*)(p + 0x270) = 2;
    *(s32*)(p + 0x274) = 0;
    s32 room = *(s32*)(p + 0x4);
    JGeometry::TVec3<f32> pos(*(JGeometry::TVec3<f32>*)(p + 0xc));
    fn_80316E50(*(AnimEffectRec**)(p + 0x278), room, pos);
}

// fn_803169E0 - TWTG: destructor.
extern "C" void __dt__5ActorFv(void* this_, int how);
extern "C" void* fn_803169E0(char* p, s16 how) {
    if (p != 0) {
        *(void**)p = lbl_804AAD60;
        AnimEffectRec* r = *(AnimEffectRec**)(p + 0x278);
        if (r != 0) {
            delete r;
            *(AnimEffectRec**)(p + 0x278) = 0;
        }
        __dt__5ActorFv(p, 0);
        if (how > 0) {
            operator delete(p);
        }
    }
    return p;
}

Twtg::Twtg() : Actor() {
    *(void**)this = lbl_804AAD60;
    ResourceHandle* h = new ResourceHandle();
    *(ResourceHandle**)((char*)this + 0x278) = h;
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
