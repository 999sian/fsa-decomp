// TU 0x80212e3c-0x80213e00 (actor ARIJ).
// Function bodies from EverydaySimpleDev/FSA-Decomp (CC0), commit 09725c3.
#include "Game/RegionalOffsets.h"
#include "types.h"
#include "JSystem/JGeometry/Vec.h"

extern const u16 lbl_8046A520[], lbl_8046A534[], lbl_8046A544[], lbl_8046A550[];
const u16* lbl_804A6330[] = {lbl_8046A520, lbl_8046A534, lbl_8046A544, lbl_8046A550};

extern "C" {
void v02__5ActorFv();
void fn_801CDD58();
void v04__5ActorFv();
void v05__5ActorFv();
void v08__5ActorFv();
void v09__5ActorFv();
void v10__5ActorFUlUl();
void v11__5ActorFv();
void v12__5ActorFv();
void v13__5ActorFv();
void v14__5ActorFv();
void v16__5ActorFv();
void v17__5ActorFiPf();
void v18__5ActorFiPf();
void fn_801D0ECC();
void fn_801CECEC();
void fn_801CEB78();
void fn_801CE9F8();
void fn_801CE98C();
void fn_801CE928();
void fn_801CE924();
void fn_801CE920();
void fn_801CE91C();
void fn_801CE918();
void fn_801CE914();
void fn_801CE694();
void fn_801CE594();
void ItemBase_SetVelocityFromDirection();
void fn_801CE4E4();
void fn_801CE120();
void fn_801CE0A4();
void fn_801CE00C();
void* fn_80212E3C(void* this_, s16 freeFlag);
void fn_80212FF4(void* this_);
void fn_80213050(void* this_);
void fn_80213AAC(char* p);
void fn_802132FC(char* p);
void Arij_DrawSprite(char* p);
void Arij_UpdateState(char* p);
}
void* lbl_804A6340[] = {
    0,
    0,
    (void*)fn_80212E3C,
    (void*)fn_80213AAC,
    (void*)v02__5ActorFv,
    (void*)fn_801CDD58,
    (void*)v04__5ActorFv,
    (void*)v05__5ActorFv,
    (void*)Arij_DrawSprite,
    (void*)fn_80212FF4,
    (void*)v08__5ActorFv,
    (void*)v09__5ActorFv,
    (void*)v10__5ActorFUlUl,
    (void*)v11__5ActorFv,
    (void*)v12__5ActorFv,
    (void*)v13__5ActorFv,
    (void*)v14__5ActorFv,
    (void*)fn_80213050,
    (void*)v16__5ActorFv,
    (void*)v17__5ActorFiPf,
    (void*)v18__5ActorFiPf,
    (void*)fn_801D0ECC,
    (void*)fn_801CECEC,
    (void*)fn_801CEB78,
    (void*)fn_801CE9F8,
    (void*)fn_801CE98C,
    (void*)fn_801CE928,
    (void*)fn_801CE924,
    (void*)fn_801CE920,
    (void*)fn_801CE91C,
    (void*)fn_801CE918,
    (void*)fn_801CE914,
    (void*)fn_801CE694,
    (void*)fn_801CE594,
    (void*)ItemBase_SetVelocityFromDirection,
    (void*)fn_801CE4E4,
    (void*)Arij_UpdateState,
    (void*)fn_802132FC,
    (void*)fn_801CE120,
    (void*)fn_801CE0A4,
    (void*)fn_801CE00C,
};

// ---- fn_80212E3C_dtor.cpp ----
extern "C" void __dt__5ActorFv(void* this_, int flag);
#ifndef dtor_80084580
#define dtor_80084580(p) (::operator delete(p))
#endif
extern void* lbl_804A4808[];
extern void* lbl_8049CC34[];

extern "C" void* fn_80212E3C(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        char* p = (char*)this_;
        *(void**)p = lbl_804A6340;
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

// ---- fn_80212ECC.cpp ----
extern "C" void Arij_SetState(char* this_, s32 state);

// fn_80212ECC(this) - called from RUSA's setParams (extab_80212288.s)
// on sub-variant 0, once the spawned ARIJ child handle is confirmed
// valid. Picks a behavior state via Arij_SetState(this, state): state 0
// if flag bit 17 of this->0x230 is set, otherwise state 2 (unless the
// current state this->0x248 is already 2, in which case does
// nothing).
extern "C" void fn_80212ECC(void* this_) {
    s32 flags = *(s32*)((char*)this_ + 0x230);
    if (flags & 0x4000) {
        Arij_SetState((char*)this_, 0);
    } else {
        if (*(s32*)((char*)this_ + 0x248) != 2) {
            Arij_SetState((char*)this_, 2);
        }
    }
}

// ---- fn_80212F14.cpp ----

// fn_80212F14(this) - sibling of fn_80212ECC: same flag-bit-17 gate,
// but the "not yet in this state" target is state 1 (this->0x248==1
// check) instead of state 2.
extern "C" void fn_80212F14(void* this_) {
    s32 flags = *(s32*)((char*)this_ + 0x230);
    if (flags & 0x4000) {
        Arij_SetState((char*)this_, 0);
    } else {
        if (*(s32*)((char*)this_ + 0x248) != 1) {
            Arij_SetState((char*)this_, 1);
        }
    }
}

extern "C" void ItemBase_Init(void* this_);
extern "C" void AnmSeqCtrl_SetSequenceTable(void* obj, void* tbl, s32 n);
extern "C" void AnmSeqCtrl_SetSeq(void* obj, s32 a, s32 b, s32 c);

#define AF32(o) (*(f32*)(p + (o)))
#define AS32(o) (*(s32*)(p + (o)))

// ARIJ field offsets (actor at p).
#define ARIJ_SCALE_X    0x54  // f32
#define ARIJ_SCALE_Y    0x58  // f32
#define ARIJ_BOX_X0     0x60  // f32 hit box: left/top/right/bottom
#define ARIJ_BOX_Y0     0x64
#define ARIJ_BOX_X1     0x68
#define ARIJ_BOX_Y1     0x6c
#define ARIJ_HIT_MASK   0xb0  // s32 hit/collision type bits
#define ARIJ_FLAGS      0x230 // s32: 0x2000 = GBA-side, 0x4000 = retreat
#define ARIJ_STATE      0x248 // s32 ArijState
#define ARIJ_TIMER      0x24c // s32 frames in current state
#define ARIJ_WAIT       0x250 // s32 frames to wait before next state
#define ARIJ_ANIM       0x270 // animation sub-object

#define ARIJ_FLAG_GBA     0x2000
#define ARIJ_FLAG_RETREAT 0x4000

enum ArijState {
    ARIJ_STATE_HIDDEN = 0,
    ARIJ_STATE_IDLE = 1,
    ARIJ_STATE_WAIT = 2,
    ARIJ_STATE_EMERGE = 3,
    ARIJ_STATE_OUT = 4,
    ARIJ_STATE_ATTACK = 5,
    ARIJ_STATE_SINK = 6
};

extern "C" void fn_80212F5C(char* p) {
    AF32(0x10) = AF32(0x10) - 1.0f;
    AF32(0x24) = AF32(0xc);
    AF32(0x28) = AF32(0x10);
    AF32(0x2c) = AF32(0x14);
    AS32(0x230) |= 0x2200;
    AS32(0x108) = 1000;
    AS32(0x244) = AS32(0x108);
    AF32(0x54) = 1.4f;
    AF32(0x58) = 1.4f;
    AF32(0x5c) = 1.4f;
    AF32(0x70) = AF32(0x70) * AF32(0x54);
    AF32(0x78) = AF32(0x78) * AF32(0x54);
    AF32(0x74) = AF32(0x74) * AF32(0x58);
    AF32(0x7c) = AF32(0x7c) * AF32(0x58);
}

// ---- fn_80212FF4.cpp ----
extern "C" void* GetActorPool();
extern "C" void* ActorPool_GetByHandle(void* base, s32 id);
extern "C" void fn_80210D90(void* companion);
extern "C" void v07__5ActorFv(void* this_);

extern "C" void fn_80212FF4(void* this_) {
    s32 id = *(s32*)((char*)this_ + 0x90);
    if (id >= 0) {
        void* base = GetActorPool();
        void* found = ActorPool_GetByHandle(base, id);
        if (found != 0) {
            fn_80210D90(found);
        }
    }
    v07__5ActorFv(this_);
}

// ---- fn_80213050.cpp ----

// fn_80213050(this) - a 3-condition gate on the same RUSA-repel state
// machine as fn_80212ECC/fn_80212F14: if this->0xd4==1 AND
// this->0x248!=0 AND flag bit 17 of this->0x230 is clear, transitions
// to state 4 via Arij_SetState.
extern "C" void fn_80213050(void* this_) {
    u8 flag = *(u8*)((char*)this_ + 0xd4);
    if (flag != 1) {
        return;
    }
    if (*(s32*)((char*)this_ + 0x248) == 0) {
        return;
    }
    s32 flags = *(s32*)((char*)this_ + 0x230);
    if (flags & 0x4000) {
        return;
    }
    Arij_SetState((char*)this_, 4);
}

struct ArijDrawParam {
    ArijDrawParam() : m40(-1), m44(-1) {
        for (u8 i = 0; i < 16; i++) {
            mIdx[i] = i;
        }
    }
    void reset() {
        m40 = -1;
        m44 = 0;
        mMtx = NULL;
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
struct ArijResMgr {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void* get(u32 type, const char* name);
};
extern const char sArijEnemySpriteFile[];
extern char* gGameContext;
extern void* gGraphicsMgr;
extern "C" void Map_DrawSpriteFrame(void* map, void* pos, void* res, f32 a, f32 b, s32 id, ArijDrawParam* prm);
extern "C" void Actor_DrawSprite(void* this_, const char* table, s32 id, ArijDrawParam* prm, f32 f1, f32 f2, s32 mode);

extern "C" void Arij_DrawSprite(char* p) {
    // Draw emerged Arij sprites, showing the alternate GBA frames only in TV rooms.
    if (((JGeometry::TVec3<f32>*)(p + ARIJ_SCALE_X))->isZero() == false) {
        switch (AS32(ARIJ_STATE)) {
        case ARIJ_STATE_HIDDEN:
        case ARIJ_STATE_IDLE:
        case ARIJ_STATE_WAIT:
            break;
        default: {
            s32 spriteId = AS32(0x280) + 0x13d;
            if (AS32(ARIJ_FLAGS) & ARIJ_FLAG_GBA) {
                spriteId += 4;
            }
            ArijDrawParam drawParams;
            f32 scaleMatrix[3][4];
            drawParams.reset();
            scaleMatrix[0][3] = 0.0f;
            scaleMatrix[1][3] = 0.0f;
            scaleMatrix[2][3] = 0.0f;
            f32 scaleY, scaleZ;
            scaleZ = AF32(0x5c);
            scaleY = AF32(ARIJ_SCALE_Y);
            scaleMatrix[0][0] = AF32(ARIJ_SCALE_X);
            scaleMatrix[0][1] = 0.0f;
            scaleMatrix[0][2] = 0.0f;
            scaleMatrix[1][0] = 0.0f;
            scaleMatrix[1][1] = scaleY;
            scaleMatrix[1][2] = 0.0f;
            scaleMatrix[2][0] = 0.0f;
            scaleMatrix[2][1] = 0.0f;
            scaleMatrix[2][2] = scaleZ;
            drawParams.mMtx = scaleMatrix;
            if (AS32(ARIJ_FLAGS) & ARIJ_FLAG_GBA) {
                if (AS32(4) < 8) {
                    void* spriteTable = (*(ArijResMgr**)(gGameContext + GAME_UI_ARCHIVE))->get('SOB ', sArijEnemySpriteFile);
                    Map_DrawSpriteFrame(*(void**)((char*)gGraphicsMgr + 0x20), p + 0xc, spriteTable, 1.0f, 1.0f, spriteId, &drawParams);
                }
            } else {
                s32 drawMode = -1;
                if (AF32(0x14) > 0.0f) {
                    drawMode = 7;
                }
                Actor_DrawSprite(p, sArijEnemySpriteFile, spriteId, &drawParams, 1.0f, 1.0f, drawMode);
            }
            break;
        }
        }
    }
}

extern "C" u8 AnmSeqCtrl_IsEndPass(void* obj);
extern "C" void Actor_PlaySound(void* this_, s32 id, s32 c);
extern "C" void fn_801CE4BC(void* this_);

inline void arijSetBox(char* p, f32 a, f32 b, f32 c, f32 d) {
    AF32(0x60) = a;
    AF32(0x64) = b;
    AF32(0x68) = c;
    AF32(0x6c) = d;
}

#pragma opt_propagation off
extern "C" void fn_802132FC(char* p) {
    if (AS32(0x248) == 4 && AS32(0x278) == 1 && AnmSeqCtrl_IsEndPass(p + 0x270)) {
        Actor_PlaySound(p, 0x50035, 0);
    }
    fn_801CE4BC(p);
    switch (AS32(0x248)) {
    case 3:
    case 6:
        switch (AS32(0x280)) {
        case 0:
            arijSetBox(p, 1.0f, 1.0f, -1.0f, -1.0f);
            break;
        default:
            {
            f32 b;
            f32 a;
            f32 far;
            f32 c;
            f32 d;
            f32 sx;
            f32 sy;
            sx = AF32(0x54);
            sy = AF32(0x58);
            far = 8.0f;
            b = -8.0f * sy;
            a = -8.0f * sx;
            d = far * sy;
            c = far * sx;
            AF32(0x60) = a;
            AF32(0x64) = b;
            AF32(0x68) = c;
            AF32(0x6c) = d;
            }
            break;
        }
        if (AS32(0x248) == 0) {
            AS32(0xb0) = 0;
        } else if (AF32(0x68) - AF32(0x60) > 0.0f && AF32(0x6c) - AF32(0x64) > 0.0f) {
            if (AS32(0x230) & 0x2000) {
                AS32(0xb0) = 0x40004;
            } else {
                AS32(0xb0) = 0x11101;
            }
        } else {
            if (AS32(0x230) & 0x2000) {
                AS32(0xb0) = 0;
            } else {
                AS32(0xb0) = 0x1000;
            }
        }
        break;
    }
}
#pragma opt_propagation reset
struct ArijRGBA { u8 r, g, b, a; };
extern "C" s32 RandomInt(s32 n);
extern "C" u8 fn_801F2B20(void* this_, s32 a);
extern "C" u8 AnmSeqCtrl_IsEndStop(void* obj);
extern "C" u8 ItemBase_ShootAtNearestPlayer(void* this_, u32 type, f32 a, f32 b);
extern "C" void fn_801D22A0(void* obj, s32 a, s32 b);
extern "C" char* SpawnParticleEffect(u32 room, void* pos, f32 scale, s32 id, s32 a, s32 b, s32 c, s32 d, s32 e);
class J3DFrameCtrl { public: BOOL checkPass(f32); };

static inline void arijSpawnDust(char* p) {
    char* e = SpawnParticleEffect(*(u32*)(p + 4), p + 0xc, 1.0f, 0x1da, 0, 0, 0, 0, 1);
    if (e != NULL) {
        *(f32*)(e + 0x98) = AF32(0x54);
        *(f32*)(e + 0x9c) = AF32(0x58);
        *(f32*)(e + 0xa0) = AF32(0x5c);
        f32 sy = AF32(0x58);
        *(f32*)(e + 0xb0) = AF32(0x54);
        *(f32*)(e + 0xb4) = sy;
        ArijRGBA c = *(ArijRGBA*)(*(char**)((char*)gGraphicsMgr + 0x2c) + 4);
        *(u8*)(e + 0xb8) = c.r;
        *(u8*)(e + 0xb9) = c.g;
        *(u8*)(e + 0xba) = c.b;
    }
}

// Per-frame state machine of the ARIJ: hides on retreat, waits, emerges, stays out,
// spits an 'ARSH' projectile at the nearest player while attacking, then sinks again.
extern "C" void Arij_UpdateState(char* p) {
    switch (AS32(ARIJ_STATE)) {
    case ARIJ_STATE_HIDDEN:
    case ARIJ_STATE_IDLE:
    case ARIJ_STATE_WAIT:
        break;
    default:
        fn_801F2B20(p, 0);
        break;
    }
    switch (AS32(ARIJ_STATE)) {
    case ARIJ_STATE_HIDDEN:
        break;
    case ARIJ_STATE_IDLE:
        if (AS32(ARIJ_FLAGS) & ARIJ_FLAG_RETREAT) {
            Arij_SetState(p, ARIJ_STATE_HIDDEN);
        }
        break;
    case ARIJ_STATE_WAIT:
        if (AS32(ARIJ_FLAGS) & ARIJ_FLAG_RETREAT) {
            Arij_SetState(p, ARIJ_STATE_HIDDEN);
        } else if (AS32(ARIJ_TIMER) >= AS32(ARIJ_WAIT)) {
            Arij_SetState(p, ARIJ_STATE_EMERGE);
        }
        break;
    case ARIJ_STATE_EMERGE:
        if (AS32(ARIJ_TIMER) > 1 && AnmSeqCtrl_IsEndStop(p + ARIJ_ANIM)) {
            if (AS32(ARIJ_FLAGS) & ARIJ_FLAG_RETREAT) {
                Arij_SetState(p, ARIJ_STATE_SINK);
            } else {
                Arij_SetState(p, ARIJ_STATE_OUT);
            }
        }
        break;
    case ARIJ_STATE_OUT:
        if (AS32(ARIJ_FLAGS) & ARIJ_FLAG_RETREAT) {
            Arij_SetState(p, ARIJ_STATE_SINK);
        } else if (AS32(ARIJ_TIMER) >= AS32(ARIJ_WAIT) && AnmSeqCtrl_IsEndPass(p + ARIJ_ANIM)) {
            Actor_PlaySound(p, 0x50035, 0);
            Arij_SetState(p, ARIJ_STATE_ATTACK);
        }
        break;
    case ARIJ_STATE_ATTACK:
        if (AS32(ARIJ_FLAGS) & ARIJ_FLAG_RETREAT) {
            Arij_SetState(p, ARIJ_STATE_SINK);
        } else if (AS32(ARIJ_TIMER) > 1) {
            // Fire two frames before the attack animation's end frame.
            if (((J3DFrameCtrl*)(p + 0x294))->checkPass(AS32(0x27c) - 2) &&
                ItemBase_ShootAtNearestPlayer(p, 'ARSH', 1.5f, 300.0f)) {
                Actor_PlaySound(p, 0x50031, 0);
            }
            if (AnmSeqCtrl_IsEndStop(p + ARIJ_ANIM)) {
                Arij_SetState(p, ARIJ_STATE_SINK);
            }
        }
        break;
    case ARIJ_STATE_SINK:
        if (AS32(ARIJ_TIMER) > 1 && AnmSeqCtrl_IsEndStop(p + ARIJ_ANIM)) {
            if (AS32(ARIJ_FLAGS) & ARIJ_FLAG_RETREAT) {
                Arij_SetState(p, ARIJ_STATE_HIDDEN);
            } else {
                Arij_SetState(p, ARIJ_STATE_WAIT);
            }
        } else if (AS32(ARIJ_TIMER) == 16) {
            arijSpawnDust(p);
            Actor_PlaySound(p, 0x50034, 0);
        }
        break;
    }
}

#pragma opt_propagation off
// Switches the ARIJ to a new behavior state: sets its hit box (full box when hidden,
// box scaled by the actor's scale once out), starts the matching animation, sound or
// effect, resets the state timer and recomputes the hit mask from the box size.
extern "C" void Arij_SetState(char* p, s32 state) {
    switch (state) {
    case ARIJ_STATE_HIDDEN:
    case ARIJ_STATE_IDLE:
        if (state == ARIJ_STATE_HIDDEN) {
            AS32(ARIJ_FLAGS) &= ~ARIJ_FLAG_RETREAT;
        }
        arijSetBox(p, 1.0f, 1.0f, -1.0f, -1.0f);
        break;
    case ARIJ_STATE_WAIT:
        arijSetBox(p, 1.0f, 1.0f, -1.0f, -1.0f);
        if (AS32(ARIJ_STATE) == ARIJ_STATE_HIDDEN || AS32(ARIJ_STATE) == ARIJ_STATE_IDLE) {
            AS32(ARIJ_WAIT) = RandomInt(21) + 10;
        } else {
            AS32(ARIJ_WAIT) = RandomInt(121) + 60;
        }
        break;
    case ARIJ_STATE_EMERGE:
        arijSetBox(p, 1.0f, 1.0f, -1.0f, -1.0f);
        AnmSeqCtrl_SetSeq(p + ARIJ_ANIM, 0, 0, 0);
        arijSpawnDust(p);
        Actor_PlaySound(p, 0x50033, 0);
        break;
    case ARIJ_STATE_OUT: {
        {
        f32 top;
        f32 left;
        f32 farScale;
        f32 right;
        f32 bottom;
        f32 sx;
        f32 sy;
        sx = AF32(ARIJ_SCALE_X);
        sy = AF32(ARIJ_SCALE_Y);
        top = -8.0f * sy;
        left = -8.0f * sx;
        farScale = 8.0f;
        bottom = farScale * sy;
        right = farScale * sx;
        AF32(ARIJ_BOX_X0) = left;
        AF32(ARIJ_BOX_Y0) = top;
        AF32(ARIJ_BOX_X1) = right;
        AF32(ARIJ_BOX_Y1) = bottom;
        }
        AS32(ARIJ_WAIT) = RandomInt(61) + 30;
        fn_801D22A0(p + ARIJ_ANIM, 1, 2);
        Actor_PlaySound(p, 0x50035, 0);
        break;
    }
    case ARIJ_STATE_ATTACK: {
        {
        f32 top;
        f32 left;
        f32 farScale;
        f32 right;
        f32 bottom;
        f32 sx;
        f32 sy;
        sx = AF32(ARIJ_SCALE_X);
        sy = AF32(ARIJ_SCALE_Y);
        top = -8.0f * sy;
        left = -8.0f * sx;
        farScale = 8.0f;
        bottom = farScale * sy;
        right = farScale * sx;
        AF32(ARIJ_BOX_X0) = left;
        AF32(ARIJ_BOX_Y0) = top;
        AF32(ARIJ_BOX_X1) = right;
        AF32(ARIJ_BOX_Y1) = bottom;
        }
        AnmSeqCtrl_SetSeq(p + ARIJ_ANIM, 2, 0, 0);
        break;
    }
    case ARIJ_STATE_SINK: {
        {
        f32 top;
        f32 left;
        f32 farScale;
        f32 right;
        f32 bottom;
        f32 sx;
        f32 sy;
        sx = AF32(ARIJ_SCALE_X);
        sy = AF32(ARIJ_SCALE_Y);
        top = -8.0f * sy;
        left = -8.0f * sx;
        farScale = 8.0f;
        bottom = farScale * sy;
        right = farScale * sx;
        AF32(ARIJ_BOX_X0) = left;
        AF32(ARIJ_BOX_Y0) = top;
        AF32(ARIJ_BOX_X1) = right;
        AF32(ARIJ_BOX_Y1) = bottom;
        }
        AnmSeqCtrl_SetSeq(p + ARIJ_ANIM, 3, 0, 0);
        break;
    }
    }
    AS32(ARIJ_TIMER) = 0;
    AS32(ARIJ_STATE) = state;
    if (AS32(ARIJ_STATE) == ARIJ_STATE_HIDDEN) {
        AS32(ARIJ_HIT_MASK) = 0;
    } else if (AF32(ARIJ_BOX_X1) - AF32(ARIJ_BOX_X0) > 0.0f &&
               AF32(ARIJ_BOX_Y1) - AF32(ARIJ_BOX_Y0) > 0.0f) {
        if (AS32(ARIJ_FLAGS) & ARIJ_FLAG_GBA) {
            AS32(ARIJ_HIT_MASK) = 0x40004;
        } else {
            AS32(ARIJ_HIT_MASK) = 0x11101;
        }
    } else {
        if (AS32(ARIJ_FLAGS) & ARIJ_FLAG_GBA) {
            AS32(ARIJ_HIT_MASK) = 0;
        } else {
            AS32(ARIJ_HIT_MASK) = 0x1000;
        }
    }
}
#pragma opt_propagation reset

extern "C" void fn_80213AAC(char* p) {
    ItemBase_Init(p);
    AF32(0x60) = 1.0f;
    AF32(0x64) = 1.0f;
    AF32(0x68) = -1.0f;
    AF32(0x6c) = -1.0f;
    AF32(0x70) = -8.0f;
    AF32(0x74) = -8.0f;
    AF32(0x78) = 8.0f;
    AF32(0x7c) = 8.0f;
    AF32(0x80) = 1.0f;
    AF32(0x84) = 1.0f;
    AF32(0x88) = -1.0f;
    AF32(0x8c) = -1.0f;
    AS32(0xb0) = 0;
    AS32(0x98) = 2;
    AS32(0x230) |= 0x80;
    AF32(0x10) = AF32(0x10) - 2.0f;
    AF32(0x24) = AF32(0xc);
    AF32(0x28) = AF32(0x10);
    AF32(0x2c) = AF32(0x14);
    AS32(0x248) = 0;
    AS32(0x24c) = 0;
    AS32(0x250) = -1;
    AF32(0x254) = 0.0f;
    AF32(0x258) = 0.0f;
    AnmSeqCtrl_SetSequenceTable(p + 0x270, lbl_804A6330, 4);
    AnmSeqCtrl_SetSeq(p + 0x270, 1, 2, 0);
}

// ---- Arij_ctor_80213BA0.cpp ----
extern "C" void* fn_801D0F40(void* this_);

extern "C" void* fn_80213BA0(void* this_) {
    fn_801D0F40(this_);
    *(void**)this_ = lbl_804A6340;
    return this_;
}


#include "JSystem/JAudio/JASFakeMatchFSA.h"
