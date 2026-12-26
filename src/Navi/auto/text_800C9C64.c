#include "Navi/m_Do_hostIO.h"
struct VObj_800A1A64 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};

struct Unk802C56B4 {
    u8 pad0[4];
    s8 unk4;
    u8 pad5[3];
    u32 unk8;
    f32 unkC;
    u8 unk10;
    u8 pad11[0x13];
    u8 unk24;
};
struct VObj_800CB688A {
    virtual void v0(s32);
    virtual void v1(s32);
};
struct VObj_800CB688B {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
};

// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x800c9c64-0x800cb9f4 (21 functions). split_file divides it into the game's real files.

extern Unk802C56B4 lbl_802C56B4;
extern "C" s32 fn_800CB450(void*, s16, u8, s32, s32, f32, f32);
extern f32 lbl_80300E40;
struct NaviState_800CAB58 {
    void f();
};
typedef void (NaviState_800CAB58::*NaviStateFunc_800CAB58)();
extern NaviStateFunc_800CAB58 lbl_802887D8[];

extern void* lbl_802888AC[];
extern "C" void fn_8015AB1C(void* ptr);
extern char lbl_802B7CA0[];
extern f32 lbl_80300E30;
extern "C" void fn_80179CB4(void*, void*, f32, f32);
extern f32 lbl_80300E40;
extern "C" u8 fn_8017FCEC(void* self);
extern "C" s32 fn_8017FC54(void* self);
extern "C" void fn_80180144(void* self, f32* p);
extern char lbl_802FD400[4], lbl_802FD404[4];
extern void* lbl_802FEC9C;
extern "C" void* fn_8015A90C(u32);
extern "C" void* fn_80178E80(void*);
extern "C" void* fn_8011FD10();
extern "C" void fn_8011FD18(void*, char*, int, char*, ...);
extern "C" void fn_80007AB8(char*, int, char*, ...);
extern "C" void fn_80179030(void*, char*, u32, void*);
extern "C" void fn_800C9D8C(u8*);
extern "C" void fn_800CA3EC(u8*);
extern "C" void fn_800C9C64(u8* self) {
    static char name[] = "\x83\x47\x83\x89\x81\x5b\x89\xe6\x96\xca";
    static char file[] = "d_fileError.cpp";
    static char check[] = "mErr.screen != 0";
    static char layout[] = "error.blo";
    Unk802C56B4* hio = &lbl_802C56B4;
    if (hio->unk4 < 0) {
        hio->unk4 = fn_800126C8(&g_mDoHIO_root.subRoot, name, hio);
    }
    lbl_802C56B4.unk8++;
    *(void**)(self + 4) = lbl_802FEC9C;
    void* screen = fn_8015A90C(0x118);
    if (screen) screen = fn_80178E80(screen);
    *(void**)(self + 0xc) = screen;
    if (!*(void**)(self + 0xc)) {
        fn_8011FD18(fn_8011FD10(), file, 0x83, lbl_802FD400, check);
        fn_80007AB8(file, 0x83, lbl_802FD404);
    }
    fn_80179030(*(void**)(self + 0xc), layout, 0x100000, *(void**)(self + 4));
    fn_800C9D8C(self);
    fn_800CA3EC(self);
    self[0x15f] = 0;
    self[0x15e] = lbl_802C56B4.unk24;
    self[0x159] = 0;
    self[0x160] = 0;
}

extern "C" void fn_800CA30C(void* param_1, void* self, f32 a, f32 b, f32 c, f32 d) {
    f32 buf[8];
    if (fn_8017FC54(self) & 2) {
        f32 t = a;
        a = c;
        c = t;
    }
    if (fn_8017FC54(self) & 1) {
        f32 t = b;
        b = d;
        d = t;
    }
    if (fn_8017FCEC(self) == 0) {
        buf[0] = a;
        buf[1] = b;
        buf[2] = c;
        buf[3] = b;
        buf[4] = a;
        buf[5] = d;
        buf[6] = c;
        buf[7] = d;
    } else {
        buf[0] = a;
        buf[1] = d;
        buf[2] = a;
        buf[3] = b;
        buf[4] = c;
        buf[5] = d;
        buf[6] = c;
        buf[7] = b;
    }
    fn_80180144(self, buf);
}

extern "C" void fn_800CA3EC(u8* p) {
    *(s16*)(p + 0x15a) = 0;
    fn_800CB450(p, *(s16*)(p + 0x15a), lbl_802C56B4.unk10, 0, 0, lbl_802C56B4.unkC, 40.0f);
}

extern "C" void fn_800CA7C4(u8* p) {
    p[0x160] = 2;
}

extern "C" void fn_800CAB58(NaviState_800CAB58* p) {
    (p->*lbl_802887D8[((u8*)p)[0x160]])();
}

extern "C" void fn_800CAB90(void) {}

extern "C" void fn_8002F544(s32);
extern "C" void fn_800CAB94(u8* p) {
    s32 second;
    s32 first = fn_800CB450(p, *(s16*)(p + 0x15a), lbl_802C56B4.unk10, 0, 0, lbl_802C56B4.unkC, 40.0f);
    if (first == 1) {
        second = fn_800CB450(p, *(s16*)(p + 0x15a) - lbl_802C56B4.unk10, lbl_802C56B4.unk10, 4, 2, lbl_80300E40, lbl_80300E30);
    }
    (*(s16*)(p + 0x15a))++;
    if (first == 1 && second == 1) {
        *(s16*)(p + 0x15a) = 0;
        if (p[0x15c]) {
            p[0x160] = 0;
        } else if (p[0x15d]) {
            (*(u8**)(p + 0x134))[0xb0] = 1;
            p[0x160] = 4;
        } else {
            p[0x160] = 3;
        }
        if (*(s32*)(p + 0x164) != -1) {
            fn_8002F544(*(s32*)(p + 0x164));
        }
    }
}

extern Unk802C56B4 lbl_802C56B4;
extern "C" s32 fn_800CB450(void*, s16, u8, s32, s32, f32, f32);
extern "C" void fn_8002F198(void);
extern "C" void fn_800CACA4(u8* p) {
    s32 r = fn_800CB450(p, *(s16*)(p + 0x15a), lbl_802C56B4.unk10, 4, 1, 0.0f, -lbl_802C56B4.unkC);
    (*(s16*)(p + 0x15a))++;
    if (r == 1) {
        *(s16*)(p + 0x15a) = 0;
        if (*(s32*)(p + 0x164) != -1) {
            fn_8002F198();
        }
        p[0x15f] = 0;
        p[0x15e] = lbl_802C56B4.unk24;
        p[0x159] = 2;
        p[0x160] = 0;
    }
}

extern u8 lbl_802BB0FC[];
extern u8 g_naviPads[];
extern "C" void fn_8002F458(int, int);
extern "C" void dFileError_inputWait(u8 *self)
{
  u16 pressed = 0;
  if (self[0x15f] && self[0x15e])
  {
    --self[0x15e];
  }
  for (int i = 0; i < 4; ++i)
  {
    u8 channel = i;
    if ((1 << channel) & lbl_802BB0FC[0xec])
    {
      u8 *pad = (i * 0x50) + g_naviPads;
      pressed |= ((pad[0x33] >> 4) & 1) | ((pad[0x32] & 1) | (((u32) pad[0x33]) >> 7));
    }
  }

  if (pressed || (!self[0x15e]))
  {
    fn_8002F458(0xad, 0);
    self[0x160] = 2;
  }
}

extern "C" void fn_80060794(void*, void*, void*, void*);
extern "C" void fn_800CB64C(u8* p) {
    char* base = lbl_802B7CA0 + 0x1424;
    fn_80060794(base, base + 0x204, base + 0x208, p + 8);
}

extern "C" void fn_800CB688(u8* p) {
    VObj_800CB688A* a = *(VObj_800CB688A**)(p + 0xc);
    if (a != nullptr) {
        a->v0(1);
    }
    (*(VObj_800CB688B**)(p + 4))->v7();
    s8 idx = lbl_802C56B4.unk4;
    if (idx >= 0) {
        if (--lbl_802C56B4.unk8 == 0) {
            mDoHIO_deleteChild(&g_mDoHIO_root.subRoot, idx);
            lbl_802C56B4.unk4 = -1;
        }
    }
}

extern "C" void fn_800CB948(void* param_1) {
    VObj_800A1A64* obj = *(VObj_800A1A64**)(lbl_802B7CA0 + 0x1394);
    obj->v3();
    f32 c = lbl_80300E30;
    fn_80179CB4(*(void**)((char*)param_1 + 4), obj, c, c);
}

extern "C" void* fn_800CB9AC(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_802888AC;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}
