// TU 0x80207548-0x80207d84.
// Function bodies from EverydaySimpleDev/FSA-Decomp (CC0), commit 09725c3.
#include "types.h"
#include "Game/ItemBase.h"
#define GAME_ACTOR_USE_SDK_VEC
#include "Game/Actor.h"
#include "JSystem/JGeometry/Vec.h"

extern "C" void detach__5ActorFv(void* this_);

class ActorV19 : public Actor {
public:
    virtual u8 v19(s32 a, f32* b);
};

struct Entry_80207548 {
    s32 m00;
    u8 m04;
    s32 m08;
    s32 m0C;
    f32 m10[3];
    s32 m1C;
    u8 m20;
};

struct Layout_80207548 : public Actor {
    u8 pad[0x2a8 - sizeof(Actor)];
    u8 m2A8;
    u8 m2A9;
    u8 m2AA;
    s32 m2AC;
    Entry_80207548 entries[4];
};

// ---- fn_80207548_dtor.cpp ----
extern "C" void __dt__5ActorFv(void* this_, int flag);
#ifndef dtor_80084580
#define dtor_80084580(p) (::operator delete(p))
#endif
extern void* lbl_804A5B28[];
extern void* lbl_804A4808[];
extern void* lbl_8049CC34[];

extern "C" void* fn_80207548(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        char* p = (char*)this_;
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
        if (freeFlag > 0) {
            dtor_80084580(this_);
        }
    }
    return this_;
}

extern "C" void* GetActorPool(void);
extern "C" void* ActorPool_GetByHandle(void* mgr, s32 id);
extern "C" s32 fn_801CB434(s32 a, f32* b, s32 c);
extern "C" s32 fn_8023DE58(s32 i);
extern "C" f32* GetPlayerPosition(s32 i);

static inline bool isPlayerInArea(s32 area, s32 player) {
    return area == fn_8023DE58(player);
}

static inline bool isPlayerInActorArea(const Actor* actor, s32 player) {
    s32 area = actor->field_04;
    return area == fn_8023DE58(player);
}

static inline Actor* getActor(s32 id) {
    return (Actor*)ActorPool_GetByHandle(GetActorPool(), id);
}

static inline s32 findActorAt(s32 area, JGeometry::TVec3f* pos) {
    return fn_801CB434(area, &pos->x, 1);
}

static inline s32 findActorNear(const Actor* actor, JGeometry::TVec3f* pos) {
    return findActorAt(actor->field_04, pos);
}

static inline void pushTowardPlayer(Layout_80207548* this_, s32 id, s32 kind, JGeometry::TVec3f& v, JGeometry::TVec3f& vel) {
    if (kind >= 0 && kind < 4) {
        if (isPlayerInActorArea(this_, kind) && (u8)this_->v17(this_->field_04, (f32*)&v)) {
            Actor* a = getActor(id);
            if (a != 0) {
                JGeometry::TVec2f dir(GetPlayerPosition(kind)[0] - v.x, GetPlayerPosition(kind)[1] - v.y);
                dir.normalize();
                dir.scale(2.0f);
                vel.set(dir.x, dir.y, a->field_3C.z);
                *(JGeometry::TVec3f*)&a->field_3C = vel;
            }
        }
    }
}

extern "C" void fn_802075D8(Layout_80207548* this_, u16 idx) {
    bool allSet = true;

    this_->entries[idx].m20 = 1;
    for (int i = 0; i < 4; i++) {
        if (i != idx && this_->entries[i].m20 == 0) {
            allSet = false;
        }
    }
    if (this_->m2A8 != 0 && (this_->m2A9 & (1 << idx))) {
        JGeometry::TVec3f vel;
        JGeometry::TVec3f v(this_->field_0C);
        Actor* obj = (Actor*)ActorPool_GetByHandle(GetActorPool(), this_->entries[idx].m00);
        if (obj != 0) {
            v.x = obj->field_0C.x;
            v.y = obj->field_0C.y;
            v.z = obj->field_0C.z;
        }
        s32 id = findActorNear(this_, &v);
        s32 kind = this_->entries[idx].m08;
        if (kind >= 0 && kind < 4) {
            if (isPlayerInActorArea(this_, kind) && (u8)this_->v17(this_->field_04, (f32*)&v)) {
                Actor* a = getActor(id);
                if (a != 0) {
                    JGeometry::TVec2f dir(GetPlayerPosition(kind)[0] - v.x, GetPlayerPosition(kind)[1] - v.y);
                    dir.normalize();
                    dir.scale(2.0f);
                    vel.set(dir.x, dir.y, a->field_3C.z);
                    *(JGeometry::TVec3f*)&a->field_3C = vel;
                }
            }
        }
    }
    if (allSet) {
        detach__5ActorFv(this_);
    }
}

// ---- small members ----
class Obj_80207548 : public ItemBase {
public:
    virtual void v39();
    virtual void v40();
};

extern "C" {
void fn_80207A60(void* this_) {
    char* p = (char*)this_;
    if (*(u8*)(p + 0x2aa) != 0) {
        (*(u8*)(p + 0x2aa))--;
        if (*(u8*)(p + 0x2aa) == 0 && *(u8*)(p + 0x2a8) == 0) {
            ((Obj_80207548*)this_)->v39();
        }
    }
}

void fn_80207AB8(void) {}

void fn_80207ABC(void) {}

Entry_80207548* fn_80207B2C(Entry_80207548* e) {
    e->m00 = -1;
    e->m04 = 0;
    e->m08 = -1;
    e->m0C = 0;
    e->m10[0] = 0.0f;
    e->m10[1] = 0.0f;
    e->m10[2] = 0.0f;
    e->m1C = 0;
    e->m20 = 0;
    return e;
}
}

extern "C" void __construct_array(void* ptr, void* ctor, void* dtor, u32 size, u32 n);
extern "C" void* fn_801D0F40(void* this_);

extern "C" void* fn_80207AC0(char* p) {
    fn_801D0F40(p);
    *(void**)p = lbl_804A5B28;
    *(u8*)(p + 0x2a8) = 0;
    *(u8*)(p + 0x2a9) = 0;
    *(u8*)(p + 0x2aa) = 0;
    *(u32*)(p + 0x2ac) = 0;
    __construct_array(p + 0x2b0, (void*)fn_80207B2C, 0, 0x24, 4);
    return p;
}

extern "C" s32 fn_80138A30(void* mgr);
extern "C" s32 fn_801CD664(s32 n);
extern char* lbl_8053AAF8;
extern const u8 lbl_8053F8C8[4];

extern "C" void fn_80207830(char* p, u16 idx, s32 a, s32 b, f32* pos, s32 c) {
    Layout_80207548* lo = (Layout_80207548*)(p + idx * 0x24);
    if (lo->entries[0].m04 != 0) {
        return;
    }
    f32 z, y, x;
    lo->entries[0].m04 = 1;
    lo->entries[0].m08 = a;
    x = pos[0];
    y = pos[1];
    lo->entries[0].m0C = b;
    z = pos[2];
    lo->entries[0].m10[0] = x;
    lo->entries[0].m10[1] = y;
    lo->entries[0].m10[2] = z;
    lo->entries[0].m1C = c;
    Layout_80207548* o = (Layout_80207548*)p;
    bool noneSet;
    bool allSet;
    s32 i, j, remaining, n;
    s32 pool[4];
    allSet = true;
    noneSet = true;
    for (i = 0; i < 4; i++) {
        if (i != idx) {
            if (o->entries[i].m04 != 0) {
                noneSet = false;
            } else {
                allSet = false;
            }
        }
    }
    if (noneSet) {
        *(u8*)(p + 0x2aa) = lbl_8053F8C8[fn_80138A30(lbl_8053AAF8) - 1];
    } else if (allSet && *(u8*)(p + 0x2aa) != 0) {
        *(u8*)(p + 0x2a8) = n = 1;
        switch (fn_80138A30(lbl_8053AAF8)) {
        case 3:
            n = 2;
            break;
        case 4:
            n = 3;
            break;
        }
        pool[0] = 0;
        pool[1] = 1;
        pool[2] = 2;
        pool[3] = 3;
        remaining = 4;
        for (i = 0; i < n; i++) {
            s32 v = pool[fn_801CD664(remaining)];
            *(u8*)(p + 0x2a9) |= 1 << v;
            s32* q = pool;
            bool found = false;
            if (remaining > 0) {
                for (j = 0; j < remaining; j++, q++) {
                    if (!found) {
                        if (v == *q) {
                            found = true;
                        }
                    } else {
                        q[-1] = *q;
                    }
                }
                if (found) {
                    remaining--;
                }
            }
        }
        ((Obj_80207548*)p)->v40();
    }
}

#include "JSystem/JAudio/JASFakeMatchFSA.h"
