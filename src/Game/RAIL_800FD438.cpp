// RAIL_800FD438: .text 0x800FD438-0x800FE8C0 (actor RAIL)
// Function bodies adapted from EverydaySimpleDev/FSA-Decomp (CC0).
#include "types.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JMath/JMath.h"

#include "Game/RailRing.h"

extern f32 lbl_8053C0B8;
extern const f32 lbl_8053C0D0;

static inline u8 railNoFlag4(RailNode* node) {
    return ((node->mFlags >> 2) & 1) ^ 1;
}
extern "C" u8 fn_800FE090(RailRing* ring, RailVec* pos, RailVec* out);
#include "std/math.h"

// ---- from Game/fn_800FD438_dtor.cpp

extern "C" void __dt__5ActorFv(void* this_, int flag);
#ifndef dtor_80084580
#define dtor_80084580(p) (::operator delete(p))
#endif
extern void* lbl_8049C770[];

extern "C" void* fn_800FD438(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        *(void**)this_ = lbl_8049C770;
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            dtor_80084580(this_);
        }
    }
    return this_;
}

// ---- from Game/oscluster_800fde38.cpp

extern "C" {

/* fn_800FDE38(ringArray): a "ping-pong" direction stepper for the same
 * ring struct documented in oscluster_800fd498.c/Rail_CollectNodeIndicesByRoom/Rail_GetArcStep
 * (`+0x1`=direction mode, `+0x2`=ring size, `+0x3`=accumulator index).
 * Toggles the direction mode, then increments or decrements the
 * accumulator index accordingly, and reverses direction automatically
 * when the accumulator underflows (`0xFF`) or reaches the ring size -
 * i.e. this steps the accumulator back and forth between `0` and
 * `size-1` rather than wrapping around like `Rail_Step`'s plain
 * stepper. A natural fit for animating a wave/oscillation traveling
 * back and forth along a chain of ring segments. No extab content of
 * its own, landed via the ordinary ASM/nofralloc convention. Caller
 * not traced.
 */

void fn_800FDE38(void* ringArray)
{
    char* r = (char*)ringArray;
    u8 dir;

    dir = *(u8*)(r + 0x1) ^ 1;
    *(u8*)(r + 0x1) = dir;

    if (*(u8*)(r + 0x1) == 0) {
        u8 idx = *(u8*)(r + 0x3);
        *(u8*)(r + 0x3) = idx + 1;
    } else {
        u8 idx = *(u8*)(r + 0x3);
        *(u8*)(r + 0x3) = idx - 1;
    }

    {
        u8 idx = *(u8*)(r + 0x3);
        if (idx == 0xff) {
            u8 size = *(u8*)(r + 0x2);
            *(u8*)(r + 0x3) = size - 1;
            return;
        }
        if (idx != *(u8*)(r + 0x2)) {
            return;
        }
        *(u8*)(r + 0x3) = 0;
    }
}

#pragma opt_deadcode off
extern "C" u8 RailRing_CalcVelocity(RailRing* ring, const RailVec* pos, f32* vel, s32* id, s16* angOut, s32 maxTurn, f32 speed) {
    RailVec target;
    RailVec p = *pos;
    s32 ang;
    u8 res = fn_800FE090(ring, &p, &target);
    f32 dx = target.x - pos->x;
    f32 dy = target.y - pos->y;
    f32 rad = JMath::atanTable_.atan2_(dx, dy);
    ang = (s32)(rad * lbl_8053C0D0);
    s32 out;
    if (id != NULL) {
        s32 nodeId = ring->mNodes[ring->mCur]->mId;
        if (*id != nodeId) {
            *id = nodeId;
            vel[0] = dx;
            vel[1] = dy;
            return 4;
        }
    }
    if (lbl_8053C0B8 == vel[0] && lbl_8053C0B8 == vel[1] && railNoFlag4(ring->mNodes[ring->mCur])) {
        out = ang;
    } else {
        s16 diff;
        s32 cur;
        f32 rad2 = JMath::atanTable_.atan2_(vel[0], vel[1]);
        cur = (s32)(rad2 * lbl_8053C0D0);
        diff = ang - cur;
        if (diff >= 0) {
            if (diff > (s16)maxTurn) {
                ang = cur + maxTurn;
            } else {
                ang = (int)ang;
            }
        } else if (diff < -(s16)maxTurn) {
            ang = cur - maxTurn;
        }
        out = ang;
    }
    vel[0] = speed * JMath::sincosTable_.sinShort(out);
    vel[1] = speed * JMath::sincosTable_.cosShort(out);
    if (angOut != NULL) {
        *angOut = out;
    }
    return res;
}
#pragma opt_deadcode reset
} // extern "C"


// ---- rail node ring helpers

extern f32 lbl_8053C0B0;
extern f32 lbl_8053C0D8;
// Id of node i; 0xff means the current node.
static inline s32 railNodeId(RailRing* ring, u8 i) {
    if (i == 0xff) {
        return ring->mNodes[ring->mCur]->mId;
    }
    return ring->mNodes[i]->mId;
}
static inline u32 railLoopMode(RailRing* ring, u8 n);

extern f32 lbl_8053C0B4;
extern f32 lbl_8053C0C0;
extern f32 lbl_8053C0D4;
extern "C" u8 fn_800FE090(RailRing* ring, RailVec* pos, RailVec* out) {
    u8 ret = 0;
    RailNode* node = ring->mNodes[ring->mCur];
    f32 dx = node->mPos.x - pos->x;
    f32 dy = node->mPos.y - pos->y;
    if (JGeometry::TUtil<f32>::sqrt(dx * dx + dy * dy) < lbl_8053C0D4) {
        u32 mode;
        u8 cur;
        cur = ring->mCur;
        mode = ring->mNodes[cur]->mFlags & 3;
        ret = 2;
        if (cur == 0) {
            ret = 1;
            if ((ring->mNodes[ring->mSize - 1]->mFlags & 3) == 2 && ring->mDir == 1) {
                ring->mDir = 0;
            }
        } else if (cur == ring->mSize - 1) {
            ret = 3;
            if (mode != 1) {
                if (mode != 2) {
                    goto out;
                }
                ring->mDir ^= 1;
            }
        }
        if (ring->mDir == 0) {
            ring->mCur++;
        } else {
            ring->mCur--;
        }
        if (ring->mCur == ring->mSize) {
            ring->mCur = 0;
        }
        if (ring->mCur == 0xff) {
            ring->mCur = ring->mSize - 1;
        }
    }
out:
    node = ring->mNodes[ring->mCur];
    out->x = node->mPos.x;
    out->y = node->mPos.y;
    out->z = node->mPos.z;
    return ret;
}

extern "C" void fn_800FD498(void) {}
extern "C" void fn_800FD49C(void) {}

extern "C" void fn_800FD4A0(RailNode* node) {
    node->mPos.x += 8.0f;
    node->mPos.y += 8.0f;
}

extern "C" BOOL fn_800FD4C0(RailRing* ring, u8 a, u8 b) {
    u8 f8 = 0;
    u8 f10 = 0;
    u32 flags = ring->mNodes[a]->mFlags;
    if (flags & 8) {
        f8 = 1;
    } else if (flags & 0x10) {
        f10 = 1;
    }
    flags = ring->mNodes[b]->mFlags;
    if (flags & 8) {
        f8 = 1;
    } else if (flags & 0x10) {
        f10 = 1;
    }
    if (f8 == 1 && f10 == 1) {
        return TRUE;
    }
    return FALSE;
}

extern "C" u32 fn_800FD548(RailRing* ring, u8 i) {
    if (i == 0xff) {
        i = ring->mCur;
    }
    if (ring->mDir != 0) {
        return (ring->mNodes[i]->mFlags >> 3) & 1;
    }
    return (ring->mNodes[i]->mFlags >> 4) & 1;
}

extern "C" BOOL Rail_IsNodeFlag4Clear(RailRing* ring, u8 i) {
    u32 f;
    if (i == 0xff) {
        f = ring->mNodes[ring->mCur]->mFlags & 4;
    } else {
        f = ring->mNodes[i]->mFlags & 4;
    }
    if (f != 0) {
        return FALSE;
    }
    return TRUE;
}

#pragma opt_propagation off
// Check only the travel direction for the current-node sentinel, or both neighbors for an explicit index.
extern "C" BOOL Rail_HasNeighborWithDifferentId(RailRing* ring, u8 nodeIndex) {
    s32 nodeCount = ring->mSize;
    u32 loopMode = ring->mNodes[nodeCount - 1]->mFlags & RAIL_LOOP_MODE_MASK;
    if (nodeIndex == RAIL_USE_CURRENT_NODE) {
        u8 currentIndex = ring->mCur;
        s16 adjacentIndex = currentIndex;
        if (ring->mDir != 0) {
            adjacentIndex--;
        } else {
            adjacentIndex++;
        }
        if (adjacentIndex < 0) {
            if (loopMode == RAIL_LOOP_WRAP) {
                adjacentIndex = nodeCount - 1;
            } else {
                return FALSE;
            }
        } else if (adjacentIndex == nodeCount) {
            if (loopMode == RAIL_LOOP_WRAP) {
                adjacentIndex = 0;
            } else {
                return FALSE;
            }
        }
        if (railNodeId(ring, currentIndex) != railNodeId(ring, adjacentIndex)) {
            return TRUE;
        }
    } else {
        s32 nextIndex = nodeIndex + 1;
        s32 prevIndex = nodeIndex - 1;
        if (nextIndex == nodeCount) {
            if (loopMode == RAIL_LOOP_WRAP) {
                nextIndex = 0;
            } else {
                nextIndex--;
            }
        } else if (prevIndex < 0) {
            if (loopMode == RAIL_LOOP_WRAP) {
                prevIndex = (s16)(nodeCount - 1);
            } else {
                prevIndex = 0;
            }
        }
        if (railNodeId(ring, nodeIndex) != railNodeId(ring, nextIndex)) {
            return TRUE;
        }
        if (railNodeId(ring, nodeIndex) != railNodeId(ring, prevIndex)) {
            return TRUE;
        }
    }
    return FALSE;
}
#pragma opt_propagation reset
extern "C" u8 fn_800FE21C(RailRing* ring, u8 i) {
    if (i == 0xff) {
        return ring->mNodes[ring->mCur]->mFlags >> 24;
    }
    return ring->mNodes[i]->mFlags >> 24;
}

extern "C" s32 Rail_GetNodeRoom(RailRing* ring, u8 i) {
    if (i == 0xff) {
        return ring->mNodes[ring->mCur]->mId;
    }
    return ring->mNodes[i]->mId;
}

extern "C" RailVec Rail_GetNodePos(RailRing* ring, u8 i) {
    if (i == 0xff) {
        return ring->mNodes[ring->mCur]->mPos;
    }
    return ring->mNodes[i]->mPos;
}

extern "C" u8 fn_800FE2E4(RailRing* ring, const RailVec* pos, s32 id) {
    f32 best = lbl_8053C0D8;
    for (u16 i = 0; i < ring->mSize; i++) {
        s32 nodeId;
        if ((u8)i == 0xff) {
            nodeId = ring->mNodes[ring->mCur]->mId;
        } else {
            nodeId = ring->mNodes[(u8)i]->mId;
        }
        if (id == nodeId) {
            RailVec d = ring->mNodes[i]->mPos;
            d.sub(*pos);
            f32 mag = PSVECMag(&d);
            if (mag < best) {
                best = mag;
                ring->mCur = i;
            }
        }
    }
    return ring->mCur;
}

extern "C" u8 fn_801F71E8(void* pool, u8 type, void** out, s32* count, s32 max);
extern "C" void* GetActorPool(void);
// Validate the rail's node order and select the nearest node in this room within 10000 units.
extern "C" BOOL fn_800FE3EC(RailRing* ring, s32 railId, RailVec* pos, s32 room) {
    s32 count;
    void* actors[0x31];
    s32 i;

    ring->m0 = railId;
    ring->mSize = 0;
    ring->mCur = 0;
    ring->mDir = 0;
    count = 0;
    for (int j = 0; j < 0x31; j++) {
        ring->mNodes[j] = NULL;
    }

    u8 allCollected = fn_801F71E8(GetActorPool(), ring->m0, actors, &count, 0x31);
    ring->mSize = count;
    if (!allCollected || ring->mSize == 0) {
        return FALSE;
    }

    for (i = 0; i < ring->mSize; i++) {
        u8 nodeIndex = (((RailNode*)actors[i])->mFlags >> 16) & 0xff;
        if (nodeIndex >= ring->mSize || ring->mNodes[nodeIndex] != NULL) {
            return FALSE;
        }
        ring->mNodes[nodeIndex] = (RailNode*)actors[i];
    }

    for (i = 0; i < ring->mSize; i++) {
        if (ring->mNodes[i] == NULL) {
            return FALSE;
        }
    }

    RailVec origin = *pos;
    f32 nearestDistance = lbl_8053C0D8;
    for (u16 k = 0; k < ring->mSize; k++) {
        s32 nodeRoom;
        u8 nodeIndex = k;
        if (nodeIndex == 0xff) {
            nodeRoom = ring->mNodes[ring->mCur]->mId;
        } else {
            nodeRoom = ring->mNodes[nodeIndex]->mId;
        }
        if (room == nodeRoom) {
            RailVec delta = ring->mNodes[k]->mPos;
            delta.sub(origin);
            f32 distance = PSVECMag(&delta);
            if (distance < nearestDistance) {
                nearestDistance = distance;
                ring->mCur = k;
            }
        }
    }
    return TRUE;
}

extern "C" void OSPanic(const char* file, int line, const char* msg, ...);
extern char lbl_80463A70[];
extern char lbl_80463A80[];

static inline u32 railLoopMode(RailRing* ring, u8 n) {
    return ((RailNode**)ring)[n]->mFlags & 3;
}

#pragma opt_propagation off
extern "C" void Rail_Step(RailRing* ring, s8 step) {
    u8 size;
    u32 mode;
    s32 idx;
    idx = ring->mCur;
    size = ring->mSize;
    idx += step;
    mode = railLoopMode(ring, size);
    if ((s16)idx < 0) {
        if (mode == 1) {
            ring->mCur = size + idx;
        } else {
            ring->mCur = 0;
        }
    } else if ((s16)idx >= size) {
        idx -= size;
        if (mode == 1) {
            ring->mCur = idx;
        } else {
            ring->mCur = size - 1;
        }
    } else {
        ring->mCur = idx;
    }
}
#pragma opt_propagation reset
extern "C" u8 Rail_CollectNodeIndicesByRoom(RailRing* ring, s32 id, u8* out, s32 max) {
    if (id == -1) {
        if (out != NULL) {
            for (u8 i = 0; i < ring->mSize; i++) {
                out[i] = i;
            }
        }
        return ring->mSize;
    }
    u8 n = 0;
    for (u8 i = 0; i < ring->mSize; i++) {
        if (id == railNodeId(ring, i)) {
            if (max == n) {
                OSPanic(lbl_80463A70, 0x1a3, lbl_80463A80);
            }
            out[n++] = i;
        }
    }
    return n;
}

// Movement for step `step` of `numSteps` along a half-circle arc from `pos` to a ring node
// (`nodeIndex`, or the ring's current node when 0xFF): the difference between the
// cosine-scaled offsets from the arc's midpoint at this step and the previous one.
extern "C" RailVec Rail_GetArcStep(RailRing* ring, RailVec* pos, s32 step, s32 numSteps, u8 nodeIndex) {
    RailVec delta;
    RailVec prevOffset;
    RailVec mid;
    RailVec target;
    RailVec dir;
    RailVec nodePos;
    if (nodeIndex == 0xff) nodePos = ring->mNodes[ring->mCur]->mPos;
    else nodePos = ring->mNodes[nodeIndex]->mPos;
    target = nodePos;
    mid.add(*pos, target);
    mid.scale(0.5f);
    delta.sub(target, *pos);
    f32 radius = PSVECMag(&delta) * 0.5f;
    if (numSteps == 0) return delta;
    if (step == 0) {
        delta.zero();
        return delta;
    }
    u16 angleStep = 0x8000 / numSteps;
    dir.sub(*pos, mid);
    dir.normalize();
    f32 dx = dir.x;
    f32 dy = dir.y;
    f32 dz = dir.z;
    delta.set(dx, dy, dz);
    f32 curScale = radius * JMath::sincosTable_.mTable[(u16)(step * angleStep) >> 5].second;
    delta.scale(curScale);
    prevOffset.set(dx, dy, dz);
    f32 prevScale = radius * JMath::sincosTable_.mTable[(u16)((step - 1) * angleStep) >> 5].second;
    prevOffset.scale(prevScale);
    return delta - prevOffset;
}

extern "C" RailVec fn_800FDC70(RailRing* ring, const RailVec* pos, s32 n, u8 i) {
    RailVec d = Rail_GetNodePos(ring, i);
    d -= *pos;
    f32 mag = PSVECMag(&d);
    if (n == 0) {
        return d;
    }
    d.normalize();
    d.scale(mag / n);
    return d;
}

// Construct the nine shared JAS memory pools once and register their destructors.
#include "JSystem/JAudio/JASFakeMatchFSA.h"
#include "JSystem/JGeometry/Util.h"
