#include "types.h"
#include "JSystem/JParticle/JPAEmitter.h"
#include "Game/ItemBase.h"
#include "Game/SinitPoolChain.h"

extern "C" void fn_802F86CC(void*, void*, void*, s32, f32, f32, DrawRec*);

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
extern "C" void fn_8030C210(void*, void*);
extern "C" u8* lbl_8053AB10;
extern "C" u8* lbl_8053AAF8;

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
        fn_802F86CC(*(void**)(lbl_8053AB10 + 0x20), (void*)&pos,
                    ((Unk802A4780ResMgr*)*(void**)(lbl_8053AAF8 + 0xa4))->vf18('SOB ', sGoalSpriteName), id, 1.0f,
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
        fn_8030C210(*(void**)(lbl_8053AB10 + 0x24), &this_->mPos);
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

struct Goal {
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
    virtual u8 v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4C();
    virtual void v50();
    virtual void v54();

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

extern "C" u8* GetActorPool(void);
extern "C" JPABaseEmitter* SpawnParticleEffect(s32 room, void* pos, f32 scale, s32 id, s32 a, s32 b, s32 c, s32 d, s32 e);
extern "C" s32 RandomInt(s32);
extern "C" s32 Actor_Spawn(void* mgr, u32 tag, s32 room, void* pos, s32 param);
extern "C" u8* ActorPool_GetByHandle(void* mgr, s32 id);
extern "C" void fn_802D8050(void* mgr, s32 id, s32 a, s32 b);
extern "C" void fn_802D7970(void* mgr, s32 a);
extern "C" s32 Game_CountActivePlayers(void* game);
extern "C" s32 fn_8022EA0C(s32 i);
extern "C" u8 fn_8023B0F4(s32 player, void* box, s32 room, s32 a, f32 f);
extern "C" s32 fn_8023AF14(void* box, s32 room, f32 f, s32 a);
extern "C" u8 fn_8023077C(void);
extern "C" void fn_802382D0(s32, s32);
extern "C" void fn_80230498(s32 i, JGeometry::TVec3f* pos, s32 a, s32 b, s32 c, s32 d, s32 e);
extern "C" void Sound_StartBgm(void*, s32, s32, s32);
extern "C" void fn_801365C8(void* game, s32 a);
extern "C" void fn_801367E0(void* game, s32 a);
extern "C" void fn_8023EE28(s32 i);
extern "C" u8 fn_802300EC(s32 i);
extern "C" void fn_80230AD4(s32 i);
extern "C" void fn_80230FD0(s32 player, s32 id);
extern "C" s32 fn_80133B58(void);
extern "C" u8 fn_80230188(s32 i);
extern "C" void fn_8043D67C(void*, s32, s32, s32);
extern "C" u8* lbl_8053AED0;
extern "C" void* gSoundMgr;
extern "C" u8 lbl_80529DEC[];
static inline void setGoalPos(Goal* goal, JGeometry::TVec3f& pos, s32 i) {
    pos.x = goal->mPos.x + (f32)sGoalOffsX[goal->mType][i];
    pos.y = goal->mPos.y + (f32)sGoalOffsY[goal->mType][i];
}

#pragma inline_max_size(100000)
#pragma inline_max_total_size(200000)
static inline void goalUpdate(Goal* this_) {
    s32 i;
    int next;
    s32 j;
    JGeometry::TVec3f pos;
    GoalBox box;

    switch (this_->mState) {
    case 0:
        switch (this_->mMode) {
        case 0:
            if (GetActorPool()[0x305c] == 1) {
                pos.z = this_->mPos.z;
                for (i = 0; i < 4; i++) {
                    setGoalPos(this_, pos, i);
                    SpawnParticleEffect(this_->mRoom, &pos, 1.0f, 0x202, 1, 0, 0, 0, 1);
                    SpawnParticleEffect(this_->mRoom, &pos, 1.0f, 0x203, 1, 0, 0, 0, 1);
                    SpawnParticleEffect(this_->mRoom, &pos, 1.0f, 0x204, 0, -4, 0, 0, 1);
                    SpawnParticleEffect(this_->mRoom, &pos, 1.0f, 0x205, 1, 0, 0, 0, 1);
                    this_->mIdleDelay = 60;
                    this_->mIdleOn = 0;
                }
                this_->mTimer = 10;
                this_->mState = 1;
            }
            break;
        case 1:
            if (this_->v34()) {
                pos.z = this_->mPos.z;
                for (i = 0; i < 4; i++) {
                    setGoalPos(this_, pos, i);
                    SpawnParticleEffect(this_->mRoom, &pos, 1.0f, 0x202, 1, 0, 0, 0, 1);
                    SpawnParticleEffect(this_->mRoom, &pos, 1.0f, 0x203, 1, 0, 0, 0, 1);
                    SpawnParticleEffect(this_->mRoom, &pos, 1.0f, 0x204, 0, -4, 0, 0, 1);
                    SpawnParticleEffect(this_->mRoom, &pos, 1.0f, 0x205, 1, 0, 0, 0, 1);
                    this_->mIdleDelay = 60;
                    this_->mIdleOn = 0;
                }
                this_->mTimer = 10;
                this_->mState = 1;
            }
            break;
        case 2:
            pos.z = this_->mPos.z;
            for (i = 0; i < 4; i++) {
                setGoalPos(this_, pos, i);
                SpawnParticleEffect(this_->mRoom, &pos, 1.0f, 0x202, 1, 0, 0, 0, 1);
                SpawnParticleEffect(this_->mRoom, &pos, 1.0f, 0x203, 1, 0, 0, 0, 1);
                SpawnParticleEffect(this_->mRoom, &pos, 1.0f, 0x204, 0, -4, 0, 0, 1);
                SpawnParticleEffect(this_->mRoom, &pos, 1.0f, 0x205, 1, 0, 0, 0, 1);
                this_->mIdleDelay = 60;
                this_->mIdleOn = 0;
            }
            this_->mTimer = 10;
            this_->mState = 1;
            break;
        }
        break;
    case 1:
        this_->v54();
        this_->mTimer--;
        if (this_->mTimer == 0) {
            if (this_->mDrop != 0 && lbl_8053AAF8[0x7e] == 1) {
                s32 r = RandomInt(100);
                u32 tag = 'CRTL';
                s32 param = 0;
                if (r < 33) {
                    tag = 'RUPY';
                    param = 0x1c0007;
                } else if (r < 66) {
                    tag = 'HBMB';
                    param = 9;
                }
                JGeometry::TVec3f dropPos(this_->mPos.x + sGoalDropX[this_->mType],
                                          this_->mPos.y + sGoalDropY[this_->mType], 300.0f + this_->mPos.z);
                s32 id = Actor_Spawn(GetActorPool(), tag, this_->mRoom, &dropPos, param);
                if (tag == 'HBMB') {
                    u8* bomb = ActorPool_GetByHandle(GetActorPool(), id);
                    if (bomb != NULL) {
                        JGeometry::TVec3f vel(0.0f, 0.0f, -0.1f);
                        *(JGeometry::TVec3f*)(bomb + 0x3c) = vel;
                    }
                }
            }
            fn_802D8050(GetAreaManager(), this_->mSwitch, 1, 0xff);
            this_->mState = 2;
            this_->mFairyTimer = 230;
            this_->mTimer = 300;
        }
        break;
    case 2:
        this_->v54();
        this_->mTimer--;
        if (this_->mTimer == 0) {
            this_->mState = 3;
        }
        break;
    case 3: {
        this_->v54();
        u8 count = 0;
        pos.z = this_->mPos.z;
        if (lbl_8053AAF8[0x7e] == 1) {
            int k;
            u8 found[4];
            u8 num = Game_CountActivePlayers(lbl_8053AAF8);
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
                    if (fn_8023B0F4(fn_8022EA0C(j), &box, this_->mRoom, 0, 0.0f)) {
                        this_->mPlayer[i] = fn_8022EA0C(j);
                        found[fn_8022EA0C(j)] = 1;
                        setGoalPos(this_, this_->mPlayerPos[i], i);
                        this_->mPlayerPos[i].z = 0.0f;
                        count++;
                        break;
                    }
                }
            }
            if (num == count && fn_8023077C()) {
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
                for (i = 0; i < 4; i++) {
                    s32 player = this_->mPlayer[i];
                    u32 bit = lbl_8053AAF8[0x82] & (u8)(1 << player);
                    if (((-bit | bit) >> 31) == 1) {
                        fn_802382D0(player, 0);
                    }
                    fn_80230498(this_->mPlayer[i], &this_->mPlayerPos[i], 0x3e, 0xff, -0x80, -0x80, 1);
                }
                this_->mStep = 0;
                this_->mTimer = 400;
                this_->mState = 4;
                lbl_8053AED0[0xdc] |= 0x10;
                fn_802D7970(GetAreaManager(), 30);
                Sound_StartBgm(gSoundMgr, 0x1000001, 1, 0);
                fn_801365C8(lbl_8053AAF8, 0);
                pos.z = this_->mPos.z;
                for (i = 0; i < 4; i++) {
                    if (this_->mIdleEmitA[i] != NULL) {
                        this_->mIdleEmitA[i]->becomeInvalidEmitter();
                        this_->mIdleEmitA[i] = NULL;
                    }
                    if (this_->mIdleEmitB[i] != NULL) {
                        this_->mIdleEmitB[i]->becomeInvalidEmitter();
                        this_->mIdleEmitB[i] = NULL;
                    }
                    setGoalPos(this_, pos, i);
                    this_->mRingEmitA[i] = SpawnParticleEffect(this_->mRoom, &pos, 1.0f, sGoalRingEffects[this_->mPlayer[i]][0], 1, 0, 0, 0, 1);
                    this_->mRingEmitB[i] = SpawnParticleEffect(this_->mRoom, &pos, 1.0f, sGoalRingEffects[this_->mPlayer[i]][1], 1, 0, 0, 0, 1);
                    this_->mRingEmitC[i] = SpawnParticleEffect(this_->mRoom, &pos, 1.0f, sGoalRingEffects[this_->mPlayer[i]][2], 1, 0, 0, 0, 1);
                    fn_8023EE28(i);
                }
                s32 n = ((GoalActorMgr*)GetActorPool())->getCount();
                for (i = 0; i < n; i++) {
                    u8* actor = ((GoalActorMgr*)GetActorPool())->getActor(i);
                    if (actor != NULL && (*(u32*)(actor + 0x1a0) == 'BOME' || *(u32*)(actor + 0x1a0) == 'SMRI')) {
                        actor[0x11c] = 0;
                    }
                }
                this_->mFadeDelay = 10;
                this_->mFadeAlpha = 0xff;
            }
        } else {
            for (i = 0; i < 4; i++) {
                f32 px = this_->mPos.x + (f32)sGoalOffsX[this_->mType][i];
                f32 py = this_->mPos.y + (f32)sGoalOffsY[this_->mType][i];
                box = this_->mBox;
                box.add(px, py);
                this_->mPlayer[i] = fn_8023AF14(&box, this_->mRoom, 0.0f, 0);
                if (this_->mPlayer[i] == fn_8022EA0C(0)) {
                    setGoalPos(this_, this_->mPlayerPos[i], i);
                    this_->mPlayerPos[i].z = 0.0f;
                    u8 ready;
                    u8 slot = i;
                    fn_802382D0(this_->mPlayer[i], 0);
                    ready = 0;
                    for (i = 0; i < 4; i++) {
                        if (fn_802300EC(i) == 1) {
                            ready++;
                        }
                    }
                    if (ready == 4) {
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
                            fn_80230498(this_->mPlayer[j], &this_->mPlayerPos[j], 0x3e, 0xff, -0x80, -0x80, 1);
                        }
                        this_->mStep = 0;
                        this_->mTimer = 400;
                        this_->mState = 4;
                        lbl_8053AED0[0xdc] |= 0x10;
                        fn_802D7970(GetAreaManager(), 30);
                        Sound_StartBgm(gSoundMgr, 0x1000001, 1, 0);
                        fn_801365C8(lbl_8053AAF8, 0);
                        pos.z = this_->mPos.z;
                        for (j = 0; j < 4; j++) {
                            if (this_->mIdleEmitA[j] != NULL) {
                                this_->mIdleEmitA[j]->becomeInvalidEmitter();
                                this_->mIdleEmitA[j] = NULL;
                            }
                            if (this_->mIdleEmitB[j] != NULL) {
                                this_->mIdleEmitB[j]->becomeInvalidEmitter();
                                this_->mIdleEmitB[j] = NULL;
                            }
                            setGoalPos(this_, pos, j);
                            this_->mRingEmitA[j] = SpawnParticleEffect(this_->mRoom, &pos, 1.0f, sGoalRingEffects[this_->mPlayer[j]][0], 1, -1, 0, 0, 1);
                            this_->mRingEmitB[j] = SpawnParticleEffect(this_->mRoom, &pos, 1.0f, sGoalRingEffects[this_->mPlayer[j]][1], 1, -1, 0, 0, 1);
                            this_->mRingEmitC[j] = SpawnParticleEffect(this_->mRoom, &pos, 1.0f, sGoalRingEffects[this_->mPlayer[j]][2], 1, 1, 0, 0, 1);
                            fn_8023EE28(j);
                        }
                        s32 n = ((GoalActorMgr*)GetActorPool())->getCount();
                        for (i = 0; i < n; i++) {
                            u8* actor = ((GoalActorMgr*)GetActorPool())->getActor(i);
                            if (actor != NULL && (*(u32*)(actor + 0x1a0) == 'BOME' || *(u32*)(actor + 0x1a0) == 'SMRI')) {
                                actor[0x11c] = 0;
                            }
                        }
                        this_->mFadeDelay = 10;
                        this_->mFadeAlpha = 0xff;
                    }
                }
            }
        }
        break;
    }
    case 4:
    case 5:
        if (this_->mFadeDelay == 0) {
            this_->mFadeAlpha--;
            if (this_->mFadeAlpha != 0) {
                for (i = 0; i < 4; i++) {
                    if (this_->mRingEmitA[i] != NULL) {
                        this_->mRingEmitA[i]->setGlobalAlpha(this_->mFadeAlpha);
                    }
                    if (this_->mRingEmitB[i] != NULL) {
                        this_->mRingEmitB[i]->setGlobalAlpha(this_->mFadeAlpha);
                    }
                    if (this_->mRingEmitC[i] != NULL) {
                        this_->mRingEmitC[i]->setGlobalAlpha(this_->mFadeAlpha);
                    }
                }
            } else {
                for (i = 0; i < 4; i++) {
                    if (this_->mRingEmitA[i] != NULL) {
                        this_->mRingEmitA[i]->becomeInvalidEmitter();
                        this_->mRingEmitA[i] = NULL;
                    }
                    if (this_->mRingEmitB[i] != NULL) {
                        this_->mRingEmitB[i]->becomeInvalidEmitter();
                        this_->mRingEmitB[i] = NULL;
                    }
                    if (this_->mRingEmitC[i] != NULL) {
                        this_->mRingEmitC[i]->becomeInvalidEmitter();
                        this_->mRingEmitC[i] = NULL;
                    }
                }
                this_->mState = 5;
            }
        } else {
            this_->mFadeDelay--;
        }
        this_->mTimer--;
        if (this_->mTimer == 0) {
            this_->mStep++;
            this_->mTimer = sGoalStepTimes[this_->mStep];
            for (i = 0; i < 4; i++) {
                if (this_->mPlayer[i] >= 0) {
                    fn_80230498(this_->mPlayer[i], &this_->mPlayerPos[i], this_->mStep + 0xdb, 0xff, -0x80, -0x80, 1);
                    if (this_->mStep == 1) {
                        fn_80230FD0(this_->mPlayer[i], 0x10001);
                    }
                }
            }
            this_->mTimer = 2;
            if (this_->mStep == 13) {
                for (i = 0; i < 4; i++) {
                    if (this_->mPlayer[i] >= 0) {
                        JGeometry::TVec3f effPosA(7.0f + this_->mPlayerPos[i].x, this_->mPlayerPos[i].y - 27.0f,
                                                  this_->mPlayerPos[i].z);
                        SpawnParticleEffect(this_->mRoom, &effPosA, 1.0f, 0xcb, 1, 0, 0, 0, 1);
                        JGeometry::TVec3f effPosB(7.0f + this_->mPlayerPos[i].x, this_->mPlayerPos[i].y - 27.0f,
                                                  this_->mPlayerPos[i].z);
                        SpawnParticleEffect(this_->mRoom, &effPosB, 1.0f, 0xcc, 1, 0, 0, 0, 1);
                        fn_80230FD0(this_->mPlayer[i], 0x2000e);
                    }
                }
                this_->mTimer = 130;
                this_->mState = 6;
                fn_80133B58();
            }
        } else if (this_->mTimer < 380 && this_->mStep == 0) {
            for (i = 0; i < 4; i++) {
                if (!fn_80230188(i)) {
                    fn_80230AD4(i);
                }
            }
        }
        break;
    case 6:
        this_->mTimer--;
        if (this_->mTimer == 70) {
            for (i = 0; i < 4; i++) {
                if (this_->mIdleEmitA[i] != NULL) {
                    this_->mIdleEmitA[i]->becomeInvalidEmitter();
                    this_->mIdleEmitA[i] = NULL;
                }
            }
            this_->mState = 7;
        }
        break;
    case 7:
        this_->mTimer--;
        pos.z = this_->mPos.z;
        for (i = 0; i < 4; i++) {
            setGoalPos(this_, pos, i);
            SpawnParticleEffect(this_->mRoom, &pos, 1.0f, sGoalClearEffects[this_->mPlayer[i]][0], 1, 0, 0, 0, 1);
            SpawnParticleEffect(this_->mRoom, &pos, 1.0f, sGoalClearEffects[this_->mPlayer[i]][1], 1, 0, 0, 0, 1);
            SpawnParticleEffect(this_->mRoom, &pos, 1.0f, sGoalClearEffects[this_->mPlayer[i]][2], 1, 0, 0, 0, 1);
            SpawnParticleEffect(this_->mRoom, &pos, 1.0f, sGoalClearEffects[this_->mPlayer[i]][3], 1, 0, 0, 0, 1);
        }
        this_->mFadeDelay = 30;
        fn_80230FD0(0, 0x20023);
        this_->mState = 8;
        break;
    case 8:
    case 9:
        this_->mFadeDelay--;
        if (this_->mFadeDelay == 0) {
            for (i = 0; i < 4; i++) {
                fn_80230498(this_->mPlayer[i], &this_->mPlayerPos[i], 0x121, 0xff, -0x80, -0x80, 1);
            }
            this_->mState = 9;
        }
        this_->mTimer--;
        if (this_->mTimer == 0) {
            this_->mState = 10;
            this_->mTimer = 120;
        }
        break;
    case 10:
        this_->mTimer--;
        if (this_->mTimer == 0) {
            fn_801367E0(lbl_8053AAF8, 10);
        }
        break;
    }

    if (this_->mState >= 2 && this_->mFairyCount != 0) {
        this_->mFairyTimer--;
        if (this_->mFairyTimer == 0) {
            JGeometry::TVec3f fairyPos(this_->mPos.x + (f32)sGoalOffsX[this_->mType][this_->mFairySlot],
                                       this_->mPos.y + (f32)sGoalOffsY[this_->mType][this_->mFairySlot], 0.0f);
            Actor_Spawn(GetActorPool(), 'FARY', this_->mRoom, &fairyPos, 0x30);
            this_->mFairyCount--;
            if (this_->mFairyCount == 0) {
                fn_8043D67C(lbl_8053AED0, 0x33a, 0, lbl_80529DEC[0x24f]);
            }
            this_->mFairySlot++;
            if (this_->mFairySlot >= 4) {
                this_->mFairySlot = 0;
            }
            this_->mFairyTimer = 20;
        }
    }

    this_->mAnimTimer--;
    if (this_->mAnimTimer == 0) {
        this_->mAnimTimer = 9;
        this_->mAnimFrame++;
        if (this_->mAnimFrame > 2) {
            this_->mAnimFrame = 0;
        }
    }

    if (this_->mState >= 4) {
        f32 x = this_->mPos.x + (f32)sGoalCamOffs[this_->mType][0];
        f32 y = this_->mPos.y + (f32)sGoalCamOffs[this_->mType][1];
        u8* cam = *(u8**)(lbl_8053AB10 + 0x24);
        if (cam[0x7f5] == 0) {
            cam[0x7f4] = 1;
            *(s32*)(cam + 0x7f8) = 4;
            ((JGeometry::TVec3f*)(cam + 0x7fc))->set(x, y, 0.0f);
            cam[0x7f6] = 0;
        }
    }

    if (this_->mIdleDelay == 0 && this_->mIdleOn == 0) {
        pos.z = this_->mPos.z;
        for (i = 0; i < 4; i++) {
            setGoalPos(this_, pos, i);
            this_->mIdleEmitA[i] = SpawnParticleEffect(this_->mRoom, &pos, 1.0f, 0x200, 1, 0, 0, 0, 1);
            this_->mIdleEmitB[i] = SpawnParticleEffect(this_->mRoom, &pos, 1.0f, 0x201, 1, 0, 0, 0, 1);
        }
        this_->mIdleOn = 1;
    } else {
        this_->mIdleDelay--;
    }
}
#pragma inline_max_total_size reset
#pragma inline_max_size reset

extern "C" void fn_802A4A4C(Goal* this_) {
    s32 i;
    int next;
    s32 j;
    JGeometry::TVec3f pos;
    GoalBox box;

    switch (this_->mState) {
    case 0:
        switch (this_->mMode) {
        case 0:
            if (GetActorPool()[0x305c] == 1) {
                pos.z = this_->mPos.z;
                for (i = 0; i < 4; i++) {
                    setGoalPos(this_, pos, i);
                    SpawnParticleEffect(this_->mRoom, &pos, 1.0f, 0x202, 1, 0, 0, 0, 1);
                    SpawnParticleEffect(this_->mRoom, &pos, 1.0f, 0x203, 1, 0, 0, 0, 1);
                    SpawnParticleEffect(this_->mRoom, &pos, 1.0f, 0x204, 0, -4, 0, 0, 1);
                    SpawnParticleEffect(this_->mRoom, &pos, 1.0f, 0x205, 1, 0, 0, 0, 1);
                    this_->mIdleDelay = 60;
                    this_->mIdleOn = 0;
                }
                this_->mTimer = 10;
                this_->mState = 1;
            }
            break;
        case 1:
            if (this_->v34()) {
                pos.z = this_->mPos.z;
                for (i = 0; i < 4; i++) {
                    setGoalPos(this_, pos, i);
                    SpawnParticleEffect(this_->mRoom, &pos, 1.0f, 0x202, 1, 0, 0, 0, 1);
                    SpawnParticleEffect(this_->mRoom, &pos, 1.0f, 0x203, 1, 0, 0, 0, 1);
                    SpawnParticleEffect(this_->mRoom, &pos, 1.0f, 0x204, 0, -4, 0, 0, 1);
                    SpawnParticleEffect(this_->mRoom, &pos, 1.0f, 0x205, 1, 0, 0, 0, 1);
                    this_->mIdleDelay = 60;
                    this_->mIdleOn = 0;
                }
                this_->mTimer = 10;
                this_->mState = 1;
            }
            break;
        case 2:
            pos.z = this_->mPos.z;
            for (i = 0; i < 4; i++) {
                setGoalPos(this_, pos, i);
                SpawnParticleEffect(this_->mRoom, &pos, 1.0f, 0x202, 1, 0, 0, 0, 1);
                SpawnParticleEffect(this_->mRoom, &pos, 1.0f, 0x203, 1, 0, 0, 0, 1);
                SpawnParticleEffect(this_->mRoom, &pos, 1.0f, 0x204, 0, -4, 0, 0, 1);
                SpawnParticleEffect(this_->mRoom, &pos, 1.0f, 0x205, 1, 0, 0, 0, 1);
                this_->mIdleDelay = 60;
                this_->mIdleOn = 0;
            }
            this_->mTimer = 10;
            this_->mState = 1;
            break;
        }
        break;
    case 1:
        this_->v54();
        this_->mTimer--;
        if (this_->mTimer == 0) {
            if (this_->mDrop != 0 && lbl_8053AAF8[0x7e] == 1) {
                s32 r = RandomInt(100);
                u32 tag = 'CRTL';
                s32 param = 0;
                if (r < 33) {
                    tag = 'RUPY';
                    param = 0x1c0007;
                } else if (r < 66) {
                    tag = 'HBMB';
                    param = 9;
                }
                JGeometry::TVec3f dropPos(this_->mPos.x + sGoalDropX[this_->mType],
                                          this_->mPos.y + sGoalDropY[this_->mType], 300.0f + this_->mPos.z);
                s32 id = Actor_Spawn(GetActorPool(), tag, this_->mRoom, &dropPos, param);
                if (tag == 'HBMB') {
                    u8* bomb = ActorPool_GetByHandle(GetActorPool(), id);
                    if (bomb != NULL) {
                        JGeometry::TVec3f vel(0.0f, 0.0f, -0.1f);
                        *(JGeometry::TVec3f*)(bomb + 0x3c) = vel;
                    }
                }
            }
            fn_802D8050(GetAreaManager(), this_->mSwitch, 1, 0xff);
            this_->mState = 2;
            this_->mFairyTimer = 230;
            this_->mTimer = 300;
        }
        break;
    case 2:
        this_->v54();
        this_->mTimer--;
        if (this_->mTimer == 0) {
            this_->mState = 3;
        }
        break;
    case 3: {
        this_->v54();
        u8 count = 0;
        pos.z = this_->mPos.z;
        if (lbl_8053AAF8[0x7e] == 1) {
            int k;
            u8 found[4];
            u8 num = Game_CountActivePlayers(lbl_8053AAF8);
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
                    if (fn_8023B0F4(fn_8022EA0C(j), &box, this_->mRoom, 0, 0.0f)) {
                        this_->mPlayer[i] = fn_8022EA0C(j);
                        found[fn_8022EA0C(j)] = 1;
                        setGoalPos(this_, this_->mPlayerPos[i], i);
                        this_->mPlayerPos[i].z = 0.0f;
                        count++;
                        break;
                    }
                }
            }
            if (num == count && fn_8023077C()) {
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
                for (i = 0; i < 4; i++) {
                    s32 player = this_->mPlayer[i];
                    u32 bit = lbl_8053AAF8[0x82] & (u8)(1 << player);
                    if (((-bit | bit) >> 31) == 1) {
                        fn_802382D0(player, 0);
                    }
                    fn_80230498(this_->mPlayer[i], &this_->mPlayerPos[i], 0x3e, 0xff, -0x80, -0x80, 1);
                }
                this_->mStep = 0;
                this_->mTimer = 400;
                this_->mState = 4;
                lbl_8053AED0[0xdc] |= 0x10;
                fn_802D7970(GetAreaManager(), 30);
                Sound_StartBgm(gSoundMgr, 0x1000001, 1, 0);
                fn_801365C8(lbl_8053AAF8, 0);
                pos.z = this_->mPos.z;
                for (i = 0; i < 4; i++) {
                    if (this_->mIdleEmitA[i] != NULL) {
                        this_->mIdleEmitA[i]->becomeInvalidEmitter();
                        this_->mIdleEmitA[i] = NULL;
                    }
                    if (this_->mIdleEmitB[i] != NULL) {
                        this_->mIdleEmitB[i]->becomeInvalidEmitter();
                        this_->mIdleEmitB[i] = NULL;
                    }
                    setGoalPos(this_, pos, i);
                    this_->mRingEmitA[i] = SpawnParticleEffect(this_->mRoom, &pos, 1.0f, sGoalRingEffects[this_->mPlayer[i]][0], 1, 0, 0, 0, 1);
                    this_->mRingEmitB[i] = SpawnParticleEffect(this_->mRoom, &pos, 1.0f, sGoalRingEffects[this_->mPlayer[i]][1], 1, 0, 0, 0, 1);
                    this_->mRingEmitC[i] = SpawnParticleEffect(this_->mRoom, &pos, 1.0f, sGoalRingEffects[this_->mPlayer[i]][2], 1, 0, 0, 0, 1);
                    fn_8023EE28(i);
                }
                s32 n = ((GoalActorMgr*)GetActorPool())->getCount();
                for (i = 0; i < n; i++) {
                    u8* actor = ((GoalActorMgr*)GetActorPool())->getActor(i);
                    if (actor != NULL && (*(u32*)(actor + 0x1a0) == 'BOME' || *(u32*)(actor + 0x1a0) == 'SMRI')) {
                        actor[0x11c] = 0;
                    }
                }
                this_->mFadeDelay = 10;
                this_->mFadeAlpha = 0xff;
            }
        } else {
            for (i = 0; i < 4; i++) {
                f32 px = this_->mPos.x + (f32)sGoalOffsX[this_->mType][i];
                f32 py = this_->mPos.y + (f32)sGoalOffsY[this_->mType][i];
                box = this_->mBox;
                box.add(px, py);
                this_->mPlayer[i] = fn_8023AF14(&box, this_->mRoom, 0.0f, 0);
                if (this_->mPlayer[i] == fn_8022EA0C(0)) {
                    setGoalPos(this_, this_->mPlayerPos[i], i);
                    this_->mPlayerPos[i].z = 0.0f;
                    u8 ready;
                    u8 slot = i;
                    fn_802382D0(this_->mPlayer[i], 0);
                    ready = 0;
                    for (i = 0; i < 4; i++) {
                        if (fn_802300EC(i) == 1) {
                            ready++;
                        }
                    }
                    if (ready == 4) {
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
                            fn_80230498(this_->mPlayer[j], &this_->mPlayerPos[j], 0x3e, 0xff, -0x80, -0x80, 1);
                        }
                        this_->mStep = 0;
                        this_->mTimer = 400;
                        this_->mState = 4;
                        lbl_8053AED0[0xdc] |= 0x10;
                        fn_802D7970(GetAreaManager(), 30);
                        Sound_StartBgm(gSoundMgr, 0x1000001, 1, 0);
                        fn_801365C8(lbl_8053AAF8, 0);
                        pos.z = this_->mPos.z;
                        for (j = 0; j < 4; j++) {
                            if (this_->mIdleEmitA[j] != NULL) {
                                this_->mIdleEmitA[j]->becomeInvalidEmitter();
                                this_->mIdleEmitA[j] = NULL;
                            }
                            if (this_->mIdleEmitB[j] != NULL) {
                                this_->mIdleEmitB[j]->becomeInvalidEmitter();
                                this_->mIdleEmitB[j] = NULL;
                            }
                            setGoalPos(this_, pos, j);
                            this_->mRingEmitA[j] = SpawnParticleEffect(this_->mRoom, &pos, 1.0f, sGoalRingEffects[this_->mPlayer[j]][0], 1, -1, 0, 0, 1);
                            this_->mRingEmitB[j] = SpawnParticleEffect(this_->mRoom, &pos, 1.0f, sGoalRingEffects[this_->mPlayer[j]][1], 1, -1, 0, 0, 1);
                            this_->mRingEmitC[j] = SpawnParticleEffect(this_->mRoom, &pos, 1.0f, sGoalRingEffects[this_->mPlayer[j]][2], 1, 1, 0, 0, 1);
                            fn_8023EE28(j);
                        }
                        s32 n = ((GoalActorMgr*)GetActorPool())->getCount();
                        for (i = 0; i < n; i++) {
                            u8* actor = ((GoalActorMgr*)GetActorPool())->getActor(i);
                            if (actor != NULL && (*(u32*)(actor + 0x1a0) == 'BOME' || *(u32*)(actor + 0x1a0) == 'SMRI')) {
                                actor[0x11c] = 0;
                            }
                        }
                        this_->mFadeDelay = 10;
                        this_->mFadeAlpha = 0xff;
                    }
                }
            }
        }
        break;
    }
    case 4:
    case 5:
        if (this_->mFadeDelay == 0) {
            this_->mFadeAlpha--;
            if (this_->mFadeAlpha != 0) {
                for (i = 0; i < 4; i++) {
                    if (this_->mRingEmitA[i] != NULL) {
                        this_->mRingEmitA[i]->setGlobalAlpha(this_->mFadeAlpha);
                    }
                    if (this_->mRingEmitB[i] != NULL) {
                        this_->mRingEmitB[i]->setGlobalAlpha(this_->mFadeAlpha);
                    }
                    if (this_->mRingEmitC[i] != NULL) {
                        this_->mRingEmitC[i]->setGlobalAlpha(this_->mFadeAlpha);
                    }
                }
            } else {
                for (i = 0; i < 4; i++) {
                    if (this_->mRingEmitA[i] != NULL) {
                        this_->mRingEmitA[i]->becomeInvalidEmitter();
                        this_->mRingEmitA[i] = NULL;
                    }
                    if (this_->mRingEmitB[i] != NULL) {
                        this_->mRingEmitB[i]->becomeInvalidEmitter();
                        this_->mRingEmitB[i] = NULL;
                    }
                    if (this_->mRingEmitC[i] != NULL) {
                        this_->mRingEmitC[i]->becomeInvalidEmitter();
                        this_->mRingEmitC[i] = NULL;
                    }
                }
                this_->mState = 5;
            }
        } else {
            this_->mFadeDelay--;
        }
        this_->mTimer--;
        if (this_->mTimer == 0) {
            this_->mStep++;
            this_->mTimer = sGoalStepTimes[this_->mStep];
            for (i = 0; i < 4; i++) {
                if (this_->mPlayer[i] >= 0) {
                    fn_80230498(this_->mPlayer[i], &this_->mPlayerPos[i], this_->mStep + 0xdb, 0xff, -0x80, -0x80, 1);
                    if (this_->mStep == 1) {
                        fn_80230FD0(this_->mPlayer[i], 0x10001);
                    }
                }
            }
            this_->mTimer = 2;
            if (this_->mStep == 13) {
                for (i = 0; i < 4; i++) {
                    if (this_->mPlayer[i] >= 0) {
                        JGeometry::TVec3f effPosA(7.0f + this_->mPlayerPos[i].x, this_->mPlayerPos[i].y - 27.0f,
                                                  this_->mPlayerPos[i].z);
                        SpawnParticleEffect(this_->mRoom, &effPosA, 1.0f, 0xcb, 1, 0, 0, 0, 1);
                        JGeometry::TVec3f effPosB(7.0f + this_->mPlayerPos[i].x, this_->mPlayerPos[i].y - 27.0f,
                                                  this_->mPlayerPos[i].z);
                        SpawnParticleEffect(this_->mRoom, &effPosB, 1.0f, 0xcc, 1, 0, 0, 0, 1);
                        fn_80230FD0(this_->mPlayer[i], 0x2000e);
                    }
                }
                this_->mTimer = 130;
                this_->mState = 6;
                fn_80133B58();
            }
        } else if (this_->mTimer < 380 && this_->mStep == 0) {
            for (i = 0; i < 4; i++) {
                if (!fn_80230188(i)) {
                    fn_80230AD4(i);
                }
            }
        }
        break;
    case 6:
        this_->mTimer--;
        if (this_->mTimer == 70) {
            for (i = 0; i < 4; i++) {
                if (this_->mIdleEmitA[i] != NULL) {
                    this_->mIdleEmitA[i]->becomeInvalidEmitter();
                    this_->mIdleEmitA[i] = NULL;
                }
            }
            this_->mState = 7;
        }
        break;
    case 7:
        this_->mTimer--;
        pos.z = this_->mPos.z;
        for (i = 0; i < 4; i++) {
            setGoalPos(this_, pos, i);
            SpawnParticleEffect(this_->mRoom, &pos, 1.0f, sGoalClearEffects[this_->mPlayer[i]][0], 1, 0, 0, 0, 1);
            SpawnParticleEffect(this_->mRoom, &pos, 1.0f, sGoalClearEffects[this_->mPlayer[i]][1], 1, 0, 0, 0, 1);
            SpawnParticleEffect(this_->mRoom, &pos, 1.0f, sGoalClearEffects[this_->mPlayer[i]][2], 1, 0, 0, 0, 1);
            SpawnParticleEffect(this_->mRoom, &pos, 1.0f, sGoalClearEffects[this_->mPlayer[i]][3], 1, 0, 0, 0, 1);
        }
        this_->mFadeDelay = 30;
        fn_80230FD0(0, 0x20023);
        this_->mState = 8;
        break;
    case 8:
    case 9:
        this_->mFadeDelay--;
        if (this_->mFadeDelay == 0) {
            for (i = 0; i < 4; i++) {
                fn_80230498(this_->mPlayer[i], &this_->mPlayerPos[i], 0x121, 0xff, -0x80, -0x80, 1);
            }
            this_->mState = 9;
        }
        this_->mTimer--;
        if (this_->mTimer == 0) {
            this_->mState = 10;
            this_->mTimer = 120;
        }
        break;
    case 10:
        this_->mTimer--;
        if (this_->mTimer == 0) {
            fn_801367E0(lbl_8053AAF8, 10);
        }
        break;
    }

    if (this_->mState >= 2 && this_->mFairyCount != 0) {
        this_->mFairyTimer--;
        if (this_->mFairyTimer == 0) {
            JGeometry::TVec3f fairyPos(this_->mPos.x + (f32)sGoalOffsX[this_->mType][this_->mFairySlot],
                                       this_->mPos.y + (f32)sGoalOffsY[this_->mType][this_->mFairySlot], 0.0f);
            Actor_Spawn(GetActorPool(), 'FARY', this_->mRoom, &fairyPos, 0x30);
            this_->mFairyCount--;
            if (this_->mFairyCount == 0) {
                fn_8043D67C(lbl_8053AED0, 0x33a, 0, lbl_80529DEC[0x24f]);
            }
            this_->mFairySlot++;
            if (this_->mFairySlot >= 4) {
                this_->mFairySlot = 0;
            }
            this_->mFairyTimer = 20;
        }
    }

    this_->mAnimTimer--;
    if (this_->mAnimTimer == 0) {
        this_->mAnimTimer = 9;
        this_->mAnimFrame++;
        if (this_->mAnimFrame > 2) {
            this_->mAnimFrame = 0;
        }
    }

    if (this_->mState >= 4) {
        f32 x = this_->mPos.x + (f32)sGoalCamOffs[this_->mType][0];
        f32 y = this_->mPos.y + (f32)sGoalCamOffs[this_->mType][1];
        u8* cam = *(u8**)(lbl_8053AB10 + 0x24);
        if (cam[0x7f5] == 0) {
            cam[0x7f4] = 1;
            *(s32*)(cam + 0x7f8) = 4;
            ((JGeometry::TVec3f*)(cam + 0x7fc))->set(x, y, 0.0f);
            cam[0x7f6] = 0;
        }
    }

    if (this_->mIdleDelay == 0 && this_->mIdleOn == 0) {
        pos.z = this_->mPos.z;
        for (i = 0; i < 4; i++) {
            setGoalPos(this_, pos, i);
            this_->mIdleEmitA[i] = SpawnParticleEffect(this_->mRoom, &pos, 1.0f, 0x200, 1, 0, 0, 0, 1);
            this_->mIdleEmitB[i] = SpawnParticleEffect(this_->mRoom, &pos, 1.0f, 0x201, 1, 0, 0, 0, 1);
        }
        this_->mIdleOn = 1;
    } else {
        this_->mIdleDelay--;
    }
}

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
extern "C" s32 fn_80236228(s32);
extern "C" u8* lbl_8053AAF8;
extern "C" f32 lbl_805407D0;
extern "C" f32 lbl_805407E0;
extern "C" f32 lbl_805407E4;
extern "C" f32 lbl_805407E8;
extern "C" void fn_802A6600(Goal* this_) {
    this_->mBox.x0 = -3.0f;
    this_->mBox.y0 = -3.0f;
    this_->mBox.x1 = 3.0f;
    this_->mBox.y1 = 3.0f;
    this_->mState = 0;
    this_->mVel.z = 0.0f;
    this_->mAnimTimer = 9;
    this_->mAnimFrame = 0;
    for (s32 i = 0; i < 4; i++) {
        this_->unk2A4[i] = -1;
        this_->mPlayer[i] = -1;
        this_->mIdleEmitA[i] = NULL;
        this_->mIdleEmitB[i] = NULL;
        this_->mRingEmitA[i] = NULL;
        this_->mRingEmitB[i] = NULL;
        this_->mRingEmitC[i] = NULL;
        this_->mPlayerPos[i].x = 0.0f;
        this_->mPlayerPos[i].y = 0.0f;
        this_->mPlayerPos[i].z = 0.0f;
    }
    this_->mFadeDelay = 0;
    this_->mIdleDelay = 0;
    this_->mIdleOn = 1;
    this_->mMode = this_->mSpawnParam & 0x1f;
    this_->mDrop = (this_->mSpawnParam >> 17) & 0x1f;
    this_->mSwitch = (this_->mSpawnParam >> 22) & 0x1f;
    this_->mType = (this_->mSpawnParam >> 12) & 0x1f;
    u8 offset = (this_->mSpawnParam >> 7) & 0x1f;
    if (offset & 1) {
        this_->mPos.x += 8.0f;
    }
    if (offset & 2) {
        this_->mPos.y += 8.0f;
    }
    fn_802D752C(GetAreaManager(), 1);
    fn_802D7440(GetAreaManager(), 0);
    fn_8022ADE4();
    s32 total = 0;
    for (s32 j = 0; j < 4; j++) {
        u32 bit = lbl_8053AAF8[0x82] & (u8)(1 << j);
        if (((-bit | bit) >> 31) == 1) {
            total += fn_80236228(j);
        }
    }
    this_->mFairyCount = 0;
    this_->mFairySlot = 0;
    this_->mFairyTimer = 1;
    for (;;) {
        if (total < 1000) {
            break;
        }
        total -= 1000;
        this_->mFairyCount++;
    }
}


