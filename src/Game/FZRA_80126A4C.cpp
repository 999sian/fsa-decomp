#include "types.h"
#include "Game/SinitPoolChain.h"
#define Vec SDKVec
#include "JSystem/JGeometry/Vec.h"
#undef Vec
#include "Game/Actor.h"
#include "Game/ItemBase.h"
#include "JSystem/JMath/JMath.h"
#include "Game/FzraState.h"

extern "C" void* fn_801283E8(void);
extern "C" u8 isRoomSwitchSet(void* mgr, s32 kind);
extern "C" void AnmSeqCtrl_SetFrame(void* p, f32 f);
extern "C" void AnmSeqCtrl_SetSeq(void* p, s32 a, s32 b, s32 c);
extern "C" void* GetAreaManager(void);
extern "C" void fn_800FE3EC(void* a, s32 b, void* c, s32 d);
extern "C" s32 Rail_CollectNodeIndicesByRoom(void* a, s32 b, s32 c, s32 d);
extern "C" void fn_800FDC70(void* out, void* a, void* pos, s32 b, u8 c);
extern "C" void* SpawnParticleEffect(s32 room, void* pos, s32 id, s32 a, s32 b, s32 c, s32 d, s32 e, f32 scale);
extern "C" void fn_8012824C(void);
extern "C" void fn_80128228(void);
extern "C" void fn_80128074(void);
extern "C" void* fn_80127F90(void);
extern "C" void Actor_PlaySound(void* this_, s32 a, s32 b);
extern "C" void* GetActorPool(void);
extern "C" s32 ActorPool_FindFirstOfType(void* a, s32 b);
extern "C" void Actor_CreateByID(void* a, s32 id, s32 room, void* pos, s32 flags, s32 c, s32 d);
extern "C" void* fn_80237810(s32 i);
extern "C" void fn_80236554(s32 i, void* a, s32 b);
extern "C" void fn_80237524(s32 i, s32 a);
extern "C" void setRoomSwitch(void* mgr, s32 kind, s32 a, s32 b);
extern "C" void detach__5ActorFv(void* this_);
extern "C" f32 lbl_8053CAB8;
extern "C" f32 lbl_8053CAC0;
extern "C" void* gGameContext;
extern "C" const f32 lbl_8053CAA0;
extern "C" const f32 lbl_8053CABC;

extern "C" void __ct__5ActorFv(void* this_);
extern "C" void __dt__5ActorFv(void* this_, int flag);
extern "C" void __dl__FPv(void* this_);
extern "C" void ReleaseEmitter(void* handle);
extern "C" void fn_801D267C(void* this_);
extern void* lbl_8049E424[];
extern void* lbl_8049CC34[];
extern const f32 lbl_8053CAA4;
extern const f32 lbl_8053CAA8;
// Enter a new FZRA state and set up its dialogue, rail motion, animation, or effects.
extern "C" void fn_80126A4C(void* fzra, s32 state) {
    u8* actorBytes = (u8*)fzra;
    JGeometry::TVec3f velocity;
    JGeometry::TVec3f railSearchPosition;
    JGeometry::TVec3f entryRailSearchPosition;
    JGeometry::TVec3f railVelocity;
    JGeometry::TVec3f entryPosition;
    JGeometry::TVec3f effectPosition;
    *(s32*)(actorBytes + FZRA_STATE) = state;
    switch (state) {
    case FZRA_INACTIVE:
        *(u8*)(actorBytes + FZRA_REGISTER_INTERACTION) = 0;
        break;
    case FZRA_AWAIT_DIALOGUE:
        *(s32*)(actorBytes + FZRA_ALPHA) = 0xff;
        *(u8*)(actorBytes + FZRA_REGISTER_INTERACTION) = 1;
        *(u8*)(actorBytes + 0x11d) = 1;
        *(s32*)(actorBytes + FZRA_TALKING_PLAYER) = -1;
        break;
    case FZRA_RECRUIT:
        fn_801283E8();
        fn_8012824C();
        break;
    case FZRA_FOLLOW_RAIL: {
        railSearchPosition = *(JGeometry::TVec3f*)(actorBytes + 0xc);
        fn_800FE3EC(actorBytes + FZRA_RAIL, *(s32*)(actorBytes + FZRA_RAIL_TYPE), &railSearchPosition, *(s32*)(actorBytes + 4));
        break;
    }
    case FZRA_RAIL_END_PAUSE:
        AnmSeqCtrl_SetSeq(actorBytes + FZRA_ANIMATION, 6, 2, 0);
        break;
    case FZRA_FADE_OUT:
        *(s32*)(actorBytes + FZRA_PAUSE_FRAMES) = 0;
        break;
    case FZRA_BOB: {
        *(s32*)(actorBytes + FZRA_ALPHA) = 0xff;
        *(s32*)(actorBytes + FZRA_FADE_FRAMES) = 0;
        *(f32*)(actorBytes + FZRA_BASE_POSITION) = *(f32*)(actorBytes + 0xc);
        *(f32*)(actorBytes + FZRA_BASE_Y) = *(f32*)(actorBytes + 0x10);
        *(f32*)(actorBytes + FZRA_BASE_Z) = *(f32*)(actorBytes + 0x14);
        AnmSeqCtrl_SetSeq(actorBytes + FZRA_ANIMATION, 8, 2, 0);
        f32 left = lbl_8053CAB8;
        f32 top = lbl_8053CABC;
        *(f32*)(actorBytes + 0x60) = left;
        f32 right = 20.0f;
        *(f32*)(actorBytes + 0x64) = top;
        f32 bottom = 8.0f;
        *(f32*)(actorBytes + 0x68) = right;
        *(f32*)(actorBytes + 0x6c) = bottom;
        *(f32*)(actorBytes + 0x70) = *(f32*)(actorBytes + 0x60);
        *(f32*)(actorBytes + 0x74) = *(f32*)(actorBytes + 0x64);
        *(f32*)(actorBytes + 0x78) = *(f32*)(actorBytes + 0x68);
        *(f32*)(actorBytes + 0x7c) = *(f32*)(actorBytes + 0x6c);
        *(f32*)(actorBytes + 0x80) = *(f32*)(actorBytes + 0x60);
        *(f32*)(actorBytes + 0x84) = *(f32*)(actorBytes + 0x64);
        *(f32*)(actorBytes + 0x88) = *(f32*)(actorBytes + 0x68);
        *(f32*)(actorBytes + 0x8c) = *(f32*)(actorBytes + 0x6c);
        if (*(u8*)(actorBytes + 0x258) != 0) {
            effectPosition = *(JGeometry::TVec3f*)(actorBytes + 0xc);
            effectPosition.x = effectPosition.x + bottom;
            *(void**)(actorBytes + FZRA_EMITTER_A) = SpawnParticleEffect(*(s32*)(actorBytes + 4), &effectPosition, 0x183, 0, -1, 0, 0, 1, lbl_8053CAA4);
            *(void**)(actorBytes + FZRA_EMITTER_B) = SpawnParticleEffect(*(s32*)(actorBytes + 4), &effectPosition, 0x184, 0, -1, 0, 0, 1, lbl_8053CAA4);
        }
        s32 kind = ((ItemBase*)fzra)->v13();
        void* roomManager = GetAreaManager();
        setRoomSwitch(roomManager, kind, 1, 0xff);
        fn_801283E8();
        fn_80128228();
        break;
    }
    case FZRA_DISAPPEAR:
        for (s32 playerIndex = 0; playerIndex < 4; playerIndex++) {
            if (((u8*)gGameContext)[0x82] & (u8)(1 << playerIndex)) {
                fn_80236554(playerIndex, fn_80237810(playerIndex), 0);
                fn_80237524(playerIndex, 0x180);
            }
        }
        Actor_PlaySound(fzra, 0x40090, 0);
        break;
    case FZRA_ENTER_BOB: {
        entryRailSearchPosition = *(JGeometry::TVec3f*)(actorBytes + 0xc);
        fn_800FE3EC(actorBytes + FZRA_RAIL, *(s32*)(actorBytes + FZRA_RAIL_TYPE), &entryRailSearchPosition, *(s32*)(actorBytes + 4));
        velocity.x = lbl_8053CAA8;
        velocity.y = lbl_8053CAA8;
        velocity.z = lbl_8053CAA8;
        *(f32*)(actorBytes + 0x260) = lbl_8053CAA4;
        u8 lastRailNode = Rail_CollectNodeIndicesByRoom(actorBytes + FZRA_RAIL, -1, 0, 0) - 1;
        entryPosition = *(JGeometry::TVec3f*)(actorBytes + 0xc);
        fn_800FDC70(&railVelocity, actorBytes + FZRA_RAIL, &entryPosition, 1, lastRailNode);
        velocity = railVelocity;
        ((JGeometry::TVec3f*)(actorBytes + 0x3c))->set(velocity);
        *(JGeometry::TVec3f*)(actorBytes + 0xc) += *(JGeometry::TVec3f*)(actorBytes + 0x3c);
        *(f32*)(actorBytes + FZRA_BASE_POSITION) = *(f32*)(actorBytes + 0xc);
        *(f32*)(actorBytes + FZRA_BASE_Y) = *(f32*)(actorBytes + 0x10);
        *(f32*)(actorBytes + FZRA_BASE_Z) = *(f32*)(actorBytes + 0x14);
        break;
    }
    case FZRA_WAIT_TO_CONVERGE:
        AnmSeqCtrl_SetSeq(actorBytes + FZRA_ANIMATION, 6, 2, 0);
        *(s32*)(actorBytes + FZRA_CONVERGE_TIMER) = 0;
        break;
    case FZRA_CONVERGE:
        AnmSeqCtrl_SetSeq(actorBytes + FZRA_ANIMATION, 6, 2, 0);
        *(s32*)(actorBytes + FZRA_CONVERGE_TIMER) = 0x78;
        *(s32*)(actorBytes + FZRA_ALPHA) = 0;
        fn_801283E8();
        *(JGeometry::TVec3f*)(actorBytes + FZRA_CONVERGE_POSITION) = *(JGeometry::TVec3f*)fn_80127F90();
        if (*(u8*)(actorBytes + 0x258) != 0) {
            Actor_PlaySound(fzra, 0x400EE, 0);
        }
        break;
    case FZRA_WAIT_TO_SPAWN:
        *(s32*)(actorBytes + FZRA_CONVERGE_TIMER) = 0;
        break;
    case FZRA_SPAWN_SPFR:
        if (ActorPool_FindFirstOfType(GetActorPool(), 0x53504652) < 0) {
            s32 kind = ((ItemBase*)fzra)->v13() << 27;
            Actor_CreateByID(GetActorPool(), 0x53504652, *(s32*)(actorBytes + 4), actorBytes + FZRA_CONVERGE_POSITION, kind, -1, -1);
            fn_801283E8();
            fn_80128074();
        }
        break;
    case FZRA_DETACH:
        if (*(void**)(actorBytes + FZRA_EMITTER_A) != 0) {
            u8* emitter = (u8*)*(void**)(actorBytes + FZRA_EMITTER_A);
            *(u32*)(emitter + 0xf4) |= 1;
            *(s32*)(emitter + 0x24) = 1;
        }
        if (*(void**)(actorBytes + FZRA_EMITTER_B) != 0) {
            u8* emitter = (u8*)*(void**)(actorBytes + FZRA_EMITTER_B);
            *(u32*)(emitter + 0xf4) |= 1;
            *(s32*)(emitter + 0x24) = 1;
        }
        detach__5ActorFv(fzra);
        break;
    }
}

extern "C" u8 fn_80126EF8(u8* this_) {
    s32 v = *(s32*)(this_ + 0x230);
    if (v == 1 || v == 0xc) {
        return 1;
    }
    return 0;
}

extern "C" void Players_OfferInteractionInArea(void* box, s32 room, s32 h, s32 a, s32 b);
extern "C" s32 Talk_GetRequestingPlayer(s32 h);
extern "C" u8 fn_802300EC(void);
extern "C" u8 Msg_OpenMessage(s32 a, s32 id, s32 h, s32 room, JGeometry::TVec3f pos, s32 c);
extern const f32 lbl_8053CAB4;

static inline s32 fzraTryTalk(u8* p, s32 msg) {
    f32 b2[4];
    b2[0] = *(f32*)(p + 0x60);
    b2[1] = *(f32*)(p + 0x64);
    b2[2] = *(f32*)(p + 0x68);
    b2[3] = *(f32*)(p + 0x6c);
    b2[0] += *(f32*)(p + 0xc);
    b2[1] += *(f32*)(p + 0x10);
    b2[2] += *(f32*)(p + 0xc);
    b2[3] += *(f32*)(p + 0x10);
    Players_OfferInteractionInArea(b2, *(s32*)(p + 0x4), *(s32*)(p + 0x198), 1, 0);
    s32 r = Talk_GetRequestingPlayer(*(s32*)(p + 0x198));
    if (r < 0) {
        return -1;
    }
    if (!fn_802300EC()) {
        return -1;
    }
    JGeometry::TVec3f v = *(JGeometry::TVec3f*)(p + 0xc);
    v.y -= lbl_8053CAB4;
    s32 h = *(s32*)(p + 0x198);
    s32 room = *(s32*)(p + 0x4);
    if (Msg_OpenMessage(r, msg, h, room, v, 0x28)) {
        return r;
    }
    return -1;
}

extern "C" s32 RailRing_CalcVelocity(void* ring, void* pos, f32* vel, s32* id, s16* ang, s16 maxTurn, f32 speed);
extern "C" s32 ClassifyBamAngleToQuadrant(u16 angle);
extern "C" void UpdateEmitterPosition(void* e, void* pos, s32 a, s32 b, s32 c);
extern const f32 lbl_8053CAAC;
extern const f32 lbl_8053CAB0;

static inline u8 fzraFollowRail(u8* p) {
    if (*(s32*)(p + 0x238) <= 0) {
        return 1;
    }
    JGeometry::TVec3f vel;
    vel.x = lbl_8053CAA8;
    vel.y = lbl_8053CAA8;
    vel.z = lbl_8053CAA8;
    *(f32*)(p + 0x260) = lbl_8053CAA4;
    s16 ang = 0;
    s32 id = *(s32*)(p + 0x4);
    JGeometry::TVec3f pos = *(JGeometry::TVec3f*)(p + 0xc);
    if (RailRing_CalcVelocity(p + 0x2b4, &pos, (f32*)&vel, &id, &ang, 0x200, lbl_8053CAB0) == 3) {
        return 1;
    }
    ((JGeometry::TVec3f*)(p + 0x3c))->set(vel);
    *(JGeometry::TVec3f*)(p + 0xc) += *(JGeometry::TVec3f*)(p + 0x3c);
    s32 q = ClassifyBamAngleToQuadrant(ang);
    if (q != *(s32*)(p + 0x284)) {
        AnmSeqCtrl_SetSeq(p + 0x27c, q, 2, 0);
        AnmSeqCtrl_SetFrame(p + 0x27c, lbl_8053CAA8);
    }
    return 0;
}

extern "C" int __float_epsilon[];
static inline void fzraApproach3(f32* x, f32* goal, s32 n) {
    f32 t = n;
    if (t < *(f32*)__float_epsilon) {
        *x = *goal;
    } else {
        *x = (lbl_8053CAA4 / t) * (*goal - *x) + *x;
    }
}

template <typename T>
static inline void fzraApproachT(T* x, T goal, s32 n) {
    f32 t = n;
    if (t < *(f32*)__float_epsilon) {
        *x = goal;
    } else {
        *x += (lbl_8053CAA4 / t) * (goal - *x);
    }
}

template <typename T>
static inline void fzraApproachR(T& x, const T& goal, const f32 t) {
    if (t < *(f32*)__float_epsilon) {
        x = goal;
    } else {
        x = (lbl_8053CAA4 / t) * (goal - x) + x;
    }
}

static inline void fzraApproach2(const f32 t, f32* x, const f32 goal) {
    if (t < *(f32*)__float_epsilon) {
        *x = goal;
    } else {
        *x = (lbl_8053CAA4 / t) * (goal - *x) + *x;
    }
}

static inline void fzraApproach(f32* x, f32 goal, f32 t) {
    if (t < *(f32*)__float_epsilon) {
        *x = goal;
    } else {
        f32 cur = *x;
        *x = (lbl_8053CAA4 / t) * (goal - cur) + cur;
    }
}

static inline void fzraBob(u8* p) {
    JGeometry::TVec3f v(lbl_8053CAA8, lbl_8053CAA8, lbl_8053CAA8);
    *(s32*)(p + 0x248) += 600;
    if (*(s32*)(p + 0x248) >= 0x10000) {
        *(s32*)(p + 0x248) = 0;
    }
    v.z = lbl_8053CAAC * JMath::sincosTable_.sinShort(*(s32*)(p + 0x248)) + lbl_8053CAAC;
    *(f32*)(p + 0x14) = *(f32*)(p + 0x26c) + v.z;
    if (*(u8*)(p + 0x258) != 0) {
        v = *(JGeometry::TVec3f*)(p + 0xc);
        v.x += lbl_8053CAA0;
        UpdateEmitterPosition(*(void**)(p + 0x37c), &v, 0, -1, 1);
        UpdateEmitterPosition(*(void**)(p + 0x380), &v, 0, -1, 1);
    }
}

extern "C" void v06__5ActorFv(void* this_);
extern "C" void Actor_DrawSobSprite(void* this_, const char* name, s32 idx, u8* buf, s32 a, s32 b, s32 c, f32 s0, f32 s1);
extern const char lbl_80464FAC[];
extern "C" void fn_80126F1C(void* this_) {
    u8 buf[0x40];

    v06__5ActorFv(this_);

    *(s32*)(buf + 0x10) = -1;
    *(s32*)(buf + 0x14) = -1;

    for (u8 i = 0; i < 16; i++) {
        buf[i] = i;
    }

    *(s32*)(buf + 0x10) = -1;
    *(s32*)(buf + 0x14) = 0;
    *(s32*)(buf + 0x18) = 0;
    buf[0x1c] = 0;
    buf[0x1d] = 0;
    buf[0x1e] = 0;
    buf[0x1f] = 1;
    buf[0x20] = 1;
    buf[0x21] = 0;
    buf[0x22] = 0;
    buf[0x23] = 0;
    buf[0x24] = 0;
    buf[0x25] = 0;
    buf[0x26] = 1;
    *(s32*)(buf + 0x28) = 3;
    buf[0x2c] = 1;
    buf[0x2d] = 0;
    buf[0x2e] = 0;
    *(s32*)(buf + 0x30) = -1;
    *(s32*)(buf + 0x34) = 0;
    *(s32*)(buf + 0x38) = 2;

    if (*(s32*)((char*)this_ + 0x230) == 0xd || *(s32*)((char*)this_ + 0x230) == 0xe) {
        buf[0x14] = *(s32*)((char*)this_ + 0x254);
        buf[0x15] = *(s32*)((char*)this_ + 0x254);
        buf[0x16] = *(s32*)((char*)this_ + 0x254);
    }

    Actor_DrawSobSprite(this_, lbl_80464FAC, *(s32*)((char*)this_ + 0x28c) + 0x242, buf, 0x407, 0, 0, lbl_8053CAA4, lbl_8053CAA4);
}

extern "C" void v03__5ActorFv(void* this_);
extern "C" u8 fn_801280F8(void* reg);
extern "C" u8 fn_801282E0(void* reg);
extern "C" void fn_801281A4(void* reg);
extern "C" void Players_OfferInteractionInArea(void* box, s32 room, s32 h, s32 a, s32 b);
extern "C" s32 Talk_GetRequestingPlayer(s32 h);
extern "C" u8 fn_802300EC(void);
extern "C" u8 Msg_OpenMessage(s32 a, s32 id, s32 h, s32 room, JGeometry::TVec3f pos, s32 c);
extern "C" void fn_8022FF8C(s32 a, void* box, s32 room, s32 h, s32 b, s32 c);
extern "C" u8 Talk_IsFinished(s32 a, s32 h);
extern "C" s32 RailRing_CalcVelocity(void* ring, void* pos, f32* vel, s32* id, s16* ang, s16 maxTurn, f32 speed);
extern "C" s32 ClassifyBamAngleToQuadrant(u16 angle);
extern "C" void UpdateEmitterPosition(void* e, void* pos, s32 a, s32 b, s32 c);
extern "C" void Players_RegisterArea(void* box, s32 room, s32 h);
extern "C" void fn_801D1C18(void* p);
extern "C" void Camera_AddFocusPoint(void* a, void* pos);
extern "C" u8* gGraphicsMgr;
extern "C" int __float_epsilon[];
extern const f32 lbl_8053CAAC;
extern const f32 lbl_8053CAB0;
extern const f32 lbl_8053CAB4;
extern "C" void fn_80127088(void* this_) {
    u8* p = (u8*)this_;
    v03__5ActorFv(this_);
    *(f32*)(p + 0x260) = lbl_8053CAA4;
    f32 box[4];
    box[0] = *(f32*)(p + 0x60);
    box[1] = *(f32*)(p + 0x64);
    box[2] = *(f32*)(p + 0x68);
    box[3] = *(f32*)(p + 0x6c);
    box[0] += *(f32*)(p + 0xc);
    box[1] += *(f32*)(p + 0x10);
    box[2] += *(f32*)(p + 0xc);
    box[3] += *(f32*)(p + 0x10);
    switch (*(u32*)(p + 0x230)) {
    case 0:
        if (*(s32*)(p + 0x234) > 0) {
            if ((u8)((Actor*)this_)->v11()) {
                fn_80126A4C(this_, 1);
                fn_80126A4C(this_, 0xb);
            } else if (isRoomSwitchSet(GetAreaManager(), *(s32*)(p + 0x234))) {
                fn_80126A4C(this_, 1);
            }
        }
        break;
    case 1: {
        if (fn_801280F8(fn_801283E8())) {
            break;
        }
        if (fn_801282E0(fn_801283E8())) {
            fn_80126A4C(this_, 0xc);
            break;
        }
        s32 r = fzraTryTalk(p, 0x2b7);
        if (r >= 0) {
            *(s32*)(p + 0x23c) = r;
            fn_80126A4C(this_, 2);
        }
        break;
    }
    case 2:
        fn_8022FF8C(*(s32*)(p + 0x23c), box, *(s32*)(p + 0x4), *(s32*)(p + 0x198), 1, 0);
        if (Talk_IsFinished(*(s32*)(p + 0x23c), *(s32*)(p + 0x198))) {
            fn_80126A4C(this_, 1);
        }
        break;
    case 3:
        fn_8022FF8C(*(s32*)(p + 0x23c), box, *(s32*)(p + 0x4), *(s32*)(p + 0x198), 1, 0);
        if (Talk_IsFinished(*(s32*)(p + 0x23c), *(s32*)(p + 0x198))) {
            fn_80126A4C(this_, 4);
        }
        break;
    case 5:
        if (fzraFollowRail(p)) {
            fn_80126A4C(this_, 6);
        }
        break;
    case 6:
        *(s32*)(p + 0x240) += 1;
        if (*(s32*)(p + 0x240) >= 0x1e) {
            fn_80126A4C(this_, 7);
        }
        break;
    case 7:
        *(s32*)(p + 0x244) += 1;
        *(s32*)(p + 0x254) = (0x3c - *(s32*)(p + 0x244)) * 0xff / 0x3c;
        if (*(s32*)(p + 0x244) >= 0x3c) {
            fn_80126A4C(this_, 8);
        }
        break;
    case 8: {
        fzraBob(p);
        if (fn_801280F8(fn_801283E8())) {
            break;
        }
        s32 r = fzraTryTalk(p, 0x3fb);
        if (r >= 0) {
            *(s32*)(p + 0x23c) = r;
            fn_80126A4C(this_, 9);
        }
        break;
    }
    case 9:
        fzraBob(p);
        fn_8022FF8C(*(s32*)(p + 0x23c), box, *(s32*)(p + 0x4), *(s32*)(p + 0x198), 1, 0);
        if (Talk_IsFinished(*(s32*)(p + 0x23c), *(s32*)(p + 0x198))) {
            fn_801281A4(fn_801283E8());
        }
        break;
    case 10:
        *(s32*)(p + 0x24c) += 1;
        *(s32*)(p + 0x254) -= 10;
        if (*(s32*)(p + 0x24c) >= 0x1e) {
            fn_80126A4C(this_, 0x10);
        }
        break;
    case 11:
        fn_80126A4C(this_, 8);
        break;
    case 12:
        *(s32*)(p + 0x250) += 1;
        if (*(s32*)(p + 0x250) >= 0x3c) {
            fn_80126A4C(this_, 0xd);
        }
        break;
    case 13:
        *(s32*)(p + 0x250) -= 1;
        fzraApproachT<s32>((s32*)(p + 0x254), 0xff, *(s32*)(p + 0x250));
        fzraApproachT<f32>((f32*)(p + 0xc), *(f32*)(p + 0x270), *(s32*)(p + 0x250));
        if (*(s32*)(p + 0x250) <= 0) {
            fn_80126A4C(this_, 0xe);
        }
        break;
    case 14:
        *(s32*)(p + 0x250) += 1;
        if (*(s32*)(p + 0x250) >= 0x3c) {
            fn_80126A4C(this_, 0xf);
        }
        break;
    case 4:
    case 15:
    case 16:
        break;
    }
    if (*(u8*)(p + 0x259) != 0) {
        Players_RegisterArea(box, *(s32*)(p + 0x4), *(s32*)(p + 0x198));
    }
    *(f32*)(p + 0x2ac) = *(f32*)(p + 0x260);
    fn_801D1C18(p + 0x27c);
    Camera_AddFocusPoint(*(void**)(gGraphicsMgr + 0x24), p + 0xc);
}

extern "C" void v01__5ActorFv(void* this_);
extern "C" void AnmSeqCtrl_SetSequenceTable(void* p, void* a, s32 b);
extern "C" void AnmSeqCtrl_SetSeq(void* p, s32 a, s32 b, s32 c);
extern "C" void AnmSeqCtrl_SetFrame(void* p, f32 f);
extern "C" void* fn_801283E8(void);
extern "C" void fn_80128398(void* a, void* b);
extern "C" void* GetAreaManager(void);
extern "C" u8 isRoomSwitchSet(void* mgr, s32 kind);
extern "C" void fn_80126A4C(void* this_, s32 flag);
extern "C" void* lbl_8049E400[];
extern "C" const f32 lbl_8053CAD0;
extern "C" const f32 lbl_8053CAD4;
#pragma opt_propagation off
extern "C" void fn_80127958(void* this_) {
    v01__5ActorFv(this_);
    u8* p = (u8*)this_;
    if (*(u32*)(p + 0x90) & 1) {
        *(u8*)(p + 0x258) = 1;
    }
    f32 q3;
    f32 q2;
    f32 q1;
    f32 q0;
    q0 = lbl_8053CAD0;
    q1 = lbl_8053CABC;
    q2 = lbl_8053CAD4;
    q3 = lbl_8053CAA0;
    *(s32*)(p + 0x234) = (*(u32*)(p + 0x90) >> 22) & 0x1f;
    *(s32*)(p + 0x238) = (*(u32*)(p + 0x90) >> 8) & 0xff;
    *(f32*)(p + 0x60) = q0;
    *(f32*)(p + 0x64) = q1;
    *(f32*)(p + 0x68) = q2;
    *(f32*)(p + 0x6c) = q3;
    *(f32*)(p + 0x70) = *(f32*)(p + 0x60);
    *(f32*)(p + 0x74) = *(f32*)(p + 0x64);
    *(f32*)(p + 0x78) = *(f32*)(p + 0x68);
    *(f32*)(p + 0x7c) = *(f32*)(p + 0x6c);
    *(f32*)(p + 0x80) = *(f32*)(p + 0x60);
    *(f32*)(p + 0x84) = *(f32*)(p + 0x64);
    *(f32*)(p + 0x88) = *(f32*)(p + 0x68);
    *(f32*)(p + 0x8c) = *(f32*)(p + 0x6c);
    AnmSeqCtrl_SetSequenceTable(p + 0x27c, lbl_8049E400, 9);
    AnmSeqCtrl_SetSeq(p + 0x27c, 6, 2, 0);
    AnmSeqCtrl_SetFrame(p + 0x27c, lbl_8053CAA8);
    *(u8*)(p + 0x2b6) = 0;
    *(u8*)(p + 0x2b7) = 0;
    *(u8*)(p + 0x2b5) = 0;
    *(u8*)(p + 0x11d) = 0;
    fn_80128398(fn_801283E8(), this_);
    if (*(s32*)(p + 0x234) > 0) {
        if (!(u8)((Actor*)this_)->v11()) {
            void* mgr = GetAreaManager();
            if (isRoomSwitchSet(mgr, *(s32*)(p + 0x234))) {
                fn_80126A4C(this_, 1);
            }
        }
    }
}
#pragma opt_propagation reset
extern "C" void* fn_80127AAC(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        char* p = (char*)this_;
        *(void**)p = lbl_8049E424;
        ReleaseEmitter(*(void**)(p + 0x37c));
        ReleaseEmitter(*(void**)(p + 0x380));
        *(s32*)(p + 0x37c) = 0;
        *(s32*)(p + 0x380) = 0;
        if (p + 0x27c != 0) {
            if (p + 0x2a0 != 0) {
                *(void**)(p + 0x2a0) = lbl_8049CC34;
            }
        }
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

extern "C" void* fn_80127B48(void* this_) {
    __ct__5ActorFv(this_);
    char* p = (char*)this_;
    *(void**)p = lbl_8049E424;
    *(s32*)(p + 0x230) = 0;
    *(s32*)(p + 0x234) = 0;
    *(s32*)(p + 0x238) = 0;
    *(s32*)(p + 0x23c) = -1;
    *(s32*)(p + 0x240) = 0;
    *(s32*)(p + 0x244) = 0;
    *(s32*)(p + 0x248) = 0;
    *(s32*)(p + 0x24c) = 0;
    *(s32*)(p + 0x250) = 0;
    *(s32*)(p + 0x254) = 0xff;
    *(u8*)(p + 0x258) = 0;
    *(u8*)(p + 0x259) = 0;
    *(f32*)(p + 0x25c) = lbl_8053CAA8;
    *(f32*)(p + 0x260) = lbl_8053CAA4;
    *(f32*)(p + 0x264) = lbl_8053CAA8;
    *(f32*)(p + 0x268) = lbl_8053CAA8;
    *(f32*)(p + 0x26c) = lbl_8053CAA8;
    *(f32*)(p + 0x270) = lbl_8053CAA8;
    *(f32*)(p + 0x274) = lbl_8053CAA8;
    *(f32*)(p + 0x278) = lbl_8053CAA8;
    fn_801D267C(p + 0x27c);
    *(s32*)(p + 0x37c) = 0;
    *(s32*)(p + 0x380) = 0;
    return this_;
}

// SinitPoolChain.h generates the guarded initialization and destructor registration for all nine JAS pools.
void __sinit_FZRA_80126A4C_cpp(void) {}

