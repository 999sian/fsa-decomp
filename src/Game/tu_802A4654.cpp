#include "types.h"
#include "JSystem/JParticle/JPAEmitter.h"
#include "Game/ItemBase.h"
#include "Game/RegionalOffsets.h"
#include "Game/SinitPoolChain.h"
#include "Game/Goal.h"

extern "C" void Map_DrawSpriteFrame(void*, void*, void*, s32, f32, f32, DrawRec*);

struct Unk802A4780ResMgr {
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0C();
    virtual void* vf18(u32 type, const char* name);
};


extern "C" void __dt__5ActorFv(void* this_, int flag);
extern "C" void __dl__FPv(void* p);
extern "C" void* GetParticleSystem(void);
extern "C" char __vt__4GOAL[];
extern "C" void forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(void* a, void* p);
extern "C" void Actor_PlaySound(void* this_, u32 id, s32 c);
extern "C" void Camera_AddFocusPoint(void*, void*);
extern "C" u8* gGraphicsMgr;
extern "C" u8* gGameContext;
#if defined(VERSION_G4SP01)
extern "C" s32 fn_801365A8();
extern "C" u32 OSGetEuRgb60Mode();
extern "C" s32 fn_801F46A8(void*, s32);
#endif

static const s32 sGoalOffsX[7][4] = {
    { -24, 40, -24, 40 }, { 0, 64, 0, 64 },    { 0, -48, 48, 0 },    { 0, 32, 64, 96 },
    { 0, 0, 0, 0 },       { 0, 48, 112, 160 }, { 80, -80, 80, -80 },
};
static const s32 sGoalOffsY[7][4] = {
    { -24, -24, 40, 40 }, { 0, 0, 64, 64 }, { 0, 48, 48, 96 },     { 0, 0, 0, 0 },
    { 0, 32, 64, 96 },    { 0, 48, 48, 0 }, { -32, -32, 80, -80 },
};
static const s32 sGoalCamOffs[7][2] = {
    { 8, 0 }, { 32, 32 }, { 0, 48 }, { 48, 0 }, { 0, 48 }, { 72, 0 }, { 0, 0 },
};
static const f32 sGoalDropX[6] = { 0.0f, 32.0f, 0.0f, 48.0f, 0.0f, 72.0f };
static const f32 sGoalDropY[6] = { 0.0f, 32.0f, 48.0f, 0.0f, 48.0f, 8.0f };
static const s32 sGoalStepTimes[15] = { 30, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 8, 1, 1 };
static const u16 sGoalRingEffects[4][3] = {
    { 0x209, 0x20a, 0x20b }, { 0x20f, 0x210, 0x211 }, { 0x206, 0x207, 0x208 }, { 0x20c, 0x20d, 0x20e },
};
static const u16 sGoalClearEffects[4][4] = {
    { 0x216, 0x217, 0x218, 0x219 }, { 0x21e, 0x21f, 0x220, 0x221 },
    { 0x212, 0x213, 0x214, 0x215 }, { 0x21a, 0x21b, 0x21c, 0x21d },
};
static const char sGoalSpriteName[] = "enemy_gc_sob.bin";

// Data view of the GOAL actor used by its draw function (same layout as Goal below).
struct GoalDrawView {
    u8 pad00[4];
    s32 mRoom;               // 0x04
    u8 pad08[4];
    JGeometry::TVec3f mPos;  // 0x0c
    u8 pad18[0x230 - 0x18];
    s32 mState;              // 0x230
    s32 mType;               // 0x234
    u8 pad238[0x250 - 0x238];
    s32 mAnimFrame;          // 0x250
    s32 mPlayer[4];          // 0x254
    JGeometry::TVec3f mPlayerPos[4]; // 0x264
};

// Draws one frame of the goal sprite sheet at `pos` on the TV screen (room < 8).
static inline void drawGoalSprite(GoalDrawView* goal, const JGeometry::TVec3f& pos, s32 id, DrawRec& rec) {
    if (goal->mRoom < 8) {
        Map_DrawSpriteFrame(*(void**)(gGraphicsMgr + 0x20), (void*)&pos,
                    ((Unk802A4780ResMgr*)*(void**)(gGameContext + GAME_UI_ARCHIVE))->vf18('SOB ', sGoalSpriteName), id, 1.0f,
                    1.0f, &rec);
    }
}

struct Unk802A4654 {
    u8 pad00[0xc];
    JGeometry::TVec3f mPos; // 0x0c
    u8 pad18[0x234 - 0x18];
    s32 m234;
};

extern "C" void fn_802A4654(Unk802A4654* this_) {
    f32 x = this_->mPos.x;
    f32 y = this_->mPos.y;
    f32 z = this_->mPos.z;
    s32 i;
    for (i = 0; i < 4; i++) {
        this_->mPos.x = x + (f32)sGoalOffsX[this_->m234][i];
        this_->mPos.y = y + (f32)sGoalOffsY[this_->m234][i];
        Actor_PlaySound(this_, 0x30084, 0);
        Camera_AddFocusPoint(*(void**)(gGraphicsMgr + 0x24), &this_->mPos);
    }
    this_->mPos.x = x;
    this_->mPos.y = y;
    this_->mPos.z = z;
}

// Draws the GOAL actor while it is shown (states 2-8): its four tiles laid out by
// type, then a marker on each player that has reached it.
extern "C" void Goal_Draw(GoalDrawView* goal) {
    s32 i;
    if (goal->mState >= 2 && goal->mState < 9) {
        DrawRec rec;
        for (i = 0; i < 4; i++) {
            rec.b1d = -1;
            drawGoalSprite(goal,
                           JGeometry::TVec3f(goal->mPos.x + (f32)sGoalOffsX[goal->mType][i],
                                             goal->mPos.y + (f32)sGoalOffsY[goal->mType][i], goal->mPos.z),
                           goal->mAnimFrame + 0x10d, rec);
        }
        for (i = 0; i < 4; i++) {
            if (goal->mPlayer[i] >= 0) {
                rec.b1d = -1;
                drawGoalSprite(goal, JGeometry::TVec3f(goal->mPlayerPos[i].x, goal->mPlayerPos[i].y, goal->mPlayerPos[i].z),
                               goal->mAnimFrame + 0x10a, rec);
            }
        }
    }
}

extern "C" void* GetAreaManager(void);

struct GoalBox {
    f32 x0;
    f32 y0;
    f32 x1;
    f32 y1;

    GoalBox() {}
    GoalBox(const GoalBox& o) {
        x0 = o.x0;
        y0 = o.y0;
        x1 = o.x1;
        y1 = o.y1;
    }
    GoalBox& operator=(const GoalBox& o) {
        x0 = o.x0;
        y0 = o.y0;
        x1 = o.x1;
        y1 = o.y1;
        return *this;
    }
    void add(f32 x, f32 y) {
        x0 += x;
        y0 += y;
        x1 += x;
        y1 += y;
    }
};

struct GoalActorMgr {
    u8 pad00[8];
    u8* mActors[0x400]; // 0x08
    s32 mCount;         // 0x1008

    u8* getActor(s32 i) { return mActors[i]; }
    s32 getCount() { return mCount; }
};

struct GOAL {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual bool v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4C();
    virtual void v50();
    virtual void v54();

    void update();
    inline void startGoal(JGeometry::TVec3f& pos, s32& i);
    inline s32 frames(s32 count) {
#if defined(VERSION_G4SP01)
        return fn_801F46A8(this, count);
#else
        return count;
#endif
    }

    s32 mRoom;                       // 0x04
    u8 pad08[4];
    JGeometry::TVec3f mPos;          // 0x0c
    u8 pad18[0x3c - 0x18];
    JGeometry::TVec3f mVel;          // 0x3c
    u8 pad48[0x60 - 0x48];
    GoalBox mBox;                    // 0x60
    u8 pad70[0x90 - 0x70];
    u32 mSpawnParam;                 // 0x90
    u8 pad94[0x230 - 0x94];
    s32 mState;                      // 0x230
    s32 mType;                       // 0x234
    s32 mMode;                       // 0x238
    s32 mDrop;                       // 0x23c
    s32 mSwitch;                     // 0x240
    s32 mTimer;                      // 0x244
    s32 mStep;                       // 0x248
    s32 mAnimTimer;                  // 0x24c
    s32 mAnimFrame;                  // 0x250
    s32 mPlayer[4];                  // 0x254
    JGeometry::TVec3f mPlayerPos[4]; // 0x264
    u8 pad294[0x2a4 - 0x294];
    s32 unk2A4[4];                   // 0x2a4
    JPABaseEmitter* mIdleEmitA[4];   // 0x2b4
    JPABaseEmitter* mIdleEmitB[4];   // 0x2c4
    JPABaseEmitter* mRingEmitA[4];   // 0x2d4
    JPABaseEmitter* mRingEmitB[4];   // 0x2e4
    JPABaseEmitter* mRingEmitC[4];   // 0x2f4
    s32 mFadeDelay;                  // 0x304
    s32 mFadeAlpha;                  // 0x308
    s32 mIdleDelay;                  // 0x30c
    u8 mIdleOn;                      // 0x310
    s32 mFairyCount;                 // 0x314
    s32 mFairySlot;                  // 0x318
    s32 mFairyTimer;                 // 0x31c
};
typedef GOAL Goal;

extern "C" u8* GetActorPool(void);
extern "C" JPABaseEmitter* SpawnParticleEffect(s32 room, void* pos, f32 scale, u16 id, s32 a, s32 b, s32 c, s32 d, s32 e);
extern "C" s32 RandomInt(s32);
extern "C" s32 Actor_Spawn(void* mgr, u32 tag, s32 room, void* pos, s32 param);
extern "C" u8* ActorPool_GetByHandle(void* mgr, s32 id);
extern "C" void setRoomSwitch(void* mgr, s32 id, s32 a, s32 b);
extern "C" void fn_802D7970(void* mgr, s32 a);
extern "C" s32 Game_CountActivePlayers(void* game);
extern "C" s32 ResolveLinkedPlayerIndex(s32 i);
extern "C" bool Player_CheckAreaByIndex(s32 player, void* box, s32 room, s32 a, f32 f);
extern "C" s32 FindPlayerInBox(void* box, s32 room, f32 f, s32 a);
extern "C" bool Players_TryHoldAll(void);
extern "C" void fn_802382D0(s32, s32);
extern "C" void SetPlayerPoseAtPosition(s32 i, JGeometry::TVec3f* pos, s32 a, s32 b, s32 c, s32 d, s32 e);
extern "C" void Sound_StartBgm(void*, s32, s32, s32);
extern "C" void fn_801365C8(void* game, s32 a);
extern "C" void fn_801367E0(void* game, s32 a);
extern "C" void fn_8023EE28(s32 i);
extern "C" bool fn_802300EC(s32 i);
extern "C" void fn_80230AD4(s32 i);
extern "C" void PlayPlayerSoundByIndex(s32 player, s32 id);
extern "C" s32 fn_80133B58(void);
extern "C" bool Players_GetField_0x454(s32 i);
extern "C" void Hud_ShowMessage(void*, s32, s32, s32);
extern "C" u8* gHud;
extern "C" void* gSoundMgr;
extern "C" u8 gGameSharedState[];
static inline void setGoalPos(Goal* goal, JGeometry::TVec3f& pos, s32 i) {
    pos.x = goal->mPos.x + (f32)sGoalOffsX[goal->mType][i];
    pos.y = goal->mPos.y + (f32)sGoalOffsY[goal->mType][i];
}

static inline u8 scanGoalMultiPlayer(Goal* this_, GoalBox& box, u8 (&found)[4], s32& i, s32& j, u8& count) {
    u8 num = Game_CountActivePlayers(gGameContext);
    for (i = 0; i < 4; i++) {
        found[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        f32 px = this_->mPos.x + (f32)sGoalOffsX[this_->mType][i];
        f32 py = this_->mPos.y + (f32)sGoalOffsY[this_->mType][i];
        box = this_->mBox;
        box.add(px, py);
        this_->mPlayer[i] = -1;
        for (j = 0; j < num; j++) {
            if (Player_CheckAreaByIndex(ResolveLinkedPlayerIndex(j), &box, this_->mRoom, 0, 0.0f)) {
                this_->mPlayer[i] = ResolveLinkedPlayerIndex(j);
                found[ResolveLinkedPlayerIndex(j)] = 1;
                setGoalPos(this_, this_->mPlayerPos[i], i);
                this_->mPlayerPos[i].z = 0.0f;
                count++;
                break;
            }
        }
    }
    return num;
}

static inline void fillGoalEmptySlotsK(Goal* this_, u8* found) {
    s32 k;
    s32 i;
    for (i = 0, k = 0; i < 4; i++) {
        if (found[i] == 0) {
            for (; k < 4; k++) {
                if (this_->mPlayer[k] < 0) {
                    break;
                }
            }
            this_->mPlayer[k] = i;
            setGoalPos(this_, this_->mPlayerPos[k], k);
            this_->mPlayerPos[k].z = this_->mPos.z;
            k++;
        }
    }
}

static inline void fillGoalEmptySlotsRef(Goal* this_, u8 (&found)[4], s32& i, s32& k) {
    for (i = 0, k = 0; i < 4; i++) {
        if (found[i] == 0) {
            for (; k < 4; k++) {
                if (this_->mPlayer[k] < 0) {
                    break;
                }
            }
            this_->mPlayer[k] = i;
            setGoalPos(this_, this_->mPlayerPos[k], k);
            this_->mPlayerPos[k].z = this_->mPos.z;
            k++;
        }
    }
}

static inline void assignGoalSinglePlayerSlots(Goal* this_, u8 slot, s32& j) {
    s32 next;
    for (j = 0, next = 0; j < 4; j++) {
        if (next == this_->mPlayer[slot]) {
            next++;
        }
        if (j != slot) {
            this_->mPlayer[j] = next;
            setGoalPos(this_, this_->mPlayerPos[j], j);
            this_->mPlayerPos[j].z = this_->mPos.z;
            next++;
        }
        fn_80230AD4(this_->mPlayer[j]);
        SetPlayerPoseAtPosition(this_->mPlayer[j], &this_->mPlayerPos[j], 0x3e, 0xff, -0x80, -0x80, 1);
    }
}

static inline void assignGoalSinglePlayerSlotsRef(Goal* this_, u8& slot, s32& j) {
    s32 next;
    for (j = 0, next = 0; j < 4; j++) {
        if (next == this_->mPlayer[slot]) {
            next++;
        }
        if (j != slot) {
            this_->mPlayer[j] = next;
            setGoalPos(this_, this_->mPlayerPos[j], j);
            this_->mPlayerPos[j].z = this_->mPos.z;
            next++;
        }
        fn_80230AD4(this_->mPlayer[j]);
        SetPlayerPoseAtPosition(this_->mPlayer[j], &this_->mPlayerPos[j], 0x3e, 0xff, -0x80, -0x80, 1);
    }
}

// Extra bookkeeping the PAL build does when the goal opens and when the stage ends.
#if defined(VERSION_G4SP01)
#define GOAL_ON_START()                                                     \
    if (mState == 1 && fn_801365A8() == 1 && OSGetEuRgb60Mode() != 1) {          \
        gGraphicsMgr[0x3a] = 1;                                             \
    }
#define GOAL_ON_END()                                                       \
    if (fn_801365A8() == 1 && OSGetEuRgb60Mode() != 1) {                         \
        gGraphicsMgr[0x3a] = 0;                                             \
    }
#else
#define GOAL_ON_START()
#define GOAL_ON_END()
#endif

inline void GOAL::startGoal(JGeometry::TVec3f& pos, s32& i) {
    pos.z = mPos.z;
    for (i = 0; i < 4; i++) {
        setGoalPos(this, pos, i);
        SpawnParticleEffect(mRoom, &pos, 1.0f, 0x202, 1, 0, 0, 0, 1);
        SpawnParticleEffect(mRoom, &pos, 1.0f, 0x203, 1, 0, 0, 0, 1);
        SpawnParticleEffect(mRoom, &pos, 1.0f, 0x204, 0, -4, 0, 0, 1);
        SpawnParticleEffect(mRoom, &pos, 1.0f, 0x205, 1, 0, 0, 0, 1);
#if !defined(VERSION_G4SP01)
        mIdleDelay = 60;
        mIdleOn = 0;
#endif
    }
#if defined(VERSION_G4SP01)
    mIdleDelay = frames(60);
    mIdleOn = 0;
#endif
    mTimer = frames(10);
    mState = 1;
}

#pragma opt_lifetimes on
void GOAL::update() {
    u8 slot;
    s32 i;
    s32 j;
    u8 num;
    JGeometry::TVec3f pos;
    GoalBox box;
    GOAL* goal = this;

    switch (goal->mState) {
    case 0:
        switch (goal->mMode) {
        case 0:
            if (GetActorPool()[0x305c] == 1) {
                goal->startGoal(pos, i);
            }
            break;
        case 1:
            if (goal->v34()) {
                goal->startGoal(pos, i);
            }
            break;
        case 2:
            goal->startGoal(pos, i);
            break;
        }
        GOAL_ON_START();
        break;
    case 1:
        goal->v54();
        goal->mTimer--;
        if (goal->mTimer == 0) {
            if (goal->mDrop != 0 && gGameContext[0x7e] == 1) {
                int r = RandomInt(100);
                u32 tag = 'CRTL';
                int param = 0;
                if (r < 33) {
                    tag = 'RUPY';
                    param = 0x1c0007;
                } else if (r < 66) {
                    tag = 'HBMB';
                    param = 9;
                }
                JGeometry::TVec3f dropPos(goal->mPos.x + sGoalDropX[goal->mType],
                                          goal->mPos.y + sGoalDropY[goal->mType], 300.0f + goal->mPos.z);
                s32 id = Actor_Spawn(GetActorPool(), tag, goal->mRoom, &dropPos, param);
                if (tag == 'HBMB') {
                    u8* bomb = ActorPool_GetByHandle(GetActorPool(), id);
                    if (bomb != NULL) {
                        JGeometry::TVec3f vel(0.0f, 0.0f, -0.1f);
                        *(JGeometry::TVec3f*)(bomb + 0x3c) = vel;
                    }
                }
            }
            setRoomSwitch(GetAreaManager(), goal->mSwitch, 1, 0xff);
            goal->mState = 2;
            goal->mFairyTimer = goal->frames(230);
            goal->mTimer = goal->frames(300);
        }
        break;
    case 2:
        goal->v54();
        goal->mTimer--;
        if (goal->mTimer == 0) {
            goal->mState = 3;
        }
        break;
    case 3: {
        goal->v54();
        u8 count = 0;
        pos.z = goal->mPos.z;
        if (gGameContext[0x7e] == 1) {
            u8 found[4];
            num = Game_CountActivePlayers(gGameContext);
            for (i = 0; i < 4; i++) {
                found[i] = 0;
            }
            for (i = 0; i < 4; i++) {
                f32 px = goal->mPos.x + (f32)sGoalOffsX[goal->mType][i];
                f32 py = goal->mPos.y + (f32)sGoalOffsY[goal->mType][i];
                box = goal->mBox;
                box.add(px, py);
                goal->mPlayer[i] = -1;
                for (j = 0; j < num; j++) {
                    if (Player_CheckAreaByIndex(ResolveLinkedPlayerIndex(j), &box, goal->mRoom, 0, 0.0f)) {
                        goal->mPlayer[i] = ResolveLinkedPlayerIndex(j);
                        found[ResolveLinkedPlayerIndex(j)] = 1;
                        goal->mPlayerPos[i].x = goal->mPos.x + (f32)sGoalOffsX[goal->mType][i];
                        goal->mPlayerPos[i].y = goal->mPos.y + (f32)sGoalOffsY[goal->mType][i];
                        goal->mPlayerPos[i].z = 0.0f;
                        count++;
                        break;
                    }
                }
            }
            if (num == count && Players_TryHoldAll()) {
                for (i = 0, j = 0; i < 4; i++) {
                    if (found[i] == 0) {
                        for (; j < 4; j++) {
                            if (goal->mPlayer[j] < 0) {
                                break;
                            }
                        }
                        goal->mPlayer[j] = i;
                        goal->mPlayerPos[j].x = goal->mPos.x + (f32)sGoalOffsX[goal->mType][j];
                        goal->mPlayerPos[j].y = goal->mPos.y + (f32)sGoalOffsY[goal->mType][j];
                        goal->mPlayerPos[j].z = goal->mPos.z;
                        j++;
                    }
                }
                for (i = 0; i < 4; i++) {
                    int player = goal->mPlayer[i];
                    if ((bool)(gGameContext[0x82] & (u8)(1 << player)) == true) {
                        fn_802382D0(player, 0);
                    }
                    SetPlayerPoseAtPosition(goal->mPlayer[i], &goal->mPlayerPos[i], 0x3e, 0xff, -0x80, -0x80, 1);
                }
                goal->mStep = 0;
                goal->mTimer = goal->frames(400);
                goal->mState = 4;
                gHud[0xdc] |= 0x10;
                fn_802D7970(GetAreaManager(), 30);
                Sound_StartBgm(gSoundMgr, 0x1000001, 1, 0);
                fn_801365C8(gGameContext, 0);
                pos.z = goal->mPos.z;
                for (j = 0; j < 4; j++) {
                    if (goal->mIdleEmitA[j] != NULL) {
                        goal->mIdleEmitA[j]->becomeInvalidEmitter();
                        goal->mIdleEmitA[j] = NULL;
                    }
                    if (goal->mIdleEmitB[j] != NULL) {
                        goal->mIdleEmitB[j]->becomeInvalidEmitter();
                        goal->mIdleEmitB[j] = NULL;
                    }
                    setGoalPos(goal, pos, j);
                    goal->mRingEmitA[j] = SpawnParticleEffect(goal->mRoom, &pos, 1.0f, sGoalRingEffects[goal->mPlayer[j]][0], 1, 0, 0, 0, 1);
                    goal->mRingEmitB[j] = SpawnParticleEffect(goal->mRoom, &pos, 1.0f, sGoalRingEffects[goal->mPlayer[j]][1], 1, 0, 0, 0, 1);
                    goal->mRingEmitC[j] = SpawnParticleEffect(goal->mRoom, &pos, 1.0f, sGoalRingEffects[goal->mPlayer[j]][2], 1, 0, 0, 0, 1);
                    fn_8023EE28(j);
                }
                s32 n = ((GoalActorMgr*)GetActorPool())->getCount();
                for (i = 0; i < n; i++) {
                    u8* actor = ((GoalActorMgr*)GetActorPool())->getActor(i);
                    if (actor != NULL && (*(u32*)(actor + 0x1a0) == 'BOME' || *(u32*)(actor + 0x1a0) == 'SMRI')) {
                        actor[0x11c] = 0;
                    }
                }
                goal->mFadeDelay = goal->frames(10);
                goal->mFadeAlpha = 0xff;
            }
        } else {
            for (i = 0; i < 4; i++) {
                f32 px = goal->mPos.x + (f32)sGoalOffsX[goal->mType][i];
                f32 py = goal->mPos.y + (f32)sGoalOffsY[goal->mType][i];
                box = goal->mBox;
                box.add(px, py);
                goal->mPlayer[i] = FindPlayerInBox(&box, goal->mRoom, 0.0f, 0);
                if (goal->mPlayer[i] == ResolveLinkedPlayerIndex(0)) {
                    goal->mPlayerPos[i].x = goal->mPos.x + (f32)sGoalOffsX[goal->mType][i];
                    goal->mPlayerPos[i].y = goal->mPos.y + (f32)sGoalOffsY[goal->mType][i];
                    goal->mPlayerPos[i].z = 0.0f;
                    slot = i;
                    u8 ready;
                    fn_802382D0(goal->mPlayer[i], 0);
                    ready = 0;
                    for (i = 0; i < 4; i++) {
                        if (fn_802300EC(i) == true) {
                            ready++;
                        }
                    }
                    if (ready == 4) {
                        for (j = 0, i = 0; j < 4; j++) {
                            if (i == goal->mPlayer[slot]) {
                                i++;
                            }
                            if (j != slot) {
                                goal->mPlayer[j] = i;
                                goal->mPlayerPos[j].x = goal->mPos.x + (f32)sGoalOffsX[goal->mType][j];
                                goal->mPlayerPos[j].y = goal->mPos.y + (f32)sGoalOffsY[goal->mType][j];
                                goal->mPlayerPos[j].z = goal->mPos.z;
                                i++;
                            }
                            fn_80230AD4(goal->mPlayer[j]);
                            SetPlayerPoseAtPosition(goal->mPlayer[j], &goal->mPlayerPos[j], 0x3e, 0xff, -0x80, -0x80, 1);
                        }
                        goal->mStep = 0;
                        goal->mTimer = goal->frames(400);
                        goal->mState = 4;
                        gHud[0xdc] |= 0x10;
                        fn_802D7970(GetAreaManager(), 30);
                        Sound_StartBgm(gSoundMgr, 0x1000001, 1, 0);
                        fn_801365C8(gGameContext, 0);
                        pos.z = goal->mPos.z;
                        for (j = 0; j < 4; j++) {
                            if (goal->mIdleEmitA[j] != NULL) {
                                goal->mIdleEmitA[j]->becomeInvalidEmitter();
                                goal->mIdleEmitA[j] = NULL;
                            }
                            if (goal->mIdleEmitB[j] != NULL) {
                                goal->mIdleEmitB[j]->becomeInvalidEmitter();
                                goal->mIdleEmitB[j] = NULL;
                            }
                            setGoalPos(goal, pos, j);
                            goal->mRingEmitA[j] = SpawnParticleEffect(goal->mRoom, &pos, 1.0f, sGoalRingEffects[goal->mPlayer[j]][0], 1, -1, 0, 0, 1);
                            goal->mRingEmitB[j] = SpawnParticleEffect(goal->mRoom, &pos, 1.0f, sGoalRingEffects[goal->mPlayer[j]][1], 1, -1, 0, 0, 1);
                            goal->mRingEmitC[j] = SpawnParticleEffect(goal->mRoom, &pos, 1.0f, sGoalRingEffects[goal->mPlayer[j]][2], 1, 1, 0, 0, 1);
                            fn_8023EE28(j);
                        }
                        s32 n = ((GoalActorMgr*)GetActorPool())->getCount();
                        for (i = 0; i < n; i++) {
                            u8* actor = ((GoalActorMgr*)GetActorPool())->getActor(i);
                            if (actor != NULL && (*(u32*)(actor + 0x1a0) == 'BOME' || *(u32*)(actor + 0x1a0) == 'SMRI')) {
                                actor[0x11c] = 0;
                            }
                        }
                        goal->mFadeDelay = goal->frames(10);
                        goal->mFadeAlpha = 0xff;
                    }
                }
            }
        }
        break;
    }
    case 4:
    case 5:
        if (goal->mFadeDelay == 0) {
            goal->mFadeAlpha--;
            if (goal->mFadeAlpha != 0) {
                for (i = 0; i < 4; i++) {
                    if (goal->mRingEmitA[i] != NULL) {
                        goal->mRingEmitA[i]->setGlobalAlpha(goal->mFadeAlpha);
                    }
                    if (goal->mRingEmitB[i] != NULL) {
                        goal->mRingEmitB[i]->setGlobalAlpha(goal->mFadeAlpha);
                    }
                    if (goal->mRingEmitC[i] != NULL) {
                        goal->mRingEmitC[i]->setGlobalAlpha(goal->mFadeAlpha);
                    }
                }
            } else {
                for (i = 0; i < 4; i++) {
                    if (goal->mRingEmitA[i] != NULL) {
                        goal->mRingEmitA[i]->becomeInvalidEmitter();
                        goal->mRingEmitA[i] = NULL;
                    }
                    if (goal->mRingEmitB[i] != NULL) {
                        goal->mRingEmitB[i]->becomeInvalidEmitter();
                        goal->mRingEmitB[i] = NULL;
                    }
                    if (goal->mRingEmitC[i] != NULL) {
                        goal->mRingEmitC[i]->becomeInvalidEmitter();
                        goal->mRingEmitC[i] = NULL;
                    }
                }
                goal->mState = 5;
            }
        } else {
            goal->mFadeDelay--;
        }
        goal->mTimer--;
        if (goal->mTimer == 0) {
            goal->mStep++;
            goal->mTimer = goal->frames(sGoalStepTimes[goal->mStep]);
            for (i = 0; i < 4; i++) {
                if (goal->mPlayer[i] >= 0) {
                    SetPlayerPoseAtPosition(goal->mPlayer[i], &goal->mPlayerPos[i], goal->mStep + 0xdb, 0xff, -0x80, -0x80, 1);
                    if (goal->mStep == 1) {
                        PlayPlayerSoundByIndex(goal->mPlayer[i], 0x10001);
                    }
                }
            }
            goal->mTimer = goal->frames(2);
            if (goal->mStep == 13) {
                for (i = 0; i < 4; i++) {
                    if (goal->mPlayer[i] >= 0) {
                        JGeometry::TVec3f effPosA(7.0f + goal->mPlayerPos[i].x, goal->mPlayerPos[i].y - 27.0f,
                                                  goal->mPlayerPos[i].z);
                        SpawnParticleEffect(goal->mRoom, &effPosA, 1.0f, 0xcb, 1, 0, 0, 0, 1);
                        JGeometry::TVec3f effPosB(7.0f + goal->mPlayerPos[i].x, goal->mPlayerPos[i].y - 27.0f,
                                                  goal->mPlayerPos[i].z);
                        SpawnParticleEffect(goal->mRoom, &effPosB, 1.0f, 0xcc, 1, 0, 0, 0, 1);
                        PlayPlayerSoundByIndex(goal->mPlayer[i], 0x2000e);
                    }
                }
                goal->mTimer = goal->frames(130);
                goal->mState = 6;
                fn_80133B58();
            }
        } else if (goal->mTimer < goal->frames(380) && goal->mStep == 0) {
            for (i = 0; i < 4; i++) {
                if (!Players_GetField_0x454(i)) {
                    fn_80230AD4(i);
                }
            }
        }
        break;
    case 6:
        goal->mTimer--;
        if (goal->mTimer == goal->frames(70)) {
            for (i = 0; i < 4; i++) {
                if (goal->mIdleEmitA[i] != NULL) {
                    goal->mIdleEmitA[i]->becomeInvalidEmitter();
                    goal->mIdleEmitA[i] = NULL;
                }
            }
            goal->mState = 7;
        }
        break;
    case 7: {
        GOAL* actor = this;
        actor->mTimer--;
        pos.z = actor->mPos.z;
        for (i = 0; i < 4; i++) {
            setGoalPos(goal, pos, i);
            SpawnParticleEffect(actor->mRoom, &pos, 1.0f, sGoalClearEffects[actor->mPlayer[i]][0], 1, 0, 0, 0, 1);
            SpawnParticleEffect(actor->mRoom, &pos, 1.0f, sGoalClearEffects[actor->mPlayer[i]][1], 1, 0, 0, 0, 1);
            SpawnParticleEffect(actor->mRoom, &pos, 1.0f, sGoalClearEffects[actor->mPlayer[i]][2], 1, 0, 0, 0, 1);
            SpawnParticleEffect(actor->mRoom, &pos, 1.0f, sGoalClearEffects[actor->mPlayer[i]][3], 1, 0, 0, 0, 1);
        }
        actor->mFadeDelay = actor->frames(30);
        PlayPlayerSoundByIndex(0, 0x20023);
        actor->mState = 8;
        break;
    }
    case 8:
    case 9:
        this->mFadeDelay--;
        if (this->mFadeDelay == 0) {
            for (i = 0; i < 4; i++) {
                SetPlayerPoseAtPosition(this->mPlayer[i], &this->mPlayerPos[i], 0x121, 0xff, -0x80, -0x80, 1);
            }
            this->mState = 9;
        }
        this->mTimer--;
        if (this->mTimer == 0) {
            this->mState = 10;
            this->mTimer = this->frames(120);
        }
        break;
    case 10:
        this->mTimer--;
        if (this->mTimer == 0) {
            fn_801367E0(gGameContext, 10);
            GOAL_ON_END();
        }
        break;
    }

    if (this->mState >= 2 && this->mFairyCount != 0) {
        this->mFairyTimer--;
        if (this->mFairyTimer == 0) {
            JGeometry::TVec3f fairyPos(this->mPos.x + (f32)sGoalOffsX[this->mType][this->mFairySlot],
                                       this->mPos.y + (f32)sGoalOffsY[this->mType][this->mFairySlot], 0.0f);
            Actor_Spawn(GetActorPool(), 'FARY', this->mRoom, &fairyPos, 0x30);
            this->mFairyCount--;
            if (this->mFairyCount == 0) {
                Hud_ShowMessage(gHud, 0x33a, 0, gGameSharedState[SHARED_FLAG_OFFSET(0x24f)]);
            }
            this->mFairySlot++;
            if (this->mFairySlot >= 4) {
                this->mFairySlot = 0;
            }
            this->mFairyTimer = this->frames(20);
        }
    }

    this->mAnimTimer--;
    if (this->mAnimTimer == 0) {
        this->mAnimTimer = this->frames(9);
        this->mAnimFrame++;
        if (this->mAnimFrame > 2) {
            this->mAnimFrame = 0;
        }
    }

    if (this->mState >= 4) {
        f32 x = this->mPos.x + (f32)sGoalCamOffs[this->mType][0];
        f32 y = this->mPos.y + (f32)sGoalCamOffs[this->mType][1];
        u8* cam = *(u8**)(gGraphicsMgr + 0x24);
        if (cam[0x7f5] == 0) {
            cam[0x7f4] = 1;
            *(s32*)(cam + 0x7f8) = 4;
            ((JGeometry::TVec3f*)(cam + 0x7fc))->set(x, y, 0.0f);
            cam[0x7f6] = 0;
        }
    }

    if (this->mIdleDelay == 0 && this->mIdleOn == 0) {
        pos.z = this->mPos.z;
        for (i = 0; i < 4; i++) {
            setGoalPos(goal, pos, i);
            this->mIdleEmitA[i] = SpawnParticleEffect(this->mRoom, &pos, 1.0f, 0x200, 1, 0, 0, 0, 1);
            this->mIdleEmitB[i] = SpawnParticleEffect(this->mRoom, &pos, 1.0f, 0x201, 1, 0, 0, 0, 1);
        }
        this->mIdleOn = 1;
    } else {
        this->mIdleDelay--;
    }
}
#pragma opt_lifetimes reset
extern "C" void* fn_802A64E8(void* this_, short how) {
    if (this_) {
        volatile u32* slot = (volatile u32*)this_;
        s32 i = 0;
        *(void**)this_ = __vt__4GOAL;
        do {
            if (slot[0xad] != 0) {
                (*(JPAEmitterManager**)((char*)GetParticleSystem() + 0xc))->forceDeleteEmitter((JPABaseEmitter*)slot[0xad]);
            }
            if (slot[0xb1] != 0) {
                (*(JPAEmitterManager**)((char*)GetParticleSystem() + 0xc))->forceDeleteEmitter((JPABaseEmitter*)slot[0xb1]);
            }
            if (slot[0xb5] != 0) {
                (*(JPAEmitterManager**)((char*)GetParticleSystem() + 0xc))->forceDeleteEmitter((JPABaseEmitter*)slot[0xb5]);
            }
            if (slot[0xb9] != 0) {
                (*(JPAEmitterManager**)((char*)GetParticleSystem() + 0xc))->forceDeleteEmitter((JPABaseEmitter*)slot[0xb9]);
            }
            if (slot[0xbd] != 0) {
                (*(JPAEmitterManager**)((char*)GetParticleSystem() + 0xc))->forceDeleteEmitter((JPABaseEmitter*)slot[0xbd]);
            }
            i++;
            slot++;
        } while (i < 4);
#if defined(VERSION_G4SP01)
        if (fn_801365A8() == 1 && OSGetEuRgb60Mode() != 1) {
            gGraphicsMgr[0x3a] = 0;
        }
#endif
        __dt__5ActorFv(this_, 0);
        if (how > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

extern "C" void* GetAreaManager(void);
extern "C" void fn_802D752C(void*, s32);
extern "C" void fn_802D7440(void*, s32);
extern "C" void fn_8022ADE4(void);
extern "C" s32 Players_GetForceGems(s32);
extern "C" u8* gGameContext;
extern "C" f32 lbl_805407D0;
extern "C" f32 lbl_805407E0;
extern "C" f32 lbl_805407E4;
extern "C" f32 lbl_805407E8;
// Initialize the goal and count the fairies earned from active players' Force Gems.
extern "C" void Goal_Init(Goal* goal) {
    goal->mBox.x0 = -3.0f;
    goal->mBox.y0 = -3.0f;
    goal->mBox.x1 = 3.0f;
    goal->mBox.y1 = 3.0f;
    goal->mState = 0;
    goal->mVel.z = 0.0f;
    goal->mAnimTimer = goal->frames(9);
    goal->mAnimFrame = 0;

    for (s32 slot = 0; slot < 4; slot++) {
        goal->unk2A4[slot] = -1;
        goal->mPlayer[slot] = -1;
        goal->mIdleEmitA[slot] = NULL;
        goal->mIdleEmitB[slot] = NULL;
        goal->mRingEmitA[slot] = NULL;
        goal->mRingEmitB[slot] = NULL;
        goal->mRingEmitC[slot] = NULL;
        goal->mPlayerPos[slot].x = 0.0f;
        goal->mPlayerPos[slot].y = 0.0f;
        goal->mPlayerPos[slot].z = 0.0f;
    }
    goal->mFadeDelay = 0;
    goal->mIdleDelay = 0;
    goal->mIdleOn = 1;

    goal->mMode = goal->mSpawnParam & GOAL_PARAM_MASK;
    goal->mDrop = (goal->mSpawnParam >> 17) & GOAL_PARAM_MASK;
    goal->mSwitch = (goal->mSpawnParam >> 22) & GOAL_PARAM_MASK;
    goal->mType = (goal->mSpawnParam >> 12) & GOAL_PARAM_MASK;
    u8 offsetFlags = (goal->mSpawnParam >> 7) & GOAL_PARAM_MASK;
    if (offsetFlags & GOAL_OFFSET_X) {
        goal->mPos.x += 8.0f;
    }
    if (offsetFlags & GOAL_OFFSET_Y) {
        goal->mPos.y += 8.0f;
    }

    fn_802D752C(GetAreaManager(), 1);
    fn_802D7440(GetAreaManager(), 0);
    fn_8022ADE4();
    s32 totalGems = 0;

    for (s32 player = 0; player < 4; player++) {
        u32 activeBit = gGameContext[0x82] & (u8)(1 << player);
        if (((-activeBit | activeBit) >> 31) == 1) {
            totalGems += Players_GetForceGems(player);
        }
    }

    goal->mFairyCount = 0;
    goal->mFairySlot = 0;
    goal->mFairyTimer = 1;

    for (;;) {
#if defined(VERSION_G4SP01)
        if (fn_801365A8() == 1) {
            if (totalGems < GOAL_DOUBLE_GEMS_PER_FAIRY) {
                break;
            }
            totalGems -= GOAL_DOUBLE_GEMS_PER_FAIRY;
            goal->mFairyCount++;
        } else
#endif
        {
            if (totalGems < GOAL_GEMS_PER_FAIRY) {
                break;
            }
            totalGems -= GOAL_GEMS_PER_FAIRY;
            goal->mFairyCount++;
        }
    }
}


