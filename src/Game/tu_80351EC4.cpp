#include "types.h"
#include "JSystem/JAudio/JASFakeMatchFSA.h"
#include "JSystem/JGeometry.h"
#define GAME_ACTOR_USE_SDK_VEC
#include "Game/Actor.h"

extern void* lbl_804ACB40[];

extern "C" void __dt__5ActorFv(void* this_, int flag);
extern "C" void __dl__FPv(void* p);
extern "C" f32 lbl_80542684;
extern "C" f32 lbl_80542688;

extern "C" void* fn_80351EC4(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        *(void**)this_ = lbl_804ACB40;
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

extern "C" void fn_80351F24(void) {}

extern u8* lbl_8053AB10;
extern u8* lbl_8053AD78;
extern "C" void* GetActorPool(void);
extern "C" s32 fn_801F78F4(void* pool, u32 type, s32 afterId);
extern "C" void* ActorPool_GetByHandle(void* reg, s32 id);
extern "C" char* fn_802D6A9C(void);
extern "C" bool fn_802D800C(char* p, s32 bit);
extern "C" void fn_8030C058(void* a, void* b);
extern "C" void* fn_80204638(void);
extern f32 lbl_80542680;

static inline bool inArea(char* a, char* p) {
    f32 x = *(f32*)(a + 0xc);
    f32 y;
    bool in = false;
    if (x >= *(f32*)(p + 0x240) && (y = *(f32*)(a + 0x10)) >= *(f32*)(p + 0x244) &&
        x < *(f32*)(p + 0x248) && y < *(f32*)(p + 0x24c)) {
        in = true;
    }
    return in;
}
extern "C" void fn_80351F28(char* p) {
    s32 id;
    char* actor;
    u8 done_;
    s32 bit;

    *(s32*)(p + 0x238) = 0;
    id = -1;
    do {
        do {
            id = fn_801F78F4(GetActorPool(), 0x545a4f4b, id);
            if (id < 0) {
                goto done;
            }
            actor = (char*)ActorPool_GetByHandle(GetActorPool(), id);
        } while (actor == NULL);
        if (*(s32*)(p + 4) == *(s32*)(actor + 4) &&
            (*(f32*)(actor + 0x14) < lbl_80542680 || *(s32*)(actor + 0xd8) > 0) && *(u8*)(actor + 0xc4) == 0 &&
            inArea(actor, p) == true && !fn_802D800C(fn_802D6A9C(), *(s32*)(p + 0x23c)))
        {
            *(s16*)(actor + 0x94) = 1;
            *(s32*)(p + 0x238) = *(s32*)(p + 0x238) + 1;
            continue;
        }
        *(s16*)(actor + 0x94) = 0;
    } while (true);

done:
    *(s32*)(lbl_8053AD78 + 0x10c) = *(s32*)(p + 0x234) - *(s32*)(p + 0x238);
    if (*(s32*)(p + 0x238) > 0) {
        fn_8030C058(*(void**)(lbl_8053AB10 + 0x24), p + 0x240);
    }
    done_ = *(s32*)(p + 0x238) >= *(s32*)(p + 0x234);
    if (done_ == 1 && !(u8)((Actor*)p)->v11()) {
        ((Actor*)p)->v10(0xff, 1);
        u8* flag = (u8*)fn_80204638();
        *flag = 1;
    }
    bit = *(s32*)(p + 0x23c);
    if (bit > 0 && fn_802D800C(fn_802D6A9C(), bit) == true) {
        if ((u8)((Actor*)p)->v11() == 1) {
            ((Actor*)p)->v10(0xff, 0);
        }
    }
}

static inline f32 snapToTile(f32 pos) {
    return 16.0f * (f32)((s32)pos / 16);
}

#pragma opt_propagation off
extern "C" void fn_80352160(void* this_) {
    u8* p = (u8*)this_;
    f32 x;
    f32 y;
    f32 zero;
    f32 scale;
    *(u32*)(p + 0x234) = *(u32*)(p + 0x90) & 0xff;
    *(u32*)(p + 0x23c) = (*(u32*)(p + 0x90) >> 22) & 31;
    *(u32*)(p + 0x238) = 0;
    scale = 16.0f;
    *(f32*)(p + 0xc) = scale * (f32)((s32)*(f32*)(p + 0xc) / 16);
    *(f32*)(p + 0x10) = scale * (f32)((s32)*(f32*)(p + 0x10) / 16);
    u32 w = *(u32*)(p + 0x90);
    y = (f32)((w >> 13) & 0x1f8);
    x = (f32)((w >> 5) & 0x1f8);
    zero = 0.0f;
    JGeometry::TBox2f* box = (JGeometry::TBox2f*)(p + 0x60);
    box->i.x = zero;
    box->i.y = zero;
    box->f.x = x;
    box->f.y = y;
    *(JGeometry::TBox2f*)(p + 0x240) = *box;
    ((JGeometry::TBox2f*)(p + 0x240))->addPos(*(JGeometry::TVec2<f32>*)(p + 0xc));
}
#pragma opt_propagation reset


