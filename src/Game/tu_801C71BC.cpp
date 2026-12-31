#include "Game/RegionalOffsets.h"
#include "types.h"
#include "JSystem/JGeometry/Vec.h"
#include "Game/SinitPoolChain.h"
#include "JSystem/JMath/JMath.h"
#pragma dont_inline on
extern "C" void fn_801C8B50(char* this_);
#pragma dont_inline reset
extern "C" void Slk2_SetState(void* this_, s32 state);
extern "C" u8 fn_800FD4C0(void* ring, u8 a, u8 b);
extern "C" JGeometry::TVec3<f32> Rail_GetNodePos(void* ring, u8 i);
extern "C" void Rail_Step(void* p, s32 n);
extern "C" void* GetCurrentSlotPtr(void* thisPtr);
extern "C" s32 RandomInt(s32 n);

struct TndrG { u8 pad[0x131df]; u8 arr[4]; };
struct TndrMotion { u8 pad[0x2a8]; s32 state; JGeometry::TVec2<f32> points[2]; };
extern "C" u8 Rail_HasNeighborWithDifferentId(void* ring, u8 i);
extern "C" s32 Rail_GetNodeRoom(void* ring, u8 i);
extern "C" u8 fn_801CC9F8(void* p, s32 room);
extern "C" u16 getMapCellType(void* p, s32 room);
extern "C" u8 fn_801CAEF4(char* this_, void* p, s32 room);
extern "C" void fn_801C9234(char* this_, f32* out);
extern "C" void* gGameContext;
extern "C" f32 lbl_8053EEF4;
extern "C" f32 lbl_8053EF04;
extern "C" f32 lbl_8053EED4;
extern "C" TndrG* GetAreaManager(void);
extern "C" u32 fn_800FD548(void* ring, u8 i);
extern "C" u8 ItemBase_IsPathBlocked(void* this_, void* a, void* b, s32 c);
extern "C" void* GetCurrentSlotPtr(void* thisPtr);
extern "C" f32 lbl_8053EEC8;
extern "C" void fn_800FDE38(void* p);
extern "C" void Tndr_UpdateRailTarget(char* this_, s32 a, s32 b);
extern "C" s16 fn_801D02E0(char* this_, void* p);
extern "C" u8 Rail_CollectNodeIndicesByRoom(void* ring, s32 id, u8* buf, s32 n);
extern "C" s32 RandomInt(s32 n);

extern "C" f32 lbl_8053EECC;
extern "C" f32 lbl_8053EED0;
extern "C" f32 lbl_8053EED4;
extern "C" const f32 lbl_8053EED8;
extern "C" f32 lbl_8053EEDC;
extern "C" f32 lbl_8053EEE0;
extern "C" f32 lbl_8053EEE4;
extern "C" void* lbl_8053AC98;

extern "C" void fn_801C71BC(char* this_) {
    u8 done;
    u8 ca;
    u8 c9;
    u8 c8;
    u8 a;
    u8 b;
    u8 c;
    u8* s;
    s32 t;

    *(u32*)(this_ + 0x230) &= 0xffefffff;
    if (!(*(u32*)(this_ + 0x230) & 0x2000000)) {
        done = 0;
        a = ((u8*)GetCurrentSlotPtr(this_ + 0x358))[3];
        Rail_Step(GetCurrentSlotPtr(this_ + 0x358), 1);
        b = ((u8*)GetCurrentSlotPtr(this_ + 0x358))[3];
        s = (u8*)GetCurrentSlotPtr(this_ + 0x358);
        if (a < s[2]) {
            s[3] = a;
        }
        Rail_Step(GetCurrentSlotPtr(this_ + 0x358), -1);
        c = ((u8*)GetCurrentSlotPtr(this_ + 0x358))[3];
        s = (u8*)GetCurrentSlotPtr(this_ + 0x358);
        if ((u8)(s8)a < s[2]) {
            s[3] = a;
        }
        if (&c8 != 0) {
            c8 = c;
        }
        if (&c9 != 0) {
            c9 = a;
        }
        if (&ca != 0) {
            ca = b;
        }
        if (fn_800FD4C0(GetCurrentSlotPtr(this_ + 0x358), c9, c8) ||
            fn_800FD4C0(GetCurrentSlotPtr(this_ + 0x358), c9, ca)) {
            *(s32*)(this_ + 0x2a8) = 0;
            *(u32*)(this_ + 0x230) &= 0xfffdefff;
            *(u32*)(this_ + 0x230) |= 0x400000;
            const JGeometry::TVec3<f32>& pos = Rail_GetNodePos(GetCurrentSlotPtr(this_ + 0x358), 0xff);
            done = 1;
            *(f32*)(this_ + 0x32c) = pos.x;
            *(f32*)(this_ + 0x330) = pos.y;
            *(f32*)(this_ + 0x334) = pos.z;
        }
        if (done) {
            return;
        }
    }
    fn_801C8B50(this_);
    t = RandomInt(0x4001) - 0x2000;
    *(s16*)(this_ + 0x33c) += t;
    if (!(*(u32*)(this_ + 0x524) & 0x40)) {
        Slk2_SetState(this_, 0x1c);
    }
}

extern "C" void Slk2_BeginRailRoomChange(char* this_);
extern "C" u8 fn_801C5340(void);
extern "C" u8 fn_801C53C4(char* this_);
extern "C" BOOL Slk2_CheckReachedTarget(char* this_);
extern "C" s32 Actor_FindPlayerInRange(void* p, void* pos, f32 radius);
extern "C" s32 Actor_AngleToPlayerRecord(void* p, s32 id = -1);
extern "C" u8 fn_801D0DD4(void* p);
extern "C" u8 TileMgr_TrySwapPairTile(void* p, void* pos, s32 room);
extern "C" u8 fn_801CCB1C(void* p, s32 room);
extern "C" void ApproachAngleS16(void* p, s32 v, s32 n);
#pragma opt_lifetimes off
static inline void getSlotNeighbours(char* this_, u8* prev, u8* next) {
    u32 c;
    u32 b;
    u32 a = ((u8*)GetCurrentSlotPtr(this_+0x358))[3];
    Rail_Step(GetCurrentSlotPtr(this_+0x358),1);
    b = ((u8*)GetCurrentSlotPtr(this_+0x358))[3];
    u8* s = (u8*)GetCurrentSlotPtr(this_+0x358);
    if(a<s[2]) s[3]=a;
    Rail_Step(GetCurrentSlotPtr(this_+0x358),-1);
    c = ((u8*)GetCurrentSlotPtr(this_+0x358))[3];
    s=(u8*)GetCurrentSlotPtr(this_+0x358);
    if((u8)(s8)a<s[2]) s[3]=a;
    if(prev) *prev=c;
    if(next) *next=b;
}

static inline bool isRailSlotInRoom(char* this_, u8 slot) {
    s32 room = *(s32*)(this_ + 0x4);
    return room == Rail_GetNodeRoom(GetCurrentSlotPtr(this_ + 0x358), slot);
}

static inline bool isNeighbourInRoom(char* this_, const u8& slot) {
    s32 room = *(s32*)(this_ + 0x4);
    return room == Rail_GetNodeRoom(GetCurrentSlotPtr(this_ + 0x358), slot);
}

static inline bool isCurrentSlotInRoom(char* this_) {
    return isRailSlotInRoom(this_, 0xff);
}

static inline u8 checkAbove(char* this_) {
    JGeometry::TVec3<f32> pos;
    f32 z;
    f32 y = *(f32*)(this_ + 0x10) - lbl_8053EED4;
    s32 room = *(s32*)(this_ + 0x4);
    z = *(f32*)(this_ + 0x14);
    pos.x = *(f32*)(this_ + 0xc);
    pos.y = y;
    pos.z = z;
    return TileMgr_TrySwapPairTile(lbl_8053AC98, &pos, room);
}

static inline void faceRandomSide(char* this_) {
    JMARandFast* rnd = (JMARandFast*)((u8*)gGameContext + GAME_RNG_SEED);
    if (rnd->get_ufloat_1() < lbl_8053EED8) {
        *(s16*)(this_ + 0x33c) = 0x4000;
    } else {
        *(s16*)(this_ + 0x33c) = -0x4000;
    }
}

// Turns sideways towards a neighbouring rail slot, or to a random side when that slot
// is in another room.
static inline void turnToNeighbourSlot(char* this_) {
    u8 prev;
    u8 next;
    getSlotNeighbours(this_, &prev, &next);
    if (((u8*)GetCurrentSlotPtr(this_ + 0x358))[1] != 0) {
        if (isNeighbourInRoom(this_, prev)) {
            if (*(f32*)(this_ + 0xc) < Rail_GetNodePos(GetCurrentSlotPtr(this_ + 0x358), prev).x) {
                *(s16*)(this_ + 0x33c) = 0x4000;
            } else {
                *(s16*)(this_ + 0x33c) = -0x4000;
            }
        } else {
            faceRandomSide(this_);
        }
    } else {
        if (isNeighbourInRoom(this_, next)) {
            if (*(f32*)(this_ + 0xc) < Rail_GetNodePos(GetCurrentSlotPtr(this_ + 0x358), next).x) {
                *(s16*)(this_ + 0x33c) = 0x4000;
            } else {
                *(s16*)(this_ + 0x33c) = -0x4000;
            }
        } else {
            faceRandomSide(this_);
        }
    }
}

// True when the actor found nearby lies within the facing angle.
static inline bool isTargetAhead(char* this_) {
    bool ahead = false;
    s32 target = Actor_FindPlayerInRange(this_, this_ + 0xc, lbl_8053EEDC);
    if (target >= 0) {
        s16 toTarget = Actor_AngleToPlayerRecord(this_, target);
        f32 angle = (s16)(*(s16*)(this_ + 0x33c) - toTarget);
        angle = __fabsf(angle);
        if (lbl_8053EEE0 * angle <= lbl_8053EEE4) {
            ahead = true;
        }
    }
    return ahead;
}

#pragma opt_lifetimes reset

#pragma opt_lifetimes off
#include "Game/Slk2Rail.h"
#include "Game/TenderRail.h"
extern "C" void fn_801C7370(char* slk2, u8 refreshTarget) {
    // Follow the rail and switch states as players enter or leave range.
    JMARandFast* rnd;
    BOOL reachedTarget;
    s16 targetAngle;
    u8 stateChangeBlocked;

    if (!(*(u32*)(slk2 + 0x230) & SLK2_IGNORE_PLAYER_RANGE)) {
        if (fn_801C5340()) {
            *(u32*)(slk2 + 0x230) |= SLK2_IGNORE_PLAYER_RANGE;
            Slk2_SetState(slk2, 0x1e);
            return;
        }
        if (*(volatile u32*)(slk2 + 0x230) & SLK2_REQUEST_STATE_18) {
            *(u32*)(slk2 + 0x230) &= ~SLK2_REQUEST_STATE_18;
            Slk2_SetState(slk2, 0x12);
            return;
        }
        if (*(u8*)(slk2 + 0x55c) >= 0x1e && *(u8*)(slk2 + 0x55d) == 1) {
            rnd = (JMARandFast*)((u8*)gGameContext + GAME_RNG_SEED);
            if (rnd->get_ufloat_1() < 0.015f) {
                *(u8*)(slk2 + 0x55d) = 0;
            }
        }
    }
    stateChangeBlocked = fn_801C53C4(slk2);
    if (!(*(u32*)(slk2 + 0x230) & SLK2_IGNORE_PLAYER_RANGE) && !stateChangeBlocked && *(u8*)(slk2 + 0x55d) == 0 &&
        Actor_FindPlayerInRange(slk2, slk2 + 0xc, *(f32*)(slk2 + 0x5a8)) < 0) {
        Slk2_SetState(slk2, 0xf);
        return;
    }
    if (!(*(u32*)(slk2 + 0x230) & SLK2_IGNORE_PLAYER_RANGE) && !stateChangeBlocked && *(u8*)(slk2 + 0x598) == 0 &&
        Actor_FindPlayerInRange(slk2, slk2 + 0xc, lbl_8053EED0) >= 0) {
        Slk2_SetState(slk2, 0x1b);
        return;
    }
    reachedTarget = Slk2_CheckReachedTarget(slk2);
    if (*(u32*)(slk2 + 0x524) & 0x1000) {
        if (Rail_HasNeighborWithDifferentId(GetCurrentSlotPtr(slk2 + 0x358), SLK2_CURRENT_NODE) &&
            !TileMgr_TrySwapPairTile(lbl_8053AC98, slk2 + 0xc, *(s32*)(slk2 + 0x4))) {
            checkAbove(slk2);
        }
    }
    if (!isCurrentSlotInRoom(slk2)) {
        Slk2_BeginRailRoomChange(slk2);
        return;
    }
    if ((u8)reachedTarget) {
        if (*(u8*)(slk2 + 0x55d) != 0) {
            *(u8*)(slk2 + 0x55d) -= 1;
        }
        if ((u8)fn_800FD548(GetCurrentSlotPtr(slk2 + 0x358), SLK2_CURRENT_NODE)) {
            Slk2_SetState(slk2, 0x12);
            return;
        }
        if (fn_801CCB1C((void*)&Rail_GetNodePos(GetCurrentSlotPtr(slk2 + 0x358), SLK2_CURRENT_NODE).x, *(s32*)(slk2 + 0x4))) {
            fn_801C8B50(slk2);
            if (!fn_801D0DD4(slk2)) {
                return;
            }
            if (*(u32*)(slk2 + 0x524) & 0x40) {
                return;
            }
            rnd = (JMARandFast*)((u8*)gGameContext + GAME_RNG_SEED);
            if (!(rnd->get_ufloat_1() < lbl_8053EED8)) {
                return;
            }
            turnToNeighbourSlot(slk2);
            Slk2_SetState(slk2, 0x1c);
            return;
        }
    } else {
        if (refreshTarget) {
            Tndr_UpdateRailTarget(slk2, 1, 0);
        }
    }
    targetAngle = fn_801D02E0(slk2, slk2 + 0x32c);
    if (*(u32*)(slk2 + 0x230) & SLK2_TURN_GRADUALLY) {
        ApproachAngleS16(slk2 + 0x33c, targetAngle, SLK2_TURN_STEP);
    } else {
        *(s16*)(slk2 + 0x33c) = targetAngle;
    }
    if (*(s32*)(slk2 + 0x24c) % 30 == 0 && !stateChangeBlocked && isTargetAhead(slk2)) {
        fn_801C8B50(slk2);
    }
}
#pragma opt_lifetimes reset
extern "C" u8 Rail_IsNodeFlag4Clear(void* ring, u8 i);
extern "C" u8 IsGbaRoom(s32 p);
extern "C" s32 Rail_GetNodeRoom(void* ring, u8 i);
// Save both ends of Shadow Link's room change and advance the rail to the next target.
extern "C" void Slk2_BeginRailRoomChange(char* slk2) {
    u8 roomNodes[SLK2_RAIL_NODE_CAPACITY];
    s32 nodeCount;
    u8 maxSteps;

    *(u32*)(slk2 + TENDER_RAIL_FLAGS) &= ~SLK2_IGNORE_PLAYER_RANGE;
    const JGeometry::TVec3<f32>& nodePos = Rail_GetNodePos(GetCurrentSlotPtr(slk2 + TENDER_RAIL_SLOTS), SLK2_CURRENT_NODE);
    *(f32*)(slk2 + TENDER_RAIL_TARGET_X) = nodePos.x;
    *(f32*)(slk2 + TENDER_RAIL_TARGET_Y) = nodePos.y;
    *(f32*)(slk2 + TENDER_RAIL_TARGET_X + 8) = nodePos.z;
    *(s32*)(slk2 + SLK2_RAIL_SOURCE_ROOM) = *(s32*)(slk2 + TENDER_RAIL_ROOM);
    *(f32*)(slk2 + SLK2_RAIL_SOURCE_POS) = *(f32*)(slk2 + TENDER_RAIL_POSITION);
    *(f32*)(slk2 + SLK2_RAIL_SOURCE_POS + 4) = *(f32*)(slk2 + TENDER_RAIL_POSITION + 4);
    *(f32*)(slk2 + SLK2_RAIL_SOURCE_POS + 8) = *(f32*)(slk2 + TENDER_RAIL_POSITION + 8);
    *(s32*)(slk2 + TENDER_RAIL_ROOM) = Rail_GetNodeRoom(GetCurrentSlotPtr(slk2 + TENDER_RAIL_SLOTS), SLK2_CURRENT_NODE);
    *(JGeometry::TVec3<f32>*)(slk2 + TENDER_RAIL_POSITION) = *(JGeometry::TVec3<f32>*)(slk2 + TENDER_RAIL_TARGET_X);
    *(JGeometry::TVec3<f32>*)(slk2 + 0x18) = *(JGeometry::TVec3<f32>*)(slk2 + TENDER_RAIL_TARGET_X);
    *(s32*)(slk2 + SLK2_RAIL_DEST_ROOM) = *(s32*)(slk2 + TENDER_RAIL_ROOM);
    *(f32*)(slk2 + SLK2_RAIL_DEST_POS) = *(f32*)(slk2 + TENDER_RAIL_POSITION);
    *(f32*)(slk2 + SLK2_RAIL_DEST_POS + 4) = *(f32*)(slk2 + TENDER_RAIL_POSITION + 4);
    *(f32*)(slk2 + SLK2_RAIL_DEST_POS + 8) = *(f32*)(slk2 + TENDER_RAIL_POSITION + 8);
    if (Rail_IsNodeFlag4Clear(GetCurrentSlotPtr(slk2 + TENDER_RAIL_SLOTS), SLK2_CURRENT_NODE)) {
        *(u32*)(slk2 + TENDER_RAIL_FLAGS) |= SLK2_TURN_GRADUALLY;
    } else {
        *(u32*)(slk2 + TENDER_RAIL_FLAGS) &= ~SLK2_TURN_GRADUALLY;
    }
    s32 step = 1;
    if (((u8*)GetCurrentSlotPtr(slk2 + TENDER_RAIL_SLOTS))[TENDER_RAIL_DIRECTION] != 0) {
        step = -1;
    }
    Rail_Step(GetCurrentSlotPtr(slk2 + TENDER_RAIL_SLOTS), step);
    Tndr_UpdateRailTarget(slk2, 0, 1);
    nodeCount = Rail_CollectNodeIndicesByRoom(GetCurrentSlotPtr(slk2 + TENDER_RAIL_SLOTS), *(s32*)(slk2 + TENDER_RAIL_ROOM), roomNodes, SLK2_RAIL_NODE_CAPACITY);
    if (nodeCount <= 3) {
        *(u8*)(slk2 + SLK2_RAIL_NODES_REMAINING) = 1;
    } else {
        *(u8*)(slk2 + SLK2_RAIL_NODES_REMAINING) = RandomInt(4) + 1;
        if (*(u32*)(slk2 + SLK2_RAIL_OPTIONS) & SLK2_RAIL_EXTRA_NODE) {
            *(u8*)(slk2 + SLK2_RAIL_NODES_REMAINING) += 1;
        }
        maxSteps = nodeCount - 2;
        if (maxSteps >= *(u8*)(slk2 + SLK2_RAIL_NODES_REMAINING)) {
            maxSteps = *(u8*)(slk2 + SLK2_RAIL_NODES_REMAINING);
        }
        *(u8*)(slk2 + SLK2_RAIL_NODES_REMAINING) = maxSteps;
    }
    if (*(u32*)(slk2 + SLK2_RAIL_OPTIONS) & SLK2_RAIL_KEEP_SOURCE) {
        *(s32*)(slk2 + TENDER_RAIL_ROOM) = *(s32*)(slk2 + SLK2_RAIL_SOURCE_ROOM);
        *(f32*)(slk2 + TENDER_RAIL_POSITION) = *(f32*)(slk2 + SLK2_RAIL_SOURCE_POS);
        *(f32*)(slk2 + TENDER_RAIL_POSITION + 4) = *(f32*)(slk2 + SLK2_RAIL_SOURCE_POS + 4);
        *(f32*)(slk2 + TENDER_RAIL_POSITION + 8) = *(f32*)(slk2 + SLK2_RAIL_SOURCE_POS + 8);
        if (IsGbaRoom(*(s32*)(slk2 + SLK2_RAIL_SOURCE_ROOM))) {
            *(s32*)(slk2 + SLK2_RAIL_SOURCE_IS_GBA) = 1;
        } else {
            *(s32*)(slk2 + SLK2_RAIL_SOURCE_IS_GBA) = 0;
        }
        Slk2_SetState(slk2, 0x18);
    } else {
        Slk2_SetState(slk2, 0x17);
    }
}

extern "C" f32 lbl_8053EEF0;
extern "C" f32 lbl_8053EDF0;
extern "C" f32 lbl_8053EEF4;
extern "C" f32 lbl_8053EEF8;
extern "C" u8 fn_801CCB1C(void* pos, s32 layer);
extern "C" u8 fn_801CC9F8(void* pos, s32 layer);
extern "C" u16 getMapCellType(void* pos, s32 room);
#pragma opt_lifetimes off
#pragma opt_propagation off
static inline void tndrUpdateTarget(char* this_) {
    const JGeometry::TVec3<f32>& pos = Rail_GetNodePos(GetCurrentSlotPtr(this_ + 0x358), 0xff);
    Vec q;
    JGeometry::setTVec3f(&pos.x, &q.x);
    if (fn_801CC9F8(this_ + 0xc, *(s32*)(this_+4)) && !getMapCellType(&q, *(s32*)(this_+4))) {
        *(f32*)(this_ + 0x32c) = q.x;
        *(f32*)(this_ + 0x330) = q.y;
        *(f32*)(this_ + 0x334) = q.z;
    } else {
        ((JGeometry::TVec3<f32>*)(this_+0x32c))->set(q.x, *(f32*)(this_+0x10), q.z);
    }
}
#pragma opt_lifetimes off
#pragma opt_propagation off
#pragma fp_contract off
// Checks whether the rail walker has reached its target point (+0x32c). In motion
// state 2 it returns to its motion start point; otherwise it walks to the current rail
// node, and on arrival records the node's flag and steps to the next node along its
// direction (or re-targets when the node is blocked). Returns nonzero once arrived.
extern "C" BOOL Slk2_CheckReachedTarget(char* this_) {
    BOOL result = 0;
    int motionState = *(s32*)(this_ + 0x2a8);
    if (motionState == 2) {
        f32 dz;
        f32 dx;
        dx = *(f32*)(this_ + 0x32c) - *(f32*)(this_ + 0xc);
        dz = *(f32*)(this_ + 0x330) - *(f32*)(this_ + 0x10);
        f32 radius = lbl_8053EEF0 + lbl_8053EDF0;
        if (dx * dx + dz * dz <= radius * radius) {
            f32 z;
            f32 x;
            f32 y;
            s32 yPoint = 1;
            if (motionState <= 1) {
                yPoint = 0;
            }
            TndrMotion* __restrict yMotion = (TndrMotion*)(this_ + yPoint * 8);
            y = yMotion->points[0].y;
            s32 xPoint = 1;
            if (motionState <= 1) {
                xPoint = 0;
            }
            TndrMotion* __restrict xMotion = (TndrMotion*)(this_ + xPoint * 8);
            z = lbl_8053EEF4;
            x = xMotion->points[0].x;
            ((JGeometry::TVec3<f32>*)(this_+0x32c))->set(x, y, z);
            *(s32*)(this_ + 0x2a8) = 0;
            *(u32*)(this_ + 0x230) &= 0xffffefff;
        }
    } else {
        f32 targetX = *(f32*)(this_ + 0x32c);
        f32 targetY = *(f32*)(this_ + 0x330);
        f32 radius = lbl_8053EEF8;
        s32 room = *(s32*)(this_ + 0x4);
        u8 blocked = 0;
        TndrG* game = GetAreaManager();
        if (game->arr[room] != 0) {
            radius = lbl_8053EEF0 + lbl_8053EDF0;
            JGeometry::TVec3<f32> nodePos = Rail_GetNodePos(GetCurrentSlotPtr(this_ + 0x358), 0xff);
            if (!fn_801CCB1C(&nodePos, *(s32*)(this_+4))) {
                targetX = nodePos.x;
                targetY = nodePos.y;
            } else {
                blocked = 1;
            }
            room = *(s32*)(this_+4);
            if (room == Rail_GetNodeRoom(GetCurrentSlotPtr(this_ + 0x358), 0xff) && !(u8)fn_800FD548(GetCurrentSlotPtr(this_ + 0x358), 0xff)) {
                tndrUpdateTarget(this_);
            }
        }
        f32 dx = targetX - *(f32*)(this_ + 0xc);
        f32 dz = targetY - *(f32*)(this_ + 0x10);
        if (dx * dx + dz * dz <= radius * radius) {
            if (blocked) {
                fn_801C8B50(this_);
            } else {
                if (Rail_IsNodeFlag4Clear(GetCurrentSlotPtr(this_ + 0x358), 0xff)) {
                    *(u32*)(this_ + 0x230) |= 0x20000;
                } else {
                    *(u32*)(this_ + 0x230) &= 0xfffdffff;
                }
                // Step one node forward, or back when walking the rail in reverse.
                result = 1;
                if (((u8*)GetCurrentSlotPtr(this_ + 0x358))[1] != 0) {
                    result = -1;
                }
                Rail_Step(GetCurrentSlotPtr(this_ + 0x358), result);
                Tndr_UpdateRailTarget(this_, 0, 0);
            }
            result = 1;
        }
    }
    return result;
}
#pragma opt_lifetimes on
#pragma opt_propagation on
#pragma fp_contract reset
extern "C" void fn_801C7EE4(char* this_) {
    TndrG* g;
    s32 id;
    if (*(u32*)(this_ + 0x230) & 0x2000000) {
        return;
    }
    if (!(u8)fn_800FD548(GetCurrentSlotPtr(this_ + 0x358), 0xff)) {
        return;
    }
    id = *(s32*)(this_ + 0x4);
    g = GetAreaManager();
    if (!(g->arr[id] != 0 && __fabsf(*(f32*)(this_ + 0x10) - *(f32*)(this_ + 0x330)) > lbl_8053EEC8) && !ItemBase_IsPathBlocked(this_, this_ + 0xc, this_ + 0x32c, *(s32*)(this_ + 0x4))) {
        return;
    }
    *(u32*)(this_ + 0x230) |= 0x400000;
}

extern "C" void fn_801C844C(char* p);
extern "C" f32 lbl_8053EEFC;
// Choose the rail direction using room boundaries, junction choice, and heading.
extern "C" void fn_801C7F98(char* tender) {
    JGeometry::TVec3<f32> forwardPosition;
    JGeometry::TVec3<f32> backwardPosition;
    u8 backwardNode;
    u8 forwardNode;
    u8 forwardCandidate;
    u8 backwardCandidate;
    s32 heading;
    u8 originalNode;
    u8 forwardIndex;
    u8 backwardIndex;
    u8 savedNode;
    u8 nextIndex;
    u8 candidateNode;
    u8* railSlot;
    f32 forwardX;
    f32 forwardY;

    fn_801C844C(tender);
    Tndr_UpdateRailTarget(tender, 0, 0);
    heading = (s16)(*(s16*)(tender + TENDER_RAIL_HEADING) = fn_801D02E0(tender, tender + TENDER_RAIL_TARGET_X));
    *(u32*)(tender + TENDER_RAIL_FLAGS) &= 0xfffdffff;
    originalNode = ((u8*)GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS))[TENDER_RAIL_CURRENT_NODE];
    Rail_Step(GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS), 1);
    forwardIndex = ((u8*)GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS))[TENDER_RAIL_CURRENT_NODE];
    railSlot = (u8*)GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS);
    if (originalNode < railSlot[TENDER_RAIL_NODE_COUNT]) {
        railSlot[TENDER_RAIL_CURRENT_NODE] = originalNode;
    }
    Rail_Step(GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS), -1);
    backwardIndex = ((u8*)GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS))[TENDER_RAIL_CURRENT_NODE];
    railSlot = (u8*)GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS);
    if ((u8)(s8)originalNode < railSlot[TENDER_RAIL_NODE_COUNT]) {
        railSlot[TENDER_RAIL_CURRENT_NODE] = originalNode;
    }
    if (&backwardNode != 0) {
        backwardNode = backwardIndex;
    }
    if (&forwardNode != 0) {
        forwardNode = forwardIndex;
    }
    if (*(u32*)(tender + TENDER_RAIL_FLAGS) & 0x2000000) {
        s32 room = *(s32*)(tender + TENDER_RAIL_ROOM);
        if (room != Rail_GetNodeRoom(GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS), backwardNode)) {
            railSlot = (u8*)GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS);
            railSlot[TENDER_RAIL_DIRECTION] = 1;
            return;
        }
        s32 forwardRoom = *(s32*)(tender + TENDER_RAIL_ROOM);
        if (forwardRoom != Rail_GetNodeRoom(GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS), forwardNode)) {
            railSlot = (u8*)GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS);
            railSlot[TENDER_RAIL_DIRECTION] = 0;
            return;
        }
        railSlot = (u8*)GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS);
        railSlot[TENDER_RAIL_DIRECTION] = 0;
        return;
    }
    railSlot = (u8*)GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS);
    if (Rail_HasNeighborWithDifferentId(GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS), railSlot[TENDER_RAIL_CURRENT_NODE])) {
        savedNode = ((u8*)GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS))[TENDER_RAIL_CURRENT_NODE];
        Rail_Step(GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS), 1);
        nextIndex = ((u8*)GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS))[TENDER_RAIL_CURRENT_NODE];
        railSlot = (u8*)GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS);
        if (savedNode < railSlot[TENDER_RAIL_NODE_COUNT]) {
            railSlot[TENDER_RAIL_CURRENT_NODE] = savedNode;
        }
        Rail_Step(GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS), -1);
        candidateNode = ((u8*)GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS))[TENDER_RAIL_CURRENT_NODE];
        railSlot = (u8*)GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS);
        if ((u8)(s8)savedNode < railSlot[TENDER_RAIL_NODE_COUNT]) {
            railSlot[TENDER_RAIL_CURRENT_NODE] = savedNode;
        }
        if (&backwardCandidate != 0) {
            backwardCandidate = candidateNode;
        }
        if (&forwardCandidate != 0) {
            forwardCandidate = nextIndex;
        }
        JMARandFast* rnd = (JMARandFast*)((u8*)gGameContext + GAME_RNG_SEED);
        if (rnd->get_ufloat_1() < 0.5f) {
            candidateNode = forwardCandidate;
            s32 room = *(s32*)(tender + TENDER_RAIL_ROOM);
            if (room != Rail_GetNodeRoom(GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS), candidateNode)) {
                candidateNode = backwardCandidate;
            }
        } else {
            candidateNode = backwardCandidate;
            s32 room = *(s32*)(tender + TENDER_RAIL_ROOM);
            if (room != Rail_GetNodeRoom(GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS), candidateNode)) {
                candidateNode = forwardCandidate;
            }
        }
        if (forwardNode == candidateNode) {
            railSlot = (u8*)GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS);
            railSlot[TENDER_RAIL_DIRECTION] = 1;
        } else {
            railSlot = (u8*)GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS);
            railSlot[TENDER_RAIL_DIRECTION] = 0;
        }
        return;
    }
    forwardPosition = Rail_GetNodePos(GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS), forwardNode);
    backwardPosition = Rail_GetNodePos(GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS), backwardNode);
    forwardY = forwardPosition.y - *(f32*)(tender + TENDER_RAIL_TARGET_Y);
    forwardX = forwardPosition.x - *(f32*)(tender + TENDER_RAIL_TARGET_X);
    f32 backwardAngle = JMAAtan2Radian(backwardPosition.x - *(f32*)(tender + TENDER_RAIL_TARGET_X), backwardPosition.y - *(f32*)(tender + TENDER_RAIL_TARGET_Y));
    f32 backwardAngleError = __fabsf((f32)(s16)(heading - (s32)(backwardAngle * lbl_8053EEFC)));
    f32 forwardAngle = JMAAtan2Radian(forwardX, forwardY);
    f32 forwardAngleError = __fabsf((f32)(s16)(heading - (s32)(forwardAngle * lbl_8053EEFC)));
    if (0.000030517578f * forwardAngleError < 0.000030517578f * backwardAngleError) {
        s32 room = *(s32*)(tender + TENDER_RAIL_ROOM);
        if (room != Rail_GetNodeRoom(GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS), backwardNode)) {
            railSlot = (u8*)GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS);
            railSlot[TENDER_RAIL_DIRECTION] = 1;
        } else {
            railSlot = (u8*)GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS);
            railSlot[TENDER_RAIL_DIRECTION] = 0;
        }
    } else {
        s32 room = *(s32*)(tender + TENDER_RAIL_ROOM);
        if (room != Rail_GetNodeRoom(GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS), forwardNode)) {
            railSlot = (u8*)GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS);
            railSlot[TENDER_RAIL_DIRECTION] = 0;
        } else {
            railSlot = (u8*)GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS);
            railSlot[TENDER_RAIL_DIRECTION] = 1;
        }
    }
}

extern "C" void Tender_StepOffUnstandableNode(char*);
extern "C" void fn_800FE2E4(void*, void*, s32);
extern "C" f32 lbl_8053EF00;
static inline f32 tndrRandom() {
    return ((JMARandFast*)((u8*)gGameContext + GAME_RNG_SEED))->get_ufloat_1();
}

// Picks the rail node the tender goes on from: the nearest one in its room, then possibly a neighbour of it.
// - At a room boundary (option 0x100), one of the two neighbours at random, preferring one in the tender's room.
// - In a room seen from the side, Tender_StepOffUnstandableNode moves off a node that can't be stood on.
// - Elsewhere, 4 times in 10, a random neighbour if it's in this room and the way to it is clear.
// Looking up a neighbour steps the rail's current node and then puts it back.
extern "C" void fn_801C844C(char* tender) {
    JGeometry::TVec3<f32> backwardPosition;
    JGeometry::TVec3<f32> forwardPosition;
    JGeometry::TVec3<f32> position = *(JGeometry::TVec3<f32>*)(tender + TENDER_RAIL_POSITION);
    u8 backwardNode;
    u8 forwardNode;
    u8 forwardCandidate;
    u8 backwardCandidate;
    u8 chosenNode;
    u8 forwardIndex;
    u8 backwardIndex;
    u8 originalNode;
    u8 nextIndex;
    u8 node;
    u8* railSlot;

    fn_800FE2E4(GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS), &position, *(s32*)(tender + TENDER_RAIL_ROOM));
    if (*(u32*)(tender + TENDER_RAIL_FLAGS) & 0x2000000) return;

    if ((*(u32*)(tender + 0x524) & 0x100) != 0) {
        railSlot = (u8*)GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS);
        if (Rail_HasNeighborWithDifferentId(GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS), railSlot[TENDER_RAIL_CURRENT_NODE])) {
            chosenNode = ((u8*)GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS))[TENDER_RAIL_CURRENT_NODE];
            Rail_Step(GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS), 1);
            forwardIndex = ((u8*)GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS))[TENDER_RAIL_CURRENT_NODE];
            railSlot = (u8*)GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS);
            if (chosenNode < railSlot[TENDER_RAIL_NODE_COUNT]) railSlot[TENDER_RAIL_CURRENT_NODE] = chosenNode;
            Rail_Step(GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS), -1);
            backwardIndex = ((u8*)GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS))[TENDER_RAIL_CURRENT_NODE];
            railSlot = (u8*)GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS);
            if ((u8)(s8)chosenNode < railSlot[TENDER_RAIL_NODE_COUNT]) railSlot[TENDER_RAIL_CURRENT_NODE] = chosenNode;
            if (&backwardCandidate != 0) backwardCandidate = backwardIndex;
            if (&forwardCandidate != 0) forwardCandidate = forwardIndex;

            if (tndrRandom() < 0.5f) {
                chosenNode = forwardCandidate;
                s32 room = *(s32*)(tender + TENDER_RAIL_ROOM);
                if (room != Rail_GetNodeRoom(GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS), chosenNode)) chosenNode = backwardCandidate;
            } else {
                chosenNode = backwardCandidate;
                s32 room = *(s32*)(tender + TENDER_RAIL_ROOM);
                if (room != Rail_GetNodeRoom(GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS), chosenNode)) chosenNode = forwardCandidate;
            }
            railSlot = (u8*)GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS);
            if ((u8)(s8)chosenNode < railSlot[TENDER_RAIL_NODE_COUNT]) railSlot[TENDER_RAIL_CURRENT_NODE] = chosenNode;
        }
    }

    if (*(u32*)(tender + TENDER_RAIL_FLAGS) & 0x200000) return;
    s32 room = *(s32*)(tender + TENDER_RAIL_ROOM);
    // Byte 0x131df + room: the room is seen from the side.
    u8 (*roomManager)[0x10000] = (u8 (*)[0x10000])GetAreaManager();
    if (roomManager[1][room + 0x31df]) {
        Tender_StepOffUnstandableNode(tender);
        return;
    }
    JMARandFast* rnd = (JMARandFast*)((u8*)gGameContext + GAME_RNG_SEED);
    if (!(rnd->get_ufloat_1() < 0.4f)) return;

    originalNode = ((u8*)GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS))[TENDER_RAIL_CURRENT_NODE];
    Rail_Step(GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS), 1);
    nextIndex = ((u8*)GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS))[TENDER_RAIL_CURRENT_NODE];
    railSlot = (u8*)GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS);
    if (originalNode < railSlot[TENDER_RAIL_NODE_COUNT]) railSlot[TENDER_RAIL_CURRENT_NODE] = originalNode;
    Rail_Step(GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS), -1);
    node = ((u8*)GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS))[TENDER_RAIL_CURRENT_NODE];
    railSlot = (u8*)GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS);
    if ((u8)(s8)originalNode < railSlot[TENDER_RAIL_NODE_COUNT]) railSlot[TENDER_RAIL_CURRENT_NODE] = originalNode;
    if (&backwardNode != 0) backwardNode = node;
    if (&forwardNode != 0) forwardNode = nextIndex;

    if (((JMARandFast*)((u8*)gGameContext + GAME_RNG_SEED))->get_ufloat_1() < 0.5f) {
        s32 curRoom = *(s32*)(tender + TENDER_RAIL_ROOM);
        if (curRoom == Rail_GetNodeRoom(GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS), backwardNode)) {
            backwardPosition = Rail_GetNodePos(GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS), backwardNode);
            if (!ItemBase_IsPathBlocked(tender, tender + TENDER_RAIL_POSITION, &backwardPosition, *(s32*)(tender + TENDER_RAIL_ROOM))) {
                node = backwardNode;
                railSlot = (u8*)GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS);
                if (node < railSlot[TENDER_RAIL_NODE_COUNT]) railSlot[TENDER_RAIL_CURRENT_NODE] = node;
            }
        }
    } else {
        s32 curRoom = *(s32*)(tender + TENDER_RAIL_ROOM);
        if (curRoom == Rail_GetNodeRoom(GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS), forwardNode)) {
            forwardPosition = Rail_GetNodePos(GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS), forwardNode);
            if (!ItemBase_IsPathBlocked(tender, tender + TENDER_RAIL_POSITION, &forwardPosition, *(s32*)(tender + TENDER_RAIL_ROOM))) {
                node = forwardNode;
                railSlot = (u8*)GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS);
                if (node < railSlot[TENDER_RAIL_NODE_COUNT]) railSlot[TENDER_RAIL_CURRENT_NODE] = node;
            }
        }
    }
}

#pragma opt_lifetimes off
// In a room seen from the side: if the tender's current rail node can't be stood on (fn_801CCB1C),
// move to a neighbouring node: the one that stays in the tender's room, else at random one that can
// be stood on. If that node is in another room, the original node is put back.
extern "C" void Tender_StepOffUnstandableNode(char* tender) {
    const JGeometry::TVec3f& currentPos = Rail_GetNodePos(GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS), 0xff);
    u8 backwardNode;
    u8 originalNode;
    u8 forwardNode;
    u8 node;
    u8 forwardIndex;
    u8 backwardIndex;
    u8* railSlot;
    s32 room;
    JMARandFast* rnd;

    if (fn_801CCB1C((void*)&currentPos, *(s32*)(tender + TENDER_RAIL_ROOM))) {
        node = ((u8*)GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS))[TENDER_RAIL_CURRENT_NODE];
        Rail_Step(GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS), 1);
        forwardIndex = ((u8*)GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS))[TENDER_RAIL_CURRENT_NODE];
        railSlot = (u8*)GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS);
        if (node < railSlot[TENDER_RAIL_NODE_COUNT]) {
            railSlot[TENDER_RAIL_CURRENT_NODE] = node;
        }
        Rail_Step(GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS), -1);
        backwardIndex = ((u8*)GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS))[TENDER_RAIL_CURRENT_NODE];
        railSlot = (u8*)GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS);
        if ((u8)(s8)node < railSlot[TENDER_RAIL_NODE_COUNT]) {
            railSlot[TENDER_RAIL_CURRENT_NODE] = node;
        }
        if (&backwardNode != 0) {
            backwardNode = backwardIndex;
        }
        if (&originalNode != 0) {
            originalNode = node;
        }
        if (&forwardNode != 0) {
            forwardNode = forwardIndex;
        }
        room = *(s32*)(tender + TENDER_RAIL_ROOM);
        if (room != Rail_GetNodeRoom(GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS), backwardNode)) {
            node = forwardNode;
            railSlot = (u8*)GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS);
            if (node < railSlot[TENDER_RAIL_NODE_COUNT]) {
                railSlot[TENDER_RAIL_CURRENT_NODE] = node;
            }
        } else {
            room = *(s32*)(tender + TENDER_RAIL_ROOM);
            if (room != Rail_GetNodeRoom(GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS), forwardNode)) {
            node = backwardNode;
            railSlot = (u8*)GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS);
            if (node < railSlot[TENDER_RAIL_NODE_COUNT]) {
                railSlot[TENDER_RAIL_CURRENT_NODE] = node;
            }
        } else {
            rnd = (JMARandFast*)((u8*)gGameContext + GAME_RNG_SEED);
            if (rnd->get_ufloat_1() < 0.5f) {
                const JGeometry::TVec3f& backwardPos = Rail_GetNodePos(GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS), backwardNode);
                if (fn_801CCB1C((void*)&backwardPos, *(s32*)(tender + TENDER_RAIL_ROOM))) {
                    node = forwardNode;
                    railSlot = (u8*)GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS);
                    if (node < railSlot[TENDER_RAIL_NODE_COUNT]) { railSlot[TENDER_RAIL_CURRENT_NODE] = node; }
                } else {
                    node = backwardNode;
                    railSlot = (u8*)GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS);
                    if (node < railSlot[TENDER_RAIL_NODE_COUNT]) { railSlot[TENDER_RAIL_CURRENT_NODE] = node; }
                }
            } else {
                const JGeometry::TVec3f& forwardPos = Rail_GetNodePos(GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS), forwardNode);
                if (fn_801CCB1C((void*)&forwardPos, *(s32*)(tender + TENDER_RAIL_ROOM))) {
                    node = backwardNode;
                    railSlot = (u8*)GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS);
                    if (node < railSlot[TENDER_RAIL_NODE_COUNT]) { railSlot[TENDER_RAIL_CURRENT_NODE] = node; }
                } else {
                    node = forwardNode;
                    railSlot = (u8*)GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS);
                    if (node < railSlot[TENDER_RAIL_NODE_COUNT]) { railSlot[TENDER_RAIL_CURRENT_NODE] = node; }
                }
            }
        }
        }
        room = *(s32*)(tender + TENDER_RAIL_ROOM);
        if (room != Rail_GetNodeRoom(GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS), 0xff)) {
            node = originalNode;
            railSlot = (u8*)GetCurrentSlotPtr(tender + TENDER_RAIL_SLOTS);
            if (node < railSlot[TENDER_RAIL_NODE_COUNT]) {
                railSlot[TENDER_RAIL_CURRENT_NODE] = node;
            }
        }
    }
}
#pragma opt_lifetimes reset
#pragma dont_inline on
extern "C" void fn_801C8B50(char* this_) {
    *(s32*)(this_ + 0x2a8) = 0;
    *(u32*)(this_ + 0x230) &= 0xffffefff;
    fn_800FDE38(GetCurrentSlotPtr(this_ + 0x358));
    Tndr_UpdateRailTarget(this_, 0, 0);
    *(s16*)(this_ + 0x33c) = fn_801D02E0(this_, this_ + 0x32c);
    *(u32*)(this_ + 0x230) &= 0xfffdffff;
}
#pragma dont_inline reset

extern "C" void fn_801C8BC4(char* this_, u8 param_2) {
    u8 buf[0x30];
    void* p;
    s32 r;
    u8 t;
    if (param_2) {
        p = GetCurrentSlotPtr(this_ + 0x358);
        r = Rail_CollectNodeIndicesByRoom(p, *(s32*)(this_ + 0x4), buf, 0x30);
        if (r <= 3) {
            *(u8*)(this_ + 0x55d) = 1;
        } else {
            *(u8*)(this_ + 0x55d) = RandomInt(4) + 1;
            if (*(u32*)(this_ + 0x524) & 0x100) {
                *(u8*)(this_ + 0x55d) += 1;
            }
            t = r - 2;
            if (t >= *(u8*)(this_ + 0x55d)) {
                t = *(u8*)(this_ + 0x55d);
            }
            *(u8*)(this_ + 0x55d) = t;
        }
    } else {
        *(u8*)(this_ + 0x55d) = RandomInt(0xc) + 1;
    }
}

static inline void tndrStopAtRail(char* this_) {
    *(s32*)(this_ + 0x2a8) = 0;
    *(u32*)(this_ + 0x230) &= 0xfffdefff;
    *(u32*)(this_ + 0x230) |= 0x400000;
    const JGeometry::TVec3<f32>& pos = Rail_GetNodePos(GetCurrentSlotPtr(this_ + 0x358), 0xff);
    *(f32*)(this_ + 0x32c) = pos.x;
    *(f32*)(this_ + 0x330) = pos.y;
    *(f32*)(this_ + 0x334) = pos.z;
}

static inline u8 tndrFlagAt(TndrG* mgr, s32 room) {
    return mgr->arr[room];
}

#pragma opt_lifetimes off
#pragma opt_propagation off
// Set the tender's target from its rail node or advance it while recording motion points.
extern "C" void Tndr_UpdateRailTarget(char* tender, s32 advance, s32 skipJitter) {
    enum { CURRENT_RAIL_NODE = 0xff, MAX_MOTION_POINTS = 16 };

    u8* railSlot;
    u8 currentNode;
    u8 keepRailPosition;
    s32 room;
    u8 canMove;
    u8 nextNode;
    u8 previousNode;
    s32 currentRoom;
    u8 currentNodeIndex;
    u8 nextNodeIndex;
    u8 stoppedAtRail;
    u8 previousNodeIndex;
    u8* gameState;
    f32 randomScale;
    f32 jitterRange;
    JGeometry::TVec3<f32> railPosition;
    f32 nextPosition[2];
    u8 nextEndpoint;
    u8 previousEndpoint;
    u8 nextNeighbor;
    u8 currentNeighbor;
    u8 previousNeighbor;

    if (!(u8)advance) {
        const JGeometry::TVec3<f32>& nodePosition = Rail_GetNodePos(GetCurrentSlotPtr(tender + 0x358), CURRENT_RAIL_NODE);
        *(f32*)(tender + 0x32c) = nodePosition.x;
        *(f32*)(tender + 0x330) = nodePosition.y;
        *(f32*)(tender + 0x334) = nodePosition.z;
        room = *(s32*)(tender + 0x4);
        TndrG* mgr = GetAreaManager();
        if (mgr->arr[room]) {
            room = *(s32*)(tender + 0x4);
            if (room == Rail_GetNodeRoom(GetCurrentSlotPtr(tender + 0x358), CURRENT_RAIL_NODE) &&
                !(u8)fn_800FD548(GetCurrentSlotPtr(tender + 0x358), CURRENT_RAIL_NODE)) {
                tndrUpdateTarget(tender);
            }
            return;
        }
        if ((u8)skipJitter) {
            return;
        }
        keepRailPosition = 0;
        if ((*(u32*)(tender + 0x230) & 0x200000) ||
            (railSlot = (u8*)GetCurrentSlotPtr(tender + 0x358), Rail_HasNeighborWithDifferentId(GetCurrentSlotPtr(tender + 0x358), railSlot[3]))) {
            keepRailPosition = 1;
        } else if (*(u32*)(tender + 0x524) & 0x100) {
            currentNode = ((u8*)GetCurrentSlotPtr(tender + 0x358))[3];
            Rail_Step(GetCurrentSlotPtr(tender + 0x358), 1);
            nextNode = ((u8*)GetCurrentSlotPtr(tender + 0x358))[3];
            u8* slot = (u8*)GetCurrentSlotPtr(tender + 0x358);
            if (currentNode < slot[2]) slot[3] = currentNode;
            Rail_Step(GetCurrentSlotPtr(tender + 0x358), -1);
            previousNode = ((u8*)GetCurrentSlotPtr(tender + 0x358))[3];
            slot = (u8*)GetCurrentSlotPtr(tender + 0x358);
            if ((u8)(s8)currentNode < slot[2]) slot[3] = currentNode;
            if (&previousEndpoint != 0) previousEndpoint = previousNode;
            if (&nextEndpoint != 0) nextEndpoint = nextNode;
            if (Rail_HasNeighborWithDifferentId(GetCurrentSlotPtr(tender + 0x358), previousEndpoint) ||
                Rail_HasNeighborWithDifferentId(GetCurrentSlotPtr(tender + 0x358), nextEndpoint)) {
                keepRailPosition = 1;
            }
        }
        if (keepRailPosition) {
            return;
        }
        railPosition = *(JGeometry::TVec3<f32>*)(tender + 0x32c);
        randomScale = 2.0f;
        jitterRange = 16.0f;
        gameState = (u8*)gGameContext;
        *(f32*)(tender + 0x32c) += (randomScale * ((JMARandFast*)(gameState + GAME_RNG_SEED))->get_ufloat_1() - 1.0f) * jitterRange;
        gameState = (u8*)gGameContext;
        *(f32*)(tender + 0x330) += (randomScale * ((JMARandFast*)(gameState + GAME_RNG_SEED))->get_ufloat_1() - 1.0f) * jitterRange;
        if (fn_801CAEF4(tender, tender + 0x32c, *(s32*)(tender + 4))) {
            *(f32*)(tender + 0x32c) = railPosition.x;
            *(f32*)(tender + 0x330) = railPosition.y;
            *(f32*)(tender + 0x334) = railPosition.z;
        }
        return;
    }

    canMove = 1;
    if (*(u8*)(tender + 0x59b) != 0 ||
        (currentRoom = *(s32*)(tender + 4), tndrFlagAt(GetAreaManager(), currentRoom)) ||
        ((*(u32*)(tender + 0x524) & 0x100) && Rail_HasNeighborWithDifferentId(GetCurrentSlotPtr(tender + 0x358), CURRENT_RAIL_NODE))) {
        canMove = 0;
    }
    if (!canMove) {
        return;
    }
    fn_801C9234(tender, nextPosition);
    if ((*(u32*)(tender + 0x524) & 0x800) && !(*(u32*)(tender + 0x230) & 0x2000000) && !(*(u32*)(tender + 0x230) & 0x100000) && ItemBase_IsPathBlocked(tender, nextPosition, tender + 0x32c, *(s32*)(tender + 4))) {
        stoppedAtRail = 0;
        currentNodeIndex = ((u8*)GetCurrentSlotPtr(tender + 0x358))[3];
        Rail_Step(GetCurrentSlotPtr(tender + 0x358), 1);
        nextNodeIndex = ((u8*)GetCurrentSlotPtr(tender + 0x358))[3];
        u8* slot = (u8*)GetCurrentSlotPtr(tender + 0x358);
        if (currentNodeIndex < slot[2]) slot[3] = currentNodeIndex;
        Rail_Step(GetCurrentSlotPtr(tender + 0x358), -1);
        previousNodeIndex = ((u8*)GetCurrentSlotPtr(tender + 0x358))[3];
        slot = (u8*)GetCurrentSlotPtr(tender + 0x358);
        if ((u8)(s8)currentNodeIndex < slot[2]) slot[3] = currentNodeIndex;
        if (&previousNeighbor != 0) previousNeighbor = previousNodeIndex;
        if (&currentNeighbor != 0) currentNeighbor = currentNodeIndex;
        if (&nextNeighbor != 0) nextNeighbor = nextNodeIndex;
        if (fn_800FD4C0(GetCurrentSlotPtr(tender + 0x358), currentNeighbor, previousNeighbor) ||
            fn_800FD4C0(GetCurrentSlotPtr(tender + 0x358), currentNeighbor, nextNeighbor)) {
            tndrStopAtRail(tender);
            stoppedAtRail = 1;
        }
        if (stoppedAtRail) return;
    }
    if (*(s32*)(tender + 0x2a8) < MAX_MOTION_POINTS) {
        TndrMotion* slot = (TndrMotion*)(tender + *(s32*)(tender + 0x2a8) * 8);
        slot->points[0].x = nextPosition[0];
        slot->points[0].y = nextPosition[1];
        *(s32*)(tender + 0x2a8) += 1;
    }
    if (*(s32*)(tender + 0x2a8) < MAX_MOTION_POINTS) {
        TndrMotion* slot = (TndrMotion*)(tender + *(s32*)(tender + 0x2a8) * 8);
        slot->points[0].x = *(f32*)(tender + 0x32c);
        slot->points[0].y = *(f32*)(tender + 0x330);
        *(s32*)(tender + 0x2a8) += 1;
    }
    f32 x;
    f32 y;
    y = nextPosition[1];
    x = nextPosition[0];
    ((JGeometry::TVec3f*)(tender + 0x32c))->set(x, y, lbl_8053EEF4);
    *(s16*)(tender + 0x33c) = fn_801D02E0(tender, tender + 0x32c);
    *(u32*)(tender + 0x230) &= 0xfffdffff;
    *(u32*)(tender + 0x230) |= 0x1000;
}
#pragma opt_lifetimes reset
#pragma opt_propagation reset
extern "C" void Tender_FindSidestep(char* this_, f32* v);
#pragma opt_lifetimes off
extern "C" void fn_801C9234(char *this_, f32 *out)
{
  f32 v[2];
  f32 a270x;
  f32 a270y;
  f32 a90x;
  f32 a90y;
  f32 y;
  f32 x;
  x = *((f32 *) (this_ + 0x264));
  y = *((f32 *) (this_ + 0x268));
  f32 t0 = JMAAtan2Radian(*((f32 *) (this_ + 0x3c)), *((f32 *) (this_ + 0x40)));
  s16 ang = t0 * lbl_8053EEFC;
  a270x = (x * JMACosShort(0xC000)) - (y * JMASinShort(0xC000));
  a270y = (x * JMASinShort(0xC000)) + (y * JMACosShort(0xC000));
  a90x = (x * JMACosShort(0x4000)) - (y * JMASinShort(0x4000));
  a90y = (x * JMASinShort(0x4000)) + (y * JMACosShort(0x4000));
  f32 t1 = JMAAtan2Radian(a90x, a90y);
  x = __fabsf((f32) ((s16) (ang - ((s32) (t1 * lbl_8053EEFC)))));
  f32 t2 = JMAAtan2Radian(a270x, a270y);
  f32 d2 = __fabsf((f32) ((s16) (ang - ((s32) (t2 * lbl_8053EEFC)))));
  if ((0.000030517578f * d2) < (0.000030517578f * ((float) x)))
  {
    v[0] = a270x;
    v[1] = a270y;
  }
  else
  {
    v[0] = a90x;
    v[1] = a90y;
  }
  Tender_FindSidestep(this_, v);
  f32 ox = (*((f32 *) (this_ + 0xc))) + v[0];
  f32 oy = (*((f32 *) (this_ + 0x10))) + v[1];
  out[0] = ox;
  out[1] = oy;
}
#pragma opt_lifetimes reset
// Walks from the tender's position along `dir` (then the opposite way) in 8-unit steps, up to 30,
// until it reaches a point with a clear line to the move target (+0x32c); `dir` becomes the offset
// to that point. If neither side works, sets flag 0x100000 and leaves `dir` as an 8-unit step.
extern "C" void Tender_FindSidestep(char* tender, f32* dir) {
    JGeometry::TVec2<f32> cur;
    JGeometry::TVec2<f32> next;
    JGeometry::TVec2<f32> prev;
    s32 step;
    s32 side;
    f32 originX = *(f32*)(tender + 0xc);
    f32 originY = *(f32*)(tender + 0x10);
    for (side = 0; side < 2; side++) {
        ((JGeometry::TVec2<f32>*)dir)->normalize();
        ((JGeometry::TVec2<f32>*)dir)->scale(8.0f);
        f32 stepX = dir[0];
        f32 stepY = dir[1];
        cur.x = originX;
        cur.y = originY;
        for (step = 0; step < 30; step++) {
            prev.x = cur.x;
            prev.y = cur.y;
            cur.x += stepX;
            cur.y += stepY;
            if (ItemBase_IsPathBlocked(tender, &prev, &cur, *(s32*)(tender + 0x4))) {
                break;
            }
            JGeometry::TVec2<f32> toTarget;
            toTarget.x = 0.0f;
            toTarget.y = *(f32*)(tender + 0x330) - cur.y;
            toTarget.x = *(f32*)(tender + 0x32c) - cur.x;
            toTarget.normalize();
            toTarget.scale(14.0f);
            next.x = cur.x + toTarget.x;
            next.y = cur.y + toTarget.y;
            if (!ItemBase_IsPathBlocked(tender, &cur, &next, *(s32*)(tender + 0x4))) {
                ((JGeometry::TVec2<f32>*)dir)->set(cur.x - originX, cur.y - originY);
                return;
            }
        }
        dir[0] = -dir[0];
        dir[1] = -dir[1];
    }
    *(u32*)(tender + 0x230) |= 0x100000;
    dir[0] = -dir[0];
    dir[1] = -dir[1];
    ((JGeometry::TVec2<f32>*)dir)->normalize();
    ((JGeometry::TVec2<f32>*)dir)->scale(8.0f);
}

extern "C" void* gGameContext;
extern "C" void Rail_Step(void* p, s32 n);
extern "C" s32 Rail_GetNodeRoom(void* p, u8 n);
extern "C" u8 fn_801C976C(char* this_) {
    u8 prev;
    u8 next;
    getSlotNeighbours(this_, &prev, &next);
    u8 x;
    s32 cur;
    if (((JMARandFast*)((u8*)gGameContext + GAME_RNG_SEED))->get_ufloat_1() < lbl_8053EED8) {
        x = next;
        cur = *(s32*)(this_ + 4);
        if (cur != Rail_GetNodeRoom(GetCurrentSlotPtr(this_ + 0x358), x)) {
            x = prev;
        }
    } else {
        x = prev;
        cur = *(s32*)(this_ + 4);
        if (cur != Rail_GetNodeRoom(GetCurrentSlotPtr(this_ + 0x358), x)) {
            x = next;
        }
    }
    return x;
}

// MWCC emits the nine JAS pool constructors and destructor registrations for this unit.
void __sinit_tu_801C71BC_cpp(void) {}
