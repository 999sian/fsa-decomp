#include "types.h"
#include "JSystem/JGeometry/Box.h"
#define GAME_ACTOR_USE_SDK_VEC
#include "Game/Actor.h"
#include "JSystem/JAudio/JASFakeMatchFSA.h"

extern "C" void __dt__5ActorFv(void* self, s32 del);
extern "C" void __dl__FPv(void* p);
extern char lbl_804AD278[];
extern "C" void* GetActorPool(void);
extern "C" void Actor_GetHitBox(const Actor* a, f32* out);
extern "C" void Actor_PlayJingle(Actor* a, u32 p);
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

// The actor pool GetActorPool() returns.
struct LogActorPool {
    u8 pad0[0x8];
    Actor* mActors[0x400];
    s32 mCount;
};

static inline LogActorPool* getActorPool() { return (LogActorPool*)GetActorPool(); }

static inline bool boxesOverlap(const JGeometry::TBox2<f32>& a, const JGeometry::TBox2<f32>& b)
{
    JGeometry::TBox2<f32> overlap(a);
    return overlap.intersect(b);
}

struct LogActor : Actor {
};

/* Checks the actor still rests on a log ('MRTA' actor on the ground): kind 0/1 tests its own box,
   kind 2/3 tests both ends (40 units either side along x or y). With no log underneath, the actor
   gets event 3 and detaches. */
extern "C" void fn_80357E4C(Actor* self)
{
    s32 count;
    s32 offset;
    s32 logHandle = -1;
    switch (*(s32*)((u8*)self + 0x234)) {
    case 0:
    case 1: {
        s32 i;
        count = getActorPool()->mCount;
        for (i = 0, offset = 0; i < count; offset += 4, i++) {
            Actor* actor = *(Actor**)((u8*)getActorPool() + offset + 8);
            if (actor != NULL && actor->field_1A0 == 'MRTA') {
                LogActor* log = (LogActor*)actor;
                if (log != NULL) {
                    JGeometry::TBox2<f32> box;
                    JGeometry::TBox2<f32> logBox;
                    Actor_GetHitBox(self, (f32*)&box);
                    Actor_GetHitBox(log, (f32*)&logBox);
                    if (boxesOverlap(box, logBox) && log->field_0C.z <= 0.0f) {
                        logHandle = *(s32*)((u8*)log + 0x198);
                        break;
                    }
                }
            }
        }
        if (logHandle < 0) {
            Actor_PlayJingle(self, 3);
            self->detach();
        }
        break;
    }
    case 2:
    case 3: {
        JGeometry::TVec3<f32> savedPos = *(JGeometry::TVec3<f32>*)&self->field_0C;
        switch (*(s32*)((u8*)self + 0x234)) {
        case 2:
            self->field_0C.x -= 40.0f;
            break;
        case 3:
            self->field_0C.y -= 40.0f;
            break;
        }
        for (s32 end = 0; end < 2; end++) {
            s32 i;
            s32 found;
            s32 offset;
            s32 count;
            count = getActorPool()->mCount;
            found = -1;
            for (i = 0, offset = 0; i < count; offset += 4, i++) {
                Actor* actor = *(Actor**)((u8*)getActorPool() + offset + 8);
                if (actor != NULL && actor->field_1A0 == 'MRTA') {
                    LogActor* log = (LogActor*)actor;
                    if (log != NULL) {
                        JGeometry::TBox2<f32> box;
                        JGeometry::TBox2<f32> logBox;
                        Actor_GetHitBox(self, (f32*)&box);
                        Actor_GetHitBox(log, (f32*)&logBox);
                        if (boxesOverlap(box, logBox) && log->field_0C.z <= 0.0f) {
                            found = *(s32*)((u8*)log + 0x198);
                            break;
                        }
                    }
                }
            }
            if (found < 0) {
                Actor_PlayJingle(self, 3);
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
        *(JGeometry::TVec3<f32>*)&self->field_0C = savedPos;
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
