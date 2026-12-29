#include "types.h"

struct NaviDisplay {
    virtual void beginRender();
    virtual void endRender();
    u32 flags;
    u8 color[4];
};
extern NaviDisplay* JFWDisplay_sManager;
extern u32 lbl_802FB7A4;
extern u8 g_j3dSys[];
extern char lbl_80205728[];
extern u8 lbl_80298574[], lbl_80298520[];
extern f32 lbl_802FFC78, lbl_802FFCB0, lbl_802FFCB4, lbl_802FFCB8, lbl_802FFCBC;
extern "C" void* fn_801148BC(s32, s32);
extern u8* lbl_802FB9B8;
extern u8 lbl_802FB9BC[4];
extern char lbl_80205548[];
extern char lbl_80205560[];
extern "C" s32 fn_80019DF0(void*);
extern "C" s32 fn_8001A1C8(void*);
extern "C" s32 fn_8001C9FC(void*);
extern "C" void* JUTAssertion_getSDevice(void);
extern "C" void JUTAssertion_setWarningMessage_f(void*, const char*, int, void*, void*, ...);
extern void* l_fpcLy_CurrentLayer;
extern "C" int fn_80115564(void*);
#include "Navi/SSystem/c_tag.h"
#include "Navi/f_pc/f_pc_base.h"
#include "sdk/Dolphin/vec.h"
extern "C" int fn_8001A24C(void* param_1);
extern "C" s32 fn_8001AB70(void* p);
extern "C" void fn_80019918(s32 param_1);
extern "C" void* fn_8001D630(void* param_1, void* param_2);
extern "C" int fn_8001C2C0(void* param_1);
extern "C" s32 fn_8001AB1C(void* tag, void* data);
extern "C" void fn_8001AAD4(void* tag, int no);
extern "C" void* fn_80115590(void*);
extern u8 lbl_802B4C10[];
extern "C" void* fn_80019D4C(u8* p, s16 a, u16 b);
extern "C" unsigned int fn_8001BBCC(int param_1);
extern "C" s32 fn_8001ABBC(void* param_1);
extern "C" int fn_8006347C(void*, void*, int, const char*, int, int);
extern "C" void* mDoDvdThd_mountXArchive_create(void*, int, int);
extern u8 lbl_802B7CA0[];
extern const char lbl_802061AC[];
typedef struct {
    u8 r, g, b, a;
} NaviColor;
struct NaviLayer;
// Links a process into one of its layer's lists: layer_management_tag_class, with this file's NaviLayer.
typedef struct NaviLayerTag {
    create_tag_class tag;
    NaviLayer* layer;
    u16 list;  // which of the layer's lists, 0xFFFF when not queued
    u16 index; // place in that list, 0xFFFF when not queued
} NaviLayerTag, fn_8001C88C_tag;
extern "C" fn_8001C88C_tag l_fpcLyTg_ClearTag;

struct Quat4 {
    f32 x, y, z, w;
    Quat4(const Vec& v, f32 w_) : x(v.x), y(v.y), z(v.z), w(w_) {}
};

extern "C" s32 fn_8001D5F4(void*, void*);

extern "C" s32 fn_8001D5B8(void*, void*);
extern "C" void fn_8001AAFC(void*);
extern "C" void fn_8001D66C(void*, void*);
extern "C" void fn_800126C4(void*);
extern "C" void fn_8001A950(void);
extern "C" void fn_8001A99C(void*, void*);
extern "C" void fn_8001A970(void*);
extern u8 g_mDoHIO_root[];
extern "C" int fn_800636A0(void*, void*, int);
extern "C" unsigned int fn_8001C554(void*, int*);
extern "C" void* fn_8001E8B4(void* param_1, u32* param_2);
extern u8 lbl_802B7CA0[];
// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x80019470-0x80021014 (291 functions). split_file divides it into the game's real files.

extern "C" void fn_8015AB1C(void*);
extern "C" void fn_8001C2E4(void*, void*);
extern "C" void fn_801155E0(void*, int);
extern "C" void* fn_8001D630(void*, void*);
extern void* g_fpcNd_type;
extern "C" int fn_80115178(void*, void*, void*);
extern "C" void fn_8011580C(void);
extern char lbl_802FB9D8;
extern "C" void cTg_AdditionToTree__FP21node_lists_tree_classiP16create_tag_class(void*, int, void*);
extern u32 lbl_802FBA08;
extern "C" void* fn_8001AC84(void*);
extern s8 lbl_802FEC10;
extern s32 lbl_802FEC0C;
extern s8 lbl_802FEC18;
extern s32 lbl_802FEC14;
extern "C" void* fn_8001C010(void);
extern "C" void fn_8001BFE0(void*);
extern "C" void fn_8001BEA4(void*);
extern "C" u32 fn_8001F26C(u32, s16, u32, void*, u32);
extern "C" void fn_8001C008(void*);
extern "C" s32 fn_8001B9CC(void*);
extern "C" BOOL fn_8001BF80(void*);
extern "C" s32 fn_8001EB7C(void*, u8);
extern "C" int fn_8002689C();
extern "C" s32 fpcLnTg_ToQueue(void*, s32);
extern "C" s32 fpcLyTg_QueueTo(void*);
extern "C" s32 cTg_IsUse__FP16create_tag_class(void*);
extern "C" void fn_8001C454(void*, int, int);
extern "C" void fn_8001EDEC(void*, void*, void*, void*, void*);
extern "C" void fn_8001C930(void);
extern "C" void* fpcMtd_Method(void*, void*);
extern "C" s32 fn_8001D57C(void*, void*);
extern "C" BOOL fpcBs_Is_JustOfType(void*, void*);
extern "C" BOOL fn_8001BFBC(void*);
extern "C" void* fn_8001C518(void*, void*, void*);
extern "C" void __unregister_fragment(int);
extern "C" void cTg_Addition__FP15node_list_classP16create_tag_class(void*, void*);
extern "C" void fn_80019470(f32* d, const Vec* s, f32 w) {
    f32 x = s->x;
    f32 y = s->y;
    d[0] = x;
    x = s->z;
    d[1] = y;
    d[2] = x;
    d[3] = w;
}

extern "C" void fn_80019490(f32* d, const f32* s) {
    f32 x = s[0];
    f32 y = s[1];
    d[0] = x;
    f32 z = s[2];
    d[1] = y;
    f32 w = s[3];
    d[2] = z;
    f32 v = s[4];
    d[3] = w;
    f32 u = s[5];
    d[4] = v;
    d[5] = u;
}

extern "C" void fn_800194C4(f32* d, const f32* a, const f32* b) {
    f32 y = a[1];
    f32 x = a[0];
    d[0] = x;
    f32 z = a[2];
    d[1] = y;
    f32 by = b[1];
    d[2] = z;
    f32 bx = b[0];
    d[3] = bx;
    f32 bz = b[2];
    d[4] = by;
    d[5] = bz;
}

extern "C" void* fn_800194F8(void* ptr, s16 param_2) {
    if (ptr != nullptr && param_2 > 0) {
        fn_8015AB1C(ptr);
    }
    return ptr;
}

extern "C" void fn_80019534(void* param_1) {
    fn_8001C2E4(*(void**)((u8*)param_1 + 0x224), param_1);
}

extern "C" void fn_8001955C(void* param_1) {
    fn_8001D57C(*(void**)((u8*)param_1 + 0x224), param_1);
}

extern "C" s32 fn_80019584(void* param_1) {
    s32 iVar1;
    iVar1 = fn_8001D5B8(*(void**)((u8*)param_1 + 0x224), param_1);
    if (iVar1 == 1) {
        fn_8001AAFC((u8*)param_1 + 0x210);
    }
    return iVar1;
}

extern "C" s32 fn_800195D8(void* param_1) {
    s32 iVar1;
    iVar1 = fn_8001D5F4(*(void**)((u8*)param_1 + 0x224), param_1);
    if (iVar1 == 1) {
        fn_8001AAFC((u8*)param_1 + 0x210);
    }
    return iVar1;
}

extern "C" s32 fn_8001962C(u8* param_1) {
    s32 var_r30;
    u8* var_r31 = param_1;
    if (*(s8*)(var_r31 + 0xc) == 0) {
        *(u32*)(var_r31 + 0x224) = *(u32*)(*(u8**)(var_r31 + 0x10) + 0x3c);
        fn_8001AB1C(var_r31 + 0x210, var_r31);
        if (*(u32*)(var_r31 + 0xac) != 0) {
            *(u32*)(var_r31 + 0xb0) = **(u32**)(var_r31 + 0xac);
        }
    }
    var_r30 = (int)fn_8001D630(*(void**)(var_r31 + 0x224), var_r31);
    if (var_r30 == 4) {
        s16 var_r4 = (s16)fn_8001C2C0(var_r31);
        fn_8001AAD4(var_r31 + 0x210, var_r4);
    }
    return var_r30;
}

extern s32 lbl_802B4C00[];
extern f32 lbl_802C5C94[];
extern "C" s32 fn_800196C4(s32 a, s16 b, s32 c, f32* d) {
    f32* p = (f32*)((void* (*)(s32, s32))fn_801148BC)(-4, 0x18);
    s32 ret;

    if (p == 0) {
        ret = -1;
    } else {
        if (d != 0) {
            p[1] = d[0];
            p[2] = d[1];
            p[3] = d[2];
        } else {
            p[1] = lbl_802C5C94[0];
            p[2] = lbl_802C5C94[1];
            p[3] = lbl_802C5C94[2];
        }
        *(s32*)p = c;
        ret = fn_8001F26C((u32)fn_8001C010(), b, 0, 0, (u32)p);
    }
    lbl_802B4C00[a] = ret;
    return lbl_802B4C00[a];
}

#pragma dont_inline reset
extern "C" void fn_8001978C(void) {
}

extern "C" void fn_80019790(void) {
}

extern "C" void fn_80019794(void* param_1) {
    fn_8001C2E4(*(void**)((u8*)param_1 + 0xc0), param_1);
}

extern "C" void fn_800197BC(void* param_1) {
    fn_8001D57C(*(void**)((u8*)param_1 + 0xc0), param_1);
}

extern "C" s32 fn_8001D5B8(void*, void*);
extern "C" void fn_8001AAFC(void*);
extern "C" void fn_800197E4(void* param_1) {
    fn_8001D5B8(*(void**)((u8*)param_1 + 0xc0), param_1);
}

extern "C" s32 fn_8001D5F4(void*, void*);
extern "C" void fn_8001980C(void* param_1) {
    fn_8001D5F4(*(void**)((u8*)param_1 + 0xc0), param_1);
}

extern "C" void fn_80019834(void* param_1) {
    void* self = param_1;
    void* iVar1;
    
    if (*(s8*)((u8*)self + 0xc) == 0) {
        iVar1 = *(void**)((u8*)self + 0x10);
        fn_801155E0((u8*)self + 0xc4, 1);
        *(void**)((u8*)self + 0xc0) = *(void**)((u8*)iVar1 + 0x24);
        *(s32*)((u8*)self + 0xc8) = -1;
    }
    fn_8001D630(*(void**)((u8*)self + 0xc0), self);
}

extern "C" s32 fn_8001989C(void) {
    if (lbl_802FB9B8 != NULL) {
        return fn_8001ABBC((void*)fn_8001BBCC(*(int*)(*(u8**)(lbl_802FB9B8 + 0x20) + 0xc8)));
    }
    return 0;
}

extern "C" s32 fn_800198DC(u8* self) {
    return (*(u8*)(self + 0xc4) & 0x3f) == 2;
}

extern "C" void fn_800198F4(u8* self) {
    fn_80115590(self + 0xc4);
}

extern "C" void fn_80019918(s32 param_1) {
    if (lbl_802FB9B8 != NULL) {
        *(s32*)(*(u8**)(lbl_802FB9B8 + 0x20) + 0xc8) = param_1;
    }
}

extern "C" s32 fn_80019930(void) {
    if (lbl_802FB9B8 != NULL) {
        return *(s32*)(lbl_802FB9B8 + 8);
    }
    return 0;
}

#pragma dont_inline on
extern "C" s32 fn_8001994C(void) {
    if (lbl_802FB9B8 != NULL) {
        return fn_80115564(lbl_802FB9B8);
    }
    return 0;
}

extern "C" s32 fn_80019980(void) {
    if (lbl_802FB9B8 != NULL && *(u16*)(lbl_802FB9B8 + 4) == 1) {
        return 1;
    }
    return 0;
}

extern "C" s32 fn_800199A8(void) {
    if (lbl_802FB9B8 != NULL) {
        return fn_8001A24C(lbl_802FB9B8);
    }
    return 0;
}

extern "C" s32 fn_800199DC(s16 param_1, u16 param_2) {
    s32 r;
    if (lbl_802FB9B8 == NULL) {
        r = (s32)fn_80019D4C(lbl_802B4C10, param_1, param_2);
        lbl_802FB9B8 = (u8*)r;
    } else {
        r = 0;
    }
    return r;
}

extern "C" void fn_80019A24(void) {
    if (lbl_802FB9B8 != NULL) {
        s32 iVar1 = fn_80019DF0(lbl_802FB9B8);
        switch (iVar1) {
        case 3:
        case 4:
        case 5:
            lbl_802FB9B8 = NULL;
            break;
        }
    }
}

extern "C" s32 fn_80019A6C(void) {
    s32 iVar1;
    void* uVar2;
    if (lbl_802FB9B8 == NULL) {
        return 1;
    }
    iVar1 = fn_8001A1C8(lbl_802FB9B8);
    if (iVar1 == 1) {
        lbl_802FB9B8 = NULL;
        uVar2 = JUTAssertion_getSDevice();
        JUTAssertion_setWarningMessage_f(uVar2, lbl_80205548, 0x14b, lbl_802FB9BC, lbl_80205560);
        return 1;
    }
    return 0;
}

#pragma dont_inline reset

extern "C" void fn_80019AE0(void) {
}

extern "C" s32 fn_80019AE4(void* param_1) {
    s32 iVar1 = fn_8001C9FC(*(void**)((u8*)param_1 + 0x20));
    if (iVar1 == 1) {
        *(u32*)((u8*)param_1 + 0x20) = 0;
        *(u16*)((u8*)param_1 + 0x4) = 0;
        *(u16*)((u8*)param_1 + 0x6) = 0;
        *(u32*)((u8*)param_1 + 0x8) = 0;
        *(u32*)((u8*)param_1 + 0xc) = 0;
        return 2;
    }
    return 0;
}

extern "C" s32 fn_80019B40(void* param_1) {
    s32 sVar1;
    fn_80115590(param_1);
    sVar1 = *(s16*)((u8*)param_1 + 0x2);
    *(s16*)((u8*)param_1 + 0x2) = sVar1 - 1;
    return (sVar1 <= 0) ? 2 : 0;
}

extern "C" void fn_801155C0(void*, s32);
extern "C" s32 fn_8001CA1C(int);

extern "C" s32 fn_80019B8C(void* param_1) {
    if (fn_80115564(*(u8**)((u8*)param_1 + 0x20) + 0xc4) != 0) {
        *(u32*)((u8*)param_1 + 8) = 0;
        return 2;
    }
    return 0;
}

extern "C" s32 fn_80019BDC(u8* param_1) {
    if (*(u16*)(param_1 + 6) != 0) {
        *(u16*)(param_1 + 6) = *(u16*)(param_1 + 6) - 1;
    }
    if (((u32)param_1[0] & 0x3f) == 2 && *(u16*)(param_1 + 6) == 0) {
        fn_801155C0(*(u8**)(param_1 + 0x20) + 0xc4, 2);
        return 2;
    }
    *(u32*)(param_1 + 8) = 1;
    return 0;
}

extern "C" s32 fn_80019C4C(void* param_1) {
    if (fn_80115564(*(u8**)((u8*)param_1 + 0x20) + 0xc4) != 0) {
        fn_80115590(param_1);
        return 2;
    }
    return 0;
}

extern "C" s32 fn_80019C9C(void* param_1) {
    unsigned int p;
    if (fn_8001CA1C(*(int*)((u8*)param_1 + 0x14)) == 0) {
        p = fn_8001BBCC(*(int*)((u8*)param_1 + 0x14));
        if (p == 0) {
            return 5;
        }
        *(unsigned int*)((u8*)param_1 + 0x20) = p;
        return 2;
    }
    return 0;
}

extern "C" s32 fn_80019CFC(u8* p) {
    fn_8001C008(*(void**)(p + 0x24));
    *(u32*)(p + 0x14) = fn_8001F26C((u32)fn_8001C010(), *(s16*)(p + 0x10), 0, 0, 0);
    return 2;
}

extern "C" void fn_801155C0(void*, s32);
extern "C" void fn_8011526C(void*, void*);
extern u8 lbl_80205580[];
extern "C" void* fn_8001BFF8(void);
extern "C" void fn_8001A238(void* param_1, u16 param_2);
extern "C" void* fn_80019D4C(u8* p, s16 a, u16 b) {
    if (*(u16*)(p + 4) == 1) {
        return NULL;
    }
    fn_801155C0(p, 1);
    *(s16*)(p + 0x10) = a;
    fn_8011526C(p + 0x18, lbl_80205580);
    fn_8001A238(p, b);
    *(u16*)(p + 4) = 1;
    *(u16*)(p + 2) = 1;
    *(u32*)(p + 0x20) = 0;
    *(u32*)(p + 8) = 0;
    *(u32*)(p + 0xc) = 0;
    *(void**)(p + 0x24) = fn_8001BFF8();
    return p;
}

extern "C" void fn_8001A238(void* param_1, u16 param_2) {
    if (param_2 > 0x7fff) {
        return;
    }
    *(u16*)((u8*)param_1 + 6) = param_2;
}

extern "C" int fn_8001A24C(void* param_1) {
    if ((u32)((*(u8*)param_1 >> 7) & 1) == 1 || *(u16*)((u8*)param_1 + 6) != 0) {
        return 0;
    }
    fn_801155E0(param_1, 2);
    return 1;
}

extern "C" void fn_8001A298(void* param_1) {
    fn_8001D66C(*(void**)((u8*)param_1 + 0x1ac), param_1);
}

extern "C" void fn_8001A2C0(void* param_1) {
    fn_8001D57C(*(void**)((u8*)param_1 + 0x1ac), param_1);
}

extern "C" void fn_8001A2E8(void* param_1) {
    fn_8001D5B8(*(void**)((u8*)param_1 + 0x1ac), param_1);
}

extern "C" s32 fn_8001A310(void* param_1) {
    s32 ret = fn_8001D5F4(*(void**)((u8*)param_1 + 0x1ac), param_1);
    if (ret == 1) {
        ((void (*)(void*))fn_8001A950)((u8*)param_1 + 0x1b0);
    }
    fn_800126C4(g_mDoHIO_root);
    return ret;
}

extern "C" void fn_8001A370(u8* param_1) {
    if (*(s8*)(param_1 + 0xc) == 0) {
        *(void**)(param_1 + 0x1ac) = *(void**)(*(u8**)(param_1 + 0x10) + 0x20);
        fn_8001A99C(param_1 + 0x1b0, param_1);
        fn_8001A970(param_1 + 0x1b0);
        if (*(u32*)(param_1 + 0xac) != 0) {
            *(u32*)(param_1 + 0xb0) = **(u32**)(param_1 + 0xac);
        }
    }
    fn_8001D630(*(void**)(param_1 + 0x1ac), param_1);
}

extern "C" int fn_80114C94(void*, void*, void*);
extern "C" void fn_8011583C();
extern "C" void* fn_8001E89C(void* param_1, s16* param_2);
extern "C" int fn_8001A828(int, int, int, int, int, int);
extern u8 lbl_80205620[];
extern int lbl_802FB9C0;
extern "C" int fn_8001A3E4(int param_1, void* param_2) {
    int local[2];
    local[0] = param_1;
    local[1] = (int)param_2;
    return fn_80114C94(lbl_80205620, (void*)fn_8011583C, local);
}

#pragma dont_inline on
extern "C" int fn_8001A424(s16 param_1) {
    s16 local[1];
    local[0] = param_1;
    return fn_8001A3E4((int)fn_8001E89C, local);
}
#pragma dont_inline reset

extern "C" int fn_8001A454(int param_1, int param_2, int param_3, int param_4) {
    u32 r = fn_8001A828(2, param_1, param_2, 0, param_3, param_4);
    if (r == 0xFFFFFFFF) {
        return 0;
    }
    lbl_802FB9C0 = r;
    return 1;
}

extern "C" u32 fn_8001A4AC(int param_1, int param_2, int param_3, int param_4) {
    return fn_8001A828(0, 0, param_1, param_4, param_2, param_3) != -1;
}

extern "C" void fn_8001A59C(void) {}

extern "C" s32 fn_800199A8(void);
extern "C" u32 fn_8001A5A0(void) {
    s32 iVar1 = fn_800199A8();
    u32 uVar2 = 0;
    if (iVar1 == 1) {
        uVar2 = 2;
    }
    return uVar2;
}

extern "C" s32 fn_8001DC20(void*);
extern "C" void fn_8001A5D0(void* p) {
    fn_8001DC20(p);
}

extern "C" s32 fn_80019980(void);
extern "C" u32 fn_8001A5F0(void) {
    s32 iVar1 = fn_80019980();
    u32 uVar2 = 0;
    if (iVar1 == 1) {
        uVar2 = 2;
    }
    return uVar2;
}

extern "C" s32 fn_8001994C(void);
extern "C" u32 fn_8001A620(void) {
    s32 iVar1 = fn_8001994C();
    u32 uVar2 = 0;
    if (iVar1 == 1) {
        uVar2 = 2;
    }
    return uVar2;
}

extern "C" s32 lbl_802FEC00;
extern "C" unsigned int fn_8001BBCC(int param_1);
extern "C" s32 fn_8001ABBC(void* param_1);
extern "C" s32 fn_8001A650(void* param_1) {
    if (*(s32*)((u8*)param_1 + 0x40) != 1) {
        fn_8001ABBC((void*)fn_8001BBCC(*(int*)((u8*)param_1 + 0x54)));
    }
    lbl_802FEC00 = 0;
    return 2;
}

extern "C" s32 fn_8011527C(void*, void*);
#pragma push
#pragma opt_common_subs off
extern "C" void fn_8001A690(void* p) {
    switch (fn_8011527C((char*)p + 0x68, p)) {
    case 2:
        fn_8001A690(p);
        break;
    }
}
#pragma pop
extern "C" s32 fn_8001AB70(void* p);
extern "C" void fn_80019918(s32 param_1);
extern "C" void* fn_8001D630(void* param_1, void* param_2);
extern "C" int fn_8001C2C0(void* param_1);
extern "C" s32 fn_8001AB1C(void* tag, void* data);
extern "C" void fn_8001AAD4(void* tag, int no);
#pragma dont_inline on
extern "C" s32 fn_8001A798(u8* param_1, u8* param_2) {
    fn_8001AB70(param_1);
    if (*(u32*)(param_2 + 0x64) != 0) {
        fn_80019918(*(s32*)(param_1 + 0x4));
    }
    return 1;
}
extern "C" s32 fn_80019A6C(void);
extern "C" s32 fn_8001A7E8(void* param_1) {
    if (*(void**)((u8*)param_1 + 0x64) != NULL && fn_80019A6C() == 0) {
        return 0;
    }
    return 1;
}

extern u8 lbl_802055D0[];
extern "C" void* fn_8001DF4C(int, int, int, int, int, void*);
extern "C" s32 fn_8001DC84(void* param_1);
#pragma use_lmw_stmw off
extern "C" int fn_8001A828(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6) {
    u8* base = lbl_802055D0;
    s32 tmp = 0;
    u8* p = base + 0x10;
    u8* obj = (u8*)fn_8001DF4C(0x74, param_1, param_2, param_3, param_4, base);
    if (obj == NULL) {
        return -1;
    }
    if ((s16)param_5 != 0x7fff) {
        p = base + 0x30;
        if (lbl_802FEC00 == 0) {
            tmp = fn_800199DC(param_5, (s16)param_6);
            if (tmp != 0) {
                lbl_802FEC00 = 1;
            }
        }
        if (tmp == 0) {
            fn_8001DC84(obj);
            return -1;
        }
    }
    *(s32*)(obj + 0x64) = tmp;
    fn_8011526C(obj + 0x68, p);
    return *(s32*)(obj + 0x44);
}
#pragma use_lmw_stmw reset
extern "C" s32 fn_8001E628(u32 param_1, s16 param_2, u32 param_3);
extern "C" s32 fn_8001A910(u32 param_1, s16 param_2, u32 param_3) {
    return fn_8001E628(param_1, param_2, param_3);
}

extern "C" s32 fn_8001DDA4(void);
extern "C" u8* lbl_80205758[4];
extern "C" void fn_8001A930(void) {
    fn_8001DDA4();
}

extern "C" void cTg_SingleCut__FP16create_tag_class(void);
extern "C" void fn_8001A950(void) {
    cTg_SingleCut__FP16create_tag_class();
}

extern "C" void fn_8001A970(void* tag) {
    cTg_Addition__FP15node_list_classP16create_tag_class(lbl_80205620, tag);
}

extern "C" void cTg_Create__FP16create_tag_classPv(void*, void*);
extern "C" void fn_8001A99C(void* param_1, void* param_2) {
    cTg_Create__FP16create_tag_classPv(param_1, param_2);
}

extern "C" void fn_8001A9BC(void* param_1) {
    fn_8001C2E4(*(void**)((u8*)param_1 + 0xc0), param_1);
}

extern "C" void fn_8001A9E4(void* param_1) {
    fn_8001D57C(*(void**)((u8*)param_1 + 0xc0), param_1);
}

extern "C" void fn_8001AA0C(void* param_1) {
    fn_8001D5B8(*(void**)((u8*)param_1 + 0xc0), param_1);
}

extern "C" void fn_8001AA34(void* param_1) {
    fn_8001D5F4(*(void**)((u8*)param_1 + 0xc0), param_1);
}

extern "C" void fn_8001AA5C(void* param_1) {
    void* src = *(void**)((u8*)param_1 + 0x10);
    *(u32*)((u8*)param_1 + 0xc0) = *(u32*)((u8*)src + 0x24);
    *(u8*)((u8*)param_1 + 0xc4) = *(u8*)((u8*)src + 0x28);
    fn_8001D630(*(void**)((u8*)param_1 + 0xc0), param_1);
}

extern "C" void fn_8001AA98(int param_1, int param_2) {
    int local[2];
    local[0] = param_1;
    local[1] = param_2;
    fn_80115178((void*)&lbl_802FB9D8, (void*)fn_8011580C, local);
}

extern "C" void fn_8001AAD4(void* tag, int no) {
    cTg_AdditionToTree__FP21node_lists_tree_classiP16create_tag_class((void*)&lbl_802FB9D8, no, tag);
}

extern "C" s32 cTg_SingleCutFromTree__FP16create_tag_class(void*);
extern "C" void fn_8001AAFC(void* tag) {
    cTg_SingleCutFromTree__FP16create_tag_class(tag);
}

extern "C" void cTr_Create__FP21node_lists_tree_classP15node_list_classi(void*, void*, int);
extern "C" void cTg_AdditionToTree__FP21node_lists_tree_classiP16create_tag_class(void*, int, void*);
extern "C" void fn_8001D4F8(void* param_1, u8 param_2);
extern u8 lbl_802B4C38[];
extern "C" s32 fn_8001AB1C(void* tag, void* data) {
    cTg_Create__FP16create_tag_classPv(tag, data);
    return 1;
}

extern "C" void fn_8001AB40(void) {
    cTr_Create__FP21node_lists_tree_classP15node_list_classi((void*)&lbl_802FB9D8, lbl_802B4C38, 1000);
}

extern "C" s32 fn_8001AB70(void* p) {
    if (p != NULL) {
        fn_8001D4F8(p, 1);
        fn_8001D4F8(p, 2);
        return 1;
    }
    return 0;
}

extern "C" void fn_8001D51C(void* param_1, u8 param_2);
extern "C" s32 fn_8001D4D4(void* param_1, u8 param_2);
extern "C" int fpcEx_IsExist(int param_1);
extern "C" s32 fn_8001ABBC(void* param_1) {
    void* obj;
    if (param_1 != NULL) {
        obj = *(void**)((u8*)*(void**)((u8*)param_1 + 0x2c) + 0x18);
        if (obj == NULL) {
            fn_8001D51C(param_1, 1);
            fn_8001D51C(param_1, 2);
        } else if (fpcEx_IsExist(*(int*)((u8*)obj + 4)) == 1) {
            if (fn_8001D4D4(obj, 1) == 0) {
                fn_8001D51C(param_1, 1);
            }
            if (fn_8001D4D4(obj, 2) == 0) {
                fn_8001D51C(param_1, 2);
            }
        }
        return 1;
    }
    return 0;
}

#pragma dont_inline on
extern "C" BOOL fpcBs_Is_JustOfType(void* type, void* subtype) {
    return subtype == type ? TRUE : FALSE;
}
#pragma dont_inline reset

extern "C" void* fn_8001AC84(void* param_1) {
    if (lbl_802FEC10 == 0) {
        lbl_802FEC0C = 0x09130000;
        lbl_802FEC10 = 1;
    }
    if (*(s32*)param_1 == 0) {
        lbl_802FEC0C = lbl_802FEC0C + 1;
        *(s32*)param_1 = lbl_802FEC0C;
    }
    return *(void**)param_1;
}

extern "C" s32 fn_8001ACC4(void) {
    if (lbl_802FEC18 == 0) {
        lbl_802FEC14 = 1;
        lbl_802FEC18 = 1;
    }
    return lbl_802FEC14++;
}

extern "C" s32 fn_8001B1F8(void*);
extern "C" void* fn_8001ACEC(void* param_1) {
    extern void* fn_8001D57C(void*, void*);
    void* temp = fn_8001C010();
    fn_8001C008(*(void**)((u8*)param_1 + 0x2c));
    void* result = fn_8001D57C(*(void**)((u8*)param_1 + 0xa8), param_1);
    fn_8001C008(temp);
    return result;
}

extern "C" void* fpcBs_IsDelete(void* param_1) {
    extern void* fn_8001D5B8(void*, void*);
    void* temp = fn_8001C010();
    fn_8001C008(*(void**)((u8*)param_1 + 0x2c));
    void* result = fn_8001D5B8(*(void**)((u8*)param_1 + 0xa8), param_1);
    fn_8001C008(temp);
    return result;
}

#pragma push
#pragma use_lmw_stmw off
extern "C" void* fn_8001E884(s16);
extern "C" void fn_80116A14(void*, s32);
extern "C" bool fpcLyTg_Create(struct fn_8001C88C_tag*, void*, void*);
extern "C" void fn_8001E9B0(void* tag, void*);
extern "C" int fn_8001B73C(void*, void*);
extern "C" s32 fn_8001E7D8(void*, void*, u32, u16, u16);
extern "C" void fn_8001EC84(u8*);
extern s32 lbl_802FEC08;
#pragma push
#pragma use_lmw_stmw off
extern "C" base_process_class* fn_8001AE28(s16 type, u32 id, void* data) {
    u32* prof = (u32*)fn_8001E884(type);
    base_process_class* p;
    s32 size = prof[4] + prof[5];
    p = (base_process_class*)fn_801148BC(-4, size);
    if (!p) return 0;
    fn_80116A14(p, size);
    fpcLyTg_Create((fn_8001C88C_tag*)&p->mLyTg, (void*)prof[0], p);
    fn_8001E9B0(&p->mLnTg, p);
    fn_8001B73C(&p->mDtTg, p);
    fn_8001E7D8(&p->mPi, p, prof[0], ((u16*)prof)[2], ((u16*)prof)[3]);
    p->mInitState = fpcPi_INIT_NOT_CREATED;
    p->unk_0xA = 0;
    p->mBsPcId = id;
    p->mBsTypeId = type;
    if (!lbl_802FEC10) {
        lbl_802FEC0C = 0x09130000;
        lbl_802FEC10 = 1;
    }
    if (!lbl_802FEC08) lbl_802FEC08 = ++lbl_802FEC0C;
    p->mBsType = lbl_802FEC08;
    p->mProcName = ((s16*)prof)[4];
    fn_8001EC84((u8*)p);
    p->mpPcMtd = (void*)prof[3];
    p->mpProf = prof;
    p->mpUserData = data;
    p->mParameters = prof[6];
    return p;
}
#pragma pop

extern "C" void cMl_free(void*);
extern "C" int fn_8001AF58(void* param_1) {
    switch ((int)fn_8001D630(*(void**)((u8*)param_1 + 0xa8), param_1)) {
    case 2:
    case 4:
        if (*(void**)((u8*)param_1 + 0xac) != 0) {
            cMl_free(*(void**)((u8*)param_1 + 0xac));
            *(void**)((u8*)param_1 + 0xac) = 0;
        }
        *((u8*)param_1 + 0xd) = 2;
        return 2;
    case 0:
    case 1:
        *((u8*)param_1 + 0xc) = 1;
        *((u8*)param_1 + 0xd) = 0;
        return 0;
    case 3:
        *((u8*)param_1 + 0xd) = 3;
        return 3;
    case 5:
    default:
        *((u8*)param_1 + 0xd) = 5;
        return 5;
    }
}

extern "C" int fn_80114C5C(void*, void*, void*);
extern u8 lbl_80205648[];
extern "C" int fn_8001B014(int param_1, void* param_2) {
    int local[2];
    local[0] = param_1;
    local[1] = (int)param_2;
    return fn_80114C5C(lbl_80205648, (void*)fn_8011580C, local);
}

#pragma dont_inline on
extern "C" int fn_8001B054(int param_1, void* param_2) {
    int local[2];
    local[0] = param_1;
    local[1] = (int)param_2;
    return fn_80114C94(lbl_80205648, (void*)fn_8011583C, local);
}
#pragma dont_inline reset

extern u8 lbl_80205658[];
extern "C" bool fn_8001B094(void* a, int* b) {
    return *(int*)(*(u8**)((u8*)a + 0xc) + 0x3c) == *b;
}

extern "C" void fpcCtTg_CreateQTo(void*);
/**
 * Cancels a create request: deletes the process if it was allocated already, runs the request's cancel and delete
 * methods, takes it out of its queues and frees it. Returns 0 if one of these steps refused; the request then stays,
 * marked as cancelling. Does nothing for NULL or a request that is being cancelled already.
 */
extern "C" s32 fpcCtRq_Cancel(void* i_request) {
    create_request* request = (create_request*)i_request;
    base_process_class* proc;
    if (request != NULL && request->mIsCancelling == FALSE) {
        request->mIsCancelling = TRUE;
        proc = request->mpRes;
        if (proc != NULL && fn_8001B9CC(proc) == 0) { // deletes the process
            return 0;
        }
        if (request->mpCtRqMtd != NULL && (s32)fpcMtd_Method((void*)request->mpCtRqMtd->mpCancel, request) == 0) {
            return 0;
        }
        fpcCtTg_CreateQTo(request);
        fn_8001BFE0(request->mpLayer); // fpcLy_CreatedMesg
        fn_8001BEA4(&request->mMethodTag); // fpcLy_CancelQTo
        if (request->mpCtRqMtd != NULL && (s32)fpcMtd_Method((void*)request->mpCtRqMtd->mpDelete, request) == 0) {
            return 0;
        }
        if (request->mpRes != NULL) {
            request->mpRes->mpCtRq = NULL;
        }
        cMl_free(request);
        return 1;
    }
    return 1;
}

extern "C" s32 fn_8001B1DC(void* param_1) {
    if (param_1 != NULL) {
        return *(s8*)((u8*)param_1 + 0x14);
    }
    return 0;
}

extern "C" s32 fn_8001BDC0(void*);
static inline s32 cancelCreateRequest(void* i_request) {
    create_request* request = (create_request*)i_request;
    base_process_class* proc;
    if (request != NULL && request->mIsCancelling == FALSE) {
        request->mIsCancelling = TRUE;
        proc = request->mpRes;
        if (proc != NULL && fn_8001B9CC(proc) == 0) { // deletes the process
            return 0;
        }
        if (request->mpCtRqMtd != NULL && (s32)fpcMtd_Method((void*)request->mpCtRqMtd->mpCancel, request) == 0) {
            return 0;
        }
        fpcCtTg_CreateQTo(request);
        fn_8001BFE0(request->mpLayer); // fpcLy_CreatedMesg
        fn_8001BEA4(&request->mMethodTag); // fpcLy_CancelQTo
        if (request->mpCtRqMtd != NULL && (s32)fpcMtd_Method((void*)request->mpCtRqMtd->mpDelete, request) == 0) {
            return 0;
        }
        if (request->mpRes != NULL) {
            request->mpRes->mpCtRq = NULL;
        }
        cMl_free(request);
        return 1;
    }
    return 1;
}

#pragma push
#pragma dont_inline off
#pragma inline_depth(8)
extern "C" s32 fn_8001B1F8(void* arg) {
    create_request* request = (create_request*)arg;
    s32 step = 4;
    process_method_tag_func handler;
    if (request->mpCtRqMtd && (handler = request->mpCtRqMtd->mpHandler)) {
        request->mIsDoing = TRUE;
        s32 result = handler(request);
        request->mIsDoing = FALSE;
        step = result;
    }
    switch (step) {
    case 4:
        if (!fn_8001BDC0(request->mpRes))
            return cancelCreateRequest(request);
        fpcCtTg_CreateQTo(request);
        fn_8001BFE0(request->mpLayer); // fpcLy_CreatedMesg
        fn_8001BEA4(&request->mMethodTag); // fpcLy_CancelQTo
        if (request->mpCtRqMtd != NULL && (s32)fpcMtd_Method((void*)request->mpCtRqMtd->mpDelete, request) == 0) {
            return 0;
        }
        if (request->mpRes != NULL) {
            request->mpRes->mpCtRq = NULL;
        }
        cMl_free(request);
        return 1;
    case 3:
    case 5:
        return cancelCreateRequest(request);
    }
    return 1;
}
#pragma pop
extern "C" int fn_8001B494(void) {
    return fn_8001B014((int)fn_8001B1F8, NULL);
}

extern "C" void* fn_801148BC(s32, s32);
extern "C" s32 fpcCtRq_Cancel(void*);
extern "C" int fn_8001EB28(void*, void*, void*);
extern "C" void fn_8001BFD0(void*);
extern "C" void fn_8001BEC4(void*, void*);
extern "C" s32 fn_8001B5B0(void* tag, void* data);
extern "C" void fn_8001B564(void* tag);
extern "C" void* fn_8001B4C0(void* param_1, void* param_2, void* param_3) {
    u8* p = (u8*)fn_801148BC(-4, (s32)param_2);
    if (p != NULL) {
        fn_8001B5B0(p, p);
        fn_8001EB28(p + 0x18, (void*)fpcCtRq_Cancel, p);
        *(void**)(p + 0x44) = param_1;
        *(void**)(p + 0x34) = param_3;
        *(s32*)(p + 0x3c) = fn_8001ACC4();
        *(s32*)(p + 0x40) = 0;
        *(u8*)(p + 0x15) = 0;
        fn_8001BFD0(*(void**)(p + 0x44));
        fn_8001BEC4(*(void**)(p + 0x44), p + 0x18);
        fn_8001B564(p);
    }
    return p;
}

#pragma dont_inline reset

extern "C" void fn_8001B564(void* tag) {
    cTg_Addition__FP15node_list_classP16create_tag_class(lbl_80205648, tag);
}

extern "C" void fpcCtTg_CreateQTo(void* param_1) {
    cTg_SingleCut((create_tag_class*)param_1);
}

extern "C" s32 fn_8001B5B0(void* tag, void* data) {
    cTg_Create__FP16create_tag_classPv(tag, data);
    return 1;
}

#pragma dont_inline on
extern "C" BOOL fn_8001B0B0(int id) {
    return fn_8001B054((int)fn_8001B094, &id) != 0;
}

extern "C" BOOL fn_8001B5D4(int id) {
    return fn_8001B0B0(id);
}
#pragma dont_inline reset

#pragma dont_inline on
extern "C" s32 fn_8001B5F4(void* p) { return fn_8001B1DC(*(void**)((char*)p + 0x14)); }

extern "C" s32 fpcCt_Abort(void* p) { return fpcCtRq_Cancel(*(void**)((char*)p + 0x14)); }

#pragma dont_inline reset
extern "C" int fn_8001B63C(void) {
    return fn_8001B494();
}

extern "C" void fpcDtTg_ToDeleteQ(void* tag) {
    *(s16*)((u8*)tag + 0x18) = 1;
    cTg_Addition__FP15node_list_classP16create_tag_class(lbl_80205658, tag);
}

extern "C" s32 fn_8001B6AC(void* tag, int (*func)(void*)) {
    if (*(s16*)((u8*)tag + 0x18) <= 0) {
        cTg_SingleCut((create_tag_class*)tag);
        if (func(*(void**)((u8*)tag + 0xc)) == 0) {
            *(s16*)((u8*)tag + 0x18) = 1;
            cTg_Addition__FP15node_list_classP16create_tag_class(lbl_80205658, tag);
            return 0;
        }
        return 1;
    }
    (*(s16*)((u8*)tag + 0x18))--;
    return 0;
}

extern "C" int fn_8001B73C(void* tag, void* data) {
    cTg_Create__FP16create_tag_classPv(tag, data);
    return 1;
}

#pragma dont_inline on
extern "C" BOOL fn_8001B65C(void) {
    return ((node_list_class*)lbl_80205658)->mSize == 0 ? TRUE : FALSE;
}
#pragma dont_inline reset
extern "C" void fn_8001B760(void) {
    fn_8001B65C();
}

extern "C" void fpcLnTg_QueueTo(void*);
extern "C" s32 fn_8001ADB4(void*);
extern "C" void fn_8001BFA4(void*);
extern "C" s32 fn_8001B780(void* param_1) {
    void* p = *(void**)((u8*)param_1 + 0x60);
    fn_8001C008(p);
    fpcLnTg_QueueTo((u8*)param_1 + 0x34);
    if (fn_8001ADB4(param_1) == 1) {
        fn_8001BFA4(p);
        return 1;
    }
    return 0;
}

extern "C" void fn_8001B7E8(void) {
    fn_80114C5C(lbl_80205658, (void*)fn_8001B6AC, (void*)fn_8001B780);
}

extern "C" int fn_8001BBBC(short* param_1) {
    return (int)*param_1;
}

extern "C" void fn_8001BBC4(void* param_1, s16 param_2) {
    *(s16*)param_1 = param_2;
}

extern "C" unsigned int fn_8001BBCC(int param_1) {
    int arr[1];
    arr[0] = param_1;
    
    unsigned int check = (unsigned int)(param_1 + 2);
    if (check <= 1) {
        return 0;
    }
    
    return fn_8001C554((void*)fn_8001E8B4, arr);
}

extern "C" int fpcEx_IsExist(int id) {
    unsigned int result;
    if ((unsigned int)id + 2 > 1)
        result = fn_8001C554((void*)fn_8001E8B4, &id);
    else
        result = 0;
    if (result != 0)
        return TRUE;
    return FALSE;
}

#pragma auto_inline off
#pragma dont_inline off
extern "C" void* fn_8001BC68(void* param_1) {
    if (*((s8*)param_1 + 0xc) == 2) {
        if (fn_8001EB7C(param_1, 1) != 1) {
            if (fn_8002689C() != 1) {
                return fn_8001ACEC(param_1);
            }
        }
    }
    return NULL;
}
extern "C" s32 fn_8001BCC8(void* param_1) {
    u8* p = (u8*)param_1;
    u8* tag = *(u8**)(*(u8**)(p + 0x2c) + 0x18);
    if (*(u32*)(*(u8**)(p + 0x2c) + 0xc) == 0 || cTg_IsUse__FP16create_tag_class(tag + 0x34) == 1) {
        if (fpcLnTg_ToQueue(p + 0x34, *(u16*)(p + 0xa4)) == 0) {
            fpcLyTg_QueueTo(p + 0x18);
            return 0;
        }
        p[0xc] = 2;
        if ((s32)fpcBs_Is_JustOfType(g_fpcNd_type, *(void**)(p + 0xb4)) != 0) {
            fn_8001C454(p + 0xbc, (int)fn_8001BCC8, (int)p);
        }
        return 1;
    }
    return 0;
}

extern "C" s32 fpcEx_ExecuteQTo(void* param_1) {
    s32 result = fpcLyTg_QueueTo((u8*)param_1 + 0x18);
    if (result == 1) {
        *((u8*)param_1 + 0xc) = 3;
        return 1;
    }
    return 0;
}

extern "C" s32 fpcLyTg_ToQueue(fn_8001C88C_tag*, u32, u16, u16);
extern "C" s32 fn_8001BDC0(void* param_1) {
    u8* p = (u8*)param_1;
    u8* tag;

    if (fpcLyTg_ToQueue((fn_8001C88C_tag*)(p + 0x18), *(u32*)(p + 0xa0), *(u16*)(p + 0xa4), *(u16*)(p + 0xa6)) == 1) {
        tag = *(u8**)(*(u8**)(p + 0x2c) + 0x18);
        if (*(u32*)(*(u8**)(p + 0x2c) + 0xc) == 0 || cTg_IsUse__FP16create_tag_class(tag + 0x34) == 1) {
            if (fpcLnTg_ToQueue(p + 0x34, *(u16*)(p + 0xa4)) == 0) {
                fpcLyTg_QueueTo(p + 0x18);
            } else {
                p[0xc] = 2;
                if ((s32)fpcBs_Is_JustOfType(g_fpcNd_type, *(void**)(p + 0xb4)) != 0) {
                    fn_8001C454(p + 0xbc, (int)fn_8001BCC8, (int)p);
                }
            }
        }
        return 1;
    }
    return 0;
}

extern "C" void fn_8001EA5C(int);
extern "C" void fn_8001BE84(int param_1) {
    fn_8001EA5C(param_1);
}

extern "C" void fn_8001EB08(void);
extern "C" void fn_8001BEA4(void* param_1) {
    fn_8001EB08();
}

extern "C" void fn_8001EAE8(void* param_1, void* param_2);
extern "C" void fn_8001BEC4(void* param_1, void* param_2) {
    fn_8001EAE8((u8*)param_1 + 0x1c, param_2);
}

// A process layer (layer_class): a group of processes that are created, run and deleted together.
// Layout and operations adapted from zeldaret/tww f_pc (CC0).
struct NaviLayer {
    node_class link;            // in l_fpcLy_Layers
    u32 id;
    node_lists_tree_class tree; // the lists its processes are queued in
    void* owner;                // the process node the layer belongs to
    node_list_class cancel;     // methods that cancel pending requests
    struct {
        s16 creating;
        s16 deleting;
    } pending;                  // processes being created and deleted
};
extern NaviLayer l_fpcLy_ClearLayer;
extern node_list_class l_fpcLy_Layers;
extern "C" int fn_8001EABC(void* p);
extern "C" bool fn_8001BEE8(void* p) {
    return fn_8001EABC(p) == 1;
}

extern "C" int fpcLy_InsertIntoList(NaviLayer* layer, int list, create_tag_class* tag, int priority) {
    return cTg_InsertToTree(&layer->tree, list, tag, priority);
}

extern "C" int fpcLy_AddToList(NaviLayer* layer, int list, create_tag_class* tag) {
    return cTg_AdditionToTree(&layer->tree, list, tag);
}

extern "C" s32 fpcLy_RemoveFromList(void* self, void* p) {
    return cTg_SingleCutFromTree__FP16create_tag_class(p);
}

extern "C" BOOL fn_8001BF80(void* layer) {
    return ((NaviLayer*)layer)->pending.deleting > 0;
}

extern "C" void fn_8001BF94(void* layer) {
    ++((NaviLayer*)layer)->pending.deleting;
}

extern "C" void fn_8001BFA4(void* layer) {
    NaviLayer* p = (NaviLayer*)layer;
    if (p->pending.deleting > 0)
        --p->pending.deleting;
}

extern "C" BOOL fn_8001BFBC(void* layer) {
    return ((NaviLayer*)layer)->pending.creating > 0;
}

extern "C" void fn_8001BFD0(void* layer) {
    ++((NaviLayer*)layer)->pending.creating;
}

extern "C" void fn_8001BFE0(void* layer) {
    NaviLayer* p = (NaviLayer*)layer;
    if (p->pending.creating > 0)
        --p->pending.creating;
}

extern "C" void* fn_8001BFF8(void) {
    return l_fpcLy_Layers.mpHead;
}

#pragma dont_inline on
extern "C" void fn_8001C008(void* p) {
    l_fpcLy_CurrentLayer = p;
}

extern "C" void* fn_8001C010(void) {
    return l_fpcLy_CurrentLayer;
}

extern "C" NaviLayer* fpcLy_GetLayer(u32 id);

extern "C" BOOL fn_8001EA98(void*, bool (*)(void*));
extern "C" BOOL fn_8001C148(u8* p) {
    return fn_8001EA98(p + 0x1c, fn_8001BEE8);
}

#pragma dont_inline reset

extern s8 l_fpcLy_IsInitOfLayerList_guard;
extern s8 l_fpcLy_NextLayerID_guard;
extern int l_fpcLy_IsInitOfLayerList;
extern u32 l_fpcLy_NextLayerID;

#pragma push
#pragma dont_inline off
#pragma inline_max_size(4000)
#pragma inline_max_total_size(20000)
#pragma inline_depth(8)
#pragma inline_bottom_up on
/**
 * Sets up a process layer (fpcLy_Create): clears it, gives it the next layer ID and its numLists process lists,
 * and adds it to the list of layers. owner is the process node it belongs to. The first layer ever created is
 * the root layer, and becomes the current one.
 */
extern "C" void fpcLy_CreateLayer(NaviLayer* layer, void* owner, node_list_class* lists, int numLists) {
    // The two guarded blocks are function statics: IsInitOfLayerList = 1 and NextLayerID = 0.
    if (!l_fpcLy_IsInitOfLayerList_guard) {
        l_fpcLy_IsInitOfLayerList = TRUE;
        l_fpcLy_IsInitOfLayerList_guard = TRUE;
    }
    if (!l_fpcLy_NextLayerID_guard) {
        l_fpcLy_NextLayerID = 0;
        l_fpcLy_NextLayerID_guard = TRUE;
    }

    *layer = l_fpcLy_ClearLayer;
    cNd_Create(&layer->link, NULL);
    layer->id = l_fpcLy_NextLayerID++;
    layer->owner = owner;

    if (l_fpcLy_IsInitOfLayerList == TRUE) {
        l_fpcLy_IsInitOfLayerList = FALSE;
        cLs_Create(&l_fpcLy_Layers);
        l_fpcLy_CurrentLayer = layer;
    }

    layer->tree.mpLists = lists;
    layer->tree.mNumLists = numLists;
    cTr_Create(&layer->tree, layer->tree.mpLists, layer->tree.mNumLists);
    cLs_Addition(&l_fpcLy_Layers, &layer->link);
}

extern "C" BOOL fn_8001C094(NaviLayer* p) {
    if (p->tree.mpLists->mSize == 0 && p->cancel.mSize == 0) {
        cLs_SingleCut(&p->link);
        *p = l_fpcLy_ClearLayer;
        return TRUE;
    }
    return FALSE;
}
#pragma pop

extern "C" void fn_8011580C(void);
#pragma push
#pragma dont_inline on
extern "C" int fn_8001C2C0(void* param_1) {
    return fn_8001BBBC((short*)((u8*)param_1 + 0xbe));
}

extern "C" void fn_8001C2E4(void* param_1, void* param_2) {
    fpcMtd_Method(*(void**)((u8*)param_1 + 0x10), param_2);
}

#pragma pop
extern "C" void* fn_8001C308(void* param_1) {
    void* result = nullptr;
    if (*(s8*)((u8*)param_1 + 0xbc) == 0) {
        result = fpcMtd_Method(*(void**)((u8*)*(void**)((u8*)param_1 + 0xb8) + 0x10), param_1);
    }
    return result;
}

extern "C" void fn_8001C34C(void* param_1) {
    fn_8001D57C(*(void**)((u8*)param_1 + 0xb8), param_1);
}

extern "C" void fn_8001C374(void* param_1) {
    fn_8001D5B8(*(void**)((u8*)param_1 + 0xb8), param_1);
}

extern "C" void fn_8001C39C(void* param_1) {
    if (fn_8001D5F4(*(void**)((u8*)param_1 + 0xb8), param_1) == 1) {
        *(u32*)((u8*)param_1 + 0xb4) = 0;
    }
}

extern s8 lbl_802FEC38;
#pragma push
#pragma dont_inline on
extern "C" void fn_8001C3E0(void* param_1) {
    if (*(s8*)((u8*)param_1 + 0xc) == 0) {
        void* r31 = *(void**)((u8*)param_1 + 0x10);
        *(void**)((u8*)param_1 + 0xb8) = *(void**)((u8*)r31 + 0x1c);
        *(void**)((u8*)param_1 + 0xb4) = fn_8001AC84((void*)&lbl_802FEC38);
        fn_8001BBC4((u8*)param_1 + 0xbe, *(s16*)((u8*)r31 + 0x20));
        *(u8*)((u8*)param_1 + 0xbc) = 0;
    }
    fn_8001D630(*(void**)((u8*)param_1 + 0xb8), param_1);
}
#pragma pop
extern "C" void fn_8001C454(void* param_1, int param_2, int param_3) {
    int local[2];
    local[0] = param_2;
    local[1] = param_3;
    fn_80115178((u8*)param_1 + 0x10, (void*)fn_8011580C, local);
}

extern "C" int fpcLyIt_OnlyHere(void* layer, int method, int data);

extern "C" void* fn_801151EC(void*, void*, void*);
extern "C" void* fn_8001C518(void* param_1, void* param_2, void* param_3) {
    void* local[2];
    local[0] = param_2;
    local[1] = param_3;
    return fn_801151EC((u8*)param_1 + 0x10, (void*)fn_8011583C, local);
}

extern "C" unsigned int fn_8001C554(void* param_1, int* param_2) {
    void* local[2];
    u8* node;
    unsigned int ret;
    local[0] = param_1;
    local[1] = param_2;
    for (node = (u8*)fn_8001BFF8(); node != 0; node = *(u8**)(node + 8)) {
        ret = (unsigned int)fn_801151EC(node + 0x10, (void*)fn_8011583C, local);
        if (ret != 0) {
            return ret;
        }
    }
    return 0;
}

#pragma push
#pragma dont_inline off
#pragma inline_max_size(4000)
#pragma inline_max_total_size(20000)
#pragma auto_inline off
// Shared body of fpcLyTg_ToQueue and fpcLyTg_Move.
static inline s32 queueLayerTag(NaviLayerTag* tag, u32 id, u16 list, u16 priority) {
    if (!tag->layer && id == fpcLy_NONE_e)
        return FALSE;
    if (id != fpcLy_NONE_e && id != fpcLy_CURRENT_e && tag->layer->id != id)
        tag->layer = fpcLy_GetLayer(id);

    // Without a specific layer the process goes to the end of the list, and priority isn't used.
    if (id == fpcLy_NONE_e || id == fpcLy_CURRENT_e) {
        int index = fpcLy_AddToList(tag->layer, list, &tag->tag);
        if (index) {
            tag->list = list;
            tag->index = index - 1;
            return TRUE;
        }
    } else if (fpcLy_InsertIntoList(tag->layer, list, &tag->tag, priority)) {
        tag->list = list;
        tag->index = priority;
        return TRUE;
    }
    return FALSE;
}

/**
 * Queues a process in list number list of a layer; tag is what links the process into the layer.
 * With a layer ID, the process goes to place priority of that layer's list. With fpcLy_NONE_e or fpcLy_CURRENT_e,
 * it stays in the layer the tag already has and goes to the end of the list. Returns FALSE if it can't be queued.
 */
extern "C" s32 fpcLyTg_ToQueue(NaviLayerTag* tag, u32 layerID, u16 list, u16 priority) {
    return queueLayerTag(tag, layerID, list, priority);
}
#pragma auto_inline on
#pragma inline_depth(2)

extern "C" s32 fpcLyTg_QueueTo(void* param_1) {
    if (fpcLy_RemoveFromList(*(void**)((u8*)param_1 + 0x14), param_1) == 1) {
        *(u32*)((u8*)param_1 + 0x14) = 0;
        *(u16*)((u8*)param_1 + 0x18) = 0xffff;
        *(u16*)((u8*)param_1 + 0x1a) = 0xffff;
        return 1;
    }
    return 0;
}

extern node_list_class l_fpcPi_Queue;
extern "C" s32 fpcLyTg_Move(fn_8001C88C_tag*, u32, u16, u16);
extern "C" s32 fpcLnTg_Move(void*, s32);
static inline u8* popPriority() {
    create_tag_class* tag = (create_tag_class*)cTg_GetFirst(&l_fpcPi_Queue);
    if (tag) {
        u8* priority = (u8*)tag->mpTagData + 0x68;
        fn_8001BEA4(priority + 0x14);
        return priority;
    }
    return NULL;
}

extern "C" s32 fpcPi_Handler(void) {
    u8* p;
    while ((p = popPriority()) != NULL) {
        u8* q = *(u8**)(p + 0xc);
        u8* r = q + 0x34;
        if (fpcLyTg_Move((fn_8001C88C_tag*)(q + 0x18), *(u32*)(p + 0x30), *(u16*)(p + 0x34), *(u16*)(p + 0x36)) == 1) {
            fpcLnTg_Move(r, *(u16*)(p + 0x3c));
            *(u32*)(p + 0x38) = *(u32*)(p + 0x30);
            *(u16*)(p + 0x3c) = *(u16*)(p + 0x34);
            *(u16*)(p + 0x3e) = *(u16*)(p + 0x36);
        } else {
            return 0;
        }
    }
    return 1;
}

#pragma use_lmw_stmw off
/**
 * Moves a process from the list it's queued in to another one, which can be in another layer.
 * tag is what links the process into its layer (layer_management_tag_class). It goes to place priority of the
 * layer's list number list. Returns FALSE if there is no such layer or the process can't be taken out or put in.
 */
extern "C" s32 fpcLyTg_Move(fn_8001C88C_tag* tag, u32 layerID, u16 list, u16 priority) {
    NaviLayer* layer = fpcLy_GetLayer(layerID); // fpcLy_Layer
    if (!layer)
        return FALSE;
    if (fpcLyTg_QueueTo(tag) == TRUE) { // takes it out of its list
        tag->layer = layer;
        return queueLayerTag(tag, layerID, list, priority);
    }
    return FALSE;
}
#pragma use_lmw_stmw reset
#pragma inline_depth(8)
#pragma inline_bottom_up on
extern "C" bool fpcLyTg_Create(fn_8001C88C_tag* tag, void* a, void* b) {
    *tag = l_fpcLyTg_ClearTag;
    cTg_Create__FP16create_tag_classPv(tag, b);
    NaviLayer* r = fpcLy_GetLayer((u32)a);
    if (r != 0) {
        tag->layer = r;
        return true;
    }
    return false;
}

#pragma pop
struct node_list_class;
void cLs_Create(node_list_class*);
extern "C" char lbl_802B7B18[];
extern "C" void fn_8001C930(void) {
    int i = 15;
    char* p = lbl_802B7B18;
    do {
        char* cur = p;
        p += 0xc;
        cLs_Create((node_list_class*)cur);
    } while (i-- > 0);
}

extern "C" void fn_8001EC90(void);
extern "C" void fn_8001C984(void) {
    fn_8001EC90();
}

extern "C" void fn_8001C9A4(int param_1) {
    fn_8001C454(fn_8001BFF8(), param_1, 0);
}

extern "C" void* fn_8001BC68(void* param_1);
extern "C" void fn_8001C9DC(void* param_1) {
    fn_8001BC68(param_1);
}

extern "C" u32 fn_8001F26C(u32, s16, u32, void*, u32);
extern "C" s32 fn_8001C9FC(void* param_1) {
    return fn_8001B9CC(param_1);
}

extern "C" s32 fn_8001CA1C(int id) {
    return fn_8001B5D4(id);
}

extern "C" void fn_801168AC(void);
extern "C" s32 DVDGetDriveStatus(void);
extern "C" void fn_800129BC(int, int, int);
extern "C" void fn_8001D0B4(s32);
extern "C" int fn_80114920();
extern "C" void fn_8001ED40(void*, void*);
extern "C" void JUTAssertion_showAssert_f(void*, const char*, int, const char*, ...);
extern "C" void OSPanic(const char*, int, const char*, ...);
extern "C" s32 g_mDoRst_reset;
extern "C" s32 lbl_802FEBC4;
extern "C" s32 lbl_802FEC40; // DVD error shown
extern "C" s8 lbl_802FEC44;  // lbl_802FEC40 is initialised
extern "C" char lbl_802056F0[];
extern "C" char lbl_802FB9F8[3];
extern "C" char lbl_802FB9FC[5];
extern "C" char lbl_802FBA04[2];

extern "C" void fn_8001D084(char* self, char value) {
    self[0xb2] = value;
}

extern "C" int fn_8001D08C(char* self, char* color) {
    char r = color[0];
    char g = color[1];
    self[0x12c] = r;
    char b = color[2];
    self[0x12d] = g;
    char a = color[3];
    self[0x12e] = b;
    self[0x12f] = a;
    return 1;
}

extern "C" void GXSetAlphaUpdate(u8);
extern "C" void fn_80191EC8(void*);
extern "C" void fn_80168E64(void*, f32, f32, f32, f32, f32, f32);
extern "C" void fn_80168FA0(void*, f32*, f32, f32);
extern "C" void fn_80168F48(void*);
extern "C" void fn_8001CA3C(s32);
extern "C" void fn_80057B6C();
extern "C" void fn_8001D0B4(s32 mode) {
    u32 context[52];
    f32 rect[4];
    u8 color[4];
    u32 packed;
    u32 src;
    JFWDisplay_sManager->flags = 0;
    src = lbl_802FB7A4;
    NaviDisplay* display = JFWDisplay_sManager;
    color[0] = ((u8*)&src)[0];
    color[1] = ((u8*)&src)[1];
    color[2] = ((u8*)&src)[2];
    color[3] = ((u8*)&src)[3];
    packed = *(u32*)color;
    display->color[0] = ((u8*)&packed)[0];
    display->color[1] = ((u8*)&packed)[1];
    display->color[2] = ((u8*)&packed)[2];
    display->color[3] = ((u8*)&packed)[3];
    JFWDisplay_sManager->beginRender();
    GXSetAlphaUpdate(0);
    fn_80191EC8(g_j3dSys);
    fn_80168E64(context, lbl_802FFC78, lbl_802FFC78, lbl_802FFCB0, lbl_802FFCB4, lbl_802FFCB8, lbl_802FFCBC);
    rect[1] = rect[0] = lbl_802FFC78;
    rect[2] = lbl_802FFCB0;
    rect[3] = lbl_802FFCB4;
    fn_80168FA0(context, rect, lbl_802FFCB8, lbl_802FFCBC);
    fn_80168F48(context);
    if (mode == 4) fn_8001CA3C(2);
    else if (mode == 5) fn_8001CA3C(1);
    else if (mode == 6) fn_8001CA3C(3);
    else if (mode == 11) fn_8001CA3C(4);
    else if (mode == 1) fn_8001CA3C(0);
    else if (mode == -1) {
        fn_8001CA3C(5);
        fn_80057B6C();
    } else {
        JUTAssertion_setWarningMessage_f(JUTAssertion_getSDevice(), lbl_802056F0, 0x1d3, lbl_80205728, (void*)mode);
    }
    JFWDisplay_sManager->endRender();
    *(void* volatile*)context = lbl_80298574;
    *(void* volatile*)context = lbl_80298520;
}

#pragma push
#pragma dont_inline on
extern "C" void fn_8001D288(void (*preExecute)(void), void (*postExecute)(void)) {
    s32 status;

    fn_801168AC();
    if (!lbl_802FEC44) {
        lbl_802FEC40 = 0;
        lbl_802FEC44 = 1;
    }
    status = DVDGetDriveStatus();
    if (status != 0 && status != 1) {
        lbl_802FEC40 = 1;
    }
    if (lbl_802FEC40 != 0) {
        if (status == 0) {
            lbl_802FEC40 = 0;
        } else if (status != -1 && g_mDoRst_reset != 0) {
            g_mDoRst_reset = 0;
            lbl_802FEBC4 = 0;
            fn_800129BC(1, 0x80000000, 0);
        } else {
            fn_8001D0B4(status);
        }
    }
    if (lbl_802FEC40 == 0) {
        fn_80114920();
        fn_8001B7E8();
        if (fpcPi_Handler() == 0) {
            JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), lbl_802056F0, 0x217, lbl_802FB9F8, lbl_802FBA04);
            OSPanic(lbl_802056F0, 0x217, lbl_802FB9FC);
        }
        if (fn_8001B63C() == 0) {
            JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), lbl_802056F0, 0x21b, lbl_802FB9F8, lbl_802FBA04);
            OSPanic(lbl_802056F0, 0x21b, lbl_802FB9FC);
        }
        if (preExecute != NULL) {
            preExecute();
        }
        fn_8001BE84((int)fn_8001C9DC);
        fn_8001ED40((void*)fn_8001C9A4, (void*)fn_8001C984);
        if (postExecute != NULL) {
            postExecute();
        }
    }
}
#pragma pop

extern NaviLayer lbl_802B7BD8;
extern node_list_class lbl_802B7C04[10];
extern "C" void fn_8001D434(void) {
    fpcLy_CreateLayer(&lbl_802B7BD8, 0, lbl_802B7C04, 10);
    fn_8001C930();
}

extern "C" void fn_8001D470(void* param_1, void* param_2, void* param_3, void* param_4) {
    void* result = fn_8001C010();
    fn_8001EDEC(result, param_1, param_2, param_3, param_4);
}

extern "C" s32 fn_8001D4D4(void* param_1, u8 param_2) {
    return fn_8001EB7C(param_1, param_2 & 0xFF);
}

extern "C" void fn_8001EBA4(void*, u8);
extern "C" void fn_8001D4F8(void* param_1, u8 param_2) {
    fn_8001EBA4(param_1, param_2 & 0xFF);
}

extern "C" void fn_8001EC10(void*, u8);
extern "C" void fn_8001D51C(void* param_1, u8 param_2) {
    fn_8001EC10(param_1, param_2 & 0xFF);
}

extern "C" s32 fn_8001D57C(void* param_1, void* param_2) {
    s32 (*fn)(void*) = *(s32 (**)(void*))((u8*)param_1 + 8);
    if (fn != 0) {
        return fn(param_2);
    }
    return 1;
}

extern "C" s32 fn_8001D5B8(void* param_1, void* param_2) {
    s32 (*fn)(void*) = *(s32 (**)(void*))((u8*)param_1 + 0xc);
    if (fn != 0) {
        return fn(param_2);
    }
    return 1;
}

extern "C" s32 fn_8001D5F4(void* param_1, void* param_2) {
    s32 (*fn)(void*) = *(s32 (**)(void*))((u8*)param_1 + 4);
    if (fn != nullptr) {
        return fn(param_2);
    }
    return 1;
}

extern "C" void* fn_8001D630(void* param_1, void* param_2) {
    void* (*fn)(void*) = *(void* (**)(void*))(param_1);
    if (fn != nullptr) {
        return fn(param_2);
    }
    return (void*)1;
}

#pragma push
#pragma dont_inline on
extern "C" void* fpcMtd_Method(void* method, void* arg) {
    if (method)
        return ((void* (*)(void*))method)(arg);
    return (void*)1;
}
#pragma pop

extern "C" void fn_8001D66C(void* param_1, void* param_2) {
    fpcMtd_Method(*(void**)((u8*)param_1 + 0x10), param_2);
}

extern "C" void* fn_8001D690(void* param_1) {
    void* result = nullptr;
    
    if (*(s8*)((u8*)param_1 + 0x1a8) == 0) {
        void* temp = fn_8001C010();
        fn_8001C008((u8*)param_1 + 0xbc);
        result = fpcMtd_Method(*(void**)((u8*)*(void**)((u8*)param_1 + 0xb8) + 0x10), param_1);
        fn_8001C008(temp);
    }
    
    return result;
}

extern "C" void* fn_8001D57C_ret(void*, void*);
extern "C" void* fn_8001D708(void* param_1) {
    extern void* fn_8001D57C(void*, void*);
    
    void* temp = fn_8001C010();
    fn_8001C008((u8*)param_1 + 0xbc);
    void* result = fn_8001D57C(*(void**)((u8*)param_1 + 0xb8), param_1);
    fn_8001C008(temp);
    return result;
}

#pragma push
#pragma dont_inline off
#pragma auto_inline off
#pragma inline_max_size(500)
extern "C" void* fn_8001D76C(void*);
static inline void* findCreatingNode(void* node) {
    u8* p = (u8*)node;
    if (p && fpcBs_Is_JustOfType(g_fpcNd_type, *(void**)(p + 0xb4))) {
        void* layer = p + 0xbc;
        if (!fn_8001BFBC(layer))
            return fn_8001C518(layer, (void*)fn_8001D76C, nullptr);
        return node;
    }
    return nullptr;
}

extern "C" void* fn_8001D76C(void* node) {
    return findCreatingNode(node);
}

extern "C" BOOL fpcNd_IsDeleteTiming(void* node) {
    if ((s32)lbl_802FBA08 == 1 && findCreatingNode(node))
        return FALSE;
    return TRUE;
}
#pragma pop

extern "C" void fn_8001D890(void* param_1) {
    fn_8001D5B8(*(void**)((u8*)param_1 + 0xb8), param_1);
}

extern "C" BOOL fn_8001D8B8(void* node) {
    u8* p = (u8*)node;
    if (!fn_8001BF80(p + 0xbc) && fn_8001D5F4(*(void**)(p + 0xb8), node) == TRUE) {
        *(u32*)(p + 0xb4) = 0;
        return fn_8001C094((NaviLayer*)(p + 0xbc));
    }
    return FALSE;
}

extern "C" void* fn_8001D91C(void* param_1) {
    if (*(s8*)((u8*)param_1 + 0xc) == 0) {
        void* r31 = *(void**)((u8*)param_1 + 0x10);
        void* temp = fn_8001AC84(&g_fpcNd_type);
        *(void**)((u8*)param_1 + 0xb4) = temp;
        *(void**)((u8*)param_1 + 0xb8) = *(void**)((u8*)r31 + 0x1c);
        fpcLy_CreateLayer((NaviLayer*)((u8*)param_1 + 0xbc), param_1, (node_list_class*)((u8*)param_1 + 0xe8), 0x10);
        *(u8*)((u8*)param_1 + 0x1a8) = 0;
    }
    
    void* temp2 = fn_8001C010();
    fn_8001C008((void*)((u8*)param_1 + 0xbc));
    void* result = fn_8001D630(*(void**)((u8*)param_1 + 0xb8), param_1);
    fn_8001C008(temp2);
    return result;
}

extern "C" int fn_8001D9C0(void* request) {
    int* id = (int*)((u8*)request + 0x54);
    if (fn_8001B0B0(*id) == TRUE)
        return 0;
    return fpcEx_IsExist(*id) == TRUE ? 2 : 3;
}

extern "C" u32 fn_8001DA1C(void* param_1) {
    *(u32*)((u8*)param_1 + 0x54) = fn_8001F26C(
        *(u32*)((u8*)param_1 + 0x50),
        *(s16*)((u8*)param_1 + 0x58),
        *(u32*)(*(u32*)((u8*)param_1 + 0x3c) + 0xc),
        param_1,
        *(u32*)((u8*)param_1 + 0x5c)
    );
    
    u32 lz = __cntlzw(-1 - *(u32*)((u8*)param_1 + 0x54));
    return (lz >> 5) + 2;
}

extern "C" u32 fn_8001DA78(void) {
    return 2;
}

extern "C" u32 fn_8001DB08(void) {
    return 2;
}

extern "C" u32 fn_8001DB10(void) {
    return 2;
}

#pragma push
#pragma opt_common_subs off
extern "C" s32 fn_801153EC(void*, void*, void*);
#pragma push
#pragma opt_common_subs off
extern "C" inline s32 fn_8001DB18(void* p) {
    s32 result = fn_801153EC((char*)p + 0x30, *(void**)((char*)p + 0x38), p);
    if (result == 2) {
        result = fn_8001DB18(p);
    }
    return result;
}
#pragma pop

extern "C" s32 fn_8001DB18(void*);
extern "C" s32 fn_8001DC20(void* p) {
    s32 ret = fn_8001DB18(p);
    switch (ret) {
    case 0:
    case 1:
        return 0;
    case 4:
        return 2;
    case 3:
    case 5:
        return 3;
    }
    return ret;
}

extern "C" void fn_8001BFE0(void*);
extern "C" s32 fn_8001DC84(void* param_1) {
    fn_8001BFE0(*(void**)((u8*)param_1 + 0x50));
    fn_8001BEA4((u8*)param_1 + 0x14);
    cTg_SingleCut((create_tag_class*)param_1);
    void* p = *(void**)((u8*)param_1 + 0x3c);
    if (p != NULL) {
        void* q = *(void**)((u8*)p + 8);
        if (q != NULL && (s32)fpcMtd_Method(q, param_1) == 0) {
            return 0;
        }
    }
    cMl_free(param_1);
    return 1;
}

extern "C" s32 fn_8001DD00(void* param_1) {
    void* p = *(void**)((u8*)param_1 + 0x3c);
    if (p != NULL && (s32)fpcMtd_Method(*(void**)((u8*)p + 4), param_1) == 0) {
        return 0;
    }
    fn_8001BFE0(*(void**)((u8*)param_1 + 0x50));
    fn_8001BEA4((u8*)param_1 + 0x14);
    cTg_SingleCut((create_tag_class*)param_1);
    p = *(void**)((u8*)param_1 + 0x3c);
    if (p != NULL) {
        void* q = *(void**)((u8*)p + 8);
        if (q != NULL && (s32)fpcMtd_Method(q, param_1) == 0) {
            return 0;
        }
    }
    cMl_free(param_1);
    return 1;
}

#pragma inline on
#pragma inline_depth(8)
#pragma inline_max_size(4000)
extern "C" s32 fn_8001DDA4() {
    u8* node = lbl_80205758[0];
    while (node) {
        u8* request = *(u8**)(node + 0xc);
        s32 (**methods)(void*) = *(s32 (***)(void*))(request + 0x3c);
        switch (methods[0](request)) {
        case 3:
        case 5:
            node = node ? *(u8**)(node + 8) : 0;
            {
                void** table = *(void***)(request + 0x3c);
                int ok;
                if (table && !(s32)fpcMtd_Method(table[1], request)) {
                    ok = 0;
                } else {
                fn_8001BFE0(*(void**)(request + 0x50));
                fn_8001BEA4(request + 0x14);
                cTg_SingleCut((create_tag_class*)request);
                table = *(void***)(request + 0x3c);
                if (table && table[2] && !(s32)fpcMtd_Method(table[2], request)) {
                    ok = 0;
                } else {
                    cMl_free(request);
                    ok = 1;
                }
                }
                if (!ok) return 0;
            }
            break;
        case 4:
            node = node ? *(u8**)(node + 8) : 0;
            {
                void** table = *(void***)(request + 0x3c);
                int ok;
                fn_8001BFE0(*(void**)(request + 0x50));
                fn_8001BEA4(request + 0x14);
                cTg_SingleCut((create_tag_class*)request);
                table = *(void***)(request + 0x3c);
                if (table && table[2] && !(s32)fpcMtd_Method(table[2], request)) {
                    ok = 0;
                } else {
                    cMl_free(request);
                    ok = 1;
                }
                if (!ok) return 0;
            }
            break;
        default:
            node = node ? *(u8**)(node + 8) : 0;
            break;
        }
    }
    return 1;
}
#pragma inline_max_size(500)
#pragma inline_bottom_up on
extern "C" u8* lbl_80205758[4];

extern "C" s32 fn_8001E628(u32 param_1, s16 param_2, u32 param_3) {
    u8* p;
    u8* node;
    for (node = lbl_80205758[0]; node != 0; node = node != 0 ? *(u8**)(node + 8) : 0) {
        p = *(u8**)(node + 0xc);
        if (*(s32*)(p + 0x40) == 2 && *(u32*)(p + 0x44) == param_1) {
            if (*(u32*)(p + 0x54) == 0xFFFFFFFE) {
                *(s16*)(p + 0x58) = param_2;
                *(u32*)(p + 0x5c) = param_3;
                return 1;
            }
            return 0;
        }
    }
    return 0;
}

extern "C" s32 cTg_IsUse__FP16create_tag_class(void*);
extern "C" s32 fpcPi_IsInQueue(void* param_1) {
    return cTg_IsUse__FP16create_tag_class(param_1);
}

extern "C" s32 fpcPi_Delete(void* param_1) {
    extern u8 lbl_802FBA10[8];
    cTg_SingleCut((create_tag_class*)param_1);
    fn_8001BEA4((u8*)param_1 + 0x14);
    *(u32*)((u8*)param_1 + 0x30) = *(u32*)lbl_802FBA10;
    *(u16*)((u8*)param_1 + 0x34) = *(u16*)(lbl_802FBA10 + 4);
    *(u16*)((u8*)param_1 + 0x36) = *(u16*)(lbl_802FBA10 + 6);
    return 1;
}

extern "C" s32 fn_8001E7D8(void* param_1, void* param_2, u32 param_3, u16 param_4, u16 param_5) {
    s32 ok;
    if (param_3 < 0xfffffffe && param_4 < 0xfffe && param_5 < 0xfffe) {
        ok = 1;
    } else {
        ok = 0;
    }
    if (!ok) {
        return 0;
    }
    u8* p = (u8*)param_1;
    *(u32*)(p + 0x30) = param_3;
    *(u16*)(p + 0x34) = param_4;
    *(u16*)(p + 0x36) = param_5;
    *(u32*)(p + 0x38) = *(u32*)(p + 0x30);
    *(u16*)(p + 0x3c) = *(u16*)(p + 0x34);
    *(u16*)(p + 0x3e) = *(u16*)(p + 0x36);
    cTg_Create__FP16create_tag_classPv(param_1, param_2);
    fn_8001EB28(p + 0x14, (void*)fpcPi_Delete, p);
    return 1;
}

extern void* lbl_80205810[];
extern "C" void* fn_8001E884(s16 param_1) {
    return lbl_80205810[param_1];
}

extern "C" void* fn_8001E89C(void* param_1, s16* param_2) {
    if (((s16*)param_1)[4] == *param_2) {
        return param_1;
    }
    return 0;
}

extern "C" void* fn_8001E8B4(void* param_1, u32* param_2) {
    if (((u32*)param_1)[1] == *param_2) {
        return param_1;
    }
    return 0;
}

extern "C" s32 fpcLnTg_Move(void* param_1, s32 param_2) {
    if (*(s32*)((u8*)param_1 + 0x14) != param_2) {
        fpcLnTg_QueueTo(param_1);
        return fpcLnTg_ToQueue(param_1, param_2);
    }
    return 1;
}

extern "C" void fpcLnTg_QueueTo(void* param_1) {
    cTg_SingleCutFromTree((create_tag_class*)param_1);
    ((s32*)param_1)[5] = -1;
}

extern "C" s32 fpcLnTg_ToQueue(void* param_1, s32 param_2) {
    extern char g_fpcLn_Queue;
    if (cTg_AdditionToTree((node_lists_tree_class*)&g_fpcLn_Queue, param_2, (create_tag_class*)param_1)) {
        *(s32*)((u8*)param_1 + 0x14) = param_2;
        return 1;
    }
    return 0;
}

extern "C" void fn_8001E9B0(void*, void*);
extern "C" void fn_8001E9B0(void* param_1, void*) {
    cTg_SingleCutFromTree((create_tag_class*)param_1);
    ((s32*)param_1)[5] = -1;
}

extern "C" void* fn_8001E9E4(void* param_1, void* param_2) {
    extern void* fn_8011580C(void*, void*);
    void* p = *(void**)(*(u8**)((u8*)param_1 + 0xc) + 0x2c);
    void* temp = fn_8001C010();
    fn_8001C008(p);
    void* result = fn_8011580C(param_1, param_2);
    fn_8001C008(temp);
    return result;
}

extern "C" void fn_8001EA5C(int param_1) {
    extern char g_fpcLn_Queue;
    int local[2];
    local[0] = param_1;
    local[1] = 0;
    fn_80115178((void*)&g_fpcLn_Queue, (void*)fn_8001E9E4, local);
}

extern "C" BOOL fn_8001EA98(void* list, bool (*method)(void*)) {
    return fn_80114C5C(list, (void*)method, 0);
}

extern "C" int fn_8001EABC(void* p) {
    struct Obj {
        u8 pad[0x14];
        int (*func)(u32);
        u32 arg;
    };
    return ((Obj*)p)->func(((Obj*)p)->arg);
}

extern "C" void cTg_Addition__FP15node_list_classP16create_tag_class(void*, void*);
extern "C" void fn_8001EAE8(void* param_1, void* param_2) {
    cTg_Addition__FP15node_list_classP16create_tag_class(param_1, param_2);
}

extern "C" void fn_8001EB08(void) {
    cTg_SingleCut__FP16create_tag_class();
}

extern "C" int fn_8001EB28(void* p, void* a, void* b) {
    cTg_Create__FP16create_tag_classPv(p, p);
    *(void**)((u8*)p + 0x14) = a;
    *(void**)((u8*)p + 0x18) = b;
    return 1;
}

extern "C" s32 fn_8001EB7C(void* p, u8 mask) {
    u32 v = mask & ((u8*)p)[0xb];
    u32 ne = ((v - mask) | (mask - v)) >> 31;
    return (u32)__cntlzw(ne) >> 5;
}

extern "C" void fn_8001EC84(u8* p) {
    p[0xb] = 0;
}

extern "C" BOOL fn_8001EDE4(void);
extern "C" BOOL fn_8001EDE4(void)
{
    return TRUE;
}

extern "C" int fn_8001EF94(u8* p) {
    int (*fn)(u32, u32) = *(int (**)(u32, u32))(p + 0x58);
    if (fn != NULL && fn(*(u32*)(p + 0x40), *(u32*)(p + 0x5c)) == 0) {
        return 0;
    }
    return 2;
}

extern "C" u32 fn_8001EFE4(void) {
    return 2;
}

#pragma inline_depth(8)
extern "C" s32 fn_8001EFEC(void* p) {
    s32 phase = fn_8011527C((char*)p + 0x48, p);
    switch (phase) {
    case 1:
    case 3:
    case 5:
        break;
    case 2:
        {
            s32 phase = fn_8011527C((char*)p + 0x48, p);
            switch (phase) {
            case 1:
            case 3:
            case 5:
                break;
            case 2:
                {
                    s32 phase = fn_8011527C((char*)p + 0x48, p);
                    switch (phase) {
                    case 1:
                    case 3:
                    case 5:
                        break;
                    case 2:
                        {
                            s32 phase = fn_8011527C((char*)p + 0x48, p);
                            switch (phase) {
                            case 1:
                            case 3:
                            case 5:
                                break;
                            case 2:
                                {
                                    s32 phase = fn_8011527C((char*)p + 0x48, p);
                                    switch (phase) {
                                    case 1:
                                    case 3:
                                    case 5:
                                        break;
                                    case 2:
                                        {
                                            s32 phase = fn_8011527C((char*)p + 0x48, p);
                                            switch (phase) {
                                            case 1:
                                            case 3:
                                            case 5:
                                                break;
                                            case 2:
                                                {
                                                    s32 phase = fn_8011527C((char*)p + 0x48, p);
                                                    switch (phase) {
                                                    case 1:
                                                    case 3:
                                                    case 5:
                                                        break;
                                                    case 2:
                                                        {
                                                            s32 phase = fn_8011527C((char*)p + 0x48, p);
                                                            switch (phase) {
                                                            case 1:
                                                            case 3:
                                                            case 5:
                                                                break;
                                                            case 2:
                                                                {
                                                                    s32 phase = fn_8011527C((char*)p + 0x48, p);
                                                                    switch (phase) {
                                                                    case 1:
                                                                    case 3:
                                                                    case 5:
                                                                        break;
                                                                    case 2:
                                                                        return fn_8001EFEC(p);
                                                                    case 4:
                                                                        phase = 4;
                                                                    }
                                                                    return phase;
                                                                }
                                                            case 4:
                                                                phase = 4;
                                                            }
                                                            return phase;
                                                        }
                                                    case 4:
                                                        phase = 4;
                                                    }
                                                    return phase;
                                                }
                                            case 4:
                                                phase = 4;
                                            }
                                            return phase;
                                        }
                                    case 4:
                                        phase = 4;
                                    }
                                    return phase;
                                }
                            case 4:
                                phase = 4;
                            }
                            return phase;
                        }
                    case 4:
                        phase = 4;
                    }
                    return phase;
                }
            case 4:
                phase = 4;
            }
            return phase;
        }
    case 4:
        phase = 4;
    }
    return phase;
}

extern "C" BOOL fn_8001F25C(void) {
    return TRUE;
}

extern "C" BOOL fn_8001F264(void) {
    return TRUE;
}

extern "C" void fn_8001F37C(void)
{
    extern s32 fragmentID;
    if (fragmentID != -2) {
        __unregister_fragment(fragmentID);
        fragmentID = 0;
    }
}

extern "C" f32 fn_8001F3AC(void)
{
    extern f32 lbl_802FFCC0;
    
    void* ptr = lbl_802B7CA0;
    if (*(u8*)((u8*)ptr + 0x1418) != 0) {
        s8 idx = *(s8*)((u8*)ptr + 0x13c0);
        ptr = *(void**)((u8*)ptr + idx * 0x34 + 0x13e4);
    } else {
        ptr = NULL;
    }
    
    if (ptr != NULL) {
        return *(f32*)((u8*)ptr + 0xc8);
    } else {
        return lbl_802FFCC0;
    }
}

extern "C" void fn_8001F3F4(u8* param_1, f32 param_2) {
    *(f32*)(param_1 + 0x8) = param_2;
    param_1[4] |= 0x1;
}

extern "C" void fn_8001F450(u8* param_1, f32 param_2) {
    *(f32*)(param_1 + 0xc) = param_2;
    param_1[4] |= 0x2;
}

extern "C" void fn_8001F4AC(u8* param_1, f32 param_2) {
    *(f32*)(param_1 + 0x10) = param_2;
    param_1[4] |= 0x4;
}

extern "C" void fn_8001F508(u8* param_1, f32 param_2) {
    *(f32*)(param_1 + 0x14) = param_2;
    param_1[4] |= 0x8;
}

extern "C" void fn_8001F51C(void* param_1, f32* out) {
    struct Ent { u8 pad[0x20]; u8* obj; u8 pad2[0x10]; };
    struct Mgr { u8 pad[0x13c0]; s8 idx; u8 pad1[3]; Ent ents[1]; };
    extern u8 lbl_802B7CA0[];
    extern f32 lbl_802FFCC0;
    Mgr* m = (Mgr*)lbl_802B7CA0;
    u8* obj;
    if ((int)lbl_802B7CA0[0x1418] != 0) {
        obj = m->ents[m->idx].obj;
    } else {
        obj = 0;
    }
    if (obj == 0) {
        f32 z = lbl_802FFCC0;
        out[0] = z;
        out[1] = z;
        out[2] = z;
    }
    out[0] = *(f32*)(obj + 0xd8);
    out[1] = *(f32*)(obj + 0xdc);
    out[2] = *(f32*)(obj + 0xe0);
}

extern "C" void fn_8001F580(u8* param_1, f32* in) {
    f32 x = in[0];
    f32 y = in[1];
    *(f32*)(param_1 + 0x18) = x;
    x = in[2];
    *(f32*)(param_1 + 0x1c) = y;
    *(f32*)(param_1 + 0x20) = x;
    param_1[4] |= 0x10;
}

extern "C" void fn_8001F5A8(void* param_1, f32* out) {
    struct Ent { u8 pad[0x20]; u8* obj; u8 pad2[0x10]; };
    struct Mgr { u8 pad[0x13c0]; s8 idx; u8 pad1[3]; Ent ents[1]; };
    extern u8 lbl_802B7CA0[];
    extern f32 lbl_802FFCC0;
    extern f32 lbl_802FFCC4;
    Mgr* m = (Mgr*)lbl_802B7CA0;
    u8* obj;
    if ((int)lbl_802B7CA0[0x1418] != 0) {
        obj = m->ents[m->idx].obj;
    } else {
        obj = 0;
    }
    if (obj == 0) {
        f32 o = lbl_802FFCC4;
        f32 z = lbl_802FFCC0;
        out[0] = z;
        out[1] = o;
        out[2] = z;
    }
    out[0] = *(f32*)(obj + 0xf0);
    out[1] = *(f32*)(obj + 0xf4);
    out[2] = *(f32*)(obj + 0xf8);
}

extern "C" void fn_8001F610(u8* param_1, f32* in) {
    f32 x = in[0];
    f32 y = in[1];
    *(f32*)(param_1 + 0x24) = x;
    x = in[2];
    *(f32*)(param_1 + 0x28) = y;
    *(f32*)(param_1 + 0x2c) = x;
    param_1[4] |= 0x20;
}

extern "C" void fn_8001F638(void* param_1, f32* out) {
    struct Ent { u8 pad[0x20]; u8* obj; u8 pad2[0x10]; };
    struct Mgr { u8 pad[0x13c0]; s8 idx; u8 pad1[3]; Ent ents[1]; };
    extern u8 lbl_802B7CA0[];
    extern f32 lbl_802FFCC0;
    extern f32 lbl_802FFCC4;
    Mgr* m = (Mgr*)lbl_802B7CA0;
    u8* obj;
    if ((int)lbl_802B7CA0[0x1418] != 0) {
        obj = m->ents[m->idx].obj;
    } else {
        obj = 0;
    }
    if (obj == 0) {
        f32 o = lbl_802FFCC4;
        f32 z = lbl_802FFCC0;
        out[0] = z;
        out[1] = z;
        out[2] = o;
    }
    out[0] = *(f32*)(obj + 0xe4);
    out[1] = *(f32*)(obj + 0xe8);
    out[2] = *(f32*)(obj + 0xec);
}

extern "C" void fn_8001F6A0(u8* param_1, f32* in) {
    f32* d = (f32*)(param_1 + 0x30);
    d[0] = in[0];
    d[1] = in[1];
    d[2] = in[2];
    param_1[4] |= 0x40;
}

extern "C" f32 fn_8001F6C8(void) {
    struct Ent { u8 pad[0x20]; u8* obj; u8 pad2[0x10]; };
    struct Mgr { u8 pad[0x13c0]; s8 idx; u8 pad1[3]; Ent ents[1]; };
    extern u8 lbl_802B7CA0[];
    extern f32 lbl_802FFCC0;
    extern f32 lbl_802FFCD0;
    Mgr* m = (Mgr*)lbl_802B7CA0;
    u8* obj;
    if ((int)lbl_802B7CA0[0x1418] != 0) {
        obj = m->ents[m->idx].obj;
    } else {
        obj = 0;
    }
    if (obj == 0) {
        return lbl_802FFCC0;
    }
    return lbl_802FFCD0 * (f32)*(s16*)(obj + 0xfc);
}

extern "C" void fn_8001F73C(u8* param_1, f32 param_2) {
    *(f32*)(param_1 + 0x3c) = param_2;
    param_1[4] |= 0x80;
}

extern "C" void fn_8001F750(u8* param_1, u32 param_2) {
    *(u32*)(param_1 + 8) = param_2;
    param_1[4] |= 1;
}

extern "C" void fn_8001F764(u8* param_1, f32* param_2) {
    f32 x = param_2[0];
    f32 y = param_2[1];
    *(f32*)(param_1 + 0x14) = x;
    x = param_2[2];
    *(f32*)(param_1 + 0x18) = y;
    *(f32*)(param_1 + 0x1c) = x;
    param_1[4] |= 2;
}

extern "C" void fn_8001F78C(u8* param_1, u8* param_2) {
    u8 uVar1 = param_2[1];
    param_1[0x20] = param_2[0];
    u8 uVar2 = param_2[2];
    param_1[0x21] = uVar1;
    uVar1 = param_2[3];
    param_1[0x22] = uVar2;
    param_1[0x23] = uVar1;
    param_1[4] |= 4;
}

extern "C" void fn_8001F7BC(u8* param_1, u32 param_2, f32 param_3, f32 param_4) {
    *(f32*)(param_1 + 0x24) = param_3;
    *(f32*)(param_1 + 0x28) = param_4;
    *(u32*)(param_1 + 0xc) = param_2;
    param_1[4] |= 8;
}

extern "C" void fn_8001F7D8(u8* param_1, u32 param_2, f32 param_3) {
    *(f32*)(param_1 + 0x2c) = param_3;
    *(u32*)(param_1 + 0x10) = param_2;
    param_1[4] |= 0x10;
}

extern "C" void fn_8001F7F0(int param_1, f32* param_2) {
    f32 t0, t1, t2;
    t0 = param_2[0], t1 = param_2[1];
    *(f32*)(param_1 + 0x30) = t0;
    t2 = param_2[2];
    *(f32*)(param_1 + 0x34) = t1;
    *(f32*)(param_1 + 0x38) = t2;
    *(u8*)(param_1 + 4) |= 0x20;
}

extern "C" void* fn_8001F818(void* param_1) {
    void* q = *(void**)((char*)param_1 + 4);
    if (q != nullptr) {
        return q;
    }
    return nullptr;
}

extern "C" u32 fn_8001F82C(void* param_1, u8 param_2) {
    if (param_2 == 0) {
        return 0;
    }
    if (param_2 > 8) {
        return 0;
    }
    return *(u32*)((char*)param_1 + param_2 * 4 + 4);
}

extern "C" void fn_80132858(void*, int);
extern char lbl_80205A6C[];
extern "C" void* fn_8001F854(void* param_1, s16 param_2) {
    if (param_1 != nullptr) {
        *(void**)param_1 = (void*)lbl_80205A6C;
        fn_80132858(param_1, 0);
        if (param_2 > 0) {
            fn_8015AB1C(param_1);
        }
    }
    return param_1;
}

extern "C" void fn_80132778(void*, int);
extern char lbl_80205B18[];
extern "C" void* fn_8001F8B4(void* param_1, s16 param_2) {
    if (param_1 != nullptr) {
        *(void**)param_1 = (void*)lbl_80205B18;
        fn_80132778(param_1, 0);
        if (param_2 > 0) {
            fn_8015AB1C(param_1);
        }
    }
    return param_1;
}

extern "C" void* __nw__FUl(unsigned long);
extern char lbl_80291320[];
extern char lbl_802911E4[];
extern char lbl_802912A4[];
#pragma push
#pragma use_lmw_stmw off
extern "C" int fn_8001F914(u8* self, void** dest, int unused, int type) {
    u8* p = *(u8**)(self + 4);
    if (!p) return 1;
    void** out = dest;
    if (type == 3) {
        void* result;
        if (*(void**)(p + 4)) {
            result = *(void**)(p + 4);
        } else {
            u8* obj = (u8*)__nw__FUl(0x40);
            if (obj) {
                *(void* volatile*)obj = lbl_80291320;
                *(void* volatile*)obj = lbl_802911E4;
                *(void* volatile*)obj = lbl_80205B18;
                obj[4] = 0;
            }
            *(void**)(p + 4) = obj;
            result = *(void**)(p + 4);
        }
        *out = result;
    } else if (type == 5) {
        void* result;
        if (p[1] >= 8) result = 0;
        else {
            u8* obj = (u8*)__nw__FUl(0x3c);
            if (obj) {
                *(void* volatile*)obj = lbl_80291320;
                *(void* volatile*)obj = lbl_802912A4;
                *(void* volatile*)obj = lbl_80205A6C;
                obj[4] = 0;
            }
            if (!obj) result = 0;
            else {
                ((void**)(p + 8))[p[1]++] = obj;
                result = obj;
            }
        }
        *out = result;
    }
    return *out ? 0 : 1;
}

extern char lbl_802058D0[];
extern char lbl_8029138C[];
extern char lbl_802059DC[ ];
extern char lbl_8020597C[];
extern char lbl_8029308C[];
extern char lbl_80292F5C[];
extern char lbl_80291484[];
extern char lbl_80292CAC[];
extern char lbl_802FBA18[4];
extern char lbl_802FBA1C[4];
extern double lbl_802FFCE0;
extern "C" void* fn_80132A3C(void*);
extern "C" void fn_80132D1C(void*, void*);
extern "C" u8* fn_8001FA4C(u8* p) {
    static char file[] = "d_demo.cpp";
    static char demoCheck[] = "g_demo != 0";
    static char systemCheck[] = "mSystem != 0";
    static char controlCheck[] = "mControl != 0";
    static char stageCheck[] = "mStage != 0";
    static char factoryCheck[] = "mFactory != 0";
    void** slots = (void**)p;
    p[0x10] = 0;
    p[0x11] = 0;
    slots[5] = 0;
    for (int i = 0; i < 10; i++) slots[i + 6] = 0;
    void** obj0 = (void**)::operator new(8);
    if (obj0) {
        *(void* volatile*)obj0 = lbl_80291320;
        *(void* volatile*)obj0 = lbl_8029138C;
        obj0[0] = lbl_802059DC;
        obj0[1] = 0;
    }
    slots[0] = obj0;
    if (!slots[0]) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), file, 646, lbl_802FBA18, systemCheck);
        OSPanic(file, 646, lbl_802FBA1C);
    }
    void** obj1 = (void**)::operator new(248);
    if (obj1) {
        obj1 = (void**)fn_80132A3C(obj1);
    }
    slots[1] = obj1;
    if (!slots[1]) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), file, 648, lbl_802FBA18, controlCheck);
        OSPanic(file, 648, lbl_802FBA1C);
    }
    void** obj2 = (void**)::operator new(16);
    if (obj2) {
        void* parent = slots[0];
        *(void* volatile*)obj2 = lbl_8020597C;
        obj2[1] = 0;
        obj2[2] = 0;
        obj2[0] = lbl_8029308C;
        obj2[3] = parent;
    }
    slots[2] = obj2;
    if (!slots[2]) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), file, 650, lbl_802FBA18, stageCheck);
        OSPanic(file, 650, lbl_802FBA1C);
    }
    void** obj3 = (void**)::operator new(20);
    if (obj3) {
        *(void* volatile*)obj3 = lbl_80292F5C;
        obj3[0] = lbl_80291484;
        ((void* volatile*)obj3)[2] = 0;
        ((void* volatile*)obj3)[3] = 0;
        obj3[1] = 0;
        obj3[2] = obj3 + 2;
        obj3[3] = obj3 + 2;
        obj3[4] = lbl_80292CAC;
    }
    slots[3] = obj3;
    if (!slots[3]) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), file, 653, lbl_802FBA18, factoryCheck);
        OSPanic(file, 653, lbl_802FBA1C);
    }
    *(double*)((u8*)slots[1] + 0x58) = lbl_802FFCE0;
    void** control = (void**)slots[1];
    u8* list = (u8*)slots[3];
    void* link = !list ? 0 : list + 16;
    control[3] = list;
    control[25] = link;
    fn_80132D1C(slots[3], slots[2]);
    ((void**)slots[0])[1] = p + 16;
    slots[16] = 0;
    return p;
}

extern "C" void fn_8001FFB8(void*);
extern "C" void* fn_8001FCF0(void* ptr, s16 flag) {
    struct Item { virtual ~Item(); };
    struct Work {
        Item* slots[4];
        u8 mode, count;
        Item* current;
        Item* stack[256];
    };
    if (ptr) {
        fn_8001FFB8(ptr);
        delete ((Work*)ptr)->slots[3];
        delete ((Work*)ptr)->slots[2];
        delete ((Work*)ptr)->slots[1];
        delete ((Work*)ptr)->slots[0];
        if (&((Work*)ptr)->mode) {
            if (((Work*)ptr)->current) {
                delete ((Work*)ptr)->current;
                ((Work*)ptr)->current = 0;
            }
            while (((Work*)ptr)->count) {
                delete ((Work*)ptr)->stack[--((Work*)ptr)->count];
            }
        }
        if (flag > 0) fn_8015AB1C(ptr);
    }
    return ptr;
}

#pragma pop
extern "C" void fn_801329B4(void*, int);
extern char lbl_802059DC[];
extern "C" void* fn_8001FE38(void* param_1, s16 param_2) {
    if (param_1 != nullptr) {
        *(void**)param_1 = (void*)lbl_802059DC;
        fn_801329B4(param_1, 0);
        if (param_2 > 0) {
            fn_8015AB1C(param_1);
        }
    }
    return param_1;
}

extern "C" void fn_80132E20(void*, void*);
extern "C" void fn_80132E74(void*, int);
extern "C" u8 fn_801678C8(void*, int*, int);
extern "C" void fn_8013AE14(void*, int);
extern "C" void fn_80132BBC(void*, u32, f32);
extern "C" void fn_80132B3C(void*, u32, f32);
extern "C" void OSReport_Error(const char*, ...);
extern char lbl_80205924[];
extern "C" int fn_8001FE98(u8* p, int id, u32 mode, f32 scale) {
    u32 context[7];
    fn_80132E20(context, *(void**)(p + 4));
    int key = id;
    if (!fn_801678C8(context, &key, 0)) {
        OSReport_Error(lbl_80205924);
        fn_80132E74(context, -1);
        return 0;
    }
    fn_8013AE14(*(void**)(p + 4), 0);
    u8* obj;
    if (!mode) {
        obj = *(u8**)(p + 4);
        obj[0x74] = obj[0x75] = 0;
    } else {
        obj = *(u8**)(p + 4);
        obj[0x74] = obj[0x75] = 1;
        obj = *(u8**)(p + 4);
        fn_80132BBC(obj, mode, scale);
        fn_80132B3C(obj, mode, scale);
    }
    *(int*)(p + 0x3c) = 0;
    *(int*)(p + 0x38) = id;
    *(int*)(p + 0x40) = 1;
    fn_80132E74(context, -1);
    return 1;
}

extern u8 lbl_80205BB0[];
extern u8 lbl_802FBA68[];
extern "C" void* fn_800200E4(s16 a, s8 b) {
    u8* p = lbl_80205BB0;
    s32 i;
    for (i = 0; i < 65; i++) {
        if (*(s16*)(p + 8) == a && *(s8*)(p + 0xa) == b) {
            return p;
        }
        p += 0xc;
    }
    return lbl_802FBA68;
}

extern "C" void fn_80020380(void);
extern "C" void* fn_80020344(void*, s16);
extern "C" void fn_80020340(void);
extern "C" void* fn_80020304(void*, s16);
extern "C" void fn_801E0DB8(void*, void (*)(void), void* (*)(void*, s16), int, int);
extern "C" void* fn_800201C8(u8* p) {
    extern void *lbl_802FEC60;
    extern void *lbl_802FEC64;
    extern void *lbl_802FEC68;
    extern void *g_naviQuizArchive;
    extern void *lbl_802FEC70;
    extern void *g_naviBingoArchive;
    extern void *lbl_802FEC78;
    extern void *lbl_802FEC7C;
    extern void *lbl_802FEC80;
    extern void *lbl_802FEC84;
    extern void *lbl_802FEC88;
    extern void *g_naviSelectArchive;
    extern void *lbl_802FEC90;
    extern void *lbl_802FEC94;
    extern void *g_naviMenuStartArchive;
    extern void *g_messageWindowArchive;
    extern void *lbl_802FECA0;
    extern void *lbl_802FECA4;
    extern void *lbl_802FECA8;
    extern void *lbl_802FECAC;
    extern void *lbl_802FECB0;
    extern void *lbl_802FECB4;
    extern void *lbl_802FECB8;
    extern void *g_naviBackModeArchive;
    extern void *lbl_802FECC8;
    extern void *lbl_802FECCC;
    extern void *lbl_802FECD0;
    extern void *lbl_802FECD4;
    extern void *lbl_802FECD8;
    extern void *lbl_802FECDC;
    extern void *lbl_802FECE0;
    extern void *lbl_802FECE4;
    extern void *lbl_802FECE8;
    extern void *lbl_802FECEC;
    extern void *lbl_802FECF0;
    extern void *lbl_802FECF4;
    extern void *lbl_802FECF8;
    extern void *lbl_802FECFC;
    extern void *lbl_802FED00;
    extern void *lbl_802FED04;
    extern void *lbl_802FED08;
    extern void *lbl_802FED0C;
    extern void *lbl_802FED10;
    extern void *lbl_802FED14;
    extern void *lbl_802FED18;
    extern void *lbl_802FED1C;
    extern void *lbl_802FED20;
    extern void *lbl_802FED24;
    extern void *lbl_802FED28;
    extern void *lbl_802FED2C;
    extern void *lbl_802FED30;
    fn_801E0DB8(p + 0x10, fn_80020380, fn_80020344, 0x2C, 1);
    fn_801E0DB8(p + 0x5C, fn_80020340, fn_80020304, 0x34, 1);
    lbl_802FEC60 = 0;
    lbl_802FEC64 = 0;
    lbl_802FEC68 = 0;
    g_naviQuizArchive = 0;
    lbl_802FEC70 = 0;
    g_naviBingoArchive = 0;
    lbl_802FEC78 = 0;
    lbl_802FEC7C = 0;
    lbl_802FEC80 = 0;
    lbl_802FEC84 = 0;
    lbl_802FEC88 = 0;
    g_naviSelectArchive = 0;
    lbl_802FEC90 = 0;
    lbl_802FEC94 = 0;
    g_naviMenuStartArchive = 0;
    g_messageWindowArchive = 0;
    lbl_802FECA0 = 0;
    lbl_802FECA4 = 0;
    lbl_802FECA8 = 0;
    lbl_802FECAC = 0;
    lbl_802FECB0 = 0;
    lbl_802FECB4 = 0;
    lbl_802FECB8 = 0;
    g_naviBackModeArchive = 0;
    lbl_802FECC8 = 0;
    lbl_802FECCC = 0;
    lbl_802FECD0 = 0;
    lbl_802FECD4 = 0;
    lbl_802FECD8 = 0;
    lbl_802FECDC = 0;
    lbl_802FECE0 = 0;
    lbl_802FECE4 = 0;
    lbl_802FECE8 = 0;
    lbl_802FECEC = 0;
    lbl_802FECF0 = 0;
    lbl_802FECF4 = 0;
    lbl_802FECF8 = 0;
    lbl_802FECFC = 0;
    lbl_802FED00 = 0;
    lbl_802FED04 = 0;
    lbl_802FED08 = 0;
    lbl_802FED0C = 0;
    lbl_802FED10 = 0;
    lbl_802FED14 = 0;
    lbl_802FED18 = 0;
    lbl_802FED1C = 0;
    lbl_802FED20 = 0;
    lbl_802FED24 = 0;
    lbl_802FED28 = 0;
    lbl_802FED2C = 0;
    lbl_802FED30 = 0;
    return p;
}

extern "C" void fn_8015AB1C(void*);
extern "C" void* fn_80020304(void* ptr, s16 param_2) {
    if (ptr != nullptr && param_2 > 0) {
        fn_8015AB1C(ptr);
    }
    return ptr;
}

extern "C" void fn_80020340(void) {}

extern "C" void* fn_80020344(void* ptr, s16 param_2) {
    if (ptr != nullptr && param_2 > 0) {
        fn_8015AB1C(ptr);
    }
    return ptr;
}

extern "C" void fn_80020380(void) {}

extern "C" void fn_80020F9C(u32*);
extern u8 lbl_802BB0FC[];
extern u8 lbl_802BB924[];
extern u8 lbl_802C0490[];
extern u32 lbl_802FC710;
extern "C" void fn_80022DBC(int);
extern "C" void fn_800251D8(void*);
extern "C" void __PADDisableRecalibration(int);
extern "C" void fn_8004F9D8(void);
extern "C" void fn_8004FA30(void);
extern "C" void fn_800129BC(int, int, int);
#pragma dont_inline on
extern "C" int fn_80020384(void*, int mode) {
    u8* p = lbl_802B7CA0;
    int result = 0;
    u8 zero = 0;
    p[0x141d] = zero;
    p[0x344c] = 1;
    if (lbl_802BB0FC[0xec]) {
        *(int*)(lbl_802BB0FC + 0xf4) = 15;
        *(int*)(lbl_802BB0FC + 0x4c) |= 1;
    } else {
        *(int*)(lbl_802BB0FC + 0xf4) = zero;
        *(int*)(lbl_802BB0FC + 0x4c) |= 1;
        fn_80022DBC(30);
        fn_80020F9C((u32*)(lbl_802B7CA0 + 0x3400));
        fn_800251D8(lbl_802BB924);
        p[0x344c] = 0;

        u32 seed = lbl_802FC710 = lbl_802FC710 * 1664525 + 1013904223;
        int pick = ((seed & 0x7fff) * 6) >> 15;
        int* prev = (int*)(lbl_802B7CA0 + 0x343c);
        if (pick == *prev) {
            pick = (pick + 1) % 6;
        }
        *prev = pick;
        if (mode) {
            fn_8001A454(fn_8001A424(4), 4, 0, 5);
        } else {
            __PADDisableRecalibration(1);
            lbl_802C0490[5] = 0;
            fn_8004F9D8();
            fn_8004FA30();
            fn_800129BC(0, 0, 0);
        }
        result = 1;
    }
    return result;
}
#pragma dont_inline reset

extern "C" void fn_800204F0(void) {}

extern "C" void* fn_80020DA8(void*);
extern "C" void* fn_80020DD0(void*);
extern "C" void fn_800204F4(void) {
    extern void* lbl_802FECCC;
    extern void* lbl_802FECD0;
    extern void* lbl_802FECD4;
    extern void* lbl_802FECD8;
    extern void* lbl_802FECDC;
    extern void* lbl_802FECE0;
    extern void* lbl_802FECE4;
    extern void* lbl_802FECE8;
    extern void* lbl_802FECEC;
    extern void* lbl_802FECF0;
    extern void* lbl_802FECF4;
    extern void* lbl_802FECF8;
    extern void* lbl_802FECFC;
    extern void* lbl_802FED00;
    extern void* lbl_802FED04;
    extern void* lbl_802FED08;
    extern void* lbl_802FED0C;
    extern void* lbl_802FED10;
    extern void* lbl_802FED14;
    extern void* lbl_802FED18;
    extern void* lbl_802FED1C;
    extern void* lbl_802FED20;
    extern void* lbl_802FED24;
    extern void* lbl_802FED28;
    extern void* lbl_802FED2C;
    extern void* lbl_802FED30;
    struct Paths {
        char path0[28];
        char path1[28];
        char path2[24];
        char path3[24];
        char path4[28];
        char path5[24];
        char path6[28];
        char path7[28];
        char path8[32];
        char path9[32];
        char path10[32];
        char path11[32];
        char path12[24];
        char path13[28];
        char path14[28];
        char path15[32];
        char path16[24];
        char path17[28];
        char path18[28];
        char path19[32];
        char path20[32];
        char path21[32];
        char path22[24];
        char path23[28];
        char path24[36];
        char path25[32];
    };
    extern char lbl_80205EC0[];
    Paths& paths = *(Paths*)lbl_80205EC0;
    lbl_802FECCC = fn_80020DA8(paths.path1 - sizeof(paths.path0));
    lbl_802FECD0 = fn_80020DA8(paths.path1);
    lbl_802FECD4 = fn_80020DA8(paths.path2);
    lbl_802FECD8 = fn_80020DA8(paths.path3);
    lbl_802FECDC = fn_80020DA8(paths.path4);
    lbl_802FECE0 = fn_80020DA8(paths.path5);
    lbl_802FECE4 = fn_80020DA8(paths.path6);
    lbl_802FECE8 = fn_80020DA8(paths.path7);
    lbl_802FECEC = fn_80020DA8(paths.path8);
    lbl_802FECF0 = fn_80020DA8(paths.path9);
    lbl_802FECF4 = fn_80020DA8(paths.path10);
    lbl_802FECF8 = fn_80020DA8(paths.path11);
    lbl_802FECFC = fn_80020DA8(paths.path12);
    lbl_802FED00 = fn_80020DA8(paths.path13);
    lbl_802FED04 = fn_80020DA8(paths.path14);
    lbl_802FED08 = fn_80020DA8(paths.path15);
    lbl_802FED0C = fn_80020DA8(paths.path16);
    lbl_802FED10 = fn_80020DA8(paths.path17);
    lbl_802FED14 = fn_80020DA8(paths.path18);
    lbl_802FED18 = fn_80020DA8(paths.path19);
    lbl_802FED1C = fn_80020DA8(paths.path20);
    lbl_802FED20 = fn_80020DA8(paths.path21);
    lbl_802FED24 = fn_80020DA8(paths.path22);
    lbl_802FED28 = fn_80020DA8(paths.path23);
    lbl_802FED2C = fn_80020DD0(paths.path24);
    lbl_802FED30 = fn_80020DD0(paths.path25);
}

extern "C" int fn_80020658(void) {
    extern void* lbl_802FECCC;
    extern void* lbl_802FECD0;
    extern void* lbl_802FECD4;
    extern void* lbl_802FECD8;
    extern void* lbl_802FECDC;
    extern void* lbl_802FECE0;
    extern void* lbl_802FECE4;
    extern void* lbl_802FECE8;
    extern void* lbl_802FECEC;
    extern void* lbl_802FECF0;
    extern void* lbl_802FECF4;
    extern void* lbl_802FECF8;
    extern void* lbl_802FECFC;
    extern void* lbl_802FED00;
    extern void* lbl_802FED04;
    extern void* lbl_802FED08;
    extern void* lbl_802FED0C;
    extern void* lbl_802FED10;
    extern void* lbl_802FED14;
    extern void* lbl_802FED18;
    extern void* lbl_802FED1C;
    extern void* lbl_802FED20;
    extern void* lbl_802FED24;
    extern void* lbl_802FED28;
    extern void* lbl_802FED2C;
    extern void* lbl_802FED30;
    if ((s32)((u8*)lbl_802FECCC)[0xC] == 0 ||
        (s32)((u8*)lbl_802FECD0)[0xC] == 0 ||
        (s32)((u8*)lbl_802FECD4)[0xC] == 0 ||
        (s32)((u8*)lbl_802FECD8)[0xC] == 0 ||
        (s32)((u8*)lbl_802FECDC)[0xC] == 0 ||
        (s32)((u8*)lbl_802FECE0)[0xC] == 0 ||
        (s32)((u8*)lbl_802FECE4)[0xC] == 0 ||
        (s32)((u8*)lbl_802FECE8)[0xC] == 0 ||
        (s32)((u8*)lbl_802FECEC)[0xC] == 0 ||
        (s32)((u8*)lbl_802FECF0)[0xC] == 0 ||
        (s32)((u8*)lbl_802FECF4)[0xC] == 0 ||
        (s32)((u8*)lbl_802FECF8)[0xC] == 0 ||
        (s32)((u8*)lbl_802FECFC)[0xC] == 0 ||
        (s32)((u8*)lbl_802FED00)[0xC] == 0 ||
        (s32)((u8*)lbl_802FED04)[0xC] == 0 ||
        (s32)((u8*)lbl_802FED08)[0xC] == 0 ||
        (s32)((u8*)lbl_802FED0C)[0xC] == 0 ||
        (s32)((u8*)lbl_802FED10)[0xC] == 0 ||
        (s32)((u8*)lbl_802FED14)[0xC] == 0 ||
        (s32)((u8*)lbl_802FED18)[0xC] == 0 ||
        (s32)((u8*)lbl_802FED1C)[0xC] == 0 ||
        (s32)((u8*)lbl_802FED20)[0xC] == 0 ||
        (s32)((u8*)lbl_802FED24)[0xC] == 0 ||
        (s32)((u8*)lbl_802FED28)[0xC] == 0 ||
        (s32)((u8*)lbl_802FED2C)[0xC] == 0 ||
        (s32)((u8*)lbl_802FED30)[0xC] == 0) {
        return 0;
    }
    return 1;
}

extern "C" void fn_80020808(void) {
    struct MountCmd {
        u8 pad[0x1c];
        void* mArchive;
    };
    extern void* lbl_802FEC60;
    extern void* lbl_802FEC68;
    extern void* g_naviQuizArchive;
    extern void* lbl_802FEC70;
    extern void* g_naviBingoArchive;
    extern void* lbl_802FEC78;
    extern void* lbl_802FEC7C;
    extern void* lbl_802FEC80;
    extern void* lbl_802FEC84;
    extern void* lbl_802FEC88;
    extern void* g_naviSelectArchive;
    extern void* lbl_802FEC90;
    extern void* lbl_802FEC94;
    extern void* g_naviMenuStartArchive;
    extern void* g_messageWindowArchive;
    extern void* lbl_802FECA0;
    extern void* lbl_802FECA4;
    extern void* lbl_802FECA8;
    extern void* lbl_802FECAC;
    extern void* lbl_802FECB0;
    extern void* lbl_802FECB4;
    extern void* lbl_802FECB8;
    extern void* g_naviBackModeArchive;
    extern void* lbl_802FECC0;
    extern void* lbl_802FECC4;
    extern void* lbl_802FECC8;
    extern MountCmd* lbl_802FECCC;
    extern MountCmd* lbl_802FECD0;
    extern MountCmd* lbl_802FECD4;
    extern MountCmd* lbl_802FECD8;
    extern MountCmd* lbl_802FECDC;
    extern MountCmd* lbl_802FECE0;
    extern MountCmd* lbl_802FECE4;
    extern MountCmd* lbl_802FECE8;
    extern MountCmd* lbl_802FECEC;
    extern MountCmd* lbl_802FECF0;
    extern MountCmd* lbl_802FECF4;
    extern MountCmd* lbl_802FECF8;
    extern MountCmd* lbl_802FECFC;
    extern MountCmd* lbl_802FED00;
    extern MountCmd* lbl_802FED04;
    extern MountCmd* lbl_802FED08;
    extern MountCmd* lbl_802FED0C;
    extern MountCmd* lbl_802FED10;
    extern MountCmd* lbl_802FED14;
    extern MountCmd* lbl_802FED18;
    extern MountCmd* lbl_802FED1C;
    extern MountCmd* lbl_802FED20;
    extern MountCmd* lbl_802FED24;
    extern MountCmd* lbl_802FED28;
    extern MountCmd* lbl_802FED2C;
    extern MountCmd* lbl_802FED30;

    lbl_802FEC60 = lbl_802FECCC->mArchive;
    lbl_802FEC68 = lbl_802FECD0->mArchive;
    g_naviQuizArchive = lbl_802FECD4->mArchive;
    lbl_802FEC70 = lbl_802FECD8->mArchive;
    g_naviBingoArchive = lbl_802FECDC->mArchive;
    lbl_802FEC78 = lbl_802FECE0->mArchive;
    lbl_802FEC7C = lbl_802FECE4->mArchive;
    lbl_802FEC80 = lbl_802FECE8->mArchive;
    lbl_802FEC84 = lbl_802FECEC->mArchive;
    lbl_802FEC88 = lbl_802FECF0->mArchive;
    g_naviSelectArchive = lbl_802FECF4->mArchive;
    lbl_802FEC90 = lbl_802FECF8->mArchive;
    lbl_802FEC94 = lbl_802FECFC->mArchive;
    g_naviMenuStartArchive = lbl_802FED00->mArchive;
    g_messageWindowArchive = lbl_802FED04->mArchive;
    lbl_802FECA0 = lbl_802FED08->mArchive;
    lbl_802FECA4 = lbl_802FED0C->mArchive;
    lbl_802FECA8 = lbl_802FED10->mArchive;
    lbl_802FECAC = lbl_802FED14->mArchive;
    lbl_802FECB0 = lbl_802FED18->mArchive;
    lbl_802FECB4 = lbl_802FED1C->mArchive;
    lbl_802FECB8 = lbl_802FED20->mArchive;
    g_naviBackModeArchive = lbl_802FED24->mArchive;
    lbl_802FECC0 = lbl_802FED28->mArchive;
    lbl_802FECC4 = lbl_802FED2C->mArchive;
    lbl_802FECC8 = lbl_802FED30->mArchive;
}

extern "C" void* fn_80020DA8(void* param_1) {
    return mDoDvdThd_mountXArchive_create(param_1, 0, 2);
}

extern "C" void* fn_80020DD0(void* param_1) {
    return mDoDvdThd_mountXArchive_create(param_1, 0, 1);
}

extern "C" int fn_80020DF8(void* param_1) {
    int ret = fn_8006347C(param_1, lbl_802B7CA0 + 0x2200, 0x40, lbl_802061AC, 0, 0);
    if (ret == 0) {
        return 5;
    }
    return 2;
}

extern "C" int fn_80020E48(void* param_1) {
    int ret = fn_800636A0(param_1, lbl_802B7CA0 + 0x2200, 0x40);
    if (ret < 0) {
        return 5;
    }
    return ret > 0 ? 0 : 2;
}

extern "C" int fn_800636A0(void*, void*, int);
extern "C" int fn_8006347C(void*, void*, int, const char*, int, int);
extern "C" int fn_80021240(void*, const void*, int);
extern u8 lbl_802B7CA0[];
extern const char lbl_802061AC[];
extern const u8 lbl_802061C0[];
extern "C" int fn_80020E9C(void) {
    return 4;
}

extern "C" int fn_80020EA4(void* param_1, int param_2) {
    if (*(int*)((u8*)param_1 + 4) == 2) {
        return 4;
    }
    return fn_80021240(param_1, lbl_802061C0, param_2);
}

extern "C" int fn_80020EE4(void** param_1) {
    int ret = fn_8006347C(param_1[0], lbl_802B7CA0 + 0x2200, 0x40, lbl_802061AC, 0, (int)param_1[1]);
    int r = 2;
    if (ret == 0) {
        r = 5;
    }
    return r;
}

extern "C" int fn_80020F3C(void** param_1) {
    int ret = fn_800636A0(param_1[0], lbl_802B7CA0 + 0x2200, 0x40);
    if (ret < 0) {
        return 5;
    }
    return ret > 0 ? 0 : 2;
}

extern "C" int fn_80020F94()
{
	return 0;
}

extern "C" void fn_80020F9C(u32* param_1) {
    param_1[0] = 3;
    *(u8*)(param_1 + 2) = 0;
    *(u8*)((u8*)param_1 + 9) = 0;
    *(u16*)(param_1 + 1) = 0;
    *(u16*)((u8*)param_1 + 6) = 0;
    *(u8*)((u8*)param_1 + 10) = 0;
    param_1[3] = 3;
    *(u8*)(param_1 + 5) = 0;
    *(u8*)((u8*)param_1 + 0x15) = 0;
    *(u16*)(param_1 + 4) = 0;
    *(u16*)((u8*)param_1 + 0x12) = 0;
    *(u8*)((u8*)param_1 + 0x16) = 0;
    param_1[6] = 3;
    *(u8*)(param_1 + 8) = 0;
    *(u8*)((u8*)param_1 + 0x21) = 0;
    *(u16*)(param_1 + 7) = 0;
    *(u16*)((u8*)param_1 + 0x1e) = 0;
    *(u8*)((u8*)param_1 + 0x22) = 0;
    param_1[9] = 3;
    *(u8*)(param_1 + 0xb) = 0;
    *(u8*)((u8*)param_1 + 0x2d) = 0;
    *(u16*)(param_1 + 10) = 0;
    *(u16*)((u8*)param_1 + 0x2a) = 0;
    *(u8*)((u8*)param_1 + 0x2e) = 0;
    *(u8*)(param_1 + 0xc) = 1;
    *(u8*)((u8*)param_1 + 0x31) = 0;
}

extern "C" void JUTAssertion_showAssert_f(void*, const char*, int, const char*, ...);
extern "C" void fn_80007AB8(const char*, int, const char*, ...);
extern char lbl_80205668[];
extern char lbl_802FB9E0[3];
extern char lbl_802FB9E4[2];
extern char lbl_802FB9E8[5];

#pragma push
#pragma dont_inline off
#pragma auto_inline off
#pragma inline_depth(3)
#pragma inline_max_size(4000)
#pragma inline_max_total_size(20000)
// Puts a process in the deletion queue, if it agrees to be deleted, and tells its layer.
static inline BOOL fpcDt_ToQueue(base_process_class* proc) {
    if ((int)proc->unk_0xA != 1 && (s32)fpcBs_IsDelete(proc) == TRUE) {
        if (fpcPi_IsInQueue(&proc->mPi) == TRUE)
            fpcPi_Delete(&proc->mPi);
        proc->mDtTg.mpLayer = proc->mLyTg.mpLayer;
        fpcDtTg_ToDeleteQ(&proc->mDtTg);
        fn_8001BF94(proc->mLyTg.mpLayer); // fpcLy_DeletingMesg
        return TRUE;
    }
    return FALSE;
}

// Asks for a process to be deleted. A node process first cancels what's pending in its layer and
// deletes its child processes. Returns TRUE once the process is queued for deletion (or already was),
// FALSE when it can't be deleted yet and the caller has to try again.
extern "C" BOOL fpcDt_Delete(base_process_class* proc) {
    if ((int)proc->unk_0xA == 1)
        return FALSE;
    if (cTg_IsUse__FP16create_tag_class(&proc->mDtTg))
        return TRUE;
    if (fpcBs_Is_JustOfType(g_fpcNd_type, (void*)proc->mSubType)) {
        if (!fpcNd_IsDeleteTiming(proc))
            return FALSE;
        layer_class* layer = &((process_node_class*)proc)->mLayer;
        if (!fn_8001C148((u8*)layer)) { // fpcLy_Cancel
            JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), lbl_80205668, 198, lbl_802FB9E0, lbl_802FB9E4);
            fn_80007AB8(lbl_80205668, 198, lbl_802FB9E8); // OSPanic
        }
        if (!fpcLyIt_OnlyHere(layer, (int)fpcDt_Delete, 0))
            return FALSE;
    }
    if (fpcDt_ToQueue(proc) == TRUE) {
        // A process that's still being created isn't in the executor yet: its creation is aborted
        if (fpcEx_IsExist(proc->mBsPcId) == TRUE) {
            if (!fpcEx_ExecuteQTo(proc))
                return FALSE;
        } else if (!fpcCt_Abort(proc)) {
            return FALSE;
        }
        proc->mInitState = fpcPi_INIT_DELETING;
        return TRUE;
    }
    return FALSE;
}

extern "C" s32 fn_8001B9CC(void* p) {
    base_process_class* proc = (base_process_class*)p;
    if (proc) {
        if (fn_8001B5F4(proc) == TRUE)
            return FALSE;
        if ((int)proc->mInitState == fpcPi_INIT_DELETING)
            return FALSE;
        if ((int)proc->unk_0xA == 1)
            return FALSE;
        layer_class* layer;
        void* priority;
        void* tag = &proc->mDtTg;
        if (cTg_IsUse__FP16create_tag_class(tag))
            return TRUE;
        if (fpcBs_Is_JustOfType(g_fpcNd_type, (void*)proc->mSubType)) {
            if (!fpcNd_IsDeleteTiming(proc))
                return FALSE;
            layer = &((process_node_class*)proc)->mLayer;
            if (!fn_8001C148((u8*)layer)) { // fpcLy_Cancel
                JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), lbl_80205668, 198, lbl_802FB9E0, lbl_802FB9E4);
                fn_80007AB8(lbl_80205668, 198, lbl_802FB9E8); // OSPanic
            }
            if (!fpcLyIt_OnlyHere(layer, (int)fpcDt_Delete, 0))
                return FALSE;
        }
        BOOL queued;
        if ((int)proc->unk_0xA != 1 && (s32)fpcBs_IsDelete(proc) == TRUE) {
            priority = &proc->mPi;
            if (fpcPi_IsInQueue(priority) == TRUE)
                fpcPi_Delete(priority);
            proc->mDtTg.mpLayer = proc->mLyTg.mpLayer;
            fpcDtTg_ToDeleteQ(tag);
            fn_8001BF94(proc->mLyTg.mpLayer);
            queued = TRUE;
        } else {
            queued = FALSE;
        }
        if (queued == TRUE) {
            // A process that's still being created isn't in the executor yet: its creation is aborted
            if (fpcEx_IsExist(proc->mBsPcId) == TRUE) {
                if (!fpcEx_ExecuteQTo(proc))
                    return FALSE;
            } else if (!fpcCt_Abort(proc)) {
                return FALSE;
            }
            proc->mInitState = fpcPi_INIT_DELETING;
            return TRUE;
        }
        return FALSE;
    }
    return TRUE;
}

#pragma pop

#pragma push
#pragma dont_inline off
#pragma inline_max_size(500)
static inline int visitLayer(void* layer, int method, int data) {
    int filter[2];
    filter[0] = method;
    filter[1] = data;
    return fn_80115178(&((NaviLayer*)layer)->tree, (void*)fn_8011580C, filter);
}

extern "C" int fpcLyIt_OnlyHere(void* layer, int method, int data) {
    void* previous = fn_8001C010();
    fn_8001C008(layer);
    int result = visitLayer(layer, method, data);
    fn_8001C008(previous);
    return result;
}

static inline NaviLayer* findLayer(u32 id) {
    NaviLayer* layer = (NaviLayer*)l_fpcLy_Layers.mpHead;
    while (layer) {
        if (layer->id == id)
            return layer;
        layer = (NaviLayer*)layer->link.mpNextNode;
    }
    return NULL;
}

extern "C" NaviLayer* fpcLy_GetLayer(u32 id) {
    if (id == 0 || id == ((NaviLayer*)l_fpcLy_Layers.mpHead)->id)
        return (NaviLayer*)l_fpcLy_Layers.mpHead;
    if (id == 0xfffffffd || id == ((NaviLayer*)l_fpcLy_CurrentLayer)->id)
        return (NaviLayer*)l_fpcLy_CurrentLayer;
    return findLayer(id);
}
#pragma pop

