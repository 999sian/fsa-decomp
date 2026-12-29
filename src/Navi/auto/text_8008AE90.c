#include "types.h"
#include "JSystem/J3D/J3DTevBlock.h"
#include "JSystem/J3D/J3DTexGenBlock.h"
// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x8008ae90-0x8008bd90 (14 functions). split_file divides it into the game's real files.

extern void* lbl_80284A14[];
extern u8 lbl_802FCE94;
extern u8 lbl_8027F6DC[];
extern u8 lbl_8027FB70[];
extern "C" void fn_800175B8(void* param_1);
extern "C" s32 fn_80020EA4(void* param_1, void* param_2);
extern "C" void fn_801E0DB8(void* param_1, void* param_2, void* param_3, s32 param_4, s32 param_5);
extern "C" void fn_80064D9C(void);
extern "C" void fn_80064D40(void);
extern "C" s32 fn_800183AC(void* param_1, void* param_2, s32 param_3);
extern "C" s32 fn_8008B4E4(void* param_1);
extern "C" void fn_8015AB1C(void* ptr);
extern "C" void fn_8008AF98(void);
extern "C" void fn_8008AE90(void) {
    fn_8008AF98();
}

extern "C" s32 fn_8008AEB0(u8* param_1);
extern "C" void fn_8008BC64(u8* param_1) {
    fn_8008AEB0(param_1);
}

extern "C" void fn_8008BA14(void* param);
extern s32 mDoHIO_createChild(void* param1, void* param2, void* param3);
extern void fn_800636F4(void* param1, void* param2, s32 size);
extern void mDoHIO_deleteChild(void* param);
extern u8 lbl_802FCE90;
extern u8 lbl_802FCE94;
extern f32 lbl_80300A54;
extern s8 lbl_802C5394[];
extern u8 g_mDoHIO_root[];
extern u32 lbl_80284940[];
extern u8 lbl_802B7CA0[];
extern "C" s32 fn_8008B4E4(void* param_1);
extern u8 lbl_802FCE9C;
extern u8 lbl_802FCEA0;
extern f32 lbl_80300A50;
extern char lbl_802848B0[];
extern char lbl_8028494C[];
extern "C" void* fn_800638A4(void*, void*, void*, s32);
extern "C" void* JUTAssertion_getSDevice(void);
extern "C" void JUTAssertion_showAssert_f(void*, char*, s32, void*, void*, ...);
extern "C" void fn_80007AB8(char*, s32, void*, ...);
extern "C" s32 fn_8000DE00(void*, void*, void*, s32, s32, s32, s32, f32);
extern "C" s32 fn_8008B4E4(void* param_1)
{
    f32 f0 = lbl_80300A54;
    *((u8*)param_1 + 0x2b7) = 0;
    lbl_802FCE90 = 1;
    f32 f2 = *((f32*)((u8*)param_1 + 0x130));
    f32 f1 = *((f32*)((u8*)param_1 + 0x128));
    *((f32*)((u8*)param_1 + 0x2a4)) = f1;
    *((f32*)((u8*)param_1 + 0x2a8)) = f0;
    *((f32*)((u8*)param_1 + 0x2ac)) = f2;
    fn_8008BA14(param_1);
    
    s8* ptr = &lbl_802C5394[0];
    if (ptr[4] < 0) {
        u8* p1 = &g_mDoHIO_root[4];
        u32* p2 = &lbl_80284940[0];
        s32 res = mDoHIO_createChild(p1, p2, ptr);
        ptr[4] = (s8)res;
    }
    ((u32*)ptr)[2]++;
    return 4;
}

extern "C" void J3DMaterialTable_removeTexMtxAnimator(void*, void*);
extern "C" void fn_8000EBB8(void*);
extern "C" void fn_80041268(void*, void*, int);
extern "C" void fn_800612EC(void*, int, void*, int, f32, f32);
extern "C" void fn_801A7D0C(void*, void*);
extern "C" void mDoExt_McaMorf_updateDL(void*);
extern "C" void mDoExt_btkAnm_entry(void*, void*, f32);
extern u8 g_j3dSys[];
extern u8 lbl_802C01B4[];
extern f32 lbl_802FEE90;
extern f32 lbl_802FEF5C;
extern s16 lbl_802FF04C[3];
extern f32 lbl_80300A58;
extern f32 lbl_80300A5C;
extern f32 lbl_80300A60;
#pragma push
#pragma use_lmw_stmw off
extern "C" s32 fn_8008B580(u8* actor) {
    *(u32*)(g_j3dSys + 0x48) = *(u32*)(lbl_802B7CA0 + 0x142c);
    *(u32*)(g_j3dSys + 0x4c) = *(u32*)(lbl_802B7CA0 + 0x1430);
    if (!((u8*)lbl_802C5394)[0x26]) {
        fn_800612EC(lbl_802B7CA0 + 0x16dc, 0, actor + 0x128, 0,
                    lbl_80300A58 + *(f32*)(lbl_802C01B4 + 0x9c), lbl_80300A5C);
        f32 one;
        f32 zero = lbl_80300A5C;
        one = lbl_80300A50;
        u8* data = *(u8**)(*(u8**)((*(u8**)(actor + 0x24c)) + 4) + 4);
        u8* material;
        u8* view = lbl_802B7CA0 + 0x175c;
        for (int i = 0; i < 6; i++) {
            material = (*(u8***)(data + 0x60))[(u16)(s8)actor[0x2b0 + i]];
            u8* tev = *(u8**)(material + 0x2c);
            u8* color = (u8*)((J3DTevBlock*)tev)->getTevKColor(3);
            color[3] = (int)lbl_802FEE90;
            u8* tex = *(u8**)(material + 0x28);
            u8* mtx = (u8*)((J3DTexGenBlock*)tex)->getTexMtx(1);
            *(f32*)(mtx + 0x4) = zero;
            *(f32*)(mtx + 0x8) = zero;
            *(f32*)(mtx + 0xc) = zero;
            *(f32*)(mtx + 0x10) = one;
            *(f32*)(mtx + 0x14) = one;
            *(f32*)(mtx + 0x1c) = zero;
            *(f32*)(mtx + 0x20) = zero;
            *(s16*)(mtx + 0x18) = 0;
            fn_801A7D0C(mtx, view);
        }
        fn_80041268(*(u8**)((*(u8**)(actor + 0x24c)) + 4), actor + 0x180, 3);
        mDoExt_McaMorf_updateDL((*(u8**)(actor + 0x24c)));
        fn_80041268((*(u8**)(actor + 0x258)), actor + 0x180, 2);
        u8* mat = **(u8***)(*(u8**)((*(u8**)(actor + 0x258)) + 4) + 0x60);
        u8* tev = *(u8**)(mat + 0x2c);
        s16* color = (s16*)((J3DTevBlock*)tev)->getTevColor(0);
        color[0] = lbl_802FF04C[0];
        color[1] = lbl_802FF04C[1];
        color[2] = lbl_802FF04C[2];
        mDoExt_btkAnm_entry(actor + 0x274, *(u8**)((*(u8**)(actor + 0x258)) + 4) + 0x58, *(f32*)((*(u8**)(actor + 0x278)) + 0x10));
        fn_8000EBB8((*(u8**)(actor + 0x258)));
        fn_80041268((*(u8**)(actor + 0x254)), actor + 0x180, 5);
        fn_8000EBB8((*(u8**)(actor + 0x254)));
        s8 alpha = (s8)(lbl_80300A60 * (lbl_80300A50 - lbl_802FEF5C));
        u8* model = actor;
        u8* anim = actor;
        for (int i = 0; i < 3; i++, model += 4, anim += 12) {
            mat = **(u8***)(*(u8**)((*(u8**)(model + 0x25c)) + 4) + 0x60);
            tev = *(u8**)(mat + 0x2c);
            ((s8*)((J3DTevBlock*)tev)->getTevKColor(2))[3] = alpha;
            mDoExt_btkAnm_entry(anim + 0x280, *(u8**)((*(u8**)(model + 0x25c)) + 4) + 0x58, *(f32*)((*(u8**)(anim + 0x284)) + 0x10));
            fn_8000EBB8((*(u8**)(model + 0x25c)));
        }
    }
    fn_80041268((*(u8**)(actor + 0x250)), actor + 0x180, 1);
    mDoExt_btkAnm_entry(actor + 0x268, *(u8**)((*(u8**)(actor + 0x250)) + 4) + 0x58, *(f32*)((*(u8**)(actor + 0x26c)) + 0x10));
    fn_8000EBB8((*(u8**)(actor + 0x250)));
    J3DMaterialTable_removeTexMtxAnimator(*(u8**)((*(u8**)(actor + 0x250)) + 4) + 0x58, (*(u8**)(actor + 0x270)));
    *(u32*)(g_j3dSys + 0x48) = *(u32*)(lbl_802B7CA0 + 0x1434);
    *(u32*)(g_j3dSys + 0x4c) = *(u32*)(lbl_802B7CA0 + 0x1438);
    return 1;
}
#pragma pop

extern "C" BOOL fn_8008B888(void* param_1, void* param_2, void* param_3, void* param_4)
{
    void* iVar1;
    void* uVar2;

    iVar1 = fn_800638A4(&lbl_802FCE94, param_4, (u8*)lbl_802B7CA0 + 0x2200, 0x40);
    if (iVar1 == NULL) {
        uVar2 = JUTAssertion_getSDevice();
        JUTAssertion_showAssert_f(uVar2, lbl_802848B0, 0x212, &lbl_802FCE9C, lbl_8028494C);
        fn_80007AB8(lbl_802848B0, 0x212, &lbl_802FCEA0);
    }
    if (fn_8000DE00(param_2, (u8*)param_3 + 0x58, iVar1, 1, 2, 0, -1, lbl_80300A50) == 0) {
        return FALSE;
    }
    return TRUE;
}

extern u8 g_mDoMtx_stack_now[];
extern u8 lbl_802BF4C4[];
extern f32 lbl_80300A48;
extern "C" void fn_801C61AC(void*, f32, f32, f32);
extern "C" void fn_8000CB28(void*, s16);
extern "C" void fn_801C5D74(void*, void*);
extern "C" void fn_8008BA14(void* param) {
    u8* model;
    fn_801C61AC(g_mDoMtx_stack_now, *(f32*)((u8*)param + 0x128), *(f32*)((u8*)param + 0x12c), *(f32*)((u8*)param + 0x130));
    fn_8000CB28(g_mDoMtx_stack_now, *(s16*)((u8*)param + 0x136));
    model = *(u8**)(*(u8**)((u8*)param + 0x24c) + 4);
    *(f32*)(model + 0x18) = *(f32*)((u8*)param + 0x144);
    *(f32*)(model + 0x1c) = *(f32*)((u8*)param + 0x148);
    *(f32*)(model + 0x20) = *(f32*)((u8*)param + 0x14c);
    fn_801C5D74(g_mDoMtx_stack_now, *(u8**)(*(u8**)((u8*)param + 0x24c) + 4) + 0x24);
    fn_801C61AC(g_mDoMtx_stack_now, *(f32*)((u8*)param + 0x128), *(f32*)((u8*)param + 0x12c) + *(f32*)(lbl_802C5394 + 0xc), *(f32*)((u8*)param + 0x130));
    fn_8000CB28(g_mDoMtx_stack_now, *(s16*)((u8*)param + 0x136) - 0x8000);
    fn_801C5D74(g_mDoMtx_stack_now, *(u8**)((u8*)param + 0x254) + 0x24);
    fn_801C61AC(g_mDoMtx_stack_now, *(f32*)((u8*)param + 0x128), *(f32*)((u8*)param + 0x12c) + *(f32*)(lbl_802C5394 + 0x10), *(f32*)((u8*)param + 0x130));
    fn_8000CB28(g_mDoMtx_stack_now, *(s16*)((u8*)param + 0x136) - 0x8000);
    fn_801C5D74(g_mDoMtx_stack_now, *(u8**)((u8*)param + 0x258) + 0x24);
    volatile f32 scale[3];
    scale[1] = lbl_80300A50;
    f32 height = lbl_80300A48;
    *(f32*)((u8*)param + 0x2a8) = *(f32*)(lbl_802BF4C4 + 0x94);
    f32 width = *(f32*)(lbl_802BF4C4 + 0x98);
    scale[0] = width;
    model = *(u8**)((u8*)param + 0x250);
    scale[2] = width;
    *(f32*)(model + 0x18) = *(f32*)((u8*)param + 0x144);
    *(f32*)(model + 0x1c) = *(f32*)((u8*)param + 0x148);
    *(f32*)(model + 0x20) = *(f32*)((u8*)param + 0x14c);
    fn_801C61AC(g_mDoMtx_stack_now, *(f32*)((u8*)param + 0x128), height + *(f32*)((u8*)param + 0x12c), *(f32*)((u8*)param + 0x130));
    fn_8000CB28(g_mDoMtx_stack_now, *(s16*)((u8*)param + 0x136) - 0x8000);
    fn_801C5D74(g_mDoMtx_stack_now, *(u8**)((u8*)param + 0x250) + 0x24);
    fn_801C61AC(g_mDoMtx_stack_now, *(f32*)((u8*)param + 0x128), *(f32*)((u8*)param + 0x12c), *(f32*)((u8*)param + 0x130) - lbl_80300A48);
    fn_8000CB28(g_mDoMtx_stack_now, *(s16*)((u8*)param + 0x136));
    for (int i = 0; i < 3; ++i) {
        model = *(u8**)((u8*)param + i * 4 + 0x25c);
        *(f32*)(model + 0x18) = *(f32*)((u8*)param + 0x144);
        *(f32*)(model + 0x1c) = *(f32*)((u8*)param + 0x148);
        *(f32*)(model + 0x20) = *(f32*)((u8*)param + 0x14c);
        fn_801C5D74(g_mDoMtx_stack_now, *(u8**)((u8*)param + i * 4 + 0x25c) + 0x24);
    }
}

extern "C" s32 fn_8008BC84(void)
{
    void* addr = (u8*)lbl_802B7CA0 + 0x2200;
    fn_800636F4(&lbl_802FCE94, addr, 0x40);

    s8* ptr = &lbl_802C5394[0];
    s8 flag = ptr[4];
    if (flag >= 0) {
        u32 count = *((u32*)(ptr + 8)) - 1;
        *((u32*)(ptr + 8)) = count;
        if (count == 0) {
            mDoHIO_deleteChild(&g_mDoHIO_root[4]);
            ptr[4] = -1;
        }
    }
    return 1;
}

extern "C" void fn_8008B95C(void);
extern "C" void fn_8008BD00(void) {
    fn_8008B95C();
}

extern "C" s32 fn_8008B580(u8*);
extern "C" s32 fn_8008BD20(u8* actor) {
    return fn_8008B580(actor);
}

extern "C" BOOL fn_8008BD40()
{
	return TRUE;
}

extern "C" void* fn_8008BD48(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80284A14;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}
