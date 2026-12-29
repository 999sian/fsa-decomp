#include "types.h"
// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x80086930-0x8008729c (9 functions). split_file divides it into the game's real files.

extern void* lbl_80283C78[];
extern u8 lbl_802B7CA0[];
extern u8 lbl_80283B28[];
extern u8 g_mDoHIO_root[];
extern u8 lbl_802C5364[];
extern f32 lbl_803009B0;
extern "C" void fn_800636F4(void*, void*, s32);
extern "C" void* fn_800638A4(void*, s32, void*, s32);
extern "C" void mDoHIO_deleteChild(void*);
extern "C" s32 fn_8000E124(void*, void*, void*, s32, s32, s32, s32, f32);
extern "C" void fn_8015AB1C(void* ptr);
extern "C" BOOL fn_80086950(u8*);
extern u32 lbl_802C5278[];
extern "C" void fn_8000DDAC(void*, void*, s32);
extern "C" void fn_8000EBB8(void*);
extern "C" void fn_801AFE98(void*, void*);
extern "C" void mDoExt_McaMorf_updateDL(void*);
extern "C" void mDoExt_brkAnm_entry(void*, void*, f32);
extern "C" void J3DMaterialTable_removeTevRegAnimator(void*, void*);
// mDoExt_brkAnm
struct NaviBrkAnm {
    void* vtable;
    void* frameCtrl;
    void* anm;
};

// An actor with 24 small models and one big one, each with its own colour animation
struct NaviLampActor {
    u8 unk_0x000[0xF8];
    u32 condition; // fopAcCnd_*, 8: constructed
    u8 unk_0x0FC[0x148];
    u8 phase[8];
    void* models[24];
    void* anims[24];
    NaviBrkAnm brkAnms[24];
    s16 unk_0x42C[24];
    void* mainModel;
    NaviBrkAnm mainBrkAnm;

    inline void initAngles();
};

extern "C" BOOL fn_80086930(u8* self) {
    return fn_80086950(self);
}

extern u8 lbl_802FCC90;
extern u8 lbl_802FCC94;
extern u8 lbl_802FCC9C;
extern "C" void* JUTAssertion_getSDevice();
extern "C" void JUTAssertion_showAssert_f(void*, void*, int, void*, ...);
extern "C" void OSPanic(void*, int, void*, ...);
extern "C" void* fn_80011CF4(void*, u32, u32);
extern "C" BOOL fn_8000DABC(void*, void*, void*, s32, s32, s32, s32, f32);
extern "C" BOOL fn_80086B88(u8*, s32);
#pragma use_lmw_stmw off
extern "C" BOOL fn_80086950(u8* self) {
    void* mainData;
    int i;
    u8* str = lbl_80283B28;
    u8* data = (u8*)fn_800638A4(str + 0, 6, lbl_802B7CA0 + 0x2200, 0x40);
    if (!data) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), str + 0x10, 209, &lbl_802FCC90, str + 0x24);
        OSPanic(str + 0x10, 209, &lbl_802FCC94);
    }
    NaviLampActor* actor = (NaviLampActor*)self;
    for (i = 0; i < 24; ++i) {
        actor->models[i] = fn_80011CF4(data, 0, 0x11020022);
        if (!actor->models[i]) {
            JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), str + 0x10, 217, &lbl_802FCC90, str + 0x34);
            OSPanic(str + 0x10, 217, &lbl_802FCC94);
        }
        actor->anims[i] = fn_800638A4(str + 0, 12, lbl_802B7CA0 + 0x2200, 0x40);
        if (!actor->anims[i]) {
            JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), str + 0x10, 220, &lbl_802FCC90, str + 0x48);
            OSPanic(str + 0x10, 220, &lbl_802FCC94);
        }
        if (!fn_8000DABC(&actor->brkAnms[i], data + 0x58, actor->anims[i], 1, 2, 0, -1, lbl_803009B0)) {
            return FALSE;
        }
    }
    mainData = fn_800638A4(str + 0, 5, lbl_802B7CA0 + 0x2200, 0x40);
    if (!mainData) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), str + 0x10, 237, &lbl_802FCC90, str + 0x24);
        OSPanic(str + 0x10, 237, &lbl_802FCC94);
    }
    actor->mainModel = fn_80011CF4(mainData, 0, 0x11000022);
    if (!fn_80086B88(self, 9)) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), str + 0x10, 246, &lbl_802FCC90, &lbl_802FCC9C);
        OSPanic(str + 0x10, 246, &lbl_802FCC94);
    }
    return TRUE;
}
#pragma use_lmw_stmw reset
inline void NaviLampActor::initAngles() {
    for (s32 i = 0; i < 24; i++) {
        if (lbl_802C5278[i + 0x18] & 2) {
            unk_0x42C[i] = 0;
        } else {
            unk_0x42C[i] = -0x8000;
        }
    }
}

extern "C" BOOL fn_80086B88(u8* self, s32 arg1)
{
	u8* obj = *(u8**)(*(u8**)(self + 0x45c) + 4);
	void* res = fn_800638A4(lbl_80283B28, arg1, lbl_802B7CA0 + 0x2200, 0x40);
	if (res == NULL) {
		return FALSE;
	}
	return fn_8000E124(self + 0x460, obj + 0x58, res, 1, 2, 0, -1, lbl_803009B0) != 0;
}

extern "C" s32 fn_80020EA4(void*, void*);
extern "C" void fn_800175B8(void*);
extern "C" void fn_80064CBC(void);
extern "C" void fn_80064D18(void);
extern "C" void fn_801E0DB8(void*, void*, void*, u32, u32);
extern "C" u8 fn_800183AC(void*, void*, s32);
extern "C" u8 mDoHIO_createChild(void*, void*, void*);
extern void* lbl_8027F6DC[];
extern void* lbl_8027FCD0[];
extern u8 lbl_80283B84[];
extern f32 lbl_803009B4;
extern "C" s32 fn_80086C1C(NaviLampActor* self) {
    s32 phase = fn_80020EA4(self->phase, lbl_80283B28);
    if (phase == 4) {
        if (!(self->condition & 8)) {
            if (self != NULL) {
                fn_800175B8(self);
                fn_801E0DB8(self->brkAnms, (void*)fn_80064D18, (void*)fn_80064CBC, sizeof(NaviBrkAnm), 24);
                self->mainBrkAnm.vtable = lbl_8027F6DC;
                self->mainBrkAnm.frameCtrl = NULL;
                self->mainBrkAnm.vtable = lbl_8027FCD0;
                self->mainBrkAnm.anm = NULL;
            }
            self->condition |= 8;
        }
        if (fn_800183AC(self, (void*)fn_80086930, 0)) {
            self->initAngles();
            *(f32*)((u8*)self->mainBrkAnm.frameCtrl + 0x10) = lbl_803009B4;
            u8* hio = lbl_802C5364;
            if (*(s8*)(hio + 4) < 0) {
                *(s8*)(hio + 4) = mDoHIO_createChild(g_mDoHIO_root + 4, lbl_80283B84, hio);
            }
            ++*(s32*)(lbl_802C5364 + 8);
            return 4;
        }
        return 5;
    }
    return phase;
}

extern "C" BOOL fn_80086E18()
{
	fn_800636F4(lbl_80283B28, lbl_802B7CA0 + 0x2200, 0x40);
	u8* p = lbl_802C5364;
	if (*(s8*)(p + 4) >= 0) {
		if (--*(s32*)(p + 8) == 0) {
			mDoHIO_deleteChild(g_mDoHIO_root + 4);
			*(s8*)((unsigned)p + 4) = -1;
		}
	}
	return TRUE;
}

extern u8 g_mDoMtx_stack_now[];
extern f32 lbl_803009C0, lbl_803009C4, lbl_803009C8, lbl_803009CC;
extern "C" void fn_801C61AC(void*, f32, f32, f32);
extern "C" void fn_8000CB28(void*, s16);
extern "C" void fn_801C5D74(void*, void*);
#pragma fp_contract off
#pragma use_lmw_stmw off
extern "C" s32 fn_80086E98(u8* self) {
    for (int i = 0; i < 24; i++) {
        *(f32*)(*(u8**)(self + 0x310 + i * 12) + 16) = (s32)lbl_802C5278[i];
        s16& angle = *(s16*)(self + 0x42C + i * 2);
        if (lbl_802C5278[i + 24] & 2) {
            if ((u16)angle != 0) {
                angle -= 0x1000;
                if (angle < 0) angle = 0;
            }
        } else if ((u16)angle < 0x8000) {
            angle += 0x1000;
            if ((u16)angle > 0x8000) angle = -0x8000;
        }
    }
    *(f32*)(*(u8**)(self + 0x464) + 16) = (s32)lbl_802C5278[51];
    f32 spacing = lbl_803009C0;
    f32 offset = lbl_803009C4;
    f32 height = lbl_803009C8;
    for (int i = 0; i < 24; ++i) {
        f32* model = *(f32**)(self + 0x24C + i * 4);
        model[6] = *(f32*)(self + 0x144);
        model[7] = *(f32*)(self + 0x148);
        model[8] = *(f32*)(self + 0x14C);
        fn_801C61AC(g_mDoMtx_stack_now, spacing * (i % 6) - offset,
                    height - (i / 6) * 30, lbl_803009CC);
        fn_8000CB28(g_mDoMtx_stack_now, *(s16*)(self + 0x42C + i * 2));
        fn_801C5D74(g_mDoMtx_stack_now, *(u8**)(self + 0x24C + i * 4) + 0x24);
    }
    {
        f32* model = *(f32**)(self + 0x45C);
        model[6] = *(f32*)(self + 0x144);
        model[7] = *(f32*)(self + 0x148);
        model[8] = *(f32*)(self + 0x14C);
        fn_801C61AC(g_mDoMtx_stack_now, lbl_803009C0 * (s32)lbl_802C5278[48] - lbl_803009C4,
                    lbl_803009C8 - (s32)lbl_802C5278[49] * 30, lbl_803009CC);
        fn_801C5D74(g_mDoMtx_stack_now, *(u8**)(self + 0x45C) + 0x24);
    }
    return 1;
}
extern "C" int fn_80087160(u8* param_1) {
    s32 i;
    u8* obj;
    u32* flag = lbl_802C5278;
    u8* p2 = param_1;
    u8* p1 = param_1;
    for (i = 0; i < 0x18; i++) {
        if ((flag[0x18] & 1) == 0) {
            obj = *(u8**)(*(u8**)(p1 + 0x24c) + 4);
            fn_8000DDAC(p2 + 0x30c, obj + 0x58, (s32)*(f32*)(*(u8**)(p2 + 0x310) + 0x10));
            fn_8000EBB8(*(void**)(p1 + 0x24c));
            fn_801AFE98(obj + 0x58, *(void**)(p2 + 0x314));
        }
        p1 += 4;
        p2 += 12;
        flag++;
    }
    if (lbl_802C5278[50] & 1) {
        obj = *(u8**)(*(u8**)(param_1 + 0x45c) + 4);
        mDoExt_brkAnm_entry(param_1 + 0x460, obj + 0x58, *(f32*)(*(u8**)(param_1 + 0x464) + 0x10));
        fn_8000EBB8(*(void**)(param_1 + 0x45c));
        J3DMaterialTable_removeTevRegAnimator(obj + 0x58, *(void**)(param_1 + 0x468));
    }
    return 1;
}
#pragma use_lmw_stmw reset
extern "C" BOOL fn_8008724C()
{
	return TRUE;
}

extern "C" void* fn_80087254(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80283C78;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}
