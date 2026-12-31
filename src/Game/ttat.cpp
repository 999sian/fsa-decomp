// Functions imported from EverydaySimpleDev/FSA-Decomp (CC0).
// TU 801A908C-801AAC8C (TTAT). Remaining functions are not yet decompiled.
#include "Game/RegionalOffsets.h"
#include "types.h"
#define GAME_ACTOR_USE_SDK_VEC
#include "Game/Ttat.h"
#include "JSystem/JMath/JMath.h"
#include "JSystem/JGeometry/Box.h"

extern char* gGraphicsMgr;
extern char* gSoundMgr;
extern char* gGameContext;
extern s32 lbl_8053ABD0;
extern const f32 sTtatZero;
extern const f32 sTtatUnitScale;
extern const f32 lbl_8053E6EC;
extern const f32 lbl_8053E6F0;
extern const f32 lbl_8053E6F4;
extern const f32 lbl_8053E6F8;
extern const f32 lbl_8053E6FC;
extern const f32 lbl_8053E700;

// from src/Game/fn_801A908C.cpp
extern "C" void Ttat_DrawFixedTexture(void* this_);
extern "C" void Ttat_DrawIndexedTexture(void* this_);

// TTAT (vtable lbl_804A2FB0, ctor fn_80200D10, GOMA's direct neighbor -
// see project_fsa_goma_actor_progress.md) cluster, part 1/9. draw()
// dispatcher - calls 2 sub-pieces (Ttat_DrawFixedTexture/Ttat_DrawIndexedTexture).
extern "C" void fn_801A908C(void* this_) {
    s32 state = *(s32*)((char*)this_ + 0x258);
    if (state == 5) {
        goto piece0;
    }
    if (state >= 5) {
        goto skip;
    }
    if (state == 0) {
        goto piece0;
    }
    if (state >= 0) {
        goto piece1;
    }
    goto skip;
piece0:
    Ttat_DrawFixedTexture(this_);
    goto skip;
piece1:
    Ttat_DrawIndexedTexture(this_);
skip:
    return;
}

// from src/Game/TtatStateHelper_801AA8F4.cpp
extern "C" void Actor_PlaySound(void* this_, s32 p1, s32 p2);

// TTAT cluster, part 9/9. Private helper called from state handler #2
// (fn_801A9CF4) - uses Actor_PlaySound (settings-gated event).
extern "C" void fn_801AA8F4(void* this_) {
    char* t = (char*)this_;
    if (*(s32*)(t + 0x234) != 0) {
        return;
    }

    *(s32*)(t + 0x24c) = *(s32*)(t + 0x25c) + *(s32*)(t + 0x240);

    switch (*(s32*)(t + 0x260)) {
    case 0:
        *(s32*)(t + 0x234) = 6;
        *(s32*)(t + 0x240) = *(s32*)(t + 0x240) + 1;
        *(s32*)(t + 0x240) = *(s32*)(t + 0x240) & 1;
        if (*(s32*)(t + 0x240) != 0) {
            Actor_PlaySound(this_, 0x5002c, 0);
        }
        break;
    case 1:
        *(s32*)(t + 0x234) = 5;
        *(s32*)(t + 0x240) = *(s32*)(t + 0x240) + 1;
        if (*(s32*)(t + 0x240) > 3) {
            *(s32*)(t + 0x240) = 3;
            *(u8*)(t + 0x2b0) = 1;
        }
        break;
    case 2:
        *(s32*)(t + 0x234) = 5;
        *(s32*)(t + 0x240) = *(s32*)(t + 0x240) - 1;
        if (*(s32*)(t + 0x240) < 0) {
            *(s32*)(t + 0x240) = 0;
            *(u8*)(t + 0x2b0) = 1;
        }
        break;
    case 3:
        *(s32*)(t + 0x234) = 6;
        *(s32*)(t + 0x240) = *(s32*)(t + 0x240) + 1;
        if (*(s32*)(t + 0x240) > 3) {
            *(s32*)(t + 0x240) = 3;
            *(u8*)(t + 0x2b0) = 1;
        }
        break;
    case 4:
        *(s32*)(t + 0x234) = 6;
        *(s32*)(t + 0x240) = *(s32*)(t + 0x240) - 1;
        if (*(s32*)(t + 0x240) < 0) {
            *(s32*)(t + 0x240) = 0;
            *(u8*)(t + 0x2b0) = 1;
        }
        break;
    default:
        break;
    }
}

extern "C" void Ttat_UpdateParent(void* this_);
extern "C" void fn_801A9CF4(void* this_);
struct TtatTimers { u8 pad[0x234]; s32 t[3]; };
struct TtatHandles { u8 pad[0x270]; s32 handles[4]; };
static inline s32& ttatChildHandle(char* p, s32 index) {
    TtatHandles* slot = (TtatHandles*)(p + index * 4);
    return slot->handles[0];
}

// TTAT update (vtable slot 3)
extern "C" void fn_801A961C(char* this_) {
    switch (*(s32*)(this_ + 0x258)) {
    case 0:
    case 5:
        Ttat_UpdateParent(this_);
        break;
    case 1:
    case 2:
    case 3:
    case 4:
        fn_801A9CF4(this_);
        break;
    }
    for (int i = 0; i < 3; i++) {
        if (((TtatTimers*)this_)->t[i] > 0) {
            ((TtatTimers*)this_)->t[i]--;
        }
    }
}

extern "C" void Camera_AddFocusPoint(void* a, void* b);
extern "C" void* GetParticleSystem(void);
extern "C" void forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(void* mgr, void* emitter);
extern "C" void* SpawnParticleEffect(u32 id, void* pos, s32 type, s32 p4, s32 p5, u32 p6, u32 p7, u32 p8, f32 f);
extern "C" void UpdateEmitterPosition(void* obj, void* p, s32 a, s32 b, s32 c);
extern "C" void* GetActorPool(void);
extern "C" void* ActorPool_GetByHandle(void* mgr, s32 id);
extern "C" void Actor_HitOverlappingPlayers(void* this_, s32 a, s32 b, s32 c);
extern "C" u8 Actor_ResolveTerrainCollision(void* this_, s32 a, s32 b);
extern "C" void Sound_StartBgm(void* obj, s32 a, s32 b, s32 c);
extern u8 sincosTable___5JMath[];
extern u16 sTtatEffectIds[4];
extern "C" s32 fn_801F3D94(void* this_, s32 a);
extern "C" s32 Actor_FindOverlappingPlayer(void* this_, s32 a, s32 b, s32 c, s32 d);
extern "C" s32 Actor_ApplyHit(void* this_, s32 kind, void* pos, s32 a, s32 b, s32 id);
extern "C" void fn_8023B6CC(s32 idx);
extern "C" void PlayMenuSound(void* obj, s32 a, s32 b);
extern "C" s32 ClassifyBamAngleToQuadrant(s32 angle);
extern "C" s32 Actor_CreateByID(void*, u32, s32, void*, s32, s32, s32);
extern const u16 lbl_804A2F18[][2];

extern const f32 lbl_8053E710;
extern const f32 lbl_8053E714;
extern const f32 lbl_8053E718;
extern const f32 lbl_8053E71C;
extern const f32 lbl_8053E720;

static inline f32 ttatSinShort(s16 angle) {
    return *(f32*)(sincosTable___5JMath + (((u16)angle >> 5) << 3));
}
static inline f32 ttatCosShort(s16 angle) {
    return *(f32*)(sincosTable___5JMath + (((u16)angle >> 5) << 3) + 4);
}

static inline void ttatSetMode(char* p, s32 mode) {
    if (*(s32*)(p + 0x260) != mode) {
        *(s32*)(p + 0x260) = mode;
        *(u8*)(p + 0x2b0) = 0;
        *(s32*)(p + 0x234) = 0;
        *(s32*)(p + 0x240) = 0;
        *(s32*)(p + 0x25c) = *(s32*)(p + 0x264) << 3;
        switch (*(s32*)(p + 0x260)) {
        case 2:
            *(s32*)(p + 0x240) = 3;
            break;
        case 4:
            *(s32*)(p + 0x240) = 3;
        case 3:
            *(s32*)(p + 0x25c) += 4;
            break;
        default:
            break;
        }
        *(s32*)(p + 0x24c) = *(s32*)(p + 0x25c) + *(s32*)(p + 0x240);
    }
}

#pragma opt_propagation off
extern "C" void Ttat_UpdateParent(void* actor) {
    // Move the TTAT formation and remove its orbiting children in sequence when depleted.
    f32 speed = sTtatZero;
    char* handles;
    char* positions;
    int phase;
    s32 i;
    Ttat* parent = (Ttat*)actor;
    s32 handle;
    s32 removalHandle;
    f32* childPos;
    int angle;

    void* pos = &parent->field_0C;
    Camera_AddFocusPoint(*(void**)(gGraphicsMgr + 0x24), pos);
    parent->field_7C.y = lbl_8053E6EC;
    parent->field_7C.z = lbl_8053E6EC;
    parent->field_88 = lbl_8053E6F0;
    parent->field_8C = lbl_8053E6F0;

    s32 previousCount = parent->previousCount;
    s32 remaining = parent->remaining;
    if (previousCount != remaining && remaining > 0) {
        parent->pauseTimer = TTAT_PAUSE_FRAMES;
        parent->previousCount = parent->remaining;
        if (*(u32*)&parent->emitter != 0) {
            forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(*(void**)((char*)GetParticleSystem() + 0xc), parent->emitter);
            *(s32*)&parent->emitter = 0;
        }
        parent->emitter = SpawnParticleEffect((s32)parent->field_04, &parent->field_0C, sTtatEffectIds[4 - parent->remaining], 0, 0, 0, 0, 1, sTtatUnitScale);
    }
    UpdateEmitterPosition(parent->emitter, &parent->field_0C, 0, 0, 1);

    switch (parent->remaining) {
    case 4:
        parent->orbitStep = 0x100;
        break;
    case 3:
        parent->orbitStep = 0x200;
        break;
    case 2:
        parent->orbitStep = 0x300;
        break;
    case 1:
        parent->orbitStep = 0x400;
        break;
    case 0:
        if (parent->state != TTAT_REMOVE_CHILDREN) {
            if (*(u32*)&parent->emitter != 0) {
                forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(*(void**)((char*)GetParticleSystem() + 0xc), parent->emitter);
                *(s32*)&parent->emitter = 0;
            }
            parent->state = TTAT_BEGIN_REMOVAL;
        }
        break;
    }

    if (parent->state != TTAT_REMOVE_CHILDREN && parent->state != TTAT_BEGIN_REMOVAL) {
        if (parent->pauseTimer == 0) {
            if (parent->clockwise == 0) {
                parent->orbitAngle = parent->orbitAngle - parent->orbitStep;
            } else {
                parent->orbitAngle = parent->orbitAngle + parent->orbitStep;
            }
        }

        handles = (char*)parent;
        positions = (char*)parent;
        i = 0;
        for (phase = 0; i < TTAT_CHILD_COUNT; i++, handles += 4, positions += 12, phase += TTAT_QUARTER_TURN) {
            void* child;
            handle = *(s32*)(handles + 0x270);
            if (handle != 0) {
                child = ActorPool_GetByHandle(GetActorPool(), handle);
                if (child != 0) {
                    childPos = (f32*)(positions + 0x280);
                    if (parent->pauseRequested == 1) {
                        ((Ttat*)child)->pauseRequested = 1;
                        parent->pauseTimer = TTAT_PAUSE_FRAMES;
                    }
                    angle = (int)parent->orbitAngle;
                    childPos[0] = parent->field_0C.x;
                    angle += (u16)phase;
                    childPos[1] = parent->field_0C.y;
                    childPos[2] = parent->field_0C.z;
                    s32 inwardAngle = (u16)angle + 0x8000;
                    f32 childAngle = (f32)inwardAngle;
                    ((Ttat*)child)->orbitAngle = childAngle;
                    childPos[0] = childPos[0] + lbl_8053E6F4 * *(f32*)(sincosTable___5JMath + (((u16)angle >> 2) & 0x3ff8));
                    childPos[1] = childPos[1] + lbl_8053E6F4 * *(f32*)(sincosTable___5JMath + (((u16)angle >> 2) & 0x3ff8) + 4);
                    *(JGeometry::TVec3<f32>*)&((Ttat*)child)->field_0C = *(JGeometry::TVec3<f32>*)childPos;
                }
            }

            switch (parent->remaining) {
            case 4:
                speed = lbl_8053E6F8;
                break;
            case 3:
                speed = sTtatUnitScale;
                break;
            case 2:
                speed = lbl_8053E6FC;
                break;
            case 1:
                speed = lbl_8053E700;
                break;
            }
            if (parent->pauseTimer == 0) {
                parent->field_3C.x = speed * *(f32*)(sincosTable___5JMath + ((parent->heading >> 2) & 0x3ff8));
                parent->field_3C.y = speed * *(f32*)(sincosTable___5JMath + ((parent->heading >> 2) & 0x3ff8) + 4);
            }
        }

        parent->pauseRequested = 0;
        *(JGeometry::TVec3<f32>*)(&parent->field_0C) += *(JGeometry::TVec3<f32>*)(&parent->field_3C);
        Actor_HitOverlappingPlayers(parent, -100, -1, 1);
    }

    if (parent->soundTimer == 1 && *(u8*)(gGameContext + 0x7f) == 1) {
        if (parent->part != 5 && lbl_8053ABD0 == 0) {
            Sound_StartBgm(gSoundMgr, 0x1000021, 0, 0);
        } else {
            Sound_StartBgm(gSoundMgr, 0x1000004, 0, 0);
        }
    } else {
        parent->soundTimer = parent->soundTimer + 1;
        if (parent->soundTimer == 3) {
            parent->soundTimer = 2;
        }
    }

    switch (parent->state) {
    case TTAT_INIT:
        parent->state = TTAT_PICK_DIRECTION;
        /* fall through */
    case TTAT_PICK_DIRECTION:
        {
            u32* seed=(u32*)(gGameContext+GAME_RNG_SEED);
            union { u32 bits; f32 f; } random;
            *seed = *seed * 0x19660d + 0x3c6ef35f;
            random.bits = (*seed >> 9) | 0x3f800000;
            parent->clockwise = (s32)((random.f-sTtatUnitScale)*lbl_8053E700);
            parent->clockwise &= 1;
        }
        parent->state = TTAT_MOVE;
        /* fall through */
    case TTAT_MOVE:
        if (Actor_ResolveTerrainCollision(parent, 0, 0)) {
            parent->field_3C.z = sTtatZero;
            parent->field_3C.y = sTtatZero;
            parent->field_3C.x = sTtatZero;
            if (parent->clockwise == 0) {
                parent->heading -= TTAT_QUARTER_TURN;
            } else {
                parent->heading += TTAT_QUARTER_TURN;
            }
            parent->state = TTAT_PICK_DIRECTION;
        }
        if (parent->pauseTimer != 0) {
            parent->field_3C.z = sTtatZero;
            parent->field_3C.y = sTtatZero;
            parent->field_3C.x = sTtatZero;
            if (parent->pauseTimer == 1) {
                parent->state = TTAT_PICK_DIRECTION;
            }
        }
        break;
    case TTAT_BEGIN_REMOVAL:
        parent->removalTimer = 0;
        parent->removalIndex = 0;
        parent->field_3C.z = sTtatZero;
        parent->field_3C.y = sTtatZero;
        parent->field_3C.x = sTtatZero;
        parent->state = TTAT_REMOVE_CHILDREN;
        /* fall through */
    case TTAT_REMOVE_CHILDREN:
        if (parent->removalTimer == 0) {
            if (parent->removalIndex > 3) {
                ((Actor*)parent)->v07();
            } else {
                removalHandle = ttatChildHandle((char*)parent, parent->removalIndex);
                if (removalHandle >= 0) {
                    void* childToRemove = ActorPool_GetByHandle(GetActorPool(), removalHandle);
                    if (childToRemove != 0) {
                        ((Actor*)childToRemove)->v07();
                        parent->removalTimer = TTAT_REMOVE_INTERVAL;
                        parent->removalIndex = parent->removalIndex + 1;
                    }
                }
            }
        }
        break;
    }
}

#pragma opt_propagation reset

#pragma opt_propagation off
extern "C" void fn_801A9CF4(void* this_) {
    char* t = (char*)this_;
    s32 target;
    char* c;
    struct H {
        static inline char* get(s32 handle) {
            return (char*)ActorPool_GetByHandle(GetActorPool(), handle);
        }
        static inline void shoot(char* p) {
            char* a;
            s32 handle = Actor_CreateByID(GetActorPool(), 'OKTM', *(s32*)(p + 0x4), p + 0xc, 4, -1, -1);
            if (handle >= 0) {
                a = (char*)ActorPool_GetByHandle(GetActorPool(), handle);
                if (a != 0) {
                    JGeometry::TVec3<f32> v;
                    v.x = lbl_8053E71C * ttatSinShort(lbl_8053E720 + *(f32*)(p + 0x2b4));
                    v.y = lbl_8053E71C * ttatCosShort(lbl_8053E720 + *(f32*)(p + 0x2b4));
                    v.z = sTtatZero;
                    *(JGeometry::TVec3<f32>*)(a + 0x3c) = v;
                    *(s32*)(a + 0x98) = ClassifyBamAngleToQuadrant((s32)*(f32*)(p + 0x2b4));
                }
            }
        }
    };

    *(s32*)(t + 0x108) = 10000;
    fn_801F3D94(this_, 0);
    if (*(s32*)(t + 0x250) > 0 && *(u8*)(t + 0x26c) == 0) {
        if (*(s32*)(t + 0x268) >= 0) {
            c = H::get(*(s32*)(t + 0x268));
            if (c != 0 && *(s32*)(c + 0x250) > 0) {
                *(f32*)(t + 0x60) = lbl_8053E710;
                *(f32*)(t + 0x64) = lbl_8053E710;
                *(f32*)(t + 0x68) = lbl_8053E714;
                *(f32*)(t + 0x6c) = lbl_8053E714;
                s32 r = Actor_FindOverlappingPlayer(this_, 0, 0, 1, -1);
                s32 idx = *(s32*)(t + 0x264) * 2;
                if (r >= 0) {
                    if (r == *(s32*)(t + 0x264)) {
                        Actor_ApplyHit(this_, 0, t + 0xc, 3, 0, -1);
                        *(f32*)(t + 0x60) = sTtatUnitScale;
                        *(f32*)(t + 0x64) = lbl_8053E718;
                        *(f32*)(t + 0x68) = sTtatUnitScale;
                        *(f32*)(t + 0x6c) = lbl_8053E718;
                        Actor_PlaySound(this_, 0x5002d, 0);
                        SpawnParticleEffect(*(s32*)(t + 0x4), t + 0xc, lbl_804A2F18[0][idx], 0, 0, 0, 0, 1, lbl_8053E700);
                        SpawnParticleEffect(*(s32*)(t + 0x4), t + 0xc, lbl_804A2F18[0][idx + 1], 0, 0, 0, 0, 1, lbl_8053E700);
                        *(s32*)(t + 0x250) = 0;
                        *(s32*)(c + 0x250) -= 1;
                    } else {
                        PlayMenuSound(gSoundMgr, 6, -1);
                        *(s32*)(t + 0x244) = 1;
                        SpawnParticleEffect(*(s32*)(t + 0x4), t + 0xc, 0x482, 0, 0, 0, 0, 1, lbl_8053E700);
                        SpawnParticleEffect(*(s32*)(t + 0x4), t + 0xc, 0x483, 0, 0, 0, 0, 1, lbl_8053E700);
                        *(u8*)(c + 0x26c) = 1;
                    }
                    fn_8023B6CC(r);
                    ttatSetMode(t, 3);
                    *(s32*)(t + 0x230) = 7;
                }
            }
        }
        Actor_HitOverlappingPlayers(t, -100, -1, 1);
    }

    switch (*(s32*)(t + 0x230)) {
    case 5:
        *(s32*)(t + 0x244) = 0;
        ttatSetMode(t, 0);
        *(s32*)(t + 0x230) = 6;
    case 6:
        target = *(s32*)(t + 0x268);
        if (target >= 0) {
            c = (char*)ActorPool_GetByHandle(GetActorPool(), target);
            if (c != 0 && *(s32*)(c + 0x250) <= 0) {
                break;
            }
        }
        if (*(u8*)(t + 0x26c) == 1) {
            ttatSetMode(t, 1);
            *(s32*)(t + 0x230) = 10;
        }
        break;
    case 7:
        if (*(u8*)(t + 0x2b0) != 0 && *(u8*)(t + 0x26c) == 1) {
            *(s32*)(t + 0x230) = 8;
        }
        break;
    case 8:
        if (*(s32*)(t + 0x250) == 0) {
            target = *(s32*)(t + 0x268);
            if (target >= 0) {
                c = (char*)ActorPool_GetByHandle(GetActorPool(), target);
                if (c != 0) {
                    *(s32*)(c + 0x250) += 1;
                }
            }
            *(s32*)(t + 0x250) = 1;
        }
        ttatSetMode(t, 4);
        *(s32*)(t + 0x230) = 9;
    case 9:
        if (*(u8*)(t + 0x2b0) == 0) {
            break;
        }
        ttatSetMode(t, 1);
        *(s32*)(t + 0x230) = 10;
    case 10:
        if (*(u8*)(t + 0x2b0) == 0) {
            break;
        }
        if (*(s32*)(t + 0x244) == 0) {
            Actor_PlaySound(this_, 0x5002e, 0);
            H::shoot(t);
        }
        ttatSetMode(t, 2);
        *(s32*)(t + 0x230) = 11;
        break;
    case 11:
        if (*(u8*)(t + 0x2b0) == 1) {
            *(s32*)(t + 0x244) = 0;
            *(u8*)(t + 0x26c) = 0;
            *(s32*)(t + 0x230) = 5;
        }
        break;
    }
    fn_801AA8F4(this_);
}
#pragma opt_propagation reset
extern "C" void __dt__5ActorFv(void* this_, int flag);
extern "C" void __dl__FPv(void* this_);
extern "C" void ReleaseEmitter(void* handle);
extern "C" void fn_80138B7C(void* game);
extern void* lbl_804A2FB0[];
extern char* gGameContext;
extern s32 lbl_8053ABD0;

// TTAT destructor
extern "C" void* fn_801AA464(char* this_, s16 freeFlag) {
    if (this_ != 0) {
        *(void**)this_ = lbl_804A2FB0;
        ReleaseEmitter(*(void**)(this_ + 0x2b8));
        if (*(s32*)(this_ + 0x258) == 0 && *(s32*)(gGameContext + 0x4c) != 9) {
            fn_80138B7C(gGameContext);
        }
        if (*(s32*)(this_ + 0x258) == 5) {
            lbl_8053ABD0--;
        }
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

extern "C" s32 Actor_CreateByID(void*,u32,s32,void*,s32,s32,s32);
extern "C" void Sound_StopBgm(void*,s32);

struct TtatBox {
    f32 left, top, right, bottom;

    void set(f32 min, f32 max) {
        left = min;
        top = min;
        right = max;
        bottom = max;
    }
};

struct TtatRandom {
    u8 pad0[GAME_RNG_SEED];
    u32 seed;

    f32 get_ufloat_1() {
        union {
            f32 f;
            u32 s;
        } out;
        seed = seed * 0x19660d + 0x3c6ef35f;
        out.s = (seed >> 9) | 0x3f800000;
        return out.f - 1.0f;
    }
};

struct TtatWork {
    void* vtable;
    s32 room;
    u8 pad8[4];
    Vec pos;
    u8 pad18[0x48];
    TtatBox hitBox;
    u8 pad70[0x10];
    TtatBox moveBox;
    u32 param;
    u8 pad94[0x1c];
    u32 flags;
    u8 padB4[0x54];
    s32 drawPriority;
    u8 pad10C[0x8c];
    s32 actorId;
    u8 pad19C[0x94];
    s32 state;
    s32 timers[3];
    s32 frame;
    s32 count;
    s32 turnSpeed;
    s32 texture;
    s32 life;
    s32 intro;
    s32 kind;
    s32 baseTexture;
    s32 mode;
    s32 slot;
    s32 parentId;
    u8 hit;
    u8 pad26D[3];
    s32 handles[4];
    Vec childPos[4];
    u8 modeDone;
    u8 pad2B1;
    u16 angle;
    f32 childAngle;
    void* emitter;

    void setMode(s32 newMode) {
        if (mode != newMode) {
            mode = newMode;
            modeDone = 0;
            timers[0] = 0;
            frame = 0;
            baseTexture = slot << 3;
            switch (mode) {
            case 2:
                frame = 3;
                break;
            case 4:
                frame = 3;
            case 3:
                baseTexture += 4;
                break;
            default:
                break;
            }
            texture = baseTexture + frame;
        }
    }
};

extern "C" void fn_801AA508(TtatWork* actor) {
    // Set up a child segment or spawn the four segments for a parent.
    s32 childHandle;

    actor->hitBox.set(-7.0f, 7.0f);
    actor->moveBox.set(-8.0f, 8.0f);
    actor->frame = 0;
    actor->count = 0;
    actor->turnSpeed = 0;
    actor->timers[0] = 0;
    actor->timers[1] = 0;
    actor->timers[2] = 0;
    for (int childIndex = 0; childIndex < TTAT_CHILD_COUNT; childIndex++) {
        actor->handles[childIndex] = -1;
        actor->childPos[childIndex].x = actor->pos.x;
        actor->childPos[childIndex].y = actor->pos.y;
        actor->childPos[childIndex].z = actor->pos.z;
    }
    actor->flags = 0x5040004;
    actor->drawPriority = 10000;
    actor->kind = actor->param & 15;
    actor->parentId = -1;
    actor->baseTexture = 0;
    actor->mode = -1;
    actor->slot = 0;
    actor->intro = 0;
    actor->childAngle = 0.0f;
    actor->angle = 4.0f * ((TtatRandom*)gGameContext)->get_ufloat_1();
    actor->angle &= 3;
    actor->angle <<= 14;
    actor->angle += 0x2000;
    actor->emitter = 0;
    actor->modeDone = 0;
    actor->texture = 0;
    actor->life = 1;
    actor->hit = 0;
    if (actor->kind != 0 && actor->kind != 5) {
        actor->slot = actor->param - 1;
        actor->setMode(0);
        actor->hitBox.set(-7.0f, 7.0f);
        actor->state = 5;
    } else {
        actor->life = 4;
        actor->frame = actor->life;
        actor->moveBox.set(-16.0f, 16.0f);
        actor->emitter = SpawnParticleEffect(actor->room, &actor->pos, sTtatEffectIds[0], 0, 0, 0, 0, 1, 1.0f);
        for (int childIndex = 0; childIndex < TTAT_CHILD_COUNT; childIndex++) {
            actor->handles[childIndex] = Actor_CreateByID(GetActorPool(), 'TTAT', actor->room, &actor->childPos[childIndex], childIndex + 1, -1, -1);
            childHandle = actor->handles[childIndex];
            if (childHandle >= 0) {
                TtatWork* child = (TtatWork*)ActorPool_GetByHandle(GetActorPool(), childHandle);
                if (child != 0) {
                    child->parentId = actor->actorId;
                }
            }
        }
        actor->count = (s32)(2.0f * ((TtatRandom*)gGameContext)->get_ufloat_1());
        actor->count &= 1;
        actor->turnSpeed = 0x100;
        if (actor->kind == 0 || lbl_8053ABD0 != 0) {
            actor->state = TTAT_PICK_DIRECTION;
        } else if (lbl_8053ABD0 == 0) {
            Sound_StopBgm(gSoundMgr, 60);
            actor->state = TTAT_INIT;
            lbl_8053ABD0++;
        }
    }
}
#pragma opt_propagation reset
#include "Game/ItemBase.h"

extern "C" double sin(double);
extern "C" double cos(double);
extern "C" void Actor_DrawTexture(void* this_, void* res, void* rec, f32 a, f32 b, f32 c, s32 d);
extern const f32 sTtatZero;
extern const f32 lbl_8053E6E4;
extern const f32 sTtatUnitScale;
extern char* sTtatTextureNames[];

struct TtatResMgr {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void* get(u32 type, const char* name);
};

static inline void ttatRotScale(f32 m[3][4], f32 rx, const f32* pang, f32 rz, const f32* ps) {
    f32 ry = *pang / lbl_8053E6E4;
    f32 sz, sy, sx, cz, cy, cx;
    sx = sin(rx);
    sy = sin(ry);
    sz = sin(rz);
    cx = cos(rx);
    cy = cos(ry);
    cz = cos(rz);
    f32 cxcz = cx * cz;
    f32 sxsy = sx * sy;
    f32 cxsz = cx * sz;
    f32 sxsz = sx * sz;
    f32 sxcz = sx * cz;
    f32 s = *ps;
    m[0][0] = s * (cy * cz);
    m[1][0] = s * (cy * sz);
    m[2][0] = s * -sy;
    m[0][1] = s * (sxsy * cz - cxsz);
    m[1][1] = s * (sxsy * sz + cxcz);
    m[2][1] = s * (sx * cy);
    m[0][2] = s * (cxcz * sy + sxsz);
    m[1][2] = s * (cxsz * sy - sxcz);
    m[2][2] = s * (cx * cy);
}

/* Draw the fixed UI texture rotated about the Y axis by the actor's orbit angle. */
extern "C" void Ttat_DrawFixedTexture(void* actor) {
    Ttat* ttat = (Ttat*)actor;
    DrawRec options;
    f32 transform[3][4];
    transform[0][3] = sTtatZero;
    transform[1][3] = sTtatZero;
    transform[2][3] = sTtatZero;
    options.b1d = 1;
    ttatRotScale(transform, sTtatZero, &ttat->orbitAngle, sTtatZero, &sTtatUnitScale);
    options.w18 = transform;
    void* texture = (*(TtatResMgr**)(gGameContext + GAME_UI_ARCHIVE))->get('TIMG', sTtatTextureNames[0x20]);
    Actor_DrawTexture(actor, texture, &options, sTtatZero, sTtatZero, sTtatZero, -1);
}

/* Draw the selected UI texture rotated about the Y axis by the actor's orbit angle. */
extern "C" void Ttat_DrawIndexedTexture(void* actor) {
    Ttat* ttat = (Ttat*)actor;
    DrawRec options;
    f32 transform[3][4];
    transform[0][3] = sTtatZero;
    transform[1][3] = sTtatZero;
    transform[2][3] = sTtatZero;
    options.b1d = 2;
    ttatRotScale(transform, sTtatZero, &ttat->orbitAngle, sTtatZero, &sTtatUnitScale);
    options.w18 = transform;
    void* texture = (*(TtatResMgr**)(gGameContext + GAME_UI_ARCHIVE))->get('TIMG', sTtatTextureNames[ttat->textureIndex]);
    Actor_DrawTexture(actor, texture, &options, sTtatZero, sTtatZero, sTtatZero, -1);
}

// Initialize the nine shared JAudio memory pools once and register their destructors.
#include "JSystem/JAudio/JASFakeMatchFSA.h"
