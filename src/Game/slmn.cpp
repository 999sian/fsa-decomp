// TU 0x80207d84-0x80208e5c (actor SLMN).
// Function bodies from EverydaySimpleDev/FSA-Decomp (CC0), commit 09725c3.
#include "Game/RegionalOffsets.h"
#include "types.h"

#include "JSystem/JGeometry/Vec.h"
typedef JGeometry::TVec3<f32> Vec3f;

// ---- Slmn_ctor_80208BE0.cpp ----
extern "C" void __construct_array(void* ptr, void* ctor, void* dtor, u32 size, u32 n);
extern "C" void* fn_80207AC0(void* this_);
extern void* lbl_804A5BD8[];

extern "C" void* fn_80208BE0(void* this_) {
    fn_80207AC0(this_);
    *(void**)this_ = lbl_804A5BD8;
    *(s32*)((char*)this_ + 0x340) = 0;
    *(u8*)((char*)this_ + 0x344) = 0;
    *(u8*)((char*)this_ + 0x345) = 0;
    *(s16*)((char*)this_ + 0x346) = 0;
    *(s16*)((char*)this_ + 0x348) = 0;
    *(u8*)((char*)this_ + 0x34a) = 0;
    return this_;
}

extern "C" void __dt__5ActorFv(void* this_, int flag);
extern "C" void __dl__FPv(void* this_);
extern void* lbl_804A5B28[];
extern void* lbl_804A4808[];
extern void* lbl_8049CC34[];

extern "C" void* fn_80207D84(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        char* p = (char*)this_;
        *(void**)p = lbl_804A5BD8;
        if (this_ != 0) {
            *(void**)p = lbl_804A5B28;
            if (this_ != 0) {
                *(void**)p = lbl_804A4808;
                if (p + 0x270 != 0) {
                    if (p + 0x294 != 0) {
                        *(void**)(p + 0x294) = lbl_8049CC34;
                    }
                }
                __dt__5ActorFv(this_, 0);
            }
        }
        if (freeFlag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

extern "C" void Slmn_SetState(char* this_, s32 state);
extern "C" void Slmn_GetRetreatPoint(char* this_, f32* out, f32* step);

extern "C" void fn_80207E24(char* this_) {
    switch (*(s32*)(this_ + 0x248)) {
    case 4:
        Slmn_SetState(this_, 2);
        break;
    }
}

extern "C" BOOL fn_80207E58(char* this_) {
    BOOL r = FALSE;
    switch (*(s32*)(this_ + 0x248)) {
    case 3:
        if (*(u8*)(this_ + 0x34a) >= 10) {
            Slmn_SetState(this_, 6);
            r = TRUE;
        } else {
            Slmn_SetState(this_, 2);
        }
        break;
    case 6:
        r = TRUE;
        break;
    }
    return r;
}

extern "C" void fn_80207ECC(char* this_) {
    switch (*(s32*)(this_ + 0x248)) {
    case 1:
        Slmn_SetState(this_, 3);
        break;
    }
}

extern const f32 lbl_8053F8E0;

extern "C" void fn_80207F00(char* this_) {
    f32 z = lbl_8053F8E0;
    *(f32*)(this_ + 0x3c) = z;
    *(f32*)(this_ + 0x40) = z;
    *(f32*)(this_ + 0x44) = z;
}

extern "C" void* GetActorPool(void);
extern "C" void* ActorPool_GetByHandle(void* mgr, s32 id);
extern "C" void fn_80209CA4(void* obj, s32 a, s32 b, void* c, s32 d);
extern "C" void fn_80209D44(void* obj);
extern "C" u16 getMapCellType(void* pos, s32 room);
extern "C" u16 getMapTileId(void* pos, s32 room);

struct SlmnPart {
    s32 id;       // 0x2b0
    u8 inactive;  // 0x2b4
    u8 pad5[3];
    s32 a;        // 0x2b8
    s32 b;        // 0x2bc
    u8 c[0xc];    // 0x2c0
    s32 d;        // 0x2cc
    u8 dead;      // 0x2d0
    u8 pad21[3];
};

struct Slmn {
    u8 pad0[0xc];
    f32 pos[3]; // 0xc
    u8 pad18[0x248 - 0x18];
    s32 state; // 0x248
    u8 pad24c[0x2ac - 0x24c];
    s32 horizontal; // 0x2ac: nonzero when the parts line up along x
    SlmnPart parts[4]; // 0x2b0
};

extern "C" void fn_80208834(char* this_) {
    if (*(s32*)(this_ + 0x248) != 7) {
        Slmn_SetState(this_, 7);
    }
    for (s32 i = 0; i < 4; i++) {
        void* a = ActorPool_GetByHandle(GetActorPool(), ((Slmn*)this_)->parts[i].id);
        if (a != 0) {
            fn_80209CA4(a, ((Slmn*)this_)->parts[i].a, ((Slmn*)this_)->parts[i].b, ((Slmn*)this_)->parts[i].c, ((Slmn*)this_)->parts[i].d);
        }
    }
}

extern "C" void fn_802088B4(char* this_) {
    if (*(s32*)(this_ + 0x248) != 5) {
        Slmn_SetState(this_, 5);
    }
    for (s32 i = 0; i < 4; i++) {
        void* a = ActorPool_GetByHandle(GetActorPool(), ((Slmn*)this_)->parts[i].id);
        if (a != 0) {
            fn_80209D44(a);
        }
    }
}

extern "C" void fn_80208924(char* this_) {
    *(u16*)(this_ + 0x346) = getMapCellType(this_ + 0xc, *(s32*)(this_ + 0x4));
    *(u16*)(this_ + 0x348) = getMapTileId(this_ + 0xc, *(s32*)(this_ + 0x4));
}

extern "C" s32 RandomInt(s32 range);
extern "C" void ItemBase_Init(void* this_);
extern "C" void Actor_DetachFromArea(void* this_);
extern "C" s32 Actor_CreateByID(void* mgr, u32 id, s32 owner, void* pos, u32 param, s32 a, s32 b);
extern const f32 lbl_8053F8E4;
extern const f32 lbl_8053F8E8;
extern const f32 lbl_8053F8F8;
extern const f32 lbl_8053F910;

static inline void slmnSpawn(char* this_) {
    Vec3f pos; f32 dy; f32 dx; Vec3f* at; s32 param; s32 i;
    Actor_DetachFromArea(this_);
    pos = *(Vec3f*)(this_ + 0xc);
    dy = dx = lbl_8053F8E0;
    switch (*(s32*)(this_ + 0x2ac)) {
    case 0:
        pos.x -= lbl_8053F8E8;
        dx = lbl_8053F8E4;
        break;
    case 1:
        pos.y -= lbl_8053F8E8;
        dy = lbl_8053F8E4;
        break;
    }
    for (i = 0; i < 4; i++) {
        param = *(s32*)(this_ + 0x198);
        if (*(s32*)(this_ + 0x340) == 3) {
            at = (Vec3f*)(this_ + 0xc);
        } else {
            at = &pos;
        }
        ((Slmn*)this_)->parts[i].id = Actor_CreateByID(GetActorPool(), 0x464f534c, *(s32*)(this_ + 0x4), at, param, -1, -1);
        char* a = (char*)ActorPool_GetByHandle(GetActorPool(), ((Slmn*)this_)->parts[i].id);
        if (a != 0) {
            *(s16*)(a + 0x94) = i;
            if (*(s32*)(this_ + 0x340) == 3) {
                *(Vec3f*)(a + 0x24) = pos;
            }
        }
        pos.x += dx;
        pos.y += dy;
    }
}

// Choose the line axis and spawn all four parts immediately for trigger mode zero.
extern "C" void Slmn_Init(char* actor) {
    ItemBase_Init(actor);
    *(s32*)(actor + 0x2ac) = *(u32*)(actor + 0x90) & 3;
    if (*(s32*)(actor + 0x2ac) >= 2 || *(s32*)(actor + 0x2ac) < 0) {
        *(s32*)(actor + 0x2ac) = RandomInt(2);
    }
    s32 triggerMode = (*(u32*)(actor + 0x90) >> 4) & 3;
    if (triggerMode > 3) {
        triggerMode = 3;
    } else if (triggerMode < 0) {
        triggerMode = 0;
    }
    *(s32*)(actor + 0x340) = triggerMode;
    *(u8*)(actor + 0x344) = *(u32*)(actor + 0x90) >> 8;

    f32 negativeOne = lbl_8053F910;
    f32 positiveOne = lbl_8053F8F8;
    *(f32*)(actor + 0x60) = positiveOne;
    *(f32*)(actor + 0x64) = positiveOne;
    *(f32*)(actor + 0x68) = negativeOne;
    *(f32*)(actor + 0x6c) = negativeOne;
    *(f32*)(actor + 0x70) = *(f32*)(actor + 0x60);
    *(f32*)(actor + 0x74) = *(f32*)(actor + 0x64);
    *(f32*)(actor + 0x78) = *(f32*)(actor + 0x68);
    *(f32*)(actor + 0x7c) = *(f32*)(actor + 0x6c);
    *(f32*)(actor + 0x80) = positiveOne;
    *(f32*)(actor + 0x84) = positiveOne;
    *(f32*)(actor + 0x88) = negativeOne;
    *(f32*)(actor + 0x8c) = negativeOne;
    *(s32*)(actor + 0xb0) = 0;
    *(s32*)(actor + 0x98) = 2;
    *(u32*)(actor + 0x230) |= 0x380;
    *(s32*)(actor + 0x108) = 1000;
    *(s32*)(actor + 0x244) = *(s32*)(actor + 0x108);

    if (*(s32*)(actor + 0x340) == 0) {
        *(s32*)(actor + 0x248) = 2;
        *(s32*)(actor + 0x250) = RandomInt(0x79) + 0x3c;
        slmnSpawn(actor);
    } else {
        *(s32*)(actor + 0x248) = 0;
        *(s32*)(actor + 0x250) = -1;
    }
    *(s32*)(actor + 0x24c) = 0;
    *(f32*)(actor + 0x254) = lbl_8053F8E0;
    *(f32*)(actor + 0x258) = lbl_8053F8E0;
}

extern "C" void fn_80207A60(void* this_);
extern "C" u8 Actor_IsPlayerInRange(void* this_, s32 player, void* pos, f32 r);
extern "C" u8 Actor_CanTargetPlayer(void* this_, s32 player);
extern "C" u8 fn_801D0D50(void* this_, s32 player, void* pos, f32 r);

static inline u8 slmnCheckTrack(char* this_, u8 go, f32 r) {
            s32 i;
            for (i = go; i < 4; i++) {
                if (*(u8*)(this_ + 0x345) & (1 << i)) {
                    if (Actor_CanTargetPlayer(this_, i) && !fn_801D0D50(this_, i, this_ + 0xc, r)) {
                        go = TRUE;
                        break;
                    }
                } else if (Actor_IsPlayerInRange(this_, i, this_ + 0xc, r)) {
                    *(u8*)(this_ + 0x345) |= (1 << i);
                }
            }
return go;
}
static inline u8 slmnCheck(char* this_, u8 go) {
        f32 r;
        r = lbl_8053F8E4 * *(u8*)(this_ + 0x344);
        switch (*(s32*)(this_ + 0x340)) {
        case 0:
            go = TRUE;
            break;
        case 1:

            for (s32 j = go; j < 4; j++) {
                if (Actor_IsPlayerInRange(this_, j, this_ + 0xc, r)) {
                    go = TRUE;
                    break;
                }
            }

            break;
        case 2:
            go = slmnCheckTrack(this_, go, r);
            break;
        case 3:
            if (*(u16*)(this_ + 0x346) != getMapCellType(this_ + 0xc, *(s32*)(this_ + 0x4)) ||
                *(u16*)(this_ + 0x348) != getMapTileId(this_ + 0xc, *(s32*)(this_ + 0x4))) {
                go = TRUE;
            }
            break;
        }
    return go;
}

#pragma opt_lifetimes off
// SLMN update: runs the base class's timer, then per state (+0x248): state 0 waits for its
// trigger (kind at +0x340: always, a player nearby, a player leaving range, or the map cell
// changing), then spawns its four parts and goes to state 1; state 2 waits until its timer
// (+0x24C) reaches the random delay (+0x250), then gathers the parts (4) once it has moved at
// least 5 steps and hasn't gathered yet, else moves them (3).
extern "C" void Slmn_Update(char* this_) {
    fn_80207A60(this_);
    switch (*(s32*)(this_ + 0x248)) {
    case 1:
        break;
    case 3:
        break;
    case 0: {
        u8 triggered = slmnCheck(this_, FALSE);
        if (triggered) {
            slmnSpawn(this_);
            Slmn_SetState(this_, 1);
        }
        break;
    }
    case 2:
        if (*(s32*)(this_ + 0x24c) >= *(s32*)(this_ + 0x250)) {
            if (!(*(u32*)(this_ + 0x230) & 0x2000) && *(u8*)(this_ + 0x34a) >= 5) {
                Slmn_SetState(this_, 4);
            } else {
                Slmn_SetState(this_, 3);
            }
        }
        break;
    }
}
#pragma opt_lifetimes reset
struct SlmnRandom {
    u32 seed;
    f32 get_ufloat_1() {
        union { f32 f; u32 s; } out;
        seed = seed * 0x19660d + 0x3c6ef35f;
        out.s = (seed >> 9) | 0x3f800000;
        return out.f - lbl_8053F8F8;
    }
};
struct SlmnGame { u8 pad[GAME_RNG_SEED]; SlmnRandom rnd; };
extern SlmnGame* gGameContext;
extern const f32 lbl_8053F8FC;
extern const f32 lbl_8053F908;
extern const f32 lbl_8053F90C;
extern "C" s32 Actor_FindPlayerInRange(void* this_, void* pos, f32 r);
extern "C" s32 Actor_GetDirToPlayer(void* this_, void* pos, s32 player, u8 flag);
extern "C" void SlmnPart_RequestMove(void* obj, s32 dir, u8 n);
extern "C" void SlmnPart_RequestGather(void* obj, f32* pos);

static inline BOOL slmnPartAlive(SlmnPart* part) {
    return !part->inactive && !part->dead;
}

static inline void slmnCenter(Slmn* this_, f32* out) {
    f32 sy; f32 sx; s32 id; Slmn* walker; s32 n; s32 i; char* a;
    n = 0;
    sy = sx = lbl_8053F8E0;
    i = 0;
    walker = this_;
    for (; i < 4; i++, walker = (Slmn*)((u8*)walker + 0x24)) {
        if (!walker->parts[0].inactive && !walker->parts[0].dead) {
            id = walker->parts[0].id;
            if (id >= 0) {
                a = (char*)ActorPool_GetByHandle(GetActorPool(), id);
                if (a != 0) {
                    n++;
                    sx += *(f32*)(a + 0xc);
                    sy += *(f32*)(a + 0x10);
                }
            }
        }
    }
    if (n > 0) {
        f32 inv = lbl_8053F8F8 / n;
        out[0] = sx * inv;
        out[1] = sy * inv;
    } else {
        out[0] = this_->pos[0];
        out[1] = this_->pos[1];
    }
}

static inline s32 slmnPickDir(char* this_, f32* pos) {
    s32 player = Actor_FindPlayerInRange(this_, pos, lbl_8053F8E0);
    if (player < 0) {
        return RandomInt(4);
    }
    u8 flag = FALSE;
    if (gGameContext->rnd.get_ufloat_1() < lbl_8053F8FC) {
        flag = TRUE;
    }
    return Actor_GetDirToPlayer(this_, pos, player, flag);
}

// Middle of the parts that are still alive, as slmnCenter.
static inline void slmnAimCenter(Slmn* this_, f32* out) {
    f32 sy; f32 sx; s32 n; s32 i; Slmn* walker; s32 id; char* a;
    n = 0;
    sy = sx = lbl_8053F8E0;
    i = 0;
    walker = this_;
    for (; i < 4; i++, walker = (Slmn*)((u8*)walker + 0x24)) {
        if (!walker->parts[0].inactive && !walker->parts[0].dead) {
            id = walker->parts[0].id;
            if (id >= 0) {
                a = (char*)ActorPool_GetByHandle(GetActorPool(), id);
                if (a != 0) {
                    n++;
                    sx += *(f32*)(a + 0xc);
                    sy += *(f32*)(a + 0x10);
                }
            }
        }
    }
    if (n > 0) {
        f32 inv = lbl_8053F8F8 / n;
        out[0] = sx * inv;
        out[1] = sy * inv;
    } else {
        out[0] = this_->pos[0];
        out[1] = this_->pos[1];
    }
}

extern "C" s32 GetOppositeDir(s32 dir);

// Picks a direction from the middle of the parts that are still alive.
static inline s32 slmnPickCenterDir(char* this_) {
    f32 pos[3];
    slmnAimCenter((Slmn*)this_, pos);
    return slmnPickDir(this_, pos);
}

// Works out where the parts should move to: from the middle of the live parts, one offset
// in the direction opposite the one picked towards the player, then back along the line's
// axis (also returned in axis: (0,1) for a vertical line, (1,0) for a horizontal one).
extern "C" void Slmn_GetRetreatPoint(char* this_, f32* out, f32* axis) {
    if (((Slmn*)this_)->horizontal == 0) {
        axis[0] = lbl_8053F8E0;
        axis[1] = lbl_8053F8E4;
    } else {
        axis[0] = lbl_8053F8E4;
        axis[1] = lbl_8053F8E0;
    }
    f32 center[2];
    slmnCenter((Slmn*)this_, center);
    s32 dir = GetOppositeDir(slmnPickCenterDir(this_));
    f32 offsetX, offsetY;
    offsetY = offsetX = lbl_8053F8E0;
    switch (dir) {
    case 0:
        offsetX += lbl_8053F908;
        break;
    case 1:
        offsetX -= lbl_8053F908;
        break;
    case 2:
        offsetY += lbl_8053F908;
        break;
    case 3:
        offsetY -= lbl_8053F908;
        break;
    }
    f32 x = (center[0] + offsetX) - lbl_8053F90C * axis[0];
    f32 y = (center[1] + offsetY) - lbl_8053F90C * axis[1];
    out[0] = x;
    out[1] = y;
}

#pragma opt_propagation off
// Enters a new state and restarts its timer (+0x24C). State 2 waits a random 60-180
// frames; state 3 picks a direction (towards the nearest player, else random) and moves
// every live part 1-3 steps that way, adding to the step count (+0x34A); state 4 sends
// the parts to their retreat points along the line's axis and marks the group gathered.
extern "C" void Slmn_SetState(char* this_, s32 state) {
    f32 target[2];
    f32 axisStep[2];
    f32 center[2];
    switch (state) {
    case 1:
        break;
    case 2:
        *(s32*)(this_ + 0x250) = RandomInt(0x79) + 0x3c;
        break;
    case 3: {
        s32 i;
        Slmn* walker;
        u8 steps;
        s32 dir;
        slmnCenter((Slmn*)this_, center);
        s32 player = Actor_FindPlayerInRange(this_, center, lbl_8053F8E0);
        if (player < 0) {
            dir = RandomInt(4);
        } else {
            u8 flag = FALSE;
            if (gGameContext->rnd.get_ufloat_1() < lbl_8053F8FC) flag = TRUE;
            dir = Actor_GetDirToPlayer(this_, center, player, flag);
        }
        {
            u8 amount = RandomInt(3) + 1;
            *(u8*)(this_ + 0x34a) += amount;
            steps = amount;
        }
        i = 0;
        walker = (Slmn*)this_;
        for (; i < 4; i++, walker = (Slmn*)((u8*)walker + 0x24)) {
            if (!walker->parts[0].inactive && !walker->parts[0].dead) {
                void* part = ActorPool_GetByHandle(GetActorPool(), walker->parts[0].id);
                if (part != 0) {
                    SlmnPart_RequestMove(part, dir, steps);
                }
            }
        }
        break;
    }
    case 4: {
        s32 i;
        Slmn* walker;
        Slmn_GetRetreatPoint(this_, target, axisStep);
        i = 0;
        walker = (Slmn*)this_;
        for (; i < 4; i++, walker = (Slmn*)((u8*)walker + 0x24)) {
            if (!walker->parts[0].inactive && !walker->parts[0].dead) {
                void* part = ActorPool_GetByHandle(GetActorPool(), walker->parts[0].id);
                if (part != 0) {
                    SlmnPart_RequestGather(part, target);
                }
            }
            target[0] += axisStep[0];
            target[1] += axisStep[1];
        }
        *(u32*)(this_ + 0x230) |= 0x2000;
        break;
    }
    case 5:
    case 6:
    case 7:
        break;
    }
    *(s32*)(this_ + 0x24c) = 0;
    *(s32*)(this_ + 0x248) = state;
}
#pragma opt_propagation reset
#include "JSystem/JAudio/JASFakeMatchFSA.h"
