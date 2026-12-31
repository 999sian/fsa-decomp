#define GAME_ACTOR_USE_SDK_VEC
#include "Game/Actor.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JAudio/JASFakeMatchFSA.h"


extern "C" {
void* fn_80379870(void*, s16);
void fn_80379A90(Actor*);
void fn_80379BD8(Actor*);
void v02__5ActorFv();
void v04__5ActorFv();
void v05__5ActorFv();
void v06__5ActorFv();
void v07__5ActorFv();
void v08__5ActorFv();
void v09__5ActorFv();
void v10__5ActorFUlUl();
void v11__5ActorFv();
void v12__5ActorFv();
void v13__5ActorFv();
void v14__5ActorFv();
void v15__5ActorFv();
void v16__5ActorFv();
void v17__5ActorFiPf();
void v18__5ActorFiPf();
}

void* lbl_804AE948[] = {
    0,
    0,
    (void*)fn_80379870,
    (void*)fn_80379BD8,
    (void*)v02__5ActorFv,
    (void*)fn_80379A90,
    (void*)v04__5ActorFv,
    (void*)v05__5ActorFv,
    (void*)v06__5ActorFv,
    (void*)v07__5ActorFv,
    (void*)v08__5ActorFv,
    (void*)v09__5ActorFv,
    (void*)v10__5ActorFUlUl,
    (void*)v11__5ActorFv,
    (void*)v12__5ActorFv,
    (void*)v13__5ActorFv,
    (void*)v14__5ActorFv,
    (void*)v15__5ActorFv,
    (void*)v16__5ActorFv,
    (void*)v17__5ActorFiPf,
    (void*)v18__5ActorFiPf,
};
extern "C" void* GetActorPool(void);
extern "C" void __dt__5ActorFv(void* this_, int flag);
extern "C" void __dl__FPv(void* p);
extern "C" void* fn_80379870(void* this_, s16 freeFlag) {
    if (this_ != NULL) {
        *(void**)this_ = lbl_804AE948;
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

extern "C" u8 fn_803798D0(void* this_) {
    struct L {
        static inline bool overlap(u8* o, f32 x0, f32 y0, f32 x1, f32 y1) {
            f32 ox1;
            f32 oy0;
            f32 ox0;
            f32 oy1;
            f32 opy;
            f32 opx;
            ox0 = *(f32*)(o + 0x60);
            oy0 = *(f32*)(o + 0x64);
            ox1 = *(f32*)(o + 0x68);
            oy1 = *(f32*)(o + 0x6c);
            opx = *(f32*)(o + 0xc);
            opy = *(f32*)(o + 0x10);
            ox0 += opx;
            oy0 += opy;
            ox1 += opx;
            oy1 += opy;
            if (ox0 <= x0) ox0 = x0;
            if (oy0 <= y0) oy0 = y0;
            if (ox1 >= x1) ox1 = x1;
            if (oy1 >= y1) oy1 = y1;
            bool hit = false;
            if (ox1 >= ox0 && oy1 >= oy0) {
                hit = true;
            }
            return hit;
        }
    };
    u8* self = (u8*)this_;
    f32 x0 = *(f32*)(self + 0x60);
    f32 y0 = *(f32*)(self + 0x64);
    f32 x1 = *(f32*)(self + 0x68);
    f32 y1 = *(f32*)(self + 0x6c);
    f32 px = *(f32*)(self + 0xc);
    f32 py = *(f32*)(self + 0x10);
    x0 += px;
    y0 += py;
    x1 += px;
    y1 += py;
    long count = *(s32*)((u8*)GetActorPool() + 0x1008);
    unsigned off;
    s32 i;
    i = 0;
    off = 0;
    for (; i < count; off += 4, i++) {
        if (i == *(s32*)(self + 0x198)) {
            continue;
        }
        u8* other = *(u8**)((u8*)GetActorPool() + off + 8);
        bool ok;
        if (other == NULL) {
            ok = false;
        } else {
            u32 id = *(u32*)(other + 0x1a0);
            if ((id == 0x484F5553 || id == 0x4D525441) && L::overlap(other, x0, y0, x1, y1)) {
                ok = true;
            } else {
                ok = false;
            }
        }
        if (ok) {
            return 1;
        }
    }
    return 0;
}

extern "C" u8 Actor_ResolveTerrainCollision(void* this_, s32 a, s32 b);
extern "C" void Players_RegisterArea(f32* rect, s32 a, void* b);

struct Quad {
    f32 v[4];

    void set(const Quad& other) {
        v[0] = other.v[0];
        v[1] = other.v[1];
        v[2] = other.v[2];
        v[3] = other.v[3];
    }
};

extern "C" const Quad lbl_804752C0[4] = {
    {-7.5f, -23.5f, 7.5f, 7.5f},
    {-7.5f, -7.5f, 7.5f, 23.5f},
    {-7.5f, -7.5f, 23.5f, 7.5f},
    {-23.5f, -7.5f, 7.5f, 7.5f},
};
extern "C" const Quad lbl_80475300[4] = {
    {-15.5f, -7.5f, 15.5f, 7.5f},
    {-15.5f, -7.5f, 15.5f, 7.5f},
    {-7.5f, -15.5f, 7.5f, 15.5f},
    {-7.5f, -15.5f, 7.5f, 15.5f},
};
extern "C" const Quad lbl_80475340[8] = {
    {-7.5f, -19.5f, 7.5f, 7.5f},
    {-7.5f, -7.5f, 7.5f, 19.5f},
    {-7.5f, -7.5f, 19.5f, 7.5f},
    {-19.5f, -7.5f, 7.5f, 7.5f},
    {-15.5f, -12.5f, 15.5f, -3.5f},
    {-15.5f, 3.5f, 15.5f, 12.5f},
    {-12.5f, -15.5f, 3.5f, 15.5f},
    {3.5f, -15.5f, 12.5f, 15.5f},
};

#pragma opt_propagation off
extern "C" void fn_80379A90(Actor* this_) {
    u8 ok;
    Quad rect;
    if (*(s32*)((u8*)this_ + 0x234) == 0 || (u8)this_->v11()) {
        switch (*(s32*)((u8*)this_ + 0x230)) {
        case 0:
            if (!fn_803798D0(this_)) {
                return;
            }
            break;
        case 1: {
            Vec saved;
            JGeometry::setTVec3f((f32*)&this_->field_0C, (f32*)&saved);
            ok = 0;
            if (Actor_ResolveTerrainCollision(this_, 0, 0)) {
                ok = 1;
            }
            JGeometry::setTVec3f((f32*)&saved, (f32*)&this_->field_0C);
            if (!ok) {
                return;
            }
            break;
        }
        }
        u8 idx = (this_->field_90 & 3) + *(s32*)((u8*)this_ + 0x230) * 4;
        const Quad* table = lbl_80475340;
        rect.set(table[idx]);
        const Vec& pos = this_->field_0C;
        rect.v[0] += pos.x;
        rect.v[1] += pos.y;
        rect.v[2] += pos.x;
        rect.v[3] += pos.y;
        Players_RegisterArea(rect.v, *(s32*)((u8*)this_ + 0x4), *(void**)((u8*)this_ + 0x198));
    }
}
#pragma opt_propagation reset

extern "C" void fn_80379BD8(Actor* this_) {
    u8* self = (u8*)this_;
    u32 w = *(u32*)(self + 0x90);
    u32 idx = w & 3;
    u8* base;
    u32 off;
    f32 v0;
    f32 v1;
    f32 v2;
    f32 v3;
    *(s32*)(self + 0x230) = (w >> 22) & 0x1f;
    switch (*(s32*)(self + 0x230)) {
    case 0:
        base = (u8*)lbl_804752C0;
        off = (idx << 4) & 0xff0;
        v0 = *(f32*)(base + off);
        base += off;
        v1 = *(f32*)(base + 4);
        v2 = *(f32*)(base + 8);
        v3 = *(f32*)(base + 12);
        *(f32*)(self + 0x60) = v0;
        *(f32*)(self + 0x64) = v1;
        *(f32*)(self + 0x68) = v2;
        *(f32*)(self + 0x6c) = v3;
        break;
    case 1:
        base = (u8*)lbl_80475300;
        off = (idx << 4) & 0xff0;
        v0 = *(f32*)(base + off);
        base += off;
        v1 = *(f32*)(base + 4);
        v2 = *(f32*)(base + 8);
        v3 = *(f32*)(base + 12);
        *(f32*)(self + 0x60) = v0;
        *(f32*)(self + 0x64) = v1;
        *(f32*)(self + 0x68) = v2;
        *(f32*)(self + 0x6c) = v3;
        break;
    }
    *(f32*)(self + 0x3c) = 0.0f;
    *(f32*)(self + 0x40) = 0.0f;
    *(f32*)(self + 0x44) = 0.0f;
    *(f32*)(self + 0x80) = *(f32*)(self + 0x60);
    *(f32*)(self + 0x84) = *(f32*)(self + 0x64);
    *(f32*)(self + 0x88) = *(f32*)(self + 0x68);
    *(f32*)(self + 0x8c) = *(f32*)(self + 0x6c);
    *(u32*)(self + 0x234) = *(u32*)(self + 0x90) >> 27;
    if (*(s32*)(self + 0x230) == 1) {
        *(f32*)(self + 0xc) = (f32)(((s32)*(f32*)(self + 0xc) / 16) * 16 + 8);
        *(f32*)(self + 0x10) = (f32)(((s32)*(f32*)(self + 0x10) / 16) * 16 + 8);
        if (idx < 2) {
            *(f32*)(self + 0xc) += 8.0f;
        } else {
            *(f32*)(self + 0x10) += 8.0f;
        }
    }
}



