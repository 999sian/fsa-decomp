#include "types.h"
#include "Game/SinitPoolChain.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JMath/JMath.h"
#include <float.h>

typedef JGeometry::TVec3<f32> Vec3f;

extern "C" void* GetCurrentSlotPtr(void* thisPtr);
extern "C" u8 fn_800FD894(void* ring, s32 id, u8* buf, s32 n);
extern "C" u8 fn_800FD5E8(void* ring, u32 i);
extern "C" u8 fn_800FD4C0(void* ring, u32 a, u32 b);
extern "C" s32 fn_800FE25C(void* ring, u32 i);
extern "C" Vec3f fn_800FE294(void* ring, u32 i);
extern "C" u8 fn_801CCBD0(const void* pos, s32 room);
extern "C" u8 fn_801CCB1C(const void* pos, s32 room);
extern "C" u8 fn_801CF888(void* this_, void* a, void* b, s32 room);
extern "C" u8 fn_801CAEF4(char* this_, void* p, s32 room);
extern "C" u8 fn_801C976C(char* this_);
extern "C" s32 fn_801CD664(s32 n);
extern "C" void* lbl_8053AAF8;
extern "C" f32 lbl_8053F080;
extern "C" f32 lbl_8053F084;
extern "C" f32 lbl_8053F088;
extern "C" f32 lbl_8053F08C;
extern "C" f32 lbl_8053F090;
extern "C" f32 lbl_8053F094;
extern "C" f32 lbl_8053F098;

static inline void tu801D3320_setCur(char* this_, u8 i) {
    u8* s = (u8*)GetCurrentSlotPtr(this_ + 0x358);
    if (i < s[2]) {
        s[3] = i;
    }
}

static inline void tu801D3320_setCurI(char* this_, int i) {
    u8* s = (u8*)GetCurrentSlotPtr(this_ + 0x358);
    u8 v = i;
    if (v < s[2]) {
        s[3] = v;
    }
}

static inline u8 tu801D3320_isFreeAt(const Vec3f& pos, s32 room) {
    s32 r = room;
    u8 ok = 1;
    if (fn_801CCBD0(&pos, r) || fn_801CCB1C(&pos, r)) {
        ok = 0;
    }
    return ok;
}

static inline u8 tu801D3320_isFreeT(Vec3f* pos, char* this_) {
    u8 ok = 1;
    s32 room = *(s32*)(this_ + 0x4);
    if (fn_801CCBD0(pos, room) || fn_801CCB1C(pos, room)) {
        ok = 0;
    }
    return ok;
}

static inline u8 tu801D3320_isFree(Vec3f* pos, s32 room) {
    u8 ok = 1;
    s32 r = room;
    if (fn_801CCBD0(pos, r) || fn_801CCB1C(pos, r)) {
        ok = 0;
    }
    return ok;
}

static inline u8 tu801D3320_farthest2(char* this_, u8* ids) {
    u8 n = fn_800FD894(GetCurrentSlotPtr(this_ + 0x358), *(s32*)(this_ + 0x4), ids, 0x30);
    u8 best = 0;
    f32 bestD = lbl_8053F080;
    for (int i = 0; i < n; i++) {
        if (fn_800FD5E8(GetCurrentSlotPtr(this_ + 0x358), ids[i])) {
            Vec3f p;
            p.set(fn_800FE294(GetCurrentSlotPtr(this_ + 0x358), ids[i]));
            if (tu801D3320_isFreeT(&p, this_)) {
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

static inline u8 tu801D3320_isFreeAt2(s32 room, const Vec3f& pos) {
    u8 ok = 1;
    if (fn_801CCBD0(&pos, room) || fn_801CCB1C(&pos, room)) {
        ok = 0;
    }
    return ok;
}

static inline u8 tu801D3320_farthest3(char* this_, u8* ids, int n) {
    u8 best = 0;
    f32 bestD = lbl_8053F080;
    u8* id = ids;
    for (int i = 0; i < n; i++, id++) {
        if (fn_800FD5E8(GetCurrentSlotPtr(this_ + 0x358), *id)) {
            Vec3f p;
            p.set(fn_800FE294(GetCurrentSlotPtr(this_ + 0x358), *id));
            if (tu801D3320_isFreeT(&p, this_)) {
                f32 dx = p.x - *(f32*)(this_ + 0xc);
                f32 dy = p.y - *(f32*)(this_ + 0x10);
                f32 dx2 = dx * dx;
                f32 dy2 = dy * dy;
                f32 d = dx2 + dy2;
                if (d > bestD) {
                    bestD = d;
                    best = *id;
                }
            }
        }
    }
    return best;
}

static inline u8 tu801D3320_farthest4(char* this_, u8* ids, int n) {
    u8 best = 0;
    f32 bestD = lbl_8053F080;
    for (int i = 0; i < n; i++) {
        if (fn_800FD5E8(GetCurrentSlotPtr(this_ + 0x358), ids[i])) {
            Vec3f p;
            p.set(fn_800FE294(GetCurrentSlotPtr(this_ + 0x358), ids[i]));
            if (tu801D3320_isFreeT(&p, this_)) {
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

static inline u8 tu801D3320_collect2(char* this_, u8* ids, u8* out) {
    u8 n = fn_800FD894(GetCurrentSlotPtr(this_ + 0x358), *(s32*)(this_ + 0x4), ids, 0x30);
    u8 count = 0;
    for (int i = 0; i < n; i++) {
        if (tu801D3320_isFreeAt(fn_800FE294(GetCurrentSlotPtr(this_ + 0x358), ids[i]), *(s32*)(this_ + 0x4))) {
            count++;
            *out++ = ids[i];
        }
    }
    return count;
}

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

static inline f32 tu801D3320_invSqrt(f32 x) {
    if (x <= lbl_8053F084) {
        return x;
    }
    f32 y = __frsqrte(x);
    y = lbl_8053F094 * y * (lbl_8053F098 - x * (y * y));
    return y;
}

static inline void tu801D3320_normalize(Vec3f& v) {
    f32 sq = v.squared();
    if (sq <= lbl_8053F088 * FLT_EPSILON) {
        return;
    }
    v.scale(tu801D3320_invSqrt(sq));
}

static inline u8 tu801D3320_getRoomIds(char* this_, u8* ids) {
    return fn_800FD894(GetCurrentSlotPtr(this_ + 0x358), *(s32*)(this_ + 0x4), ids, 0x30);
}

static inline void tu801D3320_setCurrent(char* this_, u32 i) {
    u8* s = (u8*)GetCurrentSlotPtr(this_ + 0x358);
    if (i < s[2]) {
        s[3] = i;
    }
}

static inline u8 tu801D3320_has(u32 id, u8* list, int n) {
    u8 found = 0;
    for (int i = 0; i < n; i++) {
        if (id == list[i]) {
            found = 1;
            break;
        }
    }
    return found;
}

static inline u8 tu801D3320_findFarthest(char* this_, u8* ids) {
    u8 n = tu801D3320_getRoomIds(this_, ids);
    u8 best = 0;
    f32 bestD = -1.0f;
    for (int i = 0; i < n; i++) {
        if (fn_800FD5E8(GetCurrentSlotPtr(this_ + 0x358), ids[i])) {
            Vec3f p;
            p.set(fn_800FE294(GetCurrentSlotPtr(this_ + 0x358), ids[i]));
            if (tu801D3320_isFreeT(&p, this_)) {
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

static inline u8 tu801D3320_pick(u8* list, int n) {
    return list[fn_801CD664(n)];
}

static inline u8 tu801D3320_isFreeRef(const Vec3f& pos, s32 room) {
    u8 ok = 1;
    s32 r = room;
    if (fn_801CCBD0(&pos, r) || fn_801CCB1C(&pos, r)) {
        ok = 0;
    }
    return ok;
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

static inline u8 tu801D3320_pickPoint(u8* list, int n) {
    s8 point = ((s8*)list)[fn_801CD664(n)];
    return point;
}

static inline bool tu801D3320_isPointInRoom(char* this_, u32 i, s32 room) {
    return room == fn_800FE25C(GetCurrentSlotPtr(this_ + 0x358), i);
}

static inline bool tu801D3320_isInCurrentRoom(char* this_, u32 i) {
    return tu801D3320_isPointInRoom(this_, i, *(s32*)(this_ + 0x4));
}

static inline s32 tu801D3320_getPointRoom(char* this_, u32 i) {
    return fn_800FE25C(GetCurrentSlotPtr(this_ + 0x358), i);
}

static inline bool tu801D3320_isInRoom(char* this_, u32 i, s32 room) {
    return room == fn_800FE25C(GetCurrentSlotPtr(this_ + 0x358), i);
}

static inline u8 tu801D3320_farthestOf(char* this_, u8* ids, int n) {
    u8 best = 0;
    f32 bestD = -1.0f;
    for (int i = 0; i < n; i++) {
        if (fn_800FD5E8(GetCurrentSlotPtr(this_ + 0x358), ids[i])) {
            Vec3f p;
            p.set(fn_800FE294(GetCurrentSlotPtr(this_ + 0x358), ids[i]));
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
        if (tu801D3320_isClear(fn_800FE294(GetCurrentSlotPtr(this_ + 0x358), ids[i]), *(s32*)(this_ + 0x4))) {
            count++;
            *out++ = ids[i];
        }
    }
    return count;
}

static inline f32 tu801D3320_normalizeR(Vec3f& v) {
    f32 sq = v.squared();
    if (sq <= lbl_8053F088 * FLT_EPSILON) {
        return lbl_8053F084;
    }
    f32 inv = tu801D3320_invSqrt(sq);
    v.scale(inv);
    return sq * inv;
}

extern "C" void fn_801D3320(char* this_) {
    u8 free[0x30];
    u8 ids[0x30];
    u8 ids2[0x30];
    if (*(u32*)(this_ + 0x230) & 0x2000000) {
        u8 n = tu801D3320_getRoomIds(this_, ids);
        u8 best = tu801D3320_farthestOf(this_, ids, n);
        tu801D3320_setCurrent(this_, best);
        ((Vec3f*)(this_ + 0x32c))->set(fn_800FE294(GetCurrentSlotPtr(this_ + 0x358), 0xff));
        return;
    }

    u8 count = tu801D3320_collectFree(this_, ids2, free);
    s8 sel = tu801D3320_pick(free, count);
    tu801D3320_setCurrent(this_, (u8)sel);
    ((Vec3f*)(this_ + 0x32c))->set(fn_800FE294(GetCurrentSlotPtr(this_ + 0x358), 0xff));
    if (count == 1) {
        return;
    }
    u8 next = fn_801C976C(this_);
    int curRoom = *(int*)(this_ + 0x4);
    if (curRoom != fn_800FE25C(GetCurrentSlotPtr(this_ + 0x358), next)) {
        return;
    }
    if (!tu801D3320_contains(next, free, count)) {
        return;
    }
    Vec3f cur;
    cur = *(Vec3f*)(this_ + 0x32c);
    Vec3f nxt;
    nxt = fn_800FE294(GetCurrentSlotPtr(this_ + 0x358), next);
    if (fn_800FD4C0(GetCurrentSlotPtr(this_ + 0x358), (u8)sel, next)) {
        if (fn_801CF888(this_, &cur, &nxt, *(s32*)(this_ + 0x4))) {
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
    d.scale(((JMARandFast*)((u8*)lbl_8053AAF8 + 0xb4))->get_ufloat_1());
    u8 a = fn_800FD5E8(GetCurrentSlotPtr(this_ + 0x358), (u8)sel);
    u8 b = fn_800FD5E8(GetCurrentSlotPtr(this_ + 0x358), next);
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

void __sinit_tu_801D3320_cpp(void) {}
