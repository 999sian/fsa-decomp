#include "Navi/m_Do_hostIO.h"
struct VObj_800CC1C4 {
    virtual void v0();
    virtual void v1();
    virtual void SetPos(f32 x, f32 y);
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void SetAlpha(s32 a);
};

struct VObj_800CD6FC {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
};

struct VObj_800CDA38 {
    virtual void v0(s32 a);
};

struct Unk_800CDA38 {
    u8 pad[4];
    s8 unk4;
    s32 unk8;
};


struct VObj_800A1A64 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};

// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x800cc7b4-0x800cddd0 (18 functions). split_file divides it into the game's real files.

extern void* lbl_80288B0C[];
extern "C" void fn_8015AB1C(void* ptr);
extern char lbl_802B7CA0[];
extern f32 lbl_80300EF0;
extern "C" void fn_80179CB4(void*, void*, f32, f32);
extern "C" void fn_80060794(void*, void*, void*, void*);
extern f32 lbl_80300EE4;
extern "C" f32 fn_800CDAFC(void* self, s32 n, s32 i);
extern u8 lbl_802BB0FC[];
extern u8 lbl_80288A50[];
extern u8 lbl_802C5714[];
extern "C" void fn_801E10DC(u8* self, s32 n);
extern "C" void fn_800CD444(u8* self);
extern "C" void fn_800CD6FC(u8* self);
extern "C" void fn_800CD3C4(u8* self);
extern "C" s32 fn_800CD8E4(u8* self, s16 i, u8 n, void* unused, s32 mode, f32 from, f32 to);
extern "C" s32 fn_800CD7CC(u8* self, s16 i, u8 n, void* unused, s32 mode, f32 from, f32 to);
extern char lbl_802889F0[];
extern char lbl_802FD450[8], lbl_802FD458[4], lbl_802FD45C[4];
extern void* lbl_802FEC74;
extern "C" void* fn_8015A90C(u32);
extern "C" void* fn_80178E80(void*);
extern "C" void* fn_8011FD10();
extern "C" void fn_8011FD18(void*, char*, int, char*, ...);
extern "C" void fn_80007AB8(char*, int, char*, ...);
extern "C" void fn_80179030(void*, char*, u32, void*);
extern "C" void fn_800CC8BC(u8*);
extern "C" void fn_800CCF80(u8*);
extern "C" void fn_800CC7B4(u8* self) {
    static char file[] = "d_event_bingo.cpp";
    static char check[] = "debingo.screen != 0";
    static char layout[] = "bingo.blo";
    Unk_800CDA38* hio = (Unk_800CDA38*)lbl_802C5714;
    if (hio->unk4 < 0) {
        hio->unk4 = fn_800126C8(&g_mDoHIO_root.subRoot, lbl_802FD450, hio);
    }
    ((Unk_800CDA38*)lbl_802C5714)->unk8++;
    *(void**)(self + 4) = lbl_802FEC74;
    void* screen = fn_8015A90C(0x118);
    if (screen) screen = fn_80178E80(screen);
    *(void**)(self + 0xc) = screen;
    if (!*(void**)(self + 0xc)) {
        fn_8011FD18(fn_8011FD10(), file, 0x66, lbl_802FD458, check);
        fn_80007AB8(file, 0x66, lbl_802FD45C);
    }
    fn_80179030(*(void**)(self + 0xc), layout, 0x100000, *(void**)(self + 4));
    fn_800CC8BC(self);
    fn_800CCF80(self);
}

extern "C" void fn_800CCF80(u8* self) {
    f32 scale = lbl_80300EF0;
    u8* tbl = lbl_802C5714;
    self[0x96] = 0;
    self[0x97] = 0;
    self[0x98] = 0;
    self[0x99] = 0;
    self[0x9f] = 0;
    *(s16*)(self + 0x9c) = 0;
    self[0x9e] = 0;
    self[0x8b] = 0;
    self[0x9a] = 0;
    self[0x9b] = 0;
    fn_800CD8E4(self, *(s16*)(self + 0x9c), tbl[0x18], 0, 0, *(f32*)(tbl + 0x1c), scale);
}

extern "C" void fn_800CCFEC(u8* self) {
    u8* obj = lbl_802BB0FC;
    if (*(s32*)(obj + 0xf4) == 0x46 || *(s32*)(obj + 0xf4) == 0xb) {
        self[0x9e] = 1;
    }
    fn_801E10DC(self, self[0x9e] * 0xc);
    fn_800CD3C4(self);
    fn_800CD6FC(self);
    fn_800CD444(self);
}

extern "C" void fn_800CD304(u8* self) {
    s32 iVar1;
    s32 iVar2;

    if (self[0x9b] != 0) {
        u8* tbl = lbl_802C5714;
        iVar1 = fn_800CD8E4(self, *(s16*)(self + 0x9c), tbl[0x18], 0, 1, lbl_80300EF0, *(f32*)(tbl + 0x1c));
    } else {
        iVar1 = 1;
    }
    {
        u8* tbl = lbl_802C5714;
        iVar2 = fn_800CD7CC(self, *(s16*)(self + 0x9c), tbl[0x18], 0, 1, lbl_80300EF0, *(f32*)(tbl + 0x20));
    }
    *(s16*)(self + 0x9c) = *(s16*)(self + 0x9c) + 1;
    if (iVar1 == 1 && iVar2 == 1) {
        *(s16*)(self + 0x9c) = 0;
        self[0x9f] = 1;
    }
}

extern "C" void fn_800CD3C4(u8* self) {
    s32 iVar1;

    if (self[0x9a] != 0) {
        u8* tbl = lbl_802C5714;
        iVar1 = fn_800CD8E4(self, *(s16*)(self + 0x9c), tbl[0x18], 0, 0, *(f32*)(tbl + 0x1c), lbl_80300EF0);
        *(s16*)(self + 0x9c) = *(s16*)(self + 0x9c) + 1;
        if (iVar1 == 1) {
            *(s16*)(self + 0x9c) = 0;
            self[0x9a] = 0;
            self[0x9b] = 1;
        }
    }
}

extern "C" void fn_800CD6E0(u8* self) {
    u8* tbl = lbl_802C5714;
    self[0x94] = tbl[0xc];
    self[0x95] = 1;
}

extern "C" void fn_800CD6FC(u8* self) {
    u8* p = lbl_802C5714;
    if (*(u8*)(*(u8**)(self + 0x64) + 0xb0) != 0) {
        f32 t = ((f32 (*)(void*, s32, u8, s32))fn_800CDAFC)(self, p[0xc], self[0x94], 2);
        if (self[0x95] == 0) {
            t = lbl_80300EE4 - t;
        }
        VObj_800CD6FC* obj = *(VObj_800CD6FC**)(self + 0x64);
        f32 a = *(f32*)(lbl_802C5714 + 0x14);
        f32 d = *(f32*)(lbl_802C5714 + 0x10) - a;
        d = t * d;
        f32 v = a + d;
        *(f32*)((u8*)obj + 0xcc) = v;
        *(f32*)((u8*)obj + 0xd0) = v;
        obj->v9();
        if (self[0x94] == 0) {
            self[0x94] = p[0xc];
            self[0x95] ^= 1;
        } else {
            self[0x94] -= 1;
        }
    }
}

extern "C" s32 fn_800CD7CC(u8* self, s16 i, u8 n, void* unused, s32 mode, f32 from, f32 to) {
    if (i < 0) {
        return 0;
    }
    if (i > n) {
        return 1;
    }
    f32 t = fn_800CDAFC(self, n, i);
    f32 d = t * (to - from);
    (*(VObj_800CC1C4**)(self + 0x14))->SetPos(*(f32*)(self + 0x1c), *(f32*)(self + 0x20) + (from + d));
    if (mode != 2) {
        if (mode == 1) {
            t = lbl_80300EE4 - t;
        }
        (*(VObj_800CC1C4**)(self + 0x14))->SetAlpha((s32)((f32)*(u8*)(self + 0x18) * t));
    }
    return 0;
}

extern "C" s32 fn_800CD8E4(u8* self, s16 i, u8 n, void* unused, s32 mode, f32 from, f32 to) {
    if (i < 0) {
        return 0;
    }
    if (i > n) {
        return 1;
    }
    f32 t = fn_800CDAFC(self, n, i);
    f32 d = t * (to - from);
    (*(VObj_800CC1C4**)(self + 0x68))->SetPos(*(f32*)(self + 0x70) + (from + d), *(f32*)(self + 0x74));
    if (mode != 2) {
        if (mode == 1) {
            t = lbl_80300EE4 - t;
        }
        (*(VObj_800CC1C4**)(self + 0x68))->SetAlpha((s32)((f32)*(u8*)(self + 0x6c) * t));
    }
    return 0;
}

extern "C" void fn_800CD9FC(u8* p) {
    char* base = lbl_802B7CA0 + 0x1424;
    fn_80060794(base, base + 0x204, base + 0x208, p + 8);
}

extern "C" void fn_800CDA38(u8* p) {
    VObj_800CDA38* a = *(VObj_800CDA38**)(p + 0xc);
    if (a != nullptr) {
        a->v0(1);
    }
    (*(VObj_800CD6FC**)(p + 4))->v7();
    Unk_800CDA38* g = (Unk_800CDA38*)lbl_802C5714;
    s8 idx = g->unk4;
    if (idx >= 0) {
        if (--g->unk8 == 0) {
            mDoHIO_deleteChild(&g_mDoHIO_root.subRoot, idx);
            g->unk4 = -1;
        }
    }
}

extern "C" void fn_8015FDA8(void*, void*);
extern "C" void fn_800CDAD0(void* param_1, void* param_2) {
    fn_8015FDA8(param_2, *(void**)((u8*)param_1 + 4));
}

extern "C" void fn_800CDD24(void* param_1) {
    VObj_800A1A64* obj = *(VObj_800A1A64**)(lbl_802B7CA0 + 0x1394);
    obj->v3();
    f32 c = lbl_80300EF0;
    fn_80179CB4(*(void**)((char*)param_1 + 4), obj, c, c);
}

extern "C" void* fn_800CDD88(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80288B0C;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}
