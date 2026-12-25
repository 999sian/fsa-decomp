// TU 0x8020d58c-0x8020db74: double-buffered list of actor hit rectangles.
// A function-local static manager holds two lists of up to 80 rects; the
// game flips them each frame, adds rects for actors and queries them.
#include "types.h"
#include "JSystem/JGeometry/Box.h"

#include "Game/HitRect.h"

extern "C" void* GetActorPool(void);
extern "C" u8* ActorPool_GetByHandle(void* mgr, s32 id);

extern "C" HitRectMgr* fn_8020D58C() {
    static HitRectMgr sMgr;
    return &sMgr;
}

HitRectList::HitRectList() {
    count = 0;
}

extern "C" void fn_8020D660(HitRectMgr* m) {
    m->cur ^= 1;
    m->other ^= 1;
    *(s32*)((u8*)m + m->cur * sizeof(HitRectList) + 4) = 0;
}

extern "C" void fn_8020D690(HitRectMgr* m) {
    m->reset();
}

static inline bool hitContains(const HitBox& b, const JGeometry::TVec2<f32>& p) {
    return p.x >= b.i.x && p.y >= b.i.y && p.x < b.f.x && p.y < b.f.y;
}

static inline bool hitRectContains(const HitRect& r, const JGeometry::TVec2<f32>& p) {
    return p.x >= r.box.i.x && p.y >= r.box.i.y && p.x < r.box.f.x && p.y < r.box.f.y;
}

// NONMATCHING: register allocation (retail gives the params r28-r31).
#pragma push
#pragma opt_lifetimes off
static inline bool hitFirstContains(const HitRectList* l, const JGeometry::TVec2<f32>& p) {
    return p.x >= l->rects[0].box.i.x && p.y >= l->rects[0].box.i.y && p.x < l->rects[0].box.f.x && p.y < l->rects[0].box.f.y;
}

static inline bool hitRectSearch(const HitRectList* l, s32 kind, const JGeometry::TVec2<f32>& pos, s32 exclude, const u32* names) {
    s32 i;
    bool hit;
    s32 id;
    const HitRectList* cur;
    s32 n;
    n = l->count;
    cur = l;
    hit = false;
    for (i = 0; i < n; i++, cur = (const HitRectList*)((const u8*)cur + sizeof(HitRect))) {
        if (cur->rects[0].kind == kind) {
            id = cur->rects[0].actorId;
            if (id != exclude && hitFirstContains(cur, pos)) {
                hit = true;
                if (names != 0) {
                    u8* a = ActorPool_GetByHandle(GetActorPool(), id);
                    if (a == 0) {
                        hit = false;
                    } else {
                        for (const u32* p = names; *p != 'NULL'; p++) {
                            if (*p == *(u32*)(a + 0x1a0)) {
                                hit = false;
                                break;
                            }
                        }
                    }
                }
                if (hit) break;
            }
        }
    }
    return hit;
}

extern "C" bool fn_8020D6AC(const HitRectList* l, s32 kind, const JGeometry::TVec2<f32>& pos, s32 exclude, const u32* names) {
    register s32 i;
    register bool hit;
    register s32 id;
    register const HitRectList* cur;
    register s32 n;
    n = l->count;
    cur = l;
    hit = false;
    i = 0;
    while (i < n) {
        if (cur->rects[0].kind == kind) {
            id = cur->rects[0].actorId;
            if (id != exclude && hitContains(cur->rects[0].box, pos)) {
                hit = true;
                if (names != 0) {
                    u8* a = ActorPool_GetByHandle(GetActorPool(), id);
                    if (a == 0) {
                        hit = false;
                    } else {
                        for (const u32* p = names; *p != 'NULL'; p++) {
                            if (*p == *(u32*)(a + 0x1a0)) {
                                hit = false;
                                break;
                            }
                        }
                    }
                }
                if (hit) break;
            }
        }
        cur = (const HitRectList*)((const u8*)cur + sizeof(HitRect));
        i++;
    }
    return hit;
}
#pragma pop
extern "C" void fn_8020D7D0(HitRectList* l, s32 actorId) {
    u8* a = ActorPool_GetByHandle(GetActorPool(), actorId);
    if (a != 0 && a[0x11c] != 0) {
        f32* pos = (f32*)(a + 0xc);
        f32* box = (f32*)(a + 0x80);
        HitBox b = *(HitBox*)box;
        b.addPos(*(JGeometry::TVec2<f32>*)pos);
        l->add(b.i.x, b.i.y, b.f.x, b.f.y, *(s32*)(a + 0x4), actorId);
    }
}

// NONMATCHING: retail keeps box.i.x in f3 and reloads the other fields.
extern "C" void fn_8020D8C0(HitRectList* l, const HitBox& b, s32 kind, s32 actorId) {
    const volatile f32* v = (const volatile f32*)&b;
    if (l->count < 80 && v[2] - b.i.x > 0.0f && v[3] - v[1] > 0.0f) {
        f32 y1, x1, y0, x0;
        x0 = b.i.x;
        y0 = b.i.y;
        x1 = b.f.x;
        y1 = b.f.y;
        l->rects[l->count].box.set(x0, y0, x1, y1);
        l->rects[l->count].kind = kind;
        l->rects[l->count].actorId = actorId;
        l->count++;
    }
}

#include "JSystem/JAudio/JASFakeMatchFSA.h"
