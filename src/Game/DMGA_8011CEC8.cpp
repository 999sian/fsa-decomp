#include "types.h"
#include "Game/SinitPoolChain.h"

extern "C" void fn_801CD950(f32* value, f32 target, f32 step);
extern "C" void* GetDemoState(void);
extern "C" void* fn_8011871C(void* a, s32 b, s32 c);
extern "C" void fn_8030C7C4(void* mgr, f32* pos, f32 f);
extern u8* lbl_8053AB10;
extern f32 lbl_8053C860;
extern f32 lbl_8053C864;
extern f32 lbl_8053C868;
extern f32 lbl_8053C86C;
extern f32 lbl_8053C870;
extern f32 lbl_8053C874;
extern f32 lbl_8053C878;
extern f32 lbl_8053C87C;
extern f32 lbl_8053C880;
extern f32 lbl_8053C884;
extern f64 lbl_8053C888;
extern int __float_epsilon[];
extern s32 lbl_80464BBC[];
extern void* gSoundMgr;
extern f32 lbl_8053C8A0;
struct Actor {
    void detach();
};
extern "C" void* GetAreaManager(void);
extern "C" void fn_801186B0(void* a, s32 b);
extern "C" void fn_80230BF4(s32 a, s32 b);
extern "C" void* GetPlayerPosition(s32 a);
extern "C" void fn_80230498(s32 a, void* b, s32 c, s32 d, s32 e, s32 f, s32 g);
extern "C" void Sound_StartBgm(void* a, s32 b, s32 c, s32 d);
extern "C" void SpawnParticleEffect(void* a, void* b, f32 c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 i);
extern "C" void Actor_PlaySound(void* a, s32 b, s32 c);
extern "C" void fn_802DCD1C(void* a, void* b);
extern "C" void fn_802D9CB0(void);
extern "C" void fn_80118384(void);
#include "JSystem/JGeometry/Vec.h"


extern char lbl_8049DD68[];
extern char lbl_8049CC34[];
extern "C" void __dt__13Base_8010E074Fv(void* p, s32 n);
extern "C" char* fn_8011CEC8(char* p, s16 n) {
    if (p != 0) {
        *(char**)p = lbl_8049DD68;
        if (p + 0x274 != 0 && p + 0x298 != 0) {
            *(char**)(p + 0x298) = lbl_8049CC34;
        }
        __dt__13Base_8010E074Fv(p, 0);
        if (n > 0) {
            operator delete(p);
        }
    }
    return p;
}

extern "C" void fn_8011CF48(void* this_) {
    char* p = (char*)this_;
    switch (*(s32*)(p + 0x234)) {
    case 0:
        break;
    case 2: {
        f32 v[2];
        f32 x, y;
        if (*(f32*)(p + 0x244) - (*(f32*)(p + 0x28) - lbl_8053C864) >= lbl_8053C868) {
            fn_801CD950((f32*)(p + 0x23c), lbl_8053C86C, lbl_8053C870);
        } else {
            fn_801CD950((f32*)(p + 0x23c), lbl_8053C874, lbl_8053C878);
        }
        fn_801CD950((f32*)(p + 0x244), *(f32*)(p + 0x28) - lbl_8053C864, *(f32*)(p + 0x23c));
        y = *(f32*)(p + 0x244);
        x = *(f32*)(p + 0x240);
        v[1] = y;
        v[0] = x;
        v[1] = y;
        fn_8030C7C4(*(void**)(lbl_8053AB10 + 0x24), v, *(f32*)(p + 0x258));
        break;
    }
    case 1:
    case 3:
    case 4:
    case 5: {
        f32 v[2];
        f32 y = *(f32*)(p + 0x244);
        f32 x = *(f32*)(p + 0x240);
        v[0] = x;
        v[1] = y;
        fn_8030C7C4(*(void**)(lbl_8053AB10 + 0x24), v, *(f32*)(p + 0x258));
        break;
    }
    case 6: {
        f32 v[2];
        f32 x, y;
        if (*(s32*)((u8*)GetDemoState() + 0x8) >= lbl_80464BBC[6] + 0x14) {
            f32 t = (f32)(lbl_80464BBC[7] - 0x4b - *(s32*)((u8*)GetDemoState() + 0x8));
            f32 target = *(f32*)(p + 0x28);
            if (t < *(f32*)__float_epsilon) {
                *(f32*)(p + 0x244) = target;
            } else {
                t = lbl_8053C87C / t;
                *(f32*)(p + 0x244) = t * (target - *(f32*)(p + 0x244)) + *(f32*)(p + 0x244);
            }
        }
        y = *(f32*)(p + 0x244);
        x = *(f32*)(p + 0x240);
        v[1] = y;
        v[0] = x;
        v[1] = y;
        fn_8030C7C4(*(void**)(lbl_8053AB10 + 0x24), v, *(f32*)(p + 0x258));
        break;
    }
    case 7: {
        f32 v[2];
        f32 x, y;
        y = *(f32*)(p + 0x244);
        x = *(f32*)(p + 0x240);
        v[1] = y;
        v[0] = x;
        v[1] = y;
        fn_8030C7C4(*(void**)(lbl_8053AB10 + 0x24), v, *(f32*)(p + 0x258));
        break;
    }
    case 8: {
        f32 v[2];
        f32 z[3];
        f32* q;
        u8* ret = (u8*)GetDemoState();
        u8* r = (u8*)fn_8011871C(ret, *(s32*)(ret + 0x10), 0x444d5357);
        if (r == *(u8**)((u8*)GetDemoState() + 0x14)) {
            z[0] = lbl_8053C860;
            z[1] = lbl_8053C860;
            z[2] = lbl_8053C860;
            q = z;
        } else {
            q = (f32*)(*(u8**)r + 0xc);
        }
        fn_801CD950((f32*)(p + 0x244), lbl_8053C880 + q[1], lbl_8053C884);
        f32 y = *(f32*)(p + 0x244);
        f32 x = *(f32*)(p + 0x240);
        v[0] = x;
        v[1] = y;
        fn_8030C7C4(*(void**)(lbl_8053AB10 + 0x24), v, *(f32*)(p + 0x258));
        break;
    }
    case 9:
        break;
    }
}

// Rumble every player's controller.
static inline void DmgaRumbleAll(s32 strength) {
    for (s32 i = 0; i < 4; i++) {
        fn_80230BF4(i, 3);
        fn_80230498(i, GetPlayerPosition(i), 0x3f, strength, -0x80, -0x80, 1);
    }
}

// Position of the 'DMLK' actor, or the origin when there is none.
static inline JGeometry::TVec3<f32>* DmgaLinkPos(JGeometry::TVec3<f32>* origin) {
    u8* mgr = (u8*)GetDemoState();
    u8* node = (u8*)fn_8011871C(mgr, *(s32*)(mgr + 0x10), 0x444d4c4b);
    if (node == *(u8**)((u8*)GetDemoState() + 0x14)) {
        origin->x = lbl_8053C860;
        origin->y = lbl_8053C860;
        origin->z = lbl_8053C860;
        return origin;
    }
    return (JGeometry::TVec3<f32>*)(*(u8**)node + 0x24);
}

// Spawns effect `id` at `pos` in the actor's room.
static inline void DmgaEffect(void* room, JGeometry::TVec3<f32>* pos, s32 id) {
    SpawnParticleEffect(room, pos, lbl_8053C87C, id, 0, 0, 0, 0, 1);
}

#pragma opt_propagation on
#pragma opt_common_subs on
#pragma opt_strength_reduction on
// Moves the 'DMGA' cutscene actor to `step` (stored at +0x234) and runs what that step
// starts: the demo and its music (1), the overlay fade at +0x238 (2-4), rumble, effects
// and sound around the 'DMLK' actor (6, 7), and at the end (9) the actor detaches.
extern "C" void Dmga_SetStep(void* dmga, s32 step) {
    s32 next = step;
    switch (next) {
    case 0:
    case 5:
    case 8:
        break;
    case 1: {
        fn_801186B0(GetDemoState(), 0x11);
        DmgaRumbleAll(0);
        u8* demo = (u8*)GetDemoState();
        demo[2] = 1;
        Sound_StartBgm(gSoundMgr, 0x100001B, 0, 0);
        break;
    }
    case 2: {
        s32 pair[2];
        f32 zero = lbl_8053C860;
        *(f32*)((char*)dmga + 0x23C) = zero;
        *(f32*)((char*)dmga + 0x238) = zero;
        *((char*)dmga + 0x230) = 0; // overlay hidden
        pair[0] = 0;
        pair[1] = -1;
        fn_802DCD1C(GetAreaManager(), pair);
        break;
    }
    case 3:
        *(f32*)((char*)dmga + 0x238) = lbl_8053C860;
        *((char*)dmga + 0x230) = 1; // overlay shown, fading in
        break;
    case 4:
        *(f32*)((char*)dmga + 0x238) = lbl_8053C8A0;
        break;
    case 6: {
        for (s32 i = 0; i < 4; i++) {
            JGeometry::TVec3<f32> origin;
            fn_80230498(i, DmgaLinkPos(&origin), 0x3f, 0, -0x80, -0x80, 1);
        }
        JGeometry::TVec3<f32> linkPos;
        JGeometry::TVec3<f32> origin;
        linkPos = *DmgaLinkPos(&origin);
        DmgaEffect(*(void**)((char*)dmga + 0x4), &linkPos, 0x33f);
        DmgaEffect(*(void**)((char*)dmga + 0x4), &linkPos, 0x340);
        DmgaEffect(*(void**)((char*)dmga + 0x4), &linkPos, 0x341);
        DmgaEffect(*(void**)((char*)dmga + 0x4), &linkPos, 0x342);
        Actor_PlaySound(dmga, 0x30079, 0);
        break;
    }
    case 7:
        DmgaRumbleAll(0xff);
        break;
    case 9:
        GetAreaManager();
        fn_802D9CB0();
        GetDemoState();
        fn_80118384();
        ((Actor*)dmga)->detach();
        break;
    }
    *(s32*)((char*)dmga + 0x234) = next;
}
extern "C" u8 fn_8011D4B4(int param_1) {
    return *(int*)(param_1 + 0x234) == 9;
}

extern "C" s32 fn_8011D4C8(char* p) {
    return *(s32*)(p + 0x234);
}

extern s32 lbl_80464BBC[];
extern "C" void* GetDemoState(void);
extern f32 lbl_8053C864;
extern f32 lbl_8053C868;
extern f32 lbl_8053C86C;
extern f32 lbl_8053C870;
extern f32 lbl_8053C874;
extern f32 lbl_8053C878;
extern f32 lbl_8053C87C;
extern f32 lbl_8053C880;
extern f32 lbl_8053C884;
extern f64 lbl_8053C888;
extern f32 lbl_8053C860;
extern int __float_epsilon[];

extern "C" void fn_8011D4D0(void* param_1) {
    if (*(s32*)((char*)GetDemoState() + 4) == 0x11) {
        s32 v = *(s32*)((char*)GetDemoState() + 8);
        if (v == lbl_80464BBC[2]) {
            Dmga_SetStep(param_1, 2);
        } else if (v == lbl_80464BBC[3]) {
            Dmga_SetStep(param_1, 3);
        } else if (v == lbl_80464BBC[4]) {
            Dmga_SetStep(param_1, 4);
        } else if (v == lbl_80464BBC[5]) {
            Dmga_SetStep(param_1, 5);
        } else if (v == lbl_80464BBC[6]) {
            Dmga_SetStep(param_1, 6);
        } else if (v == lbl_80464BBC[7]) {
            Dmga_SetStep(param_1, 7);
        } else if (v == lbl_80464BBC[8]) {
            Dmga_SetStep(param_1, 8);
        } else if (v == lbl_80464BBC[9]) {
            Dmga_SetStep(param_1, 9);
        }
    }
}

extern "C" void fn_8010DF58(void);
extern "C" void fn_8010DF98(void);
extern "C" void fn_801D2608(void* p, void* a, s32 b);
extern "C" void AnmSeqCtrl_SetSeq(void* p, s32 a, s32 b, s32 c);
extern "C" void fn_801D1F14(void* p);
extern "C" void* GetAreaManager(void);
extern "C" void fn_802D7440(void* p, u32 a);
extern "C" void fn_8011D5F4(void) {
    fn_8010DF58();
}

extern "C" void fn_8010DF78(void* this_);
extern "C" void fn_8011CF48(void* this_);
extern "C" void fn_801CD950(f32* value, f32 target, f32 step);
extern "C" void fn_801D1C18(void* anim);
extern "C" s32 fn_801365A8(void);
extern "C" void Camera_ProjectToScreen(void* a, f32* v, s32 b, s32 c, f32* out);
extern "C" void fn_8043A208(void* p, s32 n, f32 x, f32 y, f32 scale, f32 height);
extern "C" void* fn_8011871C(void* a, s32 b, s32 c);
extern "C" void fn_8030C7C4(void* mgr, f32* pos, f32 f);
extern "C" void fn_801CD950(f32* value, f32 target, f32 step);
extern u8* lbl_8053AB10;
extern s32 lbl_80464BBC[];
extern f32 lbl_8053C864;
extern f32 lbl_8053C868;
extern f32 lbl_8053C86C;
extern f32 lbl_8053C870;
extern f32 lbl_8053C874;
extern f32 lbl_8053C878;
extern f32 lbl_8053C87C;
extern f32 lbl_8053C880;
extern f32 lbl_8053C884;
extern f64 lbl_8053C888;
extern int __float_epsilon[];
extern char lbl_8053AA9C;
extern s32 lbl_8053AA98;
extern f32 lbl_8053C860;
extern f32 lbl_8053C890;
extern f32 lbl_8053C894;
extern f32 lbl_8053C898;
extern f32 lbl_8053C89C;
extern f32 lbl_8053C8A0;
extern f32 lbl_8053C8A4;
extern f32 lbl_8053C8A8;
extern u8* lbl_8053AB10;
extern void* lbl_8053AED0;
extern "C" void fn_8011D614(int param_1) {
    fn_8010DF78((void*)param_1);
    fn_8011CF48((void*)param_1);
    if (lbl_8053AA9C == 0) {
        lbl_8053AA98 = 0;
        lbl_8053AA9C = 1;
    }
    switch (*(s32*)(param_1 + 0x234)) {
    case 0:
        Dmga_SetStep((void*)param_1, 1);
        break;
    case 3:
        fn_801CD950((f32*)(param_1 + 0x238), lbl_8053C8A0, lbl_8053C8A4);
        break;
    case 4:
        break;
    case 5:
        fn_801CD950((f32*)(param_1 + 0x238), lbl_8053C860, lbl_8053C8A8);
        break;
    case 6:
    case 7:
    case 8:
    case 9:
        break;
    }
    if (*(u8*)(param_1 + 0x230) != 0) {
        f32 v[3];
        f32 out[3];
        u8* obj = *(u8**)(lbl_8053AB10 + 0x24);
        v[0] = -*(f32*)(obj + 0x10);
        v[1] = -*(f32*)(obj + 0x20);
        v[2] = lbl_8053C860;
        Camera_ProjectToScreen(obj, v, 0, 0, out);
        f32 f3;
        switch (fn_801365A8()) {
        case 2: f3 = lbl_8053C890; break;
        default: f3 = lbl_8053C894; break;
        }
        out[0] = -(f3 * lbl_8053C898 - out[0]);
        out[1] = out[1] - lbl_8053C89C;
        fn_8043A208(lbl_8053AED0, (s32)*(f32*)(param_1 + 0x238), out[0], out[1], f3, lbl_8053C880);
    }
    fn_801D1C18((void*)(param_1 + 0x274));
}

extern char lbl_80539F20;
extern "C" void fn_8011D77C(int param_1) {
    fn_8010DF98();
    fn_801D2608((void*)(param_1 + 0x274), &lbl_80539F20, 1);
    AnmSeqCtrl_SetSeq((void*)(param_1 + 0x274), 0, 2, 0);
    ((void (*)(void*, f32))fn_801D1F14)((void*)(param_1 + 0x274), 0.0f);
    *(JGeometry::TVec3f*)(param_1 + 0x240) = *(JGeometry::TVec3f*)(param_1 + 0xc);
    *(f32*)(param_1 + 0x258) = 284.0f;
    fn_802D7440(GetAreaManager(), 0);
}

