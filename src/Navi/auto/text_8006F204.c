#include "types.h"
// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x8006f204-0x80070d28 (26 functions). split_file divides it into the game's real files.

#include "Navi/d_npc.h"

extern "C" NaviNpcAnmPrm l_ishiAnmPrm[], l_ishiLightAnmPrm[];
extern "C" u16 l_ishiBckResIdx[4];
extern "C" void dNpc_setAnm(void* morf, void* arcName, u16 resIndex, u16 loopMode, f32 morfFrames, f32 speed, f32 startFrame, f32 endFrame);
extern void* lbl_80280CEC[];
extern "C" void fn_8015AB1C(void* ptr);
extern "C" void fn_80132450(s16, s16, s16, void*);
extern "C" void* fn_800638A4(void* a, void* b, void* c, s32 d);
extern "C" void* JUTAssertion_getSDevice(void);
extern "C" void JUTAssertion_showAssert_f(void* a, void* b, s32 c, ...);
extern "C" void fn_80007AB8(void* a, s32 b, ...);
extern "C" s32 fn_8000E124(void* a, void* b, void* c, s32 d, s32 e, s32 f, s32 g, f32 h);
extern "C" u8 lbl_802B7CA0[];
extern "C" u8 l_alwaysArcName[4];
extern "C" u8 lbl_802FC9E0;
extern "C" u8 lbl_802FC9E4;
extern "C" u8 lbl_80280920[];
extern "C" u8 lbl_80280AC0[];
extern "C" const f32 lbl_803004D8;
#pragma use_lmw_stmw off
#pragma use_lmw_stmw off
extern "C" s32 lbl_802BB0FC[];
extern "C" void mDoExt_bpkAnm_entry(void*, void*, f32);
extern "C" void mDoExt_brkAnm_entry(void*, void*, f32);
extern "C" void mDoExt_btkAnm_entry(void*, void*, f32);
extern "C" void mDoExt_McaMorf_updateDL(void*);
extern "C" void J3DMaterialTable_removeTevRegAnimator(void*, void*);
extern "C" void J3DMaterialTable_removeMatColorAnimator(void*, void*);
extern "C" void J3DMaterialTable_removeTexMtxAnimator(void*, void*);
#pragma use_lmw_stmw off
// Draws the stone, its light and its shadow, unless no animation was ever started. Each model's
// material animations are put on its materials only while it is drawn, as the model data is shared.
// The color (bpk) animations don't play: their frame is picked by a value of the play info.
extern "C" void daNpcIshi_draw(NaviNpc* npc) {
    if (npc->ishiAnmNo != 0) {
        NaviJ3DModelData* modelData = npc->ishiAnm->model->modelData;
        mDoExt_brkAnm_entry(&npc->ishiBrk, npc->ishiAnm->model->modelData->materialTable, npc->ishiBrk.frameCtrl->frame);
        mDoExt_bpkAnm_entry(&npc->ishiBpk, modelData->materialTable, lbl_802BB0FC[0x400 / 4]);
        mDoExt_McaMorf_updateDL(npc->ishiAnm);
        J3DMaterialTable_removeTevRegAnimator(modelData->materialTable, npc->ishiBrk.anm);
        J3DMaterialTable_removeMatColorAnimator(modelData->materialTable, npc->ishiBpk.anm);

        modelData = npc->ishiLightAnm->model->modelData;
        mDoExt_btkAnm_entry(&npc->ishiLightBtk, modelData->materialTable, npc->ishiLightBtk.frameCtrl->frame);
        mDoExt_brkAnm_entry(&npc->ishiLightBrk, modelData->materialTable, npc->ishiLightBrk.frameCtrl->frame);
        mDoExt_bpkAnm_entry(&npc->ishiLightBpk, modelData->materialTable, lbl_802BB0FC[0x400 / 4]);
        mDoExt_McaMorf_updateDL(npc->ishiLightAnm);
        J3DMaterialTable_removeTexMtxAnimator(modelData->materialTable, npc->ishiLightBtk.anm);
        J3DMaterialTable_removeTevRegAnimator(modelData->materialTable, npc->ishiLightBrk.anm);
        J3DMaterialTable_removeMatColorAnimator(modelData->materialTable, npc->ishiLightBpk.anm);

        modelData = npc->ishiKageAnm->model->modelData;
        mDoExt_brkAnm_entry(&npc->ishiKageBrk, modelData->materialTable, npc->ishiKageBrk.frameCtrl->frame);
        mDoExt_McaMorf_updateDL(npc->ishiKageAnm);
        J3DMaterialTable_removeTevRegAnimator(modelData->materialTable, npc->ishiKageBrk.anm);
    }
}
#pragma use_lmw_stmw reset

// Starts animation anmNo on the stone and the matching one on its light and shadow, blending from
// the current ones. Does nothing if anmNo is already playing. Always returns TRUE.
extern "C" BOOL daNpcIshi_setAnm(NaviNpc* npc, s32 anmNo) {
    if (npc->ishiAnmNo != anmNo) {
        npc->ishiAnmNo = anmNo;
        NaviNpcAnmPrm* prm = &l_ishiAnmPrm[anmNo];
        f32 morfFrames = prm->morfFrames;
        f32 speed = prm->speed;
        npc->ishiBckNo = prm->bckNo;
        int bckNo = npc->ishiBckNo;
        npc->ishiAnmEnd = FALSE;
        dNpc_setAnm(npc->ishiAnm, l_alwaysArcName, l_ishiBckResIdx[bckNo], prm->loopMode, morfFrames, speed, prm->startFrame, prm->endFrame);
        prm = &l_ishiLightAnmPrm[anmNo];
        morfFrames = prm->morfFrames;
        speed = prm->speed;
        dNpc_setAnm(npc->ishiLightAnm, l_alwaysArcName, NAVI_ALWAYS_BCK_ISHI_LIGHT, prm->loopMode, morfFrames, speed, prm->startFrame, prm->endFrame);
        dNpc_setAnm(npc->ishiKageAnm, l_alwaysArcName, NAVI_ALWAYS_BCK_ISHI_KAGE, prm->loopMode, morfFrames, speed, prm->startFrame, prm->endFrame);
        npc->ishiPrevFrame = npc->ishiAnm->frame;
    }
    return TRUE;
}
#pragma use_lmw_stmw reset

extern "C" bool fn_8006FA3C(u8* param_1, void* param_2) {
    u8* p = *(u8**)(*(u8**)(*(u8**)(param_1 + 0x24c) + 4) + 4);
    void* r = fn_800638A4(&l_alwaysArcName, param_2, lbl_802B7CA0 + 0x2200, 0x40);
    if (r == 0) {
        void* uVar2 = JUTAssertion_getSDevice();
        JUTAssertion_showAssert_f(uVar2, lbl_80280920, 0xf9, (s32)&lbl_802FC9E0, lbl_80280AC0);
        fn_80007AB8(lbl_80280920, 0xf9, (s32)&lbl_802FC9E4);
    }
    if (fn_8000E124(param_1 + 0x250, p + 0x58, r, 1, 2, 0, -1, lbl_803004D8) == 0) {
        return false;
    }
    return true;
}
#pragma use_lmw_stmw reset
extern "C" u8 lbl_80280ACC[];
extern "C" s32 fn_8000D798(void* a, void* b, void* c, s32 d, s32 e, s32 f, s32 g, f32 h);
extern "C" bool fn_8006FB14(u8* param_1) {
    u8* p = *(u8**)(*(u8**)(*(u8**)(param_1 + 0x24c) + 4) + 4);
    void* r = fn_800638A4(&l_alwaysArcName, 0, lbl_802B7CA0 + 0x2200, 0x40);
    if (r == 0) {
        void* uVar2 = JUTAssertion_getSDevice();
        JUTAssertion_showAssert_f(uVar2, lbl_80280920, 0x10b, (s32)lbl_802FC9E0, lbl_80280ACC);
        fn_80007AB8(lbl_80280920, 0x10b, (s32)lbl_802FC9E4);
    }
    return fn_8000D798(param_1 + 0x25c, p + 0x58, r, 1, 2, 0, -1, lbl_803004D8) != 0;
}

extern "C" u8 lbl_80280AD8[];
extern "C" s32 fn_8000DE00(void* a, void* b, void* c, s32 d, s32 e, s32 f, s32 g, f32 h);
extern "C" BOOL fn_8006FBEC(void* param_1, void* param_2) {
    u8* p = *(u8**)(*(u8**)(*(u8**)((u8*)param_1 + 0x268) + 4) + 4);
    void* iVar1 = fn_800638A4(&l_alwaysArcName, param_2, lbl_802B7CA0 + 0x2200, 0x40);
    if (iVar1 == 0) {
        void* uVar2 = JUTAssertion_getSDevice();
        JUTAssertion_showAssert_f(uVar2, lbl_80280920, 0x11d, (s32)&lbl_802FC9E0, lbl_80280AD8);
        fn_80007AB8(lbl_80280920, 0x11d, (s32)&lbl_802FC9E4);
    }
    if (fn_8000DE00((u8*)param_1 + 0x26c, p + 0x58, iVar1, 1, 2, 0, -1, lbl_803004D8) == 0) {
        return FALSE;
    }
    return TRUE;
}

extern "C" BOOL fn_8006FCC4(void* param_1, void* param_2) {
    u8* p = *(u8**)(*(u8**)(*(u8**)((u8*)param_1 + 0x268) + 4) + 4);
    void* iVar1 = fn_800638A4(l_alwaysArcName, param_2, lbl_802B7CA0 + 0x2200, 0x40);
    if (iVar1 == 0) {
        void* uVar2 = JUTAssertion_getSDevice();
        JUTAssertion_showAssert_f(uVar2, lbl_80280920, 0x12f, (s32)&lbl_802FC9E0, lbl_80280AC0);
        fn_80007AB8(lbl_80280920, 0x12f, (s32)&lbl_802FC9E4);
    }
    s32 r = fn_8000E124((u8*)param_1 + 0x278, p + 0x58, iVar1, 1, 2, 0, -1, lbl_803004D8);
    if (r == 0) {
        return 0;
    }
    return 1;
}

#pragma use_lmw_stmw off
extern "C" bool fn_8006FD9C(u8* param_1, void* param_2) {
    u8* p = *(u8**)(*(u8**)(*(u8**)(param_1 + 0x268) + 4) + 4);
    void* r = fn_800638A4(&l_alwaysArcName, param_2, lbl_802B7CA0 + 0x2200, 0x40);
    if (r == 0) {
        void* uVar2 = JUTAssertion_getSDevice();
        JUTAssertion_showAssert_f(uVar2, lbl_80280920, 0x141, (s32)&lbl_802FC9E0, lbl_80280ACC);
        fn_80007AB8(lbl_80280920, 0x141, (s32)&lbl_802FC9E4);
    }
    if (fn_8000D798(param_1 + 0x284, p + 0x58, r, 1, 2, 0, -1, lbl_803004D8) == 0) {
        return false;
    }
    return true;
}

extern "C" bool fn_8006FE74(u8* param_1, void* param_2) {
    u8* p = *(u8**)(*(u8**)(*(u8**)(param_1 + 0x290) + 4) + 4);
    void* r = fn_800638A4(l_alwaysArcName, param_2, lbl_802B7CA0 + 0x2200, 0x40);
    if (r == 0) {
        void* uVar2 = JUTAssertion_getSDevice();
        JUTAssertion_showAssert_f(uVar2, lbl_80280920, 0x153, (s32)&lbl_802FC9E0, lbl_80280AC0);
        fn_80007AB8(lbl_80280920, 0x153, (s32)&lbl_802FC9E4);
    }
    if (fn_8000E124(param_1 + 0x294, p + 0x58, r, 1, 2, 0, -1, lbl_803004D8) == 0) {
        return false;
    }
    return true;
}

extern "C" void fn_8000D6F4(void* p);
extern "C" u8 fn_80010C6C(void* p, s32 a, s32 b, s32 c);
extern "C" const f32 lbl_803004C8;
extern "C" void fn_8006FF4C(u8* param_1) {
    fn_8000D6F4(param_1 + 0x250);
    fn_8000D6F4(param_1 + 0x26c);
    fn_8000D6F4(param_1 + 0x278);
    fn_8000D6F4(param_1 + 0x294);
    *(u8*)(param_1 + 0x2f4) = fn_80010C6C(*(void**)(param_1 + 0x24c), 0, 0, 0);
    if (*(f32*)(*(u8**)(param_1 + 0x24c) + 0x18) < lbl_803004C8) {
        if (*(f32*)(param_1 + 0x2e0) < *(f32*)(*(u8**)(param_1 + 0x24c) + 0x1c)) {
            *(u8*)(param_1 + 0x2f4) = 1;
        }
    } else if (*(f32*)(param_1 + 0x2e0) > *(f32*)(*(u8**)(param_1 + 0x24c) + 0x1c)) {
        *(u8*)(param_1 + 0x2f4) = 1;
    }
    *(f32*)(param_1 + 0x2e0) = *(f32*)(*(u8**)(param_1 + 0x24c) + 0x1c);
    fn_80010C6C(*(void**)(param_1 + 0x268), 0, 0, 0);
    fn_80010C6C(*(void**)(param_1 + 0x290), 0, 0, 0);
}

#pragma use_lmw_stmw reset

extern "C" void fn_80070454(void* ptr, u8 val)
{
    ((u8*)ptr)[0x2fa] = val;
    ((u8*)ptr)[0x2fb] = 0;
}

extern "C" void* fn_80070464(void* ptr, s16 param_2) {
    if (ptr != nullptr && param_2 > 0) {
        fn_8015AB1C(ptr);
    }
    return ptr;
}

extern "C" void fn_800704A0(void)
{
}

extern "C" BOOL fn_800704C4(void);
extern "C" void fn_800704A4(void) {
    fn_800704C4();
}

extern "C" BOOL fn_800704C4(void)
{
    return TRUE;
}

extern "C" void fn_80015CA4(u8*);
extern "C" void dNavi_setParticles2Dto2F(f32*, f32*);
extern "C" void fn_80024D98(f32*, int);
extern "C" s16 fn_80064C40(s16, s16);
extern "C" f32 fn_80067EB0(f32, f32);
extern "C" int fn_80069CF4(int, int);
extern "C" void fn_8007081C(void*, u32*);
extern "C" void fn_800708F8(void*);
extern "C" void fn_800709B4(void*, u8**);
extern u8 lbl_80280AE8[];
extern u8 lbl_802BF4C4[];
extern f32 lbl_802F0BC0[][2];
extern u8 lbl_802FF05A;
extern u8 lbl_802FF05B;
extern f32 lbl_803004E0;
extern f32 lbl_803004E8;
extern f32 lbl_803004EC;
extern f32 lbl_803004F0;
extern f32 lbl_803004F4;
extern f32 lbl_803004F8;
extern f32 lbl_803004FC;
extern f32 lbl_80300500;
extern f32 lbl_80300504;
extern f32 lbl_80300508;
#pragma opt_lifetimes off
#pragma use_lmw_stmw off
#pragma fp_contract off
extern "C" void fn_800704CC(void* arg) {
    u8* actor = (u8*)arg;
    fn_80015CA4(actor + 0x364);
    fn_80015CA4(actor + 0x366);
    if (lbl_802FF05A && !(*(s16*)(actor + 0x364))) {
        f32 pos[3], scale[3];
        pos[0] = fn_80067EB0(lbl_803004E8, lbl_803004EC);
        pos[1] = fn_80067EB0(lbl_803004F0, lbl_803004F4);
        pos[2] = lbl_803004E0;
        f32 size = lbl_803004F8 * fn_80067EB0((*(f32*)(lbl_802BF4C4 + 0x268)), (*(f32*)(lbl_802BF4C4 + 0x26c)));
        scale[2] = lbl_803004FC;
        scale[0] = scale[1] = size;
        dNavi_setParticles2Dto2F(pos, scale);
        fn_80024D98(pos, 0x84);
        (*(s16*)(actor + 0x364)) = fn_80064C40((*(s16*)(lbl_802BF4C4 + 0x278)), (*(s16*)(lbl_802BF4C4 + 0x27a)));
    }
    if (lbl_802FF05B && !(*(s16*)(actor + 0x366))) {
        u8* p = actor + 0x24c;
        for (int i = 0; i < 5; i++, p += 0x38) {
            if (!(*(int*)(p + 0x28))) {
                (*(int*)(p + 0x28)) = 1;
                (*(s16*)(actor + 0x366)) = fn_80064C40((*(s16*)(lbl_802BF4C4 + 0x27c)), (*(s16*)(lbl_802BF4C4 + 0x27e)));
                break;
            }
        }
    }
    u8* p = actor + 0x24c;
    for (int i = 0; i < 5; i++, p += 0x38) {
        if ((*(int*)(p + 0x28)) == 0) continue;
        if ((*(int*)(p + 0x28)) == 1) {
            int index = fn_80069CF4(0, 32);
            s16 offset = fn_80064C40(-24, 48) << 8;
            u8* entry = lbl_80280AE8 + index * 12;
            s16 angle = *(s16*)(entry + 8) + offset;
            (*(int*)(p + 0x28))++;
            fn_8007081C(actor, (u32*)p);
            (*(s16*)(p + 0x20)) = 0;
            (*(s16*)(p + 0x22)) = 0;
            (*(s16*)(p + 0x24)) = angle;
            (*(f32*)(p + 0x8)) = *(f32*)entry;
            (*(f32*)(p + 0xc)) = *(f32*)(entry + 4);
            (*(f32*)(p + 0x10)) = lbl_803004E0;
            (*(f32*)(p + 0x2c)) = fn_80067EB0((*(f32*)(lbl_802BF4C4 + 0x260)), (*(f32*)(lbl_802BF4C4 + 0x264)));
            (*(f32*)(p + 0x30)) = (*(f32*)(lbl_802BF4C4 + 0x25c));
            (*(s16*)(p + 0x34)) = 0;
            (*(s16*)(p + 0x36)) = (*(s16*)(lbl_802BF4C4 + 0x280));
        } else if ((*(int*)(p + 0x28)) == -1) {
            (*(int*)(p + 0x28)) = 0;
            fn_800709B4(actor, (u8**)p);
        } else {
            int outside = 0;
            if ((*(s16*)(p + 0x24)) < 0) {
                if ((*(f32*)(p + 0x8)) > lbl_80300500) outside = 1;
            } else if ((*(f32*)(p + 0x8)) < lbl_80300504) outside = 1;
            if ((*(f32*)(p + 0xc)) < lbl_80300508 || outside == 1) {
                (*(int*)(p + 0x28)) = -1;
            } else {
                (*(s16*)(p + 0x34)) += (*(s16*)(p + 0x36));
                f32* dir = lbl_802F0BC0[(u16)(*(s16*)(p + 0x24)) >> 5];
                f32 movement[3];
                movement[0] = (*(f32*)(p + 0x2c)) * dir[0];
                movement[1] = -((*(f32*)(p + 0x2c)) * dir[1]);
                f32 sway = (*(f32*)(p + 0x30)) * lbl_802F0BC0[(u16)(*(s16*)(p + 0x34)) >> 5][0];
                (*(f32*)(p + 0x8)) += movement[0];
                (*(f32*)(p + 0xc)) += movement[1];
                dir = lbl_802F0BC0[(u16)((*(s16*)(p + 0x24)) + 0x4000) >> 5];
                (*(f32*)(p + 0x14)) = (*(f32*)(p + 0x8)) + sway * dir[0];
                (*(f32*)(p + 0x18)) = (*(f32*)(p + 0xc)) - sway * dir[1];
                ((void (*)(void*, void*))fn_800708F8)(actor, p);
            }
        }
    }
}
#pragma fp_contract reset
#pragma use_lmw_stmw reset
#pragma opt_lifetimes reset

extern "C" int dPa_control_set(void* a, s32 b, s32 c, void* d, void* e, void* f, s32 g, s32 h, s32 i, s32 j, s32 k);
extern "C" void dNavi_startFallingEffectSe(void* a, s32 b);
extern void* g_dPa_control;
extern "C" void fn_8007081C(void* param_1, u32* param_2) {
    u32 r;
    if (param_2[0] == 0) {
        if (g_dPa_control != 0) {
            r = dPa_control_set(g_dPa_control, 8, 0x6d, param_2 + 5, param_2 + 8, 0, 0xff, 0, 0, 0, 0);
        } else {
            r = 0;
        }
        param_2[0] = r;
    }
    if (param_2[1] == 0) {
        if (g_dPa_control != 0) {
            r = dPa_control_set(g_dPa_control, 8, 0x6e, param_2 + 5, param_2 + 8, 0, 0xff, 0, 0, 0, 0);
        } else {
            r = 0;
        }
        param_2[1] = r;
    }
    dNavi_startFallingEffectSe(param_2 + 5, *(s16*)(param_2 + 9));
}

extern "C" void fn_800708F8(void* param)
{
    u8* base = (u8*)param;
    void** ptrs = (void**)param;
    s16 val0 = *(s16*)(base + 0x20);
    s16 val1 = *(s16*)(base + 0x22);
    s16 val2 = *(s16*)(base + 0x24);
    f32 fval0 = *(f32*)(base + 0x14);
    f32 fval1 = *(f32*)(base + 0x18);
    f32 fval2 = *(f32*)(base + 0x1c);
    
    for (int i = 0; i < 2; i++) {
        void* obj = ptrs[i];
        if (obj != NULL) {
            *(f32*)((u8*)obj + 0xa4) = fval0;
            *(f32*)((u8*)obj + 0xa8) = fval1;
            *(f32*)((u8*)obj + 0xac) = fval2;
            fn_80132450(val0, val1, val2, (u8*)obj + 0x68);
        }
    }
}

extern "C" void fn_800709B4(void* param_1, u8** param_2) {
    for (s32 i = 0; i < 2; i++) {
        u8* p = param_2[i];
        if (p != nullptr) {
            *(u32*)(p + 0xF4) |= 1;
            *(s32*)(p + 0x24) = 1;
            param_2[i] = nullptr;
        }
    }
}

extern "C" u8  lbl_802FC9F8;
extern "C" u8  lbl_802C4E5C[];
extern "C" u8  g_mDoHIO_root[];
extern "C" u8  lbl_802FCA00;
extern "C" s32 fn_80020EA4(void*, void*);
extern "C" void fn_800175B8(void*);
extern "C" void fn_801E0DB8(void*, void*, void*, u32, u32);
extern "C" u8 fn_800183AC(void*, void*, u32);
extern "C" void fn_8004ADE8();
extern "C" s8 mDoHIO_createChild(void*, void*, void*);
extern "C" s32 fn_80070A00(u8* p)
{
    s32 phase = fn_80020EA4(p + 0x244, &lbl_802FC9F8);
    if (phase == 4) {
        if (!(*(u32*)(p + 0xf8) & 8)) {
            if (p) {
                fn_800175B8(p);
                fn_801E0DB8(p + 0x24c, (void*)fn_800704A0, (void*)fn_80070464, 0x38, 5);
            }
            *(u32*)(p + 0xf8) |= 8;
        }
        if (fn_800183AC(p, (void*)fn_800704A4, 0)) {
            fn_8004ADE8();
            *(s16*)(p + 0x364) = 0;
            *(s16*)(p + 0x366) = 0;
            for (int i = 0; i < 5; i++) {
                u8* item = p + 0x24c + i * 0x38;
                *(s32*)(item + 0x28) = 0;
                *(f32*)(item + 0x14) = 0.0f;
                *(f32*)(item + 0x18) = 300.0f;
                *(f32*)(item + 0x1c) = 0.0f;
                *(s32*)item = 0;
                *(s32*)(item + 4) = 0;
            }
            if ((s8)lbl_802C4E5C[4] < 0)
                lbl_802C4E5C[4] = mDoHIO_createChild(g_mDoHIO_root + 4, &lbl_802FCA00, lbl_802C4E5C);
            ++*(s32*)(lbl_802C4E5C + 8);
            return 4;
        }
        return 5;
    }
    return phase;
}

extern "C" void fn_8004AE48(void);
extern "C" void fn_800636F4(void* a, void* b, s32 c);
extern "C" void mDoHIO_deleteChild(void* a);
extern "C" u8 lbl_802FC9F8;
extern "C" u8 lbl_802C4E5C[];
extern "C" u8 g_mDoHIO_root[];
extern "C" BOOL fn_80070B88(void* param_1) {
    fn_8004AE48();
    s32* p = (s32*)((u8*)param_1 + 0x24c);
    s32 i;
    for (i = 0; i < 5; i++) {
        u8* a = (u8*)p[0];
        if (a != 0) {
            *(u32*)(a + 0xF4) |= 1;
            *(s32*)(a + 0x24) = 1;
            p[0] = 0;
        }
        u8* b = (u8*)p[1];
        if (b != 0) {
            *(u32*)(b + 0xF4) |= 1;
            *(s32*)(b + 0x24) = 1;
            p[1] = 0;
        }
        p += 0xe;
    }
    fn_800636F4(&lbl_802FC9F8, lbl_802B7CA0 + 0x2200, 0x40);
    s8 f = lbl_802C4E5C[4];
    if (f >= 0) {
        s32 n = *(s32*)(lbl_802C4E5C + 8) - 1;
        *(s32*)(lbl_802C4E5C + 8) = n;
        if (n == 0) {
            mDoHIO_deleteChild(g_mDoHIO_root + 4);
            *(s8*)(lbl_802C4E5C + 4) = -1;
        }
    }
    return TRUE;
}

extern "C" void fn_8004A380(void);
extern "C" void fn_8004A550(void);
extern "C" void fn_8003E6C4(f32);
extern "C" void fn_800704CC(void*);
extern u8 lbl_802C01B4[];
extern "C" s32 fn_80070C68(void* param_1) {
    fn_8004A380();
    fn_8004A550();
    fn_8003E6C4(*(f32*)(lbl_802C01B4 + 0xA0));
    fn_800704CC(param_1);
    return 1;
}

extern "C" void fn_8004ACA4(void*, void*);
extern "C" s32 fn_80070CB4(void* tag, void* data) {
    fn_8004ACA4(tag, data);
    return 1;
}

extern "C" int fn_80070CD8(void)
{
    return 1;
}

extern "C" void* fn_80070CE0(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80280CEC;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}
