#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JGeometry/Box.h"
#include "JSystem/JKernel/JKRHeap.h"
#include "Game/SinitPoolChain.h"

struct FsaVObjX {
    virtual void v0(void);
    virtual void v1(void);
    virtual void v2(void);
    virtual void v3(void);
    virtual void v4(void);
    virtual void v5(void);
    virtual void v6(void);
    virtual void v7(void);
    virtual void v8(void);
    virtual void v9(void);
    virtual void v10(void);
    virtual u8 v11(void);
};


extern "C" void __dt__5ActorFv(void* p, int f);
extern void* lbl_804A5B28[];
extern void* lbl_804A4808[];
extern void* lbl_8049CC34[];
extern void* lbl_804A5C88[];
extern "C" void* GetActorPool();
extern "C" void* ActorPool_GetByHandle(void*, s32);
extern "C" void fn_8020B434(void*);
extern "C" void fn_8020B3E4(void*, s32, s32, void*, s32);
extern "C" void* fn_80207AC0(void*);
extern const f32 lbl_8053F918;
extern f32 lbl_8053F91C;
extern f32 lbl_8053F920;
extern "C" void fn_80209640(void* this_, f32* out);
void operator delete(void* p);
extern "C" void* fn_80208E5C(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        char* p = (char*)this_;
        *(void**)p = lbl_804A5C88;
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
            operator delete(this_);
        }
    }
    return this_;
}

extern "C" void fn_80208EFC(char* this_) {
    switch (*(s32*)(this_ + 0x248)) {
    case 0:
    case 2:
    case 3: {
        f32 zero = lbl_8053F918;
        *(f32*)(this_ + 0x3c) = zero;
        *(f32*)(this_ + 0x40) = zero;
        *(f32*)(this_ + 0x44) = zero;
        break;
    }
    case 1: {
        f32 pos[2];
        if (*(s32*)(this_ + 0x344) == 0) {
            fn_80209640(this_ + 0x34c, pos);
            f32 y = pos[1];
            f32 x = pos[0];
            *(f32*)(this_ + 0x3c) = x;
            *(f32*)(this_ + 0x40) = y;
            *(f32*)(this_ + 0x44) = lbl_8053F918;
        } else if (*(s32*)(this_ + 0x340) == 0) {
            *(f32*)(this_ + 0x3c) = lbl_8053F91C;
            *(f32*)(this_ + 0x40) = lbl_8053F918;
            *(f32*)(this_ + 0x44) = lbl_8053F918;
        } else {
            *(f32*)(this_ + 0x3c) = lbl_8053F920;
            *(f32*)(this_ + 0x40) = lbl_8053F918;
            *(f32*)(this_ + 0x44) = lbl_8053F918;
        }
        s32 i = 0;
        char* e = this_;
        do {
            char* actor = (char*)ActorPool_GetByHandle(GetActorPool(), *(s32*)(e + 0x2b0));
            if (actor != 0) {
                *(JGeometry::TVec3<f32>*)(actor + 0x3c) = *(JGeometry::TVec3<f32>*)(this_ + 0x3c);
            }
            i++;
            e += 0x24;
        } while (i < 4);
        break;
    }
    }
}

extern f32 lbl_8053F924;
extern "C" void fn_80207A60(void* this_);
extern "C" void* GetAreaManager();
extern "C" void fn_8020B500(void* p);
extern "C" void* GetActorPool();
extern "C" void* ActorPool_GetByHandle(void*, s32);
extern "C" void fn_80209014(char* this_) {
    s32 i;
    char* p;
    fn_80207A60(this_);
    switch (*(s32*)(this_ + 0x248)) {
    case 0:
        if ((*(s32*)(this_ + 0x348) == 0 && *(s32*)(this_ + 0x24c) >= *(s32*)(this_ + 0x250)) ||
            ((FsaVObjX*)this_)->v11()) {
            i = 0;
            p = this_;
            while (i < 4) {
                void* a = ActorPool_GetByHandle(GetActorPool(), *(s32*)(p + 0x2b0));
                if (a != 0) {
                    fn_8020B500(a);
                }
                i++;
                p += 0x24;
            }
            *(s32*)(this_ + 0x24c) = 0;
            *(s32*)(this_ + 0x248) = 1;
        }
        break;
    case 1: {
        i = *(s32*)(this_ + 0x4);
        p = (char*)GetAreaManager();
        f32* pf;
        if (i < 8) {
            pf = (f32*)(p + 0xcc);
        } else {
            pf = (f32*)(p + 0xdc);
        }
        if (*(f32*)(this_ + 0xc) < *pf - lbl_8053F924 || *(f32*)(this_ + 0xc) > lbl_8053F924 + pf[2]) {
            s32 zero = 0;
            *(u8*)(this_ + 0x11c) = zero;
            for (i = zero; i < 4; i++) {
                void* a = ActorPool_GetByHandle(GetActorPool(), *(s32*)(this_ + 0x2b0));
                if (a != 0) {
                    *(u8*)((char*)a + 0x11c) = zero;
                }
                this_ += 0x24;
            }
        }
        break;
    }
    case 2:
        break;
    }
}

extern "C" void fn_80209164(char* this_) {
    if (*(s32*)(this_ + 0x248) != 3) {
        *(s32*)(this_ + 0x24c) = 0;
        *(s32*)(this_ + 0x248) = 3;
    }
    for (s32 i = 0; i < 4; i++) {
        char* ptr = this_ + i * 0x24;
        void* a = ActorPool_GetByHandle(GetActorPool(), *(s32*)(ptr + 0x2b0));
        if (a != 0) {
            fn_8020B3E4(a, *(s32*)(ptr + 0x2b8), *(s32*)(ptr + 0x2bc), ptr + 0x2c0, *(s32*)(ptr + 0x2cc));
        }
    }
}

extern "C" void fn_802091EC(char* this_) {
    if (*(s32*)(this_ + 0x248) != 2) {
        *(s32*)(this_ + 0x24c) = 0;
        *(s32*)(this_ + 0x248) = 2;
    }
    for (s32 i = 0; i < 4; i++) {
        void* a = ActorPool_GetByHandle(GetActorPool(), *(s32*)(this_ + 0x2b0 + i * 0x24));
        if (a != 0) {
            fn_8020B434(a);
        }
    }
}

extern "C" void fn_80209264(char* this_) {
    *(f32*)(this_ + 0xc) = *(f32*)(this_ + 0x24);
    *(f32*)(this_ + 0x10) = *(f32*)(this_ + 0x28);
    *(f32*)(this_ + 0x14) = *(f32*)(this_ + 0x2c);
}

extern "C" void ItemBase_Init(void* this_);
extern "C" s32 RandomInt(s32 n);
extern "C" s32 Actor_CreateByID(void* mgr, u32 name, u32 id, void* pos, u32 arg5, s32 arg6, s32 arg7);
extern f32 lbl_8053F928;
extern f32 lbl_8053F92C;
extern f32 lbl_8053F930;
extern f32 lbl_8053F934;
extern f32 lbl_8053F938;
extern f32 lbl_8053F93C;
extern f32 lbl_8053F940;
extern f32 lbl_8053F944;
// Path at +0x34c the group follows: enters from the left (0) or right (1) edge of the view
static inline void initPath(char* path, s32 direction) {
    char* g = (char*)GetAreaManager();
    JGeometry::TVec2f center;
    center.set(0.5f * (*(f32*)(g + 0xcc) + *(f32*)(g + 0xd4)), 0.5f * (*(f32*)(g + 0xd0) + *(f32*)(g + 0xd8)));
    *(s32*)path = 0;
    switch (direction) {
    case 0:
        *(f32*)(path + 0x4) = *(f32*)(g + 0xcc) - lbl_8053F934;
        break;
    case 1:
        *(f32*)(path + 0x4) = lbl_8053F934 + *(f32*)(g + 0xd4);
        break;
    }
    *(f32*)(path + 0x8) = center.y - lbl_8053F938;
    *(s32*)(path + 0xc) = direction;
    *(s16*)(path + 0x10) = -0x8000;
    *(s16*)(path + 0x12) = 0x64;
    if (direction == 0) {
        *(s16*)(path + 0x12) = -*(s16*)(path + 0x12);
    }
    *(f32*)(path + 0x14) = center.x - 100.0f;
    *(f32*)(path + 0x18) = center.y;
    *(f32*)(path + 0x1c) = center.x + 100.0f;
    *(f32*)(path + 0x20) = center.y;
}
#pragma opt_lifetimes off
// Sets up BRMN, a group of four birds (FOBR) that fly in a row across the view along a GroupPath.
// Spawn parameter: bits 0-1 row axis (0 horizontal, 1 vertical), bits 4-5 side it enters from
// (0 left, 1 right), bit 8 keep the spawn height, bits 27-31 a flag read by the update.
extern "C" void Brmn_Init(char* this_) {
    s32 i;
    char* bird;
    ItemBase_Init(this_);
    *(s32*)(this_ + 0x2ac) = *(u32*)(this_ + 0x90) & 3;
    if (*(s32*)(this_ + 0x2ac) >= 2 || *(s32*)(this_ + 0x2ac) < 0) {
        *(s32*)(this_ + 0x2ac) = RandomInt(2);
    }
    *(s32*)(this_ + 0x340) = (*(u32*)(this_ + 0x90) >> 4) & 3;
    if (*(s32*)(this_ + 0x340) >= 2 || *(s32*)(this_ + 0x340) < 0) {
        *(s32*)(this_ + 0x340) = RandomInt(2);
    }
    f32 lo = 1.0f;
    f32 hi = -1.0f;
    *(s32*)(this_ + 0x344) = (*(u32*)(this_ + 0x90) >> 8) & 1;
    *(s32*)(this_ + 0x348) = *(u32*)(this_ + 0x90) >> 27;
    // empty hit boxes
    ((JGeometry::TBox2f*)(this_ + 0x60))->set(lo, lo, hi, hi);
    *(f32*)(this_ + 0x70) = *(f32*)(this_ + 0x60);
    *(f32*)(this_ + 0x74) = *(f32*)(this_ + 0x64);
    *(f32*)(this_ + 0x78) = *(f32*)(this_ + 0x68);
    *(f32*)(this_ + 0x7c) = *(f32*)(this_ + 0x6c);
    *(f32*)(this_ + 0x80) = lo;
    *(f32*)(this_ + 0x84) = lo;
    *(f32*)(this_ + 0x88) = hi;
    *(f32*)(this_ + 0x8c) = hi;
    *(s32*)(this_ + 0xb0) = 0;
    *(s32*)(this_ + 0x98) = 2;
    *(u32*)(this_ + 0x230) |= 0x380;
    *(s32*)(this_ + 0x108) = 1000;
    *(s32*)(this_ + 0x244) = *(s32*)(this_ + 0x108);
    *(u8*)(this_ + 0x194) = 1;
    *(s32*)(this_ + 0x248) = 0;                        // state: waiting
    *(s32*)(this_ + 0x24c) = 0;                        // state timer
    *(s32*)(this_ + 0x250) = RandomInt(0x4b1) + 0x258; // wait 600..1800 frames
    *(f32*)(this_ + 0x254) = lbl_8053F918;
    *(f32*)(this_ + 0x258) = lbl_8053F918;

    i = *(s32*)(this_ + 0x340) ? 1 : 0;
    initPath(this_ + 0x34c, i);

    JGeometry::TVec3f pos;
    JGeometry::TVec2f start;
    if (new (&start) JGeometry::TVec2f) start.set(*(JGeometry::TVec2f*)(this_ + 0x350));
    *(f32*)(this_ + 0x24) = start.x;
    if (*(s32*)(this_ + 0x344) == 0) {
        *(f32*)(this_ + 0x28) = start.y;
    }
    const f32 spacing = 24.0f;
    *(f32*)(this_ + 0x2c) = spacing;
    pos = *(JGeometry::TVec3f*)(this_ + 0x24);
    f32 dx;
    f32 dy;
    dx = lbl_8053F918;
    dy = dx;
    switch (*(s32*)(this_ + 0x2ac)) {
    case 0:
        pos.x -= spacing;
        dx = lbl_8053F944;
        break;
    case 1:
        pos.y -= spacing;
        dy = lbl_8053F944;
        break;
    }

    // spawn the four birds in a row, each told its place in it
    bird = this_;
    for (i = 0; i < 4; i++) {
        *(s32*)(bird + 0x2b0) = Actor_CreateByID(GetActorPool(), 'FOBR', *(u32*)(this_ + 4), &pos, *(u32*)(this_ + 0x198), -1, -1);
        void* actor = ActorPool_GetByHandle(GetActorPool(), *(s32*)(bird + 0x2b0));
        if (actor != 0) {
            *(s16*)((char*)actor + 0x94) = i;
        }
        pos.x += dx;
        pos.y += dy;
        bird += 0x24;
    }
}
extern "C" void* fn_802095C4(char* this_) {
    fn_80207AC0(this_);
    *(void**)this_ = lbl_804A5C88;
    *(s32*)(this_ + 0x340) = 0;
    *(s32*)(this_ + 0x344) = 0;
    *(s32*)(this_ + 0x348) = 0;
    *(s32*)(this_ + 0x34c) = 0;
    *(f32*)(this_ + 0x350) = lbl_8053F918;
    *(f32*)(this_ + 0x354) = lbl_8053F918;
    *(s32*)(this_ + 0x358) = 0;
    *(s16*)(this_ + 0x35c) = -0x8000;
    *(s16*)(this_ + 0x35e) = 0;
    *(f32*)(this_ + 0x360) = lbl_8053F918;
    *(f32*)(this_ + 0x364) = lbl_8053F918;
    *(f32*)(this_ + 0x368) = lbl_8053F918;
    *(f32*)(this_ + 0x36c) = lbl_8053F918;
    return this_;
}

#include "Game/BirdGroupPath.h"
// Moves a bird group one frame along its path, and stores how far it moved in `movement` (which may be null).
// The group crosses the view, turns around the far circle, comes back, turns around the near one and leaves.
extern "C" void fn_80209640(void* this_, f32* movement) {
    GroupPath* path = (GroupPath*)this_;
    JGeometry::TVec2<f32> oldPos = path->mPos;
    switch (path->mState) {
    case GROUP_PATH_ENTER:
        if (path->slide(path->mDirection == GROUP_PATH_FROM_LEFT)) {
            path->mState = GROUP_PATH_FAR_TURN;
        }
        break;
    case GROUP_PATH_FAR_TURN:
        if (path->turn(path->mDirection == GROUP_PATH_FROM_LEFT)) {
            path->mState = GROUP_PATH_RETURN;
        }
        break;
    case GROUP_PATH_RETURN:
        if (path->slide(path->mDirection != GROUP_PATH_FROM_LEFT)) {
            path->mState = GROUP_PATH_NEAR_TURN;
        }
        break;
    case GROUP_PATH_NEAR_TURN:
        if (path->turn(path->mDirection != GROUP_PATH_FROM_LEFT)) {
            path->mState = GROUP_PATH_LEAVE;
        }
        break;
    case GROUP_PATH_LEAVE:
        if (path->mDirection == GROUP_PATH_FROM_LEFT) {
            path->mPos.x += 1.2f;
        } else {
            path->mPos.x -= 1.2f;
        }
        break;
    }
    if (movement != 0) {
        movement[0] = path->mPos.x;
        movement[1] = path->mPos.y;
        movement[0] -= oldPos.x;
        movement[1] -= oldPos.y;
    }
}


