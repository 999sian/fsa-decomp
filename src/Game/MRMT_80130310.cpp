#include "types.h"
#define GAME_ACTOR_USE_SDK_VEC
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JGeometry/Box.h"
#include "Game/Actor.h"
#include "Game/SinitPoolChain.h"

extern "C" void* GetActorPool(void);
extern "C" u8* ActorPool_GetByHandle(void* mgr, s32 idx);
extern "C" void v03__5ActorFv(void* this_);
extern "C" void detach__5ActorFv(void* this_);
extern "C" void fn_80230534(s32 idx);
extern "C" u8* lbl_8053AB10;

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
        fn_80230534(0);
        detach__5ActorFv(p);
        break;
    }
}
extern "C" s32 fn_8022FE80(s32 a, void* b, s32 c, s32 d, s32 e);
extern "C" u8 fn_8038BD08(s32 a, u16 id, void* b, Vec* pos, s32 c);
extern "C" void fn_80125C58(void* p, s32 x);

extern "C" void __dt__5ActorFv(void* this_, int how);
extern "C" void v01__5ActorFv(void* this_);
void operator delete(void* p);
extern "C" char lbl_8049EA88[];
extern const f32 lbl_8053CC94;
extern const f32 lbl_8053CC98;
extern const f32 lbl_8053CC78;
extern const f32 lbl_8053CC7C;
extern const f32 lbl_8053CC80;
extern const f32 lbl_8053CC84;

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

extern "C" Vec* GetPlayerPosition(s32 idx);
extern "C" s32 fn_801CD950(f32* p, f32 a, f32 b);
extern "C" void fn_80230BF4(s32 idx, s32 quad);
extern "C" void fn_80230498(s32 idx, Vec* v, s32 a, s32 b, s32 c, s32 d, s32 e);
extern "C" void fn_802303FC(s32 idx, Vec* v, s32 a);
extern "C" s32 ClassifyBamAngleToQuadrant(u16 angle);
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
    pos.x = pos.x + lbl_8053CC78;
    pos.y = pos.y + lbl_8053CC7C;
    for (i = 0; i < 4; i++) {
        pos.x = pos.x + lbl_8053CC80;
        JGeometry::TVec3<f32> v = *(JGeometry::TVec3<f32>*)GetPlayerPosition(i);
        f32 rad = JMath::atanTable_.atan2_(pos.x - v.x, pos.y - v.y);
        u16 angle = (s32)(rad * lbl_8053CC84);
        quad = ClassifyBamAngleToQuadrant(angle);
        f32 s = JMath::sincosTable_.sinShort(angle);
        f32 c = JMath::sincosTable_.cosShort(angle);
        if (fn_801CD950(&v.x, pos.x, s)) {
            ret = 0;
            a = false;
        } else {
            a = true;
        }
        if (fn_801CD950(&v.y, pos.y, c)) {
            ret = 0;
            b = false;
        } else {
            b = true;
        }
        fn_80230BF4(i, quad);
        if (a && b) {
            fn_80230BF4(i, 3);
            fn_80230498(i, GetPlayerPosition(i), 0x3f, 0xff, -0x80, -0x80, 1);
        } else {
            fn_802303FC(i, &v, 0xff);
        }
    }
    return ret;
}

#pragma dont_inline reset
extern "C" s32 fn_8013056C(char*, s32, s32, s32);
#pragma dont_inline reset
extern const f32 lbl_8053CC88;
extern const f32 lbl_8053CC8C;
struct MRMTEvent {
    u16 id;
    u16 pad;
    s32 mode;
    s32 value;
};
extern "C" u8 lbl_8049EA58[];
extern "C" void* fn_802D6A9C(void);
extern "C" u8 fn_802D800C(void* a, s32 b);
extern "C" void fn_80125BF4(void);
extern "C" u8 fn_803865B8(s32 idx);
extern "C" void fn_80388EEC(s32 idx);
#pragma optimization_level 3
extern "C" void fn_801306BC(u8* p) {
    v03__5ActorFv(p);
    s32 st = *(s32*)(p + 0x230);
    if (st >= 2 && st <= 4) {
        u8* obj = *(u8**)(lbl_8053AB10 + 0x24);
        obj[0x179] = 1;
        f32 lower;
        f32 upper;
        f32 r;
        f32 y;
        f32 x;
        r = lbl_8053CC88;
        y = *(f32*)(p + 0x10);
        obj = *(u8**)(lbl_8053AB10 + 0x24);
        upper = r + y;
        x = *(f32*)(p + 0xc);
        lower = y - r;
        JGeometry::TBox2f bounds;
        bounds.i.y = upper;
        bounds.i.x = x;
        bounds.f.x = x;
        bounds.f.y = lower;
        MRMTSetBounds(obj, bounds);
    }
    st = *(s32*)(p + 0x230);
    switch (st) {
    case 0:
        if ((u8)((Actor*)p)->v11()) {
            setState(p, 1);
        }
        break;
    case 1:
        *(s32*)(p + 0x24c) += 1;
        if (*(s32*)(p + 0x24c) >= 0x78) {
            u8* h = ActorPool_GetByHandle(GetActorPool(), *(s32*)(p + 0x238));
            if (h != NULL && *(s32*)(h + 0x98) != 1) {
                *(s32*)(h + 0x98) = 1;
                fn_80125BF4();
            }
        }
        if (fn_802D800C(fn_802D6A9C(), *(s32*)(p + 0x23c))) {
            setState(p, 2);
        }
        break;
    case 2: {
        u8* mgr = *(u8**)(lbl_8053AB10 + 0x30);
        if (mgr[0x284] == 0) {
            mgr[0x284] = 1;
            *(f32*)(mgr + 0x28c) = lbl_8053CC8C;
        }
        if ((u8)fn_80130370(p)) {
            s32 i = 0;
            do {
                fn_80230BF4(i, 3);
                fn_80230498(i, GetPlayerPosition(i), 0x3f, 0xff, -0x80, -0x80, 1);
                i++;
            } while (i < 4);
            setState(p, 3);
        }
        break;
    }
    case 3: {
        u8* mgr = *(u8**)(lbl_8053AB10 + 0x30);
        if (mgr[0x284] == 0) {
            mgr[0x284] = 1;
            *(f32*)(mgr + 0x28c) = lbl_8053CC8C;
        }
        *(s32*)(p + 0x248) += 1;
        if (*(s32*)(p + 0x248) >= 0x3c) {
            if (*(s32*)(p + 0x244) >= 4) {
                setState(p, 5);
            } else {
                MRMTEvent* events = (MRMTEvent*)lbl_8049EA58;
                s32 index = *(s32*)(p + 0x244);
                if (fn_8013056C((char*)p, events[index].id, events[index].mode, events[index].value) >= 0) {
                    setState(p, 4);
                }
            }
        }
        break;
    }
    case 4: {
        u8* mgr = *(u8**)(lbl_8053AB10 + 0x30);
        if (mgr[0x284] == 0) {
            mgr[0x284] = 1;
            *(f32*)(mgr + 0x28c) = lbl_8053CC8C;
        }
        fn_8022FE80(0, *(void**)(p + 4), *(s32*)(p + 0x198), 1, 0);
        u8 ok;
        if (fn_803865B8(0) == 0) {
            ok = 0;
        } else {
            fn_80388EEC(0);
            s32 which = 0;
            MRMTEvent* events = (MRMTEvent*)lbl_8049EA58;
            switch (events[*(s32*)(p + 0x244)].mode) {
            case 1:
                which = *(s32*)(p + 0x238);
                break;
            case 0:
                which = *(s32*)(p + 0x234);
                break;
            case 2:
                which = *(s32*)(p + 0x238);
                break;
            }
            u8* h = ActorPool_GetByHandle(GetActorPool(), which);
            if (h != NULL) {
                fn_80125C58(h, 0);
            }
            ok = 1;
        }
        if (ok) {
            *(s32*)(p + 0x244) += 1;
            setState(p, 3);
        }
        break;
    }
    case 5:
        break;
    }
}
#pragma optimization_level reset
extern "C" void* GetActorPool(void);
extern "C" s32 fn_801F7884(void* mgr, u32 tag, s32 id);
extern "C" u8* ActorPool_GetByHandle(void* mgr, s32 idx);
extern "C" s32 fn_801F78F4(void* mgr, u32 tag, s32 idx);
extern const f32 lbl_8053CC90;
extern "C" void fn_80130C18(char* p) {
 s32 idx=fn_801F7884(GetActorPool(),0x4f504741,*(s32*)(p+4));
 while(idx!=-1) {
  u8* actor=ActorPool_GetByHandle(GetActorPool(),idx);
  if(actor!=0) {
   if(*(s32*)(actor+0x238)==1) *(s32*)(p+0x238)=*(s32*)(actor+0x198);
   else *(s32*)(p+0x234)=*(s32*)(actor+0x198);
   idx=fn_801F78F4(GetActorPool(),0x4f504741,idx);
  }
 }
 u8* actor=ActorPool_GetByHandle(GetActorPool(),*(s32*)(p+0x238));
 *(JGeometry::TVec3<f32>*)(p+0xc)=*(JGeometry::TVec3<f32>*)(actor+0xc);
 *(f32*)(p+0x10)+=lbl_8053CC90;
}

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

extern "C" s32 fn_8013056C(char* p, s32 id, s32 mode, s32 val) {
    u8* actor;
    Vec pos;
    s32 which = *(s32*)(p + 0x238);
    if (mode == 1) {
        which = *(s32*)(p + 0x234);
    }
    fn_8022FE80(0, *(void**)(p + 4), which, 1, 0);
    void* room = *(void**)(p + 4);
    JGeometry::setTVec3f((const f32*)(p + 0xc), (f32*)&pos);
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


