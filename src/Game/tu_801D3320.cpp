#include "Game/RegionalOffsets.h"
#include "types.h"
#include "Game/SinitPoolChain.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JMath/JMath.h"
#include <float.h>

typedef JGeometry::TVec3<f32> Vec3f;

extern "C" void* GetCurrentSlotPtr(void* thisPtr);
extern "C" u8 Rail_CollectNodeIndicesByRoom(void* ring, s32 id, u8* buf, s32 n);
extern "C" u8 Rail_HasNeighborWithDifferentId(void* ring, u32 i);
extern "C" u8 fn_800FD4C0(void* ring, u32 a, u32 b);
extern "C" s32 Rail_GetNodeRoom(void* ring, u32 i);
extern "C" Vec3f Rail_GetNodePos(void* ring, u32 i);
extern "C" u8 fn_801CCBD0(const void* pos, s32 room);
extern "C" u8 fn_801CCB1C(const void* pos, s32 room);
extern "C" u8 ItemBase_IsPathBlocked(void* this_, void* a, void* b, s32 room);
extern "C" u8 fn_801CAEF4(char* this_, void* p, s32 room);
extern "C" u8 fn_801C976C(char* this_);
extern "C" s32 RandomInt(s32 n);
extern "C" void* gGameContext;

static inline u8 tu801D3320_contains(u8 id, u8* list, int n) {
    u8 found = 0;
    for (int i = 0; i < n; i++) {
        if (id == list[i]) {
            found = 1;
            break;
        }
    }
    return found;
}

static inline u8 tu801D3320_getRoomIds(char* this_, u8* ids) {
    return Rail_CollectNodeIndicesByRoom(GetCurrentSlotPtr(this_ + 0x358), *(s32*)(this_ + 0x4), ids, 0x30);
}

static inline void tu801D3320_setCurrent(char* this_, u32 i) {
    u8* s = (u8*)GetCurrentSlotPtr(this_ + 0x358);
    if (i < s[2]) {
        s[3] = i;
    }
}

static inline u8 tu801D3320_isClear(const Vec3f& pos, s32 room) {
    u8 ok = 1;
    if (fn_801CCBD0(&pos, room) || fn_801CCB1C(&pos, room)) {
        ok = 0;
    }
    return ok;
}

static inline u8 tu801D3320_isClearHere(char* this_, const Vec3f& pos) {
    u8 ok = 1;
    int room = *(int*)(this_ + 0x4);
    if (fn_801CCBD0(&pos, room) || fn_801CCB1C(&pos, room)) {
        ok = 0;
    }
    return ok;
}

static inline s8& tu801D3320_pickPoint(u8* list, int n) {
    return ((s8*)list)[RandomInt(n)];
}

static inline bool tu801D3320_isPointInRoom(char* this_, u32 i, s32 room) {
    return room == Rail_GetNodeRoom(GetCurrentSlotPtr(this_ + 0x358), i);
}

static inline bool tu801D3320_isInCurrentRoom(char* this_, u32 i) {
    return tu801D3320_isPointInRoom(this_, i, *(s32*)(this_ + 0x4));
}

static inline u8 tu801D3320_farthestOf(char* this_, u8* ids, int n) {
    u8 best = 0;
    f32 bestD = -1.0f;
    for (int i = 0; i < n; i++) {
        if (Rail_HasNeighborWithDifferentId(GetCurrentSlotPtr(this_ + 0x358), ids[i])) {
            Vec3f p;
            p.set(Rail_GetNodePos(GetCurrentSlotPtr(this_ + 0x358), ids[i]));
            if (tu801D3320_isClearHere(this_, p)) {
                f32 dx = p.x - *(f32*)(this_ + 0xc);
                f32 dy = p.y - *(f32*)(this_ + 0x10);
                f32 dx2 = dx * dx;
                f32 dy2 = dy * dy;
                f32 d = dx2 + dy2;
                if (d > bestD) {
                    bestD = d;
                    best = ids[i];
                }
            }
        }
    }
    return best;
}

static inline u8 tu801D3320_collectFree(char* this_, u8* ids, u8* out) {
    u8 n = tu801D3320_getRoomIds(this_, ids);
    u8 count = 0;
    for (int i = 0; i < n; i++) {
        if (tu801D3320_isClear(Rail_GetNodePos(GetCurrentSlotPtr(this_ + 0x358), ids[i]), *(s32*)(this_ + 0x4))) {
            count++;
            *out++ = ids[i];
        }
    }
    return count;
}

extern "C" void fn_801D3320(char* this_) {
    u8 free[0x30];
    u8 ids[0x30];
    u8 ids2[0x30];
    if (*(u32*)(this_ + 0x230) & 0x2000000) {
        u8 n = tu801D3320_getRoomIds(this_, ids);
        u8 best = tu801D3320_farthestOf(this_, ids, n);
        tu801D3320_setCurrent(this_, best);
        ((Vec3f*)(this_ + 0x32c))->set(Rail_GetNodePos(GetCurrentSlotPtr(this_ + 0x358), 0xff));
        return;
    }

    u8 count = tu801D3320_collectFree(this_, ids2, free);
    u8 sel = tu801D3320_pickPoint(free, count);
    tu801D3320_setCurrent(this_, sel);
    ((Vec3f*)(this_ + 0x32c))->set(Rail_GetNodePos(GetCurrentSlotPtr(this_ + 0x358), 0xff));
    if (count == 1) {
        return;
    }
    u8 next = fn_801C976C(this_);
    if (!tu801D3320_isInCurrentRoom(this_, next)) {
        return;
    }
    if (!tu801D3320_contains(next, free, count)) {
        return;
    }
    Vec3f cur;
    cur = *(Vec3f*)(this_ + 0x32c);
    Vec3f nxt;
    nxt = Rail_GetNodePos(GetCurrentSlotPtr(this_ + 0x358), next);
    if (fn_800FD4C0(GetCurrentSlotPtr(this_ + 0x358), sel, next)) {
        if (ItemBase_IsPathBlocked(this_, &cur, &nxt, *(s32*)(this_ + 0x4))) {
            return;
        }
    }
    Vec3f d = nxt;
    d.sub(cur);
    d.z = 0.0f;
    if (d.squared() <= JGeometry::TUtilf::epsilon()) {
        return;
    }
    Vec3f dir = d;
    d.scale(((JMARandFast*)((u8*)gGameContext + GAME_RNG_SEED))->get_ufloat_1());
    u8 a = Rail_HasNeighborWithDifferentId(GetCurrentSlotPtr(this_ + 0x358), sel);
    u8 b = Rail_HasNeighborWithDifferentId(GetCurrentSlotPtr(this_ + 0x358), next);
    if (a) {
        if (d.squared() < 1024.0f) {
            d.set(dir);
            d.normalize();
            d.scale(32.0f);
        }
    } else if (b) {
        f32 len = dir.length();
        if (d.length() > len - 32.0f) {
            d.set(dir);
            d.normalize();
            d.scale(len - 32.0f);
        }
    }
    ((Vec3f*)(this_ + 0x32c))->add(d);
    if (!tu801D3320_isClearHere(this_, *(Vec3f*)(this_ + 0x32c)) || fn_801CAEF4(this_, this_ + 0x32c, *(s32*)(this_ + 0x4))) {
        if (b) {
            ((Vec3f*)(this_ + 0x32c))->set(cur);
            return;
        }
        if (a) {
            tu801D3320_setCurrent(this_, next);
            ((Vec3f*)(this_ + 0x32c))->set(nxt);
            return;
        }
        ((Vec3f*)(this_ + 0x32c))->set(cur);
        if (fn_801CAEF4(this_, this_ + 0x32c, *(s32*)(this_ + 0x4))) {
            tu801D3320_setCurrent(this_, next);
            ((Vec3f*)(this_ + 0x32c))->set(nxt);
        }
    }
}

// MWCC generates the code to initialize the nine JAS pools and register their destructors.
void __sinit_tu_801D3320_cpp(void) {}
