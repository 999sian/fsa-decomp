// WIND_80106ADC: .text 0x80106ADC-0x80107360 (actor WIND)
// NOTE: all functions match except fn_80106EE0 (fmadds result registers f0/f1
// swapped vs f2/f0 when computing the room-centre position).
// Function bodies adapted from EverydaySimpleDev/FSA-Decomp (CC0).
#include "types.h"
#include "Game/Wind.h"
#include "Game/WaveController.h"

// ---- shared declarations
extern "C" void __dt__5ActorFv(void* this_, int flag);
extern "C" void ReleaseEmitter(void*);
void operator delete(void* p);
extern void* lbl_8049CC98[];

struct WIND_DeletableHead {
    u32 m0, m4;
};

struct WIND_Deletable : WIND_DeletableHead {
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2C(); virtual void v30(s32);
};

extern "C" u8* GetAreaManager(void);

// ---- WIND_PushPlayers: push every player standing in this actor's room
extern "C" s32 GetPlayerRoom(s32 player);
extern "C" u8 Player_IsEnabled(s32 player);
extern "C" u8 fn_80234D94(s32 player);
extern "C" u8 fn_8022D75C(s32 player);
extern "C" u8 Players_GetField_0x454(s32 player);
extern "C" s32 GetPlayerFormation(s32 player);
extern "C" u8 fn_8022F478(s32 player);
extern "C" void* GetPlayerPosition(s32 player);
extern "C" u16 getMapTileId(void* pos, s32 room);
extern "C" void Player_AddDisplacement(s32 player, void* vel);

struct WIND_PushVec {
    void set(f32 ax, f32 ay, f32 az) { x = ax; y = ay; z = az; }
    void set2(f32 ax, f32 ay, f32 az) { z = az; x = ax; y = ay; }
    f32 x, y, z;
};

extern "C" void WIND_PushPlayers(u8* this_, s32 mode) {
    WIND_PushVec v;
    f32 speed = 1.0f;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    switch (mode) {
    case 0:
        break;
    case 2:
        speed *= 2.0f;
    case 1:
        switch (*(s32*)(this_ + 0x234)) {
        case 3:
            v.set(0.0f, -2.5f, 0.0f);
            break;
        case 2:
            v.set(0.0f, 2.5f, 0.0f);
            break;
        case 1:
            v.set(-speed, 0.0f, 0.0f);
            break;
        case 0:
            v.set(speed, 0.0f, 0.0f);
            break;
        }
        break;
    }
    s32 room;
    for (s32 i = 0; i < 4; i++) {
        if (GetPlayerRoom(i) != *(s32*)(this_ + 4)) continue;
        if (!Player_IsEnabled(i)) continue;
        if (fn_80234D94(i)) continue;
        if (fn_8022D75C(i)) continue;
        if (Players_GetField_0x454(i)) continue;
        if (GetPlayerFormation(i) == 4 && fn_8022F478(i)) continue;
        if ((u16)(getMapTileId(GetPlayerPosition(i), room = GetPlayerRoom(i)) - 0x3EE) <= 1) continue;
        Player_AddDisplacement(i, &v);
    }
}

// ---- WIND_Update: toggles the wind on/off from its switch condition
extern "C" void v03__5ActorFv(void* this_);

class WIND_Actor {
public:
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual u8 vf34();
    virtual void vf38();
    virtual s32 vf3C();
};

struct WIND_Sound : WIND_DeletableHead {
    virtual void v08(); virtual void v0C(); virtual void v10();
    virtual void v14(void*);
};

static inline u8 WIND_isOn(u8* this_) {
    switch (*(s32*)(this_ + 0x238)) {
    case 1:
        if (GetAreaManager()[0x171] != 0) {
            return 1;
        }
        return 0;
    case 2:
        if (GetAreaManager()[0x171] == 0) {
            return 1;
        }
        return 0;
    case 0:
    default:
        if (((WIND_Actor*)this_)->vf3C() <= 0) {
            return 1;
        }
        return ((WIND_Actor*)this_)->vf34();
    }
}

// Update wind effects and apply the current wind strength to players in the room.
extern "C" void WIND_Update(WindActor* wind) {
    v03__5ActorFv(wind);
    s32 state = wind->state;
    switch (state) {
    case WIND_OFF:
        if (WIND_isOn((u8*)wind)) {
            if (wind->emitter != 0) {
                wind->emitter->clearStatus(JPAEMIT_StopEmitting);
            }
            wind->state = WIND_ON;
        }
        break;
    case WIND_ON:
        if (!WIND_isOn((u8*)wind)) {
            if (wind->emitter != 0) {
                wind->emitter->stopCreateParticle();
            }
            wind->state = WIND_OFF;
        }
        if (wind->sound != 0) {
            u32 soundId = WIND_SOUND_ID;
            wind->sound->v14(&soundId);
        }
        WIND_PushPlayers((u8*)wind, wind->state);
        break;
    case WIND_STRONG:
        WIND_PushPlayers((u8*)wind, state);
        break;
    }
    wind->frame += 1;
}

extern "C" void* WaveController_StartSoundImpl(WaveController*, JAISoundID, u32);

JAISoundHandle* WaveController::startSound(JAISoundID id) {
    return (JAISoundHandle*)WaveController_StartSoundImpl(this, id, 0);
}

// ---- fn_80106EE0: init (spawns the wind effect at the room centre)
extern "C" void v01__5ActorFv(void* this_);
extern "C" void* SpawnParticleEffect(s32 id, void* pos, s32 kind, s32 a, s32 b, s32 c, s32 d, s32 e, f32 scale);

struct WIND_Box {
    f32 x0, y0, x1, y1;
};

struct WIND_Vec {
    void set(f32 ax, f32 ay, f32 az) { x = ax; y = ay; z = az; }
    void set2(f32 ax, f32 ay, f32 az) { z = az; x = ax; y = ay; }
    f32 x, y, z;
};

extern "C" const f32 lbl_8053C2A0;
extern "C" const f32 lbl_8053C2A4;
extern "C" const f32 lbl_8053C2B4;

static inline void spawnWINDInner(u8* this_, s32 state) {
    WIND_Box box = *(WIND_Box*)(GetAreaManager() + 0xCC);
    f32 pos[3];
    f32 cy = box.y1;
    f32 cx = box.x1;
    f32 k = lbl_8053C2B4;
    f32 x, y;
    x = box.x0 - cx;
    x = k * x + cx;
    y = box.y0 - cy;
    y = k * y + cy;
    pos[0] = x;
    pos[1] = y;
    pos[2] = lbl_8053C2A0;
    switch (state) {
    case 0:
        *(void**)(this_ + 0x240) = SpawnParticleEffect(*(s32*)(this_ + 4), pos, 0x505, 0, 0, 0, 0, 1, lbl_8053C2A4);
        break;
    case 1:
        *(void**)(this_ + 0x240) = SpawnParticleEffect(*(s32*)(this_ + 4), pos, 0x504, 0, 0, 0, 0, 1, lbl_8053C2A4);
        break;
    }
}

extern "C" void fn_80106EE0(u8* this_) {
    v01__5ActorFv(this_);
    *(s32*)(this_ + 0x234) = *(u32*)(this_ + 0x90) & 0xF;
    *(s32*)(this_ + 0x238) = (*(u32*)(this_ + 0x90) >> 4) & 0xF;
    s32 state = *(s32*)(this_ + 0x234);
    spawnWINDInner(this_, state);
    if (*(u8**)(this_ + 0x240) != 0) {
        *(u32*)(*(u8**)(this_ + 0x240) + 0xF4) |= 1;
    }
}

// ---- fn_80107014: WIND dtor
extern "C" void* fn_80107014(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        char* p = (char*)this_;
        *(void**)p = lbl_8049CC98;
        ReleaseEmitter(*(void**)(p + 0x240));
        *(void**)(p + 0x240) = 0;
        WIND_Deletable* d = *(WIND_Deletable**)(p + 0x244);
        if (d != 0) {
            if (d != 0) {
                d->v30(1);
            }
            *(void**)(p + 0x244) = 0;
        }
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            operator delete(this_);
        }
    }
    return this_;
}

// ---- from Game/fn_801070B4_ctor.cpp

struct Actor {
    Actor();
    ~Actor();
};


extern void* lbl_8049CC98[];

class fn_801070B4_actor : public Actor {
public:
    fn_801070B4_actor();
};

fn_801070B4_actor::fn_801070B4_actor() : Actor() {
    *(void**)this = lbl_8049CC98;
    char* p = (char*)this;
    *(s32*)(p + 0x230) = 0;
    *(s32*)(p + 0x234) = 3;
    *(s32*)(p + 0x238) = 0;
    *(s32*)(p + 0x23c) = 0;
    *(s32*)(p + 0x240) = 0;
    *(s32*)(p + 0x244) = 0;
    *(WaveController**)(p + 0x244) = new WaveController(0, 0, 8);
}

// Initialize the nine shared JAS memory pools and register their destructors at startup.
#include "JSystem/JAudio/JASFakeMatchFSA.h"
