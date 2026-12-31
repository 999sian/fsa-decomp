// Game TU 801B4D0C-801B6634 (TLWP). Function bodies adapted from EverydaySimpleDev/FSA-Decomp (CC0).
// Only functions that re-verify byte-exact are included; the rest remain asm.
#include "types.h"
#include "Game/RegionalOffsets.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JGeometry/Box.h"
#include "JSystem/JMath/JMath.h"

extern "C" void* GetParticleSystem(void);
extern "C" void forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(void* a, void* b);
extern "C" void __dt__5ActorFv(void* this_, int how);
extern "C" void __dl__FPv(void* this_);
extern void* lbl_804A38D4[];

extern "C" void* fn_801B609C(void* this_, short how) {
    if (this_) {
        *(void**)this_ = lbl_804A38D4;
        char* p = (char*)this_;
        int i = 0;
        do {
            if (*(void**)(p + 0x294)) {
                void* base = GetParticleSystem();
                void* a = *(void**)((char*)base + 0xc);
                forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(a, *(void**)(p + 0x294));
                *(void**)(p + 0x294) = 0;
            }
            i++;
            p += 4;
        } while (i < 3);
        p = (char*)this_;
        int j = 0;
        do {
            if (*(void**)(p + 0x2a0)) {
                void* base = GetParticleSystem();
                void* a = *(void**)((char*)base + 0xc);
                forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(a, *(void**)(p + 0x2a0));
                *(void**)(p + 0x2a0) = 0;
            }
            j++;
            p += 4;
        } while (j < 0x14);
        __dt__5ActorFv(this_, 0);
        if (how > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

#include "Game/TlwpDrawParam.h"
struct TlwpSave { u8 pad[0x10]; s32 cur; u8 pad2[0x7a - 0x14]; u8 mask; };
extern TlwpSave gSaveSlots;
extern const char lbl_804690F8[];
extern const f32 lbl_8053EA10;
extern "C" void Actor_DrawSobSprite(void* this_, const char* name, s32 id, TlwpDrawParam* param, s32 a, s32 b, s32 c, f32 s0, f32 s1);
extern "C" void Actor_DrawSprite(void* this_, const char* name, s32 id, TlwpDrawParam* param, s32 a, f32 s0, f32 s1);
extern "C" void Tlwp_DrawRotatingSprite(char* p);
extern "C" void fn_801B56A0(char* p);
extern "C" void fn_801B5228(char* p);

extern "C" void fn_801B4D0C(char* p) {
    switch (*(s32*)(p + 0x250)) {
    case 0: {
        u8 m = 1 << *(s32*)(p + 0x254);
        if (((TlwpSave*)((u8*)&gSaveSlots + gSaveSlots.cur * 0xc8))->mask & m) {
            TlwpDrawParam param;
            *(s8*)&param.color = -1;
            Actor_DrawSprite(p, lbl_804690F8, 0x431, &param, -1, lbl_8053EA10, lbl_8053EA10);
            Actor_DrawSobSprite(p, lbl_804690F8, 0x431, &param, -1, 0, 0, lbl_8053EA10, lbl_8053EA10);
        }
        break;
    }
    case 1:
    case 2:
    case 3:
        Tlwp_DrawRotatingSprite(p);
        break;
    }
}

extern "C" void fn_801B5198(char* p) {
    switch (*(s32*)(p + 0x250)) {
    case 0:
        fn_801B56A0(p);
        break;
    case 1:
    case 2:
    case 3:
        fn_801B5228(p);
        break;
    }
    for (s32 i = 0; i < 3; i++) {
        if (*(s32*)(p + i * 4 + 0x234) > 0) {
            (*(s32*)(p + i * 4 + 0x234))--;
        }
    }
}

struct TlwpVec { f32 x, y, z; };
struct TlwpRect { f32 x0, y0, x1, y1; };
extern const f32 lbl_8053EA7C;
extern const f32 lbl_8053EA80;
extern const f32 lbl_8053EA84;
extern const f32 lbl_8053EA3C;
extern const f32 lbl_8053EA88;
extern const f32 lbl_8053EA8C;
extern const f32 lbl_8053EA90;
extern const f32 lbl_8053EA18;
extern const f32 lbl_8053EA58;
extern u8 lbl_8053ABF8;
extern s32 lbl_8053A118;
struct TlwpData {
    u16 ids[20];      // 0x00
    s32 unk_0x28[8];
    s32 unk_0x48[8];
    s32 unk_0x68[8];
    s32 model[3][4];  // 0x88
    s32 timer[3][4];  // 0xb8
    s32 kind[3];      // 0xe8
};
extern TlwpData gTlwpData;

static u16 sTlwpEmitterIds[20] = {
    0x51f, 0x520, 0x521, 0x522, 0x523, 0x524, 0x525, 0x526, 0x527, 0x528,
    0x529, 0x52a, 0x52b, 0x52c, 0x52d, 0x52e, 0x52f, 0x530, 0x531, 0x532,
};
static s32 sTlwpWarpStages[8] = { 0, 1, 2, 3, 4, 5, 6, 7 };
static s32 sTlwpWarpKinds[8] = { 2, 2, 2, 2, 2, 2, 2, 1 };
static s32 sTlwpMessages[8] = { 0x49c, 0x49d, 0x49e, 0x49f, 0x4a0, 0x4a1, 0x4a2, 0x4a3 };
static s32 sTlwpAnimFrames[3][4] = { { 0, 1, 2, 1 }, { 0, 1, 2, 1 }, { 0, 1, 2, 1 } };
static s32 sTlwpAnimTimes[3][4] = { { 10, 10, 10, 10 }, { 10, 10, 10, 10 }, { 10, 10, 10, 10 } };
static s32 sTlwpDirs[3] = { 1, 1, 1 };

static inline s32 tlwpAnimIndex(char* p) {
    s32 row = *(s32*)(p + 0x98) * 4;
    return row + *(s32*)(p + 0x240);
}
extern "C" char* GetAreaManager(void);
extern "C" s32 SpawnParticleEffect(s32 room, TlwpVec* pos, s32 id, s32 a, s32 b, s32 c, s32 d, s32 e, f32 scale);

static inline void tlwpSet(TlwpVec* v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void tlwpLerp(TlwpVec* v, const TlwpRect* r, f32 t, f32 z) {
    tlwpSet(v, r->x0 + t * (r->x1 - r->x0), r->y0 + t * (r->y1 - r->y0), z);
}

/* Initialize the warp and spawn its particles for mode and variant zero. */
extern "C" void Tlwp_Init(char* actor) {
    *(f32*)(actor + 0x60) = lbl_8053EA7C;
    *(f32*)(actor + 0x64) = lbl_8053EA7C;
    *(f32*)(actor + 0x68) = lbl_8053EA80;
    *(f32*)(actor + 0x6c) = lbl_8053EA80;
    *(f32*)(actor + 0x80) = lbl_8053EA84;
    *(f32*)(actor + 0x84) = lbl_8053EA84;
    *(f32*)(actor + 0x88) = lbl_8053EA3C;
    *(f32*)(actor + 0x8c) = lbl_8053EA3C;
    *(s32*)(actor + 0x240) = 0;
    *(s32*)(actor + 0x244) = 0;
    *(s32*)(actor + 0x248) = 0;
    *(s32*)(actor + 0x234) = 0;
    *(s32*)(actor + 0x238) = 0;
    *(s32*)(actor + 0x23c) = 0;
    *(s32*)(actor + 0x294) = 0;
    *(s32*)(actor + 0x298) = 0;
    *(s32*)(actor + 0x29c) = 0;
    *(s32*)(actor + 0x2a0) = 0;
    *(s32*)(actor + 0x2a4) = 0;
    *(s32*)(actor + 0x2a8) = 0;
    *(s32*)(actor + 0x2ac) = 0;
    *(s32*)(actor + 0x2b0) = 0;
    *(s32*)(actor + 0x2b4) = 0;
    *(s32*)(actor + 0x2b8) = 0;
    *(s32*)(actor + 0x2bc) = 0;
    *(s32*)(actor + 0x2c0) = 0;
    *(s32*)(actor + 0x2c4) = 0;
    *(s32*)(actor + 0x2c8) = 0;
    *(s32*)(actor + 0x2cc) = 0;
    *(s32*)(actor + 0x2d0) = 0;
    *(s32*)(actor + 0x2d4) = 0;
    *(s32*)(actor + 0x2d8) = 0;
    *(s32*)(actor + 0x2dc) = 0;
    *(s32*)(actor + 0x2e0) = 0;
    *(s32*)(actor + 0x2e4) = 0;
    *(s32*)(actor + 0x2e8) = 0;
    *(s32*)(actor + 0x2ec) = 0;
    lbl_8053ABF8 = 0;
    *(f32*)(actor + 0x25c) = lbl_8053EA10;
    *(s32*)(actor + 0x250) = (*(u32*)(actor + 0x90) >> 4) & 0xf;
    *(s32*)(actor + 0x254) = *(u32*)(actor + 0x90) & 0xf;
    if (*(s32*)(actor + 0x250) == 0 && *(s32*)(actor + 0x254) == 0) {
        char* area = GetAreaManager();
        TlwpRect bounds = *(TlwpRect*)(area + 0xcc);
        TlwpVec effectPos;
        TlwpVec* position = (TlwpVec*)(actor + 0xc);
        f32 fraction;
        f32 z;
        f32 y;
        f32 x;
        f32 top;
        x = position->x;
        effectPos.x = x;
        y = position->y;
        effectPos.y = y;
        z = position->z;
        fraction = lbl_8053EA88;
        top = bounds.y0;
        effectPos.x = bounds.x0 + fraction * (bounds.x1 - bounds.x0);
        effectPos.y = top + fraction * (bounds.y1 - top);
        effectPos.z = z;
        effectPos.x = x;
        effectPos.y = y;
        effectPos.z = z;
        effectPos.x += lbl_8053EA8C;
        effectPos.y += lbl_8053EA90;
        for (s32 i = 0; i < TLWP_EMITTER_COUNT; i++) {
            *(s32*)(actor + i * 4 + 0x2a0) = SpawnParticleEffect(*(s32*)(actor + 0x4), &effectPos, gTlwpData.ids[i], 0, 0, 0, 0, 1, lbl_8053EA10);
        }
    }
    *(s32*)(actor + 0x24c) = 0;
    *(TlwpVec*)(actor + 0x264) = *(TlwpVec*)(actor + 0xc);
    *(TlwpVec*)(actor + 0x270) = *(TlwpVec*)(actor + 0xc);
    *(TlwpVec*)(actor + 0x27c) = *(TlwpVec*)(actor + 0xc);
    *(TlwpVec*)(actor + 0x288) = *(TlwpVec*)(actor + 0xc);
    *(f32*)(actor + 0x258) = lbl_8053EA18;
    *(u16*)(actor + 0x260) = 0;
    if (*(s32*)(actor + 0x250) == 0) {
        lbl_8053A118 = 3;
        *(s32*)(actor + 0x230) = 0;
    } else {
        *(f32*)(actor + 0x14) = lbl_8053EA58;
        *(s32*)(actor + 0x230) = 8;
    }
}

extern "C" double sin(double);
extern "C" double cos(double);
extern const char lbl_8046910C[];
extern const f32 lbl_8053EA14;



// Draws the warp sprite for states 1-3, with a palette chosen by the state, spun about Y by the angle at 0x260.
extern "C" void Tlwp_DrawRotatingSprite(char* p) {
    TlwpDrawParam param;
    f32 rot[3][4];
    switch (*(s32*)(p + 0x250)) {
    case 2:
        param.color = 1;
        param.map[2] = 9;
        break;
    case 1:
        param.color = 1;
        param.map[2] = 3;
        break;
    case 3:
        param.color = 1;
        param.map[2] = 4;
        break;
    }
    tlwpRotMtx(rot, lbl_8053EA18, (f32)*(u16*)(p + 0x260) / lbl_8053EA14, lbl_8053EA18, lbl_8053EA10);
    param.c = rot;
    Actor_DrawSprite(p, lbl_8046910C, *(s32*)(p + 0x24c) + 0xc0, &param, 7, lbl_8053EA10, lbl_8053EA10);
}

#include <std/math.h>
extern const f32 lbl_8053EA28;
extern const f32 lbl_8053EA2C;
extern const f32 lbl_8053EA30;
extern const f32 lbl_8053EA34;
extern const f32 lbl_8053EA38;
extern const f32 lbl_8053EA5C;
extern const f32 lbl_8053EA60;
extern "C" void ApproachClamped(f32* v, f32 target, f32 a, f32 b);
extern "C" u8 Player_IsEnabled(s32 id);
extern "C" s32 GetPlayerRoom(s32 id);
extern "C" TlwpVec* GetPlayerPosition(s32 id);
extern "C" void SetPlayerPoseAtPosition(s32 player, TlwpVec* pos, s32 id, s32 a, s32 b, s32 c, s32 d);
extern "C" void Actor_PlaySound(void* target, u32 effectId, s32 flag);

// Moves the warp actors into position, then carries the players in the same room through the transition.
extern "C" void fn_801B5228(char* warpActor) {
    char* arrivalCursor;
    char* exitCursor;
    char* captureCursor;
    s32 actorRoom;
    ApproachClamped((f32*)(warpActor + 0x14), *(f32*)(warpActor + 0x258), lbl_8053EA28, *(f32*)(warpActor + 0x25c));
    switch (*(s32*)(warpActor + 0x230)) {
    case 8: {
        *(s32*)(warpActor + 0x98) = sTlwpDirs[*(s32*)(warpActor + 0x250) - 1];
        captureCursor = warpActor;
        for (s32 playerIndex = 0; playerIndex < 4; playerIndex++) {
            if (Player_IsEnabled(playerIndex)) {
                actorRoom = *(s32*)(warpActor + 0x4);
                if (actorRoom == GetPlayerRoom(playerIndex)) {
                    *(TlwpVec*)(captureCursor + 0x264) = *GetPlayerPosition(playerIndex);
                    if (playerIndex == 0) {
                        *(f32*)(captureCursor + 0x268) += lbl_8053EA2C;
                    }
                }
            }
            captureCursor += 0xc;
        }
        *(f32*)(warpActor + 0x25c) = lbl_8053EA30;
        *(s32*)(warpActor + 0x230) = 9;
    }
    case 9: {
        TlwpVec* leaderPosition = GetPlayerPosition(0);
        f32 targetX = leaderPosition->x;
        f32 leaderY = leaderPosition->y;
        *(f32*)(warpActor + 0x258) = lbl_8053EA34;
        if (*(s32*)(warpActor + 0x250) == 1) {
            *(u16*)(warpActor + 0x260) = 3000;
            targetX -= lbl_8053EA38;
            *(f32*)(warpActor + 0x258) = lbl_8053EA3C;
        }
        if (*(s32*)(warpActor + 0x250) == 3) {
            *(u16*)(warpActor + 0x260) = 0x10000 - 3000;
            targetX += lbl_8053EA38;
            *(f32*)(warpActor + 0x258) = lbl_8053EA3C;
        }
        ApproachClamped((f32*)(warpActor + 0xc), targetX, lbl_8053EA28, *(f32*)(warpActor + 0x25c));
        *(f32*)(warpActor + 0x10) = leaderY;
        f32 remainingX = fabs(*(f32*)(warpActor + 0xc) - targetX);
        f32 remainingZ = fabs(*(f32*)(warpActor + 0x14) - *(f32*)(warpActor + 0x258));
        if (std::sqrtf(remainingX * remainingX + remainingZ * remainingZ) < lbl_8053EA10) {
            if (--lbl_8053A118 == 0) {
                s32 playerIndex = 0;
                arrivalCursor = warpActor;
                for (; playerIndex < 4; playerIndex++, arrivalCursor += 0xc) {
                    if (Player_IsEnabled(playerIndex)) {
                        actorRoom = *(s32*)(warpActor + 0x4);
                        if (actorRoom == GetPlayerRoom(playerIndex)) {
                            SetPlayerPoseAtPosition(playerIndex, (TlwpVec*)(arrivalCursor + 0x264), 0x3e, 0xff, -0x80, -0x80, 1);
                        }
                    }
                }
                Actor_PlaySound(warpActor, 0x50052, 0);
            }
            *(s32*)(warpActor + 0x230) = 10;
        }
        break;
    }
    case 10:
        if (lbl_8053A118 <= 0) {
            if (lbl_8053EA58 != *(f32*)(warpActor + 0x258)) {
                *(f32*)(warpActor + 0x258) = lbl_8053EA58;
                *(f32*)(warpActor + 0x25c) = lbl_8053EA5C;
            } else if (*(s32*)(warpActor + 0x250) == 2) {
                f32 warpZ = *(f32*)(warpActor + 0x14);
                exitCursor = warpActor;
                for (s32 playerIndex = 0; playerIndex < 4; playerIndex++, exitCursor += 0xc) {
                    if (Player_IsEnabled(playerIndex)) {
                        actorRoom = *(s32*)(warpActor + 0x4);
                        if (actorRoom == GetPlayerRoom(playerIndex)) {
                            ApproachClamped((f32*)(exitCursor + 0x26c), warpZ, lbl_8053EA28, *(f32*)(warpActor + 0x25c));
                            SetPlayerPoseAtPosition(playerIndex, (TlwpVec*)(exitCursor + 0x264), 0xb0, 0xff, -0x80, -0x80, 1);
                        }
                    }
                }
                if ((f32)fabs(*(f32*)(warpActor + 0x14) - *(f32*)(warpActor + 0x258)) < lbl_8053EA60) {
                    lbl_8053A118 = 0x309;
                }
            }
        }
        break;
    }
    if (*(s32*)(warpActor + 0x234) == 0) {
        *(s32*)(warpActor + 0x24c) = sTlwpAnimFrames[0][tlwpAnimIndex(warpActor)];
        *(s32*)(warpActor + 0x234) = sTlwpAnimTimes[0][tlwpAnimIndex(warpActor)];
        (*(s32*)(warpActor + 0x240))++;
        *(s32*)(warpActor + 0x240) &= 3;
    }
}


extern "C" {
extern char* gGameContext;
extern void* gPadState;
extern u8 gGameSharedState[];
void* Pad_IsTriggered(void*, s32, s32);
void Actor_FindNearestPlayer(void*, s32, void*, void*, void*, void*, s32, s32);
void Players_OfferInteractionInArea(void*, s32, s32, s32, s32);
s32 Talk_GetRequestingPlayer(s32);
u8 fn_802300EC(s32);
u8 Msg_OpenMessage(s32, s32, s32, s32, JGeometry::TVec3f, s32);
void PlayerMgr_OfferInteraction(s32, s32, s32, s32, s32);
u8 Talk_PollMessageDone(s32);
void Talk_TryEndInteraction(s32, s32);
s32 fn_8037EFB4(s32);
void Players_SetAllHoldMode(s32);
s32 Game_CountActivePlayers(void*);
void* GetActorPool();
s32 fn_801F68E0(void*);
s32 GetPlayerLinkTargetIndex(s32);
void SetPlayerFormation(s32, s32, s32);
u8 fn_80236B50(s32);
void fn_8023764C(s32, s32);
s32 ClassifyBamAngleToQuadrant(u16);
void fn_80230BF4(s32, s32);
void fn_802303FC(s32, void*, s32);
void* Actor_CreateByID(void*, u32, s32, void*, u32, s32, s32);
void fn_801365E8(void*, s32, s32, s32);
}
extern const f32 lbl_8053EA64, lbl_8053EA68, lbl_8053EA6C, lbl_8053EA70, lbl_8053EA74, lbl_8053EA78;



static inline u16 tlwpAngle(f32 dx, f32 dy) {
    f32 angle = JMath::atanTable_.atan2_(-dx, -dy);
    angle *= lbl_8053EA70;
    return (s32)angle;
}

static inline u8 tlwpReady() {
    if ((u8)gGameContext[0x7e] != 0) return 1;
    return 0;
}
// Moves a player towards the target; true once it has arrived.
static inline bool tlwpApproach(char* q, const TlwpVec& target) {
    ApproachClamped((f32*)(q + 0x264), target.x, lbl_8053EA28, lbl_8053EA10);
    ApproachClamped((f32*)(q + 0x268), target.y, lbl_8053EA28, lbl_8053EA10);
    f32 dx = fabs(*(f32*)(q + 0x264) - target.x);
    f32 dy = fabs(*(f32*)(q + 0x268) - target.y);
    if (std::sqrtf(dx * dx + dy * dy) < lbl_8053EA60) return true;
    return false;
}

static inline u8 tlwpSendPosition(char* p, const s32* table, const JGeometry::TVec3f& pos) {
    s32 handle=*(s32*)(p+0x198);
    s32 room=*(s32*)(p+4);
    return Msg_OpenMessage(*(s32*)(p+0x244), table[*(s32*)(p+0x254)], handle, room, pos, 0x100);
}


#pragma opt_dead_assignments off
extern "C" void fn_801B56A0(char* p) {
    TlwpVec target;
    JGeometry::TBox2f box;
    JGeometry::TVec3f pos;
    s32 collisionFlags;
    s32 extra;
    f32 collisionFloat;
    s32 i;
    s32 count;
    bool ready;
    TlwpSave* save = (TlwpSave*)((u8*)&gSaveSlots + gSaveSlots.cur * 0xc8);
    box.i.x = *(f32*)(p + 0x60);
    box.i.y = *(f32*)(p + 0x64);
    box.f.x = *(f32*)(p + 0x68);
    box.f.y = *(f32*)(p + 0x6c);
    pos = *(JGeometry::TVec3f*)(p + 0xc);
    box.addPos(*(JGeometry::TVec2f*)(p + 0xc));
    u8 mask = 1 << *(s32*)(p + 0x254);
    if (!(mask & save->mask)) return;
    if ((u8)gGameContext[0x7e] == 0) {
        ready = false;
        return;
    }
    if (*(s32*)(p + 0x230) == 5 || *(s32*)(p + 0x230) == 6 || *(s32*)(p + 0x230) == 7) {
        if (Pad_IsTriggered(gPadState, 0x1000, -1)) {
            lbl_8053A118 = 0x309;
            *(s32*)(p + 0x230) = 7;
        }
    }
    Actor_FindNearestPlayer(p, *(s32*)(p + 0x198), 0, &collisionFlags, &collisionFloat, &extra, 0, 0);
    switch (*(s32*)(p + 0x230)) {
    case 0:
        *(s32*)(p + 0x294) = SpawnParticleEffect(*(s32*)(p + 4), (TlwpVec*)(p + 0xc), 0x48b, 0, 0, 0, 0, 1, lbl_8053EA10);
        *(s32*)(p + 0x298) = SpawnParticleEffect(*(s32*)(p + 4), (TlwpVec*)(p + 0xc), 0x48c, 0, 0, 0, 0, 1, lbl_8053EA10);
        *(s32*)(p + 0x230) = 1;
    case 1:
        Players_OfferInteractionInArea(&box, *(s32*)(p + 4), *(s32*)(p + 0x198), 0, 0);
        *(s32*)(p + 0x244) = Talk_GetRequestingPlayer(*(s32*)(p + 0x198));
        if (*(s32*)(p + 0x244) < 0) break;
        if (!fn_802300EC(*(s32*)(p + 0x244))) break;
        pos.y -= lbl_8053EA64;
        if (!tlwpSendPosition(p, sTlwpMessages, pos)) break;
        *(s32*)(p + 0x230) = 2;
    case 2:
        PlayerMgr_OfferInteraction(*(s32*)(p + 0x244), *(s32*)(p + 4), *(s32*)(p + 0x198), 0, 0);
        if (Talk_PollMessageDone(*(s32*)(p + 0x244))) {
            Talk_TryEndInteraction(*(s32*)(p + 0x244), *(s32*)(p + 0x198));
            switch (fn_8037EFB4(*(s32*)(p + 0x244))) {
            case 0:
                *(s32*)(p + 0x230) = 4;
                break;
            case 1:
                Players_SetAllHoldMode(0);
                *(s32*)(p + 0x230) = 3;
                break;
            }
        }
        break;
    case 3: {
        i = 0;
        count = 0;
        for (; i < Game_CountActivePlayers(gGameContext); i++) {
            f32 dx = GetPlayerPosition(i)->x - *(f32*)(p + 0xc);
            f32 dy = GetPlayerPosition(i)->y - *(f32*)(p + 0x10);
            if (std::sqrtf(dx * dx + dy * dy) > lbl_8053EA68) count++;
        }
        if (count >= Game_CountActivePlayers(gGameContext)) *(s32*)(p + 0x230) = 1;
        break;
    }
    case 4: {
        s32 room;
        char* q;
        s32 i;
        if (!fn_801F68E0(GetActorPool())) break;
        i = 0;
        q = p;
        for (; i < 4; i++, q += 0xc) {
            if (Player_IsEnabled(i)) {
                room = *(s32*)(p + 4);
                if (room == GetPlayerRoom(i)) {
                    *(TlwpVec*)(q + 0x264) = *GetPlayerPosition(i);
                    *(f32*)(q + 0x26c) = lbl_8053EA18;
                    if (GetPlayerLinkTargetIndex(i) < 0) SetPlayerFormation(i, 5, 0);
                    if (fn_80236B50(i)) fn_8023764C(i, 1);
                }
            }
        }
        gGameSharedState[SHARED_FLAG_OFFSET(0x24e)] = 1;
        *(s32*)(p + 0x230) = 5;
    }
    case 5: {
        f32 dx, dy;
        struct MovePlayers {
            static void run(char* p, s32& i, s32& count, TlwpVec& target, f32& dx, f32& dy) {
                char* q;

                target = *(TlwpVec*)(p + 0xc);
                i = 0;
                count = i;
                for (q = p; i < 4; i++, q += 0xc) {
                    if (Player_IsEnabled(i)) {
                        if (i != 0) target.y -= lbl_8053EA6C;
                        ApproachClamped((f32*)(q + 0x264), target.x, lbl_8053EA28, lbl_8053EA10);
                        ApproachClamped((f32*)(q + 0x268), target.y, lbl_8053EA28, lbl_8053EA10);
                        dx = *(f32*)(q + 0x264) - target.x;
                        dy = *(f32*)(q + 0x268) - target.y;
                        if (std::sqrtf(dx * dx + dy * dy) < lbl_8053EA10) {
                            count++;
                            SetPlayerPoseAtPosition(i, (TlwpVec*)(q + 0x264), 0x3f, 0xff, -0x80, -0x80, 1);
                        } else {
                            u16 angle = tlwpAngle(dx, dy);
                            fn_80230BF4(i, ClassifyBamAngleToQuadrant(angle));
                            fn_802303FC(i, q + 0x264, 0xff);
                        }
                    } else {
                        count++;
                    }
                }
                if (count >= 4) *(s32*)(p + 0x230) = 6;
            }
        };
        MovePlayers::run(p, i, count, target, dx, dy);
        break;
    }
    case 6: {
        s32 room;
        char* q;
        bool arrived;
        if (*(s32*)(p + 0x234) != 0) break;
        target = *(TlwpVec*)(p + 0xc);
        q = p;
        for (s32 i = 0; i < 4; i++, q += 0xc) {
            if (Player_IsEnabled(i)) {
                room = *(s32*)(p + 4);
                if (room == GetPlayerRoom(i)) {
                    if (i != 0) target.y -= lbl_8053EA6C;
                    ApproachClamped((f32*)(q + 0x264), target.x, lbl_8053EA28, lbl_8053EA10);
                    ApproachClamped((f32*)(q + 0x268), target.y, lbl_8053EA28, lbl_8053EA10);
                    const TlwpVec& current = *(TlwpVec*)(q + 0x264);
                    struct Distance {
                        static f32 calc(f32 tx, f32 cx, f32 ty, f32 cy) {
                            f32 dx = cx - tx;
                            f32 dy = cy - ty;
                            dx = fabs(dx); dy = fabs(dy);
                            return std::sqrtf(dx * dx + dy * dy);
                        }
                    };
                    if (Distance::calc(target.x, current.x, target.y, current.y) < lbl_8053EA60) {
                        arrived = true;
                    }
                    if (*(s32*)(p + 0x240) == 0) {
                        SetPlayerPoseAtPosition(i, (TlwpVec*)(q + 0x264), 0x3c, 0xff, -0x80, -0x80, 1);
                    } else {
                        SetPlayerPoseAtPosition(i, (TlwpVec*)(q + 0x264), 0x3e, 0xff, -0x80, -0x80, 1);
                    }
                }
            }
        }
        *(s32*)(p + 0x234) = 8;
        ++*(s32*)(p + 0x240);
        if (*(s32*)(p + 0x240) > 1) {
            f32 offset = lbl_8053EA74;
            for (i = 0; i < 3; i++) {
                target = *(TlwpVec*)(p + 0xc);
                target.x += offset;
                offset += lbl_8053EA78;
                Actor_CreateByID(GetActorPool(), 'TLWP', *(s32*)(p + 4), &target, (i + 1) << 4, -1, -1);
            }
            *(s32*)(p + 0x230) = 7;
        }
        break;
    }
    case 7:
        if (lbl_8053A118 == 0x309) {
            s32 index = *(s32*)(p + 0x254);
            fn_801365E8(gGameContext, sTlwpWarpStages[index], sTlwpWarpKinds[index], 0);
        }
        break;
    }
}
#pragma opt_dead_assignments reset

// Initialize each of the nine shared JAS pools once and register its destructor.
#include "JSystem/JAudio/JASFakeMatchFSA.h"
