#include "Navi/m_Do_hostIO.h"
struct VObj_800A1A64 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};

struct VObj_800D02D8 {
    virtual void v0();
    virtual void v1();
    virtual void SetPos(f32 x, f32 y);
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void SetAlpha(s32 a);
};
struct Picture_800CFB90 : VObj_800D02D8 {
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63();
    virtual void v64(); virtual void v65();
    virtual void changeTexture(void*, u8);
    u8 pad[0xac];
    u8 visible;
};
extern f32 lbl_80300F48;
extern f64 lbl_80300F58;
extern "C" f32 fn_800D0570(u8* p, s32 idx, s32 t, s32 b, f32 from, f32 to);

struct VObjLerp {
    virtual void v0();
    virtual void v1();
    virtual void v4(f32, f32);
    virtual void v3();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v9(s32);
    virtual void v8();
    virtual void v10();
};

// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x800cde98-0x800d0844 (21 functions). split_file divides it into the game's real files.

struct VObjDel {
    virtual void v0(s32 a);
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
};

extern void* lbl_802891CC[];
extern "C" void fn_8015AB1C(void* ptr);
extern char lbl_802B7CA0[];
extern f32 lbl_80300F38;
extern "C" void fn_80179CB4(void*, void*, f32, f32);
extern "C" void fn_80060794(void*, void*, void*, void*);
extern "C" s32 fn_800D01C0(u8* p, s16 a, u8 b, f32 x, f32 y, s32 c, s32 mode);
extern "C" s32 fn_800D02D8(u8* p, s32 idx, s16 t, u8 max, s32 b, s32 mode, f32 from, f32 to);
extern "C" unsigned char lbl_802C574C[];
class NaviState_800CF138;
extern "C" void (NaviState_800CF138::*lbl_802890C8[])();
extern "C" void fn_800CF094(u8* p) {
    u8* tbl = lbl_802C574C;
    s32 i;
    p[0x28b] = 0;
    for (i = 0; i < 4; i++) {
        fn_800D02D8(p, i, p[0x28b], tbl[0x11], 0, 0, *(f32*)(tbl + 0xc), lbl_80300F38);
    }
    fn_800D01C0(p, p[0x28b], lbl_802C574C[0x12], *(f32*)(lbl_802C574C + 0x14), lbl_80300F38, 0, 0);
}

extern "C" void fn_800CF138(u8* p) {
    (((NaviState_800CF138*)p)->*lbl_802890C8[p[0x284]])();
}

extern "C" void fn_800CF170(u8* p) {
    u8* tbl = lbl_802C574C;
    s32 res[4];
    s32 i;
    for (i = 0; i < 4; i++) {
        res[i] = fn_800D02D8(p, i, p[0x28b] - tbl[0x10] * i, tbl[0x11], 0, 0, *(f32*)(tbl + 0xc), lbl_80300F38);
    }
    p[0x28b]++;
    if (res[0] == 1 && res[1] == 1 && res[2] == 1 && res[3] == 1) {
        p[0x28b] = 0;
        p[0x284] = 1;
    }
}

extern "C" void* fn_800D0544(void*, void*);
extern "C" s32 fn_80021994(void*);
extern u8 lbl_802BB0FC[];
extern char lbl_802890EC[];
extern char* lbl_80288FD0[];
#pragma use_lmw_stmw off
extern "C" void fn_800CFB90(u8* p) {
    int i, j;
    u8 id;
    void* tex;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            id = lbl_802BB0FC[0x170 + i * 4 + j];
            if (id != 0xff) {
                Picture_800CFB90*& pane = *(Picture_800CFB90**)(p + i * 16 + j * 4 + 0xcc);
                if (id == fn_80021994(lbl_802BB0FC)) {
                    tex = fn_800D0544(p, lbl_802890EC);
                    pane->changeTexture(tex, 0);
                } else {
                    tex = fn_800D0544(p, lbl_80288FD0[id]);
                    pane->changeTexture(tex, 0);
                }
                pane->visible = 1;
            }
        }
    }
}
#pragma use_lmw_stmw reset
extern "C" void fn_8017A4F8(void*);
extern "C" void fn_80178998(void*);
extern "C" void fn_800D0050(u8* p) {
    u8* t;
    if (p[0x264] != 0) {
        *(s32*)(p + 0x258) = *(s32*)(p + 0x258) + 1;
        t = *(u8**)(p + 0x24c);
        if (*(s16*)(t + 6) <= *(s32*)(p + 0x258)) {
            *(s32*)(p + 0x258) -= *(s16*)(t + 6);
        }
        *(f32*)(*(u8**)(p + 0x24c) + 8) = (f32)*(s32*)(p + 0x258);
        fn_8017A4F8(*(void**)(p + 0xc));
        *(s32*)(p + 0x25c) = *(s32*)(p + 0x25c) + 1;
        t = *(u8**)(p + 0x250);
        if (*(s16*)(t + 6) <= *(s32*)(p + 0x25c)) {
            *(s32*)(p + 0x25c) -= *(s16*)(t + 6);
        }
        *(f32*)(*(u8**)(p + 0x250) + 8) = (f32)*(s32*)(p + 0x25c);
        fn_80178998(*(void**)(p + (p[0x285] << 4) + 0xcc));
    }
}

extern "C" void fn_800D0140(u8* p) {
    if (p[0x28c] != 0) {
        u8* tbl = lbl_802C574C;
        s32 r = fn_800D01C0(p, p[0x28b], tbl[0x12], *(f32*)(tbl + 0x14), lbl_80300F38, 0, 0);
        p[0x28b]++;
        if (r == 1) {
            p[0x28b] = 0;
            p[0x28c] = 0;
            p[0x28d] = 1;
        }
    }
}

extern "C" s32 fn_800D01C0(u8* p, s16 a, u8 b, f32 x, f32 y, s32 c, s32 mode) {
    if (a < 0) {
        return 0;
    }
    if (a > b) {
        return 1;
    }
    f32 t = fn_800D0570(p, b, a, c, x, y);
    VObjLerp* o = *(VObjLerp**)(p + 0x14);
    f32 d = t * (y - x);
    o->v4(*(f32*)(p + 0x1c) + (x + d), *(f32*)(p + 0x20));
    if (mode != 2) {
        if (mode == 1) {
            t = lbl_80300F48 - t;
        }
        o = *(VObjLerp**)(p + 0x14);
        o->v9((s32)((f32)p[0x18] * t));
    }
    return 0;
}

extern "C" s32 fn_800D02D8(u8* p, s32 idx, s16 t, u8 max, s32 b, s32 mode, f32 from, f32 to) {
    if (t < 0) {
        return 0;
    }
    if (t > max) {
        return 1;
    }
    f32 r = fn_800D0570(p, max, t, b, from, to);
    u8* q = p + idx * 4;
    f32 d = r * (to - from);
    VObj_800D02D8* o = *(VObj_800D02D8**)(q + 0x28);
    o->SetPos(*(f32*)(q + 0x3c), *(f32*)(q + 0x4c) + (from + d));
    if (mode != 2) {
        if (mode == 1) {
            r = lbl_80300F48 - r;
        }
        f32 a = p[idx + 0x38];
        o = *(VObj_800D02D8**)(q + 0x28);
        o->SetAlpha((s32)(a * r));
    }
    return 0;
}

extern "C" void fn_800D0410(u8* p) {
    char* base = lbl_802B7CA0 + 0x1424;
    fn_80060794(base, base + 0x204, base + 0x208, p + 8);
}

extern "C" void fn_800D044C(u8* p) {
    VObjDel* o;
    o = *(VObjDel**)(p + 0x24c);
    if (o != nullptr) {
        o->v0(1);
    }
    o = *(VObjDel**)(p + 0x250);
    if (o != nullptr) {
        o->v0(1);
    }
    o = *(VObjDel**)(p + 0x254);
    if (o != nullptr) {
        o->v0(1);
    }
    o = *(VObjDel**)(p + 0xc);
    if (o != nullptr) {
        o->v0(1);
    }
    s8* tbl = (s8*)lbl_802C574C;
    (*(VObjDel**)(p + 4))->v7();
    s8 childNo = tbl[4];
    if (childNo >= 0) {
        s32 n = *(s32*)(tbl + 8) - 1;
        *(s32*)(tbl + 8) = n;
        if (n == 0) {
            mDoHIO_deleteChild(&g_mDoHIO_root.subRoot, childNo);
            tbl[4] = -1;
        }
    }
}

extern "C" void* fn_8015FDA8(void*, void*);
extern "C" void* fn_800D0544(void* param_1, void* param_2) {
    return fn_8015FDA8(param_2, *(void**)((u8*)param_1 + 4));
}

extern "C" void fn_800D0798(void* param_1) {
    VObj_800A1A64* obj = *(VObj_800A1A64**)(lbl_802B7CA0 + 0x1394);
    obj->v3();
    f32 c = lbl_80300F38;
    fn_80179CB4(*(void**)((char*)param_1 + 4), obj, c, c);
}

extern "C" void* fn_800D07FC(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_802891CC;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}
