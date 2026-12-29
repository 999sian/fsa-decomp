// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x8000b48c-0x8000d388 (30 functions). split_file divides it into the game's real files.
#include "types.h"
#include "dolphin/mtx.h"
struct Heap_8000B48C {
    virtual void v08();
    virtual void v0C();
    virtual s32 getHeapType() const;
    virtual void v14();
    virtual void dump();
};

extern f32 lbl_802F0BC0[][2];
extern const f32 lbl_802FFB64;
extern const f32 lbl_802FFB60;
extern "C" void fn_8015AB1C(void*);
extern "C" void fn_801C5DA8(const f32 (*)[4], const f32 (*)[4], f32 (*)[4]);
extern "C" void fn_801158C0(f32*, f32*, f32*);
extern "C" void fn_801159B4(f32*, f32*, f32*);
extern "C" void fn_80115A74(f32*, f32*);
extern "C" bool fn_80115AC8(f32*);
extern "C" f32 fn_801C69CC(f32*, f32*);
extern "C" void fn_8000C9FC(f32 m[3][4], u32 angle);
extern "C" void fn_8000CAD0(f32 m[3][4], u32 angle);
extern "C" void fn_8000CBA4(f32 m[3][4], u32 angle);

extern "C" BOOL fn_8000B920(void);
extern void* JKRHeap_sSystemHeap;
extern char lbl_80203890[];
extern char lbl_802FEB90[5];
extern "C" void* mDoExt_getZeldaHeap();
extern "C" void* fn_8000F484();
extern "C" void* mDoExt_getArchiveHeap();
extern "C" void* fn_8000F5E4();
extern char lbl_802FB7CC[8];
extern char lbl_802FB7D4[8];
extern char lbl_802FB7DC[8];
extern char lbl_802FB7E4[8];
extern char lbl_802FB7EC[8];
extern char lbl_802FB7F4[8];
extern "C" char* fn_8000B48C(Heap_8000B48C* heap)
{
    char* names = lbl_80203890;
    if (heap == JKRHeap_sSystemHeap) return names + 0x78;
    if (heap == mDoExt_getZeldaHeap()) return names + 0x84;
    if (heap == fn_8000F484()) return names + 0x90;
    if (heap == mDoExt_getArchiveHeap()) return names + 0x9c;
    if (heap == fn_8000F5E4()) return names + 0xa8;
    s32 type = heap->getHeapType();
    switch (type) {
    case 'ASTH': return lbl_802FB7CC;
    case 'EXPH': return lbl_802FB7D4;
    case 'SLID': return lbl_802FB7DC;
    case 'STDH': return lbl_802FB7E4;
    case 'UNIT': return lbl_802FB7EC;
    case 0: return lbl_802FB7F4;
    default:
        s32 tag = type;
        const char* bytes = (const char*)&tag;
        lbl_802FEB90[0] = bytes[0];
        lbl_802FEB90[1] = bytes[1];
        lbl_802FEB90[2] = bytes[2];
        lbl_802FEB90[3] = bytes[3];
        lbl_802FEB90[4] = 0;
        return lbl_802FEB90;
    }
}

extern "C" void OSReport_Error(const char*, ...);
extern "C" s32 fn_80159DE0(void*);
extern "C" s32 fn_80159DB4(void*);
extern u32 lbl_802FEB8C;
extern void *lbl_802FEBA4, *lbl_802FEBA0, *lbl_802FEBA8, *lbl_802FEBAC;
extern s32 lbl_802FEB74, lbl_802FEB78, lbl_802FEB7C, lbl_802FEB80, lbl_802FEB84, lbl_802FEB88;
#pragma opt_propagation off
#pragma use_lmw_stmw off
extern "C" void fn_8000B610(Heap_8000B48C* heap, u32 size, int align)
{
    BOOL report = TRUE;
    char* base = lbl_80203890;
    if (heap->getHeapType() == 'SLID') report = FALSE;
    if (report) OSReport_Error(base + 0xb4, size, size, align, heap);
    s32 type = heap->getHeapType();
    if (report) {
        u32 heapSize = *(u32*)((u8*)heap + 0x38);
        char* name;
        if (heap == JKRHeap_sSystemHeap) name = base + 0x78;
        else if (heap == mDoExt_getZeldaHeap()) name = base + 0x84;
        else if (heap == fn_8000F484()) name = base + 0x90;
        else if (heap == mDoExt_getArchiveHeap()) name = base + 0x9c;
        else if (heap == fn_8000F5E4()) name = base + 0xa8;
        else {
            s32 type = heap->getHeapType();
            switch (type) {
            case 'ASTH': name = lbl_802FB7CC; break;
            case 'EXPH': name = lbl_802FB7D4; break;
            case 'SLID': name = lbl_802FB7DC; break;
            case 'STDH': name = lbl_802FB7E4; break;
            case 'UNIT': name = lbl_802FB7EC; break;
            case 0: name = lbl_802FB7F4; break;
            default:
                name = lbl_802FEB90;
                s32 tag = type;
                const char* bytes = (const char*)&tag;
                name[0] = bytes[0];
                name[1] = bytes[1];
                name[2] = bytes[2];
                name[3] = bytes[3];
                name[4] = 0;
                break;
            }
        }
        u8* bytes = (u8*)&type;
        OSReport_Error(base + 0x100, fn_80159DB4(heap), fn_80159DE0(heap), type,
                       bytes[0], bytes[1], bytes[2], bytes[3], heapSize, name);
    }
    if (!lbl_802FEB8C) heap->dump();
    ++lbl_802FEB8C;
    if (heap == lbl_802FEBA4) ++lbl_802FEB7C;
    else if (heap == lbl_802FEBA0) ++lbl_802FEB78;
    else if (heap == lbl_802FEBA8) ++lbl_802FEB80;
    else if (heap == lbl_802FEBAC) ++lbl_802FEB84;
    else if (heap->getHeapType() == 'SLID') ++lbl_802FEB74;
    else ++lbl_802FEB88;
}
#pragma use_lmw_stmw reset
#pragma opt_propagation reset
extern "C" BOOL fn_8000B920(void)
{
    return TRUE;
}

extern "C" char* fn_8000BECC(char* p)
{
	char* q = *(char**)(p + 0x18);
	if (q != 0) q -= 0xc;
	return q;
}

extern "C" char* fn_8000BEE0(char** p) {
    char* q = *p;
    if (q != 0) q -= 0xc;
    return q;
}

extern "C" int fn_8000BEF4(int p) { return p + 0x40; }

extern "C" int fn_8000BEFC(int p) { return *(int*)(p + 0xc); }

extern "C" int fn_8000BF04(int* p) { return *p; }

extern "C" void* JKRHeap_sSystemHeap;
extern "C" void* lbl_802FF548;
extern "C" void fn_8000B928(void*);
extern "C" void* fn_8000BF0C(void)
{
	return JKRHeap_sSystemHeap;
}

extern "C" void* fn_8000BF14(void)
{
	return JKRHeap_sSystemHeap;
}

extern "C" void fn_8000BF1C(void)
{
	fn_8000B928(lbl_802FF548);
}

extern "C" s64 OSGetTime();
extern "C" void OSReport(const char*, ...);
extern "C" void PPCHalt();
extern "C" BOOL OSEnableInterrupts();
extern "C" void OSResetSystem(int, u32, BOOL);
extern "C" void fn_80006EF0();
extern "C" void fn_8011B978();
extern "C" void fn_80057B6C();
extern "C" void fn_8011B004(void*, int);
extern "C" void fn_8011B0D8(void*, int);
extern "C" void fn_8011DFCC(void*, u32*, u32*);
extern "C" void fn_8011EA30(u32);
extern "C" void fn_80120090(int);
extern u32 lbl_802FEAF0, lbl_802FEAF4;
extern u8* JUTException_sErrorManager;
extern s8 mDoMain_developmentMode;
extern u8 lbl_802FEB95, lbl_802FEB96, lbl_802FEB97, lbl_802FF2E9;
extern u8* lbl_802FF2B0;
extern u8* lbl_802FF270;
extern "C" void fn_8000BF40() {
    char* msg = (char*)&lbl_80203890;
    s64 time = OSGetTime();
    lbl_802FEAF4 = time;
    lbl_802FEAF0 = time >> 32;
    fn_80006EF0();
    fn_8011B978();
    OSReport(msg + 0x160);
    fn_80057B6C();
    u8* manager;
    if (!(manager = JUTException_sErrorManager)) {
        OSReport(msg + 0x174);
        PPCHalt();
    }
    if (!mDoMain_developmentMode) {
        u8 pad[0xb8];
        fn_8011B004(pad, 0);
        *(void**)(manager + 0x84) = pad;
        *(int*)(manager + 0x88) = -1;
        if (manager) {
            OSEnableInterrupts();
            OSReport(msg + 0x190);
            while (!mDoMain_developmentMode) {
                u32 heldButtons, pressed;
                fn_8011DFCC(manager, &pressed, &heldButtons);
                unsigned int trigger, held;
                trigger = pressed;
                held = heldButtons;
                if (held == 0x74 && trigger == 4) {
                    if (lbl_802FEB95 == 3 && lbl_802FEB96 == 6 && lbl_802FEB97 == 5) {
                        mDoMain_developmentMode = 1;
                    } else {
                        lbl_802FEB97 = lbl_802FEB96 = lbl_802FEB95 = 0;
                    }
                }
                if (held == 0x42 && trigger == 0x40) lbl_802FEB95++;
                if (held == 0x28 && trigger == 0x20) lbl_802FEB96++;
                if (held == 0x11 && trigger == 0x10) lbl_802FEB97++;
                fn_8011EA30(30);
                if (lbl_802FF2E9) {
                    OSReport(msg + 0x1ac);
                    OSResetSystem(1, 0, 0);
                }
            }
            OSReport(msg + 0x1c8);
            fn_80120090(1);
            lbl_802FF2B0[0xc] = 1;
            *(u32*)(lbl_802FF270 + 0x58) = 3;
        } else {
            PPCHalt();
        }
        fn_8011B0D8(pad, -1);
    } else {
        OSReport(msg + 0x1e8);
        fn_8011EA30(3000);
    }
}

extern "C" u8 fn_8011DF90(void*);
extern "C" void fn_80123628(void*, const char*);
extern "C" void fn_80123970(void*, s32);
extern "C" u32 fn_80123A4C(void*);
extern "C" u32 fn_80123A70(void*);
extern "C" void fn_80123D00(void*, int);
extern "C" void fn_80123D7C(void*, void*);
extern "C" u32 fn_801CC930();
extern char lbl_80203A84, lbl_80203AB0;
extern u8 *lbl_802FF304, *lbl_802FF360;
extern const f32 lbl_802FFB58, lbl_802FFB5C;
extern "C" void fn_8000C148(){
    u8 pad[0xb0];
    u32 held, pressed;
    int step, nextStep;
    u32 retrace, height, page, offset, bottom, limit, rows;
    u8 redraw;
    u8* manager;
    u8* console;
    u8* current;

    console = lbl_802FF304;
    manager = JUTException_sErrorManager;
    current = console;
    fn_8011B004(pad, 0);
    *(u8**)(manager + 0x84) = pad;
    *(u32*)(manager + 0x88) = -1;
    u8 automatic = !fn_8011DF90(manager);
    if (!automatic) {
        fn_80123628(console, (char*)&lbl_80203890 + 0x1F4);
        fn_80123628(console, (char*)&lbl_80203890 + 0x220);
        fn_80123D00(lbl_802FF360, 1);
        OSEnableInterrupts();
        int up = 0;
        int down = 0;
        for (;;) {
            fn_8011DFCC(manager, &pressed, &held);
            if ((u8) lbl_802FF2E9 != 0) {
                OSResetSystem(1, 0, 0);
            }
            redraw = 0;
            if (pressed == 0x1000U) {
                redraw = 1;
            }
            if (pressed == 0x10U) {
                if (*(u8**)(lbl_802FF360 + 0x10) != (u8*) lbl_802FF270) {
                    current = lbl_802FF270;
                    *(f32*)(current + 0x50) = (f32) lbl_802FFB58;
                    *(f32*)(current + 0x54) = (f32) lbl_802FFB5C;
                    *(u32*)(current + 0x40) = 8;
                    *(u32*)(current + 0x44) = 0x20;
                    *(u32*)(current + 0x48) = 0x17U;
                    bottom = *(u32*)(current + 0x24);
                    if ((u32) *(u32*)(current + 0x48) > bottom) {
                        *(u32*)(current + 0x48) = bottom;
                    }
                    *(u8*)(current + 0x68) = 1;
                    *(u32*)(current + 0x58) = 3;
                } else {
                    current = lbl_802FF304;
                }
                fn_80123D7C(lbl_802FF360, current);
                redraw = 1;
            }
            if (pressed == 0x100U) {
                fn_80123970(current, *(u32*)(current + 0x24));
                redraw = 1;
            }
            if (pressed == 0x200U) {
                fn_80123970(current, -*(u32*)(current + 0x24));
                redraw = 1;
            }
            if (held == 8U) {
                if (up < 3) {
                    step = -1;
                } else if (up < 5) {
                    step = -2;
                } else {
                    step = -8;
                    if (up < 7) {
                        step = -4;
                    }
                }
                fn_80123970(current, step);
                redraw = 1;
                down = 0;
                up += 1;
            } else if (held == 4U) {
                if (down < 3) {
                    nextStep = 1;
                } else if (down < 5) {
                    nextStep = 2;
                } else {
                    nextStep = 8;
                    if (down < 7) {
                        nextStep = 4;
                    }
                }
                fn_80123970(current, nextStep);
                redraw = 1;
                up = 0;
                down += 1;
            } else {
                up = 0;
                down = 0;
            }
            if (redraw == 1) {
                retrace = fn_801CC930();
                do {

                } while (retrace == fn_801CC930());
                fn_80123D00(lbl_802FF360, 1);
            }
            fn_8011EA30(0x1E);
        }
    }
    fn_80123D00(lbl_802FF360, 1);
loop_40:
    fn_80123970(console, -*(u32*)(console + 0x24));
    fn_80123D00(lbl_802FF360, 1);
    fn_8011EA30(0x7D0);
loop_41:
    rows = *(u32*)(console + 0x48);
    while (rows != 0U) {
        fn_80123970(console, 1);
        fn_80123D00(lbl_802FF360, 1);
        height = *(u32*)(console + 0x48);
        offset = fn_80123A70(console);
        if ((u32) ((fn_80123A4C(console) - height) + 1) > offset) {
            fn_8011EA30(0x14);
            rows -= 1;
        } else {
            break;
        }
    }
    fn_8011EA30(0xBB8);
    page = *(u32*)(console + 0x48);
    limit = fn_80123A70(console);
    if ((u32) ((fn_80123A4C(console) - page) + 1) <= limit) {
        goto loop_40;
    }
    goto loop_41;
}

extern "C" void fn_8000C8A4(f32 matrix[3][4], s32 param_2, s32 param_3, s32 param_4) {
    f32 m[3][4];
    if ((short)param_4 != 0) {
        fn_8000CBA4(m, param_4);
        fn_801C5DA8(matrix, m, matrix);
    }
    if ((short)param_3 != 0) {
        fn_8000CAD0(m, param_3);
        fn_801C5DA8(matrix, m, matrix);
    }
    if ((short)param_2 != 0) {
        fn_8000C9FC(m, param_2);
        fn_801C5DA8(matrix, m, matrix);
    }
}

extern "C" void fn_8000C950(f32 matrix[3][4], s32 param_2, s32 param_3, s32 param_4) {
    f32 m[3][4];
    if ((short)param_3 != 0) {
        fn_8000CAD0(m, param_3);
        fn_801C5DA8(matrix, m, matrix);
    }
    if ((short)param_2 != 0) {
        fn_8000C9FC(m, param_2);
        fn_801C5DA8(matrix, m, matrix);
    }
    if ((short)param_4 != 0) {
        fn_8000CBA4(m, param_4);
        fn_801C5DA8(matrix, m, matrix);
    }
}

extern "C" void fn_801C61AC(void*);
extern f32 g_mDoMtx_stack_now[3][4];
extern "C" void fn_8000C9FC(f32 m[3][4], u32 angle) {
    f32 c = lbl_802F0BC0[(angle >> 5) & 0x7FF][1];
    f32 s = lbl_802F0BC0[(angle >> 5) & 0x7FF][0];
    m[0][0] = lbl_802FFB60;
    m[0][1] = lbl_802FFB64;
    m[0][2] = lbl_802FFB64;
    m[0][3] = lbl_802FFB64;
    m[1][0] = lbl_802FFB64;
    m[1][1] = c;
    m[1][2] = -s;
    m[1][3] = lbl_802FFB64;
    m[2][0] = lbl_802FFB64;
    m[2][1] = s;
    m[2][2] = c;
    m[2][3] = lbl_802FFB64;
}

extern "C" void fn_8000CA54(f32 matrix[3][4], u32 angle) {
    f32 m[3][4];
    f32 c = lbl_802F0BC0[(angle >> 5) & 0x7FF][1];
    f32 s = lbl_802F0BC0[(angle >> 5) & 0x7FF][0];
    m[0][1] = lbl_802FFB64;
    m[0][0] = lbl_802FFB60;
    m[0][2] = lbl_802FFB64;
    m[0][3] = lbl_802FFB64;
    m[1][0] = lbl_802FFB64;
    m[1][1] = c;
    m[1][2] = -s;
    m[1][3] = lbl_802FFB64;
    m[2][0] = lbl_802FFB64;
    m[2][1] = s;
    m[2][2] = c;
    m[2][3] = lbl_802FFB64;
    fn_801C5DA8(matrix, m, matrix);
}

extern "C" void fn_8000CAD0(f32 m[3][4], u32 angle) {
    f32 c = lbl_802F0BC0[(angle >> 5) & 0x7FF][1];
    f32 s = lbl_802F0BC0[(angle >> 5) & 0x7FF][0];
    m[0][0] = c;
    m[0][1] = lbl_802FFB64;
    m[0][2] = s;
    m[0][3] = lbl_802FFB64;
    m[1][0] = lbl_802FFB64;
    m[1][1] = lbl_802FFB60;
    m[1][2] = lbl_802FFB64;
    m[1][3] = lbl_802FFB64;
    m[2][0] = -s;
    m[2][1] = lbl_802FFB64;
    m[2][2] = c;
    m[2][3] = lbl_802FFB64;
}

extern "C" void fn_8000CB28(f32 matrix[3][4], u32 angle) {
    f32 m[3][4];
    f32 c = lbl_802F0BC0[(angle >> 5) & 0x7FF][1];
    f32 s = lbl_802F0BC0[(angle >> 5) & 0x7FF][0];
    m[0][0] = c;
    m[0][1] = lbl_802FFB64;
    m[0][2] = s;
    m[0][3] = lbl_802FFB64;
    m[1][0] = lbl_802FFB64;
    m[1][1] = lbl_802FFB60;
    m[1][2] = lbl_802FFB64;
    m[1][3] = lbl_802FFB64;
    m[2][0] = -s;
    m[2][1] = lbl_802FFB64;
    m[2][2] = c;
    m[2][3] = lbl_802FFB64;
    fn_801C5DA8(matrix, m, matrix);
}

extern "C" void fn_8000CBA4(f32 m[3][4], u32 angle) {
    f32 c = lbl_802F0BC0[(angle >> 5) & 0x7FF][1];
    f32 s = lbl_802F0BC0[(angle >> 5) & 0x7FF][0];
    m[0][0] = c;
    m[0][1] = -s;
    m[0][2] = lbl_802FFB64;
    m[0][3] = lbl_802FFB64;
    m[1][0] = s;
    m[1][1] = c;
    m[1][2] = lbl_802FFB64;
    m[1][3] = lbl_802FFB64;
    m[2][0] = lbl_802FFB64;
    m[2][1] = lbl_802FFB64;
    m[2][2] = lbl_802FFB60;
    m[2][3] = lbl_802FFB64;
}

extern "C" void fn_8000CBFC(f32 matrix[3][4], u32 angle) {
    f32 c = lbl_802F0BC0[(angle >> 5) & 0x7FF][1];
    f32 m[3][4];
    f32 s = lbl_802F0BC0[(angle >> 5) & 0x7FF][0];
    m[0][0] = c;
    m[0][2] = lbl_802FFB64;
    m[0][3] = lbl_802FFB64;
    m[0][1] = -s;
    m[1][0] = s;
    m[1][1] = c;
    m[1][2] = lbl_802FFB64;
    m[1][3] = lbl_802FFB64;
    m[2][0] = lbl_802FFB64;
    m[2][1] = lbl_802FFB64;
    m[2][2] = lbl_802FFB60;
    m[2][3] = lbl_802FFB64;
    fn_801C5DA8(matrix, m, matrix);
}

extern "C" Vec test_sub_801158C0(const Vec* a, const Vec* b);
extern "C" Vec test_norm_80115A74(Vec* a);
extern "C" Vec test_cross_801159B4(const Vec* a, const Vec* b);
#pragma opt_lifetimes off
extern "C" void mDoMtx_lookAt(Mtx mtx, const Vec* eyePtr, const Vec* centerPtr, s16 bank) {
    Mtx m;
    Vec eye;
    Vec right;
    Vec up;
    Vec dir;
    Vec center;
    Vec tmp1;
    Vec tmp2;
    Vec tmp3;
    Vec tmp4;
    Vec tmp5;
    Vec tmp6;
    Vec tmp7;

    eye = *eyePtr;
    center = *centerPtr;

    fn_801158C0(&tmp1.x, &eye.x, &center.x);
    dir = tmp1;
    fn_80115A74(&tmp2.x, &dir.x);

    right.x = 0.0f;
    right.y = 1.0f;
    right.z = 0.0f;
    fn_801159B4(&tmp3.x, &right.x, &dir.x);
    right = tmp3;

    if (!fn_80115AC8(&right.x)) {
        f32 zero = 0.0f;
        right.x = -dir.y;
        right.y = zero;
        right.z = zero;
        fn_801159B4(&tmp4.x, &right.x, &dir.x);
        right = tmp4;
        fn_80115A74(&tmp5.x, &right.x);
    }

    fn_801159B4(&tmp6.x, &dir.x, &right.x);
    up = tmp6;
    fn_80115A74(&tmp7.x, &up.x);

    mtx[0][0] = right.x;
    mtx[0][1] = right.y;
    mtx[0][2] = right.z;
    mtx[0][3] = -fn_801C69CC(&right.x, &eye.x);

    mtx[1][0] = up.x;
    mtx[1][1] = up.y;
    mtx[1][2] = up.z;
    mtx[1][3] = -fn_801C69CC(&up.x, &eye.x);

    mtx[2][0] = dir.x;
    mtx[2][1] = dir.y;
    mtx[2][2] = dir.z;
    mtx[2][3] = -fn_801C69CC(&dir.x, &eye.x);

    f32 c = lbl_802F0BC0[((u16)bank >> 5)][1];
    f32 s = lbl_802F0BC0[((u16)bank >> 5)][0];
    m[0][0] = c;
    m[0][1] = -s;
    m[0][2] = 0.0f;
    m[0][3] = 0.0f;
    m[1][0] = s;
    m[1][1] = c;
    m[1][2] = 0.0f;
    m[1][3] = 0.0f;
    m[2][0] = 0.0f;
    m[2][1] = 0.0f;
    m[2][2] = 1.0f;
    m[2][3] = 0.0f;
    fn_801C5DA8(m, mtx, mtx);
}
#pragma opt_lifetimes reset
extern "C" void* fn_8000CEC4(void* ptr, s16 param_2) {
    if (ptr != nullptr && param_2 > 0) {
        fn_8015AB1C(ptr);
    }
    return ptr;
}

extern const f32 lbl_802FF238;
extern "C" void fn_801158C0(f32*, f32*, f32*);
extern "C" bool fn_80115AC8(f32*);
extern "C" void fn_801C6350(f32 (*)[4], f32*, f32*, f32*);
extern "C" void fn_8000CF00(register f32 (*matrix)[4], const f32* eye, const f32* target, const f32* up, register u32 angle)
{
    f32 m[3][4];
    f32 a[3];
    a[0] = eye[0]; a[1] = eye[1]; a[2] = eye[2];
    f32 b[3];
    b[0] = target[0]; b[1] = target[1]; b[2] = target[2];
    f32 c[3];
    c[0] = up[0]; c[1] = up[1]; c[2] = up[2];
    f32 diff[3];
    fn_801158C0(diff, a, b);
    f32 dir[3];
    dir[0] = diff[0]; dir[1] = diff[1]; dir[2] = diff[2];
    if (!fn_80115AC8(dir)) b[2] += 1.0f;
    if ((f32)__fabs(c[0]) < lbl_802FF238 &&
        (f32)__fabs(c[1]) < lbl_802FF238 &&
        (f32)__fabs(c[2]) < lbl_802FF238) {
        c[1] = 1.0f;
    }
    fn_801C6350(matrix, a, c, b);
    f32 co = lbl_802F0BC0[(angle >> 5) & 0x7FF][1];
    f32 s = lbl_802F0BC0[(angle >> 5) & 0x7FF][0];
    m[0][0] = co;
    m[0][1] = -s;
    m[0][2] = 0.0f;
    m[0][3] = 0.0f;
    m[1][0] = s;
    m[1][1] = co;
    m[1][2] = 0.0f;
    m[1][3] = 0.0f;
    m[2][0] = 0.0f;
    m[2][1] = 0.0f;
    m[2][2] = 1.0f;
    m[2][3] = 0.0f;
    fn_801C5DA8(m, matrix, matrix);
}

#pragma fp_contract off
extern "C" void mDoMtx_concatProjView(f32 (*self)[4], const f32 (*m)[4], f32 (*out)[4]) {
    fn_801C5DA8(self, m, out);
    out[3][0] = self[3][2] * m[2][0] + (self[3][0] * m[0][0] + self[3][1] * m[1][0]);
    out[3][1] = self[3][2] * m[2][1] + (self[3][0] * m[0][1] + self[3][1] * m[1][1]);
    out[3][2] = self[3][2] * m[2][2] + (self[3][0] * m[0][2] + self[3][1] * m[1][2]);
    out[3][3] = self[3][3] + (self[3][2] * m[2][3] + (self[3][0] * m[0][3] + self[3][1] * m[1][3]));
}

#pragma fp_contract off
extern "C" int mDoMtx_inverseTranspose(const f32 src[3][4], f32 dst[3][4]) {
    f32 det = src[0][0] * src[1][1] * src[2][2] +
              src[0][1] * src[1][2] * src[2][0] +
              src[0][2] * src[1][0] * src[2][1] -
              src[2][0] * src[1][1] * src[0][2] -
              src[1][0] * src[0][1] * src[2][2] -
              src[0][0] * src[2][1] * src[1][2];

    if (0.0f == det) {
        return 0;
    }

    f32 invDet = 1.0f / det;
    f32 a00 = src[0][0];
    f32 a10 = src[1][0];
    f32 m20 = invDet * (src[0][1] * src[1][2] - src[1][1] * src[0][2]);
    f32 m21 = invDet * -(a00 * src[1][2] - src[0][2] * a10);
    f32 m22 = invDet * (a00 * src[1][1] - a10 * src[0][1]);
    f32 m00 = invDet * (src[1][1] * src[2][2] - src[2][1] * src[1][2]);
    f32 m01 = invDet * -(a10 * src[2][2] - src[2][0] * src[1][2]);
    f32 m02 = invDet * (a10 * src[2][1] - src[2][0] * src[1][1]);
    f32 m10 = invDet * -(src[0][1] * src[2][2] - src[2][1] * src[0][2]);
    f32 m11 = invDet * (a00 * src[2][2] - src[2][0] * src[0][2]);
    f32 m12 = invDet * -(src[0][0] * src[2][1] - src[2][0] * src[0][1]);

    dst[2][0] = m20;
    dst[2][1] = m21;
    dst[2][2] = m22;
    dst[0][0] = m00;
    dst[0][1] = m01;
    dst[0][2] = m02;
    dst[0][3] = 0.0f;
    dst[1][0] = m10;
    dst[1][1] = m11;
    dst[1][2] = m12;
    dst[1][3] = 0.0f;
    dst[2][3] = 0.0f;
    return 1;
}
#pragma fp_contract reset

#pragma fp_contract reset
extern "C" void fn_8000D318(void) {
    f32 m[3][4];
    fn_801C61AC(m);
    fn_801C5DA8(g_mDoMtx_stack_now, m, g_mDoMtx_stack_now);
}

extern "C" void fn_801C622C(void*);
extern "C" void fn_8000D350(void) {
    f32 m[3][4];
    fn_801C622C(m);
    fn_801C5DA8(g_mDoMtx_stack_now, m, g_mDoMtx_stack_now);
}

