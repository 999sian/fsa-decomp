#include "types.h"
#include "JSystem/JGeometry/Box.h"
#define GAME_ACTOR_USE_SDK_VEC
#include "Game/Actor.h"
#include "JSystem/JAudio/JASFakeMatchFSA.h"

extern "C" void __dt__5ActorFv(void* self, s32 del);
extern "C" void __dl__FPv(void* p);
extern char lbl_804AD278[];
extern "C" void* fn_801F856C(void);
extern "C" void fn_801F31C4(const Actor* a, f32* out);
extern "C" void fn_801F0D20(Actor* a, u32 p);
extern f32 lbl_80542854;
extern f32 lbl_80542858;
extern f32 lbl_8054285C;
extern f32 lbl_80542860;

static inline void setRect(f32* r, f32 a, f32 b)
{
    r[0] = a;
    r[1] = a;
    r[2] = b;
    r[3] = b;
}

static inline void setBounds(char* self, f32 a, f32 b)
{
    setRect((f32*)(self + 0x80), a, b);
    setRect((f32*)(self + 0x60), a, b);
}

extern "C" void* fn_80357DE8(void* self, s16 del)
{
    if (self != NULL) {
        *(char**)self = lbl_804AD278;
        __dt__5ActorFv(self, 0);
        if (del > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

extern "C" void fn_80357E48(void)
{
}

// The actor pool fn_801F856C() returns.
struct LogActorPool {
    u8 pad0[0x8];
    Actor* mActors[0x400];
    s32 mCount;
};

static inline LogActorPool* getActorPool() { return (LogActorPool*)fn_801F856C(); }

static inline bool actorsOverlap(const Actor* a, const Actor* b)
{
    JGeometry::TBox2<f32> other;
    JGeometry::TBox2<f32> box;
    fn_801F31C4(a, (f32*)&box);
    fn_801F31C4(b, (f32*)&other);
    JGeometry::TBox2<f32> overlap(box);
    return overlap.intersect(other);
}

static inline bool boxesOverlap(const JGeometry::TBox2<f32>& a, const JGeometry::TBox2<f32>& b)
{
    JGeometry::TBox2<f32> overlap(a);
    return overlap.intersect(b);
}

struct LogActor : Actor {
};

extern "C" void fn_80357E4C(Actor* self)
{
    s32 hit = -1;
    switch (*(s32*)((u8*)self + 0x234)) {
    case 0:
    case 1: {
        s32 count = getActorPool()->mCount;
        for (s32 i = 0; i < count; i++) {
            Actor* actor = getActorPool()->mActors[i];
            if (actor != NULL && actor->field_1A0 == 'MRTA') {
                Actor* log = actor;
                if (log != NULL && actorsOverlap(self, log) && log->field_0C.z <= 0.0f) {
                    hit = *(s32*)((u8*)log + 0x198);
                    break;
                }
            }
        }
        if (hit < 0) {
            fn_801F0D20(self, 3);
            self->detach();
        }
        break;
    }
    case 2:
    case 3: {
        JGeometry::TVec3<f32> saved = *(JGeometry::TVec3<f32>*)&self->field_0C;
        switch (*(s32*)((u8*)self + 0x234)) {
        case 2:
            self->field_0C.x -= 40.0f;
            break;
        case 3:
            self->field_0C.y -= 40.0f;
            break;
        }
        for (s32 pass = 0; pass < 2; pass++) {
            s32 count = getActorPool()->mCount;
            hit = -1;
            for (s32 i = 0; i < count; i++) {
                Actor* actor = getActorPool()->mActors[i];
                if (actor != NULL && actor->field_1A0 == 'MRTA') {
                    Actor* log = actor;
                    if (log != NULL && actorsOverlap(self, log) && log->field_0C.z <= 0.0f) {
                        hit = *(s32*)((u8*)log + 0x198);
                        break;
                    }
                }
            }
            if (hit < 0) {
                fn_801F0D20(self, 3);
                self->detach();
                break;
            }
            switch (*(s32*)((u8*)self + 0x234)) {
            case 2:
                self->field_0C.x += 80.0f;
                break;
            case 3:
                self->field_0C.y += 80.0f;
                break;
            }
        }
        *(JGeometry::TVec3<f32>*)&self->field_0C = saved;
        break;
    }
    }
}

extern "C" void fn_803581AC(char* self)
{
    *(s32*)(self + 0x234) = *(u32*)(self + 0x90) & 0xf;
    switch (*(s32*)(self + 0x234)) {
    case 0:
    case 2:
    case 3: {
        f32 a = lbl_80542854;
        setBounds(self, a, lbl_80542858);
        break;
    }
    case 1: {
        f32 a = lbl_8054285C;
        setBounds(self, a, lbl_80542860);
        break;
    }
    }
    *(s32*)(self + 0x230) = 0;
}
