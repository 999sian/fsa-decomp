// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x801cafd4-0x801e0c34 (354 functions). split_file divides it into the game's real files.

#include <types.h>
typedef struct {
    u32 a;
    u32 b;
} Pair81FC;
extern "C" s32 fn_801D28AC(s32 chan, void* cb);
#include <Dolphin/mtx.h>
#include <Dolphin/GX/GXFifo.h>
#include "Dolphin/hw_regs.h"
#include "dolphin/ar/ar.h"
#include "Dolphin/GX/GXEnum.h"

#define GET_TILE_COUNT(a, b) (((a) + (1 << (b)) - 1) >> (b))

// Same macros as sdk/Dolphin/GX/GXHardware.h (bits numbered from the top).
#define GX_SET_REG(reg, x, st, end) ((reg) = __rlwimi((reg), (x), 31 - (end), (st), (end)))
#define GX_BP_LOAD_REG(data)                \
	*(volatile u8*)0xCC008000  = 0x61;      \
	*(volatile u32*)0xCC008000 = (data)


static inline void __GXGetTexTileShift(u32 format, u32* widthTiles, u32* heightTiles)
{
	switch (format) {
	case GX_TF_I4:
	case GX_TF_C4:
	case GX_TF_CMPR:
	case GX_CTF_R4:
	case GX_CTF_Z4:
		*widthTiles  = 3;
		*heightTiles = 3;
		break;

	case GX_TF_I8:
	case GX_TF_IA4:
	case GX_TF_C8:
	case GX_TF_Z8:
	case GX_CTF_RA4:
	case GX_CTF_R8:
	case GX_CTF_G8:
	case GX_CTF_B8:
	case GX_CTF_A8:
	case GX_CTF_Z8M:
	case GX_CTF_Z8L:
		*widthTiles  = 3;
		*heightTiles = 2;
		break;

	case GX_TF_IA8:
	case GX_TF_RGB565:
	case GX_TF_RGB5A3:
	case GX_TF_RGBA8:
	case GX_TF_C14X2:
	case GX_TF_Z16:
	case GX_TF_Z24X8:
	case GX_CTF_RA8:
	case GX_CTF_GB8:
	case GX_CTF_RG8:
	case GX_CTF_Z16L:
		*widthTiles  = 2;
		*heightTiles = 2;
		break;

	default:
		*heightTiles = 0;
		*widthTiles  = 0;
		break;
	}
}


#include "dolphin/gx/GXStruct.h"
extern "C" void* __OSSetInterruptHandler(s32 interrupt, void (*handler)(void*, void*));
extern "C" void OSInitThreadQueue(void* queue);
extern "C" void __OSUnmaskInterrupts(u32 mask);
extern "C" u8 lbl_802F7D60[];
extern "C" void* memcpy(void* dst, const void* src, unsigned long n);
extern void* lbl_802FFA4C;
extern "C" s32 fn_801D61F8(void* self);
extern "C" s32 fn_801D4C78(void* self);
extern "C" s32 fn_801D4EFC(void* self, s32 a);
extern "C" s32 fn_801D513C(void* self, s32 a);
extern "C" void fn_801D2F34(s32 a);
extern "C" void fn_801DF650(s32 a);
extern "C" void fn_801DB994(void);
extern "C" void fn_801DD968(void);
extern "C" void __GXUpdateBPMask(void);
extern "C" void fn_801DBB5C(void);
extern "C" void fn_801DA184(void);
extern "C" void fn_801DA878(void);
extern "C" void fn_801DA240(void);
extern "C" void fn_801C4F24(long, unsigned long);
extern "C" int fn_801C5190(s32 chan, s32* out);
extern "C" void fn_801C4FB4(unsigned long);
extern "C" void fn_801C58A8(int, void (*)(void));
extern "C" void fn_801CD214(int);
extern "C" void fn_801CD620(void);
extern u8 lbl_802F7D20[];
extern void* lbl_802FF9B4;
extern void* lbl_802FF9B0;
extern "C" u32 OSGetTick(void);
extern u32 lbl_802FEA30;
extern void* lbl_802FF9C0;
extern void* lbl_802FF9C8;
extern void* lbl_802FF9C4;
extern "C" void OSRegisterVersion(const char* version);
extern "C" void fn_801D14E4(void* a, void* b);
extern "C" void __DSP_debug_printf(const char* fmt, ...);
extern int lbl_802FF9F8;
extern void* lbl_802FEA20;
extern u8 lbl_8029DAA8[];
extern void* lbl_802FFA08;
extern void* lbl_802FFA0C;
extern void* lbl_802FFA10;
extern void* lbl_802FFA14;
extern void* __peReg;
extern u8 lbl_802FFA70;
extern u8 lbl_802FFA74;
extern void* __piReg;
extern u8 lbl_802FFA54;
extern u8* __GXData;
extern volatile u16* __cpReg;
extern f32 lbl_80301EC0;
extern int lbl_802FF9D8;
extern int lbl_802FF9E4;
extern int lbl_802FF9EC;
extern int lbl_802FF9F0;
typedef struct {
    Mtx23 v;
} GXProjVals;
extern f32 lbl_80301F68;
extern f32 lbl_80301F6C;
extern "C" void fn_801DD410(void* a, void* b, u32 c);
extern "C" void __GXFlushTextureState(void);
extern u8 lbl_8029E5C0[];


extern "C" int OSDisableInterrupts(void);
extern "C" void OSRestoreInterrupts(int state);
extern "C" void PPCSync(void);
extern "C" void fn_801D9D20(u8 enable);
extern "C" void fn_801D9D54(u32 a, u8 b);
extern "C" void fn_801D9D84(u32 a, u8 b);
extern void* lbl_802FFA48;
extern "C" void fn_801C5050(int);
extern "C" void OSClearContext(void*);
extern "C" void OSSetCurrentContext(void*);
extern "C" void fn_801C4A28(void*);
extern "C" BOOL EXIDeselect(s32 chan);
extern "C" BOOL EXIUnlock(s32 chan);
extern "C" BOOL EXIProbe(s32 chan);
extern "C" BOOL EXISelect(s32 chan, u32 device, u32 frequency);
extern "C" BOOL EXIImm(s32 chan, void* buf, s32 len, u32 type, void* callback);
extern "C" BOOL EXISync(s32 chan);
extern "C" void fn_801C4AF4(void*);
extern "C" int fn_801C42F4(void);
extern "C" void fn_801CDB9C(int);
extern "C" int fn_801CEB00(unsigned int param_1);

extern int lbl_802FF928;
extern int lbl_802FF960;
extern int lbl_802FF948;
extern int lbl_802FE9EC;
extern int lbl_802FF964;
int lbl_802FF8F4;
extern unsigned long lbl_802FF944;
extern unsigned long lbl_802FE9F8;
extern unsigned long lbl_802FE9F4;
extern unsigned long CurrTvMode_802FF92C;
int jumptable_8029D79C[];
extern "C" int fn_801CB248(int param_1) {
    volatile u32 pad;
    int r30 = param_1;
    int r31 = lbl_802FF8F4;
    BOOL enabled = OSDisableInterrupts();
    lbl_802FF8F4 = r30;
    OSRestoreInterrupts(enabled);
    return r31;
}

extern int lbl_802FF8E4;
extern int lbl_802FF8EC;
extern int lbl_802F7BC8[];
extern u64 lbl_802FF910;
extern int lbl_802FF938;
extern "C" void fn_801C12E4(int param);
extern "C" void fn_801CBA74(void* a, void* b, void* c, void* d, void* e);
extern "C" void fn_801CBD48(unsigned short a, unsigned short b, unsigned char c, unsigned short d, unsigned short e, unsigned short f, unsigned short g, unsigned short h, int param_1);
extern "C" u8* fn_801CB2D0(int param_1) {
    if (param_1 > 0x1a) {
        return NULL;
    }
    return ((u8* (*)())jumptable_8029D79C[param_1])();
}

extern "C" void fn_801CB370(int mode) {
    u32 format = (u32)mode >> 2;
    u32 scan = mode & 2;
    *(u32*)0x800000cc = format;
    u8* timing = ((u8* (*)(int))fn_801CB2D0)(mode);
    volatile u16* vi = (volatile u16*)0xcc002000;
    vi[1] = 2;
    for (volatile u32 i = 0; i < 1000; i++) {}
    vi[1] = 0;
    vi[3] = *(u16*)(timing + 0x1A);
    vi[2] = timing[0x1E] | (timing[0x1D] << 8);
    vi[5] = timing[0x1C] | (timing[0x1F] << 7);
    vi[4] = (*(u16*)(timing + 0x20) * 2) & 0xFFFE;
    vi[0] = (u16) timing[0x0];
    vi[7] = *(u16*)(timing + 0x4) + ((*(u16*)(timing + 0x2) * 2) - 2);
    vi[6] = *(u16*)(timing + 0x8) + 2;
    vi[9] = *(u16*)(timing + 0x6) + ((*(u16*)(timing + 0x2) * 2) - 2);
    vi[8] = *(u16*)(timing + 0xA) + 2;
    vi[11] = timing[0xC] | (*(u16*)(timing + 0x10) << 5);
    vi[10] = timing[0xE] | (*(u16*)(timing + 0x14) << 5);
    vi[13] = timing[0xD] | (*(u16*)(timing + 0x12) << 5);
    vi[12] = timing[0xF] | (*(u16*)(timing + 0x16) << 5);
    vi[36] = 0x2828;
    vi[27] = 1;
    vi[26] = 0x1001;
    vi[25] = *(u16*)(timing + 0x1A) + 1;
    vi[24] = (((s32) *(u16*)(timing + 0x18) / 2) + 1) | 0x1000;
    if ((mode != 2) && (mode != 3) && (mode != 0x1A)) {
        vi[1] = (s16) ((scan * 4) | 1 | (format << 8));
        vi[54] = 0;
        return;
    }
    vi[1] = (s16) ((format << 8) | 5);
    vi[54] = 1;
}

extern "C" void fn_801CBA20(void) {
    int interrupt_state = OSDisableInterrupts();
    int original = lbl_802FF8E4;
    fn_801C12E4(lbl_802FF8EC);
    int new_val = lbl_802FF8E4;
    if (original != new_val) {
        OSRestoreInterrupts(interrupt_state);
    }
}

#pragma opt_dead_assignments off
extern "C" void fn_801CBA74(void* config, void* a, void* b, void* c, void* d) {
    u8* p = (u8*)config;
    volatile u32* top = (volatile u32*)a;
    volatile u32* bottom = (volatile u32*)b;
    volatile u32* rightTop = (volatile u32*)c;
    volatile u32* rightBottom = (volatile u32*)d;
    u16* regs = (u16*)lbl_802F7BC8;
    {
        s32 stride = p[0x2c] << 5;
        *top = *(volatile u32*)(p + 0x30) + ((*(u16*)(p + 0x16) / 16 * 32) + stride * *(u16*)(p + 0xe));
        *bottom = *(s32*)(p + 0x20) == 0 ? *top : *top + stride;
        if ((*(u16*)(p + 0xa) - (*(u16*)(p + 0xa) / 2) * 2) == 1) {
            u32 tmp = *top;
            *top = *bottom;
            *bottom = tmp;
        }
        *top &= 0x3fffffff;
        *bottom &= 0x3fffffff;
    }
    if (*(s32*)(p + 0x44)) {
        s32 stride = p[0x2c] << 5;
        *rightTop = *(volatile u32*)(p + 0x48) + ((*(u16*)(p + 0x16) / 16 * 32) + stride * *(u16*)(p + 0xe));
        *rightBottom = *(s32*)(p + 0x20) == 0 ? *rightTop : *rightTop + stride;
        if ((*(u16*)(p + 0xa) - (*(u16*)(p + 0xa) / 2) * 2) == 1) {
            u32 tmp = *rightTop;
            *rightTop = *rightBottom;
            *rightBottom = tmp;
        }
        *rightTop &= 0x3fffffff;
        *rightBottom &= 0x3fffffff;
    }
    u32 shift = (*top < 0x1000000 && *bottom < 0x1000000 && *rightTop < 0x1000000 && *rightBottom < 0x1000000) ? 0 : 1;
    if (shift) {
        *top >>= 5;
        *bottom >>= 5;
        *rightTop >>= 5;
        *rightBottom >>= 5;
    }
    regs[15] = *top;
    lbl_802FF910 |= 1ULL << 48;
    regs[14] = *top >> 16 | p[0x3c] << 8 | shift << 12;
    lbl_802FF910 |= 1ULL << 49;
    regs[19] = *bottom;
    lbl_802FF910 |= 1ULL << 44;
    regs[18] = *bottom >> 16;
    lbl_802FF910 |= 1ULL << 45;
    if (*(s32*)(p + 0x44)) {
        regs[17] = *rightTop;
        lbl_802FF910 |= 1ULL << 46;
        regs[16] = *rightTop >> 16;
        lbl_802FF910 |= 1ULL << 47;
        regs[21] = *rightBottom;
        lbl_802FF910 |= 1ULL << 42;
        regs[20] = *rightBottom >> 16;
        lbl_802FF910 |= 1ULL << 43;
    }
}
#pragma opt_dead_assignments reset
extern unsigned long long lbl_802FF910;
extern "C" void fn_801CBD48(u16 top, u16 height, u8 equ, u16 acv, u16 prbOdd, u16 prbEven, u16 psbOdd, u16 psbEven, int black) {
    u16 divisor, scale;
    int prb1, psb1, prb2, psb2;
    u16* regs = (u16*)lbl_802F7BC8;
    if (regs[54] & 1) {
        divisor = 1;
        scale = 2;
    } else {
        divisor = 2;
        scale = 1;
    }
    if (top - top / 2 * 2 == 0) {
        prb1 = prbOdd + scale * top;
        psb1 = psbOdd + scale * (divisor * acv - height - top);
        prb2 = prbEven + scale * top;
        psb2 = psbEven + scale * (divisor * acv - height - top);
    } else {
        prb1 = prbEven + scale * top;
        psb1 = psbEven + scale * (divisor * acv - height - top);
        prb2 = prbOdd + scale * top;
        psb2 = psbOdd + scale * (divisor * acv - height - top);
    }
    u16 lines = height / divisor;
    if (black) {
        prb1 += lines * 2 - 2;
        prb2 += lines * 2 - 2;
        lines = 0;
        psb1 += 2;
        psb2 += 2;
    }
    regs[0] = equ | (lines << 4);
    lbl_802FF910 |= 1ULL << 63;
    regs[7] = prb1;
    lbl_802FF910 |= 1ULL << 56;
    regs[6] = psb1;
    lbl_802FF910 |= 1ULL << 57;
    regs[9] = prb2;
    lbl_802FF910 |= 1ULL << 54;
    regs[8] = psb2;
    lbl_802FF910 |= 1ULL << 55;
}

extern int lbl_802FF918;
extern int lbl_802FF908;
extern u64 lbl_802FF910;
extern u64 lbl_802FF920;
extern int lbl_802FF8E8;
extern int lbl_802FF930;
extern "C" u64 fn_801E16C8(u64, int);
extern "C" u64 fn_801E16A4(u64, int);
extern "C" void fn_801CC710(void) {
    u16* regs = (u16*)lbl_802F7BC8;
    int enabled = OSDisableInterrupts();
    lbl_802FF918 |= lbl_802FF908;
    lbl_802FF908 = 0;
    lbl_802FF920 |= lbl_802FF910;
    while (*(volatile u64*)&lbl_802FF910) {
        u64 changed = lbl_802FF910;
        u32 index = __cntlzw(fn_801E16C8(changed, 32));
        unsigned int low = changed & 0xffffffff;
        index = index < 32 ? index : 32 + __cntlzw(low);
        (regs + 60)[index] = regs[index];
        lbl_802FF910 &= ~fn_801E16A4(1, 63 - index);
    }
    lbl_802FF8E8 = 1;
    lbl_802FF930 = ((int*)regs)[72];
    OSRestoreInterrupts(enabled);
}

extern "C" void fn_801CC840(int param_1) {
    char* base = (char*)lbl_802F7BC8;
    int interrupt_state = OSDisableInterrupts();
    *(int*)(base + 0x120) = param_1;
    lbl_802FF938 = 1;
    fn_801CBA74((void*)(base + 0xf0), (void*)(base + 0x124), (void*)(base + 0x128),
               (void*)(base + 0x13c), (void*)(base + 0x140));
    OSRestoreInterrupts(interrupt_state);
}

extern "C" void* lbl_802FF934;
extern "C" void* fn_801CC8AC(void)
{
	return lbl_802FF934;
}

extern "C" void fn_801CC8B4(int param_1) {
    int saved_param = param_1;
    char* base = (char*)lbl_802F7BC8;
    int interrupt_state = OSDisableInterrupts();
    *(int*)(base + 0x130) = saved_param;
    
    void* ptr_144 = *(void**)(base + 0x144);
    unsigned char* data = (unsigned char*)ptr_144;
    
    unsigned short arg1 = *(unsigned short*)(base + 0xfa);
    unsigned short arg2 = *(unsigned short*)(base + 0xf6);
    unsigned char arg3 = data[0x0];
    unsigned short arg4 = *(unsigned short*)(data + 0x2);
    unsigned short arg5 = *(unsigned short*)(data + 0x4);
    unsigned short arg6 = *(unsigned short*)(data + 0x6);
    unsigned short arg7 = *(unsigned short*)(data + 0x8);
    unsigned short arg8 = *(unsigned short*)(data + 0xa);
    
    fn_801CBD48(arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, saved_param);
    OSRestoreInterrupts(interrupt_state);
}

extern "C" int fn_801CC930(void)
{
	return lbl_802FF8E4;
}

int fn_801CC938(void) {
    u32 val1, val2, val3;
    int i;
    
    for (i = 0; i < 10; i++) {
        val1 = *(vu16*)0xcc00202c;
        val2 = *(vu16*)0xcc00202e;
        val3 = *(vu16*)0xcc00202c;
        if (val1 == val3) {
            return val1 + (val2 << 16);
        }
    }
    return 0;
}

extern "C" u32 VIGetCurrentLine(void)
{
    u16* timing = (u16*)lbl_802FF928;
    int state = OSDisableInterrupts();
    u32 v = __VIRegs[22] & 0x7ff;
    u32 h, prev;
    do {
        prev = v;
        v = __VIRegs[22] & 0x7ff;
        h = __VIRegs[23] & 0x7ff;
    } while (prev != v);
    --h;
    --v;
    u32 halfLine = v * 2 + h / ((u16*)lbl_802FF928)[13];
    OSRestoreInterrupts(state);
    if (halfLine >= timing[12]) {
        halfLine -= timing[12];
    }
    return halfLine >> 1;
}

extern "C" u32 fn_801CC9A0(void) {
    u32 val1_masked, val2_masked, val3_masked;
    u32 result;
    u32 divisor;
    u32 threshold;
    u32 dummy[4];  // force stack frame to 0x20
    
    int interrupt_state = OSDisableInterrupts();
    
    for (int i = 0; i < 10; i++) {
        val1_masked = (*(vu16*)0xcc00202c) & 0x7ff;
        val2_masked = (*(vu16*)0xcc00202e) & 0x7ff;
        val3_masked = (*(vu16*)0xcc00202c) & 0x7ff;
        
        if (val1_masked == val3_masked) {
            divisor = *(u16*)((u32)&lbl_802FF928 + 0x1a);
            result = (val3_masked - 1) * 2 + (val2_masked - 1) / divisor;
            
            OSRestoreInterrupts(interrupt_state);
            
            threshold = *(u16*)((u32)&lbl_802FF928 + 0x18);
            if (result > threshold) {
                result -= threshold;
            }
            
            return result >> 1;
        }
    }
    
    OSRestoreInterrupts(interrupt_state);
    return 0;
}

#include "dolphin/vi.h"
extern VIPositionInfo lbl_802F7CB8; // HorVer
#define CurrTiming ((VITimingInfo*)lbl_802FF928)
// __VIDisplayPositionToXY: turns the beam's counters into a position on the screen. y is -1 while the beam is
// outside of the picture.
#pragma scheduling 603
extern "C" void fn_801CCAA0(u32 hct, u32 vct, s16* x, s16* y) {
    u32 halfLine = ((vct - 1) << 1) + ((hct - 1) / CurrTiming->hlw);

    if (lbl_802F7CB8.nonInter == VI_INTERLACE) {
        if (halfLine < CurrTiming->numHalfLines) {
            if (halfLine < CurrTiming->prbOdd + CurrTiming->equ * 3) {
                *y = -1;
            } else if (halfLine >= CurrTiming->numHalfLines - CurrTiming->psbOdd) {
                *y = -1;
            } else {
                *y = (halfLine - CurrTiming->equ * 3 - CurrTiming->prbOdd) & ~1;
            }
        } else {
            halfLine -= CurrTiming->numHalfLines;
            if (halfLine < CurrTiming->prbEven + CurrTiming->equ * 3) {
                *y = -1;
            } else if (halfLine >= CurrTiming->numHalfLines - CurrTiming->psbEven) {
                *y = -1;
            } else {
                *y = ((halfLine - CurrTiming->equ * 3 - CurrTiming->prbEven) & ~1) + 1;
            }
        }
    } else if (lbl_802F7CB8.nonInter == VI_NON_INTERLACE) {
        if (halfLine >= CurrTiming->numHalfLines) {
            halfLine -= CurrTiming->numHalfLines;
        }
        if (halfLine < CurrTiming->prbOdd + CurrTiming->equ * 3) {
            *y = -1;
        } else if (halfLine >= CurrTiming->numHalfLines - CurrTiming->psbOdd) {
            *y = -1;
        } else {
            *y = (halfLine - CurrTiming->equ * 3 - CurrTiming->prbOdd) & ~1;
        }
    } else if (lbl_802F7CB8.nonInter == VI_PROGRESSIVE) {
        if (halfLine < CurrTiming->numHalfLines) {
            if (halfLine < CurrTiming->prbOdd + CurrTiming->equ * 3) {
                *y = -1;
            } else if (halfLine >= CurrTiming->numHalfLines - CurrTiming->psbOdd) {
                *y = -1;
            } else {
                *y = halfLine - CurrTiming->equ * 3 - CurrTiming->prbOdd;
            }
        } else {
            halfLine -= CurrTiming->numHalfLines;
            if (halfLine < CurrTiming->prbEven + CurrTiming->equ * 3) {
                *y = -1;
            } else if (halfLine >= CurrTiming->numHalfLines - CurrTiming->psbEven) {
                *y = -1;
            } else {
                *y = (halfLine - CurrTiming->equ * 3 - CurrTiming->prbEven) & ~1;
            }
        }
    }
    *x = hct - 1;
}
#pragma scheduling reset
extern "C" void* memset(void* s, int c, unsigned long n);
extern "C" void fn_801CD3B8(int unused, unsigned long param) {
    s32 out[4];
    s32 pad[3];
    s32 chan;
    s32 r5;
    s32 idx;
    u32 mask;

    if ((param & 0xf) == 0) {
        fn_801CD214(lbl_802FE9EC);
        chan = lbl_802FE9EC;
        lbl_802FF944 = lbl_802FF944 | (0x80000000 >> chan);
        fn_801C5190(chan, out);
        fn_801C4F24(chan, lbl_802FE9F4 | 0x400000);
        fn_801C4FB4(lbl_802FF944);
    }
    r5 = lbl_802FF948;
    *(volatile s32*)&lbl_802FE9EC = __cntlzw(r5);
    idx = *(volatile s32*)&lbl_802FE9EC;
    if (idx != 0x20) {
        mask = 0x80000000 >> idx;
        lbl_802FF948 = r5 & ~mask;
        memset(lbl_802F7D20 + idx * 12, 0, 12);
        fn_801C58A8(*(volatile s32*)&lbl_802FE9EC, fn_801CD620);
    }
}

extern "C" void fn_801BFCE8(int, int);
extern unsigned long lbl_802FF950;
extern unsigned long lbl_802FF954;
extern unsigned long lbl_802FF958;
extern unsigned long lbl_802FF95C;
extern "C" void fn_801CD47C(int param_1, unsigned long param_2) {
    int state;
    unsigned long mask = 0x80000000U >> param_1;
    if (lbl_802FF944 & mask) {
        if (!(param_2 & 0xF)) {
            fn_801CD214(param_1);
        }
        if (param_2 & 8) {
            state = OSDisableInterrupts();
            fn_801C5050(mask);
            unsigned long inv = ~mask;
            lbl_802FF944 &= inv;
            lbl_802FF950 &= inv;
            lbl_802FF954 &= inv;
            lbl_802FF958 &= inv;
            lbl_802FF95C &= inv;
            fn_801BFCE8(param_1, 0);
            OSRestoreInterrupts(state);
        }
    }
}

extern "C" void fn_801CD548(s32 arg1) {
    u32 top = 0x80000000U;
    s32 temp_r30;
    s32 sp1C;

    if (!(arg1 & 0xF)) {
        temp_r30 = lbl_802FE9EC;
        lbl_802FF944 |= top >> temp_r30;
        fn_801C5190(temp_r30, &sp1C);
        fn_801C4F24(temp_r30, lbl_802FE9F4 | 0x400000);
        fn_801C4FB4(lbl_802FF944);
        lbl_802FF950 |= top >> lbl_802FE9EC;
    }
    lbl_802FE9EC = __cntlzw(lbl_802FF948);
    if (lbl_802FE9EC != 0x20) {
        lbl_802FF948 &= ~(top >> lbl_802FE9EC);
        memset(lbl_802F7D20 + lbl_802FE9EC * 12, 0, 12);
        fn_801C58A8(lbl_802FE9EC, fn_801CD620);
    }
}

extern "C" unsigned long SIGetType(long chan);
extern "C" void fn_801C4F24(long, unsigned long);
extern "C" void fn_801C4F38(void);
extern "C" void fn_801CE100(long chan, unsigned long command) {
    int enabled = OSDisableInterrupts();
    unsigned long chanBit = 0x80000000 >> chan;
    if ((lbl_802FF944 & chanBit) && !(SIGetType(chan) & 0x20000000)) {
        if (lbl_802FE9F8 < 2 && command == 2) {
            command = 0;
        }
        if (*(unsigned char*)0x800030E3 & 0x20) {
            command = 0;
        }
        fn_801C4F24(chan, lbl_802FE9F4 | 0x400000 | (command & 3));
        fn_801C4F38();
    }
    OSRestoreInterrupts(enabled);
}

extern unsigned long __PADSpec;
extern void* lbl_802FE9FC;
extern unsigned long lbl_802FE9F8;
extern "C" void fn_801CE218(void);
extern "C" void fn_801CE38C(void);
extern "C" void fn_801CE500(void);
extern "C" void fn_801CE1B8(unsigned long spec) {
    __PADSpec = 0;
    switch (spec) {
    case 0:
        lbl_802FE9FC = (void*)fn_801CE218;
        break;
    case 1:
        lbl_802FE9FC = (void*)fn_801CE38C;
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        lbl_802FE9FC = (void*)fn_801CE500;
        break;
    }
    lbl_802FE9F8 = spec;
}

void fn_801CE970(int r31) {
    int interrupt_state = OSDisableInterrupts();
    fn_801C5050(r31);
    OSRestoreInterrupts(interrupt_state);
}

extern "C" int fn_801CE9E4(int param_1) {
    if (*(int*)(&lbl_802FF960) != 0) {
        fn_801CEB00(0);
    }
    
    if (param_1 == 0) {
        return 0;
    }
    
    int interrupt_state = OSDisableInterrupts();
    int result = 0;
    
    if ((*(int*)(&lbl_802FF948) == 0) && (*(int*)(&lbl_802FE9EC) == 0x20)) {
        if (fn_801C42F4() == 0) {
            result = 1;
        }
    }
    
    OSRestoreInterrupts(interrupt_state);
    
    if (*(int*)(&lbl_802FF964) == 0) {
        if (result != 0) {
            fn_801CDB9C(0xf0000000);
            *(int*)(&lbl_802FF964) = 1;
            return 0;
        }
    } else {
        *(int*)(&lbl_802FF964) = 0;
        return 1;
    }
    
    return result;
}

extern "C" void fn_801CEAA0(void* param_1) {
    char context[720];
    
    if (*(void**)(&lbl_802FF960) != NULL) {
        OSClearContext(context);
        OSSetCurrentContext(context);
        ((void(*)(void))*(void**)(&lbl_802FF960))();;
        OSClearContext(context);
        OSSetCurrentContext(param_1);
    }
}

extern "C" int fn_801CEB00(unsigned int param_1) {
    u32 padding[2];
    int old_value = lbl_802FF960;
    lbl_802FF960 = param_1;
    
    if (param_1 != 0) {
        fn_801C4A28((void*)fn_801CEAA0);
    } else {
        fn_801C4AF4((void*)fn_801CEAA0);
    }
    
    return old_value;
}

extern "C" int __PADDisableRecalibration(int param_1) {
    int state = OSDisableInterrupts();
    
    volatile unsigned char* ptr = (volatile unsigned char*)0x800030E3;
    unsigned char val = *ptr;
    
    int result = (val >> 6) & 1;
    
    val = (val & 0xBF);
    *ptr = val;
    
    if (param_1 != 0) {
        val = *ptr;
        val = (val | 0x40);
        *ptr = val;
    }
    
    OSRestoreInterrupts(state);
    return result;
}

extern "C" void fn_801CEC14(u32 start, u32 length) {
    int enabled = OSDisableInterrupts();
    ((volatile u16*)0xCC005000)[24] = (u16)((((volatile u16*)0xCC005000)[24] & ~0x3FF) | (start >> 16));
    ((volatile u16*)0xCC005000)[25] = (u16)((((volatile u16*)0xCC005000)[25] & ~0xFFE0) | (0xFFFF & start));
    ((volatile u16*)0xCC005000)[27] = (u16)((((volatile u16*)0xCC005000)[27] & ~0x7FFF) | (u16)((length >> 5) & 0xFFFF));
    OSRestoreInterrupts(enabled);
}

volatile unsigned long __AIRegs[8] : 0xCC006C00;
extern const char* lbl_802FEA08;
extern void* lbl_802FF970;
extern void* lbl_802FF974;
extern void* lbl_802FF978;
extern BOOL lbl_802FF980;
extern u32 lbl_802FF988, lbl_802FF98C;
extern u32 lbl_802FF990, lbl_802FF994;
extern u32 lbl_802FF998, lbl_802FF99C;
extern u32 lbl_802FF9A0, lbl_802FF9A4;
extern u32 lbl_802FF9A8, lbl_802FF9AC;
extern "C" s64 OSGetTime(void);
extern "C" void fn_801CF138(void*, void*);
extern "C" void fn_801CF1B4(void*, void*);
extern "C" BOOL fn_801CEE7C(void);
extern "C" BOOL fn_801CEF64(void);
extern "C" void fn_801CEF74(u8 param_1);
extern "C" u32 fn_801CEF90(void);
extern "C" void fn_801CEFA0(u32 param_1);
extern "C" u32 fn_801CEFBC(void);
extern "C" void fn_801CF2B8(void);
extern "C" void fn_801CEC9C(void) {
    unsigned long base = 0xCC005000;
    volatile unsigned short* ptr = (volatile unsigned short*)base;
    unsigned short* reg = (unsigned short*)((unsigned long)ptr + 0x36);
    *reg = *reg | 0x8000;
}

extern "C" u32 fn_801CED8C(void) {
    volatile unsigned int* reg = (volatile unsigned int*)0xCC006C00;
    return *reg & 1;
}

extern "C" void fn_801CED9C(u32 rate) {
    int enabled;
    u32 state;
    u32 left;
    u32 right;
    u32 sampleRate;

    if (rate == fn_801CEE7C()) {
        return;
    }
    *(vu32*)0xCC006C00 &= ~0x40;
    if (rate == 0) {
        left = fn_801CEF90();
        right = fn_801CEFBC();
        state = *(vu32*)0xCC006C00 & 1;
        sampleRate = fn_801CEF64();
        fn_801CEF74(0);
        fn_801CEFA0(0);
        enabled = OSDisableInterrupts();
        fn_801CF2B8();
        *(vu32*)0xCC006C00 = (*(vu32*)0xCC006C00 & ~0x20) | 0x20;
        *(vu32*)0xCC006C00 = (*(vu32*)0xCC006C00 & ~2) | (sampleRate << 1);
        *(vu32*)0xCC006C00 = (*(vu32*)0xCC006C00 & ~1) | state;
        *(vu32*)0xCC006C00 |= 0x40;
        OSRestoreInterrupts(enabled);
        fn_801CEF74(left);
        fn_801CEFA0(right);
    }
}

extern "C" BOOL fn_801CEE7C(void) {
    return ((*(vu32*)0xcc006c00 >> 6) & 1) ^ 1;
}

extern "C" BOOL fn_801CEF64(void);
extern "C" void fn_801CEF74(u8 param_1);
extern "C" u32 fn_801CEF90(void);
extern "C" void fn_801CEFA0(u32 param_1);
extern "C" u32 fn_801CEFBC(void);
extern "C" void fn_801CF2B8(void);
extern "C" void fn_801CECB4(s32 a);
extern "C" void fn_801CEE90(u32 arg0)
{
	u8* base = (u8*)0xCC000000;
	u32 temp_r29;
	u32 temp_r28;
	u32 temp_r27;
	u32 temp_r26;
	u32 temp_r30;
	u32 temp_r4;
	if (arg0 != fn_801CEF64()) {
		temp_r29 = *(vu32*)(base + 0x6c00) & 1;
		temp_r28 = fn_801CEF90();
		temp_r27 = fn_801CEFBC();
		fn_801CEFA0(0);
		fn_801CEF74(0);
		temp_r26 = *(vu32*)(base + 0x6c00) & 0x40;
		*(vu32*)(base + 0x6c00) &= 0xFFFFFFBF;
		temp_r30 = OSDisableInterrupts();
		fn_801CF2B8();
		*(vu32*)(base + 0x6c00) |= temp_r26;
		*(vu32*)(base + 0x6c00) = (*(vu32*)(base + 0x6c00) & 0xFFFFFFDF) | 0x20;
		temp_r4 = *(vu32*)(base + 0x6c00) & 0xFFFFFFFD;
		*(vu32*)(base + 0x6c00) = temp_r4 | (arg0 * 2);
		OSRestoreInterrupts(temp_r30);
		fn_801CECB4(temp_r29);
		fn_801CEF74(temp_r28);
		fn_801CEFA0(temp_r27);
	}
}

extern "C" BOOL fn_801CEF64(void) {
    return (*(vu32*)0xcc006c00 >> 1) & 1;
}

extern "C" void fn_801CEF74(u8 param_1) {
    vu32* reg = (vu32*)0xcc006c04;
    *reg = (*reg & 0xffffff00) | param_1;
}

extern "C" u32 fn_801CEF90(void) {
    volatile unsigned int* reg = (volatile unsigned int*)0xCC006C04;
    return *reg & 0xFF;
}

extern "C" void fn_801CEFA0(u32 param_1) {
    u32* reg = (u32*)0xcc006c00;
    reg[1] = (reg[1] & 0xffff00ff) | ((param_1 << 8) & 0xff00);
}

extern "C" u32 fn_801CEFBC(void) {
    return (*(vu32*)0xcc006c04 >> 8) & 0xff;
}

#pragma push
#pragma dont_inline on
#pragma opt_propagation off
extern "C" void fn_801CEFCC(void* stack) {
    u32 zero;
    if (lbl_802FF980 == 1) return;
    OSRegisterVersion(lbl_802FEA08);
    u32 clock = (*(u32*)0x800000F8 / 4) / 125000;
    u32 t0 = clock * 31524 / 8000;
    u32 t1 = clock * 42024 / 8000;
    u32 t2 = clock * 42000 / 8000;
    u32 t3 = clock * 63000 / 8000;
    u32 margin = clock * 3000 / 8000;
    lbl_802FF98C = t0;
    lbl_802FF994 = t1;
    zero = 0;
    lbl_802FF99C = t2;
    lbl_802FF9AC = margin;
    lbl_802FF9A4 = t3;
    u32 control = (__AIRegs[0] & ~0x20) | 0x20;
    lbl_802FF988 = zero;
    lbl_802FF990 = zero;
    lbl_802FF998 = zero;
    lbl_802FF9A0 = zero;
    lbl_802FF9A8 = zero;
    u32 volume = __AIRegs[1];
    __AIRegs[0] = control;
    __AIRegs[1] = volume & ~0xff00;
    __AIRegs[1] &= ~0xff;
    __AIRegs[3] = zero;
    fn_801CEE90(1);
    fn_801CED9C(0);
    lbl_802FF970 = (void*)zero;
    lbl_802FF974 = (void*)zero;
    lbl_802FF978 = stack;
    __OSSetInterruptHandler(5, fn_801CF1B4);
    __OSUnmaskInterrupts(0x04000000);
    __OSSetInterruptHandler(8, fn_801CF138);
    __OSUnmaskInterrupts(0x00800000);
    lbl_802FF980 = 1;
}

#pragma push
#pragma peephole off
#pragma opt_loop_invariants off
extern "C" void fn_801CF2B8(void) {
    s64 rising_32khz = 0;
    s64 rising_48khz = 0;
    s64 diff = 0;
    s64 temp = 0;
    u32 temp0 = 0;
    u32 temp1 = 0;
    u32 done = 0;

    temp = 0;

    while (!done) {
        __AIRegs[0] = (__AIRegs[0] & ~0x20) | 0x20;
        __AIRegs[0] &= ~2;
        __AIRegs[0] = (__AIRegs[0] & ~1) | 1;

        temp0 = __AIRegs[2];
        while (temp0 == __AIRegs[2])
            ;
        rising_32khz = OSGetTime();

        __AIRegs[0] = (__AIRegs[0] & ~2) | 2;
        __AIRegs[0] = (__AIRegs[0] & ~1) | 1;

        temp1 = __AIRegs[2];
        while (temp1 == __AIRegs[2])
            ;
        rising_48khz = OSGetTime();

        diff = rising_48khz - rising_32khz;
        __AIRegs[0] &= ~2;
        __AIRegs[0] &= ~1;

        if (diff < (*(s64*)&lbl_802FF988 - *(s64*)&lbl_802FF9A8)) {
            temp = *(s64*)&lbl_802FF998;
            done = 1;
        } else if (diff >= (*(s64*)&lbl_802FF988 + *(s64*)&lbl_802FF9A8)
                   && diff < (*(s64*)&lbl_802FF990 - *(s64*)&lbl_802FF9A8)) {
            temp = *(s64*)&lbl_802FF9A0;
            done = 1;
        } else {
            done = 0;
        }
    }

    while ((rising_48khz + temp) > OSGetTime())
        ;
}
#pragma pop
extern "C" ARCallback ARRegisterDMACallback(ARCallback callback) {
    ARCallback old = (ARCallback)lbl_802FF9B0;
    BOOL enabled = OSDisableInterrupts();
    lbl_802FF9B0 = (void*)callback;
    OSRestoreInterrupts(enabled);
    return old;
}

extern "C" void ARStartDMA(u32 type, u32 mainmem_addr, u32 aram_addr, u32 length) {
    BOOL enabled = OSDisableInterrupts();
    __DSPRegs[16] = (__DSPRegs[16] & ~0x3FF) | (mainmem_addr >> 16);
    __DSPRegs[17] = (__DSPRegs[17] & ~0xFFE0) | (mainmem_addr & 0xFFFF);
    __DSPRegs[18] = (__DSPRegs[18] & ~0x3FF) | (aram_addr >> 16);
    __DSPRegs[19] = (__DSPRegs[19] & ~0xFFE0) | (aram_addr & 0xFFFF);
    __DSPRegs[20] = (__DSPRegs[20] & ~0x8000) | (type << 15);
    __DSPRegs[20] = (__DSPRegs[20] & ~0x3FF) | (length >> 16);
    __DSPRegs[21] = (__DSPRegs[21] & ~0xFFE0) | (length & 0xFFFF);
    OSRestoreInterrupts(enabled);
}

extern "C" void fn_801CF4E0(s32 a, u32 b, u32 c, u32 d) {
    volatile u16* reg = (volatile u16*)0xCC005000;
    u32 t;
    int state = OSDisableInterrupts();
    reg[16] = (u16)((reg[16] & ~0x3FF) | (b >> 16));
    reg[17] = (u16)((reg[17] & ~0xFFE0) | (b & 0xFFFF));
    reg[18] = (u16)((reg[18] & ~0x3FF) | (c >> 16));
    reg[19] = (u16)((reg[19] & ~0xFFE0) | (c & 0xFFFF));
    t = reg[20];
    t &= 0xFFFF7FFF;
    t |= (a << 15) & 0xFFFF8000;
    reg[20] = (u16)t;
    reg[20] = (u16)((reg[20] & ~0x3FF) | (d >> 16));
    reg[21] = (u16)((reg[21] & ~0xFFE0) | (d & 0xFFFF));
    OSRestoreInterrupts(state);
}

extern "C" void* fn_801CF5D0(int param_1) {
    volatile long long dummy;
    int r30 = param_1;
    int state = OSDisableInterrupts();
    void* r31 = lbl_802FF9C0;
    
    lbl_802FF9C0 = (void*)((u32)lbl_802FF9C0 + r30);
    *(int*)lbl_802FF9C8 = r30;
    
    lbl_802FF9C8 = (void*)((u32)lbl_802FF9C8 + 4);
    lbl_802FF9C4 = (void*)((u32)lbl_802FF9C4 - 1);
    
    OSRestoreInterrupts(state);
    
    return r31;
}

extern "C" void OSRegisterVersion(const char* version);
extern "C" void fn_801CF70C(void* a, void* b);
extern "C" void fn_801CF784(void);
extern int lbl_802FF9CC;
extern void* lbl_802FEA10;
extern "C" int fn_801CF638(void* param_1, void* param_2) {
    if (lbl_802FF9CC == 1) {
        return 0x4000;
    }
    OSRegisterVersion((const char*)lbl_802FEA10);
    int state = OSDisableInterrupts();
    lbl_802FF9B0 = 0;
    __OSSetInterruptHandler(6, fn_801CF70C);
    __OSUnmaskInterrupts(0x2000000);
    lbl_802FF9C4 = param_2;
    lbl_802FF9C0 = (void*)0x4000;
    lbl_802FF9C8 = param_1;
    fn_801CF784();
    lbl_802FF9CC = 1;
    OSRestoreInterrupts(state);
    return (int)lbl_802FF9C0;
}

extern "C" u32 fn_801CF6FC(void) {
    return 0x4000;
}

extern "C" void* fn_801CF704(void) {
    return lbl_802FF9B4;
}

#pragma dont_inline on
extern "C" void fn_801D0F78(void) {
    if ((u32)lbl_802FF9E4 == 0 && (u32)lbl_802FF9D8 != 0) {
        lbl_802FF9E4 = lbl_802FF9D8;
        lbl_802FF9D8 = *(int*)lbl_802FF9D8;
    }

    if ((u32)lbl_802FF9E4 != 0) {
        if (((u32*)lbl_802FF9E4)[6] <= (u32)lbl_802FF9F0) {
            if (((u32*)lbl_802FF9E4)[2] == 0) {
                fn_801CF4E0(((u32*)lbl_802FF9E4)[2], ((u32*)lbl_802FF9E4)[4], ((u32*)lbl_802FF9E4)[5], ((u32*)lbl_802FF9E4)[6]);
            } else {
                fn_801CF4E0(((u32*)lbl_802FF9E4)[2], ((u32*)lbl_802FF9E4)[5], ((u32*)lbl_802FF9E4)[4], ((u32*)lbl_802FF9E4)[6]);
            }
            lbl_802FF9EC = ((u32*)lbl_802FF9E4)[7];
        } else if (((u32*)lbl_802FF9E4)[2] == 0) {
            fn_801CF4E0(((u32*)lbl_802FF9E4)[2], ((u32*)lbl_802FF9E4)[4], ((u32*)lbl_802FF9E4)[5], lbl_802FF9F0);
        } else {
            fn_801CF4E0(((u32*)lbl_802FF9E4)[2], ((u32*)lbl_802FF9E4)[5], ((u32*)lbl_802FF9E4)[4], lbl_802FF9F0);
        }
        ((u32*)lbl_802FF9E4)[6] -= lbl_802FF9F0;
        ((u32*)lbl_802FF9E4)[4] += lbl_802FF9F0;
        ((u32*)lbl_802FF9E4)[5] += lbl_802FF9F0;
    }
}
#pragma dont_inline reset
extern "C" void fn_801D1078(void) {
}

extern const char* lbl_802FEA18;
extern int lbl_802FF9F4;
extern int lbl_802FF9D8;
extern int lbl_802FF9D0;
extern int lbl_802FF9F0;
extern int lbl_802FF9E0;
extern int lbl_802FF9E4;
extern int lbl_802FF9E8;
extern int lbl_802FF9EC;
extern "C" void OSRegisterVersion(const char* id);
extern "C" void fn_801CF49C(void (*fn)(void));
extern "C" void fn_801D107C(void);
extern "C" void fn_801D1148(void) {
    int zero = 0;
    if (lbl_802FF9F4 != 1) {
        OSRegisterVersion(lbl_802FEA18);
        lbl_802FF9D8 = zero;
        lbl_802FF9D0 = zero;
        lbl_802FF9F0 = 0x1000;
        fn_801CF49C(fn_801D107C);
        lbl_802FF9E0 = zero;
        lbl_802FF9E4 = zero;
        lbl_802FF9E8 = zero;
        lbl_802FF9EC = zero;
        lbl_802FF9F4 = 1;
    }
}

extern "C" u32 DSPCheckMailToDSP(void) {
    return (*(vu16*)0xcc005000 >> 15) & 1;
}

extern "C" u32 DSPCheckMailFromDSP(void) {
    return (*(vu16*)0xcc005004 >> 15) & 1;
}

extern "C" u32 DSPReadMailFromDSP(void) {
    vu16 (*regs)[32] = (vu16 (*)[32])0xcc005000;
    return ((*regs)[2] << 16) | (*regs)[3];
}

extern void* lbl_802FFA0C;
extern void* lbl_802FFA14;
extern "C" void __DSP_insert_task(void*);
extern "C" void __DSP_boot_task(void*);
extern void* __DSP_first_task;
extern "C" void DSPSendMailToDSP(u32 mail) {
    vu16* regs = (vu16*)0xcc005000;
    u32 high = mail / 65536U;
    regs[0] = high;
    regs[1] = mail;
}

extern "C" void DSPInit(void) {
    const char* strings = (const char*)lbl_8029DAA8;
    __DSP_debug_printf(strings + 0x48, strings + 0x68, strings + 0x74);
    if (lbl_802FF9F8 == 1) return;
    OSRegisterVersion((const char*)lbl_802FEA20);
    int state = OSDisableInterrupts();
    __OSSetInterruptHandler(7, fn_801D14E4);
    __OSUnmaskInterrupts(0x1000000);
    u32 control = __DSPRegs[DSP_CONTROL_STATUS];
    control &= ~0xA8;
    __DSPRegs[DSP_CONTROL_STATUS] = control | 0x800;
    __DSPRegs[DSP_CONTROL_STATUS] &= 0xff53;
    lbl_802FFA10 = lbl_802FFA0C = lbl_802FFA14 = lbl_802FFA08 = 0;
    lbl_802FF9F8 = 1;
    OSRestoreInterrupts(state);
}

extern "C" void* DSPAddTask(void* task) {
    int enabled = OSDisableInterrupts();
    __DSP_insert_task(task);
    ((vu32*)task)[0] = 0;
    ((vu32*)task)[2] = 1;
    OSRestoreInterrupts(enabled);
    if (task == __DSP_first_task) {
        __DSP_boot_task(task);
    }
    return task;
}

extern "C" void fn_801D1AA8(void* p);
extern "C" void fn_801D1C34(void* p);
extern void* lbl_802FFA10;
extern "C" void* fn_801D1424(void* param_1) {
    BOOL enabled;
    enabled = OSDisableInterrupts();
    fn_801D1C34(param_1);
    *(u32*)param_1 = 0;
    *(u32*)((u8*)param_1 + 8) = 1;
    OSRestoreInterrupts(enabled);
    if (param_1 == lbl_802FFA10) {
        fn_801D1AA8(param_1);
    }
    return param_1;
}

extern "C" void __DSP_debug_printf(const char* fmt, ...) {
}

extern "C" void fn_801D1C34(void* p) {
    u8* node = (u8*)p;
    if (lbl_802FFA10 == 0) {
        lbl_802FFA14 = p;
        lbl_802FFA0C = p;
        lbl_802FFA10 = p;
        *(void**)(node + 0x3c) = 0;
        *(void**)(node + 0x38) = 0;
        return;
    }
    u8* cur = (u8*)lbl_802FFA10;
    while (cur != 0) {
        if (*(u32*)(node + 4) < *(u32*)(cur + 4)) {
            *(void**)(node + 0x3c) = *(void**)(cur + 0x3c);
            *(void**)(cur + 0x3c) = p;
            *(void**)(node + 0x38) = cur;
            if (*(void**)(node + 0x3c) == 0) {
                lbl_802FFA10 = p;
            } else {
                *(void**)(*(u8**)(node + 0x3c) + 0x38) = p;
            }
            break;
        }
        cur = *(u8**)(cur + 0x38);
    }
    if (cur != 0) {
        return;
    }
    *(void**)((u8*)lbl_802FFA0C + 0x38) = p;
    *(void**)(node + 0x38) = 0;
    *(void**)(node + 0x3c) = lbl_802FFA0C;
    lbl_802FFA0C = p;
}

extern "C" void fn_801D1CD4(void* p) {
    u8* node = (u8*)p;
    *(void**)(node + 8) = 0;
    *(s32*)node = 3;
    if (lbl_802FFA10 == p) {
        if (*(void**)(node + 0x38) != 0) {
            lbl_802FFA10 = *(void**)(node + 0x38);
            *(void**)(*(u8**)(node + 0x38) + 0x3c) = 0;
            return;
        }
        lbl_802FFA14 = 0;
        lbl_802FFA0C = 0;
        lbl_802FFA10 = 0;
        return;
    }
    if (lbl_802FFA0C == p) {
        lbl_802FFA0C = *(void**)(node + 0x3c);
        *(void**)(*(u8**)(node + 0x3c) + 0x38) = 0;
        lbl_802FFA14 = lbl_802FFA10;
        return;
    }
    lbl_802FFA14 = *(void**)(node + 0x38);
    *(void**)(*(u8**)(node + 0x3c) + 0x38) = *(void**)(node + 0x38);
    *(void**)(*(u8**)(node + 0x38) + 0x3c) = *(void**)(node + 0x3c);
}

extern "C" void fn_801D1D68(void) {
}

extern "C" void fn_801C13D0(int);
extern "C" void fn_801D1D6C(s32 chan) {
    extern u8 lbl_802F7D60[];
    u8* p = lbl_802F7D60 + chan * 0x110;
    fn_801C13D0((int)(p + 0x8c));
}

extern "C" void* EXISetExiCallback(s32 chan, void* callback);
extern "C" void fn_801BB7E0(void* p);
extern "C" void fn_801D1DA0(s32 chan) {
    void (*cb)(s32, s32);
    u8* p = lbl_802F7D60 + chan * 0x110;
    if (*(s32*)p != 0) {
        *(s32*)p = 0;
        EXISetExiCallback(chan, NULL);
        fn_801BB7E0(p + 0xe0);
        if ((cb = *(void (**)(s32, s32))(p + 0xcc)) != NULL) {
            *(void**)(p + 0xcc) = NULL;
            cb(chan, -3);
        }
        if (*(s32*)(p + 4) != -1) {
            *(s32*)(p + 4) = -3;
        }
        if ((cb = *(void (**)(s32, s32))(p + 0xc4)) != NULL && *(s32*)(p + 0x24) >= 7) {
            *(void**)(p + 0xc4) = NULL;
            cb(chan, -3);
        }
    }
}

extern "C" void fn_801D1F90(s32 chan) {
    extern u8 lbl_802F7D60[];
    u8* p = lbl_802F7D60 + chan * 0x110;
    BOOL failed = !EXIDeselect(chan);
    BOOL ok = FALSE;
    void (*cb)(s32, s32);
    EXIUnlock(chan);
    cb = *(void (**)(s32, s32))(p + 0xc8);
    if (cb != nullptr) {
        *(void**)(p + 0xc8) = nullptr;
        if (!failed && EXIProbe(chan)) {
            ok = TRUE;
        }
        if (ok) {
            cb(chan, 0);
        } else {
            cb(chan, -3);
        }
    }
}

extern "C" void fn_801D2038(s32 chan) {
    extern u8 lbl_802F7D60[];
    u32 padding[2];
    u8* p = lbl_802F7D60 + chan * 0x110;
    void* cb = *(void**)(p + 0xdc);
    if (cb != nullptr) {
        *(void**)(p + 0xdc) = nullptr;
        if (EXIProbe(chan)) {
            ((void (*)(s32, s32))cb)(chan, 1);
        } else {
            ((void (*)(s32, s32))cb)(chan, -3);
        }
    }
}

extern "C" s32 fn_801D217C(s32 chan, void* buf) {
    u32 cmd;
    u32 err;

    if (EXISelect(chan, 0, 4) == 0) {
        return -3;
    }
    cmd = 0x83000000;
    err = (EXIImm(chan, &cmd, 2, 1, 0) == 0);
    err |= (EXISync(chan) == 0);
    err |= (EXIImm(chan, buf, 1, 0, 0) == 0);
    err |= (EXISync(chan) == 0);
    err |= (EXIDeselect(chan) == 0);
    if (err != 0) {
        return -3;
    }
    return 0;
}

extern "C" s32 fn_801D26F8(s32 chan, s32 a, s32 b);
extern "C" BOOL EXIImmEx(s32 chan, void* buf, s32 len, u32 type);
extern "C" s32 fn_801D2AFC(s32 chan, s32 arg, void* cb) {
    volatile u32 pad[2];
    u8* card;
    s32 result;

    card = lbl_802F7D60 + chan * 0x110;
    card[0x94] = 0xF1;
    card[0x95] = ((u32)arg >> 17) & 0x7F;
    card[0x96] = ((u32)arg >> 9) & 0xFF;
    *(s32*)(card + 0xa0) = 3;
    *(s32*)(card + 0xa4) = -1;
    *(s32*)(card + 0xa8) = 3;
    result = fn_801D26F8(chan, 0, 3);
    if (result == -1) {
        result = 0;
    } else if (result >= 0) {
        if (EXIImmEx(chan, card + 0x94, *(s32*)(card + 0xa0), 1) == 0) {
            *(s32*)(card + 0xcc) = 0;
            result = -3;
        } else {
            result = 0;
        }
        EXIDeselect(chan);
        EXIUnlock(chan);
    }
    return result;
}

extern "C" u16 fn_801BD4E0(void);
extern "C" void OSRegisterVersion(const char*);
extern "C" void OSInitAlarm(void);
extern "C" void OSInitThreadQueue(void*);
extern "C" void OSCreateAlarm(void*);
extern "C" void fn_801D2C90(u32);
extern "C" void OSRegisterResetFunction(void*);
extern const char* lbl_802FEA28;
extern u8 lbl_8029DCB0[];
extern "C" void fn_801D2BDC(void)
{
    extern u8 lbl_802F7D60[];
    extern u16 lbl_802FFA18;
    u8* p = lbl_802F7D60;
    int i;

    if (*(u32*)(p + 0x10c) != 0 && *(u32*)(p + 0x21c) != 0) {
        return;
    }
    lbl_802FFA18 = fn_801BD4E0();
    OSRegisterVersion(lbl_802FEA28);
    DSPInit();
    OSInitAlarm();
    for (i = 0; i < 2; i++) {
        *(s32*)(p + 4) = -3;
        OSInitThreadQueue(p + 0x8c);
        OSCreateAlarm(p + 0xe0);
        p += 0x110;
    }
    fn_801D2C90(0x80000000);
    OSRegisterResetFunction(lbl_8029DCB0);
}

extern u16 lbl_802FFA18;
extern "C" u16 fn_801D2C88(void) {
    return lbl_802FFA18;
}

extern "C" void fn_801D2C90(u32 a)
{
    u8* base = lbl_802F7D60;
    void* p = (void*)a;
    *(void**)(base + 0x10c) = p ? p : (void*)(base + 0x220);
    *(void**)(base + 0x21c) = p ? p : (void*)(base + 0x220);
}

extern "C" s32 fn_801D2CC8(s32 chan, u8** pcard)
{
    extern u8 lbl_802F7D60[];
    u8* card = lbl_802F7D60 + chan * 0x110;
    BOOL enabled;
    s32 result;

    if (chan < 0 || chan >= 2 || *(u32*)(card + 0x10c) == 0) {
        return -128;
    }
    enabled = OSDisableInterrupts();
    if (*(s32*)(card + 0) == 0) {
        result = -3;
    } else if (*(s32*)(card + 4) == -1) {
        result = -1;
    } else {
        *(s32*)(card + 4) = -1;
        *(u32*)(card + 0xd0) = 0;
        *pcard = card;
        result = 0;
    }
    OSRestoreInterrupts(enabled);
    return result;
}

extern "C" s32 fn_801D2D80(u8* card, s32 result)
{
    BOOL enabled = OSDisableInterrupts();
    if (*(s32*)(card + 0) != 0) {
        *(s32*)(card + 4) = result;
    } else if (*(s32*)(card + 4) == -1) {
        *(s32*)(card + 4) = result;
    }
    OSRestoreInterrupts(enabled);
    return result;
}

extern "C" s32 fn_801D32CC(void) {
    u32 shift = 1;
    u32 count = 0;
    u32 tick;
    s32 result;

    lbl_802FEA30 = OSGetTick();
    *(volatile u32*)&lbl_802FEA30 = *(volatile u32*)&lbl_802FEA30 * 0x41c64e6d + 0x3039;
    result = ((*(volatile u32*)&lbl_802FEA30 >> 16) & 0x1f) + 1;
    while (result < 4 && count < 10) {
        tick = OSGetTick() << shift;
        shift++;
        if (shift > 0x10) {
            shift = 1;
        }
        lbl_802FEA30 = tick;
        count++;
        *(volatile u32*)&lbl_802FEA30 = *(volatile u32*)&lbl_802FEA30 * 0x41c64e6d + 0x3039;
        result = ((*(volatile u32*)&lbl_802FEA30 >> 16) & 0x1f) + 1;
    }
    if (result < 4) {
        result = 4;
    }
    return result;
}

#pragma dont_inline on
extern "C" void fn_801D427C(s32 chan, s32 arg) {
    u8* card;
    s32 r;
    s32 n;
    void (*cb)(s32, s32);
    r = arg;
    card = lbl_802F7D60 + chan * 0x110;
    if (r >= 0) {
        *(s32*)(card + 0xb8) += 0x200;
        *(s32*)(card + 0xb0) += 0x200;
        *(s32*)(card + 0xb4) += 0x200;
        n = *(s32*)(card + 0xac) - 1;
        *(s32*)(card + 0xac) = n;
        if (n > 0) {
            r = fn_801D28AC(chan, (void*)fn_801D427C);
            if (r >= 0) {
                return;
            }
        }
    }
    if ((u32)*(s32*)(card + 0xd0) == 0) {
        fn_801D2D80(card, r);
    }
    cb = (void (*)(s32, s32))*(void**)(card + 0xd4);
    if ((u32)cb != 0) {
        *(s32*)(card + 0xd4) = 0;
        cb(chan, r);
    }
}
#pragma dont_inline reset

extern "C" s32 fn_801D28AC(s32 chan, void* cb);
extern "C" s32 fn_801D29E0(s32 chan, void* cb);
extern "C" void fn_801D427C(s32 chan, s32 arg);
extern "C" void fn_801D43BC(void);
extern "C" s32 fn_801D4358(s32 chan, u32 a, u32 b, u32 c, u32 d)
{
	u8* card = lbl_802F7D60 + chan * 0x110;
	if (*(s32*)card == 0) {
		return -3;
	}
	*(u32*)(card + 0xd4) = d;
	*(u32*)(card + 0xac) = b >> 9;
	*(u32*)(card + 0xb0) = a;
	*(u32*)(card + 0xb4) = c;
	return fn_801D28AC(chan, (void*)fn_801D427C);
}

extern "C" s32 fn_801D4498(s32 chan, u32 a, u32 b, u32 c, u32 d)
{
	u8* card = lbl_802F7D60 + chan * 0x110;
	if (*(s32*)card == 0) {
		return -3;
	}
	*(u32*)(card + 0xd4) = d;
	*(u32*)(card + 0xac) = b >> 7;
	*(u32*)(card + 0xb0) = a;
	*(u32*)(card + 0xb4) = c;
	return fn_801D29E0(chan, (void*)fn_801D43BC);
}

extern "C" u32 fn_801D44FC(u8* param_1) {
    return *(u32*)(param_1 + 0x88);
}

#pragma dont_inline on
extern "C" void fn_801D4504(s32 chan, s32 result) {
    u32 dummy[2];
    u8* card = lbl_802F7D60 + chan * 0x110;
    void (*cb)(s32, s32);
    if (result >= 0) {
        u8* base = *(u8**)(card + 0x80);
        u8* next = base + 0x8000;
        if ((u32)*(u8**)(card + 0x88) == (u32)(base + 0x6000)) {
            *(u8**)(card + 0x88) = next;
            memcpy(next, base + 0x6000, 0x2000);
        } else {
            *(u8**)(card + 0x88) = base + 0x6000;
            memcpy(base + 0x6000, next, 0x2000);
        }
    }
    if ((u32)*(s32*)(card + 0xd0) == 0) {
        fn_801D2D80(card, result);
    }
    cb = (void (*)(s32, s32))*(u32*)(card + 0xd8);
    if ((u32)cb != 0) {
        *(s32*)(card + 0xd8) = 0;
        cb(chan, result);
    }
}
#pragma dont_inline reset
extern "C" void fn_801D4504(s32 chan, s32 result);
extern "C" s32 fn_801D28AC(s32 chan, void* cb);
#pragma dont_inline on
extern "C" void fn_801D45D8(s32 chan, s32 arg) {
    u32 dummy[2];  // force stack frame to 0x28
    s32 r = arg;
    u8* p = lbl_802F7D60 + chan * 0x110;
    void (*cb)(s32, s32);
    if (r >= 0) {
        r = fn_801D4498(chan, *(s32*)(p + 0xc) * ((u32)(*(s32*)(p + 0x88) - *(s32*)(p + 0x80)) >> 13), 0x2000, *(s32*)(p + 0x88), (u32)fn_801D4504);
        if (r < 0) {
            if (*(u32*)(p + 0xd0) == 0) {
                fn_801D2D80(p, r);
            }
            cb = (void (*)(s32, s32))*(void**)(p + 0xd8);
            if (cb != NULL) {
                *(void**)(p + 0xd8) = NULL;
                cb(chan, r);
            }
        }
    }
}
#pragma dont_inline reset
extern u8 lbl_802F7D60[];
extern "C" void fn_801D4AC8(void*, s32, void*, void*);
extern "C" void fn_801BC250(void*, s32);
extern "C" s32 fn_801D2AFC(s32, s32, void*);
extern "C" void fn_801D493C(s32 chan, s32 result);
extern "C" void fn_801D45D8(s32 chan, s32 arg);
extern "C" void fn_801D47B8(s32 chan, u8* buf, u32 val) {
    u8* p;
    p = lbl_802F7D60 + chan * 0x110;
    (*(u16*)(buf + 4))++;
    fn_801D4AC8(buf + 4, 0x1ffc, buf, buf + 2);
    fn_801BC250(buf, 0x2000);
    *(u32*)(p + 0xd8) = val;
    fn_801D2AFC(chan, *(s32*)(p + 0xc) * ((u32)(buf - *(u8**)(p + 0x80)) >> 13), (void*)fn_801D45D8);
}

extern "C" s32 fn_801D4864(int param_1) {
    return *(s32 *)(param_1 + 0x84);
}

#pragma dont_inline on
extern "C" void fn_801D486C(s32 chan, s32 result) {
    u8* card = lbl_802F7D60 + chan * 0x110;
    if (result >= 0) {
        u8* base = *(u8**)(card + 0x80);
        u8* next = base + 0x4000;
        if ((u32)*(u8**)(card + 0x84) == (u32)(base + 0x2000)) {
            *(u8**)(card + 0x84) = next;
            memcpy(next, base + 0x2000, 0x2000);
        } else {
            *(u8**)(card + 0x84) = base + 0x2000;
            memcpy(base + 0x2000, next, 0x2000);
        }
    }
    if ((u32)*(s32*)(card + 0xd0) == 0) {
        fn_801D2D80(card, result);
    }
    {
        void (*cb)(s32, s32) = *(void (**)(s32, s32))(card + 0xd8);
        if ((u32)cb != 0) {
            *(s32*)(card + 0xd8) = 0;
            cb(chan, result);
        }
    }
}
#pragma dont_inline reset
extern "C" void fn_801D486C(s32 chan, s32 result);
#pragma dont_inline on
extern "C" void fn_801D493C(s32 chan, s32 result) {
    u8* card = lbl_802F7D60 + chan * 0x110;
    void* callback;

    if (result >= 0) {
        result = fn_801D4498(chan, *(s32*)(card + 0xc) * ((u32)(*(s32*)(card + 0x84) - *(s32*)(card + 0x80)) >> 13), 0x2000, *(s32*)(card + 0x84), (u32)fn_801D486C);
        if (result >= 0) {
            return;
        }
    }
    if (*(s32*)(card + 0xd0) == 0) {
        fn_801D2D80(card, result);
    }
    callback = *(void**)(card + 0xd8);
    if (callback != NULL) {
        *(s32*)(card + 0xd8) = 0;
        ((void (*)(s32, s32))callback)(chan, result);
    }
}
#pragma dont_inline reset
extern "C" s32 fn_801D4A04(s32 chan, u32 val) {
    u8* buf;
    u8* p;
    u8* chk;
    p = lbl_802F7D60 + chan * 0x110;
    if (*(s32*)p == 0) {
        return -3;
    }
    buf = *(u8**)(p + 0x84);
    chk = buf + 0x1fc0;
    (*(s16*)(chk + 0x3a))++;
    fn_801D4AC8(buf, 0x1ffc, chk + 0x3c, chk + 0x3e);
    fn_801BC250(buf, 0x2000);
    *(u32*)(p + 0xd8) = val;
    return fn_801D2AFC(chan, *(s32*)(p + 0xc) * ((u32)(buf - *(u8**)(p + 0x80)) >> 13), (void*)fn_801D493C);
}

extern "C" s32 fn_801D61F8(void* self);
extern "C" s32 fn_801E3C54(const void*, const void*, u32);
extern "C" u8 lbl_802F7F80[];
extern "C" s32 fn_801D4C78(void* self);
extern "C" s32 fn_801D4EFC(void* self, s32 a);
extern "C" s32 fn_801D513C(void* self, s32 a);
extern "C" s32 fn_801D53C0(void* param_1) {
    s32 iVar1 = fn_801D4C78(param_1);
    if (iVar1 >= 0) {
        s32 iVar2 = fn_801D4EFC(param_1, 0);
        s32 iVar3 = fn_801D513C(param_1, 0);
        iVar1 = iVar2 + iVar3;
        if (iVar1 == 1) {
            iVar1 = -6;
        } else if (iVar1 < 1 && iVar1 >= 0) {
            iVar1 = 0;
        } else {
            iVar1 = -6;
        }
    }
    return iVar1;
}

extern "C" s32 fn_801D544C(void* self, void* out, void* cb);
extern "C" void fn_801D1D6C(s32 chan);
extern "C" void fn_801D59DC(void* param_1) {
    s32 pad;
    void* local;
    if (fn_801D544C(param_1, &local, fn_801D1D6C) >= 0) {
        if (&local != nullptr) {
            fn_801D2F34((s32)param_1);
        }
    }
}

extern u16 lbl_802FEA38;
extern s32 lbl_8029DE20[];
extern "C" s32 fn_801D5A30(u32 arg0) {
    s32 kind;
    s32 val;

    if ((arg0 & 0xFFFF0000) && (((arg0 + 0x80000000) != 4) || (lbl_802FEA38 == 0xFFFF))) {
        return 0;
    }
    if (arg0 & 3) {
        return 0;
    }
    kind = arg0 & 0xFC;
    switch (kind) {
    case 0x20:
    case 0x8:
    case 0x4:
    case 0x10:
    case 0x80:
    case 0x40:
        break;
    default:
        return 0;
    }
    val = *(s32*)((u8*)lbl_8029DE20 + ((arg0 >> 9) & 0x1C));
    if (val == 0) {
        return 0;
    }
    if ((((u32)kind << 17) & 0x1FFE0000) / (u32)val < 8) {
        return 0;
    }
    return 1;
}

extern "C" void fn_801D6398(void* param_1) {
    if (fn_801D61F8(param_1) >= 0) {
        fn_801D2F34((s32)param_1);
    }
}

extern "C" u32 fn_801D6D18(char* self, char* param_2) {
    char* pcVar3 = self + 8;
    s32 lVar4 = 0x20;
    char cVar1;
    char cVar2;
    do {
        lVar4 = lVar4 - 1;
        if (lVar4 < 0) {
            if (*param_2 == '\0') {
                return 1;
            }
            return 0;
        }
        cVar1 = *pcVar3;
        pcVar3 = pcVar3 + 1;
        cVar2 = *param_2;
        param_2 = param_2 + 1;
        if (cVar1 != cVar2) {
            return 0;
        }
    } while (cVar2 != '\0');
    return 1;
}

extern "C" u32 fn_801D6D80(u8* param_1, u8* param_2) {
    u32 uVar2;
    u8* puVar1 = *(u8**)(param_1 + 0x10c);
    s32 iVar3;
    if (*param_2 == 0xff) {
        uVar2 = -4;
    } else if (puVar1 == lbl_802F7F80 ||
               ((iVar3 = fn_801E3C54(param_2, puVar1, 4)) == 0 &&
                (iVar3 = fn_801E3C54(param_2 + 4, puVar1 + 4, 2)) == 0)) {
        uVar2 = 0;
    } else {
        uVar2 = -10;
    }
    return uVar2;
}

extern "C" u32 fn_801D6D80(u8* param_1, u8* param_2);
extern u8 lbl_802FEA3A;
#pragma dont_inline on
extern "C" s32 fn_801D6F48(u8* param_1, u8* param_2) {
    u8* arg = param_2;
    u8* r28 = *(u8**)(param_1 + 0x10c);
    s32 r29 = fn_801D6D80(param_1, arg);
    if (r29 == -10) {
        u8* lbl = lbl_802F7F80;
        u8 r30 = arg[0x34] & lbl_802FEA3A;
        if (r30 & 0x20) {
            if (fn_801E3C54(arg, lbl, 4) == 0 && fn_801E3C54(arg + 4, lbl + 4, 2) == 0) {
                r29 = 0;
            }
        } else if (r30 & 0x40) {
            if (fn_801E3C54(arg, lbl, 4) == 0 && fn_801E3C54(arg + 4, r28 + 4, 2) == 0) {
                r29 = 0;
            }
        }
    }
    if (r29 == -10 && (arg[0x34] & 4)) {
        return 0;
    }
    return r29;
}
#pragma dont_inline reset
extern "C" s32 fn_801D782C(void* a);
extern "C" void fn_801D2F34(s32 a);
extern "C" s32 fn_801D72DC(void* a);
extern "C" s32 fn_801D2CC8(s32 chan, u8** pcard);
extern "C" s32 fn_801D2D80(u8* card, s32 result);
extern "C" void fn_801D7970(s32* param_1, s32 param_2, s32 param_3, s32 param_4) {
    s32 fn_801D782C(s32* a, s32 b, s32 c, s32 d, void (*e)(s32));
    s32 result;
    result = fn_801D782C(param_1, param_2, param_3, param_4, fn_801D1D6C);
    if (result >= 0) {
        fn_801D2F34(*param_1);
    }
}

#pragma dont_inline on
extern "C" s32 fn_801D81FC(s32 chan, u32* out) {
    u8* card;
    Pair81FC* p;
    u32 lo;
    u32 hi;
    s32 result;

    if (chan < 0 || chan >= 2) {
        return -128;
    }
    result = fn_801D2CC8(chan, &card);
    if (result < 0) {
        return result;
    }
    p = *(Pair81FC**)(card + 0x80);
    lo = 0 ^ p[0].a ^ p[1].a ^ p[2].a ^ p[3].a;
    hi = 0 ^ p[0].b ^ p[1].b ^ p[2].b ^ p[3].b;
    out[0] = lo;
    out[1] = hi;
    return fn_801D2D80(card, 0);
}

extern "C" u32 GXGetTexObjFmt(u8* p);
extern "C" uint GXGetTexObjMipMap(int param_1);
#pragma peephole off
extern "C" u8* fn_801D82C0(s32 arg0, s32 arg1) {
    s32 temp_r31 = GXGetTexObjFmt((u8*)arg0);
    uint temp_r3 = GXGetTexObjMipMap(arg0);
    s32 temp_r4 = arg1 - (arg1 / 8) * 8;
    if (temp_r31 == 7) {
        goto block_10;
    }
    if (temp_r31 > 7) {
        if (temp_r31 < 0xB) {
            goto ret_208;
        }
        goto block_10;
    }
    if (temp_r31 < 6) {
        goto block_10;
    }
    if ((u8)temp_r3 != 0) {
        return __GXData + (temp_r4 << 4) + 0x308;
    }
    return __GXData + (temp_r4 << 4) + 0x288;
ret_208:
    return __GXData + (temp_r4 << 4) + 0x208;
block_10:
    if ((u8)temp_r3 != 0) {
        return __GXData + (temp_r4 << 4) + 0x288;
    }
    return __GXData + (temp_r4 << 4) + 0x208;
}
#pragma peephole reset
extern "C" void fn_801D9850(void* base, u32 hi, u32 lo);
extern "C" void fn_801D97E0(s32* fifo, s32 readPtr, s32 writePtr);
extern "C" void fn_801C0EEC(void*);
extern "C" void fn_801C1174(void*);
extern "C" void fn_801D9640(s16 interrupt, void* context)
{
    extern void* lbl_802FFA50;
    extern int lbl_802FFA58;
    extern u32 lbl_802FFA60;
    extern void (*lbl_802FFA5C)(void);
    u64 tmp[0x59];
    *(u32*)(__GXData + 12) = *__cpReg;
    if (((((u32*)__GXData)[2] >> 3) & 1) && ((*(u32*)(__GXData + 12) >> 1) & 1)) {
        fn_801C0EEC(lbl_802FFA50);
        lbl_802FFA58 = 0;
        fn_801D9D84(1, 1);
        fn_801D9D54(1, 0);
    }
    if (((((u32*)__GXData)[2] >> 2) & 1) && ((*(u32*)(__GXData + 12) >> 0) & 1)) {
        lbl_802FFA60++;
        fn_801D9D54(0, 1);
        fn_801D9D84(1, 0);
        lbl_802FFA58 = 1;
        fn_801C1174(lbl_802FFA50);
    }
    if (((((u32*)__GXData)[2] >> 5) & 1) && ((*(u32*)(__GXData + 12) >> 4) & 1)) {
        u32* gx = (u32*)__GXData;
        gx[2] = __rlwimi(((u32*)__GXData)[2], 0, 5, 26, 26);
        __cpReg[1] = gx[2];
        if (lbl_802FFA5C) {
            OSClearContext(tmp);
            OSSetCurrentContext(tmp);
            lbl_802FFA5C();
            OSClearContext(tmp);
            OSSetCurrentContext(context);
        }
    }
}

extern "C" void GXInitFifoBase(GXFifoObj* obj, void* base, u32 size) {
    s32* fifo = (s32*)obj;
    fifo[0] = (s32)base;
    fifo[1] = (s32)base + size - 4;
    fifo[2] = size;
    fifo[7] = 0;
    fn_801D9850(fifo, size - 0x4000, (size >> 1) & ~0x1F);
    fn_801D97E0(fifo, (s32)base, (s32)base);
}

extern "C" void fn_801D97E0(s32* fifo, s32 readPtr, s32 writePtr) {
    BOOL enabled = OSDisableInterrupts();
    fifo[5] = readPtr;
    fifo[6] = writePtr;
    fifo[7] = writePtr - readPtr;
    if (fifo[7] < 0) {
        fifo[7] += fifo[2];
    }
    OSRestoreInterrupts(enabled);
}

extern "C" void fn_801D9850(void* base, u32 hi, u32 lo) {
    *(u32*)((u8*)base + 0xc) = hi;
    *(u32*)((u8*)base + 0x10) = lo;
}

extern "C" void GXSetCPUFifo(GXFifoObj* obj) {
    u32* fifo = (u32*)obj;
    int enabled = OSDisableInterrupts();
    lbl_802FFA48 = fifo;
    if (fifo == lbl_802FFA4C) {
        u32 reg;
        ((volatile u32*)__piReg)[3] = fifo[0] & 0x3FFFFFFF;
        ((volatile u32*)__piReg)[4] = fifo[1] & 0x3FFFFFFF;
        reg = 0;
        reg = __rlwimi(reg, fifo[6], 0, 6, 26);
        reg = __rlwimi(reg, 0, 26, 5, 5);
        ((volatile u32*)__piReg)[5] = reg;
        lbl_802FFA54 = 1;
        fn_801D9D84(1, 1);
        fn_801D9D54(1, 0);
        fn_801D9D20(1);
    } else {
        u32 reg;
        if (lbl_802FFA54 != 0) {
            fn_801D9D20(0);
            lbl_802FFA54 = 0;
        }
        fn_801D9D54(0, 0);
        ((volatile u32*)__piReg)[3] = fifo[0] & 0x3FFFFFFF;
        ((volatile u32*)__piReg)[4] = fifo[1] & 0x3FFFFFFF;
        reg = 0;
        reg = __rlwimi(reg, fifo[6], 0, 6, 26);
        reg = __rlwimi(reg, 0, 26, 5, 5);
        ((volatile u32*)__piReg)[5] = reg;
    }
    PPCSync();
    OSRestoreInterrupts(enabled);
}

extern "C" void fn_801D9CFC(void);
extern "C" void fn_801D9CD8(void);
extern "C" void GXSetGPFifo(GXFifoObj* obj) {
    u32* fifo = (u32*)obj;
    int enabled = OSDisableInterrupts();
    fn_801D9CFC();
    fn_801D9D54(0, 0);
    lbl_802FFA4C = fifo;
    __cpReg[16] = fifo[0];
    __cpReg[18] = fifo[1];
    __cpReg[24] = fifo[7];
    __cpReg[26] = fifo[6];
    __cpReg[28] = fifo[5];
    __cpReg[20] = fifo[3];
    __cpReg[22] = fifo[4];
    __cpReg[17] = (fifo[0] & 0x3FFFFFFF) >> 16;
    __cpReg[19] = (fifo[1] & 0x3FFFFFFF) >> 16;
    __cpReg[25] = (s32)fifo[7] >> 16;
    __cpReg[27] = (fifo[6] & 0x3FFFFFFF) >> 16;
    __cpReg[29] = (fifo[5] & 0x3FFFFFFF) >> 16;
    __cpReg[21] = fifo[3] >> 16;
    __cpReg[23] = fifo[4] >> 16;
    PPCSync();
    if (lbl_802FFA48 == lbl_802FFA4C) {
        lbl_802FFA54 = 1;
        fn_801D9D54(1, 0);
        fn_801D9D20(1);
    } else {
        lbl_802FFA54 = 0;
        fn_801D9D54(0, 0);
        fn_801D9D20(0);
    }
    fn_801D9D84(1, 1);
    fn_801D9CD8();
    OSRestoreInterrupts(enabled);
}
extern "C" void fn_801D9B30(void* arg0) {
    s32* out = (s32*)arg0;
    int state = OSDisableInterrupts();
    out[0] = (s32)(((u32*)__piReg)[3] + 0x80000000);
    out[1] = (s32)(((u32*)__piReg)[4] + 0x80000000);
    out[6] = (s32)((((u32*)__piReg)[5] & 0xFBFFFFFF) + 0x80000000);
    if (lbl_802FFA54 != 0) {
        out[5] = (s32)((((u32)__cpReg[0x1d] << 16) | __cpReg[0x1c]) + 0x80000000);
        out[7] = (s32)(((u32)__cpReg[0x19] << 16) | __cpReg[0x18]);
    } else {
        out[7] = out[6] - out[5];
        if (out[7] < 0) {
            out[7] += out[2];
        }
    }
    OSRestoreInterrupts(state);
}

extern "C" void fn_801D9BF8(u8* a, u8* b, u8* c, u8* d, u8* e)
{
	u8* gx = __GXData;
	*(u32*)(gx + 0xc) = *(u16*)__cpReg;
	*a = *(u32*)(gx + 0xc) & 1;
	*b = (*(u32*)(gx + 0xc) >> 1) & 1;
	*c = (*(u32*)(gx + 0xc) >> 2) & 1;
	*d = (*(u32*)(gx + 0xc) >> 3) & 1;
	*e = (*(u32*)(gx + 0xc) >> 4) & 1;
}

extern GXBreakPtCallback lbl_802FFA5C;
extern "C" GXBreakPtCallback GXSetBreakPtCallback(GXBreakPtCallback callback)
{
    GXBreakPtCallback* slot = &lbl_802FFA5C;
    GXBreakPtCallback old = *slot;
    BOOL state = OSDisableInterrupts();
    *slot = callback;
    OSRestoreInterrupts(state);
    return old;
}

extern "C" void __GXFifoInit(void) {
    extern void fn_801D9640(void);
    extern void* fn_801C027C(void);
    extern void __OSSetInterruptHandler(int, void (*)(void));
    extern void __OSUnmaskInterrupts(unsigned int);
    extern void* lbl_802FFA50;
    extern void* lbl_802FFA58;
    extern void* lbl_802FFA48;
    __OSSetInterruptHandler(0x11, fn_801D9640);
    __OSUnmaskInterrupts(0x4000);
    lbl_802FFA50 = fn_801C027C();
    lbl_802FFA58 = 0;
    lbl_802FFA48 = 0;
    lbl_802FFA4C = 0;
}

extern "C" void fn_801D9CD8(void)
{
	u8* gx = __GXData;
	*(u32*)(gx + 0x8) = __rlwimi(*(u32*)(gx + 0x8), 1, 0, 31, 31);
	__cpReg[1] = *(u32*)(gx + 0x8);
}

extern "C" void fn_801D9CFC(void)
{
	u8* gx = __GXData;
	*(u32*)(gx + 0x8) = __rlwimi(*(u32*)(gx + 0x8), 0, 0, 31, 31);
	__cpReg[1] = *(u32*)(gx + 0x8);
}

extern "C" void fn_801D9D20(u8 enable)
{
	u8 v;
	u8* gx;
	if (enable) {
		v = 1;
	} else {
		v = 0;
	}
	gx = __GXData;
	*(u32*)(gx + 0x8) = __rlwimi(*(u32*)(gx + 0x8), v, 4, 27, 27);
	__cpReg[1] = *(u32*)(gx + 0x8);
}

extern "C" void fn_801D9D54(u32 a, u8 b)
{
	u8* gx = __GXData;
	*(u32*)(gx + 0x8) = __rlwimi(*(u32*)(gx + 0x8), a, 2, 29, 29);
	*(u32*)(gx + 0x8) = __rlwimi(*(u32*)(gx + 0x8), b, 3, 28, 28);
	__cpReg[1] = *(u32*)(gx + 0x8);
}

extern void* lbl_802FFA50;
extern void* lbl_802FFA48;
extern "C" void* fn_801C027C(void);
extern u8* __GXData;
extern volatile u16* __cpReg;
extern "C" void fn_801D9D84(u32 a, u8 b)
{
	u8* gx = __GXData;
	*(u32*)(gx + 0x10) = __rlwimi(*(u32*)(gx + 0x10), a, 0, 31, 31);
	*(u32*)(gx + 0x10) = __rlwimi(*(u32*)(gx + 0x10), b, 1, 30, 30);
	__cpReg[2] = *(u32*)(gx + 0x10);
}

extern "C" void* fn_801D9EB4(void)
{
	int enabled = OSDisableInterrupts();
	void* old = lbl_802FFA50;
	lbl_802FFA50 = fn_801C027C();
	OSRestoreInterrupts(enabled);
	return old;
}

extern "C" void* fn_801D9F00(void)
{
	return lbl_802FFA50;
}

extern "C" void* fn_801D9F08(void)
{
	return lbl_802FFA48;
}

extern "C" void* fn_801D9F10(void)
{
	return lbl_802FFA4C;
}

extern "C" void fn_801D9F18(int attr, int type) {
    switch (attr) {
    case 0: GX_SET_REG(*(u32*)(__GXData + 0x14), type, 31, 31); break;
    case 1: GX_SET_REG(*(u32*)(__GXData + 0x14), type, 30, 30); break;
    case 2: GX_SET_REG(*(u32*)(__GXData + 0x14), type, 29, 29); break;
    case 3: GX_SET_REG(*(u32*)(__GXData + 0x14), type, 28, 28); break;
    case 4: GX_SET_REG(*(u32*)(__GXData + 0x14), type, 27, 27); break;
    case 5: GX_SET_REG(*(u32*)(__GXData + 0x14), type, 26, 26); break;
    case 6: GX_SET_REG(*(u32*)(__GXData + 0x14), type, 25, 25); break;
    case 7: GX_SET_REG(*(u32*)(__GXData + 0x14), type, 24, 24); break;
    case 8: GX_SET_REG(*(u32*)(__GXData + 0x14), type, 23, 23); break;
    case 9: GX_SET_REG(*(u32*)(__GXData + 0x14), type, 21, 22); break;
    case 10:
        if (type) {
            u8* gx = __GXData;
            u8 enabled = 1;
            gx[0x4d4] = enabled;
            gx[0x4d5] = 0;
            *(int*)(gx + 0x4d0) = type;
        } else {
            __GXData[0x4d4] = 0;
        }
        break;
    case 25:
        if (type) {
            u8* gx = __GXData;
            u8 enabled = 1;
            gx[0x4d5] = enabled;
            gx[0x4d4] = 0;
            *(int*)(gx + 0x4d0) = type;
        } else {
            __GXData[0x4d5] = 0;
        }
        break;
    case 11: GX_SET_REG(*(u32*)(__GXData + 0x14), type, 17, 18); break;
    case 12: GX_SET_REG(*(u32*)(__GXData + 0x14), type, 15, 16); break;
    case 13: GX_SET_REG(*(u32*)(__GXData + 0x18), type, 30, 31); break;
    case 14: GX_SET_REG(*(u32*)(__GXData + 0x18), type, 28, 29); break;
    case 15: GX_SET_REG(*(u32*)(__GXData + 0x18), type, 26, 27); break;
    case 16: GX_SET_REG(*(u32*)(__GXData + 0x18), type, 24, 25); break;
    case 17: GX_SET_REG(*(u32*)(__GXData + 0x18), type, 22, 23); break;
    case 18: GX_SET_REG(*(u32*)(__GXData + 0x18), type, 20, 21); break;
    case 19: GX_SET_REG(*(u32*)(__GXData + 0x18), type, 18, 19); break;
    case 20: GX_SET_REG(*(u32*)(__GXData + 0x18), type, 16, 17); break;
    }
    u8* state = __GXData;
    if (state[0x4d4] || state[0x4d5]) {
        int normal = *(int*)(state + 0x4d0);
        GX_SET_REG(*(u32*)(__GXData + 0x14), normal, 19, 20);
    } else {
        GX_SET_REG(*(u32*)(__GXData + 0x14), 0, 19, 20);
    }
    *(u32*)(__GXData + 0x5ac) |= 8;
}

extern "C" void __GXSetVCD(void)
{
    vu8* fifo = (vu8*)0xCC008000;
    *fifo = 8;
    u8* gx = __GXData;
    *fifo = 0x50;
    *(vu32*)fifo = *(u32*)(gx + 0x14);
    *fifo = 8;
    *fifo = 0x60;
    *(vu32*)fifo = *(u32*)(gx + 0x18);
    int normals;
    if (gx[0x4d5]) normals = 2;
    else if (gx[0x4d4]) normals = 1;
    else normals = 0;
    u8* xf = __GXData;
    u32 colors = (33u - __cntlzw((*(u32*)(gx + 0x14) >> 13) & 15)) >> 1;
    u32 tex = (33u - __cntlzw(*(u32*)(xf + 0x18) & 0xffff)) >> 1;
    *fifo = 0x10;
    *(vu32*)fifo = 0x1008;
    *(vu32*)fifo = (normals << 2) | colors | (tex << 4);
    *(u16*)(xf + 2) = 1;
}

extern u8 lbl_802FEA48[4];
extern u8 lbl_802FEA4C[4];
extern u8 lbl_802FEA50[4];
extern "C" void __GXCalculateVLim(void)
{
    if (*(u16*)(__GXData + 4) != 0) {
        u32 lo = *(u32*)(__GXData + 0x14);
        u32 hi = *(u32*)(__GXData + 0x18);
        u32 vat = *(u32*)(__GXData + 0x1c);
        u32 size = lo & 1;
        size += (lo >> 1) & 1;
        size += (lo >> 2) & 1;
        size += (lo >> 3) & 1;
        size += (lo >> 4) & 1;
        size += (lo >> 5) & 1;
        size += (lo >> 6) & 1;
        size += (lo >> 7) & 1;
        size += (lo >> 8) & 1;
        size += lbl_802FEA50[(lo >> 9) & 3];
        size += lbl_802FEA50[(lo >> 11) & 3] * (((vat >> 9) & 1) == 1 ? 3 : 1);
        size += lbl_802FEA48[(lo >> 13) & 3];
        size += lbl_802FEA48[(lo >> 15) & 3];
        size += lbl_802FEA4C[hi & 3];
        size += lbl_802FEA4C[(hi >> 2) & 3];
        size += lbl_802FEA4C[(hi >> 4) & 3];
        size += lbl_802FEA4C[(hi >> 6) & 3];
        size += lbl_802FEA4C[(hi >> 8) & 3];
        size += lbl_802FEA4C[(hi >> 10) & 3];
        size += lbl_802FEA4C[(hi >> 12) & 3];
        size += lbl_802FEA4C[(hi >> 14) & 3];
        *(u16*)(__GXData + 6) = size;
    }
}

extern "C" void GXClearVtxDesc(void)
{
    u8* gx;
    *(vu32*)((gx = __GXData) + 0x14) = 0;
    *(vu32*)(gx + 0x14) = __rlwimi(*(vu32*)(gx + 0x14), GX_DIRECT, 9, 21, 22);
    *(u32*)(gx + 0x18) = 0;
    gx[0x4d4] = GX_FALSE;
    gx[0x4d5] = GX_FALSE;
    *(u32*)(gx + 0x5ac) |= 8;
}

#pragma push
#pragma optimization_level 1
#pragma opt_lifetimes on
#pragma scheduling 603
#pragma peephole on
extern "C" void fn_801DA39C(GXVtxFmt vtxfmt, GXAttr attr, GXCompCnt cnt, GXCompType type, u8 frac) {
    u8* base = __GXData + (vtxfmt << 2);
    u32* va = (u32*)(base + 0x1c);
    u32* vb = (u32*)(base + 0x3c);
    u32* vc = (u32*)(base + 0x5c);

    switch (attr) {
    case GX_VA_POS:
        GX_SET_REG(*va, cnt, 31, 31);
        GX_SET_REG(*va, type, 28, 30);
        GX_SET_REG(*va, frac, 23, 27);
        break;
    case GX_VA_NRM:
    case GX_VA_NBT:
        GX_SET_REG(*va, type, 19, 21);
        if (cnt == GX_NRM_NBT3) {
            cnt = GX_NRM_NBT;
            GX_SET_REG(*va, cnt, 22, 22);
            GX_SET_REG(*va, cnt, 0, 0);
        } else {
            GX_SET_REG(*va, cnt, 22, 22);
            GX_SET_REG(*va, 0, 0, 0);
        }
        break;
    case GX_VA_CLR0:
        GX_SET_REG(*va, cnt, 18, 18);
        GX_SET_REG(*va, type, 15, 17);
        break;
    case GX_VA_CLR1:
        GX_SET_REG(*va, cnt, 14, 14);
        GX_SET_REG(*va, type, 11, 13);
        break;
    case GX_VA_TEX0:
        GX_SET_REG(*va, cnt, 10, 10);
        GX_SET_REG(*va, type, 7, 9);
        GX_SET_REG(*va, frac, 2, 6);
        break;
    case GX_VA_TEX1:
        GX_SET_REG(*vb, cnt, 31, 31);
        GX_SET_REG(*vb, type, 28, 30);
        GX_SET_REG(*vb, frac, 23, 27);
        break;
    case GX_VA_TEX2:
        GX_SET_REG(*vb, cnt, 22, 22);
        GX_SET_REG(*vb, type, 19, 21);
        GX_SET_REG(*vb, frac, 14, 18);
        break;
    case GX_VA_TEX3:
        GX_SET_REG(*vb, cnt, 13, 13);
        GX_SET_REG(*vb, type, 10, 12);
        GX_SET_REG(*vb, frac, 5, 9);
        break;
    case GX_VA_TEX4:
        GX_SET_REG(*vb, cnt, 4, 4);
        GX_SET_REG(*vb, type, 1, 3);
        GX_SET_REG(*vc, frac, 27, 31);
        break;
    case GX_VA_TEX5:
        GX_SET_REG(*vc, cnt, 26, 26);
        GX_SET_REG(*vc, type, 23, 25);
        GX_SET_REG(*vc, frac, 18, 22);
        break;
    case GX_VA_TEX6:
        GX_SET_REG(*vc, cnt, 17, 17);
        GX_SET_REG(*vc, type, 14, 16);
        GX_SET_REG(*vc, frac, 9, 13);
        break;
    case GX_VA_TEX7:
        GX_SET_REG(*vc, cnt, 8, 8);
        GX_SET_REG(*vc, type, 5, 7);
        GX_SET_REG(*vc, frac, 0, 4);
        break;
    default:
        break;
    }

    u8* gx = __GXData;
    *(u32*)(gx + 0x5ac) |= 0x10;
    gx[0x5ab] |= (u8)(1 << (u8)vtxfmt);
}
#pragma pop
extern "C" void GXSetVtxAttrFmtv(GXVtxFmt vtxfmt, const GXVtxAttrFmtList* list)
{
	u8* base = __GXData + (vtxfmt << 2);
	u32* va = (u32*)(base + 0x1c);
	u32* vb = (u32*)(base + 0x3c);
	u32* vc = (u32*)(base + 0x5c);

	while (list->attr != GX_VA_NULL) {
		GXAttr attr = list->attr;
		u8 frac = list->frac;
		GXCompType type = list->type;
		GXCompCnt cnt = list->cnt;

		switch (attr) {
		case GX_VA_POS:
			GX_SET_REG(*va, cnt, 31, 31);
			GX_SET_REG(*va, type, 28, 30);
			GX_SET_REG(*va, frac, 23, 27);
			break;
		case GX_VA_NRM:
		case GX_VA_NBT:
			GX_SET_REG(*va, type, 19, 21);
			if (cnt == GX_NRM_NBT3) {
				u32 one = 1;
				GX_SET_REG(*va, one, 22, 22);
				GX_SET_REG(*va, one, 0, 0);
			} else {
				GX_SET_REG(*va, cnt, 22, 22);
				GX_SET_REG(*va, 0, 0, 0);
			}
			break;
		case GX_VA_CLR0:
			GX_SET_REG(*va, cnt, 18, 18);
			GX_SET_REG(*va, type, 15, 17);
			break;
		case GX_VA_CLR1:
			GX_SET_REG(*va, cnt, 14, 14);
			GX_SET_REG(*va, type, 11, 13);
			break;
		case GX_VA_TEX0:
			GX_SET_REG(*va, cnt, 10, 10);
			GX_SET_REG(*va, type, 7, 9);
			GX_SET_REG(*va, frac, 2, 6);
			break;
		case GX_VA_TEX1:
			GX_SET_REG(*vb, cnt, 31, 31);
			GX_SET_REG(*vb, type, 28, 30);
			GX_SET_REG(*vb, frac, 23, 27);
			break;
		case GX_VA_TEX2:
			GX_SET_REG(*vb, cnt, 22, 22);
			GX_SET_REG(*vb, type, 19, 21);
			GX_SET_REG(*vb, frac, 14, 18);
			break;
		case GX_VA_TEX3:
			GX_SET_REG(*vb, cnt, 13, 13);
			GX_SET_REG(*vb, type, 10, 12);
			GX_SET_REG(*vb, frac, 5, 9);
			break;
		case GX_VA_TEX4:
			GX_SET_REG(*vb, cnt, 4, 4);
			GX_SET_REG(*vb, type, 1, 3);
			GX_SET_REG(*vc, frac, 27, 31);
			break;
		case GX_VA_TEX5:
			GX_SET_REG(*vc, cnt, 26, 26);
			GX_SET_REG(*vc, type, 23, 25);
			GX_SET_REG(*vc, frac, 18, 22);
			break;
		case GX_VA_TEX6:
			GX_SET_REG(*vc, cnt, 17, 17);
			GX_SET_REG(*vc, type, 14, 16);
			GX_SET_REG(*vc, frac, 9, 13);
			break;
		case GX_VA_TEX7:
			GX_SET_REG(*vc, cnt, 8, 8);
			GX_SET_REG(*vc, type, 5, 7);
			GX_SET_REG(*vc, frac, 0, 4);
			break;
		default:
			break;
		}
		list++;
	}

	u8* gx = __GXData;
	*(u32*)(gx + 0x5ac) |= 0x10;
	gx[0x5ab] |= (u8)(1 << (u8)vtxfmt);
}
#pragma pop
extern "C" void __GXSetVAT(void)
{
    u8* gx = __GXData;
    vu8* fifo = (vu8*)0xCC008000;
    u8 i = 0;
    for (u32 off = 0; i < 8; off += 4, ++i) {
        if (gx[0x5ab] & (1 << i)) {
            *fifo = 8;
            *fifo = i | 0x70;
            *(vu32*)fifo = *(u32*)(gx + (u16)(off + 0x1c));
            *fifo = 8;
            *fifo = i | 0x80;
            *(vu32*)fifo = *(u32*)(gx + (u16)(off + 0x3c));
            *fifo = 8;
            *fifo = i | 0x90;
            *(vu32*)fifo = *(u32*)(gx + (u16)(off + 0x5c));
        }
    }
    __GXData[0x5ab] = 0;
}

#pragma push
#pragma optimization_level 1
#pragma scheduling 603
#pragma peephole on
extern "C" void fn_801DA914(int fmt, int attr, u32* cnt, int* type, u8* frac) {
    u32* va;
    u32* vb;
    u32* vc;
    int nrmFrac;

    attr -= 9;
    u32* gx = (u32*)__GXData + fmt;
    va = gx + 7;
    vb = gx + 15;
    vc = gx + 23;

    switch (attr) {
    case 0:
        *cnt = *va & 1;
        *type = (*va >> 1) & 7;
        *frac = (*va >> 4) & 0x1f;
        break;
    case 1:
    case 16:
        *cnt = (*va >> 9) & 1;
        if ((int)*cnt == 1 && (*va >> 31) != 0) {
            *cnt = 2;
        }
        *type = (*va >> 10) & 7;
        switch (*type) {
        case 1:
            nrmFrac = 6;
            break;
        case 3:
            nrmFrac = 14;
            break;
        case 2:
        default:
            nrmFrac = 0;
            break;
        }
        *frac = nrmFrac;
        break;
    case 2:
        *cnt = (*va >> 13) & 1;
        *type = (*va >> 14) & 7;
        *frac = 0;
        break;
    case 3:
        *cnt = (*va >> 17) & 1;
        *type = (*va >> 18) & 7;
        *frac = 0;
        break;
    case 4:
        *cnt = (*va >> 21) & 1;
        *type = (*va >> 22) & 7;
        *frac = (*va >> 25) & 0x1f;
        break;
    case 5:
        *cnt = *vb & 1;
        *type = (*vb >> 1) & 7;
        *frac = (*vb >> 4) & 0x1f;
        break;
    case 6:
        *cnt = (*vb >> 9) & 1;
        *type = (*vb >> 10) & 7;
        *frac = (*vb >> 13) & 0x1f;
        break;
    case 7:
        *cnt = (*vb >> 18) & 1;
        *type = (*vb >> 19) & 7;
        *frac = (*vb >> 22) & 0x1f;
        break;
    case 8:
        *cnt = (*vb >> 27) & 1;
        *type = (*vb >> 28) & 7;
        *frac = *vc & 0x1f;
        break;
    case 9:
        *cnt = (*vc >> 5) & 1;
        *type = (*vc >> 6) & 7;
        *frac = (*vc >> 9) & 0x1f;
        break;
    case 10:
        *cnt = (*vc >> 14) & 1;
        *type = (*vc >> 15) & 7;
        *frac = (*vc >> 18) & 0x1f;
        break;
    case 11:
        *cnt = (*vc >> 23) & 1;
        *type = (*vc >> 24) & 7;
        *frac = *vc >> 27;
        break;
    default:
        nrmFrac = 0;
        *cnt = 1;
        *type = nrmFrac;
        *frac = nrmFrac;
        break;
    }
}
#pragma pop
extern "C" void fn_801DA364(void)
{
	register u8* gx = __GXData;
	*(u32*)(gx + 0x14) = __rlwimi(*(u32*)(gx + 0x14), 1, 9, 21, 22);
	*(u32*)(gx + 0x14) = 0;
	*(u32*)(gx + 0x18) = 0;
	*(u8*)(gx + 0x4d4) = 0;
	*(u8*)(gx + 0x4d5) = 0;
	*(u32*)(gx + (unsigned)0x5ac) |= 8;
}

extern "C" void fn_801DA878(void)
{
	u8* gx = __GXData;
	u8 i;
	s32 off = 0;
	for (i = 0; i < 8; i++) {
		if (gx[0x5ab] & (1 << i)) {
			*(volatile u8*)0xCC008000 = 8;
			*(volatile u8*)0xCC008000 = i | 0x70;
			*(volatile u32*)0xCC008000 = *(u32*)&gx[off + 0x1c];
			*(volatile u8*)0xCC008000 = 8;
			*(volatile u8*)0xCC008000 = i | 0x80;
			*(volatile u32*)0xCC008000 = *(u32*)&gx[off + 0x3c];
			*(volatile u8*)0xCC008000 = 8;
			*(volatile u8*)0xCC008000 = i | 0x90;
			*(volatile u32*)0xCC008000 = *(u32*)&gx[off + 0x5c];
		}
		off += 4;
	}
	__GXData[0x5ab] = 0;
}

void fn_801DA914(u32 fmt, s32 attr, s32* cnt, s32* type, u8* frac);
void fn_801DAB94(u32 fmt, s32* list)
{
    s32 attr;
    for (attr = 9; attr <= 0x14; attr++) {
        list[0] = attr;
        fn_801DA914(fmt, attr, &list[1], &list[2], (u8*)&list[3]);
        list += 4;
    }
    list[0] = 0xff;
}

extern "C" void GXSetArray(s32 attr, void* base, u8 stride)
{
    s32 idx, cpAttr;
    if (attr == 0x19) attr = 10;
    cpAttr = attr - 9;
    *(volatile u8*)0xCC008000 = 8;
    *(volatile u8*)0xCC008000 = cpAttr | 0xA0;
    *(volatile u32*)0xCC008000 = (u32)base & 0x3FFFFFFF;
    idx = cpAttr - 12;
    if (idx >= 0 && idx < 4) {
        ((u32*)(__GXData + 0x88))[idx] = (u32)base & 0x3FFFFFFF;
    }
    *(volatile u8*)0xCC008000 = 8;
    *(volatile u8*)0xCC008000 = cpAttr | 0xB0;
    *(volatile u32*)0xCC008000 = stride;
    idx = cpAttr - 12;
    if (idx >= 0 && idx < 4) {
        ((u32*)(__GXData + 0x98))[idx] = stride;
    }
}

extern "C" void fn_801DAC08(s32 attr, void* base, u8 stride)
{
    s32 cpAttr;
    s32 idx;
    u32 phy;

    if (attr == 0x19) {
        attr = 10;
    }
    cpAttr = attr - 9;
    phy = (u32)base & 0x3FFFFFFF;
    *(volatile u8*)0xCC008000 = 8;
    *(volatile u8*)0xCC008000 = cpAttr | 0xA0;
    *(volatile u32*)0xCC008000 = phy;
    idx = cpAttr - 12;
    if (idx >= 0 && idx < 4) {
        *(u32*)&__GXData[idx * 4 + 0x88] = phy;
    }
    *(volatile u8*)0xCC008000 = 8;
    *(volatile u8*)0xCC008000 = cpAttr | 0xB0;
    *(volatile u32*)0xCC008000 = stride;
    idx = cpAttr - 12;
    if (idx >= 0 && idx < 4) {
        *(u32*)&__GXData[idx * 4 + 0x98] = stride;
    }
}

extern "C" void GXInvalidateVtxCache(void)
{
    *(volatile u8*)0xCC008000 = 0x48;
}

extern "C" void GXSetTexCoordGen2(GXTexCoordID coord, GXTexGenType type, GXTexGenSrc src, u32 mtx, GXBool normalize, u32 post) {
    u8 row = 5;
    u32 reg = 0;
    u8 form = 0;
    switch (src) {
    case 0: row = 0; form = 1; break;
    case 1: row = 1; form = 1; break;
    case 2: row = 3; form = 1; break;
    case 3: row = 4; form = 1; break;
    case 19: row = 2; break;
    case 20: row = 2; break;
    case 4: row = 5; break;
    case 5: row = 6; break;
    case 6: row = 7; break;
    case 7: row = 8; break;
    case 8: row = 9; break;
    case 9: row = 10; break;
    case 10: row = 11; break;
    case 11: row = 12; break;
    }
    switch (type) {
    case 1:
        GX_SET_REG(reg, 0, 30, 30);
        GX_SET_REG(reg, form, 29, 29);
        GX_SET_REG(reg, 0, 25, 27);
        GX_SET_REG(reg, row, 20, 24);
        break;
    case 0:
        GX_SET_REG(reg, 1, 30, 30);
        GX_SET_REG(reg, form, 29, 29);
        GX_SET_REG(reg, 0, 25, 27);
        GX_SET_REG(reg, row, 20, 24);
        break;
    case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9:
        GX_SET_REG(reg, 0, 30, 30);
        GX_SET_REG(reg, form, 29, 29);
        GX_SET_REG(reg, 1, 25, 27);
        GX_SET_REG(reg, row, 20, 24);
        GX_SET_REG(reg, src - 12, 17, 19);
        GX_SET_REG(reg, type - 2, 14, 16);
        break;
    case 10:
        GX_SET_REG(reg, 0, 30, 30);
        GX_SET_REG(reg, form, 29, 29);
        if (src == 19) GX_SET_REG(reg, 2, 25, 27);
        else GX_SET_REG(reg, 3, 25, 27);
        GX_SET_REG(reg, 2, 20, 24);
        break;
    }
    *(volatile u8*)0xCC008000 = 0x10;
    *(volatile u32*)0xCC008000 = coord + 0x1040;
    *(volatile u32*)0xCC008000 = reg;
    u32 dual = 0;
    GX_SET_REG(dual, post - 64, 26, 31);
    GX_SET_REG(dual, normalize, 23, 23);
    *(volatile u8*)0xCC008000 = 0x10;
    *(volatile u32*)0xCC008000 = coord + 0x1050;
    *(volatile u32*)0xCC008000 = dual;
    switch (coord) {
    case 0: GX_SET_REG(*(u32*)(__GXData + 0x80), mtx, 20, 25); break;
    case 1: GX_SET_REG(*(u32*)(__GXData + 0x80), mtx, 14, 19); break;
    case 2: GX_SET_REG(*(u32*)(__GXData + 0x80), mtx, 8, 13); break;
    case 3: GX_SET_REG(*(u32*)(__GXData + 0x80), mtx, 2, 7); break;
    case 4: GX_SET_REG(*(u32*)(__GXData + 0x84), mtx, 26, 31); break;
    case 5: GX_SET_REG(*(u32*)(__GXData + 0x84), mtx, 20, 25); break;
    case 6: GX_SET_REG(*(u32*)(__GXData + 0x84), mtx, 14, 19); break;
    default: GX_SET_REG(*(u32*)(__GXData + 0x84), mtx, 8, 13); break;
    }
    fn_801DF650(coord + 1);
}

extern "C" void GXSetNumTexGens(u8 count)
{
    u8* gx = __GXData;
    *(u32*)&gx[0x204] = __rlwimi(*(u32*)&gx[0x204], count, 0, 28, 31);
    *(volatile u8*)0xCC008000 = 0x10;
    *(volatile u32*)0xCC008000 = 0x103f;
    *(volatile u32*)0xCC008000 = count;
    *(u32*)&gx[0x5ac] |= 4;
}

extern "C" void fn_801DAF24(u32 v)
{
    u8* gx = __GXData;
    *(u32*)&gx[0x204] = (*(u32*)&gx[0x204] & ~0xF) | (v & 0xF);
    *(volatile u8*)0xCC008000 = 0x10;
    *(volatile u32*)0xCC008000 = 0x103f;
    *(volatile u32*)0xCC008000 = (u8)v;
    *(u32*)&gx[0x5ac] |= 4;
}

extern "C" void GXSetMisc(s32 token, u32 val)
{
	u8* gx;
	switch (token) {
	case 0:
		break;
	case 1:
		gx = __GXData;
		*(u16*)(gx + 4) = val;
		*(u16*)(gx + 0) = (u16)(*(u16*)(gx + 4) == 0 ? 1 : 0);
		*(u16*)(gx + 2) = 1;
		if (*(u16*)(gx + 4) != 0) {
			*(u32*)(gx + 0x5ac) |= 8;
		}
		break;
	case 2:
		__GXData[0x5a9] = (u8)(val > 0);
		break;
	case 3:
		__GXData[0x5aa] = (u8)(val > 0);
		break;
	}
}

extern "C" void fn_801DB844(void);
extern "C" void PPCSync(void);
extern "C" void fn_801DAFF4(void)
{
	if (*(u32*)(__GXData + 0x5ac) != 0) {
		fn_801DB844();
	}
	*(volatile u32*)0xCC008000 = 0;
	*(volatile u32*)0xCC008000 = 0;
	*(volatile u32*)0xCC008000 = 0;
	*(volatile u32*)0xCC008000 = 0;
	*(volatile u32*)0xCC008000 = 0;
	*(volatile u32*)0xCC008000 = 0;
	*(volatile u32*)0xCC008000 = 0;
	*(volatile u32*)0xCC008000 = 0;
	PPCSync();
}

extern volatile u16* __memReg;
extern "C" s64 OSGetTime(void);

static inline u32 __GXReadMEMCounterU32(u32 regAddrL, u32 regAddrH)
{
	u32 ctrH0, ctrH1, ctrL;
	volatile u16* high = &__memReg[regAddrH];
	volatile u16* low = &__memReg[regAddrL];
	ctrH0 = *high;
	do {
		ctrH1 = ctrH0;
		ctrH0 = *high;
		ctrL = *low;
	} while (ctrH0 != ctrH1);
	return (ctrH0 << 16) | ctrL;
}

static inline void __GXAbortWait(u32 clocks)
{
	s64 time0, time1;
	time0 = OSGetTime();
	do {
		time1 = OSGetTime();
	} while (time1 - time0 <= clocks / 4);
}

static inline void __GXAbortWaitPECopyDone(void)
{
	u32 peCnt0, peCnt1;
	peCnt0 = __GXReadMEMCounterU32(40, 39);
	do {
		peCnt1 = peCnt0;
		__GXAbortWait(32);
		peCnt0 = __GXReadMEMCounterU32(40, 39);
	} while (peCnt0 != peCnt1);
}
extern "C" void __GXAbort(void)
{
	if (__GXData[0x5AA] && fn_801D9F10()) {
		volatile u16* high = __memReg + 39;
		volatile u16* low = __memReg + 40;
		u32 count, last, lo, prev, hi;
		hi = *high;
		do {
			prev = hi;
			hi = *high;
			lo = *low;
		} while (hi != prev);
		count = (hi << 16) | lo;
		do {
			last = count;
			s64 start = OSGetTime();
			while (OSGetTime() - start <= 8) {}
			high = __memReg + 39;
			low = __memReg + 40;
			hi = *high;
			do {
				prev = hi;
				hi = *high;
				lo = *low;
			} while (hi != prev);
			count = (hi << 16) | lo;
		} while (count != last);
	}
	volatile u32* pi = (volatile u32*)0xCC003000;
	pi[6] = 1;
	s64 start = OSGetTime();
	while (OSGetTime() - start <= 50) {}
	pi[6] = 0;
	start = OSGetTime();
	while (OSGetTime() - start <= 5) {}
}

extern "C" void fn_801D9DB4(void);
#pragma push
#pragma dont_inline off
#pragma opt_propagation off
extern "C" void fn_801DB1BC(void)
{
	if (__GXData[0x5aa] && fn_801D9F10()) {
		__GXAbortWaitPECopyDone();
	}
	volatile u32* pi = (volatile u32*)0xCC003000;
	pi[6] = 1;
	__GXAbortWait(200);
	pi[6] = 0;
	__GXAbortWait(20);
	fn_801D9DB4();
}
#pragma pop
extern "C" void fn_801DB478(void) {
    int interrupt_state = OSDisableInterrupts();
    *(volatile u8*)0xCC008000 = 0x61;
    *(volatile u32*)0xCC008000 = 0x45000002;
    fn_801DAFF4();
    lbl_802FFA70 = 0;
    OSRestoreInterrupts(interrupt_state);
    interrupt_state = OSDisableInterrupts();
    while (lbl_802FFA70 == 0) {
        fn_801C12E4((int)lbl_802FFA74);
    }
    OSRestoreInterrupts(interrupt_state);
}
extern "C" void fn_801DB4F8(void) {
    *(volatile u8*)0xCC008000 = 0x61;
    u8* gx = __GXData;
    *(volatile u32*)0xCC008000 = *(u32*)(gx + 0x1dc);
    *(u16*)(gx + 2) = 0;
}

extern "C" void GXPokeAlphaMode(GXCompare func, u32 ref)
{
    ((volatile u16*)__peReg)[3] = (func << 8) | (u8)ref;
}

extern "C" void GXPokeAlphaRead(u32 mode)
{
    u32 reg = 0;
    reg = __rlwimi(reg, mode, 0, 30, 31);
    ((volatile u16*)__peReg)[4] = __rlwimi((u8)reg, 1, 2, 29, 29);
}

extern "C" void GXPokeAlphaUpdate(u8 enable)
{
    volatile u16* pe = (volatile u16*)__peReg;
    pe[1] = __rlwimi(pe[1], enable, 4, 27, 27);
}

extern "C" void GXPokeBlendMode(GXBlendMode mode, GXBlendFactor src, GXBlendFactor dst, GXLogicOp op)
{
    u32 reg = ((volatile u16*)__peReg)[1];
    reg = __rlwimi(reg, mode == GX_BM_BLEND || mode == GX_BM_SUBTRACT, 0, 31, 31);
    reg = __rlwimi(reg, mode == GX_BM_SUBTRACT, 11, 20, 20);
    reg = __rlwimi(reg, mode == GX_BM_LOGIC, 1, 30, 30);
    reg = __rlwimi(reg, op, 12, 16, 19);
    reg = __rlwimi(reg, src, 8, 21, 23);
    reg = __rlwimi(reg, dst, 5, 24, 26);
    ((volatile u16*)__peReg)[1] = __rlwimi(reg, 0x41, 24, 0, 7);
}

extern "C" void GXPokeColorUpdate(u8 enable)
{
    volatile u16* pe = (volatile u16*)__peReg;
    pe[1] = __rlwimi(pe[1], enable, 3, 28, 28);
}

extern "C" void GXPokeDstAlpha(u8 enable, u8 alpha)
{
    volatile u16* pe = *(volatile u16* volatile*)&__peReg;
    u32 reg = __rlwimi(0, alpha, 0, 24, 31);
    pe[2] = __rlwimi(reg, enable, 8, 23, 23);
}

extern "C" void GXPokeDither(u8 enable)
{
    volatile u16* pe = (volatile u16*)__peReg;
    pe[1] = __rlwimi(pe[1], enable, 2, 29, 29);
}

extern "C" void GXPokeZMode(u32 enable, u32 func, u32 update)
{
    volatile u16* pe = *(volatile u16* volatile*)&__peReg;
    u32 mode = __rlwimi(0, enable & 255, 0, 31, 31);
    mode = __rlwimi(mode, func, 1, 28, 30);
    pe[0] = __rlwimi(mode, update, 4, 27, 27);
}

extern "C" void* GXSetDrawSyncCallback(void (*callback)(u16))
{
    extern void* lbl_802FFA68;
    void* prev = lbl_802FFA68;
    int state = OSDisableInterrupts();
    lbl_802FFA68 = (void*)callback;
    OSRestoreInterrupts(state);
    return prev;
}

extern void* __peReg;
extern "C" void fn_801DB51C(s32 a, s32 b) {
    *(u16*)((u8*)__peReg + 6) = (u16)((a << 8) | (b & 0xff));
}

extern "C" void fn_801DB530(s32 a) {
    u16 val = 0;
    val |= a & 3;
    val |= 4;
    *(u16*)((u8*)__peReg + 8) = val;
}

extern "C" void fn_801DB550(s32 a) {
    u8 b = a;
    u16 val = *(u16*)((u8*)__peReg + 2);
    val = (val & ~0x10) | ((b & 1) << 4);
    *(u16*)((u8*)__peReg + 2) = val;
}

extern "C" void fn_801DB568(s32 a, u16 b, u16 c, s16 d) {
    u16 val = *(u16*)((u8*)__peReg + 2);
    u16 ch = 1;
    if (a != 1 && a != 3) {
        ch = 0;
    }
    val = (val & 0x1c) | ch | ((a == 3) << 11) | ((a == 2) << 1) | ((d & 0xf) << 12) | ((b & 7) << 8) | ((c & 7) << 5);
    *(u16*)((u8*)__peReg + 2) = val;
}

extern "C" void fn_801DB5CC(s32 a) {
    u8 b = a;
    u16 val = *(u16*)((u8*)__peReg + 2);
    val = (val & ~0x8) | ((b & 1) << 3);
    *(u16*)((u8*)__peReg + 2) = val;
}

extern "C" void fn_801DB5E4(u8 a, u8 b) {
    u32 val = 0;
    u32 x;
    val = __rlwimi(val, b, 0, 24, 31);
    x = val;
    x = __rlwimi(x, a, 8, 23, 23);
    *(u16*)((u8*)__peReg + 4) = x;
}

extern "C" void fn_801DB608(u8 a) {
    u16* pe = (u16*)__peReg;
    pe[1] = (u16)((pe[1] & ~0x4) | ((u32)(u8)a << 2 & 0x4));
}

extern "C" void fn_801DB620(u8 a, u32 b, u32 c) {
    u32 reg = 0;
    u32 x = a;
    reg = __rlwimi(reg, x, 0, 31, 31);
    reg = __rlwimi(reg, b, 1, 28, 30);
    reg = __rlwimi(reg, c, 4, 27, 27);
    *(u16*)((u8*)__peReg + 0) = reg;
}

extern void* lbl_802FFA68;
extern "C" void fn_801DB684(void* param_1, void* param_2) {
    char context[720];
    u16 token = *(u16*)((u8*)__peReg + 0xe);

    if (lbl_802FFA68 != NULL) {
        OSClearContext(context);
        OSSetCurrentContext(context);
        ((void(*)(u16))lbl_802FFA68)(token);
        OSClearContext(context);
        OSSetCurrentContext(param_2);
    }
    u16 val = *(u16*)((u8*)__peReg + 0xa);
    val = __rlwimi(val, 1, 2, 29, 29);
    *(u16*)((u8*)__peReg + 0xa) = val;
}

extern "C" void* GXSetDrawDoneCallback(void (*callback)(void))
{
    extern void* lbl_802FFA6C;
    void* prev = lbl_802FFA6C;
    int state = OSDisableInterrupts();
    lbl_802FFA6C = (void*)callback;
    OSRestoreInterrupts(state);
    return prev;
}

extern void* lbl_802FFA6C;
extern "C" void fn_801DB750(void* param_1, void* param_2) {
    u32 padding[2];
    char context[720];
    u32 val;

    val = *(u16*)((u8*)__peReg + 0xa);
    val = __rlwimi(val, 1, 3, 28, 28);
    *(u16*)((u8*)__peReg + 0xa) = val;
    lbl_802FFA70 = 1;
    if (lbl_802FFA6C != 0) {
        OSClearContext(context);
        OSSetCurrentContext(context);
        ((void (*)(void))lbl_802FFA6C)();
        OSClearContext(context);
        OSSetCurrentContext(param_2);
    }
    fn_801C13D0((int)&lbl_802FFA74);
}

extern "C" void __GXPEInit(void) {
    u16* pe;
    u32 val;

    __OSSetInterruptHandler(0x12, fn_801DB684);
    __OSSetInterruptHandler(0x13, fn_801DB750);
    OSInitThreadQueue(&lbl_802FFA74);
    __OSUnmaskInterrupts(0x2000);
    __OSUnmaskInterrupts(0x1000);
    pe = (u16*)__peReg;
    val = pe[5];
    val = __rlwimi(val, 1, 2, 29, 29);
    val = __rlwimi(val, 1, 3, 28, 28);
    val = __rlwimi(val, 1, 0, 31, 31);
    val = __rlwimi(val, 1, 1, 30, 30);
    pe[5] = val;
}

extern "C" void fn_801DD968(void);
extern "C" void __GXUpdateBPMask(void);
extern "C" void fn_801DBB5C(void);
extern "C" void fn_801DA184(void);
extern "C" void fn_801DA240(void);
#pragma dont_inline on
extern "C" void fn_801DB844(void) {
    u32 flags = *(u32*)(__GXData + 0x5ac);
    if (flags & 1) {
        fn_801DD968();
    }
    if (flags & 2) {
        __GXUpdateBPMask();
    }
    if (flags & 4) {
        fn_801DBB5C();
    }
    if (flags & 8) {
        fn_801DA184();
    }
    if (flags & 0x10) {
        fn_801DA878();
    }
    if (flags & 0x18) {
        fn_801DA240();
    }
    *(u32*)(__GXData + 0x5ac) = 0;
}

extern "C" void fn_801DB8C4(s32 arg0, s32 arg1, s16 arg2) {
    s16 r30 = arg2;
    s32 r29 = arg1;
    s32 r28 = arg0;
    u32 temp_r31;

    temp_r31 = *(u32*)(__GXData + 0x5ac);
    if (temp_r31 != 0) {
        if (temp_r31 & 1) {
            fn_801DD968();
        }
        if (temp_r31 & 2) {
            __GXUpdateBPMask();
        }
        if (temp_r31 & 4) {
            fn_801DBB5C();
        }
        if (temp_r31 & 8) {
            fn_801DA184();
        }
        if (temp_r31 & 0x10) {
            fn_801DA878();
        }
        if (temp_r31 & 0x18) {
            fn_801DA240();
        }
        *(u32*)(__GXData + 0x5ac) = 0;
    }
    if (*(u32*)__GXData == 0) {
        fn_801DB994();
    }
    *(u8*)0xCC008000 = r29 | r28;
    *(s16*)0xCC008000 = r30;
}

extern "C" void fn_801DBB80(u16 left, u16 top, u16 width, u16 height)
{
	u8* gx = __GXData;
	u32 wd = width - 1;
	u32 ht = height - 1;
	*(u32*)(gx + 0x1e0) = 0;
	*(u32*)(gx + 0x1e0) = __rlwimi(*(u32*)(gx + 0x1e0), left, 0, 22, 31);
	*(u32*)(gx + 0x1e0) = __rlwimi(*(u32*)(gx + 0x1e0), top, 10, 12, 21);
	*(u32*)(gx + 0x1e0) = __rlwimi(*(u32*)(gx + 0x1e0), 0x49, 24, 0, 7);
	*(u32*)(gx + 0x1e4) = 0;
	*(u32*)(gx + 0x1e4) = __rlwimi(*(u32*)(gx + 0x1e4), wd, 0, 22, 31);
	*(u32*)(gx + 0x1e4) = __rlwimi(*(u32*)(gx + 0x1e4), ht, 10, 12, 21);
	*(u32*)(gx + 0x1e4) = __rlwimi(*(u32*)(gx + 0x1e4), 0x4a, 24, 0, 7);
}

extern "C" void fn_801DBBFC(u16 left, u16 top, u16 width, u16 height)
{
	u8* gx = __GXData;
	*(u32*)(gx + 0x1f0) = 0;
	*(u32*)(gx + 0x1f0) = __rlwimi(*(u32*)(gx + 0x1f0), left, 0, 22, 31);
	*(u32*)(gx + 0x1f0) = __rlwimi(*(u32*)(gx + 0x1f0), top, 10, 12, 21);
	*(u32*)(gx + 0x1f0) = __rlwimi(*(u32*)(gx + 0x1f0), 0x49, 24, 0, 7);
	*(u32*)(gx + 0x1f4) = 0;
	*(u32*)(gx + 0x1f4) = __rlwimi(*(u32*)(gx + 0x1f4), width - 1, 0, 22, 31);
	*(u32*)(gx + 0x1f4) = __rlwimi(*(u32*)(gx + 0x1f4), height - 1, 10, 12, 21);
	*(u32*)(gx + 0x1f4) = __rlwimi(*(u32*)(gx + 0x1f4), 0x4a, 24, 0, 7);
}

extern "C" void fn_801DBC78(u32 param_1)
{
	u8* gx = __GXData;
	*(u32*)(gx + 0x1e8) = 0;
	*(u32*)(gx + 0x1e8) = __rlwimi(*(u32*)(gx + 0x1e8), (s32)((param_1 & 0x7fff) << 1) >> 5, 0, 22, 31);
	*(u32*)(gx + 0x1e8) = __rlwimi(*(u32*)(gx + 0x1e8), 0x4d, 24, 0, 7);
}

extern "C" void fn_801DBDDC(u32 param_1) {
    u8* gx = __GXData;
    u32 z = 0;
    u32 v = *(u32*)(gx + 0x1ec);
    *(u32*)(gx + 0x1ec) = (v & 0xffffcfff) | ((param_1 & 3) << 12);
    v = *(u32*)(gx + 0x1fc);
    *(u32*)(gx + 0x1fc) = (v & 0xffffcfff) | ((z & 3) << 12);
}

extern "C" void fn_801DBE00(u32 param_1) {
    u32 a = (param_1 & 1) == 1;
    u8* gx = __GXData;
    *(u32*)(gx + 0x1ec) = (*(u32*)(gx + 0x1ec) & 0xfffffffe) | a;
    u32 b = (param_1 & 2) == 2;
    *(u32*)(gx + 0x1ec) = (*(u32*)(gx + 0x1ec) & 0xfffffffd) | (b << 1);
    *(u32*)(gx + 0x1fc) = (*(u32*)(gx + 0x1fc) & 0xfffffffe) | a;
    *(u32*)(gx + 0x1fc) = (*(u32*)(gx + 0x1fc) & 0xfffffffd) | (b << 1);
}

extern "C" u16 fn_801DBE58(u16 p, f32 f) {
    u32 n = p;
    u32 v = (u32)(lbl_80301EC0 / f);
    u32 d = v & 0x1ff;
    u32 r = ((n - 1) << 8) / d + 1;
    if (d > 0x80 && d < 0x100) {
        do {
            d >>= 1;
        } while ((d & 1) == 0);
        if (n % d == 0) {
            r += 1;
        }
    }
    if (r > 0x400) {
        r = 0x400;
    }
    return (u16)r;
}

extern "C" u32 fn_801DC120(f32 vertScale)
{
	u32 scale;
	u32 check;
	u32 reg;
	u8* gx;
	u32 height;
	u32 numLines;
	u32 actualHeight;
	u32 newScale;

	scale = (u32)(256.0f / vertScale) & 0x1FF;
	check = (scale != 0x100);

	reg = scale | 0x4E000000;
	*(volatile u8*)0xCC008000 = 0x61;
	*(volatile u32*)0xCC008000 = reg;

	gx = __GXData;
	*(u16*)(gx + 2) = 0;
	*(u32*)(gx + 0x1EC) = (*(u32*)(gx + 0x1EC) & ~0x400) | (check << 10);

	height = ((*(u32*)(gx + 0x1E4) >> 10) & 0x3FF) + 1;
	numLines = (*(u32*)(gx + 0x1E4) >> 2) & 0x3FF00;
	actualHeight = (numLines / scale) + 1;
	newScale = scale;
	if (newScale > 0x80 && newScale < 0x100) {
		while (newScale % 2 == 0) {
			newScale /= 2;
		}
		if (height % newScale == 0) {
			actualHeight++;
		}
	}
	if (actualHeight > 0x400) {
		actualHeight = 0x400;
	}
	return actualHeight;
}

extern "C" void fn_801DC1EC(u8* p, u32 val)
{
	u8* gx;
	u32 r6 = 0;
	u32 r10 = 0;
	u32 r11 = 0;

	r6 = __rlwimi(r6, p[0], 0, 24, 31);
	r6 = __rlwimi(r6, p[3], 8, 16, 23);
	r6 = __rlwimi(r6, 0x4f, 24, 0, 7);
	gx = __GXData;
	*(volatile u8*)0xCC008000 = 0x61;
	*(volatile u32*)0xCC008000 = r6;

	r11 = __rlwimi(r11, p[2], 0, 24, 31);
	r11 = __rlwimi(r11, p[1], 8, 16, 23);
	r11 = __rlwimi(r11, 0x50, 24, 0, 7);
	*(volatile u8*)0xCC008000 = 0x61;
	*(volatile u32*)0xCC008000 = r11;

	r10 = __rlwimi(r10, val, 0, 8, 31);
	r10 = __rlwimi(r10, 0x51, 24, 0, 7);
	*(volatile u8*)0xCC008000 = 0x61;
	*(volatile u32*)0xCC008000 = r10;

	*(u16*)(gx + 2) = 0;
}

extern "C" void fn_801DC46C(u32 param_1)
{
	u8* gx = __GXData;
	*(u32*)(gx + 0x1ec) = __rlwimi(*(u32*)(gx + 0x1ec), param_1, 7, 23, 24);
}

extern "C" void fn_801DC774(void)
{
	u8* gx = __GXData;
	*(volatile u8*)0xCC008000 = 0x61;
	*(volatile u32*)0xCC008000 = 0x550003ff;
	*(volatile u8*)0xCC008000 = 0x61;
	*(volatile u32*)0xCC008000 = 0x560003ff;
	*(u16*)(gx + 2) = 0;
}

extern f32 lbl_80301ED0;
extern f32 lbl_80301EE8;
extern f32 lbl_80301EFC;
extern "C" f32 fn_801EA294(f32);
#pragma opt_common_subs off
#pragma fp_contract off
#pragma peephole off
extern "C" void fn_801DC7AC(GXLightObj* light, f32 cutoff, s32 func) {
    f32 a, b, c, d;
    if (cutoff <= 0.0f || cutoff > 90.0f) {
        func = 0;
    }
    f32 x = fn_801EA294(3.1415927f * cutoff / 180.0f);
    switch (func) {
    case 1:
        a = -1000.0f * x;
        b = 1000.0f;
        c = 0.0f;
        break;
    case 2:
        d = 1.0f / (1.0f - x);
        a = -x * d;
        b = d;
        c = 0.0f;
        break;
    case 3:
        d = 1.0f / (1.0f - x);
        a = 0.0f;
        b = -x * d;
        c = d;
        break;
    case 4:
        d = 1.0f / ((1.0f - x) * (1.0f - x));
        a = d * (x * (x - 2.0f));
        b = 2.0f * d;
        c = -d;
        break;
    case 5:
        d = 1.0f / ((1.0f - x) * (1.0f - x));
        a = -4.0f * d * x;
        b = 4.0f * (1.0f + x) * d;
        c = -4.0f * d;
        break;
    case 6:
        d = 1.0f / ((1.0f - x) * (1.0f - x));
        a = 1.0f - d * (2.0f * x * x);
        b = 4.0f * x * d;
        c = -2.0f * d;
        break;
    case 0:
    default:
        a = 1.0f;
        b = 0.0f;
        c = 0.0f;
    }
    ((f32*)light)[4] = a;
    ((f32*)light)[5] = b;
    ((f32*)light)[6] = c;
}
#pragma peephole reset
#pragma fp_contract reset
#pragma opt_common_subs reset
extern "C" void fn_801DC93C(void* arg0, s32 arg1, f32 farg0, f32 farg1) {
    f32* out = (f32*)arg0;
    f32 var_f3;
    f32 var_f4;
    s32 var_r4 = arg1;

    if (farg0 < lbl_80301ED0) {
        var_r4 = 0;
    }
    if (farg1 <= lbl_80301ED0 || farg1 >= lbl_80301EE8) {
        var_r4 = 0;
    }
    switch (var_r4) {
    case 1:
        var_f4 = lbl_80301ED0;
        var_f3 = (lbl_80301EE8 - farg1) / (farg1 * farg0);
        break;
    case 2:
        var_f3 = lbl_80301EFC * (lbl_80301EE8 - farg1) / (farg1 * farg0);
        var_f4 = lbl_80301EFC * (lbl_80301EE8 - farg1) / (farg0 * (farg1 * farg0));
        break;
    case 3:
        var_f3 = lbl_80301ED0;
        var_f4 = (lbl_80301EE8 - farg1) / (farg0 * (farg1 * farg0));
        break;
    default:
    case 0:
        var_f3 = lbl_80301ED0;
        var_f4 = var_f3;
        break;
    }
    out[7] = lbl_80301EE8;
    out[8] = var_f3;
    out[9] = var_f4;
}

extern "C" void fn_801DCA0C(void* self, f32 a, f32 b, f32 c) {
    *(f32*)((u8*)self + 0x28) = a;
    *(f32*)((u8*)self + 0x2c) = b;
    *(f32*)((u8*)self + 0x30) = c;
}

extern "C" void fn_801DCA1C(void* self, f32 a, f32 b, f32 c) {
    *(f32*)((u8*)self + 0x34) = -a;
    *(f32*)((u8*)self + 0x38) = -b;
    *(f32*)((u8*)self + 0x3c) = -c;
}

extern "C" void fn_801DCA38(void* p, u32* v)
{
	*(u32*)((u8*)p + 0xc) = *v;
}

extern "C" void GXSetChanAmbColor(GXChannelID chan, GXColor color)
{
    u32 idx, reg;
    switch (chan) {
    case GX_COLOR0:
        idx = 0;
        reg = *(u32*)&color & ~0xff;
        reg = __rlwimi(reg, *(u32*)(__GXData + 0xa8), 0, 24, 31);
        break;
    case GX_COLOR1:
        idx = 1;
        reg = *(u32*)&color & ~0xff;
        reg = __rlwimi(reg, *(u32*)(__GXData + 0xac), 0, 24, 31);
        break;
    case GX_ALPHA0:
        idx = 0;
        reg = *(u32*)(__GXData + 0xa8);
        reg = __rlwimi(reg, color.a, 0, 24, 31);
        break;
    case GX_ALPHA1:
        idx = 1;
        reg = *(u32*)(__GXData + 0xac);
        reg = __rlwimi(reg, color.a, 0, 24, 31);
        break;
    case GX_COLOR0A0:
        idx = 0;
        reg = *(u32*)&color;
        break;
    case GX_COLOR1A1:
        idx = 1;
        reg = *(u32*)&color;
        break;
    default: return;
    }
    *(vu8*)0xCC008000 = 0x10;
    u8* gx = __GXData;
    *(vu32*)0xCC008000 = idx + 0x100a;
    *(vu32*)0xCC008000 = reg;
    *(u16*)(gx + 2) = 1;
    ((u32*)(gx + 0xa8))[idx] = reg;
}

extern "C" void GXSetChanMatColor(s32 channel, const u8* color) {
    s32 idx;
    u32 val;
    switch (channel) {
    case 0:
        idx = 0;
        val = (*(const u32*)color & ~0xff) | (*(u32*)(__GXData + 0xb0) & 0xff);
        break;
    case 1:
        idx = 1;
        val = (*(const u32*)color & ~0xff) | (*(u32*)(__GXData + 0xb4) & 0xff);
        break;
    case 2:
        idx = 0;
        val = __rlwimi(*(u32*)(__GXData + 0xb0), color[3], 0, 24, 31);
        break;
    case 3:
        idx = 1;
        val = color[3] | (*(u32*)(__GXData + 0xb4) & ~0xff);
        break;
    case 4:
        val = *(const u32*)color;
        idx = 0;
        break;
    case 5:
        val = *(const u32*)color;
        idx = 1;
        break;
    default:
        return;
    }
    *(vu8*)0xCC008000 = 0x10;
    u8* gx = __GXData;
    *(vu32*)0xCC008000 = idx + 0x100c;
    *(vu32*)0xCC008000 = val;
    *(u16*)(gx + 2) = 1;
    ((u32*)(gx + 0xb0))[idx] = val;
}

extern "C" void GXSetNumChans(u8 count)
{
    u8* gx = __GXData;
    *(u32*)(gx + 0x204) = __rlwimi(*(u32*)(gx + 0x204), count, 4, 25, 27);
    *(vu8*)0xCC008000 = 0x10;
    *(vu32*)0xCC008000 = 0x1009;
    *(vu32*)0xCC008000 = count;
    *(u32*)(gx + 0x5ac) |= 4;
}

extern "C" void GXSetChanCtrl(GXChannelID chan, GXBool enable, GXColorSrc amb, GXColorSrc mat, u32 mask, GXDiffuseFn diff, GXAttnFn attn)
{
    u32 idx = chan & 3;
    u32 reg = __rlwimi(0, enable, 1, 30, 30);
    reg = __rlwimi(reg, mat, 0, 31, 31);
    reg = __rlwimi(reg, amb, 6, 25, 25);
    if (attn == GX_AF_SPEC) diff = GX_DF_NONE;
    reg = __rlwimi(reg, diff, 7, 23, 24);
    reg = __rlwimi(reg, (2u - attn) > 0u, 9, 22, 22);
    reg = __rlwimi(reg, (0u - attn) > 0u, 10, 21, 21);
    reg = __rlwimi(reg & ~0x3c, mask, 2, 26, 29);
    reg = __rlwimi(reg & ~0x7800, mask, 7, 17, 20);
    *(vu8*)0xCC008000 = 0x10;
    *(vu32*)0xCC008000 = idx + 0x100e;
    *(vu32*)0xCC008000 = reg;
    if (chan == 4) {
        *(vu8*)0xCC008000 = 0x10;
        *(vu32*)0xCC008000 = 0x1010;
        *(vu32*)0xCC008000 = reg;
    } else if (chan == 5) {
        *(vu8*)0xCC008000 = 0x10;
        *(vu32*)0xCC008000 = 0x1011;
        *(vu32*)0xCC008000 = reg;
    }
    *(u16*)(__GXData + 2) = 1;
}

extern "C" u32 fn_801DCD94(u16 width, u16 height, u32 format, GXBool mipmap, u8 max_lod)
{
	int widthTiles, heightTiles, tileSize, bufferSize, numX, numY, i;

	switch (format) {
    case 0: case 8: case 14: case 32: case 48:
        widthTiles = 3; heightTiles = 3; break;
    case 1: case 2: case 9: case 17: case 33: case 34: case 39: case 40: case 41: case 57: case 58:
        widthTiles = 3; heightTiles = 2; break;
    case 3: case 4: case 5: case 6: case 10: case 19: case 22: case 35: case 43: case 44: case 60:
        widthTiles = 2; heightTiles = 2; break;
    default:
        widthTiles = heightTiles = 0; break;
    }


	if (format == GX_TF_RGBA8 || format == GX_TF_Z24X8) {
		tileSize = 0x40;
	} else {
		tileSize = 0x20;
	}

	if (mipmap == GX_TRUE) {

		bufferSize = 0;

		for (i = 0; i < max_lod; i++) {
			numX = ((width + (1 << widthTiles) - 1) >> widthTiles);
			numY = ((height + (1 << heightTiles) - 1) >> heightTiles);

			bufferSize += numX * numY * tileSize;
			if (width == 1 && height == 1) {
				break;
			}

			width  = (width >= 2) ? (width >>= 2) : 1;
			height = (height >= 2) ? (height >>= 2) : 1;
		}

	} else {
		numX       = ((width + (1 << widthTiles) - 1) >> widthTiles);
		numY       = ((height + (1 << heightTiles) - 1) >> heightTiles);
		bufferSize = numX * numY * tileSize;
	}

	return bufferSize;
}

extern "C" void __GetImageTileCount(GXTexFmt format, u16 width, u16 height, u32* xTiles, u32* yTiles, u32* planes)
{
    int xShift, yShift;
    switch (format) {
    case GX_TF_I4: case GX_TF_C4: case GX_TF_CMPR: case GX_CTF_R4: case GX_CTF_Z4:
        xShift = 3; yShift = 3; break;
    case GX_TF_I8: case GX_TF_IA4: case GX_TF_C8: case GX_TF_Z8:
    case GX_CTF_RA4: case GX_CTF_A8: case GX_CTF_R8: case GX_CTF_G8:
    case GX_CTF_B8: case GX_CTF_Z8M: case GX_CTF_Z8L:
        xShift = 3; yShift = 2; break;
    case GX_TF_IA8: case GX_TF_RGB565: case GX_TF_RGB5A3: case GX_TF_RGBA8:
    case GX_TF_C14X2: case GX_TF_Z16: case GX_TF_Z24X8: case GX_CTF_RA8:
    case GX_CTF_RG8: case GX_CTF_GB8: case GX_CTF_Z16L:
        xShift = 2; yShift = 2; break;
    default: xShift = yShift = 0;
    }
    if (!width) width = 1;
    if (!height) height = 1;
    int tileWidth = 1 << xShift;
    int tileHeight = 1 << yShift;
    *xTiles = (tileWidth - 1 + width) >> xShift;
    *yTiles = (tileHeight - 1 + height) >> yShift;
    int wide = 1;
    if (format != GX_TF_RGBA8 && format != GX_TF_Z24X8) wide = 0;
    if (wide) {
        *planes = 2;
    } else {
        *planes = 1;
    }
}

#pragma scheduling 603
#pragma fp_contract off
extern "C" void GXInitTexObj(GXTexObj* obj, void* imagePtr, u16 width, u16 height, GXTexFmt format, GXTexWrapMode sWrap, GXTexWrapMode tWrap, GXBool useMIPmap) {
    struct GXTexObjPrivLocal {
        u32 mode0;
        u32 mode1;
        u32 image0;
        u32 image3;
        void* userData;
        GXTexFmt format;
        u32 tlutName;
        u16 loadCount;
        u8 loadFormat;
        u8 flags;
    };
    u32 imageBase;
    u16 b, a;

    GXTexObjPrivLocal* internal = (GXTexObjPrivLocal*)obj;
    memset(internal, 0, sizeof(*internal));

    GX_SET_REG(internal->mode0, sWrap, 30, 31);
    GX_SET_REG(internal->mode0, tWrap, 28, 29);
    GX_SET_REG(internal->mode0, 1, 27, 27);

    if (useMIPmap) {
        u32 maxDimSize;
        internal->flags |= 1;
        if ((u32)(format - 8) <= 2) {
            GX_SET_REG(internal->mode0, 5, 24, 26);
        } else {
            GX_SET_REG(internal->mode0, 6, 24, 26);
        }

        maxDimSize = width > height ? 31 - __cntlzw(width) : 31 - __cntlzw(height);

        GX_SET_REG(internal->mode1, (maxDimSize) * 16.0f, 16, 23);
    } else {
        GX_SET_REG(internal->mode0, 4, 24, 26);
    }

    internal->format = format;
    GX_SET_REG(internal->image0, width - 1, 22, 31);
    GX_SET_REG(internal->image0, height - 1, 12, 21);

    GX_SET_REG(internal->image0, format & 0xf, 8, 11);
    imageBase = (u32)imagePtr >> 5;
    GX_SET_REG(internal->image3, imageBase, 11, 31);

    switch (format & 0xf) {
    case 0:
    case 8:
        internal->loadFormat = 1;
        a = 3;
        b = 3;
        break;
    case 1:
    case 2:
    case 9:
        internal->loadFormat = 2;
        a = 3;
        b = 2;
        break;
    case 3:
    case 4:
    case 5:
    case 10:
        internal->loadFormat = 2;
        a = 2;
        b = 2;
        break;
    case 6:
        internal->loadFormat = 3;
        a = 2;
        b = 2;
        break;
    case 0xe:
        internal->loadFormat = 0;
        a = 3;
        b = 3;
        break;
    default:
        internal->loadFormat = 2;
        a = 2;
        b = 2;
        break;
    }

    internal->loadCount = (GET_TILE_COUNT(width, a) * GET_TILE_COUNT(height, b)) & 0x7fff;

    internal->flags |= 2;
}
#pragma fp_contract reset
#pragma scheduling reset
extern "C" void fn_801DCAC0(s32 arg0, void* arg1) {
    s32 idx;
    u32 val;

    switch (arg0) {
    case 0:
        idx = 0;
        val = (*(u32*)arg1 & ~0xff) | (*(u32*)(__GXData + 0xa8) & 0xff);
        break;
    case 1:
        idx = 1;
        val = (*(u32*)arg1 & ~0xff) | (*(u32*)(__GXData + 0xac) & 0xff);
        break;
    case 2:
        idx = 0;
        val = (*(u32*)(__GXData + 0xa8) & ~0xff) | ((u8*)arg1)[3];
        break;
    case 3:
        idx = 1;
        val = (*(u32*)(__GXData + 0xac) & ~0xff) | ((u8*)arg1)[3];
        break;
    case 4:
        idx = 0;
        val = *(u32*)arg1;
        break;
    case 5:
        idx = 1;
        val = *(u32*)arg1;
        break;
    default:
        return;
    }

    *(u8*)0xCC008000 = 0x10;
    *(u32*)0xCC008000 = idx + 0x100a;
    *(u32*)0xCC008000 = val;
    *(u16*)(__GXData + 2) = 1;
    *(u32*)(__GXData + 0xa8 + idx * 4) = val;
}

extern "C" void fn_801DCBB0(s32 arg0, void* arg1) {
    u8* gx;
    u32 val;
    s32 idx;
    u8* a = (u8*)arg1;

    switch (arg0) {
    case 0:
        idx = 0;
        val = (*(u32*)arg1 & ~0xff) | (*(u32*)(__GXData + 0xb0) & 0xff);
        break;
    case 1:
        idx = 1;
        val = (*(u32*)arg1 & ~0xff) | (*(u32*)(__GXData + 0xb4) & 0xff);
        break;
    case 2:
        idx = 0;
        val = (*(u32*)(__GXData + 0xb0) & ~0xff) | a[3];
        break;
    case 3:
        idx = 1;
        val = (*(u32*)(__GXData + 0xb4) & ~0xff) | a[3];
        break;
    case 4:
        val = *(u32*)arg1;
        idx = 0;
        break;
    case 5:
        val = *(u32*)arg1;
        idx = 1;
        break;
    default:
        return;
    }
    *(vu8*)0xCC008000 = 0x10;
    *(vu32*)0xCC008000 = idx + 0x100c;
    *(vu32*)0xCC008000 = val;
    gx = __GXData;
    *(u16*)(gx + 2) = 1;
    *(u32*)(gx + idx * 4 + 0xb0) = val;
}

extern "C" void fn_801DCCA0(u8 v)
{
    u8* gx = __GXData;
    *(u32*)&gx[0x204] = (*(u32*)&gx[0x204] & ~0x70) | ((u32)v << 4);
    *(volatile u8*)0xCC008000 = 0x10;
    *(volatile u32*)0xCC008000 = 0x1009;
    *(volatile u32*)0xCC008000 = v;
    *(u32*)&gx[0x5ac] |= 4;
}

extern "C" void fn_801DCCDC(s32 chan, u8 enable, s32 amb_src, s32 mat_src, u32 light_mask, s32 diff_fn, s32 attn_fn)
{
    u32 reg;
    u32 idx;

    reg = 0;
    reg = __rlwimi(reg, enable, 1, 30, 30);
    reg = __rlwimi(reg, mat_src, 0, 31, 31);
    reg = __rlwimi(reg, amb_src, 6, 25, 25);
    if (attn_fn == 0) {
        diff_fn = 0;
    }
    idx = chan & 3;
    reg = __rlwimi(reg, diff_fn, 7, 23, 24);
    reg = __rlwimi(reg, attn_fn != 2 ? 1 : 0, 9, 22, 22);
    reg = __rlwimi(reg, attn_fn != 0 ? 1 : 0, 10, 21, 21);
    reg = (reg & ~0x3C) | ((light_mask & 0xF) << 2);
    reg = (reg & ~0x7800) | (((light_mask >> 4) & 0xF) << 11);
    *(volatile u8*)0xCC008000 = 0x10;
    *(volatile u32*)0xCC008000 = idx + 0x100e;
    *(volatile u32*)0xCC008000 = reg;
    if (chan == 4) {
        *(volatile u8*)0xCC008000 = 0x10;
        *(volatile u32*)0xCC008000 = 0x1010;
        *(volatile u32*)0xCC008000 = reg;
    } else if (chan == 5) {
        *(volatile u8*)0xCC008000 = 0x10;
        *(volatile u32*)0xCC008000 = 0x1011;
        *(volatile u32*)0xCC008000 = reg;
    }
    *(u16*)&__GXData[2] = 1;
}

extern "C" void fn_801DCEF0(s32 param_1, u16 param_2, u16 param_3, s32* param_4, s32* param_5, s32* param_6) {
    u32 shiftX;
    u32 shiftY;
    BOOL bVar1;

    switch (param_1) {
    case 0:
    case 8:
    case 14:
        shiftX = 3;
        shiftY = 3;
        break;
    case 1:
    case 2:
    case 9:
    case 17:
        shiftX = 3;
        shiftY = 2;
        break;
    case 3:
    case 4:
    case 5:
    case 6:
    case 10:
    case 19:
    case 22:
        shiftX = 2;
        shiftY = 2;
        break;
    case 0x3c:
    default:
        shiftY = 0;
        shiftX = 0;
        break;
    }
    if (param_2 == 0) {
        param_2 = 1;
    }
    if (param_3 == 0) {
        param_3 = 1;
    }
    *param_4 = (s32)(param_2 + ((1 << shiftX) - 1)) >> shiftX;
    *param_5 = (s32)(param_3 + ((1 << shiftY) - 1)) >> shiftY;
    bVar1 = 1;
    if (param_1 != 6 && param_1 != 0x16) {
        bVar1 = 0;
    }
    if (bVar1) {
        *param_6 = 2;
    } else {
        *param_6 = 1;
    }
}

#pragma dummy
extern "C" void fn_801DCFB8(void* a, void* b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
extern f32 lbl_80301F00;
extern f32 lbl_80301F10;
extern f32 lbl_80301F14;
extern f32 lbl_80301F18;
extern f32 lbl_80301F1C;
extern f32 lbl_80301F20;
extern f32 lbl_80301F24;

extern "C" void fn_801DD204(u8* param_1, void* a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 val) {
    fn_801DCFB8(param_1, a, b, c, d, e, f, g);
    param_1[0x1f] &= ~2;
    *(s32*)(param_1 + 0x18) = val;
}

extern u8 lbl_802FEA90[6];
extern "C" void fn_801DD24C(volatile u32* obj, s32 min_filt, s32 mag_filt, f32 min_lod, f32 max_lod, f32 lod_bias, u8 bias_clamp, u8 do_edge_lod, s32 max_aniso) {
    u32 min_reg;
    u32 max_reg;

    if (lod_bias < lbl_80301F10) {
        lod_bias = lbl_80301F10;
    } else if (lod_bias >= lbl_80301F14) {
        lod_bias = lbl_80301F18;
    }
    obj[0] = __rlwimi(obj[0], (s32)(lbl_80301F1C * lod_bias), 9, 15, 22);
    switch (mag_filt) {
    case 1:
        mag_filt = 1;
        break;
    default:
        mag_filt = 0;
        break;
    }
    obj[0] = __rlwimi(obj[0], mag_filt, 4, 27, 27);
    obj[0] = __rlwimi(obj[0], lbl_802FEA90[min_filt], 5, 24, 26);
    switch (do_edge_lod) {
    default:
        min_filt = 0;
        break;
    case 0:
        min_filt = 1;
        break;
    }
    obj[0] = __rlwimi(obj[0], min_filt, 8, 23, 23);
    obj[0] = __rlwimi(obj[0], 0, 17, 14, 14);
    obj[0] = __rlwimi(obj[0], 0, 18, 13, 13);
    obj[0] = __rlwimi(obj[0], max_aniso, 19, 11, 12);
    obj[0] = __rlwimi(obj[0], bias_clamp, 21, 10, 10);
    if (min_lod < *(volatile f32*)&lbl_80301F20) {
        min_lod = lbl_80301F20;
    } else if (min_lod > lbl_80301F24) {
        min_lod = lbl_80301F24;
    }
    min_reg = (s32)(lbl_80301F00 * min_lod);
    if (max_lod < *(volatile f32*)&lbl_80301F20) {
        max_lod = lbl_80301F20;
    } else if (max_lod > lbl_80301F24) {
        max_lod = lbl_80301F24;
    }
    max_reg = (s32)(lbl_80301F00 * max_lod);
    obj[1] = __rlwimi(obj[1], min_reg, 0, 24, 31);
    obj[1] = __rlwimi(obj[1], max_reg, 8, 16, 23);
}

extern "C" s32 fn_801DD3B0(u32* param_1) {
    return (param_1[2] & 0x3ff) + 1;
}

extern "C" s32 fn_801DD3C0(u32* param_1) {
    return ((param_1[2] >> 10) & 0x3ff) + 1;
}

extern "C" u32 GXGetTexObjFmt(u8* p)
{
	return *(u32*)(p + 0x14);
}

#pragma dont_inline reset
extern "C" uint fn_801DD3D8(uint *param_1)
{
  return *param_1 & 3;
}

extern "C" uint fn_801DD3E4(uint *param_1)
{
  return *param_1 >> 2 & 3;
}

extern "C" uint GXGetTexObjMipMap(int param_1)
{
  u8 val = *(u8*)(param_1 + 0x1f);
  u32 tmp = (val & 1) - 1;
  u32 cnt = __cntlzw(tmp);
  return (cnt >> 5) & 0xFF;
}

extern "C" u32 fn_801DD408(int param_1)
{
    return *(u32*)(param_1 + 0x18);
}

extern u8 lbl_802FEA58[8];
extern u8 lbl_802FEA60[8];
extern u8 lbl_802FEA68[8];
extern u8 lbl_802FEA70[8];
extern u8 lbl_802FEA78[8];
extern u8 lbl_802FEA80[8];
extern u8 lbl_802FEA88[8];
extern "C" void fn_801DD410(void* a, void* b, u32 id) {
    u32* obj = (u32*)a;
    u32* region = (u32*)b;
    u32* tlut;
    u8* gx;
    u8* unit;

    obj[0] = __rlwimi(obj[0], lbl_802FEA58[id], 24, 0, 7);
    obj[1] = __rlwimi(obj[1], lbl_802FEA60[id], 24, 0, 7);
    obj[2] = __rlwimi(obj[2], lbl_802FEA68[id], 24, 0, 7);
    region[0] = __rlwimi(region[0], lbl_802FEA70[id], 24, 0, 7);
    region[1] = __rlwimi(region[1], lbl_802FEA78[id], 24, 0, 7);
    obj[3] = __rlwimi(obj[3], lbl_802FEA80[id], 24, 0, 7);

    *(volatile u8*)0xCC008000 = 0x61;
    *(volatile u32*)0xCC008000 = obj[0];
    *(volatile u8*)0xCC008000 = 0x61;
    *(volatile u32*)0xCC008000 = obj[1];
    *(volatile u8*)0xCC008000 = 0x61;
    *(volatile u32*)0xCC008000 = obj[2];
    *(volatile u8*)0xCC008000 = 0x61;
    *(volatile u32*)0xCC008000 = region[0];
    *(volatile u8*)0xCC008000 = 0x61;
    *(volatile u32*)0xCC008000 = region[1];
    *(volatile u8*)0xCC008000 = 0x61;
    *(volatile u32*)0xCC008000 = obj[3];

    if (!(((u8*)obj)[0x1f] & 2)) {
        tlut = (*(u32* (**)(u32))(__GXData + 0x4cc))(obj[6]);
        tlut[1] = __rlwimi(tlut[1], lbl_802FEA88[id], 24, 0, 7);
        *(volatile u8*)0xCC008000 = 0x61;
        *(volatile u32*)0xCC008000 = tlut[1];
    }

    gx = __GXData;
    unit = gx + id * 4;
    *(u32*)(unit + 0x514) = obj[2];
    *(u32*)(unit + 0x534) = obj[0];
    *(u32*)(gx + 0x5ac) |= 1;
    *(u16*)(gx + 2) = 0;
}

extern "C" void GXLoadTexObj(void* obj, GXTexMapID id)
{
    typedef void* (*RegionCallback)(const void*, GXTexMapID);
    RegionCallback& callback = *(RegionCallback*)(__GXData + 0x4C8);
    fn_801DD410(obj, callback(obj, id), id);
}

extern "C" void fn_801DD58C(void* a, u32 b)
{
	void* r = (*(void* (**)(void))(__GXData + 0x4c8))();
	fn_801DD410(a, r, b);
}

extern "C" void fn_801DD5E0(u32* p, u32 a, u32 b, u16 c)
{
	p[0] = 0;
	p[0] = __rlwimi(p[0], b, 10, 20, 21);
	p[1] = __rlwimi(p[1], a, 27, 11, 31);
	p[1] = __rlwimi(p[1], 0x64, 24, 0, 7);
	*(u16*)(p + 2) = c;
}

extern "C" void fn_801DD410(void* a, void* b, u32 c);
extern "C" void __GXFlushTextureState(void);
extern "C" void fn_801DD618(u32* p, u32 id)
{
	u32* r = (*(u32* (**)(u32))(__GXData + 0x4cc))(id);
	__GXFlushTextureState();
	*(volatile u8*)0xCC008000 = 0x61;
	*(volatile u32*)0xCC008000 = p[1];
	*(volatile u8*)0xCC008000 = 0x61;
	*(volatile u32*)0xCC008000 = r[0];
	__GXFlushTextureState();
	p[0] = __rlwimi(p[0], r[0], 0, 22, 31);
	r[1] = p[0];
	r[2] = p[1];
	r[3] = p[2];
}

extern "C" void GXInitTexCacheRegion(void* region, u8 is32bMIPmap, u32 memEven, s32 sizeEven, u32 memOdd, s32 sizeOdd)
{
    s32 var_r9;
    u32* reg = (u32*)region;
    u8* bytes = (u8*)region;

    switch (sizeEven) {
    case 0:
        var_r9 = 3;
        break;
    case 1:
        var_r9 = 4;
        break;
    case 2:
        var_r9 = 5;
        break;
    }
    reg[0] = 0;
    reg[0] = __rlwimi(reg[0], memEven >> 5, 0, 17, 31);
    reg[0] = __rlwimi(reg[0], var_r9, 15, 14, 16);
    reg[0] = __rlwimi(reg[0], var_r9, 18, 11, 13);
    reg[0] = __rlwimi(reg[0], 0, 21, 10, 10);
    switch (sizeOdd) {
    case 0:
        var_r9 = 3;
        break;
    case 1:
        var_r9 = 4;
        break;
    case 2:
        var_r9 = 5;
        break;
    case 3:
        var_r9 = 0;
        break;
    }
    reg[1] = 0;
    reg[1] = __rlwimi(reg[1], memOdd >> 5, 27, 17, 31);
    reg[1] = __rlwimi(reg[1], var_r9, 15, 14, 16);
    reg[1] = __rlwimi(reg[1], var_r9, 18, 11, 13);
    bytes[0xC] = is32bMIPmap;
    bytes[0xD] = 1;
}

extern "C" void GXInitTlutRegion(u32* p, u32 a, u32 b) {
    *p = 0;
    *p = __rlwimi(*p, a - 0x80000, 23, 22, 31);
    *p = __rlwimi(*p, b, 10, 11, 21);
    *p = __rlwimi(*p, 0x65, 24, 0, 7);
}

extern "C" void GXInvalidateTexAll(void)
{
    __GXFlushTextureState();
    *(volatile u8*)0xCC008000 = 0x61;
    *(volatile u32*)0xCC008000 = 0x66001000;
    *(volatile u8*)0xCC008000 = 0x61;
    *(volatile u32*)0xCC008000 = 0x66001100;
    __GXFlushTextureState();
}

extern "C" void* GXSetTexRegionCallback(void* callback)
{
    void* volatile& slot = *(void* volatile*)(__GXData + 0x4C8);
    void* old = slot;
    slot = callback;
    return old;
}

extern "C" void* GXSetTlutRegionCallback(void* callback)
{
    void* volatile& slot = *(void* volatile*)(__GXData + 0x4CC);
    void* old = slot;
    slot = callback;
    return old;
}

extern "C" void fn_801DD7DC(void) {
    u32 hi = 0x66000000;
    __GXFlushTextureState();
    *(volatile u8*)0xCC008000 = 0x61;
    *(volatile u32*)0xCC008000 = hi + 0x1000;
    *(volatile u8*)0xCC008000 = 0x61;
    *(volatile u32*)0xCC008000 = hi + 0x1100;
    __GXFlushTextureState();
}

extern "C" u32 fn_801DD824(u32 param_1) {
    u8* p = __GXData;
    u32 old = *(u32*)(p += 0x4c8);
    *(u32*)p = param_1;
    return old;
}

extern "C" u32 fn_801DD838(u32 param_1) {
    u32* p = (u32*)__GXData;
    u32 old = *(p += 0x4cc / 4);
    *p = param_1;
    return old;
}

extern "C" void fn_801DD84C(u32 param_1, u32 param_2, s32 param_3, s32 param_4) {
    u8* gx = __GXData;
    *(u32*)(gx + 0x594) = (*(u32*)(gx + 0x594) & ~(1 << param_1)) | ((param_2 & 0xff) << param_1);
    if ((param_2 & 0xff) == 0) {
        return;
    }
    u8* b = gx + param_1 * 4;
    *(u32*)(b + 0xb8) = ((param_3 - 1) & 0xffff) | (*(u32*)(b + 0xb8) & 0xffff0000);
    *(u32*)(b + 0xd8) = ((param_4 - 1) & 0xffff) | (*(u32*)(b + 0xd8) & 0xffff0000);
    *(volatile u8*)0xCC008000 = 0x61;
    *(volatile u32*)0xCC008000 = *(u32*)(b + 0xb8);
    *(volatile u8*)0xCC008000 = 0x61;
    *(volatile u32*)0xCC008000 = *(u32*)(b + 0xd8);
    *(u16*)(gx + 2) = 0;
}

extern "C" void fn_801DD8C8(s32 param_1, s32 param_2) {
    u8* gx = __GXData;
    u8* a = gx + param_1 * 4;
    u8* b = gx + param_2 * 4;
    u32 v = *(u32*)(a + 0x514);
    *(u32*)(b + 0xb8) = (v & 0x3ff) | (*(u32*)(b + 0xb8) & 0xffff0000);
    *(u32*)(b + 0xd8) = ((v >> 10) & 0x3ff) | (*(u32*)(b + 0xd8) & 0xffff0000);
    u32 w = *(u32*)(a + 0x534);
    *(u32*)(b + 0xb8) = (((w & 3) == 1) << 16) | (*(u32*)(b + 0xb8) & 0xfffeffff);
    *(u32*)(b + 0xd8) = ((((w >> 2) & 3) == 1) << 16) | (*(u32*)(b + 0xd8) & 0xfffeffff);
    *(volatile u8*)0xCC008000 = 0x61;
    *(volatile u32*)0xCC008000 = *(u32*)(b + 0xb8);
    *(volatile u8*)0xCC008000 = 0x61;
    *(volatile u32*)0xCC008000 = *(u32*)(b + 0xd8);
    *(u16*)(gx + 2) = 0;
}

extern "C" void __GXSetSUTexRegs(void) {
    u32 i;
    u32 nTev;
    u32 map;
    s32 coord;
    s32 nInd;
    if (*(u32*)(__GXData + 0x594) == 0xFF) return;
    nTev = ((*(u32*)(__GXData + 0x204) >> 10) & 15) + 1;
    nInd = (*(u32*)(__GXData + 0x204) >> 16) & 7;
    for (i = 0; i < nInd; i++) {
        switch ((int)i) {
        case 0:
            map = (*(u32*)(__GXData + 0x120) >> 0) & 7;
            coord = (*(u32*)(__GXData + 0x120) >> 3) & 7;
            break;
        case 1:
            map = (*(u32*)(__GXData + 0x120) >> 6) & 7;
            coord = (*(u32*)(__GXData + 0x120) >> 9) & 7;
            break;
        case 2:
            map = (*(u32*)(__GXData + 0x120) >> 12) & 7;
            coord = (*(u32*)(__GXData + 0x120) >> 15) & 7;
            break;
        case 3:
            map = (*(u32*)(__GXData + 0x120) >> 18) & 7;
            coord = (*(u32*)(__GXData + 0x120) >> 21) & 7;
            break;
        }
        if (!(*(u32*)(__GXData + 0x594) & (1 << coord))) {
            fn_801DD8C8(map, coord);
        }
    }
    for (i = 0; i < nTev; i++) {
        map = *(u32*)(__GXData + (0x554 + i * 4)) & ~0x100;
        u32* ref = (u32*)(__GXData + (0x100 + (i >> 1) * 4));
        coord = (i & 1) ? (*ref >> 15) & 7 : (*ref >> 3) & 7;
        if (map != 0xFF && !(*(u32*)(__GXData + 0x594) & (1 << coord)) &&
            (*(u32*)(__GXData + 0x598) & (1 << i))) {
            fn_801DD8C8(map, coord);
        }
    }
}

#pragma push
#pragma scheduling 603
extern "C" void __GXSetTmemConfig(s32 config) {
    volatile u32 pad[2];
    switch (config) {
    case 2:
        GX_BP_LOAD_REG(0x8C0D8000);
        GX_BP_LOAD_REG(0x900DC000);
        GX_BP_LOAD_REG(0x8D0D8800);
        GX_BP_LOAD_REG(0x910DC800);
        GX_BP_LOAD_REG(0x8E0D9000);
        GX_BP_LOAD_REG(0x920DD000);
        GX_BP_LOAD_REG(0x8F0D9800);
        GX_BP_LOAD_REG(0x930DD800);
        GX_BP_LOAD_REG(0xAC0DA000);
        GX_BP_LOAD_REG(0xB00DC400);
        GX_BP_LOAD_REG(0xAD0DA800);
        GX_BP_LOAD_REG(0xB10DCC00);
        GX_BP_LOAD_REG(0xAE0DB000);
        GX_BP_LOAD_REG(0xB20DD400);
        GX_BP_LOAD_REG(0xAF0DB800);
        GX_BP_LOAD_REG(0xB30DDC00);
        break;
    case 1:
        GX_BP_LOAD_REG(0x8C0D8000);
        GX_BP_LOAD_REG(0x900DC000);
        GX_BP_LOAD_REG(0x8D0D8800);
        GX_BP_LOAD_REG(0x910DC800);
        GX_BP_LOAD_REG(0x8E0D9000);
        GX_BP_LOAD_REG(0x920DD000);
        GX_BP_LOAD_REG(0x8F0D9800);
        GX_BP_LOAD_REG(0x930DD800);
        GX_BP_LOAD_REG(0xAC0DA000);
        GX_BP_LOAD_REG(0xB00DE000);
        GX_BP_LOAD_REG(0xAD0DA800);
        GX_BP_LOAD_REG(0xB10DE800);
        GX_BP_LOAD_REG(0xAE0DB000);
        GX_BP_LOAD_REG(0xB20DF000);
        GX_BP_LOAD_REG(0xAF0DB800);
        GX_BP_LOAD_REG(0xB30DF800);
        break;
    case 0:
    default:
        GX_BP_LOAD_REG(0x8C0D8000);
        GX_BP_LOAD_REG(0x900DC000);
        GX_BP_LOAD_REG(0x8D0D8400);
        GX_BP_LOAD_REG(0x910DC400);
        GX_BP_LOAD_REG(0x8E0D8800);
        GX_BP_LOAD_REG(0x920DC800);
        GX_BP_LOAD_REG(0x8F0D8C00);
        GX_BP_LOAD_REG(0x930DCC00);
        GX_BP_LOAD_REG(0xAC0D9000);
        GX_BP_LOAD_REG(0xB00DD000);
        GX_BP_LOAD_REG(0xAD0D9400);
        GX_BP_LOAD_REG(0xB10DD400);
        GX_BP_LOAD_REG(0xAE0D9800);
        GX_BP_LOAD_REG(0xB20DD800);
        GX_BP_LOAD_REG(0xAF0D9C00);
        GX_BP_LOAD_REG(0xB30DDC00);
        break;
    }
}
#pragma pop
extern "C" void fn_801DDE38(int param_1, u32 param_2, u32 param_3, u32 param_4, u32 param_5, u32 param_6, u32 param_7, u32 param_8, u8 param_9, u32 param_10) {
    u32 r0 = 0;
    r0 = __rlwimi(r0, param_2, 0, 30, 31);
    u32 r11 = r0;
    r11 = __rlwimi(r11, param_3, 2, 28, 29);
    r11 = __rlwimi(r11, param_4, 4, 25, 27);
    r11 = __rlwimi(r11, param_10, 7, 23, 24);
    r11 = __rlwimi(r11, param_5, 9, 19, 22);
    r11 = __rlwimi(r11, param_6, 13, 16, 18);
    r11 = __rlwimi(r11, param_7, 16, 13, 15);
    r11 = __rlwimi(r11, param_9, 19, 12, 12);
    *(volatile u8*)0xCC008000 = 0x61;
    r11 = __rlwimi(r11, param_8, 20, 11, 11);
    r11 = __rlwimi(r11, param_1 + 0x10, 24, 0, 7);
    *(volatile u32*)0xCC008000 = r11;
    *(u16*)(__GXData + 2) = 0;
}

extern "C" void fn_801DDEA4(GXIndTexMtxID id, const Mtx23 mtx, s8 scale_exp)
{
	u32 val;
	u32 field;
	f32 mtx2[6];

	// scale_exp range is -17..46
	// we need it in range 0..63
	scale_exp += 17;

	switch (id) {
	case GX_ITM_0:
	case GX_ITM_1:
	case GX_ITM_2:
		val = id - 1;
		break;
	case GX_ITM_S0:
	case GX_ITM_S1:
	case GX_ITM_S2:
		val = id - 5;
		break;
	case GX_ITM_T0:
	case GX_ITM_T1:
	case GX_ITM_T2:
		val = id - 9;
		break;
	default:
		val = 0;
	}

	field = 0;
	GX_SET_REG(field, 1024.0f * mtx[0][0], 21, 31);
	GX_SET_REG(field, 1024.0f * mtx[1][0], 10, 20);
	GX_SET_REG(field, (scale_exp >> 0) & 3, 8, 9);
	GX_SET_REG(field, val * 3 + 6, 0, 7);
	GX_BP_LOAD_REG(field);

	field = 0;
	GX_SET_REG(field, 1024.0f * mtx[0][1], 21, 31);
	GX_SET_REG(field, 1024.0f * mtx[1][1], 10, 20);
	GX_SET_REG(field, (scale_exp >> 2) & 3, 8, 9);
	GX_SET_REG(field, val * 3 + 7, 0, 7);
	GX_BP_LOAD_REG(field);

	field = 0;
	GX_SET_REG(field, 1024.0f * mtx[0][2], 21, 31);
	GX_SET_REG(field, 1024.0f * mtx[1][2], 10, 20);
	GX_SET_REG(field, (scale_exp >> 4) & 3, 8, 9);
	GX_SET_REG(field, val * 3 + 8, 0, 7);
	GX_BP_LOAD_REG(field);

	*(u16*)(__GXData + 2) = 0;
}

extern "C" void GXSetIndTexCoordScale(s32 stage, u32 scaleS, u32 scaleT) {
    switch (stage) {
    case 0: {
        typedef union { u8 u8; u32 u32; } Pipe;
        u8* gx = __GXData;
        *(u32*)(gx + 0x128) = __rlwimi(*(u32*)(gx + 0x128), scaleS, 0, 28, 31);
        *(u32*)(gx + 0x128) = __rlwimi(*(u32*)(gx + 0x128), scaleT, 4, 24, 27);
        *(u32*)(gx + 0x128) = __rlwimi(*(u32*)(gx + 0x128), 0x25, 24, 0, 7);
        ((volatile Pipe*)0xCC008000)->u8 = 0x61;
        ((volatile Pipe*)0xCC008000)->u32 = *(u32*)(gx + 0x128);
        break;
    }
    case 1: {
        u8* gx = __GXData;
        *(u32*)(gx + 0x128) = __rlwimi(*(u32*)(gx + 0x128), scaleS, 8, 20, 23);
        *(u32*)(gx + 0x128) = __rlwimi(*(u32*)(gx + 0x128), scaleT, 12, 16, 19);
        *(u32*)(gx + 0x128) = __rlwimi(*(u32*)(gx + 0x128), 0x25, 24, 0, 7);
        *(u8*)0xCC008000 = 0x61;
        *(u32*)0xCC008000 = *(u32*)(gx + 0x128);
        break;
    }
    case 2: {
        u8* gx = __GXData;
        *(u32*)(gx + 0x12C) = __rlwimi(*(u32*)(gx + 0x12C), scaleS, 0, 28, 31);
        *(u32*)(gx + 0x12C) = __rlwimi(*(u32*)(gx + 0x12C), scaleT, 4, 24, 27);
        *(u32*)(gx + 0x12C) = __rlwimi(*(u32*)(gx + 0x12C), 0x26, 24, 0, 7);
        *(u8*)0xCC008000 = 0x61;
        *(u32*)0xCC008000 = *(u32*)(gx + 0x12C);
        break;
    }
    case 3: {
        u8* gx = __GXData;
        *(u32*)(gx + 0x12C) = __rlwimi(*(u32*)(gx + 0x12C), scaleS, 8, 20, 23);
        *(u32*)(gx + 0x12C) = __rlwimi(*(u32*)(gx + 0x12C), scaleT, 12, 16, 19);
        *(u32*)(gx + 0x12C) = __rlwimi(*(u32*)(gx + 0x12C), 0x26, 24, 0, 7);
        *(u8*)0xCC008000 = 0x61;
        *(u32*)0xCC008000 = *(u32*)(gx + 0x12C);
        break;
    }
    }
    *(u16*)(__GXData + 2) = 0;
}

extern "C" void fn_801DE160(s32 arg0, s32 arg1, s32 arg2) {
    u8* gx;
    u8* p;
    s32 r4 = arg1;
    s32 r5 = arg2;

    if (r5 == 0xFF) {
        r5 = 0;
    }
    if (r4 == 0xFF) {
        r4 = 0;
    }
    switch (arg0) {
    case 0:
        gx = __GXData;
        *(u32*)(gx + 0x120) = (r5 & 0x7) | (*(u32*)(gx + 0x120) & ~0x7);
        *(u32*)(gx + 0x120) = (*(u32*)(gx + 0x120) & ~0x38) | ((r4 << 3) & 0x38);
        break;
    case 1:
        gx = __GXData;
        *(u32*)(gx + 0x120) = (*(u32*)(gx + 0x120) & ~0x1C0) | ((r5 << 6) & 0x1C0);
        *(u32*)(gx + 0x120) = (*(u32*)(gx + 0x120) & ~0xE00) | ((r4 << 9) & 0xE00);
        break;
    case 2:
        gx = __GXData;
        *(u32*)(gx + 0x120) = (*(u32*)(gx + 0x120) & ~0x7000) | ((r5 << 12) & 0x7000);
        *(u32*)(gx + 0x120) = (*(u32*)(gx + 0x120) & ~0x38000) | ((r4 << 15) & 0x38000);
        break;
    case 3:
        gx = __GXData;
        *(u32*)(gx + 0x120) = (*(u32*)(gx + 0x120) & ~0x1C0000) | ((r5 << 18) & 0x1C0000);
        *(u32*)(gx + 0x120) = (*(u32*)(gx + 0x120) & ~0xE00000) | ((r4 << 21) & 0xE00000);
        break;
    }
    p = __GXData;
    *(volatile u8*)0xCC008000 = 0x61;
    *(volatile u32*)0xCC008000 = *(u32*)(p + 0x120);
    *(u32*)(p + 0x5ac) |= 3;
    *(u16*)(p + 0x2) = 0;
}

extern "C" void GXSetNumIndStages(u8 param_1) {
    u32* gx = (u32*)__GXData;
    gx[0x204 / 4] = __rlwimi(gx[0x204 / 4], param_1, 16, 13, 15);
    gx[0x5ac / 4] |= 6;
}

extern "C" void GXSetTevDirect(GXTevStageID stage)
{
    const GXBool useLod = GX_FALSE;
    fn_801DDE38(stage, GX_INDTEXSTAGE0, GX_ITF_8, GX_ITB_NONE, GX_ITM_OFF, GX_ITW_OFF, GX_ITW_OFF, GX_FALSE, useLod, GX_ITBA_OFF);
}

extern "C" void fn_801DE270(int param_1) {
    fn_801DDE38(param_1, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

extern "C" void __GXUpdateBPMask(void) {
}

extern "C" void __GXSetIndirectMask(u32 param_1) {
    u8* gx = __GXData;
    u32 v = __rlwimi(*(u32*)(gx + 0x124), param_1, 0, 24, 31);
    u16 zero = 0;
    *(u32*)(gx + 0x124) = v;
    *(volatile u8*)0xCC008000 = 0x61;
    *(volatile u32*)0xCC008000 = *(u32*)(gx + 0x124);
    *(u16*)(gx + 2) = zero;
}

extern "C" void __GXFlushTextureState(void) {
    *(volatile u8*)0xCC008000 = 0x61;
    u8* gx = __GXData;
    *(volatile u32*)0xCC008000 = *(u32*)(gx + 0x124);
    *(u16*)(gx + 2) = 0;
}

extern "C" void fn_801DE310(int param_1, int param_2) {
    u8* base = lbl_8029E5C0;
    u8* p2;
    u8* p4;
    param_2 <<= 2;
    if (param_1 == 0) {
        p2 = base + param_2;
        p4 = base + param_2 + 0x28;
    } else {
        p2 = base + param_2 + 0x14;
        p4 = base + param_2 + 0x3c;
    }
    u8* gx = __GXData;
    u8* b = gx + param_1 * 4;
    u32 lo = *(u32*)p2;
    u32 hi = *(u32*)(b + 0x130);
    u32 v = __rlwimi(hi & 0xff000000, lo, 0, 8, 31);
    *(volatile u8*)0xCC008000 = 0x61;
    *(volatile u32*)0xCC008000 = v;
    *(u32*)(b + 0x130) = v;
    u32 w = *(u32*)(b + 0x170) & 0xff00000f;
    w = __rlwimi(w, *(u32*)p4, 0, 8, 27);
    *(volatile u8*)0xCC008000 = 0x61;
    *(volatile u32*)0xCC008000 = w;
    *(u32*)(b + 0x170) = w;
    *(u16*)(gx + 2) = 0;
}

extern "C" void fn_801DE39C(s32 param_1, u32 param_2, u32 param_3, u32 param_4, u32 param_5) {
    u8* gx = __GXData;
    u8* b = gx + param_1 * 4;
    u32 v = __rlwimi(*(u32*)(b + 0x130), param_2, 12, 16, 19);
    *(volatile u8*)0xCC008000 = 0x61;
    v = __rlwimi(v, param_3, 8, 20, 23);
    v = __rlwimi(v, param_4, 4, 24, 27);
    v = __rlwimi(v, param_5, 0, 28, 31);
    *(volatile u32*)0xCC008000 = v;
    *(u32*)(b + 0x130) = v;
    *(u16*)(gx + 2) = 0;
}

extern "C" void fn_801DE3E0(s32 param_1, u32 param_2, u32 param_3, u32 param_4, u32 param_5) {
    u8* gx = __GXData;
    u8* b = gx + param_1 * 4;
    param_2 = __rlwimi(*(u32*)(b + 0x170), param_2, 13, 16, 18);
    *(volatile u8*)0xCC008000 = 0x61;
    param_2 = __rlwimi(param_2, param_3, 10, 19, 21);
    param_2 = __rlwimi(param_2, param_4, 7, 22, 24);
    param_2 = __rlwimi(param_2, param_5, 4, 25, 27);
    *(volatile u32*)0xCC008000 = param_2;
    *(u32*)(b + 0x170) = param_2;
    *(u16*)(gx + 2) = 0;
}

extern "C" void fn_801DE424(s32 param_1, s32 param_2, u32 param_3, u32 param_4, u32 param_5, u32 param_6) {
    u8* gx = __GXData;
    u8* b = gx + param_1 * 4;
    u32 v = __rlwimi(*(u32*)(b + 0x130), param_2, 18, 13, 13);
    u32 w;
    w = v;
    if (param_2 <= 1) {
        w = __rlwimi(w, param_4, 20, 10, 11);
        w = __rlwimi(w, param_3, 16, 14, 15);
    } else {
        w = __rlwimi(w, param_2, 19, 10, 11);
        w = __rlwimi(w, 3, 16, 14, 15);
    }
    *(volatile u8*)0xCC008000 = 0x61;
    w = __rlwimi(w, param_5, 19, 12, 12);
    w = __rlwimi(w, param_6, 22, 8, 9);
    *(volatile u32*)0xCC008000 = w;
    *(u32*)(b + 0x130) = w;
    *(u16*)(gx + 2) = 0;
}

extern "C" void fn_801DE48C(s32 param_1, s32 param_2, u32 param_3, u32 param_4, u32 param_5, u32 param_6) {
    u8* gx = __GXData;
    u32 v = *(u32*)(gx + param_1 * 4 + 0x170);
    v = __rlwimi(v, param_2, 18, 13, 13);
    if (param_2 > 1) {
        v = __rlwimi(v, param_2, 19, 10, 11);
        v = __rlwimi(v, 3, 16, 14, 15);
    } else {
        v = __rlwimi(v, param_4, 20, 10, 11);
        v = __rlwimi(v, param_3, 16, 14, 15);
    }
    v = __rlwimi(v, param_5, 19, 12, 12);
    v = __rlwimi(v, param_6, 22, 8, 9);
    *(volatile u8*)0xCC008000 = 0x61;
    *(volatile u32*)0xCC008000 = v;
    *(u32*)(gx + param_1 * 4 + 0x170) = v;
    *(u16*)(gx + 2) = 0;
}

extern "C" void fn_801DE4F4(s32 param_1, u8* param_2) {
    u8* gx = __GXData;
    u32 a = __rlwimi(0, param_2[0], 0, 21, 31);
    a = __rlwimi(a, param_2[3], 12, 9, 19);
    a = __rlwimi(a, param_1 * 2 + 0xe0, 24, 0, 7);
    u32 b = __rlwimi(0, param_2[2], 0, 21, 31);
    b = __rlwimi(b, param_2[1], 12, 9, 19);
    b = __rlwimi(b, param_1 * 2 + 0xe1, 24, 0, 7);
    *(volatile u8*)0xCC008000 = 0x61;
    *(volatile u32*)0xCC008000 = a;
    *(volatile u8*)0xCC008000 = 0x61;
    *(volatile u32*)0xCC008000 = b;
    *(volatile u8*)0xCC008000 = 0x61;
    *(volatile u32*)0xCC008000 = b;
    *(volatile u8*)0xCC008000 = 0x61;
    *(volatile u32*)0xCC008000 = b;
    *(u16*)(gx + 2) = 0;
}

extern "C" void fn_801DE570(s32 param_1, s16* param_2) {
    u8* gx = __GXData;
    u32 a = __rlwimi(0, param_2[0], 0, 21, 31);
    a = __rlwimi(a, param_2[3], 12, 9, 19);
    a = __rlwimi(a, param_1 * 2 + 0xe0, 24, 0, 7);
    u32 b = __rlwimi(0, param_2[2], 0, 21, 31);
    b = __rlwimi(b, param_2[1], 12, 9, 19);
    b = __rlwimi(b, param_1 * 2 + 0xe1, 24, 0, 7);
    *(volatile u8*)0xCC008000 = 0x61;
    *(volatile u32*)0xCC008000 = a;
    *(volatile u8*)0xCC008000 = 0x61;
    *(volatile u32*)0xCC008000 = b;
    *(volatile u8*)0xCC008000 = 0x61;
    *(volatile u32*)0xCC008000 = b;
    *(volatile u8*)0xCC008000 = 0x61;
    *(volatile u32*)0xCC008000 = b;
    *(u16*)(gx + 2) = 0;
}

extern "C" void fn_801DE5EC(s32 param_1, u8* param_2) {
    u8* gx = __GXData;
    u32 a = __rlwimi(0, param_2[0], 0, 24, 31);
    a = __rlwimi(a, param_2[3], 12, 12, 19);
    a = __rlwimi(a, 8, 20, 8, 11);
    a = __rlwimi(a, param_1 * 2 + 0xe0, 24, 0, 7);
    u32 b = __rlwimi(0, param_2[2], 0, 24, 31);
    b = __rlwimi(b, param_2[1], 12, 12, 19);
    b = __rlwimi(b, 8, 20, 8, 11);
    b = __rlwimi(b, param_1 * 2 + 0xe1, 24, 0, 7);
    *(volatile u8*)0xCC008000 = 0x61;
    *(volatile u32*)0xCC008000 = a;
    *(volatile u8*)0xCC008000 = 0x61;
    *(volatile u32*)0xCC008000 = b;
    *(u16*)(gx + 2) = 0;
}

extern "C" void fn_801DE660(s32 param_1, u32 param_2) {
    u8* gx = __GXData;
    u8* b = gx + (param_1 >> 1) * 4;
    if (param_1 & 1) {
        *(u32*)(b + 0x1b0) = __rlwimi(*(u32*)(b + 0x1b0), param_2, 14, 13, 17);
    } else {
        *(u32*)(b + 0x1b0) = __rlwimi(*(u32*)(b + 0x1b0), param_2, 4, 23, 27);
    }
    *(volatile u8*)0xCC008000 = 0x61;
    *(volatile u32*)0xCC008000 = *(u32*)(b + 0x1b0);
    *(u16*)(gx + 2) = 0;
}

extern "C" void fn_801DE6BC(s32 param_1, u32 param_2) {
    u8* gx = __GXData;
    u32* b = (u32*)(gx + ((param_1 >> 1) * 4 + 0x1b0));
    if (param_1 & 1) {
        *b = __rlwimi(*b, param_2, 19, 8, 12);
    } else {
        *b = __rlwimi(*b, param_2, 9, 18, 22);
    }
    *(volatile u8*)0xCC008000 = 0x61;
    *(volatile u32*)0xCC008000 = *b;
    *(u16*)(gx + 2) = 0;
}

extern "C" void fn_801DE718(s32 param_1, u32 param_2, u32 param_3) {
    u8* gx = __GXData;
    u32 off = param_1 * 4 + 0x170;
    u32* r = (u32*)(gx + off);
    *r = __rlwimi(*r, param_2, 0, 30, 31);
    *r = __rlwimi(*r, param_3, 2, 28, 29);
    *(volatile u8*)0xCC008000 = 0x61;
    *(volatile u32*)0xCC008000 = *r;
    *(u16*)(gx + 2) = 0;
}

extern "C" void fn_801DE760(s32 table, u32 red, u32 green, u32 blue, u32 alpha) {
    u8* gx = __GXData;
    u32* Kreg;
    Kreg = &((u32*)(gx + 0x1b0))[table * 2];
    *Kreg = (*Kreg & ~3) | (red & 3);
    *Kreg = (*Kreg & ~0xC) | ((green & 3) << 2);
    *(volatile u8*)0xCC008000 = 0x61;
    *(volatile u32*)0xCC008000 = *Kreg;
    Kreg = &((u32*)(gx + 0x1b0))[table * 2 + 1];
    *Kreg = (*Kreg & ~3) | (blue & 3);
    *Kreg = (*Kreg & ~0xC) | ((alpha & 3) << 2);
    *(volatile u8*)0xCC008000 = 0x61;
    *(volatile u32*)0xCC008000 = *Kreg;
    *(u16*)(gx + 2) = 0;
}

extern "C" void fn_801DE7E0(u32 id, u8 ref, u32 thresh, u32 mode, u8 a) {
    u8* gx = __GXData;
    u32 reg = 0xF3000000;
    reg = __rlwimi(reg, ref, 0, 24, 31);
    reg = __rlwimi(reg, a, 8, 16, 23);
    reg = __rlwimi(reg, id, 16, 13, 15);
    reg = __rlwimi(reg, mode, 19, 10, 12);
    *(volatile u8*)0xCC008000 = 0x61;
    reg = __rlwimi(reg, thresh, 22, 8, 9);
    *(volatile u32*)0xCC008000 = reg;
    *(u16*)(gx + 2) = 0;
}

extern "C" void fn_801DE824(u32 op, s32 fmt, u32 bias) {
    u32 reg0 = 0;
    u32 reg1 = 0;
    u32 type;
    reg0 = __rlwimi(reg0, bias, 0, 8, 31);
    reg0 = __rlwimi(reg0, 0xF4, 24, 0, 7);
    switch (fmt) {
    case 0x11: type = 0; break;
    case 0x13: type = 1; break;
    case 0x16: type = 2; break;
    default: type = 2; break;
    }
    *(volatile u8*)0xCC008000 = 0x61;
    reg1 = __rlwimi(reg1, type, 0, 30, 31);
    reg1 = __rlwimi(reg1, op, 2, 28, 29);
    *(volatile u32*)0xCC008000 = reg0;
    reg1 = __rlwimi(reg1, 0xF5, 24, 0, 7);
    *(volatile u8*)0xCC008000 = 0x61;
    *(volatile u32*)0xCC008000 = reg1;
    *(u16*)(__GXData + 2) = 0;
}

extern "C" void fn_801DEA4C(u8 param_1) {
    u32* gx = (u32*)__GXData;
    gx[0x204 / 4] = __rlwimi(gx[0x204 / 4], param_1 - 1, 10, 18, 21);
    gx[0x5ac / 4] |= 4;
}

extern "C" void fn_801DEDBC(u8 param_1, u8 param_2, u8 param_3, u8 param_4) {
    u8* gx = __GXData;
    u32 r7 = *(u32*)(gx + 0x1d0);
    r7 = __rlwimi(r7, !(3 - param_1), 6, 20, 20);
    r7 = __rlwimi(r7, param_1, 0, 31, 31);
    r7 = __rlwimi(r7, !(2 - param_1), 28, 30, 30);
    r7 = __rlwimi(r7, param_4, 12, 16, 19);
    r7 = __rlwimi(r7, param_2, 8, 21, 23);
    r7 = __rlwimi(r7, param_3, 5, 24, 26);
    *(volatile u8*)0xCC008000 = 0x61;
    *(volatile u32*)0xCC008000 = r7;
    *(u32*)(gx + 0x1d0) = r7;
    *(u16*)(gx + 2) = 0;
}

extern "C" void fn_801DEE10(u8 param_1) {
    u8* gx = __GXData;
    u32 r6 = *(u32*)(gx + 0x1d0);
    r6 = __rlwimi(r6, param_1, 3, 28, 28);
    *(volatile u8*)0xCC008000 = 0x61;
    *(volatile u32*)0xCC008000 = r6;
    *(u32*)(gx + 0x1d0) = r6;
    *(u16*)(gx + 2) = 0;
}

extern "C" void fn_801DEE3C(u8 enable) {
    u32* gx = (u32*)__GXData;
    u32 reg = __rlwimi(gx[0x1d0 / 4], enable, 4, 27, 27);
    *(volatile u8*)0xCC008000 = 0x61;
    *(volatile u32*)0xCC008000 = reg;
    gx[0x1d0 / 4] = reg;
    *(u16*)((u8*)gx + 2) = 0;
}

extern "C" void fn_801DEE68(u8 param_1, u8 param_2, u8 param_3) {
    u8* gx = __GXData;
    u32 r7 = *(u32*)(gx + 0x1d8);
    r7 = __rlwimi(r7, param_1, 0, 31, 31);
    r7 = __rlwimi(r7, param_2, 1, 28, 30);
    r7 = __rlwimi(r7, param_3, 4, 27, 27);
    *(volatile u8*)0xCC008000 = 0x61;
    *(volatile u32*)0xCC008000 = r7;
    *(u32*)(gx + 0x1d8) = r7;
    *(u16*)(gx + 2) = 0;
}

extern "C" void fn_801DEE9C(u8 param_1) {
    u8* gx = __GXData;
    u32 v = __rlwimi(*(u32*)(gx + 0x1dc), param_1, 6, 25, 25);
    *(volatile u8*)0xCC008000 = 0x61;
    *(volatile u32*)0xCC008000 = *(u32*)(gx + 0x1dc);
    *(u16*)(gx + 2) = 0;
}

extern u32 lbl_8029E638[];
extern "C" void fn_801DEED0(s32 arg0, s32 arg1) {
    u8* gx = __GXData;
    u32* temp_r6 = &lbl_8029E638[arg0];
    u32 old = *(u32*)(gx + 0x1dc);
    *(u32*)(gx + 0x1dc) = (old & ~7) | (*temp_r6 & 7);
    *(u32*)(gx + 0x1dc) = (*(u32*)(gx + 0x1dc) & ~0x38) | ((arg1 << 3) & 0x38);
    u32 new_val = *(u32*)(gx + 0x1dc);
    if (old != new_val) {
        *(u8*)0xCC008000 = 0x61;
        *(u32*)0xCC008000 = new_val;
        s32 v;
        if (arg0 == 2) {
            v = 1;
        } else {
            v = 0;
        }
        *(u32*)(gx + 0x204) = (*(u32*)(gx + 0x204) & ~0x200) | ((v << 9) & 0x200);
        *(u32*)(gx + 0x5ac) |= 4;
    }
    if (*temp_r6 == 4) {
        *(u32*)(gx + 0x1d4) = (*(u32*)(gx + 0x1d4) & ~0x600) | (((arg0 - 4) << 9) & 0x600);
        *(u32*)(gx + 0x1d4) = (*(u32*)(gx + 0x1d4) & ~0xFF000000) | 0x42000000;
        *(u8*)0xCC008000 = 0x61;
        *(u32*)0xCC008000 = *(u32*)(gx + 0x1d4);
    }
    *(u16*)(gx + 2) = 0;
}

extern "C" void fn_801DEFA4(u32 param_1) {
    u8* gx = __GXData;
    u32 v;
    v = __rlwimi(*(u32*)(gx + 0x1d0), param_1, 2, 29, 29);
    *(volatile u8*)0xCC008000 = 0x61;
    *(volatile u32*)0xCC008000 = v;
    *(u32*)(gx + 0x1d0) = v;
    *(u16*)(gx + 2) = 0;
}

extern "C" void fn_801DEFD0(u32 param_1, u32 param_2) {
    u8* gx = __GXData;
    u32 v = __rlwimi(*(u32*)(gx + 0x1d4), (u8)param_2, 0, 24, 31);
    *(volatile u8*)0xCC008000 = 0x61;
    v = __rlwimi(v, (u8)param_1, 8, 23, 23);
    *(volatile u32*)0xCC008000 = v;
    *(u32*)(gx + 0x1d4) = v;
    *(u16*)(gx + 2) = 0;
}

extern "C" void fn_801DF00C(u32 param_1, u32 param_2)
{
    u32 r5 = 0;
    r5 |= (param_2 & 1);
    r5 |= (param_1 & 1) << 1;
    *(volatile u8*)0xCC008000 = 0x61;
    *(volatile u32*)0xCC008000 = r5 | (0x44 << 24);
    *(u16*)(__GXData + 0x2) = 0;
}

extern "C" void fn_801DF044(u8 param_1, u8 param_2)
{
    u8 cmd = param_1;
    u8* gx = (u8*)__GXData;
    u32 val = *(u32*)(gx + 0x7C);
    val = (val & ~0x400000) | ((param_2 & 1) << 22);
    *(u32*)(gx + 0x7C) = val;
    *(volatile u8*)0xCC008000 = 0x61;
    *(volatile u32*)0xCC008000 = *(u32*)(gx + 0x7C);
    __GXFlushTextureState();
    *(volatile u8*)0xCC008000 = 0x61;
    *(volatile u32*)0xCC008000 = 0x68000000 | cmd;
    __GXFlushTextureState();
}

extern "C" void fn_801DB844();
extern "C" void fn_801DB994();
extern "C" void fn_801DF0BC(u32 param_1, u32 param_2) {
    u32 buf[2];
    buf[0] = param_1;
    buf[1] = param_2;
    if (((u32*)__GXData)[0x5ac / 4] != 0) {
        fn_801DB844();
    }
    if (((u32*)__GXData)[0] == 0) {
        fn_801DB994();
    }
    *(volatile u8*)0xCC008000 = 0x40;
    *(volatile u32*)0xCC008000 = buf[0];
    *(volatile u32*)0xCC008000 = buf[1];
}

extern f32 lbl_80301F68;
extern f32 lbl_80301F6C;
extern f32 __psq_l(void* p, int off, int w, int gqr);
extern void __psq_st(f32 v, void* p, int off, int w, int gqr);
extern "C" f32 __psq_l(void* p, int off, int w, int gqr);
extern "C" void __psq_st(f32 v, void* p, int off, int w, int gqr);
extern "C" void* memcpy(void* dst, const void* src, unsigned long n);
extern "C" void GXSetProjectionv(const f32* projection) {
    u32 type = lbl_80301F68 == projection[0] ? 0 : 1;
    u8* gx = __GXData;
    *(u32*)(gx + 0x4d8) = type;
    f32* values = (f32*)(gx + 0x4dc);
    for (int i = 0; i < 6; ++i) values[i] = projection[i + 1];
    *(vu8*)0xcc008000 = 0x10;
    *(vu32*)0xcc008000 = 0x61020;
    for (int i = 0; i < 6; ++i) *(volatile f32*)0xcc008000 = values[i];
    *(vu32*)0xcc008000 = *(u32*)(gx + 0x4d8);
    *(u16*)(gx + 2) = 1;
}

extern "C" void fn_801DF25C(f32* p) {
    u8* gx = __GXData;
    p[0] = *(s32*)(gx + 0x4d8) != 0 ? lbl_80301F6C : lbl_80301F68;
    for (s32 i = 0; i < 6; i++) {
        p[1 + i] = *(f32*)(gx + 0x4dc + i * 4);
    }
}

extern "C" void GXLoadPosMtxImm(Mtx m, u32 id) {
    *(volatile u8*)0xCC008000 = 0x10;
    *(volatile u32*)0xCC008000 = 0xB0000 | (id * 4);
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 4; ++j)
            *(volatile f32*)0xCC008000 = m[i][j];
}

extern "C" void GXLoadNrmMtxImm(Mtx m, u32 id) {
    *(volatile u8*)0xCC008000 = 0x10;
    *(volatile u32*)0xCC008000 = 0x80000 | (id * 3 + 0x400);
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            *(volatile f32*)0xCC008000 = m[i][j];
}

extern "C" void GXSetCurrentMtx(u32 id) {
    u32* gx = (u32*)__GXData;
    gx[32] = (id & 0x3F) | (gx[32] & ~0x3F);
    fn_801DF650(GX_VA_PNMTXIDX);
}

extern "C" void GXLoadTexMtxImm(const Mtx m, u32 id, GXTexMtxType type) {
    u32 addr = id >= 64 ? (id - 64) * 4 + 0x500 : id * 4;
    u32 count = type == GX_MTX2x4 ? 8 : 12;
    u32 header = addr | ((count - 1) << 16);
    *(volatile u8*)0xCC008000 = 0x10;
    *(volatile u32*)0xCC008000 = header;
    for (u32 i = 0; i < count / 4; ++i)
        for (int j = 0; j < 4; ++j)
            *(volatile f32*)0xCC008000 = m[i][j];
}

extern "C" void fn_801DF344(u32 a) {
    u32* gx = (u32*)__GXData;
    u32 r = gx[0x80 / 4];
    r = (r & ~0x3f) | (a & 0x3f);
    gx[0x80 / 4] = r;
    fn_801DF650(0);
}

extern f32 lbl_80301F70;
extern f32 lbl_80301F74;
extern "C" void fn_801DF42C(void) {
    u8* gx = (u8*)__GXData;
    f32 a = *(f32*)(gx + 0x500);
    f32 b = *(f32*)(gx + 0x4fc);
    f32 d = *(f32*)(gx + 0x4f4);
    f32 e = *(f32*)(gx + 0x4f8);
    f32 f = *(f32*)(gx + 0x508);
    f32 g = *(f32*)(gx + 0x510);
    f32 h = *(f32*)(gx + 0x504);
    f32 i = *(f32*)(gx + 0x50c);
    f32 k = lbl_80301F70;
    f32 bk = b * k;
    f32 ak = a * k;
    f32 fg = f * g;
    *(volatile u8*)0xCC008000 = 0x10;
    *(volatile u32*)0xCC008000 = 0x5101a;
    *(volatile f32*)0xCC008000 = bk;
    *(volatile f32*)0xCC008000 = -a * k;
    *(volatile f32*)0xCC008000 = fg - h * g;
    *(volatile f32*)0xCC008000 = lbl_80301F74 + (d + bk);
    *(volatile f32*)0xCC008000 = lbl_80301F74 + (e + ak);
    *(volatile f32*)0xCC008000 = fg + i;
}

extern "C" void GXSetViewport(f32 left, f32 top, f32 width, f32 height, f32 nearZ, f32 farZ) {
    f32* gx = (f32*)__GXData;
    gx[317] = left;
    gx[318] = top;
    gx[319] = width;
    gx[320] = height;
    gx[321] = nearZ;
    gx[322] = farZ;
    fn_801DF42C();
    *(u16*)(__GXData + 2) = 1;
}

extern "C" void fn_801DF42C(void);
#pragma dont_inline on
extern "C" void fn_801DF4BC(f32 a, f32 b, f32 c, f32 d, f32 e, f32 f) {
    u8* gx = (u8*)__GXData;
    *(f32*)(gx + 0x4f4) = a;
    *(f32*)(gx + 0x4f8) = b;
    *(f32*)(gx + 0x4fc) = c;
    *(f32*)(gx + 0x500) = d;
    *(f32*)(gx + 0x504) = e;
    *(f32*)(gx + 0x508) = f;
    fn_801DF42C();
    *(u16*)((u8*)__GXData + 0x2) = 1;
}
#pragma dont_inline reset
extern "C" void fn_801DF504(f32* dst) {
    f32* src = (f32*)(__GXData + 0x4f4);
    dst[0] = src[0]; dst[1] = src[1]; dst[2] = src[2];
    dst[3] = src[3]; dst[4] = src[4]; dst[5] = src[5];
}

extern "C" void GXSetScissor(u32 left, u32 top, u32 width, u32 height) {
    u8* gx = __GXData;
    u32* scissor = (u32*)(gx + 0xf8);
    top += 342;
    left += 342;
    scissor[0] = __rlwimi(scissor[0], top, 0, 21, 31);
    scissor[0] = __rlwimi(scissor[0], left, 12, 9, 19);
    height--;
    width--;
    scissor[1] = __rlwimi(scissor[1], top + height, 0, 21, 31);
    scissor[1] = __rlwimi(scissor[1], left + width, 12, 9, 19);
    *(volatile u8*)0xCC008000 = 0x61;
    *(volatile u32*)0xCC008000 = scissor[0];
    *(volatile u8*)0xCC008000 = 0x61;
    *(volatile u32*)0xCC008000 = scissor[1];
    *(u16*)(gx + 2) = 0;
}

extern "C" void fn_801DF528(u32 left, u32 top, u32 wd, u32 ht) {
    u8* gx = __GXData;
    u32 tp, lf, bm, rt;
    tp = top + 0x156;
    *(u32*)(gx + 0xf8) = (tp & 0x7ff) | (*(u32*)(gx + 0xf8) & ~0x7ff);
    lf = left + 0x156;
    *(u32*)(gx + 0xf8) = ((lf << 12) & 0x7ff000) | (*(u32*)(gx + 0xf8) & ~0x7ff000);
    bm = tp + ht - 1;
    *(u32*)(gx + 0xfc) = (bm & 0x7ff) | (*(u32*)(gx + 0xfc) & ~0x7ff);
    rt = lf + wd - 1;
    *(u32*)(gx + 0xfc) = ((rt << 12) & 0x7ff000) | (*(u32*)(gx + 0xfc) & ~0x7ff000);
    *(volatile u8*)0xCC008000 = 0x61;
    *(volatile u32*)0xCC008000 = *(u32*)(gx + 0xf8);
    *(volatile u8*)0xCC008000 = 0x61;
    *(volatile u32*)0xCC008000 = *(u32*)(gx + 0xfc);
    *(u16*)(gx + 2) = 0;
}

extern "C" void fn_801DF5A0(s32* left, s32* top, s32* wd, s32* ht) {
    u32 tl = *(u32*)(__GXData + 0xf8);
    u32 br = *(u32*)(__GXData + 0xfc);
    u32 lf;
    u32 tp;
    lf = (tl >> 12) & 0x7ff;
    *left = lf - 0x156;
    tp = tl & 0x7ff;
    *top = tp - 0x156;
    *wd = ((br >> 12) & 0x7ff) - lf + 1;
    *ht = (br & 0x7ff) - tp + 1;
}

extern "C" void GXSetScissorBoxOffset(s32 x, s32 y) {
    u32 x1 = (u32)(x + 342) / 2;
    u32 y1 = (u32)(y + 342) / 2;
    u32 cmd = __rlwimi(0, x1, 0, 22, 31);
    cmd = __rlwimi(cmd, y1, 10, 12, 21);
    cmd = __rlwimi(cmd, 0x59, 24, 0, 7);
    *(volatile u8*)0xCC008000 = 0x61;
    *(volatile u32*)0xCC008000 = cmd;
    *(u16*)(__GXData + 2) = 0;
}

extern "C" void GXSetClipMode(GXClipMode mode) {
    *(volatile u8*)0xCC008000 = 0x10;
    *(volatile u32*)0xCC008000 = 0x1005;
    u8* gx = __GXData;
    *(volatile u32*)0xCC008000 = mode;
    *(u16*)(gx + 2) = 1;
}

extern "C" void fn_801DF5E8(s32 x, s32 y) {
    u32 hx = x + 0x156;
    u32 hy = y + 0x156;
    u32 r = __rlwimi(0, hx, 31, 22, 31);
    u32 reg = __rlwimi(r, hy, 9, 12, 21);
    *(volatile u8*)0xCC008000 = 0x61;
    reg = __rlwimi(reg, 0x59, 24, 0, 7);
    *(volatile u32*)0xCC008000 = reg;
    *(u16*)(__GXData + 2) = 0;
}

extern "C" void fn_801DF628(u32 v) {
    *(volatile u8*)0xCC008000 = 0x10;
    *(volatile u32*)0xCC008000 = 0x1005;
    *(volatile u32*)0xCC008000 = v;
    *(u16*)(__GXData + 2) = 1;
}

extern "C" void fn_801DF650(s32 n) {
    if (n < 5) {
        u8* gx = __GXData;
        *(volatile u8*)0xCC008000 = 8;
        *(volatile u8*)0xCC008000 = 0x30;
        u32 v = *(u32*)(gx + 0x80);
        *(volatile u32*)0xCC008000 = v;
        *(volatile u8*)0xCC008000 = 0x10;
        *(volatile u32*)0xCC008000 = 0x1018;
        *(volatile u32*)0xCC008000 = v;
    } else {
        u8* gx = __GXData;
        *(volatile u8*)0xCC008000 = 8;
        *(volatile u8*)0xCC008000 = 0x40;
        u32 v = *(u32*)(gx + 0x84);
        *(volatile u32*)0xCC008000 = v;
        *(volatile u8*)0xCC008000 = 0x10;
        *(volatile u32*)0xCC008000 = 0x1019;
        *(volatile u32*)0xCC008000 = v;
    }
    *(u16*)(__GXData + 2) = 1;
}

extern "C" void fn_801DFF1C(void) {
    __cpReg[2] = 4;
}

extern "C" void fn_801DFF2C(s32* a, s32* b, s32* c, s32* d) {
    u16 old;
    u16 hi;
    u32 lo;
    volatile u16* hiP;
    volatile u16* loP;
    do {
        hiP = &__cpReg[0x21];
        loP = &__cpReg[0x20];
        old = *hiP;
        lo = *loP;
        hi = *hiP;
    } while (old != hi);
    *c = ((u32)hi << 16) | lo;
    do {
        hiP = &__cpReg[0x23];
        loP = &__cpReg[0x22];
        old = *hiP;
        lo = *loP;
        hi = *hiP;
    } while (old != hi);
    *d = ((u32)hi << 16) | lo;
    do {
        hiP = &__cpReg[0x25];
        loP = &__cpReg[0x24];
        old = *hiP;
        lo = *loP;
        hi = *hiP;
    } while (old != hi);
    *a = ((u32)hi << 16) | lo;
    do {
        hiP = &__cpReg[0x27];
        loP = &__cpReg[0x26];
        old = *hiP;
        lo = *loP;
        hi = *hiP;
    } while (old != hi);
    *b = ((u32)hi << 16) | lo;
}

extern "C" void fn_801DFFF0(s32* p, s32 a, s32 b) {
    p[0] = a;
    p[2] = a;
    p[3] = a + b;
    p[1] = b;
}

extern "C" void DCFlushRange(void* addr, u32 nBytes);
extern u32* lbl_802FFA80;
extern "C" void fn_801E0008(void) {
    DCFlushRange((void*)lbl_802FFA80[0], lbl_802FFA80[1]);
}

extern "C" void fn_801E0034(void) {
    u32 r0;
    u32 r3;
    u32 count;

    r0 = lbl_802FFA80[2] & 0x1F;
    if (r0 == 0) {
        return;
    }
    r3 = 0x20 - r0;
    if (r0 >= 0x20) {
        return;
    }
    count = r3 >> 3;
    if (count != 0) {
        do {
            *(*(u8**)&lbl_802FFA80[2])++ = 0;
            *(*(u8**)&lbl_802FFA80[2])++ = 0;
            *(*(u8**)&lbl_802FFA80[2])++ = 0;
            *(*(u8**)&lbl_802FFA80[2])++ = 0;
            *(*(u8**)&lbl_802FFA80[2])++ = 0;
            *(*(u8**)&lbl_802FFA80[2])++ = 0;
            *(*(u8**)&lbl_802FFA80[2])++ = 0;
            *(*(u8**)&lbl_802FFA80[2])++ = 0;
        } while (--count != 0);
        r3 &= 7;
        if (r3 == 0) {
            return;
        }
    }
    do {
        *(*(u8**)&lbl_802FFA80[2])++ = 0;
    } while (--r3 != 0);
}

extern "C" s32 fn_801E0B6C(u8* arg0, s32 arg1) {
    u8* p = arg0;
    s8 x = arg0[0];
    s32 lim = 8;
    s32 blk = 4;
    s32 mul = 4;
    s32 odd = 0;
    s32 step = 1;
    s32 base = 0;
    s32 r;

    if (arg1 == 3) {
        p = arg0 + 1;
        blk = 8;
        base = 0x20;
        x = arg0[1];
        mul = 8;
    }
    if (arg1 == 2) {
        blk = 8;
        lim = 7;
        if (x & 1) {
            odd = 1;
        }
        step = 2;
    }
    if (x < lim) {
        s32 t = x + odd;
        *p = t + step;
        r = *(s32*)(arg0 + 8) + base + t * mul;
    } else {
        s32 t = blk - 1;
        u32 m = ~t;
        *p = 8;
        r = m & (*(s32*)(arg0 + 4) + blk - 1);
        *(s32*)(arg0 + 4) = r + blk;
    }
    if (arg1 == 0) {
        r = *(s32*)r;
    }
    return r;
}

typedef struct {
    f32 v[6];
} GXDrawBlock;
