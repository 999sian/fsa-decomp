#include "Navi/m_Do_hostIO.h"
struct VObj_800A1A64 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};

// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x800a2f34-0x800a4f9c (25 functions). split_file divides it into the game's real files.

extern void* lbl_80286DC8[];
extern "C" void fn_8015AB1C(void* ptr);
extern char lbl_802B7CA0[];
extern f32 lbl_80300B80;
extern "C" void fn_80179CB4(void*, void*, f32, f32);
extern "C" void fn_80060794(void*, void*, void*, void*);
extern "C" s32 fn_80020384(void*, s32);
extern char lbl_802C54FC[];
extern char lbl_802BB0FC[];
extern char lbl_80231850[];
extern u32 lbl_802FEDDC;
extern "C" void fn_80017FCC(void*);
extern "C" s32 fn_80029794(void*, void*, s32);
extern "C" s32 fn_800A4768(void*, s16, u8, s32, s32, f32, f32);
extern "C" s32 fn_800A4A90(void*, s16, u8, s32, s32, f32, f32);
extern void* lbl_802FF278;
extern "C" void fn_8002F458(s32, s32);
extern "C" void fn_8002F544(s32);
struct VObj_800A468C {
    virtual void v0();
    virtual void v1();
    virtual void v2(u8);
};

extern "C" s32 fn_800A2F34(void* param_1) {
    u8* p = (u8*)param_1;
    *(u32*)(p + 0x244) = ((u32*)(lbl_80231850 + *(u32*)(p + 0xb0) * 0x10))[*(u32*)(lbl_802BB0FC + 0x420)];
    return 4;
}

extern "C" BOOL fn_800A2F68(void)
{
    return TRUE;
}

extern "C" s32 fn_800A2F70(void* param_1) {
    if (*(void**)(lbl_802BB0FC + 0xf0) != nullptr && !(lbl_802FEDDC & 0x20000000)) {
        s32* piVar1 = *(s32**)((u8*)param_1 + 0x244);
        if (piVar1 != nullptr) {
            if (piVar1[1] == 3) {
                fn_80017FCC(param_1);
            } else {
                s32 iVar2 = piVar1[0];
                if (piVar1[3] < 0) {
                    iVar2 += piVar1[3];
                }
                if (iVar2 <= *(s32*)(lbl_802BB0FC + 0x60) && fn_80029794(*(void**)(lbl_802BB0FC + 0xf0), piVar1, 0) != 0) {
                    *(u32*)((u8*)param_1 + 0x244) += 0x1c;
                }
            }
        }
    } else {
        fn_80017FCC(param_1);
    }
    return 1;
}

extern "C" BOOL fn_800A3030(void);
extern "C" BOOL fn_800A3030(void)
{
    return TRUE;
}

extern "C" BOOL fn_800A3038(void);
extern "C" BOOL fn_800A3038(void)
{
    return TRUE;
}

extern "C" void fn_800A4140(void* param_1) {
    u8* p = (u8*)param_1;
    f32 c = lbl_80300B80;
    *(s16*)(p + 0x196) = 0;
    fn_800A4768(p, (s16)*(u16*)(p + 0x196), *(u8*)(lbl_802C54FC + 0x15), 0, 0, *(f32*)(lbl_802C54FC + 0x18), c);
    fn_800A4A90(p, (s16)*(u16*)(p + 0x196), *(u8*)(lbl_802C54FC + 0xc), 0, 0, *(f32*)(lbl_802C54FC + 0x10), lbl_80300B80);
}

extern "C" void fn_800A4204(u8* param_1) {
    s32 iVar1;
    s32 iVar2;
    if (*(u8*)(param_1 + 0x198) != 0) {
        *(u8*)(param_1 + 0x198) -= 1;
        return;
    }
    if (*(u16*)(param_1 + 0x196) == 0) {
        fn_8002F458(0x9a, 0);
    }
    iVar1 = fn_800A4768(param_1, *(u16*)(param_1 + 0x196), *((u8*)lbl_802C54FC + 0x15), 0, 0, *(f32*)((u8*)lbl_802C54FC + 0x18), lbl_80300B80);
    iVar2 = fn_800A4A90(param_1, (s16)(*(u16*)(param_1 + 0x196) - *((u8*)lbl_802C54FC + 0x14)), *((u8*)lbl_802C54FC + 0xc), 0, 0, *(f32*)((u8*)lbl_802C54FC + 0x10), lbl_80300B80);
    *(u16*)(param_1 + 0x196) += 1;
    if (iVar1 == 1 && iVar2 == 1) {
        *(u16*)(param_1 + 0x196) = 0;
        fn_8002F544(0);
        *(u8*)(param_1 + 0x19c) = 2;
        *(u8*)(param_1 + 0x19a) = 1;
    }
}

extern "C" void fn_80178998(void*);
extern "C" void fn_800A4490(u8* p) {
    s32& frame = *(s32*)(p + 0x15c);
    u8** panes = (u8**)(p + 0xe8);
    frame++;
    if (frame == 20) panes[15][0xb0] = 1;
    if (frame == 40) panes[10][0xb0] = 1;
    if (frame == 60) panes[5][0xb0] = 1;
    if (frame == 80) panes[0][0xb0] = 1;
    if (frame == 120) {
        panes[0][0xb0] = 0;
        panes[5][0xb0] = 0;
        panes[10][0xb0] = 0;
        panes[15][0xb0] = 0;
    }
    u8*& anim = *(u8**)(p + 0x158);
    s16 length = *(s16*)(anim + 6);
    if (length <= frame) frame -= length;
    *(f32*)(anim + 8) = frame;
    fn_80178998(*(void**)(p + 0x160));
}

extern "C" void fn_8002F458(s32, s32);
extern "C" void fn_800C5510(void*);
extern "C" void fn_800A4594(u8* param_1) {
    if (*(u16*)(param_1 + 0x196) == ((u8*)lbl_802C54FC)[0x14]) {
        fn_8002F458(0x9c, 0);
    }
    s32 r = fn_800A4768(param_1, *(u16*)(param_1 + 0x196) - ((u8*)lbl_802C54FC)[0x14], ((u8*)lbl_802C54FC)[0x15], 0, 1, lbl_80300B80, *(f32*)((u8*)lbl_802C54FC + 0x18));
    s32 r2 = fn_800A4A90(param_1, *(u16*)(param_1 + 0x196), ((u8*)lbl_802C54FC)[0xc], 0, 1, lbl_80300B80, *(f32*)((u8*)lbl_802C54FC + 0x10));
    (*(u16*)(param_1 + 0x196))++;
    if (r == 1 && r2 == 1) {
        fn_800C5510(*(void**)(param_1 + 0x14));
        param_1[0x19b] = 1;
    }
}

extern "C" s32 fn_8002F168(void* p);
extern "C" void fn_800A4678(void* param_1) {
    *(u8*)((u8*)param_1 + 0x19c) = 2;
    *(u8*)((u8*)param_1 + 0x19a) = 1;
}

extern "C" void fn_800A468C(void* param_1) {
    if (fn_8002F168(param_1) != 1) {
        *(u8*)((u8*)param_1 + 0x198) = 0x3c;
        u8 v = *(u8*)((u8*)param_1 + 0x198);
        VObj_800A468C* obj = *(VObj_800A468C**)((u8*)lbl_802FF278 + 4);
        if (obj != nullptr) {
            obj->v2(v);
        }
        *(u8*)((u8*)param_1 + 0x19a) = 5;
    }
}

extern "C" void fn_800A46F4(void* param_1) {
    if (*(u8*)((u8*)param_1 + 0x198) != 0) {
        *(u8*)((u8*)param_1 + 0x198) = *(u8*)((u8*)param_1 + 0x198) - 1;
        return;
    }
    *(u8*)((u8*)param_1 + 0x19a) = 6;
}

extern "C" void fn_800A4718(u8* param_1) {
    s32 r = fn_80020384((char*)lbl_802B7CA0 + 0x1388, 0);
    if (r == 1) {
        *(u8*)(param_1 + 0x19a) = 7;
    }
}

extern "C" void fn_800A4764(void) {
}

extern "C" void fn_800A4BD4(u8* param_1) {
    char* base = (char*)lbl_802B7CA0 + 0x1424;
    fn_80060794(base, base + 0xfc, base + 0x100, param_1 + 8);
}

extern "C" void fn_800A4C10(u8* param_1) {
    void* p = *(void**)(param_1 + 0xc);
    if (p != nullptr) {
        ((void (*)(void*, s32))((*(void***)p)[2]))(p, 1);
    }
    p = *(void**)(param_1 + 0x158);
    if (p != nullptr) {
        ((void (*)(void*, s32))((*(void***)p)[2]))(p, 1);
    }
    p = *(void**)(param_1 + 4);
    ((void (*)(void*))((*(void***)p)[9]))(p);
    u8* g = (u8*)lbl_802C54FC;
    s8 childNo = *(s8*)(g + 4);
    if (childNo >= 0) {
        s32 n = *(s32*)(g + 8) - 1;
        *(s32*)(g + 8) = n;
        if (n == 0) {
            mDoHIO_deleteChild(&g_mDoHIO_root.subRoot, childNo);
            *(s8*)(g + 4) = -1;
        }
    }
}

extern "C" void fn_800A4EF0(void* param_1) {
    VObj_800A1A64* obj = *(VObj_800A1A64**)(lbl_802B7CA0 + 0x1394);
    obj->v3();
    f32 c = lbl_80300B80;
    fn_80179CB4(*(void**)((char*)param_1 + 4), obj, c, c);
}

extern "C" void* fn_800A4F54(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80286DC8;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}
