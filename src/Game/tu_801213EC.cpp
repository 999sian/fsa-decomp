#include "types.h"
#include "Game/ItemBase.h"
#include "JSystem/JGeometry/Box.h"
#include "JSystem/JGeometry/Vec.h"
#include <string.h>
#include "std/math.h"
#include "JSystem/JMath/JMath.h"
// Emit __sinit_tu_801213EC_cpp to initialize the shared JAS pools and register their destructors.
#include "Game/SinitPoolChain.h"

#pragma auto_inline off

typedef JGeometry::TVec3<f32> GameLowVec;

extern "C" void v01__5ActorFv(void* this_);
extern "C" void* GetAreaManager(void);
extern "C" void fn_802D7440(void* p, s32 x);

// Actor slot 23 call with a result and one argument.
class ActorSlot23Calls {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual s32 v21(u8* other);
    virtual s32 v22(u8* other);
    virtual s32 v23(u8* other);
};

namespace {
// Call-only vtable view for the two companion slots at 0x7C and 0xC4.
// This does not define an Actor layout or construct companion objects.
class CompanionCalls {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39(f32*, f32*, s32*);
    virtual void v40(f32*, f32*, s32*);
    virtual void v41(f32*, f32*, s32*);
    virtual void v42(f32*, f32*, s32*);
    virtual void v43(f32*, f32*, s32*);
    virtual void v44(f32*, f32*, s32*);
    virtual void v45(f32*, f32*, s32*);
    virtual void v46(f32*, f32*, s32*);
    virtual u8 v47();
    virtual u8 v48();
    virtual u8 v49();
};

// Call-only vtable view for the seek/turn slots 0x78 and 0x94.
class SeekCalls {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual u8 v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37();
};

struct CompanionSlots {
    u8 pad[0x333];
    u8 field_333;
    u8 pad334[0x10];
    s32 field_344;
    u8 pad348[0x18];
    s32 count;
    s32 handles[4];
};
}

extern "C" {
u8 fn_8023E98C(s32);
u8 fn_8023ED8C(s32);
s32 fn_8023ECF0(s32);
u8 fn_8022D75C(s32);
s32 RailRing_CalcVelocity(void*, JGeometry::TVec2<f32>*, GameLowVec*, s32*, s16*, s32, f32);
u8 Rail_CollectNodeIndicesByRoom(void*, s32, s32, s32);
s32 ClassifyBamAngleToQuadrant(u16);
void* GetActorPool();
u8* ActorPool_GetByHandle(void*, s32);
s32 Actor_CreateByID(void*, u32, u32, const GameLowVec*, s32, s32, s32);
void fn_800FE3EC(void*, s32, const GameLowVec*, u32);
const GameLowVec* GetPlayerPosition(s32);
void ApproachByStep(f32*, f32, f32);
void SpawnParticleEffect(u32, const GameLowVec*, s32, s32, s32, s32, s32, s32, f32);
void Actor_PlaySound(void*, u32, s32);
void AnmSeqCtrl_SetSeq(void*, s32, s32, s32);
void AnmSeqCtrl_SetFrame(void*, f32);
s32 ResolveLinkedPlayerIndex(s32);
u8 fn_80234E30(s32);
u8 fn_80235448(s32);
u8 GetPlayerDrawAlpha(s32);
s32 GetPlayerRoom(s32);
s32 fn_8023E10C(s32);
s32 GetPlayerFormation(s32);
u8 isSamePlayerGroup(s32, s32);
s32 fn_8022E970(s32);
s32 FindPlayerArrowTouchingBox(const f32*, u32, f32*);
s32 fn_8023AB94(const f32*, u32, f32*);
s32 Player_GetFacingByIndex(s32);
void Actor_FindNearestPlayer(void*, s32, s32*, s32*, f32*, f32*, s32, s32);
s32 Game_CountActivePlayers(void*);
u8 Players_GetField_0x454(s32);
u8 Player_IsEnabled(s32);
u16 getMapCellType(f32*);
s32 v17__5ActorFiPf(void*, s32, f32*);
void* __dt__5ActorFv(void*, s32);
void __dl__FPv(void*);
void* __ct__5ActorFv(void*);
void fn_801D267C(void*);
void Players_OfferInteractionInArea(void*, s32, void*, s32, s32);
s32 Talk_GetRequestingPlayer(void*);
u8 fn_802300EC(void);
u8 Msg_OpenMessage(s32, u16, void*, s32, GameLowVec, s32);

extern u8 lbl_8053AAA0;
extern void* gGameContext;
extern s32 lbl_80539F30;
extern const u16 lbl_80464D84[];
extern void* lbl_8049E0C8[];
extern void* lbl_8049CC34[];
extern const f32 lbl_8053C9B0;
extern const f32 lbl_8053C9B4;
extern const f32 lbl_8053C9B8;
extern const f32 lbl_8053C9BC;
extern const f32 lbl_8053C9C0;
extern const f32 lbl_8053C9C4;
extern const f64 lbl_8053C9D0;
extern const f32 lbl_8053C9C8;
extern const f32 lbl_8053C9DC;
extern const f32 lbl_8053C9E0;
extern const f32 lbl_8053C9E4;
extern const f32 lbl_8053C9E8;
extern const f32 lbl_8053C9EC;
extern const f32 lbl_8053C9F4;
extern const f32 lbl_8053C9F8;
extern const f32 lbl_8053C9FC;
extern const f32 lbl_8053CA00;
extern const f32 lbl_8053C9F0;
extern "C" const void* fn_8023E4E4(s32, s32);
extern "C" u8 Player_IsBeingCarried(s32);
extern "C" u16 Map_GetTerrainAtPosition(void*, s32);
extern "C" u8 fn_802DCD0C(void*);
}

// Actor slot 40 call with a u16 angle, a quadrant, a distance, an index and the target.
class ActorSlot40Calls {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(u16*, s32*, f32*, s32*, s32);
};

// Same call at slot 38: the vtable pointer here skips two entries of the view above.
class ActorSlot38Calls {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37();
    virtual void v38(u16*, s32*, f32*, s32*, s32);
};

extern "C" s32 fn_801213EC() { return 0; }
extern "C" s32 fn_801213F4() { return 0; }
extern "C" s32 fn_801213FC() { return 0; }

extern "C" void fn_80121414() {}

extern "C" void fn_80121418() {
    return;
}

extern "C" void fn_8012141C() {}

extern "C" void fn_80121420() {}

extern "C" void fn_80121424() {}

extern "C" s32 fn_80121428() { return 1; }
extern "C" s32 fn_80121430() { return 0; }

extern "C" s32 ActorPool_FindFirstOfType(void*, u32);
extern "C" void Actor_GetHitBox(void*, f32*);
extern const f32 lbl_8053C9CC;
extern "C" u8 Actor_GetPushFromCIRC(u8* self, GameLowVec* push) {
    // Compute the push away from an active CIRC in the same room.
    push->z = 0.0f;
    push->y = 0.0f;
    push->x = 0.0f;
    s32 circHandle = ActorPool_FindFirstOfType(GetActorPool(), 'CIRC');
    if (circHandle < 0) return 0;
    u8* circ = ActorPool_GetByHandle(GetActorPool(), circHandle);
    if (circ == 0) return 0;
    if (*(circ + 0x11c) == 0) return 0;
    if (*(s32*)(self + 4) != *(s32*)(circ + 4)) return 0;
    JGeometry::TBox2<f32> box;
    JGeometry::TBox2<f32> circBox;
    Actor_GetHitBox(self, (f32*)&box);
    Actor_GetHitBox(circ, (f32*)&circBox);
    circBox.i.add(JGeometry::TVec2<f32>(-16.0f, -16.0f));
    circBox.f.add(JGeometry::TVec2<f32>(16.0f, 16.0f));
    JGeometry::TBox2<f32> overlap(box);
    if (overlap.intersect(circBox)) {
        GameLowVec circPos;
        circPos = *(GameLowVec*)(circ + 0xc);
        f32 dx = *(f32*)(self + 0xc) - circPos.x;
        f32 dy = *(f32*)(self + 0x10) - circPos.y;
        push->x = dx;
        push->y = dy;
        push->z = 0.0f;
        push->normalize();
        push->scale(lbl_8053C9CC);
        return 1;
    }
    return 0;
}

extern "C" s32 fn_801216D0(void*, s32 player) {
  if (!fn_8023E98C(player)) {
    return -1;
  }
  for (s32 i = 0; i < 4; ++i) {
    if (fn_8023ED8C(i) && player == fn_8023ECF0(i) && fn_8022D75C(i)) {
      return i;
    }
  }
  return -1;
}

extern "C" void HideLimitMarkers(u8* self) {
    if (self[0x332]) {
        for (s32 i = 0; i < ((CompanionSlots*)self)->count; ++i) {
            u8* actor = ActorPool_GetByHandle(GetActorPool(), ((CompanionSlots*)self)->handles[i]);
            if (actor && *(u32*)(actor + 0x1A0) == 'LIMT') {
                actor[0x11C] = 0;
                ((CompanionSlots*)self)->handles[i] = -1;
            }
        }
    }
}

extern const f32 lbl_8053C9D8;
// Spawns any missing 'LIMT' marker actors in a row left of this actor, then sets each marker's
// visibility, room and displayed level (0..4) from the actor's priority and its timed states.
extern "C" void UpdateLimitMarkers(u8* self, s32 show) {
    if (self[0x332]) {
        if (self[0x332]) {
        s32 i = 0;
        u8* slot = self;
        for (; i < *(s32*)(self + 0x360); i++) {
            if (*(s32*)(slot + 0x364) < 0 && self[0x332] && i < *(s32*)(self + 0x360) && i >= 0) {
                GameLowVec pos(*(GameLowVec*)(self + 0xC));
                pos.x -= lbl_8053C9B0 * (f32)i + lbl_8053C9BC;
                *(s32*)(slot + 0x364) = Actor_CreateByID(GetActorPool(), 'LIMT', *(u32*)(self + 4), &pos, 0, -1, -1);
                s32 handle = *(s32*)(slot + 0x364);
                if (handle >= 0) {
                    u8* marker = ActorPool_GetByHandle(GetActorPool(), handle);
                    if (marker) {
                        marker[0x11D] = 0;
                    }
                }
            }
            slot += 4;
        }
        }
        u8* slot;
        s32 levelOffset;
        s32 i;
        slot = self;
        i = 0;
        levelOffset = 0;
        for (; i < *(s32*)(self + 0x360); i++) {
            u8* marker = ActorPool_GetByHandle(GetActorPool(), *(s32*)(slot + 0x364));
            if (!marker) {
                *(s32*)(slot + 0x364) = -1;
            } else {
                if (self[0x333] != 0 || (u8)show != 0 || self[0x335] != 0) {
                    marker[0x11D] = 1;
                } else {
                    marker[0x11D] = 0;
                }
                if ((u8)show != 0) {
                    if (*(s32*)(self + 0x24C) < 8) {
                        s32 level = *(s32*)(self + 0x108) + 2 - levelOffset;
                        if (level < 0) {
                            level = 0;
                        }
                        if (level >= 4) {
                            level = 4;
                        }
                        *(u32*)(marker + 0x250) = *(u32*)(self + 0x198);
                        *(f32*)(marker + 0x254) = lbl_8053C9D8;
                        *(s32*)(marker + 0x24C) = level;
                    } else if (*(s32*)(self + 0x24C) < 0xC) {
                        s32 level = *(s32*)(self + 0x108);
                        *(u32*)(marker + 0x250) = *(u32*)(self + 0x198);
                        *(f32*)(marker + 0x254) = lbl_8053C9D8;
                        *(s32*)(marker + 0x24C) = level;
                    } else {
                        marker[0x11D] = 0;
                    }
                } else if (self[0x335] != 0) {
                    s32 level = *(s32*)(self + 0x108) - levelOffset;
                    if (level < 0) {
                        level = 0;
                    }
                    if (level >= 4) {
                        level = 4;
                    }
                    *(u32*)(marker + 0x250) = *(u32*)(self + 0x198);
                    *(f32*)(marker + 0x254) = lbl_8053C9D8;
                    *(s32*)(marker + 0x24C) = level;
                } else if (self[0x333] != 0) {
                    if (*(s32*)(self + 0x354) < 0x2D) {
                        s32 level = *(s32*)(self + 0x108) + 2 - levelOffset;
                        if (level < 0) {
                            level = 0;
                        }
                        if (level >= 4) {
                            level = 4;
                        }
                        *(u32*)(marker + 0x250) = *(u32*)(self + 0x198);
                        *(f32*)(marker + 0x254) = lbl_8053C9D8;
                        *(s32*)(marker + 0x24C) = level;
                    } else {
                        s32 level = *(s32*)(self + 0x108) - levelOffset;
                        if (level < 0) {
                            level = 0;
                        }
                        if (level >= 4) {
                            level = 4;
                        }
                        *(u32*)(marker + 0x250) = *(u32*)(self + 0x198);
                        *(f32*)(marker + 0x254) = lbl_8053C9D8;
                        *(s32*)(marker + 0x24C) = level;
                    }
                }
            }
            slot += 4;
            levelOffset += 4;
        }
    }
}

extern "C" void fn_80121ABC(u8* self) {
    lbl_8053AAA0 = 0;
    ((CompanionCalls*)self)->v29();
    if (self[0x332]) {
        CompanionSlots* slots = (CompanionSlots*)self;
        GameLowVec position(*(GameLowVec*)(self + 0xC));
        position.x -= lbl_8053C9BC;
        s32 i = 0;
        u8* p = self;
        for (; i < slots->count; i++) {
            position.x += lbl_8053C9B0;
            *(s32*)(p + 0x364) = Actor_CreateByID(GetActorPool(), 'LIMT',
                *(u32*)(self + 4), &position, 0, -1, -1);
            s32 handle = *(s32*)(p + 0x364);
            if (handle < 0) {
                break;
            }
            u8* actor = ActorPool_GetByHandle(GetActorPool(), handle);
            if (actor) {
                actor[0x11D] = 0;
            }
            p += 4;
        }
    }
}

extern "C" s32 fn_80121BB8(u8* self, const f32* pt, f32 speed) {
    if (*(s32*)(self + 0x35c) <= 0) {
        return 1;
    }
    s16 angle = 0;
    GameLowVec vel(lbl_8053C9B4, lbl_8053C9B4, lbl_8053C9B4);
    s32 player = *(s32*)(self + 4);
    GameLowVec pos(*(GameLowVec*)(self + 0xC));
    pos.x += pt[0];
    pos.y += pt[1];
    GameLowVec p3(pos);
    s32 r31 = RailRing_CalcVelocity(self + 0x268, (JGeometry::TVec2<f32>*)&p3, &vel, &player, &angle, 0x200, speed);
    *(f32*)(self + 0x3C) = vel.x;
    *(f32*)(self + 0x40) = vel.y;
    *(f32*)(self + 0x44) = vel.z;
    *(GameLowVec*)(self + 0xC) += *(GameLowVec*)(self + 0x3C);
    s32 quadrant = ClassifyBamAngleToQuadrant((u16)angle);
    if (quadrant >= 0) {
        *(s32*)(self + 0x374) += 1;
        if (*(s32*)(self + 0x374) >= 10) {
            *(s32*)(self + 0x374) = 10;
        }
        if (*(s32*)(self + 0x374) >= 10) {
            *(s32*)(self + 0x374) = 0;
            *(s32*)(self + 0x98) = quadrant;
            if (quadrant != *(s32*)(self + 0x238)) {
                AnmSeqCtrl_SetSeq(self + 0x230, quadrant, 2, 0);
                AnmSeqCtrl_SetFrame(self + 0x230, lbl_8053C9B4);
            }
        }
    }
    if (r31 == 3 || (r31 == 1 && Rail_CollectNodeIndicesByRoom(self + 0x268, -1, 0, 0) == 1)) {
        return 1;
    }
    return 0;
}

extern "C" s32 fn_80121D68(u8* self) {
    GameLowVec position(*(GameLowVec*)(self + 0xC));
    fn_800FE3EC(self + 0x268, *(s32*)(self + 0x35C), &position,
        *(u32*)(self + 4));
    return 1;
}

extern "C" s32 fn_80121DB0(u8* self) {
    self[0x26A] = 0;
    self[0x26B] = 0;
    self[0x269] = 0;
    return 1;
}

#pragma fp_contract off
#pragma fp_reorder on
#pragma float_opt on
extern "C" f32 fn_80121DC8(u8* self, s32 player) {
    GameLowVec pos;
    pos = *GetPlayerPosition(player);
    f32 x = pos.x - *(f32*)(self + 0xC);
    f32 y = pos.y - *(f32*)(self + 0x10);
    return JMAFastSqrt(x * x + y * y);
}
#pragma fp_reorder reset
#pragma fp_contract reset

extern "C" s32 fn_80121E40(u8* self) {
    switch (*(s32*)(self + 0x98)) {
    case 0:
        ApproachByStep((f32*)(self + 0x3C), lbl_8053C9B4, lbl_8053C9DC);
        break;
    case 1:
        ApproachByStep((f32*)(self + 0x3C), lbl_8053C9B4, lbl_8053C9E0);
        break;
    case 2:
        ApproachByStep((f32*)(self + 0x40), lbl_8053C9B4, lbl_8053C9DC);
        break;
    case 3:
        ApproachByStep((f32*)(self + 0x40), lbl_8053C9B4, lbl_8053C9E0);
        break;
    }
    *(f32*)(self + 0x44) -= lbl_8053C9E4;
    *(GameLowVec*)(self + 0xC) += *(GameLowVec*)(self + 0x3C);
    if (*(f32*)(self + 0x14) <= 0.0f) {
        *(f32*)(self + 0x14) = 0.0f;
        return 1;
    }
    return 0;
}

extern "C" void fn_80121F34(u8* self) {
    *(f32*)(self + 0x44) = lbl_8053C9B4;
    *(f32*)(self + 0x40) = lbl_8053C9B4;
    *(f32*)(self + 0x3C) = lbl_8053C9B4;
    switch (*(s32*)(self + 0x98)) {
    case 0: *(f32*)(self + 0x3C) = lbl_8053C9E8; break;
    case 1: *(f32*)(self + 0x3C) = lbl_8053C9EC; break;
    case 2: *(f32*)(self + 0x40) = lbl_8053C9E8; break;
    case 3: *(f32*)(self + 0x40) = lbl_8053C9EC; break;
    }
    *(f32*)(self + 0x44) = lbl_8053C9C8;
}

extern "C" void fn_80121FA8(u8* self) {
    GameLowVec position(*(GameLowVec*)(self + 0xC));
    position.y += lbl_8053C9F4;
    SpawnParticleEffect(*(u32*)(self + 4), &position, 0x33A, 0, 0, 0, 0, 1, lbl_8053C9F8);
    Actor_PlaySound(self, 0x400ED, 0);
}

extern "C" void fn_8012202C(u8* self) {
    GameLowVec position(*(GameLowVec*)(self + 0xC));
    position.y += lbl_8053C9F4;
    SpawnParticleEffect(*(u32*)(self + 4), &position, 0x33A, 0, 0, 0, 0, 1, lbl_8053C9F8);
    Actor_PlaySound(self, 0x400ED, 0);
    AnmSeqCtrl_SetSeq(self + 0x230, 9, 0, 0);
}

extern "C" void fn_801220C4(u8* self) {
    GameLowVec position(*(GameLowVec*)(self + 0xC));
    position.y += lbl_8053C9F4;
    SpawnParticleEffect(*(u32*)(self + 4), &position, 0x33A, 0, 0, 0, 0, 1, lbl_8053C9F8);
    Actor_PlaySound(self, 0x400ED, 0);
}

static inline s32 CompanionPlayerIndex(const u8* self) {
    s32 player = *(const s32*)(self + 0x344);
    if (player < 0 || player >= 4) return -1;
    return ResolveLinkedPlayerIndex(player);
}
static inline bool PlayerIsHidden(s32 idx) {
    s32 slot = idx;
    for (s32 i = 0; i < 4; i++) {
        if (idx == fn_8023ECF0(i)) {
            slot = i;
            break;
        }
    }
    if (fn_80234E30(slot) || fn_80235448(idx)) {
        return true;
    }
    return false;
}

static inline s32 FindActivePlayerSlot(s32 slot) {
    if (!fn_8023E98C(slot)) {
        return -1;
    }
    for (s32 i = 0; i < 4; i++) {
        if (fn_8023ED8C(i) && slot == fn_8023ECF0(i) && fn_8022D75C(i)) {
            return i;
        }
    }
    return -1;
}

// Follow the assigned player and refresh the companion's facing animation.
extern "C" void fn_80122148(u8* companion) {
    if (CompanionPlayerIndex(companion) < 0) {
        return;
    }
    if (PlayerIsHidden(CompanionPlayerIndex(companion)) || !GetPlayerDrawAlpha(CompanionPlayerIndex(companion))) {
        companion[0x11d] = 0;
    } else {
        companion[0x11d] = 1;
    }
    companion[0x331] = 0;
    GameLowVec targetPosition = *GetPlayerPosition(CompanionPlayerIndex(companion));
    s32 activeSlot = FindActivePlayerSlot(CompanionPlayerIndex(companion));
    if (activeSlot >= 0 && activeSlot != CompanionPlayerIndex(companion)) {
        targetPosition.z = GetPlayerPosition(activeSlot)->z;
    }
    *(s32*)(companion + 0x98) = Player_GetFacingByIndex(CompanionPlayerIndex(companion));
    switch (*(s32*)(companion + 0x98)) {
    case 0:
        targetPosition.x -= lbl_8053C9BC;
        break;
    case 1:
        targetPosition.x += lbl_8053C9BC;
        break;
    case 2:
        targetPosition.y -= lbl_8053C9BC;
        break;
    case 3:
        targetPosition.y += lbl_8053C9BC;
        break;
    }
    *(f32*)(companion + 0x37c) = lbl_8053C9C4;
    if (GetPlayerRoom(CompanionPlayerIndex(companion)) == fn_8023E10C(CompanionPlayerIndex(companion))) {
        *(f32*)(companion + 0xc) = targetPosition.x;
        *(f32*)(companion + 0x10) = targetPosition.y;
        *(f32*)(companion + 0x14) = targetPosition.z;
    } else {
        ApproachByStep((f32*)(companion + 0xc), targetPosition.x, 5.0f);
        ApproachByStep((f32*)(companion + 0x10), targetPosition.y, 5.0f);
    }
    s32 facing = Player_GetFacingByIndex(CompanionPlayerIndex(companion));
    if (facing < 0) {
        return;
    }
    *(s32*)(companion + 0x374) += 1;
    if (*(s32*)(companion + 0x374) >= 10) {
        *(s32*)(companion + 0x374) = 10;
    }
    if (*(s32*)(companion + 0x374) < 10) {
        return;
    }
    *(s32*)(companion + 0x374) = 0;
    *(s32*)(companion + 0x98) = facing;
    if (facing == *(s32*)(companion + 0x238)) {
        return;
    }
    AnmSeqCtrl_SetSeq(companion + 0x230, facing, 2, 0);
    AnmSeqCtrl_SetFrame(companion + 0x230, lbl_8053C9B4);
}

extern "C" void fn_80122548(u8* self) {
    s32 player = *(s32*)(self + 0x344);
    s32 idx;
    if (player < 0 || player >= 4) {
        idx = -1;
    } else {
        idx = ResolveLinkedPlayerIndex(player);
    }
    if (idx >= 0) {
        self[0x331] = 0;
        player = *(s32*)(self + 0x344);
        if (player < 0 || player >= 4) {
            idx = -1;
        } else {
            idx = ResolveLinkedPlayerIndex(player);
        }
        GameLowVec pos = *GetPlayerPosition(idx);
        player = *(s32*)(self + 0x344);
        if (player < 0 || player >= 4) {
            idx = -1;
        } else {
            idx = ResolveLinkedPlayerIndex(player);
        }
        *(s32*)(self + 0x98) = Player_GetFacingByIndex(idx);
        switch (*(s32*)(self + 0x98)) {
        case 0:
            pos.x -= lbl_8053C9BC;
            break;
        case 1:
            pos.x += lbl_8053C9BC;
            break;
        case 2:
            pos.y -= lbl_8053C9BC;
            break;
        case 3:
            pos.y += lbl_8053C9BC;
            break;
        }
        *(f32*)(self + 0x37c) = 0.5f;
        ApproachByStep((f32*)(self + 0xc), pos.x, 2.0f);
        ApproachByStep((f32*)(self + 0x10), pos.y, 2.0f);
        player = *(s32*)(self + 0x344);
        if (player < 0 || player >= 4) {
            idx = -1;
        } else {
            idx = ResolveLinkedPlayerIndex(player);
        }
        s32 n = Player_GetFacingByIndex(idx);
        if (n < 0) {
            return;
        }
        *(s32*)(self + 0x374) += 1;
        if (*(s32*)(self + 0x374) >= 10) {
            *(s32*)(self + 0x374) = 10;
        }
        if (*(s32*)(self + 0x374) < 10) {
            return;
        }
        *(s32*)(self + 0x374) = 0;
        *(s32*)(self + 0x98) = n;
        if (n == *(s32*)(self + 0x238)) {
            return;
        }
        AnmSeqCtrl_SetSeq(self + 0x230, n, 2, 0);
        AnmSeqCtrl_SetFrame(self + 0x230, 0.0f);
    }
}

extern "C" void fn_80122730(u8* self, s32 direction, u8 alternate, u8 throttle) {
    if (direction < 0) {
        return;
    }
    if (throttle) {
        ++*(s32*)(self + 0x374);
        if (*(s32*)(self + 0x374) >= 10) {
            *(s32*)(self + 0x374) = 10;
        }
        if (*(s32*)(self + 0x374) < 10) {
            return;
        }
        *(s32*)(self + 0x374) = 0;
    }
    *(s32*)(self + 0x98) = direction;
    if (alternate) {
        direction += 5;
    }
    if (direction != *(s32*)(self + 0x238)) {
        AnmSeqCtrl_SetSeq(self + 0x230, direction, 2, 0);
        AnmSeqCtrl_SetFrame(self + 0x230, lbl_8053C9B4);
    }
}

extern "C" s32 fn_801227D4(u8* self) {
    ++*(s32*)(self + 0x350);
    if (*(s32*)(self + 0x350) >= 90) {
        *(s32*)(self + 0x350) = 0;
        return 1;
    }
    return 0;
}

extern "C" s32 fn_80122804(u8* self) {
    ++*(s32*)(self + 0x358);
    if (*(s32*)(self + 0x358) >= 15) {
        *(s32*)(self + 0x358) = 0;
        return 1;
    }
    return 0;
}

extern "C" s32 fn_80122834(u8* self) {
    if (*(s32*)(self + 0x108) == 0 && self[0x333] == 0) {
        return 1;
    }
    return 0;
}

extern "C" s32 fn_8012285C(const u8* self) {
    s32 player = *(const s32*)(self + 0x344);
    if (player < 0 || player >= 4) return -1;
    return ResolveLinkedPlayerIndex(player);
}

extern "C" s32 fn_80122898(u8* self, s32 msg) {
    JGeometry::TBox2<f32> box = *(JGeometry::TBox2<f32>*)(self + 0x60);
    box.addPos(*(JGeometry::TVec2<f32>*)(self + 0xC));
    GameLowVec position(*(GameLowVec*)(self + 0xC));
    position.y -= lbl_8053C9C0;
    Players_OfferInteractionInArea(&box, *(s32*)(self + 4), *(void**)(self + 0x198), 1, 0);
    s32 slot = Talk_GetRequestingPlayer(*(void**)(self + 0x198));
    if (slot < 0 || slot >= 4) {
        *(s32*)(self + 0x34C) = -1;
        return -1;
    }
    if (!fn_802300EC()) {
        *(s32*)(self + 0x34C) = -1;
        return -1;
    }
    void* room = *(void**)(self + 0x198);
    s32 player = *(s32*)(self + 4);
    if (Msg_OpenMessage(slot, (u16)msg, room, player, position, 0x28)) {
        *(s32*)(self + 0x34C) = slot;
        return slot;
    }
    *(s32*)(self + 0x34C) = -1;
    return -1;
}

#pragma opt_propagation off
extern "C" u8 fn_801229E4(u8* self) {
    JGeometry::TVec2<f32> position;
    JGeometry::TBox2<f32> box = *(JGeometry::TBox2<f32>*)(self + 0x60);
    box.addPos(*(JGeometry::TVec2<f32>*)(self + 0xC));
    position.x = lbl_8053C9B4;
    position.y = position.x;
    if (FindPlayerArrowTouchingBox((f32*)&box, *(u32*)(self + 4), (f32*)&position) >= 0) return 1;
    return fn_8023AB94((f32*)&box, *(u32*)(self + 4), (f32*)&position) >= 0;
}
#pragma opt_propagation reset
extern "C" void fn_80122A9C(u8* self, f32* x, f32* y, s32* player) {
    f32 offset = lbl_8053C9B4;
    if (((CompanionCalls*)self)->v47()) {
        offset = lbl_8053C9BC;
    }
    switch (Player_GetFacingByIndex(*player)) {
    case 0: *x = lbl_8053C9B8 - offset; *y = lbl_8053C9B4; break;
    case 1: *x = lbl_8053C9BC + offset; *y = lbl_8053C9B4; break;
    case 2: *x = lbl_8053C9B4; *y = lbl_8053C9B8 - offset; break;
    case 3: *x = lbl_8053C9B4; *y = lbl_8053C9BC + offset; break;
    }
}

extern "C" u8 isSamePlayerGroup(s32, s32);
extern "C" void fn_80122B98(u8* self, f32* a, f32* b, s32* out) {
  *a = lbl_8053C9B4;
  *b = lbl_8053C9B4;
  s32 sel;
  s32 i;
  s32 idx = *out;
  if (idx < 0 || idx >= 4) {
    sel = idx;
  } else {
    sel = idx;
    for (i = 0; i < 4; ++i) {
      if (isSamePlayerGroup(i, idx)) {
        sel = i;
      }
    }
  }
  *out = sel;
  f32 v = lbl_8053C9B4;
  if (((CompanionCalls*)self)->v47()) {
    v = lbl_8053C9BC;
  }
  switch (Player_GetFacingByIndex(*out)) {
    case 0:
      *a = -v;
      break;
    case 1:
      *a = v;
      break;
    case 2:
      *b = -v;
      break;
    case 3:
      *b = v;
      break;
  }
}

extern "C" void fn_80122CAC(u8* self, f32* x, f32* y, s32* player) {
    f32 offset = lbl_8053C9B4;
    if (((CompanionCalls*)self)->v47()) {
        offset = lbl_8053C9BC;
    }
    *player = ResolveLinkedPlayerIndex(*player);
    *x = offset;
    *y = lbl_8053C9BC + offset;
}

extern "C" void fn_80122D38(u8* self, f32* x, f32* y, s32* player) {
    f32 offset = lbl_8053C9B4;
    if (((CompanionCalls*)self)->v47()) {
        offset = lbl_8053C9BC;
    }
    switch (Player_GetFacingByIndex(*player)) {
    case 0: *x = lbl_8053C9B8 - offset; *y = lbl_8053C9B0; break;
    case 1: *x = lbl_8053C9C0 + offset; *y = lbl_8053C9B0; break;
    case 2: *x = lbl_8053C9B0; *y = lbl_8053C9B8 - offset; break;
    case 3: *x = lbl_8053C9B0; *y = lbl_8053C9C0 + offset; break;
    }
}

#pragma opt_lifetimes off
extern "C" void fn_80122E34(u8* self, f32* x, f32* y, s32* player) {
    f32 offset = lbl_8053C9B4;
    if (((CompanionCalls*)self)->v47()) {
        offset = lbl_8053C9BC;
    }
    f32 t = 0.5f * (fn_8022E970(*player) - 1) - 0.5f;
    switch (Player_GetFacingByIndex(*player)) {
    case 0:
        *x = lbl_8053C9B8;
        *y = lbl_8053C9BC * t + offset;
        break;
    case 1:
        *x = lbl_8053C9BC;
        *y = lbl_8053C9BC * t + offset;
        break;
    case 2:
        *x = lbl_8053C9B8;
        *y = lbl_8053C9BC * t + offset;
        break;
    case 3:
        *x = lbl_8053C9B8;
        *y = lbl_8053C9BC * t + offset;
        break;
    }
}
#pragma opt_lifetimes reset
extern "C" void fn_80122F6C(u8* self, f32* x, f32* y, s32* player) {
    f32 offset = lbl_8053C9B4;
    if (((CompanionCalls*)self)->v47()) {
        offset = lbl_8053C9BC;
    }
    f32 t = 0.5f * (fn_8022E970(*player) - 1) - 0.5f;
    switch (Player_GetFacingByIndex(*player)) {
    case 0:
        *x = lbl_8053C9BC * t + offset;
        *y = lbl_8053C9BC;
        break;
    case 1:
        *x = lbl_8053C9BC * t + offset;
        *y = lbl_8053C9BC;
        break;
    case 2:
        *x = lbl_8053C9BC * t + offset;
        *y = lbl_8053C9B8;
        break;
    case 3:
        *x = lbl_8053C9BC * t + offset;
        *y = lbl_8053C9BC;
        break;
    }
}

#pragma opt_lifetimes off
#pragma opt_propagation off
// Aims the companion at its target player: a pending forced retarget (+0x334) goes through
// Actor_FindNearestPlayer; otherwise it measures the distance and BAM angle from this actor to the
// player's position plus the form-specific follow offset (vtable slots 39-44), and the angle's quadrant.
extern "C" void fn_8012309C(u8* self, u16* angleOut, s32* quadrantOut, f32* distOut, s32* playerOut, s32 player) {
    if (self[0x334] != 0) {
        Actor_FindNearestPlayer(self, *(s32*)(self + 0x198), (s32*)angleOut, quadrantOut, distOut, (f32*)playerOut, player, 2);
        self[0x334] = 0;
        return;
    }
    s32 target = player;
    s32 idx = target;
    f32 offsetX = 0.0f;
    f32 offsetY = 0.0f;
    switch (GetPlayerFormation(target)) {
    case 0:
        ((CompanionCalls*)self)->v39(&offsetX, &offsetY, &idx);
        break;
    case 1:
        ((CompanionCalls*)self)->v40(&offsetX, &offsetY, &idx);
        break;
    case 2:
        ((CompanionCalls*)self)->v41(&offsetX, &offsetY, &idx);
        break;
    case 3:
        ((CompanionCalls*)self)->v42(&offsetX, &offsetY, &idx);
        break;
    case 5:
        ((CompanionCalls*)self)->v43(&offsetX, &offsetY, &idx);
        break;
    case 4:
    default:
        ((CompanionCalls*)self)->v44(&offsetX, &offsetY, &idx);
        break;
    }
    f32 dx = *(f32*)(self + 0xC) - (offsetX + GetPlayerPosition(idx)->x);
    f32 dist;
    f32 dy = *(f32*)(self + 0x10) - (offsetY + GetPlayerPosition(idx)->y);
    dist = dx * dx + dy * dy;
    // dist = sqrtf(dist), via three Newton steps on the reciprocal square root
    if (dist > 0.0f) {
        double guess = __frsqrte((double)dist);
        guess = 0.5 * guess * (3.0 - guess * guess * dist);
        guess = 0.5 * guess * (3.0 - guess * guess * dist);
        dist = (f32)(dist * (0.5 * guess * (3.0 - guess * guess * dist)));
    } else if (dist < 0.0) {
        dist = NAN;
    } else if (isnan(dist)) {
        dist = NAN;
    }
    {
        *distOut = dist;
        f32 radians = JMath::atanTable_.atan2_(-dx, -dy);
        *angleOut = (u16)(radians * lbl_8053C9F0); // radians to BAM
        *quadrantOut = ClassifyBamAngleToQuadrant(*angleOut);
        *playerOut = target;
    }
}
#pragma opt_propagation reset
#pragma opt_lifetimes reset
extern "C" void fn_80123394(u8* self, s32 arg, f32 a, f32 b, const f32 c, f32 unused, f32 dParam) {
    if (arg < 0) {
        return;
    }
    f32 d = dParam;
    s32 mapped = CompanionPlayerIndex(self);
    if (PlayerIsHidden(mapped) || !GetPlayerDrawAlpha(CompanionPlayerIndex(self))) self[0x11d] = 0;
    else self[0x11d] = 1;
    if (fn_802DCD0C(GetAreaManager())) {
        ((SeekCalls*)self)->v31();
        return;
    }
    if (fn_8022D75C(arg) || FindActivePlayerSlot(arg) >= 0)  {
        if (fn_8023E10C(arg) == 8) {
            ((SeekCalls*)self)->v32();
        } else {
            *(s32*)(self + 4) = GetPlayerRoom(arg);
            self[0x331] = 0;
            ((SeekCalls*)self)->v33();
        }
        return;
    }
    u16 ang = 0;
    s32 quad = 0;
    s32 e = 0;
    f32 dist = lbl_8053C9B4;
    ((ActorSlot38Calls*)self)->v38(&ang, &quad, &dist, &e, arg);
    if (Game_CountActivePlayers(gGameContext) == 1 && GetPlayerFormation(arg) == 5) {
        d = lbl_8053CA00 * d;
    }
    if (dist >= d) {
        ApproachByStep((f32*)(self + 0x380), c, a);
    } else {
        ApproachByStep((f32*)(self + 0x380), lbl_8053C9B4, b);
    }
    *(f32*)(self + 0x3c) = *(f32*)(self + 0x380) * JMath::sincosTable_.mTable[(u32)(ang & 0xffff) >> 5].first;
    *(f32*)(self + 0x40) = *(f32*)(self + 0x380) * JMath::sincosTable_.mTable[(u32)(ang & 0xffff) >> 5].second;
    GameLowVec* pos = (GameLowVec*)(self + 0xc);
    GameLowVec* vel = (GameLowVec*)(self + 0x3c);
    *pos += *vel;
    pos->z = lbl_8053C9B4;
    *(f32*)(self + 0x37c) = PSVECMag(vel) / c;
    if (*(f32*)(self + 0x37c) >= 1.0f) {
        *(f32*)(self + 0x37c) = 1.0f;
    }
    s32 room = *(s32*)(self + 4);
    u8* rooms = (u8*)GetAreaManager() + 0x10000;
    if (rooms[room + 0x31df]) {
        s32 r27 = 0;
        if (((CompanionCalls*)self)->v47()) r27 = 12;
        s32 r29 = r27 + 8;
        if (GetPlayerFormation(arg) != 4) {
            r29 += (fn_8022E970(arg) - 1) * 12;
        }
        if (r29 >= 0x30) {
            r29 = 0x30;
        }
        if (Player_IsBeingCarried(arg)) {
            if (!Map_GetTerrainAtPosition(self + 0xc, 0) || PlayerIsHidden(arg)) {
                *pos = *(GameLowVec*)fn_8023E4E4(arg, r29);
            } else {
                pos->x = ((GameLowVec*)fn_8023E4E4(arg, r29))->x;
                pos->y = pos->y + lbl_8053C9FC;
            }
        } else {
            *pos = *(GameLowVec*)fn_8023E4E4(arg, r29);
        }
        dParam = pos->x - GetPlayerPosition(arg)->x;
        f32 dy = pos->y - GetPlayerPosition(arg)->y;
        f32 ang2 = JMath::atanTable_.atan2_(-dParam, -dy);
        quad = ClassifyBamAngleToQuadrant((u16)(s32)(ang2 * lbl_8053C9F0));
        const GameLowVec& diff = *pos - *(GameLowVec*)(self + 0x18);
        if (PSVECMag(&diff) >= 1.0f) {
            *(f32*)(self + 0x380) = lbl_8053C9C4;
            *(f32*)(self + 0x37c) = lbl_8053C9C4;
        }
    }
    if (PlayerIsHidden(CompanionPlayerIndex(self))) {
        *pos = *(GameLowVec*)GetPlayerPosition(CompanionPlayerIndex(self));
    }
    if (*(f32*)(self + 0x380) <= lbl_8053C9B4) {
        s32 direction = quad;
        if (direction >= 0) {
            *(s32*)(self + 0x374) += 1;
            if (*(s32*)(self + 0x374) >= 10) {
                *(s32*)(self + 0x374) = 10;
            }
            if (*(s32*)(self + 0x374) >= 10) {
                *(s32*)(self + 0x374) = 0;
                *(s32*)(self + 0x98) = direction;
                s32 anim = direction + 5;
                if (anim != *(s32*)(self + 0x238)) {
                    AnmSeqCtrl_SetSeq(self + 0x230, anim, 2, 0);
                    AnmSeqCtrl_SetFrame(self + 0x230, lbl_8053C9B4);
                }
            }
        }
    } else {
        s32 direction = quad;
        if (direction >= 0) {
            *(s32*)(self + 0x374) += 1;
            if (*(s32*)(self + 0x374) >= 10) {
                *(s32*)(self + 0x374) = 10;
            }
            if (*(s32*)(self + 0x374) >= 10) {
                *(s32*)(self + 0x374) = 0;
                *(s32*)(self + 0x98) = direction;
                if (direction != *(s32*)(self + 0x238)) {
                    AnmSeqCtrl_SetSeq(self + 0x230, direction, 2, 0);
                    AnmSeqCtrl_SetFrame(self + 0x230, lbl_8053C9B4);
                }
            }
        }
    }
}

extern "C" void fn_80123AB4(u8* self, s32 arg1, s32 arg2, f32 distance) {
    s32 direction;
    f32 otherDistance;
    f32 nearDistance;
    s32 result;
    Actor_FindNearestPlayer(self, *(s32*)(self + 0x198), &result, &direction,
        &nearDistance, &otherDistance, arg1, arg2);
    s32 selectedDirection = direction;
    if (selectedDirection < 0) {
        return;
    }
    if (nearDistance > distance) {
        return;
    }
    if (selectedDirection < 0) {
        return;
    }
    ++*(s32*)(self + 0x374);
    if (*(s32*)(self + 0x374) >= 10) {
        *(s32*)(self + 0x374) = 10;
    }
    if (*(s32*)(self + 0x374) < 10) {
        return;
    }
    *(s32*)(self + 0x374) = 0;
    *(s32*)(self + 0x98) = selectedDirection;
    s32 animation = selectedDirection + 5;
    if (animation != *(s32*)(self + 0x238)) {
        AnmSeqCtrl_SetSeq(self + 0x230, animation, 2, 0);
        AnmSeqCtrl_SetFrame(self + 0x230, lbl_8053C9B4);
    }
}

extern "C" s32 fn_801F26CC(u8*, const void*);
extern "C" s32 ClassifyBamAngleToQuadrant(u16 angle);
extern const u8 lbl_80464CD8[];
extern const f32 lbl_8053C9F0;
extern "C" s32 fn_80123B94(u8* self) {
    if (!((SeekCalls*)self)->v28()) {
        return 0;
    }
    s32 handle = fn_801F26CC(self, lbl_80464CD8);
    if (handle < 0) {
        return 0;
    }
    u8* actor = ActorPool_GetByHandle(GetActorPool(), handle);
    if (actor != 0) {
        switch (*(s32*)(actor + 0x1a0)) {
        case 0x46495245: {
            s32 st = (*(u32*)(actor + 0x90) >> 6) & 0xf;
            if ((u32)st <= 1 || st == 5 || st == 6) {
                return 0;
            }
        }
        case 0x4f4b544d:
            switch (*(s32*)(actor + 0x230)) {
            case 2:
                return 0;
            }
            break;
        }
    }
    *(s32*)(self + 0x108) -= 2;
    if (*(s32*)(self + 0x108) > 0) {
        if (handle >= 0) {
            u8* a = ActorPool_GetByHandle(GetActorPool(), handle);
            if (a != 0) {
                GameLowVec pos = *(GameLowVec*)(a + 0xc);
                f32 ang = JMath::atanTable_.atan2_(pos.x - *(f32*)(self + 0xc),
                    (pos.y - pos.z) - (*(f32*)(self + 0x10) - *(f32*)(self + 0x14)));
                *(s32*)(self + 0x98) = ClassifyBamAngleToQuadrant((u16)(s32)(ang * lbl_8053C9F0));
            }
        }
        ((SeekCalls*)self)->v35();
    }
    return 1;
}

extern "C" void fn_80123D30(u8* self) {
    if (Game_CountActivePlayers(gGameContext) == 1) {
        *(s32*)(self + 0x360) = 1;
    } else {
        *(s32*)(self + 0x360) = 4;
    }
    *(s32*)(self + 0x108) = *(s32*)(self + 0x360) << 2;
}

#pragma opt_propagation off
extern "C" s32 fn_80123D88(const u8* self) {
    if (self[0x333]) {
        return 0;
    }
    s32 player = *(s32*)(self + 0x344);
    s32 mapped;
    if (player < 0 || player >= 4) {
        mapped = -1;
    } else {
        mapped = ResolveLinkedPlayerIndex(player);
    }
    if (mapped >= 0) {
        player = *(s32*)(self + 0x344);
        if (player < 0 || player >= 4) {
            mapped = -1;
        } else {
            mapped = ResolveLinkedPlayerIndex(player);
        }
        if (mapped < 4) {
            player = *(s32*)(self + 0x344);
            if (player < 0 || player >= 4) {
                mapped = -1;
            } else {
                mapped = ResolveLinkedPlayerIndex(player);
            }
            if (Players_GetField_0x454(mapped)) {
                return 0;
            }
            player = *(s32*)(self + 0x344);
            if (player < 0 || player >= 4) {
                mapped = -1;
            } else {
                mapped = ResolveLinkedPlayerIndex(player);
            }
            if (!Player_IsEnabled(mapped)) {
                return 0;
            }
        }
    }
    return 1;
}
#pragma opt_propagation reset
extern "C" s32 fn_80123E80(u8* self, s32 state) {
    *(s32*)(self + 0x340) = *(s32*)(self + 0x33C);
    *(s32*)(self + 0x33C) = state;
    return 1;
}

extern "C" s32 fn_80123E94() { return 3; }

extern "C" s32 fn_80123E9C(u8* self, s32 arg, f32* data) {
    u16 kind = getMapCellType(data);
    for (s32 i = 0; i < 8; ++i) {
        if (kind == lbl_80464D84[i]) {
            return 0;
        }
    }
    return v17__5ActorFiPf(self, arg, data);
}

extern "C" void v06__5ActorFv(void*);
extern "C" void Actor_DrawSobSprite(void*, void*, s32, DrawRec*, s32, s32, s32, f32, f32);
// Draws the actor. When its child actors are shown (+0x332), they are lined up in a row
// 28 units above it, 12 units apart and centred (handles at +0x364, count at +0x360);
// a child that no longer exists has its handle cleared. While flashing (+0x333) the
// sprite's alpha follows a sine of the flash timer (+0x354), 60 degrees per frame.
extern "C" void ChildRowActor_Draw(u8* self) {
    v06__5ActorFv(self);
    if (self[0x332]) {
        GameLowVec pos(*(GameLowVec*)(self + 0xc));
        pos.y += -28.0f;
        pos.x -= 6.0f * (f32)(*(s32*)(self + 0x360) - 1);
        u8* handles = self;
        s32 i = 0;
        for (; i < *(s32*)(self + 0x360); ++i) {
            u8* child = ActorPool_GetByHandle(GetActorPool(), *(s32*)(handles + 0x364));
            if (!child) {
                *(s32*)(handles + 0x364) = -1;
            } else {
                if (i > 0) pos.x += 12.0f;
                *(GameLowVec*)(child + 0xc) = pos;
            }
            handles += 4;
        }
    }
    DrawRec rec;
    if (self[0x333]) {
        f32 degrees = (f32)(*(s32*)(self + 0x354) * 60);
        f32 alpha;
        if (degrees < 0.0f) {
            alpha = -JMath::sincosTable_.mTable[(u16)(- (2048.0f / 360.0f) * degrees) & 2047].first;
        } else {
            alpha = JMath::sincosTable_.mTable[(u16)((2048.0f / 360.0f) * degrees) & 2047].first;
        }
        *((u8*)&rec.w10 + 3) = (u8)(255.0f * alpha);
    }
    Actor_DrawSobSprite(self, self + 0x384, *(s32*)(self + 0x338) + *(s32*)(self + 0x240), &rec, 0x407, 0, 0, 1.0f, 1.0f);
}

extern "C" void v03__5ActorFv(void* this_);
extern "C" void UpdateLimitMarkers(u8* self, s32 flag);
extern "C" void fn_801D1C18(void* p);
extern "C" void Players_RegisterArea(void* box, s32 player, void* room);
extern "C" void Actor_ResolveTerrainCollision(u8* self, GameLowVec* out, s32 mode);
extern "C" u8 Actor_GetPushFromCIRC(u8* self, GameLowVec* vel);
extern "C" void Camera_AddFocusPoint(void* a, void* b);
extern void* gGraphicsMgr;
extern "C" void fn_80124278(u8* self) {
    v03__5ActorFv(self);
    *(f32*)(self + 0x37c) = lbl_8053C9F8;
    self[0x331] = 1;
    JGeometry::TBox2<f32> box(*(JGeometry::TBox2<f32>*)(self + 0x60));
    box.addPos(*(JGeometry::TVec2<f32>*)(self + 0xC));
    ((CompanionCalls*)self)->v30();
    if (self[0x333] != 0) {
        *(s32*)(self + 0x354) += 1;
        if (*(s32*)(self + 0x354) >= 300) {
            self[0x333] = 0;
            *(s32*)(self + 0x354) = 0;
        }
    }
    if (self[0x335] != 0) {
        *(s32*)(self + 0x378) += 1;
        if (*(s32*)(self + 0x378) >= 90) {
            self[0x335] = 0;
            *(s32*)(self + 0x378) = 0;
        }
    }
    ((CompanionCalls*)self)->v24();
    if (self[0x330] != 0) {
        Players_RegisterArea(&box, *(s32*)(self + 4), *(void**)(self + 0x198));
    }
    if (self[0x331] != 0) {
        GameLowVec out;
        Actor_ResolveTerrainCollision(self, &out, 0);
    }
    GameLowVec vel(lbl_8053C9B4, lbl_8053C9B4, lbl_8053C9B4);
    if (Actor_GetPushFromCIRC(self, &vel)) {
        *(GameLowVec*)(self + 0xC) += vel;
    }
    *(f32*)(self + 0x260) = *(f32*)(self + 0x37c);
    fn_801D1C18(self + 0x230);
    UpdateLimitMarkers(self, *(s32*)(self + 0x108) ? 0 : 1);
    Camera_AddFocusPoint(*(void**)((u8*)gGraphicsMgr + 0x24), self + 0xC);
    ((CompanionCalls*)self)->v34();
}

void v01__5ActorFv(void*);
void* GetAreaManager(void);
void fn_802D7440(void*, s32);
extern "C" void v01__5ActorFv(void*);
extern "C" void* GetAreaManager(void);
extern "C" void fn_802D7440(void*, s32);
extern "C" void fn_80124448(u8* self) {
    v01__5ActorFv(self);
    lbl_80539F30 = *(s32*)(self + 0x198);
    ((CompanionCalls*)self)->v23();
    *(f32*)(self + 0x60) = -7.0f;
    *(f32*)(self + 0x64) = -7.0f;
    *(f32*)(self + 0x68) = 7.0f;
    *(f32*)(self + 0x6c) = 7.0f;
    *(f32*)(self + 0x70) = *(f32*)(self + 0x60);
    *(f32*)(self + 0x74) = *(f32*)(self + 0x64);
    *(f32*)(self + 0x78) = *(f32*)(self + 0x68);
    *(f32*)(self + 0x7c) = *(f32*)(self + 0x6c);
    *(f32*)(self + 0x80) = *(f32*)(self + 0x60);
    *(f32*)(self + 0x84) = *(f32*)(self + 0x64);
    *(f32*)(self + 0x88) = *(f32*)(self + 0x68);
    *(f32*)(self + 0x8c) = *(f32*)(self + 0x6c);
    *(s32*)(self + 0xb8) = 2;
    ((CompanionCalls*)self)->v26();
    ((CompanionCalls*)self)->v27();
    fn_802D7440(GetAreaManager(), 0);
    if (self[0x332]) {
        ((CompanionCalls*)self)->v29();
        if (self[0x332]) {
            s32 i = 0;
            u8* p = self;
            GameLowVec position(*(GameLowVec*)(self + 0xC));
            position.x -= lbl_8053C9BC;
            CompanionSlots* slots = (CompanionSlots*)self;
            for (; i < slots->count; i++) {
                position.x += lbl_8053C9B0;
                *(s32*)(p + 0x364) = Actor_CreateByID(GetActorPool(), 'LIMT',
                    *(u32*)(self + 4), &position, 0, -1, -1);
                s32 handle = *(s32*)(p + 0x364);
                if (handle < 0) {
                    break;
                }
                u8* actor = ActorPool_GetByHandle(GetActorPool(), handle);
                if (actor) {
                    actor[0x11D] = 0;
                }
                p += 4;
            }
        }
    }
}

extern "C" void* fn_80131F0C(void);
extern "C" u8* fn_80131E30(void*, s32);
extern "C" void* GetActorPool();
extern "C" u8* ActorPool_GetByHandle(void*, s32);
extern "C" s32 lbl_80539F30;
extern "C" s32 fn_80124600(u8* self) {
    s32 count;
    u8 flag;
    s32 i;
    s32 ret;

    count = *(s32*)fn_80131F0C();
    if (count == 0) {
        count = lbl_80539F30;
        if (count < 0) {
            return 3;
        }
        {
            u8* actor = ActorPool_GetByHandle(GetActorPool(), count);
            if (actor == 0) {
                return 3;
            }
            actor[0x334] = 1;
            return ((ActorSlot23Calls*)actor)->v21(self);
        }
    }
    flag = 0;
    for (i = 0; i < count; i++) {
        u8* p = fn_80131E30(fn_80131F0C(), i);
        if (p != 0 && *(s32*)(p + 0x1a0) == 0x46415a52) {
            s32 r;
            p[0x334] = 1;
            r = ((ActorSlot23Calls*)p)->v21(self);
            switch (r) {
            case 1:
                return 1;
            case 2:
                flag = 0;
                break;
            case 3:
                break;
            default:
                flag = 0;
                break;
            }
        }
    }
    ret = 2;
    if (flag) {
        ret = 3;
    }
    return ret;
}

extern "C" void* fn_80124740(u8* self, s16 deleting) {
    if (self) {
        *(void***)(self) = lbl_8049E0C8;
        lbl_80539F30 = -1;
        if (self + 0x230) {
            if (self + 0x254) {
                *(void***)(self + 0x254) = lbl_8049CC34;
            }
        }
        __dt__5ActorFv(self, 0);
        if (deleting > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

extern "C" void* fn_801247C8(u8* self, const char* name, s32 kind, u8 companions) {
    __ct__5ActorFv(self);
    *(void***)(self) = lbl_8049E0C8;
    fn_801D267C(self + 0x230);
    self[0x330] = 1;
    self[0x331] = 1;
    self[0x332] = companions;
    self[0x333] = 0;
    self[0x334] = 0;
    self[0x335] = 0;
    *(u16*)(self + 0x336) = 0;
    *(s32*)(self + 0x338) = kind;
    *(s32*)(self + 0x33C) = 0;
    *(s32*)(self + 0x340) = 0;
    *(s32*)(self + 0x344) = -1;
    *(s32*)(self + 0x348) = -1;
    *(s32*)(self + 0x34C) = -1;
    *(s32*)(self + 0x350) = 0;
    *(s32*)(self + 0x354) = 0;
    *(s32*)(self + 0x358) = 0;
    *(s32*)(self + 0x360) = 1;
    *(s32*)(self + 0x374) = -1;
    *(s32*)(self + 0x378) = 0;
    *(f32*)(self + 0x37C) = lbl_8053C9F8;
    *(f32*)(self + 0x380) = lbl_8053C9B4;
    *(s32*)(self + 0x364) = -1;
    *(s32*)(self + 0x368) = -1;
    *(s32*)(self + 0x36C) = -1;
    *(s32*)(self + 0x370) = -1;
    strcpy((char*)(self + 0x384), name);
    return self;
}

// Keep regional definitions that were present before source-tree consolidation.
#if defined(VERSION_G4SE01)
extern "C" void fn_80121404(void) {
}

extern "C" void fn_80121408(void) {
}

extern "C" void fn_8012140C(void) {
}

extern "C" void fn_80121410(void) {
}
#endif
#if defined(VERSION_G4SJ01)
extern "C" void fn_80121404(void) {
    return;
}
#endif
#if defined(VERSION_G4SP01)
extern "C" void fn_80121404(void) {
}

extern "C" void fn_80121408(void) {
}

extern "C" void fn_8012140C(void) {
}

extern "C" void fn_80121410(void) {
}
#endif
#include "JSystem/JAudio/JASFakeMatchFSA.h"
