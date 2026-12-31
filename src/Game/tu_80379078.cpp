#define GAME_ACTOR_USE_SDK_VEC
#include "types.h"
#include "Game/Actor.h"
#include "JSystem/JGeometry/Vec.h"
#include "Game/SinitPoolChain.h"
#include "JSystem/JGeometry/Box.h"


struct LimtDrawParam {
    LimtDrawParam() : m40(-1), m44(-1) {
        for (u8 i = 0; i < 16; i++) {
            mIdx[i] = i;
        }
    }
    void reset() {
        m40 = -1;
        m44 = 0;
        mMtx = 0;
        m4C = 0;
        m4D = 0;
        m4E = 0;
        m4F = 1;
        m50 = 1;
        m51 = 0;
        m52 = 0;
        m53 = 0;
        m54 = 0;
        m55 = 0;
        m56 = 1;
        m58 = 3;
        m5C = 1;
        m5D = 0;
        m5E = 0;
        m60 = -1;
        m64 = 0;
        m68 = 2;
    }
    u8 mIdx[16];
    s32 m40;
    s32 m44;
    f32 (*mMtx)[4];
    u8 m4C, m4D, m4E, m4F, m50, m51, m52, m53, m54, m55, m56;
    s32 m58;
    u8 m5C, m5D, m5E;
    s32 m60;
    s32 m64;
    s32 m68;
};

extern "C" {
void* fn_80379078(void*, short);
void fn_803790D8(u8*);
void fn_803792C8(u8*);
void fn_80379584(Actor*);
void v02__5ActorFv();
void v04__5ActorFv();
void v05__5ActorFv();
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

// Hit boxes and press thresholds for the successive switch stages.
extern const f32 lbl_804751F8[][4] = {
    {-7.5f, -7.5f, 23.5f, 7.5f},
    {-7.5f, -7.5f, 19.5f, 7.5f},
    {-7.5f, -7.5f, 13.5f, 7.5f},
    {-7.5f, -7.5f, 7.5f, 7.5f},
    {-0.0f, -0.0f, 0.0f, 0.0f},
};
extern const f32 lbl_80475248[] = {8.0f, 32.0f, 48.0f, 64.0f};
const char* lbl_804AE8E0[] = {
    "kabe_switch_0.bti", "kabe_switch_1.bti", "kabe_switch_2.bti",
    "kabe_switch_3.bti", "kabe_switch_4.bti",
};
void* lbl_804AE8F4[] = {
    0, 0,
    (void*)fn_80379078,
    (void*)fn_80379584,
    (void*)v02__5ActorFv,
    (void*)fn_803792C8,
    (void*)v04__5ActorFv,
    (void*)v05__5ActorFv,
    (void*)fn_803790D8,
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
}
extern "C" void __dt__5ActorFv(void* p, int flag);
extern "C" void __dl__FPv(void*);
extern "C" void* GetAreaManager(void);
extern "C" void AreaManager_SetActorFlag(void* p, s32 room, s32 v);
extern "C" void Players_RegisterArea(void* box, s32 room, s32 handle);
extern "C" void* fn_8020D58C(void);
extern "C" void fn_8020D7D0(void* p, s32 handle);
extern "C" s32 CountPlayersStandingOn(s32 handle);
extern "C" s32 fn_80238BC4(s32 handle);
extern "C" void fn_80238E08(s32 handle);
extern "C" void Actor_PlaySound(u8* this_, s32 a, s32 b);
extern "C" void* fn_80379078(void* param_1, short param_2) {
    if (param_1 != 0) {
        *(void**)param_1 = lbl_804AE8F4;
        __dt__5ActorFv(param_1, 0);
        if (param_2 > 0) {
            __dl__FPv(param_1);
        }
    }
    return param_1;
}

extern "C" u32 Archive10_GetResource(u32 tag, const char* name);
extern "C" void Sprite_DrawTexture(void* mgr, void* pos, void* tex, LimtDrawParam* prm);
extern "C" u8* gGraphicsMgr;
extern "C" int __float_epsilon[];
extern "C" void fn_803790D8(u8* this_) {
    LimtDrawParam prm;
    prm.reset();
    Vec* v = (Vec*)(this_ + 0x54);
    f32 vz = v->z;
    if (!(JMathInlineVEC::PSVECSquareMag(v) <= 32.0f * *(f32*)__float_epsilon)) {
        f32 mtx[3][4];
        mtx[0][3] = 0.0f;
        mtx[1][3] = 0.0f;
        mtx[2][3] = 0.0f;
        f32 vy = v->y;
        f32 vx = v->x;
        mtx[0][0] = vx;
        mtx[0][1] = 0.0f;
        mtx[0][2] = 0.0f;
        mtx[1][0] = 0.0f;
        mtx[1][1] = vy;
        mtx[1][2] = 0.0f;
        mtx[2][0] = 0.0f;
        mtx[2][1] = 0.0f;
        mtx[2][2] = vz;
        prm.mMtx = mtx;
    }
    Vec pos;
    Vec* a = (Vec*)(this_ + 0xc);
    pos.x = a->x;
    pos.y = a->y;
    pos.z = a->z;
    pos.x += 8.0f;
    u32 tex = Archive10_GetResource(0x54494D47, lbl_804AE8E0[this_[0x241]]);
    if (*(s32*)(this_ + 4) < 8) {
        Sprite_DrawTexture(*(void**)(gGraphicsMgr + 0x20), &pos, (void*)tex, &prm);
    }
}

// MWCC emits deferred functions in reverse definition order.
#pragma defer_codegen on
extern "C" u8 AreaManager_GetActorFlag(void*, s32);
extern "C" void fn_80379584(Actor* param_1) {
    param_1->field_60 = -7.5f;
    param_1->field_64 = -7.5f;
    param_1->field_68 = 18.5f;
    param_1->field_6C = 7.5f;
    *(u8*)((u8*)param_1 + 0x240) = 1;
    *(u32*)((u8*)param_1 + 0x23C) = 0;
    *(u8*)((u8*)param_1 + 0x243) = 0;
    *(u8*)((u8*)param_1 + 0x242) = 0;
    *(u8*)((u8*)param_1 + 0x241) = 0;
    if (!(((u32)param_1->field_90 >> 4) & 1)) {
        void* uVar4 = GetAreaManager();
        u8 cVar5 = AreaManager_GetActorFlag(uVar4, param_1->field_16C);
        if (cVar5 != 0) {
            *(u8*)((u8*)param_1 + 0x241) = 3;
            param_1->field_60 = -7.5f;
            param_1->field_64 = -7.5f;
            param_1->field_68 = 0.0f;
            param_1->field_6C = 7.5f;
            param_1->v10(0xff, 1);
            *(u32*)((u8*)param_1 + 0x23C) = 2;
        }
    }
}
#pragma opt_common_subs off
// Update for a sinking floor block: registers its hit box, and while the required player (+0x240)
// keeps standing on it, sinks it step by step (+0x241 stage, +0x243 press count); once it reaches
// the last stage it is switched off and stops updating (state 2).
extern "C" void fn_803792C8(u8* this_) {
    JGeometry::TBox2f hitBox = *(JGeometry::TBox2f*)(this_+0x60);
    hitBox.addPos(*(JGeometry::TVec2f*)(this_+0xc));
    Players_RegisterArea(&hitBox, *(s32*)(this_ + 0x4), *(s32*)(this_ + 0x198));
    {
        register s32 handle = *(s32*)(this_ + 0x198);
        u8* mgr = (u8*)fn_8020D58C();
        fn_8020D7D0(mgr + mgr[0] * 0x784 + 4, handle);
    }
    switch (*(s32*)(this_ + 0x23c)) {
    case 2: break;
    case 0: {
        s32 player = 0;
        if (CountPlayersStandingOn(*(s32*)(this_ + 0x198)) >= 1 && *(u8*)(this_ + 0x240) == (player = fn_80238BC4(*(s32*)(this_ + 0x198))) && player >= 0 && player < 4) {
            *(u8*)(this_ + 0x242) += 1;
            if (*(u8*)(this_ + 0x242) >= 0x14) {
                if (!((*(u32*)(this_ + 0x90) >> 4) & 1)) {
                    AreaManager_SetActorFlag(GetAreaManager(), *(s32*)(this_ + 0x16c), (u8)(player + 1));
                }
                fn_80238E08(*(s32*)(this_ + 0x198));
                *(u8*)(this_ + 0x243) += 1;
                if (lbl_80475248[*(u8*)(this_ + 0x241)] < (f32)*(u8*)(this_ + 0x243)) {
                    *(u8*)(this_ + (s32)0x241) += 1;
                    Actor_PlaySound(this_, 0x3004b, 0);
                }
                s32 sink = (u32)*(u8*)(this_ + 0x243) >> 2;
                f32 height = 18.5f;
                f32 top = height - (f32)sink;
                *(f32*)(this_ + 0x60) = -7.5f;
                *(f32*)(this_ + 0x64) = -7.5f;
                *(f32*)(this_ + 0x68) = top;
                *(f32*)(this_ + 0x6c) = 7.5f;
                if (*(u8*)(this_ + 0x241) == 3) {
                    *(f32*)(this_ + 0x60) = -7.5f;
                    *(f32*)(this_ + 0x64) = -7.5f;
                    *(f32*)(this_ + 0x68) = 0.0f;
                    *(f32*)(this_ + 0x6c) = 7.5f;
                    ((Actor*)this_)->v10(0xff, 1);
                    *(s32*)(this_ + 0x23c) = 2;
                }
            }
        } else {
            *(u8*)(this_ + 0x242) = 0;
        }
        break;
    }
    case 1:
        // advance one stage and take that stage's hit box
        *(u8*)(this_ + 0x241) += 1;
        *(u8*)(this_ + 0x242) = 0;
        {
            f32 a = lbl_804751F8[*(u8*)(this_+0x241)][0];
            const f32* stageBox = lbl_804751F8[*(u8*)(this_+0x241)];
            f32 b = stageBox[1];
            *(f32*)(this_+0x60) = a;
            a = stageBox[2];
            *(f32*)(this_+0x64) = b;
            b = stageBox[3];
            *(f32*)(this_+0x68) = a;
            *(f32*)(this_+0x6c) = b;
        }
        if (*(u8*)(this_ + 0x241) == 4) {
            ((Actor*)this_)->v10(0xff, 1);
            *(s32*)(this_ + 0x23c) = 2;
        } else {
            *(s32*)(this_ + 0x23c) = 0;
        }
        break;
    }
}
#pragma opt_common_subs reset
#pragma defer_codegen reset
#include "JSystem/JAudio/JASFakeMatchFSA.h"

