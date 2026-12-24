// TU 0x8021FDB8-0x802201D8.
#include "types.h"
#include "JSystem/JGeometry/Vec.h"

void operator delete(void* p);
extern "C" void __dt__5ActorFv(void* this_, int how);

typedef JGeometry::TVec3<f32> Vec3f;

extern "C" void* GetActorPool(void);
extern "C" u8* ActorPool_GetByHandle(void* mgr, s32 handle);
extern "C" bool fn_801E1D9C(void* this_);

// NonMatching: retail schedules "lwz r31, 0x2bc(r3)" before the r30 save.
#pragma opt_propagation off
extern "C" void fn_8021FDB8(const u8* self) {
    u8* this_ = (u8*)self;
    s32 handle = *(s32*)(self + 0x2bc);
    if (handle < 0) {
        return;
    }
    u8* child = ActorPool_GetByHandle(GetActorPool(), handle);
    if (child == NULL) {
        return;
    }
    f32 dz = 0.0f;
    switch (*(u32*)(this_ + 0x280)) {
    case 0:
    case 3:
    case 6:
        dz = 1.0f;
        break;
    case 2:
    case 5:
        dz = -1.0f;
        break;
    }
    Vec3f pos;
    f32 z = *(f32*)(this_ + 0x14) + dz;
    pos.y = *(f32*)(this_ + 0x10);
    pos.x = *(f32*)(this_ + 0xc);
    pos.z = z;
    switch ((s32)(*(u32*)(child + 0x90) & 0xff)) {
    case 0:
    case 1:
        pos.z -= 3.0f;
        if (!fn_801E1D9C(this_)) {
            switch (*(s32*)(this_ + 0x98)) {
            case 0:
                pos.x += 3.0f;
                break;
            case 1:
                pos.x -= 3.0f;
                break;
            }
        }
        break;
    case 2:
    case 3:
        pos.z -= 5.0f;
        if (!fn_801E1D9C(this_)) {
            switch (*(s32*)(this_ + 0x98)) {
            case 0:
                pos.x += 3.0f;
                break;
            case 1:
                pos.x -= 3.0f;
                break;
            }
        }
        break;
    case 4:
    case 5:
    case 6:
    case 7:
        pos.z -= 13.0f;
        if (!fn_801E1D9C(this_)) {
            switch (*(s32*)(this_ + 0x98)) {
            case 0:
                pos.x += 3.0f;
                break;
            case 1:
                pos.x -= 3.0f;
                break;
            }
        }
        break;
    }
    *(Vec3f*)(child + 0xc) = pos;
}
#pragma opt_propagation reset
#include "JSystem/JAudio/JASFakeMatchFSA.h"

static u8 lbl_804CE8CC[0x94];
