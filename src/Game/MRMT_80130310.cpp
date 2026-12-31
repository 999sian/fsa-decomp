#include "types.h"
#define GAME_ACTOR_USE_SDK_VEC
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JGeometry/Box.h"
#include "Game/Actor.h"

// MWCC emits __sinit_MRMT_80130310_cpp here to initialize the nine shared JAS pools
// and register their destructors once at startup.
#include "Game/SinitPoolChain.h"

extern "C" void* GetActorPool(void);
extern "C" u8* ActorPool_GetByHandle(void* mgr, s32 idx);
extern "C" void v03__5ActorFv(void* this_);
extern "C" void detach__5ActorFv(void* this_);
extern "C" void Players_SetAllHoldMode(s32 idx);
extern "C" u8* gGraphicsMgr;

/* MrmtActor::mState */
enum MrmtState {
    MRMT_STATE_INIT = 0,
    MRMT_STATE_WAIT_SWITCH = 1,   /* until the room's switch mStartSwitch is set */
    MRMT_STATE_LINE_UP = 2,       /* walks the players to their places */
    MRMT_STATE_NEXT_MESSAGE = 3,  /* pauses, then opens the next message */
    MRMT_STATE_TALKING = 4,
    MRMT_STATE_END = 5
};

/* Who speaks a message: one of the two 'OPGA' actors, or both. */
enum MrmtSpeaker {
    MRMT_SPEAKER_SECOND = 0,
    MRMT_SPEAKER_MAIN = 1,
    MRMT_SPEAKER_BOTH = 2
};

/* One message of the conversation. */
struct MrmtMessage {
    /* 0x0 */ u16 mMessageId;
    /* 0x4 */ s32 mSpeaker;  /* MrmtSpeaker */
    /* 0x8 */ s32 mFacing;   /* direction the speaker turns to */
};

enum { MRMT_MESSAGE_COUNT = 4 };

MrmtMessage lbl_8049EA58[MRMT_MESSAGE_COUNT] = {
    {0x4BB, MRMT_SPEAKER_MAIN, 1},
    {0x4BC, MRMT_SPEAKER_SECOND, 0},
    {0x4BD, MRMT_SPEAKER_MAIN, 1},
    {0x4BE, MRMT_SPEAKER_BOTH, 2},
};

/* Actor 'MRMT': runs the conversation of the two 'OPGA' actors with the players. */
struct MrmtActor {
    /* 0x000 */ void* mVtable;
    /* 0x004 */ s32 mRoomId;
    /* 0x008 */ u32 field_08;
    /* 0x00C */ JGeometry::TVec3<f32> mPos;
    /* 0x018 */ u8 _pad18[0x198 - 0x18];
    /* 0x198 */ s32 mHandle;
    /* 0x19C */ u8 _pad19C[0x230 - 0x19C];
    /* 0x230 */ s32 mState;              /* MrmtState */
    /* 0x234 */ s32 mSecondSpeaker;      /* actor pool handles */
    /* 0x238 */ s32 mMainSpeaker;
    /* 0x23C */ s32 mStartSwitch;
    /* 0x240 */ s32 field_240;
    /* 0x244 */ s32 mMessageIndex;
    /* 0x248 */ s32 mPauseTimer;
    /* 0x24C */ s32 mWaitTimer;
};

static inline void MRMTSetBounds(u8* obj, const JGeometry::TBox2f& bounds) {
    if (obj[0x7f5] == 0) {
        obj[0x7f4] = 1;
        *(s32*)(obj + 0x7f8) = 5;
        *(f32*)(obj + 0x808) = bounds.i.x;
        *(f32*)(obj + 0x80c) = bounds.f.y;
        *(f32*)(obj + 0x810) = bounds.f.x;
        *(f32*)(obj + 0x814) = bounds.i.y;
        obj[0x7f6] = 0;
    }
}

static inline void setState(u8* p, s32 s) {
    ((MrmtActor*)p)->mState = s;
    switch (((MrmtActor*)p)->mState) {
    case MRMT_STATE_INIT:
    case MRMT_STATE_LINE_UP:
    case MRMT_STATE_TALKING:
        break;
    case MRMT_STATE_WAIT_SWITCH:
        ((MrmtActor*)p)->mWaitTimer = 0;
        break;
    case MRMT_STATE_NEXT_MESSAGE:
        ((MrmtActor*)p)->mPauseTimer = 0;
        break;
    case MRMT_STATE_END:
        Players_SetAllHoldMode(0);
        detach__5ActorFv(p);
        break;
    }
}
extern "C" s32 PlayerMgr_OfferInteraction(s32 a, void* b, s32 c, s32 d, s32 e);
extern "C" u8 fn_8038BD08(s32 a, u16 id, void* b, Vec* pos, s32 c);
extern "C" void fn_80125C58(void* p, s32 x);

extern "C" void __dt__5ActorFv(void* this_, int how);
extern "C" void v01__5ActorFv(void* this_);
void operator delete(void* p);
extern "C" {
void* fn_80130310(void*, short);
s32 fn_80130370(u8*);
s32 fn_8013056C(char*, s32, s32, s32);
void fn_801306BC(u8*);
void fn_80130C18(char*);
void fn_80130CEC(char*);
void v04__5ActorFv(Actor*);
void v05__5ActorFv(Actor*);
void v06__5ActorFv(Actor*);
void v07__5ActorFv(Actor*);
void v08__5ActorFv(Actor*);
void v09__5ActorFv(Actor*);
void v10__5ActorFUlUl(Actor*, u32, u32);
u32 v11__5ActorFv(Actor*);
void v12__5ActorFv(Actor*);
int v13__5ActorFv(Actor*);
void v14__5ActorFv(Actor*);
void v15__5ActorFv(Actor*);
void v16__5ActorFv(Actor*);
int v17__5ActorFiPf(Actor*, int, f32*);
int v18__5ActorFiPf(Actor*, int, f32*);
}

void* lbl_8049EA88[] = {
    0,
    0,
    (void*)fn_80130310,
    (void*)fn_80130CEC,
    (void*)fn_80130C18,
    (void*)fn_801306BC,
    (void*)v04__5ActorFv,
    (void*)v05__5ActorFv,
    (void*)v06__5ActorFv,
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

extern "C" Vec* GetPlayerPosition(s32 idx);
extern "C" s32 ApproachByStep(f32* p, f32 a, f32 b);
extern "C" void fn_80230BF4(s32 idx, s32 quad);
extern "C" void SetPlayerPoseAtPosition(s32 idx, Vec* v, s32 a, s32 b, s32 c, s32 d, s32 e);
extern "C" void fn_802303FC(s32 idx, Vec* v, s32 a);
extern "C" s32 ClassifyBamAngleToQuadrant(u16 angle);

extern const f32 lbl_8053CC78;
extern const f32 lbl_8053CC7C;
extern const f32 lbl_8053CC80;
extern const f32 lbl_8053CC84;
extern const f32 lbl_8053CC88;
extern const f32 lbl_8053CC8C;
extern const f32 lbl_8053CC90;
extern const f32 lbl_8053CC94;
extern const f32 lbl_8053CC98;

// MWCC emits deferred definitions in reverse order.
#pragma defer_codegen on
#pragma auto_inline off

extern "C" void fn_80130CEC(char* p) {
    v01__5ActorFv(p);
    f32 b = lbl_8053CC98;
    f32 a = lbl_8053CC94;
    *(f32*)(p + 0x60) = a;
    *(f32*)(p + 0x64) = a;
    *(f32*)(p + 0x68) = b;
    *(f32*)(p + 0x6c) = b;
    *(f32*)(p + 0x70) = *(f32*)(p + 0x60);
    *(f32*)(p + 0x74) = *(f32*)(p + 0x64);
    *(f32*)(p + 0x78) = *(f32*)(p + 0x68);
    *(f32*)(p + 0x7c) = *(f32*)(p + 0x6c);
    *(f32*)(p + 0x80) = *(f32*)(p + 0x60);
    *(f32*)(p + 0x84) = *(f32*)(p + 0x64);
    *(f32*)(p + 0x88) = *(f32*)(p + 0x68);
    *(f32*)(p + 0x8c) = *(f32*)(p + 0x6c);
    *(u32*)(p + 0x23c) = (*(u32*)(p + 0x90) >> 0x16) & 0x1f;
    *(u32*)(p + 0x240) = (*(u32*)(p + 0x90) >> 0x11) & 0x1f;
}

extern "C" s32 fn_801F7884(void* mgr, u32 tag, s32 id);
extern "C" s32 ActorPool_FindNextOfType(void* mgr, u32 tag, s32 idx);
extern "C" void fn_80130C18(char* p) {
    MrmtActor* self = (MrmtActor*)p;
    s32 idx = fn_801F7884(GetActorPool(), 'OPGA', self->mRoomId);
    while (idx != -1) {
        u8* actor = ActorPool_GetByHandle(GetActorPool(), idx);
        if (actor != NULL) {
            if (*(s32*)(actor + 0x238) == 1) {
                self->mMainSpeaker = ((Actor*)actor)->field_198;
            } else {
                self->mSecondSpeaker = ((Actor*)actor)->field_198;
            }
            idx = ActorPool_FindNextOfType(GetActorPool(), 'OPGA', idx);
        }
    }
    u8* actor = ActorPool_GetByHandle(GetActorPool(), self->mMainSpeaker);
    self->mPos = *(JGeometry::TVec3<f32>*)(actor + 0xc);
    self->mPos.y += lbl_8053CC90;
}

extern "C" void* GetAreaManager(void);
extern "C" u8 isRoomSwitchSet(void* a, s32 b);
extern "C" void fn_80125BF4(void);
extern "C" u8 Talk_PollMessageDone(s32 idx);
extern "C" void Talk_TryFinish(s32 idx);
#pragma optimization_level 3
// Per-frame update of MRMT: waits for the room's switch, lines up the four players, then shows the
// conversation's messages one after the other, with the camera held on the scene.
extern "C" void fn_801306BC(u8* this_) {
    MrmtActor* self = (MrmtActor*)this_;
    v03__5ActorFv(self);
    s32 state = self->mState;
    if (state >= MRMT_STATE_LINE_UP && state <= MRMT_STATE_TALKING) {
        u8* camera = *(u8**)(gGraphicsMgr + 0x24);
        camera[0x179] = 1;
        f32 lower;
        f32 upper;
        f32 halfHeight;
        f32 y;
        f32 x;
        halfHeight = lbl_8053CC88;
        y = self->mPos.y;
        camera = *(u8**)(gGraphicsMgr + 0x24);
        upper = halfHeight + y;
        x = self->mPos.x;
        lower = y - halfHeight;
        JGeometry::TBox2f bounds;
        bounds.i.y = upper;
        bounds.i.x = x;
        bounds.f.x = x;
        bounds.f.y = lower;
        MRMTSetBounds(camera, bounds);
    }
    state = self->mState;
    switch (state) {
    case MRMT_STATE_INIT:
        if ((u8)((Actor*)self)->v11()) {
            setState((u8*)self, MRMT_STATE_WAIT_SWITCH);
        }
        break;
    case MRMT_STATE_WAIT_SWITCH:
        self->mWaitTimer += 1;
        if (self->mWaitTimer >= 120) {
            Actor* speaker = (Actor*)ActorPool_GetByHandle(GetActorPool(), self->mMainSpeaker);
            if (speaker != NULL && (s32)speaker->field_98 != 1) {
                *(s32*)&speaker->field_98 = 1;
                fn_80125BF4();
            }
        }
        if (isRoomSwitchSet(GetAreaManager(), self->mStartSwitch)) {
            setState((u8*)self, MRMT_STATE_LINE_UP);
        }
        break;
    case MRMT_STATE_LINE_UP: {
        u8* screen = *(u8**)(gGraphicsMgr + 0x30);
        if (screen[0x284] == 0) {
            screen[0x284] = 1;
            *(f32*)(screen + 0x28c) = lbl_8053CC8C;
        }
        if ((u8)fn_80130370((u8*)self)) {
            s32 player = 0;
            do {
                fn_80230BF4(player, 3);
                SetPlayerPoseAtPosition(player, GetPlayerPosition(player), 0x3f, 0xff, -0x80, -0x80, 1);
                player++;
            } while (player < 4);
            setState((u8*)self, MRMT_STATE_NEXT_MESSAGE);
        }
        break;
    }
    case MRMT_STATE_NEXT_MESSAGE: {
        u8* screen = *(u8**)(gGraphicsMgr + 0x30);
        if (screen[0x284] == 0) {
            screen[0x284] = 1;
            *(f32*)(screen + 0x28c) = lbl_8053CC8C;
        }
        self->mPauseTimer += 1;
        if (self->mPauseTimer >= 60) {
            if (self->mMessageIndex >= MRMT_MESSAGE_COUNT) {
                setState((u8*)self, MRMT_STATE_END);
            } else {
                MrmtMessage* messages = lbl_8049EA58;
                s32 index = self->mMessageIndex;
                if (fn_8013056C((char*)self, messages[index].mMessageId, messages[index].mSpeaker, messages[index].mFacing) >= 0) {
                    setState((u8*)self, MRMT_STATE_TALKING);
                }
            }
        }
        break;
    }
    case MRMT_STATE_TALKING: {
        u8* screen = *(u8**)(gGraphicsMgr + 0x30);
        if (screen[0x284] == 0) {
            screen[0x284] = 1;
            *(f32*)(screen + 0x28c) = lbl_8053CC8C;
        }
        PlayerMgr_OfferInteraction(0, (void*)self->mRoomId, self->mHandle, 1, 0);
        u8 closed;
        if (Talk_PollMessageDone(0) == 0) {
            closed = 0;
        } else {
            Talk_TryFinish(0);
            s32 speakerHandle = 0;
            MrmtMessage* messages = lbl_8049EA58;
            switch (messages[self->mMessageIndex].mSpeaker) {
            case MRMT_SPEAKER_MAIN:
                speakerHandle = self->mMainSpeaker;
                break;
            case MRMT_SPEAKER_SECOND:
                speakerHandle = self->mSecondSpeaker;
                break;
            case MRMT_SPEAKER_BOTH:
                speakerHandle = self->mMainSpeaker;
                break;
            }
            u8* speaker = ActorPool_GetByHandle(GetActorPool(), speakerHandle);
            if (speaker != NULL) {
                fn_80125C58(speaker, 0);
            }
            closed = 1;
        }
        if (closed) {
            self->mMessageIndex += 1;
            setState((u8*)self, MRMT_STATE_NEXT_MESSAGE);
        }
        break;
    }
    case MRMT_STATE_END:
        break;
    }
}
#pragma optimization_level reset

extern "C" s32 fn_8013056C(char* p, s32 id, s32 mode, s32 val) {
    u8* actor;
    s32 which = *(s32*)(p + 0x238);
    if (mode == 1) {
        which = *(s32*)(p + 0x234);
    }
    PlayerMgr_OfferInteraction(0, *(void**)(p + 4), which, 1, 0);
    void* room = *(void**)(p + 4);
    JGeometry::TVec3<f32> pos = ((MrmtActor*)p)->mPos;
    if (fn_8038BD08(0, (u16)id, room, &pos, 0x22) != 0) {
        switch (mode) {
        case 0:
            actor = ActorPool_GetByHandle(GetActorPool(), *(s32*)(p + 0x234));
            if (actor != 0) {
                *(s32*)(actor + 0x98) = val;
                fn_80125C58(actor, 1);
            }
            break;
        case 1:
            actor = ActorPool_GetByHandle(GetActorPool(), *(s32*)(p + 0x238));
            if (actor != 0) {
                *(s32*)(actor + 0x98) = val;
                fn_80125C58(actor, 1);
            }
            break;
        case 2:
            actor = ActorPool_GetByHandle(GetActorPool(), *(s32*)(p + 0x238));
            if (actor != 0) {
                *(s32*)(actor + 0x98) = val;
                fn_80125C58(actor, 1);
                actor = ActorPool_GetByHandle(GetActorPool(), *(s32*)(p + 0x234));
                if (actor != 0) {
                    *(s32*)(actor + 0x98) = val;
                }
            }
            break;
        }
        return 0;
    }
    return -1;
}

extern "C" s32 fn_80130370(u8* p) {
    s32 ret;
    bool a;
    bool b;
    s32 i;
    s32 quad;
    u8* actor = ActorPool_GetByHandle(GetActorPool(), *(s32*)(p + 0x238));
    if (actor == NULL) {
        return 0;
    }
    JGeometry::TVec3<f32> pos = *(JGeometry::TVec3<f32>*)(actor + 0xc);
    ret = 1;
    pos.x += lbl_8053CC78;
    pos.y += lbl_8053CC7C;
    for (i = 0; i < 4; i++) {
        pos.x += lbl_8053CC80;
        JGeometry::TVec3<f32> v = *(JGeometry::TVec3<f32>*)GetPlayerPosition(i);
        f32 rad = JMath::atanTable_.atan2_(pos.x - v.x, pos.y - v.y);
        u16 angle = (s32)(rad * lbl_8053CC84);
        quad = ClassifyBamAngleToQuadrant(angle);
        f32 s = JMath::sincosTable_.sinShort(angle);
        f32 c = JMath::sincosTable_.cosShort(angle);
        if (ApproachByStep(&v.x, pos.x, s)) {
            ret = 0;
            a = false;
        } else {
            a = true;
        }
        if (ApproachByStep(&v.y, pos.y, c)) {
            ret = 0;
            b = false;
        } else {
            b = true;
        }
        fn_80230BF4(i, quad);
        if (a && b) {
            fn_80230BF4(i, 3);
            SetPlayerPoseAtPosition(i, GetPlayerPosition(i), 0x3f, 0xff, -0x80, -0x80, 1);
        } else {
            fn_802303FC(i, &v, 0xff);
        }
    }
    return ret;
}

extern "C" void* fn_80130310(void* this_, short how) {
    if (this_) {
        *(void**)this_ = lbl_8049EA88;
        __dt__5ActorFv(this_, 0);
        if (how > 0) {
            operator delete(this_);
        }
    }
    return this_;
}


